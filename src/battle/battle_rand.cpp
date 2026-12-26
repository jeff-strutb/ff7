#include "game.h"

/* WHAT IT DOES: Moves on to the next of the battle's eight places in the random number table.
 * HOW: Adds one to the number of the place in use and goes back to 0 after 7.
 * Entry: nothing.
 * Exit: nothing; the number of the place is changed. */
/* @implements 0x005C8AF0 ff7 NextRandomStream */
void NextRandomStream(void)
{
    randomStreamIndex++;
    randomStreamIndex &= 7;
}

/* WHAT IT DOES: Gives a random number from 0 to 255 for the battle.
 * HOW: Reads the byte of the random number table at the place in use and moves that place on by
 *      one. The place is a byte, so it starts again after 256 numbers.
 * Entry: nothing.
 * Exit: the random number. */
/* @implements 0x005C8B11 ff7 BattleRandomByte */
u8 BattleRandomByte(void)
{
    u8 value;

    value = battleRandomTable[randomStreamPlaces[randomStreamIndex]];
    randomStreamPlaces[randomStreamIndex]++;
    return value;
}

/* WHAT IT DOES: Gives a random number from 0 up to, but not including, a limit.
 * HOW: Multiplies a random byte by the limit and divides by 256.
 * Entry: the limit.
 * Exit: the random number, kept in a byte. */
/* @implements 0x005C8B4C ff7 BattleRandomBelow */
u8 BattleRandomBelow(int limit)
{
    return BattleRandomByte() * limit >> 8;
}

/* WHAT IT DOES: Gives a random number from 0 to 65535 for the battle.
 * HOW: Puts two random bytes together, the first being the low one. Between the two it changes
 *      to the next of the eight places in seven calls out of eight.
 * Entry: nothing.
 * Exit: the random number. */
/* @implements 0x005C8B62 ff7 BattleRandomWord */
int BattleRandomWord(void)
{
    u8 lowByte;
    u8 highByte;

    lowByte = BattleRandomByte();
    if (randomWordCalls++ & 7) {
        NextRandomStream();
    }
    highByte = BattleRandomByte();
    return highByte * 256 | lowByte;
}

/* WHAT IT DOES: Sets the eight places in the random number table at the start of a battle.
 * HOW: Each place gets the low byte of the seed, which is halved after each one. The first
 *      place is then the one in use.
 * Entry: the seed.
 * Exit: nothing; the places are set. */
/* @implements 0x005C8BB2 ff7 SeedBattleRandom */
void SeedBattleRandom(int seed)
{
    int i;

    for (i = 0; i < 8; i++) {
        randomStreamPlaces[i] = seed;
        seed >>= 1;
    }
    randomStreamIndex = 0;
}
