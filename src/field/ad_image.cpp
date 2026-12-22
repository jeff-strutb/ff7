#include "game.h"

/* @draft 0x0062D1B0 ff7 func_0062D1B0 */
void func_0062D1B0(S_0062D1B0_8 *arg0, S_0062D1B0_C *arg1)
{
    int local_14i;
    int local_10d;
    S_0062D1B0_C *local_Cf;
    S_0062D1B0_m8 *local_8f;
    int local_4i;

    local_8f = 0;
    local_8f = (S_0062D1B0_m8 *)func_0065F871(0x1f40, "C:\\FF7\\field\\src\\ad_image.cpp", 88);
    local_8f->f00 = arg0->f0C >> 12;
    local_8f->f04 = arg0->f10 >> 12;
    local_8f->f08 = arg0->f14 >> 12;
    local_14i = 0x7fffffff;
    for (local_10d = 0; local_10d < 12; local_10d++, *(int *)&arg1 += 24) {
        if (arg1->f12 != 0x7fff) {
            local_4i = (arg1->f00 - local_8f->f00) * (arg1->f00 - local_8f->f00) + (arg1->f02 - local_8f->f04) * (arg1->f02 - local_8f->f04);
            if (local_4i < local_14i) {
                local_14i = local_4i;
                local_Cf = arg1;
                D_00CB2C84 = local_Cf->f12;
            }
        }
    }
    if (D_00CB2439 == 3 || (D_00CB2CE8 == 1 || D_00CB2439 == 2)) {
        D_00CB2C8C = 0;
    }
    if (D_00CB2C88 != D_00CB2C84) {
        func_0062D31E();
        if (D_00CB2C84 < 256) {
            D_00CB2C88 = D_00CB2C84;
            D_00CB2C8C = 1;
        }
    }
    func_0065F610((int)local_8f, "C:\\FF7\\field\\src\\ad_image.cpp", 130);
}

/* @draft 0x0062D31E ff7 func_0062D31E */
void func_0062D31E(void)
{
    D_00CB2C8C = 0;
}

/* @draft 0x0062D32C ff7 func_0062D32C */
int func_0062D32C(s16 *arg0, s16 *arg1)
{
    u16 local_10i;
    u16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    if (!D_00CF1524) {
        return 0;
    }
    local_Cd = D_00CF0B04->f10 - D_00CF0B04->f0C;
    local_10i = D_00CF0B04->f12 - D_00CF0B04->f0E;
    if (*arg0 + local_Cd / 2 + (-160) < 0) {
        *arg0 = 160 - local_Cd / 2;
    }
    if (*arg1 + local_10i / 2 + (-120) < 0) {
        *arg1 = 120 - local_10i / 2;
    }
    if (*arg0 + local_Cd / 2 + 160 > local_Cd) {
        *arg0 = local_Cd / 2 - 160;
    }
    if (*arg1 + local_10i / 2 + 120 > local_10i) {
        *arg1 = local_10i / 2 - 120;
    }
    D_00CB2CC0 = *arg0;
    D_00CB2CC4 = *arg1;
    if (D_00CF14EC) {
        local_Cd = D_00CF14D4;
        local_10i = D_00CF14D6;
        local_4i = D_00CB2CC8 - 160;
        local_8e = D_00CB2CCC - 112;
        if (local_4i + local_Cd / 2 + (-160) < 0) {
            local_4i = 160 - local_Cd / 2;
        }
        if (local_8e + local_10i / 2 + (-120) < 0) {
            local_8e = 120 - local_10i / 2;
        }
        if (local_4i + local_Cd / 2 + 160 > local_Cd) {
            local_4i = local_Cd / 2 - 160;
        }
        if (local_8e + local_10i / 2 + 120 > local_10i) {
            local_8e = local_10i / 2 - 120;
        }
        D_00CB2CC8 = local_4i;
        D_00CB2CCC = local_8e;
    }
    if (D_00CF1554) {
        local_Cd = D_00CF153C;
        local_10i = D_00CF153E;
        local_4i = D_00CB2CD0 - 160;
        local_8e = D_00CB2CD4 - 112;
        if (local_4i + local_Cd / 2 + (-160) < 0) {
            local_4i = 160 - local_Cd / 2;
        }
        if (local_8e + local_10i / 2 + (-120) < 0) {
            local_8e = 120 - local_10i / 2;
        }
        if (local_4i + local_Cd / 2 + 160 > local_Cd) {
            local_4i = local_Cd / 2 - 160;
        }
        if (local_8e + local_10i / 2 + 120 > local_10i) {
            local_8e = local_10i / 2 - 120;
        }
        D_00CB2CD0 = local_4i;
        D_00CB2CD4 = local_8e;
    }
    return 1;
}

/* @draft 0x0062D6D0 ff7 func_0062D6D0 */
int func_0062D6D0(s16 *arg0, s16 *arg1, u16 *arg2, u16 *arg3, s16 *arg4, s16 *arg5)
{
    u16 local_8a;
    u16 local_4i;

    if (!D_00CF1524) {
        return 0;
    }
    local_8a = D_00CF0B04->f10 - D_00CF0B04->f0C;
    local_4i = D_00CF0B04->f12 - D_00CF0B04->f0E;
    if (*arg0 + local_8a / 2 + (-160) < 0) {
        *arg2 = 160 - local_8a / 2 - *arg0;
        *arg4 = 320 - *arg2;
    }
    if (*arg1 + local_4i / 2 + (-120) < 0) {
        *arg3 = 120 - local_4i / 2 - *arg1;
        *arg5 = 240 - *arg3;
    }
    if (*arg0 + local_8a / 2 + 160 > local_8a) {
        *arg2 = 0;
        *arg4 = -*arg0 - local_8a / 2 + local_8a + 160;
    }
    if (*arg1 + local_4i / 2 + 120 > local_4i) {
        *arg3 = 0;
        *arg5 = -*arg1 - local_4i / 2 + local_4i + 120;
    }
    return 1;
}

