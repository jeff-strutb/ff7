#include "game.h"

/* WHAT IT DOES: Chooses the routines that draw a kind of face, by its texture, its shading, its
 *      blend mode and its flags.
 * HOW: A face with a texture is kind 4 and is never shaded. Its spans go by three questions: is
 *      a texel left out, has the texture a palette, is the depth compared. Its clipped corners
 *      are rounded to the nearest pixel when the flags have 0x8000 or 0x10000; with 0x8000 the
 *      texture place is worked out before the rounding. Any other face is flat, or smooth when
 *      the state asks for it; then flag 1 turns it into a flat face with the mean colour, and
 *      flag 2 into one that changes its colour only from row to row. Blend mode 0 mixes face
 *      and picture half and half. For textures flag 0x100000 takes the share of a quarter
 *      instead, and for flat faces flag 0x4000 takes the opacity from the colour. The modes 1,
 *      2 and 3 all add the face to the picture, so taking light away and adding a quarter look
 *      like plain adding here. Each table has five places for the depth test and five without;
 *      blended faces without the depth test meet an empty routine and are not drawn.
 * Entry: the flags, the drawing state, and the routines to be filled.
 * Exit: the routines are set. */
/* @implements 0x006A4090 ff7 ChooseTriangleRoutines */
void ChooseTriangleRoutines(int drawFlags, SoftwareRenderState *drawingState, TriangleRoutineSet *routines)
{
    SoftwareTexture *texture;
    int routineIndex;
    int tableOffset;

    texture = drawingState->texture;
    if (texture) {
        routines->faceKind = 4;
        if (drawingState->depthTestOn) {
            tableOffset = 0;
            routineIndex = 0;
            if (drawFlags & 0x8000) {
                routines->finishClipCorner = (int)FinishExactDepthClipCorner;
            } else if (drawFlags & 0x10000) {
                routines->finishClipCorner = (int)FinishRoundedDepthClipCorner;
            } else {
                routines->finishClipCorner = (int)FinishTexturedDepthClipCorner;
            }
        } else {
            tableOffset = 5;
            routineIndex = 4;
            if (drawFlags & 0x8000) {
                routines->finishClipCorner = (int)FinishExactClipCorner;
            } else if (drawFlags & 0x10000) {
                routines->finishClipCorner = (int)FinishRoundedClipCorner;
            } else {
                routines->finishClipCorner = (int)FinishTexturedClipCorner;
            }
        }
        if (drawingState->colourKey) {
            routines->keyUsed = 1;
        } else {
            routines->keyUsed = 0;
            routineIndex++;
        }
        if (*(int *)((char *)texture->pixelFormat + 16)) {
            routines->paletteUsed = 1;
        } else {
            routines->paletteUsed = 0;
            routineIndex += 2;
        }
        routines->startTriangle = triangleStartRoutines[routines->faceKind + tableOffset];
        routines->startUpperPart = upperPartRoutines[routines->faceKind + tableOffset];
        routines->startLowerPart = lowerPartRoutines[routines->faceKind + tableOffset];
        switch (drawingState->blendMode) {
        case 0:
            if (drawFlags & 0x100000) {
                routines->drawSpans = quarterTextureRoutines[routineIndex];
            } else {
                routines->drawSpans = meanTextureRoutines[routineIndex];
            }
            break;
        case 1:
            routines->drawSpans = addedTextureRoutines[routineIndex];
            break;
        case 2:
            routines->drawSpans = addedTextureRoutines[routineIndex];
            break;
        case 3:
            routines->drawSpans = addedTextureRoutines[routineIndex];
            break;
        case 4:
            routines->drawSpans = solidTextureRoutines[routineIndex];
        }
    } else {
        routines->faceKind = drawingState->smoothShading;
        if (drawingState->smoothShading == 1) {
            if (drawFlags & 1) {
                routines->faceKind = 2;
            }
            if (drawFlags & 2) {
                routines->faceKind = 3;
            }
        }
        if (drawingState->depthTestOn) {
            tableOffset = 0;
        } else {
            tableOffset = 5;
        }
        routineIndex = routines->faceKind;
        routines->startTriangle = triangleStartRoutines[routines->faceKind + tableOffset];
        routines->startUpperPart = upperPartRoutines[routines->faceKind + tableOffset];
        routines->startLowerPart = lowerPartRoutines[routines->faceKind + tableOffset];
        switch (drawingState->blendMode) {
        case 0:
            if (drawFlags & 0x4000) {
                routines->drawSpans = opacityFaceRoutines[routineIndex + tableOffset];
                if (!routines->faceKind) {
                    routines->startTriangle = (int)StartSeeThroughTriangle;
                }
            } else {
                routines->drawSpans = meanFaceRoutines[routineIndex + tableOffset];
            }
            break;
        case 1:
            routines->drawSpans = addedFaceRoutines[routineIndex + tableOffset];
            break;
        case 2:
            routines->drawSpans = addedFaceRoutines[routineIndex + tableOffset];
            break;
        case 3:
            routines->drawSpans = addedFaceRoutines[routineIndex + tableOffset];
            break;
        case 4:
            routines->drawSpans = solidFaceRoutines[routineIndex + tableOffset];
        }
        routines->finishClipCorner = clipCornerRoutines[routines->faceKind + tableOffset];
    }
    routines->finishVisibleVertex = visibleVertexRoutines[routines->faceKind + tableOffset];
    routines->finishVertex = outsideVertexRoutines[routines->faceKind + tableOffset];
}

