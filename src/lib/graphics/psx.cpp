#include "game.h"

/* WHAT IT DOES: Gives an address in the memory that stands for the PSX scratch memory.
 * HOW: Adds the offset to the start of that memory.
 * Entry: offset the offset in bytes.
 * Exit: the address. */
/* @implements 0x00660AC0 ff7 GetScratchpad */
ScratchCorners *GetScratchpad(int offset)
{
    return (ScratchCorners *)(offset + (int)psxScratchpad);
}

/* WHAT IT DOES: Gives the present matrix of the PSX library.
 * HOW: The matrix stands at offset 16 of the state of the library.
 * Entry: nothing.
 * Exit: its address. */
/* @implements 0x00660ACD ff7 PsxGetMatrix */
PsxTurnMatrix *PsxGetMatrix(void)
{
    return (PsxTurnMatrix *)((int)psxLibraryState + 16);
}

/* WHAT IT DOES: Gives the far colour, to which colours fade with depth.
 * HOW: Reads it as one number: blue in the lowest byte, then green, red and 255.
 * Entry: nothing.
 * Exit: the colour. */
/* @implements 0x00660ADA ff7 PsxGetFarColour */
int PsxGetFarColour(void)
{
    return psxLibraryState->farColour;
}

/* WHAT IT DOES: Gives the depth on the screen of the last projected point.
 * HOW: PsxRotTransPersKeepDepth stored it.
 * Entry: nothing.
 * Exit: the depth. */
/* @implements 0x00660AE7 ff7 PsxGetLastDepth */
float PsxGetLastDepth(void)
{
    return psxLibraryState->lastDepth;
}

/* WHAT IT DOES: Gives one divided by the fourth number of the last projected point.
 * HOW: PsxRotTransPersKeepDepth stored it.
 * Entry: nothing.
 * Exit: that number. */
/* @implements 0x00660AF4 ff7 PsxGetLastInverseW */
float PsxGetLastInverseW(void)
{
    return psxLibraryState->lastInverseW;
}

/* WHAT IT DOES: Turns a short into a float.
 * HOW: A plain conversion.
 * Entry: value the number.
 * Exit: the float. */
/* @implements 0x00660B01 ff7 PsxShortToFloat */
float PsxShortToFloat(s16 value)
{
    return (float)value;
}

/* WHAT IT DOES: Turns a vector of three shorts into floats.
 * HOW: Each part goes through PsxShortToFloat.
 * Entry: source the shorts; target takes the floats.
 * Exit: nothing. */
/* @implements 0x00660B13 ff7 ShortVectorToFloat */
void ShortVectorToFloat(EffectScratchVector *source, FloatVector *target)
{
    target->x = PsxShortToFloat(source->x);
    target->y = PsxShortToFloat(source->y);
    target->z = PsxShortToFloat(source->z);
}

/* WHAT IT DOES: Turns a vector of three shorts into floats.
 * HOW: As ShortVectorToFloat, but the conversion stands in the function itself.
 * Entry: source the shorts; target takes the floats.
 * Exit: nothing. */
/* @implements 0x00660B58 ff7 PsxShortVectorToFloat */
void PsxShortVectorToFloat(EffectScratchVector *source, FloatVector *target)
{
    target->x = (float)source->x;
    target->y = (float)source->y;
    target->z = (float)source->z;
}

/* WHAT IT DOES: Turns a whole number into a float.
 * HOW: A plain conversion.
 * Entry: value the number.
 * Exit: the float. */
/* @implements 0x00660B99 ff7 PsxIntToFloat */
float PsxIntToFloat(int value)
{
    return (float)value;
}

/* WHAT IT DOES: Turns a vector of three ints into floats.
 * HOW: Each part goes through PsxIntToFloat.
 * Entry: source the ints; target takes the floats.
 * Exit: nothing. */
/* @implements 0x00660BA1 ff7 LongVectorToFloat */
void LongVectorToFloat(EffectScratchWork *source, FloatVector *target)
{
    target->x = PsxIntToFloat(source->x);
    target->y = PsxIntToFloat(source->y);
    target->z = PsxIntToFloat(source->z);
}

/* WHAT IT DOES: Turns a vector of numbers of 1/4096 into floats.
 * HOW: Each part is divided by 4096.
 * Entry: source the vector; target takes the floats.
 * Exit: nothing. */
/* @implements 0x00660BE3 ff7 PsxFixedVectorToFloat */
void PsxFixedVectorToFloat(ScaleWork *source, FloatVector *target)
{
    target->x = (float)source->scaleX / 4096.0f;
    target->y = (float)source->scaleY / 4096.0f;
    target->z = (float)source->scaleZ / 4096.0f;
}

/* WHAT IT DOES: Turns a vector of floats into numbers of 1/4096.
 * HOW: Each part is multiplied by 4096 and cut to a whole number.
 * Entry: target takes the numbers; source the floats.
 * Exit: nothing. */
/* @implements 0x00660C1C ff7 FloatVectorToPsxFixed */
void FloatVectorToPsxFixed(EffectScratchWork *target, FloatVector *source)
{
    target->x = (int)(source->x * 4096.0f);
    target->y = (int)(source->y * 4096.0f);
    target->z = (int)(source->z * 4096.0f);
}

/* WHAT IT DOES: Turns a vector of floats into ints.
 * HOW: Each part is cut to a whole number.
 * Entry: target takes the ints; source the floats.
 * Exit: nothing. */
/* @implements 0x00660C64 ff7 FloatVectorToLong */
void FloatVectorToLong(EffectScratchWork *target, FloatVector *source)
{
    target->x = (int)source->x;
    target->y = (int)source->y;
    target->z = (int)source->z;
}

/* WHAT IT DOES: Turns one part of the move of a PSX matrix into a float.
 * HOW: The scale of the moves is 1, so it is only converted.
 * Entry: move the number.
 * Exit: the float. */
/* @implements 0x00660C9A ff7 PsxMoveToFloat */
float PsxMoveToFloat(int move)
{
    return (float)move / 1.0f;
}

/* WHAT IT DOES: Turns a float into one part of the move of a PSX matrix.
 * HOW: The scale of the moves is 1; the number is cut to a whole one.
 * Entry: move the float.
 * Exit: the whole number. */
/* @implements 0x00660CA8 ff7 FloatToPsxMove */
int FloatToPsxMove(float move)
{
    return (int)(move * 1.0f);
}

/* WHAT IT DOES: Turns a PSX matrix into floats with the move in the fourth row.
 * HOW: The nine numbers of the turn are divided by 4096 and keep their places. The fourth
 *      column becomes 0, 0, 0, 1.
 * Entry: source the PSX matrix; target takes the floats.
 * Exit: nothing. */
/* @implements 0x00660CBB ff7 PsxMatrixToFloat */
void PsxMatrixToFloat(PsxMatrix *source, Matrix4 *target)
{
    target->m00 = (float)source->m00 / 4096.0f;
    target->m01 = (float)source->m01 / 4096.0f;
    target->m02 = (float)source->m02 / 4096.0f;
    target->m03 = 0;
    target->m10 = (float)source->m10 / 4096.0f;
    target->m11 = (float)source->m11 / 4096.0f;
    target->m12 = (float)source->m12 / 4096.0f;
    target->m13 = 0;
    target->m20 = (float)source->m20 / 4096.0f;
    target->m21 = (float)source->m21 / 4096.0f;
    target->m22 = (float)source->m22 / 4096.0f;
    target->m23 = 0;
    target->m30 = PsxMoveToFloat(source->transX);
    target->m31 = PsxMoveToFloat(source->transY);
    target->m32 = PsxMoveToFloat(source->transZ);
    target->m33 = 0x3f800000;
}

/* WHAT IT DOES: Turns a matrix of floats with the move in the fourth row into a PSX matrix.
 * HOW: The nine numbers of the turn are multiplied by 4096 and cut to whole numbers.
 * Entry: target takes the PSX matrix; source the floats.
 * Exit: nothing. */
/* @implements 0x00660E0B ff7 FloatMatrixToPsx */
void FloatMatrixToPsx(PsxMatrixNode *target, Matrix4 *source)
{
    target->m00 = (int)(source->m00 * 4096.0f);
    target->m01 = (int)(source->m01 * 4096.0f);
    target->m02 = (int)(source->m02 * 4096.0f);
    target->m10 = (int)(source->m10 * 4096.0f);
    target->m11 = (int)(source->m11 * 4096.0f);
    target->m12 = (int)(source->m12 * 4096.0f);
    target->m20 = (int)(source->m20 * 4096.0f);
    target->m21 = (int)(source->m21 * 4096.0f);
    target->m22 = (int)(source->m22 * 4096.0f);
    target->transX = ((int (*)(int))FloatToPsxMove)(*(int *)&source->m30);
    target->transY = ((int (*)(int))FloatToPsxMove)(*(int *)&source->m31);
    target->transZ = ((int (*)(int))FloatToPsxMove)(*(int *)&source->m32);
}

/* WHAT IT DOES: Turns a PSX matrix into floats with the move in the fourth column.
 * HOW: The nine numbers of the turn are divided by 4096 and keep their places. The fourth row
 *      becomes 0, 0, 0, 1.
 * Entry: source the PSX matrix; target takes the floats.
 * Exit: nothing. */
/* @implements 0x00660F25 ff7 PsxMatrixToFloatColumns */
void PsxMatrixToFloatColumns(PsxTurnMatrix *source, Matrix4 *target)
{
    target->m00 = (float)source->m00 / 4096.0f;
    target->m01 = (float)source->m01 / 4096.0f;
    target->m02 = (float)source->m02 / 4096.0f;
    target->m10 = (float)source->m10 / 4096.0f;
    target->m11 = (float)source->m11 / 4096.0f;
    target->m12 = (float)source->m12 / 4096.0f;
    target->m20 = (float)source->m20 / 4096.0f;
    target->m21 = (float)source->m21 / 4096.0f;
    target->m22 = (float)source->m22 / 4096.0f;
    *(float *)&target->m03 = PsxMoveToFloat(source->transX);
    *(float *)&target->m13 = PsxMoveToFloat(source->transY);
    *(float *)&target->m23 = PsxMoveToFloat(source->transZ);
    *(int *)&target->m30 = 0;
    *(int *)&target->m31 = 0;
    *(int *)&target->m32 = 0;
    target->m33 = 0x3f800000;
}

/* WHAT IT DOES: Turns a matrix of floats with the move in the fourth column into a PSX matrix.
 * HOW: The nine numbers of the turn are multiplied by 4096 and cut to whole numbers.
 * Entry: target takes the PSX matrix; source the floats.
 * Exit: nothing. */
