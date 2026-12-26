/* The numbers in the windows of the battle: units left, name and health of the chosen unit, price and money. */
#include "condor.h"

#define NO_DIGIT 255

/* A picture in a sheet of 32 words to a line. The place is counted in words. */
#define SHEET_PART(sheet, place) ((s32 (*)[32])((s32 *)(sheet) + (place)))

#define SET_RECT(r, left, top, width, height) \
    (r)->x = (left), (r)->y = (top), (r)->w = (width), (r)->h = (height)

/* Copies a digit to the picture of the two counts, which is two digits wide. */
extern __inline__ void PaintCountDigit(u8 digit, u8 column)
{
    s32 row;

    for (row = 0; row < 8; row++) {
        fort_text_pixels[column + row * 2] = FORT_GLYPHS[row][digit];
    }
}

/* Copies a digit to the picture of the health. A blank leaves the picture as it is. */
extern __inline__ void PaintHealthDigit(u8 digit, u8 column)
{
    s32 row;

    if (digit != NO_DIGIT) {
        for (row = 0; row < 8; row++) {
            fort_text_pixels[column + row * 16] = FORT_GLYPHS[row][digit];
        }
    }
}

/* Copies a letter to the picture of the money. Letters from 128 on stand in another part of the sheet. */
extern __inline__ void PaintMoneyLetter(u8 letter, u8 column, u8 width)
{
    s32 glyph;
    s32 row;

    if (letter != NO_DIGIT) {
        glyph = letter;
        if (glyph >= 128) {
            glyph = (glyph & 127) + 256;
        }
        for (row = 0; row < 8; row++) {
            fort_money_pixels[column + row * width] = FORT_GLYPHS[row][glyph];
        }
    }
}

/* Copies a letter to the picture of what a kind of unit can do. */
extern __inline__ void PaintKindLetter(u8 letter, u8 column, u8 width)
{
    s32 glyph;
    s32 row;

    if (letter != NO_DIGIT) {
        glyph = letter;
        if (glyph >= 128) {
            glyph = (glyph & 127) + 128;
        }
        for (row = 0; row < 8; row++) {
            fort_text_pixels[column + row * width] = FORT_GLYPHS[row][glyph];
        }
    }
}

/*
 * @routine condor 800A2D68 UpdateFortUnitCounts
 * WHAT IT DOES: Writes the numbers of units left on both sides to the window's texture.
 * HOW: Splits each number into two digits, copies their pictures side by side and loads them, own units above enemies.
 * Entry: nothing. Exit: nothing.
 */
void UpdateFortUnitCounts(void)
{
    u8 digits[2];
    u8 digit;
    s32 i;

    for (i = 0; i < 16; i++) {
        fort_text_pixels[i] = 0;
    }
    fort_digit_count = 0;
    fort_split_number = fort_ally_count;
    digits[0] = TakeNextFortDigit(10);
    digits[1] = TakeNextFortDigit(1);
    digit = digits[0];
    if (digit != NO_DIGIT) {
        PaintCountDigit(digit, 0);
    }
    digit = digits[1];
    if (digit != NO_DIGIT) {
        PaintCountDigit(digit, 1);
    }
    SET_RECT(&fort_picture_area, 968, 16, 4, 8);
    LoadImage(&fort_picture_area, fort_text_pixels);
    DrawSync(0);
    for (i = 0; i < 32; i++) {
        fort_text_pixels[i] = 0;
    }
    fort_digit_count = 0;
    fort_split_number = fort_enemy_count;
    digits[0] = TakeNextFortDigit(10);
    digits[1] = TakeNextFortDigit(1);
    digit = digits[0];
    if (digit != NO_DIGIT) {
        PaintCountDigit(digit, 0);
    }
    digit = digits[1];
    if (digit != NO_DIGIT) {
        PaintCountDigit(digit, 1);
    }
    SET_RECT(&fort_picture_area, 968, 40, 4, 8);
    LoadImage(&fort_picture_area, fort_text_pixels);
    DrawSync(0);
}

/* Loads the picture of the name. */
extern __inline__ void LoadFortTitle(void)
{
    SET_RECT(&fort_title_area, 938, 3, 22, 16);
    LoadImage(&fort_title_area, fort_text_pixels);
    DrawSync(0);
}

/*
 * @routine condor 800A2FD4 SetFortUnitTitle
 * WHAT IT DOES: Writes the name and the number of a unit to the window's texture.
 * HOW: The names stand in a sheet of six lines; the number's two digits go beside the name. While a unit is being hired
 *      the number is the next one of its kind. Without a kind the line is cleared with an empty name.
 * Entry: the kind of unit or -1, its slot or -1 for a name without a number. Exit: nothing.
 */
