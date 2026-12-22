#include "game.h"

/* @draft 0x004B3810 ff7 func_004B3810 */
void func_004B3810(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE1B2C) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_007FF9E0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT3/HIWIND", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE1B2C, local_18e);
    }
}

/* @draft 0x004B38A0 ff7 func_004B38A0 */
int func_004B38A0(int arg0, int arg1)
{
    D_00AE1B28 = 240;
    D_00AE1B30 = 0;
    func_004B3810();
    func_004B38CE(arg0, arg1);
    return 0;
}

/* @draft 0x004B38CE ff7 func_004B38CE */
void func_004B38CE(int arg0, int arg1)
{
    S_004B38CE_m4 *local_4i;

    D_00AE1B24 = arg0;
    local_4i = (S_004B38CE_m4 *)(func_005BEBC0((int)func_004B3962) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00AE1B18);
    local_4i->f04 = D_00BD2828[arg1].f166;
    local_4i->f06 = D_00BD2828[arg1].f168;
    local_4i->f08 = D_00BD2828[arg1].f16A;
    local_4i->f06 = 0xf060;
    D_00BEC99C = 1;
}

/* @draft 0x004B3962 ff7 func_004B3962 */
void func_004B3962(void)
{
    int unused_48d[3];
    s16 local_3Cl[2];
    s16 local_38f;
    int unused_34n[8];
    S_004B3962_m14 *local_14b;
    S_004FAA1C_m14 *local_10;
    s16 local_Ci;
    s16 local_8h;
    S_004B3962_m4 *local_4i;

    local_4i = (S_004B3962_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_0073BEB3(547, 0);
            func_0073BEB3(124, 0);
            func_0073BEB3(539, 0);
        }
        if (local_4i->f02 == 53) {
            func_00736F40(41, 64, 539, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 == 69 || local_4i->f02 == 111) {
            func_00736F40(40, 64, 547, 0, 0, 0, 0, 0, 0);
        }
        if (((local_4i->f02 >= 60 && local_4i->f02 < 90) || (local_4i->f02 >= 102 && local_4i->f02 < 132)) && local_4i->f02 % 3) {
            local_14b = (S_004B3962_m14 *)(func_005BEBC0((int)func_004B4101) * 32 + (int)&D_00BECDC8[0].f00);
            local_14b->f04 = local_4i->f04;
            local_14b->f06 = local_4i->f06;
            local_14b->f08 = local_4i->f08;
            local_8h = rand() % 0x1000;
            local_14b->f04 += func_00661FF8(local_8h) * 1000 >> 12;
            local_14b->f08 += func_00661FBD(local_8h) * 1000 >> 12;
            local_3Cl[0] = D_00AE1B18;
            local_3Cl[1] = D_00AE1B1A;
            local_38f = D_00AE1B1C;
            if (!(rand() % 3)) {
                local_8h = rand() % 0x1000;
                local_3Cl[0] += func_00661FF8(local_8h) * 0xfa0 >> 12;
                local_38f += func_00661FBD(local_8h) * 0xfa0 >> 12;
            } else {
                local_3Cl[0] += rand() % 0xbb8 - 0x5dc;
                local_38f += rand() % 0xbb8 - 0x5dc;
            }
            local_14b->f0C = (local_3Cl[0] - local_14b->f04) / 10;
            local_14b->f0E = 600;
            local_14b->f10 = (local_38f - local_14b->f08) / 10;
        }
        if (((local_4i->f02 >= 69 && local_4i->f02 < 96) || (local_4i->f02 >= 111 && local_4i->f02 < 138)) && !(local_4i->f02 % 3)) {
            local_10 = func_005BFA10(10);
            local_10->f00 = D_00BF7518[D_00AE1B30];
            local_10->f10 = D_00AE1B30;
            D_00AE1B30++;
        }
        if (local_4i->f02 == 140) {
            local_14b = (S_004B3962_m14 *)(func_005BEBC0((int)func_004B44F4) * 32 + (int)&D_00BECDC8[0].f00);
            local_14b->f04 = D_00AE1B18;
            local_14b->f06 = D_00AE1B1A;
            local_14b->f08 = D_00AE1B1C;
            func_005BEBC0((int)func_004B3DE2);
            func_005BEBC0((int)func_004B3E63);
            func_00736F40(40, 64, 124, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 == 140) {
            for (local_Ci = 0; local_Ci < 10; local_Ci++) {
                if (D_00AE1B24 & 1 << local_Ci) {
                    func_005C00C8(local_Ci);
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 170) {
            D_00BEC99C = 0;
            local_4i->f00 = 0xffff;
            func_0073BF7B(547, 15);
            func_0073BF7B(124, 15);
            func_0073BF7B(539, 15);
        }
    }
}

/* @draft 0x004B3DE2 ff7 func_004B3DE2 */
void func_004B3DE2(void)
{
    S_004B3DE2_m4 *local_4i;

    local_4i = (S_004B3DE2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00AE1B28, D_00AE1B28, D_00AE1B28);
    if (D_00DB2454) {
    } else {
        D_00AE1B28 -= 15;
        local_4i->f02++;
        if (local_4i->f02 == 16) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B3E63 ff7 func_004B3E63 */
void func_004B3E63(void)
{
    S_004B3E63_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_004B3E63_m4 *local_4i;

    local_4i = (S_004B3E63_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_Cd = 0; local_Cd < 3; local_Cd++) {
            local_8e = rand() % 0x1000;
            local_10i = (S_004B3E63_m10 *)(func_005BEBC0((int)func_004B3FB5) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f04 = D_00AE1B18;
            local_10i->f06 = D_00AE1B1A;
            local_10i->f08 = D_00AE1B1C;
            local_10i->f04 += func_00661FF8(local_8e) * 1000 >> 12;
            local_10i->f08 += func_00661FBD(local_8e) * 1000 >> 12;
            local_10i->f0C = -500 - rand() % 500;
            local_10i->f0E = local_8e;
            local_10i->f10 = 0;
        }
        local_4i->f02++;
        if (local_4i->f02 == 16) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B3FB5 ff7 func_004B3FB5 */
void func_004B3FB5(void)
{
    int local_44h[4];
    int local_34[2];
    int local_2Cf[2];
    S_004B3FB5_m24 *local_24n;
    int local_20m[8];

    local_24n = (S_004B3FB5_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FFA58 = func_00688985(3, D_00AE1B2C);
    D_007FFA5C = func_00688945(3, D_00AE1B2C);
    func_00662598((P_009E5084 *)((int)local_24n + 12), (S_005D2B8F_C *)(int)local_44h);
    *(int *)((char *)local_34 + 2) = local_24n->f04;
    *(int *)((char *)local_34 + 6) = local_24n->f06;
    *(int *)((char *)local_2Cf + 2) = local_24n->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44h, (S_00660E0B_8 *)(int)local_20m);
    func_005D2C8B((S_005D2C8B_8 *)(int)local_20m);
    func_00662E50((S_005D2B8F_C *)(int)local_20m, (P_00A97BB4 *)D_007FFA68);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_007FFA66++;
    D_007FFA64 = local_24n->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FFA58, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else if (D_007FFA58) {
        local_24n->f02++;
        if (local_24n->f02 >= D_007FFA58->f00->f04) {
            local_24n->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B4101 ff7 func_004B4101 */
void func_004B4101(void)
{
    int local_68g[4];
    int local_58e[2];
    int local_50c[2];
    S_004B4101_m48 *local_48b;
    S_004B4101_m44 *local_44p;
    int local_40o[8];
    int local_20m[8];

    local_44p = (S_004B4101_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FFA98 = func_00688905(0, D_00AE1B2C);
    func_005D2B8F((P_00A76A1C *)((int)local_44p + 12), (S_005D2B8F_C *)(int)local_40o);
    func_00662598((P_009E5084 *)D_007FFAA8, (S_005D2B8F_C *)(int)local_68g);
    func_00661AF5((S_005D2B8F_C *)(int)local_40o, (S_005D2B8F_C *)(int)local_68g, (S_00663133_8 *)(int)local_68g);
    func_00662E50((S_005D2B8F_C *)(int)local_68g, (P_00A97BB4 *)D_007FFA88);
    *(int *)((char *)local_58e + 2) = local_44p->f04;
    *(int *)((char *)local_58e + 6) = local_44p->f06;
    *(int *)((char *)local_50c + 2) = local_44p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_68g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00AE1B20 = func_005D1B14((S_005D1B14_8 *)&D_007FFA98, D_00BD27D8 + 112, 12, D_00AE1B20);
    if (D_00DB2454) {
    } else {
        local_44p->f04 += local_44p->f0C;
        local_44p->f06 += local_44p->f0E;
        local_44p->f08 += local_44p->f10;
        local_44p->f0E -= 60;
        local_48b = (S_004B4101_m48 *)(func_005BEBC0((int)func_004B43E0) * 32 + (int)&D_00BECDC8[0].f00);
        local_48b->f04 = local_44p->f04;
        local_48b->f06 = local_44p->f06;
        local_48b->f08 = local_44p->f08;
        local_44p->f02++;
        if (local_44p->f02 == 10) {
            local_48b = (S_004B4101_m48 *)(func_005BEBC0((int)func_004B430D) * 32 + (int)&D_00BECDC8[0].f00);
            local_48b->f04 = local_44p->f04;
            local_48b->f06 = local_44p->f06;
            local_48b->f08 = local_44p->f08;
            local_44p->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B430D ff7 func_004B430D */
void func_004B430D(void)
{
    S_004B430D_m4 *local_4i;

    local_4i = (S_004B430D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FFA48 = func_00688985(4, D_00AE1B2C);
    D_007FFA4C = func_00688945(4, D_00AE1B2C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_007FFA54 = local_4i->f02;
    D_00AE1B20 = func_005D1F6B((S_005D1F6B_8 *)&D_007FFA48, D_00BD27D8 + 112, 12, D_00AE1B20);
    if (D_00DB2454) {
    } else if (D_007FFA48) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007FFA48->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B43E0 ff7 func_004B43E0 */
void func_004B43E0(void)
{
    S_004B43E0_m4 *local_4i;

    local_4i = (S_004B43E0_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FFA78 = func_00688985(2, D_00AE1B2C);
    D_007FFA7C = func_00688945(2, D_00AE1B2C);
    if (local_4i->f02 > 1) {
        func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1c00, 0);
        D_007FFA84 = local_4i->f02 - 2;
        D_007FFA82 = local_4i->f02 - 2 ? 32 : 128;
        D_007FFA81 = D_007FFA82;
        D_007FFA80 = D_007FFA81;
        D_00AE1B20 = func_005D1F6B((S_005D1F6B_8 *)&D_007FFA78, D_00BD27D8 + 112, 12, D_00AE1B20);
    }
    if (D_00DB2454) {
    } else if (D_007FFA78) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007FFA78->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B44F4 ff7 func_004B44F4 */
void func_004B44F4(void)
{
    int local_44h[4];
    int local_34[2];
    int local_2Cf[2];
    S_004B44F4_m24 *local_24n;
    int local_20m[8];

    local_24n = (S_004B44F4_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FFAB0 = func_00688905(1, D_00AE1B2C);
    func_0066239E((P_00B3F1F0 *)D_00AE1B38, (S_00663133_8 *)(int)local_44h);
    D_007FFAC8 = (20 - local_24n->f02) * 0x640;
    D_007FFAC0 = D_007FFAC8;
    func_00662E50((S_005D2B8F_C *)(int)local_44h, (P_00A97BB4 *)&D_007FFAC0);
    *(int *)((char *)local_34 + 2) = local_24n->f04;
    *(int *)((char *)local_34 + 6) = local_24n->f06;
    *(int *)((char *)local_2Cf + 2) = local_24n->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44h, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00AE1B20 = func_005D1B14((S_005D1B14_8 *)&D_007FFAB0, D_00BD27D8 + 112, 12, D_00AE1B20);
    if (D_00DB2454) {
    } else {
        local_24n->f02++;
        if (local_24n->f02 == 20) {
            local_24n->f00 = 0xffff;
        }
    }
}
