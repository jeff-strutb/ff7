#include "game.h"

/* @draft 0x006077F0 ff7 func_006077F0 */
void func_006077F0(void)
{
}

/* @draft 0x006077F5 ff7 func_006077F5 */
void func_006077F5(void)
{
    s16 local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (D_00C53350[local_4i].f00) {
            D_00C53350[local_4i].f00++;
            local_8a = D_00C53350[local_4i].f00 & 0x7fff;
            if ((local_8a & 0x7fff) == 2) {
                if (!(D_00C53350[local_4i].f00 & 0x8000)) {
                    func_00609142(local_4i + 59, 0);
                } else {
                    func_00609142(local_4i + 59, 4);
                }
            }
            if (local_8a >= 36) {
                D_00C53350[local_4i].f00 = 0;
            } else {
                D_00C6453A[local_4i + 59].f04 = D_00C53350[local_4i].f04;
                D_00C6453A[local_4i + 59].f06 = D_00C53350[local_4i].f06 - (local_8a >> 1);
                if (D_00C53350[local_4i].f08) {
                    D_00C6453A[D_00C53350[local_4i].f08 + 59].f04 = D_00C53350[local_4i].f04;
                    D_00C6453A[D_00C53350[local_4i].f08 + 59].f06 = D_00C53350[local_4i].f06 - (local_8a >> 1);
                    if (!D_00C6453A[local_4i + 59].f1E) {
                        func_00607C35(D_00C53350[local_4i].f08 + 59, 0xffff, 0);
                    } else {
                        func_0060861B(D_00C53350[local_4i].f08 + 59, 0xffff, 0);
                    }
                }
                D_00C6453A[D_00C53350[local_4i].f0C + 59].f04 = D_00C53350[local_4i].f04 + 8;
                D_00C6453A[D_00C53350[local_4i].f0C + 59].f06 = D_00C53350[local_4i].f06 - (local_8a >> 1);
                if (!D_00C6453A[local_4i + 59].f1E) {
                    func_00607C35(D_00C53350[local_4i].f0C + 59, 0xffff, 0);
                } else {
                    func_0060861B(D_00C53350[local_4i].f0C + 59, 0xffff, 0);
                }
            }
        }
    }
}

/* @draft 0x00607A75 ff7 func_00607A75 */
s16 func_00607A75(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (!D_00C53350[local_4i].f00) {
            return local_4i;
        }
    }
    return 255;
}

/* @draft 0x00607AB2 ff7 func_00607AB2 */
void func_00607AB2(int arg0, int arg1)
{
    D_00C53350[arg0].f08 = arg1 % 100 / 10;
    D_00C53350[arg0].f0C = arg1 % 10;
    D_00CB0478++;
}

/* @draft 0x00607B01 ff7 func_00607B01 */
void func_00607B01(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, int arg7, int arg8, int arg9)
{
    func_00607B3D(arg0, arg1, arg2, arg3, arg4, arg6, arg5, arg7, arg8, arg9);
}

/* @draft 0x00607B3D ff7 func_00607B3D */
void func_00607B3D(u16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u16 arg5, u16 arg6, int arg7, int arg8, int arg9)
{
    u16 local_8a;
    S_00607B3D_m4 *local_4i;

    if (!arg5) {
        local_8a = 0;
    } else {
        local_8a = arg5 - 1;
    }
    local_4i = (S_00607B3D_m4 *)(arg0 * 40 + (int)D_00C64538);
    local_4i->f02 = arg1;
    local_4i->f04 = arg2;
    local_4i->f06 = 0;
    local_4i->f08 = 0;
    local_4i->f10 = arg9;
    local_4i->f00 = D_00C644FC;
    local_4i->f14 = arg7;
    local_4i->f18 = arg8;
    local_4i->f20 = arg6;
    if (arg5) {
        local_4i->f1C = 1;
        local_4i->f18 += 2;
    } else {
        local_4i->f1C = 0;
    }
    local_4i->f24 = local_8a;
    local_4i->f0A = arg3;
    local_4i->f0C = arg4;
}

