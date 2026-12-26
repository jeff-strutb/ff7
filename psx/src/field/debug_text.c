/* The small text routines of the makers' windows: copying, joining, and numbers as text.
 * Only the American release has them. */
#ifndef JAPAN
#include "ff7.h"

extern const u8 hex_digits[];

/*
 * @us-routine field 800DA334 TextCopyLine
 * WHAT IT DOES: Copies a text.
 * HOW: Letter by letter up to the 0, which is written too.
 * Entry: where it goes, the text. Exit: nothing.
 */
void TextCopyLine(u8 *to, u8 *from)
{
    while (*from != 0) {
        *to++ = *from++;
    }
    *to = 0;
}

/*
 * @us-routine field 800DA368 TextAppend
 * WHAT IT DOES: Puts a text behind another one.
 * HOW: Looks for the end of the first and copies there.
 * Entry: the first text, the second. Exit: nothing.
 */
void TextAppend(u8 *to, u8 *from)
{
    while (*to != 0) {
        to++;
    }
    while (*from != 0) {
        *to++ = *from++;
    }
    *to = 0;
}

/*
 * @us-routine field 800DA3C4 TextLength
 * WHAT IT DOES: Counts the letters of a text. Nothing is known to call it.
 * HOW: Up to the 0.
 * Entry: the text. Exit: the count.
 */
s32 TextLength(u8 *text)
{
    s32 count;

    count = 0;
    while (*text != 0) {
        text++;
        count++;
    }
    return count;
}

/*
 * @us-routine field 800DA3F0 TextCopyBytes
 * WHAT IT DOES: Copies a number of bytes. Nothing is known to call it.
 * HOW: One by one.
 * Entry: where they go, where they come from, how many. Exit: nothing.
 */
void TextCopyBytes(u8 *to, u8 *from, s32 count)
{
    while (--count != -1) {
        *to++ = *from++;
    }
}

/*
 * @us-routine field 800DA424 TextHexDigit
 * WHAT IT DOES: Writes a value as one hexadecimal digit.
 * HOW: Takes the lowest 4 bits.
 * Entry: the value, where the text goes. Exit: nothing.
 */
void TextHexDigit(s32 value, u8 *to)
{
    to[1] = 0;
    to[0] = hex_digits[value & 15];
}

/*
 * @us-routine field 800DA444 TextHexByte
 * WHAT IT DOES: Writes a value as two hexadecimal digits.
 * HOW: Takes the lowest 8 bits.
 * Entry: the value, where the text goes. Exit: nothing.
 */
void TextHexByte(s32 value, u8 *to)
{
    to[2] = 0;
    to[0] = hex_digits[(value & 0xF0) >> 4];
    to[1] = hex_digits[value & 15];
}

/*
 * @us-routine field 800DA480 TextHexWord
 * WHAT IT DOES: Writes a value as four hexadecimal digits.
 * HOW: Takes the lowest 16 bits.
 * Entry: the value, where the text goes. Exit: nothing.
 */
void TextHexWord(s32 value, u8 *to)
{
    to[4] = 0;
    to[0] = hex_digits[(value & 0xF000) >> 12];
    to[1] = hex_digits[(value & 0xF00) >> 8];
    to[2] = hex_digits[(value & 0xF0) >> 4];
    to[3] = hex_digits[value & 15];
}

/*
 * @us-routine field 800DA4FC TextDecimal
 * WHAT IT DOES: Writes a number in decimal digits. Nothing is known to call it.
 * HOW: Divides by 10000 down to 10. Zeros in front are left out.
 * Entry: the number, up to 99999, where the text goes. Exit: nothing.
 */
void TextDecimal(s32 value, u8 *to)
{
    s32 started;
    s32 divisor;
    s32 at;
    s32 digit;

    started = 0;
    divisor = 10000;
    for (at = 0; divisor > 1; divisor = divisor / 10) {
        digit = value / divisor;
        if (started || digit) {
            started = 1;
            to[at] = hex_digits[digit];
            at++;
        }
        value -= digit * divisor;
    }
    to[at] = hex_digits[value];
    to[at + 1] = 0;
}

#endif