/* @implements 0x00661075 ff7 FloatColumnsToPsxMatrix */
void FloatColumnsToPsxMatrix(PsxMatrixNode *target, Matrix4 *source)
{
    target->m00 = (int)(source->m00 * 4096.0f);
    target->m01 = (int)(source->m01 * 4096.0f);
    target->m02 = (int)(source->m02 * 4096.0f);
    target->m10 = (int)(source->m10 * 4096.0f);
    target->m11 = (int)(source->m11 * 4096.0f);
    target->m12 = (int)(source->m12 * 4096.0f);
    target->m20 = (int)(source->m20 * 4096.0f);
    target->m21 = (int)(source->m21 * 4096.0f);
    target->m22 = (int)(source->m22 * 4096.0f);
    target->transX = ((int (*)(int))FloatToPsxMove)(source->m03);
    target->transY = ((int (*)(int))FloatToPsxMove)(source->m13);
    target->transZ = ((int (*)(int))FloatToPsxMove)(source->m23);
}

/* WHAT IT DOES: Turns a transposed matrix of floats into a PSX matrix.
 * HOW: Rows and columns of the turn change places on the way; the move comes from the fourth
 *      row.
 * Entry: target takes the PSX matrix; source the floats.
 * Exit: nothing. */
/* @implements 0x0066118F ff7 TransposedFloatMatrixToPsx */
void TransposedFloatMatrixToPsx(PsxTurnMatrix *target, Matrix4 *source)
{
    target->m00 = (int)(source->m00 * 4096.0f);
    target->m01 = (int)(source->m10 * 4096.0f);
    target->m02 = (int)(source->m20 * 4096.0f);
    target->m10 = (int)(source->m01 * 4096.0f);
    target->m11 = (int)(source->m11 * 4096.0f);
    target->m12 = (int)(source->m21 * 4096.0f);
    target->m20 = (int)(source->m02 * 4096.0f);
    target->m21 = (int)(source->m12 * 4096.0f);
    target->m22 = (int)(source->m22 * 4096.0f);
    target->transX = ((int (*)(int))FloatToPsxMove)(*(int *)&source->m30);
    target->transY = ((int (*)(int))FloatToPsxMove)(*(int *)&source->m31);
    target->transZ = ((int (*)(int))FloatToPsxMove)(*(int *)&source->m32);
}

/* WHAT IT DOES: Turns a PSX matrix into the transposed matrix of floats.
 * HOW: Rows and columns of the turn change places; the move goes into the fourth row. This is
 *      the form the drawing works with.
 * Entry: source the PSX matrix; target takes the floats.
 * Exit: nothing. */
/* @implements 0x006612A9 ff7 PsxMatrixToTransposedFloat */
void PsxMatrixToTransposedFloat(PsxTurnMatrix *source, Matrix4 *target)
{
    target->m00 = (float)source->m00 / 4096.0f;
    target->m01 = (float)source->m10 / 4096.0f;
    target->m02 = (float)source->m20 / 4096.0f;
    target->m03 = 0;
    target->m10 = (float)source->m01 / 4096.0f;
    target->m11 = (float)source->m11 / 4096.0f;
    target->m12 = (float)source->m21 / 4096.0f;
    target->m13 = 0;
    target->m20 = (float)source->m02 / 4096.0f;
    target->m21 = (float)source->m12 / 4096.0f;
    target->m22 = (float)source->m22 / 4096.0f;
    target->m23 = 0;
    target->m30 = PsxMoveToFloat(source->transX);
    target->m31 = PsxMoveToFloat(source->transY);
    target->m32 = PsxMoveToFloat(source->transZ);
    target->m33 = 0x3f800000;
}

/* WHAT IT DOES: Writes the matrix that changes nothing into a PSX matrix.
 * HOW: Clears its 30 bytes and sets the three numbers of the diagonal to 4096, which is 1.
 * Entry: matrix the matrix.
 * Exit: nothing. */
/* @implements 0x006613F9 ff7 PsxSetIdentityMatrix */
void PsxSetIdentityMatrix(PsxTurnMatrix *matrix)
{
    ClearMemory(30, (int)matrix);
    matrix->m00 = 0x1000;
    matrix->m11 = 0x1000;
    matrix->m22 = 0x1000;
}

/* WHAT IT DOES: Chooses whether the PSX library works with matrices by columns or by rows.
 * HOW: Stores the switch in the state of the library.
 * Entry: columnOrder 1 for the way of the PSX, a vector standing on the right of the matrix, 0
 *        for the other way.
 * Exit: nothing. */
/* @implements 0x00661426 ff7 PsxSetColumnOrder */
void PsxSetColumnOrder(int columnOrder)
{
    psxLibraryState->columnOrder = columnOrder;
}

/* WHAT IT DOES: Sets the middle of the screen for projected points.
 * HOW: Stores both numbers as whole ones and as floats.
 * Entry: offsetX and offsetY the place in pixels.
 * Exit: nothing. */
/* @implements 0x00661436 ff7 PsxSetGeomOffset */
void PsxSetGeomOffset(int offsetX, int offsetY)
{
    psxLibraryState->offsetX = offsetX;
    psxLibraryState->offsetY = offsetY;
    psxLibraryState->floatOffsetX = (float)offsetX;
    psxLibraryState->floatOffsetY = (float)offsetY;
}

/* WHAT IT DOES: Stores the size of the view that the projection starts from.
 * HOW: The number is a double, handed over as eight bytes and copied as such.
 * Entry: viewSize the double.
 * Exit: nothing. */
/* @implements 0x0066146A ff7 PsxSetViewSize */
void PsxSetViewSize(int viewSize, ...)
{
    *(Block8 *)((char *)psxLibraryState + 8) = *(Block8 *)&viewSize;
}

/* WHAT IT DOES: Gives the distance of the view plane for an opening angle. Nothing is known to
 *      reach it.
 * HOW: It is the size divided by twice the tangent of half the angle.
 * Entry: viewSize the size of the view; angle the angle in degrees.
 * Exit: the distance. */
/* @implements 0x00661480 ff7 GetViewPlaneDistance */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
double GetViewPlaneDistance(double viewSize, double angle)
{
    return viewSize / (tan(DegreesToRadians(angle) / 2.0) * 2.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the opening angle for a distance of the view plane.
 * HOW: It is twice the arc tangent of the size over twice the distance, turned into degrees.
 * Entry: viewSize the size of the view; distance the distance.
 * Exit: the angle in degrees. */
/* @implements 0x006614AE ff7 GetViewPlaneAngle */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
float GetViewPlaneAngle(double viewSize, double distance)
{
    return RadiansToDegrees(atan(viewSize / (2.0 * distance)) * 2.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sets the distance of the view plane and makes the projection that belongs to
 *      it.
 * HOW: The angle for the distance is worked out by GetViewPlaneAngle from the size that
 *      PsxSetViewSize has stored and goes into viewAngle, then SetProjection builds the matrix.
 * Entry: distance the distance, as a whole number.
 * Exit: the state of the library holds the distance, or 1 when it is 0 or there is no graphics
 *        record. */
/* @implements 0x006614DC ff7 PsxSetGeomScreen */
void PsxSetGeomScreen(int distance)
{
    GraphicsState *graphics;
    int failed;

    psxLibraryState->viewDistance = (float)distance;
    failed = 1;
    if (distance) {
        graphics = GetGraphicsState();
        if (graphics) {
            graphics->viewAngle = GetViewPlaneAngle(*(double *)((char *)psxLibraryState + 8), psxLibraryState->viewDistance);
            SetProjection(*(int *)((char *)graphics + 0x99c), graphics->nearPlane, *(int *)((char *)graphics + 0x9a4), *(int *)((char *)graphics + 0x9a8), *(int *)((char *)graphics + 0x9ac), (float)graphics->viewportWidth, (float)graphics->viewportHeight, graphics);
            failed = 0;
        }
    }
    if (failed) {
        psxLibraryState->viewDistance = 1.0f;
    }
}

/* WHAT IT DOES: Gives the middle of the screen for projected points.
 * HOW: Reads the two whole numbers that PsxSetGeomOffset has stored.
 * Entry: offsetX and offsetY take the place.
 * Exit: nothing. */
/* @implements 0x006615B1 ff7 PsxReadGeomOffset */
void PsxReadGeomOffset(int *offsetX, int *offsetY)
{
    *offsetX = psxLibraryState->offsetX;
    *offsetY = psxLibraryState->offsetY;
}

/* WHAT IT DOES: Gives the distance of the view plane.
 * HOW: Reads the float and cuts it to a whole number.
 * Entry: nothing.
 * Exit: the distance. */
/* @implements 0x006615D2 ff7 PsxReadGeomScreen */
int PsxReadGeomScreen(void)
{
    return (int)psxLibraryState->viewDistance;
}

/* WHAT IT DOES: Stores the centre of the view for the projection.
 * HOW: The place goes into the state of the library and, as floats, into the graphics record.
 *      Nothing happens without a graphics record.
 * Entry: centreX and centreY the place in pixels.
 * Exit: nothing. */
/* @implements 0x006615E3 ff7 PsxStoreScreenCentre */
void PsxStoreScreenCentre(int centreX, int centreY)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (graphics) {
        psxLibraryState->centreX = centreX;
        psxLibraryState->centreY = centreY;
        graphics->viewCenterX = (float)centreX;
        graphics->viewCenterY = (float)centreY;
    }
}

/* WHAT IT DOES: Stores the centre of the view and makes the projection anew.
 * HOW: Calls PsxStoreScreenCentre and then SetProjection with the values the graphics record
 *      holds.
 * Entry: centreX and centreY the place in pixels.
 * Exit: nothing. */
/* @implements 0x00661628 ff7 PsxSetScreenCentre */
void PsxSetScreenCentre(int centreX, int centreY)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (graphics) {
        PsxStoreScreenCentre(centreX, centreY);
        SetProjection(*(int *)((char *)graphics + 0x99c), graphics->nearPlane, *(int *)((char *)graphics + 0x9a4), *(int *)((char *)graphics + 0x9a8), *(int *)((char *)graphics + 0x9ac), (float)graphics->viewportWidth, (float)graphics->viewportHeight, graphics);
    }
}

/* WHAT IT DOES: Gives the centre of the view.
 * HOW: Reads the two numbers that PsxStoreScreenCentre has stored.
 * Entry: centreX and centreY take the place.
 * Exit: nothing. */
/* @implements 0x006616A6 ff7 PsxReadScreenCentre */
void PsxReadScreenCentre(int *centreX, int *centreY)
{
    *centreX = psxLibraryState->centreX;
    *centreY = psxLibraryState->centreY;
}

/* WHAT IT DOES: Multiplies a vector of shorts by the turn of a matrix and gives ints.
 * HOW: Everything is turned into floats; the matrix stands on the left or on the right of the
 *      vector, as PsxSetColumnOrder has chosen. The result is cut to whole numbers.
 * Entry: matrix the matrix; vector the shorts; result takes the ints.
 * Exit: result. */
/* @implements 0x006616C7 ff7 PsxApplyMatrix */
PsxVectorResult *PsxApplyMatrix(PsxMatrix *matrix, EffectScratchVector *vector, PsxVectorResult *result)
{
    int point[3];
    int matrixFloats[16];
    float resultX;
    float ownResultY;
    float resultZ;

    PsxShortVectorToFloat(vector, (FloatVector *)point);
    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)matrixFloats);
        RotateVectorBack((int)matrixFloats, (int)point, (int)&resultX);
    } else {
        PsxMatrixToFloat(matrix, (Matrix4 *)matrixFloats);
        RotateVector((int)matrixFloats, (int)point, (int)&resultX);
    }
    result->x = (int)resultX;
    result->y = (int)ownResultY;
    result->z = (int)resultZ;
    return result;
}

