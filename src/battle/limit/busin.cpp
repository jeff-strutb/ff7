#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 16 models and sprites from the folder
 *      LIMIT/BUSIN.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x0046B630 ff7 LoadOmnislashDrawings */
void LoadOmnislashDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !omnislashDrawings) {
        fileCount = 16;
        files = omnislashFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/BUSIN", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&omnislashDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Cloud's limit break Omnislash.
 * HOW: Loads the drawings when needed and sets every value of the effect to its beginning:
 *      sizes, brightnesses, the number of the blow and the frames until it lands. Then the
 *      effect is started.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x0046B6C0 ff7 PlayOmnislash */
int PlayOmnislash(int targetMask, int actor)
{
    LoadOmnislashDrawings();
    omnislashOver = 0;
    omnislashGlowCount = 0;
    omnislashAuraLight = 128;
    omnislashLeapGlowFadeLevel = 0;
    omnislashFlashLight = 0;
    omnislashBackdropLight = 0;
    omnislashStreakScaleX = 0x2000;
    omnislashStreakScaleY = 0;
    omnislashStreakScaleZ = 0;
    omnislashGlowRayScaleZ = 0x2000;
    omnislashGlowRayScaleY = omnislashGlowRayScaleZ;
    omnislashGlowRayScaleX = omnislashGlowRayScaleY;
    omnislashLeapRayScaleZ = 0x2000;
    omnislashLeapRayScaleY = omnislashLeapRayScaleZ;
    omnislashLeapRayScaleX = omnislashLeapRayScaleY;
    omnislashRushScaleX = 256;
    omnislashRushScaleZ = 0x400;
    omnislashRushScaleY = omnislashRushScaleZ;
    omnislashAuraScaleZ = 0;
    omnislashAuraScaleY = omnislashAuraScaleZ;
    omnislashAuraScaleX = omnislashAuraScaleY;
    omnislashBlow = 0;
    omnislashFramesToBlow = 0;
    omnislashUnusedLevel = 64;
    StartOmnislash(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the task that runs Omnislash and gives the stage a dark red light.
 * HOW: Works out a place 1500 units and the body's radius in front of the first target, and a
 *      quarter of the way there as the step of the run. The stage fades to red 96 in 10 frames,
 *      the effect takes the camera, and the list of the streaks is emptied.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0046B7CD ff7 StartOmnislash */
void StartOmnislash(int targetMask, int actor)
{
    int curUnused[2];
    MovingEffectTask *task;
    s16 distance;

    omnislashTargetMask = targetMask;
    omnislashActor = actor;
    GetTargetsCentre(targetMask, (PointWork *)omnislashCentre);
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunOmnislash)];
    task->x = battleActorStates[actor].x;
    task->y = battleActorStates[actor].y;
    task->z = battleActorStates[actor].z;
    task->stepX = battleActorStates[effectTargetList[0]].x;
    task->stepY = battleActorStates[effectTargetList[0]].y;
    task->stepZ = battleActorStates[effectTargetList[0]].z;
    distance = battleActorStates[effectTargetList[0]].bodyRadius + 0x5dc;
    task->stepZ += task->z > task->stepZ ? distance : -distance;
    task->stepX = (task->stepX - task->x) / 4;
    task->stepZ = (task->stepZ - task->z) / 4;
    stageColourGreen = 0;
    stageColourBlue = stageColourGreen;
    stageColourRed = 96;
    FadeStageBrightness(0x1000, 10);
    cinematicEffectActive = 1;
    StartOmnislashStreaks();
}

/* WHAT IT DOES: Runs Omnislash frame by frame: the glow round Cloud, the run, the fifteen
 *      blows, the leap before the last one and the flash at the end.
 * HOW: Frame 0 loads three sounds and starts the aura, frame 20 the first glow. From frame 69
 *      to 71 the actor runs towards the first target. Frames 169, 171, 185 and 250 start the
 *      backdrop, the ring at the feet, the second glow and the white flash. The animation of
 *      the actor is held in three stretches (18 to 59, 185 to 234, 245 to 269). Each blow
 *      begins 42 frames after the time in a table: the actor is put in front of the next
 *      target, a trail follows the sword, and after some frames, given by a second table, the
 *      blow lands. Then the battle is told of the hit, sparks fly from the target, and for the
 *      first 14 blows a cut, streaks, a ring and a new colour of the stage come from tables; at
 *      the fourteenth the stage is hidden. The last blow shows four crossed cuts and streaks in
 *      all directions. From the sixth blow on a wave is shown as well. Frame 280 ends the
 *      effect and frees the sounds.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing; the actor stands where the last blow left it. */
/* @implements 0x0046B97B ff7 RunOmnislash */
void RunOmnislash(void)
{
    int projectionFlagsKept;
    s16 myCutTurn[2];
    s16 cutTurnZ;
    int matrix[4];
    int matrixShiftX[2];
    int thisMatrixShiftZ[2];
    MovingEffectTask *partUsed;
    int notUsed;
    ImpactRecord *message;
    s16 oneIndex;
    s16 streaks;
    s16 setting;
    s16 flight[2];
    s16 pointZ;
    MovingEffectTask *taskNow;
    s16 speed;

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!taskNow->frame) {
            LoadSoundEffect(654, 0);
            LoadSoundEffect(577, 0);
            LoadSoundEffect(645, 0);
        }
        if (taskNow->frame >= 69 && taskNow->frame < 72) {
            battleActorStates[omnislashActor].x += taskNow->stepX;
            battleActorStates[omnislashActor].z += taskNow->stepZ;
            StartOmnislashDust((PointWork *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x), 200, -100, 2);
        }
        if (taskNow->frame == 69) {
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 26, 0, 0, 0, 0, 0, 0);
        }
        if (taskNow->frame == 18 || (taskNow->frame == 185 || taskNow->frame == 245)) {
            actorLooks[omnislashActor].flags |= 2;
        }
        if (taskNow->frame == 60 || (taskNow->frame == 235 || taskNow->frame == 270)) {
            actorLooks[omnislashActor].flags &= 0xfffc;
        }
        if (!taskNow->frame) {
            partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashAura)];
            GetActorBonePosition(omnislashActor, battleActorStates[omnislashActor].centerPart, (PointWork *)((int)partUsed + 4));
            partUsed->y = 0;
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 654, 0, 0, 0, 0, 0, 0);
        }
        if (taskNow->frame == 20) {
            partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashGlow)];
            partUsed->valueD = 0x6000;
            RunSoundCommand(41, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 392, 0, 0, 0, 0, 0, 0);
        }
        if (taskNow->frame == 30) {
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 0, 0, 0, 0, 0, 0, 0);
        }
        if (taskNow->frame == 185) {
            partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashLeapGlow)];
            partUsed->valueD = 128;
        }
        if (taskNow->frame == 185) {
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 577, 0, 0, 0, 0, 0, 0);
        }
        if (taskNow->frame == 219) {
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 393, 0, 0, 0, 0, 0, 0);
        }
        if (taskNow->frame == 171) {
            partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashLeapRing)];
            GetActorBonePosition(omnislashActor, battleActorStates[omnislashActor].centerPart, (PointWork *)((int)partUsed + 4));
            partUsed->y = 0;
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 48, 0, 0, 0, 0, 0, 0);
        }
        if (taskNow->frame >= 171 && taskNow->frame < 181) {
            GetActorBonePosition(omnislashActor, battleActorStates[omnislashActor].attachPart11, (PointWork *)flight);
            StartOmnislashDust((PointWork *)flight, 100, 100, 1);
        }
        if (taskNow->frame == 169) {
            partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashBackdrop)];
            partUsed->x = 0;
            partUsed->y = 0xfc18;
            partUsed->z = 0x3e80;
        }
        if (taskNow->frame == 250) {
            StartEffectTask((int)FlashOmnislashScreen);
        }
        if (omnislashBlow < 15 && taskNow->frame == omnislashBlowStarts[omnislashBlow] + 42) {
            omnislashTarget = effectTargetList[omnislashBlow];
            omnislashTargetX = battleActorStates[omnislashTarget].x;
            omnislashTargetY = battleActorStates[omnislashTarget].y;
            omnislashTargetZ = battleActorStates[omnislashTarget].z;
            if (omnislashTargetZ < taskNow->z) {
                omnislashTurn = 0;
            } else {
                omnislashTurn = 0x800;
            }
            setting = battleActorStates[omnislashTarget].bodyRadius + 0x5dc;
            omnislashStandX = omnislashTargetX + (PsxSin(omnislashTurn) * setting >> 12);
            omnislashStandY = 0;
            omnislashStandZ = omnislashTargetZ + (PsxCos(omnislashTurn) * setting >> 12);
            battleActorStates[omnislashActor].x = omnislashStandX;
            battleActorStates[omnislashActor].y = omnislashStandY;
            battleActorStates[omnislashActor].z = omnislashStandZ;
            battleActorStates[omnislashActor].turnX = 0;
            battleActorStates[omnislashActor].turnY = omnislashTurn;
            battleActorStates[omnislashActor].turnZ = 0;
            omnislashFramesToBlow = omnislashBlowLands[omnislashBlow] - omnislashBlowStarts[omnislashBlow];
            StartWeaponTrail(omnislashActor, -1, 800, 0x208020, 4, omnislashNextBlowStarts[omnislashBlow] - omnislashBlowStarts[omnislashBlow]);
            GetActorBonePosition(omnislashActor, battleActorStates[omnislashActor].attachPart11, (PointWork *)flight);
            StartOmnislashDust((PointWork *)flight, 200, -100, 4);
        }
        if (omnislashFramesToBlow > 0) {
            omnislashFramesToBlow--;
            if (!omnislashFramesToBlow) {
                message = NewEffectMessage(10);
                message->target = omnislashTarget;
                message->angle = omnislashBlow;
                partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartOmnislashSparks)];
                partUsed->target = omnislashTarget;
                partUsed->valueD = omnislashSparkSizes[omnislashBlow];
                partUsed->valueC = omnislashSparkFrames[omnislashBlow];
                if (omnislashBlow != 14) {
                    partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashCut)];
                    GetActorBonePosition(omnislashTarget, battleActorStates[omnislashTarget].centerPart, (PointWork *)((int)partUsed + 4));
                    setting = omnislashCutAngles[omnislashBlow];
                    if (setting == -1) {
                        myCutTurn[0] = 0x400;
                        myCutTurn[1] = 0;
                        cutTurnZ = 0;
                    } else {
                        myCutTurn[0] = 0;
                        myCutTurn[1] = omnislashTurn;
                        cutTurnZ = setting;
                    }
                    partUsed->stepX = myCutTurn[0];
                    partUsed->stepY = myCutTurn[1];
                    partUsed->stepZ = cutTurnZ;
                    partUsed->valueD = omnislashCutSizes[omnislashBlow];
                    partUsed->stepD = 0;
                    partUsed->valueC = 4;
                    streaks = omnislashStreakCounts[omnislashBlow];
                    if (streaks > 0) {
                        streaks <<= 1;
                        setting = 0x1000 / streaks;
                        for (oneIndex = 0; oneIndex < streaks; oneIndex++) {
                            speed = rand() % 200 + 200;
                            partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashStreak)];
                            GetActorBonePosition(omnislashTarget, battleActorStates[omnislashTarget].centerPart, (PointWork *)((int)partUsed + 4));
                            flight[0] = PsxSin(oneIndex * setting) * speed >> 12;
                            flight[1] = 0;
                            pointZ = PsxCos(oneIndex * setting) * speed >> 12;
                            PsxRotMatrix((EffectScratchVector *)myCutTurn, (PsxTurnMatrix *)matrix);
                            *(int *)((char *)thisMatrixShiftZ + 2) = 0;
                            *(int *)((char *)matrixShiftX + 6) = *(int *)((char *)thisMatrixShiftZ + 2);
                            *(int *)((char *)matrixShiftX + 2) = *(int *)((char *)matrixShiftX + 6);
                            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
                            PsxSetTransMatrix((PsxMatrixNode *)matrix);
                            PsxRotTransSV((EffectScratchVector *)flight, (EffectScratchVector *)((int)partUsed + 12), &projectionFlagsKept);
                            partUsed->valueD = rand() % 0x6000 + 0x2000;
                        }
                    }
                    setting = omnislashRingSizes[omnislashBlow];
                    if (setting > 0) {
                        partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashTargetRing)];
                        GetActorBonePosition(omnislashTarget, battleActorStates[omnislashTarget].centerPart, (PointWork *)((int)partUsed + 4));
                        partUsed->y = 0;
                        partUsed->valueD = setting;
                    }
                    if (omnislashBlow <= 13) {
                        if (omnislashBlow == 13) {
                            stageHideFlags |= 7;
                            stageColourRed = 0;
                            stageColourGreen = 0;
                            stageColourBlue = 0;
                        } else {
                            stageColourRed = omnislashStageColours[omnislashBlow].red;
                            stageColourGreen = omnislashStageColours[omnislashBlow].green;
                            stageColourBlue = omnislashStageColours[omnislashBlow].blue;
                        }
                    }
                    RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 316, 0, 0, 0, 0, 0, 0);
                    RunSoundCommand(41, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 27, 0, 0, 0, 0, 0, 0);
                } else {
                    for (oneIndex = 0; oneIndex < 4; oneIndex++) {
                        partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashLastCut)];
                        GetActorBonePosition(omnislashTarget, battleActorStates[omnislashTarget].centerPart, (PointWork *)((int)partUsed + 4));
                        partUsed->stepX = 0;
                        partUsed->stepY = 0;
                        partUsed->stepZ = oneIndex * 512;
                        partUsed->valueD = omnislashLastCutSize;
                        partUsed->stepD = 0;
                        partUsed->valueC = 6;
                    }
                    for (oneIndex = 0; oneIndex < omnislashLastStreakCount; oneIndex++) {
                        partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashStreak)];
                        GetActorBonePosition(omnislashTarget, battleActorStates[omnislashTarget].centerPart, (PointWork *)((int)partUsed + 4));
                        flight[0] = 0;
                        flight[1] = 0;
                        pointZ = rand() % 200 + 400;
                        myCutTurn[0] = rand() % 0x1000;
                        myCutTurn[1] = rand() % 0x1000;
                        cutTurnZ = 0;
                        PsxRotMatrix((EffectScratchVector *)myCutTurn, (PsxTurnMatrix *)matrix);
                        *(int *)((char *)thisMatrixShiftZ + 2) = 0;
                        *(int *)((char *)matrixShiftX + 6) = *(int *)((char *)thisMatrixShiftZ + 2);
                        *(int *)((char *)matrixShiftX + 2) = *(int *)((char *)matrixShiftX + 6);
                        PsxSetRotMatrix((PsxTurnMatrix *)matrix);
                        PsxSetTransMatrix((PsxMatrixNode *)matrix);
                        PsxRotTransSV((EffectScratchVector *)flight, (EffectScratchVector *)((int)partUsed + 12), &projectionFlagsKept);
                        partUsed->valueD = rand() % 0x2000 + 0x6000;
                    }
                    RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 645, 0, 0, 0, 0, 0, 0);
                    RunSoundCommand(41, GetSoundPan((EffectScratchVector *)(omnislashActor * 0x1aec + (int)&battleActorStates[0].x)), 554, 0, 0, 0, 0, 0, 0);
                }
                if (omnislashBlow >= 5) {
                    partUsed = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashWave)];
                    GetActorBonePosition(omnislashTarget, battleActorStates[omnislashTarget].centerPart, (PointWork *)((int)partUsed + 4));
                    partUsed->valueD = 0x3000;
                    partUsed->stepD = 0;
                }
                omnislashBlow++;
            }
        }
        if (taskNow->frame == 265) {
            stageHideFlags &= 0xf8;
            stageFadeLevel = 0;
        }
        taskNow->frame++;
        if (taskNow->frame == 280) {
            cinematicEffectActive = 0;
            omnislashOver = 1;
            taskNow->state = 0xffff;
            UnloadSoundEffect(654, 15);
            UnloadSoundEffect(392, 15);
            UnloadSoundEffect(26, 15);
            UnloadSoundEffect(316, 15);
            UnloadSoundEffect(27, 15);
            UnloadSoundEffect(48, 15);
            UnloadSoundEffect(577, 15);
            UnloadSoundEffect(393, 15);
            UnloadSoundEffect(645, 15);
            UnloadSoundEffect(554, 15);
            UnloadSoundEffect(6, 15);
        }
    }
}

