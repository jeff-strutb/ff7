/* Numbers as text, and texts of the field used as names. */
#include "ff7.h"
#include "message_windows.h"

/*
 * @routine field 800D775C NumberToFieldText
 * WHAT IT DOES: Writes a number in decimal digits.
 * HOW: Divides by 10000 down to 10. Zeros in front are left out.
 * Entry: the number, where the letters go. Exit: they end with 255.
 */
void NumberToFieldText(u16 value, u8 *to)
{
    s32 started;
    s16 divisor;
    s16 at;
    s16 digit;

    started = 0;
    divisor = 10000;
    for (at = 0; divisor > 1; divisor = divisor / 10) {
        digit = value / divisor;
        if (started || digit) {
            started = 1;
            to[at] = number_letters[digit];
            at++;
        }
        value -= digit * divisor;
    }
    to[at] = number_letters[value];
    to[at + 1] = END;
}

/*
 * @routine field 800D785C NumberToPaddedFieldText
 * WHAT IT DOES: Writes a number in five places.
 * HOW: As NumberToFieldText, with a space for each zero in front.
 * Entry: the number, where the letters go. Exit: they end with 255.
 */
void NumberToPaddedFieldText(u16 value, u8 *to)
{
    s32 started;
    s16 divisor;
    s16 at;
    s16 digit;

    started = 0;
    divisor = 10000;
    for (at = 0; divisor > 1; divisor = divisor / 10) {
        digit = value / divisor;
        if (started || digit) {
            started = 1;
            to[at] = number_letters[digit];
            at++;
        } else {
            to[at] = SPACE;
            at++;
        }
        value -= digit * divisor;
    }
    to[at] = number_letters[value];
    to[at + 1] = END;
}

/*
 * @routine field 800D7970 NumberToHexFieldText
 * WHAT IT DOES: Writes a number in hexadecimal digits.
 * HOW: As NumberToFieldText, dividing by 4096 down to 16.
 * Entry: the number, where the letters go. Exit: they end with 255.
 */
void NumberToHexFieldText(u16 value, u8 *to)
{
    s32 started;
    s16 divisor;
    s16 at;
    s16 digit;

    started = 0;
    divisor = 0x1000;
    for (at = 0; divisor > 1; divisor = divisor / 16) {
        digit = value / divisor;
        if (started || digit) {
            started = 1;
            to[at] = number_letters[digit];
            at++;
        }
        value -= digit * divisor;
    }
    to[at] = number_letters[value];
    to[at + 1] = END;
}

/*
 * @routine field 800D7A58 SetMapName
 * WHAT IT DOES: Makes a text of the field the name of the place, which the menu shows.
 * HOW: Copies up to 23 letters and puts names in for their codes. Codes from FA to FE are copied with the
 *      letter after them. E2 to E4 stand for two letters, but not in the Japanese release.
 * Entry: the text's number. Exit: 1, or 0 when the field has no texts.
 */
s32 SetMapName(s16 number)
{
    u8 *text;
    s16 letter;
    s16 count;
    u8 *name;
    s16 character;

    if (!field_texts) {
        ScriptErrorShow("No mes data!");
        return 0;
    }
    text = field_texts;
    text += field_texts[number * 2 + 2];
    text += field_texts[number * 2 + 3] << 8;
    letter = 0;
    count = 0;
    while (count < 23) {
        switch (*text) {
        case 0xFF:
            goto done;
#ifndef JAPAN
        case 0xE2:
            text++;
            mapName[count] = 12;
            count++;
            mapName[count] = 0;
            count++;
            break;
        case 0xE3:
            text++;
            mapName[count] = 14;
            count++;
            mapName[count] = 2;
            count++;
            break;
        case 0xE4:
            text++;
            mapName[count] = 169;
            count++;
            mapName[count] = 2;
            count++;
            break;
#endif
        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xF0:
        case 0xF1:
        case 0xF2:
            character = *text - FIRST_NAME;
            name = GetCharacterName(character);
            if (name[letter] == END || letter >= NAME_LENGTH) {
                text++;
                letter = 0;
            } else {
                mapName[count] = name[letter];
                letter++;
                count++;
            }
            break;
        case 0xFA:
        case 0xFB:
        case 0xFC:
        case 0xFD:
        case 0xFE:
            mapName[count] = *text;
            text++;
            count++;
        default:
            mapName[count] = *text;
            text++;
            count++;
        }
    }
done:
    mapName[count] = END;
    return 1;
}

/*
 * @routine field 800D7C98 SetCharacterNameFromText
 * WHAT IT DOES: Makes a text of the field the name of a character.
 * HOW: Copies every letter; the end is only marked when there is room for it.
 * Entry: the character, the text's number. Exit: nothing.
 */
void SetCharacterNameFromText(s16 character, s16 number)
{
    u8 *text;
    s16 count;
    u8 *name;

    if (!field_texts) {
        ScriptErrorShow("No mes data!");
        return;
    }
    text = field_texts;
    text += field_texts[number * 2 + 2];
    text += field_texts[number * 2 + 3] << 8;
    count = 0;
    name = GetCharacterName(character);
    while (*text != END) {
        *name = *text;
        name++;
        text++;
        count++;
    }
    if (count < NAME_LENGTH) {
        *name = END;
    }
}
