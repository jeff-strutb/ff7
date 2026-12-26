#include "game.h"

#pragma pack(push, 1)
/* What the line routines work on: the span record with other fields behind the colours. */
struct LineState {
    int _00;
    int pitch;              /* bytes from one row to the next */
    int target;             /* address of the colour buffer */
    int y;
    char _10[4];
    int color;
    char _18[4];
    int x;
    char _20[28];
    int zPitch;
    int zTarget;            /* address of the depth buffer */
    char _44[20];
    u32 z;                  /* depth at the current pixel */
    char _5C[4];
    u32 zStep;
    int zRow;
    char _68[36];
    SpanFixed red;
    SpanFixed redStep;
    SpanFixed green;
    SpanFixed greenStep;
    SpanFixed blue;
    SpanFixed blueStep;
    char _BC[48];
    int count;              /* pixels left */
    int step;               /* bytes to the next pixel */
    int sideStep;           /* bytes to go besides when the error runs over */
    u32 errorStep;
    int zPixelStep;
    int zSideStep;
    char _104[32];
    int *redTable;
    int *greenTable;
    int *blueTable;
    char _130[12];
    int *blendIn;           /* a colour in the form that can be added */
    int *blendOut;          /* the sum of two such forms as a colour */
};
#pragma pack(pop)

/* WHAT IT DOES: Draws nothing. It is taken for lines with the blend modes 2 and 3, which have
 *      no routine.
 * HOW: The function is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B44C0 ff7 SkipBlendedLine */
void SkipBlendedLine(void)
{
}

/* WHAT IT DOES: Chooses the routine that draws the pixels of a line, by the blend mode and the
 *      shading.
 * HOW: Without blending and with adding there is a routine for one colour and one for a running
 *      colour. For half and half and for the modes 2 and 3 all routines are empty, so such
 *      lines are not drawn. Lines have no case without the depth test.
 * Entry: the drawing state and the routines.
 * Exit: the routine for lines is set. */
/* @implements 0x006B44C5 ff7 ChooseLineRoutine */
void ChooseLineRoutine(SoftwareRenderState *drawingState, TriangleRoutines *routines)
{
    switch (drawingState->blendMode) {
    case 0:
        routines->drawLine = mixedLineRoutines[drawingState->smoothShading];
        break;
    case 1:
        routines->drawLine = addedLineRoutines[drawingState->smoothShading];
        break;
    case 2:
        routines->drawLine = (int)SkipBlendedLine;
        break;
    case 3:
        routines->drawLine = (int)SkipBlendedLine;
        break;
    case 4:
        routines->drawLine = solidLineRoutines[drawingState->smoothShading];
    }
}

/* WHAT IT DOES: Draws a line of one colour behind the depth test.
 * HOW: Hand-written assembly in the original. Steps from pixel to pixel; when the 32 bit error
 *      runs over, one more step goes to the side. A pixel is drawn where its depth is not above
 *      the stored one, which then takes the new depth. The case: one colour, no blending, depth
 *      test.
 * Entry: the line record. Reached through a table of line routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @behaves 0x006B454F ff7 DrawFlatLinePixels */
void DrawFlatLinePixels(LineState *s)
{
    int pixel;
    int depth;
    u32 error;

    pixel = s->target + s->y * s->pitch + s->x * 2;
    s->zRow = s->zTarget + s->y * s->zPitch;
    depth = s->zRow + s->x * 4;
    error = 0;
    do {
        if (s->z <= *(u32 *)depth) {
            *(u16 *)pixel = (u16)s->color;
            *(u32 *)depth = s->z;
        }
        pixel += s->step;
        depth += s->zPixelStep;
        error += s->errorStep;
        if (error < s->errorStep) {
            pixel += s->sideStep;
            depth += s->zSideStep;
        }
        s->z += s->zStep;
        s->count--;
    } while (s->count > 0);
}

