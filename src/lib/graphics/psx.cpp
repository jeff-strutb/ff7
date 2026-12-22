#include "game.h"

/* @draft 0x00660AC0 ff7 func_00660AC0 */
P_00A21A58 *func_00660AC0(int arg0)
{
    return (P_00A21A58 *)(arg0 + (int)D_00D7EAF8);
}

/* @draft 0x00660ACD ff7 func_00660ACD */
S_00663133_8 *func_00660ACD(void)
{
    return (S_00663133_8 *)((int)D_00900AD0 + 16);
}

/* @draft 0x00660ADA ff7 func_00660ADA */
int func_00660ADA(void)
{
    return D_00900AD0->f50;
}

/* @draft 0x00660AE7 ff7 func_00660AE7 */
float func_00660AE7(void)
{
    return D_00900AD0->f54;
}

/* @draft 0x00660AF4 ff7 func_00660AF4 */
float func_00660AF4(void)
{
    return D_00900AD0->f58;
}

/* @draft 0x00660B01 ff7 func_00660B01 */
float func_00660B01(s16 arg0)
{
    return (float)arg0;
}

/* @draft 0x00660B13 ff7 func_00660B13 */
void func_00660B13(P_009E5084 *arg0, S_00660B13_C *arg1)
{
    arg1->f00 = func_00660B01(arg0->f00);
    arg1->f04 = func_00660B01(arg0->f02);
    arg1->f08 = func_00660B01(arg0->f04);
}

/* @draft 0x00660B58 ff7 func_00660B58 */
void func_00660B58(P_009E5084 *arg0, S_00660B58_C *arg1)
{
    arg1->f00 = (float)arg0->f00;
    arg1->f04 = (float)arg0->f02;
    arg1->f08 = (float)arg0->f04;
}

/* @draft 0x00660B99 ff7 func_00660B99 */
float func_00660B99(int arg0)
{
    return (float)arg0;
}

/* @draft 0x00660BA1 ff7 func_00660BA1 */
void func_00660BA1(P_00A21A58 *arg0, S_00660BA1_C *arg1)
{
    arg1->f00 = func_00660B99(arg0->f00);
    arg1->f04 = func_00660B99(arg0->f04);
    arg1->f08 = func_00660B99(arg0->f08);
}

/* @draft 0x00660BE3 ff7 func_00660BE3 */
void func_00660BE3(P_00A97BB4 *arg0, S_00660BE3_C *arg1)
{
    arg1->f00 = (float)arg0->f00 / 4096.0f;
    arg1->f04 = (float)arg0->f04 / 4096.0f;
    arg1->f08 = (float)arg0->f08 / 4096.0f;
}

/* @draft 0x00660C1C ff7 func_00660C1C */
void func_00660C1C(P_00A21A58 *arg0, S_00660C1C_C *arg1)
{
    arg0->f00 = (int)(arg1->f00 * 4096.0f);
    arg0->f04 = (int)(arg1->f04 * 4096.0f);
    arg0->f08 = (int)(arg1->f08 * 4096.0f);
}

/* @draft 0x00660C64 ff7 func_00660C64 */
void func_00660C64(S_00660C64_8 *arg0, S_00660BA1_C *arg1)
{
    arg0->f00 = (int)arg1->f00;
    arg0->f04 = (int)arg1->f04;
    arg0->f08 = (int)arg1->f08;
}

/* @draft 0x00660C9A ff7 func_00660C9A */
float func_00660C9A(int arg0)
{
    return (float)arg0 / 1.0f;
}

/* @draft 0x00660CA8 ff7 func_00660CA8 */
int func_00660CA8(float arg0)
{
    return (int)(arg0 * 1.0f);
}

/* @draft 0x00660CBB ff7 func_00660CBB */
void func_00660CBB(S_005D2B8F_C *arg0, S_00660CBB_C *arg1)
{
    arg1->f00 = (float)arg0->f00 / 4096.0f;
    arg1->f04 = (float)arg0->f02 / 4096.0f;
    arg1->f08 = (float)arg0->f04 / 4096.0f;
    arg1->f0C = 0;
    arg1->f10 = (float)arg0->f06 / 4096.0f;
    arg1->f14 = (float)arg0->f08 / 4096.0f;
    arg1->f18 = (float)arg0->f0A / 4096.0f;
    arg1->f1C = 0;
    arg1->f20 = (float)arg0->f0C / 4096.0f;
    arg1->f24 = (float)arg0->f0E / 4096.0f;
    arg1->f28 = (float)arg0->f10 / 4096.0f;
    arg1->f2C = 0;
    arg1->f30 = func_00660C9A(arg0->f12);
    arg1->f34 = func_00660C9A(arg0->f16);
    arg1->f38 = func_00660C9A(arg0->f1A);
    arg1->f3C = 0x3f800000;
}

/* @draft 0x00660E0B ff7 func_00660E0B */
void func_00660E0B(S_00660E0B_8 *arg0, S_00660E0B_C *arg1)
{
    arg0->f00 = (int)(arg1->f00 * 4096.0f);
    arg0->f02 = (int)(arg1->f04 * 4096.0f);
    arg0->f04 = (int)(arg1->f08 * 4096.0f);
    arg0->f06 = (int)(arg1->f10 * 4096.0f);
    arg0->f08 = (int)(arg1->f14 * 4096.0f);
    arg0->f0A = (int)(arg1->f18 * 4096.0f);
    arg0->f0C = (int)(arg1->f20 * 4096.0f);
    arg0->f0E = (int)(arg1->f24 * 4096.0f);
    arg0->f10 = (int)(arg1->f28 * 4096.0f);
    arg0->f12 = ((int (*)(int))func_00660CA8)(arg1->f30);
    arg0->f16 = ((int (*)(int))func_00660CA8)(arg1->f34);
    arg0->f1A = ((int (*)(int))func_00660CA8)(arg1->f38);
}

/* @draft 0x00660F25 ff7 func_00660F25 */
void func_00660F25(S_00663133_8 *arg0, S_00660F25_C *arg1)
{
    arg1->f00 = (float)arg0->f00 / 4096.0f;
    arg1->f04 = (float)arg0->f02 / 4096.0f;
    arg1->f08 = (float)arg0->f04 / 4096.0f;
    arg1->f10 = (float)arg0->f06 / 4096.0f;
    arg1->f14 = (float)arg0->f08 / 4096.0f;
    arg1->f18 = (float)arg0->f0A / 4096.0f;
    arg1->f20 = (float)arg0->f0C / 4096.0f;
    arg1->f24 = (float)arg0->f0E / 4096.0f;
    arg1->f28 = (float)arg0->f10 / 4096.0f;
    arg1->f0C = func_00660C9A(arg0->f12);
    arg1->f1C = func_00660C9A(arg0->f16);
    arg1->f2C = func_00660C9A(arg0->f1A);
    arg1->f30 = 0;
    arg1->f34 = 0;
    arg1->f38 = 0;
    arg1->f3C = 0x3f800000;
}

/* @draft 0x00661075 ff7 func_00661075 */
void func_00661075(S_00660E0B_8 *arg0, S_00661075_C *arg1)
{
    arg0->f00 = (int)(arg1->f00 * 4096.0f);
    arg0->f02 = (int)(arg1->f04 * 4096.0f);
    arg0->f04 = (int)(arg1->f08 * 4096.0f);
    arg0->f06 = (int)(arg1->f10 * 4096.0f);
    arg0->f08 = (int)(arg1->f14 * 4096.0f);
    arg0->f0A = (int)(arg1->f18 * 4096.0f);
    arg0->f0C = (int)(arg1->f20 * 4096.0f);
    arg0->f0E = (int)(arg1->f24 * 4096.0f);
    arg0->f10 = (int)(arg1->f28 * 4096.0f);
    arg0->f12 = ((int (*)(int))func_00660CA8)(arg1->f0C);
    arg0->f16 = ((int (*)(int))func_00660CA8)(arg1->f1C);
    arg0->f1A = ((int (*)(int))func_00660CA8)(arg1->f2C);
}

