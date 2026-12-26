#include "game.h"

/* WHAT IT DOES: Puts all parts of the submarine game's display into their drawing lists:
 *      gauges, compass, hull bar, traces, torpedo tubes, time left, and the messages that are
 *      asked for.
 * HOW: Each part is a record of place, size, place in the picture, palette, depth and four
 *      drawing lists, handed to AddSubHudPicture. The parts of the depth scale come first, then
 *      speed, trim, compass, the bar for the hull, the two round screens and the lamps. On a
 *      small screen the numbers of the hull bar are halved for the call and doubled again after
 *      it, which leaves them as they were or one off. The bits of the shown messages decide
 *      which texts follow; the question whether to quit takes the place of the pause.
 * Entry: none; reads the records and the bits for the messages.
 * Exit: nothing; the drawing lists are filled. */
/* @implements 0x00785650 ff7 AddSubHudParts */
void AddSubHudParts(void)
{
    int added;

    AddSubHudPicture(subDepthTitleX + subHudCentreX, subDepthTitleY + subHudCentreY, subDepthTitleU, subDepthTitleV, subDepthTitleWidth, subDepthTitleHeight, subDepthTitlePalette, subDepthTitleDepth, subDepthTitleUpperLeftList, (DrawingList *)subDepthTitleUpperRightList, (DrawingList *)subDepthTitleLowerLeftList, (DrawingList *)subDepthTitleLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthMarkTopX + subHudCentreX, subDepthMarkTopY + subHudCentreY, subDepthMarkTopU, subDepthMarkTopV, subDepthMarkTopWidth, subDepthMarkTopHeight, subDepthMarkTopPalette, subDepthMarkTopDepth, subDepthScaleLists[0].upperLeftList, (DrawingList *)subDepthScaleLists[0].upperRightList, (DrawingList *)subDepthScaleLists[0].lowerLeftList, (DrawingList *)subDepthScaleLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthScaleLists[0].nextX + subHudCentreX, subDepthScaleLists[0].nextY + subHudCentreY, subDepthScaleLists[0].nextU, subDepthScaleLists[0].nextV, subDepthScaleLists[0].nextWidth, subDepthScaleLists[0].nextHeight, subDepthScaleLists[0].nextPalette, subDepthScaleLists[0].nextDepth, subDepthScaleOneUpperLeftList, (DrawingList *)subDepthScaleOneUpperRightList, (DrawingList *)subDepthScaleOneLowerLeftList, (DrawingList *)subDepthScaleOneLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthScaleTwoX + subHudCentreX, subDepthScaleTwoY + subHudCentreY, subDepthScaleTwoU, subDepthScaleTwoV, subDepthScaleTwoWidth, subDepthScaleTwoHeight, subDepthScaleTwoPalette, subDepthScaleTwoDepth, subDepthScaleTwoUpperLeftList, (DrawingList *)subDepthScaleTwoUpperRightList, (DrawingList *)subDepthScaleTwoLowerLeftList, (DrawingList *)subDepthScaleTwoLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthScaleThreeX + subHudCentreX, subDepthScaleThreeY + subHudCentreY, subDepthScaleThreeU, subDepthScaleThreeV, subDepthScaleThreeWidth, subDepthScaleThreeHeight, subDepthScaleThreePalette, subDepthScaleThreeDepth, subDepthScaleThreeUpperLeftList, (DrawingList *)subDepthScaleThreeUpperRightList, (DrawingList *)subDepthScaleThreeLowerLeftList, (DrawingList *)subDepthScaleThreeLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthScaleFourX + subHudCentreX, subDepthScaleFourY + subHudCentreY, subDepthScaleFourU, subDepthScaleFourV, subDepthScaleFourWidth, subDepthScaleFourHeight, subDepthScaleFourPalette, subDepthScaleFourDepth, subDepthScaleFourUpperLeftList, (DrawingList *)subDepthScaleFourUpperRightList, (DrawingList *)subDepthScaleFourLowerLeftList, (DrawingList *)subDepthScaleFourLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthMarkMiddleX + subHudCentreX, subDepthMarkMiddleY + subHudCentreY, subDepthMarkMiddleU, subDepthMarkMiddleV, subDepthMarkMiddleWidth, subDepthMarkMiddleHeight, subDepthMarkMiddlePalette, subDepthMarkMiddleDepth, subDepthMarkMiddleUpperLeftList, (DrawingList *)subDepthMarkMiddleUpperRightList, (DrawingList *)subDepthMarkMiddleLowerLeftList, (DrawingList *)subDepthMarkMiddleLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthMarkBottomX + subHudCentreX, subDepthMarkBottomY + subHudCentreY, subDepthMarkBottomU, subDepthMarkBottomV, subDepthMarkBottomWidth, subDepthMarkBottomHeight, subDepthMarkBottomPalette, subDepthMarkBottomDepth, subDepthMarkBottomUpperLeftList, (DrawingList *)subDepthMarkBottomUpperRightList, (DrawingList *)subDepthMarkBottomLowerLeftList, (DrawingList *)subDepthMarkBottomLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedTitleX + subHudCentreX, subSpeedTitleY + subHudCentreY, subSpeedTitleU, subSpeedTitleV, subSpeedTitleWidth, subSpeedTitleHeight, subSpeedTitlePalette, subSpeedTitleDepth, subSpeedTitleUpperLeftList, (DrawingList *)subSpeedTitleUpperRightList, (DrawingList *)subSpeedTitleLowerLeftList, (DrawingList *)subSpeedTitleLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subForwardMarkX + subHudCentreX, subForwardMarkY + subHudCentreY, subForwardMarkU, subForwardMarkV, subForwardMarkWidth, subForwardMarkHeight, subForwardMarkPalette, subForwardMarkDepth, subSpeedScaleLists[0].upperLeftList, (DrawingList *)subSpeedScaleLists[0].upperRightList, (DrawingList *)subSpeedScaleLists[0].lowerLeftList, (DrawingList *)subSpeedScaleLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedScaleLists[0].nextX + subHudCentreX, subSpeedScaleLists[0].nextY + subHudCentreY, subSpeedScaleLists[0].nextU, subSpeedScaleLists[0].nextV, subSpeedScaleLists[0].nextWidth, subSpeedScaleLists[0].nextHeight, subSpeedScaleLists[0].nextPalette, subSpeedScaleLists[0].nextDepth, subSpeedScaleOneUpperLeftList, (DrawingList *)subSpeedScaleOneUpperRightList, (DrawingList *)subSpeedScaleOneLowerLeftList, (DrawingList *)subSpeedScaleOneLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedScaleTwoX + subHudCentreX, subSpeedScaleTwoY + subHudCentreY, subSpeedScaleTwoU, subSpeedScaleTwoV, subSpeedScaleTwoWidth, subSpeedScaleTwoHeight, subSpeedScaleTwoPalette, subSpeedScaleTwoDepth, subSpeedScaleTwoUpperLeftList, (DrawingList *)subSpeedScaleTwoUpperRightList, (DrawingList *)subSpeedScaleTwoLowerLeftList, (DrawingList *)subSpeedScaleTwoLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedScaleThreeX + subHudCentreX, subSpeedScaleThreeY + subHudCentreY, subSpeedScaleThreeU, subSpeedScaleThreeV, subSpeedScaleThreeWidth, subSpeedScaleThreeHeight, subSpeedScaleThreePalette, subSpeedScaleThreeDepth, subSpeedScaleThreeUpperLeftList, (DrawingList *)subSpeedScaleThreeUpperRightList, (DrawingList *)subSpeedScaleThreeLowerLeftList, (DrawingList *)subSpeedScaleThreeLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedScaleFourX + subHudCentreX, subSpeedScaleFourY + subHudCentreY, subSpeedScaleFourU, subSpeedScaleFourV, subSpeedScaleFourWidth, subSpeedScaleFourHeight, subSpeedScaleFourPalette, subSpeedScaleFourDepth, subSpeedScaleFourUpperLeftList, (DrawingList *)subSpeedScaleFourUpperRightList, (DrawingList *)subSpeedScaleFourLowerLeftList, (DrawingList *)subSpeedScaleFourLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subStopMarkX + subHudCentreX, subStopMarkY + subHudCentreY, subStopMarkU, subStopMarkV, subStopMarkWidth, subStopMarkHeight, subStopMarkPalette, subStopMarkDepth, subStopMarkUpperLeftList, (DrawingList *)subStopMarkUpperRightList, (DrawingList *)subStopMarkLowerLeftList, (DrawingList *)subStopMarkLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subBackwardMarkX + subHudCentreX, subBackwardMarkY + subHudCentreY, subBackwardMarkU, subBackwardMarkV, subBackwardMarkWidth, subBackwardMarkHeight, subBackwardMarkPalette, subBackwardMarkDepth, subBackwardMarkUpperLeftList, (DrawingList *)subBackwardMarkUpperRightList, (DrawingList *)subBackwardMarkLowerLeftList, (DrawingList *)subBackwardMarkLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    subTrimTitlePalette = subTrimPaletteWanted;
    AddSubHudPicture(subTrimTitleX + subHudCentreX, subTrimTitleY + subHudCentreY, subTrimTitleU, subTrimTitleV, subTrimTitleWidth, subTrimTitleHeight, subTrimTitlePalette, subTrimTitleDepth, subTrimLists[0].upperLeftList, (DrawingList *)subTrimLists[0].upperRightList, (DrawingList *)subTrimLists[0].lowerLeftList, (DrawingList *)subTrimLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTrimLists[0].nextX + subHudCentreX, subTrimLists[0].nextY + subHudCentreY, subTrimLists[0].nextU, subTrimLists[0].nextV, subTrimLists[0].nextWidth, subTrimLists[0].nextHeight, subTrimLists[0].nextPalette, subTrimLists[0].nextDepth, subTrimScaleUpperUpperLeftList, (DrawingList *)subTrimScaleUpperUpperRightList, (DrawingList *)subTrimScaleUpperLowerLeftList, (DrawingList *)subTrimScaleUpperLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTrimScaleLowerX + subHudCentreX, subTrimScaleLowerY + subHudCentreY, subTrimScaleLowerU, subTrimScaleLowerV, subTrimScaleLowerWidth, subTrimScaleLowerHeight, subTrimScaleLowerPalette, subTrimScaleLowerDepth, subTrimScaleLowerUpperLeftList, (DrawingList *)subTrimScaleLowerUpperRightList, (DrawingList *)subTrimScaleLowerLowerLeftList, (DrawingList *)subTrimScaleLowerLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTrimPointerX + subHudCentreX, subTrimPointerY + subHudCentreY, subTrimPointerU, subTrimPointerV, subTrimPointerWidth, subTrimPointerHeight, subTrimPointerPalette, subTrimPointerDepth, subTrimPointerUpperLeftList, (DrawingList *)subTrimPointerUpperRightList, (DrawingList *)subTrimPointerLowerLeftList, (DrawingList *)subTrimPointerLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthPointerX + subHudCentreX, subDepthPointerY + subHudCentreY, subDepthPointerU, subDepthPointerV, subDepthPointerWidth, subDepthPointerHeight, subDepthPointerPalette, subDepthPointerDepth, subDepthPointerUpperLeftList, (DrawingList *)subDepthPointerUpperRightList, (DrawingList *)subDepthPointerLowerLeftList, (DrawingList *)subDepthPointerLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthThousandsX + subHudCentreX, subDepthThousandsY + subHudCentreY, subDepthThousandsU, subDepthThousandsV, subDepthThousandsWidth, subDepthThousandsHeight, subDepthThousandsPalette, subDepthThousandsDepth, subDepthDigitLists[0].upperLeftList, (DrawingList *)subDepthDigitLists[0].upperRightList, (DrawingList *)subDepthDigitLists[0].lowerLeftList, (DrawingList *)subDepthDigitLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthDigitLists[0].nextX + subHudCentreX, subDepthDigitLists[0].nextY + subHudCentreY, subDepthDigitLists[0].nextU, subDepthDigitLists[0].nextV, subDepthDigitLists[0].nextWidth, subDepthDigitLists[0].nextHeight, subDepthDigitLists[0].nextPalette, subDepthDigitLists[0].nextDepth, subDepthHundredsUpperLeftList, (DrawingList *)subDepthHundredsUpperRightList, (DrawingList *)subDepthHundredsLowerLeftList, (DrawingList *)subDepthHundredsLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthTensX + subHudCentreX, subDepthTensY + subHudCentreY, subDepthTensU, subDepthTensV, subDepthTensWidth, subDepthTensHeight, subDepthTensPalette, subDepthTensDepth, subDepthTensUpperLeftList, (DrawingList *)subDepthTensUpperRightList, (DrawingList *)subDepthTensLowerLeftList, (DrawingList *)subDepthTensLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subDepthOnesX + subHudCentreX, subDepthOnesY + subHudCentreY, subDepthOnesU, subDepthOnesV, subDepthOnesWidth, subDepthOnesHeight, subDepthOnesPalette, subDepthOnesDepth, subDepthOnesUpperLeftList, (DrawingList *)subDepthOnesUpperRightList, (DrawingList *)subDepthOnesLowerLeftList, (DrawingList *)subDepthOnesLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedPointerX + subHudCentreX, subSpeedPointerY + subHudCentreY, subSpeedPointerU, subSpeedPointerV, subSpeedPointerWidth, subSpeedPointerHeight, subSpeedPointerPalette, subSpeedPointerDepth, subSpeedPointerUpperLeftList, (DrawingList *)subSpeedPointerUpperRightList, (DrawingList *)subSpeedPointerLowerLeftList, (DrawingList *)subSpeedPointerLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedSignX + subHudCentreX, subSpeedSignY + subHudCentreY, subSpeedSignU, subSpeedSignV, subSpeedSignWidth, subSpeedSignHeight, subSpeedSignPalette, subSpeedSignDepth, subSpeedDigitLists[0].upperLeftList, (DrawingList *)subSpeedDigitLists[0].upperRightList, (DrawingList *)subSpeedDigitLists[0].lowerLeftList, (DrawingList *)subSpeedDigitLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedDigitLists[0].nextX + subHudCentreX, subSpeedDigitLists[0].nextY + subHudCentreY, subSpeedDigitLists[0].nextU, subSpeedDigitLists[0].nextV, subSpeedDigitLists[0].nextWidth, subSpeedDigitLists[0].nextHeight, subSpeedDigitLists[0].nextPalette, subSpeedDigitLists[0].nextDepth, subSpeedHundredsUpperLeftList, (DrawingList *)subSpeedHundredsUpperRightList, (DrawingList *)subSpeedHundredsLowerLeftList, (DrawingList *)subSpeedHundredsLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedTensX + subHudCentreX, subSpeedTensY + subHudCentreY, subSpeedTensU, subSpeedTensV, subSpeedTensWidth, subSpeedTensHeight, subSpeedTensPalette, subSpeedTensDepth, subSpeedTensUpperLeftList, (DrawingList *)subSpeedTensUpperRightList, (DrawingList *)subSpeedTensLowerLeftList, (DrawingList *)subSpeedTensLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subSpeedOnesX + subHudCentreX, subSpeedOnesY + subHudCentreY, subSpeedOnesU, subSpeedOnesV, subSpeedOnesWidth, subSpeedOnesHeight, subSpeedOnesPalette, subSpeedOnesDepth, subSpeedOnesUpperLeftList, (DrawingList *)subSpeedOnesUpperRightList, (DrawingList *)subSpeedOnesLowerLeftList, (DrawingList *)subSpeedOnesLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    subCompassFirstPalette = 0;
    AddSubHudPicture(subCompassFirstX + subHudCentreX, subCompassFirstY + subHudCentreY, subCompassFirstU, subCompassFirstV, subCompassFirstWidth, subCompassFirstHeight, subCompassFirstPalette, subCompassFirstDepth, subCompassLists[0].upperLeftList, (DrawingList *)subCompassLists[0].upperRightList, (DrawingList *)subCompassLists[0].lowerLeftList, (DrawingList *)subCompassLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    subCompassLists[0].nextPalette = 0;
    AddSubHudPicture(subCompassLists[0].nextX + subHudCentreX, subCompassLists[0].nextY + subHudCentreY, subCompassLists[0].nextU, subCompassLists[0].nextV, subCompassLists[0].nextWidth, subCompassLists[0].nextHeight, subCompassLists[0].nextPalette, subCompassLists[0].nextDepth, subCompassSecondUpperLeftList, (DrawingList *)subCompassSecondUpperRightList, (DrawingList *)subCompassSecondLowerLeftList, (DrawingList *)subCompassSecondLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    subCompassFramePalette = 0;
    AddSubHudPicture(subCompassFrameX + subHudCentreX, subCompassFrameY + subHudCentreY, subCompassFrameU, subCompassFrameV, subCompassFrameWidth, subCompassFrameHeight, subCompassFramePalette, subCompassFrameDepth, subCompassFrameUpperLeftList, (DrawingList *)subCompassFrameUpperRightList, (DrawingList *)subCompassFrameLowerLeftList, (DrawingList *)subCompassFrameLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subHullBarGridX + subHudCentreX, subHullBarGridY + subHudCentreY, subHullBarGridU, subHullBarGridV, subHullBarGridWidth, subHullBarGridHeight, subHullBarGridPalette, subHullBarGridDepth, subHullBarGridUpperLeftList, (DrawingList *)subHullBarGridUpperRightList, (DrawingList *)subHullBarGridLowerLeftList, (DrawingList *)subHullBarGridLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    if (ReadScreenSizeMode() != 2) {
        subHullBarX >>= 1;
        subHullBarY >>= 1;
        subHullBarWidth = (subHullBarWidth >> 1) + 1;
        subHullBarHeight = (subHullBarHeight >> 1) + 1;
        added = AddShadedRect(subHullBarX + subHudCentreX, subHullBarY + subHudCentreY, subHullBarWidth * 2, subHullBarHeight * 2, (void *)subHullBarTopLeftColour, (void *)subHullBarBottomLeftColour, (void *)subHullBarTopRightColour, (void *)subHullBarBottomRightColour, subHullBarPalette, (void *)subHullBarDepth, (DrawingList *)subHullBarList);
        subHullBarX *= 2;
        subHullBarY *= 2;
        subHullBarWidth = subHullBarWidth * 2 + (-2);
        subHullBarHeight = subHullBarHeight * 2 + (-2);
    } else {
        added = AddShadedRect(subHullBarX + subHudCentreX, subHullBarY + subHudCentreY, subHullBarWidth * 2, subHullBarHeight * 2, (void *)subHullBarTopLeftColour, (void *)subHullBarBottomLeftColour, (void *)subHullBarTopRightColour, (void *)subHullBarBottomRightColour, subHullBarPalette, (void *)subHullBarDepth, (DrawingList *)subHullBarList);
    }
    subWaveScreenPalette = 2;
    AddSubHudPicture(subWaveScreenX + subHudCentreX, subWaveScreenY + subHudCentreY, subWaveScreenU, subWaveScreenV, subWaveScreenWidth, subWaveScreenHeight, subWaveScreenPalette, subWaveScreenDepth, subWaveScreenUpperLeftList, (DrawingList *)subWaveScreenUpperRightList, (DrawingList *)subWaveScreenLowerLeftList, (DrawingList *)subWaveScreenLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    subWaveScreenGridPalette = 0;
    AddSubHudPicture(subWaveScreenGridX + subHudCentreX, subWaveScreenGridY + subHudCentreY, subWaveScreenGridU, subWaveScreenGridV, subWaveScreenGridWidth, subWaveScreenGridHeight, subWaveScreenGridPalette, subWaveScreenGridDepth, subWaveScreenGridUpperLeftList, (DrawingList *)subWaveScreenGridUpperRightList, (DrawingList *)subWaveScreenGridLowerLeftList, (DrawingList *)subWaveScreenGridLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    subWaveTracePalette = 1;
    AddSubHudPicture(subWaveTraceX + subHudCentreX, subWaveTraceY + subHudCentreY, subWaveTraceU, subWaveTraceV, subWaveTraceWidth, subWaveTraceHeight, subWaveTracePalette, subWaveTraceDepth, subWaveTraceUpperLeftList, (DrawingList *)subWaveTraceUpperRightList, (DrawingList *)subWaveTraceLowerLeftList, (DrawingList *)subWaveTraceLowerRightList, subWaveTraceTopLeftColour, subWaveTraceBottomLeftColour, subWaveTraceTopRightColour, subWaveTraceBottomRightColour);
    subSonarScreenPalette = 2;
    AddSubHudPicture(subSonarScreenX + subHudCentreX, subSonarScreenY + subHudCentreY, subSonarScreenU, subSonarScreenV, subSonarScreenWidth, subSonarScreenHeight, subSonarScreenPalette, subSonarScreenDepth, subSonarScreenUpperLeftList, (DrawingList *)subSonarScreenUpperRightList, (DrawingList *)subSonarScreenLowerLeftList, (DrawingList *)subSonarScreenLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    subSonarScreenGridPalette = 0;
    AddSubHudPicture(subSonarScreenGridX + subHudCentreX, subSonarScreenGridY + subHudCentreY, subSonarScreenGridU, subSonarScreenGridV, subSonarScreenGridWidth, subSonarScreenGridHeight, subSonarScreenGridPalette, subSonarScreenGridDepth, subSonarScreenGridUpperLeftList, (DrawingList *)subSonarScreenGridUpperRightList, (DrawingList *)subSonarScreenGridLowerLeftList, (DrawingList *)subSonarScreenGridLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    subSonarTracePalette = 1;
    AddSubHudPicture(subSonarTraceX + subHudCentreX, subSonarTraceY + subHudCentreY, subSonarTraceU, subSonarTraceV, subSonarTraceWidth, subSonarTraceHeight, subSonarTracePalette, subSonarTraceDepth, subSonarTraceUpperLeftList, (DrawingList *)subSonarTraceUpperRightList, (DrawingList *)subSonarTraceLowerLeftList, (DrawingList *)subSonarTraceLowerRightList, subSonarTraceTopLeftColour, subSonarTraceBottomLeftColour, subSonarTraceTopRightColour, subSonarTraceBottomRightColour);
    subSonarTitlePalette = 0;
    AddSubHudPicture(subSonarTitleX + subHudCentreX, subSonarTitleY + subHudCentreY, subSonarTitleU, subSonarTitleV, subSonarTitleWidth, subSonarTitleHeight, subSonarTitlePalette, subSonarTitleDepth, subSonarTitleUpperLeftList, (DrawingList *)subSonarTitleUpperRightList, (DrawingList *)subSonarTitleLowerLeftList, (DrawingList *)subSonarTitleLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subPulseCircleX + subHudCentreX, subPulseCircleY + subHudCentreY, subPulseCircleU, subPulseCircleV, subPulseCircleWidth, subPulseCircleHeight, subPulseCirclePalette, subPulseCircleDepth, subPulseLists[0].upperLeftList, (DrawingList *)subPulseLists[0].upperRightList, (DrawingList *)subPulseLists[0].lowerLeftList, (DrawingList *)subPulseLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subPulseLists[0].nextX + subHudCentreX, subPulseLists[0].nextY + subHudCentreY, subPulseLists[0].nextU, subPulseLists[0].nextV, subPulseLists[0].nextWidth, subPulseLists[0].nextHeight, subPulseLists[0].nextPalette, subPulseLists[0].nextDepth, subPulsePictureUpperLeftList, (DrawingList *)subPulsePictureUpperRightList, (DrawingList *)subPulsePictureLowerLeftList, (DrawingList *)subPulsePictureLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subCrosshairX + subHudCentreX, subCrosshairY + subHudCentreY, subCrosshairU, subCrosshairV, subCrosshairWidth, subCrosshairHeight, subCrosshairPalette, subCrosshairDepth, subCrosshairLists[0].upperLeftList, (DrawingList *)subCrosshairLists[0].upperRightList, (DrawingList *)subCrosshairLists[0].lowerLeftList, (DrawingList *)subCrosshairLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subCrosshairLists[0].nextX + subHudCentreX, subCrosshairLists[0].nextY + subHudCentreY, subCrosshairLists[0].nextU, subCrosshairLists[0].nextV, subCrosshairLists[0].nextWidth, subCrosshairLists[0].nextHeight, subCrosshairLists[0].nextPalette, subCrosshairLists[0].nextDepth, subRingsPictureUpperLeftList, (DrawingList *)subRingsPictureUpperRightList, (DrawingList *)subRingsPictureLowerLeftList, (DrawingList *)subRingsPictureLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subConeCircleX + subHudCentreX, subConeCircleY + subHudCentreY, subConeCircleU, subConeCircleV, subConeCircleWidth, subConeCircleHeight, subConeCirclePalette, subConeCircleDepth, subConeLists[0].upperLeftList, (DrawingList *)subConeLists[0].upperRightList, (DrawingList *)subConeLists[0].lowerLeftList, (DrawingList *)subConeLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subConeLists[0].nextX + subHudCentreX, subConeLists[0].nextY + subHudCentreY, subConeLists[0].nextU, subConeLists[0].nextV, subConeLists[0].nextWidth, subConeLists[0].nextHeight, subConeLists[0].nextPalette, subConeLists[0].nextDepth, subConePictureUpperLeftList, (DrawingList *)subConePictureUpperRightList, (DrawingList *)subConePictureLowerLeftList, (DrawingList *)subConePictureLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTubeFrameOneX + subHudCentreX, subTubeFrameOneY + subHudCentreY, subTubeFrameOneU, subTubeParts[0].v, subTubeFrameOneWidth, subTubeFrameOneHeight, subTubeParts[0].palette, subTubeParts[0].depth, subTubeParts[0].upperLeftList, (DrawingList *)subTubeParts[0].upperRightList, (DrawingList *)subTubeParts[0].lowerLeftList, (DrawingList *)subTubeParts[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTubeParts[0].nextX + subHudCentreX, subTubeParts[0].nextY + subHudCentreY, subTubeParts[0].nextU, subTubeFrameTwoV, subTubeParts[0].nextWidth, subTubeParts[0].nextHeight, subTubeFrameTwoPalette, subTubeFrameTwoDepth, subTubeFrameTwoUpperLeftList, (DrawingList *)subTubeFrameTwoUpperRightList, (DrawingList *)subTubeFrameTwoLowerLeftList, (DrawingList *)subTubeFrameTwoLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTubeFrameThreeX + subHudCentreX, subTubeFrameThreeY + subHudCentreY, subTubeFrameThreeU, subTubeFrameThreeV, subTubeFrameThreeWidth, subTubeFrameThreeHeight, subTubeFrameThreePalette, subTubeFrameThreeDepth, subTubeFrameThreeUpperLeftList, (DrawingList *)subTubeFrameThreeUpperRightList, (DrawingList *)subTubeFrameThreeLowerLeftList, (DrawingList *)subTubeFrameThreeLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTubeFrameFourX + subHudCentreX, subTubeFrameFourY + subHudCentreY, subTubeFrameFourU, subTubeFrameFourV, subTubeFrameFourWidth, subTubeFrameFourHeight, subTubeFrameFourPalette, subTubeFrameFourDepth, subTubeFrameFourUpperLeftList, (DrawingList *)subTubeFrameFourUpperRightList, (DrawingList *)subTubeFrameFourLowerLeftList, (DrawingList *)subTubeFrameFourLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTubeLampOneX + subHudCentreX, subTubeLampOneY + subHudCentreY, subTubeLampOneU, subTubeLampOneV, subTubeLampOneWidth, subTubeLampOneHeight, subTubeLampOnePalette, subTubeLampOneDepth, subTubeLampOneUpperLeftList, (DrawingList *)subTubeLampOneUpperRightList, (DrawingList *)subTubeLampOneLowerLeftList, (DrawingList *)subTubeLampOneLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTubeLampTwoX + subHudCentreX, subTubeLampTwoY + subHudCentreY, subTubeLampTwoU, subTubeLampTwoV, subTubeLampTwoWidth, subTubeLampTwoHeight, subTubeLampTwoPalette, subTubeLampTwoDepth, subTubeLampTwoUpperLeftList, (DrawingList *)subTubeLampTwoUpperRightList, (DrawingList *)subTubeLampTwoLowerLeftList, (DrawingList *)subTubeLampTwoLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTubeLampThreeX + subHudCentreX, subTubeLampThreeY + subHudCentreY, subTubeLampThreeU, subTubeLampThreeV, subTubeLampThreeWidth, subTubeLampThreeHeight, subTubeLampThreePalette, subTubeLampThreeDepth, subTubeLampThreeUpperLeftList, (DrawingList *)subTubeLampThreeUpperRightList, (DrawingList *)subTubeLampThreeLowerLeftList, (DrawingList *)subTubeLampThreeLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTubeLampFourX + subHudCentreX, subTubeLampFourY + subHudCentreY, subTubeLampFourU, subTubeLampFourV, subTubeLampFourWidth, subTubeLampFourHeight, subTubeLampFourPalette, subTubeLampFourDepth, subTubeLampFourUpperLeftList, (DrawingList *)subTubeLampFourUpperRightList, (DrawingList *)subTubeLampFourLowerLeftList, (DrawingList *)subTubeLampFourLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTimerBoxX + subHudCentreX, subTimerBoxY + subHudCentreY, subTimerBoxU, subTimerBoxV, subTimerBoxWidth, subTimerBoxHeight, subTimerBoxPalette, subTimerBoxDepth, subTimerLists[0].upperLeftList, (DrawingList *)subTimerLists[0].upperRightList, (DrawingList *)subTimerLists[0].lowerLeftList, (DrawingList *)subTimerLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTimerLists[0].nextX + subHudCentreX, subTimerLists[0].nextY + subHudCentreY, subTimerLists[0].nextU, subTimerLists[0].nextV, subTimerLists[0].nextWidth, subTimerLists[0].nextHeight, subTimerLists[0].nextPalette, subTimerLists[0].nextDepth, subTimerColonUpperLeftList, (DrawingList *)subTimerColonUpperRightList, (DrawingList *)subTimerColonLowerLeftList, (DrawingList *)subTimerColonLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTimerTenMinutesX + subHudCentreX, subTimerTenMinutesY + subHudCentreY, subTimerTenMinutesU, subTimerTenMinutesV, subTimerTenMinutesWidth, subTimerTenMinutesHeight, subTimerTenMinutesPalette, subTimerTenMinutesDepth, subTimerTenMinutesUpperLeftList, (DrawingList *)subTimerTenMinutesUpperRightList, (DrawingList *)subTimerTenMinutesLowerLeftList, (DrawingList *)subTimerTenMinutesLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTimerMinutesX + subHudCentreX, subTimerMinutesY + subHudCentreY, subTimerMinutesU, subTimerMinutesV, subTimerMinutesWidth, subTimerMinutesHeight, subTimerMinutesPalette, subTimerMinutesDepth, subTimerMinutesUpperLeftList, (DrawingList *)subTimerMinutesUpperRightList, (DrawingList *)subTimerMinutesLowerLeftList, (DrawingList *)subTimerMinutesLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTimerTenSecondsX + subHudCentreX, subTimerTenSecondsY + subHudCentreY, subTimerTenSecondsU, subTimerTenSecondsV, subTimerTenSecondsWidth, subTimerTenSecondsHeight, subTimerTenSecondsPalette, subTimerTenSecondsDepth, subTimerTenSecondsUpperLeftList, (DrawingList *)subTimerTenSecondsUpperRightList, (DrawingList *)subTimerTenSecondsLowerLeftList, (DrawingList *)subTimerTenSecondsLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    AddSubHudPicture(subTimerSecondsX + subHudCentreX, subTimerSecondsY + subHudCentreY, subTimerSecondsU, subTimerSecondsV, subTimerSecondsWidth, subTimerSecondsHeight, subTimerSecondsPalette, subTimerSecondsDepth, subTimerSecondsUpperLeftList, (DrawingList *)subTimerSecondsUpperRightList, (DrawingList *)subTimerSecondsLowerLeftList, (DrawingList *)subTimerSecondsLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    if (subShownMessages & 1) {
        AddSubHelpPanel();
    }
    if (subShownMessages & 2) {
        AddSubQuitQuestion();
    } else if (subShownMessages & 4) {
        AddSubPauseText();
    }
    if (subShownMessages & 0x100) {
        AddSubRedScreen();
    }
    if (subShownMessages & 8) {
        AddSubCompleteText();
    }
    if (subShownMessages & 0x10) {
        AddSubIncompleteText();
    }
    if (subShownMessages & 0x20) {
        AddSubTimeLimitText();
    }
    if (subShownMessages & 0x40) {
        AddSubTargetText();
    }
    if (subShownMessages & 0x80) {
        AddSubScoreText();
    }
}

/* WHAT IT DOES: Puts the panel with the help for the buttons into its drawing list.
 * HOW: One call with the record of the panel.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0078772F ff7 AddSubHelpPanel */
void AddSubHelpPanel(void)
{
    AddSubHudPicture(subHelpPanelX + subHudCentreX, subHelpPanelY + subHudCentreY, subHelpPanelU, subHelpPanelV, subHelpPanelWidth, subHelpPanelHeight, subHelpPanelPalette, subHelpPanelDepth, subHelpPanelUpperLeftList, (DrawingList *)subHelpPanelUpperRightList, (DrawingList *)subHelpPanelLowerLeftList, (DrawingList *)subHelpPanelLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
}

/* WHAT IT DOES: Puts the word PAUSE into the drawing lists.
 * HOW: Five letters, each from its own record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007877B3 ff7 AddSubPauseText */
void AddSubPauseText(void)
{
    int letter;

    for (letter = 0; letter < 5; letter++) {
        AddSubHudPicture(subPauseLetters[letter].x + subHudCentreX, subPauseLetters[letter].y + subHudCentreY, subPauseLetters[letter].u, subPauseLetters[letter].v, subPauseLetters[letter].width, subPauseLetters[letter].height, subPauseLetters[letter].palette, subPauseLetters[letter].depth, subPauseLetters[letter].upperLeftList, (DrawingList *)subPauseLetters[letter].upperRightList, (DrawingList *)subPauseLetters[letter].lowerLeftList, (DrawingList *)subPauseLetters[letter].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    }
}

/* WHAT IT DOES: Covers the whole screen with red, which is shown when the player's submarine is
 *      lost.
 * HOW: A rectangle of 640 by 480 in half strength red goes into a drawing list of its own.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007878A7 ff7 AddSubRedScreen */
void AddSubRedScreen(void)
{
    void *added;

    added = AddPlainRect(0, 0, 640, 480, 0x7f7f0000, 0, 0, (DrawingList *)subRedScreenList);
}

/* WHAT IT DOES: Puts the question whether to quit, with Y and N, into the drawing lists.
 * HOW: The first five signs and the stroke between the answers are always the same. The chosen
 *      answer is drawn with palette 5 and the other one with palette 6.
 * Entry: none; reads which answer is chosen.
 * Exit: nothing. */
/* @implements 0x007878D7 ff7 AddSubQuitQuestion */
void AddSubQuitQuestion(void)
{
    int letter;

    for (letter = 0; letter < 5; letter++) {
        AddSubHudPicture(subQuitLetters[letter].x + subHudCentreX, subQuitLetters[letter].y + subHudCentreY, subQuitLetters[letter].u, subQuitLetters[letter].v, subQuitLetters[letter].width, subQuitLetters[letter].height, subQuitLetters[letter].palette, subQuitLetters[letter].depth, subQuitLetters[letter].upperLeftList, (DrawingList *)subQuitLetters[letter].upperRightList, (DrawingList *)subQuitLetters[letter].lowerLeftList, (DrawingList *)subQuitLetters[letter].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    }
    AddSubHudPicture(subQuitLetter7X + subHudCentreX, subQuitLetter7Y + subHudCentreY, subQuitLetter7U, subQuitLetter7V, subQuitLetter7Width, subQuitLetter7Height, subQuitLetter7Palette, subQuitLetter7Depth, subQuitLetter7UpperLeftList, (DrawingList *)subQuitLetter7UpperRightList, (DrawingList *)subQuitLetter7LowerLeftList, (DrawingList *)subQuitLetter7LowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    switch (subQuitAnswerIsNo) {
    case 1:
        subQuitLetter6Palette = 6;
        AddSubHudPicture(subQuitLetter6X + subHudCentreX, subQuitLetter6Y + subHudCentreY, subQuitLetter6U, subQuitLetter6V, subQuitLetter6Width, subQuitLetter6Height, subQuitLetter6Palette, subQuitLetter6Depth, subQuitLetter6UpperLeftList, (DrawingList *)subQuitLetter6UpperRightList, (DrawingList *)subQuitLetter6LowerLeftList, (DrawingList *)subQuitLetter6LowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
        subQuitLetter8Palette = 5;
        AddSubHudPicture(subQuitLetter8X + subHudCentreX, subQuitLetter8Y + subHudCentreY, subQuitLetter8U, subQuitLetter8V, subQuitLetter8Width, subQuitLetter8Height, subQuitLetter8Palette, subQuitLetter8Depth, subQuitLetter8UpperLeftList, (DrawingList *)subQuitLetter8UpperRightList, (DrawingList *)subQuitLetter8LowerLeftList, (DrawingList *)subQuitLetter8LowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
        break;
    case 0:
        subQuitLetter6Palette = 5;
        AddSubHudPicture(subQuitLetter6X + subHudCentreX, subQuitLetter6Y + subHudCentreY, subQuitLetter6U, subQuitLetter6V, subQuitLetter6Width, subQuitLetter6Height, subQuitLetter6Palette, subQuitLetter6Depth, subQuitLetter6UpperLeftList, (DrawingList *)subQuitLetter6UpperRightList, (DrawingList *)subQuitLetter6LowerLeftList, (DrawingList *)subQuitLetter6LowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
        subQuitLetter8Palette = 6;
        AddSubHudPicture(subQuitLetter8X + subHudCentreX, subQuitLetter8Y + subHudCentreY, subQuitLetter8U, subQuitLetter8V, subQuitLetter8Width, subQuitLetter8Height, subQuitLetter8Palette, subQuitLetter8Depth, subQuitLetter8UpperLeftList, (DrawingList *)subQuitLetter8UpperRightList, (DrawingList *)subQuitLetter8LowerLeftList, (DrawingList *)subQuitLetter8LowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    }
}

/* WHAT IT DOES: Puts the text MISSION COMPLETE into the drawing lists.
 * HOW: Fifteen letters, each from its own record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00787C94 ff7 AddSubCompleteText */
void AddSubCompleteText(void)
{
    int letter;

    for (letter = 0; letter < 15; letter++) {
        AddSubHudPicture(subCompleteLetters[letter].x + subHudCentreX, subCompleteLetters[letter].y + subHudCentreY, subCompleteLetters[letter].u, subCompleteLetters[letter].v, subCompleteLetters[letter].width, subCompleteLetters[letter].height, subCompleteLetters[letter].palette, subCompleteLetters[letter].depth, subCompleteLetters[letter].upperLeftList, (DrawingList *)subCompleteLetters[letter].upperRightList, (DrawingList *)subCompleteLetters[letter].lowerLeftList, (DrawingList *)subCompleteLetters[letter].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    }
}

/* WHAT IT DOES: Puts the text MISSION INCOMPLETE into the drawing lists.
 * HOW: Seventeen letters, each from its own record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00787D88 ff7 AddSubIncompleteText */
void AddSubIncompleteText(void)
{
    int letter;

    for (letter = 0; letter < 17; letter++) {
        AddSubHudPicture(subIncompleteLetters[letter].x + subHudCentreX, subIncompleteLetters[letter].y + subHudCentreY, subIncompleteLetters[letter].u, subIncompleteLetters[letter].v, subIncompleteLetters[letter].width, subIncompleteLetters[letter].height, subIncompleteLetters[letter].palette, subIncompleteLetters[letter].depth, subIncompleteLetters[letter].upperLeftList, (DrawingList *)subIncompleteLetters[letter].upperRightList, (DrawingList *)subIncompleteLetters[letter].lowerLeftList, (DrawingList *)subIncompleteLetters[letter].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    }
}

/* WHAT IT DOES: Puts the text TIME LIMIT into the drawing lists.
 * HOW: Nine letters, each from its own record.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00787E7C ff7 AddSubTimeLimitText */
void AddSubTimeLimitText(void)
{
    int letter;

    for (letter = 0; letter < 9; letter++) {
        AddSubHudPicture(subTimeLimitLetters[letter].x + subHudCentreX, subTimeLimitLetters[letter].y + subHudCentreY, subTimeLimitLetters[letter].u, subTimeLimitLetters[letter].v, subTimeLimitLetters[letter].width, subTimeLimitLetters[letter].height, subTimeLimitLetters[letter].palette, subTimeLimitLetters[letter].depth, subTimeLimitLetters[letter].upperLeftList, (DrawingList *)subTimeLimitLetters[letter].upperRightList, (DrawingList *)subTimeLimitLetters[letter].lowerLeftList, (DrawingList *)subTimeLimitLetters[letter].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    }
}

/* WHAT IT DOES: Puts the word TARGET with the number of enemies sunk and the number of all
 *      enemies into the drawing lists.
 * HOW: Eleven signs, each from its own record; the digits were set before.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00787F70 ff7 AddSubTargetText */
void AddSubTargetText(void)
{
    int letter;

    for (letter = 0; letter < 11; letter++) {
        AddSubHudPicture(subTargetLetters[letter].x + subHudCentreX, subTargetLetters[letter].y + subHudCentreY, subTargetLetters[letter].u, subTargetLetters[letter].v, subTargetLetters[letter].width, subTargetLetters[letter].height, subTargetLetters[letter].palette, subTargetLetters[letter].depth, subTargetLetters[letter].upperLeftList, (DrawingList *)subTargetLetters[letter].upperRightList, (DrawingList *)subTargetLetters[letter].lowerLeftList, (DrawingList *)subTargetLetters[letter].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    }
}

/* WHAT IT DOES: Puts the word SCORE and its five digits into the drawing lists.
 * HOW: Ten signs, each from its own record; the digits were set before.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00788064 ff7 AddSubScoreText */
void AddSubScoreText(void)
{
    int letter;

    for (letter = 0; letter < 10; letter++) {
        AddSubHudPicture(subScoreLetters[letter].x + subHudCentreX, subScoreLetters[letter].y + subHudCentreY, subScoreLetters[letter].u, subScoreLetters[letter].v, subScoreLetters[letter].width, subScoreLetters[letter].height, subScoreLetters[letter].palette, subScoreLetters[letter].depth, subScoreLetters[letter].upperLeftList, (DrawingList *)subScoreLetters[letter].upperRightList, (DrawingList *)subScoreLetters[letter].lowerLeftList, (DrawingList *)subScoreLetters[letter].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
    }
}

/* WHAT IT DOES: Sends the display of the submarine game to the screen.
 * HOW: The blended pass draws the hull bar, the gauges, the traces, the help and the messages,
 *      and last the red that covers the screen. The solid pass draws the digits and pointers.
 *      On the full screen each picture is made of four quarters with a list for each; on a
 *      small screen one list is enough. A test flag switches a setting of the renderer off for
 *      both passes.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00788158 ff7 FlushSubHud */
void FlushSubHud(GraphicsState *graphics)
{
    StartDrawPass(1, graphics);
    if (subTestFlags & 8) {
        SetRenderFeature(2, 0, graphics);
    }
    DrawSprite(subHullBarList, graphics);
    if (ReadScreenSizeMode() == 2) {
        DrawSpriteBlocks((DrawingList *)subHudUpperLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subHudUpperRightList, graphics);
        DrawSpriteBlocks((DrawingList *)subHudLowerLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subHudLowerRightList, graphics);
        DrawSpriteBlocks((DrawingList *)subTraceUpperLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subTraceUpperRightList, graphics);
        DrawSpriteBlocks((DrawingList *)subTraceLowerLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subTraceLowerRightList, graphics);
        DrawSpriteBlocks((DrawingList *)subHelpUpperLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subHelpUpperRightList, graphics);
        DrawSpriteBlocks((DrawingList *)subHelpLowerLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subHelpLowerRightList, graphics);
        DrawSpriteBlocks((DrawingList *)subMessageUpperLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subMessageUpperRightList, graphics);
        DrawSpriteBlocks((DrawingList *)subMessageLowerLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subMessageLowerRightList, graphics);
    } else {
        DrawSpriteBlocks((DrawingList *)subHudWholeList, graphics);
        DrawSpriteBlocks((DrawingList *)subTraceWholeList, graphics);
        DrawSpriteBlocks((DrawingList *)subHelpWholeList, graphics);
        DrawSpriteBlocks((DrawingList *)subMessageWholeList, graphics);
    }
    DrawSprite(subRedScreenList, graphics);
    StartDrawPass(0, graphics);
    if (subTestFlags & 8) {
        SetRenderFeature(2, 0, graphics);
    }
    if (ReadScreenSizeMode() == 2) {
        DrawSpriteBlocks((DrawingList *)subMarkerUpperLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subMarkerUpperRightList, graphics);
        DrawSpriteBlocks((DrawingList *)subMarkerLowerLeftList, graphics);
        DrawSpriteBlocks((DrawingList *)subMarkerLowerRightList, graphics);
    } else {
        DrawSpriteBlocks((DrawingList *)subMarkerWholeList, graphics);
    }
}

/* WHAT IT DOES: Brings the display of the submarine game up to date for this frame.
 * HOW: The depth moves its frame down the scale and gives four digits; the speed does the same
 *      with a sign and three digits, 100 being the highest speed. The direction chooses which
 *      part of the compass strip is seen; where the strip ends a second piece begins anew at
 *      its start. The arrow of the trim follows the tilt. The bar for the hull shrinks from 127
 *      and turns from green to red. The two traces move on by one column; the wave changes its
 *      shape after 40 columns, and the sonar trace repeats after column 123. Three small
 *      pictures change every 8 or 4 frames. The lamps of the tubes show empty, loading or
 *      ready. The time left is cut into four digits. A grey level is worked out for each tube
 *      as well, but nothing uses it.
 * Entry: none; reads the player's submarine, the tubes and the time.
 * Exit: nothing; the records of the parts are changed. */
/* @implements 0x007883C6 ff7 UpdateSubHud */
void UpdateSubHud(void)
{
    int thisDigit;
    int secondsLeft;
    int grey;
    int myTubeState;
    u8 lampPictureValue;
    int tubeIndex;
    int sonarColumnWord;
    int waveColumn;
    u16 shape;
    int hull_left_word;
    int barColourBuffer[1];
    int tilt;
    int compassPlace;
    int speedLeft;
    int depthLeft;
    int value;

    depthLeft = playerSubY >> 12;
    value = depthLeft * 11 / 100 * 2 + (-214);
    subDepthPointerY = value;
    value += 6;
    subDepthThousandsY = value;
    subDepthDigitLists[0].nextY = value;
    subDepthTensY = value;
    subDepthOnesY = value;
    value = depthLeft % 10;
    depthLeft /= 10;
    value = value * 4 + 200;
    subDepthOnesU = *(u8 *)&value;
    value = depthLeft % 10;
    depthLeft /= 10;
    value = value * 4 + 200;
    subDepthTensU = *(u8 *)&value;
    value = depthLeft % 10;
    depthLeft /= 10;
    value = value * 4 + 200;
    subDepthDigitLists[0].nextU = *(u8 *)&value;
    value = depthLeft % 10;
    depthLeft /= 10;
    value = value * 4 + 200;
    subDepthThousandsU = *(u8 *)&value;
    value = playerSubSpeed * 64 / (playerSubHalfSpeed * 2);
    value = -86 - value * 2;
    subSpeedPointerY = value;
    value += 6;
    subSpeedSignY = value;
    subSpeedDigitLists[0].nextY = value;
    subSpeedTensY = value;
    subSpeedOnesY = value;
    speedLeft = playerSubSpeed * 200 / (playerSubHalfSpeed * 2);
    if (speedLeft > 0) {
        subSpeedSignU = 240;
    } else if (speedLeft < 0) {
        subSpeedSignU = 244;
        speedLeft = -speedLeft;
    } else {
        subSpeedSignU = 248;
    }
    value = speedLeft % 10;
    speedLeft /= 10;
    value = value * 4 + 200;
    subSpeedOnesU = *(u8 *)&value;
    value = speedLeft % 10;
    speedLeft /= 10;
    value = value * 4 + 200;
    subSpeedTensU = *(u8 *)&value;
    value = speedLeft % 10;
    value = value * 4 + 200;
    subSpeedDigitLists[0].nextU = *(u8 *)&value;
    compassPlace = playerSubYaw - 0x400;
    compassPlace = compassPlace + 0x1000 & 0xfff;
    compassPlace /= 16;
    compassPlace = compassPlace + 203 & 0xff;
    value = 256 - compassPlace;
    if (value >= 125) {
        subCompassFirstU = *(u8 *)&compassPlace;
        subCompassFirstWidth = 125;
        subCompassLists[0].nextWidth = 0;
    } else {
        subCompassFirstU = *(u8 *)&compassPlace;
        subCompassFirstWidth = value;
        subCompassLists[0].nextX = value * 2 + (-124);
        subCompassLists[0].nextU = 0;
        subCompassLists[0].nextWidth = 125 - value;
    }
    tilt = playerSubPitch;
    subTrimPaletteWanted = tilt ? 7 : 0;
    tilt /= 32;
    subTrimPointerY = -80 - tilt * 2;
    hull_left_word = playerSubHull;
    if (hull_left_word < 0) {
        hull_left_word = 0;
    }
    value = hull_left_word * 127 / 0x4000;
    if (!value && hull_left_word > 0) {
        value = 1;
    }
    subHullBarWidth = value;
    value = hull_left_word * 255 / 0x4000;
    barColourBuffer[0] = subHullBarTopRightColour;
    *(u8 *)((char *)barColourBuffer + 1) = value;
    *(u8 *)((char *)barColourBuffer + 2) = 255 - value;
    subHullBarTopRightColour = barColourBuffer[0];
    barColourBuffer[0] = subHullBarBottomRightColour;
    *(u8 *)((char *)barColourBuffer + 1) = value;
    *(u8 *)((char *)barColourBuffer + 2) = 255 - value;
    subHullBarBottomRightColour = barColourBuffer[0];
    waveColumn = subWaveTraceStep + 1;
    shape = subWaveTraceShape;
    if (waveColumn > 39) {
        waveColumn = 0;
        shape++;
        if (shape > 5) {
            shape = 0;
        }
    }
    subWaveTraceShape = shape;
    subWaveTraceStep = waveColumn;
    subWaveTraceX = waveColumn * 2 + 164;
    shape = subWaveShapes[shape];
    subWaveTraceU = (shape & 0xff) + waveColumn;
    subWaveTraceV = shape >> 8 & 0xff;
    sonarColumnWord = subSonarTraceStep + 1;
    if (sonarColumnWord > 123) {
        sonarColumnWord = 86;
    }
    subSonarTraceStep = sonarColumnWord;
    value = sonarColumnWord;
    if (value >= 41) {
        value -= 41;
    }
    if (value >= 41) {
        value -= 41;
    }
    if (value >= 41) {
        value -= 41;
    }
    subSonarTraceX = value * 2 + (-253);
    subSonarTraceU = sonarColumnWord + 112;
    value = subPulseTimer + 1;
    if (value > 31) {
        value = 0;
    }
    subPulseTimer = value;
    value /= 8;
    value = value * 16 + 80;
    subPulseLists[0].nextU = *(u8 *)&value;
    value = subRingsTimer + 1;
    if (value > 31) {
        value = 0;
    }
    subRingsTimer = value;
    value /= 8;
    value *= 24;
    subCrosshairLists[0].nextV = *(u8 *)&value;
    value = subConeTimer + 1;
    if (value > 15) {
        value = 0;
    }
    subConeTimer = value;
    value /= 4;
    value = value * 24 + 129;
    subConeLists[0].nextV = *(u8 *)&value;
    tubeIndex = 0;
    do {
        myTubeState = playerTubes[tubeIndex];
        value = myTubeState & 0xffff;
        lampPictureValue = 32;
        grey = 0x66000000;
        if (myTubeState & 0x10000) {
            value = value * 255 / tubeLoadTime;
            value = 255 - value & 0xff;
            grey = value | value * 256 | value << 16 | 0x66000000;
            lampPictureValue = 24;
        } else if (myTubeState & 0x20000) {
            grey = 0x66ffffff;
            lampPictureValue = 16;
        }
    } while (subTubeParts[tubeIndex + 4].v = lampPictureValue, (++tubeIndex) < 4);
    secondsLeft = subTimeLeft;
    if (secondsLeft < 0) {
        secondsLeft = 0;
    }
    secondsLeft /= 60;
    value = secondsLeft / 600;
    thisDigit = value * 8 + 120;
    subTimerTenMinutesU = *(u8 *)&thisDigit;
    secondsLeft -= value * 600;
    value = secondsLeft / 60;
    thisDigit = value * 8 + 120;
    subTimerMinutesU = *(u8 *)&thisDigit;
    secondsLeft -= value * 60;
    value = secondsLeft / 10;
    thisDigit = value * 8 + 120;
    subTimerTenSecondsU = *(u8 *)&thisDigit;
    secondsLeft -= value * 10;
    thisDigit = secondsLeft * 8 + 120;
    subTimerSecondsU = *(u8 *)&thisDigit;
}

/* WHAT IT DOES: Shows the signs CONFLICT, MINE, WARNING and ALERT and sounds the warning.
 * HOW: The bits of the warnings choose the signs: 1 and 2 for the ground or the edge, 4 for a
 *      mine, 0x400 for an enemy that has been noticed, 0x800 for an enemy torpedo. Each sign
 *      adds its share to the loudness: 32, 42, 48 and 58, held at 127. The sound is started
 *      once and after that only its volume is set; it stops when no warning is left.
 * Entry: none; reads the bits of the warnings.
 * Exit: nothing; the loudness is kept for the music. */
/* @implements 0x00788B61 ff7 UpdateSubWarnings */
void UpdateSubWarnings(void)
{
    u8 loudness;
    int warnings;

    loudness = 0;
    warnings = subWarnings;
    if (warnings & 3) {
        subConflictSignPalette = 3;
        if (warnings & 2) {
            subConflictSignPalette = 1;
        }
        AddSubHudPicture(subConflictSignX + subHudCentreX, subConflictSignY + subHudCentreY, subConflictSignU, subConflictSignV, subConflictSignWidth, subConflictSignHeight, subConflictSignPalette, subConflictSignDepth, subSignLists[0].upperLeftList, (DrawingList *)subSignLists[0].upperRightList, (DrawingList *)subSignLists[0].lowerLeftList, (DrawingList *)subSignLists[0].lowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
        loudness += 32;
    }
    if (warnings & 4) {
        subSignLists[0].nextPalette = 1;
        AddSubHudPicture(subSignLists[0].nextX + subHudCentreX, subSignLists[0].nextY + subHudCentreY, subSignLists[0].nextU, subSignLists[0].nextV, subSignLists[0].nextWidth, subSignLists[0].nextHeight, subSignLists[0].nextPalette, subSignLists[0].nextDepth, subMineSignUpperLeftList, (DrawingList *)subMineSignUpperRightList, (DrawingList *)subMineSignLowerLeftList, (DrawingList *)subMineSignLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
        loudness += 42;
    }
    if (warnings & 0x400) {
        subWarningSignPalette = 3;
        AddSubHudPicture(subWarningSignX + subHudCentreX, subWarningSignY + subHudCentreY, subWarningSignU, subWarningSignV, subWarningSignWidth, subWarningSignHeight, subWarningSignPalette, subWarningSignDepth, subWarningSignUpperLeftList, (DrawingList *)subWarningSignUpperRightList, (DrawingList *)subWarningSignLowerLeftList, (DrawingList *)subWarningSignLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
        loudness += 48;
    }
    if (warnings & 0x800) {
        subAlertSignPalette = 3;
        AddSubHudPicture(subAlertSignX + subHudCentreX, subAlertSignY + subHudCentreY, subAlertSignU, subAlertSignV, subAlertSignWidth, subAlertSignHeight, subAlertSignPalette, subAlertSignDepth, subAlertSignUpperLeftList, (DrawingList *)subAlertSignUpperRightList, (DrawingList *)subAlertSignLowerLeftList, (DrawingList *)subAlertSignLowerRightList, -0x7f000001, -0x7f000001, -0x7f000001, -0x7f000001);
        loudness += 58;
    }
    if (loudness) {
        if (loudness > 127) {
            loudness = 127;
        }
        if (!subWarningSounds) {
            PlaySoundEffectAt(579, 64, loudness, 0);
            subWarningSounds = 1;
        } else {
            SetSoundEffectVolume(579, loudness);
        }
    } else if (subWarningSounds) {
        StopSoundEffect(579);
        subWarningSounds = 0;
    }
    subWarningVolume = loudness;
}

/* WHAT IT DOES: Makes the noise of the torpedoes near the player and sets the warnings about
 *      them.
 * HOW: Every running torpedo nearer than 320 counts with the square of its nearness for the
 *      volume, and with its side, left or right, for the balance. Both are averaged, limited,
 *      and sent as sound commands 166 and 174; without a torpedo the noise fades out. An enemy
 *      torpedo that runs, and one from behind that is after its target, each set a warning bit.
 * Entry: nothing.
 * Exit: nothing; the warning bits are set. */
/* @implements 0x00788E96 ff7 PlayTorpedoNoise */
void PlayTorpedoNoise(void)
{
    int side;
    int nearness;
    Torpedo *torpedoKept;
    int thisBalance;
    int slot;
    int volumeSum;
    int nearCount;

    torpedoKept = (Torpedo *)&torpedoes[0].x;
    nearCount = 0;
    volumeSum = nearCount;
    thisBalance = volumeSum;
    slot = 0;
    do {
        if (!(torpedoKept->state & 6)) {
        } else {
            if ((u32)torpedoKept >= (int)enemyTorpedoes) {
                subWarnings |= 0x800;
            }
            nearness = torpedoKept->playerDistance;
            nearness = 320 - nearness;
            if (nearness < 0) {
            } else {
                nearCount++;
                side = torpedoKept->playerAheadShare;
                if (side < -0x800 && torpedoKept->state & 2) {
                    subWarnings |= 0x200;
                }
                if (side < 0) {
                    side = -side;
                }
                side /= 4;
                side &= 0xfff;
                side = PsxCos(side) >> 1;
                if (torpedoKept->playerSideShare < 0) {
                    side = -side;
                }
                thisBalance += side * nearness;
                volumeSum += nearness * nearness;
            }
        }
    } while (*(int *)&torpedoKept += 200, (++slot) < 32);
    if (nearCount) {
        thisBalance /= 256;
        volumeSum /= 256;
        thisBalance /= nearCount;
        volumeSum /= nearCount;
        thisBalance /= 32;
        volumeSum /= 4;
        if (thisBalance < -64) {
            thisBalance = -64;
        }
        if (thisBalance > 63) {
            thisBalance = 63;
        }
        if (volumeSum > 127) {
            volumeSum = 127;
        }
        if (!volumeSum) {
            volumeSum = 1;
        }
        thisBalance += 64;
        RunSoundCommand(166, 2, volumeSum, 0, 0, 0, 0, 0, 0);
        RunSoundCommand(174, 2, thisBalance, 0, 0, 0, 0, 0, 0);
    } else {
        RunSoundCommand(166, 8, 1, 0, 0, 0, 0, 0, 0);
        RunSoundCommand(174, 2, 64, 0, 0, 0, 0, 0, 0);
    }
}

/* WHAT IT DOES: Makes the engine noise of the enemy submarines near the player and sets the
 *      warnings about them.
 * HOW: Every live enemy nearer than 320 counts with the square of its nearness for the volume,
 *      and with its side, left or right, for the balance. Both are averaged, limited, and sent
 *      as sound commands 165 and 173. An alerted enemy, and one behind the player that faces
 *      it, each set a warning bit.
 * Entry: nothing.
 * Exit: nothing; the warning bits are set. */
/* @implements 0x007890DF ff7 PlayEnemySubNoise */
void PlayEnemySubNoise(void)
{
    int side;
    int nearness;
    int curBalance;
    int loudness;
    int nearCount;
    EnemySub *theEnemy;

    theEnemy = (EnemySub *)enemySubs;
    nearCount = 0;
    loudness = nearCount;
    curBalance = loudness;
    do {
        if (!(theEnemy->flags & 3)) {
        } else {
            if (theEnemy->alert & 0xf00) {
                subWarnings |= 0x400;
            }
            nearness = theEnemy->distance;
            nearness = 320 - nearness;
            if (nearness < 0) {
            } else {
                nearCount++;
                side = theEnemy->aheadShare;
                if (side < -0x800 && theEnemy->flags & 8) {
                    subWarnings |= 0x100;
                }
                if (side < 0) {
                    side = -side;
                }
                side /= 4;
                side &= 0xfff;
                side = PsxCos(side) >> 1;
                if (theEnemy->sideShare < 0) {
                    side = -side;
                }
                curBalance += side * nearness;
                loudness += nearness * nearness;
            }
        }
    } while ((u32)(*(int *)&theEnemy += 112) < (u32)seaMapFive);
    if (nearCount) {
        curBalance /= 256;
        loudness /= 256;
        curBalance /= nearCount;
        loudness /= nearCount;
        curBalance /= 32;
        loudness /= 4;
        if (curBalance < -64) {
            curBalance = -64;
        }
        if (curBalance > 63) {
            curBalance = 63;
        }
    }
    curBalance += 64;
    loudness += 24;
    if (loudness > 127) {
        loudness = 127;
    }
    RunSoundCommand(165, 2, loudness, 0, 0, 0, 0, 0, 0);
    RunSoundCommand(173, 2, curBalance, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Chooses the help panel for the stage and sets the digits for the number of all
 *      enemies.
 * HOW: The stage of the story takes the left one of the two panels in the picture, every other
 *      stage the right one. The number of enemies is cut into tens and ones, each 16 dots wide
 *      in the picture.
 * Entry: none; reads the number of the stage and of the enemies.
 * Exit: nothing. */
/* @implements 0x007892D8 ff7 PrepareSubTexts */
void PrepareSubTexts(void)
{
    int digit;
    int total;
    u8 thisPanelV;
    u8 thisPanelU;

    if (!subStage) {
        thisPanelU = 0;
        thisPanelV = 96;
    } else {
        thisPanelU = 128;
        thisPanelV = 96;
    }
    subHelpPanelU = thisPanelU;
    subHelpPanelV = thisPanelV;
    total = enemySubTotal;
    digit = total / 10;
    subTargetLetter10U = (u8)(digit * 16);
    digit = total - digit * 10;
    subTargetLetter11U = (u8)(digit * 16);
}

/* WHAT IT DOES: Works out how far the picture is shaken in this frame, after a hit or a crash.
 * HOW: Two angles, one for each direction, grow by fixed steps, or begin anew when that is
 *      asked for. Their sines times the strength of the shaking give the shift of the middle of
 *      the picture. Then the strength dies down to 0.
 * Entry: nothing.
 * Exit: nothing; the shift is kept for the next frame. */
/* @implements 0x0078935E ff7 ShakeSubPicture */
void ShakeSubPicture(void)
{
    int heightShift;
    int shiftX;

    if (subShakeRestart) {
        if (!subShake) {
            subShakeAngleX = subShakeStartX;
            subShakeAngleY = subShakeStartY;
        }
        subShake = subShakeStep;
        subShakeRestart = 0;
    } else {
        subShakeAngleX = subShakeAngleX + subShakeTurnX & 0xfff;
        subShakeAngleY = subShakeAngleY + subShakeTurnY & 0xfff;
    }
    shiftX = PsxSin(subShakeAngleX);
    shiftX = subShake * shiftX / 0x1000;
    shiftX >>= 8;
    subPictureShiftX = shiftX;
    heightShift = PsxSin(subShakeAngleY);
    heightShift = subShake * heightShift / 0x1000;
    heightShift >>= 8;
    subPictureShiftY = heightShift;
    subShake += subShakeFade;
    if (subShake < 0) {
        subShake = 0;
    }
}

/* WHAT IT DOES: Works out the score of a stage and sets its five digits.
 * HOW: The score is the strength taken from the enemies, plus the strength left to the player,
 *      plus the time left when the stage was won, less 100 for each torpedo that missed. It is
 *      held between 0 and 99,999. Zeros in front are replaced by sign 14, an empty place, but
 *      the last digit is always shown.
 * Entry: nothing.
 * Exit: nothing; the digits of the text SCORE are set. */
/* @implements 0x00789485 ff7 SetSubScoreDigits */
void SetSubScoreDigits(void)
{
    int leading;
    int theDigit;
    int digitPicture;
    int hullLeft;
    EnemySubHalf *enemyHalf;
    int score;

    hullLeft = 0;
    enemyHalf = (EnemySubHalf *)enemySubs;
    do {
        if (enemyHalf->flags & 3) {
            hullLeft += enemyHalf->hull;
        }
        enemyHalf += 2;
    } while ((u32)enemyHalf < (int)seaMapFive);
    score = enemyHullTotal - hullLeft;
    score += playerSubHull;
    score += subTimeBonus;
    score -= torpedoesMissed * 100;
    if (score < 0) {
        score = 0;
    }
    if (score > 0x1869f) {
        score = 0x1869f;
    }
    leading = 1;
    theDigit = score / 0x2710;
    digitPicture = theDigit;
    if (!digitPicture && leading == 1) {
        digitPicture = 14;
    } else {
        leading = 0;
    }
    subScoreLetter6U = (u8)(digitPicture * 16);
    score -= theDigit * 0x2710;
    theDigit = score / 1000;
    digitPicture = theDigit;
    if (!digitPicture && leading == 1) {
        digitPicture = 14;
    } else {
        leading = 0;
    }
    subScoreLetter7U = (u8)(digitPicture * 16);
    score -= theDigit * 1000;
    theDigit = score / 100;
    digitPicture = theDigit;
    if (!digitPicture && leading == 1) {
        digitPicture = 14;
    } else {
        leading = 0;
    }
    subScoreLetter8U = (u8)(digitPicture * 16);
    score -= theDigit * 100;
    theDigit = score / 10;
    digitPicture = theDigit;
    if (!digitPicture && leading == 1) {
        digitPicture = 14;
    } else {
        leading = 0;
    }
    subScoreLetter9U = (u8)(digitPicture * 16);
    theDigit = score - theDigit * 10;
    subScoreLetter10U = (u8)(theDigit * 16);
}

/* WHAT IT DOES: Sets the digits for the number of enemies the player has sunk.
 * HOW: Adds the enemies on the ground and those that still sink, and cuts the number into tens
 *      and ones.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00789679 ff7 SetSubTargetDigits */
void SetSubTargetDigits(void)
{
    int digit;
    int thisSunk;

    thisSunk = enemySubsSunk + enemySubsSinking;
    digit = thisSunk / 10;
    subTargetLetter7U = (u8)(digit * 16);
    digit = thisSunk - digit * 10;
    subTargetLetter8U = (u8)(digit * 16);
}

/* WHAT IT DOES: Keeps which answer is chosen at the question whether to quit.
 * HOW: 0 chooses N, any other number Y.
 * Entry: 0 for N.
 * Exit: nothing; the choice is kept for the drawing. */
/* @implements 0x007896D0 ff7 SetSubQuitAnswer */
void SetSubQuitAnswer(int answerIsYes)
{
    int answer;

    if (!answerIsYes) {
        subQuitAnswerIsNo = 1;
        answer = subQuitAnswerIsNo;
    } else {
        subQuitAnswerIsNo = 0;
        answer = subQuitAnswerIsNo;
    }
}

/* WHAT IT DOES: Fills the records of all parts of the submarine game's display: place, size,
 *      picture, palette, depth and drawing lists.
 * HOW: Places count from the middle of the screen in dots of the full screen; sizes and places
 *      in the picture count in dots of the picture. On a small screen, where each picture is
 *      one piece, the first list is replaced by the one with the whole picture and the other
 *      three are cleared.
 * Entry: none; the drawing lists have to be there.
 * Exit: nothing; the records are filled. */
/* @implements 0x00789705 ff7 SetUpSubHud */
void SetUpSubHud(void)
{
    int scoreLetter;
    int targetIndex;
    int quitIndex;
    int thePauseLetter;
    int limitLetter;
    int theIncompleteLetter;
    int myCompleteLetter;
    int timerIndex;
    int lamp;
    int theConePart;
    int ringIndex;
    int pulseIndex;
    int ownCompassPart;
    int speedDigit;
    int depthDigitNow;
    int trimIndex;
    int speedPart;
    int depthMark;
    int signIndexHere;
    int screenSize;

    subTrimPaletteWanted = 0;
    screenSize = ReadScreenSizeMode();
    subConflictSignX = 0xff2c;
    subConflictSignY = 0xff2a;
    subConflictSignWidth = 62;
    subConflictSignHeight = 13;
    subConflictSignU = 0;
    subConflictSignV = 208;
    subConflictSignPalette = 0;
    subConflictSignDepth = 0x3c23d70a;
    subSignLists[0].upperLeftList = (DrawingList *)subHudUpperLeftList;
    subSignLists[0].upperRightList = subHudUpperRightList;
    subSignLists[0].lowerLeftList = subHudLowerLeftList;
    subSignLists[0].lowerRightList = subHudLowerRightList;
    subSignLists[0].nextX = 144;
    subSignLists[0].nextY = 0xff2a;
    subSignLists[0].nextWidth = 34;
    subSignLists[0].nextHeight = 13;
    subSignLists[0].nextU = 0;
    subSignLists[0].nextV = 192;
    subSignLists[0].nextPalette = 0;
    subSignLists[0].nextDepth = 0x3c23d70a;
    subMineSignUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subMineSignUpperRightList = subHudUpperRightList;
    subMineSignLowerLeftList = subHudLowerLeftList;
    subMineSignLowerRightList = subHudLowerRightList;
    subWarningSignX = 0xffc2;
    subWarningSignY = 0xff2e;
    subWarningSignWidth = 62;
    subWarningSignHeight = 13;
    subWarningSignU = 0;
    subWarningSignV = 224;
    subWarningSignPalette = 0;
    subWarningSignDepth = 0x3c23d70a;
    subWarningSignUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subWarningSignUpperRightList = subHudUpperRightList;
    subWarningSignLowerLeftList = subHudLowerLeftList;
    subWarningSignLowerRightList = subHudLowerRightList;
    subAlertSignX = 0xffc8;
    subAlertSignY = 0xff4a;
    subAlertSignWidth = 55;
    subAlertSignHeight = 13;
    subAlertSignU = 64;
    subAlertSignV = 224;
    subAlertSignPalette = 0;
    subAlertSignDepth = 0x3c23d70a;
    subAlertSignUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subAlertSignUpperRightList = subHudUpperRightList;
    subAlertSignLowerLeftList = subHudLowerLeftList;
    subAlertSignLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        for (signIndexHere = 0; signIndexHere < 4; signIndexHere++) {
            subSignLists[signIndexHere].upperLeftList = (DrawingList *)subHudWholeList;
            subSignLists[signIndexHere].upperRightList = 0;
            subSignLists[signIndexHere].lowerLeftList = 0;
            subSignLists[signIndexHere].lowerRightList = 0;
        }
    }
    subDepthTitleX = 0xff00;
    subDepthTitleY = 0xff12;
    subDepthTitleWidth = 27;
    subDepthTitleHeight = 9;
    subDepthTitleU = 176;
    subDepthTitleV = 0;
    subDepthTitlePalette = 0;
    subDepthTitleDepth = 0x3c23d70a;
    subDepthTitleUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subDepthTitleUpperRightList = subHudUpperRightList;
    subDepthTitleLowerLeftList = subHudLowerLeftList;
    subDepthTitleLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        subDepthTitleUpperLeftList = (DrawingList *)subHudWholeList;
        subDepthTitleUpperRightList = 0;
        subDepthTitleLowerLeftList = 0;
        subDepthTitleLowerRightList = 0;
    }
    subDepthMarkTopX = 0xff12;
    subDepthMarkTopY = 0xff30;
    subDepthMarkTopWidth = 10;
    subDepthMarkTopHeight = 5;
    subDepthMarkTopU = 176;
    subDepthMarkTopV = 32;
    subDepthMarkTopPalette = 0;
    subDepthMarkTopDepth = 0x3c23d70a;
    subDepthScaleLists[0].upperLeftList = (DrawingList *)subHudUpperLeftList;
    subDepthScaleLists[0].upperRightList = subHudUpperRightList;
    subDepthScaleLists[0].lowerLeftList = subHudLowerLeftList;
    subDepthScaleLists[0].lowerRightList = subHudLowerRightList;
    subDepthScaleLists[0].nextX = 0xff26;
    subDepthScaleLists[0].nextY = 0xff34;
    subDepthScaleLists[0].nextWidth = 2;
    subDepthScaleLists[0].nextHeight = 32;
    subDepthScaleLists[0].nextU = 176;
    subDepthScaleLists[0].nextV = 64;
    subDepthScaleLists[0].nextPalette = 0;
    subDepthScaleLists[0].nextDepth = 0x3c23d70a;
    subDepthScaleOneUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subDepthScaleOneUpperRightList = subHudUpperRightList;
    subDepthScaleOneLowerLeftList = subHudLowerLeftList;
    subDepthScaleOneLowerRightList = subHudLowerRightList;
    subDepthScaleTwoX = 0xff26;
    subDepthScaleTwoY = 0xff74;
    subDepthScaleTwoWidth = 2;
    subDepthScaleTwoHeight = 32;
    subDepthScaleTwoU = 176;
    subDepthScaleTwoV = 64;
    subDepthScaleTwoPalette = 0;
    subDepthScaleTwoDepth = 0x3c23d70a;
    subDepthScaleTwoUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subDepthScaleTwoUpperRightList = subHudUpperRightList;
    subDepthScaleTwoLowerLeftList = subHudLowerLeftList;
    subDepthScaleTwoLowerRightList = subHudLowerRightList;
    subDepthScaleThreeX = 0xff26;
    subDepthScaleThreeY = 0xffb4;
    subDepthScaleThreeWidth = 2;
    subDepthScaleThreeHeight = 32;
    subDepthScaleThreeU = 192;
    subDepthScaleThreeV = 64;
    subDepthScaleThreePalette = 0;
    subDepthScaleThreeDepth = 0x3c23d70a;
    subDepthScaleThreeUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subDepthScaleThreeUpperRightList = subHudUpperRightList;
    subDepthScaleThreeLowerLeftList = subHudLowerLeftList;
    subDepthScaleThreeLowerRightList = subHudLowerRightList;
    subDepthScaleFourX = 0xff26;
    subDepthScaleFourY = 0xfff4;
    subDepthScaleFourWidth = 2;
    subDepthScaleFourHeight = 24;
    subDepthScaleFourU = 200;
    subDepthScaleFourV = 64;
    subDepthScaleFourPalette = 0;
    subDepthScaleFourDepth = 0x3c23d70a;
    subDepthScaleFourUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subDepthScaleFourUpperRightList = subHudUpperRightList;
    subDepthScaleFourLowerLeftList = subHudLowerLeftList;
    subDepthScaleFourLowerRightList = subHudLowerRightList;
    subDepthMarkMiddleX = 0xff02;
    subDepthMarkMiddleY = 0xffb4;
    subDepthMarkMiddleWidth = 18;
    subDepthMarkMiddleHeight = 5;
    subDepthMarkMiddleU = 176;
    subDepthMarkMiddleV = 40;
    subDepthMarkMiddlePalette = 0;
    subDepthMarkMiddleDepth = 0x3c23d70a;
    subDepthMarkMiddleUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subDepthMarkMiddleUpperRightList = subHudUpperRightList;
    subDepthMarkMiddleLowerLeftList = subHudLowerLeftList;
    subDepthMarkMiddleLowerRightList = subHudLowerRightList;
    subDepthMarkBottomX = 0xfefc;
    subDepthMarkBottomY = 32;
    subDepthMarkBottomWidth = 23;
    subDepthMarkBottomHeight = 16;
    subDepthMarkBottomU = 176;
    subDepthMarkBottomV = 48;
    subDepthMarkBottomPalette = 0;
    subDepthMarkBottomDepth = 0x3c23d70a;
    subDepthMarkBottomUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subDepthMarkBottomUpperRightList = subHudUpperRightList;
    subDepthMarkBottomLowerLeftList = subHudLowerLeftList;
    subDepthMarkBottomLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        for (depthMark = 0; depthMark < 7; depthMark++) {
            subDepthScaleLists[depthMark].upperLeftList = (DrawingList *)subHudWholeList;
            subDepthScaleLists[depthMark].upperRightList = 0;
            subDepthScaleLists[depthMark].lowerLeftList = 0;
            subDepthScaleLists[depthMark].lowerRightList = 0;
        }
    }
    subSpeedTitleX = 200;
    subSpeedTitleY = 0xff12;
    subSpeedTitleWidth = 27;
    subSpeedTitleHeight = 9;
    subSpeedTitleU = 208;
    subSpeedTitleV = 0;
    subSpeedTitlePalette = 0;
    subSpeedTitleDepth = 0x3c23d70a;
    subSpeedTitleUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subSpeedTitleUpperRightList = subHudUpperRightList;
    subSpeedTitleLowerLeftList = subHudLowerLeftList;
    subSpeedTitleLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        subSpeedTitleUpperLeftList = (DrawingList *)subHudWholeList;
        subSpeedTitleUpperRightList = 0;
        subSpeedTitleLowerLeftList = 0;
        subSpeedTitleLowerRightList = 0;
    }
    subForwardMarkX = 220;
    subForwardMarkY = 0xff30;
    subForwardMarkWidth = 36;
    subForwardMarkHeight = 5;
    subForwardMarkU = 208;
    subForwardMarkV = 32;
    subForwardMarkPalette = 0;
    subForwardMarkDepth = 0x3c23d70a;
    subSpeedScaleLists[0].upperLeftList = (DrawingList *)subHudUpperLeftList;
    subSpeedScaleLists[0].upperRightList = subHudUpperRightList;
    subSpeedScaleLists[0].lowerLeftList = subHudLowerLeftList;
    subSpeedScaleLists[0].lowerRightList = subHudLowerRightList;
    subSpeedScaleLists[0].nextX = 216;
    subSpeedScaleLists[0].nextY = 0xff34;
    subSpeedScaleLists[0].nextWidth = 2;
    subSpeedScaleLists[0].nextHeight = 32;
    subSpeedScaleLists[0].nextU = 208;
    subSpeedScaleLists[0].nextV = 64;
    subSpeedScaleLists[0].nextPalette = 0;
    subSpeedScaleLists[0].nextDepth = 0x3c23d70a;
    subSpeedScaleOneUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subSpeedScaleOneUpperRightList = subHudUpperRightList;
    subSpeedScaleOneLowerLeftList = subHudLowerLeftList;
    subSpeedScaleOneLowerRightList = subHudLowerRightList;
    subSpeedScaleTwoX = 216;
    subSpeedScaleTwoY = 0xff74;
    subSpeedScaleTwoWidth = 2;
    subSpeedScaleTwoHeight = 32;
    subSpeedScaleTwoU = 208;
    subSpeedScaleTwoV = 64;
    subSpeedScaleTwoPalette = 0;
    subSpeedScaleTwoDepth = 0x3c23d70a;
    subSpeedScaleTwoUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subSpeedScaleTwoUpperRightList = subHudUpperRightList;
    subSpeedScaleTwoLowerLeftList = subHudLowerLeftList;
    subSpeedScaleTwoLowerRightList = subHudLowerRightList;
    subSpeedScaleThreeX = 216;
    subSpeedScaleThreeY = 0xffb4;
    subSpeedScaleThreeWidth = 2;
    subSpeedScaleThreeHeight = 32;
    subSpeedScaleThreeU = 208;
    subSpeedScaleThreeV = 64;
    subSpeedScaleThreePalette = 0;
    subSpeedScaleThreeDepth = 0x3c23d70a;
    subSpeedScaleThreeUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subSpeedScaleThreeUpperRightList = subHudUpperRightList;
    subSpeedScaleThreeLowerLeftList = subHudLowerLeftList;
    subSpeedScaleThreeLowerRightList = subHudLowerRightList;
    subSpeedScaleFourX = 216;
    subSpeedScaleFourY = 0xfff4;
    subSpeedScaleFourWidth = 2;
    subSpeedScaleFourHeight = 32;
    subSpeedScaleFourU = 208;
    subSpeedScaleFourV = 64;
    subSpeedScaleFourPalette = 0;
    subSpeedScaleFourDepth = 0x3c23d70a;
    subSpeedScaleFourUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subSpeedScaleFourUpperRightList = subHudUpperRightList;
    subSpeedScaleFourLowerLeftList = subHudLowerLeftList;
    subSpeedScaleFourLowerRightList = subHudLowerRightList;
    subStopMarkX = 220;
    subStopMarkY = 0xffb0;
    subStopMarkWidth = 22;
    subStopMarkHeight = 5;
    subStopMarkU = 208;
    subStopMarkV = 40;
    subStopMarkPalette = 0;
    subStopMarkDepth = 0x3c23d70a;
    subStopMarkUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subStopMarkUpperRightList = subHudUpperRightList;
    subStopMarkLowerLeftList = subHudLowerLeftList;
    subStopMarkLowerRightList = subHudLowerRightList;
    subBackwardMarkX = 216;
    subBackwardMarkY = 48;
    subBackwardMarkWidth = 42;
    subBackwardMarkHeight = 5;
    subBackwardMarkU = 208;
    subBackwardMarkV = 48;
    subBackwardMarkPalette = 0;
    subBackwardMarkDepth = 0x3c23d70a;
    subBackwardMarkUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subBackwardMarkUpperRightList = subHudUpperRightList;
    subBackwardMarkLowerLeftList = subHudLowerLeftList;
    subBackwardMarkLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        for (speedPart = 0; speedPart < 7; speedPart++) {
            subSpeedScaleLists[speedPart].upperLeftList = (DrawingList *)subHudWholeList;
            subSpeedScaleLists[speedPart].upperRightList = 0;
            subSpeedScaleLists[speedPart].lowerLeftList = 0;
            subSpeedScaleLists[speedPart].lowerRightList = 0;
        }
    }
    subTrimTitleX = 0xff30;
    subTrimTitleY = 0xffb4;
    subTrimTitleWidth = 22;
    subTrimTitleHeight = 5;
    subTrimTitleU = 216;
    subTrimTitleV = 16;
    subTrimTitlePalette = subTrimPaletteWanted;
    subTrimTitleDepth = 0x3c23d70a;
    subTrimLists[0].upperLeftList = (DrawingList *)subHudUpperLeftList;
    subTrimLists[0].upperRightList = subHudUpperRightList;
    subTrimLists[0].lowerLeftList = subHudLowerLeftList;
    subTrimLists[0].lowerRightList = subHudLowerRightList;
    subTrimLists[0].nextX = 0xff2c;
    subTrimLists[0].nextY = 0xff78;
    subTrimLists[0].nextWidth = 2;
    subTrimLists[0].nextHeight = 32;
    subTrimLists[0].nextU = 208;
    subTrimLists[0].nextV = 64;
    subTrimLists[0].nextPalette = 0;
    subTrimLists[0].nextDepth = 0x3c23d70a;
    subTrimScaleUpperUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTrimScaleUpperUpperRightList = subHudUpperRightList;
    subTrimScaleUpperLowerLeftList = subHudLowerLeftList;
    subTrimScaleUpperLowerRightList = subHudLowerRightList;
    subTrimScaleLowerX = 0xff2c;
    subTrimScaleLowerY = 0xffb8;
    subTrimScaleLowerWidth = 2;
    subTrimScaleLowerHeight = 33;
    subTrimScaleLowerU = 208;
    subTrimScaleLowerV = 64;
    subTrimScaleLowerPalette = 0;
    subTrimScaleLowerDepth = 0x3c23d70a;
    subTrimScaleLowerUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTrimScaleLowerUpperRightList = subHudUpperRightList;
    subTrimScaleLowerLowerLeftList = subHudLowerLeftList;
    subTrimScaleLowerLowerRightList = subHudLowerRightList;
    subTrimPointerX = 0xff30;
    subTrimPointerY = 0xffb0;
    subTrimPointerWidth = 5;
    subTrimPointerHeight = 9;
    subTrimPointerU = 176;
    subTrimPointerV = 17;
    subTrimPointerPalette = 0;
    subTrimPointerDepth = 0x3c23d70a;
    subTrimPointerUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTrimPointerUpperRightList = subHudUpperRightList;
    subTrimPointerLowerLeftList = subHudLowerLeftList;
    subTrimPointerLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        for (trimIndex = 0; trimIndex < 4; trimIndex++) {
            subTrimLists[trimIndex].upperLeftList = (DrawingList *)subHudWholeList;
            subTrimLists[trimIndex].upperRightList = 0;
            subTrimLists[trimIndex].lowerLeftList = 0;
            subTrimLists[trimIndex].lowerRightList = 0;
        }
    }
    subDepthPointerX = 0xfeea;
    subDepthPointerY = 0xff2a;
    subDepthPointerWidth = 30;
    subDepthPointerHeight = 11;
    subDepthPointerU = 182;
    subDepthPointerV = 16;
    subDepthPointerPalette = 0;
    subDepthPointerDepth = 0x3ba3d70a;
    subDepthPointerUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subDepthPointerUpperRightList = subMarkerUpperRightList;
    subDepthPointerLowerLeftList = subMarkerLowerLeftList;
    subDepthPointerLowerRightList = subMarkerLowerRightList;
    if (screenSize != 2) {
        subDepthPointerUpperLeftList = (DrawingList *)subMarkerWholeList;
        subDepthPointerUpperRightList = 0;
        subDepthPointerLowerLeftList = 0;
        subDepthPointerLowerRightList = 0;
    }
    subDepthThousandsX = 0xfef2;
    subDepthThousandsY = 0xff30;
    subDepthThousandsWidth = 4;
    subDepthThousandsHeight = 5;
    subDepthThousandsU = 200;
    subDepthThousandsV = 56;
    subDepthThousandsPalette = 0;
    subDepthThousandsDepth = 0x3ba3d70a;
    subDepthDigitLists[0].upperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subDepthDigitLists[0].upperRightList = subMarkerUpperRightList;
    subDepthDigitLists[0].lowerLeftList = subMarkerLowerLeftList;
    subDepthDigitLists[0].lowerRightList = subMarkerLowerRightList;
    subDepthDigitLists[0].nextX = 0xfefa;
    subDepthDigitLists[0].nextY = 0xff30;
    subDepthDigitLists[0].nextWidth = 4;
    subDepthDigitLists[0].nextHeight = 5;
    subDepthDigitLists[0].nextU = 200;
    subDepthDigitLists[0].nextV = 56;
    subDepthDigitLists[0].nextPalette = 0;
    subDepthDigitLists[0].nextDepth = 0x3ba3d70a;
    subDepthHundredsUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subDepthHundredsUpperRightList = subMarkerUpperRightList;
    subDepthHundredsLowerLeftList = subMarkerLowerLeftList;
    subDepthHundredsLowerRightList = subMarkerLowerRightList;
    subDepthTensX = 0xff02;
    subDepthTensY = 0xff30;
    subDepthTensWidth = 4;
    subDepthTensHeight = 5;
    subDepthTensU = 200;
    subDepthTensV = 56;
    subDepthTensPalette = 0;
    subDepthTensDepth = 0x3ba3d70a;
    subDepthTensUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subDepthTensUpperRightList = subMarkerUpperRightList;
    subDepthTensLowerLeftList = subMarkerLowerLeftList;
    subDepthTensLowerRightList = subMarkerLowerRightList;
    subDepthOnesX = 0xff0a;
    subDepthOnesY = 0xff30;
    subDepthOnesWidth = 4;
    subDepthOnesHeight = 5;
    subDepthOnesU = 200;
    subDepthOnesV = 56;
    subDepthOnesPalette = 0;
    subDepthOnesDepth = 0x3ba3d70a;
    subDepthOnesUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subDepthOnesUpperRightList = subMarkerUpperRightList;
    subDepthOnesLowerLeftList = subMarkerLowerLeftList;
    subDepthOnesLowerRightList = subMarkerLowerRightList;
    if (screenSize != 2) {
        for (depthDigitNow = 0; depthDigitNow < 4; depthDigitNow++) {
            subDepthDigitLists[depthDigitNow].upperLeftList = (DrawingList *)subMarkerWholeList;
            subDepthDigitLists[depthDigitNow].upperRightList = 0;
            subDepthDigitLists[depthDigitNow].lowerLeftList = 0;
            subDepthDigitLists[depthDigitNow].lowerRightList = 0;
        }
    }
    subSpeedPointerX = 220;
    subSpeedPointerY = 0xffaa;
    subSpeedPointerWidth = 29;
    subSpeedPointerHeight = 11;
    subSpeedPointerU = 176;
    subSpeedPointerV = 16;
    subSpeedPointerPalette = 0;
    subSpeedPointerDepth = 0x3ba3d70a;
    subSpeedPointerUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subSpeedPointerUpperRightList = subMarkerUpperRightList;
    subSpeedPointerLowerLeftList = subMarkerLowerLeftList;
    subSpeedPointerLowerRightList = subMarkerLowerRightList;
    if (screenSize != 2) {
        subSpeedPointerUpperLeftList = (DrawingList *)subMarkerWholeList;
        subSpeedPointerUpperRightList = 0;
        subSpeedPointerLowerLeftList = 0;
        subSpeedPointerLowerRightList = 0;
    }
    subSpeedSignX = 240;
    subSpeedSignY = 0xffb0;
    subSpeedSignWidth = 4;
    subSpeedSignHeight = 5;
    subSpeedSignU = 248;
    subSpeedSignV = 56;
    subSpeedSignPalette = 0;
    subSpeedSignDepth = 0;
    subSpeedDigitLists[0].upperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subSpeedDigitLists[0].upperRightList = subMarkerUpperRightList;
    subSpeedDigitLists[0].lowerLeftList = subMarkerLowerLeftList;
    subSpeedDigitLists[0].lowerRightList = subMarkerLowerRightList;
    subSpeedDigitLists[0].nextX = 248;
    subSpeedDigitLists[0].nextY = 0xffb0;
    subSpeedDigitLists[0].nextWidth = 4;
    subSpeedDigitLists[0].nextHeight = 5;
    subSpeedDigitLists[0].nextU = 200;
    subSpeedDigitLists[0].nextV = 56;
    subSpeedDigitLists[0].nextPalette = 0;
    subSpeedDigitLists[0].nextDepth = 0;
    subSpeedHundredsUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subSpeedHundredsUpperRightList = subMarkerUpperRightList;
    subSpeedHundredsLowerLeftList = subMarkerLowerLeftList;
    subSpeedHundredsLowerRightList = subMarkerLowerRightList;
    subSpeedTensX = 256;
    subSpeedTensY = 0xffb0;
    subSpeedTensWidth = 4;
    subSpeedTensHeight = 5;
    subSpeedTensU = 200;
    subSpeedTensV = 56;
    subSpeedTensPalette = 0;
    subSpeedTensDepth = 0;
    subSpeedTensUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subSpeedTensUpperRightList = subMarkerUpperRightList;
    subSpeedTensLowerLeftList = subMarkerLowerLeftList;
    subSpeedTensLowerRightList = subMarkerLowerRightList;
    subSpeedOnesX = 264;
    subSpeedOnesY = 0xffb0;
    subSpeedOnesWidth = 4;
    subSpeedOnesHeight = 5;
    subSpeedOnesU = 200;
    subSpeedOnesV = 56;
    subSpeedOnesPalette = 0;
    subSpeedOnesDepth = 0;
    subSpeedOnesUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subSpeedOnesUpperRightList = subMarkerUpperRightList;
    subSpeedOnesLowerLeftList = subMarkerLowerLeftList;
    subSpeedOnesLowerRightList = subMarkerLowerRightList;
    if (screenSize != 2) {
        for (speedDigit = 0; speedDigit < 4; speedDigit++) {
            subSpeedDigitLists[speedDigit].upperLeftList = (DrawingList *)subMarkerWholeList;
            subSpeedDigitLists[speedDigit].upperRightList = 0;
            subSpeedDigitLists[speedDigit].lowerLeftList = 0;
            subSpeedDigitLists[speedDigit].lowerRightList = 0;
        }
    }
    subCompassFirstX = 0xff83;
    subCompassFirstY = 0xff11;
    subCompassFirstWidth = 125;
    subCompassFirstHeight = 9;
    subCompassFirstU = 0;
    subCompassFirstV = 241;
    subCompassFirstPalette = 0;
    subCompassFirstDepth = 0x3c23d70a;
    subCompassLists[0].upperLeftList = (DrawingList *)subHudUpperLeftList;
    subCompassLists[0].upperRightList = subHudUpperRightList;
    subCompassLists[0].lowerLeftList = subHudLowerLeftList;
    subCompassLists[0].lowerRightList = subHudLowerRightList;
    subCompassLists[0].nextX = 0xff83;
    subCompassLists[0].nextY = 0xff11;
    subCompassLists[0].nextWidth = 125;
    subCompassLists[0].nextHeight = 9;
    subCompassLists[0].nextU = 0;
    subCompassLists[0].nextV = 241;
    subCompassLists[0].nextPalette = 0;
    subCompassLists[0].nextDepth = 0x3c23d70a;
    subCompassSecondUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subCompassSecondUpperRightList = subHudUpperRightList;
    subCompassSecondLowerLeftList = subHudLowerLeftList;
    subCompassSecondLowerRightList = subHudLowerRightList;
    subCompassFrameX = 0xff82;
    subCompassFrameY = 0xff10;
    subCompassFrameWidth = 127;
    subCompassFrameHeight = 13;
    subCompassFrameU = 0;
    subCompassFrameV = 0;
    subCompassFramePalette = 0;
    subCompassFrameDepth = 0x3c23d70a;
    subCompassFrameUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subCompassFrameUpperRightList = subHudUpperRightList;
    subCompassFrameLowerLeftList = subHudLowerLeftList;
    subCompassFrameLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        for (ownCompassPart = 0; ownCompassPart < 3; ownCompassPart++) {
            subCompassLists[ownCompassPart].upperLeftList = (DrawingList *)subHudWholeList;
            subCompassLists[ownCompassPart].upperRightList = 0;
            subCompassLists[ownCompassPart].lowerLeftList = 0;
            subCompassLists[ownCompassPart].lowerRightList = 0;
        }
    }
    subHullBarX = -126;
    subHullBarY = 150;
    subHullBarWidth = 127;
    subHullBarHeight = 11;
    subHullBarTopLeftColour = -0x10000;
    subHullBarBottomLeftColour = -0x10000;
    subHullBarTopRightColour = -0xff0100;
    subHullBarBottomRightColour = -0xff0100;
    subHullBarPalette = 0;
    subHullBarDepth = 0x3c23d70a;
    subHullBarGridX = 0xff7e;
    subHullBarGridY = 146;
    subHullBarGridWidth = 131;
    subHullBarGridHeight = 15;
    subHullBarGridU = 0;
    subHullBarGridV = 16;
    subHullBarGridPalette = 0;
    subHullBarGridDepth = 0x3c23d70a;
    subHullBarGridUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subHullBarGridUpperRightList = subHudUpperRightList;
    subHullBarGridLowerLeftList = subHudLowerLeftList;
    subHullBarGridLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        subHullBarGridUpperLeftList = (DrawingList *)subHudWholeList;
        subHullBarGridUpperRightList = 0;
        subHullBarGridLowerLeftList = 0;
        subHullBarGridLowerRightList = 0;
    }
    *(u8 *)subWaveShapes = 0;
    subWaveShapeOneV = 106;
    subWaveShapeTwoU = 0;
    subWaveShapeTwoV = 132;
    subWaveShapeThreeU = 0;
    subWaveShapeThreeV = 158;
    subWaveShapeFourU = 48;
    subWaveShapeFourV = 106;
    subWaveShapeFiveU = 48;
    subWaveShapeFiveV = 132;
    subWaveShapeSixU = 48;
    subWaveShapeSixV = 158;
    subWaveScreenX = 168;
    subWaveScreenY = 82;
    subWaveScreenWidth = 43;
    subWaveScreenHeight = 43;
    subWaveScreenU = 96;
    subWaveScreenV = 32;
    subWaveScreenPalette = 0;
    subWaveScreenDepth = 0x3c23d70a;
    subWaveScreenUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subWaveScreenUpperRightList = subHudUpperRightList;
    subWaveScreenLowerLeftList = subHudLowerLeftList;
    subWaveScreenLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        subWaveScreenUpperLeftList = (DrawingList *)subHudWholeList;
        subWaveScreenUpperRightList = 0;
        subWaveScreenLowerLeftList = 0;
        subWaveScreenLowerRightList = 0;
    }
    subWaveScreenGridX = 164;
    subWaveScreenGridY = 78;
    subWaveScreenGridWidth = 47;
    subWaveScreenGridHeight = 49;
    subWaveScreenGridU = 48;
    subWaveScreenGridV = 32;
    subWaveScreenGridPalette = 0;
    subWaveScreenGridDepth = 0x3c23d70a;
    subWaveScreenGridUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subWaveScreenGridUpperRightList = subHudUpperRightList;
    subWaveScreenGridLowerLeftList = subHudLowerLeftList;
    subWaveScreenGridLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        subWaveScreenGridUpperLeftList = (DrawingList *)subHudWholeList;
        subWaveScreenGridUpperRightList = 0;
        subWaveScreenGridLowerLeftList = 0;
        subWaveScreenGridLowerRightList = 0;
    }
    subWaveTraceX = 164;
    subWaveTraceY = 98;
    subWaveTraceWidth = 8;
    subWaveTraceHeight = 26;
    subWaveTraceU = 0;
    subWaveTraceV = 106;
    subWaveTracePalette = 0;
    subWaveTraceTopLeftColour = 0x7f004000;
    subWaveTraceBottomLeftColour = 0x7f004000;
    subWaveTraceTopRightColour = 0x7f40ff00;
    subWaveTraceBottomRightColour = 0x7f40ff00;
    subWaveTraceDepth = 0x3c23d70a;
    subWaveTraceUpperLeftList = (DrawingList *)subTraceUpperLeftList;
    subWaveTraceUpperRightList = subTraceUpperRightList;
    subWaveTraceLowerLeftList = subTraceLowerLeftList;
    subWaveTraceLowerRightList = subTraceLowerRightList;
    if (screenSize != 2) {
        subWaveTraceUpperLeftList = (DrawingList *)subTraceWholeList;
        subWaveTraceUpperRightList = 0;
        subWaveTraceLowerLeftList = 0;
        subWaveTraceLowerRightList = 0;
    }
    subSonarScreenX = 0xff06;
    subSonarScreenY = 82;
    subSonarScreenWidth = 43;
    subSonarScreenHeight = 43;
    subSonarScreenU = 96;
    subSonarScreenV = 32;
    subSonarScreenPalette = 0;
    subSonarScreenDepth = 0x3c23d70a;
    subSonarScreenUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subSonarScreenUpperRightList = subHudUpperRightList;
    subSonarScreenLowerLeftList = subHudLowerLeftList;
    subSonarScreenLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        subSonarScreenUpperLeftList = (DrawingList *)subHudWholeList;
        subSonarScreenUpperRightList = 0;
        subSonarScreenLowerLeftList = 0;
        subSonarScreenLowerRightList = 0;
    }
    subSonarScreenGridX = 0xff02;
    subSonarScreenGridY = 78;
    subSonarScreenGridWidth = 47;
    subSonarScreenGridHeight = 48;
    subSonarScreenGridU = 0;
    subSonarScreenGridV = 32;
    subSonarScreenGridPalette = 0;
    subSonarScreenGridDepth = 0x3c23d70a;
    subSonarScreenGridUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subSonarScreenGridUpperRightList = subHudUpperRightList;
    subSonarScreenGridLowerLeftList = subHudLowerLeftList;
    subSonarScreenGridLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        subSonarScreenGridUpperLeftList = (DrawingList *)subHudWholeList;
        subSonarScreenGridUpperRightList = 0;
        subSonarScreenGridLowerLeftList = 0;
        subSonarScreenGridLowerRightList = 0;
    }
    subSonarTraceX = 0xff02;
    subSonarTraceY = 86;
    subSonarTraceWidth = 4;
    subSonarTraceHeight = 25;
    subSonarTraceU = 112;
    subSonarTraceV = 100;
    subSonarTracePalette = 0;
    subSonarTraceTopLeftColour = 0x7f404000;
    subSonarTraceBottomLeftColour = 0x7f404000;
    subSonarTraceTopRightColour = 0x7fffff00;
    subSonarTraceBottomRightColour = 0x7fffff00;
    subSonarTraceDepth = 0x3c23d70a;
    subSonarTraceUpperLeftList = (DrawingList *)subTraceUpperLeftList;
    subSonarTraceUpperRightList = subTraceUpperRightList;
    subSonarTraceLowerLeftList = subTraceLowerLeftList;
    subSonarTraceLowerRightList = subTraceLowerRightList;
    if (screenSize != 2) {
        subSonarTraceUpperLeftList = (DrawingList *)subTraceWholeList;
        subSonarTraceUpperRightList = 0;
        subSonarTraceLowerLeftList = 0;
        subSonarTraceLowerRightList = 0;
    }
    subSonarTitleX = 0xff02;
    subSonarTitleY = 146;
    subSonarTitleWidth = 28;
    subSonarTitleHeight = 15;
    subSonarTitleU = 216;
    subSonarTitleV = 64;
    subSonarTitlePalette = 0;
    subSonarTitleDepth = 0x3ba3d70a;
    subSonarTitleUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subSonarTitleUpperRightList = subMarkerUpperRightList;
    subSonarTitleLowerLeftList = subMarkerLowerLeftList;
    subSonarTitleLowerRightList = subMarkerLowerRightList;
    if (screenSize != 2) {
        subSonarTitleUpperLeftList = (DrawingList *)subMarkerWholeList;
        subSonarTitleUpperRightList = 0;
        subSonarTitleLowerLeftList = 0;
        subSonarTitleLowerRightList = 0;
    }
    subPulseCircleX = 0xfedc;
    subPulseCircleY = 134;
    subPulseCircleWidth = 14;
    subPulseCircleHeight = 13;
    subPulseCircleU = 64;
    subPulseCircleV = 80;
    subPulseCirclePalette = 0;
    subPulseCircleDepth = 0x3c23d70a;
    subPulseLists[0].upperLeftList = (DrawingList *)subHudUpperLeftList;
    subPulseLists[0].upperRightList = subHudUpperRightList;
    subPulseLists[0].lowerLeftList = subHudLowerLeftList;
    subPulseLists[0].lowerRightList = subHudLowerRightList;
    subPulseLists[0].nextX = 0xfedc;
    subPulseLists[0].nextY = 134;
    subPulseLists[0].nextWidth = 14;
    subPulseLists[0].nextHeight = 13;
    subPulseLists[0].nextU = 80;
    subPulseLists[0].nextV = 80;
    subPulseLists[0].nextPalette = 0;
    subPulseLists[0].nextDepth = 0x3c23d70a;
    subPulsePictureUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subPulsePictureUpperRightList = subHudUpperRightList;
    subPulsePictureLowerLeftList = subHudLowerLeftList;
    subPulsePictureLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        for (pulseIndex = 0; pulseIndex < 2; pulseIndex++) {
            subPulseLists[pulseIndex].upperLeftList = (DrawingList *)subHudWholeList;
            subPulseLists[pulseIndex].upperRightList = 0;
            subPulseLists[pulseIndex].lowerLeftList = 0;
            subPulseLists[pulseIndex].lowerRightList = 0;
        }
    }
    subCrosshairX = 260;
    subCrosshairY = 80;
    subCrosshairWidth = 23;
    subCrosshairHeight = 23;
    subCrosshairU = 0;
    subCrosshairV = 80;
    subCrosshairPalette = 0;
    subCrosshairDepth = 0x3c23d70a;
    subCrosshairLists[0].upperLeftList = (DrawingList *)subHudUpperLeftList;
    subCrosshairLists[0].upperRightList = subHudUpperRightList;
    subCrosshairLists[0].lowerLeftList = subHudLowerLeftList;
    subCrosshairLists[0].lowerRightList = subHudLowerRightList;
    subCrosshairLists[0].nextX = 260;
    subCrosshairLists[0].nextY = 80;
    subCrosshairLists[0].nextWidth = 23;
    subCrosshairLists[0].nextHeight = 23;
    subCrosshairLists[0].nextU = 144;
    subCrosshairLists[0].nextV = 0;
    subCrosshairLists[0].nextPalette = 0;
    subCrosshairLists[0].nextDepth = 0x3c23d70a;
    subRingsPictureUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subRingsPictureUpperRightList = subHudUpperRightList;
    subRingsPictureLowerLeftList = subHudLowerLeftList;
    subRingsPictureLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        for (ringIndex = 0; ringIndex < 2; ringIndex++) {
            subCrosshairLists[ringIndex].upperLeftList = (DrawingList *)subHudWholeList;
            subCrosshairLists[ringIndex].upperRightList = 0;
            subCrosshairLists[ringIndex].lowerLeftList = 0;
            subCrosshairLists[ringIndex].lowerRightList = 0;
        }
    }
    subConeCircleX = 0xfece;
    subConeCircleY = 80;
    subConeCircleWidth = 21;
    subConeCircleHeight = 21;
    subConeCircleU = 32;
    subConeCircleV = 80;
    subConeCirclePalette = 0;
    subConeCircleDepth = 0x3c23d70a;
    subConeLists[0].upperLeftList = (DrawingList *)subHudUpperLeftList;
    subConeLists[0].upperRightList = subHudUpperRightList;
    subConeLists[0].lowerLeftList = subHudLowerLeftList;
    subConeLists[0].lowerRightList = subHudLowerRightList;
    subConeLists[0].nextX = 0xfece;
    subConeLists[0].nextY = 80;
    subConeLists[0].nextWidth = 20;
    subConeLists[0].nextHeight = 16;
    subConeLists[0].nextU = 96;
    subConeLists[0].nextV = 129;
    subConeLists[0].nextPalette = 0;
    subConeLists[0].nextDepth = 0x3c23d70a;
    subConePictureUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subConePictureUpperRightList = subHudUpperRightList;
    subConePictureLowerLeftList = subHudLowerLeftList;
    subConePictureLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        for (theConePart = 0; theConePart < 2; theConePart++) {
            subConeLists[theConePart].upperLeftList = (DrawingList *)subHudWholeList;
            subConeLists[theConePart].upperRightList = 0;
            subConeLists[theConePart].lowerLeftList = 0;
            subConeLists[theConePart].lowerRightList = 0;
        }
    }
    subTubeFrameOneX = 120;
    subTubeFrameOneY = 88;
    subTubeFrameOneWidth = 12;
    subTubeFrameOneHeight = 12;
    subTubeFrameOneU = 128;
    subTubeParts[0].v = 0;
    subTubeParts[0].palette = 0;
    subTubeParts[0].depth = 0x3c23d70a;
    subTubeParts[0].upperLeftList = (DrawingList *)subHudUpperLeftList;
    subTubeParts[0].upperRightList = subHudUpperRightList;
    subTubeParts[0].lowerLeftList = subHudLowerLeftList;
    subTubeParts[0].lowerRightList = subHudLowerRightList;
    subTubeParts[0].nextX = 0xff70;
    subTubeParts[0].nextY = 88;
    subTubeParts[0].nextWidth = 12;
    subTubeParts[0].nextHeight = 12;
    subTubeParts[0].nextU = 128;
    subTubeFrameTwoV = 0;
    subTubeFrameTwoPalette = 0;
    subTubeFrameTwoDepth = 0x3c23d70a;
    subTubeFrameTwoUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTubeFrameTwoUpperRightList = subHudUpperRightList;
    subTubeFrameTwoLowerLeftList = subHudLowerLeftList;
    subTubeFrameTwoLowerRightList = subHudLowerRightList;
    subTubeFrameThreeX = 94;
    subTubeFrameThreeY = 110;
    subTubeFrameThreeWidth = 12;
    subTubeFrameThreeHeight = 12;
    subTubeFrameThreeU = 128;
    subTubeFrameThreeV = 0;
    subTubeFrameThreePalette = 0;
    subTubeFrameThreeDepth = 0x3c23d70a;
    subTubeFrameThreeUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTubeFrameThreeUpperRightList = subHudUpperRightList;
    subTubeFrameThreeLowerLeftList = subHudLowerLeftList;
    subTubeFrameThreeLowerRightList = subHudLowerRightList;
    subTubeFrameFourX = 0xff8a;
    subTubeFrameFourY = 110;
    subTubeFrameFourWidth = 12;
    subTubeFrameFourHeight = 12;
    subTubeFrameFourU = 128;
    subTubeFrameFourV = 0;
    subTubeFrameFourPalette = 0;
    subTubeFrameFourDepth = 0x3c23d70a;
    subTubeFrameFourUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTubeFrameFourUpperRightList = subHudUpperRightList;
    subTubeFrameFourLowerLeftList = subHudLowerLeftList;
    subTubeFrameFourLowerRightList = subHudLowerRightList;
    subTubeLampOneX = 124;
    subTubeLampOneY = 92;
    subTubeLampOneWidth = 8;
    subTubeLampOneHeight = 8;
    subTubeLampOneU = 136;
    subTubeLampOneV = 16;
    subTubeLampOnePalette = 3;
    subTubeLampOneDepth = 0x3c23d70a;
    subTubeLampOneUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTubeLampOneUpperRightList = subHudUpperRightList;
    subTubeLampOneLowerLeftList = subHudLowerLeftList;
    subTubeLampOneLowerRightList = subHudLowerRightList;
    subTubeLampTwoX = 0xff74;
    subTubeLampTwoY = 92;
    subTubeLampTwoWidth = 8;
    subTubeLampTwoHeight = 8;
    subTubeLampTwoU = 136;
    subTubeLampTwoV = 16;
    subTubeLampTwoPalette = 3;
    subTubeLampTwoDepth = 0x3c23d70a;
    subTubeLampTwoUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTubeLampTwoUpperRightList = subHudUpperRightList;
    subTubeLampTwoLowerLeftList = subHudLowerLeftList;
    subTubeLampTwoLowerRightList = subHudLowerRightList;
    subTubeLampThreeX = 98;
    subTubeLampThreeY = 114;
    subTubeLampThreeWidth = 8;
    subTubeLampThreeHeight = 8;
    subTubeLampThreeU = 136;
    subTubeLampThreeV = 16;
    subTubeLampThreePalette = 3;
    subTubeLampThreeDepth = 0x3c23d70a;
    subTubeLampThreeUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTubeLampThreeUpperRightList = subHudUpperRightList;
    subTubeLampThreeLowerLeftList = subHudLowerLeftList;
    subTubeLampThreeLowerRightList = subHudLowerRightList;
    subTubeLampFourX = 0xff8e;
    subTubeLampFourY = 114;
    subTubeLampFourWidth = 8;
    subTubeLampFourHeight = 8;
    subTubeLampFourU = 136;
    subTubeLampFourV = 16;
    subTubeLampFourPalette = 3;
    subTubeLampFourDepth = 0x3c23d70a;
    subTubeLampFourUpperLeftList = (DrawingList *)subHudUpperLeftList;
    subTubeLampFourUpperRightList = subHudUpperRightList;
    subTubeLampFourLowerLeftList = subHudLowerLeftList;
    subTubeLampFourLowerRightList = subHudLowerRightList;
    if (screenSize != 2) {
        for (lamp = 0; lamp < 8; lamp++) {
            subTubeParts[lamp].upperLeftList = (DrawingList *)subHudWholeList;
            subTubeParts[lamp].upperRightList = 0;
            subTubeParts[lamp].lowerLeftList = 0;
            subTubeParts[lamp].lowerRightList = 0;
        }
    }
    subHelpPanelX = 0xff80;
    subHelpPanelY = 0xff64;
    subHelpPanelWidth = 128;
    subHelpPanelHeight = 60;
    subHelpPanelU = 0;
    subHelpPanelV = 96;
    subHelpPanelPalette = 4;
    subHelpPanelDepth = 0x3c23d70a;
    subHelpPanelUpperLeftList = (DrawingList *)subHelpUpperLeftList;
    subHelpPanelUpperRightList = subHelpUpperRightList;
    subHelpPanelLowerLeftList = subHelpLowerLeftList;
    subHelpPanelLowerRightList = subHelpLowerRightList;
    if (screenSize != 2) {
        subHelpPanelUpperLeftList = (DrawingList *)subHelpWholeList;
        subHelpPanelUpperRightList = 0;
        subHelpPanelLowerLeftList = 0;
        subHelpPanelLowerRightList = 0;
    }
    subTimerBoxX = 208;
    subTimerBoxY = 142;
    subTimerBoxWidth = 47;
    subTimerBoxHeight = 16;
    subTimerBoxU = 120;
    subTimerBoxV = 200;
    subTimerBoxPalette = 7;
    subTimerBoxDepth = 0x3ba3d70a;
    subTimerLists[0].upperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subTimerLists[0].upperRightList = subMarkerUpperRightList;
    subTimerLists[0].lowerLeftList = subMarkerLowerLeftList;
    subTimerLists[0].lowerRightList = subMarkerLowerRightList;
    subTimerLists[0].nextX = 248;
    subTimerLists[0].nextY = 150;
    subTimerLists[0].nextWidth = 8;
    subTimerLists[0].nextHeight = 8;
    subTimerLists[0].nextU = 200;
    subTimerLists[0].nextV = 192;
    subTimerLists[0].nextPalette = 7;
    subTimerLists[0].nextDepth = 0;
    subTimerColonUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subTimerColonUpperRightList = subMarkerUpperRightList;
    subTimerColonLowerLeftList = subMarkerLowerLeftList;
    subTimerColonLowerRightList = subMarkerLowerRightList;
    subTimerTenMinutesX = 216;
    subTimerTenMinutesY = 150;
    subTimerTenMinutesWidth = 8;
    subTimerTenMinutesHeight = 8;
    subTimerTenMinutesU = 120;
    subTimerTenMinutesV = 192;
    subTimerTenMinutesPalette = 7;
    subTimerTenMinutesDepth = 0;
    subTimerTenMinutesUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subTimerTenMinutesUpperRightList = subMarkerUpperRightList;
    subTimerTenMinutesLowerLeftList = subMarkerLowerLeftList;
    subTimerTenMinutesLowerRightList = subMarkerLowerRightList;
    subTimerMinutesX = 234;
    subTimerMinutesY = 150;
    subTimerMinutesWidth = 8;
    subTimerMinutesHeight = 8;
    subTimerMinutesU = 120;
    subTimerMinutesV = 192;
    subTimerMinutesPalette = 7;
    subTimerMinutesDepth = 0;
    subTimerMinutesUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subTimerMinutesUpperRightList = subMarkerUpperRightList;
    subTimerMinutesLowerLeftList = subMarkerLowerLeftList;
    subTimerMinutesLowerRightList = subMarkerLowerRightList;
    subTimerTenSecondsX = 260;
    subTimerTenSecondsY = 150;
    subTimerTenSecondsWidth = 8;
    subTimerTenSecondsHeight = 8;
    subTimerTenSecondsU = 120;
    subTimerTenSecondsV = 192;
    subTimerTenSecondsPalette = 7;
    subTimerTenSecondsDepth = 0;
    subTimerTenSecondsUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subTimerTenSecondsUpperRightList = subMarkerUpperRightList;
    subTimerTenSecondsLowerLeftList = subMarkerLowerLeftList;
    subTimerTenSecondsLowerRightList = subMarkerLowerRightList;
    subTimerSecondsX = 278;
    subTimerSecondsY = 150;
    subTimerSecondsWidth = 8;
    subTimerSecondsHeight = 8;
    subTimerSecondsU = 120;
    subTimerSecondsV = 192;
    subTimerSecondsPalette = 7;
    subTimerSecondsDepth = 0;
    subTimerSecondsUpperLeftList = (DrawingList *)subMarkerUpperLeftList;
    subTimerSecondsUpperRightList = subMarkerUpperRightList;
    subTimerSecondsLowerLeftList = subMarkerLowerLeftList;
    subTimerSecondsLowerRightList = subMarkerLowerRightList;
    if (screenSize != 2) {
        for (timerIndex = 0; timerIndex < 6; timerIndex++) {
            subTimerLists[timerIndex].upperLeftList = (DrawingList *)subMarkerWholeList;
            subTimerLists[timerIndex].upperRightList = 0;
            subTimerLists[timerIndex].lowerLeftList = 0;
            subTimerLists[timerIndex].lowerRightList = 0;
        }
    }
    subCompleteLetters[0].x = 0xff90;
    subCompleteLetters[0].y = 0xff70;
    subCompleteLetters[0].width = 25;
    subCompleteLetters[0].height = 19;
    subCompleteLetters[0].u = 223;
    subCompleteLetters[0].v = 0;
    subCompleteLetters[0].palette = 5;
    subCompleteLetters[0].depth = 0x3c23d70a;
    subCompleteLetters[0].upperLeftList = (DrawingList *)subMessageUpperLeftList;
    subCompleteLetters[0].upperRightList = subMessageUpperRightList;
    subCompleteLetters[0].lowerLeftList = subMessageLowerLeftList;
    subCompleteLetters[0].lowerRightList = subMessageLowerRightList;
    subCompleteLetter2X = 0xffc2;
    subCompleteLetter2Y = 0xff70;
    subCompleteLetter2Width = 11;
    subCompleteLetter2Height = 19;
    subCompleteLetter2U = 155;
    subCompleteLetter2V = 0;
    subCompleteLetter2Palette = 5;
    subCompleteLetter2Depth = 0x3c23d70a;
    subCompleteLetter2UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter2UpperRightList = subMessageUpperRightList;
    subCompleteLetter2LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter2LowerRightList = subMessageLowerRightList;
    subCompleteLetter3X = 0xffda;
    subCompleteLetter3Y = 0xff70;
    subCompleteLetter3Width = 14;
    subCompleteLetter3Height = 20;
    subCompleteLetter3U = 99;
    subCompleteLetter3V = 22;
    subCompleteLetter3Palette = 5;
    subCompleteLetter3Depth = 0x3c23d70a;
    subCompleteLetter3UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter3UpperRightList = subMessageUpperRightList;
    subCompleteLetter3LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter3LowerRightList = subMessageLowerRightList;
    subCompleteLetter4X = 0xfffa;
    subCompleteLetter4Y = 0xff70;
    subCompleteLetter4Width = 14;
    subCompleteLetter4Height = 20;
    subCompleteLetter4U = 99;
    subCompleteLetter4V = 22;
    subCompleteLetter4Palette = 5;
    subCompleteLetter4Depth = 0x3c23d70a;
    subCompleteLetter4UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter4UpperRightList = subMessageUpperRightList;
    subCompleteLetter4LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter4LowerRightList = subMessageLowerRightList;
    subCompleteLetter5X = 24;
    subCompleteLetter5Y = 0xff70;
    subCompleteLetter5Width = 11;
    subCompleteLetter5Height = 19;
    subCompleteLetter5U = 155;
    subCompleteLetter5V = 0;
    subCompleteLetter5Palette = 5;
    subCompleteLetter5Depth = 0x3c23d70a;
    subCompleteLetter5UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter5UpperRightList = subMessageUpperRightList;
    subCompleteLetter5LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter5LowerRightList = subMessageLowerRightList;
    subCompleteLetter6X = 46;
    subCompleteLetter6Y = 0xff70;
    subCompleteLetter6Width = 20;
    subCompleteLetter6Height = 20;
    subCompleteLetter6U = 20;
    subCompleteLetter6V = 22;
    subCompleteLetter6Palette = 5;
    subCompleteLetter6Depth = 0x3c23d70a;
    subCompleteLetter6UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter6UpperRightList = subMessageUpperRightList;
    subCompleteLetter6LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter6LowerRightList = subMessageLowerRightList;
    subCompleteLetter7X = 86;
    subCompleteLetter7Y = 0xff70;
    subCompleteLetter7Width = 19;
    subCompleteLetter7Height = 20;
    subCompleteLetter7U = 0;
    subCompleteLetter7V = 22;
    subCompleteLetter7Palette = 5;
    subCompleteLetter7Depth = 0x3c23d70a;
    subCompleteLetter7UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter7UpperRightList = subMessageUpperRightList;
    subCompleteLetter7LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter7LowerRightList = subMessageLowerRightList;
    subCompleteLetter8X = 0xff6c;
    subCompleteLetter8Y = 0xff9e;
    subCompleteLetter8Width = 18;
    subCompleteLetter8Height = 20;
    subCompleteLetter8U = 39;
    subCompleteLetter8V = 0;
    subCompleteLetter8Palette = 5;
    subCompleteLetter8Depth = 0x3c23d70a;
    subCompleteLetter8UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter8UpperRightList = subMessageUpperRightList;
    subCompleteLetter8LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter8LowerRightList = subMessageLowerRightList;
    subCompleteLetter9X = 0xff92;
    subCompleteLetter9Y = 0xff9e;
    subCompleteLetter9Width = 20;
    subCompleteLetter9Height = 20;
    subCompleteLetter9U = 20;
    subCompleteLetter9V = 22;
    subCompleteLetter9Palette = 5;
    subCompleteLetter9Depth = 0x3c23d70a;
    subCompleteLetter9UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter9UpperRightList = subMessageUpperRightList;
    subCompleteLetter9LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter9LowerRightList = subMessageLowerRightList;
    subCompleteLetter10X = 0xffba;
    subCompleteLetter10Y = 0xff9e;
    subCompleteLetter10Width = 25;
    subCompleteLetter10Height = 19;
    subCompleteLetter10U = 223;
    subCompleteLetter10V = 0;
    subCompleteLetter10Palette = 5;
    subCompleteLetter10Depth = 0x3c23d70a;
    subCompleteLetter10UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter10UpperRightList = subMessageUpperRightList;
    subCompleteLetter10LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter10LowerRightList = subMessageLowerRightList;
    subCompleteLetter11X = 0xffea;
    subCompleteLetter11Y = 0xff9e;
    subCompleteLetter11Width = 17;
    subCompleteLetter11Height = 19;
    subCompleteLetter11U = 40;
    subCompleteLetter11V = 22;
    subCompleteLetter11Palette = 5;
    subCompleteLetter11Depth = 0x3c23d70a;
    subCompleteLetter11UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter11UpperRightList = subMessageUpperRightList;
    subCompleteLetter11LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter11LowerRightList = subMessageLowerRightList;
    subCompleteLetter12X = 14;
    subCompleteLetter12Y = 0xff9e;
    subCompleteLetter12Width = 17;
    subCompleteLetter12Height = 19;
    subCompleteLetter12U = 205;
    subCompleteLetter12V = 0;
    subCompleteLetter12Palette = 5;
    subCompleteLetter12Depth = 0x3c23d70a;
    subCompleteLetter12UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter12UpperRightList = subMessageUpperRightList;
    subCompleteLetter12LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter12LowerRightList = subMessageLowerRightList;
    subCompleteLetter13X = 48;
    subCompleteLetter13Y = 0xff9e;
    subCompleteLetter13Width = 17;
    subCompleteLetter13Height = 19;
    subCompleteLetter13U = 77;
    subCompleteLetter13V = 0;
    subCompleteLetter13Palette = 5;
    subCompleteLetter13Depth = 0x3c23d70a;
    subCompleteLetter13UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter13UpperRightList = subMessageUpperRightList;
    subCompleteLetter13LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter13LowerRightList = subMessageLowerRightList;
    subCompleteLetter14X = 82;
    subCompleteLetter14Y = 0xff9e;
    subCompleteLetter14Width = 17;
    subCompleteLetter14Height = 19;
    subCompleteLetter14U = 114;
    subCompleteLetter14V = 22;
    subCompleteLetter14Palette = 5;
    subCompleteLetter14Depth = 0x3c23d70a;
    subCompleteLetter14UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter14UpperRightList = subMessageUpperRightList;
    subCompleteLetter14LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter14LowerRightList = subMessageLowerRightList;
    subCompleteLetter15X = 118;
    subCompleteLetter15Y = 0xff9e;
    subCompleteLetter15Width = 17;
    subCompleteLetter15Height = 19;
    subCompleteLetter15U = 77;
    subCompleteLetter15V = 0;
    subCompleteLetter15Palette = 5;
    subCompleteLetter15Depth = 0x3c23d70a;
    subCompleteLetter15UpperLeftList = subMessageUpperLeftList;
    subCompleteLetter15UpperRightList = subMessageUpperRightList;
    subCompleteLetter15LowerLeftList = subMessageLowerLeftList;
    subCompleteLetter15LowerRightList = subMessageLowerRightList;
    if (screenSize != 2) {
        for (myCompleteLetter = 0; myCompleteLetter < 15; myCompleteLetter++) {
            subCompleteLetters[myCompleteLetter].upperLeftList = (DrawingList *)subMessageWholeList;
            subCompleteLetters[myCompleteLetter].upperRightList = 0;
            subCompleteLetters[myCompleteLetter].lowerLeftList = 0;
            subCompleteLetters[myCompleteLetter].lowerRightList = 0;
        }
    }
    subIncompleteLetters[0].x = 0xff90;
    subIncompleteLetters[0].y = 0xff70;
    subIncompleteLetters[0].width = 25;
    subIncompleteLetters[0].height = 19;
    subIncompleteLetters[0].u = 223;
    subIncompleteLetters[0].v = 0;
    subIncompleteLetters[0].palette = 5;
    subIncompleteLetters[0].depth = 0x3c23d70a;
    subIncompleteLetters[0].upperLeftList = (DrawingList *)subMessageUpperLeftList;
    subIncompleteLetters[0].upperRightList = subMessageUpperRightList;
    subIncompleteLetters[0].lowerLeftList = subMessageLowerLeftList;
    subIncompleteLetters[0].lowerRightList = subMessageLowerRightList;
    subIncompleteLetter2X = 0xffc2;
    subIncompleteLetter2Y = 0xff70;
    subIncompleteLetter2Width = 11;
    subIncompleteLetter2Height = 19;
    subIncompleteLetter2U = 155;
    subIncompleteLetter2V = 0;
    subIncompleteLetter2Palette = 5;
    subIncompleteLetter2Depth = 0x3c23d70a;
    subIncompleteLetter2UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter2UpperRightList = subMessageUpperRightList;
    subIncompleteLetter2LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter2LowerRightList = subMessageLowerRightList;
    subIncompleteLetter3X = 0xffda;
    subIncompleteLetter3Y = 0xff70;
    subIncompleteLetter3Width = 14;
    subIncompleteLetter3Height = 20;
    subIncompleteLetter3U = 99;
    subIncompleteLetter3V = 22;
    subIncompleteLetter3Palette = 5;
    subIncompleteLetter3Depth = 0x3c23d70a;
    subIncompleteLetter3UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter3UpperRightList = subMessageUpperRightList;
    subIncompleteLetter3LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter3LowerRightList = subMessageLowerRightList;
    subIncompleteLetter4X = 0xfffa;
    subIncompleteLetter4Y = 0xff70;
    subIncompleteLetter4Width = 14;
    subIncompleteLetter4Height = 20;
    subIncompleteLetter4U = 99;
    subIncompleteLetter4V = 22;
    subIncompleteLetter4Palette = 5;
    subIncompleteLetter4Depth = 0x3c23d70a;
    subIncompleteLetter4UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter4UpperRightList = subMessageUpperRightList;
    subIncompleteLetter4LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter4LowerRightList = subMessageLowerRightList;
    subIncompleteLetter5X = 24;
    subIncompleteLetter5Y = 0xff70;
    subIncompleteLetter5Width = 11;
    subIncompleteLetter5Height = 19;
    subIncompleteLetter5U = 155;
    subIncompleteLetter5V = 0;
    subIncompleteLetter5Palette = 5;
    subIncompleteLetter5Depth = 0x3c23d70a;
    subIncompleteLetter5UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter5UpperRightList = subMessageUpperRightList;
    subIncompleteLetter5LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter5LowerRightList = subMessageLowerRightList;
    subIncompleteLetter6X = 46;
    subIncompleteLetter6Y = 0xff70;
    subIncompleteLetter6Width = 20;
    subIncompleteLetter6Height = 20;
    subIncompleteLetter6U = 20;
    subIncompleteLetter6V = 22;
    subIncompleteLetter6Palette = 5;
    subIncompleteLetter6Depth = 0x3c23d70a;
    subIncompleteLetter6UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter6UpperRightList = subMessageUpperRightList;
    subIncompleteLetter6LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter6LowerRightList = subMessageLowerRightList;
    subIncompleteLetter7X = 86;
    subIncompleteLetter7Y = 0xff70;
    subIncompleteLetter7Width = 19;
    subIncompleteLetter7Height = 20;
    subIncompleteLetter7U = 0;
    subIncompleteLetter7V = 22;
    subIncompleteLetter7Palette = 5;
    subIncompleteLetter7Depth = 0x3c23d70a;
    subIncompleteLetter7UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter7UpperRightList = subMessageUpperRightList;
    subIncompleteLetter7LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter7LowerRightList = subMessageLowerRightList;
    subIncompleteLetter8X = 0xff4e;
    subIncompleteLetter8Y = 0xff9e;
    subIncompleteLetter8Width = 11;
    subIncompleteLetter8Height = 19;
    subIncompleteLetter8U = 155;
    subIncompleteLetter8V = 0;
    subIncompleteLetter8Palette = 5;
    subIncompleteLetter8Depth = 0x3c23d70a;
    subIncompleteLetter8UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter8UpperRightList = subMessageUpperRightList;
    subIncompleteLetter8LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter8LowerRightList = subMessageLowerRightList;
    subIncompleteLetter9X = 0xff66;
    subIncompleteLetter9Y = 0xff9e;
    subIncompleteLetter9Width = 19;
    subIncompleteLetter9Height = 20;
    subIncompleteLetter9U = 0;
    subIncompleteLetter9V = 22;
    subIncompleteLetter9Palette = 5;
    subIncompleteLetter9Depth = 0x3c23d70a;
    subIncompleteLetter9UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter9UpperRightList = subMessageUpperRightList;
    subIncompleteLetter9LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter9LowerRightList = subMessageLowerRightList;
    subIncompleteLetter10X = 0xff8c;
    subIncompleteLetter10Y = 0xff9e;
    subIncompleteLetter10Width = 18;
    subIncompleteLetter10Height = 20;
    subIncompleteLetter10U = 39;
    subIncompleteLetter10V = 0;
    subIncompleteLetter10Palette = 5;
    subIncompleteLetter10Depth = 0x3c23d70a;
    subIncompleteLetter10UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter10UpperRightList = subMessageUpperRightList;
    subIncompleteLetter10LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter10LowerRightList = subMessageLowerRightList;
    subIncompleteLetter11X = 0xffb2;
    subIncompleteLetter11Y = 0xff9e;
    subIncompleteLetter11Width = 20;
    subIncompleteLetter11Height = 20;
    subIncompleteLetter11U = 20;
    subIncompleteLetter11V = 22;
    subIncompleteLetter11Palette = 5;
    subIncompleteLetter11Depth = 0x3c23d70a;
    subIncompleteLetter11UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter11UpperRightList = subMessageUpperRightList;
    subIncompleteLetter11LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter11LowerRightList = subMessageLowerRightList;
    subIncompleteLetter12X = 0xffda;
    subIncompleteLetter12Y = 0xff9e;
    subIncompleteLetter12Width = 25;
    subIncompleteLetter12Height = 19;
    subIncompleteLetter12U = 223;
    subIncompleteLetter12V = 0;
    subIncompleteLetter12Palette = 5;
    subIncompleteLetter12Depth = 0x3c23d70a;
    subIncompleteLetter12UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter12UpperRightList = subMessageUpperRightList;
    subIncompleteLetter12LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter12LowerRightList = subMessageLowerRightList;
    subIncompleteLetter13X = 10;
    subIncompleteLetter13Y = 0xff9e;
    subIncompleteLetter13Width = 17;
    subIncompleteLetter13Height = 19;
    subIncompleteLetter13U = 40;
    subIncompleteLetter13V = 22;
    subIncompleteLetter13Palette = 5;
    subIncompleteLetter13Depth = 0x3c23d70a;
    subIncompleteLetter13UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter13UpperRightList = subMessageUpperRightList;
    subIncompleteLetter13LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter13LowerRightList = subMessageLowerRightList;
    subIncompleteLetter14X = 46;
    subIncompleteLetter14Y = 0xff9e;
    subIncompleteLetter14Width = 17;
    subIncompleteLetter14Height = 19;
    subIncompleteLetter14U = 205;
    subIncompleteLetter14V = 0;
    subIncompleteLetter14Palette = 5;
    subIncompleteLetter14Depth = 0x3c23d70a;
    subIncompleteLetter14UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter14UpperRightList = subMessageUpperRightList;
    subIncompleteLetter14LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter14LowerRightList = subMessageLowerRightList;
    subIncompleteLetter15X = 80;
    subIncompleteLetter15Y = 0xff9e;
    subIncompleteLetter15Width = 17;
    subIncompleteLetter15Height = 19;
    subIncompleteLetter15U = 77;
    subIncompleteLetter15V = 0;
    subIncompleteLetter15Palette = 5;
    subIncompleteLetter15Depth = 0x3c23d70a;
    subIncompleteLetter15UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter15UpperRightList = subMessageUpperRightList;
    subIncompleteLetter15LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter15LowerRightList = subMessageLowerRightList;
    subIncompleteLetter16X = 114;
    subIncompleteLetter16Y = 0xff9e;
    subIncompleteLetter16Width = 17;
    subIncompleteLetter16Height = 19;
    subIncompleteLetter16U = 114;
    subIncompleteLetter16V = 22;
    subIncompleteLetter16Palette = 5;
    subIncompleteLetter16Depth = 0x3c23d70a;
    subIncompleteLetter16UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter16UpperRightList = subMessageUpperRightList;
    subIncompleteLetter16LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter16LowerRightList = subMessageLowerRightList;
    subIncompleteLetter17X = 150;
    subIncompleteLetter17Y = 0xff9e;
    subIncompleteLetter17Width = 17;
    subIncompleteLetter17Height = 19;
    subIncompleteLetter17U = 77;
    subIncompleteLetter17V = 0;
    subIncompleteLetter17Palette = 5;
    subIncompleteLetter17Depth = 0x3c23d70a;
    subIncompleteLetter17UpperLeftList = subMessageUpperLeftList;
    subIncompleteLetter17UpperRightList = subMessageUpperRightList;
    subIncompleteLetter17LowerLeftList = subMessageLowerLeftList;
    subIncompleteLetter17LowerRightList = subMessageLowerRightList;
    if (screenSize != 2) {
        for (theIncompleteLetter = 0; theIncompleteLetter < 17; theIncompleteLetter++) {
            subIncompleteLetters[theIncompleteLetter].upperLeftList = (DrawingList *)subMessageWholeList;
            subIncompleteLetters[theIncompleteLetter].upperRightList = 0;
            subIncompleteLetters[theIncompleteLetter].lowerLeftList = 0;
            subIncompleteLetters[theIncompleteLetter].lowerRightList = 0;
        }
    }
    subTimeLimitLetters[0].x = 0xff5e;
    subTimeLimitLetters[0].y = 0xff87;
    subTimeLimitLetters[0].width = 17;
    subTimeLimitLetters[0].height = 19;
    subTimeLimitLetters[0].u = 114;
    subTimeLimitLetters[0].v = 22;
    subTimeLimitLetters[0].palette = 5;
    subTimeLimitLetters[0].depth = 0x3c23d70a;
    subTimeLimitLetters[0].upperLeftList = (DrawingList *)subMessageUpperLeftList;
    subTimeLimitLetters[0].upperRightList = subMessageUpperRightList;
    subTimeLimitLetters[0].lowerLeftList = subMessageLowerLeftList;
    subTimeLimitLetters[0].lowerRightList = subMessageLowerRightList;
    subTimeLimitLetter2X = 0xff82;
    subTimeLimitLetter2Y = 0xff87;
    subTimeLimitLetter2Width = 11;
    subTimeLimitLetter2Height = 19;
    subTimeLimitLetter2U = 155;
    subTimeLimitLetter2V = 0;
    subTimeLimitLetter2Palette = 5;
    subTimeLimitLetter2Depth = 0x3c23d70a;
    subTimeLimitLetter2UpperLeftList = subMessageUpperLeftList;
    subTimeLimitLetter2UpperRightList = subMessageUpperRightList;
    subTimeLimitLetter2LowerLeftList = subMessageLowerLeftList;
    subTimeLimitLetter2LowerRightList = subMessageLowerRightList;
    subTimeLimitLetter3X = 0xff9a;
    subTimeLimitLetter3Y = 0xff87;
    subTimeLimitLetter3Width = 25;
    subTimeLimitLetter3Height = 19;
    subTimeLimitLetter3U = 223;
    subTimeLimitLetter3V = 0;
    subTimeLimitLetter3Palette = 5;
    subTimeLimitLetter3Depth = 0x3c23d70a;
    subTimeLimitLetter3UpperLeftList = subMessageUpperLeftList;
    subTimeLimitLetter3UpperRightList = subMessageUpperRightList;
    subTimeLimitLetter3LowerLeftList = subMessageLowerLeftList;
    subTimeLimitLetter3LowerRightList = subMessageLowerRightList;
    subTimeLimitLetter4X = 0xffce;
    subTimeLimitLetter4Y = 0xff87;
    subTimeLimitLetter4Width = 17;
    subTimeLimitLetter4Height = 19;
    subTimeLimitLetter4U = 77;
    subTimeLimitLetter4V = 0;
    subTimeLimitLetter4Palette = 5;
    subTimeLimitLetter4Depth = 0x3c23d70a;
    subTimeLimitLetter4UpperLeftList = subMessageUpperLeftList;
    subTimeLimitLetter4UpperRightList = subMessageUpperRightList;
    subTimeLimitLetter4LowerLeftList = subMessageLowerLeftList;
    subTimeLimitLetter4LowerRightList = subMessageLowerRightList;
    subTimeLimitLetter5X = 0xfff2;
    subTimeLimitLetter5Y = 0xff87;
    subTimeLimitLetter5Width = 17;
    subTimeLimitLetter5Height = 19;
    subTimeLimitLetter5U = 205;
    subTimeLimitLetter5V = 0;
    subTimeLimitLetter5Palette = 5;
    subTimeLimitLetter5Depth = 0x3c23d70a;
    subTimeLimitLetter5UpperLeftList = subMessageUpperLeftList;
    subTimeLimitLetter5UpperRightList = subMessageUpperRightList;
    subTimeLimitLetter5LowerLeftList = subMessageLowerLeftList;
    subTimeLimitLetter5LowerRightList = subMessageLowerRightList;
    subTimeLimitLetter6X = 20;
    subTimeLimitLetter6Y = 0xff87;
    subTimeLimitLetter6Width = 11;
    subTimeLimitLetter6Height = 19;
    subTimeLimitLetter6U = 155;
    subTimeLimitLetter6V = 0;
    subTimeLimitLetter6Palette = 5;
    subTimeLimitLetter6Depth = 0x3c23d70a;
    subTimeLimitLetter6UpperLeftList = subMessageUpperLeftList;
    subTimeLimitLetter6UpperRightList = subMessageUpperRightList;
    subTimeLimitLetter6LowerLeftList = subMessageLowerLeftList;
    subTimeLimitLetter6LowerRightList = subMessageLowerRightList;
    subTimeLimitLetter7X = 44;
    subTimeLimitLetter7Y = 0xff87;
    subTimeLimitLetter7Width = 25;
    subTimeLimitLetter7Height = 19;
    subTimeLimitLetter7U = 223;
    subTimeLimitLetter7V = 0;
    subTimeLimitLetter7Palette = 5;
    subTimeLimitLetter7Depth = 0x3c23d70a;
    subTimeLimitLetter7UpperLeftList = subMessageUpperLeftList;
    subTimeLimitLetter7UpperRightList = subMessageUpperRightList;
    subTimeLimitLetter7LowerLeftList = subMessageLowerLeftList;
    subTimeLimitLetter7LowerRightList = subMessageLowerRightList;
    subTimeLimitLetter8X = 96;
    subTimeLimitLetter8Y = 0xff87;
    subTimeLimitLetter8Width = 11;
    subTimeLimitLetter8Height = 19;
    subTimeLimitLetter8U = 155;
    subTimeLimitLetter8V = 0;
    subTimeLimitLetter8Palette = 5;
    subTimeLimitLetter8Depth = 0x3c23d70a;
    subTimeLimitLetter8UpperLeftList = subMessageUpperLeftList;
    subTimeLimitLetter8UpperRightList = subMessageUpperRightList;
    subTimeLimitLetter8LowerLeftList = subMessageLowerLeftList;
    subTimeLimitLetter8LowerRightList = subMessageLowerRightList;
    subTimeLimitLetter9X = 120;
    subTimeLimitLetter9Y = 0xff87;
    subTimeLimitLetter9Width = 17;
    subTimeLimitLetter9Height = 19;
    subTimeLimitLetter9U = 114;
    subTimeLimitLetter9V = 22;
    subTimeLimitLetter9Palette = 5;
    subTimeLimitLetter9Depth = 0x3c23d70a;
    subTimeLimitLetter9UpperLeftList = subMessageUpperLeftList;
    subTimeLimitLetter9UpperRightList = subMessageUpperRightList;
    subTimeLimitLetter9LowerLeftList = subMessageLowerLeftList;
    subTimeLimitLetter9LowerRightList = subMessageLowerRightList;
    if (screenSize != 2) {
        for (limitLetter = 0; limitLetter < 9; limitLetter++) {
            subTimeLimitLetters[limitLetter].upperLeftList = (DrawingList *)subMessageWholeList;
            subTimeLimitLetters[limitLetter].upperRightList = 0;
            subTimeLimitLetters[limitLetter].lowerLeftList = 0;
            subTimeLimitLetters[limitLetter].lowerRightList = 0;
        }
    }
    subPauseLetters[0].x = 0xffb8;
    subPauseLetters[0].y = 0xffe4;
    subPauseLetters[0].width = 17;
    subPauseLetters[0].height = 19;
    subPauseLetters[0].u = 40;
    subPauseLetters[0].v = 22;
    subPauseLetters[0].palette = 1;
    subPauseLetters[0].depth = 0x3c23d70a;
    subPauseLetters[0].upperLeftList = (DrawingList *)subMessageUpperLeftList;
    subPauseLetters[0].upperRightList = subMessageUpperRightList;
    subPauseLetters[0].lowerLeftList = subMessageLowerLeftList;
    subPauseLetters[0].lowerRightList = subMessageLowerRightList;
    subPauseLetter2X = 0xffd0;
    subPauseLetter2Y = 0xffe4;
    subPauseLetter2Width = 19;
    subPauseLetter2Height = 19;
    subPauseLetter2U = 0;
    subPauseLetter2V = 0;
    subPauseLetter2Palette = 1;
    subPauseLetter2Depth = 0x3c23d70a;
    subPauseLetter2UpperLeftList = subMessageUpperLeftList;
    subPauseLetter2UpperRightList = subMessageUpperRightList;
    subPauseLetter2LowerLeftList = subMessageLowerLeftList;
    subPauseLetter2LowerRightList = subMessageLowerRightList;
    subPauseLetter3X = 0xffee;
    subPauseLetter3Y = 0xffe4;
    subPauseLetter3Width = 19;
    subPauseLetter3Height = 20;
    subPauseLetter3U = 132;
    subPauseLetter3V = 22;
    subPauseLetter3Palette = 1;
    subPauseLetter3Depth = 0x3c23d70a;
    subPauseLetter3UpperLeftList = subMessageUpperLeftList;
    subPauseLetter3UpperRightList = subMessageUpperRightList;
    subPauseLetter3LowerLeftList = subMessageLowerLeftList;
    subPauseLetter3LowerRightList = subMessageLowerRightList;
    subPauseLetter4X = 16;
    subPauseLetter4Y = 0xffe4;
    subPauseLetter4Width = 14;
    subPauseLetter4Height = 20;
    subPauseLetter4U = 99;
    subPauseLetter4V = 22;
    subPauseLetter4Palette = 1;
    subPauseLetter4Depth = 0x3c23d70a;
    subPauseLetter4UpperLeftList = subMessageUpperLeftList;
    subPauseLetter4UpperRightList = subMessageUpperRightList;
    subPauseLetter4LowerLeftList = subMessageLowerLeftList;
    subPauseLetter4LowerRightList = subMessageLowerRightList;
    subPauseLetter5X = 40;
    subPauseLetter5Y = 0xffe4;
    subPauseLetter5Width = 17;
    subPauseLetter5Height = 19;
    subPauseLetter5U = 77;
    subPauseLetter5V = 0;
    subPauseLetter5Palette = 1;
    subPauseLetter5Depth = 0x3c23d70a;
    subPauseLetter5UpperLeftList = subMessageUpperLeftList;
    subPauseLetter5UpperRightList = subMessageUpperRightList;
    subPauseLetter5LowerLeftList = subMessageLowerLeftList;
    subPauseLetter5LowerRightList = subMessageLowerRightList;
    if (screenSize != 2) {
        for (thePauseLetter = 0; thePauseLetter < 5; thePauseLetter++) {
            subPauseLetters[thePauseLetter].upperLeftList = (DrawingList *)subMessageWholeList;
            subPauseLetters[thePauseLetter].upperRightList = 0;
            subPauseLetters[thePauseLetter].lowerLeftList = 0;
            subPauseLetters[thePauseLetter].lowerRightList = 0;
        }
    }
    subQuitAnswerIsNo = 0;
    subQuitLetters[0].x = 0xffb4;
    subQuitLetters[0].y = 0xff70;
    subQuitLetters[0].width = 20;
    subQuitLetters[0].height = 23;
    subQuitLetters[0].u = 58;
    subQuitLetters[0].v = 22;
    subQuitLetters[0].palette = 5;
    subQuitLetters[0].depth = 0x3c23d70a;
    subQuitLetters[0].upperLeftList = (DrawingList *)subMessageUpperLeftList;
    subQuitLetters[0].upperRightList = subMessageUpperRightList;
    subQuitLetters[0].lowerLeftList = subMessageLowerLeftList;
    subQuitLetters[0].lowerRightList = subMessageLowerRightList;
    subQuitLetter2X = 0xffdc;
    subQuitLetter2Y = 0xff70;
    subQuitLetter2Width = 19;
    subQuitLetter2Height = 20;
    subQuitLetter2U = 132;
    subQuitLetter2V = 22;
    subQuitLetter2Palette = 5;
    subQuitLetter2Depth = 0x3c23d70a;
    subQuitLetter2UpperLeftList = subMessageUpperLeftList;
    subQuitLetter2UpperRightList = subMessageUpperRightList;
    subQuitLetter2LowerLeftList = subMessageLowerLeftList;
    subQuitLetter2LowerRightList = subMessageLowerRightList;
    subQuitLetter3X = 4;
    subQuitLetter3Y = 0xff70;
    subQuitLetter3Width = 11;
    subQuitLetter3Height = 19;
    subQuitLetter3U = 155;
    subQuitLetter3V = 0;
    subQuitLetter3Palette = 5;
    subQuitLetter3Depth = 0x3c23d70a;
    subQuitLetter3UpperLeftList = subMessageUpperLeftList;
    subQuitLetter3UpperRightList = subMessageUpperRightList;
    subQuitLetter3LowerLeftList = subMessageLowerLeftList;
    subQuitLetter3LowerRightList = subMessageLowerRightList;
    subQuitLetter4X = 28;
    subQuitLetter4Y = 0xff70;
    subQuitLetter4Width = 17;
    subQuitLetter4Height = 19;
    subQuitLetter4U = 114;
    subQuitLetter4V = 22;
    subQuitLetter4Palette = 5;
    subQuitLetter4Depth = 0x3c23d70a;
    subQuitLetter4UpperLeftList = subMessageUpperLeftList;
    subQuitLetter4UpperRightList = subMessageUpperRightList;
    subQuitLetter4LowerLeftList = subMessageLowerLeftList;
    subQuitLetter4LowerRightList = subMessageLowerRightList;
    subQuitLetter5X = 66;
    subQuitLetter5Y = 0xff70;
    subQuitLetter5Width = 12;
    subQuitLetter5Height = 20;
    subQuitLetter5U = 176;
    subQuitLetter5V = 48;
    subQuitLetter5Palette = 5;
    subQuitLetter5Depth = 0x3c23d70a;
    subQuitLetter5UpperLeftList = subMessageUpperLeftList;
    subQuitLetter5UpperRightList = subMessageUpperRightList;
    subQuitLetter5LowerLeftList = subMessageLowerLeftList;
    subQuitLetter5LowerRightList = subMessageLowerRightList;
    subQuitLetter6X = 0xffcc;
    subQuitLetter6Y = 0xffa8;
    subQuitLetter6Width = 19;
    subQuitLetter6Height = 19;
    subQuitLetter6U = 218;
    subQuitLetter6V = 22;
    subQuitLetter6Palette = 5;
    subQuitLetter6Depth = 0x3c23d70a;
    subQuitLetter6UpperLeftList = (DrawingList *)subMessageUpperLeftList;
    subQuitLetter6UpperRightList = subMessageUpperRightList;
    subQuitLetter6LowerLeftList = subMessageLowerLeftList;
    subQuitLetter6LowerRightList = subMessageLowerRightList;
    subQuitLetter7X = 0xfff2;
    subQuitLetter7Y = 0xffa8;
    subQuitLetter7Width = 10;
    subQuitLetter7Height = 19;
    subQuitLetter7U = 160;
    subQuitLetter7V = 48;
    subQuitLetter7Palette = 5;
    subQuitLetter7Depth = 0x3c23d70a;
    subQuitLetter7UpperLeftList = (DrawingList *)subMessageUpperLeftList;
    subQuitLetter7UpperRightList = subMessageUpperRightList;
    subQuitLetter7LowerLeftList = subMessageLowerLeftList;
    subQuitLetter7LowerRightList = subMessageLowerRightList;
    subQuitLetter8X = 10;
    subQuitLetter8Y = 0xffa8;
    subQuitLetter8Width = 19;
    subQuitLetter8Height = 20;
    subQuitLetter8U = 0;
    subQuitLetter8V = 22;
    subQuitLetter8Palette = 5;
    subQuitLetter8Depth = 0x3c23d70a;
    subQuitLetter8UpperLeftList = (DrawingList *)subMessageUpperLeftList;
    subQuitLetter8UpperRightList = subMessageUpperRightList;
    subQuitLetter8LowerLeftList = subMessageLowerLeftList;
    subQuitLetter8LowerRightList = subMessageLowerRightList;
    if (screenSize != 2) {
        for (quitIndex = 0; quitIndex < 8; quitIndex++) {
            subQuitLetters[quitIndex].upperLeftList = (DrawingList *)subMessageWholeList;
            subQuitLetters[quitIndex].upperRightList = 0;
            subQuitLetters[quitIndex].lowerLeftList = 0;
            subQuitLetters[quitIndex].lowerRightList = 0;
        }
    }
    subTargetLetters[0].x = 0xff4c;
    subTargetLetters[0].y = 0xff68;
    subTargetLetters[0].width = 17;
    subTargetLetters[0].height = 19;
    subTargetLetters[0].u = 114;
    subTargetLetters[0].v = 22;
    subTargetLetters[0].palette = 7;
    subTargetLetters[0].depth = 0x3c23d70a;
    subTargetLetters[0].upperLeftList = (DrawingList *)subMessageUpperLeftList;
    subTargetLetters[0].upperRightList = subMessageUpperRightList;
    subTargetLetters[0].lowerLeftList = subMessageLowerLeftList;
    subTargetLetters[0].lowerRightList = subMessageLowerRightList;
    subTargetLetter2X = 0xff6a;
    subTargetLetter2Y = 0xff68;
    subTargetLetter2Width = 19;
    subTargetLetter2Height = 19;
    subTargetLetter2U = 0;
    subTargetLetter2V = 0;
    subTargetLetter2Palette = 7;
    subTargetLetter2Depth = 0x3c23d70a;
    subTargetLetter2UpperLeftList = subMessageUpperLeftList;
    subTargetLetter2UpperRightList = subMessageUpperRightList;
    subTargetLetter2LowerLeftList = subMessageLowerLeftList;
    subTargetLetter2LowerRightList = subMessageLowerRightList;
    subTargetLetter3X = 0xff8e;
    subTargetLetter3Y = 0xff68;
    subTargetLetter3Width = 19;
    subTargetLetter3Height = 19;
    subTargetLetter3U = 79;
    subTargetLetter3V = 22;
    subTargetLetter3Palette = 7;
    subTargetLetter3Depth = 0x3c23d70a;
    subTargetLetter3UpperLeftList = subMessageUpperLeftList;
    subTargetLetter3UpperRightList = subMessageUpperRightList;
    subTargetLetter3LowerLeftList = subMessageLowerLeftList;
    subTargetLetter3LowerRightList = subMessageLowerRightList;
    subTargetLetter4X = 0xffb2;
    subTargetLetter4Y = 0xff68;
    subTargetLetter4Width = 20;
    subTargetLetter4Height = 20;
    subTargetLetter4U = 112;
    subTargetLetter4V = 0;
    subTargetLetter4Palette = 7;
    subTargetLetter4Depth = 0x3c23d70a;
    subTargetLetter4UpperLeftList = subMessageUpperLeftList;
    subTargetLetter4UpperRightList = subMessageUpperRightList;
    subTargetLetter4LowerLeftList = subMessageLowerLeftList;
    subTargetLetter4LowerRightList = subMessageLowerRightList;
    subTargetLetter5X = 0xffd8;
    subTargetLetter5Y = 0xff68;
    subTargetLetter5Width = 17;
    subTargetLetter5Height = 19;
    subTargetLetter5U = 77;
    subTargetLetter5V = 0;
    subTargetLetter5Palette = 7;
    subTargetLetter5Depth = 0x3c23d70a;
    subTargetLetter5UpperLeftList = subMessageUpperLeftList;
    subTargetLetter5UpperRightList = subMessageUpperRightList;
    subTargetLetter5LowerLeftList = subMessageLowerLeftList;
    subTargetLetter5LowerRightList = subMessageLowerRightList;
    subTargetLetter6X = 0xfffa;
    subTargetLetter6Y = 0xff68;
    subTargetLetter6Width = 17;
    subTargetLetter6Height = 19;
    subTargetLetter6U = 114;
    subTargetLetter6V = 22;
    subTargetLetter6Palette = 7;
    subTargetLetter6Depth = 0x3c23d70a;
    subTargetLetter6UpperLeftList = subMessageUpperLeftList;
    subTargetLetter6UpperRightList = subMessageUpperRightList;
    subTargetLetter6LowerLeftList = subMessageLowerLeftList;
    subTargetLetter6LowerRightList = subMessageLowerRightList;
    subTargetLetter7X = 50;
    subTargetLetter7Y = 0xff68;
    subTargetLetter7Width = 13;
    subTargetLetter7Height = 20;
    subTargetLetter7U = 0;
    subTargetLetter7V = 48;
    subTargetLetter7Palette = 7;
    subTargetLetter7Depth = 0x3c23d70a;
    subTargetLetter7UpperLeftList = subMessageUpperLeftList;
    subTargetLetter7UpperRightList = subMessageUpperRightList;
    subTargetLetter7LowerLeftList = subMessageLowerLeftList;
    subTargetLetter7LowerRightList = subMessageLowerRightList;
    subTargetLetter8X = 80;
    subTargetLetter8Y = 0xff68;
    subTargetLetter8Width = 13;
    subTargetLetter8Height = 20;
    subTargetLetter8U = 0;
    subTargetLetter8V = 48;
    subTargetLetter8Palette = 7;
    subTargetLetter8Depth = 0x3c23d70a;
    subTargetLetter8UpperLeftList = subMessageUpperLeftList;
    subTargetLetter8UpperRightList = subMessageUpperRightList;
    subTargetLetter8LowerLeftList = subMessageLowerLeftList;
    subTargetLetter8LowerRightList = subMessageLowerRightList;
    subTargetLetter9X = 108;
    subTargetLetter9Y = 0xff68;
    subTargetLetter9Width = 10;
    subTargetLetter9Height = 19;
    subTargetLetter9U = 160;
    subTargetLetter9V = 48;
    subTargetLetter9Palette = 7;
    subTargetLetter9Depth = 0x3c23d70a;
    subTargetLetter9UpperLeftList = subMessageUpperLeftList;
    subTargetLetter9UpperRightList = subMessageUpperRightList;
    subTargetLetter9LowerLeftList = subMessageLowerLeftList;
    subTargetLetter9LowerRightList = subMessageLowerRightList;
    subTargetLetter10X = 130;
    subTargetLetter10Y = 0xff68;
    subTargetLetter10Width = 13;
    subTargetLetter10Height = 20;
    subTargetLetter10U = 0;
    subTargetLetter10V = 48;
    subTargetLetter10Palette = 7;
    subTargetLetter10Depth = 0x3c23d70a;
    subTargetLetter10UpperLeftList = subMessageUpperLeftList;
    subTargetLetter10UpperRightList = subMessageUpperRightList;
    subTargetLetter10LowerLeftList = subMessageLowerLeftList;
    subTargetLetter10LowerRightList = subMessageLowerRightList;
    subTargetLetter11X = 160;
    subTargetLetter11Y = 0xff68;
    subTargetLetter11Width = 13;
    subTargetLetter11Height = 20;
    subTargetLetter11U = 0;
    subTargetLetter11V = 48;
    subTargetLetter11Palette = 7;
    subTargetLetter11Depth = 0x3c23d70a;
    subTargetLetter11UpperLeftList = subMessageUpperLeftList;
    subTargetLetter11UpperRightList = subMessageUpperRightList;
    subTargetLetter11LowerLeftList = subMessageLowerLeftList;
    subTargetLetter11LowerRightList = subMessageLowerRightList;
    if (screenSize != 2) {
        for (targetIndex = 0; targetIndex < 11; targetIndex++) {
            subTargetLetters[targetIndex].upperLeftList = (DrawingList *)subMessageWholeList;
            subTargetLetters[targetIndex].upperRightList = 0;
            subTargetLetters[targetIndex].lowerLeftList = 0;
            subTargetLetters[targetIndex].lowerRightList = 0;
        }
    }
    subScoreLetters[0].x = 0xff4c;
    subScoreLetters[0].y = 0xffe0;
    subScoreLetters[0].width = 14;
    subScoreLetters[0].height = 20;
    subScoreLetters[0].u = 99;
    subScoreLetters[0].v = 22;
    subScoreLetters[0].palette = 5;
    subScoreLetters[0].depth = 0x3c23d70a;
    subScoreLetters[0].upperLeftList = (DrawingList *)subMessageUpperLeftList;
    subScoreLetters[0].upperRightList = subMessageUpperRightList;
    subScoreLetters[0].lowerLeftList = subMessageLowerLeftList;
    subScoreLetters[0].lowerRightList = subMessageLowerRightList;
    subScoreLetter2X = 0xff6c;
    subScoreLetter2Y = 0xffe0;
    subScoreLetter2Width = 18;
    subScoreLetter2Height = 20;
    subScoreLetter2U = 39;
    subScoreLetter2V = 0;
    subScoreLetter2Palette = 5;
    subScoreLetter2Depth = 0x3c23d70a;
    subScoreLetter2UpperLeftList = subMessageUpperLeftList;
    subScoreLetter2UpperRightList = subMessageUpperRightList;
    subScoreLetter2LowerLeftList = subMessageLowerLeftList;
    subScoreLetter2LowerRightList = subMessageLowerRightList;
    subScoreLetter3X = 0xff92;
    subScoreLetter3Y = 0xffe0;
    subScoreLetter3Width = 20;
    subScoreLetter3Height = 20;
    subScoreLetter3U = 20;
    subScoreLetter3V = 22;
    subScoreLetter3Palette = 5;
    subScoreLetter3Depth = 0x3c23d70a;
    subScoreLetter3UpperLeftList = subMessageUpperLeftList;
    subScoreLetter3UpperRightList = subMessageUpperRightList;
    subScoreLetter3LowerLeftList = subMessageLowerLeftList;
    subScoreLetter3LowerRightList = subMessageLowerRightList;
    subScoreLetter4X = 0xffb8;
    subScoreLetter4Y = 0xffe0;
    subScoreLetter4Width = 19;
    subScoreLetter4Height = 19;
    subScoreLetter4U = 79;
    subScoreLetter4V = 22;
    subScoreLetter4Palette = 5;
    subScoreLetter4Depth = 0x3c23d70a;
    subScoreLetter4UpperLeftList = subMessageUpperLeftList;
    subScoreLetter4UpperRightList = subMessageUpperRightList;
    subScoreLetter4LowerLeftList = subMessageLowerLeftList;
    subScoreLetter4LowerRightList = subMessageLowerRightList;
    subScoreLetter5X = 0xffde;
    subScoreLetter5Y = 0xffe0;
    subScoreLetter5Width = 17;
    subScoreLetter5Height = 19;
    subScoreLetter5U = 77;
    subScoreLetter5V = 0;
    subScoreLetter5Palette = 5;
    subScoreLetter5Depth = 0x3c23d70a;
    subScoreLetter5UpperLeftList = subMessageUpperLeftList;
    subScoreLetter5UpperRightList = subMessageUpperRightList;
    subScoreLetter5LowerLeftList = subMessageLowerLeftList;
    subScoreLetter5LowerRightList = subMessageLowerRightList;
    subScoreLetter6X = 40;
    subScoreLetter6Y = 0xffe0;
    subScoreLetter6Width = 13;
    subScoreLetter6Height = 20;
    subScoreLetter6U = 0;
    subScoreLetter6V = 48;
    subScoreLetter6Palette = 5;
    subScoreLetter6Depth = 0x3c23d70a;
    subScoreLetter6UpperLeftList = subMessageUpperLeftList;
    subScoreLetter6UpperRightList = subMessageUpperRightList;
    subScoreLetter6LowerLeftList = subMessageLowerLeftList;
    subScoreLetter6LowerRightList = subMessageLowerRightList;
    subScoreLetter7X = 70;
    subScoreLetter7Y = 0xffe0;
    subScoreLetter7Width = 13;
    subScoreLetter7Height = 20;
    subScoreLetter7U = 0;
    subScoreLetter7V = 48;
    subScoreLetter7Palette = 5;
    subScoreLetter7Depth = 0x3c23d70a;
    subScoreLetter7UpperLeftList = subMessageUpperLeftList;
    subScoreLetter7UpperRightList = subMessageUpperRightList;
    subScoreLetter7LowerLeftList = subMessageLowerLeftList;
    subScoreLetter7LowerRightList = subMessageLowerRightList;
    subScoreLetter8X = 100;
    subScoreLetter8Y = 0xffe0;
    subScoreLetter8Width = 13;
    subScoreLetter8Height = 20;
    subScoreLetter8U = 0;
    subScoreLetter8V = 48;
    subScoreLetter8Palette = 5;
    subScoreLetter8Depth = 0x3c23d70a;
    subScoreLetter8UpperLeftList = subMessageUpperLeftList;
    subScoreLetter8UpperRightList = subMessageUpperRightList;
    subScoreLetter8LowerLeftList = subMessageLowerLeftList;
    subScoreLetter8LowerRightList = subMessageLowerRightList;
    subScoreLetter9X = 130;
    subScoreLetter9Y = 0xffe0;
    subScoreLetter9Width = 13;
    subScoreLetter9Height = 20;
    subScoreLetter9U = 0;
    subScoreLetter9V = 48;
    subScoreLetter9Palette = 5;
    subScoreLetter9Depth = 0x3c23d70a;
    subScoreLetter9UpperLeftList = subMessageUpperLeftList;
    subScoreLetter9UpperRightList = subMessageUpperRightList;
    subScoreLetter9LowerLeftList = subMessageLowerLeftList;
    subScoreLetter9LowerRightList = subMessageLowerRightList;
    subScoreLetter10X = 160;
    subScoreLetter10Y = 0xffe0;
    subScoreLetter10Width = 13;
    subScoreLetter10Height = 20;
    subScoreLetter10U = 0;
    subScoreLetter10V = 48;
    subScoreLetter10Palette = 5;
    subScoreLetter10Depth = 0x3c23d70a;
    subScoreLetter10UpperLeftList = subMessageUpperLeftList;
    subScoreLetter10UpperRightList = subMessageUpperRightList;
    subScoreLetter10LowerLeftList = subMessageLowerLeftList;
    subScoreLetter10LowerRightList = subMessageLowerRightList;
    if (screenSize != 2) {
        for (scoreLetter = 0; scoreLetter < 10; scoreLetter++) {
            subScoreLetters[scoreLetter].upperLeftList = (DrawingList *)subMessageWholeList;
            subScoreLetters[scoreLetter].upperRightList = 0;
            subScoreLetters[scoreLetter].lowerLeftList = 0;
            subScoreLetters[scoreLetter].lowerRightList = 0;
        }
    }
}
