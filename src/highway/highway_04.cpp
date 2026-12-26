/* @flags /Od /Ob1 /GX */
#include "game.h"

/* One of the 80 pieces the road is built from. */
struct HighwayPieceObject {
    char _00[176];

    HighwayPieceObject();
};

/* The pictures of the road and of its sides. */
struct HighwayPictureObject {
    char _00[32];

    HighwayPictureObject(int *names, int count);
    ~HighwayPictureObject();
};

/* What the road owns, as it is made. */
struct RoadParts {
    HighwayPictureObject *pictures;
    HighwayPictureObject *morePictures;
    void *tracks;
    HighwayPieceObject *pieces;
    int course;
};

extern int highwayRoadPictures[];
extern int highwayWallPictures[];

/* WHAT IT DOES: Sets one piece of the road to empty.
 * HOW: Clears place, angles, course values, the ten picture numbers and the twenty objects, and
 *      sets the matrix to the identity.
 * Entry: nothing.
 * Exit: returns this. */
/* @implements 0x00656980 ff7 Object::InitHighwayPiece */
HighwayPieceStart *Object::InitHighwayPiece(void)
{
    int i;

    ((HighwayPieceStart *)this)->placeX = 0;
    ((HighwayPieceStart *)this)->placeY = 0;
    ((HighwayPieceStart *)this)->placeZ = 0;
    ((HighwayPieceStart *)this)->slopeAngle = 0;
    ((HighwayPieceStart *)this)->headingAngle = 0;
    ((HighwayPieceStart *)this)->bankAngle = 0;
    PsxSetIdentityMatrix((PsxTurnMatrix *)((int)this + 24));
    ((HighwayPieceStart *)this)->bendRadius = 0;
    ((HighwayPieceStart *)this)->bendSide = 0;
    ((HighwayPieceStart *)this)->width = 0;
    for (i = 0; i < 10; i++) {
        *(s16 *)((char *)this + i * 2 + 70) = 0;
    }
    for (i = 0; i < 20; i++) {
        *(int *)((char *)this + i * 4 + 92) = 0;
    }
    ((HighwayPieceStart *)this)->objectCount = 0;
    return (HighwayPieceStart *)this;
}

/* WHAT IT DOES: Gives the matrix of a road piece, seen from the camera, in floats.
 * HOW: Takes the point everything is drawn around from the place of the piece, writes the rest
 *      into the matrix of the piece and turns that into floats.
 * Entry: the place for the matrix.
 * Exit: returns that place. */
/* @implements 0x00656A4D ff7 Object::HighwayPieceToFloat */
int Object::HighwayPieceToFloat(int result)
{
    int curOrigin;
    int originY;
    int viewZ;
    int originEnd;
    int floatMatrix[16];

    *(Block16 *)&curOrigin = *(Block16 *)((char *)highwayCamera + 8);
    ((HighwayPieceView *)this)->viewX = (int)((float)(((HighwayPieceView *)this)->placeX - curOrigin) * 1.0f);
    ((HighwayPieceView *)this)->viewY = (int)((float)(((HighwayPieceView *)this)->placeY - originY) * 1.0f);
    ((HighwayPieceView *)this)->viewZ = (int)((float)(((HighwayPieceView *)this)->placeZ - viewZ) * 1.0f);
    PsxMatrixToFloatColumns((PsxTurnMatrix *)((int)this + 24), (Matrix4 *)floatMatrix);
    *(Block64 *)result = *(Block64 *)floatMatrix;
    return result;
}

/* WHAT IT DOES: Works out the four points a road piece is drawn with.
 * HOW: The points are the left and the right edge of the road, each 30 inside half the width,
 *      and the top of the wall on either side, 90 up at half the width. They are turned and
 *      moved with the piece.
 * Entry: the place for four points.
 * Exit: nothing. */
