#include "game.h"

/* WHAT IT DOES: fills memory with one byte value.
 * HOW: hand-written assembly in the original (rep stosb).
 * Entry: arg0 = value, arg1 = count of bytes, arg2 = destination.
 * Exit: returns the address after the last byte written. */
/* @draft 0x0069A290 ff7 func_0069A290 */
int func_0069A290(int arg0, int arg1, int arg2)
{
    u8 *dest;
    u32 count;

    dest = (u8 *)arg2;
    for (count = arg1; count; count--) {
        *dest++ = arg0;
    }
    return (int)dest;
}

/* WHAT IT DOES: fills memory with one 16-bit value.
 * HOW: hand-written assembly in the original, word by word for 32 bytes or less.
 * Above that one word is written first if the destination is not on a multiple of four, then
 * two words at a time, then the last word if one is left.
 * Entry: arg0 = value, arg1 = size in bytes, arg2 = destination.
 * Exit: returns the address after the last word written. */
/* @draft 0x0069A2AF ff7 func_0069A2AF */
int func_0069A2AF(int arg0, int arg1, int arg2)
{
    u16 *dest;
    u32 count;
    int bytes;
    int pair;

    dest = (u16 *)arg2;
    bytes = arg1;
    if (bytes > 32) {
        pair = arg0 << 16 | (u16)arg0;
        if ((int)dest & 2) {
            bytes -= 2;
            *dest++ = arg0;
        }
        for (count = (u32)bytes >> 2; count; count--) {
            *(int *)dest = pair;
            dest += 2;
        }
        if (bytes & 2) {
            *dest++ = arg0;
        }
    } else {
        for (count = (u32)bytes >> 1; count; count--) {
            *dest++ = arg0;
        }
    }
    return (int)dest;
}

/* WHAT IT DOES: fills memory with one byte value, two bytes at a time.
 * HOW: hand-written assembly in the original. An odd destination gets one byte
 * first, then come the words, then one more byte if the count left was odd. The tests for zero
 * look at the low 16 bits of the count only (jcxz).
 * Entry: arg0 = value, arg1 = count of bytes, arg2 = destination.
 * Exit: returns the address after the last byte written. Nothing is written if the low 16 bits of
 * the count are 0. */
/* @draft 0x0069A304 ff7 func_0069A304 */
int func_0069A304(int arg0, int arg1, int arg2)
{
    u8 *dest;
    u32 count;
    u32 words;
    u16 pair;

    dest = (u8 *)arg2;
    count = arg1;
    if ((u16)count) {
        pair = (u8)arg0 << 8 | (u8)arg0;
        if ((int)dest & 1) {
            *dest++ = arg0;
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
            *dest++ = arg0;
        }
    }
    return (int)dest;
}

/* WHAT IT DOES: fills a run of 3-byte pixels with one colour.
 * HOW: hand-written assembly in the original. The count is tested after each pixel, so at
 * least one is written.
 * Entry: arg0, arg1, arg2 = the three bytes in memory order, arg3 = count of pixels, arg4 =
 * destination.
 * Exit: returns the address after the last pixel. */
/* @draft 0x0069A347 ff7 func_0069A347 */
int func_0069A347(u8 arg0, u8 arg1, u8 arg2, int arg3, int arg4)
{
    u8 *dest;

    dest = (u8 *)arg4;
    do {
        dest[0] = arg0;
        dest[1] = arg1;
        dest[2] = arg2;
        dest += 3;
    } while (--arg3);
    return (int)dest;
}

/* WHAT IT DOES: fills memory with one 32-bit value.
 * HOW: hand-written assembly in the original (rep stosd).
 * Entry: arg0 = value, arg1 = size in bytes, arg2 = destination.
 * Exit: returns the address after the last value written. Up to three odd bytes are left alone. */
/* @draft 0x0069A378 ff7 func_0069A378 */
int func_0069A378(int arg0, int arg1, int arg2)
{
    int *dest;
    u32 count;

    dest = (int *)arg2;
    for (count = (u32)arg1 >> 2; count; count--) {
        *dest++ = arg0;
    }
    return (int)dest;
}

/* WHAT IT DOES: copies a block of bytes.
 * HOW: hand-written assembly in the original, byte by byte for 32 bytes or less. Above that single
 * bytes bring the destination to a multiple of four, then four bytes go at a time, then the rest.
 * Entry: arg0 = size in bytes, arg1 = destination, arg2 = source.
 * Exit: the bytes are copied, first to last. */
