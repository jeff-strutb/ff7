#include "game.h"

/* WHAT IT DOES: Makes the object that draws the faces of the slope.
 * HOW: Keeps the renderer, the camera and the projection, works out the reverse of the
 *      projection, and makes two drawing lists without pictures, one for triangles and one for
 *      squares.
 * Entry: this = the drawer.
 * Exit: returns the drawer. */
/* @implements 0x00729520 ff7 Object::InitSlopeDrawer */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
SlopeDrawer *Object::InitSlopeDrawer(void)
{
    int loadFlags;
    int loadRest[28];

    loadFlags = 0;
    memset(loadRest, 0, 112);
    ((SlopeDrawer *)this)->graphics = GetGraphicsState();
    ((SlopeDrawer *)this)->device = ((SlopeDrawer *)this)->graphics->d3dDevice2;
    ((SlopeDrawer *)this)->cameraMatrix = (int)((SlopeDrawer *)this)->graphics->cameraMatrix;
    ((SlopeDrawer *)this)->projection = (float *)((int)((SlopeDrawer *)this)->graphics + 0x890);
    InvertMatrix(((SlopeDrawer *)this)->projection, (Matrix4 *)((int)this + 216));
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)&loadFlags);
    ((SlopeDrawer *)this)->triangleList = (int)CreateSprite(1, 2, (GraphicsLoadOptions *)&loadFlags, 0, (SoftwareRenderer *)((SlopeDrawer *)this)->graphics->spriteKit);
    ((SlopeDrawer *)this)->quadList = (int)CreateSprite(1, 10, (GraphicsLoadOptions *)&loadFlags, 0, (SoftwareRenderer *)((SlopeDrawer *)this)->graphics->spriteKit);
    return (SlopeDrawer *)this;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the two drawing lists of the slope.
 * HOW: Calls FreeSprite for each.
 * Entry: this = the drawer.
 * Exit: nothing. */
/* @implements 0x00729611 ff7 Object::CloseSlopeDrawer */
void Object::CloseSlopeDrawer(void)
{
    FreeSprite(((SlopeDrawerLists *)this)->triangleList);
    FreeSprite(((SlopeDrawerLists *)this)->quadList);
}

/* WHAT IT DOES: Sets the matrix with which the slope is drawn from now on.
 * HOW: Keeps the matrix, joins it with the camera and joins the result with the projection.
 * Entry: this = the drawer; the matrix.
 * Exit: nothing. */
/* @implements 0x00729639 ff7 Object::SetSlopeMatrix */
void Object::SetSlopeMatrix(int matrix)
{
    *(Block64 *)((char *)this + 16) = *(Block64 *)matrix;
    MultiplyMatrix((int)this + 16, ((SlopeDrawerMatrices *)this)->cameraMatrix, (int)this + 84);
    MultiplyMatrix((int)this + 84, ((SlopeDrawerMatrices *)this)->projection, (int)this + 152);
}

/* WHAT IT DOES: Multiplies a point by a matrix.
 * HOW: Each of the four results is the sum over a column of the matrix, with the last row
 *      added. Hand-written assembly in the original.
 * Entry: the matrix, four rows of four; the point x, y, z; where the result goes.
 * Exit: the result holds x, y, z, w. */
/* @behaves 0x0072969A ff7 TransformSlopePoint */
void TransformSlopePoint(int matrix, int pointIn, int result)
{
    float *target;
    float *source;
    float *cells;
    double x;
    double y;
    double z;
    double w;

    cells = (float *)matrix;
    source = (float *)pointIn;
    target = (float *)result;
    x = source[0] * cells[0] + source[1] * cells[4] + source[2] * cells[8] + cells[12];
    y = source[0] * cells[1] + source[1] * cells[5] + source[2] * cells[9] + cells[13];
    z = source[0] * cells[2] + source[1] * cells[6] + source[2] * cells[10] + cells[14];
    w = source[0] * cells[3] + source[1] * cells[7] + source[2] * cells[11] + cells[15];
    target[3] = (float)w;
    target[2] = (float)z;
    target[1] = (float)y;
    target[0] = (float)x;
}

/* WHAT IT DOES: Takes a point of the slope into the view.
 * HOW: Multiplies it by the matrix that SetSlopeMatrix has joined.
 * Entry: this = the drawer; the point; where the result goes.
 * Exit: the result holds x, y, z, w. */
/* @implements 0x00729724 ff7 Object::ProjectSlopePoint */
void Object::ProjectSlopePoint(int point, int result)
{
    TransformSlopePoint((int)this + 152, point, result);
}

