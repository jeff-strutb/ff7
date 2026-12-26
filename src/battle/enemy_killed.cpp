#include "game.h"

/* WHAT IT DOES: Gives how an actor takes an element or a status, from 0 to 7, 3 being nothing
 *      special.
 * HOW: Works out the lists of all kinds of reaction and gives the first kind that touches one
 *      of the elements or statuses. 0 is death, 2 double damage, 4 half, 5 no effect, 6
 *      absorbing and 7 full recovery.
 * Entry: the actor, the elements, the statuses.
 * Exit: the kind of reaction. */
/* @implements 0x00433480 ff7 GetElementReaction */
int GetElementReaction(int actor, int elements, int statuses)
{
    int kind;
    int elementMasks[8];
    int statusHits[8];

    CollectActorReactions(elements, statuses, actor, elementMasks, 0, 0);
    for (kind = 0; kind < 8; kind++) {
        if (elementMasks[kind] & elements) {
            break;
        }
        if (statusHits[kind] & statuses) {
            break;
        }
    }
    if (kind == 8) {
        kind = 3;
    }
    return kind;
}

/* WHAT IT DOES: Works out for each kind of reaction which of the given elements and statuses an
 *      actor takes in that way.
 * HOW: The list has eight masks for elements and eight for statuses. A party member brings its
 *      halved, nullified and absorbed elements. An enemy has eight pairs of an element and a
 *      kind in its scene record; numbers from 32 on are statuses. The statuses the actor is
 *      safe from come in at kind 5. The shield status absorbs the first nine elements and makes
 *      the next six do nothing. Masks that battle scripts can set are added. An actor that is
 *      safe from poison in one way, as element or status, is safe in both. At the end only the
 *      elements and statuses asked for are kept. The statuses of kind 5 only count when the
 *      actor is safe from all of them.
 * Entry: the elements, the statuses, the actor, the list of 16 masks to fill, not 0 when the
 *        shields of the actor count, not 0 when the attack takes death away.
 * Exit: nothing; the list is filled. */
/* @implements 0x004334F0 ff7 CollectActorReactions */
void CollectActorReactions(int elements, int statusesArg, int actor, int *reactions, int shieldsCount, int curesDeath)
{
    int statusPart;
    int element;
    int kindWord;
    u8 *enemyRecord;
    MemberElementRecord *member;
    int i;

    for (i = 0; i < 8; i++) {
        reactions[i] = 0;
        reactions[i + 8] = 0;
    }
    if (actor < 3) {
        member = (MemberElementRecord *)(actor * 0x440 + (int)memberBattleRecords);
        reactions[4] = member->halvedElements;
        reactions[5] = member->nullifiedElements;
        reactions[6] = member->absorbedElements;
    } else if (actor >= 4) {
        enemyRecord = (u8 *)(formationEnemies[actor - 4].enemy * 184 + (int)sceneEnemies);
        for (i = 0; (u32)i < 8; i++) {
            element = enemyRecord[i + 40];
            kindWord = enemyRecord[i + 48];
            if (element != 255) {
                statusPart = element / 32;
                reactions[(kindWord + statusPart * 8)] |= 1 << element % 32;
            }
        }
    }
    reactions[13] |= GetStatusImmunity(actor, shieldsCount, curesDeath);
    if (shieldsCount && battleActors[actor].statuses & 0x100000) {
        reactions[6] |= 0x1ff;
        reactions[5] |= 0x7e00;
    }
    reactions[6] |= battleActors[actor].absorbedElements;
    reactions[5] |= battleActors[actor].nullifiedElements;
    if (reactions[5] & 0x10 || reactions[13] & 8) {
        reactions[5] |= 0x10;
        reactions[13] |= 8;
    }
    for (i = 0; i < 8; i++) {
        reactions[i] &= elements;
        reactions[i + 8] &= statusesArg;
        if (i == 5 && reactions[i + 8] != statusesArg) {
            reactions[i + 8] = 0;
        }
    }
}

