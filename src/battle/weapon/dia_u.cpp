#include "game.h"

/* WHAT IT DOES: Loads the models and sprites of the attack Diamond Flash.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for sixteen models and four sprites of the folder weapon/dia_u with keep kind 0: lights,
 *      a line, the parts of the shots, the ball and its waves, two kinds of smoke, an explosion
 *      and a glow.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x00442920 ff7 LoadDiamondFlashEffect */
void LoadDiamondFlashEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !diamondFlashSet) {
        myDrawingCount = 20;
        drawings = diamondFlashFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("weapon/dia_u", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&diamondFlashSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attack Diamond Flash of Diamond Weapon.
 * HOW: Clears the mark of the blast and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004429B0 ff7 StartDiamondFlashEffect */
void StartDiamondFlashEffect(int targets, int user)
{
    diamondFlashBlastOn = 0;
    StartDiamondFlash(targets, user);
}

/* WHAT IT DOES: Loads the set if needed, starts the task of the attack and makes the stage
 *      dark.
 * HOW: The tenth attach part of the attacker is the place all lights come from. The ball flies
 *      from there toward a point 800 units above the middle of the targets. The stage goes to
 *      seven eighths of the way to black in 20 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004429CE ff7 StartDiamondFlash */
void StartDiamondFlash(int targets, int user)
{
    s16 way[2];
    s16 wayZ;
    EffectTask *theTask;

    battlePacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadDiamondFlashEffect();
    diamondFlashUser = user;
    diamondFlashTargets = targets;
    theTask = &effectTasks[StartEffectTask((int)RunDiamondFlash)];
    theTask->otherActor = user;
    GetActorBonePosition(user, battleActorStates[user].attachPart9, (PointWork *)&diamondFlashMuzzleX);
    GetTargetsCentre(targets, (PointWork *)((int)theTask + 4));
    way[0] = theTask->x - diamondFlashMuzzleX;
    way[1] = theTask->y - 800 - diamondFlashMuzzleY;
    wayZ = theTask->z - diamondFlashMuzzleZ;
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)diamondFlashMatrix);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0xe00, 20);
}

/* WHAT IT DOES: Runs Diamond Flash with its sounds and hits.
 * HOW: A light grows at the attacker from the first frame on. For 20 frames sparks gather there
 *      from 4000 units away, and from frame 10 to 24 four lines a frame shoot into it from the
 *      side of positive z. From frame 30 to 59 four shots a frame leave a ring around it toward
 *      a circle of 2000 units around the targets. There explosions start from frame 35 to 49
 *      and smoke from frame 40 to 54, three a frame. On frame 60, 65 and 70 a flash starts, on
 *      frame 60 the ball with its wave, and from then on the smoke is blown away. On frame 70
 *      the screen turns white, and on frame 80 all targets show their hit. On frame 90 the
 *      stage gets its light back over 10 frames and the task ends. Halts while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00442AD7 ff7 RunDiamondFlash */
