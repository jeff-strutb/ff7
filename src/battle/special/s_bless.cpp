#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that sends an electric blast
 *      over the battle.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the 25 files of the folder SPECIAL/S_BLESS with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the electric blast is loaded. */
/* @implements 0x005111A0 ff7 LoadElectricBlastEffect */
void LoadElectricBlastEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !electricBlastSet) {
        myDrawingCount = 25;
        drawings = electricBlastFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("special/s_bless", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&electricBlastSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that sends an electric blast over the battle.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00511230 ff7 StartElectricBlastEffect */
void StartElectricBlastEffect(int targets, int attacker)
{
    StartElectricBlastTask(targets, attacker);
}

/* WHAT IT DOES: Loads the electric blast, starts the task that directs it and darkens the
 *      stage.
 * HOW: Notes the targets, a point on the attacker and the middle of the targets; the two points
 *      are not used after that. The stage goes black within 16 frames, with a sound in the
 *      middle.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00511245 ff7 StartElectricBlastTask */
void StartElectricBlastTask(int targets, int attacker)
{
    int newTask;

    LoadElectricBlastEffect();
    electricBlastTargets = targets;
    newTask = StartEffectTask((int)RunElectricBlast) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)(newTask + 4));
    GetTargetsCentre(targets, (PointWork *)(newTask + 12));
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 16);
    PlayBattleSoundAtActor(371, -1, 64);
}

/* WHAT IT DOES: Directs the electric blast.
 * HOW: On each of the first eight frames a small dome of light and lightning appear at a random
 *      place of the battle, up to 3000 from the middle. Frame 20 starts the large ball and the
 *      wave on the ground, both in the middle at a height of 1200. Frame 32 starts a count of
 *      red that nothing draws, frame 48 gives the stage its light back and frame 60 shows the
 *      hit on all targets. Ends on frame 70; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005112EC ff7 RunElectricBlast */
