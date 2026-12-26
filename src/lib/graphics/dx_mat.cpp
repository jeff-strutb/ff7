#include "game.h"

/* WHAT IT DOES: Releases a material of Direct3D.
 * HOW: Calls its Release.
 * Entry: the material; it may be 0.
 * Exit: nothing. */
/* @implements 0x006796F0 ff7 ReleaseMaterial */
void ReleaseMaterial(int *material)
{
    if (material) {
        ((Com2_0 *)material)->m2();
    }
}

/* WHAT IT DOES: Releases a material of Direct3D and forgets it.
 * HOW: Releases it and writes 0 in its place.
 * Entry: the place that holds the material.
 * Exit: nothing. */
/* @implements 0x00679707 ff7 ReleaseMaterialAt */
void ReleaseMaterialAt(int *materialPlace)
{
    ReleaseMaterial((int *)*materialPlace);
    *materialPlace = 0;
}

/* WHAT IT DOES: Makes a material of Direct3D.
 * HOW: Asks the Direct3D object for one; an error is logged.
 * Entry: the graphics record.
 * Exit: the material, or 0. */
/* @implements 0x00679723 ff7 CreateDirect3dMaterial */
int CreateDirect3dMaterial(GraphicsState *state)
{
    int material;

    material = 0;
    CheckDirectXResult(((Com6_2 *)state->direct3d)->m6((int)&material, 0), "C:\\lib\\src\\graphics\\dx_mat.cpp", 36);
    return material;
}

/* WHAT IT DOES: Frees the description of a material. Nothing calls it.
 * HOW: Gives the memory back.
 * Entry: the description; it may be 0.
 * Exit: nothing. */
/* @implements 0x00679763 ff7 FreeMaterialData */
void FreeMaterialData(int materialData)
{
    if (materialData) {
        FreeMemory(materialData, "C:\\lib\\src\\graphics\\dx_mat.cpp", 49);
    }
}

/* WHAT IT DOES: Allocates an empty description of a material. Nothing calls it.
 * HOW: Takes 80 cleared bytes, stores this size at the start as Direct3D wants it, and asks for
 *      a ramp of one colour.
 * Entry: nothing.
 * Exit: the description, or 0 without memory. */
/* @implements 0x00679781 ff7 NewMaterialData */
MaterialData *NewMaterialData(void)
{
    MaterialData *materialData;

    materialData = (MaterialData *)AllocateClearedMemory(1, 80, "C:\\lib\\src\\graphics\\dx_mat.cpp", 57);
    if (materialData) {
        materialData->byteSize = 80;
        materialData->rampSize = 1;
    }
    return materialData;
}

/* WHAT IT DOES: Sets one of the four colours of a material.
 * HOW: The place is chosen first, then the four values are stored with red and blue exchanged.
 * Entry: the colour to set: 0 ambient, 1 diffuse, 2 specular, 3 emissive; the colour, blue
 *        first; the description of the material, which may be 0.
 * Exit: the colour is stored, red first. Another number than 0 to 3 changes nothing. */
/* @implements 0x006797BB ff7 SetMaterialColour */
void SetMaterialColour(int colourKind, BlueFirstColour *colour, TextureOrDeviceCaps *material)
{
    MaterialColour *target;

    if (material) {
        target = 0;
        switch ((u32)colourKind) {
        case 0:
            target = (MaterialColour *)((int)material + 20);
            break;
        case 1:
            target = (MaterialColour *)((int)material + 4);
            break;
        case 2:
            target = (MaterialColour *)((int)material + 36);
            break;
        case 3:
            target = (MaterialColour *)((int)material + 52);
        }
        if (target) {
            target->red = (double)colour->red;
            target->green = (double)colour->green;
            target->blue = colour->blue;
            target->alpha = (double)colour->alpha;
        }
    }
}

/* WHAT IT DOES: Frees a render state.
 * HOW: Gives the memory back.
 * Entry: the render state; it may be 0.
 * Exit: nothing. */
/* @implements 0x00679856 ff7 FreeRenderState */
void FreeRenderState(int renderState)
{
    if (renderState) {
        FreeMemory(renderState, "C:\\lib\\src\\graphics\\dx_mat.cpp", 107);
    }
}

/* WHAT IT DOES: Allocates a render state.
 * HOW: Takes 100 cleared bytes. All features count and will be sent to the device, the shading
 *      is smooth, and the factors for blending are set to those that show the drawing alone.
 *      The meaning of some other start values is not known.
 * Entry: nothing.
 * Exit: the render state, or 0 without memory. */
/* @implements 0x00679874 ff7 NewRenderState */
RenderStateForm *NewRenderState(void)
{
    RenderStateForm *renderState;

    renderState = (RenderStateForm *)AllocateClearedMemory(1, 100, "C:\\lib\\src\\graphics\\dx_mat.cpp", 115);
    if (renderState) {
        renderState->formValue0 = 1;
        renderState->formValue1 = 1;
        *(int *)((char *)renderState + 12) = -1;
        renderState->shadeMode = 2;
        *(int *)((char *)renderState + 40) = -1;
        renderState->sourceBlend = 2;
        renderState->targetBlend = 1;
        renderState->unreadSetting = 2;
        renderState->blendMode = 4;
    }
    return renderState;
}

/* WHAT IT DOES: Turns an angle from degrees into radians.
 * HOW: Multiplies by pi divided by 180.
 * Entry: the angle in degrees.
 * Exit: the angle in radians. */
/* @implements 0x006798F4 ff7 DegreesToRadians */
float DegreesToRadians(float degrees)
{
    float radians;

    radians = degrees * 0.017453292519944444;
    return radians;
}

/* WHAT IT DOES: Turns an angle from radians into degrees.
 * HOW: Multiplies by 180 divided by pi.
 * Entry: the angle in radians.
 * Exit: the angle in degrees. */
/* @implements 0x00679908 ff7 RadiansToDegrees */
float RadiansToDegrees(float radians)
{
    float degrees;

    degrees = radians * 57.29577951307855;
    return degrees;
}

/* WHAT IT DOES: Deletes a matrix that the device holds.
 * HOW: Asks the device to delete it; an error is logged. This exists only with the first
 *      Direct3D interface.
 * Entry: the handle of the matrix and the graphics record; both may be 0.
 * Exit: nothing. */
/* @implements 0x0067991C ff7 DeleteDeviceMatrix */
void DeleteDeviceMatrix(int matrixHandle, GraphicsState *state)
{
    if (matrixHandle && (state && state->d3dDevice)) {
        CheckDirectXResult(((Com18_1 *)state->d3dDevice)->m18(matrixHandle), "C:\\lib\\src\\graphics\\dx_mat.cpp", 163);
    }
}

/* WHAT IT DOES: Makes a matrix that the device holds.
 * HOW: Asks the device for one; an error is logged. This exists only with the first Direct3D
 *      interface.
 * Entry: the graphics record; it may be 0.
 * Exit: the handle of the matrix, or 0. */
/* @implements 0x00679968 ff7 CreateDeviceMatrix */
int CreateDeviceMatrix(GraphicsState *state)
{
    int matrixHandle;

    matrixHandle = 0;
    if (state && state->d3dDevice) {
        CheckDirectXResult(((Com15_1 *)state->d3dDevice)->m15((int)&matrixHandle), "C:\\lib\\src\\graphics\\dx_mat.cpp", 178);
    }
    return matrixHandle;
}

/* WHAT IT DOES: Copies a matrix into one that the device holds.
 * HOW: Asks the device to take it; an error is logged.
 * Entry: the matrix, the handle and the graphics record. Nothing happens when one of them is 0.
 * Exit: nothing. */
/* @implements 0x006799BB ff7 SetDeviceMatrix */
void SetDeviceMatrix(int matrix, int matrixHandle, GraphicsState *state)
{
    if (matrix && (matrixHandle && state)) {
        CheckDirectXResult(((Com16_2 *)state->d3dDevice)->m16(matrixHandle, matrix), "C:\\lib\\src\\graphics\\dx_mat.cpp", 203);
    }
}

/* WHAT IT DOES: Copies a matrix that the device holds back to memory. Nothing calls it.
 * HOW: Asks the device for it; an error is logged.
 * Entry: the place for the matrix, the handle and the graphics record. Nothing happens when one
 *        of them is 0.
 * Exit: nothing. */
/* @implements 0x00679A05 ff7 ReadDeviceMatrix */
void ReadDeviceMatrix(int matrix, int matrixHandle, MatrixDeviceOwner *state)
{
    if (matrix && (matrixHandle && state)) {
        CheckDirectXResult(((Com17_2 *)state->d3dDevice)->m17(matrixHandle, matrix), "C:\\lib\\src\\graphics\\dx_mat.cpp", 223);
    }
}

/* WHAT IT DOES: Frees a matrix.
 * HOW: Gives the memory back.
 * Entry: the matrix; it may be 0.
 * Exit: nothing. */
/* @implements 0x00679A4F ff7 FreeMatrix */
void FreeMatrix(int matrix)
{
    if (matrix) {
        FreeMemory(matrix, "C:\\lib\\src\\graphics\\dx_mat.cpp", 234);
    }
}

/* WHAT IT DOES: Allocates a matrix that changes nothing.
 * HOW: Takes 64 cleared bytes and sets the four numbers on the diagonal to 1.
 * Entry: nothing.
 * Exit: the matrix, or 0 without memory. */
/* @implements 0x00679A70 ff7 NewMatrix */
Matrix4 *NewMatrix(void)
{
    Matrix4 *matrix;

    matrix = (Matrix4 *)AllocateClearedMemory(1, 64, "C:\\lib\\src\\graphics\\dx_mat.cpp", 242);
    if (matrix) {
        matrix->m00 = 1.0f;
        matrix->m11 = 1.0f;
        matrix->m22 = 1.0f;
        matrix->m33 = 0x3f800000;
    }
    return matrix;
}

/* WHAT IT DOES: Multiplies the upper left 3 by 3 parts of two matrices. Nothing is known to
 *      reach it.
 * HOW: The first row is hand-written assembly in the original, with the additions in another
 *      order.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *        floats.
 * Exit: nine numbers of the result are written, the fourth row and column stay. */
/* @behaves 0x00679AC1 ff7 MultiplyRotationPlain */
void MultiplyRotationPlain(float (*left)[4], float (*right)[4], float (*result)[4])
{
    double first;
    double second;
    double third;
    int i;

    first = left[0][0] * right[0][0] + left[0][1] * right[1][0] + left[0][2] * right[2][0];
    second = left[0][0] * right[0][1] + (left[0][1] * right[1][1] + left[0][2] * right[2][1]);
    result[0][0] = (float)first;
    third = left[0][2] * right[2][2] + left[0][0] * right[0][2] + left[0][1] * right[1][2];
    result[0][1] = (float)second;
    result[0][2] = (float)third;
    for (i = 1; i < 3; i++) {
        result[i][0] = left[i][0] * right[0][0] + left[i][1] * right[1][0] + left[i][2] * right[2][0];
        result[i][1] = left[i][0] * right[0][1] + left[i][1] * right[1][1] + left[i][2] * right[2][1];
        result[i][2] = left[i][0] * right[0][2] + left[i][1] * right[1][2] + left[i][2] * right[2][2];
    }
}

/* WHAT IT DOES: Multiplies the upper left 3 by 3 part of a matrix by that of another one with
 *      its rows and columns exchanged.
 * HOW: Every number is the product of a row of the left matrix and a row of the right one.
 * Entry: the left matrix, the right matrix and the place for the product.
 * Exit: nine numbers of the product are written, the fourth row and column stay. */
