#include "game.h"

/* WHAT IT DOES: Fills memory with one byte value.
 * HOW: Hand-written assembly in the original (rep stosb).
 * Entry: value, count of bytes, destination.
 * Exit: returns the address after the last byte written. */
/* @behaves 0x0069A290 ff7 FillBytes */
int FillBytes(int fillValue, int byteTotal, int target)
{
    u8 *dest;
    u32 count;

    dest = (u8 *)target;
    for (count = byteTotal; count; count--) {
        *dest++ = fillValue;
    }
    return (int)dest;
}

/* WHAT IT DOES: Fills memory with one 16-bit value.
 * HOW: Hand-written assembly in the original, word by word for 32 bytes or less. Above that one
 *      word is written first if the destination is not on a multiple of four, then two words at
 *      a time, then the last word if one is left.
 * Entry: value, size in bytes, destination.
 * Exit: returns the address after the last word written. */
/* @behaves 0x0069A2AF ff7 FillWords */
int FillWords(int fillValue, int byteTotal, int target)
{
    u16 *dest;
    u32 count;
    int bytes;
    int pair;

    dest = (u16 *)target;
    bytes = byteTotal;
    if (bytes > 32) {
        pair = fillValue << 16 | (u16)fillValue;
        if ((int)dest & 2) {
            bytes -= 2;
            *dest++ = fillValue;
        }
        for (count = (u32)bytes >> 2; count; count--) {
            *(int *)dest = pair;
            dest += 2;
        }
        if (bytes & 2) {
            *dest++ = fillValue;
        }
    } else {
        for (count = (u32)bytes >> 1; count; count--) {
            *dest++ = fillValue;
        }
    }
    return (int)dest;
}

/* WHAT IT DOES: Fills memory with one byte value, two bytes at a time.
 * HOW: Hand-written assembly in the original. An odd destination gets one byte first, then come
 *      the words, then one more byte if the count left was odd. The tests for zero look at the
 *      low 16 bits of the count only (jcxz).
 * Entry: value, count of bytes, destination.
 * Exit: returns the address after the last byte written. Nothing is written if the low 16 bits
 *        of the count are 0. */
/* @behaves 0x0069A304 ff7 FillBytesByPairs */
int FillBytesByPairs(int fillValue, int byteTotal, int target)
{
    u8 *dest;
    u32 count;
    u32 words;
    u16 pair;

    dest = (u8 *)target;
    count = byteTotal;
    if ((u16)count) {
        pair = (u8)fillValue << 8 | (u8)fillValue;
        if ((int)dest & 1) {
            *dest++ = fillValue;
            count--;
        }
        words = count >> 1;
        if ((u16)words) {
            for (; words; words--) {
                *(u16 *)dest = pair;
                dest += 2;
            }
        }
        if (count & 1) {
            *dest++ = fillValue;
        }
    }
    return (int)dest;
}

/* WHAT IT DOES: Fills a run of 3-byte pixels with one colour.
 * HOW: Hand-written assembly in the original. The count is tested after each pixel, so at least
 *      one is written.
 * Entry: the three bytes in memory order, count of pixels, destination.
 * Exit: returns the address after the last pixel. */
/* @behaves 0x0069A347 ff7 FillPixels24 */
int FillPixels24(u8 firstByte, u8 secondByte, u8 thirdByte, int pixelTotal, int target)
{
    u8 *dest;

    dest = (u8 *)target;
    do {
        dest[0] = firstByte;
        dest[1] = secondByte;
        dest[2] = thirdByte;
        dest += 3;
    } while (--pixelTotal);
    return (int)dest;
}

/* WHAT IT DOES: Fills memory with one 32-bit value.
 * HOW: Hand-written assembly in the original (rep stosd).
 * Entry: value, size in bytes, destination.
 * Exit: returns the address after the last value written. Up to three odd bytes are left alone. */
