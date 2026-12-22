#include "game.h"

/* @draft 0x00641410 ff7 func_00641410 */
int func_00641410(void)
{
    return 1;
}

/* @draft 0x0064141A ff7 func_0064141A */
void func_0064141A(S_0040AA70_m8 *arg0)
{
    D_00CF1478 = arg0->f74;
    D_00CF147C = arg0->f7C;
    D_00CF1480 = arg0->f80;
    D_00CF146C = 1;
}

/* @draft 0x0064144F ff7 func_0064144F */
int func_0064144F(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (func_00677761(local_4i)) {
        func_0064141A(local_4i);
    } else {
        return 0;
    }
    return 1;
}

/* @draft 0x00641486 ff7 func_00641486 */
void func_00641486(void)
{
    int unused_4m;
}

/* @draft 0x0064148E ff7 func_0064148E */
void __stdcall func_0064148E(int arg0, int arg1, int arg2, int arg3)
{
    DefWindowProcA(arg0, arg1, arg2, arg3);
}

/* @draft 0x006414AB ff7 func_006414AB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_006414AB(int arg0, int arg1, int arg2, int arg3)
{
    int local_74j;
    int local_70h;
    int local_6Ci;
    int unused_68m[3];
    int local_5Ce;
    int unused_58j[20];
    int local_8g;
    int local_4i;

    if (!D_00CF1478) {
        return 0;
    }
    local_4i = ((Com21_3 *)D_00CF1478)->m21(arg0, arg1, arg2);
    if (local_4i) {
        strcpy((char *)arg3, "this video mode is not supported!");
        return 0;
    }
    local_70h = 108;
    local_6Ci = 33;
    local_8g = 536;
    local_5Ce = 1;
    local_4i = ((Com6_3 *)D_00CF1478)->m6((int)&local_70h, (int)&D_00CF147C, 0);
    if (local_4i) {
        strcpy((char *)arg3, "Fail to create primary surface!");
        return 0;
    }
    local_74j = 4;
    local_4i = ((Com12_2 *)D_00CF147C)->m12((int)&local_74j, (int)&D_00CF1480);
    if (local_4i) {
        strcpy((char *)arg3, "Fail to create back surface!");
        return 0;
    }
    D_00CF1490 = 0;
    func_006423CC(D_00CF1480, D_00CF1490, 8);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00641601 ff7 func_00641601 */
int func_00641601(void)
{
    return 1;
}

/* @draft 0x0064160B ff7 func_0064160B */
int func_0064160B(S_0040AA70_m8 *arg0)
{
    S_0064160B_m4 *local_4i;

    local_4i = (S_0064160B_m4 *)((int)arg0 + 0x79c);
    if (local_4i->f30 == 5 && (local_4i->f34 == 6 && local_4i->f38 == 5)) {
        D_00CF1468 = 1;
    } else {
        D_00CF1468 = 0;
    }
    D_00CF1450 = local_4i->f40;
    D_00CF1454 = local_4i->f44;
    D_00CF1458 = local_4i->f48;
    return 1;
}

/* @draft 0x00641677 ff7 func_00641677 */
int func_00641677(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0066006C(local_4i);
    return 1;
}

/* @draft 0x00641698 ff7 func_00641698 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00641698(int *arg0, int *arg1, int *arg2)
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

/* @draft 0x006416F3 ff7 func_006416F3 */
int func_006416F3(int *arg0)
{
    ((Com32_1 *)arg0)->m32(0);
    return 1;
}

/* WHAT IT DOES: Copies one source sheet of the field to the screen surface.
 * HOW: Locks the surface and writes row by row what D_00CF16FE says the sheet holds: two pixels a byte or one pixel a
 *      byte through the palette, or 16 bit pixels that are converted. One pixel a byte starts at column D_00CF1494.
 * Entry: the sheets, the number of the sheet (0 or 1). Exit: 1, or 0 when the sheet, the surface or the palette is
 *      missing. */
