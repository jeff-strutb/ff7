/* @flags /Od /Ob1 /Oi */
#include "game.h"

/* The single precision forms, as the C library header gives them. The brackets round the whole
 * result are the header's too: they make the compiler keep the result in single precision. */
inline float sinf(float x) { return ((float)sin((double)x)); }
inline float cosf(float x) { return ((float)cos((double)x)); }

/* WHAT IT DOES: Multiplies the turns of two PSX matrices.
 * HOW: 0x1000 stands for 1; the sums are divided by it, toward 0. The result is written while
 *      the two are still read, so it must not lie on one of them.
 * Entry: the left matrix, the right matrix and where the result goes.
 * Exit: returns result; only the nine words of the turn are set. */
/* @implements 0x0065E820 ff7 PsxMultiplyTurns */
s16 *PsxMultiplyTurns(PsxTurnMatrix *left, PsxSecondMatrix *right, s16 *result)
{
    int index;
    int total;
    int column;
    int row;

    for (row = 0; row < 3; row++) {
        for (column = 0; column < 3; column++) {
            total = 0;
            for (index = 0; index < 3; index++) {
                total += *(s16 *)((char *)left + row * 6 + index * 2) * *(s16 *)((char *)right + index * 6 + column * 2);
            }
            *(s16 *)((char *)result + row * 6 + column * 2) = total / 0x1000;
        }
    }
    return result;
}

/* WHAT IT DOES: Multiplies the turns of two PSX matrices; the result may take the place of one
 *      of them.
 * HOW: Works in memory of its own and copies all 30 bytes of a matrix at the end. The shift was
 *      never set there, so whatever lay on the stack goes into the shift of the result.
 * Entry: the left matrix, the right matrix and where the result goes.
 * Exit: returns result; its shift must be set afterwards. */
/* @implements 0x0065E8DC ff7 PsxMultiplyTurnsInPlace */
int PsxMultiplyTurnsInPlace(s16 *left, s16 *right, int result)
{
    int index;
    int total;
    int column;
    int row;
    s16 ownProduct[16];

    for (row = 0; row < 3; row++) {
        for (column = 0; column < 3; column++) {
            total = 0;
            for (index = 0; index < 3; index++) {
                total += *(s16 *)((char *)left + row * 6 + index * 2) * *(s16 *)((char *)right + index * 6 + column * 2);
            }
            *(s16 *)((char *)ownProduct + row * 6 + column * 2) = total / 0x1000;
        }
    }
    *(Block30 *)result = *(Block30 *)ownProduct;
    return result;
}

/* WHAT IT DOES: Multiplies two PSX matrices that are both read with rows and columns changed
 *      over.
 * HOW: The result is the product of the second and the first, itself changed over. It must not
 *      lie on one of them.
 * Entry: the two matrices and where the result goes.
 * Exit: returns result; only the nine words of the turn are set. */
/* @implements 0x0065E9AA ff7 PsxMultiplyTurnedOver */
s16 *PsxMultiplyTurnedOver(s16 *left, s16 *right, s16 *result)
{
    int index;
    int total;
    int column;
    int row;

    for (row = 0; row < 3; row++) {
        for (column = 0; column < 3; column++) {
            total = 0;
            for (index = 0; index < 3; index++) {
                total += *(s16 *)((char *)left + index * 6 + row * 2) * *(s16 *)((char *)right + column * 6 + index * 2);
            }
            *(s16 *)((char *)result + row * 6 + column * 2) = total / 0x1000;
        }
    }
    return result;
}

/* WHAT IT DOES: Turns a short vector by a matrix into a long one.
 * HOW: 0x1000 stands for 1. The result is worked out first and copied then, with a fourth word
 *      that was never set.
 * Entry: the matrix, the vector and where the result goes, 16 bytes.
 * Exit: returns result. */
/* @implements 0x0065EA66 ff7 PsxTurnShortToLong */
int PsxTurnShortToLong(PsxTurnMatrix *matrix, PsxShortVector *vector, int result)
{
    int turnedX;
    int turnedY;
    int theTurnedZ;
    int spareWord;

    turnedX = (matrix->m00 * vector->x + matrix->m01 * vector->y + matrix->m02 * vector->z) / 0x1000;
    turnedY = (matrix->m10 * vector->x + matrix->m11 * vector->y + matrix->m12 * vector->z) / 0x1000;
    theTurnedZ = (matrix->m20 * vector->x + matrix->m21 * vector->y + matrix->m22 * vector->z) / 0x1000;
    *(Block16 *)result = *(Block16 *)&turnedX;
    return result;
}

