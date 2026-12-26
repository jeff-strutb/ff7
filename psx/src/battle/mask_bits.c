/* Counting the bits of a mask and choosing one of them. */
#include "ff7.h"

extern u8 AiRandomByte(void);
extern s32 CountMaskBits(u16 mask);

/*
 * @routine battle 800B3000 CountMaskBits
 * WHAT IT DOES: Counts the bits set in a mask of 16 bits.
 * HOW: Shifts the mask down until nothing is left.
 * Entry: the mask. Exit: the number of bits.
 */
s32 CountMaskBits(u16 mask)
{
    s32 count;

    count = 0;
    while (mask) {
        if (mask & 1) {
            count++;
        }
        mask >>= 1;
    }
    return count;
}

/*
 * @routine battle 800B3030 PickRandomMaskBit
 * WHAT IT DOES: Keeps one bit of a mask, chosen at random.
 * HOW: Takes a random byte modulo the number of bits and walks up to that bit.
 * Entry: the mask. Exit: the mask with one bit, or 0 when the mask is empty.
 */
u16 PickRandomMaskBit(u16 mask)
{
    s32 steps;
    u16 bit;

    bit = 0;
    steps = CountMaskBits(mask);
    if (steps) {
        steps = AiRandomByte() % steps;
        for (bit = 1; bit; bit <<= 1) {
            if (mask & bit) {
                if (--steps < 0) {
                    break;
                }
            }
        }
    }
    return bit;
}
