/* frame.c: the recorded steps, their blending, and the time they are shown for.
 *
 * Every mode of the game takes 60 steps a second, and a display may show more pictures than that or
 * fewer. A step's draws are recorded here with the thing they belong to. When the step ends, each
 * thing is looked for in the step before it, and until the next step is due every frame of the
 * display shows positions between the two. What has no partner (a new object, another count of
 * vertices, a cut of the camera) is shown where it is.
 *
 * A battle's menu lies over its scene and has steps of its own, one for each tick (gfx_over). Its messages have
 * them too, but lie within the scene, in gaps that are left for them there. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "check.h"
#include "dev.h"
#include "../host/host.h"
#include "os.h"
#include "pause.h"
#include "../touch/touch.h"
#include "../os/quick_io.h"
#include "ahead.h"
#include "late.h"
#include "../render/rdr.h"

gfx_state gfx_st;
gfx_view_t gfx_view = { 0, 0, 640, 480 };
int gfx_space = -1, gfx_boxed, gfx_floor, gfx_letters;

enum { OP_CLEAR, OP_DRAW, OP_GAP };
typedef struct op {
    uint8_t kind, colour, depth;                 /* CLEAR */
    uint8_t space, noclip;
    uint8_t gap;                                 /* GAP: its number; upper layer: to be shown in that one of the lower */
    int prim;
    float rgba[4];
    rdr_state st;
    int vx, vy, vw, vh;
    float border[4];                             /* a field's, when border[2] is not 0 */
    float zoom, move[2];                         /* where it was seen */
    uint32_t v0, nv, i0, ni;
} op;

/* one object, or one sprite of a group: what is paired with the step before */
typedef struct thing {
    uint64_t sig;
    uint32_t v0, nv;
    float x, y;                                  /* its middle on the screen */
    float at[3];                                 /* its middle before the eye, which is known behind it too */
    float size;                                  /* how far its corners are from there on the mean; plain: on the screen */
    uint8_t seen;                                /* the middle is known: nothing of it is behind the eye */
    uint8_t deep;                                /* it has perspective */
    uint8_t whole;                               /* an object, not a sprite */
    uint8_t named;                               /* it said which one it is: GFX_NAMED */
    uint8_t plain;                               /* a flat sprite without a picture: only its shape tells it from others */
    uint8_t taken;
    uint8_t old;                                 /* left from an earlier step that was not cleared away */
    int32_t next;                                /* the next with the same sig */
} thing;

typedef struct step {
    op *ops; uint32_t nop, cop;
    gfx_rv *v; uint32_t nv, cv;
    uint32_t *ix; uint32_t ni, ci;
    thing *t; uint32_t nt, ct;
} step;

/* steps that follow one another */
typedef struct layer {
    step s[3];
    int rec, last, before;                       /* being recorded; shown now; the one before it */
    double start, end;                           /* the ticks in which it goes from the one before to the one shown */
    float part;                                  /* how far the picture shown last was on that way */
} layer;
static layer s_under = { .last = 1, .before = 2, .part = 1 };          /* all there is, but for a battle's menu */
static layer s_over = { .last = 1, .before = 2, .part = 1 };
static layer *s_on = &s_under;                   /* what is drawn now goes there */
static int s_in_gap;
static int s_under_len;                          /* the ticks of the lower one's step when its time has not begun, or 0 */

static rdr_vertex *s_out;
static uint32_t s_cout;

#define ROOM(p, n, cap, want)                                                                 \
    do {                                                                                      \
        if ((n) + (want) > (cap)) {                                                           \
            (cap) = ((n) + (want)) * 2 + 256;                                                 \
            (p) = realloc((p), (size_t)(cap) * sizeof *(p));                                  \
            if (!(p))                                                                         \
                ff7_die("out of memory for a step's draws");                                  \
        }                                                                                     \
    } while (0)

/* ---- recording ------------------------------------------------------------------------- */

static float s_down;                             /* how much lower a field's picture is shown than drawn */
static float s_border[4];
static float s_zoom = 1, s_move[2];              /* and how much larger, and where */
static int s_whole;                              /* it reaches all rows, whatever the viewport says */
gfx_view_t gfx_seen = { 0, 0, 640, 480 };

/* The window shows this part of the space the field is drawn in, from now on. */
static void see(float x0, float y0, float zoom)
{
    s_zoom = zoom;
    s_move[0] = gfx_view.x0 - x0 * zoom;
    s_move[1] = gfx_view.y0 - y0 * zoom;
    gfx_seen.x0 = x0;
    gfx_seen.y0 = y0;
    gfx_seen.x1 = x0 + (gfx_view.x1 - gfx_view.x0) / zoom;
    gfx_seen.y1 = y0 + (gfx_view.y1 - gfx_view.y0) / zoom;
}

static void border(float x0, float y0, float x1, float y1)
{
    s_border[0] = x0 * s_zoom + s_move[0];
    s_border[1] = y0 * s_zoom + s_move[1];
    s_border[2] = x1 * s_zoom + s_move[0];
    s_border[3] = y1 * s_zoom + s_move[1];
}

static gfx_view_t s_was;                         /* gfx_field_from's */
static float s_part = 1;

void gfx_field_from(const gfx_view_t *was, float part)
{
    s_was = *was;
    s_part = part;
}

void gfx_field(const gfx_view_t *borders, const gfx_fill *fill)
{
    const float wide = gfx_view.x1 - gfx_view.x0, high = gfx_view.y1 - gfx_view.y0;
    float x = gfx_view.x0, y = gfx_view.y0 - 16, zoom = 1, w;
    s_down = 16;
    if (fill && wide > 640) {                    /* a window of the original's shape shows what the original did */
        float h, a, b;
        zoom = 1 + (gfx_field_zoom(fill->most) - 1) * fill->share;
        w = wide / zoom;
        h = high / zoom;
        a = fminf(fill->x0, fill->x1 - w);
        b = fmaxf(fill->x0, fill->x1 - w);
        x = fminf(fmaxf(320 - w / 2, a), b);
        y = fminf(fmaxf(224 + fill->down - h / 2, y), y + high - h);
    }
    if (s_part < 1) {
        x = s_was.x0 + (x - s_was.x0) * s_part;
        y = s_was.y0 + (y - s_was.y0) * s_part;
        w = s_was.x1 - s_was.x0;
        zoom = wide / (w + (wide / zoom - w) * s_part);
        s_part = 1;
    }
    see(x, y, zoom);
    border(fminf(borders->x0, 0), fminf(borders->y0, 0), fmaxf(borders->x1, 640), fmaxf(borders->y1, 448));
}

float gfx_field_zoom(float wide)
{
    float zoom = (gfx_view.x1 - gfx_view.x0) / wide;
    return zoom < 1 ? 1 : zoom > 2 ? 2 : zoom;
}

void gfx_whole(float zoom)
{
    see(320 + (gfx_view.x0 - 320) / zoom, 240 + (gfx_view.y0 - 240) / zoom, zoom);
    s_whole = 1;
}

/* what is drawn from now on has the size it has elsewhere */
static void plain(void)
{
    s_zoom = 1;
    s_whole = 0;
    s_move[0] = 0;
    s_move[1] = s_down;
    memset(s_border, 0, sizeof s_border);
}

void gfx_field_windows(void) { plain(); }

static void wipe(step *s) { s->nop = s->nv = s->ni = s->nt = 0; }

static op *new_op(int kind)
{
    step *s = &s_on->s[s_on->rec];
    op *o;
    ROOM(s->ops, s->nop, s->cop, 1);
    o = &s->ops[s->nop++];
    memset(o, 0, sizeof *o);
    o->kind = (uint8_t)kind;
    o->gap = (uint8_t)s_in_gap;
    o->v0 = s->nv;
    o->i0 = s->ni;
    o->vx = gfx_st.vx;
    o->vy = gfx_st.vy;
    o->vw = gfx_st.vw;
    o->vh = gfx_st.vh;
    if (gfx_floor && o->vy + o->vh == gfx_floor)
        o->vh = 480 - o->vy;
    if (o->vy > 0)
        o->vy += (int)s_down;
    if (s_whole) {
        o->vy = 0;
        o->vh = 480;
    }
    memcpy(o->border, s_border, sizeof o->border);
    o->zoom = s_zoom;
    memcpy(o->move, s_move, sizeof o->move);
    return o;
}

void gfx_clear(int colour, int depth, const float rgba[4])
{
    op *o;
    if (!colour && !depth)
        return;
    if (colour && depth)                         /* nothing under it will be seen again */
        wipe(&s_on->s[s_on->rec]);
    o = new_op(OP_CLEAR);
    o->colour = (uint8_t)colour;
    o->depth = (uint8_t)depth;
    memcpy(o->rgba, rgba, sizeof o->rgba);
}

