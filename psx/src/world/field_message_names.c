/* The same code as field/message_names.c, with the addresses of world (tools/clone.py). */
#include "ff7.h"
#ifndef SHARED
#define SHARED
#endif
#define END 0xFF
extern u8 digit_letters[];
void WriteWorldNumber(u16 value, u8 *to);
void WriteWorldNumberBaseSixteen(u16 value, u8 *to);
#ifdef JAPAN
#define NAME_LENGTH 6
#define SPACE 63
#define UNKNOWN_LETTER 0xD2
#else
#define NAME_LENGTH 9
#define SPACE 0
#define UNKNOWN_LETTER 169
#endif
extern u8 *message_texts;
u8 *GetCharacterName(s32 character);
void ReportWorldWindowError(u8 *message);

/*
 * @routine world 800BB350 WriteWorldNumber
 * WHAT IT DOES: Writes a number in decimal digits.
 * HOW: Divides by 10000 down to 10. Zeros in front are left out.
 * Entry: the number, where the letters go. Exit: they end with 255.
 */
void WriteWorldNumber(u16 value, u8 *to)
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
            to[at] = digit_letters[digit];
            at++;
        }
        value -= digit * divisor;
    }
    to[at] = digit_letters[value];
    to[at + 1] = END;
}

/*
 * @routine world 800BB568 WriteWorldNumberBaseSixteen
 * WHAT IT DOES: Writes a number in hexadecimal digits.
 * HOW: As WriteWorldNumber, dividing by 4096 down to 16.
 * Entry: the number, where the letters go. Exit: they end with 255.
 */
void WriteWorldNumberBaseSixteen(u16 value, u8 *to)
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
            to[at] = digit_letters[digit];
            at++;
        }
        value -= digit * divisor;
    }
    to[at] = digit_letters[value];
    to[at + 1] = END;
}

/*
 * @routine world 800BB7DC SetCharacterNameFromWorldText
 * WHAT IT DOES: Makes a text of the map the name of a character.
 * HOW: Copies every letter; the end is only marked when there is room for it.
 * Entry: the character, the text's number. Exit: nothing.
 */
void SetCharacterNameFromWorldText(s16 character, s16 number)
{
    u8 *text;
    s16 count;
    u8 *name;

    if (!message_texts) {
        ReportWorldWindowError("No mes data!");
        return;
    }
    text = message_texts;
    text += message_texts[number * 2 + 2];
    text += message_texts[number * 2 + 3] << 8;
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