/* @behaves 0x0069A378 ff7 FillLongs */
int FillLongs(int fillValue, int byteTotal, int target)
{
    int *dest;
    u32 count;

    dest = (int *)target;
    for (count = (u32)byteTotal >> 2; count; count--) {
        *dest++ = fillValue;
    }
    return (int)dest;
}

/* WHAT IT DOES: Copies a block of bytes.
 * HOW: Hand-written assembly in the original, byte by byte for 32 bytes or less. Above that
 *      single bytes bring the destination to a multiple of four, then four bytes go at a time,
 *      then the rest.
 * Entry: size in bytes, destination, source.
 * Exit: the bytes are copied, first to last. */
/* @behaves 0x0069A39A ff7 CopyBytes */
void CopyBytes(int byteTotal, int copyTo, int copyFrom)
{
    u8 *dest;
    u8 *source;
    int bytes;
    u32 count;

    bytes = byteTotal;
    dest = (u8 *)copyTo;
    source = (u8 *)copyFrom;
    count = bytes;
    if (bytes > 32) {
        if ((int)dest & 3) {
            count = 4 - ((int)dest & 3);
            bytes -= count;
            for (; count; count--) {
                *dest++ = *source++;
            }
        }
        for (count = (u32)bytes >> 2; count; count--) {
            *(int *)dest = *(int *)source;
            dest += 4;
            source += 4;
        }
        count = bytes & 3;
    }
    for (; count; count--) {
        *dest++ = *source++;
    }
}

/* WHAT IT DOES: Copies a block of 16-bit words.
 * HOW: Hand-written assembly in the original, word by word for 32 bytes or less. Above that one
 *      word goes first if the destination is not on a multiple of four, then two words at a
 *      time, then the last word if one is left.
 * Entry: size in bytes, destination, source.
 * Exit: the words are copied, first to last. */
/* @behaves 0x0069A3D7 ff7 CopyShortWords */
void CopyShortWords(int byteTotal, int copyTo, int copyFrom)
{
    u16 *dest;
    u16 *source;
    int bytes;
    u32 count;

    bytes = byteTotal;
    dest = (u16 *)copyTo;
    source = (u16 *)copyFrom;
    if (bytes > 32) {
        if ((int)dest & 2) {
            bytes -= 2;
            *dest++ = *source++;
        }
        for (count = (u32)bytes >> 2; count; count--) {
            *(int *)dest = *(int *)source;
            dest += 2;
            source += 2;
        }
        if (bytes & 2) {
            *dest = *source;
        }
    } else {
        for (count = (u32)bytes >> 1; count; count--) {
            *dest++ = *source++;
        }
    }
}

/* WHAT IT DOES: Copies a block of 32-bit values, its size given in bytes.
 * HOW: Hand-written assembly in the original (rep movsd).
 * Entry: size in bytes, destination, source.
 * Exit: the values are copied, first to last. */
/* @behaves 0x0069A413 ff7 CopyLongs */
void CopyLongs(int byteTotal, int copyTo, int copyFrom)
{
    int *dest;
    int *source;
    u32 count;

    dest = (int *)copyTo;
    source = (int *)copyFrom;
    for (count = (u32)byteTotal >> 2; count; count--) {
        *dest++ = *source++;
    }
}

/* WHAT IT DOES: Copies a number of 32-bit values.
 * HOW: Hand-written assembly in the original (rep movsd).
 * Entry: count of values, destination, source.
 * Exit: the values are copied, first to last. */
/* @behaves 0x0069A42C ff7 CopyLongsByCount */
void CopyLongsByCount(int valueTotal, int copyTo, int copyFrom)
{
    int *dest;
    int *source;
    u32 count;

    dest = (int *)copyTo;
    source = (int *)copyFrom;
    for (count = valueTotal; count; count--) {
        *dest++ = *source++;
    }
}

