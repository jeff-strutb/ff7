#include "game.h"

/* WHAT IT DOES: Rounds a float to the nearest whole number.
 * HOW: A half goes to the even neighbour. Written out here as plain C++; hand-written assembly
 *      in the original, which lets the floating point unit do it in one step. What does not fit
 *      in 64 bits gives 0. The original stores the eight bytes where it has room for four and
 *      so loses two registers of its caller, which keeps nothing in them.
 * Entry: the float.
 * Exit: the whole number. */
/* @behaves 0x00755240 ff7 RoundToNearest */
int RoundToNearest(float number)
{
    __int64 whole;
    float part;
    float rest;

    if (!(number >= -9223372036854775808.0f) || !(number < 9223372036854775808.0f)) {
        return 0;
    }
    whole = (__int64)number;
    part = (float)whole;
    rest = number - part;
    if (rest > 0.5f || (rest == 0.5f && (whole & 1))) {
        whole++;
    } else if (rest < -0.5f || (rest == -0.5f && (whole & 1))) {
        whole--;
    }
    return (int)whole;
}

/* WHAT IT DOES: Turns the corner points of one ground mesh to the view and lets the far ground
 *      sink, so that the world looks round.
 * HOW: Takes the present PSX matrix as the view matrix and joins it with the lights and with
 *      the projection. Copies the points to worldVertices as floats and works out the depth of
 *      each. A point beyond the start of the curve sinks by the square of its distance beyond
 *      it divided by 64 plus its distance from the middle of the screen divided by 32. The sum
 *      for a point is done one turn of the loop later, so the loop runs 122 times.
 * Entry: the points of the mesh and the distance from which the ground curves down.
 * Exit: worldVertices, the two matrices and the depths are set. */
/* @implements 0x0075525D ff7 TurnWorldMeshVertices */
void TurnWorldMeshVertices(WorldVertex *vertices, int curveStart)
{
    float drop;
    float sidePart;
    float curClipPoint[3];
    float clipW;
    int ownVertex;
    int centreX;
    int thisDistance;
    int theScreenX;

    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)worldGroundMatrix);
    PrepareLightMatrix((Matrix4 *)worldGroundMatrix, (int)worldGroundLight);
    MakePointToScreenMatrix((int)worldGroundMatrix, (int)worldScreenMatrix);
    centreX = (worldScreenWidth >> 1) + worldScreenLeft;
    thisDistance = 0;
    ownVertex = 0;
    do {
        worldVertices[ownVertex].x = (float)vertices->x;
        worldVertices[ownVertex].y = (float)vertices->y;
        worldVertices[ownVertex].z = (float)vertices->z;
        TransformPointToClip((int)worldScreenMatrix, ownVertex * 12 + (int)&worldVertices[0].x, (int)curClipPoint);
        TransformPointDepth((int)worldGroundMatrix, ownVertex * 12 + (int)&worldVertices[0].x, ownVertex * 12 + (int)&worldScreenPoints[0].x);
        vertices++;
        thisDistance -= curveStart;
        ownVertex++;
        if (thisDistance > 0) {
            drop = (float)thisDistance * 0.015625f;
            theScreenX += -centreX;
            if (theScreenX < 0) {
                theScreenX = 0 - theScreenX;
            }
            sidePart = (float)theScreenX * 0.03125f;
            drop += sidePart;
            drop *= drop;
            worldVertices[ownVertex - 2].y -= drop;
        }
        thisDistance = ((int (*)(int))RoundToNearest)(*(int *)((char *)worldScreenPoints + (ownVertex - 1) * 12 + 8));
        theScreenX = RoundToNearest(curClipPoint[0] / clipW);
        thisDistance >>= 2;
    } while (ownVertex < 122);
}

/* WHAT IT DOES: Projects the turned points of a ground mesh to the screen and notes which of
 *      them are inside the picture.
 * HOW: Works on three points at a time, 42 groups in all. The clip coordinates go to one table,
 *      the screen places to another. The mark of a point has bit 0 set when it is inside from
 *      left to right and bit 8 when it is inside from top to bottom.
 * Entry: none; uses worldVertices and the screen matrix.
 * Exit: the clip points, screen points and marks are set. */