/* WHAT IT DOES: Multiplies a vector of ints by the turn of a matrix and gives ints.
 * HOW: Everything is turned into floats; the matrix stands on the left or on the right of the
 *      vector, as PsxSetColumnOrder has chosen. The result is cut to whole numbers.
 * Entry: matrix the matrix; vector the ints; result takes the ints.
 * Exit: result. */
/* @implements 0x00661763 ff7 PsxApplyMatrixLV */
EffectScratchWork *PsxApplyMatrixLV(PsxMatrix *matrix, EffectScratchWork *vector, EffectScratchWork *result)
{
    int point[3];
    int matrixFloats[16];
    float resultX;
    float ownResultY;
    float resultZ;

    LongVectorToFloat(vector, (FloatVector *)point);
    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)matrixFloats);
        RotateVectorBack((int)matrixFloats, (int)point, (int)&resultX);
    } else {
        PsxMatrixToFloat(matrix, (Matrix4 *)matrixFloats);
        RotateVector((int)matrixFloats, (int)point, (int)&resultX);
    }
    result->x = (int)resultX;
    result->y = (int)ownResultY;
    result->z = (int)resultZ;
    return result;
}

/* WHAT IT DOES: Multiplies a vector of shorts by the turn of a matrix and gives shorts.
 * HOW: Everything is turned into floats; the matrix stands on the left or on the right of the
 *      vector, as PsxSetColumnOrder has chosen. The result is cut to whole numbers.
 * Entry: matrix the matrix; vector the shorts; result takes the shorts.
 * Exit: result. */
/* @implements 0x006617FF ff7 PsxApplyMatrixSV */
PointWork *PsxApplyMatrixSV(PsxMatrix *matrix, EffectScratchVector *vector, PointWork *result)
{
    int point[3];
    int matrixFloats[16];
    float resultX;
    float ownResultY;
    float resultZ;

    PsxShortVectorToFloat(vector, (FloatVector *)point);
    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)matrixFloats);
        RotateVectorBack((int)matrixFloats, (int)point, (int)&resultX);
    } else {
        PsxMatrixToFloat(matrix, (Matrix4 *)matrixFloats);
        RotateVector((int)matrixFloats, (int)point, (int)&resultX);
    }
    result->x = (int)resultX;
    result->y = (int)ownResultY;
    result->z = (int)resultZ;
    return result;
}

/* WHAT IT DOES: Turns a vector of shorts by the present matrix.
 * HOW: Everything is turned into floats; the matrix stands on the left or on the right of the
 *      vector, as PsxSetColumnOrder has chosen. The result is cut to whole numbers.
 * Entry: vector the shorts; result takes the ints.
 * Exit: result. */
/* @implements 0x0066189E ff7 PsxApplyRotMatrix */
EffectScratchWork *PsxApplyRotMatrix(EffectScratchVector *vector, EffectScratchWork *result)
{
    int point[3];
    int matrixFloats[16];
    float resultX;
    float ownResultY;
    float resultZ;

    ShortVectorToFloat(vector, (FloatVector *)point);
    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)((int)psxLibraryState + 16), (Matrix4 *)matrixFloats);
        RotateVectorBack((int)matrixFloats, (int)point, (int)&resultX);
    } else {
        PsxMatrixToFloat((PsxMatrix *)((int)psxLibraryState + 16), (Matrix4 *)matrixFloats);
        RotateVector((int)matrixFloats, (int)point, (int)&resultX);
    }
    result->x = (int)resultX;
    result->y = (int)ownResultY;
    result->z = (int)resultZ;
    return result;
}

/* WHAT IT DOES: Joins two matrices with their moves.
 * HOW: Both become floats, are multiplied and turned back. The order of the rows and columns
 *      follows PsxSetColumnOrder.
 * Entry: first and second the matrices; product takes the result.
 * Exit: product. */
/* @implements 0x00661945 ff7 PsxCompMatrix */
PsxMatrixNode *PsxCompMatrix(PsxMatrix *first, char *second, PsxMatrixNode *product)
{
    int firstFloats[16];
    int secondFloats[16];
    int productFloats[16];

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)first, (Matrix4 *)firstFloats);
        PsxMatrixToFloatColumns((PsxTurnMatrix *)second, (Matrix4 *)secondFloats);
        MultiplyMatrix((int)firstFloats, (int)secondFloats, (int)productFloats);
        FloatColumnsToPsxMatrix(product, (Matrix4 *)productFloats);
    } else {
        PsxMatrixToFloat(first, (Matrix4 *)firstFloats);
        PsxMatrixToFloat((PsxMatrix *)second, (Matrix4 *)secondFloats);
        MultiplyMatrix((int)firstFloats, (int)secondFloats, (int)productFloats);
        FloatMatrixToPsx(product, (Matrix4 *)productFloats);
    }
    return product;
}

/* WHAT IT DOES: Multiplies the first matrix by the second one and stores the product in the
 *      first.
 * HOW: Both become floats and only their turns are multiplied; the target keeps its own move.
 *      The order of the rows and columns follows PsxSetColumnOrder.
 * Entry: first the first matrix and the target; second the second.
 * Exit: first. */
/* @implements 0x006619F6 ff7 PsxMulMatrix */
PsxTurnMatrix *PsxMulMatrix(PsxTurnMatrix *first, PsxMatrix *second)
{
    int firstFloats[16];
    int secondFloats[16];
    int productFloatsHeld[3];
    float oneColumnMoveX;
    int unusedStore[3];
    float column_move_y_val;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns(first, (Matrix4 *)firstFloats);
        PsxMatrixToFloatColumns((PsxTurnMatrix *)second, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        oneColumnMoveX = (float)first->transX;
        column_move_y_val = (float)first->transY;
        columnMoveZHeld = (float)first->transZ;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)first, (Matrix4 *)productFloatsHeld);
    } else {
        PsxMatrixToFloat((PsxMatrix *)first, (Matrix4 *)firstFloats);
        PsxMatrixToFloat(second, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        rowMoveXWord = (float)first->transX;
        theRowMoveY = (float)first->transY;
        thisRowMoveZ = (float)first->transZ;
        FloatMatrixToPsx((PsxMatrixNode *)first, (Matrix4 *)productFloatsHeld);
    }
    return first;
}

/* WHAT IT DOES: Multiplies two matrices and stores the product in a third one.
 * HOW: Both become floats and only their turns are multiplied; the target keeps its own move.
 *      The order of the rows and columns follows PsxSetColumnOrder.
 * Entry: first and second the matrices; product the target.
 * Exit: product. */
/* @implements 0x00661AF5 ff7 PsxMulMatrix0 */
PsxTurnMatrix *PsxMulMatrix0(PsxMatrix *first, PsxMatrix *second, PsxTurnMatrix *product)
{
    int firstFloats[16];
    int secondFloats[16];
    int productFloatsHeld[3];
    float oneColumnMoveX;
    int unusedStore[3];
    float column_move_y_val;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)first, (Matrix4 *)firstFloats);
        PsxMatrixToFloatColumns((PsxTurnMatrix *)second, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        oneColumnMoveX = (float)product->transX;
        column_move_y_val = (float)product->transY;
        columnMoveZHeld = (float)product->transZ;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)product, (Matrix4 *)productFloatsHeld);
    } else {
        PsxMatrixToFloat(first, (Matrix4 *)firstFloats);
        PsxMatrixToFloat(second, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        rowMoveXWord = (float)product->transX;
        theRowMoveY = (float)product->transY;
        thisRowMoveZ = (float)product->transZ;
        FloatMatrixToPsx((PsxMatrixNode *)product, (Matrix4 *)productFloatsHeld);
    }
    return product;
}

/* WHAT IT DOES: Multiplies two matrices and stores the product in the second one.
 * HOW: Both become floats and only their turns are multiplied; the target keeps its own move.
 *      The order of the rows and columns follows PsxSetColumnOrder.
 * Entry: first the first matrix; second the second and the target.
 * Exit: second. */
/* @implements 0x00661BF4 ff7 PsxMulMatrix2 */
PsxMatrixNode *PsxMulMatrix2(PsxMatrix *first, PsxMatrixNode *second)
{
    int firstFloats[16];
    int secondFloats[16];
    int productFloatsHeld[3];
    float oneColumnMoveX;
    int unusedStore[3];
    float column_move_y_val;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)first, (Matrix4 *)firstFloats);
        PsxMatrixToFloatColumns((PsxTurnMatrix *)second, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        oneColumnMoveX = (float)second->transX;
        column_move_y_val = (float)second->transY;
        columnMoveZHeld = (float)second->transZ;
        FloatColumnsToPsxMatrix(second, (Matrix4 *)productFloatsHeld);
    } else {
        PsxMatrixToFloat(first, (Matrix4 *)firstFloats);
        PsxMatrixToFloat((PsxMatrix *)second, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        rowMoveXWord = (float)second->transX;
        theRowMoveY = (float)second->transY;
        thisRowMoveZ = (float)second->transZ;
        FloatMatrixToPsx(second, (Matrix4 *)productFloatsHeld);
    }
    return second;
}

/* WHAT IT DOES: Multiplies the present matrix by a matrix and stores the product in that
 *      matrix.
 * HOW: Both become floats and only their turns are multiplied; the target keeps its own move.
 *      The order of the rows and columns follows PsxSetColumnOrder.
 * Entry: matrix the second matrix and the target.
 * Exit: matrix. */
