#include "game.h"

/* WHAT IT DOES: Makes a set of pictures the road is drawn with.
 * HOW: Counts the names up to the first zero. For each it makes two sprites, one that takes
 *      four corners and one that takes three, and a mark for each that tells whether it was
 *      used. The software driver gets the first picture for all of them.
 * Entry: the file names; a number that is only stored.
 * Exit: returns this. */
/* @implements 0x0065C3E0 ff7 Object::MakeHighwayPictures */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
HighwayPicturesMake *Object::MakeHighwayPictures(int *names, int pieceCount)
{
    int name;
    int loadOptions[2];
    int converts;
    int spare[6];
    s8 *curFolder;
    int unused[7];
    int inArchive;
    int archive;
    int renames;
    int unused_kept[9];
    int indexKept;
    GraphicsState *stateRef;

    ((HighwayPicturesMake *)this)->pieceCount = pieceCount;
    stateRef = GetGraphicsState();
    for (indexKept = 0; names[indexKept]; indexKept++) {
    }
    ((HighwayPicturesMake *)this)->pictureCount = indexKept;
    ((HighwayPicturesMake *)this)->fourSprites = (int *)AllocSnowboardMemory(((HighwayPicturesMake *)this)->pictureCount * 4);
    ((HighwayPicturesMake *)this)->fourUsed = (int *)AllocSnowboardMemory(((HighwayPicturesMake *)this)->pictureCount * 4);
    ((HighwayPicturesMake *)this)->threeSprites = (int *)AllocSnowboardMemory(((HighwayPicturesMake *)this)->pictureCount * 4);
    ((HighwayPicturesMake *)this)->threeUsed = (int *)AllocSnowboardMemory(((HighwayPicturesMake *)this)->pictureCount * 4);
    for (indexKept = 0; indexKept < ((HighwayPicturesMake *)this)->pictureCount; indexKept++) {
        memset(loadOptions, 0, 116);
        InitBlendLoadOptions(4, (GraphicsLoadOptions *)loadOptions);
        converts = highwayConvertsSource;
        curFolder = highwayDirectory;
        if (highwayUsesArchive) {
            inArchive = 1;
            archive = 8;
            renames = 0;
        }
        if (stateRef->driverKind == 1) {
            name = *names;
        } else {
            name = names[indexKept];
        }
        ((HighwayPicturesMake *)this)->fourSprites[indexKept] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)loadOptions, (char *)name, (SoftwareRenderer *)stateRef->spriteKit);
        ((HighwayPicturesMake *)this)->threeSprites[indexKept] = (int)CreateSprite(1, 4, (GraphicsLoadOptions *)loadOptions, (char *)name, (SoftwareRenderer *)stateRef->spriteKit);
        ((HighwayPicturesMake *)this)->fourUsed[indexKept] = 0;
        ((HighwayPicturesMake *)this)->threeUsed[indexKept] = 0;
    }
    return (HighwayPicturesMake *)this;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Adds one piece of the road or of a wall to its picture.
 * HOW: Each corner gets a grey by its depth, 255 near and 0 far, and is brought to the screen
 *      with camera and projection. A surface that reaches behind the camera is cut. The rest is
 *      divided by its depth and written as one shape of four or three corners; five corners
 *      become one of each. The two walls have their pictures turned against each other.
 * Entry: the number of the picture; the number of the piece, not used; four corners; the choice
 *        of the two tables of picture corners; the mark that it is near, not used.
 * Exit: nothing. */
