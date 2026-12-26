#include "game.h"

/* WHAT IT DOES: Gives experience to a character and raises his level when there is enough.
 * HOW: Works on a copy of the character's values. For a party member it also notes old and new
 *      experience and the experience of the next levels, by which the gauges on the screen move
 *      later.
 * Entry: the character's record, the experience, the place in the party or -1.
 * Exit: nothing. */
/* @implements 0x005C71D0 ff7 GiveCharacterExp */
void GiveCharacterExp(SavedCharacter *record, int wonExp, int member)
{
    int levelRangeHere;
    u8 workBytes[4];
    int unusedRoom[9];
    int expBefore;
    int newExpUsed;
    int addedExp;
    int theStartLevelExp;
    int nextLevelExp[18];
    int i;

    LoadLevelWork((LevelUpWork *)&levelRangeHere, record);
    if (member != -1) {
        expGaugeRemainders[member] = 0;
        startLevels[member] = workBytes[1];
    }
    PrepareLevelWork((LevelUpWork *)&levelRangeHere);
    addedExp = wonExp;
    RaiseLevels((LevelUpWork *)&levelRangeHere);
    if (member != -1) {
        finalExp[member] = newExpUsed;
        shownExp[member] = expBefore;
        levelExpLists[member].startLevelExp = theStartLevelExp;
        for (i = 0; i <= 10; i++) {
            *(int *)((char *)levelExpLists + member * 48 + i * 4 + 4) = nextLevelExp[i];
        }
    }
    StoreLevelWork((LevelUpWork *)&levelRangeHere, record);
}

/* WHAT IT DOES: Brings a character who joins the party to a level that fits the others.
 * HOW: Takes the average level of the other characters and adds half of a number from the
 *      character's growth record. When that number is odd, the character starts anew at level 1
 *      and is raised to the level kept in the saved game. The levels are gained one by one, so
 *      the values grow with chance as in play.
 * Entry: the character's record.
 * Exit: nothing. */
/* @implements 0x005C72A6 ff7 LevelUpToParty */
void LevelUpToParty(SavedCharacter *record)
{
    int otherCharacter;
    int characterCount;
    s8 thisJoinRule;
    int growthWork;
    u8 characterAndLevel[4];
    s16 statsBeforeHere[18];
    int curExpBefore;
    int thisUnused;
    int expGain;
    int unused[19];
    int placeVar;
    int thisCharacter;
    int goalLevel;

    goalLevel = 0;
    characterCount = 0;
    thisJoinRule = 0;
    if (record->character < 9) {
        thisJoinRule = characterGrowth[record->character].joinRule;
    }
    for (thisCharacter = 0; thisCharacter < 9; thisCharacter++) {
        if (availableCharacters & 1 << thisCharacter) {
            for (placeVar = 0; placeVar < 9; placeVar++) {
                otherCharacter = characterRecords[placeVar].character;
                if (otherCharacter == thisCharacter) {
                    if (otherCharacter == record->character) {
                        break;
                    }
                    goalLevel += characterRecords[placeVar].level;
                    characterCount++;
                    break;
                }
            }
        }
    }
    if (!characterCount) {
        characterCount = 1;
        goalLevel = record->level;
    }
    goalLevel /= characterCount;
    if (thisJoinRule & 1) {
        goalLevel = savedJoinLevel;
    } else {
        goalLevel += thisJoinRule / 2;
    }
    if (goalLevel < 1) {
        goalLevel = 1;
    }
    LoadLevelWork((LevelUpWork *)&growthWork, record);
    if (thisJoinRule & 1) {
        curExpBefore = 0;
        characterAndLevel[1] = 1;
        for (thisCharacter = 0; thisCharacter < 8; thisCharacter++) {
            statsBeforeHere[thisCharacter] = 0;
        }
    }
    PrepareLevelWork((LevelUpWork *)&growthWork);
    expGain = GetExpForLevel((LevelUpWork *)&growthWork, goalLevel - 1);
    RaiseLevels((LevelUpWork *)&growthWork);
    StoreLevelWork((LevelUpWork *)&growthWork, record);
}

/* WHAT IT DOES: Copies the values of a character that grow with the level into the work record.
 * HOW: Takes level, six stats, highest HP and MP, and experience.
 * Entry: the work record, the character's record.
 * Exit: nothing. */
/* @implements 0x005C74A4 ff7 LoadLevelWork */
void LoadLevelWork(LevelUpWork *work, SavedCharacter *record)
{
    work->character = record->character;
    work->level = record->level;
    work->oldStrength = record->strength;
    work->oldVitality = record->vitality;
    work->oldMagic = record->magic;
    work->oldSpirit = record->spirit;
    work->oldDexterity = record->dexterity;
    work->oldLuck = record->luck;
    work->oldMaxHp = record->baseHp;
    work->oldMaxMp = record->baseMp;
    work->oldExp = record->exp;
}