void RunElectricBlast(void)
{
    int ownUnused[13];
    PictureEffectTask *newTask;
    int unusedWord;
    s16 i;
    int notUsed;
    EffectTask *ownTask;
    EffectTask *dome;

    ownTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (ownTask->frame >= 0 && ownTask->frame < 8) {
            newTask = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawElectricBlastLightning)];
            newTask->x = rand() % 0x1770 - 0xbb8;
            newTask->y = 0;
            newTask->z = rand() % 0x1770 - 0xbb8;
            newTask->pictureIndex = rand() % 2;
            dome = &effectTasks[StartEffectTask((int)DrawElectricBlastDome)];
            dome->x = newTask->x;
            dome->y = 0;
            dome->z = newTask->z;
        }
        if (ownTask->frame == 20) {
            newTask = (PictureEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricBlastBall)];
            newTask->x = 0;
            newTask->y = 0xfb50;
            newTask->z = 0;
            newTask = (PictureEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricBlastGroundRing)];
            newTask->x = 0;
            newTask->y = 0xfb50;
            newTask->z = 0;
            PlayBattleSoundAtActor(356, -1, 64);
        }
        if (ownTask->frame == 32) {
            StartEffectTask((int)RunElectricBlastRed);
        }
        if (ownTask->frame == 48) {
            FadeStageBrightness(0, 16);
        }
        if (ownTask->frame == 60) {
            for (i = 0; i < 10; i++) {
                if (electricBlastTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        ownTask->frame++;
        if (ownTask->frame == 70) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Counts a red for the screen up and down again, as the other blasts do, but does
 *      not show it.
 * HOW: The value grows by 15 a frame for 16 frames, stays for one frame and goes down by 15 a
 *      frame. Ends on frame 32.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051151A ff7 RunElectricBlastRed */
void RunElectricBlastRed(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            electricBlastRed += 15;
        }
        if (task->frame > 16) {
            electricBlastRed -= 15;
        }
        task->frame++;
        if (task->frame == 32) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one small dome of light on the ground with a light in it.
 * HOW: An inner and an outer dome turn and grow, and fade in the last eight of 28 frames. The
 *      light in the middle changes its size on every frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005115A4 ff7 DrawElectricBlastDome */
void DrawElectricBlastDome(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    int unused;
    EffectTask *taskNow;
    int screenMatrix[8];

    taskNow = &effectTasks[currentEffectTask];
    electricBlastDomeLight = taskNow->frame < 20 ? 8 : 28 - taskNow->frame;
    angleZ = 0;
    turnAngles[0] = angleZ;
    turnAngles[1] = taskNow->frame * 64;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    electricBlastDomeScaleZ = taskNow->frame * 600;
    electricBlastDomeScaleY = electricBlastDomeScaleZ;
    electricBlastDomeScaleX = electricBlastDomeScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&electricBlastDomeScaleX);
    *(int *)((char *)shift + 2) = taskNow->x;
    *(int *)((char *)shift + 6) = taskNow->y;
    *(int *)((char *)curShiftZ + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    electricBlastDomeFade = electricBlastDomeLight * 16;
    electricBlastDomeModel = GetDrawingOfSet(15, electricBlastSet);
    electricBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&electricBlastDomeModel, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    electricBlastDomeModel = GetDrawingOfSet(16, electricBlastSet);
    electricBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&electricBlastDomeModel, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)taskNow + 4), taskNow->frame % 2 * 0x400 + 0x1000, 0);
    electricBlastDomeGlowTexture = GetSpriteOfSet(20, electricBlastSet);
    electricBlastDomeGlowAnimation = GetSecondOfSet(20, electricBlastSet);
    electricBlastPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&electricBlastDomeGlowAnimation, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    if (battlePaused) {
    } else {
        taskNow->frame++;
        if (taskNow->frame == 28) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws lightning in one of the small domes.
 * HOW: The kind picks one of two sprites. Its frames follow a table that repeats a part of
 *      them, for 28 frames.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x005117D1 ff7 DrawElectricBlastLightning */
void DrawElectricBlastLightning(void)
{
    PictureEffectTask *task;

    task = (PictureEffectTask *)&drawTasks[currentDrawTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    electricBlastLightningFrame = electricBlastLightningFrames[task->frame];
    electricBlastLightningTexture = GetSpriteOfSet(electricBlastLightningSprites[task->pictureIndex], electricBlastSet);
    electricBlastLightningAnimation = GetSecondOfSet(electricBlastLightningSprites[task->pictureIndex], electricBlastSet);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&electricBlastLightningAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame == 28) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the large ball of the electric blast with its light, throws out lightning
 *      and shakes the camera.
 * HOW: The ball grows by a quarter of its size on every frame. Its outer shell, one of eight
 *      inner shells in turn, and a sprite of light are drawn in the same place. For 12 frames
 *      one bolt a frame goes out in a direction taken from a table, with a little chance. The
 *      point the camera looks at jumps up and down by 32. The light goes down after frame 14,
 *      15 steps in all, and nothing sets it back, so a second use of the attack shows hardly
 *      any of it. Ends on frame 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005118B2 ff7 DrawElectricBlastBall */
void DrawElectricBlastBall(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    MovingEffectTask *ownBolt;
    EffectTask *theSelf;
    int screenMatrix[8];

    theSelf = &effectTasks[currentEffectTask];
    angleZ = 0;
    turnAngles[0] = angleZ;
    turnAngles[1] = 0;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)modelMatrix);
    electricBlastBallScaleZ = theSelf->frame * 0x400;
    electricBlastBallScaleY = electricBlastBallScaleZ;
    electricBlastBallScaleX = electricBlastBallScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&electricBlastBallScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    electricBlastShellModel = GetDrawingOfSet(2, electricBlastSet);
    electricBlastShellFlags = 168;
    electricBlastShellFade = 0x1000 - electricBlastBallLight * 128;
    electricBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&electricBlastShellModel, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    electricBlastShellModel = GetDrawingOfSet(electricBlastInnerModels[theSelf->frame % 8], electricBlastSet);
    electricBlastShellFlags = 40;
    electricBlastShellFade = electricBlastBallLight * 8;
    electricBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&electricBlastShellModel, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)theSelf + 4), 0x2000, 0);
    electricBlastGlowBlue = electricBlastBallLight * 8;
    electricBlastGlowGreen = electricBlastGlowBlue;
    electricBlastGlowRed = electricBlastGlowGreen;
    electricBlastGlowTexture = GetSpriteOfSet(19, electricBlastSet);
    electricBlastGlowAnimation = GetSecondOfSet(19, electricBlastSet);
    electricBlastPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&electricBlastGlowAnimation, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    if (battlePaused) {
    } else {
        if (theSelf->frame < 12) {
            ownBolt = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawElectricBlastBolt)];
            ownBolt->x = theSelf->x;
            ownBolt->y = theSelf->y;
            ownBolt->z = theSelf->z;
            ownBolt->stepY = 0;
            ownBolt->stepX = 0;
            ownBolt->stepZ = electricBlastBoltTurns[theSelf->frame] * 340 + rand() % 200 + (-100);
            ownBolt->stepC = rand() % 2;
        }
        cameraTargetY += 32 - theSelf->frame % 2 * 64;
        if (theSelf->frame > 14) {
            electricBlastBallLight--;
        }
        theSelf->frame++;
        if (theSelf->frame == 30) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one bolt that goes out from the ball of the electric blast.
 * HOW: The sprite is turned on the screen by the direction of the bolt and three times its
 *      size; the kind picks one of two sprites. The matrix is set up by hand: its turn is
 *      cleared to the size on the diagonal. The task ends after the last frame of the sprite.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00511C09 ff7 DrawElectricBlastBolt */
