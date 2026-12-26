#include "game.h"

/* WHAT IT DOES: Loads the drawings of the blaster: 23 models and sprites from the folder
 *      SPECIAL/B_2.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x005560A0 ff7 LoadBlasterDrawings */
void LoadBlasterDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !blasterDrawings) {
        fileCount = 23;
        files = blasterFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("SPECIAL/B_2", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&blasterDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the blaster, an attack of an enemy: power gathers at the attacker, a
 *      shot with a beam of fire flies to the target and explodes there.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00556130 ff7 PlayBlaster */
void PlayBlaster(int targetMask, int attacker)
{
    LoadBlasterDrawings();
    StartBlaster(targetMask, attacker);
}

/* WHAT IT DOES: Starts the task of every target and the sound of the blaster.
 * HOW: The targets follow each other with a pause of 4.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x0055614A ff7 StartBlaster */
void StartBlaster(int targetMask, int attacker)
{
    ForEachTarget(targetMask, attacker, 4, (int)StartBlasterOnTarget);
    PlayBattleSoundAtActor(120, attacker, 64);
}

/* WHAT IT DOES: Starts the task of the blaster for one target and aims it.
 * HOW: The task keeps the place where the shot leaves the attacker and, where other tasks hold
 *      their movement, the middle of the target. The turn from one to the other goes to the
 *      aiming matrix, which all targets share.
 * Entry: the target and the acting actor.
 * Exit: nothing. */
/* @implements 0x00556177 ff7 StartBlasterOnTarget */
void StartBlasterOnTarget(int targetArg, int attacker)
{
    s16 thisDirection[2];
    s16 offsetZ;
    MovingEffectTask *task;
    int unused;

    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBlaster)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    thisDirection[0] = task->stepX - task->x;
    thisDirection[1] = task->stepY - task->y;
    offsetZ = task->stepZ - task->z;
    BuildDirectionMatrix((PsxMatrix *)thisDirection, (PsxMatrix *)blasterAimMatrix);
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the blaster on one target frame by frame.
 * HOW: Frame 0 starts the ball of gathering power, frames 0, 4 and 8 a ring that closes in on
 *      it. Frame 30 fires: beam, shot, a flash at the attacker and a white screen. Frame 36
 *      starts the fireball at the target and turns the stage dark red. Flames circle outwards
 *      in frames 51 to 65, frame 67 shows a flash of light. In frame 72 the battle is told of
 *      the hit and four large explosions follow. The task ends at 80 and the stage gets light
 *      again.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055623C ff7 RunBlaster */
void RunBlaster(void)
{
    int notUsed;
    s16 offsetX;
    s16 circleZ;
    MovingEffectTask *piece;
    int unusedNow;
    s16 ownCount;
    s16 distance;
    MovingEffectTask *taskNow;
    s16 aimOffset[2];
    s16 toTargetZ;
    int unusedKept[2];

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (taskNow->frame >= 0 && (taskNow->frame <= 10 && !(taskNow->frame % 4))) {
        piece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlasterRing)];
        piece->x = taskNow->x;
        piece->y = taskNow->y;
        piece->z = taskNow->z;
    }
    if (!taskNow->frame) {
        piece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlasterCharge)];
        piece->x = taskNow->x;
        piece->y = taskNow->y;
        piece->z = taskNow->z;
        piece->valueD = 0;
    }
    if (taskNow->frame == 30) {
        piece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlasterBeam)];
        piece->x = taskNow->x;
        piece->y = taskNow->y;
        piece->z = taskNow->z;
        aimOffset[0] = taskNow->stepX - piece->x;
        aimOffset[1] = taskNow->stepY - piece->y;
        toTargetZ = taskNow->stepZ - piece->z;
        distance = PsxSquareRoot0(aimOffset[0] * aimOffset[0] + aimOffset[1] * aimOffset[1] + toTargetZ * toTargetZ);
        piece->valueD = distance * 0x1200 / 0xbb8;
        piece->stepD = 0;
        piece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlasterShot)];
        piece->x = taskNow->x;
        piece->y = taskNow->y;
        piece->z = taskNow->z;
        piece->valueD = distance;
        piece->stepD = 0;
        piece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlasterMuzzleFlash)];
        piece->x = taskNow->x;
        piece->y = taskNow->y;
        piece->z = taskNow->z;
        battlePacketPointer = AddScreenColour(128, 128, 128);
    }
    if (taskNow->frame == 36) {
        piece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlasterFireball)];
        piece->x = taskNow->stepX;
        piece->y = taskNow->stepY;
        piece->z = taskNow->stepZ;
        stageColourGreen = 0;
        stageColourBlue = stageColourGreen;
        stageColourRed = 32;
        FadeStageBrightness(0x1000, 10);
    }
    if (taskNow->frame > 50 && taskNow->frame < 66) {
        for (ownCount = 0; ownCount < 2; ownCount++) {
            piece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlasterExplosion)];
            blasterFlameAngle = taskNow->frame * 512;
            offsetX = PsxSin(blasterFlameAngle) * 800 >> 12;
            circleZ = PsxCos(blasterFlameAngle) * 800 >> 12;
            piece->x = taskNow->stepX + offsetX;
            piece->y = taskNow->stepY + rand() % 800;
            piece->z = taskNow->stepZ + circleZ;
            piece->stepX = offsetX >> 2;
            piece->stepZ = circleZ >> 2;
            piece->stepC = 0;
        }
    }
    if (taskNow->frame == 67) {
        piece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlasterFlash)];
        piece->x = taskNow->stepX;
        piece->y = taskNow->stepY;
        piece->z = taskNow->stepZ;
    }
    if (taskNow->frame == 72) {
        ShowTargetHit(taskNow->target);
        for (ownCount = 0; ownCount < 4; ownCount++) {
            piece = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBlasterExplosion)];
            piece->x = taskNow->stepX;
            piece->y = taskNow->stepY;
            piece->z = taskNow->stepZ;
            piece->x += rand() % 0x4b0 - 600;
            piece->y += rand() % 0x4b0 - 600;
            piece->z += rand() % 0x4b0 - 600;
            piece->stepC = 1;
        }
        PlayBattleSoundAtActor(250, taskNow->target, 64);
    }
    taskNow->frame++;
    if (taskNow->frame == 80) {
        FadeStageBrightness(0, 10);
        taskNow->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws a flame or an explosion at the target.
 * HOW: stepC 0 is a flame that moves outwards and up by 100 a frame, 1 the larger explosion
 *      that stays. Plays the sprite frame by frame and ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00556805 ff7 DrawBlasterExplosion */
void DrawBlasterExplosion(void)
{
    int drawings;
    int explosionPicture;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    drawings = 21;
    explosionPicture = 22;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), oneTask->stepC ? 0x5000 : 0x4000, 0);
    blasterExplosionFrame = oneTask->frame;
    blasterExplosionAnimation = GetSecondOfSet(*(int *)((char *)&drawings + oneTask->stepC * 4), blasterDrawings);
    blasterExplosionTexture = GetSpriteOfSet(*(int *)((char *)&drawings + oneTask->stepC * 4), blasterDrawings);
    blasterPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&blasterExplosionAnimation, battleOrderingTable + 112, 12, blasterPacketPointer);
    if (!battlePaused) {
        if (!oneTask->stepC) {
            oneTask->x += oneTask->stepX;
            oneTask->z += oneTask->stepZ;
            oneTask->y -= 100;
        }
        if (blasterExplosionAnimation) {
            oneTask->frame++;
            if (oneTask->frame >= blasterExplosionAnimation->kind->frameCount) {
                oneTask->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws a ring that closes in on the gathering power.
 * HOW: Shrinks from four times its size by 800 a frame and gets brighter by 6. Ends after 20
 *      frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00556953 ff7 DrawBlasterRing */
void DrawBlasterRing(void)
{
    int ringMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    int curUnused[4];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    blasterRingModel = GetDrawingOfSet(0, blasterDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)blasterRingTurn, (PsxMatrix *)ringMatrix);
    blasterRingScaleZ = 0x4000 - task->frame * 800;
    blasterRingScaleY = blasterRingScaleZ;
    blasterRingScaleX = blasterRingScaleY;
    PsxScaleMatrix((PsxMatrix *)ringMatrix, (ScaleWork *)&blasterRingScaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftZBuffer + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)ringMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    blasterRingFade = task->frame * 6;
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterRingModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of power that gathers at the attacker before the shot.
 * HOW: A still inner model and an outer one that tumbles, both of the size in valueD, which
 *      grows by 500 a frame until frame 22 and then shrinks. A light over it is asked for as
 *      well, but nothing gives its request the frames of the sprite, so it is not seen. The
 *      brightness goes up nine steps and down seven and is never set back, so later uses start
 *      brighter. Ends at 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00556A8B ff7 DrawBlasterCharge */
void DrawBlasterCharge(void)
{
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int matrixPlace[2];
    int curShiftZ[2];
    int unused[4];
    ShownEffectTask *taskNow;
    int curViewMatrix[8];

    taskNow = (ShownEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    blasterChargeScaleZ = taskNow->valueD;
    blasterChargeScaleY = blasterChargeScaleZ;
    blasterChargeScaleX = blasterChargeScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&blasterChargeScaleX);
    *(int *)((char *)matrixPlace + 2) = taskNow->x;
    *(int *)((char *)matrixPlace + 6) = taskNow->y;
    *(int *)((char *)curShiftZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    blasterChargeFade = 0x1000 - blasterChargeBrightness * 512;
    blasterChargeModel = GetDrawingOfSet(2, blasterDrawings);
    PsxSetFarColour(0, 0, 0);
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterChargeModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    theTurn[0] = taskNow->frame * 256;
    theTurn[1] = taskNow->frame * 512;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    blasterChargeScaleZ = taskNow->valueD;
    blasterChargeScaleY = blasterChargeScaleZ;
    blasterChargeScaleX = blasterChargeScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&blasterChargeScaleX);
    *(int *)((char *)matrixPlace + 2) = taskNow->x;
    *(int *)((char *)matrixPlace + 6) = taskNow->y;
    *(int *)((char *)curShiftZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    blasterChargeModel = GetDrawingOfSet(3, blasterDrawings);
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterChargeModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)taskNow + 4), 0x2000, 0);
    blasterChargeLightBlue = blasterChargeBrightness * 16;
    blasterChargeLightGreen = blasterChargeLightBlue;
    blasterChargeLightRed = blasterChargeLightGreen;
    blasterChargeLightFrame = taskNow->frame % 2;
    blasterPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)blasterChargeLightAnimation, battleOrderingTable + 112, 12, blasterPacketPointer);
    if (battlePaused) {
    } else {
        if (taskNow->frame <= 8) {
            blasterChargeBrightness++;
        }
        if (taskNow->frame > 22) {
            blasterChargeBrightness--;
            taskNow->valueD -= 0x514;
        } else {
            taskNow->valueD += 500;
        }
        taskNow->frame++;
        if (taskNow->frame == 30) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Shows one flash of light at the target.
 * HOW: Two models of light are drawn in frame 2 only; frame 3 brightens the whole screen and
 *      ends the task.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00556DA5 ff7 DrawBlasterFlash */
void DrawBlasterFlash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 2) {
            PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
            PsxSetFarColour(0, 0, 0);
            blasterFlashModel = GetDrawingOfSet(18, blasterDrawings);
            blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterFlashModel, battleOrderingTable + 112, 12, blasterPacketPointer);
            blasterFlashModel = GetDrawingOfSet(19, blasterDrawings);
            blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterFlashModel, battleOrderingTable + 112, 12, blasterPacketPointer);
        }
        if (task->frame == 3) {
            battlePacketPointer = AddScreenColour(128, 128, 128);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the beam of fire from the attacker to the target.
 * HOW: Turned with the aiming matrix. It gets its full length in 6 frames and gets thinner
 *      meanwhile. The same model is drawn twice, once wide and once narrow. Fades from frame 7
 *      on and ends at 10. The brightness is never set back, so later uses are darker.
 * Entry: none; reads the running effect task; valueD is the length.
 * Exit: nothing. */
/* @implements 0x00556EBA ff7 DrawBlasterBeam */
void DrawBlasterBeam(void)
{
    s16 reach;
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
    blasterBeamModel = GetDrawingOfSet(9, blasterDrawings);
    reach = beam->frame < 6 ? beam->frame : 6;
    PsxRotMatrixYXZ((EffectScratchVector *)blasterBeamTurn, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)blasterAimMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    curScaleZ = 0x4000 - reach * 0x400;
    scale = curScaleZ;
    scaleY = beam->valueD * reach / 6;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)matrixPlace + 2) = beam->x;
    *(int *)((char *)matrixPlace + 6) = beam->y;
    *(int *)((char *)shiftZ + 2) = beam->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    PsxSetFarColour(0, 0, 0);
    blasterBeamFade = 0x1000 - blasterBeamBrightness * 128;
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterBeamModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    PsxRotMatrixYXZ((EffectScratchVector *)blasterBeamTurn, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)blasterAimMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    curScaleZ = 0x2000 - reach * 512;
    scale = curScaleZ;
    scaleY = beam->valueD * reach / 6;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scale);
    *(int *)((char *)matrixPlace + 2) = beam->x;
    *(int *)((char *)matrixPlace + 6) = beam->y;
    *(int *)((char *)shiftZ + 2) = beam->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)ownViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownViewMatrix);
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterBeamModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    if (battlePaused) {
    } else {
        if (beam->frame > 6) {
            blasterBeamBrightness -= 2;
        }
        beam->frame++;
        if (beam->frame == 10) {
            beam->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the shot of the blaster.
 * HOW: The shot goes the distance to the target in 6 frames along the aiming matrix. It is made
 *      of three models; a light over it is asked for as well, but nothing gives its request the
 *      frames of the sprite, so it is not seen. It leaves a ring behind in each of the first
 *      five frames. Fades from frame 7 on and ends at 10. The brightness is never set back, so
 *      later uses are darker.
 * Entry: none; reads the running effect task; valueD is the distance.
 * Exit: nothing. */
/* @implements 0x00557135 ff7 DrawBlasterShot */
void DrawBlasterShot(void)
{
    int projectionFlagsKept;
    s16 step;
    int thisMatrix[4];
    int shiftXY[2];
    int shiftZBuffer[2];
    EffectTask *ringHeld;
    ShownEffectTask *task;
    int viewMatrix[8];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    step = task->frame < 6 ? task->frame : 6;
    blasterShotX = 0;
    blasterShotY = 0;
    blasterShotZ = task->valueD * step / 6;
    blasterAimPlaceX = task->x;
    blasterAimPlaceY = task->y;
    blasterAimPlaceZ = task->z;
    PsxSetRotMatrix((PsxTurnMatrix *)blasterAimMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)blasterAimMatrix);
    PsxRotTransSV((EffectScratchVector *)&blasterShotX, (EffectScratchVector *)&blasterShotX, &projectionFlagsKept);
    PsxRotMatrixYXZ((EffectScratchVector *)blasterShotTurn, (PsxMatrix *)thisMatrix);
    PsxMulMatrix0((PsxMatrix *)blasterAimMatrix, (PsxMatrix *)thisMatrix, (PsxTurnMatrix *)thisMatrix);
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)blasterShotScale);
    *(int *)((char *)shiftXY + 2) = blasterShotX;
    *(int *)((char *)shiftXY + 6) = blasterShotY;
    *(int *)((char *)shiftZBuffer + 2) = blasterShotZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    blasterShotFade = 0x1000 - blasterShotBrightness * 512;
    PsxSetFarColour(0, 0, 0);
    blasterShotModel = GetDrawingOfSet(4, blasterDrawings);
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterShotModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    blasterShotModel = GetDrawingOfSet(5, blasterDrawings);
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterShotModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    blasterShotModel = GetDrawingOfSet(6, blasterDrawings);
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterShotModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)&blasterShotX, 0x3000, 0);
    blasterShotLightBlue = blasterShotBrightness * 20;
    blasterShotLightGreen = blasterShotLightBlue;
    blasterShotLightRed = blasterShotLightGreen;
    blasterShotLightFrame = task->frame % 2;
    blasterPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)blasterShotLightAnimation, battleOrderingTable + 112, 12, blasterPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame < 5) {
            ringHeld = &effectTasks[StartEffectTask((int)DrawBlasterTrailRing)];
            ringHeld->x = blasterShotX;
            ringHeld->y = blasterShotY;
            ringHeld->z = blasterShotZ;
        }
        if (task->frame > 6) {
            blasterShotBrightness -= 2;
        }
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a ring that the shot leaves behind.
 * HOW: Shows from frame 2 on, turned with the aiming matrix. Shrinks by 800 a frame and fades;
 *      ends at 10.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055746E ff7 DrawBlasterTrailRing */
