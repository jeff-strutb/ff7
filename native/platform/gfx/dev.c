/* dev.c: the game's textures.
 *
 * The game's pictures are mostly palette numbers, and it changes the palette of one picture many
 * times in a step. Each palette that is really drawn with gets a texture of its own here, found
 * again by the palette's contents, and the ones not used for longest go when there are many. */
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "dev.h"
#include "letters.h"
#include "os.h"
#include "../os/quick_io.h"
#include "ahead.h"
#include "backdrop.h"
#include "../render/rdr.h"

#define VARIANTS 48

typedef struct variant {
    uint64_t hash;
    uint32_t rdr;
    uint32_t used;                               /* the step that drew it last */
    int shares;                                  /* it is the texture's whole */
} variant;

typedef struct texture {
    int w, h;
    int kind;                                    /* 0 free, 1 indexed, 2 argb, 3 screen */
    int colours;                                  /* how many of the palette's colours it can use */
    uint8_t *index;
    uint32_t *argb;
    uint32_t pal[256];
    uint64_t hash;
    int dirty;
    int number;                                  /* of the palette, in its picture; -1: not known */
    uint64_t name;                               /* backdrop_name; 0: not worked out */
    variant whole;                               /* a backdrop's page drawn anew, for every palette that is as it was */
    variant var[VARIANTS];
    int nvar;
    uint32_t next_free;
} texture;

static texture **s_tex;
static uint32_t s_ntex, s_cap, s_free;
static uint8_t *s_rgba;
static size_t s_rgba_cap;

/* rdr textures that a recorded step may still show */
typedef struct doomed { uint32_t rdr, step; } doomed;
static doomed *s_doomed;
static int s_ndoomed, s_doomed_cap;

uint32_t gfx_step_no = 1;

static void *need(void *p, size_t n)
{
    p = realloc(p, n);
    if (!p)
        ff7_die("out of memory for a picture (%zu bytes)", n);
    return p;
}

static void doom(uint32_t rdr, uint32_t used)
{
    if (!rdr)
        return;
    if (s_ndoomed == s_doomed_cap) {
        s_doomed_cap = s_doomed_cap ? s_doomed_cap * 2 : 256;
        s_doomed = need(s_doomed, (size_t)s_doomed_cap * sizeof *s_doomed);
    }
    s_doomed[s_ndoomed].rdr = rdr;
    s_doomed[s_ndoomed++].step = used;
}

void gfx_picture_free(uint32_t rdr_id) { doom(rdr_id, gfx_step_no); }

void gfx_textures_step(uint32_t step)
{
    int i, n = 0;
    for (i = 0; i < s_ndoomed; i++) {
        if (step - s_doomed[i].step > 2)
            rdr_texture_free(s_doomed[i].rdr);
        else
            s_doomed[n++] = s_doomed[i];
    }
    s_ndoomed = n;
}

static texture *get(uint32_t t)
{
    return t && t <= s_ntex && s_tex[t - 1]->kind ? s_tex[t - 1] : NULL;
}

static uint32_t make(int kind, int w, int h)
{
    texture *x;
    uint32_t t;
    ahead_bar();
    if (s_free) {
        t = s_free;
        s_free = s_tex[t - 1]->next_free;
    } else {
        if (s_ntex == s_cap) {
            s_cap = s_cap ? s_cap * 2 : 256;
            s_tex = need(s_tex, s_cap * sizeof *s_tex);
        }
        s_tex[s_ntex++] = need(NULL, sizeof **s_tex);
        t = s_ntex;
    }
    x = s_tex[t - 1];
    memset(x, 0, sizeof *x);
    x->kind = kind;
    x->w = w;
    x->h = h;
    x->dirty = 1;
    x->number = -1;
    return t;
}

uint32_t gfx_texture_indexed(int w, int h, const uint8_t *index)
{
    uint32_t t = make(1, w, h);
    texture *x = s_tex[t - 1];
    size_t i, n = (size_t)w * (size_t)h;
    int top = 0;
    x->index = need(NULL, n + 1);
    memcpy(x->index, index, n);
    for (i = 0; i < n; i++)
        if (index[i] > top)
            top = index[i];
    x->colours = top + 1;
    return t;
}

uint32_t gfx_texture_argb(int w, int h, const uint32_t *argb)
{
    uint32_t t = make(2, w, h);
    texture *x = s_tex[t - 1];
    size_t n = (size_t)w * (size_t)h * 4;
    x->argb = need(NULL, n + 4);
    memcpy(x->argb, argb, n);
    return t;
}

