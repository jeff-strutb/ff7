#include "game.h"

/* WHAT IT DOES: Gives the angle between two directions and the axis to turn around.
 * HOW: The axis is the outer product. Its length and the inner product give the angle by the
 *      arc tangent. Then the axis is brought to length 1.
 * Entry: the two directions with 0x1000 for 1, and the axis to fill.
 * Exit: the angle, 4096 being a full turn; the axis is written. */
/* @implements 0x005D31B0 ff7 AngleBetweenVectors */
int AngleBetweenVectors(ScaleWork *from, ScaleWork *to, EffectScratchWork *axis)
{
    int length;
    int angle;
    int unused[4];
    int curProduct;

    curProduct = from->scaleX * to->scaleX + from->scaleY * to->scaleY + from->scaleZ * to->scaleZ >> 12;
    PsxOuterProduct12(from, to, axis);
    length = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z >> 12;
    length = PsxSquareRoot12(length);
    angle = PsxArcTan(length, curProduct);
    PsxVectorNormal(axis, axis);
    return angle;
}

/* WHAT IT DOES: Builds the matrix of a turn around an axis.
 * HOW: The usual formula with sine, cosine and 1 less the cosine, in numbers of 1/4096.
 * Entry: the angle, the matrix to fill, and the axis with length 1.
 * Exit: nothing; the turn of the matrix is written. */
/* @implements 0x005D3261 ff7 BuildAxisAngleMatrix */
void BuildAxisAngleMatrix(int angle, PsxMatrix *matrix, EffectScratchWork *axis)
{
    int oneRestOfCosine;
    int squareX;
    int axisX;
    int zz;
    int ownAxisZ;
    int sinAngle;
    int cosine;
    int yy;
    int theAxisY;

    sinAngle = PsxSin(angle);
    cosine = PsxCos(angle);
    oneRestOfCosine = 0x1000 - cosine;
    axisX = axis->x;
    theAxisY = axis->y;
    ownAxisZ = axis->z;
    squareX = axisX * axisX >> 12;
    yy = theAxisY * theAxisY >> 12;
    zz = ownAxisZ * ownAxisZ >> 12;
    matrix->m00 = squareX + ((0x1000 - squareX) * cosine >> 12);
    matrix->m01 = ((axisX * theAxisY >> 12) * oneRestOfCosine >> 12) - (ownAxisZ * sinAngle >> 12);
    matrix->m02 = ((axisX * ownAxisZ >> 12) * oneRestOfCosine >> 12) + (theAxisY * sinAngle >> 12);
    matrix->m10 = ((axisX * theAxisY >> 12) * oneRestOfCosine >> 12) + (ownAxisZ * sinAngle >> 12);
    matrix->m11 = yy + ((0x1000 - yy) * cosine >> 12);
    matrix->m12 = ((theAxisY * ownAxisZ >> 12) * oneRestOfCosine >> 12) - (axisX * sinAngle >> 12);
    matrix->m20 = ((axisX * ownAxisZ >> 12) * oneRestOfCosine >> 12) - (theAxisY * sinAngle >> 12);
    matrix->m21 = ((theAxisY * ownAxisZ >> 12) * oneRestOfCosine >> 12) + (axisX * sinAngle >> 12);
    matrix->m22 = zz + ((0x1000 - zz) * cosine >> 12);
}

/* WHAT IT DOES: Moves a point square onto a plane.
 * HOW: Works out how far the point is from the plane along its normal and takes that much of
 *      the normal off.
 * Entry: the point, a point of the plane, and the normal of the plane with 0x1000 for 1.
 * Exit: nothing; the point is changed. */
/* @implements 0x005D33FD ff7 ProjectPointOntoPlane */
void ProjectPointOntoPlane(PsxShortVector *point, PsxShortVector *planePoint, ProjectionNormal *normal)
{
    int differenceX;
    int offsetY;
    int offsetZ;
    int unused;
    int distance;

    differenceX = point->x - planePoint->x;
    offsetY = point->y - planePoint->y;
    offsetZ = point->z - planePoint->z;
    distance = normal->x * differenceX + normal->y * offsetY + normal->z * offsetZ >> 12;
    point->x -= distance * normal->x >> 12;
    point->y -= distance * normal->y >> 12;
    point->z -= distance * normal->z >> 12;
}

/* WHAT IT DOES: Gives how far a point is from a plane measured straight up or down.
 * HOW: Takes the inner products of both points with the normal and divides their difference by
 *      that of the vertical. A plane that stands upright would divide by zero.
 * Entry: the point, a point of the plane, and the normal of the plane.
 * Exit: the distance. */
/* @implements 0x005D34BC ff7 DistanceDownToPlane */
s16 DistanceDownToPlane(PsxShortVector *point, PsxShortVector *planePoint, PlaneNormal *normal)
{
    int lineX;
    int curLineY;
    int ownLineZ;
    int unusedHeld;
    int height;
    int slope;
    int planeProduct;
    int myPointProduct;

    lineX = 0;
    curLineY = -0x1000;
    ownLineZ = 0;
    myPointProduct = point->x * normal->x + point->y * normal->y + point->z * normal->z;
    planeProduct = planePoint->x * normal->x + planePoint->y * normal->y + planePoint->z * normal->z;
    slope = lineX * normal->x + curLineY * normal->y + ownLineZ * normal->z >> 12;
    height = (planeProduct - myPointProduct) / slope;
    return height;
}

/* WHAT IT DOES: Changes to the other packet buffer of the effects each frame.
 * HOW: An effect task runs it. When it is the last task that is left it ends itself.
 * Entry: none.
 * Exit: nothing; the packet pointer is set. */
/* @implements 0x005D3571 ff7 SwapEffectPacketBuffer */
void SwapEffectPacketBuffer(void)
{
    effectPacketPointer = (PsxTexturedPacket *)(!drawBufferIndex ? effectPacketBufferA : effectPacketBufferB);
    if (effectTaskCount <= 1) {
        *effectPacketTask = -1;
    }
}
