#include "game.h"

/* WHAT IT DOES: Makes everything ready for a battle: party, enemies, items, scripts, clocks and
 *      turn gauges.
 * HOW: The values of the members are worked out first, then the queues are emptied, the scene
 *      is loaded and the enemies are made. The start scripts of both sides run before the
 *      gauges are set, and the sneak attack materia gets its chance. In the final duel the menu
 *      has only its first command and the battle speed is fixed. Between the parties of a
 *      battle with several parties, enemies keep their HP; enemies that were killed stay dead.
 * Entry: the number of the formation.
 * Exit: nothing; battleSetupDone is 1. */
/* @implements 0x00437D20 ff7 SetupBattle */
void SetupBattle(int formation)
{
    int thisPartyNumber;
    int enemyBit;
    BattleActor *battleActor;
    int i;
    GameText *thisLetters;
    int neverRead;

    SeedBattleRandom(rand());
    neverRead = 0;
    for (i = 0; i < 3; i++) {
        ComputeMemberStats(i);
        UpdateCharacterStats(i);
    }
    UpdatePartyWideBonuses();
    thisLetters = GetUnpackedBattleText(126);
    digitZeroChar = *(s8 *)thisLetters;
    battleLetterACode = *(s8 *)((char *)thisLetters + 1);
    ClearAnimQueue();
    BuildCommandStepIndex();
    BuildDamageStepIndex();
    for (i = 0; i < 64; i++) {
        actionQueue[i].priority = 255;
    }
    for (i = 0; i < 10; i++) {
        heldActions[i].priority = 255;
    }
    for (i = 0; i < 2; i++) {
        lastCommands[i].actor = 255;
    }
    ClearBattleEvents();
    startMessage = -1;
    ShowBattleMessage(startMessage);
    for (i = 0; i < 10; i++) {
        battleActors[i].kind = 255;
        battleActors[i].sizeInSixteenths = 16;
    }
    ClearItemReservations();
    SetupPartyActors();
    LoadBattleItems();
    LoadBattleScene(formation, 0);
    sceneLoadDone = 0;
    SetupEnemyActors();
    SetBattleTimeStep(battleSpeed);
    turnWaitMode = (optionFlags & 0xc0) >> 6;
    for (i = 0; i < 10; i++) {
        battleActor = &battleActors[i];
        UpdateActorTimeSteps(i);
        if (battleActor->kind != -1) {
            presentActors |= 1 << i;
        }
    }
    battleFormationNumber = formation;
    formationForScripts = battleFormation;
    ApplyBattleFormationType();
    UpdateTargetMasks();
    RunPartyStartScripts();
    RunEnemyStartScripts();
    RunFormationScripts();
    UpdateTargetMasks();
    SetStartGauges();
    CopyHpMpToDisplay();
    battleTimeStopped |= 1;
    for (i = 0; i < 3; i++) {
        QueueSupportReactions(i, 1);
    }
    if (specialBattleFlags & 8) {
        SetBattleTimeStep(128);
        turnWaitMode = 0;
        for (i = 0; i < 3; i++) {
            LimitMenuToFirstCommand(i);
        }
    } else {
        StartLuckySevens();
    }
    if (specialBattleFlags & 4) {
        if (!(multiPartyBattleFlags & 4)) {
            multiPartyBattleFlags |= 4;
            shownExp[0] = -1;
        }
        multiPartyNumber = battleScriptValue;
        thisPartyNumber = multiPartyNumber;
        enemyBit = 1 << thisPartyNumber * 6;
        for (i = 0; i < 6; i++) {
            if (shownExp[0] & enemyBit) {
                shownExp[0] &= ~enemyBit;
            } else if (battleActors[i + 4].kind != -1) {
                battleActors[i + 4].hp = *(int *)((char *)multiPartyEnemyHp + thisPartyNumber * 24 + i * 4);
                if (!battleActors[i + 4].hp) {
                    battleActors[i + 4].statuses |= 1;
                    battleActors[i + 4].previousStatuses |= 1;
                    battleActors[i + 4].flags &= ~0x18;
                }
            }
            enemyBit *= 2;
        }
        UpdateTargetMasks();
    }
    battleSetupDone = 1;
}

/* WHAT IT DOES: Makes the next battle of a row ready while the party stays as it is.
 * HOW: Has to be called until battleSetupDone is 1. First all actions of the enemies are struck
 *      from the queue; in the arena those of the members too. While the scene loads, the
 *      animations go on. Then the new enemies are made, their start scripts run and their turn
 *      gauges start between a half and three quarters.
 * Entry: the number of the formation.
 * Exit: nothing. */
