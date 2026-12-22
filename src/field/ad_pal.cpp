#include "game.h"

/* @draft 0x00646BB0 ff7 func_00646BB0 */
s16 func_00646BB0(u16 arg0, int arg1)
{
    s16 local_4i;

    local_4i = arg0;
    switch (arg1) {
    case 0:
    case 1:
        if (!D_00CF1468) {
            local_4i = (arg0 & 0x1f) * 0x400 | arg0 & 0x3e0 | (arg0 & 0x7c00) >> 10;
        } else {
            local_4i = (arg0 & 0x1f) * 0x800 | (arg0 & 0x3e0) * 2 | (arg0 & 0x7c00) >> 10;
        }
        break;
    case 2:
        if (!arg0) {
            local_4i = 0;
        } else if (arg0 == 0x8000) {
            if (!D_00CF1468) {
                local_4i = 0x421;
            } else {
                local_4i = 0x821;
            }
        } else if (!D_00CF1468) {
            local_4i = (arg0 & 0x1f) * 0x400 | arg0 & 0x3e0 | (arg0 & 0x7c00) >> 10;
        } else {
            local_4i = (arg0 & 0x1f) * 0x800 | (arg0 & 0x3e0) * 2 | (arg0 & 0x7c00) >> 10;
        }
    }
    return local_4i;
}

/* @draft 0x00646D22 ff7 func_00646D22 */
s16 func_00646D22(u16 arg0, int arg1)
{
    s16 local_10i;
    u8 local_Cd;
    u8 local_8e;
    u8 local_4i;

    local_10i = arg0;
    switch (arg1) {
    case 2:
        if (!arg0) {
            local_10i = 0;
        } else if (arg0 == 0x8000) {
            if (!D_00CF1468) {
                local_10i = 0x421;
            } else {
                local_10i = 0x821;
            }
        } else {
            local_8e = 255 - arg0 & 0x1f;
            local_Cd = 255 - ((arg0 & 0x3e0) >> 5);
            local_4i = 255 - ((arg0 & 0x7c00) >> 10);
            if (!D_00CF1468) {
                local_10i = local_8e * 0x400 | local_Cd * 32 | local_4i;
            } else {
                local_10i = local_8e * 0x800 | local_Cd * 2 | local_4i >> 10;
            }
        }
    }
    return local_10i;
}

/* @draft 0x00646E35 ff7 func_00646E35 */
s16 func_00646E35(u16 arg0, int arg1, u8 *arg2, u8 *arg3, u8 *arg4)
{
    s16 local_4i;

    local_4i = arg0;
    switch (arg1) {
    case 0:
    case 1:
        *arg2 = (arg0 & 0x1f) * 255 / 31;
        *arg3 = ((arg0 & 0x3e0) >> 5) * 255 / 31;
        *arg4 = ((arg0 & 0x7c00) >> 10) * 255 / 31;
        break;
    case 2:
        *arg2 = arg0 & 0x1f;
        *arg3 = (arg0 & 0x7c00) >> 10;
        *arg4 = (arg0 & 0x3e0) >> 5;
    }
    return local_4i;
}

/* @draft 0x00646F10 ff7 func_00646F10 */
void func_00646F10(int arg0)
{
    u16 local_4i;

    func_00646FD0();
    if (!D_00CF1730) {
        D_00CF1730 = (P_00CF1730 *)func_0065F871(arg0 * 0x40c, "C:\\FF7\\field\\src\\ad_pal.cpp", 166);
        if (D_00CF1730) {
            for (local_4i = 0; local_4i < arg0; local_4i++) {
                D_00CF1730[local_4i].f408 = arg0;
                D_00CF1730[local_4i].f404 = 0;
                D_00CF1730[local_4i].f00 = 256;
            }
        }
    }
}

/* @draft 0x00646FD0 ff7 func_00646FD0 */
void func_00646FD0(void)
{
    if (D_00CF1730) {
        func_0065F610((int)D_00CF1730, "C:\\FF7\\field\\src\\ad_pal.cpp", 182);
        D_00CF1730 = 0;
    }
}

