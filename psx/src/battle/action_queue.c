/* The queue of actions: which one is next, and how one is carried out from its first step to its last. */
#include "ff7.h"
#include "battle_rules.h"

#define DEAD 0x1
#define FROG 0x800
#define SILENT 0x80
#define MANIPULATED 0x400000
#define BERSERK 0x800000
#define CANNOT_REACT 0x2404404
#define ALL_SEVENS 7777
#define LAST_STEP 31

typedef struct {
    u8 anim;                            /* 0x0 */
    u8 formula;                         /* 0x1 */
    u16 flags;                          /* 0x2 */
} CommandStart;

typedef struct {
    s32 from;                           /* 0x0 */
    s32 to;                             /* 0x4 */
} CommandKind;

extern const CommandStart commandStarts[];
extern const u8 commandSteps[];
extern const CommandKind effectKindChanges[];
extern s32 commandStepStarts[];
extern void (*commandStepRoutines[])(void);
extern void NextRandomStream(void);
extern void CancelActorActions(s32 unit, s32 priority);

/*
 * @routine battle 800A1798 ExecuteAction
 * WHAT IT DOES: Carries out one action.
 * HOW: Clears the work record and fills it from the action, the command's tables and the actor. A repeat
 *      takes its kept link and pays nothing. A party member's list line gives the use to pay and the link.
 *      The steps of the command then run one by one; a step ends the action when it sets a message. After
 *      them the action is kept for a mime, a counter action is queued, and the scripts of the units that
 *      fell or were hit are run. At last units with 7777 HP get their attacks and the actor's turn is counted.
 * Entry: the action; its command loses the repeat bit. Exit: nothing.
 */