/* WHAT IT DOES: Divides a point by its depth.
 * HOW: Works out 1 / w once and multiplies by it. Hand-written assembly in the original.
 * Entry: x, y, z, w; where the result goes.
 * Exit: the result holds x / w, y / w, z / w, 1 / w. */
/* @behaves 0x0072974B ff7 Object::DivideByDepth */
void Object::DivideByDepth(int point, int result)
{
    double perDepth;
    float *out;
    float *corner;
    float x;
    float y;
    float z;

    corner = (float *)point;
    out = (float *)result;
    perDepth = 1.0f / corner[3];
    x = corner[0];
    y = corner[1];
    z = corner[2];
    out[0] = (float)(x * perDepth);
    out[1] = (float)(y * perDepth);
    out[2] = (float)(z * perDepth);
    out[3] = (float)perDepth;
}

/* WHAT IT DOES: Takes a point of the slope to its place on the screen.
 * HOW: ProjectSlopePoint and then DivideByDepth.
 * Entry: this = the drawer; the point; where the result goes.
 * Exit: nothing. */
/* @implements 0x0072978C ff7 Object::ProjectSlopePointToScreen */
void Object::ProjectSlopePointToScreen(int point, int result)
{
    int viewed[4];

    this->ProjectSlopePoint(point, (int)viewed);
    this->DivideByDepth((int)viewed, result);
}

/* WHAT IT DOES: Cuts a triangle at the near side of the view.
 * HOW: Counts the corners nearer than 0.5. With one or two of them outside, new corners are
 *      made on the edges that cross the limit, with a colour between those of the two ends.
 *      With one corner outside, four corners are left and the values 1 / w are not written; the
 *      caller works them out.
 * Entry: three corners; their colours; where the corners go; where the colours go; where 1 / w
 *        goes.
 * Exit: returns the number of corners left: 0, 3 or 4. */