/* @draft 0x0062D878 ff7 func_0062D878 */
int func_0062D878(int *arg0, s16 arg1, s16 arg2, u32 arg3, u32 arg4, u16 arg5)
{
    s16 local_34k;
    u32 local_30;
    int local_2Cl;
    u16 local_28f;
    int local_24d;
    u16 local_20e;
    s16 local_1Ce;
    s16 local_18c;
    s16 *local_14a;
    s16 *local_10n;
    int local_Cj;
    int *local_8h;
    u16 local_4i;

    local_14a = 0;
    local_10n = 0;
    local_8h = (int *)local_10n;
    if (!arg0) {
        return 0;
    }
    if (!func_00641698(arg0, (int *)(int)&local_14a, (int *)(int)&local_30)) {
        return 0;
    }
    local_10n = local_14a;
    local_8h = (int *)local_14a;
    local_24d = local_30 * arg5 >> 1;
    local_2Cl = local_30 * arg5 >> 2;
    for (local_20e = 0; local_20e < D_00CF14AC; local_20e++) {
        if (*(int *)((char *)D_00CF14B0 + local_20e * 4188 + 0x1040) && (*(u16 *)((char *)D_00CF14B0 + local_20e * 4188 + 0x1038) > 0 && !*(int *)((char *)D_00CF14B0 + local_20e * 4188 + 0x1048))) {
            for (local_28f = 0; local_28f < *(u16 *)((char *)D_00CF14B0 + local_20e * 4188 + 0x1038); local_28f++) {
                local_18c = *(s16 *)((char *)D_00CF14B0 + local_20e * 4188) + *(u16 *)((char *)D_00CF14B0 + local_20e * 4188 + local_28f * 16 + 56) - arg1 + (arg3 >> 1);
                local_1Ce = *(s16 *)((char *)D_00CF14B0 + local_20e * 4188 + 2) + *(u16 *)((char *)D_00CF14B0 + local_20e * 4188 + local_28f * 16 + 58) - arg2 + (arg4 >> 1) + 8;
                *(int *)((char *)D_00CF14B0 + local_20e * 4188 + 0x1048) = 1;
                if (local_18c < arg3 && (local_1Ce < arg4 && (local_18c >= 0 && local_1Ce >= 0))) {
                    local_34k = local_10n[(local_1Ce * local_24d + local_18c * arg5)];
                    local_4i = func_006488EC(local_34k, *(s16 *)((char *)D_00CF14B0 + local_20e * 4188 + local_28f * 16 + 64), *(u8 *)((char *)D_00CF14B0 + local_20e * 4188 + local_28f * 16 + 62), 1);
                    if (arg5 == 1) {
                        *(s16 *)((char *)D_00CF14B0 + local_20e * 4188 + local_28f * 16 + 66) = local_4i;
                    }
                    if (arg5 == 1) {
                        local_10n[(local_1Ce * local_24d + local_18c * arg5)] = local_4i;
                    } else {
                        local_Cj = local_4i << 16 | local_4i;
                        local_8h[(local_1Ce * local_2Cl + local_18c * arg5 / 2)] = local_Cj;
                        local_8h[(local_1Ce * local_2Cl + (local_30 >> 2) + local_18c * arg5 / 2)] = local_Cj;
                    }
                }
            }
        }
    }
    func_006416F3(arg0);
    return 1;
}

/* @draft 0x0062DC52 ff7 func_0062DC52 */
int func_0062DC52(s16 *arg0, u16 arg1, s16 arg2, s16 arg3, u32 arg4, u32 arg5, u16 arg6, u32 arg7)
{
    s16 local_1Ck;
    u16 local_18f;
    s16 local_14d;
    s16 local_10c;
    int local_Ch;
    int *local_8g;
    u16 local_4i;

    local_8g = (int *)arg0;
    for (local_18f = 0; local_18f < *(u16 *)((char *)D_00CF14B0 + arg1 * 4188 + 0x1038); local_18f++) {
        local_10c = *(u16 *)((char *)D_00CF14B0 + arg1 * 4188 + local_18f * 16 + 56) - arg2;
        local_14d = *(u16 *)((char *)D_00CF14B0 + arg1 * 4188 + local_18f * 16 + 58) - arg3 + 8;
        *(int *)((char *)D_00CF14B0 + arg1 * 4188 + 0x1048) = 1;
        if (local_10c < arg4 && (local_14d < arg5 && (local_10c >= 0 && local_14d >= 0))) {
            local_1Ck = arg0[((local_14d * arg7 >> 1) * arg6 + local_10c * arg6)];
            local_4i = func_006488EC(local_1Ck, *(s16 *)((char *)D_00CF14B0 + arg1 * 4188 + local_18f * 16 + 64), *(u8 *)((char *)D_00CF14B0 + arg1 * 4188 + local_18f * 16 + 62), 1);
            if (arg6 == 1) {
                arg0[((local_14d * arg7 >> 1) * arg6 + local_10c * arg6)] = local_4i;
            } else {
                local_Ch = local_4i << 16 | local_4i;
                local_8g[((local_14d * arg7 * arg6 >> 2) + local_10c * arg6 / 2)] = local_Ch;
                local_8g[((local_14d * arg7 * arg6 >> 2) + (arg7 >> 2) + local_10c * arg6 / 2)] = local_Ch;
            }
        }
    }
    return 1;
}

