#include "game.h"

/* WHAT IT DOES: Loads the drawings of the wave cannon: 11 models and 4 sprites from the folder
 *      SPECIAL/HADOHO.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004DF860 ff7 LoadWaveCannonDrawings */
void LoadWaveCannonDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !waveCannonDrawings) {
        fileCount = 15;
        files = waveCannonFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/HADOHO", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&waveCannonDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the wave cannon, an attack of an enemy: a ball of energy with a beam
 *      behind it tears along the ground through all targets.
 * HOW: Sets the brightness of beam and ball and the colour of the screen to their first values,
 *      loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004DF8F0 ff7 PlayWaveCannon */
void PlayWaveCannon(int targetMask, int attacker)
{
    waveCannonBeamBrightness = 8;
    waveCannonBallBrightness = 8;
    waveCannonGlow = 0;
    LoadWaveCannonDrawings();
    StartWaveCannon(targetMask, attacker);
}

/* WHAT IT DOES: Remembers the targets, aims the wave cannon and starts its task.
 * HOW: One task serves all targets. The aim is the middle of their aim points; the turn to it
 *      goes to the aiming matrix, and the task gets a step of 600 in that direction. The stage
 *      fades to black in 16 frames.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004DF925 ff7 StartWaveCannon */
void StartWaveCannon(int targetMask, int attacker)
{
    int alongX;
    int alongYUsed;
    int oneAlongZ;
    int curUnused;
    MovingEffectTask *task;
    s16 toTarget[2];
    s16 toTargetZ;

    waveCannonTargets = targetMask;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunWaveCannon)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)task + 4));
    GetTargetsAimCentre(targetMask, (MovingEffectTask *)&waveCannonAimX);
    toTarget[0] = waveCannonAimX - task->x;
    alongX = toTarget[0];
    toTarget[1] = waveCannonAimY - task->y;
    alongYUsed = toTarget[1];
    toTargetZ = waveCannonAimZ - task->z;
    oneAlongZ = toTargetZ;
    BuildDirectionMatrix((PsxMatrix *)toTarget, (PsxMatrix *)waveCannonAimMatrix);
    PsxVectorNormal((EffectScratchWork *)&alongX, (EffectScratchWork *)&alongX);
    task->stepX = alongX * 600 >> 12;
    task->stepY = alongYUsed * 600 >> 12;
    task->stepZ = oneAlongZ * 600 >> 12;
    task->otherActor = attacker;
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 16);
}

/* WHAT IT DOES: Runs the wave cannon frame by frame.
 * HOW: Frame 0 gathers power at the attacker with a flash and a light. Frame 20 fires: beam,
 *      ball and a glow over the screen; from then on the camera jumps up and down. In frames 37
 *      to 43 an explosion a frame flies off in a random direction at every target. Frame 40
 *      tells the battle of the hits. The stage gets light from frame 54 on; the task ends at
 *      75.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DFA6D ff7 RunWaveCannon */