/* WHAT IT DOES: Writes the grown values back to a character.
 * HOW: Also works out the experience to the next level and the width of the gauge, 0 to 61. At
 *      level 99 nothing is left to gain and the gauge is full.
 * Entry: the work record, the character's record.
 * Exit: nothing. */
/* @implements 0x005C7542 ff7 StoreLevelWork */
void StoreLevelWork(LevelUpWork *work, SavedCharacter *record)
{
    record->level = work->level;
    record->strength = work->newStrength;
    record->vitality = work->newVitality;
    record->magic = work->newMagic;
    record->spirit = work->newSpirit;
    record->dexterity = work->newDexterity;
    record->luck = work->newLuck;
    record->baseHp = *(s16 *)&work->newMaxHp;
    record->baseMp = *(s16 *)&work->newMaxMp;
    record->exp = work->newExp;
    record->expToNext = work->nextLevelExp - (int)work->newExp;
    record->levelProgress = 0;
    if (work->nextLevelExp - work->levelExp) {
        record->levelProgress = (u32)(((int)work->newExp - work->levelExp) * 61) / (work->nextLevelExp - work->levelExp);
    }
    if (work->level >= 99) {
        record->expToNext = 0;
        record->levelProgress = 61;
    }
}

/* WHAT IT DOES: Makes the work record ready for raising levels.
 * HOW: Finds the character's growth curves, copies the old values to the new ones with at least
 *      1 for each, and clears the list of experience for the next levels.
 * Entry: the work record.
 * Exit: nothing. */
/* @implements 0x005C7642 ff7 PrepareLevelWork */
void PrepareLevelWork(LevelUpWork *work)
{
    int index;

    work->curveNumbers = (u8 *)(work->character * 56 + (int)growthCurveNumbers);
    for (index = 0; index < 8; index++) {
        if (!*(u16 *)((char *)work + index * 2 + 8)) {
            *(s16 *)((char *)work + index * 2 + 8) = 1;
        }
        *(s16 *)((char *)work + index * 2 + 24) = *(s16 *)((char *)work + index * 2 + 8);
    }
    for (index = 0; index < 16; index++) {
        *(int *)((char *)work + index * 4 + 60) = 0;
    }
}

/* WHAT IT DOES: Adds the experience won and raises the level as often as it is enough.
 * HOW: The experience stops at 999999999 and the level at 99. Each new level raises the six
 *      stats, HP and MP. The experience needed for up to 16 levels is noted for the gauge.
 * Entry: the work record.
 * Exit: nothing. */
/* @implements 0x005C76D9 ff7 RaiseLevels */
void RaiseLevels(LevelUpWork *work)
{
    int myStat;
    u32 neededExp;
    int noted;
    int level;

    noted = 0;
    work->newExp = work->oldExp + work->addedExp;
    if (work->newExp > 0x3b9ac9ff) {
        work->newExp = 0x3b9ac9ff;
    }
    work->startLevelExp = GetExpForLevel(work, work->level - 1);
    work->levelExp = work->startLevelExp;
    while ((level = work->level) < 99) {
        neededExp = GetExpForLevel(work, level);
        work->nextLevelExp = neededExp;
        if (noted < 16) {
            *(int *)((char *)work + noted * 4 + 60) = neededExp;
            noted++;
        }
        if (neededExp <= work->newExp) {
            for (myStat = 0; myStat < 6; myStat++) {
                RaisePrimaryStat(work, myStat);
            }
            RaiseMaxHp(work);
            RaiseMaxMp(work);
            work->level++;
            work->levelExp = neededExp;
        } else {
            break;
        }
    }
}

/* WHAT IT DOES: Works out how much experience a character needs in all to leave a level.
 * HOW: Adds up factor times level squared, divided by ten, for each level. The factor belongs
 *      to the range of levels: ten levels each up to 60, then twenty. The range is left in the
 *      work record for the growth of the stats.
 * Entry: the work record, the level.
 * Exit: the experience. */
/* @implements 0x005C77FA ff7 GetExpForLevel */
int GetExpForLevel(LevelUpWork *work, int level)
{
    int step;
    int total;

    total = 0;
    work->levelRange = 0;
    if (level) {
        work->levelRange = level <= 60 ? (level - 1) / 10 : (level - 61) / 20 + 6;
    }
    for (step = 1; step <= level; step++) {
        total += *(u8 *)((char *)growthCurves + work->curveNumbers[8] * 16 + work->levelRange * 2) * step * step / 10;
    }
    return total;
}

/* WHAT IT DOES: Raises one of the six stats for the next level.
 * HOW: Compares the stat with the curve of the character: who is behind the curve gets more, up
 *      to 3 points, with some chance. A stat stops at 100.
 * Entry: the work record, the stat.
 * Exit: nothing. */