/* @implements 0x00661CF3 ff7 PsxMulRotMatrix */
PsxMatrix *PsxMulRotMatrix(PsxMatrix *matrix)
{
    int firstFloats[16];
    int secondFloats[16];
    int productFloatsHeld[3];
    float oneColumnMoveX;
    int unusedStore[3];
    float column_move_y_val;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)((int)psxLibraryState + 16), (Matrix4 *)firstFloats);
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        oneColumnMoveX = (float)matrix->transX;
        column_move_y_val = (float)matrix->transY;
        columnMoveZHeld = (float)matrix->transZ;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)matrix, (Matrix4 *)productFloatsHeld);
    } else {
        PsxMatrixToFloat((PsxMatrix *)((int)psxLibraryState + 16), (Matrix4 *)firstFloats);
        PsxMatrixToFloat(matrix, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        rowMoveXWord = (float)matrix->transX;
        theRowMoveY = (float)matrix->transY;
        thisRowMoveZ = (float)matrix->transZ;
        FloatMatrixToPsx((PsxMatrixNode *)matrix, (Matrix4 *)productFloatsHeld);
    }
    return matrix;
}

/* WHAT IT DOES: Multiplies the present matrix by a matrix and stores the product in another
 *      one.
 * HOW: Both become floats and only their turns are multiplied; the target keeps its own move.
 *      The order of the rows and columns follows PsxSetColumnOrder.
 * Entry: matrix the second matrix; product the target.
 * Exit: product. */
/* @implements 0x00661DFD ff7 PsxMulRotMatrix0 */
PsxMatrixNode *PsxMulRotMatrix0(PsxMatrix *matrix, PsxMatrixNode *product)
{
    int firstFloats[16];
    int secondFloats[16];
    int productFloatsHeld[3];
    float oneColumnMoveX;
    int unusedStore[3];
    float column_move_y_val;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)((int)psxLibraryState + 16), (Matrix4 *)firstFloats);
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        oneColumnMoveX = (float)product->transX;
        column_move_y_val = (float)product->transY;
        columnMoveZHeld = (float)product->transZ;
        FloatColumnsToPsxMatrix(product, (Matrix4 *)productFloatsHeld);
    } else {
        PsxMatrixToFloat((PsxMatrix *)((int)psxLibraryState + 16), (Matrix4 *)firstFloats);
        PsxMatrixToFloat(matrix, (Matrix4 *)secondFloats);
        KeepMatrixRotation((Matrix4 *)productFloatsHeld);
        MultiplyRotation((int)firstFloats, (int)secondFloats, (int)productFloatsHeld);
        rowMoveXWord = (float)product->transX;
        theRowMoveY = (float)product->transY;
        thisRowMoveZ = (float)product->transZ;
        FloatMatrixToPsx(product, (Matrix4 *)productFloatsHeld);
    }
    return product;
}

/* WHAT IT DOES: Takes the present matrix back from the matrix stack.
 * HOW: Copies the 30 bytes of the matrix that PopPointerStack gives. The stack belongs to the
 *      graphics record; nothing happens when it is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00661F07 ff7 PsxPopMatrix */
void PsxPopMatrix(void)
{
    int popped;
    int matrix;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (graphics) {
        popped = PopPointerStack(graphics->psxMatrixStack);
        matrix = popped;
        if (matrix) {
            *(Block30 *)((char *)psxLibraryState + 16) = *(Block30 *)matrix;
        }
    }
}

/* WHAT IT DOES: Puts the present matrix on the matrix stack.
 * HOW: Opens a new place on the stack of the graphics record and copies the 30 bytes into it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00661F59 ff7 PsxPushMatrix */
void PsxPushMatrix(void)
{
    Matrix4 *newPlace;
    Matrix4 *saved;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (graphics) {
        PushStackSlot(graphics->psxMatrixStack);
        newPlace = PeekPointerStack(graphics->psxMatrixStack);
        saved = newPlace;
        if (saved) {
            *(Block30 *)saved = *(Block30 *)((char *)psxLibraryState + 16);
        }
    }
}

/* WHAT IT DOES: Gives the cosine of an angle in whole numbers.
 * HOW: The angle is turned into degrees, 4096 being a full turn, and the cosine is taken in
 *      floating point.
 * Entry: angle the angle.
 * Exit: the cosine times 4096. */
/* @implements 0x00661FBD ff7 PsxCos */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int PsxCos(int angle)
{
    return (int)(cos(DegreesToRadians((float)angle * 0.087890625f)) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Calls PsxCos and does nothing else.
 * HOW: The angle is only handed on. Nothing calls it.
 * Entry: angle the angle.
 * Exit: nothing. */
/* @implements 0x00661FE7 ff7 PsxCosAgain */
void PsxCosAgain(int angle)
{
    PsxCos(angle);
}

/* WHAT IT DOES: Gives the sine of an angle in whole numbers.
 * HOW: The angle is turned into degrees, 4096 being a full turn, and the sine is taken in
 *      floating point.
 * Entry: angle the angle.
 * Exit: the sine times 4096. */
/* @implements 0x00661FF8 ff7 PsxSin */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int PsxSin(int angle)
{
    return (int)(sin(DegreesToRadians((float)angle * 0.087890625f)) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Calls PsxSin and does nothing else.
 * HOW: The angle is only handed on. Nothing calls it.
 * Entry: angle the angle.
 * Exit: nothing. */
/* @implements 0x00662022 ff7 PsxSinAgain */
void PsxSinAgain(int angle)
{
    PsxSin(angle);
}

/* WHAT IT DOES: Gives the angle of a direction.
 * HOW: The arc tangent of y over x is taken in floating point, turned into degrees and then
 *      into the unit in which 4096 is a full turn.
 * Entry: y the vertical part; x the horizontal part.
 * Exit: the angle, from -2048 to 2048. */
/* @implements 0x00662033 ff7 PsxArcTan */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int PsxArcTan(int y, int x)
{
    int angle;
    double radians;

    radians = atan2(y, x);
    angle = (int)(RadiansToDegrees(radians) * 11.377778f);
    return angle;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Turns a matrix around the x axis.
 * HOW: The turn and the matrix are multiplied as floats, the turn standing in front when the
 *      library works by columns and behind when it works by rows. The move of the matrix stays.
 * Entry: angle the angle, 4096 is a full turn; matrix the matrix.
 * Exit: matrix. */
/* @implements 0x0066206B ff7 PsxRotMatrixX */
PsxMatrix *PsxRotMatrixX(int angle, PsxMatrix *matrix)
{
    int matrixFloats[16];
    int thisTurnFloats[16];
    int productFloatsNow[3];
    float columnMoveXNow;
    int notUsed[3];
    float columnMoveYNow;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)matrixFloats);
        MakeColumnRotationMatrixX((float)angle * 0.087890625f, (Matrix4 *)thisTurnFloats);
        MultiplyRotation((int)thisTurnFloats, (int)matrixFloats, (int)productFloatsNow);
        KeepMatrixRotation((Matrix4 *)productFloatsNow);
        columnMoveXNow = (float)matrix->transX;
        columnMoveYNow = (float)matrix->transY;
        columnMoveZHeld = (float)matrix->transZ;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)matrix, (Matrix4 *)productFloatsNow);
    } else {
        PsxMatrixToFloat(matrix, (Matrix4 *)matrixFloats);
        MakeRotationMatrixX((float)angle * 0.087890625f, (Matrix4 *)thisTurnFloats);
        MultiplyRotation((int)matrixFloats, (int)thisTurnFloats, (int)productFloatsNow);
        KeepMatrixRotation((Matrix4 *)productFloatsNow);
        rowMoveXWord = (float)matrix->transX;
        theRowMoveY = (float)matrix->transY;
        thisRowMoveZ = (float)matrix->transZ;
        FloatMatrixToPsx((PsxMatrixNode *)matrix, (Matrix4 *)productFloatsNow);
    }
    return matrix;
}

/* WHAT IT DOES: Turns a matrix around the y axis.
 * HOW: The turn and the matrix are multiplied as floats, the turn standing in front when the
 *      library works by columns and behind when it works by rows. The move of the matrix stays.
 * Entry: angle the angle, 4096 is a full turn; matrix the matrix.
 * Exit: matrix. */
/* @implements 0x0066217C ff7 PsxRotMatrixY */
PsxMatrix *PsxRotMatrixY(int angle, PsxMatrix *matrix)
{
    int matrixFloats[16];
    int thisTurnFloats[16];
    int productFloatsNow[3];
    float columnMoveXNow;
    int notUsed[3];
    float columnMoveYNow;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)matrixFloats);
        MakeColumnRotationMatrixY((float)angle * 0.087890625f, (Matrix4 *)thisTurnFloats);
        MultiplyRotation((int)thisTurnFloats, (int)matrixFloats, (int)productFloatsNow);
        KeepMatrixRotation((Matrix4 *)productFloatsNow);
        columnMoveXNow = (float)matrix->transX;
        columnMoveYNow = (float)matrix->transY;
        columnMoveZHeld = (float)matrix->transZ;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)matrix, (Matrix4 *)productFloatsNow);
    } else {
        PsxMatrixToFloat(matrix, (Matrix4 *)matrixFloats);
        MakeRotationMatrixY((float)angle * 0.087890625f, (Matrix4 *)thisTurnFloats);
        MultiplyRotation((int)matrixFloats, (int)thisTurnFloats, (int)productFloatsNow);
        KeepMatrixRotation((Matrix4 *)productFloatsNow);
        rowMoveXWord = (float)matrix->transX;
        theRowMoveY = (float)matrix->transY;
        thisRowMoveZ = (float)matrix->transZ;
        FloatMatrixToPsx((PsxMatrixNode *)matrix, (Matrix4 *)productFloatsNow);
    }
    return matrix;
}

/* WHAT IT DOES: Turns a matrix around the z axis.
 * HOW: The turn and the matrix are multiplied as floats, the turn standing in front when the
 *      library works by columns and behind when it works by rows. The move of the matrix stays.
 * Entry: angle the angle, 4096 is a full turn; matrix the matrix.
 * Exit: matrix. */
/* @implements 0x0066228D ff7 PsxRotMatrixZ */
PsxMatrix *PsxRotMatrixZ(int angle, PsxMatrix *matrix)
{
    int matrixFloats[16];
    int thisTurnFloats[16];
    int productFloatsNow[3];
    float columnMoveXNow;
    int notUsed[3];
    float columnMoveYNow;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)matrixFloats);
        MakeColumnRotationMatrixZ((float)angle * 0.087890625f, (Matrix4 *)thisTurnFloats);
        MultiplyRotation((int)thisTurnFloats, (int)matrixFloats, (int)productFloatsNow);
        KeepMatrixRotation((Matrix4 *)productFloatsNow);
        columnMoveXNow = (float)matrix->transX;
        columnMoveYNow = (float)matrix->transY;
        columnMoveZHeld = (float)matrix->transZ;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)matrix, (Matrix4 *)productFloatsNow);
    } else {
        PsxMatrixToFloat(matrix, (Matrix4 *)matrixFloats);
        MakeRotationMatrixZ((float)angle * 0.087890625f, (Matrix4 *)thisTurnFloats);
        MultiplyRotation((int)matrixFloats, (int)thisTurnFloats, (int)productFloatsNow);
        KeepMatrixRotation((Matrix4 *)productFloatsNow);
        rowMoveXWord = (float)matrix->transX;
        theRowMoveY = (float)matrix->transY;
        thisRowMoveZ = (float)matrix->transZ;
        FloatMatrixToPsx((PsxMatrixNode *)matrix, (Matrix4 *)productFloatsNow);
    }
    return matrix;
}

