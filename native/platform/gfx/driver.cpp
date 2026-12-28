/* driver.cpp: the driver behind the graphics library's table (DriverTable), in place of the
 * original's Direct3D one: the states, the matrices, and every way the game has to draw.
 *
 * It holds the states between draws as the original's device did, turns vertices into dev.h's
 * homogeneous ones, and leaves them to the recorder. The game's own drawing order is kept. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "records.h"
#include "ahead.h"
#include "model_touch.h"
#include "field_picture.h"

Mat4 dev_world, dev_view, dev_proj;

static Mat4 s_eye;                             /* world, view, projection in one, and what it was made of */
static Mat4 s_eye_of[3];
static gfx_vtx *s_v;
static int s_cv;
static unsigned short *s_ix;
static int s_cix;

/* ---- matrices -------------------------------------------------------------------------------- */

static void times(Mat4 *d, const Mat4 *a, const Mat4 *b)
{
    Mat4 r;
    int i, k;
    for (i = 0; i < 4; i++)
        for (k = 0; k < 4; k++)
            r.m[i * 4 + k] = a->m[i * 4] * b->m[k] + a->m[i * 4 + 1] * b->m[4 + k] +
                             a->m[i * 4 + 2] * b->m[8 + k] + a->m[i * 4 + 3] * b->m[12 + k];
    *d = r;
}

static void set_matrix(Mat4 *d, int address)
{
    if (address)
        memcpy(d, AT(void *, address), sizeof *d);
}

static const Mat4 *eye(void)
{
    if (memcmp(&s_eye_of[0], &dev_world, sizeof(Mat4)) || memcmp(&s_eye_of[1], &dev_view, sizeof(Mat4)) ||
        memcmp(&s_eye_of[2], &dev_proj, sizeof(Mat4))) {
        s_eye_of[0] = dev_world;
        s_eye_of[1] = dev_view;
        s_eye_of[2] = dev_proj;
        times(&s_eye, &dev_world, &dev_view);
        times(&s_eye, &s_eye, &dev_proj);
    }
    return &s_eye;
}

/* The slot of the matrices: a set keeps pointers to its three. What was the device's handle of each
 * only says now that it has been set. */
void DeleteDeviceMatrix(int arg0, GraphicsState *arg1)
{
}

int CreateDeviceMatrix(GraphicsState *arg0)
{
    return 1;
}

void SetDeviceMatrix(int arg0, int arg1, GraphicsState *arg2)
{
}

/* ---- vertices --------------------------------------------------------------------------------- */

static void room(int nv)
{
    if (nv > s_cv) {
        s_cv = nv * 2;
        s_v = (gfx_vtx *)realloc(s_v, (size_t)s_cv * sizeof *s_v);
        if (!s_v)
            ff7_die("out of memory for %d vertices", nv);
    }
}

static void send(uint64_t object, int prim, int nv, const unsigned short *index, int nindex, int noclip, int item)
{
    gfx_call c;
    memset(&c, 0, sizeof c);
    c.object = object;
    c.prim = prim;
    c.v = s_v;
    c.nv = nv;
    c.index = index;
    c.ni = nindex;
    c.noclip = noclip;
    c.item = item;
    gfx_draw(&c);
}

/* Leaves out the faces with a corner behind the eye, which has no place on the screen. */
static const unsigned short *in_front(const unsigned short *index, int *n, int per)
{
    int i, k, m = 0;
    if (*n > s_cix) {
        s_cix = *n * 2;
        s_ix = (unsigned short *)realloc(s_ix, (size_t)s_cix * 2);
        if (!s_ix)
            ff7_die("out of memory for %d indices", *n);
    }
    for (i = 0; i + per <= *n; i += per) {
        for (k = 0; k < per; k++)
            if (s_v[index ? index[i + k] : i + k].w <= 0)
                break;
        if (k < per)
            continue;
        for (k = 0; k < per; k++)
            s_ix[m++] = index ? index[i + k] : (unsigned short)(i + k);
    }
    *n = m;
    return s_ix;
}

/* The same for sprites, each with corners of its own: those behind the eye are left out as a whole and the others
 * close up, so that each stays a thing of its own and keeps its name. Returns the corners that are left, or -1 when a
 * sprite of four has only some of them behind the eye, or the index does not go from sprite to sprite alike. */
static int close_up(int n, const unsigned short *index, int *nindex, int item)
{
    int i, k, m = 0, per = index ? *nindex / (n / item) : item;
    if (index)
        for (i = per; i < *nindex; i++)
            if (index[i] != index[i - per] + item)
                return -1;
    for (i = 0; i < n; i += item) {
        int away = 0;
        for (k = 0; k < item; k++)
            away += s_v[i + k].w <= 0;
        if (item > 3 && away && away < item)
            return -1;
    }
    for (i = 0; i < n; i += item) {
        for (k = 0; k < item && s_v[i + k].w > 0; k++)
            ;
        if (k < item)
            continue;
        if (m != i)
            memcpy(&s_v[m], &s_v[i], (size_t)item * sizeof *s_v);
        m += item;
    }
    if (index)
        *nindex = m / item * per;
    return m;
}

/* The battle swirl's pieces of the window. The last row of its grid reaches past the picture: it is
 * cut where the picture ends. A piece's texture places are one short of its neighbour's; they are
 * made to meet. */
static int whole_place(float t) { return (int)(t * 8 + 0.5f) * 32; }

