#include "game.h"

/* WHAT IT DOES: Starts the effect of the attack Triangle Attack of the Mover.
 * HOW: Hands on to the routine that loads and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054F9C0 ff7 StartTriangleAttackEffect */
void StartTriangleAttackEffect(int targets, int user)
{
    StartTriangleAttackOnTargets(targets, user);
}

/* WHAT IT DOES: Loads the models and sprites of the attack Triangle Attack.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for thirteen models and eight sprites of the folder SPECIAL/TRIANGLE with keep kind 0:
 *      six pictures of electricity for the pyramid, two parts of the pyramid, the light, four
 *      pictures of electricity on the ground, four hits, a picture of the shared sheet, two
 *      bolts and the glow.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x0054F9D5 ff7 LoadTriangleAttackEffect */
void LoadTriangleAttackEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !triangleAttackSet) {
        myDrawingCount = 21;
        drawings = triangleAttackFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/TRIANGLE", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&triangleAttackSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Loads the set if needed and starts the attack for each target with its sound.
 * HOW: The targets follow each other after four frames. The sound comes from the attacker.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054FA65 ff7 StartTriangleAttackOnTargets */
void StartTriangleAttackOnTargets(int targets, int user)
{
    LoadTriangleAttackEffect();
    ForEachTarget(targets, user, 4, (int)StartTriangleAttackAtTarget);
    PlayBattleSoundAtActor(255, user, 0);
}

/* WHAT IT DOES: Starts the attack at one target.
 * HOW: Notes the middle of the attacker and the middle of the target; the first is not used
 *      further on.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054FA9A ff7 StartTriangleAttackAtTarget */
void StartTriangleAttackAtTarget(int targetArg, int user)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunTriangleAttack)];
    GetActorBonePosition(user, battleActorStates[user].centerPart, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the attack at one target: the pyramid, the electricity and the hit.
 * HOW: On the first frame the pyramid appears at a fixed place, 600 above the ground, and is
 *      given a fifth of the way to a point 2000 units above the target. On frame 38 the
 *      electricity on the ground and the glow start, and the stage gets darker. From frame 59
 *      to 62 one hit and two pictures of the shared sheet a frame flash up around the target.
 *      The light spreads on frame 60, and on frame 63 the target shows its hit with its sound.
 *      Ends on frame 80, when the stage gets its light back. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054FB10 ff7 RunTriangleAttack */
void RunTriangleAttack(void)
{
    int notUsed[13];
    MovingEffectTask *part;
    int unusedValue;
    s16 ownI;
    int thisUnused;
    MovingEffectTask *oneAttack;
    int unused;

    oneAttack = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneAttack->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunTriangleAttackPyramid)];
            part->x = 0;
            part->y = 0xfda8;
            part->z = 0xf95c;
            part->stepX = (oneAttack->stepX - part->x) / 5;
            part->stepY = (-0x7d0 - part->y) / 5;
            part->stepZ = (oneAttack->stepZ - part->z) / 5;
            part->valueD = 0x6000;
            part->stepC = 0;
        }
        if (oneAttack->frame == 38) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTriangleAttackGround)];
            part->x = oneAttack->stepX;
            part->y = oneAttack->stepY;
            part->z = oneAttack->stepZ;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTriangleAttackGlow)];
            part->x = oneAttack->stepX;
            part->y = oneAttack->stepY;
            part->z = oneAttack->stepZ;
            stageColourBlue = 32;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            FadeStageBrightness(0x1000, 10);
        }
        if (oneAttack->frame == 60) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTriangleAttackLight)];
            part->x = oneAttack->stepX;
            part->y = oneAttack->stepY;
            part->z = oneAttack->stepZ;
        }
        if (oneAttack->frame == 63) {
            ShowTargetHit(oneAttack->target);
            PlayBattleSoundAtActor(149, oneAttack->target, 0);
        }
        if (oneAttack->frame > 58 && oneAttack->frame < 63) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTriangleAttackHit)];
            part->x = oneAttack->stepX;
            part->y = oneAttack->stepY;
            part->z = oneAttack->stepZ;
            part->x += rand() % 600 - 300;
            part->y += rand() % 600 - 300;
            part->z += rand() % 600 - 300;
            part->valueC = rand() % 4;
            for (ownI = 0; ownI < 2; ownI++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTriangleAttackHit)];
                part->x = oneAttack->stepX;
                part->y = oneAttack->stepY;
                part->z = oneAttack->stepZ;
                part->x += rand() % 0x640 - 800;
                part->y += rand() % 0x640 - 800;
                part->z += rand() % 0x640 - 800;
                part->valueC = 4;
            }
        }
        oneAttack->frame++;
        if (oneAttack->frame == 80) {
            FadeStageBrightness(0, 10);
            oneAttack->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the five short pictures of the hit at the target.
 * HOW: A sprite that faces the camera at twice its size. Number 4 is darker than the others and
 *      takes its texture from the third effect sheet of the battle. It ends after its last
 *      picture. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054FF39 ff7 DrawTriangleAttackHit */
void DrawTriangleAttackHit(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC - 4 ? 0x2000 : 0x2000, 0);
    triangleAttackHitFrame = task->frame;
    triangleAttackHitBlue = task->valueC - 4 ? 96 : 64;
    triangleAttackHitGreen = triangleAttackHitBlue;
    triangleAttackHitRed = triangleAttackHitGreen;
    triangleAttackHitAnimation = GetSecondOfSet(triangleAttackHitSprites[task->valueC], triangleAttackSet);
    if (task->valueC != 4) {
        triangleAttackHitTexture = GetSpriteOfSet(triangleAttackHitSprites[task->valueC], triangleAttackSet);
    } else {
        triangleAttackHitTexture = GetBattleTexture(3, battleResources);
    }
    triangleAttackPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&triangleAttackHitAnimation, battleOrderingTable + 112, 12, triangleAttackPacketPointer);
    if (battlePaused) {
    } else if (triangleAttackHitAnimation) {
        task->frame++;
        if (task->frame >= triangleAttackHitAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light that spreads over the target.
 * HOW: The model faces the viewer, starts at half its size, grows by 600 of 4096 a frame and is
 *      faded by 256. It ends after 16 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055008D ff7 DrawTriangleAttackLight */
void DrawTriangleAttackLight(void)
{
    int projectionFlagsKept;
    int turnMatrix[8];
    s16 thisMatrix;
    s16 myMatrixRow1[2];
    s16 scaleYY;
    s16 scaleRow2;
    s16 scaleZZ[8];
    s16 column;
    EffectTask *light;

    light = &effectTasks[currentEffectTask];
    triangleAttackLightRequest = GetDrawingOfSet(8, triangleAttackSet);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&scaleRow2 + column * 2) = 0;
        myMatrixRow1[column + 1] = 0;
        *(s16 *)((char *)&thisMatrix + column * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)light + 4), (EffectScratchWork *)((char *)scaleZZ + 2), &projectionFlagsKept);
    scaleZZ[0] = light->frame * 600 + 0x800;
    scaleYY = scaleZZ[0];
    thisMatrix = scaleYY;
    PsxRotMatrixYXZ((EffectScratchVector *)triangleAttackLightAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    PsxSetFarColour(0, 0, 0);
    triangleAttackLightFade = light->frame * 256;
    triangleAttackPacketPointer = DrawEffectModel((ModelDrawRequest *)&triangleAttackLightRequest, battleOrderingTable + 112, 12, triangleAttackPacketPointer);
    if (battlePaused) {
    } else {
        light->frame++;
        if (light->frame == 16) {
            light->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the pyramid that comes down over the target.
 * HOW: It is made of electricity that changes its picture each frame, the model tri.rsd, and
 *      four faces of the model kaku.rsd, three of which lean by 109 degrees and stand a third
 *      of a turn apart, as in a tetrahedron. For 15 frames it flickers and gets brighter. In 5
 *      frames it flies above the target while it turns, turns for 5 more, then spins faster,
 *      shrinks and sinks onto the target. It ends after 40 frames. Its brightness is one value
 *      of the program. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00550207 ff7 RunTriangleAttackPyramid */
void RunTriangleAttackPyramid(void)
{
    int theSideMatrix[4];
    int sideXY[2];
    int sideZUsed[2];
    s16 turns[2];
    s16 angleZ;
    int finalMatrix[8];
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int thisUnused;
    s16 face;
    s16 ownSideAngles[2];
    s16 thisSideTurnZ;
    MovingEffectTask *myPyramid;
    int unused[10];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    myPyramid = (MovingEffectTask *)&effectTasks[currentEffectTask];
    triangleAttackBodyRequest = GetDrawingOfSet(6, triangleAttackSet);
    triangleAttackFaceRequest = GetDrawingOfSet(7, triangleAttackSet);
    if (myPyramid->frame >= 15 || !(myPyramid->frame % 2)) {
        turns[0] = myPyramid->stepC;
        turns[1] = myPyramid->stepC + 0x800;
        angleZ = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
        scaleZ = myPyramid->valueD;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        *(int *)((char *)placeXY + 2) = myPyramid->x;
        *(int *)((char *)placeXY + 6) = myPyramid->y;
        *(int *)((char *)placeZ + 2) = myPyramid->z;
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)finalMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)finalMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)finalMatrix);
        PsxSetFarColour(0, 0, 0);
        triangleAttackElectricFade = triangleAttackPyramidLevel;
        triangleAttackElectricRequest = GetDrawingOfSet(triangleAttackElectricModels[myPyramid->frame % 6], triangleAttackSet);
        triangleAttackPacketPointer = DrawEffectModel((ModelDrawRequest *)&triangleAttackElectricRequest, battleOrderingTable + 112, 12, triangleAttackPacketPointer);
        triangleAttackBodyFade = 0x1000 - triangleAttackPyramidLevel * 32;
        triangleAttackPacketPointer = DrawEffectModel((ModelDrawRequest *)&triangleAttackBodyRequest, battleOrderingTable + 112, 12, triangleAttackPacketPointer);
        triangleAttackFaceFade = 0x1000 - triangleAttackPyramidLevel * 32;
        triangleAttackPacketPointer = DrawEffectModel((ModelDrawRequest *)&triangleAttackFaceRequest, battleOrderingTable + 112, 12, triangleAttackPacketPointer);
        turns[0] = myPyramid->stepC;
        turns[1] = myPyramid->stepC + 0x800;
        angleZ = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
        for (face = 0; face < 3; face++) {
            ownSideAngles[0] = 0x4d8;
            ownSideAngles[1] = face * 0x555;
            thisSideTurnZ = 0;
            PsxRotMatrixYXZ((EffectScratchVector *)ownSideAngles, (PsxMatrix *)finalMatrix);
            PsxMulMatrix0((PsxMatrix *)matrix, (PsxMatrix *)finalMatrix, (PsxTurnMatrix *)theSideMatrix);
            PsxScaleMatrix((PsxMatrix *)theSideMatrix, (ScaleWork *)&scaleX);
            *(int *)((char *)sideXY + 2) = myPyramid->x;
            *(int *)((char *)sideXY + 6) = myPyramid->y;
            *(int *)((char *)sideZUsed + 2) = myPyramid->z;
            PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)theSideMatrix, (PsxMatrixNode *)theSideMatrix);
            PsxSetRotMatrix((PsxTurnMatrix *)theSideMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)theSideMatrix);
            triangleAttackFaceFade = 0x1000 - triangleAttackPyramidLevel * 32;
            triangleAttackPacketPointer = DrawEffectModel((ModelDrawRequest *)&triangleAttackFaceRequest, battleOrderingTable + 112, 12, triangleAttackPacketPointer);
        }
    }
    if (battlePaused) {
    } else {
        if (myPyramid->frame < 15) {
            triangleAttackPyramidLevel += 8;
        }
        if (myPyramid->frame >= 15 && myPyramid->frame < 20) {
            myPyramid->x += myPyramid->stepX;
            myPyramid->y += myPyramid->stepY;
            myPyramid->z += myPyramid->stepZ;
            myPyramid->stepC += 128;
        }
        if (myPyramid->frame >= 20 && myPyramid->frame < 25) {
            myPyramid->stepC += 128;
        }
        if (myPyramid->frame >= 25) {
            myPyramid->stepC += 256;
            myPyramid->valueD -= 0x7d0;
            myPyramid->y += 80;
            triangleAttackPyramidLevel -= 4;
        }
        myPyramid->frame++;
        if (myPyramid->frame == 40) {
            myPyramid->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the electricity that runs over the ground under the target.
 * HOW: One of four models, the next one each frame, is drawn twice on the ground: at three
 *      times its size turning one way and at five times turning the other way, 64 a frame. It
 *      gets brighter for 8 frames and darker after frame 12, and ends after 20. Nothing moves
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005506AB ff7 DrawTriangleAttackGround */
void DrawTriangleAttackGround(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    EffectTask *theTask;

    theTask = &effectTasks[currentEffectTask];
    turns[1] = theTask->frame * 64;
    angleZ = 0;
    turns[0] = angleZ;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrix);
    triangleAttackGroundScaleZ = 0x3000;
    triangleAttackGroundScaleX = triangleAttackGroundScaleZ;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&triangleAttackGroundScaleX);
    *(int *)((char *)placeXY + 2) = theTask->x;
    *(int *)((char *)placeXY + 6) = 0;
    *(int *)((char *)placeZ + 2) = theTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    triangleAttackGroundFade = triangleAttackGroundLevel * 4;
    triangleAttackGroundRequest = GetDrawingOfSet(triangleAttackGroundModels[theTask->frame % 4], triangleAttackSet);
    triangleAttackPacketPointer = DrawEffectModel((ModelDrawRequest *)&triangleAttackGroundRequest, battleOrderingTable + 112, 12, triangleAttackPacketPointer);
    turns[1] = -theTask->frame * 64;
    angleZ = 0;
    turns[0] = angleZ;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrix);
    triangleAttackGroundScaleZ = 0x5000;
    triangleAttackGroundScaleX = triangleAttackGroundScaleZ;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&triangleAttackGroundScaleX);
    *(int *)((char *)placeXY + 2) = theTask->x;
    *(int *)((char *)placeXY + 6) = 0;
    *(int *)((char *)placeZ + 2) = theTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    triangleAttackPacketPointer = DrawEffectModel((ModelDrawRequest *)&triangleAttackGroundRequest, battleOrderingTable + 112, 12, triangleAttackPacketPointer);
    if (battlePaused) {
    } else {
        if (theTask->frame < 8) {
            triangleAttackGroundLevel++;
        }
        if (theTask->frame > 12) {
            triangleAttackGroundLevel--;
        }
        theTask->frame++;
        if (theTask->frame == 20) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the glow at the target and sends out the bolts.
 * HOW: Two pictures take turns; the size follows half a sine wave up to four times. In the
 *      first 12 frames one bolt a frame starts, each in one of twelve directions in a fixed
 *      mixed order, moved a little at random. It ends after 20 frames. Nothing moves while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005508EF ff7 DrawTriangleAttackGlow */
void DrawTriangleAttackGlow(void)
{
    MovingEffectTask *bolt;
    EffectTask *theTask;

    theTask = &effectTasks[currentEffectTask];
    triangleAttackGlowAnimation = GetSecondOfSet(20, triangleAttackSet);
    triangleAttackGlowTexture = GetSpriteOfSet(20, triangleAttackSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)theTask + 4), PsxSin(theTask->frame * 102) << 14 >> 12, 0);
    triangleAttackGlowFrame = theTask->frame % 2;
    triangleAttackPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&triangleAttackGlowAnimation, battleOrderingTable + 112, 12, triangleAttackPacketPointer);
    if (battlePaused) {
    } else {
        if (theTask->frame < 12) {
            bolt = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawTriangleAttackBolt)];
            bolt->x = theTask->x;
            bolt->y = theTask->y;
            bolt->z = theTask->z;
            bolt->stepY = 0;
            bolt->stepX = 0;
            bolt->stepZ = triangleAttackBoltDirections[theTask->frame] * 340 + rand() % 200 + (-100);
            bolt->valueC = rand() % 2;
        }
        theTask->frame++;
        if (theTask->frame == 20) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one bolt that strikes out of the glow.
 * HOW: The sprite faces the camera at three times its size, turned to its direction; there are
 *      two kinds. It stays at its place and ends after its last picture. Nothing moves while
 *      the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00550A84 ff7 DrawTriangleAttackBolt */