void DrawElectricBlastBolt(void)
{
    int ownUnused[2];
    int spinMatrix[8];
    s16 matrix;
    s16 matrixRowLocal[2];
    s16 ownMiddleScale;
    s16 lastRow;
    s16 lastScale[8];
    s16 i;
    int flag;
    PictureEffectTask *oneTask;

    oneTask = (PictureEffectTask *)&drawTasks[currentDrawTask];
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&lastRow + i * 2) = 0;
        matrixRowLocal[i + 1] = 0;
        *(s16 *)((char *)&matrix + i * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)lastScale + 2), &flag);
    lastScale[0] = 0x3000;
    ownMiddleScale = lastScale[0];
    matrix = ownMiddleScale;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)oneTask + 12), (PsxMatrix *)spinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)spinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    electricBlastBoltFrame = oneTask->frame;
    electricBlastBoltTexture = GetSpriteOfSet(electricBlastBoltSprites[oneTask->pictureIndex], electricBlastSet);
    electricBlastBoltAnimation = GetSecondOfSet(electricBlastBoltSprites[oneTask->pictureIndex], electricBlastSet);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&electricBlastBoltAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->frame++;
        if (oneTask->frame == electricBlastBoltAnimation->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring and the shadow of the electric blast and throws up dust, stones
 *      and fragments along its edge.
 * HOW: The ring turns and grows at the height of the ball, the shadow lies on the ground; both
 *      fade. On every frame one fragment and three puffs of dust, and on every second frame a
 *      stone, start at random places of a circle that grows by 240 a frame. The fragment is
 *      started outside the loop, so its two rounds set the same one. Ends on frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00511D9A ff7 DrawElectricBlastGroundRing */
void DrawElectricBlastGroundRing(void)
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
    electricBlastRingAngleX = 0;
    electricBlastRingAngleY = theSelf->frame * 64;
    electricBlastRingAngleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)&electricBlastRingAngleX, (PsxMatrix *)modelMatrix);
    electricBlastRingScaleZ = theSelf->frame * 0x7d0;
    electricBlastRingScaleY = electricBlastRingScaleZ;
    electricBlastRingScaleX = electricBlastRingScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&electricBlastRingScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    electricBlastRingFade = 128 - theSelf->frame * 6;
    electricBlastRingModel = GetDrawingOfSet(0, electricBlastSet);
    electricBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&electricBlastRingModel, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    PsxRotMatrix((EffectScratchVector *)&electricBlastRingAngleX, (PsxTurnMatrix *)modelMatrix);
    electricBlastRingScaleZ = theSelf->frame * 800;
    electricBlastRingScaleY = electricBlastRingScaleZ;
    electricBlastRingScaleX = electricBlastRingScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&electricBlastRingScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = 0;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    electricBlastRingFade = 128 - theSelf->frame * 6;
    electricBlastRingModel = GetDrawingOfSet(1, electricBlastSet);
    electricBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&electricBlastRingModel, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    if (battlePaused) {
    } else {
        curEdgeRadius = theSelf->frame * 240;
        newPiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricBlastFragment)];
        for (theI = 0; theI < 2; theI++) {
            oneAngle = rand() % 0x1000;
            newPiece->x = PsxCos(oneAngle) * curEdgeRadius >> 12;
            newPiece->z = PsxSin(oneAngle) * curEdgeRadius >> 12;
            newPiece->y = 0;
            newPiece->stepC = rand() % 7;
        }
        if (!(theSelf->frame % 2)) {
            newPiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricBlastStone)];
            oneAngle = rand() % 0x1000;
            newPiece->x = PsxCos(oneAngle) * curEdgeRadius >> 12;
            newPiece->z = PsxSin(oneAngle) * curEdgeRadius >> 12;
            newPiece->y = 0;
            newPiece->stepC = rand() % 4;
            newPiece->valueC = rand() % 0x1000;
        }
        for (theI = 0; theI < 3; theI++) {
            newPiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawElectricBlastDust)];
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