/* @implements 0x007297BB ff7 Object::CutColouredSlopeTriangle */
int Object::CutColouredSlopeTriangle(SlopeTriangle *corners, int *colours, int cornersOut, int *coloursOut, int *inverseDepths)
{
    float thirdAKept;
    float oneThirdC;
    float oneThirdB;
    float secondA;
    float secondCValue;
    float ownSecondB;
    float inverseFirstA;
    float firstCKept;
    float curFirstB;
    int inside_cur;
    float partB;
    float partA;
    float newAX;
    float newAYUsed;
    int oneNewAZ;
    float newAW;
    float curNewBX;
    float myNewBY;
    int thisNewBZ;
    float theNewBW;
    int lostBNow;
    int ownColourA;
    int outsideAKept;
    int oneCutColourB;
    float lastPart;
    float nextPartHeld;
    float nextX;
    float curOnNextY;
    int oneNextZ;
    float nextW;
    int outside;
    int lastCornerNow;
    float theLastX;
    float onLastY;
    int onLastZ;
    float onLastW;
    int nextCorner;
    int theOnNextColour;
    int onLastColour;
    float theInverse;
    int copiedVar;
    int outsideCount;
    int theLostFirst;
    int myIsOutside1;
    int lostThird;
    int testedWord;

    outsideCount = 0;
    for (testedWord = 0; testedWord < 3; testedWord++) {
        *(int *)((char *)&theLostFirst + testedWord * 4) = *(float *)((char *)corners + testedWord * 16 + 8) < 0.5f;
        if (*(int *)((char *)&theLostFirst + testedWord * 4)) {
            outsideCount++;
        }
    }
    if (!outsideCount) {
        for (copiedVar = 0; copiedVar < 3; copiedVar++) {
            theInverse = 1.0f / *(float *)((char *)corners + copiedVar * 16 + 12);
            *(Block16 *)((char *)cornersOut + copiedVar * 16) = *(Block16 *)((char *)corners + copiedVar * 16);
            coloursOut[copiedVar] = colours[copiedVar];
            inverseDepths[copiedVar] = *(int *)&theInverse;
        }
        return 3;
    }
    if (outsideCount == 1) {
        if (theLostFirst) {
            outside = 0;
            nextCorner = 1;
            lastCornerNow = 2;
        }
        if (myIsOutside1) {
            outside = 1;
            nextCorner = 2;
            lastCornerNow = 0;
        }
        if (lostThird) {
            outside = 2;
            nextCorner = 0;
            lastCornerNow = 1;
        }
        nextPartHeld = (0.5f - *(float *)((char *)corners + outside * 16 + 8)) / (*(float *)((char *)corners + nextCorner * 16 + 8) - *(float *)((char *)corners + outside * 16 + 8));
        lastPart = (0.5f - *(float *)((char *)corners + outside * 16 + 8)) / (*(float *)((char *)corners + lastCornerNow * 16 + 8) - *(float *)((char *)corners + outside * 16 + 8));
        nextX = *(float *)((char *)corners + outside * 16) + (*(float *)((char *)corners + nextCorner * 16) - *(float *)((char *)corners + outside * 16)) * nextPartHeld;
        curOnNextY = *(float *)((char *)corners + outside * 16 + 4) + (*(float *)((char *)corners + nextCorner * 16 + 4) - *(float *)((char *)corners + outside * 16 + 4)) * nextPartHeld;
        nextW = *(float *)((char *)corners + outside * 16 + 12) + (*(float *)((char *)corners + nextCorner * 16 + 12) - *(float *)((char *)corners + outside * 16 + 12)) * nextPartHeld;
        oneNextZ = 0x3f000000;
        theLastX = *(float *)((char *)corners + outside * 16) + (*(float *)((char *)corners + lastCornerNow * 16) - *(float *)((char *)corners + outside * 16)) * lastPart;
        onLastY = *(float *)((char *)corners + outside * 16 + 4) + (*(float *)((char *)corners + lastCornerNow * 16 + 4) - *(float *)((char *)corners + outside * 16 + 4)) * lastPart;
        onLastW = *(float *)((char *)corners + outside * 16 + 12) + (*(float *)((char *)corners + lastCornerNow * 16 + 12) - *(float *)((char *)corners + outside * 16 + 12)) * lastPart;
        onLastZ = 0x3f000000;
        ((int (*)(int, int, int, int))BlendSlopeColours)(outside * 4 + (int)colours, nextCorner * 4 + (int)colours, *(int *)&nextPartHeld, (int)&theOnNextColour);
        ((int (*)(int, int, int, int))BlendSlopeColours)(outside * 4 + (int)colours, lastCornerNow * 4 + (int)colours, *(int *)&lastPart, (int)&onLastColour);
        if (!outside) {
            *(Block16 *)cornersOut = *(Block16 *)&nextX;
            *coloursOut = theOnNextColour;
            *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)((char *)corners + 16);
            coloursOut[1] = colours[1];
            *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)((char *)corners + 32);
            coloursOut[2] = colours[2];
            *(Block16 *)((char *)cornersOut + 48) = *(Block16 *)&theLastX;
            coloursOut[3] = onLastColour;
            return 4;
        }
        if (outside == 1) {
            *(Block16 *)cornersOut = *(Block16 *)corners;
            *coloursOut = *colours;
            *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)&theLastX;
            coloursOut[1] = onLastColour;
            *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)&nextX;
            coloursOut[2] = theOnNextColour;
            *(Block16 *)((char *)cornersOut + 48) = *(Block16 *)((char *)corners + 32);
            coloursOut[3] = colours[2];
            return 4;
        }
        *(Block16 *)cornersOut = *(Block16 *)corners;
        *coloursOut = *colours;
        *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)((char *)corners + 16);
        coloursOut[1] = colours[1];
        *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)&theLastX;
        coloursOut[2] = onLastColour;
        *(Block16 *)((char *)cornersOut + 48) = *(Block16 *)&nextX;
        coloursOut[3] = theOnNextColour;
        return 4;
    }
    if (outsideCount == 2) {
        if (!theLostFirst) {
            inside_cur = 0;
            outsideAKept = 1;
            lostBNow = 2;
        } else if (!myIsOutside1) {
            inside_cur = 1;
            outsideAKept = 2;
            lostBNow = 0;
        } else {
            inside_cur = 2;
            outsideAKept = 0;
            lostBNow = 1;
        }
        partA = (0.5f - *(float *)((char *)corners + outsideAKept * 16 + 8)) / (*(float *)((char *)corners + inside_cur * 16 + 8) - *(float *)((char *)corners + outsideAKept * 16 + 8));
        partB = (0.5f - *(float *)((char *)corners + lostBNow * 16 + 8)) / (*(float *)((char *)corners + inside_cur * 16 + 8) - *(float *)((char *)corners + lostBNow * 16 + 8));
        newAX = *(float *)((char *)corners + outsideAKept * 16) + (*(float *)((char *)corners + inside_cur * 16) - *(float *)((char *)corners + outsideAKept * 16)) * partA;
        newAYUsed = *(float *)((char *)corners + outsideAKept * 16 + 4) + (*(float *)((char *)corners + inside_cur * 16 + 4) - *(float *)((char *)corners + outsideAKept * 16 + 4)) * partA;
        newAW = *(float *)((char *)corners + outsideAKept * 16 + 12) + (*(float *)((char *)corners + inside_cur * 16 + 12) - *(float *)((char *)corners + outsideAKept * 16 + 12)) * partA;
        oneNewAZ = 0x3f000000;
        curNewBX = *(float *)((char *)corners + lostBNow * 16) + (*(float *)((char *)corners + inside_cur * 16) - *(float *)((char *)corners + lostBNow * 16)) * partB;
        myNewBY = *(float *)((char *)corners + lostBNow * 16 + 4) + (*(float *)((char *)corners + inside_cur * 16 + 4) - *(float *)((char *)corners + lostBNow * 16 + 4)) * partB;
        theNewBW = *(float *)((char *)corners + lostBNow * 16 + 12) + (*(float *)((char *)corners + inside_cur * 16 + 12) - *(float *)((char *)corners + lostBNow * 16 + 12)) * partB;
        thisNewBZ = 0x3f000000;
        ((int (*)(int, int, int, int))BlendSlopeColours)(outsideAKept * 4 + (int)colours, inside_cur * 4 + (int)colours, *(int *)&partA, (int)&ownColourA);
        ((int (*)(int, int, int, int))BlendSlopeColours)(lostBNow * 4 + (int)colours, inside_cur * 4 + (int)colours, *(int *)&partB, (int)&oneCutColourB);
        if (!inside_cur) {
            inverseFirstA = 1.0f / corners->firstW;
            curFirstB = 1.0f / newAW;
            firstCKept = 1.0f / theNewBW;
            *(Block16 *)cornersOut = *(Block16 *)corners;
            *coloursOut = *colours;
            *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)&newAX;
            coloursOut[1] = ownColourA;
            *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)&curNewBX;
            coloursOut[2] = oneCutColourB;
            *inverseDepths = *(int *)&inverseFirstA;
            inverseDepths[1] = *(int *)&curFirstB;
            inverseDepths[2] = *(int *)&firstCKept;
            return 3;
        }
        if (inside_cur == 1) {
            secondA = 1.0f / theNewBW;
            ownSecondB = 1.0f / corners->secondW;
            secondCValue = 1.0f / newAW;
            *(Block16 *)cornersOut = *(Block16 *)&curNewBX;
            *coloursOut = oneCutColourB;
            *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)((char *)corners + 16);
            coloursOut[1] = colours[1];
            *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)&newAX;
            coloursOut[2] = ownColourA;
            *inverseDepths = *(int *)&secondA;
            inverseDepths[1] = *(int *)&ownSecondB;
            inverseDepths[2] = *(int *)&secondCValue;
            return 3;
        }
        thirdAKept = 1.0f / newAW;
        oneThirdB = 1.0f / theNewBW;
        oneThirdC = 1.0f / corners->thirdW;
        *(Block16 *)cornersOut = *(Block16 *)&newAX;
        *coloursOut = ownColourA;
        *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)&curNewBX;
        coloursOut[1] = oneCutColourB;
        *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)((char *)corners + 32);
        coloursOut[2] = colours[2];
        *inverseDepths = *(int *)&thirdAKept;
        inverseDepths[1] = *(int *)&oneThirdB;
        inverseDepths[2] = *(int *)&oneThirdC;
        return 3;
    }
    return 0;
}

