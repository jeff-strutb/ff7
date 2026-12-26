/* The rock that rises under the summon Ramuh: its changing shape, and the stones and the dust it throws up. */
#include "ramuh.h"

#define STONES 3                        /* in each frame */
#define PUFFS 3

/*
 * @routine m_lamu 801B1C24 DrawRamuhStone
 * WHAT IT DOES: A task that draws and moves one stone.
 * HOW: Solid for eight frames, then half clear and fading for four. It flies straight and turns about all three axes.
 * Entry: nothing; the running task has the place, the turn, the size and how the first two change. Exit: nothing.
 */
void DrawRamuhStone(void)
{
    DebrisEffectTask *task;
    MATRIX *matrix;
    SVECTOR *turn;
    VECTOR *scale;
    s32 frame;

    task = (DebrisEffectTask *)&effect_tasks[current_effect_task];
    matrix = (MATRIX *)0x1F800000;
    turn = (SVECTOR *)(matrix + 1);
    scale = (VECTOR *)(turn + 1);
    frame = task->frame;
    if (frame < 8) {
        ramuh_stone_request.flags = DRAW_OWN_SHADE;
        ramuh_stone_request.fade = 0;
    } else {
        frame -= 8;
        if (frame < 4) {
            ramuh_stone_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
            ramuh_stone_request.fade = frame * 0x1000 / 4;
        } else {
            task->state = -1;
            return;
        }
    }
    turn->vx = task->turnX * 16;
    turn->vy = task->turnY * 16;
    turn->vz = task->turnZ * 16;
    RotMatrixYXZ(turn, matrix);
    scale->vx = scale->vy = scale->vz = task->size;
    ScaleMatrix(matrix, scale);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    CompMatrix(&ramuh_scene_matrix, matrix, matrix);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&ramuh_stone_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->turnX += task->turnStepX;
        task->turnY += task->turnStepY;
        task->turnZ += task->turnStepZ;
    }
}

/*
 * @routine m_lamu 801B1E2C DrawRamuhDust
 * WHAT IT DOES: A task that draws one puff of the dust around the rock.
 * HOW: One picture of its animation in each frame.
 * Entry: nothing; the running task has the place and the size. Exit: nothing.
 */
void DrawRamuhDust(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, task->valueE, -1000);
    ramuh_dust_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&ramuh_dust_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= ramuh_dust_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_lamu 801B1EEC PrepareRamuhRockSteps
 * WHAT IT DOES: Works out how the points of the rock move from one shape to the next.
 * HOW: The way of each point divided by the number of frames.
 * Entry: the points as they are, the shape they shall have, where the steps go, the number of frames. Exit: the steps.
 */
void PrepareRamuhRockSteps(SVECTOR *points, SVECTOR *shape, SVECTOR *steps, s32 frames)
{
    s32 i;

    for (i = 0; i < ROCK_POINTS; i++) {
        steps->vx = (shape->vx - points->vx) / frames;
        steps->vy = (shape->vy - points->vy) / frames;
        steps->vz = (shape->vz - points->vz) / frames;
        points++;
        shape++;
        steps++;
    }
}

/*
 * @routine m_lamu 801B1FF0 MoveRamuhRockPoints
 * WHAT IT DOES: Moves every point of the rock one step.
 * HOW: Adds the steps to the points.
 * Entry: the points, the steps. Exit: the points.
 */
void MoveRamuhRockPoints(SVECTOR *points, SVECTOR *steps)
{
    s32 i;

    for (i = 0; i < ROCK_POINTS; i++) {
        points->vx += steps->vx;
        points->vy += steps->vy;
        points->vz += steps->vz;
        points++;
        steps++;
    }
}

/*
 * @routine m_lamu 801B2050 RunRamuhRock
 * WHAT IT DOES: A task that draws the rock, changes its shape and throws up stones and dust around it.
 * HOW: The state counts stages, each with a number of frames in a table. At an even one the steps to the next shape are worked out, in the odd one
 *      after it the points move. As long as there are stages left, three stones fly from points of the rock in every frame, and three puffs of
 *      dust rise on a circle around it.
 * Entry: nothing; the running task has the stage. Exit: the tasks it starts.
 */
void RunRamuhRock(void)
{
    ShownEffectTask *task;
    DebrisEffectTask *made;
    MATRIX *matrix;
    SVECTOR *place;
    VECTOR *wide;
    SVECTOR *point;
    s32 flag;
    s32 i;
    s32 part;

    task = RUNNING_TASK;
    matrix = (MATRIX *)0x1F800000;
    place = (SVECTOR *)(matrix + 1);
    wide = (VECTOR *)(place + 1);
    CompMatrix(&ramuh_scene_matrix, &ramuh_rock_matrix, matrix);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&ramuh_rock_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        while (!task->frame) {
            if (task->state == ROCK_STAGES) {
                task->state = -1;
                return;
            }
            task->frame = ramuh_rock_stage_frames[task->state];
            if (task->frame && !(task->state & 1)) {
                PrepareRamuhRockSteps(ramuh_rock_points, ramuh_rock_shapes[task->state >> 1], ramuh_rock_steps, ramuh_rock_stage_frames[task->state]);
            }
            task->state++;
        }
        if ((task->state & 1) == 1) {
            MoveRamuhRockPoints(ramuh_rock_points, ramuh_rock_steps);
        }
        task->frame--;
        if (task->state < ROCK_STAGES) {
            for (i = 0; i < STONES; i++) {
                point = &ramuh_rock_points[rand() % ROCK_POINTS];
                made = (DebrisEffectTask *)&effect_tasks[StartEffectTask(DrawRamuhStone)];
                made->place.vx = point->vx;
                made->place.vy = point->vy;
                made->place.vz = point->vz;
                part = rand() % 256;
                made->step.vx = point->vx * part >> 12;
                made->step.vy = -(rand() % 100 + 200);
                made->step.vz = point->vz * part >> 12;
                made->turnStepX = (rand() & 0xF) - 8;
                made->turnStepY = (rand() & 0xF) - 8;
                made->turnStepZ = (rand() & 0xF) - 8;
                made->size = rand() % 0x1000 + 0x1000;
            }
            SetRotMatrix(&ramuh_scene_matrix);
            SetTransMatrix(&ramuh_scene_matrix);
            for (i = 0; i < PUFFS; i++) {
                made = (DebrisEffectTask *)&effect_tasks[StartEffectTask(DrawRamuhDust)];
                part = rand() & 0xFFF;
                place->vx = rsin(part) * 2500 >> 12;
                place->vy = 0;
                place->vz = rcos(part) * 2500 >> 12;
                RotTrans(place, wide, &flag);
                made->place.vx = wide->vx;
                made->place.vy = wide->vy;
                made->place.vz = wide->vz;
                made->size = rand() % 0x3000 + 0x1000;
            }
        }
    }
}
