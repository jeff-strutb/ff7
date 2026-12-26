/* The things that fly out of the middle in Ultima: sparks, a tunnel of rings and a light. */
#include "ultima.h"

#define SPARK_FRAMES 15

extern s32 ultima_tunnel_model[];
extern s32 ultima_light_model[];
extern SpriteRectRequest ultima_spark_request;
extern MATRIX ultima_spark_matrix;

/*
 * @routine m_altema 801B0074 RunUltimaSpark
 * WHAT IT DOES: Draws one spark and moves it on.
 * HOW: It has four pictures, each shown for four frames; they run the other way when the task says so. The place is measured from the camera,
 *      so the matrix holds only the size and the place. It ends after 15 frames.
 * Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
 */
void RunUltimaSpark(void)
{
    SparkTask *spark;

    spark = (SparkTask *)&effect_tasks[current_effect_task];
    if (spark->backwards) {
        ultima_spark_request.u = (SPARK_FRAMES - spark->frame >> 2) * 32;
    } else {
        ultima_spark_request.u = (spark->frame >> 2) * 32;
    }
    ultima_spark_matrix.m[0][0] = ultima_spark_matrix.m[1][1] = spark->size;
    ultima_spark_matrix.t[0] = spark->place.vx;
    ultima_spark_matrix.t[1] = spark->place.vy;
    ultima_spark_matrix.t[2] = spark->place.vz;
    SetRotMatrix(&ultima_spark_matrix);
    SetTransMatrix(&ultima_spark_matrix);
    ultima_packet = DrawEffectSprite(&ultima_spark_request, battle_frame->depths, 12, ultima_packet);
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame >= SPARK_FRAMES) {
            spark->state = -1;
        }
        spark->place.vx += spark->stepX;
        spark->place.vy += spark->stepY;
        spark->place.vz += spark->stepZ;
    }
}

/*
 * @routine m_altema 801B01E0 RunUltimaTunnel
 * WHAT IT DOES: Draws one piece of the tunnel and moves it on.
 * HOW: The model is turned by a quarter and moves along until it has gone its own length. The last piece starts the next one that length behind
 *      itself as soon as its place is not below zero, so the tunnel has no gap. From frame 28 on it fades, and in frame 40 all pieces end.
 * Entry: nothing; the running task is the piece. Exit: the packet pointer moves on.
 */
void RunUltimaTunnel(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    TunnelTask *task;
    TunnelTask *next;
    ModelDrawRequest *request;

    task = (TunnelTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0x400;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place;
    matrix.t[1] = -30;
    matrix.t[2] = task->depth;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = ultima_tunnel_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 28) {
        request->fade -= (task->frame - 28) * 10;
    }
    ultima_packet = DrawEffectModel(request, battle_frame->depths, 12, ultima_packet);
    if (task->frame >= 40) {
        task->state = -1;
    }
    if (task->place >= task->length) {
        task->state = -1;
    }
    if (task->last && task->state != -1 && task->place >= 0) {
        next = (TunnelTask *)&effect_tasks[StartEffectTask(RunUltimaTunnel)];
        next->frame = task->frame;
        next->size = task->size;
        next->depth = task->depth;
        next->place = task->place - task->length;
        next->speed = task->speed;
        next->length = task->length;
        next->last = 1;
        task->last = 0;
    }
    if (!battle_paused) {
        task->place += task->speed;
        task->frame++;
    }
}

/*
 * @routine m_altema 801B0420 RunUltimaLight
 * WHAT IT DOES: Draws the light in the middle.
 * HOW: A half clear model with its own shade that grows for 20 frames and stays for 13 more.
 * Entry: nothing; the running task is the light. Exit: the packet pointer moves on.
 */
void RunUltimaLight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    LightTask *task;
    ModelDrawRequest *request;

    task = (LightTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = 0;
    matrix.t[1] = -30;
    matrix.t[2] = 512;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = ultima_light_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    ultima_packet = DrawEffectModel(request, battle_frame->depths, 12, ultima_packet);
    if (task->frame >= 32) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < 20) {
            task->size += task->growth;
        }
        task->frame++;
    }
}
