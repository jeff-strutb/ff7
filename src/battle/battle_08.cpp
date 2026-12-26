#include "game.h"

/* WHAT IT DOES: Forgets the actor whose turn it is, when it is this one.
 * HOW: Its turn then ends without giving back items or starting the gauge anew.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x004356E0 ff7 ClearReadyActor */
void ClearReadyActor(int actor)
{
    if (turnActor == actor) {
        turnActor = -1;
    }
}

/* WHAT IT DOES: Runs the queue of battle actions up to one priority.
 * HOW: A state machine over three records: the priority level that is searched, the step of the
 *      action found and the step of its execution. It takes the oldest entry of a level, checks
 *      that its actor can act, runs it, and goes back to the first level. From level 5 on, an
 *      actor that is not ready has the entry put aside in a table of its own. An entry without
 *      a command lets the actor's battle script choose; a silenced or berserk enemy uses one
 *      fixed attack instead, and a petrifying state (0x400000) loses the turn. It stops when
 *      nothing is left below the limit or when an action has to wait.
 * Entry: the priority level to stop at.
 * Exit: 1 when that level was reached, 0 otherwise. */
/* @implements 0x004356F9 ff7 RunActionQueue */
int RunActionQueue(int priorityLimit)
{
    int member;
    SceneEnemy *theEnemyRecord;
    int forcedAttack;
    int thisIsForced;

    while (!actionQueueIdle && !queueHasToWait) {
        switch ((u32)queueState) {
        case 0:
            queueLevel = 0;
            queuePlace = 0;
            queueSearchAgain = 0;
            queueState = 1;
        case 1:
            if (queueLevel == priorityLimit) {
                queueState = 5;
                break;
            }
            currentActionPriority = queueLevel;
            if (actionQueueRead[queueLevel] != actionQueueWrite[queueLevel]) {
                queueState = 2;
            } else {
                queueState = 4;
                break;
            }
        case 2:
            for (queuePlace = 0; queuePlace < 64; queuePlace++) {
                if (actionQueue[queuePlace].priority == queueLevel && actionQueue[queuePlace].order == actionQueueRead[queueLevel]) {
                    *(Block8 *)&currentAction = *(Block8 *)((char *)actionQueue + queuePlace * 8);
                    actionQueue[queuePlace].priority = 255;
                    break;
                }
            }
            actionQueueRead[queueLevel]++;
            if (queuePlace != 64) {
                queueState = 3;
            } else {
                queueState = 4;
                break;
            }
        case 3:
            switch ((u32)queueActionStep) {
            case 0:
                queueActor = currentActionActor;
                if (queueActor == -1) {
                    queueState = 5;
                    break;
                }
                if (queueActor != 3) {
                    queueActionStep = 1;
                } else {
                    queueActionStep = 2;
                    break;
                }
            case 1:
                if (battleActors[queueActor].kind == -1) {
                    queueActionStep = 0;
                    queueState = 5;
                    break;
                }
                if (queueLevel > 0 && battleActors[queueActor].statuses & 1) {
                    queueActionStep = 0;
                    queueState = 5;
                    break;
                }
                if (queueLevel >= 5) {
                    if (!actorTimers[queueActor].gaugeStep) {
                        ((Block8 *)heldActions)[queueActor] = *(Block8 *)&currentAction;
                        queueActionStep = 0;
                        queueState = 5;
                        break;
                    }
                    SetTurnActor(queueActor);
                }
                queueActionStep = 2;
            case 2:
                if (currentActionCommand == -1) {
                    thisIsForced = 0;
                    forcedAttack = 0;
                    if (queueActor >= 4) {
                        theEnemyRecord = actorTimers[queueActor].enemy;
                        if (battleActors[queueActor].statuses & 0x80 && !(theEnemyRecord->behaviourFlags & 1)) {
                            thisIsForced = 1;
                        }
                        if (battleActors[queueActor].statuses & 0x800000) {
                            thisIsForced = 1;
                        }
                        if (thisIsForced) {
                            forcedAttack = theEnemyRecord->forcedAttack;
                        }
                    }
                    if (battleActors[queueActor].statuses & 0x400000) {
                        queueActionStep = 0;
                        queueState = 5;
                        break;
                    }
                    if (thisIsForced) {
                        QueueBattleCommand(queueActor, 2, 32, FindSceneAttackIndex(forcedAttack), 0);
                    } else if (battleActors[queueActor].flags & 0x10) {
                        UpdateGaugeWait(1);
                        RunActorAiScript(queueActor, 1, 2);
                        if (actionQueueRead2 == actionQueueWrite2) {
                            SetTurnActor(queueActor);
                        }
                        queueSearchAgain = 1;
                    }
                    queueActionStep = 4;
                    break;
                }
                queueActionStep = 3;
            case 3:
                switch (queueRunStep) {
                case 0:
                    if (specialBattleFlags & 8) {
                        for (member = 0; member < 3; member++) {
                            QueueBattleEvent(0, member, 4, 0);
                        }
                    }
                    if (queueActor < 3 && (currentAction >= 5 && battleActors[queueActor].statuses & 0x800000)) {
                        currentActionCommand = GetFirstCommand(queueActor);
                        *(s16 *)&currentActionArgument = 0;
                        currentActionTargets = 0;
                        CancelActorActions(queueActor, 6);
                    }
                    queueRunStep = 1;
                case 1:
                    ExecuteAction((CurrentAction *)&currentAction);
                    if (actionFinished) {
                        queueRunStep = 0;
                        queueActionStep = 4;
                    } else {
                        queueHasToWait = 1;
                    }
                }
                break;
            case 4:
                RunFormationScripts();
                queueActionStep = 0;
                queueState = 5;
            }
            break;
        case 4:
            queueLevel++;
            queueState = 1;
            break;
        case 5:
            if (queueSearchAgain) {
                queueState = 0;
            } else {
                queueState = 0;
                actionQueueIdle = 1;
                if (queueLevel == priorityLimit) {
                    SetTurnActor(-1);
                }
            }
        }
    }
    queueHasToWait = 0;
    return queueLevel == priorityLimit;
}

