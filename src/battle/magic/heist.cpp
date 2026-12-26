#include "game.h"

/* WHAT IT DOES: Loads the two models for the spell Haste.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the hand and the clock from the folder magic/heist with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x00587C00 ff7 LoadHasteEffect */
void LoadHasteEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !hasteSet) {
        myDrawingCount = 2;
        drawings = hasteFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/heist", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&hasteSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Haste.
 * HOW: Clears the steps between the shapes of the clock, loads the set if needed, gives the
 *      clock its first shape and starts the tasks.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00587C90 ff7 StartHasteEffect */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartHasteEffect(int targets, int user)
{
    DrawingList *clock;

    memset(hasteShapeSteps, 0, 0x410);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadHasteEffect();
    clock = GetDrawingOfSet(1, hasteSet);
    if (clock) {
        hasteKeepWeight = 0.0f;
        hasteSourceWeight = 1.0f;
        hastePointSource = (int)hasteFirstShape;
        ForEachVertexWithNormal((int)BlendHasteClockPoint, (DrawnPolygonSet *)clock->contents);
    }
    StartHasteTasks(targets, user);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Moves one point of the clock of Haste towards another shape.
 * HOW: The new place is the old one times one weight plus the point of the chosen shape times
 *      the other. It is called for every point of the model.
 * Entry: the number of the point, a value that is not used, and the point.
 * Exit: the point is changed. */
/* @implements 0x00587D12 ff7 BlendHasteClockPoint */
void BlendHasteClockPoint(int pointIndex, int normal, FloatVector *point)
{
    PsxShortVector *shapePoint;

    shapePoint = (PsxShortVector *)(hastePointSource + pointIndex * 8);
    point->x = point->x * hasteKeepWeight + (float)shapePoint->x * hasteSourceWeight;
    point->y = point->y * hasteKeepWeight + (float)shapePoint->y * hasteSourceWeight;
    point->z = point->z * hasteKeepWeight + (float)shapePoint->z * hasteSourceWeight;
}

/* WHAT IT DOES: Starts the task that sets Haste up, keeps the targets and plays the sound.
 * HOW: One more task changes the packet buffer of the effects each frame.
 * Entry: the mask of the targets and the actor that casts the spell, which is not used.
 * Exit: nothing. */
/* @implements 0x00587D9D ff7 StartHasteTasks */
void StartHasteTasks(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)SetUpHaste);
    hasteTargets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 83);
}

/* WHAT IT DOES: Starts the four clocks of Haste round the targets.
 * HOW: Counts the targets. For one target the clocks circle its middle, 224 outside its body
 *      and 1900 away at most. For several they circle the middle of all at a fixed height with
 *      a radius of 1344. The clocks stand a quarter of a circle apart and grow by 256 a frame.
 *      The clock gets its first shape again, a second task changes the shape later, and this
 *      task ends.
 * Entry: none; reads the running effect task and the targets that are kept.
 * Exit: nothing. */