/* @implements 0x00755413 ff7 ProjectWorldMeshVertices */
void ProjectWorldMeshVertices(void)
{
    float thirdRhw;
    float inverseBHere;
    float thisInverseA;
    int indexNow;
    int yC;
    int groups;
    int yB;
    int yA;
    int xC;
    int theInside;
    int xB;
    int xA;
    int bottomHere;
    int theTop;
    int right;
    int thisLeft;

    indexNow = 0;
    thisLeft = worldScreenLeft;
    theTop = worldScreenTop;
    right = worldScreenWidth + worldScreenLeft;
    bottomHere = worldScreenHeight + worldScreenTop;
    TransformPointToClip((int)worldScreenMatrix, indexNow * 12 + (int)&worldVertices[0].x, indexNow * 16 + (int)&worldClipPoints[0].x);
    TransformPointToClip((int)worldScreenMatrix, (indexNow + 1) * 12 + (int)&worldVertices[0].x, (indexNow + 1) * 16 + (int)&worldClipPoints[0].x);
    TransformPointToClip((int)worldScreenMatrix, (indexNow + 2) * 12 + (int)&worldVertices[0].x, (indexNow + 2) * 16 + (int)&worldClipPoints[0].x);
    groups = 41;
    for (indexNow = 3; groups > 0; groups--, indexNow += 3) {
        TransformPointToClip((int)worldScreenMatrix, indexNow * 12 + (int)&worldVertices[0].x, indexNow * 16 + (int)&worldClipPoints[0].x);
        TransformPointToClip((int)worldScreenMatrix, (indexNow + 1) * 12 + (int)&worldVertices[0].x, (indexNow + 1) * 16 + (int)&worldClipPoints[0].x);
        TransformPointToClip((int)worldScreenMatrix, (indexNow + 2) * 12 + (int)&worldVertices[0].x, (indexNow + 2) * 16 + (int)&worldClipPoints[0].x);
        thisInverseA = 1.0f / worldClipPoints[indexNow - 3].w;
        inverseBHere = 1.0f / worldClipPoints[indexNow - 2].w;
        thirdRhw = 1.0f / worldClipPoints[indexNow - 1].w;
        worldScreenPoints[indexNow - 3].x = worldClipPoints[indexNow - 3].x * thisInverseA;
        worldScreenPoints[indexNow - 3].y = worldClipPoints[indexNow - 3].y * thisInverseA;
        worldScreenPoints[indexNow - 2].x = worldClipPoints[indexNow - 2].x * inverseBHere;
        worldScreenPoints[indexNow - 2].y = worldClipPoints[indexNow - 2].y * inverseBHere;
        worldScreenPoints[indexNow - 1].x = worldClipPoints[indexNow - 1].x * thirdRhw;
        worldScreenPoints[indexNow - 1].y = worldClipPoints[indexNow - 1].y * thirdRhw;
        xA = ((int (*)(int))RoundToNearest)(*(int *)((char *)worldScreenPoints + (indexNow - 3) * 12));
        yA = ((int (*)(int))RoundToNearest)(*(int *)((char *)worldScreenPoints + (indexNow - 3) * 12 + 4));
        xB = ((int (*)(int))RoundToNearest)(*(int *)((char *)worldScreenPoints + (indexNow - 2) * 12));
        yB = ((int (*)(int))RoundToNearest)(*(int *)((char *)worldScreenPoints + (indexNow - 2) * 12 + 4));
        xC = ((int (*)(int))RoundToNearest)(*(int *)((char *)worldScreenPoints + (indexNow - 1) * 12));
        yC = ((int (*)(int))RoundToNearest)(*(int *)((char *)worldScreenPoints + (indexNow - 1) * 12 + 4));
        worldVertexMarksBackThree[indexNow] = xA < right & xA >= thisLeft;
        theInside = yA < bottomHere & yA >= theTop;
        worldVertexMarksBackThree[indexNow] |= theInside * 256;
        worldVertexMarksBackTwo[indexNow] = xB < right & xB >= thisLeft;
        theInside = yB < bottomHere & yB >= theTop;
        worldVertexMarksBackTwo[indexNow] |= theInside * 256;
        worldVertexMarksBackOne[indexNow] = xC < right & xC >= thisLeft;
        theInside = yC < bottomHere & yC >= theTop;
        worldVertexMarksBackOne[indexNow] |= theInside * 256;
    }
}

/* WHAT IT DOES: Lights and draws the triangles of one ground mesh.
 * HOW: Leaves out a triangle whose corners are all beyond the same border of the picture, that
 *      faces away, or that has a corner behind the view. A triangle nearer than
 *      worldBlockedDistance that covers the middle of the screen sets worldViewBlocked; the
 *      test from top to bottom compares with the middle of the width, too. Under water each
 *      corner gets its colour from the fog table by the depth of the triangle, in steps, and
 *      the last entry beyond the end. Then each corner is lit with its normal and written to
 *      the drawing list of the triangle's texture. The room for primitives handed in is counted
 *      up but not written.
 * Entry: the first triangle, the end of the triangles, the normals and the room for primitives.
 * Exit: the triangles are in the drawing lists of their textures; worldPathTriangle is cleared
 *        when it was met. */