/* @draft 0x0062DED6 ff7 func_0062DED6 */
void func_0062DED6(s16 arg0, s16 arg1, s16 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6, s16 *arg7, u16 arg8, u16 arg9)
{
    if (*(s16 *)((char *)D_00CF14B0 + arg8 * 4188 + 2) < arg1 - 120) {
        *arg7 = *(s16 *)((char *)D_00CF14B0 + arg8 * 4188 + 2) + arg9 + 120 - arg1;
        *arg3 = arg1 - 120;
        *arg5 = *(u16 *)((char *)D_00CF14B0 + arg8 * 4188 + 10) + (arg9 - *arg7);
    }
    if (*(s16 *)((char *)D_00CF14B0 + arg8 * 4188 + 2) + arg9 > arg1 + 104) {
        *arg7 = arg1 + 120 - *(s16 *)((char *)D_00CF14B0 + arg8 * 4188 + 2) - 16;
    }
    if (*(s16 *)((char *)D_00CF14B0 + arg8 * 4188) < arg0 - 160) {
        *arg6 = *(s16 *)((char *)D_00CF14B0 + arg8 * 4188) + arg9 + 160 - arg0;
        *arg2 = arg0 - 160;
        *arg4 = *(u16 *)((char *)D_00CF14B0 + arg8 * 4188 + 8) + (arg9 - *arg6);
    }
    if (*(s16 *)((char *)D_00CF14B0 + arg8 * 4188) + arg9 > arg0 + 160) {
        *arg6 = arg0 + 160 - *(s16 *)((char *)D_00CF14B0 + arg8 * 4188);
    }
}

/* @draft 0x0062E0C6 ff7 func_0062E0C6 */
void func_0062E0C6(s16 arg0, s16 arg1, s16 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6, s16 *arg7, u16 arg8, u16 arg9)
{
    if (!D_00CF14EC) {
    } else {
        if (*arg3 < arg1 - 120) {
            *arg7 = *arg3 + arg9 + 120 - arg1;
            *arg3 = arg1 - 120;
            *arg5 = D_00CF14DC[arg8].f0A + (arg9 - *arg7);
        }
        if (*arg3 + arg9 > arg1 + 112) {
            *arg7 = arg1 + 120 - *arg3 - 16;
        }
        if (*arg2 < arg0 - 160) {
            *arg6 = *arg2 + arg9 + 160 - arg0;
            *arg2 = arg0 - 160;
            *arg4 = D_00CF14DC[arg8].f08 + (arg9 - *arg6);
        }
        if (*arg2 + arg9 > arg0 + 160) {
            *arg6 = arg0 + 160 - *arg2;
        }
    }
}

/* @draft 0x0062E22D ff7 func_0062E22D */
void func_0062E22D(s16 arg0, s16 arg1, s16 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6, s16 *arg7, u16 arg8, u16 arg9)
{
    if (!D_00CF1554) {
    } else {
        if (*arg3 < arg1 - 120) {
            *arg7 = *arg3 + arg9 + 120 - arg1;
            *arg3 = arg1 - 120;
            *arg5 = D_00CF1544[arg8].f0A + (arg9 - *arg7);
        }
        if (*arg3 + arg9 > arg1 + 112) {
            *arg7 = arg1 + 120 - *arg3 - 16;
        }
        if (*arg2 < arg0 - 160) {
            *arg6 = *arg2 + arg9 + 160 - arg0;
            *arg2 = arg0 - 160;
            *arg4 = D_00CF1544[arg8].f08 + (arg9 - *arg6);
        }
        if (*arg2 + arg9 > arg0 + 160) {
            *arg6 = arg0 + 160 - *arg2;
        }
    }
}

