#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named HO_DEN,
 *      discharge, unless they are there already.
 * HOW: Asks for the 22 files of the folder SPECIAL/HO_DEN with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x005101A0 ff7 LoadHoDenDrawings */
void LoadHoDenDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !hoDenSet) {
        fileCount = 22;
        drawings = hoDenFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/HO_DEN", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&hoDenSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that shoots an electric beam at its
 *      target. The game's name for its files is HO_DEN, discharge.
 * HOW: Sets the brightness of the beam and of its tip to full and starts the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00510230 ff7 StartHoDenEffect */
void StartHoDenEffect(int targets, int attacker)
{
    hoDenBeamBrightness = 8;
    hoDenTipBrightness = 8;
    StartHoDenTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Ho-den attack on all its targets.
 * HOW: Loads the drawings and starts the effect on each target with 4 frames between them.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00510257 ff7 StartHoDenTargets */
void StartHoDenTargets(int targets, int attacker)
{
    LoadHoDenDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartHoDenOnTarget);
}

/* WHAT IT DOES: Starts the electric beam of the Ho-den attack for one target.
 * HOW: Takes the place of the attacker's tenth attach part and of the target's middle and makes
 *      the matrix that points from one to the other. All targets share this matrix. The stage
 *      goes dark in 20 frames and sound 456 is played.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00510278 ff7 StartHoDenOnTarget */
void StartHoDenOnTarget(int victim, int attacker)
{
    s16 way[2];
    s16 wayZ;
    MovingEffectTask *started;
    int unused;

    started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHoDen)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    way[0] = started->stepX - started->x;
    way[1] = started->stepY - started->y;
    wayZ = started->stepZ - started->z;
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)hoDenMatrix);
    started->target = victim;
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 20);
    PlayBattleSoundAtActor(456, attacker, 64);
}

/* WHAT IT DOES: Runs the Ho-den attack on one target frame by frame.
 * HOW: Frame 0 starts the glow at the attacker, and frames 0, 4 and 8 start shells of light
 *      that close on it. On frame 20 the beam and its tip start, each with the distance to the
 *      target; until frame 27 one bolt a frame flickers round the start of the beam. From frame
 *      28 to 42 two sparks a frame appear round the target, which is hit on frame 35 with sound
 *      250. After 45 frames the stage gets its light back and the task ends. Stands still while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051037D ff7 RunHoDen */
