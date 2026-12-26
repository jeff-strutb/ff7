/* Reflect: three shields appear in front of the target, one after the other, grow and fade. */
#include "../m_raise/spell_calls.h"

extern ModelDrawRequest reflect_shield_request;
extern s32 reflect_size;
extern s32 reflect_fade_floor;
extern void *reflect_packets;

extern void ReflectPacketBufferTask(void);

/*
 * @routine m_refrec 801B0020 DrawReflectShield
 * WHAT IT DOES: Draws one shield and makes it larger.
 * HOW: It goes to black in the second half of its 16 frames, by no less than the effect's least fade.
 * Entry: nothing; the running task holds the place, the turn (step), the size in valueC and its growth in stepC. Exit: the packet pointer moves on.
 */
void DrawReflectShield(void)
{
    VECTOR scale;
    MATRIX matrix;
    MovingEffectTask *shield;
    s32 fade;

    shield = &effect_tasks[current_effect_task];
    scale.vx = scale.vy = scale.vz = shield->valueC * reflect_size >> 12;
    if (shield->frame < 8) {
        fade = 0;
    } else {
        fade = (shield->frame - 8) * 0x1000 / 8;
    }
    fade += (0x1000 - fade) * reflect_fade_floor >> 12;
    RotMatrixYXZ(&shield->step, &matrix);
    matrix.t[0] = shield->place.vx;
    matrix.t[1] = shield->place.vy;
    matrix.t[2] = shield->place.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    reflect_shield_request.fade = fade;
    DRAW_MODEL(&reflect_shield_request, reflect_packets);
    if (!battle_paused) {
        shield->frame++;
        if (shield->frame >= 16) {
            shield->state = -1;
        } else {
            shield->valueC += shield->stepC;
        }
    }
}

/*
 * @routine m_refrec 801B01C0 RunReflect
 * WHAT IT DOES: Runs Reflect at one target.
 * HOW: A shield starts in frames 0, 8 and 16; each grows faster than the one before. The target is treated as hit in frame 24, and the task ends.
 * Entry: nothing; the running task holds the place, the turn (step) and the target in valueD. Exit: nothing.
 */
void RunReflect(void)
{
    MovingEffectTask *task;
    MovingEffectTask *shield;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            shield = &effect_tasks[StartEffectTask(DrawReflectShield)];
            shield->place = task->place;
            shield->step = task->step;
            shield->valueC = 512;
            shield->stepC = 352;
        }
        if (task->frame == 8) {
            shield = &effect_tasks[StartEffectTask(DrawReflectShield)];
            shield->place = task->place;
            shield->step = task->step;
            shield->valueC = 512;
            shield->stepC = 384;
        }
        if (task->frame == 16) {
            shield = &effect_tasks[StartEffectTask(DrawReflectShield)];
            shield->place = task->place;
            shield->step = task->step;
            shield->valueC = 512;
            shield->stepC = 416;
        }
        if (task->frame == 24) {
            ShowTargetHit(task->valueD);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_refrec 801B03A8 StartReflectOnTarget
 * WHAT IT DOES: Starts Reflect at one target.
 * HOW: Starts the task that runs it, at the edge of the target's body on the side it faces, with the target's own turn.
 * Entry: target. Exit: nothing.
 */
void StartReflectOnTarget(s32 target)
{
    MovingEffectTask *task;
    ActorLook *actor;

    task = &effect_tasks[StartEffectTask(RunReflect)];
    actor = &battleModels[target];
    GetActorBonePosition(target, actor->centerPart, &task->place);
    task->place.vx -= rsin(actor->turn.vy) * actor->bodyRadius >> 12;
    task->place.vz -= rcos(actor->turn.vy) * actor->bodyRadius >> 12;
    task->step = actor->turn;
    task->valueD = target;
}

/*
 * @routine m_refrec 801B050C StartReflectTasks
 * WHAT IT DOES: Starts Reflect at all targets.
 * HOW: Sets size and fade, starts the task that changes the packet buffer, starts the shields at every target without a pause and plays the sound.
 * Entry: targets, caster. Exit: the shields' size and least fade.
 */
void StartReflectTasks(s32 targets, s32 caster)
{
    reflect_size = 0x2000;
    reflect_fade_floor = 0;
    StartEffectTask(ReflectPacketBufferTask);
    ForEachTarget(targets, caster, 0, StartReflectOnTarget);
    PlayEffectSound(32, 64, 72);
}
