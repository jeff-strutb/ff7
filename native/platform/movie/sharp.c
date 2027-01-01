/* sharp.c: a film's picture drawn anew at four times its size, by a small net that has learnt the films.
 *
 * First what the disc's rounding left in the picture is taken out (clean): false waves beside every edge
 * and steps between the squares. The disc says how coarse it rounded, so it is known how weak a wave has
 * to be to be no more than that.
 *
 * Then the net. It has seven layers. In each, every number of every point is a sum over the numbers the
 * point and its eight neighbours had in the layer before, each times a weight. Four go in for a point: its
 * light as it was, its light cleaned, and its colour. Sixteen a point go from layer to layer, those below
 * nothing becoming nothing; at the end the first layer's are added. The last makes 24: the light of the 16
 * points that take the place of one, and how the colour, kept for 2 x 2 of those, differs from the
 * picture's evenly enlarged.
 *
 * The net draws a little darker and greyer than the film is, as its teacher did. So the picture is held to
 * the disc's (measure_patches): over any patch its light and colour are what they were.
 *
 * The weights are in several tables, each for the scenes it draws best: sharp_tables.h, which also says where they
 * come from. All were taught from the same first one, so where one scene turns into another the table can turn into the
 * next one's too. All of it is plain sums on the processor, 1.1 thousand million for a picture of 320 x 224, by four
 * threads. mov.c works ahead.
 *
 * Where a graphics device can compute, one of two larger nets draws instead (film_gpu.h). The full one is given five
 * pictures, and what it draws is steadied: window.c has what goes in and what comes out, and here is only who does it.
 * That one is held to the disc's light and colour by what it learnt, not by patches. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "host.h"
#include "sharp.h"
#ifdef FF7_FILM_COMPUTE
#include "film_gpu.h"
#include "window.h"
#include "film.h"
static int session_quality = -1;                 /* FILM_NONE, FILM_LIGHT or FILM_FULL */
static const struct { int w, h; } shapes[] = {{320,224}, {640,192}, {320,128}};
enum { SHAPES = sizeof shapes / sizeof shapes[0] };
static void *session_model[SHAPES];
static void *quick_model[SHAPES];                /* the light net, for films that the full one is too slow for */
static int pace;
#endif
#include "clean.h"
#include "enlarge.h"
#include "steady.h"
#include "sharp_tables.h"

#ifdef FILM_TEST_TIMING                          /* where a picture's time goes, for tests/movie_test.c bench */
#include <stdio.h>
double sharp_stage_ms[5];
#define STAGE(n) do { uint64_t now_ = host_ticks_ns(); if ((n) >= 0) sharp_stage_ms[(n) < 0 ? 0 : (n)] += (now_ - stage_) * 1e-6; stage_ = now_; } while (0)
#define STAGES uint64_t stage_ = host_ticks_ns()
#else
#define STAGE(n) ((void)0)
#define STAGES ((void)0)
#endif

#ifndef SHARP_INPUTS
#define SHARP_INPUTS 4
#endif
enum { IN = SHARP_INPUTS, N = 16, LAST_N = 24, LAYERS = 7, ADDING = 5, LAST = 6 };
enum { BANDS = 4, BEYOND = 8 };                  /* one a thread; rows past its own that a point of a band can depend on */
enum { TURNING = 10 };                           /* pictures that a table takes to turn into the next */

typedef struct band {
    float *in, *first, *even, *odd;              /* a line of nothing round each */
    float *made;
    float *red1, *blue1, *red, *blue;            /* the colour at the picture's size, and at twice that */
    float *line[7];
    float *sums, *counts;                        /* clean's own */
} band;

struct sharp {
#ifdef FF7_FILM_COMPUTE
    int library;
    void *gpu;
    float *gpu_input;
    const float *gpu_output;
    window *window;                              /* its net is given several pictures */
    int step;                                    /* of window_show_share */
#endif
#if SHARP_INPUTS == 8
    float *prior_raw[2], *prior_clean[2];
    int prior_number, available, ignore_prior;
#endif
    uint8_t *history;
    int previous;
    int w, h, bands;
    int fused;                                   /* net_row_fused can be used */
    int scenes, scene_count;                     /* the film's, in sharp_scenes */
    float weights[SHARP_WEIGHTS], added[SHARP_ADDED];
    int table, other;                            /* what is in them, and how much of the other */
    float part;
    float *rough, *light, *red, *blue;           /* the picture's parts; the colour at half the size */
    float *from[3], weakest[64];                 /* what clean is given */
    const uint8_t *small;
    float *light_off, *red_off, *blue_off;       /* by patch, what the net's picture lacks */
    band b[BANDS];
    uint8_t *out;

    host_mutex *lock;                            /* the other threads, each with a band */
    host_cond *turn;
    void (*asked[BANDS])(sharp *s, int number);  /* what they are to do for it */
    int busy, quit, alive, threaded;             /* so many still at it; so many there are */
};

/* ---- cleaning (clean.h) ------------------------------------------------------------------ */
static void clean_band(sharp *s, int number)
{
    const band *b = &s->b[number];
    int own = s->h / s->bands;
    clean_rows(s->from[0], s->light, s->w, s->h, number * own, own, s->weakest, b->sums, b->counts);
    clean_rows(s->from[1], s->red, s->w / 2, s->h / 2, number * own / 2, own / 2, s->weakest, b->sums, b->counts);
    clean_rows(s->from[2], s->blue, s->w / 2, s->h / 2, number * own / 2, own / 2, s->weakest, b->sums, b->counts);
}

