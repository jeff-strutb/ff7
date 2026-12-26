#include "game.h"

/* WHAT IT DOES: Loads the model and pictures of the enemy attack that pours poison over the
 *      target.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the six files of the folder SPECIAL/SHOWER with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the poison shower is loaded. */
/* @implements 0x00525100 ff7 LoadPoisonShowerEffect */
void LoadPoisonShowerEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !poisonShowerSet) {
        myDrawingCount = 6;
        drawings = poisonShowerFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SHOWER", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&poisonShowerSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that pours poison over the target.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00525190 ff7 StartPoisonShowerEffect */
void StartPoisonShowerEffect(int targets, int attacker)
{
    StartPoisonShowerOnTargets(targets, attacker);
}

/* WHAT IT DOES: Loads the poison shower and starts it for every target.
 * HOW: Starts one attack for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005251A5 ff7 StartPoisonShowerOnTargets */
void StartPoisonShowerOnTargets(int targets, int attacker)
{
    LoadPoisonShowerEffect();
    ForEachTarget(targets, attacker, 4, (int)StartPoisonShowerOnTarget);
}

/* WHAT IT DOES: Starts the poison shower for one target, with its sound.
 * HOW: Notes a point on the attacker and the middle of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005251C6 ff7 StartPoisonShowerOnTarget */
void StartPoisonShowerOnTarget(int targetArg, int attacker)
{
    EffectTask *newTask;
    int unused;

    newTask = &effectTasks[StartEffectTask((int)RunPoisonShower)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->target = targetArg;
    PlayBattleSoundAtActor(287, attacker, 0);
}

/* WHAT IT DOES: Directs the stream of poison, the splashes, the fountain and the hit.
 * HOW: Frame 0 starts the stream from the attacker, frame 32 plays a sound at the target.
 *      Frames 41 to 47 show two splashes a frame: one on an arc 800 around the target, one at a
 *      random place close to it. Frame 48 starts the light with its fountain, frame 90 shows
 *      the hit. Ends on frame 100; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00525252 ff7 RunPoisonShower */
void RunPoisonShower(void)
{
    int ownUnused[11];
    ShownEffectTask *newTask;
    int notUsed[2];
    s16 curAngle;
    MovingEffectTask *ownTask;
    s16 wayX;
    s16 depthWay;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunPoisonShowerStream)];
            newTask->valueC = PsxArcTan(ownTask->stepX - ownTask->x, ownTask->stepZ - ownTask->z);
            newTask->x = ownTask->x;
            newTask->y = ownTask->y;
            newTask->z = ownTask->z;
            wayX = ownTask->stepX - newTask->x;
            depthWay = ownTask->stepZ - newTask->z;
            newTask->valueD = PsxSquareRoot0(wayX * wayX + depthWay * depthWay) / 24;
        }
        if (ownTask->frame == 32) {
            PlayBattleSoundAtActor(267, ownTask->target, 0);
        }
        if (ownTask->frame == 48) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPoisonShowerLight)];
            newTask->x = ownTask->stepX;
            newTask->y = ownTask->stepY;
            newTask->z = ownTask->stepZ;
        }
        if (ownTask->frame > 40 && ownTask->frame < 48) {
            curAngle = (ownTask->frame - 40) * 512 - 0x400;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPoisonShowerSplash)];
            GetActorBonePosition(ownTask->target, battleActorStates[ownTask->target].centerPart, (PointWork *)((int)newTask + 4));
            newTask->x += PsxCos(curAngle) * 800 >> 12;
            newTask->y += PsxSin(curAngle) * 800 >> 12;
            newTask->stepD = 1;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPoisonShowerSplash)];
            GetActorBonePosition(ownTask->target, battleActorStates[ownTask->target].centerPart, (PointWork *)((int)newTask + 4));
            newTask->x += rand() % 600 - 300;
            newTask->y += rand() % 600 - 300;
            newTask->z += rand() % 600 - 300;
            newTask->stepD = 0;
        }
        if (ownTask->frame == 90) {
            ShowTargetHit(ownTask->target);
        }
        ownTask->frame++;
        if (ownTask->frame == 100) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one splash at the target of the poison shower.
 * HOW: The kind picks one of two sprites and its size; the smaller one uses a shared texture of
 *      the battle. The task ends after the last frame of the sprite.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005255A5 ff7 DrawPoisonShowerSplash */
