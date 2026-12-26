#include "game.h"

/* WHAT IT DOES: Empties the store for the texts of the kernel, such as the names of items and
 *      magic.
 * HOW: Sets the number of sections and the bytes in use to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004192D0 ff7 ResetKernelTextStore */
void ResetKernelTextStore(void)
{
    kernelTextCount = 0;
    kernelTextSize = 0;
}

/* WHAT IT DOES: Gives the place for the next section of texts.
 * HOW: Writes down where the section starts and moves the end of the store on. There is no
 *      check that the store is large enough.
 * Entry: size of the section in bytes.
 * Exit: returns where the section goes. */
/* @implements 0x004192E9 ff7 ReserveKernelText */
u8 *ReserveKernelText(int sectionSize)
{
    u8 *sectionPlace;

    sectionPlace = (u8 *)(kernelTextSize + (int)kernelTextStore);
    kernelTextPlaces[kernelTextCount] = kernelTextSize;
    kernelTextCount++;
    kernelTextSize += sectionSize;
    return sectionPlace;
}

/* WHAT IT DOES: Tells which window about the target opens in a battle while the player aims a
 *      magic, a summon, an enemy skill or an item.
 * HOW: Reads one byte of the attack or item record; 255 there means no window. Summons start at
 *      attack 56 and enemy skills at attack 72. For items only the first 128 count. The other
 *      kinds have no window.
 * Entry: the kind of action: 0 magic, 1 summon, 2 enemy skill, 4 item; its number.
 * Exit: returns 0 for HP, 1 for MP, 2 for status changes, or -1 for no window. */
/* @implements 0x00419332 ff7 GetActionTargetInfoKind */
int GetActionTargetInfoKind(int actionKind, int actionNumber)
{
    u8 recordValue;
    int result;

    recordValue = 255;
    result = -1;
    switch (actionKind) {
    case 0:
    case 1:
    case 2:
        recordValue = attackRecordCosts[firstActionAttacks[actionKind] + actionNumber].targetInfoKind;
        break;
    case 4:
        if (actionNumber < 128) {
            recordValue = itemUseRules[actionNumber].targetInfoKind;
        }
    }
    if (recordValue != 255) {
        result = recordValue;
    }
    return result;
}

/* WHAT IT DOES: Finds one of the fixed texts of the battle by its number.
 * HOW: They are section 16 of the kernel texts. The text is still packed.
 * Entry: number of the text.
 * Exit: returns the text. */
/* @implements 0x004193B2 ff7 GetBattleText */
GameText *GetBattleText(int textNumber)
{
    return FindKernelText(16, textNumber, 0);
}

/* WHAT IT DOES: Finds a text in one of the sections of the kernel texts.
 * HOW: Each section starts with a table of 16 bit places, counted from its own start.
 * Entry: the section, the number of the text, a number that is added to the section.
 * Exit: returns the text, still packed. */
/* @implements 0x004193C7 ff7 FindKernelText */
GameText *FindKernelText(int section, int textNumber, int sectionOffset)
{
    u16 *places;
    u16 *sectionStart;

    sectionStart = (u16 *)(kernelTextPlaces[section + sectionOffset] + (int)kernelTextStore);
    places = sectionStart;
    return (GameText *)((int)sectionStart + places[textNumber]);
}

/* WHAT IT DOES: Finds one of the fixed texts of the battle and unpacks it.
 * HOW: The result lies in the one shared buffer, so the next text that is unpacked writes over
 *      it.
 * Entry: number of the text.
 * Exit: returns the unpacked text. */
/* @implements 0x00419401 ff7 GetUnpackedBattleText */
GameText *GetUnpackedBattleText(int textNumber)
{
    GameText *text;

    text = GetBattleText(textNumber);
    return UnpackKernelText(text, text);
}

/* WHAT IT DOES: Unpacks a text of the kernel.
 * HOW: The code 249 repeats earlier letters: the lower six bits of the next byte tell how far
 *      back, plus 1, and the upper two how many, 4, 6, 8 or 10. The repeated letters are taken
 *      from the second text at the same distance, which matters when the first is a copy with
 *      the values filled in. The codes 234 to 241 are copied with the two bytes behind them. It
 *      stops at the end code or after 256 letters.
 * Entry: the packed text, the text that repeated letters are taken from.
 * Exit: returns the shared buffer with the unpacked text. */
/* @implements 0x00419428 ff7 UnpackKernelText */
GameText *UnpackKernelText(GameText *text, GameText *repeatSource)
{
    int copyFrom;
    int repeatIndex;
    int repeatLengthWord;
    u8 letter;
    int curPlace;
    u32 writtenValue;

    writtenValue = 0;
    curPlace = 0;
    while (writtenValue < 256) {
        letter = *(u8 *)((char *)text + curPlace);
        curPlace++;
        if (letter == 249) {
            letter = *(u8 *)((char *)text + curPlace);
            curPlace++;
            copyFrom = curPlace - ((letter & 0x3f) + 3);
            repeatLengthWord = (letter >> 6) * 2 + 4;
            for (repeatIndex = 0; repeatIndex < repeatLengthWord; repeatIndex++) {
                letter = *(u8 *)((char *)repeatSource + copyFrom);
                unpackedKernelText[writtenValue] = letter;
                writtenValue++;
                copyFrom++;
            }
        } else if (letter >= 234 && letter < 242) {
            unpackedKernelText[writtenValue] = letter;
            writtenValue++;
            unpackedKernelText[writtenValue] = *(u8 *)((char *)text + curPlace);
            writtenValue++;
            curPlace++;
            unpackedKernelText[writtenValue] = *(u8 *)((char *)text + curPlace);
            writtenValue++;
            curPlace++;
        } else {
            unpackedKernelText[writtenValue] = letter;
            writtenValue++;
        }
        if (letter == 255) {
            break;
        }
    }
    return (GameText *)&unpackedKernelText[0];
}