/* @implements 0x00587DEE ff7 SetUpHaste */
void SetUpHaste(void)
{
    DrawingList *theClock;
    MovingEffectTask *firstClock;
    MovingEffectTask *nextClock;
    int onlyTarget;
    int targetCount;
    int actorNow;
    int sizeStep;

    actorNow = 0;
    for (targetCount = 0; actorNow < 10; actorNow++) {
        if (hasteTargets & 1 << actorNow) {
            targetCount++;
            if (targetCount == 1) {
                onlyTarget = actorNow;
            }
        }
    }
    firstClock = (MovingEffectTask *)&effectTasks[currentEffectTask];
    firstClock->state = 0xffff;
    firstClock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunHasteShapes)];
    firstClock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHasteClock)];
    if (targetCount == 1) {
        GetActorBonePosition(onlyTarget, battleActorStates[onlyTarget].centerPart, (PointWork *)((int)firstClock + 4));
        firstClock->stepC = battleActorStates[onlyTarget].bodyRadius + 224;
        if (firstClock->stepC > 0x76c) {
            firstClock->stepC = 0x76c;
        }
    } else {
        GetTargetsCentre(hasteTargets, (PointWork *)((int)firstClock + 4));
        firstClock->y = 0xfc80;
        firstClock->stepC = 0x540;
    }
    firstClock->valueC = 0;
    firstClock->valueB = 0;
    firstClock->stepY = 0;
    firstClock->stepX = 0;
    firstClock->stepZ = 0;
    firstClock->valueD = 0x400;
    sizeStep = 256;
    firstClock->stepD = sizeStep < 32 ? 32 : sizeStep;
    firstClock->target = 0;
    nextClock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHasteClock)];
    *(Block8 *)((char *)nextClock + 4) = *(Block8 *)((char *)firstClock + 4);
    nextClock->valueC = 0;
    nextClock->valueB = 0;
    nextClock->stepY = 0;
    nextClock->stepX = 0;
    nextClock->stepZ = 0x400;
    nextClock->stepC = firstClock->stepC;
    nextClock->valueD = firstClock->valueD;
    nextClock->stepD = firstClock->stepD;
    nextClock->target = 0;
    nextClock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHasteClock)];
    *(Block8 *)((char *)nextClock + 4) = *(Block8 *)((char *)firstClock + 4);
    nextClock->valueC = 0;
    nextClock->valueB = 0;
    nextClock->stepY = 0;
    nextClock->stepX = 0;
    nextClock->stepZ = 0x800;
    nextClock->stepC = firstClock->stepC;
    nextClock->valueD = firstClock->valueD;
    nextClock->stepD = firstClock->stepD;
    nextClock->target = 0;
    nextClock = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawHasteClock)];
    *(Block8 *)((char *)nextClock + 4) = *(Block8 *)((char *)firstClock + 4);
    nextClock->valueC = 0;
    nextClock->valueB = 0;
    nextClock->stepY = 0;
    nextClock->stepX = 0;
    nextClock->stepZ = 0xc00;
    nextClock->stepC = firstClock->stepC;
    nextClock->valueD = firstClock->valueD;
    nextClock->stepD = firstClock->stepD;
    nextClock->target = 0;
    theClock = GetDrawingOfSet(1, hasteSet);
    if (theClock) {
        hasteKeepWeight = 0.0f;
        hasteSourceWeight = 1.0f;
        hastePointSource = (int)hasteFirstShape;
        ForEachVertexWithNormal((int)BlendHasteClockPoint, (DrawnPolygonSet *)theClock->contents);
    }
}

/* WHAT IT DOES: Moves and draws one clock of Haste and its hand.
 * HOW: For 20 frames the clock grows while it circles the targets and turns; the hand turns on
 *      its own, a little in front of the face, and moves outwards a little. From frame 20 on it
 *      waits until it comes to one of four places of its circle: nearest to the camera,
 *      farthest from it, or to a side. The angle to the view and its sign tell which. From
 *      there it flies off past the camera, each of the four on its own way and in its own
 *      number of frames, and tumbles. The frame does not go on while it waits. The task ends
 *      after frame 41. While the battle is paused it only draws.
 * Entry: none; reads the running effect task: its place is the middle of the circle, its target
 *        field holds which way the clock leaves.
 * Exit: nothing. */
