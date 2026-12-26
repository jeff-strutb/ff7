#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that shoots a ball of blue
 *      energy.
 * HOW: Sets the blue of the screen and the light of the wave and of the ball first. Then,
 *      unless the battle's resources are missing or the set is there already, asks for the 15
 *      files of the folder SPECIAL/RE_DO with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the energy ball is loaded and its brightness is set back. */
/* @implements 0x004DE350 ff7 LoadBlueEnergyBallEffect */
void LoadBlueEnergyBallEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    blueEnergyScreenBlue = 0;
    blueEnergyWaveLight = 8;
    blueEnergyBallLight = 8;
    if (battleResources && !blueEnergySet) {
        myDrawingCount = 15;
        drawings = blueEnergyFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/RE_DO", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&blueEnergySet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that shoots a ball of blue energy.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004DE3FB ff7 StartBlueEnergyBallEffect */
void StartBlueEnergyBallEffect(int targets, int attacker)
{
    StartBlueEnergyBallTask(targets, attacker);
}

/* WHAT IT DOES: Loads the energy ball, starts the task that directs it and darkens the stage.
 * HOW: Notes the targets, the middle of their aim points and the attacker. The stage goes black
 *      within 16 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004DE410 ff7 StartBlueEnergyBallTask */
void StartBlueEnergyBallTask(int targets, int attacker)
{
    int notUsed[4];
    EffectTask *started;
    int unused[2];

    LoadBlueEnergyBallEffect();
    blueEnergyTargets = targets;
    started = &effectTasks[StartEffectTask((int)RunBlueEnergyBallEffect)];
    started->otherActor = attacker;
    GetTargetsAimCentre(targets, (MovingEffectTask *)&blueEnergyAimX);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 16);
}

/* WHAT IT DOES: Directs the energy ball: the charge, the shot, the explosions and the hits.
 * HOW: Frame 4 finds the way from the attacker to the targets, cuts it to steps of 600 and
 *      starts the ring and the light of the charge. Frame 20 starts the shock wave, the ball
 *      and the blue screen. Frames 37 to 43 start one explosion a frame on each target, going
 *      off at a speed of 80 in a random direction; the hits come on frame 40. After frame 20
 *      the point the camera looks at goes up and down by 16. Frame 54 gives the stage its light
 *      back; ends on frame 70. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DE48E ff7 RunBlueEnergyBallEffect */
