/* What lies over the picture of the ride: the power gauge, the numbers, the words. */
#include "ff7.h"
#include "coaster.h"

#define SET_BOX(p, left, top, w, h) \
    (p)->x0 = (left), (p)->y0 = (top), (p)->x1 = (left) + (w), (p)->y1 = (top), \
    (p)->x2 = (left), (p)->y2 = (top) + (h), (p)->x3 = (left) + (w), (p)->y3 = (top) + (h)
#define SET_TEXTURE_BOX(p, u, v, w, h) \
    (p)->u0 = (u), (p)->v0 = (v), (p)->u1 = (u) + (w), (p)->v1 = (v), \
    (p)->u2 = (u), (p)->v2 = (v) + (h), (p)->u3 = (u) + (w), (p)->v3 = (v) + (h)

/*
 * @routine jet 800A1A64 CoasterDrawPowerGauge
 * WHAT IT DOES: Draws the gauge that shows how strong the beams still are.
 * HOW: A bar 8 wide stands on the line 220 and is as high as the power, 8 to 128. Its foot is red. Its top turns from
 *      red to green the higher it is.
 * Entry: nothing. Exit: the next packet stands in the display.
 */
void CoasterDrawPowerGauge(void)
{
    POLY_G4 *bar;
    s32 power;
    s32 unused[2];

    bar = coaster_display->packets.g4;
    power = coaster_power;
    SET_XY4(bar, 20, 220 - power, 28, 220 - power, 20, 220, 28, 220);
    bar->r0 = 128 - power;
    bar->g0 = power;
    bar->b0 = 0;
    bar->r1 = 128 - power;
    bar->g1 = power;
    bar->b1 = 0;
    bar->r2 = 128;
    bar->g2 = 0;
    bar->b2 = 0;
    bar->r3 = 128;
    bar->g3 = 0;
    bar->b3 = 0;
    SetSemiTrans(bar, 0);
    addPrim(&coaster_display->ot2[1], bar);
    bar++;
    coaster_display->packets.g4 = bar;
}

/*
 * @routine jet 800A1B64 ShowCoasterHit
 * WHAT IT DOES: Shows the target that was shot last, turning, with the points it gave.
 * HOW: The node made for it at the start gets the model. It turns on in each frame. In its last 49 frames it is shown
 *      and hidden by turns. When the time is over coaster_shot_model is cleared.
 * Entry: the display, the number of the model, 0 or 91 for none, and how far it turns. Exit: nothing.
 */
void ShowCoasterHit(Display *display, s16 model, s32 turnX, s32 turnY, s32 turnZ)
{
    Target *target;

    if (model != 0 && model != 91) {
        coaster_shot_node[0]->model = coaster_model_by_number[model];
        coaster_shot_turn.vx += turnX;
        coaster_shot_turn.vy += turnY;
        coaster_shot_turn.vz += turnZ;
        if (coaster_shot_is_shown == 1) {
            RotMatrix(&coaster_shot_turn, &coaster_shot_node[0]->matrix);
            CoasterDrawShotModel(display, coaster_shot_node[0], 0, 0, target);
            CoasterDrawNumber(coaster_shot_points, 220, 160, 0, 24);
        }
        coaster_shot_frames--;
        if (coaster_shot_frames < 50) {
            if (coaster_shot_is_shown == 0) {
                coaster_shot_is_shown = 1;
            } else {
                coaster_shot_is_shown = 0;
            }
        }
        if (coaster_shot_frames == 0) {
            coaster_shot_model = 0;
        }
    }
}

/*
 * @routine jet 800A1CD8 CoasterDrawNumber
 * WHAT IT DOES: Draws a number of four digits.
 * HOW: Each digit is counted by taking the divisor away from the number plus 1 for as long as something stays. Zeros
 *      in front are left out unless they are asked for; the number 0 still shows its last digit. The digits stand 14
 *      apart and are 16 wide in the texture, from column 0x30 on.
 * Entry: the number, its place, 1 to show zeros in front, and the row of the texture, 0 or 24 for the two kinds of
 *      digits. Exit: the next packet stands in the display.
 */