/* @draft 0x0066118F ff7 func_0066118F */
void func_0066118F(S_00663133_8 *arg0, S_0066118F_C *arg1)
{
    arg0->f00 = (int)(arg1->f00 * 4096.0f);
    arg0->f02 = (int)(arg1->f10 * 4096.0f);
    arg0->f04 = (int)(arg1->f20 * 4096.0f);
    arg0->f06 = (int)(arg1->f04 * 4096.0f);
    arg0->f08 = (int)(arg1->f14 * 4096.0f);
    arg0->f0A = (int)(arg1->f24 * 4096.0f);
    arg0->f0C = (int)(arg1->f08 * 4096.0f);
    arg0->f0E = (int)(arg1->f18 * 4096.0f);
    arg0->f10 = (int)(arg1->f28 * 4096.0f);
    arg0->f12 = ((int (*)(int))func_00660CA8)(arg1->f30);
    arg0->f16 = ((int (*)(int))func_00660CA8)(arg1->f34);
    arg0->f1A = ((int (*)(int))func_00660CA8)(arg1->f38);
}

/* @draft 0x006612A9 ff7 func_006612A9 */
void func_006612A9(S_00663133_8 *arg0, S_006612A9_C *arg1)
{
    arg1->f00 = (float)arg0->f00 / 4096.0f;
    arg1->f04 = (float)arg0->f06 / 4096.0f;
    arg1->f08 = (float)arg0->f0C / 4096.0f;
    arg1->f0C = 0;
    arg1->f10 = (float)arg0->f02 / 4096.0f;
    arg1->f14 = (float)arg0->f08 / 4096.0f;
    arg1->f18 = (float)arg0->f0E / 4096.0f;
    arg1->f1C = 0;
    arg1->f20 = (float)arg0->f04 / 4096.0f;
    arg1->f24 = (float)arg0->f0A / 4096.0f;
    arg1->f28 = (float)arg0->f10 / 4096.0f;
    arg1->f2C = 0;
    arg1->f30 = func_00660C9A(arg0->f12);
    arg1->f34 = func_00660C9A(arg0->f16);
    arg1->f38 = func_00660C9A(arg0->f1A);
    arg1->f3C = 0x3f800000;
}

/* @draft 0x006613F9 ff7 func_006613F9 */
void func_006613F9(S_006613F9_8 *arg0)
{
    func_0065FBC2(30, (int)arg0);
    arg0->f00 = 0x1000;
    arg0->f08 = 0x1000;
    arg0->f10 = 0x1000;
}

/* @draft 0x00661426 ff7 func_00661426 */
void func_00661426(int arg0)
{
    D_00900AD0->f48 = arg0;
}

/* @draft 0x00661436 ff7 func_00661436 */
void func_00661436(int arg0, int arg1)
{
    D_00900AD0->f30 = arg0;
    D_00900AD0->f34 = arg1;
    D_00900AD0->f38 = (float)arg0;
    D_00900AD0->f3C = (float)arg1;
}

/* @draft 0x0066146A ff7 func_0066146A */
void func_0066146A(int arg0, ...)
{
    *(Block8 *)((char *)D_00900AD0 + 8) = *(Block8 *)&arg0;
}

/* WHAT IT DOES: gives the distance of the view plane for an opening angle. Nothing is known to
 *      reach it.
 * HOW: It is arg0 divided by twice the tangent of half the angle.
 * Entry: arg0 the size of the view, arg1 the angle in degrees.
 * Exit: the distance. */
/* @implements 0x00661480 ff7 func_00661480 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
double func_00661480(double arg0, double arg1)
{
    return arg0 / (tan(func_006798F4(arg1) / 2.0) * 2.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: gives the opening angle for a distance of the view plane.
 * HOW: It is twice the arc tangent of arg0 over twice the distance, turned into degrees.
 * Entry: arg0 the size of the view, arg1 the distance.
 * Exit: the angle in degrees. */
/* @implements 0x006614AE ff7 func_006614AE */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
float func_006614AE(double arg0, double arg1)
{
    return func_00679908(atan(arg0 / (2.0 * arg1)) * 2.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: sets the distance of the view plane and makes the projection that belongs to it.
 * HOW: The angle for the distance is worked out by func_006614AE from the size kept at +8 of the
 *      record and stored in f99C, then func_0067C37E builds the matrix.
 * Entry: arg0 the distance, as a whole number.
 * Exit: D_00900AD0->f00 is the distance, or 1 when arg0 is 0 or there is no graphics record. */
/* @implements 0x006614DC ff7 func_006614DC */
void func_006614DC(int arg0)
{
    S_0040AA70_m8 *local_8a;
    int local_4i;

    D_00900AD0->f00 = (float)arg0;
    local_4i = 1;
    if (arg0) {
        local_8a = func_00675C8B();
        if (local_8a) {
            local_8a->f99C = func_006614AE(*(double *)((char *)D_00900AD0 + 8), D_00900AD0->f00);
            func_0067C37E(*(int *)((char *)local_8a + 0x99c), local_8a->f9A0, *(int *)((char *)local_8a + 0x9a4), *(int *)((char *)local_8a + 0x9a8), *(int *)((char *)local_8a + 0x9ac), (float)(int)local_8a->f850, (float)(int)local_8a->f854, local_8a);
            local_4i = 0;
        }
    }
    if (local_4i) {
        D_00900AD0->f00 = 1.0f;
    }
}

/* @draft 0x006615B1 ff7 func_006615B1 */
void func_006615B1(int *arg0, int *arg1)
{
    *arg0 = D_00900AD0->f30;
    *arg1 = D_00900AD0->f34;
}

/* @draft 0x006615D2 ff7 func_006615D2 */
int func_006615D2(void)
{
    return (int)D_00900AD0->f00;
}

/* @draft 0x006615E3 ff7 func_006615E3 */
void func_006615E3(int arg0, int arg1)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i) {
        D_00900AD0->f40 = arg0;
        D_00900AD0->f44 = arg1;
        local_4i->f9A8 = (float)arg0;
        local_4i->f9AC = (float)arg1;
    }
}

/* @draft 0x00661628 ff7 func_00661628 */
void func_00661628(int arg0, int arg1)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i) {
        func_006615E3(arg0, arg1);
        func_0067C37E(*(int *)((char *)local_4i + 0x99c), local_4i->f9A0, *(int *)((char *)local_4i + 0x9a4), *(int *)((char *)local_4i + 0x9a8), *(int *)((char *)local_4i + 0x9ac), (float)(int)local_4i->f850, (float)(int)local_4i->f854, local_4i);
    }
}

/* @draft 0x006616A6 ff7 func_006616A6 */
void func_006616A6(int *arg0, int *arg1)
{
    *arg0 = D_00900AD0->f40;
    *arg1 = D_00900AD0->f44;
}

