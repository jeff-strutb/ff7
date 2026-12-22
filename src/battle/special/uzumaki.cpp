#include "game.h"

/* @draft 0x0058AD20 ff7 func_0058AD20 */
void func_0058AD20(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BADF00) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008AA098;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/UZUMAKI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BADF00, local_18e);
    }
}

/* @draft 0x0058ADB0 ff7 func_0058ADB0 */
void func_0058ADB0(int arg0, int arg1)
{
    func_0058AD20();
    D_00BAC134 = (S_0044246C_m50 *)D_00D7FB00;
    func_0058ADD4(arg0, arg1);
}

/* @draft 0x0058ADD4 ff7 func_0058ADD4 */
void func_0058ADD4(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 90, (int)func_0058ADF0);
}

/* @draft 0x0058ADF0 ff7 func_0058ADF0 */
void func_0058ADF0(int arg0, s16 arg1)
{
    S_0058ADF0_m8 *local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00BAA380[local_4i].f00 = 0xffff;
    }
    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00BAC148[local_4i].f00 = 0xffff;
    }
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)&D_00BADEF8);
    D_00BADEFA = 0;
    D_00BAC144 = 0x1000;
    local_8a = (S_0058ADF0_m8 *)(func_005BEBC0((int)func_0058AECD) * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f04 = arg0;
    local_8a->f06 = arg1;
    func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00BADEF8), 78);
}

/* @draft 0x0058AECD ff7 func_0058AECD */
void func_0058AECD(void)
{
    S_0058AECD_m10 *local_10i;
    S_0058AECD_mC *local_Cd;
    S_0058AECD_m8 *local_8e;
    int local_4i;

    local_Cd = (S_0058AECD_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_Cd->f02 == 4) {
            D_00BAC130 = (s16 *)(func_005BEBC0((int)func_0058B1F5) * 32 + (int)&D_00BECDC8[0].f00);
            *D_00BAC130 = 0;
            D_00BAC140 = (s16 *)(func_005BEBC0((int)func_0058B559) * 32 + (int)&D_00BECDC8[0].f00);
            *D_00BAC140 = 0;
            D_00BAC13C = func_005BEBC0((int)func_0058BA2A) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)D_00BAC13C + 8) = *(Block8 *)&D_00BADEF8;
        }
        if (local_Cd->f02 == 34) {
            func_005C00C8(local_Cd->f04);
        }
        if (!local_Cd->f02) {
            func_005BFBD5(0x400, 4);
            D_00BF7578 = 0;
            D_00BF7579 = 0;
            D_00BF757A = 0;
        }
        local_4i = local_Cd->f02 - 4;
        if (local_4i >= 0) {
            if (local_4i < 30) {
                if (!(local_4i % 5)) {
                    local_10i = func_0058B185();
                    if (local_10i) {
                        local_10i->f04 = rand() % 1000 + 0x1388;
                        local_10i->f06 = 0;
                        local_10i->f08 = rand() & 0xfff;
                    }
                }
                if (!(local_4i % 1)) {
                    local_8e = func_0058B115();
                    if (local_8e) {
                        local_8e->f04 = rand() % 1000 + 0x1388;
                        local_8e->f06 = 0;
                        local_8e->f08 = rand() & 0xfff;
                        local_8e->f00 = 0;
                    }
                }
            } else {
                local_4i -= 30;
                if (local_4i < 15) {
                    D_00BAC144 = local_4i * -0x1000 / 15 + 0x1000;
                } else {
                    *D_00BAC130 = 0xffff;
                    *D_00BAC140 = 0xffff;
                }
            }
        }
        if (local_Cd->f02 == 49) {
            local_Cd->f00 = 0xffff;
        }
        local_Cd->f02++;
    }
}

/* @draft 0x0058B115 ff7 func_0058B115 */
S_0058AECD_m8 *func_0058B115(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        if (D_00BAA380[local_4i].f00 == -1) {
            D_00BAA380[local_4i].f00 = 0;
            D_00BAA380[local_4i].f02 = 0;
            D_00BAA380[local_4i].f0A = 0;
            return (S_0058AECD_m8 *)(local_4i * 76 + (int)&D_00BAA380[0].f00);
        }
    }
    return 0;
}

/* @draft 0x0058B185 ff7 func_0058B185 */
S_0058AECD_m10 *func_0058B185(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        if (D_00BAC148[local_4i].f00 == -1) {
            D_00BAC148[local_4i].f00 = 0;
            D_00BAC148[local_4i].f02 = 0;
            D_00BAC148[local_4i].f0A = 0;
            return (S_0058AECD_m10 *)(local_4i * 76 + (int)&D_00BAC148[0].f00);
        }
    }
    return 0;
}

/* @draft 0x0058B1F5 ff7 func_0058B1F5 */
void func_0058B1F5(void)
{
    int local_Cb;
    int local_8;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 0;
    for (local_8 = 0; local_8 < 100; local_8++) {
        if (D_00BAA380[local_8].f00 != -1) {
            func_0058B27B((S_0058B27B_8 *)(local_8 * 76 + (int)&D_00BAA380[0].f00));
            local_Cb++;
        }
    }
    if (*local_4i == 1 && !local_Cb) {
        *local_4i = 0xffff;
    }
}