/* @draft 0x00607C35 ff7 func_00607C35 */
void func_00607C35(u16 arg0, u16 arg1, u16 arg2)
{
    int local_34k;
    s16 local_30;
    int local_2Cl;
    S_007711EE_mC *local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    S_00607C35_m10 *local_10n;
    S_00607C35_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_Cj = (S_00607C35_mC *)(arg0 * 40 + (int)D_00C64538);
    if (arg1 != 0xffff) {
        local_Cj->f06 = arg1;
        local_Cj->f08 = arg2;
    }
    if (local_Cj->f14) {
        local_10n = local_Cj->f14;
        local_Cj->f06 += local_10n->f00;
        local_Cj->f08 += local_10n->f02;
    }
    local_30 = local_Cj->f06 - D_00C521B0;
    local_8h = local_Cj->f08 - D_00C521B4;
    if (D_00C51FE4 == 2) {
        if (local_Cj->f18 < 1 || local_Cj->f18 > 6) {
            local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2, local_Cj->f0A, local_Cj->f0C, local_Cj->f02, local_Cj->f04, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51C00[local_Cj->f18].f00);
            D_00C51C00[local_Cj->f18].f04 = 1;
        } else {
            local_18c = local_Cj->f0A * 2;
            local_14a = local_Cj->f02 * 2;
            local_20e = local_Cj->f0A * 2 + local_14a;
            local_24d = local_Cj->f0C * 2;
            local_1Ce = local_Cj->f04 * 2;
            local_2Cl = local_Cj->f0C * 2 + local_1Ce;
            if (local_20e <= 256 && local_2Cl <= 256) {
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2, local_18c, local_24d, local_14a, local_1Ce, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f00);
                D_00C51E30[local_Cj->f18 - 1].f04 = 1;
                return;
            }
            if (local_18c >= 256 && local_24d >= 256) {
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2, local_18c - 256, local_24d - 256, local_14a, local_1Ce, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f24);
                D_00C51E30[local_Cj->f18 - 1].f28 = 1;
                return;
            }
            if (local_18c >= 256 && local_2Cl <= 256) {
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2, local_18c - 256, local_24d, local_14a, local_1Ce, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f0C);
                D_00C51E30[local_Cj->f18 - 1].f10 = 1;
                return;
            }
            if (local_20e <= 256 && local_24d >= 256) {
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2, local_18c, local_24d - 256, local_14a, local_1Ce, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f18);
                D_00C51E30[local_Cj->f18 - 1].f1C = 1;
                return;
            }
            if (local_2Cl <= 256) {
                local_4i = local_20e - 256;
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + 20, local_Cj->f02 * 2 - local_4i, local_Cj->f04 * 2, local_18c, local_24d, local_14a - local_4i, local_1Ce, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f00);
                D_00C51E30[local_Cj->f18 - 1].f04 = 1;
                local_28f = func_00671C9F(local_30 * 2 + local_Cj->f02 * 2 - local_4i, local_8h * 2 + 20, local_4i, local_Cj->f04 * 2, 0, local_24d, local_4i, local_1Ce, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f0C);
                D_00C51E30[local_Cj->f18 - 1].f10 = 1;
                return;
            }
            if (local_24d >= 256) {
                local_4i = local_20e - 256;
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + 20, local_Cj->f02 * 2 - local_4i, local_Cj->f04 * 2, local_18c, local_24d - 256, local_14a - local_4i, local_1Ce, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f18);
                D_00C51E30[local_Cj->f18 - 1].f1C = 1;
                local_28f = func_00671C9F(local_30 * 2 + local_Cj->f02 * 2 - local_4i, local_8h * 2 + 20, local_4i, local_Cj->f04 * 2, 0, local_24d - 256, local_4i, local_1Ce, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f24);
                D_00C51E30[local_Cj->f18 - 1].f28 = 1;
                return;
            }
            if (local_20e <= 256) {
                local_34k = local_2Cl - 256;
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2 - local_34k, local_18c, local_24d, local_14a, local_1Ce - local_34k, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f00);
                D_00C51E30[local_Cj->f18 - 1].f04 = 1;
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + local_Cj->f04 * 2 + 20 - local_34k, local_Cj->f02 * 2, local_34k, local_18c, 0, local_14a, local_34k, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f18);
                D_00C51E30[local_Cj->f18 - 1].f1C = 1;
                return;
            }
            if (local_18c >= 256) {
                local_34k = local_2Cl - 256;
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2 - local_34k, local_18c - 256, local_24d, local_14a, local_1Ce - local_34k, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f0C);
                D_00C51E30[local_Cj->f18 - 1].f10 = 1;
                local_28f = func_00671C9F(local_30 * 2, local_8h * 2 + local_Cj->f04 * 2 + 20 - local_34k, local_Cj->f02 * 2, local_34k, local_18c - 256, 0, local_14a, local_34k, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f24);
                D_00C51E30[local_Cj->f18 - 1].f28 = 1;
                return;
            }
        }
    } else {
        local_28f = func_00671C9F(local_30 + D_00C51FFC, local_8h + D_00C52000 + 10, local_Cj->f02, local_Cj->f04, local_Cj->f0A, local_Cj->f0C, local_Cj->f02, local_Cj->f04, -0x7f000001, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51C00[local_Cj->f18].f00);
        D_00C51C00[local_Cj->f18].f04 = 1;
    }
}

