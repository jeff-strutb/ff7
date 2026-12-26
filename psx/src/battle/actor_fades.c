/* Actors that appear and vanish by becoming see-through, and the look they begin with. */
#include "ff7.h"
#include "battle_rules.h"
#include "battle_picture.h"

extern s16 currentActorTask;

extern void MakeActorTransparent(s16 actor);
extern void StartRequestedFades(s16 actor);
extern void FadeActorOutTask(void);
extern void FadeActorInTask(void);

/*
 * @routine battle 800B5FC4 StartActorFades
 * WHAT IT DOES: Starts the fades an actor has been asked for.
 * HOW: Hands the actor on.
 * Entry: the actor. Exit: nothing.
 */
void StartActorFades(s16 actor)
{
    StartRequestedFades(actor);
}

/*
 * @routine battle 800B5FE8 MakeActorTransparent
 * WHAT IT DOES: Makes an actor be drawn see-through.
 * HOW: Sets a bit for each part of its body and of its weapon.
 * Entry: the actor. Exit: nothing.
 */
void MakeActorTransparent(s16 actor)
{
    s32 i;

    for (i = 0; i < battleModels[actor].partCount; i++) {
        battleModels[actor].renderFlags[i] |= SEE_THROUGH;
    }
    for (i = 0; i < actorWeapons[actor].parts.partCount; i++) {
        actorWeapons[actor].parts.renderFlags[i] |= SEE_THROUGH;
    }
}

/*
 * @routine battle 800B60E0 StartRequestedFades
 * WHAT IT DOES: Starts to fade an actor out or in when that has been asked for.
 * HOW: A task does the work. It gets the number of frames and the steps for the colour and for how clear the actor is.
 *      Actors of the party are seen at once; an enemy only when its formation shows it from the start.
 * Entry: the actor. Exit: nothing; the request is taken away.
 */
void StartRequestedFades(s16 actor)
{
    if (battleModels[actor].requestFlags & FADE_OUT) {
        battleModels[actor].requestFlags &= ~FADE_OUT;
        battleWorkA = StartActorTask(FadeActorOutTask);
        actorTasks[battleWorkA].framesLeft = actorFadeFrames;
        actorTasks[battleWorkA].value0 = actor;
        battleModels[actor].transparency = 0;
        actorTasks[battleWorkA].redStep = battleModels[actor].red / actorFadeFrames;
        actorTasks[battleWorkA].greenStep = battleModels[actor].green / actorFadeFrames;
        actorTasks[battleWorkA].blueStep = battleModels[actor].blue / actorFadeFrames;
        actorTasks[battleWorkA].fadeStep = 0x1000 / actorFadeFrames;
        MakeActorTransparent(actor);
    }
    if (battleModels[actor].requestFlags & FADE_IN) {
        battleModels[actor].requestFlags &= ~FADE_IN;
        battleWorkA = StartActorTask(FadeActorInTask);
        actorTasks[battleWorkA].framesLeft = actorFadeFrames;
        actorTasks[battleWorkA].value0 = actor;
        battleModels[actor].transparency = 0x1000;
        actorTasks[battleWorkA].redStep = battleModels[actor].red / actorFadeFrames;
        actorTasks[battleWorkA].greenStep = battleModels[actor].green / actorFadeFrames;
        actorTasks[battleWorkA].blueStep = battleModels[actor].blue / actorFadeFrames;
        actorTasks[battleWorkA].fadeStep = 0x1000 / actorFadeFrames;
        if (actor == 3) {
            battleModels[actor].displayFlags &= ~HIDDEN;
            MakeActorTransparent(actor);
        }
        if (actor < 4) {
            battleModels[actor].displayFlags &= ~HIDDEN;
        } else if (formationShown.places[actor - 4].startFlags & 1) {
            battleModels[actor].displayFlags &= ~HIDDEN;
        }
        MakeActorTransparent(actor);
    }
}

/*
 * @routine battle 800B64CC FadeActorOutTask
 * WHAT IT DOES: The task that fades an actor out.
 * HOW: Makes the actor clearer by a step in each frame and takes its added colour away; at the end it is hidden.
 * Entry: the current actor task. Exit: nothing. The list of actor tasks calls it.
 */
