/* world_light.cpp: the light of the world map, and its fog under water, as on the PlayStation.
 *
 * The ground (psx/src/world, world_points.c, ground_geometry.c). One light from a corner of the world and an even
 * one. It stands still: the PC game turns it with the camera, so that a slope is lit or dark by where one looks
 * from. And a slope that faces away from it has the even light, where the PC game takes from that too.
 *
 * The ground under water (psx/src/world, water_fog.c, ground_geometry.c). Light from straight above and an even light of
 * 32, 32, 48; 128 is a picture's full colour. With each 512 of distance a triangle takes the next of 16 palettes:
 * less and less of the picture, and in its place up to four steps of blue. The PC game kept both tables, but its
 * cards had no such palettes: it colours the light by a table of its own that ends in black.
 *
 * The models of the sea floor (psx/src/world/entity_drawing.c, field_model_lights.c). The same even light, and one
 * from above that gets weaker with the distance. The PC game draws them without light. */
#include <math.h>
#include <vector>
#include "records.h"
#include "dev.h"
#include "kept.h"
#include "darken.h"
#include "world_light.h"

enum { GROUND_EVEN = 64, USUAL = 1774 };                         /* the usual light, 16 to a step of the colour */
enum { ROWS = 16, STEP = 512, BLUE = 4 * 255 / 31 };             /* the most blue: four steps of 31 */

int LightGroundCorner(const float *normal)
{
    const float *way = (const float *)&worldGroundLight->firstLight->directionX;      /* where its light comes from, y up */
    const unsigned char *colour = (const unsigned char *)&worldGroundLight->firstLight->colour;      /* blue first */
    float falls = -(normal[0] * way[0] + normal[1] * way[1] + normal[2] * way[2]);
    unsigned to = 0xff000000u;
    if (falls < 0)
        falls = 0;
    for (int k = 0; k < 3; k++) {
        float full = colour[k] == USUAL / 16 ? USUAL / 16.0f : (float)colour[k];     /* the PC's number is cut off */
        float lit = GROUND_EVEN + falls * full + 0.5f;
        to |= (unsigned)(lit > 255 ? 255 : lit) << 8 * k;
    }
    return (int)to;
}

int LightSeaTriangle(int depth, float down0, float down1, float down2, int *lit0, int *lit1, int *lit2)
{
    static const int even[3] = { 48, 32, 32 };                   /* blue, green, red */
    const float down[3] = { down0, down1, down2 };
    int *lit[3] = { lit0, lit1, lit2 };
    int row = depth <= 0 ? 0 : depth / STEP < ROWS ? depth / STEP : ROWS - 1, added = 0;
    for (int i = 0; i < 3; i++) {
        float above = down[i] < 0 ? -down[i] * USUAL / 16 : 0;
        unsigned to = 0xff000000u;
        for (int k = 0; k < 3; k++)
            to |= (unsigned)(((float)even[k] + above) * (float)underwaterFogScales[row] / 128 + 0.5f) << 8 * k;
        added |= (int)(((float)even[0] + above) * (float)(underwaterFogShifts[row] * BLUE) / 16384 + 0.5f) << 8 * i;
        *lit[i] = (int)to;
    }
    return added;
}

void DrawSeaGround(DrawingList *list, GraphicsState *graphics)
{
    static std::vector<unsigned> was;
    if (!list || list->lastFrame != *AT(int *, list->frameNumber))
        return;                                  /* nothing of it is in sight */
    DrawBright(list, graphics);
    gfx_state keep = gfx_st;
    gfx_st.texture = 0;
    gfx_st.key = gfx_st.atest = gfx_st.zwrite = 0;
    gfx_st.blend = 1;
    gfx_st.src = gfx_st.dst = GFX_ONE;
    for (Block *b = AT(Block *, list->blocks); b; b = AT(Block *, b->f00)) {
        Vertex *v = AT(Vertex *, b->verts);
        const Group *g = b->group;
        int any = 0;
        was.resize((size_t)b->nverts);
        for (int i = 0; i + 3 <= b->nverts; i += 3)
            for (int k = 0; k < 3; k++) {
                unsigned blue = v[i + 1].spec >> 8 * k & 255;
                was[i + k] = v[i + k].argb;
                v[i + k].argb = 0xff000000u | blue;
                any |= (int)blue;
            }
        if (any)
            dev_vertices((unsigned)REF(g), GFX_TRIANGLES, 3, b->verts, b->nverts, b->index, b->nindex, 12, 3);
        for (int i = 0; i < b->nverts / 3 * 3; i++)
            v[i].argb = was[i];
    }
    gfx_st = keep;
}

