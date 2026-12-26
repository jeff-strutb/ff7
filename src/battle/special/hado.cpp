#include "game.h"

/* WHAT IT DOES: Loads the drawings of the wave shot: 9 models and 5 sprites from the folder
 *      SPECIAL/HADO.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0050B7C0 ff7 LoadWaveShotDrawings */
void LoadWaveShotDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !waveShotDrawings) {
        fileCount = 14;
        files = waveShotFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/HADO", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&waveShotDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the wave shot, an attack of an enemy: a ball of energy with a beam
 *      behind it is shot at the target and a dome of light opens there.
 * HOW: Sets the brightness of beam, ball and dome to their first values, loads the drawings
 *      when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0050B850 ff7 PlayWaveShot */
void PlayWaveShot(int targetMask, int attacker)
{
    waveShotDomeBrightness = 16;
    waveShotBeamBrightness = 8;
    waveShotBallBrightness = 8;
    LoadWaveShotDrawings();
    StartWaveShot(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task of every target of the wave shot.
 * HOW: The targets follow each other with a pause of 4.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0050B885 ff7 StartWaveShot */
void StartWaveShot(int targetMask, int attacker)
{
    ForEachTarget(targetMask, attacker, 4, (int)StartWaveShotOnTarget);
}

/* WHAT IT DOES: Starts the task of the wave shot for one target and aims it.
 * HOW: The task keeps the place where the shot leaves the attacker and, where other tasks hold
 *      their movement, the middle of the target. The turn from one to the other goes to the
 *      aiming matrix, which all targets share. The stage fades to three quarters black in 10
 *      frames, and the sound of the shot plays.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x0050B8A1 ff7 StartWaveShotOnTarget */
void StartWaveShotOnTarget(int targetArg, int attacker)
{
    s16 thisDirection[2];
    s16 offsetZ;
    MovingEffectTask *task;
    int unused;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunWaveShot)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart6, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    thisDirection[0] = task->stepX - task->x;
    thisDirection[1] = task->stepY - task->y;
    offsetZ = task->stepZ - task->z;
    BuildDirectionMatrix((PsxMatrix *)thisDirection, (PsxMatrix *)waveShotAimMatrix);
    task->target = targetArg;
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0xc00, 10);
    PlayBattleSoundAtActor(250, attacker, 64);
}

/* WHAT IT DOES: Runs the wave shot on one target frame by frame.
 * HOW: Frame 0 starts the light at the attacker, the beam and the ball, which need 6 frames to
 *      the target. Explosions show at random places around the target in frames 7 to 13, two a
 *      frame. Frame 10 opens the dome with a ring and throws up 20 fragments with a sound.
 *      Frame 35 tells the battle of the hit. The task ends at 45 and the stage gets light
 *      again.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050B9A6 ff7 RunWaveShot */
void RunWaveShot(void)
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
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveShotMuzzleLight)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
        }
        if (!task->frame) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveShotBeam)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
            toTarget[0] = task->stepX - newTask->x;
            toTarget[1] = task->stepY - newTask->y;
            theToTargetZ = task->stepZ - newTask->z;
            theLength = PsxSquareRoot0(toTarget[0] * toTarget[0] + toTarget[1] * toTarget[1] + theToTargetZ * theToTargetZ);
            newTask->valueD = theLength * 0x1200 / 0xbb8;
            newTask->stepD = 0;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveShotBall)];
            newTask->x = task->x;
            newTask->y = task->y;
            newTask->z = task->z;
            newTask->valueD = theLength;
            newTask->stepD = 0;
        }
        if (task->frame > 6 && task->frame < 14) {
            for (index = 0; index < 2; index++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveShotExplosion)];
                newTask->x = task->stepX + rand() % 0x4b0 + (-600);
                newTask->y = task->stepY + rand() % 0x4b0 + (-600);
                newTask->z = task->stepZ + rand() % 0x4b0 + (-600);
            }
        }
        if (task->frame == 10) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveShotDome)];
            newTask->x = task->stepX;
            newTask->y = 0;
            newTask->z = task->stepZ;
            newTask->stepC = 0;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveShotRing)];
            newTask->x = task->stepX;
            newTask->y = 0xfed4;
            newTask->z = task->stepZ;
            for (index = 0; index < 20; index++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveShotFragment)];
                newTask->x = task->stepX;
                newTask->z = task->stepZ;
                newTask->y = 0;
                RandomPointOnSphere(-250, 100, (PointWork *)((int)newTask + 12));
                newTask->stepC = rand() % 7;
            }
            PlayBattleSoundAtActor(374, task->target, 64);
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