/* WHAT IT DOES: Makes a matrix that turns by three angles.
 * HOW: A matrix for each axis is made in floats and they are multiplied in the order x, y, z,
 *      by columns or by rows as PsxSetColumnOrder has chosen. The move of the matrix stays.
 * Entry: angles the three angles, 4096 is a full turn; matrix takes the turn.
 * Exit: matrix. */
/* @implements 0x0066239E ff7 PsxRotMatrix */
PsxTurnMatrix *PsxRotMatrix(EffectScratchVector *angles, PsxTurnMatrix *matrix)
{
    int theFirstProduct[16];
    int ownTurnX[16];
    int turnZHeld[16];
    int product[3];
    float thisColumnMoveX;
    int notUsed[3];
    float columnMoveYNow;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;
    int turnY[16];

    if (psxLibraryState->columnOrder) {
        MakeColumnRotationMatrixX((float)angles->x * 0.087890625f, (Matrix4 *)ownTurnX);
        MakeColumnRotationMatrixY((float)angles->y * 0.087890625f, (Matrix4 *)turnY);
        MakeColumnRotationMatrixZ((float)angles->z * 0.087890625f, (Matrix4 *)turnZHeld);
        MultiplyRotation((int)ownTurnX, (int)turnY, (int)theFirstProduct);
        MultiplyRotation((int)theFirstProduct, (int)turnZHeld, (int)product);
        KeepMatrixRotation((Matrix4 *)product);
        thisColumnMoveX = (float)matrix->transX;
        columnMoveYNow = (float)matrix->transY;
        columnMoveZHeld = (float)matrix->transZ;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)matrix, (Matrix4 *)product);
    } else {
        MakeRotationMatrixX((float)angles->x * 0.087890625f, (Matrix4 *)ownTurnX);
        MakeRotationMatrixY((float)angles->y * 0.087890625f, (Matrix4 *)turnY);
        MakeRotationMatrixZ((float)angles->z * 0.087890625f, (Matrix4 *)turnZHeld);
        MultiplyRotation((int)ownTurnX, (int)turnY, (int)theFirstProduct);
        MultiplyRotation((int)theFirstProduct, (int)turnZHeld, (int)product);
        KeepMatrixRotation((Matrix4 *)product);
        rowMoveXWord = (float)matrix->transX;
        theRowMoveY = (float)matrix->transY;
        thisRowMoveZ = (float)matrix->transZ;
        FloatMatrixToPsx((PsxMatrixNode *)matrix, (Matrix4 *)product);
    }
    return matrix;
}

/* WHAT IT DOES: Makes a matrix that turns by three angles.
 * HOW: A matrix for each axis is made in floats and they are multiplied in the order y, x, z,
 *      by columns or by rows as PsxSetColumnOrder has chosen. The move of the matrix stays.
 * Entry: angles the three angles, 4096 is a full turn; matrix takes the turn.
 * Exit: matrix. */
/* @implements 0x00662598 ff7 PsxRotMatrixYXZ */
PsxMatrix *PsxRotMatrixYXZ(EffectScratchVector *angles, PsxMatrix *matrix)
{
    int theFirstProduct[16];
    int ownTurnX[16];
    int turnZHeld[16];
    int product[3];
    float thisColumnMoveX;
    int notUsed[3];
    float columnMoveYNow;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;
    int turnY[16];

    if (psxLibraryState->columnOrder) {
        MakeColumnRotationMatrixX((float)angles->x * 0.087890625f, (Matrix4 *)ownTurnX);
        MakeColumnRotationMatrixY((float)angles->y * 0.087890625f, (Matrix4 *)turnY);
        MakeColumnRotationMatrixZ((float)angles->z * 0.087890625f, (Matrix4 *)turnZHeld);
        MultiplyRotation((int)turnY, (int)ownTurnX, (int)theFirstProduct);
        MultiplyRotation((int)theFirstProduct, (int)turnZHeld, (int)product);
        KeepMatrixRotation((Matrix4 *)product);
        thisColumnMoveX = (float)matrix->transX;
        columnMoveYNow = (float)matrix->transY;
        columnMoveZHeld = (float)matrix->transZ;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)matrix, (Matrix4 *)product);
    } else {
        MakeRotationMatrixX((float)angles->x * 0.087890625f, (Matrix4 *)ownTurnX);
        MakeRotationMatrixY((float)angles->y * 0.087890625f, (Matrix4 *)turnY);
        MakeRotationMatrixZ((float)angles->z * 0.087890625f, (Matrix4 *)turnZHeld);
        MultiplyRotation((int)turnY, (int)ownTurnX, (int)theFirstProduct);
        MultiplyRotation((int)theFirstProduct, (int)turnZHeld, (int)product);
        KeepMatrixRotation((Matrix4 *)product);
        rowMoveXWord = (float)matrix->transX;
        theRowMoveY = (float)matrix->transY;
        thisRowMoveZ = (float)matrix->transZ;
        FloatMatrixToPsx((PsxMatrixNode *)matrix, (Matrix4 *)product);
    }
    return matrix;
}

/* WHAT IT DOES: Makes a matrix that turns by three angles.
 * HOW: A matrix for each axis is made in floats and they are multiplied in the order z, y, x,
 *      by columns or by rows as PsxSetColumnOrder has chosen. The move of the matrix stays.
 * Entry: angles the three angles, 4096 is a full turn; matrix takes the turn.
 * Exit: matrix. */
/* @implements 0x00662792 ff7 PsxRotMatrixZYX */
PsxMatrixNode *PsxRotMatrixZYX(ShownEffectTask *angles, PsxMatrixNode *matrix)
{
    int theFirstProduct[16];
    int ownTurnX[16];
    int turnZHeld[16];
    int product[3];
    float thisColumnMoveX;
    int notUsed[3];
    float columnMoveYNow;
    int spare[3];
    float columnMoveZHeld;
    float rowMoveXWord;
    float theRowMoveY;
    float thisRowMoveZ;
    int unused;
    int turnY[16];

    if (psxLibraryState->columnOrder) {
        MakeColumnRotationMatrixX((float)angles->state * 0.087890625f, (Matrix4 *)ownTurnX);
        MakeColumnRotationMatrixY((float)angles->frame * 0.087890625f, (Matrix4 *)turnY);
        MakeColumnRotationMatrixZ((float)angles->x * 0.087890625f, (Matrix4 *)turnZHeld);
        MultiplyRotation((int)turnZHeld, (int)turnY, (int)theFirstProduct);
        MultiplyRotation((int)theFirstProduct, (int)ownTurnX, (int)product);
        KeepMatrixRotation((Matrix4 *)product);
        thisColumnMoveX = (float)matrix->transX;
        columnMoveYNow = (float)matrix->transY;
        columnMoveZHeld = (float)matrix->transZ;
        FloatColumnsToPsxMatrix(matrix, (Matrix4 *)product);
    } else {
        MakeRotationMatrixX((float)angles->state * 0.087890625f, (Matrix4 *)ownTurnX);
        MakeRotationMatrixY((float)angles->frame * 0.087890625f, (Matrix4 *)turnY);
        MakeRotationMatrixZ((float)angles->x * 0.087890625f, (Matrix4 *)turnZHeld);
        MultiplyRotation((int)turnZHeld, (int)turnY, (int)theFirstProduct);
        MultiplyRotation((int)theFirstProduct, (int)ownTurnX, (int)product);
        KeepMatrixRotation((Matrix4 *)product);
        rowMoveXWord = (float)matrix->transX;
        theRowMoveY = (float)matrix->transY;
        thisRowMoveZ = (float)matrix->transZ;
        FloatMatrixToPsx(matrix, (Matrix4 *)product);
    }
    return matrix;
}

/* WHAT IT DOES: Transforms a point by the present matrix and gives ints.
 * HOW: The point is turned in floats and cut to whole numbers, then the move of the matrix is
 *      added.
 * Entry: point the point; result takes the place; flag always becomes 0.
 * Exit: nothing. */
/* @implements 0x0066298C ff7 PsxRotTrans */
void PsxRotTrans(EffectScratchVector *point, EffectScratchWork *result, int *flag)
{
    int vector[3];
    int matrixFloats[16];
    float resultX;
    float ownResultY;
    float resultZ;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)((int)psxLibraryState + 16), (Matrix4 *)matrixFloats);
        PsxShortVectorToFloat(point, (FloatVector *)vector);
        RotateVectorBack((int)matrixFloats, (int)vector, (int)&resultX);
    } else {
        PsxMatrixToFloat((PsxMatrix *)((int)psxLibraryState + 16), (Matrix4 *)matrixFloats);
        PsxShortVectorToFloat(point, (FloatVector *)vector);
        RotateVector((int)matrixFloats, (int)vector, (int)&resultX);
    }
    result->x = (int)resultX + psxLibraryState->transX;
    result->y = (int)ownResultY + psxLibraryState->transY;
    result->z = (int)resultZ + psxLibraryState->transZ;
    *flag = 0;
}

/* WHAT IT DOES: Transforms a point by the present matrix and gives shorts.
 * HOW: As PsxRotTrans, with shorts as result.
 * Entry: point the point; result takes the place; flag always becomes 0.
 * Exit: nothing. */
/* @implements 0x00662A63 ff7 PsxRotTransSV */
void PsxRotTransSV(EffectScratchVector *point, EffectScratchVector *result, int *flag)
{
    int vector[3];
    int matrixFloats[16];
    float resultX;
    float ownResultY;
    float resultZ;

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)((int)psxLibraryState + 16), (Matrix4 *)matrixFloats);
        PsxShortVectorToFloat(point, (FloatVector *)vector);
        RotateVectorBack((int)matrixFloats, (int)vector, (int)&resultX);
    } else {
        PsxMatrixToFloat((PsxMatrix *)((int)psxLibraryState + 16), (Matrix4 *)matrixFloats);
        PsxShortVectorToFloat(point, (FloatVector *)vector);
        RotateVector((int)matrixFloats, (int)vector, (int)&resultX);
    }
    result->x = (int)resultX + psxLibraryState->transX;
    result->y = (int)ownResultY + psxLibraryState->transY;
    result->z = (int)resultZ + psxLibraryState->transZ;
    *flag = 0;
}

