#include "game.h"

/* @draft 0x00539A80 ff7 func_00539A80 */
void func_00539A80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B56768) {
        local_E4o = 20;
        local_4i = (S_00428FFC_mC *)D_00899338;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/GEKI2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B56768, local_18e);
        func_0073F54D(D_00899328);
    }
}

/* @draft 0x00539B21 ff7 func_00539B21 */
void func_00539B21(int arg0, int arg1)
{
    func_00539A80();
    func_00539B3B(arg0, arg1);
}

/* @draft 0x00539B3B ff7 func_00539B3B */
void func_00539B3B(int arg0, int arg1)
{
    int local_4i;

    D_00B56734 = arg0;
    local_4i = func_005BEBC0((int)func_00539BD8) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_4i + 12));
    func_0073F5C4(64, 0);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 16);
}

/* @draft 0x00539BD8 ff7 func_00539BD8 */
void func_00539BD8(void)
{
    int unused_50d[13];
    S_00539BD8_m1C *local_1Cl;
    s16 local_18g;
    int unused_14o;
    s16 local_10c;
    S_00539BD8_mC *local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_Ch = (S_00539BD8_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_Ch->f02 < 5 && !(local_Ch->f02 % 2)) {
            local_1Cl = (S_00539BD8_m1C *)(func_005BEBC0((int)func_0053A8F1) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cl->f04 = 0;
            local_1Cl->f06 = 0xfce0;
            local_1Cl->f08 = 0;
        }
        if (local_Ch->f02 == 5) {
            local_1Cl = (S_00539BD8_m1C *)(func_005BEBC0((int)func_0053A388) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cl->f04 = 0;
            local_1Cl->f06 = 0;
            local_1Cl->f08 = 0;
            local_1Cl = (S_00539BD8_m1C *)(func_005BEBC0((int)func_0053AA3D) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cl->f04 = 0;
            local_1Cl->f06 = 0;
            local_1Cl->f08 = 0;
        }
        if (local_Ch->f02 >= 5 && (local_Ch->f02 < 20 && !(local_Ch->f02 % 5))) {
            local_1Cl = (S_00539BD8_m1C *)(func_005BEBC0((int)func_0053A7AE) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cl->f04 = 0;
            local_1Cl->f06 = 0;
            local_1Cl->f08 = 0;
        }
        if (local_Ch->f02 >= 5 && local_Ch->f02 < 20) {
            local_8g = local_Ch->f02 * 360;
            local_1Cl = (S_00539BD8_m1C *)(func_005BEBC0((int)func_0053AB98) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = rand() % 0x1000;
            local_1Cl->f04 = func_00661FBD(local_4i) * local_8g >> 12;
            local_1Cl->f08 = func_00661FF8(local_4i) * local_8g >> 12;
            local_1Cl->f06 = 0;
            local_1Cl->f16 = rand() % 4;
            local_1Cl->f14 = rand() % 0x1000;
            local_1Cl = (S_00539BD8_m1C *)(func_005BED02((int)func_0053AD28) * 32 + (int)&D_00BEDA50[0].f00);
            for (local_10c = 0; local_10c < 2; local_10c++) {
                local_4i = rand() % 0x1000;
                local_1Cl->f04 = func_00661FBD(local_4i) * local_8g >> 12;
                local_1Cl->f08 = func_00661FF8(local_4i) * local_8g >> 12;
                local_1Cl->f06 = 0;
                local_1Cl->f16 = rand() % 6;
            }
            for (local_10c = 0; local_10c < 4; local_10c++) {
                local_1Cl = (S_00539BD8_m1C *)(func_005BEBC0((int)func_0053A60C) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i = rand() % 0x1000;
                local_1Cl->f04 = func_00661FBD(local_4i) * local_8g >> 12;
                local_1Cl->f08 = func_00661FF8(local_4i) * local_8g >> 12;
                local_1Cl->f06 = 0;
            }
            D_00BEC852 += 32 - local_Ch->f02 % 2 * 64;
        }
        if (local_Ch->f02 == 25) {
            for (local_10c = 0; local_10c < 10; local_10c++) {
                if (D_00B56734 & 1 << local_10c) {
                    local_1Cl = (S_00539BD8_m1C *)(func_005BEBC0((int)func_0053B0BD) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_10c, D_00BD2828[local_10c].f2B, (P_00BADF18 *)((int)local_1Cl + 4));
                    local_1Cl->f06 = 0;
                    for (local_18g = 0; local_18g < 8; local_18g++) {
                        local_1Cl = (S_00539BD8_m1C *)(func_005BED02((int)func_0053AE29) * 32 + (int)&D_00BEDA50[0].f00);
                        func_005D2D70(local_10c, D_00BD2828[local_10c].f2B, (P_00BADF18 *)((int)local_1Cl + 4));
                        func_005D2F8C(-200, 100, (P_00BADF18 *)((int)local_1Cl + 12));
                        local_1Cl->f16 = rand() % 6;
                    }
                }
            }
            func_00430CA2(250, -1, 64);
        }
        if (local_Ch->f02 > 25 && local_Ch->f02 < 33) {
            for (local_10c = 0; local_10c < 10; local_10c++) {
                if (D_00B56734 & 1 << local_10c) {
                    local_1Cl = (S_00539BD8_m1C *)(func_005BEBC0((int)func_0053A6DD) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_10c, D_00BD2828[local_10c].f2B, (P_00BADF18 *)((int)local_1Cl + 4));
                    local_1Cl->f04 += rand() % 0x4b0 - 600;
                    local_1Cl->f06 += -rand() % 500;
                    local_1Cl->f08 += rand() % 0x4b0 - 600;
                }
            }
        }
        if (local_Ch->f02 > 33 && local_Ch->f02 < 43) {
            for (local_10c = 0; local_10c < 10; local_10c++) {
                if (D_00B56734 & 1 << local_10c) {
                    local_1Cl = (S_00539BD8_m1C *)(func_005BEBC0((int)func_0053A60C) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_10c, D_00BD2828[local_10c].f2B, (P_00BADF18 *)((int)local_1Cl + 4));
                    local_1Cl->f04 += rand() % 0x4b0 - 600;
                    local_1Cl->f06 += rand() % 0x4b0 - 600;
                    local_1Cl->f08 += rand() % 0x4b0 - 600;
                }
            }
        }
        if (local_Ch->f02 == 35) {
            for (local_10c = 0; local_10c < 10; local_10c++) {
                if (D_00B56734 & 1 << local_10c) {
                    func_005C00C8(local_10c);
                }
            }
            func_005BFBD5(0, 16);
        }
        local_Ch->f02++;
        if (local_Ch->f02 == 55) {
            local_Ch->f00 = 0xffff;
            func_0073BF7B(371, 15);
            func_0073BF7B(124, 15);
            func_0073BF7B(250, 15);
        }
    }
}

/* @draft 0x0053A388 ff7 func_0053A388 */
void func_0053A388(void)
{
    s16 local_5Cm[2];
    s16 local_58;
    int local_54e[4];
    int local_44f[2];
    int local_3Ch[2];
    int local_34b;
    int local_30p;
    int local_2Cd;
    int local_28o;
    S_0053A388_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_0053A388_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008994C8 = func_00688985(18, D_00B56768);
    D_008994CC = func_00688945(18, D_00B56768);
    local_34b = 1;
    local_30p = 2;
    local_2Cd = 3;
    local_28o = 4;
    local_58 = 0;
    local_5Cm[0] = local_58;
    local_5Cm[1] = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_5Cm, (S_00663133_8 *)(int)local_54e);
    D_00B56760 = local_24l->f02 * 640;
    D_00B5675C = D_00B56760;
    D_00B56758 = D_00B5675C;
    func_00662E50((S_005D2B8F_C *)(int)local_54e, (P_00A97BB4 *)&D_00B56758);
    *(int *)((char *)local_44f + 2) = local_24l->f04;
    *(int *)((char *)local_44f + 6) = local_24l->f06;
    *(int *)((char *)local_3Ch + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54e, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_008994D8 = func_00688905(*(int *)((char *)&local_34b + (local_24l->f02 % 4) * 4), D_00B56768);
    D_008994DC = 40;
    D_008994E2 = 128 - local_24l->f02 * 8;
    D_00B56730 = func_005D1B14((S_005D1B14_8 *)&D_008994D8, D_00BD27D8 + 112, 12, D_00B56730);
    D_008994D8 = func_00688905(*(int *)((char *)&local_34b + ((local_24l->f02 + 1) % 4) * 4), D_00B56768);
    D_008994E2 = 64 - local_24l->f02 * 4;
    D_00B56730 = func_005D1B14((S_005D1B14_8 *)&D_008994D8, D_00BD27D8 + 112, 12, D_00B56730);
    func_005D2AB4((P_009E5084 *)((int)local_24l + 4), 0x2000, 0);
    D_008994D2 = 64 - local_24l->f02 * 4;
    D_008994D1 = D_008994D2;
    D_008994D0 = D_008994D1;
    D_00B56730 = func_005D1F6B((S_005D1F6B_8 *)&D_008994C8, D_00BD27D8 + 112, 12, D_00B56730);
    if (D_00DB2454) {
    } else {
        local_24l->f02++;
        if (local_24l->f02 == 15) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053A60C ff7 func_0053A60C */
void func_0053A60C(void)
{
    S_0053A60C_m4 *local_4i;

    local_4i = (S_0053A60C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008994E8 = func_00688985(15, D_00B56768);
    D_008994EC = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008994F4 = local_4i->f02;
    D_00B56730 = func_005D1F6B((S_005D1F6B_8 *)&D_008994E8, D_00BD27D8 + 112, 12, D_00B56730);
    if (!D_00DB2454 && D_008994E8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008994E8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053A6DD ff7 func_0053A6DD */
void func_0053A6DD(void)
{
    S_0053A6DD_m4 *local_4i;

    local_4i = (S_0053A6DD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008994F8 = func_00688985(19, D_00B56768);
    D_008994FC = func_00428470(3, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00899504 = local_4i->f02;
    D_00B56730 = func_005D1F6B((S_005D1F6B_8 *)&D_008994F8, D_00BD27D8 + 112, 12, D_00B56730);
    if (!D_00DB2454 && D_008994F8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008994F8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053A7AE ff7 func_0053A7AE */
void func_0053A7AE(void)
{
    int unused_5Cg;
    s16 local_58h[2];
    s16 local_54f;
    int local_50d[4];
    int local_40b[2];
    int local_38[2];
    int unused_30j;
    S_0053A7AE_m2C *local_2Co;
    int local_28m[10];

    local_2Co = (S_0053A7AE_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899518 = func_00688905(0, D_00B56768);
    local_54f = 0;
    local_58h[1] = local_54f;
    local_58h[0] = local_58h[1];
    func_00662598((P_009E5084 *)(int)local_58h, (S_005D2B8F_C *)(int)local_50d);
    D_00899510 = local_2Co->f02 * 0x600;
    D_00899508 = D_00899510;
    func_00662E50((S_005D2B8F_C *)(int)local_50d, (P_00A97BB4 *)&D_00899508);
    *(int *)((char *)local_40b + 2) = local_2Co->f04;
    *(int *)((char *)local_40b + 6) = local_2Co->f06;
    *(int *)((char *)local_38 + 2) = local_2Co->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_50d, (S_00660E0B_8 *)(int)local_28m);
    func_00663133((S_00663133_8 *)(int)local_28m);
    func_006631C7((S_00660E0B_8 *)(int)local_28m);
    D_00899522 = 128 - local_2Co->f02 * 8;
    D_00B56730 = func_005D1B14((S_005D1B14_8 *)&D_00899518, D_00BD27D8 + 112, 12, D_00B56730);
    if (D_00DB2454) {
    } else {
        local_2Co->f02++;
        if (local_2Co->f02 == 15) {
            local_2Co->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053A8F1 ff7 func_0053A8F1 */
void func_0053A8F1(void)
{
    int unused_5Cg;
    s16 local_58h[2];
    s16 local_54f;
    int local_50d[4];
    int local_40b[2];
    int local_38[2];
    int unused_30j;
    S_0053A8F1_m2C *local_2Co;
    int local_28m[10];

    local_2Co = (S_0053A8F1_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899538 = func_00688905(14, D_00B56768);
    local_54f = 0;
    local_58h[1] = local_54f;
    local_58h[0] = local_58h[1];
    func_00662598((P_009E5084 *)(int)local_58h, (S_005D2B8F_C *)(int)local_50d);
    D_00899530 = local_2Co->f02 * 0xc80;
    D_00899528 = D_00899530;
    func_00662E50((S_005D2B8F_C *)(int)local_50d, (P_00A97BB4 *)&D_00899528);
    *(int *)((char *)local_40b + 2) = local_2Co->f04;
    *(int *)((char *)local_40b + 6) = local_2Co->f06;
    *(int *)((char *)local_38 + 2) = local_2Co->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_50d, (S_00660E0B_8 *)(int)local_28m);
    func_00663133((S_00663133_8 *)(int)local_28m);
    func_006631C7((S_00660E0B_8 *)(int)local_28m);
    func_00662E1F(0, 0, 0);
    D_00899542 = local_2Co->f02 * 409;
    D_00B56730 = func_005D1B14((S_005D1B14_8 *)&D_00899538, D_00BD27D8 + 112, 12, D_00B56730);
    if (D_00DB2454) {
    } else {
        local_2Co->f02++;
        if (local_2Co->f02 == 10) {
            local_2Co->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053AA3D ff7 func_0053AA3D */
void func_0053AA3D(void)
{
    int unused_68c;
    int local_64[4];
    int local_54e[2];
    int local_4Ci[2];
    int unused_44n[2];
    int local_3Ce;
    int local_38;
    int local_34a;
    int local_30o;
    S_0053AA3D_m2C *local_2Co;
    int local_28m[10];

    local_2Co = (S_0053AA3D_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Ce = 5;
    local_38 = 6;
    local_34a = 7;
    local_30o = 8;
    func_00662598((P_009E5084 *)D_00B56770, (S_005D2B8F_C *)(int)local_64);
    D_00899550 = local_2Co->f02 * 512;
    D_00899548 = D_00899550;
    func_00662E50((S_005D2B8F_C *)(int)local_64, (P_00A97BB4 *)&D_00899548);
    *(int *)((char *)local_54e + 2) = local_2Co->f04;
    *(int *)((char *)local_54e + 6) = local_2Co->f06;
    *(int *)((char *)local_4Ci + 2) = local_2Co->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64, (S_00660E0B_8 *)(int)local_28m);
    func_00663133((S_00663133_8 *)(int)local_28m);
    func_006631C7((S_00660E0B_8 *)(int)local_28m);
    D_00899562 = 128 - local_2Co->f02 * 6;
    D_00899558 = func_00688905(*(int *)((char *)&local_3Ce + (local_2Co->f02 % 4) * 4), D_00B56768);
    D_00B56730 = func_005D1B14((S_005D1B14_8 *)&D_00899558, D_00BD27D8 + 112, 12, D_00B56730);
    if (D_00DB2454) {
    } else {
        local_2Co->f02++;
        if (local_2Co->f02 == 15) {
            local_2Co->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053AB98 ff7 func_0053AB98 */
void func_0053AB98(void)
{
    s16 local_5Cm[2];
    s16 local_58;
    int local_54e[4];
    int local_44f[2];
    int local_3Ch[2];
    int local_34b;
    int local_30p;
    int local_2Cd;
    int local_28o;
    S_0053AB98_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_0053AB98_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_34b = 9;
    local_30p = 10;
    local_2Cd = 11;
    local_28o = 12;
    local_5Cm[1] = 0;
    local_5Cm[0] = local_5Cm[1];
    local_58 = local_24l->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_5Cm, (S_00663133_8 *)(int)local_54e);
    D_00B56750 = 0x1000;
    D_00B5674C = D_00B56750;
    D_00B56748 = D_00B5674C;
    func_00662E50((S_005D2B8F_C *)(int)local_54e, (P_00A97BB4 *)&D_00B56748);
    *(int *)((char *)local_44f + 2) = local_24l->f04;
    *(int *)((char *)local_44f + 6) = local_24l->f06;
    *(int *)((char *)local_3Ch + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54e, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00899572 = 128 - local_24l->f02 * 8;
    D_00899568 = func_00688905(*(int *)((char *)&local_34b + local_24l->f16 * 4), D_00B56768);
    D_00B56730 = func_005D1B14((S_005D1B14_8 *)&D_00899568, D_00BD27D8 + 112, 12, D_00B56730);
    if (D_00DB2454) {
    } else {
        local_24l->f06 -= 100;
        local_24l->f14 += 256;
        local_24l->f02++;
        if (local_24l->f02 == 15) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053AD28 ff7 func_0053AD28 */
void func_0053AD28(void)
{
    S_0053AD28_m4 *local_4i;

    local_4i = (S_0053AD28_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00899578 = func_00688985(16, D_00B56768);
    D_0089957C = func_00688945(16, D_00B56768);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00899584 = local_4i->f16;
    D_00899582 = 128 - local_4i->f02 * 8;
    D_00899581 = D_00899582;
    D_00899580 = D_00899581;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00899578, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f06 -= 300;
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053AE29 ff7 func_0053AE29 */
void func_0053AE29(void)
{
    s16 local_58j[2];
    s16 local_54g;
    int local_50h[8];
    s16 local_30g;
    s16 local_2Cg;
    s16 local_28e[2];
    s16 local_24c;
    s16 local_20p;
    s16 local_1Cd[8];
    s16 local_Cj;
    int local_8h;
    S_0053AE29_m4 *local_4i;

    local_4i = (S_0053AE29_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00899588 = func_00688985(16, D_00B56768);
    D_0089958C = func_00688945(16, D_00B56768);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 7 ? 8 : 15 - local_4i->f02;
    local_58j[1] = 0;
    local_58j[0] = local_58j[1];
    local_54g = local_4i->f14;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = local_4i->f16 < 4 ? 0x1400 : 0x2000;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_00899594 = local_4i->f16;
    D_00899593 = local_30g - 8 ? 46 : 44;
    D_00899592 = local_30g * 16;
    D_00899591 = D_00899592;
    D_00899590 = D_00899591;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00899588, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (local_4i->f06 > 0) {
            local_4i->f06 = 0;
            local_4i->f0E *= -1;
        }
        local_4i->f0E += 20;
        local_4i->f14 += 512;
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053B0BD ff7 func_0053B0BD */
void func_0053B0BD(void)
{
    int unused_50d;
    s16 local_4Ck[2];
    s16 local_48f;
    int local_44d[4];
    int local_34c[2];
    int local_2Cd[2];
    S_0053B0BD_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0053B0BD_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899598 = func_00688905(13, D_00B56768);
    local_4Ck[0] = 0;
    local_4Ck[1] = local_24o->f02 * 64;
    local_48f = 0;
    func_00662598((P_009E5084 *)(int)local_4Ck, (S_005D2B8F_C *)(int)local_44d);
    D_00B56740 = local_24o->f02 * 256 + 0x3000;
    D_00B56738 = D_00B56740;
    D_00B5673C = local_24o->f02 * 256 + 0x2000;
    func_00662E50((S_005D2B8F_C *)(int)local_44d, (P_00A97BB4 *)&D_00B56738);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44d, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_008995A2 = 128 - local_24o->f02 * 4;
    D_00B56730 = func_005D1B14((S_005D1B14_8 *)&D_00899598, D_00BD27D8 + 112, 12, D_00B56730);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 15) {
            local_24o->f00 = 0xffff;
        }
    }
}