/* WHAT IT DOES: Turns a short vector by a matrix into a short one, held within its limits.
 * HOW: Each part is held between -0x8000 and 0x7fff. The result is copied at the end, so it may
 *      lie on the vector itself; its fourth word was never set.
 * Entry: the matrix, the vector and where the result goes, 8 bytes.
 * Exit: returns result. */
/* @implements 0x0065EB5B ff7 PsxTurnShortToShort */
int PsxTurnShortToShort(PsxTurnMatrix *matrix, PsxShortVector *vector, int result)
{
    int turnedZ;
    int turnedY;
    int theTurnedX;
    s16 turned[2];
    s16 heldZ;

    theTurnedX = (matrix->m00 * vector->x + matrix->m01 * vector->y + matrix->m02 * vector->z) / 0x1000;
    if (theTurnedX > 0x7fff) {
        turned[0] = 0x7fff;
    } else if (theTurnedX < -0x8000) {
        turned[0] = 0x8000;
    } else {
        turned[0] = theTurnedX;
    }
    turnedY = (matrix->m10 * vector->x + matrix->m11 * vector->y + matrix->m12 * vector->z) / 0x1000;
    if (turnedY > 0x7fff) {
        turned[1] = 0x7fff;
    } else if (turnedY < -0x8000) {
        turned[1] = 0x8000;
    } else {
        turned[1] = turnedY;
    }
    turnedZ = (matrix->m20 * vector->x + matrix->m21 * vector->y + matrix->m22 * vector->z) / 0x1000;
    if (turnedZ > 0x7fff) {
        heldZ = 0x7fff;
    } else if (turnedZ < -0x8000) {
        heldZ = 0x8000;
    } else {
        heldZ = turnedZ;
    }
    *(Block8 *)result = *(Block8 *)turned;
    return result;
}

/* WHAT IT DOES: Moves a number of 64 bits to the right.
 * HOW: For 1 to 32 places the two halves are turned in opposite ways and joined with an or;
 *      above 32 the upper half alone is moved. Hand-written assembly in the original.
 * Entry: lowHalf = the lower half; highHalf = the upper half; places = how many places
 * Exit: returns the result; lowHalf itself for 0 places */
/* @behaves 0x0065ECC2 ff7 PsxShiftWideRight */
int PsxShiftWideRight(int lowHalf, int highHalf, u32 places)
{
    int leftPlaces;
    int result;

    if (!places) {
        return lowHalf;
    }
    if (places > 32) {
        places -= 32;
        return highHalf >> places;
    }
    leftPlaces = 32 - places;
    result = ((u32)lowHalf >> (leftPlaces & 31) | lowHalf << (-leftPlaces & 31)) | (highHalf << (places & 31) | (u32)highHalf >> (-(int)places & 31));
    return result;
}

/* WHAT IT DOES: Turns a long vector by a matrix.
 * HOW: Works in floating point, so that large numbers do not run over, and divides by 4096.
 * Entry: the matrix, the vector and where the result goes.
 * Exit: returns result. */
/* @implements 0x0065ED27 ff7 PsxTurnLongVector */
PsxTurnedVector *PsxTurnLongVector(PsxTurnedByMatrix *matrix, PsxVectorToTurn *vector, PsxTurnedVector *result)
{
    float x;
    float theY;
    float vectorZ;

    x = (float)vector->x;
    theY = (float)vector->y;
    vectorZ = (float)vector->z;
    result->x = (int)(((float)matrix->m00 * x + (float)matrix->m01 * theY + (float)matrix->m02 * vectorZ) / 4096.0);
    result->y = (int)(((float)matrix->m10 * x + (float)matrix->m11 * theY + (float)matrix->m12 * vectorZ) / 4096.0);
    result->z = (int)(((float)matrix->m20 * x + (float)matrix->m21 * theY + (float)matrix->m22 * vectorZ) / 4096.0);
    return result;
}

/* WHAT IT DOES: Sets the nine words of the turn of a PSX matrix.
 * HOW: The words come row by row.
 * Entry: matrix, row0 a, row0 b, row0 c, row1 a, row1 b, row1 c, row2 a, row2 b, row2 c.
 * Exit: returns the matrix. */
