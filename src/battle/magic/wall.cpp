#include "game.h"

/* WHAT IT DOES: Loads the one model of the spell Wall.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/WALL with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Wall is loaded. */
/* @implements 0x00457380 ff7 LoadWallEffect */
void LoadWallEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !wallDrawings) {
        fileCount = 1;
        files = wallFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/WALL", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&wallDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Wall.
 * HOW: Loads the model if needed and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00457410 ff7 StartWallEffect */
void StartWallEffect(int targets, int caster)
{
    LoadWallEffect();
    StartWallTasks(targets, caster);
}

/* WHAT IT DOES: Starts Wall on all targets at once and plays its sound in the middle.
 * HOW: Sets the common size to one and a half times the model and the lowest fade to a half.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x0045742A ff7 StartWallTasks */
void StartWallTasks(int targets, int caster)
{
    wallSize = 0x1800;
    wallFadeFloor = 0x800;
    ForEachTarget(targets, caster, 0, (int)StartWallOnTarget);
    PlayEffectSound(32, 64, 68);
}

/* WHAT IT DOES: Starts the wall in front of one target.
 * HOW: The place is the body part effects are aimed at, moved by the target's radius the way
 *      the target looks. The wall takes the target's turn.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x00457468 ff7 StartWallOnTarget */
void StartWallOnTarget(int target)
{
    ShownEffectTask *task;
    ActorState *state;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunWall)];
    state = &battleActorStates[target];
    GetActorBonePosition(target, state->centerPart, (PointWork *)((int)task + 4));
    task->x -= PsxSin(state->turnY) * state->bodyRadius >> 12;
    task->z -= PsxCos(state->turnY) * state->bodyRadius >> 12;
    *(Block8 *)((char *)task + 12) = *(Block8 *)((char *)state + 350);
    task->valueC = target;
}

/* WHAT IT DOES: Starts the wall and two echoes of it, and shows the hit.
 * HOW: Frame 0 starts the wall, frames 4 and 8 an echo. The hit is shown on frame 16 and the
 *      task ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0045753F ff7 RunWall */
void RunWall(void)
{
    int part;
    ShownEffectTask *theTask;

    theTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!theTask->frame) {
            part = StartEffectTask((int)DrawWall) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)part + 12) = *(Block8 *)((char *)theTask + 12);
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)theTask + 4);
        }
        if (theTask->frame == 4) {
            part = StartEffectTask((int)DrawWallEcho) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)part + 12) = *(Block8 *)((char *)theTask + 12);
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)theTask + 4);
        }
        if (theTask->frame == 8) {
            part = StartEffectTask((int)DrawWallEcho) * 32 + (int)&effectTasks[0].state;
            *(Block8 *)((char *)part + 12) = *(Block8 *)((char *)theTask + 12);
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)theTask + 4);
        }
        if (theTask->frame == 16) {
            ShowTargetHit(theTask->valueC);
            theTask->state = 0xffff;
        }
        theTask->frame++;
    }
}

/* WHAT IT DOES: Draws the wall, which closes in on its place and fades.
 * HOW: Shrinks from three times the common size to that size over 16 frames. Appears out of
 *      black over 8 frames, stays until frame 24 and fades to black again; the task ends on
 *      frame 32. It never gets brighter than half, as the lowest fade is worked in.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00457684 ff7 DrawWall */
void DrawWall(void)
{
    int curDarkness;
    int matrix[4];
    int myMatrixShift[2];
    int matrixDepth[2];
    int thisScale;
    EffectTask *wall;
    int time;
    int curScaleX;
    int myScaleY;
    int scaleZ;
    int unusedKept;

    wall = &effectTasks[currentEffectTask];
    wallModel = GetDrawingOfSet(0, wallDrawings);
    if (wall->frame < 16) {
        thisScale = wall->frame * -0x2000 / 16 + 0x3000;
    } else {
        thisScale = 0x1000;
    }
    scaleZ = thisScale * wallSize >> 12;
    myScaleY = scaleZ;
    curScaleX = myScaleY;
    time = wall->frame;
    if (time < 8) {
        curDarkness = 0x1000 - (time << 12) / 8;
    } else {
        time -= 8;
        if (time < 16) {
            curDarkness = 0;
        } else {
            time -= 16;
            if (time < 8) {
                curDarkness = (time << 12) / 8;
            }
        }
    }
    curDarkness += (0x1000 - curDarkness) * wallFadeFloor >> 12;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)wall + 12), (PsxMatrix *)matrix);
    *(int *)((char *)myMatrixShift + 2) = wall->x;
    *(int *)((char *)myMatrixShift + 6) = wall->y;
    *(int *)((char *)matrixDepth + 2) = wall->z;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&curScaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    wallFade = curDarkness;
    wallPacketPointer = DrawEffectModel((ModelDrawRequest *)&wallModel, battleOrderingTable + 112, 12, wallPacketPointer);
    if (!battlePaused) {
        wall->frame++;
        if (wall->frame >= 32) {
            wall->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of an echo of the wall, which would close in like the wall and fade at
 *      once.
 * HOW: Shrinks from three times the common size to that size over 16 frames, out of black for 8
 *      frames and back in 8. Its request never gets a model, so nothing is seen of it.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00457860 ff7 DrawWallEcho */
void DrawWallEcho(void)
{
    int curDarkness;
    int matrix[4];
    int myMatrixShift[2];
    int matrixDepth[2];
    EffectTask *echo;
    int time;
    int curScaleX;
    int myScaleY;
    int scaleZ;
    int unusedKept;

    echo = &effectTasks[currentEffectTask];
    scaleZ = (echo->frame * -0x2000 / 16 + 0x3000) * wallSize >> 12;
    myScaleY = scaleZ;
    curScaleX = myScaleY;
    time = echo->frame;
    if (time < 8) {
        curDarkness = 0x1000 - (time << 12) / 8;
    } else {
        time -= 8;
        if (time < 8) {
            curDarkness = (time << 12) / 8;
        }
    }
    curDarkness += (0x1000 - curDarkness) * wallFadeFloor >> 12;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)echo + 12), (PsxMatrix *)matrix);
    *(int *)((char *)myMatrixShift + 2) = echo->x;
    *(int *)((char *)myMatrixShift + 6) = echo->y;
    *(int *)((char *)matrixDepth + 2) = echo->z;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&curScaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    wallEchoFade = curDarkness;
    wallPacketPointer = DrawEffectModel((ModelDrawRequest *)wallEchoRequest, battleOrderingTable + 112, 12, wallPacketPointer);
    if (!battlePaused) {
        echo->frame++;
        if (echo->frame >= 16) {
            echo->state = 0xffff;
        }
    }
}
