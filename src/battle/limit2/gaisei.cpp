#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of Landscaper into the battle's drawings, unless
 *      they are there already.
 * HOW: Fills a load request with the attack's own folder and hands it over with the table of
 *      file names and the place that keeps the finished set. Does nothing while the battle has
 *      no resources.
 * Entry: none; reads the battle's resources.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00494350 ff7 LoadLandscaperDrawings */
void LoadLandscaperDrawings(void)
{
    int setSize;
    int pathText[50];
    int owner;
    int requestRoom[3];
    TextureSetOptions *request;
    void *fileTable;

    if (battleResources && !landscaperDrawings) {
        setSize = 5;
        fileTable = landscaperFiles;
        owner = battleResources->drawingPool;
        request = (TextureSetOptions *)requestRoom;
        InitDrawingSetRequest(request);
        request->keepKind = 0;
        request->folder = MakeBattleDataPath("LIMIT2/GAISEI", pathText);
        LoadDrawingSet((void *)setSize, fileTable, request, (int *)&landscaperDrawings, (void *)owner);
    }
}

/* WHAT IT DOES: Starts the effect of Landscaper, the limit break in which the ground under the
 *      enemies rises and breaks up.
 * HOW: Copies the untouched ground model (2364 bytes) over the one that is bent, sets the flash
 *      to 128, loads the drawings and starts the tasks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: 0. */