static void part_band(sharp *s, int number)
{
    int own = s->h / s->bands, w = s->w, half = w / 2, x, y, from = number * own;
    const uint8_t *rgba = s->small + (size_t)from * (size_t)w * 4;
    memset(s->red + from / 2 * half, 0, (size_t)half * (size_t)(own / 2) * sizeof(float));
    memset(s->blue + from / 2 * half, 0, (size_t)half * (size_t)(own / 2) * sizeof(float));
    for (y = from; y < from + own; y++)
        for (x = 0; x < w; x++, rgba += 4) {
            float l = 0.299f * rgba[0] + 0.587f * rgba[1] + 0.114f * rgba[2];
            s->rough[y * w + x] = s->light[y * w + x] = l;
            s->red[y / 2 * half + x / 2] += ((float)rgba[0] - l) / (4.0f * 1.402f);
            s->blue[y / 2 * half + x / 2] += ((float)rgba[2] - l) / (4.0f * 1.772f);
        }
}

static void all_bands(sharp *s, void (*work)(sharp *, int));

static void take_apart(sharp *s, const uint8_t *rgba, int scale)
{
    find_weakest(scale, s->weakest);
    s->small = rgba;
    all_bands(s, part_band);
    with_edges(s->light, s->w, s->h, s->from[0]);
    with_edges(s->red, s->w / 2, s->h / 2, s->from[1]);
    with_edges(s->blue, s->w / 2, s->h / 2, s->from[2]);
    all_bands(s, clean_band);
}

/* ---- the net ------------------------------------------------------------------------------ */
/* A row of a layer. from and to are its first point in the layer before and in this one, inputs how many
 * numbers a point has there, and fours how many times four it gets; points are made together. */
