/* Dolphin Blow: a dolphin of light jumps out of a pool behind Tifa's blow, with a column of water and spray. */
#include "tifa.h"

#define DOLPHIN_SHAPES 13
#define SPRAY 18                        /* pieces in one frame */
#define FLASHES 6

extern s32 dolphin_model[];
extern s32 dolphin_water_column_model[];
extern s32 dolphin_pool_model[];
extern u8 *dolphin_shapes[DOLPHIN_SHAPES];
extern SpriteFrameRequest dolphin_spray_request;
extern s32 dolphin_flash_frames[FLASHES];
extern s32 dolphin_flash_heights[FLASHES];

/*
 * @routine m_tifa 801B6D34 DrawDolphinBlowSprayTask
 * WHAT IT DOES: Draws a piece of spray that jumps up and falls.
 * HOW: It waits for the frame in otherActor. From frame 2 on it gets darker. Upwards its speed gets less by step.pad in each frame, which
 *      itself grows; downwards half of the speed is lost each time.
 * Entry: nothing; the running task has the place, the speed in step.vy, the size in valueC and the last frame in target. Exit: the packet
 *        pointer moves on.
 */
void DrawDolphinBlowSprayTask(void)
{
    MovingEffectTask *task;
    u8 shade;

    task = &effect_tasks[current_effect_task];
    if (task->frame < task->otherActor) {
        if (!battle_paused) {
            task->frame++;
        }
    } else {
        if (task->frame >= 2) {
            shade = 128 - (task->frame - 2) * 16;
        } else {
            shade = 128;
        }
        ((u8 *)&dolphin_spray_request.colour)[0] = ((u8 *)&dolphin_spray_request.colour)[1] = ((u8 *)&dolphin_spray_request.colour)[2] = shade;
        PlaceScaledBillboard(&task->place, task->valueC, -(task->valueC >> 3));
        tifa_next_packet = DrawEffectSpriteFrame(&dolphin_spray_request, battle_frame->depths, 12, tifa_next_packet);
        if (task->frame >= task->target) {
            task->state = -1;
        }
        if (!battle_paused) {
            task->place.vy += task->step.vy;
            task->step.vy += task->step.pad;
            if (task->step.vy > 0) {
                task->step.vy >>= 1;
            }
            task->step.pad += task->step.pad >> 5;
            task->frame++;
        }
    }
}

/*
 * @routine m_tifa 801B6EA4 DrawDolphinBlowPoolTask
 * WHAT IT DOES: Draws the pool the dolphin jumps out of.
 * HOW: A model, larger in each frame. The growth loses an eighth in each frame. It gets darker from the frame in stepD to the one in
 *      valueD, where it ends.
 * Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer moves
 *        on.
 */
void DrawDolphinBlowPoolTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->step.vx;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_REQUEST(dolphin_pool_model, DRAW_HALF_CLEAR, 128, 32);
    if (task->frame >= task->stepD) {
        REQUEST->fade = 128 - 128 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    }
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->step.vx += task->step.vy;
        task->step.vy -= task->step.vy >> 3;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B7090 DrawDolphinBlowColumnTask
 * WHAT IT DOES: Draws the column of water round the dolphin.
 * HOW: A model that gets wider and lower in each frame. The growth loses an eighth in each frame. It gets darker from the frame in stepD
 *      to the one in valueD, where it ends.
 * Entry: nothing; the running task has the place, the width in step.vx with its growth in step.vy, the height in step.vz with its growth in
 *        step.pad. Exit: the packet pointer moves on.
 */
void DrawDolphinBlowColumnTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vz = task->step.vx;
    scale.vy = task->step.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_REQUEST(dolphin_water_column_model, DRAW_HALF_CLEAR, 128, 32);
    if (task->frame >= task->stepD) {
        REQUEST->fade = 128 - 128 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    }
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->step.vx += task->step.vy;
        task->step.vy -= task->step.vy >> 3;
        task->step.vz += task->step.pad;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B7294 DrawDolphinTask
 * WHAT IT DOES: Draws the dolphin and moves it along its jump.
 * HOW: It has a shape of its own for each of the first 13 frames and keeps the last one. It looks the way Tifa does. It fades to black from
 *      the frame in otherActor to the one in target. Upwards the speed gets less by step.pad in each frame; downwards three quarters of it
 *      are lost each time. From frame 8 on the nose goes down, faster in each frame.
 * Entry: nothing; the running task has the place, the step, the size in valueC and the tilt in valueD. Exit: the packet pointer moves on.
 */
void DrawDolphinTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *task;
    ModelDrawWork *work;
    s32 fade;

    task = &effect_tasks[current_effect_task];
    turn.vx = task->valueD;
    turn.vy = FIGHTERS[tifa_actor].root.turn.vy + 0x800;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    work = (ModelDrawWork *)FAST_RAM;
    work->points = dolphin_shapes[task->frame > DOLPHIN_SHAPES - 1 ? DOLPHIN_SHAPES - 1 : task->frame];
    work->model = dolphin_model;
    work->order = battle_frame->depths;
    work->shift = 12;
    work->packet = tifa_next_packet;
    if (task->frame >= task->otherActor) {
        fade = 0x1000 / (task->target - task->otherActor) * (task->frame - task->otherActor);
    } else {
        fade = 0;
    }
    SetFarColor(0, 0, 0);
    tifa_next_packet = DrawDolphinModel(work, fade);
    if (task->frame >= task->target) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vy += task->step.pad;
        if (task->step.vy > 0) {
            task->step.vy >>= 2;
        }
        task->step.pad += task->step.pad / 14;
        if (task->frame >= 8) {
            task->valueD += task->stepD;
            task->stepD += 5;
        }
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B7574 DirectDolphinBlowTask
 * WHAT IT DOES: The timetable of Dolphin Blow.
 * HOW: All sizes go by the radius of Tifa's body, where 256 is the normal size. At frame 10 the dolphin, the column of water and the pool
 *      start behind her with a sound. Frames 10 to 13 throw up 18 pieces of spray each. The target is hit at 11. Six flashes follow at
 *      set frames, each higher over the target than the last. Dust rises at 10 and 16. The task ends at frame 23.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void DirectDolphinBlowTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    MovingEffectTask *moving;    /* the dolphin, a piece of spray */
    s32 width;
    s32 rise;
    s32 slower;
    s32 height;
    s32 amount;
    s32 radius;
    s32 i;                      /* also the way Tifa faces */

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        GetActorBonePosition(tifa_actor, PART_BODY, &tifa_place);
        if (task->frame == 10) {
            i = FIGHTERS[tifa_actor].root.turn.vy;
            radius = FIGHTERS[tifa_actor].bodyRadius + 50;
            if (radius > 1600) {
                radius = 1600;
            }
            if (radius < 256) {
                radius = 256;
            }
            task->step.vx = radius;
            moving = &effect_tasks[StartEffectTask(DrawDolphinTask)];
            amount = -(radius * 300 / 256);
            moving->place.vx = tifa_place.vx + (amount * rsin(i) >> 12);
            moving->place.vz = tifa_place.vz + (amount * rcos(i) >> 12);
            moving->place.vy -= radius * 400 / 256;
            moving->step.vx = (tifa_place.vx - moving->place.vx) / 20;
            moving->step.vy = -(radius * 480) / 256;
            moving->step.vz = (tifa_place.vz - moving->place.vz) / 20;
            moving->step.pad = radius * 60 / 256;
            moving->valueC = radius * 0x1000 / 256;
            moving->valueD = 0;
            moving->stepD = 5;
            moving->target = 20;
            moving->otherActor = 14;
            made = &effect_tasks[StartEffectTask(DrawDolphinBlowColumnTask)];
            amount = -(radius * 300 / 256);
            made->place.vx = tifa_place.vx + (amount * rsin(i) >> 12);
            made->place.vy = 0;
            made->place.vz = tifa_place.vz + (amount * rcos(i) >> 12);
            made->step.vz = (radius << 12) / 750;
            made->step.vx = made->step.vy = made->step.vz / 3;
            made->step.pad = -(made->step.vz / 24);
            made->valueD = 20;
            made->stepD = 14;
            made = &effect_tasks[StartEffectTask(DrawDolphinBlowPoolTask)];
            amount = -(radius * 300 / 256);
            made->place.vx = tifa_place.vx + (amount * rsin(i) >> 12);
            made->place.vy = 0;
            made->place.vz = tifa_place.vz + (amount * rcos(i) >> 12);
            made->step.vx = made->step.vy = (radius << 12) / 1350;
            made->valueD = 20;
            made->stepD = 14;
            PlayEffectSound(32, GetSoundPan(&tifa_place), 406);
        }
        if (task->frame >= 10 && task->frame <= 13) {
            i = FIGHTERS[tifa_actor].root.turn.vy;
            radius = FIGHTERS[tifa_actor].bodyRadius;
            if (radius > 1266) {
                radius = 1266;
            }
            if (radius < 256) {
                radius = 256;
            }
            amount = -(task->step.vx * 300 / 256);
            rays_middle.vx = tifa_place.vx + (amount * rsin(i) >> 12);
            rays_middle.vz = tifa_place.vz + (amount * rcos(i) >> 12);
            width = radius * 580 / 256;
            rise = radius * 470 / 256;
            slower = radius * 58 / 256;
            height = radius * 300 / 256;
            for (i = 0; i < SPRAY; i++) {
                moving = &effect_tasks[StartEffectTask(DrawDolphinBlowSprayTask)];
                moving->place.vx = rays_middle.vx + rand() % (width * 2) - width;
                moving->place.vy = -(rand() % height);
                moving->place.vz = rays_middle.vz + rand() % (width * 2) - width;
                moving->step.vy = -(rise + rand() % (rise >> 2));
                moving->step.pad = slower + rand() % (slower >> 2);
                amount = rand() % 0x500 + 0x700;
                moving->valueC = radius * 0x800 / 256 * amount >> 12;
                moving->target = 10;
                moving->otherActor = rand() % 4;
            }
        }
        if (task->frame >= dolphin_flash_frames[0] && task->frame <= dolphin_flash_frames[FLASHES - 1]) {
            GetActorBonePosition(task->valueC, FIGHTERS[task->valueC].centerPart, &rays_middle);
            for (i = 0; i < FLASHES; i++) {
                if (task->frame == dolphin_flash_frames[i]) {
                    made = &effect_tasks[StartEffectTask(HitFlashTask)];
                    made->place.vx = rays_middle.vx + rand() % 500 - 250;
                    made->place.vy = dolphin_flash_heights[i];
                    made->place.vz = rays_middle.vz + rand() % 500 - 250;
                    radius = rand() % 0x400 + 0xD00;
                    made->step.vx = radius * 0x999 >> 12;
                }
            }
        }
        if (task->frame == 10 || task->frame == 16) {
            StartFootDust(tifa_actor);
            StartTifaFootDust(1);
        }
        if (task->frame == 11) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 23) {
            task->state = -1;
        }
        task->frame++;
    }
}
