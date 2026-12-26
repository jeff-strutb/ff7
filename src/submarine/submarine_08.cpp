#include "game.h"

/* WHAT IT DOES: Draws the ground of the sea around the player's submarine.
 * HOW: Takes a window of 24 by 24 cells with the player in the middle, held inside the map.
 *      Each cell is a square of two triangles between its point and the three points that
 *      follow. The points are projected; when all four lie in front of the camera the square
 *      goes into the list of finished triangles, and when only some do, or always with the
 *      software driver, its untouched points go into a list whose own matrix and clipping do
 *      the rest. A test flag gives each square one colour, the mean of its four points. Another
 *      one goes through the whole map of 63 by 63 squares and adds grid lines to it, the ground
 *      itself still only inside the window.
 * Entry: nothing.
 * Exit: always 0; the drawing lists are filled. */
/* @implements 0x00796340 ff7 DrawSeaGround */
int DrawSeaGround(void)
{
    ScreenVertex *flatCutCornerSixCur;
    ScreenVertex *flatCutFive;
    ScreenVertex *flatCutFourNow;
    ScreenVertex *flatCutThreeHeld;
    ScreenVertex *flatCutTwoAt;
    ScreenVertex *flatCutOne;
    ScreenVertex *thisFlatSix;
    ScreenVertex *flatFiveHere;
    ScreenVertex *flatCornerFourUsed;
    ScreenVertex *flatThree;
    ScreenVertex *flat_two_local;
    ScreenVertex *thisFlatOne;
    int flatPointVal;
    ScreenVertex *groundCutSixHeld;
    ScreenVertex *thisGroundCutFive;
    ScreenVertex *groundCutCornerFour;
    ScreenVertex *groundCutThree;
    ScreenVertex *thisGroundCutTwo;
    ScreenVertex *thisGroundCutOne;
    ScreenVertex *curGroundSix;
    ScreenVertex *groundCornerFiveUsed;
    ScreenVertex *oneGroundFour;
    ScreenVertex *groundCornerThreeUsed;
    ScreenVertex *curGroundTwo;
    ScreenVertex *groundOneNow;
    int ownGroundPoint;
    ScreenVertex *cutGridFlatSix;
    ScreenVertex *thisCutGridFlatFive;
    ScreenVertex *curCutGridFlatFour;
    ScreenVertex *myInsideFlatCutThree;
    ScreenVertex *cutGridFlatTwo;
    ScreenVertex *cutGridFlatOne;
    ScreenVertex *cutGridGroundSix;
    ScreenVertex *cutGridGroundFiveNow;
    ScreenVertex *cut_grid_ground_four_local;
    ScreenVertex *thisCutGridGroundThree;
    ScreenVertex *cutGridGroundTwo;
    ScreenVertex *insideCutOne;
    ScreenVertex *cutGridEndTwoHeld;
    ScreenVertex *cutGridEndOneRef;
    ScreenVertex *cutSideLineTwo;
    ScreenVertex *cutSideLineOneCur;
    ScreenVertex *cutLineFourKept;
    ScreenVertex *thisCutGridEdgeThree;
    ScreenVertex *cutGridEdgeTwoNow;
    ScreenVertex *cut_grid_edge_one_ptr;
    ScreenVertex *gridFlatSixNow;
    ScreenVertex *curGridFlatFive;
    ScreenVertex *thisGridFlatFour;
    ScreenVertex *curInsideFlatThree;
    ScreenVertex *gridFlatTwoHere;
    ScreenVertex *gridFlatOnePointer;
    ScreenVertex *ownGridGroundSix;
    ScreenVertex *insideGroundFive;
    ScreenVertex *oneInsideGroundFour;
    ScreenVertex *gridGroundThreeKept;
    ScreenVertex *ownGridGroundTwo;
    ScreenVertex *ownGridGroundOne;
    ScreenVertex *gridEndTwo;
    ScreenVertex *endLineOne;
    ScreenVertex *gridSideTwo;
    ScreenVertex *gridSideOne;
    ScreenVertex *gridLineFourNow;
    ScreenVertex *gridLineThree;
    ScreenVertex *gridEdgeTwo;
    ScreenVertex *gridEdgeOne;
    int pointOfGrid;
    float first_x_val;
    float theFarLeftY;
    float ownFirstZ;
    float firstW;
    int ownSecondX;
    int farRightY;
    int secondZUsed;
    int secondW;
    int nearLeftXHere;
    int myNearLeftY;
    int nearLeftZKept;
    int ownThirdW;
    int nearRightX;
    int fourthY;
    int fourthZ;
    int curFourthW;
    int cur_first_column;
    float thisPerDepth;
    int theColumn;
    int cellRow;
    int playerRowHeld;
    int rowTo;
    int fullMatrixSpace[16];
    int flatColourHere;
    int behindCountValue;
    int lastColumn;
    GraphicsState *state;
    int viewMatrixRoom[16];
    int ownColumn;
    int firstRow;

    state = GetGraphicsState();
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)viewMatrixRoom);
    MakePointToScreenMatrix((int)viewMatrixRoom, (int)fullMatrixSpace);
    SetSpriteMatrix(0, (ModelDrawState *)viewMatrixRoom, seaGroundCutList);
    SetSpriteMatrix(0, (ModelDrawState *)viewMatrixRoom, seaFlatCutList);
    ownColumn = (playerSubX >> 12) + 0x800 >> 6;
    playerRowHeld = 63 - ((playerSubZ >> 12) + 0x800 >> 6);
    cur_first_column = ownColumn - 12 > 0 ? ownColumn - 12 : 0;
    lastColumn = cur_first_column + 24;
    if (lastColumn > 63) {
        lastColumn = 63;
        cur_first_column = 39;
    }
    firstRow = playerRowHeld - 12 > 0 ? playerRowHeld - 12 : 0;
    rowTo = firstRow + 24;
    if (rowTo > 63) {
        rowTo = 63;
        firstRow = 39;
    }
    if (subTestFlags & 0x40) {
        for (cellRow = 0; cellRow < 63; cellRow++) {
            for (theColumn = 0; theColumn < 63; theColumn++) {
                flatColourHere = -0x1000000;
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + cellRow * 0x400 + theColumn * 16, (int)&first_x_val);
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + cellRow * 0x400 + (theColumn + 1) * 16, (int)&ownSecondX);
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + (cellRow + 1) * 0x400 + theColumn * 16, (int)&nearLeftXHere);
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + (cellRow + 1) * 0x400 + (theColumn + 1) * 16, (int)&nearRightX);
                flatColourHere += (u32)*(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 12) >> 2;
                flatColourHere += (u32)*(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12) >> 2;
                flatColourHere += (u32)*(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12) >> 2;
                flatColourHere += (u32)*(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 12) >> 2;
                behindCountValue = 0;
                for (pointOfGrid = 0; pointOfGrid < 4; pointOfGrid++) {
                    if (*(float *)((char *)&firstW + pointOfGrid * 16) < 1.0f) {
                        behindCountValue++;
                    } else {
                        thisPerDepth = 1.0f / *(float *)((char *)&firstW + pointOfGrid * 16);
                        *(float *)((char *)&first_x_val + pointOfGrid * 16) *= thisPerDepth;
                        *(float *)((char *)&theFarLeftY + pointOfGrid * 16) *= thisPerDepth;
                        *(float *)((char *)&ownFirstZ + pointOfGrid * 16) *= thisPerDepth;
                    }
                }
                if (!behindCountValue && state->driverKind != 1) {
                    if (ReserveSpriteLines(2, subLineList)) {
                        gridEdgeOne = subLineList->currentVertices;
                        *(int *)&gridEdgeOne->x = *(int *)&first_x_val;
                        *(int *)&gridEdgeOne->y = *(int *)&theFarLeftY;
                        gridEdgeOne->z = *(int *)&ownFirstZ;
                        gridEdgeOne->rhw = *(int *)&firstW;
                        gridEdgeOne->colour = -0x808081;
                        gridEdgeTwo = subLineList->currentVertices + 1;
                        *(int *)&gridEdgeTwo->x = ownSecondX;
                        *(int *)&gridEdgeTwo->y = farRightY;
                        gridEdgeTwo->z = secondZUsed;
                        gridEdgeTwo->rhw = secondW;
                        gridEdgeTwo->colour = -0x808081;
                        gridLineThree = subLineList->currentVertices + 2;
                        *(int *)&gridLineThree->x = ownSecondX;
                        *(int *)&gridLineThree->y = farRightY;
                        gridLineThree->z = secondZUsed;
                        gridLineThree->rhw = secondW;
                        gridLineThree->colour = -0x808081;
                        gridLineFourNow = subLineList->currentVertices + 3;
                        *(int *)&gridLineFourNow->x = nearRightX;
                        *(int *)&gridLineFourNow->y = fourthY;
                        gridLineFourNow->z = fourthZ;
                        gridLineFourNow->rhw = curFourthW;
                        gridLineFourNow->colour = -0x808081;
                    }
                    if (!theColumn && ReserveSpriteLines(1, subLineList)) {
                        gridSideOne = subLineList->currentVertices;
                        *(int *)&gridSideOne->x = nearLeftXHere;
                        *(int *)&gridSideOne->y = myNearLeftY;
                        gridSideOne->z = nearLeftZKept;
                        gridSideOne->rhw = ownThirdW;
                        gridSideOne->colour = -0x808081;
                        gridSideTwo = subLineList->currentVertices + 1;
                        *(int *)&gridSideTwo->x = *(int *)&first_x_val;
                        *(int *)&gridSideTwo->y = *(int *)&theFarLeftY;
                        gridSideTwo->z = *(int *)&ownFirstZ;
                        gridSideTwo->rhw = *(int *)&firstW;
                        gridSideTwo->colour = -0x808081;
                    }
                    if (cellRow == 62 && ReserveSpriteLines(1, subLineList)) {
                        endLineOne = subLineList->currentVertices;
                        *(int *)&endLineOne->x = nearRightX;
                        *(int *)&endLineOne->y = fourthY;
                        endLineOne->z = fourthZ;
                        endLineOne->rhw = curFourthW;
                        endLineOne->colour = -0x808081;
                        gridEndTwo = subLineList->currentVertices + 1;
                        *(int *)&gridEndTwo->x = nearLeftXHere;
                        *(int *)&gridEndTwo->y = myNearLeftY;
                        gridEndTwo->z = nearLeftZKept;
                        gridEndTwo->rhw = ownThirdW;
                        gridEndTwo->colour = -0x808081;
                    }
                    if (cellRow >= firstRow && (cellRow < rowTo && (theColumn >= cur_first_column && theColumn < lastColumn))) {
                        if (!(subTestFlags & 0x20)) {
                            if (ReserveSpritePrimitives(2, seaGroundList)) {
                                ownGridGroundOne = seaGroundList->currentVertices;
                                *(int *)&ownGridGroundOne->x = *(int *)&first_x_val;
                                *(int *)&ownGridGroundOne->y = *(int *)&theFarLeftY;
                                ownGridGroundOne->z = *(int *)&ownFirstZ;
                                ownGridGroundOne->rhw = *(int *)&firstW;
                                ownGridGroundOne->colour = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 12);
                                ownGridGroundTwo = seaGroundList->currentVertices + 1;
                                *(int *)&ownGridGroundTwo->x = ownSecondX;
                                *(int *)&ownGridGroundTwo->y = farRightY;
                                ownGridGroundTwo->z = secondZUsed;
                                ownGridGroundTwo->rhw = secondW;
                                ownGridGroundTwo->colour = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12);
                                gridGroundThreeKept = seaGroundList->currentVertices + 2;
                                *(int *)&gridGroundThreeKept->x = nearLeftXHere;
                                *(int *)&gridGroundThreeKept->y = myNearLeftY;
                                gridGroundThreeKept->z = nearLeftZKept;
                                gridGroundThreeKept->rhw = ownThirdW;
                                gridGroundThreeKept->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12);
                                oneInsideGroundFour = seaGroundList->currentVertices + 3;
                                *(int *)&oneInsideGroundFour->x = nearLeftXHere;
                                *(int *)&oneInsideGroundFour->y = myNearLeftY;
                                oneInsideGroundFour->z = nearLeftZKept;
                                oneInsideGroundFour->rhw = ownThirdW;
                                oneInsideGroundFour->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12);
                                insideGroundFive = seaGroundList->currentVertices + 4;
                                *(int *)&insideGroundFive->x = ownSecondX;
                                *(int *)&insideGroundFive->y = farRightY;
                                insideGroundFive->z = secondZUsed;
                                insideGroundFive->rhw = secondW;
                                insideGroundFive->colour = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12);
                                ownGridGroundSix = seaGroundList->currentVertices + 5;
                                *(int *)&ownGridGroundSix->x = nearRightX;
                                *(int *)&ownGridGroundSix->y = fourthY;
                                ownGridGroundSix->z = fourthZ;
                                ownGridGroundSix->rhw = curFourthW;
                                ownGridGroundSix->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 12);
                            }
                        } else {
                            if (ReserveSpritePrimitives(2, seaFlatList)) {
                                gridFlatOnePointer = seaFlatList->currentVertices;
                                *(int *)&gridFlatOnePointer->x = *(int *)&first_x_val;
                                *(int *)&gridFlatOnePointer->y = *(int *)&theFarLeftY;
                                gridFlatOnePointer->z = *(int *)&ownFirstZ;
                                gridFlatOnePointer->rhw = *(int *)&firstW;
                                gridFlatOnePointer->colour = flatColourHere;
                                gridFlatTwoHere = seaFlatList->currentVertices + 1;
                                *(int *)&gridFlatTwoHere->x = ownSecondX;
                                *(int *)&gridFlatTwoHere->y = farRightY;
                                gridFlatTwoHere->z = secondZUsed;
                                gridFlatTwoHere->rhw = secondW;
                                gridFlatTwoHere->colour = flatColourHere;
                                curInsideFlatThree = seaFlatList->currentVertices + 2;
                                *(int *)&curInsideFlatThree->x = nearLeftXHere;
                                *(int *)&curInsideFlatThree->y = myNearLeftY;
                                curInsideFlatThree->z = nearLeftZKept;
                                curInsideFlatThree->rhw = ownThirdW;
                                curInsideFlatThree->colour = flatColourHere;
                                thisGridFlatFour = seaFlatList->currentVertices + 3;
                                *(int *)&thisGridFlatFour->x = nearLeftXHere;
                                *(int *)&thisGridFlatFour->y = myNearLeftY;
                                thisGridFlatFour->z = nearLeftZKept;
                                thisGridFlatFour->rhw = ownThirdW;
                                thisGridFlatFour->colour = flatColourHere;
                                curGridFlatFive = seaFlatList->currentVertices + 4;
                                *(int *)&curGridFlatFive->x = ownSecondX;
                                *(int *)&curGridFlatFive->y = farRightY;
                                curGridFlatFive->z = secondZUsed;
                                curGridFlatFive->rhw = secondW;
                                curGridFlatFive->colour = flatColourHere;
                                gridFlatSixNow = seaFlatList->currentVertices + 5;
                                *(int *)&gridFlatSixNow->x = nearRightX;
                                *(int *)&gridFlatSixNow->y = fourthY;
                                gridFlatSixNow->z = fourthZ;
                                gridFlatSixNow->rhw = curFourthW;
                                gridFlatSixNow->colour = flatColourHere;
                            }
                        }
                    }
                } else if (behindCountValue < 4 || state->driverKind == 1) {
                    if (ReserveSpriteLines(2, subLineList)) {
                        cut_grid_edge_one_ptr = subLineList->currentVertices;
                        *(int *)&cut_grid_edge_one_ptr->x = *(int *)&first_x_val;
                        *(int *)&cut_grid_edge_one_ptr->y = *(int *)&theFarLeftY;
                        cut_grid_edge_one_ptr->z = *(int *)&ownFirstZ;
                        cut_grid_edge_one_ptr->rhw = *(int *)&firstW;
                        cut_grid_edge_one_ptr->colour = -0x808081;
                        cutGridEdgeTwoNow = subLineList->currentVertices + 1;
                        *(int *)&cutGridEdgeTwoNow->x = ownSecondX;
                        *(int *)&cutGridEdgeTwoNow->y = farRightY;
                        cutGridEdgeTwoNow->z = secondZUsed;
                        cutGridEdgeTwoNow->rhw = secondW;
                        cutGridEdgeTwoNow->colour = -0x808081;
                        thisCutGridEdgeThree = subLineList->currentVertices + 2;
                        *(int *)&thisCutGridEdgeThree->x = ownSecondX;
                        *(int *)&thisCutGridEdgeThree->y = farRightY;
                        thisCutGridEdgeThree->z = secondZUsed;
                        thisCutGridEdgeThree->rhw = secondW;
                        thisCutGridEdgeThree->colour = -0x808081;
                        cutLineFourKept = subLineList->currentVertices + 3;
                        *(int *)&cutLineFourKept->x = nearRightX;
                        *(int *)&cutLineFourKept->y = fourthY;
                        cutLineFourKept->z = fourthZ;
                        cutLineFourKept->rhw = curFourthW;
                        cutLineFourKept->colour = -0x808081;
                    }
                    if (!theColumn && ReserveSpriteLines(1, subLineList)) {
                        cutSideLineOneCur = subLineList->currentVertices;
                        *(int *)&cutSideLineOneCur->x = nearLeftXHere;
                        *(int *)&cutSideLineOneCur->y = myNearLeftY;
                        cutSideLineOneCur->z = nearLeftZKept;
                        cutSideLineOneCur->rhw = ownThirdW;
                        cutSideLineOneCur->colour = -0x808081;
                        cutSideLineTwo = subLineList->currentVertices + 1;
                        *(int *)&cutSideLineTwo->x = *(int *)&first_x_val;
                        *(int *)&cutSideLineTwo->y = *(int *)&theFarLeftY;
                        cutSideLineTwo->z = *(int *)&ownFirstZ;
                        cutSideLineTwo->rhw = *(int *)&firstW;
                        cutSideLineTwo->colour = -0x808081;
                    }
                    if (cellRow == 62 && ReserveSpriteLines(1, subLineList)) {
                        cutGridEndOneRef = subLineList->currentVertices;
                        *(int *)&cutGridEndOneRef->x = nearRightX;
                        *(int *)&cutGridEndOneRef->y = fourthY;
                        cutGridEndOneRef->z = fourthZ;
                        cutGridEndOneRef->rhw = curFourthW;
                        cutGridEndOneRef->colour = -0x808081;
                        cutGridEndTwoHeld = subLineList->currentVertices + 1;
                        *(int *)&cutGridEndTwoHeld->x = nearLeftXHere;
                        *(int *)&cutGridEndTwoHeld->y = myNearLeftY;
                        cutGridEndTwoHeld->z = nearLeftZKept;
                        cutGridEndTwoHeld->rhw = ownThirdW;
                        cutGridEndTwoHeld->colour = -0x808081;
                    }
                    if (cellRow >= firstRow && (cellRow < rowTo && (theColumn >= cur_first_column && theColumn < lastColumn))) {
                        if (!(subTestFlags & 0x20)) {
                            if (ReserveSpritePrimitives(2, seaGroundCutList)) {
                                insideCutOne = seaGroundCutList->currentVertices;
                                *(int *)&insideCutOne->x = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16);
                                *(int *)&insideCutOne->y = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 4);
                                insideCutOne->z = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 8);
                                insideCutOne->colour = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 12);
                                cutGridGroundTwo = seaGroundCutList->currentVertices + 1;
                                *(int *)&cutGridGroundTwo->x = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16);
                                *(int *)&cutGridGroundTwo->y = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 4);
                                cutGridGroundTwo->z = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 8);
                                cutGridGroundTwo->colour = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12);
                                thisCutGridGroundThree = seaGroundCutList->currentVertices + 2;
                                *(int *)&thisCutGridGroundThree->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16);
                                *(int *)&thisCutGridGroundThree->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 4);
                                thisCutGridGroundThree->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 8);
                                thisCutGridGroundThree->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12);
                                cut_grid_ground_four_local = seaGroundCutList->currentVertices + 3;
                                *(int *)&cut_grid_ground_four_local->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16);
                                *(int *)&cut_grid_ground_four_local->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 4);
                                cut_grid_ground_four_local->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 8);
                                cut_grid_ground_four_local->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12);
                                cutGridGroundFiveNow = seaGroundCutList->currentVertices + 4;
                                *(int *)&cutGridGroundFiveNow->x = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16);
                                *(int *)&cutGridGroundFiveNow->y = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 4);
                                cutGridGroundFiveNow->z = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 8);
                                cutGridGroundFiveNow->colour = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12);
                                cutGridGroundSix = seaGroundCutList->currentVertices + 5;
                                *(int *)&cutGridGroundSix->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16);
                                *(int *)&cutGridGroundSix->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 4);
                                cutGridGroundSix->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 8);
                                cutGridGroundSix->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 12);
                            }
                        } else {
                            if (ReserveSpritePrimitives(2, seaFlatCutList)) {
                                cutGridFlatOne = seaFlatCutList->currentVertices;
                                *(int *)&cutGridFlatOne->x = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16);
                                *(int *)&cutGridFlatOne->y = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 4);
                                cutGridFlatOne->z = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 8);
                                cutGridFlatOne->colour = flatColourHere;
                                cutGridFlatTwo = seaFlatCutList->currentVertices + 1;
                                *(int *)&cutGridFlatTwo->x = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16);
                                *(int *)&cutGridFlatTwo->y = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 4);
                                cutGridFlatTwo->z = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 8);
                                cutGridFlatTwo->colour = flatColourHere;
                                myInsideFlatCutThree = seaFlatCutList->currentVertices + 2;
                                *(int *)&myInsideFlatCutThree->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16);
                                *(int *)&myInsideFlatCutThree->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 4);
                                myInsideFlatCutThree->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 8);
                                myInsideFlatCutThree->colour = flatColourHere;
                                curCutGridFlatFour = seaFlatCutList->currentVertices + 3;
                                *(int *)&curCutGridFlatFour->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16);
                                *(int *)&curCutGridFlatFour->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 4);
                                curCutGridFlatFour->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 8);
                                curCutGridFlatFour->colour = flatColourHere;
                                thisCutGridFlatFive = seaFlatCutList->currentVertices + 4;
                                *(int *)&thisCutGridFlatFive->x = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16);
                                *(int *)&thisCutGridFlatFive->y = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 4);
                                thisCutGridFlatFive->z = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 8);
                                thisCutGridFlatFive->colour = flatColourHere;
                                cutGridFlatSix = seaFlatCutList->currentVertices + 5;
                                *(int *)&cutGridFlatSix->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16);
                                *(int *)&cutGridFlatSix->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 4);
                                cutGridFlatSix->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 8);
                                cutGridFlatSix->colour = flatColourHere;
                            }
                        }
                    }
                }
            }
        }
    } else if (!(subTestFlags & 0x20)) {
        for (cellRow = firstRow; cellRow < rowTo; cellRow++) {
            for (theColumn = cur_first_column; theColumn < lastColumn; theColumn++) {
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + cellRow * 0x400 + theColumn * 16, (int)&first_x_val);
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + cellRow * 0x400 + (theColumn + 1) * 16, (int)&ownSecondX);
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + (cellRow + 1) * 0x400 + theColumn * 16, (int)&nearLeftXHere);
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + (cellRow + 1) * 0x400 + (theColumn + 1) * 16, (int)&nearRightX);
                behindCountValue = 0;
                if (state->driverKind != 1) {
                    for (ownGroundPoint = 0; ownGroundPoint < 4; ownGroundPoint++) {
                        if (*(float *)((char *)&firstW + ownGroundPoint * 16) < 1.0f) {
                            behindCountValue++;
                        } else {
                            thisPerDepth = 1.0f / *(float *)((char *)&firstW + ownGroundPoint * 16);
                            *(float *)((char *)&first_x_val + ownGroundPoint * 16) *= thisPerDepth;
                            *(float *)((char *)&theFarLeftY + ownGroundPoint * 16) *= thisPerDepth;
                            *(float *)((char *)&ownFirstZ + ownGroundPoint * 16) *= thisPerDepth;
                        }
                    }
                }
                if (!behindCountValue && state->driverKind != 1) {
                    if (ReserveSpritePrimitives(2, seaGroundList)) {
                        groundOneNow = seaGroundList->currentVertices;
                        *(int *)&groundOneNow->x = *(int *)&first_x_val;
                        *(int *)&groundOneNow->y = *(int *)&theFarLeftY;
                        groundOneNow->z = *(int *)&ownFirstZ;
                        groundOneNow->rhw = *(int *)&firstW;
                        groundOneNow->colour = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 12);
                        curGroundTwo = seaGroundList->currentVertices + 1;
                        *(int *)&curGroundTwo->x = ownSecondX;
                        *(int *)&curGroundTwo->y = farRightY;
                        curGroundTwo->z = secondZUsed;
                        curGroundTwo->rhw = secondW;
                        curGroundTwo->colour = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12);
                        groundCornerThreeUsed = seaGroundList->currentVertices + 2;
                        *(int *)&groundCornerThreeUsed->x = nearLeftXHere;
                        *(int *)&groundCornerThreeUsed->y = myNearLeftY;
                        groundCornerThreeUsed->z = nearLeftZKept;
                        groundCornerThreeUsed->rhw = ownThirdW;
                        groundCornerThreeUsed->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12);
                        oneGroundFour = seaGroundList->currentVertices + 3;
                        *(int *)&oneGroundFour->x = nearLeftXHere;
                        *(int *)&oneGroundFour->y = myNearLeftY;
                        oneGroundFour->z = nearLeftZKept;
                        oneGroundFour->rhw = ownThirdW;
                        oneGroundFour->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12);
                        groundCornerFiveUsed = seaGroundList->currentVertices + 4;
                        *(int *)&groundCornerFiveUsed->x = ownSecondX;
                        *(int *)&groundCornerFiveUsed->y = farRightY;
                        groundCornerFiveUsed->z = secondZUsed;
                        groundCornerFiveUsed->rhw = secondW;
                        groundCornerFiveUsed->colour = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12);
                        curGroundSix = seaGroundList->currentVertices + 5;
                        *(int *)&curGroundSix->x = nearRightX;
                        *(int *)&curGroundSix->y = fourthY;
                        curGroundSix->z = fourthZ;
                        curGroundSix->rhw = curFourthW;
                        curGroundSix->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 12);
                    }
                } else {
                    if ((behindCountValue < 4 || state->driverKind == 1) && ReserveSpritePrimitives(2, seaGroundCutList)) {
                        thisGroundCutOne = seaGroundCutList->currentVertices;
                        *(int *)&thisGroundCutOne->x = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16);
                        *(int *)&thisGroundCutOne->y = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 4);
                        thisGroundCutOne->z = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 8);
                        thisGroundCutOne->colour = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 12);
                        thisGroundCutTwo = seaGroundCutList->currentVertices + 1;
                        *(int *)&thisGroundCutTwo->x = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16);
                        *(int *)&thisGroundCutTwo->y = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 4);
                        thisGroundCutTwo->z = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 8);
                        thisGroundCutTwo->colour = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12);
                        groundCutThree = seaGroundCutList->currentVertices + 2;
                        *(int *)&groundCutThree->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16);
                        *(int *)&groundCutThree->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 4);
                        groundCutThree->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 8);
                        groundCutThree->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12);
                        groundCutCornerFour = seaGroundCutList->currentVertices + 3;
                        *(int *)&groundCutCornerFour->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16);
                        *(int *)&groundCutCornerFour->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 4);
                        groundCutCornerFour->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 8);
                        groundCutCornerFour->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12);
                        thisGroundCutFive = seaGroundCutList->currentVertices + 4;
                        *(int *)&thisGroundCutFive->x = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16);
                        *(int *)&thisGroundCutFive->y = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 4);
                        thisGroundCutFive->z = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 8);
                        thisGroundCutFive->colour = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12);
                        groundCutSixHeld = seaGroundCutList->currentVertices + 5;
                        *(int *)&groundCutSixHeld->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16);
                        *(int *)&groundCutSixHeld->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 4);
                        groundCutSixHeld->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 8);
                        groundCutSixHeld->colour = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 12);
                    }
                }
            }
        }
    } else {
        for (cellRow = firstRow; cellRow < rowTo; cellRow++) {
            for (theColumn = cur_first_column; theColumn < lastColumn; theColumn++) {
                flatColourHere = -0x1000000;
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + cellRow * 0x400 + theColumn * 16, (int)&first_x_val);
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + cellRow * 0x400 + (theColumn + 1) * 16, (int)&ownSecondX);
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + (cellRow + 1) * 0x400 + theColumn * 16, (int)&nearLeftXHere);
                TransformPointToClip((int)fullMatrixSpace, (int)&seaPoints[0].firstX + (cellRow + 1) * 0x400 + (theColumn + 1) * 16, (int)&nearRightX);
                flatColourHere += (u32)*(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 12) >> 2;
                flatColourHere += (u32)*(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 12) >> 2;
                flatColourHere += (u32)*(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 12) >> 2;
                flatColourHere += (u32)*(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 12) >> 2;
                behindCountValue = 0;
                if (state->driverKind != 1) {
                    for (flatPointVal = 0; flatPointVal < 4; flatPointVal++) {
                        if (*(float *)((char *)&firstW + flatPointVal * 16) < 1.0f) {
                            behindCountValue++;
                        } else {
                            thisPerDepth = 1.0f / *(float *)((char *)&firstW + flatPointVal * 16);
                            *(float *)((char *)&first_x_val + flatPointVal * 16) *= thisPerDepth;
                            *(float *)((char *)&theFarLeftY + flatPointVal * 16) *= thisPerDepth;
                            *(float *)((char *)&ownFirstZ + flatPointVal * 16) *= thisPerDepth;
                        }
                    }
                }
                if (!behindCountValue && state->driverKind != 1) {
                    if (ReserveSpritePrimitives(2, seaFlatList)) {
                        thisFlatOne = seaFlatList->currentVertices;
                        *(int *)&thisFlatOne->x = *(int *)&first_x_val;
                        *(int *)&thisFlatOne->y = *(int *)&theFarLeftY;
                        thisFlatOne->z = *(int *)&ownFirstZ;
                        thisFlatOne->rhw = *(int *)&firstW;
                        thisFlatOne->colour = flatColourHere;
                        flat_two_local = seaFlatList->currentVertices + 1;
                        *(int *)&flat_two_local->x = ownSecondX;
                        *(int *)&flat_two_local->y = farRightY;
                        flat_two_local->z = secondZUsed;
                        flat_two_local->rhw = secondW;
                        flat_two_local->colour = flatColourHere;
                        flatThree = seaFlatList->currentVertices + 2;
                        *(int *)&flatThree->x = nearLeftXHere;
                        *(int *)&flatThree->y = myNearLeftY;
                        flatThree->z = nearLeftZKept;
                        flatThree->rhw = ownThirdW;
                        flatThree->colour = flatColourHere;
                        flatCornerFourUsed = seaFlatList->currentVertices + 3;
                        *(int *)&flatCornerFourUsed->x = nearLeftXHere;
                        *(int *)&flatCornerFourUsed->y = myNearLeftY;
                        flatCornerFourUsed->z = nearLeftZKept;
                        flatCornerFourUsed->rhw = ownThirdW;
                        flatCornerFourUsed->colour = flatColourHere;
                        flatFiveHere = seaFlatList->currentVertices + 4;
                        *(int *)&flatFiveHere->x = ownSecondX;
                        *(int *)&flatFiveHere->y = farRightY;
                        flatFiveHere->z = secondZUsed;
                        flatFiveHere->rhw = secondW;
                        flatFiveHere->colour = flatColourHere;
                        thisFlatSix = seaFlatList->currentVertices + 5;
                        *(int *)&thisFlatSix->x = nearRightX;
                        *(int *)&thisFlatSix->y = fourthY;
                        thisFlatSix->z = fourthZ;
                        thisFlatSix->rhw = curFourthW;
                        thisFlatSix->colour = flatColourHere;
                    }
                } else {
                    if ((behindCountValue < 4 || state->driverKind == 1) && ReserveSpritePrimitives(2, seaFlatCutList)) {
                        flatCutOne = seaFlatCutList->currentVertices;
                        *(int *)&flatCutOne->x = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16);
                        *(int *)&flatCutOne->y = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 4);
                        flatCutOne->z = *(int *)((char *)seaPoints + cellRow * 1024 + theColumn * 16 + 8);
                        flatCutOne->colour = flatColourHere;
                        flatCutTwoAt = seaFlatCutList->currentVertices + 1;
                        *(int *)&flatCutTwoAt->x = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16);
                        *(int *)&flatCutTwoAt->y = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 4);
                        flatCutTwoAt->z = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 8);
                        flatCutTwoAt->colour = flatColourHere;
                        flatCutThreeHeld = seaFlatCutList->currentVertices + 2;
                        *(int *)&flatCutThreeHeld->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16);
                        *(int *)&flatCutThreeHeld->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 4);
                        flatCutThreeHeld->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 8);
                        flatCutThreeHeld->colour = flatColourHere;
                        flatCutFourNow = seaFlatCutList->currentVertices + 3;
                        *(int *)&flatCutFourNow->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16);
                        *(int *)&flatCutFourNow->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 4);
                        flatCutFourNow->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + theColumn * 16 + 8);
                        flatCutFourNow->colour = flatColourHere;
                        flatCutFive = seaFlatCutList->currentVertices + 4;
                        *(int *)&flatCutFive->x = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16);
                        *(int *)&flatCutFive->y = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 4);
                        flatCutFive->z = *(int *)((char *)seaPoints + cellRow * 1024 + (theColumn + 1) * 16 + 8);
                        flatCutFive->colour = flatColourHere;
                        flatCutCornerSixCur = seaFlatCutList->currentVertices + 5;
                        *(int *)&flatCutCornerSixCur->x = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16);
                        *(int *)&flatCutCornerSixCur->y = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 4);
                        flatCutCornerSixCur->z = *(int *)((char *)seaPoints + (cellRow + 1) * 1024 + (theColumn + 1) * 16 + 8);
                        flatCutCornerSixCur->colour = flatColourHere;
                    }
                }
            }
        }
    }
    return 0;
}