/* @draft 0x00647000 ff7 func_00647000 */
int func_00647000(u16 arg0, u16 arg1, u16 *arg2, int arg3)
{
    u16 local_14i;
    u16 local_10d;
    u16 local_Cf;
    s16 local_8f;
    s16 local_4i;

    local_14i = 0;
    local_4i = 0;
    D_00CF1724 = 0;
    if (!arg2) {
        return 0;
    }
    if (arg3 == 2) {
        D_00CF1470 = 2;
        D_00CF16FE = 2;
        return 1;
    }
    D_00CF1724 = func_0065F871(0x406, "C:\\FF7\\field\\src\\ad_pal.cpp", 205);
    if (!D_00CF1724) {
        return 0;
    }
    D_00CF1470 = 1;
    if (D_00CF1468) {
        D_00CF16F0 = 1;
    } else {
        D_00CF16F0 = 0;
    }
    D_00CF16F8 = arg1;
    D_00CF16FC = 0;
    D_00CF16FE = arg3;
    D_00CF16FA = arg0;
    if (D_00CF16F4) {
        func_0065F610((int)D_00CF16F4, "C:\\FF7\\field\\src\\ad_pal.cpp", 220);
        D_00CF16F4 = 0;
    }
    if (D_00CF146C && D_00CF0908) {
        func_00646F10(arg1);
        for (local_Cf = 0; local_Cf < arg1; local_Cf++) {
            local_8f = arg2[local_Cf * arg0];
            local_14i = 0;
            for (local_10d = 0; local_10d < arg0; local_10d++) {
                if (!arg2[(local_Cf * arg0 + local_10d)]) {
                    *(int *)((char *)D_00CF1730 + local_Cf * 1036 + local_14i * 4 + 4) = local_10d;
                    if (!local_14i) {
                        arg2[(local_Cf * arg0 + local_10d)] = local_8f;
                        if (!local_10d) {
                            D_00CF1730[local_Cf].f00 = 256;
                        } else {
                            D_00CF1730[local_Cf].f00 = local_10d;
                        }
                    }
                    local_14i++;
                }
            }
            if (local_14i > 0) {
                arg2[local_Cf * arg0] = 0;
                D_00CF1730[local_Cf].f404 = local_14i;
                D_00CF1700[local_Cf] = 1;
            } else {
                D_00CF1730[local_Cf].f404 = 0;
                D_00CF1700[local_Cf] = 0;
            }
        }
    }
    D_00CF16F4 = (P_00CF16F4 *)func_0065F871(arg1 * arg0 * 12 + 1, "C:\\FF7\\field\\src\\ad_pal.cpp", 256);
    if (!D_00CF16F4) {
        return 0;
    }
    for (local_Cf = 0; local_Cf < arg1; local_Cf++) {
        for (local_10d = 0; local_10d < arg0; local_10d++) {
            D_00CF16F4[local_Cf * arg0 + local_10d].f08 = 0;
            D_00CF16F4[local_Cf * arg0 + local_10d].f07 = 0;
            if (!*(u16 *)((char *)arg2 + (local_Cf * arg0) * 2 + local_10d * 2)) {
                D_00CF16F4[local_Cf * arg0 + local_10d].f06 = 0;
                D_00CF16F4[local_Cf * arg0 + local_10d].f00 = 0;
                D_00CF16F4[local_Cf * arg0 + local_10d].f02 = 0;
                D_00CF16F4[local_Cf * arg0 + local_10d].f03 = 0;
                D_00CF16F4[local_Cf * arg0 + local_10d].f04 = 0;
                D_00CF16F4[local_Cf * arg0 + local_10d].f05 = 255;
            } else if (*(u16 *)((char *)arg2 + (local_Cf * arg0) * 2 + local_10d * 2) & 0x8000) {
                if (*(u16 *)((char *)arg2 + (local_Cf * arg0) * 2 + local_10d * 2) & 0x7fff) {
                    D_00CF16F4[local_Cf * arg0 + local_10d].f06 = 1;
                    D_00CF16F4[local_Cf * arg0 + local_10d].f00 = func_00646BB0(*(s16 *)((char *)arg2 + (local_Cf * arg0) * 2 + local_10d * 2), arg3);
                    func_00646E35(*(s16 *)((char *)arg2 + (local_Cf * arg0) * 2 + local_10d * 2), arg3, (u8 *)((int)D_00CF16F4 + (local_Cf * arg0 + local_10d) * 12 + 2), (u8 *)((int)D_00CF16F4 + (local_Cf * arg0 + local_10d) * 12 + 3), (u8 *)((int)D_00CF16F4 + (local_Cf * arg0 + local_10d) * 12 + 4));
                    D_00CF16F4[local_Cf * arg0 + local_10d].f05 = 255;
                } else {
                    D_00CF16F4[local_Cf * arg0 + local_10d].f06 = 3;
                    if (!D_00CF1468) {
                        D_00CF16F4[local_Cf * arg0 + local_10d].f00 = 1;
                    } else {
                        D_00CF16F4[local_Cf * arg0 + local_10d].f00 = 1;
                    }
                    D_00CF16F4[local_Cf * arg0 + local_10d].f05 = 255;
                    D_00CF16F4[local_Cf * arg0 + local_10d].f02 = 1;
                    D_00CF16F4[local_Cf * arg0 + local_10d].f03 = 1;
                    D_00CF16F4[local_Cf * arg0 + local_10d].f04 = 1;
                }
            } else {
                D_00CF16F4[local_Cf * arg0 + local_10d].f06 = 2;
                D_00CF16F4[local_Cf * arg0 + local_10d].f00 = func_00646BB0(*(s16 *)((char *)arg2 + (local_Cf * arg0) * 2 + local_10d * 2), arg3);
                func_00646E35(*(s16 *)((char *)arg2 + (local_Cf * arg0) * 2 + local_10d * 2), arg3, (u8 *)((int)D_00CF16F4 + (local_Cf * arg0 + local_10d) * 12 + 2), (u8 *)((int)D_00CF16F4 + (local_Cf * arg0 + local_10d) * 12 + 3), (u8 *)((int)D_00CF16F4 + (local_Cf * arg0 + local_10d) * 12 + 4));
                D_00CF16F4[local_Cf * arg0 + local_10d].f05 = 255;
                if ((D_00CF0B18 == 120 || D_00CF0B18 == 218) && (!D_00CF16F4[local_Cf * arg0 + local_10d].f02 && (!D_00CF16F4[local_Cf * arg0 + local_10d].f03 && D_00CF16F4[local_Cf * arg0 + local_10d].f04 <= 20))) {
                    D_00CF16F4[local_Cf * arg0 + local_10d].f06 = 3;
                    if (!D_00CF1468) {
                        D_00CF16F4[local_Cf * arg0 + local_10d].f00 = 0;
                    } else {
                        D_00CF16F4[local_Cf * arg0 + local_10d].f00 = 0;
                    }
                    D_00CF16F4[local_Cf * arg0 + local_10d].f05 = 255;
                    D_00CF16F4[local_Cf * arg0 + local_10d].f02 = 0;
                    D_00CF16F4[local_Cf * arg0 + local_10d].f03 = 0;
                    D_00CF16F4[local_Cf * arg0 + local_10d].f04 = 1;
                }
            }
        }
    }
    D_00CF1728 = 0;
    return 1;
}