/* WHAT IT DOES: Mixes two colours.
 * HOW: Each of the four bytes is taken on the straight line between the two.
 * Entry: the first colour; the second colour; how far, 0 to 1; where the result goes.
 * Exit: nothing. */
/* @implements 0x0072A20C ff7 BlendSlopeColours */
void BlendSlopeColours(int *first, int *second, float part, int *result)
{
    int start3;
    int oneSpan3;
    int start2;
    int theSpan2;
    int start1;
    int span1;
    int blueStart;
    int span0;
    u8 thisBytes[8];
    u8 curMixed[4];

    *(int *)((char *)thisBytes + 4) = *first;
    *(int *)thisBytes = *second;
    span0 = thisBytes[0] - thisBytes[4];
    curMixed[0] = (int)((float)span0 * part + (float)(blueStart = thisBytes[4]));
    span1 = thisBytes[1] - thisBytes[5];
    curMixed[1] = (int)((float)span1 * part + (float)(start1 = thisBytes[5]));
    theSpan2 = thisBytes[2] - thisBytes[6];
    curMixed[2] = (int)((float)theSpan2 * part + (float)(start2 = thisBytes[6]));
    oneSpan3 = thisBytes[3] - thisBytes[7];
    curMixed[3] = (int)((float)oneSpan3 * part + (float)(start3 = thisBytes[7]));
    *result = *(int *)curMixed;
}

/* WHAT IT DOES: Cuts a triangle of one colour at the near side of the view.
 * HOW: As CutColouredSlopeTriangle does, but there are no colours to work out. With two corners
 *      outside, the new corners are given a depth of 0.6 instead of the 0.5 at which they were
 *      cut.
 * Entry: three corners; where the corners go.
 * Exit: returns the number of corners left: 0, 3 or 4. */
