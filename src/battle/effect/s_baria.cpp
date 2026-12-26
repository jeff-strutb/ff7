#include "game.h"

/* WHAT IT DOES: Loads the models of the barriers that flash up in front of an actor.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the three models of the folder EFFECT/S_BARIA, the barrier, the magic barrier and
 *      the reflecting one, with keep kind 1.
 * Entry: nothing.
 * Exit: the set of the barriers is loaded. */
/* @implements 0x00438BF0 ff7 LoadBarrierEffects */
void LoadBarrierEffects(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !barrierSet) {
        myDrawingCount = 3;
        drawings = barrierFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 1;
        setOptions->folder = MakeBattleDataPath("EFFECT/S_BARIA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&barrierSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Shows the barrier of an actor for a moment, when the first of the two barrier
 *      flags of a target is set.
 * HOW: Loads the models if needed, sets the drawing flags to 0x88 and starts the first model.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00438C80 ff7 StartBarrierFlash */
void StartBarrierFlash(int actor)
{
    LoadBarrierEffects();
    barrierModelFlags = 136;
    StartBarrierTask(actor, 0);
}

/* WHAT IT DOES: Starts the draw task that shows one of the three barrier models on an actor.
 * HOW: Looks the drawing up in a list of three locals that stand one after the other: 0, 1 and
 *      2.
 * Entry: the actor, and the kind of barrier: 0 barrier, 1 magic barrier, 2 reflect.
 * Exit: nothing. */
/* @implements 0x00438CA2 ff7 StartBarrierTask */
void StartBarrierTask(int actor, int kind)
{
    HitMarkTask *task;
    int firstDrawing;
    int second;
    int thirdDrawing;

    firstDrawing = 0;
    second = 1;
    thirdDrawing = 2;
    task = (HitMarkTask *)&drawTasks[StartDrawTask((int)RunBarrier)];
    task->barrierActor = actor;
    task->barrierModel = (int)GetDrawingOfSet(*(int *)((char *)&firstDrawing + kind * 4), barrierSet);
}

/* WHAT IT DOES: Draw task of a barrier: sets it in front of its actor and lets it come and go.
 * HOW: The model is turned and scaled as the actor is, and stands 100 units before the edge of
 *      the body on the side the actor faces. It fades in for 4 frames, stays for 8 and fades
 *      out for 4; then the task ends. The time stands still while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00438D03 ff7 RunBarrier */
void RunBarrier(void)
{
    int matrix[4];
    int ownMatrixPlace[2];
    int thisMatrixPlaceZ[2];
    s16 ownFade;
    int fadePart;
    HitMarkTask *task;
    s16 place[2];
    s16 placeZ;
    ActorState *theActor;
    int time;
    int curScaleX;
    int myScaleY;
    int scaleZ;
    int unusedKept;

    task = (HitMarkTask *)&drawTasks[currentDrawTask];
    theActor = &battleActorStates[task->barrierActor];
    PsxRotMatrixYXZ((EffectScratchVector *)((int)theActor + 350), (PsxMatrix *)matrix);
    scaleZ = theActor->scale;
    myScaleY = scaleZ;
    curScaleX = myScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&curScaleX);
    GetActorBonePosition(task->barrierActor, theActor->centerPart, (PointWork *)place);
    place[0] -= PsxSin(theActor->turnY) * (theActor->bodyRadius + 100) >> 12;
    placeZ -= PsxCos(theActor->turnY) * (theActor->bodyRadius + 100) >> 12;
    *(int *)((char *)ownMatrixPlace + 2) = place[0] * theActor->scale >> 12;
    *(int *)((char *)ownMatrixPlace + 6) = place[1] * theActor->scale >> 12;
    *(int *)((char *)thisMatrixPlaceZ + 2) = placeZ * theActor->scale >> 12;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    time = task->frame;
    if (time < 4) {
        fadePart = (time << 12) / 4;
        ownFade = 0x1000 - fadePart;
    } else {
        time -= 4;
        if (time < 8) {
            ownFade = 0;
        } else {
            time -= 8;
            if (time < 4) {
                fadePart = (time << 12) / 4;
                ownFade = fadePart;
            } else {
                task->flags = 0xffff;
                return;
            }
        }
    }
    if (!battlePaused) {
        task->frame++;
    }
    DrawBarrierModel(task->barrierModel, ownFade);
}

/* WHAT IT DOES: Draws a barrier from the model of one quarter.
 * HOW: Draws the model four times: as it is, mirrored along x, along x and y, and along y. The
 *      mirror flags are clear again at the end. Fading goes to black.
 * Entry: the model, and the fade from 0 for full to 0x1000 for gone.
 * Exit: nothing. */
/* @implements 0x00438F00 ff7 DrawBarrierModel */
void DrawBarrierModel(int model, s16 fade)
{
    barrierModelRequest = model;
    barrierModelFade = fade;
    PsxSetFarColour(0, 0, 0);
    PsxPushMatrix();
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&barrierModelRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxPopMatrix();
    PsxPushMatrix();
    barrierModelFlags |= 1;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&barrierModelRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxPopMatrix();
    PsxPushMatrix();
    barrierModelFlags |= 2;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&barrierModelRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    PsxPopMatrix();
    barrierModelFlags &= ~0x1;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&barrierModelRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    barrierModelFlags &= ~0x2;
}

/* WHAT IT DOES: Shows the magic barrier of an actor for a moment, when the second of the two
 *      barrier flags of a target is set.
 * HOW: Loads the models if needed, sets the drawing flags to 0xa8 and starts the second model.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00439010 ff7 StartMagicBarrierFlash */
void StartMagicBarrierFlash(int actor)
{
    LoadBarrierEffects();
    barrierModelFlags = 168;
    StartBarrierTask(actor, 1);
}

/* WHAT IT DOES: Shows the reflecting barrier of an actor for a moment, when an attack is
 *      stopped or thrown back.
 * HOW: Loads the models if needed, sets the drawing flags to 0x88 and starts the third model.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00439032 ff7 StartReflectEffect */
void StartReflectEffect(int actor)
{
    LoadBarrierEffects();
    barrierModelFlags = 136;
    StartBarrierTask(actor, 2);
}