/* @draft 0x00647C29 ff7 func_00647C29 */
int func_00647C29(S_00647C29_8 *arg0, u16 *arg1, int arg2)
{
    u16 local_8a;
    u16 local_4i;

    if (!arg1) {
        return 0;
    }
    if (arg2 == 2) {
        return 0;
    }
    if (!D_00CF16F4) {
        return 0;
    }
    for (local_4i = arg0->f04; local_4i < arg0->f04 + arg0->f0C; local_4i++) {
        for (local_8a = arg0->f00; local_8a < arg0->f00 + arg0->f08; local_8a++) {
            D_00CF16F4[local_4i * D_00CF16FA + local_8a].f08 = 1;
            if (!*(u16 *)((char *)arg1 + (local_4i * D_00CF16FA) * 2 + local_8a * 2)) {
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f06 = 0;
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f00 = 0;
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f02 = 0;
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f03 = 0;
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f04 = 0;
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f05 = 255;
            } else if (*(u16 *)((char *)arg1 + (local_4i * D_00CF16FA) * 2 + local_8a * 2) & 0x8000) {
                if (*(u16 *)((char *)arg1 + (local_4i * D_00CF16FA) * 2 + local_8a * 2) & 0x7fff) {
                    D_00CF16F4[local_4i * D_00CF16FA + local_8a].f06 = 1;
                    D_00CF16F4[local_4i * D_00CF16FA + local_8a].f00 = func_00646BB0(*(s16 *)((char *)arg1 + (local_4i * D_00CF16FA) * 2 + local_8a * 2), arg2);
                    func_00646E35(*(s16 *)((char *)arg1 + (local_4i * D_00CF16FA) * 2 + local_8a * 2), arg2, (u8 *)((int)D_00CF16F4 + (local_4i * D_00CF16FA + local_8a) * 12 + 2), (u8 *)((int)D_00CF16F4 + (local_4i * D_00CF16FA + local_8a) * 12 + 3), (u8 *)((int)D_00CF16F4 + (local_4i * D_00CF16FA + local_8a) * 12 + 4));
                    D_00CF16F4[local_4i * D_00CF16FA + local_8a].f05 = 255;
                } else {
                    D_00CF16F4[local_4i * D_00CF16FA + local_8a].f06 = 3;
                    if (!D_00CF1468) {
                        D_00CF16F4[local_4i * D_00CF16FA + local_8a].f00 = 1;
                    } else {
                        D_00CF16F4[local_4i * D_00CF16FA + local_8a].f00 = 1;
                    }
                    D_00CF16F4[local_4i * D_00CF16FA + local_8a].f05 = 255;
                    D_00CF16F4[local_4i * D_00CF16FA + local_8a].f02 = 1;
                    D_00CF16F4[local_4i * D_00CF16FA + local_8a].f03 = 1;
                    D_00CF16F4[local_4i * D_00CF16FA + local_8a].f04 = 1;
                }
            } else {
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f06 = 2;
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f00 = func_00646BB0(*(s16 *)((char *)arg1 + (local_4i * D_00CF16FA) * 2 + local_8a * 2), arg2);
                func_00646E35(*(s16 *)((char *)arg1 + (local_4i * D_00CF16FA) * 2 + local_8a * 2), arg2, (u8 *)((int)D_00CF16F4 + (local_4i * D_00CF16FA + local_8a) * 12 + 2), (u8 *)((int)D_00CF16F4 + (local_4i * D_00CF16FA + local_8a) * 12 + 3), (u8 *)((int)D_00CF16F4 + (local_4i * D_00CF16FA + local_8a) * 12 + 4));
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f05 = 255;
            }
        }
    }
    D_00CF1728 = 0;
    return 1;
}

