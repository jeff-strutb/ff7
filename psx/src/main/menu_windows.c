/* @build old late G8 */
/* What the menus and the message windows are drawn with: portraits, lines, letters, frames, the hand and
 * the numbers. Every picture is a packet, made where next_packet points and hung into the list of the
 * frame, menu_draw_list. */
#include "ff7.h"

#define FONT_X 960                      /* where the page with frames, digits and buttons lies in video memory */
#define LETTER_X 896                    /* where the page with the letters of a text lies */
#define PAGE_Y 256
#define PALETTE_X 256
#define FRAME_PALETTE_Y 480
#define HAND_PALETTE_Y 481
#define ICON_PALETTE_Y 490
#define DIGIT_PALETTE_Y 492
#define TEXT_PALETTE_Y 496
#define LETTERS_IN_ROW 21
#define LETTER_SIZE 12
#define LINE_HEIGHT 16
#define WIDEST_LETTER 13
#define FRAME 4                         /* the frame's thickness */
#define MOST_SECONDS 5999

/* The most codes that a text is read for, and whether the field's windows count as drawn. */
#ifdef JAPAN
#define MOST_CODES 256
#define WINDOWS_DRAWN 0
#define SECOND_LETTER_PAGE (-64)        /* the rarer characters lie on a page of their own, before the other */
#else
#define MOST_CODES 1024
#define WINDOWS_DRAWN 1
#endif

/* The codes in a text that are no letters. */
#define TEXT_ICONS 246
#define TEXT_NEW_LINE 231
#define TEXT_NEXT_PAGE 232
#define TEXT_NEXT_PAGE_TOO 233
#define TEXT_END 255
#define ORDERS 210                      /* behind a 254: this and the seven after it are colours */
#define ORDER_BLINK 218
#define ORDER_RAINBOW 219
#define ORDER_EQUAL_WIDTH 233

#define STYLE_NO_FRAME 1
#define STYLE_SEE_THROUGH 2
#define STYLE_SEE_THROUGH_TEXT 4

/* One message window with its text. */
typedef struct {
    /* 0x00 */ u8 *text;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 width;
    /* 0x0A */ s16 height;
    /* 0x0C */ s16 shownWidth;          /* while the window opens or closes */
    /* 0x0E */ s16 shownHeight;
    /* 0x10 */ s16 textScroll;
    /* 0x12 */ s16 shownLength;         /* letters shown so far */
    /* 0x14 */ s16 textLength;
    /* 0x16 */ s16 lineCount;
    /* 0x18 */ u8 full;                 /* the text has reached the lower edge */
    /* 0x19 */ u8 style;
    /* 0x1A */ u8 cursorShown;
    /* 0x1B */ u8 extraKind;            /* 1 adds a clock, 2 a number */
    /* 0x1C */ u8 numberOption;
    /* 0x1D */ u8 numberDigits;
    /* 0x1E */ u8 unk1E[2];
    /* 0x20 */ s32 number;
    /* 0x24 */ s16 cursorX;
    /* 0x26 */ s16 cursorY;
    /* 0x28 */ s16 extraX;
    /* 0x2A */ s16 extraY;
    /* 0x2C */ s16 state;
    /* 0x2E */ s16 lockFlags;
} MessageWindow;                                    /* 0x30 bytes */

/* The place for the next packet, whatever its kind. */
typedef union {
    SPRT *sprt;
    POLY_FT4 *ft4;
    POLY_G4 *g4;
    TILE *tile;
    TILE_1 *tile1;
    LINE_F2 *line;
    DR_ENV *env;
} PacketPointer;

extern u8 window_colours[];
extern s32 clock_digits[];
extern s32 powers_of_ten[];
extern s16 window_text_colour;
extern s16 window_text_blinks;
extern s16 window_text_rainbow;
extern s16 window_frame_count;
extern s16 window_letters_left;
extern s32 window_text_see_through;
extern s32 window_text_equal_width;
extern s32 window_ground_see_through;
extern s32 window_text_lines;
extern s32 window_letters_read;
extern u8 kept_window_colours[];
extern u8 *letter_widths;
extern u8 window_packet_buffers[][WINDOW_PACKET_BYTES];
extern u8 savedGame[];
#define COUNTDOWN (*(volatile s32 *)&savedGame[0xB84])

/* These belong to this file, so they are not reached through $gp. */
u8 menu_draw_flag;                          /* set when windows are drawn */
PacketPointer next_packet;
u32 *menu_draw_list;

