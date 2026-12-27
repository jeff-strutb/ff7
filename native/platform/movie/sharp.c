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
 * threads. mov.c works ahead. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "host.h"
#include "sharp.h"
#include "sharp_tables.h"

/* A product and its sum may be rounded once, not twice: half the time where the processor has that, and
 * nothing here goes back into the game. */
#pragma clang fp contract(fast)

typedef float four __attribute__((vector_size(16), aligned(4), may_alias));
enum { LANES = 4, IN = 4, N = 16, LAST_N = 24, LAYERS = 7, ADDING = 5, LAST = 6 };
enum { BANDS = 4, BEYOND = 8 };                  /* one a thread; rows past its own that a point of a band can depend on */
enum { TURNING = 10 };                           /* pictures that a table takes to turn into the next */

typedef struct band {
    float *in, *first, *even, *odd;              /* a line of nothing round each */
    float *made;
    float *red1, *blue1, *red, *blue;            /* the colour at the picture's size, and at twice that */
    float *line[7];
} band;

struct sharp {
    int w, h, bands;
    int fused;                                   /* net_row_fused can be used */
    int scenes, scene_count;                     /* the film's, in sharp_scenes */
    float weights[SHARP_WEIGHTS], added[SHARP_ADDED];
    int table, other;                            /* what is in them, and how much of the other */
    float part;
    float *rough, *light, *red, *blue;           /* the picture's parts; the colour at half the size */
    float *from, *sums, *counts;                 /* clean's own */
    float *light_off, *red_off, *blue_off;       /* by patch, what the net's picture lacks */
    band b[BANDS];
    uint8_t *out;

    host_mutex *lock;                            /* the other threads, each with a band */
    host_cond *turn;
    void (*asked[BANDS])(sharp *s, int number);  /* what they are to do for it */
    int busy, quit, alive, threaded;             /* so many still at it; so many there are */
};

/* ---- cleaning -------------------------------------------------------------------------- */
enum { SQ = 8, HALF = SQ / 2, FOURS = SQ / LANES, STEP = 2, ROUND = SQ };
static const float weak_part = 0.6f;             /* of a rounding step: a weaker wave is left out */
/* how coarse each wave is rounded, by row: mdec.c's table */
static const uint8_t coarse[64] = {
     2, 16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38, 22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83
};
static float half_wave[2][HALF][HALF];           /* the even waves and the odd ones, along half a square */

static void make_waves(void)
{
    int n, at;
    for (n = 0; n < SQ; n++)
        for (at = 0; at < HALF; at++)
            half_wave[n % 2][n / 2][at] = (n ? 0.5f : sqrtf(0.125f))
                                          * cosf((float)((2 * at + 1) * n) * 3.14159265f / 16.0f);
}

static inline void to_waves(four r[SQ][FOURS])
{
    four made[SQ][FOURS];
    int f, n, y;
    for (f = 0; f < FOURS; f++)
        for (n = 0; n < HALF; n++) {
            four even = { 0 }, odd = { 0 };
            for (y = 0; y < HALF; y++) {
                even += (r[y][f] + r[SQ - 1 - y][f]) * half_wave[0][n][y];
                odd += (r[y][f] - r[SQ - 1 - y][f]) * half_wave[1][n][y];
            }
            made[2 * n][f] = even;
            made[2 * n + 1][f] = odd;
        }
    memcpy(r, made, sizeof made);
}

static inline void from_waves(four r[SQ][FOURS])
{
    four made[SQ][FOURS];
    int f, n, y;
    for (f = 0; f < FOURS; f++)
        for (y = 0; y < HALF; y++) {
            four even = { 0 }, odd = { 0 };
            for (n = 0; n < HALF; n++) {
                even += r[2 * n][f] * half_wave[0][n][y];
                odd += r[2 * n + 1][f] * half_wave[1][n][y];
            }
            made[y][f] = even + odd;
            made[SQ - 1 - y][f] = even - odd;
        }
    memcpy(r, made, sizeof made);
}

static inline void turn_square(four r[SQ][FOURS])
{
    float a[SQ][SQ], b[SQ][SQ];
    int x, y;
    memcpy(a, r, sizeof a);
    for (y = 0; y < SQ; y++)
        for (x = 0; x < SQ; x++)
            b[x][y] = a[y][x];
    memcpy(r, b, sizeof b);
}

/* a square without its weak waves; the result is how much it counts. weakest is turned, as the waves are */
static float leave_out_weak(four r[SQ][FOURS], const float weakest[64])
{
    float s[64];
    int n, left = 0;
    to_waves(r);
    turn_square(r);
    to_waves(r);
    memcpy(s, r, sizeof s);
    for (n = 0; n < 64; n++) {
        int stays = fabsf(s[n]) >= weakest[n];
        s[n] = stays ? s[n] : 0.0f;
        left += stays;
    }
    memcpy(r, s, sizeof s);
    from_waves(r);
    turn_square(r);
    from_waves(r);
    return 1.0f / (float)left;
}

static int mirrored(int at, int size) { return at < 0 ? -at - 1 : at >= size ? 2 * size - 1 - at : at; }

/* The plane is cut into squares again, at sixteen places other than the disc's, and what they say of a
 * point is put together, those with fewer waves left counting for more. */
