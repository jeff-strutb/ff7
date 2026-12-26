#include "game.h"

/* WHAT IT DOES: Loads the model for the spell DeBarrier.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the one model of the folder magic/debaria, a light, with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x00578490 ff7 LoadDeBarrierEffect */
void LoadDeBarrierEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !deBarrierSet) {
        myDrawingCount = 1;
        drawings = deBarrierFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/debaria", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&deBarrierSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell DeBarrier on the targets.
 * HOW: Loads the model if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x00578520 ff7 StartDeBarrierEffect */
void StartDeBarrierEffect(int targets, int user)
{
    LoadDeBarrierEffect();
    StartDeBarrierOnTargets(targets, user);
}

/* WHAT IT DOES: Starts DeBarrier for each target.
 * HOW: Starts the task that gives the effects their packet buffer, and lets the targets begin 3
 *      frames apart. The count of piece sets begins at 0.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x0057853A ff7 StartDeBarrierOnTargets */
void StartDeBarrierOnTargets(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    ForEachTarget(targets, user, 3, (int)StartDeBarrierOnTarget);
    deBarrierPieceSets = 0;
}

/* WHAT IT DOES: Starts the breaking wall and the flash of DeBarrier on one actor, with its
 *      sound.
 * HOW: Both stand away from the body part that effects are aimed at, by the radius of the body
 *      plus 224, at most 1900, along the turn of the actor; the flash 250 further. Their size
 *      follows the same length, at most 1266. The wall takes the next set of piece records and
 *      is broken into its triangles at once.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x0057857D ff7 StartDeBarrierOnTarget */
void StartDeBarrierOnTarget(int target)
{
    MovingEffectTask *flash;
    MovingEffectTask *wall;
    int curScaledRadius;
    EffectScratchWork *work;
    int distance;

    flash = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDeBarrierFlash)];
    wall = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunDeBarrierWall)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)flash + 4));
    *(Block8 *)((char *)wall + 4) = *(Block8 *)((char *)flash + 4);
    wall->stepX = battleActorStates[target].turnY;
    flash->stepX = wall->stepX;
    distance = battleActorStates[target].bodyRadius + 224;
    if (distance > 0x76c) {
        distance = 0x76c;
    }
    wall->stepY = distance;
    flash->stepY = distance;
    flash->stepY += 250;
    if (distance > 0x4f2) {
        distance = 0x4f2;
    }
    curScaledRadius = distance << 12;
    flash->stepZ = curScaledRadius / 375;
    wall->stepZ = curScaledRadius / 500;
    wall->valueB = target;
    wall->valueC = deBarrierPieceSets;
    deBarrierPieceSets++;
    work = (EffectScratchWork *)GetScratchpad(0);
    work->x = (int)deBarrierWallModel;
    work->pieceRecords = (int)((FlyingPiece *)wall->valueC);
    BreakDeBarrierWall(work);
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)flash + 4)), 127);
}

/* WHAT IT DOES: Fills the piece records from the triangles of the wall of DeBarrier.
 * HOW: The model begins with the length of its corner list; the triangles stand behind the list
 *      and one more word.
 * Entry: the work area with the model and the number of the piece set.
 * Exit: nothing; the piece records are filled. */
/* @implements 0x0057871A ff7 BreakDeBarrierWall */
void BreakDeBarrierWall(EffectScratchWork *work)
{
    int cornerList;
    DeBarrierTriangle *triangle;

    cornerList = work->x + 4;
    triangle = (DeBarrierTriangle *)(cornerList + *(int *)work->x);
    work->thirdY = 0;
    triangle++;
    triangle = BreakDeBarrierTriangles(work, cornerList, (int *)triangle);
}

/* WHAT IT DOES: Makes one piece record of each triangle of the wall of DeBarrier.
 * HOW: The middle is the mean of the three corners. The square of its z over 25000 makes a
 *      piece start sooner and fly faster. The turns about x and z get a random step of up to 84
 *      to either side; the turn about y stays 0.
 * Entry: the work area, the list of corners, the list of triangles with their number first.
 * Exit: the place behind the triangles; the number of the next piece goes up. */
