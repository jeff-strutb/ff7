#include "game.h"

/* WHAT IT DOES: Works out how much of a sprite lies outside the viewport.
 * HOW: Compares the first and the last column and row with the sides. A sprite that is cut gets
 *      the number of columns and rows to leave out on each side. For a sprite inside, or one
 *      all outside, only the kind is stored.
 * Entry: left column, top row, width and height of the sprite, the record for the result, and
 *        the graphics record.
 * Exit: returns 0 when the sprite lies inside, 1 when columns are cut, 2 when rows are cut, 3
 *        for both, 4 when it lies outside; the record has the same number. */
/* @implements 0x006B53E0 ff7 CutSpriteToViewport */
int CutSpriteToViewport(int left, int top, int width, int height, SpriteCut *spriteCut, GraphicsState *graphics)
{
    int lastRow;
    int theRightCut;
    int cutCase;
    int topCut;
    int cutBottom;
    int lastColumn;
    int cutLeft;

    lastColumn = left + width + (-1);
    lastRow = top + height + (-1);
    if (left >= graphics->viewportX && lastColumn <= graphics->viewportRight) {
        if (top >= graphics->viewportY && lastRow <= graphics->viewportBottom) {
            cutCase = 0;
        } else {
            cutCase = 4;
            if (top <= graphics->viewportBottom && lastRow >= graphics->viewportY) {
                topCut = graphics->viewportY - top;
                if (topCut > 0) {
                } else {
                    topCut = 0;
                }
                cutBottom = lastRow - graphics->viewportBottom;
                if (cutBottom > 0) {
                } else {
                    cutBottom = 0;
                }
                cutCase = 2;
                spriteCut->leftCut = 0;
                spriteCut->rightCut = 0;
                spriteCut->topCut = topCut;
                spriteCut->bottomCut = cutBottom;
            }
        }
    } else if (top >= graphics->viewportY && lastRow <= graphics->viewportBottom) {
        cutCase = 4;
        if (left <= graphics->viewportRight && lastColumn >= graphics->viewportX) {
            cutLeft = graphics->viewportX - left;
            if (cutLeft > 0) {
            } else {
                cutLeft = 0;
            }
            theRightCut = lastColumn - graphics->viewportRight;
            if (theRightCut > 0) {
            } else {
                theRightCut = 0;
            }
            cutCase = 1;
            spriteCut->leftCut = cutLeft;
            spriteCut->rightCut = theRightCut;
            spriteCut->topCut = 0;
            spriteCut->bottomCut = 0;
        }
    } else {
        cutCase = 4;
        if (top <= graphics->viewportBottom && (lastRow >= graphics->viewportY && (left <= graphics->viewportRight && lastColumn >= graphics->viewportX))) {
            topCut = graphics->viewportY - top;
            if (topCut > 0) {
            } else {
                topCut = 0;
            }
            cutBottom = lastRow - graphics->viewportBottom;
            if (cutBottom > 0) {
            } else {
                cutBottom = 0;
            }
            cutLeft = graphics->viewportX - left;
            if (cutLeft > 0) {
            } else {
                cutLeft = 0;
            }
            theRightCut = lastColumn - graphics->viewportRight;
            if (theRightCut > 0) {
            } else {
                theRightCut = 0;
            }
            cutCase = 3;
            spriteCut->leftCut = cutLeft;
            spriteCut->rightCut = theRightCut;
            spriteCut->topCut = topCut;
            spriteCut->bottomCut = cutBottom;
        }
    }
    spriteCut->cutKind = cutCase;
    return cutCase;
}