/* WHAT IT DOES: Draws nothing. It stands in the table for lines of one colour that are blended
 *      half and half.
 * HOW: The function is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B45CB ff7 SkipMixedFlatLine */
void SkipMixedFlatLine(void)
{
}

/* WHAT IT DOES: Blends a line of one colour behind the depth test.
 * HOW: Hand-written assembly in the original. Steps from pixel to pixel; when the 32 bit error
 *      runs over, one more step goes to the side. A pixel is drawn where its depth is not above
 *      the stored one. The sum of the two blend entries is an index to a second table, which
 *      gives the colour. The depth buffer keeps its values. The case: one colour, the line
 *      added to the picture, depth test. The first table holds every colour at half its light,
 *      the second every colour at twice its light, held at the brightest; so both colours are
 *      added.
 * Entry: the line record. Reached through a table of line routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B45D0 ff7 AddFlatLinePixels */
void AddFlatLinePixels(LineState *s)
{
    int pixel;
    int depth;
    u32 error;

    pixel = s->target + s->y * s->pitch + s->x * 2;
    s->zRow = s->zTarget + s->y * s->zPitch;
    depth = s->zRow + s->x * 4;
    error = 0;
    do {
        if (s->z <= *(u32 *)depth) {
            *(u16 *)pixel = (u16)s->blendOut[s->blendIn[*(u16 *)pixel] + s->blendIn[s->color]];
        }
        pixel += s->step;
        depth += s->zPixelStep;
        error += s->errorStep;
        if (error < s->errorStep) {
            pixel += s->sideStep;
            depth += s->zSideStep;
        }
        s->z += s->zStep;
        s->count--;
    } while (s->count > 0);
}

/* WHAT IT DOES: Draws a line with a colour that runs from end to end behind the depth test.
 * HOW: Hand-written assembly in the original. Steps from pixel to pixel; when the 32 bit error
 *      runs over, one more step goes to the side. A pixel is drawn where its depth is not above
 *      the stored one, which then takes the new depth. The case: smooth shading, no blending,
 *      depth test.
 * Entry: the line record. Reached through a table of line routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @behaves 0x006B4668 ff7 DrawSmoothLinePixels */
void DrawSmoothLinePixels(LineState *s)
{
    int pixel;
    int depth;
    u32 error;
    int color;

    pixel = s->target + s->y * s->pitch + s->x * 2;
    s->zRow = s->zTarget + s->y * s->zPitch;
    depth = s->zRow + s->x * 4;
    error = 0;
    do {
        if (s->z <= *(u32 *)depth) {
            color = s->redTable[s->red.whole] | s->greenTable[s->green.whole] | s->blueTable[s->blue.whole];
            *(u16 *)pixel = (u16)color;
            *(u32 *)depth = s->z;
        }
        pixel += s->step;
        depth += s->zPixelStep;
        error += s->errorStep;
        if (error < s->errorStep) {
            pixel += s->sideStep;
            depth += s->zSideStep;
        }
        s->red.all += s->redStep.all;
        s->green.all += s->greenStep.all;
        s->blue.all += s->blueStep.all;
        s->z += s->zStep;
        s->count--;
    } while (s->count > 0);
}

/* WHAT IT DOES: Draws nothing. It stands in the table for lines with a running colour that are
 *      blended half and half.
 * HOW: The function is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B4784 ff7 SkipMixedSmoothLine */
void SkipMixedSmoothLine(void)
{
}

/* WHAT IT DOES: Blends a line with a colour that runs from end to end behind the depth test.
 * HOW: Hand-written assembly in the original. Steps from pixel to pixel; when the 32 bit error
 *      runs over, one more step goes to the side. A pixel is drawn where its depth is not above
 *      the stored one. The sum of the two blend entries is an index to a second table, which
 *      gives the colour. The depth buffer keeps its values. The case: smooth shading, the line
 *      added to the picture, depth test. The first table holds every colour at half its light,
 *      the second every colour at twice its light, held at the brightest; so both colours are
 *      added.
 * Entry: the line record. Reached through a table of line routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @behaves 0x006B4789 ff7 AddSmoothLinePixels */
