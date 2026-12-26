#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that lets lightning run over
 *      the ground to the target.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the 13 files of the folder SPECIAL/SANDER with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the lightning is loaded. */
/* @implements 0x0053DA10 ff7 LoadGroundLightningEffect */
void LoadGroundLightningEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !groundLightningSet) {
        myDrawingCount = 13;
        drawings = groundLightningFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/sander", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&groundLightningSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that lets lightning run over the ground to the target.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053DAA0 ff7 StartGroundLightningEffect */
void StartGroundLightningEffect(int targets, int attacker)
{
    StartGroundLightningOnTargets(targets, attacker);
}

/* WHAT IT DOES: Loads the lightning and starts it for every target, with its sound and a dark
 *      stage.
 * HOW: Starts the task that waits for the end, then the attack for each target four frames
 *      apart, and fades the stage by three quarters to black within ten frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053DAB5 ff7 StartGroundLightningOnTargets */
void StartGroundLightningOnTargets(int targets, int attacker)
{
    StartEffectTask((int)WaitForGroundLightningEnd);
    LoadGroundLightningEffect();
    ForEachTarget(targets, attacker, 4, (int)StartGroundLightningOnTarget);
    PlayBattleSoundAtActor(281, attacker, 0);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0xc00, 10);
}

/* WHAT IT DOES: Gives the stage its light back when the lightning is over.
 * HOW: Waits until its own task is the only one left in the list of effect tasks.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0053DB23 ff7 WaitForGroundLightningEnd */
void WaitForGroundLightningEnd(void)
{
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    if (effectTaskCount <= 1) {
        FadeStageBrightness(0, 10);
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Starts the lightning for one target.
 * HOW: Notes the point on the attacker where the lightning starts, which all targets share, and
 *      the middle of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053DB5D ff7 StartGroundLightningOnTarget */
void StartGroundLightningOnTarget(int targetArg, int attacker)
{
    EffectTask *newTask;

    newTask = &effectTasks[StartEffectTask((int)RunGroundLightning)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)&groundLightningSourceX);
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->target = targetArg;
}

/* WHAT IT DOES: Directs the lightning, the sparks, the shock waves, the smoke and the hit.
 * HOW: Frame 0 starts the point that runs over the ground and needs ten frames to the target.
 *      Frame 10 throws twelve sparks up and out in different directions. Frames 12, 16 and 20
 *      start one shock wave each at the corners of a triangle around the target. Frames 11 to
 *      13 start two puffs of smoke a frame with a sound, frames 27 to 33 two electric hits a
 *      frame. The hit is shown on frame 30. Ends on frame 60; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053DBD1 ff7 RunGroundLightning */
void RunGroundLightning(void)
{
    s16 turnAngles[2];
    s16 curAngleZ;
    int curDepthFlag;
    s16 speed_room[2];
    s16 sparkSpeedZ;
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 angle;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneTask->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveGroundLightning)];
            child->x = groundLightningSourceX;
            child->y = 0;
            child->z = groundLightningSourceZ;
            child->stepX = (oneTask->stepX - groundLightningSourceX) / 10;
            child->stepZ = (oneTask->stepZ - groundLightningSourceZ) / 10;
            child->stepY = 0;
        }
        if (oneTask->frame == 10) {
            for (i = 0; i < 12; i++) {
                child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawGroundLightningSpark)];
                child->x = oneTask->stepX;
                child->y = 0;
                child->z = oneTask->stepZ;
                angle = -rand() % 0x400;
                child->valueC = angle;
                speed_room[0] = PsxCos(angle) * 160 >> 12;
                speed_room[1] = PsxSin(angle) * 160 >> 12;
                sparkSpeedZ = 0;
                curAngleZ = 0;
                turnAngles[0] = curAngleZ;
                turnAngles[1] = i * 256;
                child->stepC = turnAngles[1];
                PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)turnMatrix);
                *(int *)((char *)matrixShiftZ + 2) = 0;
                *(int *)((char *)myShift + 6) = *(int *)((char *)matrixShiftZ + 2);
                *(int *)((char *)myShift + 2) = *(int *)((char *)myShift + 6);
                PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
                PsxRotTransSV((EffectScratchVector *)speed_room, (EffectScratchVector *)((int)child + 12), &curDepthFlag);
            }
        }
        if (oneTask->frame >= 10 && (oneTask->frame < 22 && !(oneTask->frame % 4))) {
            angle = oneTask->frame - 10 >> 2;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGroundLightningShockWave)];
            child->x = oneTask->stepX + (PsxSin(angle * 0x555) * 600 >> 12);
            child->y = 0;
            child->z = oneTask->stepZ + (PsxCos(angle * 0x555) * 600 >> 12);
        }
        if (oneTask->frame > 10 && oneTask->frame <= 13) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGroundLightningSmoke)];
                child->x = oneTask->stepX + rand() % 0x640 + (-800);
                child->y = -rand() % 500;
                child->z = oneTask->stepZ + rand() % 0x640 + (-800);
            }
            PlayBattleSoundAtActor(124, oneTask->target, 0);
        }
        if (oneTask->frame > 26 && oneTask->frame < 34) {
            child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawGroundLightningHit)];
            child->x = oneTask->stepX + rand() % 0x4b0 + (-600);
            child->y = oneTask->stepY + -rand() % 500 + (-200);
            child->z = oneTask->stepZ + rand() % 0x4b0 + (-600);
            child->stepC = rand() % 2 + 2;
            child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawGroundLightningHit)];
            child->x = oneTask->stepX + rand() % 0x4b0 + (-600);
            child->y = oneTask->stepY + -rand() % 500 + (-200);
            child->z = oneTask->stepZ + rand() % 0x4b0 + (-600);
            child->stepC = rand() % 2;
        }
        if (oneTask->frame == 30) {
            ShowTargetHit(oneTask->target);
        }
        oneTask->frame++;
        if (oneTask->frame == 60) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one electric hit on the target of the lightning.
 * HOW: The kind picks one of four sprites, shown once; the task ends after its last frame.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0053E111 ff7 DrawGroundLightningHit */
