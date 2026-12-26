#include "game.h"

/* WHAT IT DOES: Loads the models and sprites of the attacks Wave Artillery and Golem Laser.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for eleven models and four sprites of the folder SPECIAL/SYAKU with keep kind 0: the
 *      wave, the ball, the rings, the flash, four stones, the light, smoke, splinters and an
 *      explosion.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x004DCE20 ff7 LoadWaveArtilleryEffect */
void LoadWaveArtilleryEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !waveArtillerySet) {
        myDrawingCount = 15;
        drawings = waveArtilleryFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SYAKU", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&waveArtillerySet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attacks Wave Artillery of the Hundred Gunner and Golem
 *      Laser of the Armored Golem.
 * HOW: Loads the set if needed, sets the tint of the screen to nothing and the levels of the
 *      wave and the ball to full, then aims the shot.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004DCEB0 ff7 StartWaveArtilleryEffect */
void StartWaveArtilleryEffect(int targets, int user)
{
    LoadWaveArtilleryEffect();
    waveArtilleryRedLevel = 0;
    waveArtilleryWaveLevel = 8;
    waveArtilleryBallLevel = 8;
    AimWaveArtillery(targets, user);
}

/* WHAT IT DOES: Aims the shot and starts the task that runs the effect.
 * HOW: Takes the way from the ninth attach part of the attacker to the middle of the aim points
 *      of the targets. It keeps a turn matrix that points along this way, and gives the shot a
 *      speed of 600 units a frame. The stage goes dark over 16 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: the task has the place of the muzzle and the speed of the shot. */
/* @implements 0x004DCEE5 ff7 AimWaveArtillery */
void AimWaveArtillery(int targets, int user)
{
    int theDirectionX;
    int thisDirectionY;
    int directionZ;
    int ownUnused;
    MovingEffectTask *running;
    s16 way[2];
    s16 wayZ;

    waveArtilleryTargets = targets;
    running = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunWaveArtillery)];
    GetActorBonePosition(user, battleActorStates[user].attachPart8, (PointWork *)((int)running + 4));
    GetTargetsAimCentre(targets, (MovingEffectTask *)&waveArtilleryAimX);
    way[0] = waveArtilleryAimX - running->x;
    theDirectionX = way[0];
    way[1] = waveArtilleryAimY - running->y;
    thisDirectionY = way[1];
    wayZ = waveArtilleryAimZ - running->z;
    directionZ = wayZ;
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)waveArtilleryDirection);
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
 * HOW: On the first frame the flash and the light at the muzzle start with their sound. On
 *      frame 20 the ball and the wave leave with a second sound, and the screen turns red. From
 *      frame 21 on the camera shakes up and down by 16. Between frames 37 and 43 one explosion
 *      a frame flies out of each target in a random direction, 80 units a frame. On frame 40
 *      all targets show their hit, with a sound in the middle. The stage gets its light back
 *      from frame 54 on, and the task ends on frame 70. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DD02D ff7 RunWaveArtillery */