/* @implements 0x00578766 ff7 BreakDeBarrierTriangles */
DeBarrierTriangle *BreakDeBarrierTriangles(EffectScratchWork *work, int corners, int *triangleList)
{
    int ownTriangleCount;
    int setIndex;
    int thisShift;
    int delayDivisor;
    int randomBits;
    int thisPieceIndex;
    int i;
    PsxShortVector *vertex;
    int sumZ;
    int sumY;
    int sumX;
    DeBarrierTriangle *face;

    ownTriangleCount = *triangleList;
    thisPieceIndex = work->thirdY;
    thisShift = 12;
    setIndex = work->pieceRecords;
    face = (DeBarrierTriangle *)((int)triangleList + 4);
    delayDivisor = 0x61a8;
    for (i = 0; i < ownTriangleCount; i++) {
        vertex = (PsxShortVector *)(corners + face->corner0);
        sumX = vertex->x;
        sumY = vertex->y;
        sumZ = vertex->z;
        vertex = (PsxShortVector *)(corners + face->corner1);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        vertex = (PsxShortVector *)(corners + face->corner2);
        sumX += vertex->x;
        sumY += vertex->y;
        sumZ += vertex->z;
        sumX /= 3;
        sumY /= 3;
        sumZ /= 3;
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24) = sumX;
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 2) = sumY;
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 4) = sumZ;
        sumZ = sumZ * sumZ / delayDivisor;
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 6) = 10 - sumZ;
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 14) = 0;
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 12) = 0;
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 10) = 0;
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 8) = 0;
        randomBits = rand();
        if (randomBits & 0x800) {
            *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 16) = (randomBits & 7) * 12;
        } else {
            *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 16) = -((randomBits & 7) * 12);
        }
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 18) = 0;
        if (randomBits & 0x204080) {
            *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 20) = (randomBits >> 3 & 7) * 12;
        } else {
            *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 20) = -((randomBits >> 3 & 7) * 12);
        }
        *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPieceIndex * 24 + 22) = (sumZ + 8) * ((randomBits & 3) + 8);
        thisPieceIndex++;
        *(int *)&face += 20;
    }
    work->thirdY = thisPieceIndex;
    return face;
}

/* WHAT IT DOES: Draws the wall of DeBarrier while it breaks into triangles, and shows the hit.
 * HOW: Turns the wall as the actor is turned, puts it away from the actor and scales it. The
 *      hit shows on frame 22, the task ends on frame 30. The frame stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00578A87 ff7 RunDeBarrierWall */
void RunDeBarrierWall(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *effect;
    s16 offset[2];
    s16 thisOffsetZ;
    PieceDrawWork *work;
    int matrixKept[4];
    int shiftX[1];
    int shiftYZ[2];
    int unusedKept[6];

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    PsxSetFarColour(0, 0, 0);
    work = (PieceDrawWork *)GetScratchpad(0);
    work->model = (DrawingList *)deBarrierWallModel;
    work->orderingTable = battleOrderingTable + 112;
    work->depthShift = 12;
    work->packet = (PsxFacePacket *)GetPrimitiveBuffer();
    work->pieces = (FlyingPiece *)(effect->valueC);
    theTurn[0] = 0;
    theTurn[1] = effect->stepX;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrixKept);
    offset[0] = 0;
    offset[1] = 0;
    thisOffsetZ = -effect->stepY;
    PsxApplyMatrix((PsxMatrix *)matrixKept, (EffectScratchVector *)offset, (PsxVectorResult *)((char *)shiftX + 2));
    *(int *)((char *)shiftX + 2) += effect->x;
    *(int *)((char *)shiftYZ + 2) += effect->y;
    *(int *)((char *)shiftYZ + 6) += effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrixKept, (PsxMatrixNode *)((int)work + 48));
    work->scaleC = effect->stepZ;
    work->scaleB = work->scaleC;
    work->scaleA = work->scaleB;
    PsxScaleMatrix((PsxMatrix *)((int)work + 48), (ScaleWork *)((int)work + 108));
    effectPacketPointer = DrawDeBarrierWall(work, effect->frame);
    if (effect->frame >= 30) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (effect->frame == 22) {
            ShowTargetHit(effect->valueB);
        }
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws all pieces of the wall of DeBarrier.
 * HOW: Finds the triangles behind the list of corners, keeps the texture page and starts again
 *      at piece 0.
 * Entry: the work area, the frame.
 * Exit: the next free packet. */
/* @implements 0x00578C35 ff7 DrawDeBarrierWall */
PsxTexturedPacket *DrawDeBarrierWall(PieceDrawWork *work, int frame)
{
    int corners;
    int *triangleList;

    corners = (int)work->model + 4;
    triangleList = (int *)(corners + *(int *)work->model);
    work->textureBits = *triangleList & ~0xffff;
    work->pieceIndex = 0;
    triangleList += 2;
    triangleList = DrawDeBarrierTriangles(work, corners, triangleList, frame);
    return (PsxTexturedPacket *)work->packet;
}

