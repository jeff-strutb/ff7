/* The tasks that move a unit: to its target and back, in height, with a hop, or first in height and then over the
 * ground. */
#include "battle_actions.h"

extern u8 actorMoveDelay;
extern s16 hop_curves[][8];

/*
 * @routine battle 800CF2F0 RaiseActorTask
 * WHAT IT DOES: A task that moves a unit in height for some pictures.
 * HOW: Adds the same step in each picture.
 * Entry: nothing. Exit: nothing. The list of unit tasks calls it.
 */
void RaiseActorTask(void)
{
    if (actorTasks[currentActorTask].framesLeft == 0) {
        actorTasks[currentActorTask].state = -1;
    } else {
        WORK_D = actorTasks[currentActorTask].actor;
        battleModels[WORK_D].root.place.vy += actorTasks[currentActorTask].otherActor;
        actorTasks[currentActorTask].framesLeft--;
    }
}

/*
 * @routine battle 800CF3CC TurnActorTask
 * WHAT IT DOES: A task that turns a unit for some pictures.
 * HOW: Adds the same angle in each picture.
 * Entry: nothing. Exit: nothing. The list of unit tasks calls it.
 */
void TurnActorTask(void)
{
    WORK_D = actorTasks[currentActorTask].actor;
    if (actorTasks[currentActorTask].framesLeft == 0) {
        actorTasks[currentActorTask].state = -1;
    } else {
        battleModels[WORK_D].root.turn.vy += actorTasks[currentActorTask].stepZ;
        actorTasks[currentActorTask].framesLeft--;
    }
}

/*
 * @routine battle 800CF4A8 SlideActorTask
 * WHAT IT DOES: A task that slides a unit over the ground for some pictures.
 * HOW: Adds a step for x and one for z in each picture.
 * Entry: nothing. Exit: nothing. The list of unit tasks calls it.
 */
void SlideActorTask(void)
{
    if (actorTasks[currentActorTask].framesLeft == 0) {
        actorTasks[currentActorTask].state = -1;
    } else {
        WORK_D = actorTasks[currentActorTask].actor;
        battleModels[WORK_D].root.place.vx += actorTasks[currentActorTask].otherActor;
        battleModels[WORK_D].root.place.vz += actorTasks[currentActorTask].stepX;
        actorTasks[currentActorTask].framesLeft--;
    }
}

/*
 * @routine battle 800CF5BC MoveActorTask
 * WHAT IT DOES: A task that moves a unit in a straight line to its target.
 * HOW: In the first picture an enemy with a single target works out how much it must rise or sink on the way; the
 *      heights count by the scale of each unit. A delay can come before the way.
 * Entry: nothing. Exit: nothing. The list of unit tasks calls it.
 */
void MoveActorTask(void)
{
    WORK_D = actorTasks[currentActorTask].actor;
    WORK_C = actorTasks[currentActorTask].otherActor;
    if (actorTasks[currentActorTask].phase == 0) {
        actorTasks[currentActorTask].phase = 1;
        if (WORK_D >= FIRST_ENEMY) {
            if (!severalTargets) {
                actorTasks[currentActorTask].stepY =
                    ((battleModels[WORK_C].root.place.vy * battleModels[WORK_C].scale >> 12)
                     - (battleModels[WORK_D].root.place.vy * battleModels[WORK_D].scale >> 12))
                    / actorTasks[currentActorTask].framesLeft;
            } else {
                actorTasks[currentActorTask].stepY = 0;
            }
        } else {
            actorTasks[currentActorTask].stepY = 0;
        }
    }
    if (actorTasks[currentActorTask].delay == 0) {
        actorMoveDelay = 0;
        if (actorTasks[currentActorTask].framesLeft == 0) {
            actorTasks[currentActorTask].state = -1;
        } else {
            battleModels[WORK_D].root.place.vx += actorTasks[currentActorTask].stepX;
            battleModels[WORK_D].root.place.vz += actorTasks[currentActorTask].stepZ;
            battleModels[WORK_D].root.place.vy += actorTasks[currentActorTask].stepY;
            actorTasks[currentActorTask].framesLeft--;
        }
    } else {
        actorTasks[currentActorTask].delay--;
    }
}

