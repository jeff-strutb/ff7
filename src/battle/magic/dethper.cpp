#include "game.h"

/* WHAT IT DOES: Loads the pictures and models for the spell DeSpell.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for one picture twice and three models of the folder magic/dethper with keep kind 0: a
 *      small model, the main model and a light.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005753D0 ff7 LoadDeSpellEffect */
void LoadDeSpellEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !deSpellSet) {
        myDrawingCount = 5;
        drawings = deSpellFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/dethper", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&deSpellSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell DeSpell on the targets.
 * HOW: Loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00575460 ff7 StartDeSpellEffect */
void StartDeSpellEffect(int targets, int user)
{
    LoadDeSpellEffect();
    StartDeSpellOnTargets(targets, user);
}

/* WHAT IT DOES: Starts DeSpell for each target.
 * HOW: Starts the task that gives the effects their packet buffer, and lets the targets begin 6
 *      frames apart. The count of piece sets begins at 0.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x0057547A ff7 StartDeSpellOnTargets */
void StartDeSpellOnTargets(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    ForEachTarget(targets, user, 6, (int)StartDeSpellOnTarget);
    deSpellPieceSets = 0;
}

/* WHAT IT DOES: Starts the main model, the light and the four small models of DeSpell on one
 *      actor, with the sound.
 * HOW: All stand at the body part that effects are aimed at, moved to the camera by the body
 *      radius plus 224, at most 1266. All models get a size of 500, whatever the size of the
 *      actor. The main model takes the next set of piece records, and the speeds of its pieces
 *      are worked out at once.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x005754BD ff7 StartDeSpellOnTarget */
void StartDeSpellOnTarget(int targetArg)
{
    MovingEffectTask *theMainModel;
    ShownEffectTask *curPart;
    int radius;
    int scaledRadius;
    EffectScratchWork *work;
    int size;

    theMainModel = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDeSpellMain)];
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)theMainModel + 4));
    radius = battleActorStates[targetArg].bodyRadius + 224;
    if (radius > 0x4f2) {
        radius = 0x4f2;
    }
    size = 500;
    scaledRadius = size << 12;
    theMainModel->stepX = 0;
    theMainModel->stepY = 48;
    theMainModel->stepZ = radius;
    theMainModel->valueC = scaledRadius / 0x7d0;
    theMainModel->stepD = targetArg;
    theMainModel->target = deSpellPieceSets;
    deSpellPieceSets++;
    curPart = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawDeSpellLight)];
    *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)theMainModel + 4);
    curPart->stepZ = theMainModel->stepZ;
    curPart->valueC = scaledRadius / 675;
    curPart = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunDeSpellSmallModels)];
    *(Block8 *)((char *)curPart + 4) = *(Block8 *)((char *)theMainModel + 4);
    curPart->stepZ = theMainModel->stepZ;
    curPart->valueB = size;
    curPart->valueC = scaledRadius / 0x76c;
    curPart->stepD = 0;
    work = (EffectScratchWork *)GetScratchpad(0);
    work->x = (int)deSpellModel;
    work->pieceRecords = (int)((FlyingPiece *)theMainModel->target);
    BreakDeSpellModel(work);
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)theMainModel + 4)), 134);
}

/* WHAT IT DOES: Fills the piece records from the faces of the main model of DeSpell.
 * HOW: The model begins with the length of its corner list. Behind the list stand the
 *      triangles, then the faces with four corners.
 * Entry: the work area with the model and the number of the piece set.
 * Exit: nothing; the piece records are filled. */
/* @implements 0x00575691 ff7 BreakDeSpellModel */
void BreakDeSpellModel(EffectScratchWork *work)
{
    int corners;
    DeSpellFaceCorners *faces;

    corners = work->x + 4;
    faces = (DeSpellFaceCorners *)(corners + *(int *)work->x);
    work->thirdY = 0;
    faces = BreakDeSpellTriangles(work, corners, (int *)faces);
    faces = BreakDeSpellQuads(work, corners, (int *)faces);
}