/* @implements 0x0065EE1B ff7 PsxSetTurn */
PsxTurnMatrix *PsxSetTurn(PsxTurnMatrix *matrix, s16 row0A, s16 row0B, s16 row0C, s16 row1A, s16 row1B, s16 row1C, s16 row2A, s16 row2B, s16 row2C)
{
    matrix->m00 = row0A;
    matrix->m01 = row0B;
    matrix->m02 = row0C;
    matrix->m10 = row1A;
    matrix->m11 = row1B;
    matrix->m12 = row1C;
    matrix->m20 = row2A;
    matrix->m21 = row2B;
    matrix->m22 = row2C;
    return matrix;
}

/* WHAT IT DOES: Copies the turn of a PSX matrix.
 * HOW: The shift of the target is left as it was.
 * Entry: the target and the source.
 * Exit: returns the target. */
/* @implements 0x0065EE85 ff7 PsxCopyTurn */
PsxTurnMatrix *PsxCopyTurn(PsxTurnMatrix *target, PsxTurnMatrix *source)
{
    target->m00 = source->m00;
    target->m01 = source->m01;
    target->m02 = source->m02;
    target->m10 = source->m10;
    target->m11 = source->m11;
    target->m12 = source->m12;
    target->m20 = source->m20;
    target->m21 = source->m21;
    target->m22 = source->m22;
    return target;
}

/* WHAT IT DOES: Sets the shift of a PSX matrix.
 * HOW: The turn is left as it was.
 * Entry: matrix, x, y, z.
 * Exit: returns the matrix. */
/* @implements 0x0065EF09 ff7 PsxSetShift */
PsxTurnMatrix *PsxSetShift(PsxTurnMatrix *matrix, int x, int y, int z)
{
    matrix->transX = x;
    matrix->transY = y;
    matrix->transZ = z;
    return matrix;
}

/* WHAT IT DOES: Sets the shift of a PSX matrix from a vector.
 * HOW: The turn is left as it was.
 * Entry: matrix, vector.
 * Exit: returns the matrix. */
/* @implements 0x0065EF2C ff7 PsxCopyShift */
PsxTurnMatrix *PsxCopyShift(PsxTurnMatrix *matrix, PsxShiftSource *vector)
{
    matrix->transX = vector->x;
    matrix->transY = vector->y;
    matrix->transZ = vector->z;
    return matrix;
}

/* WHAT IT DOES: Sets the turn and the shift of a PSX matrix.
 * HOW: The nine words of the turn come row by row, then x, y and z of the shift.
 * Entry: matrix, row0 a, row0 b, row0 c, row1 a, row1 b, row1 c, row2 a, row2 b, row2 c, x, y,
 *         z.
 * Exit: returns the matrix. */
/* @implements 0x0065EF57 ff7 PsxSetWholeMatrix */
PsxTurnMatrix *PsxSetWholeMatrix(PsxTurnMatrix *matrix, s16 row0A, s16 row0B, s16 row0C, s16 row1A, s16 row1B, s16 row1C, s16 row2A, s16 row2B, s16 row2C, int x, int y, int z)
{
    PsxSetTurn(matrix, row0A, row0B, row0C, row1A, row1B, row1C, row2A, row2B, row2C);
    PsxSetShift(matrix, x, y, z);
    return matrix;
}

/* WHAT IT DOES: Makes the matrix of a turn about the x axis.
 * HOW: 4096 is a full turn. The shift is left as it was.
 * Entry: the angle and the matrix.
 * Exit: nothing. */