/* @draft 0x0062E394 ff7 func_0062E394 */
int func_0062E394(s16 arg0, s16 arg1, int arg2)
{
    u16 local_4Cm;
    s16 local_48g;
    s16 local_44e;
    int local_40g[4];
    s16 local_30e[4];
    u16 local_28b;
    int unused_24l[2];
    int local_1Cd[4];
    s16 local_Cj;
    s16 local_8h;
    s16 local_4i;

    if (!D_00CF14EC) {
        return 0;
    }
    if (D_00CF14F0) {
        return 1;
    }
    for (local_4Cm = 0; local_4Cm < D_00CF14D8; local_4Cm++) {
        local_28b = local_4Cm;
        local_4i = D_00CF14DC[local_28b].f00;
        local_30e[0] = D_00CF14DC[local_28b].f02;
        if (local_30e[0] <= arg1 - 152 || local_30e[0] >= arg1 + 104) {
            if (local_30e[0] < arg1) {
                local_30e[0] += D_00CF0B04->f1A;
            } else {
                local_30e[0] -= D_00CF0B04->f1A;
            }
        }
        if (local_4i <= arg0 - 192 || local_4i >= arg0 + 160) {
            if (local_4i < arg0) {
                local_4i += D_00CF0B04->f18;
            } else {
                local_4i -= D_00CF0B04->f18;
            }
        }
        if (local_30e[0] > arg1 - 152 && (local_30e[0] < arg1 + 104 && (local_4i > arg0 - 192 && (local_4i < arg0 + 160 && (!D_00CF14DC[local_28b].f34 || D_00CF14DC[local_28b].f35 & D_00CB252A[D_00CF14DC[local_28b].f34]))))) {
            D_00CF14DC[local_28b].f1040 = 1;
            local_48g = D_00CF14DC[local_28b].f08;
            local_Cj = D_00CF14DC[local_28b].f0A;
            local_8h = 32;
            local_44e = 32;
            func_0062E0C6(arg0, arg1, (s16 *)(int)&local_4i, (s16 *)(int)local_30e, (s16 *)(int)&local_48g, (s16 *)(int)&local_Cj, (s16 *)(int)&local_8h, (s16 *)(int)&local_44e, local_28b, 32);
            SetRect((int)local_1Cd, local_48g, local_Cj, local_48g + local_8h, local_Cj + local_44e);
            if (arg2) {
                SetRect((int)local_40g, local_4i + 160 - arg0, local_30e[0] + 120 - arg1 + 8, local_4i + 160 - arg0 + local_8h, local_30e[0] + 120 - arg1 + local_44e + 8);
                func_00642350(D_00CF1484, (int)D_00CF14C8, (int)local_1Cd, (S_00642350_14 *)(int)local_40g, 1);
            } else {
                SetRect((int)local_40g, (local_4i + 160 - arg0) * 2, (local_30e[0] + 120 - arg1) * 2 + 16, (local_4i + 160 - arg0 + local_8h) * 2, (local_30e[0] + 120 - arg1 + local_44e) * 2 + 16);
                func_006422D9(D_00CF1480, D_00CF14C8, (int)local_1Cd, (int)local_40g, 0x8000, 0);
            }
        }
    }
    D_00CF14F0 = 1;
    return 1;
}

/* @draft 0x0062E76F ff7 func_0062E76F */
int func_0062E76F(s16 arg0, s16 arg1, int arg2)
{
    u16 local_4Cm;
    s16 local_48g;
    s16 local_44h;
    int local_40f[4];
    s16 local_30d;
    float local_2Ch;
    u16 local_28b;
    int local_24c;
    int local_20a;
    int local_1Ca[4];
    s16 local_Cj;
    s16 local_8h;
    s16 local_4i;

    if (!D_00CF1554) {
        return 0;
    }
    if (D_00CF1558) {
        return 1;
    }
    local_20a = 0x3e000000;
    local_24c = 0x3e000000;
    local_2Ch = func_00623B7F((S_00663133_8 *)&D_00CF0A88[0].f00, D_00CB24E6, 0, 0);
    for (local_4Cm = 0; local_4Cm < D_00CF1540; local_4Cm++) {
        local_28b = local_4Cm;
        local_4i = D_00CF1544[local_28b].f00;
        local_30d = D_00CF1544[local_28b].f02;
        if (local_30d <= arg1 - 152 || local_30d >= arg1 + 104) {
            if (local_30d < arg1) {
                local_30d += D_00CF0B04->f1E;
            } else {
                local_30d -= D_00CF0B04->f1E;
            }
        }
        if (local_4i <= arg0 - 192 || local_4i >= arg0 + 160) {
            if (local_4i < arg0) {
                local_4i += D_00CF0B04->f1C;
            } else {
                local_4i -= D_00CF0B04->f1C;
            }
        }
        if (local_30d > arg1 - 152 && (local_30d < arg1 + 104 && (local_4i > arg0 - 192 && (local_4i < arg0 + 160 && (!D_00CF1544[local_28b].f34 || D_00CF1544[local_28b].f35 & D_00CB252A[D_00CF1544[local_28b].f34]))))) {
            D_00CF1544[local_28b].f1040 = 1;
            local_4i = D_00CF1544[local_28b].f00;
            local_30d = D_00CF1544[local_28b].f02;
            local_48g = D_00CF1544[local_28b].f08;
            local_Cj = D_00CF1544[local_28b].f0A;
            local_8h = 32;
            local_44h = 32;
            func_0062E22D(arg0, arg1, (s16 *)(int)&local_4i, (s16 *)(int)&local_30d, (s16 *)(int)&local_48g, (s16 *)(int)&local_Cj, (s16 *)(int)&local_8h, (s16 *)(int)&local_44h, local_28b, 32);
            SetRect((int)local_1Ca, local_48g, local_Cj, local_48g + local_8h, local_Cj + local_44h);
            if (arg2) {
                SetRect((int)local_40f, local_4i + 160 - arg0, local_30d + 120 - arg1 + 8, local_4i + 160 - arg0 + local_8h, local_30d + 120 - arg1 + local_44h + 8);
                func_00642350(D_00CF1484, (int)D_00CF1530, (int)local_1Ca, (S_00642350_14 *)(int)local_40f, 1);
            } else {
                SetRect((int)local_40f, (local_4i + 160 - arg0) * 2, (local_30d + 120 - arg1) * 2 + 16, (local_4i + 160 - arg0 + local_8h) * 2, (local_30d + 120 - arg1 + local_44h) * 2 + 16);
                func_006422D9(D_00CF1480, D_00CF1530, (int)local_1Ca, (int)local_40f, 0x8000, 0);
            }
        }
    }
    D_00CF1558 = 1;
    return 1;
}

