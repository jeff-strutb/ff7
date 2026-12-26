#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of Livewire, the lightning attack of Vincent as
 *      Death Gigas.
 * HOW: Does nothing before the battle has its resources or when the set is there already. It
 *      asks for 6 entries from the folder `limit2/spark` of the battle data, with keep kind 0.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the effect is set. */
/* @implements 0x00463DC0 ff7 LoadLivewireDrawings */
void LoadLivewireDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int loader;
    int optionWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !livewireDrawings) {
        fileCount = 6;
        theFileList = livewireFiles;
        loader = battleResources->drawingPool;
        options = (TextureSetOptions *)optionWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("LIMIT2/SPARK", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&livewireDrawings, (void *)loader);
    }
}

/* WHAT IT DOES: Starts Livewire; it stands in the table of limit break effects.
 * HOW: Passes the targets and the attacker on.
 * Entry: the targets, one bit each; the attacker.
 * Exit: 0 always. */
/* @implements 0x00463E50 ff7 StartLivewireAction */
int StartLivewireAction(int targets, int attacker)
{
    StartLivewire(targets, attacker);
    return 0;
}

/* WHAT IT DOES: Starts the effect of Livewire.
 * HOW: Starts the task that swaps the packet buffers, loads the drawings, starts the task that
 *      sets the effect up and notes who is hit and who attacks.
 * Entry: the targets, one bit each; the attacker.
 * Exit: nothing; the tasks run. */
/* @implements 0x00463E67 ff7 StartLivewire */
void StartLivewire(int targets, int attacker)
{
    int unused[2];

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    LoadLivewireDrawings();
    StartEffectTask((int)SetUpLivewireTask);
    livewireTargets = targets;
    livewireAttacker = attacker;
}

/* WHAT IT DOES: Gets everything ready for Livewire: where the bolts come from, where they go,
 *      and where the targets stand.
 * HOW: Runs once. The bolts come from the middle of the attacker. The directing task is put at
 *      the middle of the targets, 864 above the ground, with a reach of 3456 to the sides and
 *      1440 up and down. Each target's place is noted, with a random number that says which way
 *      it is pushed first.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the directing task is started and this one ends. */
/* @implements 0x00463EB2 ff7 SetUpLivewireTask */
void SetUpLivewireTask(void)
{
    ShownEffectTask *task;
    int i;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(livewireAttacker, battleActorStates[livewireAttacker].centerPart, (PointWork *)&livewireSourceX);
    livewireSourceRadius = battleActorStates[livewireAttacker].bodyRadius;
    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DirectLivewireTask)];
    GetTargetsCentre(livewireTargets, (PointWork *)((int)task + 4));
    task->y = 0xfca0;
    task->valueD = 0xd80;
    task->stepD = 0x5a0;
    task->valueE = 0;
    for (i = 0; i < 10; i++) {
        if (livewireTargets & 1 << i) {
            *(Block8 *)((char *)livewireHomePlaces + i * 8) = *(Block8 *)((char *)battleActorStates + i * 6892 + 358);
            livewireShakes[i].startSide = rand();
            livewireShakes[i].pushCount = 0;
        }
    }
}

/* WHAT IT DOES: Directs Livewire from start to end: sparks round the attacker, bolts to the
 *      targets, the dark stage and the shaking of the targets.
 * HOW: Works by the frame number. Sparks come every third frame at first, then more and more
 *      often until frame 62. Frames 37 to 56 send out a wave every fourth frame. Frames 40 to
 *      55 each start a bolt and a bent streak at random points round the targets, 42 to 60 two
 *      flashes a frame, and push the targets 32 to one side and the other. The stage is dark
 *      from frame 8 to 72. The hit is told at frame 75 and the targets are put back at frame
 *      80. The axis the streak's direction is turned around is never filled in, so it holds
 *      whatever is in memory.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x00463FDE ff7 DirectLivewireTask */