void AddPrim(void *list, void *packet);
void SetPolyFT4(POLY_FT4 *packet);
void SetTile1(TILE_1 *packet);
void SetLineF2(LINE_F2 *packet);
void SetSemiTrans(void *packet, s32 on);
void SetShadeTex(void *packet, s32 on);
u16 GetClut(s32 x, s32 y);
u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
void SetDrawEnv(DR_ENV *packet, DRAWENV *env);
void PacketPlaceSet(u8 *packets);
void DrawListSet(u32 *list);
void DrawModeAdd(s32 toScreen, s32 dither, u16 page, RECT *part);

#define setXY0(p, x, y) (p)->x0 = (x), (p)->y0 = (y)
#define setUV0(p, u, v) (p)->u0 = (u), (p)->v0 = (v)
#define setWH(p, width, height) (p)->w = (width), (p)->h = (height)
#define setRGB0(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)
#define setXYWH(p, x, y, w, h) (p)->x0 = (x), (p)->y0 = (y), (p)->x1 = (x) + (w), (p)->y1 = (y), \
    (p)->x2 = (x), (p)->y2 = (y) + (h), (p)->x3 = (x) + (w), (p)->y3 = (y) + (h)
#define setUVWH(p, u, v, w, h) (p)->u0 = (u), (p)->v0 = (v), (p)->u1 = (u) + (w), (p)->v1 = (v), \
    (p)->u2 = (u), (p)->v2 = (v) + (h), (p)->u3 = (u) + (w), (p)->v3 = (v) + (h)

/* Says which page the packets hung in before take their pictures from, and which part of it repeats. */
#define USE_PAGE(part, left, top, width, height, depth, blend, pageX) \
    (part).x = (left); \
    (part).y = (top); \
    (part).w = (width); \
    (part).h = (height); \
    DrawModeAdd(0, 1, GetTPage(depth, blend, pageX, PAGE_Y), &(part))

void DrawUnusedMenuPicture(void);
void DrawPartyPortraitLow(s16 x, s16 y, s16 w, s16 h, s16 u, s16 v, s16 uw, s16 vh, s16 member, s16 seeThrough);
void DrawCharacterPortraitLow(s16 x, s16 y, s16 w, s16 h, s16 u, s16 v, s16 uw, s16 vh, s16 character, s16 seeThrough);
void DrawYellowDot(s16 x, s16 y);
void DrawLevelLine(s16 left, s16 right, s16 y, s32 colour);
void DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, s16 bright);
s16 DrawFieldWindowTextLow();                    /* its caller does not cut the numbers to 16 bits */
void SetMenuRect(RECT *rect, s32 x, s32 y, s32 w, s32 h);
void MoveMenuRect(RECT *rect, s32 dx, s32 dy);
void CopyMenuRect(RECT *to, RECT *from);
void SaveWindowColours(void);
void RestoreWindowColours(void);
void UseWindowColours(u8 *colours);
void DrawColourRect(RECT *rect, u8 red, u8 green, u8 blue);
void DrawMenuWindowLow(RECT *window);
void DrawWindowHand(s32 x, s32 y);
void DrawWindowClock(s32 x, s32 y, s32 seconds);
void DrawWindowNumber(s32 x, s32 y, s32 number, s32 digits, s32 option);

/*
 * @routine main 8001CDA4 DrawUnusedMenuPicture
 * WHAT IT DOES: Draws a picture of 64 by 64 at a fixed place. Nothing is known to call it.
 * HOW: One textured rectangle from the page at 832, 0.
 * Entry: nothing. Exit: one packet.
 */
void DrawUnusedMenuPicture(void)
{
    SetPolyFT4(next_packet.ft4);
    SetShadeTex(next_packet.ft4, 1);
    setXYWH(next_packet.ft4, 0, 5, 64, 64);
    setUVWH(next_packet.ft4, 0, 0, 128, 128);
    next_packet.ft4->clut = GetClut(0, 510);
    next_packet.ft4->tpage = GetTPage(1, 0, 832, 0);
    AddPrim(menu_draw_list, next_packet.ft4);
    next_packet.ft4++;
}

/*
 * @routine main 8001CF3C DrawPartyPortraitLow
 * WHAT IT DOES: Draws the portrait of a member of the party.
 * HOW: The three portraits share a page; each has a palette of its own.
 * Entry: the place and size on the screen, the place and size in the page, the member, whether it is
 *      see-through. Exit: one packet.
 */
