#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that freezes the target in a
 *      block of ice.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the 15 files of the folder SPECIAL/REITO with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the freezing attack is loaded. */
/* @implements 0x0052D820 ff7 LoadFreezeRayEffect */
void LoadFreezeRayEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !freezeRaySet) {
        myDrawingCount = 15;
        drawings = freezeRayFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/REITO", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&freezeRaySet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that freezes the target in a block of ice.
 * HOW: Copies the model of the ice afresh, because the attack darkens the faces of its copy,
 *      loads the files and sets the count of loose pieces to 0.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052D8B0 ff7 StartFreezeRayEffect */
void StartFreezeRayEffect(int targets, int attacker)
{
    *(Block1636 *)&freezeIceData = *(Block1636 *)freezeIceModelSource;
    LoadFreezeRayEffect();
    freezeLoosePieces = 0;
    StartFreezeRayOnTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the freezing for every target, with its sound and a dark blue stage.
 * HOW: Starts the attack for each target four frames apart, sorts the pieces of the ice and
 *      fades the stage by three quarters to dark blue within ten frames.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052D8E8 ff7 StartFreezeRayOnTargets */
void StartFreezeRayOnTargets(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartFreezeRayOnTarget);
    PlayBattleSoundAtActor(101, attacker, 0);
    SortFreezeIcePieces();
    stageColourGreen = 0;
    stageColourRed = stageColourGreen;
    stageColourBlue = 64;
    FadeStageBrightness(0xc00, 10);
}

/* WHAT IT DOES: Makes the 80 pieces of the ice ready and finds the order in which they come
 *      loose.
 * HOW: Sets every piece back to its place. Then takes the pieces one by one by the height of
 *      their first corner, the lowest first, and notes their numbers. The marks used for the
 *      search are cleared at the end.
 * Entry: nothing.
 * Exit: places, order and marks of the pieces are set. */
/* @implements 0x0052D941 ff7 SortFreezeIcePieces */
void SortFreezeIcePieces(void)
{
    s16 candidate;
    s16 i;
    s16 *faceWords;
    s16 bestY;
    int corners;
    s16 best;
    FreezeIceCorner *corner;

    for (i = 0; i < 80; i++) {
        freezePieceLoose[i] = 0;
        freezePieceShifts[i].movedZ = 0;
        freezePieceShifts[i].movedY = 0;
        freezePieceShifts[i].movedX = 0;
    }
    corners = (int)freezeIceCorners;
    faceWords = (s16 *)(corners + freezeIceData);
    faceWords += 2;
    for (i = 0; i < 80; i++) {
        bestY = 0x8000;
        for (candidate = 0; candidate < 80; candidate++) {
            if (!freezePieceLoose[candidate]) {
                corner = (FreezeIceCorner *)(corners + faceWords[candidate * 8]);
                if (corner->y > bestY) {
                    bestY = corner->y;
                    best = candidate;
                }
            }
        }
        freezePieceOrder[i] = best;
        freezePieceLoose[best] = 1;
    }
    for (i = 0; i < 80; i++) {
        freezePieceLoose[i] = 0;
    }
}

/* WHAT IT DOES: Starts the freezing for one target.
 * HOW: Notes a point on the attacker and the middle of the target and builds the turn along the
 *      way between them. All targets share this one turn, so the last one counts.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0052DA9C ff7 StartFreezeRayOnTarget */
void StartFreezeRayOnTarget(int targetArg, int attacker)
{
    MovingEffectTask *newTask;
    s16 way[2];
    s16 wayZ;

    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFreezeRayEffect)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart6, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->target = targetArg;
    way[0] = (newTask->stepX - newTask->x) / 8;
    way[1] = (newTask->stepY - newTask->y) / 8;
    wayZ = (newTask->stepZ - newTask->z) / 8;
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)freezeWayMatrix);
}

/* WHAT IT DOES: Directs the shot of ice splinters, the ice on the target and the hit.
 * HOW: Frame 0 moves the start 200 along the way and shows the muzzle light. Frames 0 to 14
 *      shoot three splinters a frame that turn around the way. Frames 9 to 17 show an explosion
 *      of ice a frame on the target. Frame 13 starts the ice, the mist and the sound of
 *      freezing, and frame 65 shows the hit. On frame 70 the stage gets its light back and the
 *      task ends. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052DB7C ff7 RunFreezeRayEffect */