void RunHoDen(void)
{
    int curUnused[3];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 length;
    MovingEffectTask *current;
    s16 difference[2];
    s16 gapZ;
    int unusedNow[2];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHoDenGlow)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
        }
        if (current->frame < 12 && !(current->frame % 4)) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHoDenShell)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
        }
        if (current->frame >= 20 && current->frame < 28) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHoDenBolt)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->stepC = rand() % 4;
            child->stepX = 0xfc00;
            child->stepZ = 0;
            child->stepY = rand() % 0x1000;
        }
        if (current->frame == 20) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHoDenBeam)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            difference[0] = current->stepX - child->x;
            difference[1] = current->stepY - child->y;
            gapZ = current->stepZ - child->z;
            length = PsxSquareRoot0(difference[0] * difference[0] + difference[1] * difference[1] + gapZ * gapZ);
            child->valueD = length * 0x1200 / 0xbb8;
            child->stepD = 0;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHoDenTip)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->valueD = length;
            child->stepD = 0;
        }
        if (current->frame > 27 && current->frame < 43) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHoDenSpark)];
                child->x = current->stepX + rand() % 0x4b0 + (-600);
                child->y = current->stepY + rand() % 0x4b0 + (-600);
                child->z = current->stepZ + rand() % 0x4b0 + (-600);
            }
        }
        if (current->frame == 35) {
            ShowTargetHit(current->target);
            PlayBattleSoundAtActor(250, current->target, 64);
        }
        current->frame++;
        if (current->frame == 45) {
            FadeStageBrightness(0, 10);
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark round the target of the Ho-den attack.
 * HOW: The picture faces the camera at twice its size, shows one frame after the other and ends
 *      after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051077D ff7 DrawHoDenSpark */
void DrawHoDenSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    hoDenSparkSprite = GetSecondOfSet(21, hoDenSet);
    hoDenSparkTexture = GetSpriteOfSet(21, hoDenSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    hoDenSparkFrame = task->frame;
    hoDenPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hoDenSparkSprite, battleOrderingTable + 112, 12, hoDenPacketPointer);
    if (!battlePaused && hoDenSparkSprite) {
        task->frame++;
        if (task->frame >= hoDenSparkSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the glow at the attacker in the Ho-den attack.
 * HOW: The picture faces the camera and flickers between two frames. It grows by 200 of 4096 a
 *      frame, gets darker from frame 28 and ends after 36. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051084E ff7 DrawHoDenGlow */
void DrawHoDenGlow(void)
{
    s16 brightness;
    EffectTask *current;

    current = &effectTasks[currentEffectTask];
    hoDenGlowSprite = GetSecondOfSet(20, hoDenSet);
    hoDenGlowTexture = GetSpriteOfSet(20, hoDenSet);
    brightness = current->frame < 28 ? 8 : 36 - current->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)current + 4), current->frame * 200 + 0x2000, 0);
    hoDenGlowFrame = current->frame % 2;
    hoDenGlowBlue = brightness * 16;
    hoDenGlowGreen = hoDenGlowBlue;
    hoDenGlowRed = hoDenGlowGreen;
    hoDenPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hoDenGlowSprite, battleOrderingTable + 112, 12, hoDenPacketPointer);
    if (!battlePaused) {
        current->frame++;
        if (current->frame == 36) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the light that gathers at the attacker before the beam of the Ho-den
 *      attack.
 * HOW: Draws one model twice, turning in opposite directions and in two sizes. Both shrink to
 *      nothing in 20 frames while they get brighter. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051097B ff7 DrawHoDenShell */
void DrawHoDenShell(void)
{
    s16 spin[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    hoDenShellModel = GetDrawingOfSet(0, hoDenSet);
    spin[0] = task->frame * 64;
    spin[1] = task->frame * 128;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    hoDenShellScaleZ = 0x2000 - task->frame * 409;
    hoDenShellScaleY = hoDenShellScaleZ;
    hoDenShellScaleX = hoDenShellScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&hoDenShellScaleX);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    hoDenShellFade = task->frame * 6;
    hoDenPacketPointer = DrawEffectModel((ModelDrawRequest *)&hoDenShellModel, battleOrderingTable + 112, 12, hoDenPacketPointer);
    spin[0] = task->frame * 64;
    spin[1] = -task->frame * 128;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    hoDenShellScaleZ = 0x1800 - task->frame * 307;
    hoDenShellScaleY = hoDenShellScaleZ;
    hoDenShellScaleX = hoDenShellScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&hoDenShellScaleX);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    hoDenPacketPointer = DrawEffectModel((ModelDrawRequest *)&hoDenShellModel, battleOrderingTable + 112, 12, hoDenPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the beam of the Ho-den attack.
 * HOW: Runs through seven models, 7 to 13; the numbers before and after them in the list are
 *      never used. The beam reaches the target after 10 frames and goes on growing until it
 *      ends after 16. It gets darker from frame 9. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00510BB9 ff7 DrawHoDenBeam */
void DrawHoDenBeam(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int firstDrawing;
    int drawingB;
    int thirdPicture;
    int fourthPicture;
    int drawingE;
    int drawingF;
    int oneSeventhDrawing;
    int pictureH;
    int ownNinthDrawing;
    int tenthDrawingWord;
    int theEleventhDrawing;
    int oneTwelfthDrawing;
    ShownEffectTask *taskNow;
    int screenMatrix[8];

    taskNow = (ShownEffectTask *)&effectTasks[currentEffectTask];
    firstDrawing = 5;
    drawingB = 6;
    thirdPicture = 7;
    fourthPicture = 8;
    drawingE = 9;
    drawingF = 10;
    oneSeventhDrawing = 11;
    pictureH = 12;
    ownNinthDrawing = 13;
    tenthDrawingWord = 14;
    theEleventhDrawing = 15;
    oneTwelfthDrawing = 16;
    PsxRotMatrixYXZ((EffectScratchVector *)hoDenBeamTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)hoDenMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    hoDenBeamLength = taskNow->valueD * taskNow->frame / 10;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)hoDenBeamScale);
    *(int *)((char *)shiftXY + 2) = taskNow->x;
    *(int *)((char *)shiftXY + 6) = taskNow->y;
    *(int *)((char *)shiftDepth + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    hoDenBeamFade = hoDenBeamBrightness * 16;
    hoDenBeamModel = GetDrawingOfSet(*(int *)((char *)&thirdPicture + (taskNow->frame % 7) * 4), hoDenSet);
    hoDenPacketPointer = DrawEffectModel((ModelDrawRequest *)&hoDenBeamModel, battleOrderingTable + 112, 12, hoDenPacketPointer);
    if (battlePaused) {
    } else {
        if (taskNow->frame > 8) {
            hoDenBeamBrightness--;
        }
        taskNow->frame++;
        if (taskNow->frame == 16) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the tip of the beam of the Ho-den attack.
 * HOW: The tip flies along the beam and is at the target after 10 frames. Three models in the
 *      direction of the beam and a flickering glow are drawn on top of each other. They get
 *      darker from frame 9 and end after 16. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00510D78 ff7 DrawHoDenTip */
void DrawHoDenTip(void)
{
    int depthFlags;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    ShownEffectTask *task;
    int viewMatrix[8];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    hoDenTipGlowSprite = GetSecondOfSet(20, hoDenSet);
    hoDenTipGlowTexture = GetSpriteOfSet(20, hoDenSet);
    hoDenTipX = 0;
    hoDenTipY = 0;
    hoDenTipZ = task->valueD * task->frame / 10;
    hoDenMatrixX = task->x;
    hoDenMatrixY = task->y;
    hoDenMatrixZ = task->z;
    PsxSetRotMatrix((PsxTurnMatrix *)hoDenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)hoDenMatrix);
    PsxRotTransSV((EffectScratchVector *)&hoDenTipX, (EffectScratchVector *)&hoDenTipX, &depthFlags);
    PsxRotMatrixYXZ((EffectScratchVector *)hoDenTipTurn, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)hoDenMatrix, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)hoDenTipScale);
    *(int *)((char *)theShiftXY + 2) = hoDenTipX;
    *(int *)((char *)theShiftXY + 6) = hoDenTipY;
    *(int *)((char *)shiftDepth + 2) = hoDenTipZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    hoDenTipFade = hoDenTipBrightness * 16;
    hoDenTipModel = GetDrawingOfSet(17, hoDenSet);
    hoDenPacketPointer = DrawEffectModel((ModelDrawRequest *)&hoDenTipModel, battleOrderingTable + 112, 12, hoDenPacketPointer);
    hoDenTipModel = GetDrawingOfSet(18, hoDenSet);
    hoDenPacketPointer = DrawEffectModel((ModelDrawRequest *)&hoDenTipModel, battleOrderingTable + 112, 12, hoDenPacketPointer);
    hoDenTipModel = GetDrawingOfSet(19, hoDenSet);
    hoDenPacketPointer = DrawEffectModel((ModelDrawRequest *)&hoDenTipModel, battleOrderingTable + 112, 12, hoDenPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)&hoDenTipX, 0x3000, 0);
    hoDenTipGlowBlue = hoDenTipBrightness * 20;
    hoDenTipGlowGreen = hoDenTipGlowBlue;
    hoDenTipGlowRed = hoDenTipGlowGreen;
    hoDenTipGlowFrame = task->frame % 2;
    hoDenPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hoDenTipGlowSprite, battleOrderingTable + 112, 12, hoDenPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame > 8) {
            hoDenTipBrightness--;
        }
        task->frame++;
        if (task->frame == 16) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one bolt of electricity round the start of the beam in the Ho-den attack.
 * HOW: Shows one of four models in the direction of the beam, turned about it by chance. It
 *      gets darker by a quarter a frame and ends after 4. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00511050 ff7 DrawHoDenBolt */
void DrawHoDenBolt(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int firstDrawing;
    int drawingB;
    int theThirdDrawing;
    int fourthDrawing;
    ShownEffectTask *current;
    int screenMatrix[8];

    current = (ShownEffectTask *)&effectTasks[currentEffectTask];
    firstDrawing = 1;
    drawingB = 2;
    theThirdDrawing = 3;
    fourthDrawing = 4;
    PsxRotMatrix((EffectScratchVector *)((int)current + 12), (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)hoDenMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)hoDenBoltScale);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = current->y;
    *(int *)((char *)shiftDepth + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    hoDenBoltFade = 128 - current->frame * 32;
    hoDenBoltModel = GetDrawingOfSet(*(int *)((char *)&firstDrawing + current->stepC * 4), hoDenSet);
    hoDenPacketPointer = DrawEffectModel((ModelDrawRequest *)&hoDenBoltModel, battleOrderingTable + 112, 12, hoDenPacketPointer);
    if (battlePaused) {
    } else {
        current->frame++;
        if (current->frame == 4) {
            current->state = 0xffff;
        }
    }
}
