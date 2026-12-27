/* ending_stars.cpp: the stars after the last film (psx/src/field/ending/ending_stars.c). 256 of them stand in 16
 * columns and 16 rows, each a short line that is dark at its far end. One that is past the viewer goes back to the
 * far end. The original moves them by 32 and by 128 in turns, 30 times a second; here it is 40 in every tick. */
#include "game.h"
#include "dev.h"
#include "kept.h"
#include "ending_stars.h"

enum { STARS = 256, FAR_AWAY = 0x4000, VIEWER = 1024, LENGTH = 512, STEP = 40 };

static KEPT s16 s_depth[STARS];
static KEPT u8 s_round[STARS];                   /* a star that began anew is another one: nothing leads from the old */

void StartEndingStars(void)
{
    uint32_t roll = gfx_ticks();
    for (int i = 0; i < STARS; i++) {
        roll = roll * 1103515245u + 12345;
        s_depth[i] = (s16)((roll >> 16 & 0x7fff) / 2 + FAR_AWAY);
        s_round[i] = 0;
    }
}

static uint32_t shade(int light, int depth) { return (uint32_t)(light > depth ? light - depth : 0); }

void DrawEndingStars(void)
{
    gfx_state keep = gfx_st;
    int space = gfx_space;
    gfx_space = GFX_SPACE_OPEN;
    gfx_st.texture = 0;
    gfx_st.blend = gfx_st.atest = gfx_st.ztest = gfx_st.zwrite = gfx_st.specular = gfx_st.flat = 0;
    gfx_st.cull = GFX_CULL_NONE;
    for (int i = 0; i < STARS; i++) {
        gfx_vtx v[2] = {};
        gfx_call c = {};
        int x = (i & 15) * 0x400 - 0x2000, y = (i >> 4) * 0x100 - 1005, dark;
        s_depth[i] -= STEP;
        if (s_depth[i] < 0) {
            s_depth[i] = FAR_AWAY;
            s_round[i]++;
        }
        for (int k = 0; k < 2; k++) {
            float z = (float)(s_depth[i] + VIEWER - k * LENGTH);
            v[k].x = 320 + (float)x * 512 / z;
            v[k].y = 240 + (float)y * 1024 / z;  /* its picture has 240 lines, of twice the height */
            v[k].w = 1;
        }
        dark = s_depth[i] >> 6;
        v[0].argb = 0xff000000u;
        v[1].argb = 0xff000000u | shade(160, dark) << 16 | shade(220, dark) << 8 | shade(250, dark);
        c.object = (uint64_t)(uintptr_t)s_depth + (uint64_t)(i + s_round[i] * STARS);
        c.prim = GFX_LINES;
        c.v = v;
        c.nv = 2;
        c.noclip = 1;
        gfx_draw(&c);
    }
    gfx_space = space;
    gfx_st = keep;
}
