#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that sends out a wave of
 *      cold.
 * HOW: Sets the brightness of the ball of cold and of the blue screen first. Then, unless the
 *      battle's resources are missing or the set is there already, asks for the 20 files of the
 *      folder SPECIAL/REIKI with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the cold wave is loaded and its brightness is set back. */
/* @implements 0x00534DF0 ff7 LoadColdWaveEffect */
void LoadColdWaveEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    coldWaveScreenBlue = 0;
    coldWaveBallLight = 16;
    if (battleResources && !coldWaveSet) {
        myDrawingCount = 20;
        drawings = coldWaveFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/REIKI", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&coldWaveSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that sends out a wave of cold.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00534E92 ff7 StartColdWaveEffect */
void StartColdWaveEffect(int targets, int attacker)
{
    StartColdWaveTask(targets, attacker);
}

/* WHAT IT DOES: Loads the cold wave and starts the task that directs it, with its sound.
 * HOW: Notes the targets, a point on the attacker and the middle of the targets; the two points
 *      are not used after that.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00534EA7 ff7 StartColdWaveTask */
void StartColdWaveTask(int targets, int attacker)
{
    int newTask;

    LoadColdWaveEffect();
    coldWaveTargets = targets;
    newTask = StartEffectTask((int)RunColdWaveEffect) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)(newTask + 4));
    GetTargetsCentre(targets, (PointWork *)(newTask + 12));
    PlayBattleSoundAtActor(356, attacker, 0);
}

/* WHAT IT DOES: Directs the wave of cold.
 * HOW: Frame 0 starts the ball of cold and the wave on the ground, both in the middle of the
 *      battle at a height of 1200, and lets the stage go black. Frame 12 turns the screen blue,
 *      frame 28 brings the stage back to its light, and frame 35 shows the hit on all targets.
 *      Ends on frame 50; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00534F25 ff7 RunColdWaveEffect */
void RunColdWaveEffect(void)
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
            newTask = &effectTasks[StartEffectTask((int)DrawColdWaveBall)];
            newTask->x = 0;
            newTask->y = 0xfb50;
            newTask->z = 0;
            newTask = &effectTasks[StartEffectTask((int)DrawColdWaveGroundRing)];
            newTask->x = 0;
            newTask->y = 0xfb50;
            newTask->z = 0;
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            FadeStageBrightness(0x1000, 16);
        }
        if (ownTask->frame == 12) {
            StartEffectTask((int)RunColdWaveBlueScreen);
        }
        if (ownTask->frame == 28) {
            FadeStageBrightness(0, 16);
        }
        if (ownTask->frame == 35) {
            for (i = 0; i < 10; i++) {
                if (coldWaveTargets & 1 << i) {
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

/* WHAT IT DOES: Turns the whole screen blue and back again.
 * HOW: The blue grows by 15 a frame for 16 frames, stays for one frame and goes down by 15 a
 *      frame. Ends on frame 32.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005350A2 ff7 RunColdWaveBlueScreen */
void RunColdWaveBlueScreen(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(0, 0, coldWaveScreenBlue);
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            coldWaveScreenBlue += 15;
        }
        if (task->frame > 16) {
            coldWaveScreenBlue -= 15;
        }
        task->frame++;
        if (task->frame == 32) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of cold with its light in the middle and shakes the camera.
 * HOW: The ball grows by a quarter of its size on every frame. Its outer shell, one of ten
 *      inner shells in turn, and a sprite of light are drawn in the same place. The point the
 *      camera looks at jumps up and down by 32. The light goes down after frame 14; ends on
 *      frame 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00535144 ff7 DrawColdWaveBall */
void DrawColdWaveBall(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    EffectTask *theSelf;
    int screenMatrix[8];

    theSelf = &effectTasks[currentEffectTask];
    coldWaveLightAnimation = GetSecondOfSet(18, coldWaveSet);
    coldWaveLightTexture = GetSpriteOfSet(18, coldWaveSet);
    angleZ = 0;
    turnAngles[0] = angleZ;
    turnAngles[1] = 0;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)modelMatrix);
    coldWaveBallScaleZ = theSelf->frame * 0x400;
    coldWaveBallScaleY = coldWaveBallScaleZ;
    coldWaveBallScaleX = coldWaveBallScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&coldWaveBallScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    coldWaveShellModel = GetDrawingOfSet(1, coldWaveSet);
    coldWaveShellFlags = 168;
    coldWaveShellFade = 0x1000 - coldWaveBallLight * 128;
    coldWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&coldWaveShellModel, battleOrderingTable + 112, 12, coldWavePacketPointer);
    coldWaveShellModel = GetDrawingOfSet(coldWaveInnerModels[theSelf->frame % 10], coldWaveSet);
    coldWaveShellFlags = 40;
    coldWaveShellFade = coldWaveBallLight * 8;
    coldWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&coldWaveShellModel, battleOrderingTable + 112, 12, coldWavePacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)theSelf + 4), 0x2000, 0);
    coldWaveLightBlue = coldWaveBallLight * 8;
    coldWaveLightGreen = coldWaveLightBlue;
    coldWaveLightRed = coldWaveLightGreen;
    coldWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&coldWaveLightAnimation, battleOrderingTable + 112, 12, coldWavePacketPointer);
    if (battlePaused) {
    } else {
        cameraTargetY += 32 - theSelf->frame % 2 * 64;
        if (theSelf->frame > 14) {
            coldWaveBallLight--;
        }
        theSelf->frame++;
        if (theSelf->frame == 30) {
            theSelf->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring and the shadow of the cold wave and throws up dust, stones and
 *      fragments along its edge.
 * HOW: The ring turns and grows at the height of the ball, the shadow lies flat on the ground;
 *      both fade. On every frame one fragment, one stone and four puffs of dust start at random
 *      places of a circle that grows by 240 a frame. The fragment is started outside the loop,
 *      so its two rounds set the same one. Ends on frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005353D3 ff7 DrawColdWaveGroundRing */
void DrawColdWaveGroundRing(void)
{
    int ownUnused;
    s16 turnAngles[2];
    s16 angleZ;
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
    coldWaveRingModel = GetDrawingOfSet(0, coldWaveSet);
    coldWaveShadowAnimation = GetSecondOfSet(19, coldWaveSet);
    coldWaveShadowTexture = GetSpriteOfSet(19, coldWaveSet);
    turnAngles[0] = 0;
    turnAngles[1] = theSelf->frame * 64;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    coldWaveRingScaleZ = theSelf->frame * 0x7d0;
    coldWaveRingScaleY = coldWaveRingScaleZ;
    coldWaveRingScaleX = coldWaveRingScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&coldWaveRingScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    coldWaveRingFade = 128 - theSelf->frame * 6;
    coldWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&coldWaveRingModel, battleOrderingTable + 112, 12, coldWavePacketPointer);
    turnAngles[1] = 0;
    angleZ = turnAngles[1];
    turnAngles[0] = 0x400;
    PsxRotMatrix((EffectScratchVector *)turnAngles, (PsxTurnMatrix *)modelMatrix);
    coldWaveRingScaleZ = theSelf->frame * 800;
    coldWaveRingScaleY = coldWaveRingScaleZ;
    coldWaveRingScaleX = coldWaveRingScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&coldWaveRingScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = 0;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    coldWaveShadowBlue = 128 - theSelf->frame * 6;
    coldWaveShadowGreen = coldWaveShadowBlue;
    coldWaveShadowRed = coldWaveShadowGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&coldWaveShadowAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        curEdgeRadius = theSelf->frame * 240;
        newPiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawColdWaveFragment)];
        for (theI = 0; theI < 2; theI++) {
            oneAngle = rand() % 0x1000;
            newPiece->x = PsxCos(oneAngle) * curEdgeRadius >> 12;
            newPiece->z = PsxSin(oneAngle) * curEdgeRadius >> 12;
            newPiece->y = 0;
            newPiece->stepC = rand() % 16;
        }
        newPiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawColdWaveStone)];
        oneAngle = rand() % 0x1000;
        newPiece->x = PsxCos(oneAngle) * curEdgeRadius >> 12;
        newPiece->z = PsxSin(oneAngle) * curEdgeRadius >> 12;
        newPiece->y = 0;
        newPiece->stepC = rand() % 4;
        newPiece->valueC = rand() % 0x1000;
        for (theI = 0; theI < 4; theI++) {
            newPiece = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawColdWaveDust)];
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

