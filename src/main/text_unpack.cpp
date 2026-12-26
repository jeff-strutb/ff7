#include "game.h"

/* WHAT IT DOES: Copies a text of the battle and writes values into the places it keeps open for
 *      them.
 * HOW: The codes 234 to 241 stand for a name or a number and are followed by two bytes. If both
 *      are 255, the next value goes in, high byte first. The code 249 repeats earlier letters
 *      and is copied with the byte behind it. Code 255 ends the text and is copied too.
 * Entry: where the text goes, the text, the values.
 * Exit: returns the length, the end code included. */
/* @implements 0x0041D000 ff7 FillInTextValues */
int FillInTextValues(GameText *target, GameText *text, u16 *values)
{
    u8 valueLow;
    u8 valueHigh;
    u8 letter;
    int targetLength;
    int theReadPlace;
    int valueIndexLocal;

    theReadPlace = 0;
    targetLength = 0;
    valueIndexLocal = 0;
    while (1) {
        letter = *(u8 *)((char *)text + theReadPlace);
        theReadPlace++;
        *(u8 *)((char *)target + targetLength) = letter;
        targetLength++;
        if (letter == 255) {
            break;
        }
        if (letter == 249) {
            *(u8 *)((char *)target + targetLength) = *(u8 *)((char *)text + theReadPlace);
            targetLength++;
            theReadPlace++;
        } else if (letter >= 234 && letter < 242) {
            valueHigh = *(u8 *)((char *)text + theReadPlace);
            theReadPlace++;
            valueLow = *(u8 *)((char *)text + theReadPlace);
            theReadPlace++;
            if (valueHigh == 255 && valueLow == 255) {
                valueHigh = values[valueIndexLocal] >> 8 & 0xff;
                valueLow = values[valueIndexLocal] & 0xff;
                valueIndexLocal++;
            }
            *(u8 *)((char *)target + targetLength) = valueHigh;
            targetLength++;
            *(u8 *)((char *)target + targetLength) = valueLow;
            targetLength++;
        }
    }
    return targetLength;
}

/* WHAT IT DOES: Puts values into a text and keeps the result, so that the battle can show it
 *      later by its number.
 * HOW: The text is made in a buffer of 256 bytes and then copied into a store of 2048 bytes.
 *      When it does not fit behind the last one, the store starts again at its beginning. The
 *      numbers go round from 0 to 63. Neither step checks whether an old message is still
 *      waiting. The number comes from the counter before it goes up.
 * Entry: the text, the values.
 * Exit: returns the number of the message. */
/* @implements 0x0041D17A ff7 MakeBattleMessage */
int MakeBattleMessage(GameText *text, u16 *values)
{
    int index;
    int messageNumber;
    u8 filledText[256];
    int length;

    length = FillInTextValues((GameText *)filledText, text, values);
    if (battleMessageEnd + length > 0x800) {
        battleMessageEnd = 0;
    }
    messageNumber = nextBattleMessage;
    nextBattleMessage++;
    battleMessagePlaces[messageNumber] = battleMessageEnd;
    nextBattleMessage &= 0x3f;
    for (index = 0; index < length; index++) {
        *(u8 *)((char *)battleMessageMemory + battleMessageEnd + index) = filledText[index];
    }
    battleMessageEnd += length;
    return messageNumber;
}

/* WHAT IT DOES: Gives the text of a battle message that was put together with its values.
 * HOW: A table gives the place of each of the 64 messages in the text memory.
 * Entry: the number of the message.
 * Exit: the text. */
/* @implements 0x0041D255 ff7 GetBattleMessageText */
char *GetBattleMessageText(int a)
{
    return (char *)battleMessageMemory + battleMessagePlaces[a];
}
