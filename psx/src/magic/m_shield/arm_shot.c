/* The shot from the arms: one or two shots fly at the target, which is hit in a flash. */
#include "../m_jibaku2/attack_calls.h"

#define NEW_TASK(run) (&effect_tasks[StartEffectTask(run)])

/* The parts of the attacker the shots come from, counted from its centre. */
#define FIRST_ARM 6
#define SECOND_ARM 7

extern s16 arm_shot_double;
extern s16 arm_shot_flash_level;
extern s16 arm_shot_flight_frames;

extern void StartHitMarkAt(SVECTOR *place, s32 mark, s32 nearer);

extern void ArmShotPacketBufferTask(void);
extern void MoveArmShot(void);
extern void StartArmShotOnTarget();

/*
 * @routine m_shield 801B00E0 RunArmShotFlash
 * WHAT IT DOES: Flashes the screen and shakes the camera as the shot hits.
 * HOW: The colour goes down in each frame, and the camera moves up and down by less each time. The task ends after 4 frames.
 * Entry: the running task. Exit: nothing.
 */
void RunArmShotFlash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(0, arm_shot_flash_level * 16, arm_shot_flash_level * 16);
    if (!battle_paused) {
        camera_target.vy += (4 - task->frame) * 20 * (1 - task->frame % 2 * 2);
        arm_shot_flash_level -= 2;
        task->frame++;
        if (task->frame == 4) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shield 801B0490 RunArmShot
 * WHAT IT DOES: Runs one attack: the shots leave the arms and hit the target.
 * HOW: Each shot flies from its arm to the target's place in as many frames as arm_shot_flight_frames says. The hit is shown as they arrive.
 * Entry: the running task: in step the target's place, the target and the attacker. Exit: nothing.
 */
void RunArmShot(void)
{
    MovingEffectTask *task;
    MovingEffectTask *shot;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            shot = NEW_TASK(MoveArmShot);
            GetActorBonePosition(task->otherActor, actor_part_numbers[task->otherActor].parts[FIRST_ARM], &shot->place);
            shot->step.vx = (task->step.vx - shot->place.vx) / arm_shot_flight_frames;
            shot->step.vy = (task->step.vy - shot->place.vy) / arm_shot_flight_frames;
            shot->step.vz = (task->step.vz - shot->place.vz) / arm_shot_flight_frames;
            shot->stepC = 0;
            StartHitMarkAt(&shot->place, 39, 0);
            if (arm_shot_double == 1) {
                shot = NEW_TASK(MoveArmShot);
                GetActorBonePosition(task->otherActor, actor_part_numbers[task->otherActor].parts[SECOND_ARM], &shot->place);
                shot->step.vx = (task->step.vx - shot->place.vx) / arm_shot_flight_frames;
                shot->step.vy = (task->step.vy - shot->place.vy) / arm_shot_flight_frames;
                shot->step.vz = (task->step.vz - shot->place.vz) / arm_shot_flight_frames;
                shot->stepC = 1;
                StartHitMarkAt(&shot->place, 39, 0);
            }
        }
        if (task->frame == arm_shot_flight_frames) {
            StartEffectTask(RunArmShotFlash);
            StartHitMarkScaled(task->target, 70, 0x1000);
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(20, task->target, 0);
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shield 801B0880 StartArmShotOnTargets
 * WHAT IT DOES: Starts the attack on every target.
 * HOW: Starts the task that changes the packet buffers, then one attack for each target, 4 frames apart, and the sound.
 * Entry: a bit for each target, the attacker. Exit: nothing.
 */
void StartArmShotOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(ArmShotPacketBufferTask);
    ForEachTarget(targets, attacker, 4, StartArmShotOnTarget);
    PlayBattleSoundAtActor(322, attacker, 0);
}
