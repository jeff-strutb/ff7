/* The columns of light that rise from the summon Hades' cauldron. */
#include "hades.h"

#define COLUMN_TURN 0                   /* in a frame */

extern s32 column_model[];

/*
 * @routine m_hades 801B8150 RunHadesLightColumn
 * WHAT IT DOES: A task that draws one column of light, which grows upwards and fades.
 * HOW: The column stands in Hades' own space. It grows by a step that gets smaller, and goes a little to black from frame 8 on.
 * Entry: nothing; the running task holds the angle (stepY) and the height (valueC) with its step (stepC). Exit: the task
 *        ends after 14 frames, or at once when the summon is over.
 */
void RunHadesLightColumn(void)
{
    SVECTOR turn;
    MATRIX placed;
    VECTOR scale;
    ShownEffectTask *task;
    ModelDrawRequest *request;

    task = RUNNING_TASK;
    if (summon_over < 0) {
        task->state = -1;
        return;
    }
    turn.vx = 0;
    turn.vy = task->stepY;
    turn.vz = 0;
    RotMatrix(&turn, &placed);
    placed.t[0] = 0;
    placed.t[1] = 0;
    placed.t[2] = 0;
    scale.vx = scale.vz = 0x1000;
    scale.vy = task->valueC;
    ScaleMatrix(&placed, &scale);
    CompMatrix(&hades_view, &placed, &placed);
    SetRotMatrix(&placed);
    SetTransMatrix(&placed);
    request = FAST_MODEL_REQUEST;
    request->model = column_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 8) {
        request->fade -= (task->frame - 8) * 21;
    }
    battle_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, battle_packet_pointer);
    if (task->frame >= 14) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->stepY += COLUMN_TURN;
        task->valueC += task->stepC;
        task->stepC -= task->stepC >> 3;
        task->frame++;
    }
}

/*
 * @routine m_hades 801B8314 StartHadesLightColumns
 * WHAT IT DOES: A task that starts a column of light in every sixth frame.
 * HOW: The first one comes in frame 2.
 * Entry: nothing; the running task. Exit: the task ends with the summon.
 */
void StartHadesLightColumns(void)
{
    ShownEffectTask *task;
    ShownEffectTask *column;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame >= 2 && task->frame % 6 == 2) {
            column = START_TASK(RunHadesLightColumn);
            column->stepY = 0;
            column->valueC = column->stepC = 0x400;
        }
        if (summon_over < 0) {
            task->state = -1;
        }
        task->frame++;
    }
}
