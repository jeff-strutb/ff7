/* What is seen of an attack that takes something from its target: the same as sucking blood, with a sound of its own. */
#include "../m_altema/battle_calls.h"

extern void DrawAbsorbingAttackerSpark(void);
extern void DrawAbsorbingModel(void);

/*
 * @routine m_q_shu 801B0C5C RunAbsorbing
 * WHAT IT DOES: Runs the attack on one target.
 * HOW: It sends the thing off at once, from above the attacker to a place above the target, in 20 steps. At frame 90 the target is hit and the
 *      attacker sounds. Round that time four sparks a frame appear near random parts of the attacker. It ends at frame 110.
 * Entry: nothing; the running task holds the attacker's middle in place, the target's in step, and both numbers. Exit: nothing.
 */
void RunAbsorbing(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s32 height;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawAbsorbingModel)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy - 400;
            piece->place.vz = task->place.vz;
            piece->step.vx = (task->step.vx - piece->place.vx) / 20;
            height = piece->place.vy + 800;
            piece->step.vy = (task->step.vy - height) / 20;
            piece->step.vz = (task->step.vz - piece->place.vz) / 20;
        }
        if (task->frame == 90) {
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(31, task->otherActor, 64);
        }
        if (task->frame >= 87 && task->frame < 102) {
            for (i = 0; i < 4; i++) {
                piece = &effect_tasks[StartEffectTask(DrawAbsorbingAttackerSpark)];
                GetActorBonePosition(task->otherActor, rand() % battleModels[task->otherActor].partCount, &piece->place);
                piece->place.vx += rand() % 600 - 300;
                piece->place.vy += rand() % 600 - 300;
                piece->place.vz += rand() % 600 - 300;
            }
        }
        task->frame++;
        if (task->frame == 110) {
            task->state = -1;
        }
    }
}
