#include "game.h"

/* WHAT IT DOES: Loads the models and sprites of the attacks Ultima Beam and Beam Cannon.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for fourteen models and five sprites of the folder SPECIAL/TYOKYU with keep kind 0: the
 *      wave, the ball, the rings, the flash, the glow, four rocks, two inner models, the light,
 *      smoke, splinters, an explosion and the sparks.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x004DB250 ff7 LoadUltimaBeamEffect */
void LoadUltimaBeamEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !ultimaBeamSet) {
        myDrawingCount = 19;
        drawings = ultimaBeamFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/TYOKYU", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&ultimaBeamSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attacks Ultima Beam of the Ultimate Weapon, Beam
 *      Cannon of the Proud Clod and Pale Horse of Safer Sephiroth.
 * HOW: Loads the set if needed and aims the shot. Unlike the attack with the red tint it does
 *      not set its fade levels back, so a second shot in the same battle starts with the levels
 *      the first one left.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004DB2E0 ff7 StartUltimaBeamEffect */
void StartUltimaBeamEffect(int targets, int user)
{
    LoadUltimaBeamEffect();
    AimUltimaBeam(targets, user);
}

/* WHAT IT DOES: Aims the shot and starts the task that runs the effect.
 * HOW: Takes the way from the last attach part of the attacker to the middle of the aim points
 *      of the targets. It keeps a turn matrix that points along this way, and gives the shot a
 *      speed of 600 units a frame. The stage goes dark over 16 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: the task has the place of the muzzle and the speed of the shot. */
/* @implements 0x004DB2FA ff7 AimUltimaBeam */
void AimUltimaBeam(int targets, int user)
{
    int theDirectionX;
    int thisDirectionY;
    int directionZ;
    int ownUnused;
    MovingEffectTask *running;
    s16 way[2];
    s16 wayZ;

    ultimaBeamTargets = targets;
    running = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunUltimaBeam)];
    GetActorBonePosition(user, battleActorStates[user].attachPart15, (PointWork *)((int)running + 4));
    GetTargetsAimCentre(targets, (MovingEffectTask *)&ultimaBeamAimX);
    way[0] = ultimaBeamAimX - running->x;
    theDirectionX = way[0];
    way[1] = ultimaBeamAimY - running->y;
    thisDirectionY = way[1];
    wayZ = ultimaBeamAimZ - running->z;
    directionZ = wayZ;
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)ultimaBeamDirection);
    PsxVectorNormal((EffectScratchWork *)&theDirectionX, (EffectScratchWork *)&theDirectionX);
    running->stepX = theDirectionX * 600 >> 12;
    running->stepY = thisDirectionY * 600 >> 12;
    running->stepZ = directionZ * 600 >> 12;
    running->otherActor = user;
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 16);
}

/* WHAT IT DOES: Runs the shot from the charging to the hits.
 * HOW: On the first frame the flash, the light and the glow at the muzzle start with their
 *      sound. For 16 frames four sparks a frame start on a circle of 2000 units before the
 *      muzzle and are drawn into it. On frame 20 the ball and the wave leave with a second
 *      sound, and the screen turns blue. From frame 21 on the camera shakes up and down by 16.
 *      Between frames 37 and 43 one explosion a frame flies out of each target in a random
 *      direction, 100 units a frame. On frame 40 all targets show their hit, with a sound in
 *      the middle. The stage gets its light back from frame 54 on, and the task ends on frame
 *      70. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DB442 ff7 RunUltimaBeam */