/* @implements 0x004943E0 ff7 StartLandscaper */
int StartLandscaper(int targetMask, int actor)
{
    *(Block2364 *)&landscaperModel = *(Block2364 *)landscaperFlatModel;
    landscaperFlash = 128;
    LoadLandscaperDrawings();
    StartLandscaperTasks(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the task that runs Landscaper and works out where everything stands.
 * HOW: The task starts at the middle of the attacker's body. The ground rises at the middle of
 *      the targets, but with x always 0. Then the points of the ground under each actor are
 *      found, and the pieces are given their speeds.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0049441A ff7 StartLandscaperTasks */
void StartLandscaperTasks(int targetMask, int actor)
{
    EffectTask *task;

    landscaperTargets = targetMask;
    task = &effectTasks[StartEffectTask((int)RunLandscaper)];
    task->otherActor = actor;
    GetActorBonePosition(actor, battleActorStates[actor].centerPart, (PointWork *)((int)task + 4));
    GetTargetsCentre(targetMask, (PointWork *)&landscaperCentreX);
    landscaperCentreX = 0;
    landscaperGroundX = landscaperCentreX;
    landscaperGroundY = landscaperCentreY;
    landscaperGroundZ = landscaperCentreZ;
    FindLandscaperGroundPoints();
    ClearLandscaperPieces();
}

/* WHAT IT DOES: Notes the places of the ten actors and finds the point of the ground model
 *      nearest to each one.
 * HOW: Tries every point of the model and keeps the one with the smallest distance, measured
 *      flat, from the actor's place seen from the middle of the ground. The length word of the
 *      model divided by 8 is the number of points.
 * Entry: none; reads the actors and the ground model.
 * Exit: nothing; the places and the point numbers are set. */
/* @implements 0x004944C1 ff7 FindLandscaperGroundPoints */
void FindLandscaperGroundPoints(void)
{
    int ownUnused;
    int theOffsetX;
    int actorY;
    int myOffsetZ;
    int unusedHeld;
    u32 shortest;
    int pointX;
    int theGapY;
    int myGapZ;
    int curUnused;
    s16 pointIndex;
    s16 thisSlot;
    PsxShortVector *groundPoint;
    int gapSquareX;
    int thisUnused;
    int gapSquareZ;
    int unused;
    s16 pointCount;
    int myPoints;
    s16 nearestPointHere;

    pointCount = landscaperModel / 8;
    myPoints = (int)landscaperPoints;
    for (thisSlot = 0; thisSlot < 10; thisSlot++) {
        landscaperActorPlaces[thisSlot].x = battleActorStates[thisSlot].x;
        landscaperActorPlaces[thisSlot].y = battleActorStates[thisSlot].y;
        landscaperActorPlaces[thisSlot].z = battleActorStates[thisSlot].z;
        theOffsetX = battleActorStates[thisSlot].x;
        actorY = battleActorStates[thisSlot].y;
        myOffsetZ = battleActorStates[thisSlot].z;
        theOffsetX -= landscaperCentreX;
        actorY = 0;
        myOffsetZ -= landscaperCentreZ;
        shortest = -1;
        nearestPointHere = 0;
        for (pointIndex = 0; pointIndex < pointCount; pointIndex++) {
            groundPoint = (PsxShortVector *)(myPoints + pointIndex * 4 * 2);
            pointX = groundPoint->x;
            theGapY = groundPoint->y;
            myGapZ = groundPoint->z;
            pointX -= theOffsetX;
            myGapZ -= myOffsetZ;
            gapSquareX = pointX * pointX;
            gapSquareZ = myGapZ * myGapZ;
            if (shortest > gapSquareX + gapSquareZ) {
                shortest = gapSquareX + gapSquareZ;
                nearestPointHere = pointIndex;
            }
        }
        landscaperActorPoints[thisSlot] = nearestPointHere;
    }
}

/* WHAT IT DOES: Puts the 112 pieces of the ground in their places and gives each one a chance
 *      speed.
 * HOW: The movement so far is set to 0; the speed is a random point at a distance from the
 *      middle.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x00494675 ff7 ClearLandscaperPieces */
void ClearLandscaperPieces(void)
{
    s16 index;
    int unused[2];

    for (index = 0; index < 112; index++) {
        landscaperPieceMoves[index].movedZ = 0;
        landscaperPieceMoves[index].movedY = 0;
        landscaperPieceMoves[index].movedX = 0;
        RandomPointOnSphere(-200, 100, (PointWork *)((int)&landscaperPieceSpeeds[0].speedX + index * 8));
    }
}

/* WHAT IT DOES: Task that runs Landscaper from the blow on the ground to the end.
 * HOW: Frame 32: a shot goes from the attacker to the targets and the camera shakes. Frame 42:
 *      a ring and a burst at the targets, a white flash and a longer shake. Frame 56: the stage
 *      is copied into two textures for the ground, 128 pixels square, or 256 in the high screen
 *      mode. Frame 57: the ground starts to rise. Frame 112: the textures are freed and the
 *      task ends. The block under if (0) never runs; it would slide the copied texture over the
 *      screen as a rectangle.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x004946E3 ff7 RunLandscaper */
void RunLandscaper(void)
{
    int testHeight;
    int rectDepth;
    int testY;
    int testX;
    int testV;
    int testU;
    int testColour;
    int testWidthHeld;
    int curSpare[9];
    MovingEffectTask *oneStarted;
    int thisUnused[3];
    EffectTask *oneEffect;
    int unused[2];

    oneEffect = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (0) {
        testX = landscaperTestStep % 512;
        landscaperTestStep++;
        testY = 100;
        testWidthHeld = 256;
        testHeight = 256;
        testU = 0;
        testV = 0;
        rectDepth = 0;
        testColour = -1;
        if (GetEffectTexture(landscaperGroundTexture)) {
            AddFlatTexturedRect(testX, testY, testWidthHeld, testHeight, testU, testV, rectDepth, 0x3f800000, testColour, 0, GetEffectTexture(landscaperGroundTexture));
        }
    }
    if (oneEffect->frame == 32) {
        oneStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateLandscaperShot)];
        oneStarted->x = oneEffect->x;
        oneStarted->y = oneEffect->y;
        oneStarted->z = oneEffect->z;
        oneStarted->stepX = (landscaperCentreX - oneEffect->x) / 10;
        oneStarted->stepY = (landscaperCentreY - oneEffect->y) / 10;
        oneStarted->stepZ = (landscaperCentreZ - oneEffect->z) / 10;
        PlayBattleSoundAtActor(373, oneEffect->otherActor, 64);
        StartEffectTask((int)ShakeForLandscaperBlow);
    }
    if (oneEffect->frame == 42) {
        oneStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateLandscaperRing)];
        oneStarted->x = landscaperCentreX;
        oneStarted->y = landscaperCentreY;
        oneStarted->z = landscaperCentreZ;
        oneStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateLandscaperBlast)];
        oneStarted->x = landscaperCentreX;
        oneStarted->y = landscaperCentreY;
        oneStarted->z = landscaperCentreZ;
        StartEffectTask((int)ShakeForLandscaperBlast);
        PlayBattleSoundAtActor(250, -1, 64);
    }
    if (oneEffect->frame == 56) {
        if (battleResolutionMode != 2) {
            landscaperCopyLeft = battleViewX;
            landscaperCopyTop = battleViewY;
            landscaperCopyHeight = 128;
            landscaperCopyWidth = landscaperCopyHeight;
        } else {
            landscaperCopyLeft = battleViewX;
            landscaperCopyTop = battleViewY;
            landscaperCopyHeight = 256;
            landscaperCopyWidth = landscaperCopyHeight;
        }
        CopyStageForLandscaper((LandscaperView *)landscaperCopyView, (PsxShortVector *)&landscaperCopyLeft);
    }
    if (oneEffect->frame == 57) {
        oneStarted = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateLandscaperGround)];
        oneStarted->x = landscaperCentreX;
        oneStarted->y = landscaperCentreY;
        oneStarted->z = landscaperCentreZ;
        PlayBattleSoundAtActor(428, -1, 64);
    }
    oneEffect->frame++;
    if (oneEffect->frame == 112) {
        oneEffect->state = 0xffff;
        if (landscaperGroundTexture >= 0) {
            ReleaseEffectTexture(landscaperGroundTexture);
            landscaperGroundTexture = -1;
        }
        if (landscaperPieceTexture >= 0) {
            ReleaseEffectTexture(landscaperPieceTexture);
            landscaperPieceTexture = -1;
        }
    }
}

/* WHAT IT DOES: Asks for two textures with the ground of the stage as seen from above, to be
 *      put on the rising ground.
 * HOW: Makes a matrix that looks down on the place of the ground model, with the width at three
 *      quarters, and asks for part 1 of the stage to be drawn with it twice, once for each keep
 *      kind. When no texture place is free, that copy is left out.
 * Entry: the distance of the view and the rectangle that is copied.
 * Exit: nothing; the numbers of the two textures are set. */
