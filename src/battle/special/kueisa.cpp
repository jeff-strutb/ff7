#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KUEISA,
 *      quasar, unless they are there already.
 * HOW: Asks for the 26 files of the folder SPECIAL/KUEISA with keep kind 0. Does nothing while
 *      the battle has no resources. Sets the brightness of the core to 0 and that of the ball
 *      to full first.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00545FA0 ff7 LoadKueisaDrawings */
void LoadKueisaDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    kueisaCoreBrightness = 0;
    kueisaBallBrightness = 16;
    if (battleResources && !kueisaSet) {
        fileCount = 26;
        drawings = kueisaFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KUEISA", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kueisaSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack in which a ball of light rises and
 *      bursts over all targets. The game's name for its files is KUEISA, quasar.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00546042 ff7 StartKueisaEffect */
void StartKueisaEffect(int targets, int attacker)
{
    StartKueisaTask(targets, attacker);
}

/* WHAT IT DOES: Starts the task of the Kueisa attack and notes its targets.
 * HOW: The task gets the place of the attacker's tenth attach part; the middle of the targets
 *      is kept as the aim. Loads the drawings and plays sound 305 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00546057 ff7 StartKueisaTask */
void StartKueisaTask(int targets, int attacker)
{
    int started;

    LoadKueisaDrawings();
    kueisaTargets = targets;
    started = StartEffectTask((int)RunKueisa) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)(started + 4));
    GetTargetsCentre(targets, (PointWork *)&kueisaAimX);
    PlayBattleSoundAtActor(305, attacker, 0);
}

/* WHAT IT DOES: Runs the Kueisa attack frame by frame.
 * HOW: Frame 0 starts the ball and makes the stage black at once. Frame 13 turns the screen
 *      white in 2 frames and from frame 15 the white goes again. All targets are hit on frame
 *      70. After 80 frames the stage gets its light back and the task ends. Stands still while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005460D3 ff7 RunKueisa */
