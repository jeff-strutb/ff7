#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KAEN,
 *      flame, unless they are there already.
 * HOW: Asks for the 13 files of the folder SPECIAL/KAEN with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x005367C0 ff7 LoadKaenDrawings */
void LoadKaenDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !kaenSet) {
        fileCount = 13;
        drawings = kaenFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KAEN", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kaenSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that shoots a ball of fire at its
 *      target. The game's name for its files is KAEN, flame.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00536850 ff7 StartKaenEffect */
void StartKaenEffect(int targets, int attacker)
{
    StartKaenTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Kaen attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 355 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00536865 ff7 StartKaenTargets */
void StartKaenTargets(int targets, int attacker)
{
    LoadKaenDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartKaenOnTarget);
    PlayBattleSoundAtActor(355, attacker, 0);
}

/* WHAT IT DOES: Starts the ball of fire of the Kaen attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, the middle of the target
 *      and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053689A ff7 StartKaenOnTarget */
void StartKaenOnTarget(int victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunKaen)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
}

/* WHAT IT DOES: Runs the Kaen attack on one target frame by frame.
 * HOW: Frame 0 shows a flash at the attacker and sends off the ball, which takes 8 frames.
 *      Frame 8 throws up 8 stones at the target with sound 250. From frame 12 to 18 one flame a
 *      frame burns round the target, which is hit on frame 15. Ends after 30 frames. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00536910 ff7 RunKaen */
void RunKaen(void)
{
    int curUnused[13];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    int spare;
    MovingEffectTask *current;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!current->frame) {
            child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawKaenFlame)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->stepC = 2;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKaenBall)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->stepX = (current->stepX - current->x) / 8;
            child->stepY = (current->stepY - current->y) / 8;
            child->stepZ = (current->stepZ - current->z) / 8;
        }
        if (current->frame == 8) {
            for (i = 0; i < 8; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKaenStone)];
                child->x = current->stepX + rand() % 400 + (-200);
                child->z = current->stepZ + rand() % 400 + (-200);
                child->y = 0;
                RandomPointOnSphere(-250, 100, (PointWork *)((int)child + 12));
                child->stepC = rand() % 20;
            }
            PlayBattleSoundAtActor(250, current->target, 0);
        }
        if (current->frame > 11 && current->frame < 19) {
            child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawKaenFlame)];
            child->x = current->stepX + rand() % 0x4b0 + (-600);
            child->y = current->stepY + rand() % 0x4b0 + (-600);
            child->z = current->stepZ + rand() % 0x4b0 + (-600);
            child->stepC = 1;
        }
        if (current->frame == 15) {
            ShowTargetHit(current->target);
        }
        current->frame++;
        if (current->frame == 30) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flame or flash of the Kaen attack.
 * HOW: Shows one of three animations, 9 to 11: the ball that bursts, a flame at the target,
 *      which takes one of the battle's own textures, and the flash at the attacker. The flash
 *      is twice its size, the others three times. Ends after the last frame. Stands still while
 *      the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00536C0E ff7 DrawKaenFlame */