static void draw_screen(uint64_t object, const Vertex *v, int nverts, const unsigned short *index, int nindex,
                        uint32_t shot, float x0, float y0, float w, float h)
{
    int i, keep = gfx_space;
    uint32_t texture = gfx_st.texture;
    room(nverts);
    for (i = 0; i < nverts; i++) {
        gfx_vtx *d = &s_v[i];
        d->x = v[i].x;
        d->y = v[i].y;
        d->z = v[i].z;
        d->w = 1;
        d->u = (x0 + (float)whole_place(v[i].u) / 256 * w) / 640;
        d->v = (y0 + (float)whole_place(v[i].v) / 256 * h) / 480;
        d->argb = v[i].argb;
        d->spec = v[i].spec;
    }
    for (i = 0; i + 4 <= nverts; i += 4) {
        gfx_vtx *q = &s_v[i];
        int k;
        if (q[2].v <= 1 || q[0].v >= 1)
            continue;
        for (k = 0; k < 2; k++) {
            float t = (1 - q[k].v) / (q[k + 2].v - q[k].v);
            q[k + 2].x = q[k].x + (q[k + 2].x - q[k].x) * t;
            q[k + 2].y = q[k].y + (q[k + 2].y - q[k].y) * t;
            q[k + 2].v = 1;
        }
    }
    gfx_space = GFX_SPACE_STRETCH;
    gfx_st.texture = shot;
    send(object, GFX_TRIANGLES, nverts, index, nindex, 1, 4);
    gfx_space = keep;
    gfx_st.texture = texture;
}

/* The corners of a model that one of the field's effects changes, and its faces without those that lie wholly
 * beyond the plane: these become a point, so that every face keeps its number from step to step. */
static const Vertex *touched(const Vertex *v, int n, const unsigned short **index, int *nindex)
{
    static Vertex *to;
    static float (*seen)[3];
    static uint32_t *argb;
    static unsigned char *pressed;
    static int held;
    int i, k, faces = *index ? *nindex : n;
    if (n > held) {
        held = n * 2;
        to = (Vertex *)realloc(to, (size_t)held * sizeof *to);
        seen = (float (*)[3])realloc(seen, (size_t)held * sizeof *seen);
        argb = (uint32_t *)realloc(argb, (size_t)held * sizeof *argb);
        pressed = (unsigned char *)realloc(pressed, (size_t)held);
        if (!to || !seen || !argb || !pressed)
            ff7_die("out of memory for %d corners", n);
    }
    touch_vertices(v, n, gfx_st.texture != 0, seen, argb, pressed);
    for (i = 0; i < n; i++) {
        to[i] = v[i];
        to[i].x = seen[i][0];
        to[i].y = seen[i][1];
        to[i].z = seen[i][2];
        to[i].argb = argb[i];
    }
    if (faces > s_cix) {
        s_cix = faces * 2;
        s_ix = (unsigned short *)realloc(s_ix, (size_t)s_cix * 2);
        if (!s_ix)
            ff7_die("out of memory for %d indices", faces);
    }
    for (i = 0; i + 3 <= faces; i += 3) {
        int gone = 1;
        for (k = 0; k < 3; k++) {
            s_ix[i + k] = *index ? (*index)[i + k] : (unsigned short)(i + k);
            gone &= pressed[s_ix[i + k]];
        }
        if (gone)
            s_ix[i + 1] = s_ix[i + 2] = s_ix[i];
    }
    *index = s_ix;
    *nindex = i;
    return to;
}

void dev_vertices(uint64_t object, int prim, int vtype, int verts, int nverts,
                  const unsigned short *index, int nindex, int flags, int item)
{
    const Vertex *v = AT(const Vertex *, verts);
    int i, behind = 0;
    if (!v || nverts <= 0)
        return;
    if (vtype == 3 && gfx_st.texture) {
        float x, y, w, h;
        uint32_t shot = dev_screen(gfx_st.texture, &x, &y, &w, &h);
        if (shot) {
            draw_screen(object, v, nverts, index, index ? nindex : 0, shot, x, y, w, h);
            return;
        }
    }
    room(nverts);
    if (vtype == 3) {                            /* the game has already placed it on the screen */
        for (i = 0; i < nverts; i++) {
            gfx_vtx *d = &s_v[i];
            float w = v[i].rhw == 1.0f ? 1.0f : v[i].rhw > 0 ? 1.0f / v[i].rhw : 0;
            if (w <= 0) {
                behind = 1;
                w = 0;
            }
            d->x = v[i].x * w;
            d->y = v[i].y * w;
            d->z = v[i].z * w;
            d->w = w;
            d->u = v[i].u;
            d->v = v[i].v;
            d->argb = v[i].argb;
            d->spec = v[i].spec;
        }
        int left = behind && prim == GFX_TRIANGLES && item > 2 && nverts % item == 0 && (!index || nindex % (nverts / item) == 0)
                       ? close_up(nverts, index, &nindex, item) : -1;
        if (!left)
            return;
        if (left > 0)
            nverts = left;
        else if (behind) {
            if (!index)
                nindex = nverts;
            index = in_front(index, &nindex, prim == GFX_LINES ? 2 : 3);
            item = 0;
        }
    } else {
        const GraphicsState *g = GetGraphicsState();
        const float *m = eye()->m;
        Mat4 seen;
        if (touches_models() && prim == GFX_TRIANGLES && vtype != 1) {
            v = touched(v, nverts, &index, &nindex);
            times(&seen, &dev_view, &dev_proj);
            m = seen.m;
        }
        float hx = (float)gfx_st.vw / 2, cx = (float)gfx_st.vx + hx;
        float hy = (float)(g->projectionHeight ? g->projectionHeight : gfx_st.vh) / 2, cy = (float)gfx_st.vy + (float)gfx_st.vh / 2;
        for (i = 0; i < nverts; i++) {
            gfx_vtx *d = &s_v[i];
            float x = v[i].x, y = v[i].y, z = v[i].z;
            float w = x * m[3] + y * m[7] + z * m[11] + m[15];
            d->x = (x * m[0] + y * m[4] + z * m[8] + m[12]) * hx + cx * w;
            d->y = cy * w - (x * m[1] + y * m[5] + z * m[9] + m[13]) * hy;
            d->z = x * m[2] + y * m[6] + z * m[10] + m[14];
            d->w = w;
            d->u = v[i].u;
            d->v = v[i].v;
            d->argb = vtype == 1 ? 0xffffffffu : v[i].argb;        /* type 1 holds a normal there */
            d->spec = vtype == 1 ? 0 : v[i].spec;
        }
        if (field_model_drawn)
            SeeFieldModel(s_v, nverts);
    }
    send(object, prim, nverts, index, index ? nindex : 0, vtype == 3 && flags & 4, item);
}