/* WHAT IT DOES: Tells a battle script how each of several actors takes an element or a status.
 * HOW: Every actor starts with 3, nothing special. The actors of the mask get their own kind,
 *      and those with another kind than 3 become the new target mask of the script.
 * Entry: the mask of the actors, the elements, the statuses.
 * Exit: nothing; the reaction of each actor and the target mask are set. */
/* @implements 0x00433763 ff7 MarkElementReactions */
void MarkElementReactions(int actorMask, int elements, int statuses)
{
    int kind;
    int actor;
    int foundActors;

    foundActors = 0;
    for (actor = 0; actor < 10; actor++) {
        battleActors[actor].elementReaction = 3;
        if (actorMask & 1 << actor) {
            kind = GetElementReaction(actor, elements, statuses);
            if (kind != 3) {
                battleActors[actor].elementReaction = kind;
                foundActors |= 1 << actor;
            }
        }
    }
    aiTargetMask = foundActors;
}

/* WHAT IT DOES: Works out how the target takes the elements and statuses of the current attack.
 * HOW: Puts the three status masks of the attack together. The shields of the target do not
 *      count against items, and whether the attack takes death away is handed on. When the
 *      attack has a power, being safe from its statuses does not count, so that the damage
 *      still works. The kinds that are found become bits of the result. The result is 0 for
 *      attacks that lack the flag 0x80.
 * Entry: none; reads the attack being worked out.
 * Exit: nothing; the result is stored in the attack. */
/* @implements 0x004337F7 ff7 SetAttackReactions */
void SetAttackReactions(void)
{
    int useShields;
    int curStatuses;
    int curesDeath;
    int thisI;
    u16 foundKinds;
    int elementMask;
    int reactions[13];
    int myImmuneStatuses;
    int unusedNow[2];

    foundKinds = 0;
    curStatuses = 0;
    elementMask = currentAttack->elements;
    for (thisI = 0; thisI < 3; thisI++) {
        curStatuses |= *(int *)((char *)currentAttack + thisI * 4 + 128);
    }
    useShields = currentAttack->command != 4;
    curesDeath = currentAttack->statusCured & 1 ? 1 : 0;
    CollectActorReactions(elementMask, curStatuses, currentAttack->target, reactions, useShields, curesDeath);
    if (currentAttack->power && myImmuneStatuses) {
        myImmuneStatuses = 0;
    }
    for (thisI = 0; thisI < 16; thisI++) {
        if (reactions[thisI]) {
            foundKinds |= 1 << thisI % 8;
        }
    }
    currentAttack->elementResult = foundKinds;
    if (!(currentAttack->attackFlags & 0x80)) {
        currentAttack->elementResult = 0;
    }
}

/* WHAT IT DOES: Sets how fast the gauge and the timers of an actor run, by speed and statuses.
 * HOW: The highest status bit is first taken as stop or paralysis, by the mode in force. A dead
 *      or stopped actor has no time at all. Otherwise the battle time counts double, once with
 *      slow and four times with haste, and the countdowns get 34, 68 or 136. The gauge gets the
 *      time multiplied by the speed; party members get their speed bonus and 50 more, and both
 *      are divided by the base of the party. Sleep, stone and paralysis stop only the gauge.
 * Entry: the actor.
 * Exit: nothing; the three steps of the actor are set. */
