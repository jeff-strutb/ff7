#include "game.h"

/* WHAT IT DOES: Gives the middle of the aim points of several targets.
 * HOW: Adds up the places of the body part that effects are aimed at and divides by the number
 *      of targets. The point is written to the first three words of the record. An empty mask
 *      would divide by zero.
 * Entry: the target mask and the point to fill.
 * Exit: nothing; the point is written. */
/* @implements 0x005D2EB0 ff7 GetTargetsAimCentre */
void GetTargetsAimCentre(s16 targets, MovingEffectTask *point)
{
    int curSumX;
    int thisSumY;
    int sumZ;
    int notUsed;
    s16 place[2];
    s16 placeZ;
    s16 slot;
    s16 targetCount;

    targetCount = 0;
    sumZ = 0;
    thisSumY = sumZ;
    curSumX = thisSumY;
    for (slot = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            targetCount++;
            GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)place);
            curSumX += place[0];
            thisSumY += place[1];
            sumZ += placeZ;
        }
    }
    point->state = curSumX / targetCount;
    point->frame = thisSumY / targetCount;
    point->x = sumZ / targetCount;
}

/* WHAT IT DOES: Gives a random point at about a given distance from the middle.
 * HOW: Takes an upright vector whose length varies at random, down for a distance above 0 and
 *      up for one below 0, and turns it by random angles of up to 400 of 4096 about two axes.
 *      So all points lie within a cone and not on the whole sphere.
 * Entry: the distance, how much it may vary, and the point to fill.
 * Exit: nothing; the point is written. */
/* @implements 0x005D2F8C ff7 RandomPointOnSphere */
void RandomPointOnSphere(s16 distance, s16 spread, PointWork *point)
{
    s16 theTurn[2];
    s16 angleZ;
    int matrix[8];
    s16 theArm[2];
    s16 armZ;

    armZ = 0;
    theArm[0] = armZ;
    theArm[1] = distance + (rand() % spread * 2 - spread);
    theTurn[1] = 0;
    theTurn[0] = rand() % 800 - 400;
    angleZ = rand() % 800 - 400;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)theArm, point);
}

/* WHAT IT DOES: Sets the matrix for a turned picture with one scale.
 * HOW: The point goes through the camera matrix and is moved along the line of sight. The turn
 *      comes from three angles and is scaled alike in all directions. The shift lies inside the
 *      matrix, but in locals of its own.
 * Entry: the point, the angles, the scale with 0x1000 for 1, and how far to move the point from
 *        the camera, below 0 for nearer.
 * Exit: nothing; the present matrix is set. */
/* @implements 0x005D301C ff7 PlaceTurnedSprite */
void PlaceTurnedSprite(EffectScratchVector *position, EffectScratchVector *angles, s16 size, int depthChange)
{
    int theFlags[9];
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int matrixKept[4];
    int shiftX[1];
    int laterShift[2];
    int unusedUsed[2];
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans(position, (EffectScratchWork *)((char *)shiftX + 2), theFlags);
    if (depthChange) {
        PsxVectorNormal((EffectScratchWork *)((char *)shiftX + 2), (EffectScratchWork *)&directionX);
        *(int *)((char *)shiftX + 2) += directionX * depthChange >> 12;
        *(int *)((char *)laterShift + 2) += directionY * depthChange >> 12;
        *(int *)((char *)laterShift + 6) += oneSightZ * depthChange >> 12;
    }
    PsxRotMatrixYXZ(angles, (PsxMatrix *)matrixKept);
    scaleZ = size;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrixKept, (ScaleWork *)&scaleX);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixKept);
    PsxSetTransMatrix((PsxMatrixNode *)matrixKept);
}

/* WHAT IT DOES: Sets the matrix for a turned picture with a scale for each axis.
 * HOW: The point goes through the camera matrix and is moved along the line of sight. The turn
 *      comes from three angles and is scaled by the given vector. The shift lies inside the
 *      matrix, but in locals of its own.
 * Entry: the point, the angles, the three scales, and how far to move the point from the
 *        camera, below 0 for nearer.
 * Exit: nothing; the present matrix is set. */
/* @implements 0x005D30EB ff7 PlaceTurnedSpriteScaled */
void PlaceTurnedSpriteScaled(EffectScratchVector *position, EffectScratchVector *angles, ScaleWork *sizes, int depthChange)
{
    int theFlags[9];
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int matrixKept[4];
    int shiftX[1];
    int shiftYZ[2];
    int unusedKept[2];

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans(position, (EffectScratchWork *)((char *)shiftX + 2), theFlags);
    if (depthChange) {
        PsxVectorNormal((EffectScratchWork *)((char *)shiftX + 2), (EffectScratchWork *)&directionX);
        *(int *)((char *)shiftX + 2) += directionX * depthChange >> 12;
        *(int *)((char *)shiftYZ + 2) += directionY * depthChange >> 12;
        *(int *)((char *)shiftYZ + 6) += oneSightZ * depthChange >> 12;
    }
    PsxRotMatrixYXZ(angles, (PsxMatrix *)matrixKept);
    PsxScaleMatrix((PsxMatrix *)matrixKept, sizes);
    PsxSetRotMatrix((PsxTurnMatrix *)matrixKept);
    PsxSetTransMatrix((PsxMatrixNode *)matrixKept);
}
