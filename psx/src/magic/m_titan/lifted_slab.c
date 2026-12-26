/* The slab of ground that Titan lifts, with the enemies on it, and throws over. */
#include "titan.h"

#define LIFT_FRAMES 10
#define HOLD_FRAMES 20
#define THROW_FRAMES 35
#define WHOLE_FRAMES 65                 /* the three together */
#define BURST_FRAMES 15
#define LIFTED_TILT 176

/*
 * @routine m_titan 801B3E80 TiltTitanTargets
 * WHAT IT DOES: Puts the enemies on the tilted slab.
 * HOW: An enemy's own place is brought into the scene's space and seen from the slab's hinge. While it still lies on the slab it is turned with it
 *      and brought back. How far it has slid is added to its way along z first. Every lifted enemy is tilted with the slab.
 * Entry: the slab's angles, how far the enemies have slid, in steps of 100. Exit: the places and turns of the lifted enemies.
 */
void TiltTitanTargets(SVECTOR *angles, s32 slid)
{
    MATRIX *inverse;
    MATRIX *tilt;
    SVECTOR *place;
    s32 i;

    inverse = (MATRIX *)0x1F800300;
    tilt = inverse + 1;
    place = (SVECTOR *)(tilt + 1);
    TransposeMatrix(&titan_scene_matrix, inverse);
    RotMatrixYXZ(angles, tilt);
    for (i = FIRST_ENEMY; i < ACTOR_COUNT; i++) {
        if (titan_lifted & 1 << i) {
            place->vx = titan_actor_places[i].vx - titan_scene_matrix.t[0];
            place->vy = titan_actor_places[i].vy - titan_scene_matrix.t[1];
            place->vz = titan_actor_places[i].vz - titan_scene_matrix.t[2];
            ApplyMatrixSV(inverse, place, place);
            place->vz += slid * 100 - SLAB_HINGE;
            if (place->vz < 0) {
                ApplyMatrixSV(tilt, place, place);
                place->vz += SLAB_HINGE;
                ApplyMatrixSV(&titan_scene_matrix, place, place);
                actor_stands[i].place.vx = place->vx + titan_scene_matrix.t[0];
                actor_stands[i].place.vy = place->vy + titan_scene_matrix.t[1];
                actor_stands[i].place.vz = place->vz + titan_scene_matrix.t[2];
            }
            actor_stands[i].turn.vx = angles->vx;
        }
    }
}

/*
 * @routine m_titan 801B4244 LiftTitanSlabTask
 * WHAT IT DOES: Lifts the slab, holds it, throws it over and lets it burst.
 * HOW: The tilt grows to 176 in ten frames, stays for 20 and then grows with the square of the time for 35; the enemies go with it, one frame ahead
 *      of the slab. Dust rises at the beginning and smoke is blown out when the slab is down. It is drawn whole for 65 frames, and then for 15 as
 *      loose pieces that turn, move slower and slower, and fade. The pit is drawn all the time and fades with them. Two clods fall off the slab
 *      in every frame but the last while it is whole.
 * Entry: nothing; the running task holds the slab's hinge in the scene and counts the frames. Exit: the packet pointer moves on.
 */
