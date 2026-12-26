#include "game.h"

/* WHAT IT DOES: Loads the models of the spell Break.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for four models of the folder MAGIC/BREAK with keep kind 0: the whirl, the stone twice,
 *      the second time in a form that can fade, and the last gust.
 * Entry: nothing.
 * Exit: the set of Break is loaded. */
/* @implements 0x005A1CD0 ff7 LoadBreakEffect */
void LoadBreakEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !breakSet) {
        myDrawingCount = 4;
        drawings = breakFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/BREAK", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&breakSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Break.
 * HOW: Loads the models if needed, starts all targets on the same frame and plays the sound
 *      from the side of the targets.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A1D60 ff7 StartBreakEffect */
void StartBreakEffect(int targets, int caster)
{
    LoadBreakEffect();
    ForEachTarget(targets, caster, 0, (int)StartBreakOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 85);
}

/* WHAT IT DOES: Starts the effect of Break on one target.
 * HOW: The effect stands at the middle of the body and takes half of the target's radius as its
 *      size. The target is kept in the word that tells a task to end.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005A1D9A ff7 StartBreakOnTarget */
void StartBreakOnTarget(int target)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunBreakEffect)];
    task->state = target;
    task->stepX = GetActorScaledRadius(target) / 2;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
}

/* WHAT IT DOES: Task that starts the parts of Break on one target: a whirl, the stone and a
 *      gust.
 * HOW: The whirl starts on frame 0, the stone on frame 15, the gust on frame 20; all stand on
 *      the ground and have the size of the target. On frame 20 the target is hit and the task
 *      ends. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A1E03 ff7 RunBreakEffect */
void RunBreakEffect(void)
{
    EffectTask *part;
    EffectTask *breakTask;

    breakTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!breakTask->frame) {
            part = &effectTasks[StartEffectTask((int)RunBreakWhirl)];
            part->x = breakTask->x;
            part->y = 0;
            part->z = breakTask->z;
            part->stepX = breakTask->stepX;
        }
        if (breakTask->frame == 15) {
            part = &effectTasks[StartEffectTask((int)RunBreakStone)];
            part->x = breakTask->x;
            part->y = 0;
            part->z = breakTask->z;
            part->stepX = breakTask->stepX;
        }
        if (breakTask->frame == 20) {
            part = &effectTasks[StartEffectTask((int)RunBreakGust)];
            part->x = breakTask->x;
            part->y = 0;
            part->z = breakTask->z;
            part->stepX = breakTask->stepX;
        }
        if (breakTask->frame == 20) {
            ShowTargetHit(breakTask->state);
        }
        if (breakTask->frame == 20) {
            breakTask->state = 0xffff;
        }
        breakTask->frame++;
    }
}

/* WHAT IT DOES: Task that draws the whirl of Break, which turns and grows out of the ground.
 * HOW: The height grows from 0, the width from a small size; both go with the size of the
 *      target and are held to 0x7FFF. From frame 15 it fades in 10 frames and ends. The angle
 *      belongs to all whirls: it goes back by 192 for each whirl that is drawn, so that several
 *      targets make them turn faster.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A1F80 ff7 RunBreakWhirl */
void RunBreakWhirl(void)
{
    PsxTurnMatrix *matrix;
    EffectTask *task;
    int phaseFrame;
    ScaleWork *scale;

    task = &effectTasks[currentEffectTask];
    breakWhirlRequest = GetDrawingOfSet(0, breakSet);
    matrix = (PsxTurnMatrix *)GetScratchpad(0);
    scale = (ScaleWork *)((int)matrix + 30);
    scale->scaleZ = (task->frame * 848 / 25 + 256) * task->stepX >> 12;
    scale->scaleX = scale->scaleZ;
    scale->scaleY = task->frame * 896 / 25 * task->stepX >> 12;
    if (scale->scaleZ > 0x7fff) {
        scale->scaleZ = 0x7fff;
    }
    if (scale->scaleY > 0x7fff) {
        scale->scaleY = 0x7fff;
    }
    phaseFrame = task->frame;
    if (phaseFrame < 15) {
        breakWhirlFade = 128;
    } else {
        phaseFrame -= 15;
        if (phaseFrame < 10) {
            breakWhirlFade = phaseFrame * -128 / 10 + 128;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)breakWhirlTurn, (PsxMatrix *)matrix);
    matrix->transX = task->x;
    matrix->transY = task->y;
    matrix->transZ = task->z;
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    breakPacketPointer = DrawEffectModel((ModelDrawRequest *)&breakWhirlRequest, battleOrderingTable + 112, 12, breakPacketPointer);
    if (!battlePaused) {
        breakWhirlTurnY -= 192;
        task->frame++;
    }
}