static int part_flags(const PolySet *s, int flags)
{
    return s->clip ? flags & ~4 : flags | 4;
}

/* a part with its own vertices, or with the ones at verts */
static void draw_part(const PolySet *s, int n, DrawPart *p, int verts)
{
    p->flags = part_flags(s, p->flags);
    if (!verts && draw_in_sea((uint64_t)(unsigned)REF(s) << 16 | (unsigned)n, s, n, p))
        return;
    dev_vertices((uint64_t)(unsigned)REF(s) << 16 | (unsigned)n, p->prim, p->vtype, verts ? verts : p->verts,
                 p->nverts, p->index, p->nindex, p->flags, 0);
}

/* ---- states -------------------------------------------------------------------------------------- */

/* whether the picture's index 0 is left out, by the palette it is drawn with */
static int keyed(const TexSet *t)
{
    const Palette *p = t->palette;
    if (p && p->key_flags_there && t->palette_now >= 0 && t->palette_now < p->count)
        return p->key_flags[t->palette_now] & 1;
    return t->data->key != 0;
}

static void set_blend(int on, int src, int dst)
{
    gfx_st.blend = (uint8_t)(on != 0);
    gfx_st.src = (uint8_t)(on ? src : GFX_ONE);
    gfx_st.dst = (uint8_t)(on ? dst : GFX_ZERO);
}

void dev_state(const Hundred *h, const GraphicsState *g)
{
    int mask = h->mask, bits = h->bits;
    if (mask & H_WIRE)
        gfx_st.wire = bits & H_WIRE;
    if (mask & H_TEXTURE) {
        const TexSet *t = h->tex;
        gfx_st.texture = t && bits & H_TEXTURE ? (uint32_t)t->handle : 0;
        gfx_st.key = (uint8_t)(gfx_st.texture ? keyed(t) : 0);
    }
    if (mask & H_LINEAR)
        gfx_st.linear = bits & H_LINEAR && !g->useSoftware3d;       /* a card draws the game's pictures as they are */
    if (mask & (H_CULL | H_CULL_NONE)) {
        if (mask & H_CULL_NONE && bits & H_CULL_NONE)
            gfx_st.cull = GFX_CULL_NONE;
        else if (mask & H_CULL)
            gfx_st.cull = bits & H_CULL ? GFX_CULL_CW : GFX_CULL_CCW;
    }
    if (mask & H_DEPTH_TEST)
        gfx_st.ztest = (bits & H_DEPTH_TEST) != 0;
    if (mask & H_DEPTH_WRITE)
        gfx_st.zwrite = (bits & H_DEPTH_WRITE) != 0;
    if (mask & H_KEY)
        gfx_st.key = (bits & H_KEY) != 0;
    if (mask & H_BLEND) {
        const Hundred *f = g->blendStateForced ? as<Hundred>(g->forcedBlendState) : h;
        set_blend(bits & H_BLEND, f->src, f->dst);
    }
    if (mask & H_ALPHA_TEST) {
        gfx_st.atest = (bits & H_ALPHA_TEST) != 0;
        gfx_st.aref = (uint8_t)h->alpha_ref;
    }
    if (mask & H_SPECULAR)
        gfx_st.specular = (bits & H_SPECULAR) != 0;
    if (mask & H_SHADE)
        gfx_st.flat = !(bits & H_SHADE) || g->flatShadingOnly || h->shade == 1;
}

/* f68 */
void ApplyDirect3dRenderState(refarg<DeviceRenderState> arg0_in, refarg<DeviceStateSource> arg1_in)
{
    DeviceRenderState *arg0 = arg0_in;
    DeviceStateSource *arg1 = arg1_in;
    if (arg0)
        dev_state(as<Hundred>(arg0), as<GraphicsState>(arg1));
}

/* f64: one state on or off, by its bit's number */
void SetDirect3dFeature(int arg0, int arg1, refarg<GraphicsState> arg2_in)
{
    GraphicsState *arg2 = arg2_in;
    switch (arg0) {
    case 0:
        gfx_st.wire = arg1 != 0;
        break;
    case 2:
        gfx_st.linear = arg1 && !arg2->useSoftware3d;
        break;
    case 8:
        gfx_st.key = arg1 != 0;
        break;
    case 10:
        gfx_st.blend = arg1 != 0;
        if (!arg1)
            set_blend(0, 0, 0);
        break;
    case 13:
        gfx_st.cull = arg1 ? GFX_CULL_CW : GFX_CULL_CCW;
        break;
    case 14:
        gfx_st.cull = arg1 ? GFX_CULL_NONE : GFX_CULL_CCW;
        break;
    case 15:
        gfx_st.ztest = arg1 != 0;
        break;
    case 16:
        gfx_st.zwrite = arg1 != 0;
        break;
    case 18:
        gfx_st.specular = arg1 != 0;
        break;
    case 21:
        gfx_st.clamp = !arg1;
        break;
    }
}

