/* The ring of fire that opens on the ground where the light has fallen. */
#include "phoenix.h"

#define OPEN_FRAMES 20
#define FADE_FRAMES 45

extern s32 phoenix_fire_ring_model[];
extern s32 phoenix_fire_ring_inner_model[];
extern ModelDrawRequest phoenix_fire_ring_request;

/*
 * @routine m_phoenix 801B1B74 RunPhoenixFireRing
 * WHAT IT DOES: Draws the ring of fire for 65 frames.
 * HOW: Two models lie in one place and turn against each other. They grow to their full size in 20 frames, then to half as much again while they
 *      go to black. All that is worked out lies in the fast RAM.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void RunPhoenixFireRing(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    SVECTOR *turn;
    VECTOR *scale;
    MATRIX *view;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    turn = (SVECTOR *)(matrix + 1);
    scale = (VECTOR *)(turn + 1);
    view = (MATRIX *)(scale + 1);
    frame = task->frame;
    if (frame < OPEN_FRAMES) {
        scale->vx = scale->vy = scale->vz = (frame << 12) / OPEN_FRAMES;
        phoenix_fire_ring_request.fade = 0;
    } else {
        frame -= OPEN_FRAMES;
        if (frame < 0) {
            scale->vx = scale->vy = scale->vz = 0x1000;
            phoenix_fire_ring_request.fade = 0;
        } else if (frame < FADE_FRAMES) {
            scale->vx = scale->vy = scale->vz = frame * 0x800 / FADE_FRAMES + 0x1000;
            phoenix_fire_ring_request.fade = (frame << 12) / FADE_FRAMES;
        } else {
            task->state = -1;
            return;
        }
    }
    turn->vx = 0;
    turn->vy = task->frame * 128;
    turn->vz = 0;
    RotMatrixYXZ(turn, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    CompMatrix(&phoenix_view_matrix, matrix, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    SetFarColor(0, 0, 0);
    phoenix_fire_ring_request.model = phoenix_fire_ring_model;
    battle_packet_pointer = DrawEffectModel(&phoenix_fire_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    turn->vy = task->frame * -128;
    RotMatrixYXZ(turn, matrix);
    ScaleMatrix(matrix, scale);
    MulMatrix0(&phoenix_view_matrix, matrix, view);
    SetRotMatrix(view);
    phoenix_fire_ring_request.model = phoenix_fire_ring_inner_model;
    battle_packet_pointer = DrawEffectModel(&phoenix_fire_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}
