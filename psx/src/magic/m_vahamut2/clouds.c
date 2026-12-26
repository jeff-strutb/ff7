/* The clouds of the summon Neo Bahamut: the dark sky it calls up, the clouds that part, the lines of light that come through, and the sea of clouds
 * high above it all. */
#include "neo_bahamut.h"

#define CLOUD_FRAMES 85
#define CLOUDS_HIDDEN 0                 /* frames before they begin to show */
#define CLOUD_LIST 0x440                /* the parting clouds are sorted in lists of their own; the first 0x40 entries are for the inner pair */
#define OUTER_CLOUDS 0x40
#define SEA_FRAMES 260

extern ModelDrawRequest first_clouds_request;
extern MATRIX first_clouds_matrix;
extern ScaledWork *first_clouds_work;
extern ModelDrawRequest left_clouds_request;
extern ModelDrawRequest right_clouds_request;
extern s32 cloud_tile_side;
extern TILE cloud_tiles[2];
extern ModelWork *parting_clouds_work;
extern ModelDrawRequest sky_mask_request;
extern MATRIX sky_mask_matrix;
extern ModelDrawRequest light_line_request;
extern ScaledWork *neo_bahamut_light_line_work;
extern ModelDrawRequest cloud_sea_request;
extern ModelDrawRequest cloud_sea_sun_request;
extern MATRIX cloud_sea_sun_matrix;
extern ModelWork *cloud_sea_work;
extern u32 cloud_order_lists[2][CLOUD_LIST];
extern MATRIX cloud_sea_matrix;

/*
 * @routine m_vahamut2 801B3E50 RunNeoBahamutFirstClouds
 * WHAT IT DOES: Draws the clouds that hang still in the sky before they part.
 * HOW: They stand for 15 frames and fade out in 30.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunNeoBahamutFirstClouds(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 15) {
        first_clouds_request.fade = 0;
    } else {
        frame -= 15;
        if (frame < 30) {
            done = (frame << 12) / 30;
            first_clouds_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    CompMatrix(&neo_bahamut_view, &first_clouds_matrix, &first_clouds_work->matrix);
    SetRotMatrix(&first_clouds_work->matrix);
    SetTransMatrix(&first_clouds_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&first_clouds_request, &battle_frame->depths[FARTHEST_DEPTH - 2], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut2 801B3F90 RunNeoBahamutPartingClouds
 * WHAT IT DOES: Draws the clouds that part.
 * HOW: Two pairs of models, each pair on both sides of the middle. They come out of the dark in 30 frames, go away from each other for 85 and turn
 *      in opposite ways, the inner pair faster. They are sorted in an order list of their own, which is then put into the battle's as a whole, with a
 *      coloured area behind it. From frame 15 on the area is as wide as the screen.
 * Entry: nothing; the running task holds the place and the size of the outer pair (valueD). Exit: the packet pointer moves on.
 */
