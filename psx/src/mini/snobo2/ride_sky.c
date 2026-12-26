/* The sky of the Gold Saucer's snowboard game, and the fade to black at its end. */
#include "ff7.h"
#include "saucer_board.h"

/* a band of the sky that goes from one colour to another */
typedef struct {
    s16 y;
    s16 height;
    u32 upper;
    u32 lower;
} SkyBand;

extern SkyBand saucer_sky_bands[3];

/* The later graphics chips have a bit of the drawing mode elsewhere than the first one. */
#define IS_NEW_CHIP (GetGraphType() == 1 || GetGraphType() == 2)

/*
 * @routine snobo2 800A6E18 DrawSaucerSky
 * WHAT IT DOES: Draws the sky.
 * HOW: On a piece with flag 2 it is one box in a single colour. Elsewhere three bands go from one colour to another;
 *      they move up and down with the camera's tilt. When the last one begins below the top of the picture, a box in
 *      the sky's upper colour fills what is free above. Everything goes behind the slope. In the Japanese release
 *      there is no such box, and the bands stop when they have moved down to 24 pixels.
 * Entry: the camera's turns. Exit: the packets are linked in.
 */
void DrawSaucerSky(void)
{
    u32 *packet;
    u32 *last;
    FlatBox *box;
    SkyBand *band;
    s32 top;
    s32 y;
    s32 bottom;
    s32 count;

    packet = saucer_packet;
    last = &saucer_order_table[0xFFF];
    if (saucer_course_part->pieceFlags[saucer_piece_in_part] & 2) {
        box = (FlatBox *)packet;
        box->tag = 0x03000000;
        box->colour = 0x60F0A050;
        box->xy = 0xFF88FF60;
        box->size = 0x00F00140;
        LINK_PACKET(last, 0, box);
        saucer_packet = (u32 *)(box + 1);
        return;
    }
    top = -(saucer_camera.angle.vx >> 2) + 32;
#ifdef JAPAN
    if (top > 24) {
        top = 24;
    }
#endif
    band = saucer_sky_bands;
    count = 3;
    while (--count != -1) {
        packet[0] = 0x08000000;
        packet[1] = packet[3] = band->upper;
        packet[5] = packet[7] = band->lower;
#ifdef JAPAN
        y = top + band->y << 16;
        packet[2] = y | 0xFF60;
        packet[4] = y | 0xA0;
        y += band->height << 16;
        packet[6] = y | 0xFF60;
        packet[8] = y | 0xA0;
#else
        y = top + band->y;
        packet[2] = y << 16 | 0xFF60;
        packet[4] = y << 16 | 0xA0;
        bottom = y + band->height;
        packet[6] = bottom << 16 | 0xFF60;
        packet[8] = bottom << 16 | 0xA0;
#endif
        LINK_PACKET(last, 0, packet);
        packet += 9;
        band++;
    }
#ifndef JAPAN
    if (y >= -119) {
        box = (FlatBox *)packet;
        box->tag = 0x03000000;
        box->colour = 0x60D75C0F;
        box->xy = 0xFF88FF60;
        box->size = -(y + 120) << 16 | 0x140;
        LINK_PACKET(last, 0, box);
        packet = (u32 *)(box + 1);
    }
#endif
    saucer_packet = packet;
}

/*
 * @routine snobo2 800A7030 DarkenSaucerScreen
 * WHAT IT DOES: Lays a grey over the whole picture that is taken from it.
 * HOW: The grey is one number for red, green and blue. The box is 320 by 240 pixels. The packet that sets the
 *      blending to taking away is linked in after it, so it is drawn before it; which bits that needs depends on the
 *      graphics chip.
 * Entry: the grey, the place in the ordering table. Exit: the box and the packet with its mode are linked in.
 */
void DarkenSaucerScreen(s32 shade, u32 *orderTable)
{
    FlatBox *box;
    DR_MODE *mode;

    shade |= shade << 16 | shade << 8;
    box = (FlatBox *)saucer_packet;
    box->tag = 0x03000000;
    box->colour = shade | 0x62000000;
    box->xy = 0xFF88FF60;
    box->size = 0x00F00140;
    AddPrim(orderTable, box);
    box++;
    mode = (DR_MODE *)box;
    SetDrawMode(mode, 1, 0, IS_NEW_CHIP ? 0x100 : 0x40, 0);
    AddPrim(orderTable, mode);
    saucer_packet = (u32 *)(mode + 1);
}
