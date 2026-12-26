/* What flies out of the core to the targets: rays, sparks, and rocks that burst on the ground. */
#include "quasar.h"

#define RAY_FRAMES 55
#define SPARK_FRAMES 15
#define BURST_FRAMES 20
#define ROCK_FRAMES 20

extern SpriteAnimation kueisa_ray_animation_a;
extern SpriteAnimation kueisa_ray_animation_b;
extern TintedSpriteRequest kueisa_ray_request;
extern VECTOR kueisa_ray_scale;
extern s16 *kueisa_ray_frames[2];
extern TintedSpriteRequest kueisa_spark_request;
extern ModelDrawRequest kueisa_burst_request;
extern ModelDrawRequest kueisa_rock_request;
extern s32 *kueisa_rock_models[6];
extern VECTOR kueisa_burst_scale;
extern VECTOR kueisa_rock_scale;

/*
 * @routine m_quasar 801B0144 DrawKueisaRay
 * WHAT IT DOES: Draws one ray from the core to the targets, for 55 frames.
 * HOW: The sprite lies along the way to the targets, turned a little, and is as long as they are far. Its pictures come from a list; the last
 *      four are shown again and again. It gets darker in the last eight frames.
 * Entry: nothing; the running task has the place, the turn in step, the length in valueD, the place in the list in valueC and the kind in
 *        stepC. Exit: the packet pointer moves on.
 */
void DrawKueisaRay(void)
{
    MovingEffectTask *task;
    VECTOR unusedScale;
    MATRIX placed;
    MATRIX unusedMatrix;
    MATRIX view;
    s16 light;
    s16 last;

    task = &effect_tasks[current_effect_task];
    light = task->frame < 47 ? 8 : 55 - task->frame;
    RotMatrix(&task->step, &placed);
    MulMatrix0(&kueisa_matrix, &placed, &placed);
    kueisa_ray_scale.vy = task->valueD;
    kueisa_ray_scale.vx = kueisa_ray_scale.vz = 0x2000;
    ScaleMatrix(&placed, &kueisa_ray_scale);
    placed.t[0] = task->place.vx;
    placed.t[1] = task->place.vy;
    placed.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    kueisa_ray_request.animation = !task->stepC ? &kueisa_ray_animation_a : &kueisa_ray_animation_b;
    kueisa_ray_request.frame = kueisa_ray_frames[task->stepC][task->valueC];
    kueisa_ray_request.colour.r = kueisa_ray_request.colour.g = kueisa_ray_request.colour.b = light * 16;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kueisa_ray_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        last = !task->stepC ? 20 : 12;
        task->valueC++;
        if (task->valueC == last) {
            task->valueC -= 4;
        }
        task->frame++;
        if (task->frame == RAY_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_quasar 801B0340 DrawKueisaSpark
 * WHAT IT DOES: Draws one spark on its way to the targets, for 15 frames.
 * HOW: It gets darker from frame 8 on.
 * Entry: nothing; the running task has the place, the step and the size. Exit: the program's packet pointer moves on.
 */
void DrawKueisaSpark(void)
{
    MovingEffectTask *task;
    s16 light;

    task = &effect_tasks[current_effect_task];
    light = task->frame < 7 ? 8 : 15 - task->frame;
    PlaceScaledBillboard(&task->place, task->valueD, 0);
    kueisa_spark_request.colour.r = kueisa_spark_request.colour.g = kueisa_spark_request.colour.b = light << 4;
    kueisa_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kueisa_spark_request, battle_frame->depths, 12, kueisa_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == SPARK_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_quasar 801B045C DrawKueisaBurst
 * WHAT IT DOES: Draws the burst of a rock on the ground, for 20 frames.
 * HOW: The model turns, grows, and its light goes down.
 * Entry: nothing; the running task has the place. Exit: the program's packet pointer moves on.
 */
void DrawKueisaBurst(void)
{
    MovingEffectTask *task;
    SVECTOR turn;
    MATRIX view;
    MATRIX placed;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->frame << 8;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &placed);
    kueisa_burst_scale.vx = kueisa_burst_scale.vy = kueisa_burst_scale.vz = task->frame * 256 + 0x1000;
    ScaleMatrix(&placed, &kueisa_burst_scale);
    placed.t[0] = task->place.vx;
    placed.t[1] = task->place.vy;
    placed.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    kueisa_burst_request.fade = 128 - task->frame * 6;
    kueisa_packet_pointer = DrawEffectModel(&kueisa_burst_request, battle_frame->depths, 12, kueisa_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == BURST_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_quasar 801B05B0 DrawKueisaRock
 * WHAT IT DOES: Draws one rock on its way to the targets, for 20 frames or until it is near the ground.
 * HOW: It turns and grows and gets darker in the last eight frames. Near the ground a burst starts below it and it is gone.
 * Entry: nothing; the running task has the place, the step, the size in valueD and which of the six models in stepC. Exit: the program's
 *        packet pointer moves on.
 */
void DrawKueisaRock(void)
{
    MovingEffectTask *task;
    MovingEffectTask *burst;
    SVECTOR turn;
    MATRIX view;
    MATRIX placed;
    s16 light;

    task = &effect_tasks[current_effect_task];
    light = task->frame < 12 ? 8 : 20 - task->frame;
    turn.vx = 0;
    turn.vy = task->frame << 9;
    turn.vz = task->frame << 8;
    RotMatrixYXZ(&turn, &placed);
    kueisa_rock_scale.vx = kueisa_rock_scale.vy = kueisa_rock_scale.vz = task->valueD;
    ScaleMatrix(&placed, &kueisa_rock_scale);
    placed.t[0] = task->place.vx;
    placed.t[1] = task->place.vy;
    placed.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    kueisa_rock_request.model = kueisa_rock_models[task->stepC];
    kueisa_rock_request.fade = light << 4;
    kueisa_packet_pointer = DrawEffectModel(&kueisa_rock_request, battle_frame->depths, 12, kueisa_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->valueD += 128;
        if (task->place.vy > -100) {
            burst = &effect_tasks[StartEffectTask(DrawKueisaBurst)];
            burst->place.vx = task->place.vx;
            burst->place.vy = 0;
            burst->place.vz = task->place.vz;
            task->state = -1;
        }
        task->frame++;
        if (task->frame == ROCK_FRAMES) {
            task->state = -1;
        }
    }
}
