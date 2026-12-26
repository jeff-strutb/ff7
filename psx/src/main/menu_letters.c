/* @build old late G8 */
/* Letters, texts and small signs of the menus, and the places where the packets and the drawing list of the
 * frame are kept. */
#include "menu_records.h"

#define LETTERS_IN_ROW 21
#define LETTER_SIZE 12
#define FONT_X 896                      /* the page with the letters */
#define SECOND_FONT_X 832               /* the page with the rarer ones */
#define PALETTE_X 256
#define SECOND_PALETTE_X 16
#define TEXT_PALETTE_Y 496
#define SIGN_PALETTE_Y 480
#define SIGN_SIZE 8
#define SIGNS_LEFT 128                  /* where the signs begin in their page */
#define SIGNS_TOP 128
#define TEXT_END 255

/* The place for the next packet, whatever its kind. */
typedef union {
    void *any;
    SPRT *sprt;
    SPRT_8 *sprt8;
    DR_MODE *mode;
    DR_ENV *env;
} PacketPointer;

/* This belongs to this file, so it is not reached through $gp. */
PacketPointer next_packet;

extern u8 most_letters;                   /* how many letters of a text are drawn at most */
extern u8 menu_draw_flag;                   /* 1: a text sets the page once, not each letter */
extern u32 *menu_draw_list;
extern void *kept_packet_place;
extern u32 *kept_draw_list;
extern u8 *letter_widths;                  /* a byte for each letter: 3 bits of space before it, 5 of width */

extern void SetShadeTex(void *packet, s32 on);
extern u16 GetClut(s32 x, s32 y);
extern void SetDrawMode(DR_MODE *packet, s32 toScreen, s32 dither, s32 page, RECT *part);
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *env);

/* One sign of 8 by 8. */
#define DRAW_SIGN(x, y, u, v, colour) \
    setSprt8(next_packet.sprt8); \
    SetShadeTex(next_packet.sprt8, 1); \
    SET_XY(next_packet.sprt8, x, y); \
    next_packet.sprt8->u0 = (u); \
    next_packet.sprt8->v0 = (v); \
    next_packet.sprt8->clut = GetClut(PALETTE_X, (colour) + SIGN_PALETTE_Y); \
    AddPrim(menu_draw_list, next_packet.sprt8++)

/*
 * @routine main 800269C0 PacketPlaceSet
 * WHAT IT DOES: Says where the next packets are to be made.
 * HOW: Keeps the address.
 * Entry: the address. Exit: nothing.
 */
void PacketPlaceSet(void *packets)
{
    next_packet.any = packets;
}

/*
 * @routine main 800269D0 PacketPlaceKeep
 * WHAT IT DOES: Remembers where the next packet is to be made.
 * HOW: Copies the address.
 * Entry: nothing. Exit: nothing.
 */
void PacketPlaceKeep(void)
{
    kept_packet_place = next_packet.any;
}

/*
 * @routine main 800269E8 PacketPlaceRestore
 * WHAT IT DOES: Goes back to the place PacketPlaceKeep remembered.
 * HOW: Copies the address back.
 * Entry: nothing. Exit: nothing.
 */
void PacketPlaceRestore(void)
{
    next_packet.any = kept_packet_place;
}

/*
 * @routine main 80026A00 DrawListSet
 * WHAT IT DOES: Says into which drawing list the next packets are hung.
 * HOW: Keeps the address.
 * Entry: the list. Exit: nothing.
 */
void DrawListSet(u32 *list)
{
    menu_draw_list = list;
}

/*
 * @routine main 80026A0C DrawListKeep
 * WHAT IT DOES: Remembers the drawing list. Nothing is known to reach it.
 * HOW: Copies the address.
 * Entry: nothing. Exit: nothing.
 */
void DrawListKeep(void)
{
    kept_draw_list = menu_draw_list;
}

/*
 * @routine main 80026A20 DrawListRestore
 * WHAT IT DOES: Goes back to the list DrawListKeep remembered. Nothing is known to reach it.
 * HOW: Copies the address back.
 * Entry: nothing. Exit: nothing.
 */
void DrawListRestore(void)
{
    menu_draw_list = kept_draw_list;
}