/* WHAT IT DOES: Transforms a point by the present matrix and gives its place on the screen.
 * HOW: The point is turned and moved, always by columns, then multiplied by the distance of the
 *      view plane, divided by its depth and moved to the middle of the screen.
 * Entry: point the point; screen takes the place; depthFactor and flag always become 0.
 * Exit: a quarter of the depth, or 0 when the depth is 0; then the place on the screen is not
 *        written. */
/* @implements 0x00662B3D ff7 PsxRotTransPers */
int PsxRotTransPers(EffectScratchVector *point, EffectScratchVector *screen, int *depthFactor, int *flag)
{
    int vector[3];
    int matrixFloats[16];
    float viewZ;
    float viewY;
    float viewX;
    int curQuarterDepth;
    float thisTurnedX;
    float ownTurnedY;
    float oneTurnedZ;

    PsxShortVectorToFloat(point, (FloatVector *)vector);
    PsxMatrixToFloatColumns((PsxTurnMatrix *)((int)psxLibraryState + 16), (Matrix4 *)matrixFloats);
    RotateVectorBack((int)matrixFloats, (int)vector, (int)&thisTurnedX);
    viewX = (float)psxLibraryState->transX + thisTurnedX;
    viewY = (float)psxLibraryState->transY + ownTurnedY;
    viewZ = (float)psxLibraryState->transZ + oneTurnedZ;
    if (viewZ != 0.0f) {
        screen->x = (int)(viewX * psxLibraryState->viewDistance / viewZ + psxLibraryState->floatOffsetX);
        screen->y = (int)(viewY * psxLibraryState->viewDistance / viewZ + psxLibraryState->floatOffsetY);
        curQuarterDepth = (int)(viewZ * 0.25);
    } else {
        curQuarterDepth = 0;
    }
    *depthFactor = 0;
    *flag = 0;
    return curQuarterDepth;
}

/* WHAT IT DOES: Gives the point in the world that belongs to a place on the screen and a depth.
 * HOW: The projection is undone with four times the depth; then the move of the matrix is taken
 *      away and the turn undone with the transposed matrix, which is right as long as the
 *      matrix does not scale.
 * Entry: screenX and screenY the place; quarterDepth a quarter of the depth; matrix the matrix;
 *        floatPoint and shortPoint both take the point.
 * Exit: nothing. */
/* @implements 0x00662C2F ff7 PsxScreenToWorld */
void PsxScreenToWorld(int screenX, int screenY, int quarterDepth, PsxTurnMatrix *matrix, FloatVector *floatPoint, PsxShortVector *shortPoint)
{
    int oneInverse[16];
    float theMovedX;
    float theMovedY;
    float movedZ;
    int matrixFloats[16];
    float viewZ;
    float viewY;
    float viewX;

    viewZ = (float)(quarterDepth * 4);
    viewX = ((float)screenX - psxLibraryState->floatOffsetX) * viewZ / psxLibraryState->viewDistance;
    viewY = ((float)screenY - psxLibraryState->floatOffsetY) * viewZ / psxLibraryState->viewDistance;
    theMovedX = viewX - (float)matrix->transX;
    theMovedY = viewY - (float)matrix->transY;
    movedZ = viewZ - (float)matrix->transZ;
    PsxMatrixToFloatColumns(matrix, (Matrix4 *)matrixFloats);
    if (0) {
        InvertMatrix((float *)matrixFloats, (Matrix4 *)oneInverse);
        RotateVectorBack((int)oneInverse, (int)&theMovedX, (int)floatPoint);
    } else {
        TransposeMatrixInPlace((Matrix4 *)matrixFloats);
        RotateVectorBack((int)matrixFloats, (int)&theMovedX, (int)floatPoint);
    }
    shortPoint->x = (int)floatPoint->x;
    shortPoint->y = (int)floatPoint->y;
    shortPoint->z = (int)floatPoint->z;
}

/* WHAT IT DOES: Projects a point and keeps its depth for the next drawing.
 * HOW: ProjectPointToScreen does the work with the present matrix. The depth on the screen and
 *      one divided by the distance stay in the state of the library for PsxGetLastDepth and
 *      PsxGetLastInverseW.
 * Entry: point the point; screen takes the place; depthFactor and flag always become 0.
 * Exit: a quarter of the depth, or 0 when the point cannot be projected; then the place is not
 *        written. */
/* @implements 0x00662D3E ff7 PsxRotTransPersKeepDepth */
int PsxRotTransPersKeepDepth(EffectScratchVector *point, ScratchCorners *screen, EffectScratchWork *depthFactor, int *flag)
{
    int vector[3];
    int matrixFloats[16];
    float screenXHeld;
    float screenYNow;
    int screenDepth;
    int inverseW;
    int quarterDepthHere;
    int myClipPoint[2];
    float clipDepth;
    int unusedKept;

    PsxMatrixToTransposedFloat((PsxTurnMatrix *)((int)psxLibraryState + 16), (Matrix4 *)matrixFloats);
    PsxShortVectorToFloat(point, (FloatVector *)vector);
    if (ProjectPointToScreen((Matrix4 *)matrixFloats, (int)vector, (ClipPoint *)myClipPoint, (ScreenPoint *)&screenXHeld)) {
        screen->corner0X = (int)screenXHeld;
        screen->corner0Y = (int)screenYNow;
        *(int *)((char *)psxLibraryState + 84) = screenDepth;
        *(int *)((char *)psxLibraryState + 88) = inverseW;
        quarterDepthHere = (int)(clipDepth * 0.25);
    } else {
        quarterDepthHere = 0;
    }
    depthFactor->x = 0;
    *flag = 0;
    return quarterDepthHere;
}

/* WHAT IT DOES: Stores the background colour of the PSX library.
 * HOW: The bytes are stored blue first, with 255 behind them. Nothing in the library reads them
 *      again.
 * Entry: red, green and blue the colour.
 * Exit: nothing. */
/* @implements 0x00662DEE ff7 PsxSetBackColour */
void PsxSetBackColour(u8 red, u8 green, u8 blue)
{
    psxLibraryState->backRed = red;
    psxLibraryState->backGreen = green;
    psxLibraryState->backBlue = blue;
    psxLibraryState->backAlpha = 255;
}

/* WHAT IT DOES: Stores the far colour that colours fade to with depth.
 * HOW: The bytes are stored blue first, with 255 behind them.
 * Entry: red, green and blue the colour.
 * Exit: nothing. */
/* @implements 0x00662E1F ff7 PsxSetFarColour */
void PsxSetFarColour(int red, int green, int blue)
{
    *(u8 *)((char *)psxLibraryState + 82) = red;
    *(u8 *)((char *)psxLibraryState + 81) = green;
    *(u8 *)((char *)psxLibraryState + 80) = blue;
    *(u8 *)((char *)psxLibraryState + 83) = 255;
}

/* WHAT IT DOES: Scales the columns of a matrix by a vector.
 * HOW: The turn becomes floats, the first column is multiplied by the first part of the scale,
 *      the second by the second and the third by the third. The move stays.
 * Entry: matrix the matrix; scale the vector, 4096 being 1.
 * Exit: matrix. */
/* @implements 0x00662E50 ff7 PsxScaleMatrix */
PsxMatrix *PsxScaleMatrix(PsxMatrix *matrix, ScaleWork *scale)
{
    float thisScaleX;
    float thisScaleY;
    float scaleZHere;
    float curM00;
    float m01;
    float theM02;
    int spare;
    float theM10;
    float m11Val;
    float m12Here;
    int thisUnused;
    float m20Here;
    float thisM21;
    float m22Local;
    int unused[5];

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)&curM00);
        PsxFixedVectorToFloat(scale, (FloatVector *)&thisScaleX);
        curM00 *= thisScaleX;
        theM10 *= thisScaleX;
        m20Here *= thisScaleX;
        m01 *= thisScaleY;
        m11Val *= thisScaleY;
        thisM21 *= thisScaleY;
        theM02 *= scaleZHere;
        m12Here *= scaleZHere;
        m22Local *= scaleZHere;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)matrix, (Matrix4 *)&curM00);
    } else {
        PsxMatrixToFloat(matrix, (Matrix4 *)&curM00);
        PsxFixedVectorToFloat(scale, (FloatVector *)&thisScaleX);
        curM00 *= thisScaleX;
        theM10 *= thisScaleX;
        m20Here *= thisScaleX;
        m01 *= thisScaleY;
        m11Val *= thisScaleY;
        thisM21 *= thisScaleY;
        theM02 *= scaleZHere;
        m12Here *= scaleZHere;
        m22Local *= scaleZHere;
        FloatMatrixToPsx((PsxMatrixNode *)matrix, (Matrix4 *)&curM00);
    }
    return matrix;
}

/* WHAT IT DOES: Scales the rows of a matrix by a vector.
 * HOW: As PsxScaleMatrix, but the first row takes the first part of the scale, and so on.
 * Entry: matrix the matrix; scale the vector, 4096 being 1.
 * Exit: matrix. */
/* @implements 0x00662F73 ff7 PsxScaleMatrixL */
PsxMatrix *PsxScaleMatrixL(PsxMatrix *matrix, ScaleWork *scale)
{
    float thisScaleX;
    float thisScaleY;
    float scaleZHere;
    float curM00;
    float m01;
    float theM02;
    int spare;
    float theM10;
    float m11Val;
    float m12Here;
    int thisUnused;
    float m20Here;
    float thisM21;
    float m22Local;
    int unused[5];

    if (psxLibraryState->columnOrder) {
        PsxMatrixToFloatColumns((PsxTurnMatrix *)matrix, (Matrix4 *)&curM00);
        PsxFixedVectorToFloat(scale, (FloatVector *)&thisScaleX);
        curM00 *= thisScaleX;
        m01 *= thisScaleX;
        theM02 *= thisScaleX;
        theM10 *= thisScaleY;
        m11Val *= thisScaleY;
        m12Here *= thisScaleY;
        m20Here *= scaleZHere;
        thisM21 *= scaleZHere;
        m22Local *= scaleZHere;
        FloatColumnsToPsxMatrix((PsxMatrixNode *)matrix, (Matrix4 *)&curM00);
    } else {
        PsxMatrixToFloat(matrix, (Matrix4 *)&curM00);
        PsxFixedVectorToFloat(scale, (FloatVector *)&thisScaleX);
        curM00 *= thisScaleX;
        m01 *= thisScaleX;
        theM02 *= thisScaleX;
        theM10 *= thisScaleY;
        m11Val *= thisScaleY;
        m12Here *= thisScaleY;
        m20Here *= scaleZHere;
        thisM21 *= scaleZHere;
        m22Local *= scaleZHere;
        FloatMatrixToPsx((PsxMatrixNode *)matrix, (Matrix4 *)&curM00);
    }
    return matrix;
}