/* @draft 0x0058B27B ff7 func_0058B27B */
void func_0058B27B(S_0058B27B_8 *arg0)
{
    P_009E5084 *local_18;
    S_005D2B8F_C *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    P_00BADF18 *local_4i;

    local_4i = (P_00BADF18 *)func_00660AC0(0);
    local_18 = (P_009E5084 *)((int)local_4i + 8);
    local_14g = (S_005D2B8F_C *)((int)local_18 + 8);
    D_008AA0E8 = func_00688945(2, D_00BADF00);
    if (!D_00DB2454) {
        for (local_Cg = 0; local_Cg < 3; local_Cg++) {
            arg0->f08 += 0x25000 / arg0->f04;
            arg0->f06 -= 0x3a98 / (arg0->f04 - 300);
            arg0->f04 -= (arg0->f06 >> 3 > -110 ? arg0->f06 >> 4 : -110) + 100;
            if (arg0->f04 < 400) {
                arg0->f04 = 400;
            }
            local_4i->f00 = arg0->f04;
            local_4i->f02 = arg0->f06;
            local_4i->f04 = 0;
            local_18->f00 = 0;
            local_18->f04 = 0;
            local_18->f02 = arg0->f08;
            func_00662598(local_18, local_14g);
            func_006617FF(local_14g, (P_009E5084 *)local_4i, local_4i);
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 12) = local_4i->f00 + D_00BADEF8;
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 14) = local_4i->f02;
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 16) = local_4i->f04 + D_00BADEFC;
            arg0->f0A = arg0->f0A + 1 & 7;
        }
    }
    local_8g = arg0->f02 < 5 ? arg0->f02 : 5;
    local_10e = arg0->f0A - local_8g & 7;
    for (local_Cg = 1; local_Cg < local_8g; local_Cg++) {
        func_005D2AB4((P_009E5084 *)((int)arg0 + local_10e * 8 + 12), 0x1000, 0);
        D_008AA0E2 = local_Cg * 128 / 5 * D_00BAC144 >> 12;
        D_008AA0E1 = D_008AA0E2;
        D_008AA0E0 = D_008AA0E1;
        D_00BAC134 = func_005D2532((S_005D2532_8 *)D_008AA0D8, D_00BD27D8 + 112, 12, D_00BAC134);
        local_10e = local_10e + 1 & 7;
    }
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 > 50) {
            arg0->f00 = 0xffff;
        }
    }
}

/* @draft 0x0058B559 ff7 func_0058B559 */
void func_0058B559(void)
{
    int local_Cb;
    int local_8;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 0;
    for (local_8 = 0; local_8 < 100; local_8++) {
        if (D_00BAC148[local_8].f00 != -1) {
            func_0058B5F9((S_0058B5F9_8 *)(local_8 * 76 + (int)&D_00BAC148[0].f00));
            local_Cb++;
        }
    }
    if (*local_4i == 1 && !local_Cb) {
        *local_4i = 0xffff;
    }
    if (!D_00DB2454) {
        D_00BADF04++;
    }
}