/* @implements 0x00679C4F ff7 MultiplyByTransposedRotation */
void MultiplyByTransposedRotation(RowRotation *left, Matrix4 *right, Matrix4 *product)
{
    product->m00 = left->m00 * right->m00 + left->m01 * right->m01 + left->m02 * right->m02;
    product->m01 = left->m00 * right->m10 + left->m01 * right->m11 + left->m02 * right->m12;
    product->m02 = left->m00 * right->m20 + left->m01 * right->m21 + left->m02 * right->m22;
    product->m10 = left->m10 * right->m00 + left->m11 * right->m01 + left->m12 * right->m02;
    product->m11 = left->m10 * right->m10 + left->m11 * right->m11 + left->m12 * right->m12;
    product->m12 = left->m10 * right->m20 + left->m11 * right->m21 + left->m12 * right->m22;
    product->m20 = left->m20 * right->m00 + left->m21 * right->m01 + left->m22 * right->m02;
    product->m21 = left->m20 * right->m10 + left->m21 * right->m11 + left->m22 * right->m12;
    product->m22 = left->m20 * right->m20 + left->m21 * right->m21 + left->m22 * right->m22;
}

/* WHAT IT DOES: Multiplies two matrices that turn, scale and move. Nothing calls it.
 * HOW: The 3 by 3 parts are multiplied; the move of the left matrix goes through the right one,
 *      whose own move is added.
 * Entry: the left matrix, the right matrix and the place for the product.
 * Exit: the first three columns are written, the fourth stays. */
/* @implements 0x00679DEB ff7 MultiplyMoveMatrixPlain */
void MultiplyMoveMatrixPlain(MoveProductLeft *left, MoveProductRight *right, MoveProductResult *product)
{
    product->m00 = left->m00 * right->m00 + left->m01 * right->m10 + left->m02 * right->m20;
    product->m01 = left->m00 * right->m01 + left->m01 * right->m11 + left->m02 * right->m21;
    product->m02 = left->m00 * right->m02 + left->m01 * right->m12 + left->m02 * right->m22;
    product->m10 = left->m10 * right->m00 + left->m11 * right->m10 + left->m12 * right->m20;
    product->m11 = left->m10 * right->m01 + left->m11 * right->m11 + left->m12 * right->m21;
    product->m12 = left->m10 * right->m02 + left->m11 * right->m12 + left->m12 * right->m22;
    product->m20 = left->m20 * right->m00 + left->m21 * right->m10 + left->m22 * right->m20;
    product->m21 = left->m20 * right->m01 + left->m21 * right->m11 + left->m22 * right->m21;
    product->m22 = left->m20 * right->m02 + left->m21 * right->m12 + left->m22 * right->m22;
    product->m30 = left->m30 * right->m00 + left->m31 * right->m10 + left->m32 * right->m20 + right->m30;
    product->m31 = left->m30 * right->m01 + left->m31 * right->m11 + left->m32 * right->m21 + right->m31;
    product->m32 = left->m30 * right->m02 + left->m31 * right->m12 + left->m32 * right->m22 + right->m32;
}

/* WHAT IT DOES: Multiplies two matrices whose move stands in the fourth column. Nothing calls
 *      it.
 * HOW: The 3 by 3 parts are multiplied; the move of the right matrix goes through the left one,
 *      whose own move is added. The third number of the move is worked out from the fourth row
 *      of the left matrix where the third would be right.
 * Entry: the left matrix, the right matrix and the place for the product.
 * Exit: the first three rows are written, the fourth stays. */
/* @implements 0x0067A022 ff7 MultiplyColumnMoveMatrix */
void MultiplyColumnMoveMatrix(ColumnProductLeft *left, ColumnProductRight *right, ColumnProductResult *product)
{
    product->m00 = left->m00 * right->m00 + left->m01 * right->m10 + left->m02 * right->m20;
    product->m01 = left->m00 * right->m01 + left->m01 * right->m11 + left->m02 * right->m21;
    product->m02 = left->m00 * right->m02 + left->m01 * right->m12 + left->m02 * right->m22;
    product->m10 = left->m10 * right->m00 + left->m11 * right->m10 + left->m12 * right->m20;
    product->m11 = left->m10 * right->m01 + left->m11 * right->m11 + left->m12 * right->m21;
    product->m12 = left->m10 * right->m02 + left->m11 * right->m12 + left->m12 * right->m22;
    product->m20 = left->m20 * right->m00 + left->m21 * right->m10 + left->m22 * right->m20;
    product->m21 = left->m20 * right->m01 + left->m21 * right->m11 + left->m22 * right->m21;
    product->m22 = left->m20 * right->m02 + left->m21 * right->m12 + left->m22 * right->m22;
    product->m03 = left->m00 * right->m03 + left->m01 * right->m13 + left->m02 * right->m23 + left->m03;
    product->m13 = left->m10 * right->m03 + left->m11 * right->m13 + left->m12 * right->m23 + left->m13;
    product->m23 = left->m30 * right->m03 + left->m31 * right->m13 + left->m32 * right->m23 + left->m23;
}

/* WHAT IT DOES: Multiplies two whole matrices. Nothing calls it.
 * HOW: Every number is the product of a row of the left matrix and a column of the right one.
 * Entry: the left matrix, the right matrix and the place for the product.
 * Exit: all 16 numbers of the product are written. */
/* @implements 0x0067A259 ff7 MultiplyMatrixPlain */
void MultiplyMatrixPlain(WholeProductLeft *left, WholeProductRight *right, WholeProductResult *product)
{
    product->m00 = left->m00 * right->m00 + left->m01 * right->m10 + left->m02 * right->m20 + left->m03 * right->m30;
    product->m01 = left->m00 * right->m01 + left->m01 * right->m11 + left->m02 * right->m21 + left->m03 * right->m31;
    product->m02 = left->m00 * right->m02 + left->m01 * right->m12 + left->m02 * right->m22 + left->m03 * right->m32;
    product->m03 = left->m00 * right->m03 + left->m01 * right->m13 + left->m02 * right->m23 + left->m03 * right->m33;
    product->m10 = left->m10 * right->m00 + left->m11 * right->m10 + left->m12 * right->m20 + left->m13 * right->m30;
    product->m11 = left->m10 * right->m01 + left->m11 * right->m11 + left->m12 * right->m21 + left->m13 * right->m31;
    product->m12 = left->m10 * right->m02 + left->m11 * right->m12 + left->m12 * right->m22 + left->m13 * right->m32;
    product->m13 = left->m10 * right->m03 + left->m11 * right->m13 + left->m12 * right->m23 + left->m13 * right->m33;
    product->m20 = left->m20 * right->m00 + left->m21 * right->m10 + left->m22 * right->m20 + left->m23 * right->m30;
    product->m21 = left->m20 * right->m01 + left->m21 * right->m11 + left->m22 * right->m21 + left->m23 * right->m31;
    product->m22 = left->m20 * right->m02 + left->m21 * right->m12 + left->m22 * right->m22 + left->m23 * right->m32;
    product->m23 = left->m20 * right->m03 + left->m21 * right->m13 + left->m22 * right->m23 + left->m23 * right->m33;
    product->m30 = left->m30 * right->m00 + left->m31 * right->m10 + left->m32 * right->m20 + left->m33 * right->m30;
    product->m31 = left->m30 * right->m01 + left->m31 * right->m11 + left->m32 * right->m21 + left->m33 * right->m31;
    product->m32 = left->m30 * right->m02 + left->m31 * right->m12 + left->m32 * right->m22 + left->m33 * right->m32;
    product->m33 = left->m30 * right->m03 + left->m31 * right->m13 + left->m32 * right->m23 + left->m33 * right->m33;
}

/* WHAT IT DOES: Multiplies a matrix by another one and keeps the product in the first place.
 * HOW: Works on a copy of the matrix, which is the left one.
 * Entry: the right matrix, and the matrix that is changed.
 * Exit: nothing. */
/* @implements 0x0067A615 ff7 MultiplyMatrixInPlace */
void MultiplyMatrixInPlace(Matrix4 *right, Matrix4 *matrix)
{
    int oldMatrix[16];

    *(Block64 *)oldMatrix = *(Block64 *)matrix;
    MultiplyMatrix((int)oldMatrix, (int)right, (int)matrix);
}

/* WHAT IT DOES: Multiplies a matrix by another one with its rows and columns exchanged. Nothing
 *      calls it.
 * HOW: Every number is the product of a row of the left matrix and a row of the right one.
 * Entry: the left matrix, the right matrix and the place for the product.
 * Exit: all 16 numbers of the product are written. */
/* @implements 0x0067A644 ff7 MultiplyByTransposedMatrixPlain */
void MultiplyByTransposedMatrixPlain(TransposedProductLeft *left, TransposedProductRight *right, TransposedProductResult *product)
{
    product->m00 = left->m00 * right->m00 + left->m01 * right->m01 + left->m02 * right->m02 + left->m03 * right->m03;
    product->m01 = left->m00 * right->m10 + left->m01 * right->m11 + left->m02 * right->m12 + left->m03 * right->m13;
    product->m02 = left->m00 * right->m20 + left->m01 * right->m21 + left->m02 * right->m22 + left->m03 * right->m23;
    product->m03 = left->m00 * right->m30 + left->m01 * right->m31 + left->m02 * right->m32 + left->m03 * right->m33;
    product->m10 = left->m10 * right->m00 + left->m11 * right->m01 + left->m12 * right->m02 + left->m13 * right->m03;
    product->m11 = left->m10 * right->m10 + left->m11 * right->m11 + left->m12 * right->m12 + left->m13 * right->m13;
    product->m12 = left->m10 * right->m20 + left->m11 * right->m21 + left->m12 * right->m22 + left->m13 * right->m23;
    product->m13 = left->m10 * right->m30 + left->m11 * right->m31 + left->m12 * right->m32 + left->m13 * right->m33;
    product->m20 = left->m20 * right->m00 + left->m21 * right->m01 + left->m22 * right->m02 + left->m23 * right->m03;
    product->m21 = left->m20 * right->m10 + left->m21 * right->m11 + left->m22 * right->m12 + left->m23 * right->m13;
    product->m22 = left->m20 * right->m20 + left->m21 * right->m21 + left->m22 * right->m22 + left->m23 * right->m23;
    product->m23 = left->m20 * right->m30 + left->m21 * right->m31 + left->m22 * right->m32 + left->m23 * right->m33;
    product->m30 = left->m30 * right->m00 + left->m31 * right->m01 + left->m32 * right->m02 + left->m33 * right->m03;
    product->m31 = left->m30 * right->m10 + left->m31 * right->m11 + left->m32 * right->m12 + left->m33 * right->m13;
    product->m32 = left->m30 * right->m20 + left->m31 * right->m21 + left->m32 * right->m22 + left->m33 * right->m23;
    product->m33 = left->m30 * right->m30 + left->m31 * right->m31 + left->m32 * right->m32 + left->m33 * right->m33;
}

/* WHAT IT DOES: Turns a vector by the 3 by 3 part of a matrix. Nothing calls it.
 * HOW: The vector stands as a row to the left of the matrix.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067AA00 ff7 RotateVectorPlain */
void RotateVectorPlain(VectorRotation *matrix, FloatVector *vector, FloatVector *result)
{
    result->x = matrix->m00 * vector->x + matrix->m10 * vector->y + matrix->m20 * vector->z;
    result->y = matrix->m01 * vector->x + matrix->m11 * vector->y + matrix->m21 * vector->z;
    result->z = matrix->m02 * vector->x + matrix->m12 * vector->y + matrix->m22 * vector->z;
}

/* WHAT IT DOES: Sends a point through a matrix and keeps the fourth number. Nothing calls it.
 * HOW: The point stands as a row to the left of the matrix, with 1 as its fourth number.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067AA8A ff7 TransformPointToClipPlain */
