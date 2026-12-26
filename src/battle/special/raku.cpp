#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that drops a rock on the
 *      target.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the 14 files of the folder SPECIAL/RAKU with keep kind 0: the whole rock, its
 *      halves, its quarters and three sprites.
 * Entry: nothing.
 * Exit: the set of the falling rock is loaded. */
/* @implements 0x0054D660 ff7 LoadFallingRockEffect */
void LoadFallingRockEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !fallingRockSet) {
        myDrawingCount = 14;
        drawings = fallingRockFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/RAKU", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&fallingRockSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that drops a rock on the target from high above.
 * HOW: Only passes on what it is given.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054D6F0 ff7 StartFallingModelEffect */
void StartFallingModelEffect(int targets, int attacker)
{
    StartFallingRockOnTargets(targets, attacker);
}

/* WHAT IT DOES: Loads the rock and drops one on every target, with its sound.
 * HOW: Starts the attack for each target, four frames apart.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054D705 ff7 StartFallingRockOnTargets */
void StartFallingRockOnTargets(int targets, int attacker)
{
    LoadFallingRockEffect();
    ForEachTarget(targets, attacker, 4, (int)StartFallingRockOnTarget);
    PlayBattleSoundAtActor(214, attacker, 64);
}

/* WHAT IT DOES: Starts the falling rock for one target.
 * HOW: Notes a point on the attacker and the middle of the target; the task that follows uses
 *      only the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054D73A ff7 StartFallingRockOnTarget */
void StartFallingRockOnTarget(int target, int attacker)
{
    EffectTask *newTask;

    newTask = &effectTasks[StartEffectTask((int)RunFallingRockEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart5, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)newTask + 12));
    newTask->pictureIndex = target;
}

/* WHAT IT DOES: Directs the falling rock and the hit.
 * HOW: Frame 0 lets the rock fall from a height of 2000. Frame 4 shows five sparks above the
 *      target, frame 5 the hit; frames 5 and 20 shake the camera. Ends on frame 50; halts while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054D7B0 ff7 RunFallingRockEffect */
void RunFallingRockEffect(void)
{
    int ownUnused[13];
    EffectTask *newTask;
    int unusedWord;
    s16 i;
    int notUsed[2];
    EffectTask *ownTask;
    int unused[2];

    ownTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!ownTask->frame) {
            newTask = &effectTasks[StartEffectTask((int)DrawFallingRock)];
            GetActorBonePosition(ownTask->pictureIndex, battleActorStates[ownTask->pictureIndex].centerPart, (PointWork *)((int)newTask + 4));
            newTask->y = 0xf830;
            newTask->stepY = 100;
        }
        if (ownTask->frame == 4) {
            for (i = 0; i < 5; i++) {
                newTask = &effectTasks[StartEffectTask((int)DrawFallingRockSpark)];
                GetActorBonePosition(ownTask->pictureIndex, battleActorStates[ownTask->pictureIndex].centerPart, (PointWork *)((int)newTask + 4));
                newTask->x += rand() % 800 - 400;
                newTask->y += rand() % 400 - 800;
                newTask->z += rand() % 800 - 400;
            }
        }
        if (ownTask->frame == 5 || ownTask->frame == 20) {
            StartEffectTask((int)ShakeCameraForRock);
        }
        if (ownTask->frame == 5) {
            ShowTargetHit(ownTask->pictureIndex);
        }
        ownTask->frame++;
        if (ownTask->frame == 50) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark where the rock hits the target.
 * HOW: Shows the sprite once; the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054D993 ff7 DrawFallingRockSpark */
void DrawFallingRockSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    rockSparkAnimation = GetSecondOfSet(11, fallingRockSet);
    rockSparkTexture = GetSpriteOfSet(11, fallingRockSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    rockSparkFrame = task->frame;
    fallingRockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&rockSparkAnimation, battleOrderingTable + 112, 12, fallingRockPacketPointer);
    if (battlePaused) {
    } else if (rockSparkAnimation) {
        task->frame++;
        if (task->frame >= rockSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the whole rock while it falls and breaks it in two.
 * HOW: The rock falls faster by 30 a frame. After five frames it ends, starts its two halves to
 *      the left and the right and throws out splinters.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054DA66 ff7 DrawFallingRock */
void DrawFallingRock(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int matrix[4];
    int shiftStore[2];
    int theMatrixShiftZ[2];
    MovingEffectTask *theHalf;
    s16 i;
    int notUsed[3];
    MovingEffectTask *ownTask;
    int unused[8];

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    fallingRockModel = GetDrawingOfSet(0, fallingRockSet);
    angleZ = 0;
    turnAngles[1] = angleZ;
    turnAngles[0] = turnAngles[1];
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)fallingRockScale);
    *(int *)((char *)shiftStore + 2) = ownTask->x;
    *(int *)((char *)shiftStore + 6) = ownTask->y;
    *(int *)((char *)theMatrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    fallingRockPacketPointer = DrawEffectModel((ModelDrawRequest *)&fallingRockModel, battleOrderingTable + 112, 12, fallingRockPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->stepY += 30;
        ownTask->y += ownTask->stepY;
        ownTask->frame++;
        if (ownTask->frame == 5) {
            ownTask->state = 0xffff;
            for (i = 0; i < 2; i++) {
                theHalf = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRockHalf)];
                theHalf->x = ownTask->x;
                theHalf->y = ownTask->y;
                theHalf->z = ownTask->z;
                theHalf->stepX = i ? -50 : 50;
                theHalf->stepY = 0xff74;
                theHalf->stepZ = rand() % 200 - 100;
                theHalf->stepC = 0;
                theHalf->valueD = i ? -100 : 100;
                theHalf->valueC = i;
            }
            ThrowRockSplinters(ownTask, -140);
        }
    }
}

/* WHAT IT DOES: Throws out six splinters of the rock.
 * HOW: Each gets a random direction on the ground, a speed of 100 to 199, the given speed
 *      upwards and one of 16 pictures.
 * Entry: the piece of rock that breaks, and the speed along y.
 * Exit: nothing. */
/* @implements 0x0054DC7A ff7 ThrowRockSplinters */
void ThrowRockSplinters(MovingEffectTask *rock, s16 riseSpeed)
{
    MovingEffectTask *newTask;
    s16 index;
    s16 reach;
    s16 angle;

    for (index = 0; index < 6; index++) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRockSplinter)];
        newTask->x = rock->x;
        newTask->y = rock->y;
        newTask->z = rock->z;
        reach = rand() % 100 + 100;
        angle = rand() % 0x1000;
        newTask->stepX = PsxCos(angle) * reach >> 12;
        newTask->stepZ = PsxSin(angle) * reach >> 12;
        newTask->stepY = riseSpeed;
        newTask->valueC = rand() % 16;
    }
}

/* WHAT IT DOES: Draws one splinter of the rock.
 * HOW: The splinter rolls on the screen, is pulled down by 40 a frame and bounces off the
 *      ground at its full speed. Ends after 15 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054DD7A ff7 DrawRockSplinter */