void RunFreezeRayEffect(void)
{
    int notUsed[2];
    int depthFlag;
    s16 muzzleShift[2];
    s16 forwardZ;
    int thisUnused[8];
    MovingEffectTask *newTaskHeld;
    int unused;
    s16 ownI;
    s16 oneStep[2];
    s16 splinterStepZ;
    MovingEffectTask *taskNow;
    s16 placeSpace[2];
    s16 ringPlaceZ;

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    if (!taskNow->frame) {
        muzzleShift[0] = 0;
        muzzleShift[1] = 0;
        forwardZ = 200;
        freezeWayMatrixX = taskNow->x;
        freezeWayMatrixY = taskNow->y;
        freezeWayMatrixZ = taskNow->z;
        PsxSetRotMatrix((PsxTurnMatrix *)freezeWayMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)freezeWayMatrix);
        PsxRotTransSV((EffectScratchVector *)muzzleShift, (EffectScratchVector *)((int)taskNow + 4), &depthFlag);
        newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeMuzzleLight)];
        newTaskHeld->x = taskNow->x;
        newTaskHeld->y = taskNow->y;
        newTaskHeld->z = taskNow->z;
    }
    if (taskNow->frame < 15) {
        freezeWayMatrixX = taskNow->x;
        freezeWayMatrixY = taskNow->y;
        freezeWayMatrixZ = taskNow->z;
        PsxSetRotMatrix((PsxTurnMatrix *)freezeWayMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)freezeWayMatrix);
        oneStep[0] = (taskNow->stepX - taskNow->x) / 8;
        oneStep[1] = (taskNow->stepY - taskNow->y) / 8;
        splinterStepZ = (taskNow->stepZ - taskNow->z) / 8;
        for (ownI = 0; ownI < 3; ownI++) {
            newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeSplinter)];
            placeSpace[0] = PsxCos(taskNow->frame * 512 + ownI * 0x555) * 80 >> 12;
            placeSpace[1] = PsxSin(taskNow->frame * 512 + ownI * 0x555) * 80 >> 12;
            ringPlaceZ = rand() % 100 - 50;
            PsxRotTransSV((EffectScratchVector *)placeSpace, (EffectScratchVector *)((int)newTaskHeld + 4), &depthFlag);
            newTaskHeld->stepX = oneStep[0];
            newTaskHeld->stepY = oneStep[1];
            newTaskHeld->stepZ = splinterStepZ;
        }
    }
    if (taskNow->frame > 8 && taskNow->frame < 18) {
        newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeHitBurst)];
        newTaskHeld->x = taskNow->stepX + rand() % 800 + (-400);
        newTaskHeld->y = taskNow->stepY + rand() % 800 + (-400);
        newTaskHeld->z = taskNow->stepZ + rand() % 800 + (-400);
    }
    if (taskNow->frame == 13) {
        newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeRayIceBlock)];
        newTaskHeld->x = taskNow->stepX;
        newTaskHeld->y = taskNow->stepY;
        newTaskHeld->z = taskNow->stepZ;
        newTaskHeld = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeMist)];
        newTaskHeld->x = taskNow->stepX;
        newTaskHeld->y = taskNow->stepY - 0x578;
        newTaskHeld->z = taskNow->stepZ;
        PlayBattleSoundAtActor(391, taskNow->target, 0);
    }
    if (taskNow->frame == 65) {
        ShowTargetHit(taskNow->target);
    }
    taskNow->frame++;
    if (taskNow->frame == 70) {
        FadeStageBrightness(0, 10);
        taskNow->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws the light at the attacker where the ice splinters come out.
 * HOW: The sprite stands across the way and repeats its frames until 20 frames have passed.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052DF96 ff7 DrawFreezeMuzzleLight */
void DrawFreezeMuzzleLight(void)
{
    int modelMatrix[4];
    int shift[2];
    int shiftZ[2];
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    freezeMuzzleAnimation = GetSecondOfSet(12, freezeRaySet);
    freezeMuzzleTexture = GetSpriteOfSet(12, freezeRaySet);
    PsxRotMatrixYXZ((EffectScratchVector *)freezeMuzzleAngles, (PsxMatrix *)modelMatrix);
    PsxMulMatrix0((PsxMatrix *)freezeWayMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)freezeMuzzleScale);
    *(int *)((char *)shift + 2) = oneTask->x;
    *(int *)((char *)shift + 6) = oneTask->y;
    *(int *)((char *)shiftZ + 2) = oneTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    freezeMuzzleFrame = oneTask->frame % freezeMuzzleAnimation->kind->frameCount;
    freezeRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&freezeMuzzleAnimation, battleOrderingTable + 112, 12, freezeRayPacketPointer);
    if (!battlePaused) {
        oneTask->frame++;
        if (oneTask->frame == 20) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one small explosion of ice on the target.
 * HOW: Shows the sprite once; the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052E0D0 ff7 DrawFreezeHitBurst */
void DrawFreezeHitBurst(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    freezeBurstAnimation = GetSecondOfSet(10, freezeRaySet);
    freezeBurstTexture = GetSpriteOfSet(10, freezeRaySet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, 0);
    freezeBurstFrame = task->frame;
    freezeRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&freezeBurstAnimation, battleOrderingTable + 112, 12, freezeRayPacketPointer);
    if (!battlePaused && freezeBurstAnimation) {
        task->frame++;
        if (task->frame == freezeBurstAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the block of ice around the target, which grows and then falls to pieces.
 * HOW: For 16 frames eight models take turns, each one larger, and the last stays until frame
 *      29. From then on the ice is drawn face by face from the copied model with the two
 *      pictures of ice. Four faces come loose on every frame, the lowest first; each loose one
 *      sinks by 20 a frame and gets darker by 16. Ends on frame 60.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052E1A1 ff7 DrawFreezeRayIceBlock */
void DrawFreezeRayIceBlock(void)
{
    int spinMatrix[8];
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    int notUsed;
    s16 i;
    s16 *faceWords;
    EffectTask *ownTask;
    int corners;

    ownTask = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)freezeIceAngles, (PsxMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)freezeIceScale);
    *(int *)((char *)myShift + 2) = ownTask->x;
    *(int *)((char *)myShift + 6) = ownTask->y;
    *(int *)((char *)matrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetFarColour(0, 0, 0);
    if (ownTask->frame < 30) {
        PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
        freezeIceModel = GetDrawingOfSet(freezeIceModels[ownTask->frame < 16 ? ownTask->frame >> 1 : 7], freezeRaySet);
        freezeRayPacketPointer = DrawEffectModel((ModelDrawRequest *)&freezeIceModel, battleOrderingTable + 112, 12, freezeRayPacketPointer);
    } else {
        PsxRotMatrixYXZ((EffectScratchVector *)freezeIceAngles, (PsxMatrix *)spinMatrix);
        freezeIceRequest = (int)&freezeIceData;
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(13, freezeRaySet));
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(14, freezeRaySet));
        freezeRayPacketPointer = DrawFreezeIcePieces((FreezeIceRequest *)&freezeIceRequest, battleOrderingTable + 112, 12, (int)freezeRayPacketPointer, (FreezePieceShift *)&freezePieceShifts[0].movedX, (PsxMatrix *)turnMatrix, (PsxMatrix *)spinMatrix);
    }
    if (battlePaused) {
    } else {
        if (ownTask->frame >= 30) {
            if (freezeLoosePieces != 80) {
                for (i = 0; i < 4; i++, freezeLoosePieces++) {
                    freezePieceLoose[freezePieceOrder[freezeLoosePieces]] = 1;
                }
            }
            corners = (int)freezeIceCorners;
            faceWords = (s16 *)(corners + freezeIceData);
            faceWords += 2;
            for (i = 0; i < 80; i++) {
                if (freezePieceLoose[i] == 1) {
                    freezePieceShifts[i].movedY += 20;
                    if (faceWords[i * 8 + 3]) {
                        faceWords[i * 8 + 3] -= 16;
                    }
                }
            }
        }
        ownTask->frame++;
        if (ownTask->frame == 60) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a model as loose faces, each one moved and turned by itself.
 * HOW: Goes through the textured triangles of the model and then through its shaded ones. For
 *      each face it takes the middle, moves the corners so that the middle is the origin, adds
 *      the place of the piece to the middle and projects the corners with the turn of the
 *      pieces. Faces that the projection marks as bad are left out. The colour is the fade
 *      value, or the brightness of the face when flag 0x80 is set.
 * Entry: the request with the model, its flags, fade and texture page; the depth table, the
 *        shift of the depth and the packet buffer, which are not used; the places of the
 *        pieces; the matrix of the model; the matrix of a piece.
 * Exit: where the next packet goes. */
/* @implements 0x0052E472 ff7 DrawFreezeIcePieces */
PsxTexturedPacket *DrawFreezeIcePieces(FreezeIceRequest *request, int orderingTable, int depthShift, int packetBuffer, FreezePieceShift *pieces, PsxMatrix *modelMatrix, PsxMatrix *pieceMatrix)
{
    int theDepth;
    PsxTurnMatrix *matrix;
    int curUnused;
    PsxTexturedPacket *texturedPacket;
    int i;
    ScratchCorners *curCorners;
    FreezeFaceCursor *faceRecord;
    s16 theGrey;
    int flag[2];
    PsxTexturedPacket *nextPacketKept;
    int spare;
    int count;
    PsxShortVector *curVertexC;
    int vertices;
    s16 myTexturePage;
    PsxShortVector *theVertexB;
    int unused;
    PsxShortVector *vertexANow;

    curCorners = GetScratchpad(192);
    matrix = (PsxTurnMatrix *)((int)curCorners + 40);
    vertices = (int)request->modelData + 4;
    faceRecord = (FreezeFaceCursor *)(vertices + *request->modelData);
    texturedPacket = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = faceRecord->cornerA;
    *(int *)&faceRecord += 2;
    myTexturePage = faceRecord->cornerA & 0x19f | request->texturePageBits;
    *(int *)&faceRecord += 2;
    vertexANow = (PsxShortVector *)(vertices + faceRecord->cornerA);
    theVertexB = (PsxShortVector *)(vertices + faceRecord->cornerB);
    curVertexC = (PsxShortVector *)(vertices + faceRecord->cornerC);
    for (i = 0; i < count; i++) {
        curCorners->centerX = (vertexANow->x + theVertexB->x + curVertexC->x) / 3;
        curCorners->centerY = (vertexANow->y + theVertexB->y + curVertexC->y) / 3;
        curCorners->centerZ = (vertexANow->z + theVertexB->z + curVertexC->z) / 3;
        curCorners->corner0X = vertexANow->x - curCorners->centerX;
        curCorners->corner0Y = vertexANow->y - curCorners->centerY;
        curCorners->corner0Z = vertexANow->z - curCorners->centerZ;
        curCorners->corner1X = theVertexB->x - curCorners->centerX;
        curCorners->corner1Y = theVertexB->y - curCorners->centerY;
        curCorners->corner1Z = theVertexB->z - curCorners->centerZ;
        curCorners->corner2X = curVertexC->x - curCorners->centerX;
        curCorners->corner2Y = curVertexC->y - curCorners->centerY;
        curCorners->corner2Z = curVertexC->z - curCorners->centerZ;
        pieceMatrix->transX = curCorners->centerX + pieces->movedX;
        pieceMatrix->transY = curCorners->centerY + pieces->movedY;
        pieceMatrix->transZ = curCorners->centerZ + pieces->movedZ;
        pieces++;
        PsxCompMatrix(modelMatrix, (char *)pieceMatrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        vertexANow = (PsxShortVector *)(vertices + faceRecord->nextCornerA);
        theVertexB = (PsxShortVector *)(vertices + faceRecord->nextCornerB);
        curVertexC = (PsxShortVector *)(vertices + faceRecord->nextCornerC);
        GteStoreFlag(flag);
        if (!(flag[0] & 0x60000)) {
            texturedPacket->tag = 0x7000000;
            GteStoreAverageDepth(&theDepth);
            texturedPacket->uv0 = faceRecord->textureA;
            texturedPacket->uv1 = faceRecord->textureB;
            texturedPacket->uv2 = faceRecord->textureC;
            texturedPacket->texturePage = myTexturePage;
            if (request->flags & 0x80) {
                theGrey = faceRecord->shade & 0xff;
                texturedPacket->colour = theGrey << 16 | 0x24000000 | theGrey * 256 | theGrey;
            } else {
                theGrey = request->fade;
                texturedPacket->colour = theGrey << 16 | 0x24000000 | theGrey * 256 | theGrey;
            }
            *(u8 *)((char *)texturedPacket + 7) |= request->flags & 8 ? 2 : 0;
            DrawPsxPrimitive((PsxPacket *)texturedPacket);
        }
        *(int *)&faceRecord += 16;
    }
    *(int *)&faceRecord += 4;
    count = faceRecord->cornerA;
    *(int *)&faceRecord += 4;
    nextPacketKept = texturedPacket;
    vertexANow = (PsxShortVector *)(vertices + faceRecord->cornerA);
    theVertexB = (PsxShortVector *)(vertices + faceRecord->cornerB);
    curVertexC = (PsxShortVector *)(vertices + faceRecord->cornerC);
    for (i = 0; i < count; i++) {
        curCorners->centerX = (vertexANow->x + theVertexB->x + curVertexC->x) / 3;
        curCorners->centerY = (vertexANow->y + theVertexB->y + curVertexC->y) / 3;
        curCorners->centerZ = (vertexANow->z + theVertexB->z + curVertexC->z) / 3;
        curCorners->corner0X = vertexANow->x - curCorners->centerX;
        curCorners->corner0Y = vertexANow->y - curCorners->centerY;
        curCorners->corner0Z = vertexANow->z - curCorners->centerZ;
        curCorners->corner1X = theVertexB->x - curCorners->centerX;
        curCorners->corner1Y = theVertexB->y - curCorners->centerY;
        curCorners->corner1Z = theVertexB->z - curCorners->centerZ;
        curCorners->corner2X = curVertexC->x - curCorners->centerX;
        curCorners->corner2Y = curVertexC->y - curCorners->centerY;
        curCorners->corner2Z = curVertexC->z - curCorners->centerZ;
        pieceMatrix->transX = curCorners->centerX + pieces->movedX;
        pieceMatrix->transY = curCorners->centerY + pieces->movedY;
        pieceMatrix->transZ = curCorners->centerZ + pieces->movedZ;
        pieces++;
        PsxCompMatrix(modelMatrix, (char *)pieceMatrix, (PsxMatrixNode *)matrix);
        PsxSetRotMatrix(matrix);
        PsxSetTransMatrix((PsxMatrixNode *)matrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        vertexANow = (PsxShortVector *)(vertices + faceRecord->nextCornerC);
        theVertexB = (PsxShortVector *)(vertices + faceRecord->nextShadedB);
        curVertexC = (PsxShortVector *)(vertices + faceRecord->nextShadedC);
        GteStoreFlag(flag);
        if (!(flag[0] & 0x60000)) {
            nextPacketKept->tag = 0x6000000;
            GteStoreAverageDepth(&theDepth);
            PsxDpqColour3((ColourBytes *)((int)faceRecord + 8), (ColourBytes *)((int)faceRecord + 12), (ColourBytes *)((int)faceRecord + 16), request->fade, (ColourBytes *)((int)nextPacketKept + 4), (ColourBytes *)((int)nextPacketKept + 12), (ColourBytes *)((int)nextPacketKept + 20));
            *(u8 *)((char *)nextPacketKept + 7) = request->flags & 8 ? 50 : 48;
            DrawPsxPrimitive((PsxPacket *)nextPacketKept);
        }
        *(int *)&faceRecord += 20;
    }
    return nextPacketKept;
}

/* WHAT IT DOES: Draws the mist that comes down around the target while it freezes, and throws
 *      off steam.
 * HOW: The same model is drawn twice, turning against each other, one wider than the other; the
 *      width follows a sine. It comes down by 190 a frame from 1400 above the middle of the
 *      target. Every frame starts three puffs of steam at random angles. Ends on frame 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052EB58 ff7 DrawFreezeMist */
void DrawFreezeMist(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    int matrix[4];
    int shiftStore[2];
    int theMatrixShiftZ[2];
    ShownEffectTask *myPuff;
    s16 i;
    int notUsed[3];
    EffectTask *ownTask;
    int unused[10];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    ownTask = &effectTasks[currentEffectTask];
    freezeMistModel = GetDrawingOfSet(9, freezeRaySet);
    angleZ = 0;
    turnAngles[0] = angleZ;
    turnAngles[1] = ownTask->frame * 256;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)matrix);
    curScaleY = 0x3000;
    scaleZ = (PsxSin(ownTask->frame * 128) << 14) + 0x2000 >> 12;
    scaleX = scaleZ;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftStore + 2) = ownTask->x;
    *(int *)((char *)shiftStore + 6) = ownTask->y;
    *(int *)((char *)theMatrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    freezeRayPacketPointer = DrawEffectModel((ModelDrawRequest *)&freezeMistModel, battleOrderingTable + 112, 12, freezeRayPacketPointer);
    angleZ = 0;
    turnAngles[0] = angleZ;
    turnAngles[1] = -ownTask->frame * 256;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)matrix);
    scaleZ = PsxSin(ownTask->frame * 128) * 0x3000 + 0x2000 >> 12;
    scaleX = scaleZ;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)shiftStore + 2) = ownTask->x;
    *(int *)((char *)shiftStore + 6) = ownTask->y;
    *(int *)((char *)theMatrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    freezeRayPacketPointer = DrawEffectModel((ModelDrawRequest *)&freezeMistModel, battleOrderingTable + 112, 12, freezeRayPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->y += 190;
        for (i = 0; i < 3; i++) {
            myPuff = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeSteam)];
            myPuff->x = ownTask->x;
            myPuff->z = ownTask->z;
            myPuff->y = ownTask->y;
            myPuff->valueD = rand() % 0x1000;
            myPuff->stepD = PsxSin(ownTask->frame * 128) * 800 + 400 >> 12;
        }
        ownTask->frame++;
        if (ownTask->frame == 15) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of steam in the mist.
 * HOW: The puff circles around the middle of the mist, rises by 50 a frame and shows its sprite
 *      once with a shared texture of the battle; the task ends after its last frame.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052EE32 ff7 DrawFreezeSteam */
