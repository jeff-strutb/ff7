#include "game.h"

/* WHAT IT DOES: Gives the three corners of a triangle of the question sign their place and
 *      size.
 * HOW: Each corner times the size of the sign, plus the place of the sign.
 * Entry: place for the corners, the corners, the place of the sign.
 * Exit: nothing. */
/* @implements 0x006B56A0 ff7 PlaceQuitSignCorners */
void PlaceQuitSignCorners(FloatVector *placed, FloatVector *corners, FloatVector *signPlace)
{
    int corner;

    for (corner = 0; corner < 3; corner++) {
        placed->x = corners->x * quitSignScale + signPlace->x;
        placed->y = corners->y * quitSignScale + signPlace->y;
        placed->z = corners->z * quitSignScale + signPlace->z;
        placed++;
        corners++;
    }
}

/* WHAT IT DOES: Draws the sign beside the quit question: a red triangle, a white one inside it
 *      and a black question mark.
 * HOW: Fourteen triangles, two for each part of the question mark. The first two get darker to
 *      one side. Each is placed by the size and place of the sign and added to the list as
 *      three vertices.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B5719 ff7 DrawQuitSign */
void DrawQuitSign(void)
{
    ScreenVertex *theStemTwoThird;
    ScreenVertex *stemTwoSecond;
    ScreenVertex *thisStemTwoFirst;
    ScreenVertex *thisStemOneThird;
    ScreenVertex *stemOneSecondPtr;
    ScreenVertex *stemOneFirstUsed;
    ScreenVertex *slantTwoThirdUsed;
    ScreenVertex *slantTwoSecond;
    ScreenVertex *theSlantTwoFirst;
    ScreenVertex *slantOneCornerC;
    ScreenVertex *slantOneSecond;
    ScreenVertex *slantOneCornerA;
    ScreenVertex *sideTwoThird;
    ScreenVertex *theSideTwoSecond;
    ScreenVertex *mySideTwoFirst;
    ScreenVertex *sideOneThirdUsed;
    ScreenVertex *sideOneCornerBRef;
    ScreenVertex *sideOneCornerAPointer;
    ScreenVertex *top_two_third_held;
    ScreenVertex *topTwoSecond;
    ScreenVertex *topTwoFirst;
    ScreenVertex *topOneThirdPtr;
    ScreenVertex *topOneSecondPtr;
    ScreenVertex *topOneFirst;
    ScreenVertex *myEndTwoThird;
    ScreenVertex *theEndTwoSecond;
    ScreenVertex *ownEndTwoFirst;
    ScreenVertex *endOneThirdHere;
    ScreenVertex *endOneSecondNow;
    ScreenVertex *thisEndOneFirst;
    ScreenVertex *dotTwoThirdUsed;
    ScreenVertex *dotTwoSecondRef;
    ScreenVertex *dotTwoCornerA;
    ScreenVertex *dotOneThirdKept;
    ScreenVertex *theDotOneSecond;
    ScreenVertex *curDotOneFirst;
    ScreenVertex *whiteThirdHeld;
    ScreenVertex *whiteCornerB;
    ScreenVertex *whiteCornerA;
    ScreenVertex *redThird;
    ScreenVertex *curRedSecond;
    ScreenVertex *redCornerA;
    int firstXWord;
    int first_y;
    int unusedValue;
    int secondX;
    int curSecondY;
    int thisUnused;
    int thirdXLocal;
    int oneThirdY;
    int unused;

    if (ReserveSpritePrimitives(14, quitSignList)) {
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitSignRed, (FloatVector *)&quitSignX);
        redCornerA = quitSignList->currentVertices;
        *(int *)&redCornerA->x = firstXWord;
        *(int *)&redCornerA->y = first_y;
        redCornerA->z = 0x3c23d70a;
        redCornerA->rhw = 0x3f800000;
        redCornerA->colour = -0x7f010000;
        redCornerA->specular = -0x1000000;
        curRedSecond = quitSignList->currentVertices + 1;
        *(int *)&curRedSecond->x = secondX;
        *(int *)&curRedSecond->y = curSecondY;
        curRedSecond->z = 0x3c23d70a;
        curRedSecond->rhw = 0x3f800000;
        curRedSecond->colour = -0x7f800000;
        curRedSecond->specular = -0x1000000;
        redThird = quitSignList->currentVertices + 2;
        *(int *)&redThird->x = thirdXLocal;
        *(int *)&redThird->y = oneThirdY;
        redThird->z = 0x3c23d70a;
        redThird->rhw = 0x3f800000;
        redThird->colour = -0x80000000;
        redThird->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitSignWhite, (FloatVector *)&quitSignX);
        whiteCornerA = quitSignList->currentVertices;
        *(int *)&whiteCornerA->x = firstXWord;
        *(int *)&whiteCornerA->y = first_y;
        whiteCornerA->z = 0x3c23d70a;
        whiteCornerA->rhw = 0x3f800000;
        whiteCornerA->colour = -0x7f000001;
        whiteCornerA->specular = -0x1000000;
        whiteCornerB = quitSignList->currentVertices + 1;
        *(int *)&whiteCornerB->x = secondX;
        *(int *)&whiteCornerB->y = curSecondY;
        whiteCornerB->z = 0x3c23d70a;
        whiteCornerB->rhw = 0x3f800000;
        whiteCornerB->colour = -0x7f7f7f80;
        whiteCornerB->specular = -0x1000000;
        whiteThirdHeld = quitSignList->currentVertices + 2;
        *(int *)&whiteThirdHeld->x = thirdXLocal;
        *(int *)&whiteThirdHeld->y = oneThirdY;
        whiteThirdHeld->z = 0x3c23d70a;
        whiteThirdHeld->rhw = 0x3f800000;
        whiteThirdHeld->colour = -0x80000000;
        whiteThirdHeld->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkDotOne, (FloatVector *)&quitSignX);
        curDotOneFirst = quitSignList->currentVertices;
        *(int *)&curDotOneFirst->x = firstXWord;
        *(int *)&curDotOneFirst->y = first_y;
        curDotOneFirst->z = 0x3c23d70a;
        curDotOneFirst->rhw = 0x3f800000;
        curDotOneFirst->colour = -0x80000000;
        curDotOneFirst->specular = -0x1000000;
        theDotOneSecond = quitSignList->currentVertices + 1;
        *(int *)&theDotOneSecond->x = secondX;
        *(int *)&theDotOneSecond->y = curSecondY;
        theDotOneSecond->z = 0x3c23d70a;
        theDotOneSecond->rhw = 0x3f800000;
        theDotOneSecond->colour = -0x80000000;
        theDotOneSecond->specular = -0x1000000;
        dotOneThirdKept = quitSignList->currentVertices + 2;
        *(int *)&dotOneThirdKept->x = thirdXLocal;
        *(int *)&dotOneThirdKept->y = oneThirdY;
        dotOneThirdKept->z = 0x3c23d70a;
        dotOneThirdKept->rhw = 0x3f800000;
        dotOneThirdKept->colour = -0x80000000;
        dotOneThirdKept->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkDotTwo, (FloatVector *)&quitSignX);
        dotTwoCornerA = quitSignList->currentVertices;
        *(int *)&dotTwoCornerA->x = firstXWord;
        *(int *)&dotTwoCornerA->y = first_y;
        dotTwoCornerA->z = 0x3c23d70a;
        dotTwoCornerA->rhw = 0x3f800000;
        dotTwoCornerA->colour = -0x80000000;
        dotTwoCornerA->specular = -0x1000000;
        dotTwoSecondRef = quitSignList->currentVertices + 1;
        *(int *)&dotTwoSecondRef->x = secondX;
        *(int *)&dotTwoSecondRef->y = curSecondY;
        dotTwoSecondRef->z = 0x3c23d70a;
        dotTwoSecondRef->rhw = 0x3f800000;
        dotTwoSecondRef->colour = -0x80000000;
        dotTwoSecondRef->specular = -0x1000000;
        dotTwoThirdUsed = quitSignList->currentVertices + 2;
        *(int *)&dotTwoThirdUsed->x = thirdXLocal;
        *(int *)&dotTwoThirdUsed->y = oneThirdY;
        dotTwoThirdUsed->z = 0x3c23d70a;
        dotTwoThirdUsed->rhw = 0x3f800000;
        dotTwoThirdUsed->colour = -0x80000000;
        dotTwoThirdUsed->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkEndOne, (FloatVector *)&quitSignX);
        thisEndOneFirst = quitSignList->currentVertices;
        *(int *)&thisEndOneFirst->x = firstXWord;
        *(int *)&thisEndOneFirst->y = first_y;
        thisEndOneFirst->z = 0x3c23d70a;
        thisEndOneFirst->rhw = 0x3f800000;
        thisEndOneFirst->colour = -0x80000000;
        thisEndOneFirst->specular = -0x1000000;
        endOneSecondNow = quitSignList->currentVertices + 1;
        *(int *)&endOneSecondNow->x = secondX;
        *(int *)&endOneSecondNow->y = curSecondY;
        endOneSecondNow->z = 0x3c23d70a;
        endOneSecondNow->rhw = 0x3f800000;
        endOneSecondNow->colour = -0x80000000;
        endOneSecondNow->specular = -0x1000000;
        endOneThirdHere = quitSignList->currentVertices + 2;
        *(int *)&endOneThirdHere->x = thirdXLocal;
        *(int *)&endOneThirdHere->y = oneThirdY;
        endOneThirdHere->z = 0x3c23d70a;
        endOneThirdHere->rhw = 0x3f800000;
        endOneThirdHere->colour = -0x80000000;
        endOneThirdHere->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkEndTwo, (FloatVector *)&quitSignX);
        ownEndTwoFirst = quitSignList->currentVertices;
        *(int *)&ownEndTwoFirst->x = firstXWord;
        *(int *)&ownEndTwoFirst->y = first_y;
        ownEndTwoFirst->z = 0x3c23d70a;
        ownEndTwoFirst->rhw = 0x3f800000;
        ownEndTwoFirst->colour = -0x80000000;
        ownEndTwoFirst->specular = -0x1000000;
        theEndTwoSecond = quitSignList->currentVertices + 1;
        *(int *)&theEndTwoSecond->x = secondX;
        *(int *)&theEndTwoSecond->y = curSecondY;
        theEndTwoSecond->z = 0x3c23d70a;
        theEndTwoSecond->rhw = 0x3f800000;
        theEndTwoSecond->colour = -0x80000000;
        theEndTwoSecond->specular = -0x1000000;
        myEndTwoThird = quitSignList->currentVertices + 2;
        *(int *)&myEndTwoThird->x = thirdXLocal;
        *(int *)&myEndTwoThird->y = oneThirdY;
        myEndTwoThird->z = 0x3c23d70a;
        myEndTwoThird->rhw = 0x3f800000;
        myEndTwoThird->colour = -0x80000000;
        myEndTwoThird->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkTopOne, (FloatVector *)&quitSignX);
        topOneFirst = quitSignList->currentVertices;
        *(int *)&topOneFirst->x = firstXWord;
        *(int *)&topOneFirst->y = first_y;
        topOneFirst->z = 0x3c23d70a;
        topOneFirst->rhw = 0x3f800000;
        topOneFirst->colour = -0x80000000;
        topOneFirst->specular = -0x1000000;
        topOneSecondPtr = quitSignList->currentVertices + 1;
        *(int *)&topOneSecondPtr->x = secondX;
        *(int *)&topOneSecondPtr->y = curSecondY;
        topOneSecondPtr->z = 0x3c23d70a;
        topOneSecondPtr->rhw = 0x3f800000;
        topOneSecondPtr->colour = -0x80000000;
        topOneSecondPtr->specular = -0x1000000;
        topOneThirdPtr = quitSignList->currentVertices + 2;
        *(int *)&topOneThirdPtr->x = thirdXLocal;
        *(int *)&topOneThirdPtr->y = oneThirdY;
        topOneThirdPtr->z = 0x3c23d70a;
        topOneThirdPtr->rhw = 0x3f800000;
        topOneThirdPtr->colour = -0x80000000;
        topOneThirdPtr->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkTopTwo, (FloatVector *)&quitSignX);
        topTwoFirst = quitSignList->currentVertices;
        *(int *)&topTwoFirst->x = firstXWord;
        *(int *)&topTwoFirst->y = first_y;
        topTwoFirst->z = 0x3c23d70a;
        topTwoFirst->rhw = 0x3f800000;
        topTwoFirst->colour = -0x80000000;
        topTwoFirst->specular = -0x1000000;
        topTwoSecond = quitSignList->currentVertices + 1;
        *(int *)&topTwoSecond->x = secondX;
        *(int *)&topTwoSecond->y = curSecondY;
        topTwoSecond->z = 0x3c23d70a;
        topTwoSecond->rhw = 0x3f800000;
        topTwoSecond->colour = -0x80000000;
        topTwoSecond->specular = -0x1000000;
        top_two_third_held = quitSignList->currentVertices + 2;
        *(int *)&top_two_third_held->x = thirdXLocal;
        *(int *)&top_two_third_held->y = oneThirdY;
        top_two_third_held->z = 0x3c23d70a;
        top_two_third_held->rhw = 0x3f800000;
        top_two_third_held->colour = -0x80000000;
        top_two_third_held->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkSideOne, (FloatVector *)&quitSignX);
        sideOneCornerAPointer = quitSignList->currentVertices;
        *(int *)&sideOneCornerAPointer->x = firstXWord;
        *(int *)&sideOneCornerAPointer->y = first_y;
        sideOneCornerAPointer->z = 0x3c23d70a;
        sideOneCornerAPointer->rhw = 0x3f800000;
        sideOneCornerAPointer->colour = -0x80000000;
        sideOneCornerAPointer->specular = -0x1000000;
        sideOneCornerBRef = quitSignList->currentVertices + 1;
        *(int *)&sideOneCornerBRef->x = secondX;
        *(int *)&sideOneCornerBRef->y = curSecondY;
        sideOneCornerBRef->z = 0x3c23d70a;
        sideOneCornerBRef->rhw = 0x3f800000;
        sideOneCornerBRef->colour = -0x80000000;
        sideOneCornerBRef->specular = -0x1000000;
        sideOneThirdUsed = quitSignList->currentVertices + 2;
        *(int *)&sideOneThirdUsed->x = thirdXLocal;
        *(int *)&sideOneThirdUsed->y = oneThirdY;
        sideOneThirdUsed->z = 0x3c23d70a;
        sideOneThirdUsed->rhw = 0x3f800000;
        sideOneThirdUsed->colour = -0x80000000;
        sideOneThirdUsed->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkSideTwo, (FloatVector *)&quitSignX);
        mySideTwoFirst = quitSignList->currentVertices;
        *(int *)&mySideTwoFirst->x = firstXWord;
        *(int *)&mySideTwoFirst->y = first_y;
        mySideTwoFirst->z = 0x3c23d70a;
        mySideTwoFirst->rhw = 0x3f800000;
        mySideTwoFirst->colour = -0x80000000;
        mySideTwoFirst->specular = -0x1000000;
        theSideTwoSecond = quitSignList->currentVertices + 1;
        *(int *)&theSideTwoSecond->x = secondX;
        *(int *)&theSideTwoSecond->y = curSecondY;
        theSideTwoSecond->z = 0x3c23d70a;
        theSideTwoSecond->rhw = 0x3f800000;
        theSideTwoSecond->colour = -0x80000000;
        theSideTwoSecond->specular = -0x1000000;
        sideTwoThird = quitSignList->currentVertices + 2;
        *(int *)&sideTwoThird->x = thirdXLocal;
        *(int *)&sideTwoThird->y = oneThirdY;
        sideTwoThird->z = 0x3c23d70a;
        sideTwoThird->rhw = 0x3f800000;
        sideTwoThird->colour = -0x80000000;
        sideTwoThird->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkSlantOne, (FloatVector *)&quitSignX);
        slantOneCornerA = quitSignList->currentVertices;
        *(int *)&slantOneCornerA->x = firstXWord;
        *(int *)&slantOneCornerA->y = first_y;
        slantOneCornerA->z = 0x3c23d70a;
        slantOneCornerA->rhw = 0x3f800000;
        slantOneCornerA->colour = -0x80000000;
        slantOneCornerA->specular = -0x1000000;
        slantOneSecond = quitSignList->currentVertices + 1;
        *(int *)&slantOneSecond->x = secondX;
        *(int *)&slantOneSecond->y = curSecondY;
        slantOneSecond->z = 0x3c23d70a;
        slantOneSecond->rhw = 0x3f800000;
        slantOneSecond->colour = -0x80000000;
        slantOneSecond->specular = -0x1000000;
        slantOneCornerC = quitSignList->currentVertices + 2;
        *(int *)&slantOneCornerC->x = thirdXLocal;
        *(int *)&slantOneCornerC->y = oneThirdY;
        slantOneCornerC->z = 0x3c23d70a;
        slantOneCornerC->rhw = 0x3f800000;
        slantOneCornerC->colour = -0x80000000;
        slantOneCornerC->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkSlantTwo, (FloatVector *)&quitSignX);
        theSlantTwoFirst = quitSignList->currentVertices;
        *(int *)&theSlantTwoFirst->x = firstXWord;
        *(int *)&theSlantTwoFirst->y = first_y;
        theSlantTwoFirst->z = 0x3c23d70a;
        theSlantTwoFirst->rhw = 0x3f800000;
        theSlantTwoFirst->colour = -0x80000000;
        theSlantTwoFirst->specular = -0x1000000;
        slantTwoSecond = quitSignList->currentVertices + 1;
        *(int *)&slantTwoSecond->x = secondX;
        *(int *)&slantTwoSecond->y = curSecondY;
        slantTwoSecond->z = 0x3c23d70a;
        slantTwoSecond->rhw = 0x3f800000;
        slantTwoSecond->colour = -0x80000000;
        slantTwoSecond->specular = -0x1000000;
        slantTwoThirdUsed = quitSignList->currentVertices + 2;
        *(int *)&slantTwoThirdUsed->x = thirdXLocal;
        *(int *)&slantTwoThirdUsed->y = oneThirdY;
        slantTwoThirdUsed->z = 0x3c23d70a;
        slantTwoThirdUsed->rhw = 0x3f800000;
        slantTwoThirdUsed->colour = -0x80000000;
        slantTwoThirdUsed->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkStemOne, (FloatVector *)&quitSignX);
        stemOneFirstUsed = quitSignList->currentVertices;
        *(int *)&stemOneFirstUsed->x = firstXWord;
        *(int *)&stemOneFirstUsed->y = first_y;
        stemOneFirstUsed->z = 0x3c23d70a;
        stemOneFirstUsed->rhw = 0x3f800000;
        stemOneFirstUsed->colour = -0x80000000;
        stemOneFirstUsed->specular = -0x1000000;
        stemOneSecondPtr = quitSignList->currentVertices + 1;
        *(int *)&stemOneSecondPtr->x = secondX;
        *(int *)&stemOneSecondPtr->y = curSecondY;
        stemOneSecondPtr->z = 0x3c23d70a;
        stemOneSecondPtr->rhw = 0x3f800000;
        stemOneSecondPtr->colour = -0x80000000;
        stemOneSecondPtr->specular = -0x1000000;
        thisStemOneThird = quitSignList->currentVertices + 2;
        *(int *)&thisStemOneThird->x = thirdXLocal;
        *(int *)&thisStemOneThird->y = oneThirdY;
        thisStemOneThird->z = 0x3c23d70a;
        thisStemOneThird->rhw = 0x3f800000;
        thisStemOneThird->colour = -0x80000000;
        thisStemOneThird->specular = -0x1000000;
        *(int *)((char *)quitSignList + 112) += quitSignList->vertexBytes;
        PlaceQuitSignCorners((FloatVector *)&firstXWord, (FloatVector *)quitMarkStemTwo, (FloatVector *)&quitSignX);
        thisStemTwoFirst = quitSignList->currentVertices;
        *(int *)&thisStemTwoFirst->x = firstXWord;
        *(int *)&thisStemTwoFirst->y = first_y;
        thisStemTwoFirst->z = 0x3c23d70a;
        thisStemTwoFirst->rhw = 0x3f800000;
        thisStemTwoFirst->colour = -0x80000000;
        thisStemTwoFirst->specular = -0x1000000;
        stemTwoSecond = quitSignList->currentVertices + 1;
        *(int *)&stemTwoSecond->x = secondX;
        *(int *)&stemTwoSecond->y = curSecondY;
        stemTwoSecond->z = 0x3c23d70a;
        stemTwoSecond->rhw = 0x3f800000;
        stemTwoSecond->colour = -0x80000000;
        stemTwoSecond->specular = -0x1000000;
        theStemTwoThird = quitSignList->currentVertices + 2;
        *(int *)&theStemTwoThird->x = thirdXLocal;
        *(int *)&theStemTwoThird->y = oneThirdY;
        theStemTwoThird->z = 0x3c23d70a;
        theStemTwoThird->rhw = 0x3f800000;
        theStemTwoThird->colour = -0x80000000;
        theStemTwoThird->specular = -0x1000000;
    }
}