void RunWaveArtillery(void)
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
    int thisUnused;
    s16 slot;
    int unused;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveArtilleryMuzzleFlash)];
            part->x = oneTask->x;
            part->y = oneTask->y;
            part->z = oneTask->z;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveArtilleryMuzzleLight)];
            part->x = oneTask->x;
            part->y = oneTask->y;
            part->z = oneTask->z;
            PlayBattleSoundAtActor(372, oneTask->otherActor, 64);
        }
        if (oneTask->frame == 20) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveArtilleryWave)];
            part->x = oneTask->x;
            part->y = oneTask->y;
            part->z = oneTask->z;
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunWaveArtilleryBall)];
            part->x = oneTask->x;
            part->y = oneTask->y;
            part->z = oneTask->z;
            part->stepX = oneTask->stepX;
            part->stepY = oneTask->stepY;
            part->stepZ = oneTask->stepZ;
            PlayBattleSoundAtActor(374, oneTask->otherActor, 64);
        }
        if (oneTask->frame == 20) {
            StartEffectTask((int)RunWaveArtilleryScreenFlash);
        }
        if (oneTask->frame == 54) {
            FadeStageBrightness(0, 16);
        }
        if (oneTask->frame > 36 && oneTask->frame < 44) {
            for (slot = 0; slot < 10; slot++) {
                if (waveArtilleryTargets & 1 << slot) {
                    part = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawWaveArtilleryExplosion)];
                    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)part + 4));
                    pushStore[1] = 80;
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
            for (slot = 0; slot < 10; slot++) {
                if (waveArtilleryTargets & 1 << slot) {
                    ShowTargetHit(slot);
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

/* WHAT IT DOES: Tints the whole screen red while the shot flies.
 * HOW: Adds the colour to the picture. The level rises by 15 in each of the first 16 frames and
 *      falls by 15 a frame after frame 34, so that 15 is left when the task ends on frame 50.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DD416 ff7 RunWaveArtilleryScreenFlash */
void RunWaveArtilleryScreenFlash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(waveArtilleryRedLevel, 0, 0);
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            waveArtilleryRedLevel += 15;
        }
        if (task->frame > 34) {
            waveArtilleryRedLevel -= 15;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash that spreads from the muzzle when the attack begins.
 * HOW: The model stands across the way of the shot, grows from nothing by 1500 of 4096 a frame
 *      and is faded by 256 a frame. It ends after 20 frames. Nothing moves while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DD4B8 ff7 DrawWaveArtilleryMuzzleFlash */
void DrawWaveArtilleryMuzzleFlash(void)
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
    waveArtilleryFlashRequest = GetDrawingOfSet(6, waveArtillerySet);
    PsxRotMatrixYXZ((EffectScratchVector *)waveArtilleryFlashAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)waveArtilleryDirection, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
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
    waveArtilleryFlashFade = task->frame * 256;
    waveArtilleryPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveArtilleryFlashRequest, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one explosion that flies away from a target.
 * HOW: A sprite that faces the camera, four times its size. It moves by its speed each frame
 *      and ends after its last picture. Nothing moves while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x004DD5FE ff7 DrawWaveArtilleryExplosion */
void DrawWaveArtilleryExplosion(void)
{
    SmokeEffectTask *task;

    task = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    waveArtilleryExplosionAnimation = GetSecondOfSet(14, waveArtillerySet);
    waveArtilleryExplosionTexture = GetSpriteOfSet(14, waveArtillerySet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    waveArtilleryExplosionFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveArtilleryExplosionAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (waveArtilleryExplosionAnimation) {
            task->frame++;
            if (task->frame >= waveArtilleryExplosionAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the light at the muzzle while the attack charges.
 * HOW: Two pictures take turns. The size follows half a sine wave over 40 frames, from 1 to 5
 *      and back. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DD70E ff7 DrawWaveArtilleryMuzzleLight */
void DrawWaveArtilleryMuzzleLight(void)
{
    s16 swell;
    EffectTask *light;

    light = &effectTasks[currentEffectTask];
    waveArtilleryLightAnimation = GetSecondOfSet(11, waveArtillerySet);
    waveArtilleryLightTexture = GetSpriteOfSet(11, waveArtillerySet);
    swell = PsxSin(light->frame * 51) * 128 >> 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 4), swell * 128 + 0x1000, 0);
    waveArtilleryLightFrame = light->frame % 2;
    waveArtilleryPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveArtilleryLightAnimation, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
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
 *      program and is set only at the start of the attack. Nothing moves while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DD801 ff7 DrawWaveArtilleryWave */
void DrawWaveArtilleryWave(void)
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
    PsxRotMatrixYXZ((EffectScratchVector *)waveArtilleryWaveAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)waveArtilleryDirection, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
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
    waveArtilleryWaveFade = 0x1000 - waveArtilleryWaveLevel * 256;
    waveArtilleryWaveRequest = GetDrawingOfSet(0, waveArtillerySet);
    waveArtilleryPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveArtilleryWaveRequest, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
    waveArtilleryWaveRequest = GetDrawingOfSet(1, waveArtillerySet);
    waveArtilleryPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveArtilleryWaveRequest, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame > 12) {
            waveArtilleryWaveLevel--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the ball of the shot and stirs up what it passes.
 * HOW: Draws the three models of the ball at three times their size, and the light on top at
 *      four times. All get darker from frame 13 on. The ball moves 600 units a frame and leaves
 *      a ring every second frame. While it is above the ground it also throws up one splinter a
 *      frame, and every third frame a stone rises within 2000 units. The task ends after 20
 *      frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DD9B4 ff7 RunWaveArtilleryBall */
void RunWaveArtilleryBall(void)
{
    int ownUnused;
    int turnMatrix[4];
    int shiftXY[2];
    int thisPlaceZ[2];
    MovingEffectTask *child;
    MovingEffectTask *task;
    int viewMatrix[8];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    waveArtilleryBallLightAnimation = GetSecondOfSet(11, waveArtillerySet);
    waveArtilleryBallLightTexture = GetSpriteOfSet(11, waveArtillerySet);
    PsxRotMatrixYXZ((EffectScratchVector *)waveArtilleryBallAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)waveArtilleryDirection, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)waveArtilleryBallScale);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)thisPlaceZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    waveArtilleryBallFade = waveArtilleryBallLevel * 16;
    waveArtilleryBallRequest = GetDrawingOfSet(2, waveArtillerySet);
    waveArtilleryPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveArtilleryBallRequest, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
    waveArtilleryBallRequest = GetDrawingOfSet(3, waveArtillerySet);
    waveArtilleryPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveArtilleryBallRequest, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
    waveArtilleryBallRequest = GetDrawingOfSet(4, waveArtillerySet);
    waveArtilleryPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveArtilleryBallRequest, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    waveArtilleryBallLightBlue = waveArtilleryBallLevel * 20;
    waveArtilleryBallLightGreen = waveArtilleryBallLightBlue;
    waveArtilleryBallLightRed = waveArtilleryBallLightGreen;
    waveArtilleryBallLightFrame = task->frame % 2;
    waveArtilleryPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveArtilleryBallLightAnimation, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (!(task->frame % 2)) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveArtilleryTrailRing)];
            child->x = task->x;
            child->y = task->y;
            child->z = task->z;
        }
        if (task->y < 0) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveArtilleryFragment)];
            child->x = task->x;
            child->z = task->z;
            child->y = 0;
            waveArtillerySplinterAngle = rand() % 0x1000;
            child->stepX = PsxCos(waveArtillerySplinterAngle) * 120 >> 12;
            child->stepZ = PsxSin(waveArtillerySplinterAngle) * 120 >> 12;
            child->stepY = -rand() % 300 - 50;
            child->stepC = rand() % 7;
            if (!(task->frame % 3)) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveArtilleryRock)];
                child->x = task->x + rand() % 0xfa0 + (-0x7d0);
                child->z = task->z + rand() % 0xfa0 + (-0x7d0);
                child->y = 0;
                child->stepC = rand() % 4;
            }
        }
        if (task->frame > 12) {
            waveArtilleryBallLevel--;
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
/* @implements 0x004DDE0F ff7 DrawWaveArtilleryFragment */
void DrawWaveArtilleryFragment(void)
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
    waveArtilleryFragmentAnimation = GetSecondOfSet(13, waveArtillerySet);
    waveArtilleryFragmentTexture = GetSpriteOfSet(13, waveArtillerySet);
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
    waveArtilleryFragmentFrame = oneTask->stepC;
    waveArtilleryFragmentCode = curBrightness - 8 ? 46 : 44;
    waveArtilleryFragmentBlue = curBrightness * 16;
    waveArtilleryFragmentGreen = waveArtilleryFragmentBlue;
    waveArtilleryFragmentRed = waveArtilleryFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveArtilleryFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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
 * HOW: One of four models at three times its size. It rises by 200 a frame, turns by 256 and
 *      gets darker by 6. It ends after 20 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DE089 ff7 DrawWaveArtilleryRock */
void DrawWaveArtilleryRock(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ShownEffectTask *stone;
    int ownViewMatrix[8];

    stone = (ShownEffectTask *)&effectTasks[currentEffectTask];
    turns[1] = 0;
    turns[0] = turns[1];
    angleZ = stone->valueC;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)waveArtilleryRockScale);
    *(int *)((char *)placeXY + 2) = stone->x;
    *(int *)((char *)placeXY + 6) = stone->y;
    *(int *)((char *)placeZ + 2) = stone->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    waveArtilleryRockFade = 128 - stone->frame * 6;
    waveArtilleryRockRequest = GetDrawingOfSet(waveArtilleryRockModels[stone->stepC], waveArtillerySet);
    waveArtilleryPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveArtilleryRockRequest, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
    if (battlePaused) {
    } else {
        stone->y -= 200;
        stone->valueC += 256;
        stone->frame++;
        if (stone->frame == 20) {
            stone->state = 0xffff;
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
/* @implements 0x004DE1E3 ff7 DrawWaveArtilleryTrailRing */
void DrawWaveArtilleryTrailRing(void)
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
    waveArtilleryRingRequest = GetDrawingOfSet(5, waveArtillerySet);
    if (task->frame > 2) {
        PsxRotMatrixYXZ((EffectScratchVector *)waveArtilleryRingAngles, (PsxMatrix *)turnMatrix);
        PsxMulMatrix0((PsxMatrix *)waveArtilleryDirection, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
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
        PsxSetFarColour(0, 0, 0);
        waveArtilleryRingFade = task->frame * 200;
        waveArtilleryPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveArtilleryRingRequest, battleOrderingTable + 112, 12, waveArtilleryPacketPointer);
    }
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}