/* WHAT IT DOES: Makes one piece record of each triangle of the main model of DeSpell.
 * HOW: The outer product of two edges gives the direction the face looks to; the piece will fly
 *      that way by 384 a frame. Its way so far is set to 0.
 * Entry: the work area, the list of corners, the list of triangles with their number first.
 * Exit: the place behind the triangles; the number of the next piece goes up. */
/* @implements 0x005756EB ff7 BreakDeSpellTriangles */
DeSpellFaceCorners *BreakDeSpellTriangles(EffectScratchWork *work, int corners, int *triangleList)
{
    int ownTriangleCount;
    int setIndex;
    PsxShortVector *thirdCorner;
    int thisPieceIndex;
    PsxShortVector *corner1Held;
    int i;
    PsxShortVector *myCorner0;
    int unused[3];
    DeSpellFaceCorners *face;

    ownTriangleCount = *triangleList & 0xffff;
    thisPieceIndex = work->thirdY;
    setIndex = work->pieceRecords;
    face = (DeSpellFaceCorners *)((int)triangleList + 4);
    for (i = 0; i < ownTriangleCount; i++) {
        myCorner0 = (PsxShortVector *)(corners + face->corner0);
        corner1Held = (PsxShortVector *)(corners + face->corner1);
        thirdCorner = (PsxShortVector *)(corners + face->corner2);
        work->edgeAX = corner1Held->x - thirdCorner->x;
        work->edgeAY = corner1Held->y - thirdCorner->y;
        work->edgeAZ = corner1Held->z - thirdCorner->z;
        work->edgeBX = myCorner0->x - corner1Held->x;
        work->edgeBY = myCorner0->y - corner1Held->y;
        work->edgeBZ = myCorner0->z - corner1Held->z;
        *(s16 *)((char *)deSpellPieces + setIndex * 576 + thisPieceIndex * 24 + 4) = 0;
        *(s16 *)((char *)deSpellPieces + setIndex * 576 + thisPieceIndex * 24 + 2) = 0;
        *(s16 *)((char *)deSpellPieces + setIndex * 576 + thisPieceIndex * 24) = 0;
        PsxOuterProduct12((ScaleWork *)((int)work + 124), (ScaleWork *)((int)work + 140), (EffectScratchWork *)((int)work + 156));
        PsxVectorNormal((EffectScratchWork *)((int)work + 156), (EffectScratchWork *)((int)work + 156));
        *(s16 *)((char *)deSpellPieces + setIndex * 576 + thisPieceIndex * 24 + 8) = work->normalX * 384 >> 12;
        *(s16 *)((char *)deSpellPieces + setIndex * 576 + thisPieceIndex * 24 + 10) = work->normalY * 384 >> 12;
        *(s16 *)((char *)deSpellPieces + setIndex * 576 + thisPieceIndex * 24 + 12) = work->normalZ * 384 >> 12;
        thisPieceIndex++;
        face += 2;
    }
    work->thirdY = thisPieceIndex;
    return face;
}

/* WHAT IT DOES: Makes one piece record of each face with four corners of the main model of
 *      DeSpell.
 * HOW: The same as for the triangles, from the first three corners; only the records of the
 *      faces are 20 bytes long.
 * Entry: the work area, the list of corners, the list of faces with their number first.
 * Exit: the place behind the faces; the number of the next piece goes up. */
