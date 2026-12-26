#include "game.h"

/* WHAT IT DOES: Loads the three models of the spell Stop.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the files of the folder MAGIC/STOP with keep kind 0.
 * Entry: nothing.
 * Exit: the drawing set of Stop is loaded. */
/* @implements 0x005806C0 ff7 LoadStopEffect */
void LoadStopEffect(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestRoom[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !stopDrawings) {
        fileCount = 3;
        files = stopFiles;
        resourcePart = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("MAGIC/STOP", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&stopDrawings, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Stop.
 * HOW: Hands over to the routine that starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00580750 ff7 StartStopEffect */
void StartStopEffect(int targets, int caster)
{
    StartStopTasks(targets, caster);
}

/* WHAT IT DOES: Starts Stop on every target of the spell and plays its sound.
 * HOW: Loads the models if needed. The targets follow each other with a pause of one frame. One
 *      task changes the packet buffer of the effects each frame. The sound comes from the side
 *      where the targets stand.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00580765 ff7 StartStopTasks */
void StartStopTasks(int targets, int caster)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    LoadStopEffect();
    ForEachTarget(targets, caster, 1, (int)StartStopOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 87);
}

/* WHAT IT DOES: Starts the clock of Stop in front of one target: a face, and on each side of it
 *      a see-through second model and a hand.
 * HOW: The face stands the target's radius plus 256 away, 1900 at most. The second models stand
 *      a fifth of that nearer and farther, the hands 264 thousandths. All parts come together
 *      again in ten steps at the end. The sizes follow the same length, held at 1266; the hands
 *      start at twice their size.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x005807BC ff7 StartStopOnTarget */
void StartStopOnTarget(int actor)
{
    MovingEffectTask *clockFace;
    MovingEffectTask *part;
    int sizeBase;
    int distance;

    clockFace = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawStopClockFace)];
    GetActorBonePosition(actor, battleActorStates[actor].centerPart, (PointWork *)((int)clockFace + 4));
    clockFace->stepX = 0;
    clockFace->stepY = battleActorStates[actor].turnY;
    distance = battleActorStates[actor].bodyRadius + 256;
    if (distance > 0x76c) {
        distance = 0x76c;
    }
    clockFace->stepZ = distance;
    if (distance > 0x4f2) {
        distance = 0x4f2;
    }
    sizeBase = distance << 12;
    clockFace->valueC = 0;
    clockFace->stepD = sizeBase / 1000;
    clockFace->stepC = clockFace->stepD;
    clockFace->stepC = clockFace->stepC / 4;
    clockFace->stepD = clockFace->stepD / 10;
    clockFace->target = actor;
    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawStopSecondModel)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)clockFace + 4);
    part->stepX = 0;
    part->stepY = clockFace->stepY;
    part->valueB = distance * 200 / 1000;
    part->stepZ = clockFace->stepZ + part->valueB;
    part->valueB = part->valueB / 10;
    part->valueC = 0;
    part->stepD = sizeBase / 0x460;
    part->stepC = part->stepD;
    part->stepC = part->stepC / 8;
    part->stepD = part->stepD / 10;
    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawStopHand)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)clockFace + 4);
    part->stepX = 0x800;
    part->stepY = clockFace->stepY;
    part->valueB = distance * 264 / 1000;
    part->stepZ = clockFace->stepZ + part->valueB;
    part->valueB = part->valueB / 10;
    part->stepD = sizeBase / 1000;
    part->valueC = part->stepD;
    part->stepC = part->valueC / 8;
    part->valueC <<= 1;
    part->valueD = part->valueC;
    part->stepD = part->stepD / 10;
    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawStopSecondModel)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)clockFace + 4);
    part->stepX = 0;
    part->stepY = clockFace->stepY;
    part->valueB = distance * 200 / 1000;
    part->stepZ = clockFace->stepZ - part->valueB;
    part->valueB = part->valueB / 10;
    part->valueC = 0;
    part->stepD = sizeBase / 0x460;
    part->stepC = part->stepD;
    part->stepC = part->stepC / 8;
    part->stepD = part->stepD / 10;
    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawStopHand)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)clockFace + 4);
    part->stepX = 0x800;
    part->stepY = clockFace->stepY;
    part->valueB = distance * 264 / 1000;
    part->stepZ = clockFace->stepZ - part->valueB;
    part->valueB = part->valueB / 10;
    part->stepD = sizeBase / 1000;
    part->valueC = part->stepD;
    part->stepC = part->valueC / 8;
    part->valueC <<= 1;
    part->valueD = part->valueC;
    part->stepD = part->stepD / 10;
}