/* @draft 0x0060861B ff7 func_0060861B */
void func_0060861B(u16 arg0, u16 arg1, s16 arg2)
{
    int local_38j;
    s16 local_34h;
    int local_30i;
    S_007711EE_mC *local_2Ci;
    int local_28g;
    u16 local_24d;
    int local_20e;
    int local_1Cf;
    int local_18p;
    int local_14a;
    S_0060861B_m10 *local_10n;
    S_0060861B_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_Cj = (S_0060861B_mC *)(arg0 * 40 + (int)D_00C64538);
    if (arg1 != 0xffff) {
        local_Cj->f06 = arg1;
        local_Cj->f08 = arg2;
    }
    if (local_Cj->f14) {
        local_10n = local_Cj->f14;
        local_Cj->f06 += local_10n->f00;
        local_Cj->f08 += local_10n->f02;
    }
    local_34h = local_Cj->f06 - D_00C521B0;
    local_8h = local_Cj->f08 - D_00C521B4;
    if (D_00C51FE4 == 2) {
        if (local_Cj->f18 < 1 || local_Cj->f18 > 6) {
            local_2Ci = func_006719FA(D_00C51FFC + local_34h * D_00C51FF8, D_00C52000 + D_00C52004 + local_8h * D_00C51FF8, local_Cj->f02 * D_00C51FF8, local_Cj->f04 * D_00C51FF8, local_Cj->f0A, local_Cj->f0C, local_Cj->f02, local_Cj->f04, 0, (int)local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51C00[local_Cj->f18].f00);
            if (!local_2Ci) {
                return;
            }
            for (local_24d = 0; local_24d < 4; local_24d++) {
                *(u8 *)((char *)local_2Ci + local_24d * 4 + 94) = 0;
                *(u8 *)((char *)local_2Ci + local_24d * 4 + 93) = 255;
                *(u8 *)((char *)local_2Ci + local_24d * 4 + 92) = 0;
                *(u8 *)((char *)local_2Ci + local_24d * 4 + 95) = 255;
            }
            D_00C51C00[local_Cj->f18].f04 = 1;
        } else {
            local_18p = local_Cj->f0A * 2;
            local_14a = local_Cj->f02 * 2;
            local_20e = local_Cj->f0A * 2 + local_14a;
            local_28g = local_Cj->f0C * 2;
            local_1Cf = local_Cj->f04 * 2;
            local_30i = local_Cj->f0C * 2 + local_1Cf;
            if (local_20e <= 256 && local_30i <= 256) {
                func_00671C9F(local_34h * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2, local_18p, local_28g, local_14a, local_1Cf, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f00);
                D_00C51E30[local_Cj->f18 - 1].f04 = 1;
                return;
            }
            if (local_18p >= 256 && local_28g >= 256) {
                local_2Ci = func_00671C9F(local_34h * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2, local_18p - 256, local_28g - 256, local_14a, local_1Cf, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f24);
                D_00C51E30[local_Cj->f18 - 1].f28 = 1;
                return;
            }
            if (local_18p >= 256 && local_30i <= 256) {
                local_2Ci = func_00671C9F(local_34h * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2, local_18p - 256, local_28g, local_14a, local_1Cf, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f0C);
                D_00C51E30[local_Cj->f18 - 1].f10 = 1;
                return;
            }
            if (local_20e <= 256 && local_28g >= 256) {
                local_2Ci = func_00671C9F(local_34h * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2, local_18p, local_28g - 256, local_14a, local_1Cf, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f18);
                D_00C51E30[local_Cj->f18 - 1].f1C = 1;
                return;
            }
            if (local_30i <= 256) {
                local_4i = local_20e - 256;
                local_2Ci = func_00671C9F(local_34h * 2, local_8h * 2 + 20, local_Cj->f02 * 2 - local_4i, local_Cj->f04 * 2, local_18p, local_28g, local_14a - local_4i, local_1Cf, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f00);
                D_00C51E30[local_Cj->f18 - 1].f04 = 1;
                local_2Ci = func_00671C9F(local_34h * 2 + local_Cj->f02 * 2 - local_4i, local_8h * 2 + 20, local_4i, local_Cj->f04 * 2, 0, local_28g, local_4i, local_1Cf, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f0C);
                D_00C51E30[local_Cj->f18 - 1].f10 = 1;
                return;
            }
            if (local_28g >= 256) {
                local_4i = local_20e - 256;
                local_2Ci = func_00671C9F(local_34h * 2, local_8h * 2 + 20, local_Cj->f02 * 2 - local_4i, local_Cj->f04 * 2, local_18p, local_28g - 256, local_14a - local_4i, local_1Cf, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f18);
                D_00C51E30[local_Cj->f18 - 1].f1C = 1;
                local_2Ci = func_00671C9F(local_34h * 2 + local_Cj->f02 * 2 - local_4i, local_8h * 2 + 20, local_4i, local_Cj->f04 * 2, 0, local_28g - 256, local_4i, local_1Cf, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f24);
                D_00C51E30[local_Cj->f18 - 1].f28 = 1;
                return;
            }
            if (local_20e <= 256) {
                local_38j = local_30i - 256;
                local_2Ci = func_00671C9F(local_34h * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2 - local_38j, local_18p, local_28g, local_14a, local_1Cf - local_38j, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f00);
                D_00C51E30[local_Cj->f18 - 1].f04 = 1;
                local_2Ci = func_00671C9F(local_34h * 2, local_8h * 2 + local_Cj->f04 * 2 + 20 - local_38j, local_Cj->f02 * 2, local_38j, local_18p, 0, local_14a, local_38j, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f18);
                D_00C51E30[local_Cj->f18 - 1].f1C = 1;
                return;
            }
            if (local_18p >= 256) {
                local_38j = local_30i - 256;
                local_2Ci = func_00671C9F(local_34h * 2, local_8h * 2 + 20, local_Cj->f02 * 2, local_Cj->f04 * 2 - local_38j, local_18p - 256, local_28g, local_14a, local_1Cf - local_38j, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f0C);
                D_00C51E30[local_Cj->f18 - 1].f10 = 1;
                local_2Ci = func_00671C9F(local_34h * 2, local_8h * 2 + local_Cj->f04 * 2 + 20 - local_38j, local_Cj->f02 * 2, local_38j, local_18p - 256, 0, local_14a, local_38j, -0xff0100, local_Cj->f20, local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51E30[local_Cj->f18 - 1].f24);
                D_00C51E30[local_Cj->f18 - 1].f28 = 1;
                return;
            }
        }
    } else {
        local_2Ci = func_006719FA(D_00C51FFC + local_34h * D_00C51FF8, D_00C52000 + D_00C52004 + local_8h * D_00C51FF8, local_Cj->f02 * D_00C51FF8, local_Cj->f04 * D_00C51FF8, local_Cj->f0A, local_Cj->f0C, local_Cj->f02, local_Cj->f04, 0, (int)local_Cj->f10, 0x3f800000, (S_00428FFC_mC *)D_00C51C00[local_Cj->f18].f00);
        if (!local_2Ci) {
            return;
        }
        for (local_24d = 0; local_24d < 4; local_24d++) {
            *(u8 *)((char *)local_2Ci + local_24d * 4 + 94) = 0;
            *(u8 *)((char *)local_2Ci + local_24d * 4 + 93) = 255;
            *(u8 *)((char *)local_2Ci + local_24d * 4 + 92) = 0;
            *(u8 *)((char *)local_2Ci + local_24d * 4 + 95) = 255;
        }
        D_00C51C00[local_Cj->f18].f04 = 1;
    }
}

