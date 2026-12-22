#include "game.h"

/* @draft 0x005B4CF0 ff7 func_005B4CF0 */
void func_005B4CF0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD2410) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008F3720;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/SLOU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD2410, local_18e);
    }
}

/* @draft 0x005B4D80 ff7 func_005B4D80 */
void func_005B4D80(int arg0, int arg1)
{
    func_005B4CF0();
    func_005B4E84(arg0, arg1);
}

/* @draft 0x005B4D9A ff7 func_005B4D9A */
void func_005B4D9A(int arg0, S_005B4D9A_C *arg1, S_005B4D9A_10 *arg2)
{
    S_005B4D9A_m10 *local_10i;
    float local_Cd;
    S_005B4D9A_m8 *local_8e;
    float local_4i;

    local_4i = (float)D_00BD2414 / 30.0f;
    local_Cd = (float)D_00BD2418 / 15.0f;
    local_10i = (S_005B4D9A_m10 *)((int)D_008F2600 + arg0 * 8);
    local_8e = (S_005B4D9A_m8 *)((int)D_008F2E90 + arg0 * 8);
    arg2->f00 = ((float)local_10i->f00 - arg1->f00) * local_4i + arg1->f00 + ((float)local_8e->f00 - arg2->f00) * local_Cd;
    arg2->f04 = ((float)local_10i->f02 - arg1->f04) * local_4i + arg1->f04 + ((float)local_8e->f02 - arg2->f04) * local_Cd;
    arg2->f08 = ((float)local_10i->f04 - arg1->f08) * local_4i + arg1->f08 + ((float)local_8e->f04 - arg2->f08) * local_Cd;
}

/* @draft 0x005B4E84 ff7 func_005B4E84 */
void func_005B4E84(int arg0, int arg1)
{
    P_00824EA0 *local_5Cm;
    int unused_58c;
    int local_54h[8];
    int local_34f;
    int local_30g;
    int unused_2Cc[3];
    S_005B4E84_m20 *local_20e;
    int unused_1Cp;
    s16 local_18p[2];
    s16 local_14a;
    int unused_10j;
    int local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    D_00BD2414 = 0;
    D_00BD2418 = 0;
    local_5Cm = func_00688905(0, D_00BD2410);
    if (local_5Cm) {
        func_006735AA((int)func_005B4D9A, local_5Cm->f04);
    }
    D_00BD1B54 = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00BD2408);
    local_20e = (S_005B4E84_m20 *)(func_005BEBC0((int)func_005B5042) * 32 + (int)&D_00BECDC8[0].f00);
    func_0066298C((P_009E5084 *)&D_00BD2408, (P_00A21A58 *)(int)&local_34f, (int *)(int)&local_Cj);
    if (local_34f < 0) {
        local_8h[0] = 0x7d0;
    } else {
        local_8h[0] = 0xf830;
    }
    if (local_30g < 0) {
        local_8h[1] = 1000;
    } else {
        local_8h[1] = 0xfc18;
    }
    local_8h[0] -= D_00BEE1F2;
    local_8h[1] -= D_00BEE1F6;
    local_4i = -D_00BEE1FA;
    func_00663251((int)D_00BEE1E0, (S_00663133_8 *)(int)local_54h);
    func_006617FF((S_005D2B8F_C *)(int)local_54h, (P_009E5084 *)(int)local_8h, (P_00BADF18 *)((int)local_20e + 4));
    local_20e->f0C = (D_00BD2408 - local_20e->f04) / 30;
    local_18p[0] = local_20e->f0C;
    local_20e->f0E = (D_00BD240A - 1000 - local_20e->f06) / 30;
    local_18p[1] = local_20e->f0E;
    local_20e->f10 = (D_00BD240C - local_20e->f08) / 30;
    local_14a = local_20e->f10;
    func_005D2B8F((P_00A76A1C *)(int)local_18p, (S_005D2B8F_C *)D_00BD23E8);
    func_005BFF63(32, func_005C00A2(arg0), 65);
}