void AddSmoothLinePixels(LineState *s)
{
    int pixel;
    int depth;
    u32 error;
    int color;

    pixel = s->target + s->y * s->pitch + s->x * 2;
    s->zRow = s->zTarget + s->y * s->zPitch;
    depth = s->zRow + s->x * 4;
    error = 0;
    do {
        if (s->z <= *(u32 *)depth) {
            color = s->redTable[s->red.whole] | s->greenTable[s->green.whole] | s->blueTable[s->blue.whole];
            *(u16 *)pixel = (u16)s->blendOut[s->blendIn[*(u16 *)pixel] + s->blendIn[color]];
        }
        pixel += s->step;
        depth += s->zPixelStep;
        error += s->errorStep;
        if (error < s->errorStep) {
            pixel += s->sideStep;
            depth += s->zSideStep;
        }
        s->red.all += s->redStep.all;
        s->green.all += s->greenStep.all;
        s->blue.all += s->blueStep.all;
        s->z += s->zStep;
        s->count--;
    } while (s->count > 0);
}

/* WHAT IT DOES: Works out the steps along a line that is cut to the viewport, and draws it.
 * HOW: Six cases: a single point, straight down, along a row, at half a right angle, more
 *      across than down, and more down than across. Each gives the way from pixel to pixel, the
 *      way to the side, and the fraction by which the error grows; all are bytes in the picture
 *      and in the depth buffer. The change of depth per pixel, and with smooth shading that of
 *      red, green and blue, is the difference of the ends divided by the columns or by the
 *      rows, whichever are more. The depth offset of the frame is added to the depth. At half a
 *      right angle the step in the depth buffer takes the row length of the picture; both have
 *      the same row length when they share one block. A line of one colour has that of its
 *      first end.
 * Entry: the first end, the second end, the routines, and the drawing data.
 * Exit: the line is in the picture. */