static uint64_t mix(uint64_t h, uint64_t v)
{
    h ^= v;
    h *= 0x9e3779b97f4a7c15ull;
    return h ^ (h >> 29);
}

static void rgba_of(uint8_t d[4], uint32_t c)
{
    d[0] = (uint8_t)(c >> 16);
    d[1] = (uint8_t)(c >> 8);
    d[2] = (uint8_t)c;
    d[3] = (uint8_t)(c >> 24);
}

static void new_thing(step *s, uint64_t sig, uint32_t v0, uint32_t nv, int whole, int picture)
{
    thing *t;
    uint32_t i;
    float x = 0, y = 0;
    ROOM(s->t, s->nt, s->ct, 1);
    t = &s->t[s->nt++];
    memset(t, 0, sizeof *t);
    t->sig = sig;
    t->v0 = v0;
    t->nv = nv;
    t->whole = (uint8_t)whole;
    t->seen = 1;
    if (whole) {
        for (i = v0; i < v0 + nv; i++) {
            const gfx_rv *v = &s->v[i];
            t->at[0] += (v->x - 320 * v->w) / (float)nv;
            t->at[1] += (v->y - 240 * v->w) / (float)nv;
            t->at[2] += v->w * 320 / (float)nv;
        }
        for (i = v0; i < v0 + nv; i++) {
            const gfx_rv *v = &s->v[i];
            t->size += (fabsf(v->x - 320 * v->w - t->at[0]) + fabsf(v->y - 240 * v->w - t->at[1]) +
                        fabsf(v->w * 320 - t->at[2])) / (float)nv;
        }
    }
    for (i = v0; i < v0 + nv; i++) {
        const gfx_rv *v = &s->v[i];
        if (v->w != 1.0f)
            t->deep = 1;
        if (v->w <= 1e-6f) {
            t->seen = 0;
            break;
        }
        x += v->x / v->w;
        y += v->y / v->w;
    }
    if (t->seen && nv) {
        t->x = x / (float)nv;
        t->y = y / (float)nv;
    }
    t->plain = !whole && !picture && !t->deep;
    if (t->plain)
        for (i = v0; i < v0 + nv; i++)
            t->size += (fabsf(s->v[i].x - t->x) + fabsf(s->v[i].y - t->y)) / (float)nv;
}

/* A flat quad of one colour and no picture that reaches across the whole of the game's screen is a
 * fade, a flash or a bar at its edge: it goes to the window's edges. */
static void find_edges(gfx_rv *v, int n)
{
    float x0 = v[0].x, x1 = x0, y0 = v[0].y, y1 = y0;
    int i, all;
    uint8_t e = 0;
    for (i = 0; i < n; i++) {
        if (v[i].w != 1.0f || memcmp(v[i].rgba, v[0].rgba, 4))
            return;
        x0 = fminf(x0, v[i].x);
        x1 = fmaxf(x1, v[i].x);
        y0 = fminf(y0, v[i].y);
        y1 = fmaxf(y1, v[i].y);
    }
    for (i = 0; i < n; i++)                      /* a rectangle, upright */
        if ((v[i].x != x0 && v[i].x != x1) || (v[i].y != y0 && v[i].y != y1))
            return;
    all = x0 <= 1 && x1 >= 639;
    if (all) {
        e = GFX_EDGE_L | GFX_EDGE_R;
        if (y0 <= 17 && y1 >= 463)               /* the field's screen has 16 rows of black at both ends */
            e |= GFX_EDGE_T | GFX_EDGE_B;
        else if (y0 <= 0)
            e |= GFX_EDGE_T;
        else if (y1 >= 479)
            e |= GFX_EDGE_B;
    } else if (y0 <= 0 && y1 >= 479) {
        e = GFX_EDGE_T | GFX_EDGE_B;
        if (x0 <= 0)
            e |= GFX_EDGE_L;
        else if (x1 >= 639)
            e |= GFX_EDGE_R;
        else
            return;
    } else
        return;
    for (i = 0; i < n; i++)
        v[i].edge = (uint8_t)((v[i].x == x0 ? e & GFX_EDGE_L : e & GFX_EDGE_R) |
                              (v[i].y == y0 ? e & GFX_EDGE_T : e & GFX_EDGE_B));
}

/* the game's states as rdr.h's; how the vertex colours must change for them comes back */
typedef struct tint { int premul, opaque; } tint;
static tint to_rdr(rdr_state *r, const gfx_state *g, int own_alpha)
{
    tint t = { 0, 1 };
    memset(r, 0, sizeof *r);
    r->blend = RDR_BLEND_NONE;
    r->linear = g->linear;
    r->clamp = g->clamp;
    r->depth_test = g->ztest;
    r->depth_write = g->zwrite;
    r->wireframe = g->wire;
    r->cull = g->cull == GFX_CULL_CW ? RDR_CULL_FRONT : g->cull == GFX_CULL_CCW ? RDR_CULL_BACK : RDR_CULL_NONE;
    if (g->blend) {
        if (g->dst == GFX_INV_SRC_ALPHA && g->src == GFX_SRC_ALPHA) {
            r->blend = RDR_BLEND_ALPHA;
            t.opaque = 0;
        } else if (g->src == GFX_INV_SRC && g->dst == GFX_ONE) {
            r->blend = RDR_BLEND_SUBTRACT;
            t.premul = 1;                        /* a faded one takes less away */
        } else if (g->dst == GFX_ONE) {
            r->blend = RDR_BLEND_ADD;
            t.premul = g->src == GFX_SRC_ALPHA;
        }
    }
    if (g->atest) {
        r->alpha_test = 1;
        r->alpha_ref = g->aref;
        t.opaque = 0;
        t.premul = t.premul ? 2 : 0;             /* the alpha is still to be tested */
    } else if (g->texture && (g->key || own_alpha))
        r->alpha_test = 1;                       /* what the key takes away has alpha 0 */
    return t;
}

static uint8_t mul(uint8_t a, uint8_t b) { return (uint8_t)((a * b + 127) / 255); }

/* the row from which on a colour laid over the picture goes to the window's lower edge */
static int in_scene(void) { return gfx_floor && gfx_st.vy + gfx_st.vh == gfx_floor; }      /* a battle's, not its menu */
static float lowest(void) { return s_down > 0 ? 447 : in_scene() ? (float)gfx_floor - 1 : 479; }

/* 1 for a rectangle over the game's whole picture: a fade, a flash, a colour laid over all.
 * v: its four corners; at: where it begins and ends, x0 y0 x1 y1. */
static int covers(const gfx_rv *v, float at[4])
{
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    int i;
    for (i = 0; i < 4; i++) {
        if (v[i].w <= 0)
            return 0;
        x0 = fminf(x0, v[i].x / v[i].w);
        x1 = fmaxf(x1, v[i].x / v[i].w);
        y0 = fminf(y0, v[i].y / v[i].w);
        y1 = fmaxf(y1, v[i].y / v[i].w);
    }
    /* (a battle opens with bars that part, and one effect lays its colour in strips that end a pixel early) */
    if (x0 > 1 || x1 < (in_scene() ? 638 : 639) || (y1 - y0 < 300 && !in_scene()))
        return 0;
    for (i = 0; i < 4; i++) {                    /* upright and with a corner at each end */
        float x = v[i].x / v[i].w, y = v[i].y / v[i].w;
        if ((x - x0 > 0.01f && x1 - x > 0.01f) || (y - y0 > 0.01f && y1 - y > 0.01f))
            return 0;
    }
    at[0] = x0;
    at[1] = y0;
    at[2] = x1;
    at[3] = y1;
    return 1;
}

/* Such a plain rectangle covers the window too. */
static void cover_window(gfx_rv *v)
{
    float at[4], x0, y0, x1, y1;
    int i;
    if (!covers(v, at))
        return;
    x0 = at[0];
    y0 = at[1];
    x1 = at[2];
    y1 = at[3];
    for (i = 0; i < 4; i++) {
        float x = v[i].x / v[i].w, y = v[i].y / v[i].w;
        x = x - x0 < 1 ? fminf(x0, (gfx_view.x0 - s_move[0]) / s_zoom - 1) : fmaxf(x1, (gfx_view.x1 - s_move[0]) / s_zoom + 1);
        if (y - y0 < 1)
            y = y0 <= 1 ? fminf(y0, (gfx_view.y0 - s_move[1]) / s_zoom - 1) : y0;
        else
            y = y1 >= lowest() ? fmaxf(y1, (gfx_view.y1 - s_move[1]) / s_zoom + 1) : y1;
        v[i].x = x * v[i].w;
        v[i].y = y * v[i].w;
    }
}

