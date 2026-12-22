#include "game.h"

/* @draft 0x005F5BB0 ff7 func_005F5BB0 */
void func_005F5BB0(void)
{
    if (D_00CB0504) {
        func_0065F610((int)D_00CB0504, "C:\\FF7\\condor\\cd_tim.cpp", 49);
        D_00CB0504 = 0;
    }
    if (D_00CB056C) {
        func_0065F610((int)D_00CB056C, "C:\\FF7\\condor\\cd_tim.cpp", 54);
        D_00CB056C = 0;
    }
}

/* WHAT IT DOES: Copies an 8-bit picture into a 32-bit buffer with each pixel doubled in both directions.
 * HOW: Looks each pixel up in the colour table, whose entries are 6 bytes long, writes the 16-bit
 *      colour twice into one 32-bit word, and writes that word to a line and to the one below it.
 * Entry: the buffer, the record with the colour table, the pixels, width, height, and the step
 *        between two double lines in 32-bit words.
 * Exit: 1, or 0 when the pixels or the colour table are missing. */
/* @implements 0x005F5C06 ff7 func_005F5C06 */
int func_005F5C06(int *arg0, S_005F5C06_C *arg1, u8 *arg2, u16 arg3, u16 arg4, u32 arg5)
{
    u16 local_14i;
    u16 local_10d;
    int *local_Cf;
    u16 local_8f;
    int local_4i;

    local_Cf = 0;
    if (!arg2) {
        return 0;
    }
    local_Cf = arg0;
    if (!arg1->f04) {
        return 0;
    }
    for (local_10d = 0; local_10d < arg4; local_10d++) {
        for (local_14i = 0; local_14i < arg3; local_14i++) {
            local_8f = *(s16 *)((char *)arg1->f04 + arg2[local_10d * arg3 + local_14i] * 6);
            local_4i = local_8f << 16 | local_8f;
            local_Cf[(local_10d * arg5 + local_14i)] = local_4i;
            local_Cf[(local_10d * arg5 + (arg5 >> 1) + local_14i)] = local_4i;
        }
    }
    return 1;
}

/* WHAT IT DOES: Copies an 8-bit picture into a 16-bit buffer.
 * HOW: Looks each pixel up in the colour table, whose entries are 6 bytes long, and writes its colour.
 * Entry: the buffer, the record with the colour table, the pixels, width, height, and the length of
 *        a line in bytes.
 * Exit: 1, or 0 when the pixels or the colour table are missing. */
/* @implements 0x005F5D3B ff7 func_005F5D3B */
int func_005F5D3B(s16 *arg0, S_005F5D3B_C *arg1, u8 *arg2, u16 arg3, u16 arg4, int arg5)
{
    u16 local_10i;
    u16 local_Cd;
    s16 *local_8e;
    s16 local_4i;

    local_8e = 0;
    if (!arg2) {
        return 0;
    }
    local_8e = arg0;
    if (!arg1->f04) {
        return 0;
    }
    for (local_Cd = 0; local_Cd < arg4; local_Cd++) {
        for (local_10i = 0; local_10i < arg3; local_10i++) {
            local_4i = *(s16 *)((char *)arg1->f04 + arg2[local_Cd * arg3 + local_10i] * 6);
            local_8e[(((u32)(local_Cd * arg5) >> 1) + local_10i)] = local_4i;
        }
    }
    return 1;
}

/* @draft 0x005F5E2C ff7 func_005F5E2C */
s16 func_005F5E2C(u16 arg0)
{
    s16 local_4i;

    local_4i = arg0;
    if (D_00CB0938 == 1) {
        local_4i = (arg0 & 0x1f) * 0x400 | arg0 & 0x3e0 | (arg0 & 0x7c00) >> 10;
    } else {
        local_4i = (arg0 & 0x1f) * 0x800 | (arg0 & 0x3e0) * 2 | (arg0 & 0x7c00) >> 10;
    }
    return local_4i;
}

