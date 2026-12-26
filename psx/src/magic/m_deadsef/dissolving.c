/* Taking the body apart: every face gets a middle, its corners round that, and a time to come off, and then flies on its own. */
#include "dead_sephiroth.h"

#define WHITENING_FRAMES 40
#define FLYING_FRAMES 20
#define DISSOLVING_FRAMES 510

/*
 * @routine m_deadsef 801B1FD0 CutDeadSephirothPart
 * WHAT IT DOES: Takes one part's model apart into faces.
 * HOW: Goes through the model's four lists: textured triangles, textured quads, shaded triangles and shaded quads. The corners go through the
 *      matrix that is set. A face's middle is the mean of its corners, and each corner is kept as the way from there.
 * Entry: the model, the number of the first face. Exit: the number after the last face.
 */
s32 CutDeadSephirothPart(s32 *model, s32 n)
{
    u8 *points;
    s16 *face;
    s32 count;
    s32 i;
    s32 j;

    points = (u8 *)(model + 1);
    face = (s16 *)(points + *model);
    count = *face;
    face += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            RotTrans((SVECTOR *)(points + face[j]), &dead_sephiroth_cut_work->corners[j], &dead_sephiroth_cut_work->flag);
        }
        dead_sephiroth_face_middles[n].vx = (dead_sephiroth_cut_work->corners[0].vx + dead_sephiroth_cut_work->corners[1].vx + dead_sephiroth_cut_work->corners[2].vx) / 3;
        dead_sephiroth_face_middles[n].vy = (dead_sephiroth_cut_work->corners[0].vy + dead_sephiroth_cut_work->corners[1].vy + dead_sephiroth_cut_work->corners[2].vy) / 3;
        dead_sephiroth_face_middles[n].vz = (dead_sephiroth_cut_work->corners[0].vz + dead_sephiroth_cut_work->corners[1].vz + dead_sephiroth_cut_work->corners[2].vz) / 3;
        for (j = 0; j < 3; j++) {
            dead_sephiroth_faces[n][j].vx = dead_sephiroth_cut_work->corners[j].vx - dead_sephiroth_face_middles[n].vx;
            dead_sephiroth_faces[n][j].vy = dead_sephiroth_cut_work->corners[j].vy - dead_sephiroth_face_middles[n].vy;
            dead_sephiroth_faces[n][j].vz = dead_sephiroth_cut_work->corners[j].vz - dead_sephiroth_face_middles[n].vz;
        }
        face += 8;
        n++;
    }
    count = *face;
    face += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 4; j++) {
            RotTrans((SVECTOR *)(points + face[j]), &dead_sephiroth_cut_work->corners[j], &dead_sephiroth_cut_work->flag);
        }
        dead_sephiroth_face_middles[n].vx = (dead_sephiroth_cut_work->corners[0].vx + dead_sephiroth_cut_work->corners[1].vx + dead_sephiroth_cut_work->corners[2].vx + dead_sephiroth_cut_work->corners[3].vx) / 4;
        dead_sephiroth_face_middles[n].vy = (dead_sephiroth_cut_work->corners[0].vy + dead_sephiroth_cut_work->corners[1].vy + dead_sephiroth_cut_work->corners[2].vy + dead_sephiroth_cut_work->corners[3].vy) / 4;
        dead_sephiroth_face_middles[n].vz = (dead_sephiroth_cut_work->corners[0].vz + dead_sephiroth_cut_work->corners[1].vz + dead_sephiroth_cut_work->corners[2].vz + dead_sephiroth_cut_work->corners[3].vz) / 4;
        for (j = 0; j < 4; j++) {
            dead_sephiroth_faces[n][j].vx = dead_sephiroth_cut_work->corners[j].vx - dead_sephiroth_face_middles[n].vx;
            dead_sephiroth_faces[n][j].vy = dead_sephiroth_cut_work->corners[j].vy - dead_sephiroth_face_middles[n].vy;
            dead_sephiroth_faces[n][j].vz = dead_sephiroth_cut_work->corners[j].vz - dead_sephiroth_face_middles[n].vz;
        }
        face += 10;
        n++;
    }
    count = *face;
    face += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            RotTrans((SVECTOR *)(points + face[j]), &dead_sephiroth_cut_work->corners[j], &dead_sephiroth_cut_work->flag);
        }
        dead_sephiroth_face_middles[n].vx = (dead_sephiroth_cut_work->corners[0].vx + dead_sephiroth_cut_work->corners[1].vx + dead_sephiroth_cut_work->corners[2].vx) / 3;
        dead_sephiroth_face_middles[n].vy = (dead_sephiroth_cut_work->corners[0].vy + dead_sephiroth_cut_work->corners[1].vy + dead_sephiroth_cut_work->corners[2].vy) / 3;
        dead_sephiroth_face_middles[n].vz = (dead_sephiroth_cut_work->corners[0].vz + dead_sephiroth_cut_work->corners[1].vz + dead_sephiroth_cut_work->corners[2].vz) / 3;
        for (j = 0; j < 3; j++) {
            dead_sephiroth_faces[n][j].vx = dead_sephiroth_cut_work->corners[j].vx - dead_sephiroth_face_middles[n].vx;
            dead_sephiroth_faces[n][j].vy = dead_sephiroth_cut_work->corners[j].vy - dead_sephiroth_face_middles[n].vy;
            dead_sephiroth_faces[n][j].vz = dead_sephiroth_cut_work->corners[j].vz - dead_sephiroth_face_middles[n].vz;
        }
        face += 10;
        n++;
    }
    count = *face;
    face += 2;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 4; j++) {
            RotTrans((SVECTOR *)(points + face[j]), &dead_sephiroth_cut_work->corners[j], &dead_sephiroth_cut_work->flag);
        }
        dead_sephiroth_face_middles[n].vx = (dead_sephiroth_cut_work->corners[0].vx + dead_sephiroth_cut_work->corners[1].vx + dead_sephiroth_cut_work->corners[2].vx + dead_sephiroth_cut_work->corners[3].vx) / 4;
        dead_sephiroth_face_middles[n].vy = (dead_sephiroth_cut_work->corners[0].vy + dead_sephiroth_cut_work->corners[1].vy + dead_sephiroth_cut_work->corners[2].vy + dead_sephiroth_cut_work->corners[3].vy) / 4;
        dead_sephiroth_face_middles[n].vz = (dead_sephiroth_cut_work->corners[0].vz + dead_sephiroth_cut_work->corners[1].vz + dead_sephiroth_cut_work->corners[2].vz + dead_sephiroth_cut_work->corners[3].vz) / 4;
        for (j = 0; j < 4; j++) {
            dead_sephiroth_faces[n][j].vx = dead_sephiroth_cut_work->corners[j].vx - dead_sephiroth_face_middles[n].vx;
            dead_sephiroth_faces[n][j].vy = dead_sephiroth_cut_work->corners[j].vy - dead_sephiroth_face_middles[n].vy;
            dead_sephiroth_faces[n][j].vz = dead_sephiroth_cut_work->corners[j].vz - dead_sephiroth_face_middles[n].vz;
        }
        face += 12;
        n++;
    }
    return n;
}

