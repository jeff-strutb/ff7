#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      JIBAKU2, blowing oneself up, unless they are there already.
 * HOW: Asks for the 11 files of the folder SPECIAL/JIBAKU2 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x005372B0 ff7 LoadJibaku2Drawings */
void LoadJibaku2Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !jibaku2Set) {
        fileCount = 11;
        drawings = jibaku2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/JIBAKU2", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&jibaku2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy that blows itself up with a great blast. The
 *      game's name for its files is JIBAKU2, blowing oneself up.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00537340 ff7 StartJibaku2Effect */
void StartJibaku2Effect(int targets, int attacker)
{
    StartJibaku2Targets(targets, attacker);
}

/* WHAT IT DOES: Starts the Jibaku2 attack on all its targets and the task that darkens the
 *      stage.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 318 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00537355 ff7 StartJibaku2Targets */
void StartJibaku2Targets(int targets, int attacker)
{
    LoadJibaku2Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartJibaku2OnTarget);
    PlayBattleSoundAtActor(318, attacker, 0);
    StartEffectTask((int)DarkenJibaku2Stage);
}

/* WHAT IT DOES: Darkens the stage during the Jibaku2 attack.
 * HOW: The stage goes black in 20 frames; on frame 40 it starts to get its light back and the
 *      task ends.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00537397 ff7 DarkenJibaku2Stage */
void DarkenJibaku2Stage(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (!task->frame) {
        stageColourBlue = 0;
        stageColourGreen = stageColourBlue;
        stageColourRed = stageColourGreen;
        FadeStageBrightness(0x1000, 20);
    }
    task->frame++;
    if (task->frame == 40) {
        FadeStageBrightness(0, 20);
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Starts the blast of the Jibaku2 attack for one target.
 * HOW: The task gets the middle of the attacker and both numbers.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0053741A ff7 StartJibaku2OnTarget */
void StartJibaku2OnTarget(s16 victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunJibaku2)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
    started->otherActor = attacker;
}

/* WHAT IT DOES: Runs the Jibaku2 attack on one target frame by frame.
 * HOW: For 15 frames small blasts appear on the attacker. Frame 15 throws out 12 pieces of
 *      debris and 12 streaks in a circle, with sound 152. Frames 16, 20 and 24 start a whirl at
 *      three places in a circle round the attacker. From frame 16 to 20 four clouds of smoke
 *      and eight flames a frame fly out, and from frame 33 to 43 two last blasts a frame
 *      follow. The target is hit on frame 40 and the task ends after 50. Stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00537477 ff7 RunJibaku2 */
void RunJibaku2(void)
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

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (current->frame < 15) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibaku2Blast)];
            child->x = current->stepX + rand() % 0x4b0 + (-600);
            child->y = current->stepY + rand() % 0x4b0 + (-600);
            child->z = current->stepZ + rand() % 0x4b0 + (-600);
            child->stepC = rand() % 4;
        }
        if (current->frame == 15) {
            for (i = 0; i < 12; i++) {
                child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawJibaku2Debris)];
                child->x = current->stepX + rand() % 400 + (-200);
                child->z = current->stepZ + rand() % 400 + (-200);
                child->y = 0;
                RandomPointOnSphere(-300, 100, (PointWork *)((int)child + 12));
                child->stepC = rand() % 20;
            }
            for (i = 0; i < 12; i++) {
                child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawJibaku2Streak)];
                child->x = current->stepX;
                child->y = 0;
                child->z = current->stepZ;
                angle = -rand() % 0x400;
                child->valueC = angle;
                arm[0] = PsxCos(angle) * 200 >> 12;
                arm[1] = PsxSin(angle) * 200 >> 12;
                offsetZNow = 0;
                myTurnZ = 0;
                ownTurn[0] = myTurnZ;
                ownTurn[1] = i * 256;
                child->stepC = ownTurn[1];
                PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)matrix);
                *(int *)((char *)shiftDepth + 2) = 0;
                *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
                *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
                PsxSetRotMatrix((PsxTurnMatrix *)matrix);
                PsxSetTransMatrix((PsxMatrixNode *)matrix);
                PsxRotTransSV((EffectScratchVector *)arm, (EffectScratchVector *)((int)child + 12), &depthFlags);
            }
            PlayBattleSoundAtActor(152, current->otherActor, 0);
        }
        if (current->frame >= 15 && (current->frame < 27 && !(current->frame % 4))) {
            angle = current->frame - 15 >> 2;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibaku2Whirl)];
            child->x = current->stepX + (PsxSin(angle * 0x555) * 0x4b0 >> 12);
            child->y = 0;
            child->z = current->stepZ + (PsxCos(angle * 0x555) * 0x4b0 >> 12);
        }
        if (current->frame > 15 && current->frame < 21) {
            for (i = 0; i < 4; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibaku2Smoke)];
                child->x = current->stepX + rand() % 0x640 + (-800);
                child->y = -rand() % 0x4b0;
                child->z = current->stepZ + rand() % 0x640 + (-800);
            }
            for (i = 0; i < 8; i++) {
                angle = rand() % 0x1000;
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibaku2Blast)];
                child->x = current->stepX;
                child->y = 0xff38;
                child->z = current->stepZ;
                child->stepX = PsxSin(angle) * 60 >> 12;
                child->stepZ = PsxCos(angle) * 60 >> 12;
                child->stepY = -rand() % 40 - 120;
                child->stepC = 5;
            }
        }
        if (current->frame > 32 && current->frame < 44) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibaku2Blast)];
            child->x = current->stepX + rand() % 0x4b0 + (-600);
            child->y = current->stepY + rand() % 0x4b0 + (-600);
            child->z = current->stepZ + rand() % 0x4b0 + (-600);
            child->stepC = 4;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibaku2Blast)];
            child->x = current->stepX + rand() % 0x4b0 + (-600);
            child->y = current->stepY + rand() % 0x4b0 + (-600);
            child->z = current->stepZ + rand() % 0x4b0 + (-600);
            child->stepC = 6;
        }
        if (current->frame == 40) {
            ShowTargetHit(current->target);
        }
        current->frame++;
        if (current->frame == 50) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one small blast or flame of the Jibaku2 attack.
 * HOW: The kind chooses one of seven animations, 1 to 7. Kind 5 is three times its size and
 *      flies along its step, the others are twice their size and stand still. Kind 6 takes one
 *      of the battle's own textures. Ends after the last frame. Stands still while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00537B33 ff7 DrawJibaku2Blast */
