#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 3 models and sprites from the folder
 *      LIMIT/HVSHOT.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x005AD530 ff7 LoadBigShotDrawings */
void LoadBigShotDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !bigShotDrawings) {
        fileCount = 3;
        files = bigShotFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/HVSHOT", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&bigShotDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and the sound of Barret's limit break Big Shot.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x005AD5C0 ff7 PlayBigShot */
int PlayBigShot(int targetMask, int actor)
{
    LoadBigShotDrawings();
    StartBigShot(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts Big Shot for every target.
 * HOW: Goes through the targets without a pause between them.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x005AD5DC ff7 StartBigShot */
void StartBigShot(int targetMask, int actor)
{
    ForEachTarget(targetMask, actor, 0, (int)StartBigShotOnTarget);
}

/* WHAT IT DOES: Starts the task that runs Big Shot against one target.
 * HOW: The task keeps the target in x and the acting actor in y.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x005AD5F8 ff7 StartBigShotOnTarget */
void StartBigShotOnTarget(s16 target, s16 actor)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunBigShot)];
    task->x = target;
    task->y = actor;
}

/* WHAT IT DOES: Runs Big Shot frame by frame: the ball that grows at the gun, and the burst on
 *      the target.
 * HOW: Frame 0 starts the ball and plays the sound. For 14 frames two sparks per frame start 1000
 *      to 1999 units before the gun and reach the ball in 8 frames. In frame 22 the white over
 *      the screen begins to go, the battle is told of the hit, and 50 tumbling fragments and 30
 *      faster sparks fly from the target back towards the shooter. The turns of a fragment stand
 *      in a list of their own, by the slot of its task. The task ends after 44 frames.
 * Entry: the task slot of the running effect (currentEffectTask); x is the target, y the actor.
 * Exit: nothing. */
/* @implements 0x005AD631 ff7 RunBigShot */
void RunBigShot(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int turnMatrix[4];
    int ownMatrixShiftX[2];
    int matrixShiftZ[2];
    int weaponMatrix[8];
    int startX;
    int theStartY;
    int theStartZ;
    int notUsed;
    MovingEffectTask *part;
    int myIndex;
    s16 offset[2];
    s16 distanceZKept;
    int projectionFlags;
    EffectTask *taskUsed;
    int slot;
    int frames;

    taskUsed = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        frames = taskUsed->frame;
        if (frames < 0) {
        } else {
            frames = frames;
            if (frames < 22) {
                if (!frames) {
                    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBigShotBall)];
                    part->x = taskUsed->x;
                    part->y = taskUsed->y;
                    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(taskUsed->y * 0x1aec + (int)&battleActorStates[0].x)), 40);
                }
                if (frames < 14) {
                    MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)(taskUsed->y * 64 + (int)actorWeaponMatrices), (PsxTurnMatrix *)weaponMatrix);
                    for (myIndex = 0; myIndex < 2; myIndex++) {
                        part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBigShotChargeSpark)];
                        offset[1] = 0;
                        offset[0] = offset[1];
                        distanceZKept = -(rand() % 1000 + 1000);
                        ownTurn[0] = (rand() & 0x3ff) - 512;
                        ownTurn[1] = (rand() & 0x3ff) - 512;
                        myTurnZ = 0;
                        PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)turnMatrix);
                        *(int *)((char *)matrixShiftZ + 2) = -180;
                        *(int *)((char *)ownMatrixShiftX + 6) = *(int *)((char *)matrixShiftZ + 2);
                        *(int *)((char *)ownMatrixShiftX + 2) = *(int *)((char *)ownMatrixShiftX + 6);
                        PsxCompMatrix((PsxMatrix *)weaponMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
                        PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
                        PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
                        PsxRotTrans((EffectScratchVector *)offset, (EffectScratchWork *)&startX, &projectionFlags);
                        part->z = startX;
                        part->valueA = theStartY;
                        part->stepX = theStartZ;
                        part->stepZ = (*(int *)((char *)ownMatrixShiftX + 2) - startX) / 8;
                        part->valueB = (*(int *)((char *)ownMatrixShiftX + 6) - theStartY) / 8;
                        part->valueC = (*(int *)((char *)matrixShiftZ + 2) - theStartZ) / 8;
                        part->state = rand() % 3;
                        part->valueD = 0x1000;
                    }
                }
            } else {
                frames -= 22;
                if (frames < 7) {
                    if (!frames) {
                        FadeScreenFromWhite(2);
                        ShowTargetHit(taskUsed->x);
                        for (myIndex = 0; myIndex < 50; myIndex++) {
                            slot = StartEffectTask((int)DrawBigShotFragment);
                            part = (MovingEffectTask *)&effectTasks[slot];
                            GetActorBonePosition(taskUsed->x, battleActorStates[taskUsed->x].centerPart, (PointWork *)((int)part + 8));
                            offset[1] = 0;
                            offset[0] = offset[1];
                            distanceZKept = -100 - rand() % 200;
                            ownTurn[0] = (rand() & 0x7ff) - 0x400;
                            ownTurn[1] = battleActorStates[taskUsed->y].turnY + (rand() & 0x7ff) + 0x400;
                            myTurnZ = 0;
                            PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)turnMatrix);
                            PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)offset, (PointWork *)((int)part + 16));
                            part->valueD = rand() % 0x1800 + 0x800;
                            part->state = rand() % 3;
                            bigShotFragmentTurns[slot].turnX = rand() & 0xfff;
                            bigShotFragmentTurns[slot].turnY = rand() & 0xfff;
                            bigShotFragmentTurns[slot].turnZ = rand() & 0xfff;
                            bigShotFragmentTurns[slot].turnStepX = rand() % 150 + 50;
                            bigShotFragmentTurns[slot].turnStepY = rand() % 150 + 50;
                            bigShotFragmentTurns[slot].turnStepZ = rand() % 150 + 50;
                        }
                        for (myIndex = 0; myIndex < 30; myIndex++) {
                            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBigShotSpark)];
                            GetActorBonePosition(taskUsed->x, battleActorStates[taskUsed->x].centerPart, (PointWork *)((int)part + 8));
                            offset[1] = 0;
                            offset[0] = offset[1];
                            distanceZKept = -500 - rand() % 300;
                            ownTurn[0] = (rand() & 0x7ff) - 0x400;
                            ownTurn[1] = battleActorStates[taskUsed->y].turnY + (rand() & 0x7ff) + 0x400;
                            myTurnZ = 0;
                            PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)turnMatrix);
                            PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)offset, (PointWork *)((int)part + 16));
                            part->valueD = rand() % 0x1800 + 0x800;
                            part->state = rand() % 3;
                        }
                    }
                } else {
                    frames -= 7;
                    if (frames < 15) {
                    } else {
                        taskUsed->state = 0xffff;
                    }
                }
            }
        }
        taskUsed->frame++;
    }
}

