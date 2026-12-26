/* The spell MBarrier: three shields, one after the other, grow in front of every target and fade. */
#include "../m_raise/spell_calls.h"

extern ModelDrawRequest mbarrier_shield_request;
extern s32 mbarrier_shield_scale;
extern s32 mbarrier_shield_least_fade;
extern void *mbarrier_packet_pointer;

extern void MBarrierPacketBufferTask(void);

/*
 * @routine m_mabaria 801B0020 DrawMBarrierShield
 * WHAT IT DOES: Draws one shield.
 * HOW: It grows from a quarter to four times its size over 16 frames, times the size in a global. From frame 8 on it fades to black. The fade in a
 *      global takes part of its light from the start. It is turned as the target is. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place and in step the turn. Exit: the packet pointer moves on.
 */
void DrawMBarrierShield(void)
{
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *shield;
    s32 fade;

    shield = &effect_tasks[current_effect_task];
    scale.vx = scale.vy = scale.vz = (shield->frame * 0x3BFF / 16 + 0x400) * mbarrier_shield_scale >> 12;
    if (shield->frame < 8) {
        fade = 0;
    } else {
        fade = (shield->frame - 8) * 0x200;
    }
    fade += (0x1000 - fade) * mbarrier_shield_least_fade >> 12;
    RotMatrixYXZ(&shield->step, &matrix);
    matrix.t[0] = shield->place.vx;
    matrix.t[1] = shield->place.vy;
    matrix.t[2] = shield->place.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    mbarrier_shield_request.fade = fade;
    DRAW_MODEL(&mbarrier_shield_request, mbarrier_packet_pointer);
    if (!battle_paused) {
        shield->frame++;
        if (shield->frame >= 16) {
            shield->state = -1;
        }
    }
}

/*
 * @routine m_mabaria 801B01C0 RunMBarrier
 * WHAT IT DOES: Starts the shields of one target and hands the spell to the target.
 * HOW: A shield starts in each of the frames 0, 4 and 8. Frame 16 shows what the spell does and ends the task. Nothing happens while the battle is
 *      paused.
 * Entry: nothing; the running task holds the place, in step the turn and in valueC the target. Exit: nothing.
 */
void RunMBarrier(void)
{
    MovingEffectTask *task;
    MovingEffectTask *shield;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            shield = &effect_tasks[StartEffectTask(DrawMBarrierShield)];
            shield->place = task->place;
            shield->step = task->step;
        }
        if (task->frame == 4) {
            shield = &effect_tasks[StartEffectTask(DrawMBarrierShield)];
            shield->place = task->place;
            shield->step = task->step;
        }
        if (task->frame == 8) {
            shield = &effect_tasks[StartEffectTask(DrawMBarrierShield)];
            shield->place = task->place;
            shield->step = task->step;
        }
        if (task->frame == 16) {
            ShowTargetHit(task->valueC);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_mabaria 801B0378 StartMBarrierOnTarget
 * WHAT IT DOES: Starts MBarrier on one target.
 * HOW: The shields stand in front of the target, as far away as its body is wide, and are turned as it is.
 * Entry: the target. Exit: nothing.
 */
void StartMBarrierOnTarget(s32 target)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunMBarrier)];
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->place.vx -= rsin(battleModels[target].turn.vy) * battleModels[target].bodyRadius >> 12;
    task->place.vz -= rcos(battleModels[target].turn.vy) * battleModels[target].bodyRadius >> 12;
    task->step = battleModels[target].turn;
    task->valueC = target;
}

/*
 * @routine m_mabaria 801B053C StartMBarrierOnTargets
 * WHAT IT DOES: Begins MBarrier.
 * HOW: Sets the shields' size to twice the model's and takes none of their light, starts the task that changes the packet buffer, starts the spell on
 *      all targets at once and plays the sound.
 * Entry: the targets as bits, the attacker. Exit: size and fade in globals.
 */
void StartMBarrierOnTargets(s32 targets, s32 attacker)
{
    mbarrier_shield_scale = 0x2000;
    mbarrier_shield_least_fade = 0;
    StartEffectTask(MBarrierPacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartMBarrierOnTarget);
    PlayEffectSound(32, 64, 67);
}