/* @implements 0x00433932 ff7 UpdateActorTimeSteps */
void UpdateActorTimeSteps(int actor)
{
    int thisSpeed;
    int countdown;
    int myTimeStep;
    int statusMask;
    int gauge;

    statusMask = battleActors[actor].statuses;
    myTimeStep = 0;
    gauge = 0;
    countdown = 0;
    if (statusMask & ~0x7fffffff) {
        switch (specialStatusMode) {
        case 0:
        case 3:
            statusMask |= 0x400;
            break;
        case 1:
            statusMask |= 0x2000000;
        }
    }
    if (!(statusMask & 0x401)) {
        myTimeStep = battleTimeStep;
        countdown = 34;
        if (!(statusMask & 0x200)) {
            myTimeStep *= 2;
            countdown *= 2;
            if (statusMask & 0x100) {
                myTimeStep *= 2;
                countdown *= 2;
            }
        }
    }
    if (actor < 3) {
        thisSpeed = ApplyStatBonus(actor, battleActors[actor].speed, 5);
        gauge = myTimeStep * (thisSpeed + 50) / partySpeedBase;
    } else {
        gauge = myTimeStep * battleActors[actor].speed / partySpeedBase;
    }
    if (statusMask & 0x2004004) {
        gauge = 0;
    }
    actorTimers[actor].timeStep = myTimeStep;
    actorTimers[actor].gaugeStep = gauge;
    actorTimers[actor].countdownStep = countdown;
}

/* WHAT IT DOES: Starts the timer of a status that an actor got.
 * HOW: Finds the timer that belongs to the status and sets it to its starting time. A status
 *      without a timer changes nothing.
 * Entry: the actor, the number of the status, a value that is not read.
 * Exit: nothing; the timer is set. */
/* @implements 0x00433AAE ff7 StartStatusTimer */
void StartStatusTimer(int actor, int status, int gained)
{
    int timer;

    timer = FindStatusTimer(status);
    if (timer >= 0) {
        *(u8 *)((char *)actorTimers + actor * 68 + timer + 16) = statusTimerStarts[timer];
    }
}

/* WHAT IT DOES: Clears the timer of a status that an actor lost.
 * HOW: Finds the timer that belongs to the status and sets it to 0. When the status is one that
 *      colours or holds the actor, such as stop, sleep, regen or shield, its look is brought up
 *      to date as well.
 * Entry: the actor, the number of the status, a value that is not read.
 * Exit: nothing; the timer is cleared. */
/* @implements 0x00433AE4 ff7 StopStatusTimer */
void StopStatusTimer(int actor, int status, int gained)
{
    int timer;

    timer = FindStatusTimer(status);
    if (timer >= 0) {
        *(u8 *)((char *)actorTimers + actor * 68 + timer + 16) = 0;
        if (1 << timer & 0xd8b) {
            QueueStatusRefresh(actor);
        }
    }
}

/* WHAT IT DOES: Follows a status that changes the speed of an actor.
 * HOW: Works out the time steps of the actor again. The other two values are not read.
 * Entry: the actor, the number of the status, whether it came.
 * Exit: nothing; the time steps are set. */
/* @implements 0x00433B31 ff7 OnSpeedStatusChange */
void OnSpeedStatusChange(int actor, int status, int gained)
{
    UpdateActorTimeSteps(actor);
}

/* WHAT IT DOES: Does all that follows when an actor dies.
 * HOW: An enemy can no longer be aimed at and no longer counts as one to beat. A party member
 *      loses its limit gauge, its changed form and the raised limit of its HP, and lets go of
 *      an enemy it controls. For everyone the HP become 0, the timers are cleared, the action
 *      that was kept is dropped, reserved items are given back and queued actions are struck.
 *      When the actor stays in the battle and had stolen gil or an item, the party gets it back
 *      with a message; the item goes to the attacker's side. At the end the look is brought up
 *      to date.
 * Entry: the actor, the number of the status, whether it came.
 * Exit: nothing; the actor, the queues and the gil of the party are changed. */