/* f70: a part's states, when it has a picture */
void ApplyTexturedDeviceState(refarg<RenderStateForm> arg0_in, refarg<GraphicsState> arg1_in)
{
    RenderStateForm *arg0 = arg0_in;
    GraphicsState *arg1 = arg1_in;
    Hundred *h = as<Hundred>(arg0);
    if (arg1->useDirect3d2 && h && h->tex && h->tex->surface)
        BindRenderState(REF(h), arg1);
}

/* chooses one of a picture's palettes */
void SelectTexturePalette(int arg0, RenderStateForm *arg1)
{
    Hundred *h = as<Hundred>(arg1);
    GraphicsState *g = GetGraphicsState();
    TexSet *t;
    Palette *p;
    int n = arg0;
    if (!h || !(t = h->tex) || !(p = t->palette))
        return;
    if (t->palette_now != n) {
        if (n >= p->count)
            n = 0;
        t->palette_now = n;
        AT(int (*)(int, int, int, int, int), GetDriverTable(g)->paletteChanged)(n * p->each, p->each, 0, REF(p), REF(t));
    }
    if (t->palette_now >= 0)
        SetRenderFeature(8, keyed(t), g);
}

/* ---- the clear, the view -------------------------------------------------------------------------- */

static float s_back[4] = { 0, 0, 0, 1 };

extern "C" void gfx_driver_quick(quick_io *q) { quick_bytes(q, s_back, sizeof s_back); }
extern "C" void gfx_driver_ahead(ahead_part *part)
{
    part(s_back, sizeof s_back);
    part(&dev_world, sizeof dev_world);
    part(&dev_view, sizeof dev_view);
    part(&dev_proj, sizeof dev_proj);
}

/* f14 */
void ClearDirect3dScreen(int arg0, int arg1, int arg2, refarg<ClearedScreen> arg3_in)
{
    ClearedScreen *arg3 = arg3_in;
    if (arg3)
        gfx_clear(arg0 != 0, arg1 && arg3->useZBuffer, s_back);
}

/* f18 */
void ClearDirect3dAll(refarg<GraphicsState> arg0_in)
{
    GraphicsState *arg0 = arg0_in;
    ClearScreenParts(1, 1, 1, arg0);
}

/* f1C */
void SetDirect3dViewport(int arg0, int arg1, int arg2, int arg3, refarg<GraphicsState> arg4_in)
{
    GraphicsState *arg4 = arg4_in;
    arg4->viewportX = arg0;
    arg4->viewportY = arg1;
    arg4->viewportWidth = arg2;
    arg4->viewportHeight = arg3;
    gfx_st.vx = arg0;
    gfx_st.vy = arg1;
    gfx_st.vw = arg2;
    gfx_st.vh = arg3;
    SetProjection(*(int *)((char *)arg4 + 0x99c), arg4->nearPlane, *(int *)((char *)arg4 + 0x9a4), *(int *)((char *)arg4 + 0x9a8), *(int *)((char *)arg4 + 0x9ac), (float)arg4->viewportWidth, (float)arg4->viewportHeight, arg4);
}

void UseFullScreenViewport(GraphicsState *arg0)
{
    if (arg0)
        SetViewport(0, 0, arg0->screenWidth, arg0->screenHeight, arg0);
}

/* f20: blue, green, red, alpha */
void SetDirect3dBackground(refarg<BlueFirstColour> arg0_in, refarg<BackgroundOwner> arg1_in)
{
    BlueFirstColour *arg0 = arg0_in;
    const float *c = as<float>(arg0);
    if (c) {
        s_back[0] = c[2];
        s_back[1] = c[1];
        s_back[2] = c[0];
        s_back[3] = 1;
    }
}

/* f88 */
int BeginDirect3dScene(int arg0, refarg<GraphicsState> arg1_in)
{
    GraphicsState *arg1 = arg1_in;
    int in = 0;
    if (arg1 && !arg1->sceneBegun) {
        in = 1;
        arg1->sceneBegun = 1;
        StartDrawPass(arg0, arg1);
    }
    arg1->sceneBegun = in;
    return in;
}

/* f8C */
void EndDirect3dScene(refarg<SceneEndRecord> arg0_in)
{
    SceneEndRecord *arg0 = arg0_in;
    if (arg0)
        arg0->sceneBegun = 0;
}

/* ---- polygon sets -------------------------------------------------------------------------------------- */


/* the matrix of one place of an object; 0: what it has */
static int place_matrix(const Places *pl, const Instance *in, GraphicsState *g)
{
    if (pl->mode == 1)
        return REF(&in->m);
    if (pl->mode == 2) {
        MultiplyMoveMatrix(REF(&in->m), REF(g->cameraMatrix), REF(setInstanceMatrix));
        return REF(setInstanceMatrix);
    }
    return 0;
}

static void camera(const MatSet *m)
{
    if (m) {
        if (m->view_set)
            set_matrix(&dev_view, REF(m->view));
        if (m->proj_set)
            set_matrix(&dev_proj, REF(m->proj));
    }
}