uint32_t gfx_texture_screen(void)
{
    return make(3, 0, 0);
}

/* The palettes that this step has changed, as they were, for a step that is done over (ahead.h). */
typedef struct was_palette { uint32_t t, pal[256]; int number; } was_palette;
static was_palette *s_was;
static int s_nwas, s_was_cap;

static void keep_palette(uint32_t t)
{
    if (!ahead_wanted())
        return;
    if (s_nwas == s_was_cap) {
        s_was_cap = s_was_cap ? s_was_cap * 2 : 64;
        s_was = need(s_was, (size_t)s_was_cap * sizeof *s_was);
    }
    s_was[s_nwas].t = t;
    s_was[s_nwas].number = s_tex[t - 1]->number;
    memcpy(s_was[s_nwas++].pal, s_tex[t - 1]->pal, sizeof s_was->pal);
}

void gfx_palettes_ahead(int back)
{
    while (back && s_nwas) {                     /* the last change first */
        const was_palette *w = &s_was[--s_nwas];
        texture *x = get(w->t);
        if (x) {
            memcpy(x->pal, w->pal, sizeof x->pal);
            x->number = w->number;
            x->dirty = 1;
        }
    }
    s_nwas = 0;
}

void gfx_texture_palette(uint32_t t, int first, int n, const uint32_t *argb)
{
    texture *x = get(t);
    if (!x || x->kind != 1 || first < 0 || first >= 256 || n <= 0)
        return;
    if (n > 256 - first)
        n = 256 - first;
    if (memcmp(x->pal + first, argb, (size_t)n * 4)) {
        keep_palette(t);
        memcpy(x->pal + first, argb, (size_t)n * 4);
        x->dirty = 1;
    }
}

void gfx_texture_palette_is(uint32_t t, int number)
{
    texture *x = get(t);
    if (x && x->number != number) {
        keep_palette(t);
        x->number = number;
    }
}

static void doom_variant(variant *v)
{
    if (!v->shares)
        doom(v->rdr, v->used);
}

void gfx_texture_free(uint32_t t)
{
    texture *x = get(t);
    int i;
    if (!x)
        return;
    ahead_bar();
    for (i = 0; i < x->nvar; i++)
        doom_variant(&x->var[i]);
    doom(x->whole.rdr, x->whole.used);
    free(x->index);
    free(x->argb);
    x->index = NULL;
    x->argb = NULL;
    x->kind = 0;
    x->nvar = 0;
    x->next_free = s_free;
    s_free = t;
    if (gfx_st.texture == t)
        gfx_st.texture = 0;
}

static uint64_t palette_hash(const texture *x)
{
    uint64_t h = 0xcbf29ce484222325ull;
    int i;
    for (i = 0; i < x->colours; i++) {
        h ^= x->pal[i] & 0xffffff;
        h *= 0x100000001b3ull;
    }
    return h;
}

/* key: index 0 (or alpha 0) is not drawn. white: only the shape. premul: the colours are already
 * multiplied by the picture's own alpha. */
static uint32_t upload(const texture *x, int key, int white, int premul)
{
    size_t i, n = (size_t)x->w * (size_t)x->h;
    uint8_t *d;
    if (n * 4 > s_rgba_cap) {
        s_rgba_cap = n * 4;
        s_rgba = need(s_rgba, s_rgba_cap);
    }
    d = s_rgba;
    if (x->kind == 1) {
        uint8_t p[256][4];
        int k;
        for (k = 0; k < 256; k++) {
            p[k][0] = white ? 255 : (uint8_t)(x->pal[k] >> 16);
            p[k][1] = white ? 255 : (uint8_t)(x->pal[k] >> 8);
            p[k][2] = white ? 255 : (uint8_t)x->pal[k];
            p[k][3] = 255;
        }
        if (key)
            memset(p[0], 0, 4);
        for (i = 0; i < n; i++, d += 4)
            memcpy(d, p[x->index[i]], 4);
    } else {
        for (i = 0; i < n; i++, d += 4) {
            uint32_t c = x->argb[i], a = c >> 24;
            uint32_t r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255;
            if (white)
                r = g = b = 255;
            if (premul) {
                r = r * a / 255;
                g = g * a / 255;
                b = b * a / 255;
            }
            if (key && !(c & 0xffffff))
                a = 0;
            d[0] = (uint8_t)r;
            d[1] = (uint8_t)g;
            d[2] = (uint8_t)b;
            d[3] = (uint8_t)a;
        }
    }
    {
        uint32_t id = rdr_texture(0, s_rgba, x->w, x->h);
        check_texture(id, s_rgba, x->w, x->h);
        return id;
    }
}