/* @draft 0x00609111 ff7 func_00609111 */
void func_00609111(u16 arg0, s16 arg1, s16 arg2)
{
    S_00609111_m4 *local_4i;

    local_4i = (S_00609111_m4 *)(arg0 * 40 + (int)D_00C64538);
    local_4i->f0A = arg1;
    local_4i->f0C = arg2;
}

/* @draft 0x00609142 ff7 func_00609142 */
void func_00609142(u16 arg0, u16 arg1)
{
    S_00609142_m4 *local_4i;

    local_4i = (S_00609142_m4 *)(arg0 * 40 + (int)D_00C64538);
    local_4i->f20 = arg1;
}

/* WHAT IT DOES: Splits two numbers into tens and ones for display.
 * HOW: Puts D_00C52180 and then D_00CADE54 through func_00609303 with 10 and with 1, and stores the
 *      digits in the records of two counters.
 * Entry: none.
 * Exit: nothing; the two records are filled. */
/* @implements 0x0060916C ff7 func_0060916C */
void func_0060916C(void)
{
    u8 local_4i[2];

    D_00C52A90 = 0;
    D_00C66920 = D_00C52180;
    local_4i[0] = func_00609303(10);
    local_4i[1] = func_00609303(1);
    D_00CB076C = 2;
    D_00CB0730 = local_4i[0];
    D_00CB0734 = local_4i[1];
    D_00CB0774 = 1;
    D_00C52A90 = 0;
    D_00C66920 = D_00CADE54;
    local_4i[0] = func_00609303(10);
    local_4i[1] = func_00609303(1);
    D_00CB07B4 = 2;
    D_00CB0778 = local_4i[0];
    D_00CB077C = local_4i[1];
    D_00CB07BC = 1;
}

/* @draft 0x00609232 ff7 func_00609232 */
void func_00609232(s16 arg0, s16 arg1)
{
    u8 local_Cd[8];
    int local_4i;

    local_4i = 0;
    if (arg0 == -1) {
    } else {
        if (arg1 == -1) {
            local_Cd[0] = 11;
            local_Cd[1] = 11;
        } else {
            D_00C66920 = D_00CAE388[arg1].f21;
            if (D_00C53C90 == 7) {
                D_00C66920 = D_00CADE98[arg0];
            }
            D_00C52A90 = 0;
            local_Cd[0] = func_00609303(10);
            local_Cd[1] = func_00609303(1);
            if (local_Cd[0] == 255) {
                local_Cd[0] = 0;
            }
        }
        D_008F7B78 = arg0;
        D_00CB07C0 = arg0;
        D_00CB07C4 = local_Cd[0];
        D_00CB07C8 = local_Cd[1];
        D_00CB07CC = 1;
    }
}

