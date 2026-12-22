/* @flags /Od /Ob1 /Oi */
#include "game.h"

/* The single precision forms, as the C library header gives them. The brackets round the whole
 * result are the header's too: they make the compiler keep the result in single precision. */
inline float sinf(float x) { return ((float)sin((double)x)); }
inline float cosf(float x) { return ((float)cos((double)x)); }

/* @draft 0x0065E820 ff7 func_0065E820 */
s16 *func_0065E820(S_0065EA66_8 *arg0, S_0065F2B5_C *arg1, s16 *arg2)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        for (local_8e = 0; local_8e < 3; local_8e++) {
            local_Cd = 0;
            for (local_10i = 0; local_10i < 3; local_10i++) {
                local_Cd += *(s16 *)((char *)arg0 + local_4i * 6 + local_10i * 2) * *(s16 *)((char *)arg1 + local_10i * 6 + local_8e * 2);
            }
            *(s16 *)((char *)arg2 + local_4i * 6 + local_8e * 2) = local_Cd / 0x1000;
        }
    }
    return arg2;
}

/* @draft 0x0065E8DC ff7 func_0065E8DC */
int func_0065E8DC(s16 *arg0, s16 *arg1, int arg2)
{
    int local_30i;
    int local_2Cg;
    int local_28c;
    int local_24n;
    s16 local_20m[16];

    for (local_24n = 0; local_24n < 3; local_24n++) {
        for (local_28c = 0; local_28c < 3; local_28c++) {
            local_2Cg = 0;
            for (local_30i = 0; local_30i < 3; local_30i++) {
                local_2Cg += *(s16 *)((char *)arg0 + local_24n * 6 + local_30i * 2) * *(s16 *)((char *)arg1 + local_30i * 6 + local_28c * 2);
            }
            *(s16 *)((char *)local_20m + local_24n * 6 + local_28c * 2) = local_2Cg / 0x1000;
        }
    }
    *(Block30 *)arg2 = *(Block30 *)local_20m;
    return arg2;
}

/* @draft 0x0065E9AA ff7 func_0065E9AA */
s16 *func_0065E9AA(s16 *arg0, s16 *arg1, s16 *arg2)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        for (local_8e = 0; local_8e < 3; local_8e++) {
            local_Cd = 0;
            for (local_10i = 0; local_10i < 3; local_10i++) {
                local_Cd += *(s16 *)((char *)arg0 + local_10i * 6 + local_4i * 2) * *(s16 *)((char *)arg1 + local_8e * 6 + local_10i * 2);
            }
            *(s16 *)((char *)arg2 + local_4i * 6 + local_8e * 2) = local_Cd / 0x1000;
        }
    }
    return arg2;
}

/* @draft 0x0065EA66 ff7 func_0065EA66 */
int func_0065EA66(S_0065EA66_8 *arg0, S_0065EA66_C *arg1, int arg2)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (arg0->f00 * arg1->f00 + arg0->f02 * arg1->f02 + arg0->f04 * arg1->f04) / 0x1000;
    local_Cd = (arg0->f06 * arg1->f00 + arg0->f08 * arg1->f02 + arg0->f0A * arg1->f04) / 0x1000;
    local_8e = (arg0->f0C * arg1->f00 + arg0->f0E * arg1->f02 + arg0->f10 * arg1->f04) / 0x1000;
    *(Block16 *)arg2 = *(Block16 *)&local_10i;
    return arg2;
}

/* @draft 0x0065EB5B ff7 func_0065EB5B */
int func_0065EB5B(S_0065EB5B_8 *arg0, S_0065EB5B_C *arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    s16 local_8f[2];
    s16 local_4i;

    local_Cf = (arg0->f00 * arg1->f00 + arg0->f02 * arg1->f02 + arg0->f04 * arg1->f04) / 0x1000;
    if (local_Cf > 0x7fff) {
        local_8f[0] = 0x7fff;
    } else if (local_Cf < -0x8000) {
        local_8f[0] = 0x8000;
    } else {
        local_8f[0] = local_Cf;
    }
    local_10d = (arg0->f06 * arg1->f00 + arg0->f08 * arg1->f02 + arg0->f0A * arg1->f04) / 0x1000;
    if (local_10d > 0x7fff) {
        local_8f[1] = 0x7fff;
    } else if (local_10d < -0x8000) {
        local_8f[1] = 0x8000;
    } else {
        local_8f[1] = local_10d;
    }
    local_14i = (arg0->f0C * arg1->f00 + arg0->f0E * arg1->f02 + arg0->f10 * arg1->f04) / 0x1000;
    if (local_14i > 0x7fff) {
        local_4i = 0x7fff;
    } else if (local_14i < -0x8000) {
        local_4i = 0x8000;
    } else {
        local_4i = local_14i;
    }
    *(Block8 *)arg2 = *(Block8 *)local_8f;
    return arg2;
}

