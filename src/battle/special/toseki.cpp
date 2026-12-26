#include "game.h"

/* WHAT IT DOES: Loads the textures of the attack Rock Toss.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for four textures and a sprite of the folder SPECIAL/TOSEKI with keep kind 0: the
 *      texture of the rock in the four forms for its triangles and quads, solid and blended,
 *      and the mark of a hit.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x00455920 ff7 LoadRockTossEffect */
void LoadRockTossEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !rockTossSet) {
        myDrawingCount = 5;
        drawings = rockTossFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/TOSEKI", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&rockTossSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attack Rock Toss.
 * HOW: Loads the set if needed and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004559B0 ff7 StartRockTossEffect */
void StartRockTossEffect(int targets, int user)
{
    LoadRockTossEffect();
    StartRockTossOnTargets(targets, user);
}

/* WHAT IT DOES: Starts a rock for each target, with the sound, and prepares the pieces.
 * HOW: The targets follow each other after four frames. The pieces of the broken rock are
 *      prepared once for all rocks.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x004559CA ff7 StartRockTossOnTargets */
void StartRockTossOnTargets(int targets, int user)
{
    ForEachTarget(targets, user, 4, (int)TossRockAtTarget);
    PlayBattleSoundAtActor(355, user, 0);
    PrepareRockTossPieces();
}

/* WHAT IT DOES: Puts the twenty pieces of the rock together and gives each a random way to fly.
 * HOW: Each piece starts without a shift and gets a speed of 600 units a frame in a random
 *      direction.
 * Entry: nothing.
 * Exit: the shifts and speeds of the pieces are set. */
/* @implements 0x004559FF ff7 PrepareRockTossPieces */
void PrepareRockTossPieces(void)
{
    s16 turns[2];
    s16 angleZ;
    int matrix[8];
    s16 i;
    s16 push[2];
    s16 thePushZ;

    for (i = 0; i < 20; i++) {
        rockTossPieceShifts[i].z = 0;
        rockTossPieceShifts[i].y = 0;
        rockTossPieceShifts[i].x = 0;
        push[0] = 0;
        push[1] = 0;
        thePushZ = 600;
        turns[0] = rand();
        turns[1] = rand();
        angleZ = 0;
        PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
        PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)push, (PointWork *)((int)&rockTossPieceSpeeds[0].x + i * 8));
    }
}

/* WHAT IT DOES: Starts the rock at one target.
 * HOW: Notes the last attach part of the attacker and the eleventh of the target as the ends of
 *      the way.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00455AAF ff7 TossRockAtTarget */
void TossRockAtTarget(int targetArg, int user)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunRockToss)];
    GetActorBonePosition(user, battleActorStates[user].attachPart15, (PointWork *)((int)task + 4));
    GetActorBonePosition(targetArg, battleActorStates[targetArg].attachPart10, (PointWork *)((int)task + 12));
    task->otherActor = user;
    task->target = targetArg;
}

/* WHAT IT DOES: Runs the rock at one target.
 * HOW: On the first frame the rock leaves and a puff rises from the hand. On frame 20 ten puffs
 *      fly off the target in random directions, the target shows its hit and the sound of the
 *      blow plays. Ends on frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00455B30 ff7 RunRockToss */
