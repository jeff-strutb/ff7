#include "game.h"

/* @draft 0x004DB250 ff7 func_004DB250 */
void func_004DB250(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B3656C) {
        local_E4o = 19;
        local_4i = (S_00428FFC_mC *)D_00825C90;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/TYOKYU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B3656C, local_18e);
    }
}

/* @draft 0x004DB2E0 ff7 func_004DB2E0 */
void func_004DB2E0(int arg0, int arg1)
{
    func_004DB250();
    func_004DB2FA(arg0, arg1);
}

/* @draft 0x004DB2FA ff7 func_004DB2FA */
void func_004DB2FA(int arg0, int arg1)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int unused_10m;
    S_004DB2FA_mC *local_Ch;
    s16 local_8g[2];
    s16 local_4i;

    D_00B36554 = arg0;
    local_Ch = (S_004DB2FA_mC *)(func_005BEBC0((int)func_004DB442) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f3A, (P_00BADF18 *)((int)local_Ch + 4));
    func_005D2EB0(arg0, (S_005D2EB0_C *)&D_00B36548);
    local_8g[0] = D_00B36548 - local_Ch->f04;
    local_1Ck = local_8g[0];
    local_8g[1] = D_00B3654A - local_Ch->f06;
    local_18f = local_8g[1];
    local_4i = D_00B3654C - local_Ch->f08;
    local_14d = local_4i;
    func_005D2B8F((P_00A76A1C *)(int)local_8g, (S_005D2B8F_C *)D_00B36510);
    func_00663370((P_00A21A58 *)(int)&local_1Ck, (P_00A21A58 *)(int)&local_1Ck);
    local_Ch->f0C = local_1Ck * 600 >> 12;
    local_Ch->f0E = local_18f * 600 >> 12;
    local_Ch->f10 = local_14d * 600 >> 12;
    local_Ch->f1E = arg1;
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 16);
}