/* WHAT IT DOES: Draws the face of the clock of Stop.
 * HOW: Grows for 4 frames and stands until frame 25, when the hit is shown. Then it tips over
 *      and shrinks for ten frames; the task ends on frame 35. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00580C7C ff7 DrawStopClockFace */
void DrawStopClockFace(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *clockFace;
    s16 ahead[2];
    s16 aheadZ;
    int unusedWord;
    int facingMatrix[8];
    int curMatrix[4];
    int matrixShiftHere[1];
    int shiftYZSpace[2];
    int notUsed;
    s16 facing[2];
    s16 theFacingZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    clockFace = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = clockFace->stepY;
    angleZ = clockFace->stepX;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curMatrix);
    facing[0] = 0;
    facing[1] = clockFace->stepY;
    theFacingZ = 0;
    PsxRotMatrix((EffectScratchVector *)facing, (PsxTurnMatrix *)facingMatrix);
    ahead[0] = 0;
    ahead[1] = 0;
    aheadZ = -clockFace->stepZ;
    PsxApplyMatrix((PsxMatrix *)facingMatrix, (EffectScratchVector *)ahead, (PsxVectorResult *)((char *)matrixShiftHere + 2));
    *(int *)((char *)matrixShiftHere + 2) += clockFace->x;
    *(int *)((char *)shiftYZSpace + 2) += clockFace->y;
    *(int *)((char *)shiftYZSpace + 6) += clockFace->z;
    scaleZ = clockFace->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)stopModelRequest;
    request->model = GetDrawingOfSet(1, stopDrawings);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (clockFace->frame >= 35) {
        clockFace->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (clockFace->frame == 25) {
            ShowTargetHit(clockFace->target);
        }
        if (clockFace->frame < 4) {
            clockFace->valueC += clockFace->stepC;
        }
        if (clockFace->frame >= 25) {
            clockFace->stepX += 128;
            clockFace->valueC -= clockFace->stepD;
        }
        clockFace->frame++;
    }
}

/* WHAT IT DOES: Draws the see-through second model of the clock of Stop, before or behind the
 *      face.
 * HOW: Waits 3 frames and grows until frame 11. From frame 25 it tips over, shrinks and moves
 *      to the face; the task ends on frame 35. The waiting frames are counted in the same
 *      number. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00580EAE ff7 DrawStopSecondModel */
void DrawStopSecondModel(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 ahead[2];
    s16 aheadZ;
    int unusedWord;
    int facingMatrix[8];
    int curMatrix[4];
    int matrixShiftHere[1];
    int shiftYZSpace[2];
    int notUsed[2];
    s16 facing[2];
    s16 theFacingZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame < 3) {
        if (!battlePaused) {
            task->frame++;
        }
    } else {
        theTurn[0] = 0;
        theTurn[1] = task->stepY;
        angleZ = task->stepX;
        PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curMatrix);
        facing[0] = 0;
        facing[1] = task->stepY;
        theFacingZ = 0;
        PsxRotMatrix((EffectScratchVector *)facing, (PsxTurnMatrix *)facingMatrix);
        ahead[0] = 0;
        ahead[1] = 0;
        aheadZ = -task->stepZ;
        PsxApplyMatrix((PsxMatrix *)facingMatrix, (EffectScratchVector *)ahead, (PsxVectorResult *)((char *)matrixShiftHere + 2));
        *(int *)((char *)matrixShiftHere + 2) += task->x;
        *(int *)((char *)shiftYZSpace + 2) += task->y;
        *(int *)((char *)shiftYZSpace + 6) += task->z;
        scaleZ = task->valueC;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
        request = (ModelDrawRequest *)stopModelRequest;
        request->model = GetDrawingOfSet(2, stopDrawings);
        request->flags = 40;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 32;
        request->palette = 0;
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
        if (task->frame >= 35) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            if (task->frame < 11) {
                task->valueC += task->stepC;
            }
            if (task->frame >= 25) {
                task->stepX += 128;
                task->valueC -= task->stepD;
                task->stepZ -= task->valueB;
            }
            task->frame++;
        }
    }
}