/* puts a part off to the later pass */
static Note *put_off(PolySet *s, int n, Hundred *h, GraphicsState *g)
{
    Note *note = as<Note>(AddDeferredDrawing((DeferredList *)g->deferredDrawings));
    if (note) {
        note->part = n;
        note->set = s;
        note->state = REF(h);
        note->has_matrix = 0;
        note->by_pointer = 0;
        if (s->has_f9C)
            memcpy(note->f5C, AT(void *, s->f9C), sizeof note->f5C);
    }
    return note;
}

static void put_off_at(PolySet *s, int n, Hundred *h, const Instance *in, GraphicsState *g)
{
    Note *note = put_off(s, n, h, g);
    if (!note)
        return;
    if (s->places.mode == 1) {
        note->by_pointer = 1;
        note->matrix = REF(&in->m);
    } else if (s->places.mode == 2) {
        note->has_matrix = 1;
        MultiplyMoveMatrix(REF(&in->m), REF(g->cameraMatrix), REF(&note->m));
        ClearMatrixLastColumn(as<Matrix4>(&note->m));
    }
}

/* A part whose place moves it or changes its depth. The original gave the corners behind the eye
 * the place -1, -1; here they keep their own, and the faces are cut where the view begins. */
static void draw_moved(int matrix, const PolySet *s, int n, const DrawPart *p, const PolyPart *f, const Instance *in,
                       GraphicsState *g)
{
    Mat4 m;
    const PolyFile *file = s->file;
    const float *pos;
    const Vertex *v = AT(const Vertex *, p->verts);
    int i, count, first;
    float q[3], out[4];
    if (!matrix || !file || !v)
        return;
    first = f ? f->first : 0;
    count = f ? f->nverts : file->nverts;
    if (count > p->nverts)
        count = p->nverts;
    if (count <= 0)
        return;
    pos = (const float *)file->pos + first * 3;
    MultiplyByTransposedMatrix(matrix, REF(g) + 0x8d0, REF(&m));
    room(count);
    for (i = 0; i < count; i++, pos += 3) {
        gfx_vtx *d = &s_v[i];
        q[0] = pos[0];
        q[1] = pos[1];
        q[2] = pos[2];
        if (in->light[6]) {
            q[0] += in->dx;
            q[1] += in->dy;
            q[2] += in->dz;
        }
        TransformPointToClip(REF(&m), REF(q), REF(out));
        d->x = out[0];
        d->y = out[1];
        d->z = in->light[7] == 1 ? out[2] + in->depth * out[3] : in->light[7] == 2 ? in->depth * out[3] : out[2];
        d->w = out[3];
        d->u = v[i].u;
        d->v = v[i].v;
        d->argb = v[i].argb;
        d->spec = v[i].spec;
    }
    send((uint64_t)(unsigned)REF(s) << 16 | (unsigned)n, p->prim, count, p->index, p->nindex, 0, 0);
}

/* f78 for the DrawPrimitive kind of set, the only one there is here */
void DrawPolygonSetByBatch(DrawnPolygonSet *arg0, GraphicsState *arg1)
{
    PolySet *s = as<PolySet>(arg0);
    Hundred *h;
    PolyPart *f;
    MatSet *mat;
    int n, live;

    if (!s || !s->active)
        return;
    mat = s->mat;
    live = s->places.used && *s->places.stamp_now == s->places.stamp;
    h = s->has_states ? (Hundred *)s->states : 0;
    f = s->file ? as<PolyPart>(s->file->parts) : 0;
    for (n = 0; n < s->nparts; n++, h = h ? h + 1 : h, f = f ? f + 1 : f) {
        int sorted, later = 0, world = 0;
        DrawPart *p = s->parts ? as<DrawPart>(s->parts[n]) : 0;
        Instance *in;

        if (s->states_by_part)
            h = as<Hundred>(s->state_list[n]);
        sorted = arg1->depthSortOn && h && h->sorted;
        if (h) {
            if (arg1->drawPass == 0)
                later = !sorted && h->bits & H_LATER;
            else if (arg1->drawPass != 1 && arg1->drawPass != 3)
                continue;
            if (!later)
                BindRenderState(REF(h), arg1);
        }
        camera(mat);

        if (!s->places.used) {
            if (later) {
                Note *note = put_off(s, n, h, arg1);
                Matrix4 *m = note ? GetMatrixOfKind(0, as<MemoryBlock>(mat)) : 0;
                if (m) {
                    note->has_matrix = 1;
                    set_matrix(&note->m, REF(m));
                }
            } else if (p && sorted) {
                AddMeshToDepthList(REF(mat->world), 0, as<PolygonBatch>(p), as<DrawnPolygonSet>(s), as<RenderStateForm>(h), REF(f), arg1);
            } else if (p) {
                if (mat && mat->world_set)
                    set_matrix(&dev_world, REF(mat->world));
                draw_part(s, n, p, 0);
            }
            continue;
        }
        if (!live || !(in = s->places.first))
            continue;

        switch (in->kind) {
        case 0:
        case 1:
            for (int kind = in->kind; in; in = in->next) {
                if (later) {
                    put_off_at(s, n, h, in, arg1);
                    continue;
                }
                world = place_matrix(&s->places, in, arg1);
                if (!p)
                    continue;
                if (kind == 1 && (in->light[6] || in->light[7])) {
                    ApplyVertexEffect(n, as<DrawnPolygonSet>(s), as<ModelDrawState>(in->light));
                    draw_moved(world, s, n, p, f, in, arg1);
                } else if (sorted) {
                    AddMeshToDepthList(world, 0, as<PolygonBatch>(p), as<DrawnPolygonSet>(s), as<RenderStateForm>(h), REF(f), arg1);
                } else {
                    if (kind == 1)
                        ApplyVertexEffect(n, as<DrawnPolygonSet>(s), as<ModelDrawState>(in->light));
                    if (world && mat && mat->world_set)
                        set_matrix(&dev_world, world);
                    draw_part(s, n, p, 0);
                }
            }
            break;
        case 2:
            if (!p)
                break;
            for (int verts = p->verts; in; in = in->next) {
                SpriteInstance *c = AT(SpriteInstance *, in->data);
                world = place_matrix(&s->places, in, arg1);
                if (world && mat && mat->world_set && !sorted)
                    set_matrix(&dev_world, world);
                if (c->shapeKind == 17)
                    verts = c->quadVertices;
                else
                    FillSpriteVertices(sorted, as<RenderStateForm>(h), c);
                if (sorted)
                    AddSpriteToDepthList(world, verts, as<PolygonBatch>(p), as<RenderStateForm>(h), c, arg1);
                else
                    draw_part(s, n, p, verts);
            }
            break;
        }
    }
}

