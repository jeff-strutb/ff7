/* swirl_feed.cpp: the swirl before a battle, each picture made of the last one (psx/src/main/battle_swirl.c).
 *
 * The PlayStation makes 30 of these a second: the average of the picture and its turned self, or the picture and
 * a quarter of its turned self. Here a tick is half a step. A third of the picture, moved by three quarters of the
 * way, comes twice to the same place and the same blur as a half of it moved the whole way.
 * Its 15-bit colours also lose a little at each average, which is what keeps the dark places dark and brings
 * the end to black; that is taken away here. Measured against the original's arithmetic: 7 of 255 apart. */
#include "game.h"
#include <math.h>
#include "dev.h"
#include "kept.h"
#include "swirl_feed.h"

static KEPT uint32_t s_picture[2];
static KEPT int s_now, s_owed;

static const float WAY = 0.75f, PART = 1 / 3.0f;

void EndSwirlFeed(void)
{
    for (uint32_t &t : s_picture) {
        if (t)
            gfx_texture_free(t);
        t = 0;
    }
}

void BeginSwirlFeed(void)
{
    EndSwirlFeed();
    for (uint32_t &t : s_picture) {
        t = gfx_texture_screen();
        gfx_snapshot(t);
    }
    s_now = s_owed = 0;
}

/* a quick save keeps the textures, not the step last shown: the next step is made of that one */
void KeepSwirlFeed(void)
{
    if (s_picture[0])
        gfx_snapshot(s_picture[s_now ^ 1]);
}

static void lay(uint64_t object, gfx_vtx *v, uint32_t colour, uint32_t texture, int src, int dst, int space)
{
    static const unsigned short corners[6] = { 0, 1, 2, 2, 1, 3 };
    gfx_state keep = gfx_st;
    gfx_call c = {};
    int kept = gfx_space;
    for (int i = 0; i < 4; i++) {
        v[i].w = 1;
        v[i].u = (float)(i & 1);
        v[i].v = (float)(i >> 1);
        v[i].argb = colour;
    }
    gfx_st.texture = texture;
    gfx_st.key = gfx_st.ztest = gfx_st.zwrite = gfx_st.atest = gfx_st.specular = 0;
    gfx_st.linear = gfx_st.clamp = 1;
    gfx_st.cull = GFX_CULL_NONE;
    gfx_st.blend = src != 0;
    gfx_st.src = (uint8_t)src;
    gfx_st.dst = (uint8_t)dst;
    c.object = object;
    c.prim = GFX_TRIANGLES;
    c.v = v;
    c.nv = 4;
    c.index = corners;
    c.ni = 6;
    c.noclip = 1;
    gfx_space = space;
    gfx_draw(&c);
    gfx_space = kept;
    gfx_st = keep;
}

static uint32_t grey(int alpha, float g)
{
    unsigned b = (unsigned)(g < 0 ? 0 : g > 255 ? 255 : g + 0.5f);
    return (unsigned)alpha << 24 | b << 16 | b << 8 | b;
}

void DrawSwirlFeed(int turn, int size, int brightness, int isBright)
{
    static const float black[4] = { 0, 0, 0, 1 };
    const uint64_t object = (uint64_t)(uintptr_t)s_picture;
    const int ends = brightness < 128;
    gfx_vtx whole[4] = {}, turned[4] = {};
    float angle = (float)turn * 6.2831853f / 4096 * WAY, scale = 1 + ((float)size / 2048 - 1) * WAY;
    float c = cosf(angle) * scale, s = sinf(angle) * scale;
    uint32_t t;
    int take;

    if (!s_picture[0])
        BeginSwirlFeed();
    s_now ^= 1;
    t = s_picture[s_now];
    gfx_feed(t);
    gfx_clear(1, 1, black);
    for (int i = 0; i < 4; i++) {
        float x = (i & 1 ? gfx_view.x1 : gfx_view.x0) - 320, y = (i & 2 ? gfx_view.y1 : gfx_view.y0) - 240;
        whole[i].x = i & 1 ? 640.0f : 0;
        whole[i].y = i & 2 ? 480.0f : 0;
        /* it turns round a point 1 to the left and 7 below the middle, in the original's pixels */
        turned[i].x = 320 + c * x - s * y - 2 * WAY;
        turned[i].y = 240 + s * x + c * y + 14 * WAY;
    }
    lay(object, whole, 0xffffffffu, t, 0, 0, GFX_SPACE_STRETCH);
    if (isBright)
        lay(object + 1, turned, grey(255, 255 * 0.118f), t, GFX_ONE, GFX_ONE, GFX_SPACE_OPEN);
    else
        lay(object + 1, turned, grey((int)(255 * PART), 255 * (1 - (1 - sqrtf(0.5f + (float)brightness / 256)) / PART)), t,
            GFX_SRC_ALPHA, GFX_INV_SRC_ALPHA, GFX_SPACE_OPEN);
    s_owed += isBright ? 0 : ends ? 4 : 5;       /* quarters of 1/255 */
    take = s_owed / 4;
    s_owed -= take * 4;
    if (take)
        lay(object + 2, whole, grey(255, (float)take), 0, GFX_INV_SRC, GFX_ONE, GFX_SPACE_STRETCH);
}
