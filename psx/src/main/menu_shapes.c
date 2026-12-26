/* The small shapes of the menus' 320 by 240 screen: rows of small letters, gauges, frames, scroll bars,
 * shaded bars, parts of the window picture and numbers. Every shape is one packet or more, made where
 * next_packet points and hung into the list of the frame, menu_draw_list. */
#include "ff7.h"

#define PALETTE_X 256
#define SMALL_PALETTE_Y 480
#define SIGN_WIDTH 8
#define SIGNS_END 255
#define DIGIT_U 136                     /* where the small digits stand in the window picture */
#define DIGIT_WIDTH 7
#define DIGIT_HEIGHT 8

/* Three lines in a row. */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0, g0, b0, code;
    /* 0x08 */ s16 x0, y0, x1, y1, x2, y2, x3, y3;
    /* 0x18 */ u32 pad;                 /* a pattern that ends the packet */
} LINE_F4;

/* A thin gauge of a value against its maximum. */
typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ s16 value;
    /* 0x0A */ s16 max;
    /* 0x0C */ s16 changeKind;          /* 0 no change, 1 a gain, others a loss */
    /* 0x0E */ s16 otherValue;          /* the value after the change */
    /* 0x10 */ u8 red;
    /* 0x11 */ u8 green;
    /* 0x12 */ u8 blue;
} Gauge;

/* A scroll bar beside a list. */
typedef struct {
    /* 0x00 */ s16 shown;               /* rows on the screen */
    /* 0x02 */ s16 total;
    /* 0x04 */ s16 first;               /* the first row on the screen */
    /* 0x06 */ s16 x;
    /* 0x08 */ s16 y;
    /* 0x0A */ s16 w;
    /* 0x0C */ s16 h;
} ScrollBar;

/* The place for the next packet, whatever its kind. */
typedef union {
    SPRT *sprt;
    POLY_G4 *g4;
    TILE *tile;
    LINE_F2 *line;
    LINE_F4 *lines;
} PacketPointer;

/* This file has it as its own, so it is not reached through $gp. */
PacketPointer next_packet;
extern u8 most_letters;                   /* the most letters a row may have */
extern u32 *menu_draw_list;

void AddPrim(void *list, void *packet);
void SetPolyG4(POLY_G4 *packet);
void SetSemiTrans(void *packet, s32 on);
void SetShadeTex(void *packet, s32 on);
u16 GetClut(s32 x, s32 y);
void DrawModeAdd(s32 toScreen, s32 dither, s32 page, RECT *part);
void DrawMenuSignLow(s16 x, s16 y, u8 letter, u8 colour);

#define setLineF4(p) setlen(p, 6), setcode(p, 0x4C), (p)->pad = 0x55555555
#define setXY0(p, x, y) (p)->x0 = (x), (p)->y0 = (y)
#define setXY2(p, xa, ya, xb, yb) (p)->x0 = (xa), (p)->y0 = (ya), (p)->x1 = (xb), (p)->y1 = (yb)
#define setXY4(p, xa, ya, xb, yb, xc, yc, xd, yd) (p)->x0 = (xa), (p)->y0 = (ya), (p)->x1 = (xb), \
    (p)->y1 = (yb), (p)->x2 = (xc), (p)->y2 = (yc), (p)->x3 = (xd), (p)->y3 = (yd)
#define setXYWH(p, x, y, w, h) setXY4(p, x, y, (x) + (w), y, x, (y) + (h), (x) + (w), (y) + (h))
#define setUV0(p, u, v) (p)->u0 = (u), (p)->v0 = (v)
#define setWH(p, width, height) (p)->w = (width), (p)->h = (height)
#define setRGB0(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)
#define setRGB1(p, red, green, blue) (p)->r1 = (red), (p)->g1 = (green), (p)->b1 = (blue)
#define setRGB2(p, red, green, blue) (p)->r2 = (red), (p)->g2 = (green), (p)->b2 = (blue)
#define setRGB3(p, red, green, blue) (p)->r3 = (red), (p)->g3 = (green), (p)->b3 = (blue)

