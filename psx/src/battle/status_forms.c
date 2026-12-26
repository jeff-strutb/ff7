/* The other forms of a unit: the frog and the small one, and the tasks that make a unit larger or smaller. */
#include "battle_effects.h"

#define FROG_MODEL 6                    /* the frog's place in the list of loaded models */
#define FROG_SCRIPT 5
#define IDLE_AS_FROG 16

extern ModelFile *loadedModels[];

extern void RunEnemyActorScript(s32 unit, s32 slot, ModelFile *model);
extern void RunActorScript(s32 unit, u8 **scripts, s32 **parts, ModelFile *model);
extern void LimitMovementsRestore(u8 unit);

/*
 * @routine battle 800C5170 UpdateActorFrogForm
 * WHAT IT DOES: Turns a unit into a frog, or back, when its states have changed.
 * HOW: Takes the other model and starts its scripts again. The member who acts goes on with script 16 when it was in one
 *      of the scripts 29 to 33. For an enemy two values are handed on that were never set.
 * Entry: the unit. Exit: nothing.
 */
void UpdateActorFrogForm(u8 unit)
{
    s32 slot;
    ModelFile *model;

    if (actorLooks[unit].statuses & STATUS_FROG) {
        if (actorLooks[unit].flags & LOOK_FROG) {
            return;
        }
        actorLooks[unit].flags |= LOOK_FROG;
        actorLooks[unit].modelSlot = FROG_MODEL;
        battleModels[unit].actionScript = FROG_SCRIPT;
    } else {
        if (!(actorLooks[unit].flags & LOOK_FROG)) {
            return;
        }
        actorLooks[unit].flags &= ~LOOK_FROG;
        if (unit < FIRST_ENEMY) {
            actorLooks[unit].modelSlot = unit;
            LimitMovementsRestore(unit);
        } else {
            actorLooks[unit].modelSlot = 0;
            battleModels[unit].scriptIdle = 1;
        }
    }
    battleModels[unit].requestFlags |= ASK_RESTART;
    if (unit < FIRST_ENEMY) {
        LoadPlayerActorData(unit);
        if (unit == actingActor &&
            (battleModels[unit].actionScript == 29 || battleModels[unit].actionScript == 30 ||
             battleModels[unit].actionScript == 31 || battleModels[unit].actionScript == 32 ||
             battleModels[unit].actionScript == 33)) {
            battleModels[unit].scriptIdle = 0;
            battleModels[unit].actionScript = IDLE_AS_FROG;
        }
        slot = actorLooks[unit].modelSlot;
        RunActorScript(unit, loadedModels[slot]->header->scripts, loadedModels[slot]->parts, loadedModels[slot]);
    } else {
        LoadEnemyActorData(unit);
        RunEnemyActorScript(unit, slot, model);
    }
}

/*
 * @routine battle 800C5468 UpdateActorSmallForm
 * WHAT IT DOES: Makes a unit small, or large again, when its states have changed.
 * HOW: Starts the drawing task ScaleActorDrawTask, which changes the scale in 16 pictures.
 * Entry: the unit. Exit: nothing.
 */
void UpdateActorSmallForm(u8 unit)
{
    s32 task;

    if (actorLooks[unit].statuses & STATUS_SMALL) {
        if (actorLooks[unit].flags & LOOK_SMALL) {
            return;
        }
        actorLooks[unit].flags |= LOOK_SMALL;
        task = StartDrawTask(ScaleActorDrawTask);
        drawTasks[task].actor = unit;
        drawTasks[task].framesLeft = 16;
        drawTasks[task].frame = -128;
    } else {
        if (!(actorLooks[unit].flags & LOOK_SMALL)) {
            return;
        }
        actorLooks[unit].flags &= ~LOOK_SMALL;
        task = StartDrawTask(ScaleActorDrawTask);
        drawTasks[task].actor = unit;
        drawTasks[task].framesLeft = 16;
        drawTasks[task].frame = 128;
    }
}

/*
 * @routine battle 800C55B8 ScaleActorDrawTask
 * WHAT IT DOES: Drawing task: makes a unit larger or smaller step by step.
 * HOW: The step stands where other tasks count their pictures.
 * Entry: nothing. Exit: nothing.
 */
void ScaleActorDrawTask(void)
{
    if (drawTasks[currentDrawTask].framesLeft == 0) {
        drawTasks[currentDrawTask].state = -1;
    } else {
        battleModels[drawTasks[currentDrawTask].actor].scale += drawTasks[currentDrawTask].frame;
        drawTasks[currentDrawTask].framesLeft--;
    }
}

/*
 * @routine battle 800C5694 ScaleActorTask
 * WHAT IT DOES: Effect task: makes a unit larger or smaller step by step, and tells its script when that is done.
 * HOW: As ScaleActorDrawTask, from the list of effects.
 * Entry: nothing. Exit: nothing.
 */
void ScaleActorTask(void)
{
    if (effect_tasks[current_effect_task].x == 0) {
        effect_tasks[current_effect_task].state = -1;
        battleModels[effect_tasks[current_effect_task].y].scriptIdle = 1;
    } else {
        battleModels[effect_tasks[current_effect_task].y].scale += effect_tasks[current_effect_task].frame;
        effect_tasks[current_effect_task].x--;
    }
}
