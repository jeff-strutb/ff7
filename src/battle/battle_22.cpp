#include "game.h"

/* WHAT IT DOES: Makes the experience gauges on the screen with the spoils ready to move.
 * HOW: Clears the count of steps and the marks of the members that are finished, and notes the
 *      empty places.
 * Entry: one bit for each empty place of the party.
 * Exit: 0. */
/* @implements 0x005C80F0 ff7 ResetExpGauges */
int ResetExpGauges(int emptyPlaces)
{
    expGaugeSteps = 0;
    finishedExpGauges = 0;
    emptyPartyPlaces = emptyPlaces;
    return 0;
}

/* WHAT IT DOES: Moves the experience gauges on the screen with the spoils on by one step.
 * HOW: For each member the shown experience grows by 1/256 of what lies between two levels,
 *      whatever the amount won. It stops at each new level for a moment and at the end at the
 *      true value. The first call only fills in the start. The level, the numbers and the width
 *      of the gauge (0 to 61) are written to the results. At level 99 the true values are shown
 *      at once.
 * Entry: 1 to finish all gauges at once.
 * Exit: 1 while a gauge still moves, otherwise 0. */
/* @implements 0x005C8113 ff7 StepExpGauges */
int StepExpGauges(int finishNow)
{
    u32 step;
    int myCharacter;
    u32 upperExp;
    int lowerExp;
    int thisLevelStep;
    int j;
    int member;
    int neverRead;

    neverRead = 0;
    if (finishNow) {
        finishedExpGauges |= 7;
    }
    for (member = 0; member < 3; member++) {
        myCharacter = partyMembers[member];
        if (myCharacter == 255) {
            finishedExpGauges |= 1 << member;
            continue;
        }
        for (j = 0; j < 9; j++) {
            if (characterRecords[j].character == myCharacter) {
                lowerExp = levelExpLists[member].startLevelExp;
                for (thisLevelStep = 1; upperExp = *(int *)((char *)levelExpLists + member * 48 + thisLevelStep * 4), thisLevelStep < 11; thisLevelStep++) {
                    if (shownExp[member] < upperExp) {
                        break;
                    }
                    lowerExp = upperExp;
                }
                if (thisLevelStep == 11) {
                    shownExp[member] = finalExp[member];
                }
                if (expGaugeSteps) {
                    if (finalExp[member] > shownExp[member]) {
                        if (shownExp[member] < upperExp) {
                            step = expGaugeRemainders[member];
                            step += upperExp - lowerExp;
                            shownExp[member] += step >> 8;
                            expGaugeRemainders[member] = step;
                        }
                        if (shownExp[member] >= upperExp) {
                            shownExp[member] = upperExp;
                            expGaugeRemainders[member] = 0;
                        }
                    } else {
                        finishedExpGauges |= 1 << member;
                        shownExp[member] = finalExp[member];
                    }
                }
                if (finishedExpGauges & 1 << member || startLevels[member] + thisLevelStep + (-1) >= 99) {
                    battleResults[member].level = characterRecords[j].level;
                    battleResults[member].exp = characterRecords[j].exp;
                    battleResults[member].expToNext = characterRecords[j].expToNext;
                    battleResults[member].gaugeWidth = characterRecords[j].levelProgress;
                } else {
                    battleResults[member].level = startLevels[member] + thisLevelStep + (-1);
                    battleResults[member].exp = shownExp[member];
                    battleResults[member].expToNext = upperExp - shownExp[member];
                    battleResults[member].gaugeWidth = 0;
                    if (upperExp - lowerExp) {
                        battleResults[member].gaugeWidth = (shownExp[member] - lowerExp) * 61 / (upperExp - lowerExp);
                    }
                }
                break;
            }
        }
        if (emptyPartyPlaces & 1 << member) {
            battleResults[member].level = 0;
        }
    }
    expGaugeSteps++;
    return finishedExpGauges != 7;
}

/* WHAT IT DOES: Puts the won items that the player has chosen to take into the stock.
 * HOW: Numbers below 384 are items: they are added to the same item, up to 99, or go to the
 *      first free place. The rest are materia, each in a free place of its own. When there is
 *      no place left they are lost.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005C845D ff7 TakeBattleItems */
void TakeBattleItems(void)
{
    int theFreePlace;
    int j;
    int countUsed;
    s16 thisItem;
    int wonPlace;

    for (wonPlace = 0; wonPlace < 4; wonPlace++) {
        if (wonItems[wonPlace].isTaken && (thisItem = wonItems[wonPlace].item) != -1) {
            theFreePlace = -1;
            countUsed = wonItems[wonPlace].count;
            if (thisItem < 384) {
                for (j = 0; j < 320; j++) {
                    if ((itemStock[j] & 0x1ff) == thisItem) {
                        countUsed += itemStock[j] >> 9;
                        if (countUsed > 99) {
                            countUsed = 99;
                        }
                        itemStock[j] = thisItem | countUsed * 512;
                        break;
                    }
                    if (itemStock[j] == 0xffff && theFreePlace == -1) {
                        theFreePlace = j;
                    }
                }
                if (j == 320 && theFreePlace != -1) {
                    itemStock[theFreePlace] = thisItem | countUsed * 512;
                }
            } else {
                for (j = 0; j < 256; j++) {
                    if (materiaStock[j] == -1 && (materiaStock[j] = thisItem - 384, --countUsed == 0)) {
                        break;
                    }
                }
            }
        }
    }
}

#pragma pack(push, 1)
/* One of the nine records at characterGrowth, seen as a table of three to a row. */
struct FormationSlots {
    /* 0x00 */ u8 _00[2];
    /* 0x02 */ u8 slots[18][3];
};
#pragma pack(pop)

/* WHAT IT DOES: Reads one byte of a table of three to a row in one of the nine records at
 *      characterGrowth: the attack that a limit break of a character uses.
 * HOW: The position is split into row and column. The byte is stored with 128 added, which is
 *      taken off again.
 * Entry: index of the record, position in the table.
 * Exit: the value, or 127 when the index is not 0 to 8. */
/* @implements 0x005C85F4 ff7 GetCharacterLimitAttack */
int GetCharacterLimitAttack(int character, int position)
{
    int attack;

    attack = 127;
    if (character >= 0 && character < 9) {
        attack = ((FormationSlots *)characterGrowth)[character].slots[position / 3][position % 3] - 128;
    }
    return attack;
}
