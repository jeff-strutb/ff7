/* The Blaster attack: how the power gathers at the muzzle, the explosions and the flash at the end. */
#include "blaster.h"

#define CHARGE_FRAMES 30
#define CHARGE_SHRINKS 23               /* the frame it begins to shrink in */

extern s32 blaster_charge_model[];
extern s32 blaster_charge_turning_model[];
extern s32 blaster_flash_model[];
extern SpriteFrameRequest blaster_explosion_request;
extern LongAnimation *blaster_explosion_animations[2];
extern SVECTOR blaster_ring_turn;
extern ModelDrawRequest blaster_ring_request;
extern s16 blaster_charge_brightness;
extern ModelDrawRequest blaster_charge_request;
extern TintedSpriteRequest blaster_charge_glow_request;
extern ModelDrawRequest blaster_flash_request;
extern VECTOR blaster_ring_size;
extern VECTOR blaster_charge_size;

/*
 * @routine m_blaster 801B0080 DrawBlasterExplosion
 * WHAT IT DOES: Draws an explosion at the target.
 * HOW: One of two sprites. The first is smaller, flies outwards and rises by 100 a frame; the second stays. Ends after the last picture.
 * Entry: nothing; the running task holds place, step and in stepC which of the two it is. Exit: the packet pointer moves on.
 */
void DrawBlasterExplosion(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->stepC == 0 ? 0x4000 : 0x5000, 0);
    blaster_explosion_request.frame = task->frame;
    blaster_explosion_request.animation = (SpriteAnimation *)blaster_explosion_animations[task->stepC];
    blaster_next_packet = DrawEffectSpriteFrame(&blaster_explosion_request, battle_frame->depths, 12, blaster_next_packet);
    if (!battle_paused) {
        if (task->stepC == 0) {
            task->place.vx += task->step.vx;
            task->place.vz += task->step.vz;
            task->place.vy -= 100;
        }
        task->frame++;
        if (task->frame >= blaster_explosion_animations[task->stepC]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_blaster 801B01C0 DrawBlasterRing
 * WHAT IT DOES: Draws a ring that closes in on the muzzle.
 * HOW: Shrinks by 800 a frame and fades a little. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBlasterRing(void)
{
    MATRIX screen;
    MATRIX world;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&blaster_ring_turn, &world);
    blaster_ring_size.vx = blaster_ring_size.vy = blaster_ring_size.vz = 0x4000 - task->frame * 800;
    ScaleMatrix(&world, &blaster_ring_size);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    blaster_ring_request.fade = task->frame * 6;
    blaster_next_packet = DrawEffectModel(&blaster_ring_request, battle_frame->depths, 12, blaster_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_blaster 801B030C DrawBlasterCharge
 * WHAT IT DOES: Draws the ball of light that gathers at the muzzle.
 * HOW: A still model, a second one that turns, and a light that flickers between two pictures. All get brighter for nine frames. The ball grows
 *      by 500 a frame, from frame 23 on it shrinks by 1300 and gets darker. Ends at 30.
 * Entry: nothing; the running task holds place and size. Exit: the packet pointer moves on.
 */
void DrawBlasterCharge(void)
{
    MATRIX screen;
    MATRIX world;
    SVECTOR turn;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    blaster_charge_size.vx = blaster_charge_size.vy = blaster_charge_size.vz = task->valueD;
    ScaleMatrix(&world, &blaster_charge_size);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    blaster_charge_request.fade = 0x1000 - blaster_charge_brightness * 512;
    blaster_charge_request.model = blaster_charge_model;
    SetFarColor(0, 0, 0);
    blaster_next_packet = DrawEffectModel(&blaster_charge_request, battle_frame->depths, 12, blaster_next_packet);
    turn.vx = task->frame << 8;
    turn.vy = task->frame << 9;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    blaster_charge_size.vx = blaster_charge_size.vy = blaster_charge_size.vz = task->valueD;
    ScaleMatrix(&world, &blaster_charge_size);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    blaster_charge_request.model = blaster_charge_turning_model;
    blaster_next_packet = DrawEffectModel(&blaster_charge_request, battle_frame->depths, 12, blaster_next_packet);
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    blaster_charge_glow_request.colour.r = blaster_charge_glow_request.colour.g = blaster_charge_glow_request.colour.b = blaster_charge_brightness * 16;
    blaster_charge_glow_request.frame = task->frame % 2;
    blaster_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&blaster_charge_glow_request, battle_frame->depths, 12, blaster_next_packet);
    if (!battle_paused) {
        if (task->frame <= 8) {
            blaster_charge_brightness++;
        }
        if (task->frame >= CHARGE_SHRINKS) {
            blaster_charge_brightness--;
            task->valueD -= 1300;
        } else {
            task->valueD += 500;
        }
        task->frame++;
        if (task->frame == CHARGE_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_blaster 801B0654 DrawBlasterFlash
 * WHAT IT DOES: Shows the flash that ends the shot.
 * HOW: In frame 2 a model is drawn twice over the target; in frame 3 the whole screen gets lighter and the task ends.
 * Entry: nothing; the running task holds the place. Exit: the packet pointers move on.
 */
void DrawBlasterFlash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 2) {
            PlaceScaledBillboard(&task->place, 0x2000, 0);
            SetFarColor(0, 0, 0);
            blaster_flash_request.model = blaster_flash_model;
            blaster_next_packet = DrawEffectModel(&blaster_flash_request, battle_frame->depths, 12, blaster_next_packet);
            blaster_flash_request.model = blaster_flash_model;
            blaster_next_packet = DrawEffectModel(&blaster_flash_request, battle_frame->depths, 12, blaster_next_packet);
        }
        if (task->frame == 3) {
            battle_packet_pointer = AddScreenColour(128, 128, 128);
            task->state = -1;
        }
        task->frame++;
    }
}