/* @implements 0x00433B42 ff7 OnActorDeath */
void OnActorDeath(int actor, int status, int gained)
{
    u16 stolenItemHeld;
    u16 gilBack;
    int i;
    int controlledEnemy;

    if (actor >= 3) {
        battleActors[actor].flags &= ~0x18;
    }
    if (actor < 3) {
        partyActors[actor].limitGauge = 0;
        if (actorTimers[actor].flags & 8) {
            actorTimers[actor].flags &= 0xf7;
            battleActors[actor].flags &= ~0x10;
            QueueSingleAnimation(actor, 3, 0, 0, 0, 0, 0);
        }
        battleActors[actor].maxHp = partyActors[actor].baseMaxHp;
        QueueBattleEvent(2, actor, 24, 0);
    }
    if (actor < 3) {
        controlledEnemy = partyActors[actor].manipulatedEnemy;
        if (controlledEnemy >= 4) {
            battleActors[controlledEnemy].statuses &= ~0x400000;
        }
    }
    battleActors[actor].hp = 0;
    OnSpeedStatusChange(actor, status, gained);
    actorTimers[actor].hpDrift = 0;
    heldActions[actor].priority = 255;
    ReturnReservedItems(actor);
    for (i = 0; i < 16; i++) {
        *(u8 *)((char *)actorTimers + actor * 68 + i + 16) = 0;
    }
    for (i = 0; i < 8; i++) {
        *(u8 *)((char *)actorTimers + actor * 68 + i + 32) = 0;
    }
    if (!(removedActors & 1 << actor)) {
        if (battleActors[actor].stolenGil) {
            gilBack = battleActors[actor].stolenGil;
            battleActors[actor].stolenGil = 0;
            partyGil += gilBack;
            ShowBattleTextWithValues(10, 84, 1, &gilBack);
        }
        if (battleActors[actor].stolenItem != 0xffff) {
            stolenItemHeld = battleActors[actor].stolenItem;
            battleActors[actor].stolenItem = 0xffff;
            QueueBattleEvent(0, currentAttack->attacker, 3, stolenItemHeld);
            ShowBattleTextWithValues(10, 82, 1, &stolenItemHeld);
        }
    }
    QueueBattleEvent(0, actor, 2, 0);
    QueueStatusRefresh(actor);
    CancelActorActions(actor, 1);
}

/* WHAT IT DOES: Does all that follows when an actor comes back to life.
 * HOW: An actor without HP gets all of them. An enemy can be aimed at and counts again. The way
 *      of vanishing becomes the one it had at the start. Its time runs again, a death sentence
 *      starts its timer anew, and a berserk actor is told to act by itself. It also reacts to
 *      attacks again.
 * Entry: the actor, the number of the status, whether it came.
 * Exit: nothing; the actor is changed. */
/* @implements 0x00433DFD ff7 OnActorRevival */
void OnActorRevival(int actor, int status, int gained)
{
    if (!battleActors[actor].hp) {
        battleActors[actor].hp = battleActors[actor].maxHp;
    }
    if (actor >= 3) {
        battleActors[actor].flags |= 0x18;
    }
    battleActors[actor].flags &= ~0x2000;
    shownActors[actor].deathEffect = actorTimers[actor].firstDeathEffect;
    OnSpeedStatusChange(actor, status, gained);
    if (battleActors[actor].statuses & 0x200000) {
        StartStatusTimer(actor, 21, 1);
    }
    if (battleActors[actor].statuses & 0x800000) {
        QueueBattleEvent(0, actor, 8, 0);
    }
    unreactingActors &= ~(1 << actor);
}

/* WHAT IT DOES: Lets an actor act again after a status that held it is gone.
 * HOW: When no sleep, confusion, stop, stone, berserk or paralysis is left, it queues event 6
 *      for the actor. When nothing that halts it is left and it has an action that was kept
 *      while it waited, that action goes back into the queue.
 * Entry: the actor, two values that are not read.
 * Exit: nothing; the queues are changed. */
