#include "game.h"

/* WHAT IT DOES: Loads the drawings of the energy shot: 9 models and 4 sprites from the folder
 *      SPECIAL/ENERGY.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0050CD00 ff7 LoadEnergyShotDrawings */
void LoadEnergyShotDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !energyShotDrawings) {
        fileCount = 13;
        files = energyShotFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/ENERGY", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&energyShotDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the energy shot, an attack of an enemy: a ball of energy with a beam
 *      behind it is shot at the target and a dome of light opens there.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0050CD90 ff7 PlayEnergyShot */
void PlayEnergyShot(int targetMask, int attacker)
{
    LoadEnergyShotDrawings();
    StartEnergyShot(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task of every target of the energy shot.
 * HOW: The targets follow each other with a pause of 4. Asks for the drawings once more, though
 *      they are there already.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0050CDAA ff7 StartEnergyShot */
void StartEnergyShot(int targetMask, int attacker)
{
    LoadEnergyShotDrawings();
    ForEachTarget(targetMask, attacker, 4, (int)StartEnergyShotOnTarget);
}

/* WHAT IT DOES: Starts the task of the energy shot for one target and aims it.
 * HOW: The task keeps the place where the shot leaves the attacker and, where other tasks hold
 *      their movement, the middle of the target. The turn from one to the other goes to the
 *      aiming matrix, which all targets share. The stage fades to three quarters black in 10
 *      frames, and the sound of the shot plays.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0050CDCB ff7 StartEnergyShotOnTarget */
void StartEnergyShotOnTarget(int targetArg, int attacker)
{
    s16 thisDirection[2];
    s16 offsetZ;
    MovingEffectTask *task;
    int unused;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunEnergyShot)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart6, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    thisDirection[0] = task->stepX - task->x;
    thisDirection[1] = task->stepY - task->y;
    offsetZ = task->stepZ - task->z;
    BuildDirectionMatrix((PsxMatrix *)thisDirection, (PsxMatrix *)energyShotAimMatrix);
    task->target = targetArg;
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0xc00, 10);
    PlayBattleSoundAtActor(250, attacker, 64);
}

/* WHAT IT DOES: Runs the energy shot on one target frame by frame.
 * HOW: Frame 0 starts the light at the attacker, the beam and the ball, which need 6 frames to
 *      the target. Explosions show at random places around the target in frames 7 to 13, two a
 *      frame. Frame 10 opens the dome with a ring and throws up 20 fragments with a sound.
 *      Frame 35 tells the battle of the hit. The task ends at 45 and the stage gets light
 *      again.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050CED0 ff7 RunEnergyShot */
void RunEnergyShot(void)
{
    int curNotUsed[3];
    ShownEffectTask *newTask;
    int ownUnused;
    s16 index;
    s16 theLength;
    MovingEffectTask *task;
    s16 toTarget[2];
    s16 theToTargetZ;
    int unused[2];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEnergyShotMuzzleLight)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
        }
        if (!task->frame) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEnergyShotBeam)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
            toTarget[0] = task->stepX - newTask->x;
            toTarget[1] = task->stepY - newTask->y;
            theToTargetZ = task->stepZ - newTask->z;
            theLength = PsxSquareRoot0(toTarget[0] * toTarget[0] + toTarget[1] * toTarget[1] + theToTargetZ * theToTargetZ);
            newTask->valueD = theLength * 0x1200 / 0xbb8;
            newTask->stepD = 0;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEnergyShotBall)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
            newTask->valueD = theLength;
            newTask->stepD = 0;
        }
        if (task->frame > 6 && task->frame < 14) {
            for (index = 0; index < 2; index++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEnergyShotExplosion)];
                newTask->x = task->stepX + rand() % 0x4b0 + (-600);
                newTask->y = task->stepY + rand() % 0x4b0 + (-600);
                newTask->z = task->stepZ + rand() % 0x4b0 + (-600);
            }
        }
        if (task->frame == 10) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEnergyShotDome)];
            newTask->x = task->stepX;
            newTask->y = 0;
            newTask->z = task->stepZ;
            newTask->stepC = 0;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEnergyShotRing)];
            newTask->x = task->stepX;
            newTask->y = 0xfed4;
            newTask->z = task->stepZ;
            for (index = 0; index < 20; index++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawEnergyShotFragment)];
                newTask->x = task->stepX;
                newTask->z = task->stepZ;
                newTask->y = 0;
                RandomPointOnSphere(-250, 100, (PointWork *)((int)newTask + 12));
                newTask->stepC = rand() % 7;
            }
            PlayBattleSoundAtActor(356, task->target, 64);
        }
        if (task->frame == 35) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = 0xffff;
            FadeStageBrightness(0, 10);
        }
    }
}