void RunBlueEnergyBallEffect(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int thisFlag;
    s16 ownWay[2];
    s16 wayZ;
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    MovingEffectTask *newTaskHeld;
    int thisUnused;
    s16 targetHere;
    int unused;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (oneTask->frame == 4) {
            GetActorBonePosition(oneTask->otherActor, battleActorStates[oneTask->otherActor].attachPart8, (PointWork *)((int)oneTask + 4));
            ownWay[0] = blueEnergyAimX - oneTask->x;
            ownWay[1] = blueEnergyAimY - oneTask->y;
            wayZ = blueEnergyAimZ - oneTask->z;
            BuildDirectionMatrix((PsxMatrix *)ownWay, (PsxMatrix *)blueEnergyWayMatrix);
            PsxVectorNormalSS((TracedPoint *)ownWay, (PsxMatrix *)ownWay);
            oneTask->stepX = ownWay[0] * 600 >> 12;
            oneTask->stepY = ownWay[1] * 600 >> 12;
            oneTask->stepZ = wayZ * 600 >> 12;
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlueEnergyChargeRing)];
            newTaskHeld->x = oneTask->x;
            newTaskHeld->y = oneTask->y;
            newTaskHeld->z = oneTask->z;
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlueEnergyChargeLight)];
            newTaskHeld->x = oneTask->x;
            newTaskHeld->y = oneTask->y;
            newTaskHeld->z = oneTask->z;
            PlayBattleSoundAtActor(372, oneTask->otherActor, 64);
        }
        if (oneTask->frame == 20) {
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlueEnergyShockWave)];
            newTaskHeld->x = oneTask->x;
            newTaskHeld->y = oneTask->y;
            newTaskHeld->z = oneTask->z;
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlueEnergyBall)];
            newTaskHeld->x = oneTask->x;
            newTaskHeld->y = oneTask->y;
            newTaskHeld->z = oneTask->z;
            newTaskHeld->stepX = oneTask->stepX;
            newTaskHeld->stepY = oneTask->stepY;
            newTaskHeld->stepZ = oneTask->stepZ;
            PlayBattleSoundAtActor(356, oneTask->otherActor, 64);
        }
        if (oneTask->frame == 20) {
            StartEffectTask((int)RunBlueEnergyScreen);
        }
        if (oneTask->frame == 54) {
            FadeStageBrightness(0, 16);
        }
        if (oneTask->frame > 36 && oneTask->frame < 44) {
            for (targetHere = 0; targetHere < 10; targetHere++) {
                if (blueEnergyTargets & 1 << targetHere) {
                    newTaskHeld = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawBlueEnergyExplosion)];
                    GetActorBonePosition(targetHere, battleActorStates[targetHere].centerPart, (PointWork *)((int)newTaskHeld + 4));
                    ownWay[1] = 80;
                    wayZ = 0;
                    ownWay[0] = wayZ;
                    turnAngles[0] = rand() % 0x1000;
                    angleZ = rand() % 0x1000;
                    turnAngles[1] = 0;
                    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
                    *(int *)((char *)curShiftZ + 2) = 0;
                    *(int *)((char *)shift + 6) = *(int *)((char *)curShiftZ + 2);
                    *(int *)((char *)shift + 2) = *(int *)((char *)shift + 6);
                    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
                    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
                    PsxRotTransSV((EffectScratchVector *)ownWay, (EffectScratchVector *)((int)newTaskHeld + 12), &thisFlag);
                }
            }
        }
        if (oneTask->frame == 40) {
            for (targetHere = 0; targetHere < 10; targetHere++) {
                if (blueEnergyTargets & 1 << targetHere) {
                    ShowTargetHit(targetHere);
                }
            }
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

/* WHAT IT DOES: Turns the whole screen blue and back again.
 * HOW: The blue grows by 15 a frame for 16 frames and goes down by 15 a frame after frame 34.
 *      Ends on frame 50.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DE92C ff7 RunBlueEnergyScreen */
void RunBlueEnergyScreen(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(0, 0, blueEnergyScreenBlue);
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            blueEnergyScreenBlue += 15;
        }
        if (task->frame > 34) {
            blueEnergyScreenBlue -= 15;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash that spreads while the energy ball is charged.
 * HOW: The model stands across the way of the shot, grows with the frames and fades by 256 a
 *      frame, so it is gone after 16 of its 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DE9CE ff7 DrawBlueEnergyChargeRing */
void DrawBlueEnergyChargeRing(void)
{
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    blueEnergyChargeModel = GetDrawingOfSet(6, blueEnergySet);
    PsxRotMatrixYXZ((EffectScratchVector *)blueEnergyChargeAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)blueEnergyWayMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->frame * 0x5dc;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myShift + 2) = task->x;
    *(int *)((char *)myShift + 6) = task->y;
    *(int *)((char *)matrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    blueEnergyChargeFade = task->frame * 256;
    blueEnergyPacketPointer = DrawEffectModel((ModelDrawRequest *)&blueEnergyChargeModel, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one explosion of the energy ball on a target.
 * HOW: The explosion drifts and shows its sprite once at four times its size; the task ends
 *      after its last frame.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x004DEB14 ff7 DrawBlueEnergyExplosion */
void DrawBlueEnergyExplosion(void)
{
    SmokeEffectTask *task;

    task = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    blueEnergyExplosionAnimation = GetSecondOfSet(14, blueEnergySet);
    blueEnergyExplosionTexture = GetSpriteOfSet(14, blueEnergySet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    blueEnergyExplosionFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&blueEnergyExplosionAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (blueEnergyExplosionAnimation) {
            task->frame++;
            if (task->frame >= blueEnergyExplosionAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the light in front of the attacker while the energy ball is charged.
 * HOW: Its size grows and falls with a sine over 40 frames, and two frames of the sprite take
 *      turns. It is drawn 500 nearer to the camera.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DEC24 ff7 DrawBlueEnergyChargeLight */
void DrawBlueEnergyChargeLight(void)
{
    s16 pulse;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    blueEnergyChargeLightAnimation = GetSecondOfSet(11, blueEnergySet);
    blueEnergyChargeLightTexture = GetSpriteOfSet(11, blueEnergySet);
    pulse = PsxSin(task->frame * 51) * 128 >> 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), pulse * 128 + 0x1000, -500);
    blueEnergyChargeLightFrame = task->frame % 2;
    blueEnergyPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&blueEnergyChargeLightAnimation, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame == 40) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the shock wave that goes ahead along the way of the energy ball.
 * HOW: Two models lie along the way, get longer by 900 a frame and thinner by 300, and fade
 *      after frame 12. Ends on frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DED1A ff7 DrawBlueEnergyShockWave */
void DrawBlueEnergyShockWave(void)
{
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)blueEnergyWaveAngles, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)blueEnergyWayMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleZ = 0x4000 - task->frame * 300;
    scaleX = scaleZ;
    curScaleY = task->frame * 900;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)myShift + 2) = task->x;
    *(int *)((char *)myShift + 6) = task->y;
    *(int *)((char *)matrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    blueEnergyWaveFade = 0x1000 - blueEnergyWaveLight * 256;
    blueEnergyWaveModel = GetDrawingOfSet(0, blueEnergySet);
    blueEnergyPacketPointer = DrawEffectModel((ModelDrawRequest *)&blueEnergyWaveModel, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    blueEnergyWaveModel = GetDrawingOfSet(1, blueEnergySet);
    blueEnergyPacketPointer = DrawEffectModel((ModelDrawRequest *)&blueEnergyWaveModel, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame > 12) {
            blueEnergyWaveLight--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flying energy ball and throws up fragments and stones below it.
 * HOW: Three models are drawn in the same place with a light on top. Every second frame leaves
 *      a shell behind. As long as the ball is above the ground each frame throws up a fragment,
 *      and every third one a stone from a place up to 2000 away. The light goes down after
 *      frame 12; ends on frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DEECD ff7 DrawBlueEnergyBall */
void DrawBlueEnergyBall(void)
{
    int spare;
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    MovingEffectTask *thisNewTask;
    MovingEffectTask *theSelf;
    int screenMatrix[8];

    theSelf = (MovingEffectTask *)&effectTasks[currentEffectTask];
    blueEnergyBallLightAnimation = GetSecondOfSet(11, blueEnergySet);
    blueEnergyBallLightTexture = GetSpriteOfSet(11, blueEnergySet);
    PsxRotMatrixYXZ((EffectScratchVector *)blueEnergyBallAngles, (PsxMatrix *)modelMatrix);
    PsxMulMatrix0((PsxMatrix *)blueEnergyWayMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)blueEnergyBallScale);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    blueEnergyBallFade = blueEnergyBallLight * 16;
    blueEnergyBallModel = GetDrawingOfSet(2, blueEnergySet);
    blueEnergyPacketPointer = DrawEffectModel((ModelDrawRequest *)&blueEnergyBallModel, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    blueEnergyBallModel = GetDrawingOfSet(3, blueEnergySet);
    blueEnergyPacketPointer = DrawEffectModel((ModelDrawRequest *)&blueEnergyBallModel, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    blueEnergyBallModel = GetDrawingOfSet(4, blueEnergySet);
    blueEnergyPacketPointer = DrawEffectModel((ModelDrawRequest *)&blueEnergyBallModel, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)theSelf + 4), 0x4000, 0);
    blueEnergyBallLightBlue = blueEnergyBallLight * 20;
    blueEnergyBallLightGreen = blueEnergyBallLightBlue;
    blueEnergyBallLightRed = blueEnergyBallLightGreen;
    blueEnergyBallLightFrame = theSelf->frame % 2;
    blueEnergyPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&blueEnergyBallLightAnimation, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    if (battlePaused) {
    } else {
        theSelf->x += theSelf->stepX;
        theSelf->y += theSelf->stepY;
        theSelf->z += theSelf->stepZ;
        if (!(theSelf->frame % 2)) {
            thisNewTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlueEnergyShell)];
            thisNewTask->x = theSelf->x;
            thisNewTask->y = theSelf->y;
            thisNewTask->z = theSelf->z;
        }
        if (theSelf->y < 0) {
            thisNewTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlueEnergyFragment)];
            thisNewTask->x = theSelf->x;
            thisNewTask->z = theSelf->z;
            thisNewTask->y = 0;
            blueEnergyFragmentAngle = rand() % 0x1000;
            thisNewTask->stepX = PsxCos(blueEnergyFragmentAngle) * 120 >> 12;
            thisNewTask->stepZ = PsxSin(blueEnergyFragmentAngle) * 120 >> 12;
            thisNewTask->stepY = -rand() % 300 - 50;
            thisNewTask->stepC = rand() % 7;
            if (!(theSelf->frame % 3)) {
                thisNewTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlueEnergyStone)];
                thisNewTask->x = theSelf->x + rand() % 0xfa0 + (-0x7d0);
                thisNewTask->z = theSelf->z + rand() % 0xfa0 + (-0x7d0);
                thisNewTask->y = 0;
                thisNewTask->stepC = rand() % 4;
            }
        }
        if (theSelf->frame > 12) {
            blueEnergyBallLight--;
        }
        theSelf->frame++;
        if (theSelf->frame == 20) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one fragment thrown up by the energy ball.
 * HOW: The fragment turns on the screen while it flies, is pulled down by 20 a frame and
 *      bounces off the ground at its full speed. In the last eight of its 20 frames it fades
 *      and is drawn with a blending packet. The matrix is set up by hand: its turn is cleared
 *      to twice the size on the diagonal.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DF328 ff7 DrawBlueEnergyFragment */
void DrawBlueEnergyFragment(void)
{
    s16 turnAngles[2];
    s16 rollAngle;
    int theSpinMatrix[8];
    s16 curBrightness;
    s16 matrix;
    s16 matrixRowLocal[2];
    s16 ownMiddleScale;
    s16 lastRow;
    s16 lastScale[8];
    s16 i;
    int flag;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    blueEnergyFragmentAnimation = GetSecondOfSet(13, blueEnergySet);
    blueEnergyFragmentTexture = GetSpriteOfSet(13, blueEnergySet);
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&lastRow + i * 2) = 0;
        matrixRowLocal[i + 1] = 0;
        *(s16 *)((char *)&matrix + i * 2) = 0;
    }
    curBrightness = oneTask->frame < 12 ? 8 : 20 - oneTask->frame;
    turnAngles[1] = 0;
    turnAngles[0] = turnAngles[1];
    rollAngle = oneTask->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)lastScale + 2), &flag);
    lastScale[0] = 0x2000;
    ownMiddleScale = lastScale[0];
    matrix = ownMiddleScale;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)theSpinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)theSpinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    blueEnergyFragmentFrame = oneTask->stepC;
    blueEnergyFragmentPacketCode = curBrightness - 8 ? 46 : 44;
    blueEnergyFragmentBlue = curBrightness * 16;
    blueEnergyFragmentGreen = blueEnergyFragmentBlue;
    blueEnergyFragmentRed = blueEnergyFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&blueEnergyFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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

