/* The show of an action: the list of its steps, the list of its hits and the numbers they leave. */
#include "ff7.h"
#include "battle_rules.h"

#define FALLS 4
#define STEPS 64
#define HITS 128

extern s32 nextDamageRecord;
extern s32 savedAnimRecordCount;
extern s32 savedTargetResultCount;
extern DamageRecord damageRecords[];
extern void BattleErrorStop(void);

/*
 * @routine battle 800A2EFC SaveAnimQueuePlace
 * WHAT IT DOES: Remembers how long the lists of steps and hits are.
 * HOW: Copies both counts.
 * Entry: nothing. Exit: nothing; sets savedAnimRecordCount and savedTargetResultCount.
 */
void SaveAnimQueuePlace(void)
{
    savedAnimRecordCount = animRecordCount;
    savedTargetResultCount = targetResultCount;
}

/*
 * @routine battle 800A2F24 RestoreAnimQueuePlace
 * WHAT IT DOES: Takes back all steps and hits added since the lengths were remembered.
 * HOW: Copies both counts back.
 * Entry: nothing. Exit: nothing.
 */
void RestoreAnimQueuePlace(void)
{
    animRecordCount = savedAnimRecordCount;
    targetResultCount = savedTargetResultCount;
}

/*
 * @routine battle 800A2F4C NewAnimRecord
 * WHAT IT DOES: Gives a new step at the end of the show.
 * HOW: Its hits begin where the list of hits ends now. A full list gives an error and the last entry again.
 * Entry: nothing. Exit: the step.
 */
AnimRecord *NewAnimRecord(void)
{
    AnimRecord *step;

    step = &animRecords[animRecordCount];
    step->command = 0;
    step->action = 0;
    step->firstTarget = targetResultCount;
    if (animRecordCount < STEPS) {
        animRecordCount++;
    } else {
        BattleErrorSet(40);
    }
    return step;
}

/*
 * @routine battle 800A2FD0 NewTargetResult
 * WHAT IT DOES: Gives a new hit at the end of the list of hits.
 * HOW: It has no numbers yet. A full list gives an error and the last entry again.
 * Entry: nothing. Exit: the hit.
 */
TargetResult *NewTargetResult(void)
{
    TargetResult *hit;

    hit = &targetResults[targetResultCount];
    hit->damageRecord = -1;
    if (targetResultCount < HITS) {
        targetResultCount++;
    } else {
        BattleErrorSet(40);
    }
    return hit;
}

/*
 * @routine battle 800A304C KeepLastKillFlag
 * WHAT IT DOES: Lets each unit fall only once in a show, at the last hit that kills it.
 * HOW: Walks the hits and remembers the last fatal one of each unit; when another comes, the mark of the
 *      one before is taken away.
 * Entry: nothing. Exit: nothing.
 */
void KeepLastKillFlag(void)
{
    s32 unit;
    s32 i;
    s32 last[UNITS];

    for (i = 0; i < UNITS; i++) {
        last[i] = -1;
    }
    for (i = 0; i < targetResultCount; i++) {
        unit = targetResults[i].target;
        if (unit != -1 && targetResults[i].flags & FALLS) {
            if (last[unit] != -1) {
                targetResults[last[unit]].flags &= 0xFFFB;
            }
            last[unit] = i;
        }
    }
}

/*
 * @routine battle 800A311C NewDamageRecord
 * WHAT IT DOES: Gives a hit its record of numbers.
 * HOW: The records are used in a ring of 128. The new HP and MP start as unknown.
 * Entry: the hit. Exit: the record.
 */
DamageRecord *NewDamageRecord(TargetResult *hit)
{
    DamageRecord *numbers;

    numbers = &damageRecords[nextDamageRecord];
    hit->damageRecord = nextDamageRecord;
    numbers->target = hit->target;
    numbers->hpLeft = NOTHING;
    numbers->mpLeft = NOTHING;
    nextDamageRecord = (nextDamageRecord + 1) & 0x7F;
    return numbers;
}

/*
 * @routine battle 800A317C EndTargetResults
 * WHAT IT DOES: Ends the hits of a step.
 * HOW: Adds a hit with nobody in it.
 * Entry: nothing. Exit: nothing.
 */
void EndTargetResults(void)
{
    TargetResult *hit;

    hit = NewTargetResult();
    hit->target = -1;
}

/*
 * @routine battle 800A31A0 QueueAnimNote
 * WHAT IT DOES: Adds a step without hits to the show.
 * HOW: Fills a new entry; it has no camera.
 * Entry: the unit, the kind of step, what it shows, a value. Exit: nothing.
 */
void QueueAnimNote(s32 unit, s32 kind, s32 what, s32 value)
{
    AnimRecord *step;

    step = NewAnimRecord();
    step->actor = unit;
    step->kind = kind;
    step->animation = what;
    step->argument = value;
    step->camera = -1;
    step->firstTarget = -1;
}

/*
 * @routine battle 800A3208 SetLastAnimRecordAction
 * WHAT IT DOES: Sets two bytes of the newest step: for a text, how long it stays and how.
 * HOW: Nothing happens when the show is empty.
 * Entry: the two values. Exit: nothing.
 */
void SetLastAnimRecordAction(s32 command, s32 action)
{
    AnimRecord *step;

    if (animRecordCount) {
        step = &animRecords[animRecordCount - 1];
        step->command = command;
        step->action = action;
    }
}

/*
 * @routine battle 800A3240 ClearLastAnimRecordCamera
 * WHAT IT DOES: Takes the camera away from the newest step.
 * HOW: Nothing happens when the show is empty.
 * Entry: nothing. Exit: nothing.
 */