void RunUltimaBeam(void)
{
    s16 turns[2];
    s16 angleZ;
    int projectionFlagsNow;
    s16 pushStore[2];
    s16 pushZ;
    int matrix[4];
    int matrixEnd[2];
    int thisShiftZ[2];
    MovingEffectTask *part;
    int spare;
    s16 theActor;
    s16 angle;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawUltimaBeamMuzzleFlash)];
            part->x = oneTask->x;
            part->y = oneTask->y;
            part->z = oneTask->z;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawUltimaBeamMuzzleLight)];
            part->x = oneTask->x;
            part->y = oneTask->y;
            part->z = oneTask->z;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawUltimaBeamMuzzleGlow)];
            part->x = oneTask->x;
            part->y = oneTask->y;
            part->z = oneTask->z;
            PlayBattleSoundAtActor(395, oneTask->otherActor, 64);
        }
        if (oneTask->frame < 16) {
            for (theActor = 0; theActor < 4; theActor++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawUltimaBeamSpark)];
                part->x = oneTask->x;
                part->y = oneTask->y;
                part->z = oneTask->z;
                angle = rand() % 0x1000;
                part->stepX = PsxCos(angle) * 0x7d0 >> 12;
                part->stepY = PsxSin(angle) * 0x7d0 >> 12;
                part->stepZ = 0x7d0;
            }
        }
        if (oneTask->frame == 20) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawUltimaBeamWave)];
            part->x = oneTask->x;
            part->y = oneTask->y;
            part->z = oneTask->z;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunUltimaBeamBall)];
            part->x = oneTask->x;
            part->y = oneTask->y;
            part->z = oneTask->z;
            part->stepX = oneTask->stepX;
            part->stepY = oneTask->stepY;
            part->stepZ = oneTask->stepZ;
            PlayBattleSoundAtActor(374, oneTask->otherActor, 64);
        }
        if (oneTask->frame == 20) {
            StartEffectTask((int)RunUltimaBeamScreenFlash);
        }
        if (oneTask->frame == 54) {
            FadeStageBrightness(0, 16);
        }
        if (oneTask->frame > 36 && oneTask->frame < 44) {
            for (theActor = 0; theActor < 10; theActor++) {
                if (ultimaBeamTargets & 1 << theActor) {
                    part = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawUltimaBeamExplosion)];
                    GetActorBonePosition(theActor, battleActorStates[theActor].centerPart, (PointWork *)((int)part + 4));
                    pushStore[1] = 100;
                    pushZ = 0;
                    pushStore[0] = pushZ;
                    turns[0] = rand() % 0x1000;
                    angleZ = rand() % 0x1000;
                    turns[1] = 0;
                    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
                    *(int *)((char *)thisShiftZ + 2) = 0;
                    *(int *)((char *)matrixEnd + 6) = *(int *)((char *)thisShiftZ + 2);
                    *(int *)((char *)matrixEnd + 2) = *(int *)((char *)matrixEnd + 6);
                    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
                    PsxSetTransMatrix((PsxMatrixNode *)matrix);
                    PsxRotTransSV((EffectScratchVector *)pushStore, (EffectScratchVector *)((int)part + 12), &projectionFlagsNow);
                }
            }
        }
        if (oneTask->frame == 40) {
            for (theActor = 0; theActor < 10; theActor++) {
                if (ultimaBeamTargets & 1 << theActor) {
                    ShowTargetHit(theActor);
                }
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        if (oneTask->frame > 20) {
            cameraTargetY += 16 - oneTask->frame % 2 * 32;
        }
        oneTask->frame++;
        if (oneTask->frame == 70) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Tints the whole screen blue while the shot flies.
 * HOW: Adds the colour to the picture. The level rises by 15 in each of the first 16 frames and
 *      falls by 15 a frame after frame 34, so that 15 is left when the task ends on frame 50.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DB946 ff7 RunUltimaBeamScreenFlash */
void RunUltimaBeamScreenFlash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(0, 0, ultimaBeamBlueLevel);
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            ultimaBeamBlueLevel += 15;
        }
        if (task->frame > 34) {
            ultimaBeamBlueLevel -= 15;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the glow at the muzzle, which grows and fades.
 * HOW: The model faces the viewer. Its size starts at 1 and grows by 800 of 4096 a frame, while
 *      it is faded by 256 a frame. It ends after 20 frames. Nothing moves while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DB9E8 ff7 DrawUltimaBeamMuzzleGlow */
void DrawUltimaBeamMuzzleGlow(void)
{
    int projectionFlagsKept;
    int turnMatrix[9];
    s16 thisMatrix;
    s16 myMatrixRow1[2];
    s16 scaleYY;
    s16 scaleRow2;
    s16 scaleZZ[8];
    s16 column;
    int spare;
    EffectTask *taskUsed;
    int unused[2];

    taskUsed = &effectTasks[currentEffectTask];
    ultimaBeamGlowRequest = GetDrawingOfSet(7, ultimaBeamSet);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&scaleRow2 + column * 2) = 0;
        myMatrixRow1[column + 1] = 0;
        *(s16 *)((char *)&thisMatrix + column * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)taskUsed + 4), (EffectScratchWork *)((char *)scaleZZ + 2), &projectionFlagsKept);
    scaleZZ[0] = taskUsed->frame * 800 + 0x1000;
    scaleYY = scaleZZ[0];
    thisMatrix = scaleYY;
    PsxRotMatrixYXZ((EffectScratchVector *)ultimaBeamGlowAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    PsxSetFarColour(0, 0, 0);
    ultimaBeamGlowFade = taskUsed->frame * 256;
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamGlowRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    if (battlePaused) {
    } else {
        taskUsed->frame++;
        if (taskUsed->frame == 20) {
            taskUsed->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash that spreads from the muzzle when the attack begins.
 * HOW: The model stands across the way of the shot, grows from nothing by 1500 of 4096 a frame
 *      and is faded by 256 a frame. It ends after 20 frames. Nothing moves while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DBB62 ff7 DrawUltimaBeamMuzzleFlash */
void DrawUltimaBeamMuzzleFlash(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int thisPlaceZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    ultimaBeamFlashRequest = GetDrawingOfSet(6, ultimaBeamSet);
    PsxRotMatrixYXZ((EffectScratchVector *)ultimaBeamFlashAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)ultimaBeamDirection, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->frame * 0x5dc;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)thisPlaceZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    ultimaBeamFlashFade = task->frame * 256;
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamFlashRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one explosion that flies away from a target.
 * HOW: A sprite that faces the camera, six times its size. It moves by its speed each frame and
 *      ends after its last picture. Nothing moves while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x004DBCA8 ff7 DrawUltimaBeamExplosion */
void DrawUltimaBeamExplosion(void)
{
    SmokeEffectTask *task;

    task = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    ultimaBeamExplosionAnimation = GetSecondOfSet(17, ultimaBeamSet);
    ultimaBeamExplosionTexture = GetSpriteOfSet(17, ultimaBeamSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x6000, 0);
    ultimaBeamExplosionFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ultimaBeamExplosionAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (ultimaBeamExplosionAnimation) {
            task->frame++;
            if (task->frame >= ultimaBeamExplosionAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the light and the two turning models at the muzzle while the attack
 *      charges.
 * HOW: Two pictures of the light take turns. The size follows half a sine wave over 40 frames,
 *      from 1 to 5 and back. Two models of the same size stand along the way of the shot and
 *      turn against each other by 256 a frame. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DBDB8 ff7 DrawUltimaBeamMuzzleLight */
void DrawUltimaBeamMuzzleLight(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    s16 swell;
    EffectTask *light;
    int curViewMatrix[8];

    light = &effectTasks[currentEffectTask];
    ultimaBeamLightAnimation = GetSecondOfSet(14, ultimaBeamSet);
    ultimaBeamLightTexture = GetSpriteOfSet(14, ultimaBeamSet);
    swell = PsxSin(light->frame * 51) * 128 >> 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 4), swell * 128 + 0x1000, 0);
    ultimaBeamLightFrame = light->frame % 2;
    ultimaBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ultimaBeamLightAnimation, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    ultimaBeamCoreScaleZ = swell * 128 + 0x1000;
    ultimaBeamCoreScaleY = ultimaBeamCoreScaleZ;
    ultimaBeamCoreScaleX = ultimaBeamCoreScaleY;
    ultimaBeamCoreAngleZ = light->frame * 256;
    PsxRotMatrixYXZ((EffectScratchVector *)ultimaBeamCoreAngles, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)ultimaBeamDirection, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&ultimaBeamCoreScaleX);
    *(int *)((char *)placeXY + 2) = light->x;
    *(int *)((char *)placeXY + 6) = light->y;
    *(int *)((char *)placeZ + 2) = light->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    ultimaBeamCoreRequest = GetDrawingOfSet(12, ultimaBeamSet);
    PsxSetFarColour(0, 0, 0);
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamCoreRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    ultimaBeamCoreAngleZ = -light->frame * 256;
    PsxRotMatrixYXZ((EffectScratchVector *)ultimaBeamCoreAngles, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)ultimaBeamDirection, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&ultimaBeamCoreScaleX);
    *(int *)((char *)placeXY + 2) = light->x;
    *(int *)((char *)placeXY + 6) = light->y;
    *(int *)((char *)placeZ + 2) = light->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    ultimaBeamCoreRequest = GetDrawingOfSet(13, ultimaBeamSet);
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamCoreRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    if (!battlePaused) {
        light->frame++;
        if (light->frame == 40) {
            light->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the wave that shoots out of the muzzle with the ball.
 * HOW: Two models along the way of the shot. They grow by 900 of 4096 a frame along the way and
 *      lose 300 a frame of their width, which starts at 4. They begin half faded, and fade out
 *      from frame 13 on. The task ends after 20 frames. The fade level is one value of the
 *      program and is set only in the data of the program. Nothing moves while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DC07C ff7 DrawUltimaBeamWave */
void DrawUltimaBeamWave(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int thisPlaceZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)ultimaBeamWaveAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)ultimaBeamDirection, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleZ = 0x4000 - task->frame * 300;
    scaleX = scaleZ;
    curScaleY = task->frame * 900;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)thisPlaceZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    ultimaBeamWaveFade = 0x1000 - ultimaBeamWaveLevel * 256;
    ultimaBeamWaveRequest = GetDrawingOfSet(0, ultimaBeamSet);
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamWaveRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    ultimaBeamWaveRequest = GetDrawingOfSet(1, ultimaBeamSet);
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamWaveRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame > 12) {
            ultimaBeamWaveLevel--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the ball of the shot and stirs up what it passes.
 * HOW: Draws the three models of the ball at three times their size, and the light on top at
 *      four times. All get darker from frame 13 on. The ball moves 600 units a frame. Each
 *      frame it sets a hit mark at a random point of a circle of 1200 units around it, and
 *      every second frame it leaves a ring. While it is above the ground it also throws up one
 *      splinter a frame, and every third frame a rock rises within 2000 units. The task ends
 *      after 20 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DC22F ff7 RunUltimaBeamBall */
void RunUltimaBeamBall(void)
{
    int projectionFlagsKept;
    s16 rimPointNow[2];
    s16 thisMarkPlaceZ;
    int turnMatrix[4];
    int shiftXY[2];
    int thisPlaceZ[2];
    MovingEffectTask *child;
    MovingEffectTask *task;
    int viewMatrix[8];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    ultimaBeamBallLightAnimation = GetSecondOfSet(14, ultimaBeamSet);
    ultimaBeamBallLightTexture = GetSpriteOfSet(14, ultimaBeamSet);
    PsxRotMatrixYXZ((EffectScratchVector *)ultimaBeamBallAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)ultimaBeamDirection, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)ultimaBeamBallScale);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)thisPlaceZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    ultimaBeamBallFade = ultimaBeamBallLevel * 16;
    ultimaBeamBallRequest = GetDrawingOfSet(2, ultimaBeamSet);
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamBallRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    ultimaBeamBallRequest = GetDrawingOfSet(3, ultimaBeamSet);
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamBallRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    ultimaBeamBallRequest = GetDrawingOfSet(4, ultimaBeamSet);
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamBallRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    ultimaBeamBallLightBlue = ultimaBeamBallLevel * 20;
    ultimaBeamBallLightGreen = ultimaBeamBallLightBlue;
    ultimaBeamBallLightRed = ultimaBeamBallLightGreen;
    ultimaBeamBallLightFrame = task->frame % 2;
    ultimaBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ultimaBeamBallLightAnimation, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        ultimaBeamShiftX = task->x;
        ultimaBeamShiftY = task->y;
        ultimaBeamShiftZ = task->z;
        PsxSetRotMatrix((PsxTurnMatrix *)ultimaBeamDirection);
        PsxSetTransMatrix((PsxMatrixNode *)ultimaBeamDirection);
        ultimaBeamRandomAngle = rand() % 0x1000;
        rimPointNow[0] = PsxCos(ultimaBeamRandomAngle) * 0x4b0 >> 12;
        rimPointNow[1] = PsxSin(ultimaBeamRandomAngle) * 0x4b0 >> 12;
        thisMarkPlaceZ = 0;
        PsxRotTransSV((EffectScratchVector *)rimPointNow, (EffectScratchVector *)rimPointNow, &projectionFlagsKept);
        StartHitMarkAt((int)rimPointNow, 68, 0);
        if (!(task->frame % 2)) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawUltimaBeamTrailRing)];
            child->x = task->x;
            child->y = task->y;
            child->z = task->z;
        }
        if (task->y < 0) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawUltimaBeamFragment)];
            child->x = task->x;
            child->z = task->z;
            child->y = 0;
            ultimaBeamRandomAngle = rand() % 0x1000;
            child->stepX = PsxCos(ultimaBeamRandomAngle) * 120 >> 12;
            child->stepZ = PsxSin(ultimaBeamRandomAngle) * 120 >> 12;
            child->stepY = -rand() % 300 - 50;
            child->stepC = rand() % 7;
            if (!(task->frame % 3)) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawUltimaBeamRock)];
                child->x = task->x + rand() % 0xfa0 + (-0x7d0);
                child->z = task->z + rand() % 0xfa0 + (-0x7d0);
                child->y = 0;
                child->stepC = rand() % 4;
            }
        }
        if (task->frame > 12) {
            ultimaBeamBallLevel--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one splinter that jumps from the ground.
 * HOW: The sprite faces the camera and spins by 512 a frame. It falls by 20 more each frame and
 *      bounces off the ground with its full speed. From frame 12 on it gets darker and is
 *      blended with the picture. It ends after 20 frames. Nothing moves while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DC747 ff7 DrawUltimaBeamFragment */
void DrawUltimaBeamFragment(void)
{
    s16 turns[2];
    s16 angleZ;
    int turnMatrixKept[8];
    s16 curBrightness;
    s16 matrix;
    s16 theMatrixRow1[2];
    s16 scaleYYKept;
    s16 scaleRow2;
    s16 scaleZZ[8];
    s16 column;
    int projectionFlags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    ultimaBeamFragmentAnimation = GetSecondOfSet(16, ultimaBeamSet);
    ultimaBeamFragmentTexture = GetSpriteOfSet(16, ultimaBeamSet);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&scaleRow2 + column * 2) = 0;
        theMatrixRow1[column + 1] = 0;
        *(s16 *)((char *)&matrix + column * 2) = 0;
    }
    curBrightness = oneTask->frame < 12 ? 8 : 20 - oneTask->frame;
    turns[1] = 0;
    turns[0] = turns[1];
    angleZ = oneTask->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleZZ + 2), &projectionFlags);
    scaleZZ[0] = 0x2000;
    scaleYYKept = scaleZZ[0];
    matrix = scaleYYKept;
    PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)turnMatrixKept);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)turnMatrixKept);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    ultimaBeamFragmentFrame = oneTask->stepC;
    ultimaBeamFragmentCode = curBrightness - 8 ? 46 : 44;
    ultimaBeamFragmentBlue = curBrightness * 16;
    ultimaBeamFragmentGreen = ultimaBeamFragmentBlue;
    ultimaBeamFragmentRed = ultimaBeamFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ultimaBeamFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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
        if (oneTask->frame == 20) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one stone that rises from the ground.
 * HOW: One of four models at half its size. It rises by 200 a frame, turns by 256 and gets
 *      darker by 6. It ends after 20 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DC9C1 ff7 DrawUltimaBeamRock */