/* @implements 0x0065C5C8 ff7 Object::DrawHighwaySurface */
void Object::DrawHighwaySurface(int pictureNumber, int pieceNumber, int cornerFour, int cornerThree, int cornerTwo, int cornerOne, u8 usesFirstTable, u8 isNear)
{
    HighwayRestCorner *theLastVertex;
    int curLastCorner;
    int oneLastX;
    int pointY;
    int ownLastZ;
    int lastRhw;
    int lastIndex;
    HighwayFiveCorner *ownFiveVertex;
    int curFiveCorner;
    int pointX;
    int pointYVar;
    int thisFiveZ;
    int fiveRhw;
    int j;
    DrawingList *fiveSprite;
    HighwayThreeCorner *vertex;
    int threeXNow;
    int threeY;
    int pointZLocal;
    int threeRhw;
    int threeIndex;
    DrawingList *sprite;
    HighwayFourCorner *oneFourVertex;
    int curPointX;
    int fourY;
    int pointZ;
    int fourRhw;
    int oneN;
    DrawingList *fourSprite;
    float depth;
    int greyPartNow;
    float factor;
    int pictureCornersWord;
    int clippedUHere;
    int theClippedV[9];
    int screenMatrix[16];
    int oneCount;
    int clipped[20];
    int corner;
    int clippedColours[5];
    int greys[4];
    GraphicsState *stateRef;
    int startXHeld;
    int oneFirstY;
    int ownStartZ;
    int secondXVar;
    int cur_second_y;
    int theSecondZ;
    int thirdXHere;
    int this_third_y;
    int thirdZHere;
    int myFourthX;
    int one_fourth_y;
    int thisFourthZ;
    int turnedPointsNow[16];

    stateRef = GetGraphicsState();
    pictureCornersWord = (int)(usesFirstTable ? rightWallPictureCorners : roadPictureCorners);
    if (pictureNumber < 0 || pictureNumber >= ((HighwayPicturesFill *)this)->pictureCount) {
    } else {
        *(Block12 *)&startXHeld = *(Block12 *)cornerOne;
        *(Block12 *)&secondXVar = *(Block12 *)cornerTwo;
        *(Block12 *)&thirdXHere = *(Block12 *)cornerThree;
        *(Block12 *)&myFourthX = *(Block12 *)cornerFour;
        for (corner = 0; corner < 4; corner++) {
            depth = HighwayPointDepth(highwayMatrices->cameraMatrix, (FloatVector *)((int)&startXHeld + corner * 12));
            factor = ((float (*)(int))HighwayFogFactor)(*(int *)&depth);
            greyPartNow = (int)(factor * 255.0f);
            greys[corner] = greyPartNow << 16 | ~0xffffff | greyPartNow * 256 | greyPartNow;
        }
        MultiplyMatrix((int)highwayMatrices->cameraMatrix, (int)stateRef + 0x890, (int)screenMatrix);
        for (corner = 0; corner < 4; corner++) {
            HighwayPointToScreen((int)screenMatrix, (int)&startXHeld + corner * 12, (int)turnedPointsNow + corner * 16);
        }
        oneCount = ClipHighwaySurface((HighwayClipPoint *)turnedPointsNow, pictureCornersWord, greys, (int)clipped, (int)&clippedUHere, clippedColours);
        if (oneCount == 4) {
            fourSprite = (DrawingList *)((HighwayPicturesFill *)this)->fourSprites[pictureNumber];
            if (ReserveSpritePrimitives(1, fourSprite)) {
                for (oneN = 0; oneN < 4; oneN++) {
                    DivideHighwayPoint((int)clipped + oneN * 16, (int)&curPointX);
                    oneFourVertex = (HighwayFourCorner *)((int)fourSprite->currentVertices + oneN * 32);
                    oneFourVertex->screenX = curPointX;
                    oneFourVertex->screenY = fourY;
                    oneFourVertex->screenZ = pointZ;
                    oneFourVertex->rhw = fourRhw;
                    oneFourVertex->colour = clippedColours[oneN];
                    oneFourVertex->pictureU = *(int *)((char *)&clippedUHere + oneN * 8);
                    oneFourVertex->pictureV = *(int *)((char *)theClippedV + oneN * 8);
                }
                ((HighwayPicturesFill *)this)->fourUsed[pictureNumber] = 1;
            }
        } else if (oneCount == 3) {
            sprite = (DrawingList *)((HighwayPicturesFill *)this)->threeSprites[pictureNumber];
            if (ReserveSpritePrimitives(1, sprite)) {
                for (threeIndex = 0; threeIndex < 3; threeIndex++) {
                    DivideHighwayPoint((int)clipped + threeIndex * 16, (int)&threeXNow);
                    vertex = (HighwayThreeCorner *)((int)sprite->currentVertices + threeIndex * 32);
                    vertex->screenX = threeXNow;
                    vertex->screenY = threeY;
                    vertex->screenZ = pointZLocal;
                    vertex->rhw = threeRhw;
                    vertex->colour = clippedColours[threeIndex];
                    vertex->pictureU = *(int *)((char *)&clippedUHere + threeIndex * 8);
                    vertex->pictureV = *(int *)((char *)theClippedV + threeIndex * 8);
                }
                ((HighwayPicturesFill *)this)->threeUsed[pictureNumber] = 1;
            }
        } else if (oneCount == 5) {
            fiveSprite = (DrawingList *)((HighwayPicturesFill *)this)->fourSprites[pictureNumber];
            if (ReserveSpritePrimitives(1, fiveSprite)) {
                for (j = 0; j < 4; j++) {
                    curFiveCorner = fiveCornerSquare[j];
                    DivideHighwayPoint((int)clipped + curFiveCorner * 16, (int)&pointX);
                    ownFiveVertex = (HighwayFiveCorner *)((int)fiveSprite->currentVertices + j * 32);
                    ownFiveVertex->screenX = pointX;
                    ownFiveVertex->screenY = pointYVar;
                    ownFiveVertex->screenZ = thisFiveZ;
                    ownFiveVertex->rhw = fiveRhw;
                    ownFiveVertex->colour = clippedColours[curFiveCorner];
                    ownFiveVertex->pictureU = *(int *)((char *)&clippedUHere + curFiveCorner * 8);
                    ownFiveVertex->pictureV = *(int *)((char *)theClippedV + curFiveCorner * 8);
                }
                ((HighwayPicturesFill *)this)->fourUsed[pictureNumber] = 1;
            }
            fiveSprite = (DrawingList *)((HighwayPicturesFill *)this)->threeSprites[pictureNumber];
            if (ReserveSpritePrimitives(1, fiveSprite)) {
                for (lastIndex = 0; lastIndex < 3; lastIndex++) {
                    curLastCorner = fiveCornerTriangle[lastIndex];
                    DivideHighwayPoint((int)clipped + curLastCorner * 16, (int)&oneLastX);
                    theLastVertex = (HighwayRestCorner *)((int)fiveSprite->currentVertices + lastIndex * 32);
                    theLastVertex->screenX = oneLastX;
                    theLastVertex->screenY = pointY;
                    theLastVertex->screenZ = ownLastZ;
                    theLastVertex->rhw = lastRhw;
                    theLastVertex->colour = clippedColours[curLastCorner];
                    theLastVertex->pictureU = *(int *)((char *)&clippedUHere + curLastCorner * 8);
                    theLastVertex->pictureV = *(int *)((char *)theClippedV + curLastCorner * 8);
                }
                ((HighwayPicturesFill *)this)->threeUsed[pictureNumber] = 1;
            }
        }
    }
}

