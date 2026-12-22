#include "game.h"

/* @draft 0x005C71D0 ff7 func_005C71D0 */
void func_005C71D0(S_005C7542_C *arg0, int arg1, int arg2)
{
    int local_88i;
    u8 local_84g[4];
    int unused_80k[9];
    int local_5Cg;
    int local_58a;
    int local_54o;
    int local_50m;
    int local_4Cn[18];
    int local_4i;

    func_005C74A4((S_005C74A4_8 *)(int)&local_88i, arg0);
    if (arg2 != -1) {
        D_00BF7DD0[arg2] = 0;
        D_00BF7DD4[arg2] = local_84g[1];
    }
    func_005C7642((S_005C7642_8 *)(int)&local_88i);
    local_54o = arg1;
    func_005C76D9((S_005C76D9_8 *)(int)&local_88i);
    if (arg2 != -1) {
        D_00BF7D00[arg2] = local_58a;
        D_00BF7CF0[arg2] = local_5Cg;
        D_00BF7D10[arg2].f00 = local_50m;
        for (local_4i = 0; local_4i <= 10; local_4i++) {
            *(int *)((char *)D_00BF7D10 + arg2 * 48 + local_4i * 4 + 4) = local_4Cn[local_4i];
        }
    }
    func_005C7542((S_005C7542_8 *)(int)&local_88i, arg0);
}

/* @draft 0x005C72A6 ff7 func_005C72A6 */
void func_005C72A6(S_005C7542_C *arg0)
{
    int local_9Cl;
    int local_98;
    s8 local_94g;
    int local_90d;
    u8 local_8Ce[4];
    s16 local_88c[18];
    int local_64a;
    int unused_60l;
    int local_5Cc;
    int unused_58i[19];
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = 0;
    local_98 = 0;
    local_94g = 0;
    if (arg0->f00 < 9) {
        local_94g = D_0098E4CA[arg0->f00].f00;
    }
    for (local_8h = 0; local_8h < 9; local_8h++) {
        if (D_00DB23C6 & 1 << local_8h) {
            for (local_Cj = 0; local_Cj < 9; local_Cj++) {
                local_9Cl = D_00DB1374[local_Cj].f00;
                if (local_9Cl == local_8h) {
                    if (local_9Cl == arg0->f00) {
                        break;
                    }
                    local_4i += D_00DB1374[local_Cj].f01;
                    local_98++;
                    break;
                }
            }
        }
    }
    if (!local_98) {
        local_98 = 1;
        local_4i = arg0->f01;
    }
    local_4i /= local_98;
    if (local_94g & 1) {
        local_4i = D_00DB1EC6;
    } else {
        local_4i += local_94g / 2;
    }
    if (local_4i < 1) {
        local_4i = 1;
    }
    func_005C74A4((S_005C74A4_8 *)(int)&local_90d, arg0);
    if (local_94g & 1) {
        local_64a = 0;
        local_8Ce[1] = 1;
        for (local_8h = 0; local_8h < 8; local_8h++) {
            local_88c[local_8h] = 0;
        }
    }
    func_005C7642((S_005C7642_8 *)(int)&local_90d);
    local_5Cc = func_005C77FA((S_005C76D9_8 *)(int)&local_90d, local_4i - 1);
    func_005C76D9((S_005C76D9_8 *)(int)&local_90d);
    func_005C7542((S_005C7542_8 *)(int)&local_90d, arg0);
}

/* @draft 0x005C74A4 ff7 func_005C74A4 */
void func_005C74A4(S_005C74A4_8 *arg0, S_005C7542_C *arg1)
{
    arg0->f04 = arg1->f00;
    arg0->f05 = arg1->f01;
    arg0->f08 = arg1->f02;
    arg0->f0A = arg1->f03;
    arg0->f0C = arg1->f04;
    arg0->f0E = arg1->f05;
    arg0->f10 = arg1->f06;
    arg0->f12 = arg1->f07;
    arg0->f14 = arg1->f2E;
    arg0->f16 = arg1->f32;
    arg0->f2C = arg1->f3C;
}

/* @draft 0x005C7542 ff7 func_005C7542 */
void func_005C7542(S_005C7542_8 *arg0, S_005C7542_C *arg1)
{
    arg1->f01 = arg0->f05;
    arg1->f02 = arg0->f18;
    arg1->f03 = arg0->f1A;
    arg1->f04 = arg0->f1C;
    arg1->f05 = arg0->f1E;
    arg1->f06 = arg0->f20;
    arg1->f07 = arg0->f22;
    arg1->f2E = arg0->f24;
    arg1->f32 = arg0->f26;
    arg1->f3C = arg0->f30;
    arg1->f80 = arg0->f80 - arg0->f30;
    arg1->f21 = 0;
    if (arg0->f80 - arg0->f7C) {
        arg1->f21 = (u32)((arg0->f30 - arg0->f7C) * 61) / (arg0->f80 - arg0->f7C);
    }
    if (arg0->f05 >= 99) {
        arg1->f80 = 0;
        arg1->f21 = 61;
    }
}

/* @draft 0x005C7642 ff7 func_005C7642 */
void func_005C7642(S_005C7642_8 *arg0)
{
    int local_4i;

    arg0->f28 = arg0->f04 * 56 + (int)D_0098E4C0;
    for (local_4i = 0; local_4i < 8; local_4i++) {
        if (!*(u16 *)((char *)arg0 + local_4i * 2 + 8)) {
            *(s16 *)((char *)arg0 + local_4i * 2 + 8) = 1;
        }
        *(s16 *)((char *)arg0 + local_4i * 2 + 24) = *(s16 *)((char *)arg0 + local_4i * 2 + 8);
    }
    for (local_4i = 0; local_4i < 16; local_4i++) {
        *(int *)((char *)arg0 + local_4i * 4 + 60) = 0;
    }
}

