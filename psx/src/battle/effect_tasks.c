/* The four lists of small tasks of a battle: effects, movements of the units, drawing, and the camera. Each entry is a
 * routine that is called once for each picture until its state is -1. */
#include "battle_pictures.h"

#define OVER -1

extern Task effect_task_routines[];
extern Task actor_task_routines[];
extern Task draw_task_routines[];
extern Task camera_task_routines[];
extern u16 effect_task_count;
extern u16 actorTaskCount;
extern u16 drawTaskCount;
extern u16 cameraTaskCount;

/*
 * @routine battle 800BBEAC StartEffectTask
 * WHAT IT DOES: Puts a routine in the list of a hundred effect tasks.
 * HOW: Takes the first free place that is not before the task that runs now, so that the new one still has its turn in
 *      this picture. A full list stops the game with error a.
 * Entry: the routine. Exit: its place in the list; its state is the place of the task that started it.
 */
s32 StartEffectTask(Task task)
{
    s16 i;

    for (i = 0; i < EFFECT_TASKS; i++) {
        if (effect_task_routines[i] == NULL && i >= current_effect_task) {
            effect_task_routines[i] = task;
            effect_tasks[i].state = current_effect_task;
            effect_task_count++;
            return i;
        }
    }
    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 1);
}

/*
 * @routine battle 800BBF7C StartActorTask
 * WHAT IT DOES: Puts a routine in the list of ten tasks that move or fade units.
 * HOW: Takes the first free place that is not before the task that runs now, so that the new one still has its turn in
 *      this picture. A full list stops the game with error a.
 * Entry: the routine. Exit: its place in the list; its state is the place of the task that started it.
 */
s32 StartActorTask(Task task)
{
    s16 i;

    for (i = 0; i < ACTOR_TASKS; i++) {
        if (actor_task_routines[i] == NULL && i >= currentActorTask) {
            actor_task_routines[i] = task;
            actorTasks[i].state = currentActorTask;
            actorTaskCount++;
            return i;
        }
    }
    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 2);
}

/*
 * @routine battle 800BC04C StartDrawTask
 * WHAT IT DOES: Puts a routine in the list of sixty drawing tasks.
 * HOW: Takes the first free place that is not before the task that runs now, so that the new one still has its turn in
 *      this picture. A full list stops the game with error a.
 * Entry: the routine. Exit: its place in the list; its state is the place of the task that started it.
 */
s32 StartDrawTask(Task task)
{
    s16 i;

    for (i = 0; i < DRAW_TASKS; i++) {
        if (draw_task_routines[i] == NULL && i >= currentDrawTask) {
            draw_task_routines[i] = task;
            drawTasks[i].state = currentDrawTask;
            drawTaskCount++;
            return i;
        }
    }
    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 4);
}

/*
 * @routine battle 800BC11C StartCameraTask
 * WHAT IT DOES: Puts a routine in the list of sixteen camera tasks.
 * HOW: Takes the first free place of the list. A full list stops the game with error a.
 * Entry: the routine. Exit: its place in the list; its state is the place of the task that started it.
 */
s32 StartCameraTask(Task task)
{
    s16 i;

    for (i = 0; i < CAMERA_TASKS; i++) {
        if (camera_task_routines[i] == NULL) {
            camera_task_routines[i] = task;
            cameraTasks[i].move.state = currentCameraTask;
            cameraTaskCount++;
            return i;
        }
    }
    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 3);
}

/*
 * @routine battle 800BC1E0 ClearEffectTasks
 * WHAT IT DOES: Empties all four lists of tasks.
 * HOW: Clears routines, states and frames; the camera's list has a routine of its own.
 * Entry: nothing. Exit: nothing.
 */
void ClearEffectTasks(void)
{
    s32 i;

    effect_task_count = actorTaskCount = drawTaskCount = 0;
    for (i = 0; i < EFFECT_TASKS; i++) {
        effect_task_routines[i] = NULL;
        effect_tasks[i].state = effect_tasks[i].frame = 0;
    }
    for (i = 0; i < ACTOR_TASKS; i++) {
        actor_task_routines[i] = NULL;
        actorTasks[i].state = actorTasks[i].frame = 0;
    }
    for (i = 0; i < DRAW_TASKS; i++) {
        draw_task_routines[i] = NULL;
        drawTasks[i].state = drawTasks[i].frame = 0;
    }
    ClearCameraTasks();
}