void DrawPoisonShowerSplash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->pictureIndex ? 0x3000 : 0x2000, 0);
    poisonShowerSplashFrame = task->frame;
    poisonShowerSplashAnimation = GetSecondOfSet(poisonShowerSplashSprites[task->pictureIndex], poisonShowerSet);
    if (task->pictureIndex) {
        poisonShowerSplashTexture = GetSpriteOfSet(poisonShowerSplashSprites[task->pictureIndex], poisonShowerSet);
    } else {
        poisonShowerSplashTexture = GetBattleTexture(3, battleResources);
    }
    poisonShowerPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&poisonShowerSplashAnimation, battleOrderingTable + 112, 12, poisonShowerPacketPointer);
    if (battlePaused) {
    } else if (poisonShowerSplashAnimation) {
        task->frame++;
        if (task->frame >= poisonShowerSplashAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light in the poisoned target and lets drops spray out of the ground
 *      under it.
 * HOW: The model faces the camera, grows by 200 and fades by 64 a frame. The matrix is set up
 *      by hand: its turn is cleared to the size on the diagonal. For 35 frames two drops a
 *      frame go up in random directions, in three sizes. Ends on frame 60.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005256C6 ff7 DrawPoisonShowerLight */
void DrawPoisonShowerLight(void)
{
    int curDepthFlag;
    int turnMatrix[9];
    s16 matrix;
    s16 matrixRowLocal[2];
    s16 ownMiddleScale;
    s16 lastRow;
    s16 lastScale[8];
    MovingEffectTask *dropUsed;
    s16 i;
    int notUsed;
    EffectTask *ownTask;
    int spare;
    s16 angle;

    ownTask = &effectTasks[currentEffectTask];
    poisonShowerLightModel = GetDrawingOfSet(0, poisonShowerSet);
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&lastRow + i * 2) = 0;
        matrixRowLocal[i + 1] = 0;
        *(s16 *)((char *)&matrix + i * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)ownTask + 4), (EffectScratchWork *)((char *)lastScale + 2), &curDepthFlag);
    lastScale[0] = ownTask->frame * 200 + 0x800;
    ownMiddleScale = lastScale[0];
    matrix = ownMiddleScale;
    PsxRotMatrixYXZ((EffectScratchVector *)poisonShowerLightAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    PsxSetFarColour(0, 0, 0);
    poisonShowerLightFade = ownTask->frame * 64;
    poisonShowerPacketPointer = DrawEffectModel((ModelDrawRequest *)&poisonShowerLightModel, battleOrderingTable + 112, 12, poisonShowerPacketPointer);
    if (battlePaused) {
    } else {
        if (ownTask->frame < 35) {
            for (i = 0; i < 2; i++) {
                dropUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawPoisonShowerDrop)];
                dropUsed->x = ownTask->x;
                dropUsed->y = 0;
                dropUsed->z = ownTask->z;
                angle = rand() % 0x1000;
                dropUsed->stepX = PsxSin(angle) * 60 >> 12;
                dropUsed->stepZ = PsxCos(angle) * 60 >> 12;
                dropUsed->stepY = -150 - rand() % 50;
                dropUsed->valueD = rand() % 3 * 256 + 0x600;
            }
        }
        ownTask->frame++;
        if (ownTask->frame == 60) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one drop of the poison fountain.
 * HOW: The drop is pulled down by 10 a frame and fades in the last eight of its 30 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052593D ff7 DrawPoisonShowerDrop */