void DrawRockSplinter(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    rockSplinterAnimation = GetSecondOfSet(13, fallingRockSet);
    rockSplinterTexture = GetSpriteOfSet(13, fallingRockSet);
    turnAngles[1] = 0;
    turnAngles[0] = turnAngles[1];
    angleZ = task->frame * 256;
    PlaceTurnedRockSprite((EffectScratchVector *)((int)task + 4), (EffectScratchVector *)turnAngles, 0x1800);
    rockSplinterFrame = task->valueC;
    fallingRockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&rockSplinterAnimation, battleOrderingTable + 112, 12, fallingRockPacketPointer);
    if (battlePaused) {
    } else {
        task->stepY += 40;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (task->y > 0) {
            task->y = -task->y;
            task->stepY = -task->stepY;
        }
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a sprite of the falling rock that is turned in the battle.
 * HOW: Finds the place seen from the camera, scales by the size and joins the turn of the
 *      camera with the turn of the angles. The matrix it gives back holds only the turn of the
 *      angles and the place; the full one is loaded for the next points.
 * Entry: the place, the angles, and the size with 0x1000 for 1.
 * Exit: the matrix with the place of the sprite seen from the camera. */
/* @implements 0x0054DEDA ff7 PlaceTurnedRockSprite */
PsxMatrix *PlaceTurnedRockSprite(EffectScratchVector *place, EffectScratchVector *angles, s16 size)
{
    int flag;

    Matrix matrix = {0, 0, 0,  0, 0, 0,  0, 0, 0};
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans(place, (EffectScratchWork *)((char *)&matrix + 18), &flag);
    *(s16 *)((char *)&matrix + 16) = size;
    *(s16 *)((char *)&matrix + 8) = *(s16 *)((char *)&matrix + 16);
    *(s16 *)&matrix = *(s16 *)((char *)&matrix + 8);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)battleCameraMatrix);
    PsxRotMatrixYXZ(angles, (PsxMatrix *)rockSpriteMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)rockSpriteMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    rockSpriteMatrixX = *(int *)((char *)&matrix + 18);
    rockSpriteMatrixY = *(int *)((char *)&matrix + 22);
    rockSpriteMatrixZ = *(int *)((char *)&matrix + 26);
    return (PsxMatrix *)rockSpriteMatrix;
}

/* WHAT IT DOES: Draws one half of the broken rock and breaks it again.
 * HOW: The half rolls to its side while it rises and falls. After ten frames it ends, starts
 *      its two pieces and throws out splinters.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054DFD5 ff7 DrawRockHalf */
void DrawRockHalf(void)
{
    s16 turnAngles[2];
    s16 curAngleZ;
    int myModelMatrix[4];
    int shiftUsed[2];
    int matrixShiftZ[2];
    MovingEffectTask *quarter;
    s16 i;
    int notUsed[3];
    MovingEffectTask *ownTask;
    int unused[8];

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    rockHalfModel = GetDrawingOfSet(0, fallingRockSet);
    turnAngles[1] = 0;
    turnAngles[0] = turnAngles[1];
    curAngleZ = ownTask->stepC;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)myModelMatrix);
    PsxScaleMatrix((PsxMatrix *)myModelMatrix, (ScaleWork *)rockHalfScale);
    *(int *)((char *)shiftUsed + 2) = ownTask->x;
    *(int *)((char *)shiftUsed + 6) = ownTask->y;
    *(int *)((char *)matrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myModelMatrix, (PsxMatrixNode *)myModelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myModelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myModelMatrix);
    rockHalfModel = GetDrawingOfSet(rockHalfModels[ownTask->valueC], fallingRockSet);
    fallingRockPacketPointer = DrawEffectModel((ModelDrawRequest *)&rockHalfModel, battleOrderingTable + 112, 12, fallingRockPacketPointer);
    if (battlePaused) {
        return;
    }
    ownTask->stepY += 10;
    ownTask->x += ownTask->stepX;
    ownTask->y += ownTask->stepY;
    ownTask->z += ownTask->stepZ;
    ownTask->stepC += ownTask->valueD;
    ownTask->frame++;
    if (ownTask->frame == 10) {
        ownTask->state = 0xffff;
        for (i = 0; i < 2; i++) {
            quarter = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRockQuarter)];
            quarter->x = ownTask->x;
            quarter->y = ownTask->y;
            quarter->z = ownTask->z;
            quarter->stepX = ownTask->stepX + (i ? -40 : 40);
            quarter->stepY = ownTask->stepY;
            quarter->stepZ = rand() % 200 - 100;
            quarter->stepC = ownTask->stepC;
            quarter->valueD = i ? -100 : 100;
            quarter->valueC = ownTask->valueC * 2 + i;
        }
        ThrowRockSplinters(ownTask, ownTask->stepY);
    }
}

