#include "game.h"

/* WHAT IT DOES: Draws a line that is less than half as steep as it is long, from both ends to
 *      the middle.
 * HOW: Hand-written assembly in the original. Every turn sets two pixels at each end. The error
 *      chooses one of three patterns for the two steps: none to the side, the second one, or
 *      the first one. Up to three pixels are left over and drawn at the end.
 * Entry: the start error, bytes to the side, bytes along the line, the colour, the addresses of
 *        the first and of the last pixel. Two increments, a limit, the number of double steps
 *        and the number of pixels left over stand in globals.
 * Exit: nothing; the pixels are written. */
/* @behaves 0x006A39A0 ff7 DrawShallowLinePixels */
void DrawShallowLinePixels(int error, int sideStep, int step, int color, int first, int last)
{
    int count;

    count = lineDoubleSteps;
    *(u16 *)first = (u16)color;
    *(u16 *)last = (u16)color;
    while (count) {
        if (error < 0) {
            first += step;
            *(u16 *)first = (u16)color;
            first += step;
            *(u16 *)first = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            error += lineSteadyErrorStep;
        } else if (error < lineErrorLimit) {
            first += step;
            *(u16 *)first = (u16)color;
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            error += lineMixedErrorStep;
        } else {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            first += step;
            *(u16 *)first = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            error += lineMixedErrorStep;
        }
        count--;
    }
    count = lineSparePixels;
    if (count) {
        if (error < 0) {
            first += step;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step;
                    *(u16 *)last = (u16)color;
                }
            }
        } else if (error < lineErrorLimit) {
            first += step;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step + sideStep;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step;
                    *(u16 *)last = (u16)color;
                }
            }
        } else {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step + sideStep;
                    *(u16 *)last = (u16)color;
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws a line that is at least half as steep as it is long, from both ends to
 *      the middle.
 * HOW: Hand-written assembly in the original. Every turn sets two pixels at each end. The error
 *      chooses one of three patterns for the two steps: both to the side, the second one, or
 *      the first one. Up to three pixels are left over and drawn at the end.
 * Entry: the start error, bytes to the side, bytes along the line, the colour, the addresses of
 *        the first and of the last pixel. Two increments, a limit, the number of double steps
 *        and the number of pixels left over stand in globals.
 * Exit: nothing; the pixels are written. */
/* @behaves 0x006A3AA1 ff7 DrawSteeperLinePixels */
void DrawSteeperLinePixels(int error, int sideStep, int step, int color, int first, int last)
{
    int count;

    count = lineDoubleSteps;
    *(u16 *)first = (u16)color;
    *(u16 *)last = (u16)color;
    while (count) {
        if (error > 0) {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            error += lineSteadyErrorStep;
        } else if (error < lineErrorLimit) {
            first += step;
            *(u16 *)first = (u16)color;
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            error += lineMixedErrorStep;
        } else {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            first += step;
            *(u16 *)first = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            error += lineMixedErrorStep;
        }
        count--;
    }
    count = lineSparePixels;
    if (count) {
        if (error > 0) {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step + sideStep;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step + sideStep;
                    *(u16 *)last = (u16)color;
                }
            }
        } else if (error < lineErrorLimit) {
            first += step;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step + sideStep;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step;
                    *(u16 *)last = (u16)color;
                }
            }
        } else {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step;
                    if (error > lineErrorLimit) {
                        last -= sideStep;
                    }
                    *(u16 *)last = (u16)color;
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets a row or a column of 16 bit pixels.
 * HOW: Hand-written assembly in the original. At least one pixel is set.
 * Entry: number of pixels, bytes from one to the next, the colour, the address of the first.
 * Exit: nothing; the pixels are written. */
/* @behaves 0x006A3BB8 ff7 DrawStraightLinePixels */
void DrawStraightLinePixels(int count, int step, int color, int address)
{
    do {
        *(u16 *)address = (u16)color;
        address += step;
        count--;
    } while (count > 0);
}

/* WHAT IT DOES: Draws a line of 16 bit pixels in one colour without clipping it.
 * HOW: A line straight down is drawn at once by DrawStraightLinePixels. For the others the axes
 *      are exchanged when the line is steeper than half a right angle and the ends when it runs
 *      backwards, so that one loop does for all directions. A quarter of its pixels is the
 *      number of turns, because each turn draws four, two from each end. DrawShallowLinePixels
 *      draws lines that go to the side less than half as far as along, DrawSteeperLinePixels
 *      the rest. The row length is 4,096 bytes when picture and depth buffer share one block,
 *      that of the locked surface otherwise. The last pixel of a line straight down is left
 *      out.
 * Entry: x and y of the first end, x and y of the second end, the packed colour, and the
 *        graphics record.
 * Exit: the pixels are written. */
/* @implements 0x006A3BD7 ff7 DrawUnclippedLine */
void DrawUnclippedLine(int startX, int startY, int endX, int endY, int colour, GraphicsState *graphics)
{
    int downSideSteepHere;
    int theDownStepSteep;
    int downSideFlat;
    int downStepFlatWord;
    int exchangedVal;
    int sideRowSteep;
    int rowStepFlat;
    int sideLengthKept;
    int mainLength;
    int mySameSign;
    int rowBytesValue;
    int lastDown;
    int ownMixedStep;
    int equalStep;
    int firstDownUsed;
    int thisFirstAcross;
    int turnsUsed;
    int lastAcrossUsed;
    int signY;
    int signX;
    int theSteep;
    int oneError;
    int limit;
    int deltaXHere;
    int deltaYUsed;
    int leftOver;

    if (*(int *)((char *)graphics->softwareRenderer + 16)) {
        rowBytesValue = 0x1000;
    } else {
        rowBytesValue = graphics->surfacePitch;
    }
    deltaXHere = endX - startX;
    if (deltaXHere < 0) {
        signX = -1;
        mainLength = -deltaXHere;
    } else {
        if (!deltaXHere) {
            deltaYUsed = endY - startY;
            if (deltaYUsed < 0) {
                DrawStraightLinePixels(-deltaYUsed, rowBytesValue, colour, GetPixelAddress(startX, endY, (int)graphics));
            } else {
                DrawStraightLinePixels(deltaYUsed, rowBytesValue, colour, GetPixelAddress(startX, startY, (int)graphics));
            }
            return;
        }
        signX = 1;
        mainLength = deltaXHere;
    }
    deltaYUsed = endY - startY;
    if (deltaYUsed < 0) {
        signY = -1;
        sideLengthKept = -deltaYUsed;
    } else {
        signY = 1;
        sideLengthKept = deltaYUsed;
    }
    if (signX == signY) {
        mySameSign = 1;
    } else {
        mySameSign = -1;
    }
    if (sideLengthKept > mainLength) {
        startX ^= startY;
        startY ^= startX;
        startX ^= startY;
        endX ^= endY;
        endY ^= endX;
        endX ^= endY;
        mainLength ^= sideLengthKept;
        sideLengthKept ^= mainLength;
        mainLength ^= sideLengthKept;
        theSteep = 1;
    } else {
        theSteep = 0;
    }
    if (startX > endX) {
        thisFirstAcross = endX;
        firstDownUsed = endY;
        lastAcrossUsed = startX;
        lastDown = startY;
    } else {
        thisFirstAcross = startX;
        firstDownUsed = startY;
        lastAcrossUsed = endX;
        lastDown = endY;
    }
    turnsUsed = mainLength - 1 >> 2;
    leftOver = mainLength - 1 & 3;
    if (!theSteep) {
        ownMixedStep = sideLengthKept * 4 - mainLength * 2;
        if (ownMixedStep < 0) {
            limit = sideLengthKept * 2;
            equalStep = limit * 2;
            oneError = equalStep - mainLength;
            lineSteadyErrorStep = equalStep;
            lineMixedErrorStep = ownMixedStep;
            lineErrorLimit = limit;
            lineSparePixels = leftOver;
            lineDoubleSteps = turnsUsed;
            rowStepFlat = rowBytesValue;
            if (mySameSign < 0) {
                rowStepFlat = -rowStepFlat;
            }
            DrawShallowLinePixels(oneError, rowStepFlat, 2, colour, GetPixelAddress(thisFirstAcross, firstDownUsed, (int)graphics), GetPixelAddress(lastAcrossUsed, lastDown, (int)graphics));
        } else {
            limit = (sideLengthKept - mainLength) * 2;
            equalStep = limit * 2;
            oneError = equalStep + mainLength;
            lineSteadyErrorStep = equalStep;
            lineMixedErrorStep = ownMixedStep;
            lineErrorLimit = limit;
            lineSparePixels = leftOver;
            lineDoubleSteps = turnsUsed;
            sideRowSteep = rowBytesValue;
            if (mySameSign < 0) {
                sideRowSteep = -sideRowSteep;
            }
            DrawSteeperLinePixels(oneError, sideRowSteep, 2, colour, GetPixelAddress(thisFirstAcross, firstDownUsed, (int)graphics), GetPixelAddress(lastAcrossUsed, lastDown, (int)graphics));
        }
    } else {
        exchangedVal = thisFirstAcross;
        thisFirstAcross = firstDownUsed;
        firstDownUsed = exchangedVal;
        exchangedVal = lastAcrossUsed;
        lastAcrossUsed = lastDown;
        lastDown = exchangedVal;
        ownMixedStep = sideLengthKept * 4 - mainLength * 2;
        if (ownMixedStep < 0) {
            limit = sideLengthKept * 2;
            equalStep = limit * 2;
            oneError = equalStep - mainLength;
            lineSteadyErrorStep = equalStep;
            lineMixedErrorStep = ownMixedStep;
            lineErrorLimit = limit;
            lineSparePixels = leftOver;
            lineDoubleSteps = turnsUsed;
            downSideFlat = 2;
            if (mySameSign < 0) {
                downSideFlat = -downSideFlat;
            }
            downStepFlatWord = rowBytesValue;
            DrawShallowLinePixels(oneError, downSideFlat, downStepFlatWord, colour, GetPixelAddress(thisFirstAcross, firstDownUsed, (int)graphics), GetPixelAddress(lastAcrossUsed, lastDown, (int)graphics));
        } else {
            limit = (sideLengthKept - mainLength) * 2;
            equalStep = limit * 2;
            oneError = equalStep + mainLength;
            lineSteadyErrorStep = equalStep;
            lineMixedErrorStep = ownMixedStep;
            lineErrorLimit = limit;
            lineSparePixels = leftOver;
            lineDoubleSteps = turnsUsed;
            downSideSteepHere = 2;
            if (mySameSign < 0) {
                downSideSteepHere = -downSideSteepHere;
            }
            theDownStepSteep = rowBytesValue;
            DrawSteeperLinePixels(oneError, downSideSteepHere, theDownStepSteep, colour, GetPixelAddress(thisFirstAcross, firstDownUsed, (int)graphics), GetPixelAddress(lastAcrossUsed, lastDown, (int)graphics));
        }
    }
}