/* WHAT IT DOES: Fills a rectangle of an image with one byte value.
 * HOW: Hand-written assembly in the original, one row after the other. The rows are counted
 *      after each one, so at least one is written.
 * Entry: value, width in bytes, rows, bytes from the end of one row to the start of the next,
 *        destination.
 * Exit: returns the address the next row would have. */
/* @behaves 0x0069A442 ff7 FillRectBytes */
int FillRectBytes(int fillValue, int rowBytes, int rowTotal, int rowGap, int target)
{
    u8 *dest;
    u32 count;

    dest = (u8 *)target;
    do {
        for (count = rowBytes; count; count--) {
            *dest++ = fillValue;
        }
        dest = (u8 *)((int)dest + rowGap);
    } while (--rowTotal);
    return (int)dest;
}

/* WHAT IT DOES: Fills a rectangle of an image with one 16-bit value.
 * HOW: Hand-written assembly in the original, one row after the other. The rows are counted
 *      after each one, so at least one is written.
 * Entry: value, width in bytes, rows, bytes from the end of one row to the start of the next,
 *        destination.
 * Exit: returns the address the next row would have. */
/* @behaves 0x0069A46E ff7 FillRectWords */
int FillRectWords(int fillValue, int rowBytes, int rowTotal, int rowGap, int target)
{
    u16 *dest;
    u32 count;

    dest = (u16 *)target;
    do {
        for (count = (u32)rowBytes >> 1; count; count--) {
            *dest++ = fillValue;
        }
        dest = (u16 *)((int)dest + rowGap);
    } while (--rowTotal);
    return (int)dest;
}

/* WHAT IT DOES: Fills a rectangle of an image of 3-byte pixels with one colour.
 * HOW: Hand-written assembly in the original. Pixels and rows are counted after each one, so at
 *      least one of each is written.
 * Entry: the three bytes in memory order, width in pixels, rows, bytes from the end of one row
 *        to the start of the next, destination.
 * Exit: returns the address the next row would have. */
/* @behaves 0x0069A49D ff7 FillRectPixels24 */
int FillRectPixels24(u8 firstByte, u8 secondByte, u8 thirdByte, int pixelsPerRow, int rowTotal, int rowGap, int target)
{
    u8 *dest;
    int count;

    dest = (u8 *)target;
    do {
        count = pixelsPerRow;
        do {
            dest[0] = firstByte;
            dest[1] = secondByte;
            dest[2] = thirdByte;
            dest += 3;
        } while (--count);
        dest += rowGap;
    } while (--rowTotal);
    return (int)dest;
}

/* WHAT IT DOES: Fills a rectangle of an image with one 32-bit value.
 * HOW: Hand-written assembly in the original, one row after the other. The rows are counted
 *      after each one, so at least one is written.
 * Entry: value, width in bytes, rows, bytes from the end of one row to the start of the next,
 *        destination.
 * Exit: returns the address the next row would have. */
/* @behaves 0x0069A4DF ff7 FillRectLongs */
int FillRectLongs(int fillValue, int rowBytes, int rowTotal, int rowGap, int target)
{
    int *dest;
    u32 count;

    dest = (int *)target;
    do {
        for (count = (u32)rowBytes >> 2; count; count--) {
            *dest++ = fillValue;
        }
        dest = (int *)((int)dest + rowGap);
    } while (--rowTotal);
    return (int)dest;
}

/* WHAT IT DOES: Copies a rectangle from one image to another, byte by byte.
 * HOW: Hand-written assembly in the original, one row after the other. The rows are counted
 *      after each one, so at least one is copied.
 * Entry: width in bytes, rows, bytes from the end of one source row to the start of the next,
 *        the same for the destination, source, destination.
 * Exit: returns the source address the next row would have. */