void DrawMenuSignsLow(s16 x, s16 y, u8 *text, u8 colour);
void DrawGaugeLow(Gauge *gauge);
void DrawGreyOutlineLow(s32 x, s32 y, s32 w, s32 h, s32 level);
void DrawRectFrameLow(RECT *rect);
void DrawRaisedBoxLow(RECT *rect);
void DrawScrollBarLow(ScrollBar *bar);
void DrawShadedBarLow(s16 x, s16 y, s16 w, s16 h, u8 red, u8 green, u8 blue);
void DrawReelShadingLow(s16 x, s16 y, s16 w, s16 h);
void DrawMenuSpriteLow(s16 x, s16 y, s16 u, s16 v, s16 w, s16 h, s16 palette, s16 seeThrough);
void DrawNumberLow(s16 x, s16 y, u32 number, u8 digits, u8 palette);
void DrawNumberZerosLow(s16 x, s16 y, u32 number, u8 digits, u8 palette);

/*
 * @routine main 80027354 DrawMenuSignsLow
 * WHAT IT DOES: Draws a row of small letters.
 * HOW: Letter by letter, 8 dots apart, until a 255 or until most_letters letters are drawn.
 * Entry: the place, the letters (none if the pointer is 0), the colour. Exit: the packets.
 */
void DrawMenuSignsLow(s16 x, s16 y, u8 *text, u8 colour)
{
    s16 i;

    if (text != NULL) {
        for (i = 0; i < most_letters; i++) {
            if (*text == SIGNS_END) {
                break;
            }
            DrawMenuSignLow(x, y, *text++, colour);
            x += SIGN_WIDTH;
        }
    }
}

/*
 * @routine main 80027408 DrawGaugeLow
 * WHAT IT DOES: Draws a thin gauge of a value against its maximum, with the change that is about to come.
 * HOW: Three shaded rectangles: the value from its colour to light grey, the value after the change in
 *      green for a gain and red for a loss, and a dark red ground a line higher than the others.
 * Entry: the gauge. Exit: up to three packets; none if the maximum is 0.
 */
void DrawGaugeLow(Gauge *gauge)
{
    s16 otherWidth;
    s16 width;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 red;
    u8 green;
    u8 blue;

    if (gauge->max) {
        w = gauge->w;
        otherWidth = w * gauge->otherValue / gauge->max;
        width = w * gauge->value / gauge->max;
        x = gauge->x;
        y = gauge->y;
        h = gauge->h;
        SetPolyG4(next_packet.g4);
        setXYWH(next_packet.g4, x, y, width, h);
        red = gauge->red;
        green = gauge->green;
        blue = gauge->blue;
        setRGB0(next_packet.g4, red, green, blue);
        setRGB1(next_packet.g4, 200, 200, 200);
        setRGB2(next_packet.g4, red, green, blue);
        setRGB3(next_packet.g4, 200, 200, 200);
        AddPrim(menu_draw_list, next_packet.g4++);
        if (gauge->changeKind) {
            if (gauge->changeKind == 1) {
                red = 0;
                green = 200;
                blue = 80;
            } else {
                red = 200;
                green = 0;
                blue = 0;
            }
            SetPolyG4(next_packet.g4);
            setXYWH(next_packet.g4, x, y, otherWidth, h);
            setRGB0(next_packet.g4, red, green, blue);
            setRGB1(next_packet.g4, red, green, blue);
            setRGB2(next_packet.g4, red, green, blue);
            setRGB3(next_packet.g4, red, green, blue);
            AddPrim(menu_draw_list, next_packet.g4++);
        }
        SetPolyG4(next_packet.g4);
        setXY4(next_packet.g4, x, y, x + w, y, x, y + h + 1, x + w, y + h + 1);
        setRGB0(next_packet.g4, 80, 0, 0);
        setRGB1(next_packet.g4, 80, 0, 0);
        setRGB2(next_packet.g4, 0, 0, 0);
        setRGB3(next_packet.g4, 0, 0, 0);
        AddPrim(menu_draw_list, next_packet.g4++);
    }
}

/*
 * @routine main 80027990 DrawGreyOutlineLow
 * WHAT IT DOES: Draws the outline of a rectangle in a grey of any brightness.
 * HOW: Three lines in a row for the top, the right and the bottom, one line for the left side.
 * Entry: the place and the size, the brightness. Exit: two packets.
 */
