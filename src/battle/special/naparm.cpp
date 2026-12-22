#include "game.h"

/* @draft 0x0051E100 ff7 func_0051E100 */
void func_0051E100(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4C784) {
        local_E4o = 13;
        local_4i = (S_00428FFC_mC *)D_008934D0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/NAPARM", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4C784, local_18e);
    }
}

/* @draft 0x0051E190 ff7 func_0051E190 */
void func_0051E190(int arg0, int arg1)
{
    P_00824EA0 *local_8a;
    P_00824EA0 *local_4i;

    func_0051E100();
    D_00B4C780 = 8;
    D_00B4C77C = 0;
    local_8a = func_00688905(2, D_00B4C784);
    local_4i = func_00688905(1, D_00B4C784);
    if (local_8a && local_4i) {
        func_0067345D((int)func_0051E210, local_4i->f04, local_8a->f04);
    }
    func_0051E27D(arg0, arg1);
}

/* @draft 0x0051E210 ff7 func_0051E210 */
void func_0051E210(int arg0, S_0051E210_C *arg1, S_0051E210_10 *arg2, S_0051E210_14 *arg3)
{
    float local_4i;

    local_4i = (float)(D_00B4C77C / 30);
    arg3->f00 = (arg1->f00 - arg2->f00) * local_4i + arg2->f00;
    arg3->f04 = (arg1->f04 - arg2->f04) * local_4i + arg2->f04;
    arg3->f08 = (arg1->f08 - arg2->f08) * local_4i + arg2->f08;
}

/* @draft 0x0051E27D ff7 func_0051E27D */
void func_0051E27D(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_0051E299);
}