/* WHAT IT DOES: Cuts away what lies behind the camera from a surface with four corners.
 * HOW: Counts the corners with a depth below 0. With none all is copied. With one cut away five
 *      corners are left, with two there are four, with three there are three; tables say for
 *      each case which corners stay and along which edges the new ones lie. Two corners that
 *      lie opposite each other are not in the table, and the row before it is read then. In the
 *      table for one corner a new point is given by the other corner with a minus sign; the
 *      number of the cut corner itself stands for corner 0.
 * Entry: four corners, their places in the picture and their colours; the places for the
 *        results.
 * Exit: returns the number of corners, 0 when nothing is left. */
/* @implements 0x0065CCAE ff7 ClipHighwaySurface */
int ClipHighwaySurface(HighwayClipPoint *points, int pictureCorners, int *colours, int pointResult, int pictureResult, int *colourResult)
{
    float thisCutFraction;
    int outerCorner;
    int inner;
    int thePartner;
    float part;
    int jNow;
    int rowNow;
    int lastCut;
    int firstCut;
    float edgeFractionValue;
    int other;
    int theCutCorner;
    int myCutCount;
    int isBehind[4];
    int theI;

    myCutCount = 0;
    for (theI = 0; theI < 4; theI++) {
        isBehind[theI] = points[theI].depth < 0.0f;
        if (isBehind[theI]) {
            myCutCount++;
        }
    }
    if (!myCutCount) {
        for (theI = 0; theI < 4; theI++) {
            *(Block16 *)((char *)pointResult + theI * 16) = *(Block16 *)((char *)points + theI * 16);
            ((Block8 *)pictureResult)[theI] = ((Block8 *)pictureCorners)[theI];
            colourResult[theI] = colours[theI];
        }
        return 4;
    }
    if (myCutCount == 1) {
        theCutCorner = 0;
        for (theI = 1; theI < 4; theI++) {
            if (isBehind[theI]) {
                theCutCorner = theI;
            }
        }
        for (theI = 0; theI < 5; theI++) {
            other = *(int *)((char *)oneCornerCutTable + theCutCorner * 20 + theI * 4);
            if (other >= 0) {
                *(Block16 *)((char *)pointResult + theI * 16) = *(Block16 *)((char *)points + other * 16);
                ((Block8 *)pictureResult)[theI] = ((Block8 *)pictureCorners)[other];
                colourResult[theI] = colours[other];
            } else {
                if (other == -theCutCorner) {
                    other = 0;
                } else {
                    other = -other;
                }
                edgeFractionValue = (0.0f - points[theCutCorner].depth) / (points[other].depth - points[theCutCorner].depth);
                ((int (*)(int, int, int, int))MixHighwayCorner)((int)points + theCutCorner * 16, (int)points + other * 16, *(int *)&edgeFractionValue, pointResult + theI * 16);
                ((int (*)(int, int, int, int))MixHighwayPictureCorner)(theCutCorner * 8 + pictureCorners, other * 8 + pictureCorners, *(int *)&edgeFractionValue, theI * 8 + pictureResult);
                ((int (*)(int, int, int, int))MixHighwayColour)(theCutCorner * 4 + (int)colours, other * 4 + (int)colours, *(int *)&edgeFractionValue, theI * 4 + (int)colourResult);
            }
        }
        return 5;
    }
    if (myCutCount == 2) {
        firstCut = -1;
        lastCut = -1;
        rowNow = -1;
        for (theI = 0; theI < 4; theI++) {
            if (isBehind[theI]) {
                if (firstCut < 0) {
                    firstCut = theI;
                } else {
                    lastCut = theI;
                }
            }
        }
        for (jNow = 0; jNow < 4; jNow++) {
            if (firstCut == cutCornerPairs[jNow].firstCorner && lastCut == cutCornerPairs[jNow].secondCorner) {
                rowNow = jNow;
            }
        }
        for (jNow = 0; jNow < 4; jNow++) {
            if (*(int *)((char *)twoCornerCutTable + rowNow * 16 + jNow * 4) == -1) {
                *(Block16 *)((char *)pointResult + jNow * 16) = *(Block16 *)((char *)points + jNow * 16);
                ((Block8 *)pictureResult)[jNow] = ((Block8 *)pictureCorners)[jNow];
                colourResult[jNow] = colours[jNow];
            } else {
                thePartner = *(int *)((char *)twoCornerCutTable + rowNow * 16 + jNow * 4);
                part = (0.0f - points[jNow].depth) / (points[thePartner].depth - points[jNow].depth);
                ((int (*)(int, int, int, int))MixHighwayCorner)((int)points + jNow * 16, (int)points + thePartner * 16, *(int *)&part, pointResult + jNow * 16);
                ((int (*)(int, int, int, int))MixHighwayPictureCorner)(jNow * 8 + pictureCorners, thePartner * 8 + pictureCorners, *(int *)&part, jNow * 8 + pictureResult);
                ((int (*)(int, int, int, int))MixHighwayColour)(jNow * 4 + (int)colours, thePartner * 4 + (int)colours, *(int *)&part, jNow * 4 + (int)colourResult);
            }
        }
        return 4;
    }
    if (myCutCount == 3) {
        inner = -1;
        for (theI = 0; theI < 4; theI++) {
            if (!isBehind[theI]) {
                inner = theI;
            }
        }
        for (theI = 0; theI < 3; theI++) {
            outerCorner = *(int *)((char *)threeCornerCutTable + inner * 12 + theI * 4);
            if (outerCorner == inner) {
                *(Block16 *)((char *)pointResult + theI * 16) = *(Block16 *)((char *)points + inner * 16);
                ((Block8 *)pictureResult)[theI] = ((Block8 *)pictureCorners)[inner];
                colourResult[theI] = colours[inner];
            } else {
                thisCutFraction = (0.0f - points[outerCorner].depth) / (points[inner].depth - points[outerCorner].depth);
                ((int (*)(int, int, int, int))MixHighwayCorner)((int)points + outerCorner * 16, (int)points + inner * 16, *(int *)&thisCutFraction, pointResult + theI * 16);
                ((int (*)(int, int, int, int))MixHighwayPictureCorner)(outerCorner * 8 + pictureCorners, inner * 8 + pictureCorners, *(int *)&thisCutFraction, theI * 8 + pictureResult);
                ((int (*)(int, int, int, int))MixHighwayColour)(outerCorner * 4 + (int)colours, inner * 4 + (int)colours, *(int *)&thisCutFraction, theI * 4 + (int)colourResult);
            }
        }
        return 3;
    }
    return 0;
}