/* WHAT IT DOES: Draws a hand of the clock of Stop with the shadows it leaves behind while it
 *      turns.
 * HOW: Waits 15 frames. Until frame 23 it turns by a sixteenth of a circle each frame and
 *      shrinks from twice its size to its size. Four fainter copies follow at fixed angles
 *      behind it; they are drawn only while they are in the second half of the circle, one step
 *      larger than the hand. From frame 25 it tips on, shrinks and moves to the face; the task
 *      ends on frame 35. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00581105 ff7 DrawStopHand */
void DrawStopHand(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *task;
    s16 ahead[2];
    s16 aheadZ;
    int unusedWord;
    int oneValue;
    int i;
    int facingMatrix[8];
    int curMatrix[4];
    int matrixShiftHere[1];
    int shiftYZSpace[2];
    int notUsed[2];
    s16 facing[2];
    s16 theFacingZ;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame < 15) {
        if (!battlePaused) {
            task->frame++;
        }
    } else {
        theTurn[0] = 0;
        theTurn[1] = task->stepY;
        angleZ = task->stepX;
        PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curMatrix);
        facing[0] = 0;
        facing[1] = task->stepY;
        theFacingZ = 0;
        PsxRotMatrix((EffectScratchVector *)facing, (PsxTurnMatrix *)facingMatrix);
        ahead[0] = 0;
        ahead[1] = 0;
        aheadZ = -task->stepZ;
        PsxApplyMatrix((PsxMatrix *)facingMatrix, (EffectScratchVector *)ahead, (PsxVectorResult *)((char *)matrixShiftHere + 2));
        *(int *)((char *)matrixShiftHere + 2) += task->x;
        *(int *)((char *)shiftYZSpace + 2) += task->y;
        *(int *)((char *)shiftYZSpace + 6) += task->z;
        scaleZ = task->valueC;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)facingMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)facingMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)facingMatrix);
        request = (ModelDrawRequest *)stopModelRequest;
        request->model = GetDrawingOfSet(0, stopDrawings);
        request->flags = 160;
        request->textureScroll = 0;
        request->fade = 0;
        request->texturePage = 0;
        request->palette = 0;
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
        request->flags = 168;
        for (i = 0; i < 4; i++) {
            oneValue = stopTrailAngles[i] + (task->frame - 15) * 256;
            if (oneValue < 0x800 || oneValue >= 0x1000) {
                continue;
            }
            angleZ = oneValue;
            PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)curMatrix);
            oneValue = scaleX + task->stepC;
            oneValue = oneValue > task->valueD ? task->valueD : oneValue;
            scaleZ = oneValue;
            curScaleY = scaleZ;
            scaleX = curScaleY;
            PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
            PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)facingMatrix);
            PsxSetRotMatrix((PsxTurnMatrix *)facingMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)facingMatrix);
            PsxSetFarColour(0, 0, 0);
            request->fade = stopTrailFades[i];
            effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
        }
        if (task->frame >= 35) {
            task->state = 0xffff;
        }
        if (battlePaused) {
        } else {
            if (task->frame < 23) {
                task->stepX += 256;
                task->valueC -= task->stepC;
            }
            if (task->frame >= 25) {
                task->stepX += 128;
                task->valueC -= task->stepD;
                task->stepZ -= task->valueB;
            }
            task->frame++;
        }
    }
}