/* WHAT IT DOES: Copies the turn of the present matrix.
 * HOW: Copies the nine numbers; the move is left out.
 * Entry: matrix takes the numbers.
 * Exit: nothing. */
/* @implements 0x00663096 ff7 PsxReadRotMatrix */
void PsxReadRotMatrix(PsxMatrixNode *matrix)
{
    matrix->m00 = psxLibraryState->m00;
    matrix->m01 = psxLibraryState->m01;
    matrix->m02 = psxLibraryState->m02;
    matrix->m10 = psxLibraryState->m10;
    matrix->m11 = psxLibraryState->m11;
    matrix->m12 = psxLibraryState->m12;
    matrix->m20 = psxLibraryState->m20;
    matrix->m21 = psxLibraryState->m21;
    matrix->m22 = psxLibraryState->m22;
}

/* WHAT IT DOES: Sets the turn of the present matrix.
 * HOW: Copies the nine numbers; the move stays.
 * Entry: matrix the matrix.
 * Exit: nothing. */
/* @implements 0x00663133 ff7 PsxSetRotMatrix */
void PsxSetRotMatrix(PsxTurnMatrix *matrix)
{
    psxLibraryState->m00 = matrix->m00;
    psxLibraryState->m01 = matrix->m01;
    psxLibraryState->m02 = matrix->m02;
    psxLibraryState->m10 = matrix->m10;
    psxLibraryState->m11 = matrix->m11;
    psxLibraryState->m12 = matrix->m12;
    psxLibraryState->m20 = matrix->m20;
    psxLibraryState->m21 = matrix->m21;
    psxLibraryState->m22 = matrix->m22;
}

/* WHAT IT DOES: Sets the move of the present matrix.
 * HOW: Copies the three numbers; the turn stays.
 * Entry: matrix the matrix.
 * Exit: nothing. */
/* @implements 0x006631C7 ff7 PsxSetTransMatrix */
void PsxSetTransMatrix(PsxMatrixNode *matrix)
{
    psxLibraryState->transX = matrix->transX;
    psxLibraryState->transY = matrix->transY;
    psxLibraryState->transZ = matrix->transZ;
}

/* WHAT IT DOES: Gives the square root of a whole number.
 * HOW: Taken in floating point and cut to a whole number.
 * Entry: value the number.
 * Exit: the root. */
/* @implements 0x006631F6 ff7 PsxSquareRoot0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int PsxSquareRoot0(int value)
{
    return (int)sqrt((float)value);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the square root of a number of 1/4096.
 * HOW: Taken in floating point.
 * Entry: value the number.
 * Exit: the root in numbers of 1/4096. */
/* @implements 0x00663208 ff7 PsxSquareRoot12 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int PsxSquareRoot12(int value)
{
    return (int)(sqrt((float)value / 4096.0f) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sets the move of a matrix.
 * HOW: Copies the three numbers.
 * Entry: matrix the matrix; move the vector.
 * Exit: matrix. */
/* @implements 0x00663226 ff7 PsxTransMatrix */
PsxMatrixNode *PsxTransMatrix(PsxMatrixNode *matrix, EffectScratchWork *move)
{
    matrix->transX = move->x;
    matrix->transY = move->y;
    matrix->transZ = move->z;
    return matrix;
}

/* WHAT IT DOES: Transposes the turn of a matrix.
 * HOW: The source is copied first, so both may be the same. The move of the target is not
 *      touched.
 * Entry: source the address of the matrix; target takes the turn.
 * Exit: target. */
/* @implements 0x00663251 ff7 PsxTransposeMatrix */
PsxTurnMatrix *PsxTransposeMatrix(int source, PsxTurnMatrix *target)
{
    s16 curWords0[2];
    s16 words2[2];
    s16 words4[2];
    s16 oneWords6[2];
    s16 curLastWord;
    int unused[3];

    *(Block30 *)curWords0 = *(Block30 *)source;
    target->m00 = curWords0[0];
    target->m01 = words2[1];
    target->m02 = oneWords6[0];
    target->m10 = curWords0[1];
    target->m11 = words4[0];
    target->m12 = oneWords6[1];
    target->m20 = words2[0];
    target->m21 = words4[1];
    target->m22 = curLastWord;
    return target;
}

/* WHAT IT DOES: Transposes the turn of a matrix and copies its move.
 * HOW: As PsxTransposeMatrix; the three numbers of the move are taken over as they are.
 * Entry: source the address of the matrix; target takes it.
 * Exit: target. */
/* @implements 0x006632D3 ff7 PsxTransposeMatrixKeepMove */
PsxTurnMatrix *PsxTransposeMatrixKeepMove(int source, PsxTurnMatrix *target)
{
    s16 curWords0[2];
    s16 words2[2];
    s16 words4[2];
    s16 oneWords6[2];
    s16 words8Here[4];
    int moveEnd[2];

    *(Block30 *)curWords0 = *(Block30 *)source;
    target->m00 = curWords0[0];
    target->m01 = words2[1];
    target->m02 = oneWords6[0];
    target->m10 = curWords0[1];
    target->m11 = words4[0];
    target->m12 = oneWords6[1];
    target->m20 = words2[0];
    target->m21 = words4[1];
    target->m22 = words8Here[0];
    target->transX = *(int *)((char *)words8Here + 2);
    target->transY = *(int *)((char *)words8Here + 6);
    target->transZ = *(int *)((char *)moveEnd + 2);
    return target;
}

/* WHAT IT DOES: Brings a vector of ints to the length 4096.
 * HOW: The three parts are divided by the root of the sum of their squares and multiplied by
 *      4096. A vector without a length gives 0, 0, 0.
 * Entry: source the vector; target takes ints.
 * Exit: the squared length of the source. */