/* @implements 0x0075583C ff7 DrawWorldMeshTriangles */
void DrawWorldMeshTriangles(WorldTriangle *triangles, int trianglesEnd, int normals, int primitives)
{
    GroundCornerThird *curThirdCorner;
    float thirdRhw;
    GroundCornerSecond *thisSecondCorner;
    float curSecondRhw;
    GroundCornerFirst *firstCorner;
    float ownFirstRhw;
    int ownFirstLit;
    u8 isBeyond;
    int farthest;
    int thirdLit;
    float ownSecondToThird;
    u8 myAnyBeyond;
    int litB;
    int firstBlue;
    int theFirstGreen;
    int redAHere;
    int firstAlpha;
    int thisSecondBlue;
    int greenB;
    int redB;
    int alphaB;
    int thirdBlueHere;
    int greenCNow;
    int redCVar;
    int thirdAlphaValue;
    float firstToThird;
    u8 theBeforeAny;
    float textureVc;
    float oneDepthRest;
    PsxShortVector *thirdNormalNow;
    int textureCur;
    float textureVbNow;
    float normalXc;
    float thirdNormalYHeld;
    float normalZcHeld;
    int marksWord;
    PsxShortVector *normalBLocal;
    u8 before;
    float textureVaHeld;
    float secondNormalX;
    float secondNormalY;
    float secondNormalZKept;
    float centreX;
    PsxShortVector *normalAPtr;
    int stepValue;
    int ownNearCorner;
    int middleCornerKept;
    float normalXaVar;
    float theFirstNormalY;
    float ownNormalZa;
    float thisTextureUc;
    float secondU;
    float ownArea;
    int deepestHeld;
    float firstUCur;
    int firstPixelHere;
    int secondPixelNow;
    int thirdPixelHere;
    int *myInfo;
    int distanceNow;
    int oneFogEntry;
    int ownSpare;
    WorldTriangle *oneTriangle;

    ownSpare = 0;
    thirdPixelHere = -1;
    secondPixelNow = thirdPixelHere;
    firstPixelHere = secondPixelNow;
    redCVar = 0x437f0000;
    redB = redCVar;
    redAHere = redB;
    greenCNow = 0x437f0000;
    greenB = greenCNow;
    theFirstGreen = greenB;
    thirdBlueHere = 0x437f0000;
    thisSecondBlue = thirdBlueHere;
    firstBlue = thisSecondBlue;
    thirdAlphaValue = 0x437f0000;
    alphaB = thirdAlphaValue;
    firstAlpha = alphaB;
    centreX = (float)((worldScreenWidth >> 1) + worldScreenLeft);
    oneTriangle = triangles;
    do {
        marksWord = worldVertexMarks[oneTriangle->vertexA] | worldVertexMarks[oneTriangle->vertexB] | worldVertexMarks[oneTriangle->vertexC];
        if (!(marksWord & 0xff) | !(marksWord & 0xff00)) {
            goto nextTriangle;
        }
        oneDepthRest = worldScreenPoints[oneTriangle->vertexA].z - worldScreenPoints[oneTriangle->vertexB].z;
        deepestHeld = *(int *)((char *)worldScreenPoints + oneTriangle->vertexC * 12 + 8);
        ownArea = GetScreenTriangleArea(&worldScreenPoints[oneTriangle->vertexA], &worldScreenPoints[oneTriangle->vertexB], &worldScreenPoints[oneTriangle->vertexC]);
        if (!worldPathTriangle) {
            goto testThirdCorner;
        }
        if (((int)worldPathTriangle - (int)oneTriangle) / 12) {
            goto testThirdCorner;
        }
        worldPathTriangle = 0;
testThirdCorner:
        firstToThird = worldScreenPoints[oneTriangle->vertexA].z - worldScreenPoints[oneTriangle->vertexC].z;
        normalAPtr = (PsxShortVector *)(normals + oneTriangle->vertexA * 8);
        if (((int (*)(int))RoundToNearest)(*(int *)&ownArea) < 0) {
            goto nextTriangle;
        }
        normalBLocal = (PsxShortVector *)(normals + oneTriangle->vertexB * 8);
        if (((int (*)(int))RoundToNearest)(*(int *)&oneDepthRest) < 0) {
            goto testOtherEdge;
        }
        thirdNormalNow = (PsxShortVector *)(normals + oneTriangle->vertexC * 8);
        if (((int (*)(int))RoundToNearest)(*(int *)&firstToThird) < 0) {
            goto testDistance;
        }
        deepestHeld = *(int *)((char *)worldScreenPoints + oneTriangle->vertexA * 12 + 8);
        goto testDistance;
testOtherEdge:
        ownSecondToThird = worldScreenPoints[oneTriangle->vertexB].z - worldScreenPoints[oneTriangle->vertexC].z;
        thirdNormalNow = (PsxShortVector *)(normals + oneTriangle->vertexC * 8);
        if (((int (*)(int))RoundToNearest)(*(int *)&ownSecondToThird) < 0) {
            goto testDistance;
        }
        deepestHeld = *(int *)((char *)worldScreenPoints + oneTriangle->vertexB * 12 + 8);
testDistance:
        distanceNow = ((int (*)(int))RoundToNearest)(deepestHeld) - worldBlockedDistance;
        if (distanceNow > 0) {
            goto testNearPlane;
        }
        theBeforeAny = worldScreenPoints[oneTriangle->vertexA].x < centreX;
        myAnyBeyond = centreX < worldScreenPoints[oneTriangle->vertexA].x;
        before = worldScreenPoints[oneTriangle->vertexB].x < centreX;
        isBeyond = centreX < worldScreenPoints[oneTriangle->vertexB].x;
        theBeforeAny |= before;
        myAnyBeyond |= isBeyond;
        before = worldScreenPoints[oneTriangle->vertexC].x < centreX;
        isBeyond = centreX < worldScreenPoints[oneTriangle->vertexC].x;
        theBeforeAny |= before;
        myAnyBeyond |= isBeyond;
        theBeforeAny &= myAnyBeyond;
        if (!theBeforeAny) {
            goto testNearPlane;
        }
        theBeforeAny = worldScreenPoints[oneTriangle->vertexA].y < centreX;
        myAnyBeyond = centreX < worldScreenPoints[oneTriangle->vertexA].y;
        before = worldScreenPoints[oneTriangle->vertexB].y < centreX;
        isBeyond = centreX < worldScreenPoints[oneTriangle->vertexB].y;
        theBeforeAny |= before;
        myAnyBeyond |= isBeyond;
        before = worldScreenPoints[oneTriangle->vertexC].y < centreX;
        isBeyond = centreX < worldScreenPoints[oneTriangle->vertexC].y;
        theBeforeAny |= before;
        myAnyBeyond |= isBeyond;
        theBeforeAny &= myAnyBeyond;
        if (!theBeforeAny) {
            goto testNearPlane;
        }
        worldViewBlocked = 1;
testNearPlane:
        if (((int (*)(int))RoundToNearest)(*(int *)((char *)worldClipPoints + oneTriangle->vertexA * 16 + 12)) > 0 && (((int (*)(int))RoundToNearest)(*(int *)((char *)worldClipPoints + oneTriangle->vertexB * 16 + 12)) > 0 && ((int (*)(int))RoundToNearest)(*(int *)((char *)worldClipPoints + oneTriangle->vertexC * 16 + 12)) > 0)) {
            stepValue = 0;
            if (!underwaterFogStart) {
                goto writeTriangle;
            }
            SortCornersByDepth((int *)(oneTriangle->vertexA * 12 + (int)&worldScreenPoints[0].z), (int *)(oneTriangle->vertexB * 12 + (int)&worldScreenPoints[0].z), (int *)(oneTriangle->vertexC * 12 + (int)&worldScreenPoints[0].z), &ownNearCorner, &middleCornerKept, &farthest);
            *(int *)((char *)&firstPixelHere + ownNearCorner * 4) = underwaterFogPixels[0];
            *(int *)((char *)&firstPixelHere + middleCornerKept * 4) = underwaterFogPixelMiddle;
            *(int *)((char *)&firstPixelHere + farthest * 4) = underwaterFogPixelFar;
            *(int *)((char *)&redAHere + ownNearCorner * 16) = *(int *)((char *)underwaterFogColours + 8);
            *(int *)((char *)&redAHere + middleCornerKept * 16) = underwaterFogMiddleRed;
            *(int *)((char *)&redAHere + farthest * 16) = underwaterFogFarRed;
            *(int *)((char *)&theFirstGreen + ownNearCorner * 16) = *(int *)((char *)underwaterFogColours + 4);
            *(int *)((char *)&theFirstGreen + middleCornerKept * 16) = underwaterFogMiddleGreen;
            *(int *)((char *)&theFirstGreen + farthest * 16) = underwaterFogFarGreen;
            *(int *)((char *)&firstBlue + ownNearCorner * 16) = *(int *)underwaterFogColours;
            *(int *)((char *)&firstBlue + middleCornerKept * 16) = underwaterFogMiddleBlue;
            *(int *)((char *)&firstBlue + farthest * 16) = underwaterFogFarBlue;
            thirdAlphaValue = 0x437f0000;
            alphaB = thirdAlphaValue;
            firstAlpha = alphaB;
            distanceNow = ((int (*)(int))RoundToNearest)(deepestHeld) - underwaterFogStart;
            if (distanceNow <= 0) {
                goto writeTriangle;
            }
            distanceNow = (u32)distanceNow >> 3;
            distanceNow &= 0xffc0;
            stepValue = distanceNow;
            oneFogEntry = (u32)(stepValue + 64) >> 2;
            *(int *)((char *)&firstPixelHere + ownNearCorner * 4) = underwaterFogPixelsBackEight[oneFogEntry];
            *(int *)((char *)&firstPixelHere + middleCornerKept * 4) = fadeLayerHoldTimes[oneFogEntry];
            *(int *)((char *)&firstPixelHere + farthest * 4) = underwaterFogPixels[oneFogEntry];
            *(int *)((char *)&firstBlue + ownNearCorner * 16) = *(int *)((char *)underwaterFogColours + (oneFogEntry - 8) * 16);
            *(int *)((char *)&theFirstGreen + ownNearCorner * 16) = *(int *)((char *)underwaterFogColours + (oneFogEntry - 4) * 16 + 4);
            *(int *)((char *)&redAHere + ownNearCorner * 16) = *(int *)((char *)underwaterFogColours + oneFogEntry * 16 + 8);
            *(int *)((char *)&firstAlpha + ownNearCorner * 16) = 0x437f0000;
            *(int *)((char *)&firstBlue + middleCornerKept * 16) = *(int *)((char *)underwaterFogColours + (oneFogEntry - 8) * 16);
            *(int *)((char *)&theFirstGreen + middleCornerKept * 16) = *(int *)((char *)underwaterFogColours + (oneFogEntry - 4) * 16 + 4);
            *(int *)((char *)&redAHere + middleCornerKept * 16) = *(int *)((char *)underwaterFogColours + oneFogEntry * 16 + 8);
            *(int *)((char *)&firstAlpha + middleCornerKept * 16) = 0x437f0000;
            *(int *)((char *)&firstBlue + farthest * 16) = *(int *)((char *)underwaterFogColours + (oneFogEntry - 8) * 16);
            *(int *)((char *)&theFirstGreen + farthest * 16) = *(int *)((char *)underwaterFogColours + (oneFogEntry - 4) * 16 + 4);
            *(int *)((char *)&redAHere + farthest * 16) = *(int *)((char *)underwaterFogColours + oneFogEntry * 16 + 8);
            *(int *)((char *)&firstAlpha + farthest * 16) = 0x437f0000;
            distanceNow -= 960;
            if (distanceNow <= 0) {
                goto writeTriangle;
            }
            stepValue = 255;
            *(int *)((char *)&firstPixelHere + ownNearCorner * 4) = underwaterFogPixelsBackEight[stepValue];
            *(int *)((char *)&firstPixelHere + middleCornerKept * 4) = fadeLayerHoldTimes[stepValue];
            *(int *)((char *)&firstPixelHere + farthest * 4) = underwaterFogPixels[stepValue];
            *(int *)((char *)&firstBlue + ownNearCorner * 16) = *(int *)((char *)underwaterFogColours + (stepValue - 8) * 16);
            *(int *)((char *)&theFirstGreen + ownNearCorner * 16) = *(int *)((char *)underwaterFogColours + (stepValue - 4) * 16 + 4);
            *(int *)((char *)&redAHere + ownNearCorner * 16) = *(int *)((char *)underwaterFogColours + stepValue * 16 + 8);
            *(int *)((char *)&firstAlpha + ownNearCorner * 16) = 0x437f0000;
            *(int *)((char *)&firstBlue + middleCornerKept * 16) = *(int *)((char *)underwaterFogColours + (stepValue - 8) * 16);
            *(int *)((char *)&theFirstGreen + middleCornerKept * 16) = *(int *)((char *)underwaterFogColours + (stepValue - 4) * 16 + 4);
            *(int *)((char *)&redAHere + middleCornerKept * 16) = *(int *)((char *)underwaterFogColours + stepValue * 16 + 8);
            *(int *)((char *)&firstAlpha + middleCornerKept * 16) = 0x437f0000;
            *(int *)((char *)&firstBlue + farthest * 16) = *(int *)((char *)underwaterFogColours + (stepValue - 8) * 16);
            *(int *)((char *)&theFirstGreen + farthest * 16) = *(int *)((char *)underwaterFogColours + (stepValue - 4) * 16 + 4);
            *(int *)((char *)&redAHere + farthest * 16) = *(int *)((char *)underwaterFogColours + stepValue * 16 + 8);
            *(int *)((char *)&firstAlpha + farthest * 16) = 0x437f0000;
writeTriangle:
            myInfo = (int *)((int)oneTriangle + 8);
            textureCur = *myInfo;
            textureCur >>= 14;
            textureCur &= 0x7fc;
            textureCur >>= 2;
            if (ReserveSpritePrimitives(1, (DrawingList *)worldTextures[textureCur]) && IsWorldDrawingOn()) {
                firstUCur = (float)(oneTriangle->textureUa - worldTextureOrigins[textureCur].left) * *(float *)((char *)worldTextures[textureCur] + 36);
                textureVaHeld = (float)(oneTriangle->textureVa - worldTextureOrigins[textureCur].top) * *(float *)((char *)worldTextures[textureCur] + 40);
                secondU = (float)(oneTriangle->textureUb - worldTextureOrigins[textureCur].left) * *(float *)((char *)worldTextures[textureCur] + 36);
                textureVbNow = (float)(oneTriangle->textureVb - worldTextureOrigins[textureCur].top) * *(float *)((char *)worldTextures[textureCur] + 40);
                thisTextureUc = (float)(oneTriangle->textureUc - worldTextureOrigins[textureCur].left) * *(float *)((char *)worldTextures[textureCur] + 36);
                textureVc = (float)(oneTriangle->textureVc - worldTextureOrigins[textureCur].top) * *(float *)((char *)worldTextures[textureCur] + 40);
                normalXaVar = (float)normalAPtr->x * 0.00024414062f;
                theFirstNormalY = (float)normalAPtr->y * 0.00024414062f;
                ownNormalZa = (float)normalAPtr->z * 0.00024414062f;
                secondNormalX = (float)normalBLocal->x * 0.00024414062f;
                secondNormalY = (float)normalBLocal->y * 0.00024414062f;
                secondNormalZKept = (float)normalBLocal->z * 0.00024414062f;
                normalXc = (float)thirdNormalNow->x * 0.00024414062f;
                thirdNormalYHeld = (float)thirdNormalNow->y * 0.00024414062f;
                normalZcHeld = (float)thirdNormalNow->z * 0.00024414062f;
                LightVertex((int)worldGroundLight + 248, (int)&normalXaVar, (int)&firstBlue, (int)&firstPixelHere, (int)&ownFirstLit);
                LightVertex((int)worldGroundLight + 248, (int)&secondNormalX, (int)&thisSecondBlue, (int)&secondPixelNow, (int)&litB);
                LightVertex((int)worldGroundLight + 248, (int)&normalXc, (int)&thirdBlueHere, (int)&thirdPixelHere, (int)&thirdLit);
                ownFirstRhw = 1.0f / worldClipPoints[oneTriangle->vertexA].w;
                firstCorner = (GroundCornerFirst *)*(int *)((char *)worldTextures[textureCur] + 112);
                firstCorner->x = worldClipPoints[oneTriangle->vertexA].x * ownFirstRhw;
                firstCorner->y = worldClipPoints[oneTriangle->vertexA].y * ownFirstRhw;
                firstCorner->z = worldClipPoints[oneTriangle->vertexA].z * ownFirstRhw;
                firstCorner->rhw = *(int *)&ownFirstRhw;
                firstCorner->colour = ownFirstLit;
                firstCorner->u = *(int *)&firstUCur;
                firstCorner->v = *(int *)&textureVaHeld;
                curSecondRhw = 1.0f / worldClipPoints[oneTriangle->vertexB].w;
                thisSecondCorner = (GroundCornerSecond *)(*(int *)((char *)worldTextures[textureCur] + 112) + 32);
                thisSecondCorner->x = worldClipPoints[oneTriangle->vertexB].x * curSecondRhw;
                thisSecondCorner->y = worldClipPoints[oneTriangle->vertexB].y * curSecondRhw;
                thisSecondCorner->z = worldClipPoints[oneTriangle->vertexB].z * curSecondRhw;
                thisSecondCorner->rhw = *(int *)&curSecondRhw;
                thisSecondCorner->colour = litB;
                thisSecondCorner->u = *(int *)&secondU;
                thisSecondCorner->v = *(int *)&textureVbNow;
                thirdRhw = 1.0f / worldClipPoints[oneTriangle->vertexC].w;
                curThirdCorner = (GroundCornerThird *)(*(int *)((char *)worldTextures[textureCur] + 112) + 64);
                curThirdCorner->x = worldClipPoints[oneTriangle->vertexC].x * thirdRhw;
                curThirdCorner->y = worldClipPoints[oneTriangle->vertexC].y * thirdRhw;
                curThirdCorner->z = worldClipPoints[oneTriangle->vertexC].z * thirdRhw;
                curThirdCorner->rhw = *(int *)&thirdRhw;
                curThirdCorner->colour = thirdLit;
                curThirdCorner->u = *(int *)&thisTextureUc;
                curThirdCorner->v = *(int *)&textureVc;
            }
        }
        primitives += 40;
nextTriangle:
        oneTriangle++;
    } while ((int)oneTriangle != trianglesEnd);
}