void DrawPartyPortraitLow(s16 x, s16 y, s16 w, s16 h, s16 u, s16 v, s16 uw, s16 vh, s16 member, s16 seeThrough)
{
    SetPolyFT4(next_packet.ft4);
    SetShadeTex(next_packet.ft4, 1);
    if (seeThrough) {
        SetSemiTrans(next_packet.ft4, 1);
    }
    setXYWH(next_packet.ft4, x, y, w, h);
    setUVWH(next_packet.ft4, u, v, uw, vh);
    next_packet.ft4->clut = GetClut(256, member + 480);
    next_packet.ft4->tpage = GetTPage(1, 0, 960, 256);
    AddPrim(menu_draw_list, next_packet.ft4);
    next_packet.ft4++;
}

/*
 * @routine main 8001D180 DrawCharacterPortraitLow
 * WHAT IT DOES: Draws the portrait of any character.
 * HOW: As for a member of the party, from the page with all portraits.
 * Entry: the place and size on the screen, the place and size in the page, the character, whether it is
 *      see-through. Exit: one packet.
 */
void DrawCharacterPortraitLow(s16 x, s16 y, s16 w, s16 h, s16 u, s16 v, s16 uw, s16 vh, s16 character, s16 seeThrough)
{
    SetPolyFT4(next_packet.ft4);
    SetShadeTex(next_packet.ft4, 1);
    if (seeThrough) {
        SetSemiTrans(next_packet.ft4, 1);
    }
    setXYWH(next_packet.ft4, x, y, w, h);
    setUVWH(next_packet.ft4, u, v, uw, vh);
    next_packet.ft4->clut = GetClut(384, character);
    next_packet.ft4->tpage = GetTPage(1, 0, 832, 256);
    AddPrim(menu_draw_list, next_packet.ft4);
    next_packet.ft4++;
}

/*
 * @routine main 8001D3C0 DrawYellowDot
 * WHAT IT DOES: Draws a yellow dot. Nothing is known to call it.
 * HOW: One tile of a single pixel.
 * Entry: the place. Exit: one packet.
 */
void DrawYellowDot(s16 x, s16 y)
{
    SetTile1(next_packet.tile1);
    setXY0(next_packet.tile1, x, y);
    setRGB0(next_packet.tile1, 255, 255, 0);
    AddPrim(menu_draw_list, next_packet.tile1);
    next_packet.tile1++;
}

/*
 * @routine main 8001D47C DrawLevelLine
 * WHAT IT DOES: Draws a level line.
 * HOW: The colour is one number, red in the upper byte.
 * Entry: the two ends, the height, the colour. Exit: one packet.
 */
void DrawLevelLine(s16 left, s16 right, s16 y, s32 colour)
{
    SetLineF2(next_packet.line);
    setRGB0(next_packet.line, colour >> 16, colour >> 8, colour);
    next_packet.line->x0 = left;
    next_packet.line->y0 = y;
    next_packet.line->x1 = right;
    next_packet.line->y1 = y;
    AddPrim(menu_draw_list, next_packet.line);
    next_packet.line++;
}

/*
 * @routine main 8001D56C DrawLine
 * WHAT IT DOES: Draws a line, yellow or grey. Nothing is known to call it.
 * HOW: One line packet.
 * Entry: the two ends, whether it is yellow. Exit: one packet.
 */
void DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, s16 bright)
{
    if (bright) {
        SetLineF2(next_packet.line);
        setRGB0(next_packet.line, 255, 255, 0);
    } else {
        SetLineF2(next_packet.line);
        setRGB0(next_packet.line, 128, 128, 128);
    }
    next_packet.line->x0 = x0;
    next_packet.line->y0 = y0;
    next_packet.line->x1 = x1;
    next_packet.line->y1 = y1;
    AddPrim(menu_draw_list, next_packet.line);
    next_packet.line++;
}

/*
 * @routine main 8001D6A8 DrawFieldWindowTextLow
 * WHAT IT DOES: Draws the text of a window, letter by letter.
 * HOW: 231 is a new line; 232, 233 and 255 end the text; 246 to 249 are pictures of the pad's buttons;
 *      250 to 254 take the next letter from another part of the font. Behind a 254 the codes from 210
 *      on are orders: a colour, or a switch for blinking, running colours or letters of equal width. A
 *      letter that does not fit starts a new line. The width table has the space before a letter in the
 *      upper three bits. In the Japanese release the characters behind 253 and 254 lie on a second page,
 *      so the page is named again after each letter.
 * Entry: the place, the right edge, the text; window_letters_left letters are shown. Exit: the height of the last
 *      line; window_letters_read counts the codes, window_text_lines the lines.
 */
