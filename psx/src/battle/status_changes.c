/* What follows when a status comes or goes: timers, gauges, commands, and what a dead unit leaves. */
#include "ff7.h"
#include "attack.h"

#define TIMERS 16
#define REPEATED_JOBS 0x6000

extern const u8 statusTimerLengths[];
extern const u8 timedStatusBits[];
extern void (*statusChangeRoutines[])(s32 unit, s32 status, s32 on);
extern u8 statusStartJobs[];
extern u8 statusEndJobs[];

extern void ClearReadyActor(s32 unit);
extern void QueueBattleAction(QueuedAction *action);
extern void ReturnReservedItems(s32 unit);
extern void QueueSingleAnimation(s32 unit, s32 what, s32 kind, s32 effect, s32 value, s32 flags, s32 status);
extern void CancelActorActions(s32 unit, s32 priority);

void OnSpeedStatusChange(s32 unit, s32 status, s32 on);
s32 FindStatusTimer(s32 status);

/*
 * @routine battle 800AE954 UpdateActorTimeSteps
 * WHAT IT DOES: Sets how fast a unit's gauge and timers run.
 * HOW: A stopped or dead unit stands still. The normal step is twice the slow one, haste doubles it again. The
 *      gauge also follows the speed, for a party member with 50 more, against the party's own. Sleep, stone
 *      and paralysis stop the gauge alone. SPECIAL_STATUS counts as stop or paralysis, by its mode.
 * Entry: the unit. Exit: nothing.
 */
void UpdateActorTimeSteps(s32 unit)
{
    s32 speed;
    s32 countdown;
    s32 step;
    s32 statuses;
    s32 gauge;

    statuses = battleScriptVars.battleActors[unit].statuses;
    step = 0;
    gauge = 0;
    countdown = 0;
    if (statuses & SPECIAL_STATUS) {
        switch (battleWork.specialStatusMode) {
        case 0:
        case 3:
            statuses |= STOPPED;
            break;
        case 1:
            statuses |= PARALYSED;
            break;
        }
    }
    if (!(statuses & (STOPPED | DEAD))) {
        step = battleWork.battleTimeStep;
        countdown = 34;
        if (!(statuses & SLOWED)) {
            step *= 2;
            countdown *= 2;
            if (statuses & HASTED) {
                step *= 2;
                countdown *= 2;
            }
        }
    }
    if (unit < PARTY) {
        speed = ApplyStatBonus(unit, battleScriptVars.battleActors[unit].speed, 5);
        gauge = step * (speed + 50) / battleWork.partySpeedBase;
    } else {
        gauge = step * battleScriptVars.battleActors[unit].speed / battleWork.partySpeedBase;
    }
    if (statuses & (PARALYSED | STONE | ASLEEP)) {
        gauge = 0;
    }
    battleWork.actorTimers[unit].timeStep = step;
    battleWork.actorTimers[unit].gaugeStep = gauge;
    battleWork.actorTimers[unit].countdownStep = countdown;
}

/*
 * @routine battle 800AEB20 StartStatusTimer
 * WHAT IT DOES: Starts the timer of a status.
 * HOW: A table has the time for each timer. A status without one is left alone.
 * Entry: the unit, the status, not used. Exit: nothing.
 */
void StartStatusTimer(s32 unit, s32 status, s32 on)
{
    s32 timer;

    timer = FindStatusTimer(status);
    if (timer >= 0) {
        battleWork.actorTimers[unit].statusTimers[timer] = statusTimerLengths[timer];
    }
}

/*
 * @routine battle 800AEB80 StopStatusTimer
 * WHAT IT DOES: Stops the timer of a status.
 * HOW: Sets it to 0. For some of the timers the unit's look is brought up to date.
 * Entry: the unit, the status, not used. Exit: nothing.
 */