/* @implements 0x0072A2FA ff7 Object::CutPlainSlopeTriangle */
int Object::CutPlainSlopeTriangle(SlopeCutCorner *corners, int cornersOut)
{
    int oneInside;
    float partB;
    float partA;
    float newAX;
    float newAYUsed;
    int oneNewAZ;
    float newAW;
    float theNewBX;
    float thisNewBY;
    int cutBZ;
    float cutBW;
    int outsideB;
    int lostA;
    float myCrossLast;
    float nextPart;
    float onNextXHeld;
    float onNextY;
    int nextZNow;
    float curNextW;
    int curLostCorner;
    int last;
    float lastXHeld;
    float on_last_y_kept;
    int lastZHeld;
    float onLastW;
    int nextCorner;
    int copiedVar;
    int outsideCount;
    int theLostFirst;
    int myIsOutside1;
    int lostThird;
    int testedWord;

    outsideCount = 0;
    for (testedWord = 0; testedWord < 3; testedWord++) {
        *(int *)((char *)&theLostFirst + testedWord * 4) = corners[testedWord].z < 0.5f;
        if (*(int *)((char *)&theLostFirst + testedWord * 4)) {
            outsideCount++;
        }
    }
    if (!outsideCount) {
        for (copiedVar = 0; copiedVar < 3; copiedVar++) {
            *(Block16 *)((char *)cornersOut + copiedVar * 16) = *(Block16 *)((char *)corners + copiedVar * 16);
        }
        return 3;
    }
    if (outsideCount == 1) {
        if (theLostFirst) {
            curLostCorner = 0;
            nextCorner = 1;
            last = 2;
        }
        if (myIsOutside1) {
            curLostCorner = 1;
            nextCorner = 2;
            last = 0;
        }
        if (lostThird) {
            curLostCorner = 2;
            nextCorner = 0;
            last = 1;
        }
        nextPart = (0.5f - corners[curLostCorner].z) / (corners[nextCorner].z - corners[curLostCorner].z);
        myCrossLast = (0.5f - corners[curLostCorner].z) / (corners[last].z - corners[curLostCorner].z);
        onNextXHeld = corners[curLostCorner].x + (corners[nextCorner].x - corners[curLostCorner].x) * nextPart;
        onNextY = corners[curLostCorner].y + (corners[nextCorner].y - corners[curLostCorner].y) * nextPart;
        curNextW = corners[curLostCorner].w + (corners[nextCorner].w - corners[curLostCorner].w) * nextPart;
        nextZNow = 0x3f000000;
        lastXHeld = corners[curLostCorner].x + (corners[last].x - corners[curLostCorner].x) * myCrossLast;
        on_last_y_kept = corners[curLostCorner].y + (corners[last].y - corners[curLostCorner].y) * myCrossLast;
        onLastW = corners[curLostCorner].w + (corners[last].w - corners[curLostCorner].w) * myCrossLast;
        lastZHeld = 0x3f000000;
        if (!curLostCorner) {
            *(Block16 *)cornersOut = *(Block16 *)&onNextXHeld;
            *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)((char *)corners + 16);
            *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)((char *)corners + 32);
            *(Block16 *)((char *)cornersOut + 48) = *(Block16 *)&lastXHeld;
            return 4;
        }
        if (curLostCorner == 1) {
            *(Block16 *)cornersOut = *(Block16 *)corners;
            *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)&lastXHeld;
            *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)&onNextXHeld;
            *(Block16 *)((char *)cornersOut + 48) = *(Block16 *)((char *)corners + 32);
            return 4;
        }
        *(Block16 *)cornersOut = *(Block16 *)corners;
        *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)((char *)corners + 16);
        *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)&lastXHeld;
        *(Block16 *)((char *)cornersOut + 48) = *(Block16 *)&onNextXHeld;
        return 4;
    }
    if (outsideCount == 2) {
        if (!theLostFirst) {
            oneInside = 0;
            lostA = 1;
            outsideB = 2;
        } else if (!myIsOutside1) {
            oneInside = 1;
            lostA = 2;
            outsideB = 0;
        } else {
            oneInside = 2;
            lostA = 0;
            outsideB = 1;
        }
        partA = (0.5f - corners[lostA].z) / (corners[oneInside].z - corners[lostA].z);
        partB = (0.5f - corners[outsideB].z) / (corners[oneInside].z - corners[outsideB].z);
        newAX = corners[lostA].x + (corners[oneInside].x - corners[lostA].x) * partA;
        newAYUsed = corners[lostA].y + (corners[oneInside].y - corners[lostA].y) * partA;
        newAW = corners[lostA].w + (corners[oneInside].w - corners[lostA].w) * partA;
        oneNewAZ = 0x3f19999a;
        theNewBX = corners[outsideB].x + (corners[oneInside].x - corners[outsideB].x) * partB;
        thisNewBY = corners[outsideB].y + (corners[oneInside].y - corners[outsideB].y) * partB;
        cutBW = corners[outsideB].w + (corners[oneInside].w - corners[outsideB].w) * partB;
        cutBZ = 0x3f19999a;
        if (!oneInside) {
            *(Block16 *)cornersOut = *(Block16 *)corners;
            *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)&newAX;
            *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)&theNewBX;
            return 3;
        }
        if (oneInside == 1) {
            *(Block16 *)cornersOut = *(Block16 *)&theNewBX;
            *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)((char *)corners + 16);
            *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)&newAX;
            return 3;
        }
        *(Block16 *)cornersOut = *(Block16 *)&newAX;
        *(Block16 *)((char *)cornersOut + 16) = *(Block16 *)&theNewBX;
        *(Block16 *)((char *)cornersOut + 32) = *(Block16 *)((char *)corners + 32);
        return 3;
    }
    return 0;
}