/* f78 */
void DrawPolygonSetInScene(refarg<DrawnPolygonSet> arg0_in, refarg<GraphicsState> arg1_in)
{
    DrawnPolygonSet *arg0 = arg0_in;
    GraphicsState *arg1 = arg1_in;
    if (arg0 && arg1->sceneBegun)
        DrawPolygonSetByBatch(arg0, arg1);
}

void DrawPolygonSetAnyTime(DrawnPolygonSet *arg0, GraphicsState *arg1)
{
    if (arg0)
        DrawPolygonSetByBatch(arg0, arg1);
}

/* f7C: a part that was put off */
void DrawDeferredByBatch(refarg<DeferredBatchDrawing> arg0_in, refarg<GraphicsState> arg1_in)
{
    DeferredBatchDrawing *arg0 = arg0_in;
    GraphicsState *arg1 = arg1_in;
    Note *note = as<Note>(arg0);
    PolySet *s = note->set;
    DrawPart *p = s->parts ? as<DrawPart>(s->parts[note->part]) : 0;
    if (!p)
        return;
    BindRenderState(note->state, arg1);
    if (note->has_matrix)
        set_matrix(&dev_world, REF(&note->m));
    if (note->by_pointer)
        set_matrix(&dev_world, note->matrix);
    draw_part(s, note->part, p, 0);
}

/* the sets of the layer list. arg0 0: their solid parts, 1: the others */
static void draw_layer(int later, TextureImage *layer, GraphicsState *g)
{
    struct Link { ref<Link> next; ref<PolySet> set; } PACKED *l;
    if (!layer)
        return;
    for (l = AT(Link *, *(int *)((char *)layer + 12)); l; l = l->next) {
        PolySet *s = l->set;
        Hundred *h;
        MatSet *mat;
        int n;
        if (!s || !s->active)
            continue;
        mat = s->mat;
        h = s->states;
        SetRenderFeature(18, s->options && *s->options & 2, g);
        for (n = 0; n < s->nparts; n++, h = h ? h + 1 : h) {
            DrawPart *p = s->parts ? as<DrawPart>(s->parts[n]) : 0;
            Instance *in;
            if (h && !(h->bits & H_LATER) == (later != 0))
                continue;
            if (h)
                BindRenderState(REF(h), g);
            camera(mat);
            if (!p)
                continue;
            if (!s->places.used) {
                if (mat && mat->world_set)
                    set_matrix(&dev_world, REF(mat->world));
                draw_part(s, n, p, 0);
            } else if (*s->places.stamp_now == s->places.stamp && (in = s->places.first) && in->kind != 1) {
                for (int kind = in->kind; in; in = in->next) {
                    int world = place_matrix(&s->places, in, g), verts = 0;
                    if (world && mat && mat->world_set)
                        set_matrix(&dev_world, world);
                    if (kind == 2) {
                        SpriteInstance *c = AT(SpriteInstance *, in->data);
                        if (c->shapeKind == 17)
                            verts = c->quadVertices;
                        else
                            FillSpriteVertices(0, as<RenderStateForm>(h), c);
                    }
                    draw_part(s, n, p, verts);
                }
            }
        }
    }
}

/* fEC, through DrawWholeLayer. arg0 0 the solid parts, 1 the others, 5 both */
void DrawLayerPasses(int arg0, GraphicsState *arg1)
{
    if (!arg1 || arg1->windowMinimized)
        return;
    if (!arg0 || arg0 == 5) {
        *as<int>(arg1->solidPassStart) = 1;
        *as<int>(arg1->blendedPassStart) = 0;
        draw_layer(0, arg1->layer, arg1);
    }
    if (arg0 == 1 || arg0 == 5) {
        *as<int>(arg1->solidPassStart) = 0;
        *as<int>(arg1->blendedPassStart) = 1;
        draw_layer(1, arg1->layer, arg1);
    }
}

/* a set's first part with the vertices of f54, as its sprites' effects make them */
void DrawPictureAtOnce(PicturePolygonSet *arg0, GraphicsState *arg1)
{
    PolySet *s = as<PolySet>(arg0);
    Hundred *h = s->states;
    DrawPart *p = as<DrawPart>(s->parts[0]);
    if (h->tex) {
        gfx_st.texture = (uint32_t)h->tex->handle;
        gfx_st.key = (uint8_t)keyed(h->tex);
    }
    gfx_st.flat = h->shade == 1;
    draw_part(s, 0, p, s->verts2);
}