/* @draft 0x005F5EB9 ff7 func_005F5EB9 */
void func_005F5EB9(u16 arg0, u8 *arg1, u8 *arg2, u8 *arg3)
{
    *arg1 = arg0 & 0x1f;
    *arg2 = (arg0 & 0x3e0) >> 5;
    *arg3 = (arg0 & 0x7c00) >> 10;
}

/* @draft 0x005F5EFC ff7 func_005F5EFC */
int func_005F5EFC(u16 arg0, u16 arg1, u16 *arg2)
{
    u16 local_8a;
    u16 local_4i;

    if (!arg2) {
        return 0;
    }
    D_00CB0568 = D_00CB0938;
    D_00CB0574 = arg1;
    D_00CB0572 = arg0;
    if (D_00CB056C) {
        func_0065F610((int)D_00CB056C, "C:\\FF7\\condor\\cd_tim.cpp", 144);
        D_00CB056C = 0;
    }
    D_00CB056C = (P_00CB056C *)func_0065F871(arg1 * arg0 * 6 + 1, "C:\\FF7\\condor\\cd_tim.cpp", 148);
    if (!D_00CB056C) {
        return 0;
    }
    for (local_4i = 0; local_4i < arg1; local_4i++) {
        for (local_8a = 0; local_8a < arg0; local_8a++) {
            if (!*(u16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2)) {
                D_00CB056C[local_4i * arg0 + local_8a].f00 = 0;
                D_00CB056C[local_4i * arg0 + local_8a].f02 = 0;
                D_00CB056C[local_4i * arg0 + local_8a].f03 = 0;
                D_00CB056C[local_4i * arg0 + local_8a].f04 = 0;
            } else if (*(u16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2) & 0x8000) {
                if (*(u16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2) & 0x7fff) {
                    D_00CB056C[local_4i * arg0 + local_8a].f00 = func_005F5E2C(*(s16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2));
                    func_005F5EB9(*(s16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2), (u8 *)((int)D_00CB056C + (local_4i * arg0 + local_8a) * 6 + 2), (u8 *)((int)D_00CB056C + (local_4i * arg0 + local_8a) * 6 + 3), (u8 *)((int)D_00CB056C + (local_4i * arg0 + local_8a) * 6 + 4));
                } else {
                    if (D_00CB0568 == 1) {
                        D_00CB056C[local_4i * arg0 + local_8a].f00 = 1;
                    } else {
                        D_00CB056C[local_4i * arg0 + local_8a].f00 = 1;
                    }
                    D_00CB056C[local_4i * arg0 + local_8a].f02 = 0;
                    D_00CB056C[local_4i * arg0 + local_8a].f03 = 0;
                    D_00CB056C[local_4i * arg0 + local_8a].f04 = 1;
                }
            } else {
                D_00CB056C[local_4i * arg0 + local_8a].f00 = func_005F5E2C(*(s16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2));
                func_005F5EB9(*(s16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2), (u8 *)((int)D_00CB056C + (local_4i * arg0 + local_8a) * 6 + 2), (u8 *)((int)D_00CB056C + (local_4i * arg0 + local_8a) * 6 + 3), (u8 *)((int)D_00CB056C + (local_4i * arg0 + local_8a) * 6 + 4));
            }
        }
    }
    return 1;
}

/* @draft 0x005F647B ff7 func_005F647B */
int func_005F647B(void)
{
    u16 local_8a;
    u16 local_4i;

    for (local_4i = 0; local_4i < D_00CB0574; local_4i++) {
        for (local_8a = 0; local_8a < D_00CB0572; local_8a++) {
            if (D_00CB056C[local_4i * D_00CB0572 + local_8a].f02 < 128) {
                if (D_00CB0568 == 1) {
                    D_00CB056C[local_4i * D_00CB0572 + local_8a].f00 = D_00CB056C[local_4i * D_00CB0572 + local_8a].f02 * 0x400 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f03 * 32 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f04;
                } else {
                    D_00CB056C[local_4i * D_00CB0572 + local_8a].f00 = D_00CB056C[local_4i * D_00CB0572 + local_8a].f02 * 0x800 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f03 * 64 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f04;
                }
            }
        }
    }
    return 1;
}

