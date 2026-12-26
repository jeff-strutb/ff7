#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Dragon Force, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/dragonn and asks for 6 drawings; dragonForceDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; dragonForceDrawings holds the set. */
/* @implements 0x005707C0 ff7 LoadDragonForceDrawings */
void LoadDragonForceDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !dragonForceDrawings) {
        fileCount = 6;
        theFileList = dragonForceFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/dragonn", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&dragonForceDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Dragon Force.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00570850 ff7 StartDragonForceEffect */
void StartDragonForceEffect(int targets, int attacker)
{
    LoadDragonForceDrawings();
    BeginDragonForce(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of Dragon Force, takes its target and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The first actor of the mask is the
 *      target.
 * Entry: the mask of the targets and the actor that uses the skill, which is not used.
 * Exit: nothing; dragonForceTarget is set. */
/* @implements 0x0057086A ff7 BeginDragonForce */
void BeginDragonForce(int targets, int attacker)
{
    int count;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            count++;
            if (count == 1) {
                dragonForceTarget = slot;
            }
        }
    }
    StartEffectTask((int)SetUpDragonForce);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 304);
}

/* WHAT IT DOES: Sets up the two tasks of Dragon Force at the target: the one that sends the
 *      models and the light.
 * HOW: Ends itself at once. The models are to turn by -288 a frame and to need 12 frames for
 *      their whole size, and the light turns by 32 and grows to a slightly larger size.
 * Entry: dragonForceTarget.
 * Exit: nothing; the tasks are started. */
/* @implements 0x00570906 ff7 SetUpDragonForce */
void SetUpDragonForce(void)
{
    MovingEffectTask *task;
    MovingEffectTask *lightTask;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDragonForce)];
    GetActorBonePosition(dragonForceTarget, battleActorStates[dragonForceTarget].centerPart, (PointWork *)((int)task + 4));
    task->stepX = 0;
    task->stepY = 0xfee0;
    task->stepZ = 0x1000;
    task->valueB = task->stepZ / 12;
    task->valueC = 0;
    task->stepC = task->stepZ / 12;
    task->valueD = 0;
    lightTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDragonForceLight)];
    *(Block8 *)((char *)lightTask + 4) = *(Block8 *)((char *)task + 4);
    lightTask->stepX = 0;
    lightTask->stepY = 32;
    lightTask->stepZ = 0x1333;
    lightTask->valueB = lightTask->stepZ / 12;
    lightTask->valueC = 0;
    lightTask->stepC = lightTask->stepZ / 12;
}

/* WHAT IT DOES: Draws the turning light of Dragon Force that faces the camera.
 * HOW: It grows for 12 frames, keeps its size and shrinks from frame 40. The task ends at 52.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00570A46 ff7 DrawDragonForceLight */
void DrawDragonForceLight(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int modelMatrix[8];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = 0;
    angleZ = task->stepX;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)modelMatrix);
    scaleZ = task->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scaleX);
    PlaceBillboard((EffectScratchVector *)((int)task + 4), -(task->valueC >> 2), (PsxMatrix *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(5, dragonForceDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 52) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        if (task->frame < 12) {
            task->valueC += task->valueB;
        } else if (task->frame >= 40) {
            task->valueC -= task->stepC;
        } else {
            task->valueC = task->stepZ;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Runs Dragon Force: sends eight models one after the other and shows the hit.
 * HOW: A list gives the frame at which each model starts. The first four begin large and shrink
 *      onto the target, the last four begin at nothing and grow away from it. The hit is shown
 *      at frame 55 and the effect ends at 60. The list is read before the number is tested, so
 *      a ninth value is looked at.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x00570BF9 ff7 RunDragonForce */
void RunDragonForce(void)
{
    ShownEffectTask *task;
    MovingEffectTask *part;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == dragonForceStartFrames[task->valueD] && task->valueD < 8) {
            if (task->valueD < 4) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDragonForceShrinking)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
                part->stepX = 0;
                part->stepY = task->stepY;
                part->stepZ = task->stepZ;
                part->valueB = task->valueB;
                part->valueD = task->valueD;
            } else {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDragonForceGrowing)];
                *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)task + 4);
                part->stepX = 512;
                part->stepY = task->stepY;
                part->stepZ = task->valueC;
                part->valueB = task->stepC;
                part->valueD = task->valueD - 4;
            }
            task->valueD++;
        }
        if (task->frame == 55) {
            ShowTargetHit(dragonForceTarget);
        }
        if (task->frame >= 60) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one of the four models of Dragon Force that shrink onto the target.
 * HOW: The model turns, fades in over 8 frames and gets smaller by the same step each frame.
 *      The task ends at 12.
 * Entry: the running task, with the number of the model.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00570D94 ff7 DrawDragonForceShrinking */
void DrawDragonForceShrinking(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = task->stepX;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(dragonForceShrinkingModels[task->valueD], dragonForceDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade = 0x1000 - task->frame * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 12) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepZ -= task->valueB;
        if (task->stepZ < 0) {
            task->stepZ = 0;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one of the four models of Dragon Force that grow away from the target.
 * HOW: The model turns, gets larger by the same step each frame and fades out from frame 4. The
 *      task ends at 12.
 * Entry: the running task, with the number of the model.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00570F6D ff7 DrawDragonForceGrowing */
void DrawDragonForceGrowing(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = 0;
    turns[1] = task->stepX;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    scaleZ = task->stepZ;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(dragonForceGrowingModels[task->valueD], dragonForceDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 4) {
        request->fade = (task->frame - 4) * 512;
        if (request->fade > 0x1000) {
            request->fade = 0x1000;
        }
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 12) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->frame++;
    }
}