/* WHAT IT DOES: Tells whether a place lies in a ground triangle and gives the height of the
 *      ground there.
 * HOW: The place must be on the inner side of all three edges, seen from above. The height
 *      comes from the plane of the triangle. For a triangle that stands upright it is the mean
 *      height of the corners.
 * Entry: the triangle, the place inside the mesh and where the height goes. The corners are
 *        read from worldVertices.
 * Exit: 1 when the place is inside, else 0; the height is only written when it is inside. */
/* @implements 0x00756A0F ff7 GetTriangleHeight */
int GetTriangleHeight(WorldTriangle *triangle, PsxShortVector *place, int *heightOut)
{
    float thisEdgeX;
    float thisEdgeY;
    float edgeZUsed;
    float height;
    float myPartZ;
    float slopeX;
    float total;
    float curNormalX;
    float normalY;
    float normalZHeld;
    float curPlaceX;
    float placeYWord;
    float placeZ;
    float otherXWord;
    float toPlaceY;
    float otherZ;

    curPlaceX = (float)place->x;
    placeYWord = (float)place->y;
    placeZ = (float)place->z;
    toPlaceY = 0.0f;
    thisEdgeY = toPlaceY;
    thisEdgeX = worldVertices[triangle->vertexB].x - worldVertices[triangle->vertexA].x;
    edgeZUsed = worldVertices[triangle->vertexB].z - worldVertices[triangle->vertexA].z;
    otherZ = placeZ - worldVertices[triangle->vertexA].z;
    otherXWord = curPlaceX - worldVertices[triangle->vertexA].x;
    normalY = edgeZUsed * otherXWord - thisEdgeX * otherZ;
    if (((int (*)(int))RoundToNearest)(*(int *)&normalY) > 0) {
        goto noTriangle;
    }
    thisEdgeX = worldVertices[triangle->vertexC].x - worldVertices[triangle->vertexB].x;
    edgeZUsed = worldVertices[triangle->vertexC].z - worldVertices[triangle->vertexB].z;
    otherZ = placeZ - worldVertices[triangle->vertexB].z;
    otherXWord = curPlaceX - worldVertices[triangle->vertexB].x;
    normalY = edgeZUsed * otherXWord - thisEdgeX * otherZ;
    if (((int (*)(int))RoundToNearest)(*(int *)&normalY) > 0) {
        goto noTriangle;
    }
    thisEdgeX = worldVertices[triangle->vertexA].x - worldVertices[triangle->vertexC].x;
    edgeZUsed = worldVertices[triangle->vertexA].z - worldVertices[triangle->vertexC].z;
    otherZ = placeZ - worldVertices[triangle->vertexC].z;
    otherXWord = curPlaceX - worldVertices[triangle->vertexC].x;
    normalY = edgeZUsed * otherXWord - thisEdgeX * otherZ;
    if (((int (*)(int))RoundToNearest)(*(int *)&normalY) > 0) {
        goto noTriangle;
    }
    thisEdgeX = worldVertices[triangle->vertexB].x - worldVertices[triangle->vertexA].x;
    thisEdgeY = worldVertices[triangle->vertexB].y - worldVertices[triangle->vertexA].y;
    otherXWord = worldVertices[triangle->vertexC].x - worldVertices[triangle->vertexA].x;
    toPlaceY = worldVertices[triangle->vertexC].y - worldVertices[triangle->vertexA].y;
    edgeZUsed = worldVertices[triangle->vertexB].z - worldVertices[triangle->vertexA].z;
    otherZ = worldVertices[triangle->vertexC].z - worldVertices[triangle->vertexA].z;
    CrossWorldVectors((FloatVector *)&thisEdgeX, (FloatVector *)&otherXWord, (FloatVector *)&curNormalX);
    normalY *= 0.00390625f;
    if (!((int (*)(int))RoundToNearest)(*(int *)&normalY)) {
        goto takeMeanHeight;
    }
    total = normalY * worldVertices[triangle->vertexA].y;
    curNormalX *= 0.00390625f;
    slopeX = worldVertices[triangle->vertexA].x - curPlaceX;
    slopeX *= curNormalX;
    normalZHeld *= 0.00390625f;
    myPartZ = worldVertices[triangle->vertexA].z - placeZ;
    myPartZ *= normalZHeld;
    total = slopeX + myPartZ + total;
    height = total / normalY;
    goto giveHeight;
takeMeanHeight:
    total = worldVertices[triangle->vertexA].y + worldVertices[triangle->vertexB].y + worldVertices[triangle->vertexC].y;
    height = total * 0.33333334f;
giveHeight:
    *heightOut = ((int (*)(int))RoundToNearest)(*(int *)&height);
    return 1;
noTriangle:
    return 0;
}