/* WHAT IT DOES: Moves and draws one fragment that the energy shot throws up.
 * HOW: It faces the camera, spins by 512 a frame, is pulled down by 20 a frame and jumps up
 *      again from the ground. stepC picks its picture. Fades from frame 23 on and ends at 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050D2E2 ff7 DrawEnergyShotFragment */
void DrawEnergyShotFragment(void)
{
    s16 theTurn[2];
    s16 spinUsed;
    int turnMatrix[8];
    s16 thisMatrix;
    s16 myMatrixRowA[2];
    s16 matrixMiddle;
    s16 matrixRowC;
    s16 scaleTail[8];
    s16 index;
    int projectionFlags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    energyShotFragmentAnimation = GetSecondOfSet(11, energyShotDrawings);
    energyShotFragmentTexture = GetSpriteOfSet(11, energyShotDrawings);
    for (index = 0; index < 3; index++) {
        *(s16 *)((char *)&matrixRowC + index * 2) = 0;
        myMatrixRowA[index + 1] = 0;
        *(s16 *)((char *)&thisMatrix + index * 2) = 0;
    }
    energyShotBrightness = oneTask->frame < 22 ? 8 : 30 - oneTask->frame;
    theTurn[1] = 0;
    theTurn[0] = theTurn[1];
    spinUsed = oneTask->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleTail + 2), &projectionFlags);
    scaleTail[0] = 0x2000;
    matrixMiddle = scaleTail[0];
    thisMatrix = matrixMiddle;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    energyShotFragmentFrame = oneTask->stepC;
    energyShotFragmentCode = energyShotBrightness - 8 ? 46 : 44;
    energyShotFragmentBlue = energyShotBrightness * 16;
    energyShotFragmentGreen = energyShotFragmentBlue;
    energyShotFragmentRed = energyShotFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&energyShotFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        if (oneTask->y > 0) {
            oneTask->y = 0;
            oneTask->stepY *= -1;
        }
        oneTask->stepY += 20;
        oneTask->valueC += 512;
        oneTask->frame++;
        if (oneTask->frame == 30) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a ring that runs out from the target.
 * HOW: Grows by 1500 a frame and fades. Ends at 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050D565 ff7 DrawEnergyShotRing */
void DrawEnergyShotRing(void)
{
    int ringMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    energyShotRingModel = GetDrawingOfSet(6, energyShotDrawings);
    PsxRotMatrix((EffectScratchVector *)energyShotRingTurn, (PsxTurnMatrix *)ringMatrix);
    scaleZ = task->frame * 0x5dc;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)ringMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)ringMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    energyShotRingFade = task->frame * 256;
    energyShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&energyShotRingModel, battleOrderingTable + 112, 12, energyShotPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the dome of light at the target, lets clouds rise around it and shakes
 *      the camera.
 * HOW: Two domes turn against each other, the inner one a little smaller, with a model of light
 *      between them. For 22 frames six clouds a frame start on a circle that gets wider by 80.
 *      The brightness is counted down from frame 15 on, but it is set anew to 16 each frame, so
 *      the dome never fades. Ends at 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050D696 ff7 DrawEnergyShotDome */