/* @implements 0x00433EFA ff7 LetActorActAgain */
void LetActorActAgain(int actor, int status, int gained)
{
    if (!(battleActors[actor].statuses & 0x2804444)) {
        QueueBattleEvent(0, actor, 6, 0);
    }
    if (!(battleActors[actor].statuses & 0x2004404) && (busyActors & 1 << actor && heldActions[actor].priority != 255)) {
        QueueBattleAction(&heldActions[actor]);
        heldActions[actor].priority = 255;
    }
}

/* WHAT IT DOES: Follows a status that makes an actor act by itself: confusion or berserk.
 * HOW: Queues event 8 for the actor.
 * Entry: the actor.
 * Exit: nothing; the queue is changed. */
/* @implements 0x00433F88 ff7 OnControlLoss */
void OnControlLoss(int actor)
{
    QueueBattleEvent(0, actor, 8, 0);
}

/* WHAT IT DOES: Follows the end of confusion or berserk.
 * HOW: Only when neither of the two is left, it queues event 9 and lets the actor act again.
 * Entry: the actor, the number of the status, whether it came.
 * Exit: nothing; the queues are changed. */
/* @implements 0x00433F9F ff7 OnControlReturn */
void OnControlReturn(int actor, int status, int gained)
{
    if (!(battleActors[actor].statuses & 0x800040)) {
        QueueBattleEvent(0, actor, 9, 0);
        LetActorActAgain(actor, status, gained);
    }
}

/* WHAT IT DOES: Follows a status that halts an actor: sleep, stop, stone or paralysis.
 * HOW: Works out the time steps, starts the timer of the status, queues event 4 and ends the
 *      control over the actor by manipulation. Stone also takes away sleep, poison, confusion,
 *      regen and the drain of both HP and MP.
 * Entry: the actor, the number of the status, whether it came.
 * Exit: nothing; the actor and the queue are changed. */
/* @implements 0x00433FE0 ff7 OnActorHalted */
void OnActorHalted(int actor, int status, int gained)
{
    OnSpeedStatusChange(actor, status, gained);
    StartStatusTimer(actor, status, gained);
    QueueBattleEvent(0, actor, 4, 0);
    battleActors[actor].statuses &= ~0x400000;
    if (status == 14) {
        battleActors[actor].statuses &= ~0x800804c;
    }
}

/* WHAT IT DOES: Follows the end of a status that halted an actor.
 * HOW: Works out the time steps, clears the timer of the status and lets the actor act again.
 * Entry: the actor, the number of the status, whether it came.
 * Exit: nothing; the actor and the queues are changed. */
/* @implements 0x00434061 ff7 OnActorReleased */
void OnActorReleased(int actor, int status, int gained)
{
    OnSpeedStatusChange(actor, status, gained);
    StopStatusTimer(actor, status, gained);
    LetActorActAgain(actor, status, gained);
}

/* WHAT IT DOES: Follows the coming and going of silence and frog.
 * HOW: Queues the event 21 with the value 15 in the second queue for the actor.
 * Entry: the actor.
 * Exit: nothing; the queue is changed. */
/* @implements 0x004340A2 ff7 OnMagicStatusChange */
void OnMagicStatusChange(int actor)
{
    QueueBattleEvent(2, actor, 21, 15);
}

/* WHAT IT DOES: Sets how many HP an actor wins or loses with time.
 * HOW: One thirty-second of the most HP is won with regen and lost with the drain of both HP
 *      and MP; both together cancel out. The highest status bit counts as such a drain in mode
 *      1. The timer of the status is started or cleared.
 * Entry: the actor, the number of the status, whether it came.
 * Exit: nothing; the drift and the timer are set. */
/* @implements 0x004340B9 ff7 UpdateHpDrift */
void UpdateHpDrift(int actor, int status, int gained)
{
    int drift;
    int share;
    int statusMask;

    drift = 0;
    share = (u32)battleActors[actor].maxHp >> 5;
    statusMask = battleActors[actor].statuses;
    if (statusMask & ~0x7fffffff && specialStatusMode == 1) {
        statusMask |= 0x8000000;
    }
    if (statusMask & 0x8000) {
        drift += share;
    }
    if (statusMask & 0x8000000) {
        drift -= share;
    }
    actorTimers[actor].hpDrift = drift;
    if (gained) {
        StartStatusTimer(actor, status, gained);
    } else {
        StopStatusTimer(actor, status, gained);
    }
}