/* WHAT IT DOES: Draws a triangle of the slope with a colour at each corner.
 * HOW: Cuts it at the near side of the view first. Three corners left are written as one
 *      triangle, four as two that share an edge. Each corner is divided by its depth.
 * Entry: this = the drawer; three corners in the view; their colours.
 * Exit: the triangle waits in the list until FlushSlopeLists. */
/* @implements 0x0072AA4D ff7 Object::DrawSlopeTriangle */
void Object::DrawSlopeTriangle(SlopeTriangle *triangle, int *colours)
{
    FloatVector *halfCornerHeld;
    float theHalfZ;
    float theScreenYC;
    float halfXWord;
    FloatVector *my_first_corner;
    float myFirstZ;
    float firstY;
    float firstXValue;
    FloatVector *cornerANow;
    float screenZAValue;
    float screenYHeld;
    float oneScreenXA;
    float curHalfInverse;
    int theHalfIndex;
    float curFirstInverse;
    int firstIndexUsed;
    int *order;
    int n;
    ScreenVertex *vertexB;
    int pickA;
    int order1;
    int pickCValue;
    int order3Used;
    int ownPickE;
    int order5Used;
    DrawingList *squareList;
    float inverse_here;
    int k;
    ScreenVertex *vertex;
    DrawingList *listA;
    int ownCutCorners[3];
    float cutDepths[13];
    int thisCornerCount;
    float inverses[4];
    int myCutColours[4];

    thisCornerCount = this->CutColouredSlopeTriangle(triangle, colours, (int)ownCutCorners, myCutColours, (int *)inverses);
    if (thisCornerCount == 3) {
        listA = ((SlopeDrawerTriangles *)this)->triangleList;
        if (ReserveSpritePrimitives(1, listA)) {
            vertex = listA->currentVertices;
            k = 0;
            while (k < 3) {
                inverse_here = inverses[k];
                vertex->colour = myCutColours[k];
                ((SlopeDrawerTriangles *)this)->hasTriangles = 1;
                cornerANow = (FloatVector *)((int)ownCutCorners + k * 16);
                oneScreenXA = cornerANow->x * inverse_here;
                screenYHeld = cornerANow->y * inverse_here;
                screenZAValue = cornerANow->z * inverse_here;
                *(int *)&vertex->x = *(int *)&oneScreenXA;
                *(int *)&vertex->y = *(int *)&screenYHeld;
                vertex->z = *(int *)&screenZAValue;
                vertex->rhw = *(int *)&inverse_here;
                k++;
                *(int *)&vertex += 32;
            }
        }
    } else if (thisCornerCount == 4) {
        pickA = 0;
        order1 = 1;
        pickCValue = 2;
        order3Used = 0;
        ownPickE = 2;
        order5Used = 3;
        squareList = ((SlopeDrawerTriangles *)this)->triangleList;
        if (ReserveSpritePrimitives(2, squareList)) {
            order = &pickA;
            vertexB = squareList->currentVertices;
            for (n = 0; n < 4; n++) {
                inverses[n] = 1.0f / *(float *)((char *)cutDepths + n * 16);
            }
            for (n = 0; n < 3; n++) {
                firstIndexUsed = *order;
                order++;
                curFirstInverse = inverses[firstIndexUsed];
                vertexB->colour = myCutColours[firstIndexUsed];
                my_first_corner = (FloatVector *)((int)ownCutCorners + firstIndexUsed * 16);
                firstXValue = my_first_corner->x * curFirstInverse;
                firstY = my_first_corner->y * curFirstInverse;
                myFirstZ = my_first_corner->z * curFirstInverse;
                *(int *)&vertexB->x = *(int *)&firstXValue;
                *(int *)&vertexB->y = *(int *)&firstY;
                vertexB->z = *(int *)&myFirstZ;
                vertexB->rhw = *(int *)&curFirstInverse;
                *(int *)&vertexB += 32;
            }
            *(int *)((char *)squareList + 112) += squareList->vertexBytes;
            vertexB = squareList->currentVertices;
            for (n = 0; n < 3; n++) {
                theHalfIndex = *order;
                order++;
                curHalfInverse = inverses[theHalfIndex];
                vertexB->colour = myCutColours[theHalfIndex];
                halfCornerHeld = (FloatVector *)((int)ownCutCorners + theHalfIndex * 16);
                halfXWord = halfCornerHeld->x * curHalfInverse;
                theScreenYC = halfCornerHeld->y * curHalfInverse;
                theHalfZ = halfCornerHeld->z * curHalfInverse;
                *(int *)&vertexB->x = *(int *)&halfXWord;
                *(int *)&vertexB->y = *(int *)&theScreenYC;
                vertexB->z = *(int *)&theHalfZ;
                vertexB->rhw = *(int *)&curHalfInverse;
                *(int *)&vertexB += 32;
            }
            ((SlopeDrawerTriangles *)this)->hasTriangles = 1;
        }
    }
}

