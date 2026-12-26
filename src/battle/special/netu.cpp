#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that sends out a wave of
 *      heat.
 * HOW: Sets the brightness of the ball of heat and of the red screen first. Then, unless the
 *      battle's resources are missing or the set is there already, asks for the 20 files of the
 *      folder SPECIAL/NETU with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the heat wave is loaded and its brightness is set back. */
/* @implements 0x0053BF10 ff7 LoadHeatWaveEffect */
void LoadHeatWaveEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    heatWaveScreenRed = 0;
    heatWaveBallLight = 16;
    if (battleResources && !heatWaveSet) {
        myDrawingCount = 20;
        drawings = heatWaveFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/NETU", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&heatWaveSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that sends out a wave of heat.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053BFB2 ff7 StartHeatWaveEffect */
void StartHeatWaveEffect(int targets, int attacker)
{
    StartHeatWaveTask(targets, attacker);
}

/* WHAT IT DOES: Loads the heat wave and starts the task that directs it.
 * HOW: Notes the targets, a point on the attacker and the middle of the targets; the two points
 *      are not used after that.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053BFC7 ff7 StartHeatWaveTask */
void StartHeatWaveTask(int targets, int attacker)
{
    int newTask;

    LoadHeatWaveEffect();
    heatWaveTargets = targets;
    newTask = StartEffectTask((int)RunHeatWaveEffect) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)(newTask + 4));
    GetTargetsCentre(targets, (PointWork *)(newTask + 12));
}

/* WHAT IT DOES: Directs the wave of heat.
 * HOW: Frame 0 starts the ball of heat and the wave on the ground, both in the middle of the
 *      battle at a height of 1200. Frame 12 turns the screen red, frame 28 brings the stage
 *      back to its light, and frame 35 shows the hit on all targets. Ends on frame 50; halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053C031 ff7 RunHeatWaveEffect */
void RunHeatWaveEffect(void)
{
    int ownUnused[13];
    EffectTask *newTask;
    int unusedWord;
    s16 i;
    int notUsed;
    EffectTask *ownTask;

    ownTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            newTask = &effectTasks[StartEffectTask((int)DrawHeatWaveBall)];
            newTask->x = 0;
            newTask->y = 0xfb50;
            newTask->z = 0;
            newTask = &effectTasks[StartEffectTask((int)DrawHeatWaveGroundRing)];
            newTask->x = 0;
            newTask->y = 0xfb50;
            newTask->z = 0;
        }
        if (ownTask->frame == 12) {
            StartEffectTask((int)RunHeatWaveRedScreen);
        }
        if (ownTask->frame == 28) {
            FadeStageBrightness(0, 16);
        }
        if (ownTask->frame == 35) {
            for (i = 0; i < 10; i++) {
                if (heatWaveTargets & 1 << i) {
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

/* WHAT IT DOES: Turns the whole screen red and back again.
 * HOW: The red grows by 15 a frame for 16 frames, stays for one frame and goes down by 15 a
 *      frame. Ends on frame 32.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053C17E ff7 RunHeatWaveRedScreen */
void RunHeatWaveRedScreen(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(heatWaveScreenRed, 0, 0);
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            heatWaveScreenRed += 15;
        }
        if (task->frame > 16) {
            heatWaveScreenRed -= 15;
        }
        task->frame++;
        if (task->frame == 32) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of heat with its light in the middle and shakes the camera.
 * HOW: The ball grows by a quarter of its size on every frame. Its outer shell, one of ten
 *      inner shells in turn, and a sprite of light are drawn in the same place. The point the
 *      camera looks at jumps up and down by 32. The light goes down after frame 14; ends on
 *      frame 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053C220 ff7 DrawHeatWaveBall */
void DrawHeatWaveBall(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    EffectTask *theSelf;
    int screenMatrix[8];

    theSelf = &effectTasks[currentEffectTask];
    heatWaveLightAnimation = GetSecondOfSet(18, heatWaveSet);
    heatWaveLightTexture = GetSpriteOfSet(18, heatWaveSet);
    angleZ = 0;
    turnAngles[0] = angleZ;
    turnAngles[1] = 0;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)modelMatrix);
    heatWaveBallScaleZ = theSelf->frame * 0x400;
    heatWaveBallScaleY = heatWaveBallScaleZ;
    heatWaveBallScaleX = heatWaveBallScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&heatWaveBallScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    heatWaveShellModel = GetDrawingOfSet(1, heatWaveSet);
    heatWaveShellFlags = 168;
    heatWaveShellFade = 0x1000 - heatWaveBallLight * 128;
    heatWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&heatWaveShellModel, battleOrderingTable + 112, 12, heatWavePacketPointer);
    heatWaveShellModel = GetDrawingOfSet(heatWaveInnerModels[theSelf->frame % 10], heatWaveSet);
    heatWaveShellFlags = 40;
    heatWaveShellFade = heatWaveBallLight * 8;
    heatWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&heatWaveShellModel, battleOrderingTable + 112, 12, heatWavePacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)theSelf + 4), 0x2000, 0);
    heatWaveLightBlue = heatWaveBallLight * 8;
    heatWaveLightGreen = heatWaveLightBlue;
    heatWaveLightRed = heatWaveLightGreen;
    heatWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&heatWaveLightAnimation, battleOrderingTable + 112, 12, heatWavePacketPointer);
    if (battlePaused) {
    } else {
        cameraTargetY += 32 - theSelf->frame % 2 * 64;
        if (theSelf->frame > 14) {
            heatWaveBallLight--;
        }
        theSelf->frame++;
        if (theSelf->frame == 30) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring and the shadow of the heat wave and throws up dust, stones and
 *      fragments along its edge.
 * HOW: The ring turns and grows at the height of the ball, the shadow lies flat on the ground;
 *      both fade. On every frame two fragments, one stone and four puffs of dust start at
 *      random places of a circle that grows by 240 a frame. Ends on frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053C4AF ff7 DrawHeatWaveGroundRing */
void DrawHeatWaveGroundRing(void)
{
    int ownUnused;
    s16 turnAngles[2];
    s16 rollAngle;
    int myModelMatrix[4];
    int shiftUsed[2];
    int matrixShiftZ[2];
    ShownEffectTask *thePiece;
    s16 index;
    EffectTask *task;
    int viewMatrix[8];
    s16 ownEdgeRadius;
    s16 angle;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    heatWaveRingModel = GetDrawingOfSet(0, heatWaveSet);
    heatWaveShadowAnimation = GetSecondOfSet(19, heatWaveSet);
    heatWaveShadowTexture = GetSpriteOfSet(19, heatWaveSet);
    turnAngles[0] = 0;
    turnAngles[1] = task->frame * 64;
    rollAngle = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)myModelMatrix);
    scaleZ = task->frame * 0x7d0;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftUsed + 2) = task->x;
    *(int *)((char *)shiftUsed + 6) = task->y;
    *(int *)((char *)matrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    heatWaveRingFade = 128 - task->frame * 6;
    heatWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&heatWaveRingModel, battleOrderingTable + 112, 12, heatWavePacketPointer);
    turnAngles[1] = 0;
    rollAngle = turnAngles[1];
    turnAngles[0] = 0x400;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)myModelMatrix);
    scaleZ = task->frame * 800;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftUsed + 2) = task->x;
    *(int *)((char *)shiftUsed + 6) = 0;
    *(int *)((char *)matrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    heatWaveShadowBlue = 128 - task->frame * 6;
    heatWaveShadowGreen = heatWaveShadowBlue;
    heatWaveShadowRed = heatWaveShadowGreen;
    heatWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&heatWaveShadowAnimation, battleOrderingTable + 112, 12, heatWavePacketPointer);
    if (battlePaused) {
    } else {
        ownEdgeRadius = task->frame * 240;
        for (index = 0; index < 2; index++) {
            thePiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawHeatWaveFragment)];
            angle = rand() % 0x1000;
            thePiece->x = PsxCos(angle) * ownEdgeRadius >> 12;
            thePiece->z = PsxSin(angle) * ownEdgeRadius >> 12;
            thePiece->y = 0;
            thePiece->stepC = rand() % 16;
        }
        thePiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawHeatWaveStone)];
        angle = rand() % 0x1000;
        thePiece->x = PsxCos(angle) * ownEdgeRadius >> 12;
        thePiece->z = PsxSin(angle) * ownEdgeRadius >> 12;
        thePiece->y = 0;
        thePiece->stepC = rand() % 4;
        thePiece->valueC = rand() % 0x1000;
        for (index = 0; index < 4; index++) {
            thePiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawHeatWaveDust)];
            angle = rand() % 0x1000;
            thePiece->x = PsxCos(angle) * ownEdgeRadius >> 12;
            thePiece->z = PsxSin(angle) * ownEdgeRadius >> 12;
            thePiece->y = 0;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of dust thrown up by the heat wave.
 * HOW: Shows the sprite once with a shared texture of the battle; the task ends after its last
 *      frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053C915 ff7 DrawHeatWaveDust */