void DrawPoisonShowerDrop(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    poisonShowerDropAnimation = GetSecondOfSet(2, poisonShowerSet);
    poisonShowerDropTexture = GetSpriteOfSet(2, poisonShowerSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, 0);
    poisonShowerDropBlue = (task->frame < 22 ? 8 : 30 - task->frame) * 16;
    poisonShowerDropGreen = poisonShowerDropBlue;
    poisonShowerDropRed = poisonShowerDropGreen;
    poisonShowerPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&poisonShowerDropAnimation, battleOrderingTable + 112, 12, poisonShowerPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepY += 10;
        task->frame++;
        if (task->frame == 30) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Pours the stream of poison out of the attacker.
 * HOW: Every frame starts one bubble that needs 24 frames for the way along the ground. The
 *      direction swings to and fro, and the circle of water around a bubble gets wider and
 *      narrower, both with a sine. Ends after 32 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00525A8F ff7 RunPoisonShowerStream */
void RunPoisonShowerStream(void)
{
    s16 swingAnglesArea[2];
    s16 swingAngleZ;
    int flag;
    s16 bubbleSpeed[2];
    s16 speedZ;
    int swingMatrixUsed[4];
    int matrixShift[2];
    int shiftZ[2];
    ShownEffectTask *ownBubble;
    s16 ownRadius;
    ShownEffectTask *oneTask;

    oneTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        ownRadius = (PsxSin(oneTask->frame * 64) * 320 >> 12) + 320;
        ownBubble = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPoisonShowerBubble)];
        ownBubble->x = oneTask->x;
        ownBubble->y = oneTask->y;
        ownBubble->z = oneTask->z;
        ownBubble->stepD = oneTask->frame >> 1;
        ownBubble->valueD = ownRadius * 5;
        ownBubble->stepC = ownRadius;
        ownBubble->valueC = rand() % 0x1000;
        bubbleSpeed[0] = 0;
        bubbleSpeed[1] = 0;
        speedZ = oneTask->valueD;
        swingAnglesArea[0] = 0;
        swingAnglesArea[1] = -PsxSin(oneTask->frame * 136) / 16;
        swingAngleZ = 512;
        PsxRotMatrixZYX((ShownEffectTask *)swingAnglesArea, (PsxMatrixNode *)swingMatrixUsed);
        PsxRotMatrixY(oneTask->valueC, (PsxMatrix *)swingMatrixUsed);
        *(int *)((char *)shiftZ + 2) = 0;
        *(int *)((char *)matrixShift + 6) = *(int *)((char *)shiftZ + 2);
        *(int *)((char *)matrixShift + 2) = *(int *)((char *)matrixShift + 6);
        PsxSetRotMatrix((PsxTurnMatrix *)swingMatrixUsed);
        PsxSetTransMatrix((PsxMatrixNode *)swingMatrixUsed);
        PsxRotTransSV((EffectScratchVector *)bubbleSpeed, (EffectScratchVector *)((int)ownBubble + 12), &flag);
        oneTask->frame++;
        if (oneTask->frame == 32) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one bubble of poison with water that circles around it.
 * HOW: The bubble keeps to the picture it was given. The water circles at the distance of the
 *      bubble's radius, in the plane of the screen's width and height. Both move on together
 *      and end when the number of frames is twice that of the sprite.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00525C3E ff7 DrawPoisonShowerBubble */
void DrawPoisonShowerBubble(void)
{
    s16 waterPlace[2];
    s16 thisWaterPlaceZ;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    poisonShowerBubbleAnimation = GetSecondOfSet(1, poisonShowerSet);
    poisonShowerBubbleTexture = GetSpriteOfSet(1, poisonShowerSet);
    poisonShowerWaterAnimation = GetSecondOfSet(3, poisonShowerSet);
    poisonShowerWaterTexture = GetSpriteOfSet(3, poisonShowerSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    poisonShowerBubbleFrame = task->stepD;
    poisonShowerPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&poisonShowerBubbleAnimation, battleOrderingTable + 112, 12, poisonShowerPacketPointer);
    waterPlace[0] = task->x + (PsxCos(task->valueC) * task->stepC >> 12);
    waterPlace[1] = task->y + (PsxSin(task->valueC) * task->stepC >> 12);
    thisWaterPlaceZ = task->z;
    PlaceScaledBillboard((EffectScratchVector *)waterPlace, task->valueD, 0);
    poisonShowerPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&poisonShowerWaterAnimation, battleOrderingTable + 112, 12, poisonShowerPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->valueC += 256;
        if (poisonShowerBubbleAnimation) {
            task->frame++;
            if (task->frame >> 1 >= poisonShowerBubbleAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}