/* WHAT IT DOES: Works out size and place of the picture for a notice or the quit question.
 * HOW: 320 by 240, the same in the middle of 640 by 480, or the full 640 by 480, as the menu
 *      does.
 * Entry: nothing.
 * Exit: nothing; origin, size and the flag for the small screen are set. */
/* @implements 0x006B66EC ff7 SetNoticeScreen */
void SetNoticeScreen(void)
{
    int screenMode;

    screenMode = ReadScreenSizeMode();
    if (!screenMode) {
        menuOriginX = 0;
        menuOriginY = 0;
        menuWidth = 320;
        menuHeight = 240;
        isLowResolution = 1;
    } else if (screenMode == 1) {
        menuOriginX = 160;
        menuOriginY = 120;
        menuWidth = 320;
        menuHeight = 240;
        isLowResolution = 1;
    } else {
        menuOriginX = 0;
        menuOriginY = 0;
        menuWidth = 640;
        menuHeight = 480;
        isLowResolution = 0;
    }
}

/* WHAT IT DOES: Draws the question whether to leave the game and reads the answer, for one
 *      frame.
 * HOW: Three lines of text, Yes and No with the one that is not chosen in grey, the hand, and
 *      the sign. The hand starts at No. Left and right change the answer, the button that
 *      confirms ends the loop.
 * Entry: nothing.
 * Exit: nothing; the flag for the answer is set when it is given. */