/*
 * @routine battle 800CF8C0 StartActorReturn
 * WHAT IT DOES: Sends a unit back to where it stood when the battle began.
 * HOW: Cuts the way into equal steps for ReturnActorTask. A unit that was its own target has not moved.
 * Entry: the unit, the number of pictures, a delay before it starts. Exit: nothing.
 */
void StartActorReturn(s16 unit, s16 frames, s16 delay)
{
    u8 task;

    task = StartActorTask(ReturnActorTask);
    actorTasks[task].actor = unit;
    actorTasks[task].otherActor = attackedActor;
    actorTasks[task].framesLeft = frames;
    actorTasks[task].delay = delay;
    if (attackedActor == unit) {
        actorTasks[task].stepX = 0;
        actorTasks[task].stepZ = 0;
        actorTasks[task].stepY = 0;
    } else {
        actorTasks[task].stepX = (actorStartPlaces[unit].x - battleModels[unit].root.place.vx) / frames;
        actorTasks[task].stepZ = (actorStartPlaces[unit].z - battleModels[unit].root.place.vz) / frames;
        actorTasks[task].stepY = (actorStartPlaces[unit].y - battleModels[unit].root.place.vy) / frames;
    }
}

/*
 * @routine battle 800CFB14 ReturnActorTask
 * WHAT IT DOES: A task that moves a unit back to its place.
 * HOW: Waits for its delay, then adds the three steps in each picture.
 * Entry: nothing. Exit: nothing. The list of unit tasks calls it.
 */
void ReturnActorTask(void)
{
    WORK_D = actorTasks[currentActorTask].actor;
    WORK_C = actorTasks[currentActorTask].otherActor;
    if (actorTasks[currentActorTask].delay == 0) {
        if (actorTasks[currentActorTask].framesLeft == 0) {
            actorTasks[currentActorTask].state = -1;
        } else {
            battleModels[WORK_D].root.place.vx += actorTasks[currentActorTask].stepX;
            battleModels[WORK_D].root.place.vz += actorTasks[currentActorTask].stepZ;
            battleModels[WORK_D].root.place.vy += actorTasks[currentActorTask].stepY;
            actorTasks[currentActorTask].framesLeft--;
        }
    } else {
        actorTasks[currentActorTask].delay--;
    }
}

/*
 * @routine battle 800CFCB0 HopActorTask
 * WHAT IT DOES: A task that moves a unit over the ground in a hop.
 * HOW: The height comes from a table of curves with eight steps each; the task holds the number of the curve and
 *      counts the steps.
 * Entry: nothing. Exit: nothing. The list of unit tasks calls it.
 */
void HopActorTask(void)
{
    if (actorTasks[currentActorTask].framesLeft == 0) {
        actorTasks[currentActorTask].state = -1;
    } else {
        WORK_D = actorTasks[currentActorTask].actor;
        WORK_C = actorTasks[currentActorTask].otherActor;
        WORK_E = actorTasks[currentActorTask].fromY;
        battleModels[WORK_D].root.place.vx += actorTasks[currentActorTask].stepX;
        battleModels[WORK_D].root.place.vz += actorTasks[currentActorTask].stepZ;
        battleModels[WORK_D].root.place.vy += hop_curves[WORK_E][actorTasks[currentActorTask].delay++];
        actorTasks[currentActorTask].framesLeft--;
    }
}

/*
 * @routine battle 800CFE60 RiseThenMoveActorTask
 * WHAT IT DOES: A task that lets a unit rise first and then move to its target while it sinks.
 * HOW: Three phases: it sets the time of the rise; it rises by a fixed step; it moves over the ground and comes down
 *      by a step worked out from the height it reached and the scale of the target.
 * Entry: nothing. Exit: nothing. The list of unit tasks calls it.
 */