/* @draft 0x006616C7 ff7 func_006616C7 */
S_006616C7_10 *func_006616C7(S_005D2B8F_C *arg0, P_009E5084 *arg1, S_006616C7_10 *arg2)
{
    int local_58h[3];
    int local_4Cf[16];
    float local_Cf;
    float local_8f;
    float local_4i;

    func_00660B58(arg1, (S_00660B58_C *)(int)local_58h);
    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)local_4Cf);
        func_0066C9EE((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    } else {
        func_00660CBB(arg0, (S_00660CBB_C *)(int)local_4Cf);
        func_0066C846((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    }
    arg2->f00 = (int)local_Cf;
    arg2->f04 = (int)local_8f;
    arg2->f08 = (int)local_4i;
    return arg2;
}

/* @draft 0x00661763 ff7 func_00661763 */
S_00661763_10 *func_00661763(S_005D2B8F_C *arg0, P_00A21A58 *arg1, S_00661763_10 *arg2)
{
    int local_58h[3];
    int local_4Cf[16];
    float local_Cf;
    float local_8f;
    float local_4i;

    func_00660BA1(arg1, (S_00660BA1_C *)(int)local_58h);
    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)local_4Cf);
        func_0066C9EE((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    } else {
        func_00660CBB(arg0, (S_00660CBB_C *)(int)local_4Cf);
        func_0066C846((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    }
    arg2->f00 = (int)local_Cf;
    arg2->f04 = (int)local_8f;
    arg2->f08 = (int)local_4i;
    return arg2;
}

/* @draft 0x006617FF ff7 func_006617FF */
P_00BADF18 *func_006617FF(S_005D2B8F_C *arg0, P_009E5084 *arg1, P_00BADF18 *arg2)
{
    int local_58h[3];
    int local_4Cf[16];
    float local_Cf;
    float local_8f;
    float local_4i;

    func_00660B58(arg1, (S_00660B58_C *)(int)local_58h);
    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)local_4Cf);
        func_0066C9EE((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    } else {
        func_00660CBB(arg0, (S_00660CBB_C *)(int)local_4Cf);
        func_0066C846((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    }
    arg2->f00 = (int)local_Cf;
    arg2->f02 = (int)local_8f;
    arg2->f04 = (int)local_4i;
    return arg2;
}

/* @draft 0x0066189E ff7 func_0066189E */
P_00A21A58 *func_0066189E(P_009E5084 *arg0, P_00A21A58 *arg1)
{
    int local_58h[3];
    int local_4Cf[16];
    float local_Cf;
    float local_8f;
    float local_4i;

    func_00660B13(arg0, (S_00660B13_C *)(int)local_58h);
    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)((int)D_00900AD0 + 16), (S_00660F25_C *)(int)local_4Cf);
        func_0066C9EE((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    } else {
        func_00660CBB((S_005D2B8F_C *)((int)D_00900AD0 + 16), (S_00660CBB_C *)(int)local_4Cf);
        func_0066C846((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    }
    arg1->f00 = (int)local_Cf;
    arg1->f04 = (int)local_8f;
    arg1->f08 = (int)local_4i;
    return arg1;
}

/* @draft 0x00661945 ff7 func_00661945 */
S_00660E0B_8 *func_00661945(S_005D2B8F_C *arg0, char *arg1, S_00660E0B_8 *arg2)
{
    int local_C0o[16];
    int local_80o[16];
    int local_40m[16];

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)local_C0o);
        func_00660F25((S_00663133_8 *)arg1, (S_00660F25_C *)(int)local_80o);
        func_0066C3F4((int)local_C0o, (int)local_80o, (int)local_40m);
        func_00661075(arg2, (S_00661075_C *)(int)local_40m);
    } else {
        func_00660CBB(arg0, (S_00660CBB_C *)(int)local_C0o);
        func_00660CBB((S_005D2B8F_C *)arg1, (S_00660CBB_C *)(int)local_80o);
        func_0066C3F4((int)local_C0o, (int)local_80o, (int)local_40m);
        func_00660E0B(arg2, (S_00660E0B_C *)(int)local_40m);
    }
    return arg2;
}

/* @draft 0x006619F6 ff7 func_006619F6 */
S_00663133_8 *func_006619F6(S_00663133_8 *arg0, S_005D2B8F_C *arg1)
{
    int local_C0c[16];
    int local_80g[16];
    int local_40i[3];
    float local_34g;
    int unused_30p[3];
    float local_24e;
    int unused_20m[3];
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    int unused_4m;

    if (D_00900AD0->f48) {
        func_00660F25(arg0, (S_00660F25_C *)(int)local_C0c);
        func_00660F25((S_00663133_8 *)arg1, (S_00660F25_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_34g = (float)arg0->f12;
        local_24e = (float)arg0->f16;
        local_14p = (float)arg0->f1A;
        func_00661075((S_00660E0B_8 *)arg0, (S_00661075_C *)(int)local_40i);
    } else {
        func_00660CBB((S_005D2B8F_C *)arg0, (S_00660CBB_C *)(int)local_C0c);
        func_00660CBB(arg1, (S_00660CBB_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_10a = (float)arg0->f12;
        local_Cj = (float)arg0->f16;
        local_8h = (float)arg0->f1A;
        func_00660E0B((S_00660E0B_8 *)arg0, (S_00660E0B_C *)(int)local_40i);
    }
    return arg0;
}

/* @draft 0x00661AF5 ff7 func_00661AF5 */
S_00663133_8 *func_00661AF5(S_005D2B8F_C *arg0, S_005D2B8F_C *arg1, S_00663133_8 *arg2)
{
    int local_C0c[16];
    int local_80g[16];
    int local_40i[3];
    float local_34g;
    int unused_30p[3];
    float local_24e;
    int unused_20m[3];
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    int unused_4m;

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)local_C0c);
        func_00660F25((S_00663133_8 *)arg1, (S_00660F25_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_34g = (float)arg2->f12;
        local_24e = (float)arg2->f16;
        local_14p = (float)arg2->f1A;
        func_00661075((S_00660E0B_8 *)arg2, (S_00661075_C *)(int)local_40i);
    } else {
        func_00660CBB(arg0, (S_00660CBB_C *)(int)local_C0c);
        func_00660CBB(arg1, (S_00660CBB_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_10a = (float)arg2->f12;
        local_Cj = (float)arg2->f16;
        local_8h = (float)arg2->f1A;
        func_00660E0B((S_00660E0B_8 *)arg2, (S_00660E0B_C *)(int)local_40i);
    }
    return arg2;
}

/* @draft 0x00661BF4 ff7 func_00661BF4 */
S_00660E0B_8 *func_00661BF4(S_005D2B8F_C *arg0, S_00660E0B_8 *arg1)
{
    int local_C0c[16];
    int local_80g[16];
    int local_40i[3];
    float local_34g;
    int unused_30p[3];
    float local_24e;
    int unused_20m[3];
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    int unused_4m;

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)local_C0c);
        func_00660F25((S_00663133_8 *)arg1, (S_00660F25_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_34g = (float)arg1->f12;
        local_24e = (float)arg1->f16;
        local_14p = (float)arg1->f1A;
        func_00661075(arg1, (S_00661075_C *)(int)local_40i);
    } else {
        func_00660CBB(arg0, (S_00660CBB_C *)(int)local_C0c);
        func_00660CBB((S_005D2B8F_C *)arg1, (S_00660CBB_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_10a = (float)arg1->f12;
        local_Cj = (float)arg1->f16;
        local_8h = (float)arg1->f1A;
        func_00660E0B(arg1, (S_00660E0B_C *)(int)local_40i);
    }
    return arg1;
}

/* @draft 0x00661CF3 ff7 func_00661CF3 */
S_005D2B8F_C *func_00661CF3(S_005D2B8F_C *arg0)
{
    int local_C0c[16];
    int local_80g[16];
    int local_40i[3];
    float local_34g;
    int unused_30p[3];
    float local_24e;
    int unused_20m[3];
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    int unused_4m;

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)((int)D_00900AD0 + 16), (S_00660F25_C *)(int)local_C0c);
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_34g = (float)arg0->f12;
        local_24e = (float)arg0->f16;
        local_14p = (float)arg0->f1A;
        func_00661075((S_00660E0B_8 *)arg0, (S_00661075_C *)(int)local_40i);
    } else {
        func_00660CBB((S_005D2B8F_C *)((int)D_00900AD0 + 16), (S_00660CBB_C *)(int)local_C0c);
        func_00660CBB(arg0, (S_00660CBB_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_10a = (float)arg0->f12;
        local_Cj = (float)arg0->f16;
        local_8h = (float)arg0->f1A;
        func_00660E0B((S_00660E0B_8 *)arg0, (S_00660E0B_C *)(int)local_40i);
    }
    return arg0;
}

/* @draft 0x00661DFD ff7 func_00661DFD */
S_00660E0B_8 *func_00661DFD(S_005D2B8F_C *arg0, S_00660E0B_8 *arg1)
{
    int local_C0c[16];
    int local_80g[16];
    int local_40i[3];
    float local_34g;
    int unused_30p[3];
    float local_24e;
    int unused_20m[3];
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    int unused_4m;

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)((int)D_00900AD0 + 16), (S_00660F25_C *)(int)local_C0c);
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_34g = (float)arg1->f12;
        local_24e = (float)arg1->f16;
        local_14p = (float)arg1->f1A;
        func_00661075(arg1, (S_00661075_C *)(int)local_40i);
    } else {
        func_00660CBB((S_005D2B8F_C *)((int)D_00900AD0 + 16), (S_00660CBB_C *)(int)local_C0c);
        func_00660CBB(arg0, (S_00660CBB_C *)(int)local_80g);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        local_10a = (float)arg1->f12;
        local_Cj = (float)arg1->f16;
        local_8h = (float)arg1->f1A;
        func_00660E0B(arg1, (S_00660E0B_C *)(int)local_40i);
    }
    return arg1;
}

/* @draft 0x00661F07 ff7 func_00661F07 */
void func_00661F07(void)
{
    int local_Cb;
    int local_8;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i) {
        local_Cb = func_0069E362(local_4i->f918);
        local_8 = local_Cb;
        if (local_8) {
            *(Block30 *)((char *)D_00900AD0 + 16) = *(Block30 *)local_8;
        }
    }
}

/* @draft 0x00661F59 ff7 func_00661F59 */
void func_00661F59(void)
{
    S_005EF440_m4 *local_Cb;
    S_005EF440_m4 *local_8;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i) {
        func_0069E324(local_4i->f918);
        local_Cb = func_0069E3B3(local_4i->f918);
        local_8 = local_Cb;
        if (local_8) {
            *(Block30 *)local_8 = *(Block30 *)((char *)D_00900AD0 + 16);
        }
    }
}

/* WHAT IT DOES: gives the cosine of an angle in whole numbers.
 * HOW: The angle is turned into degrees, 4096 being a full turn, and the cosine is taken in
 *      floating point.
 * Entry: arg0 the angle.
 * Exit: the cosine times 4096. */
/* @implements 0x00661FBD ff7 func_00661FBD */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00661FBD(int angle)
{
    return (int)(cos(func_006798F4((float)angle * 0.087890625f)) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00661FE7 ff7 func_00661FE7 */
void func_00661FE7(int arg0)
{
    func_00661FBD(arg0);
}

/* WHAT IT DOES: gives the sine of an angle in whole numbers.
 * HOW: The angle is turned into degrees, 4096 being a full turn, and the sine is taken in floating
 *      point.
 * Entry: arg0 the angle.
 * Exit: the sine times 4096. */
/* @implements 0x00661FF8 ff7 func_00661FF8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00661FF8(int angle)
{
    return (int)(sin(func_006798F4((float)angle * 0.087890625f)) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00662022 ff7 func_00662022 */
void func_00662022(int arg0)
{
    func_00661FF8(arg0);
}

/* WHAT IT DOES: gives the angle of a direction.
 * HOW: The arc tangent of arg0 over arg1 is taken in floating point, turned into degrees and then
 *      into the unit in which 4096 is a full turn.
 * Entry: arg0 the vertical part, arg1 the horizontal part.
 * Exit: the angle, from -2048 to 2048. */
/* @implements 0x00662033 ff7 func_00662033 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00662033(int arg0, int arg1)
{
    int local_Cg;
    double local_8i;

    local_8i = atan2(arg0, arg1);
    local_Cg = (int)(func_00679908(local_8i) * 11.377778f);
    return local_Cg;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0066206B ff7 func_0066206B */
S_005D2B8F_C *func_0066206B(int arg0, S_005D2B8F_C *arg1)
{
    int local_C0c[16];
    int local_80g[16];
    int local_40i[3];
    float local_34g;
    int unused_30p[3];
    float local_24e;
    int unused_20m[3];
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    int unused_4m;

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg1, (S_00660F25_C *)(int)local_C0c);
        func_0067B5CB((float)arg0 * 0.087890625f, (S_005EF440_m4 *)(int)local_80g);
        func_0066BFDE((int)local_80g, (int)local_C0c, (int)local_40i);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        local_34g = (float)arg1->f12;
        local_24e = (float)arg1->f16;
        local_14p = (float)arg1->f1A;
        func_00661075((S_00660E0B_8 *)arg1, (S_00661075_C *)(int)local_40i);
    } else {
        func_00660CBB(arg1, (S_00660CBB_C *)(int)local_C0c);
        func_0067B4B3((float)arg0 * 0.087890625f, (S_005EF440_m4 *)(int)local_80g);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        local_10a = (float)arg1->f12;
        local_Cj = (float)arg1->f16;
        local_8h = (float)arg1->f1A;
        func_00660E0B((S_00660E0B_8 *)arg1, (S_00660E0B_C *)(int)local_40i);
    }
    return arg1;
}

/* @draft 0x0066217C ff7 func_0066217C */
S_005D2B8F_C *func_0066217C(int arg0, S_005D2B8F_C *arg1)
{
    int local_C0c[16];
    int local_80g[16];
    int local_40i[3];
    float local_34g;
    int unused_30p[3];
    float local_24e;
    int unused_20m[3];
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    int unused_4m;

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg1, (S_00660F25_C *)(int)local_C0c);
        func_0067B629((float)arg0 * 0.087890625f, (S_005EF440_m4 *)(int)local_80g);
        func_0066BFDE((int)local_80g, (int)local_C0c, (int)local_40i);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        local_34g = (float)arg1->f12;
        local_24e = (float)arg1->f16;
        local_14p = (float)arg1->f1A;
        func_00661075((S_00660E0B_8 *)arg1, (S_00661075_C *)(int)local_40i);
    } else {
        func_00660CBB(arg1, (S_00660CBB_C *)(int)local_C0c);
        func_0067B511((float)arg0 * 0.087890625f, (S_005EF440_m4 *)(int)local_80g);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        local_10a = (float)arg1->f12;
        local_Cj = (float)arg1->f16;
        local_8h = (float)arg1->f1A;
        func_00660E0B((S_00660E0B_8 *)arg1, (S_00660E0B_C *)(int)local_40i);
    }
    return arg1;
}