void RunRockToss(void)
{
    s16 turns[2];
    s16 angleZ;
    int curUnused;
    s16 pushStore[2];
    s16 pushZ;
    int matrix[8];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    MovingEffectTask *toss;

    toss = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!toss->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunTossedRock)];
            child->x = toss->x;
            child->y = toss->y;
            child->z = toss->z;
            child->stepX = (toss->stepX - toss->x) / 20;
            child->stepY = (toss->stepY - toss->y) / 20;
            child->stepZ = (toss->stepZ - toss->z) / 20;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRockTossPuff)];
            child->x = toss->x;
            child->y = toss->y;
            child->z = toss->z;
            child->stepX = 0;
            child->stepY = 0xffb0;
            child->stepZ = 0;
        }
        if (toss->frame == 20) {
            for (i = 0; i < 10; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawRockTossPuff)];
                child->x = toss->stepX;
                child->y = toss->stepY;
                child->z = toss->stepZ;
                pushStore[0] = 0;
                pushStore[1] = 0;
                pushZ = 400;
                turns[0] = rand();
                turns[1] = rand();
                angleZ = 0;
                PsxRotMatrixYXZ((EffectScratchVector *)turns, (PsxMatrix *)matrix);
                PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)pushStore, (PointWork *)((int)child + 12));
            }
            ShowTargetHit(toss->target);
            PlayBattleSoundAtActor(20, toss->target, 0);
        }
        toss->frame++;
        if (toss->frame == 30) {
            toss->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of the throw or of the blow.
 * HOW: A sprite that faces the camera at twice its size. It keeps three quarters of its speed
 *      each frame and ends after its last picture. Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00455D86 ff7 DrawRockTossPuff */
void DrawRockTossPuff(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    rockTossPuffAnimation = GetSecondOfSet(4, rockTossSet);
    rockTossPuffTexture = GetSpriteOfSet(4, rockTossSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    rockTossPuffFrame = task->frame;
    rockTossPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&rockTossPuffAnimation, battleOrderingTable + 112, 12, rockTossPacketPointer);
    if (battlePaused) {
    } else {
        task->stepX = task->stepX * 192 / 256;
        task->stepY = task->stepY * 192 / 256;
        task->stepZ = task->stepZ * 192 / 256;
        task->x += task->stepX;
        task->y += task->stepY;
        task->z += task->stepZ;
        if (rockTossPuffAnimation) {
            task->frame++;
            if (task->frame == rockTossPuffAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Moves and draws the rock: it flies in a bow, then bursts.
 * HOW: For 20 frames it flies to the target, tumbling by 128 a frame, in a bow that is 2000
 *      units high. Then, for 8 frames, its faces fly apart and spin while they get darker by 16
 *      a frame. The bursting switches the rock to its blended form and nothing switches it
 *      back. The spread of the pieces is one table for all rocks in the air. Nothing moves
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00455EFB ff7 RunTossedRock */
void RunTossedRock(void)
{
    int spinMatrix[8];
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    int unused;
    s16 time;
    MovingEffectTask *taskNow;
    int curViewMatrix[8];

    taskNow = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (taskNow->frame < 20) {
        rockTossRockAngles = -taskNow->frame * 128;
        PsxRotMatrixYXZ((EffectScratchVector *)&rockTossRockAngles, (PsxMatrix *)matrix);
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)rockTossRockScale);
        *(int *)((char *)placeXY + 2) = taskNow->x;
        *(int *)((char *)placeXY + 6) = taskNow->y - (PsxSin(taskNow->frame * 102) * 0x7d0 >> 12);
        *(int *)((char *)placeZ + 2) = taskNow->z;
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)curViewMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)curViewMatrix);
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(0, rockTossSet));
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(1, rockTossSet));
        SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(2, rockTossSet));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(3, rockTossSet));
        rockTossPacketPointer = (PsxTexturedPacket *)DrawWholeRockModel((RockDrawRequest *)rockTossRockRequest, battleOrderingTable + 112, 12, (int)rockTossPacketPointer);
    } else {
        time = taskNow->frame - 20;
        rockTossRockFlags = 8;
        rockTossRockFade = 128 - time * 16;
        PsxRotMatrixYXZ((EffectScratchVector *)&rockTossRockAngles, (PsxMatrix *)matrix);
        PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)rockTossRockScale);
        *(int *)((char *)placeXY + 2) = taskNow->x;
        *(int *)((char *)placeXY + 6) = taskNow->y;
        *(int *)((char *)placeZ + 2) = taskNow->z;
        PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)curViewMatrix);
        rockTossPieceAngles = time * 256;
        PsxRotMatrixYXZ((EffectScratchVector *)&rockTossPieceAngles, (PsxMatrix *)spinMatrix);
        SetPrimitiveSprite(9, 4, (int)GetSpriteOfSet(0, rockTossSet));
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(1, rockTossSet));
        SetPrimitiveSprite(11, 4, (int)GetSpriteOfSet(2, rockTossSet));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(3, rockTossSet));
        rockTossPacketPointer = DrawBrokenRockModel((RockDrawRequest *)rockTossRockRequest, battleOrderingTable + 112, 12, (int)rockTossPacketPointer, (RockPieceShift *)&rockTossPieceShifts[0].x, (PsxMatrix *)curViewMatrix, (PsxMatrix *)spinMatrix);
    }
    if (battlePaused) {
    } else {
        if (taskNow->frame < 20) {
            taskNow->x += taskNow->stepX;
            taskNow->y += taskNow->stepY;
            taskNow->z += taskNow->stepZ;
        } else {
            MoveRockTossPieces();
        }
        taskNow->frame++;
        if (taskNow->frame == 28) {
            taskNow->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws a model whose faces fly apart, each one turning about its own middle.
 * HOW: For every face it takes the middle of the three corners, makes the corners relative to
 *      it, and adds the shift of the piece to the middle. The textured triangles are drawn
 *      first, then the shaded triangles; the quads that may stand between them are not handled,
 *      the reader only steps over their count. The brightness comes from the face or from the
 *      request.
 * Entry: the request that draws the model, the depth table, the shift of the depth and the
 *        packet place, all three not used; the shifts of the pieces, the matrix of the model
 *        and the matrix that turns the pieces.
 * Exit: the packet after the last one; the shift in the matrix of the pieces is changed. */
/* @implements 0x0045623A ff7 DrawBrokenRockModel */
PsxTexturedPacket *DrawBrokenRockModel(RockDrawRequest *request, int depthTable, int depthShift, int packet, RockPieceShift *pieces, PsxMatrix *modelMatrix, PsxMatrix *pieceMatrix)
{
    int theDepth;
    PsxTurnMatrix *finalMatrix;
    int curUnused;
    PsxTexturedPacket *texturedPacket;
    int i;
    ScratchCorners *curCorners;
    BrokenRockFace *record;
    s16 theGrey;
    int projectionFlags[2];
    PsxTexturedPacket *shadedFace;
    int spare;
    int count;
    PsxShortVector *thirdKept;
    int vertices;
    s16 myTexturePage;
    PsxShortVector *vertexTwo;
    int unused;
    PsxShortVector *first;

    curCorners = GetScratchpad(192);
    finalMatrix = (PsxTurnMatrix *)((int)curCorners + 40);
    vertices = (int)request->model + 4;
    record = (BrokenRockFace *)(vertices + *request->model);
    texturedPacket = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = record->firstCorner;
    *(int *)&record += 2;
    myTexturePage = record->firstCorner & 0x19f | request->texturePage;
    *(int *)&record += 2;
    first = (PsxShortVector *)(vertices + record->firstCorner);
    vertexTwo = (PsxShortVector *)(vertices + record->secondCorner);
    thirdKept = (PsxShortVector *)(vertices + record->thirdCorner);
    for (i = 0; i < count; i++) {
        curCorners->centerX = (first->x + vertexTwo->x + thirdKept->x) / 3;
        curCorners->centerY = (first->y + vertexTwo->y + thirdKept->y) / 3;
        curCorners->centerZ = (first->z + vertexTwo->z + thirdKept->z) / 3;
        curCorners->corner0X = first->x - curCorners->centerX;
        curCorners->corner0Y = first->y - curCorners->centerY;
        curCorners->corner0Z = first->z - curCorners->centerZ;
        curCorners->corner1X = vertexTwo->x - curCorners->centerX;
        curCorners->corner1Y = vertexTwo->y - curCorners->centerY;
        curCorners->corner1Z = vertexTwo->z - curCorners->centerZ;
        curCorners->corner2X = thirdKept->x - curCorners->centerX;
        curCorners->corner2Y = thirdKept->y - curCorners->centerY;
        curCorners->corner2Z = thirdKept->z - curCorners->centerZ;
        pieceMatrix->transX = curCorners->centerX + pieces->x;
        pieceMatrix->transY = curCorners->centerY + pieces->y;
        pieceMatrix->transZ = curCorners->centerZ + pieces->z;
        pieces++;
        PsxCompMatrix(modelMatrix, (char *)pieceMatrix, (PsxMatrixNode *)finalMatrix);
        PsxSetRotMatrix(finalMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)finalMatrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        first = (PsxShortVector *)(vertices + record->nextFirstCorner);
        vertexTwo = (PsxShortVector *)(vertices + record->nextSecondCorner);
        thirdKept = (PsxShortVector *)(vertices + record->nextCornerShared);
        GteStoreFlag(projectionFlags);
        if (!(projectionFlags[0] & 0x60000)) {
            texturedPacket->tag = 0x7000000;
            GteStoreAverageDepth(&theDepth);
            texturedPacket->uv0 = record->textureA;
            texturedPacket->uv1 = record->textureB;
            texturedPacket->uv2 = record->textureC;
            texturedPacket->texturePage = myTexturePage;
            if (request->flags & 0x80) {
                theGrey = record->shade & 0xff;
                texturedPacket->colour = theGrey << 16 | 0x24000000 | theGrey * 256 | theGrey;
            } else {
                theGrey = request->fade;
                texturedPacket->colour = theGrey << 16 | 0x24000000 | theGrey * 256 | theGrey;
            }
            *(u8 *)((char *)texturedPacket + 7) |= request->flags & 8 ? 2 : 0;
            DrawPsxPrimitive((PsxPacket *)texturedPacket);
        }
        *(int *)&record += 16;
    }
    *(int *)&record += 4;
    count = record->firstCorner;
    *(int *)&record += 4;
    shadedFace = texturedPacket;
    first = (PsxShortVector *)(vertices + record->firstCorner);
    vertexTwo = (PsxShortVector *)(vertices + record->secondCorner);
    thirdKept = (PsxShortVector *)(vertices + record->thirdCorner);
    for (i = 0; i < count; i++) {
        curCorners->centerX = (first->x + vertexTwo->x + thirdKept->x) / 3;
        curCorners->centerY = (first->y + vertexTwo->y + thirdKept->y) / 3;
        curCorners->centerZ = (first->z + vertexTwo->z + thirdKept->z) / 3;
        curCorners->corner0X = first->x - curCorners->centerX;
        curCorners->corner0Y = first->y - curCorners->centerY;
        curCorners->corner0Z = first->z - curCorners->centerZ;
        curCorners->corner1X = vertexTwo->x - curCorners->centerX;
        curCorners->corner1Y = vertexTwo->y - curCorners->centerY;
        curCorners->corner1Z = vertexTwo->z - curCorners->centerZ;
        curCorners->corner2X = thirdKept->x - curCorners->centerX;
        curCorners->corner2Y = thirdKept->y - curCorners->centerY;
        curCorners->corner2Z = thirdKept->z - curCorners->centerZ;
        pieceMatrix->transX = curCorners->centerX + pieces->x;
        pieceMatrix->transY = curCorners->centerY + pieces->y;
        pieceMatrix->transZ = curCorners->centerZ + pieces->z;
        pieces++;
        PsxCompMatrix(modelMatrix, (char *)pieceMatrix, (PsxMatrixNode *)finalMatrix);
        PsxSetRotMatrix(finalMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)finalMatrix);
        UpdateGteMatrices();
        GteLoadVertices(curCorners, (TracedPoint *)((int)curCorners + 8), (TracedPoint *)((int)curCorners + 16));
        GteTransformTriangle();
        first = (PsxShortVector *)(vertices + record->nextCornerShared);
        vertexTwo = (PsxShortVector *)(vertices + record->nextShadedSecond);
        thirdKept = (PsxShortVector *)(vertices + record->nextShadedThird);
        GteStoreFlag(projectionFlags);
        if (!(projectionFlags[0] & 0x60000)) {
            shadedFace->tag = 0x6000000;
            GteStoreAverageDepth(&theDepth);
            PsxDpqColour3((ColourBytes *)((int)record + 8), (ColourBytes *)((int)record + 12), (ColourBytes *)((int)record + 16), request->fade, (ColourBytes *)((int)shadedFace + 4), (ColourBytes *)((int)shadedFace + 12), (ColourBytes *)((int)shadedFace + 20));
            *(u8 *)((char *)shadedFace + 7) = request->flags & 8 ? 50 : 48;
            DrawPsxPrimitive((PsxPacket *)shadedFace);
        }
        *(int *)&record += 20;
    }
    return shadedFace;
}

/* WHAT IT DOES: Draws the model of the rock while it is whole.
 * HOW: Goes through the four lists of the model: textured triangles, textured quads, shaded
 *      triangles and shaded quads. The corners of the next face are always read ahead. The
 *      brightness of a textured face comes from the face when flag 0x80 is set, otherwise it is
 *      full.
 * Entry: the request that draws the model, then the depth table, the shift of the depth and the
 *        packet place, which are not used.
 * Exit: the packet after the last one. */
/* @implements 0x00456920 ff7 DrawWholeRockModel */
PsxShadedQuad *DrawWholeRockModel(RockDrawRequest *request, int depthTable, int depthShift, int packet)
{
    int theDepth;
    PsxTexturedPacket *quadPacket;
    int notUsed;
    PsxTexturedPacket *texturedTriangle;
    int i;
    WholeRockFace *thisFace;
    PsxShadedQuad *shadedQuadPacket;
    int myProjectionFlags;
    int oneFacing;
    PsxShadedQuad *shadedTriangle;
    s16 theGrey;
    int spare;
    int count;
    TracedPoint *thirdKept;
    int vertices;
    s16 myTexturePage;
    TracedPoint *vertexTwo;
    int unused;
    ScratchCorners *first;

    vertices = (int)request->model + 4;
    thisFace = (WholeRockFace *)(vertices + *request->model);
    texturedTriangle = (PsxTexturedPacket *)GetPrimitiveBuffer();
    count = thisFace->firstCorner;
    *(int *)&thisFace += 2;
    myTexturePage = thisFace->firstCorner & 0x19f | request->texturePage;
    *(int *)&thisFace += 2;
    first = (ScratchCorners *)(vertices + thisFace->firstCorner);
    vertexTwo = (TracedPoint *)(vertices + thisFace->secondCorner);
    thirdKept = (TracedPoint *)(vertices + thisFace->thirdCorner);
    for (i = 0; i < count; i++) {
        GteLoadVertices(first, vertexTwo, thirdKept);
        GteTransformTriangle();
        first = (ScratchCorners *)(vertices + *(s16 *)((char *)thisFace + 16));
        vertexTwo = (TracedPoint *)(vertices + *(s16 *)((char *)thisFace + 18));
        thirdKept = (TracedPoint *)(vertices + thisFace->nextCornerA);
        GteStoreFlag(&myProjectionFlags);
        if (!(myProjectionFlags & 0x60000)) {
            GteStoreFacing(&oneFacing);
            if (oneFacing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&theDepth);
                texturedTriangle->uv0 = thisFace->textureOrColourA;
                texturedTriangle->uv1 = thisFace->textureOrColourB;
                texturedTriangle->uv2 = *(s16 *)((char *)thisFace + 14);
                texturedTriangle->texturePage = myTexturePage;
                if (request->flags & 0x80) {
                    theGrey = thisFace->shadeOrCorner & 0xff;
                    texturedTriangle->colour = theGrey << 16 | 0x24000000 | theGrey * 256 | theGrey;
                } else {
                    texturedTriangle->colour = 0x24808080;
                }
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&thisFace += 16;
    }
    count = thisFace->firstCorner;
    *(int *)&thisFace += 4;
    quadPacket = texturedTriangle;
    first = (ScratchCorners *)(vertices + thisFace->firstCorner);
    vertexTwo = (TracedPoint *)(vertices + thisFace->secondCorner);
    thirdKept = (TracedPoint *)(vertices + thisFace->thirdCorner);
    for (i = 0; i < count; i++) {
        GteLoadVertices(first, vertexTwo, thirdKept);
        GteTransformTriangle();
        first = (ScratchCorners *)(vertices + thisFace->nextCornerA);
        vertexTwo = (TracedPoint *)(vertices + thisFace->nextCornerB);
        thirdKept = (TracedPoint *)(vertices + thisFace->nextCornerC);
        GteStoreFlag(&myProjectionFlags);
        if (!(myProjectionFlags & 0x60000)) {
            GteStoreFacing(&oneFacing);
            if (oneFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(vertices + thisFace->shadeOrCorner));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                quadPacket->tag = 0x9000000;
                quadPacket->uv0 = thisFace->textureOrColourA;
                quadPacket->uv1 = thisFace->textureOrColourB;
                quadPacket->uv2 = *(s16 *)((char *)thisFace + 14);
                quadPacket->uv3 = thisFace->textureOrColourD;
                quadPacket->texturePage = myTexturePage;
                if (request->flags & 0x80) {
                    theGrey = *(s16 *)((char *)thisFace + 18) & 0xff;
                    quadPacket->colour = theGrey << 16 | 0x2c000000 | theGrey * 256 | theGrey;
                } else {
                    quadPacket->colour = 0x2c808080;
                }
                DrawPsxPrimitive((PsxPacket *)quadPacket);
            }
        }
        *(int *)&thisFace += 20;
    }
    count = thisFace->firstCorner;
    *(int *)&thisFace += 4;
    shadedTriangle = (PsxShadedQuad *)quadPacket;
    first = (ScratchCorners *)(vertices + thisFace->firstCorner);
    vertexTwo = (TracedPoint *)(vertices + thisFace->secondCorner);
    thirdKept = (TracedPoint *)(vertices + thisFace->thirdCorner);
    for (i = 0; i < count; i++) {
        GteLoadVertices(first, vertexTwo, thirdKept);
        GteTransformTriangle();
        first = (ScratchCorners *)(vertices + thisFace->nextCornerA);
        vertexTwo = (TracedPoint *)(vertices + thisFace->nextCornerB);
        thirdKept = (TracedPoint *)(vertices + thisFace->nextCornerC);
        GteStoreFlag(&myProjectionFlags);
        if (!(myProjectionFlags & 0x60000)) {
            GteStoreFacing(&oneFacing);
            if (oneFacing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&theDepth);
                shadedTriangle->colour0 = thisFace->textureOrColourA;
                shadedTriangle->colour1 = thisFace->textureOrColourB;
                shadedTriangle->colour2 = thisFace->textureOrColourD;
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&thisFace += 20;
    }
    count = thisFace->firstCorner;
    *(int *)&thisFace += 4;
    shadedQuadPacket = shadedTriangle;
    first = (ScratchCorners *)(vertices + thisFace->firstCorner);
    vertexTwo = (TracedPoint *)(vertices + thisFace->secondCorner);
    thirdKept = (TracedPoint *)(vertices + thisFace->thirdCorner);
    for (i = 0; i < count; i++) {
        GteLoadVertices(first, vertexTwo, thirdKept);
        GteTransformTriangle();
        first = (ScratchCorners *)(vertices + thisFace->nextCornerC);
        vertexTwo = (TracedPoint *)(vertices + thisFace->nextCornerD);
        thirdKept = (TracedPoint *)(vertices + thisFace->nextCornerE);
        GteStoreFlag(&myProjectionFlags);
        if (!(myProjectionFlags & 0x60000)) {
            GteStoreFacing(&oneFacing);
            if (oneFacing >= 0) {
                GteLoadVertex3((ScratchCorners *)(vertices + thisFace->shadeOrCorner));
                GteTransformVertex3();
                GteStoreAverageDepth(&theDepth);
                shadedQuadPacket->tag = 0x8000000;
                shadedQuadPacket->colour0 = thisFace->textureOrColourA;
                shadedQuadPacket->colour1 = thisFace->textureOrColourB;
                shadedQuadPacket->colour2 = thisFace->textureOrColourD;
                shadedQuadPacket->colour3 = *(int *)((char *)thisFace + 20);
                DrawPsxPrimitive((PsxPacket *)shadedQuadPacket);
            }
        }
        *(int *)&thisFace += 24;
    }
    return shadedQuadPacket;
}

/* WHAT IT DOES: Moves the pieces of the broken rock apart by one frame.
 * HOW: Adds the speed of each of the twenty pieces to its shift.
 * Entry: nothing.
 * Exit: the shifts of the pieces are changed. */
/* @implements 0x00456F17 ff7 MoveRockTossPieces */
void MoveRockTossPieces(void)
{
    s16 piece;

    for (piece = 0; piece < 20; piece++) {
        rockTossPieceShifts[piece].x += rockTossPieceSpeeds[piece].x;
        rockTossPieceShifts[piece].y += rockTossPieceSpeeds[piece].y;
        rockTossPieceShifts[piece].z += rockTossPieceSpeeds[piece].z;
    }
}