void DrawGreyOutlineLow(s32 x, s32 y, s32 w, s32 h, s32 level)
{
    setLineF4(next_packet.lines);
    setXY4(next_packet.lines, x, y, x + w - 1, y, x + w - 1, y + h - 1, x, y + h - 1);
    setRGB0(next_packet.lines, level, level, level);
    AddPrim(menu_draw_list, next_packet.lines++);
    setLineF2(next_packet.line);
    setXY2(next_packet.line, x, y, x, y + h - 1);
    setRGB0(next_packet.line, level, level, level);
    AddPrim(menu_draw_list, next_packet.line++);
}

/*
 * @routine main 80027B84 DrawRectFrameLow
 * WHAT IT DOES: Draws a see-through box that looks pressed in: the trough of a scroll bar.
 * HOW: Dark lines at the top and the left, lighter ones at the bottom and the right, a grey ground.
 * Entry: the rectangle. Exit: five packets.
 */
void DrawRectFrameLow(RECT *rect)
{
    setLineF2(next_packet.line);
    SetSemiTrans(next_packet.line, 1);
    setXY2(next_packet.line, rect->x, rect->y, rect->x + rect->w - 1, rect->y);
    setRGB0(next_packet.line, 16, 16, 16);
    AddPrim(menu_draw_list, next_packet.line++);
    setLineF2(next_packet.line);
    SetSemiTrans(next_packet.line, 1);
    setXY2(next_packet.line, rect->x, rect->y + rect->h - 1, rect->x + rect->w - 1, rect->y + rect->h - 1);
    setRGB0(next_packet.line, 112, 112, 112);
    AddPrim(menu_draw_list, next_packet.line++);
    setLineF2(next_packet.line);
    SetSemiTrans(next_packet.line, 1);
    setXY2(next_packet.line, rect->x, rect->y, rect->x, rect->y + rect->h - 1);
    setRGB0(next_packet.line, 32, 32, 32);
    AddPrim(menu_draw_list, next_packet.line++);
    setLineF2(next_packet.line);
    SetSemiTrans(next_packet.line, 1);
    setXY2(next_packet.line, rect->x + rect->w - 1, rect->y, rect->x + rect->w - 1, rect->y + rect->h - 1);
    setRGB0(next_packet.line, 112, 112, 112);
    AddPrim(menu_draw_list, next_packet.line++);
    setTile(next_packet.tile);
    SetSemiTrans(next_packet.tile, 1);
    setXY0(next_packet.tile, rect->x, rect->y);
    setWH(next_packet.tile, rect->w, rect->h);
    setRGB0(next_packet.tile, 80, 80, 80);
    AddPrim(menu_draw_list, next_packet.tile++);
}

/*
 * @routine main 80028030 DrawRaisedBoxLow
 * WHAT IT DOES: Draws a solid box that looks raised: the grip of a scroll bar.
 * HOW: Light lines at the top and the left, darker ones at the bottom and the right, a grey ground.
 * Entry: the rectangle. Exit: five packets.
 */
void DrawRaisedBoxLow(RECT *rect)
{
    setLineF2(next_packet.line);
    setXY2(next_packet.line, rect->x, rect->y, rect->x + rect->w - 1, rect->y);
    setRGB0(next_packet.line, 240, 240, 240);
    AddPrim(menu_draw_list, next_packet.line++);
    setLineF2(next_packet.line);
    setXY2(next_packet.line, rect->x, rect->y + rect->h - 1, rect->x + rect->w - 1, rect->y + rect->h - 1);
    setRGB0(next_packet.line, 64, 64, 64);
    AddPrim(menu_draw_list, next_packet.line++);
    setLineF2(next_packet.line);
    setXY2(next_packet.line, rect->x, rect->y, rect->x, rect->y + rect->h - 1);
    setRGB0(next_packet.line, 200, 200, 200);
    AddPrim(menu_draw_list, next_packet.line++);
    setLineF2(next_packet.line);
    setXY2(next_packet.line, rect->x + rect->w - 1, rect->y, rect->x + rect->w - 1, rect->y + rect->h - 1);
    setRGB0(next_packet.line, 112, 112, 112);
    AddPrim(menu_draw_list, next_packet.line++);
    setTile(next_packet.tile);
    setXY0(next_packet.tile, rect->x, rect->y);
    setWH(next_packet.tile, rect->w, rect->h);
    setRGB0(next_packet.tile, 160, 160, 160);
    AddPrim(menu_draw_list, next_packet.tile++);
}