/* @draft 0x0066228D ff7 func_0066228D */
S_005D2B8F_C *func_0066228D(int arg0, S_005D2B8F_C *arg1)
{
    int local_C0c[16];
    int local_80g[16];
    int local_40i[3];
    float local_34g;
    int unused_30p[3];
    float local_24e;
    int unused_20m[3];
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    int unused_4m;

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg1, (S_00660F25_C *)(int)local_C0c);
        func_0067B686((float)arg0 * 0.087890625f, (S_005EF440_m4 *)(int)local_80g);
        func_0066BFDE((int)local_80g, (int)local_C0c, (int)local_40i);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        local_34g = (float)arg1->f12;
        local_24e = (float)arg1->f16;
        local_14p = (float)arg1->f1A;
        func_00661075((S_00660E0B_8 *)arg1, (S_00661075_C *)(int)local_40i);
    } else {
        func_00660CBB(arg1, (S_00660CBB_C *)(int)local_C0c);
        func_0067B56E((float)arg0 * 0.087890625f, (S_005EF440_m4 *)(int)local_80g);
        func_0066BFDE((int)local_C0c, (int)local_80g, (int)local_40i);
        func_0066BFAC((S_005EF440_m4 *)(int)local_40i);
        local_10a = (float)arg1->f12;
        local_Cj = (float)arg1->f16;
        local_8h = (float)arg1->f1A;
        func_00660E0B((S_00660E0B_8 *)arg1, (S_00660E0B_C *)(int)local_40i);
    }
    return arg1;
}