void CoasterDrawNumber(s32 number, s16 x, s16 y, s16 showsZeros, s16 v)
{
    s32 divisor;
    u8 isBlank;
    s32 rest;
    s32 i;
    s32 digit;
    s32 right;
    POLY_FT4 *picture;

    divisor = 1000;
    isBlank = 1;
    rest = number + 1;
    picture = coaster_display->packets.ft4;
    for (i = 0; i < 4; i++) {
        digit = 0;
        while (divisor < rest) {
            rest -= divisor;
            digit++;
        }
        if (digit != 0) {
            isBlank = 0;
        }
        if (number == 0 && divisor == 1) {
            isBlank = 0;
        }
        if (showsZeros == 1 || digit != 0 || isBlank == 0) {
            picture->x0 = x + i * 14;
            picture->y0 = y;
            right = i * 14 + 16;
            picture->x1 = x + right;
            picture->y1 = y;
            picture->x2 = x + i * 14;
            picture->y2 = y + 16;
            picture->x3 = x + right;
            picture->y3 = y + 16;
            SET_RGB(picture, 128, 128, 128);
            SET_UV4(picture, digit * 16 + 0x30, v, digit * 16 + 0x40, v,
                    digit * 16 + 0x30, v + 18, digit * 16 + 0x40, v + 18);
            picture->tpage = coaster_picture_pages[8];
            picture->clut = coaster_picture_colours[8];
            SetSemiTrans(picture, 1);
            addPrim(&coaster_display->ot2[1], picture);
            picture++;
        }
        divisor /= 10;
    }
    coaster_display->packets.ft4 = picture;
}

/*
 * @routine jet 800A1F18 CoasterDrawPicture
 * WHAT IT DOES: Draws one of the loaded pictures over the ride.
 * HOW: A single polygon in the second ordering table, with the texture page and the colours of the picture's number.
 * Entry: the picture, its place and size on the screen, its place and size in the texture, and whether it is see-through.
 *      Exit: the next packet stands in the display.
 */
void CoasterDrawPicture(s16 id, s16 x, s16 y, s16 w, s16 h, u8 u, u8 v, u8 uw, u8 vh, u8 isSemi)
{
    POLY_FT4 *picture;

    picture = coaster_display->packets.ft4;
    SET_BOX(picture, x, y, w, h);
    SET_RGB(picture, 128, 128, 128);
    SET_TEXTURE_BOX(picture, u, v, uw, vh);
    picture->tpage = coaster_picture_pages[id];
    picture->clut = coaster_picture_colours[id];
    SetSemiTrans(picture, isSemi);
    addPrim(&coaster_display->ot2[1], picture);
    picture++;
    coaster_display->packets.ft4 = picture;
}

/*
 * @routine jet 800A2058 CoasterSetBlendPages
 * WHAT IT DOES: Sets the texture page and the way of see-through colours at the back and at the front of the world.
 * HOW: Two polygons of no size at all, the first in the last entry of the ordering table, the second in its third one.
 *      Their page and colours are those of picture 5.
 * Entry: nothing. Exit: the next packet stands in the display.
 */
void CoasterSetBlendPages(void)
{
    POLY_FT4 *empty;

    empty = coaster_display->packets.ft4;
    SET_XY4(empty, 0, 0, 0, 0, 0, 0, 0, 0);
    SET_RGB(empty, 128, 128, 128);
    SET_UV4(empty, 0, 0, 0, 0, 0, 0, 0, 0);
    empty->tpage = coaster_picture_pages[5];
    empty->clut = coaster_picture_colours[5];
    SetSemiTrans(empty, 0);
    addPrim(&coaster_display->ot[4095], empty);
    empty++;
    SET_XY4(empty, 0, 0, 0, 0, 0, 0, 0, 0);
    SET_RGB(empty, 128, 128, 128);
    SET_UV4(empty, 0, 0, 0, 0, 0, 0, 0, 0);
    empty->tpage = coaster_picture_pages[5];
    empty->clut = coaster_picture_colours[5];
    SetSemiTrans(empty, 0);
    addPrim(&coaster_display->ot[2], empty);
    empty++;
    coaster_display->packets.ft4 = empty;
}
