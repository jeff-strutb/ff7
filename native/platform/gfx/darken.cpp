/* darken.cpp: the drawings that take light away.
 *
 * The PlayStation subtracts these from the picture. The PC game has no way to do that: it adds them, or
 * mixes them half and half, so what should go dark glows or turns grey. Here each has its own way again.
 * Which they are is read from the PlayStation's effects: page bits 5 and 6 of what they draw hold a 2. */
#include <strings.h>
#include "records.h"
#include "dev.h"
#include "kept.h"
#include "scene_tick.h"
#include "darken.h"

struct Darkens { const char *requests; unsigned entries; };      /* a bit for each entry */

static const Darkens s_darkens[] = {
    { badBreathFiles, 1 << 0 },
    { bahamutZeroDrawingFiles, 1 << 15 },
    { catastropheFiles, 1 << 3 },
    { coldWaveFiles, 1 << 19 },
    { confuMissileFiles, 1 << 12 },
    { deathFiles, 1 << 0 },
    { demiFiles, 1 << 0 | 1 << 1 },
    { demi2Files, 1 << 0 | 1 << 4 },
    { demi3Files, 1 << 0 },
    { fallingRockFiles, 1 << 12 },
    { heartVortexFiles, 1 << 1 },
    { heatWaveFiles, 1 << 19 },
    { ifritFiles, 1 << 0 },
    { inkFiles, 1 << 0 },
    { korosiFiles, 1 << 1 },
    { neoBahamutFiles, 1 << 4 | 1 << 16 },
    { odinLanceFiles, 1 << 6 | 1 << 8 },
    { oilFiles, 1 << 9 | 1 << 10 | 1 << 11 },
    { poisonBreathFiles, 1 << 0 },
    { pollutionFiles, 1 << 2 | 1 << 6 },
    { removeFiles, 1 << 0 },
    { shadowFlareFiles, 1 << 0 | 1 << 1 | 1 << 2 },
    { titanDrawingFiles, 1 << 0 },
    { whirlwindFiles, 1 << 0 },
};

int DrawingBlend(const void *requests, int entry, int flags)
{
    for (const Darkens &d : s_darkens)
        if (d.requests == (const char *)requests && entry < 32 && d.entries >> entry & 1)
            return BLEND_DARKEN;
    return flags & 7;
}

/* ---- their colours ----
 * To hide what it could not do, the PC game painted some of these anew: Shadow Flare's black fire red,
 * the smoke of Odin's lance blue, Demi's balls bright where they were dark. All were even runs of 15
 * colours, from the strongest to the weakest. Colour 0 is not drawn. */
struct Run { const char *picture; int palette, last_first; unsigned char from[3], to[3]; };      /* 0 to 31 */

static const Run s_runs[] = {
    { "gravid03.tim", 3, 0, { 16, 16, 19 }, { 1, 1, 3 } },       /* Demi */
    { "gravid03.tim", 4, 0, { 26, 26, 31 }, { 0, 0, 2 } },
    { "gravir03.tim", 3, 0, { 26, 26, 22 }, { 2, 2, 1 } },       /* Demi2 */
    { "gravir03.tim", 4, 0, { 26, 26, 31 }, { 0, 0, 2 } },
    { "gravig03.tim", 3, 0, { 26, 26, 22 }, { 2, 2, 1 } },       /* Demi3 */
    { "gravig03.tim", 4, 0, { 26, 26, 31 }, { 0, 0, 2 } },
    { "flea_3.tim", 0, 0, { 31, 31, 31 }, { 2, 2, 2 } },         /* Shadow Flare */
    { "flea_4.tim", 0, 0, { 31, 31, 31 }, { 1, 1, 1 } },
    { "flea_5.tim", 0, 0, { 15, 15, 15 }, { 1, 1, 1 } },
    { "smoke.tim", 0, 0, { 31, 31, 31 }, { 0, 0, 0 } },          /* Death */
    { "smoke_1.tim", 0, 1, { 16, 16, 17 }, { 1, 1, 1 } },        /* Catastrophe */
    { "smoke_x.tim", 0, 1, { 31, 31, 31 }, { 1, 1, 1 } },        /* Odin's lance */
    { "vaha2_1.tim", 0, 1, { 6, 6, 6 }, { 1, 1, 1 } },           /* Neo Bahamut's lightning */
};