static void record(const gfx_call *c, const gfx_state *g, uint32_t rdr_id, int own_alpha, int specular)
{
    step *s = &s_on->s[s_on->rec];
    op *o;
    tint t;
    gfx_rv *v;
    int i, k, each, spread, item, n = c->index ? c->ni : c->nv, flat = 0, per = c->prim == GFX_LINES ? 2 : 3;
    uint64_t sig;

    if (c->nv <= 0 || n < per)
        return;
    n -= n % per;
    if (g->flat && c->prim == GFX_TRIANGLES)     /* a face takes the colour of its first corner */
        for (i = 0; i < n && !flat; i += 3) {
            uint32_t a = c->v[c->index ? c->index[i] : i].argb;
            flat = c->v[c->index ? c->index[i + 1] : i + 1].argb != a ||
                   c->v[c->index ? c->index[i + 2] : i + 2].argb != a;
        }

    o = new_op(OP_DRAW);
    t = to_rdr(&o->st, g, own_alpha);
    o->st.texture = rdr_id;
    o->prim = RDR_TRIANGLES;
    o->noclip = (uint8_t)c->noclip;
    o->space = (uint8_t)(gfx_space >= 0 ? gfx_space : gfx_boxed ? GFX_SPACE_BOX : GFX_SPACE_OPEN);

    if (c->prim == GFX_LINES) {                  /* quads one of the game's pixels wide */
        ROOM(s->v, s->nv, s->cv, (uint32_t)n * 2);
        ROOM(s->ix, s->ni, s->ci, (uint32_t)n * 3);
        for (i = 0; i < n; i += 2) {
            gfx_vtx a = c->v[c->index ? c->index[i] : i], b = c->v[c->index ? c->index[i + 1] : i + 1], *m = NULL;
            float dx, dy, l;
            uint32_t base = s->nv - o->v0;
            if (a.w < 1e-3f && b.w < 1e-3f)
                continue;
            m = a.w < 1e-3f ? &a : b.w < 1e-3f ? &b : NULL;
            if (m) {                             /* one end behind the eye: moved to the front of it */
                const gfx_vtx *q = m == &a ? &b : &a;
                float f = (q->w - 1e-3f) / (q->w - m->w);
                m->x = q->x + (m->x - q->x) * f;
                m->y = q->y + (m->y - q->y) * f;
                m->z = q->z + (m->z - q->z) * f;
                m->w = 1e-3f;
            }
            dx = b.x / b.w - a.x / a.w;
            dy = b.y / b.w - a.y / a.w;
            l = sqrtf(dx * dx + dy * dy);
            if (l < 1e-3f) {
                dx = 1;
                dy = 0;
            } else {
                dx /= l;
                dy /= l;
            }
            for (k = 0; k < 4; k++) {
                const gfx_vtx *q = k < 2 ? &a : &b;
                float side = k & 1 ? 0.5f : -0.5f, along = k < 2 ? -0.5f : 0.5f;
                v = &s->v[s->nv++];
                memset(v, 0, sizeof *v);
                v->x = q->x + (dx * along - dy * side + 0.5f) * q->w;
                v->y = q->y + (dy * along + dx * side + 0.5f) * q->w;
                v->z = q->z;
                v->w = q->w;
                v->u = q->u;
                v->v = q->v;
                rgba_of(v->rgba, specular ? q->spec : q->argb);
            }
            s->ix[s->ni++] = base;
            s->ix[s->ni++] = base + 1;
            s->ix[s->ni++] = base + 2;
            s->ix[s->ni++] = base + 2;
            s->ix[s->ni++] = base + 1;
            s->ix[s->ni++] = base + 3;
        }
        o->st.cull = RDR_CULL_NONE;
    } else {
        int out = flat || !c->index ? n : c->nv;
        ROOM(s->v, s->nv, s->cv, (uint32_t)out);
        ROOM(s->ix, s->ni, s->ci, (uint32_t)n);
        for (i = 0; i < out; i++) {
            const gfx_vtx *q = &c->v[flat && c->index ? c->index[i] : i];
            uint32_t col = q->argb;
            if (specular)
                col = q->spec;
            else if (flat)
                col = c->v[c->index ? c->index[i - i % 3] : i - i % 3].argb;
            v = &s->v[s->nv + (uint32_t)i];
            memset(v, 0, sizeof *v);
            v->x = q->x;
            v->y = q->y;
            v->z = q->z;
            v->w = q->w;
            v->u = q->u;
            v->v = q->v;
            rgba_of(v->rgba, col);
        }
        for (i = 0; i < n; i++) {
            uint32_t x = flat || !c->index ? (uint32_t)i : c->index[i];
            s->ix[s->ni++] = x < (uint32_t)out ? x : 0;
        }
        if (!rdr_id && c->index && !flat && out % 4 == 0 && o->space != GFX_SPACE_STRETCH)
            for (i = 0; i < out; i += 4)
                cover_window(&s->v[s->nv + (uint32_t)i]);
        s->nv += (uint32_t)out;
    }
    o->nv = s->nv - o->v0;
    o->ni = s->ni - o->i0;

    for (i = (int)o->v0; i < (int)s->nv; i++) {
        v = &s->v[i];
        v->pair = -1;
        v->x = v->x * s_zoom + s_move[0] * v->w;
        v->y = v->y * s_zoom + s_move[1] * v->w;
        /* flat pictures are never cut at the near or the far plane */
        if (c->noclip) {
            if (v->z < 0)
                v->z = 0;
            if (v->z > v->w)
                v->z = v->w;
        }
        if (own_alpha)
            v->rgba[3] = 255;                    /* the picture's alpha takes the vertex's place */
        if (t.premul && !own_alpha)
            for (k = 0; k < 3; k++)
                v->rgba[k] = mul(v->rgba[k], v->rgba[3]);
        if (t.opaque)
            v->rgba[3] = 255;
    }

    /* what it is, for the step after this one */
    spread = flat && c->index;                   /* its corners stand in the order of the index then */
    item = c->item;
    if (!item && c->nv <= 4 && !g->specular && (c->v[0].spec & 0xfe000000u) == GFX_NAMED)
        item = c->nv;                            /* a single face that says which one it is */
    each = !item || c->nv % item ? 0 : spread ? n / (c->nv / item) : item;
    if (each && c->prim == GFX_TRIANGLES && o->nv % (uint32_t)each == 0) {
        for (i = 0; i < (int)o->nv; i += each) {
            float at[4];
            uint32_t name = g->specular ? 0 : c->v[spread ? c->index[i] : i].spec;
            v = &s->v[o->v0 + (uint32_t)i];
            sig = mix(g->texture, o->st.blend);
            sig = mix(sig, (uint64_t)each);
            if (g->texture && (name & 0xff000000u) != GFX_FACE)
                for (k = 0; k < each; k++) {
                    uint64_t uv;
                    memcpy(&uv, &v[k].u, 8);
                    sig = mix(sig, uv);
                }
            else if (!g->texture && !spread)
                find_edges(v, each);
            if (!g->texture && each == 4 && covers(v, at))
                sig = mix(sig, 0xc0fe7);         /* a colour over all goes only with another, not with a spark */
            k = (name & 0xff000000u) == GFX_NAMED;
            if (k || (name & 0xff000000u) == GFX_FACE)
                sig = mix(sig, name);
            new_thing(s, sig, o->v0 + (uint32_t)i, (uint32_t)each, 0, g->texture != 0);
            s->t[s->nt - 1].named = (uint8_t)k;
        }
    } else if (o->nv)
        new_thing(s, mix(mix(c->object, o->nv), (uint64_t)specular), o->v0, o->nv, 1, g->texture != 0);
}

/* how many of the window's pixels a pixel of the game is wide, rounded up. More than four look no better. */
static int letters_times(void)
{
    int w = 0, h = 0, n;
    rdr_target(&w, &h);
    n = (int)ceilf((float)w / (gfx_view.x1 - gfx_view.x0) - 0.05f);
    return n < 1 ? 1 : n > 4 ? 4 : n;
}

void gfx_draw(const gfx_call *c)
{
    gfx_state g = gfx_st;
    int own = 0, i, any = 0, premul;
    uint32_t id = 0;
    if (g.texture) {
        premul = g.blend && (g.src == GFX_SRC_ALPHA || g.src == GFX_INV_SRC) && g.dst == GFX_ONE;
        if (gfx_letters && (id = gfx_texture_letters(g.texture, letters_times())) != 0)
            g.linear = g.clamp = 1;              /* own stays 0: the shadows keep the strength they are given */
        else
            id = gfx_texture_use(g.texture, g.key, 0, premul, &own);
    }
    record(c, &g, id, own, 0);

    if (!g.specular)
        return;
    for (i = 0; i < c->nv && !any; i++)
        any = (c->v[i].spec & 0xffffff) != 0;
    if (!any)
        return;
    /* the highlight is added on top, in the picture's shape */
    if (g.texture)
        id = gfx_texture_use(g.texture, g.key, 1, 0, &own);
    g.blend = 1;
    g.src = GFX_ONE;
    g.dst = GFX_ONE;
    g.atest = 0;
    g.zwrite = 0;
    record(c, &g, id, 0, 1);
}