/* @implements 0x00588175 ff7 DrawHasteClock */
void DrawHasteClock(void)
{
    s16 clockTurn[2];
    s16 handSpin;
    MovingEffectTask *theClock;
    s16 vector[2];
    s16 offsetZ;
    int flightFrames;
    int toMiddleXHeld;
    int ownMiddleY;
    int myToMiddleZ;
    int unusedWord;
    int curAge;
    int handMatrixHere[4];
    int handX[1];
    int hand_yZ_now[2];
    int notUsed;
    int viewMatrixNow[6];
    int viewShiftZUsed[2];
    int faceMatrix[4];
    int faceShiftXHeld[1];
    int faceShiftYZNow[2];
    int myUnused;
    int viewX;
    int curLookY;
    int lookZ;
    int theUnused;
    int theCrossX;
    int normalY;
    int unused[2];
    s16 thisOrbitTurn[2];
    s16 orbitTurnZHeld;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    theClock = (MovingEffectTask *)&effectTasks[currentEffectTask];
    clockTurn[0] = theClock->valueC;
    clockTurn[1] = theClock->stepX + theClock->stepZ + (-0x400);
    handSpin = 0;
    PsxRotMatrix((EffectScratchVector *)clockTurn, (PsxTurnMatrix *)faceMatrix);
    handSpin = theClock->valueB;
    PsxRotMatrix((EffectScratchVector *)clockTurn, (PsxTurnMatrix *)handMatrixHere);
    thisOrbitTurn[0] = 0;
    thisOrbitTurn[1] = theClock->stepY + theClock->stepZ;
    orbitTurnZHeld = 0;
    PsxRotMatrix((EffectScratchVector *)thisOrbitTurn, (PsxTurnMatrix *)viewMatrixNow);
    vector[0] = theClock->stepC;
    vector[1] = 0;
    offsetZ = 0;
    PsxApplyMatrix((PsxMatrix *)viewMatrixNow, (EffectScratchVector *)vector, (PsxVectorResult *)((char *)faceShiftXHeld + 2));
    curAge = theClock->frame * 3;
    vector[0] += curAge > 60 ? 60 : curAge;
    PsxApplyMatrix((PsxMatrix *)viewMatrixNow, (EffectScratchVector *)vector, (PsxVectorResult *)((char *)handX + 2));
    *(int *)((char *)faceShiftXHeld + 2) += theClock->x;
    *(int *)((char *)faceShiftYZNow + 2) += theClock->y;
    *(int *)((char *)faceShiftYZNow + 6) += theClock->z;
    *(int *)((char *)handX + 2) += theClock->x;
    *(int *)((char *)hand_yZ_now + 2) += theClock->y;
    *(int *)((char *)hand_yZ_now + 6) += theClock->z;
    if (!theClock->target && theClock->frame >= 20) {
        toMiddleXHeld = theClock->x - *(int *)((char *)faceShiftXHeld + 2);
        ownMiddleY = 0;
        myToMiddleZ = theClock->z - *(int *)((char *)faceShiftYZNow + 6);
        viewX = cameraTargetX - cameraEyeX;
        curLookY = 0;
        lookZ = cameraTargetZ - cameraEyeZ;
        PsxVectorNormal((EffectScratchWork *)&toMiddleXHeld, (EffectScratchWork *)&toMiddleXHeld);
        PsxVectorNormal((EffectScratchWork *)&viewX, (EffectScratchWork *)&viewX);
        curAge = AngleBetweenVectors((ScaleWork *)&viewX, (ScaleWork *)&toMiddleXHeld, (EffectScratchWork *)&theCrossX);
        if (curAge <= 128) {
            theClock->target = 4;
        }
        if (curAge >= 0x780 && curAge <= 0x880) {
            theClock->target = 2;
        }
        if (curAge >= 896 && curAge <= 0x480) {
            if (normalY > 0) {
                theClock->target = 3;
            } else {
                theClock->target = 1;
            }
        }
    }
    if (theClock->target) {
        switch (theClock->target) {
        case 2:
            thisOrbitTurn[0] = 64;
            thisOrbitTurn[1] = 0xffb0;
            orbitTurnZHeld = 0;
            flightFrames = 16;
            break;
        case 3:
            thisOrbitTurn[0] = 32;
            thisOrbitTurn[1] = 64;
            orbitTurnZHeld = 0;
            flightFrames = 12;
            break;
        case 4:
            thisOrbitTurn[0] = 0xffc0;
            thisOrbitTurn[1] = 0xffa0;
            orbitTurnZHeld = 0;
            flightFrames = 10;
            break;
        case 1:
            thisOrbitTurn[0] = 0xffb0;
            thisOrbitTurn[1] = 96;
            orbitTurnZHeld = 0;
            flightFrames = 21;
        }
        PsxRotMatrix((EffectScratchVector *)thisOrbitTurn, (PsxTurnMatrix *)viewMatrixNow);
        vector[0] = cameraEyeX - cameraTargetX;
        vector[1] = cameraEyeY - cameraTargetY;
        offsetZ = cameraEyeZ - cameraTargetZ;
        PsxApplyMatrixSV((PsxMatrix *)battleCameraMatrix, (EffectScratchVector *)vector, (PointWork *)vector);
        PsxApplyMatrixSV((PsxMatrix *)viewMatrixNow, (EffectScratchVector *)vector, (PointWork *)vector);
        PsxTransposeMatrix((int)battleCameraMatrix, (PsxTurnMatrix *)viewMatrixNow);
        PsxApplyMatrixSV((PsxMatrix *)viewMatrixNow, (EffectScratchVector *)vector, (PointWork *)vector);
        vector[0] += cameraTargetX;
        vector[1] += cameraTargetY;
        offsetZ += cameraTargetZ;
        curAge = theClock->frame - 20;
        *(int *)((char *)faceShiftXHeld + 2) += (vector[0] - *(int *)((char *)faceShiftXHeld + 2)) / flightFrames * curAge;
        *(int *)((char *)faceShiftYZNow + 2) += (vector[1] - *(int *)((char *)faceShiftYZNow + 2)) / flightFrames * curAge;
        *(int *)((char *)faceShiftYZNow + 6) += (offsetZ - *(int *)((char *)faceShiftYZNow + 6)) / flightFrames * curAge;
        *(int *)((char *)handX + 2) += (vector[0] - *(int *)((char *)handX + 2)) / flightFrames * curAge;
        *(int *)((char *)hand_yZ_now + 2) += (vector[1] - *(int *)((char *)hand_yZ_now + 2)) / flightFrames * curAge;
        *(int *)((char *)hand_yZ_now + 6) += (offsetZ - *(int *)((char *)hand_yZ_now + 6)) / flightFrames * curAge;
    }
    scaleZ = theClock->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)faceMatrix, (PsxMatrixNode *)viewMatrixNow);
    PsxScaleMatrix((PsxMatrix *)viewMatrixNow, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixNow);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(1, hasteSet);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)handMatrixHere, (PsxMatrixNode *)viewMatrixNow);
    *(int *)((char *)viewShiftZUsed + 2) -= theClock->frame * 2;
    PsxScaleMatrix((PsxMatrix *)viewMatrixNow, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixNow);
    request->model = GetDrawingOfSet(0, hasteSet);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (theClock->frame >= 41) {
        theClock->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        theClock->stepX -= 256;
        theClock->valueB += 384;
        if (theClock->target) {
            theClock->stepX += 384;
            theClock->valueC += 64;
        }
        if (!theClock->target) {
            theClock->stepY -= 256;
        }
        if (theClock->frame < 20) {
            theClock->valueD += theClock->stepD;
        }
        if (theClock->frame < 20 || theClock->target) {
            theClock->frame++;
        }
    }
}

