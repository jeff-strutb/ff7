/* The battle records of the enemies. */
#include "ff7.h"
#include "../battle_records.h"

#define LIST_LINES 16
#define CONTROLLED_LINES 3              /* the attacks that a manipulated enemy can be made to use */
#define EMPTY_LINE 3

extern SceneView sceneView;
extern CommandLine enemyCommandLists[][LIST_LINES];

extern void RunActorAiScript(s32 unit, s32 script, s32 event);

/*
 * @routine batini 801B1E0C SetupEnemyActors
 * WHAT IT DOES: Fills the battle records of the enemies from the scene.
 * HOW: Clears what their scripts and timers keep. Each filled place gives the number of a kind of enemy, which
 *      is looked up among the scene's three. Enemies of one kind are counted, so that names can be told apart
 *      by a letter. The list a manipulated enemy shows gets its three attacks.
 * Entry: nothing. Exit: nothing.
 */
void SetupEnemyActors(void)
{
    ActorTimers *timers;
    BattleActor *actor;
    SceneEnemy *scene;
    CommandLine *line;
    CommandLine *empty;
    s16 kind;
    u16 attack;
    s32 targets;
    s32 count;
    s32 i;
    s32 j;
    s32 k;

    battleScriptVars.enemyActorMask = 0;
    for (i = 0; i < 3; i++) {
        battleWork.enemyKindCounts[i] = 0;
    }
    for (i = 0; i < ENEMIES; i++) {
        for (j = 0; j < 32; j++) {
            battleScriptVars.ownMemory[i + FIRST_ENEMY][j] = 0;
        }
    }
    for (i = 0; i < ENEMIES; i++) {
        timers = &battleWork.actorTimers[i + FIRST_ENEMY];
        actor = &battleScriptVars.battleActors[i + FIRST_ENEMY];
        kind = sceneView.view.formationEnemies[i].enemy;
        actor->kind = -1;
        actor->speciesNumber = NOTHING;
        actor->flags = 0;
        actor->statuses = 0;
        actor->aimBone = NOBODY;
        battleWork.heldActions[i + FIRST_ENEMY].priority = NOBODY;
        for (j = 0; j < 16; j++) {
            timers->statusTimers[j] = 0;
        }
        for (j = 0; j < 8; j++) {
            timers->statBonuses[j] = 0;
        }
        if (kind != -1) {
            actor->speciesNumber = kind;
            for (j = 0; j < 3; j++) {
                if (sceneView.enemyIds[j] == kind) {
                    break;
                }
            }
            battleWork.enemyKindCounts[j]++;
            kind = j;
            scene = &battleWork.sceneEnemies[kind];
            sceneView.view.formationEnemies[i].enemy = kind;
            actor->kind = kind;
            actor->maxHp = scene->hp;
            actor->hp = actor->maxHp;
            actor->maxMp = scene->mp;
            actor->mp = actor->maxMp;
            actor->attack = scene->attack;
            actor->magicAttack = scene->magicAttack;
            actor->defense = scene->defense * 2;
            actor->magicDefense = scene->magicDefense * 2;
            actor->evade = scene->evade;
            actor->speed = scene->speed;
            actor->luck = scene->luck;
            actor->level = scene->level;
            actor->backDamageRate = scene->backDamageRate;
            actor->gil = scene->gil;
            actor->exp = scene->exp;
            actor->hurtAnimation = 1;
            actor->enemyMark = 1;
            actor->defaultReaction = 2;
            actor->idleAnimation = 0;
            actor->statuses = 0;
            actor->previousStatuses = 0;
            actor->stolenGil = 0;
            actor->stolenItem = NOTHING;
            actor->flags = sceneView.view.formationEnemies[i].startFlags & 0x1F;
            actor->row = sceneView.view.formationEnemies[i].row;
            timers->enemy = scene;
            timers->accessoryEffect = NOBODY;
            timers->standIn = NOBODY;
            timers->sameKindNumber = NOBODY;
            timers->statusImmunity = ~scene->openStatuses;
            battleScriptVars.enemyActorMask |= 1 << (i + FIRST_ENEMY);
            actor->nameNumber = 0;
            for (j = 0; j < i; j++) {
                if (battleScriptVars.battleActors[j + FIRST_ENEMY].speciesNumber == actor->speciesNumber) {
                    actor->nameNumber++;
                }
            }
            count = CONTROLLED_LINES;
            for (j = 0; j < count; j++) {
                line = &enemyCommandLists[i][j];
                attack = scene->controlledAttacks[j];
                line->id = NOBODY;
                line->menu = 0;
                line->targetFlags = 0;
                line->lock = EMPTY_LINE;
                if (attack != NOTHING) {
                    for (k = 0; k < 32; k++) {
                        if (battleWork.sceneAttackIds[k] == attack) {
                            targets = battleWork.sceneAttacks[k].targetFlags;
                            if (targets) {
                                targets ^= 2;
                            }
                            line->id = k;
                            line->targetFlags = targets;
                            line->lock = 0;
                            break;
                        }
                    }
                }
            }
            for (j = count; j < LIST_LINES; j++) {
                empty = &enemyCommandLists[i][j];
                empty->id = NOBODY;
                empty->menu = 0;
                empty->targetFlags = 0;
                empty->lock = EMPTY_LINE;
            }
            timers->flags = 0;
        }
    }
    for (i = 0; i < ENEMIES; i++) {
        if (battleWork.enemyKindCounts[sceneView.view.formationEnemies[i].enemy] > 1) {
            battleWork.actorTimers[i + FIRST_ENEMY].sameKindNumber = battleScriptVars.battleActors[i + FIRST_ENEMY].nameNumber;
        }
    }
}

/*
 * @routine batini 801B2308 RunEnemyStartScripts
 * WHAT IT DOES: Runs the start scripts of the enemies and keeps what they have changed.
 * HOW: The flags, the standing animation and the statuses go to the places the drawing part reads.
 * Entry: nothing. Exit: nothing.
 */
void RunEnemyStartScripts(void)
{
    s32 i;

    for (i = 0; i < ENEMIES; i++) {
        if (sceneView.view.formationEnemies[i].enemy != -1) {
            RunActorAiScript(i + FIRST_ENEMY, 0, 0);
        }
    }
    for (i = 0; i < ENEMIES; i++) {
        sceneView.view.formationEnemies[i].startFlags = battleScriptVars.battleActors[i + FIRST_ENEMY].flags;
        sceneView.view.shownActors[i + FIRST_ENEMY].idleAnimation = battleScriptVars.battleActors[i + FIRST_ENEMY].idleAnimation;
        battleScriptVars.battleActors[i + FIRST_ENEMY].previousStatuses = battleScriptVars.battleActors[i + FIRST_ENEMY].statuses;
    }
}