/* @draft 0x0051E299 ff7 func_0051E299 */
void func_0051E299(int arg0, int arg1)
{
    S_0051E299_m4 *local_4i;

    local_4i = (S_0051E299_m4 *)(func_005BEBC0((int)func_0051E323) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    func_00430CA2(130, arg1, 64);
}

/* @draft 0x0051E323 ff7 func_0051E323 */
void func_0051E323(void)
{
    int unused_58d[11];
    S_0051E323_m2C *local_2Cl;
    int unused_28p;
    s16 local_24e;
    s16 local_20c;
    int unused_1Cn[2];
    S_0051E323_m14 *local_14o;
    int unused_10g[4];

    local_14o = (S_0051E323_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_14o->f02 < 10) {
            for (local_24e = 0; local_24e < 4; local_24e++) {
                local_2Cl = (S_0051E323_m2C *)(func_005BEBC0((int)func_0051E7AD) * 32 + (int)&D_00BECDC8[0].f00);
                local_2Cl->f04 = local_14o->f04;
                local_2Cl->f06 = local_14o->f06;
                local_2Cl->f08 = local_14o->f08;
                local_20c = rand() % 0x1000;
                local_2Cl->f0C = func_00661FBD(local_20c) * 80 >> 12;
                local_2Cl->f10 = func_00661FF8(local_20c) * 80 >> 12;
                local_2Cl->f0E = -rand() % 80;
                local_2Cl->f1A = 0;
            }
        }
        if (local_14o->f02 == 5) {
            local_20c = func_00662033(local_14o->f0C - local_14o->f04, local_14o->f10 - local_14o->f08);
            for (local_24e = 0; local_24e < 2; local_24e++) {
                local_2Cl = (S_0051E323_m2C *)(func_005BEBC0((int)func_0051E8F0) * 32 + (int)&D_00BECDC8[0].f00);
                local_2Cl->f04 = local_14o->f04;
                local_2Cl->f06 = local_14o->f06;
                local_2Cl->f08 = local_14o->f08;
                local_2Cl->f0C = func_00661FF8(local_20c + local_24e * 600 + (-300)) * 150 >> 12;
                local_2Cl->f10 = func_00661FBD(local_20c + local_24e * 600 + (-300)) * 150 >> 12;
                local_2Cl->f0E = -rand() % 50 - 50;
            }
        }
        if (local_14o->f02 == 10) {
            local_2Cl = (S_0051E323_m2C *)(func_005BEBC0((int)func_0051E9E3) * 32 + (int)&D_00BECDC8[0].f00);
            local_2Cl->f04 = local_14o->f04;
            local_2Cl->f06 = local_14o->f06;
            local_2Cl->f08 = local_14o->f08;
            local_2Cl->f0C = (local_14o->f0C - local_14o->f04) / 10;
            local_2Cl->f0E = (local_14o->f0E - local_14o->f06) / 10;
            local_2Cl->f10 = (local_14o->f10 - local_14o->f08) / 10;
            local_2Cl->f14 = func_00662033(local_14o->f0C - local_14o->f04, local_14o->f10 - local_14o->f08);
        }
        if (local_14o->f02 == 40) {
            func_005C00C8(local_14o->f1C);
        }
        if (local_14o->f02 == 20) {
            local_2Cl = (S_0051E323_m2C *)(func_005BEBC0((int)func_0051F0B2) * 32 + (int)&D_00BECDC8[0].f00);
            local_2Cl->f04 = local_14o->f0C;
            local_2Cl->f06 = 0;
            local_2Cl->f08 = local_14o->f10;
            local_2Cl = (S_0051E323_m2C *)(func_005BEBC0((int)func_0051EF81) * 32 + (int)&D_00BECDC8[0].f00);
            local_2Cl->f04 = local_14o->f0C;
            local_2Cl->f06 = 0xfed4;
            local_2Cl->f08 = local_14o->f10;
            for (local_24e = 0; local_24e < 20; local_24e++) {
                local_2Cl = (S_0051E323_m2C *)(func_005BEBC0((int)func_0051ED07) * 32 + (int)&D_00BECDC8[0].f00);
                local_2Cl->f04 = local_14o->f0C;
                local_2Cl->f08 = local_14o->f10;
                local_2Cl->f06 = 0;
                func_005D2F8C(-250, 100, (P_00BADF18 *)((int)local_2Cl + 12));
                local_2Cl->f1A = rand() % 7;
            }
            func_00430CA2(374, local_14o->f1C, 64);
        }
        local_14o->f02++;
        if (local_14o->f02 == 55) {
            local_14o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051E7AD ff7 func_0051E7AD */
void func_0051E7AD(void)
{
    S_0051E7AD_m4 *local_4i;

    local_4i = (S_0051E7AD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), D_008935F0[local_4i->f1A], 0);
    D_008935E4 = local_4i->f02;
    D_008935D8 = func_00688985(D_008935E8[local_4i->f1A], D_00B4C784);
    D_008935DC = func_00688945(D_008935E8[local_4i->f1A], D_00B4C784);
    D_00B4C778 = func_005D1F6B((S_005D1F6B_8 *)&D_008935D8, D_00BD27D8 + 112, 12, D_00B4C778);
    if (!D_00DB2454) {
        if (!local_4i->f1A) {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
        }
        if (D_008935D8) {
            local_4i->f02++;
            if (local_4i->f02 == D_008935D8->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0051E8F0 ff7 func_0051E8F0 */
void func_0051E8F0(void)
{
    S_0051E8F0_m8 *local_8a;
    S_0051E8F0_m4 *local_4i;

    local_4i = (S_0051E8F0_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E += 10;
        local_8a = (S_0051E8F0_m8 *)(func_005BEBC0((int)func_0051E7AD) * 32 + (int)&D_00BECDC8[0].f00);
        local_8a->f04 = local_4i->f04;
        local_8a->f06 = local_4i->f06;
        local_8a->f08 = local_4i->f08;
        local_8a->f1A = 1;
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051E9E3 ff7 func_0051E9E3 */
void func_0051E9E3(void)
{
    int unused_70p;
    s16 local_6Cj[2];
    s16 local_68h;
    int unused_64a;
    int local_60f[4];
    int local_50c[2];
    int local_48d[2];
    int unused_40m;
    s16 local_3Cf;
    int unused_38k;
    s16 local_34a;
    s16 local_30n;
    S_0051E9E3_m2C *local_2Cb;
    int unused_28g;
    int local_24m[9];

    local_2Cb = (S_0051E9E3_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893618 = func_00688905(0, D_00B4C784);
    D_00893630 = func_00688985(7, D_00B4C784);
    D_00893634 = func_00688945(7, D_00B4C784);
    D_00893640 = func_00688985(11, D_00B4C784);
    D_00893644 = func_00688945(11, D_00B4C784);
    D_00893628 = 0xfc00;
    D_0089362A = 0xfc00;
    D_0089362C = 0;
    func_0066239E((P_00B3F1F0 *)&D_00893628, (S_00663133_8 *)(int)local_60f);
    func_0066217C(local_2Cb->f14, (S_005D2B8F_C *)(int)local_60f);
    func_00662E50((S_005D2B8F_C *)(int)local_60f, (P_00A97BB4 *)D_00893608);
    *(int *)((char *)local_50c + 2) = local_2Cb->f04;
    *(int *)((char *)local_50c + 6) = local_2Cb->f06;
    *(int *)((char *)local_48d + 2) = local_2Cb->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_60f, (S_00660E0B_8 *)(int)local_24m);
    func_00663133((S_00663133_8 *)(int)local_24m);
    func_006631C7((S_00660E0B_8 *)(int)local_24m);
    func_00662E1F(0, 0, 0);
    D_00B4C778 = func_005D1B14((S_005D1B14_8 *)&D_00893618, D_00BD27D8 + 112, 12, D_00B4C778);
    func_005D2AB4((P_009E5084 *)((int)local_2Cb + 4), 0x2000, 0);
    D_0089363C = local_2Cb->f02 % 3;
    D_00B4C778 = func_005D1F6B((S_005D1F6B_8 *)&D_00893630, D_00BD27D8 + 112, 12, D_00B4C778);
    local_6Cj[0] = local_2Cb->f04;
    local_6Cj[1] = local_2Cb->f06;
    local_68h = local_2Cb->f08;
    local_34a = -func_00661FF8(local_2Cb->f14) * (local_2Cb->f02 % 2 * 80 + 80) >> 12;
    local_30n = -func_00661FBD(local_2Cb->f14) * (local_2Cb->f02 % 2 * 80 + 80) >> 12;
    for (local_3Cf = 0; local_3Cf < 12; local_3Cf++) {
        func_005D2AB4((P_009E5084 *)(int)local_6Cj, 0x2000, 0);
        D_0089364C = local_3Cf >> 1;
        D_00B4C778 = func_005D1F6B((S_005D1F6B_8 *)&D_00893640, D_00BD27D8 + 112, 12, D_00B4C778);
        local_6Cj[0] += local_34a;
        local_68h += local_30n;
    }
    if (D_00DB2454) {
    } else {
        local_2Cb->f04 += local_2Cb->f0C;
        local_2Cb->f06 += local_2Cb->f0E;
        local_2Cb->f08 += local_2Cb->f10;
        local_2Cb->f02++;
        if (local_2Cb->f02 == 10) {
            local_2Cb->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051ED07 ff7 func_0051ED07 */
void func_0051ED07(void)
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
    S_0051ED07_m4 *local_4i;

    local_4i = (S_0051ED07_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893650 = func_00688985(12, D_00B4C784);
    D_00893654 = func_00688945(12, D_00B4C784);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 22 ? 8 : 30 - local_4i->f02;
    local_58j[1] = 0;
    local_58j[0] = local_58j[1];
    local_54g = local_4i->f16;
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
    D_0089365C = local_4i->f1A;
    D_0089365B = local_30g - 8 ? 46 : 44;
    D_0089365A = local_30g * 16;
    D_00893659 = D_0089365A;
    D_00893658 = D_00893659;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00893650, D_00BD27D8 + 112, 12, D_00BEC990);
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
        local_4i->f16 += 512;
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051EF81 ff7 func_0051EF81 */
void func_0051EF81(void)
{
    int local_58j[4];
    int local_48h[2];
    int local_40f[2];
    int unused_38;
    S_0051EF81_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0051EF81_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893660 = func_00688905(6, D_00B4C784);
    func_0066239E((P_00B3F1F0 *)D_00B4C788, (S_00663133_8 *)(int)local_58j);
    local_8h = local_34e->f02 * 0x5dc;
    local_Ci = local_8h;
    local_10a = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_58j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_48h + 2) = local_34e->f04;
    *(int *)((char *)local_48h + 6) = local_34e->f06;
    *(int *)((char *)local_40f + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58j, (S_00660E0B_8 *)(int)local_30c);
    func_00663133((S_00663133_8 *)(int)local_30c);
    func_006631C7((S_00660E0B_8 *)(int)local_30c);
    func_00662E1F(0, 0, 0);
    D_0089366A = local_34e->f02 * 256;
    D_00B4C778 = func_005D1B14((S_005D1B14_8 *)&D_00893660, D_00BD27D8 + 112, 12, D_00B4C778);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 15) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051F0B2 ff7 func_0051F0B2 */
void func_0051F0B2(void)
{
    P_00824EA0 *local_B0b;
    P_00824EA0 *local_ACf;
    int unused_A8l;
    s16 local_A4a[2];
    s16 local_A0a;
    int unused_9Co[3];
    int local_90e[4];
    int local_80[2];
    int local_78b[2];
    S_0051F0B2_m70 *local_70d;
    s16 local_6Cd;
    int unused_68k[2];
    S_0051F0B2_m60 *local_60b;
    s16 local_5Cb;
    int local_58p[9];
    s16 local_34n;
    int unused_30j[6];
    int local_18o;
    int local_14;
    int local_10m;
    int unused_Cp[3];

    local_60b = (S_0051F0B2_m60 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_A4a[1] = local_60b->f02 * 32;
    local_A0a = 0;
    local_A4a[0] = local_A0a;
    func_0066239E((P_00B3F1F0 *)(int)local_A4a, (S_00663133_8 *)(int)local_90e);
    local_10m = local_60b->f02 * 400 + 0x1000;
    local_14 = local_10m;
    local_18o = local_14;
    func_00662E50((S_005D2B8F_C *)(int)local_90e, (P_00A97BB4 *)(int)&local_18o);
    *(int *)((char *)local_80 + 2) = local_60b->f04;
    *(int *)((char *)local_80 + 6) = local_60b->f06;
    *(int *)((char *)local_78b + 2) = local_60b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_90e, (S_00660E0B_8 *)(int)local_58p);
    func_00663133((S_00663133_8 *)(int)local_58p);
    func_006631C7((S_00660E0B_8 *)(int)local_58p);
    func_00662E1F(0, 0, 0);
    D_00893674 = 40;
    D_0089367A = D_00B4C780 * 16;
    D_00893670 = func_00688905(2, D_00B4C784);
    D_00B4C778 = func_005D1B14((S_005D1B14_8 *)&D_00893670, D_00BD27D8 + 112, 12, D_00B4C778);
    D_00893674 = 40;
    D_00893670 = func_00688905(3, D_00B4C784);
    D_00B4C778 = func_005D1B14((S_005D1B14_8 *)&D_00893670, D_00BD27D8 + 112, 12, D_00B4C778);
    D_00893674 = 168;
    D_00893670 = func_00688905(4, D_00B4C784);
    D_0089367A = 0x1000 - D_00B4C780 * 512;
    D_00B4C778 = func_005D1B14((S_005D1B14_8 *)&D_00893670, D_00BD27D8 + 112, 12, D_00B4C778);
    if (D_00DB2454) {
    } else {
        D_00B4C77C = local_60b->f02 + 1;
        local_B0b = func_00688905(2, D_00B4C784);
        local_ACf = func_00688905(1, D_00B4C784);
        if (local_B0b && local_ACf) {
            func_0067345D((int)func_0051E210, local_ACf->f04, local_B0b->f04);
        }
        if (local_60b->f02 < 22) {
            local_5Cb = local_60b->f02 * 80;
            for (local_6Cd = 0; local_6Cd < 4; local_6Cd++) {
                local_34n = rand() % 0x1000;
                local_70d = (S_0051F0B2_m70 *)(func_005BED02((int)func_0051F45D) * 32 + (int)&D_00BEDA50[0].f00);
                local_70d->f04 = local_60b->f04 + (func_00661FBD(local_34n) * local_5Cb >> 12);
                local_70d->f08 = local_60b->f08 + (func_00661FF8(local_34n) * local_5Cb >> 12);
                local_70d->f06 = 0xff6a;
                local_70d->f1A = 2;
            }
        }
        D_00BEC852 += local_60b->f02 % 2 * 16 - 8;
        if (local_60b->f02 > 22) {
            D_00B4C780--;
        }
        local_60b->f02++;
        if (local_60b->f02 == 30) {
            local_60b->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051F45D ff7 func_0051F45D */
void func_0051F45D(void)
{
    S_0051F45D_m4 *local_4i;

    local_4i = (S_0051F45D_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_008935F8 = func_00688985(10, D_00B4C784);
    D_008935FC = func_00688945(10, D_00B4C784);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_00893604 = local_4i->f02;
    D_00893602 = 64 - local_4i->f02 * 4;
    D_00893601 = D_00893602;
    D_00893600 = D_00893601;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008935F8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_008935F8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008935F8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