/* WHAT IT DOES: Gives the outer product of two vectors of floats.
 * HOW: The result stands upright on both. It must not go to the place of one of the two
 *      vectors.
 * Entry: the two vectors and where the result goes.
 * Exit: the result is written. */
/* @implements 0x00756E14 ff7 CrossWorldVectors */
void CrossWorldVectors(FloatVector *first, FloatVector *second, FloatVector *result)
{
    result->x = first->y * second->z - first->z * second->y;
    result->y = first->z * second->x - first->x * second->z;
    result->z = first->x * second->y - first->y * second->x;
}

/* WHAT IT DOES: Gives twice the area of a triangle on the screen; its sign tells which side is
 *      seen.
 * HOW: Uses only x and y of the three corners.
 * Entry: the three corners.
 * Exit: the value; below 0 for a triangle that faces away. */
/* @implements 0x00756E74 ff7 GetScreenTriangleArea */
float GetScreenTriangleArea(FloatVector *cornerA, FloatVector *cornerB, FloatVector *cornerC)
{
    float area;

    area = cornerA->x * cornerB->y + cornerB->x * cornerC->y + cornerC->x * cornerA->y - cornerA->x * cornerC->y - cornerB->x * cornerA->y - cornerC->x * cornerB->y;
    return area;
}

