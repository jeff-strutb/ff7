#include "game.h"

/* @draft 0x0051A470 ff7 func_0051A470 */
void func_0051A470(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4BEF8) {
        local_E4o = 15;
        local_4i = (S_00428FFC_mC *)D_00890C00;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/DAIONPA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4BEF8, local_18e);
    }
}

/* @draft 0x0051A500 ff7 func_0051A500 */
void func_0051A500(int arg0, int arg1)
{
    func_0051A470();
    func_0051A51A(arg0, arg1);
}

/* @draft 0x0051A51A ff7 func_0051A51A */
void func_0051A51A(int arg0, int arg1)
{
    int local_4i;

    D_00B4BEF4 = arg0;
    local_4i = func_005BEBC0((int)func_0051A591) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_4i + 12));
    func_00430CA2(280, arg1, 0);
}

/* @draft 0x0051A591 ff7 func_0051A591 */
void func_0051A591(void)
{
    s16 local_50j[2];
    s16 local_4Cj;
    int local_48h;
    s16 local_44e[2];
    s16 local_40g;
    int local_3Cg[4];
    int local_2Ch[2];
    int local_24b[2];
    S_0051A591_m1C *local_1Cf;
    s16 local_18p;
    int unused_14k;
    s16 local_10n;
    s16 local_Cj;
    S_0051A591_m8 *local_8h;
    s16 local_4i;

    local_8h = (S_0051A591_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (local_8h->f02 < 20) {
        for (local_10n = 0; local_10n < 2; local_10n++) {
            local_1Cf = (S_0051A591_m1C *)(func_005BEBC0((int)func_0051AF67) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cf->f04 = local_8h->f04;
            local_1Cf->f06 = local_8h->f06;
            local_1Cf->f08 = local_8h->f08;
            local_1Cf->f0C = (local_8h->f0C - local_8h->f04) / 15;
            local_1Cf->f0E = (local_8h->f0E - local_8h->f06) / 15;
            local_1Cf->f10 = (local_8h->f10 - local_8h->f08) / 15;
            local_Cj = rand() % 0x1000;
            local_44e[0] = func_00661FBD(local_Cj) * 100 >> 12;
            local_44e[1] = func_00661FF8(local_Cj) * 100 >> 12;
            local_40g = 0;
            local_4Cj = 0;
            local_50j[0] = local_4Cj;
            local_1Cf->f16 = func_00662033(local_8h->f0C - local_8h->f04, local_8h->f10 - local_8h->f08);
            local_50j[1] = local_1Cf->f16;
            func_00662598((P_009E5084 *)(int)local_50j, (S_005D2B8F_C *)(int)local_3Cg);
            *(int *)((char *)local_2Ch + 2) = local_1Cf->f0C;
            *(int *)((char *)local_2Ch + 6) = local_1Cf->f0E;
            *(int *)((char *)local_24b + 2) = local_1Cf->f10;
            func_00663133((S_00663133_8 *)(int)local_3Cg);
            func_006631C7((S_00660E0B_8 *)(int)local_3Cg);
            func_00662A63((P_009E5084 *)(int)local_44e, (S_00662A63_C *)((int)local_1Cf + 12), (int *)(int)&local_48h);
            local_1Cf->f14 = rand() % 7;
        }
    }
    if (local_8h->f02 == 30) {
        local_1Cf = (S_0051A591_m1C *)(func_005BEBC0((int)func_0051AE01) * 32 + (int)&D_00BECDC8[0].f00);
        func_005BFBD5(0x1000, 10);
        D_00BF7578 = 0;
        D_00BF7579 = 0;
        D_00BF757A = 32;
        func_00430CA2(246, -1, 64);
    }
    if (local_8h->f02 == 54) {
        for (local_10n = 0; local_10n < 10; local_10n++) {
            if (D_00B4BEF4 & 1 << local_10n) {
                local_1Cf = (S_0051A591_m1C *)(func_005BEBC0((int)func_0051AC87) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_10n, D_00BD2828[local_10n].f2B, (P_00BADF18 *)((int)local_1Cf + 4));
            }
        }
        func_00430CA2(393, -1, 64);
    }
    if (local_8h->f02 > 56 && local_8h->f02 < 64) {
        for (local_10n = 0; local_10n < 10; local_10n++) {
            if (D_00B4BEF4 & 1 << local_10n) {
                for (local_18p = 0; local_18p < 2; local_18p++) {
                    local_1Cf = (S_0051A591_m1C *)(func_005BEBC0((int)func_0051AB38) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_10n, D_00BD2828[local_10n].f2B, (P_00BADF18 *)((int)local_1Cf + 4));
                    local_1Cf->f04 += rand() % 0x4b0 - 600;
                    local_1Cf->f06 += rand() % 0x4b0 - 600;
                    local_1Cf->f08 += rand() % 0x4b0 - 600;
                    local_1Cf->f14 = rand() % 6;
                    local_1Cf->f18 = rand() % 3 * 0x800 + 0x1000;
                    local_4i = rand() % 0x1000;
                    local_44e[0] = func_00661FBD(local_4i) * 60 >> 12;
                    local_44e[1] = func_00661FF8(local_4i) * 60 >> 12;
                    local_40g = 0;
                    local_4Cj = 0;
                    local_50j[0] = local_4Cj;
                    local_50j[1] = rand() % 0x1000;
                    func_00662598((P_009E5084 *)(int)local_50j, (S_005D2B8F_C *)(int)local_3Cg);
                    *(int *)((char *)local_24b + 2) = 0;
                    *(int *)((char *)local_2Ch + 6) = *(int *)((char *)local_24b + 2);
                    *(int *)((char *)local_2Ch + 2) = *(int *)((char *)local_2Ch + 6);
                    func_00663133((S_00663133_8 *)(int)local_3Cg);
                    func_006631C7((S_00660E0B_8 *)(int)local_3Cg);
                    func_00662A63((P_009E5084 *)(int)local_44e, (S_00662A63_C *)((int)local_1Cf + 12), (int *)(int)&local_48h);
                }
            }
        }
    }
    if (local_8h->f02 == 60) {
        for (local_10n = 0; local_10n < 10; local_10n++) {
            if (D_00B4BEF4 & 1 << local_10n) {
                func_005C00C8(local_10n);
            }
        }
    }
    local_8h->f02++;
    if (local_8h->f02 == 70) {
        func_005BFBD5(0, 10);
        local_8h->f00 = 0xffff;
    }
}

/* @draft 0x0051AB38 ff7 func_0051AB38 */
void func_0051AB38(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    S_0051AB38_m4 *local_4i;

    local_4i = (S_0051AB38_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ck = 9;
    local_18f = 10;
    local_14d = 11;
    local_10c = 12;
    local_Ch = 13;
    local_8g = 14;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_00890D3C = local_4i->f02;
    D_00890D30 = func_00688985(*(int *)((char *)&local_1Ck + local_4i->f14 * 4), D_00B4BEF8);
    D_00890D34 = func_00688945(*(int *)((char *)&local_1Ck + local_4i->f14 * 4), D_00B4BEF8);
    D_00B4BEF0 = func_005D1F6B((S_005D1F6B_8 *)&D_00890D30, D_00BD27D8 + 112, 12, D_00B4BEF0);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_00890D30) {
            local_4i->f02++;
            if (local_4i->f02 >= D_00890D30->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0051AC87 ff7 func_0051AC87 */
void func_0051AC87(void)
{
    int local_5Cm;
    int local_58[9];
    s16 local_34f;
    s16 local_30g[2];
    s16 local_2Ch;
    s16 local_28b;
    s16 local_24p[8];
    s16 local_14a;
    int unused_10i;
    S_0051AC87_mC *local_Ck;
    int unused_8l[2];

    local_Ck = (S_0051AC87_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890D40 = func_00688905(0, D_00B4BEF8);
    for (local_14a = 0; local_14a < 3; local_14a++) {
        *(s16 *)((char *)&local_28b + local_14a * 2) = 0;
        local_30g[local_14a + 1] = 0;
        *(s16 *)((char *)&local_34f + local_14a * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_Ck + 4), (P_00A21A58 *)(int)(char *)((char *)local_24p + 2), (int *)(int)&local_5Cm);
    local_24p[0] = local_Ck->f02 * 600 + 0x800;
    local_2Ch = local_24p[0];
    local_34f = local_2Ch;
    func_00662598((P_009E5084 *)D_00890D50, (S_005D2B8F_C *)(int)local_58);
    func_006619F6((S_00663133_8 *)(int)&local_34f, (S_005D2B8F_C *)(int)local_58);
    func_00663133((S_00663133_8 *)(int)&local_34f);
    func_006631C7((S_00660E0B_8 *)(int)&local_34f);
    func_00662E1F(0, 0, 0);
    D_00890D4A = local_Ck->f02 * 256;
    D_00B4BEF0 = func_005D1B14((S_005D1B14_8 *)&D_00890D40, D_00BD27D8 + 112, 12, D_00B4BEF0);
    if (D_00DB2454) {
    } else {
        local_Ck->f02++;
        if (local_Ck->f02 == 15) {
            local_Ck->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051AE01 ff7 func_0051AE01 */
void func_0051AE01(void)
{
    s16 local_58j[2];
    s16 local_54h;
    int local_50f[4];
    int local_40e[2];
    int local_38b[2];
    int unused_30k;
    S_0051AE01_m2C *local_2Cb;
    int unused_28f[10];

    local_2Cb = (S_0051AE01_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890D68 = func_00688905(1, D_00B4BEF8);
    D_00890D5C = local_2Cb->f02 * 300 + 0x2000;
    local_58j[0] = 0x420;
    local_58j[1] = local_2Cb->f02 * 32;
    local_54h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_58j, (S_00663133_8 *)(int)local_50f);
    func_00662E50((S_005D2B8F_C *)(int)local_50f, (P_00A97BB4 *)D_00890D58);
    *(int *)((char *)local_40e + 2) = 0;
    *(int *)((char *)local_40e + 6) = -400;
    *(int *)((char *)local_38b + 2) = 0x1f40;
    func_00663133((S_00663133_8 *)(int)local_50f);
    func_006631C7((S_00660E0B_8 *)(int)local_50f);
    func_00662E1F(0, 0, 0);
    D_00890D72 = 0x1000 - D_00B4BEFC * 256;
    D_00B4BEF0 = func_005D1B14((S_005D1B14_8 *)&D_00890D68, D_00BD27D8 + 112, 12, D_00B4BEF0);
    if (D_00DB2454) {
    } else {
        if (local_2Cb->f02 < 8) {
            D_00B4BEFC++;
        }
        if (local_2Cb->f02 > 22) {
            D_00B4BEFC--;
        }
        local_2Cb->f02++;
        if (local_2Cb->f02 == 30) {
            local_2Cb->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051AF67 ff7 func_0051AF67 */
void func_0051AF67(void)
{
    s16 local_74i[2];
    s16 local_70j;
    int local_6Cj[8];
    s16 local_4Ck;
    s16 local_48e[2];
    s16 local_44f;
    s16 local_40g;
    int unused_3Cc;
    s16 local_38d[8];
    int local_28b;
    int local_24c;
    int local_20p;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    s16 local_Ck;
    int local_8i;
    S_0051AF67_m4 *local_4i;

    local_4i = (S_0051AF67_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28b = 2;
    local_24c = 3;
    local_20p = 4;
    local_1Cc = 5;
    local_18a = 6;
    local_14n = 7;
    local_10o = 8;
    local_74i[1] = 0;
    local_74i[0] = 0;
    local_70j = local_4i->f02 * 256;
    for (local_Ck = 0; local_Ck < 3; local_Ck++) {
        *(s16 *)((char *)&local_44f + local_Ck * 6) = 0;
        *(s16 *)((char *)local_48e + local_Ck * 6 + 2) = 0;
        *(s16 *)((char *)local_48e + local_Ck * 6) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_38d + 2), (int *)(int)&local_8i);
    local_38d[0] = 0x1400;
    local_40g = local_38d[0];
    local_48e[0] = local_40g;
    func_00662598((P_009E5084 *)(int)local_74i, (S_005D2B8F_C *)(int)local_6Cj);
    func_006619F6((S_00663133_8 *)(int)local_48e, (S_005D2B8F_C *)(int)local_6Cj);
    func_00663133((S_00663133_8 *)(int)local_48e);
    func_006631C7((S_00660E0B_8 *)(int)local_48e);
    local_4Ck = local_4i->f02 < 12 ? 8 : 20 - local_4i->f02;
    D_00890D78 = func_00688985(*(int *)((char *)&local_28b + local_4i->f14 * 4), D_00B4BEF8);
    D_00890D7C = func_00688945(*(int *)((char *)&local_28b + local_4i->f14 * 4), D_00B4BEF8);
    D_00890D82 = local_4Ck * 16;
    D_00890D81 = D_00890D82;
    D_00890D80 = D_00890D81;
    D_00B4BEF0 = func_005D1F6B((S_005D1F6B_8 *)&D_00890D78, D_00BD27D8 + 112, 12, D_00B4BEF0);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}