/* WHAT IT DOES: Draws one quarter of the broken rock with its shadow on the ground.
 * HOW: The piece rolls, is pulled down by 80 a frame and bounces 100 above the ground. The
 *      shadow lies flat below it and gets darker the lower the piece is. As soon as one shadow
 *      has been drawn, all pieces take the blended models. The piece fades in the last eight of
 *      its 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054E26E ff7 DrawRockQuarter */
void DrawRockQuarter(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    s16 shadowPlace[2];
    s16 shadowZ;
    PsxMatrix *shadowMatrix;
    s16 brightness;
    int modelMatrix[4];
    int shift[2];
    int shiftZRoom[2];
    int spare[2];
    s16 thisShadowLight;
    int thisUnused[3];
    MovingEffectTask *ownTaskHeld;
    int unused[8];

    ownTaskHeld = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!ownTaskHeld->frame) {
        rockQuarterModelShift = 0;
    }
    rockQuarterModel = GetDrawingOfSet(0, fallingRockSet);
    rockShadowAnimation = GetSecondOfSet(12, fallingRockSet);
    rockShadowTexture = GetSpriteOfSet(12, fallingRockSet);
    brightness = ownTaskHeld->frame < 12 ? 8 : 20 - ownTaskHeld->frame;
    turnAngles[1] = 0;
    turnAngles[0] = turnAngles[1];
    angleZ = ownTaskHeld->stepC;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)rockQuarterScale);
    *(int *)((char *)shift + 2) = ownTaskHeld->x;
    *(int *)((char *)shift + 6) = ownTaskHeld->y;
    *(int *)((char *)shiftZRoom + 2) = ownTaskHeld->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    rockQuarterFlags = brightness - 8 ? 8 : 0;
    rockQuarterFade = brightness * 16;
    rockQuarterModel = GetDrawingOfSet(rockQuarterModels[ownTaskHeld->valueC + rockQuarterModelShift], fallingRockSet);
    fallingRockPacketPointer = DrawEffectModel((ModelDrawRequest *)&rockQuarterModel, battleOrderingTable + 112, 12, fallingRockPacketPointer);
    thisShadowLight = 128 - (-ownTaskHeld->y >> 4);
    if (thisShadowLight > 0) {
        turnAngles[0] = 0x400;
        angleZ = 0;
        turnAngles[1] = angleZ;
        shadowPlace[0] = ownTaskHeld->x;
        shadowZ = ownTaskHeld->z;
        shadowPlace[1] = 0;
        shadowMatrix = PlaceTurnedRockSprite((EffectScratchVector *)shadowPlace, (EffectScratchVector *)turnAngles, 0x2000);
        if (shadowMatrix->transZ > 0) {
            rockQuarterModelShift = 4;
            rockShadowBlue = thisShadowLight * brightness >> 3;
            rockShadowGreen = rockShadowBlue;
            rockShadowRed = rockShadowGreen;
            fallingRockPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&rockShadowAnimation, battleOrderingTable + 112, 12, fallingRockPacketPointer);
        }
    }
    if (battlePaused) {
    } else {
        ownTaskHeld->stepY += 80;
        ownTaskHeld->x += ownTaskHeld->stepX;
        ownTaskHeld->y += ownTaskHeld->stepY;
        ownTaskHeld->z += ownTaskHeld->stepZ;
        if (ownTaskHeld->y > -100) {
            ownTaskHeld->stepY = -ownTaskHeld->stepY;
            ownTaskHeld->y = 0xff9c;
        }
        ownTaskHeld->stepC += ownTaskHeld->valueD;
        if (ownTaskHeld->frame > 12) {
            brightness--;
        }
        ownTaskHeld->frame++;
        if (ownTaskHeld->frame == 20) {
            ownTaskHeld->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Shakes the camera when the rock hits.
 * HOW: For six frames the point the camera looks at jumps up and down, 30 at first and 5 less
 *      on each frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054E5A7 ff7 ShakeCameraForRock */
void ShakeCameraForRock(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        cameraTargetY += (6 - task->frame) * 5 * (1 - task->frame % 2 * 2);
        task->frame++;
        if (task->frame == 6) {
            task->state = 0xffff;
        }
    }
}