void DirectLivewireTask(void)
{
    int turnMatrix[8];
    ShownEffectTask *curTask;
    ShownEffectTask *spawned;
    MovingEffectTask *child;
    int sizeFactor;
    int largestSize;
    int curHalfHeight;
    int directionX;
    int directionY;
    int sideZ;
    int unused;
    int twice;
    int value;
    int theI;
    int axis[4];
    s16 darkness;

    if (battlePaused) {
        return;
    }
    curTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (curTask->frame < 16) {
        if (curTask->frame % 3 == 1) {
            StartLivewireSparks((int)curTask, 1);
        }
    } else if (curTask->frame < 25) {
        if (curTask->frame & 1) {
            StartLivewireSparks((int)curTask, 1);
        }
    } else if (curTask->frame < 38) {
        StartLivewireSparks((int)curTask, 1);
    } else if (curTask->frame < 63) {
        StartLivewireSparks((int)curTask, 2);
    } else if (curTask->frame < 65) {
        StartLivewireSparks((int)curTask, 1);
    } else if (curTask->frame < 80) {
        if (curTask->frame & 1) {
            StartLivewireSparks((int)curTask, 1);
        }
    } else if (curTask->frame % 3 == 1) {
        StartLivewireSparks((int)curTask, 1);
    }
    if (curTask->frame == 6) {
        PlayEffectSound(40, GetSoundPan((EffectScratchVector *)&livewireSourceX), 387);
    } else if (curTask->frame == 38) {
        PlayEffectSound(41, 64, 374);
    } else if (curTask->frame == 65) {
        PlayEffectSound(40, GetSoundPan((EffectScratchVector *)&livewireSourceX), 0);
    }
    if (curTask->frame >= 37 && curTask->frame <= 56) {
        theI = (curTask->frame + 1) % 4;
        if (!theI) {
            spawned = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawLivewireWaveTask)];
            *(Block8 *)((char *)spawned + 4) = *(Block8 *)&livewireSourceX;
            spawned->valueD = 0;
            spawned->stepD = (livewireSourceRadius << 12) / 900;
        }
    }
    if (curTask->frame >= 40 && curTask->frame <= 55) {
        value = curTask->valueD;
        twice = value * 2;
        curHalfHeight = curTask->stepD;
        spawned = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawLivewireBoltTask)];
        *(Block8 *)((char *)spawned + 4) = *(Block8 *)((char *)curTask + 4);
        spawned->x += rand() % twice - value;
        spawned->y += rand() % (curHalfHeight * 2) - curHalfHeight;
        value = value / 3 * 2;
        twice = value * 2;
        spawned->z += rand() % twice - value;
        value = 0x1800;
        twice = rand() % 0x1200 + 0xe00;
        spawned->valueD = value * twice >> 12;
    }
    if (curTask->frame >= 40 && curTask->frame <= 55) {
        value = curTask->valueD;
        twice = value * 2;
        curHalfHeight = curTask->stepD;
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLivewireStreakTask)];
        *(Block8 *)((char *)child + 4) = *(Block8 *)((char *)curTask + 4);
        child->x += rand() % twice - value;
        child->y += rand() % (curHalfHeight * 2) - curHalfHeight;
        value = value / 3 * 2;
        twice = value * 2;
        child->z += rand() % twice - value;
        child->valueA = rand() % 32 + 16;
        directionX = child->x - livewireSourceX;
        directionY = child->y - livewireSourceY;
        sideZ = child->z - livewireSourceZ;
        theI = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
        value = PsxSquareRoot0(theI) / 3;
        child->x += value * directionX >> 12;
        child->y += value * directionY >> 12;
        child->z += value * sideZ >> 12;
        child->valueD = 8;
        child->stepD = rand() % 420 * 2 + 480;
        directionX = -child->y - child->z;
        directionY = child->x - child->z;
        sideZ = child->x + child->y;
        PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
        value = rand() % 0x1000;
        BuildAxisAngleMatrix(value, (PsxMatrix *)turnMatrix, (EffectScratchWork *)axis);
        PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
        child->stepX = directionX;
        child->stepY = directionY;
        child->stepZ = sideZ;
        child->target = rand() % 8 + 10;
        child->stepD = child->stepD / child->target;
    }
    if (curTask->frame >= 42 && curTask->frame <= 60) {
        value = curTask->valueD;
        twice = value * 2;
        curHalfHeight = curTask->stepD;
        largestSize = 0x1ccc;
        for (theI = 0; theI < 2; theI++) {
            spawned = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawLivewireFlashTask)];
            *(Block8 *)((char *)spawned + 4) = *(Block8 *)((char *)curTask + 4);
            spawned->x += rand() % twice - value;
            spawned->y += rand() % (curHalfHeight * 2) - curHalfHeight;
            spawned->z += rand() % twice - value;
            sizeFactor = rand() % 0x1000 + 512;
            spawned->valueD = largestSize * sizeFactor >> 12;
            spawned->valueE = 0;
        }
        value = 32;
        for (theI = 0; theI < 10; theI++) {
            if (livewireTargets & 1 << theI) {
                if (livewireShakes[theI].pushCount & 1) {
                    twice = value;
                } else {
                    twice = -value;
                }
                if (livewireShakes[theI].startSide & 1) {
                    twice = -twice;
                }
                battleActorStates[theI].x = livewireHomePlaces[theI].homeX + twice;
                livewireShakes[theI].pushCount++;
            }
        }
    }
    if (curTask->frame < 8) {
        stageColourBlue = 0;
        stageColourGreen = stageColourBlue;
        stageColourRed = stageColourGreen;
        darkness = curTask->frame * 320;
    } else if (curTask->frame >= 72) {
        darkness = 0xa00 - (curTask->frame - 72) * 320;
    } else {
        darkness = 0xa00;
    }
    if (curTask->frame == 75) {
        for (theI = 0; theI < 10; theI++) {
            if (livewireTargets & 1 << theI) {
                ShowTargetHit(theI);
            }
        }
    }
    if (curTask->frame >= 80) {
        for (theI = 0; theI < 10; theI++) {
            if (livewireTargets & 1 << theI) {
                *(Block8 *)((char *)battleActorStates + theI * 6892 + 358) = *(Block8 *)((char *)livewireHomePlaces + theI * 8);
            }
        }
        darkness = 0;
        curTask->state = 0xffff;
    }
    stageFadeLevel = darkness;
    curTask->frame++;
}