void DrawJibaku2Blast(void)
{
    int firstDrawing;
    int drawingB;
    int thirdPicture;
    int fourthPicture;
    int drawingE;
    int drawingF;
    int pictureG;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    firstDrawing = 1;
    drawingB = 2;
    thirdPicture = 3;
    fourthPicture = 4;
    drawingE = 5;
    drawingF = 6;
    pictureG = 7;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), oneTask->stepC - 5 ? 0x2000 : 0x3000, 0);
    jibaku2BlastSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->stepC * 4), jibaku2Set);
    if (oneTask->stepC != 6) {
        jibaku2BlastTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->stepC * 4), jibaku2Set);
    } else {
        jibaku2BlastTexture = GetBattleTexture(3, battleResources);
    }
    jibaku2BlastFrame = oneTask->frame;
    jibaku2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibaku2BlastSprite, battleOrderingTable + 112, 12, jibaku2PacketPointer);
    if (!battlePaused) {
        if (oneTask->stepC == 5) {
            oneTask->x += oneTask->stepX;
            oneTask->y += oneTask->stepY;
            oneTask->z += oneTask->stepZ;
        }
        if (jibaku2BlastSprite) {
            oneTask->frame++;
            if (oneTask->frame >= jibaku2BlastSprite->kind->frameCount) {
                oneTask->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws one cloud of smoke of the Jibaku2 attack.
 * HOW: Shows eight frames and holds the last one. The cloud starts at twice its size, grows and
 *      gets darker, and ends after 24 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00537CD3 ff7 DrawJibaku2Smoke */
void DrawJibaku2Smoke(void)
{
    s16 shown;
    EffectTask *current;

    current = &effectTasks[currentEffectTask];
    jibaku2SmokeSprite = GetSecondOfSet(10, jibaku2Set);
    jibaku2SmokeTexture = GetSpriteOfSet(10, jibaku2Set);
    shown = current->frame < 8 ? current->frame : 7;
    PlaceScaledBillboard((EffectScratchVector *)((int)current + 4), current->frame * 192 + 0x2000, 0);
    jibaku2SmokeFrame = shown;
    jibaku2SmokeBlue = 96 - current->frame * 4;
    jibaku2SmokeGreen = jibaku2SmokeBlue;
    jibaku2SmokeRed = jibaku2SmokeGreen;
    jibaku2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibaku2SmokeSprite, battleOrderingTable + 112, 12, jibaku2PacketPointer);
    if (!battlePaused) {
        current->frame++;
        if (current->frame == 24) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one piece of debris of the Jibaku2 attack and moves it on.
 * HOW: Shows one of 20 pictures, the first four a little smaller. The piece spins, falls and
 *      springs off the ground. From frame 7 it gets darker and is drawn see-through; it ends
 *      after 15 frames. Stands still while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00537DF4 ff7 DrawJibaku2Debris */
void DrawJibaku2Debris(void)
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

    current = (MovingEffectTask *)&drawTasks[currentDrawTask];
    jibaku2DebrisSprite = GetSecondOfSet(8, jibaku2Set);
    jibaku2DebrisTexture = GetSpriteOfSet(8, jibaku2Set);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&ownMatrixMiddle + column * 2) = 0;
        matrix[column + 1] = 0;
        *(s16 *)((char *)&faceMatrixHere + column * 2) = 0;
    }
    curBrightness = current->frame < 7 ? 8 : 15 - current->frame;
    spin[1] = 0;
    spin[0] = spin[1];
    angleZ = current->valueC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)current + 4), (EffectScratchWork *)((char *)matrixEnd + 2), &projectionFlags);
    matrixEnd[0] = current->stepC < 4 ? 0x2000 : 0x2800;
    upperCells = matrixEnd[0];
    faceMatrixHere = upperCells;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)rotation);
    PsxMulMatrix((PsxTurnMatrix *)&faceMatrixHere, (PsxMatrix *)rotation);
    PsxSetRotMatrix((PsxTurnMatrix *)&faceMatrixHere);
    PsxSetTransMatrix((PsxMatrixNode *)&faceMatrixHere);
    jibaku2DebrisFrame = current->stepC;
    jibaku2DebrisCode = curBrightness - 8 ? 46 : 44;
    jibaku2DebrisBlue = curBrightness * 16;
    jibaku2DebrisGreen = jibaku2DebrisBlue;
    jibaku2DebrisRed = jibaku2DebrisGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibaku2DebrisSprite, battleOrderingTable + 112, 12, battlePacketPointer);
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
        if (current->frame == 15) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one streak of light that flies out of the Jibaku2 blast.
 * HOW: The picture is six times its size and lies in space along the way it flies. It gets
 *      darker by an eighth a frame and ends after 8. Stands still while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x00538088 ff7 DrawJibaku2Streak */