void SetFortUnitTitle(s16 kind, s16 slot)
{
    u8 digits[2];
    s32 at;
    s32 line;
    s32 row;
    s32 i;
    s32 from;
    s32 place;

    at = 0;
    if (kind == -1) {
        from = 14 * 512;
        for (line = 0; line < 16; line++) {
            for (i = 0; i < 11; i++) {
                fort_text_pixels[at] = SHEET_PART(0x80190040, from)[line][i];
                at++;
            }
        }
        LoadFortTitle();
    } else {
        if (slot == -1) {
            digits[0] = 11;
            digits[1] = 11;
        } else {
            fort_split_number = fort_units[slot].number;
            if (fort_state == FORT_HIRES) {
                fort_split_number = next_fort_unit_numbers[kind];
            }
            fort_digit_count = 0;
            digits[0] = TakeNextFortDigit(10);
            digits[1] = TakeNextFortDigit(1);
            if (digits[0] == NO_DIGIT) {
                digits[0] = 0;
            }
        }
        place = (s16)(kind / 6) * 8;
        line = kind % 6;
        place += (s16)line * 512;
        for (row = 0; row < 16; row++) {
            for (i = 0; i < 8; i++) {
                fort_text_pixels[at] = SHEET_PART(0x80199040, place)[row][i];
                at++;
            }
            fort_text_pixels[at] = SHEET_PART(0x80198080, digits[0])[row][0];
            at++;
            fort_text_pixels[at] = SHEET_PART(0x80198080, digits[1])[row][0];
            at++;
            fort_text_pixels[at] = 0;
            at++;
        }
        LoadFortTitle();
    }
}

/*
 * @routine condor 800A3260 TakeNextFortDigit
 * WHAT IT DOES: Takes the next digit off the number in fort_split_number.
 * HOW: Divides the number by the value of the place and keeps the rest. A leading zero gives 255, a blank, but the last
 *      digit of the number 0 gives 0. fort_digit_count counts the digits that were not blank. The original has this both as a
 *      routine and copied into the routines below.
 * Entry: the value of the place: 1, 10, 100 and so on. Exit: the digit, or 255 for a blank.
 */
__inline__ u8 TakeNextFortDigit(u32 place)
{
    u8 digit;

    if (!fort_split_number) {
        if (!fort_digit_count) {
            if (place != 1) {
                return NO_DIGIT;
            }
            return 0;
        }
        return 0;
    }
    if (!(fort_split_number / place)) {
        if (!fort_digit_count) {
            return NO_DIGIT;
        }
        return 0;
    }
    fort_digit_count++;
    digit = fort_split_number / place;
    fort_split_number -= fort_split_number / place * place;
    return digit;
}

/*
 * @routine condor 800A3304 SetHireMoney
 * WHAT IT DOES: Writes the money that is left and the price of a kind of unit to the hiring window's texture.
 * HOW: Splits both into digits, puts the two letters of the currency behind them and copies the pictures.
 * Entry: the kind's entry in the data file. Exit: fort_price is the price.
 */
void SetHireMoney(FortKind *kind)
{
    u8 digits[9];
    s32 i;

    for (i = 0; i < 512; i++) {
        fort_money_pixels[i] = 0;
    }
    fort_digit_count = 0;
    fort_split_number = fort_money;
    digits[0] = TakeNextFortDigit(1000000);
    digits[1] = TakeNextFortDigit(100000);
    digits[2] = TakeNextFortDigit(10000);
    digits[3] = TakeNextFortDigit(1000);
    digits[4] = TakeNextFortDigit(100);
    digits[5] = TakeNextFortDigit(10);
    digits[6] = TakeNextFortDigit(1);
    digits[7] = 139;
    digits[8] = 140;
    for (i = 0; i < 9; i++) {
        PaintMoneyLetter(digits[i], i + 10, 10);
    }
    fort_price = kind->price;
    fort_split_number = kind->price;
    fort_digit_count = 0;
    digits[0] = TakeNextFortDigit(1000);
    digits[1] = TakeNextFortDigit(100);
    digits[2] = TakeNextFortDigit(10);
    digits[3] = TakeNextFortDigit(1);
    digits[4] = 139;
    digits[5] = 140;
    for (i = 0; i < 6; i++) {
        PaintMoneyLetter(digits[i], i + 123, 10);
    }
    SET_RECT(&fort_picture_area, 992, 192, 20, 32);
    LoadImage(&fort_picture_area, fort_money_pixels);
    DrawSync(0);
}