/* @implements 0x006B67A2 ff7 RunQuitChoice */
void RunQuitChoice(void)
{
    int handX;
    int thisLine;
    int wordWidth;
    int noLeft;
    int thisYesLeft;

    if (quitQuestionOpen != 1) {
        quitChoosesNo = 1;
        quitQuestionOpen = 1;
    }
    DrawQuitSign();
    if (isLowResolution != 1) {
        DrawMenuWindow((MenuRects *)&quitBoxLeft, 0.1f);
        for (thisLine = 0; thisLine < 3; thisLine++) {
            DrawMenuText(quitBoxLeft + 100, quitBoxTop + thisLine * 26 + 18, (char *)(thisLine * 30 + (int)("$O")), 7, 0x3c23d70a);
        }
        wordWidth = GetTextWidth(quitYesText);
        thisYesLeft = quitBoxLeft + 100 - wordWidth / 4;
        DrawMenuText(thisYesLeft, quitBoxTop + 156, quitYesText, quitChoosesNo ? 0 : 7, 0x3c23d70a);
        wordWidth = GetTextWidth(quitNoText);
        noLeft = quitBoxLeft + quitBoxWidth + (-100) - wordWidth / 4;
        DrawMenuText(noLeft, quitBoxTop + 156, quitNoText, quitChoosesNo ? 7 : 0, 0x3c23d70a);
        handX = quitChoosesNo ? noLeft - 50 : thisYesLeft - 50;
        DrawMenuHand(handX, quitBoxTop + 164, 0x3a83126f);
    } else {
        DrawMenuWindowLow((MenuRects *)&quitBoxLeftLow, 0.1f);
        for (thisLine = 0; thisLine < 3; thisLine++) {
            DrawMenuTextLow(quitBoxLeftLow + 50, quitBoxTopLow + thisLine * 13 + 9, (char *)(thisLine * 30 + (int)("$O")), 7, 0x3c23d70a);
        }
        wordWidth = GetTextWidthLow(quitYesText);
        thisYesLeft = quitBoxLeftLow + 50 - wordWidth / 4;
        DrawMenuTextLow(thisYesLeft, quitBoxTopLow + 78, quitYesText, quitChoosesNo ? 0 : 7, 0x3c23d70a);
        wordWidth = GetTextWidthLow(quitNoText);
        noLeft = quitBoxLeftLow + quitBoxWidthLow + (-50) - wordWidth / 4;
        DrawMenuTextLow(noLeft, quitBoxTopLow + 78, quitNoText, quitChoosesNo ? 7 : 0, 0x3c23d70a);
        handX = quitChoosesNo ? noLeft - 25 : thisYesLeft - 25;
        DrawMenuHandLow(handX, quitBoxTopLow + 82, 0x3a83126f);
    }
    if (IsMenuButtonRepeated(0x8000) || IsMenuButtonRepeated(0x2000)) {
        PlaySoundEffect(1);
        quitChoosesNo ^= 1;
    }
    if (AreButtonsPressed(32)) {
        PlaySoundEffect(1);
        quitIsAnswered = 1;
        quitQuestionOpen = 0;
    }
}