/*
 * @routine main 80026A34 DrawModeAdd
 * WHAT IT DOES: Says how the packets that were hung in before are drawn.
 * HOW: Hangs a drawing mode into the list. The list is drawn from its end, so it comes before them.
 * Entry: whether the shown picture may be drawn on, whether colours are dithered, the page, the part of the
 * page that repeats. Exit: one packet.
 */
void DrawModeAdd(s32 toScreen, s32 dither, s32 page, RECT *part)
{
    SetDrawMode(next_packet.mode, toScreen, dither, page, part);
    AddPrim(menu_draw_list, next_packet.mode++);
}

/*
 * @routine main 80026A94 DrawAreaAdd
 * WHAT IT DOES: Lets the packets that were hung in before draw only in a part of the picture.
 * HOW: Hangs a drawing record into the list: that of the picture, with the part as its area.
 * Entry: the picture's record, the part. Exit: one packet.
 */
void DrawAreaAdd(DRAWENV *env, RECT *clip)
{
    DRAWENV own;

    SetDefDrawEnv(&own, env->ofs[0], env->ofs[1], env->clip.w, env->clip.h);
    own.dfe = 1;
    own.isbg = 0;
    own.clip.x += clip->x;
    own.clip.y += clip->y;
    own.clip.w = clip->w;
    own.clip.h = clip->h;
    own.tpage = FONT_PAGE(1);
    SetDrawEnv(next_packet.env, &own);
    AddPrim(menu_draw_list, next_packet.env);
    next_packet.env++;
}

/*
 * @routine main 80026B5C MarkMenuPart
 * WHAT IT DOES: Does nothing with the number it is given. The menus call it between their parts.
 * HOW: Returns at once.
 * Entry: a number. Exit: nothing.
 */
void MarkMenuPart(s32 part)
{
}

/*
 * @routine main 80026B64 SetMenuTextLimit
 * WHAT IT DOES: Sets how many letters of a text are drawn and measured at most.
 * HOW: Keeps the number.
 * Entry: the number. Exit: nothing.
 */
void SetMenuTextLimit(s32 letters)
{
    most_letters = letters;
}

/*
 * @routine main 80026B70 GetTextWidthLow
 * WHAT IT DOES: Measures how wide a text is.
 * HOW: Adds space and width of each letter. A code of 250 to 254 says that the next byte is a letter of
 * another part of the font.
 * Entry: the text, or nothing. Exit: the width.
 */
s32 GetTextWidthLow(u8 *text)
{
    s32 width;
    s32 i;
    s32 first;

    width = 0;
    for (i = 0; i < most_letters; i++) {
        if (!text) {
            return width;
        }
        if (*text == TEXT_END) {
            break;
        }
        switch (*text) {
        case 250:
            text++;
            first = 231;
            break;
        case 251:
            text++;
            first = 441;
            break;
        case 252:
            text++;
            first = 672;
            break;
        case 253:
            text++;
            first = 882;
            break;
        case 254:
            text++;
            first = 1092;
            break;
        default:
            first = 0;
            break;
        }
        width += letter_widths[*text + first] >> 5;
        width += letter_widths[*text + first] & 0x1F;
        text++;
    }
    return width;
}

/*
 * @routine main 80026C5C DrawMenuLetterLow
 * WHAT IT DOES: Draws one letter.
 * HOW: The low byte is the letter, or a code of 250 to 254 with the letter in the high byte. The code says
 * the part of the font: another place in the page, another palette or another page. Code 248 draws nothing.
 * Entry: the place, the colour, the letter. Exit: where the next letter begins.
 */
