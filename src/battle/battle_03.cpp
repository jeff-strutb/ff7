#include "game.h"

/* WHAT IT DOES: Sets the clocks of the turn system to their start.
 * HOW: Clears the count of frames, the time a full gauge has waited, the marks of the waiting
 *      and the ring of player commands.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00431FB0 ff7 ResetBattleClock */
void ResetBattleClock(void)
{
    battleFrameCount = 0;
    gaugeWaitTime = 0;
    gaugeWaitMarks = 0;
    commandRingWrite = 0;
    commandRingRead = 0;
}

/* WHAT IT DOES: Reads or sets the marks that say whether a full gauge waits behind a running
 *      action.
 * HOW: Setting them starts the waiting time again.
 * Entry: -1 to read the marks, or the new marks.
 * Exit: the marks when they are read, 0 when they are set. */
/* @implements 0x00431FE7 ff7 GetOrSetGaugeWait */
int GetOrSetGaugeWait(int newMarks)
{
    int result;

    result = 0;
    if (newMarks < 0) {
        result = gaugeWaitMarks;
    } else {
        gaugeWaitMarks = newMarks;
        gaugeWaitTime = 0;
    }
    return result;
}

/* WHAT IT DOES: Fills the turn gauges of the battle by one frame and gives a turn to every
 *      actor whose gauge is full.
 * HOW: Nothing fills while the gauges have to stand still. First the way to run off is counted:
 *      over each 0x2000 of battle time it looks whether both buttons were held for more than
 *      half of the frames, and then lets the escape counter fall, by chance one time in four,
 *      or always after a first strike or an attack from the sides. Then each gauge grows by its
 *      step, four times as fast once when the limit gauge has just become full, and not at all
 *      for a manipulated enemy. With a full gauge an enemy gets a turn by its script, a berserk
 *      or confused member attacks at once, and any other member gets in the line for a command.
 *      At the end the shown limit gauges move up by 4 each frame; a full one brings up Limit.
 *      In the final duel the limit gauge fills with the time.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0043201C ff7 UpdateAtbGauges */
void UpdateAtbGauges(void)
{
    int shownLimit;
    int myLimitGoal;
    MemberLimitGauge *memberRecord;
    ActorTimers *timers;
    int gaugeNow;
    int theGaugeStep;
    int i;
    int buttons;

    buttons = heldButtons;
    RunBattleEvents(0);
    battleTimeStopped |= 1;
    if (!AreTurnGaugesStopped()) {
        battleTimeStopped &= 0xfffe;
        if (escapeCounter && escapeCounter == escapeCounterSeen) {
            if ((buttons & 0xc) == 12) {
                escapeHeldFrames++;
            }
            escapeFrames++;
            escapeIntervalTime += battleTimeStep;
            if (escapeIntervalTime > 0x2000) {
                escapeIntervalTime -= 0x2000;
                if (escapeFrames < escapeHeldFrames * 2 && (frameRandomWord < 0x4000 || (battleAttackType == 1 || battleAttackType == 3))) {
                    escapeCounter--;
                }
                escapeFrames = 0;
                escapeHeldFrames = 0;
            }
        }
        AddBattleTime();
        for (i = 0; i < 10; i++) {
            if (1 << i & ((activeActors | 0x3f0) & (scriptedActors | 7))) {
                timers = &actorTimers[i];
                gaugeNow = timers->gauge;
                theGaugeStep = timers->gaugeStep;
                if (gaugeNow != 0xffff) {
                    if (timers->gaugeFlags & 1) {
                        theGaugeStep *= 4;
                    }
                    if (manipulatedActors & 1 << i) {
                        theGaugeStep = 0;
                    }
                    gaugeNow += theGaugeStep;
                    if (gaugeNow > 0xffff) {
                        gaugeNow = 0xffff;
                    }
                    timers->gauge = gaugeNow;
                    if (gaugeNow == 0xffff) {
                        if (i >= 3 || battleActors[i].flags & 0x10) {
                            QueuePlayerCommand(i, -1, 0, 0);
                        } else if (automaticMembers & 1 << i) {
                            QueuePlayerCommand(i, GetFirstCommand(i), 0, 0);
                        } else {
                            AddReadyActor(i);
                            waitingMembers |= 1 << i;
                        }
                        timers->gaugeFlags &= 0xfffe;
                        gaugeWaitMarks |= 2;
                    }
                }
            }
        }
    }
    UpdateMemberGauges();
    for (i = 0; i < 3; i++) {
        memberRecord = (MemberLimitGauge *)(i * 0x440 + (int)memberBattleRecords);
        shownLimit = memberRecord->shownLimitGauge >> 8;
        myLimitGoal = partyActors[i].shownLimitGauge;
        if (specialBattleFlags & 8) {
            myLimitGoal = battleFrameCount * 255 / battleScriptValue;
            if (myLimitGoal > 255) {
                myLimitGoal = 255;
            }
        }
        if (shownLimit < myLimitGoal) {
            shownLimit += 4;
            if (shownLimit > myLimitGoal) {
                shownLimit = myLimitGoal;
            }
            if (shownLimit == 255) {
                ReadyLimitCommand(i);
                QueueBattleEvent(1, i, 1, 0);
            }
            memberRecord->shownLimitGauge = shownLimit * 256;
        }
    }
    for (i = 0; i < 3; i++) {
        memberStats[i].shownTurnGauge = actorTimers[i].gauge;
    }
    PutBackReturnedItems();
}