void gfx_line(float x0, float y0, float x1, float y1, uint32_t argb)
{
    gfx_state keep = gfx_st;
    gfx_vtx v[2];
    gfx_call c;
    memset(v, 0, sizeof v);
    memset(&c, 0, sizeof c);
    v[0].x = x0;
    v[0].y = y0;
    v[1].x = x1;
    v[1].y = y1;
    v[0].w = v[1].w = 1;
    v[0].argb = v[1].argb = argb | 0xff000000u;
    c.object = 0x11e;
    c.prim = GFX_LINES;
    c.v = v;
    c.nv = 2;
    c.noclip = 1;
    gfx_st.texture = 0;
    gfx_st.blend = gfx_st.atest = gfx_st.ztest = gfx_st.zwrite = gfx_st.specular = 0;
    gfx_draw(&c);
    gfx_st = keep;
}

void gfx_picture(uint32_t rdr_id, float x0, float y0, float x1, float y1, float u, float v)
{
    static const uint16_t ix[6] = { 0, 1, 2, 2, 1, 3 };
    gfx_state g;
    gfx_vtx q[4];
    gfx_call c;
    int i;
    memset(&g, 0, sizeof g);
    memset(q, 0, sizeof q);
    memset(&c, 0, sizeof c);
    for (i = 0; i < 4; i++) {
        q[i].x = i & 1 ? x1 : x0;
        q[i].y = i & 2 ? y1 : y0;
        q[i].u = i & 1 ? u : 0;
        q[i].v = i & 2 ? v : 0;
        q[i].w = 1;
        q[i].argb = 0xffffffffu;
    }
    g.linear = g.clamp = 1;
    g.cull = GFX_CULL_NONE;
    c.object = 0xf117;
    c.prim = GFX_TRIANGLES;
    c.v = q;
    c.nv = 4;
    c.index = ix;
    c.ni = 6;
    c.noclip = 1;
    record(&c, &g, rdr_id, 0, 0);
}

void gfx_film(uint32_t rdr_id, int w, int h, float x0, float y0, float x1, float y1, float strength,
              const float at[4])
{
    step *s = &s_on->s[s_on->rec];
    uint32_t n = s->nop;
    gfx_picture(rdr_id, x0, y0, x1, y1, 1, 1);
    if (s->nop > n) {
        s->ops[s->nop - 1].st.film_w = (uint16_t)w;
        s->ops[s->nop - 1].st.film_h = (uint16_t)h;
        s->ops[s->nop - 1].st.film = strength;
        memcpy(s->ops[s->nop - 1].st.film_at, at, sizeof s->ops->st.film_at);
    }
}

/* ---- pairing ----------------------------------------------------------------------------- */

typedef struct cell { uint64_t sig; int32_t first, last, was, now, all, head, mine, mine_last; } cell;
static cell *s_cell;
static uint32_t s_ncell;

static cell *find(uint64_t sig, int add)
{
    uint32_t i = (uint32_t)(sig >> 17) & (s_ncell - 1);
    for (;; i = (i + 1) & (s_ncell - 1)) {
        cell *c = &s_cell[i];
        if (!c->was && !c->now) {
            if (!add)
                return NULL;
            c->sig = sig;
            c->first = c->last = c->head = c->mine = c->mine_last = -1;
            return c;
        }
        if (c->sig == sig)
            return c;
    }
}

static void join(step *now, thing *t, thing *p)
{
    uint32_t i;
    for (i = 0; i < t->nv; i++)
        now->v[t->v0 + i].pair = (int32_t)(p->v0 + i);
    p->taken = 1;
}

/* how far it may go in one step before it counts as another thing */
static float reach(const thing *t)
{
    if (t->whole || t->named)
        return (gfx_view.x1 - gfx_view.x0) * 0.25f;
    return t->deep ? 120.0f : 48.0f;
}

static float apart(const thing *a, const thing *b)
{
    float dx = a->x - b->x, dy = a->y - b->y;
    if (!a->seen || !b->seen)
        return 0;
    return sqrtf(dx * dx + dy * dy);
}

/* Two faces of a model, corner by corner: how far the corners lie apart on the mean, with what their colours
 * differ by; and how much the face would be twisted on the way from one to the other. The next face of a model
 * has its middle close by, but not its corners. */
static float unlike(const step *now, const thing *t, const step *was, const thing *p, float *twist)
{
    float dx[6], dy[6], mx = 0, my = 0, far = 0, x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    int i, k, n = (int)t->nv, colour = 0;
    for (i = 0; i < n; i++) {
        const gfx_rv *a = &now->v[t->v0 + (uint32_t)i], *b = &was->v[p->v0 + (uint32_t)i];
        float x = a->x / a->w, y = a->y / a->w;
        dx[i] = x - b->x / b->w;
        dy[i] = y - b->y / b->w;
        far += sqrtf(dx[i] * dx[i] + dy[i] * dy[i]);
        mx += dx[i] / (float)n;
        my += dy[i] / (float)n;
        x0 = x < x0 ? x : x0;
        x1 = x > x1 ? x : x1;
        y0 = y < y0 ? y : y0;
        y1 = y > y1 ? y : y1;
        for (k = 0; k < 3; k++)
            colour += abs((int)a->rgba[k] - (int)b->rgba[k]);
    }
    *twist = 0;
    for (i = 0; i < n; i++) {
        float d = sqrtf((dx[i] - mx) * (dx[i] - mx) + (dy[i] - my) * (dy[i] - my));
        *twist = d > *twist ? d : *twist;
    }
    *twist /= 4 + 0.4f * (x1 - x0 > y1 - y0 ? x1 - x0 : y1 - y0);      /* more than 1: another face */
    return far / (float)n + (float)colour / (float)n * 0.25f;
}

/* a face of a model, which can be compared so */
static int face(const thing *t) { return t->deep && t->seen && !t->whole && !t->named && t->nv <= 6; }

static float between(const thing *a, const thing *b)
{
    float x = a->at[0] - b->at[0], y = a->at[1] - b->at[1], z = a->at[2] - b->at[2];
    return sqrtf(x * x + y * y + z * z);
}

/* A model has moved so far in one step, seen from the eye, that it is another one, or the camera cut. Its middle
 * on the screen says nothing when it is close to the eye or partly behind it. */
static int leapt(const thing *t, const thing *p)
{
    float far = sqrtf(t->at[0] * t->at[0] + t->at[1] * t->at[1] + t->at[2] * t->at[2]);
    return between(t, p) > 0.6f * (far + t->size);
}

/* Two plain shapes of so different a size that they are not the same one. */
static int resized(const thing *t, const thing *p)
{
    return t->plain && p->plain && fmaxf(t->size, p->size) > 2 * fminf(t->size, p->size) + 24;
}

/* the nearest of those that show the same */
static void join_nearest(step *now, thing *t, step *was, int32_t first)
{
    float best = reach(t);
    thing *p = NULL;
    int32_t k;
    for (k = first; k >= 0; k = was->t[k].next) {
        thing *q = &was->t[k];
        float d, twist = 0;
        if (q->taken || q->seen != t->seen || resized(t, q))
            continue;
        d = apart(t, q);
        if (d > best)
            continue;
        if (face(t) && face(q)) {
            d = unlike(now, t, was, q, &twist);
            if (twist > 1)
                continue;
        }
        if (d <= best) {
            best = d;
            p = q;
            if (d == 0)
                break;
        }
    }
    if (p)
        join(now, t, p);
}

/* A face that has just turned to the eye has no partner, but its corners are also corners of faces that were
 * there: they come from where those come from. So the model stays closed. */
typedef struct corner { int32_t v; } corner;
static corner *s_corner;
static uint32_t s_ncorner;

static uint32_t corner_at(const step *s, const gfx_rv *v)
{
    uint32_t p[4], i;
    memcpy(p, &v->x, 12);
    memcpy(p + 3, &v->w, 4);
    i = (uint32_t)(mix(mix(mix(0, p[0]), p[1]), (uint64_t)p[2] << 32 | p[3]) >> 20) & (s_ncorner - 1);
    for (; s_corner[i].v >= 0; i = (i + 1) & (s_ncorner - 1)) {
        const gfx_rv *o = &s->v[s_corner[i].v];
        if (o->x == v->x && o->y == v->y && o->z == v->z && o->w == v->w)
            break;
    }
    return i;
}

