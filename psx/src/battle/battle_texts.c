/* Texts with numbers and names in them: each is put together once and kept until it is drawn. */
#include "ff7.h"

#define TEXT_END 0xFF
#define TEXT_PAIR 0xF9
#define TEXT_ARGUMENT 0xEA
#define ARGUMENT_CODES 8
#define TEXTS 64
#define TEXT_ROOM 0x800

extern u8 battleMessageTexts[];
extern u16 battleMessagePlaces[];
extern s32 battleMessageEnd;
extern s32 nextBattleMessage;

/*
 * @routine battle 800A5E0C FillInTextValues
 * WHAT IT DOES: Copies a text and puts its arguments in.
 * HOW: Codes 0xEA to 0xF1 are followed by two bytes. When both are 0xFF the next argument takes their
 *      place, the high byte first. Code 0xF9 has one byte behind it that is no code. 0xFF ends the text.
 * Entry: where to, the text, the arguments. Exit: the length with its end.
 */
s32 FillInTextValues(u8 *to, u8 *text, u16 *args)
{
    s32 length;
    u8 c;
    u8 high;
    u8 low;

    length = 0;
    while (1) {
        c = *text++;
        length++;
        *to++ = c;
        if (c == TEXT_END) {
            break;
        }
        if (c == TEXT_PAIR) {
            c = *text++;
            length++;
            *to++ = c;
        } else if (c >= TEXT_ARGUMENT && c < TEXT_ARGUMENT + ARGUMENT_CODES) {
            high = *text++;
            low = *text++;
            if (high == 0xFF && low == 0xFF) {
                high = *args >> 8;
                low = *args++;
            }
            *to++ = high;
            *to++ = low;
            length += 2;
        }
    }
    return length;
}

/*
 * @routine battle 800A5EB0 MakeBattleMessage
 * WHAT IT DOES: Puts a text together and keeps it in the ring of battle texts.
 * HOW: The ring has 2048 bytes and 64 texts; one that does not fit at the end goes to the start.
 * Entry: the text, its arguments. Exit: the number of the kept text.
 */
s32 MakeBattleMessage(u8 *text, void *args)
{
    s32 number;
    s32 i;
    s32 length;
    u8 made[256];

    length = FillInTextValues(made, text, args);
    if (battleMessageEnd + length > TEXT_ROOM) {
        battleMessageEnd = 0;
    }
    number = nextBattleMessage++;
    battleMessagePlaces[number] = battleMessageEnd;
    nextBattleMessage &= TEXTS - 1;
    for (i = 0; i < length; i++) {
        battleMessageTexts[battleMessageEnd + i] = made[i];
    }
    battleMessageEnd += length;
    return number;
}

/*
 * @routine battle 800A5F90 GetBattleMessage
 * WHAT IT DOES: Gives a kept text. Nothing is known to call it.
 * HOW: Looks up where in the ring it begins.
 * Entry: the number of the text. Exit: the text.
 */
u8 *GetBattleMessage(s32 number)
{
    return &battleMessageTexts[battleMessagePlaces[number]];
}
