/* The shards of ice that fly at the target and stick there. */
#include "ice3.h"

/*
 * @routine m_brizag 801B1D3C RunIce3StuckShard
 * WHAT IT DOES: Draws a shard that sticks in the target until the block of ice takes its place.
 * HOW: The way it points and its distance give its place. It comes nearer with its speed until the distance is 0.
 * Entry: nothing; the running task holds place, turn, size, distance, speed and its last frame. Exit: the packet pointer moves on.
 */
void RunIce3StuckShard(void)
{
    SVECTOR turn;
    SVECTOR unused;
    SVECTOR point;
    MATRIX world;
    MATRIX unusedMatrix;
    VECTOR scale;
    Ice3Task *task;
    ModelDrawRequest *request;

    task = RUNNING(Ice3Task);
    turn.vx = task->turnX;
    turn.vy = task->turnY;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    point.vx = 0;
    point.vy = -task->distance;
    point.vz = 0;
    ApplyMatrix(&world, &point, (VECTOR *)world.t);
    world.t[0] += task->place.vx;
    world.t[1] += task->place.vy;
    world.t[2] += task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = ice3_shard_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    ice3_next_packet = DrawEffectModel(request, battle_frame->depths, 12, ice3_next_packet);
    if (task->frame >= task->value) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->distance -= task->speed;
        if (task->distance < 0) {
            task->distance = 0;
        }
        task->frame++;
    }
}

/*
 * @routine m_brizag 801B1F08 RunIce3Shard
 * WHAT IT DOES: Draws a shard that goes out once it has arrived.
 * HOW: As the other kind, but after its last frame it gets darker for six more.
 * Entry: nothing; the running task holds place, turn, size, distance, speed and its last frame. Exit: the packet pointer moves on.
 */
void RunIce3Shard(void)
{
    SVECTOR turn;
    SVECTOR unused;
    SVECTOR point;
    MATRIX world;
    MATRIX unusedMatrix;
    VECTOR scale;
    Ice3Task *task;
    ModelDrawRequest *request;

    task = RUNNING(Ice3Task);
    turn.vx = task->turnX;
    turn.vy = task->turnY;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    point.vx = 0;
    point.vy = -task->distance;
    point.vz = 0;
    ApplyMatrix(&world, &point, (VECTOR *)world.t);
    world.t[0] += task->place.vx;
    world.t[1] += task->place.vy;
    world.t[2] += task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = ice3_shard_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= task->value) {
        request->fade -= (task->frame - task->value) * 21;
    }
    ice3_next_packet = DrawEffectModel(request, battle_frame->depths, 12, ice3_next_packet);
    if (task->frame >= task->value + 6) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->distance -= task->speed;
        if (task->distance < 0) {
            task->distance = 0;
        }
        task->frame++;
    }
}