/* @draft 0x0062EBA8 ff7 func_0062EBA8 */
int func_0062EBA8(u16 arg0, u16 arg1, s16 arg2, s16 arg3, int arg4, u16 arg5)
{
    u16 local_40k;
    s16 local_3Cl;
    s16 local_38e;
    int local_34[4];
    s16 local_24e;
    u16 local_20c;
    int local_1Cd[4];
    s16 local_Ci;
    s16 local_8h;
    s16 local_4i;

    if (arg0 < 0 || arg1 > D_00CF14AC) {
        return 0;
    }
    if (arg4) {
        for (local_40k = arg0; local_40k < arg1; local_40k++) {
            local_20c = D_00CF0B10[local_40k].f00;
            if (!*(int *)((char *)D_00CF14B0 + local_20c * 4188 + 0x1044) && (*(u16 *)((char *)D_00CF14B0 + local_20c * 4188 + 50) >= arg5 || func_006303BA(*(s16 *)((char *)D_00CF14B0 + local_20c * 4188), *(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 2) + 8))) {
                *(int *)((char *)D_00CF14B0 + local_20c * 4188 + 0x1044) = 1;
                if (*(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 2) > arg3 - 136 && (*(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 2) < arg3 + 104 && (*(s16 *)((char *)D_00CF14B0 + local_20c * 4188) > arg2 - 176 && (*(s16 *)((char *)D_00CF14B0 + local_20c * 4188) < arg2 + 160 && (!*(u8 *)((char *)D_00CF14B0 + local_20c * 4188 + 52) || *(u8 *)((char *)D_00CF14B0 + local_20c * 4188 + 53) & D_00CB252A[*(u8 *)((char *)D_00CF14B0 + local_20c * 4188 + 52)]))))) {
                    *(int *)((char *)D_00CF14B0 + local_20c * 4188 + 0x1040) = 1;
                    if (!*(int *)((char *)D_00CF14B0 + local_20c * 4188 + 0x103c)) {
                        local_4i = *(s16 *)((char *)D_00CF14B0 + local_20c * 4188);
                        local_24e = *(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 2);
                        local_3Cl = *(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 8);
                        local_Ci = *(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 10);
                        local_8h = 16;
                        local_38e = 16;
                        func_0062DED6(arg2, arg3, (s16 *)(int)&local_4i, (s16 *)(int)&local_24e, (s16 *)(int)&local_3Cl, (s16 *)(int)&local_Ci, (s16 *)(int)&local_8h, (s16 *)(int)&local_38e, local_20c, 16);
                        SetRect((int)local_34, local_4i + 160 - arg2, local_24e + 120 - arg3 + 8, local_4i + 160 - arg2 + local_8h, local_24e + 120 - arg3 + local_38e + 8);
                        SetRect((int)local_1Cd, local_3Cl, local_Ci, local_3Cl + local_8h, local_Ci + local_38e);
                        func_00642350(D_00CF1484, (int)D_00CF14A0, (int)local_1Cd, (S_00642350_14 *)(int)local_34, 1);
                    }
                }
            }
        }
        func_0062D878(D_00CF1484, arg2, arg3, 320, 240, 1);
    } else {
        for (local_40k = arg0; local_40k < arg1; local_40k++) {
            local_20c = D_00CF0B10[local_40k].f00;
            if (!*(int *)((char *)D_00CF14B0 + local_20c * 4188 + 0x1044) && *(u16 *)((char *)D_00CF14B0 + local_20c * 4188 + 50) >= arg5) {
                *(int *)((char *)D_00CF14B0 + local_20c * 4188 + 0x1044) = 1;
                if (*(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 2) > arg3 - 136 && (*(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 2) < arg3 + 104 && (*(s16 *)((char *)D_00CF14B0 + local_20c * 4188) > arg2 - 176 && (*(s16 *)((char *)D_00CF14B0 + local_20c * 4188) < arg2 + 160 && (!*(u8 *)((char *)D_00CF14B0 + local_20c * 4188 + 52) || *(u8 *)((char *)D_00CF14B0 + local_20c * 4188 + 53) & D_00CB252A[*(u8 *)((char *)D_00CF14B0 + local_20c * 4188 + 52)]))))) {
                    *(int *)((char *)D_00CF14B0 + local_20c * 4188 + 0x1040) = 1;
                    if (!*(int *)((char *)D_00CF14B0 + local_20c * 4188 + 0x103c)) {
                        local_4i = *(s16 *)((char *)D_00CF14B0 + local_20c * 4188);
                        local_24e = *(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 2);
                        local_3Cl = *(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 8);
                        local_Ci = *(s16 *)((char *)D_00CF14B0 + local_20c * 4188 + 10);
                        local_8h = 16;
                        local_38e = 16;
                        func_0062DED6(arg2, arg3, (s16 *)(int)&local_4i, (s16 *)(int)&local_24e, (s16 *)(int)&local_3Cl, (s16 *)(int)&local_Ci, (s16 *)(int)&local_8h, (s16 *)(int)&local_38e, local_20c, 16);
                        SetRect((int)local_34, (local_4i + 160 - arg2) * 2, (local_24e + 120 - arg3) * 2 + 16, (local_4i + 160 - arg2 + local_8h) * 2, (local_24e + 120 - arg3 + local_38e) * 2 + 16);
                        SetRect((int)local_1Cd, local_3Cl, local_Ci, local_3Cl + local_8h, local_Ci + local_38e);
                        func_006422D9(D_00CF1480, D_00CF14A0, (int)local_1Cd, (int)local_34, 0x8000, 0);
                    }
                }
            }
        }
    }
    return 1;
}