void DrawKaenFlame(void)
{
    int firstDrawing;
    int drawingB;
    int thirdDrawing;
    PictureEffectTask *oneTask;

    oneTask = (PictureEffectTask *)&drawTasks[currentDrawTask];
    firstDrawing = 9;
    drawingB = 10;
    thirdDrawing = 11;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), oneTask->pictureIndex - 2 ? 0x3000 : 0x2000, 0);
    kaenFlameSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->pictureIndex * 4), kaenSet);
    if (oneTask->pictureIndex != 1) {
        kaenFlameTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->pictureIndex * 4), kaenSet);
    } else {
        kaenFlameTexture = GetBattleTexture(3, battleResources);
    }
    kaenFlameFrame = oneTask->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kaenFlameSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && kaenFlameSprite) {
        oneTask->frame++;
        if (oneTask->frame >= kaenFlameSprite->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one stone that the Kaen attack throws up and moves it on.
 * HOW: Shows one of 20 pictures, the first four a little smaller. The stone spins, falls and
 *      springs off the ground. From frame 12 it gets darker and is drawn see-through; it ends
 *      after 20 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00536D44 ff7 DrawKaenStone */
void DrawKaenStone(void)
{
    s16 spin[2];
    s16 angleZ;
    int rotation[8];
    s16 curBrightness;
    s16 faceMatrixHere;
    s16 matrix[2];
    s16 upperCells;
    s16 ownMatrixMiddle;
    s16 matrixEnd[8];
    s16 column;
    int projectionFlags;
    MovingEffectTask *current;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    kaenStoneSprite = GetSecondOfSet(12, kaenSet);
    kaenStoneTexture = GetSpriteOfSet(12, kaenSet);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&ownMatrixMiddle + column * 2) = 0;
        matrix[column + 1] = 0;
        *(s16 *)((char *)&faceMatrixHere + column * 2) = 0;
    }
    curBrightness = current->frame < 12 ? 8 : 20 - current->frame;
    spin[1] = 0;
    spin[0] = spin[1];
    angleZ = current->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)current + 4), (EffectScratchWork *)((char *)matrixEnd + 2), &projectionFlags);
    matrixEnd[0] = current->stepC < 4 ? 0x1400 : 0x2000;
    upperCells = matrixEnd[0];
    faceMatrixHere = upperCells;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)rotation);
    PsxMulMatrix((PsxTurnMatrix *)&faceMatrixHere, (PsxMatrix *)rotation);
    PsxSetRotMatrix((PsxTurnMatrix *)&faceMatrixHere);
    PsxSetTransMatrix((PsxMatrixNode *)&faceMatrixHere);
    kaenStoneFrame = current->stepC;
    kaenStoneCode = curBrightness - 8 ? 46 : 44;
    kaenStoneBlue = curBrightness * 16;
    kaenStoneGreen = kaenStoneBlue;
    kaenStoneRed = kaenStoneGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kaenStoneSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        current->x += current->stepX;
        current->y += current->stepY;
        current->z += current->stepZ;
        if (current->y > 0) {
            current->y = 0;
            current->stepY *= -1;
        }
        current->stepY += 20;
        current->valueC += 512;
        current->frame++;
        if (current->frame == 20) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball of fire of the Kaen attack and moves it on.
 * HOW: Runs through eight models that point along the way and lays a glow over them. After 8
 *      frames the ball bursts near where it is and the task ends. Stands still while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00536FD8 ff7 DrawKaenBall */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void DrawKaenBall(void)
{
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    PictureEffectTask *burst;
    int firstDrawing;
    int drawingB;
    int thirdPicture;
    int fourthPicture;
    int drawingE;
    int drawingF;
    int oneSeventhDrawing;
    int pictureH;
    int unusedNow[2];
    MovingEffectTask *taskNow;
    int wayMatrixHere[8];
    int screenMatrix[8];
    int theScaleX;
    int scaleY;
    int curScaleZ;
    int myScaleRest;

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theScaleX = 0x800;
    scaleY = 0xc00;
    curScaleZ = 0x800;
    memset(&myScaleRest, 0, 4);
    kaenGlowSprite = GetSecondOfSet(8, kaenSet);
    kaenGlowTexture = GetSpriteOfSet(8, kaenSet);
    firstDrawing = 0;
    drawingB = 1;
    thirdPicture = 2;
    fourthPicture = 3;
    drawingE = 4;
    drawingF = 5;
    oneSeventhDrawing = 6;
    pictureH = 7;
    BuildDirectionMatrix((PsxMatrix *)((int)taskNow + 12), (PsxMatrix *)wayMatrixHere);
    PsxRotMatrixYXZ((EffectScratchVector *)kaenBallTurn, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)wayMatrixHere, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&theScaleX);
    *(int *)((char *)theShiftXY + 2) = taskNow->x;
    *(int *)((char *)theShiftXY + 6) = taskNow->y;
    *(int *)((char *)shiftDepth + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    kaenBallModel = GetDrawingOfSet(*(int *)((char *)&firstDrawing + (taskNow->frame % 8) * 4), kaenSet);
    kaenPacketPointer = DrawEffectModel((ModelDrawRequest *)&kaenBallModel, battleOrderingTable + 112, 12, kaenPacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)taskNow + 4), 0x1000, 0);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kaenGlowSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        taskNow->x += taskNow->stepX;
        taskNow->y += taskNow->stepY;
        taskNow->z += taskNow->stepZ;
        taskNow->frame++;
        if (taskNow->frame == 8) {
            burst = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawKaenFlame)];
            burst->x = taskNow->x + rand() % 800 + (-400);
            burst->y = taskNow->y + rand() % 800 + (-400);
            burst->z = taskNow->z + rand() % 800 + (-400);
            burst->pictureIndex = 0;
            taskNow->state = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
