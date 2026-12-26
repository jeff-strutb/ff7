/* Shiva: the list of glitter beside the battle's own effect tasks. */
#include "shiva.h"

/*
 * @routine m_siva 801B25E8 AddShivaGlitter
 * WHAT IT DOES: Starts a piece of glitter.
 * HOW: Takes the first free place, gives it the routine and sets its state and frame to 0.
 * Entry: the routine that draws it. Exit: the piece, or 0 when the list is full.
 */
Glitter *AddShivaGlitter(void (*run)(Glitter *glitter))
{
    s32 i;

    for (i = 0; i < GLITTERS; i++) {
        if (!shiva_glitter_routines[i]) {
            shiva_glitter_routines[i] = run;
            shiva_glitters[i].state = 0;
            shiva_glitters[i].frame = 0;
            return &shiva_glitters[i];
        }
    }
    return 0;
}

/*
 * @routine m_siva 801B2658 RunShivaGlitterTask
 * WHAT IT DOES: Runs all the glitter, once in each frame.
 * HOW: A piece whose state has become -1 is taken out. The task ends when no piece is left and no other task runs.
 * Entry: the running task. Exit: nothing.
 */
void RunShivaGlitterTask(void)
{
    ShivaTask *task;
    s32 running;
    s32 i;

    task = SHIVA_TASK;
    running = 0;
    for (i = 0; i < GLITTERS; i++) {
        if (shiva_glitter_routines[i]) {
            shiva_glitter_routines[i](&shiva_glitters[i]);
            if (shiva_glitters[i].state == -1) {
                shiva_glitter_routines[i] = 0;
            } else {
                running++;
            }
        }
    }
    if (!running && effect_task_count < 2) {
        task->state = -1;
    }
}