/* @draft 0x005F66B7 ff7 func_005F66B7 */
int func_005F66B7(void)
{
    u16 local_8a;
    u16 local_4i;

    for (local_4i = 0; local_4i < D_00CB0574; local_4i++) {
        for (local_8a = 0; local_8a < D_00CB0572; local_8a++) {
            if (D_00CB0568 == 1) {
                D_00CB056C[local_4i * D_00CB0572 + local_8a].f00 = D_00CB056C[local_4i * D_00CB0572 + local_8a].f02 * 80 / 128 * 0x400 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f03 * 80 / 128 * 32 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f04 * 80 / 128;
            } else {
                D_00CB056C[local_4i * D_00CB0572 + local_8a].f00 = D_00CB056C[local_4i * D_00CB0572 + local_8a].f02 * 80 / 128 * 0x800 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f03 * 80 / 128 * 64 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f04 * 80 / 128;
            }
        }
    }
    return 1;
}

/* @draft 0x005F690A ff7 func_005F690A */
int func_005F690A(void)
{
    u16 local_8a;
    u16 local_4i;

    for (local_4i = 0; local_4i < D_00CB0574; local_4i++) {
        for (local_8a = 0; local_8a < D_00CB0572; local_8a++) {
            if (D_00CB0568 == 1) {
                D_00CB056C[local_4i * D_00CB0572 + local_8a].f00 = D_00CB056C[local_4i * D_00CB0572 + local_8a].f02 * 48 / 128 * 0x400 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f03 * 48 / 128 * 32 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f04 * 48 / 128;
            } else {
                D_00CB056C[local_4i * D_00CB0572 + local_8a].f00 = D_00CB056C[local_4i * D_00CB0572 + local_8a].f02 * 48 / 128 * 0x800 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f03 * 48 / 128 * 64 | D_00CB056C[local_4i * D_00CB0572 + local_8a].f04 * 48 / 128;
            }
        }
    }
    return 1;
}

/* @draft 0x005F6B5D ff7 func_005F6B5D */
int func_005F6B5D(int *arg0)
{
    int *local_4i;

    local_4i = arg0;
    D_00CB0508 = *local_4i;
    local_4i++;
    D_00CB050C = *local_4i;
    local_4i++;
    D_00CB0514 = *local_4i;
    local_4i++;
    D_00CB0518 = *local_4i & 0xffff;
    D_00CB051A = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CB051C = *local_4i & 0xffff;
    D_00CB051E = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CB0510 = local_4i;
    *(int *)&local_4i += ((u32)(D_00CB0514 - 12) >> 2) * 4;
    D_00CB0528 = *local_4i;
    local_4i++;
    D_00CB052C = *local_4i & 0xffff;
    D_00CB052E = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CB0530 = (u16)(*local_4i & 0xffff) * 2;
    D_00CB0532 = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CB0524 = local_4i;
    if (!func_005F5EFC(D_00CB051C, D_00CB051E, (u16 *)D_00CB0510)) {
        return 0;
    }
    local_4i = (int *)((int)local_4i + (D_00CB0528 >> 2) * 4 + (-12));
    D_00CB0558 = *local_4i;
    local_4i++;
    D_00CB055C = *local_4i & 0xffff;
    D_00CB055E = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CB0560 = (u16)(*local_4i & 0xffff) * 2;
    D_00CB0562 = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CB0554 = local_4i;
    return 1;
}

