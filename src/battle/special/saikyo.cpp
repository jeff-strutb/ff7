#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that sends a blast of sound
 *      over the battle.
 * HOW: Sets the brightness of the ball and of the orange screen first. Then, unless the
 *      battle's resources are missing or the set is there already, asks for the 25 files of the
 *      folder SPECIAL/SAIKYO with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the sonic blast is loaded and its brightness is set back. */
/* @implements 0x0050F080 ff7 LoadSonicBlastEffect */
void LoadSonicBlastEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    sonicBlastScreenRed = 0;
    sonicBlastBallLight = 16;
    if (battleResources && !sonicBlastSet) {
        myDrawingCount = 25;
        drawings = sonicBlastFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/SAIKYO", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&sonicBlastSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that sends a blast of sound over the battle.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0050F122 ff7 StartSonicBlastEffect */
void StartSonicBlastEffect(int targets, int attacker)
{
    StartSonicBlastTask(targets, attacker);
}

/* WHAT IT DOES: Loads the sonic blast, starts the task that directs it and darkens the stage.
 * HOW: Notes the targets, a point on the attacker and the middle of the targets; the two points
 *      are not used after that. The stage goes black within 16 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0050F137 ff7 StartSonicBlastTask */
void StartSonicBlastTask(int targets, int attacker)
{
    int newTask;

    LoadSonicBlastEffect();
    sonicBlastTargets = targets;
    newTask = StartEffectTask((int)RunSonicBlast) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)(newTask + 4));
    GetTargetsCentre(targets, (PointWork *)(newTask + 12));
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 16);
}

/* WHAT IT DOES: Directs the sonic blast.
 * HOW: Frame 0 starts the ball and the wave on the ground, both in the middle of the battle at
 *      a height of 1200, with a sound. Frame 12 turns the screen orange, frame 28 gives the
 *      stage its light back and frame 40 shows the hit on all targets. Ends on frame 50; halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050F1CD ff7 RunSonicBlast */
void RunSonicBlast(void)
{
    int ownUnused[13];
    EffectTask *newTask;
    int unusedWord;
    s16 i;
    int notUsed;
    EffectTask *ownTask;
    int unused;

    ownTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            newTask = &effectTasks[StartEffectTask((int)DrawSonicBlastBall)];
            newTask->x = 0;
            newTask->y = 0xfb50;
            newTask->z = 0;
            newTask = &effectTasks[StartEffectTask((int)DrawSonicBlastGroundRing)];
            newTask->x = 0;
            newTask->y = 0xfb50;
            newTask->z = 0;
            PlayBattleSoundAtActor(356, -1, 64);
        }
        if (ownTask->frame == 12) {
            StartEffectTask((int)RunSonicBlastOrangeScreen);
        }
        if (ownTask->frame == 28) {
            FadeStageBrightness(0, 16);
        }
        if (ownTask->frame == 40) {
            for (i = 0; i < 10; i++) {
                if (sonicBlastTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        ownTask->frame++;
        if (ownTask->frame == 50) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Turns the whole screen orange and back again.
 * HOW: The red grows by 15 a frame for 16 frames, stays for one frame and goes down by 15 a
 *      frame; the green is a quarter of it. Ends on frame 32.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050F32B ff7 RunSonicBlastOrangeScreen */
void RunSonicBlastOrangeScreen(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(sonicBlastScreenRed, sonicBlastScreenRed >> 2, 0);
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            sonicBlastScreenRed += 15;
        }
        if (task->frame > 16) {
            sonicBlastScreenRed -= 15;
        }
        task->frame++;
        if (task->frame == 32) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of the sonic blast with its light, sends out waves of sound and
 *      shakes the camera.
 * HOW: The ball grows by a quarter of its size on every frame. Its outer shell, one of eight
 *      inner shells in turn, and a sprite of light are drawn in the same place. For 12 frames
 *      four waves a frame fly off in random directions at a speed of 400. The point the camera
 *      looks at jumps up and down by 32. The light goes down after frame 14; ends on frame 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050F3D1 ff7 DrawSonicBlastBall */
void DrawSonicBlastBall(void)
{
    int curDepthFlag;
    s16 turnAngles[2];
    s16 angleZ;
    s16 waveSpeed[2];
    s16 waveSpeedZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    PictureEffectTask *ownWave;
    s16 theI;
    EffectTask *theSelf;
    int screenMatrix[8];

    theSelf = &effectTasks[currentEffectTask];
    sonicBlastGlowAnimation = GetSecondOfSet(15, sonicBlastSet);
    sonicBlastGlowTexture = GetSpriteOfSet(15, sonicBlastSet);
    angleZ = 0;
    turnAngles[0] = angleZ;
    turnAngles[1] = 0;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)modelMatrix);
    sonicBlastBallScaleZ = theSelf->frame * 0x400;
    sonicBlastBallScaleY = sonicBlastBallScaleZ;
    sonicBlastBallScaleX = sonicBlastBallScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&sonicBlastBallScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    sonicBlastShellModel = GetDrawingOfSet(2, sonicBlastSet);
    sonicBlastShellFlags = 168;
    sonicBlastShellFade = 0x1000 - sonicBlastBallLight * 128;
    sonicBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&sonicBlastShellModel, battleOrderingTable + 112, 12, sonicBlastPacketPointer);
    sonicBlastShellModel = GetDrawingOfSet(sonicBlastInnerModels[theSelf->frame % 8], sonicBlastSet);
    sonicBlastShellFlags = 40;
    sonicBlastShellFade = sonicBlastBallLight * 8;
    sonicBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&sonicBlastShellModel, battleOrderingTable + 112, 12, sonicBlastPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)theSelf + 4), 0x2000, 0);
    sonicBlastGlowBlue = sonicBlastBallLight * 8;
    sonicBlastGlowGreen = sonicBlastGlowBlue;
    sonicBlastGlowRed = sonicBlastGlowGreen;
    sonicBlastPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sonicBlastGlowAnimation, battleOrderingTable + 112, 12, sonicBlastPacketPointer);
    if (battlePaused) {
    } else {
        if (theSelf->frame < 12) {
            for (theI = 0; theI < 4; theI++) {
                ownWave = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawSonicBlastWave)];
                ownWave->x = theSelf->x;
                ownWave->y = theSelf->y;
                ownWave->z = theSelf->z;
                waveSpeed[1] = 400;
                waveSpeedZ = 0;
                waveSpeed[0] = waveSpeedZ;
                turnAngles[0] = rand() % 0x1000;
                angleZ = rand() % 0x1000;
                turnAngles[1] = 0;
                PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
                *(int *)((char *)shiftZ + 2) = 0;
                *(int *)((char *)shift + 6) = *(int *)((char *)shiftZ + 2);
                *(int *)((char *)shift + 2) = *(int *)((char *)shift + 6);
                PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
                PsxRotTransSV((EffectScratchVector *)waveSpeed, (EffectScratchVector *)((int)ownWave + 12), &curDepthFlag);
                ownWave->pictureIndex = rand() % 7;
            }
        }
        cameraTargetY += 32 - theSelf->frame % 2 * 64;
        if (theSelf->frame > 14) {
            sonicBlastBallLight--;
        }
        theSelf->frame++;
        if (theSelf->frame == 30) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one wave of sound that flies out of the ball.
 * HOW: The kind picks one of seven sprites, which rolls on the screen while it flies. It fades
 *      in the last eight of its 12 frames. The matrix is set up by hand: its turn is cleared to
 *      the size on the diagonal.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0050F7A0 ff7 DrawSonicBlastWave */