void DrawGroundLightningHit(void)
{
    PictureEffectTask *task;

    task = (PictureEffectTask *)&drawTasks[currentDrawTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    groundLightningHitTexture = GetSpriteOfSet(groundLightningHitSprites[task->pictureIndex], groundLightningSet);
    groundLightningHitAnimation = GetSecondOfSet(groundLightningHitSprites[task->pictureIndex], groundLightningSet);
    groundLightningHitFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&groundLightningHitAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame == groundLightningHitAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of smoke at the target of the lightning.
 * HOW: The puff grows and gets darker by four a frame. It stays on the eighth frame of its
 *      sprite and ends after 24 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053E1F2 ff7 DrawGroundLightningSmoke */
void DrawGroundLightningSmoke(void)
{
    s16 spriteFrame;
    EffectTask *ownTask;

    ownTask = &effectTasks[currentEffectTask];
    spriteFrame = ownTask->frame < 8 ? ownTask->frame : 7;
    PlaceScaledBillboard((EffectScratchVector *)((int)ownTask + 4), ownTask->frame * 192 + 0x2000, 0);
    groundLightningSmokeFrame = spriteFrame;
    groundLightningSmokeBlue = 96 - ownTask->frame * 4;
    groundLightningSmokeGreen = groundLightningSmokeBlue;
    groundLightningSmokeRed = groundLightningSmokeGreen;
    groundLightningSmokeTexture = GetSpriteOfSet(11, groundLightningSet);
    groundLightningSmokeAnimation = GetSecondOfSet(11, groundLightningSet);
    groundLightningPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&groundLightningSmokeAnimation, battleOrderingTable + 112, 12, groundLightningPacketPointer);
    if (!battlePaused) {
        ownTask->frame++;
        if (ownTask->frame == 24) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one long spark thrown out at the target of the lightning.
 * HOW: The sprite points along its flight, six times its size, and is turned in the battle
 *      rather than on the screen. It fades until it is gone after eight frames. The matrix is
 *      set up by hand: its turn is cleared to the size on the diagonal and joined with that of
 *      the camera.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0053E313 ff7 DrawGroundLightningSpark */
void DrawGroundLightningSpark(void)
{
    s16 turnAngles[2];
    s16 rollAngle;
    int sparkMatrix[8];
    s16 matrix;
    s16 matrixRowLocal[2];
    s16 ownMiddleScale;
    s16 lastRow;
    s16 lastScale[8];
    s16 i;
    int flag;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&drawTasks[currentDrawTask];
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&lastRow + i * 2) = 0;
        matrixRowLocal[i + 1] = 0;
        *(s16 *)((char *)&matrix + i * 2) = 0;
    }
    rollAngle = oneTask->valueC + 0x400;
    turnAngles[0] = 0;
    turnAngles[1] = oneTask->stepC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)lastScale + 2), &flag);
    lastScale[0] = 0x6000;
    ownMiddleScale = lastScale[0];
    matrix = ownMiddleScale;
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)battleCameraMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)sparkMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)sparkMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    groundLightningSparkBlue = 128 - oneTask->frame * 16;
    groundLightningSparkGreen = groundLightningSparkBlue;
    groundLightningSparkRed = groundLightningSparkGreen;
    groundLightningSparkTexture = GetSpriteOfSet(10, groundLightningSet);
    groundLightningSparkAnimation = GetSecondOfSet(10, groundLightningSet);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&groundLightningSparkAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        oneTask->frame++;
        if (oneTask->frame == 8) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one shock wave of the lightning on the ground.
 * HOW: The model turns, grows and fades by four a frame. It is always wider than high. Ends
 *      after 30 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053E511 ff7 DrawGroundLightningShockWave */