void DrawFreezeSteam(void)
{
    s16 puffPlace[2];
    s16 puffZ;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    freezeSteamAnimation = GetSecondOfSet(11, freezeRaySet);
    freezeSteamTexture = GetBattleTexture(1, battleResources);
    puffPlace[0] = task->x + (PsxCos(task->valueD) * task->stepD >> 12);
    puffZ = task->z + (PsxSin(task->valueD) * task->stepD >> 12);
    puffPlace[1] = task->y;
    PlaceScaledBillboard((EffectScratchVector *)puffPlace, 0x2000, 0);
    freezeSteamFrame = task->frame;
    freezeRayPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&freezeSteamAnimation, battleOrderingTable + 112, 12, freezeRayPacketPointer);
    if (!battlePaused) {
        task->y -= 50;
        task->valueD += 256;
        if (freezeSteamAnimation) {
            task->frame++;
            if (task->frame == freezeSteamAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws one flying splinter of ice.
 * HOW: The splinter points along the way and ends after seven frames, just before the target.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0052EF87 ff7 DrawFreezeSplinter */
void DrawFreezeSplinter(void)
{
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    int notUsed[4];
    MovingEffectTask *ownTask;
    int unused[8];

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    freezeSplinterModel = GetDrawingOfSet(0, freezeRaySet);
    PsxRotMatrix((EffectScratchVector *)freezeSplinterAngles, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)freezeWayMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)freezeSplinterScale);
    *(int *)((char *)myShift + 2) = ownTask->x;
    *(int *)((char *)myShift + 6) = ownTask->y;
    *(int *)((char *)matrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)turnMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)turnMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
    PsxSetFarColour(0, 0, 0);
    freezeRayPacketPointer = DrawEffectModel((ModelDrawRequest *)&freezeSplinterModel, battleOrderingTable + 112, 12, freezeRayPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->x += ownTask->stepX;
        ownTask->y += ownTask->stepY;
        ownTask->z += ownTask->stepZ;
        ownTask->frame++;
        if (ownTask->frame == 7) {
            ownTask->state = 0xffff;
        }
    }
}