/* @draft 0x006482F8 ff7 func_006482F8 */
int func_006482F8(u16 arg0, u16 arg1, u16 *arg2, int arg3)
{
    u16 local_8a;
    u16 local_4i;

    if (!arg2) {
        return 0;
    }
    if (D_00CF1468) {
        D_00CF16F0 = 1;
    } else {
        D_00CF16F0 = 0;
    }
    D_00CF16D0 = arg1;
    D_00CF16D4 = 0;
    D_00CF16D6 = arg3;
    D_00CF16D2 = arg0;
    if (D_00CF16CC) {
        func_0065F610((int)D_00CF16CC, "C:\\FF7\\field\\src\\ad_pal.cpp", 449);
        D_00CF16CC = 0;
    }
    D_00CF16CC = (P_00CF16CC *)func_0065F871(arg1 * arg0 * 12 + 1, "C:\\FF7\\field\\src\\ad_pal.cpp", 453);
    if (!D_00CF16CC) {
        return 0;
    }
    for (local_4i = 0; local_4i < arg1; local_4i++) {
        for (local_8a = 0; local_8a < arg0; local_8a++) {
            if (!*(u16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2)) {
                D_00CF16CC[local_4i * arg0 + local_8a].f06 = 0;
                D_00CF16CC[local_4i * arg0 + local_8a].f00 = 0;
            } else if (*(u16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2) & 0x8000) {
                if (*(u16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2) & 1) {
                    D_00CF16CC[local_4i * arg0 + local_8a].f06 = 1;
                    D_00CF16CC[local_4i * arg0 + local_8a].f00 = func_00646BB0(*(s16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2), arg3);
                } else {
                    D_00CF16CC[local_4i * arg0 + local_8a].f06 = 3;
                    if (!D_00CF1468) {
                        D_00CF16CC[local_4i * arg0 + local_8a].f00 = 1;
                    } else {
                        D_00CF16CC[local_4i * arg0 + local_8a].f00 = 1;
                    }
                }
            } else {
                D_00CF16CC[local_4i * arg0 + local_8a].f06 = 2;
                D_00CF16CC[local_4i * arg0 + local_8a].f00 = func_00646BB0(*(s16 *)((char *)arg2 + (local_4i * arg0) * 2 + local_8a * 2), arg3);
            }
        }
    }
    return 1;
}

