#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named JAMMER,
 *      unless they are there already.
 * HOW: Asks for the 11 files of the folder SPECIAL/JAMMER with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00521F80 ff7 LoadJammerDrawings */
void LoadJammerDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !jammerSet) {
        fileCount = 11;
        drawings = jammerFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/JAMMER", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&jammerSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that sends a stream of pictures at one
 *      target after the other. The game's name for its files is JAMMER.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00522010 ff7 StartJammerEffect */
void StartJammerEffect(int targets, int attacker)
{
    StartJammerTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Jammer attack on all its targets.
 * HOW: Loads the drawings and starts the effect on each target with 4 frames between them.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00522025 ff7 StartJammerTargets */
void StartJammerTargets(int targets, int attacker)
{
    LoadJammerDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartJammerOnTarget);
}

/* WHAT IT DOES: Starts the stream of the Jammer attack for one target.
 * HOW: The task gets the place of the attacker's tenth attach part, the middle of the target
 *      and both numbers. Plays sound 286 where the attacker stands.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00522046 ff7 StartJammerOnTarget */
void StartJammerOnTarget(int victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunJammer)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
    started->otherActor = attacker;
    PlayBattleSoundAtActor(286, attacker, 0);
}

/* WHAT IT DOES: Runs the Jammer attack on one target frame by frame.
 * HOW: For 20 frames one of seven pictures a frame leaves for the target; it gets there in 15
 *      frames and is turned aside a little by chance. Frame 24 starts a burst at the target
 *      with sound 393. From frame 25 to 35 two sparks a frame fly off round the target in
 *      random directions. The target is hit on frame 30 and the task ends after 50. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005220DB ff7 RunJammer */
void RunJammer(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int depthFlags;
    s16 arm[2];
    s16 offsetZNow;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 angle;
    MovingEffectTask *current;
    s16 sparkAngle;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (current->frame < 20) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJammerPicture)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->stepX = (current->stepX - current->x) / 15;
            child->stepY = (current->stepY - current->y) / 15;
            child->stepZ = (current->stepZ - current->z) / 15;
            angle = rand() % 0x1000;
            arm[0] = PsxCos(angle) * 60 >> 12;
            arm[1] = PsxSin(angle) * 60 >> 12;
            offsetZNow = 0;
            myTurnZ = 0;
            ownTurn[0] = myTurnZ;
            child->stepC = PsxArcTan(current->stepX - current->x, current->stepZ - current->z);
            ownTurn[1] = child->stepC;
            PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)matrix);
            *(int *)((char *)theShiftXY + 2) = child->stepX;
            *(int *)((char *)theShiftXY + 6) = child->stepY;
            *(int *)((char *)shiftDepth + 2) = child->stepZ;
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            PsxRotTransSV((EffectScratchVector *)arm, (EffectScratchVector *)((int)child + 12), &depthFlags);
            child->valueC = rand() % 7;
        }
        if (current->frame == 24) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJammerBurst)];
            child->x = current->stepX;
            child->y = current->stepY;
            child->z = current->stepZ;
            PlayBattleSoundAtActor(393, current->target, 0);
        }
        if (current->frame > 24 && current->frame < 36) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJammerSpark)];
                GetActorBonePosition(current->target, battleActorStates[current->target].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 0x4b0 - 600;
                child->y += rand() % 0x4b0 - 600;
                child->z += rand() % 0x4b0 - 600;
                child->valueC = rand() % 3;
                child->valueD = rand() % 3 * 0x800 + 0x1000;
                sparkAngle = rand() % 0x1000;
                arm[0] = PsxCos(sparkAngle) * 60 >> 12;
                arm[1] = PsxSin(sparkAngle) * 60 >> 12;
                offsetZNow = 0;
                myTurnZ = 0;
                ownTurn[0] = myTurnZ;
                ownTurn[1] = rand() % 0x1000;
                PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)matrix);
                *(int *)((char *)shiftDepth + 2) = 0;
                *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
                *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
                PsxSetRotMatrix((PsxTurnMatrix *)matrix);
                PsxSetTransMatrix((PsxMatrixNode *)matrix);
                PsxRotTransSV((EffectScratchVector *)arm, (EffectScratchVector *)((int)child + 12), &depthFlags);
            }
        }
        if (current->frame == 30) {
            ShowTargetHit(current->target);
        }
        current->frame++;
        if (current->frame == 50) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark that flies off the target of the Jammer attack.
 * HOW: Shows one of three animations at one and a half times its size, moves it on by its step
 *      and ends after the last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00522557 ff7 DrawJammerSpark */
