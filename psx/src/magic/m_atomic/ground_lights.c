/* What Atomic Ray does to the ground while its ball gathers strength: lightning with a dome of light where it strikes, and
 * rings of smoke. */
#include "atomic.h"

extern s32 atomic_dome_model_a[];
extern s32 atomic_dome_model_b[];
extern s32 atomic_dome_model_c[];
extern ModelDrawRequest atomic_dome_request;
extern SpriteFrameRequest atomic_dome_glow_request;
extern SpriteFrameRequest atomic_lightning_request;
extern SpriteAnimation *atomic_lightning_animations[];
extern s16 atomic_lightning_frames[];
extern ModelDrawRequest atomic_smoke_request;
extern s32 atomic_dome_light;
extern VECTOR atomic_dome_scale;
extern VECTOR atomic_smoke_scale;

/*
 * @routine m_atomic 801B0654 DrawAtomicDome
 * WHAT IT DOES: Draws the dome of light where a flash has struck the ground.
 * HOW: Three models that grow and turn, and a sprite in their middle that flickers. After frame 19 the first two get darker and the
 *      third, which has a shade of its own, goes to the far colour.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawAtomicDome(void)
{
    MATRIX world;
    MATRIX screen;
    SVECTOR turn;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    atomic_dome_light = task->frame < 20 ? 8 : 28 - task->frame;
    turn.vx = turn.vz = 0;
    turn.vy = task->frame << 6;
    RotMatrixYXZ(&turn, &world);
    atomic_dome_scale.vx = atomic_dome_scale.vy = atomic_dome_scale.vz = task->frame * 400;
    ScaleMatrix(&world, &atomic_dome_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    atomic_dome_request.flags = DRAW_HALF_CLEAR;
    atomic_dome_request.fade = atomic_dome_light * 16;
    atomic_dome_request.model = atomic_dome_model_a;
    atomic_packet = DrawEffectModel(&atomic_dome_request, battle_frame->depths, 12, atomic_packet);
    atomic_dome_request.model = atomic_dome_model_b;
    atomic_packet = DrawEffectModel(&atomic_dome_request, battle_frame->depths, 12, atomic_packet);
    atomic_dome_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    atomic_dome_request.fade = 0x1000 - atomic_dome_light * 512;
    atomic_dome_request.model = atomic_dome_model_c;
    atomic_packet = DrawEffectModel(&atomic_dome_request, battle_frame->depths, 12, atomic_packet);
    PlaceScaledBillboard(&task->place, task->frame % 2 * 0x400 + 0x1000, 0);
    atomic_packet = DrawEffectSpriteFrame(&atomic_dome_glow_request, battle_frame->depths, 12, atomic_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 28) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_atomic 801B08E4 DrawAtomicLightning
 * WHAT IT DOES: Draws one flash of lightning.
 * HOW: One of two sprites that face the camera; a table gives the picture for each of the 28 frames.
 * Entry: nothing; the running task holds place and sprite. Exit: the packet pointer moves on.
 */
void DrawAtomicLightning(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x1800, 0);
    atomic_lightning_request.frame = atomic_lightning_frames[task->frame];
    atomic_lightning_request.animation = atomic_lightning_animations[task->stepC];
    atomic_packet = DrawEffectSpriteFrame(&atomic_lightning_request, battle_frame->depths, 12, atomic_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 28) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_atomic 801B09C8 DrawAtomicSmokeRing
 * WHAT IT DOES: Draws one ring of smoke.
 * HOW: In 20 frames the model turns, gets wider and lower, and gets darker.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawAtomicSmokeRing(void)
{
    MATRIX screen;
    MATRIX world;
    SVECTOR turn;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = task->frame << 6;
    RotMatrixYXZ(&turn, &world);
    atomic_smoke_scale.vx = atomic_smoke_scale.vz = task->frame * 250 + 0x800;
    atomic_smoke_scale.vy = 0x4000 - task->frame * 800;
    ScaleMatrix(&world, &atomic_smoke_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    atomic_smoke_request.fade = 128 - task->frame * 4;
    atomic_packet = DrawEffectModel(&atomic_smoke_request, battle_frame->depths, 12, atomic_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}