s16 DrawFieldWindowTextLow(x, y, right, text)
    s16 x;
    s16 y;
    s16 right;
    u8 *text;
{
    RECT part;
    s16 i;
    s16 count;
    s16 letter;
    s16 first;
    s16 paletteX;
    s16 paletteY;
    s16 u;
    s16 v;
#ifdef JAPAN
    s16 page;
#endif
    u8 code;

    count = 0;
    for (i = 0; i < MOST_CODES; i++, count++) {
        code = *text;
        if (!window_letters_left || code == TEXT_END || code == TEXT_NEXT_PAGE || code == TEXT_NEXT_PAGE_TOO) {
            break;
        }
        if (code == TEXT_NEW_LINE) {
            x = 8;
            y += LINE_HEIGHT;
            text++;
            window_text_lines++;
            window_letters_read++;
            continue;
        }
        paletteX = 0;
#ifdef JAPAN
        page = 0;
#endif
        switch (code) {
        case 250:
            window_letters_read++;
            text++;
            v = 132;
            first = 231;
            break;
        case 251:
            window_letters_read++;
            text++;
            v = 0;
            paletteX = 16;
            first = 441;
            break;
        case 252:
            window_letters_read++;
            text++;
            v = 132;
            paletteX = 16;
            first = 672;
            break;
        case 253:
            window_letters_read++;
            text++;
            v = 132;
            first = 882;
#ifdef JAPAN
            page = SECOND_LETTER_PAGE;
#endif
            break;
        case 254:
            text++;
            window_letters_read++;
            if (*text < ORDERS) {
                v = 132;
                paletteX = 16;
                first = 1092;
#ifdef JAPAN
                page = SECOND_LETTER_PAGE;
#endif
            } else {
                window_letters_read++;
                if (*text < ORDER_BLINK) {
                    window_text_colour = *text - ORDERS;
                    text++;
                    continue;
                }
                if (*text == ORDER_BLINK) {
                    window_text_blinks ^= 1;
                    text++;
                    continue;
                }
                if (*text == ORDER_RAINBOW) {
                    window_text_rainbow ^= 1;
                    text++;
                    continue;
                }
                if (*text == ORDER_EQUAL_WIDTH) {
                    window_text_equal_width ^= 1;
                    text++;
                    continue;
                }
            }
            break;
        default:
            if (*text >= TEXT_ICONS && *text <= TEXT_ICONS + 3) {
#ifndef JAPAN
                USE_PAGE(part, 0, 0, 256, 256, 0, 1, LETTER_X);
#endif
                setSprt(next_packet.sprt);
                SetShadeTex(next_packet.sprt, 1);
                if (window_text_see_through) {
                    SetSemiTrans(next_packet.sprt, 1);
                }
                setXY0(next_packet.sprt, x, y - 2);
                switch (*text - TEXT_ICONS) {
                case 0:
                    setUV0(next_packet.sprt, 96, 64);
                    break;
                case 1:
                    setUV0(next_packet.sprt, 144, 64);
                    break;
                case 2:
                    setUV0(next_packet.sprt, 128, 64);
                    break;
                case 3:
                    setUV0(next_packet.sprt, 112, 64);
                    break;
                }
                setWH(next_packet.sprt, 16, 16);
                next_packet.sprt->clut = GetClut(PALETTE_X, ICON_PALETTE_Y);
                AddPrim(menu_draw_list, next_packet.sprt++);
                text++;
                window_letters_left--;
                USE_PAGE(part, 0, 0, 256, 256, 0, 1, FONT_X);
                window_letters_read++;
                x += 16;
                continue;
            }
            first = 0;
            v = 0;
            break;
        }
        if (!window_text_blinks && !window_text_rainbow) {
            paletteY = window_text_colour + TEXT_PALETTE_Y;
        } else if (window_text_rainbow) {
            paletteY = (((window_frame_count >> 2) - count) & 7) | TEXT_PALETTE_Y;
        } else if ((window_frame_count >> 2) & 1) {
            paletteY = window_text_colour + TEXT_PALETTE_Y;
        } else {
            if (!window_text_colour) {
                x += paletteX;
                continue;
            }
            paletteY = TEXT_PALETTE_Y;
        }
        letter = *text;
        u = letter % LETTERS_IN_ROW * LETTER_SIZE;
        v += letter / LETTERS_IN_ROW * LETTER_SIZE;
        if (x + ((letter_widths[letter + first] >> 5) + (letter_widths[letter + first] & 0x1F)) > right) {
            x = 8;
            y += LINE_HEIGHT;
            window_text_lines++;
        }
        if (!window_text_equal_width) {
            x += letter_widths[letter + first] >> 5;
        }
        setSprt(next_packet.sprt);
        SetShadeTex(next_packet.sprt, 1);
        if (window_text_see_through) {
            SetSemiTrans(next_packet.sprt, 1);
        }
        setXY0(next_packet.sprt, x, y);
        setUV0(next_packet.sprt, u, v);
        setWH(next_packet.sprt, LETTER_SIZE, LETTER_SIZE);
        next_packet.sprt->clut = GetClut(paletteX + PALETTE_X, paletteY);
        AddPrim(menu_draw_list, next_packet.sprt++);
        if (!window_text_equal_width) {
            x += letter_widths[letter + first] & 0x1F;
        } else {
            x += WIDEST_LETTER;
        }
#ifdef JAPAN
        window_letters_left--;
        USE_PAGE(part, 0, 0, 256, 256, 0, 1, LETTER_X + page);
        text++;
#else
        text++;
        window_letters_left--;
#endif
        window_letters_read++;
    }
#ifndef JAPAN
    USE_PAGE(part, 0, 0, 256, 256, 0, 1, LETTER_X);
#endif
    return y;
}

