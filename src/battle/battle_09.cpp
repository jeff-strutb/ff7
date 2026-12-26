#include "game.h"

/* WHAT IT DOES: Notes how many animation records and target results there are now.
 * HOW: Keeps both counts, so that later ones can be thrown away.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00436BA0 ff7 SaveAnimQueuePlace */
void SaveAnimQueuePlace(void)
{
    savedAnimRecordCount = animRecordCount;
    savedTargetResultCount = targetResultCount;
}

/* WHAT IT DOES: Throws away all animation records and target results made since
 *      SaveAnimQueuePlace.
 * HOW: Puts both counts back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00436BBB ff7 RestoreAnimQueuePlace */
void RestoreAnimQueuePlace(void)
{
    animRecordCount = savedAnimRecordCount;
    targetResultCount = savedTargetResultCount;
}

/* WHAT IT DOES: Gives a new record for an animation that is to be played after the action.
 * HOW: Its targets start at the next free target result. The 64 records can not run over: the
 *      last one is used again.
 * Entry: nothing.
 * Exit: the record. */
/* @implements 0x00436BD6 ff7 NewAnimRecord */
AnimRecord *NewAnimRecord(void)
{
    AnimRecord *record;

    record = &animRecords[animRecordCount];
    record->command = 0;
    record->action = 0;
    record->firstTarget = targetResultCount;
    if (animRecordCount < 64) {
        animRecordCount++;
    }
    return record;
}

/* WHAT IT DOES: Gives a new record for what an animation does to one target.
 * HOW: It has no damage at first. The 128 records can not run over: the last one is used again.
 * Entry: nothing.
 * Exit: the record. */
/* @implements 0x00436C25 ff7 NewTargetResult */
TargetResult *NewTargetResult(void)
{
    TargetResult *result;

    result = &targetResults[targetResultCount];
    result->damageRecord = 255;
    if (targetResultCount < 128) {
        targetResultCount++;
    }
    return result;
}

/* WHAT IT DOES: Makes sure that a target that is hit several times dies only at the last hit.
 * HOW: Goes through all target results and clears the kill flag of each earlier one of the same
 *      target.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00436C62 ff7 KeepLastKillFlag */
void KeepLastKillFlag(void)
{
    int theTarget;
    int index;
    int lastKill[10];

    for (index = 0; index < 10; index++) {
        lastKill[index] = -1;
    }
    for (index = 0; index < targetResultCount; index++) {
        theTarget = targetResults[index].target;
        if (theTarget != -1 && *(u16 *)&targetResults[index].flags & 4) {
            if (lastKill[theTarget] != -1) {
                *(u16 *)&targetResults[lastKill[theTarget]].flags &= 0xfffb;
            }
            lastKill[theTarget] = index;
        }
    }
}

/* WHAT IT DOES: Gives a new record for the damage that is shown over a target.
 * HOW: The records are a ring of 128. HP and MP left are set to 0xFFFF, which stands for no
 *      change.
 * Entry: the target result it belongs to.
 * Exit: the record. */
/* @implements 0x00436D17 ff7 NewDamageRecord */
DamageRecord *NewDamageRecord(TargetResult *result)
{
    DamageRecord *record;

    record = &damageRecords[nextDamageRecord];
    result->damageRecord = nextDamageRecord;
    record->target = result->target;
    record->hpLeft = 0xffff;
    record->mpLeft = 0xffff;
    nextDamageRecord = nextDamageRecord + 1 & 0x7f;
    return record;
}

/* WHAT IT DOES: Ends the list of target results of an animation.
 * HOW: Adds a result with the target 255.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00436D6F ff7 EndTargetResults */
void EndTargetResults(void)
{
    TargetResult *result;

    result = NewTargetResult();
    result->target = 255;
}

/* WHAT IT DOES: Puts a record in the list of animations that shows something other than an
 *      attack, such as a message.
 * HOW: The record has neither camera nor targets.
 * Entry: the actor, the kind of the record, the animation, its argument.
 * Exit: nothing. */