static void close_models(step *now)
{
    uint32_t i, k, lone = 0, want = 1024;
    for (i = 0; i < now->nt; i++)
        lone += face(&now->t[i]) && !now->t[i].old && now->v[now->t[i].v0].pair < 0;
    if (!lone)
        return;
    while (want < now->nv * 2)
        want *= 2;
    if (want > s_ncorner) {
        free(s_corner);
        s_corner = malloc((size_t)want * sizeof *s_corner);
        if (!s_corner)
            ff7_die("out of memory for pairing");
        s_ncorner = want;
    }
    memset(s_corner, 0xff, (size_t)s_ncorner * sizeof *s_corner);
    for (i = 0; i < now->nt; i++) {
        const thing *t = &now->t[i];
        if (!face(t) || t->old || now->v[t->v0].pair < 0)
            continue;
        for (k = t->v0; k < t->v0 + t->nv; k++) {
            uint32_t c = corner_at(now, &now->v[k]);
            if (s_corner[c].v < 0)
                s_corner[c].v = (int32_t)k;
        }
    }
    for (i = 0; i < now->nt; i++) {
        const thing *t = &now->t[i];
        if (!face(t) || t->old || now->v[t->v0].pair >= 0)
            continue;
        for (k = t->v0; k < t->v0 + t->nv; k++) {
            uint32_t c = corner_at(now, &now->v[k]);
            if (s_corner[c].v >= 0) {
                now->v[k].pair = now->v[s_corner[c].v].pair;
                now->v[k].edge |= GFX_PLACE;
            }
        }
    }
}

/* One model drawn at several places, as the pieces of a road are: when the first is left behind, the others are
 * each one place further on in the order. The order is moved to where it fits best; one that has a much nearer
 * partner than that takes it. */
static void pair_copies(step *now, step *was, const cell *c, int *objects, int *jumped)
{
    int32_t list[256], k, i;
    int n = 0, shift = 0, s, j;
    float least = 1e30f;
    for (k = c->head; k >= 0; k = was->t[k].next)
        list[n++] = k;
    for (j = 0; j < 9; j++) {                    /* 0, 1, -1, 2, ... */
        float sum = 0;
        int m = 0, at = 0;
        s = j & 1 ? (j + 1) / 2 : -(j / 2);
        for (i = c->mine; i >= 0; i = now->t[i].next, at++)
            if (at + s >= 0 && at + s < n) {
                sum += between(&now->t[i], &was->t[list[at + s]]);
                m++;
            }
        if (m && m * 2 >= (n < c->now ? n : c->now) && sum / (float)m < least * 0.9f) {
            least = sum / (float)m;
            shift = s;
        }
    }
    for (i = c->mine, j = shift; i >= 0; i = now->t[i].next, j++) {
        thing *t = &now->t[i], *p = NULL;
        float best = 1e30f;
        for (s = 0; s < n; s++) {
            float d;
            if (was->t[list[s]].taken)
                continue;
            d = between(t, &was->t[list[s]]) * (s == j ? 0.5f : 1);
            if (d < best) {
                best = d;
                p = &was->t[list[s]];
            }
        }
        if (!p || (best > least * 3 + 1 && j >= n))      /* a new one */
            continue;
        ++*objects;
        if (leapt(t, p))
            ++*jumped;
        else
            join(now, t, p);
    }
}

/* 1 when the camera cut */
static int pair_steps(step *now, step *was)
{
    uint32_t i, want = 64;
    int objects = 0, jumped = 0;

    while (want < (now->nt + was->nt) * 2 + 2)
        want *= 2;
    if (want > s_ncell) {
        free(s_cell);
        s_cell = malloc((size_t)want * sizeof *s_cell);
        if (!s_cell)
            ff7_die("out of memory for pairing");
        s_ncell = want;
    }
    memset(s_cell, 0, (size_t)s_ncell * sizeof *s_cell);
    for (i = 0; i < was->nt; i++) {
        cell *c;
        was->t[i].taken = 0;
        was->t[i].next = -1;
        if (was->t[i].old)
            continue;
        c = find(was->t[i].sig, 1);
        if (c->last >= 0)
            was->t[c->last].next = (int32_t)i;
        else
            c->first = c->head = (int32_t)i;
        c->last = (int32_t)i;
        c->was++;
        c->all++;
    }
    for (i = 0; i < now->nt; i++)
        if (!now->t[i].old) {
            cell *c = find(now->t[i].sig, 1);
            now->t[i].next = -1;
            if (c->mine_last >= 0)
                now->t[c->mine_last].next = (int32_t)i;
            else
                c->mine = (int32_t)i;
            c->mine_last = (int32_t)i;
            c->now++;
        }

    for (i = 0; i < now->nt; i++) {
        thing *t = &now->t[i];
        cell *c = t->old ? NULL : find(t->sig, 0);
        if (!c || !c->was)
            continue;
        if (t->whole && t->deep && c->all > 1 && c->all <= 256) {      /* one model at several places: all of them at once */
            if (c->mine == (int32_t)i)
                pair_copies(now, was, c, &objects, &jumped);
            continue;
        }
        if (c->was == c->now) {                  /* the same ones, in the same order */
            thing *p = &was->t[c->first];
            float d = apart(t, p), twist = 0;
            if (face(t) && face(p))
                unlike(now, t, was, p, &twist);
            c->first = p->next;
            c->was--;                            /* both counts go down together */
            c->now--;
            if (!c->was)                         /* keep the cell in the table */
                c->was = c->now = -1;
            if (t->whole && t->deep) {
                int far = leapt(t, p);
                objects++;
                jumped += far;
                if (!far)
                    join(now, t, p);
                continue;
            }
            if (t->named && t->deep && t->seen && p->seen) {
                objects++;
                jumped += d > reach(t);
            }
            if (twist > 1 || resized(t, p) || (p->taken && face(t))) {      /* as many as before, but not the same ones */
                if (c->all <= 256)
                    join_nearest(now, t, was, c->head);
            }
            else if (t->named || d <= reach(t))  /* the ground stays closed: all of it goes, or nothing */
                join(now, t, p);
        } else if (c->was > 0 && c->was <= 256) {     /* some came or went: the nearest one */
            join_nearest(now, t, was, c->head);
        }
    }

    if (jumped * 3 <= objects)
        for (i = 0; i < now->nt; i++)            /* ground that has just turned to the eye: at its place only */
            if (now->t[i].named && !now->t[i].old && now->v[now->t[i].v0].pair < 0) {
                uint32_t k;
                for (k = 0; k < now->t[i].nv; k++)
                    now->v[now->t[i].v0 + k].edge = GFX_LATE;
            }
    close_models(now);
    if (jumped * 3 > objects)                    /* the camera cut: nothing in the scene is blended */
        for (i = 0; i < now->nt; i++)
            if (now->t[i].deep) {
                uint32_t k;
                for (k = 0; k < now->t[i].nv; k++)
                    now->v[now->t[i].v0 + k].pair = -1;
            }
    return jumped * 3 > objects;
}

/* A step that did not clear the screen drew over the picture that was there. */
static void put_under(step *now, const step *was)
{
    uint32_t i;
    if (!was->nop || was->nop + now->nop > 20000 || was->nv + now->nv > 2000000)
        return;
    ROOM(now->ops, now->nop, now->cop, was->nop);
    ROOM(now->v, now->nv, now->cv, was->nv);
    ROOM(now->ix, now->ni, now->ci, was->ni);
    ROOM(now->t, now->nt, now->ct, was->nt);
    memmove(now->ops + was->nop, now->ops, now->nop * sizeof *now->ops);
    memmove(now->v + was->nv, now->v, now->nv * sizeof *now->v);
    memmove(now->ix + was->ni, now->ix, now->ni * sizeof *now->ix);
    memmove(now->t + was->nt, now->t, now->nt * sizeof *now->t);
    memcpy(now->ops, was->ops, was->nop * sizeof *now->ops);
    memcpy(now->v, was->v, was->nv * sizeof *now->v);
    memcpy(now->ix, was->ix, was->ni * sizeof *now->ix);
    memcpy(now->t, was->t, was->nt * sizeof *now->t);
    for (i = was->nop; i < was->nop + now->nop; i++) {
        now->ops[i].v0 += was->nv;
        now->ops[i].i0 += was->ni;
    }
    for (i = 0; i < was->nop; i++)               /* only the new one's gaps are filled */
        if (now->ops[i].kind == OP_GAP) {
            now->ops[i].kind = OP_DRAW;
            now->ops[i].gap = 0;
        }
    for (i = was->nt; i < was->nt + now->nt; i++)
        now->t[i].v0 += was->nv;
    for (i = 0; i < was->nv; i++) {
        now->v[i].pair = -1;
        now->v[i].edge &= (uint8_t)~GFX_LATE;
    }
    for (i = 0; i < was->nt; i++)
        now->t[i].old = 1;
    now->nop += was->nop;
    now->nv += was->nv;
    now->ni += was->ni;
    now->nt += was->nt;
}

