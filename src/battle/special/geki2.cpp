#include "game.h"

/* WHAT IT DOES: Loads the drawings of the great ground shock: 15 models and 5 sprites from the
 *      folder SPECIAL/GEKI2.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0. The sounds of the effect are loaded as well.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00539A80 ff7 LoadGreatGroundShockDrawings */
void LoadGreatGroundShockDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !greatGroundShockDrawings) {
        fileCount = 20;
        files = greatGroundShockFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/GEKI2", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&greatGroundShockDrawings, (void *)drawResources);
        LoadSoundSets(greatGroundShockSounds);
    }
}

/* WHAT IT DOES: Starts the great ground shock, an attack of an enemy: the ground bursts open in
 *      the middle of the battle and the shock runs out under all targets.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00539B21 ff7 PlayGreatGroundShock */
void PlayGreatGroundShock(int targetMask, int attacker)
{
    LoadGreatGroundShockDrawings();
    StartGreatGroundShock(targetMask, attacker);
}

/* WHAT IT DOES: Remembers the targets and starts the task, the sounds and the fade of the stage
 *      for the great ground shock.
 * HOW: One task serves all targets. The stage fades to black in 16 frames.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00539B3B ff7 StartGreatGroundShock */
void StartGreatGroundShock(int targetMask, int attacker)
{
    int task;

    greatGroundShockTargets = targetMask;
    task = StartEffectTask((int)RunGreatGroundShock) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)(task + 4));
    GetTargetsCentre(targetMask, (PointWork *)(task + 12));
    PlaySoundSet(64, 0);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 16);
}

/* WHAT IT DOES: Runs the great ground shock frame by frame.
 * HOW: Frames 0, 2 and 4 show a ring over the middle of the battle. Frame 5 opens a dome of
 *      light and the crack in the ground; frames 5, 10 and 15 send out a wave. In frames 5 to
 *      19 rocks, fragments and smoke rise on a circle that gets wider by 360 a frame, while the
 *      camera jumps up and down. Frame 25 lets a block of light and eight fragments burst out
 *      under every target; explosions follow in frames 26 to 32, smoke in 34 to 42. Frame 35
 *      tells the battle of the hits and lets the stage get light again. The task ends at 55 and
 *      frees the sounds. Of the two fragments started together only the second place counts,
 *      for both are written to one task.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00539BD8 ff7 RunGreatGroundShock */
