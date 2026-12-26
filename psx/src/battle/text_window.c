/* The windows of the battle that hold one line of text. */
#include "menu_drawing.h"

#define LAST_LETTER 0xFF
#define SHADED_TEXT 0xF8                /* the window is shaded; a letter follows that is left out */
#define FONT_SECOND 0xFA                /* these bring a letter of the font's other parts */
#define FONT_THIRD 0xFB
#define FONT_FOURTH 0xFC
#define LETTERS_IN_ROW 21
#define LETTER_SIZE 12
#define LOWER_HALF 132
#define LETTER_COLOURS 496              /* the row of the first palette */
#ifdef JAPAN
#define SIGN_NOUGHT 51                  /* the sign for 0; the others follow */
#define SIGN_GI 12                      /* the word for gil */
#define SIGN_RU 138
#else
#define SIGN_NOUGHT 16                  /* the sign for 0; the others follow */
#endif
#define MOST_LETTERS 256

/* What is written in the window of an action's name, by the command. */
#define COMMAND_ATTACK 0
#define COMMAND_MAGIC 2
#define COMMAND_SUMMON 3
#define COMMAND_ITEM 4
#define COMMAND_THROW_GIL 7
#define COMMAND_THROW 8
#define COMMAND_ENEMY_SKILL 13
#define COMMAND_LIMIT 20
#define COMMAND_ENEMY_ATTACK 32

/* Hangs in the packet that was filled last and goes on to the free place behind it. */
#define HANG_IN(type) \
    { \
        void *packet = battle_packet_pointer; \
        battle_packet_pointer = (type *)packet + 1; \
        AddPrim(places, packet); \
    }

/* Says which page the packets hung in before take their pictures from, and which part of it repeats. */
#define USE_PAGE(part, left, up, wide, high, page) \
    (part).x = (left); \
    (part).y = (up); \
    (part).w = (wide); \
    (part).h = (high); \
    SetDrawMode(battle_packet_pointer, 0, 1, page, &(part)); \
    HANG_IN(DR_MODE)

/* Adds the width of a letter to that of the text. The upper three bits of a width are the space before the letter. */
#define MEASURE_LETTER(part) \
    size = letter_widths[*text + (part)]; \
    left += size >> 5; \
    left += size & 0x1F

/* Finds the picture, the colours and the width of a letter, and goes over the space before it. Each part of the font has
 * a half of a texture page and a column of palettes. */
#define FIND_LETTER(column, top, part) \
    u = *text % LETTERS_IN_ROW * LETTER_SIZE; \
    v = *text / LETTERS_IN_ROW * LETTER_SIZE + (top); \
    clut = GetClut(column, colour + LETTER_COLOURS); \
    size = letter_widths[*text + (part)]; \
    left += size >> 5; \
    size &= 0x1F; \
    advance = size

#define LETTER ((SPRT *)battle_packet_pointer)
#define COVER ((TILE *)battle_packet_pointer)
#define GROUND ((POLY_G4 *)battle_packet_pointer)

extern u8 window_colours[];
extern u8 gil_word[];
extern u8 *letter_widths;
extern u8 battle_message_shown;
extern u16 battle_message_number;
extern u16 gil_divisors[];
extern s32 action_name_wanted;
extern s32 action_name_command;
extern s32 action_name_number;
extern u8 *window_text;
extern u8 thrown_gil_text[];
extern RECT window_ground_part[];
extern void *battle_packet_pointer;
extern PictureReader window_picture_reader;

/* Sony's library. */
extern void SetSprt(void *packet);
extern void SetSprt8(void *packet);
extern void SetSprt16(void *packet);
extern void SetTile(void *packet);
extern void SetPolyG4(void *packet);
extern void SetDrawMode(void *packet, s32 toScreen, s32 dither, s32 page, RECT *part);

extern u8 *GetKernelText(s32 kind, s32 number, s32 which);

/*
 * @routine battle 800DBF8C WriteThrownGilText
 * WHAT IT DOES: Writes a sum of gil as a text, for the action of throwing coins.
 * HOW: The sum comes in tens of gil: five digits without noughts in front, then a nought. The kernel's word for gil
 *      follows, in the Japanese release two signs written here. The first number that divides is the greatest.
 * Entry: the sum. Exit: the text at thrown_gil_text.
 */
void WriteThrownGilText(s32 sum)
{
    u8 length;
    u8 leading;
    s32 digit;
    s32 i;

    length = 0;
    leading = 1;
    for (i = 0; i < 5; i++) {
        digit = sum / gil_divisors[i];
        if (digit == 0) {
            if (!leading) {
                thrown_gil_text[length++] = SIGN_NOUGHT;
            }
        } else {
            leading = 0;
            thrown_gil_text[length++] = digit + SIGN_NOUGHT;
        }
        sum %= gil_divisors[i];
    }
    thrown_gil_text[length++] = SIGN_NOUGHT;
#ifdef JAPAN
    thrown_gil_text[length++] = SIGN_GI;
    thrown_gil_text[length++] = SIGN_RU;
    thrown_gil_text[length] = LAST_LETTER;
#else
    for (i = 0; i < 5; i++) {
        thrown_gil_text[length++] = gil_word[i];
    }
#endif
}