/* WHAT IT DOES: Carries out one action of the battle from start to end.
 * HOW: Works in three phases, because a message on the screen can make it wait. Phase 0 fills
 *      currentAttack from the command: script, formula, flags, support materia and the uses of
 *      All. A confused member attacks at random. Phase 1 carries out the steps that belong to
 *      the command; step 20 waits until no message is shown. Phase 2 notes the command for
 *      Mimic, queues the steal that comes with an attack, tells the battle scripts who was
 *      killed, hit or hurt, lets counter materia answer, looks for members with 7777 HP and
 *      counts the turn.
 * Entry: the action.
 * Exit: nothing; actionFinished is 1 when it is over, otherwise it has to be called again. */
/* @implements 0x00435CF1 ff7 ExecuteAction */
void ExecuteAction(CurrentAction *queued)
{
    int turnCountNow;
    int thePlace;
    s16 shownActor;
    int step;
    int stepPlace;
    int curSupport;
    ActorCommandEntry *commandMenu;
    int i;
    int harmed;
    int hit;
    int curReacting;
    int thisKilled;

    switch (executePhase) {
    case 0:
        actionFinished = 0;
        stepHasToWait = 0;
        clearedPerAction = 0;
        NextRandomStream();
        if (queued->priority >= 2) {
            reactedActors = 1 << queued->actor;
        }
        lastCommandId = queued->command & 0x3f;
        lastActionArgument = queued->argument & 0xffff;
        if (queued->priority > 0) {
            for (i = 0; i < 10; i++) {
                RunActorAiScript(i, 7, 0);
            }
        }
        for (i = 0; i < 256; i++) {
            *(int *)((char *)currentAttack + i * 4) = 0;
        }
        executingActor = queued->actor;
        curSupport = -1;
        if (queued->command & 0x40) {
            for (i = 0; i < 2; i++) {
                if (*(u16 *)((char *)partyActors + executingActor * 52 + i * 2 + 24) != 0xffff) {
                    curSupport = *(u16 *)((char *)partyActors + executingActor * 52 + i * 2 + 24);
                    *(s16 *)((char *)partyActors + executingActor * 52 + i * 2 + 24) = 0xffff;
                    break;
                }
            }
        }
        queued->command &= 0x3f;
        if (executingActor < 3 && (battleActors[executingActor].statuses & 0x800 && queued->command == GetFirstCommand(executingActor))) {
            queued->command = 1;
            queued->targets = PickRandomBit(queued->targets);
        }
        currentAttack->attacker = executingActor;
        currentAttack->command = queued->command;
        currentAttack->requestedAction = queued->argument & 0xffff;
        currentAttack->targetMask = queued->targets;
        currentAttack->attackerLevel = battleActors[executingActor].level;
        currentAttack->attackerStatus = battleActors[executingActor].statuses;
        currentAttack->eventKind = 1;
        currentAttack->attackerScript = commandRules[currentAttack->command].attackerScript;
        currentAttack->damageFormula = commandRules[currentAttack->command].damageFormula;
        currentAttack->actionFlags = commandRules[currentAttack->command].actionFlags;
        currentAttack->magicMenuSlot = -1;
        currentAttack->hitSound = -1;
        currentAttack->criticalSound = -1;
        currentAttack->missSound = -1;
        currentAttack->impactEffect = -1;
        currentAttack->attackerEnemyIndex = -1;
        currentAttack->attackFlags = -1;
        currentAttack->cameraSingleTarget = -1;
        currentAttack->cameraManyTargets = -1;
        currentAttack->specialRoutine = -1;
        currentAttack->failText = -1;
        currentAttack->closingText = -1;
        currentAttack->attackerMask = 1 << executingActor;
        currentAttack->chosenTargets = currentAttack->targetMask;
        currentAttack->actionNameId = currentAttack->requestedAction;
        currentAttack->runsLeft = 1;
        currentAttack->statusChance = 255;
        for (i = 0; i < 8; i++) {
            *(u8 *)((char *)currentAttack + i + 208) = 255;
        }
        if (!currentAttack->chosenTargets) {
            if (executingActor < 3) {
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
        if (curSupport != -1) {
            if (curSupport >> 8) {
                SetAttackSupportEffect(curSupport >> 8);
            }
            currentAttack->pairedBonuses = curSupport & 0xff;
            currentAttack->actionFlags |= 0x400000;
        }
        if (executingActor < 3 && (FindAttackMagicSlot(executingActor), commandMenu = (ActorCommandEntry *)(executingActor * 0x440 + (int)partyCommandMenus), !(currentAttack->actionFlags & 0x400000))) {
            for (i = 0; i < 16; i++) {
                if (commandMenu[i].command == currentAttack->command) {
                    if (currentAction >= 5) {
                        currentAttack->pairedBonuses = commandMenu[i].pairedBonuses;
                    }
                    switch ((u32)currentAttack->command) {
                    case 5:
                    case 6:
                    case 9:
                    case 10:
                    case 11:
                    case 17:
                        if (currentAttack->actionFlags & 0x200) {
                            if (commandMenu[i].allUsesLeft) {
                                commandMenu[i].allUsesLeft--;
                                QueueBattleEvent(2, executingActor, 21, 1);
                            } else {
                                currentAttack->actionFlags |= 0x100000;
                            }
                        }
                        currentAttack->targetFlags = commandMenu[i].targetFlags;
                    }
                    break;
                }
            }
        }
        if (actorTimers[executingActor].flags & 0x80) {
            actorTimers[executingActor].flags &= 0x7f;
            if (actorTimers[executingActor].shownHp == 0x1e61) {
                topMessage = 81;
                topMessageFrames = 47;
            }
        }
        currentAttack->effectKind = currentAttack->command;
        for (i = 0; i < 3; i++) {
            if (currentAttack->effectKind == doubleCommands[i].command) {
                currentAttack->effectKind = doubleCommands[i].effectCommand;
            }
        }
        if (currentAttack->command < 32) {
            currentAttack->cameraSingleTarget = commandRecords[currentAttack->command].cameraOneTarget;
            currentAttack->cameraManyTargets = commandRecords[currentAttack->command].cameraManyTargets;
        }
        if (executingActor >= 4) {
            currentAttack->attackerEnemyIndex = formationEnemies[executingActor - 4].enemy;
        }
        if (actorTimers[executingActor].flags & 4) {
            shownActor = executingActor;
            ShowBattleTextWithValues(executingActor, 122, 1, (u16 *)&shownActor);
            actorTimers[executingActor].flags &= 0xfb;
        }
        executePhase = 1;
    case 1:
        if (1) {
            stepPlace = commandStepStarts[currentAttack->command];
            while ((step = commandSteps[stepPlace++]) != 31) {
                if (step != 20) {
                    ((int (*)())commandStepRoutines[step])();
                    executePhase = 2;
                } else {
                    messageGone = 0;
                    ((int (*)())commandStepRoutines[step])();
                    if (messageGone) {
                        stepHasToWait = 0;
                        executePhase = 2;
                    } else {
                        stepHasToWait = 1;
                        break;
                    }
                }
            }
        }
        if (stepHasToWait) {
            return;
        }
    case 2:
        KeepLastKillFlag();
        if (executingActor < 3 && (currentAttack->command != 12 && currentAttack->command < 32)) {
            turnCountNow = actorTimers[executingActor].turnNumber;
            for (thePlace = 0; thePlace < 2; thePlace++) {
                if (queued->priority != 3 && (lastCommands[thePlace].actor != executingActor || (lastCommands[thePlace].turnNumber != turnCountNow || currentAttack->command < 21))) {
                    lastCommands[thePlace].actor = executingActor;
                    lastCommands[thePlace].turnNumber = turnCountNow;
                    lastCommands[thePlace].command = currentAttack->command;
                    lastCommands[thePlace].argument = currentAttack->requestedAction;
                    lastCommands[thePlace].targets = currentAttack->chosenTargets;
                    lastCommandSupport[thePlace] = currentAttack->pairedBonuses;
                    if (currentAttack->repeatLevel) {
                        lastCommandSupport[thePlace] |= currentAttack->repeatLevel * 256;
                    }
                    if (thePlace + 1 < 2) {
                        olderCommand[thePlace].actor = 255;
                    }
                    break;
                }
            }
        }
        if (currentAttack->actionFlags & 0x800) {
            QueueBattleCommand(executingActor, 3, 1, 0, currentAttack->chosenTargets);
        }
        if (currentAttack->effectKind == 6) {
            currentAttack->hitTargets = 0;
            currentAttack->harmedTargets = 0;
        }
        lastAttackFlags = currentAttack->attackFlags;
        lastCommandId = currentAttack->command;
        lastActionArgument = currentAttack->requestedAction;
        lastAttackId = currentAttack->attackId;
        lastActionElements = currentAttack->elements;
        curReacting = ~(removedActors | unreactingActors);
        hit = currentAttack->hitTargets & curReacting;
        harmed = currentAttack->harmedTargets & curReacting;
        thisKilled = currentAttack->killedTargets & curReacting;
        for (i = 0; i < 10; i++) {
            if (thisKilled & 1 << i) {
                battleActors[i].lastAttacker = 1 << executingActor;
                HandleActorDeath(executingActor, i, 0);
            } else if (hit & 1 << i && (!(reactedActors & 1 << i) && !(battleActors[i].statuses & 0x2404404))) {
                reactedActors |= 1 << i;
                battleActors[i].lastAttacker = 1 << executingActor;
                RunActorAiScript(i, 2, 0);
                if (harmed & 1 << i) {
                    if (executingActor >= 4) {
                        QueueSupportReactions(i, 2);
                    }
                    if (lastAttackFlags & 4) {
                        battleActors[i].lastMagicAttacker = 1 << executingActor;
                        RunActorAiScript(i, 5, 0);
                    } else {
                        battleActors[i].lastPhysicalAttacker = 1 << executingActor;
                        RunActorAiScript(i, 4, 0);
                    }
                }
            }
        }
        StartLuckySevens();
        if (mimicActionsLeft) {
            mimicActionsLeft--;
        } else if (queued->priority <= 2) {
            actorTimers[executingActor].turnNumber++;
        }
        executePhase = 0;
        actionFinished = 1;
    }
}

/* WHAT IT DOES: Makes an actor the one whose turn it is, and ends the turn of the one before.
 * HOW: The old turn ends only when the queue holds no further command of priority 6 for that
 *      actor: then its turns are counted, its reserved items come back and its gauge starts at
 *      zero.
 * Entry: the actor, or -1 for nobody.
 * Exit: nothing. */
/* @implements 0x004369CB ff7 SetTurnActor */
void SetTurnActor(int actor)
{
    int place;

    if (turnActor != -1) {
        if (turnActor != actor) {
            for (place = 0; place < 64; place++) {
                if (actionQueue[place].priority == 6 && actionQueue[place].actor == turnActor) {
                    break;
                }
            }
            if (place == 64) {
                actorTimers[turnActor].turnNumber++;
                ReturnReservedItems(turnActor);
                QueueBattleEvent(0, turnActor, 0, 0);
            }
            turnActor = actor;
        }
    } else {
        turnActor = actor;
    }
}

/* WHAT IT DOES: Finds where the list of steps of each command begins.
 * HOW: The lists stand one after the other and each ends with 31.
 * Entry: nothing.
 * Exit: nothing; the starts are in commandStepStarts. */
/* @implements 0x00436A8B ff7 BuildCommandStepIndex */
void BuildCommandStepIndex(void)
{
    int theCommand;
    int start;
    u32 place;

    theCommand = 0;
    place = 0;
    for (start = 0; place < 109; place++) {
        if (place == start) {
            commandStepStarts[theCommand] = place;
            theCommand++;
        }
        if (commandSteps[place] == 31) {
            start = place + 1;
        }
    }
}

/* WHAT IT DOES: Lets a party member with exactly 7777 HP attack by itself.
 * HOW: Marks the member and queues an attack without a target at priority 1. This happens at
 *      most 64 times in a battle.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00436AF4 ff7 StartLuckySevens */
void StartLuckySevens(void)
{
    int member;

    for (member = 0; member < 3; member++) {
        if (battleActors[member].hp == 0x1e61 && (!(actorTimers[member].flags & 0x80) && luckySevensCount++ < 64)) {
            actorTimers[member].flags |= 0x80;
            QueueBattleCommand(member, 1, 1, 0, 0);
        }
    }
}
