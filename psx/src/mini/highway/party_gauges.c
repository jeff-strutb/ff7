/* The five gauges of the motorcycle chase: the strength of the player and of the four in the truck. */
#include "ff7.h"
#include "highway.h"
#include "chase_more.h"

/* the colour of a bar: green, and after a blow redder the stronger the flash is */
#define GET_BAR_COLOUR(red, green, flash) \
    do { \
        (red) = (flash) * 2; \
        (green) = 128 - (flash); \
    } while (0)

/*
 * @routine highway 800AE98C HurtHighwayParty
 * WHAT IT DOES: takes strength from one of the five.
 * HOW: number 2 loses nothing more below 30. When one has none left, the same loss goes to another of the four in the
 *      truck, the last one after him that still has some.
 * Entry: who = 0 the player, 1 to 4 those in the truck, damage = the loss. Exit: chase_strengths.
 */
void HurtHighwayParty(u8 who, s16 damage)
{
    u8 isFound;
    u8 i;
    u8 other;

    if (chase_strengths[2].left < 30 && who == 2) {
        damage = 0;
    }
    chase_strengths[who].flash = 112;
    chase_strengths[who].damageTaken += damage;
    if (damage < chase_strengths[who].left) {
        chase_strengths[who].left -= damage;
    } else {
        chase_strengths[who].left = 0;
    }
    if (chase_strengths[who].left == 0) {
        isFound = 0;
        for (i = 0; i < 4; i++) {
            other = (who + i) % 4 + 1;
            if (chase_strengths[other].left) {
                who = other;
                isFound = 1;
            }
        }
        if (isFound == 1) {
            chase_strengths[who].flash = 112;
            chase_strengths[who].damageTaken += damage;
            if (damage < chase_strengths[who].left) {
                chase_strengths[who].left -= damage;
            } else {
                chase_strengths[who].left = 0;
            }
        }
    }
}

/*
 * @routine highway 800AEB88 DrawStrengthGauges
 * WHAT IT DOES: draws the five gauges.
 * HOW: now and then a face takes the picture 2 for a frame and then 1 again, but not when the strength is nearly gone.
 *      The bar's flash after a blow gets weaker.
 * Entry: frame = the frame. Exit: the gauges' packets.
 */
void DrawStrengthGauges(Frame *frame)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (rand() % 30 == 0 && chase_strengths[i].face == 1 && chase_strengths[i].left > 10) {
            chase_strengths[i].face = 3;
        }
        if (chase_strengths[i].face > 1) {
            chase_strengths[i].face--;
        }
        DrawStrengthGauge(frame, i, chase_strengths[i].flash, chase_strengths[i].face);
        if (chase_strengths[i].flash) {
            chase_strengths[i].flash -= 8;
        }
    }
}

/*
 * @routine highway 800AECE4 DrawStrengthGauge
 * WHAT IT DOES: draws one gauge.
 * HOW: three pictures: the bar, up to 63 wide by the strength that is left, green and after a blow red; the face, dark
 *      when there is no strength left; the plate behind them.
 * Entry: frame = the frame, number = 0 to 4, flash = 0 to 112, how red the bar is, face = the face's picture.
 * Exit: three packets.
 */