/* @draft 0x005C76D9 ff7 func_005C76D9 */
void func_005C76D9(S_005C76D9_8 *arg0)
{
    int local_10i;
    u32 local_Cd;
    int local_8e;
    int local_4i;

    local_8e = 0;
    arg0->f30 = arg0->f2C + arg0->f34;
    if (arg0->f30 > 0x3b9ac9ff) {
        arg0->f30 = 0x3b9ac9ff;
    }
    arg0->f38 = func_005C77FA(arg0, arg0->f05 - 1);
    arg0->f7C = arg0->f38;
    while ((local_4i = arg0->f05) < 99) {
        local_Cd = func_005C77FA(arg0, local_4i);
        arg0->f80 = local_Cd;
        if (local_8e < 16) {
            *(int *)((char *)arg0 + local_8e * 4 + 60) = local_Cd;
            local_8e++;
        }
        if (local_Cd <= arg0->f30) {
            for (local_10i = 0; local_10i < 6; local_10i++) {
                func_005C78A2(arg0, local_10i);
            }
            func_005C79C0(arg0);
            func_005C7AB6(arg0);
            arg0->f05++;
            arg0->f7C = local_Cd;
        } else {
            break;
        }
    }
}

/* @draft 0x005C77FA ff7 func_005C77FA */
int func_005C77FA(S_005C76D9_8 *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    arg0->f00 = 0;
    if (arg1) {
        arg0->f00 = arg1 <= 60 ? (arg1 - 1) / 10 : (arg1 - 61) / 20 + 6;
    }
    for (local_8a = 1; local_8a <= arg1; local_8a++) {
        local_4i += *(u8 *)((char *)D_0098E6DC + arg0->f28[8] * 16 + arg0->f00 * 2) * local_8a * local_8a / 10;
    }
    return local_4i;
}

/* @draft 0x005C78A2 ff7 func_005C78A2 */
void func_005C78A2(S_005C76D9_8 *arg0, int arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = func_005C796C(arg0, arg0->f05 + 1, arg1);
    local_10i = local_4i - *(u16 *)((char *)arg0 + arg1 * 2 + 24);
    local_Cd = func_005C792E(local_10i);
    local_8e = *(u16 *)((char *)arg0 + arg1 * 2 + 24);
    local_8e += D_0098E6B8[local_Cd];
    if (local_8e > 100) {
        local_8e = 100;
    }
    *(s16 *)((char *)arg0 + arg1 * 2 + 24) = local_8e;
}

/* @draft 0x005C792E ff7 func_005C792E */
int func_005C792E(int arg0)
{
    int local_4i;

    local_4i = arg0 + (func_005C8B11() & 7) + 1;
    if (local_4i < 0) {
        local_4i = 0;
    } else if ((u32)local_4i >= 12) {
        local_4i = 11;
    }
    return local_4i;
}

/* @draft 0x005C796C ff7 func_005C796C */
int func_005C796C(S_005C76D9_8 *arg0, int arg1, int arg2)
{
    return *(u8 *)((char *)D_0098E6DC + arg0->f28[arg2] * 16 + arg0->f00 * 2) * arg1 / 100 + *(s8 *)((char *)D_0098E6DC + arg0->f28[arg2] * 16 + arg0->f00 * 2 + 1);
}

/* @draft 0x005C79C0 ff7 func_005C79C0 */
void func_005C79C0(S_005C76D9_8 *arg0)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = func_005C7A71(arg0, arg0->f05);
    local_8f = func_005C7A71(arg0, arg0->f05 + 1);
    local_14i = local_Cf * 100 / arg0->f24 - 100;
    local_10d = func_005C792E(local_14i);
    local_4i = arg0->f24;
    local_4i += (local_8f - local_Cf) * D_0098E6C4[local_10d] / 100;
    if (local_4i > 0x270f) {
        local_4i = 0x270f;
    }
    arg0->f24 = local_4i;
}

/* @draft 0x005C7A71 ff7 func_005C7A71 */
int func_005C7A71(S_005C76D9_8 *arg0, int arg1)
{
    return *(u8 *)((char *)D_0098E6DC + arg0->f28[6] * 16 + arg0->f00 * 2) * arg1 + *(s8 *)((char *)D_0098E6DC + arg0->f28[6] * 16 + arg0->f00 * 2 + 1) * 40;
}

/* @draft 0x005C7AB6 ff7 func_005C7AB6 */
void func_005C7AB6(S_005C76D9_8 *arg0)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_8f = func_005C7B67(arg0, arg0->f05);
    local_4i = func_005C7B67(arg0, arg0->f05 + 1);
    local_10d = local_8f * 100 / arg0->f26 - 100;
    local_Cf = func_005C792E(local_10d);
    local_14i = arg0->f26;
    local_14i += (local_4i - local_8f) * D_0098E6D0[local_Cf] / 100;
    if (local_14i > 999) {
        local_14i = 999;
    }
    arg0->f26 = local_14i;
}

/* @draft 0x005C7B67 ff7 func_005C7B67 */
int func_005C7B67(S_005C76D9_8 *arg0, int arg1)
{
    return *(u8 *)((char *)D_0098E6DC + arg0->f28[7] * 16 + arg0->f00 * 2) * arg1 / 10 + *(s8 *)((char *)D_0098E6DC + arg0->f28[7] * 16 + arg0->f00 * 2 + 1) * 2;
}
