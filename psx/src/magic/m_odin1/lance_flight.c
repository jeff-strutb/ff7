/* The lance itself, from the rider's hand into the ground, and Odin on his horse. */
#include "lance.h"

#define LANCE_HAND 8                    /* the part of the summon that holds the lance */

/* How long the parts of the lance's way take. */
#define FRAMES_HELD 162
#define FRAMES_UP 18
#define FRAMES_FAR 35
#define FRAMES_GONE 45
#define FRAMES_DOWN 35

extern ModelDrawRequest odin_lance_first_request;
extern ModelDrawRequest odin_lance_second_request;
extern MATRIX odin_lance_matrix;
extern MATRIX odin_lance_shift_matrix;
extern SVECTOR odin_lance_trail_ends[2];
extern s32 odin_lance_trail_side;
extern s32 odin_lance_trail_begun;
extern ScaledWork *odin_lance_work;
extern SVECTOR odin_lance_rider_place;
extern SVECTOR *odin_lance_rider_work;

/*
 * @routine m_odin1 801B51AC MoveOdinLance
 * WHAT IT DOES: Draws the lance and the trail behind it on its whole way.
 * HOW: For 162 frames it lies in the summon's hand. Thrown, it flies up for 18 frames and gets three times as large; then it is seen high up for
 *      35 frames, first fifteen times as large. After 45 frames in which it is not drawn it comes down in five frames and stays in the ground.
 *      The trail is a quad between the two ends of an edge in this frame and in the last one; it is left out in the first frame of a part.
 * Entry: nothing; the running task counts the frames and has the place and the way of the present part. Exit: the packet pointer moves on.
 */
