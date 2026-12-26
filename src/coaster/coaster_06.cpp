#include "game.h"

/* WHAT IT DOES: Works out the two planes that bound the view of the coaster on the left and on
 *      the right.
 * HOW: Takes the four corners of the screen, 160 by 120 at depth 256, a quarter of each, and
 *      gets a normal from the two left corners and one from the two right corners. The constant
 *      of each plane makes a corner of its own side give 0. The value of a corner of the other
 *      side is kept as the sign for inside, and the length of each normal is kept too.
 * Entry: none.
 * Exit: nothing; both planes, the signs for inside and the lengths are set. */
/* @implements 0x005EE9C0 ff7 SetUpCoasterSidePlanes */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetUpCoasterSidePlanes(void)
{
    int lowerRightX;
    int oneLowerRightY;
    int lowerRightZNow;
    int myLowerRightRest;
    int upperRightX;
    int upperRightY;
    int upperRightZ;
    int upperRightRest;
    int leftLowXUsed;
    int lowerLeftYKept;
    int leftLowZUsed;
    int leftLowRest;
    int myLeftHighX;
    int upperLeftY;
    int thisLeftHighZ;
    int upperLeftRest;
    int theQuarterRightHighX;
    int curQuarterRightHighY;
    int curQuarterRightHighZ;
    int spare;
    int rightLowQuarterXKept;
    int theRightLowQuarterY;
    int quarterRightLowZUsed;
    int thisUnused;
    int quarterLeftHighX;
    int theQuarterLeftHighY;
    int this_quarter_left_high_z;
    int unused;
    int ownQuarterLeftLowX;
    int leftLowQuarterY;
    int quarterLeftLowZ;
    int unusedNow;

    leftLowXUsed = -160;
    lowerLeftYKept = 120;
    leftLowZUsed = 256;
    memset(&leftLowRest, 0, 4);
    lowerRightX = 160;
    oneLowerRightY = 120;
    lowerRightZNow = 256;
    memset(&myLowerRightRest, 0, 4);
    myLeftHighX = -160;
    upperLeftY = -120;
    thisLeftHighZ = 256;
    memset(&upperLeftRest, 0, 4);
    upperRightX = 160;
    upperRightY = -120;
    upperRightZ = 256;
    memset(&upperRightRest, 0, 4);
    quarterLeftHighX = myLeftHighX >> 2;
    theQuarterLeftHighY = upperLeftY >> 2;
    this_quarter_left_high_z = thisLeftHighZ >> 2;
    ownQuarterLeftLowX = leftLowXUsed >> 2;
    leftLowQuarterY = lowerLeftYKept >> 2;
    quarterLeftLowZ = leftLowZUsed >> 2;
    theQuarterRightHighX = upperRightX >> 2;
    curQuarterRightHighY = upperRightY >> 2;
    curQuarterRightHighZ = upperRightZ >> 2;
    rightLowQuarterXKept = lowerRightX >> 2;
    theRightLowQuarterY = oneLowerRightY >> 2;
    quarterRightLowZUsed = lowerRightZNow >> 2;
    PsxOuterProduct0((EffectScratchWork *)&quarterLeftHighX, (EffectScratchWork *)&ownQuarterLeftLowX, (EffectScratchWork *)&leftNormalX);
    PsxOuterProduct0((EffectScratchWork *)&theQuarterRightHighX, (EffectScratchWork *)&rightLowQuarterXKept, (EffectScratchWork *)&rightNormalX);
    leftPlaneConstant = -(leftNormalX * (myLeftHighX >> 2)) - leftNormalY * (upperLeftY >> 2) - leftNormalZ * (thisLeftHighZ >> 2);
    rightPlaneConstant = -(rightNormalX * (upperRightX >> 2)) - rightNormalY * (upperRightY >> 2) - rightNormalZ * (upperRightZ >> 2);
    leftInsideSign = leftNormalX * (upperRightX >> 2) + leftNormalY * (upperRightY >> 2) + leftNormalZ * (upperRightZ >> 2) + leftPlaneConstant;
    rightInsideSign = rightNormalX * (myLeftHighX >> 2) + rightNormalY * (upperLeftY >> 2) + rightNormalZ * (thisLeftHighZ >> 2) + rightPlaneConstant;
    leftNormalLength = PsxSquareRoot0(leftNormalX * leftNormalX + leftNormalY * leftNormalY + leftNormalZ * leftNormalZ);
    rightNormalLength = PsxSquareRoot0(rightNormalX * rightNormalX + rightNormalY * rightNormalY + rightNormalZ * rightNormalZ);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells whether a point with 32-bit coordinates lies between the two side planes.
 * HOW: Puts the point into both plane equations and compares the signs with the signs for
 *      inside.
 * Entry: the point.
 * Exit: 1 when it is strictly inside both planes, else 0. */
/* @implements 0x005EEC25 ff7 IsPointInCoasterView */
int IsPointInCoasterView(CoasterViewPoint *point)
{
    int theLeftValue;
    int insideRight;
    int insideLeft;
    int valueRight;

    insideLeft = 0;
    insideRight = insideLeft;
    theLeftValue = leftNormalX * (point->x >> 2) + leftNormalY * (point->y >> 2) + leftNormalZ * (point->z >> 2) + leftPlaneConstant;
    valueRight = rightNormalX * (point->x >> 2) + rightNormalY * (point->y >> 2) + rightNormalZ * (point->z >> 2) + rightPlaneConstant;
    if (theLeftValue > 0 && leftInsideSign > 0) {
        insideLeft = 1;
    }
    if (theLeftValue < 0 && leftInsideSign < 0) {
        insideLeft = 1;
    }
    if (valueRight > 0 && rightInsideSign > 0) {
        insideRight = 1;
    }
    if (valueRight < 0 && rightInsideSign < 0) {
        insideRight = 1;
    }
    return insideLeft & insideRight;
}

/* WHAT IT DOES: Tells whether a point with 16-bit coordinates lies between the two side planes.
 * HOW: The same test as for a point with 32-bit coordinates, on the other kind of point.
 *      Nothing calls it.
 * Entry: the point.
 * Exit: 1 when it is strictly inside both planes, else 0. */
/* @implements 0x005EED1E ff7 IsShortPointInCoasterView */
int IsShortPointInCoasterView(PsxShortVector *point)
{
    int theLeftValue;
    int insideRight;
    int insideLeft;
    int valueRight;

    insideLeft = 0;
    insideRight = insideLeft;
    theLeftValue = leftNormalX * (point->x >> 2) + leftNormalY * (point->y >> 2) + leftNormalZ * (point->z >> 2) + leftPlaneConstant;
    valueRight = rightNormalX * (point->x >> 2) + rightNormalY * (point->y >> 2) + rightNormalZ * (point->z >> 2) + rightPlaneConstant;
    if (theLeftValue > 0 && leftInsideSign > 0) {
        insideLeft = 1;
    }
    if (theLeftValue < 0 && leftInsideSign < 0) {
        insideLeft = 1;
    }
    if (valueRight > 0 && rightInsideSign > 0) {
        insideRight = 1;
    }
    if (valueRight < 0 && rightInsideSign < 0) {
        insideRight = 1;
    }
    return insideLeft & insideRight;
}

/* WHAT IT DOES: Gives the value of a point in the equation of the left plane of the coaster's
 *      view.
 * HOW: A quarter of each coordinate times the plane's normal, plus its constant. Nothing calls
 *      it.
 * Entry: x, y and z.
 * Exit: the value; 0 means on the plane. */
/* @implements 0x005EEE1D ff7 GetLeftPlaneValue */
int GetLeftPlaneValue(int pointX, int pointY, int pointZ)
{
    return leftNormalX * (pointX >> 2) + leftNormalY * (pointY >> 2) + leftNormalZ * (pointZ >> 2) + leftPlaneConstant;
}

/* WHAT IT DOES: Gives the value of a point in the equation of the right plane of the coaster's
 *      view.
 * HOW: A quarter of each coordinate times the plane's normal, plus its constant. Nothing calls
 *      it.
 * Entry: x, y and z.
 * Exit: the value; 0 means on the plane. */
/* @implements 0x005EEE5A ff7 GetRightPlaneValue */
int GetRightPlaneValue(int pointX, int pointY, int pointZ)
{
    return rightNormalX * (pointX >> 2) + rightNormalY * (pointY >> 2) + rightNormalZ * (pointZ >> 2) + rightPlaneConstant;
}

/* WHAT IT DOES: Tells whether a point lies between the two side planes, with a margin.
 * HOW: For each plane the point passes when it is inside or on it. If not, it passes when its
 *      value, divided by the length of the plane's normal, is below the margin. Nothing calls
 *      it.
 * Entry: the point, and the margin.
 * Exit: 1 when both planes pass, else 0. */
/* @implements 0x005EEE97 ff7 IsPointNearCoasterView */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int IsPointNearCoasterView(CoasterMarginPoint *point, s16 margin)
{
    int insideLeft;
    int valueLeft;
    int rightPasses;
    int valueRight;
    int distance;

    insideLeft = 0;
    rightPasses = 0;
    valueLeft = leftNormalX * (point->x >> 2) + leftNormalY * (point->y >> 2) + leftNormalZ * (point->z >> 2) + leftPlaneConstant;
    if (leftInsideSign > 0 && valueLeft >= 0) {
        insideLeft = 1;
    }
    if (leftInsideSign < 0 && valueLeft <= 0) {
        insideLeft = 1;
    }
    if (!insideLeft) {
        distance = abs(valueLeft) / leftNormalLength;
        if (distance < margin) {
            insideLeft = 1;
        }
    }
    valueRight = rightNormalX * (point->x >> 2) + rightNormalY * (point->y >> 2) + rightNormalZ * (point->z >> 2) + rightPlaneConstant;
    if (rightInsideSign > 0 && valueRight >= 0) {
        rightPasses = 1;
    }
    if (rightInsideSign < 0 && valueRight <= 0) {
        rightPasses = 1;
    }
    if (!rightPasses) {
        distance = abs(valueRight) / rightNormalLength;
        if (distance < margin) {
            rightPasses = 1;
        }
    }
    return insideLeft & rightPasses;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells whether a point lies on the inner side of the left plane, with a margin.
 * HOW: It passes when it is inside or on the plane, or when its value, divided by the length of
 *      the plane's normal, is below the margin. Nothing calls it.
 * Entry: x, y and z of the point, and the margin.
 * Exit: 1 when it passes, else 0. */
/* @implements 0x005EEFE1 ff7 IsInsideLeftPlane */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int IsInsideLeftPlane(int pointX, int pointY, int pointZ, s16 margin)
{
    int passes;
    int distance;
    int value;

    passes = 0;
    value = leftNormalX * (pointX >> 2) + leftNormalY * (pointY >> 2) + leftNormalZ * (pointZ >> 2) + leftPlaneConstant;
    if (leftInsideSign > 0 && value >= 0) {
        passes = 1;
    }
    if (leftInsideSign < 0 && value <= 0) {
        passes = 1;
    }
    if (!passes) {
        distance = abs(value) / leftNormalLength;
        if (distance < margin) {
            passes = 1;
        }
    }
    return passes;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells whether a point lies on the inner side of the right plane, with a margin.
 * HOW: It passes when it is inside or on the plane, or when its value, divided by the length of
 *      the plane's normal, is below the margin. Nothing calls it.
 * Entry: x, y and z of the point, and the margin.
 * Exit: 1 when it passes, else 0. */
/* @implements 0x005EF084 ff7 IsInsideRightPlane */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int IsInsideRightPlane(int pointX, int pointY, int pointZ, s16 margin)
{
    int passes;
    int distance;
    int value;

    passes = 0;
    value = rightNormalX * (pointX >> 2) + rightNormalY * (pointY >> 2) + rightNormalZ * (pointZ >> 2) + rightPlaneConstant;
    if (rightInsideSign > 0 && value >= 0) {
        passes = 1;
    }
    if (rightInsideSign < 0 && value <= 0) {
        passes = 1;
    }
    if (!passes) {
        distance = abs(value) / rightNormalLength;
        if (distance < margin) {
            passes = 1;
        }
    }
    return passes;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