/* WHAT IT DOES: Takes the next digit off the number in D_00C66920.
 * HOW: Divides the number by the place value and keeps the rest. A leading zero gives 255, a blank, but
 *      the last digit of the number 0 gives 0. D_00C52A90 counts the digits that were not blank.
 * Entry: the place value: 10 for tens, 1 for ones.
 * Exit: the digit, or 255 for a blank. */
/* @implements 0x00609303 ff7 func_00609303 */
u8 func_00609303(int arg0)
{
    u8 local_4i;

    if (!D_00C66920) {
        if (!D_00C52A90) {
            if (arg0 != 1) {
                return 0xff;
            }
            return 0;
        }
        return 0;
    }
    if (!(D_00C66920 / arg0)) {
        if (!D_00C52A90) {
            return 0xff;
        }
        return 0;
    }
    D_00C52A90++;
    local_4i = D_00C66920 / arg0;
    D_00C66920 -= D_00C66920 / arg0 * arg0;
    return local_4i;
}

/* @draft 0x00609390 ff7 func_00609390 */
void func_00609390(s16 arg0)
{
    u8 local_3Cn[12];
    u8 local_30[4];
    u8 local_2Cl[4];
    u8 local_28f[4];
    u8 local_24d[4];
    u8 local_20e[4];
    u8 local_1Ce[4];
    u8 local_18c[4];
    int unused_14k;
    int local_10n;
    int unused_Cb;
    u16 *local_8h;
    S_00609390_m4 *local_4i;

    local_30[0] = 10;
    local_30[1] = 6;
    local_30[2] = 0;
    local_30[3] = 0;
    local_2Cl[0] = 0;
    local_2Cl[1] = 2;
    local_2Cl[2] = 0;
    local_2Cl[3] = 4;
    local_28f[0] = 0;
    local_28f[1] = 6;
    local_28f[2] = 5;
    local_28f[3] = 0;
    local_24d[0] = 5;
    local_24d[1] = 2;
    local_24d[2] = 5;
    local_24d[3] = 4;
    local_20e[0] = 5;
    local_20e[1] = 6;
    local_20e[2] = 10;
    local_20e[3] = 6;
    local_1Ce[0] = 10;
    local_1Ce[1] = 6;
    local_1Ce[2] = 10;
    local_1Ce[3] = 6;
    local_18c[0] = 10;
    local_18c[1] = 0;
    local_18c[2] = 10;
    local_18c[3] = 2;
    D_008F7B74 = arg0;
    local_8h = (u16 *)D_00C51DA0;
    local_4i = (S_00609390_m4 *)((int)D_00C51DA0 + (*local_8h & 0xffff));
    *(int *)&local_4i += arg0 * 32;
    D_00C66920 = local_4i->f02;
    D_00C52A90 = 0;
    local_3Cn[0] = func_00609303(100);
    local_3Cn[1] = func_00609303(10);
    local_3Cn[2] = func_00609303(1);
    for (local_10n = 0; local_10n < 3; local_10n++) {
        D_00CB0610[local_10n] = local_3Cn[local_10n];
    }
    D_00CB064C = 3;
    D_00CB0654 = 1;
    D_00C66364 = 0;
    D_00C66920 = local_4i->f05;
    if (!D_00C66920) {
        local_3Cn[0] = 0;
        local_3Cn[1] = 14;
        for (local_10n = 0; local_10n < 2; local_10n++) {
            D_00CB0658[local_10n] = local_3Cn[local_10n];
        }
        D_00CB0694 = 2;
        D_00CB069C = 1;
        D_00C66374 = 0;
    } else {
        D_00C52A90 = 0;
        local_3Cn[0] = func_00609303(100);
        local_3Cn[1] = func_00609303(10);
        local_3Cn[2] = func_00609303(1);
        for (local_10n = 0; local_10n < 3; local_10n++) {
            D_00CB0658[local_10n] = local_3Cn[local_10n];
        }
        D_00CB0694 = 3;
        D_00CB069C = 1;
        D_00C66374 = 8;
        if (local_3Cn[1] != 255) {
            D_00C66374 = 4;
        }
        if (local_3Cn[0] != 255) {
            D_00C66374 = 0;
        }
    }
    D_00C66920 = local_4i->f07;
    if (D_00C66920 <= 1) {
        local_3Cn[0] = 0;
        local_3Cn[1] = 0;
        if (!D_00C66920) {
            local_3Cn[2] = 14;
        } else {
            local_3Cn[2] = 1;
        }
        for (local_10n = 0; local_10n < 3; local_10n++) {
            D_00CB06A0[local_10n] = local_3Cn[local_10n];
        }
        D_00CB06DC = 3;
        D_00CB06E4 = 1;
    } else {
        local_3Cn[0] = 1;
        local_3Cn[1] = 13;
        local_3Cn[2] = D_00C66920;
        for (local_10n = 0; local_10n < 3; local_10n++) {
            D_00CB06A0[local_10n] = local_3Cn[local_10n];
        }
    }
    D_00CB06DC = 3;
    D_00CB06E4 = 1;
    func_006096B8(local_4i);
}

