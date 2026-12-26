#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Trine, unless they are loaded already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      BLUE/TRAINN and asks for one drawing; trineDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; trineDrawings holds the set. */
/* @implements 0x00574330 ff7 LoadTrineDrawings */
void LoadTrineDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !trineDrawings) {
        fileCount = 1;
        theFileList = trineFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("BLUE/TRAINN", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&trineDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Trine.
 * HOW: Hands both values on.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x005743C0 ff7 StartTrineEffect */
void StartTrineEffect(int targets, int attacker)
{
    BeginTrine(targets, attacker);
}

/* WHAT IT DOES: Loads the drawings of Trine, starts its tasks and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The actor that uses the skill is
 *      not used.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x005743D5 ff7 BeginTrine */
void BeginTrine(int targets, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    LoadTrineDrawings();
    StartEffectTask((int)SetUpTrine);
    trineTargets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 160);
}

/* WHAT IT DOES: Sets up the two turning models of Trine in the middle of the targets.
 * HOW: Ends itself at once. Both stand 896 above the ground and grow for 18 frames, one to a
 *      size of 1728 and one to 720. They turn the opposite way.
 * Entry: trineTargets.
 * Exit: nothing; the two tasks are started. */
/* @implements 0x0057442E ff7 SetUpTrine */
void SetUpTrine(void)
{
    MovingEffectTask *largeTask;
    MovingEffectTask *smallTask;
    int theScaledSize;
    int size;

    largeTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    largeTask->state = 0xffff;
    largeTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunTrineLargeModel)];
    GetTargetsCentre(trineTargets, (PointWork *)((int)largeTask + 4));
    largeTask->y = 0xfc80;
    size = 0x6c0;
    theScaledSize = size << 12;
    largeTask->stepX = 0;
    largeTask->stepY = 0xffd8;
    largeTask->stepZ = 0;
    largeTask->valueB = 8;
    largeTask->valueC = 0;
    largeTask->stepC = 0xffd8;
    largeTask->valueD = 0;
    largeTask->stepD = theScaledSize / 750 / 18;
    smallTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTrineSmallModel)];
    *(Block8 *)((char *)smallTask + 4) = *(Block8 *)((char *)largeTask + 4);
    size = 720;
    theScaledSize = size << 12;
    smallTask->stepX = 0;
    smallTask->stepY = 40;
    smallTask->stepZ = 0;
    smallTask->valueB = 0xfff8;
    smallTask->valueC = 0;
    smallTask->stepC = 40;
    smallTask->valueD = 0;
    smallTask->stepD = theScaledSize / 750 / 18;
}

/* WHAT IT DOES: Draws the large model of Trine, colours the stage yellow and shows the hits.
 * HOW: The model turns about all three axes and grows for 18 frames; it fades from frame 44.
 *      The stage gets dark yellow over 8 frames and plain again from frame 52. The hits are
 *      shown at frame 49 and the task ends at 60.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x0057458C ff7 RunTrineLargeModel */
void RunTrineLargeModel(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;
    int myActor;
    int curMatrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;
    s16 darkness;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = task->stepX;
    turns[1] = task->stepZ;
    angleZ = task->valueC;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)trineModelRequest;
    request->model = GetDrawingOfSet(0, trineDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 44) {
        request->fade -= (task->frame - 44) * 10;
        if (request->fade < 0) {
            request->fade = 0;
        }
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame < 8) {
        stageColourGreen = 48;
        stageColourRed = stageColourGreen;
        stageColourBlue = 0;
        darkness = task->frame * 384;
    } else if (task->frame >= 52) {
        darkness = 0xc00 - (task->frame - 52) * 384;
        if (darkness < 0) {
            darkness = 0;
        }
    } else {
        darkness = 0xc00;
    }
    if (task->frame >= 60) {
        darkness = 0;
        stageColourGreen = darkness;
        stageColourRed = stageColourGreen;
        task->state = 0xffff;
    }
    stageFadeLevel = darkness;
    if (battlePaused) {
    } else {
        if (task->frame == 49) {
            for (myActor = 0; myActor < 10; myActor++) {
                if (trineTargets & 1 << myActor) {
                    ShowTargetHit(myActor);
                }
            }
        }
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        if (task->frame < 18) {
            task->valueD += task->stepD;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the small model of Trine.
 * HOW: The model turns about all three axes, against the large one, and grows for 18 frames. It
 *      fades from frame 44 and ends at 60.
 * Entry: the running task.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00574871 ff7 DrawTrineSmallModel */
void DrawTrineSmallModel(void)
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
    turns[0] = task->stepX;
    turns[1] = task->stepZ;
    angleZ = task->valueC;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)curMatrix);
    *(int *)((char *)placeXY + 2) = task->x;
    *(int *)((char *)placeXY + 6) = task->y;
    *(int *)((char *)placeZ + 2) = task->z;
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)curMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)curMatrix, (PsxMatrixNode *)curMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curMatrix);
    request = (ModelDrawRequest *)trineModelRequest;
    request->model = GetDrawingOfSet(0, trineDrawings);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= 44) {
        request->fade -= (task->frame - 44) * 10;
        if (request->fade < 0) {
            request->fade = 0;
        }
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 60) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        if (task->frame < 18) {
            task->valueD += task->stepD;
        }
        task->frame++;
    }
}