/*
 * @routine battle 800DC0CC DrawBattleTextWindow
 * WHAT IT DOES: Draws one of the three windows with a line of text: the name of an action, a help text or a message.
 * HOW: The text is found first, for an action by its command and number. Its width is added up from the widths of the
 *      letters, and it is written into the middle, letter by letter, 12 points each, from four parts of the font. The
 *      pictures of the window's own list follow, then a cover when the text asks for it, and the ground in the colours
 *      the player has chosen. What is hung in last is drawn first. In the Japanese release the name of an action has a
 *      window of its own, elsewhere it uses that of the messages.
 * Entry: the drawing list, the window, the command and the number for the name of an action, a value nobody reads.
 * Exit: the packets.
 */
void DrawBattleTextWindow(u32 *places, s16 window, u8 command, u16 number, s32 unused)
{
    u8 letters[256];
    s32 x;
    s32 y;
    u8 shaded;
    s16 colour;
    s16 left;                           /* the width of the text first, then where the next letter goes */
    s16 advance;
    s16 count;
    s16 i;
    s32 lineTop;
    s16 innerWidth;
    s16 innerHeight;
    u8 size;
    s32 u;
    s32 v;
    u16 clut;
    u8 *text;
    u8 *start;

    shaded = 0;
    colour = COLOUR_WHITE;
    lineTop = 6;
    x = battleWindows[window].x;
    y = battleWindows[window].y;
    switch (window) {
    case WINDOW_ACTION_NAME:
#ifndef JAPAN
        window = WINDOW_MESSAGE;
        x = battleWindows[WINDOW_MESSAGE].x;
        y = battleWindows[WINDOW_MESSAGE].y;
#endif
        switch (command) {
        case COMMAND_ATTACK:
        case COMMAND_MAGIC:
            text = GetKernelText(TEXT_MAGIC, number, TEXT_NAME);
            break;
        case COMMAND_SUMMON:
            text = GetKernelText(TEXT_WEAPON, number, TEXT_NAME);
            break;
        case COMMAND_ITEM:
            text = GetKernelText(TEXT_ITEM, number, TEXT_NAME);
            break;
        case COMMAND_LIMIT:
            text = GetKernelText(TEXT_LIMIT, number, TEXT_NAME);
            break;
        case COMMAND_ENEMY_SKILL:
            text = GetKernelText(TEXT_ENEMY_SKILL, number, TEXT_NAME);
            break;
        case COMMAND_ENEMY_ATTACK:
            text = GetKernelText(TEXT_SUMMON_ATTACK, number, TEXT_NAME);
            break;
        case COMMAND_THROW_GIL:
            WriteThrownGilText(number);
            text = thrown_gil_text;
            break;
        case COMMAND_THROW:
            text = GetKernelText(TEXT_ITEM, number, TEXT_NAME);
            break;
        default:
            text = GetKernelText(0, 0, TEXT_NAME);
            break;
        }
        break;
    case WINDOW_HELP:
    case WINDOW_MESSAGE:
        text = window_text;
        break;
    }

    start = text;
    left = 0;
    for (i = 0; i < MOST_LETTERS; i++, text++) {
        if (*text == LAST_LETTER) {
            break;
        }
        if (*text == FONT_SECOND) {
            text++;
            MEASURE_LETTER(0xE7);
        } else if (*text == FONT_THIRD) {
            text++;
            MEASURE_LETTER(0x1B9);
        } else if (*text == FONT_FOURTH) {
            text++;
            MEASURE_LETTER(0x2A0);
        } else if (*text == SHADED_TEXT) {
            shaded = 1;
            text++;
        } else {
            MEASURE_LETTER(0);
        }
    }

    text = start;
    left = battleWindows[window].width / 2 - left / 2;
    for (i = 0; i < MOST_LETTERS; i++) {
        if (*text == LAST_LETTER) {
            break;
        }
        switch (*text) {
        case FONT_SECOND:
            text++;
            FIND_LETTER(256, LOWER_HALF, 0xE7);
            break;
        case FONT_THIRD:
            text++;
            FIND_LETTER(272, 0, 0x1B9);
            break;
        case FONT_FOURTH:
            text++;
            FIND_LETTER(272, LOWER_HALF, 0x2A0);
            break;
        case SHADED_TEXT:
            text += 2;
            continue;
        default:
            FIND_LETTER(256, 0, 0);
            break;
        }
        text++;
        SetSprt(battle_packet_pointer);
        SetShadeTex(battle_packet_pointer, 1);
        SET_XY(LETTER, left + x, lineTop + y);
        SET_UV(LETTER, u, v);
        SET_SIZE(LETTER, LETTER_SIZE, LETTER_SIZE);
        LETTER->clut = clut;
        HANG_IN(SPRT);
        left += advance;
    }
    USE_PAGE(window_ground_part[2], 0, 0, 256, 256, PAGE_LETTERS);

    window_picture_reader.shorts = battleWindows[window].contents;
    count = *window_picture_reader.shorts++;
    for (i = 0; i < count; i++) {
        switch (*window_picture_reader.bytes++) {
        case PICTURE_8:
            SetSprt8(battle_packet_pointer);
            SetShadeTex(battle_packet_pointer, 1);
            LETTER->clut = GetClut(256, *window_picture_reader.bytes++ + PICTURE_COLOURS);
            LETTER->u0 = *window_picture_reader.bytes++;
            LETTER->v0 = *window_picture_reader.bytes++;
            LETTER->x0 = *window_picture_reader.shorts++ + x;
            LETTER->y0 = *window_picture_reader.shorts++ + y;
            HANG_IN(SPRT_8);
            break;
        case PICTURE_16:
            SetSprt16(battle_packet_pointer);
            SetShadeTex(battle_packet_pointer, 1);
            LETTER->clut = GetClut(256, *window_picture_reader.bytes++ + PICTURE_COLOURS);
            LETTER->u0 = *window_picture_reader.bytes++;
            LETTER->v0 = *window_picture_reader.bytes++;
            LETTER->x0 = *window_picture_reader.shorts++ + x;
            LETTER->y0 = *window_picture_reader.shorts++ + y;
            HANG_IN(SPRT_16);
            break;
        case PICTURE_ANY:
            SetSprt(battle_packet_pointer);
            SetShadeTex(battle_packet_pointer, 1);
            LETTER->clut = GetClut(256, *window_picture_reader.bytes++ + PICTURE_COLOURS);
            LETTER->u0 = *window_picture_reader.bytes++;
            LETTER->v0 = *window_picture_reader.bytes++;
            LETTER->x0 = *window_picture_reader.shorts++ + x;
            LETTER->y0 = *window_picture_reader.shorts++ + y;
            LETTER->w = *window_picture_reader.shorts++;
            LETTER->h = *window_picture_reader.shorts++;
            HANG_IN(SPRT);
            break;
        }
        USE_PAGE(window_ground_part[1], 0, 0, 256, 256, PAGE_FRAMES);
    }

    innerWidth = battleWindows[window].width - 5;
    innerHeight = battleWindows[window].height - 6;
    if (shaded) {
        SetTile(battle_packet_pointer);
        SetSemiTrans(battle_packet_pointer, 1);
        SET_XY(COVER, x + 3, y + 3);
        SET_SIZE(COVER, battleWindows[window].width - 6, battleWindows[window].height - 6);
        SET_RGB(COVER, 112, 0, 0);
        HANG_IN(TILE);
        USE_PAGE(window_ground_part[1], 0, 0, 256, 256, PAGE_FRAMES);
    }
    USE_PAGE(window_ground_part[1], 0, 0, 256, 256, PAGE_FRAMES);
    SetPolyG4(battle_packet_pointer);
    SetSemiTrans(battle_packet_pointer, 1);
    GROUND->x0 = x + 3;
    GROUND->y0 = y + 3;
    GROUND->x1 = innerWidth + x + 3;
    GROUND->y1 = y + 3;
    GROUND->x2 = x + 3;
    GROUND->y2 = innerHeight + y + 3;
    GROUND->x3 = innerWidth + x + 3;
    GROUND->y3 = innerHeight + y + 3;
    GROUND->r0 = window_colours[0];
    GROUND->g0 = window_colours[1];
    GROUND->b0 = window_colours[2];
    GROUND->r1 = window_colours[3];
    GROUND->g1 = window_colours[4];
    GROUND->b1 = window_colours[5];
    GROUND->r2 = window_colours[6];
    GROUND->g2 = window_colours[7];
    GROUND->b2 = window_colours[8];
    GROUND->r3 = window_colours[9];
    GROUND->g3 = window_colours[10];
    GROUND->b3 = window_colours[11];
    HANG_IN(POLY_G4);
    USE_PAGE(window_ground_part[0], 96, 224, 32, 32, PAGE_ADD);
}

/*
 * @routine battle 800DCF58 AnnounceLimitReady
 * WHAT IT DOES: Nothing. It is called when a member's limit is ready.
 * HOW: Empty.
 * Entry: the member. Exit: nothing.
 */
void AnnounceLimitReady(s32 member)
{
}

/*
 * @routine battle 800DCF60 ShowBattleActionName
 * WHAT IT DOES: Asks for the name of an action in the window at the top.
 * HOW: Keeps the command and the number. The window is drawn for one picture only.
 * Entry: the command, the number of what it uses. Exit: action_name_wanted, action_name_command and action_name_number.
 */
void ShowBattleActionName(s16 command, s16 number)
{
    action_name_wanted = 1;
    action_name_command = command;
    action_name_number = number;
}

/*
 * @routine battle 800DCF94 ShowBattleMessage
 * WHAT IT DOES: Shows a battle message in the window at the top, or takes it away.
 * HOW: It stays until the next call.
 * Entry: the number of the message, -1 for none. Exit: battle_message_shown and battle_message_number.
 */
void ShowBattleMessage(s16 message)
{
    if (message == -1) {
        battle_message_shown = 0;
    } else {
        battle_message_shown = 1;
        battle_message_number = message;
    }
}