/*
 * @routine main 80028484 DrawScrollBarLow
 * WHAT IT DOES: Draws the scroll bar beside a list.
 * HOW: The grip's place and height are the shown rows' share of the whole list. The trough comes last,
 *      so it lies under the grip.
 * Entry: the bar. Exit: ten packets and one that sets the page.
 */
void DrawScrollBarLow(ScrollBar *bar)
{
    s32 height;
    s32 first;
    s32 total;
    s32 shown;
    RECT rect;

    height = bar->h;
    first = bar->first;
    total = bar->total;
    shown = bar->shown;
    rect.x = bar->x;
    rect.y = bar->y + height * first / total;
    rect.w = bar->w - 1;
    rect.h = height * shown / total + 1;
    DrawRaisedBoxLow(&rect);
    rect.x = bar->x;
    rect.y = bar->y;
    rect.w = bar->w;
    rect.h = bar->h;
    DrawRectFrameLow(&rect);
    DrawModeAdd(0, 1, 31, NULL);
}

/*
 * @routine main 800285AC DrawShadedBarLow
 * WHAT IT DOES: Draws a see-through bar that is brightest in the middle, as gauges are filled.
 * HOW: Two shaded rectangles: the upper half from the colour to grey, the lower from the colour to black.
 * Entry: the place and the size, the colour. Exit: two packets.
 */
void DrawShadedBarLow(s16 x, s16 y, s16 w, s16 h, u8 red, u8 green, u8 blue)
{
    SetPolyG4(next_packet.g4);
    SetSemiTrans(next_packet.g4, 1);
    setXYWH(next_packet.g4, x, y, w, h / 2);
    setRGB0(next_packet.g4, red, green, blue);
    setRGB1(next_packet.g4, red, green, blue);
    setRGB2(next_packet.g4, 128, 128, 128);
    setRGB3(next_packet.g4, 128, 128, 128);
    AddPrim(menu_draw_list, next_packet.g4++);
    SetPolyG4(next_packet.g4);
    SetSemiTrans(next_packet.g4, 1);
    setXY4(next_packet.g4, x, y + h / 2, x + w, y + h / 2, x, y + h, x + w, y + h);
    setRGB0(next_packet.g4, red, green, blue);
    setRGB1(next_packet.g4, red, green, blue);
    setRGB2(next_packet.g4, 0, 0, 0);
    setRGB3(next_packet.g4, 0, 0, 0);
    AddPrim(menu_draw_list, next_packet.g4++);
}

/*
 * @routine main 80028930 DrawReelShadingLow
 * WHAT IT DOES: Darkens the upper and the lower third of the slot reels in battle.
 * HOW: Two see-through rectangles, white at the outer edge and black at the inner; the page set for them
 *      decides that they darken.
 * Entry: the place and the size. Exit: two packets.
 */
void DrawReelShadingLow(s16 x, s16 y, s16 w, s16 h)
{
    SetPolyG4(next_packet.g4);
    SetSemiTrans(next_packet.g4, 1);
    setXYWH(next_packet.g4, x, y, w, h / 3);
    setRGB0(next_packet.g4, 255, 255, 255);
    setRGB1(next_packet.g4, 255, 255, 255);
    setRGB2(next_packet.g4, 0, 0, 0);
    setRGB3(next_packet.g4, 0, 0, 0);
    AddPrim(menu_draw_list, next_packet.g4++);
    SetPolyG4(next_packet.g4);
    SetSemiTrans(next_packet.g4, 1);
    setXYWH(next_packet.g4, x, y + h - h / 3, w, h / 3);
    setRGB0(next_packet.g4, 0, 0, 0);
    setRGB1(next_packet.g4, 0, 0, 0);
    setRGB2(next_packet.g4, 255, 255, 255);
    setRGB3(next_packet.g4, 255, 255, 255);
    AddPrim(menu_draw_list, next_packet.g4++);
}

/*
 * @routine main 80028CA0 DrawMenuSpriteLow
 * WHAT IT DOES: Draws a part of the window picture.
 * HOW: One textured rectangle; the page must be set already.
 * Entry: the place on the screen, the place in the page, the size, the palette, whether it is
 *      see-through. Exit: one packet.
 */
