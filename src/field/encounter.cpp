#include "game.h"

/* WHAT IT DOES: Gives the next random byte that decides whether a battle comes.
 * HOW: Goes through the table of 256 random bytes. Each time the table is through, 13 more is
 *      taken off every byte.
 * Entry: nothing.
 * Exit: the byte in the low 8 bits. */
/* @implements 0x0060B1D0 ff7 NextEncounterRandom */
int NextEncounterRandom(void)
{
    encounterRandomIndex++;
    if (!encounterRandomIndex) {
        encounterRandomOffset += 13;
    }
    return fieldRandomTable[encounterRandomIndex] - encounterRandomOffset;
}

/* WHAT IT DOES: Gives the next random byte that decides which battle comes.
 * HOW: Goes through the same table with a place of its own.
 * Entry: nothing.
 * Exit: the byte. */
/* @implements 0x0060B217 ff7 NextFormationRandom */
u8 NextFormationRandom(void)
{
    formationRandomIndex++;
    return fieldRandomTable[formationRandomIndex];
}

/* WHAT IT DOES: Counts a step of the player and decides whether a battle comes by chance, and
 *      which.
 * HOW: Only every eighth call does more than count: it heals the wearers of the Cat's Bell and
 *      adds to the step counters. When the field has battles and neither a movie nor a script
 *      keeps them away, the danger grows by the walking speed divided by the rate of the table.
 *      One random byte under the preemptive rate makes the party strike first. A second one
 *      under danger * encounterRate / 4096 starts a battle. The table then has a battle and a
 *      chance out of 64 in each word: the two attacks from the back, the one from the side and
 *      the one from both sides are tried first; when bit 128 of the preemptive rate is set, the
 *      chances of all but the side attack are halved. An attack from the back is never
 *      preemptive. Otherwise one of the six usual battles is drawn, and when it is the same as
 *      the last one it is drawn a second time.
 * Entry: nothing.
 * Exit: when a battle comes, fieldRequest is 2, fieldRequestValue is the battle and
 *        randomBattlePending is 1. */
