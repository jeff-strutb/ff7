#include "game.h"

/* WHAT IT DOES: Writes HP, MP, limit gauge and lasting statuses from the battle back to the
 *      characters.
 * HOW: Adds the AP won to a sum in the saved game, which is stored byte by byte. Members who
 *      were merged into another one get the given share. Exactly 7777 HP are saved as 1. A
 *      special battle gives Cloud all his limit breaks and the highest limit level. After the
 *      arena the character is put back as he was before.
 * Entry: the HP and the MP for merged members.
 * Exit: nothing. */
/* @implements 0x005C6AD0 ff7 SaveBattleStateToParty */
void SaveBattleStateToParty(int mergedHp, int mergedMp)
{
    int theArenaCharacter;
    int thisLimitAttack;
    SavedCharacter *recordKept;
    int characterUsed;
    int mpNow;
    int hpKept;
    int limitPlaceKept;
    int index;
    int apSum;
    int member;

    for (index = 0; (u32)index < 4; index++) {
        *(u8 *)((char *)&apSum + index) = totalAp[index];
    }
    apSum += battleAp;
    for (index = 0; (u32)index < 4; index++) {
        totalAp[index] = *(u8 *)((char *)&apSum + index);
    }
    for (member = 0; member < 3; member++) {
        characterUsed = savedPartyMembers[member];
        hpKept = battleActors[member].hp;
        mpNow = battleActors[member].mp;
        if (mergedActors & 1 << member) {
            hpKept = mergedHp;
            mpNow = mergedMp;
        }
        if (hpKept == 0x1e61) {
            hpKept = 1;
        }
        for (index = 0; index < 9; index++) {
            recordKept = &characterRecords[index];
            if (characterUsed == recordKept->character) {
                recordKept->hp = hpKept;
                recordKept->mp = mpNow;
                recordKept->limitGauge = partyActors[member].limitGauge;
                recordKept->statusFlags = battleActors[member].statuses & 0x30;
                if (specialBattleFlags & 0x10 && !recordKept->character) {
                    for (limitPlaceKept = 0; limitPlaceKept < 12; limitPlaceKept++) {
                        thisLimitAttack = GetCharacterLimitAttack(characterUsed, limitPlaceKept);
                        if (thisLimitAttack != 127) {
                            *(s16 *)&recordKept->limitsLearned |= 1 << limitPlaceKept;
                        }
                    }
                    recordKept->limitLevel = 4;
                    recordKept->limitGauge = 0;
                }
                break;
            }
        }
    }
    if (battleModeFlags & 0x40) {
        theArenaCharacter = arenaSavedCharacter;
        for (index = 0; index < 9; index++) {
            if (theArenaCharacter == characterRecords[index].character) {
                *(Block132 *)((char *)characterRecords + index * 132) = *(Block132 *)&arenaSavedCharacter;
                break;
            }
        }
    }
}

/* WHAT IT DOES: Writes the enemy skills learned in a battle into the materia of a character.
 * HOW: Goes through the materia of weapon and armour; each one of kind 7, enemy skill, gets the
 *      new skills added.
 * Entry: the character's record, one bit for each new skill.
 * Exit: nothing. */
/* @implements 0x005C6D25 ff7 SaveLearnedEnemySkills */
void SaveLearnedEnemySkills(SavedCharacter *record, int newSkills)
{
    int materia;
    int place;

    newSkills *= 256;
    for (place = 0; place < 8; place++) {
        materia = *(int *)((char *)record + place * 4 + 64) & 0xff;
        if (materia != 255 && (materiaRecords[materia].materiaType & 0xf) == 7) {
            *(int *)((char *)record + place * 4 + 64) |= newSkills;
        }
        materia = *(int *)((char *)record + place * 4 + 96) & 0xff;
        if (materia != 255 && (materiaRecords[materia].materiaType & 0xf) == 7) {
            *(int *)((char *)record + place * 4 + 96) |= newSkills;
        }
    }
}

/* WHAT IT DOES: Gives half the experience of a battle to the characters who did not take part.
 * HOW: When the highest HP or MP rise with a new level, HP and MP rise by as much, but not for
 *      a character with 0 HP.
 * Entry: one bit for each character who gets it.
 * Exit: nothing. */
/* @implements 0x005C6DEB ff7 GiveExpToAbsentMembers */
void GiveExpToAbsentMembers(int characters)
{
    SavedCharacter *ownRecord;
    int halfExp;
    int thisOldMaxMp;
    int oldMaxHp;
    int oldLevel;
    int curPlace;

    for (curPlace = 0; curPlace < 9; curPlace++) {
        if (characterRecords[curPlace].character < 9 && characters & 1 << characterRecords[curPlace].character) {
            ownRecord = &characterRecords[curPlace];
            oldLevel = ownRecord->level;
            halfExp = battleExp / 2;
            oldMaxHp = ownRecord->baseHp;
            thisOldMaxMp = ownRecord->baseMp;
            GiveCharacterExp(ownRecord, halfExp, -1);
            if (ownRecord->hp) {
                if (ownRecord->baseHp > oldMaxHp) {
                    ownRecord->hp += ownRecord->baseHp - oldMaxHp;
                }
                if (ownRecord->baseMp > thisOldMaxMp) {
                    *(s16 *)&ownRecord->mp += ownRecord->baseMp - thisOldMaxMp;
                }
            }
        }
    }
}

/* WHAT IT DOES: Clears what a battle has brought before a new one starts.
 * HOW: Sets experience, AP, gil, won items and the results of the members to nothing, and tells
 *      the experience gauges which places of the party are empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005C6F0C ff7 ResetBattleSpoils */
void ResetBattleSpoils(void)
{
    int emptyPlaces;
    int index;

    emptyPlaces = 0;
    battleExp = 0;
    battleAp = 0;
    battleGil = 0;
    for (index = 0; index < 4; index++) {
        wonItems[index].item = 0xffff;
        wonItems[index].isTaken = 0;
    }
    for (index = 0; index < 3; index++) {
        battleResults[index].limitsLearned = 0;
        battleResults[index].level = 0;
    }
    for (index = 0; index < 3; index++) {
        if (partyMembers[index] == 255) {
            emptyPlaces |= 1 << index;
        }
    }
    ResetExpGauges(emptyPlaces);
}