/* @implements 0x006B48BF ff7 DrawLineBetweenEnds */
void DrawLineBetweenEnds(LineFirstEnd *firstEnd, LineSecondEnd *secondEnd, LineRoutineSet *routines, LineDrawData *drawData)
{
    float redPerRowVar;
    float blueDown;
    float greenPerRow;
    float depthPerRowWord;
    float green_across_held;
    float redAcross;
    float bluePerColumn;
    float depthPerColumn;
    int curSlopeFraction;
    int oneSlopeWhole;
    LineRaster *ownRasterState;
    float slopeNow;
    float heightFloat;
    float theColumnsBetween;
    LineStepValues *stepValuesKept;
    int packedColour;
    int deltaX;
    int deltaYNow;
    int rowCount;
    int columns;
    int theCountsColumns;

    ownRasterState = drawData->raster;
    stepValuesKept = (LineStepValues *)((int)ownRasterState + 236);
    ownRasterState->firstRow = firstEnd->pixelY;
    ownRasterState->leftX = firstEnd->pixelX;
    packedColour = PackScreenColour(firstEnd->colour, GetGraphicsState());
    deltaX = secondEnd->pixelX - firstEnd->pixelX;
    if (deltaX < 0) {
        columns = -deltaX;
        theColumnsBetween = -*(float *)((char *)drawData + columns * 4 + 0x27b8);
    } else {
        columns = deltaX;
        *(int *)&theColumnsBetween = *(int *)((char *)drawData + columns * 4 + 0x27b8);
    }
    deltaYNow = secondEnd->pixelY - firstEnd->pixelY;
    if (deltaYNow < 0) {
        rowCount = -deltaYNow;
        *(int *)&heightFloat = *(int *)((char *)drawData + rowCount * 4 + 0x27b8);
    } else {
        rowCount = deltaYNow;
        *(int *)&heightFloat = *(int *)((char *)drawData + rowCount * 4 + 0x27b8);
    }
    drawData->raster->packedColour = packedColour;
    if (!deltaX) {
        if (!deltaYNow) {
            stepValuesKept->pixelStep = 0;
            stepValuesKept->sideStep = 0;
            stepValuesKept->errorStep = 0;
            stepValuesKept->pixelsLeft = 1;
            stepValuesKept->depthPixelStep = 0;
            stepValuesKept->depthSideStep = 0;
            theCountsColumns = 1;
        } else {
            if (deltaYNow < 0) {
                stepValuesKept->pixelStep = -ownRasterState->pictureLineLength;
                stepValuesKept->depthPixelStep = -ownRasterState->depthLineLength;
            } else {
                stepValuesKept->pixelStep = ownRasterState->pictureLineLength;
                stepValuesKept->depthPixelStep = ownRasterState->depthLineLength;
            }
            stepValuesKept->sideStep = 0;
            stepValuesKept->errorStep = 0;
            stepValuesKept->pixelsLeft = rowCount + 1;
            stepValuesKept->depthSideStep = 0;
            theCountsColumns = 0;
        }
    } else if (!deltaYNow) {
        if (deltaX < 0) {
            stepValuesKept->pixelStep = -2;
            stepValuesKept->depthPixelStep = -4;
        } else {
            stepValuesKept->pixelStep = 2;
            stepValuesKept->depthPixelStep = 4;
        }
        stepValuesKept->sideStep = 0;
        stepValuesKept->errorStep = 0;
        stepValuesKept->pixelsLeft = columns + 1;
        stepValuesKept->depthSideStep = 0;
        theCountsColumns = 1;
    } else if (columns == rowCount) {
        if (deltaX < 0) {
            stepValuesKept->pixelStep = -2;
            stepValuesKept->depthPixelStep = -4;
        } else {
            stepValuesKept->pixelStep = 2;
            stepValuesKept->depthPixelStep = 4;
        }
        if (deltaYNow < 0) {
            stepValuesKept->pixelStep += -ownRasterState->pictureLineLength;
            stepValuesKept->depthPixelStep += -ownRasterState->pictureLineLength;
        } else {
            stepValuesKept->pixelStep += ownRasterState->pictureLineLength;
            stepValuesKept->depthPixelStep += ownRasterState->pictureLineLength;
        }
        stepValuesKept->sideStep = 0;
        stepValuesKept->errorStep = 0;
        stepValuesKept->pixelsLeft = columns + 1;
        stepValuesKept->depthSideStep = 0;
        theCountsColumns = 1;
    } else if (columns > rowCount) {
        slopeNow = heightFloat / theColumnsBetween;
        if (deltaX < 0) {
            stepValuesKept->pixelStep = -2;
            stepValuesKept->depthPixelStep = -4;
        } else {
            stepValuesKept->pixelStep = 2;
            stepValuesKept->depthPixelStep = 4;
        }
        if (deltaYNow < 0) {
            stepValuesKept->sideStep = -ownRasterState->pictureLineLength;
            stepValuesKept->depthSideStep = -ownRasterState->depthLineLength;
        } else {
            stepValuesKept->sideStep = ownRasterState->pictureLineLength;
            stepValuesKept->depthSideStep = ownRasterState->depthLineLength;
        }
        FloatToFixed64(*(int *)&slopeNow, (int)&curSlopeFraction);
        if (oneSlopeWhole >= 0) {
            stepValuesKept->errorStep = curSlopeFraction;
        } else {
            NegateFixed64((int)&curSlopeFraction);
            stepValuesKept->errorStep = curSlopeFraction;
        }
        stepValuesKept->pixelsLeft = columns + 1;
        theCountsColumns = 1;
    } else {
        slopeNow = theColumnsBetween / heightFloat;
        if (deltaYNow < 0) {
            stepValuesKept->pixelStep = -ownRasterState->pictureLineLength;
            stepValuesKept->depthPixelStep = -ownRasterState->depthLineLength;
        } else {
            stepValuesKept->pixelStep = ownRasterState->pictureLineLength;
            stepValuesKept->depthPixelStep = ownRasterState->depthLineLength;
        }
        if (deltaX < 0) {
            stepValuesKept->sideStep = -2;
            stepValuesKept->depthSideStep = -4;
        } else {
            stepValuesKept->sideStep = 2;
            stepValuesKept->depthSideStep = 4;
        }
        FloatToFixed64(*(int *)&slopeNow, (int)&curSlopeFraction);
        if (oneSlopeWhole >= 0) {
            stepValuesKept->errorStep = curSlopeFraction;
        } else {
            NegateFixed64((int)&curSlopeFraction);
            stepValuesKept->errorStep = curSlopeFraction;
        }
        stepValuesKept->pixelsLeft = rowCount + 1;
        theCountsColumns = 0;
    }
    if (theCountsColumns) {
        if (theColumnsBetween != 0.0f) {
            if (theColumnsBetween > 0.0f) {
                depthPerColumn = (secondEnd->depth - firstEnd->depth) / theColumnsBetween;
            } else {
                depthPerColumn = (firstEnd->depth - secondEnd->depth) / theColumnsBetween;
            }
        } else {
            depthPerColumn = 0.0f;
        }
        FloatToFixed64(*(int *)&depthPerColumn, (int)ownRasterState + 92);
        switch (routines->faceKind) {
        case 0:
            break;
        case 1:
            if (theColumnsBetween != 0.0f) {
                if (theColumnsBetween > 0.0f) {
                    redAcross = (secondEnd->red - firstEnd->red) / theColumnsBetween;
                    green_across_held = (secondEnd->green - firstEnd->green) / theColumnsBetween;
                    bluePerColumn = (secondEnd->blue - firstEnd->blue) / theColumnsBetween;
                } else {
                    redAcross = (firstEnd->red - secondEnd->red) / theColumnsBetween;
                    green_across_held = (firstEnd->green - secondEnd->green) / theColumnsBetween;
                    bluePerColumn = (firstEnd->blue - secondEnd->blue) / theColumnsBetween;
                }
            } else {
                redAcross = 0.0f;
                green_across_held = 0.0f;
                bluePerColumn = 0.0f;
            }
            FloatToFixed64(*(int *)&redAcross, (int)ownRasterState + 148);
            FloatToFixed64(*(int *)&green_across_held, (int)ownRasterState + 164);
            FloatToFixed64(*(int *)&bluePerColumn, (int)ownRasterState + 180);
            FloatToFixed64(*(int *)((char *)firstEnd + 72), (int)ownRasterState + 140);
            FloatToFixed64(*(int *)((char *)firstEnd + 76), (int)ownRasterState + 156);
            FloatToFixed64(*(int *)((char *)firstEnd + 80), (int)ownRasterState + 172);
        }
        FloatToFixed64(*(int *)((char *)firstEnd + 8), (int)ownRasterState + 84);
        ownRasterState->pixelDepth += ownRasterState->constantDepth;
        ((int (*)(int))routines->drawLine)((int)ownRasterState);
    } else {
        if (heightFloat != 0.0f) {
            depthPerRowWord = (secondEnd->depth - firstEnd->depth) / heightFloat;
        } else {
            depthPerRowWord = 0.0f;
        }
        FloatToFixed64(*(int *)&depthPerRowWord, (int)ownRasterState + 92);
        switch (routines->faceKind) {
        case 0:
            break;
        case 1:
            if (heightFloat != 0.0f) {
                redPerRowVar = (secondEnd->red - firstEnd->red) / heightFloat;
                greenPerRow = (secondEnd->green - firstEnd->green) / heightFloat;
                blueDown = (secondEnd->blue - firstEnd->blue) / heightFloat;
            } else {
                redPerRowVar = 0.0f;
                greenPerRow = 0.0f;
                blueDown = 0.0f;
            }
            FloatToFixed64(*(int *)&redPerRowVar, (int)ownRasterState + 148);
            FloatToFixed64(*(int *)&greenPerRow, (int)ownRasterState + 164);
            FloatToFixed64(*(int *)&blueDown, (int)ownRasterState + 180);
            FloatToFixed64(*(int *)((char *)firstEnd + 72), (int)ownRasterState + 140);
            FloatToFixed64(*(int *)((char *)firstEnd + 76), (int)ownRasterState + 156);
            FloatToFixed64(*(int *)((char *)firstEnd + 80), (int)ownRasterState + 172);
        }
        FloatToFixed64(*(int *)((char *)firstEnd + 8), (int)ownRasterState + 84);
        ownRasterState->pixelDepth += ownRasterState->constantDepth;
        ((int (*)(int))routines->drawLine)((int)ownRasterState);
    }
}

