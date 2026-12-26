#include "game.h"

/* WHAT IT DOES: Multiplies two integers and divides by a third.
 * HOW: Hand-written assembly in the original: the product has 64 bits, so that it cannot run
 *      over.
 * Entry: the two factors and the divisor.
 * Exit: the quotient without its remainder. */
/* @behaves 0x006A3200 ff7 MultiplyDivide */
int MultiplyDivide(int value, int factor, int divisor)
{
    return (__int64)value * factor / divisor;
}

/* WHAT IT DOES: Clips a line to the viewport and prepares it for drawing.
 * HOW: A line that goes up is turned round first. A line outside is turned away. One that
 *      crosses an edge is moved to it, and MultiplyDivide gives the change of the other
 *      coordinate from the slope. Lines without a height or a width need no slope. The test for
 *      far coordinates at the start is switched off.
 * Entry: the first point, the second point, the line record, and the graphics record with the
 *        edges of the viewport.
 * Exit: the state of the record is 0 when the line can be drawn, with its ends, the two
 *        differences, the height and the number of rows. It is 1 when nothing is left. */
/* @implements 0x006A3221 ff7 ClipLineToViewport */
void ClipLineToViewport(int x1, int y1, int x2, int y2, ClippedLine *line, GraphicsState *state)
{
    int beyondRight;
    int swapped;
    int curAboveTop;
    int belowBottom;
    int theAcrossTotal;
    int downTotal;
    int heightTotal;
    int shiftX;
    int theMoveY;
    int overLeft;

    line->isOutside = 1;
    /* Switched off: far coordinates are not turned away. */
    if (0) {
        if (x1 > 0x10000 || x1 < -0x10000 || x2 > 0x10000 || x2 < -0x10000 || y1 > 0x10000 || y1 < -0x10000 || y2 > 0x10000 || y2 < -0x10000) {
            return;
        }
    }
    downTotal = y2 - y1;
    line->deltaY = downTotal;
    if (downTotal) {
        if (downTotal < 0) {
            swapped = x1;
            x1 = x2;
            x2 = swapped;
            swapped = y1;
            y1 = y2;
            y2 = swapped;
            heightTotal = -downTotal;
        } else {
            heightTotal = downTotal;
        }
        line->height = heightTotal;
        if (y1 <= state->viewportBottom && y2 >= state->viewportY) {
            theAcrossTotal = x2 - x1;
            line->deltaX = theAcrossTotal;
            if (theAcrossTotal) {
                if (theAcrossTotal < 0) {
                    if (x1 >= state->viewportX && x2 <= state->viewportRight) {
                        curAboveTop = state->viewportY - y1;
                        if (curAboveTop > 0 && (y1 = state->viewportY, shiftX = MultiplyDivide(curAboveTop, theAcrossTotal, heightTotal), *(&x1) += shiftX, x1 < state->viewportX)) {
                            return;
                        }
                        belowBottom = y2 - state->viewportBottom;
                        if (belowBottom > 0 && (y2 = state->viewportBottom, shiftX = MultiplyDivide(belowBottom, theAcrossTotal, heightTotal), *(&x2) -= shiftX, x2 > state->viewportRight)) {
                            return;
                        }
                        overLeft = state->viewportX - x2;
                        if (overLeft > 0 && (x2 = state->viewportX, theMoveY = MultiplyDivide(overLeft, heightTotal, theAcrossTotal), *(&y2) += theMoveY, y2 < state->viewportY)) {
                            return;
                        }
                        beyondRight = x1 - state->viewportRight;
                        if (beyondRight > 0 && (x1 = state->viewportRight, theMoveY = MultiplyDivide(beyondRight, heightTotal, theAcrossTotal), *(&y1) -= theMoveY, y1 > state->viewportBottom)) {
                            return;
                        }
                        line->rowCount = y2 - y1 + 1;
                        line->startX = x1;
                        line->startY = y1;
                        line->endX = x2;
                        line->endY = y2;
                        line->isOutside = 0;
                    }
                } else if (x2 >= state->viewportX && x1 <= state->viewportRight) {
                    curAboveTop = state->viewportY - y1;
                    if (curAboveTop > 0 && (y1 = state->viewportY, shiftX = MultiplyDivide(curAboveTop, theAcrossTotal, heightTotal), *(&x1) += shiftX, x1 > state->viewportRight)) {
                        return;
                    }
                    belowBottom = y2 - state->viewportBottom;
                    if (belowBottom > 0 && (y2 = state->viewportBottom, shiftX = MultiplyDivide(belowBottom, theAcrossTotal, heightTotal), *(&x2) -= shiftX, x2 < state->viewportX)) {
                        return;
                    }
                    overLeft = state->viewportX - x1;
                    if (overLeft > 0 && (x1 = state->viewportX, theMoveY = MultiplyDivide(overLeft, heightTotal, theAcrossTotal), *(&y1) += theMoveY, y1 > state->viewportBottom)) {
                        return;
                    }
                    beyondRight = x2 - state->viewportRight;
                    if (beyondRight > 0 && (x2 = state->viewportRight, theMoveY = MultiplyDivide(beyondRight, heightTotal, theAcrossTotal), *(&y2) -= theMoveY, y2 < state->viewportY)) {
                        return;
                    }
                    line->rowCount = y2 - y1 + 1;
                    line->startX = x1;
                    line->startY = y1;
                    line->endX = x2;
                    line->endY = y2;
                    line->isOutside = 0;
                }
            } else if (x1 >= state->viewportX && (x2 <= state->viewportRight && (y1 <= state->viewportBottom && y2 >= state->viewportY))) {
                curAboveTop = state->viewportY - y1;
                if (curAboveTop > 0) {
                    y1 = state->viewportY;
                }
                belowBottom = y2 - state->viewportBottom;
                if (belowBottom > 0) {
                    y2 = state->viewportBottom;
                }
                line->rowCount = y2 - y1 + 1;
                line->startX = x1;
                line->startY = y1;
                line->endX = x2;
                line->endY = y2;
                line->isOutside = 0;
            }
        }
    } else {
        line->height = 0;
        if (y1 <= state->viewportBottom && y1 >= state->viewportY) {
            theAcrossTotal = x2 - x1;
            line->deltaX = theAcrossTotal;
            if (theAcrossTotal) {
                if (theAcrossTotal < 0) {
                    if (x1 >= state->viewportX && x2 <= state->viewportRight) {
                        overLeft = state->viewportX - x2;
                        if (overLeft > 0) {
                            x2 = state->viewportX;
                        }
                        beyondRight = x1 - state->viewportRight;
                        if (beyondRight > 0) {
                            x1 = state->viewportRight;
                        }
                        line->rowCount = y2 - y1 + 1;
                        line->startX = x1;
                        line->startY = y1;
                        line->endX = x2;
                        line->endY = y2;
                        line->isOutside = 0;
                    }
                } else if (x2 >= state->viewportX && x1 <= state->viewportRight) {
                    overLeft = state->viewportX - x1;
                    if (overLeft > 0) {
                        x1 = state->viewportX;
                    }
                    beyondRight = x2 - state->viewportRight;
                    if (beyondRight > 0) {
                        x2 = state->viewportRight;
                    }
                    line->rowCount = 1;
                    line->startX = x1;
                    line->startY = y1;
                    line->endX = x2;
                    line->endY = y2;
                    line->isOutside = 0;
                }
            } else if (x1 >= state->viewportX && x2 <= state->viewportRight) {
                line->rowCount = 1;
                line->startX = x1;
                line->startY = y1;
                line->endX = x2;
                line->endY = y2;
                line->isOutside = 0;
            }
        }
    }
}

/* WHAT IT DOES: Draws a line, clipped to the viewport.
 * HOW: ClipLineToViewport fills the record; DrawUnclippedLine draws what is left.
 * Entry: the first point, the second point, the colour and the graphics record.
 * Exit: nothing. */
/* @implements 0x006A3946 ff7 DrawClippedLine */
void DrawClippedLine(int x1, int y1, int x2, int y2, int colour, GraphicsState *state)
{
    int clippedLine[2];
    int clippedX1;
    int leftYHere;
    int rightX;
    int clippedY2Here;
    int unused[4];

    ClipLineToViewport(x1, y1, x2, y2, (ClippedLine *)clippedLine, state);
    if (!clippedLine[0]) {
        DrawUnclippedLine(clippedX1, leftYHere, rightX, clippedY2Here, colour, state);
    }
}