void DrawBlasterTrailRing(void)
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
    blasterTrailRingModel = GetDrawingOfSet(7, blasterDrawings);
    if (task->frame > 1) {
        PsxRotMatrixYXZ((EffectScratchVector *)blasterTrailRingTurn, (PsxMatrix *)ringMatrix);
        PsxMulMatrix0((PsxMatrix *)blasterAimMatrix, (PsxMatrix *)ringMatrix, (PsxTurnMatrix *)ringMatrix);
        scaleZ = 0x2000 - task->frame * 800;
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
        blasterTrailRingFade = task->frame * 400;
        blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterTrailRingModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    }
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the fireball around the target.
 * HOW: Its size follows half a sine wave over 40 frames, up to three times. A shell stays the
 *      same while the eight models of the inside follow each other. A light over it is asked
 *      for as well, but nothing gives its request the frames of the sprite, so it is not seen.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005575CE ff7 DrawBlasterFireball */
void DrawBlasterFireball(void)
{
    int ownUnused;
    s16 theTurn[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int myShiftZ[2];
    int insideDrawings;
    int oneSecondInside;
    int thirdInside;
    int myInsideD;
    int fifthInsideValue;
    int insideF;
    int insideG;
    int eighthInside;
    int unused[2];
    EffectTask *fireballAt;
    int viewMatrixSpace[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    fireballAt = &effectTasks[currentEffectTask];
    insideDrawings = 10;
    oneSecondInside = 11;
    thirdInside = 12;
    myInsideD = 13;
    fifthInsideValue = 14;
    insideF = 15;
    insideG = 16;
    eighthInside = 17;
    angleZ = 0;
    theTurn[1] = angleZ;
    theTurn[0] = theTurn[1];
    PsxRotMatrixYXZ((EffectScratchVector *)theTurn, (PsxMatrix *)matrix);
    scaleZ = PsxSin(fireballAt->frame * 51) * 0x3000 >> 12;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)theShiftXY + 2) = fireballAt->x;
    *(int *)((char *)theShiftXY + 6) = fireballAt->y;
    *(int *)((char *)myShiftZ + 2) = fireballAt->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrixSpace);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixSpace);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixSpace);
    PsxSetFarColour(0, 0, 0);
    blasterFireballModel = GetDrawingOfSet(8, blasterDrawings);
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterFireballModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    blasterFireballModel = GetDrawingOfSet(*(int *)((char *)&insideDrawings + (fireballAt->frame % 8) * 4), blasterDrawings);
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterFireballModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)fireballAt + 4), 0x3000, 0);
    blasterFireballLightFrame = fireballAt->frame % 2;
    blasterPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)blasterFireballLightAnimation, battleOrderingTable + 112, 12, blasterPacketPointer);
    if (battlePaused) {
    } else {
        fireballAt->frame++;
        if (fireballAt->frame == 40) {
            fireballAt->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash at the attacker when the blaster fires.
 * HOW: Turned with the aiming matrix. Grows by 1500 a frame and fades over its 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005577FB ff7 DrawBlasterMuzzleFlash */
void DrawBlasterMuzzleFlash(void)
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
    blasterMuzzleFlashModel = GetDrawingOfSet(1, blasterDrawings);
    PsxRotMatrixYXZ((EffectScratchVector *)blasterMuzzleFlashTurn, (PsxMatrix *)thisMatrix);
    PsxMulMatrix0((PsxMatrix *)blasterAimMatrix, (PsxMatrix *)thisMatrix, (PsxTurnMatrix *)thisMatrix);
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
    blasterMuzzleFlashFade = task->frame * 256;
    blasterPacketPointer = DrawEffectModel((ModelDrawRequest *)&blasterMuzzleFlashModel, battleOrderingTable + 112, 12, blasterPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}