void DrawUltimaBeamRock(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int firstModelHere;
    int secondModelWord;
    int thirdModel;
    int theFourthModel;
    ShownEffectTask *taskNow;
    int curViewMatrix[8];

    taskNow = (ShownEffectTask *)&effectTasks[currentEffectTask];
    firstModelHere = 8;
    secondModelWord = 9;
    thirdModel = 10;
    theFourthModel = 11;
    turns[1] = 0;
    turns[0] = turns[1];
    angleZ = taskNow->valueC;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)ultimaBeamRockScale);
    *(int *)((char *)placeXY + 2) = taskNow->x;
    *(int *)((char *)placeXY + 6) = taskNow->y;
    *(int *)((char *)placeZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    ultimaBeamRockFade = 128 - taskNow->frame * 6;
    ultimaBeamRockRequest = GetDrawingOfSet(*(int *)((char *)&firstModelHere + taskNow->stepC * 4), ultimaBeamSet);
    ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamRockRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    if (battlePaused) {
    } else {
        taskNow->y -= 200;
        taskNow->valueC += 256;
        taskNow->frame++;
        if (taskNow->frame == 20) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ring that the ball leaves behind.
 * HOW: The ring stands across the way of the shot. It is not drawn for the first three frames,
 *      so that the ball is ahead of it. It starts at four times its size, shrinks by 400 of
 *      4096 a frame and is faded by 200 a frame. It ends after 20 frames. Nothing moves while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DCB34 ff7 DrawUltimaBeamTrailRing */
void DrawUltimaBeamTrailRing(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int thisPlaceZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    ultimaBeamRingRequest = GetDrawingOfSet(5, ultimaBeamSet);
    if (task->frame > 2) {
        PsxRotMatrixYXZ((EffectScratchVector *)ultimaBeamRingAngles, (PsxMatrix *)turnMatrix);
        PsxMulMatrix0((PsxMatrix *)ultimaBeamDirection, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
        scaleZ = 0x4000 - task->frame * 400;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
        *(int *)((char *)shiftXY + 2) = task->x;
        *(int *)((char *)shiftXY + 6) = task->y;
        *(int *)((char *)thisPlaceZ + 2) = task->z;
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
        ultimaBeamRingFade = task->frame * 200;
        PsxSetFarColour(0, 0, 0);
        ultimaBeamPacketPointer = DrawEffectModel((ModelDrawRequest *)&ultimaBeamRingRequest, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    }
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark that is drawn into the muzzle.
 * HOW: The place of the spark is kept along the way of the shot: across it loses a quarter of
 *      its distance each frame, and along the way it comes back by 200 a frame. Two pictures
 *      take turns. It ends after 10 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DCC94 ff7 DrawUltimaBeamSpark */
void DrawUltimaBeamSpark(void)
{
    int projectionFlags;
    int sparkPlace[2];
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    ultimaBeamSparkAnimation = GetSecondOfSet(18, ultimaBeamSet);
    ultimaBeamSparkTexture = GetSpriteOfSet(18, ultimaBeamSet);
    ultimaBeamShiftX = oneTask->x;
    ultimaBeamShiftY = oneTask->y;
    ultimaBeamShiftZ = oneTask->z;
    PsxSetRotMatrix((PsxTurnMatrix *)ultimaBeamDirection);
    PsxSetTransMatrix((PsxMatrixNode *)ultimaBeamDirection);
    PsxRotTransSV((EffectScratchVector *)((int)oneTask + 12), (EffectScratchVector *)sparkPlace, &projectionFlags);
    PlaceScaledBillboard((EffectScratchVector *)sparkPlace, 0x2000, 0);
    ultimaBeamSparkFrame = oneTask->frame % 2;
    ultimaBeamPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ultimaBeamSparkAnimation, battleOrderingTable + 112, 12, ultimaBeamPacketPointer);
    if (battlePaused) {
    } else {
        oneTask->stepX += (0 - oneTask->stepX) / 4;
        oneTask->stepY += (0 - oneTask->stepY) / 4;
        oneTask->stepZ -= 200;
        oneTask->frame++;
        if (oneTask->frame == 10) {
            oneTask->state = 0xffff;
        }
    }
}
