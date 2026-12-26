/* The ground that Titan breaks through: it bulges, and then flies apart. */
#include "titan.h"

#define BULGE_FRAMES 10
#define WHOLE_FRAMES 15
#define BROKEN_FRAMES 60

/*
 * @routine m_titan 801B3358 BreakTitanGroundTask
 * WHAT IT DOES: Breaks the ground where Titan comes up.
 * HOW: For ten frames the ground's corners move from the flat ground to the bulge, slower and slower. The ground is drawn whole for 15 frames and
 *      then as loose pieces for 60, with the hollow under them. Every fourth piece comes loose in each of the first four of these. A loose piece
 *      moves, turns, falls 50 faster in each frame and fades. Dust rises meanwhile.
 * Entry: nothing; the running task counts the frames and holds how flat the ground still is. Exit: the packet pointer moves on.
 */
void BreakTitanGroundTask(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    SVECTOR *corners;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)0x1F800000;
    if (!task->frame) {
        for (i = 0; i < GROUND_CORNERS; i++) {
            titan_flat_corners[i] = titan_ground_corners[i];
        }
        task->step.vx = 0x1000;
        task->step.vy = 0x500;
    }
    CompMatrix(&titan_scene_matrix, &titan_ground_matrix, matrix);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    frame = task->frame;
    if (frame < WHOLE_FRAMES) {
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        battle_packet_pointer = DrawEffectModel(&titan_ground_request, battle_frame->depths, 12, battle_packet_pointer);
    } else {
        frame -= WHOLE_FRAMES;
        if (frame < BROKEN_FRAMES) {
            SetFarColor(0, 0, 0);
            battle_packet_pointer = DrawTitanGroundPieces(&titan_ground_request, battle_frame->depths, 12, battle_packet_pointer, matrix, titan_ground_pieces);
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            battle_packet_pointer = DrawEffectModel(&titan_hollow_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer);
            ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH], 64);
        } else {
            task->state = -1;
            return;
        }
    }
    if (!battle_paused) {
        frame = task->frame;
        if (frame < BULGE_FRAMES) {
            task->step.vx -= task->step.vy;
            task->step.vy -= 148;
            corners = titan_ground_corners;
            for (i = 0; i < GROUND_CORNERS; i++) {
                LoadAverageShort12(&titan_flat_corners[i], &titan_bulge_corners[i], task->step.vx, 0x1000 - task->step.vx, &corners[i]);
            }
        } else {
            frame -= BULGE_FRAMES;
            if (frame < 5) {
            } else {
                frame -= 5;
                if (frame < 41) {
                    RaiseTitanDust();
                }
                if (frame < 4) {
                    for (i = frame; i < GROUND_PIECES; i += 4) {
                        titan_ground_pieces[i].fade = 99;
                    }
                }
                for (i = 0; i < GROUND_PIECES; i++) {
                    if (titan_ground_pieces[i].fade) {
                        titan_ground_pieces[i].place.vx += titan_ground_pieces[i].step.vx;
                        titan_ground_pieces[i].place.vy += titan_ground_pieces[i].step.vy;
                        titan_ground_pieces[i].place.vz += titan_ground_pieces[i].step.vz;
                        titan_ground_pieces[i].step.vy += 50;
                        titan_ground_pieces[i].turn.vx += titan_ground_pieces[i].turnStep.vx;
                        titan_ground_pieces[i].turn.vy += titan_ground_pieces[i].turnStep.vy;
                        titan_ground_pieces[i].turn.vz += titan_ground_pieces[i].turnStep.vz;
                        if (titan_ground_pieces[i].fade < 0x1000) {
                            titan_ground_pieces[i].fade += 99;
                        }
                    }
                }
            }
        }
        task->frame++;
    }
}