/* @implements 0x0064170E ff7 func_0064170E */
int func_0064170E(S_0064170E_8 *arg0, u16 arg1)
{
    s16 *local_28k;
    u32 local_24i;
    u16 local_20f;
    u16 local_1Cg;
    u16 local_18e;
    s16 *local_14c;
    u8 *local_10a;
    s16 *local_Ci;
    int local_8h;
    s16 local_4i;

    local_14c = 0;
    local_Ci = 0;
    local_28k = 0;
    local_10a = 0;
    if (arg1 >= 2) {
        return 0;
    }
    if (!arg0[arg1].f1C) {
        return 0;
    }
    if (!func_00641698(D_00CF1480, (int *)(int)&local_14c, (int *)(int)&local_24i)) {
        return 0;
    }
    local_10a = arg0[arg1].f1C;
    local_Ci = local_14c;
    local_8h = D_00CF16FE;
    switch (local_8h) {
    case 0:
        if (!D_00CF16F4) {
            return 0;
        }
        for (local_18e = 0; local_18e < arg0[arg1].f2A; local_18e++) {
            local_1Cg = 0;
            for (local_20f = 0; local_20f < local_24i >> 1 && local_1Cg < arg0[arg1].f28; local_1Cg++, local_20f += 2) {
                local_4i = D_00CF16F4[D_00CF16FC * D_00CF16FA + (local_10a[local_18e * arg0[arg1].f28 + local_1Cg] & 0xf & 0xff)].f00;
                local_Ci[((local_18e * local_24i >> 1) + local_20f)] = local_4i;
                if (local_20f < local_24i >> 1) {
                    local_4i = D_00CF16F4[D_00CF16FC * D_00CF16FA + ((local_10a[local_18e * arg0[arg1].f28 + local_1Cg] & 0xf0) >> 4 & 0xff)].f00;
                    local_Ci[((local_18e * local_24i >> 1) + local_20f) + 1] = local_4i;
                }
            }
        }
        break;
    case 1:
        if (!D_00CF16F4) {
            return 0;
        }
        for (local_18e = 0; local_18e < arg0[arg1].f2A; local_18e++) {
            local_1Cg = 0;
            for (local_20f = D_00CF1494; local_1Cg < local_24i >> 1 && local_20f < arg0[arg1].f28; local_1Cg++, local_20f++) {
                local_4i = D_00CF16F4[D_00CF16FC * D_00CF16FA + local_10a[local_18e * arg0[arg1].f28 + local_20f]].f00;
                local_Ci[((local_18e * local_24i >> 1) + local_1Cg)] = local_4i;
            }
        }
        break;
    case 2:
        local_28k = (s16 *)arg0[arg1].f1C;
        for (local_18e = 0; local_18e < arg0[arg1].f2A; local_18e++) {
            for (local_1Cg = 0; local_1Cg < (local_24i >> 1 < arg0[arg1].f28 / 2 ? local_24i >> 1 : arg0[arg1].f28 / 2); local_1Cg++) {
                local_4i = local_28k[(local_18e * arg0[arg1].f28 / 2 + local_1Cg)];
                local_Ci[((local_18e * local_24i >> 1) + local_1Cg)] = func_00646BB0(local_4i, 2);
            }
        }
    }
    func_006416F3(D_00CF1480);
    func_00641677();
    return 1;
}

/* WHAT IT DOES: Copies one source sheet of the field to the screen surface, always from the first column.
 * HOW: The same as func_0064170E, but one pixel a byte ignores D_00CF1494 and the kind of sheet is read before the
 *      surface is locked. Nothing is known to call it.
 * Entry: the sheets, the number of the sheet (0 or 1). Exit: 1, or 0 when the sheet, the surface or the palette is
 *      missing. */
