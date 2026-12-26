#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      KAKUSAN, spreading out, unless they are there already.
 * HOW: Asks for the 10 files of the folder SPECIAL/KAKUSAN with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0050E220 ff7 LoadKakusanDrawings */
void LoadKakusanDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !kakusanSet) {
        fileCount = 10;
        drawings = kakusanFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KAKUSAN", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kakusanSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that shoots a spreading bundle of rays
 *      at all its targets. The game's name for its files is KAKUSAN, spreading out.
 * HOW: Sets the brightness of the disc and of the ball to full and starts the task.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0050E2B0 ff7 StartKakusanEffect */
void StartKakusanEffect(int targets, int attacker)
{
    kakusanDiscBrightness = 8;
    kakusanBallBrightness = 8;
    StartKakusanTask(targets, attacker);
}

/* WHAT IT DOES: Starts the task of the Kakusan attack and works out the way of the rays.
 * HOW: The task gets the place of the attacker's tenth attach part. The matrix points from
 *      there to the middle of all aim points. Plays sound 305 and takes three quarters of the
 *      stage's light away in 10 frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0050E2D7 ff7 StartKakusanTask */
void StartKakusanTask(int targets, int attacker)
{
    EffectTask *started;
    s16 difference[2];
    s16 gapZ;

    LoadKakusanDrawings();
    kakusanTargets = targets;
    started = &effectTasks[StartEffectTask((int)RunKakusan)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    GetTargetsAimCentre(targets, (MovingEffectTask *)&kakusanAimX);
    difference[0] = kakusanAimX - started->x;
    difference[1] = kakusanAimY - started->y;
    gapZ = kakusanAimZ - started->z;
    BuildDirectionMatrix((PsxMatrix *)difference, (PsxMatrix *)kakusanMatrix);
    kakusanDistance = PsxSquareRoot0(difference[0] * difference[0] + difference[1] * difference[1] + gapZ * gapZ);
    PlayBattleSoundAtActor(305, attacker, 0);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0xc00, 10);
}

/* WHAT IT DOES: Runs the Kakusan attack frame by frame.
 * HOW: Frame 0 starts 20 rays of two kinds with random leanings, a flash along the way, a ball
 *      at the attacker and a flat disc under it that points at the targets. Until frame 39
 *      every second frame shows a spark at each target. On frame 40 all targets get mark 58 and
 *      are hit, with sound 149. After 50 frames the stage gets its light back and the task
 *      ends. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050E403 ff7 RunKakusan */
void RunKakusan(void)
{
    int curUnused[9];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    int spare;
    EffectTask *current;

    current = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!current->frame) {
        for (i = 0; i < 20; i++) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKakusanRay)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->valueD = kakusanDistance * 0x1800 / 0x7d0;
            child->stepX = rand() % 512 - 256;
            child->stepY = rand() % 512 + 768;
            child->stepZ = 0x400;
            child->valueC = rand() % 8;
            child->stepC = i % 2;
        }
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKakusanFlash)];
        child->x = current->x;
        child->y = current->y;
        child->z = current->z;
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKakusanBall)];
        child->x = current->x;
        child->y = current->y;
        child->z = current->z;
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKakusanDisc)];
        child->x = current->x;
        child->y = current->y;
        child->z = current->z;
        child->x = current->x;
        child->y = 0;
        child->z = current->z;
        child->stepX = 0x400;
        child->stepY = PsxArcTan(kakusanAimX - current->x, kakusanAimZ - current->z);
        child->stepZ = 0;
    }
    if (current->frame < 40 && !(current->frame % 2)) {
        for (i = 0; i < 10; i++) {
            if (kakusanTargets & 1 << i) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKakusanSpark)];
                GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 0x578 - 700;
                child->y += rand() % 0x578 - 700;
                child->z += rand() % 0x578 - 700;
                child->stepC = 1;
            }
        }
    }
    if (current->frame == 40) {
        for (i = 0; i < 10; i++) {
            if (kakusanTargets & 1 << i) {
                StartHitMarkScaled(i, 58, 0x1000);
                ShowTargetHit(i);
            }
        }
        PlayBattleSoundAtActor(149, -1, 64);
    }
    current->frame++;
    if (current->frame == 50) {
        FadeStageBrightness(0, 20);
        current->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one spark at a target of the Kakusan attack.
 * HOW: The picture faces the camera at twice its size, shows one frame after the other and ends
 *      after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050E83F ff7 DrawKakusanSpark */
void DrawKakusanSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    kakusanSparkSprite = GetSecondOfSet(9, kakusanSet);
    kakusanSparkTexture = GetSpriteOfSet(9, kakusanSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    kakusanSparkFrame = task->frame;
    kakusanPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kakusanSparkSprite, battleOrderingTable + 112, 12, kakusanPacketPointer);
    if (!battlePaused && kakusanSparkSprite) {
        task->frame++;
        if (task->frame >= kakusanSparkSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flat disc on the ground under the start of the rays in the Kakusan
 *      attack.
 * HOW: The picture lies in space with its own angles, twice its size, and runs through three
 *      frames. It gets darker from frame 34 and ends after 40. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050E910 ff7 DrawKakusanDisc */
void DrawKakusanDisc(void)
{
    int spinMatrix[8];
    s16 pictureMatrix[2];
    s16 theMatrixRowB;
    s16 middleCell;
    int oneSpare;
    s16 matrixCorner[8];
    s16 i;
    int projectionFlags;
    EffectTask *current;

    current = &effectTasks[currentEffectTask];
    kakusanDiscSprite = GetSecondOfSet(5, kakusanSet);
    kakusanDiscTexture = GetSpriteOfSet(5, kakusanSet);
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&theMatrixRowB + i * 6) = 0;
        *(s16 *)((char *)pictureMatrix + i * 6 + 2) = 0;
        *(s16 *)((char *)pictureMatrix + i * 6) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)current + 4), (EffectScratchWork *)((char *)matrixCorner + 2), &projectionFlags);
    matrixCorner[0] = 0x2000;
    middleCell = matrixCorner[0];
    pictureMatrix[0] = middleCell;
    PsxMulMatrix((PsxTurnMatrix *)pictureMatrix, (PsxMatrix *)battleCameraMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)((int)current + 12), (PsxMatrix *)spinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)pictureMatrix, (PsxMatrix *)spinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)pictureMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)pictureMatrix);
    kakusanDiscBlue = kakusanDiscBrightness * 16;
    kakusanDiscGreen = kakusanDiscBlue;
    kakusanDiscRed = kakusanDiscGreen;
    kakusanDiscFrame = current->frame % 3;
    kakusanPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kakusanDiscSprite, battleOrderingTable + 112, 12, kakusanPacketPointer);
    if (battlePaused) {
    } else {
        if (current->frame > 32) {
            kakusanDiscBrightness--;
        }
        current->frame++;
        if (current->frame == 40) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ray of the Kakusan attack.
 * HOW: The ray leans away from the way to the targets and is as long as the distance. The kind
 *      chooses the picture and a table of its frames, 20 long for the first and 12 for the
 *      second; at the end of the table the last four frames are repeated. The ray gets darker
 *      from frame 32 and ends after 40. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050EAE6 ff7 DrawKakusanRay */
void DrawKakusanRay(void)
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
    brightness = taskNow->frame < 32 ? 8 : 40 - taskNow->frame;
    PsxRotMatrix((EffectScratchVector *)((int)taskNow + 12), (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)kakusanMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    kakusanRayLength = taskNow->valueD;
    kakusanRayScaleZ = 0x3000;
    kakusanRayScaleX = kakusanRayScaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&kakusanRayScaleX);
    *(int *)((char *)shiftXY + 2) = taskNow->x;
    *(int *)((char *)shiftXY + 6) = taskNow->y;
    *(int *)((char *)shiftDepth + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    kakusanRayFrame = *(s16 *)((char *)kakusanRayFrames[taskNow->stepC] + taskNow->valueC * 2);
    if (!taskNow->stepC) {
        kakusanRaySprite = GetSecondOfSet(7, kakusanSet);
        kakusanRayTexture = GetSpriteOfSet(7, kakusanSet);
    } else {
        kakusanRaySprite = GetSecondOfSet(8, kakusanSet);
        kakusanRayTexture = GetSpriteOfSet(8, kakusanSet);
    }
    kakusanRayBlue = brightness * 16;
    kakusanRayGreen = kakusanRayBlue;
    kakusanRayRed = kakusanRayGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kakusanRaySprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        tableLength = taskNow->stepC ? 12 : 20;
        taskNow->valueC++;
        if (taskNow->valueC == tableLength) {
            taskNow->valueC -= 4;
        }
        taskNow->frame++;
        if (taskNow->frame == 40) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of light at the start of the rays in the Kakusan attack.
 * HOW: Runs through four models and lays a flickering glow over them. Both get darker from
 *      frame 34 and end after 40. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050ED1E ff7 DrawKakusanBall */
void DrawKakusanBall(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int firstDrawing;
    int drawingB;
    int theThirdDrawing;
    int fourthDrawing;
    EffectTask *current;
    int screenMatrix[8];

    current = &effectTasks[currentEffectTask];
    kakusanGlowSprite = GetSecondOfSet(4, kakusanSet);
    kakusanGlowTexture = GetSpriteOfSet(4, kakusanSet);
    firstDrawing = 0;
    drawingB = 1;
    theThirdDrawing = 2;
    fourthDrawing = 3;
    PsxRotMatrixYXZ((EffectScratchVector *)kakusanBallTurn, (PsxMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)kakusanBallScale);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = current->y;
    *(int *)((char *)shiftDepth + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    kakusanBallFade = kakusanBallBrightness * 16;
    kakusanBallModel = GetDrawingOfSet(*(int *)((char *)&firstDrawing + (current->frame % 4) * 4), kakusanSet);
    kakusanPacketPointer = DrawEffectModel((ModelDrawRequest *)&kakusanBallModel, battleOrderingTable + 112, 12, kakusanPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)current + 4), 0x2000, 0);
    kakusanGlowBlue = kakusanBallBrightness * 16;
    kakusanGlowGreen = kakusanGlowBlue;
    kakusanGlowRed = kakusanGlowGreen;
    kakusanGlowFrame = current->frame % 2;
    kakusanPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kakusanGlowSprite, battleOrderingTable + 112, 12, kakusanPacketPointer);
    if (battlePaused) {
    } else {
        if (current->frame > 32) {
            kakusanBallBrightness--;
        }
        current->frame++;
        if (current->frame == 40) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash along the way to the targets in the Kakusan attack.
 * HOW: The picture is stretched to the distance and four times as wide, shows one frame after
 *      the other and ends after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0050EF1B ff7 DrawKakusanFlash */
void DrawKakusanFlash(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    kakusanFlashSprite = GetSecondOfSet(6, kakusanSet);
    kakusanFlashTexture = GetSpriteOfSet(6, kakusanSet);
    PsxRotMatrix((EffectScratchVector *)kakusanFlashTurn, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)kakusanMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleX = (kakusanDistance << 12) / 0x7d0;
    scaleZ = 0x4000;
    curScaleY = scaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    kakusanFlashFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kakusanFlashSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else if (kakusanFlashSprite) {
        task->frame++;
        if (task->frame >= kakusanFlashSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