/* @draft 0x006096B8 ff7 func_006096B8 */
void func_006096B8(S_00609390_m4 *arg0)
{
    u8 local_10i[4];
    u8 local_Cd[4];
    u8 local_8e[4];
    int local_4i;

    D_00C66920 = D_00CADE90;
    D_00C52A90 = 0;
    local_10i[0] = func_00609303(0xf4240);
    local_10i[1] = func_00609303(0x186a0);
    local_10i[2] = func_00609303(0x2710);
    local_10i[3] = func_00609303(1000);
    local_Cd[0] = func_00609303(100);
    local_Cd[1] = func_00609303(10);
    local_Cd[2] = func_00609303(1);
    local_Cd[3] = 139;
    local_8e[0] = 140;
    local_8e[1] = 141;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        *(int *)((char *)D_00CB0580 + local_4i * 4) = local_10i[local_4i];
    }
    D_00CB0580[0].f3C = 10;
    D_00CB0580[0].f44 = 1;
    D_00CADE94 = arg0->f00;
    D_00C66920 = arg0->f00;
    D_00C52A90 = 0;
    local_10i[0] = 0;
    local_10i[1] = 0;
    local_10i[2] = 0;
    local_10i[3] = func_00609303(1000);
    local_Cd[0] = func_00609303(100);
    local_Cd[1] = func_00609303(10);
    local_Cd[2] = func_00609303(1);
    local_Cd[3] = 139;
    local_8e[0] = 140;
    local_8e[1] = 141;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_00CB05C8[local_4i] = local_10i[local_4i];
    }
    D_00CB0604 = 10;
    D_00CB060C = 1;
}

/* @draft 0x0060983D ff7 func_0060983D */
void func_0060983D(void)
{
    u8 local_10i[4];
    u8 local_Cd[4];
    u8 local_8e[4];
    int local_4i;

    local_10i[0] = 0;
    local_10i[1] = 0;
    local_10i[2] = 0;
    D_00C52A90 = 0;
    D_00C66920 = D_00CAE388[D_00C5202C].f10;
    local_10i[3] = func_00609303(100);
    local_Cd[0] = func_00609303(10);
    local_Cd[1] = func_00609303(1);
    local_Cd[2] = 12;
    D_00C52A90 = 0;
    D_00C66920 = D_00CAE388[D_00C5202C].f11;
    local_Cd[3] = func_00609303(100);
    local_8e[0] = func_00609303(10);
    local_8e[1] = func_00609303(1);
    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_00CB0610[local_4i] = local_10i[local_4i];
    }
    D_00CB064C = 10;
    D_00CB0654 = 1;
    func_00609232(D_00CAE388[D_00C5202C].f06, D_00C5202C);
}

/* @draft 0x00609949 ff7 func_00609949 */
void func_00609949(void)
{
    D_00C52A7C = D_00C521B0;
    D_00C52A88 = D_00C521B4;
}