void RunWaveCannon(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int projectionFlagsKept;
    s16 way[2];
    s16 theWayZ;
    int matrix[4];
    int matrixPlace[2];
    int curShiftZ[2];
    MovingEffectTask *newTaskHeld;
    int thisUnused;
    s16 slot;
    int unused;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveCannonFlash)];
            newTaskHeld->x = oneTask->x;
            newTaskHeld->y = oneTask->y;
            newTaskHeld->z = oneTask->z;
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveCannonChargeLight)];
            newTaskHeld->x = oneTask->x;
            newTaskHeld->y = oneTask->y;
            newTaskHeld->z = oneTask->z;
            PlayBattleSoundAtActor(372, oneTask->otherActor, 64);
        }
        if (oneTask->frame == 20) {
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveCannonBeam)];
            newTaskHeld->x = oneTask->x;
            newTaskHeld->y = oneTask->y;
            newTaskHeld->z = oneTask->z;
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveCannonBall)];
            newTaskHeld->x = oneTask->x;
            newTaskHeld->y = oneTask->y;
            newTaskHeld->z = oneTask->z;
            newTaskHeld->stepX = oneTask->stepX;
            newTaskHeld->stepY = oneTask->stepY;
            newTaskHeld->stepZ = oneTask->stepZ;
            PlayBattleSoundAtActor(374, oneTask->otherActor, 64);
        }
        if (oneTask->frame == 20) {
            StartEffectTask((int)RunWaveCannonScreenGlow);
        }
        if (oneTask->frame == 54) {
            FadeStageBrightness(0, 16);
        }
        if (oneTask->frame > 36 && oneTask->frame < 44) {
            for (slot = 0; slot < 10; slot++) {
                if (waveCannonTargets & 1 << slot) {
                    newTaskHeld = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawWaveCannonExplosion)];
                    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)newTaskHeld + 4));
                    way[1] = 80;
                    theWayZ = 0;
                    way[0] = theWayZ;
                    ownTurn[0] = rand() % 0x1000;
                    myTurnZ = rand() % 0x1000;
                    ownTurn[1] = 0;
                    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)matrix);
                    *(int *)((char *)curShiftZ + 2) = 0;
                    *(int *)((char *)matrixPlace + 6) = *(int *)((char *)curShiftZ + 2);
                    *(int *)((char *)matrixPlace + 2) = *(int *)((char *)matrixPlace + 6);
                    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
                    PsxSetTransMatrix((PsxMatrixNode *)matrix);
                    PsxRotTransSV((EffectScratchVector *)way, (EffectScratchVector *)((int)newTaskHeld + 12), &projectionFlagsKept);
                }
            }
        }
        if (oneTask->frame == 40) {
            for (slot = 0; slot < 10; slot++) {
                if (waveCannonTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        if (oneTask->frame > 20) {
            cameraTargetY += 16 - oneTask->frame % 2 * 32;
        }
        oneTask->frame++;
        if (oneTask->frame == 75) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets the whole screen glow orange while the wave cannon fires.
 * HOW: Adds red and half as much green to the screen. The glow gets stronger by 15 a frame for
 *      16 frames, stays, gets weaker again from frame 35 on and ends at 50.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DFE56 ff7 RunWaveCannonScreenGlow */
void RunWaveCannonScreenGlow(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(waveCannonGlow, waveCannonGlow >> 1, 0);
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            waveCannonGlow += 15;
        }
        if (task->frame > 34) {
            waveCannonGlow -= 15;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash at the attacker while the power gathers.
 * HOW: Turned with the aiming matrix. Grows by 1500 a frame and fades over its 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004DFEFB ff7 DrawWaveCannonFlash */
void DrawWaveCannonFlash(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    waveCannonFlashModel = GetDrawingOfSet(6, waveCannonDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)waveCannonFlashTurn, (PsxMatrix *)thisMatrix);
    PsxMulMatrix0((PsxMatrix *)waveCannonAimMatrix, (PsxMatrix *)thisMatrix, (PsxTurnMatrix *)thisMatrix);
    scaleZ = task->frame * 0x5dc;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    waveCannonFlashFade = task->frame * 256;
    waveCannonPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveCannonFlashModel, battleOrderingTable + 112, 12, waveCannonPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws an explosion of the wave cannon at a target.
 * HOW: Runs as a draw task, flies on by 80 a frame and ends after the last frame of the sprite.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x004E0041 ff7 DrawWaveCannonExplosion */
void DrawWaveCannonExplosion(void)
{
    SmokeEffectTask *task;

    task = (SmokeEffectTask *)&drawTasks[currentDrawTask];
    waveCannonExplosionAnimation = GetSecondOfSet(14, waveCannonDrawings);
    waveCannonExplosionTexture = GetSpriteOfSet(14, waveCannonDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    waveCannonExplosionFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveCannonExplosionAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (waveCannonExplosionAnimation) {
            task->frame++;
            if (task->frame >= waveCannonExplosionAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the light where the power gathers.
 * HOW: Its size swells and sinks with half a sine wave; it flickers between two pictures. Ends
 *      after as many frames as the sprite has.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004E0151 ff7 DrawWaveCannonChargeLight */
void DrawWaveCannonChargeLight(void)
{
    s16 swell;
    EffectTask *light;

    light = &effectTasks[currentEffectTask];
    waveCannonChargeLightAnimation = GetSecondOfSet(11, waveCannonDrawings);
    waveCannonChargeLightTexture = GetSpriteOfSet(11, waveCannonDrawings);
    swell = PsxSin(light->frame * 51) * 128 >> 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)light + 4), swell * 128 + 0x1000, 0);
    waveCannonChargeLightFrame = light->frame % 2;
    waveCannonPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveCannonChargeLightAnimation, battleOrderingTable + 112, 12, waveCannonPacketPointer);
    if (!battlePaused && waveCannonChargeLightAnimation) {
        light->frame++;
        if (light->frame >= waveCannonChargeLightAnimation->kind->frameCount) {
            light->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the beam that follows the ball of the wave cannon.
 * HOW: Two models turned with the aiming matrix. Gets longer by 900 a frame and thinner by 300.
 *      Fades from frame 13 on and ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004E0255 ff7 DrawWaveCannonBeam */
void DrawWaveCannonBeam(void)
{
    int matrix[4];
    int matrixPlace[2];
    int shiftZ[2];
    EffectTask *beam;
    int ownViewMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    beam = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)waveCannonBeamTurn, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)waveCannonAimMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    curScaleZ = 0x4000 - beam->frame * 300;
    scale = curScaleZ;
    scaleY = beam->frame * 900;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)matrixPlace + 2) = beam->x;
    *(int *)((char *)matrixPlace + 6) = beam->y;
    *(int *)((char *)shiftZ + 2) = beam->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    PsxSetFarColour(0, 0, 0);
    waveCannonBeamFade = 0x1000 - waveCannonBeamBrightness * 256;
    waveCannonBeamModel = GetDrawingOfSet(0, waveCannonDrawings);
    waveCannonPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveCannonBeamModel, battleOrderingTable + 112, 12, waveCannonPacketPointer);
    waveCannonBeamModel = GetDrawingOfSet(5, waveCannonDrawings);
    waveCannonPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveCannonBeamModel, battleOrderingTable + 112, 12, waveCannonPacketPointer);
    if (battlePaused) {
    } else {
        if (beam->frame > 12) {
            waveCannonBeamBrightness--;
        }
        beam->frame++;
        if (beam->frame == 20) {
            beam->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the ball of the wave cannon and tears up the ground on its way.
 * HOW: Three models and a light that flickers. Moves on by 600 a frame and leaves a ring behind
 *      every other frame. As long as it is over the ground it throws up a fragment each frame
 *      and a rock every third. Fades from frame 13 on and ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004E0408 ff7 DrawWaveCannonBall */
void DrawWaveCannonBall(void)
{
    int ownUnused;
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    MovingEffectTask *curPiece;
    MovingEffectTask *task;
    int viewMatrix[8];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    waveCannonBallLightAnimation = GetSecondOfSet(11, waveCannonDrawings);
    waveCannonBallLightTexture = GetSpriteOfSet(11, waveCannonDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)waveCannonBallTurn, (PsxMatrix *)thisMatrix);
    PsxMulMatrix0((PsxMatrix *)waveCannonAimMatrix, (PsxMatrix *)thisMatrix, (PsxTurnMatrix *)thisMatrix);
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)waveCannonBallScale);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    waveCannonBallFade = waveCannonBallBrightness * 16;
    waveCannonBallModel = GetDrawingOfSet(2, waveCannonDrawings);
    waveCannonPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveCannonBallModel, battleOrderingTable + 112, 12, waveCannonPacketPointer);
    waveCannonBallModel = GetDrawingOfSet(3, waveCannonDrawings);
    waveCannonPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveCannonBallModel, battleOrderingTable + 112, 12, waveCannonPacketPointer);
    waveCannonBallModel = GetDrawingOfSet(4, waveCannonDrawings);
    waveCannonPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveCannonBallModel, battleOrderingTable + 112, 12, waveCannonPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    waveCannonBallLightBlue = waveCannonBallBrightness * 20;
    waveCannonBallLightGreen = waveCannonBallLightBlue;
    waveCannonBallLightRed = waveCannonBallLightGreen;
    waveCannonBallLightFrame = task->frame % 2;
    waveCannonPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveCannonBallLightAnimation, battleOrderingTable + 112, 12, waveCannonPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (!(task->frame % 2)) {
            curPiece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveCannonTrailRing)];
            curPiece->x = task->x;
            curPiece->y = task->y;
            curPiece->z = task->z;
        }
        if (task->y < 0) {
            curPiece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveCannonFragment)];
            curPiece->x = task->x;
            curPiece->z = task->z;
            curPiece->y = 0;
            waveCannonFragmentAngle = rand() % 0x1000;
            curPiece->stepX = PsxCos(waveCannonFragmentAngle) * 120 >> 12;
            curPiece->stepZ = PsxSin(waveCannonFragmentAngle) * 120 >> 12;
            curPiece->stepY = -rand() % 300 - 50;
            curPiece->stepC = rand() % 7;
            if (!(task->frame % 3)) {
                curPiece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawWaveCannonRock)];
                curPiece->x = task->x + rand() % 0xfa0 + (-0x7d0);
                curPiece->z = task->z + rand() % 0xfa0 + (-0x7d0);
                curPiece->y = 0;
                curPiece->stepC = rand() % 4;
            }
        }
        if (task->frame > 12) {
            waveCannonBallBrightness--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one fragment that the wave cannon tears out of the ground.
 * HOW: It faces the camera, spins by 512 a frame, is pulled down by 20 a frame and jumps up
 *      again from the ground. stepC picks its picture. Fades from frame 13 on and ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004E0863 ff7 DrawWaveCannonFragment */
void DrawWaveCannonFragment(void)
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
    waveCannonFragmentAnimation = GetSecondOfSet(13, waveCannonDrawings);
    waveCannonFragmentTexture = GetSpriteOfSet(13, waveCannonDrawings);
    for (index = 0; index < 3; index++) {
        *(s16 *)((char *)&matrixRowC + index * 2) = 0;
        myMatrixRowA[index + 1] = 0;
        *(s16 *)((char *)&thisMatrix + index * 2) = 0;
    }
    ownLevel = oneTask->frame < 12 ? 8 : 20 - oneTask->frame;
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
    waveCannonFragmentFrame = oneTask->stepC;
    waveCannonFragmentCode = ownLevel - 8 ? 46 : 44;
    waveCannonFragmentBlue = ownLevel * 16;
    waveCannonFragmentGreen = waveCannonFragmentBlue;
    waveCannonFragmentRed = waveCannonFragmentGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&waveCannonFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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

/* WHAT IT DOES: Moves and draws a rock that the wave cannon tears out of the ground.
 * HOW: stepC picks one of four models. It rises by 200 a frame, spins by 256 and gets darker by
 *      6. Ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004E0ADD ff7 DrawWaveCannonRock */
void DrawWaveCannonRock(void)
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
    models = 7;
    modelB = 8;
    thisThirdRock = 9;
    fourthRock = 10;
    theTurn[1] = 0;
    theTurn[0] = theTurn[1];
    spin = taskNow->valueC;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)waveCannonRockScale);
    *(int *)((char *)theShiftXY + 2) = taskNow->x;
    *(int *)((char *)theShiftXY + 6) = taskNow->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    waveCannonRockFade = 128 - taskNow->frame * 6;
    waveCannonRockModel = GetDrawingOfSet(*(int *)((char *)&models + taskNow->stepC * 4), waveCannonDrawings);
    waveCannonPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveCannonRockModel, battleOrderingTable + 112, 12, waveCannonPacketPointer);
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

/* WHAT IT DOES: Draws a ring that the ball of the wave cannon leaves behind.
 * HOW: Shows from frame 3 on, turned with the aiming matrix. Shrinks by 400 a frame and fades.
 *      Ends at 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004E0C50 ff7 DrawWaveCannonTrailRing */
void DrawWaveCannonTrailRing(void)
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
    waveCannonTrailRingModel = GetDrawingOfSet(5, waveCannonDrawings);
    if (task->frame > 2) {
        PsxRotMatrixYXZ((EffectScratchVector *)waveCannonTrailRingTurn, (PsxMatrix *)ringMatrix);
        PsxMulMatrix0((PsxMatrix *)waveCannonAimMatrix, (PsxMatrix *)ringMatrix, (PsxTurnMatrix *)ringMatrix);
        scaleZ = 0x4000 - task->frame * 400;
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
        waveCannonTrailRingFade = task->frame * 200;
        waveCannonPacketPointer = DrawEffectModel((ModelDrawRequest *)&waveCannonTrailRingModel, battleOrderingTable + 112, 12, waveCannonPacketPointer);
    }
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}
