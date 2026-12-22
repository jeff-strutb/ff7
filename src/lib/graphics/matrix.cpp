#include "game.h"

/* @draft 0x0066BE40 ff7 func_0066BE40 */
void func_0066BE40(int arg0, S_0066BE40_C *arg1)
{
    if (arg1) {
        arg1->fA8 &= arg0;
    }
}

/* @draft 0x0066BE60 ff7 func_0066BE60 */
void func_0066BE60(int arg0, S_00428FFC_mC *arg1)
{
    if (arg1) {
        arg1->fA8 |= arg0;
    }
}

/* @draft 0x0066BE80 ff7 func_0066BE80 */
void func_0066BE80(int arg0, S_0066BE80_C *arg1)
{
    if (arg1) {
        func_0066BE40(arg0, arg1->f04);
    }
}

/* @draft 0x0066BE9E ff7 func_0066BE9E */
void func_0066BE9E(int arg0, S_00428FFC_mC *arg1)
{
    if (arg1) {
        func_0066BE60(arg0, (S_00428FFC_mC *)*(int *)((char *)arg1 + 4));
    }
}

/* @draft 0x0066BEBC ff7 func_0066BEBC */
void func_0066BEBC(int arg0, S_006747B8_10 *arg1)
{
    func_006747B8(arg0, (int)func_0066BE40, arg1);
}

/* @draft 0x0066BED6 ff7 func_0066BED6 */
void func_0066BED6(int arg0, S_006747B8_10 *arg1)
{
    func_006747B8(arg0, (int)func_0066BE60, arg1);
}

/* @draft 0x0066BEF0 ff7 func_0066BEF0 */
void func_0066BEF0(int arg0, S_0066BEF0_C *arg1)
{
    if (arg1) {
        func_0066BE40(arg0, arg1->f14);
    }
}

/* @draft 0x0066BF0E ff7 func_0066BF0E */
void func_0066BF0E(int arg0, S_00428FFC_mC *arg1)
{
    if (arg1) {
        func_0066BE60(arg0, (S_00428FFC_mC *)*(int *)((char *)arg1 + 20));
    }
}

/* @draft 0x0066BF2C ff7 func_0066BF2C */
void func_0066BF2C(int arg0, S_00428FFC_mC *arg1)
{
    func_006846B8(arg0, (int)func_0066BE40, arg1);
}

/* @draft 0x0066BF46 ff7 func_0066BF46 */
void func_0066BF46(int arg0, S_00428FFC_mC *arg1)
{
    func_006846B8(arg0, (int)func_0066BE60, arg1);
}

/* WHAT IT DOES: writes the identity into a matrix of 4 by 4 floats.
 * HOW: Hand-written assembly in the original. The ones are stored on the diagonal and the places
 *      between are cleared.
 * Entry: arg0 the matrix.
 * Exit: the matrix is the identity. */
/* @draft 0x0066BF60 ff7 func_0066BF60 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0066BF60(S_005EF440_m4 *arg0)
{
    int local_4i;

    local_4i = 0x3f800000;
    *(int *)arg0 = local_4i;
    memset((char *)((int)arg0 + 4), 0, 16);
    *(int *)((char *)arg0 + 20) = local_4i;
    memset((char *)((int)arg0 + 24), 0, 16);
    *(int *)((char *)arg0 + 40) = local_4i;
    memset((char *)((int)arg0 + 44), 0, 16);
    arg0->f3C = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: sets the fourth column and the fourth row of a matrix to those of the identity.
 * HOW: Hand-written assembly in the original. The places are cleared and the last one gets a 1.
 *      The other nine values stay.
 * Entry: arg0 the matrix.
 * Exit: f0C, f1C and the row from f30 are 0, 0, 0, 0, 0 and 1. */