void DrawJibaku2Streak(void)
{
    s16 spin[2];
    s16 angleZ;
    int rotation[8];
    s16 faceMatrixHere;
    s16 matrix[2];
    s16 upperCells;
    s16 ownMatrixMiddle;
    s16 matrixEnd[8];
    s16 column;
    int projectionFlags;
    MovingEffectTask *current;

    current = (MovingEffectTask *)&drawTasks[currentDrawTask];
    jibaku2StreakSprite = GetSecondOfSet(9, jibaku2Set);
    jibaku2StreakTexture = GetSpriteOfSet(9, jibaku2Set);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&ownMatrixMiddle + column * 2) = 0;
        matrix[column + 1] = 0;
        *(s16 *)((char *)&faceMatrixHere + column * 2) = 0;
    }
    angleZ = current->valueC + 0x400;
    spin[0] = 0;
    spin[1] = current->stepC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)current + 4), (EffectScratchWork *)((char *)matrixEnd + 2), &projectionFlags);
    matrixEnd[0] = 0x6000;
    upperCells = matrixEnd[0];
    faceMatrixHere = upperCells;
    PsxMulMatrix((PsxTurnMatrix *)&faceMatrixHere, (PsxMatrix *)battleCameraMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)rotation);
    PsxMulMatrix((PsxTurnMatrix *)&faceMatrixHere, (PsxMatrix *)rotation);
    PsxSetRotMatrix((PsxTurnMatrix *)&faceMatrixHere);
    PsxSetTransMatrix((PsxMatrixNode *)&faceMatrixHere);
    jibaku2StreakBlue = 128 - current->frame * 16;
    jibaku2StreakGreen = jibaku2StreakBlue;
    jibaku2StreakRed = jibaku2StreakGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibaku2StreakSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        current->x += current->stepX;
        current->y += current->stepY;
        current->z += current->stepZ;
        current->frame++;
        if (current->frame == 8) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one whirl of the Jibaku2 attack.
 * HOW: The model turns about the upright axis and grows in all directions. It gets darker by 4
 *      a frame and ends after 30 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00538285 ff7 DrawJibaku2Whirl */
void DrawJibaku2Whirl(void)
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
    jibaku2WhirlModel = GetDrawingOfSet(0, jibaku2Set);
    spin[0] = 0;
    spin[1] = task->frame * 64;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    jibaku2WhirlScaleZ = task->frame * 256 + 0x3000;
    jibaku2WhirlScaleX = jibaku2WhirlScaleZ;
    jibaku2WhirlScaleY = task->frame * 256 + 0x2000;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&jibaku2WhirlScaleX);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    jibaku2WhirlFade = 128 - task->frame * 4;
    jibaku2PacketPointer = DrawEffectModel((ModelDrawRequest *)&jibaku2WhirlModel, battleOrderingTable + 112, 12, jibaku2PacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 30) {
            task->state = 0xffff;
        }
    }
}