void MoveOdinLance(void)
{
    MovingEffectTask *task;
    MATRIX *hand;
    MATRIX *matrix;
    POLY_G4 *quad;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    hand = &ACTORS[SUMMON_ACTOR].parts[LANCE_HAND].matrix;
    frame = task->frame;
    if (frame < FRAMES_HELD) {
        matrix = hand;
    } else {
        frame -= FRAMES_HELD;
        if (frame < FRAMES_UP) {
            if (!frame) {
                MakeMatrixRelative(&odin_lance_view_matrix, hand, &odin_lance_matrix);
                task->place.vx = odin_lance_matrix.t[0];
                task->place.vy = odin_lance_matrix.t[1];
                task->place.vz = odin_lance_matrix.t[2];
                odin_lance_work->point.vx = 0x7CB;
                odin_lance_work->point.vy = 0;
                odin_lance_work->point.vz = 0;
                RotMatrixYXZ(&odin_lance_work->point, &odin_lance_matrix);
                task->step.vx = 0;
                task->step.vy = rcos(0x7CB) * 30000 >> 12;
                task->step.vz = rsin(0x7CB) * 30000 >> 12;
            }
            if (!battle_paused) {
                part = (frame << 12) / FRAMES_UP;
                part = EaseOdinLanceMove(part, -0x380);
                odin_lance_matrix.t[0] = task->place.vx + (task->step.vx * part >> 12);
                odin_lance_matrix.t[1] = task->place.vy + (task->step.vy * part >> 12);
                odin_lance_matrix.t[2] = task->place.vz + (task->step.vz * part >> 12);
            }
            CompMatrix(&odin_lance_view_matrix, &odin_lance_matrix, &odin_lance_work->matrix);
            part = (frame << 12) / FRAMES_UP;
            part = EaseOdinLanceMove(part, -0x280);
            odin_lance_work->scale.vx = odin_lance_work->scale.vy = odin_lance_work->scale.vz = (part * 0x2000 >> 12) + 0x1000;
            ScaleMatrix(&odin_lance_work->matrix, &odin_lance_work->scale);
            matrix = &odin_lance_work->matrix;
            odin_lance_trail_begun = 0;
        } else {
            frame -= FRAMES_UP;
            if (frame < FRAMES_FAR) {
                if (!frame) {
                    odin_lance_work->point.vx = 0x540;
                    odin_lance_work->point.vy = 0;
                    odin_lance_work->point.vz = 0;
                    RotMatrixYXZ(&odin_lance_work->point, &odin_lance_matrix);
                    task->step.vx = 0;
                    task->step.vy = rcos(0x540) * 7000 >> 12;
                    task->step.vz = rsin(0x540) * 7000 >> 12;
                    task->place.vx = 0;
                    task->place.vy = -20000 - task->step.vy;
                    task->place.vz = 0 - task->step.vz;
                    task->step.vx = 0;
                    task->step.vy = task->step.vy * 35 / 20;
                    task->step.vz = task->step.vz * 35 / 20;
                    odin_lance_trail_begun = 0;
                }
                if (!battle_paused) {
                    part = (frame << 12) / FRAMES_FAR;
                    part = EaseOdinLanceMove(part, 0x1FF);
                    odin_lance_matrix.t[0] = task->place.vx + (task->step.vx * part >> 12);
                    odin_lance_matrix.t[1] = task->place.vy + (task->step.vy * part >> 12);
                    odin_lance_matrix.t[2] = task->place.vz + (task->step.vz * part >> 12);
                }
                CompMatrix(&odin_lance_view_matrix, &odin_lance_matrix, &odin_lance_work->matrix);
                part = (frame << 12) / FRAMES_FAR;
                part = EaseOdinLanceMove(part, 0x4FF);
                odin_lance_work->scale.vx = odin_lance_work->scale.vy = odin_lance_work->scale.vz = (part * -0xEE00 >> 12) + 0xF000;
                ScaleMatrix(&odin_lance_work->matrix, &odin_lance_work->scale);
                odin_lance_shift_matrix.t[1] = 2681 - (odin_lance_work->scale.vy * 2681 >> 12);
                CompMatrix(&odin_lance_work->matrix, &odin_lance_shift_matrix, &odin_lance_work->matrix);
                matrix = &odin_lance_work->matrix;
            } else {
                frame -= FRAMES_FAR;
                if (frame < FRAMES_GONE) {
                    if (!battle_paused) {
                        task->frame++;
                    }
                    return;
                }
                frame -= FRAMES_GONE;
                if (frame < FRAMES_DOWN) {
                    if (!frame) {
                        odin_lance_matrix.t[0] = 0;
                        odin_lance_matrix.t[1] = -17700;
                        odin_lance_matrix.t[2] = 3400;
                        odin_lance_work->point.vx = 0;
                        odin_lance_work->point.vy = 0;
                        odin_lance_work->point.vz = 0;
                        RotMatrixYXZ(&odin_lance_work->point, &odin_lance_matrix);
                        odin_lance_trail_begun = 0;
                    }
                    if (frame < 5 && !battle_paused) {
                        odin_lance_matrix.t[1] += 3000;
                    }
                    CompMatrix(&odin_lance_view_matrix, &odin_lance_matrix, &odin_lance_work->matrix);
                    matrix = &odin_lance_work->matrix;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
    }
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&odin_lance_first_request, battle_frame->depths, 12, battle_packet_pointer);
    battle_packet_pointer = DrawEffectModel(&odin_lance_second_request, &battle_frame->depths[-16], 12, battle_packet_pointer);
    MakeMatrixRelative(&odin_lance_view_matrix, matrix, &odin_lance_work->matrix);
    SetRotMatrix(&odin_lance_work->matrix);
    SetTransMatrix(&odin_lance_work->matrix);
    RotTrans(&odin_lance_trail_ends[0], &odin_lance_work->scale, &odin_lance_work->flag);
    odin_lance_trail_edges[odin_lance_trail_side][0].vx = odin_lance_work->scale.vx;
    odin_lance_trail_edges[odin_lance_trail_side][0].vy = odin_lance_work->scale.vy;
    odin_lance_trail_edges[odin_lance_trail_side][0].vz = odin_lance_work->scale.vz;
    RotTrans(&odin_lance_trail_ends[1], &odin_lance_work->scale, &odin_lance_work->flag);
    odin_lance_trail_edges[odin_lance_trail_side][1].vx = odin_lance_work->scale.vx;
    odin_lance_trail_edges[odin_lance_trail_side][1].vy = odin_lance_work->scale.vy;
    odin_lance_trail_edges[odin_lance_trail_side][1].vz = odin_lance_work->scale.vz;
    odin_lance_trail_side ^= 1;
    if (odin_lance_trail_begun) {
        SetRotMatrix(&odin_lance_view_matrix);
        SetTransMatrix(&odin_lance_view_matrix);
        quad = battle_packet_pointer;
        odin_lance_work->depth = RotAverage4(&odin_lance_trail_edges[odin_lance_trail_side][0], &odin_lance_trail_edges[odin_lance_trail_side][1], &odin_lance_trail_edges[odin_lance_trail_side ^ 1][0],
                                        &odin_lance_trail_edges[odin_lance_trail_side ^ 1][1], (u32 *)&quad->x0, (u32 *)&quad->x1, (u32 *)&quad->x2,
                                        (u32 *)&quad->x3, &odin_lance_work->cue, &odin_lance_work->flag);
        if (!(odin_lance_work->flag & TOO_FAR_OUT)) {
            quad->tag = 0x08000000;
            setColour1(quad, 0x3A000000);
            setColour0(quad, 0x3A000000);
            setColour3(quad, 0x3A400080);
            setColour2(quad, 0x3A400080);
            AddPrim(&battle_frame->depths[odin_lance_work->depth >> 2], quad);
            battle_packet_pointer = quad + 1;
        }
    }
    odin_lance_trail_begun = 1;
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_odin1 801B5A74 MoveOdinLanceRider
 * WHAT IT DOES: Brings Odin on his horse in, for 239 frames.
 * HOW: The battle is told where he comes and how he stands. He rides down and forward and gets visible in 30 frames. After 150 more he stands still
 *      for 35, and in the end the battle is told that he goes.
 * Entry: nothing; the running task counts the frames. Exit: the summon's place and how clear it is.
 */
void MoveOdinLanceRider(void)
{
    MovingEffectTask *task;
    ActorModel *summon;
    EffectMessage *message;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    summon = &ACTORS[SUMMON_ACTOR];
    if (!battle_paused) {
        frame = task->frame;
        if (!frame) {
            message = NewEffectMessage(1);
            ApplyMatrixSV(&odin_lance_summon_matrix, &odin_lance_rider_place, odin_lance_rider_work);
            message->x = odin_lance_summon_matrix.t[0] + odin_lance_rider_work->vx;
            message->y = odin_lance_summon_matrix.t[1] + odin_lance_rider_work->vy;
            message->z = odin_lance_summon_matrix.t[2] + odin_lance_rider_work->vz;
            message->angle = odin_lance_summon_turn.vy + 0x800;
            summon->red = summon->green = summon->blue = 0;
        }
        if (frame < 30) {
            if (frame < 30) {
                summon->transparency = ((frame + 1 << 12) / 30 * -0x1000 >> 12) + 0x1000;
            }
            odin_lance_rider_place.vy += 33;
            odin_lance_rider_place.vz += 100;
        } else {
            frame -= 30;
            if (frame < 150) {
            } else {
                frame -= 150;
                if (frame < 35) {
                    if (!frame) {
                        summon->displayFlags |= SHOW_HALTED;
                    }
                } else {
                    frame -= 35;
                    if (frame < 40) {
                        if (!frame) {
                            summon->displayFlags &= 0xFF - SHOW_HALTED;
                        }
                        if (frame == 24) {
                            NewEffectMessage(2);
                            task->state = -1;
                        }
                    }
                }
            }
        }
        ApplyMatrixSV(&odin_lance_summon_matrix, &odin_lance_rider_place, odin_lance_rider_work);
        summon->place.vx = odin_lance_summon_matrix.t[0] + odin_lance_rider_work->vx;
        summon->place.vy = odin_lance_summon_matrix.t[1] + odin_lance_rider_work->vy;
        summon->place.vz = odin_lance_summon_matrix.t[2] + odin_lance_rider_work->vz;
        task->frame++;
    }
}