/* WHAT IT DOES: Draws the cut of one of the first fourteen blows of Omnislash.
 * HOW: The model is turned as the blow was given. Its size comes nearer to the full one by a
 *      part of the rest each frame, and it fades to black in 10 frames.
 * Entry: the task slot of the running effect (currentEffectTask); valueD is the full size,
 *        stepD the part of it in hundredths.
 * Exit: nothing. */
/* @implements 0x0046C962 ff7 DrawOmnislashCut */
void DrawOmnislashCut(void)
{
    int turnMatrix[4];
    int matrixShiftX[2];
    int theMatrixShiftZ[2];
    ShownEffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    omnislashCutModel = GetDrawingOfSet(0, omnislashDrawings);
    PsxRotMatrix((EffectScratchVector *)((int)task + 12), (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->valueD * task->stepD / 100;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)matrixShiftX + 2) = task->x;
    *(int *)((char *)matrixShiftX + 6) = task->y;
    *(int *)((char *)theMatrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    omnislashCutFade = task->frame * 409;
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashCutModel, battleOrderingTable + 112, 12, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        task->stepD += (100 - task->stepD) / task->valueC;
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the four crossed cuts of the last blow of Omnislash.
 * HOW: As the other cuts, but with a model of its own; the size runs to the full one in
 *      hundred-and-fiftieths and it fades to black in 15 frames.
 * Entry: the task slot of the running effect (currentEffectTask); valueD is the full size,
 *        stepD the part of it in hundred-and-fiftieths.
 * Exit: nothing. */
/* @implements 0x0046CACD ff7 DrawOmnislashLastCut */
void DrawOmnislashLastCut(void)
{
    int turnMatrix[4];
    int matrixShiftX[2];
    int theMatrixShiftZ[2];
    ShownEffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    omnislashLastCutModel = GetDrawingOfSet(1, omnislashDrawings);
    PsxRotMatrix((EffectScratchVector *)((int)task + 12), (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->valueD * task->stepD / 150;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)matrixShiftX + 2) = task->x;
    *(int *)((char *)matrixShiftX + 6) = task->y;
    *(int *)((char *)theMatrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    omnislashLastCutFade = task->frame * 273;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashLastCutModel, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        task->stepD += (150 - task->stepD) / task->valueC;
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one streak of light that flies out from a blow, and moves it on.
 * HOW: The model points along its flight. Its length grows and shrinks again with half a sine
 *      wave over 10 frames, then the task ends.
 * Entry: the task slot of the running effect (currentEffectTask); valueD is the greatest
 *        length.
 * Exit: nothing. */
/* @implements 0x0046CC38 ff7 DrawOmnislashStreak */
void DrawOmnislashStreak(void)
{
    int turnMatrix[4];
    int matrixShiftX[2];
    int theMatrixShiftZ[2];
    MovingEffectTask *task;
    int viewMatrix[8];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    omnislashStreakModel = GetDrawingOfSet(3, omnislashDrawings);
    BuildDirectionMatrix((PsxMatrix *)((int)task + 12), (PsxMatrix *)turnMatrix);
    omnislashStreakScaleZ = PsxSin(task->frame * 204) * task->valueD >> 12;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&omnislashStreakScaleX);
    *(int *)((char *)matrixShiftX + 2) = task->x;
    *(int *)((char *)matrixShiftX + 6) = task->y;
    *(int *)((char *)theMatrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashStreakModel, battleOrderingTable + 112, 12, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the turning backdrop of the leap before the last blow and starts the
 *      streaks that rush through it.
 * HOW: One sprite is drawn twice behind everything, at sizes 4 and 3, turning opposite ways. It
 *      gets brighter for 16 frames. Each frame starts up to 8 streaks of the list; the number
 *      grows with a sine wave. They stand on a circle of 500 to 999 units round the middle and
 *      get longer as the frames go by. The task ends after 85 frames.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046CDA6 ff7 DrawOmnislashBackdrop */
void DrawOmnislashBackdrop(void)
{
    int notUsed;
    s16 newStreaks;
    s16 backdropTurn[2];
    int spare[8];
    OmnislashNewStreak *streakHeld;
    int thisIndex;
    EffectTask *taskNow;
    int distance;
    int oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    backdropTurn[0] = 0;
    backdropTurn[1] = 0;
    s16 curTurnZ[2] = {0};
    omnislashBackdropAnimation = GetSecondOfSet(14, omnislashDrawings);
    omnislashBackdropTexture = GetSpriteOfSet(14, omnislashDrawings);
    curTurnZ[0] = -taskNow->frame * 32;
    SetOmnislashBackdropMatrix((PsxShortVector *)((int)taskNow + 4), (EffectScratchVector *)backdropTurn, 0x4000);
    omnislashBackdropBlue = omnislashBackdropLight * 8;
    omnislashBackdropGreen = omnislashBackdropBlue;
    omnislashBackdropRed = omnislashBackdropGreen;
    omnislashPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&omnislashBackdropAnimation, battleOrderingTable + 0x4070, 1, omnislashPacketPointer);
    curTurnZ[0] = taskNow->frame * 32;
    SetOmnislashBackdropMatrix((PsxShortVector *)((int)taskNow + 4), (EffectScratchVector *)backdropTurn, 0x3000);
    omnislashBackdropBlue = omnislashBackdropLight * 8;
    omnislashBackdropGreen = omnislashBackdropBlue;
    omnislashBackdropRed = omnislashBackdropGreen;
    omnislashPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&omnislashBackdropAnimation, battleOrderingTable + 0x4070, 1, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        newStreaks = 8 - (PsxSin(taskNow->frame * 14 + 0x400) * 8 >> 12);
        for (thisIndex = 0; thisIndex < newStreaks; thisIndex++) {
            streakHeld = (OmnislashNewStreak *)(TakeOmnislashStreak() * 32 + (int)omnislashStreaks);
            streakHeld->x = 0;
            streakHeld->y = 0xfc18;
            streakHeld->z = 0x36b0;
            streakHeld->stepZ = 0xfb50;
            streakHeld->stepY = 80;
            streakHeld->length = taskNow->frame * 120 + 0x800;
            oneAngle = rand() % 0x1000;
            streakHeld->angle = oneAngle;
            distance = rand() % 500 + 500;
            streakHeld->x += PsxCos(oneAngle) * distance >> 12;
            streakHeld->y += PsxSin(oneAngle) * distance >> 12;
        }
        if (taskNow->frame < 16) {
            omnislashBackdropLight++;
        }
        taskNow->frame++;
        if (taskNow->frame == 85) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for the backdrop from a place, a turn and a size.
 * HOW: The place is in front of the camera, so the matrix of the camera is not used. All three
 *      axes get the same size.
 * Entry: the place, the turn and the size (0x1000 is 1).
 * Exit: the address of the matrix; it is the present matrix as well. */
/* @implements 0x0046D064 ff7 SetOmnislashBackdropMatrix */
int SetOmnislashBackdropMatrix(PsxShortVector *place, EffectScratchVector *turn, s16 size)
{
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    PsxRotMatrixYXZ(turn, (PsxMatrix *)omnislashBackdropMatrix);
    scaleZ = size;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)omnislashBackdropMatrix, (ScaleWork *)&scaleX);
    omnislashBackdropX = place->x;
    omnislashBackdropY = place->y;
    omnislashBackdropZ = place->z;
    PsxSetRotMatrix((PsxTurnMatrix *)omnislashBackdropMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)omnislashBackdropMatrix);
    return (int)omnislashBackdropMatrix;
}

/* WHAT IT DOES: Draws the first glow above Cloud when he gathers his strength.
 * HOW: The glow stands 700 units above a part of his body and faces the camera, drawn 200 units
 *      off. It shrinks to three quarters in each of the first 10 frames; the next 18 frames
 *      each start a ray at it. From frame 32 on it shrinks by an eighth per frame, and the task
 *      ends after 40.
 * Entry: the task slot of the running effect (currentEffectTask); valueD is the size.
 * Exit: nothing. */
/* @implements 0x0046D0E7 ff7 DrawOmnislashGlow */
void DrawOmnislashGlow(void)
{
    s16 place[2];
    s16 placeZ;
    int thisUnused[8];
    ShownEffectTask *newTaskHeld;
    ShownEffectTask *glowHeld;
    int unused[8];

    glowHeld = (ShownEffectTask *)&effectTasks[currentEffectTask];
    omnislashGlowModel = GetDrawingOfSet(6, omnislashDrawings);
    GetActorBonePosition(omnislashActor, battleActorStates[omnislashActor].attachPart6, (PointWork *)place);
    place[1] -= 700;
    PlaceScaledBillboard((EffectScratchVector *)place, glowHeld->valueD, 200);
    PsxSetFarColour(0, 0, 0);
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashGlowModel, battleOrderingTable + 112, 12, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        if (glowHeld->frame < 10) {
            glowHeld->valueD = glowHeld->valueD * 192 / 256;
            omnislashGlowCount++;
        } else if (glowHeld->frame < 28) {
            newTaskHeld = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashGlowRay)];
            newTaskHeld->x = place[0];
            newTaskHeld->y = place[1];
            newTaskHeld->z = placeZ;
            newTaskHeld->valueC = rand() % 0x1000;
        }
        if (glowHeld->frame >= 32) {
            glowHeld->valueD = glowHeld->valueD * 224 / 256;
        }
        glowHeld->frame++;
        if (glowHeld->frame == 40) {
            glowHeld->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ray of the first glow.
 * HOW: The ray lies flat to the screen at a random turn. Its length grows and shrinks again
 *      with half a sine wave over 8 frames.
 * Entry: the task slot of the running effect (currentEffectTask); valueC is the turn.
 * Exit: nothing. */
/* @implements 0x0046D29C ff7 DrawOmnislashGlowRay */
void DrawOmnislashGlowRay(void)
{
    int projectionFlagsKept;
    int turnMatrix[4];
    int myMatrixShift[4];
    ShownEffectTask *task;
    int unused[8];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    omnislashGlowRayModel = GetDrawingOfSet(7, omnislashDrawings);
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)task + 4), (EffectScratchWork *)((char *)myMatrixShift + 2), &projectionFlagsKept);
    omnislashGlowRayRoll = task->valueC;
    PsxRotMatrixYXZ((EffectScratchVector *)omnislashGlowRayTurn, (PsxMatrix *)turnMatrix);
    omnislashGlowRayScaleX = PsxSin(task->frame * 256) * 0x7f00 >> 12;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&omnislashGlowRayScaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    PsxSetFarColour(0, 0, 0);
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashGlowRayModel, battleOrderingTable + 112, 12, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 8) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the wave that spreads from the target from the sixth blow on.
 * HOW: The model faces the camera. It grows by 0x2000 in each of the first 2 frames, then fades
 *      to black; the task ends after 8 frames.
 * Entry: the task slot of the running effect (currentEffectTask); valueD is the size, stepD how
 *        far it is faded.
 * Exit: nothing. */