void ExecuteAction(QueuedAction *action)
{
    s32 i;
    s32 j;
    s32 unit;
    s32 link;
    s32 step;
    s32 place;
    s32 turn;
    s32 open;
    s32 hit;
    s32 hurt;
    s32 killed;
    s16 args[2];
    CommandLine *lines;

    battleWork.clearedPerAction = 0;
    NextRandomStream();
    if (action->priority >= 2) {
        battleWork.reactedActors = 1 << action->actor;
    }
    battleScriptVars.lastCommandId = action->command & 0x3F;
    battleScriptVars.lastArgument = action->argument & 0xFFFF;
    if (action->priority > 0) {
        for (i = 0; i < UNITS; i++) {
            RunActorAiScript(i, 7, 0);
        }
    }
    for (i = 0; i < 256; i++) {
        ((s32 *)currentAttack)[i] = 0;
    }
    unit = action->actor;
    link = -1;
    if (action->command & 0x40) {
        for (i = 0; i < 2; i++) {
            if (battleWork.partyActors[unit].repeatLinks[i] != NOTHING) {
                link = battleWork.partyActors[unit].repeatLinks[i];
                battleWork.partyActors[unit].repeatLinks[i] = NOTHING;
                break;
            }
        }
    }
    action->command &= 0x3F;
    if (unit < PARTY && battleScriptVars.battleActors[unit].statuses & FROG && action->command == GetFirstCommand(unit)) {
        action->command = 1;
        action->targets = PickRandomBit(action->targets);
    }
    currentAttack->attacker = unit;
    currentAttack->command = action->command;
    currentAttack->requestedAction = action->argument & 0xFFFF;
    currentAttack->targetMask = action->targets;
    currentAttack->attackerLevel = battleScriptVars.battleActors[unit].level;
    currentAttack->attackerStatus = battleScriptVars.battleActors[unit].statuses;
    currentAttack->eventKind = 1;
    currentAttack->attackerScript = commandStarts[currentAttack->command].anim;
    currentAttack->damageFormula = commandStarts[currentAttack->command].formula;
    currentAttack->actionFlags = commandStarts[currentAttack->command].flags;
    currentAttack->magicMenuSlot = -1;
    currentAttack->sounds[0] = -1;
    currentAttack->sounds[1] = -1;
    currentAttack->sounds[2] = -1;
    currentAttack->impactEffect = -1;
    currentAttack->attackerEnemyIndex = -1;
    currentAttack->attackFlags = -1;
    currentAttack->cameraSingleTarget = -1;
    currentAttack->cameraManyTargets = -1;
    currentAttack->specialRoutine = -1;
    currentAttack->failText = -1;
    currentAttack->closingText = -1;
    currentAttack->attackerBit = 1 << unit;
    currentAttack->chosenTargets = currentAttack->targetMask;
    currentAttack->actionNameId = currentAttack->requestedAction;
    currentAttack->runsLeft = 1;
    currentAttack->statusChance = 255;
    for (i = 0; i < 8; i++) {
        currentAttack->reactions[i] = NOBODY;
    }
    if (currentAttack->chosenTargets == 0) {
        if (unit < PARTY) {
            currentAttack->actionFlags |= 0x200;
        }
    } else {
        if (CountBits(currentAttack->chosenTargets) > 1) {
            currentAttack->actionFlags |= 0x200;
        }
    }
    currentAttack->targetFlags = 255;
    if (currentAttack->command < 32) {
        currentAttack->targetFlags = commandRecords[currentAttack->command].targetFlags;
    }
    if (link != -1) {
        if (link >> 8) {
            SetAttackSupportEffect(link >> 8);
        }
        currentAttack->pairedBonuses = link & 0xFF;
        currentAttack->actionFlags |= 0x400000;
    }
    if (unit < PARTY) {
        FindAttackMagicSlot(unit);
        lines = memberBattleRecords[unit].commands;
        if (!(currentAttack->actionFlags & 0x400000)) {
            for (i = 0; i < 16; i++) {
                if (lines[i].id == currentAttack->command) {
                    if (battleWork.currentAction.priority >= 5) {
                        currentAttack->pairedBonuses = lines[i].link;
                    }
                    switch (currentAttack->command) {
                    case 5:
                    case 6:
                    case 9:
                    case 10:
                    case 11:
                    case 17:
                        if (currentAttack->actionFlags & 0x200) {
                            if (lines[i].allUses) {
                                lines[i].allUses--;
                                QueueBattleEvent(TO_RULES, unit, 21, 1);
                            } else {
                                currentAttack->actionFlags |= 0x100000;
                            }
                        }
                        currentAttack->targetFlags = lines[i].targetFlags;
                    }
                    break;
                }
            }
        }
    }
    if (battleWork.actorTimers[unit].flags & 0x80) {
        battleWork.actorTimers[unit].flags &= 0x7F;
        if (battleWork.actorTimers[unit].shownHp == ALL_SEVENS) {
            battleWork.messageText = 81;
            battleWork.messageTime = 47;
        }
    }
    currentAttack->effectKind = currentAttack->command;
    for (i = 0; i < 3; i++) {
        if (currentAttack->effectKind == effectKindChanges[i].from) {
            currentAttack->effectKind = effectKindChanges[i].to;
        }
    }
    if (currentAttack->command < 32) {
        currentAttack->cameraSingleTarget = commandRecords[currentAttack->command].cameraOne;
        currentAttack->cameraManyTargets = commandRecords[currentAttack->command].cameraMany;
    }
    if (unit >= FIRST_ENEMY) {
        currentAttack->attackerEnemyIndex = battleSetup.formationEnemies[unit - FIRST_ENEMY].enemy;
    }
    if (battleWork.actorTimers[unit].flags & 4) {
        args[0] = unit;
        ShowBattleTextWithValues(unit, 122, 1, args);
        battleWork.actorTimers[unit].flags &= 0xFB;
    }
    place = commandStepStarts[currentAttack->command];
    while ((step = commandSteps[place++]) != LAST_STEP) {
        commandStepRoutines[step]();
        if (battle_error >= 0) {
            return;
        }
    }
    KeepLastKillFlag();
    if (unit < PARTY && currentAttack->command != 12 && currentAttack->command < 32) {
        turn = battleWork.actorTimers[unit].turns;
        for (j = 0; j < 2; j++) {
            if (action->priority != 3 && (battleWork.lastCommands[j].actor != unit || battleWork.lastCommands[j].order != turn || currentAttack->command < 21)) {
                battleWork.lastCommands[j].actor = unit;
                battleWork.lastCommands[j].order = turn;
                battleWork.lastCommands[j].command = currentAttack->command;
                battleWork.lastCommands[j].argument = currentAttack->requestedAction;
                battleWork.lastCommands[j].targets = currentAttack->chosenTargets;
                battleWork.lastCommandSupport[j] = currentAttack->pairedBonuses;
                if (currentAttack->repeatLevel) {
                    battleWork.lastCommandSupport[j] |= currentAttack->repeatLevel << 8;
                }
                if (j + 1 < 2) {
                    battleWork.lastCommands[j + 1].actor = -1;
                }
                break;
            }
        }
    }
    if (currentAttack->actionFlags & 0x800) {
        QueueBattleCommand(unit, 3, 1, 0, currentAttack->chosenTargets);
    }
    if (currentAttack->effectKind == 6) {
        currentAttack->hitTargets = 0;
        currentAttack->harmedTargets = 0;
    }
    battleScriptVars.attackFlags = currentAttack->attackFlags;
    battleScriptVars.lastCommandId = currentAttack->command;
    battleScriptVars.lastArgument = currentAttack->requestedAction;
    battleScriptVars.attackId = currentAttack->attackId;
    battleScriptVars.attackElements = currentAttack->elements;
    open = ~(battleWork.removedActors | battleWork.unreactingActors);
    hit = currentAttack->hitTargets & open;
    hurt = currentAttack->harmedTargets & open;
    killed = currentAttack->killedTargets & open;
    for (i = 0; i < UNITS; i++) {
        if (killed & 1 << i) {
            battleScriptVars.battleActors[i].lastActors = 1 << unit;
            HandleActorDeath(unit, i, 0);
        } else if (hit & 1 << i && !(battleWork.reactedActors & 1 << i) && !(battleScriptVars.battleActors[i].statuses & CANNOT_REACT)) {
            battleWork.reactedActors |= 1 << i;
            battleScriptVars.battleActors[i].lastActors = 1 << unit;
            RunActorAiScript(i, 2, 0);
            if (hurt & 1 << i) {
                if (unit >= FIRST_ENEMY) {
                    QueueSupportReactions(i, 2);
                }
                if (battleScriptVars.attackFlags & 4) {
                    battleScriptVars.battleActors[i].hurtByMagic = 1 << unit;
                    RunActorAiScript(i, 5, 0);
                } else {
                    battleScriptVars.battleActors[i].hurtBy = 1 << unit;
                    RunActorAiScript(i, 4, 0);
                }
            }
        }
    }
    StartLuckySevens();
    if (mimicActionsLeft) {
        mimicActionsLeft--;
    } else if (action->priority <= 2) {
        battleWork.actorTimers[unit].turns++;
    }
}