/* @draft 0x0066239E ff7 func_0066239E */
S_00663133_8 *func_0066239E(P_00B3F1F0 *arg0, S_00663133_8 *arg1)
{
    int local_140n[16];
    int local_100l[16];
    int local_C0[16];
    int local_80e[3];
    float local_74f;
    int unused_70k[3];
    float local_64d;
    int unused_60l[3];
    float local_54o;
    float local_50p;
    float local_4Cp;
    float local_48n;
    int unused_44g;
    int local_40m[16];

    if (D_00900AD0->f48) {
        func_0067B5CB((float)arg0->f00 * 0.087890625f, (S_005EF440_m4 *)(int)local_100l);
        func_0067B629((float)arg0->f02 * 0.087890625f, (S_005EF440_m4 *)(int)local_40m);
        func_0067B686((float)arg0->f04 * 0.087890625f, (S_005EF440_m4 *)(int)local_C0);
        func_0066BFDE((int)local_100l, (int)local_40m, (int)local_140n);
        func_0066BFDE((int)local_140n, (int)local_C0, (int)local_80e);
        func_0066BFAC((S_005EF440_m4 *)(int)local_80e);
        local_74f = (float)arg1->f12;
        local_64d = (float)arg1->f16;
        local_54o = (float)arg1->f1A;
        func_00661075((S_00660E0B_8 *)arg1, (S_00661075_C *)(int)local_80e);
    } else {
        func_0067B4B3((float)arg0->f00 * 0.087890625f, (S_005EF440_m4 *)(int)local_100l);
        func_0067B511((float)arg0->f02 * 0.087890625f, (S_005EF440_m4 *)(int)local_40m);
        func_0067B56E((float)arg0->f04 * 0.087890625f, (S_005EF440_m4 *)(int)local_C0);
        func_0066BFDE((int)local_100l, (int)local_40m, (int)local_140n);
        func_0066BFDE((int)local_140n, (int)local_C0, (int)local_80e);
        func_0066BFAC((S_005EF440_m4 *)(int)local_80e);
        local_50p = (float)arg1->f12;
        local_4Cp = (float)arg1->f16;
        local_48n = (float)arg1->f1A;
        func_00660E0B((S_00660E0B_8 *)arg1, (S_00660E0B_C *)(int)local_80e);
    }
    return arg1;
}

/* @draft 0x00662598 ff7 func_00662598 */
S_005D2B8F_C *func_00662598(P_009E5084 *arg0, S_005D2B8F_C *arg1)
{
    int local_140n[16];
    int local_100l[16];
    int local_C0[16];
    int local_80e[3];
    float local_74f;
    int unused_70k[3];
    float local_64d;
    int unused_60l[3];
    float local_54o;
    float local_50p;
    float local_4Cp;
    float local_48n;
    int unused_44g;
    int local_40m[16];

    if (D_00900AD0->f48) {
        func_0067B5CB((float)arg0->f00 * 0.087890625f, (S_005EF440_m4 *)(int)local_100l);
        func_0067B629((float)arg0->f02 * 0.087890625f, (S_005EF440_m4 *)(int)local_40m);
        func_0067B686((float)arg0->f04 * 0.087890625f, (S_005EF440_m4 *)(int)local_C0);
        func_0066BFDE((int)local_40m, (int)local_100l, (int)local_140n);
        func_0066BFDE((int)local_140n, (int)local_C0, (int)local_80e);
        func_0066BFAC((S_005EF440_m4 *)(int)local_80e);
        local_74f = (float)arg1->f12;
        local_64d = (float)arg1->f16;
        local_54o = (float)arg1->f1A;
        func_00661075((S_00660E0B_8 *)arg1, (S_00661075_C *)(int)local_80e);
    } else {
        func_0067B4B3((float)arg0->f00 * 0.087890625f, (S_005EF440_m4 *)(int)local_100l);
        func_0067B511((float)arg0->f02 * 0.087890625f, (S_005EF440_m4 *)(int)local_40m);
        func_0067B56E((float)arg0->f04 * 0.087890625f, (S_005EF440_m4 *)(int)local_C0);
        func_0066BFDE((int)local_40m, (int)local_100l, (int)local_140n);
        func_0066BFDE((int)local_140n, (int)local_C0, (int)local_80e);
        func_0066BFAC((S_005EF440_m4 *)(int)local_80e);
        local_50p = (float)arg1->f12;
        local_4Cp = (float)arg1->f16;
        local_48n = (float)arg1->f1A;
        func_00660E0B((S_00660E0B_8 *)arg1, (S_00660E0B_C *)(int)local_80e);
    }
    return arg1;
}

/* @draft 0x00662792 ff7 func_00662792 */
S_00660E0B_8 *func_00662792(S_00662792_8 *arg0, S_00660E0B_8 *arg1)
{
    int local_140n[16];
    int local_100l[16];
    int local_C0[16];
    int local_80e[3];
    float local_74f;
    int unused_70k[3];
    float local_64d;
    int unused_60l[3];
    float local_54o;
    float local_50p;
    float local_4Cp;
    float local_48n;
    int unused_44g;
    int local_40m[16];

    if (D_00900AD0->f48) {
        func_0067B5CB((float)arg0->f00 * 0.087890625f, (S_005EF440_m4 *)(int)local_100l);
        func_0067B629((float)arg0->f02 * 0.087890625f, (S_005EF440_m4 *)(int)local_40m);
        func_0067B686((float)arg0->f04 * 0.087890625f, (S_005EF440_m4 *)(int)local_C0);
        func_0066BFDE((int)local_C0, (int)local_40m, (int)local_140n);
        func_0066BFDE((int)local_140n, (int)local_100l, (int)local_80e);
        func_0066BFAC((S_005EF440_m4 *)(int)local_80e);
        local_74f = (float)arg1->f12;
        local_64d = (float)arg1->f16;
        local_54o = (float)arg1->f1A;
        func_00661075(arg1, (S_00661075_C *)(int)local_80e);
    } else {
        func_0067B4B3((float)arg0->f00 * 0.087890625f, (S_005EF440_m4 *)(int)local_100l);
        func_0067B511((float)arg0->f02 * 0.087890625f, (S_005EF440_m4 *)(int)local_40m);
        func_0067B56E((float)arg0->f04 * 0.087890625f, (S_005EF440_m4 *)(int)local_C0);
        func_0066BFDE((int)local_C0, (int)local_40m, (int)local_140n);
        func_0066BFDE((int)local_140n, (int)local_100l, (int)local_80e);
        func_0066BFAC((S_005EF440_m4 *)(int)local_80e);
        local_50p = (float)arg1->f12;
        local_4Cp = (float)arg1->f16;
        local_48n = (float)arg1->f1A;
        func_00660E0B(arg1, (S_00660E0B_C *)(int)local_80e);
    }
    return arg1;
}