/* @draft 0x004DB442 ff7 func_004DB442 */
void func_004DB442(void)
{
    s16 local_48j[2];
    s16 local_44g;
    int local_40i;
    s16 local_3Ci[2];
    s16 local_38c;
    int local_34e[4];
    int local_24b[2];
    int local_1Cf[2];
    S_004DB442_m14 *local_14a;
    int unused_10j;
    s16 local_Cj;
    s16 local_8h;
    S_004DB442_m4 *local_4i;

    local_4i = (S_004DB442_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_14a = (S_004DB442_m14 *)(func_005BEBC0((int)func_004DBB62) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a = (S_004DB442_m14 *)(func_005BEBC0((int)func_004DBDB8) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a = (S_004DB442_m14 *)(func_005BEBC0((int)func_004DB9E8) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            func_00430CA2(395, local_4i->f1E, 64);
        }
        if (local_4i->f02 < 16) {
            for (local_Cj = 0; local_Cj < 4; local_Cj++) {
                local_14a = (S_004DB442_m14 *)(func_005BEBC0((int)func_004DCC94) * 32 + (int)&D_00BECDC8[0].f00);
                local_14a->f04 = local_4i->f04;
                local_14a->f06 = local_4i->f06;
                local_14a->f08 = local_4i->f08;
                local_8h = rand() % 0x1000;
                local_14a->f0C = func_00661FBD(local_8h) * 0x7d0 >> 12;
                local_14a->f0E = func_00661FF8(local_8h) * 0x7d0 >> 12;
                local_14a->f10 = 0x7d0;
            }
        }
        if (local_4i->f02 == 20) {
            local_14a = (S_004DB442_m14 *)(func_005BEBC0((int)func_004DC07C) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a = (S_004DB442_m14 *)(func_005BEBC0((int)func_004DC22F) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a->f0C = local_4i->f0C;
            local_14a->f0E = local_4i->f0E;
            local_14a->f10 = local_4i->f10;
            func_00430CA2(374, local_4i->f1E, 64);
        }
        if (local_4i->f02 == 20) {
            func_005BEBC0((int)func_004DB946);
        }
        if (local_4i->f02 == 54) {
            func_005BFBD5(0, 16);
        }
        if (local_4i->f02 > 36 && local_4i->f02 < 44) {
            for (local_Cj = 0; local_Cj < 10; local_Cj++) {
                if (D_00B36554 & 1 << local_Cj) {
                    local_14a = (S_004DB442_m14 *)(func_005BED02((int)func_004DBCA8) * 32 + (int)&D_00BEDA50[0].f00);
                    func_005D2D70(local_Cj, D_00BD2828[local_Cj].f2B, (P_00BADF18 *)((int)local_14a + 4));
                    local_3Ci[1] = 100;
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
                if (D_00B36554 & 1 << local_Cj) {
                    func_005C00C8(local_Cj);
                }
            }
            func_00430CA2(250, -1, 64);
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

/* @draft 0x004DB946 ff7 func_004DB946 */
void func_004DB946(void)
{
    S_004DB946_m4 *local_4i;

    local_4i = (S_004DB946_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(0, 0, D_00B36570);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 16) {
            D_00B36570 += 15;
        }
        if (local_4i->f02 > 34) {
            D_00B36570 -= 15;
        }
        local_4i->f02++;
        if (local_4i->f02 == 50) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DB9E8 ff7 func_004DB9E8 */
void func_004DB9E8(void)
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
    S_004DB9E8_mC *local_Ck;
    int unused_8l[2];

    local_Ck = (S_004DB9E8_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00825E20 = func_00688905(7, D_00B3656C);
    for (local_14a = 0; local_14a < 3; local_14a++) {
        *(s16 *)((char *)&local_28b + local_14a * 2) = 0;
        local_30g[local_14a + 1] = 0;
        *(s16 *)((char *)&local_34f + local_14a * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_Ck + 4), (P_00A21A58 *)(int)(char *)((char *)local_24p + 2), (int *)(int)&local_5Cm);
    local_24p[0] = local_Ck->f02 * 800 + 0x1000;
    local_2Ch = local_24p[0];
    local_34f = local_2Ch;
    func_00662598((P_009E5084 *)D_00825E30, (S_005D2B8F_C *)(int)local_58);
    func_006619F6((S_00663133_8 *)(int)&local_34f, (S_005D2B8F_C *)(int)local_58);
    func_00663133((S_00663133_8 *)(int)&local_34f);
    func_006631C7((S_00660E0B_8 *)(int)&local_34f);
    func_00662E1F(0, 0, 0);
    D_00825E2A = local_Ck->f02 * 256;
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825E20, D_00BD27D8 + 112, 12, D_00B36550);
    if (D_00DB2454) {
    } else {
        local_Ck->f02++;
        if (local_Ck->f02 == 20) {
            local_Ck->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DBB62 ff7 func_004DBB62 */
void func_004DBB62(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004DBB62_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004DBB62_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00825E70 = func_00688905(6, D_00B3656C);
    func_00662598((P_009E5084 *)D_00825E68, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B36510, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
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
    D_00825E7A = local_34e->f02 * 256;
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825E70, D_00BD27D8 + 112, 12, D_00B36550);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DBCA8 ff7 func_004DBCA8 */
void func_004DBCA8(void)
{
    S_004DBCA8_m4 *local_4i;

    local_4i = (S_004DBCA8_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00825E98 = func_00688985(17, D_00B3656C);
    D_00825E9C = func_00688945(17, D_00B3656C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x6000, 0);
    D_00825EA4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00825E98, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_00825E98) {
            local_4i->f02++;
            if (local_4i->f02 >= D_00825E98->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x004DBDB8 ff7 func_004DBDB8 */
void func_004DBDB8(void)
{
    int local_48g[4];
    int local_38f[2];
    int local_30e[2];
    s16 local_28p;
    S_004DBDB8_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_004DBDB8_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00825EA8 = func_00688985(14, D_00B3656C);
    D_00825EAC = func_00688945(14, D_00B3656C);
    local_28p = func_00661FF8(local_24o->f02 * 51) * 128 >> 12;
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), local_28p * 128 + 0x1000, 0);
    D_00825EB4 = local_24o->f02 % 2;
    D_00B36550 = func_005D1F6B((S_005D1F6B_8 *)&D_00825EA8, D_00BD27D8 + 112, 12, D_00B36550);
    D_00B36540 = local_28p * 128 + 0x1000;
    D_00B3653C = D_00B36540;
    D_00B36538 = D_00B3653C;
    D_00B3657C = local_24o->f02 * 256;
    func_00662598((P_009E5084 *)D_00B36578, (S_005D2B8F_C *)(int)local_48g);
    func_00661AF5((S_005D2B8F_C *)D_00B36510, (S_005D2B8F_C *)(int)local_48g, (S_00663133_8 *)(int)local_48g);
    func_00662E50((S_005D2B8F_C *)(int)local_48g, (P_00A97BB4 *)&D_00B36538);
    *(int *)((char *)local_38f + 2) = local_24o->f04;
    *(int *)((char *)local_38f + 6) = local_24o->f06;
    *(int *)((char *)local_30e + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00825EB8 = func_00688905(12, D_00B3656C);
    func_00662E1F(0, 0, 0);
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825EB8, D_00BD27D8 + 112, 12, D_00B36550);
    D_00B3657C = -local_24o->f02 * 256;
    func_00662598((P_009E5084 *)D_00B36578, (S_005D2B8F_C *)(int)local_48g);
    func_00661AF5((S_005D2B8F_C *)D_00B36510, (S_005D2B8F_C *)(int)local_48g, (S_00663133_8 *)(int)local_48g);
    func_00662E50((S_005D2B8F_C *)(int)local_48g, (P_00A97BB4 *)&D_00B36538);
    *(int *)((char *)local_38f + 2) = local_24o->f04;
    *(int *)((char *)local_38f + 6) = local_24o->f06;
    *(int *)((char *)local_30e + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00825EB8 = func_00688905(13, D_00B3656C);
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825EB8, D_00BD27D8 + 112, 12, D_00B36550);
    if (!D_00DB2454) {
        local_24o->f02++;
        if (local_24o->f02 == 40) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DC07C ff7 func_004DC07C */
void func_004DC07C(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004DC07C_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004DC07C_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_00825EE0, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B36510, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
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
    D_00825EDA = 0x1000 - D_00825EC8 * 256;
    D_00825ED0 = func_00688905(0, D_00B3656C);
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825ED0, D_00BD27D8 + 112, 12, D_00B36550);
    D_00825ED0 = func_00688905(1, D_00B3656C);
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825ED0, D_00BD27D8 + 112, 12, D_00B36550);
    if (D_00DB2454) {
    } else {
        if (local_34e->f02 > 12) {
            D_00825EC8--;
        }
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DC22F ff7 func_004DC22F */
void func_004DC22F(void)
{
    int local_54j;
    s16 local_50h[2];
    s16 local_4Ci;
    int local_48d[4];
    int local_38a[2];
    int local_30p[2];
    S_004DC22F_m28 *local_28n;
    S_004DC22F_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_004DC22F_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00825F10 = func_00688985(14, D_00B3656C);
    D_00825F14 = func_00688945(14, D_00B3656C);
    func_00662598((P_009E5084 *)D_00825F20, (S_005D2B8F_C *)(int)local_48d);
    func_00661AF5((S_005D2B8F_C *)D_00B36510, (S_005D2B8F_C *)(int)local_48d, (S_00663133_8 *)(int)local_48d);
    func_00662E50((S_005D2B8F_C *)(int)local_48d, (P_00A97BB4 *)D_00825EF0);
    *(int *)((char *)local_38a + 2) = local_24l->f04;
    *(int *)((char *)local_38a + 6) = local_24l->f06;
    *(int *)((char *)local_30p + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48d, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00825F0A = D_00825EE8 * 16;
    D_00825F00 = func_00688905(2, D_00B3656C);
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825F00, D_00BD27D8 + 112, 12, D_00B36550);
    D_00825F00 = func_00688905(3, D_00B3656C);
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825F00, D_00BD27D8 + 112, 12, D_00B36550);
    D_00825F00 = func_00688905(4, D_00B3656C);
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825F00, D_00BD27D8 + 112, 12, D_00B36550);
    func_005D2AB4((P_009E5084 *)((int)local_24l + 4), 0x4000, 0);
    D_00825F1A = D_00825EE8 * 20;
    D_00825F19 = D_00825F1A;
    D_00825F18 = D_00825F19;
    D_00825F1C = local_24l->f02 % 2;
    D_00B36550 = func_005D1F6B((S_005D1F6B_8 *)&D_00825F10, D_00BD27D8 + 112, 12, D_00B36550);
    if (D_00DB2454) {
    } else {
        local_24l->f04 += local_24l->f0C;
        local_24l->f06 += local_24l->f0E;
        local_24l->f08 += local_24l->f10;
        D_00B36522 = local_24l->f04;
        D_00B36526 = local_24l->f06;
        D_00B3652A = local_24l->f08;
        func_00663133((S_00663133_8 *)D_00B36510);
        func_006631C7((S_00660E0B_8 *)D_00B36510);
        D_00B36568 = rand() % 0x1000;
        local_50h[0] = func_00661FBD(D_00B36568) * 0x4b0 >> 12;
        local_50h[1] = func_00661FF8(D_00B36568) * 0x4b0 >> 12;
        local_4Ci = 0;
        func_00662A63((P_009E5084 *)(int)local_50h, (S_00662A63_C *)(int)local_50h, (int *)(int)&local_54j);
        func_00438BC5((int)local_50h, 68, 0);
        if (!(local_24l->f02 % 2)) {
            local_28n = (S_004DC22F_m28 *)(func_005BEBC0((int)func_004DCB34) * 32 + (int)&D_00BECDC8[0].f00);
            local_28n->f04 = local_24l->f04;
            local_28n->f06 = local_24l->f06;
            local_28n->f08 = local_24l->f08;
        }
        if (local_24l->f06 < 0) {
            local_28n = (S_004DC22F_m28 *)(func_005BEBC0((int)func_004DC747) * 32 + (int)&D_00BECDC8[0].f00);
            local_28n->f04 = local_24l->f04;
            local_28n->f08 = local_24l->f08;
            local_28n->f06 = 0;
            D_00B36568 = rand() % 0x1000;
            local_28n->f0C = func_00661FBD(D_00B36568) * 120 >> 12;
            local_28n->f10 = func_00661FF8(D_00B36568) * 120 >> 12;
            local_28n->f0E = -rand() % 300 - 50;
            local_28n->f16 = rand() % 7;
            if (!(local_24l->f02 % 3)) {
                local_28n = (S_004DC22F_m28 *)(func_005BEBC0((int)func_004DC9C1) * 32 + (int)&D_00BECDC8[0].f00);
                local_28n->f04 = local_24l->f04 + rand() % 0xfa0 + (-0x7d0);
                local_28n->f08 = local_24l->f08 + rand() % 0xfa0 + (-0x7d0);
                local_28n->f06 = 0;
                local_28n->f16 = rand() % 4;
            }
        }
        if (local_24l->f02 > 12) {
            D_00825EE8--;
        }
        local_24l->f02++;
        if (local_24l->f02 == 20) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DC747 ff7 func_004DC747 */
void func_004DC747(void)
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
    S_004DC747_m4 *local_4i;

    local_4i = (S_004DC747_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00825E38 = func_00688985(16, D_00B3656C);
    D_00825E3C = func_00688945(16, D_00B3656C);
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
    D_00825E44 = local_4i->f16;
    D_00825E43 = local_30g - 8 ? 46 : 44;
    D_00825E42 = local_30g * 16;
    D_00825E41 = D_00825E42;
    D_00825E40 = D_00825E41;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00825E38, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x004DC9C1 ff7 func_004DC9C1 */
void func_004DC9C1(void)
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
    S_004DC9C1_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_004DC9C1_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_34b = 8;
    local_30p = 9;
    local_2Cd = 10;
    local_28o = 11;
    local_5Cm[1] = 0;
    local_5Cm[0] = local_5Cm[1];
    local_58 = local_24l->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_5Cm, (S_00663133_8 *)(int)local_54e);
    func_00662E50((S_005D2B8F_C *)(int)local_54e, (P_00A97BB4 *)D_00825E48);
    *(int *)((char *)local_44f + 2) = local_24l->f04;
    *(int *)((char *)local_44f + 6) = local_24l->f06;
    *(int *)((char *)local_3Ch + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54e, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00825E62 = 128 - local_24l->f02 * 6;
    D_00825E58 = func_00688905(*(int *)((char *)&local_34b + local_24l->f16 * 4), D_00B3656C);
    D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825E58, D_00BD27D8 + 112, 12, D_00B36550);
    if (D_00DB2454) {
    } else {
        local_24l->f06 -= 200;
        local_24l->f14 += 256;
        local_24l->f02++;
        if (local_24l->f02 == 20) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DCB34 ff7 func_004DCB34 */
void func_004DCB34(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004DCB34_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004DCB34_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00825E88 = func_00688905(5, D_00B3656C);
    if (local_34e->f02 > 2) {
        func_00662598((P_009E5084 *)D_00825E80, (S_005D2B8F_C *)(int)local_54j);
        func_00661AF5((S_005D2B8F_C *)D_00B36510, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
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
        D_00825E92 = local_34e->f02 * 200;
        func_00662E1F(0, 0, 0);
        D_00B36550 = func_005D1B14((S_005D1B14_8 *)&D_00825E88, D_00BD27D8 + 112, 12, D_00B36550);
    }
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DCC94 ff7 func_004DCC94 */
void func_004DCC94(void)
{
    int local_10g;
    int local_Cg[2];
    S_004DCC94_m4 *local_4i;

    local_4i = (S_004DCC94_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00825F28 = func_00688985(18, D_00B3656C);
    D_00825F2C = func_00688945(18, D_00B3656C);
    D_00B36522 = local_4i->f04;
    D_00B36526 = local_4i->f06;
    D_00B3652A = local_4i->f08;
    func_00663133((S_00663133_8 *)D_00B36510);
    func_006631C7((S_00660E0B_8 *)D_00B36510);
    func_00662A63((P_009E5084 *)((int)local_4i + 12), (S_00662A63_C *)(int)local_Cg, (int *)(int)&local_10g);
    func_005D2AB4((P_009E5084 *)(int)local_Cg, 0x2000, 0);
    D_00825F34 = local_4i->f02 % 2;
    D_00B36550 = func_005D1F6B((S_005D1F6B_8 *)&D_00825F28, D_00BD27D8 + 112, 12, D_00B36550);
    if (D_00DB2454) {
    } else {
        local_4i->f0C += (0 - local_4i->f0C) / 4;
        local_4i->f0E += (0 - local_4i->f0E) / 4;
        local_4i->f10 -= 200;
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}