/* WHAT IT DOES: Draws one puff of dust thrown up by the cold wave.
 * HOW: Shows the sprite once with a shared texture of the battle; the task ends after its last
 *      frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00535850 ff7 DrawColdWaveDust */
void DrawColdWaveDust(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    coldWaveDustAnimation = GetSecondOfSet(17, coldWaveSet);
    coldWaveDustTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    coldWaveDustFrame = task->frame;
    coldWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&coldWaveDustAnimation, battleOrderingTable + 112, 12, coldWavePacketPointer);
    if (!battlePaused && coldWaveDustAnimation) {
        task->frame++;
        if (task->frame >= coldWaveDustAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one stone thrown up by the cold wave.
 * HOW: The stone is one of four models. It rises by 100 a frame, rolls, and fades until it is
 *      gone after 15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00535921 ff7 DrawColdWaveStone */
void DrawColdWaveStone(void)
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
    coldWaveStoneScaleZ = 0x1000;
    coldWaveStoneScaleY = coldWaveStoneScaleZ;
    coldWaveStoneScaleX = coldWaveStoneScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&coldWaveStoneScaleX);
    *(int *)((char *)shift + 2) = theSelf->x;
    *(int *)((char *)shift + 6) = theSelf->y;
    *(int *)((char *)shiftZ + 2) = theSelf->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    coldWaveStoneFade = 128 - theSelf->frame * 8;
    coldWaveStoneModel = GetDrawingOfSet(coldWaveStoneModels[theSelf->stepC], coldWaveSet);
    coldWavePacketPointer = DrawEffectModel((ModelDrawRequest *)&coldWaveStoneModel, battleOrderingTable + 112, 12, coldWavePacketPointer);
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

/* WHAT IT DOES: Draws one small fragment thrown up by the cold wave.
 * HOW: Keeps to one frame of the sprite, rises by 300 a frame and fades until it is gone after
 *      15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00535A98 ff7 DrawColdWaveFragment */
void DrawColdWaveFragment(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    coldWaveFragmentAnimation = GetSecondOfSet(16, coldWaveSet);
    coldWaveFragmentTexture = GetSpriteOfSet(16, coldWaveSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    coldWaveFragmentFrame = task->stepC;
    coldWaveFragmentBlue = 128 - task->frame * 8;
    coldWaveFragmentGreen = coldWaveFragmentBlue;
    coldWaveFragmentRed = coldWaveFragmentGreen;
    coldWavePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&coldWaveFragmentAnimation, battleOrderingTable + 112, 12, coldWavePacketPointer);
    if (battlePaused) {
    } else {
        task->y -= 300;
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}
