#include "game.h"

/* WHAT IT DOES: Clears a triangle clipper.
 * HOW: All of its 4,852 bytes become 0.
 * Entry: the clipper.
 * Exit: the clipper is empty. */
/* @implements 0x006A5720 ff7 ClearTriangleClipper */
void ClearTriangleClipper(int clipper)
{
    ClearMemory(0x12f4, clipper);
}

/* WHAT IT DOES: Sets the six sides a clipper cuts at.
 * HOW: Left, right, top and bottom come from the viewport, with right and bottom one pixel
 *      behind the last. Near and far come from the view, the far one 5 nearer than the far
 *      plane.
 * Entry: the clipper and the graphics record.
 * Exit: the sides are set. */
/* @implements 0x006A5736 ff7 SetTriangleClipSides */
void SetTriangleClipSides(TriangleClipSides *clipper, GraphicsState *graphics)
{
    clipper->leftSide = (float)graphics->viewportX;
    clipper->rightSide = (float)graphics->viewportRight + 1.0f;
    clipper->topSide = (float)graphics->viewportY;
    clipper->bottomSide = (float)graphics->viewportBottom + 1.0f;
    clipper->nearSide = graphics->nearPlane;
    clipper->farSide = graphics->farPlane - 5.0f;
}

/* WHAT IT DOES: Tells whether a corner lies on the inner side of one side of the view.
 * HOW: A corner that is known to be visible is inside of all. Otherwise its x, its y or its
 *      distance is compared with the side; a corner on the side counts as inside.
 * Entry: number of the side: 0 left, 1 right, 2 top, 3 bottom, 4 near, 5 far; the corner; the
 *        clipper.
 * Exit: returns not 0 when it is inside. */
/* @implements 0x006A57A7 ff7 IsCornerInsideSide */
int IsCornerInsideSide(int sideNumber, SoftScreenVertex *corner, TriangleClipper *clipper)
{
    int inside;

    inside = corner->visible;
    if (inside) {
    } else {
        switch (sideNumber) {
        case 0:
            if (corner->screenX >= *(float *)((char *)clipper + sideNumber * 4 + 4)) {
                inside = 1;
            }
            break;
        case 1:
            if (corner->screenX <= *(float *)((char *)clipper + sideNumber * 4 + 4)) {
                inside = 1;
            }
            break;
        case 2:
            if (corner->screenY >= *(float *)((char *)clipper + sideNumber * 4 + 4)) {
                inside = 1;
            }
            break;
        case 3:
            if (corner->screenY <= *(float *)((char *)clipper + sideNumber * 4 + 4)) {
                inside = 1;
            }
            break;
        case 4:
            if (corner->viewZ >= *(float *)((char *)clipper + sideNumber * 4 + 4)) {
                inside = 1;
            }
            break;
        case 5:
            if (corner->viewZ <= *(float *)((char *)clipper + sideNumber * 4 + 4)) {
                inside = 1;
            }
        }
    }
    return inside;
}

/* WHAT IT DOES: Works out the corner where an edge crosses a side of the view.
 * HOW: At a side of the picture only x and y are worked out, the rest follows later from the
 *      steps of the triangle. At the near or the far side the place in front of the camera, the
 *      texture place and the colour are worked out by the share of the edge that lies before
 *      the side; the texture place comes from the vertex of the model when the corner still has
 *      one. An edge along the side keeps the values of its first end.
 * Entry: number of the side, the two ends of the edge, the new corner, and the clipper.
 * Exit: the new corner is set. */