/* WHAT IT DOES: Changes the shape of the clocks of Haste and shows the hits.
 * HOW: All four clocks use one model. On frame 1 the steps from the first to the second shape
 *      are worked out, on frame 7 those from the second to the third. The share of the step is
 *      cut to a whole number, so the clock does not bend slowly: it jumps to the second shape
 *      on frame 7 and to the third when the share is full. On frame 20 the hit shows on every
 *      target and the task ends. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005889C4 ff7 RunHasteShapes */
void RunHasteShapes(void)
{
    DrawingList *lateClock;
    DrawingList *clockUsed;
    ShownEffectTask *task;
    int i;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame < 7) {
            if (task->frame == 1) {
                task->valueD = 0;
                task->stepD = 682;
                MakeHasteShapeSteps((HasteShapePoint *)hasteFirstShape, (HasteShapePoint *)hasteSecondShape, (HasteShapePoint *)hasteShapeSteps);
            }
            clockUsed = GetDrawingOfSet(1, hasteSet);
            if (clockUsed) {
                hasteKeepWeight = 1.0f;
                hasteSourceWeight = (float)(task->valueD / 0x1000);
                hastePointSource = (int)hasteShapeSteps;
                ForEachVertexWithNormal((int)BlendHasteClockPoint, (DrawnPolygonSet *)clockUsed->contents);
            }
        } else {
            if (task->frame == 7) {
                task->valueD = 0;
                task->stepD = 819;
                MakeHasteShapeSteps((HasteShapePoint *)hasteSecondShape, (HasteShapePoint *)hasteThirdShape, (HasteShapePoint *)hasteShapeSteps);
            }
            lateClock = GetDrawingOfSet(1, hasteSet);
            if (lateClock) {
                hasteKeepWeight = 0.0f;
                hasteSourceWeight = 1.0f;
                hastePointSource = (int)hasteSecondShape;
                ForEachVertexWithNormal((int)BlendHasteClockPoint, (DrawnPolygonSet *)lateClock->contents);
                hasteKeepWeight = 1.0f;
                hasteSourceWeight = (float)(task->valueD / 0x1000);
                hastePointSource = (int)hasteShapeSteps;
                ForEachVertexWithNormal((int)BlendHasteClockPoint, (DrawnPolygonSet *)lateClock->contents);
            }
        }
        if (task->frame == 20) {
            for (i = 0; i < 10; i++) {
                if (hasteTargets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
            task->state = 0xffff;
        }
        task->valueD += task->stepD;
        if (task->valueD > 0x1000) {
            task->valueD = 0x1000;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Works out the way of every point from one shape of the clock of Haste to
 *      another.
 * HOW: Takes the difference of the 130 points.
 * Entry: the first shape, the second shape and the room for the differences.
 * Exit: the differences are filled in. */
/* @implements 0x00588BF2 ff7 MakeHasteShapeSteps */
void MakeHasteShapeSteps(HasteShapePoint *fromShape, HasteShapePoint *toShape, HasteShapePoint *steps)
{
    int i;

    for (i = 0; i < 130; i++) {
        steps[i].x = toShape[i].x - fromShape[i].x;
        steps[i].y = toShape[i].y - fromShape[i].y;
        steps[i].z = toShape[i].z - fromShape[i].z;
    }
}
