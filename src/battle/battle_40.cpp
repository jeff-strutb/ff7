#include "game.h"

/* WHAT IT DOES: Starts the effect of Cait Sith's Transform, in which one member grows into a
 *      giant and the other two vanish.
 * HOW: A draw task makes the member bigger for 16 frames, and the others are told to fade out
 *      in 14.
 * Entry: the targets, which are not used, and the member that grows.
 * Exit: always 0. */
/* @implements 0x005D41B0 ff7 StartTransformLimitEffect */
int StartTransformLimitEffect(int targets, int actorArg)
{
    int task;

    task = StartEffectTask((int)WaitTransformEffect);
    effectTasks[task].x = 30;
    task = StartDrawTask((int)ScaleActorDrawTask);
    drawTasks[task].actor = actorArg;
    drawTasks[task].framesLeft = 16;
    drawTasks[task].frame = 256;
    actorFadeFrames = 14;
    PlayBattleSoundCentred(41);
    if (!actorArg) {
        secondActorChangeFlags = secondActorChangeFlags | 2;
        thirdActorChangeFlags = thirdActorChangeFlags | 2;
    }
    if (actorArg == 1) {
        battleActorStates[0].requestFlags = battleActorStates[0].requestFlags | 2;
        thirdActorChangeFlags = thirdActorChangeFlags | 2;
    }
    if (actorArg == 2) {
        battleActorStates[0].requestFlags = battleActorStates[0].requestFlags | 2;
        secondActorChangeFlags = secondActorChangeFlags | 2;
    }
    return 0;
}

/* WHAT IT DOES: Keeps the effect of Transform running for its 30 frames.
 * HOW: Counts down and ends the task at 0.
 * Entry: none; works on the running task.
 * Exit: nothing; the task is changed. */
/* @implements 0x005D42A1 ff7 WaitTransformEffect */
void WaitTransformEffect(void)
{
    if (!effectTasks[currentEffectTask].x) {
        effectTasks[currentEffectTask].state = 0xffff;
    }
    effectTasks[currentEffectTask].x--;
}