/* WHAT IT DOES: Follows the coming of the reflect status.
 * HOW: Sets the number of spells that are turned back to 3 before the last one.
 * Entry: the actor.
 * Exit: nothing; the number is set. */
/* @implements 0x0043417D ff7 OnReflectGained */
void OnReflectGained(int actor)
{
    actorTimers[actor].reflectsLeft = 3;
}

/* WHAT IT DOES: Follows the coming and going of the highest status bit, whose meaning depends
 *      on the battle.
 * HOW: Mode 1 changes the drift of the HP and then, like the modes 0 and 3, halts the actor or
 *      lets it go. In mode 3 the actor also gets the idle animation 19 as long as the status
 *      lasts. Other modes do nothing.
 * Entry: the actor, the number of the status, whether it came.
 * Exit: nothing; the actor is changed. */
/* @implements 0x0043418F ff7 OnSpecialStatusChange */
void OnSpecialStatusChange(int actor, int status, int gained)
{
    switch (specialStatusMode) {
    case 1:
        UpdateHpDrift(actor, status, gained);
    case 0:
    case 3:
        if (gained) {
            OnActorHalted(actor, status, gained);
        } else {
            OnActorReleased(actor, status, gained);
        }
    }
    if (specialStatusMode == 3) {
        battleActors[actor].forcedIdleAnimation = gained ? 19 : 0;
    }
}

/* WHAT IT DOES: Follows the start and the end of the control over an enemy.
 * HOW: Queues event 10 with the new state. At the start the enemy is taken out of the list of
 *      those ready for a command. At the end the party member that controlled it is found, let
 *      go and told to act again, and the look of the enemy is brought up to date.
 * Entry: the enemy, the number of the status, whether it came.
 * Exit: nothing; the control and the queues are changed. */
/* @implements 0x0043421E ff7 OnManipulateChange */
void OnManipulateChange(int enemy, int status, int gained)
{
    int member;

    QueueBattleEvent(0, enemy, 10, gained);
    if (gained) {
        ClearReadyActor(enemy);
    } else {
        for (member = 0; member < 3; member++) {
            if (partyActors[member].manipulatedEnemy == enemy) {
                partyActors[member].manipulatedEnemy = 0;
                QueueBattleEvent(0, member, 6, 0);
            }
        }
        QueueStatusRefresh(enemy);
    }
}

/* WHAT IT DOES: Follows the end of the reflect status.
 * HOW: Brings the look of the actor up to date.
 * Entry: the actor.
 * Exit: nothing; an animation record is queued. */
/* @implements 0x004342A6 ff7 OnReflectLost */
void OnReflectLost(int actor)
{
    QueueStatusRefresh(actor);
}

/* WHAT IT DOES: Carries out what follows from statuses that came or went since the last look.
 * HOW: A dead actor first loses all statuses but death, frog, small, the highest one and those
 *      it is safe from. Then the statuses of each actor are compared with those of the last
 *      look. Two tables give the routine for a status that came and for one that went, 255 for
 *      none. A routine is called only once for an actor in a round, except the two for timers,
 *      which are called for each status.
 * Entry: nothing.
 * Exit: 1 when a routine changed the statuses of an actor again, so that another round is
 *        needed, otherwise 0. */
