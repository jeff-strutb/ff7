/* The start of a battle: everything is set up here, and again in part for the next battle of a row. */
#include "ff7.h"
#include "../battle_records.h"

#define EVEN_FULL 0xE000               /* the gauge of the luckiest when nobody has an advantage */
#define AMBUSH_FULL 0xF000
#define READY 0xFFFE
#define SETUP_TEXT 126                  /* the text that holds two signs to count from */

extern s32 battleLetterACode;
extern s32 digitZeroChar;
extern u16 battleTimeStopped;
extern s32 startMessage;
extern s32 multiPartyBattleFlags;
extern PartyBattles experience_count;
extern SceneView sceneView;

extern s32 VSync(s32 mode);
extern u8 BattleRandomBelow(s32 limit);
extern void SeedBattleRandom(s32 seed);
extern u8 *GetUnpackedBattleText(s32 text);
extern void UpdatePartyWideBonuses(void);
extern void UpdateCharacterStats(s32 member);
extern void ComputeMemberStats(s32 member);
extern void BuildCommandStepIndex(void);
extern void StartLuckySevens(void);
extern void ClearAnimQueue(void);
extern void RunBattleAnimations(void);
extern void CopyHpMpToDisplay(void);
extern void UpdateTargetMasks(void);
extern void ClearReservedItems(void);
extern void QueueSupportReactions(s32 member, s32 on);
extern void RunFormationScripts(void);
extern void ClearBattleEvents(void);
extern void QueueBattleEvent(s32 queue, s32 unit, s32 job, s32 value);
extern void BuildDamageStepIndex(void);
extern void UpdateActorTimeSteps(s32 unit);
extern void QueueStatusRefresh(s32 unit);
extern u16 AiRandomWord(void);
extern void ShowBattleMessage(s16 text);
extern void SetupPartyActors(void);
extern void RefreshPartyBetweenBattles(void);
extern void RunPartyStartScripts(void);
extern void LimitMenuToFirstCommand(s32 member);
extern void ApplyBattleFormationType(void);
extern void LoadBattleItems(void);
extern void SetupEnemyActors(void);
extern void RunEnemyStartScripts(void);
extern void LoadBattleScene(s32 battle, void (*wait)(void));
void SetStartGauges(void);
void SetBattleTimeStep(s32 speed);

/*
 * @routine batini 801B0050 SetupBattle
 * WHAT IT DOES: Sets up a battle.
 * HOW: Works out the party's values, empties the queues, reads the scene, fills the records of the party and
 *      of the enemies and runs their start scripts. In the last duel only the first command stays. When
 *      several parties fight, each group of enemies keeps the HP that another party has left it.
 * Entry: the number of the battle. Exit: nothing.
 */
void SetupBattle(s32 battle)
{
    BattleActor *actor;
    u8 *signs;
    s32 party;
    s32 met;
    s32 i;

    SeedBattleRandom(VSync(-1));
    VSync(-1);
    for (i = 0; i < PARTY; i++) {
        ComputeMemberStats(i);
        UpdateCharacterStats(i);
    }
    UpdatePartyWideBonuses();
    signs = GetUnpackedBattleText(SETUP_TEXT);
    digitZeroChar = signs[0];
    battleLetterACode = signs[1];
    ClearAnimQueue();
    BuildCommandStepIndex();
    BuildDamageStepIndex();
    for (i = 0; i < ACTIONS; i++) {
        battleWork.queuedActions[i].priority = NOBODY;
    }
    for (i = 0; i < UNITS; i++) {
        battleWork.heldActions[i].priority = NOBODY;
    }
    for (i = 0; i < 2; i++) {
        battleWork.lastCommands[i].actor = -1;
    }
    ClearBattleEvents();
    startMessage = -1;
    ShowBattleMessage(-1);
    for (i = 0; i < UNITS; i++) {
        battleScriptVars.battleActors[i].kind = -1;
        battleScriptVars.battleActors[i].size = 16;
    }
    ClearReservedItems();
    SetupPartyActors();
    LoadBattleItems();
    LoadBattleScene(battle, NULL);
    SetupEnemyActors();
    SetBattleTimeStep(savedGame.battleSpeed);
    battleWork.waitMode = (savedGame.optionFlags & 0xC0) >> 6;
    for (i = 0; i < UNITS; i++) {
        actor = &battleScriptVars.battleActors[i];
        UpdateActorTimeSteps(i);
        if (actor->kind != -1) {
            battleScriptVars.presentActors |= 1 << i;
        }
    }
    battleScriptVars.battleFormationNumber = battle;
    battleScriptVars.battleFormationCopy = sceneView.view.battleFormation;
    ApplyBattleFormationType();
    UpdateTargetMasks();
    RunPartyStartScripts();
    RunEnemyStartScripts();
    RunFormationScripts();
    UpdateTargetMasks();
    SetStartGauges();
    CopyHpMpToDisplay();
    battleTimeStopped |= 1;
    for (i = 0; i < PARTY; i++) {
        QueueSupportReactions(i, 1);
    }
    if (battleScriptVars.specialBattleFlags & 8) {
        SetBattleTimeStep(128);
        battleWork.waitMode = 0;
        for (i = 0; i < PARTY; i++) {
            LimitMenuToFirstCommand(i);
        }
    } else {
        StartLuckySevens();
    }
    if (battleScriptVars.specialBattleFlags & 4) {
        if (!(multiPartyBattleFlags & 4)) {
            multiPartyBattleFlags |= 4;
            experience_count.metEnemies = -1;
        }
        experience_count.enemyParty = battleScriptVars.enemyParty;
        party = experience_count.enemyParty;
        met = 1 << party * ENEMIES;
        for (i = 0; i < ENEMIES; i++) {
            if (experience_count.metEnemies & met) {
                experience_count.metEnemies &= ~met;
            } else if (battleScriptVars.battleActors[i + FIRST_ENEMY].kind != -1) {
                battleScriptVars.battleActors[i + FIRST_ENEMY].hp = experience_count.enemyHp[party][i];
                if (!battleScriptVars.battleActors[i + FIRST_ENEMY].hp) {
                    battleScriptVars.battleActors[i + FIRST_ENEMY].statuses |= DEAD;
                    battleScriptVars.battleActors[i + FIRST_ENEMY].previousStatuses |= DEAD;
                    battleScriptVars.battleActors[i + FIRST_ENEMY].flags &= ~0x18;
                }
            }
            met <<= 1;
        }
        UpdateTargetMasks();
    }
}