/* WHAT IT DOES: Task that draws the stone around the target of Break.
 * HOW: It comes out of nothing in 5 frames, stands solid for 15 and vanishes in 10; then the
 *      task ends. While it fades the second form of the model is drawn. The size goes with the
 *      target and is held to 0x7FFF.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A2170 ff7 RunBreakStone */
void RunBreakStone(void)
{
    int heldSize;
    EffectScratchWork *matrix;
    int size;
    EffectTask *stone;
    int ownPhaseFrame;
    ScaleWork *scale;

    stone = &effectTasks[currentEffectTask];
    matrix = (EffectScratchWork *)GetScratchpad(0);
    scale = (ScaleWork *)((int)matrix + 30);
    ownPhaseFrame = stone->frame;
    if (ownPhaseFrame < 5) {
        breakStoneFlags = 136;
        breakStoneFade = ownPhaseFrame * -0x1000 / 5 + 0x1000;
        breakStoneRequest = GetDrawingOfSet(2, breakSet);
    } else {
        ownPhaseFrame -= 5;
        if (ownPhaseFrame < 15) {
            breakStoneFlags = 128;
            breakStoneFade = 0;
            breakStoneRequest = GetDrawingOfSet(1, breakSet);
        } else {
            ownPhaseFrame -= 15;
            if (ownPhaseFrame < 10) {
                breakStoneFlags = 136;
                breakStoneFade = (ownPhaseFrame << 12) / 10;
                breakStoneRequest = GetDrawingOfSet(2, breakSet);
            } else {
                stone->state = 0xffff;
                return;
            }
        }
    }
    size = stone->stepX * 768 >> 12;
    if (size <= 0x7fff) {
        heldSize = size;
    } else {
        heldSize = 0x7fff;
    }
    scale->scaleZ = heldSize;
    scale->scaleY = heldSize;
    scale->scaleX = heldSize;
    breakStoneX = stone->x;
    breakStoneZ = stone->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, breakStoneMatrix, (PsxMatrixNode *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, scale);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    breakPacketPointer = DrawEffectModel((ModelDrawRequest *)&breakStoneRequest, battleOrderingTable + 112, 12, breakPacketPointer);
    if (!battlePaused) {
        stone->frame++;
    }
}

/* WHAT IT DOES: Task that draws the last gust of Break, which spreads over the ground and
 *      fades.
 * HOW: Grows along x and z for 20 frames, held to 0x7FFF, while it fades to nothing; then the
 *      task ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A235E ff7 RunBreakGust */
void RunBreakGust(void)
{
    EffectScratchWork *matrix;
    int curGustSize;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    breakGustRequest = GetDrawingOfSet(3, breakSet);
    matrix = (EffectScratchWork *)GetScratchpad(0);
    curGustSize = (task->frame * 0x1100 / 20 + 0x400) * task->stepX >> 12;
    breakGustScaleZ = curGustSize <= 0x7fff ? curGustSize : 0x7fff;
    breakGustMatrix = breakGustScaleZ;
    breakGustX = task->x;
    breakGustZ = task->z;
    phaseFrame = task->frame;
    if (phaseFrame < 0) {
        breakGustFade = 0;
    } else {
        phaseFrame = phaseFrame;
        if (phaseFrame < 20) {
            breakGustFade = (phaseFrame << 12) / 20;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PsxSetFarColour(0, 0, 0);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&breakGustMatrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    breakPacketPointer = DrawEffectModel((ModelDrawRequest *)&breakGustRequest, battleOrderingTable + 112, 12, breakPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}