void DrawGroundLightningShockWave(void)
{
    int ownUnused;
    s16 turnAngles[2];
    s16 angleZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    EffectTask *theSelf;
    int screenMatrix[8];

    theSelf = &effectTasks[currentEffectTask];
    turnAngles[0] = 0;
    turnAngles[1] = theSelf->frame * 64;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    groundLightningShockWaveScaleZ = theSelf->frame * 256 + 0x3000;
    groundLightningShockWaveScaleX = groundLightningShockWaveScaleZ;
    groundLightningShockWaveScaleY = theSelf->frame * 256 + 0x2000;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&groundLightningShockWaveScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    groundLightningShockWaveFade = 128 - theSelf->frame * 4;
    groundLightningShockWaveModel = GetDrawingOfSet(1, groundLightningSet);
    groundLightningPacketPointer = DrawEffectModel((ModelDrawRequest *)&groundLightningShockWaveModel, battleOrderingTable + 112, 12, groundLightningPacketPointer);
    if (battlePaused) {
    } else {
        theSelf->frame++;
        if (theSelf->frame == 30) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves the point where the lightning meets the ground and leaves a bolt on every
 *      frame.
 * HOW: Each bolt takes one of four pictures in turn. Every second frame also throws up a
 *      fragment. The point needs ten frames to the target and goes on past it for four more.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053E66C ff7 MoveGroundLightning */
void MoveGroundLightning(void)
{
    MovingEffectTask *newTask;
    s16 direction;
    MovingEffectTask *ownTask;

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGroundLightningBolt)];
        newTask->stepX = ownTask->x;
        newTask->stepZ = ownTask->z;
        newTask->stepY = 0;
        newTask->stepC = ownTask->frame % 4 + 3;
        ownTask->x += ownTask->stepX;
        ownTask->z += ownTask->stepZ;
        if (!(ownTask->frame % 2)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGroundLightningFragment)];
            newTask->x = ownTask->x;
            newTask->z = ownTask->z;
            newTask->y = 0;
            direction = rand() % 0x1000;
            newTask->stepX = PsxCos(direction) * 100 >> 12;
            newTask->stepZ = PsxSin(direction) * 100 >> 12;
            newTask->stepY = -rand() % 200 - 100;
            newTask->stepC = rand() % 16 + 4;
        }
        ownTask->frame++;
        if (ownTask->frame == 14) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one fragment thrown up from the ground by the lightning.
 * HOW: The fragment turns on the screen while it flies, is pulled down by 20 a frame and
 *      bounces off the ground at its full speed. In the last eight of its 15 frames it fades
 *      and is drawn with a blending packet. The matrix is set up by hand: its turn is cleared
 *      to the size on the diagonal.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053E821 ff7 DrawGroundLightningFragment */