/* @implements 0x00575923 ff7 BreakDeSpellQuads */
DeSpellFaceCorners *BreakDeSpellQuads(EffectScratchWork *work, int corners, int *quadList)
{
    int count;
    int thePieceSet;
    int unused;
    PsxShortVector *corner2;
    int pieceIndex;
    PsxShortVector *theCorner1;
    int theI;
    PsxShortVector *corner0;
    int unusedKept[3];
    DeSpellFaceCorners *quad;

    count = *quadList & 0xffff;
    pieceIndex = work->thirdY;
    thePieceSet = work->pieceRecords;
    quad = (DeSpellFaceCorners *)((int)quadList + 4);
    for (theI = 0; theI < count; theI++) {
        corner0 = (PsxShortVector *)(corners + quad->corner0);
        theCorner1 = (PsxShortVector *)(corners + quad->corner1);
        corner2 = (PsxShortVector *)(corners + quad->corner2);
        work->edgeAX = theCorner1->x - corner2->x;
        work->edgeAY = theCorner1->y - corner2->y;
        work->edgeAZ = theCorner1->z - corner2->z;
        work->edgeBX = corner0->x - theCorner1->x;
        work->edgeBY = corner0->y - theCorner1->y;
        work->edgeBZ = corner0->z - theCorner1->z;
        *(s16 *)((char *)deSpellPieces + thePieceSet * 576 + pieceIndex * 24 + 4) = 0;
        *(s16 *)((char *)deSpellPieces + thePieceSet * 576 + pieceIndex * 24 + 2) = 0;
        *(s16 *)((char *)deSpellPieces + thePieceSet * 576 + pieceIndex * 24) = 0;
        PsxOuterProduct12((ScaleWork *)((int)work + 124), (ScaleWork *)((int)work + 140), (EffectScratchWork *)((int)work + 156));
        PsxVectorNormal((EffectScratchWork *)((int)work + 156), (EffectScratchWork *)((int)work + 156));
        *(s16 *)((char *)deSpellPieces + thePieceSet * 576 + pieceIndex * 24 + 8) = work->normalX * 384 >> 12;
        *(s16 *)((char *)deSpellPieces + thePieceSet * 576 + pieceIndex * 24 + 10) = work->normalY * 384 >> 12;
        *(s16 *)((char *)deSpellPieces + thePieceSet * 576 + pieceIndex * 24 + 12) = work->normalZ * 384 >> 12;
        pieceIndex++;
        *(int *)&quad += 20;
    }
    work->thirdY = pieceIndex;
    return quad;
}

/* WHAT IT DOES: Shows the main model of DeSpell, which turns between actor and camera and then
 *      flies to pieces, and shows the hit.
 * HOW: The place is turned round the actor so that it is always on the side of the camera. The
 *      model turns about y by 48 a frame. It lights up in 8 frames and is drawn whole until
 *      frame 32; from frame 33 on its faces are drawn one by one as they fly apart. The screen
 *      flashes grey on frame 31 and clears in 4 frames. The hit shows on frame 44, the task
 *      ends on frame 53. The frame stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00575B5B ff7 RunDeSpellMain */