/* WHAT IT DOES: Draws a triangle of the slope from three separate corners and colours.
 * HOW: Copies them side by side and calls DrawSlopeTriangle.
 * Entry: this = the drawer; three corners; their three colours.
 * Exit: nothing. */
/* @implements 0x0072AE6B ff7 Object::DrawSlopeTriangleFrom */
void Object::DrawSlopeTriangleFrom(int first, int second, int third, int firstTint, int secondTint, int thirdTint)
{
    int cornersUsed;
    int firstY;
    int firstCornerZWord;
    int firstCornerWKept;
    int mySecondCorner;
    int secondCornerY;
    int secondCornerZ;
    int secondCornerWUsed;
    int thirdCorner;
    int thirdCornerY;
    int thirdZ;
    int thirdCornerW;
    int colourA;
    int secondColour;
    int theThirdColour;

    *(Block16 *)&cornersUsed = *(Block16 *)first;
    *(Block16 *)&mySecondCorner = *(Block16 *)second;
    *(Block16 *)&thirdCorner = *(Block16 *)third;
    colourA = firstTint;
    secondColour = secondTint;
    theThirdColour = thirdTint;
    this->DrawSlopeTriangle((SlopeTriangle *)&cornersUsed, &colourA);
}

/* WHAT IT DOES: Draws a square of the slope in one colour.
 * HOW: With all corners nearer than 0.5 nothing is drawn, with all farther the square is
 *      written as it is. Else it is cut as two triangles, and each piece of three or four
 *      corners is written with its corners in the right order.
 * Entry: this = the drawer; four corners in the view, two and two along the slope; the colour.
 * Exit: the square waits in the lists until FlushSlopeLists. */
