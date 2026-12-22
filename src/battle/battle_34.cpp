#include "game.h"

/* @draft 0x005D29A0 ff7 func_005D29A0 */
void func_005D29A0(S_005D29A0_8 *arg0, S_00663133_8 *arg1, S_00663133_8 *arg2)
{
    arg2->f12 = arg1->f12 - arg0->f12;
    arg2->f16 = arg1->f16 - arg0->f16;
    arg2->f1A = arg1->f1A - arg0->f1A;
    func_00663251((int)arg0, arg2);
    func_00661763((S_005D2B8F_C *)arg2, (P_00A21A58 *)((int)arg2 + 18), (S_00661763_10 *)((int)arg2 + 18));
    func_006619F6(arg2, (S_005D2B8F_C *)arg1);
}

/* @draft 0x005D2A15 ff7 func_005D2A15 */
S_005D2B8F_C *func_005D2A15(P_009E5084 *arg0, int arg1, S_005D2B8F_C *arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C(arg0, (P_00A21A58 *)((int)arg2 + 18), (int *)(int)&local_4i);
    if (arg1) {
        func_00663370((P_00A21A58 *)((int)arg2 + 18), (P_00A21A58 *)(int)&local_14i);
        arg2->f12 += local_14i * arg1 >> 12;
        arg2->f16 += local_10d * arg1 >> 12;
        arg2->f1A += local_Cf * arg1 >> 12;
    }
    return arg2;
}

/* @draft 0x005D2AB4 ff7 func_005D2AB4 */
S_00663133_8 *func_005D2AB4(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00BF80F0 = arg1;
    D_00BF80E8 = D_00BF80F0;
    D_00BF80E0 = D_00BF80E8;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C(arg0, (P_00A21A58 *)&D_00BF80F2, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00BF80F2, (P_00A21A58 *)(int)&local_14i);
        D_00BF80F2 += local_14i * arg2 >> 12;
        D_00BF80F6 += local_10d * arg2 >> 12;
        D_00BF80FA += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00BF80E0);
    func_006631C7((S_00660E0B_8 *)&D_00BF80E0);
    return (S_00663133_8 *)&D_00BF80E0;
}

/* @draft 0x005D2B8F ff7 func_005D2B8F */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005D2B8F(P_00A76A1C *arg0, S_005D2B8F_C *arg1)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int unused_24a;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20d = 0;
    local_1Ch = -0x1000;
    local_18c = 0;
    memset((char *)(int)&local_14p, 0, 4);
    local_30k = arg0->f00;
    local_2Ck = arg0->f02;
    local_28i = arg0->f04;
    func_00663370((P_00A21A58 *)(int)&local_30k, (P_00A21A58 *)(int)&local_30k);
    local_10a = local_28i;
    local_Cj = 0;
    local_8h = -local_30k;
    func_00663370((P_00A21A58 *)(int)&local_10a, (P_00A21A58 *)(int)&local_10a);
    func_0066365F((P_00A97BB4 *)(int)&local_30k, (P_00A97BB4 *)(int)&local_10a, (P_00A21A58 *)(int)&local_20d);
    func_00663370((P_00A21A58 *)(int)&local_20d, (P_00A21A58 *)(int)&local_20d);
    arg1->f00 = local_10a;
    arg1->f06 = local_Cj;
    arg1->f0C = local_8h;
    arg1->f02 = local_20d;
    arg1->f08 = local_1Ch;
    arg1->f0E = local_18c;
    arg1->f04 = local_30k;
    arg1->f0A = local_2Ck;
    arg1->f10 = local_28i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005D2C8B ff7 func_005D2C8B */
void func_005D2C8B(S_005D2C8B_8 *arg0)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int unused_24a;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int unused_14;
    s16 local_10a;
    s16 local_Cj;
    s16 local_8h;
    int unused_4m;

    local_30k = arg0->f02;
    local_2Ck = arg0->f08;
    local_28i = arg0->f0E;
    func_00663370((P_00A21A58 *)(int)&local_30k, (P_00A21A58 *)(int)&local_30k);
    arg0->f02 = local_30k;
    arg0->f08 = local_2Ck;
    arg0->f0E = local_28i;
    local_20d = local_2Ck;
    local_1Ch = -local_30k;
    local_18c = 0;
    func_00663370((P_00A21A58 *)(int)&local_20d, (P_00A21A58 *)(int)&local_20d);
    arg0->f00 = local_20d;
    arg0->f06 = local_1Ch;
    arg0->f0C = local_18c;
    func_0066365F((P_00A97BB4 *)(int)&local_20d, (P_00A97BB4 *)(int)&local_30k, (P_00A21A58 *)(int)&local_10a);
    func_00663370((P_00A21A58 *)(int)&local_10a, (P_00A21A58 *)(int)&local_10a);
    arg0->f04 = local_10a;
    arg0->f0A = local_Cj;
    arg0->f10 = local_8h;
}
