/* The summon Typhon: the world is turned upside down. */
#include "typhon.h"

extern ModelDrawRequest typhon_sky_request;
extern MATRIX typhon_sky_matrix;
extern MATRIX *typhon_sky_view_matrix;
extern ModelWork *typhon_world_turn_work;
extern SVECTOR typhon_kept_place;

/*
 * @routine m_tupon 801B45C0 DrawTyphonSky
 * WHAT IT DOES: Draws the sky of the summon for 120 frames.
 * HOW: One large model behind everything, which turns slowly about the upright axis.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawTyphonSky(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&typhon_scene_view_matrix, &typhon_sky_matrix, typhon_sky_view_matrix);
    SetRotMatrix(typhon_sky_view_matrix);
    SetTransMatrix(typhon_sky_view_matrix);
    battle_packet_pointer = DrawEffectModel(&typhon_sky_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 120) {
            task->state = -1;
        } else {
            RotMatrixY(16, &typhon_sky_matrix);
        }
    }
}

/*
 * @routine m_tupon 801B46B4 TurnTyphonWorldOver
 * WHAT IT DOES: Turns the whole world over, so that the ground is above, and turns it back in the end.
 * HOW: It is the camera that turns, by half a turn in ten frames. For ten frames more it shakes, less and less, and then stays for 100. The two
 *      points the camera goes by are turned with it. Typhon is turned the other way and put where he was before, so that he alone stands upright;
 *      this is only done while his place hangs on the camera. The place he had is taken as it is: its distance from the camera's point is worked
 *      out too, but then not used.
 * Entry: nothing; the running task counts the frames. Exit: the camera's turn and points, Typhon's turn and place.
 */
void TurnTyphonWorldOver(void)
{
    s32 eased;
    s32 part;
    s32 i;
    s32 swing;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            typhon_kept_place = battleModels[SUMMON_ACTOR].place;
        }
        frame = task->frame;
        if (frame < 10) {
            part = (task->frame + 1 << 12) / 10;
            eased = 0x1000 - part;
            for (i = 0; i < 2; i++) {
                eased = rsin(eased / 4);
            }
            eased = 0x1000 - eased;
            part = eased * 0xA00 + part * 0x600 >> 12;
            battle_camera_matrix.turn.vx = PART_OF(part, 0x800);
        } else {
            frame -= 10;
            if (frame < 10) {
                part = 0x1000 - (frame << 12) / 15 - 5;
                swing = PART_OF(part, 32);
                battle_camera_matrix.turn.vx = (frame & 1 ? swing : -swing) + 0x800;
            } else {
                frame -= 10;
                if (frame < 100) {
                    battle_camera_matrix.turn.vx = 0x800;
                } else {
                    battle_camera_matrix.turn.vx = 0;
                    task->state = -1;
                }
            }
        }
    }
    if (battleModels[SUMMON_ACTOR].parent == &battle_camera_matrix.matrix) {
        battleModels[SUMMON_ACTOR].turn.vx = typhon_world_turn_work->turn.vx = -battle_camera_matrix.turn.vx;
        typhon_world_turn_work->turn.vy = typhon_world_turn_work->turn.vz = 0;
        RotMatrixYXZ(&typhon_world_turn_work->turn, &typhon_world_turn_work->matrix);
        SetRotMatrix(&typhon_world_turn_work->matrix);
        typhon_world_turn_work->turn.vx = typhon_kept_place.vx - camera_target.vx;
        typhon_world_turn_work->turn.vy = typhon_kept_place.vy - camera_target.vy;
        typhon_world_turn_work->turn.vz = typhon_kept_place.vz - camera_target.vz;
        ApplyRotMatrix(&typhon_kept_place, &typhon_world_turn_work->scale);
        battleModels[SUMMON_ACTOR].place.vx = camera_target.vx + typhon_world_turn_work->scale.vx;
        battleModels[SUMMON_ACTOR].place.vy = camera_target.vy + typhon_world_turn_work->scale.vy;
        battleModels[SUMMON_ACTOR].place.vz = camera_target.vz + typhon_world_turn_work->scale.vz;
    }
    RotMatrixYXZ(&battle_camera_matrix.turn, &typhon_world_turn_work->matrix);
    SetRotMatrix(&typhon_world_turn_work->matrix);
    ApplyRotMatrix(&camera_target, &typhon_world_turn_work->scale);
    camera_target.vx = typhon_world_turn_work->scale.vx;
    camera_target.vy = typhon_world_turn_work->scale.vy;
    camera_target.vz = typhon_world_turn_work->scale.vz;
    ApplyRotMatrix(&camera_eye, &typhon_world_turn_work->scale);
    camera_eye.vx = typhon_world_turn_work->scale.vx;
    camera_eye.vy = typhon_world_turn_work->scale.vy;
    camera_eye.vz = typhon_world_turn_work->scale.vz;
    if (!battle_paused) {
        task->frame++;
    }
}