/* @implements 0x00641C4B ff7 func_00641C4B */
int func_00641C4B(S_00641C4B_8 *arg0, u16 arg1)
{
    s16 *local_28k;
    u32 local_24i;
    u16 local_20f;
    u16 local_1Cg;
    u16 local_18e;
    s16 *local_14c;
    u8 *local_10a;
    s16 *local_Ci;
    int local_8h;
    s16 local_4i;

    local_14c = 0;
    local_Ci = 0;
    local_28k = 0;
    local_10a = 0;
    if (arg1 >= 2) {
        return 0;
    }
    if (!arg0[arg1].f1C) {
        return 0;
    }
    local_8h = D_00CF16FE;
    if (!func_00641698(D_00CF1480, (int *)(int)&local_14c, (int *)(int)&local_24i)) {
        return 0;
    }
    local_10a = arg0[arg1].f1C;
    local_Ci = local_14c;
    switch (local_8h) {
    case 0:
        if (!D_00CF16F4) {
            return 0;
        }
        for (local_18e = 0; local_18e < arg0[arg1].f2A; local_18e++) {
            local_1Cg = 0;
            for (local_20f = 0; local_20f < local_24i >> 1 && local_1Cg < arg0[arg1].f28; local_1Cg++, local_20f += 2) {
                local_4i = D_00CF16F4[D_00CF16FC * D_00CF16FA + (local_10a[local_18e * arg0[arg1].f28 + local_1Cg] & 0xf & 0xff)].f00;
                local_Ci[((local_18e * local_24i >> 1) + local_20f)] = local_4i;
                if (local_20f < local_24i >> 1) {
                    local_4i = D_00CF16F4[D_00CF16FC * D_00CF16FA + ((local_10a[local_18e * arg0[arg1].f28 + local_1Cg] & 0xf0) >> 4 & 0xff)].f00;
                    local_Ci[((local_18e * local_24i >> 1) + local_20f) + 1] = local_4i;
                }
            }
        }
        break;
    case 1:
        if (!D_00CF16F4) {
            return 0;
        }
        for (local_18e = 0; local_18e < arg0[arg1].f2A; local_18e++) {
            for (local_1Cg = 0; local_1Cg < (local_24i >> 1 < arg0[arg1].f28 ? local_24i >> 1 : arg0[arg1].f28); local_1Cg++) {
                local_4i = D_00CF16F4[D_00CF16FC * D_00CF16FA + local_10a[local_18e * arg0[arg1].f28 + local_1Cg]].f00;
                local_Ci[((local_18e * local_24i >> 1) + local_1Cg)] = local_4i;
            }
        }
        break;
    case 2:
        local_28k = (s16 *)arg0[arg1].f1C;
        for (local_18e = 0; local_18e < arg0[arg1].f2A; local_18e++) {
            for (local_1Cg = 0; local_1Cg < (local_24i >> 1 < arg0[arg1].f28 / 2 ? local_24i >> 1 : arg0[arg1].f28 / 2); local_1Cg++) {
                local_4i = local_28k[(local_18e * arg0[arg1].f28 / 2 + local_1Cg)];
                local_Ci[((local_18e * local_24i >> 1) + local_1Cg)] = func_00646BB0(local_4i, 2);
            }
        }
    }
    func_006416F3(D_00CF1480);
    func_00641677();
    return 1;
}

/* @draft 0x00642186 ff7 func_00642186 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00642186(void)
{
    int local_70;
    int local_6Ci;
    int local_68d;
    int local_64o[20];
    int local_14o;
    int unused_10g[4];

    local_68d = 0;
    local_64o[0] = 100;
    local_14o = 0;
    if (D_00CF145C) {
        while (1) {
            local_6Ci = ((Com5_5 *)D_00CF1480)->m5(0, 0, 0, 0x400, (int)local_64o);
            if (!local_6Ci) {
                break;
            }
            if (local_6Ci == -0x7789fe3e && (local_6Ci = ((Com27_0 *)D_00CF147C)->m27()) != 0) {
                return;
            }
            if (local_6Ci != -0x7789fde4) {
                return;
            }
        }
    } else {
        if (!func_00641698(D_00CF1480, (int *)(int)&local_68d, (int *)(int)&local_70)) {
        } else {
            memset((char *)local_68d, 0, local_70 * 480);
            func_006416F3(D_00CF1480);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00642261 ff7 func_00642261 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00642261(void)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    if (!func_00641698(D_00CF1480, (int *)(int)&local_4i, (int *)(int)&local_8a)) {
    } else {
        memset((char *)local_4i, 0, local_8a * 480);
        func_006416F3(D_00CF1480);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006422BB ff7 func_006422BB */