void RunKueisa(void)
{
    int curUnused[13];
    EffectTask *child;
    int notUsed;
    s16 i;
    int spare;
    EffectTask *current;
    int unused[2];

    current = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!current->frame) {
        child = &effectTasks[StartEffectTask((int)RunKueisaBall)];
        child->x = current->x;
        child->y = current->y;
        child->z = current->z;
        stageFadeLevel = 0x1000;
    }
    if (current->frame == 13) {
        FadeScreenToWhite(2);
    }
    if (current->frame == 15) {
        FadeScreenFromWhite(15);
    }
    if (current->frame == 70) {
        for (i = 0; i < 10; i++) {
            if (kueisaTargets & 1 << i) {
                ShowTargetHit(i);
            }
        }
    }
    current->frame++;
    if (current->frame == 80) {
        FadeStageBrightness(0, 20);
        current->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the ball of light of the Kueisa attack and lets it burst.
 * HOW: The ball swings in size and rises by 100 a frame for 15 frames. Frame 15 changes its
 *      picture, starts the ring and the core, and starts 10 rays towards the aim. After that
 *      the ball gets darker and ends on frame 30. The number of the picture goes up with each
 *      use and nothing in this file sets it back. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00546208 ff7 RunKueisaBall */
void RunKueisaBall(void)
{
    MovingEffectTask *myStarted;
    s16 index;
    s16 gap[2];
    s16 wayZ;
    EffectTask *ball;

    ball = &effectTasks[currentEffectTask];
    kueisaBallSprite = GetSecondOfSet(20, kueisaSet);
    kueisaBallTexture = GetSpriteOfSet(20, kueisaSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)ball + 4), (PsxSin(ball->frame * 768) * 0x800 >> 12) + 0x3000, 0);
    kueisaBallFrame = kueisaBallPicture;
    kueisaBallBlue = kueisaBallBrightness * 8;
    kueisaBallGreen = kueisaBallBlue;
    kueisaBallRed = kueisaBallGreen;
    kueisaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kueisaBallSprite, battleOrderingTable + 112, 12, kueisaPacketPointer);
    if (battlePaused) {
    } else {
        if (ball->frame < 15) {
            ball->y -= 100;
        }
        if (ball->frame == 15) {
            kueisaBallPicture++;
            myStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKueisaRing)];
            myStarted->x = ball->x;
            myStarted->y = ball->y;
            myStarted->z = ball->z;
            myStarted->valueD = 0x800;
            myStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKueisaCore)];
            myStarted->x = ball->x;
            myStarted->y = ball->y;
            myStarted->z = ball->z;
            gap[0] = kueisaAimX - ball->x;
            gap[1] = kueisaAimY - ball->y;
            wayZ = kueisaAimZ - ball->z;
            BuildDirectionMatrix((PsxMatrix *)gap, (PsxMatrix *)kueisaMatrix);
            kueisaDistance = PsxSquareRoot0(gap[0] * gap[0] + gap[1] * gap[1] + wayZ * wayZ);
            for (index = 0; index < 10; index++) {
                myStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKueisaRay)];
                myStarted->x = ball->x;
                myStarted->y = ball->y;
                myStarted->z = ball->z;
                myStarted->valueD = (kueisaDistance << 12) / 0x7d0;
                myStarted->stepX = rand() % 0x400 - 512;
                myStarted->stepY = rand() % 0x400 + 512;
                myStarted->stepZ = 0x400;
                myStarted->valueC = rand() % 8;
                myStarted->stepC = index % 2;
            }
        }
        if (ball->frame > 15) {
            kueisaBallBrightness--;
        }
        ball->frame++;
        if (ball->frame == 30) {
            ball->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ray of the Kueisa attack.
 * HOW: The ray leans away from the way to the targets and is as long as the distance. The kind
 *      chooses the picture and a table of its frames, 20 long for the first and 12 for the
 *      second; at the end of the table the last four frames are repeated. The ray gets darker
 *      from frame 47 and ends after 55. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054657E ff7 DrawKueisaRay */
void DrawKueisaRay(void)
{
    int ownUnused[12];
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    s16 brightness;
    s16 tableLength;
    ShownEffectTask *taskNow;
    int screenMatrix[8];

    taskNow = (ShownEffectTask *)&effectTasks[currentEffectTask];
    brightness = taskNow->frame < 47 ? 8 : 55 - taskNow->frame;
    PsxRotMatrix((EffectScratchVector *)((int)taskNow + 12), (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)kueisaMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    kueisaRayLength = taskNow->valueD;
    kueisaRayScaleZ = 0x2000;
    kueisaRayScaleX = kueisaRayScaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&kueisaRayScaleX);
    *(int *)((char *)shiftXY + 2) = taskNow->x;
    *(int *)((char *)shiftXY + 6) = taskNow->y;
    *(int *)((char *)shiftDepth + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    if (!taskNow->stepC) {
        kueisaRaySprite = GetSecondOfSet(23, kueisaSet);
        kueisaRayTexture = GetSpriteOfSet(23, kueisaSet);
    } else {
        kueisaRaySprite = GetSecondOfSet(24, kueisaSet);
        kueisaRayTexture = GetSpriteOfSet(24, kueisaSet);
    }
    kueisaRayFrame = *(s16 *)((char *)kueisaRayFrames[taskNow->stepC] + taskNow->valueC * 2);
    kueisaRayBlue = brightness * 16;
    kueisaRayGreen = kueisaRayBlue;
    kueisaRayRed = kueisaRayGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kueisaRaySprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        tableLength = taskNow->stepC ? 12 : 20;
        taskNow->valueC++;
        if (taskNow->valueC == tableLength) {
            taskNow->valueC -= 4;
        }
        taskNow->frame++;
        if (taskNow->frame == 55) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the core that is left when the ball of the Kueisa attack bursts, and
 *      throws light and rocks at the targets.
 * HOW: Three models lie on top of each other: one of ten that take turns, one that flickers by
 *      chance and one that fades from black. They get brighter for 8 frames and darker from
 *      frame 43. Every second frame a spark and every third frame a rock leaves for the
 *      targets, turned aside by chance, a fifteenth of the way a frame. Ends after 50 frames.
 *      Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005467B6 ff7 DrawKueisaCore */
void DrawKueisaCore(void)
{
    int depthFlags;
    s16 spin[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    ShownEffectTask *child;
    int notUsed;
    s16 offset[2];
    s16 flightZ;
    int unused;
    EffectTask *taskNow;
    int screenMatrix[8];

    taskNow = &effectTasks[currentEffectTask];
    angleZ = 0;
    spin[1] = angleZ;
    spin[0] = spin[1];
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    kueisaCoreScaleZ = 0x1000;
    kueisaCoreScaleY = kueisaCoreScaleZ;
    kueisaCoreScaleX = kueisaCoreScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&kueisaCoreScaleX);
    *(int *)((char *)theShiftXY + 2) = taskNow->x;
    *(int *)((char *)theShiftXY + 6) = taskNow->y;
    *(int *)((char *)shiftDepth + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    kueisaCoreFlags = 8;
    kueisaCoreFade = kueisaCoreBrightness * 16;
    kueisaCoreModel = GetDrawingOfSet(kueisaCoreDrawings[taskNow->frame % 10], kueisaSet);
    kueisaPacketPointer = DrawEffectModel((ModelDrawRequest *)&kueisaCoreModel, battleOrderingTable + 112, 12, kueisaPacketPointer);
    spin[0] = 0;
    spin[1] = taskNow->frame * 512;
    angleZ = taskNow->frame * 256;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    kueisaCoreScaleZ = 0x1000;
    kueisaCoreScaleY = kueisaCoreScaleZ;
    kueisaCoreScaleX = kueisaCoreScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&kueisaCoreScaleX);
    *(int *)((char *)theShiftXY + 2) = taskNow->x;
    *(int *)((char *)theShiftXY + 6) = taskNow->y;
    *(int *)((char *)shiftDepth + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    kueisaCoreModel = GetDrawingOfSet(11, kueisaSet);
    kueisaCoreFade = (rand() % 64 + 64) * kueisaCoreBrightness / 8;
    kueisaPacketPointer = DrawEffectModel((ModelDrawRequest *)&kueisaCoreModel, battleOrderingTable + 112, 12, kueisaPacketPointer);
    spin[0] = 0;
    spin[1] = taskNow->frame * 64;
    angleZ = taskNow->frame * 64;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    kueisaCoreScaleZ = 0x1000;
    kueisaCoreScaleY = kueisaCoreScaleZ;
    kueisaCoreScaleX = kueisaCoreScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&kueisaCoreScaleX);
    *(int *)((char *)theShiftXY + 2) = taskNow->x;
    *(int *)((char *)theShiftXY + 6) = taskNow->y;
    *(int *)((char *)shiftDepth + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    kueisaCoreFade = 0x1000 - kueisaCoreBrightness * 512;
    kueisaCoreFlags = 128;
    kueisaCoreModel = GetDrawingOfSet(0, kueisaSet);
    kueisaPacketPointer = DrawEffectModel((ModelDrawRequest *)&kueisaCoreModel, battleOrderingTable + 112, 12, kueisaPacketPointer);
    if (battlePaused) {
    } else {
        if (taskNow->frame < 8) {
            kueisaCoreBrightness++;
        }
        if (taskNow->frame > 42) {
            kueisaCoreBrightness--;
        }
        if (!(taskNow->frame % 2)) {
            child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawKueisaSpark)];
            child->x = taskNow->x;
            child->y = taskNow->y;
            child->z = taskNow->z;
            child->valueD = rand() % 0x800 + 0x800;
            spin[0] = rand() % 0x400 - 512;
            spin[1] = rand() % 0x400 - 512;
            angleZ = 0;
            PsxRotMatrix((EffectScratchVector *)spin, (PsxTurnMatrix *)matrix);
            PsxMulMatrix((PsxTurnMatrix *)matrix, (PsxMatrix *)kueisaMatrix);
            *(int *)((char *)shiftDepth + 2) = 0;
            *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
            *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            offset[0] = 0;
            offset[1] = 0;
            flightZ = kueisaDistance / 15;
            PsxRotTransSV((EffectScratchVector *)offset, (EffectScratchVector *)((int)child + 12), &depthFlags);
        }
        if (!(taskNow->frame % 3)) {
            child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawKueisaRock)];
            child->x = taskNow->x;
            child->y = taskNow->y;
            child->z = taskNow->z;
            child->stepC = rand() % 6;
            child->valueD = 0x800;
            spin[0] = rand() % 512 - 256;
            spin[1] = rand() % 512 - 256;
            angleZ = 0;
            PsxRotMatrix((EffectScratchVector *)spin, (PsxTurnMatrix *)matrix);
            PsxMulMatrix((PsxTurnMatrix *)matrix, (PsxMatrix *)kueisaMatrix);
            *(int *)((char *)shiftDepth + 2) = 0;
            *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
            *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            offset[0] = 0;
            offset[1] = 0;
            flightZ = kueisaDistance / 15;
            PsxRotTransSV((EffectScratchVector *)offset, (EffectScratchVector *)((int)child + 12), &depthFlags);
        }
        taskNow->frame++;
        if (taskNow->frame == 50) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark that flies from the core to the targets in the Kueisa attack.
 * HOW: One fixed picture that faces the camera, in a random size. It gets darker from frame 7
 *      and ends after 15. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00546DF6 ff7 DrawKueisaSpark */
void DrawKueisaSpark(void)
{
    s16 brightness;
    MovingEffectTask *current;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    kueisaSparkSprite = GetSecondOfSet(22, kueisaSet);
    kueisaSparkTexture = GetSpriteOfSet(22, kueisaSet);
    brightness = current->frame < 7 ? 8 : 15 - current->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)current + 4), current->valueD, 0);
    kueisaSparkBlue = brightness * 16;
    kueisaSparkGreen = kueisaSparkBlue;
    kueisaSparkRed = kueisaSparkGreen;
    kueisaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kueisaSparkSprite, battleOrderingTable + 112, 12, kueisaPacketPointer);
    if (battlePaused) {
    } else {
        current->x += current->stepX;
        current->y += current->stepY;
        current->z += current->stepZ;
        current->frame++;
        if (current->frame == 15) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one rock that flies from the core to the targets in the Kueisa attack.
 * HOW: Shows one of six models from a table, which spins and grows. It gets darker from frame
 *      12 and ends after 20. When it comes within 100 of the ground it ends at once and leaves
 *      a burst there. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00546F40 ff7 DrawKueisaRock */
void DrawKueisaRock(void)
{
    int curUnused;
    s16 spin[2];
    s16 angleZ;
    s16 curBrightness;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    EffectTask *burst;
    MovingEffectTask *task;
    int viewMatrix[8];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curBrightness = 0;
    curBrightness = task->frame < 12 ? 8 : 20 - task->frame;
    spin[0] = 0;
    spin[1] = task->frame * 512;
    angleZ = task->frame * 256;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    kueisaRockScaleZ = task->valueD;
    kueisaRockScaleY = kueisaRockScaleZ;
    kueisaRockScaleX = kueisaRockScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&kueisaRockScaleX);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    kueisaRockModel = GetDrawingOfSet(kueisaRockDrawings[task->stepC], kueisaSet);
    kueisaRockFade = curBrightness * 16;
    kueisaPacketPointer = DrawEffectModel((ModelDrawRequest *)&kueisaRockModel, battleOrderingTable + 112, 12, kueisaPacketPointer);
    if (battlePaused) {
    } else {
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        task->valueD += 128;
        if (task->y > -100) {
            burst = &effectTasks[StartEffectTask((int)DrawKueisaBurst)];
            burst->x = task->x;
            burst->y = 0;
            burst->z = task->z;
            task->state = 0xffff;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the burst where a rock of the Kueisa attack meets the ground.
 * HOW: The model turns about the upright axis and grows evenly. It gets darker by 6 a frame and
 *      ends after 20. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00547174 ff7 DrawKueisaBurst */
void DrawKueisaBurst(void)
{
    int curUnused;
    s16 spin[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    EffectTask *task;
    int viewMatrix[8];

    task = &effectTasks[currentEffectTask];
    kueisaBurstModel = GetDrawingOfSet(18, kueisaSet);
    spin[0] = 0;
    spin[1] = task->frame * 256;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    kueisaBurstScaleZ = task->frame * 256 + 0x1000;
    kueisaBurstScaleY = kueisaBurstScaleZ;
    kueisaBurstScaleX = kueisaBurstScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&kueisaBurstScaleX);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    kueisaBurstFade = 128 - task->frame * 6;
    kueisaPacketPointer = DrawEffectModel((ModelDrawRequest *)&kueisaBurstModel, battleOrderingTable + 112, 12, kueisaPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ring of light that spreads when the ball of the Kueisa attack bursts.
 * HOW: One picture that faces the camera and grows by half its size a frame. It gets darker by
 *      one step a frame and ends after 16; the ball uses the same brightness and lowers it as
 *      well. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005472C8 ff7 DrawKueisaRing */
void DrawKueisaRing(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    kueisaRingSprite = GetSecondOfSet(21, kueisaSet);
    kueisaRingTexture = GetSpriteOfSet(21, kueisaSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, 0);
    kueisaRingBlue = kueisaBallBrightness * 8;
    kueisaRingGreen = kueisaRingBlue;
    kueisaRingRed = kueisaRingGreen;
    kueisaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kueisaRingSprite, battleOrderingTable + 112, 12, kueisaPacketPointer);
    if (battlePaused) {
    } else {
        task->valueD += 0x800;
        kueisaBallBrightness--;
        task->frame++;
        if (task->frame == 16) {
            task->state = 0xffff;
        }
    }
}