/* @implements 0x0046D3CD ff7 DrawOmnislashWave */
void DrawOmnislashWave(void)
{
    int notUsed[8];
    ShownEffectTask *wave;
    int unused[8];

    wave = (ShownEffectTask *)&effectTasks[currentEffectTask];
    omnislashWaveModel = GetDrawingOfSet(4, omnislashDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)wave + 4), wave->valueD, 0);
    PsxSetFarColour(0, 0, 0);
    omnislashWaveFade = wave->stepD;
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashWaveModel, battleOrderingTable + 112, 12, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        if (wave->frame < 2) {
            wave->valueD += 0x2000;
        }
        if (wave->frame >= 2) {
            wave->stepD += 680;
        }
        wave->frame++;
        if (wave->frame == 8) {
            wave->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts some puffs of dust that spread from a point.
 * HOW: Each puff flies in a random direction along the ground and gets a random size of 0x1000
 *      to 0x27FF.
 * Entry: the point, the speed outwards, the speed along y (negative is up) and the number of
 *        puffs.
 * Exit: nothing. */
/* @implements 0x0046D4C8 ff7 StartOmnislashDust */
void StartOmnislashDust(PointWork *place, s16 speed, s16 stepYArg, s16 count)
{
    MovingEffectTask *task;
    s16 i;
    s16 angle;

    for (i = 0; i < count; i++) {
        task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashDust)];
        task->x = place->x;
        task->y = place->y;
        task->z = place->z;
        angle = rand() % 0x1000;
        task->stepX = PsxSin(angle) * speed >> 12;
        task->stepZ = PsxCos(angle) * speed >> 12;
        task->valueD = rand() % 0x1800 + 0x1000;
        task->stepY = stepYArg;
    }
}