/* WHAT IT DOES: Gives a colour between two others.
 * HOW: Works each of the four parts out on its own and cuts the fraction off.
 * Entry: the two colours; how far it is to the second, 0 to 1; the place for the result.
 * Exit: nothing. */
/* @implements 0x0065D2DD ff7 MixHighwayColour */
void MixHighwayColour(int *startColour, int *endColour, float fraction, int *result)
{
    int theStartAlpha;
    int alphaChange;
    int startRed;
    int theRedChange;
    int startGreenNow;
    int curGreenChange;
    int startBlue;
    int blueChange;
    u8 ownParts[8];
    u8 mix[4];

    *(int *)((char *)ownParts + 4) = *startColour;
    *(int *)ownParts = *endColour;
    blueChange = ownParts[0] - ownParts[4];
    mix[0] = (int)((float)blueChange * fraction + (float)(startBlue = ownParts[4]));
    curGreenChange = ownParts[1] - ownParts[5];
    mix[1] = (int)((float)curGreenChange * fraction + (float)(startGreenNow = ownParts[5]));
    theRedChange = ownParts[2] - ownParts[6];
    mix[2] = (int)((float)theRedChange * fraction + (float)(startRed = ownParts[6]));
    alphaChange = ownParts[3] - ownParts[7];
    mix[3] = (int)((float)alphaChange * fraction + (float)(theStartAlpha = ownParts[7]));
    *result = *(int *)mix;
}

