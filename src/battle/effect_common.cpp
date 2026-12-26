#include "game.h"

/* WHAT IT DOES: Starts the task that reports a hit on each target of a mask, one after the
 *      other.
 * HOW: Takes an effect task and gives it the mask, the frames to wait and the frames between
 *      two hits.
 * Entry: the mask of the targets, the frames to wait, the frames between two hits.
 * Exit: nothing; an effect task is started. */
/* @implements 0x005BE960 ff7 StartHitMessages */
void StartHitMessages(int targetMask, int wait, int interval)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)HitMessagesTask)];
    task->state = 0;
    task->z = targetMask;
    task->y = interval;
    task->x = wait;
}

/* WHAT IT DOES: Task that tells the battle about the hit on one target after the other.
 * HOW: The state of the task is the number of the next target, and hit targets are struck from
 *      the mask. After the wait it sends message 4 for the next target each time the interval
 *      has passed. When the mask is empty the state becomes -1, which ends the task. It stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing; messages are sent. */
/* @implements 0x005BE9AC ff7 HitMessagesTask */
void HitMessagesTask(void)
{
    ImpactRecord *message;
    EffectTask *theTask;
    int unused;

    theTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (theTask->frame >= theTask->x && !((theTask->frame - theTask->x) % theTask->y)) {
            while (!(theTask->z & 1 << theTask->state)) {
                theTask->state++;
            }
            message = NewEffectMessage(4);
            message->target = theTask->state;
            theTask->z &= ~(1 << theTask->state);
            if (!theTask->z) {
                theTask->state = 0xffff;
            }
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Starts the task that reports the single hits of an action with several hits.
 * HOW: Takes an effect task and gives it the frames to wait and the frames between two hits.
 * Entry: the frames to wait, the frames between two hits.
 * Exit: nothing; an effect task is started. */
/* @implements 0x005BEA97 ff7 StartHitListMessages */
void StartHitListMessages(int wait, int interval)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)HitListMessagesTask)];
    task->state = 0;
    task->y = interval;
    task->x = wait;
}

/* WHAT IT DOES: Task that tells the battle about each hit in the list of targets, in which one
 *      target may stand more than once.
 * HOW: The state of the task is the place in the list. After the wait it sends message 10 with
 *      the target and the number of the hit each time the interval has passed. The number 255
 *      ends the list and the task. It stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing; messages are sent. */