/*
 * @routine battle 800A22C0 SetTurnActor
 * WHAT IT DOES: Makes a unit the one whose turn it is, and closes the turn of the one before.
 * HOW: The turn is closed only when that unit has nothing left in the queue at the last priority: it is
 *      counted, its reserved items are given back and its menu is told.
 * Entry: the unit, or -1 for none. Exit: nothing; sets turnActor.
 */
void SetTurnActor(s32 unit)
{
    s32 i;

    if (turnActor != -1) {
        if (turnActor != unit) {
            for (i = 0; i < ACTIONS; i++) {
                if (battleWork.queuedActions[i].priority == 6 && battleWork.queuedActions[i].actor == turnActor) {
                    break;
                }
            }
            if (i == ACTIONS) {
                battleWork.actorTimers[turnActor].turns++;
                ReturnReservedItems(turnActor);
                QueueBattleEvent(TO_MENU, turnActor, 0, 0);
            }
            turnActor = unit;
        }
    } else {
        turnActor = unit;
    }
}

/*
 * @routine battle 800A23BC ClearReadyActor
 * WHAT IT DOES: Forgets the unit whose turn it is when it is the one given, without closing its turn.
 * HOW: One comparison.
 * Entry: the unit. Exit: nothing.
 */
void ClearReadyActor(s32 unit)
{
    if (turnActor == unit) {
        turnActor = -1;
    }
}

/*
 * @routine battle 800A23E0 RunActionQueue
 * WHAT IT DOES: Takes the next action from the queue and carries it out.
 * HOW: Looks for the oldest entry from the first priority down. The entry is dropped when its actor is gone
 *      or dead, or put aside when its gauge has no step yet. An entry without a command belongs to a unit
 *      that acts by itself: a silenced or berserk enemy uses its first fixed attack, the others run their
 *      script, and the search starts again because the script may have queued something more urgent.
 * Entry: how many priorities to look through. Exit: 1 when all of them were empty.
 */
