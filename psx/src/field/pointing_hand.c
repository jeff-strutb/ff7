/* The hand that points at the player's model. */
#include "ff7.h"
#include "event_records.h"

extern s16 pointerScreenX;
extern s16 pointerScreenY;
extern u8 pointer_buffer;
extern POLY_FT4 pointer_packets[];

s32 GetGraphType(void);
void FieldPointerDraw(u32 *ot);

#define NO_PLACE 32767

/* Sony's macros for the place of a texture and of its palette. */
#define getTPage(depth, mix, x, y) \
    ((GetGraphType() == 1 || GetGraphType() == 2) \
        ? ((depth) & 3) << 9 | ((mix) & 3) << 7 | ((y) & 0x300) >> 3 | ((x) & 0x3FF) >> 6 \
        : ((depth) & 3) << 7 | ((mix) & 3) << 5 | ((y) & 0x100) >> 4 | ((x) & 0x3FF) >> 6 | ((y) & 0x200) << 2)
#define getClut(x, y) ((y) << 6 | ((x) >> 4 & 0x3F))

/*
 * @routine field 800BC338 CreateFieldPointer
 * WHAT IT DOES: Makes the pointing hand ready, without a place yet.
 * HOW: Fills in what never changes in the packets of both buffers: no light, not mixed with what is behind, the
 *      texture page and the palette.
 * Entry: nothing. Exit: nothing.
 */
void CreateFieldPointer(void)
{
    u16 page;

    pointerScreenX = NO_PLACE;
    pointerScreenY = NO_PLACE;
    pointer_buffer = 0;
    setPolyFT4(&pointer_packets[0]);
    setPolyFT4(&pointer_packets[1]);
    setSemiTrans(&pointer_packets[0], 0);
    setSemiTrans(&pointer_packets[1], 0);
    setShadeTex(&pointer_packets[0], 1);
    setShadeTex(&pointer_packets[1], 1);
    page = getTPage(0, 0, 960, 256);
    pointer_packets[1].tpage = page;
    pointer_packets[0].tpage = page;
    pointer_packets[0].clut = pointer_packets[1].clut = getClut(256, 481);
    pointer_packets[0].r0 = 0;
    pointer_packets[1].r0 = 0;
    pointer_packets[0].g0 = 0;
    pointer_packets[1].g0 = 0;
    pointer_packets[0].b0 = 0;
    pointer_packets[1].b0 = 0;
}

/*
 * @routine field 800BC438 UpdateFieldPointer
 * WHAT IT DOES: Turns the pointing hand on or off by its button and draws it.
 * HOW: With setting 1 the hand is shown while the player may move, with bit 1 always.
 * Entry: the ordering table. Exit: nothing.
 */
void UpdateFieldPointer(u32 *ot)
{
    if (fieldState->mappedKeysPressed & 0x100) {
        savedGame.pointerSetting ^= 1;
    }
    if ((savedGame.pointerSetting == 1 && fieldState->playerLocked == 0) || savedGame.pointerSetting & 2) {
        FieldPointerDraw(ot);
    }
}

/*
 * @routine field 800BC4D4 FieldPointerDraw
 * WHAT IT DOES: Draws the pointing hand.
 * HOW: Keeps its place on the screen. The hand is 16 pixels wide and high and hangs to the right of the place and above
 *      it; near the right side it is turned over and hangs to the left, near the top it stands on its head below.
 * Entry: the ordering table; the place is in pointerScreenX and pointerScreenY, and nothing is drawn while pointerHidden is set or
 *        both are 32767. Exit: nothing.
 */
void FieldPointerDraw(u32 *ot)
{
    s16 x, y;

    if (pointerHidden != 0) {
        return;
    }
    if (pointerScreenX == NO_PLACE && pointerScreenY == NO_PLACE) {
        return;
    }
    x = pointerScreenX;
    if (pointerScreenX > 320) {
        x = 320;
    }
    if (pointerScreenX < 0) {
        x = 0;
    }
    if (pointerScreenY > 224) {
        y = 224;
    } else {
        y = pointerScreenY;
    }
    if (pointerScreenY < 0) {
        y = 0;
    }
    pointer_buffer ^= 1;
    if (x > 290) {
        pointer_packets[pointer_buffer].u0 = 143;
        pointer_packets[pointer_buffer].u1 = 127;
        pointer_packets[pointer_buffer].u2 = 143;
        pointer_packets[pointer_buffer].u3 = 127;
        pointer_packets[pointer_buffer].x0 = x - 16;
        pointer_packets[pointer_buffer].x1 = x;
        pointer_packets[pointer_buffer].x2 = x - 16;
        pointer_packets[pointer_buffer].x3 = x;
    } else {
        pointer_packets[pointer_buffer].u0 = 128;
        pointer_packets[pointer_buffer].u1 = 144;
        pointer_packets[pointer_buffer].u2 = 128;
        pointer_packets[pointer_buffer].u3 = 144;
        pointer_packets[pointer_buffer].x0 = x;
        pointer_packets[pointer_buffer].x1 = x + 16;
        pointer_packets[pointer_buffer].x2 = x;
        pointer_packets[pointer_buffer].x3 = x + 16;
    }
    if (y <= 16) {
        pointer_packets[pointer_buffer].v0 = 111;
        pointer_packets[pointer_buffer].v1 = 111;
        pointer_packets[pointer_buffer].v2 = 95;
        pointer_packets[pointer_buffer].v3 = 95;
        pointer_packets[pointer_buffer].y0 = y;
        pointer_packets[pointer_buffer].y1 = y;
        pointer_packets[pointer_buffer].y2 = y + 16;
        pointer_packets[pointer_buffer].y3 = y + 16;
    } else {
        pointer_packets[pointer_buffer].v0 = 96;
        pointer_packets[pointer_buffer].v1 = 96;
        pointer_packets[pointer_buffer].v2 = 112;
        pointer_packets[pointer_buffer].v3 = 112;
        pointer_packets[pointer_buffer].y0 = y - 16;
        pointer_packets[pointer_buffer].y1 = y - 16;
        pointer_packets[pointer_buffer].y2 = y;
        pointer_packets[pointer_buffer].y3 = y;
    }
    addPrim(ot, &pointer_packets[pointer_buffer]);
}