/*
 * @routine m_deadsef 801B2748 CutDeadSephiroth
 * WHAT IT DOES: Takes the whole body apart as it stands.
 * HOW: Goes through all parts that have a model. The greater the z of a face's middle, the later it comes off, within about 450 frames and with a
 *      little chance in it. Its first speed along z is 0 to -4.
 * Entry: nothing. Exit: the tables of the faces.
 */
void CutDeadSephiroth(void)
{
    MATRIX matrix;
    SephirothActor *actor;
    s32 n;
    s32 i;
    s32 chance;

    actor = &battleModels[SEPHIROTH];
    n = 0;
    for (i = 0; i < actor->partCount; i++) {
        if (actor->models[i]) {
            MakeMatrixRelative(&battle_camera_matrix, &actor->parts[i].matrix, &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            n = CutDeadSephirothPart(actor->models[i], n);
        }
    }
    for (i = 0; i < FACES; i++) {
        chance = RANDOM_BETWEEN(3700, 3900);
        dead_sephiroth_face_moves[i].start = (dead_sephiroth_face_middles[i].vz + chance) * 450 / 3700;
        dead_sephiroth_face_moves[i].step = -(rand() % 5);
        dead_sephiroth_face_whiteness[i] = 0;
    }
}

/*
 * @routine m_deadsef 801B2908 MoveDeadSephirothFaces
 * WHAT IT DOES: Moves all faces that have come off by one frame.
 * HOW: For 40 frames a face goes white, floats along z with a speed that goes towards -80, and shrinks by a sixteenth in each frame while
 *      its first and third corners part along z. Then it shoots away by -500 in each of 20 frames, and after that it has no size any more.
 *      The turn round the body's middle that each face goes through is always zero.
 * Entry: the frame. Exit: the tables of the faces.
 */
void MoveDeadSephirothFaces(s32 frame)
{
    s32 n;
    s32 i;
    s32 j;

    dead_sephiroth_move_work->turn.vx = dead_sephiroth_move_work->turn.vy = 0;
    dead_sephiroth_move_work->turn.vz = 0;
    RotMatrixYXZ(&dead_sephiroth_move_work->turn, &dead_sephiroth_move_work->matrix);
    dead_sephiroth_move_work->scale.vx = dead_sephiroth_move_work->scale.vy = 0x1000;
    dead_sephiroth_move_work->scale.vz = 0x1000;
    ScaleMatrix(&dead_sephiroth_move_work->matrix, &dead_sephiroth_move_work->scale);
    for (i = 0; i < FACES; i++) {
        n = frame - dead_sephiroth_face_moves[i].start;
        if (n >= 0) {
            if (n < WHITENING_FRAMES) {
                dead_sephiroth_face_moves[i].step = (dead_sephiroth_face_moves[i].step * 15 >> 4) - 5;
                dead_sephiroth_face_middles[i].vz += dead_sephiroth_face_moves[i].step;
                dead_sephiroth_move_work->turn.vx = dead_sephiroth_face_middles[i].vx - dead_sephiroth_middle.vx;
                dead_sephiroth_move_work->turn.vy = dead_sephiroth_face_middles[i].vy - dead_sephiroth_middle.vy;
                ApplyMatrixSV(&dead_sephiroth_move_work->matrix, &dead_sephiroth_move_work->turn, &dead_sephiroth_move_work->turn);
                dead_sephiroth_face_middles[i].vx = dead_sephiroth_move_work->turn.vx + dead_sephiroth_middle.vx;
                dead_sephiroth_face_middles[i].vy = dead_sephiroth_move_work->turn.vy + dead_sephiroth_middle.vy;
                for (j = 0; j < 4; j++) {
                    dead_sephiroth_faces[i][j].vx = dead_sephiroth_faces[i][j].vx * 15 >> 4;
                    dead_sephiroth_faces[i][j].vy = dead_sephiroth_faces[i][j].vy * 15 >> 4;
                }
                dead_sephiroth_faces[i][0].vz += 20;
                dead_sephiroth_faces[i][2].vz -= 20;
                dead_sephiroth_face_whiteness[i] = (n << 12) / WHITENING_FRAMES;
            } else {
                n -= WHITENING_FRAMES;
                if (n < FLYING_FRAMES) {
                    dead_sephiroth_face_middles[i].vz -= 500;
                } else if (n == FLYING_FRAMES) {
                    for (j = 0; j < 4; j++) {
                        dead_sephiroth_faces[i][j].vx = dead_sephiroth_faces[i][j].vy = dead_sephiroth_faces[i][j].vz = 0;
                    }
                }
            }
        }
    }
}

/*
 * @routine m_deadsef 801B2C30 DissolveDeadSephirothTask
 * WHAT IT DOES: Draws the body while its faces fly away.
 * HOW: Moves the faces, then draws part after part from the tables, with white as the far colour. All of it drifts by -30 along z in each
 *      frame, and the middle of the rays with it. It ends after 510 frames.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void DissolveDeadSephirothTask(void)
{
    SVECTOR *corners;
    SVECTOR *middles;
    s16 *whitening;
    MovingEffectTask *task;
    SephirothActor *actor;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        MoveDeadSephirothFaces(task->frame);
    }
    corners = dead_sephiroth_faces[0];
    middles = dead_sephiroth_face_middles;
    whitening = dead_sephiroth_face_whiteness;
    actor = &battleModels[SEPHIROTH];
    CompMatrix(&battle_camera_matrix, &dead_sephiroth_body_matrix, dead_sephiroth_body_view);
    SetRotMatrix(dead_sephiroth_body_view);
    SetTransMatrix(dead_sephiroth_body_view);
    SetFarColor(255, 255, 255);
    for (i = 0; i < actor->partCount; i++) {
        dead_sephiroth_part_request.model = actor->models[i];
        if (dead_sephiroth_part_request.model) {
            battle_packet_pointer = DrawDeadSephirothPart(&dead_sephiroth_part_request, battle_frame->depths, 12, battle_packet_pointer, &corners, &middles, &whitening);
        }
    }
    if (!battle_paused) {
        dead_sephiroth_body_matrix.t[2] -= 30;
        dead_sephiroth_light_place.vz -= 30;
        task->frame++;
        if (task->frame >= DISSOLVING_FRAMES) {
            task->state = -1;
        }
    }
}