/* @implements 0x00663370 ff7 PsxVectorNormal */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int PsxVectorNormal(EffectScratchWork *source, EffectScratchWork *target)
{
    float thisZ;
    float thisY;
    float factor;
    float xCur;
    float squaredLength;

    xCur = (float)source->x;
    thisY = (float)source->y;
    thisZ = (float)source->z;
    squaredLength = xCur * xCur + thisY * thisY + thisZ * thisZ;
    factor = squaredLength;
    factor = sqrt(factor);
    if (factor > 0.0f) {
        factor = 4096.0f / factor;
        target->x = (int)(xCur * factor);
        target->y = (int)(thisY * factor);
        target->z = (int)(thisZ * factor);
    } else {
        target->x = 0;
        target->y = 0;
        target->z = 0;
    }
    return (int)squaredLength;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Brings a vector of ints to the length 4096 and gives shorts.
 * HOW: The three parts are divided by the root of the sum of their squares and multiplied by
 *      4096. A vector without a length gives 0, 0, 0.
 * Entry: source the vector; target takes shorts.
 * Exit: the squared length of the source. */
/* @implements 0x00663433 ff7 PsxVectorNormalS */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int PsxVectorNormalS(EffectScratchWork *source, EffectScratchVector *target)
{
    float thisZ;
    float thisY;
    float factor;
    float xCur;
    float squaredLength;

    xCur = (float)source->x;
    thisY = (float)source->y;
    thisZ = (float)source->z;
    squaredLength = xCur * xCur + thisY * thisY + thisZ * thisZ;
    factor = squaredLength;
    factor = sqrt(factor);
    if (factor > 0.0f) {
        factor = 1.0f / factor;
        target->x = (int)(xCur * factor * 4096.0f);
        target->y = (int)(thisY * factor * 4096.0f);
        target->z = (int)(thisZ * factor * 4096.0f);
    } else {
        target->x = 0;
        target->y = 0;
        target->z = 0;
    }
    return (int)squaredLength;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Brings a vector of shorts to the length 4096 and gives shorts.
 * HOW: The three parts are divided by the root of the sum of their squares and multiplied by
 *      4096. A vector without a length gives 0, 0, 0.
 * Entry: source the vector; target takes shorts.
 * Exit: the squared length of the source. */
/* @implements 0x00663508 ff7 PsxVectorNormalSS */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int PsxVectorNormalSS(TracedPoint *source, PsxMatrix *target)
{
    float thisZ;
    float thisY;
    float factor;
    float xCur;
    float squaredLength;

    xCur = (float)source->x;
    thisY = (float)source->y;
    thisZ = (float)source->z;
    squaredLength = xCur * xCur + thisY * thisY + thisZ * thisZ;
    factor = squaredLength;
    factor = sqrt(factor);
    if (factor > 0.0f) {
        factor = 1.0f / factor;
        target->m00 = (int)(xCur * factor * 4096.0f);
        target->m01 = (int)(thisY * factor * 4096.0f);
        target->m02 = (int)(thisZ * factor * 4096.0f);
    } else {
        target->m00 = 0;
        target->m01 = 0;
        target->m02 = 0;
    }
    return (int)squaredLength;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the outer product of two vectors.
 * HOW: Worked out in floats and cut to whole numbers.
 * Entry: first and second the vectors; product takes the result.
 * Exit: nothing. */
/* @implements 0x006635F2 ff7 PsxOuterProduct0 */
void PsxOuterProduct0(EffectScratchWork *first, EffectScratchWork *second, EffectScratchWork *product)
{
    float firstX;
    float theFirstY;
    float firstZ;
    float theProductX;
    float productY;
    float productZ;
    float secondX;
    float theSecondY;
    float theSecondZ;

    LongVectorToFloat(first, (FloatVector *)&firstX);
    LongVectorToFloat(second, (FloatVector *)&secondX);
    theProductX = theFirstY * theSecondZ - firstZ * theSecondY;
    productY = firstZ * secondX - firstX * theSecondZ;
    productZ = firstX * theSecondY - theFirstY * secondX;
    FloatVectorToLong(product, (FloatVector *)&theProductX);
}

/* WHAT IT DOES: Gives the outer product of two vectors in numbers of 1/4096.
 * HOW: Worked out in floats.
 * Entry: first and second the vectors; product takes the result.
 * Exit: nothing. */
/* @implements 0x0066365F ff7 PsxOuterProduct12 */
void PsxOuterProduct12(ScaleWork *first, ScaleWork *second, EffectScratchWork *product)
{
    float firstX;
    float theFirstY;
    float firstZ;
    float theProductX;
    float productY;
    float productZ;
    float secondX;
    float theSecondY;
    float theSecondZ;

    PsxFixedVectorToFloat(first, (FloatVector *)&firstX);
    PsxFixedVectorToFloat(second, (FloatVector *)&secondX);
    theProductX = theFirstY * theSecondZ - firstZ * theSecondY;
    productY = firstZ * secondX - firstX * theSecondZ;
    productZ = firstX * theSecondY - theFirstY * secondX;
    FloatVectorToPsxFixed(product, (FloatVector *)&theProductX);
}

/* WHAT IT DOES: Gives back the number it is handed; which call of the PSX library it stands for
 *      is not known.
 * HOW: Does nothing else. Nothing calls it.
 * Entry: value the number.
 * Exit: value. */
/* @implements 0x006636CC ff7 PsxGiveBackValue */
int PsxGiveBackValue(int value)
{
    return value;
}

/* WHAT IT DOES: Answers 0; which call of the PSX library it stands for is not known.
 * HOW: Does nothing else. Nothing calls it.
 * Entry: nothing.
 * Exit: 0. */
/* @implements 0x006636D4 ff7 PsxGiveZero */
int PsxGiveZero(void)
{
    return 0;
}

/* WHAT IT DOES: Does nothing; called with 1 when a task list is full. The purpose is not known.
 * HOW: The body is empty.
 * Entry: value is not looked at.
 * Exit: nothing. */
/* @implements 0x006636DB ff7 PsxEmptyCallB */
void PsxEmptyCallB(int value)
{
}

/* WHAT IT DOES: Does nothing; the first of four calls when a task list is full. The purpose is
 *      not known.
 * HOW: The body is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006636E0 ff7 PsxEmptyCallA */
void PsxEmptyCallA(void)
{
}

/* WHAT IT DOES: Does nothing; the third of four calls when a task list is full. The purpose is
 *      not known.
 * HOW: The body is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006636E5 ff7 PsxEmptyCallC */
void PsxEmptyCallC(void)
{
}

/* WHAT IT DOES: Does nothing; called with a letter and the number of the task list that is
 *      full.
 * HOW: The body is empty.
 * Entry: letter and listNumber are not looked at.
 * Exit: nothing. */
/* @implements 0x006636EA ff7 PsxReportFullList */
void PsxReportFullList(int letter, int listNumber)
{
}

/* WHAT IT DOES: Transforms a point by the camera matrix of the graphics record.
 * HOW: The point is turned and moved in floats and cut to whole numbers. Nothing calls it.
 * Entry: point the point; result takes the place; flag always becomes 0.
 * Exit: nothing. */
/* @implements 0x006636EF ff7 PsxTransformByCamera */
void PsxTransformByCamera(EffectScratchVector *point, EffectScratchWork *result, int *flag)
{
    int vector[3];
    float viewXValue;
    float viewYUsed;
    float viewZ;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    *flag = 0;
    ShortVectorToFloat(point, (FloatVector *)vector);
    RotateVector((int)graphics->cameraMatrix, (int)vector, (int)&viewXValue);
    viewXValue += graphics->cameraMatrix->m30;
    viewYUsed += graphics->cameraMatrix->m31;
    viewZ += graphics->cameraMatrix->m32;
    FloatVectorToLong(result, (FloatVector *)&viewXValue);
}

/* WHAT IT DOES: Frees a plain drawing set with all it holds.
 * HOW: An entry with flag 0x200 has a cut table and a sprite, any other a model and, with flag
 *      0x1000, a second one. The entries and the set follow.
 * Entry: drawingSet the set or 0.
 * Exit: nothing. */
/* @implements 0x0066377A ff7 FreePlainDrawingSet */
void FreePlainDrawingSet(PlainDrawingSet *drawingSet)
{
    int entryNumber;
    u16 *theEntryFlags;
    int *entry;
    GraphicsState *myGraphics;

    if (drawingSet) {
        if (drawingSet->entries) {
            myGraphics = GetGraphicsState();
            theEntryFlags = drawingSet->requests;
            entry = drawingSet->entries;
            for (entryNumber = 0; entryNumber < drawingSet->entryCount; entryNumber++) {
                if (*theEntryFlags & 0x200) {
                    FreeCutTableAt(entry);
                    FreeSpriteAt((int *)((int)entry + 4));
                } else {
                    FreeModelAt(entry, myGraphics);
                    if (*theEntryFlags & 0x1000) {
                        FreeModelAt((int *)((int)entry + 4), myGraphics);
                    }
                }
                theEntryFlags += 6;
                entry += 2;
            }
            FreeMemory((int)drawingSet->entries, "C:\\lib\\src\\graphics\\psx.cpp", 0x696);
        }
        FreeMemory((int)drawingSet, "C:\\lib\\src\\graphics\\psx.cpp", 0x699);
    }
}

/* WHAT IT DOES: Frees the plain drawing set a pointer names and clears the pointer.
 * HOW: Calls FreePlainDrawingSet when there is one. Nothing calls it.
 * Entry: setAddress the address of the pointer.
 * Exit: nothing. */
/* @implements 0x00663879 ff7 FreePlainDrawingSetAt */
void FreePlainDrawingSetAt(int *setAddress)
{
    if (setAddress && *setAddress) {
        FreePlainDrawingSet((PlainDrawingSet *)*setAddress);
        *setAddress = 0;
    }
}

/* WHAT IT DOES: Loads the drawings of a list of 12-byte requests.
 * HOW: This is the simple form of MakeDrawingSet. The flags of a request give the blend mode
 *      (low three bits), a set of matrices (0x10), a bit of the load options (8), and the kind:
 *      with 0x200 a cut table and a sprite of kind 13, which is clipped when 0x400 is set;
 *      without it a model and, with 0x1000, a second one. A drawing that cannot be loaded
 *      leaves a 0. Nothing calls it.
 * Entry: folder the folder of the files; count how many requests; requests the requests, which
 *        the set goes on using.
 * Exit: the set, or 0 without memory. */
/* @implements 0x006638A3 ff7 LoadPlainDrawingSet */
int LoadPlainDrawingSet(void *folder, void *count, PlainDrawingRequest *requests)
{
    int clipOn;
    int i;
    GraphicsLoadOptions *loadOptions;
    PlainDrawingRequest *request;
    int entryHeld;
    int optionStore[29];
    GraphicsState *graphicsHere;
    int thisFailed;
    int drawingSet;

    thisFailed = 1;
    drawingSet = (int)AllocateClearedMemory(1, 16, "C:\\lib\\src\\graphics\\psx.cpp", 0x6ac);
    if (drawingSet) {
        *(int *)((char *)drawingSet + 4) = (int)folder;
        *(int *)drawingSet = (int)count;
        *(int *)((char *)drawingSet + 8) = (int)requests;
        *(int *)((char *)drawingSet + 12) = (int)AllocateClearedMemory(*(int *)drawingSet, 8, "C:\\lib\\src\\graphics\\psx.cpp", 0x6b3);
        if (*(int *)((char *)drawingSet + 12)) {
            graphicsHere = GetGraphicsState();
            loadOptions = (GraphicsLoadOptions *)optionStore;
            InitLoadOptions(loadOptions);
            loadOptions->path = folder;
            request = requests;
            entryHeld = *(int *)((char *)drawingSet + 12);
            for (i = 0; i < *(int *)drawingSet; i++) {
                loadOptions->matrixCount = 0;
                if (request->flags & 0x10) {
                    loadOptions->matrixCount = 1;
                }
                loadOptions->scale = (float)request->scale;
                SetLoadBlendMode(request->flags & 7, loadOptions);
                if (request->flags & 8) {
                    loadOptions->optionBits = 1;
                }
                if (request->flags & 0x200) {
                    *(int *)entryHeld = (int)LoadCutTable(request->name, loadOptions);
                    if (request->flags & 0x400) {
                        clipOn = 1;
                    } else {
                        clipOn = 0;
                    }
                    *(int *)((char *)entryHeld + 4) = (int)CreateSprite(clipOn, 13, loadOptions, (char *)request->secondName, (SoftwareRenderer *)graphicsHere->spriteKit);
                } else {
                    *(int *)entryHeld = LoadModel(loadOptions, request->name, graphicsHere);
                    if (request->flags & 0x1000) {
                        *(int *)((char *)entryHeld + 4) = LoadModel(loadOptions, request->secondName, graphicsHere);
                    }
                }
                request++;
                *(&entryHeld) += 8;
            }
            thisFailed = 0;
        }
    }
    if (thisFailed) {
        FreePlainDrawingSet((PlainDrawingSet *)drawingSet);
        drawingSet = 0;
    }
    return drawingSet;
}

/* WHAT IT DOES: Gives the first address of an entry of a plain drawing set: the cut table of a
 *      sprite.
 * HOW: The four functions of this kind have the same code two by two; this one gives what
 *      GetPlainSetModel gives. Nothing calls it.
 * Entry: entryNumber the number of the entry; drawingSet the set or 0.
 * Exit: the address, or 0. */
/* @implements 0x00663B59 ff7 GetPlainSetCutTable */
int GetPlainSetCutTable(int entryNumber, PlainSetCutTables *drawingSet)
{
    int found;

    found = 0;
    if (drawingSet && drawingSet->entries) {
        found = *(int *)((char *)drawingSet->entries + entryNumber * 8);
    }
    return found;
}

/* WHAT IT DOES: Gives the second address of an entry of a plain drawing set: its sprite.
 * HOW: The same code as GetPlainSetSecondModel. Nothing calls it.
 * Entry: entryNumber the number of the entry; drawingSet the set or 0.
 * Exit: the address, or 0. */
/* @implements 0x00663B89 ff7 GetPlainSetSprite */
int GetPlainSetSprite(int entryNumber, PlainSetSprites *drawingSet)
{
    int found;

    found = 0;
    if (drawingSet && drawingSet->entries) {
        found = ((PlainSpriteEntry *)drawingSet->entries)[entryNumber].sprite;
    }
    return found;
}

/* WHAT IT DOES: Gives the first address of an entry of a plain drawing set: its model.
 * HOW: The same code as GetPlainSetCutTable. Nothing calls it.
 * Entry: entryNumber the number of the entry; drawingSet the set or 0.
 * Exit: the address, or 0. */
/* @implements 0x00663BBA ff7 GetPlainSetModel */
int GetPlainSetModel(int entryNumber, PlainSetModels *drawingSet)
{
    int found;

    found = 0;
    if (drawingSet && drawingSet->entries) {
        found = *(int *)((char *)drawingSet->entries + entryNumber * 8);
    }
    return found;
}

/* WHAT IT DOES: Gives the second address of an entry of a plain drawing set: its second model.
 * HOW: The same code as GetPlainSetSprite. Nothing calls it.
 * Entry: entryNumber the number of the entry; drawingSet the set or 0.
 * Exit: the address, or 0. */
/* @implements 0x00663BEA ff7 GetPlainSetSecondModel */
int GetPlainSetSecondModel(int entryNumber, PlainSetSecondModels *drawingSet)
{
    int found;

    found = 0;
    if (drawingSet && drawingSet->entries) {
        found = ((PlainSecondModelEntry *)drawingSet->entries)[entryNumber].secondModel;
    }
    return found;
}