void RunDeSpellMain(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *effect;
    s16 offset[2];
    s16 distanceZKept;
    int wayX;
    int oneToCameraY;
    int toCameraZWord;
    int oneNotUsed;
    PieceDrawWork *thisWork;
    int sideMatrix[8];
    int modelMatrix[4];
    int thisShiftX[1];
    int ownPlaceYZ[2];
    int spare;
    int turnAxis[4];
    int directionCur[4];
    int angle;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = effect->stepX;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)modelMatrix);
    offset[0] = 0;
    offset[1] = 0;
    distanceZKept = -effect->stepZ;
    wayX = cameraEyeX - effect->x;
    oneToCameraY = 0;
    toCameraZWord = cameraEyeZ - effect->z;
    PsxVectorNormal((EffectScratchWork *)&wayX, (EffectScratchWork *)directionCur);
    angle = AngleBetweenVectors((ScaleWork *)deSpellMainAxis, (ScaleWork *)directionCur, (EffectScratchWork *)turnAxis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)sideMatrix, (EffectScratchWork *)turnAxis);
    PsxMulMatrix0((PsxMatrix *)sideMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    PsxApplyMatrix((PsxMatrix *)sideMatrix, (EffectScratchVector *)offset, (PsxVectorResult *)((char *)thisShiftX + 2));
    *(int *)((char *)thisShiftX + 2) += effect->x;
    *(int *)((char *)ownPlaceYZ + 2) += effect->y;
    *(int *)((char *)ownPlaceYZ + 6) += effect->z;
    scaleZ = effect->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    if (effect->frame < 33) {
        request = (ModelDrawRequest *)GetScratchpad(0);
        request->model = GetDrawingOfSet(3, deSpellSet);
        request->flags = 8;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 32;
        request->palette = 0;
        if (effect->frame < 8) {
            request->fade -= (8 - effect->frame) * 16;
        }
        effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    } else {
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 1, (int)GetSpriteOfSet(0, deSpellSet));
        SetPrimitiveSprite(11, 1, (int)GetSpriteOfSet(1, deSpellSet));
        thisWork = (PieceDrawWork *)GetScratchpad(0);
        thisWork->model = (DrawingList *)deSpellModel;
        thisWork->orderingTable = battleOrderingTable + 112;
        thisWork->depthShift = 12;
        thisWork->packet = (PsxFacePacket *)GetPrimitiveBuffer();
        thisWork->pieces = (FlyingPiece *)(effect->target);
        effectPacketPointer = DrawDeSpellPieces(thisWork, effect->frame - 33);
    }
    if (effect->frame >= 53) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (effect->frame == 44) {
            ShowTargetHit(effect->stepD);
        }
        if (effect->frame == 31) {
            FadeScreenToWhite(1);
        }
        if (effect->frame == 32) {
            FadeScreenFromWhite(4);
        }
        effect->stepX += effect->stepY;
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws all pieces of the main model of DeSpell while they fly apart.
 * HOW: Finds the faces behind the list of corners, keeps the texture page, starts again at
 *      piece 0 and draws the triangles, then the faces with four corners.
 * Entry: the work area, the frames since the model broke.
 * Exit: the next free packet. */