/* WHAT IT DOES: Gives a place in the picture between two others.
 * HOW: Works x and y out on their own.
 * Entry: the two places; how far it is to the second, 0 to 1; the place for the result.
 * Exit: nothing. */
/* @implements 0x0065D3CB ff7 MixHighwayPictureCorner */
void MixHighwayPictureCorner(int start, int end, float fraction, int result)
{
    float endU;
    float ownEndV;
    float startU;
    float theStartV;
    float mixedU;
    float resultV;

    *(Block8 *)&startU = *(Block8 *)start;
    *(Block8 *)&endU = *(Block8 *)end;
    mixedU = (endU - startU) * fraction + startU;
    resultV = (ownEndV - theStartV) * fraction + theStartV;
    *(Block8 *)result = *(Block8 *)&mixedU;
}

/* WHAT IT DOES: Gives the point where an edge meets the front plane.
 * HOW: Works x, y and w out between the two corners; z is 0 there.
 * Entry: the two corners; how far it is to the second, 0 to 1; the place for the result.
 * Exit: nothing. */
/* @implements 0x0065D41D ff7 MixHighwayCorner */
void MixHighwayCorner(HighwayEdgeStart *start, HighwayEdgeEnd *end, float fraction, HighwayEdgePoint *result)
{
    result->pointX = (end->pointX - start->pointX) * fraction + start->pointX;
    result->pointY = (end->pointY - start->pointY) * fraction + start->pointY;
    result->pointZ = 0;
    result->pointW = (end->pointW - start->pointW) * fraction + start->pointW;
}

/* WHAT IT DOES: Brings a point to the screen with a matrix.
 * HOW: Hands on to the routine that does the work.
 * Entry: the matrix; the point; the place for x, y, z, w.
 * Exit: nothing. */
/* @implements 0x0065D479 ff7 HighwayPointToScreen */
void HighwayPointToScreen(int matrix, int point, int result)
{
    MultiplyHighwayPoint(matrix, point, result);
}

/* WHAT IT DOES: Multiplies a point by a matrix.
 * HOW: Each of the four results is the sum over a column of the matrix, with the last row
 *      added. Hand-written assembly in the original.
 * Entry: matrix = the matrix, four rows of four; point = x, y, z; result = where the result
 *        goes
 * Exit: result holds x, y, z, w */