void ClearLastAnimRecordCamera(void)
{
    if (animRecordCount) {
        animRecords[animRecordCount - 1].camera = -1;
    }
}

/*
 * @routine battle 800A3278 ClearAnimQueue
 * WHAT IT DOES: Empties the show.
 * HOW: Clears both counts and ends the list at its first step.
 * Entry: nothing. Exit: nothing.
 */
void ClearAnimQueue(void)
{
    animRecordCount = 0;
    targetResultCount = 0;
    animRecords[0].actor = -1;
}

/*
 * @routine battle 800A329C DropLastAnimRecord
 * WHAT IT DOES: Takes back the newest step. Nothing is known to call it.
 * HOW: Lowers the count when there is one.
 * Entry: nothing. Exit: nothing.
 */
void DropLastAnimRecord(void)
{
    if (animRecordCount) {
        animRecordCount--;
    }
}

/*
 * @routine battle 800A32C0 UpdateGaugeWait
 * WHAT IT DOES: Tells the menu whether the battle is busy with a show.
 * HOW: Only in the modes where time waits. When a unit's own turn begins the menu learns whether more of
 *      them are queued; when the show is empty it is told only if it was busy before.
 * Entry: 0 when nothing is shown. Exit: nothing.
 */
void UpdateGaugeWait(s32 busy)
{
    s32 state;

    if (battleWork.waitMode > 0) {
        if (busy) {
            if (battleWork.currentActionPriority == 6) {
                state = 1;
                if (battleWork.actionQueueRead[6] != battleWork.actionQueueWrite[6]) {
                    state = 3;
                }
                QueueBattleEvent(TO_MENU, 0, 7, state);
            }
        } else {
            if (GetOrSetGaugeWait(-1)) {
                QueueBattleEvent(TO_MENU, 0, 7, 0);
            }
        }
    }
}

/*
 * @routine battle 800A3354 RunBattleAnimations
 * WHAT IT DOES: Plays the show that was gathered and empties it.
 * HOW: Ends the list, gives the enemies in it their standing animation as it is now, and lets the drawing
 *      part run. After it all six enemies get theirs. With an empty list it draws one picture.
 * Entry: nothing. Exit: nothing.
 */
void RunBattleAnimations(void)
{
    s32 unit;
    AnimRecord *step;
    s32 i;

    UpdateGaugeWait(animRecordCount);
    if (animRecordCount) {
        step = NewAnimRecord();
        step->actor = -1;
    }
    BattleErrorStop();
    for (i = 0; i < STEPS; i++) {
        unit = animRecords[i].actor;
        if (unit != -1) {
            if (unit >= FIRST_ENEMY && unit < UNITS) {
                shown_actors[unit].idleAnimation = battleScriptVars.battleActors[unit].idleAnimation;
            }
        } else {
            break;
        }
    }
    RunAnimRecords();
    ClearAnimQueue();
    for (i = FIRST_ENEMY; i < UNITS; i++) {
        shown_actors[i].idleAnimation = battleScriptVars.battleActors[i].idleAnimation;
    }
}

/*
 * @routine battle 800A345C RunPendingAnimations
 * WHAT IT DOES: Plays the show when there is one.
 * HOW: One test.
 * Entry: nothing. Exit: nothing.
 */
void RunPendingAnimations(void)
{
    if (animRecordCount) {
        RunBattleAnimations();
    }
}

/*
 * @routine battle 800A3488 ClearKillFlags
 * WHAT IT DOES: Keeps a unit on its feet in the hits that are queued.
 * HOW: Takes the falling mark from all of its hits.
 * Entry: the unit. Exit: nothing.
 */
void ClearKillFlags(s32 unit)
{
    TargetResult *hit;
    s32 i;

    for (i = 0; i < HITS; i++) {
        hit = &targetResults[i];
        if (hit->target == unit) {
            hit->flags &= 0xFFFB;
        }
    }
}

/*
 * @routine battle 800A34CC ReplaceTargetReaction
 * WHAT IT DOES: Changes the animation of a unit in the hits that are queued.
 * HOW: Only where it is the one given; with the last parameter 1, only where the unit also falls.
 * Entry: the unit, the old animation, the new one, the choice. Exit: nothing.
 */
void ReplaceTargetReaction(s32 unit, s32 from, s32 to, s32 dying_only)
{
    TargetResult *hit;
    s32 i;

    for (i = 0; i < HITS; i++) {
        hit = &targetResults[i];
        if (hit->target == unit && hit->reaction == from) {
            if (dying_only == 1) {
                if (hit->flags & FALLS) {
                    hit->reaction = to;
                }
            } else {
                hit->reaction = to;
            }
        }
    }
}

/*
 * @routine battle 800A3534 ShowDamageOnGauges
 * WHAT IT DOES: Lets the menu show the HP and MP a hit leaves, when the hit is seen.
 * HOW: For party members only. A value above the maximum is the mark for unknown and changes nothing.
 * Entry: not used, the number of the record. Exit: nothing.
 */
void ShowDamageOnGauges(s16 unused, s16 record)
{
    s32 unit;

    if (record >= 0) {
        unit = damageRecords[record].target;
        if (unit >= 0 && unit < PARTY) {
            if (damageRecords[record].hpLeft <= battleScriptVars.battleActors[unit].maxHp) {
                battleWork.actorTimers[unit].shownHp = damageRecords[record].hpLeft;
            }
            if (damageRecords[record].mpLeft <= battleScriptVars.battleActors[unit].maxMp) {
                battleWork.actorTimers[unit].shownMp = damageRecords[record].mpLeft;
            }
        }
    }
}
