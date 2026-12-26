#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KAEN2,
 *      flame, unless they are there already.
 * HOW: Asks for the 13 files of the folder SPECIAL/KAEN2 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00535BA0 ff7 LoadKaen2Drawings */
void LoadKaen2Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !kaen2Set) {
        fileCount = 13;
        drawings = kaen2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KAEN2", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kaen2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that shoots three balls of fire at its
 *      target. The game's name for its files is KAEN2, flame.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00535C30 ff7 StartKaen2Effect */
void StartKaen2Effect(int targets, int attacker)
{
    StartKaen2Targets(targets, attacker);
}

/* WHAT IT DOES: Starts the Kaen2 attack on all its targets.
 * HOW: Loads the drawings and starts the effect on each target with 4 frames between them.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00535C45 ff7 StartKaen2Targets */
void StartKaen2Targets(int targets, int attacker)
{
    LoadKaen2Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartKaen2OnTarget);
}

/* WHAT IT DOES: Starts the balls of fire of the Kaen2 attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, the middle of the target
 *      and both numbers.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00535C66 ff7 StartKaen2OnTarget */
void StartKaen2OnTarget(int victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunKaen2)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
    started->otherActor = attacker;
}

/* WHAT IT DOES: Runs the Kaen2 attack on one target frame by frame.
 * HOW: Frames 0, 4 and 8 show a flash at the attacker and send off a ball with sound 355; each
 *      takes 8 frames. Frame 14 throws up 8 stones at the target with sound 124. From frame 12
 *      to 18 two flames a frame fly up round the target in random directions; the target is hit
 *      on frame 15. Ends after 40 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00535CE7 ff7 RunKaen2 */
void RunKaen2(void)
{
    s16 spin[2];
    s16 angleZ;
    int curUnused;
    s16 offsetNow[2];
    s16 offsetZNow;
    int matrix[8];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    int spare;
    MovingEffectTask *current;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (current->frame < 12 && !(current->frame % 4)) {
            child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawKaen2Flame)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->stepC = 2;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKaen2Ball)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->stepX = (current->stepX - current->x) / 8;
            child->stepY = (current->stepY - current->y) / 8;
            child->stepZ = (current->stepZ - current->z) / 8;
            PlayBattleSoundAtActor(355, current->otherActor, 0);
        }
        if (current->frame == 14) {
            for (i = 0; i < 8; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKaen2Stone)];
                child->x = current->stepX + rand() % 400 + (-200);
                child->z = current->stepZ + rand() % 400 + (-200);
                child->y = 0;
                RandomPointOnSphere(-250, 100, (PointWork *)((int)child + 12));
                child->stepC = rand() % 20;
            }
            PlayBattleSoundAtActor(124, current->target, 0);
        }
        if (current->frame > 11 && current->frame < 19) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawKaen2Flame)];
                child->x = current->stepX + rand() % 0x4b0 + (-600);
                child->y = current->stepY + rand() % 0x4b0 + (-600);
                child->z = current->stepZ + rand() % 0x4b0 + (-600);
                spin[0] = rand() % 0x4b0 - 600;
                spin[1] = 0;
                angleZ = rand() % 0x4b0 - 600;
                offsetNow[0] = 0;
                offsetNow[1] = 0xff60;
                offsetZNow = 0;
                PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
                PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)offsetNow, (PointWork *)((int)child + 12));
                child->stepC = 1;
            }
        }
        if (current->frame == 15) {
            ShowTargetHit(current->target);
        }
        current->frame++;
        if (current->frame == 40) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flame or flash of the Kaen2 attack.
 * HOW: Shows one of three animations: 10 for the ball that bursts, 11 for a flame at the target
 *      and 8 for the flash at the attacker. The flash is twice its size, the others three
 *      times. Only the flame moves, slower by an eighth a frame. Ends after the last frame.
 *      Stands still while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x005360A9 ff7 DrawKaen2Flame */
