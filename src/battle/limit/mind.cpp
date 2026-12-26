#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 3 models and sprites from the folder
 *      LIMIT/MIND.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004AC360 ff7 LoadMindblowDrawings */
void LoadMindblowDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !mindblowDrawings) {
        fileCount = 3;
        files = mindblowFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/MIND", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&mindblowDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and the sound of Barret's limit break Mindblow.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x004AC3F0 ff7 PlayMindblow */
int PlayMindblow(int targetMask, int actor)
{
    LoadMindblowDrawings();
    StartMindblow(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts Mindblow for every target.
 * HOW: Goes through the targets without a pause between them.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004AC40C ff7 StartMindblow */
void StartMindblow(int targetMask, int actor)
{
    ForEachTarget(targetMask, actor, 0, (int)StartMindblowOnTarget);
}

/* WHAT IT DOES: Starts the task that runs Mindblow against one target.
 * HOW: The task keeps the target in x and the acting actor in y.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x004AC428 ff7 StartMindblowOnTarget */
void StartMindblowOnTarget(s16 target, s16 actor)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunMindblow)];
    task->x = target;
    task->y = actor;
}

/* WHAT IT DOES: Runs Mindblow frame by frame: the ball that grows at the gun, and the burst on
 *      the target.
 * HOW: Frame 0 starts the ball and plays the sound. For 14 frames two sparks per frame start 1000
 *      to 1999 units before the gun and reach the ball in 8 frames. In frame 22 the white over
 *      the screen begins to go and the battle is told of the hit; for 3 frames 20 sparks per
 *      frame then fly on from the target, away from the shooter. The task ends after 44 frames.
 * Entry: the task slot of the running effect (currentEffectTask); x is the target, y the actor.
 * Exit: nothing. */
/* @implements 0x004AC461 ff7 RunMindblow */
void RunMindblow(void)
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
    int unusedWord;
    MovingEffectTask *newTaskRef;
    int i;
    int notUsed;
    s16 offset[2];
    s16 distanceZKept;
    int projectionFlags;
    EffectTask *taskUsed;
    int unused;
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
                    newTaskRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMindblowBall)];
                    newTaskRef->x = taskUsed->x;
                    newTaskRef->y = taskUsed->y;
                    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(taskUsed->y * 0x1aec + (int)&battleActorStates[0].x)), 40);
                }
                if (frames < 14) {
                    MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)(taskUsed->y * 64 + (int)actorWeaponMatrices), (PsxTurnMatrix *)weaponMatrix);
                    for (i = 0; i < 2; i++) {
                        newTaskRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMindblowChargeSpark)];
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
                        newTaskRef->z = startX;
                        newTaskRef->valueA = theStartY;
                        newTaskRef->stepX = theStartZ;
                        newTaskRef->stepZ = (*(int *)((char *)ownMatrixShiftX + 2) - startX) / 8;
                        newTaskRef->valueB = (*(int *)((char *)ownMatrixShiftX + 6) - theStartY) / 8;
                        newTaskRef->valueC = (*(int *)((char *)matrixShiftZ + 2) - theStartZ) / 8;
                        newTaskRef->state = rand() % 3;
                        newTaskRef->valueD = 0x1000;
                    }
                }
            } else {
                frames -= 22;
                if (frames < 7) {
                    if (!frames) {
                        FadeScreenFromWhite(2);
                        ShowTargetHit(taskUsed->x);
                    }
                    if (frames < 3) {
                        for (i = 0; i < 20; i++) {
                            newTaskRef = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMindblowBurstSpark)];
                            GetActorBonePosition(taskUsed->x, battleActorStates[taskUsed->x].centerPart, (PointWork *)((int)newTaskRef + 8));
                            offset[1] = 0;
                            offset[0] = offset[1];
                            distanceZKept = -300 - rand() % 500;
                            ownTurn[0] = (rand() & 0x3ff) - 512;
                            ownTurn[1] = battleActorStates[taskUsed->y].turnY + (rand() & 0x3ff) + (-512);
                            myTurnZ = 0;
                            PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)turnMatrix);
                            PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)offset, (PointWork *)((int)newTaskRef + 16));
                            newTaskRef->valueD = rand() % 0x800 + 0x800;
                            newTaskRef->state = rand() % 3;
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
 *      drawn with another flag, at another depth, and has a size of its own. They grow evenly
 *      from 64 to 512 of 4096 in 22 frames. In the last frame the screen turns white and the task
 *      ends.
 * Entry: the task slot of the running effect (currentEffectTask); y is the actor.
 * Exit: nothing. */