/* @implements 0x006A58B9 ff7 MakeClippedCorner */
void MakeClippedCorner(int sideNumber, SoftScreenVertex *firstEnd, SoftScreenVertex *secondEnd, SoftScreenVertex *newCorner, TriangleClipper *clipper)
{
    float shareUsed;
    float partDistanceValue;
    float endU;
    DrawVertex *curSecondSource;
    float curFirstU;
    DrawVertex *firstSource;
    float distanceChange;
    float thisSecondV;
    float firstV;
    float changeX;
    float theChangeY;

    switch (sideNumber) {
    case 0:
    case 1:
        changeX = secondEnd->screenX - firstEnd->screenX;
        theChangeY = secondEnd->screenY - firstEnd->screenY;
        *(int *)newCorner = *(int *)((char *)clipper + sideNumber * 4 + 4);
        if (changeX == 0.0f) {
            newCorner->screenY = firstEnd->screenY;
        } else {
            newCorner->screenY = (newCorner->screenX - firstEnd->screenX) * theChangeY / changeX + firstEnd->screenY;
        }
        break;
    case 2:
    case 3:
        changeX = secondEnd->screenX - firstEnd->screenX;
        theChangeY = secondEnd->screenY - firstEnd->screenY;
        *(int *)((char *)newCorner + 4) = *(int *)((char *)clipper + sideNumber * 4 + 4);
        if (theChangeY == 0.0f) {
            newCorner->screenX = firstEnd->screenX;
        } else {
            newCorner->screenX = (newCorner->screenY - firstEnd->screenY) * changeX / theChangeY + firstEnd->screenX;
        }
        break;
    case 4:
    case 5:
        firstSource = firstEnd->sourceVertex;
        if (firstSource) {
            *(int *)&curFirstU = *(int *)&firstSource->textureU;
            *(int *)&firstV = *(int *)&firstSource->textureV;
        } else {
            curFirstU = firstEnd->textureU;
            firstV = firstEnd->textureV;
        }
        curSecondSource = secondEnd->sourceVertex;
        if (curSecondSource) {
            *(int *)&endU = *(int *)&curSecondSource->textureU;
            *(int *)&thisSecondV = *(int *)&curSecondSource->textureV;
        } else {
            endU = secondEnd->textureU;
            thisSecondV = secondEnd->textureV;
        }
        distanceChange = secondEnd->viewZ - firstEnd->viewZ;
        *(int *)((char *)newCorner + 28) = *(int *)((char *)clipper + sideNumber * 4 + 4);
        if (distanceChange == 0.0f) {
            newCorner->viewX = firstEnd->viewX;
            newCorner->viewY = firstEnd->viewY;
            newCorner->textureU = curFirstU;
            newCorner->textureV = firstV;
            newCorner->red = firstEnd->red;
            newCorner->green = firstEnd->green;
            newCorner->blue = firstEnd->blue;
            newCorner->colour = firstEnd->colour;
        } else {
            changeX = secondEnd->viewX - firstEnd->viewX;
            theChangeY = secondEnd->viewY - firstEnd->viewY;
            partDistanceValue = newCorner->viewZ - firstEnd->viewZ;
            shareUsed = partDistanceValue / distanceChange;
            newCorner->viewX = changeX * shareUsed + firstEnd->viewX;
            newCorner->viewY = theChangeY * shareUsed + firstEnd->viewY;
            newCorner->textureU = (endU - curFirstU) * shareUsed + curFirstU;
            newCorner->textureV = (thisSecondV - firstV) * shareUsed + firstV;
            newCorner->red = (secondEnd->red - firstEnd->red) * shareUsed + firstEnd->red;
            newCorner->green = (secondEnd->green - firstEnd->green) * shareUsed + firstEnd->green;
            newCorner->blue = (secondEnd->blue - firstEnd->blue) * shareUsed + firstEnd->blue;
            newCorner->colour = firstEnd->colour;
        }
    }
}

/* WHAT IT DOES: Clips one edge of a polygon against one side of the view.
 * HOW: IsCornerInsideSide tells for both ends whether they are inside. An end that is inside is
 *      taken as it is. Where the edge crosses the side, MakeClippedCorner makes a new corner in
 *      the store of the clipper, which has 8 places of 96 bytes for each side.
 * Entry: number of the side, the number of corners so far, their list, the ends of the edge,
 *        and the clipper.
 * Exit: returns the new number of corners. */
/* @implements 0x006A5B98 ff7 ClipPolygonEdge */
int ClipPolygonEdge(int sideNumber, int cornerCount, int *cornerList, SoftScreenVertex *firstEnd, SoftScreenVertex *secondEnd, TriangleClipper *clipper)
{
    SoftScreenVertex *newCorner;

    if (IsCornerInsideSide(sideNumber, firstEnd, clipper)) {
        if (IsCornerInsideSide(sideNumber, secondEnd, clipper)) {
            cornerList[cornerCount] = (int)secondEnd;
            cornerCount++;
        } else {
            newCorner = (SoftScreenVertex *)&((char (*)[8][96])((char *)clipper + 236))[sideNumber][cornerCount];
            cornerList[cornerCount] = (int)newCorner;
            newCorner->visible = 0;
            newCorner->converted = 0;
            MakeClippedCorner(sideNumber, firstEnd, secondEnd, newCorner, clipper);
            cornerCount++;
        }
    } else {
        if (IsCornerInsideSide(sideNumber, secondEnd, clipper)) {
            newCorner = (SoftScreenVertex *)&((char (*)[8][96])((char *)clipper + 236))[sideNumber][cornerCount];
            cornerList[cornerCount] = (int)newCorner;
            newCorner->visible = 0;
            newCorner->converted = 0;
            MakeClippedCorner(sideNumber, firstEnd, secondEnd, newCorner, clipper);
            cornerCount++;
            cornerList[cornerCount] = (int)secondEnd;
            cornerCount++;
        }
    }
    return cornerCount;
}

