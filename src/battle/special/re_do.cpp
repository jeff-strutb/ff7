#include "game.h"

/* @draft 0x004DE350 ff7 func_004DE350 */
void func_004DE350(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    D_00B3660C = 0;
    D_00B365F0 = 8;
    D_00B365C8 = 8;
    if (D_0099F688 && !D_00B36610) {
        local_E4o = 15;
        local_4i = (S_00428FFC_mC *)D_00826388;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/RE_DO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B36610, local_18e);
    }
}

/* @draft 0x004DE3FB ff7 func_004DE3FB */
void func_004DE3FB(int arg0, int arg1)
{
    func_004DE410(arg0, arg1);
}

/* @draft 0x004DE410 ff7 func_004DE410 */
void func_004DE410(int arg0, int arg1)
{
    int unused_1C[4];
    S_004DE410_mC *local_Cg;
    int unused_8l[2];

    func_004DE350();
    D_00B36604 = arg0;
    local_Cg = (S_004DE410_mC *)(func_005BEBC0((int)func_004DE48E) * 32 + (int)&D_00BECDC8[0].f00);
    local_Cg->f1E = arg1;
    func_005D2EB0(arg0, (S_005D2EB0_C *)&D_00B365F8);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 16);
}

/* @draft 0x004DE48E ff7 func_004DE48E */
void func_004DE48E(void)
{
    s16 local_48j[2];
    s16 local_44g;
    int local_40i;
    s16 local_3Ci[2];
    s16 local_38c;
    int local_34e[4];
    int local_24b[2];
    int local_1Cf[2];
    S_004DE48E_m14 *local_14a;
    int unused_10j;
    s16 local_Cj;
    int unused_8k;
    S_004DE48E_m4 *local_4i;

    local_4i = (S_004DE48E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 4) {
            func_005D2D70(local_4i->f1E, D_00BD2828[local_4i->f1E].f33, (P_00BADF18 *)((int)local_4i + 4));
            local_3Ci[0] = D_00B365F8 - local_4i->f04;
            local_3Ci[1] = D_00B365FA - local_4i->f06;
            local_38c = D_00B365FC - local_4i->f08;
            func_005D2B8F((P_00A76A1C *)(int)local_3Ci, (S_005D2B8F_C *)D_00B365D0);
            func_00663508((S_00663508_8 *)(int)local_3Ci, (S_00663508_C *)(int)local_3Ci);
            local_4i->f0C = local_3Ci[0] * 600 >> 12;
            local_4i->f0E = local_3Ci[1] * 600 >> 12;
            local_4i->f10 = local_38c * 600 >> 12;
            local_14a = (S_004DE48E_m14 *)(func_005BEBC0((int)func_004DE9CE) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a = (S_004DE48E_m14 *)(func_005BEBC0((int)func_004DEC24) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            func_00430CA2(372, local_4i->f1E, 64);
        }
        if (local_4i->f02 == 20) {
            local_14a = (S_004DE48E_m14 *)(func_005BEBC0((int)func_004DED1A) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a = (S_004DE48E_m14 *)(func_005BEBC0((int)func_004DEECD) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a->f0C = local_4i->f0C;
            local_14a->f0E = local_4i->f0E;
            local_14a->f10 = local_4i->f10;
            func_00430CA2(356, local_4i->f1E, 64);
        }
        if (local_4i->f02 == 20) {
            func_005BEBC0((int)func_004DE92C);
        }
        if (local_4i->f02 == 54) {
            func_005BFBD5(0, 16);
        }
        if (local_4i->f02 > 36 && local_4i->f02 < 44) {
            for (local_Cj = 0; local_Cj < 10; local_Cj++) {
                if (D_00B36604 & 1 << local_Cj) {
                    local_14a = (S_004DE48E_m14 *)(func_005BED02((int)func_004DEB14) * 32 + (int)&D_00BEDA50[0].f00);
                    func_005D2D70(local_Cj, D_00BD2828[local_Cj].f2B, (P_00BADF18 *)((int)local_14a + 4));
                    local_3Ci[1] = 80;
                    local_38c = 0;
                    local_3Ci[0] = local_38c;
                    local_48j[0] = rand() % 0x1000;
                    local_44g = rand() % 0x1000;
                    local_48j[1] = 0;
                    func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_34e);
                    *(int *)((char *)local_1Cf + 2) = 0;
                    *(int *)((char *)local_24b + 6) = *(int *)((char *)local_1Cf + 2);
                    *(int *)((char *)local_24b + 2) = *(int *)((char *)local_24b + 6);
                    func_00663133((S_00663133_8 *)(int)local_34e);
                    func_006631C7((S_00660E0B_8 *)(int)local_34e);
                    func_00662A63((P_009E5084 *)(int)local_3Ci, (S_00662A63_C *)((int)local_14a + 12), (int *)(int)&local_40i);
                }
            }
        }
        if (local_4i->f02 == 40) {
            for (local_Cj = 0; local_Cj < 10; local_Cj++) {
                if (D_00B36604 & 1 << local_Cj) {
                    func_005C00C8(local_Cj);
                }
            }
        }
        if (local_4i->f02 > 20) {
            D_00BEC852 += 16 - local_4i->f02 % 2 * 32;
        }
        local_4i->f02++;
        if (local_4i->f02 == 70) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DE92C ff7 func_004DE92C */
void func_004DE92C(void)
{
    S_004DE92C_m4 *local_4i;

    local_4i = (S_004DE92C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(0, 0, D_00B3660C);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 16) {
            D_00B3660C += 15;
        }
        if (local_4i->f02 > 34) {
            D_00B3660C -= 15;
        }
        local_4i->f02++;
        if (local_4i->f02 == 50) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DE9CE ff7 func_004DE9CE */
void func_004DE9CE(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004DE9CE_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004DE9CE_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00826510 = func_00688905(6, D_00B36610);
    func_00662598((P_009E5084 *)D_00826508, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B365D0, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
    local_8h = local_34e->f02 * 0x5dc;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_0082651A = local_34e->f02 * 256;
    D_00B36600 = func_005D1B14((S_005D1B14_8 *)&D_00826510, D_00BD27D8 + 112, 12, D_00B36600);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DEB14 ff7 func_004DEB14 */
void func_004DEB14(void)
{
    S_004DEB14_m4 *local_4i;

    local_4i = (S_004DEB14_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00826538 = func_00688985(14, D_00B36610);
    D_0082653C = func_00688945(14, D_00B36610);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x4000, 0);
    D_00826544 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00826538, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_00826538) {
            local_4i->f02++;
            if (local_4i->f02 >= D_00826538->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x004DEC24 ff7 func_004DEC24 */
void func_004DEC24(void)
{
    s16 local_8a;
    S_004DEC24_m4 *local_4i;

    local_4i = (S_004DEC24_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00826548 = func_00688985(11, D_00B36610);
    D_0082654C = func_00688945(11, D_00B36610);
    local_8a = func_00661FF8(local_4i->f02 * 51) * 128 >> 12;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_8a * 128 + 0x1000, -500);
    D_00826554 = local_4i->f02 % 2;
    D_00B36600 = func_005D1F6B((S_005D1F6B_8 *)&D_00826548, D_00BD27D8 + 112, 12, D_00B36600);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DED1A ff7 func_004DED1A */
void func_004DED1A(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004DED1A_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004DED1A_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_00826568, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B365D0, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
    local_8h = 0x4000 - local_34e->f02 * 300;
    local_10 = local_8h;
    local_Ci = local_34e->f02 * 900;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_00826562 = 0x1000 - D_00B365F0 * 256;
    D_00826558 = func_00688905(0, D_00B36610);
    D_00B36600 = func_005D1B14((S_005D1B14_8 *)&D_00826558, D_00BD27D8 + 112, 12, D_00B36600);
    D_00826558 = func_00688905(1, D_00B36610);
    D_00B36600 = func_005D1B14((S_005D1B14_8 *)&D_00826558, D_00BD27D8 + 112, 12, D_00B36600);
    if (D_00DB2454) {
    } else {
        if (local_34e->f02 > 12) {
            D_00B365F0--;
        }
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DEECD ff7 func_004DEECD */
void func_004DEECD(void)
{
    int unused_4Cf;
    int local_48e[4];
    int local_38c[2];
    int local_30c[2];
    S_004DEECD_m28 *local_28a;
    S_004DEECD_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_004DEECD_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00826590 = func_00688985(11, D_00B36610);
    D_00826594 = func_00688945(11, D_00B36610);
    func_00662598((P_009E5084 *)D_008265A0, (S_005D2B8F_C *)(int)local_48e);
    func_00661AF5((S_005D2B8F_C *)D_00B365D0, (S_005D2B8F_C *)(int)local_48e, (S_00663133_8 *)(int)local_48e);
    func_00662E50((S_005D2B8F_C *)(int)local_48e, (P_00A97BB4 *)D_00826570);
    *(int *)((char *)local_38c + 2) = local_24o->f04;
    *(int *)((char *)local_38c + 6) = local_24o->f06;
    *(int *)((char *)local_30c + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48e, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0082658A = D_00B365C8 * 16;
    D_00826580 = func_00688905(2, D_00B36610);
    D_00B36600 = func_005D1B14((S_005D1B14_8 *)&D_00826580, D_00BD27D8 + 112, 12, D_00B36600);
    D_00826580 = func_00688905(3, D_00B36610);
    D_00B36600 = func_005D1B14((S_005D1B14_8 *)&D_00826580, D_00BD27D8 + 112, 12, D_00B36600);
    D_00826580 = func_00688905(4, D_00B36610);
    D_00B36600 = func_005D1B14((S_005D1B14_8 *)&D_00826580, D_00BD27D8 + 112, 12, D_00B36600);
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), 0x4000, 0);
    D_0082659A = D_00B365C8 * 20;
    D_00826599 = D_0082659A;
    D_00826598 = D_00826599;
    D_0082659C = local_24o->f02 % 2;
    D_00B36600 = func_005D1F6B((S_005D1F6B_8 *)&D_00826590, D_00BD27D8 + 112, 12, D_00B36600);
    if (D_00DB2454) {
    } else {
        local_24o->f04 += local_24o->f0C;
        local_24o->f06 += local_24o->f0E;
        local_24o->f08 += local_24o->f10;
        if (!(local_24o->f02 % 2)) {
            local_28a = (S_004DEECD_m28 *)(func_005BEBC0((int)func_004DF6FC) * 32 + (int)&D_00BECDC8[0].f00);
            local_28a->f04 = local_24o->f04;
            local_28a->f06 = local_24o->f06;
            local_28a->f08 = local_24o->f08;
        }
        if (local_24o->f06 < 0) {
            local_28a = (S_004DEECD_m28 *)(func_005BEBC0((int)func_004DF328) * 32 + (int)&D_00BECDC8[0].f00);
            local_28a->f04 = local_24o->f04;
            local_28a->f08 = local_24o->f08;
            local_28a->f06 = 0;
            D_00B36608 = rand() % 0x1000;
            local_28a->f0C = func_00661FBD(D_00B36608) * 120 >> 12;
            local_28a->f10 = func_00661FF8(D_00B36608) * 120 >> 12;
            local_28a->f0E = -rand() % 300 - 50;
            local_28a->f16 = rand() % 7;
            if (!(local_24o->f02 % 3)) {
                local_28a = (S_004DEECD_m28 *)(func_005BEBC0((int)func_004DF5A2) * 32 + (int)&D_00BECDC8[0].f00);
                local_28a->f04 = local_24o->f04 + rand() % 0xfa0 + (-0x7d0);
                local_28a->f08 = local_24o->f08 + rand() % 0xfa0 + (-0x7d0);
                local_28a->f06 = 0;
                local_28a->f16 = rand() % 4;
            }
        }
        if (local_24o->f02 > 12) {
            D_00B365C8--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DF328 ff7 func_004DF328 */
void func_004DF328(void)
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
    S_004DF328_m4 *local_4i;

    local_4i = (S_004DF328_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008264C8 = func_00688985(13, D_00B36610);
    D_008264CC = func_00688945(13, D_00B36610);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 12 ? 8 : 20 - local_4i->f02;
    local_58j[1] = 0;
    local_58j[0] = local_58j[1];
    local_54g = local_4i->f14;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x2000;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_008264D4 = local_4i->f16;
    D_008264D3 = local_30g - 8 ? 46 : 44;
    D_008264D2 = local_30g * 16;
    D_008264D1 = D_008264D2;
    D_008264D0 = D_008264D1;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008264C8, D_00BD27D8 + 112, 12, D_00BEC990);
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
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DF5A2 ff7 func_004DF5A2 */
void func_004DF5A2(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_004DF5A2_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_004DF5A2_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cj[1] = 0;
    local_4Cj[0] = local_4Cj[1];
    local_48e = local_24o->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cj, (S_00663133_8 *)(int)local_44c);
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)D_008264D8);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_008264F2 = 128 - local_24o->f02 * 6;
    D_008264E8 = func_00688905(D_008264F8[local_24o->f16], D_00B36610);
    D_00B36600 = func_005D1B14((S_005D1B14_8 *)&D_008264E8, D_00BD27D8 + 112, 12, D_00B36600);
    if (D_00DB2454) {
    } else {
        local_24o->f06 -= 200;
        local_24o->f14 += 256;
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DF6FC ff7 func_004DF6FC */
void func_004DF6FC(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004DF6FC_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004DF6FC_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00826528 = func_00688905(5, D_00B36610);
    if (local_34e->f02 > 2) {
        func_00662598((P_009E5084 *)D_00826520, (S_005D2B8F_C *)(int)local_54j);
        func_00661AF5((S_005D2B8F_C *)D_00B365D0, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
        local_8h = 0x4000 - local_34e->f02 * 400;
        local_Ci = local_8h;
        local_10 = local_Ci;
        func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
        *(int *)((char *)local_44h + 2) = local_34e->f04;
        *(int *)((char *)local_44h + 6) = local_34e->f06;
        *(int *)((char *)local_3C + 2) = local_34e->f08;
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
        func_00663133((S_00663133_8 *)(int)local_30b);
        func_006631C7((S_00660E0B_8 *)(int)local_30b);
        func_00662E1F(0, 0, 0);
        D_00826532 = local_34e->f02 * 200;
        D_00B36600 = func_005D1B14((S_005D1B14_8 *)&D_00826528, D_00BD27D8 + 112, 12, D_00B36600);
    }
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}
