/* The colour the stage takes on while the summon Kjata is at work. */
#include "kjata.h"

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    CVECTOR from;               /* 04 */
    CVECTOR to;                 /* 08 */
    s16 part;                   /* 0C: how far it is, 0x1000 is all */
    s16 step;                   /* 0E */
    u8 unk10[0x10];             /* 10 */
} StageColourTask;

/*
 * @routine m_kujata 801B3C60 RunKjataStageColour
 * WHAT IT DOES: Moves the stage's colour from one to another.
 * HOW: Mixes the two a step further in each frame.
 * Entry: nothing. Exit: the stage's colour; the task ends when the new one is reached.
 */
void RunKjataStageColour(void)
{
    CVECTOR colour;
    StageColourTask *task;

    task = (StageColourTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        task->part += task->step;
        if (task->part >= 0x1000) {
            task->part = 0x1000;
            task->state = -1;
        }
        SetFarColor(task->to.r, task->to.g, task->to.b);
        DpqColor(&task->from, task->part, &colour);
        stage_colour_red = colour.r;
        stage_colour_green = colour.g;
        stage_colour_blue = colour.b;
    }
}

/*
 * @routine m_kujata 801B3D20 StartKjataStageColour
 * WHAT IT DOES: Starts the change of the stage's colour to another.
 * HOW: Starts a task that begins at the colour the stage has now. Its step is 0x1000, the whole way, divided by the
 *      number of frames.
 * Entry: the new colour, the number of frames it takes. Exit: nothing.
 */
void StartKjataStageColour(CVECTOR *colour, s32 frames)
{
    StageColourTask *task;

    task = (StageColourTask *)&effect_tasks[StartEffectTask(RunKjataStageColour)];
    task->from.r = stage_colour_red;
    task->from.g = stage_colour_green;
    task->from.b = stage_colour_blue;
    task->to = *colour;
    task->part = 0;
    task->step = 0x1000 / frames;
}