/* frees a set and all that is its own */
void FreePolygonSet(PolygonSet *arg0)
{
    static char file[] = "C:\\lib\\src\\graphics\\dx_rend.cpp";
    PolySet *s = as<PolySet>(arg0);
    int i;
    if (!s)
        return;
    FreeMemory(s->cache, file, 0x4bf);
    FreeLockedParts(s->nparts, AT(void *, s->changes));
    FreeMemory(REF(s->state_list), file, 0x4c3);
    if (s->parts) {
        for (i = 0; i < s->nparts; i++)
            FreePolygonBatch(AT(int *, s->parts[i]));
        FreeMemory(REF(s->parts), file, 0x4cc);
    }
    FreeMemory(s->f48, file, 0x4da);
    FreeMemory(s->f4C, file, 0x4e8);
    FreeMemory(s->fA0[3], file, 0x4eb);
    FreeMemory(REF(s), file, 0x4ed);
}

/* the vertices of a part, for the game to change, and the end of the change */
LockedVertices *LockVertexBuffer(int arg0, DrawnPolygonSet *arg1, GraphicsState *arg2)
{
    PolySet *s = as<PolySet>(arg1);
    LockedVertices *c;
    DrawPart *p;
    if (!s || !s->changes || arg0 >= s->nparts || !s->parts || !(p = as<DrawPart>(s->parts[arg0])))
        return 0;
    c = AT(LockedVertices *, s->changes + arg0 * 36);
    c->vertices = AT(ScreenVertex *, p->verts);
    return c;
}

void UnlockVertexBuffer(int arg0, DrawnPolygonSet *arg1, GraphicsState *arg2)
{
}

/* ---- groups of sprites ------------------------------------------------------------------------------------- */

/* The slots f94 to fE0 set a group's states, matrix and palette (those with a matrix are here);
 * fA8 to fE8 draw one block of it.
 * arg1 is the block, or for the states what holds the group in the same place. */
static Hundred *group_state(const void *set)
{
    const PolySet *s = (const PolySet *)set;
    return s->has_states ? (Hundred *)s->states : 0;
}

static void group_world(const Group *g)
{
    set_matrix(&dev_world, g->world_by_pointer ? g->world : REF(&g->m));
}

static Group *group_of(const void *block) { return ((const Block *)block)->group; }

static void group_palette(const Group *g, Hundred *h)
{
    if (g->palette != -1)
        SelectTexturePalette(g->palette, as<RenderStateForm>(h));
}

void StartFlatSprites3d(refarg<FlatSpaceSpriteSet> arg0_in, refarg<FlatSpaceBlock> arg1_in, refarg<GraphicsState> arg2_in)
{
    FlatSpaceSpriteSet *arg0 = arg0_in;
    FlatSpaceBlock *arg1 = arg1_in;
    GraphicsState *arg2 = arg2_in;
    if (Hundred *h = group_state(arg0)) {
        UsePlainRenderState(REF(h), arg2);
        group_world(group_of(arg1));
    }
}

void StartTexturedSprites3d(refarg<TexturedSpaceSpriteSet> arg0_in, refarg<TexturedSpaceBlock> arg1_in, refarg<GraphicsState> arg2_in)
{
    TexturedSpaceSpriteSet *arg0 = arg0_in;
    TexturedSpaceBlock *arg1 = arg1_in;
    GraphicsState *arg2 = arg2_in;
    if (Hundred *h = group_state(arg0)) {
        UseTexturedRenderState(REF(h), arg2);
        group_world(group_of(arg1));
    }
}

void StartOnePaletteSprites3d(refarg<OnePaletteSpaceSpriteSet> arg0_in, refarg<OnePaletteSpaceBlock> arg1_in, refarg<GraphicsState> arg2_in)
{
    OnePaletteSpaceSpriteSet *arg0 = arg0_in;
    OnePaletteSpaceBlock *arg1 = arg1_in;
    GraphicsState *arg2 = arg2_in;
    if (Hundred *h = group_state(arg0)) {
        UseTexturedRenderState(REF(h), arg2);
        group_palette(group_of(arg1), h);
        group_world(group_of(arg1));
    }
}

void StartManyPaletteSprites3d(refarg<ManyPaletteSpaceSpriteSet> arg0_in, refarg<ManyPaletteSpaceBlock> arg1_in, refarg<GraphicsState> arg2_in)
{
    ManyPaletteSpaceSpriteSet *arg0 = arg0_in;
    ManyPaletteSpaceBlock *arg1 = arg1_in;
    GraphicsState *arg2 = arg2_in;
    if (Hundred *h = group_state(arg0)) {
        UseTexturedRenderState(REF(h), arg2);
        group_world(group_of(arg1));
    }
}

/* one block with one set of states */
static void draw_block(const void *set, const void *block, int prim, int vtype)
{
    const Block *b = (const Block *)block;
    const Group *g = b->group;
    dev_vertices((unsigned)REF(g), prim, vtype, b->verts, b->nverts, b->index, b->nindex,
                 ((const PolySet *)set)->clip ? 8 : 12, prim == GFX_TRIANGLES ? g->verts_each : 0);
}

/* one block whose sprites each name their palette: the ones in a row with the same are one draw.
 * The mark in a palette's number is the port's: a background tile that is taken away from the
 * picture, as on the PlayStation (patch/src/field/ad_data_rest.cpp.patch). It counts only while the
 * background is drawn: the ground of the world never writes its palettes, and what lies there is left over */