/* @implements 0x00438145 ff7 SetupNextBattle */
void SetupNextBattle(int formation)
{
    BattleActor *battleActor;
    int i;
    int firstActor;

    switch (nextBattleSetupStep) {
    case 0:
        firstActor = 4;
        if (arenaBattlesWon) {
            firstActor = 0;
            QueueBattleEvent(0, 0, 15, 0);
            QueueBattleEvent(0, 0, 14, 0);
        }
        for (i = 0; i < 64; i++) {
            if (actionQueue[i].actor >= firstActor) {
                actionQueue[i].actor = 255;
            }
        }
        for (i = 0; i < 3; i++) {
            partyActors[i].manipulatedEnemy = 0;
        }
        if (arenaBattlesWon) {
            RefreshPartyBetweenBattles();
        }
        nextBattleSetupStep = 1;
    case 1:
        LoadBattleScene(formation, (int)RunBattleAnimations);
        if (sceneLoadDone) {
            sceneLoadDone = 0;
            nextBattleSetupStep = 2;
        } else {
            break;
        }
    case 2:
        SetupEnemyActors();
        presentActors = 0;
        for (i = 0; i < 10; i++) {
            battleActor = &battleActors[i];
            UpdateActorTimeSteps(i);
            if (battleActor->kind != -1) {
                presentActors |= 1 << i;
            }
        }
        battleFormationNumber = formation;
        formationForScripts = battleFormation;
        ApplyBattleFormationType();
        UpdateTargetMasks();
        RunEnemyStartScripts();
        UpdateTargetMasks();
        for (i = 4; i < 10; i++) {
            actorTimers[i].gauge = (BattleRandomBelow(64) + 128) * 256;
            QueueStatusRefresh(i);
        }
        nextBattleSetupStep = 0;
        battleSetupDone = 1;
        break;
    default:
        nextBattleSetupStep = 0;
        battleSetupDone = 1;
    }
}

/* WHAT IT DOES: Sets the turn gauges at the start of a battle.
 * HOW: Each actor that can act gets a random number up to 0x7FFF. In a normal battle all are
 *      raised by the same amount so that the highest stands at 0xE000. In a back attack or a
 *      pincer attack the party starts at zero and the enemies come up to 0xF000. In all other
 *      cases the party starts full and the enemies with an eighth of their number. In the final
 *      duel only the party starts full.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00438365 ff7 SetStartGauges */
void SetStartGauges(void)
{
    int startValue;
    int actor;
    int peak;
    int canAct;
    int gauges[10];

    peak = 0;
    canAct = activeActors;
    for (actor = 0; actor < 10; actor++) {
        startValue = 0;
        actorTimers[actor].gauge = 0;
        if (canAct & 1 << actor) {
            startValue = AiRandomWord() >> 1;
            if (peak < startValue) {
                peak = startValue;
            }
        }
        gauges[actor] = startValue;
    }
    for (actor = 0; actor < 10; actor++) {
        if (canAct & 1 << actor) {
            switch (battleAttackType) {
            case 0:
            case 5:
                gauges[actor] += 0xe000 - peak;
                break;
            case 2:
            case 4:
                if (actor < 4) {
                    gauges[actor] = 0;
                } else {
                    gauges[actor] += 0xf000 - peak;
                }
                break;
            default:
                if (actor < 4) {
                    gauges[actor] = 0xfffe;
                } else {
                    gauges[actor] >>= 3;
                }
            }
            if (specialBattleFlags & 8) {
                if (actor < 3) {
                    gauges[actor] = 0xfffe;
                } else {
                    gauges[actor] = 0;
                }
            }
            actorTimers[actor].gauge = gauges[actor];
        }
    }
    for (actor = 0; actor < 3; actor++) {
        memberStats[actor].shownTurnGauge = actorTimers[actor].gauge;
    }
}

/* WHAT IT DOES: Works out from the battle speed how much battle time passes in a frame.
 * HOW: The divisor is twice 120 plus 1.875 times the speed: a higher setting makes the battle
 *      slower.
 * Entry: the battle speed, 0 to 255.
 * Exit: nothing; battleTimeStep is set. */
/* @implements 0x0043853C ff7 SetBattleTimeStep */
void SetBattleTimeStep(int speed)
{
    int divisor;

    divisor = 120;
    divisor += speed * 8 * 60 / 256;
    battleTimeStep = 0x10000 / (divisor * 2);
}
