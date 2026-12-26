#include "game.h"

/* WHAT IT DOES: Tells how much countdown time an actor has had since the last action.
 * HOW: Reads the sum that is being filled now and drops the low twelve bits.
 * Entry: the actor.
 * Exit: the time in whole units of the timers. */
/* @implements 0x004351C0 ff7 GetCountdownTimePassed */
int GetCountdownTimePassed(int actor)
{
    return *(int *)((char *)countdownTimeSums + timeSumSet * 40 + actor * 4) >> 12;
}

/* WHAT IT DOES: Gives the time that has passed since the last action to all timers of the
 *      actors.
 * HOW: Two sets of sums take turns: the one that was filled is used up here, while the other
 *      starts to fill. Regeneration and the like change the HP by drift times time; an actor
 *      that falls below zero dies as if it had killed itself. Each running timer is lowered:
 *      timer 0 by battle time, 2 and 3 by the countdown time, the others by the actor's own
 *      time. A timer at zero queues an event. Remainders are kept for the next time.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004351DA ff7 ApplyBattleTimePassed */
void ApplyBattleTimePassed(void)
{
    int ownTimePassed;
    int theTimeLeft;
    int newHp;
    int curMaxHp;
    int drift;
    int thisHpChange;
    int curActorTime;
    int downUnits;
    int theDownTime;
    int actorUnits;
    int ownTimer;
    int i;
    int set;
    int *actorSums;
    int *downSums;
    int thisBattleUnits;

    set = timeSumSet;
    timeSumSet ^= 1;
    actorSums = (int *)(set * 40 + (int)actorTimeSums);
    downSums = (int *)(set * 40 + (int)&countdownTimeSums[0].firstSum);
    thisBattleUnits = battleTimeSums[set] >> 13;
    battleTimeSums[set] &= 0x1fff;
    for (i = 0; i < 10; i++) {
        drift = actorTimers[i].hpDrift;
        curActorTime = actorSums[i];
        theDownTime = downSums[i];
        actorTimeRemainders[i] += curActorTime;
        actorUnits = actorTimeRemainders[i] >> 13;
        actorTimeRemainders[i] &= 0x1fff;
        countdownRemainders[i] += theDownTime;
        downUnits = countdownRemainders[i] >> 12;
        countdownRemainders[i] &= 0xfff;
        hpDriftRemainders[i] += curActorTime * drift;
        thisHpChange = hpDriftRemainders[i] >> 15;
        hpDriftRemainders[i] &= 0x7fff;
        actorSums[i] = 0;
        downSums[i] = 0;
        if (!(battleActors[i].statuses & 1)) {
            newHp = (u32)battleActors[i].hp + thisHpChange;
            curMaxHp = battleActors[i].maxHp;
            if (newHp < 0) {
                battleActors[i].statuses |= 1;
                HandleActorDeath(i, i, 1);
                RunFormationScripts();
                newHp = 0;
            } else if (newHp > curMaxHp) {
                newHp = curMaxHp;
            }
            battleActors[i].hp = newHp;
        }
        for (ownTimer = 0; ownTimer < 16; ownTimer++) {
            theTimeLeft = *(u8 *)((char *)actorTimers + i * 68 + ownTimer + 16);
            if (theTimeLeft) {
                switch (ownTimer) {
                case 0:
                    ownTimePassed = thisBattleUnits;
                    break;
                case 2:
                case 3:
                    ownTimePassed = downUnits;
                    break;
                default:
                    ownTimePassed = actorUnits;
                }
                theTimeLeft -= ownTimePassed;
                if (theTimeLeft < 0) {
                    theTimeLeft = 0;
                }
                if (!theTimeLeft) {
                    QueueBattleEvent(2, i, ownTimer, ownTimer);
                }
                *(u8 *)((char *)actorTimers + i * 68 + ownTimer + 16) = theTimeLeft;
            }
        }
    }
}

/* WHAT IT DOES: Adds one step of time to the sums of the battle.
 * HOW: Each actor has a step for its own time, which haste and slow change, and one for the
 *      countdowns.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004354AF ff7 AddBattleTime */
void AddBattleTime(void)
{
    int *battleSum;
    int i;
    int *actorSums;
    int *downSums;

    actorSums = (int *)(timeSumSet * 40 + (int)actorTimeSums);
    downSums = (int *)(timeSumSet * 40 + (int)&countdownTimeSums[0].firstSum);
    battleSum = (int *)((int)&battleTimeSums[0] + timeSumSet * 4);
    *battleSum += battleTimeStep;
    for (i = 0; i < 10; i++) {
        actorSums[i] += actorTimers[i].timeStep;
        downSums[i] += actorTimers[i].countdownStep;
    }
}

/* WHAT IT DOES: Works out the HP, MP and barrier gauges that the menu shows for the three party
 *      members.
 * HOW: Adds to the shown values what the time since the last action will change, without
 *      changing the battle itself. HP stay between 0 and the most. HP and MP are left alone
 *      when bit 1 of specialBattleFlags is set. Both barriers are doubled for the gauge.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00435560 ff7 UpdateMemberGauges */
void UpdateMemberGauges(void)
{
    int drift;
    int mpNow;
    int magicBarrier;
    int myTimePassed;
    int shownHpNow;
    int theBarrier;
    int member;
    int *actorSums;

    actorSums = (int *)(timeSumSet * 40 + (int)actorTimeSums);
    for (member = 0; member < 3; member++) {
        drift = actorTimers[member].hpDrift;
        shownHpNow = actorTimers[member].shownHp;
        mpNow = actorTimers[member].shownMp;
        theBarrier = actorTimers[member].barrierTimer;
        magicBarrier = actorTimers[member].magicBarrierTimer;
        myTimePassed = actorSums[member];
        shownHpNow += drift * myTimePassed >> 15;
        if (shownHpNow < 0) {
            shownHpNow = 0;
        } else if (shownHpNow > (u32)battleActors[member].maxHp) {
            shownHpNow = battleActors[member].maxHp;
        }
        theBarrier -= myTimePassed >> 13;
        magicBarrier -= myTimePassed >> 13;
        if (theBarrier < 0) {
            theBarrier = 0;
        }
        if (magicBarrier < 0) {
            magicBarrier = 0;
        }
        if (!(specialBattleFlags & 2)) {
            memberStats[member].hp = shownHpNow;
            memberStats[member].mp = mpNow;
        }
        memberStats[member].shownBarrier = theBarrier * 2;
        memberStats[member].shownMagicBarrier = magicBarrier * 2;
    }
}