/* WHAT IT DOES: Cuts a triangle at the sides of the viewport.
 * HOW: Goes through the sides one after the other and leaves out those that no corner lies
 *      beyond. Every side takes the list of corners that the one before has left and makes a
 *      new one; the work ends when no corner is left. The clip flags have one bit for each
 *      side, in the order of the sides.
 * Entry: the sides that corners lie beyond, the three corners, number of the last side, and the
 *        clipper.
 * Exit: the clipper has the number of corners that are left and their list. */
/* @implements 0x006A5CE6 ff7 ClipTriangleToPicture */
void ClipTriangleToPicture(int clipFlags, SoftScreenVertex *firstCorner, SoftScreenVertex *secondCorner, SoftScreenVertex *thirdCorner, int lastSide, TriangleClipper *clipper)
{
    int sideBit;
    int cornerCount;
    int *oldList;
    int *newList;
    int cornerIndexUsed;
    int side;
    int cornersBefore;

    clipper->lastSide = lastSide;
    clipper->firstCorner = firstCorner;
    clipper->secondCorner = secondCorner;
    clipper->thirdCorner = thirdCorner;
    clipper->cornerTotal = 0;
    cornerCount = 3;
    oldList = (int *)((int)clipper + 28);
    newList = oldList;
    sideBit = 1;
    for (side = 0; side <= lastSide; side++) {
        if (clipFlags & sideBit) {
            cornersBefore = cornerCount;
            cornerCount = 0;
            newList = (int *)((int)clipper + side * 32 + 44);
            for (cornerIndexUsed = 0; cornerIndexUsed < cornersBefore - 1; cornerIndexUsed++) {
                cornerCount = ClipPolygonEdge(side, cornerCount, newList, (SoftScreenVertex *)oldList[cornerIndexUsed], (SoftScreenVertex *)oldList[cornerIndexUsed + 1], clipper);
            }
            cornerCount = ClipPolygonEdge(side, cornerCount, newList, (SoftScreenVertex *)oldList[cornersBefore - 1], (SoftScreenVertex *)*oldList, clipper);
            oldList = newList;
            if (cornerCount <= 0) {
                break;
            }
        }
        sideBit *= 2;
    }
    clipper->cornerTotal = cornerCount;
    clipper->cornerList = newList;
}

/* WHAT IT DOES: Cuts a triangle of a model at the near side, and at the far side when that is
 *      asked for.
 * HOW: The three corners are first put where the camera sees them, with the world matrix and
 *      the vertices of the model. The near and the far side are the sides 4 and 5; each takes
 *      the list of corners that the one before has left.
 * Entry: the three corners, number of the last side (4 or 5), the clipper, and the drawing
 *        data.
 * Exit: the clipper has the number of corners that are left and their list. */
/* @implements 0x006A5E34 ff7 ClipTriangleToDepth */
void ClipTriangleToDepth(SoftScreenVertex *firstCorner, SoftScreenVertex *secondCorner, SoftScreenVertex *thirdCorner, int lastSide, TriangleClipper *clipper, int *drawData)
{
    int cornerCount;
    int *oldList;
    DepthClipViewData *vertexData;
    int *myResult;
    int cornerIndex;
    int sideNumber;
    int cornersBeforeNow;

    vertexData = (DepthClipViewData *)drawData[99];
    clipper->lastSide = lastSide;
    clipper->firstCorner = firstCorner;
    clipper->secondCorner = secondCorner;
    clipper->thirdCorner = thirdCorner;
    clipper->cornerTotal = 0;
    TransformPoint(vertexData->worldMatrix, (int)firstCorner->sourceVertex, (int)firstCorner + 20);
    TransformPoint(vertexData->worldMatrix, (int)secondCorner->sourceVertex, (int)secondCorner + 20);
    TransformPoint(vertexData->worldMatrix, (int)thirdCorner->sourceVertex, (int)thirdCorner + 20);
    cornerCount = 3;
    oldList = (int *)((int)clipper + 28);
    myResult = oldList;
    for (sideNumber = 4; sideNumber <= lastSide; sideNumber++) {
        cornersBeforeNow = cornerCount;
        cornerCount = 0;
        myResult = (int *)((int)clipper + sideNumber * 32 + 44);
        for (cornerIndex = 0; cornerIndex < cornersBeforeNow - 1; cornerIndex++) {
            cornerCount = ClipPolygonEdge(sideNumber, cornerCount, myResult, (SoftScreenVertex *)oldList[cornerIndex], (SoftScreenVertex *)oldList[cornerIndex + 1], clipper);
        }
        cornerCount = ClipPolygonEdge(sideNumber, cornerCount, myResult, (SoftScreenVertex *)oldList[cornersBeforeNow - 1], (SoftScreenVertex *)*oldList, clipper);
        oldList = myResult;
        if (cornerCount <= 0) {
            break;
        }
    }
    clipper->cornerTotal = cornerCount;
    clipper->cornerList = myResult;
}
