#include "game.h"

/* WHAT IT DOES: Takes draw flags away from a polygon set.
 * HOW: The draw flags that are 0 in the mask are taken away.
 * Entry: the mask and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0066BE40 ff7 MaskPolygonSetFlags */
void MaskPolygonSetFlags(int mask, MaskedPolygonSet *polygonSet)
{
    if (polygonSet) {
        polygonSet->drawFlags &= mask;
    }
}

/* WHAT IT DOES: Adds draw flags to a polygon set.
 * HOW: The bits are added to the draw flags.
 * Entry: the flags and the polygon set, which may be 0.
 * Exit: nothing. */
/* @implements 0x0066BE60 ff7 SetPolygonSetFlags */
void SetPolygonSetFlags(int flags, FlaggedPolygonSet *polygonSet)
{
    if (polygonSet) {
        polygonSet->drawFlags |= flags;
    }
}

/* WHAT IT DOES: Takes draw flags away from a model. Nothing calls it.
 * HOW: Calls MaskPolygonSetFlags with its polygon set.
 * Entry: the mask and the model, which may be 0.
 * Exit: nothing. */
/* @implements 0x0066BE80 ff7 MaskModelDrawFlags */
void MaskModelDrawFlags(int mask, MaskedModel *model)
{
    if (model) {
        MaskPolygonSetFlags(mask, model->polygonSet);
    }
}

/* WHAT IT DOES: Adds draw flags to a model.
 * HOW: Calls SetPolygonSetFlags with its polygon set.
 * Entry: the flags and the model, which may be 0.
 * Exit: nothing. */
/* @implements 0x0066BE9E ff7 SetModelDrawFlags */
void SetModelDrawFlags(int flags, int model)
{
    if (model) {
        SetPolygonSetFlags(flags, (FlaggedPolygonSet *)*(int *)((char *)model + 4));
    }
}

/* WHAT IT DOES: Takes draw flags away from all models of a list. Nothing calls it.
 * HOW: ForEachModelInList calls MaskPolygonSetFlags.
 * Entry: the mask and the list.
 * Exit: nothing. */
/* @implements 0x0066BEBC ff7 MaskModelListDrawFlags */
void MaskModelListDrawFlags(int mask, ModelList *modelList)
{
    ForEachModelInList(mask, (int)MaskPolygonSetFlags, modelList);
}

/* WHAT IT DOES: Adds draw flags to all models of a list. Nothing calls it.
 * HOW: ForEachModelInList calls SetPolygonSetFlags.
 * Entry: the flags and the list.
 * Exit: nothing. */
/* @implements 0x0066BED6 ff7 SetModelListDrawFlags */
void SetModelListDrawFlags(int flags, ModelList *modelList)
{
    ForEachModelInList(flags, (int)SetPolygonSetFlags, modelList);
}

/* WHAT IT DOES: Takes draw flags away from a sprite. Nothing calls it.
 * HOW: Calls MaskPolygonSetFlags with its polygon set.
 * Entry: the mask and the drawing list, which may be 0.
 * Exit: nothing. */
/* @implements 0x0066BEF0 ff7 MaskSpriteDrawFlags */
void MaskSpriteDrawFlags(int mask, MaskedSprite *drawingList)
{
    if (drawingList) {
        MaskPolygonSetFlags(mask, drawingList->polygonSet);
    }
}

/* WHAT IT DOES: Adds draw flags to a sprite.
 * HOW: Calls SetPolygonSetFlags with its polygon set.
 * Entry: the flags and the drawing list, which may be 0.
 * Exit: nothing. */
/* @implements 0x0066BF0E ff7 SetSpriteDrawFlags */
void SetSpriteDrawFlags(int flags, int drawingList)
{
    if (drawingList) {
        SetPolygonSetFlags(flags, (FlaggedPolygonSet *)*(int *)((char *)drawingList + 20));
    }
}

/* WHAT IT DOES: Takes draw flags away from all parts of a skeleton.
 * HOW: ForEachSkeletonPart calls MaskPolygonSetFlags.
 * Entry: the mask and the skeleton.
 * Exit: nothing. */