/* @draft 0x006486E2 ff7 func_006486E2 */
void func_006486E2(u16 arg0)
{
    if (arg0 < D_00CF16F8) {
        D_00CF16FC = arg0;
    }
}

/* @draft 0x00648707 ff7 func_00648707 */
void func_00648707(void)
{
    if (D_00CF1724) {
        func_0065F610((int)D_00CF1724, "C:\\FF7\\field\\src\\ad_pal.cpp", 502);
        D_00CF1724 = 0;
    }
    if (D_00CF16F4) {
        func_0065F610((int)D_00CF16F4, "C:\\FF7\\field\\src\\ad_pal.cpp", 507);
        D_00CF16F4 = 0;
    }
    if (D_00CF16CC) {
        func_0065F610((int)D_00CF16CC, "C:\\FF7\\field\\src\\ad_pal.cpp", 512);
        D_00CF16CC = 0;
    }
}

/* @draft 0x0064878F ff7 func_0064878F */
int func_0064878F(void)
{
    D_00CF1714 = (u16 *)((int (*)(int, int, int, int))func_0069B250)(0, 0x3fe00000, 16, (int)D_00CF13D0);
    if (!D_00CF1714) {
        return 0;
    }
    D_00CF1718 = (u16 *)((int (*)(int, int, int, int))func_0069B250)(0, 0x3fd00000, 16, (int)D_00CF13D0);
    if (!D_00CF1718) {
        return 0;
    }
    D_00CF171C = func_0069B383(16, (S_00428FFC_mC *)D_00CF13D0);
    if (!D_00CF171C) {
        return 0;
    }
    D_00CF1720 = func_0069B4AC(16, (S_00428FFC_mC *)D_00CF13D0);
    if (!D_00CF1720) {
        return 0;
    }
    return 1;
}