void RunGreatGroundShock(void)
{
    int ownUnused[13];
    ShownEffectTask *newTask;
    s16 count;
    int unused;
    s16 slot;
    EffectTask *taskNow;
    s16 distance;
    s16 oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (taskNow->frame < 5 && !(taskNow->frame % 2)) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGroundShockRing)];
            newTask->x = 0;
            newTask->y = 0xfce0;
            newTask->z = 0;
        }
        if (taskNow->frame == 5) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGroundShockDome)];
            newTask->x = 0;
            newTask->y = 0;
            newTask->z = 0;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGroundShockCrack)];
            newTask->x = 0;
            newTask->y = 0;
            newTask->z = 0;
        }
        if (taskNow->frame >= 5 && (taskNow->frame < 20 && !(taskNow->frame % 5))) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGroundShockWave)];
            newTask->x = 0;
            newTask->y = 0;
            newTask->z = 0;
        }
        if (taskNow->frame >= 5 && taskNow->frame < 20) {
            distance = taskNow->frame * 360;
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGroundShockRock)];
            oneAngle = rand() % 0x1000;
            newTask->x = PsxCos(oneAngle) * distance >> 12;
            newTask->z = PsxSin(oneAngle) * distance >> 12;
            newTask->y = 0;
            newTask->stepC = rand() % 4;
            newTask->valueC = rand() % 0x1000;
            newTask = (ShownEffectTask *)&drawTasks[StartDrawTask((int)DrawGreatGroundShockRisingFragment)];
            for (slot = 0; slot < 2; slot++) {
                oneAngle = rand() % 0x1000;
                newTask->x = PsxCos(oneAngle) * distance >> 12;
                newTask->z = PsxSin(oneAngle) * distance >> 12;
                newTask->y = 0;
                newTask->stepC = rand() % 6;
            }
            for (slot = 0; slot < 4; slot++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGroundShockSmoke)];
                oneAngle = rand() % 0x1000;
                newTask->x = PsxCos(oneAngle) * distance >> 12;
                newTask->z = PsxSin(oneAngle) * distance >> 12;
                newTask->y = 0;
            }
            cameraTargetY += 32 - taskNow->frame % 2 * 64;
        }
        if (taskNow->frame == 25) {
            for (slot = 0; slot < 10; slot++) {
                if (greatGroundShockTargets & 1 << slot) {
                    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGroundShockBurst)];
                    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)newTask + 4));
                    newTask->y = 0;
                    for (count = 0; count < 8; count++) {
                        newTask = (ShownEffectTask *)&drawTasks[StartDrawTask((int)DrawGreatGroundShockFragment)];
                        GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)newTask + 4));
                        RandomPointOnSphere(-200, 100, (PointWork *)((int)newTask + 12));
                        newTask->stepC = rand() % 6;
                    }
                }
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        if (taskNow->frame > 25 && taskNow->frame < 33) {
            for (slot = 0; slot < 10; slot++) {
                if (greatGroundShockTargets & 1 << slot) {
                    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGroundShockExplosion)];
                    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)newTask + 4));
                    newTask->x += rand() % 0x4b0 - 600;
                    newTask->y += -rand() % 500;
                    newTask->z += rand() % 0x4b0 - 600;
                }
            }
        }
        if (taskNow->frame > 33 && taskNow->frame < 43) {
            for (slot = 0; slot < 10; slot++) {
                if (greatGroundShockTargets & 1 << slot) {
                    newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatGroundShockSmoke)];
                    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)newTask + 4));
                    newTask->x += rand() % 0x4b0 - 600;
                    newTask->y += rand() % 0x4b0 - 600;
                    newTask->z += rand() % 0x4b0 - 600;
                }
            }
        }
        if (taskNow->frame == 35) {
            for (slot = 0; slot < 10; slot++) {
                if (greatGroundShockTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
            FadeStageBrightness(0, 16);
        }
        taskNow->frame++;
        if (taskNow->frame == 55) {
            taskNow->state = 0xffff;
            UnloadSoundEffect(371, 15);
            UnloadSoundEffect(124, 15);
            UnloadSoundEffect(250, 15);
        }
    }
}

/* WHAT IT DOES: Draws the dome of light that opens in the middle of the battle.
 * HOW: Grows by 640 a frame and fades. Four models follow each other; the next one is drawn
 *      over the present one at half the brightness, with a light at the middle. Ends at 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053A388 ff7 DrawGreatGroundShockDome */
