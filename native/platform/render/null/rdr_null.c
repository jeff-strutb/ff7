/* rdr_null.c: the renderer that draws nothing, for runs without a screen. Texture ids and sizes are
 * kept as a real one keeps them, so the game sees the same answers. It never waits. */
#include <stdio.h>
#include <stdlib.h>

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

void rdr_present(void) {}

int rdr_read(uint8_t *rgba, int w, int h)
{
    (void)rgba; (void)w; (void)h;
    return 0;                                 /* there is no picture */
}