/* @draft 0x0066298C ff7 func_0066298C */
void func_0066298C(P_009E5084 *arg0, P_00A21A58 *arg1, int *arg2)
{
    int local_58h[3];
    int local_4Cf[16];
    float local_Cf;
    float local_8f;
    float local_4i;

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)((int)D_00900AD0 + 16), (S_00660F25_C *)(int)local_4Cf);
        func_00660B58(arg0, (S_00660B58_C *)(int)local_58h);
        func_0066C9EE((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    } else {
        func_00660CBB((S_005D2B8F_C *)((int)D_00900AD0 + 16), (S_00660CBB_C *)(int)local_4Cf);
        func_00660B58(arg0, (S_00660B58_C *)(int)local_58h);
        func_0066C846((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    }
    arg1->f00 = (int)local_Cf + D_00900AD0->f22;
    arg1->f04 = (int)local_8f + D_00900AD0->f26;
    arg1->f08 = (int)local_4i + D_00900AD0->f2A;
    *arg2 = 0;
}

/* @draft 0x00662A63 ff7 func_00662A63 */
void func_00662A63(P_009E5084 *arg0, S_00662A63_C *arg1, int *arg2)
{
    int local_58h[3];
    int local_4Cf[16];
    float local_Cf;
    float local_8f;
    float local_4i;

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)((int)D_00900AD0 + 16), (S_00660F25_C *)(int)local_4Cf);
        func_00660B58(arg0, (S_00660B58_C *)(int)local_58h);
        func_0066C9EE((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    } else {
        func_00660CBB((S_005D2B8F_C *)((int)D_00900AD0 + 16), (S_00660CBB_C *)(int)local_4Cf);
        func_00660B58(arg0, (S_00660B58_C *)(int)local_58h);
        func_0066C846((int)local_4Cf, (int)local_58h, (int)&local_Cf);
    }
    arg1->f00 = (int)local_Cf + D_00900AD0->f22;
    arg1->f02 = (int)local_8f + D_00900AD0->f26;
    arg1->f04 = (int)local_4i + D_00900AD0->f2A;
    *arg2 = 0;
}

/* @draft 0x00662B3D ff7 func_00662B3D */
int func_00662B3D(P_009E5084 *arg0, S_00662B3D_C *arg1, int *arg2, int *arg3)
{
    int local_68j[3];
    int local_5Ck[16];
    float local_1Cj;
    float local_18e;
    float local_14b;
    int local_10;
    float local_Ci;
    float local_8h;
    float local_4i;

    func_00660B58(arg0, (S_00660B58_C *)(int)local_68j);
    func_00660F25((S_00663133_8 *)((int)D_00900AD0 + 16), (S_00660F25_C *)(int)local_5Ck);
    func_0066C9EE((int)local_5Ck, (int)local_68j, (int)&local_Ci);
    local_14b = (float)D_00900AD0->f22 + local_Ci;
    local_18e = (float)D_00900AD0->f26 + local_8h;
    local_1Cj = (float)D_00900AD0->f2A + local_4i;
    if (local_1Cj != 0.0f) {
        arg1->f00 = (int)(local_14b * D_00900AD0->f00 / local_1Cj + D_00900AD0->f38);
        arg1->f02 = (int)(local_18e * D_00900AD0->f00 / local_1Cj + D_00900AD0->f3C);
        local_10 = (int)(local_1Cj * 0.25);
    } else {
        local_10 = 0;
    }
    *arg2 = 0;
    *arg3 = 0;
    return local_10;
}

/* @draft 0x00662C2F ff7 func_00662C2F */
void func_00662C2F(int arg0, int arg1, int arg2, S_00663133_8 *arg3, S_00662C2F_18 *arg4, S_00662C2F_1C *arg5)
{
    int local_98i[16];
    float local_58h;
    float local_54f;
    float local_50d;
    int local_4C[16];
    float local_Ch;
    float local_8g;
    float local_4i;

    local_Ch = (float)(arg2 * 4);
    local_4i = ((float)arg0 - D_00900AD0->f38) * local_Ch / D_00900AD0->f00;
    local_8g = ((float)arg1 - D_00900AD0->f3C) * local_Ch / D_00900AD0->f00;
    local_58h = local_4i - (float)arg3->f12;
    local_54f = local_8g - (float)arg3->f16;
    local_50d = local_Ch - (float)arg3->f1A;
    func_00660F25(arg3, (S_00660F25_C *)(int)local_4C);
    if (0) {
        func_0067CEAA((float *)(int)local_4C, (S_0067CD44_C *)(int)local_98i);
        func_0066C9EE((int)local_98i, (int)&local_58h, (int)arg4);
    } else {
        func_0067BA23((S_0067CD44_C *)(int)local_4C);
        func_0066C9EE((int)local_4C, (int)&local_58h, (int)arg4);
    }
    arg5->f00 = (int)arg4->f00;
    arg5->f02 = (int)arg4->f04;
    arg5->f04 = (int)arg4->f08;
}

/* @draft 0x00662D3E ff7 func_00662D3E */
int func_00662D3E(P_009E5084 *arg0, S_004A9F41_10 *arg1, P_00A21A58 *arg2, int *arg3)
{
    int local_70j[3];
    int local_64h[16];
    float local_24f;
    float local_20d;
    int local_1Ch;
    int local_18c;
    int local_14a;
    int local_10n[2];
    float local_8h;
    int unused_4m;

    func_006612A9((S_00663133_8 *)((int)D_00900AD0 + 16), (S_006612A9_C *)(int)local_64h);
    func_00660B58(arg0, (S_00660B58_C *)(int)local_70j);
    if (func_0067C53D((S_00428FFC_mC *)(int)local_64h, (int)local_70j, (S_0067B097_8 *)(int)local_10n, (S_0067B097_C *)(int)&local_24f)) {
        arg1->f00 = (int)local_24f;
        arg1->f02 = (int)local_20d;
        *(int *)((char *)D_00900AD0 + 84) = local_1Ch;
        *(int *)((char *)D_00900AD0 + 88) = local_18c;
        local_14a = (int)(local_8h * 0.25);
    } else {
        local_14a = 0;
    }
    arg2->f00 = 0;
    *arg3 = 0;
    return local_14a;
}

/* @draft 0x00662DEE ff7 func_00662DEE */
void func_00662DEE(u8 arg0, u8 arg1, u8 arg2)
{
    D_00900AD0->f4E = arg0;
    D_00900AD0->f4D = arg1;
    D_00900AD0->f4C = arg2;
    D_00900AD0->f4F = 255;
}

/* @draft 0x00662E1F ff7 func_00662E1F */
void func_00662E1F(int arg0, int arg1, int arg2)
{
    *(u8 *)((char *)D_00900AD0 + 82) = arg0;
    *(u8 *)((char *)D_00900AD0 + 81) = arg1;
    *(u8 *)((char *)D_00900AD0 + 80) = arg2;
    *(u8 *)((char *)D_00900AD0 + 83) = 255;
}

/* @draft 0x00662E50 ff7 func_00662E50 */
S_005D2B8F_C *func_00662E50(S_005D2B8F_C *arg0, P_00A97BB4 *arg1)
{
    float local_4Cm;
    float local_48g;
    float local_44h;
    float local_40f;
    float local_3C;
    float local_38c;
    int unused_34n;
    float local_30b;
    float local_2Cf;
    float local_28p;
    int unused_24k;
    float local_20n;
    float local_1C;
    float local_18l;
    int unused_14g[5];

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)&local_40f);
        func_00660BE3(arg1, (S_00660BE3_C *)(int)&local_4Cm);
        local_40f *= local_4Cm;
        local_30b *= local_4Cm;
        local_20n *= local_4Cm;
        local_3C *= local_48g;
        local_2Cf *= local_48g;
        local_1C *= local_48g;
        local_38c *= local_44h;
        local_28p *= local_44h;
        local_18l *= local_44h;
        func_00661075((S_00660E0B_8 *)arg0, (S_00661075_C *)(int)&local_40f);
    } else {
        func_00660CBB(arg0, (S_00660CBB_C *)(int)&local_40f);
        func_00660BE3(arg1, (S_00660BE3_C *)(int)&local_4Cm);
        local_40f *= local_4Cm;
        local_30b *= local_4Cm;
        local_20n *= local_4Cm;
        local_3C *= local_48g;
        local_2Cf *= local_48g;
        local_1C *= local_48g;
        local_38c *= local_44h;
        local_28p *= local_44h;
        local_18l *= local_44h;
        func_00660E0B((S_00660E0B_8 *)arg0, (S_00660E0B_C *)(int)&local_40f);
    }
    return arg0;
}