/* @implements 0x00494AA5 ff7 CopyStageForLandscaper */
void CopyStageForLandscaper(LandscaperView *view, PsxShortVector *area)
{
    int oneStage;
    PictureCopyRequest *ownCopyRequest;
    int thisViewMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int unused[3];

    PsxRotMatrix((EffectScratchVector *)landscaperViewTurn, (PsxTurnMatrix *)thisViewMatrix);
    PsxScaleMatrix((PsxMatrix *)thisViewMatrix, (ScaleWork *)landscaperViewScale);
    *(int *)((char *)shiftXY + 2) = landscaperGroundX;
    *(int *)((char *)shiftXY + 6) = landscaperGroundZ;
    *(int *)((char *)shiftDepth + 2) = view->distance;
    PsxSetRotMatrix((PsxTurnMatrix *)thisViewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)thisViewMatrix);
    if (battleResources && *(int *)battleResources) {
        oneStage = *(int *)battleResources;
        ownCopyRequest = TakeEffectTexture();
        if (ownCopyRequest) {
            ownCopyRequest->source = 1;
            ownCopyRequest->model = GetStagePart(1, oneStage);
            PsxMatrixToTransposedFloat((PsxTurnMatrix *)thisViewMatrix, (Matrix4 *)((int)ownCopyRequest + 136));
            ownCopyRequest->colourKeyOn = 1;
            ownCopyRequest->textureKind = 4;
            ownCopyRequest->blendKind = 4;
            ownCopyRequest->left = area->x;
            ownCopyRequest->top = area->y;
            ownCopyRequest->width = area->z;
            ownCopyRequest->height = area->height;
            ownCopyRequest->stepX = 1;
            ownCopyRequest->stepY = 1;
            landscaperGroundTexture = ownCopyRequest->slot;
        }
        ownCopyRequest = TakeEffectTexture();
        if (ownCopyRequest) {
            ownCopyRequest->source = 1;
            ownCopyRequest->model = GetStagePart(1, oneStage);
            PsxMatrixToTransposedFloat((PsxTurnMatrix *)thisViewMatrix, (Matrix4 *)((int)ownCopyRequest + 136));
            ownCopyRequest->colourKeyOn = 1;
            ownCopyRequest->textureKind = 4;
            ownCopyRequest->blendKind = 1;
            ownCopyRequest->left = area->x;
            ownCopyRequest->top = area->y;
            ownCopyRequest->width = area->z;
            ownCopyRequest->height = area->height;
            ownCopyRequest->stepX = 1;
            ownCopyRequest->stepY = 1;
            landscaperPieceTexture = ownCopyRequest->slot;
        }
    }
}

/* WHAT IT DOES: Task of the shot of Landscaper that runs from the attacker to the targets in 10
 *      frames.
 * HOW: On every frame it leaves two bursts and one piece of rock behind. The rock gets a chance
 *      direction and a throw upwards.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00494CD2 ff7 UpdateLandscaperShot */