/* @behaves 0x0069A50E ff7 CopyRectBytes */
int CopyRectBytes(int rowBytes, int rowTotal, int sourceGap, int targetGap, int copyFrom, int copyTo)
{
    u8 *source;
    u8 *dest;
    u32 count;

    source = (u8 *)copyFrom;
    dest = (u8 *)copyTo;
    do {
        for (count = rowBytes; count; count--) {
            *dest++ = *source++;
        }
        source = (u8 *)((int)source + sourceGap);
        dest = (u8 *)((int)dest + targetGap);
    } while (--rowTotal);
    return (int)source;
}

/* WHAT IT DOES: Copies a rectangle from one image to another, two bytes at a time.
 * HOW: Hand-written assembly in the original, one row after the other. The rows are counted
 *      after each one, so at least one is copied.
 * Entry: width in bytes, rows, bytes from the end of one source row to the start of the next,
 *        the same for the destination, source, destination.
 * Exit: returns the source address the next row would have. */
/* @behaves 0x0069A543 ff7 CopyRectWords */
int CopyRectWords(int rowBytes, int rowTotal, int sourceGap, int targetGap, int copyFrom, int copyTo)
{
    u16 *source;
    u16 *dest;
    u32 count;

    source = (u16 *)copyFrom;
    dest = (u16 *)copyTo;
    do {
        for (count = (u32)rowBytes >> 1; count; count--) {
            *dest++ = *source++;
        }
        source = (u16 *)((int)source + sourceGap);
        dest = (u16 *)((int)dest + targetGap);
    } while (--rowTotal);
    return (int)source;
}

/* WHAT IT DOES: Copies a rectangle from one image to another, four bytes at a time.
 * HOW: Hand-written assembly in the original, one row after the other. The rows are counted
 *      after each one, so at least one is copied.
 * Entry: width in bytes, rows, bytes from the end of one source row to the start of the next,
 *        the same for the destination, source, destination.
 * Exit: returns the source address the next row would have. */
/* @behaves 0x0069A57B ff7 CopyRectLongs */
int CopyRectLongs(int rowBytes, int rowTotal, int sourceGap, int targetGap, int copyFrom, int copyTo)
{
    int *source;
    int *dest;
    u32 count;

    source = (int *)copyFrom;
    dest = (int *)copyTo;
    do {
        for (count = (u32)rowBytes >> 2; count; count--) {
            *dest++ = *source++;
        }
        source = (int *)((int)source + sourceGap);
        dest = (int *)((int)dest + targetGap);
    } while (--rowTotal);
    return (int)source;
}

/* WHAT IT DOES: Multiplies a number by three.
 * HOW: Hand-written assembly in the original (one lea).
 * Entry: the number.
 * Exit: returns the product. */
/* @behaves 0x0069A5B3 ff7 MultiplyByThree */
int MultiplyByThree(int number)
{
    int product;

    product = number * 3;
    return product;
}

/* WHAT IT DOES: Spreads one byte value for a 32-bit fill.
 * HOW: Hand-written assembly in the original. The second byte becomes a copy of the first, then
 *      the whole is joined with itself 16 bits higher.
 * Entry: the value, meant to be 0 to 255.
 * Exit: returns four copies of the byte. Bits 16 and up of the value, if any, stay in the high
 *        half. */
/* @behaves 0x0069A5CD ff7 SpreadByteToLong */
int SpreadByteToLong(int byteValue)
{
    int value;

    value = (byteValue & ~0xff00) | (byteValue & 0xff) << 8;
    return value << 16 | value;
}

/* WHAT IT DOES: Spreads one 16-bit value for a 32-bit fill.
 * HOW: Hand-written assembly in the original. The value is joined with itself 16 bits higher.
 * Entry: the value, meant to be 0 to 0xffff.
 * Exit: returns two copies of the word. Bits 16 and up of the value, if any, stay in the high
 *        half. */
/* @behaves 0x0069A5ED ff7 SpreadWordToLong */
int SpreadWordToLong(int wordValue)
{
    int pair;

    pair = wordValue << 16 | wordValue;
    return pair;
}