/* @draft 0x00662F73 ff7 func_00662F73 */
S_005D2B8F_C *func_00662F73(S_005D2B8F_C *arg0, P_00A97BB4 *arg1)
{
    float local_4Cm;
    float local_48g;
    float local_44h;
    float local_40f;
    float local_3C;
    float local_38c;
    int unused_34n;
    float local_30b;
    float local_2Cf;
    float local_28p;
    int unused_24k;
    float local_20n;
    float local_1C;
    float local_18l;
    int unused_14g[5];

    if (D_00900AD0->f48) {
        func_00660F25((S_00663133_8 *)arg0, (S_00660F25_C *)(int)&local_40f);
        func_00660BE3(arg1, (S_00660BE3_C *)(int)&local_4Cm);
        local_40f *= local_4Cm;
        local_3C *= local_4Cm;
        local_38c *= local_4Cm;
        local_30b *= local_48g;
        local_2Cf *= local_48g;
        local_28p *= local_48g;
        local_20n *= local_44h;
        local_1C *= local_44h;
        local_18l *= local_44h;
        func_00661075((S_00660E0B_8 *)arg0, (S_00661075_C *)(int)&local_40f);
    } else {
        func_00660CBB(arg0, (S_00660CBB_C *)(int)&local_40f);
        func_00660BE3(arg1, (S_00660BE3_C *)(int)&local_4Cm);
        local_40f *= local_4Cm;
        local_3C *= local_4Cm;
        local_38c *= local_4Cm;
        local_30b *= local_48g;
        local_2Cf *= local_48g;
        local_28p *= local_48g;
        local_20n *= local_44h;
        local_1C *= local_44h;
        local_18l *= local_44h;
        func_00660E0B((S_00660E0B_8 *)arg0, (S_00660E0B_C *)(int)&local_40f);
    }
    return arg0;
}

/* @draft 0x00663096 ff7 func_00663096 */
void func_00663096(S_00663096_8 *arg0)
{
    arg0->f00 = D_00900AD0->f10;
    arg0->f02 = D_00900AD0->f12;
    arg0->f04 = D_00900AD0->f14;
    arg0->f06 = D_00900AD0->f16;
    arg0->f08 = D_00900AD0->f18;
    arg0->f0A = D_00900AD0->f1A;
    arg0->f0C = D_00900AD0->f1C;
    arg0->f0E = D_00900AD0->f1E;
    arg0->f10 = D_00900AD0->f20;
}

/* @draft 0x00663133 ff7 func_00663133 */
void func_00663133(S_00663133_8 *arg0)
{
    D_00900AD0->f10 = arg0->f00;
    D_00900AD0->f12 = arg0->f02;
    D_00900AD0->f14 = arg0->f04;
    D_00900AD0->f16 = arg0->f06;
    D_00900AD0->f18 = arg0->f08;
    D_00900AD0->f1A = arg0->f0A;
    D_00900AD0->f1C = arg0->f0C;
    D_00900AD0->f1E = arg0->f0E;
    D_00900AD0->f20 = arg0->f10;
}

/* @draft 0x006631C7 ff7 func_006631C7 */
void func_006631C7(S_00660E0B_8 *arg0)
{
    D_00900AD0->f22 = arg0->f12;
    D_00900AD0->f26 = arg0->f16;
    D_00900AD0->f2A = arg0->f1A;
}

/* @draft 0x006631F6 ff7 func_006631F6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_006631F6(int arg0)
{
    return (int)sqrt((float)arg0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00663208 ff7 func_00663208 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00663208(int arg0)
{
    return (int)(sqrt((float)arg0 / 4096.0f) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00663226 ff7 func_00663226 */
S_00660E0B_8 *func_00663226(S_00660E0B_8 *arg0, S_00663226_C *arg1)
{
    arg0->f12 = arg1->f00;
    arg0->f16 = arg1->f04;
    arg0->f1A = arg1->f08;
    return arg0;
}

/* @draft 0x00663251 ff7 func_00663251 */
S_00663133_8 *func_00663251(int arg0, S_00663133_8 *arg1)
{
    s16 local_20h[2];
    s16 local_1Cj[2];
    s16 local_18e[2];
    s16 local_14p[2];
    s16 local_10o;
    int unused_Cp[3];

    *(Block30 *)local_20h = *(Block30 *)arg0;
    arg1->f00 = local_20h[0];
    arg1->f02 = local_1Cj[1];
    arg1->f04 = local_14p[0];
    arg1->f06 = local_20h[1];
    arg1->f08 = local_18e[0];
    arg1->f0A = local_14p[1];
    arg1->f0C = local_1Cj[0];
    arg1->f0E = local_18e[1];
    arg1->f10 = local_10o;
    return arg1;
}

/* @draft 0x006632D3 ff7 func_006632D3 */
S_006632D3_C *func_006632D3(int arg0, S_006632D3_C *arg1)
{
    s16 local_20h[2];
    s16 local_1Cj[2];
    s16 local_18e[2];
    s16 local_14p[2];
    s16 local_10o[4];
    int local_8i[2];

    *(Block30 *)local_20h = *(Block30 *)arg0;
    arg1->f00 = local_20h[0];
    arg1->f02 = local_1Cj[1];
    arg1->f04 = local_14p[0];
    arg1->f06 = local_20h[1];
    arg1->f08 = local_18e[0];
    arg1->f0A = local_14p[1];
    arg1->f0C = local_1Cj[0];
    arg1->f0E = local_18e[1];
    arg1->f10 = local_10o[0];
    arg1->f12 = *(int *)((char *)local_10o + 2);
    arg1->f16 = *(int *)((char *)local_10o + 6);
    arg1->f1A = *(int *)((char *)local_8i + 2);
    return arg1;
}

/* @draft 0x00663370 ff7 func_00663370 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00663370(P_00A21A58 *arg0, P_00A21A58 *arg1)
{
    float local_14i;
    float local_10d;
    float local_Cf;
    float local_8f;
    float local_4i;

    local_8f = (float)arg0->f00;
    local_10d = (float)arg0->f04;
    local_14i = (float)arg0->f08;
    local_4i = local_8f * local_8f + local_10d * local_10d + local_14i * local_14i;
    local_Cf = local_4i;
    local_Cf = sqrt(local_Cf);
    if (local_Cf > 0.0f) {
        local_Cf = 4096.0f / local_Cf;
        arg1->f00 = (int)(local_8f * local_Cf);
        arg1->f04 = (int)(local_10d * local_Cf);
        arg1->f08 = (int)(local_14i * local_Cf);
    } else {
        arg1->f00 = 0;
        arg1->f04 = 0;
        arg1->f08 = 0;
    }
    return (int)local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00663433 ff7 func_00663433 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00663433(P_00A21A58 *arg0, P_009E5084 *arg1)
{
    float local_14i;
    float local_10d;
    float local_Cf;
    float local_8f;
    float local_4i;

    local_8f = (float)arg0->f00;
    local_10d = (float)arg0->f04;
    local_14i = (float)arg0->f08;
    local_4i = local_8f * local_8f + local_10d * local_10d + local_14i * local_14i;
    local_Cf = local_4i;
    local_Cf = sqrt(local_Cf);
    if (local_Cf > 0.0f) {
        local_Cf = 1.0f / local_Cf;
        arg1->f00 = (int)(local_8f * local_Cf * 4096.0f);
        arg1->f02 = (int)(local_10d * local_Cf * 4096.0f);
        arg1->f04 = (int)(local_14i * local_Cf * 4096.0f);
    } else {
        arg1->f00 = 0;
        arg1->f02 = 0;
        arg1->f04 = 0;
    }
    return (int)local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00663508 ff7 func_00663508 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00663508(S_00663508_8 *arg0, S_00663508_C *arg1)
{
    float local_14i;
    float local_10d;
    float local_Cf;
    float local_8f;
    float local_4i;

    local_8f = (float)arg0->f00;
    local_10d = (float)arg0->f02;
    local_14i = (float)arg0->f04;
    local_4i = local_8f * local_8f + local_10d * local_10d + local_14i * local_14i;
    local_Cf = local_4i;
    local_Cf = sqrt(local_Cf);
    if (local_Cf > 0.0f) {
        local_Cf = 1.0f / local_Cf;
        arg1->f00 = (int)(local_8f * local_Cf * 4096.0f);
        arg1->f02 = (int)(local_10d * local_Cf * 4096.0f);
        arg1->f04 = (int)(local_14i * local_Cf * 4096.0f);
    } else {
        arg1->f00 = 0;
        arg1->f02 = 0;
        arg1->f04 = 0;
    }
    return (int)local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006635F2 ff7 func_006635F2 */