/*
 * @routine main 8001DE0C SetMenuRect
 * WHAT IT DOES: Fills a rectangle.
 * HOW: Four stores.
 * Entry: the rectangle, its place and size. Exit: the rectangle.
 */
void SetMenuRect(RECT *rect, s32 x, s32 y, s32 w, s32 h)
{
    rect->x = x;
    rect->y = y;
    rect->w = w;
    rect->h = h;
}

/*
 * @routine main 8001DE24 MoveMenuRect
 * WHAT IT DOES: Moves a rectangle.
 * HOW: Two sums.
 * Entry: the rectangle, the distance. Exit: the rectangle.
 */
void MoveMenuRect(RECT *rect, s32 dx, s32 dy)
{
    rect->x += dx;
    rect->y += dy;
}

/*
 * @routine main 8001DE40 CopyMenuRect
 * WHAT IT DOES: Copies a rectangle.
 * HOW: Field by field.
 * Entry: where to, where from. Exit: the copy.
 */
void CopyMenuRect(RECT *to, RECT *from)
{
    to->x = from->x;
    to->y = from->y;
    to->w = from->w;
    to->h = from->h;
}

/*
 * @routine main 8001DE70 SaveWindowColours
 * WHAT IT DOES: Keeps the colours of the windows aside.
 * HOW: Three bytes for each of the four corners.
 * Entry: nothing. Exit: the copy.
 */
void SaveWindowColours(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        kept_window_colours[i] = window_colours[i];
    }
}

/*
 * @routine main 8001DEB0 RestoreWindowColours
 * WHAT IT DOES: Gives the windows back the colours that were kept aside.
 * HOW: The same copy the other way.
 * Entry: nothing. Exit: the colours.
 */
void RestoreWindowColours(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        window_colours[i] = kept_window_colours[i];
    }
}

/*
 * @routine main 8001DEF0 UseWindowColours
 * WHAT IT DOES: Gives the windows other colours.
 * HOW: Copies the twelve bytes.
 * Entry: the colours. Exit: the windows' colours.
 */
void UseWindowColours(u8 *colours)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        window_colours[i] = *colours++;
    }
}

/*
 * @routine main 8001DF24 DrawColourRect
 * WHAT IT DOES: Draws a rectangle of one colour.
 * HOW: One tile.
 * Entry: the rectangle, the colour. Exit: one packet.
 */
void DrawColourRect(RECT *rect, u8 red, u8 green, u8 blue)
{
    setTile(next_packet.tile);
    SetShadeTex(next_packet.tile, 1);
    next_packet.tile->x0 = rect->x;
    next_packet.tile->y0 = rect->y;
    next_packet.tile->w = rect->w;
    next_packet.tile->h = rect->h;
    setRGB0(next_packet.tile, red, green, blue);
    AddPrim(menu_draw_list, next_packet.tile++);
}