/* @implements 0x00575F27 ff7 DrawDeSpellPieces */
PsxTexturedPacket *DrawDeSpellPieces(PieceDrawWork *work, int frame)
{
    int corners;
    int *faces;

    corners = (int)work->model + 4;
    faces = (int *)(corners + *(int *)work->model);
    work->textureBits = *faces & ~0xffff;
    work->pieceIndex = 0;
    faces = DrawDeSpellTriangles(work, corners, faces, frame);
    faces = DrawDeSpellQuads(work, corners, faces, frame);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Moves and draws the triangles of the broken model of DeSpell.
 * HOW: All corners of a piece are shifted by the way it has flown; the way grows by the speed
 *      of the piece, not while the battle is paused. From frame 4 on the colour falls by 10 a
 *      frame until it is black.
 * Entry: the work area, the list of corners, the list of triangles with their number first, the
 *        frames since the model broke.
 * Exit: the place behind the triangles; the number of the next piece and the piece records have
 *        changed. */
/* @implements 0x00575F9F ff7 DrawDeSpellTriangles */
int *DrawDeSpellTriangles(PieceDrawWork *work, int corners, int *triangleList, int frame)
{
    int ownTriangleCount;
    int ownUnused;
    int setIndex;
    int pieceIndexNow;
    int index;
    s16 flownZ;
    s16 flownY;
    PsxFacePacket *myPacket;
    s16 flownX;
    DeSpellTriangle *face;
    int unusedShift;
    int colourHere;

    ownTriangleCount = *triangleList & 0xffff;
    pieceIndexNow = work->pieceIndex;
    setIndex = (int)work->pieces;
    unusedShift = 14 - work->depthShift;
    if (frame >= 4) {
        colourHere = (frame - 4) * 0xa0a0a;
        if (colourHere > 0x808080) {
            colourHere = 0x808080;
        }
        colourHere = 0x808080 - colourHere | 0x26000000;
    } else {
        colourHere = 0x26808080;
    }
    face = (DeSpellTriangle *)((int)triangleList + 4);
    myPacket = work->packet;
    for (index = 0; index < ownTriangleCount; index++, pieceIndexNow++, face++) {
        *(Block8 *)((char *)work + 180) = *(Block8 *)((char *)corners + face->corner0);
        *(Block8 *)((char *)work + 188) = *(Block8 *)((char *)corners + face->corner1);
        *(Block8 *)((char *)work + 196) = *(Block8 *)((char *)corners + face->corner2);
        *(int *)&flownX = *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24);
        *(int *)&flownY = *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 2);
        *(int *)&flownZ = *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 4);
        if (!battlePaused) {
            *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24) += *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 8);
            *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 2) += *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 10);
            *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 4) += *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 12);
        }
        work->corner0Pad += flownX;
        work->corner1X += flownY;
        work->corner1Y += flownZ;
        work->corner1Pad += flownX;
        work->corner2X += flownY;
        work->corner2Y += flownZ;
        work->corner2Pad += flownX;
        work->corner3X += flownY;
        work->corner3Y += flownZ;
        GteLoadVertices((ScratchCorners *)((int)work + 180), (TracedPoint *)((int)work + 188), (TracedPoint *)((int)work + 196));
        GteTransformTriangle();
        myPacket->tag = myPacket->tag & 0xffffff | 0x7000000;
        *(u8 *)((char *)myPacket + 7) = 36;
        myPacket->colour = colourHere;
        myPacket->uv1 = face->uv1 | work->textureBits;
        myPacket->uv0 = face->uv0;
        myPacket->uv2 = face->uv2;
        GteStoreFacing((int *)((int)work + 20));
        GteStoreAverageDepth((int *)((int)work + 28));
        DrawPsxPrimitive((PsxPacket *)myPacket);
    }
    work->pieceIndex = pieceIndexNow;
    return (int *)face;
}

/* WHAT IT DOES: Moves and draws the faces with four corners of the broken model of DeSpell.
 * HOW: The same as for the triangles, but these faces are see-through and the fourth corner is
 *      transformed by itself.
 * Entry: the work area, the list of corners, the list of faces with their number first, the
 *        frames since the model broke.
 * Exit: the place behind the faces; the number of the next piece and the piece records have
 *        changed. */