/* @draft 0x0064882B ff7 func_0064882B */
void func_0064882B(void)
{
    if (D_00CF146C) {
        return;
    }
    if (D_00CF1714) {
        func_0065F610((int)D_00CF1714, "C:\\FF7\\field\\src\\ad_pal.cpp", 547);
        D_00CF1714 = 0;
    }
    if (D_00CF1718) {
        func_0065F610((int)D_00CF1718, "C:\\FF7\\field\\src\\ad_pal.cpp", 552);
        D_00CF1718 = 0;
    }
    if (D_00CF171C) {
        func_0065F610((int)D_00CF171C, "C:\\FF7\\field\\src\\ad_pal.cpp", 557);
        D_00CF171C = 0;
    }
    if (D_00CF1720) {
        func_0065F610((int)D_00CF1720, "C:\\FF7\\field\\src\\ad_pal.cpp", 562);
        D_00CF1720 = 0;
    }
}

/* @draft 0x006488EC ff7 func_006488EC */
u16 func_006488EC(u16 arg0, u16 arg1, int arg2, int arg3)
{
    u16 local_4i;

    if (!arg1) {
        return arg0;
    }
    if (arg3) {
        local_4i = arg1;
    } else {
        local_4i = func_006489EE(arg1, arg2);
    }
    if (!arg2) {
        return D_00CF1714[arg0] + local_4i;
    }
    if (arg2 == 1) {
        return D_00CF171C[(D_00CF1714[arg0] + local_4i)];
    }
    if (arg2 == 2) {
        return D_00CF1720[(D_00CF1714[arg0] - local_4i)];
    }
    if (arg2 == 3) {
        return D_00CF171C[(D_00CF1714[arg0] + local_4i)];
    }
    return 0;
}

/* @draft 0x006489EE ff7 func_006489EE */
s16 func_006489EE(u16 arg0, int arg1)
{
    if (!arg0) {
        return 0;
    }
    if (!arg1) {
        return D_00CF1714[arg0];
    }
    if (arg1 == 1) {
        return D_00CF1714[arg0];
    }
    if (arg1 == 2) {
        return D_00CF1714[arg0];
    }
    if (arg1 == 3) {
        return D_00CF1714[D_00CF1718[arg0]];
    }
    return 0;
}

/* @draft 0x00648A7D ff7 func_00648A7D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00648A7D(S_00648A7D_8 *arg0, int arg1)
{
    u16 local_10i;
    u16 local_Cd;
    int *local_8e;
    u16 local_4i;

    local_8e = D_00CF0BB0;
    if (arg0->f00 < 0) {
        local_10i = 0;
    } else {
        local_10i = arg0->f00;
    }
    if (arg0->f04 < 480) {
        local_Cd = 480;
    } else {
        local_Cd = arg0->f04;
    }
    if (local_Cd + arg0->f0C + (-480) > D_00CF16F8 + 2) {
    } else {
        for (local_4i = local_Cd - 480; local_4i < local_Cd + arg0->f0C + (-480); local_4i++) {
            if (local_4i < D_00CF16F8) {
                memcpy((char *)arg1, (char *)((int)local_8e + local_4i * D_00CF0BBC * 2 + local_10i * 2), arg0->f08 * 2);
            } else {
                memcpy((char *)arg1, (char *)((int)D_00CF1724 + (local_4i - D_00CF16F8) * D_00CF0BBC + local_10i), arg0->f08 * 2);
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00648BE1 ff7 func_00648BE1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00648BE1(S_00648BE1_8 *arg0, int arg1)
{
    u16 local_410j;
    u16 local_40Ch;
    int *local_408d;
    u16 local_404o;
    int local_400n[256];

    local_408d = D_00CF0BB0;
    if (arg0->f00 < 0) {
        local_410j = 0;
    } else {
        local_410j = arg0->f00;
    }
    if (arg0->f04 < 480) {
        local_40Ch = 0;
    } else {
        local_40Ch = arg0->f04 - 480;
    }
    arg0->f04 -= 480;
    if (local_40Ch + arg0->f0C > D_00CF16F8 + 2) {
    } else {
        for (local_404o = local_40Ch; local_404o < local_40Ch + arg0->f0C; local_404o++) {
            if (local_404o < D_00CF16F8) {
                memcpy((char *)((int)local_408d + local_404o * D_00CF0BBC * 2 + local_410j * 2), (char *)arg1, arg0->f08 * 2);
            } else {
                memcpy((char *)((int)D_00CF1724 + (local_404o - D_00CF16F8) * D_00CF0BBC + local_410j), (char *)arg1, arg0->f08 * 2);
            }
        }
        for (local_404o = arg0->f04; local_404o < arg0->f04 + arg0->f0C; local_404o++) {
            func_00648E15(arg0, (u16 *)local_408d, (S_00648E15_10 *)(int)local_400n, local_404o);
            func_0063A138(0, arg0->f08, (int)local_400n, local_404o * 256 + arg0->f00);
        }
        D_00CF1728 = 1;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00648E15 ff7 func_00648E15 */