void func_006635F2(P_00A21A58 *arg0, P_00A21A58 *arg1, S_00660C64_8 *arg2)
{
    float local_24k;
    float local_20i;
    float local_1Cj;
    float local_18e;
    float local_14b;
    float local_10;
    float local_Ci;
    float local_8h;
    float local_4i;

    func_00660BA1(arg0, (S_00660BA1_C *)(int)&local_24k);
    func_00660BA1(arg1, (S_00660BA1_C *)(int)&local_Ci);
    local_18e = local_20i * local_4i - local_1Cj * local_8h;
    local_14b = local_1Cj * local_Ci - local_24k * local_4i;
    local_10 = local_24k * local_8h - local_20i * local_Ci;
    func_00660C64(arg2, (S_00660BA1_C *)(int)&local_18e);
}

/* @draft 0x0066365F ff7 func_0066365F */
void func_0066365F(P_00A97BB4 *arg0, P_00A97BB4 *arg1, P_00A21A58 *arg2)
{
    float local_24k;
    float local_20i;
    float local_1Cj;
    float local_18e;
    float local_14b;
    float local_10;
    float local_Ci;
    float local_8h;
    float local_4i;

    func_00660BE3(arg0, (S_00660BE3_C *)(int)&local_24k);
    func_00660BE3(arg1, (S_00660BE3_C *)(int)&local_Ci);
    local_18e = local_20i * local_4i - local_1Cj * local_8h;
    local_14b = local_1Cj * local_Ci - local_24k * local_4i;
    local_10 = local_24k * local_8h - local_20i * local_Ci;
    func_00660C1C(arg2, (S_00660C1C_C *)(int)&local_18e);
}

/* @draft 0x006636CC ff7 func_006636CC */
int func_006636CC(int arg0)
{
    return arg0;
}

/* @draft 0x006636D4 ff7 func_006636D4 */
int func_006636D4(void)
{
    return 0;
}

/* @draft 0x006636DB ff7 func_006636DB */
void func_006636DB(int arg0)
{
}

/* @draft 0x006636E0 ff7 func_006636E0 */
void func_006636E0(void)
{
}

/* @draft 0x006636E5 ff7 func_006636E5 */
void func_006636E5(void)
{
}

/* @draft 0x006636EA ff7 func_006636EA */
void func_006636EA(int arg0, int arg1)
{
}

/* @draft 0x006636EF ff7 func_006636EF */
void func_006636EF(P_009E5084 *arg0, S_00660C64_8 *arg1, int *arg2)
{
    int local_1Cl[3];
    float local_10d;
    float local_Cf;
    float local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    *arg2 = 0;
    func_00660B13(arg0, (S_00660B13_C *)(int)local_1Cl);
    func_0066C846((int)local_4i->f2FC, (int)local_1Cl, (int)&local_10d);
    local_10d += local_4i->f2FC->f30;
    local_Cf += local_4i->f2FC->f34;
    local_8f += local_4i->f2FC->f38;
    func_00660C64(arg1, (S_00660BA1_C *)(int)&local_10d);
}

/* @draft 0x0066377A ff7 func_0066377A */
void func_0066377A(S_0066377A_8 *arg0)
{
    int local_10i;
    u16 *local_Cd;
    int *local_8e;
    S_0040AA70_m8 *local_4i;

    if (arg0) {
        if (arg0->f0C) {
            local_4i = func_00675C8B();
            local_Cd = arg0->f08;
            local_8e = arg0->f0C;
            for (local_10i = 0; local_10i < arg0->f00; local_10i++) {
                if (*local_Cd & 0x200) {
                    func_0069E774(local_8e);
                    func_00670A45((int *)((int)local_8e + 4));
                } else {
                    func_00673DF3(local_8e, local_4i);
                    if (*local_Cd & 0x1000) {
                        func_00673DF3((int *)((int)local_8e + 4), local_4i);
                    }
                }
                local_Cd += 6;
                local_8e += 2;
            }
            func_0065F610((int)arg0->f0C, "C:\\lib\\src\\graphics\\psx.cpp", 0x696);
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\psx.cpp", 0x699);
    }
}

/* @draft 0x00663879 ff7 func_00663879 */
void func_00663879(int *arg0)
{
    if (arg0 && *arg0) {
        func_0066377A((S_0066377A_8 *)*arg0);
        *arg0 = 0;
    }
}

/* @draft 0x006638A3 ff7 func_006638A3 */
S_00428FFC_mC *func_006638A3(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    int local_94i;
    int local_90g;
    S_00673C7E_8 *local_8Ch;
    S_006638A3_m88 *local_88c;
    S_00428FFC_mC *local_84p;
    int local_80o[29];
    S_0040AA70_m8 *local_Ci;
    int local_8h;
    S_00428FFC_mC *local_4i;

    local_8h = 1;
    local_4i = func_0065FA29(1, 16, "C:\\lib\\src\\graphics\\psx.cpp", 0x6ac);
    if (local_4i) {
        *(int *)((char *)local_4i + 4) = (int)arg0;
        *(int *)local_4i = (int)arg1;
        *(int *)((char *)local_4i + 8) = (int)arg2;
        *(int *)((char *)local_4i + 12) = (int)func_0065FA29(*(int *)local_4i, 8, "C:\\lib\\src\\graphics\\psx.cpp", 0x6b3);
        if (*(int *)((char *)local_4i + 12)) {
            local_Ci = func_00675C8B();
            local_8Ch = (S_00673C7E_8 *)(int)local_80o;
            func_00673C7E(local_8Ch);
            local_8Ch->f24 = arg0;
            local_88c = (S_006638A3_m88 *)arg2;
            local_84p = (S_00428FFC_mC *)*(int *)((char *)local_4i + 12);
            for (local_90g = 0; local_90g < *(int *)local_4i; local_90g++) {
                local_8Ch->f14 = 0;
                if (local_88c->f00 & 0x10) {
                    local_8Ch->f14 = (S_00428FFC_mC *)1;
                }
                local_8Ch->f38 = (float)local_88c->f02;
                func_00673D79(local_88c->f00 & 7, local_8Ch);
                if (local_88c->f00 & 8) {
                    local_8Ch->f1C = 1;
                }
                if (local_88c->f00 & 0x200) {
                    *(int *)local_84p = (int)func_0069E796(local_88c->f04, local_8Ch);
                    if (local_88c->f00 & 0x400) {
                        local_94i = 1;
                    } else {
                        local_94i = 0;
                    }
                    *(int *)((char *)local_84p + 4) = (int)func_00670A6F(local_94i, 13, local_8Ch, (char *)local_88c->f08, local_Ci->f910);
                } else {
                    *(int *)local_84p = (int)func_0067412A(local_8Ch, local_88c->f04, local_Ci);
                    if (local_88c->f00 & 0x1000) {
                        *(int *)((char *)local_84p + 4) = (int)func_0067412A(local_8Ch, local_88c->f08, local_Ci);
                    }
                }
                local_88c++;
                *(int *)&local_84p += 8;
            }
            local_8h = 0;
        }
    }
    if (local_8h) {
        func_0066377A((S_0066377A_8 *)local_4i);
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x00663B59 ff7 func_00663B59 */
int func_00663B59(int arg0, S_00663B59_C *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg1 && arg1->f0C) {
        local_4i = *(int *)((char *)arg1->f0C + arg0 * 8);
    }
    return local_4i;
}

/* @draft 0x00663B89 ff7 func_00663B89 */
int func_00663B89(int arg0, S_00663B89_C *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg1 && arg1->f0C) {
        local_4i = arg1->f0C[arg0].f04;
    }
    return local_4i;
}

/* @draft 0x00663BBA ff7 func_00663BBA */
int func_00663BBA(int arg0, S_00663BBA_C *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg1 && arg1->f0C) {
        local_4i = *(int *)((char *)arg1->f0C + arg0 * 8);
    }
    return local_4i;
}

/* @draft 0x00663BEA ff7 func_00663BEA */
int func_00663BEA(int arg0, S_00663BEA_C *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg1 && arg1->f0C) {
        local_4i = arg1->f0C[arg0].f04;
    }
    return local_4i;
}