/* WHAT IT DOES: Draws a line whose ends have been cut to the viewport.
 * HOW: A vertex that has not got its values yet is finished by the routine for vertices beyond
 *      a side. Two ends are then put together: the place comes from the cut line, depth and
 *      colour from the vertices. When the line ran upwards, the cutting has exchanged the ends,
 *      so the vertices are exchanged too. Depth and colour are not worked out anew for an end
 *      that was cut, so they are squeezed into the part that is seen.
 * Entry: the cut line, the two vertices, the routines, and the drawing data.
 * Exit: the line is in the picture. */
/* @implements 0x006B50A9 ff7 DrawCutLine */
void DrawCutLine(ClippedLine *cutLine, LineFirstVertex *firstVertex, LineSecondVertex *secondVertex, LineRoutineSet *routines, LineDrawData *drawData)
{
    LineRaster *ownRasterState;
    int startEnd[2];
    int curFirstDepth;
    int unusedHeld[8];
    int firstX;
    int unusedWord;
    int firstYCur;
    int notUsed[4];
    int oneFirstRed;
    int startGreen;
    int firstBlue;
    int curFirstColour;
    int spareHeld[2];
    int secondEndArea[2];
    int secondDepthWord;
    int curSpare[8];
    int secondX;
    int unusedValue;
    int curSecondY;
    int thisUnused[4];
    int theEndRed;
    int thisEndGreen;
    int secondBlue;
    int endColourLocal;
    int unused[2];

    ownRasterState = drawData->raster;
    firstX = cutLine->startX;
    firstYCur = cutLine->startY;
    secondX = cutLine->endX;
    curSecondY = cutLine->endY;
    if (cutLine->deltaY < 0) {
        if (firstVertex->visible) {
        } else {
            ((int (*)(int, int))routines->finishVertex)((int)firstVertex, (int)drawData);
        }
        if (secondVertex->visible) {
        } else {
            ((int (*)(int, int))routines->finishVertex)((int)secondVertex, (int)drawData);
        }
        curFirstColour = secondVertex->colour;
        endColourLocal = firstVertex->colour;
        curFirstDepth = secondVertex->depth;
        secondDepthWord = firstVertex->depth;
        oneFirstRed = secondVertex->red;
        startGreen = secondVertex->green;
        firstBlue = secondVertex->blue;
        theEndRed = firstVertex->red;
        thisEndGreen = firstVertex->green;
        secondBlue = firstVertex->blue;
    } else {
        if (firstVertex->visible) {
        } else {
            ((int (*)(int, int))routines->finishVertex)((int)firstVertex, (int)drawData);
        }
        if (secondVertex->visible) {
        } else {
            ((int (*)(int, int))routines->finishVertex)((int)secondVertex, (int)drawData);
        }
        curFirstColour = firstVertex->colour;
        endColourLocal = secondVertex->colour;
        curFirstDepth = firstVertex->depth;
        secondDepthWord = secondVertex->depth;
        oneFirstRed = firstVertex->red;
        startGreen = firstVertex->green;
        firstBlue = firstVertex->blue;
        theEndRed = secondVertex->red;
        thisEndGreen = secondVertex->green;
        secondBlue = secondVertex->blue;
    }
    DrawLineBetweenEnds((LineFirstEnd *)startEnd, (LineSecondEnd *)secondEndArea, routines, drawData);
}

