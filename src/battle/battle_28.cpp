#include "game.h"

/* WHAT IT DOES: Fills the battle records of the six enemies from the data of the scene.
 * HOW: First clears the script variables and the timers of all six. Defence values are doubled.
 *      Enemies of the same kind are numbered; the number is shown only when there is more than
 *      one. For each enemy the list of the attacks it can be told to use while manipulated is
 *      made: up to three, looked up among the attacks of the scene, and thirteen empty places.
 * Entry: none.
 * Exit: nothing; the actor records, timers, command lists and the mask of enemies are set. */
/* @implements 0x005D0600 ff7 SetupEnemyActors */
void SetupEnemyActors(void)
{
    EmptyCommandEntry *ownEmptyEntry;
    int targetRulesWord;
    int sceneAttack;
    u16 thisAttackNumber;
    EnemyCommandEntry *entryKept;
    SceneEnemy *enemyData;
    int toldAttacksNow;
    s16 enemyNumber;
    BattleActor *battleActor;
    ActorTimers *theTimers;
    int i;
    int slot;
    int spareValue;

    spareValue = 0;
    enemyActorMask = 0;
    for (slot = 0; slot < 3; slot++) {
        enemyKindCounts[slot] = 0;
    }
    for (slot = 0; slot < 6; slot++) {
        for (i = 0; i < 32; i++) {
            *(int *)((char *)actorScriptVars + (slot + 4) * 128 + i * 4) = 0;
        }
    }
    for (slot = 0; slot < 6; slot++) {
        theTimers = &actorTimers[slot + 4];
        battleActor = &battleActors[slot + 4];
        enemyNumber = formationEnemies[slot].enemy;
        battleActor->kind = 255;
        battleActor->enemyId = 0xffff;
        battleActor->flags = 0;
        battleActor->statuses = 0;
        battleActor->aimBone = 255;
        enemyMarkers[slot].marker = 255;
        for (i = 0; i < 16; i++) {
            *(u8 *)((char *)theTimers + i + 16) = 0;
        }
        for (i = 0; i < 8; i++) {
            *(u8 *)((char *)theTimers + i + 32) = 0;
        }
        if (enemyNumber != -1) {
            battleActor->enemyId = enemyNumber;
            for (i = 0; i < 3; i++) {
                if (sceneEnemyIds[i] == enemyNumber) {
                    break;
                }
            }
            enemyKindCounts[i]++;
            enemyNumber = i;
            enemyData = (SceneEnemy *)(enemyNumber * 184 + (int)sceneEnemies);
            formationEnemies[slot].enemy = enemyNumber;
            battleActor->kind = enemyNumber;
            battleActor->maxHp = enemyData->maxHp;
            battleActor->hp = battleActor->maxHp;
            battleActor->maxMp = enemyData->maxMp;
            battleActor->mp = *(s16 *)&battleActor->maxMp;
            battleActor->attack = enemyData->attack;
            battleActor->magicAttack = enemyData->magicAttack;
            battleActor->defense = enemyData->defense * 2;
            battleActor->magicDefense = enemyData->magicDefense * 2;
            battleActor->evade = enemyData->evade;
            battleActor->speed = enemyData->speed;
            battleActor->luck = enemyData->luck;
            battleActor->level = enemyData->level;
            battleActor->backDamageRate = enemyData->backDamageRate;
            battleActor->gil = enemyData->gil;
            battleActor->exp = enemyData->exp;
            battleActor->hurtAnimation = 1;
            battleActor->enemyMark = 1;
            battleActor->evadeAnimation = 2;
            battleActor->idleAnimation = 0;
            battleActor->statuses = 0;
            battleActor->previousStatuses = 0;
            battleActor->stolenGil = 0;
            battleActor->stolenItem = 0xffff;
            battleActor->flags = formationEnemies[slot].startFlags & 0x1f;
            battleActor->row = formationEnemies[slot].row;
            theTimers->enemy = enemyData;
            theTimers->accessoryEffect = 255;
            theTimers->replacementActor = 255;
            theTimers->sameKindNumber = 255;
            theTimers->statusImmunity = ~enemyData->possibleStatuses;
            enemyActorMask |= 1 << slot + 4;
            battleActor->nameNumber = 0;
            for (i = 0; i < slot; i++) {
                if (battleActors[i + 4].enemyId == battleActor->enemyId) {
                    battleActor->nameNumber++;
                }
            }
            toldAttacksNow = 3;
            for (i = 0; i < toldAttacksNow; i++) {
                entryKept = (EnemyCommandEntry *)((int)enemyCommandLists + slot * 96 + i * 6);
                thisAttackNumber = *(s16 *)((char *)enemyData + i * 2 + 148);
                entryKept->attackIndex = 255;
                entryKept->clearedValue = 0;
                entryKept->targetFlags = 0;
                entryKept->restrictions = 3;
                if (thisAttackNumber != 0xffff) {
                    for (sceneAttack = 0; sceneAttack < 32; sceneAttack++) {
                        if (sceneAttackIds[sceneAttack] == thisAttackNumber) {
                            targetRulesWord = sceneAttackTargetRules[sceneAttack].targetFlags;
                            if (targetRulesWord) {
                                targetRulesWord ^= 2;
                            }
                            entryKept->attackIndex = sceneAttack;
                            entryKept->targetFlags = targetRulesWord;
                            entryKept->restrictions = 0;
                            break;
                        }
                    }
                }
            }
            for (i = toldAttacksNow; i < 16; i++) {
                ownEmptyEntry = (EmptyCommandEntry *)((int)enemyCommandLists + slot * 96 + i * 6);
                ownEmptyEntry->attackIndex = 255;
                ownEmptyEntry->clearedValue = 0;
                ownEmptyEntry->targetFlags = 0;
                ownEmptyEntry->restrictions = 3;
            }
            theTimers->flags = 0;
        }
    }
    for (slot = 0; slot < 6; slot++) {
        if (enemyKindCounts[formationEnemies[slot].enemy] > 1) {
            actorTimers[slot + 4].sameKindNumber = battleActors[slot + 4].nameNumber;
        }
    }
}

/* WHAT IT DOES: Runs the start scripts of the enemies and saves their flags.
 * HOW: Runs all scripts first, then notes the flags, the idle animation and the statuses they
 *      have set.
 * Entry: none.
 * Exit: nothing; the scripts have run and the start values are kept. */
/* @implements 0x005D0B4F ff7 RunEnemyStartScripts */
void RunEnemyStartScripts(void)
{
    int slot;

    for (slot = 0; slot < 6; slot++) {
        if (formationEnemies[slot].enemy != -1) {
            RunActorAiScript(slot + 4, 0, 0);
        }
    }
    for (slot = 0; slot < 6; slot++) {
        formationEnemies[slot].startFlags = battleActors[slot + 4].flags;
        shownActors[slot + 4].idleAnimation = battleActors[slot + 4].idleAnimation;
        battleActors[slot + 4].previousStatuses = battleActors[slot + 4].statuses;
    }
}
