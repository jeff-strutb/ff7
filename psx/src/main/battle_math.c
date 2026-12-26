/* Small helpers of the battle programs: copies, bit counts, sums with limits, random numbers. */
#include "ff7.h"

#define SEEDS 8

extern u8 random_places[];
extern s32 random_place;
extern s32 random_word_count;
extern u8 random_table[];

/*
 * @routine main 80014A00 CopyWords
 * WHAT IT DOES: Copies memory word by word.
 * HOW: Cuts the size down to whole words and copies upwards.
 * Entry: where to, where from, the size in bytes. Exit: nothing.
 */
void CopyWords(s32 *dest, s32 *source, s32 bytes)
{
    s32 i;

    bytes >>= 2;
    for (i = 0; i < bytes; i++) {
        dest[i] = source[i];
    }
}

/*
 * @routine main 80014A38 GetHighestBit
 * WHAT IT DOES: Finds the highest bit that is set.
 * HOW: Shifts the number down until nothing is left and counts the steps.
 * Entry: the number. Exit: the number of the bit; 0 also when no bit is set.
 */
s32 GetHighestBit(u32 bits)
{
    s32 n;

    for (n = 0; 1; n++) {
        bits >>= 1;
        if (bits == 0) {
            break;
        }
    }
    return n;
}

/*
 * @routine main 80014A58 CountBits
 * WHAT IT DOES: Counts the bits that are set.
 * HOW: Looks at the lowest bit and shifts down until nothing is left.
 * Entry: the number. Exit: how many bits are set.
 */
s32 CountBits(u32 bits)
{
    s32 count = 0;

    while (bits != 0) {
        if (bits & 1) {
            count++;
        }
        bits >>= 1;
    }
    return count;
}

/*
 * @routine main 80014A84 PickRandomBit
 * WHAT IT DOES: Picks one of the bits that are set, by chance. So a battle chooses one of many targets.
 * HOW: Draws which of the set bits it shall be and goes up to it.
 * Entry: the bits. Exit: the one bit, or 0 when none is set.
 */
s32 PickRandomBit(s32 bits)
{
    s32 bit = 0;
    s32 left = CountBits(bits);

    if (left != 0) {
        left = BattleRandomByte() * left >> 8;
        for (bit = 1; bit != 0; bit <<= 1) {
            if ((bits & bit) && --left < 0) {
                break;
            }
        }
    }
    return bit;
}

/*
 * @routine main 80014B08 AddOrSubtractClamped
 * WHAT IT DOES: Adds to a number or takes away from it, and keeps it between 0 and a limit.
 * HOW: A sum that got smaller, or a difference that got greater, has run over.
 * Entry: the number, the amount, the limit, whether to add. Exit: the new number.
 */
u32 AddOrSubtractClamped(u32 value, u32 amount, u32 most, s32 add)
{
    u32 before = value;

    if (add != 0) {
        value += amount;
        if (value < before) {
            value = most;
        }
        if (value > most) {
            value = most;
        }
    } else {
        value -= amount;
        if (value > before) {
            value = 0;
        }
    }
    return value;
}

/*
 * @routine main 80014B54 NextRandomStream
 * WHAT IT DOES: Goes on to the next of the eight places random numbers are drawn from.
 * HOW: Adds 1 and starts over after the eighth.
 * Entry: nothing. Exit: random_place.
 */
void NextRandomStream(void)
{
    random_place = (random_place + 1) & (SEEDS - 1);
}

/*
 * @routine main 80014B70 BattleRandomByte
 * WHAT IT DOES: Gives a random number from 0 to 255.
 * HOW: Each of the eight places has a position in a table of 256 mixed numbers. The number there is
 *      the result, and the position goes on by one.
 * Entry: nothing. Exit: the number.
 */
u8 BattleRandomByte(void)
{
    return random_table[random_places[random_place]++];
}

/*
 * @routine main 80014BA8 BattleRandomBelow
 * WHAT IT DOES: Gives a random number below a limit.
 * HOW: Takes a random byte as so many 256ths of the limit.
 * Entry: the limit, 1 to 256. Exit: 0 up to the limit less 1.
 */
u8 BattleRandomBelow(s32 limit)
{
    return BattleRandomByte() * limit >> 8;
}

/*
 * @routine main 80014BE4 BattleRandomWord
 * WHAT IT DOES: Gives a random number from 0 to 65535.
 * HOW: Two random bytes. Seven times of eight the second comes from the next place.
 * Entry: nothing. Exit: the number.
 */
s32 BattleRandomWord(void)
{
    u8 low;
    s32 high;

    low = BattleRandomByte();
    if (random_word_count++ & 7) {
        NextRandomStream();
    }
    high = BattleRandomByte() << 8;
    return low | high;
}

/*
 * @routine main 80014C44 SeedBattleRandom
 * WHAT IT DOES: Sets the eight places random numbers are drawn from.
 * HOW: Each gets the seed shifted down by one bit more.
 * Entry: the seed. Exit: random_places filled, random_place is 0.
 */
void SeedBattleRandom(s32 seed)
{
    s32 i;

    for (i = 0; i < SEEDS; i++) {
        random_places[i] = seed;
        seed >>= 1;
    }
    random_place = 0;
}
