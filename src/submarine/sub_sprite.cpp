#include "game.h"

/* WHAT IT DOES: Adds one picture of the submarine game's display to the drawing lists, cut into
 *      two or four pieces where it needs pictures from more than one texture.
 * HOW: On the full screen the size and the place in the picture are doubled, for the big
 *      picture is 512 dots wide and stored as four textures of 256. A piece inside one quarter
 *      is one rectangle. One that crosses the middle from left to right or from top to bottom
 *      becomes two, and one that crosses both becomes four, each put into the list of its
 *      quarter. On a small screen the whole picture is one texture, so one rectangle is enough
 *      and its distance from the middle of the display is halved. Every corner of a piece gets
 *      the colour of the same corner of the whole. The value for one divided by the distance is
 *      0.5 at all corners.
 * Entry: the place on the screen; the place and the size in the picture; the palette; the depth
 *        as the bits of a floating point number; the four drawing lists; the colours of the
 *        four corners: upper left, lower left, upper right, lower right.
 * Exit: nothing; the drawing lists have grown. */
/* @implements 0x007992C0 ff7 AddSubHudPicture */
void AddSubHudPicture(s16 screenX, s16 screenY, s16 pictureX, s16 pictureY, s16 width, s16 height, s16 palette, int depth, DrawingList *upperLeftList, DrawingList *upperRightList, DrawingList *lowerLeftList, DrawingList *lowerRightList, int topLeftColour, int bottomLeftColour, int topRightColour, int bottomRightColour)
{
    ScreenVertex *smallCornerFourKept;
    ScreenVertex *smallThird;
    ScreenVertex *smallSecondAt;
    ScreenVertex *smallCornerOneUsed;
    ScreenVertex *lowerRightCornerFour;
    ScreenVertex *thisLowerRightCornerThree;
    ScreenVertex *lowerRightSecond;
    ScreenVertex *lower_right_corner_one_now;
    ScreenVertex *lowerLeftFourth;
    ScreenVertex *lowerLeftCornerThreeHeld;
    ScreenVertex *lowerLeftCornerTwo;
    ScreenVertex *lowerLeftCornerOne;
    ScreenVertex *upperRightFourth;
    ScreenVertex *upperRightCornerThree;
    ScreenVertex *upperRightCornerTwo;
    ScreenVertex *upperRightCornerOne;
    ScreenVertex *upperLeftFourth;
    ScreenVertex *upperLeftCornerThreeRef;
    ScreenVertex *upper_left_corner_two_now;
    ScreenVertex *upperLeftCornerOne;
    ScreenVertex *curBottomCornerFour;
    ScreenVertex *ownBottomCornerThree;
    ScreenVertex *ownBottomSecond;
    ScreenVertex *bottomCornerOneHeld;
    ScreenVertex *thisTopCornerFour;
    ScreenVertex *ownTopCornerThree;
    ScreenVertex *topSecond;
    ScreenVertex *topFirst;
    ScreenVertex *rightFourth;
    ScreenVertex *rightCornerThree;
    ScreenVertex *rightCornerTwo;
    ScreenVertex *rightCornerOne;
    ScreenVertex *ownLeftFourth;
    ScreenVertex *leftCornerThree;
    ScreenVertex *thisLeftCornerTwo;
    ScreenVertex *thisLeftCornerOne;
    ScreenVertex *wholeFourthUsed;
    ScreenVertex *wholeThird;
    ScreenVertex *wholeSecond;
    ScreenVertex *wholeCornerOneNow;
    s16 cutKindNow;
    s16 ownFirstTop;
    float textureHeightHeld;
    float textureWideKept;
    s16 reachesLowHeld;
    s16 beginsLowUsed;
    s16 curSecondU;
    float textureTopValue;
    s16 ownFirstLeft;
    float theTextureU;
    s16 curEndsRight;
    s16 startsRightHeld;
    s16 theSecondHeight;
    s16 ownFirstHeight;
    DrawingList *listUsed;
    s16 secondWidthNow;
    s16 firstWidth;
    s16 mySecondV;

    switch (ReadScreenSizeMode()) {
    case 2:
        pictureX <<= 1;
        pictureY <<= 1;
        width <<= 1;
        height <<= 1;
        startsRightHeld = pictureX >= 256;
        curEndsRight = pictureX + width > 256;
        beginsLowUsed = pictureY >= 256;
        reachesLowHeld = pictureY + height > 256;
        if (startsRightHeld == curEndsRight && beginsLowUsed == reachesLowHeld) {
            cutKindNow = startsRightHeld * 2 | beginsLowUsed;
            switch ((u32)cutKindNow) {
            case 0:
                ownFirstLeft = pictureX;
                ownFirstTop = pictureY;
                listUsed = upperLeftList;
                break;
            case 1:
                ownFirstLeft = pictureX;
                ownFirstTop = pictureY - 256;
                listUsed = lowerLeftList;
                break;
            case 2:
                ownFirstLeft = pictureX - 256;
                ownFirstTop = pictureY;
                listUsed = upperRightList;
                break;
            case 3:
                ownFirstLeft = pictureX - 256;
                ownFirstTop = pictureY - 256;
                listUsed = lowerRightList;
            }
            if (ReserveSpritePrimitives(1, listUsed)) {
                theTextureU = (float)ownFirstLeft * 0.00390625f;
                textureTopValue = (float)ownFirstTop * 0.00390625f;
                textureWideKept = (float)width * 0.00390625f;
                textureHeightHeld = (float)height * 0.00390625f;
                wholeCornerOneNow = listUsed->currentVertices;
                wholeCornerOneNow->x = (float)screenX;
                wholeCornerOneNow->y = (float)screenY;
                wholeCornerOneNow->z = depth;
                wholeCornerOneNow->rhw = 0x3f000000;
                wholeCornerOneNow->colour = topLeftColour;
                wholeCornerOneNow->u = *(int *)&theTextureU;
                wholeCornerOneNow->v = *(int *)&textureTopValue;
                wholeSecond = listUsed->currentVertices + 1;
                wholeSecond->x = (float)screenX;
                wholeSecond->y = (float)screenY + (float)height;
                wholeSecond->z = depth;
                wholeSecond->rhw = 0x3f000000;
                wholeSecond->colour = bottomLeftColour;
                wholeSecond->u = *(int *)&theTextureU;
                *(float *)&wholeSecond->v = textureTopValue + textureHeightHeld;
                wholeThird = listUsed->currentVertices + 2;
                wholeThird->x = (float)screenX + (float)width;
                wholeThird->y = (float)screenY;
                wholeThird->z = depth;
                wholeThird->rhw = 0x3f000000;
                wholeThird->colour = topRightColour;
                *(float *)&wholeThird->u = theTextureU + textureWideKept;
                wholeThird->v = *(int *)&textureTopValue;
                wholeFourthUsed = listUsed->currentVertices + 3;
                wholeFourthUsed->x = (float)screenX + (float)width;
                wholeFourthUsed->y = (float)screenY + (float)height;
                wholeFourthUsed->z = depth;
                wholeFourthUsed->rhw = 0x3f000000;
                wholeFourthUsed->colour = bottomRightColour;
                *(float *)&wholeFourthUsed->u = theTextureU + textureWideKept;
                *(float *)&wholeFourthUsed->v = textureTopValue + textureHeightHeld;
                *listUsed->currentPalette = palette;
                listUsed->lastPalette = (int)((void *)palette);
            }
        } else {
            if (!startsRightHeld && curEndsRight) {
                if (beginsLowUsed) {
                    cutKindNow = 2;
                } else if (reachesLowHeld) {
                    cutKindNow = 5;
                } else {
                    cutKindNow = 1;
                }
            } else if (startsRightHeld) {
                cutKindNow = 4;
            } else {
                cutKindNow = 3;
            }
            switch ((u32)cutKindNow) {
            case 1:
            case 2:
                ownFirstLeft = pictureX;
                ownFirstTop = pictureY;
                firstWidth = 256 - pictureX;
                ownFirstHeight = height;
                curSecondU = 0;
                mySecondV = pictureY;
                secondWidthNow = pictureX + width + (-256);
                theSecondHeight = height;
                listUsed = cutKindNow == 1 ? upperLeftList : lowerLeftList;
                if (ReserveSpritePrimitives(1, listUsed)) {
                    theTextureU = (float)ownFirstLeft * 0.00390625f;
                    textureTopValue = (float)ownFirstTop * 0.00390625f;
                    textureWideKept = (float)firstWidth * 0.00390625f;
                    textureHeightHeld = (float)ownFirstHeight * 0.00390625f;
                    thisLeftCornerOne = listUsed->currentVertices;
                    thisLeftCornerOne->x = (float)screenX;
                    thisLeftCornerOne->y = (float)screenY;
                    thisLeftCornerOne->z = depth;
                    thisLeftCornerOne->rhw = 0x3f000000;
                    thisLeftCornerOne->colour = topLeftColour;
                    thisLeftCornerOne->u = *(int *)&theTextureU;
                    thisLeftCornerOne->v = *(int *)&textureTopValue;
                    thisLeftCornerTwo = listUsed->currentVertices + 1;
                    thisLeftCornerTwo->x = (float)screenX;
                    thisLeftCornerTwo->y = (float)screenY + (float)ownFirstHeight;
                    thisLeftCornerTwo->z = depth;
                    thisLeftCornerTwo->rhw = 0x3f000000;
                    thisLeftCornerTwo->colour = bottomLeftColour;
                    thisLeftCornerTwo->u = *(int *)&theTextureU;
                    *(float *)&thisLeftCornerTwo->v = textureTopValue + textureHeightHeld;
                    leftCornerThree = listUsed->currentVertices + 2;
                    leftCornerThree->x = (float)screenX + (float)firstWidth;
                    leftCornerThree->y = (float)screenY;
                    leftCornerThree->z = depth;
                    leftCornerThree->rhw = 0x3f000000;
                    leftCornerThree->colour = topRightColour;
                    *(float *)&leftCornerThree->u = theTextureU + textureWideKept;
                    leftCornerThree->v = *(int *)&textureTopValue;
                    ownLeftFourth = listUsed->currentVertices + 3;
                    ownLeftFourth->x = (float)screenX + (float)firstWidth;
                    ownLeftFourth->y = (float)screenY + (float)ownFirstHeight;
                    ownLeftFourth->z = depth;
                    ownLeftFourth->rhw = 0x3f000000;
                    ownLeftFourth->colour = bottomRightColour;
                    *(float *)&ownLeftFourth->u = theTextureU + textureWideKept;
                    *(float *)&ownLeftFourth->v = textureTopValue + textureHeightHeld;
                    *listUsed->currentPalette = palette;
                    listUsed->lastPalette = (int)((void *)palette);
                }
                listUsed = cutKindNow == 1 ? upperRightList : lowerRightList;
                if (ReserveSpritePrimitives(1, listUsed)) {
                    theTextureU = (float)curSecondU * 0.00390625f;
                    textureTopValue = (float)mySecondV * 0.00390625f;
                    textureWideKept = (float)secondWidthNow * 0.00390625f;
                    textureHeightHeld = (float)theSecondHeight * 0.00390625f;
                    screenX += firstWidth;
                    rightCornerOne = listUsed->currentVertices;
                    rightCornerOne->x = (float)screenX;
                    rightCornerOne->y = (float)screenY;
                    rightCornerOne->z = depth;
                    rightCornerOne->rhw = 0x3f000000;
                    rightCornerOne->colour = topLeftColour;
                    rightCornerOne->u = *(int *)&theTextureU;
                    rightCornerOne->v = *(int *)&textureTopValue;
                    rightCornerTwo = listUsed->currentVertices + 1;
                    rightCornerTwo->x = (float)screenX;
                    rightCornerTwo->y = (float)screenY + (float)theSecondHeight;
                    rightCornerTwo->z = depth;
                    rightCornerTwo->rhw = 0x3f000000;
                    rightCornerTwo->colour = bottomLeftColour;
                    rightCornerTwo->u = *(int *)&theTextureU;
                    *(float *)&rightCornerTwo->v = textureTopValue + textureHeightHeld;
                    rightCornerThree = listUsed->currentVertices + 2;
                    rightCornerThree->x = (float)screenX + (float)secondWidthNow;
                    rightCornerThree->y = (float)screenY;
                    rightCornerThree->z = depth;
                    rightCornerThree->rhw = 0x3f000000;
                    rightCornerThree->colour = topRightColour;
                    *(float *)&rightCornerThree->u = theTextureU + textureWideKept;
                    rightCornerThree->v = *(int *)&textureTopValue;
                    rightFourth = listUsed->currentVertices + 3;
                    rightFourth->x = (float)screenX + (float)secondWidthNow;
                    rightFourth->y = (float)screenY + (float)theSecondHeight;
                    rightFourth->z = depth;
                    rightFourth->rhw = 0x3f000000;
                    rightFourth->colour = bottomRightColour;
                    *(float *)&rightFourth->u = theTextureU + textureWideKept;
                    *(float *)&rightFourth->v = textureTopValue + textureHeightHeld;
                    *listUsed->currentPalette = palette;
                    listUsed->lastPalette = (int)((void *)palette);
                }
                break;
            case 3:
            case 4:
                ownFirstLeft = pictureX;
                ownFirstTop = pictureY;
                firstWidth = width;
                ownFirstHeight = 256 - pictureY;
                curSecondU = pictureX;
                mySecondV = 0;
                secondWidthNow = width;
                theSecondHeight = pictureY + height + (-256);
                listUsed = cutKindNow == 3 ? upperLeftList : upperRightList;
                if (ReserveSpritePrimitives(1, listUsed)) {
                    theTextureU = (float)ownFirstLeft * 0.00390625f;
                    textureTopValue = (float)ownFirstTop * 0.00390625f;
                    textureWideKept = (float)firstWidth * 0.00390625f;
                    textureHeightHeld = (float)ownFirstHeight * 0.00390625f;
                    topFirst = listUsed->currentVertices;
                    topFirst->x = (float)screenX;
                    topFirst->y = (float)screenY;
                    topFirst->z = depth;
                    topFirst->rhw = 0x3f000000;
                    topFirst->colour = topLeftColour;
                    topFirst->u = *(int *)&theTextureU;
                    topFirst->v = *(int *)&textureTopValue;
                    topSecond = listUsed->currentVertices + 1;
                    topSecond->x = (float)screenX;
                    topSecond->y = (float)screenY + (float)ownFirstHeight;
                    topSecond->z = depth;
                    topSecond->rhw = 0x3f000000;
                    topSecond->colour = bottomLeftColour;
                    topSecond->u = *(int *)&theTextureU;
                    *(float *)&topSecond->v = textureTopValue + textureHeightHeld;
                    ownTopCornerThree = listUsed->currentVertices + 2;
                    ownTopCornerThree->x = (float)screenX + (float)firstWidth;
                    ownTopCornerThree->y = (float)screenY;
                    ownTopCornerThree->z = depth;
                    ownTopCornerThree->rhw = 0x3f000000;
                    ownTopCornerThree->colour = topRightColour;
                    *(float *)&ownTopCornerThree->u = theTextureU + textureWideKept;
                    ownTopCornerThree->v = *(int *)&textureTopValue;
                    thisTopCornerFour = listUsed->currentVertices + 3;
                    thisTopCornerFour->x = (float)screenX + (float)firstWidth;
                    thisTopCornerFour->y = (float)screenY + (float)ownFirstHeight;
                    thisTopCornerFour->z = depth;
                    thisTopCornerFour->rhw = 0x3f000000;
                    thisTopCornerFour->colour = bottomRightColour;
                    *(float *)&thisTopCornerFour->u = theTextureU + textureWideKept;
                    *(float *)&thisTopCornerFour->v = textureTopValue + textureHeightHeld;
                    *listUsed->currentPalette = palette;
                    listUsed->lastPalette = (int)((void *)palette);
                }
                listUsed = cutKindNow == 3 ? lowerLeftList : lowerRightList;
                if (ReserveSpritePrimitives(1, listUsed)) {
                    theTextureU = (float)curSecondU * 0.00390625f;
                    textureTopValue = (float)mySecondV * 0.00390625f;
                    textureWideKept = (float)secondWidthNow * 0.00390625f;
                    textureHeightHeld = (float)theSecondHeight * 0.00390625f;
                    screenY += ownFirstHeight;
                    bottomCornerOneHeld = listUsed->currentVertices;
                    bottomCornerOneHeld->x = (float)screenX;
                    bottomCornerOneHeld->y = (float)screenY;
                    bottomCornerOneHeld->z = depth;
                    bottomCornerOneHeld->rhw = 0x3f000000;
                    bottomCornerOneHeld->colour = topLeftColour;
                    bottomCornerOneHeld->u = *(int *)&theTextureU;
                    bottomCornerOneHeld->v = *(int *)&textureTopValue;
                    ownBottomSecond = listUsed->currentVertices + 1;
                    ownBottomSecond->x = (float)screenX;
                    ownBottomSecond->y = (float)screenY + (float)theSecondHeight;
                    ownBottomSecond->z = depth;
                    ownBottomSecond->rhw = 0x3f000000;
                    ownBottomSecond->colour = bottomLeftColour;
                    ownBottomSecond->u = *(int *)&theTextureU;
                    *(float *)&ownBottomSecond->v = textureTopValue + textureHeightHeld;
                    ownBottomCornerThree = listUsed->currentVertices + 2;
                    ownBottomCornerThree->x = (float)screenX + (float)secondWidthNow;
                    ownBottomCornerThree->y = (float)screenY;
                    ownBottomCornerThree->z = depth;
                    ownBottomCornerThree->rhw = 0x3f000000;
                    ownBottomCornerThree->colour = topRightColour;
                    *(float *)&ownBottomCornerThree->u = theTextureU + textureWideKept;
                    ownBottomCornerThree->v = *(int *)&textureTopValue;
                    curBottomCornerFour = listUsed->currentVertices + 3;
                    curBottomCornerFour->x = (float)screenX + (float)secondWidthNow;
                    curBottomCornerFour->y = (float)screenY + (float)theSecondHeight;
                    curBottomCornerFour->z = depth;
                    curBottomCornerFour->rhw = 0x3f000000;
                    curBottomCornerFour->colour = bottomRightColour;
                    *(float *)&curBottomCornerFour->u = theTextureU + textureWideKept;
                    *(float *)&curBottomCornerFour->v = textureTopValue + textureHeightHeld;
                    *listUsed->currentPalette = palette;
                    listUsed->lastPalette = (int)((void *)palette);
                }
                break;
            case 5:
                ownFirstLeft = pictureX;
                ownFirstTop = pictureY;
                firstWidth = 256 - pictureX;
                ownFirstHeight = 256 - pictureY;
                curSecondU = 0;
                mySecondV = pictureY;
                secondWidthNow = pictureX + width + (-256);
                theSecondHeight = 256 - pictureY;
                listUsed = upperLeftList;
                if (ReserveSpritePrimitives(1, listUsed)) {
                    theTextureU = (float)ownFirstLeft * 0.00390625f;
                    textureTopValue = (float)ownFirstTop * 0.00390625f;
                    textureWideKept = (float)firstWidth * 0.00390625f;
                    textureHeightHeld = (float)ownFirstHeight * 0.00390625f;
                    upperLeftCornerOne = listUsed->currentVertices;
                    upperLeftCornerOne->x = (float)screenX;
                    upperLeftCornerOne->y = (float)screenY;
                    upperLeftCornerOne->z = depth;
                    upperLeftCornerOne->rhw = 0x3f000000;
                    upperLeftCornerOne->colour = topLeftColour;
                    upperLeftCornerOne->u = *(int *)&theTextureU;
                    upperLeftCornerOne->v = *(int *)&textureTopValue;
                    upper_left_corner_two_now = listUsed->currentVertices + 1;
                    upper_left_corner_two_now->x = (float)screenX;
                    upper_left_corner_two_now->y = (float)screenY + (float)ownFirstHeight;
                    upper_left_corner_two_now->z = depth;
                    upper_left_corner_two_now->rhw = 0x3f000000;
                    upper_left_corner_two_now->colour = bottomLeftColour;
                    upper_left_corner_two_now->u = *(int *)&theTextureU;
                    *(float *)&upper_left_corner_two_now->v = textureTopValue + textureHeightHeld;
                    upperLeftCornerThreeRef = listUsed->currentVertices + 2;
                    upperLeftCornerThreeRef->x = (float)screenX + (float)firstWidth;
                    upperLeftCornerThreeRef->y = (float)screenY;
                    upperLeftCornerThreeRef->z = depth;
                    upperLeftCornerThreeRef->rhw = 0x3f000000;
                    upperLeftCornerThreeRef->colour = topRightColour;
                    *(float *)&upperLeftCornerThreeRef->u = theTextureU + textureWideKept;
                    upperLeftCornerThreeRef->v = *(int *)&textureTopValue;
                    upperLeftFourth = listUsed->currentVertices + 3;
                    upperLeftFourth->x = (float)screenX + (float)firstWidth;
                    upperLeftFourth->y = (float)screenY + (float)ownFirstHeight;
                    upperLeftFourth->z = depth;
                    upperLeftFourth->rhw = 0x3f000000;
                    upperLeftFourth->colour = bottomRightColour;
                    *(float *)&upperLeftFourth->u = theTextureU + textureWideKept;
                    *(float *)&upperLeftFourth->v = textureTopValue + textureHeightHeld;
                    *listUsed->currentPalette = palette;
                    listUsed->lastPalette = (int)((void *)palette);
                }
                listUsed = upperRightList;
                if (ReserveSpritePrimitives(1, listUsed)) {
                    theTextureU = (float)curSecondU * 0.00390625f;
                    textureTopValue = (float)mySecondV * 0.00390625f;
                    textureWideKept = (float)secondWidthNow * 0.00390625f;
                    textureHeightHeld = (float)theSecondHeight * 0.00390625f;
                    screenX += firstWidth;
                    upperRightCornerOne = listUsed->currentVertices;
                    upperRightCornerOne->x = (float)screenX;
                    upperRightCornerOne->y = (float)screenY;
                    upperRightCornerOne->z = depth;
                    upperRightCornerOne->rhw = 0x3f000000;
                    upperRightCornerOne->colour = topLeftColour;
                    upperRightCornerOne->u = *(int *)&theTextureU;
                    upperRightCornerOne->v = *(int *)&textureTopValue;
                    upperRightCornerTwo = listUsed->currentVertices + 1;
                    upperRightCornerTwo->x = (float)screenX;
                    upperRightCornerTwo->y = (float)screenY + (float)theSecondHeight;
                    upperRightCornerTwo->z = depth;
                    upperRightCornerTwo->rhw = 0x3f000000;
                    upperRightCornerTwo->colour = bottomLeftColour;
                    upperRightCornerTwo->u = *(int *)&theTextureU;
                    *(float *)&upperRightCornerTwo->v = textureTopValue + textureHeightHeld;
                    upperRightCornerThree = listUsed->currentVertices + 2;
                    upperRightCornerThree->x = (float)screenX + (float)secondWidthNow;
                    upperRightCornerThree->y = (float)screenY;
                    upperRightCornerThree->z = depth;
                    upperRightCornerThree->rhw = 0x3f000000;
                    upperRightCornerThree->colour = topRightColour;
                    *(float *)&upperRightCornerThree->u = theTextureU + textureWideKept;
                    upperRightCornerThree->v = *(int *)&textureTopValue;
                    upperRightFourth = listUsed->currentVertices + 3;
                    upperRightFourth->x = (float)screenX + (float)secondWidthNow;
                    upperRightFourth->y = (float)screenY + (float)theSecondHeight;
                    upperRightFourth->z = depth;
                    upperRightFourth->rhw = 0x3f000000;
                    upperRightFourth->colour = bottomRightColour;
                    *(float *)&upperRightFourth->u = theTextureU + textureWideKept;
                    *(float *)&upperRightFourth->v = textureTopValue + textureHeightHeld;
                    *listUsed->currentPalette = palette;
                    listUsed->lastPalette = (int)((void *)palette);
                }
                screenX -= firstWidth;
                screenY += ownFirstHeight;
                ownFirstTop = 0;
                ownFirstHeight = pictureY + height + (-256);
                mySecondV = 0;
                theSecondHeight = pictureY + height + (-256);
                listUsed = lowerLeftList;
                if (ReserveSpritePrimitives(1, listUsed)) {
                    theTextureU = (float)ownFirstLeft * 0.00390625f;
                    textureTopValue = (float)ownFirstTop * 0.00390625f;
                    textureWideKept = (float)firstWidth * 0.00390625f;
                    textureHeightHeld = (float)ownFirstHeight * 0.00390625f;
                    lowerLeftCornerOne = listUsed->currentVertices;
                    lowerLeftCornerOne->x = (float)screenX;
                    lowerLeftCornerOne->y = (float)screenY;
                    lowerLeftCornerOne->z = depth;
                    lowerLeftCornerOne->rhw = 0x3f000000;
                    lowerLeftCornerOne->colour = topLeftColour;
                    lowerLeftCornerOne->u = *(int *)&theTextureU;
                    lowerLeftCornerOne->v = *(int *)&textureTopValue;
                    lowerLeftCornerTwo = listUsed->currentVertices + 1;
                    lowerLeftCornerTwo->x = (float)screenX;
                    lowerLeftCornerTwo->y = (float)screenY + (float)ownFirstHeight;
                    lowerLeftCornerTwo->z = depth;
                    lowerLeftCornerTwo->rhw = 0x3f000000;
                    lowerLeftCornerTwo->colour = bottomLeftColour;
                    lowerLeftCornerTwo->u = *(int *)&theTextureU;
                    *(float *)&lowerLeftCornerTwo->v = textureTopValue + textureHeightHeld;
                    lowerLeftCornerThreeHeld = listUsed->currentVertices + 2;
                    lowerLeftCornerThreeHeld->x = (float)screenX + (float)firstWidth;
                    lowerLeftCornerThreeHeld->y = (float)screenY;
                    lowerLeftCornerThreeHeld->z = depth;
                    lowerLeftCornerThreeHeld->rhw = 0x3f000000;
                    lowerLeftCornerThreeHeld->colour = topRightColour;
                    *(float *)&lowerLeftCornerThreeHeld->u = theTextureU + textureWideKept;
                    lowerLeftCornerThreeHeld->v = *(int *)&textureTopValue;
                    lowerLeftFourth = listUsed->currentVertices + 3;
                    lowerLeftFourth->x = (float)screenX + (float)firstWidth;
                    lowerLeftFourth->y = (float)screenY + (float)ownFirstHeight;
                    lowerLeftFourth->z = depth;
                    lowerLeftFourth->rhw = 0x3f000000;
                    lowerLeftFourth->colour = bottomRightColour;
                    *(float *)&lowerLeftFourth->u = theTextureU + textureWideKept;
                    *(float *)&lowerLeftFourth->v = textureTopValue + textureHeightHeld;
                    *listUsed->currentPalette = palette;
                    listUsed->lastPalette = (int)((void *)palette);
                }
                listUsed = lowerRightList;
                if (ReserveSpritePrimitives(1, listUsed)) {
                    theTextureU = (float)curSecondU * 0.00390625f;
                    textureTopValue = (float)mySecondV * 0.00390625f;
                    textureWideKept = (float)secondWidthNow * 0.00390625f;
                    textureHeightHeld = (float)theSecondHeight * 0.00390625f;
                    screenX += firstWidth;
                    lower_right_corner_one_now = listUsed->currentVertices;
                    lower_right_corner_one_now->x = (float)screenX;
                    lower_right_corner_one_now->y = (float)screenY;
                    lower_right_corner_one_now->z = depth;
                    lower_right_corner_one_now->rhw = 0x3f000000;
                    lower_right_corner_one_now->colour = topLeftColour;
                    lower_right_corner_one_now->u = *(int *)&theTextureU;
                    lower_right_corner_one_now->v = *(int *)&textureTopValue;
                    lowerRightSecond = listUsed->currentVertices + 1;
                    lowerRightSecond->x = (float)screenX;
                    lowerRightSecond->y = (float)screenY + (float)theSecondHeight;
                    lowerRightSecond->z = depth;
                    lowerRightSecond->rhw = 0x3f000000;
                    lowerRightSecond->colour = bottomLeftColour;
                    lowerRightSecond->u = *(int *)&theTextureU;
                    *(float *)&lowerRightSecond->v = textureTopValue + textureHeightHeld;
                    thisLowerRightCornerThree = listUsed->currentVertices + 2;
                    thisLowerRightCornerThree->x = (float)screenX + (float)secondWidthNow;
                    thisLowerRightCornerThree->y = (float)screenY;
                    thisLowerRightCornerThree->z = depth;
                    thisLowerRightCornerThree->rhw = 0x3f000000;
                    thisLowerRightCornerThree->colour = topRightColour;
                    *(float *)&thisLowerRightCornerThree->u = theTextureU + textureWideKept;
                    thisLowerRightCornerThree->v = *(int *)&textureTopValue;
                    lowerRightCornerFour = listUsed->currentVertices + 3;
                    lowerRightCornerFour->x = (float)screenX + (float)secondWidthNow;
                    lowerRightCornerFour->y = (float)screenY + (float)theSecondHeight;
                    lowerRightCornerFour->z = depth;
                    lowerRightCornerFour->rhw = 0x3f000000;
                    lowerRightCornerFour->colour = bottomRightColour;
                    *(float *)&lowerRightCornerFour->u = theTextureU + textureWideKept;
                    *(float *)&lowerRightCornerFour->v = textureTopValue + textureHeightHeld;
                    *listUsed->currentPalette = palette;
                    listUsed->lastPalette = (int)((void *)palette);
                }
            }
        }
        break;
    case 0:
    case 1:
        screenX = (screenX - subHudCentreX >> 1) + subHudCentreX;
        screenY = (screenY - subHudCentreY >> 1) + subHudCentreY;
        if (ReserveSpritePrimitives(1, upperLeftList)) {
            theTextureU = (float)pictureX * 0.00390625f;
            textureTopValue = (float)pictureY * 0.00390625f;
            textureWideKept = (float)width * 0.00390625f;
            textureHeightHeld = (float)height * 0.00390625f;
            smallCornerOneUsed = upperLeftList->currentVertices;
            smallCornerOneUsed->x = (float)screenX;
            smallCornerOneUsed->y = (float)screenY;
            smallCornerOneUsed->z = depth;
            smallCornerOneUsed->rhw = 0x3f000000;
            smallCornerOneUsed->colour = topLeftColour;
            smallCornerOneUsed->u = *(int *)&theTextureU;
            smallCornerOneUsed->v = *(int *)&textureTopValue;
            smallSecondAt = upperLeftList->currentVertices + 1;
            smallSecondAt->x = (float)screenX;
            smallSecondAt->y = (float)screenY + (float)height;
            smallSecondAt->z = depth;
            smallSecondAt->rhw = 0x3f000000;
            smallSecondAt->colour = bottomLeftColour;
            smallSecondAt->u = *(int *)&theTextureU;
            *(float *)&smallSecondAt->v = textureTopValue + textureHeightHeld;
            smallThird = upperLeftList->currentVertices + 2;
            smallThird->x = (float)screenX + (float)width;
            smallThird->y = (float)screenY;
            smallThird->z = depth;
            smallThird->rhw = 0x3f000000;
            smallThird->colour = topRightColour;
            *(float *)&smallThird->u = theTextureU + textureWideKept;
            smallThird->v = *(int *)&textureTopValue;
            smallCornerFourKept = upperLeftList->currentVertices + 3;
            smallCornerFourKept->x = (float)screenX + (float)width;
            smallCornerFourKept->y = (float)screenY + (float)height;
            smallCornerFourKept->z = depth;
            smallCornerFourKept->rhw = 0x3f000000;
            smallCornerFourKept->colour = bottomRightColour;
            *(float *)&smallCornerFourKept->u = theTextureU + textureWideKept;
            *(float *)&smallCornerFourKept->v = textureTopValue + textureHeightHeld;
            *upperLeftList->currentPalette = palette;
            upperLeftList->lastPalette = (int)((void *)palette);
        }
    }
}
