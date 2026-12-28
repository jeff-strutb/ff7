/* rdr_null.c: the renderer that draws nothing, for runs without a screen. Texture ids and sizes are
 * kept as a real one keeps them, so the game sees the same answers. It never waits.
 *
 * FF7_DISPLAY="15 1 2" has it wait as for a display with a compositor, in real time: a picture must be ready 15 ms
 * before the refresh it is seen at, the GPU takes 1 ms for it and giving it away 2 ms. FF7_REFRESH says how many
 * refreshes there are a second. Every second it tells how old the player's input was when a picture was seen, and how
 * many refreshes had none. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "../../host/host.h"
#include "../rdr.h"

typedef struct tex {
    int w, h;                                 /* 0: the id is free */
} tex;

static int s_open, s_w, s_h;
static tex *s_tex;                            /* by id */
static uint32_t s_cap, s_next;
static uint32_t *s_free;                      /* ids given back */
static uint32_t s_nfree, s_free_cap;

static int live(uint32_t id) { return id && id < s_next && s_tex[id].w; }

static void *grow(void *p, uint32_t *cap, size_t each)
{
    *cap = *cap ? *cap * 2 : 1024;
    p = realloc(p, *cap * each);
    if (!p) {
        fprintf(stderr, "rdr: out of memory\n");
        abort();
    }
    return p;
}

int rdr_open(void *window, int w, int h, int vsync)
{
    (void)window;
    (void)vsync;
    rdr_close();
    s_w = w > 0 ? w : 1;
    s_h = h > 0 ? h : 1;
    s_next = 1;
    s_open = 1;
    return 1;
}

void rdr_close(void)
{
    free(s_tex);
    free(s_free);
    s_tex = NULL;
    s_free = NULL;
    s_cap = s_next = s_nfree = s_free_cap = 0;
    s_open = s_w = s_h = 0;
}

const char *rdr_name(void) { return "null"; }

void rdr_target(int *w, int *h)
{
    *w = s_w;
    *h = s_h;
}

uint32_t rdr_texture(uint32_t id, const uint8_t *rgba, int w, int h)
{
    (void)rgba;
    if (!s_open || w <= 0 || h <= 0)
        return 0;
    if (!live(id)) {
        id = s_nfree ? s_free[--s_nfree] : s_next++;
        if (id >= s_cap)
            s_tex = (tex *)grow(s_tex, &s_cap, sizeof *s_tex);
    }
    s_tex[id].w = w;
    s_tex[id].h = h;
    return id;
}

void rdr_texture_part(uint32_t id, const uint8_t *rgba, int x, int y, int w, int h, int stride)
{
    (void)id; (void)rgba; (void)x; (void)y; (void)w; (void)h; (void)stride;
}

void rdr_texture_free(uint32_t id)
{
    if (!live(id))
        return;
    s_tex[id].w = s_tex[id].h = 0;
    if (s_nfree == s_free_cap)
        s_free = (uint32_t *)grow(s_free, &s_free_cap, sizeof *s_free);
    s_free[s_nfree++] = id;
}

void rdr_begin(void) {}

void rdr_clear(const float rgba[4], int colour, int depth, const int32_t scissor[4])
{
    (void)rgba; (void)colour; (void)depth; (void)scissor;
}

void rdr_draw(const rdr_state *s, int prim, const rdr_vertex *v, int nv, const uint32_t *index, int n)
{
    (void)s; (void)prim; (void)v; (void)nv; (void)index; (void)n;
}

uint32_t rdr_grab(uint32_t id) { return rdr_texture(id, NULL, s_w, s_h); }

/* ---- the display that is not there --------------------------------------------------------------- */
enum { BUFFERS = 3 };
static struct {
    int on;                                   /* 0: not asked yet, -1: none */
    double before, gpu, give, each;           /* milliseconds, as all here */
    double next;                              /* the refresh to come */
    double ready[BUFFERS], looked[BUFFERS];
    int queued;
    double from;                              /* the last look */
    double seen[8], age[8];                   /* the last pictures that were taken: when they are seen, and how old */
    unsigned taken, told;
    int shown, missed, seconds;
    double ages, oldest;
} s_d;

static double ms(void) { return (double)host_ticks_ns() / 1e6; }

static int display(void)
{
    if (!s_d.on) {
        const char *e = getenv("FF7_DISPLAY");
        s_d.on = e && sscanf(e, "%lf %lf %lf", &s_d.before, &s_d.gpu, &s_d.give) >= 1 ? 1 : -1;
        s_d.each = 1000 / host_refresh_hz();
        s_d.next = ms() + s_d.each;
    }
    return s_d.on > 0;
}

/* all refreshes until now */
static void pass(void)
{
    const double now = ms();
    int i;
    for (; s_d.next - s_d.before <= now; s_d.next += s_d.each) {
        if (s_d.queued && s_d.ready[0] <= s_d.next - s_d.before) {
            const double age = s_d.next - s_d.looked[0];
            s_d.seen[s_d.taken % 8] = s_d.next;
            s_d.age[s_d.taken++ % 8] = age;
            s_d.shown++;
            s_d.ages += age;
            s_d.oldest = fmax(s_d.oldest, age);
            for (i = 1; i < s_d.queued; i++) {
                s_d.ready[i - 1] = s_d.ready[i];
                s_d.looked[i - 1] = s_d.looked[i];
            }
            s_d.queued--;
        } else
            s_d.missed++;
        if (s_d.shown + s_d.missed >= host_refresh_hz()) {
            fprintf(stderr, "display: second %d, %d shown, %d missed, %.1f ms from input to display, %.1f at most\n",
                    ++s_d.seconds, s_d.shown, s_d.missed, s_d.shown ? s_d.ages / s_d.shown : 0.0, s_d.oldest);
            s_d.shown = s_d.missed = 0;
            s_d.ages = s_d.oldest = 0;
        }
    }
}

void rdr_present(void)
{
    double until = ms() + s_d.give;
    if (!display())
        return;
    while (ms() < until)
        ;
    rdr_wait();
    s_d.looked[s_d.queued] = s_d.from;
    s_d.ready[s_d.queued++] = ms() + s_d.gpu;
}

void rdr_wait(void)
{
    if (!display())
        return;
    for (pass(); s_d.queued == BUFFERS; pass())
        host_sleep_ms(0);
}

void rdr_looked(void) { s_d.from = ms(); }

int rdr_shown(uint64_t *ago, uint64_t *age)
{
    const double now = ms();
    int new_one = 0;
    *ago = *age = 0;
    for (display(); s_d.told != s_d.taken && s_d.seen[s_d.told % 8] <= now; s_d.told++) {
        *ago = (uint64_t)((now - s_d.seen[s_d.told % 8]) * 1e6);
        *age = (uint64_t)(s_d.age[s_d.told % 8] * 1e6);
        new_one = 1;
    }
    return new_one;
}

int rdr_read(uint8_t *rgba, int w, int h)
{
    (void)rgba; (void)w; (void)h;
    return 0;                                 /* there is no picture */
}