/* WHAT IT DOES: Draws the ball of energy that grows at the mouth of the gun.
 * HOW: Two models hang on the weapon and turn opposite ways about the z axis; the second one is
 *      drawn with another flag and has a size of its own. They grow evenly from an eighth to
 *      their full size in 22 frames. In the last frame the screen turns white and the task ends.
 * Entry: the task slot of the running effect (currentEffectTask); y is the actor.
 * Exit: nothing. */
/* @implements 0x005ADBDE ff7 DrawBigShotBall */
void DrawBigShotBall(void)
{
    EffectTask *task;
    int viewMatrix[8];
    int frames;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    frames = task->frame;
    if (frames < 22) {
        scaleZ = frames * 0xe00 / 22 + 512;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        if (!battlePaused) {
            bigShotInnerBallRoll += 640;
            bigShotOuterBallRoll -= 448;
        }
        PsxRotMatrixYXZ((EffectScratchVector *)bigShotInnerBallTurn, (PsxMatrix *)bigShotBallMatrix);
        PsxScaleMatrix((PsxMatrix *)bigShotBallMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)(task->y * 64 + (int)actorWeaponMatrices), bigShotBallMatrix, (PsxMatrixNode *)viewMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
        bigShotBallFlags = 0;
        bigShotBallModel = GetDrawingOfSet(0, bigShotDrawings);
        bigShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&bigShotBallModel, battleOrderingTable + 112, 12, bigShotPacketPointer);
        PsxRotMatrixYXZ((EffectScratchVector *)bigShotOuterBallTurn, (PsxMatrix *)bigShotBallMatrix);
        PsxScaleMatrix((PsxMatrix *)bigShotBallMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)(task->y * 64 + (int)actorWeaponMatrices), bigShotBallMatrix, (PsxMatrixNode *)viewMatrix);
        PsxScaleMatrix((PsxMatrix *)viewMatrix, (ScaleWork *)bigShotOuterBallScale);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
        bigShotBallFlags = 8;
        bigShotBallModel = GetDrawingOfSet(1, bigShotDrawings);
        bigShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&bigShotBallModel, battleOrderingTable + 112, 12, bigShotPacketPointer);
        if (frames == 21) {
            FadeScreenToWhite(1);
            task->state = 0xffff;
        }
    } else {
        task->state = 0xffff;
    }
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one spark that is drawn into the ball, and moves it on.
 * HOW: It gets brighter for 4 frames, keeps its light for 4 more, and ends. It faces the camera
 *      and is moved 2000 units towards it. The record of its picture is one of three, chosen by
 *      the state of the task.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x005ADDE8 ff7 DrawBigShotChargeSpark */
