/* The enemy skill that throws a stream of pieces at one target: its timetable and its start. */
#include "jammer.h"

/*
 * @routine m_jammer 801B050C RunJammer
 * WHAT IT DOES: Runs the effect on one target.
 * HOW: For 20 frames a piece flies off in each frame, to reach the target in 15, a little beside the straight way. In frame 24 a ring opens at the
 *      target with a sound. From frame 25 to 35 two bursts in each frame fly round it, and it is hit in frame 30.
 * Entry: nothing; the running task counts the frames and holds the two places. Exit: the parts run as tasks.
 */
void RunJammer(void)
{
    SVECTOR offset;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *part;
    s16 i;
    s16 angle;
    MovingEffectTask *task;
    s16 burstAngle;

    task = RUNNING;
    if (!battle_paused) {
        if (task->frame < 20) {
            part = START(DrawJammerPicture);
            part->place.vx = task->place.vx;
            part->place.vy = task->place.vy;
            part->place.vz = task->place.vz;
            part->step.vx = (task->step.vx - task->place.vx) / 15;
            part->step.vy = (task->step.vy - task->place.vy) / 15;
            part->step.vz = (task->step.vz - task->place.vz) / 15;
            angle = rand() % 0x1000;
            offset.vx = rcos(angle) * 60 >> 12;
            offset.vy = rsin(angle) * 60 >> 12;
            offset.vz = 0;
            turn.vx = turn.vz = 0;
            turn.vy = part->stepC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            RotMatrixYXZ(&turn, &matrix);
            matrix.t[0] = part->step.vx;
            matrix.t[1] = part->step.vy;
            matrix.t[2] = part->step.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &part->step, &flag);
            part->valueC = rand() % 7;
        }
        if (task->frame == 24) {
            part = START(DrawJammerBurst);
            part->place.vx = task->step.vx;
            part->place.vy = task->step.vy;
            part->place.vz = task->step.vz;
            PlayBattleSoundAtActor(393, task->target, 0);
        }
        if (task->frame > 24 && task->frame < 36) {
            for (i = 0; i < 2; i++) {
                part = START(DrawJammerSpark);
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &part->place);
                part->place.vx += rand() % 1200 - 600;
                part->place.vy += rand() % 1200 - 600;
                part->place.vz += rand() % 1200 - 600;
                part->valueC = rand() % 3;
                part->valueD = rand() % 3 * 0x800 + 0x1000;
                burstAngle = rand() % 0x1000;
                offset.vx = rcos(burstAngle) * 60 >> 12;
                offset.vy = rsin(burstAngle) * 60 >> 12;
                offset.vz = 0;
                turn.vx = turn.vz = 0;
                turn.vy = rand() % 0x1000;
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&offset, &part->step, &flag);
            }
        }
        if (task->frame == 30) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jammer 801B0A68 StartJammerOnTarget
 * WHAT IT DOES: Starts the effect on one target, with its first sound.
 * HOW: It goes from the part the caster throws from to the target's middle.
 * Entry: the target, the caster. Exit: the running task.
 */
void StartJammerOnTarget(s32 target, s32 caster)
{
    MovingEffectTask *task;

    task = START(RunJammer);
    GetActorBonePosition(caster, battleModels[caster].launchPart, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    task->otherActor = caster;
    PlayBattleSoundAtActor(286, caster, 0);
}