/* @implements 0x0065EFB0 ff7 PsxMakeTurnX */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PsxMakeTurnX(s16 angle, PsxTurnMatrix *matrix)
{
    s16 theSine;
    s16 cosine;

    theSine = (int)(sin((float)angle * 3.1415927f / 2048.0) * 4096.0);
    cosine = (int)(cos((float)angle * 3.1415927f / 2048.0) * 4096.0);
    PsxSetTurn(matrix, 0x1000, 0, 0, 0, cosine, -theSine, 0, theSine, cosine);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the matrix of a turn about the upright axis.
 * HOW: 4096 is a full turn. The shift is left as it was.
 * Entry: the angle and the matrix.
 * Exit: nothing. */
/* @implements 0x0065F03D ff7 PsxMakeTurnY */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PsxMakeTurnY(s16 angle, PsxTurnMatrix *matrix)
{
    s16 theSine;
    s16 cosine;

    theSine = (int)(sin((float)angle * 3.1415927f / 2048.0) * 4096.0);
    cosine = (int)(cos((float)angle * 3.1415927f / 2048.0) * 4096.0);
    PsxSetTurn(matrix, cosine, 0, theSine, 0, 0x1000, 0, -theSine, 0, cosine);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the matrix of a turn about the z axis.
 * HOW: 4096 is a full turn. The sines have the opposite signs to those of the turns about x and
 *      y, so it turns the other way. The shift is left as it was.
 * Entry: the angle and the matrix.
 * Exit: nothing. */
/* @implements 0x0065F0CA ff7 PsxMakeTurnZ */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PsxMakeTurnZ(s16 angle, PsxTurnMatrix *matrix)
{
    s16 theSine;
    s16 cosine;

    theSine = (int)(sin((float)angle * 3.1415927f / 2048.0) * 4096.0);
    cosine = (int)(cos((float)angle * 3.1415927f / 2048.0) * 4096.0);
    PsxSetTurn(matrix, cosine, theSine, 0, -theSine, cosine, 0, 0, 0, 0x1000);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the matrix of three turns, in the order x, y, z.
 * HOW: Multiplies three matrices. The angle about z is taken with the opposite sign, which
 *      PsxMakeTurnYXZ does not do.
 * Entry: the three angles and the matrix.
 * Exit: returns the matrix; its shift is left as it was. */
/* @implements 0x0065F157 ff7 PsxMakeTurnXYZ */
s16 *PsxMakeTurnXYZ(PsxShortVector *angles, s16 *matrix)
{
    int turnZ[8];
    int turnY[8];
    int joinedHere[8];
    int turnX[8];

    PsxMakeTurnX(angles->x, (PsxTurnMatrix *)turnX);
    PsxMakeTurnY(angles->y, (PsxTurnMatrix *)turnY);
    PsxMakeTurnZ(-angles->z, (PsxTurnMatrix *)turnZ);
    PsxMultiplyTurns((PsxTurnMatrix *)turnX, (PsxSecondMatrix *)turnY, (s16 *)joinedHere);
    PsxMultiplyTurns((PsxTurnMatrix *)joinedHere, (PsxSecondMatrix *)turnZ, matrix);
    return matrix;
}

/* WHAT IT DOES: Makes the matrix of three turns, in the order y, x, z.
 * HOW: Multiplies three matrices.
 * Entry: the three angles and the matrix.
 * Exit: returns the matrix; its shift is left as it was. */
/* @implements 0x0065F1CC ff7 PsxMakeTurnYXZ */
s16 *PsxMakeTurnYXZ(PsxShortVector *angles, s16 *matrix)
{
    int turnZ[8];
    int turnY[8];
    int joinedHere[8];
    int turnX[8];

    PsxMakeTurnX(angles->x, (PsxTurnMatrix *)turnX);
    PsxMakeTurnY(angles->y, (PsxTurnMatrix *)turnY);
    PsxMakeTurnZ(angles->z, (PsxTurnMatrix *)turnZ);
    PsxMultiplyTurns((PsxTurnMatrix *)turnY, (PsxSecondMatrix *)turnX, (s16 *)joinedHere);
    PsxMultiplyTurns((PsxTurnMatrix *)joinedHere, (PsxSecondMatrix *)turnZ, matrix);
    return matrix;
}

/* WHAT IT DOES: Makes the matrix that changes nothing.
 * HOW: Puts 0x1000 on the diagonal and 0 everywhere else, the shift included.
 * Entry: matrix.
 * Exit: returns the matrix. */
/* @implements 0x0065F23F ff7 PsxMakeIdentity */
PsxTurnMatrix *PsxMakeIdentity(PsxTurnMatrix *matrix)
{
    matrix->m00 = 0x1000;
    matrix->m01 = 0;
    matrix->m02 = 0;
    matrix->m10 = 0;
    matrix->m11 = 0x1000;
    matrix->m12 = 0;
    matrix->m20 = 0;
    matrix->m21 = 0;
    matrix->m22 = 0x1000;
    matrix->transX = 0;
    matrix->transY = 0;
    matrix->transZ = 0;
    return matrix;
}

/* WHAT IT DOES: Multiplies two matrices together with their places.
 * HOW: The shift of the second is turned by the first. Only the lower 16 bits of that shift are
 *      used, and the shift of the first is not added. The result may lie on one of the two.
 * Entry: the first matrix, the second one and where the result goes.
 * Exit: returns result. */
/* @implements 0x0065F2B5 ff7 PsxJoinMatrices */
PsxTurnMatrix *PsxJoinMatrices(PsxTurnMatrix *first, PsxSecondMatrix *second, PsxTurnMatrix *result)
{
    s16 shift[2];
    s16 shiftZ;
    int turnedShiftHere[4];
    int ownProduct[8];

    PsxMultiplyTurns(first, second, (s16 *)ownProduct);
    shift[0] = second->shiftXLow;
    shift[1] = second->shiftYLow;
    shiftZ = second->shiftZLow;
    PsxTurnShortToLong(first, (PsxShortVector *)shift, (int)turnedShiftHere);
    PsxCopyTurn(result, (PsxTurnMatrix *)ownProduct);
    PsxCopyShift(result, (PsxShiftSource *)turnedShiftHere);
    return result;
}

/* WHAT IT DOES: Makes a matrix from three angles: the turn about y, times that about x, times
 *      that about z.
 * HOW: Works out the six sines and cosines first and then the nine sums of their products. The
 *      angles are three floats, not the state of the snowboard game whose name they carry.
 * Entry: angles = the angles in radians; matrix = the matrix
 * Exit: the nine words of the turn are set, the others are left as they were */
/* @implements 0x0065F32B ff7 MakeTurnYXZ */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeTurnYXZ(SnowboardState *angles, Matrix4 *matrix)
{
    float sineZ;
    float sineY;
    float curCosineZ;
    float sineX;
    float theCosineY;
    float cosineX;

    sineX = sinf(*(float *)&angles->models);
    cosineX = cosf(*(float *)&angles->models);
    sineY = sinf(*(float *)&angles->riderModel);
    theCosineY = cosf(*(float *)&angles->riderModel);
    sineZ = sinf(*(float *)&angles->riderKind);
    curCosineZ = cosf(*(float *)&angles->riderKind);
    matrix->m00 = theCosineY * curCosineZ + sineX * sineY * sineZ;
    matrix->m01 = -theCosineY * sineZ + curCosineZ * sineX * sineY;
    matrix->m02 = cosineX * sineY;
    matrix->m10 = cosineX * sineZ;
    matrix->m11 = cosineX * curCosineZ;
    matrix->m12 = -sineX;
    matrix->m20 = -curCosineZ * sineY + theCosineY * sineX * sineZ;
    matrix->m21 = sineY * sineZ + theCosineY * curCosineZ * sineX;
    matrix->m22 = cosineX * theCosineY;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a matrix from three angles: the turn about x, times that about y, times
 *      that about z.
 * HOW: Works out the six sines and cosines first and then the nine sums of their products.
 * Entry: angles = the angles in radians; matrix = the matrix
 * Exit: the nine words of the turn are set, the others are left as they were */
/* @implements 0x0065F457 ff7 MakeTurnXYZ */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeTurnXYZ(FloatVector *angles, Matrix4 *matrix)
{
    float sineZ;
    float sineY;
    float curCosineZ;
    float sineX;
    float theCosineY;
    float cosineX;

    sineX = sinf(*(&angles->x));
    cosineX = cosf(*(&angles->x));
    sineY = sinf(*(&angles->y));
    theCosineY = cosf(*(&angles->y));
    sineZ = sinf(*(&angles->z));
    curCosineZ = cosf(*(&angles->z));
    matrix->m00 = theCosineY * curCosineZ;
    matrix->m01 = -theCosineY * sineZ;
    *(int *)&matrix->m02 = *(int *)&sineY;
    matrix->m10 = cosineX * sineZ + curCosineZ * sineX * sineY;
    matrix->m11 = cosineX * curCosineZ - sineX * sineY * sineZ;
    matrix->m12 = -theCosineY * sineX;
    matrix->m20 = sineX * sineZ - cosineX * curCosineZ * sineY;
    matrix->m21 = curCosineZ * sineX + cosineX * sineY * sineZ;
    matrix->m22 = cosineX * theCosineY;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