/* @draft 0x005F6D64 ff7 func_005F6D64 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005F6D64(void)
{
    u16 local_38g;
    u16 local_34f;
    S_00428FFC_mC *local_30d;
    S_005F42BB_m4 *local_2Cf;
    int local_28a;
    int local_24o[8];
    S_005F42BB_m4 *local_4i;

    local_2Cf = func_0065F871(0x10000, "C:\\FF7\\condor\\cd_tim.cpp", 296);
    local_4i = local_2Cf;
    for (local_34f = 0; local_34f < 8; local_34f++) {
        local_2Cf = local_4i;
        sprintf((int)local_24o, (int)"map%d", local_34f);
        strcat((char *)(int)local_24o, ".tim");
        local_30d = func_00620480((char *)(int)local_24o, "wb");
        if (local_30d) {
            func_006206C9(local_30d, D_00CB0508);
            func_006206C9(local_30d, D_00CB050C);
            func_006206C9(local_30d, D_00CB0514);
            func_006206C9(local_30d, D_00CB051A << 16 | D_00CB0518);
            func_006206C9(local_30d, D_00CB051E << 16 | D_00CB051C);
            func_00620623(local_30d, (char *)D_00CB0510, D_00CB0514 - 12);
            func_006206C9(local_30d, 0x1000c);
            func_006206C9(local_30d, D_00CB052E << 16 | D_00CB052C);
            func_006206C9(local_30d, D_00CB0530 / 4 | 0x1000000);
            local_28a = (int)D_00CB0524 + local_34f / 2 * 256 * 512 + local_34f % 2 * 256;
            for (local_38g = 0; local_38g < 256; local_38g++) {
                memcpy((char *)local_2Cf, (char *)local_28a, 256);
                *(int *)&local_2Cf += 256;
                local_28a += 512;
            }
            func_00620623(local_30d, (char *)local_4i, 0x10000);
            func_0062049E(local_30d);
        }
    }
    func_0065F610((int)local_2Cf, "C:\\FF7\\condor\\cd_tim.cpp", 331);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005F6FBC ff7 func_005F6FBC */
int func_005F6FBC(int *arg0)
{
    if (func_005F6B5D(arg0)) {
        D_00CB0504 = func_005FA8F5(D_00CB0530, D_00CB0532);
        if (D_00CB0504) {
            func_005F5D3B((s16 *)D_00CB0504, (S_005F5D3B_C *)&D_00CB0568, (u8 *)D_00CB0524, D_00CB0530, D_00CB0532, D_00CB0530 * 2);
        }
    }
    return 1;
}

/* @draft 0x005F7035 ff7 func_005F7035 */
int func_005F7035(int *arg0)
{
    if (func_005F6B5D(arg0)) {
        D_00CB04F8 = func_005FA8F5(D_00CB0530 * 2, D_00CB0532 * 2);
        D_00CB04FC = func_005FA8F5(D_00CB0530 * 2, D_00CB0532 * 2);
        D_00CB0500 = func_005FA8F5(D_00CB0530 * 2, D_00CB0532 * 2);
        if (D_00CB04F8) {
            func_005F5C06((int *)D_00CB04F8, (S_005F5C06_C *)&D_00CB0568, (u8 *)D_00CB0524, D_00CB0530, D_00CB0532, D_00CB0530 * 2);
        }
        if (D_00CB04FC && func_005F66B7()) {
            func_005F5C06((int *)D_00CB04FC, (S_005F5C06_C *)&D_00CB0568, (u8 *)D_00CB0524, D_00CB0530, D_00CB0532, D_00CB0530 * 2);
        }
        if (D_00CB0500 && func_005F690A()) {
            func_005F5C06((int *)D_00CB0500, (S_005F5C06_C *)&D_00CB0568, (u8 *)D_00CB0524, D_00CB0530, D_00CB0532, D_00CB0530 * 2);
        }
    }
    return 1;
}

/* @draft 0x005F718D ff7 func_005F718D */
void func_005F718D(int *arg0, S_005F42BB_m4 *arg1, S_005F718D_10 *arg2, S_005F718D_14 *arg3, int arg4)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    if (!arg0) {
    } else {
        if (func_005FA6F2(arg0, (int *)(int)&local_4i, (int *)(int)&local_8a)) {
            local_4i += (((u32)(arg3->f04 * local_8a) >> 1) + arg3->f00) * 2;
            *(int *)&arg1 += (arg2->f04 * arg4 + arg2->f00) * 2;
            func_0069A57B(D_00C51FF0 * 2, arg2->f0C - arg2->f04, arg4 * 2 - D_00C51FF0 * 2, local_8a - D_00C51FF0 * 2, (int)arg1, local_4i);
            func_005FA74D(arg0);
        }
    }
}