/* WHAT IT DOES: Moves a number of 64 bits to the right.
 * HOW: For 1 to 32 places the two halves are turned in opposite ways and joined with an or; above 32 the
 *      upper half alone is moved. Hand-written assembly in the original.
 * Entry: arg0 = the lower half; arg1 = the upper half; arg2 = how many places
 * Exit: returns the result; arg0 itself for 0 places */
/* @draft 0x0065ECC2 ff7 func_0065ECC2 */
int func_0065ECC2(int arg0, int arg1, u32 arg2)
{
    int local_Cf;
    int local_8c;

    if (!arg2) {
        return arg0;
    }
    if (arg2 > 32) {
        arg2 -= 32;
        return arg1 >> arg2;
    }
    local_Cf = 32 - arg2;
    local_8c = ((u32)arg0 >> (local_Cf & 31) | arg0 << (-local_Cf & 31)) | (arg1 << (arg2 & 31) | (u32)arg1 >> (-(int)arg2 & 31));
    return local_8c;
}

/* @draft 0x0065ED27 ff7 func_0065ED27 */
S_0065ED27_10 *func_0065ED27(S_0065ED27_8 *arg0, S_0065ED27_C *arg1, S_0065ED27_10 *arg2)
{
    float local_Cb;
    float local_8;
    float local_4i;

    local_Cb = (float)arg1->f00;
    local_8 = (float)arg1->f04;
    local_4i = (float)arg1->f08;
    arg2->f00 = (int)(((float)arg0->f00 * local_Cb + (float)arg0->f02 * local_8 + (float)arg0->f04 * local_4i) / 4096.0);
    arg2->f04 = (int)(((float)arg0->f06 * local_Cb + (float)arg0->f08 * local_8 + (float)arg0->f0A * local_4i) / 4096.0);
    arg2->f08 = (int)(((float)arg0->f0C * local_Cb + (float)arg0->f0E * local_8 + (float)arg0->f10 * local_4i) / 4096.0);
    return arg2;
}

/* @draft 0x0065EE1B ff7 func_0065EE1B */
S_0065EE1B_8 *func_0065EE1B(S_0065EE1B_8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9)
{
    arg0->f00 = arg1;
    arg0->f02 = arg2;
    arg0->f04 = arg3;
    arg0->f06 = arg4;
    arg0->f08 = arg5;
    arg0->f0A = arg6;
    arg0->f0C = arg7;
    arg0->f0E = arg8;
    arg0->f10 = arg9;
    return arg0;
}

/* @draft 0x0065EE85 ff7 func_0065EE85 */
S_0065EE85_8 *func_0065EE85(S_0065EE85_8 *arg0, S_0065EE85_C *arg1)
{
    arg0->f00 = arg1->f00;
    arg0->f02 = arg1->f02;
    arg0->f04 = arg1->f04;
    arg0->f06 = arg1->f06;
    arg0->f08 = arg1->f08;
    arg0->f0A = arg1->f0A;
    arg0->f0C = arg1->f0C;
    arg0->f0E = arg1->f0E;
    arg0->f10 = arg1->f10;
    return arg0;
}

/* @draft 0x0065EF09 ff7 func_0065EF09 */
S_0065EE1B_8 *func_0065EF09(S_0065EE1B_8 *arg0, int arg1, int arg2, int arg3)
{
    arg0->f12 = arg1;
    arg0->f16 = arg2;
    arg0->f1A = arg3;
    return arg0;
}