/* WHAT IT DOES: Keeps the viewport aside before a notice or the quit question is drawn.
 * HOW: Copies place and size.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006B6B14 ff7 KeepViewport */
void KeepViewport(GraphicsState *graphics)
{
    keptViewportX = graphics->viewportX;
    keptViewportY = graphics->viewportY;
    keptViewportWidth = graphics->viewportWidth;
    keptViewportHeight = graphics->viewportHeight;
}

/* WHAT IT DOES: Puts back the viewport after a notice or the quit question.
 * HOW: Sets the place and size that were kept.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006B6B54 ff7 RestoreViewport */
void RestoreViewport(GraphicsState *graphics)
{
    SetViewport(keptViewportX, keptViewportY, keptViewportWidth, keptViewportHeight, graphics);
}

/* WHAT IT DOES: Draws a window with one line of plain text in the middle of an empty screen, as
 *      for a change of disc.
 * HOW: Turns the text into letters of the menu, draws one whole frame with a black ground,
 *      shows it and puts the viewport back.
 * Entry: the plain text.
 * Exit: nothing. */
/* @implements 0x006B6B80 ff7 ShowNoticeBox */
void ShowNoticeBox(s8 *plainText)
{
    int curBoxWidth;
    int redPart;
    int green;
    int bluePart;
    int alphaPart;
    GraphicsState *graphicsState;
    s16 window[4];

    graphicsState = GetGraphicsState();
    KeepViewport(graphicsState);
    SetNoticeScreen();
    EncodeMenuText((u8 *)noticeLetters, plainText);
    AdvanceInstancePool((InstanceRound *)graphicsState->instancePool);
    ResetSpriteKit((SoftwareRenderer *)graphicsState->spriteKit);
    bluePart = 0;
    green = 0;
    redPart = 0;
    alphaPart = 0x3f800000;
    SetBackgroundColour((int)&redPart, graphicsState);
    ClearScreenParts(1, 1, 0, graphicsState);
    if (BeginScene(0, graphicsState)) {
        if (isLowResolution != 1) {
            curBoxWidth = GetTextWidth(noticeLetters) + 20;
            SetMenuRect((MenuRects *)window, 320 - curBoxWidth / 2, 215, curBoxWidth, 51);
            DrawMenuWindow((MenuRects *)window, 0.1f);
            DrawMenuText(window[0] + 12, window[1] + 14, noticeLetters, 7, 0);
        } else {
            curBoxWidth = GetTextWidthLow(noticeLetters) + 10;
            SetMenuRect((MenuRects *)window, 160 - curBoxWidth / 2, 107, curBoxWidth, 26);
            DrawMenuWindowLow((MenuRects *)window, 0.1f);
            DrawMenuTextLow(window[0] + 6, window[1] + 7, noticeLetters, 7, 0);
        }
        DrawNoticeLists();
        EndScene(graphicsState);
    }
    FlipScreen(graphicsState);
    ClearDrawStats(graphicsState->drawStats);
    RestoreViewport(graphicsState);
}