/* @draft 0x0066BFAC ff7 func_0066BFAC */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0066BFAC(S_005EF440_m4 *arg0)
{
    int local_4i;

    local_4i = 0x3f800000;
    memset((char *)((int)arg0 + 12), 0, 4);
    memset((char *)((int)arg0 + 28), 0, 4);
    memset((char *)((int)arg0 + 44), 0, 16);
    arg0->f3C = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Multiplies the upper left 3 by 3 parts of two matrices and measures the time.
 * HOW: The multiplication is hand-written assembly in the original. It stands between two readings
 *      of the clock; the difference is worked out and not used. A row of the left matrix is read
 *      before its product is stored.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *      floats.
 * Exit: nothing; nine numbers of the result are written, the fourth row and column stay. */
/* @draft 0x0066BFDE ff7 func_0066BFDE */
void func_0066BFDE(int left, int right, int result)
{
    int start[2];
    int end[2];
    int elapsed[2];
    float (*a)[4];
    float (*b)[4];
    float (*product)[4];
    float x;
    float y;
    float z;
    int i;
    int j;

    func_0065FE40((int)start);
    a = (float (*)[4])left;
    b = (float (*)[4])right;
    product = (float (*)[4])result;
    for (i = 0; i < 3; i++) {
        x = a[i][0];
        y = a[i][1];
        z = a[i][2];
        for (j = 0; j < 3; j++) {
            product[i][j] = x * b[0][j] + y * b[1][j] + z * b[2][j];
        }
    }
    func_0065FE40((int)end);
    func_0065FE70((int)end, (int)start, (int)elapsed);
}

/* WHAT IT DOES: Multiplies a matrix by the transpose of a second one.
 * HOW: Hand-written assembly in the original. A row of the left matrix is read before its product
 *      is stored.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *      floats.
 * Exit: nothing; the result is written. */
/* @draft 0x0066C13D ff7 func_0066C13D */
void func_0066C13D(int left, int right, int result)
{
    float (*a)[4];
    float (*b)[4];
    float (*product)[4];
    float x;
    float y;
    float z;
    float w;
    int i;
    int j;

    a = (float (*)[4])left;
    b = (float (*)[4])right;
    product = (float (*)[4])result;
    for (i = 0; i < 4; i++) {
        x = a[i][0];
        y = a[i][1];
        z = a[i][2];
        w = a[i][3];
        for (j = 0; j < 4; j++) {
            product[i][j] = x * b[j][0] + y * b[j][1] + z * b[j][2] + w * b[j][3];
        }
    }
}

/* WHAT IT DOES: Multiplies two 4 by 4 matrices.
 * HOW: Hand-written assembly in the original. A row of the left matrix is read before its product
 *      is stored.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *      floats.
 * Exit: nothing; the result is written. */
/* @draft 0x0066C3F4 ff7 func_0066C3F4 */
void func_0066C3F4(int left, int right, int result)
{
    float (*a)[4];
    float (*b)[4];
    float (*product)[4];
    float x;
    float y;
    float z;
    float w;
    int i;
    int j;

    a = (float (*)[4])left;
    b = (float (*)[4])right;
    product = (float (*)[4])result;
    for (i = 0; i < 4; i++) {
        x = a[i][0];
        y = a[i][1];
        z = a[i][2];
        w = a[i][3];
        for (j = 0; j < 4; j++) {
            product[i][j] = x * b[0][j] + y * b[1][j] + z * b[2][j] + w * b[3][j];
        }
    }
}

/* WHAT IT DOES: Multiplies two matrices that hold a rotation and a displacement.
 * HOW: Hand-written assembly in the original. The fourth column is taken as 0, 0, 0, 1. A row of
 *      the left matrix is read before its product is stored.
 * Entry: the left and the right matrix and the place for the product, each four rows of four
 *      floats.
 * Exit: nothing; the first three columns of the result are written, the fourth stays. */
/* @draft 0x0066C6AB ff7 func_0066C6AB */
void func_0066C6AB(int left, int right, int result)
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
/* @draft 0x0066C846 ff7 func_0066C846 */
void func_0066C846(int matrix, int vector, int result)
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
/* @draft 0x0066C8B0 ff7 func_0066C8B0 */
void func_0066C8B0(int matrix, int vector, int result)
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
    for (i = 0; i < 4; i++) {
        out[i] = x * m[0][i] + y * m[1][i] + z * m[2][i] + m[3][i];
    }
}

/* WHAT IT DOES: Transforms a point by the rotation and the displacement of a matrix.
 * HOW: Hand-written assembly in the original. The vector is read before the result is stored.
 * Entry: the matrix, the vector of three floats and the place for the result.
 * Exit: nothing; three floats are written. */
/* @draft 0x0066C948 ff7 func_0066C948 */
void func_0066C948(int matrix, int vector, int result)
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
/* @draft 0x0066C9BD ff7 func_0066C9BD */
void func_0066C9BD(int matrix, int vector, int result)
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
/* @draft 0x0066C9EE ff7 func_0066C9EE */
void func_0066C9EE(int matrix, int vector, int result)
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

/* WHAT IT DOES: Takes the product of a vector with the first three rows of a matrix and adds the
 *      fourth number of each row.
 * HOW: Hand-written assembly in the original. The vector is read before the result is stored.
 * Entry: the matrix, the vector of three floats and the place for the result.
 * Exit: nothing; three floats are written. */
/* @draft 0x0066CA58 ff7 func_0066CA58 */
void func_0066CA58(int matrix, int vector, int result)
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