void RunNeoBahamutPartingClouds(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < CLOUDS_HIDDEN) {
        left_clouds_request.fade = 0x1000;
    } else {
        frame -= CLOUDS_HIDDEN;
        if (frame < 30) {
            done = (frame << 12) / 30;
            left_clouds_request.fade = 0x1000 - done;
        } else {
            frame -= 30;
            if (frame < 55) {
                left_clouds_request.fade = 0;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    frame = task->frame;
    if (frame < CLOUDS_HIDDEN) {
        right_clouds_request.fade = 0x1000;
    } else {
        frame -= CLOUDS_HIDDEN;
        if (frame < 30) {
            done = (frame << 12) / 30;
            right_clouds_request.fade = 0x1000 - done;
        } else {
            right_clouds_request.fade = 0;
        }
    }
    if (task->frame == 15) {
        cloud_tiles[0].x0 = cloud_tiles[1].x0 = 0;
        cloud_tiles[0].w = cloud_tiles[1].w = 320;
    }
    done = (task->frame << 12) / CLOUD_FRAMES;
    done = EaseNeoBahamutValue(done, 448);
    task->place.vx = (done * 20400 >> 12) + 9600;
    ClearOTagR(cloud_order_lists[cloud_tile_side], CLOUD_LIST);
    SetFarColor(0, 0, 0);
    parting_clouds_work->turn.vx = parting_clouds_work->turn.vy = 0;
    parting_clouds_work->turn.vz = task->frame * 24;
    RotMatrixYXZ(&parting_clouds_work->turn, &parting_clouds_work->matrix);
    parting_clouds_work->matrix.t[0] = task->place.vx;
    parting_clouds_work->matrix.t[1] = task->place.vy;
    parting_clouds_work->matrix.t[2] = task->place.vz;
    parting_clouds_work->scale.vx = parting_clouds_work->scale.vy = parting_clouds_work->scale.vz = task->valueD;
    ScaleMatrix(&parting_clouds_work->matrix, &parting_clouds_work->scale);
    CompMatrix(&neo_bahamut_view, &parting_clouds_work->matrix, &parting_clouds_work->matrix);
    SetRotMatrix(&parting_clouds_work->matrix);
    SetTransMatrix(&parting_clouds_work->matrix);
    battle_packet_pointer = DrawEffectModel(&left_clouds_request, &cloud_order_lists[cloud_tile_side][OUTER_CLOUDS], 10, battle_packet_pointer);
    parting_clouds_work->turn.vz = -parting_clouds_work->turn.vz;
    RotMatrixYXZ(&parting_clouds_work->turn, &parting_clouds_work->matrix);
    parting_clouds_work->matrix.t[0] = -task->place.vx;
    parting_clouds_work->matrix.t[1] = task->place.vy;
    parting_clouds_work->matrix.t[2] = task->place.vz;
    parting_clouds_work->scale.vx = parting_clouds_work->scale.vy = parting_clouds_work->scale.vz = task->valueD;
    ScaleMatrix(&parting_clouds_work->matrix, &parting_clouds_work->scale);
    CompMatrix(&neo_bahamut_view, &parting_clouds_work->matrix, &parting_clouds_work->matrix);
    SetRotMatrix(&parting_clouds_work->matrix);
    SetTransMatrix(&parting_clouds_work->matrix);
    battle_packet_pointer = DrawEffectModel(&left_clouds_request, &cloud_order_lists[cloud_tile_side][OUTER_CLOUDS], 10, battle_packet_pointer);
    parting_clouds_work->turn.vz = task->frame * 64;
    RotMatrixYXZ(&parting_clouds_work->turn, &parting_clouds_work->matrix);
    parting_clouds_work->matrix.t[0] = task->place.vx;
    parting_clouds_work->matrix.t[1] = task->place.vy;
    parting_clouds_work->matrix.t[2] = task->place.vz;
    parting_clouds_work->scale.vx = parting_clouds_work->scale.vy = parting_clouds_work->scale.vz = 0x2000;
    ScaleMatrix(&parting_clouds_work->matrix, &parting_clouds_work->scale);
    CompMatrix(&neo_bahamut_view, &parting_clouds_work->matrix, &parting_clouds_work->matrix);
    SetRotMatrix(&parting_clouds_work->matrix);
    SetTransMatrix(&parting_clouds_work->matrix);
    battle_packet_pointer = DrawEffectModel(&right_clouds_request, cloud_order_lists[cloud_tile_side], 10, battle_packet_pointer);
    parting_clouds_work->turn.vz = -parting_clouds_work->turn.vz;
    RotMatrixYXZ(&parting_clouds_work->turn, &parting_clouds_work->matrix);
    parting_clouds_work->matrix.t[0] = -task->place.vx;
    parting_clouds_work->matrix.t[1] = task->place.vy;
    parting_clouds_work->matrix.t[2] = task->place.vz;
    parting_clouds_work->scale.vx = parting_clouds_work->scale.vy = parting_clouds_work->scale.vz = 0x2000;
    ScaleMatrix(&parting_clouds_work->matrix, &parting_clouds_work->scale);
    CompMatrix(&neo_bahamut_view, &parting_clouds_work->matrix, &parting_clouds_work->matrix);
    SetRotMatrix(&parting_clouds_work->matrix);
    SetTransMatrix(&parting_clouds_work->matrix);
    battle_packet_pointer = DrawEffectModel(&right_clouds_request, cloud_order_lists[cloud_tile_side], 10, battle_packet_pointer);
    AddPrims(&battle_frame->depths[FARTHEST_DEPTH - 1], &cloud_order_lists[cloud_tile_side][CLOUD_LIST - 1], cloud_order_lists[cloud_tile_side]);
    AddPrim(&battle_frame->depths[FARTHEST_DEPTH], &cloud_tiles[cloud_tile_side]);
    cloud_tile_side ^= 1;
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut2 801B4570 RunNeoBahamutSkyMask
 * WHAT IT DOES: Draws the dark cover in front of the camera that leaves only the opening between the clouds free.
 * HOW: A model right in front of the camera, before everything else, with another way to blend. It stands for ten frames, then grows for 90 and
 *      goes down, so that the opening gets wider.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunNeoBahamutSkyMask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        sky_mask_matrix.m[0][0] = sky_mask_matrix.m[2][1] = 0xF00;
        sky_mask_matrix.m[1][2] = -2000;
    } else {
        frame -= 10;
        if (frame < 90) {
            done = (frame << 12) / 90;
            sky_mask_matrix.m[0][0] = sky_mask_matrix.m[2][1] = (done * 0x780 >> 12) + 0xF00;
            sky_mask_matrix.m[1][2] = -((done * 1000 >> 12) + 2000);
        } else {
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(&sky_mask_matrix);
    SetTransMatrix(&sky_mask_matrix);
    ChangeTexturePage(&battle_frame->behind, 0x20);
    battle_packet_pointer = DrawEffectModel(&sky_mask_request, &battle_frame->behind, 0, battle_packet_pointer);
    ChangeTexturePage(&battle_frame->behind, 0x40);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut2 801B4708 RunNeoBahamutLightLine
 * WHAT IT DOES: Draws one line of light between the clouds.
 * HOW: It comes out of the dark in ten frames, stands for five and fades out in ten. It is gone at the latest 70 frames after the first line.
 * Entry: nothing; the running task holds the place, the turn (step), the length (valueD) and the frame it began in (state).
 * Exit: the packet pointer moves on.
 */
void RunNeoBahamutLightLine(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        done = (frame << 12) / 10;
        light_line_request.fade = 0x1000 - done;
    } else {
        frame -= 10;
        if (frame < 5) {
            light_line_request.fade = 0;
        } else {
            frame -= 5;
            if (frame < 10) {
                done = (frame << 12) / 10;
                light_line_request.fade = done;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    RotMatrixYXZ(&task->step, &neo_bahamut_light_line_work->matrix);
    neo_bahamut_light_line_work->matrix.t[0] = task->place.vx;
    neo_bahamut_light_line_work->matrix.t[1] = task->place.vy;
    neo_bahamut_light_line_work->matrix.t[2] = task->place.vz;
    neo_bahamut_light_line_work->scale.vx = task->valueD;
    neo_bahamut_light_line_work->scale.vy = neo_bahamut_light_line_work->scale.vz = 0x2000;
    ScaleMatrix(&neo_bahamut_light_line_work->matrix, &neo_bahamut_light_line_work->scale);
    CompMatrix(&neo_bahamut_view, &neo_bahamut_light_line_work->matrix, &neo_bahamut_light_line_work->matrix);
    SetRotMatrix(&neo_bahamut_light_line_work->matrix);
    SetTransMatrix(&neo_bahamut_light_line_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&light_line_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame + task->state >= 70) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut2 801B48E8 StartNeoBahamutLightLines
 * WHAT IT DOES: Lets lines of light come through between the clouds for 30 frames.
 * HOW: Three in eight frames, on either side of the middle, and turned away from it.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartNeoBahamutLightLines(void)
{
    MovingEffectTask *task;
    MovingEffectTask *line;
    s32 due;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        due = (task->frame * 96 & 0xFF) + 96;
        while (due >= 256) {
            line = &effect_tasks[StartEffectTask(RunNeoBahamutLightLine)];
            line->state = task->frame;
            line->place.vx = rand() % 1000 + 5000;
            line->place.vy = SKY_LEVEL;
            line->place.vz = rand() % 20000 - 10000;
            line->step.vx = rand() % 64 + 64;
            if (rand() & 0x1000) {
                line->place.vx = -line->place.vx;
                line->step.vx = -line->step.vx;
            }
            line->step.vy = 0x400;
            line->step.vz = 0;
            line->valueD = rand() % 0x3000 + 0x5000;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut2 801B4AE4 RunNeoBahamutCloudSea
 * WHAT IT DOES: Draws the sea of clouds, and the sun over it, for 260 frames.
 * HOW: The clouds glide by slowly under the summon; in the last 42 frames they go three quarters of the way to the dark. The second model
 *      stands still behind them and is blended in another way.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunNeoBahamutCloudSea(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    if (!task->frame) {
        cloud_sea_work->turn.vx = 0;
        cloud_sea_work->turn.vy = 0x400;
        cloud_sea_work->turn.vz = 0;
        RotMatrixYXZ(&cloud_sea_work->turn, &cloud_sea_matrix);
        cloud_sea_matrix.t[0] = 1000;
        cloud_sea_matrix.t[1] = 5000;
        cloud_sea_matrix.t[2] = 0;
        cloud_sea_work->scale.vx = cloud_sea_work->scale.vy = cloud_sea_work->scale.vz = 0x3800;
        ScaleMatrix(&cloud_sea_matrix, &cloud_sea_work->scale);
    }
    frame = task->frame;
    if (frame < SEA_FRAMES - 42) {
        cloud_sea_request.fade = 0;
    } else {
        frame -= SEA_FRAMES - 42;
        if (frame < 42) {
            done = (frame << 12) / 42;
            cloud_sea_request.fade = done * 0xC00 >> 12;
        } else {
            frame -= 42;
            if (frame < 0) {
                done = 0x1000 - (frame << 12) / 42;
                cloud_sea_request.fade = done * 0xC00 >> 12;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    CompMatrix(&neo_bahamut_view, &cloud_sea_matrix, &cloud_sea_work->matrix);
    SetRotMatrix(&cloud_sea_work->matrix);
    SetTransMatrix(&cloud_sea_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&cloud_sea_request, &battle_frame->depths[FARTHEST_DEPTH - 1], 0, battle_packet_pointer);
    CompMatrix(&neo_bahamut_view, &cloud_sea_sun_matrix, &cloud_sea_work->matrix);
    SetRotMatrix(&cloud_sea_work->matrix);
    SetTransMatrix(&cloud_sea_work->matrix);
    ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH - 2], 0x20);
    battle_packet_pointer = DrawEffectModel(&cloud_sea_sun_request, &battle_frame->depths[FARTHEST_DEPTH - 2], 0, battle_packet_pointer);
    ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH - 2], 0x40);
    if (!battle_paused) {
        task->frame++;
        done = (task->frame << 12) / SEA_FRAMES;
        cloud_sea_matrix.t[0] = (done * -2000 >> 12) + 1000;
        cloud_sea_matrix.t[1] = 5000;
        cloud_sea_matrix.t[2] = 0;
    }
}
