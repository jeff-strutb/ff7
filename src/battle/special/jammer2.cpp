#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      JAMMER2, unless they are there already.
 * HOW: Asks for the 19 files of the folder SPECIAL/JAMMER2 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00521220 ff7 LoadJammer2Drawings */
void LoadJammer2Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !jammer2Set) {
        fileCount = 19;
        drawings = jammer2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/JAMMER2", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&jammer2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that sends a stream of pictures at all
 *      its targets at once. The game's name for its files is JAMMER2.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005212B0 ff7 StartJammer2Effect */
void StartJammer2Effect(int targets, int attacker)
{
    StartJammer2Task(targets, attacker);
}

/* WHAT IT DOES: Starts the task of the Jammer2 attack and notes its targets.
 * HOW: The task gets the place of the attacker's tenth attach part and the middle of the
 *      targets. Loads the drawings and plays sound 286 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005212C5 ff7 StartJammer2Task */
void StartJammer2Task(int targets, int attacker)
{
    int started;

    jammer2Targets = targets;
    LoadJammer2Drawings();
    PlayBattleSoundAtActor(286, attacker, 0);
    started = StartEffectTask((int)RunJammer2) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)(started + 4));
    GetTargetsCentre(targets, (PointWork *)(started + 12));
}

/* WHAT IT DOES: Runs the Jammer2 attack frame by frame.
 * HOW: For 20 frames two of seven pictures a frame leave for the middle of the targets, turned
 *      aside a little by chance. Frame 30 starts the pattern that fills the screen and turns
 *      the stage dark green. Frame 54 starts a burst at each target with sound 393; from frame
 *      57 to 63 two sparks a frame fly off each target. All targets are hit on frame 60. After
 *      70 frames the stage gets its light back and the task ends. Stands still while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00521341 ff7 RunJammer2 */