/* @implements 0x0066BF2C ff7 MaskSkeletonDrawFlags */
void MaskSkeletonDrawFlags(int mask, int skeleton)
{
    ForEachSkeletonPart(mask, (int)MaskPolygonSetFlags, (Skeleton *)skeleton);
}

/* WHAT IT DOES: Adds draw flags to all parts of a skeleton. Nothing calls it.
 * HOW: ForEachSkeletonPart calls SetPolygonSetFlags.
 * Entry: the flags and the skeleton.
 * Exit: nothing. */
/* @implements 0x0066BF46 ff7 SetSkeletonDrawFlags */
void SetSkeletonDrawFlags(int flags, int skeleton)
{
    ForEachSkeletonPart(flags, (int)SetPolygonSetFlags, (Skeleton *)skeleton);
}

/* WHAT IT DOES: Writes the identity into a matrix of 4 by 4 floats.
 * HOW: Hand-written assembly in the original. The ones are stored on the diagonal and the
 *      places between are cleared.
 * Entry: the matrix.
 * Exit: the matrix is the identity. */
/* @behaves 0x0066BF60 ff7 MakeIdentityMatrix */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeIdentityMatrix(Matrix4 *matrix)
{
    int oneBits;

    oneBits = 0x3f800000;
    *(int *)matrix = oneBits;
    memset((void *)((int)matrix + 4), 0, 16);
    *(int *)((char *)matrix + 20) = oneBits;
    memset((void *)((int)matrix + 24), 0, 16);
    *(int *)((char *)matrix + 40) = oneBits;
    memset((void *)((int)matrix + 44), 0, 16);
    matrix->m33 = oneBits;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sets the fourth column and the fourth row of a matrix to those of the identity.
 * HOW: Hand-written assembly in the original. The places are cleared and the last one gets a 1.
 *      The other nine values stay.
 * Entry: the matrix.
 * Exit: the fourth column and the fourth row are 0, with a 1 where they meet. */
/* @behaves 0x0066BFAC ff7 KeepMatrixRotation */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void KeepMatrixRotation(Matrix4 *matrix)
{
    int oneBits;

    oneBits = 0x3f800000;
    memset((void *)((int)matrix + 12), 0, 4);
    memset((void *)((int)matrix + 28), 0, 4);
    memset((void *)((int)matrix + 44), 0, 16);
    matrix->m33 = oneBits;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Multiplies the upper left 3 by 3 parts of two matrices and measures the time.
 * HOW: The multiplication is hand-written assembly in the original. It stands between two
 *      readings of the clock; the difference is worked out and not used. A row of the left
 *      matrix is read before its product is stored.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *        floats.
 * Exit: nothing; nine numbers of the result are written, the fourth row and column stay. */
/* @behaves 0x0066BFDE ff7 MultiplyRotation */
void MultiplyRotation(int left, int right, int result)
{
    int start[2];
    int end[2];
    int elapsed[2];
    float (*a)[4];
    float (*b)[4];
    float (*thisProduct)[4];
    float x;
    float y;
    float z;
    int i;
    int j;

    ReadClockCounter((int)start);
    a = (float (*)[4])left;
    b = (float (*)[4])right;
    thisProduct = (float (*)[4])result;
    for (i = 0; i < 3; i++) {
        x = a[i][0];
        y = a[i][1];
        z = a[i][2];
        for (j = 0; j < 3; j++) {
            thisProduct[i][j] = x * b[0][j] + y * b[1][j] + z * b[2][j];
        }
    }
    ReadClockCounter((int)end);
    SubtractClockTime((int)end, (int)start, (int)elapsed);
}

/* WHAT IT DOES: Multiplies a matrix by the transpose of a second one.
 * HOW: Hand-written assembly in the original. A row of the left matrix is read before its
 *      product is stored.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *        floats.
 * Exit: nothing; the result is written. */
/* @behaves 0x0066C13D ff7 MultiplyByTransposedMatrix */
void MultiplyByTransposedMatrix(int left, int right, int result)
{
    float (*a)[4];
    float (*b)[4];
    float *product;
    float firstX;
    float x;
    double cell;
    double nextCell;
    int row;
    int column;
    int i;

    a = (float (*)[4])left;
    b = (float (*)[4])right;
    product = (float *)result;
    firstX = a[0][0];
    cell = firstX * b[0][0] + a[0][1] * b[0][1] + a[0][2] * b[0][2] + a[0][3] * b[0][3];
    /* each cell is stored after the next one is worked out, which tells when the result is one of the factors */
    for (i = 1; i < 16; i++) {
        row = i >> 2;
        column = i & 3;
        x = i == 2 ? firstX : a[row][0];
        nextCell = x * b[column][0] + a[row][1] * b[column][1] + a[row][2] * b[column][2] + a[row][3] * b[column][3];
        product[i - 1] = (float)cell;
        cell = nextCell;
    }
    product[15] = (float)cell;
}

/* WHAT IT DOES: Multiplies two 4 by 4 matrices.
 * HOW: Hand-written assembly in the original. A row of the left matrix is read before its
 *      product is stored.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *        floats.
 * Exit: nothing; the result is written. */
/* @behaves 0x0066C3F4 ff7 MultiplyMatrix */
void MultiplyMatrix(int left, int right, int result)
{
    float (*a)[4];
    float (*b)[4];
    float *product;
    float firstX;
    float x;
    double cell;
    double nextCell;
    int row;
    int column;
    int i;

    a = (float (*)[4])left;
    b = (float (*)[4])right;
    product = (float *)result;
    firstX = a[0][0];
    cell = firstX * b[0][0] + a[0][1] * b[1][0] + a[0][2] * b[2][0] + a[0][3] * b[3][0];
    /* each cell is stored after the next one is worked out, which tells when the result is one of the factors */
    for (i = 1; i < 16; i++) {
        row = i >> 2;
        column = i & 3;
        x = i == 2 ? firstX : a[row][0];
        nextCell = x * b[0][column] + a[row][1] * b[1][column] + a[row][2] * b[2][column] + a[row][3] * b[3][column];
        product[i - 1] = (float)cell;
        cell = nextCell;
    }
    product[15] = (float)cell;
}

/* WHAT IT DOES: Multiplies two matrices that hold a rotation and a displacement.
 * HOW: Hand-written assembly in the original. The fourth column is taken as 0, 0, 0, 1. A row
 *      of the left matrix is read before its product is stored.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *        floats.
 * Exit: nothing; the first three columns of the result are written, the fourth stays. */
/* @behaves 0x0066C6AB ff7 MultiplyMoveMatrix */
void MultiplyMoveMatrix(int left, int right, int result)
{
    float (*a)[4];
    float (*b)[4];
    float (*product)[4];
    float x;
    float y;
    float z;
    int i;
    int j;

    a = (float (*)[4])left;
    b = (float (*)[4])right;
    product = (float (*)[4])result;
    for (i = 0; i < 4; i++) {
        x = a[i][0];
        y = a[i][1];
        z = a[i][2];
        for (j = 0; j < 3; j++) {
            if (i < 3) {
                product[i][j] = x * b[0][j] + y * b[1][j] + z * b[2][j];
            } else {
                product[i][j] = x * b[0][j] + y * b[1][j] + z * b[2][j] + b[3][j];
            }
        }
    }
}

/* WHAT IT DOES: Turns a vector by the 3 by 3 part of a matrix.
 * HOW: Hand-written assembly in the original. The vector is read before the result is stored.
 * Entry: the matrix, the vector of three floats and the place for the result.
 * Exit: nothing; three floats are written. */
/* @behaves 0x0066C846 ff7 RotateVector */
void RotateVector(int matrix, int vector, int result)
{
    float (*m)[4];
    float *out;
    float x;
    float y;
    float z;
    int i;

    m = (float (*)[4])matrix;
    out = (float *)result;
    x = ((float *)vector)[0];
    y = ((float *)vector)[1];
    z = ((float *)vector)[2];
    for (i = 0; i < 3; i++) {
        out[i] = x * m[0][i] + y * m[1][i] + z * m[2][i];
    }
}

/* WHAT IT DOES: Transforms a point by a matrix and gives all four numbers.
 * HOW: Hand-written assembly in the original. The vector is read before the result is stored.
 * Entry: the matrix, the vector of three floats and the place for the result.
 * Exit: nothing; four floats are written. */
/* @behaves 0x0066C8B0 ff7 TransformPointToClip */
void TransformPointToClip(int matrix, int vector, int result)
{
    float (*m)[4];
    float *from;
    float *out;
    double first;
    double second;
    double third;
    double fourth;

    m = (float (*)[4])matrix;
    from = (float *)vector;
    out = (float *)result;
    first = from[0] * m[0][0] + from[1] * m[1][0] + from[2] * m[2][0] + m[3][0];
    second = from[0] * m[0][1] + from[1] * m[1][1] + from[2] * m[2][1] + m[3][1];
    third = from[0] * m[0][2] + from[1] * m[1][2] + from[2] * m[2][2] + m[3][2];
    out[0] = (float)first;
    out[1] = (float)second;
    /* when the result is the point itself, this takes the new x and y */
    fourth = from[0] * m[0][3] + from[1] * m[1][3] + from[2] * m[2][3] + m[3][3];
    out[2] = (float)third;
    out[3] = (float)fourth;
}

/* WHAT IT DOES: Transforms a point by the rotation and the displacement of a matrix.
 * HOW: Hand-written assembly in the original. The vector is read before the result is stored.
 * Entry: the matrix, the vector of three floats and the place for the result.
 * Exit: nothing; three floats are written. */
/* @behaves 0x0066C948 ff7 TransformPoint */
void TransformPoint(int matrix, int vector, int result)
{
    float (*m)[4];
    float *out;
    float x;
    float y;
    float z;
    int i;

    m = (float (*)[4])matrix;
    out = (float *)result;
    x = ((float *)vector)[0];
    y = ((float *)vector)[1];
    z = ((float *)vector)[2];
    for (i = 0; i < 3; i++) {
        out[i] = x * m[0][i] + y * m[1][i] + z * m[2][i] + m[3][i];
    }
}

/* WHAT IT DOES: Works out only the third number of a point transformed by a matrix.
 * HOW: Hand-written assembly in the original. The vector is read before the result is stored.
 * Entry: the matrix, the vector of three floats and the place for the result.
 * Exit: nothing; only the third float of the result is written. */
/* @behaves 0x0066C9BD ff7 TransformPointDepth */
void TransformPointDepth(int matrix, int vector, int result)
{
    float (*m)[4];
    float *out;
    float x;
    float y;
    float z;

    m = (float (*)[4])matrix;
    out = (float *)result;
    x = ((float *)vector)[0];
    y = ((float *)vector)[1];
    z = ((float *)vector)[2];
    out[2] = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
}

/* WHAT IT DOES: Turns a vector by the transposed 3 by 3 part of a matrix.
 * HOW: Hand-written assembly in the original. The vector is read before the result is stored.
 * Entry: the matrix, the vector of three floats and the place for the result.
 * Exit: nothing; three floats are written. */
/* @behaves 0x0066C9EE ff7 RotateVectorBack */
void RotateVectorBack(int matrix, int vector, int result)
{
    float (*m)[4];
    float *out;
    float x;
    float y;
    float z;
    int i;

    m = (float (*)[4])matrix;
    out = (float *)result;
    x = ((float *)vector)[0];
    y = ((float *)vector)[1];
    z = ((float *)vector)[2];
    for (i = 0; i < 3; i++) {
        out[i] = x * m[i][0] + y * m[i][1] + z * m[i][2];
    }
}

/* WHAT IT DOES: Takes the product of a vector with the first three rows of a matrix and adds
 *      the fourth number of each row.
 * HOW: Hand-written assembly in the original. The vector is read before the result is stored.
 * Entry: the matrix, the vector of three floats and the place for the result.
 * Exit: nothing; three floats are written. */
/* @behaves 0x0066CA58 ff7 MultiplyByRows */
void MultiplyByRows(int matrix, int vector, int result)
{
    float (*m)[4];
    float *out;
    float x;
    float y;
    float z;
    int i;

    m = (float (*)[4])matrix;
    out = (float *)result;
    x = ((float *)vector)[0];
    y = ((float *)vector)[1];
    z = ((float *)vector)[2];
    for (i = 0; i < 3; i++) {
        out[i] = x * m[i][0] + y * m[i][1] + z * m[i][2] + m[i][3];
    }
}
