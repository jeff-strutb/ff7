/* The lights of the scene: flashes of the whole screen, rays and glints out of the body, and the white at the end. */
#include "dead_sephiroth.h"

#define SHINING_FRAMES 140

/*
 * @routine m_deadsef 801B2DFC FlashDeadSephirothTask
 * WHAT IT DOES: Lets the screen flash at the frames a table names.
 * HOW: The screen goes white in two frames and comes back in six. The task's state counts the flashes; the table ends with -1.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void FlashDeadSephirothTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            task->state = 0;
        }
        if (task->frame == dead_sephiroth_flash_frames[task->state]) {
            FadeScreenToWhite(2);
        }
        if (task->frame == dead_sephiroth_flash_frames[task->state] + 2) {
            FadeScreenFromWhite(6);
            task->state++;
            if (dead_sephiroth_flash_frames[task->state] == -1) {
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_deadsef 801B2EFC DrawDeadSephirothRay
 * WHAT IT DOES: Draws one ray of light at the matrix that is set.
 * HOW: The fade takes it towards black.
 * Entry: the fade, 0x1000 for black. Exit: the packet pointer moves on.
 */
void DrawDeadSephirothRay(s32 fade)
{
    SetFarColor(0, 0, 0);
    dead_sephiroth_ray_request.fade = fade;
    battle_packet_pointer = DrawEffectModel(&dead_sephiroth_ray_request, &battle_frame->depths[2], 0, battle_packet_pointer);
}

/*
 * @routine m_deadsef 801B2F64 DrawDeadSephirothRayTask
 * WHAT IT DOES: Runs one ray of light.
 * HOW: It comes out of the dark in 20 frames, stays for five and goes back in 20. It stands at the body's middle, faces the camera, and is
 *      turned by its angle; the task holds its width and how far from the middle it begins.
 * Entry: nothing; the running task is the ray. Exit: the packet pointer moves on.
 */
void DrawDeadSephirothRayTask(void)
{
    MovingEffectTask *task;
    s32 n;
    s32 fade;

    task = &effect_tasks[current_effect_task];
    n = task->frame;
    if (n < 20) {
        fade = 0x1000 - (n << 12) / 20;
    } else {
        n -= 20;
        if (n < 5) {
            fade = 0;
        } else {
            n -= 5;
            if (n < 20) {
                fade = (n << 12) / 20;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    PlaceBillboard(&dead_sephiroth_light_place, 0, &dead_sephiroth_ray_view);
    RotMatrixYXZ(&task->step, &dead_sephiroth_ray_work->matrix);
    dead_sephiroth_ray_work->matrix.t[0] = dead_sephiroth_ray_work->matrix.t[1] = dead_sephiroth_ray_work->matrix.t[2] = 0;
    CompMatrix(&dead_sephiroth_ray_view, &dead_sephiroth_ray_work->matrix, &dead_sephiroth_ray_work->matrix);
    dead_sephiroth_ray_shape.m[0][0] = task->valueC;
    dead_sephiroth_ray_shape.t[1] = task->stepC;
    CompMatrix(&dead_sephiroth_ray_work->matrix, &dead_sephiroth_ray_shape, &dead_sephiroth_ray_work->matrix);
    SetRotMatrix(&dead_sephiroth_ray_work->matrix);
    SetTransMatrix(&dead_sephiroth_ray_work->matrix);
    DrawDeadSephirothRay(fade);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_deadsef 801B3108 StartDeadSephirothRaysTask
 * WHAT IT DOES: Sends rays of light out of the body for 140 frames.
 * HOW: Five rays in eight frames. Each is turned on from the last one by at least a quarter turn, with a random width and a random distance.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void StartDeadSephirothRaysTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ray;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        dead_sephiroth_ray_count += 160;
        while (dead_sephiroth_ray_count >= 256) {
            ray = &effect_tasks[StartEffectTask(DrawDeadSephirothRayTask)];
            ray->step.vx = 0;
            ray->step.vy = 0;
            ray->step.vz = dead_sephiroth_ray_angle += (rand() & 0x7FF) + 0x400;
            ray->valueC = RANDOM_BETWEEN(0x400, 0x800);
            ray->stepC = -RANDOM_BETWEEN(100, 300);
            dead_sephiroth_ray_count -= 256;
        }
        task->frame++;
        if (task->frame >= SHINING_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_deadsef 801B3274 DrawDeadSephirothGlintTask
 * WHAT IT DOES: Draws one glint on the body.
 * HOW: It grows to its size in two frames and shrinks again in two, both along a curve.
 * Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
 */
void DrawDeadSephirothGlintTask(void)
{
    MovingEffectTask *task;
    s32 n;
    s32 part;
    s32 size;

    task = &effect_tasks[current_effect_task];
    n = task->frame;
    if (n < 2) {
        part = EaseDeadSephirothProgress((n << 12) / 2, 511);
        size = task->valueC * part >> 12;
    } else {
        n -= 2;
        if (n < 2) {
            part = EaseDeadSephirothProgress((n << 12) / 2, -511);
            size = task->valueC + ((0 - task->valueC) * part >> 12);
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&task->place, size, 0);
    battle_packet_pointer = DrawEffectModel(&dead_sephiroth_glint_request, &battle_frame->depths[1], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_deadsef 801B338C StartDeadSephirothGlintsTask
 * WHAT IT DOES: Lets glints show on the body for 140 frames.
 * HOW: One in every second frame, within 800 of the body's middle in each direction, with a random size.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void StartDeadSephirothGlintsTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *glint;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        dead_sephiroth_glint_count += 128;
        while (dead_sephiroth_glint_count >= 256) {
            glint = &effect_tasks[StartEffectTask(DrawDeadSephirothGlintTask)];
            glint->place.vx = RANDOM_BETWEEN(-800, 800) + dead_sephiroth_middle.vx;
            glint->place.vy = RANDOM_BETWEEN(-800, 800) + dead_sephiroth_middle.vy;
            glint->place.vz = RANDOM_BETWEEN(-800, 800) + dead_sephiroth_middle.vz;
            glint->valueC = RANDOM_BETWEEN(0, 0x800);
            dead_sephiroth_glint_count -= 256;
        }
        task->frame++;
        if (task->frame >= SHINING_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_deadsef 801B3568 WhitenDeadSephirothScreenTask
 * WHAT IT DOES: Takes the whole screen to white.
 * HOW: Adds a grey that grows to full white in 60 frames, and goes on with that. It never ends its task.
 * Entry: nothing; the running draw task holds the frame. Exit: the packet pointer moves on.
 */
void WhitenDeadSephirothScreenTask(void)
{
    MovingEffectTask *task;
    s32 n;
    s32 part;
    s32 level;

    task = &drawTasks[currentDrawTask];
    n = task->frame;
    if (n < 60) {
        part = (n << 12) / 60;
        level = part * 255 >> 12;
    } else {
        level = 255;
    }
    battle_packet_pointer = AddScreenColour(level, level, level);
    if (!battle_paused) {
        task->frame++;
    }
}
