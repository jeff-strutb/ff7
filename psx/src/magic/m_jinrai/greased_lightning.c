/* The course of the limit break Greased Lightning. */
#include "../m_jibaku2/attack_calls.h"

extern void UpdateGreasedLightningCut(void);

/*
 * @routine m_jinrai 801B00E0 RunGreasedLightning
 * WHAT IT DOES: Runs the two flashes at one target.
 * HOW: A flash with its sound in the frames 22 and 55, another sound in frame 30. The hit comes with the second flash, and frame 70 is the end.
 * Entry: nothing; the running task holds the target's middle in step. Exit: nothing.
 */
void RunGreasedLightning(void)
{
    MovingEffectTask *task;
    MovingEffectTask *flash;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 22 || task->frame == 55) {
            flash = &effect_tasks[StartEffectTask(UpdateGreasedLightningCut)];
            flash->place.vx = task->step.vx;
            flash->place.vy = task->step.vy;
            flash->place.vz = task->step.vz;
            PlayBattleSoundAtActor(341, task->otherActor, 0);
        }
        if (task->frame == 30) {
            PlayBattleSoundAtActor(48, task->otherActor, 0);
        }
        if (task->frame == 55) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 70) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jinrai 801B01E4 StartGreasedLightningOnTarget
 * WHAT IT DOES: Starts the flashes at one target.
 * HOW: Their task starts with the middle of the attacker's body as its place and the middle of the target's body in step.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartGreasedLightningOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunGreasedLightning)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    task->otherActor = attacker;
}