/* WHAT IT DOES: Fills one triangle whose corners are ready.
 * HOW: Notes the three corners in the triangle and finds the smallest and the largest x and y;
 *      the numbers of the corners at the top and at the bottom are kept. A triangle without
 *      width or without height is left out. Then the chosen routines do the work: one makes
 *      colour and steps, SortTriangleEdges sorts the edges, one sets both edges at the top and
 *      the rows are drawn; when one side has a second edge, one more routine sets it at the
 *      middle corner and the rest is drawn.
 * Entry: the three corners, the routines for the kind of face, and the drawing data.
 * Exit: the triangle is in the picture. */
/* @implements 0x006A4444 ff7 DrawSoftwareTriangle */
void DrawSoftwareTriangle(EdgeSortCorner *firstCorner, DrawnTriangleCorner *secondCorner, DrawnTriangleCorner *thirdCorner, ModelTriangleRoutines *routines, SoftwareDrawData *drawData)
{
    int ownRasterState;
    int curTopCorner;
    int *triangle;
    int lowestY;
    int thisLargestX;
    int partLeft;
    int triangleWidthHeld;
    int minimumY;
    int theRowCount;
    int smallestX;
    int bottomCorner;
    int steps;

    steps = (int)drawData + 244;
    triangle = (int *)((int)drawData + 72);
    ownRasterState = drawData->raster;
    *triangle = (int)firstCorner;
    triangle[1] = (int)secondCorner;
    triangle[2] = (int)thirdCorner;
    smallestX = firstCorner->pixelX;
    minimumY = firstCorner->pixelY;
    thisLargestX = firstCorner->pixelX;
    lowestY = firstCorner->pixelY;
    curTopCorner = 0;
    bottomCorner = 0;
    if (secondCorner->pixelX < smallestX) {
        smallestX = secondCorner->pixelX;
    }
    if (secondCorner->pixelX > thisLargestX) {
        thisLargestX = secondCorner->pixelX;
    }
    if (thirdCorner->pixelX < smallestX) {
        smallestX = thirdCorner->pixelX;
    }
    if (thirdCorner->pixelX > thisLargestX) {
        thisLargestX = thirdCorner->pixelX;
    }
    if (secondCorner->pixelY < minimumY) {
        minimumY = secondCorner->pixelY;
        curTopCorner = 1;
    }
    if (secondCorner->pixelY > lowestY) {
        lowestY = secondCorner->pixelY;
        bottomCorner = 1;
    }
    if (thirdCorner->pixelY < minimumY) {
        minimumY = thirdCorner->pixelY;
        curTopCorner = 2;
    }
    if (thirdCorner->pixelY > lowestY) {
        lowestY = thirdCorner->pixelY;
        bottomCorner = 2;
    }
    triangleWidthHeld = thisLargestX - smallestX;
    if (triangleWidthHeld > 0) {
        theRowCount = lowestY - minimumY;
        if (theRowCount > 0) {
            triangle[41] = triangleWidthHeld;
            ((int (*)(int, int, int))routines->startTriangle)(steps, ownRasterState, (int)triangle);
            SortTriangleEdges(curTopCorner, bottomCorner, triangle, drawData);
            if (triangle[3] > 0) {
                partLeft = ((int (*)(int, int, int))routines->startUpperPart)(ownRasterState, (int)triangle, steps);
                ((int (*)(int))routines->drawSpans)(ownRasterState);
                if (partLeft) {
                    ((int (*)(int, int, int, int))routines->startLowerPart)(partLeft, ownRasterState, (int)triangle, steps);
                    ((int (*)(int))routines->drawSpans)(ownRasterState);
                }
            }
        }
    }
}

