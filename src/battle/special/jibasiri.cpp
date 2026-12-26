#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      JIBASIRI, running along the ground, unless they are there already.
 * HOW: Asks for the 6 files of the folder SPECIAL/JIBASIRI with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00525E30 ff7 LoadJibasiriDrawings */
void LoadJibasiriDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !jibasiriSet) {
        fileCount = 6;
        drawings = jibasiriFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/JIBASIRI", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&jibasiriSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that sends a shock along the ground from
 *      the attacker to the target. The game's name for its files is JIBASIRI, running along the
 *      ground.
 * HOW: Only calls the next routine.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00525EC0 ff7 StartJibasiriEffect */
void StartJibasiriEffect(int targets, int attacker)
{
    StartJibasiriTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Jibasiri attack on all its targets.
 * HOW: Loads the drawings and starts the effect on each target with 4 frames between them.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00525ED5 ff7 StartJibasiriTargets */
void StartJibasiriTargets(int targets, int attacker)
{
    LoadJibasiriDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartJibasiriOnTarget);
}

/* WHAT IT DOES: Starts the Jibasiri attack for one target.
 * HOW: Notes the middle of the attacker as the start of the shock; the task gets the middle of
 *      the target and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00525EF6 ff7 StartJibasiriOnTarget */
void StartJibasiriOnTarget(int victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunJibasiri)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)&jibasiriStartX);
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
}

/* WHAT IT DOES: Runs the Jibasiri attack on one target frame by frame.
 * HOW: A red light over the screen rises for 16 frames and falls from frame 15, by 4 each time;
 *      it ends 4 above where it began and nothing sets it back. Frame 0 sends the shock off
 *      with sound 371. Frame 10 throws up 8 stones and a whirl at the target with sound 250.
 *      From frame 7 to 13 two blasts a frame appear round the target and the point the camera
 *      looks at jumps up and down by 32. The target is hit on frame 12 and the task ends after
 *      30. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00525F6A ff7 RunJibasiri */
void RunJibasiri(void)
{
    int curUnused[13];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 angle;
    MovingEffectTask *current;

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(jibasiriRed, 0, 0);
    if (battlePaused) {
    } else {
        if (current->frame < 16) {
            jibasiriRed += 4;
        }
        if (current->frame > 14) {
            jibasiriRed -= 4;
        }
        if (!current->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)MoveJibasiriShock)];
            child->x = jibasiriStartX;
            child->y = 0;
            child->z = jibasiriStartZ;
            child->stepX = (current->stepX - jibasiriStartX) / 10;
            child->stepZ = (current->stepZ - jibasiriStartZ) / 10;
            child->stepY = 0;
            RunSoundCommand(40, 64, 371, 0, 0, 0, 0, 0, 0);
        }
        if (current->frame == 10) {
            for (i = 0; i < 8; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibasiriStone)];
                child->x = current->stepX + rand() % 400 + (-200);
                child->z = current->stepZ + rand() % 400 + (-200);
                child->y = 0;
                angle = rand() % 0x1000;
                child->stepX = PsxCos(angle) * 100 >> 12;
                child->stepZ = PsxSin(angle) * 100 >> 12;
                child->stepY = -rand() % 200 - 100;
                child->stepC = rand() % 20;
            }
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibasiriWhirl)];
            child->x = current->stepX;
            child->y = 0;
            child->z = current->stepZ;
            RunSoundCommand(41, 64, 250, 0, 0, 0, 0, 0, 0);
        }
        if (current->frame > 6 && current->frame < 14) {
            child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawJibasiriBlast)];
            child->x = current->stepX + rand() % 0x4b0 + (-600);
            child->y = current->stepY + rand() % 0x4b0 + (-600);
            child->z = current->stepZ + rand() % 0x4b0 + (-600);
            child->stepC = 0;
            child = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawJibasiriBlast)];
            child->x = current->stepX + rand() % 0x640 + (-800);
            child->y = current->stepY + rand() % 0x640 + (-800);
            child->z = current->stepZ + rand() % 0x640 + (-800);
            child->stepC = 1;
            cameraTargetY += 32 - current->frame % 2 * 64;
        }
        if (current->frame == 12) {
            ShowTargetHit(current->target);
        }
        current->frame++;
        if (current->frame == 30) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one blast round the target of the Jibasiri attack.
 * HOW: Shows one of two animations at twice its size; the second takes one of the battle's own
 *      textures. Ends after the last frame. Stands still while the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x005263BC ff7 DrawJibasiriBlast */
void DrawJibasiriBlast(void)
{
    int firstDrawing;
    int drawingB;
    PictureEffectTask *current;

    current = (PictureEffectTask *)&drawTasks[currentDrawTask];
    firstDrawing = 2;
    drawingB = 3;
    PlaceScaledBillboard((EffectScratchVector *)((int)current + 4), 0x2000, 0);
    jibasiriBlastSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + current->pictureIndex * 4), jibasiriSet);
    if (current->pictureIndex != 1) {
        jibasiriBlastTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + current->pictureIndex * 4), jibasiriSet);
    } else {
        jibasiriBlastTexture = GetBattleTexture(3, battleResources);
    }
    jibasiriBlastFrame = current->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibasiriBlastSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && jibasiriBlastSprite) {
        current->frame++;
        if (current->frame >= jibasiriBlastSprite->kind->frameCount) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the whirl at the target of the Jibasiri attack.
 * HOW: The model turns about the upright axis and grows in all directions. It gets darker by 4
 *      a frame and ends after 30 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005264D4 ff7 DrawJibasiriWhirl */
void DrawJibasiriWhirl(void)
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
    jibasiriWhirlModel = GetDrawingOfSet(1, jibasiriSet);
    spin[0] = 0;
    spin[1] = task->frame * 64;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    jibasiriWhirlScaleZ = task->frame * 256 + 0x3000;
    jibasiriWhirlScaleX = jibasiriWhirlScaleZ;
    jibasiriWhirlScaleY = task->frame * 256 + 0x2000;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&jibasiriWhirlScaleX);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    jibasiriWhirlFade = 128 - task->frame * 4;
    jibasiriPacketPointer = DrawEffectModel((ModelDrawRequest *)&jibasiriWhirlModel, battleOrderingTable + 112, 12, jibasiriPacketPointer);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 30) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one stone that the Jibasiri attack throws up and moves it on.
 * HOW: Shows one of 20 pictures, the first four a little smaller. The stone spins, falls and
 *      springs off the ground. From frame 7 it gets darker and is drawn see-through; it ends
 *      after 15 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00526633 ff7 DrawJibasiriStone */