/* ---- a field's backdrop, drawn anew (backdrop.h) ----
 * A new page takes the place of the game's: every tile lies where it lay, twice as large. It was drawn from the colours the
 * field came with. Where a script has changed a palette since then (a lamp that pulses, an alarm), the drawing follows it. */
static const backdrop_page *new_page(texture *x, int *share)
{
    if (backdrops() <= 0 || x->w != BACKDROP_PAGE || x->h != BACKDROP_PAGE || x->kind > 2)
        return NULL;
    if (!x->name)
        x->name = x->kind == 1 ? backdrop_name(x->index) : backdrop_name_direct(x->argb);
    return backdrop_look(x->name, share);
}

enum { SAME = 9 };                               /* the screen's format has rounded a colour by up to so much */

static int has_changed(const uint8_t *was, uint32_t now)
{
    return abs(was[0] - (int)(now >> 16 & 255)) > SAME || abs(was[1] - (int)(now >> 8 & 255)) > SAME ||
           abs(was[2] - (int)(now & 255)) > SAME;
}

/* a colour of the drawing where the game's went from was to now: less light dims it, more is added */
static int followed(int drawn, int was, int now)
{
    const int v = now <= was ? drawn * (now + 2) / (was + 2) : drawn + now - was;
    return v > 255 ? 255 : v;
}

/* whether the palette has other colours than the field came with, at a point that is drawn with it */
static int is_other(const texture *x, const backdrop_page *p)
{
    int i;
    if (x->kind != 1)
        return 0;
    if (p->mixed || x->number < 0)
        return 1;
    for (i = 0; i < BACKDROP_PAGE * BACKDROP_PAGE; i++)
        if (p->was[i * 4 + 3] == x->number + 1 && has_changed(p->was + i * 4, x->pal[x->index[i]]))
            return 1;
    return 0;
}

/* The common case: the page as it was drawn, with the points that have other colours now. */
static void page_as_drawn(const texture *x, const backdrop_page *p, int other)
{
    enum { N = BACKDROP_PAGE, A = BACKDROP_ART };
    int i, q, c;
    memcpy(s_rgba, p->art, (size_t)A * A * 4);
    for (i = 0; other && i < N * N; i++) {
        const uint8_t *was = p->was + i * 4;
        const uint32_t now = x->pal[x->index[i]];
        if (!was[3] || (!p->mixed && x->number >= 0 && was[3] != x->number + 1) || !has_changed(was, now))
            continue;
        for (q = 0; q < 4; q++) {
            uint8_t *d = s_rgba + ((size_t)(i / N * 2 + q / 2) * A + (size_t)(i % N * 2 + q % 2)) * 4;
            for (c = 0; c < 3 && d[3]; c++)
                d[c] = (uint8_t)followed(d[c], was[c], (int)(now >> (16 - 8 * c) & 255));
        }
    }
}

/* ... one that comes in over the old page, or is half seen through */
static void page_between(const texture *x, const backdrop_page *p, int share, int premul, int other)
{
    enum { N = BACKDROP_PAGE, A = BACKDROP_ART };
    int i, q, c, most = 0;
    if (x->kind == 2)                            /* a page of light may be half seen through: so is the new one */
        for (i = 0; i < N * N; i++)
            most = (int)(x->argb[i] >> 24) > most ? (int)(x->argb[i] >> 24) : most;
    for (i = 0; i < N * N; i++) {
        const uint8_t *was = p->was + i * 4;
        const uint32_t now = x->kind == 1 ? x->pal[x->index[i]] : x->argb[i];
        const int old[3] = { (int)(now >> 16 & 255), (int)(now >> 8 & 255), (int)(now & 255) };
        const int turned = other && was[3] && has_changed(was, now), full = x->kind == 1 ? 255 : most;
        for (q = 0; q < 4; q++) {
            const size_t at = ((size_t)(i / N * 2 + q / 2) * A + (size_t)(i % N * 2 + q % 2)) * 4;
            const uint8_t *from = p->art + at, *shape = share * 2 >= BACKDROP_ALL ? from : was;
            uint8_t *d = s_rgba + at;
            d[3] = (uint8_t)(shape[3] ? full : 0);
            for (c = 0; c < 3; c++) {
                int v = from[3] ? turned ? followed(from[c], was[c], old[c]) : from[c] : old[c];
                if (share < BACKDROP_ALL && was[3])
                    v = old[c] + (v - old[c]) * share / BACKDROP_ALL;
                d[c] = (uint8_t)(!d[3] ? 0 : premul ? v * full / 255 : v);
            }
        }
    }
}