/* @draft 0x00609968 ff7 func_00609968 */
s16 func_00609968(void)
{
    int local_30[4];
    int local_20g;
    int local_1Ch;
    int local_18p;
    int local_14o;
    int local_10m[4];

    if (!D_00C644A0 && D_00C53C84 == 1) {
        SetRect((int)local_30, D_00C51FE8, D_00C51FEC, D_00C51FF0 + D_00C51FE8 - D_00C51FFC, D_00C51FF4 + D_00C52004);
        SetRect((int)local_10m, D_00C52A7C, D_00C52A88, D_00C52A7C + 320, D_00C52A88 + 220);
        func_0060A0D0((S_0060A0D0_8 *)(int)local_10m, (S_0060A0D0_C *)(int)local_30, D_00CB0C18);
        return 1;
    }
    if (D_00C53C90 == 14) {
        if (D_00CB0504) {
            SetRect((int)local_30, D_00C51FE8, D_00C51FEC, D_00C51FF0 + D_00C51FE8 - D_00C51FFC, D_00C51FF4 + D_00C52004);
            SetRect((int)local_10m, 0, 0, D_00C51FF0, D_00C51FF4);
            if (!D_00C51FE0) {
                func_005F718D(D_00CB0950, D_00CB0504, (S_005F718D_10 *)(int)local_10m, (S_005F718D_14 *)(int)local_30, D_00C51FF0);
            } else {
                if (func_0068238D((S_0068238D_8 *)(int)&local_1Ch, func_00675C8B())) {
                    func_005F7245(local_18p, D_00CB0504, (S_005F7245_10 *)(int)local_10m, (S_005F7245_14 *)(int)local_30, D_00C51FF0, local_1Ch);
                }
            }
        }
        return 1;
    }
    local_14o = D_00C52A7C * D_00C51FF8;
    local_20g = D_00C52A88 * D_00C51FF8;
    switch (D_00C5218C) {
    case 0:
    case 1:
        SetRect((int)local_30, D_00C51FE8, D_00C51FEC, D_00C51FF0 + D_00C51FE8 - D_00C51FFC, D_00C51FF4 + D_00C52004);
        SetRect((int)local_10m, D_00C52A7C, D_00C52A88, D_00C52A7C + 320, D_00C52A88 + 220);
        func_0060A0D0((S_0060A0D0_8 *)(int)local_10m, (S_0060A0D0_C *)(int)local_30, 128);
        break;
    case 2:
        SetRect((int)local_30, D_00C51FE8, D_00C51FEC, D_00C51FF0 + D_00C51FE8 - D_00C51FFC, D_00C51FF4 + D_00C52004);
        SetRect((int)local_10m, D_00C52A7C, D_00C52A88, D_00C52A7C + 320, D_00C52A88 + 220);
        func_0060A0D0((S_0060A0D0_8 *)(int)local_10m, (S_0060A0D0_C *)(int)local_30, 80);
        break;
    case 3:
        SetRect((int)local_30, D_00C51FE8, D_00C51FEC, D_00C51FF0 + D_00C51FE8 - D_00C51FFC, D_00C51FF4 + D_00C52004);
        SetRect((int)local_10m, D_00C52A7C, D_00C52A88, D_00C52A7C + 320, D_00C52A88 + 220);
        func_0060A0D0((S_0060A0D0_8 *)(int)local_10m, (S_0060A0D0_C *)(int)local_30, 48);
    }
    return 1;
}

/* @draft 0x00609CF9 ff7 func_00609CF9 */
void func_00609CF9(void)
{
    D_00C5218C = 1;
    D_00C66974 = 1;
    D_00C66970 = D_00C66974;
}

/* @draft 0x00609D1C ff7 func_00609D1C */
void func_00609D1C(void)
{
    D_00C5218C = 2;
    D_00C66974 = 1;
    D_00C66970 = D_00C66974;
}

/* @draft 0x00609D3F ff7 func_00609D3F */
void func_00609D3F(void)
{
    D_00C5218C = 3;
    D_00C66974 = 1;
    D_00C66970 = D_00C66974;
}

/* @draft 0x00609D62 ff7 func_00609D62 */
void func_00609D62(void)
{
    if (!D_00C6695C) {
        D_00C66970 = 0;
    } else {
        D_00C66974 = 0;
    }
    if (!(D_00C66970 | D_00C66974)) {
        D_00C52184 = D_00C5218C;
        D_00C5218C = 0;
    }
}

/* @draft 0x00609DAF ff7 func_00609DAF */
void func_00609DAF(void)
{
    s16 local_4i;

    local_4i = D_00CB0C18 & 0xff;
    if (local_4i < 128) {
        D_00CB0C18 += 16;
    } else {
        func_00609D62();
    }
}

/* @draft 0x00609DE7 ff7 func_00609DE7 */
void func_00609DE7(void)
{
    if (D_00C52184 == 1) {
        if (D_00CB0C18 > 80) {
            D_00CB0C18 -= 16;
        } else {
            func_00609D62();
        }
    }
    if (D_00C52184 == 3) {
        if (D_00CB0C18 < 80) {
            D_00CB0C18 += 16;
        } else {
            func_00609D62();
        }
    }
    if (D_00C52184 == 2) {
        func_00609D62();
    }
}

/* @draft 0x00609E51 ff7 func_00609E51 */
void func_00609E51(void)
{
    if (D_00CB0C18 > 48) {
        D_00CB0C18 -= 16;
    } else {
        func_00609D62();
    }
}

/* @draft 0x00609E73 ff7 func_00609E73 */
void func_00609E73(void)
{
    if (D_00C66370) {
        D_00C66370 = 0;
    }
    switch (D_00C5218C) {
    case 1:
        func_00609DAF();
        break;
    case 2:
        func_00609DE7();
        break;
    case 3:
        func_00609E51();
    }
}

