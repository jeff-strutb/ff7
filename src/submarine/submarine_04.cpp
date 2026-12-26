#include "game.h"

/* WHAT IT DOES: Makes a list of the places of the mines, so that drawing them does not have to
 *      look through the whole map.
 * HOW: Looks through the 4096 cells; each one with a mine gives the middle of the mine and the
 *      number of the cell. It stops after one more than the number asked for.
 * Entry: the number of mines.
 * Exit: nothing; the list is filled. */
/* @implements 0x00790700 ff7 ListSubMines */
void ListSubMines(int mineCount)
{
    SeaCell *here;
    int mine;
    int theCell;

    theCell = 0;
    mine = 0;
    do {
        here = &seaCells[theCell];
        if (here->flags & 0x2000 && (subMinePlaces[mine].x = theCell % 64 * 64 - 0x7e0, subMinePlaces[mine].y = here->mineDepth - 32, subMinePlaces[mine].z = 0x800 - theCell / 64 * 64 - 32, subMinePlaces[mine].cell = theCell, (++mine) > mineCount)) {
            return;
        }
        theCell++;
    } while (theCell < 0x1000);
}

struct SubCorner {
    float x, y, z;
};

/* One point of the ground, and one row of them. */
struct SubGridPoint {
    /* 0x00 */ SubCorner pos;
    /* 0x0C */ u8 color[4];
};
typedef SubGridPoint SubGridRow[64];

struct SubScreenPoint {
    float x, y, z, w;
};

/* WHAT IT DOES: Draws the mines that the ring of the sonar passes, and four walls below each
 *      such mine down to the bottom.
 * HOW: The ring's radius grows with every frame until it is out of range. Each mine is eight
 *      triangles between six points. Those whose distance lies in the ring are projected and
 *      added to the triangle list. The mine gets four walls of four corners each, two at depth
 *      1023, the bottom, and two at the lower edge of the mine's own cell; on the rim of the
 *      map, where the next cell is missing, the corners are worked out instead. The walls are
 *      added only if all 16 corners lie in front of the camera and the extra view is off. They
 *      fade with the ring's age.
 * Entry: nothing.
 * Exit: nothing; the ring's radius and age are changed. */