/* WHAT IT DOES: Gives the name or the description of a command, a magic, an item, an actor and
 *      the like.
 * HOW: Items share one row of numbers: 0 to 127 are items, then come weapons from 128, armour
 *      from 256, accessories from 288 and materia from 384, and each group has a section of its
 *      own. Magic, summons, enemy skills and limits share the names of the attacks and get the
 *      first number of their group added. Kinds with a fixed section take the text from there;
 *      descriptions are unpacked, names are not packed. The name of an enemy is put together:
 *      its name, a letter when there are several of its kind, a mark for the back row, and its
 *      HP when the party has seen through it. Without a text it gives an empty one.
 * Entry: the kind: 0 magic, 1 summon, 2 enemy skill, 3 limit, 4 item, 5 command, 6 name of an
 *        attack, 7 enemy, 8 battle text or, from 256 on, a battle message, 9 attack of an
 *        enemy, 10 weapon, 11 armour, 12 accessory, 13 materia, 14 key item; the number, 255
 *        for none; 0 for the description or 8 for the name.
 * Exit: returns the text. */
/* @implements 0x004195AC ff7 GetKernelText */
GameText *GetKernelText(u32 textKind, int number, int nameOffset)
{
    s16 hpValues[2];
    GameText *theHpText;
    int actorSlot;
    GameText *part;
    GameText *writePlace;
    GameText *messageText;
    u32 itemGroup;
    GameText *result;
    int theTextBuffer[64];

    result = (GameText *)emptyKernelText;
    if (textKind == 4) {
        for (itemGroup = 0; itemGroup < 5; itemGroup++) {
            if (number < nextGroupItems[itemGroup]) {
                textKind = groupTextKinds[itemGroup];
                number -= firstGroupItems[itemGroup];
                break;
            }
        }
    }
    if (textKind == 3 && number == 127) {
        number = 255;
    }
    if (number != 255) {
        if (textKind < 4 && number + firstKindAttacks[textKind] < 224) {
            number += firstKindAttacks[textKind];
        }
        if (kindSections[textKind] != 255) {
            result = FindKernelText(kindSections[textKind] + nameOffset, number, 0);
            if (!nameOffset) {
                result = UnpackKernelText(result, result);
            }
        } else {
            switch (textKind) {
            case 6:
                if (number < 16) {
                    result = FindKernelText(17, number, 0);
                } else {
                    result = FindKernelText(9, number, 0);
                }
                break;
            case 7:
                if (number < 6) {
                    writePlace = (GameText *)composedEnemyName;
                    part = (GameText *)(formationEnemies[number].enemy * 184 + (int)sceneEnemies);
                    actorSlot = number + 4;
                    writePlace = AppendGameText(writePlace, part, 32);
                    if (actorTimers[actorSlot].sameKindNumber != 255) {
                        writePlace->letter = battleLetterACode + actorTimers[actorSlot].sameKindNumber;
                        (*(int *)&writePlace)++;
                    }
                    if (battleActors[actorSlot].flags & 0x40) {
                        part = GetUnpackedBattleText(113);
                        writePlace = AppendGameText(writePlace, part, -1);
                    }
                    if (actorTimers[actorSlot].flags & 0x40) {
                        hpValues[0] = actorTimers[actorSlot].shownHp;
                        hpValues[1] = battleActors[actorSlot].maxHp;
                        part = GetUnpackedBattleText(127);
                        writePlace = AppendGameText(writePlace, part, -1);
                        theHpText = GetUnpackedBattleText(114);
                        FillInTextValues(writePlace, theHpText, (u16 *)hpValues);
                        ExpandTextValues((GameText *)theTextBuffer, writePlace);
                        writePlace = AppendGameText(writePlace, (GameText *)theTextBuffer, -1);
                    }
                    writePlace->letter = 255;
                    result = (GameText *)composedEnemyName;
                }
                break;
            case 8:
                if (number >= 256) {
                    messageText = (GameText *)GetBattleMessageText(number - 256);
                } else {
                    messageText = GetBattleText(number);
                }
                result = ExpandTextValues((GameText *)theTextBuffer, messageText);
                result = UnpackKernelText(result, messageText);
                break;
            case 9:
                result = (GameText *)(number * 32 + (int)sceneAttackNames);
            }
        }
    }
    return result;
}