void StopStatusTimer(s32 unit, s32 status, s32 on)
{
    s32 timer;

    timer = FindStatusTimer(status);
    if (timer >= 0) {
        battleWork.actorTimers[unit].statusTimers[timer] = 0;
        if (1 << timer & 0xD8B) {
            QueueStatusRefresh(unit);
        }
    }
}

/*
 * @routine battle 800AEC10 OnActorDeath
 * WHAT IT DOES: Status job: a unit has died.
 * HOW: It loses its limit gauge, its changed form, its timers, bonuses and waiting actions, and lets go of the
 *      enemy it controls. Stolen gil and a stolen item come back, unless the unit was only removed. For an
 *      enemy the controlled unit is read past the end of the party's three records.
 * Entry: the unit, the status, whether it came. Exit: nothing.
 */
void OnActorDeath(s32 unit, s32 status, s32 on)
{
    u16 item;
    u16 gil;
    s32 i;
    s32 controlled;

    if (unit >= PARTY) {
        battleScriptVars.battleActors[unit].flags &= ~0x18;
    } else {
        battleWork.partyActors[unit].limitGauge = 0;
        if (battleWork.actorTimers[unit].flags & 8) {
            battleWork.actorTimers[unit].flags &= 0xF7;
            battleScriptVars.battleActors[unit].flags &= ~0x10;
            QueueSingleAnimation(unit, 3, 0, 0, 0, 0, 0);
        }
        battleScriptVars.battleActors[unit].maxHp = battleWork.partyActors[unit].baseMaxHp;
        QueueBattleEvent(TO_RULES, unit, 24, 0);
    }
    controlled = battleWork.partyActors[unit].manipulatedEnemy;
    if (controlled >= FIRST_ENEMY) {
        battleScriptVars.battleActors[controlled].statuses &= ~MANIPULATED;
    }
    battleScriptVars.battleActors[unit].hp = 0;
    OnSpeedStatusChange(unit, status, on);
    battleWork.actorTimers[unit].hpDrift = 0;
    battleWork.heldActions[unit].priority = NOBODY;
    ReturnReservedItems(unit);
    for (i = 0; i < TIMERS; i++) {
        battleWork.actorTimers[unit].statusTimers[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        battleWork.actorTimers[unit].statBonuses[i] = 0;
    }
    if (!(battleWork.removedActors & 1 << unit)) {
        if (battleScriptVars.battleActors[unit].stolenGil) {
            gil = battleScriptVars.battleActors[unit].stolenGil;
            battleScriptVars.battleActors[unit].stolenGil = 0;
            savedGame.partyGil += gil;
            ShowBattleTextWithValues(10, 84, 1, &gil);
        }
        if (battleScriptVars.battleActors[unit].stolenItem != NOTHING) {
            item = battleScriptVars.battleActors[unit].stolenItem;
            battleScriptVars.battleActors[unit].stolenItem = NOTHING;
            QueueBattleEvent(TO_MENU, currentAttack->attacker, 3, item);
            ShowBattleTextWithValues(10, 82, 1, &item);
        }
    }
    QueueBattleEvent(TO_MENU, unit, 2, 0);
    QueueStatusRefresh(unit);
    CancelActorActions(unit, 1);
}

/*
 * @routine battle 800AEF68 OnActorRevival
 * WHAT IT DOES: Status job: a unit has come back to life.
 * HOW: Without HP it gets all of them. Its marks are set again, a death sentence starts its time anew, and
 *      berserk is told to the menu.
 * Entry: the unit, the status, whether it came. Exit: nothing.
 */
void OnActorRevival(s32 unit, s32 status, s32 on)
{
    if (!battleScriptVars.battleActors[unit].hp) {
        battleScriptVars.battleActors[unit].hp = battleScriptVars.battleActors[unit].maxHp;
    }
    if (unit >= PARTY) {
        battleScriptVars.battleActors[unit].flags |= 0x18;
    }
    battleScriptVars.battleActors[unit].flags &= ~0x2000;
    battleSetup.shownActors[unit].deathEffect = battleWork.actorTimers[unit].firstDeathEffect;
    OnSpeedStatusChange(unit, status, on);
    if (battleScriptVars.battleActors[unit].statuses & DEATH_SENTENCE) {
        StartStatusTimer(unit, 21, 1);
    }
    if (battleScriptVars.battleActors[unit].statuses & BERSERK) {
        QueueBattleEvent(TO_MENU, unit, 8, 0);
    }
    battleWork.unreactingActors &= ~(1 << unit);
}

/*
 * @routine battle 800AF0C4 LetActorActAgain
 * WHAT IT DOES: Status job: a unit may act again.
 * HOW: When nothing else holds it back the menu is told, and an action it had to put off is queued.
 * Entry: the unit, two values not used. Exit: nothing.
 */
void LetActorActAgain(s32 unit, s32 status, s32 on)
{
    if (!(battleScriptVars.battleActors[unit].statuses & (PARALYSED | BERSERK | STONE | STOPPED | CONFUSED | ASLEEP))) {
        QueueBattleEvent(TO_MENU, unit, 6, 0);
    }
    if (!(battleScriptVars.battleActors[unit].statuses & (PARALYSED | STONE | STOPPED | ASLEEP)) && battleWork.busyActors & 1 << unit
        && battleWork.heldActions[unit].priority != NOBODY) {
        QueueBattleAction(&battleWork.heldActions[unit]);
        battleWork.heldActions[unit].priority = NOBODY;
    }
}

/*
 * @routine battle 800AF1A8 OnControlLoss
 * WHAT IT DOES: Status job: a unit acts by itself now.
 * HOW: Queues job 8 for the menu.
 * Entry: the unit. Exit: nothing.
 */
void OnControlLoss(s32 unit)
{
    QueueBattleEvent(TO_MENU, unit, 8, 0);
}

/*
 * @routine battle 800AF1D4 OnControlReturn
 * WHAT IT DOES: Status job: a unit no longer acts by itself.
 * HOW: Only when neither berserk nor confusion is left. The menu is told, and the unit may act again.
 * Entry: the unit, the status, whether it came. Exit: nothing.
 */
void OnControlReturn(s32 unit, s32 status, s32 on)
{
    if (!(battleScriptVars.battleActors[unit].statuses & (BERSERK | CONFUSED))) {
        QueueBattleEvent(TO_MENU, unit, 9, 0);
        LetActorActAgain(unit, status, on);
    }
}

/*
 * @routine battle 800AF264 OnActorHalted
 * WHAT IT DOES: Status job: a status came that stops the unit.
 * HOW: Sets speed and timer, tells the menu and frees the unit from control. Stone, status 14, also ends sleep,
 *      poison, confusion, regeneration and the slow loss of HP.
 * Entry: the unit, the status, whether it came. Exit: nothing.
 */
void OnActorHalted(s32 unit, s32 status, s32 on)
{
    OnSpeedStatusChange(unit, status, on);
    StartStatusTimer(unit, status, on);
    QueueBattleEvent(TO_MENU, unit, 4, 0);
    battleScriptVars.battleActors[unit].statuses &= ~MANIPULATED;
    if (status == 14) {
        battleScriptVars.battleActors[unit].statuses &= ~(DRAINED | REGEN | CONFUSED | POISONED | ASLEEP);
    }
}

/*
 * @routine battle 800AF320 OnActorReleased
 * WHAT IT DOES: Status job: a status that stopped the unit has gone.
 * HOW: Sets the speed, stops the timer and lets the unit act again.
 * Entry: the unit, the status, whether it came. Exit: nothing.
 */
void OnActorReleased(s32 unit, s32 status, s32 on)
{
    OnSpeedStatusChange(unit, status, on);
    StopStatusTimer(unit, status, on);
    LetActorActAgain(unit, status, on);
}

/*
 * @routine battle 800AF380 OnMagicStatusChange
 * WHAT IT DOES: Status job for silence and frog: what the unit can choose from has changed.
 * HOW: Queues job 21 with value 15 for the rules.
 * Entry: the unit. Exit: nothing.
 */
void OnMagicStatusChange(s32 unit)
{
    QueueBattleEvent(TO_RULES, unit, 21, 15);
}

/*
 * @routine battle 800AF3AC UpdateHpDrift
 * WHAT IT DOES: Status job: sets how the HP of a unit change with time.
 * HOW: A 32nd of the most HP is won by regeneration and lost by the opposite status. The status' timer starts
 *      or stops.
 * Entry: the unit, the status, whether it came. Exit: nothing.
 */
void UpdateHpDrift(s32 unit, s32 status, s32 on)
{
    s32 drift;
    s32 amount;
    s32 statuses;

    drift = 0;
    amount = battleScriptVars.battleActors[unit].maxHp >> 5;
    statuses = battleScriptVars.battleActors[unit].statuses;
    if (statuses & SPECIAL_STATUS && battleWork.specialStatusMode == 1) {
        statuses |= DRAINED;
    }
    if (statuses & REGEN) {
        drift += amount;
    }
    if (statuses & DRAINED) {
        drift -= amount;
    }
    battleWork.actorTimers[unit].hpDrift = drift;
    if (on) {
        StartStatusTimer(unit, status, on);
    } else {
        StopStatusTimer(unit, status, on);
    }
}

/*
 * @routine battle 800AF470 OnReflectGained
 * WHAT IT DOES: Status job: Reflect came and turns back three attacks before its last.
 * HOW: Sets the count.
 * Entry: the unit. Exit: nothing.
 */
void OnReflectGained(s32 unit)
{
    battleWork.actorTimers[unit].reflectsLeft = 3;
}

/*
 * @routine battle 800AF494 OnSpecialStatusChange
 * WHAT IT DOES: Status job for SPECIAL_STATUS: does what its mode stands for.
 * HOW: Mode 1 drains HP and stops the unit, modes 0 and 3 only stop it. In mode 3 the unit stands in
 *      animation 19 as long as it lasts.
 * Entry: the unit, the status, whether it came. Exit: nothing.
 */
void OnSpecialStatusChange(s32 unit, s32 status, s32 on)
{
    switch (battleWork.specialStatusMode) {
    case 1:
        UpdateHpDrift(unit, status, on);
    case 0:
    case 3:
        if (on) {
            OnActorHalted(unit, status, on);
        } else {
            OnActorReleased(unit, status, on);
        }
        break;
    }
    if (battleWork.specialStatusMode == 3) {
        battleScriptVars.battleActors[unit].forcedIdleAnimation = on ? 19 : 0;
    }
}

/*
 * @routine battle 800AF594 OnManipulateChange
 * WHAT IT DOES: Status job: a unit came under control or is free again.
 * HOW: Under control it loses its turn. Free, the party member that controlled it is let go and may act.
 * Entry: the unit, the status, whether it came. Exit: nothing.
 */
void OnManipulateChange(s32 unit, s32 status, s32 on)
{
    s32 i;

    QueueBattleEvent(TO_MENU, unit, 10, on);
    if (on) {
        ClearReadyActor(unit);
    } else {
        for (i = 0; i < PARTY; i++) {
            if (battleWork.partyActors[i].manipulatedEnemy == unit) {
                battleWork.partyActors[i].manipulatedEnemy = 0;
                QueueBattleEvent(TO_MENU, i, 6, 0);
            }
        }
        QueueStatusRefresh(unit);
    }
}

/*
 * @routine battle 800AF65C HandleStatusChanges
 * WHAT IT DOES: Carries out what follows from every status that came or went since the last look.
 * HOW: A dead unit first loses all statuses but a few and those it is immune to. Two tables name the job for a
 *      status that comes and for one that goes. A job runs once for a unit, but for numbers 13 and 14, which
 *      run for each status.
 * Entry: nothing. Exit: 1 when the jobs changed statuses again.
 */
s32 HandleStatusChanges(void)
{
    s32 once;
    u8 job;
    s32 on;
    s32 bit;
    s32 status;
    s32 changed;
    s32 now;
    s32 before;
    s32 done;
    s32 i;
    s32 again;

    again = 0;
    for (i = 0; i < UNITS; i++) {
        if (battleScriptVars.battleActors[i].statuses & DEAD) {
            battleScriptVars.battleActors[i].statuses &= battleWork.actorTimers[i].statusImmunity | (SPECIAL_STATUS | SMALL | FROG | DEAD);
        }
    }
    for (i = 0; i < UNITS; i++) {
        now = battleScriptVars.battleActors[i].statuses;
        before = battleScriptVars.battleActors[i].previousStatuses;
        done = 0;
        battleScriptVars.battleActors[i].previousStatuses = battleScriptVars.battleActors[i].statuses;
        if (battleScriptVars.battleActors[i].kind == -1) {
            continue;
        }
        if (before != now) {
            bit = 1;
            changed = before ^ now;
            for (status = 0; status < 32; status++) {
                if (bit & changed) {
                    on = bit & now ? 1 : 0;
                    if (on) {
                        job = statusStartJobs[status];
                    } else {
                        job = statusEndJobs[status];
                    }
                    if (job != 255) {
                        once = 1 << job & ~REPEATED_JOBS;
                        if (!(done & once)) {
                            done |= once;
                            statusChangeRoutines[job](i, status, on);
                        }
                    }
                }
                bit <<= 1;
            }
        }
        if (battleScriptVars.battleActors[i].previousStatuses != battleScriptVars.battleActors[i].statuses) {
            again = 1;
        }
    }
    return again;
}

/*
 * @routine battle 800AF834 FindStatusTimer
 * WHAT IT DOES: Finds the timer that belongs to a status.
 * HOW: Looks through all sixteen; the last one that fits counts.
 * Entry: the status. Exit: the timer, -1 when it has none.
 */
s32 FindStatusTimer(s32 status)
{
    s32 i;
    s32 timer;

    timer = -1;
    for (i = 0; i < TIMERS; i++) {
        if (timedStatusBits[i] == status) {
            timer = i;
        }
    }
    return timer;
}

/*
 * @routine battle 800AF874 GetStatusImmunity
 * WHAT IT DOES: Gives the statuses a unit is safe from.
 * HOW: Its own ones, more in another form, and what its good statuses keep away. Haste and slow go together,
 *      and so do death and a death sentence. An attack that revives may still end a party member's death.
 * Entry: the unit, whether its good statuses count, whether the attack revives. Exit: the statuses; none for
 *      an attack without HAS_ELEMENTS.
 */
s32 GetStatusImmunity(s32 unit, s32 withShields, s32 reviving)
{
    s32 immune;

    immune = battleWork.actorTimers[unit].statusImmunity;
    if (battleWork.actorTimers[unit].flags & 8) {
        immune |= BERSERK | FROG | CONFUSED;
    }
    if (withShields) {
        if (battleScriptVars.battleActors[unit].statuses & RESISTING) {
            immune |= 0x5FFFFFFF;
        }
        if (battleScriptVars.battleActors[unit].statuses & DEATH_FORCE) {
            immune |= DEAD;
        }
    }
    if (battleScriptVars.battleActors[unit].statuses & PEERLESS) {
        immune |= 0x7FFFFFFF;
    }
    if (immune & (HASTED | SLOWED)) {
        immune |= HASTED | SLOWED;
    }
    if (unit < PARTY && reviving) {
        immune &= ~DEAD;
    }
    if (battleScriptVars.battleActors[unit].flags & 0x1000) {
        immune |= DEAD;
    }
    if (immune & DEAD) {
        immune |= DEATH_SENTENCE;
    }
    if (!(currentAttack->attackFlags & HAS_ELEMENTS)) {
        immune = 0;
    }
    return immune;
}