/* ---- the models ---- */
/* the wreck, the reactor, the coral with the key, the thing on the sea floor, the red submarine, Emerald Weapon */
static const unsigned char s_models[] = { 17, 18, 26, 27, 28, 30 };
static KEPT struct { int slot, light; } s_kept[sizeof s_models];
static int s_light = -1;

void KeepSeaModelLight(int slot, int model, int depth)
{
    int light = 255 - ((depth / 4 - 4000) >> 3);
    for (unsigned i = 0; i < sizeof s_models; i++) {
        if (s_kept[i].slot == slot)
            s_kept[i].slot = 0;
        if (s_models[i] == model) {
            s_kept[i].slot = slot;
            s_kept[i].light = light < 0 ? 0 : light > 255 ? 255 : light;
        }
    }
}

void BeginSeaModel(int slot)
{
    for (auto &k : s_kept)
        if (k.slot == slot)
            s_light = k.light;
}

void EndSeaModel(void) { s_light = -1; }

/* 1 when the part was drawn here */
int draw_in_sea(uint64_t object, const PolySet *s, int n, const DrawPart *p)
{
    static std::vector<unsigned> was;
    static const float even[3] = { 0.125f, 0.125f, 0.1875f };    /* red, green, blue */
    const LockedVertices *c;
    const float *w = dev_world.m, *e = dev_view.m;
    float up[3];
    Vertex *v = AT(Vertex *, p->verts);
    if (s_light < 0 || !s->changes || p->vtype != 2 || !v)
        return 0;
    c = AT(LockedVertices *, s->changes + n * 36);
    if (!c->litVertices || c->numVertices < p->nverts)
        return 0;
    for (int i = 0; i < 3; i++)                  /* what of a normal points up on the screen */
        up[i] = (w[i * 4] * e[1] + w[i * 4 + 1] * e[5] + w[i * 4 + 2] * e[9]) * (dev_proj.m[5] < 0 ? -1 : 1);
    was.resize((size_t)p->nverts);
    for (int i = 0; i < p->nverts; i++) {
        const LitVertex *lit = &c->litVertices[i];
        const float *normal = lit->normal ? AT(const float *, lit->normal) : 0;
        float above = 0;
        unsigned to = v[i].argb & 0xff000000u;
        was[i] = v[i].argb;
        if (normal) {
            float t[3], length = 0;
            for (int k = 0; k < 3; k++) {
                t[k] = normal[0] * w[k] + normal[1] * w[4 + k] + normal[2] * w[8 + k];
                length += t[k] * t[k];
            }
            if (length > 0)
                above = (normal[0] * up[0] + normal[1] * up[1] + normal[2] * up[2]) / sqrtf(length);
        }
        if (above < 0)
            above = 0;
        for (int k = 0; k < 3; k++) {
            float to_k = (float)(was[i] >> (16 - 8 * k) & 255) * (even[k] + (float)s_light / 256 * above) + 0.5f;
            to |= (unsigned)(to_k > 255 ? 255 : to_k) << (16 - 8 * k);
        }
        v[i].argb = to;
    }
    dev_vertices(object, p->prim, p->vtype, p->verts, p->nverts, p->index, p->nindex, p->flags, 0);
    if (gfx_st.texture && !gfx_st.blend) {       /* 128 is a picture's full colour there: once more, as DrawBright */
        gfx_state keep = gfx_st;
        gfx_st.blend = 1;
        gfx_st.src = gfx_st.dst = GFX_ONE;
        dev_vertices(object, p->prim, p->vtype, p->verts, p->nverts, p->index, p->nindex, p->flags, 0);
        gfx_st = keep;
    }
    for (int i = 0; i < p->nverts; i++)
        v[i].argb = was[i];
    return 1;
}