void func_006422BB(int *arg0)
{
    if (arg0) {
        ((Com2_0 *)arg0)->m2();
        arg0 = 0;
    }
}

/* @draft 0x006422D9 ff7 func_006422D9 */
int func_006422D9(int *arg0, int *arg1, int arg2, int arg3, int arg4, int arg5)
{
    int local_8a;
    int *local_4i;

    while (1) {
        local_4i = arg0;
        local_8a = ((Com5_5 *)local_4i)->m5(arg3, (int)arg1, arg2, arg4, arg5);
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

/* @draft 0x00642350 ff7 func_00642350 */
int func_00642350(int *arg0, int arg1, int arg2, S_00642350_14 *arg3, int arg4)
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

/* @draft 0x006423CC ff7 func_006423CC */
void func_006423CC(int *arg0, int arg1, int arg2)
{
    int local_8a;
    int local_4i;

    local_8a = arg1;
    local_4i = arg1;
    ((Com29_2 *)arg0)->m29(arg2, (int)&local_8a);
}

/* @draft 0x006423F6 ff7 func_006423F6 */
int *func_006423F6(int arg0, int arg1)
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
    local_4i = ((Com6_3 *)D_00CF1478)->m6((int)&local_70h, (int)&local_74j, 0);
    if (local_4i) {
        return 0;
    }
    func_006423CC(local_74j, 0, 8);
    return local_74j;
}

/* @draft 0x00642466 ff7 func_00642466 */
S_005F42BB_m4 *func_00642466(int arg0, int arg1)
{
    S_005F42BB_m4 *local_4i;

    local_4i = func_0065F871(arg0 * arg1 * 2, "C:\\FF7\\field\\src\\ad_ddraw.cpp", 920);
    if (!local_4i) {
        return 0;
    }
    return local_4i;
}

/* @draft 0x0064249A ff7 func_0064249A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0064249A(void)
{
    int local_10i;
    u16 local_Cd;
    int local_8e;
    int local_4i;

    local_8e = 0;
    if (!func_00641698(D_00CF1480, (int *)(int)&local_8e, (int *)(int)&local_10i)) {
    } else {
        local_4i = local_8e;
        for (local_Cd = 0; local_Cd < 16; local_Cd++) {
            memset((char *)local_8e, 0, 0x500);
            local_8e += local_10i;
        }
        local_8e = local_4i + local_10i * 464;
        for (local_Cd = 464; local_Cd < 480; local_Cd++) {
            memset((char *)local_8e, 0, 0x500);
            local_8e += local_10i;
        }
        func_006416F3(D_00CF1480);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00642567 ff7 func_00642567 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00642567(int arg0)
{
    int local_18i[2];
    int local_10d;
    int local_Cf;
    S_00428FFC_mC *local_8f;
    int local_4i;

    local_Cf = 0;
    if (!func_00641698(D_00CF147C, (int *)(int)&local_Cf, (int *)(int)local_18i)) {
        return;
    }
    local_4i = local_Cf;
    local_8f = (S_00428FFC_mC *)*(int *)((char *)D_00CF1320[arg0] + 4);
    for (local_10d = 0; local_10d < 256; local_10d++) {
        memcpy((char *)local_4i, (char *)local_8f, 512);
        local_4i += local_18i[0];
        *(int *)&local_8f += 512;
    }
    func_006416F3(D_00CF147C);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
