/* The bands across the screen that make it white and open it again. */
#include "ultima.h"

#define WHITE 0xFFFFFF
#define LEFT_MIDDLE 0x5A0000            /* the screen's middle line: y in the upper half, x in the lower */
#define RIGHT_MIDDLE 0x5A013F
#define RIGHT_TOP 0x13F

#define setXY(p, n, place) (*(s32 *)&(p)->x##n = (place))

/*
 * @routine m_altema 801B0580 DrawUltimaWhiteBands
 * WHAT IT DOES: Covers the screen with bands of one colour.
 * HOW: They lie one below the other from the top. All are half clear, so the picture gets lighter with their colour.
 * Entry: what to draw with, the frame, which is not used. Exit: the next free place for a packet.
 */
POLY_G4 *DrawUltimaWhiteBands(BandWork *work, s16 frame)
{
    POLY_G4 *packet;
    s32 height;
    s32 count;
    s32 left;
    s32 right;
    s32 colour;
    s32 i;

    packet = work->packet;
    count = work->count;
    left = 0;
    right = RIGHT_TOP;
    height = work->height << 16;
    colour = work->colour;
    for (i = 0; i < count; i++) {
        setXY(packet, 2, left);
        setXY(packet, 3, right);
        left += height;
        right += height;
        setXY(packet, 0, left);
        setXY(packet, 1, right);
        setColour0(packet, setColour1(packet, setColour2(packet, setColour3(packet, colour))));
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&work->depths[4], packet);
        packet++;
    }
    return packet;
}

/*
 * @routine m_altema 801B0650 DrawUltimaOpeningBands
 * WHAT IT DOES: Draws the white that goes up and down from the screen's middle and leaves a clear strip that widens.
 * HOW: Once upwards and once downwards. The bands the strip has reached are passed over; from there the colour
 *      grows from band to band until it is white.
 * Entry: what to draw with, how many bands are clear on each side. Exit: the next free place for a packet.
 */
POLY_G4 *DrawUltimaOpeningBands(BandWork *work, s16 clear)
{
    POLY_G4 *packet;
    s32 height;
    s32 count;
    s32 left;
    s32 right;
    s32 colour;
    s32 step;
    s32 i;

    packet = work->packet;
    count = work->count;
    left = LEFT_MIDDLE;
    right = RIGHT_MIDDLE;
    height = work->height << 16;
    colour = 0;
    step = work->colour;
    for (i = 0; i < count; i++) {
        if (i < clear) {
            left -= height;
            right -= height;
            continue;
        }
        setXY(packet, 2, left);
        setXY(packet, 3, right);
        left -= height;
        right -= height;
        setXY(packet, 0, left);
        setXY(packet, 1, right);
        setColour2(packet, setColour3(packet, colour));
        colour += step;
        if (colour > WHITE) {
            colour = WHITE;
        }
        setColour0(packet, setColour1(packet, colour));
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&work->depths[4], packet);
        packet++;
    }
    left = LEFT_MIDDLE;
    right = RIGHT_MIDDLE;
    colour = 0;
    step = work->colour;
    for (i = 0; i < count; i++) {
        if (i < clear) {
            left += height;
            right += height;
            continue;
        }
        setXY(packet, 0, left);
        setXY(packet, 1, right);
        left += height;
        right += height;
        setXY(packet, 2, left);
        setXY(packet, 3, right);
        setColour0(packet, setColour1(packet, colour));
        colour += step;
        if (colour > WHITE) {
            colour = WHITE;
        }
        setColour2(packet, setColour3(packet, colour));
        setlen(packet, 8);
        setcode(packet, 0x3A);
        addPrim(&work->depths[4], packet);
        packet++;
    }
    return packet;
}