void DrawJibasiriStone(void)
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
    jibasiriStoneSprite = GetSecondOfSet(4, jibasiriSet);
    jibasiriStoneTexture = GetSpriteOfSet(4, jibasiriSet);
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
    matrixEnd[0] = current->stepC < 4 ? 0x1400 : 0x2000;
    upperCells = matrixEnd[0];
    faceMatrixHere = upperCells;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)rotation);
    PsxMulMatrix((PsxTurnMatrix *)&faceMatrixHere, (PsxMatrix *)rotation);
    PsxSetRotMatrix((PsxTurnMatrix *)&faceMatrixHere);
    PsxSetTransMatrix((PsxMatrixNode *)&faceMatrixHere);
    jibasiriStoneFrame = current->stepC;
    jibasiriStoneCode = curBrightness - 8 ? 46 : 44;
    jibasiriStoneBlue = curBrightness * 16;
    jibasiriStoneGreen = jibasiriStoneBlue;
    jibasiriStoneRed = jibasiriStoneGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibasiriStoneSprite, battleOrderingTable + 112, 12, battlePacketPointer);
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

/* WHAT IT DOES: Moves the end of the shock of the Jibasiri attack from the attacker to the
 *      target.
 * HOW: Each frame leaves a burst where the end is, moves the end by a tenth of the way, and
 *      throws up a stone and a cloud of dust there. Goes on for 12 frames, two more than the
 *      way takes. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005268C7 ff7 MoveJibasiriShock */
void MoveJibasiriShock(void)
{
    MovingEffectTask *started;
    s16 angle;
    MovingEffectTask *shock;

    shock = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibasiriBurst)];
        started->stepX = shock->x;
        started->stepZ = shock->z;
        started->stepY = 0;
        started->stepC = shock->frame;
        shock->x += shock->stepX;
        shock->z += shock->stepZ;
        started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibasiriStone)];
        started->x = shock->x;
        started->z = shock->z;
        started->y = 0;
        angle = rand() % 0x1000;
        started->stepX = PsxCos(angle) * 100 >> 12;
        started->stepZ = PsxSin(angle) * 100 >> 12;
        started->stepY = -rand() % 200 - 100;
        started->stepC = rand() % 16 + 4;
        started = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawJibasiriDust)];
        started->x = shock->x + rand() % 600 + (-300);
        started->z = shock->z + rand() % 600 + (-300);
        started->y = 0;
        shock->frame++;
        if (shock->frame == 12) {
            shock->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one cloud of dust along the shock of the Jibasiri attack.
 * HOW: The picture faces the camera at twice its size, shows one frame after the other and ends
 *      after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00526ABD ff7 DrawJibasiriDust */
void DrawJibasiriDust(void)
{
    int notUsed;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    jibasiriDustSprite = GetSecondOfSet(5, jibasiriSet);
    jibasiriDustTexture = GetSpriteOfSet(5, jibasiriSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)effect + 4), 0x2000, 0);
    jibasiriDustFrame = effect->frame;
    jibasiriPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&jibasiriDustSprite, battleOrderingTable + 112, 12, jibasiriPacketPointer);
    if (!battlePaused && jibasiriDustSprite) {
        effect->frame++;
        if (effect->frame >= jibasiriDustSprite->kind->frameCount) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one burst along the shock of the Jibasiri attack.
 * HOW: The model points away from the start of the shock and is larger the farther on it
 *      stands. It gets darker by a quarter a frame and ends after 4. Stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00526B90 ff7 DrawJibasiriBurst */
void DrawJibasiriBurst(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    s16 myDirection[2];
    s16 wayZ;
    MovingEffectTask *effect;
    int wayMatrix[8];
    int viewMatrixRoom[9];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    jibasiriBurstModel = GetDrawingOfSet(0, jibasiriSet);
    myDirection[0] = effect->stepX - jibasiriStartX;
    myDirection[1] = 0;
    wayZ = effect->stepZ - jibasiriStartZ;
    BuildDirectionMatrix((PsxMatrix *)myDirection, (PsxMatrix *)wayMatrix);
    PsxRotMatrixYXZ((EffectScratchVector *)jibasiriBurstTurn, (PsxMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)wayMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleZ = effect->stepC * 384 + 0xe00;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = effect->stepX;
    *(int *)((char *)shiftXY + 6) = 0;
    *(int *)((char *)shiftDepth + 2) = effect->stepZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrixRoom);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixRoom);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixRoom);
    jibasiriBurstFade = 96 - effect->frame * 24;
    jibasiriPacketPointer = DrawEffectModel((ModelDrawRequest *)&jibasiriBurstModel, battleOrderingTable + 112, 12, jibasiriPacketPointer);
    if (battlePaused) {
    } else {
        effect->frame++;
        if (effect->frame == 4) {
            effect->state = 0xffff;
        }
    }
}