void RunJammer2(void)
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
    s16 spark;
    int notUsed;
    s16 i;
    s16 angle;
    MovingEffectTask *current;
    s16 sparkAngle;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (current->frame < 20) {
        for (i = 0; i < 2; i++) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJammer2Picture)];
            child->x = current->x;
            child->y = current->y;
            child->z = current->z;
            child->stepX = (current->stepX - current->x) / 15;
            child->stepY = (current->stepY - current->y) / 15;
            child->stepZ = (current->stepZ - current->z) / 15;
            angle = rand() % 0x1000;
            arm[0] = PsxCos(angle) * 100 >> 12;
            arm[1] = PsxSin(angle) * 100 >> 12;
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
    }
    if (current->frame == 30) {
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJammer2Pattern)];
        FadeStageBrightness(0x1000, 10);
        stageColourRed = 0;
        stageColourGreen = 32;
        stageColourBlue = 0;
    }
    if (current->frame == 54) {
        for (i = 0; i < 10; i++) {
            if (jammer2Targets & 1 << i) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJammer2Burst)];
                GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)child + 4));
            }
        }
        PlayBattleSoundAtActor(393, -1, 64);
    }
    if (current->frame > 56 && current->frame < 64) {
        for (i = 0; i < 10; i++) {
            if (jammer2Targets & 1 << i) {
                for (spark = 0; spark < 2; spark++) {
                    child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJammer2Spark)];
                    GetActorBonePosition(i, battleActorStates[i].centerPart, (PointWork *)((int)child + 4));
                    child->x += rand() % 0x4b0 - 600;
                    child->y += rand() % 0x4b0 - 600;
                    child->z += rand() % 0x4b0 - 600;
                    child->valueC = rand() % 10;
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
        }
    }
    if (current->frame == 60) {
        for (i = 0; i < 10; i++) {
            if (jammer2Targets & 1 << i) {
                ShowTargetHit(i);
            }
        }
    }
    current->frame++;
    if (current->frame == 70) {
        FadeStageBrightness(0, 10);
        current->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one spark that flies off a target of the Jammer2 attack.
 * HOW: Shows one of ten animations, 9 to 18, at one and a half times its size, moves it on by
 *      its step and ends after the last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005218D7 ff7 DrawJammer2Spark */
void DrawJammer2Spark(void)
{
    int curFirstDrawing;
    int thisSecondDrawing;
    int pictureC;
    int myDrawingD;
    int fifthDrawing;
    int ownSixthPicture;
    int drawingG;
    int drawingH;
    int ninthDrawing;
    int tenthDrawing;
    MovingEffectTask *effect;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    curFirstDrawing = 9;
    thisSecondDrawing = 10;
    pictureC = 11;
    myDrawingD = 12;
    fifthDrawing = 13;
    ownSixthPicture = 14;
    drawingG = 15;
    drawingH = 16;
    ninthDrawing = 17;
    tenthDrawing = 18;
    PlaceScaledBillboard((EffectScratchVector *)((int)effect + 4), 0x1800, 0);
    jammer2SparkFrame = effect->frame;
    jammer2SparkSprite = GetSecondOfSet(*(int *)((char *)&curFirstDrawing + effect->valueC * 4), jammer2Set);
    jammer2SparkTexture = GetSpriteOfSet(*(int *)((char *)&curFirstDrawing + effect->valueC * 4), jammer2Set);
    jammer2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jammer2SparkSprite, battleOrderingTable + 112, 12, jammer2PacketPointer);
    if (!battlePaused) {
        effect->x += effect->stepX;
        effect->y += effect->stepY;
        effect->z += effect->stepZ;
        if (jammer2SparkSprite) {
            effect->frame++;
            if (effect->frame >= jammer2SparkSprite->kind->frameCount) {
                effect->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the burst that grows at a target of the Jammer2 attack.
 * HOW: The model faces the camera, starts at half its size, grows by 600 of 4096 a frame and
 *      fades to black. Ends after 15 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00521A42 ff7 DrawJammer2Burst */
void DrawJammer2Burst(void)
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
    jammer2BurstModel = GetDrawingOfSet(0, jammer2Set);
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
    PsxRotMatrixYXZ((EffectScratchVector *)jammer2BurstTurn, (PsxMatrix *)spinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&pictureMatrix, (PsxMatrix *)spinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&pictureMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&pictureMatrix);
    PsxSetFarColour(0, 0, 0);
    jammer2BurstFade = current->frame * 256;
    jammer2PacketPointer = DrawEffectModel((ModelDrawRequest *)&jammer2BurstModel, battleOrderingTable + 112, 12, jammer2PacketPointer);
    if (battlePaused) {
    } else {
        current->frame++;
        if (current->frame == 15) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the pattern that fills the screen in the Jammer2 attack.
 * HOW: One model has a fixed place in front of the camera, 8000 deep, and turns and grows
 *      there. It comes out of black in 8 frames, goes back to black from frame 23 and ends
 *      after 30. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00521BBC ff7 DrawJammer2Pattern */
void DrawJammer2Pattern(void)
{
    s16 spin[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    int spare;
    EffectTask *current;
    int unused[10];

    current = &effectTasks[currentEffectTask];
    jammer2PatternModel = GetDrawingOfSet(1, jammer2Set);
    jammer2PatternScaleY = current->frame * 300 + 0x2000;
    spin[0] = 0x420;
    spin[1] = current->frame * 32;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)spin, (PsxTurnMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)jammer2PatternScale);
    *(int *)((char *)theShiftXY + 2) = 0;
    *(int *)((char *)theShiftXY + 6) = -400;
    *(int *)((char *)shiftDepth + 2) = 0x1f40;
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    PsxSetFarColour(0, 0, 0);
    jammer2PatternFade = 0x1000 - jammer2PatternBrightness * 512;
    jammer2PacketPointer = DrawEffectModel((ModelDrawRequest *)&jammer2PatternModel, battleOrderingTable + 112, 12, jammer2PacketPointer);
    if (battlePaused) {
    } else {
        if (current->frame < 8) {
            jammer2PatternBrightness++;
        }
        if (current->frame > 22) {
            jammer2PatternBrightness--;
        }
        current->frame++;
        if (current->frame == 30) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of the pictures that fly from the attacker to the targets in the
 *      Jammer2 attack.
 * HOW: Shows one of seven pictures, 2 to 8, that faces the camera and spins. It gets darker
 *      from frame 12 and ends after 20. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00521D22 ff7 DrawJammer2Picture */
void DrawJammer2Picture(void)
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
    firstDrawing = 2;
    drawingB = 3;
    thirdPicture = 4;
    fourthPicture = 5;
    drawingE = 6;
    drawingF = 7;
    oneSeventhDrawing = 8;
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
    jammer2PictureSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->valueC * 4), jammer2Set);
    jammer2PictureTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->valueC * 4), jammer2Set);
    jammer2PictureBlue = curBrightness * 16;
    jammer2PictureGreen = jammer2PictureBlue;
    jammer2PictureRed = jammer2PictureGreen;
    jammer2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jammer2PictureSprite, battleOrderingTable + 112, 12, jammer2PacketPointer);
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