/* @implements 0x007907CE ff7 DrawSubMines */
void DrawSubMines(void)
{
    ScreenVertex *myWallFourCornerSix;
    ScreenVertex *sideFourVertexFiveRef;
    ScreenVertex *wallFourCornerFour;
    ScreenVertex *theWallFourCornerThree;
    ScreenVertex *sideFourVertexTwo;
    ScreenVertex *sideFourVertexOne;
    ScreenVertex *wallThreeCornerSixPtr;
    ScreenVertex *sideThreeVertexFive;
    ScreenVertex *curWallThreeCornerFour;
    ScreenVertex *curWallThreeCornerThree;
    ScreenVertex *sideThreeVertexTwo;
    ScreenVertex *sideThreeVertexOne;
    ScreenVertex *wallTwoCornerSix;
    ScreenVertex *sideTwoVertexFive;
    ScreenVertex *sideTwoVertexFourNow;
    ScreenVertex *wallTwoCornerThreeKept;
    ScreenVertex *wallTwoCornerTwo;
    ScreenVertex *wallTwoCornerOne;
    ScreenVertex *wallOneCornerSix;
    ScreenVertex *wallOneCornerFiveKept;
    ScreenVertex *wallOneCornerFourNow;
    ScreenVertex *myWallOneCornerThree;
    ScreenVertex *wallOneCornerTwo;
    ScreenVertex *wallOneCornerOnePtr;
    float inverseWNow;
    int thisIsBehind;
    int wallCornerNow;
    float curTopDepth;
    int sideUsed;
    int myCellRow;
    int column;
    ScreenVertex *thisThirdCorner;
    float perDepthThree;
    ScreenVertex *vertexTwo;
    float thisPerDepthTwo;
    ScreenVertex *vertexOne;
    float onePerDepthOne;
    int behindRing;
    int gapZNow;
    int oneGapY;
    int offset_x_cur;
    int squareZWord;
    int leadBitsValue;
    int ownDistance;
    SeaCell *oneCell;
    int newRadius;
    int screenMatrixSpace[16];
    SubScreenPoint screenPosRoom[4][4];
    int thisCentreZ;
    int oneMineY;
    int ownMineX;
    u32 face;
    u32 mineNow;
    int thisCorner;
    int color_local[4][4];
    SubCorner thisCorners[4][4];
    s16 mineXYKept[2];
    s16 placeRestHeld[2];
    int baseColour;
    float pointThreeX;
    float oneThirdY;
    float thirdZNow;
    int wallsDue;
    GraphicsState *graphicsHere;
    int viewMatrixRoom[16];
    float secondX;
    float curSecondY;
    float pointTwoZ;
    float curThirdClipX;
    float theThirdClipY;
    float clipThreeZVar;
    float thirdClipWWord;
    ModelDrawWork *work;
    float firstXWord;
    float pointOneYCur;
    float firstZWord;
    float clipTwoXWord;
    float clipTwoY;
    float curSecondClipZ;
    float theSecondClipW;
    float clipOneX;
    float ownFirstClipY;
    float curFirstClipZ;
    float theFirstClipW;
    u8 colourHere[4];

    graphicsHere = GetGraphicsState();
    wallsDue = 0;
    work = (ModelDrawWork *)GetScratchpad(0);
    work->itemCount = subMineCount;
    work->faceIndex = (int)&subMinePlaces[0].x;
    work->lastDepth = (int)subMinePoints;
    work->faceList = (int *)subMineFaces;
    work->bandCount = playerSubX >> 12;
    work->bandColour = playerSubY >> 12;
    work->viewerZ = playerSubZ >> 12;
    PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)viewMatrixRoom);
    MakePointToScreenMatrix((int)viewMatrixRoom, (int)screenMatrixSpace);
    work->ringWidth = sonarRingWidth;
    work->ringRange = sonarRange;
    work->ringRadius = 1;
    if (sonarRingActive) {
        newRadius = sonarRingRadius + sonarRingStep;
        if (newRadius > work->ringRange + work->ringWidth) {
            newRadius = 1;
            sonarRingActive = 0;
        }
        sonarRingRadius = newRadius;
        work->ringRadius = sonarRingRadius;
    }
    if (subExtraView) {
        colourHere[3] = 127;
    } else {
        colourHere[3] = 255 - sonarRingAge * 4;
    }
    for (mineNow = 0; mineNow < work->itemCount; mineNow++) {
        for (face = 0; face < 8; face++) {
            thisCorner = work->faceList[face];
            *(Block8 *)mineXYKept = ((Block8 *)work->faceIndex)[mineNow];
            baseColour = subMineColours[face];
            ownMineX = mineXYKept[0];
            oneMineY = mineXYKept[1];
            thisCentreZ = placeRestHeld[0];
            oneCell = &seaCells[placeRestHeld[1]];
            if (!(oneCell->flags & 0x2000)) {
                continue;
            }
            if (oneCell->flags & 0x8000) {
                continue;
            }
            work->viewerDistance = 0;
            offset_x_cur = ownMineX - work->bandCount;
            oneGapY = oneMineY - work->bandColour;
            gapZNow = thisCentreZ - work->viewerZ;
            ownDistance = offset_x_cur * offset_x_cur;
            leadBitsValue = oneGapY * oneGapY;
            squareZWord = gapZNow * gapZNow;
            ownDistance += leadBitsValue + squareZWord;
            leadBitsValue = CountLeadingSignBits(ownDistance);
            leadBitsValue = (leadBitsValue >> 1) * 2;
            squareZWord = (31 - leadBitsValue) / 2;
            if (leadBitsValue == 32) {
                ownDistance = 0;
            }
            if (leadBitsValue < 24) {
                ownDistance >>= 24 - leadBitsValue;
            } else {
                ownDistance <<= leadBitsValue - 24;
            }
            ownDistance = seaRootTable[ownDistance] << squareZWord >> 12;
            work->viewerDistance = ownDistance;
            if (ownDistance >= work->ringRange) {
                continue;
            }
            behindRing = work->ringRadius - ownDistance;
            if (behindRing < 0) {
                continue;
            }
            if (behindRing > work->ringWidth) {
                continue;
            }
            colourHere[2] = baseColour << 24 >> 24;
            colourHere[1] = baseColour << 16 >> 24;
            colourHere[0] = baseColour * 256 >> 24;
            firstXWord = (float)(((SubMinePoint *)work->lastDepth)[thisCorner << 24 >> 24].x + ownMineX);
            pointOneYCur = (float)(((SubMinePoint *)work->lastDepth)[thisCorner << 24 >> 24].y + oneMineY);
            firstZWord = (float)(((SubMinePoint *)work->lastDepth)[thisCorner << 24 >> 24].z + thisCentreZ);
            secondX = (float)(((SubMinePoint *)work->lastDepth)[thisCorner << 16 >> 24].x + ownMineX);
            curSecondY = (float)(((SubMinePoint *)work->lastDepth)[thisCorner << 16 >> 24].y + oneMineY);
            pointTwoZ = (float)(((SubMinePoint *)work->lastDepth)[thisCorner << 16 >> 24].z + thisCentreZ);
            pointThreeX = (float)(((SubMinePoint *)work->lastDepth)[thisCorner * 256 >> 24].x + ownMineX);
            oneThirdY = (float)(((SubMinePoint *)work->lastDepth)[thisCorner * 256 >> 24].y + oneMineY);
            thirdZNow = (float)(((SubMinePoint *)work->lastDepth)[thisCorner * 256 >> 24].z + thisCentreZ);
            TransformPointToClip((int)screenMatrixSpace, (int)&firstXWord, (int)&clipOneX);
            if (theFirstClipW > 0.0) {
                TransformPointToClip((int)screenMatrixSpace, (int)&secondX, (int)&clipTwoXWord);
                if (theSecondClipW > 0.0) {
                    TransformPointToClip((int)screenMatrixSpace, (int)&pointThreeX, (int)&curThirdClipX);
                    if (thirdClipWWord > 0.0 && ReserveSpritePrimitives(1, mineList)) {
                        onePerDepthOne = 1.0f / theFirstClipW;
                        vertexOne = mineList->currentVertices;
                        vertexOne->x = clipOneX * onePerDepthOne;
                        vertexOne->y = ownFirstClipY * onePerDepthOne;
                        *(float *)&vertexOne->z = curFirstClipZ * onePerDepthOne;
                        vertexOne->rhw = *(int *)&onePerDepthOne;
                        vertexOne->colour = *(int *)colourHere;
                        thisPerDepthTwo = 1.0f / theSecondClipW;
                        vertexTwo = mineList->currentVertices + 1;
                        vertexTwo->x = clipTwoXWord * thisPerDepthTwo;
                        vertexTwo->y = clipTwoY * thisPerDepthTwo;
                        *(float *)&vertexTwo->z = curSecondClipZ * thisPerDepthTwo;
                        vertexTwo->rhw = *(int *)&thisPerDepthTwo;
                        vertexTwo->colour = *(int *)colourHere;
                        perDepthThree = 1.0f / thirdClipWWord;
                        thisThirdCorner = mineList->currentVertices + 2;
                        thisThirdCorner->x = curThirdClipX * perDepthThree;
                        thisThirdCorner->y = theThirdClipY * perDepthThree;
                        *(float *)&thisThirdCorner->z = clipThreeZVar * perDepthThree;
                        thisThirdCorner->rhw = *(int *)&perDepthThree;
                        thisThirdCorner->colour = *(int *)colourHere;
                        wallsDue = 1;
                    }
                }
            }
        }
        if (wallsDue) {
            thisIsBehind = 0;
            curTopDepth = (float)((oneMineY >> 6) * 64 + 64);
            column = placeRestHeld[1] % 64;
            myCellRow = (placeRestHeld[1] - column) / 64;
            thisCorners[0][2] = ((SubGridRow *)seaPoints)[myCellRow][column].pos;
            thisCorners[0][0] = thisCorners[0][2];
            thisCorners[0][3] = ((SubGridRow *)seaPoints)[myCellRow + 1][column].pos;
            thisCorners[0][1] = thisCorners[0][3];
            thisCorners[0][1].y = 1023.0f;
            thisCorners[0][0].y = thisCorners[0][1].y;
            thisCorners[0][3].y = curTopDepth;
            thisCorners[0][2].y = thisCorners[0][3].y;
            thisCorners[1][2] = ((SubGridRow *)seaPoints)[myCellRow + 1][column].pos;
            thisCorners[1][0] = thisCorners[1][2];
            thisCorners[1][3] = ((SubGridRow *)seaPoints)[myCellRow + 1][column + 1].pos;
            thisCorners[1][1] = thisCorners[1][3];
            thisCorners[1][1].y = 1023.0f;
            thisCorners[1][0].y = thisCorners[1][1].y;
            thisCorners[1][3].y = curTopDepth;
            thisCorners[1][2].y = thisCorners[1][3].y;
            thisCorners[2][2] = ((SubGridRow *)seaPoints)[myCellRow + 1][column + 1].pos;
            thisCorners[2][0] = thisCorners[2][2];
            thisCorners[2][3] = ((SubGridRow *)seaPoints)[myCellRow][column + 1].pos;
            thisCorners[2][1] = thisCorners[2][3];
            thisCorners[2][1].y = 1023.0f;
            thisCorners[2][0].y = thisCorners[2][1].y;
            thisCorners[2][3].y = curTopDepth;
            thisCorners[2][2].y = thisCorners[2][3].y;
            thisCorners[3][2] = ((SubGridRow *)seaPoints)[myCellRow][column + 1].pos;
            thisCorners[3][0] = thisCorners[3][2];
            thisCorners[3][3] = ((SubGridRow *)seaPoints)[myCellRow][column].pos;
            thisCorners[3][1] = thisCorners[3][3];
            thisCorners[3][1].y = 1023.0f;
            thisCorners[3][0].y = thisCorners[3][1].y;
            thisCorners[3][3].y = curTopDepth;
            thisCorners[3][2].y = thisCorners[3][3].y;
            if (column == 63) {
                thisCorners[3][2].x = thisCorners[0][0].x + 64.0f;
                thisCorners[3][0].x = thisCorners[3][2].x;
                thisCorners[1][3].x = thisCorners[3][0].x;
                thisCorners[1][1].x = thisCorners[1][3].x;
                thisCorners[2][3].x = thisCorners[1][1].x;
                thisCorners[2][2].x = thisCorners[2][3].x;
                thisCorners[2][1].x = thisCorners[2][2].x;
                thisCorners[2][0].x = thisCorners[2][1].x;
                thisCorners[2][2].z = thisCorners[0][1].z;
                thisCorners[2][0].z = thisCorners[2][2].z;
                thisCorners[1][3].z = thisCorners[2][0].z;
                thisCorners[1][2].z = thisCorners[1][3].z;
                thisCorners[1][1].z = thisCorners[1][2].z;
                thisCorners[1][0].z = thisCorners[1][1].z;
                thisCorners[2][2].z = thisCorners[0][2].z;
                thisCorners[2][1].z = thisCorners[2][2].z;
                thisCorners[3][3].z = thisCorners[2][1].z;
                thisCorners[3][2].z = thisCorners[3][3].z;
                thisCorners[3][1].z = thisCorners[3][2].z;
                thisCorners[3][0].z = thisCorners[3][1].z;
            }
            if (myCellRow == 63) {
                thisCorners[2][2].z = thisCorners[3][0].z - 64.0f;
                thisCorners[2][0].z = thisCorners[2][2].z;
                thisCorners[0][3].z = thisCorners[2][0].z;
                thisCorners[0][1].z = thisCorners[0][3].z;
                thisCorners[1][3].z = thisCorners[0][1].z;
                thisCorners[1][2].z = thisCorners[1][3].z;
                thisCorners[1][1].z = thisCorners[1][2].z;
                thisCorners[1][0].z = thisCorners[1][1].z;
                thisCorners[1][3].x = thisCorners[3][0].x;
                thisCorners[1][1].x = thisCorners[1][3].x;
                thisCorners[2][3].x = thisCorners[1][1].x;
                thisCorners[2][2].x = thisCorners[2][3].x;
                thisCorners[2][1].x = thisCorners[2][2].x;
                thisCorners[2][0].x = thisCorners[2][1].x;
                thisCorners[1][2].x = thisCorners[3][1].x;
                thisCorners[1][0].x = thisCorners[1][2].x;
                thisCorners[0][3].x = thisCorners[1][0].x;
                thisCorners[0][2].x = thisCorners[0][3].x;
                thisCorners[0][1].x = thisCorners[0][2].x;
                thisCorners[0][0].x = thisCorners[0][1].x;
            }
            for (sideUsed = 0; sideUsed < 4 && !thisIsBehind; sideUsed++) {
                for (wallCornerNow = 0; wallCornerNow < 4 && !thisIsBehind; wallCornerNow++) {
                    thisCorners[sideUsed][wallCornerNow].x -= 32.0f;
                    thisCorners[sideUsed][wallCornerNow].z += 32.0f;
                    TransformPointToClip((int)screenMatrixSpace, (int)&thisCorners[sideUsed][wallCornerNow], (int)&screenPosRoom[sideUsed][wallCornerNow]);
                    if (screenPosRoom[sideUsed][wallCornerNow].w > 0.0) {
                        inverseWNow = 1.0f / screenPosRoom[sideUsed][wallCornerNow].w;
                        screenPosRoom[sideUsed][wallCornerNow].x *= inverseWNow;
                        screenPosRoom[sideUsed][wallCornerNow].y *= inverseWNow;
                        screenPosRoom[sideUsed][wallCornerNow].z *= inverseWNow;
                        if (wallCornerNow >> 1) {
                            if (subExtraView) {
                                color_local[sideUsed][wallCornerNow] = 0x7fff7f7f;
                            } else {
                                color_local[sideUsed][wallCornerNow] = 255 - sonarRingAge * 4 << 24 | 0xff7f7f;
                            }
                        } else {
                            color_local[sideUsed][wallCornerNow] = 0xff7f7f;
                        }
                    } else {
                        thisIsBehind = 1;
                    }
                }
            }
            if (!thisIsBehind && (!subExtraView && ReserveSpritePrimitives(8, mineWallList))) {
                wallOneCornerOnePtr = mineWallList->currentVertices;
                *(int *)&wallOneCornerOnePtr->x = *(int *)&screenPosRoom[0][0].x;
                *(int *)&wallOneCornerOnePtr->y = *(int *)&screenPosRoom[0][0].y;
                wallOneCornerOnePtr->z = *(int *)&screenPosRoom[0][0].z;
                wallOneCornerOnePtr->rhw = *(int *)&screenPosRoom[0][0].w;
                wallOneCornerOnePtr->colour = color_local[0][0];
                wallOneCornerTwo = mineWallList->currentVertices + 1;
                *(int *)&wallOneCornerTwo->x = *(int *)&screenPosRoom[0][1].x;
                *(int *)&wallOneCornerTwo->y = *(int *)&screenPosRoom[0][1].y;
                wallOneCornerTwo->z = *(int *)&screenPosRoom[0][1].z;
                wallOneCornerTwo->rhw = *(int *)&screenPosRoom[0][1].w;
                wallOneCornerTwo->colour = color_local[0][1];
                myWallOneCornerThree = mineWallList->currentVertices + 2;
                *(int *)&myWallOneCornerThree->x = *(int *)&screenPosRoom[0][2].x;
                *(int *)&myWallOneCornerThree->y = *(int *)&screenPosRoom[0][2].y;
                myWallOneCornerThree->z = *(int *)&screenPosRoom[0][2].z;
                myWallOneCornerThree->rhw = *(int *)&screenPosRoom[0][2].w;
                myWallOneCornerThree->colour = color_local[0][2];
                wallOneCornerFourNow = mineWallList->currentVertices + 3;
                *(int *)&wallOneCornerFourNow->x = *(int *)&screenPosRoom[0][2].x;
                *(int *)&wallOneCornerFourNow->y = *(int *)&screenPosRoom[0][2].y;
                wallOneCornerFourNow->z = *(int *)&screenPosRoom[0][2].z;
                wallOneCornerFourNow->rhw = *(int *)&screenPosRoom[0][2].w;
                wallOneCornerFourNow->colour = color_local[0][2];
                wallOneCornerFiveKept = mineWallList->currentVertices + 4;
                *(int *)&wallOneCornerFiveKept->x = *(int *)&screenPosRoom[0][1].x;
                *(int *)&wallOneCornerFiveKept->y = *(int *)&screenPosRoom[0][1].y;
                wallOneCornerFiveKept->z = *(int *)&screenPosRoom[0][1].z;
                wallOneCornerFiveKept->rhw = *(int *)&screenPosRoom[0][1].w;
                wallOneCornerFiveKept->colour = color_local[0][1];
                wallOneCornerSix = mineWallList->currentVertices + 5;
                *(int *)&wallOneCornerSix->x = *(int *)&screenPosRoom[0][3].x;
                *(int *)&wallOneCornerSix->y = *(int *)&screenPosRoom[0][3].y;
                wallOneCornerSix->z = *(int *)&screenPosRoom[0][3].z;
                wallOneCornerSix->rhw = *(int *)&screenPosRoom[0][3].w;
                wallOneCornerSix->colour = color_local[0][3];
                wallTwoCornerOne = mineWallList->currentVertices + 6;
                *(int *)&wallTwoCornerOne->x = *(int *)&screenPosRoom[1][0].x;
                *(int *)&wallTwoCornerOne->y = *(int *)&screenPosRoom[1][0].y;
                wallTwoCornerOne->z = *(int *)&screenPosRoom[1][0].z;
                wallTwoCornerOne->rhw = *(int *)&screenPosRoom[1][0].w;
                wallTwoCornerOne->colour = color_local[1][0];
                wallTwoCornerTwo = mineWallList->currentVertices + 7;
                *(int *)&wallTwoCornerTwo->x = *(int *)&screenPosRoom[1][1].x;
                *(int *)&wallTwoCornerTwo->y = *(int *)&screenPosRoom[1][1].y;
                wallTwoCornerTwo->z = *(int *)&screenPosRoom[1][1].z;
                wallTwoCornerTwo->rhw = *(int *)&screenPosRoom[1][1].w;
                wallTwoCornerTwo->colour = color_local[1][1];
                wallTwoCornerThreeKept = mineWallList->currentVertices + 8;
                *(int *)&wallTwoCornerThreeKept->x = *(int *)&screenPosRoom[1][2].x;
                *(int *)&wallTwoCornerThreeKept->y = *(int *)&screenPosRoom[1][2].y;
                wallTwoCornerThreeKept->z = *(int *)&screenPosRoom[1][2].z;
                wallTwoCornerThreeKept->rhw = *(int *)&screenPosRoom[1][2].w;
                wallTwoCornerThreeKept->colour = color_local[1][2];
                sideTwoVertexFourNow = mineWallList->currentVertices + 9;
                *(int *)&sideTwoVertexFourNow->x = *(int *)&screenPosRoom[1][2].x;
                *(int *)&sideTwoVertexFourNow->y = *(int *)&screenPosRoom[1][2].y;
                sideTwoVertexFourNow->z = *(int *)&screenPosRoom[1][2].z;
                sideTwoVertexFourNow->rhw = *(int *)&screenPosRoom[1][2].w;
                sideTwoVertexFourNow->colour = color_local[1][2];
                sideTwoVertexFive = mineWallList->currentVertices + 10;
                *(int *)&sideTwoVertexFive->x = *(int *)&screenPosRoom[1][1].x;
                *(int *)&sideTwoVertexFive->y = *(int *)&screenPosRoom[1][1].y;
                sideTwoVertexFive->z = *(int *)&screenPosRoom[1][1].z;
                sideTwoVertexFive->rhw = *(int *)&screenPosRoom[1][1].w;
                sideTwoVertexFive->colour = color_local[1][1];
                wallTwoCornerSix = mineWallList->currentVertices + 11;
                *(int *)&wallTwoCornerSix->x = *(int *)&screenPosRoom[1][3].x;
                *(int *)&wallTwoCornerSix->y = *(int *)&screenPosRoom[1][3].y;
                wallTwoCornerSix->z = *(int *)&screenPosRoom[1][3].z;
                wallTwoCornerSix->rhw = *(int *)&screenPosRoom[1][3].w;
                wallTwoCornerSix->colour = color_local[1][3];
                sideThreeVertexOne = mineWallList->currentVertices + 12;
                *(int *)&sideThreeVertexOne->x = *(int *)&screenPosRoom[2][0].x;
                *(int *)&sideThreeVertexOne->y = *(int *)&screenPosRoom[2][0].y;
                sideThreeVertexOne->z = *(int *)&screenPosRoom[2][0].z;
                sideThreeVertexOne->rhw = *(int *)&screenPosRoom[2][0].w;
                sideThreeVertexOne->colour = color_local[2][0];
                sideThreeVertexTwo = mineWallList->currentVertices + 13;
                *(int *)&sideThreeVertexTwo->x = *(int *)&screenPosRoom[2][1].x;
                *(int *)&sideThreeVertexTwo->y = *(int *)&screenPosRoom[2][1].y;
                sideThreeVertexTwo->z = *(int *)&screenPosRoom[2][1].z;
                sideThreeVertexTwo->rhw = *(int *)&screenPosRoom[2][1].w;
                sideThreeVertexTwo->colour = color_local[2][1];
                curWallThreeCornerThree = mineWallList->currentVertices + 14;
                *(int *)&curWallThreeCornerThree->x = *(int *)&screenPosRoom[2][2].x;
                *(int *)&curWallThreeCornerThree->y = *(int *)&screenPosRoom[2][2].y;
                curWallThreeCornerThree->z = *(int *)&screenPosRoom[2][2].z;
                curWallThreeCornerThree->rhw = *(int *)&screenPosRoom[2][2].w;
                curWallThreeCornerThree->colour = color_local[2][2];
                curWallThreeCornerFour = mineWallList->currentVertices + 15;
                *(int *)&curWallThreeCornerFour->x = *(int *)&screenPosRoom[2][2].x;
                *(int *)&curWallThreeCornerFour->y = *(int *)&screenPosRoom[2][2].y;
                curWallThreeCornerFour->z = *(int *)&screenPosRoom[2][2].z;
                curWallThreeCornerFour->rhw = *(int *)&screenPosRoom[2][2].w;
                curWallThreeCornerFour->colour = color_local[2][2];
                sideThreeVertexFive = mineWallList->currentVertices + 16;
                *(int *)&sideThreeVertexFive->x = *(int *)&screenPosRoom[2][1].x;
                *(int *)&sideThreeVertexFive->y = *(int *)&screenPosRoom[2][1].y;
                sideThreeVertexFive->z = *(int *)&screenPosRoom[2][1].z;
                sideThreeVertexFive->rhw = *(int *)&screenPosRoom[2][1].w;
                sideThreeVertexFive->colour = color_local[2][1];
                wallThreeCornerSixPtr = mineWallList->currentVertices + 17;
                *(int *)&wallThreeCornerSixPtr->x = *(int *)&screenPosRoom[2][3].x;
                *(int *)&wallThreeCornerSixPtr->y = *(int *)&screenPosRoom[2][3].y;
                wallThreeCornerSixPtr->z = *(int *)&screenPosRoom[2][3].z;
                wallThreeCornerSixPtr->rhw = *(int *)&screenPosRoom[2][3].w;
                wallThreeCornerSixPtr->colour = color_local[2][3];
                sideFourVertexOne = mineWallList->currentVertices + 18;
                *(int *)&sideFourVertexOne->x = *(int *)&screenPosRoom[3][0].x;
                *(int *)&sideFourVertexOne->y = *(int *)&screenPosRoom[3][0].y;
                sideFourVertexOne->z = *(int *)&screenPosRoom[3][0].z;
                sideFourVertexOne->rhw = *(int *)&screenPosRoom[3][0].w;
                sideFourVertexOne->colour = color_local[3][0];
                sideFourVertexTwo = mineWallList->currentVertices + 19;
                *(int *)&sideFourVertexTwo->x = *(int *)&screenPosRoom[3][1].x;
                *(int *)&sideFourVertexTwo->y = *(int *)&screenPosRoom[3][1].y;
                sideFourVertexTwo->z = *(int *)&screenPosRoom[3][1].z;
                sideFourVertexTwo->rhw = *(int *)&screenPosRoom[3][1].w;
                sideFourVertexTwo->colour = color_local[3][1];
                theWallFourCornerThree = mineWallList->currentVertices + 20;
                *(int *)&theWallFourCornerThree->x = *(int *)&screenPosRoom[3][2].x;
                *(int *)&theWallFourCornerThree->y = *(int *)&screenPosRoom[3][2].y;
                theWallFourCornerThree->z = *(int *)&screenPosRoom[3][2].z;
                theWallFourCornerThree->rhw = *(int *)&screenPosRoom[3][2].w;
                theWallFourCornerThree->colour = color_local[3][2];
                wallFourCornerFour = mineWallList->currentVertices + 21;
                *(int *)&wallFourCornerFour->x = *(int *)&screenPosRoom[3][2].x;
                *(int *)&wallFourCornerFour->y = *(int *)&screenPosRoom[3][2].y;
                wallFourCornerFour->z = *(int *)&screenPosRoom[3][2].z;
                wallFourCornerFour->rhw = *(int *)&screenPosRoom[3][2].w;
                wallFourCornerFour->colour = color_local[3][2];
                sideFourVertexFiveRef = mineWallList->currentVertices + 22;
                *(int *)&sideFourVertexFiveRef->x = *(int *)&screenPosRoom[3][1].x;
                *(int *)&sideFourVertexFiveRef->y = *(int *)&screenPosRoom[3][1].y;
                sideFourVertexFiveRef->z = *(int *)&screenPosRoom[3][1].z;
                sideFourVertexFiveRef->rhw = *(int *)&screenPosRoom[3][1].w;
                sideFourVertexFiveRef->colour = color_local[3][1];
                myWallFourCornerSix = mineWallList->currentVertices + 23;
                *(int *)&myWallFourCornerSix->x = *(int *)&screenPosRoom[3][3].x;
                *(int *)&myWallFourCornerSix->y = *(int *)&screenPosRoom[3][3].y;
                myWallFourCornerSix->z = *(int *)&screenPosRoom[3][3].z;
                myWallFourCornerSix->rhw = *(int *)&screenPosRoom[3][3].w;
                myWallFourCornerSix->colour = color_local[3][3];
            }
            thisIsBehind = 0;
            wallsDue = 0;
        }
    }
    sonarRingAge++;
}

/* WHAT IT DOES: Sends the mines and the walls below them to the screen.
 * HOW: Both lists belong to the blended pass. Setting 14 of the renderer is on while the walls
 *      are drawn, and the solid pass is chosen again at the end.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x0079216B ff7 FlushSubMines */
void FlushSubMines(GraphicsState *graphics)
{
    StartDrawPass(1, graphics);
    DrawSpriteBlocks(mineList, graphics);
    SetRenderFeature(14, 1, graphics);
    DrawSpriteBlocks(mineWallList, graphics);
    SetRenderFeature(14, 0, graphics);
    StartDrawPass(0, graphics);
}
