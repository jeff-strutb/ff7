#include "game.h"

/* WHAT IT DOES: Rounds a float to the nearest whole number.
 * HOW: A half goes to the even neighbour. Written out here as plain C++; hand-written assembly in the
 *      original, which lets the floating point unit do it in one step.
 * Entry: the float.
 * Exit: the whole number. */
/* @draft 0x00755240 ff7 func_00755240 */
int func_00755240(float arg0)
{
    __int64 whole = (__int64)arg0;
    double rest = arg0 - (double)whole;

    if (rest < 1.0 && (rest > 0.5 || (rest == 0.5 && whole & 1))) {
        whole++;
    } else if (rest > -1.0 && (rest < -0.5 || (rest == -0.5 && whole & 1))) {
        whole--;
    }
    return (int)whole;
}

/* @draft 0x0075525D ff7 func_0075525D */
void func_0075525D(S_0075525D_8 *arg0, int arg1)
{
    float local_28k;
    float local_24i;
    float local_20g[3];
    float local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    func_006612A9(func_00660ACD(), (S_006612A9_C *)D_00E2AD60);
    func_0069AD1F((S_005EF440_m4 *)D_00E2AD60, (int)D_00E276DC);
    func_0067C95F((int)D_00E2AD60, (int)D_00E2AD20);
    local_Ch = (D_00DD7EE0 >> 1) + D_00E1DA0C;
    local_8g = 0;
    local_10c = 0;
    do {
        D_00E29920[local_10c].f00 = (float)arg0->f00;
        D_00E29920[local_10c].f04 = (float)arg0->f02;
        D_00E29920[local_10c].f08 = (float)arg0->f04;
        func_0066C8B0((int)D_00E2AD20, local_10c * 12 + (int)&D_00E29920[0].f00, (int)local_20g);
        func_0066C9BD((int)D_00E2AD60, local_10c * 12 + (int)&D_00E29920[0].f00, local_10c * 12 + (int)&D_00E29F20[0].f00);
        arg0++;
        local_8g -= arg1;
        local_10c++;
        if (local_8g > 0) {
            local_28k = (float)local_8g * 0.015625f;
            local_4i += -local_Ch;
            if (local_4i < 0) {
                local_4i = 0 - local_4i;
            }
            local_24i = (float)local_4i * 0.03125f;
            local_28k += local_24i;
            local_28k *= local_28k;
            D_00E29920[local_10c - 2].f04 -= local_28k;
        }
        local_8g = ((int (*)(int))func_00755240)(*(int *)((char *)D_00E29F20 + (local_10c - 1) * 12 + 8));
        local_4i = func_00755240(local_20g[0] / local_14e);
        local_8g >>= 2;
    } while (local_10c < 122);
}