/* @draft 0x0065EF2C ff7 func_0065EF2C */
S_0065EE85_8 *func_0065EF2C(S_0065EE85_8 *arg0, S_0065EF2C_C *arg1)
{
    arg0->f12 = arg1->f00;
    arg0->f16 = arg1->f04;
    arg0->f1A = arg1->f08;
    return arg0;
}

/* @draft 0x0065EF57 ff7 func_0065EF57 */
S_0065EE1B_8 *func_0065EF57(S_0065EE1B_8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, int arg10, int arg11, int arg12)
{
    func_0065EE1B(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    func_0065EF09(arg0, arg10, arg11, arg12);
    return arg0;
}

/* @draft 0x0065EFB0 ff7 func_0065EFB0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0065EFB0(s16 arg0, S_0065EE1B_8 *arg1)
{
    s16 local_8a;
    s16 local_4i;

    local_8a = (int)(sin((float)arg0 * 3.1415927f / 2048.0) * 4096.0);
    local_4i = (int)(cos((float)arg0 * 3.1415927f / 2048.0) * 4096.0);
    func_0065EE1B(arg1, 0x1000, 0, 0, 0, local_4i, -local_8a, 0, local_8a, local_4i);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065F03D ff7 func_0065F03D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0065F03D(s16 arg0, S_0065EE1B_8 *arg1)
{
    s16 local_8a;
    s16 local_4i;

    local_8a = (int)(sin((float)arg0 * 3.1415927f / 2048.0) * 4096.0);
    local_4i = (int)(cos((float)arg0 * 3.1415927f / 2048.0) * 4096.0);
    func_0065EE1B(arg1, local_4i, 0, local_8a, 0, 0x1000, 0, -local_8a, 0, local_4i);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065F0CA ff7 func_0065F0CA */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0065F0CA(s16 arg0, S_0065EE1B_8 *arg1)
{
    s16 local_8a;
    s16 local_4i;

    local_8a = (int)(sin((float)arg0 * 3.1415927f / 2048.0) * 4096.0);
    local_4i = (int)(cos((float)arg0 * 3.1415927f / 2048.0) * 4096.0);
    func_0065EE1B(arg1, local_4i, local_8a, 0, -local_8a, local_4i, 0, 0, 0, 0x1000);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065F157 ff7 func_0065F157 */
s16 *func_0065F157(S_0065F157_8 *arg0, s16 *arg1)
{
    int local_80h[8];
    int local_60d[8];
    int local_40a[8];
    int local_20m[8];

    func_0065EFB0(arg0->f00, (S_0065EE1B_8 *)(int)local_20m);
    func_0065F03D(arg0->f02, (S_0065EE1B_8 *)(int)local_60d);
    func_0065F0CA(-arg0->f04, (S_0065EE1B_8 *)(int)local_80h);
    func_0065E820((S_0065EA66_8 *)(int)local_20m, (S_0065F2B5_C *)(int)local_60d, (s16 *)(int)local_40a);
    func_0065E820((S_0065EA66_8 *)(int)local_40a, (S_0065F2B5_C *)(int)local_80h, arg1);
    return arg1;
}

/* @draft 0x0065F1CC ff7 func_0065F1CC */
s16 *func_0065F1CC(S_0065F1CC_8 *arg0, s16 *arg1)
{
    int local_80h[8];
    int local_60d[8];
    int local_40a[8];
    int local_20m[8];

    func_0065EFB0(arg0->f00, (S_0065EE1B_8 *)(int)local_20m);
    func_0065F03D(arg0->f02, (S_0065EE1B_8 *)(int)local_60d);
    func_0065F0CA(arg0->f04, (S_0065EE1B_8 *)(int)local_80h);
    func_0065E820((S_0065EA66_8 *)(int)local_60d, (S_0065F2B5_C *)(int)local_20m, (s16 *)(int)local_40a);
    func_0065E820((S_0065EA66_8 *)(int)local_40a, (S_0065F2B5_C *)(int)local_80h, arg1);
    return arg1;
}

/* @draft 0x0065F23F ff7 func_0065F23F */
S_0065F23F_8 *func_0065F23F(S_0065F23F_8 *arg0)
{
    arg0->f00 = 0x1000;
    arg0->f02 = 0;
    arg0->f04 = 0;
    arg0->f06 = 0;
    arg0->f08 = 0x1000;
    arg0->f0A = 0;
    arg0->f0C = 0;
    arg0->f0E = 0;
    arg0->f10 = 0x1000;
    arg0->f12 = 0;
    arg0->f16 = 0;
    arg0->f1A = 0;
    return arg0;
}

/* @draft 0x0065F2B5 ff7 func_0065F2B5 */
S_0065EE85_8 *func_0065F2B5(S_0065EA66_8 *arg0, S_0065F2B5_C *arg1, S_0065EE85_8 *arg2)
{
    s16 local_38h[2];
    s16 local_34e;
    int local_30a[4];
    int local_20m[8];

    func_0065E820(arg0, arg1, (s16 *)(int)local_20m);
    local_38h[0] = arg1->f12;
    local_38h[1] = arg1->f16;
    local_34e = arg1->f1A;
    func_0065EA66(arg0, (S_0065EA66_C *)(int)local_38h, (int)local_30a);
    func_0065EE85(arg2, (S_0065EE85_C *)(int)local_20m);
    func_0065EF2C(arg2, (S_0065EF2C_C *)(int)local_30a);
    return arg2;
}

/* WHAT IT DOES: Makes a matrix from three angles: the turn about y, times that about x, times that about z.
 * HOW: Works out the six sines and cosines first and then the nine sums of their products.
 * Entry: arg0 = the angles; arg1 = the matrix
 * Exit: the nine words of the turn are set, the others are left as they were */
/* @implements 0x0065F32B ff7 func_0065F32B */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0065F32B(S_0065F32B_8 *arg0, S_0065F32B_C *arg1)
{
    float local_18c;
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    float local_4i;

    local_Cj = sinf(*(float *)&arg0->f00);
    local_4i = cosf(*(float *)&arg0->f00);
    local_14p = sinf(*(float *)&arg0->f04);
    local_8h = cosf(*(float *)&arg0->f04);
    local_18c = sinf(*(float *)&arg0->f08);
    local_10a = cosf(*(float *)&arg0->f08);
    arg1->f00 = local_8h * local_10a + local_Cj * local_14p * local_18c;
    arg1->f04 = -local_8h * local_18c + local_10a * local_Cj * local_14p;
    arg1->f08 = local_4i * local_14p;
    arg1->f10 = local_4i * local_18c;
    arg1->f14 = local_4i * local_10a;
    arg1->f18 = -local_Cj;
    arg1->f20 = -local_10a * local_14p + local_8h * local_Cj * local_18c;
    arg1->f24 = local_14p * local_18c + local_8h * local_10a * local_Cj;
    arg1->f28 = local_4i * local_8h;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a matrix from three angles: the turn about x, times that about y, times that about z.
 * HOW: Works out the six sines and cosines first and then the nine sums of their products.
 * Entry: arg0 = the angles; arg1 = the matrix
 * Exit: the nine words of the turn are set, the others are left as they were */
/* @implements 0x0065F457 ff7 func_0065F457 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0065F457(S_0065F457_8 *arg0, S_0065F457_C *arg1)
{
    float local_18c;
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    float local_4i;

    local_Cj = sinf(*(float *)&arg0->f00);
    local_4i = cosf(*(float *)&arg0->f00);
    local_14p = sinf(*(float *)&arg0->f04);
    local_8h = cosf(*(float *)&arg0->f04);
    local_18c = sinf(*(float *)&arg0->f08);
    local_10a = cosf(*(float *)&arg0->f08);
    arg1->f00 = local_8h * local_10a;
    arg1->f04 = -local_8h * local_18c;
    arg1->f08 = *(int *)&local_14p;
    arg1->f10 = local_4i * local_18c + local_10a * local_Cj * local_14p;
    arg1->f14 = local_4i * local_10a - local_Cj * local_14p * local_18c;
    arg1->f18 = -local_8h * local_Cj;
    arg1->f20 = local_Cj * local_18c - local_4i * local_10a * local_14p;
    arg1->f24 = local_10a * local_Cj + local_4i * local_14p * local_18c;
    arg1->f28 = local_4i * local_8h;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