void TransformPointToClipPlain(ClipTransform *matrix, FloatVector *vector, ClipResult *result)
{
    result->x = matrix->m00 * vector->x + matrix->m10 * vector->y + matrix->m20 * vector->z + matrix->m30;
    result->y = matrix->m01 * vector->x + matrix->m11 * vector->y + matrix->m21 * vector->z + matrix->m31;
    result->z = matrix->m02 * vector->x + matrix->m12 * vector->y + matrix->m22 * vector->z + matrix->m32;
    result->w = matrix->m03 * vector->x + matrix->m13 * vector->y + matrix->m23 * vector->z + matrix->m33;
}

/* WHAT IT DOES: Sends a point through a matrix. Nothing calls it.
 * HOW: The point stands as a row to the left of the matrix; the fourth number is not worked
 *      out.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067AB59 ff7 TransformPointPlain */
void TransformPointPlain(PointTransform *matrix, FloatVector *vector, FloatVector *result)
{
    result->x = matrix->m00 * vector->x + matrix->m10 * vector->y + matrix->m20 * vector->z + matrix->m30;
    result->y = matrix->m01 * vector->x + matrix->m11 * vector->y + matrix->m21 * vector->z + matrix->m31;
    result->z = matrix->m02 * vector->x + matrix->m12 * vector->y + matrix->m22 * vector->z + matrix->m32;
}

/* WHAT IT DOES: Sends a vector of four numbers through a matrix that expects columns.
 * HOW: The vector stands as a column to the right of the matrix. Only the test in
 *      TryProjectionMatrices calls it.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067ABF5 ff7 TransformFourByColumns */
void TransformFourByColumns(Matrix4 *matrix, ColumnVector4 *vector, DividedVector4 *result)
{
    result->x = matrix->m00 * vector->x + matrix->m01 * vector->y + matrix->m02 * vector->z + *(float *)&matrix->m03 * vector->w;
    result->y = matrix->m10 * vector->x + matrix->m11 * vector->y + matrix->m12 * vector->z + *(float *)&matrix->m13 * vector->w;
    result->z = matrix->m20 * vector->x + matrix->m21 * vector->y + matrix->m22 * vector->z + *(float *)&matrix->m23 * vector->w;
    result->w = matrix->m30 * vector->x + matrix->m31 * vector->y + matrix->m32 * vector->z + *(float *)&matrix->m33 * vector->w;
}

/* WHAT IT DOES: Works out the depth of a point after a matrix. Nothing calls it.
 * HOW: Only the third number of the product is worked out.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067ACE4 ff7 TransformPointDepthPlain */
void TransformPointDepthPlain(DepthTransform *matrix, FloatVector *vector, DepthResult *result)
{
    result->z = matrix->m02 * vector->x + matrix->m12 * vector->y + matrix->m22 * vector->z + matrix->m32;
}

/* WHAT IT DOES: Turns a vector by the 3 by 3 part of a matrix that expects columns. Nothing
 *      calls it.
 * HOW: The vector stands as a column to the right of the matrix.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067AD1C ff7 RotateVectorByColumns */
void RotateVectorByColumns(ColumnVectorRotation *matrix, FloatVector *vector, FloatVector *result)
{
    result->x = matrix->m00 * vector->x + matrix->m01 * vector->y + matrix->m02 * vector->z;
    result->y = matrix->m10 * vector->x + matrix->m11 * vector->y + matrix->m12 * vector->z;
    result->z = matrix->m20 * vector->x + matrix->m21 * vector->y + matrix->m22 * vector->z;
}

/* WHAT IT DOES: Sends a point through a matrix that expects columns and keeps the fourth
 *      number.
 * HOW: The point stands as a column to the right of the matrix, with 1 as its fourth number.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067ADA6 ff7 TransformPointByColumns */
void TransformPointByColumns(Matrix4 *matrix, FloatVector *vector, TransformedPoint *result)
{
    result->x = matrix->m00 * vector->x + matrix->m01 * vector->y + matrix->m02 * vector->z + *(float *)&matrix->m03;
    result->y = matrix->m10 * vector->x + matrix->m11 * vector->y + matrix->m12 * vector->z + *(float *)&matrix->m13;
    result->z = matrix->m20 * vector->x + matrix->m21 * vector->y + matrix->m22 * vector->z + *(float *)&matrix->m23;
    result->w = matrix->m30 * vector->x + matrix->m31 * vector->y + matrix->m32 * vector->z + *(float *)&matrix->m33;
}

/* WHAT IT DOES: Sends a point through a matrix that expects columns. Nothing calls it.
 * HOW: The point stands as a column to the right of the matrix; the fourth number is not worked
 *      out.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067AE75 ff7 TransformPointByColumnsNoW */
void TransformPointByColumnsNoW(ColumnPointTransform *matrix, FloatVector *vector, FloatVector *result)
{
    result->x = matrix->m00 * vector->x + matrix->m01 * vector->y + matrix->m02 * vector->z + matrix->m03;
    result->y = matrix->m10 * vector->x + matrix->m11 * vector->y + matrix->m12 * vector->z + matrix->m13;
    result->z = matrix->m20 * vector->x + matrix->m21 * vector->y + matrix->m22 * vector->z + matrix->m23;
}

/* WHAT IT DOES: Sends a vector of four numbers through a matrix. Nothing calls it.
 * HOW: The vector stands as a row to the left of the matrix.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067AF11 ff7 TransformFourByRows */
void TransformFourByRows(RowVectorTransform *matrix, RowVector4 *vector, RowResult4 *result)
{
    result->x = matrix->m00 * vector->x + matrix->m10 * vector->y + matrix->m20 * vector->z + matrix->m30 * vector->w;
    result->y = matrix->m01 * vector->x + matrix->m11 * vector->y + matrix->m21 * vector->z + matrix->m31 * vector->w;
    result->z = matrix->m02 * vector->x + matrix->m12 * vector->y + matrix->m22 * vector->z + matrix->m32 * vector->w;
    result->w = matrix->m03 * vector->x + matrix->m13 * vector->y + matrix->m23 * vector->z + matrix->m33 * vector->w;
}

/* WHAT IT DOES: Works out the depth of a point after a matrix. Nothing calls it.
 * HOW: Only the third number of the product is worked out.
 * Entry: the matrix, the vector and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067B000 ff7 TransformPointDepthTwin */
void TransformPointDepthTwin(SecondDepthTransform *matrix, FloatVector *vector, SecondDepthResult *result)
{
    result->z = matrix->m02 * vector->x + matrix->m12 * vector->y + matrix->m22 * vector->z + matrix->m32;
}

/* WHAT IT DOES: Divides a vector of four numbers by its fourth one.
 * HOW: Multiplies the first three by 1 divided by the fourth, which becomes 1. Only the test in
 *      TryProjectionMatrices calls it.
 * Entry: the vector.
 * Exit: the vector is changed; one whose fourth number is not above 0 stays. */
/* @implements 0x0067B038 ff7 DivideVectorByW */
void DivideVectorByW(DividedVector4 *vector)
{
    float inverse;

    if (vector->w > 0.0f) {
        inverse = 1.0f / vector->w;
        vector->x *= inverse;
        vector->y *= inverse;
        vector->z *= inverse;
        vector->w = 1.0f;
    }
}

/* WHAT IT DOES: Turns a point after the matrix into a place on the screen.
 * HOW: Divides x, y and z by the fourth number. The inverse is stored as 1, not as the number
 *      that was worked out.
 * Entry: the point after the matrix, with its fourth number, and the place for the result.
 * Exit: nothing is written when the fourth number is not above 0. */
/* @implements 0x0067B097 ff7 ProjectPoint */
void ProjectPoint(ClipPoint *clipPoint, ScreenPoint *screenPoint)
{
    float inverse;

    if (clipPoint->w > 0.0f) {
        inverse = 1.0f / clipPoint->w;
        screenPoint->screenX = clipPoint->x * inverse;
        screenPoint->screenY = clipPoint->y * inverse;
        *(float *)&screenPoint->screenZ = clipPoint->z * inverse;
        screenPoint->inverseW = 0x3f800000;
    }
}

/* WHAT IT DOES: Turns a point after the matrix into a place on the screen and keeps the inverse
 *      of its fourth number.
 * HOW: Divides x, y and z by the fourth number.
 * Entry: the point after the matrix, with its fourth number, and the place for the result.
 * Exit: nothing is written when the fourth number is not above 0. */
/* @implements 0x0067B0F6 ff7 ProjectPointWithInverse */
void ProjectPointWithInverse(ClipPoint *clipPoint, ProjectedCorner *screenPoint)
{
    float inverse;

    if (clipPoint->w > 0.0f) {
        inverse = 1.0f / clipPoint->w;
        screenPoint->screenX = clipPoint->x * inverse;
        screenPoint->screenY = clipPoint->y * inverse;
        screenPoint->depth = clipPoint->z * inverse;
        screenPoint->inverseW = *(int *)&inverse;
    }
}

/* WHAT IT DOES: Turns a point after the matrix into a place on the screen and keeps its fourth
 *      number and the inverse of it.
 * HOW: Divides x, y and z by the fourth number.
 * Entry: the point after the matrix, with its fourth number, and the place for the result.
 * Exit: only the fourth number is written when it is not above 0. */
/* @implements 0x0067B154 ff7 ProjectPointKeepW */
void ProjectPointKeepW(ClipPoint *clipPoint, SoftScreenVertex *vertex)
{
    float inverse;

    if (clipPoint->w > 0.0f) {
        inverse = 1.0f / clipPoint->w;
        vertex->screenX = clipPoint->x * inverse;
        vertex->screenY = clipPoint->y * inverse;
        vertex->depth = clipPoint->z * inverse;
        vertex->clipW = *(int *)((char *)clipPoint + 12);
        vertex->inverseW = *(int *)&inverse;
    } else {
        vertex->clipW = *(int *)((char *)clipPoint + 12);
    }
}

/* WHAT IT DOES: Makes a matrix that changes nothing. Nothing calls it.
 * HOW: Writes all 16 numbers, 1 on the diagonal and 0 elsewhere.
 * Entry: the matrix.
 * Exit: nothing. */
/* @implements 0x0067B1CC ff7 MakeIdentityMatrixPlain */
void MakeIdentityMatrixPlain(IdentityMatrix *matrix)
{
    matrix->m00 = 0x3f800000;
    matrix->m01 = 0;
    matrix->m02 = 0;
    matrix->m03 = 0;
    matrix->m10 = 0;
    matrix->m11 = 0x3f800000;
    matrix->m12 = 0;
    matrix->m13 = 0;
    matrix->m20 = 0;
    matrix->m21 = 0;
    matrix->m22 = 0x3f800000;
    matrix->m23 = 0;
    matrix->m30 = 0;
    matrix->m31 = 0;
    matrix->m32 = 0;
    matrix->m33 = 0x3f800000;
}

/* WHAT IT DOES: Takes turn and scale out of a matrix. Nothing calls it.
 * HOW: Writes 1 on the diagonal of the 3 by 3 part and 0 beside it.
 * Entry: the matrix.
 * Exit: the fourth row and column stay. */
/* @implements 0x0067B270 ff7 ClearMatrixRotation */
void ClearMatrixRotation(UnturnedMatrix *matrix)
{
    matrix->m00 = 0x3f800000;
    matrix->m01 = 0;
    matrix->m02 = 0;
    matrix->m10 = 0;
    matrix->m11 = 0x3f800000;
    matrix->m12 = 0;
    matrix->m20 = 0;
    matrix->m21 = 0;
    matrix->m22 = 0x3f800000;
}

/* WHAT IT DOES: Takes the move out of a matrix.
 * HOW: Writes 0, 0, 0 and 1 in the fourth row.
 * Entry: the matrix.
 * Exit: nothing. */
/* @implements 0x0067B2CE ff7 ClearMatrixMove */
void ClearMatrixMove(Matrix4 *matrix)
{
    *(int *)&matrix->m30 = 0;
    *(int *)&matrix->m31 = 0;
    *(int *)&matrix->m32 = 0;
    matrix->m33 = 0x3f800000;
}