/* WHAT IT DOES: Moves and draws the triangles of the wall of DeBarrier.
 * HOW: A piece is skipped until its delay has passed and once it has flown for 18 frames. Its
 *      corners are taken from its middle, so that it turns about itself; it moves along z. The
 *      light of the three corner colours comes from a list by the frames flown: it rises
 *      quickly, stays, and falls. The pieces stand still while the battle is paused.
 * Entry: the work area, the list of corners, the list of triangles with their number first, the
 *        frame.
 * Exit: the place behind the triangles; the number of the next piece and the piece records have
 *        changed. */
/* @implements 0x00578C9B ff7 DrawDeBarrierTriangles */
int *DrawDeBarrierTriangles(PieceDrawWork *work, int corners, int *triangleList, int frame)
{
    int ownTriangleCount;
    int thisFade;
    int setIndex;
    int notUsed;
    int thisPiece;
    int i;
    int myScale;
    PsxPacket *trianglePacket;
    PsxShortVector *curTriangle;
    int shift;
    int unused;

    ownTriangleCount = *triangleList;
    thisPiece = work->pieceIndex;
    setIndex = (int)work->pieces;
    shift = 14 - work->depthShift;
    myScale = work->scaleA;
    curTriangle = (PsxShortVector *)((int)triangleList + 4);
    trianglePacket = (PsxPacket *)work->packet;
    for (i = 0; i < ownTriangleCount; i++, thisPiece++, *(int *)&curTriangle += 20) {
        if (*(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 14) >= 18) {
            continue;
        }
        if (*(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 6) >= frame) {
            continue;
        }
        *(Block8 *)((char *)work + 180) = *(Block8 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24);
        *(Block8 *)((char *)work + 148) = *(Block8 *)((char *)corners + *(u16 *)&curTriangle->x);
        work->triangleAX -= work->corner0Pad;
        work->triangleAY -= work->corner1X;
        work->triangleAZ -= work->corner1Y;
        *(Block8 *)((char *)work + 156) = *(Block8 *)((char *)corners + *(u16 *)&curTriangle->y);
        work->triangleBX -= work->corner0Pad;
        work->triangleBY -= work->corner1X;
        work->triangleBZ -= work->corner1Y;
        *(Block8 *)((char *)work + 164) = *(Block8 *)((char *)corners + *(u16 *)&curTriangle->z);
        work->triangleCX -= work->corner0Pad;
        work->originX -= work->corner1X;
        work->originY -= work->corner1Y;
        work->offsetB = work->corner0Pad;
        work->offsetC = work->corner1X;
        work->offsetD = work->corner1Y;
        if (*(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 6) < frame) {
            work->offsetD += *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 18);
            if (!battlePaused) {
                *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 8) += *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 16);
                *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 12) += *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 20);
                *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 18) += *(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 22);
                (*(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 14))++;
            }
        }
        BuildDeBarrierPieceTurn((PsxShortVector *)((int)&deBarrierPieces[0].turnX + setIndex * 0x600 + thisPiece * 24), (DeBarrierTurnMatrix *)((int)work + 78), (int)work + 108);
        PsxCompMatrix((PsxMatrix *)((int)work + 48), (char *)((int)work + 78), (PsxMatrixNode *)((int)work + 78));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)work + 78));
        PsxSetTransMatrix((PsxMatrixNode *)((int)work + 78));
        UpdateGteMatrices();
        GteLoadVertices((ScratchCorners *)((int)work + 148), (TracedPoint *)((int)work + 156), (TracedPoint *)((int)work + 164));
        GteTransformTriangle();
        trianglePacket->tag = trianglePacket->tag & 0xffffff | 0x6000000;
        trianglePacket->code = 48;
        thisFade = deBarrierPieceFade[*(s16 *)((char *)deBarrierPieces + setIndex * 1536 + thisPiece * 24 + 14)];
        GteStoreFacing((int *)((int)work + 20));
        GteStoreAverageDepth((int *)((int)work + 28));
        PsxDpqColour3((ColourBytes *)((int)curTriangle + 8), (ColourBytes *)((int)curTriangle + 12), (ColourBytes *)((int)curTriangle + 16), thisFade, (ColourBytes *)((int)trianglePacket + 4), (ColourBytes *)((int)trianglePacket + 12), (ColourBytes *)((int)trianglePacket + 20));
        trianglePacket->code = 50;
        DrawPsxPrimitive(trianglePacket);
    }
    work->pieceIndex = thisPiece;
    return (int *)curTriangle;
}

/* WHAT IT DOES: Makes the turn matrix of one piece of the wall of DeBarrier.
 * HOW: Joins the turns about z, y and x with the sine and cosine of this effect, in numbers of
 *      1/4096.
 * Entry: the three angles, the place for the matrix, a scale that is not used.
 * Exit: the nine numbers of the matrix are set. */
