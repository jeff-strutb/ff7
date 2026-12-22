#include "game.h"

/* @draft 0x004B1770 ff7 func_004B1770 */
void func_004B1770(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE1AC8) {
        local_E4o = 26;
        local_4i = (S_00428FFC_mC *)D_007FED08;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT3/D_M", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE1AC8, local_18e);
    }
}

/* @draft 0x004B1800 ff7 func_004B1800 */
int func_004B1800(int arg0, int arg1)
{
    func_004B1770();
    D_00AE1ACC = 0;
    D_00AE1AC4 = 0;
    func_004B182E(arg0, arg1);
    return 0;
}

/* @draft 0x004B182E ff7 func_004B182E */
void func_004B182E(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_004B184A);
}

/* @draft 0x004B184A ff7 func_004B184A */
void func_004B184A(int arg0, int arg1)
{
    S_004B184A_m4 *local_4i;

    local_4i = (S_004B184A_m4 *)(func_005BEBC0((int)func_004B18F5) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f0C = D_00BD2828[arg0].f166;
    local_4i->f0E = D_00BD2828[arg0].f168;
    local_4i->f10 = D_00BD2828[arg0].f16A;
    local_4i->f1E = arg1;
    local_4i->f1C = arg0;
    local_4i->f1A = 300;
}

/* @draft 0x004B18F5 ff7 func_004B18F5 */
void func_004B18F5(void)
{
    S_004B18F5_m1C *local_1Ck;
    s16 local_18f;
    s16 local_14d;
    S_004B18F5_m10 *local_10c;
    s16 local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_10c = (S_004B18F5_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_10c->f02) {
            func_0073BEB3(105, 0);
            func_0073BEB3(577, 0);
            func_0073BEB3(31, 0);
            func_0073BEB3(8, 0);
        }
        if (local_10c->f02 == 10) {
            local_4i = func_00662033(local_10c->f0C - local_10c->f04, local_10c->f10 - local_10c->f08);
            local_1Ck = (S_004B18F5_m1C *)(func_005BEBC0((int)func_004B1E82) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f04 = local_10c->f04 - (func_00661FF8(local_4i) * 0x12c0 >> 12);
            local_1Ck->f08 = local_10c->f08 - (func_00661FBD(local_4i) * 0x12c0 >> 12);
            local_1Ck->f06 = 0xfb50;
            for (local_18f = 0; local_18f < 16; local_18f++) {
                D_00AE1A40[local_18f].f00 = local_1Ck->f04;
                D_00AE1A40[local_18f].f02 = local_1Ck->f06;
                D_00AE1A40[local_18f].f04 = local_1Ck->f08;
            }
            local_Ch = local_10c->f0C - local_1Ck->f04;
            local_8g = local_10c->f10 - local_1Ck->f08;
            local_14d = func_006631F6(local_Ch * local_Ch + local_8g * local_8g);
            local_1Ck->f1A = local_14d / 200;
            local_1Ck->f18 = 0;
            local_1Ck->f0C = func_00661FF8(local_4i) * 200 >> 12;
            local_1Ck->f10 = func_00661FBD(local_4i) * 200 >> 12;
            local_1Ck->f0E = 1000 / local_14d;
            local_10c->f1A = local_1Ck->f1A + 10;
        }
        if (local_10c->f02 == 34) {
            func_00736F40(40, func_005C0035((P_009E5084 *)((int)local_10c + 4)), 105, 0, 0, 0, 0, 0, 0);
        }
        if (local_10c->f02 == local_10c->f1A) {
            local_1Ck = (S_004B18F5_m1C *)(func_005BEBC0((int)func_004B2562) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f04 = local_10c->f0C;
            local_1Ck->f06 = local_10c->f0E;
            local_1Ck->f08 = local_10c->f10;
            local_1Ck->f18 = 0;
            for (local_18f = 0; local_18f < 32; local_18f++) {
                local_1Ck = (S_004B18F5_m1C *)(func_005BEBC0((int)func_004B26CD) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ck->f04 = local_10c->f0C;
                local_1Ck->f06 = local_10c->f0E;
                local_1Ck->f08 = local_10c->f10;
                local_1Ck->f16 = rand() % 2;
                local_1Ck->f1A = rand() % 4;
                local_1Ck->f18 = 0;
                local_1Ck->f14 = local_18f * 128;
            }
            D_00BF757A = 16;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            func_005BFBD5(0x1000, 10);
            func_00736F40(41, func_005C0035((P_009E5084 *)((int)local_10c + 12)), 577, 0, 0, 0, 0, 0, 0);
        }
        if (local_10c->f02 == local_10c->f1A + 20) {
            func_005C00C8(local_10c->f1C);
        }
        if (local_10c->f02 == local_10c->f1A + 40) {
            local_1Ck = (S_004B18F5_m1C *)(func_005BEBC0((int)func_004B2884) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_10c->f1E, D_00BD2828[local_10c->f1E].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
            local_1Ck->f16 = 0;
            func_00736F40(40, func_005C0035((P_009E5084 *)((int)local_10c + 4)), 31, 0, 0, 0, 0, 0, 0);
        }
        if (local_10c->f02 == local_10c->f1A + 60) {
            local_1Ck = (S_004B18F5_m1C *)(func_005BEBC0((int)func_004B2884) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_10c->f1E, D_00BD2828[local_10c->f1E].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
            local_1Ck->f16 = 1;
            func_00736F40(40, func_005C0035((P_009E5084 *)((int)local_10c + 4)), 8, 0, 0, 0, 0, 0, 0);
        }
        local_10c->f02++;
        if (local_10c->f02 == local_10c->f1A + 90) {
            func_005BFBD5(0, 10);
            local_10c->f00 = 0xffff;
            func_0073BF7B(105, 15);
            func_0073BF7B(577, 15);
            func_0073BF7B(31, 15);
            func_0073BF7B(8, 15);
        }
    }
}

/* @draft 0x004B1E82 ff7 func_004B1E82 */
void func_004B1E82(void)
{
    s16 local_7Cl[2];
    s16 local_78i;
    int local_74g[4];
    int local_64h[2];
    int local_5Ch[2];
    S_004B1E82_m54 *local_54f;
    s16 local_50f;
    s16 local_4Cf;
    s16 local_48d;
    s16 local_44a[2];
    s16 local_40c;
    S_004B1E82_m3C *local_3Cc;
    int local_38[8];
    s16 local_18a[2];
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_3Cc = (S_004B1E82_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_3Cc->f02 > 14) {
        for (local_4Cf = 0; local_4Cf < 14; local_4Cf++) {
            local_7Cl[0] = D_00AE1A40[D_00AE1ACC + local_4Cf + 1 & 0xf].f00;
            local_7Cl[1] = D_00AE1A40[D_00AE1ACC + local_4Cf + 1 & 0xf].f02;
            local_78i = D_00AE1A40[D_00AE1ACC + local_4Cf + 1 & 0xf].f04;
            local_18a[0] = D_00AE1A40[D_00AE1ACC + local_4Cf + 2 & 0xf].f00;
            local_18a[1] = D_00AE1A40[D_00AE1ACC + local_4Cf + 2 & 0xf].f02;
            local_14n = D_00AE1A40[D_00AE1ACC + local_4Cf + 2 & 0xf].f04;
            local_44a[0] = local_18a[0] - local_7Cl[0];
            local_44a[1] = local_18a[1] - local_7Cl[1];
            local_40c = local_14n - local_78i;
            func_005D2B8F((P_00A76A1C *)(int)local_44a, (S_005D2B8F_C *)(int)local_74g);
            local_8i = D_007FEF98[local_4Cf];
            local_Ck = local_8i;
            local_10o = local_Ck;
            func_00662E50((S_005D2B8F_C *)(int)local_74g, (P_00A97BB4 *)(int)&local_10o);
            *(int *)((char *)local_64h + 2) = local_7Cl[0];
            *(int *)((char *)local_64h + 6) = local_7Cl[1];
            *(int *)((char *)local_5Ch + 2) = local_78i;
            func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74g, (S_00660E0B_8 *)(int)local_38);
            func_00663133((S_00663133_8 *)(int)local_38);
            func_006631C7((S_00660E0B_8 *)(int)local_38);
            func_00662E1F(0, 0, 0);
            D_007FEF3A = 0x1000 - D_00AE1AC4 * 256;
            D_007FEF34 = (D_00AE1AC4 - 16 ? 8 : 0) | 0x80;
            if (!local_4Cf) {
                for (local_50f = 0; local_50f < 4; local_50f++) {
                    D_007FEF30 = func_00688905(D_007FEF78[local_50f], D_00AE1AC8);
                    D_00AE1AC0 = func_005D1B14((S_005D1B14_8 *)&D_007FEF30, D_00BD27D8 + 112, 12, D_00AE1AC0);
                }
                D_007FEF30 = func_00688905(D_007FEF88[local_3Cc->f02 % 3], D_00AE1AC8);
                D_00AE1AC0 = func_005D1B14((S_005D1B14_8 *)&D_007FEF30, D_00BD27D8 + 112, 12, D_00AE1AC0);
            } else {
                D_007FEF30 = func_00688905(D_007FEF40[local_4Cf], D_00AE1AC8);
                D_00AE1AC0 = func_005D1B14((S_005D1B14_8 *)&D_007FEF30, D_00BD27D8 + 112, 12, D_00AE1AC0);
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_3Cc->f02 < local_3Cc->f1A) {
            local_3Cc->f04 += local_3Cc->f0C;
            local_3Cc->f08 += local_3Cc->f10;
            local_3Cc->f06 += func_00661FF8(local_3Cc->f02 * 400) * 120 >> 12;
        } else {
            if (local_3Cc->f18 != 800) {
                local_3Cc->f18 += 80;
            }
            local_3Cc->f06 += (func_00661FF8(local_3Cc->f02 * 512) * 50 >> 12) - 100;
        }
        if (local_3Cc->f02 > local_3Cc->f1A + 5) {
            local_48d = rand() % 14 + 1;
            local_54f = (S_004B1E82_m54 *)(func_005BEBC0((int)func_004B2467) * 32 + (int)&D_00BECDC8[0].f00);
            local_54f->f04 = D_00AE1A40[D_00AE1ACC + local_48d & 0xf].f00;
            local_54f->f06 = D_00AE1A40[D_00AE1ACC + local_48d & 0xf].f02;
            local_54f->f08 = D_00AE1A40[D_00AE1ACC + local_48d & 0xf].f04;
            local_54f->f04 += rand() % 1000 - 500;
            local_54f->f06 += rand() % 1000 - 500;
            local_54f->f08 += rand() % 1000 - 500;
            local_54f->f16 = 2;
        }
        D_00AE1A40[D_00AE1ACC].f00 = local_3Cc->f04 + (func_00661FF8(local_3Cc->f02 * 256) * local_3Cc->f18 >> 12);
        D_00AE1A40[D_00AE1ACC].f04 = local_3Cc->f08 + (func_00661FBD(local_3Cc->f02 * 256) * local_3Cc->f18 >> 12);
        D_00AE1A40[D_00AE1ACC].f02 = local_3Cc->f06;
        D_00AE1ACC = D_00AE1ACC - 1 & 0xf;
        if (local_3Cc->f02 >= 24 && local_3Cc->f02 < 40) {
            D_00AE1AC4++;
        }
        if (local_3Cc->f02 > local_3Cc->f1A + 50) {
            D_00AE1AC4--;
            if (!D_00AE1AC4) {
                local_3Cc->f00 = 0xffff;
            }
        }
        local_3Cc->f02++;
    }
}

/* @draft 0x004B2467 ff7 func_004B2467 */
void func_004B2467(void)
{
    S_004B2467_m4 *local_4i;

    local_4i = (S_004B2467_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_007FEF1C = local_4i->f02;
    D_007FEF10 = func_00688985(D_007FEF20[local_4i->f16], D_00AE1AC8);
    D_007FEF14 = func_00428470(1, D_0099F688);
    D_00AE1AC0 = func_005D1F6B((S_005D1F6B_8 *)&D_007FEF10, D_00BD27D8 + 112, 12, D_00AE1AC0);
    if (!D_00DB2454) {
        if (local_4i->f16 == 2) {
            local_4i->f06 -= 100;
        }
        if (D_007FEF10) {
            local_4i->f02++;
            if (local_4i->f02 == D_007FEF10->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x004B2562 ff7 func_004B2562 */
void func_004B2562(void)
{
    int unused_74o[8];
    int local_54h[4];
    int local_44e[2];
    int local_3Cg[2];
    S_004B2562_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004B2562_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FEFB8 = func_00688905(20, D_00AE1AC8);
    func_0066239E((P_00B3F1F0 *)D_00AE1AD8, (S_00663133_8 *)(int)local_54h);
    local_8h = local_34e->f18 * 80;
    local_Ci = local_8h;
    local_10a = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_54h, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_44e + 2) = local_34e->f04;
    *(int *)((char *)local_44e + 6) = local_34e->f06;
    *(int *)((char *)local_3Cg + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54h, (S_00660E0B_8 *)(int)local_30c);
    func_00663133((S_00663133_8 *)(int)local_30c);
    func_006631C7((S_00660E0B_8 *)(int)local_30c);
    func_00662E1F(0, 0, 0);
    D_00AE1AC0 = func_005D1B14((S_005D1B14_8 *)&D_007FEFB8, D_00BD27D8 + 112, 12, D_00AE1AC0);
    if (D_00DB2454) {
    } else {
        local_34e->f1A++;
        if (local_34e->f02 < 16) {
            local_34e->f18 += 8;
        }
        if (local_34e->f02 > 44) {
            local_34e->f18 -= 8;
        }
        local_34e->f02++;
        if (local_34e->f02 == 60) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B26CD ff7 func_004B26CD */
void func_004B26CD(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_004B26CD_m4 *local_4i;

    local_4i = (S_004B26CD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb[0] = local_4i->f04 + (func_00661FF8(local_4i->f14) * local_4i->f18 * 8 >> 12);
    local_8 = local_4i->f08 + (func_00661FBD(local_4i->f14) * local_4i->f18 * 8 >> 12);
    local_Cb[1] = 0;
    func_005D2AB4((P_009E5084 *)(int)local_Cb, 0x3000, 0);
    D_007FEFD4 = local_4i->f1A % 4;
    D_007FEFC8 = func_00688985(D_007FEFD8[local_4i->f16], D_00AE1AC8);
    D_007FEFCC = func_00688945(D_007FEFD8[local_4i->f16], D_00AE1AC8);
    D_007FEFD2 = local_4i->f18;
    D_007FEFD1 = D_007FEFD2;
    D_007FEFD0 = D_007FEFD1;
    D_00AE1AC0 = func_005D1F6B((S_005D1F6B_8 *)&D_007FEFC8, D_00BD27D8 + 112, 12, D_00AE1AC0);
    if (D_00DB2454) {
    } else {
        local_4i->f1A++;
        if (local_4i->f02 < 16) {
            local_4i->f18 += 8;
        }
        if (local_4i->f02 > 44) {
            local_4i->f18 -= 8;
        }
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B2884 ff7 func_004B2884 */
void func_004B2884(void)
{
    S_004B2884_m10 *local_10i;
    s16 local_Cd;
    S_004B2884_m8 *local_8e;
    s16 local_4i;

    local_8e = (S_004B2884_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_Cd = 0; local_Cd < 2; local_Cd++) {
            local_4i = rand() % 0x1000;
            local_10i = (S_004B2884_m10 *)(func_005BEBC0((int)func_004B2467) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f04 = local_8e->f04 + (func_00661FF8(local_4i) * 400 >> 12);
            local_10i->f06 = local_8e->f06 + local_8e->f02 * 30 + rand() % 600 + (-800);
            local_10i->f08 = local_8e->f08 + (func_00661FBD(local_4i) * 400 >> 12);
            local_10i->f16 = local_8e->f16;
        }
        local_8e->f02++;
        if (local_8e->f02 == 30) {
            local_8e->f00 = 0xffff;
        }
    }
}
