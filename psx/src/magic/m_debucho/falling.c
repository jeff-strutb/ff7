/* The effects of Fat Chocobo's fall: its shadow, the ring and the smoke where it lands, and the shake of the camera. */
#include "fat_chocobo.h"

/*
 * @routine m_debucho 801B1240 RunFatChocoboShadow
 * WHAT IT DOES: Draws the shadow of the falling chocobo on the ground.
 * HOW: It grows from its size to seven times as large in 45 frames and comes out of the dark, stays at six times for 30, and fades out in 15.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void RunFatChocoboShadow(void)
{
    MovingEffectTask *task;
    s32 n;
    s32 part;

    task = &effect_tasks[current_effect_task];
    n = task->frame;
    if (n < 45) {
        part = (n << 12) / 45;
        fat_chocobo_shadow_matrix.m[0][0] = fat_chocobo_shadow_matrix.m[2][2] = (part * 0x6000 >> 12) + 0x1000;
        fat_chocobo_shadow_request.fade = 0x1000 - part;
    } else {
        n -= 45;
        if (n < 30) {
            fat_chocobo_shadow_matrix.m[0][0] = fat_chocobo_shadow_matrix.m[2][2] = 0x6000;
            fat_chocobo_shadow_request.fade = 0;
        } else {
            n -= 30;
            if (n < 15) {
                part = (n << 12) / 15;
                fat_chocobo_shadow_matrix.m[0][0] = fat_chocobo_shadow_matrix.m[2][2] = 0x6000;
                fat_chocobo_shadow_request.fade = part;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    CompMatrix(&fat_chocobo_view, &fat_chocobo_shadow_matrix, fat_chocobo_shadow_view);
    SetRotMatrix(fat_chocobo_shadow_view);
    SetTransMatrix(fat_chocobo_shadow_view);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&fat_chocobo_shadow_request, (u32 *)&battle_frame->layers[8], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_debucho 801B1414 RunFatChocoboRing
 * WHAT IT DOES: Draws the ring that runs out over the ground where the chocobo lands.
 * HOW: It grows evenly from its size to six times as large in 15 frames and fades out in the last five.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void RunFatChocoboRing(void)
{
    MovingEffectTask *task;
    s32 n;
    s32 part;
    s32 i;

    task = &effect_tasks[current_effect_task];
    n = task->frame;
    if (n < 10) {
        fat_chocobo_ring_request.fade = 0;
    } else {
        n -= 10;
        if (n >= 5) {
            task->state = -1;
            return;
        }
        fat_chocobo_ring_request.fade = (n << 12) / 5;
    }
    part = (task->frame << 12) / 15;
    for (i = 0; i < 0; i++) {   /* a curve for the growth that is switched off: it goes round no times */
        part = rsin(part / 4);
    }
    fat_chocobo_ring_matrix.m[0][0] = fat_chocobo_ring_matrix.m[1][1] = fat_chocobo_ring_matrix.m[2][2] = (part * 0x5000 >> 12) + 0x1000;
    CompMatrix(&fat_chocobo_view, &fat_chocobo_ring_matrix, fat_chocobo_ring_view);
    SetRotMatrix(fat_chocobo_ring_view);
    SetTransMatrix(fat_chocobo_ring_view);
    battle_packet_pointer = DrawEffectModel(&fat_chocobo_ring_request, &battle_frame->depths[0xFFF], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_debucho 801B1584 RunFatChocoboSmoke
 * WHAT IT DOES: Draws and moves one puff of the smoke round the chocobo.
 * HOW: Shows one picture in each of sixteen frames. To the sides it loses a sixteenth of its speed in every frame, upwards it gains one.
 * Entry: nothing; the running task holds place, step and size. Exit: the packet pointer moves on.
 */
void RunFatChocoboSmoke(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    SetFatChocoboSpriteMatrix(&task->place, task->valueC, 0);
    fat_chocobo_smoke_request.animation = fat_chocobo_smoke_pictures[task->frame];
    battle_packet_pointer = DrawEffectSpriteFrame(&fat_chocobo_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= SMOKE_PICTURES) {
            task->state = -1;
        } else {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->step.vx = task->step.vx * 15 >> 4;
            task->step.vy = task->step.vy * 17 >> 4;
            task->step.vz = task->step.vz * 15 >> 4;
        }
    }
}

/*
 * @routine m_debucho 801B16BC StartFatChocoboSmoke
 * WHAT IT DOES: Starts the smoke round the chocobo as it lands.
 * HOW: Fifteen puffs in each of six frames, on a circle of 3500 round the middle. They fly outwards and up at random speeds and have random
 *      sizes.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void StartFatChocoboSmoke(void)
{
    MovingEffectTask *task;
    MovingEffectTask *puff;
    s32 angle;
    s32 speed;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 15; i++) {
            puff = &effect_tasks[StartEffectTask(RunFatChocoboSmoke)];
            angle = rand() & 0xFFF;
            speed = RANDOM_BETWEEN(100, 300);
            puff->place.vx = rsin(angle) * 3500 >> 12;
            puff->place.vy = 0;
            puff->place.vz = rcos(angle) * 3500 >> 12;
            puff->step.vx = speed * rsin(angle) >> 12;
            puff->step.vy = -RANDOM_BETWEEN(50, 150);
            puff->step.vz = speed * rcos(angle) >> 12;
            puff->valueC = RANDOM_BETWEEN(0x4000, 0x8000);
        }
        task->frame++;
        if (task->frame >= 6) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_debucho 801B18B0 ShakeFatChocoboCamera
 * WHAT IT DOES: Shakes the camera after the chocobo has landed.
 * HOW: In every second frame the camera and the point it looks at go up by an amount that shrinks from 500 to nothing over 30 frames. The camera
 *      script sets both again in between.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void ShakeFatChocoboCamera(void)
{
    MovingEffectTask *task;
    s32 shake;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!(task->frame & 1)) {
            shake = task->frame * -500 / 30 + 500;
            camera_target.vy -= shake;
            camera_eye.vy -= shake;
        }
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_debucho 801B1980 DropFatChocobo
 * WHAT IT DOES: Lets the chocobo fall.
 * HOW: By 666 in each of 15 frames, which is the height it was put at.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void DropFatChocobo(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        battleModels[SUMMON_ACTOR].place.vy += 666;
        task->frame++;
        if (task->frame >= FALL_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_debucho 801B19EC DrawFatChocoboSky
 * WHAT IT DOES: Draws a tile of one colour behind the battle while the chocobo falls.
 * HOW: Two packets lie ready, one for each drawing buffer, and take turns. It lasts twelve frames.
 * Entry: nothing; the running task holds the frame. Exit: the packet is added.
 */
void DrawFatChocoboSky(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    AddPrim(&battle_frame->depths[0xFFF], &fat_chocobo_sky_tiles[fat_chocobo_sky_side]);
    fat_chocobo_sky_side ^= 1;
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 12) {
            task->state = -1;
        }
    }
}