/* @implements 0x004342B7 ff7 HandleStatusChanges */
int HandleStatusChanges(void)
{
    int callBit;
    u8 theRoutineNumber;
    int gainedUsed;
    int statusBitKept;
    int status;
    int changedStatuses;
    int present;
    int before;
    int called;
    int theI;
    int changedAgain;

    changedAgain = 0;
    for (theI = 0; theI < 10; theI++) {
        if (battleActors[theI].statuses & 1) {
            battleActors[theI].statuses &= ~~(actorTimers[theI].statusImmunity | ~0x7fffe7fe);
        }
    }
    for (theI = 0; theI < 10; theI++) {
        present = battleActors[theI].statuses;
        before = battleActors[theI].previousStatuses;
        called = 0;
        battleActors[theI].previousStatuses = battleActors[theI].statuses;
        if (battleActors[theI].kind == -1) {
            continue;
        }
        if (before != present) {
            statusBitKept = 1;
            changedStatuses = before ^ present;
            for (status = 0; status < 32; status++) {
                if (statusBitKept & changedStatuses) {
                    gainedUsed = statusBitKept & present ? 1 : 0;
                    if (gainedUsed) {
                        theRoutineNumber = statusGainedRoutines[status];
                    } else {
                        theRoutineNumber = statusLostRoutines[status];
                    }
                    if (theRoutineNumber != 255) {
                        callBit = 1 << theRoutineNumber & ~0x6000;
                        if (!(called & callBit)) {
                            called |= callBit;
                            ((int (*)(int, int, int))statusChangeRoutines[theRoutineNumber])(theI, status, gainedUsed);
                        }
                    }
                }
                statusBitKept *= 2;
            }
        }
        if (battleActors[theI].previousStatuses != battleActors[theI].statuses) {
            changedAgain = 1;
        }
    }
    return changedAgain;
}

/* WHAT IT DOES: Gives the number of the timer that belongs to a status.
 * HOW: Looks through the sixteen timers; the last one that fits counts.
 * Entry: the number of the status.
 * Exit: the number of the timer, or -1. */
/* @implements 0x00434494 ff7 FindStatusTimer */
int FindStatusTimer(int status)
{
    int i;
    int theTimer;

    theTimer = -1;
    for (i = 0; i < 16; i++) {
        if (timedStatusBits[i] == status) {
            theTimer = i;
        }
    }
    return theTimer;
}

/* WHAT IT DOES: Gives the statuses an actor is safe from.
 * HOW: Starts with those the actor is always safe from. A changed form is safe from confusion,
 *      frog and berserk. When the shields count, the resist status protects from all but itself
 *      and the highest status bit, and death force from death. Peerless protects from all but
 *      the highest bit. Haste and slow always go together. A party member is not safe from
 *      death when the attack takes death away. An actor with the flag 0x1000 cannot die, and
 *      being safe from death also means being safe from the death sentence. For attacks that
 *      lack the flag 0x80 nothing counts.
 * Entry: the actor, not 0 when the shields count, not 0 when the attack takes death away.
 * Exit: the mask of the statuses. */
/* @implements 0x004344D8 ff7 GetStatusImmunity */
int GetStatusImmunity(int actor, int shieldsCount, int curesDeath)
{
    int immunity;

    immunity = actorTimers[actor].statusImmunity;
    if (actorTimers[actor].flags & 8) {
        immunity |= 0x800840;
    }
    if (shieldsCount) {
        if (battleActors[actor].statuses & 0x20000000) {
            immunity |= 0x5fffffff;
        }
        if (battleActors[actor].statuses & 0x10000000) {
            immunity |= 1;
        }
    }
    if (battleActors[actor].statuses & 0x1000000) {
        immunity |= 0x7fffffff;
    }
    if (immunity & 0x300) {
        immunity |= 0x300;
    }
    if (actor < 3 && curesDeath) {
        immunity &= ~0x1;
    }
    if (battleActors[actor].flags & 0x1000) {
        immunity |= 1;
    }
    if (immunity & 1) {
        immunity |= 0x200000;
    }
    if (!(currentAttack->attackFlags & 0x80)) {
        immunity = 0;
    }
    return immunity;
}