void FadeActorOutTask(void)
{
    battleWorkC = actorTasks[currentActorTask].value0;
    if (!actorTasks[currentActorTask].framesLeft) {
        battleModels[battleWorkC].transparency = 0;
        battleModels[battleWorkC].displayFlags |= HIDDEN;
        actorTasks[currentActorTask].state = -1;
        actorLooks[battleWorkC].fading = 0;
    } else {
        battleModels[battleWorkC].transparency += actorTasks[currentActorTask].fadeStep;
        battleModels[battleWorkC].red -= actorTasks[currentActorTask].redStep;
        battleModels[battleWorkC].green -= actorTasks[currentActorTask].greenStep;
        battleModels[battleWorkC].blue -= actorTasks[currentActorTask].blueStep;
        actorLooks[battleWorkC].fading = 1;
        actorTasks[currentActorTask].framesLeft--;
    }
}

/*
 * @routine battle 800B677C FadeActorInTask
 * WHAT IT DOES: The task that fades an actor in.
 * HOW: Makes the actor more solid by a step in each frame and brings its added colour back; at the end its parts are
 *      drawn solid again and its statuses are shown.
 * Entry: the current actor task. Exit: nothing. The list of actor tasks calls it.
 */
void FadeActorInTask(void)
{
    s32 i;

    battleWorkC = actorTasks[currentActorTask].value0;
    if (!actorTasks[currentActorTask].framesLeft) {
        battleModels[battleWorkC].transparency = 0;
        for (i = 0; i < battleModels[battleWorkC].partCount; i++) {
            battleModels[battleWorkC].renderFlags[i] &= ~SEE_THROUGH;
        }
        for (i = 0; i < actorWeapons[battleWorkC].parts.partCount; i++) {
            actorWeapons[battleWorkC].parts.renderFlags[i] &= ~SEE_THROUGH;
        }
        actorTasks[currentActorTask].state = -1;
        actorLooks[battleWorkC].fading = 0;
        battleModels[battleWorkC].requestFlags |= SHOW_STATUSES;
    } else {
        battleModels[battleWorkC].transparency -= actorTasks[currentActorTask].fadeStep;
        battleModels[battleWorkC].red += actorTasks[currentActorTask].redStep;
        battleModels[battleWorkC].green += actorTasks[currentActorTask].greenStep;
        battleModels[battleWorkC].blue += actorTasks[currentActorTask].blueStep;
        actorLooks[battleWorkC].fading = 1;
        actorTasks[currentActorTask].framesLeft--;
    }
}

/*
 * @routine battle 800B6B98 ResetActorLooks
 * WHAT IT DOES: Gives a row of actors the look they begin a battle with.
 * HOW: Solid, without added colour, in normal size and with the idle movement started again. An enemy can be hidden or
 *      not drawn at all by its formation.
 * Entry: the first actor, the one after the last. Exit: nothing.
 */
void ResetActorLooks(s32 from, s32 to)
{
    s32 i;

    for (i = from; i < to; i++) {
        battleModels[i].pulseTimer = 31;
        battleModels[i].transparency = 0;
        battleModels[i].red = 0;
        battleModels[i].green = 0;
        battleModels[i].blue = 0;
        battleModels[i].displayFlags = DRAWN;
        if (i >= 4) {
            if (!(formationShown.places[i - 4].startFlags & 4)) {
                battleModels[i].displayFlags &= ~DRAWN;
            }
            if (!(formationShown.places[i - 4].startFlags & 1)) {
                battleModels[i].displayFlags |= HIDDEN;
            }
        }
        battleModels[i].requestFlags = 0;
        battleModels[i].requestFlags |= RESTART_SCRIPT;
        battleModels[i].requestFlags &= ~0x08;
        battleModels[i].actionScript = 0;
        battleModels[i].scale = FULL_SIZE;
        actorLooks[i].scaleX = actorLooks[i].scaleY = actorLooks[i].scaleZ = FULL_SIZE;
        battleModels[i].scriptIdle = 1;
        actorLooks[i].speedState = 0;
    }
}