/* WHAT IT DOES: Fills one triangle of a model that is drawn with an effect on its depth.
 * HOW: When the effect asks for it, all three corners first take one depth, a number between 0
 *      and 1 times the depth scale. The rest is the same as in DrawSoftwareTriangle. Notes the
 *      three corners in the triangle and finds the smallest and the largest x and y; the
 *      numbers of the corners at the top and at the bottom are kept. A triangle without width
 *      or without height is left out. Then the chosen routines do the work: one makes colour
 *      and steps, SortTriangleEdges sorts the edges, one sets both edges at the top and the
 *      rows are drawn; when one side has a second edge, one more routine sets it at the middle
 *      corner and the rest is drawn.
 * Entry: the three corners, the routines for the kind of face with the drawing state of the
 *        model, and the drawing data.
 * Exit: the triangle is in the picture; the corners keep the new depth. */
/* @implements 0x006A462F ff7 DrawSoftwareEffectTriangle */
void DrawSoftwareEffectTriangle(EdgeSortCorner *firstCorner, DrawnTriangleCorner *secondCorner, DrawnTriangleCorner *thirdCorner, EffectTriangleRoutines *routines, SoftwareDrawData *drawData)
{
    float curCommonDepth;
    int ownRasterState;
    int curTopCorner;
    int *triangle;
    int lowestY;
    int myLargestX;
    DepthScaleData *vertexData;
    int partLeft;
    TriangleDepthEffect *draw_state_cur;
    int triangleWidthHeld;
    int minimumY;
    int theRowCount;
    int smallestX;
    int bottomCorner;
    int steps;

    draw_state_cur = routines->drawState;
    steps = (int)drawData + 244;
    triangle = (int *)((int)drawData + 72);
    vertexData = drawData->vertexData;
    ownRasterState = drawData->raster;
    *triangle = (int)firstCorner;
    triangle[1] = (int)secondCorner;
    triangle[2] = (int)thirdCorner;
    switch (draw_state_cur->depthMode) {
    case 0:
        break;
    case 2:
        *(int *)&curCommonDepth = draw_state_cur->fixedDepth;
        curCommonDepth *= vertexData->depthScale;
        firstCorner->depth = *(int *)&curCommonDepth;
        secondCorner->depth = *(int *)&curCommonDepth;
        thirdCorner->depth = *(int *)&curCommonDepth;
    }
    smallestX = firstCorner->pixelX;
    minimumY = firstCorner->pixelY;
    myLargestX = firstCorner->pixelX;
    lowestY = firstCorner->pixelY;
    curTopCorner = 0;
    bottomCorner = 0;
    if (secondCorner->pixelX < smallestX) {
        smallestX = secondCorner->pixelX;
    }
    if (secondCorner->pixelX > myLargestX) {
        myLargestX = secondCorner->pixelX;
    }
    if (thirdCorner->pixelX < smallestX) {
        smallestX = thirdCorner->pixelX;
    }
    if (thirdCorner->pixelX > myLargestX) {
        myLargestX = thirdCorner->pixelX;
    }
    if (secondCorner->pixelY < minimumY) {
        minimumY = secondCorner->pixelY;
        curTopCorner = 1;
    }
    if (secondCorner->pixelY > lowestY) {
        lowestY = secondCorner->pixelY;
        bottomCorner = 1;
    }
    if (thirdCorner->pixelY < minimumY) {
        minimumY = thirdCorner->pixelY;
        curTopCorner = 2;
    }
    if (thirdCorner->pixelY > lowestY) {
        lowestY = thirdCorner->pixelY;
        bottomCorner = 2;
    }
    triangleWidthHeld = myLargestX - smallestX;
    if (triangleWidthHeld > 0) {
        theRowCount = lowestY - minimumY;
        if (theRowCount > 0) {
            triangle[41] = triangleWidthHeld;
            ((int (*)(int, int, int))routines->startTriangle)(steps, ownRasterState, (int)triangle);
            SortTriangleEdges(curTopCorner, bottomCorner, triangle, drawData);
            if (triangle[3] > 0) {
                partLeft = ((int (*)(int, int, int))routines->startUpperPart)(ownRasterState, (int)triangle, steps);
                ((int (*)(int))routines->drawSpans)(ownRasterState);
                if (partLeft) {
                    ((int (*)(int, int, int, int))routines->startLowerPart)(partLeft, ownRasterState, (int)triangle, steps);
                    ((int (*)(int))routines->drawSpans)(ownRasterState);
                }
            }
        }
    }
}