/* the same picture stays: nothing of it moves */
static void rest(step *s)
{
    uint32_t i;
    for (i = 0; i < s->nv; i++) {
        s->v[i].pair = -1;
        s->v[i].edge &= (uint8_t)~GFX_LATE;
    }
}

/* the recorded step is whole and becomes the one shown */
static int turn(layer *l)
{
    int cut = pair_steps(&l->s[l->rec], &l->s[l->last]), old = l->before;
    l->before = l->last;
    l->last = l->rec;
    l->rec = old;
    wipe(&l->s[old]);
    return cut;
}

static int turn_under(void)
{
    step *now = &s_under.s[s_under.rec];
    if (!(now->ops[0].kind == OP_CLEAR && now->ops[0].colour))
        put_under(now, &s_under.s[s_under.last]);
    return turn(&s_under);
}

void gfx_gap(int gap) { new_op(OP_GAP)->gap = (uint8_t)gap; }
void gfx_in_gap(int gap) { s_in_gap = gap; }

static int s_unseen;                             /* the ticks gfx_over was given in a step that is not to be shown */

int gfx_over(int ticks)
{
    int cut = 0;
    if (ahead_hidden && s_on == &s_under)
        s_unseen = ticks;                        /* this step is done over (ahead.h), and nothing comes of it as a rule */
    else if (s_on == &s_under && s_under.s[s_under.rec].nop) {
        cut = turn_under();
        s_under_len = ticks;
    }
    s_on = &s_over;
    return cut;
}

/* Nothing lies over the picture any more: what did becomes a part of it, for what is drawn on without a clear. */
static void flatten(void)
{
    step *over = &s_over.s[s_over.last], *under = &s_under.s[s_under.last], t;
    uint32_t i;
    if (!over->nop)
        return;
    put_under(over, under);
    rest(over);
    for (i = 0; i < over->nt; i++)
        over->t[i].old = 0;
    for (i = 0; i < over->nop; i++)
        over->ops[i].gap = 0;
    t = *over;
    *over = *under;
    *under = t;
    for (i = 0; i < 3; i++)
        wipe(&s_over.s[i]);
}

/* ---- drawing ------------------------------------------------------------------------------- */

typedef struct shape { int w, h; float vw, vh; } shape;      /* the window, and the game's space over it */

static shape measure(void)
{
    shape s = { 0, 0, 640, 480 };
    rdr_target(&s.w, &s.h);
    if (s.w < 1 || s.h < 1) {
        s.w = 640;
        s.h = 480;
    }
    if ((double)s.w * 3 > (double)s.h * 4)
        s.vw = 480.0f * (float)s.w / (float)s.h;
    else
        s.vh = 640.0f * (float)s.h / (float)s.w;
    return s;
}

static void look(const shape *s)
{
    gfx_view.x0 = 320 - s->vw / 2;
    gfx_view.x1 = 320 + s->vw / 2;
    gfx_view.y0 = 240 - s->vh / 2;
    gfx_view.y1 = 240 + s->vh / 2;
}

/* A step is drawn once more, but only its field, and all of that which a film has room for, from where films are seen. */
static int s_room;
static float room_x(const op *o, float x, float w) { return (x - o->move[0] * w) / o->zoom; }
static float room_y(const op *o, float y, float w) { return (y - o->move[1] * w) / o->zoom + 16 * w; }

static void scissor(rdr_state *st, const op *o, const shape *s)
{
    float k = (float)s->w / s->vw, ox = (float)s->w / 2 - 320 * k, oy = (float)s->h / 2 - 240 * k;
    int x0 = o->vx, y0 = o->vy, x1 = o->vx + o->vw, y1 = o->vy + o->vh;
    int box = o->space == GFX_SPACE_BOX;
    if (o->border[2] > 0) {
        float b[4];
        memcpy(b, o->border, sizeof b);
        for (int i = 0; i < 4 && s_room; i++)
            b[i] = i & 1 ? room_y(o, b[i], 1) : room_x(o, b[i], 1);
        st->sx0 = (int32_t)floorf(fmaxf(0, ox + b[0] * k) + 0.5f);
        st->sy0 = (int32_t)floorf(fmaxf(0, oy + b[1] * k) + 0.5f);
        st->sx1 = (int32_t)floorf(fminf((float)s->w, ox + b[2] * k) + 0.5f);
        st->sy1 = (int32_t)floorf(fminf((float)s->h, oy + b[3] * k) + 0.5f);
        return;
    }
    if (o->space == GFX_SPACE_STRETCH || o->noclip || o->vw <= 0 || o->vh <= 0) {
        x0 = y0 = 0;
        x1 = 640;
        y1 = 480;
    }
    st->sx0 = x0 <= 0 && !box ? 0 : (int32_t)floorf(ox + (float)(x0 < 0 ? 0 : x0) * k + 0.5f);
    st->sy0 = y0 <= 0 && !box ? 0 : (int32_t)floorf(oy + (float)(y0 < 0 ? 0 : y0) * k + 0.5f);
    st->sx1 = x1 >= 640 && !box ? s->w : (int32_t)floorf(ox + (float)(x1 > 640 ? 640 : x1) * k + 0.5f);
    st->sy1 = y1 >= 480 && !box ? s->h : (int32_t)floorf(oy + (float)(y1 > 480 ? 480 : y1) * k + 0.5f);
}

/* A place in pixels, kept at least 1/64 from any pixel's centre: a centre on the seam of two tiles would
 * take its colour from either side of the tile's picture. */
static float off_centre(float p) { return (floorf(p * 32) + 0.5f) / 32; }

/* Draws the step, its positions at part a of the way from the one before. */
/* gap: what belongs into that one, or 0: what is in none */
static void replay(const layer *l, int gap, const shape *s)
{
    const step *now = &l->s[l->last], *was = &l->s[l->before];
    float a = l->part;
    uint32_t i, k;
    float hx = 2 / s->vw, hy = 2 / s->vh;
    float cx = (float)s->w / 2, cy = (float)s->h / 2, px = (float)s->w / s->vw, py = (float)s->h / s->vh;
    for (i = 0; i < now->nop; i++) {
        const op *o = &now->ops[i];
        rdr_state st;
        if (o->kind == OP_GAP) {
            replay(&s_over, o->gap, s);
            continue;
        }
        if (o->gap != gap)
            continue;
        if (o->kind == OP_CLEAR) {
            rdr_clear(o->rgba, o->colour, o->depth, NULL);
            continue;
        }
        if (!o->ni || (s_room && o->border[2] <= 0))
            continue;
        if (o->nv > s_cout) {
            s_cout = o->nv * 2;
            free(s_out);
            s_out = malloc((size_t)s_cout * sizeof *s_out);
            if (!s_out)
                ff7_die("out of memory for %u vertices", o->nv);
        }
        st = o->st;
        scissor(&st, o, s);
        if (st.sx1 <= st.sx0 || st.sy1 <= st.sy0)
            continue;
        for (k = 0; k < o->nv; k++) {
            const gfx_rv *v = &now->v[o->v0 + k];
            rdr_vertex *d = &s_out[k];
            float x = v->x, y = v->y, z = v->z, w = v->w;
            memcpy(d->rgba, v->rgba, 4);
            if (v->edge == GFX_LATE && a < 1) {
                memset(d, 0, sizeof *d);
                d->w = 1;
                continue;
            }
            if (v->pair >= 0 && a < 1) {
                const gfx_rv *p = &was->v[v->pair];
                int c;
                x = p->x + (x - p->x) * a;
                y = p->y + (y - p->y) * a;
                z = p->z + (z - p->z) * a;
                w = p->w + (w - p->w) * a;
                if (!(v->edge & GFX_PLACE) && memcmp(p->rgba, v->rgba, 4))
                    for (c = 0; c < 4; c++)
                        d->rgba[c] = (uint8_t)((float)p->rgba[c] + ((float)v->rgba[c] - (float)p->rgba[c]) * a + 0.5f);
            }
            if (s_room) {
                x = room_x(o, x, w);
                y = room_y(o, y, w);
            }
            if (o->space == GFX_SPACE_STRETCH) {
                d->x = (x / 320 - w);
                d->y = (w - y / 240);
            } else {
                if (w == 1.0f && o->prim == RDR_TRIANGLES) {
                    x = 320 + (off_centre(cx + (x - 320) * px) - cx) / px;
                    y = 240 + (off_centre(cy + (y - 240) * py) - cy) / py;
                }
                d->x = (x - 320 * w) * hx;
                d->y = (240 * w - y) * hy;
                if (v->edge & GFX_EDGE_L)
                    d->x = -w;
                if (v->edge & GFX_EDGE_R)
                    d->x = w;
                if (v->edge & GFX_EDGE_T)
                    d->y = w;
                if (v->edge & GFX_EDGE_B)
                    d->y = -w;
            }
            d->z = z;
            d->w = w;
            d->u = v->u;
            d->v = v->v;
            d->fog = 1;
        }
        rdr_draw(&st, o->prim, s_out, (int)o->nv, now->ix + o->i0, (int)o->ni);
    }
}

