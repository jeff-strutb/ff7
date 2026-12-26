#include "game.h"

/* WHAT IT DOES: Gives a random number from 0 to 255.
 * HOW: Takes it from the battle's own random numbers.
 * Entry: none.
 * Exit: the number. */
/* @implements 0x005D1880 ff7 AiRandomByte */
u8 AiRandomByte(void)
{
    return BattleRandomByte();
}

/* WHAT IT DOES: Gives the random number that battle scripts use.
 * HOW: Takes a random number from 0 to 65535 from the battle's own.
 * Entry: none.
 * Exit: the number. */
/* @implements 0x005D188A ff7 AiRandomWord */
u16 AiRandomWord(void)
{
    return BattleRandomWord();
}

/* WHAT IT DOES: Gives a random number from 1 to 100.
 * HOW: Scales a random number of 16 bits to 99 and adds 1, so 100 is very rare.
 * Entry: none.
 * Exit: the number. */
/* @implements 0x005D1894 ff7 AiRandomPercent */
int AiRandomPercent(void)
{
    return AiRandomWord() * 99 / 0xffff + 1;
}

/* WHAT IT DOES: Lowers a value by a random part of at most a sixteenth.
 * HOW: Multiplies it by a number from 3841 to 4096 and divides by 4096.
 * Entry: the value.
 * Exit: the changed value. */
/* @implements 0x005D18B1 ff7 VaryValueAtRandom */
int VaryValueAtRandom(int value)
{
    return value * (AiRandomByte() + 0xf01) >> 12;
}

/* WHAT IT DOES: Counts the bits set in a mask of 16 bits.
 * HOW: Shifts the mask down until nothing is left.
 * Entry: the mask.
 * Exit: the number of bits. */
/* @implements 0x005D18D0 ff7 CountMaskBits */
int CountMaskBits(u16 mask)
{
    int count;

    count = 0;
    while (mask) {
        if (mask & 1) {
            count++;
        }
        mask >>= 1;
    }
    return count;
}

/* WHAT IT DOES: Keeps one bit of a mask, chosen at random.
 * HOW: Takes a random byte modulo the number of bits and walks up to that bit.
 * Entry: the mask.
 * Exit: the mask with one bit, or 0 when the mask is empty. */
/* @implements 0x005D1914 ff7 PickRandomMaskBit */
u16 PickRandomMaskBit(u16 mask)
{
    int choice;
    u16 chosenBit;

    chosenBit = 0;
    choice = CountMaskBits(mask);
    if (choice) {
        choice = AiRandomByte() % choice;
        for (chosenBit = 1; chosenBit; chosenBit <<= 1) {
            if (mask & chosenBit && (--choice) < 0) {
                break;
            }
        }
    }
    return chosenBit;
}