/* WHAT IT DOES: Draws one stone pulled up by the energy ball.
 * HOW: The stone is one of four models. It rises by 200 a frame, rolls, and fades until it is
 *      gone after 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DF5A2 ff7 DrawBlueEnergyStone */
void DrawBlueEnergyStone(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    ShownEffectTask *theSelf;
    int screenMatrix[8];

    theSelf = (ShownEffectTask *)&effectTasks[currentEffectTask];
    turnAngles[1] = 0;
    turnAngles[0] = turnAngles[1];
    angleZ = theSelf->valueC;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)blueEnergyStoneScale);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    blueEnergyStoneFade = 128 - theSelf->frame * 6;
    blueEnergyStoneModel = GetDrawingOfSet(blueEnergyStoneModels[theSelf->stepC], blueEnergySet);
    blueEnergyPacketPointer = DrawEffectModel((ModelDrawRequest *)&blueEnergyStoneModel, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    if (battlePaused) {
    } else {
        theSelf->y -= 200;
        theSelf->valueC += 256;
        theSelf->frame++;
        if (theSelf->frame == 20) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one shell that the energy ball leaves behind.
 * HOW: Shows itself from its third frame, stands across the way, shrinks and fades. Ends on
 *      frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DF6FC ff7 DrawBlueEnergyShell */
void DrawBlueEnergyShell(void)
{
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    blueEnergyShellModel = GetDrawingOfSet(5, blueEnergySet);
    if (task->frame > 2) {
        PsxRotMatrixYXZ((EffectScratchVector *)blueEnergyShellAngles, (PsxMatrix *)turnMatrix);
        PsxMulMatrix0((PsxMatrix *)blueEnergyWayMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
        scaleZ = 0x4000 - task->frame * 400;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
        *(int *)((char *)myShift + 2) = task->x;
        *(int *)((char *)myShift + 6) = task->y;
        *(int *)((char *)matrixShiftZ + 2) = task->z;
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
        PsxSetFarColour(0, 0, 0);
        blueEnergyShellFade = task->frame * 200;
        blueEnergyPacketPointer = DrawEffectModel((ModelDrawRequest *)&blueEnergyShellModel, battleOrderingTable + 112, 12, blueEnergyPacketPointer);
    }
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}