/* @behaves 0x0065D492 ff7 MultiplyHighwayPoint */
void MultiplyHighwayPoint(int matrix, int point, int result)
{
    float *product;
    float *source;
    float *rows;
    double x;
    double y;
    double z;
    double w;

    rows = (float *)matrix;
    source = (float *)point;
    product = (float *)result;
    x = source[0] * rows[0] + source[1] * rows[4] + source[2] * rows[8] + rows[12];
    y = source[0] * rows[1] + source[1] * rows[5] + source[2] * rows[9] + rows[13];
    z = source[0] * rows[2] + source[1] * rows[6] + source[2] * rows[10] + rows[14];
    w = source[0] * rows[3] + source[1] * rows[7] + source[2] * rows[11] + rows[15];
    product[3] = (float)w;
    product[2] = (float)z;
    product[1] = (float)y;
    product[0] = (float)x;
}

/* WHAT IT DOES: Divides a point by its depth.
 * HOW: Works out 1 / w once and multiplies by it. Hand-written assembly in the original.
 * Entry: point = x, y, z, w; result = where the result goes
 * Exit: result holds x / w, y / w, z / w, 1 / w */
/* @behaves 0x0065D51C ff7 DivideHighwayPoint */
void DivideHighwayPoint(int point, int result)
{
    double oneInverse;
    float *quotient;
    float *source;
    float x;
    float y;
    float z;

    source = (float *)point;
    quotient = (float *)result;
    oneInverse = 1.0f / source[3];
    x = source[0];
    y = source[1];
    z = source[2];
    quotient[0] = (float)(x * oneInverse);
    quotient[1] = (float)(y * oneInverse);
    quotient[2] = (float)(z * oneInverse);
    quotient[3] = (float)oneInverse;
}

/* WHAT IT DOES: Draws the pictures of the road that were filled in this frame.
 * HOW: Switches one setting of the renderer on, sends off every sprite that was used, forgets
 *      that it was, and switches the setting off again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065D556 ff7 Object::DrawHighwayPictures */
void Object::DrawHighwayPictures(void)
{
    int i;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    SetRenderFeature(14, 1, graphics);
    for (i = 0; i < ((HighwayPicturesDraw *)this)->pictureCount; i++) {
        if (((HighwayPicturesDraw *)this)->fourUsed[i]) {
            DrawSpriteBlocks((DrawingList *)((HighwayPicturesDraw *)this)->fourSprites[i], graphics);
            ((HighwayPicturesDraw *)this)->fourUsed[i] = 0;
        }
        if (((HighwayPicturesDraw *)this)->threeUsed[i]) {
            DrawSpriteBlocks((DrawingList *)((HighwayPicturesDraw *)this)->threeSprites[i], graphics);
            ((HighwayPicturesDraw *)this)->threeUsed[i] = 0;
        }
    }
    SetRenderFeature(14, 0, graphics);
}

/* WHAT IT DOES: Frees a set of pictures of the road.
 * HOW: Frees both sprites of every picture, then the four lists.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065D61C ff7 Object::FreeHighwayPictures */
void Object::FreeHighwayPictures(void)
{
    int threeUsed;
    int *threeSprites;
    int fourUsed;
    int *sprites;
    int theI;

    for (theI = 0; theI < ((HighwayPicturesFree *)this)->pictureCount; theI++) {
        if (((HighwayPicturesFree *)this)->fourSprites[theI]) {
            FreeSprite((DrawingList *)((HighwayPicturesFree *)this)->fourSprites[theI]);
        }
        if (((HighwayPicturesFree *)this)->threeSprites[theI]) {
            FreeSprite((DrawingList *)((HighwayPicturesFree *)this)->threeSprites[theI]);
        }
    }
    sprites = ((HighwayPicturesFree *)this)->fourSprites;
    FreeSnowboardMemory((int)sprites);
    fourUsed = ((HighwayPicturesFree *)this)->fourUsed;
    FreeSnowboardMemory(fourUsed);
    threeSprites = ((HighwayPicturesFree *)this)->threeSprites;
    FreeSnowboardMemory((int)threeSprites);
    threeUsed = ((HighwayPicturesFree *)this)->threeUsed;
    FreeSnowboardMemory(threeUsed);
}
