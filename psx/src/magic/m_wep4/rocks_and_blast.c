/* The rocks that fly up in Aire Tam Storm, and the pillars of its blast. */
/* @build old late */
#include "aire_tam.h"

#define PALE 128
#define ROCK_FADE_STEP 21

extern s32 *aire_tam_rock_models[];
extern s32 aire_tam_blast_model[];

/*
 * @routine m_wep4 801B08D0 DrawAireTamRock
 * WHAT IT DOES: Moves and draws one rock that flies up from the ground.
 * HOW: It is one of three kinds and tumbles about x and z. It rises, slows down and then goes on rising by 50 units a frame. In its last 6 frames it
 *      fades. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the rock: step.vx and step.vz are its turns, valueC its size, valueD its kind, target its last frame and
 *        otherActor the frame in which it starts to fade. Exit: the packet pointer moves on.
 */
void DrawAireTamRock(void)
{
    SVECTOR turn;
    MATRIX matrix;
    s32 spare[8];               /* never used; the original keeps room for it */
    VECTOR scale;
    MovingEffectTask *rock;
    ModelDrawRequest *request;

    rock = &effect_tasks[current_effect_task];
    turn.vx = rock->step.vx;
    turn.vy = 0;
    turn.vz = rock->step.vz;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = rock->place.vx;
    matrix.t[1] = rock->place.vy;
    matrix.t[2] = rock->place.vz;
    scale.vx = scale.vy = scale.vz = rock->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = aire_tam_rock_models[rock->valueD];
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = PALE;
    request->texturePage = 32;
    request->palette = 0;
    if (rock->frame >= rock->otherActor) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = PALE - (rock->frame - rock->otherActor) * ROCK_FADE_STEP;
    }
    aire_tam_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, aire_tam_packet_pointer);
    if (rock->frame >= rock->target) {
        rock->state = -1;
    }
    if (!battle_paused) {
        rock->place.vy += rock->step.vy;
        rock->step.vy += rock->step.pad;
        if (rock->step.vy > -50) {
            rock->step.vy = -50;
        } else {
            rock->step.pad += rock->step.pad >> 4;
        }
        rock->step.vx += rock->stepC;
        rock->step.vz += rock->stepD;
        rock->frame++;
    }
}

/*
 * @routine m_wep4 801B0B0C DrawAireTamBlast
 * WHAT IT DOES: Draws one pillar of the blast.
 * HOW: It waits its own number of frames first. The model stands on the ground and turns about the upright axis. Its height grows from 0 by half of
 *      the size, then by half of that and so on, while its width stays. It fades from frame 12 on and ends after frame 20. While the battle is paused
 *      it is drawn but does not go on.
 * Entry: nothing; the running task is the pillar: target is its wait, step.vx its turn, valueC its width and valueD its height. Exit: the packet
 *        pointer moves on.
 */
void DrawAireTamBlast(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *pillar;
    ModelDrawRequest *request;

    pillar = &effect_tasks[current_effect_task];
    if (pillar->target > 0) {
        if (!battle_paused) {
            pillar->target--;
        }
    } else {
        turn.vx = 0;
        turn.vy = pillar->step.vx;
        turn.vz = 0;
        RotMatrix(&turn, &matrix);
        matrix.t[0] = pillar->place.vx;
        matrix.t[1] = pillar->place.vy;
        matrix.t[2] = pillar->place.vz;
        scale.vx = scale.vz = pillar->valueC;
        scale.vy = pillar->valueD;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&battle_camera_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        request = (ModelDrawRequest *)0x1F800000;
        request->model = aire_tam_blast_model;
        request->flags = DRAW_HALF_CLEAR;
        request->textureScroll = 0;
        request->fade = PALE;
        request->texturePage = 32;
        request->palette = 0;
        if (pillar->frame >= 12) {
            request->fade = PALE - (pillar->frame - 12) * 16;
        }
        aire_tam_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, aire_tam_packet_pointer);
        if (pillar->frame >= 20) {
            pillar->state = -1;
        }
        if (!battle_paused) {
            pillar->step.vx += pillar->step.vy;
            pillar->valueD += pillar->stepD;
            pillar->stepD -= pillar->stepD / 2;
            if (pillar->valueD < 0) {
                pillar->valueD = 0;
            }
            pillar->frame++;
        }
    }
}