static void clean(sharp *s, float *v, int w, int h, int scale)
{
    int line = w + 2 * ROUND, x, y, n, k;
    float weakest[64];
    for (n = 0; n < 64; n++)
        weakest[n] = n ? weak_part * (float)(scale * coarse[n % SQ * SQ + n / SQ]) / 8.0f : 0.0f;
    for (y = 0; y < h + 2 * ROUND; y++)
        for (x = 0; x < line; x++)
            s->from[y * line + x] = v[mirrored(y - ROUND, h) * w + mirrored(x - ROUND, w)];
    memset(s->sums, 0, (size_t)line * (size_t)(h + 2 * ROUND) * sizeof(float));
    memset(s->counts, 0, (size_t)line * (size_t)(h + 2 * ROUND) * sizeof(float));
    for (y = STEP; y < h + ROUND; y += STEP)
        for (x = STEP; x < w + ROUND; x += STEP) {
            four r[SQ][FOURS];
            float much;
            for (n = 0; n < SQ; n++)
                memcpy(r[n], s->from + (y + n) * line + x, sizeof r[n]);
            much = leave_out_weak(r, weakest);
            for (n = 0; n < SQ; n++)
                for (k = 0; k < FOURS; k++) {
                    *(four *)(s->sums + (y + n) * line + x + k * LANES) += r[n][k] * much;
                    *(four *)(s->counts + (y + n) * line + x + k * LANES) += much;
                }
        }
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            n = (y + ROUND) * line + x + ROUND;
            v[y * w + x] = s->sums[n] / s->counts[n];
        }
}

static void take_apart(sharp *s, const uint8_t *rgba)
{
    int x, y, w = s->w, half = w / 2;
    memset(s->red, 0, (size_t)half * (size_t)(s->h / 2) * sizeof(float));
    memset(s->blue, 0, (size_t)half * (size_t)(s->h / 2) * sizeof(float));
    for (y = 0; y < s->h; y++)
        for (x = 0; x < w; x++, rgba += 4) {
            float l = 0.299f * rgba[0] + 0.587f * rgba[1] + 0.114f * rgba[2];
            s->rough[y * w + x] = s->light[y * w + x] = l;
            s->red[y / 2 * half + x / 2] += ((float)rgba[0] - l) / (4.0f * 1.402f);
            s->blue[y / 2 * half + x / 2] += ((float)rgba[2] - l) / (4.0f * 1.772f);
        }
}

/* ---- enlarging evenly ------------------------------------------------------------------- */
/* where a row lies in a plane that is made so many times as high: between first and second */
static float between(int row, int times, int h, int *first, int *second)
{
    float at = ((float)row + 0.5f) / (float)times - 0.5f;
    if (at <= 0.0f) {
        *first = *second = 0;
        return 0.0f;
    }
    *first = (int)at;
    *second = *first + 1 < h ? *first + 1 : *first;
    return at - (float)*first;
}

/* that row, times as wide; room holds w + 2 */
static void wider(const float *a, const float *b, float part, int w, int times, float *to, float *room)
{
    int x, n;
    for (x = 0; x < w; x++)
        room[x + 1] = a[x] + part * (b[x] - a[x]);
    room[0] = room[1];
    room[w + 1] = room[w];
    for (n = 0; n < times; n++) {
        float off = ((float)n + 0.5f) / (float)times - 0.5f, way = off < 0.0f ? off + 1.0f : off;
        const float *left = off < 0.0f ? room : room + 1;
        for (x = 0; x < w; x++)
            to[x * times + n] = left[x] + way * (left[x + 1] - left[x]);
    }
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

/* the net, for a band of the picture */
static void draw_band(sharp *s, int number)
{
    band *b = &s->b[number];
    int from, top, rows = band_rows(s, number, &from, &top), w = s->w, half = w / 2, row, x, n, layer, a, c;
    float part;
    float *red, *blue, *room = b->line[3];
    void (*row_of)(const sharp *, int, const float *, float *) = s->fused ? net_row_fused : net_row;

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
        }
    }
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

void sharp_picture(sharp *s, const uint8_t *rgba, int scale, int number, uint8_t *out)
{
    use_tables(s, number);
    take_apart(s, rgba);
    clean(s, s->light, s->w, s->h, scale);
    clean(s, s->red, s->w / 2, s->h / 2, scale);
    clean(s, s->blue, s->w / 2, s->h / 2, scale);
    s->out = out;
    all_bands(s, draw_band);
    all_bands(s, show_band);
}

/* ---- making and freeing ---------------------------------------------------------------------- */
static float *room_for(int *ok, int a, int b, int c)
{
    float *p = (float *)calloc((size_t)a * (size_t)b * (size_t)c, sizeof(float));
    *ok = *ok && p;
    return p;
}

sharp *sharp_new(const char *film, int w, int h)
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
    s->rough = room_for(&ok, w, h, 1);
    s->light = room_for(&ok, w, h, 1);
    s->red = room_for(&ok, w / 2, h / 2, 1);
    s->blue = room_for(&ok, w / 2, h / 2, 1);
    s->from = room_for(&ok, line, lines, 1);
    s->sums = room_for(&ok, line, lines, 1);
    s->counts = room_for(&ok, line, lines, 1);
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
    }
    s->lock = host_mutex_new();
    s->turn = host_cond_new();
    if (!ok || !s->lock || !s->turn) {
        sharp_free(s);
        return 0;
    }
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
    }
    free(s->rough); free(s->light); free(s->red); free(s->blue);
    free(s->from); free(s->sums); free(s->counts);
    free(s->light_off); free(s->red_off); free(s->blue_off);
    if (s->turn)
        host_cond_free(s->turn);
    if (s->lock)
        host_mutex_free(s->lock);
    free(s);
}