s32 RunActionQueue(s32 levels)
{
    s32 level;
    s32 i;
    s32 j;
    s32 unit;
    s32 again;
    s32 attack;
    s32 forced;
    SceneEnemy *enemy;

    do {
        again = 0;
        for (level = 0; level < levels; level++) {
            battleWork.currentActionPriority = level;
            if (battleWork.actionQueueRead[level] == battleWork.actionQueueWrite[level]) {
                continue;
            }
            for (i = 0; i < ACTIONS; i++) {
                if (battleWork.queuedActions[i].priority == level && battleWork.queuedActions[i].order == battleWork.actionQueueRead[level]) {
                    battleWork.currentAction = battleWork.queuedActions[i];
                    battleWork.queuedActions[i].priority = NOBODY;
                    break;
                }
            }
            battleWork.actionQueueRead[level]++;
            if (i == ACTIONS) {
                continue;
            }
            unit = battleWork.currentAction.actor;
            if (unit == -1) {
                break;
            }
            if (unit != 3) {
                if (battleScriptVars.battleActors[unit].kind == -1) {
                    break;
                }
                if (level > 0 && battleScriptVars.battleActors[unit].statuses & DEAD) {
                    break;
                }
                if (level >= 5) {
                    if (battleWork.actorTimers[unit].gaugeStep == 0) {
                        battleWork.heldActions[unit] = battleWork.currentAction;
                        break;
                    }
                    SetTurnActor(unit);
                }
            }
            if (battleWork.currentAction.command == -1) {
                forced = 0;
                attack = 0;
                if (unit >= FIRST_ENEMY) {
                    enemy = battleWork.actorTimers[unit].enemy;
                    if (battleScriptVars.battleActors[unit].statuses & SILENT && !(enemy->silentFlags & 1)) {
                        forced = 1;
                    }
                    if (battleScriptVars.battleActors[unit].statuses & BERSERK) {
                        forced = 1;
                    }
                    if (forced) {
                        attack = enemy->controlledAttacks[0];
                    }
                }
                if (battleScriptVars.battleActors[unit].statuses & MANIPULATED) {
                    break;
                }
                if (forced) {
                    QueueBattleCommand(unit, 2, 32, FindSceneAttackIndex(attack), 0);
                } else if (battleScriptVars.battleActors[unit].flags & 0x10) {
                    UpdateGaugeWait(1);
                    RunActorAiScript(unit, 1, 2);
                    if (battleWork.actionQueueRead[2] == battleWork.actionQueueWrite[2]) {
                        SetTurnActor(unit);
                    }
                    again = 1;
                }
            } else {
                if (battleScriptVars.specialBattleFlags & 8) {
                    for (j = 0; j < PARTY; j++) {
                        QueueBattleEvent(TO_MENU, j, 4, 0);
                    }
                }
                if (unit < PARTY && battleWork.currentAction.priority >= 5 && battleScriptVars.battleActors[unit].statuses & BERSERK) {
                    battleWork.currentAction.command = GetFirstCommand(unit);
                    battleWork.currentAction.argument = 0;
                    battleWork.currentAction.targets = 0;
                    CancelActorActions(unit, 6);
                }
                ExecuteAction(&battleWork.currentAction);
            }
            RunFormationScripts();
            break;
        }
    } while (again);
    if (level == levels) {
        SetTurnActor(-1);
    }
    return level == levels;
}

/*
 * @routine battle 800A283C BuildCommandStepIndex
 * WHAT IT DOES: Finds where each command's list of steps begins.
 * HOW: The lists lie one behind the other, each ended by 31. The place after each end is a start.
 * Entry: nothing. Exit: nothing; fills commandStepStarts.
 */
void BuildCommandStepIndex(void)
{
    s32 command;
    s32 start;
    u32 i;

    command = 0;
    i = 0;
    for (start = 0; i < 109; i++) {
        if (i == start) {
            commandStepStarts[command] = i;
            command++;
        }
        if (commandSteps[i] == LAST_STEP) {
            start = i + 1;
        }
    }
}

/*
 * @routine battle 800A2894 StartLuckySevens
 * WHAT IT DOES: Queues an attack for each party member that stands at 7777 HP.
 * HOW: Once for each, until the attack begins, and at most 64 times in a battle.
 * Entry: nothing. Exit: nothing.
 */
void StartLuckySevens(void)
{
    s32 i;

    for (i = 0; i < PARTY; i++) {
        if (battleScriptVars.battleActors[i].hp == ALL_SEVENS && !(battleWork.actorTimers[i].flags & 0x80) && battleWork.sevensAttacks++ < 64) {
            battleWork.actorTimers[i].flags |= 0x80;
            QueueBattleCommand(i, 1, 1, 0, 0);
        }
    }
}