/* WHAT IT DOES: Runs the quit question for one frame.
 * HOW: Only passes the call on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B6D47 ff7 StepQuitQuestion */
void StepQuitQuestion(void)
{
    RunQuitChoice();
}

/* WHAT IT DOES: Draws the lists that a notice or the quit question has filled.
 * HOW: First the sign, the grounds, the window pictures and the letters without transparency,
 *      then the half transparent window picture; at the end the viewport of the menu is set.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B6D51 ff7 DrawNoticeLists */
void DrawNoticeLists(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    StartDrawPass(0, graphics);
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(quitSignList, graphics);
    DrawSpriteBlocks(opaqueShapes, graphics);
    if (isLowResolution != 1) {
        DrawSpriteBlocks((DrawingList *)windowTextureA, graphics);
        DrawSpriteBlocks((DrawingList *)windowTextureC, graphics);
        DrawSpriteBlocks(windowFrameTexture, graphics);
        DrawSpriteBlocks(windowTextureB, graphics);
        DrawSpriteBlocks(windowTextureD, graphics);
        DrawSpriteBlocks((DrawingList *)fontTextureA, graphics);
        DrawSpriteBlocks((DrawingList *)fontTextureB, graphics);
    } else {
        DrawSpriteBlocks(windowTextureLow, graphics);
        DrawSpriteBlocks(windowFrameTexture, graphics);
        DrawSpriteBlocks(fontTextureLow, graphics);
    }
    StartDrawPass(1, graphics);
    SetRenderFeature(2, 0, graphics);
    if (isLowResolution != 1) {
        DrawSpriteBlocks(windowTextureAHalf, graphics);
    } else {
        DrawSpriteBlocks(windowTextureLowHalf, graphics);
    }
    SetViewport(menuOriginX, menuOriginY, menuWidth, menuHeight, graphics);
}