/* @draft 0x0069A39A ff7 func_0069A39A */
void func_0069A39A(int arg0, int arg1, int arg2)
{
    u8 *dest;
    u8 *source;
    int bytes;
    u32 count;

    bytes = arg0;
    dest = (u8 *)arg1;
    source = (u8 *)arg2;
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

/* WHAT IT DOES: copies a block of 16-bit words.
 * HOW: hand-written assembly in the original, word by word for 32 bytes or less. Above that
 * one word goes first if the destination is not on a multiple of four, then two words at a time,
 * then the last word if one is left.
 * Entry: arg0 = size in bytes, arg1 = destination, arg2 = source.
 * Exit: the words are copied, first to last. */
/* @draft 0x0069A3D7 ff7 func_0069A3D7 */
void func_0069A3D7(int arg0, int arg1, int arg2)
{
    u16 *dest;
    u16 *source;
    int bytes;
    u32 count;

    bytes = arg0;
    dest = (u16 *)arg1;
    source = (u16 *)arg2;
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

/* WHAT IT DOES: copies a block of 32-bit values, its size given in bytes.
 * HOW: hand-written assembly in the original (rep movsd).
 * Entry: arg0 = size in bytes, arg1 = destination, arg2 = source.
 * Exit: the values are copied, first to last. */
/* @draft 0x0069A413 ff7 func_0069A413 */
void func_0069A413(int arg0, int arg1, int arg2)
{
    int *dest;
    int *source;
    u32 count;

    dest = (int *)arg1;
    source = (int *)arg2;
    for (count = (u32)arg0 >> 2; count; count--) {
        *dest++ = *source++;
    }
}

/* WHAT IT DOES: copies a number of 32-bit values.
 * HOW: hand-written assembly in the original (rep movsd).
 * Entry: arg0 = count of values, arg1 = destination, arg2 = source.
 * Exit: the values are copied, first to last. */
/* @draft 0x0069A42C ff7 func_0069A42C */
void func_0069A42C(int arg0, int arg1, int arg2)
{
    int *dest;
    int *source;
    u32 count;

    dest = (int *)arg1;
    source = (int *)arg2;
    for (count = arg0; count; count--) {
        *dest++ = *source++;
    }
}

/* WHAT IT DOES: fills a rectangle of an image with one byte value.
 * HOW: hand-written assembly in the original, one row after the other. The rows are
 * counted after each one, so at least one is written.
 * Entry: arg0 = value, arg1 = width in bytes, arg2 = rows, arg3 = bytes from the end of one row to
 * the start of the next, arg4 = destination.
 * Exit: returns the address the next row would have. */
/* @draft 0x0069A442 ff7 func_0069A442 */
int func_0069A442(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    u8 *dest;
    u32 count;

    dest = (u8 *)arg4;
    do {
        for (count = arg1; count; count--) {
            *dest++ = arg0;
        }
        dest = (u8 *)((int)dest + arg3);
    } while (--arg2);
    return (int)dest;
}

/* WHAT IT DOES: fills a rectangle of an image with one 16-bit value.
 * HOW: hand-written assembly in the original, one row after the other. The rows are
 * counted after each one, so at least one is written.
 * Entry: arg0 = value, arg1 = width in bytes, arg2 = rows, arg3 = bytes from the end of one row to
 * the start of the next, arg4 = destination.
 * Exit: returns the address the next row would have. */
/* @draft 0x0069A46E ff7 func_0069A46E */
int func_0069A46E(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    u16 *dest;
    u32 count;

    dest = (u16 *)arg4;
    do {
        for (count = (u32)arg1 >> 1; count; count--) {
            *dest++ = arg0;
        }
        dest = (u16 *)((int)dest + arg3);
    } while (--arg2);
    return (int)dest;
}

/* WHAT IT DOES: fills a rectangle of an image of 3-byte pixels with one colour.
 * HOW: hand-written assembly in the original. Pixels and rows are
 * counted after each one, so at least one of each is written.
 * Entry: arg0, arg1, arg2 = the three bytes in memory order, arg3 = width in pixels, arg4 = rows,
 * arg5 = bytes from the end of one row to the start of the next, arg6 = destination.
 * Exit: returns the address the next row would have. */
/* @draft 0x0069A49D ff7 func_0069A49D */
int func_0069A49D(u8 arg0, u8 arg1, u8 arg2, int arg3, int arg4, int arg5, int arg6)
{
    u8 *dest;
    int count;

    dest = (u8 *)arg6;
    do {
        count = arg3;
        do {
            dest[0] = arg0;
            dest[1] = arg1;
            dest[2] = arg2;
            dest += 3;
        } while (--count);
        dest += arg5;
    } while (--arg4);
    return (int)dest;
}

/* WHAT IT DOES: fills a rectangle of an image with one 32-bit value.
 * HOW: hand-written assembly in the original, one row after the other. The rows are
 * counted after each one, so at least one is written.
 * Entry: arg0 = value, arg1 = width in bytes, arg2 = rows, arg3 = bytes from the end of one row to
 * the start of the next, arg4 = destination.
 * Exit: returns the address the next row would have. */
/* @draft 0x0069A4DF ff7 func_0069A4DF */
int func_0069A4DF(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int *dest;
    u32 count;

    dest = (int *)arg4;
    do {
        for (count = (u32)arg1 >> 2; count; count--) {
            *dest++ = arg0;
        }
        dest = (int *)((int)dest + arg3);
    } while (--arg2);
    return (int)dest;
}

/* WHAT IT DOES: copies a rectangle from one image to another, byte by byte.
 * HOW: hand-written assembly in the original, one row after the other. The rows are
 * counted after each one, so at least one is copied.
 * Entry: arg0 = width in bytes, arg1 = rows, arg2 = bytes from the end of one source row to the
 * start of the next, arg3 = the same for the destination, arg4 = source, arg5 = destination.
 * Exit: returns the source address the next row would have. */
/* @draft 0x0069A50E ff7 func_0069A50E */
int func_0069A50E(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    u8 *source;
    u8 *dest;
    u32 count;

    source = (u8 *)arg4;
    dest = (u8 *)arg5;
    do {
        for (count = arg0; count; count--) {
            *dest++ = *source++;
        }
        source = (u8 *)((int)source + arg2);
        dest = (u8 *)((int)dest + arg3);
    } while (--arg1);
    return (int)source;
}

/* WHAT IT DOES: copies a rectangle from one image to another, two bytes at a time.
 * HOW: hand-written assembly in the original, one row after the other. The rows are
 * counted after each one, so at least one is copied.
 * Entry: arg0 = width in bytes, arg1 = rows, arg2 = bytes from the end of one source row to the
 * start of the next, arg3 = the same for the destination, arg4 = source, arg5 = destination.
 * Exit: returns the source address the next row would have. */
/* @draft 0x0069A543 ff7 func_0069A543 */
int func_0069A543(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    u16 *source;
    u16 *dest;
    u32 count;

    source = (u16 *)arg4;
    dest = (u16 *)arg5;
    do {
        for (count = (u32)arg0 >> 1; count; count--) {
            *dest++ = *source++;
        }
        source = (u16 *)((int)source + arg2);
        dest = (u16 *)((int)dest + arg3);
    } while (--arg1);
    return (int)source;
}

/* WHAT IT DOES: copies a rectangle from one image to another, four bytes at a time.
 * HOW: hand-written assembly in the original, one row after the other. The rows are
 * counted after each one, so at least one is copied.
 * Entry: arg0 = width in bytes, arg1 = rows, arg2 = bytes from the end of one source row to the
 * start of the next, arg3 = the same for the destination, arg4 = source, arg5 = destination.
 * Exit: returns the source address the next row would have. */
/* @draft 0x0069A57B ff7 func_0069A57B */
int func_0069A57B(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    int *source;
    int *dest;
    u32 count;

    source = (int *)arg4;
    dest = (int *)arg5;
    do {
        for (count = (u32)arg0 >> 2; count; count--) {
            *dest++ = *source++;
        }
        source = (int *)((int)source + arg2);
        dest = (int *)((int)dest + arg3);
    } while (--arg1);
    return (int)source;
}

/* WHAT IT DOES: multiplies a number by three.
 * HOW: hand-written assembly in the original (one lea).
 * Entry: arg0 = the number.
 * Exit: returns the product. */
/* @draft 0x0069A5B3 ff7 func_0069A5B3 */
int func_0069A5B3(int arg0)
{
    int local_4i;

    local_4i = arg0 * 3;
    return local_4i;
}

/* WHAT IT DOES: spreads one byte value for a 32-bit fill.
 * HOW: hand-written assembly in the original. The second byte becomes a copy of the first, then
 * the whole is joined with itself 16 bits higher.
 * Entry: arg0 = the value, meant to be 0 to 255.
 * Exit: returns four copies of the byte. Bits 16 and up of arg0, if any, stay in the high half. */
/* @draft 0x0069A5CD ff7 func_0069A5CD */
int func_0069A5CD(int arg0)
{
    int value;

    value = (arg0 & ~0xff00) | (arg0 & 0xff) << 8;
    return value << 16 | value;
}

/* WHAT IT DOES: spreads one 16-bit value for a 32-bit fill.
 * HOW: hand-written assembly in the original. The value is joined with itself 16 bits higher.
 * Entry: arg0 = the value, meant to be 0 to 0xffff.
 * Exit: returns two copies of the word. Bits 16 and up of arg0, if any, stay in the high half. */
/* @draft 0x0069A5ED ff7 func_0069A5ED */
int func_0069A5ED(int arg0)
{
    int local_4i;

    local_4i = arg0 << 16 | arg0;
    return local_4i;
}