void DrawTriangleAttackBolt(void)
{
    int ownUnused[2];
    int turnMatrix[8];
    s16 thisMatrix;
    s16 myMatrixRow1[2];
    s16 scaleYY;
    s16 scaleRow2;
    s16 scaleZZ[8];
    s16 column;
    int projectionFlags;
    PictureEffectTask *oneTask;

    oneTask = (PictureEffectTask *)&drawTasks[currentDrawTask];
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&scaleRow2 + column * 2) = 0;
        myMatrixRow1[column + 1] = 0;
        *(s16 *)((char *)&thisMatrix + column * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleZZ + 2), &projectionFlags);
    scaleZZ[0] = 0x3000;
    scaleYY = scaleZZ[0];
    thisMatrix = scaleYY;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)oneTask + 12), (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    triangleAttackBoltFrame = oneTask->frame;
    triangleAttackBoltAnimation = GetSecondOfSet(triangleAttackBoltSprites[oneTask->valueB], triangleAttackSet);
    triangleAttackBoltTexture = GetSpriteOfSet(triangleAttackBoltSprites[oneTask->valueB], triangleAttackSet);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&triangleAttackBoltAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else if (triangleAttackBoltAnimation) {
        oneTask->frame++;
        if (oneTask->frame >= triangleAttackBoltAnimation->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}
