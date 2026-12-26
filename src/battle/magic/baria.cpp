#include "game.h"

/* WHAT IT DOES: Loads the models of the spell Barrier.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for four models of the folder MAGIC/BARIA with keep kind 0: two shapes, each twice, the
 *      second time in a form that can fade.
 * Entry: nothing.
 * Exit: the set of Barrier is loaded. */
/* @implements 0x005B4260 ff7 LoadBarrierSpell */
void LoadBarrierSpell(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !barrierSpellSet) {
        myDrawingCount = 4;
        drawings = barrierSpellFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/BARIA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&barrierSpellSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Barrier.
 * HOW: Loads the models if needed, then starts the effect for the targets.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005B42F0 ff7 StartBarrierSpell */
void StartBarrierSpell(int targets, int caster)
{
    LoadBarrierSpell();
    StartBarrierSpellOnTargets(targets, caster);
}

/* WHAT IT DOES: Starts the barrier for each target and plays the sound.
 * HOW: Sets the size to 0x3000 and starts the targets 4 frames apart. The sound comes from the
 *      side of the targets.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005B430A ff7 StartBarrierSpellOnTargets */
void StartBarrierSpellOnTargets(int targets, int caster)
{
    barrierSpellSize = 0x3000;
    ForEachTarget(targets, caster, 4, (int)StartBarrierSpellOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 94);
}

/* WHAT IT DOES: Starts the barrier in front of one target.
 * HOW: Takes the middle of the body, goes forward by the radius of the body in the direction
 *      the target looks, and takes over the target's turn.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005B4349 ff7 StartBarrierSpellOnTarget */
void StartBarrierSpellOnTarget(int target)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunBarrierSpell)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 8));
    task->z -= PsxSin(battleActorStates[target].turnY) * battleActorStates[target].bodyRadius >> 12;
    task->stepX -= PsxCos(battleActorStates[target].turnY) * battleActorStates[target].bodyRadius >> 12;
    *(Block8 *)((char *)task + 16) = *(Block8 *)((char *)battleActorStates + target * 6892 + 350);
    task->x = target;
}

/* WHAT IT DOES: Task that builds the barrier in front of one target out of four quarters with
 *      two shapes each.
 * HOW: On the even frames 0 to 6 it starts the first shape of a quarter, on the odd frames 1 to
 *      7 the second. The quarters are the same models mirrored along x, along y or both, and go
 *      round in the order 0, 1, 3, 2. Each part gets the frame it was started on, so that all
 *      of them fade together. On frame 17 the target is hit and the task ends. It stops while
 *      the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005B4438 ff7 RunBarrierSpell */