/* WHAT IT DOES: Draws one puff of dust and moves it on.
 * HOW: Plays the sprite frame by frame, facing the camera. The speed falls to three quarters
 *      each frame; the task ends after the last frame of the sprite.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046D5B7 ff7 DrawOmnislashDust */
void DrawOmnislashDust(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    omnislashDustAnimation = GetSecondOfSet(13, omnislashDrawings);
    omnislashDustTexture = GetSpriteOfSet(13, omnislashDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, 0);
    omnislashDustFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&omnislashDustAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->stepX = task->stepX * 192 / 256;
        task->stepY = task->stepY * 192 / 256;
        task->stepZ = task->stepZ * 192 / 256;
        if (omnislashDustAnimation) {
            task->frame++;
            if (task->frame == omnislashDustAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Starts one spark per frame on a target for a number of frames.
 * HOW: The spark stands within the radius of the body along each axis, round the part that
 *      effects are aimed at.
 * Entry: the task slot of the running effect (currentEffectTask); target is the actor, valueC
 *        the number of frames, valueD the size of the sparks.
 * Exit: nothing. */
/* @implements 0x0046D72E ff7 StartOmnislashSparks */
void StartOmnislashSparks(void)
{
    ShownEffectTask *newTask;
    s16 radius;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashSpark)];
        GetActorBonePosition(task->valueE, battleActorStates[task->valueE].centerPart, (PointWork *)((int)newTask + 4));
        radius = battleActorStates[task->valueE].bodyRadius;
        newTask->x += rand() % radius * 2 - radius;
        newTask->y += rand() % radius * 2 - radius;
        newTask->z += rand() % radius * 2 - radius;
        newTask->valueD = task->valueD;
        task->frame++;
        if (task->frame == task->valueC) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark on a target.
 * HOW: Plays the sprite frame by frame, facing the camera, and ends the task after its last
 *      frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046D864 ff7 DrawOmnislashSpark */
void DrawOmnislashSpark(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    omnislashSparkAnimation = GetSecondOfSet(12, omnislashDrawings);
    omnislashSparkTexture = GetSpriteOfSet(12, omnislashDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, 0);
    omnislashSparkFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&omnislashSparkAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && omnislashSparkAnimation) {
        task->frame++;
        if (task->frame == omnislashSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the pillar of light round Cloud at the beginning and throws up dust round
 *      him.
 * HOW: Two round walls are drawn, the outer one wider and turning faster. They grow upwards for
 *      20 frames, dust rises for 48, and from frame 52 on they get darker. The task ends after
 *      60 frames.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046D938 ff7 DrawOmnislashAura */
void DrawOmnislashAura(void)
{
    int turnMatrix[4];
    int matrixShiftX[2];
    int thisMatrixShiftZ[2];
    int curUnused[3];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    omnislashAuraTurnY = task->frame * 128;
    PsxRotMatrix((EffectScratchVector *)omnislashAuraTurn, (PsxTurnMatrix *)turnMatrix);
    omnislashAuraScaleZ = 0x6000;
    omnislashAuraScaleX = omnislashAuraScaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&omnislashAuraScaleX);
    *(int *)((char *)matrixShiftX + 2) = task->x;
    *(int *)((char *)matrixShiftX + 6) = task->y;
    *(int *)((char *)thisMatrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    UpdateGteMatrices();
    DrawOmnislashAuraWall(omnislashAuraLight);
    omnislashAuraTurnY = task->frame * 196;
    PsxRotMatrix((EffectScratchVector *)omnislashAuraTurn, (PsxTurnMatrix *)turnMatrix);
    omnislashAuraScaleZ = 0x7000;
    omnislashAuraScaleX = omnislashAuraScaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&omnislashAuraScaleX);
    *(int *)((char *)matrixShiftX + 2) = task->x;
    *(int *)((char *)matrixShiftX + 6) = task->y;
    *(int *)((char *)thisMatrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    UpdateGteMatrices();
    DrawOmnislashAuraWall(omnislashAuraLight);
    if (battlePaused) {
    } else {
        if (task->frame < 20) {
            omnislashAuraScaleY += (20 - task->frame) * 100;
        }
        if (task->frame < 48) {
            StartOmnislashDust((PointWork *)((int)task + 4), 600, -100, 4);
        }
        if (task->frame >= 52) {
            omnislashAuraLight -= 16;
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one round wall of the aura with the present matrix.
 * HOW: 32 textured faces stand on a circle of radius 100 and are 400 high; the texture runs
 *      once round it. A column of 256 does not fit a byte, so 0 is made 255.
 * Entry: the brightness, 128 being normal.
 * Exit: nothing; the packets are drawn. */
/* @implements 0x0046DB44 ff7 DrawOmnislashAuraWall */
void DrawOmnislashAuraWall(s16 brightness)
{
    int columnKept;
    DrawingList *texture;
    int projectionFlagsKept;
    int oneDepth;
    int grey;
    s16 thePaletteWord;
    PsxTexturedQuad *packet;
    s16 myBottomRight[2];
    s16 bottomRightZ;
    s16 index;
    s16 bottomLeftNow[2];
    s16 bottomLeftZKept;
    s16 topB[2];
    s16 topRightZ;
    s16 topLeft[2];
    s16 topLeftZ;
    s16 theTexturePage;
    int interpolation;

    theTexturePage = 0;
    thePaletteWord = 0x7948;
    grey = brightness | brightness * 256 | brightness << 16;
    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    *(u8 *)((char *)packet + 7) |= 2;
    for (index = 0; index < 32; index++) {
        bottomLeftNow[0] = PsxSin(index * 128) * 100 >> 12;
        topLeft[0] = bottomLeftNow[0];
        bottomLeftZKept = PsxCos(index * 128) * 100 >> 12;
        topLeftZ = bottomLeftZKept;
        myBottomRight[0] = PsxSin((index + 1) * 128) * 100 >> 12;
        topB[0] = myBottomRight[0];
        bottomRightZ = PsxCos((index + 1) * 128) * 100 >> 12;
        topRightZ = bottomRightZ;
        topB[1] = 0xfe70;
        topLeft[1] = topB[1];
        myBottomRight[1] = 0;
        bottomLeftNow[1] = myBottomRight[1];
        oneDepth = PsxRotAverage4Again((QuadCorners *)topLeft, (SmokeEffectTask *)topB, (TrailEdge *)bottomLeftNow, (SmokeEffectTask *)myBottomRight, (int)&interpolation, &projectionFlagsKept);
        if (oneDepth > 0) {
            packet->tag = 0x9000000;
            packet->colour = grey | 0x2e000000;
            packet->u2 = index * 8;
            packet->u0 = packet->u2;
            packet->u1 = index * 8 + 8;
            if (!packet->u1) {
                columnKept = 255;
            } else {
                columnKept = packet->u1;
            }
            packet->u3 = columnKept;
            packet->u1 = columnKept;
            packet->v1 = 128;
            packet->v0 = 128;
            packet->v3 = 255;
            packet->v2 = 255;
            packet->texturePage = theTexturePage;
            packet->palette = thePaletteWord;
            texture = GetSpriteOfSet(15, omnislashDrawings);
            if (texture) {
                SetPrimitiveSprite(11, 1, (int)texture);
            }
            DrawPsxPrimitive((PsxPacket *)packet);
        }
    }
    omnislashPacketPointer = (PsxTexturedPacket *)packet;
}

/* WHAT IT DOES: Draws the ring that spreads at Cloud's feet when he leaps up for the last blow.
 * HOW: The model turns, grows with a quarter of a sine wave to nearly 8 times its size, and is
 *      faded a little in the middle of that time. One puff of dust is started per frame. The
 *      task ends after 16 frames.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046DD6A ff7 DrawOmnislashLeapRing */
void DrawOmnislashLeapRing(void)
{
    int turnMatrix[4];
    int matrixShiftX[2];
    int thisMatrixShiftZ[2];
    int curUnused[3];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    omnislashLeapRingModel = GetDrawingOfSet(8, omnislashDrawings);
    omnislashLeapRingTurnY = task->frame * 128;
    PsxRotMatrix((EffectScratchVector *)omnislashLeapRingTurn, (PsxTurnMatrix *)turnMatrix);
    omnislashLeapRingScaleZ = PsxSin(task->frame * 64) * 0x7f00 >> 12;
    omnislashLeapRingScaleX = omnislashLeapRingScaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&omnislashLeapRingScaleX);
    *(int *)((char *)matrixShiftX + 2) = task->x;
    *(int *)((char *)matrixShiftX + 6) = task->y;
    *(int *)((char *)thisMatrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    omnislashLeapRingFade = PsxSin(task->frame * 128) * 128 >> 12;
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashLeapRingModel, battleOrderingTable + 112, 12, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        StartOmnislashDust((PointWork *)((int)task + 4), 600, -100, 1);
        task->frame++;
        if (task->frame == 16) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring that spreads on the ground below a target that is hit.
 * HOW: The model turns, grows with a quarter of a sine wave to the size it was given, and fades
 *      to black over 16 frames.
 * Entry: the task slot of the running effect (currentEffectTask); valueD is the full size.
 * Exit: nothing. */
/* @implements 0x0046DED5 ff7 DrawOmnislashTargetRing */
void DrawOmnislashTargetRing(void)
{
    int turnMatrix[4];
    int matrixShiftX[2];
    int thisMatrixShiftZ[2];
    int curUnused[3];
    ShownEffectTask *task;
    int viewMatrix[8];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    omnislashTargetRingModel = GetDrawingOfSet(9, omnislashDrawings);
    omnislashTargetRingTurnY = task->frame * 128;
    PsxRotMatrix((EffectScratchVector *)omnislashTargetRingTurn, (PsxTurnMatrix *)turnMatrix);
    omnislashTargetRingScaleZ = PsxSin(task->frame * 64) * task->valueD >> 12;
    omnislashTargetRingScaleX = omnislashTargetRingScaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&omnislashTargetRingScaleX);
    *(int *)((char *)matrixShiftX + 2) = task->x;
    *(int *)((char *)matrixShiftX + 6) = task->y;
    *(int *)((char *)thisMatrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    omnislashTargetRingFade = task->frame * 256;
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashTargetRingModel, battleOrderingTable + 112, 12, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 16) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the glow that Cloud gathers in the air before the last blow.
 * HOW: The glow stands 700 units below a part of his body and 500 in front of or behind it, by
 *      the way he faces. It grows for 10 frames, starts a ray in each of the first 28, and from
 *      frame 32 on grows quickly while it fades. The task ends after 40 frames.
 * Entry: the task slot of the running effect (currentEffectTask); valueD is the size.
 * Exit: nothing. */
/* @implements 0x0046E02A ff7 DrawOmnislashLeapGlow */
void DrawOmnislashLeapGlow(void)
{
    s16 place[2];
    s16 placeZ;
    int thisUnused[8];
    ShownEffectTask *newTaskHeld;
    s16 amount;
    ShownEffectTask *glowHeld;
    int unused[8];

    glowHeld = (ShownEffectTask *)&effectTasks[currentEffectTask];
    omnislashLeapGlowModel = GetDrawingOfSet(6, omnislashDrawings);
    GetActorBonePosition(omnislashActor, battleActorStates[omnislashActor].attachPart6, (PointWork *)place);
    amount = battleActorStates[omnislashActor].turnY;
    placeZ += amount ? -500 : 500;
    place[1] += 700;
    PlaceScaledBillboard((EffectScratchVector *)place, glowHeld->valueD, 200);
    PsxSetFarColour(0, 0, 0);
    omnislashLeapGlowFade = omnislashLeapGlowFadeLevel;
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashLeapGlowModel, battleOrderingTable + 112, 12, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        if (glowHeld->frame < 10) {
            amount = 10 - glowHeld->frame;
            glowHeld->valueD += amount * 20;
        }
        if (glowHeld->frame < 28) {
            newTaskHeld = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawOmnislashLeapRay)];
            newTaskHeld->x = place[0];
            newTaskHeld->y = place[1];
            newTaskHeld->z = placeZ;
            newTaskHeld->valueC = rand() % 0x1000;
            newTaskHeld->valueD = rand() % 0x1000 + 0x2000;
        }
        if (glowHeld->frame >= 32) {
            amount = 40 - glowHeld->frame;
            glowHeld->valueD += amount * 200;
            omnislashLeapGlowFadeLevel += 512;
        }
        glowHeld->frame++;
        if (glowHeld->frame == 40) {
            glowHeld->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ray of the second glow.
 * HOW: The ray lies flat to the screen and turns by 96 each frame. Its width grows and shrinks
 *      again with half a sine wave over 8 frames, and it is brightest in the middle of that
 *      time.
 * Entry: the task slot of the running effect (currentEffectTask); valueC is the turn, valueD
 *        the length.
 * Exit: nothing. */
/* @implements 0x0046E25A ff7 DrawOmnislashLeapRay */
void DrawOmnislashLeapRay(void)
{
    int projectionFlagsKept;
    int turnMatrix[4];
    int myMatrixShift[4];
    ShownEffectTask *task;
    int unused[8];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    omnislashLeapRayModel = GetDrawingOfSet(10, omnislashDrawings);
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)task + 4), (EffectScratchWork *)((char *)myMatrixShift + 2), &projectionFlagsKept);
    omnislashLeapRayRoll = task->valueC;
    PsxRotMatrixYXZ((EffectScratchVector *)omnislashLeapRayTurn, (PsxMatrix *)turnMatrix);
    omnislashLeapRayScaleX = PsxSin(task->frame * 256) * 0x7f00 >> 12;
    omnislashLeapRayScaleY = task->valueD;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&omnislashLeapRayScaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    PsxSetFarColour(0, 0, 0);
    omnislashLeapRayFade = 0x1000 - (PsxSin(task->frame * 256) << 12 >> 12);
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashLeapRayModel, battleOrderingTable + 112, 12, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        task->valueC += 96;
        task->frame++;
        if (task->frame == 8) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Flashes the whole screen white near the end of Omnislash.
 * HOW: The brightness follows half a sine wave over 20 frames and is held at 255.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046E3D1 ff7 FlashOmnislashScreen */
void FlashOmnislashScreen(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(omnislashFlashLight, omnislashFlashLight, omnislashFlashLight);
    if (battlePaused) {
    } else {
        omnislashFlashLight = PsxSin(task->frame * 102) * 384 >> 12;
        omnislashFlashLight = omnislashFlashLight > 255 ? 255 : omnislashFlashLight;
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Empties the list of the 200 streaks of the leap and starts the task that draws
 *      them.
 * HOW: Only the state and the frame of each entry are set to 0.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x0046E490 ff7 StartOmnislashStreaks */
void StartOmnislashStreaks(void)
{
    s16 index;
    OmnislashStreakSlot *slot;

    slot = (OmnislashStreakSlot *)omnislashStreaks;
    for (index = 0; index < 200; index++) {
        slot->frame = 0;
        slot->state = 0;
        slot += 8;
    }
    StartEffectTask((int)RunOmnislashStreaks);
}

/* WHAT IT DOES: Draws every streak of the list that is in use and frees those that are done.
 * HOW: Goes through the 200 entries each frame, also while the battle is paused. The task ends
 *      when the whole effect is over.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x0046E4EA ff7 RunOmnislashStreaks */
void RunOmnislashStreaks(void)
{
    OmnislashStreakSlot *streak;
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    streak = (OmnislashStreakSlot *)omnislashStreaks;
    for (omnislashStreakIndex = 0; omnislashStreakIndex < 200; omnislashStreakIndex++) {
        if (streak->state == 1) {
            DrawOmnislashRushStreak();
            if (streak->state == -1) {
                streak->frame = 0;
                streak->state = 0;
            }
        }
        streak += 8;
    }
    if (omnislashOver == 1) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Draws one streak of the leap and moves it on.
 * HOW: The model points along its movement and is turned to its place on the circle, stretched
 *      to the length it was given. It lasts 12 frames.
 * Entry: the number of the streak in omnislashStreakIndex.
 * Exit: nothing; the state is -1 when the streak is done. */
/* @implements 0x0046E584 ff7 DrawOmnislashRushStreak */
void DrawOmnislashRushStreak(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int turnMatrix[4];
    int ownMatrixShiftX[2];
    int matrixShiftZ[2];
    OmnislashStreak *streak;
    int directionMatrix[8];

    streak = (OmnislashStreak *)(omnislashStreakIndex * 32 + (int)omnislashStreaks);
    omnislashRushStreakModel = GetDrawingOfSet(11, omnislashDrawings);
    BuildDirectionMatrix((PsxMatrix *)((int)streak + 12), (PsxMatrix *)directionMatrix);
    ownTurn[0] = 0xfc00;
    ownTurn[1] = streak->angle + 0x400;
    myTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)ownTurn, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)directionMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    omnislashRushScaleY = streak->length;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&omnislashRushScaleX);
    *(int *)((char *)ownMatrixShiftX + 2) = streak->x;
    *(int *)((char *)ownMatrixShiftX + 6) = streak->y;
    *(int *)((char *)matrixShiftZ + 2) = streak->z;
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    PsxSetFarColour(0, 0, 0);
    omnislashPacketPointer = DrawEffectModel((ModelDrawRequest *)&omnislashRushStreakModel, battleOrderingTable + 0x4070, 1, omnislashPacketPointer);
    if (battlePaused) {
    } else {
        streak->y += streak->stepY;
        streak->z += streak->stepZ;
        streak->frame++;
        if (streak->frame == 12) {
            streak->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Takes a free entry of the list of streaks.
 * HOW: Looks for the first entry with state 0 and sets it to 1. When all 200 are in use it
 *      plays a sound and gives entry 0, which is still in use.
 * Entry: none.
 * Exit: the number of the entry. */
/* @implements 0x0046E6F0 ff7 TakeOmnislashStreak */
s16 TakeOmnislashStreak(void)
{
    s16 index;
    s16 *slot;

    slot = (s16 *)omnislashStreaks;
    for (index = 0; index < 200; index++) {
        if (!*slot) {
            *slot = 1;
            return index;
        }
        slot += 16;
    }
    index = 0;
    PlayBattleSoundAtActor(6, -1, 64);
    return index;
}