/* WHAT IT DOES: Creates the drawing list for the triangles of the question sign.
 * HOW: A list of single triangles without a picture and without transparency.
 * Entry: nothing.
 * Exit: nothing; the list is set. */
/* @implements 0x006B6EE3 ff7 CreateQuitSign */
void CreateQuitSign(void)
{
    int loadOptions[29];
    GraphicsState *graphicsState;

    graphicsState = GetGraphicsState();
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)loadOptions);
    SetLoadBlendMode(4, (GraphicsLoadOptions *)loadOptions);
    quitSignList = CreateSprite(1, 2, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
}

/* WHAT IT DOES: Frees the drawing list of the question sign.
 * HOW: Only when there is one.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B6F32 ff7 FreeQuitSign */
void FreeQuitSign(void)
{
    if (quitSignList) {
        FreeSpriteAt((int *)&quitSignList);
    }
}

/* WHAT IT DOES: Sets the start values for the loop of the quit question.
 * HOW: Works out the screen, creates the list of the sign, sets its size to 3 or 1.5 and its
 *      place for the 640 by 480 or the 320 by 240 screen, and clears the flag that ends the
 *      loop.
 * Entry: nothing.
 * Exit: nothing; size and place of the sign and the two flags of the question are set. */
/* @implements 0x006B6F4D ff7 OpenQuitQuestion */
void OpenQuitQuestion(void)
{
    SetNoticeScreen();
    CreateQuitSign();
    quitSignScale = isLowResolution ? 1.5f : 3.0f;
    if (isLowResolution != 1) {
        quitSignX = 170.0f;
        quitSignY = 190.0f;
        quitSignZ = 0;
    } else {
        quitSignX = (float)menuOriginX + 85.0f;
        quitSignY = (float)menuOriginY + 95.0f;
        quitSignZ = 0;
    }
    quitIsAnswered = 0;
    quitQuestionOpen = quitIsAnswered;
}