void DrawKaen2Flame(void)
{
    int firstDrawing;
    int drawingB;
    int thirdDrawing;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&drawTasks[currentDrawTask];
    firstDrawing = 10;
    drawingB = 11;
    thirdDrawing = 8;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), oneTask->stepC - 2 ? 0x3000 : 0x2000, 0);
    kaen2FlameSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->stepC * 4), kaen2Set);
    kaen2FlameTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->stepC * 4), kaen2Set);
    kaen2FlameFrame = oneTask->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kaen2FlameSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        if (oneTask->stepC == 1) {
            oneTask->x += oneTask->stepX;
            oneTask->y += oneTask->stepY;
            oneTask->z += oneTask->stepZ;
            oneTask->stepX -= oneTask->stepX / 8;
            oneTask->stepY -= oneTask->stepY / 8;
            oneTask->stepZ -= oneTask->stepZ / 8;
        }
        if (kaen2FlameSprite) {
            oneTask->frame++;
            if (oneTask->frame >= kaen2FlameSprite->kind->frameCount) {
                oneTask->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws one stone that the Kaen2 attack throws up and moves it on.
 * HOW: Shows one of 20 pictures, the first four a little smaller. The stone spins, falls and
 *      springs off the ground. From frame 12 it gets darker and is drawn see-through; it ends
 *      after 20 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00536271 ff7 DrawKaen2Stone */
void DrawKaen2Stone(void)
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
    kaen2StoneSprite = GetSecondOfSet(12, kaen2Set);
    kaen2StoneTexture = GetSpriteOfSet(12, kaen2Set);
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
    kaen2StoneFrame = current->stepC;
    kaen2StoneCode = curBrightness - 8 ? 46 : 44;
    kaen2StoneBlue = curBrightness * 16;
    kaen2StoneGreen = kaen2StoneBlue;
    kaen2StoneRed = kaen2StoneGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kaen2StoneSprite, battleOrderingTable + 112, 12, battlePacketPointer);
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

/* WHAT IT DOES: Draws one ball of fire of the Kaen2 attack and moves it on.
 * HOW: Runs through eight models that point along the way and lays a glow over them. After 8
 *      frames the ball bursts near where it is and the task ends. Stands still while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00536505 ff7 DrawKaen2Ball */
void DrawKaen2Ball(void)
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

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    kaen2GlowSprite = GetSecondOfSet(9, kaen2Set);
    kaen2GlowTexture = GetSpriteOfSet(9, kaen2Set);
    firstDrawing = 0;
    drawingB = 1;
    thirdPicture = 2;
    fourthPicture = 3;
    drawingE = 4;
    drawingF = 5;
    oneSeventhDrawing = 6;
    pictureH = 7;
    BuildDirectionMatrix((PsxMatrix *)((int)taskNow + 12), (PsxMatrix *)wayMatrixHere);
    PsxRotMatrixYXZ((EffectScratchVector *)kaen2BallTurn, (PsxMatrix *)matrix);
    PsxMulMatrix0((PsxMatrix *)wayMatrixHere, (PsxMatrix *)matrix, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)kaen2BallScale);
    *(int *)((char *)theShiftXY + 2) = taskNow->x;
    *(int *)((char *)theShiftXY + 6) = taskNow->y;
    *(int *)((char *)shiftDepth + 2) = taskNow->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    kaen2BallModel = GetDrawingOfSet(*(int *)((char *)&firstDrawing + (taskNow->frame % 8) * 4), kaen2Set);
    kaen2PacketPointer = DrawEffectModel((ModelDrawRequest *)&kaen2BallModel, battleOrderingTable + 112, 12, kaen2PacketPointer);
    PlaceScaledBillboard((EffectScratchVector *)((int)taskNow + 4), 0x1000, 0);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kaen2GlowSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        taskNow->x += taskNow->stepX;
        taskNow->y += taskNow->stepY;
        taskNow->z += taskNow->stepZ;
        taskNow->frame++;
        if (taskNow->frame == 8) {
            burst = (PictureEffectTask *)&drawTasks[StartDrawTask((int)DrawKaen2Flame)];
            burst->x = taskNow->x + rand() % 800 + (-400);
            burst->y = taskNow->y + rand() % 800 + (-400);
            burst->z = taskNow->z + rand() % 800 + (-400);
            burst->pictureIndex = 0;
            taskNow->state = 0xffff;
        }
    }
}