/*
 * @routine main 8001E040 DrawMenuWindowLow
 * WHAT IT DOES: Draws a window: the frame and the shaded ground.
 * HOW: The four edges are strips that repeat a small part of the page, left out when the window is too
 *      small for them. Then come the corners, and last the ground with a colour at each corner, so it
 *      lies under them. It is see-through while window_ground_see_through is set.
 * Entry: the window. Exit: the packets.
 */
void DrawMenuWindowLow(RECT *window)
{
    RECT part;
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    if (window->w > 8) {
        setSprt(next_packet.sprt);
        SetShadeTex(next_packet.sprt, 1);
        setXY0(next_packet.sprt, window->x + FRAME, window->y);
        setWH(next_packet.sprt, window->w - FRAME * 2, FRAME);
        setUV0(next_packet.sprt, 0, 0);
        next_packet.sprt->clut = GetClut(PALETTE_X, FRAME_PALETTE_Y);
        AddPrim(menu_draw_list, next_packet.sprt++);
        USE_PAGE(part, 0, 224, 16, 16, 0, 1, FONT_X);
        setSprt(next_packet.sprt);
        SetShadeTex(next_packet.sprt, 1);
        setXY0(next_packet.sprt, window->x + FRAME, window->y + window->h - FRAME);
        setWH(next_packet.sprt, window->w - FRAME * 2, FRAME);
        setUV0(next_packet.sprt, 0, 12);
        next_packet.sprt->clut = GetClut(PALETTE_X, FRAME_PALETTE_Y);
        AddPrim(menu_draw_list, next_packet.sprt++);
        USE_PAGE(part, 16, 232, 16, 16, 0, 1, FONT_X);
    }
    if (window->h > 8) {
        setSprt(next_packet.sprt);
        SetShadeTex(next_packet.sprt, 1);
        setXY0(next_packet.sprt, window->x + window->w - FRAME, window->y + FRAME);
        setWH(next_packet.sprt, FRAME, window->h - FRAME * 2);
        setUV0(next_packet.sprt, 12, 0);
        next_packet.sprt->clut = GetClut(PALETTE_X, FRAME_PALETTE_Y);
        AddPrim(menu_draw_list, next_packet.sprt++);
        USE_PAGE(part, 16, 240, 16, 16, 0, 1, FONT_X);
        setSprt(next_packet.sprt);
        SetShadeTex(next_packet.sprt, 1);
        setXY0(next_packet.sprt, window->x, window->y + FRAME);
        setWH(next_packet.sprt, FRAME, window->h - FRAME * 2);
        setUV0(next_packet.sprt, 0, 0);
        next_packet.sprt->clut = GetClut(PALETTE_X, FRAME_PALETTE_Y);
        AddPrim(menu_draw_list, next_packet.sprt++);
        USE_PAGE(part, 0, 240, 16, 16, 0, 1, FONT_X);
    }
    setSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    setXY0(next_packet.sprt, window->x, window->y);
    setUV0(next_packet.sprt, 0, 232);
    setWH(next_packet.sprt, FRAME, FRAME);
    next_packet.sprt->clut = GetClut(PALETTE_X, FRAME_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt);
    next_packet.sprt++;
    setSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    setXY0(next_packet.sprt, window->x + window->w - FRAME, window->y);
    setUV0(next_packet.sprt, 12, 232);
    setWH(next_packet.sprt, FRAME, FRAME);
    next_packet.sprt->clut = GetClut(PALETTE_X, FRAME_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt);
    next_packet.sprt++;
    setSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    setXY0(next_packet.sprt, window->x, window->y + window->h - FRAME);
    setUV0(next_packet.sprt, 16, 228);
    setWH(next_packet.sprt, FRAME, FRAME);
    next_packet.sprt->clut = GetClut(PALETTE_X, FRAME_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt);
    next_packet.sprt++;
    setSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    setXY0(next_packet.sprt, window->x + window->w - FRAME, window->y + window->h - FRAME);
    setUV0(next_packet.sprt, 28, 228);
    setWH(next_packet.sprt, FRAME, FRAME);
    next_packet.sprt->clut = GetClut(PALETTE_X, FRAME_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt);
    next_packet.sprt++;
    USE_PAGE(part, 0, 0, 256, 256, 0, 1, FONT_X);
    if (window->w > 6 && window->h > 6) {
        x = window->x + 3;
        y = window->y + 3;
        w = window->w - 6;
        h = window->h - 6;
        setPolyG4(next_packet.g4);
        if (window_ground_see_through) {
            SetSemiTrans(next_packet.g4, 1);
        }
        setXYWH(next_packet.g4, x, y, w, h);
        next_packet.g4->r0 = window_colours[0];
        next_packet.g4->g0 = window_colours[1];
        next_packet.g4->b0 = window_colours[2];
        next_packet.g4->r1 = window_colours[3];
        next_packet.g4->g1 = window_colours[4];
        next_packet.g4->b1 = window_colours[5];
        next_packet.g4->r2 = window_colours[6];
        next_packet.g4->g2 = window_colours[7];
        next_packet.g4->b2 = window_colours[8];
        next_packet.g4->r3 = window_colours[9];
        next_packet.g4->g3 = window_colours[10];
        next_packet.g4->b3 = window_colours[11];
        AddPrim(menu_draw_list, next_packet.g4++);
        USE_PAGE(part, 96, 224, 32, 32, 0, 0, FONT_X);
    }
}

