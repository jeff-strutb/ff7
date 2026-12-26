#include "game.h"

/* WHAT IT DOES: Copies a PSX matrix with its shift.
 * HOW: Copies the nine numbers of the turn and the three of the shift one by one.
 * Entry: the matrix to fill, the matrix to copy.
 * Exit: nothing. */
/* @implements 0x005C6710 ff7 CopyPsxMatrix */
void CopyPsxMatrix(CopiedMatrix *target, SourceMatrix *source)
{
    target->m00 = source->m00;
    target->m10 = source->m10;
    target->m20 = source->m20;
    target->m01 = source->m01;
    target->m11 = source->m11;
    target->m21 = source->m21;
    target->m02 = source->m02;
    target->m12 = source->m12;
    target->m22 = source->m22;
    target->transX = source->transX;
    target->transY = source->transY;
    target->transZ = source->transZ;
}

/* WHAT IT DOES: Makes a camera matrix from a place and three angles.
 * HOW: Turns the place by the new matrix and stores it with the opposite sign as the shift.
 * Entry: the matrix to fill, the place of the camera, its angles.
 * Exit: nothing. */
/* @implements 0x005C67B5 ff7 BuildCameraMatrixFromAngles */
void BuildCameraMatrixFromAngles(PsxTurnMatrix *matrix, EffectScratchVector *eye, EffectScratchVector *angles)
{
    int clipFlags;

    PsxRotMatrix(angles, matrix);
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrixWithoutShift);
    PsxRotTrans(eye, (EffectScratchWork *)((int)matrix + 18), &clipFlags);
    matrix->transX = -matrix->transX;
    matrix->transY = -matrix->transY;
    matrix->transZ = -matrix->transZ;
}

/* WHAT IT DOES: Makes the matrix of a camera that looks from one point to another.
 * HOW: The line from eye to target is the third axis. Two outer products with the given upward
 *      direction make the other two. When the camera looks straight along that direction, the
 *      axis is changed by one, so that the product is not zero. The eye, turned by the matrix,
 *      is stored with the opposite sign as the shift.
 * Entry: the matrix to fill, the eye, the point it looks at, the upward direction.
 * Exit: nothing. */
/* @implements 0x005C6827 ff7 BuildCameraMatrix */
void BuildCameraMatrix(PsxTurnMatrix *matrix, EffectScratchVector *eye, PointWork *target, ScaleWork *upward)
{
    s16 frontX;
    s16 forwardY;
    int forwardZ;
    int spare;
    s16 oneUpX;
    s16 ownUpY;
    s16 downZ;
    int thisUnused;
    s16 sideXNow;
    s16 sideYUsed;
    s16 ownSideZ;
    int unused;
    int thisLineX;
    int lineYKept;
    int deltaZ;
    int unusedNow;
    int flags;

    thisLineX = target->x - eye->x;
    lineYKept = target->y - eye->y;
    deltaZ = target->z - eye->z;
    PsxVectorNormal((EffectScratchWork *)&thisLineX, (EffectScratchWork *)&frontX);
    if (forwardZ == upward->scaleZ) {
        forwardZ++;
    }
    PsxOuterProduct12((ScaleWork *)&frontX, upward, (EffectScratchWork *)&thisLineX);
    PsxVectorNormal((EffectScratchWork *)&thisLineX, (EffectScratchWork *)&sideXNow);
    PsxOuterProduct12((ScaleWork *)&frontX, (ScaleWork *)&sideXNow, (EffectScratchWork *)&thisLineX);
    PsxVectorNormal((EffectScratchWork *)&thisLineX, (EffectScratchWork *)&oneUpX);
    matrix->m00 = sideXNow;
    matrix->m01 = sideYUsed;
    matrix->m02 = ownSideZ;
    matrix->m10 = oneUpX;
    matrix->m11 = ownUpY;
    matrix->m12 = downZ;
    matrix->m20 = frontX;
    matrix->m21 = forwardY;
    matrix->m22 = forwardZ;
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrixWithoutShift);
    PsxRotTrans(eye, (EffectScratchWork *)((int)matrix + 18), &flags);
    matrix->transX = -matrix->transX;
    matrix->transY = -matrix->transY;
    matrix->transZ = -matrix->transZ;
}

/* WHAT IT DOES: Makes a matrix that looks from one point to another, like BuildCameraMatrix,
 *      but with the place itself as its shift.
 * HOW: The axes are made in the same way. The eye, turned by the matrix, is stored without a
 *      change of sign. The target is given in short numbers.
 * Entry: the matrix to fill, the eye, the point it looks at, the upward direction.
 * Exit: nothing. */
/* @implements 0x005C6990 ff7 BuildLookAtMatrix */
void BuildLookAtMatrix(PsxTurnMatrix *matrix, EffectScratchVector *eye, PsxShortVector *target, ScaleWork *upward)
{
    s16 frontX;
    s16 forwardY;
    int forwardZ;
    int spare;
    s16 oneUpX;
    s16 ownUpY;
    s16 downZ;
    int thisUnused;
    s16 sideXNow;
    s16 sideYUsed;
    s16 ownSideZ;
    int unused;
    int thisLineX;
    int lineYKept;
    int deltaZ;
    int unusedNow;
    int flags;

    thisLineX = target->x - eye->x;
    lineYKept = target->y - eye->y;
    deltaZ = target->z - eye->z;
    PsxVectorNormal((EffectScratchWork *)&thisLineX, (EffectScratchWork *)&frontX);
    if (forwardZ == upward->scaleZ) {
        forwardZ++;
    }
    PsxOuterProduct12((ScaleWork *)&frontX, upward, (EffectScratchWork *)&thisLineX);
    PsxVectorNormal((EffectScratchWork *)&thisLineX, (EffectScratchWork *)&sideXNow);
    PsxOuterProduct12((ScaleWork *)&frontX, (ScaleWork *)&sideXNow, (EffectScratchWork *)&thisLineX);
    PsxVectorNormal((EffectScratchWork *)&thisLineX, (EffectScratchWork *)&oneUpX);
    matrix->m00 = sideXNow;
    matrix->m01 = sideYUsed;
    matrix->m02 = ownSideZ;
    matrix->m10 = oneUpX;
    matrix->m11 = ownUpY;
    matrix->m12 = downZ;
    matrix->m20 = frontX;
    matrix->m21 = forwardY;
    matrix->m22 = forwardZ;
    PsxSetRotMatrix(matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrixWithoutShift);
    PsxRotTrans(eye, (EffectScratchWork *)((int)matrix + 18), &flags);
}