static void replay_all(const shape *s)
{
    replay(&s_under, 0, s);
    replay(&s_over, 0, s);
}

/* ---- time ------------------------------------------------------------------------------------ */

static int s_quit;
static int s_len = 1, s_owed, s_presented, s_skipped;
static int s_waits;                              /* the display has not been waited for yet: gfx_ready */
static uint64_t s_ready_ns;                      /* when it took another picture and the player was looked at */
static double s_lead;                           /* ticks borrowed for a late input */
static double s_time, s_due;                     /* ticks shown; when the present step ends */
static uint32_t s_ticks;
static uint64_t s_shown_ns;                      /* when the last frame was given to the display */
static double s_ahead;                           /* unlocked displays: the clock against s_time */

/* The os part gives the window's events to the game, and says when it has been closed. */
void gfx_events(void)
{
    if (!ff7_pump())
        s_quit = 1;
}

void gfx_quit(void)
{
    host_event ev;
    memset(&ev, 0, sizeof ev);
    ev.type = HOST_EV_CLOSE;
    ff7_event(&ev);
    s_quit = 1;
}

int gfx_quitting(void) { return s_quit; }
uint32_t gfx_ticks(void) { return ahead_hidden ? ahead_ticks : s_ticks; }

void gfx_step(int ticks)
{
    s_len = ticks < 1 ? 1 : ticks > 60 ? 60 : ticks;
    s_owed = 1;
}

int gfx_owed(int *ticks)
{
    int o = s_owed;
    *ticks = s_len;
    s_owed = 0;
    s_len = 1;
    return o;
}

int gfx_presented(void)
{
    int p = s_presented;
    s_presented = 0;
    return p;
}

/* How many ticks one frame of the display covers. A display that runs at 60 Hz or a whole multiple
 * of it, or nearly, sets the game's clock itself: every step then has the same count of frames. */
static double frame_ticks(int *locked)
{
    double hz = host_refresh_hz(), k;
    if (!(hz >= 20 && hz <= 2000))
        hz = 60;
    k = floor(hz / FF7_HZ + 0.5);
    *locked = k >= 1 && fabs(hz / FF7_HZ - k) < 0.02 * k;
    return *locked ? 1 / k : FF7_HZ / hz;
}

/* A display that does not make us wait (no window, no vsync) is waited for here. */
static void hold(double frame)
{
    static uint64_t next;
    static int loose;
    uint64_t now, len = (uint64_t)(frame * 1e9 / FF7_HZ);
    if (check_on()) {
        check_pass(frame);
        return;
    }
    now = ff7_now_ns();
    if (next + len * 2 < now)
        next = now - len * 2;
    next += loose > 20 ? len : len * 9 / 10;     /* a tenth to spare for one that does */
    if (now >= next) {
        if (loose)                               /* the display made us wait, after all */
            loose--;
        return;
    }
    if (loose < 40)
        loose++;
    while (now < next) {
        uint64_t left = next - now;
        host_sleep_ms(left > 2000000 ? (uint32_t)((left - 1000000) / 1000000) : 0);
        now = ff7_now_ns();
    }
}

static void advance(double frame, int locked)
{
    uint64_t now = ff7_now_ns();
    double passed = s_shown_ns ? (double)(now - s_shown_ns) * FF7_HZ / 1e9 : frame;
    double before = s_time;
    s_shown_ns = now;
    if (locked)
        s_time += passed > frame * 1.6 ? frame * floor(passed / frame + 0.5) : frame;
    else {
        s_time += frame;
        s_ahead += passed - frame;
        if (s_ahead > 2) {                       /* late: go on from here */
            s_time += s_ahead;
            s_ahead = 0;
        } else {
            double f = s_ahead * 0.05;
            if (f < -frame * 0.5)
                f = -frame * 0.5;
            s_time += f;
            s_ahead -= f;
        }
    }
    {
        int n = (int)(floor(s_time) - floor(before));
        s_ticks += (uint32_t)(n > 0 ? n : 0);
    }
}

static const float black[4] = { 0, 0, 0, 1 };

static void given(void);

/* One frame of the display with that picture, standing still, and what over() draws on it: the pause menu.
 * No time passes for the game. Returns how many ticks went by for the player. */
double gfx_still(void (*over)(int w, int h))
{
    int locked;
    double frame = frame_ticks(&locked);
    if (host_window_visible()) {
        shape s = measure();
        rdr_begin();
        rdr_clear(black, 1, 1, NULL);
        replay_all(&s);
        over(s.w, s.h);
        given();
    }
    hold(frame);
    gfx_ready();                                 /* the menu looks at the player next */
    s_shown_ns = 0;
    check_still(frame);
    check_frame();
    return frame;
}

static float part_at(const layer *l, double t)
{
    float a = (float)((t - l->start) / (l->end - l->start));
    return a < 0 ? 0 : a > 0.999f ? 1 : a;
}

/* The step before, whole, as the first thing of a frame: it becomes a texture that the present step draws. */
static uint32_t s_feed;
static int s_feed_room;

/* what is drawn before the frame is made needs its name already */
static void name_feed(uint32_t t, int room)
{
    static const uint8_t nothing[4] = { 0, 0, 0, 255 };
    uint32_t *slot = gfx_texture_slot(t);
    ahead_must_show();
    if (slot && !*slot)
        *slot = rdr_texture(0, nothing, 1, 1);
    s_feed = t;
    s_feed_room = room;
}

void gfx_feed(uint32_t t) { name_feed(t, 0); }

/* only the field in it, but the whole of that: what a film's window shows, gfx_field with no fill */
void gfx_feed_room(uint32_t t) { name_feed(t, 1); }

static void feed(const shape *s)
{
    uint32_t *slot = gfx_texture_slot(s_feed);
    layer was = s_under;
    s_feed = 0;
    if (!slot || !was.s[was.before].nop)         /* after a quick load: it has the picture */
        return;
    was.last = was.before;
    was.part = 1;
    rdr_clear(black, 1, 1, NULL);
    s_room = s_feed_room;
    replay(&was, 0, s);
    s_room = 0;
    *slot = rdr_grab(*slot);
}

/* FF7_SHOWN=FILE: what every frame of the display was made of, as one number, and how far each layer was from one step
 * to the next, so that two runs can be compared */
static uint64_t sum(uint64_t h, const void *p, size_t n)
{
    const uint8_t *b = p;
    while (n--)
        h = (h ^ *b++) * 0x100000001b3ull;
    return h;
}

static uint64_t sum_layer(uint64_t h, const layer *l)
{
    const step *s = &l->s[l->last];
    return sum(h, s->v, s->nv * sizeof *s->v);
}

static void note_shown(void)
{
    static FILE *f;
    static int s_on = -1;
    if (s_on < 0) {
        const char *name = getenv("FF7_SHOWN");
        s_on = name && (f = fopen(name, "w")) != NULL;
    }
    if (s_on)
        fprintf(f, "%.3f %016llx/%.3f/%.3f\n", s_time, (unsigned long long)sum_layer(sum_layer(0xcbf29ce484222325ull, &s_under), &s_over),
                s_under.part, s_over.part);
}

/* The display is waited for before the player's buttons are read, not after, and then a little longer: as
 * long as the step and its picture are sure to be done in time (late.c). */
void gfx_ready(void)
{
    uint64_t now, until, ago, age;
    int locked, known;
    if (!s_waits)
        return;
    s_waits = 0;
    if (check_on())
        return;
    rdr_wait();
    now = ff7_now_ns();
    known = rdr_shown(&ago, &age);
    until = late_look(now, (uint64_t)(1e9 / FF7_HZ * frame_ticks(&locked)), known ? now - ago : 0, known ? age : 0);
    while (now < until) {
        uint64_t left = until - now;
        host_sleep_ms(left > 2000000 ? (uint32_t)((left - 1000000) / 1000000) : 0);
        now = ff7_now_ns();
    }
    s_ready_ns = now;
    rdr_looked();
}