/*
 * @routine main 8001EB2C DrawWindowHand
 * WHAT IT DOES: Draws the hand that points at a choice.
 * HOW: One see-through sprite whose palette takes away light.
 * Entry: the place. Exit: the packets.
 */
void DrawWindowHand(s32 x, s32 y)
{
    RECT part;

    setSprt(next_packet.sprt);
    SetSemiTrans(next_packet.sprt, 1);
    SetShadeTex(next_packet.sprt, 1);
    setXY0(next_packet.sprt, x, y);
    setUV0(next_packet.sprt, 224, 8);
    setWH(next_packet.sprt, 24, 16);
    next_packet.sprt->clut = GetClut(PALETTE_X, HAND_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt++);
    USE_PAGE(part, 0, 0, 255, 255, 0, 2, FONT_X);
}

/*
 * @routine main 8001EC70 DrawWindowClock
 * WHAT IT DOES: Draws a clock with minutes and seconds.
 * HOW: The dots change with every second. The time stops at 99:59. The four digits come from a table of
 *      600, 60, 10 and 1 seconds.
 * Entry: the place, the seconds. Exit: the packets.
 */
void DrawWindowClock(s32 x, s32 y, s32 seconds)
{
    RECT part;
    s32 i;
    s32 digit;

    setSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    setXY0(next_packet.sprt, x + 32, y);
    setUV0(next_packet.sprt, seconds & 1 ? 168 : 160, 80);
    setWH(next_packet.sprt, 8, 21);
    next_packet.sprt->clut = GetClut(PALETTE_X, DIGIT_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt++);
    if (seconds > MOST_SECONDS) {
        seconds = MOST_SECONDS;
    }
    for (i = 0; i < 4; i++) {
        digit = seconds / clock_digits[i];
        setSprt(next_packet.sprt);
        SetShadeTex(next_packet.sprt, 1);
        setXY0(next_packet.sprt, x, y);
        setUV0(next_packet.sprt, digit % 5 * 16 + 176, digit < 5 ? 80 : 104);
        setWH(next_packet.sprt, 16, 21);
        next_packet.sprt->clut = GetClut(PALETTE_X, DIGIT_PALETTE_Y);
        AddPrim(menu_draw_list, next_packet.sprt++);
        if (i == 1) {
            x += 8;
        }
        x += 16;
        seconds %= clock_digits[i];
    }
    USE_PAGE(part, 0, 0, 255, 255, 0, 1, FONT_X);
}

/*
 * @routine main 8001EF84 DrawWindowNumber
 * WHAT IT DOES: Draws a number with the large digits.
 * HOW: Works out eight digits and shows the last ones, zeros too.
 * Entry: the place, the number, how many digits, a value nothing uses. Exit: the packets.
 */
void DrawWindowNumber(s32 x, s32 y, s32 number, s32 digits, s32 option)
{
    RECT part;
    s32 i;
    s32 digit;

    for (i = 0; i < 8; i++) {
        digit = number / powers_of_ten[i];
        setSprt(next_packet.sprt);
        SetShadeTex(next_packet.sprt, 1);
        setXY0(next_packet.sprt, x, y);
        setUV0(next_packet.sprt, digit % 5 * 16 + 176, digit < 5 ? 80 : 104);
        setWH(next_packet.sprt, 16, 21);
        next_packet.sprt->clut = GetClut(PALETTE_X, DIGIT_PALETTE_Y);
        if (digits >= 8 - i) {
            AddPrim(menu_draw_list, next_packet.sprt++);
            x += 16;
        }
        number %= powers_of_ten[i];
    }
    USE_PAGE(part, 0, 0, 255, 255, 0, 1, FONT_X);
}