void RunBarrierSpell(void)
{
    ShownEffectTask *quarter;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            quarter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBarrierSpellShapeA)];
            quarter->state = task->frame;
            quarter->valueD = 0;
            *(Block8 *)((char *)quarter + 16) = *(Block8 *)((char *)task + 16);
            *(Block8 *)((char *)quarter + 8) = *(Block8 *)((char *)task + 8);
        }
        if (task->frame == 2) {
            quarter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBarrierSpellShapeA)];
            quarter->state = task->frame;
            quarter->valueD = 1;
            *(Block8 *)((char *)quarter + 16) = *(Block8 *)((char *)task + 16);
            *(Block8 *)((char *)quarter + 8) = *(Block8 *)((char *)task + 8);
        }
        if (task->frame == 4) {
            quarter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBarrierSpellShapeA)];
            quarter->state = task->frame;
            quarter->valueD = 3;
            *(Block8 *)((char *)quarter + 16) = *(Block8 *)((char *)task + 16);
            *(Block8 *)((char *)quarter + 8) = *(Block8 *)((char *)task + 8);
        }
        if (task->frame == 6) {
            quarter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBarrierSpellShapeA)];
            quarter->state = task->frame;
            quarter->valueD = 2;
            *(Block8 *)((char *)quarter + 16) = *(Block8 *)((char *)task + 16);
            *(Block8 *)((char *)quarter + 8) = *(Block8 *)((char *)task + 8);
        }
        if (task->frame == 1) {
            quarter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBarrierSpellShapeB)];
            quarter->state = task->frame;
            quarter->valueD = 0;
            *(Block8 *)((char *)quarter + 16) = *(Block8 *)((char *)task + 16);
            *(Block8 *)((char *)quarter + 8) = *(Block8 *)((char *)task + 8);
        }
        if (task->frame == 3) {
            quarter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBarrierSpellShapeB)];
            quarter->state = task->frame;
            quarter->valueD = 1;
            *(Block8 *)((char *)quarter + 16) = *(Block8 *)((char *)task + 16);
            *(Block8 *)((char *)quarter + 8) = *(Block8 *)((char *)task + 8);
        }
        if (task->frame == 5) {
            quarter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBarrierSpellShapeB)];
            quarter->state = task->frame;
            quarter->valueD = 3;
            *(Block8 *)((char *)quarter + 16) = *(Block8 *)((char *)task + 16);
            *(Block8 *)((char *)quarter + 8) = *(Block8 *)((char *)task + 8);
        }
        if (task->frame == 7) {
            quarter = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBarrierSpellShapeB)];
            quarter->state = task->frame;
            quarter->valueD = 2;
            *(Block8 *)((char *)quarter + 16) = *(Block8 *)((char *)task + 16);
            *(Block8 *)((char *)quarter + 8) = *(Block8 *)((char *)task + 8);
        }
        if (task->frame == 17) {
            ShowTargetHit(task->x);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task that draws the first shape of one quarter of the barrier and lets it grow
 *      and fade at the end.
 * HOW: It stands at three quarters of the full size until frame 17 of the whole barrier. Then
 *      for 8 frames it grows to one and a half times the full size and fades, with the form of
 *      the model that can fade. The model is put 500 units before its middle, turned as the
 *      target is.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005B47AA ff7 RunBarrierSpellShapeA */
void RunBarrierSpellShapeA(void)
{
    int thisFade;
    int modelFlagsHere;
    PsxTurnMatrix *matrix;
    MovingEffectTask *task;
    int theEndFrame;
    ScaleWork *scale;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    scale = (ScaleWork *)((int)matrix + 30);
    theEndFrame = task->frame + task->state + (-17);
    if (theEndFrame < 0) {
        scale->scaleZ = barrierSpellSize * 0xc00 >> 12;
        scale->scaleY = scale->scaleZ;
        scale->scaleX = scale->scaleY;
        thisFade = 0;
        modelFlagsHere = *(u16 *)&task->valueD;
        barrierSpellRequestA = GetDrawingOfSet(0, barrierSpellSet);
    } else {
        if (theEndFrame >= 8) {
            task->state = 0xffff;
            return;
        }
        modelFlagsHere = *(u16 *)&task->valueD | 8;
        scale->scaleZ = (theEndFrame * 0xc00 / 8 + 0xc00) * barrierSpellSize >> 12;
        scale->scaleY = scale->scaleZ;
        scale->scaleX = scale->scaleY;
        thisFade = (theEndFrame << 12) / 8;
        barrierSpellRequestA = GetDrawingOfSet(2, barrierSpellSet);
    }
    PsxSetFarColour(0, 0, 0);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 16), (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    PsxApplyMatrix((PsxMatrix *)matrix, (EffectScratchVector *)barrierSpellOffsetA, (PsxVectorResult *)((int)matrix + 18));
    matrix->transX += task->z;
    matrix->transY += task->valueA;
    matrix->transZ += task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    barrierSpellFlagsA = modelFlagsHere | 0x80;
    barrierSpellFadeA = thisFade;
    barrierSpellPacket = DrawEffectModel((ModelDrawRequest *)&barrierSpellRequestA, battleOrderingTable + 112, 12, barrierSpellPacket);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Task that draws the second shape of one quarter of the barrier, which grows out
 *      of nothing in 6 frames.
 * HOW: The place is worked out with the size of the first shape, so that both stay together
 *      while this one grows. From frame 17 of the whole barrier it grows and fades for 8 frames
 *      as the first shape does.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005B49E6 ff7 RunBarrierSpellShapeB */
void RunBarrierSpellShapeB(void)
{
    int thisFade;
    int modelFlagsHere;
    PsxMatrix *myPlaceMatrix;
    PsxTurnMatrix *matrix;
    ScaleWork *placeScale;
    MovingEffectTask *task;
    int theEndFrame;
    ScaleWork *scale;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    myPlaceMatrix = (PsxMatrix *)((int)matrix + 30);
    scale = (ScaleWork *)((int)myPlaceMatrix + 30);
    placeScale = (ScaleWork *)((int)scale + 16);
    theEndFrame = task->frame + task->state + (-17);
    if (theEndFrame < 0) {
        if (task->frame < 6) {
            scale->scaleZ = task->frame * 0xc00 / 6 * barrierSpellSize >> 12;
            scale->scaleY = scale->scaleZ;
            scale->scaleX = scale->scaleY;
        } else {
            scale->scaleZ = barrierSpellSize * 0xc00 >> 12;
            scale->scaleY = scale->scaleZ;
            scale->scaleX = scale->scaleY;
        }
        placeScale->scaleZ = barrierSpellSize * 0xc00 >> 12;
        placeScale->scaleY = placeScale->scaleZ;
        placeScale->scaleX = placeScale->scaleY;
        modelFlagsHere = *(u16 *)&task->valueD;
        thisFade = 0;
        barrierSpellRequestB = GetDrawingOfSet(1, barrierSpellSet);
    } else {
        if (theEndFrame >= 8) {
            task->state = 0xffff;
            return;
        }
        modelFlagsHere = *(u16 *)&task->valueD | 8;
        placeScale->scaleZ = (theEndFrame * 0xc00 / 8 + 0xc00) * barrierSpellSize >> 12;
        placeScale->scaleY = placeScale->scaleZ;
        placeScale->scaleX = placeScale->scaleY;
        scale->scaleZ = placeScale->scaleX;
        scale->scaleY = scale->scaleZ;
        scale->scaleX = scale->scaleY;
        thisFade = (theEndFrame << 12) / 8;
        barrierSpellRequestB = GetDrawingOfSet(3, barrierSpellSet);
    }
    PsxSetFarColour(0, 0, 0);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)task + 16), (PsxMatrix *)matrix);
    *(Block30 *)myPlaceMatrix = *(Block30 *)matrix;
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    PsxScaleMatrix(myPlaceMatrix, placeScale);
    PsxApplyMatrix(myPlaceMatrix, (EffectScratchVector *)barrierSpellOffsetB, (PsxVectorResult *)((int)matrix + 18));
    matrix->transX += task->z;
    matrix->transY += task->valueA;
    matrix->transZ += task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    barrierSpellFlagsB = modelFlagsHere | 0x80;
    barrierSpellFadeB = thisFade;
    barrierSpellPacket = DrawEffectModel((ModelDrawRequest *)&barrierSpellRequestB, battleOrderingTable + 112, 12, barrierSpellPacket);
    if (!battlePaused) {
        task->frame++;
    }
}