/* @draft 0x005B5042 ff7 func_005B5042 */
void func_005B5042(void)
{
    int local_A0b;
    int local_9Ck;
    int local_98i;
    int unused_94o;
    int local_90f;
    int local_8Ci;
    int local_88g;
    int unused_84m;
    int local_80e;
    s16 local_7Ch[2];
    s16 local_78e[2];
    s16 local_74f[2];
    s16 local_70c[2];
    s16 local_6Cf;
    int unused_68m[3];
    int local_5Cg;
    int local_58a[4];
    int local_48a[2];
    int local_40c[2];
    int unused_38l;
    int local_34p;
    s16 local_30p[2];
    s16 local_2Cd;
    S_005B5042_m28 *local_28a;
    int local_24n;
    int local_20n;
    int local_1C;
    int local_18o;
    int unused_14h;
    s16 local_10l;
    s16 local_Cl;
    s16 local_8i;
    int unused_4m;

    local_28a = (S_005B5042_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_24n = local_28a->f02;
    if (local_24n < 30) {
        if (!D_00DB2454) {
            D_00BD2414 = local_24n + 1;
            local_28a->f04 += local_28a->f0C;
            local_28a->f06 += local_28a->f0E;
            local_28a->f08 += local_28a->f10;
        }
        local_80e = 0;
        local_5Cg = 0;
        local_18o = 0x1000;
        local_1C = local_18o;
        local_20n = local_1C;
    } else {
        local_24n -= 30;
        if (local_24n < 15) {
            local_80e = 0;
            local_5Cg = 0;
            local_18o = 0x1000;
            local_1C = local_18o;
            local_20n = local_1C;
        } else {
            local_24n -= 15;
            if (local_24n < 15) {
                if (!D_00DB2454) {
                    if (!local_24n) {
                        for (local_34p = 0; local_34p < 10; local_34p++) {
                            if (D_00BD1B54 & 1 << local_34p) {
                                func_005C00C8(local_34p);
                            }
                        }
                        D_00BD2424 = 0;
                        D_00BD2422 = D_00BD2424;
                        D_00BD2420 = D_00BD2422;
                    }
                    D_00BD2418 = local_24n + 1;
                    D_00BD2420 += 260;
                    D_00BD2422 += 135;
                }
                local_80e = (local_24n << 12) / 15;
                local_5Cg = 8;
                local_18o = local_24n * 0x3000 / 15 + 0x1000;
                local_1C = local_18o;
                local_20n = local_1C;
            } else {
                local_28a->f00 = 0xffff;
                return;
            }
        }
    }
    D_00BD23FA = local_28a->f04;
    D_00BD23FE = local_28a->f06;
    D_00BD2402 = local_28a->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00BD23E8, (S_00660E0B_8 *)(int)local_7Ch);
    local_24n = local_28a->f02;
    if (local_24n < 30) {
    } else {
        local_24n -= 30;
        if (local_24n < 15) {
            local_90f = ((local_24n << 12) + local_7Ch[0] * (15 - local_24n)) / 15;
            local_8Ci = local_78e[1] * (15 - local_24n) / 15;
            local_88g = local_70c[0] * (15 - local_24n) / 15;
            func_00663370((P_00A21A58 *)(int)&local_90f, (P_00A21A58 *)(int)&local_90f);
            local_7Ch[0] = local_90f;
            local_78e[1] = local_8Ci;
            local_70c[0] = local_88g;
            local_A0b = local_7Ch[1] * (15 - local_24n) / 15;
            local_9Ck = local_74f[0];
            local_98i = local_70c[1];
            func_00663370((P_00A21A58 *)(int)&local_A0b, (P_00A21A58 *)(int)&local_A0b);
            local_7Ch[1] = local_A0b;
            local_74f[0] = local_9Ck;
            local_70c[1] = local_98i;
            func_0066365F((P_00A97BB4 *)(int)&local_90f, (P_00A97BB4 *)(int)&local_A0b, (P_00A21A58 *)(int)&local_10l);
            func_00663370((P_00A21A58 *)(int)&local_10l, (P_00A21A58 *)(int)&local_10l);
            local_78e[0] = local_10l;
            local_74f[1] = local_Cl;
            local_6Cf = local_8i;
        } else {
            local_7Ch[0] = 0x1000;
            local_90f = local_7Ch[0];
            local_70c[0] = 0;
            local_88g = local_70c[0];
            local_78e[1] = local_88g;
            local_8Ci = local_78e[1];
            local_A0b = 0;
            local_9Ck = local_74f[0];
            local_98i = local_70c[1];
            func_00663370((P_00A21A58 *)(int)&local_A0b, (P_00A21A58 *)(int)&local_A0b);
            local_7Ch[1] = local_A0b;
            local_74f[0] = local_9Ck;
            local_70c[1] = local_98i;
            func_0066365F((P_00A97BB4 *)(int)&local_90f, (P_00A97BB4 *)(int)&local_A0b, (P_00A21A58 *)(int)&local_10l);
            func_00663370((P_00A21A58 *)(int)&local_10l, (P_00A21A58 *)(int)&local_10l);
            local_78e[0] = local_10l;
            local_74f[1] = local_Cl;
            local_6Cf = local_8i;
            func_00662598((P_009E5084 *)&D_00BD2420, (S_005D2B8F_C *)(int)local_58a);
            func_006619F6((S_00663133_8 *)(int)local_7Ch, (S_005D2B8F_C *)(int)local_58a);
        }
    }
    func_00662E50((S_005D2B8F_C *)(int)local_7Ch, (P_00A97BB4 *)(int)&local_20n);
    func_00663133((S_00663133_8 *)(int)local_7Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_7Ch);
    func_00662E1F(0, 0, 0);
    D_008F3774 = local_5Cg | 0x80;
    D_008F377A = local_80e;
    if (local_5Cg & 8) {
        D_008F3770 = func_00688905(1, D_00BD2410);
        D_008F3780 = func_00688905(3, D_00BD2410);
    } else {
        D_008F3770 = func_00688905(0, D_00BD2410);
        D_008F3780 = func_00688905(2, D_00BD2410);
    }
    if (D_008F3770) {
        func_006735AA((int)func_005B4D9A, D_008F3770->f04);
    }
    D_00BD1B50 = func_005D1B14((S_005D1B14_8 *)&D_008F3770, D_00BD27D8 + 112, 12, D_00BD1B50);
    local_30p[1] = 0;
    local_30p[0] = local_30p[1];
    local_2Cd = -(local_28a->f02 * 256);
    func_00662598((P_009E5084 *)(int)local_30p, (S_005D2B8F_C *)(int)local_58a);
    *(int *)((char *)local_40c + 2) = 0;
    *(int *)((char *)local_48a + 6) = *(int *)((char *)local_40c + 2);
    *(int *)((char *)local_48a + 2) = *(int *)((char *)local_48a + 6);
    func_00661945((S_005D2B8F_C *)(int)local_7Ch, (char *)(int)local_58a, (S_00660E0B_8 *)(int)local_58a);
    func_00663133((S_00663133_8 *)(int)local_58a);
    func_006631C7((S_00660E0B_8 *)(int)local_58a);
    func_00662E1F(0, 0, 0);
    D_008F3784 = local_5Cg | 0x80;
    D_008F378A = local_80e;
    D_00BD1B50 = func_005D1B14((S_005D1B14_8 *)&D_008F3780, D_00BD27D8 + 112, 12, D_00BD1B50);
    if (!D_00DB2454) {
        local_28a->f02++;
    }
}