/* @implements 0x004AC851 ff7 DrawMindblowBall */
void DrawMindblowBall(void)
{
    int curUnused[7];
    EffectTask *task;
    int viewMatrix[8];
    int frames;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    mindblowBallModel = GetDrawingOfSet(0, mindblowDrawings);
    frames = task->frame;
    if (frames < 22) {
        scaleZ = frames * 448 / 22 + 64;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        if (!battlePaused) {
            mindblowInnerBallRoll += 640;
            mindblowOuterBallRoll -= 448;
        }
        PsxRotMatrixYXZ((EffectScratchVector *)mindblowInnerBallTurn, (PsxMatrix *)mindblowBallMatrix);
        PsxScaleMatrix((PsxMatrix *)mindblowBallMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)(task->y * 64 + (int)actorWeaponMatrices), mindblowBallMatrix, (PsxMatrixNode *)viewMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
        mindblowBallFlags = 0;
        mindblowPacketPointer = DrawEffectModel((ModelDrawRequest *)&mindblowBallModel, battleOrderingTable + 112, 12, mindblowPacketPointer);
        PsxRotMatrixYXZ((EffectScratchVector *)mindblowOuterBallTurn, (PsxMatrix *)mindblowBallMatrix);
        PsxScaleMatrix((PsxMatrix *)mindblowBallMatrix, (ScaleWork *)&scaleX);
        PsxCompMatrix((PsxMatrix *)(task->y * 64 + (int)actorWeaponMatrices), mindblowBallMatrix, (PsxMatrixNode *)viewMatrix);
        PsxScaleMatrix((PsxMatrix *)viewMatrix, (ScaleWork *)mindblowOuterBallScale);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
        mindblowBallFlags = 8;
        mindblowBallModel = GetDrawingOfSet(1, mindblowDrawings);
        mindblowPacketPointer = DrawEffectModel((ModelDrawRequest *)&mindblowBallModel, battleOrderingTable + 96, 12, mindblowPacketPointer);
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
 * HOW: It faces the camera, gets brighter for 4 frames, keeps its light for 4 more, and ends.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the picture.
 * Exit: nothing. */
/* @implements 0x004ACA5A ff7 DrawMindblowChargeSpark */
void DrawMindblowChargeSpark(void)
{
    MovingEffectTask *task;
    int frames;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    mindblowChargeSparkAnimation = GetSecondOfSet(2, mindblowDrawings);
    mindblowChargeSparkTexture = GetSpriteOfSet(2, mindblowDrawings);
    frames = task->frame;
    if (frames < 4) {
        mindblowChargeSparkBlue = frames * 128 / 4;
        mindblowChargeSparkGreen = mindblowChargeSparkBlue;
        mindblowChargeSparkRed = mindblowChargeSparkGreen;
    } else {
        frames -= 4;
        if (frames < 4) {
            mindblowChargeSparkBlue = 128;
            mindblowChargeSparkGreen = mindblowChargeSparkBlue;
            mindblowChargeSparkRed = mindblowChargeSparkGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->valueD, 0);
    mindblowChargeSparkFrame = task->state;
    mindblowPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mindblowChargeSparkAnimation, battleOrderingTable + 112, 12, mindblowPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->z += task->stepZ;
        task->valueA += task->valueB;
        task->stepX += task->valueC;
    }
}

/* WHAT IT DOES: Draws one spark that flies on from the target, and moves it on.
 * HOW: It faces the camera and loses a sixteenth of its speed each frame. After 5 frames it
 *      gets dark in 10 more. It ends earlier when it reaches the ground.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the picture.
 * Exit: nothing. */
/* @implements 0x004ACBBF ff7 DrawMindblowBurstSpark */
void DrawMindblowBurstSpark(void)
{
    MovingEffectTask *task;
    int frames;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    mindblowBurstSparkAnimation = GetSecondOfSet(2, mindblowDrawings);
    mindblowBurstSparkTexture = GetSpriteOfSet(2, mindblowDrawings);
    frames = task->frame;
    if (frames < 5) {
        mindblowBurstSparkBlue = 128;
        mindblowBurstSparkGreen = mindblowBurstSparkBlue;
        mindblowBurstSparkRed = mindblowBurstSparkGreen;
    } else {
        frames -= 5;
        if (frames < 10) {
            mindblowBurstSparkBlue = frames * -128 / 10 + 128;
            mindblowBurstSparkGreen = mindblowBurstSparkBlue;
            mindblowBurstSparkRed = mindblowBurstSparkGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->valueD, 0);
    mindblowBurstSparkFrame = task->state;
    mindblowPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mindblowBurstSparkAnimation, battleOrderingTable + 112, 12, mindblowPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->z += task->stepZ;
        task->valueA += task->valueB;
        task->stepX += task->valueC;
        task->stepZ = task->stepZ * 0xf00 >> 12;
        task->valueB = task->valueB * 0xf00 >> 12;
        task->valueC = task->valueC * 0xf00 >> 12;
        if (task->valueA > 0) {
            task->state = 0xffff;
        }
    }
}