void DrawStrengthGauge(frame, number, flash, face)
Frame *frame;
s16 number;
s32 flash;
u8 face;
{
    s32 width;
    s32 red;
    s32 green;
    s32 faceR;
    s32 faceG;
    s32 faceB;
    POLY_FT4 *picture;

    if (chase_strengths[number].full) {
        width = chase_strengths[number].left * 64 / chase_strengths[number].full - 1;
        if (width < 0) {
            width = 0;
        }
    } else {
        width = 0;
    }
    GET_BAR_COLOUR(red, green, flash);
    if (chase_strengths[number].left == 0) {
        faceR = 48;
        faceG = 48;
        faceB = 48;
    } else {
        faceR = 128;
        faceG = 128;
        faceB = 128;
    }
    picture = frame->packets.ft4;
    picture->x0 = strength_gauges[number].barX;
    picture->y0 = strength_gauges[number].barY;
    picture->x1 = strength_gauges[number].barX + width;
    picture->y1 = strength_gauges[number].barY;
    picture->x2 = strength_gauges[number].barX;
    picture->y2 = strength_gauges[number].barY + 4;
    picture->x3 = strength_gauges[number].barX + width;
    picture->y3 = strength_gauges[number].barY + 4;
    picture->r0 = red;
    picture->g0 = green;
    picture->b0 = 0;
    picture->u0 = 0;
    picture->v0 = 56;
    picture->u1 = 0;
    picture->v1 = 56;
    picture->u2 = 0;
    picture->v2 = 61;
    picture->u3 = 0;
    picture->v3 = 61;
    picture->tpage = gauge_texture_page;
    picture->clut = gauge_palette;
    addPrim(&frame->topOt[3], picture);
    picture++;
    picture->x0 = strength_gauges[number].faceLeft + strength_gauges[number].x;
    picture->y0 = strength_gauges[number].y + 1;
    picture->x1 = strength_gauges[number].faceSize + (strength_gauges[number].faceLeft + strength_gauges[number].x);
    picture->y1 = strength_gauges[number].y + 1;
    picture->x2 = strength_gauges[number].faceLeft + strength_gauges[number].x;
    picture->y2 = strength_gauges[number].y + 1 + strength_gauges[number].faceSize;
    picture->x3 = strength_gauges[number].faceSize + (strength_gauges[number].faceLeft + strength_gauges[number].x);
    picture->y3 = strength_gauges[number].y + 1 + strength_gauges[number].faceSize;
    picture->r0 = faceR;
    picture->g0 = faceG;
    picture->b0 = faceB;
    picture->u0 = strength_gauges[number].u[face];
    picture->v0 = strength_gauges[number].v[face];
    picture->u1 = strength_gauges[number].u[face] + strength_gauges[number].faceSize;
    picture->v1 = strength_gauges[number].v[face];
    picture->u2 = strength_gauges[number].u[face];
    picture->v2 = strength_gauges[number].v[face] + strength_gauges[number].faceSize;
    picture->u3 = strength_gauges[number].u[face] + strength_gauges[number].faceSize;
    picture->v3 = strength_gauges[number].v[face] + strength_gauges[number].faceSize;
    picture->tpage = gauge_texture_page;
    picture->clut = gauge_palette;
    addPrim(&frame->topOt[3], picture);
    picture++;
    picture->x0 = strength_gauges[number].x;
    picture->y0 = strength_gauges[number].y;
    picture->x1 = strength_gauges[number].w + strength_gauges[number].x;
    picture->y1 = strength_gauges[number].y;
    picture->x2 = strength_gauges[number].x;
    picture->y2 = strength_gauges[number].h + strength_gauges[number].y;
    picture->x3 = strength_gauges[number].w + strength_gauges[number].x;
    picture->y3 = strength_gauges[number].h + strength_gauges[number].y;
    picture->r0 = 128;
    picture->g0 = 128;
    picture->b0 = 128;
    picture->u0 = strength_gauges[number].u[0];
    picture->v0 = strength_gauges[number].v[0];
    picture->u1 = strength_gauges[number].u[0] + strength_gauges[number].w;
    picture->v1 = strength_gauges[number].v[0];
    picture->u2 = strength_gauges[number].u[0];
    picture->v2 = strength_gauges[number].v[0] + strength_gauges[number].h;
    picture->u3 = strength_gauges[number].u[0] + strength_gauges[number].w;
    picture->v3 = strength_gauges[number].v[0] + strength_gauges[number].h;
    picture->tpage = gauge_texture_page;
    picture->clut = gauge_palette;
    addPrim(&frame->topOt[3], picture);
    picture++;
    frame->packets.ft4 = picture;
}
