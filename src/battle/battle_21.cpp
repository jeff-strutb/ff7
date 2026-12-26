#include "game.h"

/* WHAT IT DOES: Copies memory four bytes at a time.
 * HOW: One to three bytes at the end that do not fill a word are left out.
 * Entry: where to, where from, the number of bytes.
 * Exit: nothing. */
/* @implements 0x005C7F70 ff7 CopyWords */
void CopyWords(int *target, int *source, int byteCount)
{
    int index;

    byteCount >>= 2;
    for (index = 0; index < byteCount; index++) {
        target[index] = source[index];
    }
}

/* WHAT IT DOES: Gives the place of the highest bit that is set.
 * HOW: Shifts the value to the right until nothing is left.
 * Entry: the value.
 * Exit: the place; also 0 when no bit is set. */
/* @implements 0x005C7FB1 ff7 GetHighestBit */
int GetHighestBit(u32 bits)
{
    int place;

    place = 0;
    for (place = 0; 1; place++) {
        bits >>= 1;
        if (!bits) {
            break;
        }
    }
    return place;
}

/* WHAT IT DOES: Counts the bits that are set, for instance how many targets a mask has.
 * HOW: Looks at one bit after the other.
 * Entry: the value.
 * Exit: the number of bits. */
/* @implements 0x005C7FF0 ff7 CountBits */
int CountBits(u32 bits)
{
    int count;

    count = 0;
    while (bits) {
        if (bits & 1) {
            count++;
        }
        bits >>= 1;
    }
    return count;
}

/* WHAT IT DOES: Picks one of the set bits at random, for instance one target out of several.
 * HOW: Draws a number below the count of bits and goes to that bit.
 * Entry: the mask.
 * Exit: a mask with this one bit, or 0 when there is none. */
/* @implements 0x005C8025 ff7 PickRandomBit */
int PickRandomBit(int mask)
{
    int toSkip;
    int bit;

    bit = 0;
    toSkip = CountBits(mask);
    if (toSkip) {
        toSkip = BattleRandomByte() * toSkip >> 8;
        for (bit = 1; bit; bit *= 2) {
            if (mask & bit && (--toSkip) < 0) {
                break;
            }
        }
    }
    return bit;
}

/* WHAT IT DOES: Adds or subtracts a value and keeps the result in its limits.
 * HOW: Notices when the sum or the difference runs over. The lower limit is 0.
 * Entry: the value, the change, the upper limit, 1 to add or 0 to subtract.
 * Exit: the new value. */
/* @implements 0x005C8096 ff7 AddOrSubtractClamped */
int AddOrSubtractClamped(u32 value, int change, u32 limit, int isAdding)
{
    u32 oldValue;

    oldValue = value;
    if (isAdding) {
        value += change;
        if (value < oldValue) {
            value = limit;
        }
        if (value > limit) {
            value = limit;
        }
    } else {
        value -= change;
        if (value > oldValue) {
            value = 0;
        }
    }
    return value;
}
