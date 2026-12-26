#include "game.h"

/* WHAT IT DOES: Starts the effect of a Remedy.
 * HOW: Hands its values on.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the effect is started. */
/* @implements 0x005D69E0 ff7 StartRemedyEffect */
void StartRemedyEffect(int targets, int actor)
{
    StartRemedyTargets(targets, actor);
}

/* WHAT IT DOES: Starts the bursts of a Remedy on every target.
 * HOW: A single target gets six sparkles a frame, several get three each. With more than three
 *      targets there is a pause of 10 frames between them. No target counts as having a
 *      barrier.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D69F5 ff7 StartRemedyTargets */
void StartRemedyTargets(int targets, int actor)
{
    int count;

    count = CountTargets(targets);
    remedySparkleCount = count - 1 ? 3 : 6;
    ForEachTarget(targets, actor, count <= 3 ? 0 : 10, (int)StartRemedyBurst);
    barrierTargets = 0;
}

/* WHAT IT DOES: Starts the burst of a Remedy on one target and plays its sound.
 * HOW: Keeps the target and the place of its middle in the task.
 * Entry: the target.
 * Exit: nothing; the task is started. */
/* @implements 0x005D6A51 ff7 StartRemedyBurst */
void StartRemedyBurst(int target)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)ThrowRemedySparkles)];
    task->x = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 8));
    task->valueA = 0;
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 8)), 139);
}

/* WHAT IT DOES: Throws sparkles out of the middle of a target for 10 frames.
 * HOW: The sparkles of one frame are spread evenly around the circle from a random angle on.
 *      Size, speed and spin are random. Then the target is told that it was hit.
 * Entry: none; works on the running task.
 * Exit: nothing; the task and new sparkle tasks are changed. */
/* @implements 0x005D6ACB ff7 ThrowRemedySparkles */
void ThrowRemedySparkles(void)
{
    ShownEffectTask *sparkle;
    EffectScratchWork *notUsed;
    int i;
    int unused;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    notUsed = (EffectScratchWork *)GetScratchpad(0);
    if (battlePaused) {
    } else {
        if (oneTask->frame < 10) {
            remedySparkleAngleY = rand() & 0xfff;
            for (i = 0; i < remedySparkleCount; i++) {
                sparkle = (ShownEffectTask *)&effectTasks[StartEffectTask((int)MoveRemedySparkle)];
                *(Block8 *)((char *)sparkle + 8) = *(Block8 *)((char *)oneTask + 8);
                sparkle->stepD = rand() % 0x2000 + 0x1000;
                *(Block8 *)((char *)sparkle + 16) = *(Block8 *)remedySparkleAngles;
                sparkle->valueD = (rand() % 400 + 100) * 16;
                sparkle->valueE = rand() % 100 - 50;
                remedySparkleAngleY += 0x1000 / remedySparkleCount;
            }
        } else {
            ShowTargetHit(oneTask->x);
            oneTask->state = 0xffff;
        }
        oneTask->frame++;
    }
}

/* WHAT IT DOES: Draws one sparkle of a Remedy and moves it on.
 * HOW: Draws the picture of the frame, then turns the speed by the angles of the sparkle and
 *      adds a sixteenth of it to the place. The speed goes down by an eighth each frame, and
 *      one angle swings towards a quarter turn, so the way bends. Ends after 17 frames.
 * Entry: none; works on the running task.
 * Exit: nothing; the sparkle is drawn and moved. */
/* @implements 0x005D6C26 ff7 MoveRemedySparkle */
void MoveRemedySparkle(void)
{
    PsxMatrix *turnMatrix;
    PointWork *step;
    MovingEffectTask *task;
    int unused;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    step = (PointWork *)GetScratchpad(0);
    turnMatrix = (PsxMatrix *)((int)step + 8);
    remedySpriteColumn = remedySparkleColumns[task->frame];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->stepD, 0);
    remedySpriteTexture = GetBattleTexture(1, battleResources);
    DrawEffectSprite((SpriteRectRequest *)remedySprite, battleOrderingTable + 112, 12, 0);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 17) {
            task->state = 0xffff;
        } else {
            step->x = task->valueD;
            step->y = 0;
            step->z = 0;
            PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 16), turnMatrix);
            PsxApplyMatrixSV(turnMatrix, (EffectScratchVector *)step, step);
            task->z += step->x >> 4;
            task->valueA += step->y >> 4;
            task->stepX += step->z >> 4;
            task->valueD -= task->valueD >> 3;
            task->valueC += -0x400 - task->valueC >> 2;
            task->stepZ += task->target;
        }
    }
}
