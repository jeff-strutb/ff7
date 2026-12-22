#include "game.h"

/* @draft 0x005FA5D0 ff7 func_005FA5D0 */
void func_005FA5D0(S_0040AA70_m8 *arg0)
{
    D_00CB0948 = arg0->f74;
    D_00CB094C = arg0->f7C;
    D_00CB0950 = arg0->f80;
}

/* @draft 0x005FA5FB ff7 func_005FA5FB */
int func_005FA5FB(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (func_00677761(local_4i)) {
        func_005FA5D0(local_4i);
    }
    return 1;
}

/* @draft 0x005FA62C ff7 func_005FA62C */
void func_005FA62C(void)
{
    S_0040AA70_m8 *local_4i;

    if (D_00CB0948) {
        local_4i = func_00675C8B();
        func_00678F0B(local_4i);
        D_00CB0948 = 0;
        D_00CB094C = 0;
    }
}

/* @draft 0x005FA665 ff7 func_005FA665 */
int func_005FA665(S_0040AA70_m8 *arg0)
{
    S_005FA665_m4 *local_4i;

    local_4i = (S_005FA665_m4 *)((int)arg0 + 0x79c);
    if (local_4i->f30 == 5 && (local_4i->f34 == 6 && local_4i->f38 == 5)) {
        D_00CB0938 = 0;
    } else {
        D_00CB0938 = 1;
    }
    D_00CB093C = local_4i->f40;
    D_00CB0940 = local_4i->f44;
    D_00CB0944 = local_4i->f48;
    return 1;
}

/* @draft 0x005FA6D1 ff7 func_005FA6D1 */
int func_005FA6D1(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0066006C(local_4i);
    return 1;
}

/* @draft 0x005FA6F2 ff7 func_005FA6F2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_005FA6F2(int *arg0, int *arg1, int *arg2)
{
    int local_70[4];
    int local_60f;
    int unused_5Ca[4];
    int local_4Cb;
    int unused_48h[17];
    int local_4i;

    memset((char *)(int)local_70, 0, 108);
    local_70[0] = 108;
    local_4i = ((Com25_4 *)arg0)->m25(0, (int)local_70, 1, 0);
    if (local_4i) {
        return 0;
    }
    *arg1 = local_4Cb;
    *arg2 = local_60f;
    return !local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005FA74D ff7 func_005FA74D */
int func_005FA74D(int *arg0)
{
    ((Com32_1 *)arg0)->m32(0);
    return 1;
}

/* @draft 0x005FA768 ff7 func_005FA768 */
int func_005FA768(int *arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    int local_8a;
    int *local_4i;

    while (1) {
        local_4i = arg0;
        local_8a = ((Com5_5 *)local_4i)->m5(arg3, arg1, arg2, arg4, arg5);
        switch (local_8a) {
        case 0:
            return 1;
        case -0x7789fe3e:
            break;
        case -0x7789fde4:
            return 1;
        default:
            return 0;
        }
    }
    return 1;
}

/* @draft 0x005FA7DF ff7 func_005FA7DF */
int func_005FA7DF(int *arg0, int arg1, int arg2, S_005FA7DF_14 *arg3, int arg4)
{
    int local_8a;
    int *local_4i;

    while (1) {
        local_4i = arg0;
        local_8a = ((Com7_5 *)local_4i)->m7(arg3->f00, arg3->f04, arg1, arg2, arg4);
        switch (local_8a) {
        case 0:
            return 1;
        case -0x7789fe3e:
            break;
        case -0x7789fde4:
            return 1;
        default:
            return 0;
        }
    }
    return 1;
}

/* @draft 0x005FA85B ff7 func_005FA85B */
void func_005FA85B(int *arg0, int arg1, int arg2)
{
    int local_8a;
    int local_4i;

    local_8a = arg1;
    local_4i = arg1;
    ((Com29_2 *)arg0)->m29(arg2, (int)&local_8a);
}

/* @draft 0x005FA885 ff7 func_005FA885 */
int *func_005FA885(int arg0, int arg1)
{
    int *local_74j;
    int local_70h;
    int local_6Ci;
    int local_68d;
    int local_64b;
    int unused_60j[22];
    int local_8g;
    int local_4i;

    local_70h = 108;
    local_6Ci = 7;
    local_8g = 64;
    local_8g |= 0x800;
    local_64b = arg0;
    local_68d = arg1;
    local_4i = ((Com6_3 *)D_00CB0948)->m6((int)&local_70h, (int)&local_74j, 0);
    if (local_4i) {
        return 0;
    }
    func_005FA85B(local_74j, 0, 8);
    return local_74j;
}

/* @draft 0x005FA8F5 ff7 func_005FA8F5 */
S_005F42BB_m4 *func_005FA8F5(int arg0, int arg1)
{
    S_005F42BB_m4 *local_4i;

    local_4i = func_0065F871(arg0 * arg1 * 2, "C:\\FF7\\condor\\cd_ddraw.cpp", 225);
    if (!local_4i) {
        return 0;
    }
    return local_4i;
}

/* @draft 0x005FA929 ff7 func_005FA929 */
void func_005FA929(int *arg0, int arg1, u16 arg2)
{
    u32 local_14i;
    u16 local_10d;
    int *local_Cf;
    int *local_8f;
    int local_4i;

    local_Cf = 0;
    if (!arg0) {
    } else {
        arg1 += 20;
        if (func_005FA6F2(arg0, (int *)(int)&local_Cf, (int *)(int)&local_14i)) {
            local_4i = arg2 << 16 | arg2;
            local_8f = local_Cf;
            for (local_10d = 0; local_10d < 320; local_10d++) {
                local_8f[((arg1 * local_14i >> 2) + local_10d)] = local_4i;
                local_8f[((arg1 * local_14i >> 2) + (local_14i >> 2) + local_10d)] = local_4i;
            }
            func_005FA74D(arg0);
        }
    }
}

/* @draft 0x005FAA01 ff7 func_005FAA01 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005FAA01(void)
{
    int local_14i;
    u16 local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = 0;
    local_8f = 0;
    if (!func_005FA6F2(D_00CB0950, (int *)(int)&local_4i, (int *)(int)&local_14i)) {
    } else {
        local_Cf = local_4i;
        local_8f = local_Cf;
        for (local_10d = 0; local_10d < 20; local_10d++) {
            memset((char *)local_Cf, 0, 0x500);
            local_Cf += local_14i;
        }
        local_Cf = local_8f + local_14i * 460;
        for (local_10d = 460; local_10d < 480; local_10d++) {
            memset((char *)local_Cf, 0, 0x500);
            local_Cf += local_14i;
        }
        func_005FA74D(D_00CB0950);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
