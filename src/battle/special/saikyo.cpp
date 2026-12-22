#include "game.h"

/* @draft 0x0050F080 ff7 func_0050F080 */
void func_0050F080(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    D_00B412B4 = 0;
    D_00B412B0 = 16;
    if (D_0099F688 && !D_00B412B8) {
        local_E4o = 25;
        local_4i = (S_00428FFC_mC *)D_0088F360;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SAIKYO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B412B8, local_18e);
    }
}

/* @draft 0x0050F122 ff7 func_0050F122 */
void func_0050F122(int arg0, int arg1)
{
    func_0050F137(arg0, arg1);
}

/* @draft 0x0050F137 ff7 func_0050F137 */
void func_0050F137(int arg0, int arg1)
{
    int local_4i;

    func_0050F080();
    D_00B4127C = arg0;
    local_4i = func_005BEBC0((int)func_0050F1CD) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_4i + 12));
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 16);
}

/* @draft 0x0050F1CD ff7 func_0050F1CD */
void func_0050F1CD(void)
{
    int unused_4Cf[13];
    S_0050F1CD_m18 *local_18f;
    int unused_14p;
    s16 local_10c;
    int unused_Cl;
    S_0050F1CD_m8 *local_8g;
    int unused_4m;

    local_8g = (S_0050F1CD_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8g->f02) {
            local_18f = (S_0050F1CD_m18 *)(func_005BEBC0((int)func_0050F3D1) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = 0;
            local_18f->f06 = 0xfb50;
            local_18f->f08 = 0;
            local_18f = (S_0050F1CD_m18 *)(func_005BEBC0((int)func_0050F9CB) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = 0;
            local_18f->f06 = 0xfb50;
            local_18f->f08 = 0;
            func_00430CA2(356, -1, 64);
        }
        if (local_8g->f02 == 12) {
            func_005BEBC0((int)func_0050F32B);
        }
        if (local_8g->f02 == 28) {
            func_005BFBD5(0, 16);
        }
        if (local_8g->f02 == 40) {
            for (local_10c = 0; local_10c < 10; local_10c++) {
                if (D_00B4127C & 1 << local_10c) {
                    func_005C00C8(local_10c);
                }
            }
        }
        local_8g->f02++;
        if (local_8g->f02 == 50) {
            local_8g->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050F32B ff7 func_0050F32B */
void func_0050F32B(void)
{
    S_0050F32B_m4 *local_4i;

    local_4i = (S_0050F32B_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00B412B4, D_00B412B4 >> 2, 0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 16) {
            D_00B412B4 += 15;
        }
        if (local_4i->f02 > 16) {
            D_00B412B4 -= 15;
        }
        local_4i->f02++;
        if (local_4i->f02 == 32) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050F3D1 ff7 func_0050F3D1 */
void func_0050F3D1(void)
{
    int local_60j;
    s16 local_5Cj[2];
    s16 local_58h;
    s16 local_54f[2];
    s16 local_50c;
    int local_4Cg[4];
    int local_3Cf[2];
    int local_34p[2];
    S_0050F3D1_m2C *local_2Cd;
    s16 local_28o;
    S_0050F3D1_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_0050F3D1_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F5B8 = func_00688985(15, D_00B412B8);
    D_0088F5BC = func_00688945(15, D_00B412B8);
    local_58h = 0;
    local_5Cj[0] = local_58h;
    local_5Cj[1] = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_5Cj, (S_00663133_8 *)(int)local_4Cg);
    D_00B412A8 = local_24l->f02 * 0x400;
    D_00B412A4 = D_00B412A8;
    D_00B412A0 = D_00B412A4;
    func_00662E50((S_005D2B8F_C *)(int)local_4Cg, (P_00A97BB4 *)&D_00B412A0);
    *(int *)((char *)local_3Cf + 2) = local_24l->f04;
    *(int *)((char *)local_3Cf + 6) = local_24l->f06;
    *(int *)((char *)local_34p + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_4Cg, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_0088F588 = func_00688905(2, D_00B412B8);
    D_0088F58C = 168;
    D_0088F592 = 0x1000 - D_00B412B0 * 128;
    D_00B41278 = func_005D1B14((S_005D1B14_8 *)&D_0088F588, D_00BD27D8 + 112, 12, D_00B41278);
    D_0088F588 = func_00688905(D_0088F598[local_24l->f02 % 8], D_00B412B8);
    D_0088F58C = 40;
    D_0088F592 = D_00B412B0 * 8;
    D_00B41278 = func_005D1B14((S_005D1B14_8 *)&D_0088F588, D_00BD27D8 + 112, 12, D_00B41278);
    func_005D2AB4((P_009E5084 *)((int)local_24l + 4), 0x2000, 0);
    D_0088F5C2 = D_00B412B0 * 8;
    D_0088F5C1 = D_0088F5C2;
    D_0088F5C0 = D_0088F5C1;
    D_00B41278 = func_005D1F6B((S_005D1F6B_8 *)&D_0088F5B8, D_00BD27D8 + 112, 12, D_00B41278);
    if (D_00DB2454) {
    } else {
        if (local_24l->f02 < 12) {
            for (local_28o = 0; local_28o < 4; local_28o++) {
                local_2Cd = (S_0050F3D1_m2C *)(func_005BED02((int)func_0050F7A0) * 32 + (int)&D_00BEDA50[0].f00);
                local_2Cd->f04 = local_24l->f04;
                local_2Cd->f06 = local_24l->f06;
                local_2Cd->f08 = local_24l->f08;
                local_54f[1] = 400;
                local_50c = 0;
                local_54f[0] = local_50c;
                local_5Cj[0] = rand() % 0x1000;
                local_58h = rand() % 0x1000;
                local_5Cj[1] = 0;
                func_00662598((P_009E5084 *)(int)local_5Cj, (S_005D2B8F_C *)(int)local_4Cg);
                *(int *)((char *)local_34p + 2) = 0;
                *(int *)((char *)local_3Cf + 6) = *(int *)((char *)local_34p + 2);
                *(int *)((char *)local_3Cf + 2) = *(int *)((char *)local_3Cf + 6);
                func_00663133((S_00663133_8 *)(int)local_4Cg);
                func_006631C7((S_00660E0B_8 *)(int)local_4Cg);
                func_00662A63((P_009E5084 *)(int)local_54f, (S_00662A63_C *)((int)local_2Cd + 12), (int *)(int)&local_60j);
                local_2Cd->f16 = rand() % 7;
            }
        }
        D_00BEC852 += 32 - local_24l->f02 % 2 * 64;
        if (local_24l->f02 > 14) {
            D_00B412B0--;
        }
        local_24l->f02++;
        if (local_24l->f02 == 30) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050F7A0 ff7 func_0050F7A0 */
void func_0050F7A0(void)
{
    s16 local_58j[2];
    s16 local_54g;
    int local_50h[8];
    s16 local_30g;
    s16 local_2Cg[2];
    s16 local_28e;
    s16 local_24c;
    int unused_20;
    s16 local_1Cd[8];
    s16 local_Cj;
    int local_8h;
    S_0050F7A0_m4 *local_4i;

    local_4i = (S_0050F7A0_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_58j[1] = 0;
    local_58j[0] = 0;
    local_54g = local_4i->f02 * 256;
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_28e + local_Cj * 6) = 0;
        *(s16 *)((char *)local_2Cg + local_Cj * 6 + 2) = 0;
        *(s16 *)((char *)local_2Cg + local_Cj * 6) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x1400;
    local_24c = local_1Cd[0];
    local_2Cg[0] = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)local_2Cg);
    local_30g = local_4i->f02 < 4 ? 8 : 12 - local_4i->f02;
    D_0088F558 = func_00688985(D_0088F568[local_4i->f16], D_00B412B8);
    D_0088F55C = func_00688945(D_0088F568[local_4i->f16], D_00B412B8);
    D_0088F562 = local_30g * 16;
    D_0088F561 = D_0088F562;
    D_0088F560 = D_0088F561;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088F558, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 12) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050F9CB ff7 func_0050F9CB */
void func_0050F9CB(void)
{
    int unused_58d;
    int local_54h[4];
    int local_44e[2];
    int local_3Cg[2];
    S_0050F9CB_m34 *local_34e;
    s16 local_30c;
    S_0050F9CB_m2C *local_2Cd;
    int local_28n[8];
    s16 local_8h;
    s16 local_4i;

    local_2Cd = (S_0050F9CB_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F608 = func_00688905(0, D_00B412B8);
    D_00B412C0 = 0;
    D_00B412C2 = local_2Cd->f02 * 64;
    D_00B412C4 = 0;
    func_00662598((P_009E5084 *)&D_00B412C0, (S_005D2B8F_C *)(int)local_54h);
    D_00B41298 = local_2Cd->f02 * 0x7d0;
    D_00B41294 = D_00B41298;
    D_00B41290 = D_00B41294;
    func_00662E50((S_005D2B8F_C *)(int)local_54h, (P_00A97BB4 *)&D_00B41290);
    *(int *)((char *)local_44e + 2) = local_2Cd->f04;
    *(int *)((char *)local_44e + 6) = local_2Cd->f06;
    *(int *)((char *)local_3Cg + 2) = local_2Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54h, (S_00660E0B_8 *)(int)local_28n);
    func_00663133((S_00663133_8 *)(int)local_28n);
    func_006631C7((S_00660E0B_8 *)(int)local_28n);
    func_00662E1F(0, 0, 0);
    D_0088F612 = 128 - local_2Cd->f02 * 6;
    D_0088F608 = func_00688905(0, D_00B412B8);
    D_00B41278 = func_005D1B14((S_005D1B14_8 *)&D_0088F608, D_00BD27D8 + 112, 12, D_00B41278);
    func_0066239E((P_00B3F1F0 *)&D_00B412C0, (S_00663133_8 *)(int)local_54h);
    D_00B41298 = local_2Cd->f02 * 800;
    D_00B41294 = D_00B41298;
    D_00B41290 = D_00B41294;
    func_00662E50((S_005D2B8F_C *)(int)local_54h, (P_00A97BB4 *)&D_00B41290);
    *(int *)((char *)local_44e + 2) = local_2Cd->f04;
    *(int *)((char *)local_44e + 6) = 0;
    *(int *)((char *)local_3Cg + 2) = local_2Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54h, (S_00660E0B_8 *)(int)local_28n);
    func_00663133((S_00663133_8 *)(int)local_28n);
    func_006631C7((S_00660E0B_8 *)(int)local_28n);
    D_0088F612 = 128 - local_2Cd->f02 * 6;
    D_0088F608 = func_00688905(1, D_00B412B8);
    D_00B41278 = func_005D1B14((S_005D1B14_8 *)&D_0088F608, D_00BD27D8 + 112, 12, D_00B41278);
    if (D_00DB2454) {
    } else {
        local_8h = local_2Cd->f02 * 240;
        local_34e = (S_0050F9CB_m34 *)(func_005BEBC0((int)func_0051009A) * 32 + (int)&D_00BECDC8[0].f00);
        for (local_30c = 0; local_30c < 2; local_30c++) {
            local_4i = rand() % 0x1000;
            local_34e->f04 = func_00661FBD(local_4i) * local_8h >> 12;
            local_34e->f08 = func_00661FF8(local_4i) * local_8h >> 12;
            local_34e->f06 = 0;
            local_34e->f16 = rand() % 16;
        }
        if (!(local_2Cd->f02 % 2)) {
            local_34e = (S_0050F9CB_m34 *)(func_005BEBC0((int)func_0050FF23) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = rand() % 0x1000;
            local_34e->f04 = func_00661FBD(local_4i) * local_8h >> 12;
            local_34e->f08 = func_00661FF8(local_4i) * local_8h >> 12;
            local_34e->f06 = 0;
            local_34e->f16 = rand() % 4;
            local_34e->f14 = rand() % 0x1000;
        }
        for (local_30c = 0; local_30c < 3; local_30c++) {
            local_34e = (S_0050F9CB_m34 *)(func_005BEBC0((int)func_0050FE52) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = rand() % 0x1000;
            local_34e->f04 = func_00661FBD(local_4i) * local_8h >> 12;
            local_34e->f08 = func_00661FF8(local_4i) * local_8h >> 12;
            local_34e->f06 = 0;
        }
        local_2Cd->f02++;
        if (local_2Cd->f02 == 20) {
            local_2Cd->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050FE52 ff7 func_0050FE52 */
void func_0050FE52(void)
{
    S_0050FE52_m4 *local_4i;

    local_4i = (S_0050FE52_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F5C8 = func_00688985(17, D_00B412B8);
    D_0088F5CC = func_00688945(17, D_00B412B8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_0088F5D4 = local_4i->f02;
    D_00B41278 = func_005D1F6B((S_005D1F6B_8 *)&D_0088F5C8, D_00BD27D8 + 112, 12, D_00B41278);
    if (!D_00DB2454 && D_0088F5C8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0088F5C8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050FF23 ff7 func_0050FF23 */
void func_0050FF23(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_0050FF23_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0050FF23_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cj[1] = 0;
    local_4Cj[0] = local_4Cj[1];
    local_48e = local_24o->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cj, (S_00663133_8 *)(int)local_44c);
    D_00B41288 = 0x1000;
    D_00B41284 = D_00B41288;
    D_00B41280 = D_00B41284;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00B41280);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088F5E2 = 128 - local_24o->f02 * 8;
    D_0088F5D8 = func_00688905(D_0088F5E8[local_24o->f16], D_00B412B8);
    D_00B41278 = func_005D1B14((S_005D1B14_8 *)&D_0088F5D8, D_00BD27D8 + 112, 12, D_00B41278);
    if (D_00DB2454) {
    } else {
        local_24o->f06 -= 400;
        local_24o->f14 += 256;
        local_24o->f02++;
        if (local_24o->f02 == 15) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051009A ff7 func_0051009A */
void func_0051009A(void)
{
    S_0051009A_m4 *local_4i;

    local_4i = (S_0051009A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F5F8 = func_00688985(16, D_00B412B8);
    D_0088F5FC = func_00688945(16, D_00B412B8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0088F604 = local_4i->f16;
    D_0088F602 = 128 - local_4i->f02 * 8;
    D_0088F601 = D_0088F602;
    D_0088F600 = D_0088F601;
    D_00B41278 = func_005D1F6B((S_005D1F6B_8 *)&D_0088F5F8, D_00BD27D8 + 112, 12, D_00B41278);
    if (D_00DB2454) {
    } else {
        local_4i->f06 -= 300;
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}
