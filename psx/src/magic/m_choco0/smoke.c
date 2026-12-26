/* The smoke of the summon Choco/Mog, and the picture that shakes over the screen as it crashes. */
#include "chocobo.h"

/*
 * @routine m_choco0 801B11BC RunChocoboMogRunSmoke
 * WHAT IT DOES: Draws and moves one puff of the smoke behind the running chocobo.
 * HOW: Shows one picture in each of sixteen frames. The puff's step to the side loses an eighth in every frame.
 * Entry: nothing; the running task holds place, step and size. Exit: the packet pointer moves on.
 */
void RunChocoboMogRunSmoke(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    SetChocoboMogSpriteMatrix(&task->place, task->valueC, 0);
    chocobo_run_smoke_request.animation = chocobo_smoke_pictures[task->frame];
    battle_packet_pointer = DrawEffectSpriteFrame(&chocobo_run_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= SMOKE_PICTURES) {
            task->state = -1;
        } else {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->step.vx = task->step.vx * 7 >> 3;
            task->step.vz = task->step.vz * 7 >> 3;
        }
    }
}

/*
 * @routine m_choco0 801B12DC StartChocoboMogRunSmoke
 * WHAT IT DOES: Starts the smoke behind the running chocobo.
 * HOW: Three puffs in each of sixty frames, at the chocobo's place, with a random speed, a random direction that has no part to the
 *      targets, and a random size.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void StartChocoboMogRunSmoke(void)
{
    MovingEffectTask *task;
    MovingEffectTask *puff;
    s32 speed;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            puff = &effect_tasks[StartEffectTask(RunChocoboMogRunSmoke)];
            puff->place.vx = chocobo_mog_place.vx;
            puff->place.vy = chocobo_mog_place.vy;
            puff->place.vz = chocobo_mog_place.vz;
            speed = RANDOM_BETWEEN(100, 200);
            angle = rand() & 0x7FF;
            puff->step.vx = rcos(angle) * speed >> 12;
            puff->step.vy = -RANDOM_BETWEEN(20, 50);
            puff->step.vz = -rsin(angle) * speed >> 12;
            puff->valueC = RANDOM_BETWEEN(0x1000, 0x1800);
        }
        task->frame++;
        if (task->frame >= RUN_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_choco0 801B14A8 RunChocoboMogCrashPicture
 * WHAT IT DOES: Shows the picture that beats on the screen while the chocobo crashes.
 * HOW: Over seven frames the picture grows from its size to twice as large and shrinks back. It is drawn behind all
 *      else, for twenty frames.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void RunChocoboMogCrashPicture(void)
{
    MovingEffectTask *task;
    s32 n;

    task = &effect_tasks[current_effect_task];
    n = task->frame % 7;
    if (n < 3) {
        chocobo_crash_picture_matrix.m[0][0] = chocobo_crash_picture_matrix.m[1][1] = (n << 12) / 3 + 0x1000;
    } else {
        n -= 3;
        chocobo_crash_picture_matrix.m[0][0] = chocobo_crash_picture_matrix.m[1][1] = -(n << 12) / 4 + 0x2000;
    }
    chocobo_crash_picture_matrix.t[2] = ReadGeomScreen() * 8;
    SetRotMatrix(&chocobo_crash_picture_matrix);
    SetTransMatrix(&chocobo_crash_picture_matrix);
    battle_packet_pointer = DrawEffectSprite(&chocobo_crash_picture_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_choco0 801B18BC RunChocoboMogCrashSmoke
 * WHAT IT DOES: Draws and moves one puff of the smoke of the crash.
 * HOW: Shows one picture in each of sixteen frames. The puff only rises.
 * Entry: nothing; the running task holds place, step and size. Exit: the packet pointer moves on.
 */
void RunChocoboMogCrashSmoke(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    SetChocoboMogSpriteMatrix(&task->place, task->valueC, 0);
    chocobo_crash_smoke_request.animation = chocobo_smoke_pictures[task->frame];
    battle_packet_pointer = DrawEffectSpriteFrame(&chocobo_crash_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= SMOKE_PICTURES) {
            task->state = -1;
        } else {
            task->place.vy += task->step.vy;
        }
    }
}

/*
 * @routine m_choco0 801B1998 StartChocoboMogCrashSmoke
 * WHAT IT DOES: Starts the smoke of the crash.
 * HOW: Three puffs in each of fifty frames, at random places on the ground before the middle of the targets' side, with a random speed
 *      up and a random size.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void StartChocoboMogCrashSmoke(void)
{
    MovingEffectTask *task;
    MovingEffectTask *puff;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            puff = &effect_tasks[StartEffectTask(RunChocoboMogCrashSmoke)];
            puff->place.vx = RANDOM_BETWEEN(-2000, 2000);
            puff->place.vy = 0;
            puff->place.vz = RANDOM_BETWEEN(-3000, 0);
            puff->step.vx = 0;
            puff->step.vy = -RANDOM_BETWEEN(20, 50);
            puff->step.vz = 0;
            puff->valueC = RANDOM_BETWEEN(0x1000, 0x3000);
        }
        task->frame++;
        if (task->frame >= 50) {
            task->state = -1;
        }
    }
}