static uint32_t upload_page(const texture *x, const backdrop_page *p, int share, int premul, int other)
{
    enum { A = BACKDROP_ART };
    uint32_t id;
    if ((size_t)A * A * 4 > s_rgba_cap) {
        s_rgba_cap = (size_t)A * A * 4;
        s_rgba = need(s_rgba, s_rgba_cap);
    }
    if (x->kind == 1 && share >= BACKDROP_ALL)
        page_as_drawn(x, p, other);
    else
        page_between(x, p, share, premul, other);
    id = rdr_texture(0, s_rgba, A, A);
    check_texture(id, s_rgba, A, A);
    return id;
}

/* The palettes of a page are many, and most stay as they were: those share one texture. */
static void draw_page(texture *x, variant *v, const backdrop_page *p, int share, int premul)
{
    const uint64_t h = (uint64_t)share * 2 + !!premul + 1;
    int i, n = 0;
    if (is_other(x, p)) {
        const uint64_t own = v->hash;            /* a palette may change in every step: what it was before goes at once */
        for (i = 0; i < x->nvar; i++)
            if (!x->var[i].shares && x->var[i].hash != own && x->var[i].used + 2 < gfx_step_no)
                doom_variant(&x->var[i]);
            else
                x->var[n++] = x->var[i];
        x->nvar = n;
        for (i = 0; i < n && x->var[i].hash != own; i++)
            ;
        x->var[i].rdr = upload_page(x, p, share, premul, 1);
        return;
    }
    if (x->whole.hash != h) {
        const uint64_t own = v->hash;
        doom(x->whole.rdr, x->whole.used);
        for (i = 0; i < x->nvar; i++)            /* they showed the one that goes */
            if (!x->var[i].shares)
                x->var[n++] = x->var[i];
        x->nvar = n;
        for (i = 0; i < n && x->var[i].hash != own; i++)
            ;
        v = &x->var[i];
        x->whole.hash = h;
        x->whole.rdr = upload_page(x, p, share, premul, 0);
    }
    v->shares = 1;
    v->rdr = x->whole.rdr;
}

/* Where the picture with this hash is, or is to be made (then its rdr is 0). */
static variant *find(texture *x, uint64_t h)
{
    int i, old = 0;
    for (i = 0; i < x->nvar; i++) {
        if (x->var[i].hash == h) {
            x->var[i].used = gfx_step_no;
            return &x->var[i];
        }
        if (x->var[i].used < x->var[old].used)
            old = i;
    }
    if (x->nvar < VARIANTS)
        i = x->nvar++;
    else {
        i = old;
        doom_variant(&x->var[i]);
    }
    x->var[i].hash = h;
    x->var[i].used = gfx_step_no;
    x->var[i].rdr = 0;
    x->var[i].shares = 0;
    return &x->var[i];
}

uint32_t gfx_texture_letters(uint32_t t, int times)
{
    texture *x = get(t);
    variant *v;
    uint8_t shade[256] = { 0 }, *cover, *larger;
    int i, most = 1, n;
    if (!x || x->kind != 1 || times < 1)
        return 0;
    if (x->dirty) {
        x->hash = palette_hash(x);
        x->dirty = 0;
    }
    if (times > LETTERS_MOST)
        times = LETTERS_MOST;
    v = find(x, (x->hash + (uint64_t)times) * 8 + 4);        /* 4: no other picture with a palette has it */
    if (v->rdr)
        return v->rdr;
    n = x->w * x->h;
    for (i = 1; i < x->colours; i++)             /* index 0 is not drawn */
        shade[i] = (uint8_t)(x->pal[i] >> 8);
    for (i = 0; i < n; i++)
        if (shade[x->index[i]] > most)
            most = shade[x->index[i]];
    cover = need(NULL, (size_t)n);
    larger = need(NULL, (size_t)n * (size_t)(times * times) * 5);       /* the shades, and behind them the picture */
    for (i = 0; i < n; i++)
        cover[i] = (uint8_t)(shade[x->index[i]] * 255 / most);
    if (letters_larger(larger, cover, x->w, x->h, times)) {
        const int all = n * times * times;
        uint8_t *d = larger + all;
        for (i = 0; i < all; i++, d += 4) {
            d[0] = d[1] = d[2] = (uint8_t)(larger[i] * most / 255);
            d[3] = larger[i];
        }
        v->rdr = rdr_texture(0, larger + all, x->w * times, x->h * times);
        check_texture(v->rdr, larger + all, x->w * times, x->h * times);
    }
    free(cover);
    free(larger);
    return v->rdr;
}