/* @implements 0x0060B236 ff7 CountEncounterStep */
void CountEncounterStep(void)
{
    u8 ownRandom;
    int battle;
    u8 curChance;
    s16 *table;

    if (!fieldEncounterTable) {
        table = encounterTables;
    } else {
        table = (s16 *)((int)encounterTables + 24);
    }
    encounterStepCount += 32;
    if (!encounterStepCount) {
        HealCatsBellWearers();
        stepCountLow++;
        if (!stepCountLow && stepCountHigh != 255) {
            stepCountHigh++;
        }
        if (*table & 1 && (!moviePlaying && !encountersOff)) {
            encounterDanger += fieldModelStates[playerModelSlot].moveSpeed / ((*table & 0xff00) >> 8);
            ownRandom = NextEncounterRandom();
            if (ownRandom < (preemptiveRate & 0x7f)) {
                preemptiveBattle = 4;
            } else {
                preemptiveBattle = 0;
            }
            ownRandom = NextEncounterRandom();
            if (ownRandom < (u32)(encounterDanger * encounterRate) >> 12) {
                fieldRequest = 2;
                randomBattlePending = 1;
                curChance = 0;
                ownRandom = NextFormationRandom() >> 2;
                if (!(preemptiveRate & 0x80)) {
                    curChance += table[7] >> 10;
                } else {
                    curChance += table[7] >> 11;
                }
                if (ownRandom < curChance) {
                    fieldRequestValue = table[7] & 0x3ff;
                    preemptiveBattle = 0;
                } else {
                    if (!(preemptiveRate & 0x80)) {
                        curChance += table[8] >> 10;
                    } else {
                        curChance += table[8] >> 11;
                    }
                    if (ownRandom < curChance) {
                        fieldRequestValue = table[8] & 0x3ff;
                        preemptiveBattle = 0;
                    } else {
                        curChance += table[9] >> 10;
                        if (ownRandom < curChance) {
                            fieldRequestValue = table[9] & 0x3ff;
                        } else {
                            if (!(preemptiveRate & 0x80)) {
                                curChance += table[10] >> 10;
                            } else {
                                curChance += table[10] >> 11;
                            }
                            if (ownRandom < curChance) {
                                fieldRequestValue = table[10] & 0x3ff;
                            } else {
                                curChance = 0;
                                ownRandom = NextFormationRandom() >> 2;
                                fieldRequestValue = table[6] & 0x3ff;
                                for (battle = 0; battle < 5; battle++) {
                                    curChance += table[battle + 1] >> 10;
                                    if (ownRandom < curChance) {
                                        fieldRequestValue = table[battle + 1] & 0x3ff;
                                        break;
                                    }
                                }
                                if (fieldRequestValue != lastRandomBattle) {
                                    lastRandomBattle = fieldRequestValue;
                                } else {
                                    curChance = 0;
                                    ownRandom = NextFormationRandom() >> 2;
                                    fieldRequestValue = table[6] & 0x3ff;
                                    for (battle = 0; battle < 5; battle++) {
                                        curChance += table[battle + 1] >> 10;
                                        if (ownRandom < curChance) {
                                            fieldRequestValue = table[battle + 1] & 0x3ff;
                                            lastRandomBattle = fieldRequestValue;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: A simpler way to decide whether a battle comes by chance. Nothing is known to
 *      call it.
 * HOW: Works on every sixteenth call. The highest two bits of the table's first word choose one
 *      of the divisors 40, 20, 12 and 8 for the walking speed; the danger and the random byte
 *      alone decide. The special battles do not end the search, so a later one takes the place
 *      of an earlier one, and a slip gives the first battle also for the chance of the second.
 * Entry: nothing.
 * Exit: when a battle comes, fieldRequest is 2, fieldRequestValue is the battle and
 *        randomBattlePending is 1. */
/* @implements 0x0060B663 ff7 CountEncounterStepSimply */
void CountEncounterStepSimply(void)
{
    s16 ownSlowDivisors[2];
    s16 fastDivisors[2];
    u8 ownRandom;
    int battle;
    u8 curChance;
    s16 *table;

    ownSlowDivisors[0] = 40;
    ownSlowDivisors[1] = 20;
    fastDivisors[0] = 12;
    fastDivisors[1] = 8;
    if (!fieldEncounterTable) {
        table = encounterTables;
    } else {
        table = (s16 *)((int)encounterTables + 24);
    }
    if (*table & 1 && !encountersOff) {
        encounterStepCount += 16;
        if (!encounterStepCount) {
            encounterDanger += fieldModelStates[playerModelSlot].moveSpeed / ownSlowDivisors[((*table & 0xc000) >> 14)];
            encounterRandomIndex++;
            if (!encounterRandomIndex) {
                encounterRandomOffset += 13;
            }
            ownRandom = fieldRandomTable[encounterRandomIndex] - encounterRandomOffset;
            if (ownRandom < (u8)(encounterDanger >> 8)) {
                StopFieldPreload();
                fieldRequest = 2;
                randomBattlePending = 1;
                ownRandom = fieldRandomTable[encounterRandomIndex] >> 2;
                encounterRandomIndex++;
                if (ownRandom < table[7] >> 10) {
                    fieldRequestValue = table[7] & 0x3ff;
                }
                if (ownRandom < (table[7] >> 10) + (table[8] >> 10)) {
                    fieldRequestValue = table[7] & 0x3ff;
                }
                ownRandom = fieldRandomTable[encounterRandomIndex] >> 2;
                encounterRandomIndex++;
                if (ownRandom < table[9] >> 10) {
                    fieldRequestValue = table[9] & 0x3ff;
                }
                ownRandom = fieldRandomTable[encounterRandomIndex] >> 2;
                encounterRandomIndex++;
                if (ownRandom < table[10] >> 10) {
                    fieldRequestValue = table[10] & 0x3ff;
                }
                curChance = 0;
                for (battle = 0; battle < 6; battle++) {
                    ownRandom = fieldRandomTable[encounterRandomIndex] >> 2;
                    encounterRandomIndex++;
                    curChance += table[battle + 1] >> 10;
                    if (ownRandom < curChance) {
                        fieldRequestValue = table[battle + 1] & 0x3ff;
                        break;
                    }
                }
            }
        }
    }
}