/* @implements 0x00436D85 ff7 QueueAnimNote */
void QueueAnimNote(int actorArg, u8 kindArg, int animationArg, int argumentArg)
{
    AnimRecord *record;

    record = NewAnimRecord();
    record->actor = actorArg;
    record->kind = kindArg;
    record->animation = animationArg;
    record->argument = argumentArg;
    record->camera = 0xffff;
    record->firstTarget = 0xffff;
}

/* WHAT IT DOES: Writes a command and its attack in the last animation record.
 * HOW: Does nothing when there is no record.
 * Entry: the command, the attack.
 * Exit: nothing. */
/* @implements 0x00436DCC ff7 SetLastAnimRecordAction */
void SetLastAnimRecordAction(int commandArg, u8 actionArg)
{
    AnimRecord *record;

    if (animRecordCount) {
        record = &animRecords[animRecordCount - 1];
        record->command = commandArg;
        record->action = actionArg;
    }
}

/* WHAT IT DOES: Takes the camera movement out of the last animation record.
 * HOW: Does nothing when there is no record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00436E02 ff7 ClearLastAnimRecordCamera */
void ClearLastAnimRecordCamera(void)
{
    if (animRecordCount) {
        animRecords[animRecordCount - 1].camera = 0xffff;
    }
}

/* WHAT IT DOES: Empties the lists of animation records and target results.
 * HOW: Sets both counts to zero and marks the first record as the end.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00436E24 ff7 ClearAnimQueue */
void ClearAnimQueue(void)
{
    animRecordCount = 0;
    targetResultCount = 0;
    animRecords[0].actor = 255;
}

/* WHAT IT DOES: Takes the last animation record back.
 * HOW: Lowers the count when there is one.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00436E44 ff7 DropLastAnimRecord */
void DropLastAnimRecord(void)
{
    if (animRecordCount) {
        animRecordCount--;
    }
}

/* WHAT IT DOES: Says at the start of the animations whether the turn gauges have to wait for
 *      them.
 * HOW: Only in the battle modes recommended and wait. With animations of a turn (priority 6)
 *      the marks are set to 1, or to 3 when another turn waits in the queue. Without animations
 *      the marks are cleared.
 * Entry: not 0 when there are animations to be played.
 * Exit: nothing; an event sets the marks. */
/* @implements 0x00436E5F ff7 UpdateGaugeWait */
void UpdateGaugeWait(int hasAnimations)
{
    int marks;

    if (turnWaitMode > 0) {
        if (hasAnimations) {
            if (currentActionPriority == 6) {
                marks = 1;
                if (actionQueueRead6 != actionQueueWrite6) {
                    marks = 3;
                }
                QueueBattleEvent(0, 0, 7, marks);
            }
        } else {
            if (GetOrSetGaugeWait(-1)) {
                QueueBattleEvent(0, 0, 7, 0);
            }
        }
    }
}

/* WHAT IT DOES: Plays all animations that an action has put in the list.
 * HOW: At the start the list is closed and the enemies that take part get their new idle
 *      animation. Then the records are played over many calls. At the end the list is emptied
 *      and all enemies get their idle animation.
 * Entry: nothing.
 * Exit: nothing; animationsDone is 1 when all are played. */
/* @implements 0x00436EDA ff7 RunBattleAnimations */
void RunBattleAnimations(void)
{
    int curActor;
    AnimRecord *lastRecord;
    int i;

    switch (battleAnimationsStep) {
    case 0:
        UpdateGaugeWait(animRecordCount);
        if (animRecordCount) {
            lastRecord = NewAnimRecord();
            lastRecord->actor = 255;
        }
        for (i = 0; i < 64; i++) {
            curActor = animRecords[i].actor;
            if (curActor != -1) {
                if (curActor >= 4 && curActor < 10) {
                    shownActors[curActor].idleAnimation = battleActors[curActor].idleAnimation;
                }
            } else {
                break;
            }
        }
        battleAnimationsStep = 1;
    case 1:
        RunAnimRecords();
        if (animRecordsDone) {
            animRecordsDone = 0;
            ClearAnimQueue();
            for (i = 4; i < 10; i++) {
                shownActors[i].idleAnimation = battleActors[i].idleAnimation;
            }
            battleAnimationsStep = 0;
            animationsDone = 1;
        }
        break;
    default:
        battleAnimationsStep = 0;
        animationsDone = 1;
    }
}