uint32_t gfx_texture_use(uint32_t t, int key, int white, int premul, int *own_alpha)
{
    texture *x = get(t);
    const backdrop_page *page;
    variant *v;
    uint64_t h;
    int share = 0;
    *own_alpha = 0;
    if (!x)
        return 0;
    if (x->kind == 3) {
        if (!x->nvar)
            return 0;
        x->var[0].used = gfx_step_no;
        return x->var[0].rdr;
    }
    if (x->kind == 2) {
        *own_alpha = 1;
        h = 0;
    } else {
        premul = 0;
        if (x->dirty) {
            x->hash = palette_hash(x);
            x->dirty = 0;
        }
        h = white ? 0 : x->hash;
    }
    h = h * 8 + (uint64_t)(!!key + 2 * !!white + 4 * !!premul);
    page = white ? NULL : new_page(x, &share);
    if (page)
        h = (h ^ (uint64_t)(x->number + 2) << 8 ^ (uint64_t)share) * 0x9e3779b97f4a7c15ull;
    v = find(x, h);
    if (!v->rdr && page) {
        draw_page(x, v, page, share, premul);
        v = find(x, h);                          /* it may lie elsewhere now */
    } else if (!v->rdr)
        v->rdr = upload(x, key, white, premul);
    if (v->shares)
        x->whole.used = gfx_step_no;
    return v->rdr;
}

/* frame.c fills it */
uint32_t *gfx_texture_slot(uint32_t t)
{
    texture *x = get(t);
    if (!x || x->kind != 3)
        return NULL;
    if (!x->nvar) {
        x->nvar = 1;
        x->var[0].rdr = 0;
    }
    x->var[0].used = gfx_step_no;
    return &x->var[0].rdr;
}

/* The pictures as the game gave them, under their numbers; what is drawn with is made from them again. The
 * picture taken from the screen is only in the renderer, and is read back from there. */
void gfx_textures_quick(quick_io *q)
{
    uint32_t t, n;
    if (!q->saving)
        for (t = 1; t <= s_ntex; t++)
            gfx_texture_free(t);
    n = (uint32_t)quick_int(q, (int)s_ntex);
    if (!q->saving && !q->bad) {
        if (n > s_cap) {
            s_cap = n;
            s_tex = need(s_tex, s_cap * sizeof *s_tex);
        }
        for (; s_ntex < n; s_ntex++)
            s_tex[s_ntex] = need(NULL, sizeof **s_tex);
        s_ntex = n;
    }
    quick_bytes(q, &s_free, sizeof s_free);
    for (t = 0; t < n && !q->bad; t++) {
        texture *x = s_tex[t];
        size_t size;
        if (!q->saving)
            memset(x, 0, sizeof *x), x->number = -1;
        x->kind = quick_int(q, x->kind);
        x->next_free = (uint32_t)quick_int(q, (int)x->next_free);
        if (!x->kind)
            continue;
        x->w = quick_int(q, x->w);
        x->h = quick_int(q, x->h);
        x->colours = quick_int(q, x->colours);
        x->dirty = 1;
        size = (size_t)x->w * (size_t)x->h;
        if (x->kind == 1) {
            quick_bytes(q, x->pal, sizeof x->pal);
            if (!q->saving)
                x->index = need(NULL, size + 1);
            quick_bytes(q, x->index, size);
        } else if (x->kind == 2) {
            if (!q->saving)
                x->argb = need(NULL, size * 4 + 4);
            quick_bytes(q, x->argb, size * 4);
        } else {
            uint8_t *rgba = NULL;
            int w = 0, h = 0;
            if (q->saving && x->nvar && x->var[0].rdr)
                rgba = gfx_read_texture(x->var[0].rdr, &w, &h);
            w = quick_int(q, w);
            h = quick_int(q, h);
            if (!q->saving && w > 0 && h > 0)
                rgba = need(NULL, (size_t)w * (size_t)h * 4);
            if (rgba)
                quick_bytes(q, rgba, (size_t)w * (size_t)h * 4);
            if (!q->saving && rgba) {
                x->nvar = 1;
                x->var[0].used = gfx_step_no;
                x->var[0].rdr = rdr_texture(0, rgba, w, h);
            }
            free(rgba);
        }
    }
}

void gfx_dev_close(void)
{
    uint32_t t;
    int i;
    for (t = 1; t <= s_ntex; t++)
        gfx_texture_free(t);
    for (i = 0; i < s_ndoomed; i++)
        rdr_texture_free(s_doomed[i].rdr);
    s_ndoomed = 0;
}