/* WHAT IT DOES: Copies letters of one text to the end of another.
 * HOW: Stops before the end code, which is not copied, or when the most letters are reached.
 *      The count is tested before it goes down, so one letter more than the number can be
 *      copied. With -1 there is no limit.
 * Entry: where the letters go, the text, the most letters.
 * Exit: returns the place behind the last letter. */
/* @implements 0x004199B8 ff7 AppendGameText */
GameText *AppendGameText(GameText *writePlace, GameText *text, int maxLetters)
{
    while (text->letter != 255) {
        writePlace->letter = text->letter;
        (*(int *)&writePlace)++;
        (*(int *)&text)++;
        if (!maxLetters--) {
            break;
        }
    }
    return writePlace;
}

/* WHAT IT DOES: Turns the codes for names and numbers in a battle text into letters.
 * HOW: The codes 234 to 241 are followed by a value of 16 bits, high byte first. In this order
 *      they stand for: a character, an item, a number, an actor of the battle, an attack, a
 *      letter from A, a text of the battle, and a text of any section, with the section in the
 *      high byte. A number is taken apart from its last digit and written from its first. Code
 *      249 is copied with the byte behind it.
 * Entry: where the text goes, the text.
 * Exit: returns the start of the new text. */
/* @implements 0x004199FF ff7 ExpandTextValues */
GameText *ExpandTextValues(GameText *expandedText, GameText *text)
{
    GameText *theEnemyName;
    int digitCount;
    int curDigits[16];
    u16 curValue;
    u8 myLetter;
    int place;
    GameText *writePlace;
    GameText *insertedText;

    place = 0;
    myLetter = 0;
    writePlace = expandedText;
    while (myLetter != 255) {
        myLetter = *(u8 *)((char *)text + place);
        place++;
        if (myLetter >= 234 && myLetter < 242) {
            curValue = *(u8 *)((char *)text + place) * 256;
            place++;
            curValue |= *(u8 *)((char *)text + place);
            place++;
            switch ((u32)(myLetter - 234)) {
            case 0:
                writePlace = AppendCharacterName(curValue, writePlace);
                break;
            case 1:
                insertedText = GetKernelText(4, curValue, 8);
                writePlace = AppendGameText(writePlace, insertedText, -1);
                break;
            case 2:
                if (1) {
                    digitCount = 0;
                    while ((u32)digitCount < 16) {
                        curDigits[digitCount] = curValue % 10;
                        digitCount++;
                        curValue = curValue / 10;
                        if (!curValue) {
                            break;
                        }
                    }
                    for (; digitCount > 0; digitCount--) {
                        writePlace->letter = *(int *)((char *)&digitCount + digitCount * 4) + digitZeroChar;
                        (*(int *)&writePlace)++;
                    }
                }
                break;
            case 3:
                if (curValue < 3) {
                    writePlace = AppendCharacterName(shownActors[curValue].character, writePlace);
                } else if (curValue >= 4) {
                    theEnemyName = (GameText *)(formationEnemies[curValue - 4].enemy * 184 + (int)sceneEnemies);
                    writePlace = AppendGameText(writePlace, theEnemyName, 32);
                }
                break;
            case 4:
                writePlace = AppendKernelText(9, curValue, writePlace);
                break;
            case 5:
                if (curValue < 26) {
                    writePlace->letter = battleLetterACode + curValue;
                    (*(int *)&writePlace)++;
                }
                break;
            case 6:
                writePlace = AppendKernelText(16, curValue, writePlace);
                break;
            case 7:
                writePlace = AppendKernelText(curValue >> 8, curValue & 0xff, writePlace);
            }
        } else {
            writePlace->letter = myLetter;
            (*(int *)&writePlace)++;
            if (myLetter == 249) {
                writePlace->letter = *(u8 *)((char *)text + place);
                (*(int *)&writePlace)++;
                place++;
            }
        }
    }
    return expandedText;
}

/* WHAT IT DOES: Adds a text of the kernel to the end of another text.
 * HOW: Finds it by section and number and copies it without unpacking it.
 * Entry: the section, the number, where the letters go.
 * Exit: returns the place behind the last letter. */
/* @implements 0x00419D26 ff7 AppendKernelText */
GameText *AppendKernelText(int section, int textNumber, GameText *writePlace)
{
    return AppendGameText(writePlace, FindKernelText(section, textNumber, 0), -1);
}

/* WHAT IT DOES: Adds the name of a character to the end of a text.
 * HOW: Looks through the nine characters of the saved game for the number and copies up to 12
 *      letters. When none has it, nothing is added.
 * Entry: number of the character, where the letters go.
 * Exit: returns the place behind the last letter. */
/* @implements 0x00419D4C ff7 AppendCharacterName */
GameText *AppendCharacterName(int characterNumber, GameText *writePlace)
{
    GameText *characterName;
    int recordIndex;

    for (recordIndex = 0; recordIndex < 9; recordIndex++) {
        if (characterRecords[recordIndex].character == characterNumber) {
            characterName = (GameText *)(recordIndex * 132 + (int)&characterRecords[0].name);
            writePlace = AppendGameText(writePlace, characterName, 12);
            break;
        }
    }
    return writePlace;
}