/* @draft 0x00755413 ff7 func_00755413 */
void func_00755413(void)
{
    float local_40j;
    float local_3Cn;
    float local_38g;
    int local_34i;
    int local_30f;
    int local_2Cj;
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_34i = 0;
    local_4i = D_00E1DA0C;
    local_Cj = D_00E1DA10;
    local_8h = D_00DD7EE0 + D_00E1DA0C;
    local_10n = D_00DD7DD0 + D_00E1DA10;
    func_0066C8B0((int)D_00E2AD20, local_34i * 12 + (int)&D_00E29920[0].f00, local_34i * 16 + (int)&D_00E2A520[0].f00);
    func_0066C8B0((int)D_00E2AD20, (local_34i + 1) * 12 + (int)&D_00E29920[0].f00, (local_34i + 1) * 16 + (int)&D_00E2A520[0].f00);
    func_0066C8B0((int)D_00E2AD20, (local_34i + 2) * 12 + (int)&D_00E29920[0].f00, (local_34i + 2) * 16 + (int)&D_00E2A520[0].f00);
    local_2Cj = 41;
    for (local_34i = 3; local_2Cj > 0; local_2Cj--, local_34i += 3) {
        func_0066C8B0((int)D_00E2AD20, local_34i * 12 + (int)&D_00E29920[0].f00, local_34i * 16 + (int)&D_00E2A520[0].f00);
        func_0066C8B0((int)D_00E2AD20, (local_34i + 1) * 12 + (int)&D_00E29920[0].f00, (local_34i + 1) * 16 + (int)&D_00E2A520[0].f00);
        func_0066C8B0((int)D_00E2AD20, (local_34i + 2) * 12 + (int)&D_00E29920[0].f00, (local_34i + 2) * 16 + (int)&D_00E2A520[0].f00);
        local_38g = 1.0f / D_00E2A520[local_34i - 3].f0C;
        local_3Cn = 1.0f / D_00E2A520[local_34i - 2].f0C;
        local_40j = 1.0f / D_00E2A520[local_34i - 1].f0C;
        D_00E29F20[local_34i - 3].f00 = D_00E2A520[local_34i - 3].f00 * local_38g;
        D_00E29F20[local_34i - 3].f04 = D_00E2A520[local_34i - 3].f04 * local_38g;
        D_00E29F20[local_34i - 2].f00 = D_00E2A520[local_34i - 2].f00 * local_3Cn;
        D_00E29F20[local_34i - 2].f04 = D_00E2A520[local_34i - 2].f04 * local_3Cn;
        D_00E29F20[local_34i - 1].f00 = D_00E2A520[local_34i - 1].f00 * local_40j;
        D_00E29F20[local_34i - 1].f04 = D_00E2A520[local_34i - 1].f04 * local_40j;
        local_14a = ((int (*)(int))func_00755240)(*(int *)((char *)D_00E29F20 + (local_34i - 3) * 12));
        local_24e = ((int (*)(int))func_00755240)(*(int *)((char *)D_00E29F20 + (local_34i - 3) * 12 + 4));
        local_18p = ((int (*)(int))func_00755240)(*(int *)((char *)D_00E29F20 + (local_34i - 2) * 12));
        local_28 = ((int (*)(int))func_00755240)(*(int *)((char *)D_00E29F20 + (local_34i - 2) * 12 + 4));
        local_20b = ((int (*)(int))func_00755240)(*(int *)((char *)D_00E29F20 + (local_34i - 1) * 12));
        local_30f = ((int (*)(int))func_00755240)(*(int *)((char *)D_00E29F20 + (local_34i - 1) * 12 + 4));
        D_00E2AD94[local_34i] = local_14a < local_8h & local_14a >= local_4i;
        local_1Cf = local_24e < local_10n & local_24e >= local_Cj;
        D_00E2AD94[local_34i] |= local_1Cf * 256;
        D_00E2AD98[local_34i] = local_18p < local_8h & local_18p >= local_4i;
        local_1Cf = local_28 < local_10n & local_28 >= local_Cj;
        D_00E2AD98[local_34i] |= local_1Cf * 256;
        D_00E2AD9C[local_34i] = local_20b < local_8h & local_20b >= local_4i;
        local_1Cf = local_30f < local_10n & local_30f >= local_Cj;
        D_00E2AD9C[local_34i] |= local_1Cf * 256;
    }
}

