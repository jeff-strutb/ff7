#include "game.h"

/* WHAT IT DOES: Loads the drawings of the great sound wave: 2 models and 13 sprites from the
 *      folder SPECIAL/DAIONPA.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0051A470 ff7 LoadGreatSoundWaveDrawings */
void LoadGreatSoundWaveDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !greatSoundWaveDrawings) {
        fileCount = 15;
        files = greatSoundWaveFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/DAIONPA", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&greatSoundWaveDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the great sound wave, an attack of an enemy: rings of sound run to the
 *      targets, a rainbow shines and sparks burst at them.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0051A500 ff7 PlayGreatSoundWave */
void PlayGreatSoundWave(int targetMask, int attacker)
{
    LoadGreatSoundWaveDrawings();
    StartGreatSoundWave(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task and the first sound of the great sound wave.
 * HOW: One task serves all targets. It keeps the place where the sound leaves the attacker and,
 *      where other tasks hold their movement, the middle of the targets.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0051A51A ff7 StartGreatSoundWave */
void StartGreatSoundWave(int targetMask, int attacker)
{
    int task;

    greatSoundWaveTargets = targetMask;
    task = StartEffectTask((int)RunGreatSoundWave) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)(task + 4));
    GetTargetsCentre(targetMask, (PointWork *)(task + 12));
    PlayBattleSoundAtActor(280, attacker, 0);
}

/* WHAT IT DOES: Runs the great sound wave frame by frame.
 * HOW: In frames 0 to 19 two rings a frame set out for the targets, 15 frames away, each a
 *      little to one side. Frame 30 turns the stage dark blue under a rainbow. Frame 54 shows a
 *      light at every target, frames 57 to 63 throw off two sparks a frame there. Frame 60
 *      tells the battle of the hits; the task ends at 70 and the stage gets light again.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051A591 ff7 RunGreatSoundWave */
void RunGreatSoundWave(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int projectionFlags;
    s16 spread[2];
    s16 thisOffsetZ;
    int matrixSpace[4];
    int matrixPlace[2];
    int curShiftZ[2];
    MovingEffectTask *newTaskHeld;
    s16 mySpark;
    int unused;
    s16 slot;
    s16 oneAngle;
    MovingEffectTask *oneTask;
    s16 heading;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (oneTask->frame < 20) {
        for (slot = 0; slot < 2; slot++) {
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatSoundWaveRing)];
            newTaskHeld->x = oneTask->x;
            newTaskHeld->y = oneTask->y;
            newTaskHeld->z = oneTask->z;
            newTaskHeld->stepX = (oneTask->stepX - oneTask->x) / 15;
            newTaskHeld->stepY = (oneTask->stepY - oneTask->y) / 15;
            newTaskHeld->stepZ = (oneTask->stepZ - oneTask->z) / 15;
            oneAngle = rand() % 0x1000;
            spread[0] = PsxCos(oneAngle) * 100 >> 12;
            spread[1] = PsxSin(oneAngle) * 100 >> 12;
            thisOffsetZ = 0;
            angleZ = 0;
            theTurn[0] = angleZ;
            newTaskHeld->stepC = PsxArcTan(oneTask->stepX - oneTask->x, oneTask->stepZ - oneTask->z);
            theTurn[1] = newTaskHeld->stepC;
            PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrixSpace);
            *(int *)((char *)matrixPlace + 2) = newTaskHeld->stepX;
            *(int *)((char *)matrixPlace + 6) = newTaskHeld->stepY;
            *(int *)((char *)curShiftZ + 2) = newTaskHeld->stepZ;
            PsxSetRotMatrix((PsxTurnMatrix *)matrixSpace);
            PsxSetTransMatrix((PsxMatrixNode *)matrixSpace);
            PsxRotTransSV((EffectScratchVector *)spread, (EffectScratchVector *)((int)newTaskHeld + 12), &projectionFlags);
            newTaskHeld->valueC = rand() % 7;
        }
    }
    if (oneTask->frame == 30) {
        newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatSoundWaveRainbow)];
        FadeStageBrightness(0x1000, 10);
        stageColourRed = 0;
        stageColourGreen = 0;
        stageColourBlue = 32;
        PlayBattleSoundAtActor(246, -1, 64);
    }
    if (oneTask->frame == 54) {
        for (slot = 0; slot < 10; slot++) {
            if (greatSoundWaveTargets & 1 << slot) {
                newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatSoundWaveLight)];
                GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)newTaskHeld + 4));
            }
        }
        PlayBattleSoundAtActor(393, -1, 64);
    }
    if (oneTask->frame > 56 && oneTask->frame < 64) {
        for (slot = 0; slot < 10; slot++) {
            if (greatSoundWaveTargets & 1 << slot) {
                for (mySpark = 0; mySpark < 2; mySpark++) {
                    newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatSoundWaveSpark)];
                    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)newTaskHeld + 4));
                    newTaskHeld->x += rand() % 0x4b0 - 600;
                    newTaskHeld->y += rand() % 0x4b0 - 600;
                    newTaskHeld->z += rand() % 0x4b0 - 600;
                    newTaskHeld->valueC = rand() % 6;
                    newTaskHeld->valueD = rand() % 3 * 0x800 + 0x1000;
                    heading = rand() % 0x1000;
                    spread[0] = PsxCos(heading) * 60 >> 12;
                    spread[1] = PsxSin(heading) * 60 >> 12;
                    thisOffsetZ = 0;
                    angleZ = 0;
                    theTurn[0] = angleZ;
                    theTurn[1] = rand() % 0x1000;
                    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrixSpace);
                    *(int *)((char *)curShiftZ + 2) = 0;
                    *(int *)((char *)matrixPlace + 6) = *(int *)((char *)curShiftZ + 2);
                    *(int *)((char *)matrixPlace + 2) = *(int *)((char *)matrixPlace + 6);
                    PsxSetRotMatrix((PsxTurnMatrix *)matrixSpace);
                    PsxSetTransMatrix((PsxMatrixNode *)matrixSpace);
                    PsxRotTransSV((EffectScratchVector *)spread, (EffectScratchVector *)((int)newTaskHeld + 12), &projectionFlags);
                }
            }
        }
    }
    if (oneTask->frame == 60) {
        for (slot = 0; slot < 10; slot++) {
            if (greatSoundWaveTargets & 1 << slot) {
                ShowTargetHit(slot);
            }
        }
    }
    oneTask->frame++;
    if (oneTask->frame == 70) {
        FadeStageBrightness(0, 10);
        oneTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves and draws a spark at a target.
 * HOW: valueC picks one of six sprites. The size in valueD is not used: every spark is drawn at
 *      0x1800. Plays the sprite frame by frame and ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051AB38 ff7 DrawGreatSoundWaveSpark */
void DrawGreatSoundWaveSpark(void)
{
    int ownDrawings;
    int theSecondSpark;
    int thirdSpark;
    int thisFourthSpark;
    int fifthSpark;
    int sixthSpark;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    ownDrawings = 9;
    theSecondSpark = 10;
    thirdSpark = 11;
    thisFourthSpark = 12;
    fifthSpark = 13;
    sixthSpark = 14;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    greatSoundWaveSparkFrame = task->frame;
    greatSoundWaveSparkAnimation = GetSecondOfSet(*(int *)((char *)&ownDrawings + task->valueC * 4), greatSoundWaveDrawings);
    greatSoundWaveSparkTexture = GetSpriteOfSet(*(int *)((char *)&ownDrawings + task->valueC * 4), greatSoundWaveDrawings);
    greatSoundWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greatSoundWaveSparkAnimation, battleOrderingTable + 112, 12, greatSoundWavePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (greatSoundWaveSparkAnimation) {
            task->frame++;
            if (task->frame >= greatSoundWaveSparkAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the light that opens at a target.
 * HOW: The model faces the camera, grows by 600 a frame and fades. Ends at 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051AC87 ff7 DrawGreatSoundWaveLight */
void DrawGreatSoundWaveLight(void)
{
    int projectionFlagsKept;
    int turnMatrix[9];
    s16 thisMatrix;
    s16 myMatrixRowA[2];
    s16 matrixMiddle;
    s16 matrixRowC;
    s16 scaleTail[8];
    s16 index;
    int thisUnused;
    EffectTask *light;
    int unused[2];

    light = &effectTasks[currentEffectTask];
    greatSoundWaveLightModel = GetDrawingOfSet(0, greatSoundWaveDrawings);
    for (index = 0; index < 3; index++) {
        *(s16 *)((char *)&matrixRowC + index * 2) = 0;
        myMatrixRowA[index + 1] = 0;
        *(s16 *)((char *)&thisMatrix + index * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)light + 4), (EffectScratchWork *)((char *)scaleTail + 2), &projectionFlagsKept);
    scaleTail[0] = light->frame * 600 + 0x800;
    matrixMiddle = scaleTail[0];
    thisMatrix = matrixMiddle;
    PsxRotMatrixYXZ((EffectScratchVector *)greatSoundWaveLightTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&thisMatrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&thisMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&thisMatrix);
    PsxSetFarColour(0, 0, 0);
    greatSoundWaveLightFade = light->frame * 256;
    greatSoundWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&greatSoundWaveLightModel, battleOrderingTable + 112, 12, greatSoundWavePacketPointer);
    if (battlePaused) {
    } else {
        light->frame++;
        if (light->frame == 15) {
            light->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the rainbow that turns over the whole picture.
 * HOW: Its place is counted from the camera, not from the battle. Gets taller by 300 a frame
 *      and turns slowly. It comes in for 8 frames and goes from frame 23 on; it ends at 30. The
 *      brightness goes up eight steps and down seven and is never set back, so it starts a step
 *      brighter each time.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051AE01 ff7 DrawGreatSoundWaveRainbow */
void DrawGreatSoundWaveRainbow(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int matrixPlace[2];
    int curShiftZ[2];
    int unused;
    EffectTask *rainbow;
    int unusedNow[10];

    rainbow = &effectTasks[currentEffectTask];
    greatSoundWaveRainbowModel = GetDrawingOfSet(1, greatSoundWaveDrawings);
    greatSoundWaveRainbowScaleY = rainbow->frame * 300 + 0x2000;
    theTurn[0] = 0x420;
    theTurn[1] = rainbow->frame * 32;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)greatSoundWaveRainbowScaleX);
    *(int *)((char *)matrixPlace + 2) = 0;
    *(int *)((char *)matrixPlace + 6) = -400;
    *(int *)((char *)curShiftZ + 2) = 0x1f40;
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    greatSoundWaveRainbowFade = 0x1000 - greatSoundWaveRainbowBrightness * 256;
    greatSoundWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&greatSoundWaveRainbowModel, battleOrderingTable + 112, 12, greatSoundWavePacketPointer);
    if (battlePaused) {
    } else {
        if (rainbow->frame < 8) {
            greatSoundWaveRainbowBrightness++;
        }
        if (rainbow->frame > 22) {
            greatSoundWaveRainbowBrightness--;
        }
        rainbow->frame++;
        if (rainbow->frame == 30) {
            rainbow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one ring of sound on its way to the targets.
 * HOW: valueC picks one of seven sprites. It faces the camera and turns by 256 a frame. Fades
 *      from frame 12 on and ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051AF67 ff7 DrawGreatSoundWaveRing */
void DrawGreatSoundWaveRing(void)
{
    s16 theTurn[2];
    s16 spinUsed;
    int turnMatrix[8];
    s16 curBrightness;
    s16 matrix[2];
    s16 theMatrixColumn;
    s16 scaleMiddle;
    int notUsed;
    s16 matrixTail[8];
    int thisDrawings;
    int ringB;
    int ownThirdRing;
    int fourthRing;
    int fifthRingHere;
    int sixthRingNow;
    int seventhRing;
    s16 row;
    int flags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    thisDrawings = 2;
    ringB = 3;
    ownThirdRing = 4;
    fourthRing = 5;
    fifthRingHere = 6;
    sixthRingNow = 7;
    seventhRing = 8;
    theTurn[1] = 0;
    theTurn[0] = 0;
    spinUsed = oneTask->frame * 256;
    for (row = 0; row < 3; row++) {
        *(s16 *)((char *)&theMatrixColumn + row * 6) = 0;
        *(s16 *)((char *)matrix + row * 6 + 2) = 0;
        *(s16 *)((char *)matrix + row * 6) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)matrixTail + 2), &flags);
    matrixTail[0] = 0x1400;
    scaleMiddle = matrixTail[0];
    matrix[0] = scaleMiddle;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix((PsxTurnMatrix *)matrix, (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    curBrightness = oneTask->frame < 12 ? 8 : 20 - oneTask->frame;
    greatSoundWaveRingAnimation = GetSecondOfSet(*(int *)((char *)&thisDrawings + oneTask->valueC * 4), greatSoundWaveDrawings);
    greatSoundWaveRingTexture = GetSpriteOfSet(*(int *)((char *)&thisDrawings + oneTask->valueC * 4), greatSoundWaveDrawings);
    greatSoundWaveRingBlue = curBrightness * 16;
    greatSoundWaveRingGreen = greatSoundWaveRingBlue;
    greatSoundWaveRingRed = greatSoundWaveRingGreen;
    greatSoundWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greatSoundWaveRingAnimation, battleOrderingTable + 112, 12, greatSoundWavePacketPointer);
    if (!battlePaused) {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        oneTask->frame++;
        if (oneTask->frame == 20) {
            oneTask->state = 0xffff;
        }
    }
}
