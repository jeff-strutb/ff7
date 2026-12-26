#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack Southern Cross.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the 11 files of the folder SPECIAL/SAZAN with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the Southern Cross is loaded. */
/* @implements 0x00545250 ff7 LoadSouthernCrossEffect */
void LoadSouthernCrossEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !southernCrossSet) {
        myDrawingCount = 11;
        drawings = southernCrossFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SAZAN", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&southernCrossSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack Southern Cross.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005452E0 ff7 StartSouthernCrossEffect */
void StartSouthernCrossEffect(int targets, int attacker)
{
    StartSouthernCrossTask(targets, attacker);
}

/* WHAT IT DOES: Loads the Southern Cross and starts the task that directs it, with its sound
 *      and a dark stage.
 * HOW: Notes the targets and the middle of them, and lets the stage go black within 20 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005452F5 ff7 StartSouthernCrossTask */
void StartSouthernCrossTask(int targets, int attacker)
{
    int newTask;

    LoadSouthernCrossEffect();
    southernCrossTargets = targets;
    newTask = StartEffectTask((int)RunSouthernCross) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)(newTask + 4));
    GetTargetsCentre(targets, (PointWork *)&southernCrossCentreX);
    PlayBattleSoundAtActor(291, attacker, 64);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 20);
}

/* WHAT IT DOES: Directs the stars that rain on the targets and the hits.
 * HOW: For 30 frames two stars a frame start 4000 above the middle of the targets, one turning
 *      each way. From frame 15 to 29 every second frame adds a large star model. Frames 21 to
 *      59 show a small spark on each target; the hits come on frame 70 with a sound, amid
 *      explosions on frames 69 and 72. On frame 80 the stage gets its light back and the task
 *      ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054539D ff7 RunSouthernCross */