/* WHAT IT DOES: Draws one puff of dust thrown up by the electric blast.
 * HOW: Shows the sprite once; the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00512207 ff7 DrawElectricBlastDust */
void DrawElectricBlastDust(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x3000, 0);
    electricBlastDustFrame = task->frame;
    electricBlastDustTexture = GetSpriteOfSet(18, electricBlastSet);
    electricBlastDustAnimation = GetSecondOfSet(18, electricBlastSet);
    electricBlastPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&electricBlastDustAnimation, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame == electricBlastDustAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one stone thrown up by the electric blast.
 * HOW: The stone is one of four models. It rises by 400 a frame, rolls, and fades until it is
 *      gone after 15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005122CE ff7 DrawElectricBlastStone */
void DrawElectricBlastStone(void)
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
    electricBlastStoneScaleZ = 0x1000;
    electricBlastStoneScaleY = electricBlastStoneScaleZ;
    electricBlastStoneScaleX = electricBlastStoneScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&electricBlastStoneScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    electricBlastStoneFade = 128 - theSelf->frame * 8;
    electricBlastStoneModel = GetDrawingOfSet(electricBlastStoneModels[theSelf->stepC], electricBlastSet);
    electricBlastPacketPointer = DrawEffectModel((ModelDrawRequest *)&electricBlastStoneModel, battleOrderingTable + 112, 12, electricBlastPacketPointer);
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

/* WHAT IT DOES: Draws one small fragment thrown up by the electric blast.
 * HOW: Keeps to one frame of the sprite, rises by 300 a frame and fades until it is gone after
 *      15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00512445 ff7 DrawElectricBlastFragment */
void DrawElectricBlastFragment(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    electricBlastFragmentFrame = task->stepC;
    electricBlastFragmentBlue = 128 - task->frame * 8;
    electricBlastFragmentGreen = electricBlastFragmentBlue;
    electricBlastFragmentRed = electricBlastFragmentGreen;
    electricBlastFragmentTexture = GetSpriteOfSet(17, electricBlastSet);
    electricBlastFragmentAnimation = GetSecondOfSet(17, electricBlastSet);
    electricBlastPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&electricBlastFragmentAnimation, battleOrderingTable + 112, 12, electricBlastPacketPointer);
    if (battlePaused) {
    } else {
        task->y -= 300;
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}