/* @implements 0x0057637D ff7 DrawDeSpellQuads */
int *DrawDeSpellQuads(PieceDrawWork *work, int corners, int *quadList, int frame)
{
    int myQuadCount;
    int ownUnused;
    int setIndex;
    int pieceIndexNow;
    int index;
    s16 flownZ;
    s16 flownY;
    PsxFacePacket *myPacket;
    s16 flownX;
    DeSpellQuad *face;
    int unusedShift;
    int colourHere;

    myQuadCount = *quadList & 0xffff;
    pieceIndexNow = work->pieceIndex;
    setIndex = (int)work->pieces;
    unusedShift = 14 - work->depthShift;
    if (frame >= 4) {
        colourHere = (frame - 4) * 0xa0a0a;
        if (colourHere > 0x808080) {
            colourHere = 0x808080;
        }
        colourHere = 0x808080 - colourHere | 0x2e000000;
    } else {
        colourHere = 0x2e808080;
    }
    face = (DeSpellQuad *)((int)quadList + 4);
    myPacket = work->packet;
    for (index = 0; index < myQuadCount; index++, pieceIndexNow++, face++) {
        *(Block8 *)((char *)work + 180) = *(Block8 *)((char *)corners + face->corner0);
        *(Block8 *)((char *)work + 188) = *(Block8 *)((char *)corners + face->corner1);
        *(Block8 *)((char *)work + 196) = *(Block8 *)((char *)corners + face->corner2);
        *(Block8 *)((char *)work + 204) = *(Block8 *)((char *)corners + face->corner3);
        *(int *)&flownX = *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24);
        *(int *)&flownY = *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 2);
        *(int *)&flownZ = *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 4);
        if (!battlePaused) {
            *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24) += *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 8);
            *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 2) += *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 10);
            *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 4) += *(s16 *)((char *)deSpellPieces + setIndex * 576 + pieceIndexNow * 24 + 12);
        }
        work->corner0Pad += flownX;
        work->corner1X += flownY;
        work->corner1Y += flownZ;
        work->corner1Pad += flownX;
        work->corner2X += flownY;
        work->corner2Y += flownZ;
        work->corner2Pad += flownX;
        work->corner3X += flownY;
        work->corner3Y += flownZ;
        work->corner3Pad += flownX;
        work->centerX += flownY;
        work->centerY += flownZ;
        GteLoadVertices((ScratchCorners *)((int)work + 180), (TracedPoint *)((int)work + 188), (TracedPoint *)((int)work + 196));
        GteTransformTriangle();
        myPacket->tag = myPacket->tag & 0xffffff | 0x9000000;
        *(u8 *)((char *)myPacket + 7) = 44;
        myPacket->colour = colourHere;
        myPacket->uv1 = face->uv1 | work->textureBits;
        myPacket->uv0 = face->uv0;
        myPacket->uv2 = face->uv2;
        myPacket->uv3 = face->uv3;
        GteStoreFacing((int *)((int)work + 20));
        GteLoadVertex3((ScratchCorners *)((int)work + 204));
        GteTransformVertex3();
        GteStoreAverageDepth((int *)((int)work + 28));
        DrawPsxPrimitive((PsxPacket *)myPacket);
    }
    work->pieceIndex = pieceIndexNow;
    return (int *)face;
}

/* WHAT IT DOES: Draws the light behind the models of DeSpell.
 * HOW: Its place is turned round the actor to the side of the camera, and it faces the camera.
 *      It comes out of black in 8 frames, goes back to black from frame 43 on, and the task
 *      ends on frame 51.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005767EA ff7 DrawDeSpellLight */
void DrawDeSpellLight(void)
{
    int notUsed[2];
    ShownEffectTask *effect;
    s16 place[2];
    s16 placeZ;
    int wayX;
    int oneToCameraY;
    int toCameraZWord;
    int spare;
    int sideMatrix[8];
    int turnAxis[4];
    int directionCur[4];
    int angle;
    ModelDrawRequest *request;
    int unused[4];

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    place[0] = 0;
    place[1] = 0;
    placeZ = -effect->stepZ;
    wayX = cameraEyeX - effect->x;
    oneToCameraY = 0;
    toCameraZWord = cameraEyeZ - effect->z;
    PsxVectorNormal((EffectScratchWork *)&wayX, (EffectScratchWork *)directionCur);
    angle = AngleBetweenVectors((ScaleWork *)deSpellLightAxis, (ScaleWork *)directionCur, (EffectScratchWork *)turnAxis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)sideMatrix, (EffectScratchWork *)turnAxis);
    PsxApplyMatrixSV((PsxMatrix *)sideMatrix, (EffectScratchVector *)place, (PointWork *)place);
    place[0] += effect->x;
    place[1] += effect->y;
    placeZ += effect->z;
    PlaceScaledBillboard((EffectScratchVector *)place, effect->valueC, 0);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(4, deSpellSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (effect->frame < 8) {
        request->fade = (8 - effect->frame) * 512;
    } else if (effect->frame >= 43) {
        request->fade = (effect->frame - 43) * 512;
    }
    if (request->fade > 0x1000) {
        request->fade = 0x1000;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 51) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        effect->frame++;
    }
}

