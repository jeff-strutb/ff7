#include "game.h"

/* WHAT IT DOES: Loads the models and sprites of the attacks Icicle Drop and Cave-in.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for four models and three sprites of the folder special/turara with keep kind 0: three
 *      icicles, a ring, a cloud and two kinds of splinters.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x005383F0 ff7 LoadIcicleEffect */
void LoadIcicleEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !icicleSet) {
        myDrawingCount = 7;
        drawings = icicleFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/turara", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&icicleSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attacks Icicle Drop of the Icicle and Cave-in of the
 *      Demons Gate.
 * HOW: Loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00538480 ff7 StartIcicleEffect */
void StartIcicleEffect(int targets, int user)
{
    LoadIcicleEffect();
    StartIcicleOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the icicles for each target, with the sound, and makes the stage blue.
 * HOW: A task that ends the effect starts first. The targets follow each other after four
 *      frames. The stage goes to dark blue over 10 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053849A ff7 StartIcicleOnTargets */
void StartIcicleOnTargets(int targets, int user)
{
    StartEffectTask((int)EndIcicleEffect);
    ForEachTarget(targets, user, 4, (int)StartIcicleAtTarget);
    PlayBattleSoundAtActor(366, user, 64);
    stageColourGreen = 0;
    stageColourRed = stageColourGreen;
    stageColourBlue = 64;
    FadeStageBrightness(0x1000, 10);
}

/* WHAT IT DOES: Waits for the end of the effect and gives the stage its light back.
 * HOW: The frame number only flips between 0 and 1. When no other effect task is left, it gives
 *      the stage its light back over 10 frames and ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005384FE ff7 EndIcicleEffect */
void EndIcicleEffect(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    task->frame ^= 1;
    if (effectTaskCount <= 1) {
        FadeStageBrightness(0, 10);
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Starts the icicles over one target.
 * HOW: Notes the middle of the attacker, which is not used further on, the middle of the target
 *      and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053854A ff7 StartIcicleAtTarget */
void StartIcicleAtTarget(int target, int user)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunIcicleDrop)];
    GetActorBonePosition(user, battleActorStates[user].centerPart, (PointWork *)((int)task + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 12));
    task->pictureIndex = target;
}

/* WHAT IT DOES: Runs the attack on one target: the icicles, the ring, the clouds and the hit.
 * HOW: On the first frame five icicles start on a circle of 500 units around the target,
 *      between 3000 and 5000 units up, about a fifth of a turn apart. On frame 10 a ring
 *      spreads over the ground, and for four frames two clouds and two splinters a frame fly
 *      out from there. On frame 30 the target shows its hit. Ends on frame 45. Halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005385C0 ff7 RunIcicleDrop */
void RunIcicleDrop(void)
{
    int notUsed[13];
    MovingEffectTask *part;
    int spare;
    s16 iNow;
    s16 angle;
    int thisUnused[2];
    MovingEffectTask *dropKept;
    int unused[2];

    dropKept = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!dropKept->frame) {
            angle = rand() % 0x1000;
            for (iNow = 0; iNow < 5; iNow++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFallingIcicle)];
                part->x = dropKept->stepX + (PsxCos(angle) * 500 >> 12);
                part->z = dropKept->stepZ + (PsxSin(angle) * 500 >> 12);
                part->y = -0xbb8 - rand() % 0x7d0;
                part->stepY = 100;
                part->stepC = angle;
                part->valueD = 0;
                part->valueC = rand() % 3;
                angle += rand() % 200 + 720;
            }
        }
        if (dropKept->frame == 10) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawIcicleGroundRing)];
            part->x = dropKept->stepX;
            part->z = dropKept->stepZ;
            part->y = 0;
        }
        if (dropKept->frame >= 10 && dropKept->frame < 14) {
            for (iNow = 0; iNow < 2; iNow++) {
                angle = rand() % 0x1000;
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawIcicleCloud)];
                part->stepX = PsxCos(angle) * 100 >> 12;
                part->stepZ = PsxSin(angle) * 100 >> 12;
                part->stepY = -rand() % 100;
                part->x = dropKept->stepX + part->stepX * 4;
                part->z = dropKept->stepZ + part->stepZ * 4;
                part->y = 0;
            }
            for (iNow = 0; iNow < 2; iNow++) {
                angle = rand() % 0x1000;
                part = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawIcicleSplinter)];
                part->stepX = PsxCos(angle) * 100 >> 12;
                part->stepZ = PsxSin(angle) * 100 >> 12;
                part->stepY = -300 - rand() % 200;
                part->x = dropKept->stepX + part->stepX * 4;
                part->z = dropKept->stepZ + part->stepZ * 4;
                part->y = 0;
                part->valueC = iNow;
            }
        }
        if (dropKept->frame == 30) {
            ShowTargetHit(dropKept->stepD);
        }
        dropKept->frame++;
        if (dropKept->frame == 45) {
            dropKept->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one splinter of ice that flies up from the ground.
 * HOW: A sprite of one of two kinds that faces the camera and spins by 256 a frame. It asks for
 *      1.5 times its size, but the turn is written over the size, so it is drawn in its normal
 *      size. It falls by 40 more each frame. From frame 12 on it gets darker, and it ends after
 *      20 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00538982 ff7 DrawIcicleSplinter */
void DrawIcicleSplinter(void)
{
    s16 turns[2];
    s16 angleZ;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&drawTasks[currentDrawTask];
    turns[1] = 0;
    turns[0] = turns[1];
    angleZ = task->frame * 256;
    PlaceIcicleSprite((EffectScratchVector *)((int)task + 4), (EffectScratchVector *)turns, 0x1800);
    icicleSplinterTexture = GetSpriteOfSet(icicleSplinterSprites[task->valueC], icicleSet);
    icicleSplinterAnimation = GetSecondOfSet(icicleSplinterSprites[task->valueC], icicleSet);
    icicleSplinterBlue = (task->frame < 12 ? 8 : 20 - task->frame) * 16;
    icicleSplinterGreen = icicleSplinterBlue;
    icicleSplinterRed = icicleSplinterGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&icicleSplinterAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        task->stepY += 40;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a turned sprite that faces the camera at a point.
 * HOW: Projects the point into the view of the camera, puts the size on the diagonal of the
 *      matrix and turns it. The turn is worked out into the same matrix afterwards, so that the
 *      size is written over.
 * Entry: the point, the turn and the size.
 * Exit: the matrix, which is the present one. */
/* @implements 0x00538B08 ff7 PlaceIcicleSprite */
int PlaceIcicleSprite(EffectScratchVector *point, EffectScratchVector *angles, s16 size)
{
    s16 column;
    int projectionFlags;

    for (column = 0; column < 3; column++) {
        icicleSpriteMatrixRow2[column] = 0;
        icicleSpriteMatrixRow1[column] = 0;
        icicleSpriteMatrix[column] = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans(point, (EffectScratchWork *)icicleSpriteShift, &projectionFlags);
    icicleSpriteScaleZ = size;
    icicleSpriteScaleY = icicleSpriteScaleZ;
    icicleSpriteMatrix[0] = icicleSpriteScaleY;
    PsxRotMatrixYXZ(angles, (PsxMatrix *)&icicleSpriteMatrix[0]);
    PsxSetRotMatrix((PsxTurnMatrix *)&icicleSpriteMatrix[0]);
    PsxSetTransMatrix((PsxMatrixNode *)&icicleSpriteMatrix[0]);
    return (int)&icicleSpriteMatrix[0];
}

/* WHAT IT DOES: Draws one cloud that drifts out from under the icicles.
 * HOW: A sprite that faces the camera at twice its size and moves by its speed. It ends after
 *      its last picture. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00538BDF ff7 DrawIcicleCloud */
void DrawIcicleCloud(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    icicleCloudFrame = task->frame;
    icicleCloudTexture = GetSpriteOfSet(4, icicleSet);
    icicleCloudAnimation = GetSecondOfSet(4, icicleSet);
    iciclePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&icicleCloudAnimation, battleOrderingTable + 112, 12, iciclePacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame >= icicleCloudAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one icicle.
 * HOW: It falls by 50 more each frame until it is 100 units under the ground, and from then on
 *      tips over by 64 a frame. From frame 17 on it gets darker, and it ends after 25 frames.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00538CE7 ff7 RunFallingIcicle */
void RunFallingIcicle(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int unused[5];
    ShownEffectTask *icicle;
    int unusedNow[8];

    icicle = (ShownEffectTask *)&effectTasks[currentEffectTask];
    turns[0] = icicle->valueD;
    turns[1] = icicle->stepC;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)icicleScale);
    *(int *)((char *)placeXY + 2) = icicle->x;
    *(int *)((char *)placeXY + 6) = icicle->y;
    *(int *)((char *)placeZ + 2) = icicle->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    icicleModelRequest = GetDrawingOfSet(icicleModels[icicle->valueC], icicleSet);
    icicleModelFade = (icicle->frame < 17 ? 8 : 25 - icicle->frame) * 16;
    iciclePacketPointer = DrawEffectModel((ModelDrawRequest *)&icicleModelRequest, battleOrderingTable + 112, 12, iciclePacketPointer);
    if (battlePaused) {
    } else {
        if (icicle->y < 100) {
            icicle->stepY += 50;
            icicle->y += icicle->stepY;
        } else {
            icicle->valueD += 64;
        }
        icicle->frame++;
        if (icicle->frame == 25) {
            icicle->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring that spreads over the ground when the icicles land.
 * HOW: The model grows from nothing by 2000 of 4096 a frame and is faded by 273 a frame. It
 *      ends after 15 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00538E7E ff7 DrawIcicleGroundRing */
void DrawIcicleGroundRing(void)
{
    int viewMatrix[12];
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    icicleRingScaleZ = task->frame * 0x7d0;
    icicleRingScaleY = icicleRingScaleZ;
    icicleRingMatrix = icicleRingScaleY;
    icicleRingX = task->x;
    icicleRingY = task->y;
    icicleRingZ = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&icicleRingMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    icicleRingFade = task->frame * 273;
    icicleRingRequest = GetDrawingOfSet(3, icicleSet);
    iciclePacketPointer = DrawEffectModel((ModelDrawRequest *)&icicleRingRequest, battleOrderingTable + 112, 12, iciclePacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}