/* @draft 0x0058B5F9 ff7 func_0058B5F9 */
void func_0058B5F9(S_0058B5F9_8 *arg0)
{
    P_009E5084 *local_40j;
    S_005D2B8F_C *local_3Cn;
    P_00824EA0 *local_38g;
    int local_34i;
    int local_30f;
    int local_2Cj;
    int local_28;
    S_0058B5F9_m24 *local_24e;
    S_006672BF_14 *local_20b;
    int local_1Cf;
    int local_18p;
    P_00BADF18 *local_14a;
    S_006672BF_10 *local_10n;
    S_006672BF_C *local_Cj;
    P_00A2AB88 *local_8h;
    int local_4i;

    local_18p = 0x3a000000;
    local_14a = (P_00BADF18 *)func_00660AC0(0);
    local_40j = (P_009E5084 *)((int)local_14a + 8);
    local_8h = (P_00A2AB88 *)((int)local_40j + 8);
    local_Cj = (S_006672BF_C *)((int)local_8h + 8);
    local_10n = (S_006672BF_10 *)((int)local_Cj + 8);
    local_20b = (S_006672BF_14 *)((int)local_10n + 8);
    local_3Cn = (S_005D2B8F_C *)((int)local_20b + 8);
    if (!D_00DB2454) {
        for (local_30f = 0; local_30f < 3; local_30f++) {
            arg0->f08 += 0x25000 / arg0->f04;
            arg0->f06 -= 0x3a98 / (arg0->f04 - 300);
            arg0->f04 -= (arg0->f06 >> 3 > -110 ? arg0->f06 >> 4 : -110) + 100;
            if (arg0->f04 < 400) {
                arg0->f04 = 400;
            }
            local_14a->f00 = arg0->f04;
            local_14a->f02 = arg0->f06;
            local_14a->f04 = 0;
            local_40j->f00 = 0;
            local_40j->f04 = 0;
            local_40j->f02 = arg0->f08;
            func_00662598(local_40j, local_3Cn);
            func_006617FF(local_3Cn, (P_009E5084 *)local_14a, local_14a);
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 12) = local_14a->f00 + D_00BADEF8;
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 14) = local_14a->f02;
            *(s16 *)((char *)arg0 + arg0->f0A * 8 + 16) = local_14a->f04 + D_00BADEFC;
            arg0->f0A = arg0->f0A + 1 & 7;
        }
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_28 = arg0->f02 < 8 ? arg0->f02 : 8;
    local_34i = arg0->f0A - local_28 & 7;
    for (local_30f = 1; local_30f < local_28; local_30f++) {
        local_24e = (S_0058B5F9_m24 *)D_00BAC134;
        local_Cj->f00 = *(s16 *)((char *)arg0 + local_34i * 8 + 12);
        local_8h->f00 = local_Cj->f00;
        local_8h->f02 = *(s16 *)((char *)arg0 + local_34i * 8 + 14) - 25;
        local_Cj->f02 = *(s16 *)((char *)arg0 + local_34i * 8 + 14) + 25;
        local_Cj->f04 = *(s16 *)((char *)arg0 + local_34i * 8 + 16);
        local_8h->f04 = local_Cj->f04;
        local_2Cj = local_34i + 1 & 7;
        local_20b->f00 = *(s16 *)((char *)arg0 + local_2Cj * 8 + 12);
        local_10n->f00 = local_20b->f00;
        local_10n->f02 = *(s16 *)((char *)arg0 + local_2Cj * 8 + 14) - 25;
        local_20b->f02 = *(s16 *)((char *)arg0 + local_2Cj * 8 + 14) + 25;
        local_20b->f04 = *(s16 *)((char *)arg0 + local_2Cj * 8 + 16);
        local_10n->f04 = local_20b->f04;
        local_38g = func_0066767F(local_8h, local_Cj, local_10n, local_20b, (int)&local_4i, (int *)(int)&local_1Cf);
        if (!(local_1Cf & 0x60000)) {
            local_24e->f00 = 0x8000000;
            local_24e->f0C = local_18p;
            local_24e->f04 = local_18p;
            if (local_30f == local_28 - 1) {
                local_18p = 0x3a000000;
            } else {
                local_18p += D_00BAC144 * 16 >> 12 << 16 | (D_00BAC144 * 16 >> 12) * 256 | D_00BAC144 * 16 >> 12;
            }
            local_24e->f1C = local_18p;
            local_24e->f14 = local_18p;
            func_00669EEE((S_00669EEE_m64 *)local_24e);
        }
        local_34i = local_2Cj;
    }
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 > 50) {
            arg0->f00 = 0xffff;
        }
    }
}

/* @draft 0x0058BA2A ff7 func_0058BA2A */
void func_0058BA2A(void)
{
    S_00663133_8 *local_10i;
    S_0058BA2A_mC *local_Cd;
    int local_8e;
    P_00A97BB4 *local_4i;

    local_Cd = (S_0058BA2A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = (S_00663133_8 *)func_00660AC0(0);
    local_4i = (P_00A97BB4 *)((int)local_10i + 30);
    local_8e = local_Cd->f02;
    if (local_8e < 15) {
        D_008AA0FA = local_8e * 128 / 15;
        local_4i->f08 = local_8e * 0x1500 / 15;
        local_4i->f00 = local_4i->f08;
        local_4i->f04 = 0 * local_8e / 15 + 0x1500;
    } else {
        local_8e -= 15;
        if (local_8e < 0) {
            D_008AA0FA = 128;
            local_4i->f08 = 0x1500;
            local_4i->f00 = 0x1500;
            local_4i->f04 = 0x1500;
        } else {
            local_8e = local_8e;
            if (local_8e < 30) {
                D_008AA0FA = local_8e * -128 / 30 + 128;
                local_4i->f08 = (local_8e << 12) / 30 + 0x1500;
                local_4i->f00 = local_4i->f08;
                local_4i->f04 = (local_8e << 12) / 30 + 0x1500;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    func_00662598((P_009E5084 *)D_00BADF08, (S_005D2B8F_C *)local_10i);
    func_00662E50((S_005D2B8F_C *)local_10i, local_4i);
    local_10i->f12 = local_Cd->f08;
    local_10i->f16 = 0;
    local_10i->f1A = local_Cd->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_008AA0F0 = func_00688905(0, D_00BADF00);
    D_00BAC134 = func_005D1B14((S_005D1B14_8 *)&D_008AA0F0, D_00BD27D8 + 112, 12, D_00BAC134);
    D_008AA0F0 = func_00688905(1, D_00BADF00);
    D_00BAC134 = func_005D1B14((S_005D1B14_8 *)&D_008AA0F0, D_00BD27D8 + 112, 12, D_00BAC134);
    if (!D_00DB2454) {
        D_00BADF0A -= -128;
        local_Cd->f02++;
    }
}
