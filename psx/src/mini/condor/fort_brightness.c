/* The brightness of the map, which changes when a window opens, and the new colours of models. */
#include "condor.h"

/* The fade is over for this draw buffer. When it is over for both, its number is kept and the next can begin. */
extern __inline__ void EndFortFade(void)
{
    if (!fort_draw_buffer) {
        fort_fade_first_buffer = 0;
    } else {
        fort_fade_second_buffer = 0;
    }
    if (!(fort_fade_first_buffer | fort_fade_second_buffer)) {
        last_fort_fade = fort_fade;
        fort_fade = 0;
    }
}

/* All tiles of the map get brighter by one step. */
extern __inline__ void RaiseFortTiles(SPRT_16 *tile)
{
    s32 i;

    for (i = 0; i < MAP_TILES; i++, tile++) {
        tile->r0 += 16;
        tile->g0 += 16;
        tile->b0 += 16;
    }
}

extern __inline__ void LowerFortTiles(SPRT_16 *tile)
{
    s32 i;

    for (i = 0; i < MAP_TILES; i++, tile++) {
        tile->r0 -= 16;
        tile->g0 -= 16;
        tile->b0 -= 16;
    }
}

/*
 * @routine condor 800A4B2C StartFortDimming
 * WHAT IT DOES: Dims the map to half its brightness, for a notice.
 * HOW: Notes whether the map is above or below that now, so that the fade goes the right way.
 * Entry: nothing. Exit: fade 2 runs in both draw buffers.
 */
void StartFortDimming(void)
{
    if (fort_buffers[fort_draw_buffer].tiles[0].r0 > 80) {
        last_fort_fade = 1;
    } else {
        last_fort_fade = 3;
    }
    fort_fade = 2;
    fort_fade_first_buffer = fort_fade_second_buffer = 1;
}

/*
 * @routine condor 800A4BB0 StepFortDimming
 * WHAT IT DOES: Does one step of the fade to half brightness.
 * HOW: Lowers the tiles of this draw buffer after a bright map and raises them after a dark one. The fade ends when both
 *      buffers have the value.
 * Entry: nothing. Exit: last_fort_fade is the last fade once it is over.
 */
void StepFortDimming(void)
{
    SPRT_16 *tile;
    s32 i;

    tile = fort_buffers[fort_draw_buffer].tiles;
    if (last_fort_fade == 1) {
        if (tile->r0 > 80) {
            for (i = 0; i < MAP_TILES; tile++, i++) {
                tile->r0 -= 16;
                tile->g0 -= 16;
                tile->b0 -= 16;
            }
        } else {
            EndFortFade();
        }
    }
    if (last_fort_fade == 3) {
        if (tile->r0 < 80) {
            RaiseFortTiles(tile);
        } else {
            EndFortFade();
        }
    }
    if (last_fort_fade == 2) {
        EndFortFade();
    }
}

/*
 * @routine condor 800A4DFC UpdateFortBrightness
 * WHAT IT DOES: Gives models their new colours and does one step of the map's fade.
 * HOW: The list of colour changes is worked off for this draw buffer and emptied. An entry with its top bit set gets a
 *      blue tint: the strongest colour of each corner in blue and half of it in the others. Fade 1 goes to full
 *      brightness, 2 to half, 3 to dark.
 * Entry: nothing. Exit: fort_colour_change_count is 0.
 */
void UpdateFortBrightness(void)
{
    FortFace *face;
    FortFaceColours *colours;
    POLY_G3 *poly;
    SPRT_16 *tile;
    s32 count;
    s32 tint;
    s16 light;
    s32 level;
    s32 i;
    s32 j;

    if (fort_colour_change_count) {
        for (i = 0; i < fort_colour_change_count; i++) {
            face = fort_colour_changes[i].faces;
            count = fort_colour_changes[i].count;
            colours = fort_colour_changes[i].colours;
            tint = count & 0x8000;
            count &= 0x7FFF;
            if (!tint) {
                for (j = 0; j < count; j++, face++, colours++) {
                    poly = &face->polys[fort_draw_buffer];
                    poly->r0 = colours->r0;
                    poly->g0 = colours->g0;
                    poly->b0 = colours->b0;
                    poly->r1 = colours->r1;
                    poly->g1 = colours->g1;
                    poly->b1 = colours->b1;
                    poly->r2 = colours->r2;
                    poly->g2 = colours->g2;
                    poly->b2 = colours->b2;
                }
            } else {
                for (j = 0; j < count; face++, colours++, j++) {
                    poly = &face->polys[fort_draw_buffer];
                    light = colours->r0;
                    if (light < colours->g0) {
                        light = colours->g0;
                    }
                    if (light < colours->b0) {
                        light = colours->b0;
                    }
                    poly->b0 = light;
                    poly->r0 = poly->g0 = light >> 1;
                    light = colours->r1;
                    if (light < colours->g1) {
                        light = colours->g1;
                    }
                    if (light < colours->b1) {
                        light = colours->b1;
                    }
                    poly->b1 = light;
                    poly->r1 = poly->g1 = light >> 1;
                    light = colours->r2;
                    if (light < colours->g2) {
                        light = colours->g2;
                    }
                    if (light < colours->b2) {
                        light = colours->b2;
                    }
                    poly->b2 = light;
                    poly->r2 = poly->g2 = light >> 1;
                }
            }
        }
        fort_colour_change_count = 0;
    }
    switch (fort_fade) {
    case 1:
        tile = fort_buffers[fort_draw_buffer].tiles;
        level = tile->r0;
        if (level < 128) {
            RaiseFortTiles(tile);
        } else {
            EndFortFade();
        }
        break;
    case 2:
        StepFortDimming();
        break;
    case 3:
        tile = fort_buffers[fort_draw_buffer].tiles;
        if (tile->r0 > 48) {
            LowerFortTiles(tile);
        } else {
            EndFortFade();
        }
        break;
    }
}