int func_00648E15(S_00648BE1_8 *arg0, u16 *arg1, S_00648E15_10 *arg2, u16 arg3)
{
    u16 local_4i;

    if (!arg1) {
        return 0;
    }
    for (local_4i = arg0->f00; local_4i < arg0->f00 + arg0->f08; local_4i++) {
        if (!*(u16 *)((char *)arg1 + (arg3 * D_00CF16FA) * 2 + local_4i * 2)) {
            arg2[local_4i - arg0->f00].f02 = 0;
            arg2[local_4i - arg0->f00].f01 = 0;
            arg2[local_4i - arg0->f00].f00 = 0;
            arg2[local_4i - arg0->f00].f03 = 255;
        } else if (*(u16 *)((char *)arg1 + (arg3 * D_00CF16FA) * 2 + local_4i * 2) & 0x8000) {
            if (*(u16 *)((char *)arg1 + (arg3 * D_00CF16FA) * 2 + local_4i * 2) & 0x7fff) {
                func_00646E35(*(s16 *)((char *)arg1 + (arg3 * D_00CF16FA) * 2 + local_4i * 2), 1, (u8 *)((int)arg2 + (local_4i - arg0->f00) * 4 + 2), (u8 *)((int)arg2 + (local_4i - arg0->f00) * 4 + 1), (u8 *)((int)arg2 + (local_4i - arg0->f00) * 4));
                arg2[local_4i - arg0->f00].f03 = 255;
            } else {
                arg2[local_4i - arg0->f00].f03 = 255;
                arg2[local_4i - arg0->f00].f02 = 1;
                arg2[local_4i - arg0->f00].f01 = 1;
                arg2[local_4i - arg0->f00].f00 = 1;
            }
        } else {
            func_00646E35(*(s16 *)((char *)arg1 + (arg3 * D_00CF16FA) * 2 + local_4i * 2), 1, (u8 *)((int)arg2 + (local_4i - arg0->f00) * 4 + 2), (u8 *)((int)arg2 + (local_4i - arg0->f00) * 4 + 1), (u8 *)((int)arg2 + (local_4i - arg0->f00) * 4));
            arg2[local_4i - arg0->f00].f03 = 255;
        }
    }
    return 1;
}

/* @draft 0x006490C7 ff7 func_006490C7 */
void func_006490C7(void)
{
    u16 local_8a;
    u16 local_4i;

    if (!D_00CF16F4) {
    } else {
        for (local_4i = 0; local_4i < D_00CF16F8; local_4i++) {
            for (local_8a = 0; local_8a < D_00CF16FA; local_8a++) {
                D_00CF16F4[local_4i * D_00CF16FA + local_8a].f08 = 0;
            }
        }
    }
}

/* @draft 0x00649167 ff7 func_00649167 */
void func_00649167(void)
{
    if (!D_00CF1728) {
    } else {
        D_00CF172C = 1;
        D_00CF1728 = 0;
    }
}

/* @draft 0x0064918B ff7 func_0064918B */
void func_0064918B(void)
{
    D_00CF172C = 0;
}

/* @draft 0x0064919A ff7 func_0064919A */
int func_0064919A(void)
{
    return D_00CF172C;
}