void RunSouthernCross(void)
{
    ShownEffectTask *newTask;
    int unusedWord;
    s16 i;
    int notUsed;
    EffectTask *ownTask;
    int unused[2];

    ownTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (ownTask->frame >= 0 && ownTask->frame < 30) {
        for (i = 0; i < 2; i++) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSouthernCrossStar)];
            newTask->x = southernCrossCentreX;
            newTask->y = 0xf060;
            newTask->z = southernCrossCentreZ;
            newTask->valueC = rand() % 0x1000;
            newTask->valueD = rand() % 0xfa0;
            newTask->stepC = i;
        }
    }
    if (ownTask->frame >= 15 && (ownTask->frame < 30 && !(ownTask->frame % 2))) {
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSouthernCrossBigStar)];
        newTask->x = southernCrossCentreX;
        newTask->y = 0xf060;
        newTask->z = southernCrossCentreZ;
        newTask->valueC = rand() % 0x1000;
        newTask->valueD = rand() % 0xfa0;
        newTask->stepC = rand() & 1;
    }
    if (ownTask->frame > 20 && ownTask->frame < 60) {
        for (i = 0; i < 10; i++) {
            if (southernCrossTargets & 1 << i) {
                newTask = (ShownEffectTask *)&drawTasks[StartDrawTask((int)DrawSouthernCrossHit)];
                GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)newTask + 4));
                newTask->x += rand() % 1000 - 500;
                newTask->y += rand() % 1000 - 500;
                newTask->z += rand() % 1000 - 500;
                newTask->stepC = 0;
            }
        }
    }
    if (ownTask->frame == 70) {
        for (i = 0; i < 10; i++) {
            if (southernCrossTargets & 1 << i) {
                ShowTargetHit(i);
            }
        }
        PlayBattleSoundAtActor(250, -1, 64);
    }
    if (ownTask->frame > 66 && (ownTask->frame < 74 && !(ownTask->frame % 3))) {
        for (i = 0; i < 10; i++) {
            if (southernCrossTargets & 1 << i) {
                newTask = (ShownEffectTask *)&drawTasks[StartDrawTask((int)DrawSouthernCrossHit)];
                GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)newTask + 4));
                newTask->x += rand() % 0x578 - 700;
                newTask->y += rand() % 0x578 - 700;
                newTask->z += rand() % 0x578 - 700;
                newTask->stepC = 5;
                newTask = (ShownEffectTask *)&drawTasks[StartDrawTask((int)DrawSouthernCrossHit)];
                GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)newTask + 4));
                newTask->x += rand() % 600 - 300;
                newTask->y += rand() % 600 - 300;
                newTask->z += rand() % 600 - 300;
                newTask->stepC = rand() % 4 + 1;
            }
        }
    }
    ownTask->frame++;
    if (ownTask->frame == 80) {
        FadeStageBrightness(0, 20);
        ownTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws a spark, an electric hit or an explosion on a target of the Southern
 *      Cross.
 * HOW: The number of the picture picks the sprite; picture 0 is half as large and uses a shared
 *      texture of the battle. The task ends after the last frame of the sprite.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x005458DF ff7 DrawSouthernCrossHit */
void DrawSouthernCrossHit(void)
{
    PictureEffectTask *task;

    task = (PictureEffectTask *)&drawTasks[currentDrawTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->pictureIndex ? 0x2000 : 0x1000, 0);
    southernCrossHitFrame = task->frame;
    southernCrossHitAnimation = GetSecondOfSet(southernCrossHitSprites[task->pictureIndex], southernCrossSet);
    if (task->pictureIndex) {
        southernCrossHitTexture = GetSpriteOfSet(southernCrossHitSprites[task->pictureIndex], southernCrossSet);
    } else {
        southernCrossHitTexture = GetBattleTexture(3, battleResources);
    }
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&southernCrossHitAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else if (southernCrossHitAnimation) {
        task->frame++;
        if (task->frame >= southernCrossHitAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one falling star of the Southern Cross.
 * HOW: The star circles around the middle of the targets while it falls by 133 a frame, and its
 *      size swings between half and one and a half. It fades in the last eight of its 30
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00545A00 ff7 DrawSouthernCrossStar */
void DrawSouthernCrossStar(void)
{
    s16 place[2];
    s16 placeZ;
    s16 brightness;
    ShownEffectTask *theTask;

    theTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    southernCrossStarAnimation = GetSecondOfSet(4, southernCrossSet);
    southernCrossStarTexture = GetSpriteOfSet(4, southernCrossSet);
    brightness = theTask->frame < 22 ? 8 : 30 - theTask->frame;
    place[0] = PsxSin(theTask->valueC) * theTask->valueD >> 12;
    placeZ = PsxCos(theTask->valueC) * theTask->valueD >> 12;
    place[0] += theTask->x;
    placeZ += theTask->z;
    place[1] = theTask->y;
    PlaceScaledBillboard((EffectScratchVector *)place, (PsxSin(theTask->frame * 768) * 0x800 >> 12) + 0x1000, 0);
    southernCrossStarBlue = brightness * 16;
    southernCrossStarGreen = southernCrossStarBlue;
    southernCrossStarRed = southernCrossStarGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&southernCrossStarAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        theTask->y += 133;
        theTask->valueC += 64 - theTask->stepC * 128;
        theTask->frame++;
        if (theTask->frame == 30) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one large falling star model of the Southern Cross.
 * HOW: Falls and circles like the stars while it turns around two axes. After 30 frames it
 *      reaches the ground and bursts into a dome of light. A brightness is worked out but not
 *      used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00545BC0 ff7 DrawSouthernCrossBigStar */
void DrawSouthernCrossBigStar(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    s16 place[2];
    s16 placeZ;
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    s16 light;
    EffectTask *theBurst;
    int unused[2];
    ShownEffectTask *taskNow;
    int screenMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    taskNow = (ShownEffectTask *)&effectTasks[currentEffectTask];
    southernCrossBigStarModel = GetDrawingOfSet(0, southernCrossSet);
    light = taskNow->frame < 22 ? 8 : 30 - taskNow->frame;
    place[0] = PsxSin(taskNow->valueC) * taskNow->valueD >> 12;
    placeZ = PsxCos(taskNow->valueC) * taskNow->valueD >> 12;
    place[0] += taskNow->x;
    placeZ += taskNow->z;
    place[1] = taskNow->y;
    turnAngles[0] = taskNow->frame * 256;
    turnAngles[1] = taskNow->frame * 512;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    curScaleZ = 0x1000;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scale);
    *(int *)((char *)shift + 2) = place[0];
    *(int *)((char *)shift + 6) = place[1];
    *(int *)((char *)curShiftZ + 2) = placeZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    southernCrossPacketPointer = DrawEffectModel((ModelDrawRequest *)&southernCrossBigStarModel, battleOrderingTable + 112, 12, southernCrossPacketPointer);
    if (battlePaused) {
    } else {
        taskNow->y += 133;
        taskNow->valueC += 64 - taskNow->stepC * 128;
        taskNow->frame++;
        if (taskNow->frame == 30) {
            theBurst = &effectTasks[StartEffectTask((int)DrawSouthernCrossBurst)];
            theBurst->x = place[0];
            theBurst->y = place[1];
            theBurst->z = placeZ;
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the dome of light where a large star of the Southern Cross meets the
 *      ground.
 * HOW: Draws an inner and an outer dome that turn, grow and fade until they are gone after 20
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00545DFC ff7 DrawSouthernCrossBurst */
void DrawSouthernCrossBurst(void)
{
    int ownUnused;
    s16 turnAngles[2];
    s16 angleZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    EffectTask *theSelf;
    int screenMatrix[8];

    theSelf = &effectTasks[currentEffectTask];
    turnAngles[0] = 0;
    turnAngles[1] = theSelf->frame * 256;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    southernCrossBurstScaleZ = theSelf->frame * 512 + 0x1000;
    southernCrossBurstScaleY = southernCrossBurstScaleZ;
    southernCrossBurstScaleX = southernCrossBurstScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&southernCrossBurstScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    southernCrossBurstFade = 128 - theSelf->frame * 6;
    southernCrossBurstFlags = 40;
    southernCrossBurstModel = GetDrawingOfSet(2, southernCrossSet);
    southernCrossPacketPointer = DrawEffectModel((ModelDrawRequest *)&southernCrossBurstModel, battleOrderingTable + 112, 12, southernCrossPacketPointer);
    southernCrossBurstModel = GetDrawingOfSet(1, southernCrossSet);
    southernCrossPacketPointer = DrawEffectModel((ModelDrawRequest *)&southernCrossBurstModel, battleOrderingTable + 112, 12, southernCrossPacketPointer);
    if (battlePaused) {
    } else {
        theSelf->frame++;
        if (theSelf->frame == 20) {
            theSelf->state = 0xffff;
        }
    }
}