void DrawHeatWaveDust(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    heatWaveDustAnimation = GetSecondOfSet(17, heatWaveSet);
    heatWaveDustTexture = GetBattleTexture(3, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    heatWaveDustFrame = task->frame;
    heatWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&heatWaveDustAnimation, battleOrderingTable + 112, 12, heatWavePacketPointer);
    if (!battlePaused && heatWaveDustAnimation) {
        task->frame++;
        if (task->frame >= heatWaveDustAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one stone thrown up by the heat wave.
 * HOW: The stone is one of four models. It rises by 100 a frame, rolls, and fades until it is
 *      gone after 15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053C9E6 ff7 DrawHeatWaveStone */
void DrawHeatWaveStone(void)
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
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)heatWaveStoneScale);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    heatWaveStoneFade = 128 - theSelf->frame * 8;
    heatWaveStoneModel = GetDrawingOfSet(heatWaveStoneModels[theSelf->stepC], heatWaveSet);
    heatWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&heatWaveStoneModel, battleOrderingTable + 112, 12, heatWavePacketPointer);
    if (battlePaused) {
    } else {
        theSelf->y -= 100;
        theSelf->valueC += 256;
        theSelf->frame++;
        if (theSelf->frame == 15) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one small fragment thrown up by the heat wave.
 * HOW: Keeps to one frame of the sprite, rises by 300 a frame and fades until it is gone after
 *      15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053CB3F ff7 DrawHeatWaveFragment */
void DrawHeatWaveFragment(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    heatWaveFragmentAnimation = GetSecondOfSet(16, heatWaveSet);
    heatWaveFragmentTexture = GetSpriteOfSet(16, heatWaveSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    heatWaveFragmentFrame = task->stepC;
    heatWaveFragmentBlue = 128 - task->frame * 8;
    heatWaveFragmentGreen = heatWaveFragmentBlue;
    heatWaveFragmentRed = heatWaveFragmentGreen;
    heatWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&heatWaveFragmentAnimation, battleOrderingTable + 112, 12, heatWavePacketPointer);
    if (battlePaused) {
    } else {
        task->y -= 300;
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}
