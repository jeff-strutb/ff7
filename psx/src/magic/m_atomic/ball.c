/* The ball of Atomic Ray, and the light it throws on the ground. */
#include "atomic.h"

#define LAST_BALL_PICTURE 32

extern s32 atomic_ball_turning_model[];
extern s32 atomic_ball_model_a[];
extern s32 atomic_ball_model_b[];
extern s16 atomic_ball_light;
extern s16 atomic_ball_picture;
extern VECTOR atomic_ball_scale;
extern VECTOR atomic_ball_turning_scale;
extern ModelDrawRequest atomic_ball_request;
extern ModelDrawRequest atomic_ball_shell_request;
extern s32 *atomic_ball_models[];
extern s16 atomic_ball_pictures[];
extern s16 atomic_ground_light;
extern ModelDrawRequest atomic_ground_request;
extern VECTOR atomic_ground_scale;

/*
 * @routine m_atomic 801B0B44 DrawAtomicBall
 * WHAT IT DOES: Draws the ball and lets it rise.
 * HOW: The halo and two shells do not turn; a third shell does. The ball rises slower and slower until it stands still; then
 *      the halo starts to run through its pictures. In the last eight of its 80 frames all gets darker.
 * Entry: nothing; the running task is the ball. Exit: the packet pointer moves on.
 */
void DrawAtomicBall(void)
{
    SVECTOR turn;
    MATRIX screen;
    MATRIX world;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    ScaleMatrix(&world, &atomic_ball_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    atomic_ball_request.fade = (8 - atomic_ball_light) << 4;
    atomic_ball_request.model = atomic_ball_models[atomic_ball_pictures[atomic_ball_picture]];
    atomic_packet = DrawEffectModel(&atomic_ball_request, battle_frame->depths, 12, atomic_packet);
    SetFarColor(0, 0, 0);
    atomic_ball_shell_request.fade = atomic_ball_light * 512;
    atomic_ball_shell_request.model = atomic_ball_model_a;
    atomic_packet = DrawEffectModel(&atomic_ball_shell_request, battle_frame->depths, 12, atomic_packet);
    atomic_ball_shell_request.model = atomic_ball_model_b;
    atomic_packet = DrawEffectModel(&atomic_ball_shell_request, battle_frame->depths, 12, atomic_packet);
    turn.vx = 0;
    turn.vy = turn.vz = task->frame * 64;
    RotMatrixYXZ(&turn, &world);
    ScaleMatrix(&world, &atomic_ball_turning_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    atomic_ball_shell_request.model = atomic_ball_turning_model;
    atomic_packet = DrawEffectModel(&atomic_ball_shell_request, battle_frame->depths, 12, atomic_packet);
    if (!battle_paused) {
        if (task->step.vy < 0) {
            task->place.vy += task->step.vy;
            task->step.vy += 10;
        }
        if (task->step.vy == 0) {
            atomic_ball_picture = atomic_ball_picture == LAST_BALL_PICTURE ? 1 : atomic_ball_picture + 1;
        }
        if (task->frame > 72) {
            atomic_ball_light++;
        }
        task->stepC = atomic_ball_light;
        task->frame++;
        if (task->frame == 80) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_atomic 801B0E88 DrawAtomicGround
 * WHAT IT DOES: Draws the light on the ground.
 * HOW: A model that grows for eight frames, stays, and goes to black in the last eight of its 100 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawAtomicGround(void)
{
    MATRIX screen;
    MATRIX world = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    atomic_ground_scale.vx = atomic_ground_scale.vy = atomic_ground_scale.vz = task->frame < 8 ? task->frame * 0x600 : 0x3000;
    ScaleMatrix(&world, &atomic_ground_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    atomic_ground_request.fade = atomic_ground_light * 512;
    atomic_packet = DrawEffectModel(&atomic_ground_request, battle_frame->depths, 12, atomic_packet);
    if (!battle_paused) {
        if (task->frame > 92) {
            atomic_ground_light++;
        }
        task->frame++;
        if (task->frame == 100) {
            task->state = -1;
        }
    }
}
