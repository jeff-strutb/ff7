/* The beams that stand in a circle round Phoenix, and the rainbow that is seen as the burst goes off. */
#include "phoenix.h"

#define BEAM_PLACES 20                  /* places on the circle */
#define BEAM_PIECES 8
#define PIECE_HEIGHT 1000

extern SVECTOR phoenix_beam_corners[4];
extern s32 phoenix_beam_place;
extern ModelDrawRequest phoenix_rainbow_request;
extern u8 phoenix_beam_places_used[BEAM_PLACES];

/*
 * @routine m_phoenix 801B2138 RunPhoenixBeam
 * WHAT IT DOES: Draws one beam for 45 frames.
 * HOW: The beam is a strip of eight flat quads, one above the other. It gets wide in the first five frames and narrow in the last five, and
 *      falls over in the last ten. The corners, the depth and the flag lie in the fast RAM.
 * Entry: nothing; the running task has the place, the turn in step, half the width in valueC and how fast it falls in stepC. Exit: the
 *        packet pointer moves on.
 */
void RunPhoenixBeam(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 *depth;
    s32 *cue;
    s32 *flag;
    PsxFlatQuad *packet;
    s32 frame;
    s32 width;
    s32 i;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    depth = (s32 *)(matrix + 2);
    cue = depth + 1;
    flag = cue + 1;
    frame = task->frame;
    if (frame < 5) {
        width = task->valueC * frame / 5;
    } else {
        frame -= 5;
        if (frame < 30) {
            width = task->valueC;
        } else {
            frame -= 30;
            if (frame < 5) {
                if (!battle_paused) {
                    task->step.vx -= task->stepC;
                }
                width = task->valueC;
            } else {
                frame -= 5;
                if (frame < 5) {
                    if (!battle_paused) {
                        task->step.vx -= task->stepC;
                    }
                    width = task->valueC + -task->valueC * frame / 5;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
    }
    phoenix_beam_corners[0].vx = phoenix_beam_corners[2].vx = -width;
    phoenix_beam_corners[1].vx = phoenix_beam_corners[3].vx = width;
    RotMatrixYXZ(&task->step, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    CompMatrix(&phoenix_view_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    packet = battle_packet_pointer;
    phoenix_beam_corners[0].vy = phoenix_beam_corners[1].vy = -PIECE_HEIGHT;
    phoenix_beam_corners[2].vy = phoenix_beam_corners[3].vy = 0;
    for (i = 0; i < BEAM_PIECES; i++) {
        *depth = RotAverage4(&phoenix_beam_corners[0], &phoenix_beam_corners[1], &phoenix_beam_corners[2], &phoenix_beam_corners[3], &packet->point0, &packet->point1,
                             &packet->point2, &packet->point3, cue, flag);
        if (!(*flag & TOO_FAR_OUT)) {
            packet->tag = 0x05000000;
            packet->colour = 0x2A408080;
            AddPrim(&battle_frame->depths[*depth >> 2], packet);
            packet++;
        }
        phoenix_beam_corners[0].vy -= PIECE_HEIGHT;
        phoenix_beam_corners[1].vy -= PIECE_HEIGHT;
        phoenix_beam_corners[2].vy -= PIECE_HEIGHT;
        phoenix_beam_corners[3].vy -= PIECE_HEIGHT;
    }
    battle_packet_pointer = packet;
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_phoenix 801B2490 StartPhoenixBeams
 * WHAT IT DOES: Starts a beam in each of 20 frames.
 * HOW: The circle has twenty places and each is used once: from any place it goes on to the next one that is free. The beam stands a little
 *      beside its place, 1500 away from the middle, and faces outwards.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartPhoenixBeams(void)
{
    MovingEffectTask *task;
    MovingEffectTask *beam;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            for (i = 0; i < BEAM_PLACES; i++) {
                phoenix_beam_places_used[i] = 0;
            }
        }
        beam = &effect_tasks[StartEffectTask(RunPhoenixBeam)];
        phoenix_beam_place = rand() % BEAM_PLACES;
        while (phoenix_beam_places_used[phoenix_beam_place]) {
            phoenix_beam_place = (phoenix_beam_place + 1) % BEAM_PLACES;
        }
        phoenix_beam_places_used[phoenix_beam_place] = 1;
        phoenix_beam_place = (phoenix_beam_place << 12) / BEAM_PLACES + rand() % 153;
        beam->place.vx = rsin(phoenix_beam_place) * 1500 >> 12;
        beam->place.vy = -500;
        beam->place.vz = rcos(phoenix_beam_place) * 1500 >> 12;
        beam->step.vx = 0;
        beam->step.vy = phoenix_beam_place;
        beam->step.vz = 0;
        beam->valueC = rand() % 250 + 50;
        beam->stepC = rand() % 16 + 16;
        task->frame++;
        if (task->frame >= 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_phoenix 801B275C RunPhoenixRainbow
 * WHAT IT DOES: Draws the rainbow for 15 frames.
 * HOW: The model faces the camera and grows. It comes out of the far colour in five frames, stays for five, and goes back in five.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void RunPhoenixRainbow(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        phoenix_rainbow_request.fade = frame * -0x1000 / 5 + 0x1000;
    } else {
        frame -= 5;
        if (frame < 5) {
            phoenix_rainbow_request.fade = 0;
        } else {
            frame -= 5;
            if (frame < 5) {
                phoenix_rainbow_request.fade = (frame << 12) / 5;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    size = task->frame * 0x300 / 15 + 0x800;
    SetPhoenixSpriteMatrix(&task->place, size, -1000);
    battle_packet_pointer = DrawEffectModel(&phoenix_rainbow_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}