void DrawGreatGroundShockDome(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int thisMatrixPlaceZ[2];
    int models;
    int modelB;
    int thirdModel;
    int theFourthModel;
    EffectTask *dome;
    int curViewMatrix[8];

    dome = &effectTasks[currentEffectTask];
    greatGroundShockDomeLightAnimation = GetSecondOfSet(18, greatGroundShockDrawings);
    greatGroundShockDomeLightTexture = GetSpriteOfSet(18, greatGroundShockDrawings);
    models = 1;
    modelB = 2;
    thirdModel = 3;
    theFourthModel = 4;
    angleZ = 0;
    theTurn[0] = angleZ;
    theTurn[1] = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    greatGroundShockDomeScaleZ = dome->frame * 640;
    greatGroundShockDomeScaleY = greatGroundShockDomeScaleZ;
    greatGroundShockDomeScaleX = greatGroundShockDomeScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&greatGroundShockDomeScaleX);
    *(int *)((char *)theShiftXY + 2) = dome->x;
    *(int *)((char *)theShiftXY + 6) = dome->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = dome->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    greatGroundShockDomeModel = GetDrawingOfSet(*(int *)((char *)&models + (dome->frame % 4) * 4), greatGroundShockDrawings);
    greatGroundShockDomeModelFlags = 40;
    greatGroundShockDomeFade = 128 - dome->frame * 8;
    greatGroundShockPacketPointer = DrawEffectModel((ModelDrawRequest *)&greatGroundShockDomeModel, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    greatGroundShockDomeModel = GetDrawingOfSet(*(int *)((char *)&models + ((dome->frame + 1) % 4) * 4), greatGroundShockDrawings);
    greatGroundShockDomeFade = 64 - dome->frame * 4;
    greatGroundShockPacketPointer = DrawEffectModel((ModelDrawRequest *)&greatGroundShockDomeModel, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)dome + 4), 0x2000, 0);
    greatGroundShockDomeLightBlue = 64 - dome->frame * 4;
    greatGroundShockDomeLightGreen = greatGroundShockDomeLightBlue;
    greatGroundShockDomeLightRed = greatGroundShockDomeLightGreen;
    greatGroundShockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greatGroundShockDomeLightAnimation, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    if (battlePaused) {
    } else {
        dome->frame++;
        if (dome->frame == 15) {
            dome->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a cloud of smoke of the great ground shock.
 * HOW: The sprite uses the first of the battle's effect sheets. Ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053A60C ff7 DrawGreatGroundShockSmoke */
void DrawGreatGroundShockSmoke(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    greatGroundShockSmokeAnimation = GetSecondOfSet(15, greatGroundShockDrawings);
    greatGroundShockSmokeTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    greatGroundShockSmokeFrame = task->frame;
    greatGroundShockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greatGroundShockSmokeAnimation, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    if (!battlePaused && greatGroundShockSmokeAnimation) {
        task->frame++;
        if (task->frame >= greatGroundShockSmokeAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws an explosion of the great ground shock at a target.
 * HOW: The sprite uses the third of the battle's effect sheets. Ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053A6DD ff7 DrawGreatGroundShockExplosion */
void DrawGreatGroundShockExplosion(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    greatGroundShockExplosionAnimation = GetSecondOfSet(19, greatGroundShockDrawings);
    greatGroundShockExplosionTexture = GetBattleTexture(3, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    greatGroundShockExplosionFrame = task->frame;
    greatGroundShockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greatGroundShockExplosionAnimation, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    if (!battlePaused && greatGroundShockExplosionAnimation) {
        task->frame++;
        if (task->frame >= greatGroundShockExplosionAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a wave that runs out over the ground from the middle of the battle.
 * HOW: Gets wider by 0x600 a frame, keeps its height and gets darker by 8. Ends at 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053A7AE ff7 DrawGreatGroundShockWave */
void DrawGreatGroundShockWave(void)
{
    int ownUnused;
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int matrixPlace[2];
    int curShiftZ[2];
    int unused;
    EffectTask *taskNow;
    int curViewMatrix[10];

    taskNow = &effectTasks[currentEffectTask];
    greatGroundShockWaveModel = GetDrawingOfSet(0, greatGroundShockDrawings);
    angleZ = 0;
    theTurn[1] = angleZ;
    theTurn[0] = theTurn[1];
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    greatGroundShockWaveScaleZ = taskNow->frame * 0x600;
    greatGroundShockWaveScaleX = greatGroundShockWaveScaleZ;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&greatGroundShockWaveScaleX);
    *(int *)((char *)matrixPlace + 2) = taskNow->x;
    *(int *)((char *)matrixPlace + 6) = taskNow->y;
    *(int *)((char *)curShiftZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    greatGroundShockWaveFade = 128 - taskNow->frame * 8;
    greatGroundShockPacketPointer = DrawEffectModel((ModelDrawRequest *)&greatGroundShockWaveModel, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    if (battlePaused) {
    } else {
        taskNow->frame++;
        if (taskNow->frame == 15) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring that announces the great ground shock.
 * HOW: Hangs 800 over the ground, gets wider by 0xC80 a frame and fades. Ends at 10.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053A8F1 ff7 DrawGreatGroundShockRing */
void DrawGreatGroundShockRing(void)
{
    int ownUnused;
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int matrixPlace[2];
    int curShiftZ[2];
    int unused;
    EffectTask *ring;
    int curViewMatrix[10];

    ring = &effectTasks[currentEffectTask];
    greatGroundShockRingModel = GetDrawingOfSet(14, greatGroundShockDrawings);
    angleZ = 0;
    theTurn[1] = angleZ;
    theTurn[0] = theTurn[1];
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    greatGroundShockRingScaleZ = ring->frame * 0xc80;
    greatGroundShockRingScaleX = greatGroundShockRingScaleZ;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&greatGroundShockRingScaleX);
    *(int *)((char *)matrixPlace + 2) = ring->x;
    *(int *)((char *)matrixPlace + 6) = ring->y;
    *(int *)((char *)curShiftZ + 2) = ring->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    PsxSetFarColour(0, 0, 0);
    greatGroundShockRingFade = ring->frame * 409;
    greatGroundShockPacketPointer = DrawEffectModel((ModelDrawRequest *)&greatGroundShockRingModel, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    if (battlePaused) {
    } else {
        ring->frame++;
        if (ring->frame == 10) {
            ring->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light that spreads over the ground from the middle of the battle.
 * HOW: Gets wider by 512 a frame and darker by 6, while four models follow each other. Ends at
 *      15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053AA3D ff7 DrawGreatGroundShockCrack */
void DrawGreatGroundShockCrack(void)
{
    int ownUnused;
    int crackMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    int notUsed[2];
    int models;
    int modelB;
    int ownThirdModel;
    int fourthModel;
    EffectTask *theTask;
    int curViewMatrix[10];

    theTask = &effectTasks[currentEffectTask];
    models = 5;
    modelB = 6;
    ownThirdModel = 7;
    fourthModel = 8;
    PsxRotMatrixYXZ((EffectScratchVector *)greatGroundShockCrackTurn, (PsxMatrix *)crackMatrix);
    greatGroundShockCrackScaleZ = theTask->frame * 512;
    greatGroundShockCrackScaleX = greatGroundShockCrackScaleZ;
    PsxScaleMatrix((PsxMatrix *)crackMatrix, (ScaleWork *)&greatGroundShockCrackScaleX);
    *(int *)((char *)shiftXY + 2) = theTask->x;
    *(int *)((char *)shiftXY + 6) = theTask->y;
    *(int *)((char *)shiftZBuffer + 2) = theTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)crackMatrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    greatGroundShockCrackFade = 128 - theTask->frame * 6;
    greatGroundShockCrackModel = GetDrawingOfSet(*(int *)((char *)&models + (theTask->frame % 4) * 4), greatGroundShockDrawings);
    greatGroundShockPacketPointer = DrawEffectModel((ModelDrawRequest *)&greatGroundShockCrackModel, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    if (battlePaused) {
    } else {
        theTask->frame++;
        if (theTask->frame == 15) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws a rock that is thrown up out of the ground.
 * HOW: stepC picks one of four models. It rises by 100 a frame, spins by 256 and gets darker by
 *      8. Ends at 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053AB98 ff7 DrawGreatGroundShockRock */
void DrawGreatGroundShockRock(void)
{
    s16 theTurn[2];
    s16 spin;
    int matrix[4];
    int theShiftXY[2];
    int thisMatrixPlaceZ[2];
    int models;
    int modelB;
    int thisThirdRock;
    int fourthRock;
    ShownEffectTask *taskNow;
    int curViewMatrix[8];

    taskNow = (ShownEffectTask *)&effectTasks[currentEffectTask];
    models = 9;
    modelB = 10;
    thisThirdRock = 11;
    fourthRock = 12;
    theTurn[1] = 0;
    theTurn[0] = theTurn[1];
    spin = taskNow->valueC;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    greatGroundShockRockScaleZ = 0x1000;
    greatGroundShockRockScaleY = greatGroundShockRockScaleZ;
    greatGroundShockRockScaleX = greatGroundShockRockScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&greatGroundShockRockScaleX);
    *(int *)((char *)theShiftXY + 2) = taskNow->x;
    *(int *)((char *)theShiftXY + 6) = taskNow->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    greatGroundShockRockFade = 128 - taskNow->frame * 8;
    greatGroundShockRockModel = GetDrawingOfSet(*(int *)((char *)&models + taskNow->stepC * 4), greatGroundShockDrawings);
    greatGroundShockPacketPointer = DrawEffectModel((ModelDrawRequest *)&greatGroundShockRockModel, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    if (battlePaused) {
    } else {
        taskNow->y -= 100;
        taskNow->valueC += 256;
        taskNow->frame++;
        if (taskNow->frame == 15) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws a fragment that shoots straight up out of the ground.
 * HOW: The number of the picture stays the same. It rises by 300 a frame and gets darker by 8.
 *      Runs as a draw task and ends at 15.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0053AD28 ff7 DrawGreatGroundShockRisingFragment */
void DrawGreatGroundShockRisingFragment(void)
{
    PictureEffectTask *task;

    task = (PictureEffectTask *)&drawTasks[currentDrawTask];
    greatGroundShockRisingFragmentAnimation = GetSecondOfSet(16, greatGroundShockDrawings);
    greatGroundShockRisingFragmentTexture = GetSpriteOfSet(16, greatGroundShockDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    greatGroundShockRisingFragmentFrame = task->pictureIndex;
    greatGroundShockRisingFragmentBlue = 128 - task->frame * 8;
    greatGroundShockRisingFragmentGreen = greatGroundShockRisingFragmentBlue;
    greatGroundShockRisingFragmentRed = greatGroundShockRisingFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greatGroundShockRisingFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        task->y -= 300;
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one fragment that is thrown out under a target.
 * HOW: It faces the camera, spins by 512 a frame, is pulled down by 20 a frame and jumps up
 *      again from the ground. stepC picks its picture; the first four are smaller. Fades from
 *      frame 8 on and ends at 15. Runs as a draw task.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0053AE29 ff7 DrawGreatGroundShockFragment */
void DrawGreatGroundShockFragment(void)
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

    oneTask = (MovingEffectTask *)&drawTasks[currentDrawTask];
    greatGroundShockFragmentAnimation = GetSecondOfSet(16, greatGroundShockDrawings);
    greatGroundShockFragmentTexture = GetSpriteOfSet(16, greatGroundShockDrawings);
    for (index = 0; index < 3; index++) {
        *(s16 *)((char *)&matrixRowC + index * 2) = 0;
        myMatrixRowA[index + 1] = 0;
        *(s16 *)((char *)&thisMatrix + index * 2) = 0;
    }
    ownLevel = oneTask->frame < 7 ? 8 : 15 - oneTask->frame;
    theTurn[1] = 0;
    theTurn[0] = theTurn[1];
    spinUsed = oneTask->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleTail + 2), &projectionFlags);
    scaleTail[0] = oneTask->stepC < 4 ? 0x1400 : 0x2000;
    matrixMiddle = scaleTail[0];
    thisMatrix = matrixMiddle;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    greatGroundShockFragmentFrame = oneTask->stepC;
    greatGroundShockFragmentCode = ownLevel - 8 ? 46 : 44;
    greatGroundShockFragmentBlue = ownLevel * 16;
    greatGroundShockFragmentGreen = greatGroundShockFragmentBlue;
    greatGroundShockFragmentRed = greatGroundShockFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greatGroundShockFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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
        if (oneTask->frame == 15) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the block of light that bursts out of the ground under a target.
 * HOW: Three times as wide and twice as high as the model at first, grows by 256 a frame and
 *      turns about the upright axis. Gets darker by 4 a frame and ends at 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053B0BD ff7 DrawGreatGroundShockBurst */
void DrawGreatGroundShockBurst(void)
{
    int ownUnused;
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int thisMatrixPlaceZ[2];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    greatGroundShockBurstModel = GetDrawingOfSet(13, greatGroundShockDrawings);
    theTurn[0] = 0;
    theTurn[1] = task->frame * 64;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    greatGroundShockBurstScaleZ = task->frame * 256 + 0x3000;
    greatGroundShockBurstScaleX = greatGroundShockBurstScaleZ;
    greatGroundShockBurstScaleY = task->frame * 256 + 0x2000;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&greatGroundShockBurstScaleX);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    greatGroundShockBurstFade = 128 - task->frame * 4;
    greatGroundShockPacketPointer = DrawEffectModel((ModelDrawRequest *)&greatGroundShockBurstModel, battleOrderingTable + 112, 12, greatGroundShockPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}
