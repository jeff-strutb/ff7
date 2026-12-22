#include "game.h"

/* @draft 0x0051B1C0 ff7 func_0051B1C0 */
void func_0051B1C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4BF0C) {
        local_E4o = 8;
        local_4i = (S_00428FFC_mC *)D_00890EE8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/RENMISA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4BF0C, local_18e);
    }
}

/* @draft 0x0051B250 ff7 func_0051B250 */
void func_0051B250(int arg0, int arg1)
{
    func_0051B1C0();
    D_00B4BF00 = (S_0044246C_m50 *)D_00D7FB00;
    D_00B4BF04 = 16;
    func_0051B27D(arg0, arg1);
}

/* @draft 0x0051B27D ff7 func_0051B27D */
void func_0051B27D(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_0051B299);
}

/* @draft 0x0051B299 ff7 func_0051B299 */
void func_0051B299(int arg0, int arg1)
{
    S_0051B299_m4 *local_4i;

    local_4i = (S_0051B299_m4 *)(func_005BEBC0((int)func_0051B31A) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
}

/* @draft 0x0051B31A ff7 func_0051B31A */
void func_0051B31A(void)
{
    int unused_54c[11];
    S_0051B31A_m28 *local_28f;
    int unused_24p;
    s16 local_20c;
    int unused_1Cn[2];
    S_0051B31A_m14 *local_14o;
    int unused_10g[4];

    local_14o = (S_0051B31A_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_14o->f02 <= 5 && !(local_14o->f02 % 5)) {
            local_28f = (S_0051B31A_m28 *)(func_005BEBC0((int)func_0051BE49) * 32 + (int)&D_00BECDC8[0].f00);
            local_28f->f04 = local_14o->f04;
            local_28f->f06 = local_14o->f06 - local_14o->f02 * 30;
            local_28f->f08 = local_14o->f08;
            local_28f->f14 = func_00662033(local_14o->f0C - local_14o->f04, local_14o->f10 - local_14o->f08);
            local_28f->f0C = (local_14o->f0C - local_14o->f04) / 15;
            local_28f->f0E = (local_14o->f0E - local_14o->f06) / 15;
            local_28f->f10 = (local_14o->f10 - local_14o->f08) / 15;
            local_28f->f1A = 50;
            func_00430CA2(130, local_14o->f1E, 64);
        }
        if (local_14o->f02 == 50) {
            func_005C00C8(local_14o->f1C);
        }
        if (local_14o->f02 == 20) {
            local_28f = (S_0051B31A_m28 *)(func_005BEBC0((int)func_0051B98A) * 32 + (int)&D_00BECDC8[0].f00);
            local_28f->f04 = local_14o->f0C;
            local_28f->f06 = 0;
            local_28f->f08 = local_14o->f10;
            local_28f->f18 = 0;
            local_28f = (S_0051B31A_m28 *)(func_005BEBC0((int)func_0051B867) * 32 + (int)&D_00BECDC8[0].f00);
            local_28f->f04 = local_14o->f0C;
            local_28f->f06 = 0xfed4;
            local_28f->f08 = local_14o->f10;
            for (local_20c = 0; local_20c < 20; local_20c++) {
                local_28f = (S_0051B31A_m28 *)(func_005BEBC0((int)func_0051B5ED) * 32 + (int)&D_00BECDC8[0].f00);
                local_28f->f04 = local_14o->f0C;
                local_28f->f08 = local_14o->f10;
                local_28f->f06 = 0;
                func_005D2F8C(-250, 100, (P_00BADF18 *)((int)local_28f + 12));
                local_28f->f18 = rand() % 7;
            }
            func_00430CA2(374, local_14o->f1C, 64);
        }
        local_14o->f02++;
        if (local_14o->f02 == 60) {
            local_14o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051B5ED ff7 func_0051B5ED */
void func_0051B5ED(void)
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
    S_0051B5ED_m4 *local_4i;

    local_4i = (S_0051B5ED_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890FA8 = func_00688985(6, D_00B4BF0C);
    D_00890FAC = func_00688945(6, D_00B4BF0C);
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
    D_00890FB4 = local_4i->f18;
    D_00890FB3 = local_30g - 8 ? 46 : 44;
    D_00890FB2 = local_30g * 16;
    D_00890FB1 = D_00890FB2;
    D_00890FB0 = D_00890FB1;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00890FA8, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x0051B867 ff7 func_0051B867 */
void func_0051B867(void)
{
    int local_58j[4];
    int local_48h[2];
    int local_40f[2];
    int unused_38;
    S_0051B867_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0051B867_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890FB8 = func_00688905(1, D_00B4BF0C);
    func_0066239E((P_00B3F1F0 *)D_00B4BF10, (S_00663133_8 *)(int)local_58j);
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
    D_00890FC2 = local_34e->f02 * 256;
    D_00B4BF00 = func_005D1B14((S_005D1B14_8 *)&D_00890FB8, D_00BD27D8 + 112, 12, D_00B4BF00);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 15) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051B98A ff7 func_0051B98A */
void func_0051B98A(void)
{
    int unused_90p;
    s16 local_8Cl[2];
    s16 local_88f;
    int unused_84m[3];
    int local_78d[4];
    int local_68f[2];
    int local_60f[2];
    S_0051B98A_m58 *local_58c;
    s16 local_54d;
    int unused_50m[2];
    S_0051B98A_m48 *local_48b;
    s16 local_44;
    int local_40p[8];
    s16 local_20a;
    int unused_1Cm[3];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_48b = (S_0051B98A_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8Cl[1] = local_48b->f02 * 64;
    local_88f = 0;
    local_8Cl[0] = local_88f;
    func_0066239E((P_00B3F1F0 *)(int)local_8Cl, (S_00663133_8 *)(int)local_78d);
    local_8i = local_48b->f02 * 300 + 0x1000;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_78d, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_68f + 2) = local_48b->f04;
    *(int *)((char *)local_68f + 6) = local_48b->f06;
    *(int *)((char *)local_60f + 2) = local_48b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_78d, (S_00660E0B_8 *)(int)local_40p);
    func_00663133((S_00663133_8 *)(int)local_40p);
    func_006631C7((S_00660E0B_8 *)(int)local_40p);
    D_00890FCC = 40;
    D_00890FD2 = D_00B4BF04 * 8;
    D_00890FC8 = func_00688905(2, D_00B4BF0C);
    D_00B4BF00 = func_005D1B14((S_005D1B14_8 *)&D_00890FC8, D_00BD27D8 + 112, 12, D_00B4BF00);
    D_00890FCC = 168;
    D_00890FC8 = func_00688905(3, D_00B4BF0C);
    D_00890FD2 = 0x1000 - D_00B4BF04 * 512;
    D_00B4BF00 = func_005D1B14((S_005D1B14_8 *)&D_00890FC8, D_00BD27D8 + 112, 12, D_00B4BF00);
    local_8Cl[1] = -local_48b->f02 * 64;
    local_88f = 0;
    local_8Cl[0] = local_88f;
    func_0066239E((P_00B3F1F0 *)(int)local_8Cl, (S_00663133_8 *)(int)local_78d);
    local_8i = local_48b->f02 * 280 + 0x800;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_78d, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_68f + 2) = local_48b->f04;
    *(int *)((char *)local_68f + 6) = local_48b->f06;
    *(int *)((char *)local_60f + 2) = local_48b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_78d, (S_00660E0B_8 *)(int)local_40p);
    func_00663133((S_00663133_8 *)(int)local_40p);
    func_006631C7((S_00660E0B_8 *)(int)local_40p);
    D_00890FCC = 40;
    D_00890FD2 = D_00B4BF04 * 8;
    D_00890FC8 = func_00688905(2, D_00B4BF0C);
    D_00B4BF00 = func_005D1B14((S_005D1B14_8 *)&D_00890FC8, D_00BD27D8 + 112, 12, D_00B4BF00);
    if (D_00DB2454) {
    } else {
        if (local_48b->f02 < 22) {
            local_44 = local_48b->f02 * 80;
            for (local_54d = 0; local_54d < 6; local_54d++) {
                local_20a = rand() % 0x1000;
                local_58c = (S_0051B98A_m58 *)(func_005BED02((int)func_0051BD78) * 32 + (int)&D_00BEDA50[0].f00);
                local_58c->f04 = local_48b->f04 + (func_00661FBD(local_20a) * local_44 >> 12);
                local_58c->f08 = local_48b->f08 + (func_00661FF8(local_20a) * local_44 >> 12);
                local_58c->f06 = 0xff6a;
                local_58c->f18 = 2;
            }
        }
        D_00BEC852 += local_48b->f02 % 2 * 16 - 8;
        if (local_48b->f02 > 14) {
            D_00B4BF04--;
        }
        local_48b->f02++;
        if (local_48b->f02 == 30) {
            local_48b->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051BD78 ff7 func_0051BD78 */
void func_0051BD78(void)
{
    S_0051BD78_m4 *local_4i;

    local_4i = (S_0051BD78_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00890F98 = func_00688985(7, D_00B4BF0C);
    D_00890F9C = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2800, 0);
    D_00890FA4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00890F98, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_00890F98) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00890F98->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051BE49 ff7 func_0051BE49 */
void func_0051BE49(void)
{
    int local_84h;
    s16 local_80j[2];
    s16 local_7Cj;
    s16 local_78g[2];
    s16 local_74h;
    S_00669EEE_m64 *local_70e;
    int local_6Ci;
    int local_68[4];
    int local_58d[2];
    int local_50d[2];
    int unused_48m;
    s16 local_44b;
    int local_40p;
    s16 local_3Cd;
    s16 local_38p;
    S_0051BE49_m34 *local_34n;
    int unused_30i;
    int local_2Co[9];
    s16 local_8i[2];
    s16 local_4i;

    local_34n = (S_0051BE49_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890FE8 = func_00688905(0, D_00B4BF0C);
    D_00890FF8 = func_00688985(4, D_00B4BF0C);
    D_00890FFC = func_00688945(4, D_00B4BF0C);
    D_00891008 = func_00688985(5, D_00B4BF0C);
    D_0089100C = func_00688945(5, D_00B4BF0C);
    local_80j[0] = 0xfc00;
    local_80j[1] = 0xfc00;
    local_7Cj = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_80j, (S_00663133_8 *)(int)local_68);
    func_0066217C(local_34n->f14, (S_005D2B8F_C *)(int)local_68);
    func_00662E50((S_005D2B8F_C *)(int)local_68, (P_00A97BB4 *)D_00890FD8);
    *(int *)((char *)local_58d + 2) = local_34n->f04;
    *(int *)((char *)local_58d + 6) = local_34n->f06;
    *(int *)((char *)local_50d + 2) = local_34n->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_68, (S_00660E0B_8 *)(int)local_2Co);
    func_00663133((S_00663133_8 *)(int)local_2Co);
    func_006631C7((S_00660E0B_8 *)(int)local_2Co);
    D_00B4BF00 = func_005D1B14((S_005D1B14_8 *)&D_00890FE8, D_00BD27D8 + 112, 12, D_00B4BF00);
    local_80j[1] = local_34n->f14;
    local_7Cj = 0;
    local_80j[0] = local_7Cj;
    local_78g[1] = 0;
    local_78g[0] = local_78g[1];
    local_74h = 0xff9c;
    func_00662598((P_009E5084 *)(int)local_80j, (S_005D2B8F_C *)(int)local_68);
    *(int *)((char *)local_58d + 2) = local_34n->f04;
    *(int *)((char *)local_58d + 6) = local_34n->f06;
    *(int *)((char *)local_50d + 2) = local_34n->f08;
    func_00663133((S_00663133_8 *)(int)local_68);
    func_006631C7((S_00660E0B_8 *)(int)local_68);
    func_00662A63((P_009E5084 *)(int)local_78g, (S_00662A63_C *)(int)local_78g, (int *)(int)&local_84h);
    func_005D2AB4((P_009E5084 *)(int)local_78g, 0x2000, 0);
    D_00891004 = local_34n->f02 % D_00890FF8->f00->f04;
    D_00B4BF00 = func_005D1F6B((S_005D1F6B_8 *)&D_00890FF8, D_00BD27D8 + 112, 12, D_00B4BF00);
    if (local_34n->f02 >= 6) {
        local_8i[0] = local_78g[0];
        local_8i[1] = local_78g[1];
        local_4i = local_74h;
        local_3Cd = -func_00661FF8(local_34n->f14) * (local_34n->f02 % 2 * 80 + 80) >> 12;
        local_38p = -func_00661FBD(local_34n->f14) * (local_34n->f02 % 2 * 80 + 80) >> 12;
        for (local_44b = 0; local_44b < 12; local_44b++) {
            func_005D2AB4((P_009E5084 *)(int)local_8i, 0x2000, 0);
            D_00891014 = local_44b >> 1;
            D_00B4BF00 = func_005D1F6B((S_005D1F6B_8 *)&D_00891008, D_00BD27D8 + 112, 12, D_00B4BF00);
            local_8i[0] += local_3Cd;
            local_4i += local_38p;
        }
    }
    if (D_00DB2454) {
    } else {
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        for (local_44b = 0; local_44b < 10; local_44b++) {
            local_8i[0] = local_78g[0] + rand() % 400 + (-200);
            local_8i[1] = local_78g[1] + rand() % 400 + (-200);
            local_4i = local_74h + rand() % 400 + (-200);
            local_70e = (S_00669EEE_m64 *)D_00B4BF00;
            local_70e->f00 = local_70e->f00 & 0xffffff | 0x2000000;
            local_70e->f07 = 104;
            local_70e->f07 = 106;
            local_6Ci = func_00667605((P_00A9D7E0 *)(int)local_8i, (int)&local_40p, (int *)(int)&local_84h);
            if (local_6Ci > 0) {
                local_70e->f04 = 128;
                local_70e->f05 = 64;
                local_70e->f06 = 32;
                func_00669EEE(local_70e);
            }
        }
        if (local_34n->f02 < 6) {
            local_34n->f04 += local_34n->f0C >> 2;
            local_34n->f06 += (local_34n->f0E >> 2) + local_34n->f1A;
            local_34n->f08 += local_34n->f10 >> 2;
            local_34n->f1A -= 5;
        }
        if (local_34n->f02 >= 6) {
            local_34n->f04 += local_34n->f0C;
            local_34n->f06 += local_34n->f0E - 10;
            local_34n->f08 += local_34n->f10;
        }
        local_34n->f02++;
        if (local_34n->f02 == 20) {
            local_34n->f00 = 0xffff;
        }
    }
}
