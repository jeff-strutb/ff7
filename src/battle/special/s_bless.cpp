#include "game.h"

/* @draft 0x005111A0 ff7 func_005111A0 */
void func_005111A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B41368) {
        local_E4o = 25;
        local_4i = (S_00428FFC_mC *)D_0088FB60;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/s_bless", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B41368, local_18e);
    }
}

/* @draft 0x00511230 ff7 func_00511230 */
void func_00511230(int arg0, int arg1)
{
    func_00511245(arg0, arg1);
}

/* @draft 0x00511245 ff7 func_00511245 */
void func_00511245(int arg0, int arg1)
{
    int local_4i;

    func_005111A0();
    D_00B41320 = arg0;
    local_4i = func_005BEBC0((int)func_005112EC) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_4i + 12));
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 16);
    func_00430CA2(371, -1, 64);
}

/* @draft 0x005112EC ff7 func_005112EC */
void func_005112EC(void)
{
    int unused_4Cf[13];
    S_005112EC_m18 *local_18f;
    int unused_14p;
    s16 local_10c;
    int unused_Cl;
    S_005112EC_m8 *local_8g;
    S_005112EC_m4 *local_4i;

    local_8g = (S_005112EC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8g->f02 >= 0 && local_8g->f02 < 8) {
            local_18f = (S_005112EC_m18 *)(func_005BED02((int)func_005117D1) * 32 + (int)&D_00BEDA50[0].f00);
            local_18f->f04 = rand() % 0x1770 - 0xbb8;
            local_18f->f06 = 0;
            local_18f->f08 = rand() % 0x1770 - 0xbb8;
            local_18f->f16 = rand() % 2;
            local_4i = (S_005112EC_m4 *)(func_005BEBC0((int)func_005115A4) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f04 = local_18f->f04;
            local_4i->f06 = 0;
            local_4i->f08 = local_18f->f08;
        }
        if (local_8g->f02 == 20) {
            local_18f = (S_005112EC_m18 *)(func_005BEBC0((int)func_005118B2) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = 0;
            local_18f->f06 = 0xfb50;
            local_18f->f08 = 0;
            local_18f = (S_005112EC_m18 *)(func_005BEBC0((int)func_00511D9A) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = 0;
            local_18f->f06 = 0xfb50;
            local_18f->f08 = 0;
            func_00430CA2(356, -1, 64);
        }
        if (local_8g->f02 == 32) {
            func_005BEBC0((int)func_0051151A);
        }
        if (local_8g->f02 == 48) {
            func_005BFBD5(0, 16);
        }
        if (local_8g->f02 == 60) {
            for (local_10c = 0; local_10c < 10; local_10c++) {
                if (D_00B41320 & 1 << local_10c) {
                    func_005C00C8(local_10c);
                }
            }
        }
        local_8g->f02++;
        if (local_8g->f02 == 70) {
            local_8g->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051151A ff7 func_0051151A */
void func_0051151A(void)
{
    S_0051151A_m4 *local_4i;

    local_4i = (S_0051151A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 16) {
            D_00B4136C += 15;
        }
        if (local_4i->f02 > 16) {
            D_00B4136C -= 15;
        }
        local_4i->f02++;
        if (local_4i->f02 == 32) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005115A4 ff7 func_005115A4 */
void func_005115A4(void)
{
    s16 local_50j[2];
    s16 local_4Ck;
    int local_48f[4];
    int local_38d[2];
    int local_30c[2];
    int unused_28j;
    S_005115A4_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_005115A4_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00B41318 = local_24o->f02 < 20 ? 8 : 28 - local_24o->f02;
    local_4Ck = 0;
    local_50j[0] = local_4Ck;
    local_50j[1] = local_24o->f02 * 64;
    func_00662598((P_009E5084 *)(int)local_50j, (S_005D2B8F_C *)(int)local_48f);
    D_00B41360 = local_24o->f02 * 600;
    D_00B4135C = D_00B41360;
    D_00B41358 = D_00B4135C;
    func_00662E50((S_005D2B8F_C *)(int)local_48f, (P_00A97BB4 *)&D_00B41358);
    *(int *)((char *)local_38d + 2) = local_24o->f04;
    *(int *)((char *)local_38d + 6) = local_24o->f06;
    *(int *)((char *)local_30c + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48f, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088FD7A = D_00B41318 * 16;
    D_0088FD70 = func_00688905(15, D_00B41368);
    D_00B4131C = func_005D1B14((S_005D1B14_8 *)&D_0088FD70, D_00BD27D8 + 112, 12, D_00B4131C);
    D_0088FD70 = func_00688905(16, D_00B41368);
    D_00B4131C = func_005D1B14((S_005D1B14_8 *)&D_0088FD70, D_00BD27D8 + 112, 12, D_00B4131C);
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), local_24o->f02 % 2 * 0x400 + 0x1000, 0);
    D_0088FD84 = func_00688945(20, D_00B41368);
    D_0088FD80 = func_00688985(20, D_00B41368);
    D_00B4131C = func_005D1F6B((S_005D1F6B_8 *)&D_0088FD80, D_00BD27D8 + 112, 12, D_00B4131C);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 28) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x005117D1 ff7 func_005117D1 */
void func_005117D1(void)
{
    S_005117D1_m4 *local_4i;

    local_4i = (S_005117D1_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0088FD9C = D_0088FDA8[local_4i->f02];
    D_0088FD94 = func_00688945(D_0088FDA0[local_4i->f16], D_00B41368);
    D_0088FD90 = func_00688985(D_0088FDA0[local_4i->f16], D_00B41368);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088FD90, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 28) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005118B2 ff7 func_005118B2 */
void func_005118B2(void)
{
    s16 local_50j[2];
    s16 local_4Ck;
    int local_48f[4];
    int local_38d[2];
    int local_30c[2];
    S_005118B2_m28 *local_28a;
    S_005118B2_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_005118B2_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Ck = 0;
    local_50j[0] = local_4Ck;
    local_50j[1] = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_50j, (S_00663133_8 *)(int)local_48f);
    D_00B41350 = local_24o->f02 * 0x400;
    D_00B4134C = D_00B41350;
    D_00B41348 = D_00B4134C;
    func_00662E50((S_005D2B8F_C *)(int)local_48f, (P_00A97BB4 *)&D_00B41348);
    *(int *)((char *)local_38d + 2) = local_24o->f04;
    *(int *)((char *)local_38d + 6) = local_24o->f06;
    *(int *)((char *)local_30c + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48f, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_0088FDE0 = func_00688905(2, D_00B41368);
    D_0088FDE4 = 168;
    D_0088FDEA = 0x1000 - D_0088FE38 * 128;
    D_00B4131C = func_005D1B14((S_005D1B14_8 *)&D_0088FDE0, D_00BD27D8 + 112, 12, D_00B4131C);
    D_0088FDE0 = func_00688905(D_0088FDF0[local_24o->f02 % 8], D_00B41368);
    D_0088FDE4 = 40;
    D_0088FDEA = D_0088FE38 * 8;
    D_00B4131C = func_005D1B14((S_005D1B14_8 *)&D_0088FDE0, D_00BD27D8 + 112, 12, D_00B4131C);
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), 0x2000, 0);
    D_0088FE1A = D_0088FE38 * 8;
    D_0088FE19 = D_0088FE1A;
    D_0088FE18 = D_0088FE19;
    D_0088FE14 = func_00688945(19, D_00B41368);
    D_0088FE10 = func_00688985(19, D_00B41368);
    D_00B4131C = func_005D1F6B((S_005D1F6B_8 *)&D_0088FE10, D_00BD27D8 + 112, 12, D_00B4131C);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 12) {
            local_28a = (S_005118B2_m28 *)(func_005BED02((int)func_00511C09) * 32 + (int)&D_00BEDA50[0].f00);
            local_28a->f04 = local_24o->f04;
            local_28a->f06 = local_24o->f06;
            local_28a->f08 = local_24o->f08;
            local_28a->f0E = 0;
            local_28a->f0C = 0;
            local_28a->f10 = D_0088FE20[local_24o->f02] * 340 + rand() % 200 + (-100);
            local_28a->f16 = rand() % 2;
        }
        D_00BEC852 += 32 - local_24o->f02 % 2 * 64;
        if (local_24o->f02 > 14) {
            D_0088FE38--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 30) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00511C09 ff7 func_00511C09 */
void func_00511C09(void)
{
    int unused_54d[2];
    int local_4Ck[8];
    s16 local_2Ci;
    s16 local_28[2];
    s16 local_24e;
    s16 local_20c;
    s16 local_1Cd[8];
    s16 local_Ci;
    int local_8h;
    S_00511C09_m4 *local_4i;

    local_4i = (S_00511C09_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    for (local_Ci = 0; local_Ci < 3; local_Ci++) {
        *(s16 *)((char *)&local_20c + local_Ci * 2) = 0;
        local_28[local_Ci + 1] = 0;
        *(s16 *)((char *)&local_2Ci + local_Ci * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x3000;
    local_24e = local_1Cd[0];
    local_2Ci = local_24e;
    func_00662598((P_009E5084 *)((int)local_4i + 12), (S_005D2B8F_C *)(int)local_4Ck);
    func_006619F6((S_00663133_8 *)(int)&local_2Ci, (S_005D2B8F_C *)(int)local_4Ck);
    func_00663133((S_00663133_8 *)(int)&local_2Ci);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Ci);
    D_0088FD64 = local_4i->f02;
    D_0088FD5C = func_00688945(D_0088FD68[local_4i->f16], D_00B41368);
    D_0088FD58 = func_00688985(D_0088FD68[local_4i->f16], D_00B41368);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088FD58, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == D_0088FD58->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00511D9A ff7 func_00511D9A */
void func_00511D9A(void)
{
    int unused_58d;
    int local_54h[4];
    int local_44e[2];
    int local_3Cg[2];
    S_00511D9A_m34 *local_34e;
    s16 local_30c;
    S_00511D9A_m2C *local_2Cd;
    int local_28n[8];
    s16 local_8h;
    s16 local_4i;

    local_2Cd = (S_00511D9A_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00B41370 = 0;
    D_00B41372 = local_2Cd->f02 * 64;
    D_00B41374 = 0;
    func_00662598((P_009E5084 *)&D_00B41370, (S_005D2B8F_C *)(int)local_54h);
    D_00B41340 = local_2Cd->f02 * 0x7d0;
    D_00B4133C = D_00B41340;
    D_00B41338 = D_00B4133C;
    func_00662E50((S_005D2B8F_C *)(int)local_54h, (P_00A97BB4 *)&D_00B41338);
    *(int *)((char *)local_44e + 2) = local_2Cd->f04;
    *(int *)((char *)local_44e + 6) = local_2Cd->f06;
    *(int *)((char *)local_3Cg + 2) = local_2Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54h, (S_00660E0B_8 *)(int)local_28n);
    func_00663133((S_00663133_8 *)(int)local_28n);
    func_006631C7((S_00660E0B_8 *)(int)local_28n);
    func_00662E1F(0, 0, 0);
    D_0088FE8A = 128 - local_2Cd->f02 * 6;
    D_0088FE80 = func_00688905(0, D_00B41368);
    D_00B4131C = func_005D1B14((S_005D1B14_8 *)&D_0088FE80, D_00BD27D8 + 112, 12, D_00B4131C);
    func_0066239E((P_00B3F1F0 *)&D_00B41370, (S_00663133_8 *)(int)local_54h);
    D_00B41340 = local_2Cd->f02 * 800;
    D_00B4133C = D_00B41340;
    D_00B41338 = D_00B4133C;
    func_00662E50((S_005D2B8F_C *)(int)local_54h, (P_00A97BB4 *)&D_00B41338);
    *(int *)((char *)local_44e + 2) = local_2Cd->f04;
    *(int *)((char *)local_44e + 6) = 0;
    *(int *)((char *)local_3Cg + 2) = local_2Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54h, (S_00660E0B_8 *)(int)local_28n);
    func_00663133((S_00663133_8 *)(int)local_28n);
    func_006631C7((S_00660E0B_8 *)(int)local_28n);
    D_0088FE8A = 128 - local_2Cd->f02 * 6;
    D_0088FE80 = func_00688905(1, D_00B41368);
    D_00B4131C = func_005D1B14((S_005D1B14_8 *)&D_0088FE80, D_00BD27D8 + 112, 12, D_00B4131C);
    if (D_00DB2454) {
    } else {
        local_8h = local_2Cd->f02 * 240;
        local_34e = (S_00511D9A_m34 *)(func_005BEBC0((int)func_00512445) * 32 + (int)&D_00BECDC8[0].f00);
        for (local_30c = 0; local_30c < 2; local_30c++) {
            local_4i = rand() % 0x1000;
            local_34e->f04 = func_00661FBD(local_4i) * local_8h >> 12;
            local_34e->f08 = func_00661FF8(local_4i) * local_8h >> 12;
            local_34e->f06 = 0;
            local_34e->f16 = rand() % 7;
        }
        if (!(local_2Cd->f02 % 2)) {
            local_34e = (S_00511D9A_m34 *)(func_005BEBC0((int)func_005122CE) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = rand() % 0x1000;
            local_34e->f04 = func_00661FBD(local_4i) * local_8h >> 12;
            local_34e->f08 = func_00661FF8(local_4i) * local_8h >> 12;
            local_34e->f06 = 0;
            local_34e->f16 = rand() % 4;
            local_34e->f14 = rand() % 0x1000;
        }
        for (local_30c = 0; local_30c < 3; local_30c++) {
            local_34e = (S_00511D9A_m34 *)(func_005BEBC0((int)func_00512207) * 32 + (int)&D_00BECDC8[0].f00);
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

/* @draft 0x00512207 ff7 func_00512207 */
void func_00512207(void)
{
    S_00512207_m4 *local_4i;

    local_4i = (S_00512207_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_0088FE4C = local_4i->f02;
    D_0088FE44 = func_00688945(18, D_00B41368);
    D_0088FE40 = func_00688985(18, D_00B41368);
    D_00B4131C = func_005D1F6B((S_005D1F6B_8 *)&D_0088FE40, D_00BD27D8 + 112, 12, D_00B4131C);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == D_0088FE40->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005122CE ff7 func_005122CE */
void func_005122CE(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_005122CE_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_005122CE_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cj[1] = 0;
    local_4Cj[0] = local_4Cj[1];
    local_48e = local_24o->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cj, (S_00663133_8 *)(int)local_44c);
    D_00B41330 = 0x1000;
    D_00B4132C = D_00B41330;
    D_00B41328 = D_00B4132C;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00B41328);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088FE5A = 128 - local_24o->f02 * 8;
    D_0088FE50 = func_00688905(D_0088FE60[local_24o->f16], D_00B41368);
    D_00B4131C = func_005D1B14((S_005D1B14_8 *)&D_0088FE50, D_00BD27D8 + 112, 12, D_00B4131C);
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

/* @draft 0x00512445 ff7 func_00512445 */
void func_00512445(void)
{
    S_00512445_m4 *local_4i;

    local_4i = (S_00512445_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0088FE7C = local_4i->f16;
    D_0088FE7A = 128 - local_4i->f02 * 8;
    D_0088FE79 = D_0088FE7A;
    D_0088FE78 = D_0088FE79;
    D_0088FE74 = func_00688945(17, D_00B41368);
    D_0088FE70 = func_00688985(17, D_00B41368);
    D_00B4131C = func_005D1F6B((S_005D1F6B_8 *)&D_0088FE70, D_00BD27D8 + 112, 12, D_00B4131C);
    if (D_00DB2454) {
    } else {
        local_4i->f06 -= 300;
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}