/*
 * @routine condor 800A3A98 SetHireNumbers
 * WHAT IT DOES: Fills the hiring window for a kind of unit: its picture, health, attack and reach, then the prices.
 * HOW: A table gives the place of the kind's picture in the sheet. A kind that cannot attack shows a dash. The reach is
 *      a dash for none, 1, or from 1 to its value.
 * Entry: the kind. Exit: hire_health_shift and hire_attack_shift are the shifts that bring the numbers of health and attack to the
 *      middle.
 */
void SetHireNumbers(s16 kind)
{
    u8 digits[12];
    u8 places[28] = {
        10, 6, 0, 0, 0, 2, 0, 4, 0, 6, 5, 0, 5, 2, 5, 4, 5, 6, 10, 6, 10, 6, 10, 6, 10, 0, 10, 2
    };
    u16 *data;
    FortKind *values;
    u16 picture;
    s32 i;

    picture = places[kind * 2] * 2 | places[kind * 2 + 1] * 512;
    SET_RECT(&hire_text_area, 960, 192, 64, 32);
    LoadImage(&hire_text_area, (s32 *)0x801A8040 + picture);
    DrawSync(0);
    for (i = 0; i < 512; i++) {
        fort_text_pixels[i] = 0;
    }
    data = (u16 *)FORT_DATA;
    values = (FortKind *)((u8 *)data + *data);
    values += kind;
    fort_split_number = values->health;
    fort_digit_count = 0;
    digits[0] = TakeNextFortDigit(100);
    digits[1] = TakeNextFortDigit(10);
    digits[2] = TakeNextFortDigit(1);
    for (i = 0; i < 3; i++) {
        PaintKindLetter(digits[i], i, 6);
    }
    hire_health_shift = 0;
    fort_split_number = values->attack;
    if (!fort_split_number) {
        digits[0] = NO_DIGIT;
        digits[1] = 14;
        for (i = 0; i < 2; i++) {
            PaintKindLetter(digits[i], i + 96, 6);
        }
        hire_attack_shift = 0;
    } else {
        fort_digit_count = 0;
        digits[0] = TakeNextFortDigit(100);
        digits[1] = TakeNextFortDigit(10);
        digits[2] = TakeNextFortDigit(1);
        for (i = 0; i < 3; i++) {
            PaintKindLetter(digits[i], i + 96, 6);
        }
        hire_attack_shift = 8;
        if (digits[1] != NO_DIGIT) {
            hire_attack_shift = 4;
        }
        if (digits[0] != NO_DIGIT) {
            hire_attack_shift = 0;
        }
    }
    fort_split_number = values->reach;
    if (fort_split_number <= 1) {
        digits[0] = NO_DIGIT;
        digits[1] = NO_DIGIT;
        if (!fort_split_number) {
            digits[2] = 14;
        } else {
            digits[2] = 1;
        }
        for (i = 0; i < 3; i++) {
            PaintKindLetter(digits[i], i + 192, 6);
        }
    } else {
        digits[0] = 1;
        digits[1] = 13;
        digits[2] = fort_split_number;
        for (i = 0; i < 3; i++) {
            PaintKindLetter(digits[i], i + 192, 6);
        }
    }
    SET_RECT(&fort_picture_area, 984, 192, 12, 48);
    LoadImage(&fort_picture_area, fort_text_pixels);
    DrawSync(0);
    SetHireMoney(values);
}

/*
 * @routine condor 800A427C UpdateFortUnitHealth
 * WHAT IT DOES: Writes the health of the chosen unit, its full health and its name to the window's texture.
 * HOW: Ten letters: three blanks, the health, a stroke and the full health.
 * Entry: nothing; chosen_fort_unit is the unit's slot. Exit: nothing.
 */
void UpdateFortUnitHealth(void)
{
    u8 digits[10];
    s32 i;

    digits[0] = NO_DIGIT;
    digits[1] = NO_DIGIT;
    digits[2] = NO_DIGIT;
    fort_digit_count = 0;
    fort_split_number = fort_units[chosen_fort_unit].health;
    digits[3] = TakeNextFortDigit(100);
    digits[4] = TakeNextFortDigit(10);
    digits[5] = TakeNextFortDigit(1);
    digits[6] = 12;
    fort_digit_count = 0;
    fort_split_number = fort_units[chosen_fort_unit].fullHealth;
    digits[7] = TakeNextFortDigit(100);
    digits[8] = TakeNextFortDigit(10);
    digits[9] = TakeNextFortDigit(1);
    for (i = 0; i < 512; i++) {
        fort_text_pixels[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        PaintHealthDigit(digits[i], i);
    }
    SET_RECT(&fort_picture_area, 960, 208, 32, 16);
    LoadImage(&fort_picture_area, fort_text_pixels);
    DrawSync(0);
    SetFortUnitTitle(fort_units[chosen_fort_unit].kind, chosen_fort_unit);
}
