#include "game.h"

/* WHAT IT DOES: Works out a matrix as seen from another one, mostly the camera.
 * HOW: Takes the difference of the two places, turns it back with the transposed first matrix,
 *      and multiplies the turns.
 * Entry: the matrix that looks, the matrix looked at, and the result.
 * Exit: nothing; the result is written. */
/* @implements 0x005D29A0 ff7 MakeMatrixRelative */
void MakeMatrixRelative(PsxTurnMatrix *view, PsxTurnMatrix *seen, PsxTurnMatrix *result)
{
    result->transX = seen->transX - view->transX;
    result->transY = seen->transY - view->transY;
    result->transZ = seen->transZ - view->transZ;
    PsxTransposeMatrix((int)view, result);
    PsxApplyMatrixLV((PsxMatrix *)result, (EffectScratchWork *)((int)result + 18), (EffectScratchWork *)((int)result + 18));
    PsxMulMatrix(result, (PsxMatrix *)seen);
}

/* WHAT IT DOES: Sets the matrix for a picture that faces the camera at a point, moved along the
 *      line of sight by a given depth.
 * HOW: Only the shift is worked out: the point goes through the camera matrix, and is then
 *      moved along the line of sight. The turn stays as it is.
 * Entry: the point, how far to move it from the camera, below 0 for nearer, and the matrix.
 * Exit: the matrix. */
/* @implements 0x005D2A15 ff7 PlaceBillboard */
PsxMatrix *PlaceBillboard(EffectScratchVector *position, int depthChange, PsxMatrix *matrix)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int flags;

    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans(position, (EffectScratchWork *)((int)matrix + 18), &flags);
    if (depthChange) {
        PsxVectorNormal((EffectScratchWork *)((int)matrix + 18), (EffectScratchWork *)&directionX);
        matrix->transX += directionX * depthChange >> 12;
        matrix->transY += directionY * depthChange >> 12;
        matrix->transZ += oneSightZ * depthChange >> 12;
    }
    return matrix;
}

/* WHAT IT DOES: Sets the matrix for a scaled picture that faces the camera at a point.
 * HOW: The turn has only the scale on its diagonal. The point goes through the camera matrix
 *      and is moved along the line of sight. The matrix is then made the present one.
 * Entry: the point, the scale with 0x1000 for 1, and how far to move the point from the camera,
 *        below 0 for nearer.
 * Exit: the matrix, which the next call uses again. */
/* @implements 0x005D2AB4 ff7 PlaceScaledBillboard */
PsxTurnMatrix *PlaceScaledBillboard(EffectScratchVector *position, s16 size, int depthChange)
{
    int directionX;
    int directionY;
    int oneSightZ;
    int unused;
    int flags;

    billboardScaleZ = size;
    billboardScaleY = billboardScaleZ;
    billboardMatrix = billboardScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans(position, (EffectScratchWork *)&billboardShiftX, &flags);
    if (depthChange) {
        PsxVectorNormal((EffectScratchWork *)&billboardShiftX, (EffectScratchWork *)&directionX);
        billboardShiftX += directionX * depthChange >> 12;
        billboardShiftY += directionY * depthChange >> 12;
        billboardShiftZ += oneSightZ * depthChange >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&billboardMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&billboardMatrix);
    return (PsxTurnMatrix *)&billboardMatrix;
}

/* WHAT IT DOES: Builds a turn matrix whose third column points along a direction.
 * HOW: Brings the direction to length 1, takes a level vector square to it as the first column,
 *      and the outer product of the two as the second.
 * Entry: the direction as the first three words of a matrix, and the matrix to fill.
 * Exit: nothing; the matrix is written. */
/* @implements 0x005D2B8F ff7 BuildDirectionMatrix */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void BuildDirectionMatrix(PsxMatrix *direction, PsxMatrix *matrix)
{
    int theDirectionX;
    int thisDirectionY;
    int directionZ;
    int ownUnused;
    int uprightX;
    int myUpY;
    int upZ;
    int clearedWork;
    int sideX;
    int ownSideY;
    int levelZ;
    int unused;

    uprightX = 0;
    myUpY = -0x1000;
    upZ = 0;
    memset(&clearedWork, 0, 4);
    theDirectionX = direction->m00;
    thisDirectionY = direction->m01;
    directionZ = direction->m02;
    PsxVectorNormal((EffectScratchWork *)&theDirectionX, (EffectScratchWork *)&theDirectionX);
    sideX = directionZ;
    ownSideY = 0;
    levelZ = -theDirectionX;
    PsxVectorNormal((EffectScratchWork *)&sideX, (EffectScratchWork *)&sideX);
    PsxOuterProduct12((ScaleWork *)&theDirectionX, (ScaleWork *)&sideX, (EffectScratchWork *)&uprightX);
    PsxVectorNormal((EffectScratchWork *)&uprightX, (EffectScratchWork *)&uprightX);
    matrix->m00 = sideX;
    matrix->m10 = ownSideY;
    matrix->m20 = levelZ;
    matrix->m01 = uprightX;
    matrix->m11 = myUpY;
    matrix->m21 = upZ;
    matrix->m02 = theDirectionX;
    matrix->m12 = thisDirectionY;
    matrix->m22 = directionZ;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Keeps the second column of a matrix and makes the other two square to it with
 *      length 1.
 * HOW: Brings the second column to length 1. The first column becomes a vector square to it
 *      without a third part, and the third column the outer product of the two.
 * Entry: the matrix.
 * Exit: nothing; the matrix is changed. */
/* @implements 0x005D2C8B ff7 OrthonormalizeFromSecondColumn */
void OrthonormalizeFromSecondColumn(PsxMatrixFromAxis *matrix)
{
    int thisAxisX;
    int axisY;
    int keptZ;
    int notUsed;
    int curSideX;
    int sideY;
    int sideZNow;
    int spare;
    s16 thirdX;
    s16 oneThirdY;
    s16 thirdZNow;
    int unused;

    thisAxisX = matrix->m01;
    axisY = matrix->m11;
    keptZ = matrix->m21;
    PsxVectorNormal((EffectScratchWork *)&thisAxisX, (EffectScratchWork *)&thisAxisX);
    matrix->m01 = thisAxisX;
    matrix->m11 = axisY;
    matrix->m21 = keptZ;
    curSideX = axisY;
    sideY = -thisAxisX;
    sideZNow = 0;
    PsxVectorNormal((EffectScratchWork *)&curSideX, (EffectScratchWork *)&curSideX);
    matrix->m00 = curSideX;
    matrix->m10 = sideY;
    matrix->m20 = sideZNow;
    PsxOuterProduct12((ScaleWork *)&curSideX, (ScaleWork *)&thisAxisX, (EffectScratchWork *)&thirdX);
    PsxVectorNormal((EffectScratchWork *)&thirdX, (EffectScratchWork *)&thirdX);
    matrix->m02 = thirdX;
    matrix->m12 = oneThirdY;
    matrix->m22 = thirdZNow;
}