/* WHAT IT DOES: Tells whether the turn gauges stand still in this frame.
 * HOW: They do in the wait mode while a list of the menu or the choice of a target is open,
 *      while the battle picture is not ready or a script or effect holds them, while the battle
 *      stops time, and when a full gauge has waited behind a running action for more than
 *      0x4000 of battle time.
 * Entry: nothing.
 * Exit: 1 when they stand still, 0 when they run. */
/* @implements 0x00432426 ff7 AreTurnGaugesStopped */
int AreTurnGaugesStopped(void)
{
    int areStopped;

    areStopped = 0;
    if (gaugeWaitMarks == 3) {
        gaugeWaitTime += battleTimeStep;
    }
    if (turnWaitMode == 2) {
        switch (battleInputWindow) {
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 24:
        case 26:
        case 27:
            areStopped = 1;
        }
    }
    areStopped |= AreGaugesHeldByScene();
    areStopped |= specialBattleFlags & 3 ? 1 : 0;
    if (gaugeWaitTime > 0x4000) {
        areStopped = 1;
    }
    return areStopped;
}

/* WHAT IT DOES: Puts an action in the queue of actions by its priority.
 * HOW: Takes the first free one of 64 places. The action gets the next running number of its
 *      priority, by which actions of one priority keep their order. For priorities from 2 on it
 *      notes on the actor whether the command is Defend, which halves the damage. A full queue
 *      loses the action.
 * Entry: the action.
 * Exit: nothing. */
/* @implements 0x004324FA ff7 QueueBattleAction */
void QueueBattleAction(QueuedAction *newAction)
{
    int thisPriority;
    int place;
    QueuedAction *action;

    action = newAction;
    thisPriority = action->priority;
    for (place = 0; place < 64; place++) {
        if (actionQueue[place].priority == 255) {
            action->order = actionQueueWrite[thisPriority];
            *(Block8 *)((char *)actionQueue + place * 8) = *(Block8 *)action;
            actionQueueWrite[thisPriority]++;
            lastQueuedPriority = thisPriority;
            if (action->priority >= 2) {
                battleActors[action->actor].flags &= ~0x20;
                if ((action->command & 0x3f) == 19) {
                    battleActors[action->actor].flags |= 0x20;
                }
            }
            break;
        }
    }
}

/* WHAT IT DOES: Puts a command in the queue of actions.
 * HOW: Builds the record of eight bytes and hands it to QueueBattleAction.
 * Entry: the actor, the priority, the command, its argument, the mask of the targets.
 * Exit: nothing. */
/* @implements 0x004325F7 ff7 QueueBattleCommand */
void QueueBattleCommand(int actor, int priority, int command, int argument, int targets)
{
    u8 thisAction[4];
    s16 argumentAndTargets[2];

    thisAction[0] = priority;
    thisAction[2] = actor;
    thisAction[3] = command;
    argumentAndTargets[0] = argument;
    argumentAndTargets[1] = targets;
    QueueBattleAction((QueuedAction *)thisAction);
}

/* WHAT IT DOES: Does the work of one frame beside the turn gauges: running off, waiting
 *      commands, idle animations and countdown numbers.
 * HOW: Draws a new random number for the scripts of the frame. When both buttons are held and a
 *      member can move, the escape counter is watched: at zero the battle ends with the party
 *      running off. Where nobody can run a message says so, as in an attack from both sides.
 *      The commands of the player move from their ring to the queue of actions. The idle
 *      animation of each member is chosen: 2 dead, 13 running off, 1 weak or ill (at a quarter
 *      of the HP), or the forced one. For every actor the numbers of the death sentence and of
 *      turning to stone are worked out with the time that has passed since the last action.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0043262F ff7 UpdateBattleTurnState */