/* @draft 0x005F7245 ff7 func_005F7245 */
void func_005F7245(int arg0, S_005F42BB_m4 *arg1, S_005F7245_10 *arg2, S_005F7245_14 *arg3, int arg4, int arg5)
{
    int local_4i;

    local_4i = 0;
    if (!arg0) {
    } else {
        arg0 += (arg3->f04 * arg5 / 2 + arg3->f00) * 2;
        *(int *)&arg1 += (arg2->f04 * arg4 + arg2->f00) * 2;
        func_0069A57B(D_00C51FF0 * 2, arg2->f0C - arg2->f04, arg4 * 2 - D_00C51FF0 * 2, arg5 - D_00C51FF0 * 2, (int)arg1, arg0);
    }
}

/* WHAT IT DOES: Scales three colour parts and packs them into a 16-bit pixel.
 * HOW: Multiplies each part by the scale and divides by 128. The first part goes to bit 10 when
 *      D_00CB0568 is 1, and to bit 11 when it is not. The second goes to bit 5, the third to bit 0.
 * Entry: the three parts, and the scale, where 128 leaves a part as it is.
 * Exit: the pixel. */
/* @implements 0x005F72D4 ff7 func_005F72D4 */
s16 func_005F72D4(u8 arg0, u8 arg1, u8 arg2, u16 arg3)
{
    s16 local_4i;

    if (D_00CB0568 == 1) {
        local_4i = arg0 * arg3 / 128 * 0x400 | arg1 * arg3 / 128 * 32 | arg2 * arg3 / 128;
    } else {
        local_4i = arg0 * arg3 / 128 * 0x800 | arg1 * arg3 / 128 * 32 | arg2 * arg3 / 128;
    }
    return local_4i;
}

/* @draft 0x005F73B9 ff7 func_005F73B9 */
int func_005F73B9(int *arg0, s16 *arg1, u16 arg2, u16 arg3, u16 arg4, s16 arg5)
{
    u32 local_28k;
    u16 local_24i;
    u16 local_20f;
    int *local_1Cg;
    u8 local_18e;
    int *local_14c;
    u16 local_10a;
    u8 local_Ci;
    u8 local_8h;
    int local_4i;

    local_1Cg = 0;
    local_14c = 0;
    if (!arg0) {
        return 0;
    }
    if (func_005FA6F2(arg0, (int *)(int)&local_1Cg, (int *)(int)&local_28k)) {
        local_14c = local_1Cg;
        for (local_20f = arg3; local_20f < arg3 + 220; local_20f++) {
            for (local_24i = arg2; local_24i < arg2 + 320; local_24i++) {
                local_10a = arg1[(local_20f * arg4 * 2 + local_24i * 2)];
                if (D_00CB0568 == 1) {
                    local_Ci = (u32)(local_10a & D_00CB093C) >> 10;
                    local_18e = (u32)(local_10a & D_00CB0940) >> 5;
                    local_8h = local_10a & D_00CB0944;
                    local_10a = func_005F72D4(local_Ci, local_18e, local_8h, arg5);
                } else {
                    local_Ci = (u32)(local_10a & D_00CB093C) >> 11;
                    local_18e = (u32)(local_10a & D_00CB0940) >> 5;
                    local_8h = local_10a & D_00CB0944;
                    local_10a = func_005F72D4(local_Ci, local_18e, local_8h, arg5);
                }
                local_4i = local_10a << 16 | local_10a;
                local_14c[(((local_20f - arg3 + 10) * local_28k >> 2) * 2 + (local_24i - arg2))] = local_4i;
                local_14c[(((local_20f - arg3 + 10) * local_28k >> 2) * 2 + (local_28k >> 2) + (local_24i - arg2))] = local_4i;
            }
        }
        func_005FA74D(arg0);
    }
    return 1;
}
