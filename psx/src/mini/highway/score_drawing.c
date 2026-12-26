/* What lies over the picture of the arcade's chase: the numbers and the pictures with words. */
#include "ff7.h"
/* highway.h says that this routine takes whole words, but it cuts them to the size of the packet's fields itself. */
#define DrawChasePicture DrawPictureOfWords
#include "highway.h"
#undef DrawChasePicture
#include "chase_more.h"

/*
 * @routine highway 800AF41C DrawChaseLargeNumber
 * WHAT IT DOES: draws a number of five digits, large.
 * HOW: each digit is counted by taking the divisor away from the number plus 1 for as long as something stays. Zeros in
 *      front are left out unless they are asked for; the number 0 still shows its last digit. The digits stand 12
 *      apart and are 16 wide in the texture, from row 200 on.
 * Entry: frame, the number, its place, 1 to show zeros in front. Exit: the packets.
 */
void DrawChaseLargeNumber(Frame *frame, s32 number, u16 x, s32 y, s16 showsZeros)
{
    s32 divisor;
    u8 isBlank;
    s32 rest;
    s32 i;
    s32 digit;
    s32 right;
    POLY_FT4 *picture;

    divisor = 10000;
    isBlank = 1;
    rest = number + 1;
    picture = frame->packets.ft4;
    for (i = 0; i < 5; i++) {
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
            picture->x0 = x + i * 12;
            picture->y0 = y;
            right = i * 12 + 16;
            picture->x1 = x + right;
            picture->y1 = y;
            picture->x2 = x + i * 12;
            picture->y2 = y + 16;
            picture->x3 = x + right;
            picture->y3 = y + 16;
            picture->r0 = 128;
            picture->g0 = 128;
            picture->b0 = 128;
            picture->u0 = digit * 16;
            picture->v0 = 200;
            picture->u1 = digit * 16 + 15;
            picture->v1 = 200;
            picture->u2 = digit * 16;
            picture->v2 = 215;
            picture->u3 = digit * 16 + 15;
            picture->v3 = 215;
            picture->tpage = chase_picture_pages[0];
            picture->clut = chase_picture_palettes[0];
            SetSemiTrans(picture, 0);
            addPrim(&frame->topOt[3], picture);
            picture++;
        }
        divisor /= 10;
    }
    frame->packets.ft4 = picture;
}

/*
 * @routine highway 800AF640 DrawChaseSmallNumber
 * WHAT IT DOES: draws a number of five digits, small.
 * HOW: as DrawChaseLargeNumber, but the digits stand 8 apart and are 8 wide in the texture, from row 224 on.
 * Entry: frame, the number, its place, 1 to show zeros in front. Exit: the packets.
 */
void DrawChaseSmallNumber(Frame *frame, s32 number, u16 x, s32 y, s16 showsZeros)
{
    s32 divisor;
    u8 isBlank;
    s32 rest;
    s32 i;
    s32 digit;
    s32 right;
    POLY_FT4 *picture;

    divisor = 10000;
    isBlank = 1;
    rest = number + 1;
    picture = frame->packets.ft4;
    for (i = 0; i < 5; i++) {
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
            picture->x0 = x + i * 8;
            picture->y0 = y;
            right = i * 8 + 8;
            picture->x1 = x + right;
            picture->y1 = y;
            picture->x2 = x + i * 8;
            picture->y2 = y + 16;
            picture->x3 = x + right;
            picture->y3 = y + 16;
            picture->r0 = 128;
            picture->g0 = 128;
            picture->b0 = 128;
            picture->u0 = digit * 8;
            picture->v0 = 224;
            picture->u1 = digit * 8 + 8;
            picture->v1 = 224;
            picture->u2 = digit * 8;
            picture->v2 = 239;
            picture->u3 = digit * 8 + 8;
            picture->v3 = 239;
            picture->tpage = chase_picture_pages[0];
            picture->clut = chase_picture_palettes[0];
            SetSemiTrans(picture, 0);
            addPrim(&frame->topOt[3], picture);
            picture++;
        }
        divisor /= 10;
    }
    frame->packets.ft4 = picture;
}

/*
 * @routine highway 800AF858 DrawChasePicture
 * WHAT IT DOES: draws one of the loaded pictures over the chase.
 * HOW: a single polygon with the texture page and the colours of the picture's number.
 * Entry: frame, the picture's number, its place and size on the screen, its place and size in the texture, and whether
 *      it is see-through. Exit: its packet.
 */
void DrawChasePicture(Frame *frame, s16 id, s16 x, s16 y, s16 w, s16 h, u8 u, u8 v, u8 uw, u8 vh, u8 isSemi)
{
    POLY_FT4 *picture;

    picture = frame->packets.ft4;
    picture->x0 = x;
    picture->y0 = y;
    picture->x1 = x + w;
    picture->y1 = y;
    picture->x2 = x;
    picture->y2 = y + h;
    picture->x3 = x + w;
    picture->y3 = y + h;
    picture->r0 = 128;
    picture->g0 = 128;
    picture->b0 = 128;
    picture->u0 = u;
    picture->v0 = v;
    picture->u1 = u + uw;
    picture->v1 = v;
    picture->u2 = u;
    picture->v2 = v + vh;
    picture->u3 = u + uw;
    picture->v3 = v + vh;
    picture->tpage = chase_picture_pages[id];
    picture->clut = chase_picture_palettes[id];
    SetSemiTrans(picture, isSemi);
    addPrim(&frame->topOt[3], picture);
    picture++;
    frame->packets.ft4 = picture;
}
