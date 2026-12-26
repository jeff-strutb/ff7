/* @flags /Od /Ob1 */
#include "game.h"

/* WHAT IT DOES: Finds the paths of the track in the data and sets the values the camera starts
 *      with.
 * HOW: Block 6 holds the lengths of the paths and block 5 their starts. The three start values
 *      are not read again.
 * Entry: nothing.
 * Exit: nothing; the tables, the length of the ride and the mark for normal play are set. */
/* @implements 0x005EA830 ff7 SetUpCoasterTrack */
void SetUpCoasterTrack(void)
{
    int startsBlock;
    int *lengths;
    int lengthsOffset;

    lengthsOffset = CoasterBlockOffset(6);
    if (lengthsOffset >= coasterDataSize) {
        lengths = 0;
    } else {
        lengths = (int *)(coasterBlocks + lengthsOffset);
    }
    trackPathLengths = lengths;
    startsBlock = CoasterBlockOffset(5);
    trackPathStarts = startsBlock >= coasterDataSize ? 0 : (int *)(coasterBlocks + startsBlock);
    trackStartX = 0;
    trackStartY = -0x1b76;
    trackStartZ = 200;
    SelectTrackPath(0);
    normalPlay = 1;
}

/* WHAT IT DOES: Moves the camera along the track and lets the ride go faster downhill and
 *      slower uphill.
 * HOW: The camera stands 100 above the track. The position grows by the speed. The sine of the
 *      angle around x, divided by 15, is taken off the speed, but uphill only above 43000 and
 *      downhill only below 120000. The view matrix gets the angles with their signs turned
 *      over.
 * Entry: nothing.
 * Exit: nothing; the camera, the place on the track, the speed and the view matrix are set. */
/* @implements 0x005EA8E3 ff7 MoveCoasterCamera */
void MoveCoasterCamera(void)
{
    int thisPlaceX;
    int y;
    int placeZ;
    int thePlaceRest;
    s16 curTurn[2];
    s16 thisTurnSecond[2];
    s16 turnThird[2];
    s16 turnFourth[2];
    s16 oneTurnFifth[4];
    int matrixF[2];
    s16 curTrackAngles[2];
    s16 oneAngleZ;
    s16 viewAngles[2];
    s16 turnedRoll;
    int thisSlope;

    curTurn[0] = 0x1000;
    curTurn[1] = 0;
    thisTurnSecond[0] = 0;
    thisTurnSecond[1] = 0;
    turnThird[0] = 0x1000;
    turnThird[1] = 0;
    turnFourth[0] = 0;
    turnFourth[1] = 0;
    oneTurnFifth[0] = 0x1000;
    *(int *)((char *)oneTurnFifth + 2) = 0;
    *(int *)((char *)oneTurnFifth + 6) = 0;
    *(int *)((char *)matrixF + 2) = 0;
    GetTrackPlace(ridePosition, -100, (CoasterTarget *)&thisPlaceX, (PsxShortVector *)curTrackAngles);
    ridePosition += rideSpeed;
    ridePlaceX = thisPlaceX;
    ridePlaceY = y;
    ridePlaceZ = placeZ;
    ridePlaceRest = thePlaceRest;
    coasterCameraX = ridePlaceX;
    coasterCameraY = ridePlaceY;
    coasterCameraZ = ridePlaceZ;
    coasterCameraRest = ridePlaceRest;
    if (curTrackAngles[0] < 0) {
        curTrackAngles[0] += 0x1000;
    }
    thisSlope = PsxSin(curTrackAngles[0]) / 15;
    if (thisSlope > 0 && rideSpeed > 0xa7f8) {
        rideSpeed -= thisSlope;
    }
    if (thisSlope < 0 && rideSpeed < 0x1d4c0) {
        rideSpeed -= thisSlope;
    }
    viewAngles[0] = -curTrackAngles[0];
    viewAngles[1] = -curTrackAngles[1];
    turnedRoll = -oneAngleZ;
    PsxRotMatrixYXZ((EffectScratchVector *)viewAngles, (PsxMatrix *)curTurn);
    JoinCoasterMatrices((PsxMatrix *)curTurn, (PsxMatrix *)coasterViewMatrix, (PsxMatrix *)coasterViewMatrix);
}

/* WHAT IT DOES: Finds the points of one of the paths of the track.
 * HOW: Adds the start of the path to block 4 of the data. The length is always read from the
 *      first path.
 * Entry: the number of the path.
 * Exit: nothing; the address of the path and the length are set. */
/* @implements 0x005EAA63 ff7 SelectTrackPath */
void SelectTrackPath(u8 path)
{
    int pointsBlock;
    int pathStart;

    pathStart = trackPathStarts[path];
    pointsBlock = CoasterBlockOffset(4);
    trackPathPoints = (pointsBlock >= coasterDataSize ? 0 : coasterBlocks + pointsBlock) + pathStart;
    trackLength = *trackPathLengths;
}

/* WHAT IT DOES: Does nothing.
 * HOW: Empty; nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005EAACE ff7 ChangeTrackNothing */
void ChangeTrackNothing(void)
{
}