/* @implements 0x00656B01 ff7 Object::HighwayPieceCorners */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::HighwayPieceCorners(FloatVector *result)
{
    int projectionFlagsKept;
    int turnedX;
    int turnedY;
    int thisTurnedZ[14];
    s16 points[4];
    s16 curRightEdge;
    int spareUsed;
    s16 leftWall[2];
    int unusedWord;
    s16 myRightWall[2];
    int notUsed;
    int i;
    int originX;
    int curOriginY;
    int curOriginZ;
    int unused;

    originX = highwayCamera->originX;
    curOriginY = highwayCamera->originY;
    curOriginZ = highwayCamera->originZ;
    ((HighwayPieceShape *)this)->viewX = ((HighwayPieceShape *)this)->placeX - originX;
    ((HighwayPieceShape *)this)->viewY = ((HighwayPieceShape *)this)->placeY - curOriginY;
    ((HighwayPieceShape *)this)->viewZ = ((HighwayPieceShape *)this)->placeZ - curOriginZ;
    memset(points, 0, 32);
    points[0] = -(((HighwayPieceShape *)this)->width / 2 - 30);
    curRightEdge = ((HighwayPieceShape *)this)->width / 2 - 30;
    leftWall[0] = -(((HighwayPieceShape *)this)->width / 2);
    leftWall[1] = 0xffa6;
    myRightWall[0] = ((HighwayPieceShape *)this)->width / 2;
    myRightWall[1] = 0xffa6;
    PsxSetRotMatrix((PsxTurnMatrix *)((int)this + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)this + 24));
    for (i = 0; i < 4; i++) {
        PsxRotTrans((EffectScratchVector *)((int)points + i * 8), (EffectScratchWork *)((int)&turnedX + i * 16), &projectionFlagsKept);
        result[i].x = (float)*(int *)((char *)&turnedX + i * 16) * 1.0f;
        result[i].y = (float)*(int *)((char *)&turnedY + i * 16) * 1.0f;
        result[i].z = (float)*(int *)((char *)thisTurnedZ + i * 16) * 1.0f;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the road: picks its course, makes its 80 pieces and its two sets of
 *      pictures, then lays it out from the start.
 * HOW: The course is block 15 of the game file, or block 29 in the minigame. If a constructor
 *      throws, the memory it was to fill is freed by code the compiler adds.
 * Entry: this = the road
 * Exit: returns this */
/* @implements 0x00656C73 ff7 Object::MakeHighwayRoad */
Object *Object::MakeHighwayRoad(void)
{
    if (!isHighwayMinigame) {
        ((RoadParts *)this)->course = HighwayBlock(15);
    } else {
        ((RoadParts *)this)->course = HighwayBlock(29);
    }
    ((RoadParts *)this)->pieces = new HighwayPieceObject[80];
    ((RoadParts *)this)->pictures = new HighwayPictureObject(highwayRoadPictures, 80);
    ((RoadParts *)this)->morePictures = new HighwayPictureObject(highwayWallPictures, 160);
    ((RoadParts *)this)->tracks = operator new(1248);
    this->ResetHighwayRoad();
    return this;
}

/* WHAT IT DOES: Frees what the road owns.
 * HOW: The two sets of pictures have a destructor; the other two blocks are only freed. A
 *      pointer that is zero is left alone.
 * Entry: this = the road
 * Exit: nothing */
/* @implements 0x00656E52 ff7 Object::FreeHighwayRoad */
void Object::FreeHighwayRoad(void)
{
    delete (Block64 *)((RoadParts *)this)->tracks;
    delete ((RoadParts *)this)->pictures;
    delete ((RoadParts *)this)->morePictures;
    delete ((RoadParts *)this)->pieces;
}

/* WHAT IT DOES: Puts the road back to its start and lays its first 80 pieces.
 * HOW: Clears the counters, finds the lists of road pictures in block 16 (block 30 in the
 *      minigame), clears the ten picture numbers of every piece and the ten places beside the
 *      road, then lays the pieces one by one. The eight pictures of the walls repeat along the
 *      pieces.
 * Entry: this = the road
 * Exit: the 80 pieces are laid; highwayPieceCount has grown by 80 */
/* @implements 0x00656F10 ff7 Object::ResetHighwayRoad */
void Object::ResetHighwayRoad(void)
{
    int picture;
    int piece;
    int theI;
    int line;

    ((Object *)((HighwayRoadStart *)this)->lines)->StartHighwayLines();
    ((HighwayRoadStart *)this)->courseEntry = ((HighwayRoadStart *)this)->course;
    ((HighwayRoadStart *)this)->heading = 0;
    ((HighwayRoadStart *)this)->turnSum = 0;
    ((HighwayRoadStart *)this)->endX = 0;
    ((HighwayRoadStart *)this)->endY = 0;
    ((HighwayRoadStart *)this)->endZ = 0;
    ((HighwayRoadStart *)this)->needsEntry = 1;
    ((HighwayRoadStart *)this)->entryCount = 0;
    ((HighwayRoadStart *)this)->turnStep = 0;
    ((HighwayRoadStart *)this)->heading = 0;
    ((HighwayRoadStart *)this)->slopeTarget = 0;
    ((HighwayRoadStart *)this)->slopeStart = 0;
    ((HighwayRoadStart *)this)->slopeStep = 0;
    ((HighwayRoadStart *)this)->slopeChange = 0;
    ((HighwayRoadStart *)this)->bankTarget = 0;
    ((HighwayRoadStart *)this)->bankStart = 0;
    ((HighwayRoadStart *)this)->bankStep = 0;
    ((HighwayRoadStart *)this)->bankChange = 0;
    if (!isHighwayMinigame) {
        ((HighwayRoadStart *)this)->pictureLists = HighwayBlock(16);
    } else {
        ((HighwayRoadStart *)this)->pictureLists = HighwayBlock(30);
    }
    ((HighwayRoadStart *)this)->nextPiece = 0;
    ((HighwayRoadStart *)this)->hidesPieces = 0;
    ((HighwayRoadStart *)this)->listLength = 0;
    ((HighwayRoadStart *)this)->listLengthCopy = 0;
    ((HighwayRoadStart *)this)->listStep = 0;
    ((HighwayRoadStart *)this)->listStepCopy = 0;
    for (piece = 0; piece < 80; piece++) {
        for (picture = 0; picture < 10; picture++) {
            *(s16 *)((char *)((HighwayRoadStart *)this)->pieces + piece * 176 + picture * 2 + 70) = 0;
        }
    }
    for (line = 0; line < 10; line++) {
        *(int *)((char *)this + line * 16 + 124) = 0;
        *(int *)((char *)this + line * 16 + 128) = 0;
        *(int *)((char *)this + line * 16 + 132) = 0;
    }
    for (theI = 0; theI < 80; theI++) {
        ((HighwayPieceWall *)((HighwayRoadStart *)this)->pieces)[theI].wallPicture = theI % 8;
        this->LayHighwayPiece();
        highwayPieceCount++;
    }
}

/* WHAT IT DOES: Lays the next piece of the road.
 * HOW: When the last course entry is used up it reads the next one and works out how much the
 *      turn, the bank and the slope change with each piece. The turn for one piece comes from
 *      the radius of the bend: twice the angle whose tangent is one half over the root of the
 *      radius squared less a quarter. It then moves one step of 256 on in the direction of the
 *      road and writes place, angles and kind into the piece. After a piece with picture 4
 *      every later piece is marked as hidden. Then the objects beside the road are put down.
 * Entry: this = the road
 * Exit: the piece is written and the number of the next piece has gone on by one, back to 0
 *        after 79 */
/* @implements 0x00657183 ff7 Object::LayHighwayPiece */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::LayHighwayPiece(void)
{
    s16 start;
    int myDistance;
    int radius;
    int curRadiusSquare;
    HighwayLaidPiece *myPiece;
    s16 myStep[4] = {0, 0, 256};
    s16 move[4] = {0, 0, 256};
    int bankAngle;
    int matrixKept[8];
    s16 theAngles[4] = {0, 0, 0};
    s16 thisSlope;

    PsxMakeIdentity((PsxTurnMatrix *)matrixKept);
    if (((HighwayRoadWork *)this)->needsEntry) {
        ((HighwayRoadWork *)this)->bankStart = ((HighwayRoadWork *)this)->bankTarget;
        ((HighwayRoadWork *)this)->bankChange = 0;
        ((HighwayRoadWork *)this)->slopeStart = ((HighwayRoadWork *)this)->slopeTarget;
        ((HighwayRoadWork *)this)->slopeChange = 0;
        ((HighwayRoadWork *)this)->piecesLeft = ((HighwayRoadWork *)this)->courseEntry->pieceCount;
        ((HighwayRoadWork *)this)->bendSide = ((HighwayRoadWork *)this)->courseEntry->bendSide;
        ((HighwayRoadWork *)this)->width = ((HighwayRoadWork *)this)->courseEntry->width;
        ((HighwayRoadWork *)this)->slopeTarget = ((HighwayRoadWork *)this)->courseEntry->slope;
        ((HighwayRoadWork *)this)->bankTarget = ((HighwayRoadWork *)this)->courseEntry->bank;
        ((HighwayRoadWork *)this)->pictureList = ((HighwayRoadWork *)this)->courseEntry->pictureList;
        radius = ((HighwayRoadWork *)this)->courseEntry->bendRadius;
        curRadiusSquare = radius * radius << 12;
        myDistance = curRadiusSquare > 0x400 ? HighwaySquareRoot(curRadiusSquare - 0x400) : 0;
        ((HighwayRoadWork *)this)->slopeStep = (((HighwayRoadWork *)this)->slopeTarget - ((HighwayRoadWork *)this)->slopeStart << 16) / ((HighwayRoadWork *)this)->piecesLeft;
        ((HighwayRoadWork *)this)->bankStep = (((HighwayRoadWork *)this)->bankTarget - ((HighwayRoadWork *)this)->bankStart << 16) / ((HighwayRoadWork *)this)->piecesLeft;
        ((HighwayRoadWork *)this)->turnStep = HighwayRoadAngle(0x800, myDistance) * 2;
        ((HighwayRoadWork *)this)->needsEntry = 0;
        ((HighwayRoadWork *)this)->turnSum = 0;
        ((HighwayRoadWork *)this)->bendRadius = radius;
        ((HighwayRoadWork *)this)->listStep = 0;
        ((HighwayRoadWork *)this)->listStepCopy = 0;
        ((HighwayRoadWork *)this)->listLength = *(u8 *)((char *)((HighwayRoadWork *)this)->pictureLists + ((HighwayRoadWork *)this)->pictureList + 1);
        ((HighwayRoadWork *)this)->listLengthCopy = *(u8 *)((char *)((HighwayRoadWork *)this)->pictureLists + ((HighwayRoadWork *)this)->pictureList + 1);
        start = *(u8 *)((char *)((HighwayRoadWork *)this)->pictureLists + ((HighwayRoadWork *)this)->pictureLists->listCount + ((HighwayRoadWork *)this)->pictureList * 2 + 1);
        ((HighwayRoadWork *)this)->pictures = (u8 *)((int)((HighwayRoadWork *)this)->pictureLists + start);
        ((HighwayRoadWork *)this)->picturesCopy = (int)((HighwayRoadWork *)this)->pictureLists + start;
        ((HighwayRoadWork *)this)->courseEntry++;
        ((HighwayRoadWork *)this)->entryCount++;
    }
    ((HighwayRoadWork *)this)->listStep++;
    ((HighwayRoadWork *)this)->listStep = ((HighwayRoadWork *)this)->listStep % ((HighwayRoadWork *)this)->listLength;
    ((HighwayRoadWork *)this)->listStepCopy++;
    ((HighwayRoadWork *)this)->listStepCopy = ((HighwayRoadWork *)this)->listStepCopy % ((HighwayRoadWork *)this)->listLength;
    ((HighwayPiecePicture *)((HighwayRoadWork *)this)->pieces)[((HighwayRoadWork *)this)->nextPiece].roadPicture = ((HighwayRoadWork *)this)->pictures[((HighwayRoadWork *)this)->listStep];
    if (((HighwayRoadWork *)this)->hidesPieces) {
        ((HighwayPiecePicture *)((HighwayRoadWork *)this)->pieces)[((HighwayRoadWork *)this)->nextPiece].isHidden = 1;
    }
    if (((HighwayPiecePicture *)((HighwayRoadWork *)this)->pieces)[((HighwayRoadWork *)this)->nextPiece].roadPicture == 4) {
        ((HighwayRoadWork *)this)->hidesPieces = 1;
    }
    if (((HighwayRoadWork *)this)->bendSide == 1) {
        ((HighwayRoadWork *)this)->heading += ((HighwayRoadWork *)this)->turnStep;
        ((HighwayRoadWork *)this)->turnSum += ((HighwayRoadWork *)this)->turnStep;
    }
    if (((HighwayRoadWork *)this)->bendSide == 2) {
        ((HighwayRoadWork *)this)->heading -= ((HighwayRoadWork *)this)->turnStep;
        ((HighwayRoadWork *)this)->turnSum += ((HighwayRoadWork *)this)->turnStep;
    }
    ((HighwayRoadWork *)this)->piecesLeft--;
    if (!((HighwayRoadWork *)this)->piecesLeft) {
        ((HighwayRoadWork *)this)->needsEntry = 1;
    }
    if (((HighwayRoadWork *)this)->heading < 0) {
        ((HighwayRoadWork *)this)->heading += 0x1000;
    }
    ((HighwayRoadWork *)this)->heading %= 0x1000;
    ((HighwayRoadWork *)this)->bankChange += ((HighwayRoadWork *)this)->bankStep;
    bankAngle = ((HighwayRoadWork *)this)->bankStart + (((HighwayRoadWork *)this)->bankChange >> 16);
    ((HighwayRoadWork *)this)->slopeChange += ((HighwayRoadWork *)this)->slopeStep;
    *(int *)&thisSlope = ((HighwayRoadWork *)this)->slopeStart + (((HighwayRoadWork *)this)->slopeChange >> 16);
    theAngles[0] = thisSlope;
    theAngles[1] = ((HighwayRoadWork *)this)->heading;
    theAngles[2] = 0;
    PsxMakeTurnYXZ((PsxShortVector *)theAngles, (s16 *)matrixKept);
    PsxTurnShortToShort((PsxTurnMatrix *)matrixKept, (PsxShortVector *)myStep, (int)move);
    ((HighwayRoadWork *)this)->endX += move[0];
    ((HighwayRoadWork *)this)->endY += move[1];
    ((HighwayRoadWork *)this)->endZ += move[2];
    myPiece = (HighwayLaidPiece *)(((HighwayRoadWork *)this)->pieces + ((HighwayRoadWork *)this)->nextPiece * 176);
    myPiece->placeX = ((HighwayRoadWork *)this)->endX;
    myPiece->placeY = ((HighwayRoadWork *)this)->endY;
    myPiece->placeZ = ((HighwayRoadWork *)this)->endZ;
    myPiece->bendRadius = ((HighwayRoadWork *)this)->bendRadius;
    myPiece->bendSide = ((HighwayRoadWork *)this)->bendSide;
    myPiece->width = ((HighwayRoadWork *)this)->width;
    myPiece->slopeAngle = 0;
    myPiece->headingAngle = ((HighwayRoadWork *)this)->heading;
    myPiece->bankAngle = bankAngle;
    PsxMakeTurnXYZ((PsxShortVector *)((int)myPiece + 16), (s16 *)((int)myPiece + 24));
    myPiece->viewX = 0;
    myPiece->viewY = 0;
    myPiece->viewZ = 0;
    myPiece->slopeAngle = thisSlope;
    this->PlaceHighwayObjects();
    ((HighwayRoadWork *)this)->nextPiece++;
    ((HighwayRoadWork *)this)->nextPiece %= 80;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Takes the objects off the piece that is to be laid next.
 * HOW: Frees each object beside the road and sets their number to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00657712 ff7 Object::ClearHighwayPieceObjects */
void Object::ClearHighwayPieceObjects(void)
{
    HighwayPieceObjects *piece;
    int theI;

    piece = (HighwayPieceObjects *)(((HighwayRoadNext *)this)->pieces + ((HighwayRoadNext *)this)->nextPiece * 176);
    for (theI = 0; theI < piece->objectCount; theI++) {
        ((Object *)*(int *)((char *)piece + theI * 4 + 92))->FreeHighwayNode();
    }
    piece->objectCount = 0;
}

/* WHAT IT DOES: Draws the road, its walls and the objects beside it.
 * HOW: Goes from the oldest piece on through the other 79. Between two pieces it draws the
 *      road, the left wall and the right wall, each with four points, then the objects of the
 *      piece. Pieces marked as hidden are left out and the points before them are kept. At the
 *      end the collected pictures are sent off.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00657773 ff7 Object::DrawHighwayRoadPieces */
void Object::DrawHighwayRoadPieces(void)
{
    int iHere;
    u8 isNearNow;
    int objectIndex;
    HighwayDrawnPiece *pieceUsed;
    int thePieceIndex;
    int oldLeft[3];
    int oldRight[3];
    int lastLeftTop[3];
    int lastRightTop[3];
    int oneLeft[3];
    int right[3];
    int newLeftTop[3];
    int curRightTop[3];

    pieceUsed = 0;
    pieceUsed = (HighwayDrawnPiece *)(((HighwayDrawnRoad *)this)->pieces + highwayPieceCount % 80 * 176);
    ((Object *)pieceUsed)->HighwayPieceCorners((FloatVector *)oldLeft);
    for (thePieceIndex = 1; thePieceIndex < 80; thePieceIndex++) {
        isNearNow = thePieceIndex < 40;
        pieceUsed = (HighwayDrawnPiece *)(((HighwayDrawnRoad *)this)->pieces + (highwayPieceCount + thePieceIndex) % 80 * 176);
        if (pieceUsed->isHidden) {
            continue;
        }
        ((Object *)pieceUsed)->HighwayPieceCorners((FloatVector *)oneLeft);
        ((Object *)((HighwayDrawnRoad *)this)->roadPictures)->DrawHighwaySurface(pieceUsed->roadPicture, thePieceIndex - 1, (int)oneLeft, (int)oldLeft, (int)right, (int)oldRight, 0, isNearNow);
        ((Object *)((HighwayDrawnRoad *)this)->wallPictures)->DrawHighwaySurface(pieceUsed->wallPicture, thePieceIndex - 1, (int)oneLeft, (int)newLeftTop, (int)oldLeft, (int)lastLeftTop, 0, isNearNow);
        ((Object *)((HighwayDrawnRoad *)this)->wallPictures)->DrawHighwaySurface(pieceUsed->wallPicture, thePieceIndex + 79, (int)oldRight, (int)lastRightTop, (int)right, (int)curRightTop, 1, isNearNow);
        for (objectIndex = 0; objectIndex < pieceUsed->objectCount; objectIndex++) {
            ((Object *)*(int *)((char *)pieceUsed + objectIndex * 4 + 92))->DrawHighwayNode(0);
        }
        for (iHere = 0; iHere < 4; iHere++) {
            *(Block12 *)((char *)oldLeft + iHere * 12) = *(Block12 *)((char *)oneLeft + iHere * 12);
        }
    }
    ((Object *)((HighwayDrawnRoad *)this)->roadPictures)->DrawHighwayPictures();
    ((Object *)((HighwayDrawnRoad *)this)->wallPictures)->DrawHighwayPictures();
}

/* WHAT IT DOES: Finds the point in space for a place on the road.
 * HOW: The distance divided by 256 gives the piece, the rest lies between it and the next. In
 *      both pieces the step to the side is turned with the piece, and the point lies between
 *      the two.
 * Entry: the distance along the road; the step to the side; the place for the point.
 * Exit: the point is set. */
/* @implements 0x0065792F ff7 Object::HighwayPointAt */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::HighwayPointAt(u8 distance, int sideways, HighwayPoint *result)
{
    int fractionUsed;
    int sideStep;
    int sideStepY;
    int thisSideStepZ;
    int clearedWord;
    int thisNearX;
    int ownNearY;
    int nearZ;
    int not_used_word;
    int farXNow;
    int farY;
    int farZKept;
    int oneNotUsed;
    HighwayPointNearPiece *nearPiecePointer;
    HighwayPointFarPiece *nextPieceNow;
    int far_turned_word;
    int farTurnedYHere;
    int thisFarSideZ;
    int spare;
    int myNearTurned;
    int nearTurnedYNow;
    int nearSideZ;
    int unused;
    int ownPieceNumber;

    sideStep = sideways << 18;
    sideStepY = 0;
    thisSideStepZ = 0;
    memset(&clearedWord, 0, 4);
    ownPieceNumber = *(int *)&distance >> 8;
    fractionUsed = distance;
    nearPiecePointer = (HighwayPointNearPiece *)(((HighwayPointRoad *)this)->pieces + ownPieceNumber % 80 * 176);
    nextPieceNow = (HighwayPointFarPiece *)(((HighwayPointRoad *)this)->pieces + (ownPieceNumber + 1) % 80 * 176);
    PsxTurnLongVector((PsxTurnedByMatrix *)((int)nearPiecePointer + 24), (PsxVectorToTurn *)&sideStep, (PsxTurnedVector *)&myNearTurned);
    PsxTurnLongVector((PsxTurnedByMatrix *)((int)nextPieceNow + 24), (PsxVectorToTurn *)&sideStep, (PsxTurnedVector *)&far_turned_word);
    thisNearX = nearPiecePointer->placeX + (myNearTurned >> 18);
    ownNearY = nearPiecePointer->placeY + (nearTurnedYNow >> 18);
    nearZ = nearPiecePointer->placeZ + (nearSideZ >> 18);
    farXNow = nextPieceNow->placeX + (far_turned_word >> 18);
    farY = nextPieceNow->placeY + (farTurnedYHere >> 18);
    farZKept = nextPieceNow->placeZ + (thisFarSideZ >> 18);
    result->placeX = ((farXNow - thisNearX) * fractionUsed >> 8) + thisNearX;
    result->placeY = ((farY - ownNearY) * fractionUsed >> 8) + ownNearY;
    result->placeZ = ((farZKept - nearZ) * fractionUsed >> 8) + nearZ;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the square root of a number in 1/4096.
 * HOW: Works in floating point and gives the result in 1/4096 again.
 * Entry: the number.
 * Exit: returns the root. */
/* @implements 0x00657A7C ff7 HighwaySquareRoot */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int HighwaySquareRoot(int value)
{
    return (int)(sqrt((float)value / 4096.0) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the angle of a direction.
 * HOW: Takes the arc tangent in floating point; 4096 is a full turn.
 * Entry: the two parts of the direction, the opposite one first.
 * Exit: returns the angle. */
/* @implements 0x00657A9A ff7 HighwayRoadAngle */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int HighwayRoadAngle(int opposite, int adjacent)
{
    return (int)(atan2((float)opposite, (float)adjacent) * 4096.0 / 6.28318530718);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Finds the point and the turn of the road for a place on it.
 * HOW: Finds the point between two pieces and lays the three angles between those of the two
 *      pieces in the same way. An angle that passes the full turn is first brought to the same
 *      side as the other.
 * Entry: the distance along the road; the step to the side; the places for the point and the
 *        angles.
 * Exit: point and angles are set. */
/* @implements 0x00657ABB ff7 Object::HighwayPlaceAt */
void Object::HighwayPlaceAt(int distance, int sideways, HighwayEffect *place, EffectScratchVector *angles)
{
    int fractionUsed;
    int sideStep;
    int sideStepY;
    int sideZ;
    int theUnused;
    int nearXUsed;
    int ownNearY;
    int nearZ;
    int not_used_word;
    int farXNow;
    int farY;
    int farZKept;
    int oneNotUsed;
    HighwayPlaceNearPiece *nearPiecePointer;
    HighwayPlaceFarPiece *nextPieceNow;
    s16 angle;
    s16 farAngleUsed;
    int far_turned_word;
    int farTurnedYHere;
    int thisFarSideZ;
    int spare;
    int myNearTurned;
    int nearTurnedYNow;
    int nearSideZ;
    int unused;
    int ownPieceNumber;

    ownPieceNumber = distance >> 8;
    fractionUsed = distance & 0xff;
    nearPiecePointer = (HighwayPlaceNearPiece *)(((HighwayPlaceRoad *)this)->pieces + ownPieceNumber % 80 * 176);
    nextPieceNow = (HighwayPlaceFarPiece *)(((HighwayPlaceRoad *)this)->pieces + (ownPieceNumber + 1) % 80 * 176);
    sideStep = sideways << 18;
    sideStepY = 0;
    sideZ = 0;
    PsxTurnLongVector((PsxTurnedByMatrix *)((int)nearPiecePointer + 24), (PsxVectorToTurn *)&sideStep, (PsxTurnedVector *)&myNearTurned);
    PsxTurnLongVector((PsxTurnedByMatrix *)((int)nextPieceNow + 24), (PsxVectorToTurn *)&sideStep, (PsxTurnedVector *)&far_turned_word);
    nearXUsed = nearPiecePointer->placeX + (myNearTurned >> 18);
    ownNearY = nearPiecePointer->placeY + (nearTurnedYNow >> 18);
    nearZ = nearPiecePointer->placeZ + (nearSideZ >> 18);
    farXNow = nextPieceNow->placeX + (far_turned_word >> 18);
    farY = nextPieceNow->placeY + (farTurnedYHere >> 18);
    farZKept = nextPieceNow->placeZ + (thisFarSideZ >> 18);
    place->placeX = ((farXNow - nearXUsed) * fractionUsed >> 8) + nearXUsed;
    place->placeY = ((farY - ownNearY) * fractionUsed >> 8) + ownNearY;
    place->placeZ = ((farZKept - nearZ) * fractionUsed >> 8) + nearZ;
    angles->x = nearPiecePointer->slopeAngle;
    angles->y = nearPiecePointer->headingAngle;
    angles->z = nearPiecePointer->bankAngle;
    farAngleUsed = nextPieceNow->slopeAngle;
    angle = nearPiecePointer->slopeAngle;
    if (farAngleUsed - angle > 0x800) {
        angle += 0x1000;
    }
    if (angle - farAngleUsed > 0x800) {
        farAngleUsed += 0x1000;
    }
    angles->x += (farAngleUsed - angle) * fractionUsed >> 8;
    farAngleUsed = nextPieceNow->headingAngle;
    angle = nearPiecePointer->headingAngle;
    if (farAngleUsed - angle > 0x800) {
        angle += 0x1000;
    }
    if (angle - farAngleUsed > 0x800) {
        farAngleUsed += 0x1000;
    }
    angles->y += (farAngleUsed - angle) * fractionUsed >> 8;
    farAngleUsed = nextPieceNow->bankAngle;
    angle = nearPiecePointer->bankAngle;
    if (farAngleUsed - angle > 0x800) {
        angle += 0x1000;
    }
    if (angle - farAngleUsed > 0x800) {
        farAngleUsed += 0x1000;
    }
    angles->z += (farAngleUsed - angle) * fractionUsed >> 8;
}

/* WHAT IT DOES: Finds the point and the turn of the road for a place on it, for something that
 *      stands upright.
 * HOW: Like HighwayPlaceAt, but the roll of the road is left at 0 and the step to the side is
 *      counted with 16 places after the point instead of 18.
 * Entry: the distance along the road; the step to the side; the places for the point and the
 *        angles.
 * Exit: point and angles are set. */
/* @implements 0x00657D89 ff7 Object::HighwayUprightPlaceAt */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::HighwayUprightPlaceAt(u8 distance, int sideways, HighwayEffect *place, EffectScratchVector *angles)
{
    int fractionUsed;
    int sideStep;
    int sideStepY;
    int thisSideStepZ;
    int clearedWord;
    int thisNearX;
    int ownNearY;
    int nearZ;
    int not_used_word;
    int farXNow;
    int farY;
    int farZKept;
    int oneNotUsed;
    HighwayUprightNearPiece *nearPiecePointer;
    HighwayUprightFarPiece *nextPieceNow;
    s16 angle;
    s16 farAngleUsed;
    int far_turned_word;
    int farTurnedYHere;
    int thisFarSideZ;
    int spare;
    int myNearTurned;
    int nearTurnedYNow;
    int nearSideZ;
    int unused;
    int ownPieceNumber;

    sideStep = sideways << 16;
    sideStepY = 0;
    thisSideStepZ = 0;
    memset(&clearedWord, 0, 4);
    ownPieceNumber = *(int *)&distance >> 8;
    fractionUsed = distance;
    nearPiecePointer = (HighwayUprightNearPiece *)(((HighwayUprightRoad *)this)->pieces + ownPieceNumber % 80 * 176);
    nextPieceNow = (HighwayUprightFarPiece *)(((HighwayUprightRoad *)this)->pieces + (ownPieceNumber + 1) % 80 * 176);
    PsxTurnLongVector((PsxTurnedByMatrix *)((int)nearPiecePointer + 24), (PsxVectorToTurn *)&sideStep, (PsxTurnedVector *)&myNearTurned);
    PsxTurnLongVector((PsxTurnedByMatrix *)((int)nextPieceNow + 24), (PsxVectorToTurn *)&sideStep, (PsxTurnedVector *)&far_turned_word);
    thisNearX = nearPiecePointer->placeX + (myNearTurned >> 16);
    ownNearY = nearPiecePointer->placeY + (nearTurnedYNow >> 16);
    nearZ = nearPiecePointer->placeZ + (nearSideZ >> 16);
    farXNow = nextPieceNow->placeX + (far_turned_word >> 16);
    farY = nextPieceNow->placeY + (farTurnedYHere >> 16);
    farZKept = nextPieceNow->placeZ + (thisFarSideZ >> 16);
    place->placeX = ((farXNow - thisNearX) * fractionUsed >> 8) + thisNearX;
    place->placeY = ((farY - ownNearY) * fractionUsed >> 8) + ownNearY;
    place->placeZ = ((farZKept - nearZ) * fractionUsed >> 8) + nearZ;
    angles->x = nearPiecePointer->slopeAngle;
    angles->y = nearPiecePointer->headingAngle;
    angles->z = 0;
    farAngleUsed = nextPieceNow->slopeAngle;
    angle = nearPiecePointer->slopeAngle;
    if (farAngleUsed - angle > 0x800) {
        angle += 0x1000;
    }
    if (angle - farAngleUsed > 0x800) {
        farAngleUsed += 0x1000;
    }
    angles->x += (farAngleUsed - angle) * fractionUsed >> 8;
    farAngleUsed = nextPieceNow->headingAngle;
    angle = nearPiecePointer->headingAngle;
    if (farAngleUsed - angle > 0x800) {
        angle += 0x1000;
    }
    if (angle - farAngleUsed > 0x800) {
        farAngleUsed += 0x1000;
    }
    angles->y += (farAngleUsed - angle) * fractionUsed >> 8;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the objects beside the road down on the piece that was just laid.
 * HOW: Asks each of the ten lines for its next object. The first six lines stand upright and
 *      only turn with the road, the other four follow it fully. Bit 2 of the entry keeps the
 *      place even when there is no object; bit 1 takes the height from the place that was kept
 *      last, so that something over the road stays level. Each object is hung on the root and
 *      noted in the piece.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00657FE2 ff7 Object::PlaceHighwayObjects */
void Object::PlaceHighwayObjects(void)
{
    int point;
    int pointY;
    int pointZUsed;
    int oneSpare;
    s16 height;
    int ownObjectCount;
    s16 turns[2];
    s16 angleZ;
    s16 turn;
    u8 modelNumberHeld;
    s16 sideways;
    int line;
    s16 flags;

    ownObjectCount = 0;
    for (line = 0; line < 10; line++) {
        ((Object *)((HighwayObjectRoad *)this)->lines)->NextHighwayLineObject(line, &modelNumberHeld, &sideways, &height, &flags, &turn);
        if (!modelNumberHeld && flags & 2) {
            this->HighwayUprightPlaceAt(((HighwayObjectRoad *)this)->nextPiece * 256, sideways, (HighwayEffect *)&point, (EffectScratchVector *)turns);
            *(int *)((char *)this + line * 16 + 124) = point;
            *(int *)((char *)this + line * 16 + 128) = pointY;
            *(int *)((char *)this + line * 16 + 132) = pointZUsed;
        }
        if (modelNumberHeld > 0) {
            if (line < 6) {
                this->HighwayUprightPlaceAt(((HighwayObjectRoad *)this)->nextPiece * 256, sideways, (HighwayEffect *)&point, (EffectScratchVector *)turns);
                turns[0] = 0;
                turns[1] += turn;
                angleZ = 0;
            } else {
                this->HighwayPlaceAt(((HighwayObjectRoad *)this)->nextPiece * 256, sideways, (HighwayEffect *)&point, (EffectScratchVector *)turns);
                turns[1] += turn;
            }
            if (flags & 1) {
                pointY = *(int *)((char *)this + line * 16 + 128) - height;
            } else {
                pointY -= height;
            }
            *(int *)((char *)((HighwayObjectRoad *)this)->pieces + ((HighwayObjectRoad *)this)->nextPiece * 176 + ownObjectCount * 4 + 92) = ((Object *)highwayNodes)->AddHighwayNodeAt(modelNumberHeld, highwayNodes, (HighwayEffect *)&point, (EffectScratchVector *)turns);
            ((HighwayObjectPiece *)((HighwayObjectRoad *)this)->pieces)[((HighwayObjectRoad *)this)->nextPiece].objectCount++;
            ownObjectCount++;
        }
    }
}

/* WHAT IT DOES: Frees the memory of a new in Object::MakeHighwayRoad when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB4B0 ff7 by Object::MakeHighwayRoad */

/* WHAT IT DOES: Frees the memory of a new in Object::MakeHighwayRoad when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB4BB ff7 by Object::MakeHighwayRoad */

/* WHAT IT DOES: Frees the memory of a new in Object::MakeHighwayRoad when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB4C6 ff7 by Object::MakeHighwayRoad */