void DrawMenuSpriteLow(s16 x, s16 y, s16 u, s16 v, s16 w, s16 h, s16 palette, s16 seeThrough)
{
    setSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    if (seeThrough) {
        SetSemiTrans(next_packet.sprt, 1);
    }
    setXY0(next_packet.sprt, x, y);
    setUV0(next_packet.sprt, u, v);
    setWH(next_packet.sprt, w, h);
    next_packet.sprt->clut = GetClut(PALETTE_X, palette + SMALL_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt);
    next_packet.sprt++;
}

/*
 * @routine main 80028E00 DrawNumberLow
 * WHAT IT DOES: Draws a number with blanks before it.
 * HOW: From the highest digit on; a digit is made as a packet but hung in only when it is not a zero in
 *      front. The last digit always shows. A number of three digits stops at 999.
 * Entry: the place, the number, how many digits it has room for, the palette. Exit: the packets.
 */
void DrawNumberLow(s16 x, s16 y, u32 number, u8 digits, u8 palette)
{
    u32 power;
    s16 blank;
    s16 i;
    u32 rest;
    u32 digit;

    power = 1;
    blank = 1;
    for (i = 1; i < digits; i++) {
        power *= 10;
    }
    rest = number;
    if (digits == 3 && rest >= 1000) {
        rest = 999;
    }
    for (i = 1; i < digits; i++) {
        setSprt(next_packet.sprt);
        SetShadeTex(next_packet.sprt, 1);
        digit = rest / power;
        setXY0(next_packet.sprt, x + (i - 1) * DIGIT_WIDTH, y);
        setUV0(next_packet.sprt, digit * 8 + DIGIT_U, 0);
        setWH(next_packet.sprt, DIGIT_WIDTH, DIGIT_HEIGHT);
        next_packet.sprt->clut = GetClut(PALETTE_X, palette + SMALL_PALETTE_Y);
        if (!blank || digit) {
            blank = 0;
            AddPrim(menu_draw_list, next_packet.sprt);
            next_packet.sprt++;
        }
        rest %= power;
        power /= 10;
    }
    setSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    setXY0(next_packet.sprt, x + (digits - 1) * DIGIT_WIDTH, y);
    setUV0(next_packet.sprt, rest * 8 + DIGIT_U, 0);
    setWH(next_packet.sprt, DIGIT_WIDTH, DIGIT_HEIGHT);
    next_packet.sprt->clut = GetClut(PALETTE_X, palette + SMALL_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt);
    next_packet.sprt++;
}

/*
 * @routine main 80029114 DrawNumberZerosLow
 * WHAT IT DOES: Draws a number with zeros before it.
 * HOW: From the highest digit on, every digit one packet.
 * Entry: the place, the number, how many digits are drawn, the palette. Exit: the packets.
 */
void DrawNumberZerosLow(s16 x, s16 y, u32 number, u8 digits, u8 palette)
{
    u32 power;
    s16 i;
    u32 rest;
    u32 digit;
    u32 lower;

    power = 1;
    for (i = 1; i < digits; i++) {
        power *= 10;
    }
    rest = number;
    for (i = 1; i < digits; i++) {
        setSprt(next_packet.sprt);
        SetShadeTex(next_packet.sprt, 1);
        digit = rest / power;
        lower = rest % power;
        setXY0(next_packet.sprt, x + (i - 1) * DIGIT_WIDTH, y);
        setUV0(next_packet.sprt, digit * 8 + DIGIT_U, 0);
        setWH(next_packet.sprt, DIGIT_WIDTH, DIGIT_HEIGHT);
        next_packet.sprt->clut = GetClut(PALETTE_X, palette + SMALL_PALETTE_Y);
        AddPrim(menu_draw_list, next_packet.sprt);
        next_packet.sprt++;
        power /= 10;
        rest = lower;
    }
    setSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    setXY0(next_packet.sprt, x + (digits - 1) * DIGIT_WIDTH, y);
    setUV0(next_packet.sprt, rest * 8 + DIGIT_U, 0);
    setWH(next_packet.sprt, DIGIT_WIDTH, DIGIT_HEIGHT);
    next_packet.sprt->clut = GetClut(PALETTE_X, palette + SMALL_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt);
    next_packet.sprt++;
}
