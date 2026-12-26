#include "game.h"

/* WHAT IT DOES: Ends a battle: the last battle scripts, the victory pose or the message of
 *      defeat, and then experience, gil, items and saving the party.
 * HOW: A routine in six steps that is called again in every frame. Step 0 runs the scripts for
 *      the end of the battle, shares out the HP and MP of merged party members, keeps the
 *      enemies' HP when several parties fight, and settles the outcome: a defeat with a member
 *      that was only removed counts as running away. Steps 1 and 2 play animations until pose
 *      and music have started. Step 3 writes the outcome for the game, step 4 gives back
 *      reserved items and plays 16 more rounds. Step 5 writes the battle items back to the
 *      party. Only after a win it adds up the enemies that are dead or turned to stone, rolls
 *      for the items they drop (not for enemies that were stolen from or morphed), applies the
 *      gil rate, gives experience, AP, limit breaks and enemy skills to the three members, and
 *      half the experience to the others. Members that are dead or stone get none.
 * Entry: none; reads battleEndFlags and the battle records.
 * Exit: nothing; battleEndDone is 1 after the last step and screenChangeStep names the next
 *        screen. */
/* @implements 0x00430D40 ff7 RunBattleEnd */
void RunBattleEnd(void)
{
    SavedCharacter *thisSavedCharacter;
    int thisExpShare;
    u8 *memberRecord;
    int curNewEnemySkills;
    u16 curDroppedItem;
    EnemyItemTable *enemyItems;
    int thisEnemyKind;
    BattleItem *entry;
    int member;
    int theMergedCount;
    int presentCount;
    int partyNumber;
    int curPlace;
    int indexKept;

    switch (battleEndStep) {
    case 0:
        battleEndRounds = 0;
        wonItemCount = 0;
        battleOutcome = battleEndFlags;
        screenAfterBattle = 0;
        absentCharacters = availableCharacters;
        mergedHpShare = 0;
        mergedMpShare = 0;
        for (indexKept = 0; indexKept < 10; indexKept++) {
            if (battleActors[indexKept].kind != -1) {
                RunActorAiScript(indexKept, 6, 6);
            }
        }
        if (specialBattleFlags & 4) {
            partyNumber = multiPartyNumber;
            for (indexKept = 0; indexKept < 6; indexKept++) {
                *(int *)((char *)multiPartyEnemyHp + partyNumber * 24 + indexKept * 4) = battleActors[indexKept + 4].hp;
            }
        }
        if (mergedActors) {
            theMergedCount = CountBits(mergedActors);
            presentCount = 0;
            for (indexKept = 0; indexKept < 4; indexKept++) {
                if (battleActors[indexKept].kind != -1) {
                    mergedHpShare += (u32)battleActors[indexKept].hp;
                    mergedMpShare += battleActors[indexKept].mp;
                    presentCount++;
                }
            }
            mergedHpShare /= theMergedCount;
            mergedMpShare /= theMergedCount;
            if (!presentCount) {
                mergedActors = 0;
            }
        }
        if (battleModeFlags & 0x40) {
            battleOutcome |= 0x40;
        }
        if (battleModeFlags & 0x80) {
            battleOutcome |= 0x80;
        }
        if (battleOutcome & 0x40) {
            battleOutcome &= ~0x20;
        }
        if (battleOutcome & 0x20) {
            battleOutcome &= ~0x4;
        }
        if (battleOutcome & 2) {
            battleOutcome &= ~0x8;
            if (removedActors & 0xf) {
                battleOutcome &= ~0x2;
                battleOutcome |= 8;
            }
        }
        ResetBattleSpoils();
        for (indexKept = 0; indexKept < 10; indexKept++) {
            QueueBattleEvent(0, indexKept, 4, 0);
        }
        for (indexKept = 0; indexKept < 3; indexKept++) {
            shownActors[indexKept].statuses &= 0x1831;
            shownActors[indexKept].shownStatuses = shownActors[indexKept].statuses;
        }
        if (!(battleOutcome & 8)) {
            if (battleOutcome & 2) {
                if (!(battleOutcome & 0x40)) {
                    battleEndRounds = 30;
                    ShowBattleText(8);
                    battleEndMusicPending = 1;
                }
            } else if (battleOutcome & 4) {
                if (!(battleOutcome & 0x40)) {
                    battleEndRounds = 8;
                    for (indexKept = 0; indexKept < 3; indexKept++) {
                        battleActors[indexKept].forcedIdleAnimation = 14;
                    }
                }
            } else if (formationFlags & 8 && !(battleModeFlags & 0x100)) {
                for (indexKept = 0; indexKept < 3; indexKept++) {
                    battleActors[indexKept].forcedIdleAnimation = 12;
                }
                battleEndRounds = 49;
                victoryPosePending = 1;
            }
        }
        victoryMusicWanted = victoryPosePending | battleEndMusicPending;
        battleEndStep = 1;
    case 1:
        RunBattleAnimations();
        if (animationsDone) {
            animationsDone = 0;
            battleEndRound++;
            if (battleEndRound >= battleEndRounds) {
                battleEndRound = 0;
                battleEndStep = 2;
            }
        }
        battleEndWaitFrame = 1;
        break;
    case 2:
        switch (battleEndMusicStep) {
        case 0:
            if (victoryPosePending | battleEndMusicPending) {
                battleEndMusicStep = 1;
            } else {
                battleEndStep = 3;
                break;
            }
        case 1:
            RunBattleAnimations();
            if (animationsDone) {
                animationsDone = 0;
                battleEndMusicStep = 0;
            }
            battleEndWaitFrame = 1;
        }
        if (battleEndWaitFrame) {
            break;
        }
    case 3:
        if (!(specialBattleFlags & 8)) {
            QueueAnimNote(0, 0, 0, 0);
        }
        if (battleOutcome & 2) {
            battleExitFlags |= 1;
        } else if (battleOutcome & 0xc) {
            battleExitFlags |= 8;
        }
        for (indexKept = 0; indexKept < 6; indexKept++) {
            if (battleActors[indexKept + 4].kind != -1 && !(removedActors & 1 << indexKept + 4)) {
                break;
            }
        }
        if (indexKept == 6) {
            battleExitFlags |= 8;
        }
        battleEndStep = 4;
    case 4:
        RunBattleAnimations();
        if (animationsDone) {
            animationsDone = 0;
            ReturnReservedItems(10);
            for (member = 0; member < 3; member++) {
                ReturnReservedItems(member);
            }
            battleEndLastRound++;
            if (battleEndLastRound >= 16) {
                battleEndLastRound = 0;
                battleEndStep = 5;
            }
        }
        battleEndWaitFrame = 1;
        break;
    case 5:
        ShowBattleMessage(-1);
        for (indexKept = 0; indexKept < 320; indexKept++) {
            entry = &battleItems[indexKept];
            itemStock[indexKept] = 0xffff;
            if (entry->item != 0xffff) {
                itemStock[indexKept] = entry->item & 0x1ff | entry->count * 512 & 0xfe00;
            }
        }
        if (!(battleOutcome & 0xde) && !(specialBattleFlags & 0x20)) {
            screenAfterBattle = 4;
            for (indexKept = 0; indexKept < 6; indexKept++) {
                thisEnemyKind = formationEnemies[indexKept].enemy;
                if (thisEnemyKind != -1) {
                    enemyItems = (EnemyItemTable *)(thisEnemyKind * 184 + (int)sceneEnemies);
                    if (battleActors[indexKept + 4].statuses & 0x4001 && !(removedActors & 1 << indexKept + 4)) {
                        battleExp += battleActors[indexKept + 4].exp;
                        battleGil += battleActors[indexKept + 4].gil;
                        battleAp += enemyItems->ap;
                        if (!(actorTimers[indexKept + 4].flags & 0x11)) {
                            curDroppedItem = RollEnemyItem(enemyItems, 0, 0, 256);
                            if (curDroppedItem != 0xffff) {
                                for (curPlace = 0; curPlace < wonItemCount; curPlace++) {
                                    if (wonItems[curPlace].item == curDroppedItem) {
                                        wonItems[curPlace].count++;
                                        break;
                                    }
                                }
                                if (curPlace == wonItemCount) {
                                    wonItems[curPlace].item = curDroppedItem;
                                    wonItems[curPlace].count = 1;
                                    wonItemCount++;
                                }
                            }
                        }
                    }
                }
            }
            if (gilRate) {
                battleGil = battleGil * gilRate >> 4;
            }
            ClearNewMateria();
            for (indexKept = 0; indexKept < 3; indexKept++) {
                for (curPlace = 0; curPlace < 9; curPlace++) {
                    if (partyMembers[indexKept] == characterRecords[curPlace].character) {
                        thisExpShare = 0;
                        thisSavedCharacter = &characterRecords[curPlace];
                        memberRecord = (u8 *)(indexKept * 0x440 + (int)memberBattleRecords);
                        absentCharacters &= ~(1 << characterRecords[curPlace].character);
                        if (!(battleActors[indexKept].statuses & 0x4001)) {
                            GiveMateriaApAfterBattle(indexKept, battleAp);
                            thisExpShare = battleExp;
                            if (*memberRecord) {
                                thisExpShare = (u32)(thisExpShare * *memberRecord) >> 4;
                            }
                        }
                        GiveCharacterExp(thisSavedCharacter, thisExpShare, indexKept);
                        battleResults[indexKept].limitsLearned = UpdateLearnedLimits(thisSavedCharacter, partyActors[indexKept].enemiesBeaten, partyActors[indexKept].limitUses);
                        curNewEnemySkills = partyActors[indexKept].knownEnemySkills ^ partyActors[indexKept].firstEnemySkills;
                        if (curNewEnemySkills) {
                            SaveLearnedEnemySkills(thisSavedCharacter, curNewEnemySkills);
                        }
                    }
                }
            }
            GiveExpToAbsentMembers(absentCharacters);
        }
        SaveBattleStateToParty(mergedHpShare, mergedMpShare);
        StopBattleSounds();
        screenChangeStep = screenAfterBattle;
        if (screenChangeStep == 4) {
            InitBattleResults();
        }
        battleEndStep = 0;
        battleEndDone = 1;
    }
}