/* WHAT IT DOES: Moves and draws one fragment that the wave shot throws up.
 * HOW: It faces the camera, spins by 512 a frame, is pulled down by 20 a frame and jumps up
 *      again from the ground. stepC picks its picture. While it fades the same sprite is taken
 *      from another entry of the set. Fades from frame 23 on and ends at 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050BDB8 ff7 DrawWaveShotFragment */
void DrawWaveShotFragment(void)
{
    s16 theTurn[2];
    s16 spinUsed;
    int turnMatrix[8];
    s16 ownLevel;
    s16 thisMatrix;
    s16 myMatrixRowA[2];
    s16 matrixMiddle;
    s16 matrixRowC;
    s16 scaleTail[8];
    s16 index;
    int projectionFlags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    for (index = 0; index < 3; index++) {
        *(s16 *)((char *)&matrixRowC + index * 2) = 0;
        myMatrixRowA[index + 1] = 0;
        *(s16 *)((char *)&thisMatrix + index * 2) = 0;
    }
    ownLevel = oneTask->frame < 22 ? 8 : 30 - oneTask->frame;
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
    waveShotFragmentFrame = oneTask->stepC;
    if (ownLevel == 8) {
        waveShotFragmentCode = 44;
        waveShotFragmentAnimation = GetSecondOfSet(11, waveShotDrawings);
        waveShotFragmentTexture = GetSpriteOfSet(11, waveShotDrawings);
    } else {
        waveShotFragmentCode = 46;
        waveShotFragmentAnimation = GetSecondOfSet(12, waveShotDrawings);
        waveShotFragmentTexture = GetSpriteOfSet(12, waveShotDrawings);
    }
    waveShotFragmentBlue = ownLevel * 16;
    waveShotFragmentGreen = waveShotFragmentBlue;
    waveShotFragmentRed = waveShotFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveShotFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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
/* @implements 0x0050C060 ff7 DrawWaveShotRing */
void DrawWaveShotRing(void)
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
    waveShotRingModel = GetDrawingOfSet(6, waveShotDrawings);
    PsxRotMatrix((EffectScratchVector *)waveShotRingTurn, (PsxTurnMatrix *)ringMatrix);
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
    waveShotRingFade = task->frame * 256;
    waveShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveShotRingModel, battleOrderingTable + 112, 12, waveShotPacketPointer);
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
 *      The brightness goes down from frame 15 on; it is shared by all targets. Ends at 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050C191 ff7 DrawWaveShotDome */