/*
 * @routine main 8001F1BC DrawFieldWindows
 * WHAT IT DOES: Draws the message windows of the field and the world map with text, clock and hand.
 * HOW: For each window that is open, its contents are drawn, then the order to clip to the window as far
 *      as it is open, then the frame, then the order that places the drawing. The list is walked from
 *      its end, so they take effect the other way round. It is declared with a result but gives none.
 * Entry: the windows, how many, the list, which of the two pictures is made. Exit: the packets; the
 *      length and lines of each text, and whether it filled its window.
 */
s32 DrawFieldWindows(MessageWindow *windows, s16 count, u32 *list, s16 picture)
{
    DRAWENV env;
    RECT rect;
    s16 i;
    s16 bottom;
    s32 x;
    s32 y;
    s32 middleX;
    s32 middleY;
    s32 half;
    s32 top;

    menu_draw_flag = WINDOWS_DRAWN;
    window_frame_count++;
    DrawListSet(list);
    PacketPlaceSet(window_packet_buffers[picture]);
    for (i = 0; i < count; i++) {
        if (!windows[i].state) {
            continue;
        }
        window_text_equal_width = 0;
        window_text_lines = 0;
        window_letters_read = 0;
        if (windows[i].cursorShown) {
            DrawWindowHand(windows[i].cursorX, windows[i].cursorY);
        }
        switch (windows[i].extraKind) {
        case 1:
            DrawWindowClock(windows[i].extraX, windows[i].extraY, COUNTDOWN);
            break;
        case 2:
            DrawWindowNumber(windows[i].extraX, windows[i].extraY, windows[i].number, windows[i].numberDigits, windows[i].numberOption);
            break;
        }
        window_text_see_through = windows[i].style & STYLE_SEE_THROUGH_TEXT ? 1 : 0;
        window_text_colour = 7;
        window_text_blinks = window_text_rainbow = 0;
        window_letters_left = windows[i].shownLength;
        bottom = DrawFieldWindowTextLow(8, windows[i].textScroll + 6, windows[i].width - 3, windows[i].text);
        if (bottom + 16 > windows[i].height - 3) {
            windows[i].full = 1;
        } else {
            windows[i].full = 0;
        }
        x = windows[i].x;
        y = windows[i].y;
        if (picture) {
            y += 8;
        } else {
            y += 240;
        }
        SetDefDrawEnv(&env, x, y, windows[i].width, windows[i].height);
        env.isbg = 0;
        env.dfe = 1;
        middleX = (windows[i].width >> 1) + 3;
        env.clip.x = windows[i].x + middleX - (windows[i].shownWidth >> 1);
        middleY = windows[i].height >> 1;
        half = windows[i].shownHeight >> 1;
        top = windows[i].y;
        if (picture) {
            env.clip.y = top + (middleY + 11) - half;
        } else {
            env.clip.y = top + (middleY + 243) - half;
        }
        env.clip.w = windows[i].shownWidth - 6;
        env.clip.h = windows[i].shownHeight - 6;
        env.tpage = 95;
        SetDrawEnv(next_packet.env, &env);
        AddPrim(list, next_packet.env);
        next_packet.env++;
        if (windows[i].style & STYLE_SEE_THROUGH) {
            window_ground_see_through = 1;
        } else {
            window_ground_see_through = 0;
        }
        if (!(windows[i].style & STYLE_NO_FRAME)) {
            if (windows[i].width != windows[i].shownWidth || windows[i].height != windows[i].shownHeight) {
                SetMenuRect(&rect, (windows[i].width >> 1) - (windows[i].shownWidth >> 1), (windows[i].height >> 1) - (windows[i].shownHeight >> 1), windows[i].shownWidth, windows[i].shownHeight);
                DrawMenuWindowLow(&rect);
            } else {
                SetMenuRect(&rect, 0, 0, windows[i].width, windows[i].height);
                DrawMenuWindowLow(&rect);
            }
        }
        x = windows[i].x;
        y = windows[i].y;
        if (picture) {
            y += 8;
        } else {
            y += 240;
        }
        SetDefDrawEnv(&env, x, y, windows[i].width, windows[i].height);
        env.isbg = 0;
        env.dfe = 1;
        env.tpage = 95;
        SetDrawEnv(next_packet.env, &env);
        AddPrim(list, next_packet.env);
        next_packet.env++;
        windows[i].textLength = window_letters_read;
        windows[i].lineCount = window_text_lines;
        window_ground_see_through = 0;
    }
}