#define TILE_DARKENS 0x80
int ff7_tile_pass;                               /* 1: only the tiles that darken are drawn, 2: only the others */
static void draw_block_palettes(const void *set, const void *block, int vtype)
{
    const PolySet *s = (const PolySet *)set;
    const Block *b = (const Block *)block;
    const Group *g = b->group;
    Hundred *h = group_state(set);
    int i, k, mark = ff7_tile_pass ? TILE_DARKENS : 0;
    if (!h)
        return;
    for (i = 0; i < b->items; i = k) {
        int pal = b->palettes[i];
        gfx_state was = gfx_st;
        for (k = i + 1; k < b->items && b->palettes[k] == pal; k++)
            ;
        if (ff7_tile_pass && (ff7_tile_pass == 1) != !!(pal & mark))
            continue;
        SelectTexturePalette(pal & ~mark, as<RenderStateForm>(h));
        if (pal & mark)
            set_blend(1, GFX_INV_SRC, GFX_ONE);
        dev_vertices((unsigned)REF(g), GFX_TRIANGLES, vtype, b->verts + g->verts_each * i * 32,
                     g->verts_each * (k - i), b->index, g->index_each * (k - i), s->clip ? 8 : 12, g->verts_each);
        if (pal & mark)
            gfx_st.blend = was.blend, gfx_st.src = was.src, gfx_st.dst = was.dst;
    }
}

void DrawScreenBlock(refarg<ScreenBlockSet> arg0_in, refarg<ScreenBlock> arg1_in, refarg<GraphicsState> arg2_in)
{
    ScreenBlockSet *arg0 = arg0_in;
    ScreenBlock *arg1 = arg1_in;
    draw_block(arg0, arg1, GFX_TRIANGLES, 3);
}

void DrawScreenBlockByPalette(refarg<PalettedScreenBlockSet> arg0_in, refarg<PalettedScreenBlock> arg1_in, refarg<GraphicsState> arg2_in)
{
    PalettedScreenBlockSet *arg0 = arg0_in;
    PalettedScreenBlock *arg1 = arg1_in;
    draw_block_palettes(arg0, arg1, 3);
}

void DrawLineBlock(refarg<LineBlockSet> arg0_in, refarg<LineBlock> arg1_in, refarg<GraphicsState> arg2_in)
{
    LineBlockSet *arg0 = arg0_in;
    LineBlock *arg1 = arg1_in;
    draw_block(arg0, arg1, GFX_LINES, 3);
}

void DrawSpaceBlock(refarg<SpaceBlockSet> arg0_in, refarg<SpaceBlock> arg1_in, refarg<GraphicsState> arg2_in)
{
    SpaceBlockSet *arg0 = arg0_in;
    SpaceBlock *arg1 = arg1_in;
    draw_block(arg0, arg1, GFX_TRIANGLES, 2);
}

void DrawSpaceBlockByPalette(refarg<PalettedSpaceBlockSet> arg0_in, refarg<PalettedSpaceBlock> arg1_in, refarg<GraphicsState> arg2_in)
{
    PalettedSpaceBlockSet *arg0 = arg0_in;
    PalettedSpaceBlock *arg1 = arg1_in;
    draw_block_palettes(arg0, arg1, 2);
}

/* ---- the list sorted by depth -------------------------------------------------------------------------------- */

/* sets the states of an entry; lastSortedRenderState knows whose are set already */
static void sorted_state(Hundred *h, int palette, GraphicsState *g)
{
    if (!h)
        return;
    if (h->tex && h->tex->surface)
        SelectTexturePalette(palette, as<RenderStateForm>(h));
    if (lastSortedRenderState != REF(h)) {
        lastSortedRenderState = REF(h);
        BindRenderState(REF(h), g);
    }
}

/* four corners placed by the game, with the indices of a part */
void DrawSortedTriangles(SortedDrawing *arg0)
{
    Sorted *e = as<Sorted>(arg0);
    DrawPart *p = e->part;
    sorted_state(e->state, e->palette, GetGraphicsState());
    dev_vertices((unsigned)REF(p), GFX_TRIANGLES, 3, REF(e->v), p->nverts, p->index, p->nindex, p->flags,
                 p->nverts);
}

/* a whole part of a set */
void DrawSortedMesh(SortedDrawing *arg0)
{
    Sorted *e = as<Sorted>(arg0);
    DrawPart *p = e->part;
    sorted_state(e->state, e->palette, GetGraphicsState());
    if (!p)
        return;
    if (e->mat && e->mat->world_set)
        set_matrix(&dev_world, e->matrix ? e->matrix : REF(&e->m));
    p->flags = part_flags(e->set, p->flags);
    dev_vertices((unsigned)REF(p), p->prim, p->vtype, p->verts, p->nverts, p->index, p->nindex, p->flags, 0);
}

/* one face */
void DrawSortedMeshTriangle(SortedDrawing *arg0)
{
    Sorted *e = as<Sorted>(arg0);
    sorted_state(e->state, e->palette, GetGraphicsState());
    dev_vertices(5, GFX_TRIANGLES, 3, REF(e->v), 3, 0, 0, 8, 3);
}

/* one sprite of a group */
void DrawSortedListItem(SortedDrawing *arg0)
{
    Sorted *e = as<Sorted>(arg0);
    Group *g = e->group;
    sorted_state(g->set->states, e->palette, GetGraphicsState());
    dev_vertices((unsigned)REF(g), GFX_TRIANGLES, 3, e->verts, g->verts_each, e->index, g->index_each, 8,
                 g->verts_each);
}