void UpdateLandscaperShot(void)
{
    MovingEffectTask *child;
    s16 i;
    s16 angle;
    MovingEffectTask *shot;

    shot = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        shot->x += shot->stepX;
        shot->y += shot->stepY;
        shot->z += shot->stepZ;
        for (i = 0; i < 2; i++) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateLandscaperBurst)];
            child->x = shot->x;
            child->y = shot->y;
            child->z = shot->z;
            child->stepY = 0;
            child->stepD = i;
        }
        child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)UpdateLandscaperRock)];
        child->x = shot->x;
        child->z = shot->z;
        child->y = 0;
        angle = rand() % 0x1000;
        child->stepX = PsxCos(angle) * 100 >> 12;
        child->stepZ = PsxSin(angle) * 100 >> 12;
        child->stepY = -rand() % 200 - 100;
        child->stepD = rand() % 3;
        shot->frame++;
        if (shot->frame == 10) {
            shot->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of a small rock of Landscaper that flies up, bounces on the ground and
 *      spins as it goes.
 * HOW: The picture faces the camera at half size. It falls with 20 per frame and turns back
 *      upwards at the ground without losing speed. From frame 22 it fades with a blended
 *      packet; the task ends at 30.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00494E96 ff7 UpdateLandscaperRock */
void UpdateLandscaperRock(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int spinMatrix[8];
    s16 curBrightness;
    s16 matrix;
    s16 theMatrixRow1[2];
    s16 scaleYYKept;
    s16 scaleRow2;
    s16 scaleZZ[8];
    s16 column;
    int projection;
    MovingEffectTask *oneTask;

    oneTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    landscaperRockSprite = GetSecondOfSet(4, landscaperDrawings);
    landscaperRockTexture = GetSpriteOfSet(4, landscaperDrawings);
    for (column = 0; column < 3; column++) {
        *(s16 *)((char *)&scaleRow2 + column * 2) = 0;
        theMatrixRow1[column + 1] = 0;
        *(s16 *)((char *)&matrix + column * 2) = 0;
    }
    curBrightness = oneTask->frame < 22 ? 8 : 30 - oneTask->frame;
    ownTurn[1] = 0;
    ownTurn[0] = ownTurn[1];
    myTurnZ = oneTask->stepC;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)oneTask + 4), (EffectScratchWork *)((char *)scaleZZ + 2), &projection);
    scaleZZ[0] = 0x800;
    scaleYYKept = scaleZZ[0];
    matrix = scaleYYKept;
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)spinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&matrix, (PsxMatrix *)spinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    landscaperRockFrame = oneTask->stepD;
    landscaperRockCode = curBrightness - 8 ? 46 : 44;
    landscaperRockBlue = curBrightness * 16;
    landscaperRockGreen = landscaperRockBlue;
    landscaperRockRed = landscaperRockGreen;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&landscaperRockSprite, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else {
        oneTask->x += oneTask->stepX;
        oneTask->y += oneTask->stepY;
        oneTask->z += oneTask->stepZ;
        if (oneTask->y > 0) {
            oneTask->y = 0;
            oneTask->stepY *= -1;
        }
        oneTask->stepY += 20;
        oneTask->stepC += 512;
        oneTask->frame++;
        if (oneTask->frame == 30) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of a burst or a puff of smoke of Landscaper that plays its pictures once.
 * HOW: The picture number of the task chooses between the burst and the smoke. It moves up or
 *      down by its step each frame and ends with the last picture.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00495110 ff7 UpdateLandscaperBurst */
void UpdateLandscaperBurst(void)
{
    int burstPicture;
    int smokePicture;
    EffectTask *theTask;

    theTask = &effectTasks[currentEffectTask];
    burstPicture = 2;
    smokePicture = 3;
    PlaceScaledBillboard((EffectScratchVector *)((int)theTask + 4), 0x2000, 0);
    landscaperBurstSprite = GetSecondOfSet(*(int *)((char *)&burstPicture + theTask->pictureIndex * 4), landscaperDrawings);
    landscaperBurstTexture = GetSpriteOfSet(*(int *)((char *)&burstPicture + theTask->pictureIndex * 4), landscaperDrawings);
    landscaperBurstFrame = theTask->frame;
    landscaperPacket = DrawEffectSpriteFrame((SpriteFrameRequest *)&landscaperBurstSprite, battleOrderingTable + 112, 12, landscaperPacket);
    if (!battlePaused) {
        theTask->y += theTask->stepY;
        if (landscaperBurstSprite) {
            theTask->frame++;
            if (theTask->frame >= landscaperBurstSprite->kind->frameCount) {
                theTask->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Task of the ring that spreads from the blow of Landscaper.
 * HOW: For 15 frames the model grows by about a quarter of its size a frame while it fades to
 *      black.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00495218 ff7 UpdateLandscaperRing */
void UpdateLandscaperRing(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int curUnused;
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    landscaperRingRequest = GetDrawingOfSet(1, landscaperDrawings);
    PsxRotMatrix((EffectScratchVector *)landscaperRingTurn, (PsxTurnMatrix *)turnMatrix);
    scaleZ = task->frame * 1000;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    landscaperRingFade = task->frame * 256;
    landscaperPacket = DrawEffectModel((ModelDrawRequest *)&landscaperRingRequest, battleOrderingTable + 112, 12, landscaperPacket);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of the blast at the blow of Landscaper.
 * HOW: For 15 frames the model shrinks from four times its size while it fades to black.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00495349 ff7 UpdateLandscaperBlast */
void UpdateLandscaperBlast(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int curUnused;
    EffectTask *task;
    int viewMatrix[8];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = &effectTasks[currentEffectTask];
    landscaperBlastRequest = GetDrawingOfSet(0, landscaperDrawings);
    PsxRotMatrix((EffectScratchVector *)landscaperBlastTurn, (PsxTurnMatrix *)turnMatrix);
    scaleZ = 0x4000 - task->frame * 1000;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    landscaperBlastFade = task->frame * 256;
    landscaperPacket = DrawEffectModel((ModelDrawRequest *)&landscaperBlastRequest, battleOrderingTable + 112, 12, landscaperPacket);
    if (battlePaused) {
    } else {
        task->frame++;
        if (task->frame == 15) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task of the ground of Landscaper: it bends from its flat shape to the raised
 *      one with dust on it, then flies to pieces.
 * HOW: For 30 frames each point is mixed from its start and its end place, three dust tasks
 *      start at random points, and each of the ten units takes the height of its point. From
 *      frame 30 the ground is drawn by another function that turns every face, the pieces move
 *      and the brightness goes down, and frame 30 starts a falling task for each unit. The slot
 *      is freed at 50. Each empty if (0) is a test the compiler left out: no code of it is
 *      left, only a gap in the order the registers are used.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00495480 ff7 UpdateLandscaperGround */
void UpdateLandscaperGround(void)
{
    int ownUnused;
    int spinMatrix[9];
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    EffectTask *child;
    s16 ownIndex;
    EffectTask *task;
    int theSpare;
    int viewMatrix[8];
    int flatPoints;
    int unused;
    s16 pointCount;
    PsxShortVector *bentPoint;
    int myPoints;
    PsxShortVector *ownRaisedPoint;
    int raisedPointsWord;
    PsxShortVector *ownFlatPoint;

    task = &effectTasks[currentEffectTask];
    PsxRotMatrix((EffectScratchVector *)landscaperGroundTurn, (PsxTurnMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)landscaperGroundScale);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    if (task->frame < 30) {
        PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(landscaperGroundTexture));
        SetPrimitiveSprite(9, 1, (int)GetEffectTexture(landscaperGroundTexture));
        SetPrimitiveSprite(11, 4, 0);
        SetPrimitiveSprite(11, 1, 0);
        landscaperPacket = (PsxTexturedPacket *)DrawLandscaperGround((LandscaperMeshRequest *)landscaperGroundRequest, battleOrderingTable + 112, 12, (int)landscaperPacket);
    } else {
        landscaperGroundOptions = 40;
        landscaperGroundBrightness = (50 - task->frame) * 16;
        PsxRotMatrixYXZ((EffectScratchVector *)landscaperGroundTurn, (PsxMatrix *)spinMatrix);
        PsxRotMatrixX((task->frame - 30) * 400, (PsxMatrix *)spinMatrix);
        PsxRotMatrixZ((task->frame - 30) * 200, (PsxMatrix *)spinMatrix);
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(landscaperPieceTexture));
        SetPrimitiveSprite(9, 1, (int)GetEffectTexture(landscaperPieceTexture));
        SetPrimitiveSprite(11, 4, 0);
        SetPrimitiveSprite(11, 1, 0);
        landscaperPacket = (PsxTexturedPacket *)DrawLandscaperPieces((LandscaperMeshRequest *)landscaperGroundRequest, battleOrderingTable + 112, 12, (int)landscaperPacket, (LandscaperPieceMove *)&landscaperPieceMoves[0].movedX, (PsxMatrix *)viewMatrix, (PsxMatrix *)spinMatrix);
    }
    if (battlePaused) {
        return;
    }
    if (task->frame < 30) {
        flatPoints = (int)landscaperFlatPoints;
        raisedPointsWord = (int)landscaperRaisedPoints;
        myPoints = (int)landscaperPoints;
        pointCount = landscaperModel / 8;
        for (ownIndex = 0; ownIndex < pointCount; ownIndex++) {
            ownFlatPoint = (PsxShortVector *)(ownIndex * 4 * 2 + flatPoints);
            ownRaisedPoint = (PsxShortVector *)(ownIndex * 4 * 2 + raisedPointsWord);
            bentPoint = (PsxShortVector *)(ownIndex * 4 * 2 + myPoints);
            bentPoint->x = ownFlatPoint->x + (ownRaisedPoint->x - ownFlatPoint->x) * task->frame / 30;
            bentPoint->y = ownFlatPoint->y + (ownRaisedPoint->y - ownFlatPoint->y) * task->frame / 30;
            bentPoint->z = ownFlatPoint->z + (ownRaisedPoint->z - ownFlatPoint->z) * task->frame / 30;
        }
        for (ownIndex = 0; ownIndex < 3; ownIndex++) {
            child = &effectTasks[StartEffectTask((int)UpdateLandscaperBurst)];
            bentPoint = (PsxShortVector *)(rand() % pointCount * 4 * 2 + myPoints);
            child->x = bentPoint->x + landscaperCentreX;
            child->y = bentPoint->y + landscaperCentreY + (-400);
            child->z = bentPoint->z + landscaperCentreZ;
            child->pictureIndex = 1;
            child->stepY = 0xff9c;
        }
        for (ownIndex = 0; ownIndex < 10; ownIndex++) {
            bentPoint = (PsxShortVector *)(landscaperActorPoints[ownIndex] * 4 * 2 + myPoints);
            if (0) {
                /* left out by the compiler */
            }
            battleActorStates[ownIndex].y = bentPoint->y;
        }
    } else {
        MoveLandscaperPieces();
    }
    if (task->frame == 30) {
        for (ownIndex = 0; ownIndex < 10; ownIndex++) {
            child = &effectTasks[StartEffectTask((int)DropActorFromLandscaper)];
            child->stepY = 0xffd8;
            child->target = ownIndex;
        }
        PlayBattleSoundAtActor(338, -1, 64);
    }
    task->frame++;
    if (task->frame == 50) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the ground of Landscaper in pieces: every triangle turns about its own
 *      middle and has moved by its own amount.
 * HOW: The model holds textured triangles and then triangles with three colours. For each one
 *      the middle is taken off the corners, the common turn gets the middle plus the movement
 *      of the piece as its shift, and the result goes through the camera matrix. In low screen
 *      modes the texture places are halved. Faces that cannot be projected are not drawn. The
 *      depth table and the depth shift are not used.
 * Entry: the request with the model, the options and the brightness; the depth table, the depth
 *        shift and the packet, none of them used; the movements of the pieces; the camera
 *        matrix; the turn of all pieces.
 * Exit: the packet that was used. */
/* @implements 0x0049596C ff7 DrawLandscaperPieces */
PsxTexturedQuad *DrawLandscaperPieces(LandscaperMeshRequest *request, int depthTable, int depthShiftBits, int packetPlace, LandscaperPieceMove *pieceMoves, PsxMatrix *cameraTurn, PsxMatrix *pieceTurn)
{
    int oneDepth;
    PsxTurnMatrix *curPieceMatrix;
    int unusedHeld;
    PsxTexturedQuad *packet;
    int index;
    ScratchCorners *theCorners;
    LandscaperPieceFace *myFace;
    s16 shade;
    int projectionFlags[2];
    PsxTexturedQuad *plainPacketLocal;
    int spare;
    int count;
    PsxShortVector *corner2;
    int pointData;
    s16 thePageBits;
    PsxShortVector *pointBKept;
    int unusedNow;
    PsxShortVector *corner0;

    theCorners = GetScratchpad(192);
    curPieceMatrix = (PsxTurnMatrix *)((int)theCorners + 40);
    pointData = (int)request->model + 4;
    myFace = (LandscaperPieceFace *)(pointData + *request->model);
    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = myFace->corner0;
    *(int *)&myFace += 2;
    thePageBits = myFace->corner0 & 0x19f | request->texturePage;
    *(int *)&myFace += 2;
    corner0 = (PsxShortVector *)(pointData + myFace->corner0);
    pointBKept = (PsxShortVector *)(pointData + myFace->corner1);
    corner2 = (PsxShortVector *)(pointData + myFace->corner2);
    for (index = 0; index < count; index++) {
        theCorners->centerX = (corner0->x + pointBKept->x + corner2->x) / 3;
        theCorners->centerY = (corner0->y + pointBKept->y + corner2->y) / 3;
        theCorners->centerZ = (corner0->z + pointBKept->z + corner2->z) / 3;
        theCorners->corner0X = corner0->x - theCorners->centerX;
        theCorners->corner0Y = corner0->y - theCorners->centerY;
        theCorners->corner0Z = corner0->z - theCorners->centerZ;
        theCorners->corner1X = pointBKept->x - theCorners->centerX;
        theCorners->corner1Y = pointBKept->y - theCorners->centerY;
        theCorners->corner1Z = pointBKept->z - theCorners->centerZ;
        theCorners->corner2X = corner2->x - theCorners->centerX;
        theCorners->corner2Y = corner2->y - theCorners->centerY;
        theCorners->corner2Z = corner2->z - theCorners->centerZ;
        pieceTurn->transX = theCorners->centerX + pieceMoves->movedX;
        pieceTurn->transY = theCorners->centerY + pieceMoves->movedY;
        pieceTurn->transZ = theCorners->centerZ + pieceMoves->movedZ;
        pieceMoves++;
        PsxCompMatrix(cameraTurn, (char *)pieceTurn, (PsxMatrixNode *)curPieceMatrix);
        PsxSetRotMatrix(curPieceMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)curPieceMatrix);
        UpdateGteMatrices();
        GteLoadVertices(theCorners, (TracedPoint *)((int)theCorners + 8), (TracedPoint *)((int)theCorners + 16));
        GteTransformTriangle();
        corner0 = (PsxShortVector *)(pointData + myFace->nextTexturedCorner0);
        pointBKept = (PsxShortVector *)(pointData + myFace->nextTexturedCorner1);
        corner2 = (PsxShortVector *)(pointData + myFace->nextCornerA);
        GteStoreFlag(projectionFlags);
        if (!(projectionFlags[0] & 0x60000)) {
            packet->tag = 0x7000000;
            GteStoreAverageDepth(&oneDepth);
            *(int *)((char *)packet + 12) = myFace->uv0;
            *(s16 *)((char *)packet + 20) = myFace->uv1;
            *(s16 *)((char *)packet + 28) = myFace->uv2;
            packet->texturePage = thePageBits;
            if (battleResolutionMode != 2) {
                packet->u0 >>= 1;
                packet->v0 >>= 1;
                packet->u1 >>= 1;
                packet->v1 >>= 1;
                packet->u2 >>= 1;
                packet->v2 >>= 1;
            }
            if (request->options & 0x80) {
                shade = myFace->shade & 0xff;
                packet->colour = shade << 16 | 0x24000000 | shade * 256 | shade;
            } else {
                shade = request->brightness;
                packet->colour = shade << 16 | 0x24000000 | shade * 256 | shade;
            }
            *(u8 *)((char *)packet + 7) |= request->options & 8 ? 2 : 0;
            DrawPsxPrimitive((PsxPacket *)packet);
        }
        *(int *)&myFace += 16;
    }
    *(int *)&myFace += 4;
    count = myFace->corner0;
    *(int *)&myFace += 4;
    plainPacketLocal = packet;
    corner0 = (PsxShortVector *)(pointData + myFace->corner0);
    pointBKept = (PsxShortVector *)(pointData + myFace->corner1);
    corner2 = (PsxShortVector *)(pointData + myFace->corner2);
    for (index = 0; index < count; index++) {
        theCorners->centerX = (corner0->x + pointBKept->x + corner2->x) / 3;
        theCorners->centerY = (corner0->y + pointBKept->y + corner2->y) / 3;
        theCorners->centerZ = (corner0->z + pointBKept->z + corner2->z) / 3;
        theCorners->corner0X = corner0->x - theCorners->centerX;
        theCorners->corner0Y = corner0->y - theCorners->centerY;
        theCorners->corner0Z = corner0->z - theCorners->centerZ;
        theCorners->corner1X = pointBKept->x - theCorners->centerX;
        theCorners->corner1Y = pointBKept->y - theCorners->centerY;
        theCorners->corner1Z = pointBKept->z - theCorners->centerZ;
        theCorners->corner2X = corner2->x - theCorners->centerX;
        theCorners->corner2Y = corner2->y - theCorners->centerY;
        theCorners->corner2Z = corner2->z - theCorners->centerZ;
        pieceTurn->transX = theCorners->centerX + pieceMoves->movedX;
        pieceTurn->transY = theCorners->centerY + pieceMoves->movedY;
        pieceTurn->transZ = theCorners->centerZ + pieceMoves->movedZ;
        pieceMoves++;
        PsxCompMatrix(cameraTurn, (char *)pieceTurn, (PsxMatrixNode *)curPieceMatrix);
        PsxSetRotMatrix(curPieceMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)curPieceMatrix);
        UpdateGteMatrices();
        GteLoadVertices(theCorners, (TracedPoint *)((int)theCorners + 8), (TracedPoint *)((int)theCorners + 16));
        GteTransformTriangle();
        corner0 = (PsxShortVector *)(pointData + myFace->nextCornerA);
        pointBKept = (PsxShortVector *)(pointData + myFace->nextCornerB);
        corner2 = (PsxShortVector *)(pointData + myFace->nextCornerC);
        GteStoreFlag(projectionFlags);
        if (!(projectionFlags[0] & 0x60000)) {
            plainPacketLocal->tag = 0x6000000;
            GteStoreAverageDepth(&oneDepth);
            PsxDpqColour3((ColourBytes *)((int)myFace + 8), (ColourBytes *)((int)myFace + 12), (ColourBytes *)((int)myFace + 16), request->brightness, (ColourBytes *)((int)plainPacketLocal + 4), (ColourBytes *)((int)plainPacketLocal + 12), (ColourBytes *)((int)plainPacketLocal + 20));
            *(u8 *)((char *)plainPacketLocal + 7) = request->options & 8 ? 50 : 48;
            DrawPsxPrimitive((PsxPacket *)plainPacketLocal);
        }
        *(int *)&myFace += 20;
    }
    return plainPacketLocal;
}

/* WHAT IT DOES: Draws the ground of Landscaper as a whole while it rises.
 * HOW: Goes through the four lists of the model: textured triangles, textured faces with four
 *      corners, coloured triangles and coloured faces with four corners. Faces that cannot be
 *      projected or look away are left out. In low screen modes the texture places are halved.
 *      With option 0x80 the brightness comes from the model, otherwise it is 128.
 * Entry: the request with the model and its options; the depth table, the depth shift and the
 *        packet, none of them used.
 * Exit: the packet that was used last. */
/* @implements 0x004960AF ff7 DrawLandscaperGround */
PsxShadedQuad *DrawLandscaperGround(LandscaperMeshRequest *request, int depthTable, int depthShiftBits, int packetPlace)
{
    int theDepth;
    PsxTexturedQuad *texturedQuad;
    int oneSpare;
    PsxTexturedQuad *trianglePacketUsed;
    int index;
    LandscaperFace *myFace;
    PsxShadedQuad *colourQuad;
    int theProjection;
    int facing;
    PsxShadedQuad *thisColourTriangle;
    s16 brightness;
    int spare;
    int count;
    TracedPoint *pointCAt;
    int pointData;
    s16 thePageBits;
    TracedPoint *cornerB;
    int unusedNow;
    ScratchCorners *cornerA;

    pointData = (int)request->model + 4;
    myFace = (LandscaperFace *)(pointData + *request->model);
    trianglePacketUsed = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = myFace->corner0;
    *(int *)&myFace += 2;
    thePageBits = myFace->corner0 & 0x19f | request->texturePage;
    *(int *)&myFace += 2;
    cornerA = (ScratchCorners *)(pointData + myFace->corner0);
    cornerB = (TracedPoint *)(pointData + myFace->corner1);
    pointCAt = (TracedPoint *)(pointData + myFace->corner2);
    for (index = 0; index < count; index++) {
        GteLoadVertices(cornerA, cornerB, pointCAt);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(pointData + *(s16 *)((char *)myFace + 16));
        cornerB = (TracedPoint *)(pointData + *(s16 *)((char *)myFace + 18));
        pointCAt = (TracedPoint *)(pointData + myFace->nextCornerA);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing > 0) {
                trianglePacketUsed->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                *(int *)((char *)trianglePacketUsed + 12) = myFace->colour0;
                *(s16 *)((char *)trianglePacketUsed + 20) = myFace->colour1;
                *(s16 *)((char *)trianglePacketUsed + 28) = *(s16 *)((char *)myFace + 14);
                trianglePacketUsed->texturePage = thePageBits;
                if (battleResolutionMode != 2) {
                    trianglePacketUsed->u0 >>= 1;
                    trianglePacketUsed->v0 >>= 1;
                    trianglePacketUsed->u1 >>= 1;
                    trianglePacketUsed->v1 >>= 1;
                    trianglePacketUsed->u2 >>= 1;
                    trianglePacketUsed->v2 >>= 1;
                }
                if (request->options & 0x80) {
                    brightness = myFace->corner3 & 0xff;
                    trianglePacketUsed->colour = brightness << 16 | 0x24000000 | brightness * 256 | brightness;
                } else {
                    trianglePacketUsed->colour = 0x24808080;
                }
                DrawPsxPrimitive((PsxPacket *)trianglePacketUsed);
            }
        }
        *(int *)&myFace += 16;
    }
    count = myFace->corner0;
    *(int *)&myFace += 4;
    texturedQuad = trianglePacketUsed;
    cornerA = (ScratchCorners *)(pointData + myFace->corner0);
    cornerB = (TracedPoint *)(pointData + myFace->corner1);
    pointCAt = (TracedPoint *)(pointData + myFace->corner2);
    for (index = 0; index < count; index++) {
        GteLoadVertices(cornerA, cornerB, pointCAt);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(pointData + myFace->nextCornerA);
        cornerB = (TracedPoint *)(pointData + myFace->nextCornerB);
        pointCAt = (TracedPoint *)(pointData + myFace->nextCornerC);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(pointData + myFace->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                texturedQuad->tag = 0x9000000;
                *(int *)((char *)texturedQuad + 12) = myFace->colour0;
                *(s16 *)((char *)texturedQuad + 20) = myFace->colour1;
                *(s16 *)((char *)texturedQuad + 28) = *(s16 *)((char *)myFace + 14);
                *(s16 *)((char *)texturedQuad + 36) = myFace->colour2;
                texturedQuad->texturePage = thePageBits;
                if (battleResolutionMode != 2) {
                    texturedQuad->u0 >>= 1;
                    texturedQuad->v0 >>= 1;
                    texturedQuad->u1 >>= 1;
                    texturedQuad->v1 >>= 1;
                    texturedQuad->u2 >>= 1;
                    texturedQuad->v2 >>= 1;
                    texturedQuad->u3 >>= 1;
                    texturedQuad->v3 >>= 1;
                }
                if (request->options & 0x80) {
                    brightness = *(s16 *)((char *)myFace + 18) & 0xff;
                    texturedQuad->colour = brightness << 16 | 0x2c000000 | brightness * 256 | brightness;
                } else {
                    texturedQuad->colour = 0x2c808080;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&myFace += 20;
    }
    count = myFace->corner0;
    *(int *)&myFace += 4;
    thisColourTriangle = (PsxShadedQuad *)texturedQuad;
    cornerA = (ScratchCorners *)(pointData + myFace->corner0);
    cornerB = (TracedPoint *)(pointData + myFace->corner1);
    pointCAt = (TracedPoint *)(pointData + myFace->corner2);
    for (index = 0; index < count; index++) {
        GteLoadVertices(cornerA, cornerB, pointCAt);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(pointData + myFace->nextCornerA);
        cornerB = (TracedPoint *)(pointData + myFace->nextCornerB);
        pointCAt = (TracedPoint *)(pointData + myFace->nextCornerC);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing >= 0) {
                thisColourTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                thisColourTriangle->colour0 = myFace->colour0;
                thisColourTriangle->colour1 = myFace->colour1;
                thisColourTriangle->colour2 = myFace->colour2;
                DrawPsxPrimitive((PsxPacket *)thisColourTriangle);
            }
        }
        *(int *)&myFace += 20;
    }
    count = myFace->corner0;
    *(int *)&myFace += 4;
    colourQuad = thisColourTriangle;
    cornerA = (ScratchCorners *)(pointData + myFace->corner0);
    cornerB = (TracedPoint *)(pointData + myFace->corner1);
    pointCAt = (TracedPoint *)(pointData + myFace->corner2);
    for (index = 0; index < count; index++) {
        GteLoadVertices(cornerA, cornerB, pointCAt);
        GteTransformTriangle();
        cornerA = (ScratchCorners *)(pointData + myFace->nextCornerC);
        cornerB = (TracedPoint *)(pointData + myFace->nextCornerD);
        pointCAt = (TracedPoint *)(pointData + myFace->nextCornerE);
        GteStoreFlag(&theProjection);
        if (!(theProjection & 0x60000)) {
            GteStoreFacing(&facing);
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(pointData + myFace->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                colourQuad->tag = 0x8000000;
                colourQuad->colour0 = myFace->colour0;
                colourQuad->colour1 = myFace->colour1;
                colourQuad->colour2 = myFace->colour2;
                colourQuad->colour3 = *(int *)((char *)myFace + 20);
                DrawPsxPrimitive((PsxPacket *)colourQuad);
            }
        }
        *(int *)&myFace += 24;
    }
    return colourQuad;
}

/* WHAT IT DOES: Task that lets one actor fall back when the ground of Landscaper breaks up.
 * HOW: The actor first goes up a little, then falls faster by 10 a frame. At its old height it
 *      stops, and if it is a target it shows the hit with a sound.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049677C ff7 DropActorFromLandscaper */
void DropActorFromLandscaper(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        battleActorStates[task->target].y += task->stepY;
        task->stepY += 10;
        if (landscaperActorPlaces[task->target].y <= battleActorStates[task->target].y) {
            battleActorStates[task->target].y = landscaperActorPlaces[task->target].y;
            if (landscaperTargets & 1 << task->target) {
                ShowTargetHit(task->target);
                PlayBattleSoundAtActor(329, task->target, 64);
            }
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves the 112 pieces of the broken ground of Landscaper by one frame.
 * HOW: Adds the speed to the movement and 20 to the speed downwards. A piece that has moved
 *      below its start goes back to it and upwards again.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x0049687C ff7 MoveLandscaperPieces */
void MoveLandscaperPieces(void)
{
    s16 index;

    for (index = 0; index < 112; index++) {
        landscaperPieceMoves[index].movedX += landscaperPieceSpeeds[index].speedX;
        landscaperPieceMoves[index].movedY += landscaperPieceSpeeds[index].speedY;
        landscaperPieceMoves[index].movedZ += landscaperPieceSpeeds[index].speedZ;
        landscaperPieceSpeeds[index].speedY += 20;
        if (landscaperPieceMoves[index].movedY > 0) {
            landscaperPieceMoves[index].movedY = 0;
            landscaperPieceSpeeds[index].speedY = -landscaperPieceSpeeds[index].speedY;
        }
    }
}

/* WHAT IT DOES: Task that flashes the screen white and shakes the camera for 40 frames after
 *      the blast of Landscaper.
 * HOW: The flash loses 64 a frame, so it lasts two frames. The point the camera looks at goes
 *      32 down and up in turn.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x0049696A ff7 ShakeForLandscaperBlast */
void ShakeForLandscaperBlast(void)
{
    EffectTask *task;
    int unused;

    task = &effectTasks[currentEffectTask];
    if (landscaperFlash > 0) {
        battlePacketPointer = AddScreenColour(landscaperFlash, landscaperFlash, landscaperFlash);
    }
    if (battlePaused) {
    } else {
        if (landscaperFlash > 0) {
            landscaperFlash -= 64;
        }
        cameraTargetY += 32 - task->frame % 2 * 64;
        task->frame++;
        if (task->frame == 40) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that shakes the camera for 6 frames when the ground is struck in
 *      Landscaper.
 * HOW: The point the camera looks at goes up and down in turn, 60 at first and 10 less each
 *      frame.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x00496A31 ff7 ShakeForLandscaperBlow */
void ShakeForLandscaperBlow(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        cameraTargetY += (6 - task->frame) * 10 * (1 - task->frame % 2 * 2);
        task->frame++;
        if (task->frame == 6) {
            task->state = 0xffff;
        }
    }
}
