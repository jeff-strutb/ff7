/* Opcodes for palettes. A script works on 16-colour rows in memory; it reads them from the field's palettes in the
 * picture memory and writes them back there. */
#include "ff7.h"
#include "script_engine.h"

#define PALETTE_Y 480       /* where the field's palettes lie in the picture memory */
#define MASK_BIT 0x8000     /* the top bit of a colour; a colour that is all 0 is not drawn */
#define MOST 31             /* the most a part of a colour can be */

#define KEEP_IN_RANGE(part) \
    if (part > MOST) { part = MOST; } \
    if (part < 0) { part = 0; }

/* A byte with a sign, held in 16 bits. */
#define EXTEND_SIGN(value) if (value & 0x80) { value ^= 0xFF00; }

extern u16 storedPalettes[][16];

s32 LoadImage(RECT *rect, u16 *from);
s32 StoreImage(RECT *rect, u16 *to);
void ClearPaletteRect(RECT *rect);

/*
 * @routine field 800CD834 StorePaletteOpcode
 * WHAT IT DOES: Opcode E5, stpal: reads a palette of the field into a stored row.
 * HOW: The arguments are the palette, the row and the number of colours less one. The first two may be variables.
 * Entry: nothing. Exit: goes on.
 */
s32 StorePaletteOpcode(void)
{
    RECT rect;

    TRACE_OPCODE("stpal", 4)
    ClearPaletteRect(&rect);
    rect.y = ReadFieldArgumentByte(1, 2) + PALETTE_Y;
    rect.x = 0;
    rect.w = ARGUMENT(4) + 1;
    rect.h = 1;
    StoreImage(&rect, storedPalettes[ReadFieldArgumentByte(2, 3)]);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CD91C StorePalettePartOpcode
 * WHAT IT DOES: Opcode EB, stpls: reads a part of a palette of the field into a stored row.
 * HOW: The arguments are the palette, the row, the first colour and the number of colours less one.
 * Entry: nothing. Exit: goes on.
 */
s32 StorePalettePartOpcode(void)
{
    RECT rect;
    u8 first;

    TRACE_OPCODE("stpls", 4)
    ClearPaletteRect(&rect);
    rect.y = ARGUMENT(1) + PALETTE_Y;
    first = rect.x = ARGUMENT(3);
    rect.w = ARGUMENT(4) + 1;
    rect.h = 1;
    StoreImage(&rect, &storedPalettes[ARGUMENT(2)][first]);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CDA24 LoadPaletteOpcode
 * WHAT IT DOES: Opcode E6, ldpal: writes a stored row to a palette of the field.
 * HOW: The arguments are the row, the palette and the number of colours less one. The first two may be variables.
 * Entry: nothing. Exit: goes on.
 */
s32 LoadPaletteOpcode(void)
{
    RECT rect;

    TRACE_OPCODE("ldpal", 4)
    ClearPaletteRect(&rect);
    rect.y = ReadFieldArgumentByte(2, 3) + PALETTE_Y;
    rect.x = 0;
    rect.w = ARGUMENT(4) + 1;
    rect.h = 1;
    LoadImage(&rect, storedPalettes[ReadFieldArgumentByte(1, 2)]);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CDB0C LoadPalettePartOpcode
 * WHAT IT DOES: Opcode EC, ldpls: writes a part of a stored row to a palette of the field.
 * HOW: The arguments are the row, the palette, the first colour and the number of colours less one.
 * Entry: nothing. Exit: goes on.
 */
s32 LoadPalettePartOpcode(void)
{
    RECT rect;
    u8 first;

    TRACE_OPCODE("ldpls", 4)
    ClearPaletteRect(&rect);
    rect.y = ARGUMENT(2) + PALETTE_Y;
    first = rect.x = ARGUMENT(3);
    rect.w = ARGUMENT(4) + 1;
    rect.h = 1;
    LoadImage(&rect, &storedPalettes[ARGUMENT(1)][first]);
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CDC14 ClearPaletteRect
 * WHAT IT DOES: Clears a rectangle.
 * HOW: Sets its four numbers to 0.
 * Entry: the rectangle. Exit: nothing.
 */
void ClearPaletteRect(RECT *rect)
{
    rect->x = 0;
    rect->y = 0;
    rect->w = 0;
    rect->h = 0;
}

/*
 * @routine field 800CDC28 CopyPaletteOpcode
 * WHAT IT DOES: Opcode E7, cppal: copies the first colours of a stored row to another.
 * HOW: The arguments are the two rows, which may be variables, and the number of colours less one.
 * Entry: nothing. Exit: goes on.
 */
s32 CopyPaletteOpcode(void)
{
    s16 i;
    s16 count;
    u8 to;
    u8 from;

    TRACE_OPCODE("cppal", 4)
    count = ARGUMENT(4) + 1;
    from = ReadFieldArgumentByte(1, 2);
    to = ReadFieldArgumentByte(2, 3);
    for (i = 0; i < count; i++) {
        storedPalettes[to][i] = storedPalettes[from][i];
    }
    PLACE += 5;
    return GO_ON;
}

/*
 * @routine field 800CDD40 CopyPalettePartOpcode
 * WHAT IT DOES: Opcode ED, cppal: copies a part of a stored row to any place in another.
 * HOW: The arguments are the two rows, the first colour in each and the number of colours less one. The last three may
 *      be variables.
 * Entry: nothing. Exit: goes on.
 */
s32 CopyPalettePartOpcode(void)
{
    s16 i;
    s16 j;
    s16 end;
    u8 to;
    u8 from;

    TRACE_OPCODE("cppal", 7)
    end = ReadFieldArgumentByte(4, 7) + 1;
    from = ARGUMENT(3);
    to = ARGUMENT(4);
    i = ReadFieldArgumentByte(1, 5);
    j = ReadFieldArgumentByte(2, 6);
    for (end += i; i < end; i++, j++) {
        storedPalettes[to][j] = storedPalettes[from][i];
    }
    PLACE += 8;
    return GO_ON;
}

/*
 * @routine field 800CDE8C RotatePaletteOpcode
 * WHAT IT DOES: Opcode E8, rtpal: copies a stored row to another, turned round by some places.
 * HOW: The colours from the first on go to the place the third argument names and up, those at the end to the front.
 *      Both loops go one colour too far.
 * Entry: nothing. Exit: goes on.
 */
s32 RotatePaletteOpcode(void)
{
    s16 to_place;
    s16 from_place;
    s16 count;
    u8 to;
    u8 from;
    s16 shift;

    TRACE_OPCODE("rtpal", 6)
    count = ARGUMENT(6) + 1;
    from = ReadFieldArgumentByte(1, 3);
    to = ReadFieldArgumentByte(2, 4);
    shift = ReadFieldArgumentByte(4, 5);
    from_place = 0;
    for (to_place = shift; to_place <= count; from_place++, to_place++) {
        storedPalettes[to][to_place] = storedPalettes[from][from_place];
    }
    from_place = count - shift;
    for (to_place = 0; from_place <= count; from_place++, to_place++) {
        storedPalettes[to][to_place] = storedPalettes[from][from_place];
    }
    PLACE += 7;
    return GO_ON;
}

/*
 * @routine field 800CE054 RotatePalettePartOpcode
 * WHAT IT DOES: Opcode EE, rtpal: the same for a part of a row.
 * HOW: The arguments are the two rows, the first colour, the place it goes to and the number of colours less one. The
 *      colours at the end go to the front of the part. Both loops go one colour too far.
 * Entry: nothing. Exit: goes on.
 */
s32 RotatePalettePartOpcode(void)
{
    s16 to_place;
    s16 end;
    s16 shift;
    s16 first;
    s16 from_place;
    u8 to;
    u8 from;

    TRACE_OPCODE("rtpal", 7)
    end = ReadFieldArgumentByte(4, 7) + 1;
    from = ARGUMENT(3);
    to = ARGUMENT(4);
    first = ReadFieldArgumentByte(1, 5);
    shift = ReadFieldArgumentByte(2, 6);
    end += first;
    from_place = first;
    for (to_place = shift; to_place <= end; from_place++, to_place++) {
        storedPalettes[to][to_place] = storedPalettes[from][from_place];
    }
    from_place = end - shift;
    for (to_place = first; from_place <= end; from_place++, to_place++) {
        storedPalettes[to][to_place] = storedPalettes[from][from_place];
    }
    PLACE += 8;
    return GO_ON;
}

/*
 * @routine field 800CE214 AddPaletteColourOpcode
 * WHAT IT DOES: Opcode E9, adpal: adds a colour to the first colours of a stored row.
 * HOW: Adds a number with a sign to blue, green and red and keeps each between 0 and 31. The result goes to another
 *      row. A colour that becomes 0 gets its top bit, so it is still drawn as black.
 * Entry: nothing. Exit: goes on.
 */
s32 AddPaletteColourOpcode(void)
{
    u16 color;
    s16 i;
    s16 green;
    s16 count;
    u8 from;
    s16 add_green;
    u8 to;
    s16 blue;
    s16 red;
    s16 add_blue;
    s16 add_red;

    TRACE_OPCODE("adpal", 8)
    count = ARGUMENT(9) + 1;
    from = ReadFieldArgumentByte(1, 4);
    to = ReadFieldArgumentByte(2, 5);
    add_blue = ReadFieldArgumentByte(3, 6);
    add_green = ReadFieldArgumentByte(4, 7);
    add_red = ReadFieldArgumentByte(5, 8);
    EXTEND_SIGN(add_blue)
    EXTEND_SIGN(add_green)
    EXTEND_SIGN(add_red)
    for (i = 0; i < count; i++) {
        color = storedPalettes[from][i];
        red = (color & 0x1F) + add_red;
        KEEP_IN_RANGE(red)
        green = (color >> 5 & 0x1F) + add_green;
        KEEP_IN_RANGE(green)
        blue = (color >> 10 & 0x1F) + add_blue;
        KEEP_IN_RANGE(blue)
        storedPalettes[to][i] = blue << 10 | green << 5 | red | color & MASK_BIT;
        if (storedPalettes[to][i] == 0 && color != 0) {
            storedPalettes[to][i] |= MASK_BIT;
        }
    }
    PLACE += 10;
    return GO_ON;
}

/*
 * @routine field 800CE480 AddPalettePartColourOpcode
 * WHAT IT DOES: Opcode EF, adpal: adds a colour to a part of a stored row.
 * HOW: As AddPaletteColourOpcode; the first colour is an argument too.
 * Entry: nothing. Exit: goes on.
 */
s32 AddPalettePartColourOpcode(void)
{
    u16 color;
    s16 i;
    s16 green;
    s16 end;
    u8 to;
    s16 add_green;
    u8 from;
    s16 blue;
    s16 red;
    s16 add_blue;
    s16 add_red;
    s16 first;

    TRACE_OPCODE("adpal", 8)
    end = ReadFieldArgumentByte(6, 10) + 1;
    from = ARGUMENT(4);
    to = ARGUMENT(5);
    first = ReadFieldArgumentByte(1, 6);
    add_blue = ReadFieldArgumentByte(2, 7);
    add_green = ReadFieldArgumentByte(3, 8);
    add_red = ReadFieldArgumentByte(4, 9);
    EXTEND_SIGN(add_blue)
    EXTEND_SIGN(add_green)
    EXTEND_SIGN(add_red)
    end += first;
    for (i = first; i < end; i++) {
        color = storedPalettes[from][i];
        red = (color & 0x1F) + add_red;
        KEEP_IN_RANGE(red)
        green = (color >> 5 & 0x1F) + add_green;
        KEEP_IN_RANGE(green)
        blue = (color >> 10 & 0x1F) + add_blue;
        KEEP_IN_RANGE(blue)
        storedPalettes[to][i] = blue << 10 | green << 5 | red | color & MASK_BIT;
        if (storedPalettes[to][i] == 0 && color != 0) {
            storedPalettes[to][i] |= MASK_BIT;
        }
    }
    PLACE += 11;
    return GO_ON;
}

/*
 * @routine field 800CE6F4 MultiplyPaletteColourOpcode
 * WHAT IT DOES: Opcode EA, mppal: multiplies the first colours of a stored row by a colour.
 * HOW: A factor of 64 stands for 1. No part goes over 31. Colours that are 0 are left out, and one that becomes 0 gets
 *      its top bit. The result goes to another row.
 * Entry: nothing. Exit: goes on.
 */
s32 MultiplyPaletteColourOpcode(void)
{
    u16 color;
    s16 i;
    u16 green;
    s16 count;
    u8 to;
    u16 by_green;
    u8 from;
    u16 blue;
    u16 red;
    u16 by_blue;
    u16 by_red;

    TRACE_OPCODE("mppal", 8)
    count = ARGUMENT(9) + 1;
    from = ReadFieldArgumentByte(1, 4);
    to = ReadFieldArgumentByte(2, 5);
    by_blue = ReadFieldArgumentByte(3, 6);
    by_green = ReadFieldArgumentByte(4, 7);
    by_red = ReadFieldArgumentByte(5, 8);
    for (i = 0; i < count; i++) {
        color = storedPalettes[from][i];
        if (color == 0) {
            continue;
        }
        red = color << 1 & 0x3F;
        red = by_red * red >> 7;
        green = color >> 4 & 0x3F;
        green = by_green * green >> 7;
        blue = color >> 9 & 0x3F;
        blue = by_blue * blue >> 7;
        if (blue > MOST) {
            blue = MOST;
        }
        if (green > MOST) {
            green = MOST;
        }
        if (red > MOST) {
            red = MOST;
        }
        storedPalettes[to][i] = blue << 10 | green << 5 | red | color & MASK_BIT;
        if (storedPalettes[to][i] == 0) {
            storedPalettes[to][i] |= MASK_BIT;
        }
    }
    PLACE += 10;
    return GO_ON;
}

/*
 * @routine field 800CE904 MultiplyPalettePartColourOpcode
 * WHAT IT DOES: Opcode DF, mppal: multiplies a part of a stored row by a colour.
 * HOW: As MultiplyPaletteColourOpcode; the first colour is an argument too.
 * Entry: nothing. Exit: goes on.
 */
s32 MultiplyPalettePartColourOpcode(void)
{
    u16 color;
    s16 i;
    u16 green;
    s16 end;
    u8 to;
    u16 by_green;
    u8 from;
    u16 blue;
    u16 red;
    u16 by_blue;
    u16 by_red;
    s16 first;

    TRACE_OPCODE("mppal", 8)
    end = ReadFieldArgumentByte(6, 10) + 1;
    from = ARGUMENT(4);
    to = ARGUMENT(5);
    first = ReadFieldArgumentByte(1, 6);
    by_blue = ReadFieldArgumentByte(2, 7);
    by_green = ReadFieldArgumentByte(3, 8);
    by_red = ReadFieldArgumentByte(4, 9);
    end += first;
    for (i = first; i < end; i++) {
        color = storedPalettes[from][i];
        if (color == 0) {
            continue;
        }
        red = color << 1 & 0x3F;
        red = by_red * red >> 7;
        green = color >> 4 & 0x3F;
        green = by_green * green >> 7;
        blue = color >> 9 & 0x3F;
        blue = by_blue * blue >> 7;
        if (blue > MOST) {
            blue = MOST;
        }
        if (green > MOST) {
            green = MOST;
        }
        if (red > MOST) {
            red = MOST;
        }
        storedPalettes[to][i] = blue << 10 | green << 5 | red | color & MASK_BIT;
        if (storedPalettes[to][i] == 0) {
            storedPalettes[to][i] |= MASK_BIT;
        }
    }
    PLACE += 11;
    return GO_ON;
}