/* @implements 0x005C78A2 ff7 RaisePrimaryStat */
void RaisePrimaryStat(LevelUpWork *work, int stat)
{
    int thisDifference;
    int step;
    int newValue;
    int curveValue;

    curveValue = GetStatCurveValue(work, work->level + 1, stat);
    thisDifference = curveValue - *(u16 *)((char *)work + stat * 2 + 24);
    step = GetGrowthStep(thisDifference);
    newValue = *(u16 *)((char *)work + stat * 2 + 24);
    newValue += statGains[step];
    if (newValue > 100) {
        newValue = 100;
    }
    *(s16 *)((char *)work + stat * 2 + 24) = newValue;
}

/* WHAT IT DOES: Turns the distance from the growth curve into a step of the gain tables.
 * HOW: Adds a random number from 1 to 8 and keeps the result between 0 and 11.
 * Entry: how far the value is behind the curve.
 * Exit: the step. */
/* @implements 0x005C792E ff7 GetGrowthStep */
int GetGrowthStep(int difference)
{
    int step;

    step = difference + (BattleRandomByte() & 7) + 1;
    if (step < 0) {
        step = 0;
    } else if ((u32)step >= 12) {
        step = 11;
    }
    return step;
}

/* WHAT IT DOES: Gives the value that a stat should have at a level.
 * HOW: Each range of levels has a factor in hundredths and a start value.
 * Entry: the work record, the level, the stat.
 * Exit: the value. */
/* @implements 0x005C796C ff7 GetStatCurveValue */
int GetStatCurveValue(LevelUpWork *work, int level, int stat)
{
    return *(u8 *)((char *)growthCurves + work->curveNumbers[stat] * 16 + work->levelRange * 2) * level / 100 + *(s8 *)((char *)growthCurves + work->curveNumbers[stat] * 16 + work->levelRange * 2 + 1);
}

/* WHAT IT DOES: Raises the highest HP for the next level.
 * HOW: Takes the growth of the curve and changes it by a percentage that depends on how far the
 *      character is from the curve and on chance. The most is 9999.
 * Entry: the work record.
 * Exit: nothing. */
/* @implements 0x005C79C0 ff7 RaiseMaxHp */
void RaiseMaxHp(LevelUpWork *work)
{
    int thisDifference;
    int growthStep;
    int curveNow;
    int valueNext;
    int newMaxHpUsed;

    curveNow = GetHpCurveValue(work, work->level);
    valueNext = GetHpCurveValue(work, work->level + 1);
    thisDifference = curveNow * 100 / work->newMaxHp - 100;
    growthStep = GetGrowthStep(thisDifference);
    newMaxHpUsed = work->newMaxHp;
    newMaxHpUsed += (valueNext - curveNow) * hpGainPercents[growthStep] / 100;
    if (newMaxHpUsed > 0x270f) {
        newMaxHpUsed = 0x270f;
    }
    work->newMaxHp = newMaxHpUsed;
}

/* WHAT IT DOES: Gives the highest HP that a character should have at a level.
 * HOW: Each range of levels has a factor and a start value, which counts forty times.
 * Entry: the work record, the level.
 * Exit: the HP. */
/* @implements 0x005C7A71 ff7 GetHpCurveValue */
int GetHpCurveValue(LevelUpWork *work, int level)
{
    return *(u8 *)((char *)growthCurves + work->curveNumbers[6] * 16 + work->levelRange * 2) * level + *(s8 *)((char *)growthCurves + work->curveNumbers[6] * 16 + work->levelRange * 2 + 1) * 40;
}

/* WHAT IT DOES: Raises the highest MP for the next level.
 * HOW: Works like RaiseMaxHp with a table of its own. The most is 999.
 * Entry: the work record.
 * Exit: nothing. */
/* @implements 0x005C7AB6 ff7 RaiseMaxMp */
void RaiseMaxMp(LevelUpWork *work)
{
    int curNewMaxMp;
    int thisDifference;
    int growthStep;
    int curveNow;
    int valueNext;

    curveNow = GetMpCurveValue(work, work->level);
    valueNext = GetMpCurveValue(work, work->level + 1);
    thisDifference = curveNow * 100 / work->newMaxMp - 100;
    growthStep = GetGrowthStep(thisDifference);
    curNewMaxMp = work->newMaxMp;
    curNewMaxMp += (valueNext - curveNow) * mpGainPercents[growthStep] / 100;
    if (curNewMaxMp > 999) {
        curNewMaxMp = 999;
    }
    work->newMaxMp = curNewMaxMp;
}

/* WHAT IT DOES: Gives the highest MP that a character should have at a level.
 * HOW: Each range of levels has a factor in tenths and a start value, which counts twice.
 * Entry: the work record, the level.
 * Exit: the MP. */
/* @implements 0x005C7B67 ff7 GetMpCurveValue */
int GetMpCurveValue(LevelUpWork *work, int level)
{
    return *(u8 *)((char *)growthCurves + work->curveNumbers[7] * 16 + work->levelRange * 2) * level / 10 + *(s8 *)((char *)growthCurves + work->curveNumbers[7] * 16 + work->levelRange * 2 + 1) * 2;
}