/* WHAT IT DOES: Sets the last column of a matrix to that of a matrix without perspective.
 * HOW: Writes 0, 0, 0 and 1.
 * Entry: the matrix.
 * Exit: nothing. */
/* @implements 0x0067B2FB ff7 ClearMatrixLastColumn */
void ClearMatrixLastColumn(Matrix4 *matrix)
{
    matrix->m03 = 0;
    matrix->m13 = 0;
    matrix->m23 = 0;
    matrix->m33 = 0x3f800000;
}

/* WHAT IT DOES: Keeps only the 3 by 3 part of a matrix. Nothing calls it.
 * HOW: Writes 0 in the rest of the fourth row and column and 1 in the corner.
 * Entry: the matrix.
 * Exit: nothing. */
/* @implements 0x0067B328 ff7 KeepMatrixRotationPlain */
void KeepMatrixRotationPlain(RotationOnlyMatrix *matrix)
{
    matrix->m03 = 0;
    matrix->m13 = 0;
    matrix->m23 = 0;
    matrix->m33 = 0x3f800000;
    matrix->m30 = 0;
    matrix->m31 = 0;
    matrix->m32 = 0;
}

/* WHAT IT DOES: Makes a matrix that scales the same in all directions.
 * HOW: Makes a matrix that changes nothing and stores the factor three times on the diagonal.
 * Entry: the factor as the bits of a float, and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B373 ff7 MakeUniformScaleMatrix */
void MakeUniformScaleMatrix(int scale, Matrix4 *matrix)
{
    MakeIdentityMatrix(matrix);
    *(int *)matrix = scale;
    *(int *)((char *)matrix + 20) = scale;
    *(int *)((char *)matrix + 40) = scale;
}

/* WHAT IT DOES: Makes a matrix that scales by three factors.
 * HOW: Makes a matrix that changes nothing and stores the factors on the diagonal.
 * Entry: the factors for x, y and z, and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B39E ff7 MakeScaleMatrix */
void MakeScaleMatrix(DrawVertex *scales, Matrix4 *matrix)
{
    MakeIdentityMatrix(matrix);
    *(int *)matrix = *(int *)&scales->positionX;
    *(int *)((char *)matrix + 20) = *(int *)&scales->positionY;
    *(int *)((char *)matrix + 40) = *(int *)&scales->positionZ;
}

/* WHAT IT DOES: Sets the move of a matrix.
 * HOW: Stores the vector in the fourth row.
 * Entry: the move and the matrix.
 * Exit: the rest of the matrix stays. */
/* @implements 0x0067B3D1 ff7 SetMatrixMove */
void SetMatrixMove(MoveVector *move, Matrix4 *matrix)
{
    *(int *)((char *)matrix + 48) = move->x;
    *(int *)((char *)matrix + 52) = move->y;
    *(int *)((char *)matrix + 56) = move->z;
}

/* WHAT IT DOES: Sets the move of a matrix. Nothing calls it.
 * HOW: Stores the vector in the fourth row, as SetMatrixMove does.
 * Entry: the move and the matrix.
 * Exit: the rest of the matrix stays. */
/* @implements 0x0067B3F9 ff7 SetMatrixMovePlain */
void SetMatrixMovePlain(SetMove *move, MovedMatrix *matrix)
{
    matrix->m30 = move->x;
    matrix->m31 = move->y;
    matrix->m32 = move->z;
}

/* WHAT IT DOES: Makes a matrix that moves.
 * HOW: Makes a matrix that changes nothing and stores the move in the fourth row.
 * Entry: the move and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B421 ff7 MakeMoveMatrix */
void MakeMoveMatrix(MoveVector *move, Matrix4 *matrix)
{
    MakeIdentityMatrix(matrix);
    SetMatrixMove(move, matrix);
}

/* WHAT IT DOES: Sets the move of a matrix that expects columns.
 * HOW: Stores the vector in the fourth column.
 * Entry: the move and the matrix.
 * Exit: the rest of the matrix stays. */
/* @implements 0x0067B442 ff7 SetMatrixColumnMove */
void SetMatrixColumnMove(ColumnMove *move, Matrix4 *matrix)
{
    matrix->m03 = move->x;
    matrix->m13 = move->y;
    *(int *)((char *)matrix + 44) = move->z;
}

/* WHAT IT DOES: Sets the move of a matrix that expects columns. Nothing calls it.
 * HOW: Stores the vector in the fourth column, as SetMatrixColumnMove does.
 * Entry: the move and the matrix.
 * Exit: the rest of the matrix stays. */
/* @implements 0x0067B46A ff7 SetMatrixColumnMovePlain */
void SetMatrixColumnMovePlain(SetColumnMove *move, ColumnMovedMatrix *matrix)
{
    matrix->m03 = move->x;
    matrix->m13 = move->y;
    matrix->m23 = move->z;
}

/* WHAT IT DOES: Makes a matrix that moves, for vectors that stand as columns.
 * HOW: Makes a matrix that changes nothing and stores the move in the fourth column.
 * Entry: the move and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B492 ff7 MakeColumnMoveMatrix */
void MakeColumnMoveMatrix(ColumnMove *move, Matrix4 *matrix)
{
    MakeIdentityMatrix(matrix);
    SetMatrixColumnMove(move, matrix);
}