s32 DrawMenuLetterLow(x, y, colour, letter)
s32 x;
s32 y;
s32 colour;
u16 letter;
{
    u8 *code;
    s16 first;
    s16 u;
    s16 v;
    s16 paletteX;
    s16 pageX;
    RECT part;

    paletteX = 0;
    pageX = 0;
    code = (u8 *)&letter;
    switch (*code) {
    case 248:
        return x;
    case 250:
        code++;
        v = 132;
        first = 231;
        break;
    case 251:
        code++;
        v = 0;
        paletteX = SECOND_PALETTE_X;
        first = 441;
        break;
    case 252:
        code++;
        v = 132;
        paletteX = SECOND_PALETTE_X;
        first = 672;
        break;
    case 253:
        code++;
        v = 132;
        first = 882;
        pageX = SECOND_FONT_X - FONT_X;
        break;
    case 254:
        code++;
        v = 132;
        paletteX = SECOND_PALETTE_X;
        first = 1092;
        pageX = SECOND_FONT_X - FONT_X;
        break;
    default:
        first = 0;
        v = 0;
        break;
    }
    letter = *code;
    u = letter % LETTERS_IN_ROW * LETTER_SIZE;
    v += letter / LETTERS_IN_ROW * LETTER_SIZE;
    x += letter_widths[letter + first] >> 5;
    setSprt(next_packet.sprt);
    SetShadeTex(next_packet.sprt, 1);
    SET_XY(next_packet.sprt, x, y);
    next_packet.sprt->u0 = u;
    next_packet.sprt->v0 = v;
    SET_SIZE(next_packet.sprt, LETTER_SIZE, LETTER_SIZE);
    next_packet.sprt->clut = GetClut(PALETTE_X + paletteX, colour + TEXT_PALETTE_Y);
    AddPrim(menu_draw_list, next_packet.sprt++);
    x += letter_widths[letter + first] & 0x1F;
    if (!menu_draw_flag) {
        SET_RECT(part, 0, 0, 255, 255);
        SetDrawMode(next_packet.mode, 0, 1, ((FONT_X + pageX) & 0x3FF) >> 6 | 1 << 5 | (256 & 0x100) >> 4, &part);
        AddPrim(menu_draw_list, next_packet.mode++);
    }
    return x;
}

/*
 * @routine main 80026F44 DrawMenuTextLow
 * WHAT IT DOES: Draws a text in one colour.
 * HOW: Letter by letter until the code 255 or the most letters that are allowed. Codes take two bytes. The
 * page is set once at the end when the letters do not do it.
 * Entry: the place, the text or nothing, the colour. Exit: nothing.
 */
void DrawMenuTextLow(x, y, text, colour)
s16 x;
s16 y;
u8 *text;
u8 colour;
{
    RECT part;
    s16 i;

    if (text) {
        for (i = 0; i < most_letters; i++) {
            if (*text == TEXT_END) {
                break;
            }
            if ((*text >= 250 && *text <= 254) || *text == 248) {
                x = DrawMenuLetterLow(x, y, colour, *text | text[1] << 8);
                text += 2;
            } else {
                x = DrawMenuLetterLow(x, y, colour, *text++);
            }
        }
        if (menu_draw_flag) {
            SET_RECT(part, 0, 0, 255, 255);
            SetDrawMode(next_packet.mode, 0, 1, 1 << 5 | (256 & 0x100) >> 4 | (FONT_X & 0x3FF) >> 6, &part);
            AddPrim(menu_draw_list, next_packet.mode++);
        }
    }
}

/*
 * @routine main 8002708C DrawMenuSignLow
 * WHAT IT DOES: Draws one of the small signs.
 * HOW: The first 41 and the ten after them are made of two: a sign of the font and a mark above it.
 * Entry: the place, the sign, the colour. Exit: one or two packets.
 */
void DrawMenuSignLow(x, y, sign, colour)
s16 x;
s16 y;
u8 sign;
u8 colour;
{
    s16 u;
    s16 v;

    if (sign <= 40) {
        DRAW_SIGN(x, y - SIGN_SIZE, 136, 152, colour);
        u = ((sign + 64) & 0xF) * SIGN_SIZE + SIGNS_LEFT;
        v = ((sign + 64) >> 4) * SIGN_SIZE + SIGNS_TOP;
    } else if (sign >= 180 && sign <= 205) {
        u = (sign & 0xF) * SIGN_SIZE + SIGNS_LEFT;
        v = (sign >> 4) * SIGN_SIZE + SIGNS_TOP;
    } else if (sign >= 41 && sign <= 50) {
        DRAW_SIGN(x, y - SIGN_SIZE, 144, 152, colour);
        u = ((sign + 23) & 0xF) * SIGN_SIZE + SIGNS_LEFT;
        v = ((sign + 23) >> 4) * SIGN_SIZE + SIGNS_TOP;
    } else {
        u = (sign & 0xF) * SIGN_SIZE + SIGNS_LEFT;
        v = (sign >> 4) * SIGN_SIZE + SIGNS_TOP;
    }
    DRAW_SIGN(x, y, u, v, colour);
}