void DrawSonicBlastWave(void)
{
    s16 turnAngles[2];
    s16 rollAngle;
    int theSpinMatrix[8];
    s16 curBrightness;
    s16 matrix[2];
    s16 thirdColumn;
    s16 ownMiddleScale;
    int notUsed;
    s16 lastScale[8];
    s16 i;
    int flag;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&drawTasks[currentDrawTask];
    turnAngles[1] = 0;
    turnAngles[0] = 0;
    rollAngle = oneTask->frame * 256;
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&thirdColumn + i * 6) = 0;
        *(s16 *)((char *)matrix + i * 6 + 2) = 0;
        *(s16 *)((char *)matrix + i * 6) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)lastScale + 2), &flag);
    lastScale[0] = 0x1400;
    ownMiddleScale = lastScale[0];
    matrix[0] = ownMiddleScale;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)theSpinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)matrix, (PsxMatrix *)theSpinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    curBrightness = oneTask->frame < 4 ? 8 : 12 - oneTask->frame;
    sonicBlastWaveAnimation = GetSecondOfSet(sonicBlastWaveSprites[oneTask->stepC], sonicBlastSet);
    sonicBlastWaveTexture = GetSpriteOfSet(sonicBlastWaveSprites[oneTask->stepC], sonicBlastSet);
    sonicBlastWaveBlue = curBrightness * 16;
    sonicBlastWaveGreen = sonicBlastWaveBlue;
    sonicBlastWaveRed = sonicBlastWaveGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sonicBlastWaveAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        oneTask->frame++;
        if (oneTask->frame == 12) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring and the shadow of the sonic blast and throws up dust, stones and
 *      fragments along its edge.
 * HOW: The ring turns and grows at the height of the ball, the shadow lies on the ground; both
 *      fade. On every frame one fragment and three puffs of dust, and on every second frame a
 *      stone, start at random places of a circle that grows by 240 a frame. The fragment is
 *      started outside the loop, so its two rounds set the same one. Ends on frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050F9CB ff7 DrawSonicBlastGroundRing */