void RiseThenMoveActorTask(void)
{
    WORK_D = actorTasks[currentActorTask].actor;
    WORK_C = actorTasks[currentActorTask].otherActor;
    switch (actorTasks[currentActorTask].phase) {
    case 0:
        actorTasks[currentActorTask].phase = 1;
        actorTasks[currentActorTask].framesLeft = actorTasks[currentActorTask].heightFrames;
        break;
    case 1:
        if (actorTasks[currentActorTask].framesLeft == 0) {
            actorTasks[currentActorTask].phase = 2;
            actorTasks[currentActorTask].framesLeft = actorTasks[currentActorTask].moveFrames;
            actorTasks[currentActorTask].stepY =
                ((battleModels[WORK_D].root.place.vy - actorTasks[currentActorTask].fromY) * battleModels[WORK_C].scale >> 12)
                / actorTasks[currentActorTask].moveFrames;
        } else {
            battleModels[WORK_D].root.place.vy += actorTasks[currentActorTask].toY;
            actorTasks[currentActorTask].framesLeft--;
        }
        break;
    case 2:
        if (actorTasks[currentActorTask].framesLeft == 0) {
            actorTasks[currentActorTask].state = -1;
        } else {
            battleModels[WORK_D].root.place.vx += actorTasks[currentActorTask].stepX;
            battleModels[WORK_D].root.place.vz += actorTasks[currentActorTask].stepZ;
            battleModels[WORK_D].root.place.vy -= actorTasks[currentActorTask].stepY;
            actorTasks[currentActorTask].framesLeft--;
        }
        break;
    }
}

/*
 * @routine battle 800D01C0 MoveThenDropActorTask
 * WHAT IT DOES: A task that moves a unit up to its target and then lets it drop on it.
 * HOW: Three phases: it works out the step to the height it shall reach; it moves over the ground while it rises; it
 *      drops, by a step that counts the scale of the target.
 * Entry: nothing. Exit: nothing. The list of unit tasks calls it.
 */
void MoveThenDropActorTask(void)
{
    WORK_D = actorTasks[currentActorTask].actor;
    WORK_C = actorTasks[currentActorTask].otherActor;
    switch (actorTasks[currentActorTask].phase) {
    case 0:
        actorTasks[currentActorTask].framesLeft = actorTasks[currentActorTask].moveFrames;
        actorTasks[currentActorTask].stepY = (actorTasks[currentActorTask].toY - battleModels[WORK_D].root.place.vy)
                                       / actorTasks[currentActorTask].moveFrames;
        actorTasks[currentActorTask].phase = 1;
        break;
    case 1:
        if (actorTasks[currentActorTask].framesLeft == 0) {
            actorTasks[currentActorTask].framesLeft = actorTasks[currentActorTask].heightFrames;
            actorTasks[currentActorTask].stepY =
                ((actorTasks[currentActorTask].toY - actorTasks[currentActorTask].fromY)
                 * battleModels[actorTasks[currentActorTask].otherActor].scale >> 12)
                / actorTasks[currentActorTask].heightFrames;
            actorTasks[currentActorTask].phase = 2;
        } else {
            battleModels[WORK_D].root.place.vx += actorTasks[currentActorTask].stepX;
            battleModels[WORK_D].root.place.vz += actorTasks[currentActorTask].stepZ;
            battleModels[WORK_D].root.place.vy += actorTasks[currentActorTask].stepY;
            actorTasks[currentActorTask].framesLeft--;
        }
        break;
    case 2:
        if (actorTasks[currentActorTask].framesLeft == 0) {
            actorTasks[currentActorTask].state = -1;
        } else {
            battleModels[WORK_D].root.place.vy -= actorTasks[currentActorTask].stepY;
            actorTasks[currentActorTask].framesLeft--;
        }
        break;
    }
}