/* WHAT IT DOES: Cuts one line to the viewport and draws what is left.
 * HOW: A line whose ends lie beyond the same side is left out, and so is one with an end nearer
 *      than the near side, beyond the far side or behind the camera (flags 0x130).
 *      ClipLineToViewport cuts the others.
 * Entry: the two vertices, the routines, and the drawing data.
 * Exit: what is seen of the line is in the picture. */
/* @implements 0x006B5246 ff7 DrawSoftwareLine */
void DrawSoftwareLine(LineFirstVertex *firstVertex, LineSecondVertex *secondVertex, LineRoutineSet *routines, LineDrawData *drawData)
{
    int clippedLine[10];
    int anyFlags;
    GraphicsState *graphics;
    int thisAllFlags;

    graphics = GetGraphicsState();
    anyFlags = firstVertex->clipFlags | secondVertex->clipFlags;
    thisAllFlags = firstVertex->clipFlags & secondVertex->clipFlags;
    if (thisAllFlags) {
    } else if (anyFlags & 0x130) {
    } else {
        ClipLineToViewport(firstVertex->pixelX, firstVertex->pixelY, secondVertex->pixelX, secondVertex->pixelY, (ClippedLine *)clippedLine, graphics);
        if (!clippedLine[0]) {
            DrawCutLine((ClippedLine *)clippedLine, firstVertex, secondVertex, routines, drawData);
        }
    }
}

