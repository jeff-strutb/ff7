/* The time that passes in battle: gathered while the picture runs, and given to the rules between actions. */
#include "ff7.h"
#include "attack.h"

/* Two sets, one that gathers and one that is being used. */
extern volatile s32 battleTimeSet;
extern s32 gatheredBattleTime[2];
extern s32 gatheredActorTime[2][UNITS];
extern s32 gatheredCountdownTime[2][UNITS];
/* What is left over of each unit's time below one tick. */
extern s32 actorTimeRest[UNITS];
extern s32 countdownTimeRest[UNITS];
extern s32 hpDriftRest[UNITS];

extern void RunFormationScripts(void);
extern void HandleActorDeath(s32 by, s32 unit, s32 quiet);

/*
 * @routine battle 800AFE98 GetCountdownTimePassed
 * WHAT IT DOES: Gives the time that has gathered for a unit's countdowns.
 * HOW: In whole ticks of 4096.
 * Entry: the unit. Exit: the ticks.
 */
s32 GetCountdownTimePassed(s32 unit)
{
    return gatheredCountdownTime[battleTimeSet][unit] >> 12;
}

/*
 * @routine battle 800AFECC ApplyBattleTimePassed
 * WHAT IT DOES: Applies the time gone by to every unit: HP that come or go, and the timers of the statuses.
 * HOW: Changes the two sets over and uses up the full one, keeping what is less than a tick. Timer 0 follows
 *      the battle's time, timers 2 and 3 the countdown time, the others the unit's own. One that runs out is a
 *      job for the rules. A unit that loses its last HP this way dies.
 * Entry: nothing. Exit: nothing.
 */
void ApplyBattleTimePassed(void)
{
    s32 elapsed;
    s32 left;
    s32 hp;
    s32 most;
    s32 drift;
    s32 change;
    s32 time;
    s32 ticks;
    s32 counted;
    s32 count;
    s32 passed;
    s32 timer;
    s32 i;
    s32 set;
    s32 *times;
    s32 *counts;

    set = battleTimeSet;
    battleTimeSet ^= 1;
    times = gatheredActorTime[set];
    counts = gatheredCountdownTime[set];
    ticks = gatheredBattleTime[set] >> 13;
    gatheredBattleTime[set] &= 0x1FFF;
    for (i = 0; i < UNITS; i++) {
        drift = battleWork.actorTimers[i].hpDrift;
        time = times[i];
        count = counts[i];
        actorTimeRest[i] += time;
        passed = actorTimeRest[i] >> 13;
        actorTimeRest[i] &= 0x1FFF;
        countdownTimeRest[i] += count;
        counted = countdownTimeRest[i] >> 12;
        countdownTimeRest[i] &= 0xFFF;
        hpDriftRest[i] += time * drift;
        change = hpDriftRest[i] >> 15;
        hpDriftRest[i] &= 0x7FFF;
        times[i] = 0;
        counts[i] = 0;
        if (!(battleScriptVars.battleActors[i].statuses & DEAD)) {
            hp = battleScriptVars.battleActors[i].hp + change;
            most = battleScriptVars.battleActors[i].maxHp;
            if (hp < 0) {
                battleScriptVars.battleActors[i].statuses |= DEAD;
                HandleActorDeath(i, i, 1);
                RunFormationScripts();
                hp = 0;
            } else if (hp > most) {
                hp = most;
            }
            battleScriptVars.battleActors[i].hp = hp;
        }
        for (timer = 0; timer < 16; timer++) {
            left = battleWork.actorTimers[i].statusTimers[timer];
            if (left) {
                switch (timer) {
                case 0:
                    elapsed = ticks;
                    break;
                case 2:
                case 3:
                    elapsed = counted;
                    break;
                default:
                    elapsed = passed;
                    break;
                }
                left -= elapsed;
                if (left < 0) {
                    left = 0;
                }
                if (!left) {
                    QueueBattleEvent(TO_RULES, i, timer, timer);
                }
                battleWork.actorTimers[i].statusTimers[timer] = left;
            }
        }
    }
}

/*
 * @routine battle 800B0170 AddBattleTime
 * WHAT IT DOES: Gathers the time of one frame.
 * HOW: Adds the battle's step and each unit's two steps to the set that is open.
 * Entry: nothing. Exit: nothing.
 */
void AddBattleTime(void)
{
    s32 *ticks;
    s32 i;
    s32 *times;
    s32 *counts;

    times = gatheredActorTime[battleTimeSet];
    counts = gatheredCountdownTime[battleTimeSet];
    ticks = &gatheredBattleTime[battleTimeSet];
    *ticks += battleWork.battleTimeStep;
    for (i = 0; i < UNITS; i++) {
        times[i] += battleWork.actorTimers[i].timeStep;
        counts[i] += battleWork.actorTimers[i].countdownStep;
    }
}

/*
 * @routine battle 800B0234 UpdateMemberGauges
 * WHAT IT DOES: Shows the party HP, MP and two countdowns as they are at this moment.
 * HOW: Adds what the gathered time will do to the values the rules know. The countdowns are statuses' timers 4
 *      and 5, doubled. HP and MP stand still while the scripts have bit 2 set.
 * Entry: nothing. Exit: nothing; writes the menu's records.
 */
void UpdateMemberGauges(void)
{
    s32 drift;
    s32 mp;
    s32 stoneTime;
    s32 time;
    s32 hp;
    s32 deathTime;
    s32 i;
    s32 *times;

    times = gatheredActorTime[battleTimeSet];
    for (i = 0; i < PARTY; i++) {
        drift = battleWork.actorTimers[i].hpDrift;
        hp = battleWork.actorTimers[i].shownHp;
        mp = battleWork.actorTimers[i].shownMp;
        deathTime = battleWork.actorTimers[i].statusTimers[4];
        stoneTime = battleWork.actorTimers[i].statusTimers[5];
        time = times[i];
        hp += drift * time >> 15;
        if (hp < 0) {
            hp = 0;
        } else if (hp > battleScriptVars.battleActors[i].maxHp) {
            hp = battleScriptVars.battleActors[i].maxHp;
        }
        deathTime -= time >> 13;
        stoneTime -= time >> 13;
        if (deathTime < 0) {
            deathTime = 0;
        }
        if (stoneTime < 0) {
            stoneTime = 0;
        }
        if (!(battleScriptVars.specialBattleFlags & 2)) {
            memberBattleRecords[i].hp = hp;
            memberBattleRecords[i].mp = mp;
        }
        memberBattleRecords[i].deathTime = deathTime * 2;
        memberBattleRecords[i].stoneTime = stoneTime * 2;
    }
}