/* @draft 0x0075583C ff7 func_0075583C */
void func_0075583C(S_00756FCD_m4 *arg0, int arg1, int arg2, int arg3)
{
    S_0075583C_mFC *local_FCd;
    float local_F8a;
    S_0075583C_mF4 *local_F4a;
    float local_F0b;
    S_0075583C_mEC *local_ECe;
    float local_E8b;
    int local_E4b;
    u8 local_E0o;
    int local_DCb;
    int local_D8o;
    float local_D4o;
    u8 local_D0a;
    int local_CCd;
    int local_C8p;
    int local_C4a;
    int local_C0n;
    int local_BCa;
    int local_B8n;
    int local_B4n;
    int local_B0o;
    int local_ACb;
    int local_A8o;
    int local_A4o;
    int local_A0l;
    int local_9Ce;
    float local_98b;
    u8 local_94b;
    float local_90c;
    float local_8Cf;
    S_0075583C_m88 *local_88c;
    int local_84c;
    float local_80a;
    float local_7Cd;
    float local_78p;
    float local_74a;
    int local_70b;
    S_0075583C_m6C *local_6Ce;
    u8 local_68b;
    float local_64b;
    float local_60o;
    float local_5Cb;
    float local_58o;
    float local_54o;
    S_0075583C_m50 *local_50p;
    int local_4Cc;
    int local_48p;
    int local_44p;
    float local_40n;
    float local_3Ca;
    float local_38m;
    float local_34n;
    float local_30o;
    float local_2Cb;
    int local_28o;
    float local_24o;
    int local_20;
    int local_1Co;
    int local_18l;
    int *local_14;
    int local_10m;
    int local_Cl;
    int local_8i;
    S_00756FCD_m4 *local_4i;

    local_8i = 0;
    local_18l = -1;
    local_1Co = local_18l;
    local_20 = local_1Co;
    local_A0l = 0x437f0000;
    local_B0o = local_A0l;
    local_C0n = local_B0o;
    local_A4o = 0x437f0000;
    local_B4n = local_A4o;
    local_C4a = local_B4n;
    local_A8o = 0x437f0000;
    local_B8n = local_A8o;
    local_C8p = local_B8n;
    local_9Ce = 0x437f0000;
    local_ACb = local_9Ce;
    local_BCa = local_ACb;
    local_54o = (float)((D_00DD7EE0 >> 1) + D_00E1DA0C);
    local_4i = arg0;
    do {
        local_70b = D_00E2ADA0[local_4i->f00] | D_00E2ADA0[local_4i->f01] | D_00E2ADA0[local_4i->f02];
        if (!(local_70b & 0xff) | !(local_70b & 0xff00)) {
            goto L_007569B3;
        }
        local_8Cf = D_00E29F20[local_4i->f00].f08 - D_00E29F20[local_4i->f01].f08;
        local_28o = *(int *)((char *)D_00E29F20 + local_4i->f02 * 12 + 8);
        local_2Cb = func_00756E74((S_00756E74_8 *)(local_4i->f00 * 12 + (int)&D_00E29F20[0].f00), (S_00756E74_C *)(local_4i->f01 * 12 + (int)&D_00E29F20[0].f00), (S_00756E74_10 *)(local_4i->f02 * 12 + (int)&D_00E29F20[0].f00));
        if (!D_00E276F8) {
            goto L_00755A16;
        }
        if (((int)D_00E276F8 - (int)local_4i) / 12) {
            goto L_00755A16;
        }
        D_00E276F8 = 0;
L_00755A16:
        local_98b = D_00E29F20[local_4i->f00].f08 - D_00E29F20[local_4i->f02].f08;
        local_50p = (S_0075583C_m50 *)(arg2 + local_4i->f00 * 8);
        if (((int (*)(int))func_00755240)(*(int *)&local_2Cb) < 0) {
            goto L_007569B3;
        }
        local_6Ce = (S_0075583C_m6C *)(arg2 + local_4i->f01 * 8);
        if (((int (*)(int))func_00755240)(*(int *)&local_8Cf) < 0) {
            goto L_00755ACF;
        }
        local_88c = (S_0075583C_m88 *)(arg2 + local_4i->f02 * 8);
        if (((int (*)(int))func_00755240)(*(int *)&local_98b) < 0) {
            goto L_00755B37;
        }
        local_28o = *(int *)((char *)D_00E29F20 + local_4i->f00 * 12 + 8);
        goto L_00755B37;
L_00755ACF:
        local_D4o = D_00E29F20[local_4i->f01].f08 - D_00E29F20[local_4i->f02].f08;
        local_88c = (S_0075583C_m88 *)(arg2 + local_4i->f02 * 8);
        if (((int (*)(int))func_00755240)(*(int *)&local_D4o) < 0) {
            goto L_00755B37;
        }
        local_28o = *(int *)((char *)D_00E29F20 + local_4i->f01 * 12 + 8);
L_00755B37:
        local_10m = ((int (*)(int))func_00755240)(local_28o) - D_00E29310;
        if (local_10m > 0) {
            goto L_00755EFD;
        }
        local_94b = D_00E29F20[local_4i->f00].f00 < local_54o;
        local_D0a = local_54o < D_00E29F20[local_4i->f00].f00;
        local_68b = D_00E29F20[local_4i->f01].f00 < local_54o;
        local_E0o = local_54o < D_00E29F20[local_4i->f01].f00;
        local_94b |= local_68b;
        local_D0a |= local_E0o;
        local_68b = D_00E29F20[local_4i->f02].f00 < local_54o;
        local_E0o = local_54o < D_00E29F20[local_4i->f02].f00;
        local_94b |= local_68b;
        local_D0a |= local_E0o;
        local_94b &= local_D0a;
        if (!local_94b) {
            goto L_00755EFD;
        }
        local_94b = D_00E29F20[local_4i->f00].f04 < local_54o;
        local_D0a = local_54o < D_00E29F20[local_4i->f00].f04;
        local_68b = D_00E29F20[local_4i->f01].f04 < local_54o;
        local_E0o = local_54o < D_00E29F20[local_4i->f01].f04;
        local_94b |= local_68b;
        local_D0a |= local_E0o;
        local_68b = D_00E29F20[local_4i->f02].f04 < local_54o;
        local_E0o = local_54o < D_00E29F20[local_4i->f02].f04;
        local_94b |= local_68b;
        local_D0a |= local_E0o;
        local_94b &= local_D0a;
        if (!local_94b) {
            goto L_00755EFD;
        }
        D_00E28B08 = 1;
L_00755EFD:
        if (((int (*)(int))func_00755240)(*(int *)((char *)D_00E2A520 + local_4i->f00 * 16 + 12)) > 0 && (((int (*)(int))func_00755240)(*(int *)((char *)D_00E2A520 + local_4i->f01 * 16 + 12)) > 0 && ((int (*)(int))func_00755240)(*(int *)((char *)D_00E2A520 + local_4i->f02 * 16 + 12)) > 0)) {
            local_4Cc = 0;
            if (!D_00E28B0C) {
                goto L_007563F3;
            }
            func_00756ECB((int *)(local_4i->f00 * 12 + (int)&D_00E29F20[0].f08), (int *)(local_4i->f01 * 12 + (int)&D_00E29F20[0].f08), (int *)(local_4i->f02 * 12 + (int)&D_00E29F20[0].f08), (int *)(int)&local_48p, (int *)(int)&local_44p, (int *)(int)&local_DCb);
            *(int *)((char *)&local_20 + local_48p * 4) = D_00E1CD60[0];
            *(int *)((char *)&local_20 + local_44p * 4) = D_00E1CD70;
            *(int *)((char *)&local_20 + local_DCb * 4) = D_00E1CD80;
            *(int *)((char *)&local_C0n + local_48p * 16) = *(int *)((char *)D_00E1A528 + 8);
            *(int *)((char *)&local_C0n + local_44p * 16) = D_00E1A570;
            *(int *)((char *)&local_C0n + local_DCb * 16) = D_00E1A5B0;
            *(int *)((char *)&local_C4a + local_48p * 16) = *(int *)((char *)D_00E1A528 + 4);
            *(int *)((char *)&local_C4a + local_44p * 16) = D_00E1A56C;
            *(int *)((char *)&local_C4a + local_DCb * 16) = D_00E1A5AC;
            *(int *)((char *)&local_C8p + local_48p * 16) = *(int *)D_00E1A528;
            *(int *)((char *)&local_C8p + local_44p * 16) = D_00E1A568;
            *(int *)((char *)&local_C8p + local_DCb * 16) = D_00E1A5A8;
            local_9Ce = 0x437f0000;
            local_ACb = local_9Ce;
            local_BCa = local_ACb;
            local_10m = ((int (*)(int))func_00755240)(local_28o) - D_00E28B0C;
            if (local_10m <= 0) {
                goto L_007563F3;
            }
            local_10m = (u32)local_10m >> 3;
            local_10m &= 0xffc0;
            local_4Cc = local_10m;
            local_Cl = (u32)(local_4Cc + 64) >> 2;
            *(int *)((char *)&local_20 + local_48p * 4) = D_00E1CD40[local_Cl];
            *(int *)((char *)&local_20 + local_44p * 4) = D_00E1CD50[local_Cl];
            *(int *)((char *)&local_20 + local_DCb * 4) = D_00E1CD60[local_Cl];
            *(int *)((char *)&local_C8p + local_48p * 16) = *(int *)((char *)D_00E1A528 + (local_Cl - 8) * 16);
            *(int *)((char *)&local_C4a + local_48p * 16) = *(int *)((char *)D_00E1A528 + (local_Cl - 4) * 16 + 4);
            *(int *)((char *)&local_C0n + local_48p * 16) = *(int *)((char *)D_00E1A528 + local_Cl * 16 + 8);
            *(int *)((char *)&local_BCa + local_48p * 16) = 0x437f0000;
            *(int *)((char *)&local_C8p + local_44p * 16) = *(int *)((char *)D_00E1A528 + (local_Cl - 8) * 16);
            *(int *)((char *)&local_C4a + local_44p * 16) = *(int *)((char *)D_00E1A528 + (local_Cl - 4) * 16 + 4);
            *(int *)((char *)&local_C0n + local_44p * 16) = *(int *)((char *)D_00E1A528 + local_Cl * 16 + 8);
            *(int *)((char *)&local_BCa + local_44p * 16) = 0x437f0000;
            *(int *)((char *)&local_C8p + local_DCb * 16) = *(int *)((char *)D_00E1A528 + (local_Cl - 8) * 16);
            *(int *)((char *)&local_C4a + local_DCb * 16) = *(int *)((char *)D_00E1A528 + (local_Cl - 4) * 16 + 4);
            *(int *)((char *)&local_C0n + local_DCb * 16) = *(int *)((char *)D_00E1A528 + local_Cl * 16 + 8);
            *(int *)((char *)&local_BCa + local_DCb * 16) = 0x437f0000;
            local_10m -= 960;
            if (local_10m <= 0) {
                goto L_007563F3;
            }
            local_4Cc = 255;
            *(int *)((char *)&local_20 + local_48p * 4) = D_00E1CD40[local_4Cc];
            *(int *)((char *)&local_20 + local_44p * 4) = D_00E1CD50[local_4Cc];
            *(int *)((char *)&local_20 + local_DCb * 4) = D_00E1CD60[local_4Cc];
            *(int *)((char *)&local_C8p + local_48p * 16) = *(int *)((char *)D_00E1A528 + (local_4Cc - 8) * 16);
            *(int *)((char *)&local_C4a + local_48p * 16) = *(int *)((char *)D_00E1A528 + (local_4Cc - 4) * 16 + 4);
            *(int *)((char *)&local_C0n + local_48p * 16) = *(int *)((char *)D_00E1A528 + local_4Cc * 16 + 8);
            *(int *)((char *)&local_BCa + local_48p * 16) = 0x437f0000;
            *(int *)((char *)&local_C8p + local_44p * 16) = *(int *)((char *)D_00E1A528 + (local_4Cc - 8) * 16);
            *(int *)((char *)&local_C4a + local_44p * 16) = *(int *)((char *)D_00E1A528 + (local_4Cc - 4) * 16 + 4);
            *(int *)((char *)&local_C0n + local_44p * 16) = *(int *)((char *)D_00E1A528 + local_4Cc * 16 + 8);
            *(int *)((char *)&local_BCa + local_44p * 16) = 0x437f0000;
            *(int *)((char *)&local_C8p + local_DCb * 16) = *(int *)((char *)D_00E1A528 + (local_4Cc - 8) * 16);
            *(int *)((char *)&local_C4a + local_DCb * 16) = *(int *)((char *)D_00E1A528 + (local_4Cc - 4) * 16 + 4);
            *(int *)((char *)&local_C0n + local_DCb * 16) = *(int *)((char *)D_00E1A528 + local_4Cc * 16 + 8);
            *(int *)((char *)&local_BCa + local_DCb * 16) = 0x437f0000;
L_007563F3:
            local_14 = (int *)((int)local_4i + 8);
            local_84c = *local_14;
            local_84c >>= 14;
            local_84c &= 0x7fc;
            local_84c >>= 2;
            if (func_0066DC3B(1, (S_00428FFC_mC *)D_00E1D1C0[local_84c]) && func_00742B29()) {
                local_24o = (float)(local_4i->f04 - D_00E1E7A8[local_84c].f00) * *(float *)((char *)D_00E1D1C0[local_84c] + 36);
                local_64b = (float)(local_4i->f05 - D_00E1E7A8[local_84c].f02) * *(float *)((char *)D_00E1D1C0[local_84c] + 40);
                local_30o = (float)(local_4i->f06 - D_00E1E7A8[local_84c].f00) * *(float *)((char *)D_00E1D1C0[local_84c] + 36);
                local_80a = (float)(local_4i->f07 - D_00E1E7A8[local_84c].f02) * *(float *)((char *)D_00E1D1C0[local_84c] + 40);
                local_34n = (float)(local_4i->f08 - D_00E1E7A8[local_84c].f00) * *(float *)((char *)D_00E1D1C0[local_84c] + 36);
                local_90c = (float)(local_4i->f09 - D_00E1E7A8[local_84c].f02) * *(float *)((char *)D_00E1D1C0[local_84c] + 40);
                local_40n = (float)local_50p->f00 * 0.00024414062f;
                local_3Ca = (float)local_50p->f02 * 0.00024414062f;
                local_38m = (float)local_50p->f04 * 0.00024414062f;
                local_60o = (float)local_6Ce->f00 * 0.00024414062f;
                local_5Cb = (float)local_6Ce->f02 * 0.00024414062f;
                local_58o = (float)local_6Ce->f04 * 0.00024414062f;
                local_7Cd = (float)local_88c->f00 * 0.00024414062f;
                local_78p = (float)local_88c->f02 * 0.00024414062f;
                local_74a = (float)local_88c->f04 * 0.00024414062f;
                func_0068C235((int)D_00E276DC + 248, (int)&local_40n, (int)&local_C8p, (int)&local_20, (int)&local_E4b);
                func_0068C235((int)D_00E276DC + 248, (int)&local_60o, (int)&local_B8n, (int)&local_1Co, (int)&local_CCd);
                func_0068C235((int)D_00E276DC + 248, (int)&local_7Cd, (int)&local_A8o, (int)&local_18l, (int)&local_D8o);
                local_E8b = 1.0f / D_00E2A520[local_4i->f00].f0C;
                local_ECe = (S_0075583C_mEC *)*(int *)((char *)D_00E1D1C0[local_84c] + 112);
                local_ECe->f00 = D_00E2A520[local_4i->f00].f00 * local_E8b;
                local_ECe->f04 = D_00E2A520[local_4i->f00].f04 * local_E8b;
                local_ECe->f08 = D_00E2A520[local_4i->f00].f08 * local_E8b;
                local_ECe->f0C = *(int *)&local_E8b;
                local_ECe->f10 = local_E4b;
                local_ECe->f18 = *(int *)&local_24o;
                local_ECe->f1C = *(int *)&local_64b;
                local_F0b = 1.0f / D_00E2A520[local_4i->f01].f0C;
                local_F4a = (S_0075583C_mF4 *)(*(int *)((char *)D_00E1D1C0[local_84c] + 112) + 32);
                local_F4a->f00 = D_00E2A520[local_4i->f01].f00 * local_F0b;
                local_F4a->f04 = D_00E2A520[local_4i->f01].f04 * local_F0b;
                local_F4a->f08 = D_00E2A520[local_4i->f01].f08 * local_F0b;
                local_F4a->f0C = *(int *)&local_F0b;
                local_F4a->f10 = local_CCd;
                local_F4a->f18 = *(int *)&local_30o;
                local_F4a->f1C = *(int *)&local_80a;
                local_F8a = 1.0f / D_00E2A520[local_4i->f02].f0C;
                local_FCd = (S_0075583C_mFC *)(*(int *)((char *)D_00E1D1C0[local_84c] + 112) + 64);
                local_FCd->f00 = D_00E2A520[local_4i->f02].f00 * local_F8a;
                local_FCd->f04 = D_00E2A520[local_4i->f02].f04 * local_F8a;
                local_FCd->f08 = D_00E2A520[local_4i->f02].f08 * local_F8a;
                local_FCd->f0C = *(int *)&local_F8a;
                local_FCd->f10 = local_D8o;
                local_FCd->f18 = *(int *)&local_34n;
                local_FCd->f1C = *(int *)&local_90c;
            }
        }
        arg3 += 40;
L_007569B3:
        local_4i++;
    } while ((int)local_4i != arg1);
}