/* WHAT IT DOES: Plays the animations that are left in the list, when there are any.
 * HOW: Has to be called in every frame until pendingAnimationsDone is 1.
 *      pendingAnimationsStarted tells whether there was anything to play.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00437002 ff7 RunPendingAnimations */
void RunPendingAnimations(void)
{
    switch (pendingAnimationsStep) {
    case 0:
        if (animRecordCount) {
            pendingAnimationsStep = 1;
            pendingAnimationsStarted = 1;
        } else {
            pendingAnimationsStep = 0;
            pendingAnimationsDone = 1;
            pendingAnimationsStarted = 0;
            break;
        }
    case 1:
        RunBattleAnimations();
        if (animationsDone) {
            animationsDone = 0;
            pendingAnimationsDone = 1;
            pendingAnimationsStep = 0;
        }
        break;
    default:
        pendingAnimationsDone = 1;
        pendingAnimationsStep = 0;
    }
}

/* WHAT IT DOES: Takes the kill flag out of all target results of one target.
 * HOW: Goes through all 128 records.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x004370A1 ff7 ClearKillFlags */
void ClearKillFlags(int targetArg)
{
    int index;
    TargetResult *result;

    for (index = 0; index < 128; index++) {
        result = &targetResults[index];
        if (result->target == targetArg) {
            *(u16 *)((char *)result + 4) &= 0xfffb;
        }
    }
}

/* WHAT IT DOES: Changes the way a target reacts, in the target results that are made already.
 * HOW: Replaces one reaction by another, in all results of the target or only in those that
 *      kill it.
 * Entry: the target, the old reaction, the new one, 1 for the killing results only.
 * Exit: nothing. */
/* @implements 0x004370F5 ff7 ReplaceTargetReaction */
void ReplaceTargetReaction(int targetArg, int oldReaction, int newReaction, int killsOnly)
{
    int index;
    TargetResult *result;

    for (index = 0; index < 128; index++) {
        result = &targetResults[index];
        if (result->target == targetArg && result->reaction == oldReaction) {
            if (killsOnly == 1) {
                if (*(u16 *)&result->flags & 4) {
                    result->reaction = newReaction;
                }
            } else {
                result->reaction = newReaction;
            }
        }
    }
}

/* WHAT IT DOES: Lets the gauges of a party member follow the damage at the moment it is shown.
 * HOW: Takes the HP and MP left from the damage record. Values above the most a member can
 *      have, such as 0xFFFF, are ignored. The first parameter is not used.
 * Entry: a value that is not used, the damage record or a number below 0.
 * Exit: nothing. */
/* @implements 0x0043716C ff7 ShowDamageOnGauges */
void ShowDamageOnGauges(s16 notUsed, s16 damageRecord)
{
    int member;

    if (damageRecord >= 0) {
        member = damageRecords[damageRecord].target;
        if (member >= 0 && member < 3) {
            if (*(u16 *)&damageRecords[damageRecord].hpLeft <= (u32)battleActors[member].maxHp) {
                actorTimers[member].shownHp = *(u16 *)&damageRecords[damageRecord].hpLeft;
            }
            if (*(u16 *)&damageRecords[damageRecord].mpLeft <= battleActors[member].maxMp) {
                actorTimers[member].shownMp = *(u16 *)&damageRecords[damageRecord].mpLeft;
            }
        }
    }
}