void DrawBigShotChargeSpark(void)
{
    MovingEffectTask *task;
    int frames;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    frames = task->frame;
    if (frames < 4) {
        bigShotChargeColours[task->state].blue = frames * 128 / 4;
        bigShotChargeColours[task->state].green = bigShotChargeColours[task->state].blue;
        bigShotChargeColours[task->state].red = bigShotChargeColours[task->state].green;
    } else {
        frames -= 4;
        if (frames < 4) {
            bigShotChargeColours[task->state].blue = 128;
            bigShotChargeColours[task->state].green = 128;
            bigShotChargeColours[task->state].red = 128;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    bigShotChargeColours[task->state].texture = (int)GetSpriteOfSet(2, bigShotDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->valueD, -0x7d0);
    bigShotPacketPointer = DrawEffectSprite((SpriteRectRequest *)(task->state * 20 + (int)bigShotChargePictures), battleOrderingTable + 112, 12, bigShotPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->z += task->stepZ;
        task->valueA += task->valueB;
        task->stepX += task->valueC;
    }
}

/* WHAT IT DOES: Draws one tumbling fragment that flies from the target, and moves it on.
 * HOW: It is turned by its own three angles only, not with the camera, and gets 10 more speed
 *      downwards each frame. After 14 frames it is drawn half through and gets dark in 8 more.
 *      It ends earlier when it reaches the ground.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the picture.
 * Exit: nothing. */
/* @implements 0x005ADF84 ff7 DrawBigShotFragment */
void DrawBigShotFragment(void)
{
    int turnMatrix[4];
    int shift[4];
    int projectionFlags;
    MovingEffectTask *taskUsed;
    int frames;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    taskUsed = (MovingEffectTask *)&effectTasks[currentEffectTask];
    frames = taskUsed->frame;
    if (frames < 14) {
        bigShotFragmentColours[taskUsed->state].blue = 128;
        bigShotFragmentColours[taskUsed->state].green = 128;
        bigShotFragmentColours[taskUsed->state].red = 128;
        bigShotFragmentColours[taskUsed->state].code = 44;
    } else {
        frames -= 14;
        if (frames < 8) {
            bigShotFragmentColours[taskUsed->state].blue = frames * -128 / 8 + 128;
            bigShotFragmentColours[taskUsed->state].green = bigShotFragmentColours[taskUsed->state].blue;
            bigShotFragmentColours[taskUsed->state].red = bigShotFragmentColours[taskUsed->state].green;
            bigShotFragmentColours[taskUsed->state].code = 46;
        } else {
            taskUsed->state = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)(currentEffectTask * 16 + (int)&bigShotFragmentTurns[0].turnX), (PsxMatrix *)turnMatrix);
    scaleZ = taskUsed->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)taskUsed + 8), (EffectScratchWork *)((char *)shift + 2), &projectionFlags);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    bigShotFragmentColours[taskUsed->state].texture = (int)GetSpriteOfSet(2, bigShotDrawings);
    bigShotPacketPointer = DrawEffectSprite((SpriteRectRequest *)(taskUsed->state * 20 + (int)bigShotFragmentPictures), battleOrderingTable + 112, 12, bigShotPacketPointer);
    if (!battlePaused) {
        taskUsed->frame++;
        taskUsed->z += taskUsed->stepZ;
        taskUsed->valueA += taskUsed->valueB;
        taskUsed->stepX += taskUsed->valueC;
        taskUsed->valueB += 10;
        bigShotFragmentTurns[currentEffectTask].turnX += bigShotFragmentTurns[currentEffectTask].turnStepX;
        bigShotFragmentTurns[currentEffectTask].turnY += bigShotFragmentTurns[currentEffectTask].turnStepY;
        bigShotFragmentTurns[currentEffectTask].turnZ += bigShotFragmentTurns[currentEffectTask].turnStepZ;
        if (taskUsed->valueA > 0) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark that flies from the target, and moves it on.
 * HOW: It faces the camera and keeps its speed. After 14 frames it gets dark in 8 more. It ends
 *      earlier when it reaches the ground.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the picture.
 * Exit: nothing. */
/* @implements 0x005AE27B ff7 DrawBigShotSpark */
void DrawBigShotSpark(void)
{
    MovingEffectTask *task;
    int frames;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    frames = task->frame;
    if (frames < 14) {
        bigShotSparkColours[task->state].blue = 128;
        bigShotSparkColours[task->state].green = 128;
        bigShotSparkColours[task->state].red = 128;
    } else {
        frames -= 14;
        if (frames < 8) {
            bigShotSparkColours[task->state].blue = frames * -128 / 8 + 128;
            bigShotSparkColours[task->state].green = bigShotSparkColours[task->state].blue;
            bigShotSparkColours[task->state].red = bigShotSparkColours[task->state].green;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->valueD, 0);
    bigShotSparkColours[task->state].texture = (int)GetSpriteOfSet(2, bigShotDrawings);
    bigShotPacketPointer = DrawEffectSprite((SpriteRectRequest *)(task->state * 20 + (int)bigShotSparkPictures), battleOrderingTable + 112, 12, bigShotPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->z += task->stepZ;
        task->valueA += task->valueB;
        task->stepX += task->valueC;
        if (task->valueA > 0) {
            task->state = 0xffff;
        }
    }
}