/* @draft 0x00756A0F ff7 func_00756A0F */
int func_00756A0F(S_00756FCD_m4 *arg0, S_00756A0F_C *arg1, int *arg2)
{
    float local_40j;
    float local_3Cn;
    float local_38g;
    float local_34i;
    float local_30f;
    float local_2Cj;
    float local_28;
    float local_24e;
    float local_20b;
    float local_1Cf;
    float local_18p;
    float local_14a;
    float local_10n;
    float local_Cj;
    float local_8h;
    float local_4i;

    local_18p = (float)arg1->f00;
    local_14a = (float)arg1->f02;
    local_10n = (float)arg1->f04;
    local_8h = 0.0f;
    local_3Cn = local_8h;
    local_40j = D_00E29920[arg0->f01].f00 - D_00E29920[arg0->f00].f00;
    local_38g = D_00E29920[arg0->f01].f08 - D_00E29920[arg0->f00].f08;
    local_4i = local_10n - D_00E29920[arg0->f00].f08;
    local_Cj = local_18p - D_00E29920[arg0->f00].f00;
    local_20b = local_38g * local_Cj - local_40j * local_4i;
    if (((int (*)(int))func_00755240)(*(int *)&local_20b) > 0) {
        goto L_00756E02;
    }
    local_40j = D_00E29920[arg0->f02].f00 - D_00E29920[arg0->f01].f00;
    local_38g = D_00E29920[arg0->f02].f08 - D_00E29920[arg0->f01].f08;
    local_4i = local_10n - D_00E29920[arg0->f01].f08;
    local_Cj = local_18p - D_00E29920[arg0->f01].f00;
    local_20b = local_38g * local_Cj - local_40j * local_4i;
    if (((int (*)(int))func_00755240)(*(int *)&local_20b) > 0) {
        goto L_00756E02;
    }
    local_40j = D_00E29920[arg0->f00].f00 - D_00E29920[arg0->f02].f00;
    local_38g = D_00E29920[arg0->f00].f08 - D_00E29920[arg0->f02].f08;
    local_4i = local_10n - D_00E29920[arg0->f02].f08;
    local_Cj = local_18p - D_00E29920[arg0->f02].f00;
    local_20b = local_38g * local_Cj - local_40j * local_4i;
    if (((int (*)(int))func_00755240)(*(int *)&local_20b) > 0) {
        goto L_00756E02;
    }
    local_40j = D_00E29920[arg0->f01].f00 - D_00E29920[arg0->f00].f00;
    local_3Cn = D_00E29920[arg0->f01].f04 - D_00E29920[arg0->f00].f04;
    local_Cj = D_00E29920[arg0->f02].f00 - D_00E29920[arg0->f00].f00;
    local_8h = D_00E29920[arg0->f02].f04 - D_00E29920[arg0->f00].f04;
    local_38g = D_00E29920[arg0->f01].f08 - D_00E29920[arg0->f00].f08;
    local_4i = D_00E29920[arg0->f02].f08 - D_00E29920[arg0->f00].f08;
    func_00756E14((S_00756E14_8 *)(int)&local_40j, (S_00756E14_C *)(int)&local_Cj, (S_00756E14_10 *)(int)&local_24e);
    local_20b *= 0.00390625f;
    if (!((int (*)(int))func_00755240)(*(int *)&local_20b)) {
        goto L_00756DAC;
    }
    local_28 = local_20b * D_00E29920[arg0->f00].f04;
    local_24e *= 0.00390625f;
    local_2Cj = D_00E29920[arg0->f00].f00 - local_18p;
    local_2Cj *= local_24e;
    local_1Cf *= 0.00390625f;
    local_30f = D_00E29920[arg0->f00].f08 - local_10n;
    local_30f *= local_1Cf;
    local_28 = local_2Cj + local_30f + local_28;
    local_34i = local_28 / local_20b;
    goto L_00756DEA;
L_00756DAC:
    local_28 = D_00E29920[arg0->f00].f04 + D_00E29920[arg0->f01].f04 + D_00E29920[arg0->f02].f04;
    local_34i = local_28 * 0.33333334f;
L_00756DEA:
    *arg2 = ((int (*)(int))func_00755240)(*(int *)&local_34i);
    return 1;
L_00756E02:
    return 0;
}

