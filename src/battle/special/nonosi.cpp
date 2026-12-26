#include "game.h"

/* WHAT IT DOES: Loads the models and pictures of the enemy attack that throws abuse at the
 *      target as letters.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the eight files of the folder SPECIAL/NONOSI with keep kind 0; five of them are
 *      letters.
 * Entry: nothing.
 * Exit: the set of the letters is loaded. */
/* @implements 0x00549CC0 ff7 LoadCurseLettersEffect */
void LoadCurseLettersEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !curseLettersSet) {
        myDrawingCount = 8;
        drawings = curseLettersFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/NONOSI", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&curseLettersSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the enemy attack that throws abuse at the target as letters.
 * HOW: Loads the files, marks the letters as not burst and starts the attack.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00549D50 ff7 StartCurseLettersEffect */
void StartCurseLettersEffect(int targets, int attacker)
{
    LoadCurseLettersEffect();
    curseLettersBurst = 0;
    StartCurseLettersOnTargets(targets, attacker);
}

/* WHAT IT DOES: Sends the letters to every target with the sound of the abuse.
 * HOW: Starts the attack for each target four frames apart and makes the pieces of the burst
 *      ready.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00549D73 ff7 StartCurseLettersOnTargets */
void StartCurseLettersOnTargets(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 4, (int)StartCurseLettersOnTarget);
    PlayBattleSoundAtActor(289, attacker, 64);
    ResetCurseLetterPieces();
}

/* WHAT IT DOES: Makes the 128 pieces ready into which a letter bursts.
 * HOW: Sets each piece back to its own place and gives it a random speed on the upper part of a
 *      ball.
 * Entry: nothing.
 * Exit: places and speeds of the pieces are set. */
/* @implements 0x00549DA8 ff7 ResetCurseLetterPieces */
void ResetCurseLetterPieces(void)
{
    s16 i;
    int unused[2];

    for (i = 0; i < 128; i++) {
        curseLetterPieces[i].movedZ = 0;
        curseLetterPieces[i].movedY = 0;
        curseLetterPieces[i].movedX = 0;
        RandomPointOnSphere(-150, 50, (PointWork *)((int)&curseLetterPieceSpeeds[0].speedX + i * 8));
    }
}

/* WHAT IT DOES: Starts the letters for one target.
 * HOW: Notes a point on the attacker, where the letters come out, and the middle of the target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00549E19 ff7 StartCurseLettersOnTarget */
void StartCurseLettersOnTarget(int targetArg, int attacker)
{
    EffectTask *newTask;
    int unused;

    newTask = &effectTasks[StartEffectTask((int)RunCurseLetters)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)newTask + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)newTask + 12));
    newTask->target = targetArg;
}

/* WHAT IT DOES: Directs the five letters from the attacker to the target.
 * HOW: Every third frame up to frame 14 one letter flies off, with a spark at the attacker.
 *      Frames 41 to 47 show sparks around the target, but the place is taken from the body part
 *      number of the one target of the action, not of this target. Frame 50 starts the ring and
 *      shows the hit. Ends on frame 80; halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00549E91 ff7 RunCurseLetters */
void RunCurseLetters(void)
{
    MovingEffectTask *newTask;
    int unusedWord;
    s16 i;
    int notUsed;
    MovingEffectTask *ownTask;
    int unused[2];

    ownTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (ownTask->frame < 15 && !(ownTask->frame % 3)) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCurseLetter)];
            newTask->x = ownTask->x;
            newTask->y = ownTask->y;
            newTask->z = ownTask->z;
            newTask->stepX = (ownTask->stepX - ownTask->x) / 20;
            newTask->stepY = (ownTask->stepY - ownTask->y) / 20;
            newTask->stepZ = (ownTask->stepZ - ownTask->z) / 20;
            newTask->valueC = 0;
            newTask->valueD = 0;
            newTask->stepD = 0x400;
            newTask->target = 0;
            newTask->stepC = ownTask->frame / 3;
            newTask = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawCurseMouthSpark)];
            newTask->x = ownTask->x + rand() % 400 + (-200);
            newTask->y = ownTask->y + rand() % 400 + (-200);
            newTask->z = ownTask->z + rand() % 400 + (-200);
        }
        if (ownTask->frame == 50) {
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCurseRing)];
            newTask->x = ownTask->stepX;
            newTask->y = ownTask->stepY;
            newTask->z = ownTask->stepZ;
        }
        if (ownTask->frame == 50) {
            ShowTargetHit(ownTask->target);
        }
        if (ownTask->frame > 40 && ownTask->frame < 48) {
            for (i = 0; i < 2; i++) {
                newTask = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawCurseHitSpark)];
                GetActorBonePosition(ownTask->target, battleActorStates[singleTargetActor].centerPart, (PointWork *)((int)newTask + 4));
                newTask->x += rand() % 1000 - 500;
                newTask->y += rand() % 1000 - 500;
                newTask->z += rand() % 1000 - 500;
            }
        }
        ownTask->frame++;
        if (ownTask->frame == 80) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a spark on the target of the letters.
 * HOW: Shows the sprite once with a shared texture of the battle; the task ends after its last
 *      frame.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0054A1D2 ff7 DrawCurseHitSpark */