void RepaintDarkening(const char *picture, TextureImage *image)
{
    TexData *t = as<TexData>(image);
    if (!picture || !t || !t->palette)
        return;
    for (const Run &r : s_runs) {
        if (strcasecmp(picture, r.picture) || t->colours != 16 || r.palette >= t->palettes)
            continue;
        for (int i = 0; i < 15; i++) {
            int *c = &t->palette[r.palette * 16 + (r.last_first ? (i ? i : 15) : i + 1)], v = 0;
            for (int k = 0; k < 3; k++)
                v = v << 8 | (r.from[k] * (14 - i) + r.to[k] * i) * 255 / (14 * 31);
            *c = (int)((unsigned)*c & 0xff000000u) | v;
        }
    }
}

/* ---- covers ----
 * The PC game fades to black, and to white, by mixing. The PlayStation takes a grey away, or adds one:
 * what is dark goes black at once, and what is bright holds out to the end. */
int CoverColour(DrawingList *list, int amount, int blend)
{
    DrawnSpriteSet *set = list ? AT(DrawnSpriteSet *, *(int *)((char *)list + 20)) : 0;

    if (set && set->renderState)
        SetStateBlendMode(1, blend, AT(RenderStateForm *, REF(set->renderState)));
    amount = amount < 0 ? 0 : amount > 255 ? 255 : amount;
    return (int)(blend ? 0xff000000u | (unsigned)amount * 0x10101u : (unsigned)amount << 24);
}

void DrawBright(DrawingList *list, GraphicsState *graphics)
{
    enum { ADDED = 1, SOLID = 4 };

    if (!list || list->lastFrame != *AT(int *, list->frameNumber))
        return;                                  /* nothing of it is in sight */
    DrawSpriteBlocks(list, graphics);
    CoverColour(list, 0, ADDED);
    DrawSpriteBlocks(list, graphics);
    CoverColour(list, 0, SOLID);
    StartDrawPass(0, graphics);                  /* a solid list does not say so itself: it leaves the blend as it is */
}

/* ---- the stage alone ----
 * The effects run after the stage and the actors have been drawn, so it waits for the next picture. */
static KEPT int s_stage;                         /* 0xRRGGBB */

void DarkenStage(int red, int green, int blue)
{
    SceneDraws();                                /* its task runs in every tick */
    s_stage = red << 16 | green << 8 | blue;
}

void DrawStageDarkening(void)
{
    if (!s_stage)
        return;
    static const unsigned short corners[6] = { 0, 1, 2, 2, 1, 3 };
    gfx_state keep = gfx_st;
    gfx_vtx v[4] = {};
    gfx_call c = {};
    for (int i = 0; i < 4; i++) {
        v[i].x = i & 1 ? 640.0f : 0;
        v[i].y = i & 2 ? 480.0f : 0;
        v[i].w = 1;
        v[i].argb = 0xff000000u | (unsigned)s_stage;
    }
    gfx_st.texture = 0;
    gfx_st.ztest = gfx_st.zwrite = gfx_st.atest = 0;
    gfx_st.cull = GFX_CULL_NONE;
    gfx_st.blend = 1;
    gfx_st.src = GFX_INV_SRC;
    gfx_st.dst = GFX_ONE;
    c.object = (uint64_t)(uintptr_t)&s_stage;
    c.prim = GFX_TRIANGLES;
    c.v = v;
    c.nv = 4;
    c.index = corners;
    c.ni = 6;
    gfx_draw(&c);
    gfx_st = keep;
    s_stage = 0;
}