/* @draft 0x00756E14 ff7 func_00756E14 */
void func_00756E14(S_00756E14_8 *arg0, S_00756E14_C *arg1, S_00756E14_10 *arg2)
{
    arg2->f00 = arg0->f04 * arg1->f08 - arg0->f08 * arg1->f04;
    arg2->f04 = arg0->f08 * arg1->f00 - arg0->f00 * arg1->f08;
    arg2->f08 = arg0->f00 * arg1->f04 - arg0->f04 * arg1->f00;
}

/* @draft 0x00756E74 ff7 func_00756E74 */
float func_00756E74(S_00756E74_8 *arg0, S_00756E74_C *arg1, S_00756E74_10 *arg2)
{
    float local_4i;

    local_4i = arg0->f00 * arg1->f04 + arg1->f00 * arg2->f04 + arg2->f00 * arg0->f04 - arg0->f00 * arg2->f04 - arg1->f00 * arg0->f04 - arg2->f00 * arg1->f04;
    return local_4i;
}

/* @draft 0x00756ECB ff7 func_00756ECB */
void func_00756ECB(int *arg0, int *arg1, int *arg2, int *arg3, int *arg4, int *arg5)
{
    int local_14i;
    float local_10d;
    float local_Cf;
    float local_8f;
    int local_4i;

    *(int *)&local_10d = *arg0;
    *(int *)&local_Cf = *arg1;
    *(int *)&local_8f = *arg2;
    local_14i = local_10d < local_Cf;
    local_4i = *(float *)((char *)&local_10d + local_14i * 4) < local_8f ? 2 : local_14i;
    if (local_4i) {
        *arg5 = local_4i;
        if (local_4i == 1) {
            local_14i = 2;
        } else {
            local_14i = 1;
        }
        if (local_10d < *(float *)((char *)&local_10d + local_14i * 4)) {
            *arg3 = 0;
            *arg4 = local_14i;
        } else {
            *arg3 = local_14i;
            *arg4 = 0;
        }
    } else {
        *arg5 = 0;
        if (local_Cf < local_8f) {
            *arg3 = 1;
            *arg4 = 2;
        } else {
            *arg3 = 2;
            *arg4 = 1;
        }
    }
}