/* @draft 0x00609EBF ff7 func_00609EBF */
void func_00609EBF(S_00609EBF_8 *arg0)
{
    S_00609EBF_m10 *local_10i;
    S_00609EBF_mC *local_Cd;
    S_00609EBF_m8 *local_8e;
    S_00609EBF_m4 *local_4i;

    if (func_0066DC3B(1, arg0->f00)) {
        *arg0->f00->f78 = arg0->f04;
        arg0->f00->f7C = (S_00428FFC_mC *)arg0->f04;
        local_4i = (S_00609EBF_m4 *)arg0->f00->f70;
        local_4i->f00 = *(int *)((char *)arg0 + 8);
        local_4i->f04 = *(int *)((char *)arg0 + 12);
        local_4i->f08 = arg0->f18;
        local_4i->f0C = 0x3f800000;
        local_4i->f10 = arg0->f2C;
        local_4i->f14 = -0x1000000;
        local_4i->f18 = *(int *)((char *)arg0 + 28);
        local_4i->f1C = *(int *)((char *)arg0 + 32);
        local_8e = (S_00609EBF_m8 *)((int)arg0->f00->f70 + 32);
        local_8e->f00 = *(int *)((char *)arg0 + 8);
        local_8e->f04 = arg0->f0C + arg0->f14;
        local_8e->f08 = arg0->f18;
        local_8e->f0C = 0x3f800000;
        local_8e->f10 = arg0->f2C;
        local_8e->f14 = -0x1000000;
        local_8e->f18 = *(int *)((char *)arg0 + 28);
        local_8e->f1C = arg0->f20 + arg0->f28;
        local_Cd = (S_00609EBF_mC *)((int)arg0->f00->f70 + 64);
        local_Cd->f00 = arg0->f08 + arg0->f10;
        local_Cd->f04 = *(int *)((char *)arg0 + 12);
        local_Cd->f08 = arg0->f18;
        local_Cd->f0C = 0x3f800000;
        local_Cd->f10 = arg0->f2C;
        local_Cd->f14 = -0x1000000;
        local_Cd->f18 = arg0->f1C + arg0->f24;
        local_Cd->f1C = *(int *)((char *)arg0 + 32);
        local_10i = (S_00609EBF_m10 *)((int)arg0->f00->f70 + 96);
        local_10i->f00 = arg0->f08 + arg0->f10;
        local_10i->f04 = arg0->f0C + arg0->f14;
        local_10i->f08 = arg0->f18;
        local_10i->f0C = 0x3f800000;
        local_10i->f10 = arg0->f2C;
        local_10i->f14 = -0x1000000;
        local_10i->f18 = arg0->f1C + arg0->f24;
        local_10i->f1C = arg0->f20 + arg0->f28;
    }
}

/* @draft 0x0060A0D0 ff7 func_0060A0D0 */
void func_0060A0D0(S_0060A0D0_8 *arg0, S_0060A0D0_C *arg1, u8 arg2)
{
    int local_50i;
    int local_4Cm;
    int unused_48c[2];
    u16 local_40i;
    int local_3Ci;
    S_00428FFC_mC *local_38f;
    int local_34g;
    float local_30d;
    float local_2Ch;
    float local_28b;
    float local_24c;
    int local_20p;
    float local_1Cc;
    float local_18a;
    float local_14n;
    float local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_3Ci = arg2 * 2;
    if (local_3Ci > 255) {
        local_3Ci = 255;
    }
    local_Ck = local_3Ci << 16 | ~0x7fffffff | local_3Ci * 256 | local_3Ci;
    for (local_40i = 0; local_40i < 8; local_40i++) {
        if (D_008FB560[local_40i].f00 + 256 < arg0->f00 || D_008FB560[local_40i].f00 > arg0->f08) {
            continue;
        }
        if (D_008FB560[local_40i].f04 + 256 < arg0->f04 || D_008FB560[local_40i].f04 > arg0->f0C) {
            continue;
        }
        local_50i = D_008FB560[local_40i].f00 > arg0->f00 ? D_008FB560[local_40i].f00 : arg0->f00;
        local_4Cm = D_008FB560[local_40i].f04 > arg0->f04 ? D_008FB560[local_40i].f04 : arg0->f04;
        local_4i = (D_008FB560[local_40i].f00 + 256 < arg0->f08 ? D_008FB560[local_40i].f00 + 256 : arg0->f08) - local_50i;
        local_8i = (D_008FB560[local_40i].f04 + 256 < arg0->f0C ? D_008FB560[local_40i].f04 + 256 : arg0->f0C) - local_4Cm;
        local_34g = 0;
        local_38f = (S_00428FFC_mC *)D_00C51DEC[local_40i].f00;
        local_20p = 0x3f7ae148;
        local_30d = (float)(arg1->f00 + (local_50i - arg0->f00) * D_00C51FF8);
        local_2Ch = (float)(arg1->f04 + (local_4Cm - arg0->f04) * D_00C51FF8);
        local_28b = (float)(local_4i * D_00C51FF8);
        local_24c = (float)(local_8i * D_00C51FF8);
        local_50i -= D_008FB560[local_40i].f00;
        local_4Cm -= D_008FB560[local_40i].f04;
        local_1Cc = (float)local_50i / 256.0f;
        local_18a = (float)local_4Cm / 256.0f;
        local_14n = (float)local_4i / 256.0f;
        local_10o = (float)local_8i / 256.0f;
        func_00609EBF((S_00609EBF_8 *)(int)&local_38f);
        D_00C51DEC[local_40i].f04 = 1;
    }
}
