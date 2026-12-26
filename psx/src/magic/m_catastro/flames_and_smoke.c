/* The smaller parts of Catastrophe: the flash before the gun, explosions and flames on the ground, and the smoke. */
#include "catastrophe.h"

/*
 * @routine m_catastro 801B1D7C DrawCatastropheMuzzleFlash
 * WHAT IT DOES: Draws the flash before the gun as the beam begins.
 * HOW: It grows for three frames, then fades for five. It is drawn behind all else.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawCatastropheMuzzleFlash(void)
{
    MovingEffectTask *task;
    s32 size;
    s32 n;

    task = &effect_tasks[current_effect_task];
    n = task->frame;
    if (n < 3) {
        size = (n << 13) / 3;
        muzzle_flash_request.fade = 0;
    } else {
        n -= 3;
        if (n < 5) {
            size = 0x2000;
            muzzle_flash_request.fade = (n << 12) / 5;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&task->place, size, 0);
    battle_packet_pointer = DrawEffectModel(&muzzle_flash_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_catastro 801B2BA4 DrawCatastropheExplosion
 * WHAT IT DOES: Draws one explosion at the end of the beam.
 * HOW: Shows one picture of its sprite in each frame, and ends with the last one.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawCatastropheExplosion(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x5000, 0);
    catastrophe_explosion_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&catastrophe_explosion_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= catastrophe_explosion_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_catastro 801B2C64 DrawCatastropheFlame
 * WHAT IT DOES: Draws one flame that rises from the ground.
 * HOW: Shows one picture of its sprite in each frame, and ends with the last one. A flame behind the camera is not drawn. For the others
 *      the way of mixing colours is set at the flame's depth.
 * Entry: nothing; the running task holds place, step and size. Exit: the packet pointer moves on.
 */
void DrawCatastropheFlame(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;

    task = &effect_tasks[current_effect_task];
    matrix = PlaceScaledBillboard(&task->place, task->valueC, 0);
    catastrophe_flame_request.frame = task->frame;
    if (matrix->t[2] > 0) {
        ChangeTexturePage(&battle_frame->depths[matrix->t[2] >> 4], 32);
        battle_packet_pointer = DrawEffectSpriteFrame(&catastrophe_flame_request, battle_frame->depths, 12, battle_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= catastrophe_flame_animation.frames) {
            task->state = -1;
        } else {
            task->place.vy -= task->step.vy;
        }
    }
}

/*
 * @routine m_catastro 801B3CF0 DrawCatastropheSmoke
 * WHAT IT DOES: Draws and moves one puff of the smoke that trails the gun.
 * HOW: Shows one picture of its sprite in each frame. Its step gets smaller in every frame, and a little of it always goes up. It ends
 *      after as many frames as the flame's sprite has, not its own.
 * Entry: nothing; the running task holds place, step and size. Exit: the program's own packet pointer moves on.
 */
void DrawCatastropheSmoke(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->valueC, 0);
    catastrophe_smoke_request.frame = task->frame;
    catastrophe_packet = DrawEffectSpriteFrame(&catastrophe_smoke_request, battle_frame->depths, 12, catastrophe_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= catastrophe_flame_animation.frames) {
            task->state = -1;
        } else {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->step.vx = task->step.vx * 5 >> 3;
            task->step.vy = (task->step.vy * 5 >> 3) - 10;
            task->step.vz = task->step.vz * 5 >> 3;
        }
    }
}

/*
 * @routine m_catastro 801B3E24 StartCatastropheSmoke
 * WHAT IT DOES: Starts the smoke that trails the gun while Barret jumps.
 * HOW: Four puffs in each of 35 frames. From the second frame on they are spread between the gun and the last puff of the frame before.
 *      Each gets a random speed along the ground, a random direction and a random size.
 * Entry: nothing; the running task holds the frame. Exit: the last puff's place is kept.
 */
void StartCatastropheSmoke(void)
{
    MovingEffectTask *task;
    MovingEffectTask *puff;
    s32 part;
    s32 speed;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 4; i++) {
            puff = &effect_tasks[StartEffectTask(DrawCatastropheSmoke)];
            smoke_work_place->vx = catastrophe_muzzle.vx;
            smoke_work_place->vy = catastrophe_muzzle.vy;
            smoke_work_place->vz = catastrophe_muzzle.vz;
            if (task->frame) {
                part = (i << 12) / 4;
                smoke_work_place->vx = smoke_last_place.vx * part + smoke_work_place->vx * (0x1000 - part) >> 12;
                smoke_work_place->vy = smoke_last_place.vy * part + smoke_work_place->vy * (0x1000 - part) >> 12;
                smoke_work_place->vz = smoke_last_place.vz * part + smoke_work_place->vz * (0x1000 - part) >> 12;
            }
            puff->place.vx = smoke_work_place->vx;
            puff->place.vy = smoke_work_place->vy;
            puff->place.vz = smoke_work_place->vz;
            speed = RANDOM_BETWEEN(50, 150);
            angle = rand() & 0xFFF;
            puff->step.vx = speed * rsin(angle) >> 12;
            puff->step.vy = 0;
            puff->step.vz = speed * rcos(angle) >> 12;
            puff->valueC = RANDOM_BETWEEN(0x800, 0x1000);
        }
        smoke_last_place.vx = puff->place.vx;
        smoke_last_place.vy = puff->place.vy;
        smoke_last_place.vz = puff->place.vz;
        task->frame++;
        if (task->frame >= 35) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_catastro 801B40C8 StartCatastropheDust
 * WHAT IT DOES: Starts the dust as Barret leaves the ground and as he comes back.
 * HOW: Two puffs in each of four frames, at random places round him and of random size.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void StartCatastropheDust(void)
{
    MovingEffectTask *task;
    s32 size;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 2; i++) {
            dust_work_place->vx = battleModels[catastrophe_actor].place.vx + (rand() % 1000 - 500);
            dust_work_place->vy = battleModels[catastrophe_actor].place.vy + 100;
            dust_work_place->vz = battleModels[catastrophe_actor].place.vz + (rand() % 1000 - 500);
            size = RANDOM_BETWEEN(0x1000, 0x1800);
            StartDustPuff(dust_work_place, size, size);
        }
        task->frame++;
        if (task->frame >= 4) {
            task->state = -1;
        }
    }
}
