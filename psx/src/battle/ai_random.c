/* The random numbers of the battle scripts. */
#include "ff7.h"

extern u8 BattleRandomByte(void);
extern s32 BattleRandomWord(void);

extern u8 AiRandomByte(void);
extern u16 AiRandomWord(void);

/*
 * @routine battle 800B2F30 AiRandomByte
 * WHAT IT DOES: Gives a random number from 0 to 255.
 * HOW: Takes it from the battle's own random numbers.
 * Entry: nothing. Exit: the number.
 */
u8 AiRandomByte(void)
{
    return BattleRandomByte();
}

/*
 * @routine battle 800B2F50 AiRandomWord
 * WHAT IT DOES: Gives the random number that battle scripts use.
 * HOW: Takes a number from 0 to 65535 from the battle's own random numbers.
 * Entry: nothing. Exit: the number.
 */
u16 AiRandomWord(void)
{
    return BattleRandomWord();
}

/*
 * @routine battle 800B2F70 AiRandomPercent
 * WHAT IT DOES: Gives a random number from 1 to 100.
 * HOW: Scales a number of 16 bits to 99 and adds 1, so 100 comes only from the highest number.
 * Entry: nothing. Exit: the number.
 */
s32 AiRandomPercent(void)
{
    return AiRandomWord() * 99 / 0xFFFF + 1;
}

/*
 * @routine battle 800B2FC4 VaryValueAtRandom
 * WHAT IT DOES: Lowers a value by a random part of at most a sixteenth.
 * HOW: Multiplies it by a number from 3841 to 4096 and divides by 4096.
 * Entry: the value. Exit: the changed value.
 */
s32 VaryValueAtRandom(s32 value)
{
    return value * (AiRandomByte() + 0xF01) >> 12;
}