/* WHAT IT DOES: Asks whether to leave the game and closes the program when the answer is yes.
 * HOW: Has a loop of its own, so the game stands still, but sound goes on. For yes it sends the
 *      window the message to close. Then it waits a quarter of a second and puts the viewport
 *      back.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006B6FED ff7 RunQuitQuestion */
void RunQuitQuestion(GraphicsState *graphics)
{
    int redPart;
    int green;
    int bluePart;
    int alpha;

    KeepViewport(graphics);
    OpenQuitQuestion();
    do {
        ReadInputDevices(0);
        AdvanceInstancePool((InstanceRound *)graphics->instancePool);
        ResetSpriteKit((SoftwareRenderer *)graphics->spriteKit);
        bluePart = 0;
        green = 0;
        redPart = 0;
        alpha = 0x3f800000;
        SetBackgroundColour((int)&redPart, graphics);
        ClearScreenParts(1, 1, 0, graphics);
        if (BeginScene(0, graphics)) {
            StepQuitQuestion();
            DrawNoticeLists();
            EndScene(graphics);
        }
        FlipScreen(graphics);
        ClearDrawStats(graphics->drawStats);
        UpdateSound();
    } while (!quitIsAnswered);
    if (!quitChoosesNo) {
        SendMessageA(graphics->window, 16, graphics->quitCode, 0);
    }
    FreeQuitSign();
    ReadInputDevices(0);
    Sleep(250);
    RestoreViewport(graphics);
}