/* @implements 0x005BEAD8 ff7 HitListMessagesTask */
void HitListMessagesTask(void)
{
    int theTarget;
    ImpactRecord *message;
    EffectTask *theTask;
    int unused;

    theTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (theTask->frame >= theTask->x && !((theTask->frame - theTask->x) % theTask->y)) {
            theTarget = effectTargetList[theTask->state];
            if (theTarget != 255) {
                message = NewEffectMessage(10);
                message->target = theTarget;
                message->angle = theTask->state;
                theTask->state++;
                if (effectTargetList[theTask->state] == 255) {
                    theTask->state = 0xffff;
                }
            } else {
                theTask->state = 0xffff;
            }
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Puts a routine in the list of effect tasks and gives its slot.
 * HOW: Takes the first free one of 100 slots that is not before the slot of the running task,
 *      so that a new task runs in the same round. The state gets the number of the running
 *      task. When the list is full, four calls left from the PSX library do nothing.
 * Entry: the routine.
 * Exit: the slot, or -1 when none is free. */
/* @implements 0x005BEBC0 ff7 StartEffectTask */
s16 StartEffectTask(int routine)
{
    s16 slot;

    for (slot = 0; slot < 100; slot++) {
        if (!effectTaskRoutines[slot] && currentEffectTask <= slot) {
            effectTaskRoutines[slot] = routine;
            effectTasks[slot].state = currentEffectTask;
            effectTaskCount++;
            return slot;
        }
    }
    PsxEmptyCallA();
    PsxEmptyCallB(1);
    PsxEmptyCallC();
    PsxReportFullList(97, 1);
    return -1;
}

/* WHAT IT DOES: Puts a routine in the list of ten tasks that move or fade actors and gives its
 *      slot.
 * HOW: Takes the first free slot that is not before the slot of the running task. The state
 *      gets the number of the running task. When the list is full, four calls left from the PSX
 *      library do nothing.
 * Entry: the routine.
 * Exit: the slot, or -1 when none is free. */
/* @implements 0x005BEC61 ff7 StartActorTask */
s16 StartActorTask(int routine)
{
    s16 slot;

    for (slot = 0; slot < 10; slot++) {
        if (!actorTaskRoutines[slot] && currentActorTask <= slot) {
            actorTaskRoutines[slot] = routine;
            actorTasks[slot].state = currentActorTask;
            actorTaskCount++;
            return slot;
        }
    }
    PsxEmptyCallA();
    PsxEmptyCallB(1);
    PsxEmptyCallC();
    PsxReportFullList(97, 2);
    return -1;
}

/* WHAT IT DOES: Puts a routine in the list of sixty draw tasks and gives its slot.
 * HOW: Takes the first free slot that is not before the slot of the running task. The state
 *      gets the number of the running task. When the list is full, four calls left from the PSX
 *      library do nothing.
 * Entry: the routine.
 * Exit: the slot, or -1 when none is free. */
/* @implements 0x005BED02 ff7 StartDrawTask */
s16 StartDrawTask(int routine)
{
    s16 slot;

    for (slot = 0; slot < 60; slot++) {
        if (!drawTaskRoutines[slot] && currentDrawTask <= slot) {
            drawTaskRoutines[slot] = routine;
            drawTasks[slot].state = currentDrawTask;
            drawTaskCount++;
            return slot;
        }
    }
    PsxEmptyCallA();
    PsxEmptyCallB(1);
    PsxEmptyCallC();
    PsxReportFullList(97, 4);
    return -1;
}

/* WHAT IT DOES: Puts a routine in the list of sixteen camera tasks and gives its slot.
 * HOW: Takes the first free slot, even one before the running task. The state gets the number
 *      of the running task. When the list is full, four calls left from the PSX library do
 *      nothing.
 * Entry: the routine.
 * Exit: the slot, or -1 when none is free. */
/* @implements 0x005BEDA3 ff7 StartCameraTask */
s16 StartCameraTask(int routine)
{
    s16 slot;

    for (slot = 0; slot < 16; slot++) {
        if (!cameraTaskRoutines[slot]) {
            cameraTaskRoutines[slot] = routine;
            cameraTasks[slot].state = currentCameraTask;
            cameraTaskCount++;
            return slot;
        }
    }
    PsxEmptyCallA();
    PsxEmptyCallB(1);
    PsxEmptyCallC();
    PsxReportFullList(97, 3);
    return -1;
}

/* WHAT IT DOES: Empties the lists of effect, actor, draw and camera tasks.
 * HOW: Sets the counters to 0 and clears the routine, the state and the frame of every slot.
 * Entry: nothing.
 * Exit: nothing; the lists are empty. */
/* @implements 0x005BEE36 ff7 ClearEffectTasks */
void ClearEffectTasks(void)
{
    int slot;

    drawTaskCount = 0;
    actorTaskCount = drawTaskCount;
    effectTaskCount = actorTaskCount;
    for (slot = 0; slot < 100; slot++) {
        effectTaskRoutines[slot] = 0;
        effectTasks[slot].frame = 0;
        effectTasks[slot].state = 0;
    }
    for (slot = 0; slot < 10; slot++) {
        actorTaskRoutines[slot] = 0;
        actorTasks[slot].phase = 0;
        actorTasks[slot].state = 0;
    }
    for (slot = 0; slot < 60; slot++) {
        drawTaskRoutines[slot] = 0;
        drawTasks[slot].frame = 0;
        drawTasks[slot].state = 0;
    }
    ClearCameraTasks();
}

/* WHAT IT DOES: Empties the list of camera tasks.
 * HOW: Sets the counter to 0 and clears the routine, the state and the phase of every slot.
 * Entry: nothing.
 * Exit: nothing; the list is empty. */
/* @implements 0x005BEF38 ff7 ClearCameraTasks */
void ClearCameraTasks(void)
{
    int slot;

    cameraTaskCount = 0;
    for (slot = 0; slot < 16; slot++) {
        cameraTaskRoutines[slot] = 0;
        cameraTasks[slot].state = 0;
        cameraTasks[slot].phase = 0;
    }
}

/* WHAT IT DOES: Runs every effect task once and takes out those that are finished.
 * HOW: A state of -1 after the call means that the task is finished; its slot is cleared. While
 *      effects may not move on, only the task that shows the name of an action is run, and its
 *      end is not looked at then.
 * Entry: nothing.
 * Exit: nothing; the tasks have run. */
/* @implements 0x005BEF8F ff7 RunEffectTasks */
void RunEffectTasks(void)
{
    for (currentEffectTask = 0; currentEffectTask < 100; currentEffectTask++) {
        if (effectTaskRoutines[currentEffectTask] && effectsAdvance) {
            ((int (*)())effectTaskRoutines[currentEffectTask])();
            if (effectTasks[currentEffectTask].state == -1) {
                effectTasks[currentEffectTask].state = 0;
                effectTasks[currentEffectTask].frame = 0;
                effectTaskRoutines[currentEffectTask] = 0;
                effectTaskCount--;
            }
        } else if (effectTaskRoutines[currentEffectTask] == (int)ShowActionNameTask) {
            ((int (*)())effectTaskRoutines[currentEffectTask])();
        }
    }
    currentEffectTask = 0;
}

/* WHAT IT DOES: Runs every actor task once and takes out those that are finished.
 * HOW: A state of -1 after the call means that the task is finished; its slot is cleared.
 * Entry: nothing.
 * Exit: nothing; the tasks have run. */
/* @implements 0x005BF077 ff7 RunActorTasks */
void RunActorTasks(void)
{
    for (currentActorTask = 0; currentActorTask < 10; currentActorTask++) {
        if (actorTaskRoutines[currentActorTask]) {
            ((int (*)())actorTaskRoutines[currentActorTask])();
            if (actorTasks[currentActorTask].state == -1) {
                actorTasks[currentActorTask].state = 0;
                actorTasks[currentActorTask].phase = 0;
                actorTaskRoutines[currentActorTask] = 0;
                actorTaskCount--;
            }
        }
    }
    currentActorTask = 0;
}

/* WHAT IT DOES: Runs every draw task once and takes out those that are finished.
 * HOW: A state of -1 after the call means that the task is finished; its slot is cleared.
 * Entry: nothing.
 * Exit: nothing; the tasks have run. */
/* @implements 0x005BF132 ff7 RunDrawTasks */
void RunDrawTasks(void)
{
    for (currentDrawTask = 0; currentDrawTask < 60; currentDrawTask++) {
        if (drawTaskRoutines[currentDrawTask]) {
            ((int (*)())drawTaskRoutines[currentDrawTask])();
            if (drawTasks[currentDrawTask].state == -1) {
                drawTasks[currentDrawTask].state = 0;
                drawTasks[currentDrawTask].frame = 0;
                drawTaskRoutines[currentDrawTask] = 0;
                drawTaskCount--;
            }
        }
    }
    currentDrawTask = 0;
}

/* WHAT IT DOES: Runs every camera task once and takes out those that are finished.
 * HOW: A state of -1 after the call means that the task is finished; its slot is cleared.
 * Entry: nothing.
 * Exit: nothing; the tasks have run. */
/* @implements 0x005BF1ED ff7 RunCameraTasks */
void RunCameraTasks(void)
{
    for (currentCameraTask = 0; currentCameraTask < 16; currentCameraTask++) {
        if (cameraTaskRoutines[currentCameraTask]) {
            ((int (*)())cameraTaskRoutines[currentCameraTask])();
            if (cameraTasks[currentCameraTask].state == -1) {
                cameraTasks[currentCameraTask].state = 0;
                cameraTasks[currentCameraTask].phase = 0;
                cameraTaskRoutines[currentCameraTask] = 0;
                cameraTaskCount--;
            }
        }
    }
    currentCameraTask = 0;
}