void DrawEnergyShotDome(void)
{
    int ownUnused;
    s16 theTurn[2];
    s16 angleZ;
    int notUsed[3];
    int domeMatrix[4];
    int shiftXYUsed[2];
    int theShiftZ[2];
    s16 brightness;
    PictureEffectTask *oneCloud;
    s16 count;
    int unused[2];
    EffectTask *dome;
    s16 distance;
    int curViewMatrix[8];
    s16 oneAngle;
    int unusedKept[2];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    dome = &effectTasks[currentEffectTask];
    energyShotDomeModel = GetDrawingOfSet(7, energyShotDrawings);
    brightness = 16;
    theTurn[1] = dome->frame * 64;
    angleZ = 0;
    theTurn[0] = angleZ;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)domeMatrix);
    curScaleZ = dome->frame * 300 + 0x1000;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)domeMatrix, (ScaleWork *)&scale);
    *(int *)((char *)shiftXYUsed + 2) = dome->x;
    *(int *)((char *)shiftXYUsed + 6) = dome->y;
    *(int *)((char *)theShiftZ + 2) = dome->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)domeMatrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    PsxSetFarColour(0, 0, 0);
    energyShotDomeModelFlags = 40;
    energyShotDomeFade = brightness * 8;
    energyShotDomeModel = GetDrawingOfSet(7, energyShotDrawings);
    energyShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&energyShotDomeModel, battleOrderingTable + 112, 12, energyShotPacketPointer);
    energyShotDomeModelFlags = 168;
    energyShotDomeModel = GetDrawingOfSet(8, energyShotDrawings);
    energyShotDomeFade = 0x1000 - brightness * 512;
    energyShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&energyShotDomeModel, battleOrderingTable + 112, 12, energyShotPacketPointer);
    theTurn[1] = -dome->frame * 64;
    angleZ = 0;
    theTurn[0] = angleZ;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)domeMatrix);
    curScaleZ = dome->frame * 280 + 0x800;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)domeMatrix, (ScaleWork *)&scale);
    *(int *)((char *)shiftXYUsed + 2) = dome->x;
    *(int *)((char *)shiftXYUsed + 6) = dome->y;
    *(int *)((char *)theShiftZ + 2) = dome->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)domeMatrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    energyShotDomeModelFlags = 40;
    energyShotDomeFade = brightness * 8;
    energyShotDomeModel = GetDrawingOfSet(7, energyShotDrawings);
    energyShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&energyShotDomeModel, battleOrderingTable + 112, 12, energyShotPacketPointer);
    if (battlePaused) {
    } else {
        if (dome->frame < 22) {
            distance = dome->frame * 80;
            for (count = 0; count < 6; count++) {
                oneAngle = rand() % 0x1000;
                oneCloud = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawEnergyShotCloud)];
                oneCloud->x = dome->x + (PsxCos(oneAngle) * distance >> 12);
                oneCloud->z = dome->z + (PsxSin(oneAngle) * distance >> 12);
                oneCloud->y = 0xff6a;
                oneCloud->pictureIndex = 2;
            }
        }
        cameraTargetY += dome->frame % 2 * 16 - 8;
        if (dome->frame > 14) {
            brightness--;
        }
        dome->frame++;
        if (dome->frame == 30) {
            dome->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a cloud that rises at the edge of the dome.
 * HOW: The sprite uses the first of the battle's effect sheets. Runs as a draw task and ends
 *      after its last frame.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0050DA9E ff7 DrawEnergyShotCloud */
void DrawEnergyShotCloud(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    energyShotCloudAnimation = GetSecondOfSet(10, energyShotDrawings);
    energyShotCloudTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2800, 0);
    energyShotCloudFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&energyShotCloudAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && energyShotCloudAnimation) {
        task->frame++;
        if (task->frame >= energyShotCloudAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws an explosion of the energy shot at the target.
 * HOW: Plays the sprite frame by frame and ends after its last frame. It takes number 11 of the
 *      set, the sprite of the fragments; the last sprite of the set, number 12, is never used.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050DB6F ff7 DrawEnergyShotExplosion */
void DrawEnergyShotExplosion(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    energyShotExplosionAnimation = GetSecondOfSet(11, energyShotDrawings);
    energyShotExplosionTexture = GetSpriteOfSet(11, energyShotDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    energyShotExplosionFrame = task->frame;
    energyShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&energyShotExplosionAnimation, battleOrderingTable + 112, 12, energyShotPacketPointer);
    if (!battlePaused && energyShotExplosionAnimation) {
        task->frame++;
        if (task->frame >= energyShotExplosionAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light at the attacker when the shot leaves.
 * HOW: Gets smaller by 600 a frame and flickers between two pictures. Fades from frame 7 on and
 *      ends at 10.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050DC40 ff7 DrawEnergyShotMuzzleLight */
void DrawEnergyShotMuzzleLight(void)
{
    s16 brightness;
    EffectTask *light;

    light = &effectTasks[currentEffectTask];
    energyShotMuzzleLightAnimation = GetSecondOfSet(9, energyShotDrawings);
    energyShotMuzzleLightTexture = GetSpriteOfSet(9, energyShotDrawings);
    brightness = light->frame < 6 ? 4 : 10 - light->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 4), 0x3000 - light->frame * 600, 0);
    energyShotMuzzleLightFrame = light->frame % 2;
    energyShotMuzzleLightBlue = brightness * 32;
    energyShotMuzzleLightGreen = energyShotMuzzleLightBlue;
    energyShotMuzzleLightRed = energyShotMuzzleLightGreen;
    energyShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&energyShotMuzzleLightAnimation, battleOrderingTable + 112, 12, energyShotPacketPointer);
    if (!battlePaused) {
        light->frame++;
        if (light->frame == 10) {
            light->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the beam between the attacker and the ball.
 * HOW: Two models turned with the aiming matrix. The beam reaches the target in 6 frames, goes
 *      on past it and gets thinner by 512 a frame. It is meant to fade from frame 7 on, but the
 *      brightness is set anew each frame, so it stays the same. Ends at 10.
 * Entry: none; reads the running effect task; valueD is the length.
 * Exit: nothing. */
/* @implements 0x0050DD6E ff7 DrawEnergyShotBeam */
void DrawEnergyShotBeam(void)
{
    int matrix[4];
    int matrixPlace[2];
    int shiftZ[2];
    ShownEffectTask *beam;
    int ownViewMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    beam = (ShownEffectTask *)&effectTasks[currentEffectTask];
    energyShotBrightness = 8;
    PsxRotMatrixYXZ((EffectScratchVector *)energyShotBeamTurn, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)energyShotAimMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    curScaleZ = 0x2000 - beam->frame * 512;
    scale = curScaleZ;
    scaleY = beam->valueD * beam->frame / 6;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)matrixPlace + 2) = beam->x;
    *(int *)((char *)matrixPlace + 6) = beam->y;
    *(int *)((char *)shiftZ + 2) = beam->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    PsxSetFarColour(0, 0, 0);
    energyShotBeamFade = 0x1000 - energyShotBrightness * 256;
    energyShotBeamModel = GetDrawingOfSet(1, energyShotDrawings);
    energyShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&energyShotBeamModel, battleOrderingTable + 112, 12, energyShotPacketPointer);
    energyShotBeamModel = GetDrawingOfSet(2, energyShotDrawings);
    energyShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&energyShotBeamModel, battleOrderingTable + 112, 12, energyShotPacketPointer);
    if (battlePaused) {
    } else {
        if (beam->frame > 6) {
            energyShotBrightness -= 2;
        }
        beam->frame++;
        if (beam->frame == 10) {
            beam->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the ball of energy.
 * HOW: The ball goes along the aiming matrix, reaches the target in 6 frames and goes on past
 *      it. It is made of three models and a light that flickers. It is meant to fade from frame
 *      3 on, but the brightness is set anew each frame, so it stays the same. Ends at 10.
 * Entry: none; reads the running effect task; valueD is the distance.
 * Exit: nothing. */
/* @implements 0x0050DF35 ff7 DrawEnergyShotBall */
void DrawEnergyShotBall(void)
{
    int projectionFlagsKept;
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *task;
    int viewMatrix[8];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    energyShotBallLightAnimation = GetSecondOfSet(9, energyShotDrawings);
    energyShotBallLightTexture = GetSpriteOfSet(9, energyShotDrawings);
    energyShotBrightness = 8;
    energyShotBallX = 0;
    energyShotBallY = 0;
    energyShotBallZ = task->valueD * task->frame / 6;
    energyShotAimPlaceX = task->x;
    energyShotAimPlaceY = task->y;
    energyShotAimPlaceZ = task->z;
    PsxSetRotMatrix((PsxTurnMatrix *)energyShotAimMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)energyShotAimMatrix);
    PsxRotTransSV((EffectScratchVector *)&energyShotBallX, (EffectScratchVector *)&energyShotBallX, &projectionFlagsKept);
    PsxRotMatrixYXZ((EffectScratchVector *)energyShotBallTurn, (PsxMatrix *)thisMatrix);
    PsxMulMatrix0((PsxMatrix *)energyShotAimMatrix, (PsxMatrix *)thisMatrix, (PsxTurnMatrix *)thisMatrix);
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)energyShotBallScale);
    *(int *)((char *)shiftXY + 2) = energyShotBallX;
    *(int *)((char *)shiftXY + 6) = energyShotBallY;
    *(int *)((char *)shiftZBuffer + 2) = energyShotBallZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    energyShotBallFade = energyShotBrightness * 16;
    energyShotBallModel = GetDrawingOfSet(3, energyShotDrawings);
    energyShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&energyShotBallModel, battleOrderingTable + 112, 12, energyShotPacketPointer);
    energyShotBallModel = GetDrawingOfSet(4, energyShotDrawings);
    energyShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&energyShotBallModel, battleOrderingTable + 112, 12, energyShotPacketPointer);
    energyShotBallModel = GetDrawingOfSet(5, energyShotDrawings);
    energyShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&energyShotBallModel, battleOrderingTable + 112, 12, energyShotPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)&energyShotBallX, 0x3000, 0);
    energyShotBallLightBlue = energyShotBrightness * 20;
    energyShotBallLightGreen = energyShotBallLightBlue;
    energyShotBallLightRed = energyShotBallLightGreen;
    energyShotBallLightFrame = task->frame % 2;
    energyShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&energyShotBallLightAnimation, battleOrderingTable + 112, 12, energyShotPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame > 2) {
            energyShotBrightness--;
        }
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}