/* WHAT IT DOES: Draws a flash of Livewire at a point near the targets.
 * HOW: The size follows a short table: it swells for three frames and shrinks for two.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004648D0 ff7 DrawLivewireFlashTask */
void DrawLivewireFlashTask(void)
{
    ShownEffectTask *task;
    int flashSize;
    ModelDrawRequest *request;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    flashSize = task->valueD * livewireFlashSizes[task->valueE] >> 12;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), flashSize, -(flashSize >> 4));
    request = (ModelDrawRequest *)livewireModelRequest;
    request->model = GetDrawingOfSet(5, livewireDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 4) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueE++;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the wave that spreads from the attacker during Livewire.
 * HOW: It grows by a step that loses a third each frame. It fades to black over the last four
 *      of its nine frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004649DA ff7 DrawLivewireWaveTask */
void DrawLivewireWaveTask(void)
{
    ShownEffectTask *task;
    ModelDrawRequest *request;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueD, -(task->valueD >> 2));
    request = (ModelDrawRequest *)livewireModelRequest;
    request->model = GetDrawingOfSet(4, livewireDrawings);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame >= 4) {
        request->fade = (task->frame - 4) * 0x400;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 8) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueD += task->stepD;
        task->stepD -= task->stepD / 3;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a thin bent streak of light from the attacker to a point near the
 *      targets.
 * HOW: The streak is one triangle: the attacker's middle, the point, and a second point beside
 *      it. The second point moves away for half of the time and comes back in the other half.
 *      The routine that turns the corners into a packet leaves them in another order, so the
 *      corners 1 and 2 are swapped before the triangle is drawn. Each frame the point moves on
 *      and its direction is turned by a small random angle.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x00464B1D ff7 DrawLivewireStreakTask */