/* WHAT IT DOES: Starts the four small models of DeSpell one after the other.
 * HOW: They begin on frames 12, 16, 20 and 24, each a quarter turn further round the main model
 *      and three quarters of its size away from the middle. The lives are measured so that all
 *      four end on the same frame. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005769F4 ff7 RunDeSpellSmallModels */
void RunDeSpellSmallModels(void)
{
    ShownEffectTask *effect;
    MovingEffectTask *smallModel;

    if (battlePaused) {
    } else {
        effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (effect->frame == deSpellSmallStarts[effect->stepD] && effect->stepD < 4) {
            smallModel = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawDeSpellSmallModel)];
            *(Block8 *)((char *)smallModel + 4) = *(Block8 *)((char *)effect + 4);
            smallModel->stepX = effect->stepD * 0x400;
            smallModel->stepY = 128;
            smallModel->stepZ = effect->stepZ;
            smallModel->valueB = (effect->valueB >> 1) + (effect->valueB >> 2);
            smallModel->valueC = effect->valueC;
            smallModel->stepC = effect->valueB >> 3;
            smallModel->valueD = 24 - deSpellSmallStarts[effect->stepD] + 26;
            smallModel->stepD = effect->stepD;
            effect->stepD++;
        }
        if (effect->stepD >= 4) {
            effect->state = 0xffff;
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws one of the four small models of DeSpell.
 * HOW: Its place is turned about z by its own angle and then round the actor to the side of the
 *      camera. It lights up in 8 frames and fades in its last 8. In its last 17 frames it goes
 *      round by 128 a frame and moves outwards.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00576B46 ff7 DrawDeSpellSmallModel */
void DrawDeSpellSmallModel(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *effect;
    s16 offset[2];
    s16 distanceZKept;
    int wayX;
    int oneToCameraY;
    int toCameraZWord;
    int oneNotUsed;
    int sideMatrix[8];
    int modelMatrix[4];
    int thisShiftX[1];
    int ownPlaceYZ[2];
    int spare;
    int turnAxis[4];
    int directionCur[4];
    int angle;
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = 0;
    angleZ = effect->stepX;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)modelMatrix);
    offset[0] = 0;
    offset[1] = -effect->valueB;
    distanceZKept = -effect->stepZ;
    PsxApplyMatrixSV((PsxMatrix *)modelMatrix, (EffectScratchVector *)offset, (PointWork *)offset);
    wayX = cameraEyeX - effect->x;
    oneToCameraY = 0;
    toCameraZWord = cameraEyeZ - effect->z;
    PsxVectorNormal((EffectScratchWork *)&wayX, (EffectScratchWork *)directionCur);
    angle = AngleBetweenVectors((ScaleWork *)deSpellSmallAxis, (ScaleWork *)directionCur, (EffectScratchWork *)turnAxis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)sideMatrix, (EffectScratchWork *)turnAxis);
    PsxMulMatrix0((PsxMatrix *)sideMatrix, (PsxMatrix *)modelMatrix, (PsxTurnMatrix *)modelMatrix);
    PsxApplyMatrix((PsxMatrix *)sideMatrix, (EffectScratchVector *)offset, (PsxVectorResult *)((char *)thisShiftX + 2));
    *(int *)((char *)thisShiftX + 2) += effect->x;
    *(int *)((char *)ownPlaceYZ + 2) += effect->y;
    *(int *)((char *)ownPlaceYZ + 6) += effect->z;
    scaleZ = effect->valueC;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)modelMatrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)modelMatrix, (PsxMatrixNode *)modelMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(2, deSpellSet);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (effect->frame < 8) {
        request->fade -= (8 - effect->frame) * 16;
    } else if (effect->frame >= effect->valueD - 8) {
        request->fade -= (effect->frame - (effect->valueD - 8)) * 16;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= effect->valueD) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (effect->frame >= effect->valueD - 17) {
            effect->stepX += effect->stepY;
            effect->valueB += effect->stepC;
        }
        effect->frame++;
    }
}