static inline __attribute__((always_inline)) void sum_row(const float *from, int inputs, const float *weight_of,
        const float *add, float *to, int fours, int points, int w)
{
    int line = w + 2, x, p, n, i, near;
    for (x = 0; x < w; x += points) {
        const float *weight = weight_of;
        four sums[4][LAST_N / LANES];
        for (p = 0; p < points; p++)
            for (n = 0; n < fours; n++)
                sums[p][n] = *(const four *)(add + n * LANES);
        for (near = 0; near < 9; near++) {
            const float *in = from + ((near / 3 - 1) * line + x + near % 3 - 1) * inputs;
            for (i = 0; i < inputs; i++, weight += fours * LANES)
                for (p = 0; p < points; p++)
                    for (n = 0; n < fours; n++)
                        sums[p][n] += *(const four *)(weight + n * LANES) * in[p * inputs + i];
        }
        for (p = 0; p < points; p++)
            memcpy(to + (x + p) * fours * LANES, sums[p], (size_t)fours * sizeof(four));
    }
}
static inline __attribute__((always_inline)) void any_row(const sharp *s, int layer, const float *from, float *to)
{
    const float *add = s->added + layer * N;
    if (layer == 0)
        sum_row(from, IN, s->weights, add, to, N / LANES, 4, s->w);
    else if (layer < LAST)
        sum_row(from, N, s->weights + 9 * IN * N + (layer - 1) * 9 * N * N, add, to, N / LANES, 4, s->w);
    else
        sum_row(from, N, s->weights + SHARP_WEIGHTS - 9 * N * LAST_N, add, to, LAST_N / LANES, 2, s->w);
}
static void net_row(const sharp *s, int layer, const float *from, float *to) { any_row(s, layer, from, to); }
#if defined __x86_64__
/* the same for a processor that has a product and its sum in one, which the rest of the program does not ask for */
__attribute__((target("avx2,fma"))) static void net_row_fused(const sharp *s, int layer, const float *from, float *to)
{
    any_row(s, layer, from, to);
}
static int is_fused(void) { return __builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma"); }
#else
#define net_row_fused net_row
static int is_fused(void) { return 0; }
#endif

static float *points_of(const sharp *s, float *layer, int row, int numbers)
{
    return layer + ((row + 1) * (s->w + 2) + 1) * numbers;
}

static uint8_t level(float v) { return (uint8_t)(int)((v < 0.0f ? 0.0f : v > 255.0f ? 255.0f : v) + 0.5f); }

enum { PATCH = 8 };                              /* points of the disc's picture, each way */

static void measure_patches(sharp *s, const band *b, int from, int own, int top)
{
    int w = s->w, half = w / 2, px, py, x, y, n;
    for (py = from / PATCH; py < (from + own) / PATCH; py++)
        for (px = 0; px < w / PATCH; px++) {
            float light = 0.0f, red = 0.0f, blue = 0.0f, made = 0.0f;
            int at = py * (w / PATCH) + px;
            for (y = py * PATCH; y < (py + 1) * PATCH; y++)
                for (x = px * PATCH; x < (px + 1) * PATCH; x++) {
                    const float *m = b->made + ((y - top) * w + x) * LAST_N;
                    light += s->rough[y * w + x];
                    for (n = 0; n < 16; n++)
                        made += m[n];
                }
            s->light_off[at] = (light - made * 255.0f / 16.0f) / (PATCH * PATCH);
            for (y = py * PATCH / 2; y < (py + 1) * PATCH / 2; y++)
                for (x = px * PATCH / 2; x < (px + 1) * PATCH / 2; x++) {
                    red += 16.0f * s->red[y * half + x];
                    blue += 16.0f * s->blue[y * half + x];
                }
            for (y = 2 * (py * PATCH - top); y < 2 * ((py + 1) * PATCH - top); y++)
                for (x = 2 * px * PATCH; x < 2 * (px + 1) * PATCH; x++) {
                    red -= b->red[y * 2 * w + x];
                    blue -= b->blue[y * 2 * w + x];
                }
            s->red_off[at] = red / (4 * PATCH * PATCH);
            s->blue_off[at] = blue / (4 * PATCH * PATCH);
        }
}

/* the rows of a band's layers: its own and those it depends on */
static int band_rows(const sharp *s, int number, int *from, int *top)
{
    int own = s->h / s->bands;
    *from = number * own;
    *top = number ? *from - BEYOND : 0;
    return (number + 1 == s->bands ? s->h : *from + own + BEYOND) - *top;
}

static void prepare_band(sharp *s, int number)
{
    band *b = &s->b[number];
    int from, top, rows = band_rows(s, number, &from, &top), w = s->w, half = w / 2, row, x, a, c;
    float part, *red, *blue, *room = b->line[3];
    /* what goes in, each a part of white */
    for (row = 0; row < rows; row++) {
        float *in = points_of(s, b->in, row, IN);
        red = b->red1 + row * w;
        blue = b->blue1 + row * w;
        part = between(top + row, 2, s->h / 2, &a, &c);
        wider(s->red + a * half, s->red + c * half, part, half, 2, red, room);
        wider(s->blue + a * half, s->blue + c * half, part, half, 2, blue, room);
        for (x = 0; x < w; x++, in += IN) {
            in[0] = s->rough[(top + row) * w + x] / 255.0f;
            in[1] = s->light[(top + row) * w + x] / 255.0f;
            in[2] = blue[x] / 255.0f;
            in[3] = red[x] / 255.0f;
#if SHARP_INPUTS == 8
            int at = (top + row) * w + x;
            for (int age = 0; age < 2; age++) {
                int valid = age < s->available;
                in[4 + 2*age] = valid ? (s->prior_raw[age][at] - s->rough[at]) / 255.0f : 0;
                in[5 + 2*age] = valid ? (s->prior_clean[age][at] - s->light[at]) / 255.0f : 0;
            }
#endif
        }
    }
}

#ifdef FF7_FILM_COMPUTE
static void gpu_input_band(sharp *s, int number)
{
    int from, top;
    band_rows(s, number, &from, &top);
    prepare_band(s, number);
    /* Only copy owned rows. The CPU bands overlap by their convolution border. */
    for (int row = from; row < from + s->h / s->bands; ++row)
        memcpy(s->gpu_input + row*s->w*IN, points_of(s, s->b[number].in, row-top, IN),
               s->w * IN * sizeof(float));
}
#endif

static void cpu_band(sharp *s, int number, int rows)
{
    band *b = &s->b[number];
    int w = s->w, layer, row, n;
    void (*row_of)(const sharp *, int, const float *, float *) = s->fused ? net_row_fused : net_row;
    prepare_band(s, number);
    for (row = 0; row < rows; row++)
        row_of(s, 0, points_of(s, b->in, row, IN), points_of(s, b->first, row, N));
    for (layer = 1; layer < LAST; layer++) {
        float *before = layer == 1 ? b->first : layer % 2 ? b->even : b->odd, *into = layer % 2 ? b->odd : b->even;
        for (row = 0; row < rows; row++) {
            const float *first = points_of(s, b->first, row, N);
            float *to = points_of(s, into, row, N);
            row_of(s, layer, points_of(s, before, row, N), to);
            for (n = 0; n < w * N; n++)
                to[n] = layer == ADDING ? to[n] + first[n] : to[n] > 0.0f ? to[n] : 0.0f;
        }
    }
    for (row = 0; row < rows; row++)
        row_of(s, LAST, points_of(s, b->odd, row, N), b->made + row * w * LAST_N);

}

static void draw_band(sharp *s, int number)
{
    band *b = &s->b[number];
    int from, top, rows = band_rows(s, number, &from, &top), w = s->w, row, x, n, a, c;
    float part, *room = b->line[3];
#ifdef FF7_FILM_COMPUTE
    if (s->gpu_output)
        memcpy(b->made, s->gpu_output + top*w*LAST_N, rows*w*LAST_N*sizeof(float));
    else
#endif
        cpu_band(s, number, rows);

    /* the colour at twice the size: evenly enlarged, and what the net has of it */
    for (row = 0; row < 2 * rows; row++) {
        const float *made = b->made + row / 2 * w * LAST_N + 16 + row % 2 * 4;
        float *r = b->red + row * 2 * w, *u = b->blue + row * 2 * w;
        part = between(row, 2, rows, &a, &c);
        wider(b->red1 + a * w, b->red1 + c * w, part, w, 2, r, room);
        wider(b->blue1 + a * w, b->blue1 + c * w, part, w, 2, u, room);
        for (x = 0; x < w; x++, made += LAST_N)
            for (n = 0; n < 2; n++) {
                u[2 * x + n] += 255.0f * made[2 * n];
                r[2 * x + n] += 255.0f * made[2 * n + 1];
            }
    }
    measure_patches(s, b, from, s->h / s->bands, top);
}

/* and from what it made to the band's place in out; all bands must have been drawn */
static void show_band(sharp *s, int number)
{
    band *b = &s->b[number];
    int from, top, own = s->h / s->bands, w = s->w, row, x, n, a, c;
    float part, *red = b->line[0], *blue = b->line[1], *light = b->line[2], *room = b->line[3];
    float *light_off = b->line[4], *red_off = b->line[5], *blue_off = b->line[6];
    band_rows(s, number, &from, &top);
    for (row = SHARP_TIMES * from; row < SHARP_TIMES * (from + own); row++) {
        const float *made = b->made + (row / 4 - top) * w * LAST_N + row % 4 * 4;
        uint8_t *to = s->out + (size_t)row * (size_t)w * 16;
        for (x = 0; x < w; x++, made += LAST_N)
            for (n = 0; n < 4; n++)
                light[x * 4 + n] = 255.0f * made[n];
        part = between(row, 2, 2 * s->h, &a, &c);
        a -= 2 * top;
        c -= 2 * top;
        wider(b->red + a * 2 * w, b->red + c * 2 * w, part, 2 * w, 2, red, room);
        wider(b->blue + a * 2 * w, b->blue + c * 2 * w, part, 2 * w, 2, blue, room);
        n = w / PATCH;
        part = between(row, SHARP_TIMES * PATCH, s->h / PATCH, &a, &c);
        wider(s->light_off + a * n, s->light_off + c * n, part, n, SHARP_TIMES * PATCH, light_off, room);
        wider(s->red_off + a * n, s->red_off + c * n, part, n, SHARP_TIMES * PATCH, red_off, room);
        wider(s->blue_off + a * n, s->blue_off + c * n, part, n, SHARP_TIMES * PATCH, blue_off, room);
        for (x = 0; x < 4 * w; x++) {
            light[x] += light_off[x];
            red[x] += red_off[x];
            blue[x] += blue_off[x];
        }
        for (x = 0; x < 4 * w; x++, to += 4) {
            to[0] = level(light[x] + 1.402f * red[x]);
            to[1] = level(light[x] - 0.3437f * blue[x] - 0.7143f * red[x]);
            to[2] = level(light[x] + 1.772f * blue[x]);
            to[3] = 255;
        }
    }
}

/* ---- the threads ---------------------------------------------------------------------------- */
/* the first to come has band 1, and so on; band 0 is for the thread that asks */
static void *helper(void *arg)
{
    sharp *s = (sharp *)arg;
    int number;
    host_thread_interactive();
    host_mutex_lock(s->lock);
    number = ++s->alive;
    host_cond_broadcast(s->turn);
    while (!s->quit) {
        void (*work)(sharp *, int) = s->asked[number];
        if (!work) {
            host_cond_wait(s->turn, s->lock, 1000);
            continue;
        }
        s->asked[number] = 0;
        host_mutex_unlock(s->lock);
        work(s, number);
        host_mutex_lock(s->lock);
        s->busy--;
        host_cond_broadcast(s->turn);
    }
    s->alive--;
    host_cond_broadcast(s->turn);
    host_mutex_unlock(s->lock);
    return 0;
}

static void all_bands(sharp *s, void (*work)(sharp *, int))
{
    int n;
    host_mutex_lock(s->lock);
    s->busy = s->threaded;
    for (n = 1; n <= s->threaded; n++)
        s->asked[n] = work;
    host_cond_broadcast(s->turn);
    host_mutex_unlock(s->lock);
    work(s, 0);
    for (n = s->threaded + 1; n < s->bands; n++)     /* what has no thread */
        work(s, n);
    host_mutex_lock(s->lock);
    while (s->busy)
        host_cond_wait(s->turn, s->lock, 1000);
    host_mutex_unlock(s->lock);
}

/* ---- the tables ------------------------------------------------------------------------------ */
/* the film's scenes; 0: it has none */
static int find_scenes(const char *film, int *first)
{
    enum { ALL = sizeof sharp_scenes / sizeof sharp_scenes[0], FILMS = sizeof sharp_films / sizeof sharp_films[0] };
    int f = 0, n = 0;
    while (f < FILMS && strcmp(sharp_films[f], film))
        f++;
    for (*first = 0; *first < ALL && sharp_scenes[*first].film != f; ++*first)
        ;
    while (*first + n < ALL && sharp_scenes[*first + n].film == f)
        n++;
    return n;
}

/* The table of the picture's scene. Where the next scene does not begin with a cut, the two are mixed round there. */
static void use_tables(sharp *s, int number)
{
    int now = s->scenes, last = now + s->scene_count - 1, table, other, layer, k, n, at = 0;
    float part = 0.0f;
    while (now < last && sharp_scenes[now + 1].from <= number)
        now++;
    table = other = sharp_scenes[now].table;
    if (now < last && sharp_scenes[now + 1].turns && sharp_scenes[now + 1].from - number <= TURNING / 2) {
        other = sharp_scenes[now + 1].table;
        part = 0.5f - (float)(sharp_scenes[now + 1].from - number) / TURNING;
    } else if (now > s->scenes && sharp_scenes[now].turns && number - sharp_scenes[now].from < TURNING / 2) {
        other = sharp_scenes[now - 1].table;
        part = 0.5f - (float)(number - sharp_scenes[now].from) / TURNING;
    }
    if (part == s->part && table == s->table && (other == s->other || part == 0.0f))
        return;
    s->table = table;
    s->other = other;
    s->part = part;
    for (layer = 0; layer < LAYERS; layer++)
        for (k = 0; k < 9 * (layer ? N : IN); k++)
            for (n = 0; n < (layer == LAST ? LAST_N : N); n++, at++)
                s->weights[at] = (1.0f - part) * sharp_steps[table][layer * N + n] * (float)sharp_weights[table][at]
                                 + part * sharp_steps[other][layer * N + n] * (float)sharp_weights[other][at];
    for (n = 0; n < SHARP_ADDED; n++)
        s->added[n] = (1.0f - part) * sharp_added[table][n] + part * sharp_added[other][n];
}

#ifdef FF7_FILM_COMPUTE
static int shutter_frame(int number) { return number >= 946 && number <= 1070; }

int sharp_quality(void) { return session_quality; }
int sharp_pace(void) { return pace; }
void sharp_set_pace(int ms) { pace = ms; }

/* whether the full net takes more than three quarters of the time that a picture of such a film is shown: of the two wide
 * films of the ending, or of those with 30 pictures a second */
static int is_too_quick(int w, int h, int rate)
{
    return (double)pace * w * h * rate > 750.0 * 320 * 224;
}

void sharp_shutdown(void)
{
    for (int i = 0; i < SHAPES; ++i) {
        film_gpu_free(session_model[i]);
        film_gpu_free(quick_model[i]);
        session_model[i] = quick_model[i] = NULL;
    }
    session_quality = -1;
}
#endif

#ifdef FF7_FILM_COMPUTE
_Static_assert((int)WINDOW_SHARES == (int)BANDS && (int)WINDOW_AHEAD == (int)SHARP_AHEAD, "a share for each thread");
static void take_share(sharp *s, int n)    { window_take_share(s->window, n); }
static void lay_share(sharp *s, int n)     { window_lay_share(s->window, n); }
static void show_share(sharp *s, int n)    { window_show_share(s->window, s->step, n); }

/* 0: the graphics device gave up */
static int window_picture(sharp *s, const sharp_seen *near, int64_t id, uint8_t *out)
{
    const float *colour;
    int n;
    STAGES;
    for (n = -WINDOW_AHEAD; n <= WINDOW_AHEAD; n++) {
        if (!near[n].rgba || window_has(s->window, id + n))
            continue;
        take_apart(s, near[n].rgba, near[n].scale);
        window_take(s->window, id + n, s->rough, s->light, s->blue, s->red);
        all_bands(s, take_share);
    }
    STAGE(0);
    window_look(s->window, id, s->gpu_input);
    all_bands(s, lay_share);
    STAGE(1);
    s->gpu_output = film_gpu_run(s->gpu, &colour);
    STAGE(2);
    if (!s->gpu_output) {
        window_miss(s->window);
        return 0;
    }
    window_made(s->window, s->gpu_output, colour, out);
    for (s->step = 0; s->step < WINDOW_STEPS - 1; s->step++)
        all_bands(s, show_share);
    STAGE(3);
    all_bands(s, show_share);
    STAGE(4);
    return 1;
}
#endif

int sharp_ahead(const sharp *s)
{
#ifdef FF7_FILM_COMPUTE
    return s->window && s->gpu ? SHARP_AHEAD : 0;
#else
    (void)s;
    return 0;
#endif
}

void sharp_picture(sharp *s, const sharp_seen *near, int64_t id, int number, uint8_t *out)
{
    const uint8_t *rgba = near[0].rgba;
    int scale = near[0].scale;
#ifdef FF7_FILM_COMPUTE
    if (s->window && s->gpu) {
        if (window_picture(s, near, id, out))
            return;
        film_gpu_free(s->gpu);
        s->gpu = NULL;
#ifdef FILM_TEST_REQUIRE_GPU
        abort();
#endif
    }
#endif
    (void)id;
    STAGES;
    use_tables(s, number);
    take_apart(s, rgba, scale);
    STAGE(0);
#if SHARP_INPUTS == 8
    if (s->ignore_prior || number <= 1 || number - 1 != s->prior_number)
        s->available = 0;
#endif
#ifdef FF7_FILM_COMPUTE
    s->gpu_output = NULL;
    /* Legacy manual weights were fitted to the shutter alone. */
    if (s->gpu && (s->library || shutter_frame(number))) {
        all_bands(s, gpu_input_band);
        STAGE(1);
        const float *colour;
        s->gpu_output = film_gpu_run(s->gpu, &colour);
        STAGE(2);
        if (!s->gpu_output) {
            film_gpu_free(s->gpu);
            s->gpu = NULL;
        }
    }
#ifdef FILM_TEST_REQUIRE_GPU
    if ((s->library || (shutter_frame(number) && getenv("FF7_FILM_GPU"))) && !s->gpu_output)
        abort();
#endif
#endif
    s->out = out;
    all_bands(s, draw_band);
    STAGE(3);
    all_bands(s, show_band);
    STAGE(4);
#if SHARP_INPUTS == 8
    /* All workers finished. Reuse the oldest planes for the next decode. */
    float *raw = s->prior_raw[1], *cleaned = s->prior_clean[1];
    s->prior_raw[1] = s->prior_raw[0];
    s->prior_clean[1] = s->prior_clean[0];
    s->prior_raw[0] = s->rough;
    s->prior_clean[0] = s->light;
    s->rough = raw;
    s->light = cleaned;
    s->prior_number = number;
    if (s->available < 2)
        s->available++;
#endif
    if (s->history) {
        steady_picture(s->history, number > 1 && number - 1 == s->previous, s->w, s->h, rgba, out);
        s->previous = number;
    }
}

/* ---- making and freeing ---------------------------------------------------------------------- */
static float *room_for(int *ok, int a, int b, int c)
{
    float *p = (float *)calloc((size_t)a * (size_t)b * (size_t)c, sizeof(float));
    *ok = *ok && p;
    return p;
}

sharp *sharp_new(const char *film, int w, int h, int rate)
{
    sharp *s;
    int i, k, ok = 1, bands = BANDS, rows = h / bands + 2 * BEYOND, lines = h + 2 * ROUND, line = w + 2 * ROUND;
    int first, count = find_scenes(film, &first);
    if (!count || w % PATCH || h % (bands * PATCH) || h / bands < 2 * BEYOND)
        return 0;
    s = (sharp *)calloc(1, sizeof *s);
    if (!s)
        return 0;
    s->w = w;
    s->h = h;
    s->bands = bands;
    s->fused = is_fused();
    s->scenes = first;
    s->scene_count = count;
    s->table = -1;
    use_tables(s, 1);
    if (half_wave[0][0][0] == 0.0f)
        make_waves();
#if SHARP_INPUTS == 8
    s->ignore_prior = getenv("FF7_TEST_NO_PRIOR") != NULL;
    for (i = 0; i < 2; i++) {
        s->prior_raw[i] = room_for(&ok, w, h, 1);
        s->prior_clean[i] = room_for(&ok, w, h, 1);
    }
#endif
    s->rough = room_for(&ok, w, h, 1);
    s->light = room_for(&ok, w, h, 1);
    s->red = room_for(&ok, w / 2, h / 2, 1);
    s->blue = room_for(&ok, w / 2, h / 2, 1);
    for (i = 0; i < 3; i++)
        s->from[i] = room_for(&ok, line, lines, 1);
    s->light_off = room_for(&ok, w / PATCH, h / PATCH, 1);
    s->red_off = room_for(&ok, w / PATCH, h / PATCH, 1);
    s->blue_off = room_for(&ok, w / PATCH, h / PATCH, 1);
    for (i = 0; i < bands; i++) {
        band *b = &s->b[i];
        b->in = room_for(&ok, w + 2, rows + 2, IN);
        b->first = room_for(&ok, w + 2, rows + 2, N);
        b->even = room_for(&ok, w + 2, rows + 2, N);
        b->odd = room_for(&ok, w + 2, rows + 2, N);
        b->made = room_for(&ok, w, rows, LAST_N);
        b->red1 = room_for(&ok, w, rows, 1);
        b->blue1 = room_for(&ok, w, rows, 1);
        b->red = room_for(&ok, 2 * w, 2 * rows, 1);
        b->blue = room_for(&ok, 2 * w, 2 * rows, 1);
        for (k = 0; k < 7; k++)
            b->line[k] = room_for(&ok, 4 * w + 2, 1, 1);
        b->sums = room_for(&ok, line, h / bands + 2 * SQ, 1);
        b->counts = room_for(&ok, line, h / bands + 2 * SQ, 1);
    }
    /* Optional history: disc RGBA, change mask and the last 4x RGBA picture. */
    if (getenv("FF7_STEADY_FILMS"))
        s->history = malloc((size_t)w * h * 69);
    s->lock = host_mutex_new();
    s->turn = host_cond_new();
    if (!ok || !s->lock || !s->turn) {
        sharp_free(s);
        return 0;
    }
#ifdef FF7_FILM_COMPUTE
    if (session_quality > 0) {
        s->library = 1;
        for (int i = 0; i < SHAPES; ++i)
            if (w == shapes[i].w && h == shapes[i].h)
                s->gpu = film_gpu_instance(quick_model[i] && is_too_quick(w, h, rate) ? quick_model[i] : session_model[i],
                                           &s->gpu_input);
        if (!s->gpu) {
            sharp_free(s);
            return NULL;
        }
    } else if (w == 320 && h == 224 && !strcmp(film, "OPENINGE.MOV")) {
        const char *model = getenv("FF7_FILM_GPU");
        if (model && *model)
            s->gpu = film_gpu_new(model, w, h, 0, &s->gpu_input);
    }
    if (s->gpu && film_gpu_inputs(s->gpu) == WINDOW_INPUTS && !(s->window = window_new(w, h))) {
        sharp_free(s);
        return NULL;
    }
#endif
    while (s->threaded < bands - 1 && host_thread_start(helper, s))
        s->threaded++;
    return s;
}

void sharp_free(sharp *s)
{
    int i, k;
    if (!s)
        return;
    if (s->threaded) {
        host_mutex_lock(s->lock);
        while (s->alive < s->threaded)           /* one may not have begun yet */
            host_cond_wait(s->turn, s->lock, 1000);
        s->quit = 1;
        host_cond_broadcast(s->turn);
        while (s->alive)
            host_cond_wait(s->turn, s->lock, 1000);
        host_mutex_unlock(s->lock);
    }
    for (i = 0; i < BANDS; i++) {
        band *b = &s->b[i];
        free(b->in); free(b->first); free(b->even); free(b->odd);
        free(b->made); free(b->red1); free(b->blue1); free(b->red); free(b->blue);
        for (k = 0; k < 7; k++)
            free(b->line[k]);
        free(b->sums); free(b->counts);
    }
#if SHARP_INPUTS == 8
    for (i = 0; i < 2; i++) {
        free(s->prior_raw[i]);
        free(s->prior_clean[i]);
    }
#endif
#ifdef FF7_FILM_COMPUTE
    film_gpu_free(s->gpu);
    window_free(s->window);
#endif
    free(s->history);
    free(s->rough); free(s->light); free(s->red); free(s->blue);
    for (i = 0; i < 3; i++)
        free(s->from[i]);
    free(s->light_off); free(s->red_off); free(s->blue_off);
    if (s->turn)
        host_cond_free(s->turn);
    if (s->lock)
        host_mutex_free(s->lock);
    free(s);
}

#ifdef FF7_FILM_COMPUTE
/* FF7_FILM_AUTO: a folder with other nets than the program's own. 0: no such path */
static int net_path(char *path, size_t size, int quality)
{
    const char *dir = getenv("FF7_FILM_AUTO");
    int len = dir ? snprintf(path, size, "%s/%s", dir, quality == FILM_FULL ? "full.ff7r" : "light.ff7y") : 0;
    return !dir || (len > 0 && (size_t)len < size);
}

static void prepare_quick(void)
{
    char path[4096];
    float *input;
    for (int i = 0; i < SHAPES && net_path(path, sizeof path, FILM_LIGHT); i++)
        if (!quick_model[i] && is_too_quick(shapes[i].w, shapes[i].h, shapes[i].w == 320 ? 30 : 15))
            quick_model[i] = film_gpu_new(getenv("FF7_FILM_AUTO") ? path : NULL, shapes[i].w, shapes[i].h, FILM_LIGHT, &input);
}

/* Each decoder owns its buffers. Replacing these templates leaves open films alone. */
static int prepare_quality(int quality, int check_resources)
{
    const char *dir = getenv("FF7_FILM_AUTO");
    if ((dir && !*dir) || quality < FILM_NONE || quality > FILM_FULL)
        return 0;
    void *models[SHAPES] = {0};
    if (quality) {
        char path[4096];
        if (!net_path(path, sizeof path, quality))
            return 0;
        for (int i = 0; i < SHAPES; ++i) {
            float *input;
            models[i] = film_gpu_new(dir ? path : NULL, shapes[i].w, shapes[i].h, quality, &input);
            if (!models[i])
                goto unavailable;
            // A saved or manual choice bypasses calibration. Check that the
            // largest decoder can actually allocate its pipeline and tensors.
            if (check_resources && shapes[i].w == 640) {
                void *probe = film_gpu_instance(models[i], &input);
                if (!probe)
                    goto unavailable;
                film_gpu_free(probe);
            }
        }
    }
    sharp_shutdown();
    memcpy(session_model, models, sizeof models);
    if (quality == FILM_FULL)
        prepare_quick();
    session_quality = quality;
    return 1;
unavailable:
    for (int i = 0; i < SHAPES; i++)
        film_gpu_free(models[i]);
    return 0;
}

int sharp_select(int quality)
{
    return prepare_quality(quality, 1);
}

/* ---- which net this machine keeps up with --------------------------------------------------------
 * What a picture may take: three quarters of the time it shows, so a quarter stays for the rest of the game. The discs'
 * films have 15 pictures a second. The few in memory have 30 (sharp_new). */
static const struct { int shape; const char *film; int first, count; double budget; } trials[2] = {
    { 0, "OPENINGE.MOV", 990, 12, 50.0 },
    { 1, "ENDING2E.MOV", 20, 8, 50.0 }
};
enum { WARMING = 3 };                            /* pictures before the clock counts: a GPU at rest runs slowly */

static double ms_since(uint64_t start) { return (double)(host_ticks_ns() - start) * 1e-6; }

/* How long a picture takes on the average when one follows the other. That is what counts, not the
 * slowest: mov.c works eight pictures ahead. A hopeless width is given up early. -1: it cannot be done */
static double measure(int trial, const char *path)
{
    str stream;
    str_picture p;
    int shape = trials[trial].shape, w = shapes[shape].w, h = shapes[shape].h;
    enum { RING = 2 * SHARP_AHEAD + 1 };
    int next = trials[trial].first - WARMING, seen = 0, read = 0, n;
    int scale[RING];
    sharp_seen near[RING];
    double sum = 0, budget = trials[trial].budget;
    if (!path || !str_open(&stream, path))
        return -1;
    sharp *s = sharp_new(trials[trial].film, w, h, 15);
    int ahead = s ? sharp_ahead(s) : 0;
    uint8_t *raw = malloc((size_t)w * h * 4 * RING), *out = malloc((size_t)w * h * 64);
    while (s && raw && out && seen < trials[trial].count && str_next(&stream, &p, NULL, NULL)) {
        if (p.number < next - ahead)
            continue;
        if (!read)
            read = p.number;
        if (p.number != read || p.w != w || p.h != h || p.size < CAMERA + 6)
            break;
        const uint8_t *data = p.data + CAMERA;
        uint64_t start = host_ticks_ns();
        if (!mdec_picture(data, p.size - CAMERA, w, h, raw + (size_t)w * h * 4 * (size_t)(read % RING)))
            break;
        scale[read % RING] = data[4] | data[5] << 8;
        if (read++ < next + ahead)
            continue;
        for (n = -ahead; n <= ahead; n++)
            near[ahead + n] = (sharp_seen){ raw + (size_t)w * h * 4 * (size_t)((next + n) % RING), scale[(next + n) % RING] };
        sharp_picture(s, near + ahead, next, next, out);
        if (!s->gpu_output)
            break;
#ifdef FILM_TEST_SLOW_ABOVE
        if (session_quality > FILM_TEST_SLOW_ABOVE)
            host_sleep_ms(60);
#endif
        double took = ms_since(start);
        if (next++ < trials[trial].first) {
            if (took > 8 * budget)
                break;
            continue;
        }
        sum += took;
        seen++;
        if (seen >= 4 && sum > 1.5 * budget * seen)
            break;
    }
    int done = seen == trials[trial].count;
    double mean = seen ? sum / seen : -1;
    free(out);
    free(raw);
    sharp_free(s);
    str_close(&stream);
#ifdef FILM_TEST_TIMING
    fprintf(stderr, "net %d, %s: %.1f ms a picture over %d\n", session_quality, trials[trial].film, mean, seen);
#endif
    return done || mean > budget ? mean : -1;
}

/* A first launch comes with much else to do for the machine, so a near miss is tried again. */
static int keeps_up(const char *const path[2])
{
    for (int i = 0; i < 2; i++) {
        double took = measure(i, path[i]);
        if (took > trials[i].budget && took < 1.3 * trials[i].budget)
            took = measure(i, path[i]);
        if (took < 0 || took > trials[i].budget)
            return 0;
        if (session_quality == FILM_FULL) {      /* what it is too slow for gets the light one */
            pace = (int)ceil(took);
            prepare_quick();
            return 1;
        }
    }
    return 1;
}

/* The light net on the smallest picture, on the GPU alone: a phone's driver takes a device away that a single
 * piece of work keeps busy for seconds, and the game's pictures with it. So no net is tried that this says
 * would take three times what it may. The result is what a point costs; -1: nothing computes */
static double point_cost(void)
{
    enum { SHAPE = 2 };
    char path[4096];
    const float *colour;
    float *input;
    double best = -1;
    int w = shapes[SHAPE].w, h = shapes[SHAPE].h;
    if (!net_path(path, sizeof path, FILM_LIGHT))
        return -1;
    void *model = film_gpu_new(getenv("FF7_FILM_AUTO") ? path : NULL, w, h, FILM_LIGHT, &input);
    void *probe = model ? film_gpu_instance(model, &input) : NULL;
    if (probe) {
        memset(input, 0, (size_t)w * h * film_gpu_inputs(probe) * sizeof(float));
        for (int i = 0; i < 4; i++) {
            uint64_t start = host_ticks_ns();
            if (!film_gpu_run(probe, &colour)) {
                best = -1;
                break;
            }
            double took = ms_since(start);
            if (best < 0 || took < best)
                best = took;
            if (took > 1000)
                break;
        }
        film_gpu_free(probe);
    }
    film_gpu_free(model);
#ifdef FILM_TEST_TIMING
    fprintf(stderr, "probe: %.1f ms\n", best);
#endif
    return best < 0 ? -1 : best / ((double)w * h);
}

static int is_hopeless(double cost, int quality)
{
    for (int i = 0; i < (quality == FILM_FULL ? 1 : 2); i++) {
        int shape = trials[i].shape, times = quality == FILM_FULL ? 3 : 1;     /* the full net has so much more to do */
        if (cost * shapes[shape].w * shapes[shape].h * times > 3 * trials[i].budget)
            return 1;
    }
    return 0;
}

void sharp_calibrate(const char *opening, const char *ending)
{
    const char *dir = getenv("FF7_FILM_AUTO"), *manual = getenv("FF7_FILM_GPU");
    const char *const path[2] = { opening, ending };
    if (session_quality >= 0 || (dir && !*dir) || (manual && *manual) || getenv("FF7_PLAIN_FILMS"))
        return;
    mdec_init();
    double cost = point_cost();
    for (int quality = FILM_FULL; quality > FILM_NONE && cost >= 0; quality--)
        if (!is_hopeless(cost, quality) && prepare_quality(quality, 0) && keeps_up(path))
            return;
    sharp_select(FILM_NONE);
}

int sharp_failed(const sharp *s) { return s->library && !s->gpu; }
#endif