void DrawWaveShotDome(void)
{
    int ownUnused;
    s16 theTurn[2];
    s16 angleZ;
    int curUnused[3];
    int matrix[4];
    int theShiftXY[2];
    int thisMatrixPlaceZ[2];
    PictureEffectTask *cloud;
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
    theTurn[1] = dome->frame * 64;
    angleZ = 0;
    theTurn[0] = angleZ;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    curScaleZ = dome->frame * 300 + 0x1000;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)theShiftXY + 2) = dome->x;
    *(int *)((char *)theShiftXY + 6) = dome->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = dome->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    PsxSetFarColour(0, 0, 0);
    waveShotDomeModelFlags = 40;
    waveShotDomeFade = waveShotDomeBrightness * 8;
    waveShotDomeModel = GetDrawingOfSet(7, waveShotDrawings);
    waveShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveShotDomeModel, battleOrderingTable + 112, 12, waveShotPacketPointer);
    waveShotDomeModelFlags = 168;
    waveShotDomeModel = GetDrawingOfSet(8, waveShotDrawings);
    waveShotDomeFade = 0x1000 - waveShotDomeBrightness * 512;
    waveShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveShotDomeModel, battleOrderingTable + 112, 12, waveShotPacketPointer);
    theTurn[1] = -dome->frame * 64;
    angleZ = 0;
    theTurn[0] = angleZ;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    curScaleZ = dome->frame * 280 + 0x800;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)theShiftXY + 2) = dome->x;
    *(int *)((char *)theShiftXY + 6) = dome->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = dome->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    waveShotDomeModelFlags = 40;
    waveShotDomeFade = waveShotDomeBrightness * 8;
    waveShotDomeModel = GetDrawingOfSet(7, waveShotDrawings);
    waveShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveShotDomeModel, battleOrderingTable + 112, 12, waveShotPacketPointer);
    if (battlePaused) {
    } else {
        if (dome->frame < 22) {
            distance = dome->frame * 80;
            for (count = 0; count < 6; count++) {
                oneAngle = rand() % 0x1000;
                cloud = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawWaveShotCloud)];
                cloud->x = dome->x + (PsxCos(oneAngle) * distance >> 12);
                cloud->z = dome->z + (PsxSin(oneAngle) * distance >> 12);
                cloud->y = 0xff6a;
                cloud->pictureIndex = 2;
            }
        }
        cameraTargetY += dome->frame % 2 * 16 - 8;
        if (dome->frame > 14) {
            waveShotDomeBrightness--;
        }
        dome->frame++;
        if (dome->frame == 30) {
            dome->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a cloud that rises at the edge of the dome.
 * HOW: The sprite uses the third of the battle's effect sheets. Runs as a draw task and ends
 *      after its last frame.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0050C58D ff7 DrawWaveShotCloud */
void DrawWaveShotCloud(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    waveShotCloudAnimation = GetSecondOfSet(10, waveShotDrawings);
    waveShotCloudTexture = GetBattleTexture(3, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2800, 0);
    waveShotCloudFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveShotCloudAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && waveShotCloudAnimation) {
        task->frame++;
        if (task->frame >= waveShotCloudAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws an explosion of the wave shot at the target.
 * HOW: Plays the sprite frame by frame and ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050C65E ff7 DrawWaveShotExplosion */
void DrawWaveShotExplosion(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    waveShotExplosionAnimation = GetSecondOfSet(13, waveShotDrawings);
    waveShotExplosionTexture = GetSpriteOfSet(13, waveShotDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    waveShotExplosionFrame = task->frame;
    waveShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveShotExplosionAnimation, battleOrderingTable + 112, 12, waveShotPacketPointer);
    if (!battlePaused && waveShotExplosionAnimation) {
        task->frame++;
        if (task->frame >= waveShotExplosionAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light at the attacker when the shot leaves.
 * HOW: Gets smaller by 600 a frame and flickers between two pictures. Fades from frame 7 on and
 *      ends at 10. It takes number 8 of the set, which is a model; the sprite of the light is
 *      number 9.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050C72F ff7 DrawWaveShotMuzzleLight */
void DrawWaveShotMuzzleLight(void)
{
    s16 brightness;
    EffectTask *light;

    light = &effectTasks[currentEffectTask];
    waveShotMuzzleLightAnimation = GetSecondOfSet(8, waveShotDrawings);
    waveShotMuzzleLightTexture = GetSpriteOfSet(8, waveShotDrawings);
    brightness = light->frame < 6 ? 4 : 10 - light->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 4), 0x3000 - light->frame * 600, 0);
    waveShotMuzzleLightFrame = light->frame % 2;
    waveShotMuzzleLightBlue = brightness * 32;
    waveShotMuzzleLightGreen = waveShotMuzzleLightBlue;
    waveShotMuzzleLightRed = waveShotMuzzleLightGreen;
    waveShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveShotMuzzleLightAnimation, battleOrderingTable + 112, 12, waveShotPacketPointer);
    if (!battlePaused) {
        light->frame++;
        if (light->frame == 10) {
            light->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the beam between the attacker and the ball.
 * HOW: Two models turned with the aiming matrix. The beam reaches the target in 6 frames, goes
 *      on past it and gets thinner by 512 a frame. Fades from frame 7 on. Ends at 10.
 * Entry: none; reads the running effect task; valueD is the length.
 * Exit: nothing. */
/* @implements 0x0050C85D ff7 DrawWaveShotBeam */
void DrawWaveShotBeam(void)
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
    PsxRotMatrixYXZ((EffectScratchVector *)waveShotBeamTurn, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)waveShotAimMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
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
    waveShotBeamFade = 0x1000 - waveShotBeamBrightness * 256;
    waveShotBeamModel = GetDrawingOfSet(1, waveShotDrawings);
    waveShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveShotBeamModel, battleOrderingTable + 112, 12, waveShotPacketPointer);
    waveShotBeamModel = GetDrawingOfSet(2, waveShotDrawings);
    waveShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveShotBeamModel, battleOrderingTable + 112, 12, waveShotPacketPointer);
    if (battlePaused) {
    } else {
        if (beam->frame > 6) {
            waveShotBeamBrightness -= 2;
        }
        beam->frame++;
        if (beam->frame == 10) {
            beam->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the ball of energy.
 * HOW: The ball goes along the aiming matrix, reaches the target in 6 frames and goes on past
 *      it. It is made of three models and a light that flickers; for the light it takes number
 *      8 of the set, a model, not the sprite, which is number 9. Fades from frame 3 on. Ends at
 *      10.
 * Entry: none; reads the running effect task; valueD is the distance.
 * Exit: nothing. */
/* @implements 0x0050CA1B ff7 DrawWaveShotBall */
void DrawWaveShotBall(void)
{
    int projectionFlagsKept;
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    ShownEffectTask *task;
    int viewMatrix[8];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    waveShotBallLightAnimation = GetSecondOfSet(8, waveShotDrawings);
    waveShotBallLightTexture = GetSpriteOfSet(8, waveShotDrawings);
    waveShotBallX = 0;
    waveShotBallY = 0;
    waveShotBallZ = task->valueD * task->frame / 6;
    waveShotAimPlaceX = task->x;
    waveShotAimPlaceY = task->y;
    waveShotAimPlaceZ = task->z;
    PsxSetRotMatrix((PsxTurnMatrix *)waveShotAimMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)waveShotAimMatrix);
    PsxRotTransSV((EffectScratchVector *)&waveShotBallX, (EffectScratchVector *)&waveShotBallX, &projectionFlagsKept);
    PsxRotMatrixYXZ((EffectScratchVector *)waveShotBallTurn, (PsxMatrix *)thisMatrix);
    PsxMulMatrix0((PsxMatrix *)waveShotAimMatrix, (PsxMatrix *)thisMatrix, (PsxTurnMatrix *)thisMatrix);
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)waveShotBallScale);
    *(int *)((char *)shiftXY + 2) = waveShotBallX;
    *(int *)((char *)shiftXY + 6) = waveShotBallY;
    *(int *)((char *)shiftZBuffer + 2) = waveShotBallZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    waveShotBallFade = waveShotBallBrightness * 16;
    waveShotBallModel = GetDrawingOfSet(3, waveShotDrawings);
    waveShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveShotBallModel, battleOrderingTable + 112, 12, waveShotPacketPointer);
    waveShotBallModel = GetDrawingOfSet(4, waveShotDrawings);
    waveShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveShotBallModel, battleOrderingTable + 112, 12, waveShotPacketPointer);
    waveShotBallModel = GetDrawingOfSet(5, waveShotDrawings);
    waveShotPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveShotBallModel, battleOrderingTable + 112, 12, waveShotPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)&waveShotBallX, 0x3000, 0);
    waveShotBallLightBlue = waveShotBallBrightness * 20;
    waveShotBallLightGreen = waveShotBallLightBlue;
    waveShotBallLightRed = waveShotBallLightGreen;
    waveShotBallLightFrame = task->frame % 2;
    waveShotPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveShotBallLightAnimation, battleOrderingTable + 112, 12, waveShotPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame > 2) {
            waveShotBallBrightness--;
        }
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}
