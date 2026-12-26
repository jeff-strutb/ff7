/* Shadow Flare: the colour behind the battle. */
#include "shadow_flare.h"

/*
 * @routine m_sflea 801B0074 FillShadowFlareBackground
 * WHAT IT DOES: Fills the whole picture behind the actors with one colour.
 * HOW: Thirty bars across the screen, each 6 lines high, all at the farthest depth.
 * Entry: the three parts of the colour. Exit: the packet pointer behind the bars.
 */
void FillShadowFlareBackground(u8 red, u8 green, u8 blue)
{
    PsxFlatQuad *bar;
    s32 bars;
    s32 left;
    s32 right;
    s32 step;
    u32 colour;
    s32 i;

    bar = shadow_flare_packets;
    bars = 30;
    left = 0;
    right = 319;
    step = 6 << 16;
    colour = red | green << 8 | blue << 16;
    for (i = 0; i < bars; i++) {
        bar->point2 = left;
        bar->point3 = right;
        left += step;
        right += step;
        bar->point0 = left;
        bar->point1 = right;
        bar->colour = colour;
        setPolyF4(bar);
        addPrim(&battle_frame->depths[FARTHEST_DEPTH], bar);
        bar++;
    }
    shadow_flare_packets = bar;
}