/* @implements 0x005791C7 ff7 BuildDeBarrierPieceTurn */
void BuildDeBarrierPieceTurn(PsxShortVector *angles, DeBarrierTurnMatrix *matrix, int scale)
{
    int sinZSinY;
    int thisCosZSinY;
    int sineZ;
    int thisCosZ;
    int sineY;
    int cosineY;
    int sinX;
    int theCosX;

    theCosX = DeBarrierCosine(angles->x);
    cosineY = DeBarrierCosine(angles->y);
    thisCosZ = DeBarrierCosine(angles->z);
    sinX = DeBarrierSine(angles->x);
    sineY = -DeBarrierSine(angles->y);
    sineZ = DeBarrierSine(angles->z);
    thisCosZSinY = thisCosZ * sineY >> 12;
    sinZSinY = sineZ * sineY >> 12;
    matrix->m00 = thisCosZ * cosineY >> 12;
    matrix->m10 = (sineZ * theCosX >> 12) - (thisCosZSinY * sinX >> 12);
    matrix->m20 = (sineZ * sinX >> 12) + (thisCosZSinY * theCosX >> 12);
    matrix->m01 = -sineZ * cosineY >> 12;
    matrix->m11 = (thisCosZ * theCosX >> 12) + (sinZSinY * sinX >> 12);
    matrix->m21 = (thisCosZ * sinX >> 12) - (sinZSinY * theCosX >> 12);
    matrix->m02 = -sineY;
    matrix->m12 = -cosineY * sinX >> 12;
    matrix->m22 = cosineY * theCosX >> 12;
}

/* WHAT IT DOES: Gives the sine of an angle as a number of 1/4096.
 * HOW: A full turn is 4096. Reads a table of a quarter turn and turns it round for the other
 *      three. In the third quarter the table is addressed from 0x800 entries before its start.
 * Entry: the angle.
 * Exit: the sine. */
/* @implements 0x00579324 ff7 DeBarrierSine */
int DeBarrierSine(int angle)
{
    angle &= 0xfff;
    return angle < 0x800 ? (s16)(angle < 0x400 ? deBarrierSines[angle] : deBarrierSines[0x800 - angle]) : angle < 0xc00 ? -deBarrierSinesFrom800[angle] : -deBarrierSines[0x1000 - angle];
}

/* WHAT IT DOES: Gives the cosine of an angle as a number of 1/4096.
 * HOW: A full turn is 4096. Reads the same table of a quarter turn as the sine. In the second
 *      and the last quarter the table is addressed from 0x400 and 0xC00 entries before its
 *      start.
 * Entry: the angle.
 * Exit: the cosine. */
/* @implements 0x005793B2 ff7 DeBarrierCosine */
int DeBarrierCosine(int angle)
{
    angle &= 0xfff;
    return angle < 0x800 ? angle < 0x400 ? deBarrierSines[0x400 - angle] : -deBarrierSinesFrom400[angle] : angle < 0xc00 ? -deBarrierSines[0xc00 - angle] : deBarrierSinesFromC00[angle];
}

/* WHAT IT DOES: Draws the short flash of DeBarrier and lights up the screen for a moment.
 * HOW: The light faces the camera, away from the actor by its distance. It has half its size on
 *      frame 0, all of it on frames 1 and 2, and half on frame 3, after which the task ends.
 *      The grey over the screen comes on frame 1 and goes on frame 2.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057943D ff7 RunDeBarrierFlash */
void RunDeBarrierFlash(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *effect;
    s16 place[2];
    s16 placeZ;
    int unused[8];
    int matrixSpace[10];
    ModelDrawRequest *request;
    s16 scale;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = effect->stepX;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrixSpace);
    place[0] = 0;
    place[1] = 0;
    placeZ = -effect->stepY;
    PsxApplyMatrixSV((PsxMatrix *)matrixSpace, (EffectScratchVector *)place, (PointWork *)place);
    place[0] += effect->x;
    place[1] += effect->y;
    placeZ += effect->z;
    switch (effect->frame) {
    case 0:
        scale = effect->stepZ >> 1;
        break;
    case 1:
    case 2:
        scale = effect->stepZ;
        break;
    case 3:
        scale = effect->stepZ >> 1;
        break;
    default:
        scale = 0;
    }
    PlaceScaledBillboard((EffectScratchVector *)place, scale, 0);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(0, deBarrierSet);
    request->flags = 136;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (effect->frame >= 3) {
        effect->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (effect->frame == 1) {
            FadeScreenToWhite(1);
        }
        if (effect->frame == 2) {
            FadeScreenFromWhite(1);
        }
        effect->frame++;
    }
}