/*
 * @routine batini 801B0490 SetupNextBattle
 * WHAT IT DOES: Sets up the next battle of a row, with the same party.
 * HOW: Drops the actions of the enemies, or in the arena those of everybody, and brings the party up to date
 *      there. The pictures run on while the scene is read. The gauges of the enemies start half full or more.
 * Entry: the number of the battle. Exit: nothing.
 */
void SetupNextBattle(s32 battle)
{
    BattleActor *actor;
    s32 firstDropped;
    s32 i;

    firstDropped = FIRST_ENEMY;
    if (sceneView.view.arenaBattlesWon) {
        firstDropped = 0;
        QueueBattleEvent(TO_MENU, 0, 15, 0);
        QueueBattleEvent(TO_MENU, 0, 14, 0);
    }
    for (i = 0; i < ACTIONS; i++) {
        if (battleWork.queuedActions[i].actor >= firstDropped) {
            battleWork.queuedActions[i].actor = -1;
        }
    }
    for (i = 0; i < PARTY; i++) {
        battleWork.partyActors[i].manipulatedEnemy = 0;
    }
    if (sceneView.view.arenaBattlesWon) {
        RefreshPartyBetweenBattles();
    }
    LoadBattleScene(battle, RunBattleAnimations);
    SetupEnemyActors();
    battleScriptVars.presentActors = 0;
    for (i = 0; i < UNITS; i++) {
        actor = &battleScriptVars.battleActors[i];
        UpdateActorTimeSteps(i);
        if (actor->kind != -1) {
            battleScriptVars.presentActors |= 1 << i;
        }
    }
    battleScriptVars.battleFormationNumber = battle;
    battleScriptVars.battleFormationCopy = sceneView.view.battleFormation;
    ApplyBattleFormationType();
    UpdateTargetMasks();
    RunEnemyStartScripts();
    UpdateTargetMasks();
    for (i = FIRST_ENEMY; i < UNITS; i++) {
        battleWork.actorTimers[i].gauge = (BattleRandomBelow(64) + 128) << 8;
        QueueStatusRefresh(i);
    }
}

/*
 * @routine batini 801B0668 SetStartGauges
 * WHAT IT DOES: Gives every unit's turn gauge the value it starts with.
 * HOW: Each rolls a number and the highest comes to seven eighths. In an ambush the party starts empty and the
 *      enemies are nearly full, otherwise the party is full and the enemies have an eighth of their roll. In
 *      the last duel the party is full and the enemy empty.
 * Entry: nothing. Exit: nothing.
 */
void SetStartGauges(void)
{
    s32 gauges[UNITS];
    s32 active;
    s32 highest;
    s32 roll;
    s32 i;

    highest = 0;
    active = sceneView.view.activeActors;
    for (i = 0; i < UNITS; i++) {
        roll = 0;
        battleWork.actorTimers[i].gauge = 0;
        if (active & 1 << i) {
            roll = AiRandomWord() >> 1;
            if (highest < roll) {
                highest = roll;
            }
        }
        gauges[i] = roll;
    }
    for (i = 0; i < UNITS; i++) {
        if (active & 1 << i) {
            switch (battleWork.battleAttackType) {
            case 0:
            case 5:
                gauges[i] += EVEN_FULL - highest;
                break;
            case 2:
            case 4:
                if (i < FIRST_ENEMY) {
                    gauges[i] = 0;
                } else {
                    gauges[i] += AMBUSH_FULL - highest;
                }
                break;
            default:
                if (i < FIRST_ENEMY) {
                    gauges[i] = READY;
                } else {
                    gauges[i] >>= 3;
                }
                break;
            }
            if (battleScriptVars.specialBattleFlags & 8) {
                if (i < PARTY) {
                    gauges[i] = READY;
                } else {
                    gauges[i] = 0;
                }
            }
            battleWork.actorTimers[i].gauge = gauges[i];
        }
    }
    for (i = 0; i < PARTY; i++) {
        memberBattleRecords[i].turnGauge = battleWork.actorTimers[i].gauge;
    }
}

/*
 * @routine batini 801B085C SetBattleTimeStep
 * WHAT IT DOES: Sets how fast the battle's time goes.
 * HOW: From 240 frames for a turn at the fastest up to nearly 1200 at the slowest.
 * Entry: the battle speed of the options. Exit: nothing.
 */
void SetBattleTimeStep(s32 speed)
{
    s32 frames;

    frames = 120;
    frames += speed * 8 * 60 / 256;
    battleWork.battleTimeStep = 0x10000 / (frames * 2);
}