void DrawLivewireStreakTask(void)
{
    int theClipFlags;
    int turnMatrix[8];
    u8 oldBlue;
    MovingEffectTask *task;
    s16 farPoint[2];
    s16 farPointZ;
    int axisXHere;
    int aroundY;
    int aroundZ;
    int spare[2];
    u8 keptPad;
    int turn;
    int distance;
    LivewireTriangle *packetRef;
    s16 thisSavedY;
    int depth;
    u8 mySavedGreen;
    s16 savedX;
    int cue;
    u8 curSavedRed;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    *(Block8 *)farPoint = *(Block8 *)((char *)task + 4);
    distance = task->valueD;
    farPoint[0] += distance * task->stepX >> 12;
    farPoint[1] += distance * task->stepY >> 12;
    farPointZ += distance * task->stepZ >> 12;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    packetRef = (LivewireTriangle *)effectPacketPointer;
    depth = PsxRotAverage3((ScratchCorners *)&livewireSourceX, (TracedPoint *)farPoint, (TracedPoint *)((int)task + 4), (int)&cue, &theClipFlags);
    if (depth > 0) {
        packetRef->colour0 = 0xa0a0a0;
        *(int *)((char *)packetRef + 12) = 0x40404;
        *(int *)((char *)packetRef + 20) = 0x40404;
        packetRef->tag = packetRef->tag & 0xffffff | 0x6000000;
        *(u8 *)((char *)packetRef + 7) = 50;
        savedX = packetRef->x1;
        thisSavedY = packetRef->y1;
        curSavedRed = packetRef->red1;
        mySavedGreen = packetRef->green1;
        oldBlue = packetRef->blue1;
        keptPad = packetRef->spare1;
        packetRef->x1 = packetRef->x2;
        packetRef->y1 = packetRef->y2;
        packetRef->red1 = packetRef->red2;
        packetRef->green1 = packetRef->green2;
        packetRef->blue1 = packetRef->blue2;
        packetRef->spare1 = packetRef->spare2;
        packetRef->x2 = savedX;
        packetRef->y2 = thisSavedY;
        packetRef->red2 = curSavedRed;
        packetRef->green2 = mySavedGreen;
        packetRef->blue2 = oldBlue;
        packetRef->spare2 = keptPad;
        DrawPsxPrimitive((PsxPacket *)packetRef);
        packetRef++;
    }
    effectPacketPointer = (PsxTexturedPacket *)packetRef;
    if (task->frame >= task->target) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->frame < task->target >> 1) {
            task->valueD += task->stepD;
        } else {
            task->valueD -= task->stepD;
        }
        axisXHere = task->x - livewireSourceX;
        aroundY = task->y - livewireSourceY;
        aroundZ = task->z - livewireSourceZ;
        PsxVectorNormal((EffectScratchWork *)&axisXHere, (EffectScratchWork *)&axisXHere);
        distance = task->valueA;
        task->x += distance * task->stepX >> 12;
        task->y += distance * task->stepY >> 12;
        task->z += distance * task->stepZ >> 12;
        turn = rand() % 50 + 24;
        BuildAxisAngleMatrix(turn, (PsxMatrix *)turnMatrix, (EffectScratchWork *)&axisXHere);
        PsxApplyMatrixSV((PsxMatrix *)turnMatrix, (EffectScratchVector *)((int)task + 12), (PointWork *)((int)task + 12));
        task->frame++;
    }
}

/* WHAT IT DOES: Draws a bolt of lightning from the attacker to a point near the targets, always
 *      with its flat side to the camera.
 * HOW: Two turns bring the picture onto the line from the attacker to the point: first about
 *      the upright axis, then up or down. The picture is then turned about the line until it
 *      looks at the camera from the point of the line nearest to it. That point is only right
 *      for a line 4096 long, because the whole line is used where its direction with the length
 *      4096 is needed. Its length is four thirds of the distance over the ground. The first
 *      animation is shown for four frames and the second for five.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x00464E7D ff7 DrawLivewireBoltTask */