/* WHAT IT DOES: Sends the ground of the sea to the screen.
 * HOW: Draws the list of finished triangles and the one that is still to be cut, in the kind
 *      the test flag asks for: colours that run from point to point, or one colour for each
 *      square.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00798C95 ff7 FlushSeaGround */
void FlushSeaGround(GraphicsState *graphics)
{
    StartDrawPass(0, graphics);
    if (!(subTestFlags & 0x20)) {
        DrawSpriteBlocks(seaGroundList, graphics);
        DrawSpriteBlocks(seaGroundCutList, graphics);
    } else {
        DrawSpriteBlocks(seaFlatList, graphics);
        DrawSpriteBlocks(seaFlatCutList, graphics);
    }
}

/* WHAT IT DOES: Builds the ground of the sea from a stage's map.
 * HOW: The map holds a digit for each of its 64 by 64 cells. The digit gives the depth, in
 *      steps of 64 from 511 on, and two bytes of the colour, which gets darker with the depth;
 *      the place follows from the row and the column, 64 units to a cell.
 * Entry: the map.
 * Exit: nothing; the points of the ground are set. */
/* @implements 0x00798D01 ff7 BuildSeaGround */
void BuildSeaGround(s8 *seaMap)
{
    int column;
    int row;
    u8 curDigit;

    for (row = 0; row < 64; row++) {
        for (column = 0; column < 64; column++) {
            *(int *)((char *)seaPoints + row * 1024 + column * 16 + 12) = -0xff7f40;
            *(float *)((char *)seaPoints + row * 1024 + column * 16) = (float)((column - 32) * 64 + 32);
            curDigit = seaMap[row * 64 + column] - 48;
            *(float *)((char *)seaPoints + row * 1024 + column * 16 + 4) = (float)((curDigit * 64 << 12) + 0x1ff000 >> 12);
            *(float *)((char *)seaPoints + row * 1024 + column * 16 + 8) = (float)((64 - (row + 32)) * 64 - 32);
            *(u8 *)((char *)seaPoints + row * 1024 + column * 16 + 12) = 192 - curDigit * 21;
            *(u8 *)((char *)seaPoints + row * 1024 + column * 16 + 13) = 128 - curDigit * 16;
        }
    }
}