/* @draft 0x00756FCD ff7 func_00756FCD */
void func_00756FCD(S_00756FCD_m4 *arg0, int arg1, u8 arg2)
{
    int local_Cb;
    int local_8;
    S_00756FCD_m4 *local_4i;

    local_4i = arg0;
    while ((int)local_4i != arg1) {
        local_8 = (local_4i->f04 + local_4i->f06 + local_4i->f08) / 3;
        local_Cb = (local_4i->f05 + local_4i->f07 + local_4i->f09) / 3;
        if (local_8 < local_4i->f04) {
            local_4i->f04 -= arg2;
        } else {
            local_4i->f04 += arg2;
        }
        if (local_8 < local_4i->f06) {
            local_4i->f06 -= arg2;
        } else {
            local_4i->f06 += arg2;
        }
        if (local_8 < local_4i->f08) {
            local_4i->f08 -= arg2;
        } else {
            local_4i->f08 += arg2;
        }
        if (local_Cb < local_4i->f05) {
            local_4i->f05 -= arg2;
        } else {
            local_4i->f05 += arg2;
        }
        if (local_Cb < local_4i->f07) {
            local_4i->f07 -= arg2;
        } else {
            local_4i->f07 += arg2;
        }
        if (local_Cb < local_4i->f09) {
            local_4i->f09 -= arg2;
        } else {
            local_4i->f09 += arg2;
        }
        local_4i++;
    }
}