void UpdateBattleTurnState(void)
{
    ActorTimers *timers;
    int countdown;
    int shownStates;
    int weak;
    BattleActor *battleActor;
    int memberTimers;
    int animation;
    MemberHpValues *memberHp;
    int theJ;
    int theMemberBit;
    int theStoppedMembers;
    int actorNow;
    int wantsToRun;

    theStoppedMembers = 0;
    wantsToRun = (heldButtons & 0xc) == 12;
    battleFrameCount++;
    frameRandomWord = BattleRandomWord();
    RunBattleEvents(1);
    for (actorNow = 0; actorNow < 3; actorNow++) {
        theMemberBit = 1 << actorNow;
        if (partyActorMask & theMemberBit && !actorTimers[actorNow].gaugeStep) {
            theStoppedMembers |= theMemberBit;
        }
    }
    if (!battleEndFlags && wantsToRun) {
        if (!(battleModeFlags & 8) && (theStoppedMembers != partyActorMask && emptiedSide < 2)) {
            if (escapeCounterSeen != escapeCounter && !escapeCounter) {
                battleEndFlags |= 4;
                for (theJ = 0; theJ < 3; theJ++) {
                    battleActors[theJ].forcedIdleAnimation = 13;
                }
            }
            escapeCounterSeen = escapeCounter;
        } else {
            if (IsPrimitiveDrawingOn()) {
                ShowBattleMessage(54);
            }
        }
    }
    if (topMessageFrames) {
        if (IsPrimitiveDrawingOn()) {
            ShowBattleMessage(topMessage);
        }
        if (effectsAdvance) {
            topMessageFrames--;
        }
    }
    while (commandRingRead != commandRingWrite) {
        QueueBattleAction((QueuedAction *)((int)commandRing + commandRingRead * 8));
        commandRingRead = commandRingRead + 1 & 0xf;
    }
    for (actorNow = 0; actorNow < 3; actorNow++) {
        memberTimers = actorNow * 68 + (int)&actorTimers[0].timeStep;
        memberHp = (MemberHpValues *)(actorNow * 0x440 + (int)memberBattleRecords);
        battleActor = &battleActors[actorNow];
        weak = memberHp->hp * 4 < memberHp->maxHp;
        animation = battleActor->forcedIdleAnimation;
        if (shownActors[actorNow].shownStatuses & 1) {
            animation = 2;
        } else if (!battleEndFlags && !animation) {
            shownStates = shownActors[actorNow].shownStatuses;
            if (weak || shownStates & 0xe20008c) {
                animation = 1;
            }
            if (wantsToRun && !(theStoppedMembers & 1 << actorNow)) {
                animation = 13;
            }
        }
        battleActor->idleAnimation = animation;
    }
    for (actorNow = 0; actorNow < 10; actorNow++) {
        timers = &actorTimers[actorNow];
        countdown = 255;
        if (shownActors[actorNow].shownStatuses & 0x200000) {
            countdown = timers->deathTimer;
            if (countdown != 255) {
                countdown -= GetCountdownTimePassed(actorNow);
            }
            if (countdown < 0) {
                countdown = 0;
            }
        }
        shownActors[actorNow].deathCountdown = countdown;
        countdown = 255;
        if (shownActors[actorNow].shownStatuses & 0x2000) {
            countdown = timers->stoneTimer - GetCountdownTimePassed(actorNow);
            if (countdown < 0) {
                countdown = 0;
            }
        }
        shownActors[actorNow].stoneCountdown = countdown;
    }
    for (actorNow = 0; actorNow < 3; actorNow++) {
        shownActors[actorNow].idleAnimation = battleActors[actorNow].idleAnimation;
    }
}

/* WHAT IT DOES: Puts a command of an actor in the ring of commands that wait for the queue of
 *      actions.
 * HOW: The ring has 16 places; when it is full the command is lost. Limit breaks get priority
 *      5, all others 6. Item, throw and the double item command reserve the item. The actor, or
 *      the member who controls it, leaves the line for commands and counts as busy.
 * Entry: the actor, the command (-1 lets the script choose), its argument, the mask of the
 *        targets.
 * Exit: nothing. */
/* @implements 0x00432A12 ff7 QueuePlayerCommand */
void QueuePlayerCommand(s16 actor, s16 command, s16 argument, s16 targets)
{
    int controller;
    WaitingCommand *entry;

    if (commandRingRead != (commandRingWrite + 1 & 0xf)) {
        entry = (WaitingCommand *)((int)commandRing + commandRingWrite * 8);
        entry->priority = (command != 20) + 5;
        entry->actor = actor;
        entry->command = command;
        entry->argument = argument;
        entry->targets = targets;
        switch (command) {
        case 4:
        case 8:
        case 23:
            ReserveBattleItem(actor, argument);
        }
        controller = GetControllingMember(actor);
        RemoveReadyActor(controller);
        waitingMembers &= ~(1 << actor);
        busyActors |= 1 << actor;
        commandRingWrite = commandRingWrite + 1 & 0xf;
    }
}

/* WHAT IT DOES: Lets the gauges show the true HP and MP of all ten actors.
 * HOW: Copies the values from the battle records to the timers' records.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00432B10 ff7 CopyHpMpToDisplay */
void CopyHpMpToDisplay(void)
{
    int actor;

    for (actor = 0; actor < 10; actor++) {
        actorTimers[actor].shownHp = battleActors[actor].hp;
        actorTimers[actor].shownMp = battleActors[actor].mp;
    }
}

/* WHAT IT DOES: Gives the party member who controls a manipulated enemy.
 * HOW: Looks for the member whose record names the enemy.
 * Entry: an actor.
 * Exit: the member, or the actor itself when it is not controlled. */
/* @implements 0x00432B66 ff7 GetControllingMember */
int GetControllingMember(int actor)
{
    int member;

    if (actor >= 4 && manipulatedActors & 1 << actor) {
        for (member = 0; member < 3; member++) {
            if (partyActors[member].manipulatedEnemy == actor) {
                actor = member;
                break;
            }
        }
    }
    return actor;
}