/* @draft 0x0062F315 ff7 func_0062F315 */
int func_0062F315(s16 arg0, s16 arg1)
{
    u16 local_98i;
    u16 local_94g;
    int local_90d;
    int local_8Ce[4];
    int local_7Cg[4];
    int local_6Ce[20];
    int local_1Cd;
    int unused_18j[4];
    u16 local_8h;
    u16 local_4i;

    local_94g = 0;
    local_98i = 0;
    local_4i = 320;
    local_8h = 240;
    if (!D_00CF1484) {
        return 0;
    }
    func_0062D6D0((s16 *)(int)&arg0, (s16 *)(int)&arg1, (u16 *)(int)&local_94g, (u16 *)(int)&local_98i, (s16 *)(int)&local_4i, (s16 *)(int)&local_8h);
    local_4i += local_94g;
    local_8h += local_98i;
    D_00CB2CC0 = arg0;
    D_00CB2CC4 = arg1;
    D_00CB2CC8 = D_00CB2CC8 - 160;
    D_00CB2CCC = D_00CB2CCC - 112;
    D_00CB2CD0 = D_00CB2CD0 - 160;
    D_00CB2CD4 = D_00CB2CD4 - 112;
    if (local_94g || (local_98i || (local_4i != 320 || local_8h != 240))) {
        local_6Ce[0] = 100;
        local_1Cd = 0;
        local_90d = ((Com5_5 *)D_00CF1484)->m5(0, 0, 0, 0x400, (int)local_6Ce);
    }
    if (D_00CF0C10 != D_00CF0C18 || D_00CF0C14 != D_00CF0C1C) {
        D_00CF0C10 = D_00CF0C18;
        D_00CF0C14 = D_00CF0C1C;
        func_00661628(D_00CF0C18 * 2, D_00CF0C1C * 2);
    }
    if (D_00CB24E8 >= 0xfff) {
        func_0062E394(D_00CB2CC8, D_00CB2CCC, 1);
    }
    if (D_00CF1524) {
        SetRect((int)local_8Ce, local_94g, local_98i + 8, local_4i, local_8h - 8);
        SetRect((int)local_7Cg, arg0 - D_00CF1500 + local_94g + (-160), local_98i + (arg1 - D_00CF1502) + (-120), arg0 - D_00CF1500 + local_4i + (-160), arg1 - D_00CF1502 + local_8h + (-136));
        if (!D_00CF14EC || !D_00CF14F0) {
            func_00642350(D_00CF1484, D_00CF14F8, (int)local_7Cg, (S_00642350_14 *)(int)local_8Ce, 0);
        } else {
            func_00642350(D_00CF1484, D_00CF14F8, (int)local_7Cg, (S_00642350_14 *)(int)local_8Ce, 1);
        }
    }
    if (D_00CB24E8 > D_00CF0E18[0].f04 && !D_00CF14F0) {
        func_0062E394(D_00CB2CC8, D_00CB2CCC, 1);
    }
    if (D_00CB24E6 > D_00CF0E18[0].f04 && !D_00CF1558) {
        func_0062E76F(D_00CB2CD0, D_00CB2CD4, 1);
    }
    if (D_00CF14B4) {
        func_0062EBA8(0, D_00CF14AC, arg0, arg1, 1, D_00CF0E18[0].f04);
    }
    if (D_00CF0F38 > 0) {
        if (D_00CB24E8 > D_00CF0E2C && !D_00CF14F0) {
            func_0062E394(D_00CB2CC8, D_00CB2CCC, 1);
        }
        if (D_00CB24E6 > D_00CF0E2C && !D_00CF1558) {
            func_0062E76F(D_00CB2CD0, D_00CB2CD4, 1);
        }
    }
    if (1) {
        SetRect((int)local_8Ce, 0, 16, 640, 464);
        SetRect((int)local_7Cg, 0, 8, 320, 232);
        func_006422D9(D_00CF1480, D_00CF1484, (int)local_7Cg, (int)local_8Ce, 0, 0);
    }
    return 1;
}

/* WHAT IT DOES: Writes the palettes of the current field to the file NAME\NAME.fpl.
 * HOW: Builds the path from D_00CF0960 and the field's name, writes the 12 byte head and then the colours. Nothing is
 *      known to call it.
 * Entry: nothing. Exit: nothing. */
/* @implements 0x0062F792 ff7 func_0062F792 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0062F792(void)
{
    int local_2ACe[33];
    S_00428FFC_mC *local_228;
    int local_224o[137];

    if (!func_00620EC4(D_00CF0B18, (S_00620EC4_C *)(int)local_224o)) {
        return;
    }
    strcpy((char *)(int)local_2ACe, D_00CF0960);
    strcat((char *)(int)local_2ACe, (char *)(int)local_224o);
    strcat((char *)(int)local_2ACe, "\\");
    strcat((char *)(int)local_2ACe, (char *)(int)local_224o);
    strcat((char *)(int)local_2ACe, ".fpl");
    local_228 = func_00620480((char *)(int)local_2ACe, "wb");
    if (!local_228) {
        return;
    }
    func_006206C9(local_228, D_00CF0BB4);
    func_006206C9(local_228, D_00CF0BBA << 16 | D_00CF0BB8);
    func_006206C9(local_228, D_00CF0BBE << 16 | D_00CF0BBC);
    func_00620623(local_228, (char *)D_00CF0BB0, D_00CF0BB4 - 12);
    func_0062049E(local_228);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0062F942 ff7 func_0062F942 */