/* WHAT IT DOES: Makes a matrix that turns about the x axis.
 * HOW: Makes a matrix that changes nothing and stores cosine and sine of the angle in the two
 *      rows of the other axes.
 * Entry: the angle in degrees and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B4B3 ff7 MakeRotationMatrixX */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeRotationMatrixX(float degrees, Matrix4 *matrix)
{
    float sinAngle;
    float radians;
    float ownCosine;

    MakeIdentityMatrix(matrix);
    radians = ((float (*)(int))DegreesToRadians)(*(int *)&degrees);
    ownCosine = cos(radians);
    sinAngle = sin(radians);
    matrix->m11 = ownCosine;
    matrix->m12 = sinAngle;
    matrix->m21 = -sinAngle;
    matrix->m22 = ownCosine;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a matrix that turns about the y axis.
 * HOW: Makes a matrix that changes nothing and stores cosine and sine of the angle in the two
 *      rows of the other axes.
 * Entry: the angle in degrees and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B511 ff7 MakeRotationMatrixY */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeRotationMatrixY(float degrees, Matrix4 *matrix)
{
    float sinAngle;
    float radians;
    float ownCosine;

    MakeIdentityMatrix(matrix);
    radians = ((float (*)(int))DegreesToRadians)(*(int *)&degrees);
    ownCosine = cos(radians);
    sinAngle = sin(radians);
    matrix->m00 = ownCosine;
    matrix->m02 = -sinAngle;
    matrix->m20 = sinAngle;
    matrix->m22 = ownCosine;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a matrix that turns about the z axis.
 * HOW: Makes a matrix that changes nothing and stores cosine and sine of the angle in the two
 *      rows of the other axes.
 * Entry: the angle in degrees and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B56E ff7 MakeRotationMatrixZ */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeRotationMatrixZ(float degrees, Matrix4 *matrix)
{
    float sinAngle;
    float radians;
    float ownCosine;

    MakeIdentityMatrix(matrix);
    radians = ((float (*)(int))DegreesToRadians)(*(int *)&degrees);
    ownCosine = cos(radians);
    sinAngle = sin(radians);
    matrix->m00 = ownCosine;
    matrix->m01 = sinAngle;
    matrix->m10 = -sinAngle;
    matrix->m11 = ownCosine;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a matrix that turns about the x axis, for vectors that stand as columns.
 * HOW: As MakeRotationMatrixX, with rows and columns exchanged.
 * Entry: the angle in degrees and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B5CB ff7 MakeColumnRotationMatrixX */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeColumnRotationMatrixX(float degrees, Matrix4 *matrix)
{
    float sinAngle;
    float radians;
    float ownCosine;

    MakeIdentityMatrix(matrix);
    radians = ((float (*)(int))DegreesToRadians)(*(int *)&degrees);
    ownCosine = cos(radians);
    sinAngle = sin(radians);
    matrix->m11 = ownCosine;
    matrix->m12 = -sinAngle;
    matrix->m21 = sinAngle;
    matrix->m22 = ownCosine;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a matrix that turns about the y axis, for vectors that stand as columns.
 * HOW: As MakeRotationMatrixY, with rows and columns exchanged.
 * Entry: the angle in degrees and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B629 ff7 MakeColumnRotationMatrixY */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeColumnRotationMatrixY(float degrees, Matrix4 *matrix)
{
    float sinAngle;
    float radians;
    float ownCosine;

    MakeIdentityMatrix(matrix);
    radians = ((float (*)(int))DegreesToRadians)(*(int *)&degrees);
    ownCosine = cos(radians);
    sinAngle = sin(radians);
    matrix->m00 = ownCosine;
    matrix->m02 = sinAngle;
    matrix->m20 = -sinAngle;
    matrix->m22 = ownCosine;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a matrix that turns about the z axis, for vectors that stand as columns.
 * HOW: As MakeRotationMatrixZ, with rows and columns exchanged.
 * Entry: the angle in degrees and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B686 ff7 MakeColumnRotationMatrixZ */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeColumnRotationMatrixZ(float degrees, Matrix4 *matrix)
{
    float sinAngle;
    float radians;
    float ownCosine;

    MakeIdentityMatrix(matrix);
    radians = ((float (*)(int))DegreesToRadians)(*(int *)&degrees);
    ownCosine = cos(radians);
    sinAngle = sin(radians);
    matrix->m00 = ownCosine;
    matrix->m01 = -sinAngle;
    matrix->m10 = sinAngle;
    matrix->m11 = ownCosine;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Adds a move after a matrix and stores the result in another place. Nothing
 *      calls it.
 * HOW: Multiplies the matrix by one that moves.
 * Entry: the move, the matrix and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067B6E3 ff7 MoveMatrixInto */
void MoveMatrixInto(MoveVector *move, int matrix, int result)
{
    int moveMatrix[16];

    MakeMoveMatrix(move, (Matrix4 *)moveMatrix);
    MultiplyMatrix(matrix, (int)moveMatrix, result);
}

/* WHAT IT DOES: Adds a vector to the move of a matrix. Nothing calls it.
 * HOW: Adds the three numbers to the fourth row.
 * Entry: the vector and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B711 ff7 AddMatrixMove */
void AddMatrixMove(FloatVector *offset, ShiftedMatrix *matrix)
{
    matrix->m30 += offset->x;
    matrix->m31 += offset->y;
    matrix->m32 += offset->z;
}

/* WHAT IT DOES: Adds a move after a matrix that expects columns and stores the result in
 *      another place. Nothing calls it.
 * HOW: Multiplies one that moves by the matrix.
 * Entry: the move, the matrix and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067B74B ff7 MoveColumnMatrixInto */
void MoveColumnMatrixInto(ColumnMove *move, int matrix, int result)
{
    int moveMatrix[16];

    MakeColumnMoveMatrix(move, (Matrix4 *)moveMatrix);
    MultiplyMatrix((int)moveMatrix, matrix, result);
}

/* WHAT IT DOES: Adds a vector to the move of a matrix that expects columns. Nothing calls it.
 * HOW: Adds the three numbers to the fourth column.
 * Entry: the vector and the matrix.
 * Exit: nothing. */
/* @implements 0x0067B779 ff7 AddMatrixColumnMove */
void AddMatrixColumnMove(FloatVector *offset, ColumnShiftedMatrix *matrix)
{
    matrix->m03 += offset->x;
    matrix->m13 += offset->y;
    matrix->m23 += offset->z;
}

/* WHAT IT DOES: Adds a turn about one axis after a matrix and stores the result in another
 *      place.
 * HOW: Makes the matrix of the turn and multiplies the given matrix by it.
 * Entry: the axis, 0 x, 1 y, 2 z; the angle in degrees as the bits of a float; the matrix; the
 *        place for the result.
 * Exit: the result is written. Another axis than 0 to 2 leaves the matrix of the turn unset. */
/* @implements 0x0067B7B3 ff7 RotateMatrixInto */
void RotateMatrixInto(int axis, int degrees, int matrix, int result)
{
    int rotation[16];

    switch (axis) {
    case 0:
        ((int (*)(int, int))MakeRotationMatrixX)(degrees, (int)rotation);
        break;
    case 1:
        ((int (*)(int, int))MakeRotationMatrixY)(degrees, (int)rotation);
        break;
    case 2:
        ((int (*)(int, int))MakeRotationMatrixZ)(degrees, (int)rotation);
    }
    MultiplyMatrix(matrix, (int)rotation, result);
}

/* WHAT IT DOES: Adds a turn about one axis after a matrix.
 * HOW: Works on a copy of the matrix.
 * Entry: the axis, 0 x, 1 y, 2 z; the angle in degrees as the bits of a float; the matrix,
 *        which is changed.
 * Exit: nothing. */
/* @implements 0x0067B81F ff7 RotateMatrixOnAxis */
void RotateMatrixOnAxis(int axis, int degrees, Matrix4 *matrix)
{
    int oldMatrix[16];

    *(Block64 *)oldMatrix = *(Block64 *)matrix;
    RotateMatrixInto(axis, degrees, (int)oldMatrix, (int)matrix);
}

/* WHAT IT DOES: Adds a turn about one axis after a matrix that expects columns and stores the
 *      result in another place.
 * HOW: Makes the matrix of the turn and multiplies it by the given matrix.
 * Entry: the axis, 0 x, 1 y, 2 z; the angle in degrees as the bits of a float; the matrix; the
 *        place for the result.
 * Exit: the result is written. Another axis than 0 to 2 leaves the matrix of the turn unset. */
/* @implements 0x0067B852 ff7 RotateColumnMatrixInto */
void RotateColumnMatrixInto(int axis, int degrees, int matrix, int result)
{
    int rotation[16];

    switch (axis) {
    case 0:
        ((int (*)(int, int))MakeColumnRotationMatrixX)(degrees, (int)rotation);
        break;
    case 1:
        ((int (*)(int, int))MakeColumnRotationMatrixY)(degrees, (int)rotation);
        break;
    case 2:
        ((int (*)(int, int))MakeColumnRotationMatrixZ)(degrees, (int)rotation);
    }
    MultiplyMatrix((int)rotation, matrix, result);
}

/* WHAT IT DOES: Adds a turn about one axis after a matrix that expects columns. Nothing calls
 *      it.
 * HOW: Works on a copy of the matrix.
 * Entry: the axis, 0 x, 1 y, 2 z; the angle in degrees as the bits of a float; the matrix,
 *        which is changed.
 * Exit: nothing. */
/* @implements 0x0067B8BE ff7 RotateColumnMatrixOnAxis */
void RotateColumnMatrixOnAxis(int axis, int degrees, int matrix)
{
    int oldMatrix[16];

    *(Block64 *)oldMatrix = *(Block64 *)matrix;
    RotateColumnMatrixInto(axis, degrees, (int)oldMatrix, matrix);
}

/* WHAT IT DOES: Exchanges rows and columns of the 3 by 3 part of a matrix.
 * HOW: Copies the nine numbers one by one. For a matrix that only turns this is the turn back.
 * Entry: the matrix and another place for the result.
 * Exit: the fourth row and column of the result stay. */
/* @implements 0x0067B8F1 ff7 TransposeRotation */
void TransposeRotation(Matrix4 *matrix, Matrix4 *result)
{
    *(int *)&result->m00 = *(int *)&matrix->m00;
    *(int *)&result->m01 = *(int *)&matrix->m10;
    *(int *)&result->m02 = *(int *)&matrix->m20;
    *(int *)&result->m10 = *(int *)&matrix->m01;
    *(int *)&result->m11 = *(int *)&matrix->m11;
    *(int *)&result->m12 = *(int *)&matrix->m21;
    *(int *)&result->m20 = *(int *)&matrix->m02;
    *(int *)&result->m21 = *(int *)&matrix->m12;
    *(int *)&result->m22 = *(int *)&matrix->m22;
}

/* WHAT IT DOES: Exchanges rows and columns of a matrix.
 * HOW: Copies the 16 numbers one by one.
 * Entry: the matrix and another place for the result.
 * Exit: nothing. */
/* @implements 0x0067B960 ff7 TransposeMatrix */
void TransposeMatrix(Matrix4 *matrix, Matrix4 *result)
{
    *(int *)result = *(int *)&matrix->m00;
    *(int *)((char *)result + 4) = *(int *)&matrix->m10;
    *(int *)((char *)result + 8) = *(int *)&matrix->m20;
    *(int *)((char *)result + 12) = *(int *)&matrix->m30;
    *(int *)((char *)result + 16) = *(int *)&matrix->m01;
    *(int *)((char *)result + 20) = *(int *)&matrix->m11;
    *(int *)((char *)result + 24) = *(int *)&matrix->m21;
    *(int *)((char *)result + 28) = *(int *)&matrix->m31;
    *(int *)((char *)result + 32) = *(int *)&matrix->m02;
    *(int *)((char *)result + 36) = *(int *)&matrix->m12;
    *(int *)((char *)result + 40) = *(int *)&matrix->m22;
    *(int *)((char *)result + 44) = *(int *)&matrix->m32;
    *(int *)((char *)result + 48) = matrix->m03;
    *(int *)((char *)result + 52) = matrix->m13;
    *(int *)((char *)result + 56) = matrix->m23;
    *(int *)((char *)result + 60) = matrix->m33;
}

/* WHAT IT DOES: Exchanges rows and columns of a matrix in its own place.
 * HOW: Works on a copy.
 * Entry: the matrix.
 * Exit: nothing. */
/* @implements 0x0067BA23 ff7 TransposeMatrixInPlace */
void TransposeMatrixInPlace(Matrix4 *matrix)
{
    int oldMatrix[16];

    *(Block64 *)oldMatrix = *(Block64 *)matrix;
    TransposeMatrix((Matrix4 *)oldMatrix, matrix);
}

/* WHAT IT DOES: Makes the matrix that turns the space in front of the camera into the picture.
 * HOW: One matrix holds the scale of the sides and moves the centre of the picture, the other
 *      one the depth and the perspective; the result is their product. The view angle counts
 *      for the height. When the graphics record has a height for the projection the sides are
 *      scaled by 0.75 whatever the shape of the view is, and the vertical centre is corrected
 *      for that.
 * Entry: the height of the view divided by its width; the view angle in degrees as the bits of
 *        a float; the near and the far plane; the centre of the picture as an offset in pixels;
 *        width and height of the view; the place for the matrix.
 * Exit: the matrix is written when the near plane is above 0 and before the far plane;
 *        otherwise nothing. */
/* @implements 0x0067BA4E ff7 MakeProjectionMatrix */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeProjectionMatrix(float aspect, int viewAngle, float nearPlane, float farPlane, float centreX, float centreY, float viewWidth, float viewHeight, int result)
{
    float ownVerticalScale;
    float halfHeight;
    Matrix4 *curPerspective;
    float viewRadiansHeld;
    int screenSpace[16];
    int perspectiveSpace[16];
    GraphicsState *state;
    Matrix4 *screenScale;

    state = GetGraphicsState();
    screenScale = (Matrix4 *)screenSpace;
    curPerspective = (Matrix4 *)perspectiveSpace;
    MakeIdentityMatrix(screenScale);
    MakeIdentityMatrix(curPerspective);
    if (result && (screenScale && (curPerspective && (nearPlane > 0.0f && nearPlane < farPlane)))) {
        if (state->projectionHeight) {
            screenScale->m00 = 0.75f;
        } else {
            screenScale->m00 = aspect;
        }
        screenScale->m11 = -1.0f;
        screenScale->m22 = 1.0f;
        if (viewWidth > 0.0f && viewHeight > 0.0f) {
            if (state->projectionHeight) {
                ownVerticalScale = aspect / 0.75f * 2.0f;
            } else {
                ownVerticalScale = 2.0f;
            }
            screenScale->m30 = centreX * 2.0f / viewWidth;
            screenScale->m31 = -(centreY * ownVerticalScale) / viewHeight;
        }
        viewRadiansHeld = ((float (*)(int))DegreesToRadians)(viewAngle);
        halfHeight = nearPlane * tan(viewRadiansHeld / 2.0f);
        curPerspective->m22 = halfHeight * farPlane / ((farPlane - nearPlane) * nearPlane);
        *(float *)&curPerspective->m23 = halfHeight / nearPlane;
        curPerspective->m32 = -halfHeight * farPlane / (farPlane - nearPlane);
        curPerspective->m33 = 0;
        MultiplyMatrix((int)curPerspective, (int)screenScale, result);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a projection matrix that scales width and height the same. Nothing calls
 *      it.
 * HOW: One matrix holds the scale, the other one the depth and the perspective; the result is
 *      their product. The scale is the far plane divided by half the height of the view at the
 *      near plane.
 * Entry: the view angle in degrees as the bits of a float, the near and the far plane and the
 *        place for the matrix.
 * Exit: the matrix is written when the near plane is above 0 and before the far plane;
 *        otherwise nothing. */
/* @implements 0x0067BC13 ff7 MakeSquareProjectionMatrix */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeSquareProjectionMatrix(int viewAngle, float nearPlane, float farPlane, Matrix4 *result)
{
    float halfHeight;
    Matrix4 *depthMatrix;
    float thisRadians;
    int scaleSpace[16];
    int curPerspectiveSpace[16];
    Matrix4 *scaleMatrix;

    scaleMatrix = (Matrix4 *)scaleSpace;
    depthMatrix = (Matrix4 *)curPerspectiveSpace;
    MakeIdentityMatrix(scaleMatrix);
    MakeIdentityMatrix(depthMatrix);
    if (result && (scaleMatrix && (depthMatrix && (nearPlane > 0.0f && nearPlane < farPlane)))) {
        MakeIdentityMatrix(result);
        thisRadians = ((float (*)(int))DegreesToRadians)(viewAngle);
        halfHeight = nearPlane * tan(thisRadians / 2.0f);
        scaleMatrix->m00 = farPlane / halfHeight;
        scaleMatrix->m11 = farPlane / halfHeight;
        depthMatrix->m22 = nearPlane / (nearPlane - farPlane);
        *(float *)&depthMatrix->m23 = 1.0f;
        depthMatrix->m32 = -nearPlane * farPlane / (nearPlane - farPlane);
        depthMatrix->m33 = 0;
        MultiplyMatrix((int)depthMatrix, (int)scaleMatrix, (int)result);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees a set of matrices.
 * HOW: Frees the list of matrices with its marks when the set has one, then its world, view and
 *      projection matrix, the three matrices the device holds and the record.
 * Entry: the set; it may be 0.
 * Exit: nothing. */
/* @implements 0x0067BD46 ff7 FreeMatrixSet */
void FreeMatrixSet(MatrixSet *matrixSet)
{
    GraphicsState *state;

    if (matrixSet) {
        if (matrixSet->ownsList) {
            FreeMemory(matrixSet->marks, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6a9);
            FreeMemory(matrixSet->matrices, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6aa);
        }
        FreeMatrix(matrixSet->worldMatrix);
        FreeMatrix(matrixSet->viewMatrix);
        FreeMatrix(matrixSet->projectionMatrix);
        state = GetGraphicsState();
        if (state) {
            DeleteDeviceMatrix(matrixSet->worldHandle, state);
            DeleteDeviceMatrix(matrixSet->viewHandle, state);
            DeleteDeviceMatrix(matrixSet->projectionHandle, state);
        }
        FreeMemory((int)matrixSet, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6ba);
    }
}

/* WHAT IT DOES: Makes a set of matrices.
 * HOW: Takes 44 cleared bytes. With a number above 0 it also gets a list of that many matrices
 *      that change nothing, one byte for each as a mark, and a world matrix that the device
 *      holds.
 * Entry: the number of matrices in the list; it may be 0.
 * Exit: the set, or 0 without memory. */
/* @implements 0x0067BE1C ff7 NewMatrixSet */
MatrixListSet *NewMatrixSet(int matrixCount)
{
    int index;
    MatrixListSet *matrixSet;

    matrixSet = (MatrixListSet *)AllocateClearedMemory(1, 44, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6c2);
    if (matrixSet && matrixCount > 0) {
        matrixSet->ownsList = 1;
        *(int *)((char *)matrixSet + 4) = matrixCount;
        *(int *)((char *)matrixSet + 12) = (int)AllocateClearedMemory(matrixCount, 1, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6cb);
        *(int *)((char *)matrixSet + 16) = (int)AllocateClearedMemory(matrixCount, 64, "C:\\lib\\src\\graphics\\dx_mat.cpp", 0x6cc);
        if (*(int *)((char *)matrixSet + 16)) {
            for (index = 0; index < matrixCount; index++) {
                MakeIdentityMatrix((Matrix4 *)(*(int *)((char *)matrixSet + 16) + index * 64));
            }
        }
        matrixSet->worldHandle = CreateDeviceMatrix(GetGraphicsState());
    }
    return matrixSet;
}

/* WHAT IT DOES: Makes a set of matrices without a list.
 * HOW: Calls NewMatrixSet with 0.
 * Entry: nothing.
 * Exit: the set, or 0 without memory. */
/* @implements 0x0067BEF4 ff7 NewEmptyMatrixSet */
int NewEmptyMatrixSet(void)
{
    return (int)NewMatrixSet(0);
}

/* WHAT IT DOES: Sets a matrix of a set for the first Direct3D interface. It is the entry of the
 *      driver's table for that.
 * HOW: Copies the matrix into the one of the set, or notes its address when the set has none
 *      yet. A matrix that the device holds is made when there is none, and the numbers are
 *      copied into it.
 * Entry: the kind, 0 world, 1 view, 2 projection; the matrix; the set, which may be 0; the
 *        graphics record.
 * Exit: nothing. */
/* @implements 0x0067BF03 ff7 SetDirect3dMatrix */
void SetDirect3dMatrix(int matrixKind, int matrix, DirectMatrixSet *matrixSet, GraphicsState *state)
{
    if (matrixSet) {
        switch (matrixKind) {
        case 0:
            if (matrixSet->worldMatrix) {
                *(Block64 *)matrixSet->worldMatrix = *(Block64 *)matrix;
            } else {
                matrixSet->worldMatrix = matrix;
            }
            if (!matrixSet->worldHandle) {
                matrixSet->worldHandle = CreateDeviceMatrix(state);
            }
            if (matrixSet->worldMatrix) {
                SetDeviceMatrix(matrix, matrixSet->worldHandle, state);
            }
            break;
        case 1:
            if (matrixSet->viewMatrix) {
                *(Block64 *)matrixSet->viewMatrix = *(Block64 *)matrix;
            } else {
                matrixSet->viewMatrix = matrix;
            }
            if (!matrixSet->viewHandle) {
                matrixSet->viewHandle = CreateDeviceMatrix(state);
            }
            if (matrixSet->viewMatrix) {
                SetDeviceMatrix(matrix, matrixSet->viewHandle, state);
            }
            break;
        case 2:
            if (matrixSet->projectionMatrix) {
                *(Block64 *)matrixSet->projectionMatrix = *(Block64 *)matrix;
            } else {
                matrixSet->projectionMatrix = matrix;
            }
            if (!matrixSet->projectionHandle) {
                matrixSet->projectionHandle = CreateDeviceMatrix(state);
            }
            if (matrixSet->projectionMatrix) {
                SetDeviceMatrix(matrix, matrixSet->projectionHandle, state);
            }
        }
    }
}

/* WHAT IT DOES: Gives a matrix of a set.
 * HOW: Chooses among the three addresses.
 * Entry: the kind, 0 world, 1 view, 2 projection; and the set, which may be 0.
 * Exit: the matrix, or 0. */
/* @implements 0x0067C05E ff7 GetMatrixOfKind */
Matrix4 *GetMatrixOfKind(int matrixKind, MemoryBlock *matrixSet)
{
    Matrix4 *matrix;

    matrix = 0;
    if (matrixSet) {
        switch (matrixKind) {
        case 0:
            matrix = (Matrix4 *)matrixSet->worldMatrix;
            break;
        case 1:
            matrix = *(Matrix4 **)&matrixSet->viewMatrix;
            break;
        case 2:
            matrix = (Matrix4 *)matrixSet->projectionMatrix;
        }
    }
    return matrix;
}

/* WHAT IT DOES: Sets the mark of a matrix in the list of a set.
 * HOW: Stores one byte. What the marks are read for is not known.
 * Entry: the mark, the number of the matrix and the set, which may be 0.
 * Exit: a number beyond the list changes nothing. */
/* @implements 0x0067C0B1 ff7 MarkMatrixSetEntry */
void MarkMatrixSetEntry(int mark, int index, MatrixSetEntries *matrixSet)
{
    if (matrixSet && (matrixSet->ownsList && index < matrixSet->matrixCount)) {
        matrixSet->marks[index] = mark;
    }
}

/* WHAT IT DOES: Sets a matrix in the list of a set.
 * HOW: Sets the mark and copies the 64 bytes.
 * Entry: the mark, the number of the matrix, the matrix and the set, which may be 0.
 * Exit: a number beyond the list changes nothing. */
/* @implements 0x0067C0DE ff7 SetMatrixSetEntry */
void SetMatrixSetEntry(int mark, int index, int matrix, MatrixSetEntries *matrixSet)
{
    if (matrixSet && (matrixSet->ownsList && (index >= 0 && index < matrixSet->matrixCount))) {
        MarkMatrixSetEntry(mark, index, matrixSet);
        *(Block64 *)((char *)matrixSet->matrices + index * 64) = *(Block64 *)matrix;
    }
}

/* WHAT IT DOES: Makes a matrix of the list the world, view or projection matrix. Nothing calls
 *      it.
 * HOW: Hands it to SetTransformMatrix.
 * Entry: the kind, 0 world, 1 view, 2 projection; the number of the matrix; the set, which may
 *        be 0; the graphics record.
 * Exit: a number beyond the list changes nothing. */
/* @implements 0x0067C132 ff7 UseMatrixSetEntry */
void UseMatrixSetEntry(int matrixKind, int index, MatrixListSet *matrixSet, GraphicsState *state)
{
    if (matrixSet && (*(int *)&matrixSet->ownsList && index < matrixSet->matrixCount)) {
        SetTransformMatrix(matrixKind, matrixSet->matrices + index * 64, (int)matrixSet, state);
    }
}

/* WHAT IT DOES: Multiplies the world, view or projection matrix of a set by another matrix.
 *      Nothing calls it.
 * HOW: Works on a copy; the old matrix is the left one. The result is copied into the matrix
 *      that the device holds.
 * Entry: the kind, 0 world, 1 view, 2 projection; the right matrix; the set, which may be 0;
 *        the graphics record.
 * Exit: nothing. */
/* @implements 0x0067C173 ff7 MultiplySetMatrix */
void MultiplySetMatrix(int matrixKind, int right, MultipliedMatrixSet *matrixSet, GraphicsState *state)
{
    int oldMatrix[16];

    if (matrixSet) {
        switch (matrixKind) {
        case 0:
            if (matrixSet->worldMatrix) {
                *(Block64 *)oldMatrix = *(Block64 *)matrixSet->worldMatrix;
                MultiplyMatrix((int)oldMatrix, right, matrixSet->worldMatrix);
                SetDeviceMatrix(matrixSet->worldMatrix, matrixSet->worldHandle, state);
            }
            break;
        case 1:
            if (matrixSet->viewMatrix) {
                *(Block64 *)oldMatrix = *(Block64 *)matrixSet->viewMatrix;
                MultiplyMatrix((int)oldMatrix, right, matrixSet->viewMatrix);
                SetDeviceMatrix(matrixSet->viewMatrix, matrixSet->viewHandle, state);
            }
            break;
        case 2:
            if (matrixSet->projectionMatrix) {
                *(Block64 *)oldMatrix = *(Block64 *)matrixSet->projectionMatrix;
                MultiplyMatrix((int)oldMatrix, right, matrixSet->projectionMatrix);
                SetDeviceMatrix(matrixSet->projectionMatrix, matrixSet->projectionHandle, state);
            }
        }
    }
}

/* WHAT IT DOES: Sets the matrix of the camera.
 * HOW: Copies the 64 bytes into the matrix of the graphics record.
 * Entry: the matrix and the graphics record, which may be 0.
 * Exit: nothing. */
/* @implements 0x0067C291 ff7 SetCameraMatrix */
void SetCameraMatrix(int matrix, GraphicsState *state)
{
    if (state && state->cameraMatrix) {
        *(Block64 *)state->cameraMatrix = *(Block64 *)matrix;
    }
}

/* WHAT IT DOES: Multiplies the matrix of the camera by another matrix.
 * HOW: Works on a copy; the old matrix is the left one.
 * Entry: the right matrix and the graphics record, which may be 0.
 * Exit: nothing. */
/* @implements 0x0067C2BF ff7 MultiplyCameraMatrix */
void MultiplyCameraMatrix(int right, ViewOwner *state)
{
    int oldMatrix[16];

    if (state && state->cameraMatrix) {
        *(Block64 *)oldMatrix = *(Block64 *)state->cameraMatrix;
        MultiplyMatrix((int)oldMatrix, right, state->cameraMatrix);
    }
}

/* WHAT IT DOES: Sets the view matrix and works out the way to the screen again.
 * HOW: Sets the matrix in the set at the start of the solid pass. The product of view,
 *      projection and viewport is stored in the graphics record, and once more with rows and
 *      columns exchanged.
 * Entry: the matrix and the graphics record, which may be 0.
 * Exit: nothing. */
/* @implements 0x0067C30C ff7 SetViewMatrix */
void SetViewMatrix(int matrix, GraphicsState *state)
{
    MemoryBlock *matrixSet;

    if (state && state->solidPassStart) {
        matrixSet = state->solidPassStart->matrixSet;
        if (matrixSet) {
            SetTransformMatrix(1, matrix, (int)matrixSet, state);
        }
        MakeViewToScreenMatrix((int)state + 0x890);
        TransposeMatrix((Matrix4 *)((int)state + 0x890), (Matrix4 *)((int)state + 0x8d0));
    }
}

/* WHAT IT DOES: Sets the projection and works out the way to the screen again.
 * HOW: Makes the projection matrix with the shape of the view, sets it in the set at the start
 *      of the solid pass and notes angle, planes and centre in the graphics record. The product
 *      of view, projection and viewport is stored in the graphics record, and once more with
 *      rows and columns exchanged.
 * Entry: the view angle in degrees, the near and the far plane, the centre of the picture, all
 *        as the bits of floats; width and height of the view; the graphics record, which may be
 *        0.
 * Exit: nothing. */
/* @implements 0x0067C37E ff7 SetProjection */
void SetProjection(int viewAngle, int nearPlaneArg, int farPlane, int centreX, int centreY, float viewWidth, float viewHeight, GraphicsState *state)
{
    MemoryBlock *matrixSet;
    int thisProjection[16];
    float aspect;

    if (state && state->solidPassStart) {
        matrixSet = state->solidPassStart->matrixSet;
        if (matrixSet) {
            aspect = GetViewAspect(state);
            ((int (*)(int, int, int, int, int, int, int, int, int))MakeProjectionMatrix)(*(int *)&aspect, viewAngle, nearPlaneArg, farPlane, centreX, centreY, *(int *)&viewWidth, *(int *)&viewHeight, (int)thisProjection);
            SetTransformMatrix(2, (int)thisProjection, (int)matrixSet, state);
            *(int *)((char *)state + 0x99c) = viewAngle;
            state->nearPlane = nearPlaneArg;
            *(int *)((char *)state + 0x9a4) = farPlane;
            *(int *)((char *)state + 0x9a8) = centreX;
            *(int *)((char *)state + 0x9ac) = centreY;
        }
        MakeViewToScreenMatrix((int)state + 0x890);
        TransposeMatrix((Matrix4 *)((int)state + 0x890), (Matrix4 *)((int)state + 0x8d0));
    }
}

/* WHAT IT DOES: Makes the matrix that turns the picture from -1 to 1 into pixels.
 * HOW: Scales by half the width and half the height, which is turned over, and moves to the
 *      middle of the viewport. The height of the projection is taken in place of that of the
 *      viewport when there is one.
 * Entry: the place for the matrix and the graphics record.
 * Exit: nothing. */
/* @implements 0x0067C475 ff7 MakeViewportMatrix */
void MakeViewportMatrix(Matrix4 *result, GraphicsState *state)
{
    int centreOffset;
    int viewportScale;
    int projectionScale;
    int halfWidth;

    MakeIdentityMatrix(result);
    halfWidth = state->viewportWidth / 2;
    result->m00 = (float)halfWidth;
    if (state->projectionHeight) {
        projectionScale = -(state->projectionHeight / 2);
        result->m11 = (float)projectionScale;
    } else {
        viewportScale = -(state->viewportHeight / 2);
        result->m11 = (float)viewportScale;
    }
    result->m30 = (float)state->viewportX + result->m00;
    result->m31 = (float)state->viewportY - (float)(centreOffset = -(state->viewportHeight / 2));
}

/* WHAT IT DOES: Makes the matrix that leads from the space of a model to the screen.
 * HOW: Calls MakePointToScreenMatrix.
 * Entry: the matrix of the model as the camera sees it, and the place for the result.
 * Exit: always 1. */
/* @implements 0x0067C523 ff7 GetPointToScreenMatrix */
int GetPointToScreenMatrix(int modelMatrix, int result)
{
    MakePointToScreenMatrix(modelMatrix, result);
    return 1;
}

/* WHAT IT DOES: Works out where a point of a model lies on the screen.
 * HOW: Uses the way from view space to the screen that the graphics record holds.
 * Entry: the matrix of the model as the camera sees it, the point, and the places for the point
 *        after the matrix and on the screen.
 * Exit: 1 when the point lies in front of the viewer, 0 otherwise. */
/* @implements 0x0067C53D ff7 ProjectPointToScreen */
int ProjectPointToScreen(Matrix4 *modelMatrix, int modelPoint, ClipPoint *clipPoint, ScreenPoint *screenPoint)
{
    int toScreen[16];
    int visible;

    visible = 0;
    if (GetPointToScreenMatrix((int)modelMatrix, (int)toScreen)) {
        TransformPointToClip((int)toScreen, modelPoint, (int)clipPoint);
        ProjectPoint(clipPoint, screenPoint);
        if (clipPoint->w > 0.0) {
            visible = 1;
        }
    }
    return visible;
}

/* WHAT IT DOES: Makes the matrix that leads from a space to the screen, worked out anew.
 * HOW: Multiplies the matrix by the view, projection and viewport matrices of now, not by the
 *      product that the graphics record holds.
 * Entry: the matrix that leads from the space to the world, and the place for the result.
 * Exit: 1 when the matrix was made, 0 when view or projection is missing. */
/* @implements 0x0067C5A3 ff7 MakeWorldToScreenMatrix */
int MakeWorldToScreenMatrix(int worldMatrix, int result)
{
    int curToView[16];
    MemoryBlock *theMatrixSet;
    int toClip[16];
    Matrix4 *viewMatrix;
    int made;
    Matrix4 *projectionMatrixHere;
    int viewportMatrix[16];
    GraphicsState *state;

    made = 0;
    state = GetGraphicsState();
    if (state && state->solidPassStart) {
        theMatrixSet = state->solidPassStart->matrixSet;
        viewMatrix = GetMatrixOfKind(1, theMatrixSet);
        projectionMatrixHere = GetMatrixOfKind(2, theMatrixSet);
        if (viewMatrix && projectionMatrixHere) {
            MultiplyMoveMatrix(worldMatrix, (int)viewMatrix, (int)curToView);
            ClearMatrixLastColumn((Matrix4 *)curToView);
            MultiplyMatrix((int)curToView, (int)projectionMatrixHere, (int)toClip);
            MakeViewportMatrix((Matrix4 *)viewportMatrix, state);
            MultiplyMatrix((int)toClip, (int)viewportMatrix, result);
            made = 1;
        }
    }
    return made;
}

/* WHAT IT DOES: Works out where a point lies on the screen, with view and projection of now.
 * HOW: Uses the matrix from MakeWorldToScreenMatrix.
 * Entry: the matrix that leads from the space of the point to the world, the point, and the
 *        places for the point after the matrix and on the screen.
 * Exit: 1 when the point lies in front of the viewer, 0 otherwise. */
/* @implements 0x0067C690 ff7 ProjectWorldPointToScreen */
int ProjectWorldPointToScreen(Matrix4 *worldMatrix, int modelPoint, ClipPoint *clipPoint, ScreenPoint *screenPoint)
{
    int toScreen[16];
    int visible;

    visible = 0;
    if (MakeWorldToScreenMatrix((int)worldMatrix, (int)toScreen)) {
        TransformPointToClip((int)toScreen, modelPoint, (int)clipPoint);
        ProjectPoint(clipPoint, screenPoint);
        if (clipPoint->w > 0.0) {
            visible = 1;
        }
    }
    return visible;
}

/* WHAT IT DOES: Works out where the origin of a model lies on the screen.
 * HOW: The fourth row of the matrix to the screen is the origin after the matrix, so no point
 *      needs to be sent through it.
 * Entry: the matrix of the model as the camera sees it, and the places for the point after the
 *        matrix and on the screen.
 * Exit: 1 when the origin lies in front of the viewer, 0 otherwise. */
/* @implements 0x0067C6F6 ff7 ProjectMatrixOrigin */
int ProjectMatrixOrigin(int modelMatrix, ClipPoint *clipPoint, ScreenPoint *screenPoint)
{
    int toScreen[12];
    int originXHere;
    int originY;
    int moveZ;
    int moveW;
    int visible;

    visible = 0;
    if (GetPointToScreenMatrix(modelMatrix, (int)toScreen)) {
        *(int *)clipPoint = originXHere;
        *(int *)((char *)clipPoint + 4) = originY;
        *(int *)((char *)clipPoint + 8) = moveZ;
        *(int *)((char *)clipPoint + 12) = moveW;
        ProjectPoint(clipPoint, screenPoint);
        if (clipPoint->w > 0.0) {
            visible = 1;
        }
    }
    return visible;
}

/* WHAT IT DOES: Works out where a point of the world lies on the screen. Nothing calls it.
 * HOW: Calls ProjectPointToScreen with the matrix of the camera.
 * Entry: the point and the places for the point after the matrix and on the screen.
 * Exit: 1 when the point lies in front of the viewer, 0 otherwise. */
/* @implements 0x0067C76B ff7 ProjectPointByCamera */
int ProjectPointByCamera(int worldPoint, ClipPoint *clipPoint, ScreenPoint *screenPoint)
{
    int inFront;
    GraphicsState *state;

    inFront = 0;
    state = GetGraphicsState();
    if (state) {
        inFront = ProjectPointToScreen(state->cameraMatrix, worldPoint, clipPoint, screenPoint);
    }
    return inFront;
}

/* WHAT IT DOES: Works out where a point of the world lies on the screen, with view and
 *      projection of now. Nothing calls it.
 * HOW: Calls ProjectWorldPointToScreen with the matrix of the camera.
 * Entry: the point and the places for the point after the matrix and on the screen.
 * Exit: 1 when the point lies in front of the viewer, 0 otherwise. */
/* @implements 0x0067C7AE ff7 ProjectWorldPointByCamera */
int ProjectWorldPointByCamera(int worldPoint, ClipPoint *clipPoint, ScreenPoint *screenPoint)
{
    int inFront;
    GraphicsState *state;

    inFront = 0;
    state = GetGraphicsState();
    if (state) {
        inFront = ProjectWorldPointToScreen(state->cameraMatrix, worldPoint, clipPoint, screenPoint);
    }
    return inFront;
}

/* WHAT IT DOES: Makes the matrix that leads from a space to the picture from -1 to 1. Nothing
 *      calls it.
 * HOW: Multiplies the matrix by the view and projection matrices of now; the viewport is left
 *      out.
 * Entry: the matrix that leads from the space to the world, and the place for the result.
 * Exit: 1 when the matrix was made, 0 when view or projection is missing. */
/* @implements 0x0067C7F1 ff7 MakeWorldToClipMatrix */
int MakeWorldToClipMatrix(int worldMatrix, int result)
{
    int thisToView[16];
    MemoryBlock *matrixSet;
    Matrix4 *viewMatrix;
    int made;
    Matrix4 *projectionMatrixHere;
    GraphicsState *state;

    made = 0;
    state = GetGraphicsState();
    if (state && state->solidPassStart) {
        matrixSet = state->solidPassStart->matrixSet;
        viewMatrix = GetMatrixOfKind(1, matrixSet);
        projectionMatrixHere = GetMatrixOfKind(2, matrixSet);
        if (viewMatrix && projectionMatrixHere) {
            MultiplyMoveMatrix(worldMatrix, (int)viewMatrix, (int)thisToView);
            ClearMatrixLastColumn((Matrix4 *)thisToView);
            MultiplyMatrix((int)thisToView, (int)projectionMatrixHere, result);
            made = 1;
        }
    }
    return made;
}

/* WHAT IT DOES: Makes the matrix that leads through view, projection and viewport to the
 *      screen.
 * HOW: Multiplies the three matrices of now.
 * Entry: the place for the result.
 * Exit: 1 when the matrix was made, 0 when view or projection is missing. */
/* @implements 0x0067C89B ff7 MakeViewToScreenMatrix */
int MakeViewToScreenMatrix(int result)
{
    MemoryBlock *theMatrixSet;
    int toClip[16];
    Matrix4 *viewMatrix;
    int made;
    Matrix4 *projectionMatrixHere;
    int viewportMatrix[16];
    GraphicsState *state;

    made = 0;
    state = GetGraphicsState();
    if (state && state->solidPassStart) {
        theMatrixSet = state->solidPassStart->matrixSet;
        viewMatrix = GetMatrixOfKind(1, theMatrixSet);
        projectionMatrixHere = GetMatrixOfKind(2, theMatrixSet);
        if (viewMatrix && projectionMatrixHere) {
            MultiplyMatrix((int)viewMatrix, (int)projectionMatrixHere, (int)toClip);
            MakeViewportMatrix((Matrix4 *)viewportMatrix, state);
            MultiplyMatrix((int)toClip, (int)viewportMatrix, result);
            made = 1;
        }
    }
    return made;
}

/* WHAT IT DOES: Makes the matrix that leads from the space of a model to the screen.
 * HOW: Multiplies the matrix of the model by the product of view, projection and viewport that
 *      the graphics record holds with rows and columns exchanged.
 * Entry: the matrix of the model as the camera sees it, and the place for the result.
 * Exit: nothing. */
/* @implements 0x0067C95F ff7 MakePointToScreenMatrix */
void MakePointToScreenMatrix(int modelMatrix, int result)
{
    MultiplyByTransposedMatrix(modelMatrix, (int)GetGraphicsState() + 0x8d0, result);
}

/* WHAT IT DOES: Works out a minor of a matrix: the determinant of what is left without one row
 *      and one column.
 * HOW: Chooses the three other rows and columns and writes the determinant out.
 * Entry: row and column that are left out, counted from 1, and the matrix as 16 floats.
 * Exit: the determinant. Other numbers than 1 to 4 are not caught. */
/* @implements 0x0067C97F ff7 GetMatrixMinor */
float GetMatrixMinor(int row, int column, float *matrix)
{
    float determinant;
    float *thirdRow;
    float *theSecondRow;
    float *firstRow;
    int columnThree;
    int columnOne;
    int columnTwo;

    determinant = 0.0f;
    switch (column) {
    case 1:
        columnOne = 1;
        columnTwo = 2;
        columnThree = 3;
        break;
    case 2:
        columnOne = 0;
        columnTwo = 2;
        columnThree = 3;
        break;
    case 3:
        columnOne = 0;
        columnTwo = 1;
        columnThree = 3;
        break;
    case 4:
        columnOne = 0;
        columnTwo = 1;
        columnThree = 2;
    }
    switch (row) {
    case 1:
        firstRow = (float *)((int)matrix + 16);
        theSecondRow = (float *)((int)matrix + 32);
        thirdRow = (float *)((int)matrix + 48);
        break;
    case 2:
        firstRow = matrix;
        theSecondRow = (float *)((int)matrix + 32);
        thirdRow = (float *)((int)matrix + 48);
        break;
    case 3:
        firstRow = matrix;
        theSecondRow = (float *)((int)matrix + 16);
        thirdRow = (float *)((int)matrix + 48);
        break;
    case 4:
        firstRow = matrix;
        theSecondRow = (float *)((int)matrix + 16);
        thirdRow = (float *)((int)matrix + 32);
    }
    determinant = (theSecondRow[columnTwo] * thirdRow[columnThree] - theSecondRow[columnThree] * thirdRow[columnTwo]) * firstRow[columnOne] + (firstRow[columnThree] * thirdRow[columnTwo] - firstRow[columnTwo] * thirdRow[columnThree]) * theSecondRow[columnOne] + (firstRow[columnTwo] * theSecondRow[columnThree] - firstRow[columnThree] * theSecondRow[columnTwo]) * thirdRow[columnOne];
    return determinant;
}

/* WHAT IT DOES: Works out a cofactor of a matrix.
 * HOW: It is the minor, with its sign changed when row and column add up to an odd number.
 * Entry: row and column counted from 1, and the matrix as 16 floats.
 * Exit: the cofactor. */
/* @implements 0x0067CB47 ff7 GetMatrixCofactor */
float GetMatrixCofactor(int row, int column, float *matrix)
{
    float cofactor;

    cofactor = GetMatrixMinor(row, column, matrix);
    if (row + column & 1) {
        cofactor = -cofactor;
    }
    return cofactor;
}

/* WHAT IT DOES: Works out the four cofactors of one row of a matrix.
 * HOW: Calls GetMatrixCofactor for each column.
 * Entry: the row counted from 1, the matrix as 16 floats and the matrix of the cofactors.
 * Exit: one row of the cofactors is written. */
/* @implements 0x0067CB7E ff7 FillCofactorRow */
void FillCofactorRow(int row, float *matrix, Matrix4 *cofactors)
{
    switch (row) {
    case 1:
        cofactors->m00 = GetMatrixCofactor(row, 1, matrix);
        cofactors->m01 = GetMatrixCofactor(row, 2, matrix);
        cofactors->m02 = GetMatrixCofactor(row, 3, matrix);
        *(float *)&cofactors->m03 = GetMatrixCofactor(row, 4, matrix);
        break;
    case 2:
        cofactors->m10 = GetMatrixCofactor(row, 1, matrix);
        cofactors->m11 = GetMatrixCofactor(row, 2, matrix);
        cofactors->m12 = GetMatrixCofactor(row, 3, matrix);
        *(float *)&cofactors->m13 = GetMatrixCofactor(row, 4, matrix);
        break;
    case 3:
        cofactors->m20 = GetMatrixCofactor(row, 1, matrix);
        cofactors->m21 = GetMatrixCofactor(row, 2, matrix);
        cofactors->m22 = GetMatrixCofactor(row, 3, matrix);
        *(float *)&cofactors->m23 = GetMatrixCofactor(row, 4, matrix);
        break;
    case 4:
        cofactors->m30 = GetMatrixCofactor(row, 1, matrix);
        cofactors->m31 = GetMatrixCofactor(row, 2, matrix);
        cofactors->m32 = GetMatrixCofactor(row, 3, matrix);
        *(float *)&cofactors->m33 = GetMatrixCofactor(row, 4, matrix);
    }
}

/* WHAT IT DOES: Multiplies all 16 numbers of a matrix by a factor.
 * HOW: One number after the other.
 * Entry: the factor and the matrix.
 * Exit: nothing. */
/* @implements 0x0067CD44 ff7 ScaleWholeMatrix */
void ScaleWholeMatrix(float factor, Matrix4 *matrix)
{
    matrix->m00 *= factor;
    matrix->m01 *= factor;
    matrix->m02 *= factor;
    *(float *)&matrix->m03 *= factor;
    matrix->m10 *= factor;
    matrix->m11 *= factor;
    matrix->m12 *= factor;
    *(float *)&matrix->m13 *= factor;
    matrix->m20 *= factor;
    matrix->m21 *= factor;
    matrix->m22 *= factor;
    *(float *)&matrix->m23 *= factor;
    matrix->m30 *= factor;
    matrix->m31 *= factor;
    matrix->m32 *= factor;
    *(float *)&matrix->m33 *= factor;
}

/* WHAT IT DOES: Divides all 16 numbers of a matrix by a number.
 * HOW: Multiplies by the inverse.
 * Entry: the number and the matrix.
 * Exit: the matrix stays when the number is 0. */
/* @implements 0x0067CE37 ff7 DivideWholeMatrix */
void DivideWholeMatrix(float divisor, Matrix4 *matrix)
{
    float inverse;

    if (divisor != 0.0f) {
        inverse = 1.0f / divisor;
        ((int (*)(int, int))ScaleWholeMatrix)(*(int *)&inverse, (int)matrix);
    }
}

/* WHAT IT DOES: Multiplies the first rows of two matrices with each other.
 * HOW: Adds the four products. With the cofactors as the second matrix this is the determinant.
 * Entry: the matrix as 16 floats and the matrix of its cofactors.
 * Exit: the sum. */
/* @implements 0x0067CE6B ff7 MultiplyFirstRows */
float MultiplyFirstRows(float *matrix, Matrix4 *cofactors)
{
    float sum;

    sum = *matrix * cofactors->m00 + matrix[1] * cofactors->m01 + matrix[2] * cofactors->m02 + matrix[3] * *(float *)&cofactors->m03;
    return sum;
}

/* WHAT IT DOES: Works out the inverse of a matrix.
 * HOW: Takes the matrix of the cofactors with rows and columns exchanged and divides it by the
 *      determinant.
 * Entry: the matrix as 16 floats and another place for the inverse.
 * Exit: 1 when there is an inverse; 0 when the determinant is 0, and nothing is written then. */
/* @implements 0x0067CEAA ff7 InvertMatrix */
int InvertMatrix(float *matrix, Matrix4 *inverse)
{
    float determinant;
    int cofactors[16];
    int inverted;

    inverted = 0;
    FillCofactorRow(1, matrix, (Matrix4 *)cofactors);
    determinant = MultiplyFirstRows(matrix, (Matrix4 *)cofactors);
    if (determinant != 0.0f) {
        FillCofactorRow(2, matrix, (Matrix4 *)cofactors);
        FillCofactorRow(3, matrix, (Matrix4 *)cofactors);
        FillCofactorRow(4, matrix, (Matrix4 *)cofactors);
        TransposeMatrix((Matrix4 *)cofactors, inverse);
        ((int (*)(int, int))DivideWholeMatrix)(*(int *)&determinant, (int)inverse);
        inverted = 1;
    }
    return inverted;
}

/* WHAT IT DOES: Is a test of the matrix routines; its results are thrown away. Nothing calls
 *      it.
 * HOW: Multiplies some moves, makes two projection matrices with different angles and sends
 *      three points through the second one. Many values are set twice, and only the last one
 *      counts.
 * Entry: the graphics record, for the shape of the view.
 * Exit: nothing. */
/* @implements 0x0067CF50 ff7 TryProjectionMatrices */
void TryProjectionMatrices(GraphicsState *state)
{
    int ownCentreX;
    int theCentreY;
    int curFirstMove;
    float theViewWidth;
    int pointX;
    int testY;
    int pointZKept;
    int testW;
    int curSecondMove;
    int stepX;
    int moveY;
    int ownMoveZ;
    int projected[4];
    float viewHeight;
    Matrix4 *projection;
    int theZeroX;
    int zeroYNow;
    int zeroZHeld;
    int secondProductWord;

    ownCentreX = 0;
    theCentreY = 0;
    theViewWidth = (float)state->viewportWidth;
    viewHeight = (float)state->viewportWidth;
    theZeroX = 0;
    zeroYNow = 0;
    zeroZHeld = 0;
    stepX = 0x41200000;
    moveY = 0x42c80000;
    ownMoveZ = 0x447a0000;
    curFirstMove = (int)NewMatrix();
    curSecondMove = (int)NewMatrix();
    projection = NewMatrix();
    secondProductWord = (int)NewMatrix();
    if (curFirstMove && (curSecondMove && (projection && secondProductWord))) {
        MakeMoveMatrix((MoveVector *)&theZeroX, (Matrix4 *)curFirstMove);
        MakeMoveMatrix((MoveVector *)&stepX, (Matrix4 *)curSecondMove);
        MultiplyMatrix(curFirstMove, curSecondMove, (int)projection);
        MultiplyMatrix((int)projection, curSecondMove, secondProductWord);
        MakeIdentityMatrix(projection);
        ((int (*)(float, int, int, int, int, int, int, int, int))MakeProjectionMatrix)(GetViewAspect(state), 0x41f00000, 0x41200000, 0x447a0000, ownCentreX, theCentreY, *(int *)&theViewWidth, *(int *)&viewHeight, (int)projection);
        ((int (*)(float, int, int, int, int, int, int, int, int))MakeProjectionMatrix)(GetViewAspect(state), 0x42b40000, 0x42c80000, 0x447a0000, ownCentreX, theCentreY, *(int *)&theViewWidth, *(int *)&viewHeight, (int)projection);
        pointX = 0x41200000;
        testY = 0x41200000;
        pointZKept = 0x4479c000;
        pointZKept = 0x447a0000;
        pointX = 0x41a00000;
        testY = 0x41a00000;
        pointZKept = 0x43480000;
        testW = 0x3f800000;
        TransformFourByColumns(projection, (ColumnVector4 *)&pointX, (DividedVector4 *)projected);
        DivideVectorByW((DividedVector4 *)projected);
        pointX = 0x41200000;
        testY = 0x41200000;
        pointZKept = 0x41200000;
        pointX = 0x41a00000;
        testY = 0x41a00000;
        pointZKept = 0x4447c000;
        testW = 0x3f800000;
        TransformFourByColumns(projection, (ColumnVector4 *)&pointX, (DividedVector4 *)projected);
        DivideVectorByW((DividedVector4 *)projected);
        pointX = 0x41200000;
        testY = 0x41200000;
        pointZKept = 0x40a00000;
        testW = 0x3f800000;
        TransformFourByColumns(projection, (ColumnVector4 *)&pointX, (DividedVector4 *)projected);
        DivideVectorByW((DividedVector4 *)projected);
    }
    FreeMatrix(secondProductWord);
    FreeMatrix((int)projection);
    FreeMatrix(curSecondMove);
    FreeMatrix(curFirstMove);
}