void DrawCurseHitSpark(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    curseHitSparkAnimation = GetSecondOfSet(7, curseLettersSet);
    curseHitSparkTexture = GetBattleTexture(3, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, 0);
    curseHitSparkFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&curseHitSparkAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && curseHitSparkAnimation) {
        task->frame++;
        if (task->frame >= curseHitSparkAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a spark at the attacker when a letter flies off.
 * HOW: Shows the sprite once while it rises by 20 a frame; the task ends after its last frame.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x0054A2A3 ff7 DrawCurseMouthSpark */
void DrawCurseMouthSpark(void)
{
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    curseMouthSparkAnimation = GetSecondOfSet(6, curseLettersSet);
    curseMouthSparkTexture = GetSpriteOfSet(6, curseLettersSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    curseMouthSparkFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&curseMouthSparkAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        task->actor -= 20;
        if (curseMouthSparkAnimation) {
            task->frame++;
            if (task->frame >= curseMouthSparkAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Draws the ring that spreads from the target when the letters hit.
 * HOW: The ring grows with the frames, fades by 6 a frame and is gone after 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054A386 ff7 DrawCurseRing */
void DrawCurseRing(void)
{
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    int notUsed[2];
    EffectTask *ownTask;
    int screenMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    ownTask = &effectTasks[currentEffectTask];
    curseRingModel = GetDrawingOfSet(5, curseLettersSet);
    PsxRotMatrixYXZ((EffectScratchVector *)curseRingAngles, (PsxMatrix *)turnMatrix);
    curScaleZ = ownTask->frame * 0x640;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scale);
    *(int *)((char *)myShift + 2) = ownTask->x;
    *(int *)((char *)myShift + 6) = ownTask->y;
    *(int *)((char *)matrixShiftZ + 2) = ownTask->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    curseRingFade = 128 - ownTask->frame * 6;
    curseLettersPacketPointer = DrawEffectModel((ModelDrawRequest *)&curseRingModel, battleOrderingTable + 112, 12, curseLettersPacketPointer);
    if (battlePaused) {
    } else {
        ownTask->frame++;
        if (ownTask->frame == 20) {
            ownTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one letter on its way to the target.
 * HOW: The letter flies in a spiral, turns and grows for 20 frames, then closes in on the
 *      target. On frame 40 the fifth letter starts the burst; from then on all letters end.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054A4BD ff7 DrawCurseLetter */
void DrawCurseLetter(void)
{
    s16 turnAngles[2];
    s16 angleZ;
    s16 offsetX;
    s16 thisSpiralZ;
    int spare[8];
    int modelMatrix[4];
    int shift[2];
    int curShiftZ[2];
    EffectTask *theBurst;
    int unused[3];
    MovingEffectTask *taskNow;
    int screenMatrix[8];
    int scale;
    int scaleY;
    int curScaleZ;
    int spareVar;

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    offsetX = PsxSin(taskNow->valueC) * taskNow->valueD >> 12;
    thisSpiralZ = PsxCos(taskNow->valueC) * taskNow->valueD >> 12;
    turnAngles[0] = taskNow->target;
    turnAngles[1] = taskNow->valueC;
    angleZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turnAngles, (PsxMatrix *)modelMatrix);
    curScaleZ = taskNow->stepD;
    scaleY = curScaleZ;
    scale = scaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scale);
    *(int *)((char *)shift + 2) = taskNow->x + offsetX;
    *(int *)((char *)shift + 6) = taskNow->y;
    *(int *)((char *)curShiftZ + 2) = taskNow->z + thisSpiralZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    curseLetterModel = GetDrawingOfSet(curseLetterModels[taskNow->stepC], curseLettersSet);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    curseLettersPacketPointer = DrawEffectModel((ModelDrawRequest *)&curseLetterModel, battleOrderingTable + 112, 12, curseLettersPacketPointer);
    if (battlePaused) {
    } else {
        if (taskNow->frame < 20) {
            taskNow->x += taskNow->stepX;
            taskNow->y += taskNow->stepY;
            taskNow->z += taskNow->stepZ;
            taskNow->stepD += 192;
            taskNow->valueD = PsxSin(taskNow->frame * 60) * 1000 >> 12;
            taskNow->target += 190;
        }
        if (taskNow->frame >= 20 && taskNow->frame <= 40) {
            taskNow->valueD -= 30;
        }
        if (taskNow->frame == 40 && taskNow->stepC == 4) {
            theBurst = &effectTasks[StartEffectTask((int)DrawCurseBurst)];
            theBurst->x = taskNow->x;
            theBurst->y = taskNow->y;
            theBurst->z = taskNow->z;
            theBurst->y += 200;
            curseLettersBurst = 1;
        }
        if (curseLettersBurst == 1) {
            taskNow->state = 0xffff;
        }
        taskNow->valueC += 256;
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Draws the letters as they burst into pieces.
 * HOW: Draws the faces of a model one by one at the places of the pieces, each face turning
 *      around its own middle, and moves the pieces on. The fade grows by 200 a frame; ends on
 *      frame 20.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054A7B6 ff7 DrawCurseBurst */
void DrawCurseBurst(void)
{
    int spinMatrix[8];
    int turnMatrix[4];
    int myShift[2];
    int matrixShiftZ[2];
    s16 spinAnglesNow[2];
    s16 spinAngleZ;
    EffectTask *task;
    int screenMatrix[8];

    task = &effectTasks[currentEffectTask];
    PsxRotMatrixYXZ((EffectScratchVector *)curseBurstAngles, (PsxMatrix *)turnMatrix);
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)curseBurstScale);
    *(int *)((char *)myShift + 2) = task->x;
    *(int *)((char *)myShift + 6) = task->y;
    *(int *)((char *)matrixShiftZ + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    spinAnglesNow[0] = task->frame * 512;
    spinAngleZ = 0;
    spinAnglesNow[1] = spinAngleZ;
    PsxRotMatrixYXZ((EffectScratchVector *)spinAnglesNow, (PsxMatrix *)spinMatrix);
    curseBurstFade = task->frame * 200;
    curseLettersPacketPointer = DrawCurseModelPieces((CurseBurstRequest *)curseBurstRequest, battleOrderingTable + 112, 12, (int)curseLettersPacketPointer, (CurseLetterPiece *)&curseLetterPieces[0].movedX, (PsxMatrix *)screenMatrix, (PsxMatrix *)spinMatrix);
    if (battlePaused) {
    } else {
        MoveCurseLetterPieces();
        task->frame++;
        if (task->frame == 20) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a model as loose faces, each one moved and turned by itself.
 * HOW: Goes through the textured triangles of the model and then through its shaded ones. For
 *      each face it takes the middle, moves the corners so that the middle is the origin, adds
 *      the place of the piece to the middle and projects the corners with the turn of the
 *      pieces. Faces that the projection marks as bad are left out. The colour is the fade
 *      value, or the brightness of the face when flag 0x80 is set. A face may take one record
 *      more than there are if the model has over 128 faces; nothing checks it.
 * Entry: the request with the model, its flags, fade and texture page; the depth table, the
 *        shift of the depth and the packet buffer, which are not used; the places of the
 *        pieces; the matrix of the model; the matrix of a piece.
 * Exit: where the next packet goes. */
/* @implements 0x0054A8DF ff7 DrawCurseModelPieces */
PsxTexturedPacket *DrawCurseModelPieces(CurseBurstRequest *request, int orderingTable, int depthShift, int packetBuffer, CurseLetterPiece *pieces, PsxMatrix *modelMatrix, PsxMatrix *pieceMatrix)
{
    int theDepth;
    PsxTurnMatrix *matrix;
    int curUnused;
    PsxTexturedPacket *texturedPacket;
    int i;
    ScratchCorners *curCorners;
    CurseFaceCursor *faceRecord;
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
    faceRecord = (CurseFaceCursor *)(vertices + *request->modelData);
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

/* WHAT IT DOES: Moves the pieces of the burst letters by one frame.
 * HOW: Adds the speed to each of the 128 places, pulls the pieces down by 20 a frame and lets
 *      them bounce off the ground at their full speed. The ground is counted from each piece's
 *      own place at the start.
 * Entry: nothing.
 * Exit: places and speeds of the pieces are changed. */
/* @implements 0x0054AFC5 ff7 MoveCurseLetterPieces */
void MoveCurseLetterPieces(void)
{
    s16 piece;

    for (piece = 0; piece < 128; piece++) {
        curseLetterPieces[piece].movedX += curseLetterPieceSpeeds[piece].speedX;
        curseLetterPieces[piece].movedY += curseLetterPieceSpeeds[piece].speedY;
        curseLetterPieces[piece].movedZ += curseLetterPieceSpeeds[piece].speedZ;
        curseLetterPieceSpeeds[piece].speedY += 20;
        if (curseLetterPieces[piece].movedY > 0) {
            curseLetterPieces[piece].movedY = 0;
            curseLetterPieceSpeeds[piece].speedY = -curseLetterPieceSpeeds[piece].speedY;
        }
    }
}