void DrawGroundLightningFragment(void)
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
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&lastRow + i * 2) = 0;
        matrixRowLocal[i + 1] = 0;
        *(s16 *)((char *)&matrix + i * 2) = 0;
    }
    curBrightness = oneTask->frame < 7 ? 8 : 15 - oneTask->frame;
    turnAngles[1] = 0;
    turnAngles[0] = turnAngles[1];
    rollAngle = oneTask->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)lastScale + 2), &flag);
    lastScale[0] = oneTask->stepC < 4 ? 0x1400 : 0x2000;
    ownMiddleScale = lastScale[0];
    matrix = ownMiddleScale;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)theSpinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)theSpinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    groundLightningFragmentFrame = oneTask->stepC;
    groundLightningFragmentPacketCode = curBrightness - 8 ? 46 : 44;
    groundLightningFragmentBlue = curBrightness * 16;
    groundLightningFragmentGreen = groundLightningFragmentBlue;
    groundLightningFragmentRed = groundLightningFragmentGreen;
    groundLightningFragmentTexture = GetSpriteOfSet(5, groundLightningSet);
    groundLightningFragmentAnimation = GetSecondOfSet(5, groundLightningSet);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&groundLightningFragmentAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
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

/* WHAT IT DOES: Draws one bolt from the attacker to the ground, with a light where it meets the
 *      ground.
 * HOW: The sprite of the bolt points along its way and is made as long as it, measured against
 *      2000. Its cut table gets three textures first. The light on the ground turns with the
 *      way and shrinks. Both fade and end after four frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053EAB4 ff7 DrawGroundLightningBolt */
void DrawGroundLightningBolt(void)
{
    int myModelMatrix[4];
    int shiftUsed[2];
    int matrixShiftZ[2];
    s16 way[2];
    s16 theWayZ;
    MovingEffectTask *running;
    int aimMatrix[8];
    int viewMatrix[8];
    s16 length;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    running = (MovingEffectTask *)&effectTasks[currentEffectTask];
    way[0] = running->stepX - groundLightningSourceX;
    way[1] = running->stepY - groundLightningSourceY;
    theWayZ = running->stepZ - groundLightningSourceZ;
    length = PsxSquareRoot0(way[0] * way[0] + way[1] * way[1] + theWayZ * theWayZ);
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)aimMatrix);
    PsxRotMatrix((EffectScratchVector *)groundLightningBoltAngles, (PsxTurnMatrix *)myModelMatrix);
    PsxMulMatrix0((PsxMatrix *)aimMatrix, (PsxMatrix *)myModelMatrix, (PsxTurnMatrix *)myModelMatrix);
    scaleX = (length << 12) / 0x7d0;
    scaleZ = 0x2000;
    curScaleY = scaleZ;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftUsed + 2) = groundLightningSourceX;
    *(int *)((char *)shiftUsed + 6) = groundLightningSourceY;
    *(int *)((char *)matrixShiftZ + 2) = groundLightningSourceZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    groundLightningBoltBlue = 128 - running->frame * 32;
    groundLightningBoltGreen = groundLightningBoltBlue;
    groundLightningBoltRed = groundLightningBoltGreen;
    groundLightningBoltFrame = running->stepC;
    groundLightningBoltTexture = GetSpriteOfSet(2, groundLightningSet);
    groundLightningBoltAnimation = GetSecondOfSet(2, groundLightningSet);
    if (groundLightningBoltAnimation) {
        groundLightningBoltAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(2, groundLightningSet);
        *(int *)((char *)groundLightningBoltAnimation + 36) = (int)GetSpriteOfSet(3, groundLightningSet);
        *(int *)((char *)groundLightningBoltAnimation + 40) = (int)GetSpriteOfSet(4, groundLightningSet);
    }
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&groundLightningBoltAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    way[0] = running->stepX - groundLightningSourceX;
    way[1] = 0;
    theWayZ = running->stepZ - groundLightningSourceZ;
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)aimMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)groundLightningFootAngles, (PsxMatrix *)myModelMatrix);
    PsxMulMatrix0((PsxMatrix *)aimMatrix, (PsxMatrix *)myModelMatrix, (PsxTurnMatrix *)myModelMatrix);
    scaleZ = 0x1000 - running->frame * 512;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftUsed + 2) = running->stepX;
    *(int *)((char *)shiftUsed + 6) = 0;
    *(int *)((char *)matrixShiftZ + 2) = running->stepZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    groundLightningFootFade = 96 - running->frame * 24;
    groundLightningFootModel = GetDrawingOfSet(0, groundLightningSet);
    groundLightningPacketPointer = DrawEffectModel((ModelDrawRequest *)&groundLightningFootModel, battleOrderingTable + 112, 12, groundLightningPacketPointer);
    if (battlePaused) {
    } else {
        running->frame++;
        if (running->frame == 4) {
            running->state = 0xffff;
        }
    }
}