void LiftTitanSlabTask(void)
{
    MovingEffectTask *task;
    ClodTask *part;
    MATRIX *matrix;
    MATRIX *view;
    VECTOR *place;
    s32 *flag;
    SVECTOR *corners;
    s32 frame;
    s32 i;

    matrix = (MATRIX *)0x1F800000;
    view = matrix + 1;
    place = (VECTOR *)(view + 1);
    flag = (s32 *)(place + 1);
    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < LIFT_FRAMES) {
        if (!frame) {
            part = (ClodTask *)&effect_tasks[StartEffectTask(RaiseTitanSlabDustTask)];
            part->place = task->place;
        }
        titan_slab_angles.vx = -((frame + 1) * LIFTED_TILT / LIFT_FRAMES);
        TiltTitanTargets(&titan_slab_angles, 0);
        titan_slab_angles.vx = -(frame * LIFTED_TILT / LIFT_FRAMES);
    } else {
        frame -= LIFT_FRAMES;
        if (frame < HOLD_FRAMES) {
            titan_slab_angles.vx = -LIFTED_TILT;
            TiltTitanTargets(&titan_slab_angles, 0);
        } else {
            frame -= HOLD_FRAMES;
            if (frame < THROW_FRAMES) {
                titan_slab_angles.vx = -((frame + 1) * (frame + 1) * 3 / 2 + LIFTED_TILT);
                TiltTitanTargets(&titan_slab_angles, frame);
                titan_slab_angles.vx = -(frame * frame * 3 / 2 + LIFTED_TILT);
            } else {
                frame -= THROW_FRAMES;
                if (!frame) {
                    part = (ClodTask *)&effect_tasks[StartEffectTask(BlowTitanSmokeTask)];
                    part->place = task->place;
                }
            }
        }
    }
    RotMatrix(&titan_slab_angles, matrix);
    titan_pit_matrix.t[0] = matrix->t[0] = task->place.vx;
    titan_pit_matrix.t[1] = matrix->t[1] = task->place.vy;
    titan_pit_matrix.t[2] = matrix->t[2] = task->place.vz;
    CompMatrix(&titan_scene_matrix, matrix, matrix);
    CompMatrix(&battle_camera_matrix, matrix, view);
    frame = task->frame;
    if (frame < WHOLE_FRAMES) {
        SetRotMatrix(view);
        SetTransMatrix(view);
        battle_packet_pointer = DrawEffectModel(&titan_slab_request, &battle_frame->depths[16], 12, battle_packet_pointer);
        titan_pit_request.fade = 0;
    } else {
        frame -= WHOLE_FRAMES;
        if (frame < BURST_FRAMES) {
            SetFarColor(0, 0, 0);
            battle_packet_pointer = DrawTitanSlabPieces(&titan_slab_request, battle_frame->depths, 12, battle_packet_pointer, view, titan_slab_pieces);
            titan_pit_request.fade = (frame << 12) / BURST_FRAMES;
        } else {
            task->state = -1;
        }
    }
    CompMatrix(&titan_scene_matrix, &titan_pit_matrix, view);
    CompMatrix(&battle_camera_matrix, view, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    battle_packet_pointer = DrawEffectModel(&titan_pit_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer);
    ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH], 64);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < WHOLE_FRAMES - 1) {
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            corners = titan_slab_corners;
            for (i = 0; i < 2; i++) {
                part = (ClodTask *)&effect_tasks[StartEffectTask(DrawTitanClodTask)];
                RotTrans(corners + rand() % SLAB_CORNERS, place, flag);
                part->place.vx = place->vx;
                part->place.vy = place->vy;
                part->place.vz = place->vz;
                part->step.vx = 0;
                part->step.vy = 0;
                part->step.vz = 0;
                part->turnX = rand();
                part->turnY = rand();
                part->turnZ = rand();
                part->turnStepX = rand() & 0xF;
                part->turnStepY = rand() & 0xF;
                part->turnStepZ = rand() & 0xF;
                part->size = rand() % 0xC00 + 0x400;
            }
        } else {
            frame -= WHOLE_FRAMES - 1;
            if (frame < BURST_FRAMES) {
                for (i = 0; i < SLAB_PIECES; i++) {
                    titan_slab_pieces[i].place.vx += titan_slab_pieces[i].step.vx;
                    titan_slab_pieces[i].place.vy += titan_slab_pieces[i].step.vy;
                    titan_slab_pieces[i].place.vz += titan_slab_pieces[i].step.vz;
                    titan_slab_pieces[i].step.vx = titan_slab_pieces[i].step.vx * 15 >> 4;
                    titan_slab_pieces[i].step.vy = titan_slab_pieces[i].step.vy * 15 >> 4;
                    titan_slab_pieces[i].step.vz = titan_slab_pieces[i].step.vz * 15 >> 4;
                    titan_slab_pieces[i].turn.vx += titan_slab_pieces[i].turnStep.vx;
                    titan_slab_pieces[i].turn.vy += titan_slab_pieces[i].turnStep.vy;
                    titan_slab_pieces[i].turn.vz += titan_slab_pieces[i].turnStep.vz;
                    titan_slab_pieces[i].fade += 273;
                }
            }
        }
        task->frame++;
    }
}