/* WHAT IT DOES: Draws a list of lines between vertices that stand on the screen.
 * HOW: LoadScreenVertices takes over the vertices; when all lie beyond one side nothing is
 *      drawn. The depth offset of the frame goes to the raster record, and each pair of numbers
 *      gives one line.
 * Entry: number of vertices, the numbers of the ends of the lines, number of lines, the
 *        vertices, and the graphics record.
 * Exit: the lines are in the picture. */
/* @implements 0x006B52DA ff7 DrawSoftwareLineList */
void DrawSoftwareLineList(int vertexCount, u16 *endNumbers, int lineCount, DrawVertex *vertices, GraphicsState *graphics)
{
    LineSecondVertex *lineEnd;
    LineFirstVertex *lineStart;
    SoftwareRasterState *theRaster;
    int oneLinesLeft;
    LineRoutineSet *ownRoutineSet;
    int numberTwo;
    int firstNumber;
    SoftScreenVertex *thisScreenVertices;
    VertexRenderData *vertexData;
    int state;
    SoftwareRendererData *renderer;
    LineDrawData *drawData;

    renderer = graphics->softwareRenderer;
    drawData = (LineDrawData *)((int)renderer + 56);
    vertexData = renderer->vertexData;
    LoadScreenVertices(vertexCount, vertices, vertexData, (int)drawData);
    if (vertexData->clipFlagsAll) {
    } else {
        ownRoutineSet = (LineRoutineSet *)((int)drawData + 340);
        thisScreenVertices = vertexData->screenVertices;
        state = (int)graphics->featureStates;
        theRaster = renderer->rasterState;
        theRaster->constantDepth = vertexData->wholeDepthOffset;
        for (oneLinesLeft = lineCount; oneLinesLeft > 0; oneLinesLeft--) {
            firstNumber = *endNumbers;
            endNumbers++;
            lineStart = (LineFirstVertex *)((int)thisScreenVertices + firstNumber * 96);
            numberTwo = *endNumbers;
            endNumbers++;
            lineEnd = (LineSecondVertex *)((int)thisScreenVertices + numberTwo * 96);
            DrawSoftwareLine(lineStart, lineEnd, ownRoutineSet, drawData);
        }
    }
}