void DrawLivewireBoltTask(void)
{
    int ownBaseMatrix[4];
    int myOtherMoveXY[2];
    int otherShiftZ[2];
    ShownEffectTask *thisTask;
    s16 closest[2];
    s16 linePointZ;
    int ownUnused;
    int flatXNow;
    int groundY;
    int flatZ;
    int spareNow;
    int lengthSquaredHeld;
    int angleValue;
    int groundSquared;
    s16 rotation[2];
    s16 angleZ;
    int matrix[8];
    int crossX;
    int thisCrossY;
    int theCrossZ;
    int notUsed;
    int towardX;
    int viewY;
    int theEyeZ;
    int thisUnused;
    int thisLineX;
    int boltY;
    int boltZWord;
    int unused;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    livewireBoltAnimation = GetSecondOfSet(0, livewireDrawings);
    livewireBoltTexture = GetSpriteOfSet(0, livewireDrawings);
    livewireBoltEndAnimation = GetSecondOfSet(1, livewireDrawings);
    livewireBoltEndTexture = GetSpriteOfSet(1, livewireDrawings);
    thisTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    flatXNow = thisTask->x - livewireSourceX;
    groundY = 0;
    flatZ = thisTask->z - livewireSourceZ;
    groundSquared = PsxVectorNormal((EffectScratchWork *)&flatXNow, (EffectScratchWork *)&flatXNow);
    angleValue = AngleBetweenVectors((ScaleWork *)livewireBoltAxis, (ScaleWork *)&flatXNow, (EffectScratchWork *)&thisLineX);
    BuildAxisAngleMatrix(angleValue, (PsxMatrix *)matrix, (EffectScratchWork *)&thisLineX);
    thisLineX = thisTask->x - livewireSourceX;
    boltY = thisTask->y - livewireSourceY;
    boltZWord = thisTask->z - livewireSourceZ;
    lengthSquaredHeld = PsxVectorNormal((EffectScratchWork *)&thisLineX, (EffectScratchWork *)&thisLineX);
    angleValue = AngleBetweenVectors((ScaleWork *)&flatXNow, (ScaleWork *)&thisLineX, (EffectScratchWork *)&towardX);
    BuildAxisAngleMatrix(angleValue, (PsxMatrix *)ownBaseMatrix, (EffectScratchWork *)&towardX);
    PsxMulMatrix2((PsxMatrix *)ownBaseMatrix, (PsxMatrixNode *)matrix);
    crossX = thisTask->x - livewireSourceX;
    thisCrossY = thisTask->y - livewireSourceY;
    theCrossZ = thisTask->z - livewireSourceZ;
    towardX = cameraEyeX - livewireSourceX;
    viewY = cameraEyeY - livewireSourceY;
    theEyeZ = cameraEyeZ - livewireSourceZ;
    angleValue = crossX * towardX + thisCrossY * viewY + theCrossZ * theEyeZ >> 12;
    *(int *)closest = *(int *)&livewireSourceX;
    *(int *)&linePointZ = *(int *)&livewireSourceZ;
    closest[0] += angleValue * thisLineX >> 12;
    closest[1] += angleValue * boltY >> 12;
    linePointZ += angleValue * boltZWord >> 12;
    towardX = cameraEyeX - closest[0];
    viewY = cameraEyeY - closest[1];
    theEyeZ = cameraEyeZ - linePointZ;
    PsxVectorNormal((EffectScratchWork *)&towardX, (EffectScratchWork *)&towardX);
    angleValue = AngleBetweenVectors((ScaleWork *)livewireViewAxis, (ScaleWork *)&towardX, (EffectScratchWork *)&crossX);
    PsxOuterProduct12((ScaleWork *)&thisLineX, (ScaleWork *)&towardX, (EffectScratchWork *)&crossX);
    if (thisCrossY > 0) {
        angleValue = -angleValue;
    }
    rotation[0] = 0x400;
    rotation[1] = 0;
    angleZ = angleValue;
    PsxRotMatrixZYX((ShownEffectTask *)rotation, (PsxMatrixNode *)ownBaseMatrix);
    *(int *)((char *)myOtherMoveXY + 2) = livewireSourceX;
    *(int *)((char *)myOtherMoveXY + 6) = livewireSourceY;
    *(int *)((char *)otherShiftZ + 2) = livewireSourceZ;
    PsxMulMatrix2((PsxMatrix *)matrix, (PsxMatrixNode *)ownBaseMatrix);
    angleValue = (PsxSquareRoot0(groundSquared) << 12) / 0x800;
    curScaleY = angleValue + angleValue / 3;
    scaleZ = thisTask->valueD;
    scaleX = scaleZ;
    PsxScaleMatrix((PsxMatrix *)ownBaseMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)ownBaseMatrix, (PsxMatrixNode *)ownBaseMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)ownBaseMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)ownBaseMatrix);
    if (thisTask->frame < 4) {
        livewireBoltFrame = thisTask->frame;
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&livewireBoltAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    } else {
        livewireBoltEndFrame = thisTask->frame - 4;
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&livewireBoltEndAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    }
    if (thisTask->frame >= 8) {
        thisTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Starts sparks on the attacker's body during Livewire.
 * HOW: First it notes again where the attacker's middle is. Then it starts the given number of
 *      small bolts within the body's radius, half of them mirrored, and half that number of
 *      round flashes a little further out. The sizes follow the radius and a random factor.
 * Entry: a value that is not used; how many bolts.
 * Exit: nothing; the tasks run. */
/* @implements 0x00465342 ff7 StartLivewireSparks */
void StartLivewireSparks(int owner, int count)
{
    MovingEffectTask *newTask;
    int curUnused;
    int sizeFactor;
    int span;
    int reachHere;
    int i;
    int smallSize;
    int lightSize;

    GetActorBonePosition(livewireAttacker, battleActorStates[livewireAttacker].centerPart, (PointWork *)&livewireSourceX);
    livewireSourceRadius = battleActorStates[livewireAttacker].bodyRadius;
    reachHere = livewireSourceRadius;
    smallSize = (reachHere << 12) / 430;
    lightSize = (reachHere << 12) / 350;
    span = reachHere * 2;
    for (i = 0; i < count; i++) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLivewireSparkTask)];
        *(Block8 *)((char *)newTask + 4) = *(Block8 *)&livewireSourceX;
        newTask->x += rand() % span - reachHere;
        newTask->y += rand() % span - reachHere;
        newTask->z += rand() % span - reachHere;
        newTask->stepX = rand() % 2 * 0x800;
        sizeFactor = rand() % 0xe00 + 0x500;
        newTask->valueD = smallSize * sizeFactor >> 12;
        newTask->stepD = rand() % 64 + 80;
    }
    reachHere += 144;
    span = reachHere * 2;
    for (i = 0; i < count >> 1; i++) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawLivewireGlowTask)];
        *(Block8 *)((char *)newTask + 4) = *(Block8 *)&livewireSourceX;
        newTask->x += rand() % span - reachHere;
        newTask->y += rand() % span - reachHere;
        newTask->z += rand() % span - reachHere;
        sizeFactor = rand() % 0xc00 + 0x500;
        newTask->valueD = lightSize * sizeFactor >> 12;
        newTask->stepD = rand() % 80 + 64;
    }
}