void DrawJammerSpark(void)
{
    int firstDrawing;
    int drawingB;
    int thirdDrawing;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    firstDrawing = 8;
    drawingB = 9;
    thirdDrawing = 10;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), 0x1800, 0);
    jammerSparkFrame = oneTask->frame;
    jammerSparkSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->valueC * 4), jammerSet);
    jammerSparkTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->valueC * 4), jammerSet);
    jammerPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jammerSparkSprite, battleOrderingTable + 112, 12, jammerPacketPointer);
    if (!battlePaused) {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        if (jammerSparkSprite) {
            oneTask->frame++;
            if (oneTask->frame >= jammerSparkSprite->kind->frameCount) {
                oneTask->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the burst that grows at the target of the Jammer attack.
 * HOW: The model faces the camera, starts at half its size, grows by 600 of 4096 a frame and
 *      fades to black. Ends after 15 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00522691 ff7 DrawJammerBurst */
void DrawJammerBurst(void)
{
    int projectionFlagsKept;
    int spinMatrix[9];
    s16 pictureMatrix;
    s16 curMatrixRowA[2];
    s16 matrixMiddle;
    s16 matrixRowC;
    s16 matrixCorner[8];
    s16 i;
    int spare;
    EffectTask *current;
    int unused[2];

    current = &effectTasks[currentEffectTask];
    jammerBurstModel = GetDrawingOfSet(0, jammerSet);
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&matrixRowC + i * 2) = 0;
        curMatrixRowA[i + 1] = 0;
        *(s16 *)((char *)&pictureMatrix + i * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)current + 4), (EffectScratchWork *)((char *)matrixCorner + 2), &projectionFlagsKept);
    matrixCorner[0] = current->frame * 600 + 0x800;
    matrixMiddle = matrixCorner[0];
    pictureMatrix = matrixMiddle;
    PsxRotMatrixYXZ((EffectScratchVector *)jammerBurstTurn, (PsxMatrix *)spinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&pictureMatrix, (PsxMatrix *)spinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&pictureMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&pictureMatrix);
    PsxSetFarColour(0, 0, 0);
    jammerBurstFade = current->frame * 256;
    jammerPacketPointer = DrawEffectModel((ModelDrawRequest *)&jammerBurstModel, battleOrderingTable + 112, 12, jammerPacketPointer);
    if (battlePaused) {
    } else {
        current->frame++;
        if (current->frame == 15) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the pictures that fly from the attacker to the target in the
 *      Jammer attack.
 * HOW: Shows one of seven pictures, 1 to 7, that faces the camera and spins. It gets darker
 *      from frame 12 and ends after 20. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052280B ff7 DrawJammerPicture */
void DrawJammerPicture(void)
{
    s16 spin[2];
    s16 angleZ;
    int theSpinMatrix[8];
    s16 curBrightness;
    s16 matrix[2];
    s16 upperCells;
    s16 cellCopy;
    int notUsed;
    s16 matrixEnd[8];
    int firstDrawing;
    int drawingB;
    int thirdPicture;
    int fourthPicture;
    int drawingE;
    int drawingF;
    int oneSeventhDrawing;
    s16 row;
    int thisDepthFlags;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    firstDrawing = 1;
    drawingB = 2;
    thirdPicture = 3;
    fourthPicture = 4;
    drawingE = 5;
    drawingF = 6;
    oneSeventhDrawing = 7;
    spin[1] = 0;
    spin[0] = 0;
    angleZ = oneTask->frame * 256;
    for (row = 0; row < 3; row++) {
        *(s16 *)((char *)&upperCells + row * 6) = 0;
        *(s16 *)((char *)matrix + row * 6 + 2) = 0;
        *(s16 *)((char *)matrix + row * 6) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)matrixEnd + 2), &thisDepthFlags);
    matrixEnd[0] = 0x1400;
    cellCopy = matrixEnd[0];
    matrix[0] = cellCopy;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)theSpinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)matrix, (PsxMatrix *)theSpinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    curBrightness = oneTask->frame < 12 ? 8 : 20 - oneTask->frame;
    jammerPictureSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->valueC * 4), jammerSet);
    jammerPictureTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->valueC * 4), jammerSet);
    jammerPictureBlue = curBrightness * 16;
    jammerPictureGreen = jammerPictureBlue;
    jammerPictureRed = jammerPictureGreen;
    jammerPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jammerPictureSprite, battleOrderingTable + 112, 12, jammerPacketPointer);
    if (!battlePaused) {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        oneTask->frame++;
        if (oneTask->frame == 20) {
            oneTask->state = 0xffff;
        }
    }
}