int func_0062F942(int *arg0)
{
    int *local_4i;

    local_4i = arg0;
    D_00CF0BB4 = *local_4i;
    local_4i++;
    D_00CF0BB8 = *local_4i & 0xffff;
    D_00CF0BBA = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BBC = *local_4i & 0xffff;
    D_00CF0BBE = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BB0 = local_4i;
    if (!func_00647000(D_00CF0BBC, D_00CF0BBE, (u16 *)D_00CF0BB0, func_0062FA0E(D_00CF0BBC, D_00CF0BBE))) {
        return 0;
    }
    return 1;
}

/* @draft 0x0062FA0E ff7 func_0062FA0E */
int func_0062FA0E(u16 arg0, u16 arg1)
{
    int local_4i;

    local_4i = 0;
    if (!arg1) {
        local_4i = 2;
    } else if (arg0 <= 16) {
        local_4i = 0;
    } else {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0062FA53 ff7 func_0062FA53 */
int func_0062FA53(int *arg0)
{
    int *local_4i;

    local_4i = arg0;
    D_00CF0BB4 = *local_4i;
    local_4i++;
    D_00CF0BB8 = *local_4i & 0xffff;
    D_00CF0BBA = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BBC = *local_4i & 0xffff;
    D_00CF0BBE = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BB0 = local_4i;
    local_4i = (int *)((int)local_4i + (D_00CF0BB4 >> 2) * 4 + (-12));
    if (!func_00647000(D_00CF0BBC, D_00CF0BBE, (u16 *)D_00CF0BB0, func_0062FA0E(D_00CF0BBC, D_00CF0BBE))) {
        return 0;
    }
    D_00CF0BC8 = *local_4i;
    local_4i++;
    D_00CF0BCC = *local_4i & 0xffff;
    D_00CF0BCE = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BD0 = (u16)(*local_4i & 0xffff) * 2;
    D_00CF0BD2 = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BC4 = local_4i;
    local_4i = (int *)((int)local_4i + (D_00CF0BC8 >> 2) * 4 + (-12));
    D_00CF0BF8 = *local_4i;
    local_4i++;
    if (D_00CF0BF8 > 0) {
        D_00CF0BFC = *local_4i & 0xffff;
        D_00CF0BFE = (u32)(*local_4i & ~0xffff) >> 16;
        local_4i++;
        D_00CF0C00 = (u16)(*local_4i & 0xffff) * 2;
        D_00CF0C02 = (u32)(*local_4i & ~0xffff) >> 16;
        local_4i++;
        D_00CF0BF4 = local_4i;
    }
    return 1;
}

/* @draft 0x0062FC54 ff7 func_0062FC54 */
int func_0062FC54(int *arg0)
{
    int *local_4i;

    local_4i = arg0;
    D_00CF0BA8 = *local_4i;
    local_4i++;
    D_00CF0BAC = *local_4i;
    local_4i++;
    D_00CF0BB4 = *local_4i;
    local_4i++;
    D_00CF0BB8 = *local_4i & 0xffff;
    D_00CF0BBA = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BBC = *local_4i & 0xffff;
    D_00CF0BBE = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BB0 = local_4i;
    *(int *)&local_4i += (D_00CF0BB4 - 12 >> 2) * 4;
    D_00CF0BC8 = *local_4i;
    local_4i++;
    D_00CF0BCC = *local_4i & 0xffff;
    D_00CF0BCE = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BD0 = (u16)(*local_4i & 0xffff) * 2;
    D_00CF0BD2 = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BC4 = local_4i;
    if (!func_00647000(D_00CF0BBC, D_00CF0BBE, (u16 *)D_00CF0BB0, func_0062FE69(D_00CF0BAC))) {
        return 0;
    }
    local_4i = (int *)((int)local_4i + (D_00CF0BC8 >> 2) * 4 + (-12));
    D_00CF0BF8 = *local_4i;
    local_4i++;
    D_00CF0BFC = *local_4i & 0xffff;
    D_00CF0BFE = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0C00 = (u16)(*local_4i & 0xffff) * 2;
    D_00CF0C02 = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0BF4 = local_4i;
    return 1;
}

/* @draft 0x0062FE69 ff7 func_0062FE69 */
int func_0062FE69(int arg0)
{
    int local_4i;

    local_4i = 0;
    switch (arg0 & 3) {
    case 0:
        local_4i = 0;
        break;
    case 1:
        local_4i = 1;
        break;
    case 2:
        local_4i = 2;
        break;
    case 3:
        local_4i = 3;
    }
    return local_4i;
}

/* @draft 0x0062FEC8 ff7 func_0062FEC8 */
int func_0062FEC8(void)
{
    D_00CF0C08 = 1;
    func_0064170E((S_0064170E_8 *)&D_00CF0BA8, 0);
    return 1;
}

/* @draft 0x0062FEEB ff7 func_0062FEEB */
void func_0062FEEB(void)
{
    qsort((int)D_00CF0ABC, D_00CF0ACC, 16, (int)func_0062FF0E);
}

/* WHAT IT DOES: Compares two background tiles by depth, for sorting.
 * HOW: A tile's depth is the 16 bit number in its bytes 4 and 5. Two bytes of 128 count as depth 0.
 * Entry: the two tiles. Exit: 1 when the first's number is greater, else 0. */
/* @implements 0x0062FF0E ff7 func_0062FF0E */
int func_0062FF0E(S_0062FF0E_8 *arg0, S_0062FF0E_C *arg1)
{
    u32 second;
    u32 first;

    if (arg0->f04 != 128 || arg0->f05 != 128) {
        first = arg0->f04 + arg0->f05 * 256;
    } else {
        first = 0;
    }
    if (arg1->f04 != 128 || arg1->f05 != 128) {
        second = arg1->f04 + arg1->f05 * 256;
    } else {
        second = 0;
    }
    return first > second;
}

/* @draft 0x0062FFA2 ff7 func_0062FFA2 */
int func_0062FFA2(u16 arg0, u16 arg1, u16 arg2, u16 arg3, int arg4)
{
    int local_78g;
    int local_74[20];
    int local_24c;
    int unused_20j[4];
    int local_10m[4];

    if (arg0 < 0 || (arg1 < 0 || (arg0 + arg2 > 630 || arg1 + arg3 > 460))) {
        return 0;
    }
    local_74[0] = 100;
    local_24c = 255;
    SetRect((int)local_10m, arg0, arg1, arg0 + arg2, arg1 + arg3);
    local_78g = ((Com5_5 *)D_00CF1480)->m5((int)local_10m, 0, 0, 0x400, (int)local_74);
    if (local_78g) {
        return 0;
    }
    return 1;
}

/* @draft 0x0063008B ff7 func_0063008B */
void func_0063008B(void)
{
    u16 local_8a;
    int local_4i;

    local_4i = 0;
    for (local_8a = 0; local_8a < 4 & !local_4i; local_8a++) {
        if (D_00CF0C68[local_8a].f2C == 2 || D_00CF0C68[local_8a].f2C == 6) {
            local_4i = 1;
            func_0062FFA2(D_00CF0C68[local_8a].f04 * 2, D_00CF0C68[local_8a].f06 * 2, D_00CF0C68[local_8a].f08 * 2, D_00CF0C68[local_8a].f0A * 2, 0);
            D_00CF0C0C = 1;
        }
    }
    if (!local_4i) {
        D_00CF0C0C = 0;
    }
}

/* @draft 0x0063018A ff7 func_0063018A */
int func_0063018A(int *arg0)
{
    int *local_4i;

    local_4i = arg0;
    D_00CF0B48 = *local_4i;
    local_4i++;
    D_00CF0B4C = *local_4i;
    local_4i++;
    D_00CF0B54 = *local_4i;
    local_4i++;
    D_00CF0B58 = *local_4i & 0xffff;
    D_00CF0B5A = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0B5C = *local_4i & 0xffff;
    D_00CF0B5E = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0B50 = local_4i;
    local_4i = (int *)((int)local_4i + (D_00CF0B54 >> 2) * 4 + (-12));
    D_00CF0B68 = *local_4i;
    local_4i++;
    D_00CF0B6C = *local_4i & 0xffff;
    D_00CF0B6E = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0B70 = (u16)(*local_4i & 0xffff) * 2;
    D_00CF0B72 = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i++;
    D_00CF0B64 = local_4i;
    if (!func_006482F8(D_00CF0B5C, D_00CF0B5E, (u16 *)D_00CF0B50, func_0062FA0E(D_00CF0B5C, D_00CF0B5E))) {
        return 0;
    }
    return 1;
}

/* @draft 0x00630310 ff7 func_00630310 */
void func_00630310(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1)
{
    arg1->f24 = (S_00428FFC_mC *)D_00CF0960;
    arg1->f00 |= 0x10;
    D_00CF0B40 = func_00670A6F(1, 12, arg1, D_00CF08D8, arg0->f910);
}

/* @draft 0x00630350 ff7 func_00630350 */
void func_00630350(s16 arg0, s16 arg1)
{
    int local_20e[4];
    int local_10m[4];

    if (!D_00CF1488) {
    } else {
        SetRect((int)local_10m, 0, 0, 32, 32);
        SetRect((int)local_20e, arg0, arg1, arg0 + 32, arg1 + 32);
        func_00642350(D_00CF1480, D_00CF1488, (int)local_10m, (S_00642350_14 *)(int)local_20e, 1);
    }
}

/* @draft 0x006303BA ff7 func_006303BA */
int func_006303BA(s16 arg0, s16 arg1)
{
    s16 local_20k;
    s16 local_1Cl;
    u16 local_18g;
    u16 local_14e;
    u16 local_10c;
    u16 local_Ch;
    u16 local_8g;
    int local_4i;

    local_18g = 0;
    local_4i = 0;
    local_1Cl = arg0 + 160 - D_00CB2CC0;
    local_20k = arg1 + 120 - D_00CB2CC4;
    for (local_18g = 0; local_18g < D_00CF0F38 && !local_4i; local_18g++) {
        if (D_00CF0E18[local_18g].f04 > 350) {
            local_8g = 25;
            local_Ch = 25;
            local_10c = 70;
            local_14e = 20;
        } else {
            local_8g = 40;
            local_Ch = 40;
            local_10c = 100;
            local_14e = 30;
        }
        if (D_00CF0E18[local_18g].f06 < local_1Cl + local_8g && (D_00CF0E18[local_18g].f06 > local_1Cl - local_Ch && (D_00CF0E18[local_18g].f08 < local_20k + local_10c && D_00CF0E18[local_18g].f08 > local_20k - local_14e))) {
            local_4i = 1;
        }
    }
    return !local_4i;
}