/* WHAT IT DOES: Puts the three corners of a triangle in the order of their depth.
 * HOW: Finds the number of the corner with the greatest depth, then compares the other two.
 * Entry: the three depths and where the numbers of the nearest, the middle and the farthest
 *        corner go.
 * Exit: the three numbers, each 0 to 2. */
/* @implements 0x00756ECB ff7 SortCornersByDepth */
void SortCornersByDepth(int *firstAt, int *secondAt, int *thirdAt, int *nearestOut, int *middleOut, int *farthestOut)
{
    int myOther;
    float depthA;
    float theDepthB;
    float depthC;
    int curFarCorner;

    *(int *)&depthA = *firstAt;
    *(int *)&theDepthB = *secondAt;
    *(int *)&depthC = *thirdAt;
    myOther = depthA < theDepthB;
    curFarCorner = *(float *)((char *)&depthA + myOther * 4) < depthC ? 2 : myOther;
    if (curFarCorner) {
        *farthestOut = curFarCorner;
        if (curFarCorner == 1) {
            myOther = 2;
        } else {
            myOther = 1;
        }
        if (depthA < *(float *)((char *)&depthA + myOther * 4)) {
            *nearestOut = 0;
            *middleOut = myOther;
        } else {
            *nearestOut = myOther;
            *middleOut = 0;
        }
    } else {
        *farthestOut = 0;
        if (theDepthB < depthC) {
            *nearestOut = 1;
            *middleOut = 2;
        } else {
            *nearestOut = 2;
            *middleOut = 1;
        }
    }
}