/*
 * @routine battle 800BC2F0 ClearCameraTasks
 * WHAT IT DOES: Empties the list of camera tasks.
 * HOW: Clears routines, states and phases.
 * Entry: nothing. Exit: nothing.
 */
void ClearCameraTasks(void)
{
    s32 i;

    cameraTaskCount = 0;
    for (i = 0; i < CAMERA_TASKS; i++) {
        camera_task_routines[i] = NULL;
        cameraTasks[i].move.state = 0;
        cameraTasks[i].move.phase = 0;
    }
}

/*
 * @routine battle 800BC348 RunEffectTasks
 * WHAT IT DOES: Gives every effect task its turn and takes out those that are over.
 * HOW: The number of the running task is global: each task finds its own values with it.
 * Entry: nothing. Exit: nothing.
 */
void RunEffectTasks(void)
{
    for (current_effect_task = 0; current_effect_task < EFFECT_TASKS; current_effect_task++) {
        if (effect_task_routines[current_effect_task] != NULL) {
            effect_task_routines[current_effect_task]();
            if (effect_tasks[current_effect_task].state == OVER) {
                effect_tasks[current_effect_task].state = 0;
                effect_tasks[current_effect_task].frame = 0;
                effect_task_routines[current_effect_task] = NULL;
                effect_task_count--;
            }
        }
    }
    current_effect_task = 0;
}

/*
 * @routine battle 800BC440 RunActorTasks
 * WHAT IT DOES: Gives every task that moves or fades a unit its turn and takes out those that are over.
 * HOW: The number of the running task is global: each task finds its own values with it.
 * Entry: nothing. Exit: nothing.
 */
void RunActorTasks(void)
{
    for (currentActorTask = 0; currentActorTask < ACTOR_TASKS; currentActorTask++) {
        if (actor_task_routines[currentActorTask] != NULL) {
            actor_task_routines[currentActorTask]();
            if (actorTasks[currentActorTask].state == OVER) {
                actorTasks[currentActorTask].state = 0;
                actorTasks[currentActorTask].frame = 0;
                actor_task_routines[currentActorTask] = NULL;
                actorTaskCount--;
            }
        }
    }
    currentActorTask = 0;
}

/*
 * @routine battle 800BC538 RunDrawTasks
 * WHAT IT DOES: Gives every drawing task its turn and takes out those that are over.
 * HOW: The number of the running task is global: each task finds its own values with it.
 * Entry: nothing. Exit: nothing.
 */
void RunDrawTasks(void)
{
    for (currentDrawTask = 0; currentDrawTask < DRAW_TASKS; currentDrawTask++) {
        if (draw_task_routines[currentDrawTask] != NULL) {
            draw_task_routines[currentDrawTask]();
            if (drawTasks[currentDrawTask].state == OVER) {
                drawTasks[currentDrawTask].state = 0;
                drawTasks[currentDrawTask].frame = 0;
                draw_task_routines[currentDrawTask] = NULL;
                drawTaskCount--;
            }
        }
    }
    currentDrawTask = 0;
}

/*
 * @routine battle 800BC630 RunCameraTasks
 * WHAT IT DOES: Gives every camera task its turn and takes out those that are over.
 * HOW: The number of the running task is global: each task finds its own values with it.
 * Entry: nothing. Exit: nothing.
 */
void RunCameraTasks(void)
{
    for (currentCameraTask = 0; currentCameraTask < CAMERA_TASKS; currentCameraTask++) {
        if (camera_task_routines[currentCameraTask] != NULL) {
            camera_task_routines[currentCameraTask]();
            if (cameraTasks[currentCameraTask].move.state == OVER) {
                cameraTasks[currentCameraTask].move.state = 0;
                cameraTasks[currentCameraTask].move.phase = 0;
                camera_task_routines[currentCameraTask] = NULL;
                cameraTaskCount--;
            }
        }
    }
    currentCameraTask = 0;
}