static void given(void)
{
    rdr_present();
    if (s_ready_ns)
        late_given(s_ready_ns, ff7_now_ns());
    s_ready_ns = 0;
    s_waits = 1;
}

/* one frame of the display */
static void show(double frame, int locked)
{
    gfx_ready();                                 /* (a second picture of the same step) */
    pause_shown();
    note_shown();
    if (host_window_visible()) {
        shape s = measure();
        rdr_begin();
        if (s_feed)
            feed(&s);
        rdr_clear(black, 1, 1, NULL);            /* the first step after a quick load has nothing under it */
        replay_all(&s);
        touch_draw(s.w, s.h);
        given();
    }
    hold(frame);
    advance(frame, locked);
    check_frame();
}

void gfx_dev_open(void)
{
    shape s = measure();
    look(&s);
}

void gfx_present(void)
{
    layer *top = s_on;
    double start, end, frame;
    int locked;
    shape s;

    if (!ahead_shows()) {                        /* the step was done over: the next one is shown in its place */
        wipe(&s_under.s[s_under.rec]);
        wipe(&s_over.s[s_over.rec]);
        s_on = &s_under;
        s_down = 0;
        plain();
        s_len = 1;
        s_owed = s_unseen = 0;
        return;
    }
    if (s_unseen && s_under.s[s_under.rec].nop) {        /* it was to be unseen, but did what cannot be undone */
        turn_under();
        s_under_len = s_unseen;
    }
    s_unseen = 0;
    s_presented = 1;
    s_owed = 0;
    if (s_len > 1)
        ahead_must_show();
    if (top == &s_over)
        turn(&s_over);
    else {
        flatten();
        if (s_under.s[s_under.rec].nop)
            turn_under();
        else
            rest(&s_under.s[s_under.last]);
    }
    s_on = &s_under;
    s_down = 0;
    plain();
    if (top == &s_under || s_under_len)          /* a scene that goes on being shown keeps its textures */
        gfx_textures_step(++gfx_step_no);

    start = s_due;
    if (s_time > start + s_len + 4 || s_time < start - 8)
        start = s_time;                          /* it was loading: no catching up */
    end = start + s_len;
    s_due = end;
    /* Show the response early, then hold the end pose until the usual deadline. */
    top->start = start - s_lead;
    top->end = end - s_lead;
    s_lead = 0;
    if (s_under_len) {
        s_under.start = start;
        s_under.end = start + s_under_len;
        s_under_len = 0;
    }
    if (s_time >= end && s_skipped < 2 && !s_feed) {        /* a little late: this step is not shown */
        s_skipped++;
        gfx_events();
    } else {
        s_skipped = 0;
        do {
            frame = frame_ticks(&locked);
            gfx_ready();
            gfx_events();
            if (s_len == 1 && !s_feed && !s_quit && !check_on() && host_window_visible() &&
                s_time >= start && s_time < end && ff7_late_input()) {
                s_lead = end - s_time;
                break;
            }
            s_under.part = part_at(&s_under, s_time + frame);
            s_over.part = part_at(&s_over, s_time + frame);
            show(frame, locked);
        } while (s_time + frame <= end + 1e-3);
    }
    ff7_input_presented();
    s_len = 1;
    s = measure();
    look(&s);
}

void gfx_wait(int ticks)
{
    double frame, end = s_time + ticks;
    int locked;
    ahead_must_show();
    s_under.part = s_over.part = 1;
    while (s_time + (frame = frame_ticks(&locked)) <= end + 1e-3) {
        gfx_events();
        show(frame, locked);
    }
    s_lead = 0;
    s_due = s_time;
}

void gfx_snapshot(uint32_t t)
{
    uint32_t *slot = gfx_texture_slot(t);
    shape s = measure();
    float under = s_under.part, over = s_over.part;
    ahead_must_show();
    if (!slot)
        return;
    rdr_begin();
    s_under.part = s_over.part = 1;
    replay_all(&s);
    s_under.part = under;
    s_over.part = over;
    *slot = rdr_grab(*slot);
    rdr_present();
}

static void list(FILE *f, const step *s)
{
    uint32_t i, k;
    for (i = 0; i < s->nop; i++) {
        const op *o = &s->ops[i];
        if (o->kind == OP_CLEAR) {
            fprintf(f, "clear%s%s %.2f %.2f %.2f\n", o->colour ? " colour" : "", o->depth ? " depth" : "",
                    (double)o->rgba[0], (double)o->rgba[1], (double)o->rgba[2]);
            continue;
        }
        if (o->kind == OP_GAP) {
            fprintf(f, "gap %d\n", o->gap);
            continue;
        }
        fprintf(f, "draw %u: texture %u blend %d key %d/%d z %d/%d cull %d space %d view %d %d %d %d, %u corners, %u places, gap %d\n", i,
                o->st.texture, o->st.blend, o->st.alpha_test, o->st.alpha_ref, o->st.depth_test, o->st.depth_write,
                o->st.cull, o->space, o->vx, o->vy, o->vw, o->vh, o->nv, o->ni, o->gap);
        for (k = 0; k < o->nv && k < 12; k++) {
            const gfx_rv *v = &s->v[o->v0 + k];
            fprintf(f, "    %.1f %.1f %.4f w %.3f  uv %.4f %.4f  %02x%02x%02x%02x\n", (double)(v->x / v->w),
                    (double)(v->y / v->w), (double)(v->z / v->w), (double)v->w, (double)v->u, (double)v->v,
                    v->rgba[0], v->rgba[1], v->rgba[2], v->rgba[3]);
        }
    }
}

void gfx_list(const char *path)
{
    FILE *f = fopen(path, "w");
    if (!f)
        return;
    list(f, &s_under.s[s_under.last]);
    if (s_over.s[s_over.last].nop) {
        fprintf(f, "over it:\n");
        list(f, &s_over.s[s_over.last]);
    }
    fclose(f);
}

/* ---- the quick save ------------------------------------------------------------------------------- */

/* A picture that is only in the renderer: it is shown for one frame, all over the window, and read. */
uint8_t *gfx_read_texture(uint32_t rdr_id, int *w, int *h)
{
    static const uint32_t index[6] = { 0, 1, 2, 2, 1, 3 };
    rdr_vertex v[4];
    rdr_state st;
    uint8_t *rgba;
    int i;
    rdr_target(w, h);
    rgba = malloc((size_t)*w * (size_t)*h * 4 + 4);
    if (!rgba)
        return NULL;
    memset(&st, 0, sizeof st);
    st.texture = rdr_id;
    st.blend = RDR_BLEND_NONE;
    st.clamp = 1;
    st.sx1 = *w;
    st.sy1 = *h;
    memset(v, 0, sizeof v);
    for (i = 0; i < 4; i++) {
        v[i].x = i & 1 ? 1.0f : -1.0f;
        v[i].y = i & 2 ? -1.0f : 1.0f;
        v[i].w = 1;
        v[i].u = i & 1 ? 1.0f : 0.0f;
        v[i].v = i & 2 ? 1.0f : 0.0f;
        memset(v[i].rgba, 255, 4);
        v[i].fog = 1;
    }
    rdr_begin();
    rdr_draw(&st, RDR_TRIANGLES, v, 4, index, 6);
    rdr_present();
    if (!rdr_read(rgba, *w, *h)) {
        free(rgba);
        return NULL;
    }
    return rgba;
}

void gfx_frame_ahead(ahead_part *part)
{
    part(&gfx_st, sizeof gfx_st);
    part(&gfx_view, sizeof gfx_view);
    part(&gfx_space, sizeof gfx_space);
    part(&gfx_boxed, sizeof gfx_boxed);
    part(&gfx_floor, sizeof gfx_floor);
    part(&s_len, sizeof s_len);
    part(&s_owed, sizeof s_owed);
}

/* The renderer's state as the game left it. The pictures shown are not kept: the next step makes one. */
void gfx_frame_quick(quick_io *q)
{
    int i;
    quick_bytes(q, &gfx_st, sizeof gfx_st);
    quick_bytes(q, &gfx_view, sizeof gfx_view);
    quick_bytes(q, &gfx_space, sizeof gfx_space);
    quick_bytes(q, &gfx_boxed, sizeof gfx_boxed);
    quick_bytes(q, &gfx_floor, sizeof gfx_floor);
    if (q->saving)
        return;
    for (i = 0; i < 3; i++) {
        wipe(&s_under.s[i]);
        wipe(&s_over.s[i]);
    }
    s_on = &s_under;
    s_under_len = 0;
    s_len = 1;
    s_owed = 0;
    s_lead = 0;
    s_due = s_time;
    gfx_dev_open();                              /* the view follows this window, not the one of then */
}