/* @implements 0x0072AEEA ff7 Object::DrawSlopeQuad */
void Object::DrawSlopeQuad(SlopeFirstCorner *first, SlopeSecondCorner *second, SlopeThirdCorner *third, SlopeFourthCorner *fourth, int colour)
{
    SlopePieceVertex *vertexC;
    int curPieceCorner;
    int screenXCNow;
    int pieceYUsed;
    int onePieceZ;
    int myPieceInverse;
    int n;
    SlopeCutVertex *vertexB;
    int theSlot;
    int cutXNow;
    int screenYB;
    int myCutZ;
    int ownCutInverse;
    int cutNo;
    int cornerCount;
    int ownCutCorners[16];
    int theHalf;
    SlopeWholeVertex *vertex;
    int screenXAKept;
    int screenYWord;
    int screenZAUsed;
    int theInverseA;
    int i;
    int curCorners;
    int firstCornerYHere;
    int ownFirstZ;
    int firstW;
    int thisThirdCornerX;
    int curThirdY;
    int curThirdCornerZ;
    int thirdCornerW;
    int secondCornerX;
    int secondCornerYNow;
    int ownSecondCornerZ;
    int secondW;
    int curFourthX;
    int fourthY;
    int fourthZ;
    int fourthW;
    int seen;

    if (first->z < 0.5f && (second->z < 0.5f && (third->z < 0.5f && fourth->z < 0.5f))) {
        seen = 0;
    } else if (first->z < 0.5f || (second->z < 0.5f || (third->z < 0.5f || fourth->z < 0.5f))) {
        seen = 1;
    } else {
        seen = 2;
    }
    if (!seen) {
    } else {
        curCorners = first->x;
        firstCornerYHere = first->y;
        ownFirstZ = *(int *)((char *)first + 8);
        firstW = first->w;
        thisThirdCornerX = third->x;
        curThirdY = third->y;
        curThirdCornerZ = *(int *)((char *)third + 8);
        thirdCornerW = third->w;
        secondCornerX = second->x;
        secondCornerYNow = second->y;
        ownSecondCornerZ = *(int *)((char *)second + 8);
        secondW = second->w;
        curFourthX = fourth->x;
        fourthY = fourth->y;
        fourthZ = *(int *)((char *)fourth + 8);
        fourthW = fourth->w;
        if (seen == 2) {
            if (ReserveSpritePrimitives(1, ((SlopeDrawerQuads *)this)->quadList)) {
                for (i = 0; i < 4; i++) {
                    this->DivideByDepth((int)&curCorners + i * 16, (int)&screenXAKept);
                    vertex = (SlopeWholeVertex *)((int)((SlopeDrawerQuads *)this)->quadList->currentVertices + i * 32);
                    vertex->x = screenXAKept;
                    vertex->y = screenYWord;
                    vertex->z = screenZAUsed;
                    vertex->rhw = theInverseA;
                    vertex->colour = colour;
                }
                ((SlopeDrawerQuads *)this)->hasQuads = 1;
            }
        } else {
            for (theHalf = 0; theHalf < 2; theHalf++) {
                cornerCount = this->CutPlainSlopeTriangle((SlopeCutCorner *)((int)&curCorners + theHalf * 16), (int)ownCutCorners);
                if (cornerCount == 3) {
                    if (ReserveSpritePrimitives(1, ((SlopeDrawerQuads *)this)->triangleList)) {
                        for (cutNo = 0; cutNo < 3; cutNo++) {
                            theSlot = theHalf ? 2 - cutNo : cutNo;
                            this->DivideByDepth((int)ownCutCorners + cutNo * 16, (int)&cutXNow);
                            vertexB = (SlopeCutVertex *)((int)((SlopeDrawerQuads *)this)->triangleList->currentVertices + theSlot * 32);
                            vertexB->x = cutXNow;
                            vertexB->y = screenYB;
                            vertexB->z = myCutZ;
                            vertexB->rhw = ownCutInverse;
                            vertexB->colour = colour;
                        }
                    }
                    ((SlopeDrawerQuads *)this)->hasTriangles = 1;
                } else if (cornerCount == 4) {
                    if (ReserveSpritePrimitives(1, ((SlopeDrawerQuads *)this)->quadList)) {
                        for (n = 0; n < 4; n++) {
                            curPieceCorner = *(int *)((char *)slopePieceOrder + theHalf * 16 + n * 4);
                            this->DivideByDepth((int)ownCutCorners + curPieceCorner * 16, (int)&screenXCNow);
                            vertexC = (SlopePieceVertex *)((int)((SlopeDrawerQuads *)this)->quadList->currentVertices + n * 32);
                            vertexC->x = screenXCNow;
                            vertexC->y = pieceYUsed;
                            vertexC->z = onePieceZ;
                            vertexC->rhw = myPieceInverse;
                            vertexC->colour = colour;
                        }
                    }
                    ((SlopeDrawerQuads *)this)->hasQuads = 1;
                }
            }
        }
    }
}

/* WHAT IT DOES: Sends the faces of the slope that were gathered to the screen.
 * HOW: Draws and empties each of the two lists if something waits in it.
 * Entry: this = the drawer.
 * Exit: nothing. */
/* @implements 0x0072B352 ff7 Object::FlushSlopeLists */
void Object::FlushSlopeLists(void)
{
    if (((SlopeDrawerFlush *)this)->hasTriangles) {
        DrawSpriteBlocks(((SlopeDrawerFlush *)this)->triangleList, ((SlopeDrawerFlush *)this)->graphics);
        ForgetSpriteBlocks(((SlopeDrawerFlush *)this)->triangleList);
        ((SlopeDrawerFlush *)this)->hasTriangles = 0;
    }
    if (((SlopeDrawerFlush *)this)->hasQuads) {
        DrawSpriteBlocks(((SlopeDrawerFlush *)this)->quadList, ((SlopeDrawerFlush *)this)->graphics);
        ForgetSpriteBlocks(((SlopeDrawerFlush *)this)->quadList);
        ((SlopeDrawerFlush *)this)->hasQuads = 0;
    }
}