void RunDiamondFlash(void)
{
    s16 turns[2];
    s16 angleZ;
    int curUnused;
    s16 offsetNow[2];
    s16 pushZ;
    int matrix[8];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 angle;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondFlashCharge)];
            child->x = diamondFlashMuzzleX;
            child->y = diamondFlashMuzzleY;
            child->z = diamondFlashMuzzleZ;
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(diamondFlashUser * 0x1aec + (int)&battleActorStates[0].x)), 680, 0, 0, 0, 0, 0, 0);
        }
        if (oneTask->frame >= 0 && oneTask->frame < 20) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondFlashSpark)];
            child->x = diamondFlashMuzzleX;
            child->y = diamondFlashMuzzleY;
            child->z = diamondFlashMuzzleZ;
            offsetNow[0] = 0;
            offsetNow[1] = 0;
            pushZ = 0xfa0;
            turns[0] = rand() % 0x640 - 800;
            turns[1] = rand() % 0x640 - 800;
            angleZ = 0;
            PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)matrix);
            PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)offsetNow, (PointWork *)offsetNow);
            child->x += offsetNow[0];
            child->y += offsetNow[1];
            child->z += pushZ;
            child->stepX = -offsetNow[0] / 15;
            child->stepY = -offsetNow[1] / 15;
            child->stepZ = -pushZ / 15;
        }
        if (oneTask->frame >= 10 && oneTask->frame < 25) {
            for (i = 0; i < 4; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondFlashLine)];
                child->stepX = rand() % 0x640 - 800;
                child->stepY = 0;
                child->stepZ = rand() % 0x1000;
                child->stepD = 0x1f40;
            }
        }
        if (oneTask->frame >= 60 && (oneTask->frame < 75 && !(oneTask->frame % 5))) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondFlashBurst)];
            child->x = diamondFlashMuzzleX;
            child->y = diamondFlashMuzzleY;
            child->z = diamondFlashMuzzleZ;
        }
        if (oneTask->frame == 30) {
            RunSoundCommand(41, GetSoundPan((EffectScratchVector *)(diamondFlashUser * 0x1aec + (int)&battleActorStates[0].x)), 302, 0, 0, 0, 0, 0, 0);
        }
        if (oneTask->frame >= 30 && oneTask->frame < 60) {
            for (i = 0; i < 4; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondFlashShot)];
                angle = rand() % 0x1000;
                child->x = diamondFlashMuzzleX + (PsxCos(angle) * 600 >> 12);
                child->y = diamondFlashMuzzleY + (PsxSin(angle) * 600 >> 12);
                child->z = diamondFlashMuzzleZ;
                offsetNow[0] = oneTask->x + (PsxCos(angle) * 0x7d0 >> 12);
                offsetNow[1] = 0;
                pushZ = oneTask->z - (PsxSin(angle) * 0x7d0 >> 12);
                offsetNow[0] = offsetNow[0] - child->x;
                offsetNow[1] = offsetNow[1] - child->y;
                pushZ = pushZ - child->z;
                PsxVectorNormalSS((TracedPoint *)offsetNow, (PsxMatrix *)offsetNow);
                child->stepX = offsetNow[0] * 1000 >> 12;
                child->stepY = offsetNow[1] * 1000 >> 12;
                child->stepZ = pushZ * 1000 >> 12;
                child->stepC = rand() % 2;
                child->valueC = angle;
            }
        }
        if (oneTask->frame >= 35 && oneTask->frame < 50) {
            for (i = 0; i < 3; i++) {
                child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawDiamondFlashExplosion)];
                angle = rand() % 0x1000;
                offsetNow[0] = 0;
                offsetNow[1] = -rand() % 0x4b0;
                pushZ = 0;
                turns[0] = rand() % 0x800 - 0x400;
                turns[1] = rand() % 0x1000;
                angleZ = 0;
                PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
                PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)offsetNow, (PointWork *)offsetNow);
                child->x = oneTask->x + offsetNow[0];
                child->y = oneTask->y + offsetNow[1];
                child->z = oneTask->z + pushZ;
                child->stepX = offsetNow[0] / 4;
                child->stepY = offsetNow[1] / 4;
                child->stepZ = pushZ / 4;
                child->stepC = rand() % 2;
            }
        }
        if (oneTask->frame >= 40 && oneTask->frame < 55) {
            for (i = 0; i < 3; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondFlashSmoke)];
                angle = rand() % 0x1000;
                offsetNow[0] = 0;
                offsetNow[1] = -rand() % 0x5dc;
                pushZ = 0;
                turns[0] = rand() % 0x800 - 0x400;
                turns[1] = rand() % 0x1000;
                angleZ = 0;
                PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
                PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)offsetNow, (PointWork *)offsetNow);
                child->x = oneTask->x + offsetNow[0];
                child->y = oneTask->y + offsetNow[1];
                child->z = oneTask->z + pushZ;
                child->stepX = offsetNow[0] / 4;
                child->stepY = offsetNow[1] / 4;
                child->stepZ = pushZ / 4;
                child->stepC = rand() % 2;
                child->valueD = 12;
            }
        }
        if (oneTask->frame == 60) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDiamondFlashWave)];
            child->x = diamondFlashMuzzleX;
            child->y = diamondFlashMuzzleY;
            child->z = diamondFlashMuzzleZ;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDiamondFlashBall)];
            child->x = diamondFlashMuzzleX;
            child->y = diamondFlashMuzzleY;
            child->z = diamondFlashMuzzleZ;
            offsetNow[0] = 0;
            offsetNow[1] = 0;
            pushZ = 0x4b0;
            PsxApplyMatrixSV((PsxMatrix *)diamondFlashMatrix, (EffectScratchVector *)offsetNow, (PointWork *)((int)child + 12));
        }
        if (oneTask->frame == 60) {
            diamondFlashBlastX = oneTask->x;
            diamondFlashBlastY = 0xfc18;
            diamondFlashBlastZ = oneTask->z;
            diamondFlashBlastOn = 1;
        }
        if (oneTask->frame == 70) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)FlashDiamondFlashScreen)];
            RunSoundCommand(40, GetSoundPan((EffectScratchVector *)(diamondFlashUser * 0x1aec + (int)&battleActorStates[0].x)), 374, 0, 0, 0, 0, 0, 0);
        }
        if (oneTask->frame == 80) {
            RunSoundCommand(41, 0, 0, 0, 0, 0, 0, 0, 0);
            for (i = 0; i < 10; i++) {
                if (diamondFlashTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        oneTask->frame++;
        if (oneTask->frame == 90) {
            FadeStageBrightness(0, 10);
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flash at the attacker when the ball leaves.
 * HOW: A model that faces the camera. In 20 frames it grows along a sine to six times its size
 *      and fades along the same sine. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004434ED ff7 DrawDiamondFlashBurst */
void DrawDiamondFlashBurst(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    diamondFlashBurstRequest = GetDrawingOfSet(0, diamondFlashSet);
    PlaceTurnedSprite((EffectScratchVector *)((int)task + 4), (EffectScratchVector *)diamondFlashBurstAngles, PsxSin(task->frame * 51) * 0x6000 >> 12, -1000);
    PsxSetFarColour(0, 0, 0);
    diamondFlashBurstFade = PsxSin(task->frame * 51) << 12 >> 12;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashBurstRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light that grows at the attacker.
 * HOW: A model that faces the camera. It grows along a sine to six times its size in 80 frames.
 *      It gets brighter until the middle of that time and then darker again. Nothing moves
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004435D8 ff7 DrawDiamondFlashCharge */
void DrawDiamondFlashCharge(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    diamondFlashChargeRequest = GetDrawingOfSet(2, diamondFlashSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), PsxSin(task->frame * 12) * 0x6000 >> 12, -1000);
    PsxSetFarColour(0, 0, 0);
    diamondFlashChargeFade = 0x1000 - (PsxSin(task->frame * 25) << 12 >> 12);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashChargeRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 80) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one spark that flies to the attacker.
 * HOW: A model that faces the camera and grows along a sine to half its size. It ends when it
 *      arrives after 15 frames. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004436C6 ff7 DrawDiamondFlashSpark */
void DrawDiamondFlashSpark(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    diamondFlashSparkRequest = GetDrawingOfSet(1, diamondFlashSet);
    PlaceTurnedSprite((EffectScratchVector *)((int)task + 4), (EffectScratchVector *)diamondFlashSparkAngles, PsxSin(task->frame * 68) * 0x800 >> 12, -1000);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashSparkRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one line that shoots into the attacker.
 * HOW: It starts 8000 units away in the direction of its own angles, comes 533 units closer a
 *      frame and gets brighter on its way. It ends after 15 frames. Nothing moves while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004437CE ff7 DrawDiamondFlashLine */
void DrawDiamondFlashLine(void)
{
    int directionMatrix[8];
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int thisUnused;
    EffectTask *thisLine;
    int unused;
    int curViewMatrix[9];

    thisLine = &effectTasks[currentEffectTask];
    diamondFlashLineRequest = GetDrawingOfSet(3, diamondFlashSet);
    PsxRotMatrixZYX((ShownEffectTask *)((int)thisLine + 12), (PsxMatrixNode *)directionMatrix);
    diamondFlashLineX = 0;
    diamondFlashLineY = 0;
    diamondFlashLineZ = thisLine->pictureIndex;
    PsxApplyMatrixSV((PsxMatrix *)directionMatrix, (EffectScratchVector *)&diamondFlashLineX, (PointWork *)&diamondFlashLineX);
    diamondFlashLineX += diamondFlashMuzzleX;
    diamondFlashLineY += diamondFlashMuzzleY;
    diamondFlashLineZ += diamondFlashMuzzleZ;
    PsxRotMatrix((EffectScratchVector *)diamondFlashLineAngles, (PsxTurnMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)directionMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)diamondFlashLineScale);
    *(int *)((char *)placeXY + 2) = diamondFlashLineX;
    *(int *)((char *)placeXY + 6) = diamondFlashLineY;
    *(int *)((char *)placeZ + 2) = diamondFlashLineZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    PsxSetFarColour(0, 0, 0);
    diamondFlashLineFade = PsxCos(thisLine->frame * 68) << 12 >> 12;
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashLineRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        thisLine->pictureIndex -= 533;
        thisLine->frame++;
        if (thisLine->frame == 15) {
            thisLine->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one cloud of smoke at the targets.
 * HOW: A sprite of one of two kinds that faces the camera at four times its size and shows each
 *      picture for two frames. It loses an eighth of its speed a frame. When the ball has left,
 *      it is blown away along x and y from a place 1000 units above the targets, by up to 400
 *      units a frame within 2000 units, and gets dark in 12 frames. Otherwise it ends after as
 *      many frames as it has pictures, so only the first half of them is seen. Nothing moves
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044399F ff7 DrawDiamondFlashSmoke */
void DrawDiamondFlashSmoke(void)
{
    int firstKind;
    int otherSprite;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    firstKind = 16;
    otherSprite = 17;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x4000, 0);
    diamondFlashSmokeAnimation = GetSecondOfSet(*(int *)((char *)&firstKind + task->stepC * 4), diamondFlashSet);
    diamondFlashSmokeTexture = GetSpriteOfSet(*(int *)((char *)&firstKind + task->stepC * 4), diamondFlashSet);
    diamondFlashSmokeFrame = task->frame >> 1;
    diamondFlashSmokeBlue = task->valueD * 10;
    diamondFlashSmokeGreen = diamondFlashSmokeBlue;
    diamondFlashSmokeRed = diamondFlashSmokeGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&diamondFlashSmokeAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        task->stepX -= task->stepX / 8;
        task->stepY -= task->stepY / 8;
        task->stepZ -= task->stepZ / 8;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (diamondFlashBlastOn) {
            task->valueD--;
            if (!task->valueD) {
                task->state = 0xffff;
                return;
            }
            diamondFlashPushX = task->x - diamondFlashBlastX;
            diamondFlashPushY = task->y - diamondFlashBlastY;
            diamondFlashPushZ = 0;
            diamondFlashPush = PsxSquareRoot0(diamondFlashPushX * diamondFlashPushX + diamondFlashPushY * diamondFlashPushY);
            if (!diamondFlashPush) {
                task->state = 0xffff;
                return;
            }
            if (diamondFlashPush < 0x7d0) {
                diamondFlashPush = (0x7d0 - diamondFlashPush) * 400 / 0x7d0;
                PsxVectorNormalSS((TracedPoint *)&diamondFlashPushX, (PsxMatrix *)&diamondFlashPushX);
                task->x += diamondFlashPushX * diamondFlashPush >> 12;
                task->y += diamondFlashPushY * diamondFlashPush >> 12;
            }
        }
        if (diamondFlashSmokeAnimation) {
            task->frame++;
            if (task->frame >= diamondFlashSmokeAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Moves and draws one shot that flies to the ground around the targets.
 * HOW: It is one of two kinds, each made of three models, and points along its way. It gets up
 *      to twice as long while it flies. It ends after 8 frames or when it is below the ground.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00443C99 ff7 DrawDiamondFlashShot */
void DrawDiamondFlashShot(void)
{
    int thisMatrix[4];
    int shiftXY[2];
    int myPlaceZ[2];
    int firstModels;
    int model1;
    int firstKindC;
    int model3;
    int oneSecondKindB;
    int theModel5;
    s16 i;
    MovingEffectTask *shot;
    int curViewMatrix[8];

    shot = (MovingEffectTask *)&effectTasks[currentEffectTask];
    firstModels = 4;
    model1 = 5;
    firstKindC = 6;
    model3 = 7;
    oneSecondKindB = 8;
    theModel5 = 9;
    BuildDirectionMatrix((PsxMatrix *)((int)shot + 12), (PsxMatrix *)thisMatrix);
    diamondFlashShotScaleZ = (PsxSin(shot->frame * 128) << 12 >> 12) + 0x1000;
    PsxScaleMatrix((PsxMatrix *)thisMatrix, (ScaleWork *)diamondFlashShotScale);
    *(int *)((char *)shiftXY + 2) = shot->x;
    *(int *)((char *)shiftXY + 6) = shot->y;
    *(int *)((char *)myPlaceZ + 2) = shot->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)thisMatrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    PsxSetFarColour(0, 0, 0);
    for (i = 0; i < 3; i++) {
        diamondFlashShotRequest = GetDrawingOfSet(*(int *)((char *)&firstModels + (shot->stepC * 3 + i) * 4), diamondFlashSet);
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashShotRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    }
    if (battlePaused) {
    } else {
        shot->x += shot->stepX;
        shot->y += shot->stepY;
        shot->z += shot->stepZ;
        shot->frame++;
        if (shot->frame == 8 || shot->y > 0) {
            shot->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one explosion at the targets.
 * HOW: A sprite that faces the camera at 2.5 times its size. For one half of them the frame
 *      number carries the flag 0x8000, so that they use palette 64 instead of their own. The
 *      speed loses an eighth each frame. It ends after its last picture. Nothing moves while
 *      the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00443E68 ff7 DrawDiamondFlashExplosion */
void DrawDiamondFlashExplosion(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&drawTasks[currentDrawTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2800, 0);
    diamondFlashExplosionAnimation = GetSecondOfSet(18, diamondFlashSet);
    diamondFlashExplosionTexture = GetSpriteOfSet(18, diamondFlashSet);
    diamondFlashExplosionFrame = task->frame;
    if (task->stepC) {
        *(u16 *)&diamondFlashExplosionFrame |= 0x8000;
        diamondFlashExplosionPalette = 64;
    }
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&diamondFlashExplosionAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
        return;
    }
    task->stepX -= task->stepX / 8;
    task->stepY -= task->stepY / 8;
    task->stepZ -= task->stepZ / 8;
    task->x += task->stepX;
    task->y += task->stepY;
    task->z += task->stepZ;
    if (diamondFlashExplosionAnimation) {
        task->frame++;
        if (task->frame >= diamondFlashExplosionAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the wave at the attacker when the ball leaves.
 * HOW: Two models that point along the way of the ball. They shrink from six times their size
 *      by 450 of 4096 a frame, while their middle size grows for 6 frames. They fade to half
 *      their light along a sine and end after 20 frames. Nothing moves while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00444003 ff7 DrawDiamondFlashWave */
void DrawDiamondFlashWave(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    s16 grownFrames;
    EffectTask *theTask;
    int viewMatrixRoom[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    theTask = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)diamondFlashWaveAngles, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)diamondFlashMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    scaleZ = 0x6000 - theTask->frame * 450;
    scaleX = scaleZ;
    grownFrames = theTask->frame <= 6 ? theTask->frame : 6;
    curScaleY = grownFrames * 0x708;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)placeXY + 2) = theTask->x;
    *(int *)((char *)placeXY + 6) = theTask->y;
    *(int *)((char *)placeZ + 2) = theTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    PsxSetFarColour(0, 0, 0);
    diamondFlashWaveFade = PsxSin(theTask->frame * 51) * 0x800 >> 12;
    diamondFlashWaveRequest = GetDrawingOfSet(13, diamondFlashSet);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashWaveRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    diamondFlashWaveRequest = GetDrawingOfSet(14, diamondFlashSet);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashWaveRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        theTask->frame++;
        if (theTask->frame == 20) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws the ball that flies to the targets.
 * HOW: Three models at 4.5 times their size that point along the way, and a glow in their
 *      middle that gets brighter and flickers between two pictures. It moves 1200 units a frame
 *      and leaves a ring behind it each frame. It ends after 6 frames. Nothing moves while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004441C6 ff7 RunDiamondFlashBall */
void RunDiamondFlashBall(void)
{
    int curUnused[3];
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    EffectTask *ring;
    MovingEffectTask *taskNow;
    int curViewMatrix[8];

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)diamondFlashBallAngles, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)diamondFlashMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)diamondFlashBallScale);
    *(int *)((char *)placeXY + 2) = taskNow->x;
    *(int *)((char *)placeXY + 6) = taskNow->y;
    *(int *)((char *)placeZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
    diamondFlashBallFade = PsxCos(taskNow->frame * 51) * 128 >> 12;
    diamondFlashGlowAnimation = GetSecondOfSet(19, diamondFlashSet);
    diamondFlashGlowTexture = GetSpriteOfSet(19, diamondFlashSet);
    diamondFlashBallRequest = GetDrawingOfSet(10, diamondFlashSet);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashBallRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    diamondFlashBallRequest = GetDrawingOfSet(11, diamondFlashSet);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashBallRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    diamondFlashBallRequest = GetDrawingOfSet(12, diamondFlashSet);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashBallRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)taskNow + 4), 0x4000, 0);
    diamondFlashGlowBlue = PsxSin(taskNow->frame * 51) * 128 >> 12;
    diamondFlashGlowGreen = diamondFlashGlowBlue;
    diamondFlashGlowRed = diamondFlashGlowGreen;
    diamondFlashGlowFrame = taskNow->frame % 2;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&diamondFlashGlowAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        taskNow->x += taskNow->stepX;
        taskNow->y += taskNow->stepY;
        taskNow->z += taskNow->stepZ;
        ring = &effectTasks[StartEffectTask((int)DrawDiamondFlashRing)];
        ring->x = taskNow->x;
        ring->y = taskNow->y;
        ring->z = taskNow->z;
        taskNow->frame++;
        if (taskNow->frame == 6) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ring the ball leaves behind.
 * HOW: It is not drawn for its first 3 frames. Then it shrinks from 5.6 times its size by 600
 *      of 4096 a frame and fades along a sine. It ends after 20 frames. Nothing moves while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004444A1 ff7 DrawDiamondFlashRing */
void DrawDiamondFlashRing(void)
{
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    EffectTask *theTask;
    int viewMatrixRoom[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    theTask = &effectTasks[currentEffectTask];
    diamondFlashRingRequest = GetDrawingOfSet(15, diamondFlashSet);
    if (theTask->frame > 2) {
        PsxRotMatrixYXZ((EffectScratchVector *)diamondFlashRingAngles, (PsxMatrix *)matrix);
        PsxMulMatrix0((PsxMatrix *)diamondFlashMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
        scaleZ = 0x6000 - theTask->frame * 600;
        curScaleY = scaleZ;
        scaleX = curScaleY;
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
        *(int *)((char *)placeXY + 2) = theTask->x;
        *(int *)((char *)placeXY + 6) = theTask->y;
        *(int *)((char *)placeZ + 2) = theTask->z;
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrixRoom);
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
        PsxSetFarColour(0, 0, 0);
        diamondFlashRingFade = PsxSin(theTask->frame * 51) << 12 >> 12;
        battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&diamondFlashRingRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    }
    if (battlePaused) {
    } else {
        theTask->frame++;
        if (theTask->frame == 20) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Turns the screen white and back.
 * HOW: Adds a grey to the picture that goes up to 255 and back along a sine in 30 frames.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0044460C ff7 FlashDiamondFlashScreen */
void FlashDiamondFlashScreen(void)
{
    u8 grey;
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    *(s16 *)&grey = PsxSin(task->frame * 68) * 255 >> 12;
    battlePacketPointer = AddScreenColour(grey, grey, grey);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 30) {
            task->state = 0xffff;
        }
    }
}