/* WHAT IT DOES: Moves the texture corners of ground triangles a little towards the middle, so
 *      that no strip of the neighbour picture shows at the edges.
 * HOW: Takes the mean of the three corners, once for each direction, and changes each corner by
 *      the same amount. A corner that lies on the mean is moved away, too.
 * Entry: the first triangle, the end of the triangles and the number of pixels.
 * Exit: the texture corners are changed. */
/* @implements 0x00756FCD ff7 ShrinkWorldTextureCorners */
void ShrinkWorldTextureCorners(WorldTriangle *triangles, int trianglesEnd, u8 inset)
{
    int meanV;
    int meanU;
    WorldTriangle *theTriangle;

    theTriangle = triangles;
    while ((int)theTriangle != trianglesEnd) {
        meanU = (theTriangle->textureUa + theTriangle->textureUb + theTriangle->textureUc) / 3;
        meanV = (theTriangle->textureVa + theTriangle->textureVb + theTriangle->textureVc) / 3;
        if (meanU < theTriangle->textureUa) {
            theTriangle->textureUa -= inset;
        } else {
            theTriangle->textureUa += inset;
        }
        if (meanU < theTriangle->textureUb) {
            theTriangle->textureUb -= inset;
        } else {
            theTriangle->textureUb += inset;
        }
        if (meanU < theTriangle->textureUc) {
            theTriangle->textureUc -= inset;
        } else {
            theTriangle->textureUc += inset;
        }
        if (meanV < theTriangle->textureVa) {
            theTriangle->textureVa -= inset;
        } else {
            theTriangle->textureVa += inset;
        }
        if (meanV < theTriangle->textureVb) {
            theTriangle->textureVb -= inset;
        } else {
            theTriangle->textureVb += inset;
        }
        if (meanV < theTriangle->textureVc) {
            theTriangle->textureVc -= inset;
        } else {
            theTriangle->textureVc += inset;
        }
        theTriangle++;
    }
}