void DrawSonicBlastGroundRing(void)
{
    int spare;
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    ShownEffectTask *newPiece;
    s16 theI;
    EffectTask *theSelf;
    int screenMatrix[8];
    s16 curEdgeRadius;
    s16 oneAngle;

    theSelf = &effectTasks[currentEffectTask];
    sonicBlastRingModel = GetDrawingOfSet(0, sonicBlastSet);
    sonicBlastRingAngleX = 0;
    sonicBlastRingAngleY = theSelf->frame * 64;
    sonicBlastRingAngleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)&sonicBlastRingAngleX, (PsxMatrix *)modelMatrix);
    sonicBlastRingScaleZ = theSelf->frame * 0x7d0;
    sonicBlastRingScaleY = sonicBlastRingScaleZ;
    sonicBlastRingScaleX = sonicBlastRingScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&sonicBlastRingScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    sonicBlastRingFade = 128 - theSelf->frame * 6;
    sonicBlastRingModel = GetDrawingOfSet(0, sonicBlastSet);
    sonicBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&sonicBlastRingModel, battleOrderingTable + 112, 12, sonicBlastPacketPointer);
    PsxRotMatrix((EffectScratchVector *)&sonicBlastRingAngleX, (PsxTurnMatrix *)modelMatrix);
    sonicBlastRingScaleZ = theSelf->frame * 800;
    sonicBlastRingScaleY = sonicBlastRingScaleZ;
    sonicBlastRingScaleX = sonicBlastRingScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&sonicBlastRingScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = 0;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    sonicBlastRingFade = 128 - theSelf->frame * 6;
    sonicBlastRingModel = GetDrawingOfSet(1, sonicBlastSet);
    sonicBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&sonicBlastRingModel, battleOrderingTable + 112, 12, sonicBlastPacketPointer);
    if (battlePaused) {
    } else {
        curEdgeRadius = theSelf->frame * 240;
        newPiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSonicBlastFragment)];
        for (theI = 0; theI < 2; theI++) {
            oneAngle = rand() % 0x1000;
            newPiece->x = PsxCos(oneAngle) * curEdgeRadius >> 12;
            newPiece->z = PsxSin(oneAngle) * curEdgeRadius >> 12;
            newPiece->y = 0;
            newPiece->stepC = rand() % 16;
        }
        if (!(theSelf->frame % 2)) {
            newPiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSonicBlastStone)];
            oneAngle = rand() % 0x1000;
            newPiece->x = PsxCos(oneAngle) * curEdgeRadius >> 12;
            newPiece->z = PsxSin(oneAngle) * curEdgeRadius >> 12;
            newPiece->y = 0;
            newPiece->stepC = rand() % 4;
            newPiece->valueC = rand() % 0x1000;
        }
        for (theI = 0; theI < 3; theI++) {
            newPiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawSonicBlastDust)];
            oneAngle = rand() % 0x1000;
            newPiece->x = PsxCos(oneAngle) * curEdgeRadius >> 12;
            newPiece->z = PsxSin(oneAngle) * curEdgeRadius >> 12;
            newPiece->y = 0;
        }
        theSelf->frame++;
        if (theSelf->frame == 20) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of dust thrown up by the sonic blast.
 * HOW: Shows the sprite once; the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050FE52 ff7 DrawSonicBlastDust */
void DrawSonicBlastDust(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    sonicBlastDustAnimation = GetSecondOfSet(17, sonicBlastSet);
    sonicBlastDustTexture = GetSpriteOfSet(17, sonicBlastSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    sonicBlastDustFrame = task->frame;
    sonicBlastPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sonicBlastDustAnimation, battleOrderingTable + 112, 12, sonicBlastPacketPointer);
    if (!battlePaused && sonicBlastDustAnimation) {
        task->frame++;
        if (task->frame >= sonicBlastDustAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one stone thrown up by the sonic blast.
 * HOW: The stone is one of four models. It rises by 400 a frame, rolls, and fades until it is
 *      gone after 15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050FF23 ff7 DrawSonicBlastStone */
void DrawSonicBlastStone(void)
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
    sonicBlastStoneScaleZ = 0x1000;
    sonicBlastStoneScaleY = sonicBlastStoneScaleZ;
    sonicBlastStoneScaleX = sonicBlastStoneScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&sonicBlastStoneScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    sonicBlastStoneFade = 128 - theSelf->frame * 8;
    sonicBlastStoneModel = GetDrawingOfSet(sonicBlastStoneModels[theSelf->stepC], sonicBlastSet);
    sonicBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&sonicBlastStoneModel, battleOrderingTable + 112, 12, sonicBlastPacketPointer);
    if (battlePaused) {
    } else {
        theSelf->y -= 400;
        theSelf->valueC += 256;
        theSelf->frame++;
        if (theSelf->frame == 15) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one small fragment thrown up by the sonic blast.
 * HOW: Keeps to one frame of the sprite, rises by 300 a frame and fades until it is gone after
 *      15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051009A ff7 DrawSonicBlastFragment */
void DrawSonicBlastFragment(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    sonicBlastFragmentAnimation = GetSecondOfSet(16, sonicBlastSet);
    sonicBlastFragmentTexture = GetSpriteOfSet(16, sonicBlastSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    sonicBlastFragmentFrame = task->stepC;
    sonicBlastFragmentBlue = 128 - task->frame * 8;
    sonicBlastFragmentGreen = sonicBlastFragmentBlue;
    sonicBlastFragmentRed = sonicBlastFragmentGreen;
    sonicBlastPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sonicBlastFragmentAnimation, battleOrderingTable + 112, 12, sonicBlastPacketPointer);
    if (battlePaused) {
    } else {
        task->y -= 300;
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}