/* WHAT IT DOES: Draws a small bolt on the attacker's body during Livewire.
 * HOW: The picture faces the camera and is mirrored when the task says half a turn. It runs for
 *      four frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x004655C5 ff7 DrawLivewireSparkTask */
void DrawLivewireSparkTask(void)
{
    int turnMatrix[8];
    CircleEffectTask *curTask;
    s16 turns[2];
    s16 angleZ;
    int widthX;
    int heightY;
    int scaleZNow;
    int unused;

    livewireSparkAnimation = GetSecondOfSet(2, livewireDrawings);
    livewireSparkTexture = GetSpriteOfSet(2, livewireDrawings);
    curTask = (CircleEffectTask *)&effectTasks[currentEffectTask];
    livewireSparkFrame = curTask->frame;
    livewireSparkBlue = curTask->brightness;
    livewireSparkGreen = livewireSparkBlue;
    livewireSparkRed = livewireSparkGreen;
    turns[0] = 0;
    turns[1] = curTask->centerZ;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turns, (PsxTurnMatrix *)turnMatrix);
    scaleZNow = curTask->size;
    heightY = scaleZNow;
    widthX = heightY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&widthX);
    PlaceBillboard((EffectScratchVector *)((int)curTask + 4), -(curTask->size >> 1), (PsxMatrix *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&livewireSparkAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (curTask->frame >= 3) {
        curTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        curTask->frame++;
    }
}

/* WHAT IT DOES: Draws a round flash of light near the attacker's body during Livewire.
 * HOW: The picture faces the camera and runs for eight frames.
 * Entry: none; reads the running task (currentEffectTask).
 * Exit: nothing; the task ends itself after its last frame. */
/* @implements 0x0046571A ff7 DrawLivewireGlowTask */
void DrawLivewireGlowTask(void)
{
    FadeEffectTask *task;

    task = (FadeEffectTask *)&effectTasks[currentEffectTask];
    livewireGlowAnimation = GetSecondOfSet(3, livewireDrawings);
    livewireGlowTexture = GetSpriteOfSet(3, livewireDrawings);
    livewireGlowFrame = task->frame;
    livewireGlowBlue = task->brightness;
    livewireGlowGreen = livewireGlowBlue;
    livewireGlowRed = livewireGlowGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->size, -(task->size >> 2));
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&livewireGlowAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 7) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}
