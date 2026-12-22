#include "game.h"

/* @draft 0x005237C0 ff7 func_005237C0 */
void func_005237C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4F408) {
        local_E4o = 8;
        local_4i = (S_00428FFC_mC *)D_00894150;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/HAKUGEK1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4F408, local_18e);
    }
}

/* @draft 0x00523850 ff7 func_00523850 */
void func_00523850(int arg0, int arg1)
{
    func_00523865(arg0, arg1);
}

/* @draft 0x00523865 ff7 func_00523865 */
void func_00523865(int arg0, int arg1)
{
    func_005237C0();
    func_005BFCAE(arg0, arg1, 4, (int)func_00523886);
}

/* @draft 0x00523886 ff7 func_00523886 */
void func_00523886(int arg0, int arg1)
{
    S_00523886_m4 *local_4i;

    local_4i = (S_00523886_m4 *)(func_005BEBC0((int)func_00523918) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
    func_00430CA2(20, arg1, 0);
}

/* @draft 0x00523918 ff7 func_00523918 */
void func_00523918(void)
{
    int unused_50d[3];
    s16 local_44g[2];
    s16 local_40f;
    int unused_3Cd[8];
    S_00523918_m1C *local_1Ch;
    s16 local_18b;
    int unused_14;
    s16 local_10a;
    s16 local_Cj;
    S_00523918_m8 *local_8h;
    int unused_4m;

    local_8h = (S_00523918_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8h->f02) {
            local_Cj = func_00662033(local_8h->f0C - local_8h->f04, local_8h->f10 - local_8h->f08);
            local_1Ch = (S_00523918_m1C *)(func_005BEBC0((int)func_00523CF5) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_8h->f1E, D_00BD2828[local_8h->f1E].f36, (P_00BADF18 *)((int)local_1Ch + 4));
            local_1Ch->f0C = 0;
            local_1Ch->f0E = local_Cj + 0x400;
            local_1Ch->f10 = 0xfe00;
            local_1Ch = (S_00523918_m1C *)(func_005BEBC0((int)func_00523CF5) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_8h->f1E, D_00BD2828[local_8h->f1E].f37, (P_00BADF18 *)((int)local_1Ch + 4));
            local_1Ch->f0C = 0;
            local_1Ch->f0E = local_Cj + 0x400;
            local_1Ch->f10 = 0xfe00;
        }
        if (local_8h->f02 == 20) {
            for (local_10a = 0; local_10a < 2; local_10a++) {
                local_44g[0] = local_8h->f0C + (func_00661FBD(local_10a * 0x800 + 512) * 800 >> 12);
                local_44g[1] = local_8h->f0E;
                local_40f = local_8h->f10 + (func_00661FF8(local_10a * 0x800 + 512) * 800 >> 12);
                for (local_18b = 0; local_18b < 24; local_18b++) {
                    local_1Ch = (S_00523918_m1C *)(func_005BEBC0((int)func_00523E8C) * 32 + (int)&D_00BECDC8[0].f00);
                    local_1Ch->f04 = local_44g[0] + rand() % 400 + (-200);
                    local_1Ch->f08 = local_40f + rand() % 400 + (-200);
                    local_1Ch->f06 = 0;
                    func_005D2F8C(-300, 50, (P_00BADF18 *)((int)local_1Ch + 12));
                    local_1Ch->f16 = rand() % 9;
                }
                local_1Ch = (S_00523918_m1C *)(func_005BEBC0((int)func_0052428D) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ch->f04 = local_44g[0];
                local_1Ch->f06 = 0;
                local_1Ch->f08 = local_40f;
                for (local_18b = 0; local_18b < 5; local_18b++) {
                    local_1Ch = (S_00523918_m1C *)(func_005BEBC0((int)func_0052410B) * 32 + (int)&D_00BECDC8[0].f00);
                    local_1Ch->f04 = local_44g[0];
                    local_1Ch->f06 = local_44g[1];
                    local_1Ch->f08 = local_40f;
                    local_1Ch->f06 = -(4 - local_18b) * 80;
                    local_1Ch->f18 = D_00894230[local_18b];
                    local_1Ch->f0E = -(4 - local_18b) * 10;
                    local_1Ch->f14 = rand() % 0x1000;
                }
            }
            func_00430CA2(250, local_8h->f1C, 0);
        }
        if (local_8h->f02 == 35) {
            func_005C00C8(local_8h->f1C);
        }
        local_8h->f02++;
        if (local_8h->f02 == 45) {
            local_8h->f00 = 0xffff;
        }
    }
}

/* @draft 0x00523CF5 ff7 func_00523CF5 */
void func_00523CF5(void)
{
    int local_4Cm[8];
    s16 local_2Cl[2];
    s16 local_28g;
    s16 local_24e;
    int unused_20n;
    s16 local_1Cc[8];
    s16 local_Ci;
    int local_8h;
    S_00523CF5_m4 *local_4i;

    local_4i = (S_00523CF5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008941F0 = func_00688985(7, D_00B4F408);
    D_008941F4 = func_00688945(7, D_00B4F408);
    for (local_Ci = 0; local_Ci < 3; local_Ci++) {
        *(s16 *)((char *)&local_28g + local_Ci * 6) = 0;
        *(s16 *)((char *)local_2Cl + local_Ci * 6 + 2) = 0;
        *(s16 *)((char *)local_2Cl + local_Ci * 6) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cc + 2), (int *)(int)&local_8h);
    local_1Cc[0] = 0x3000;
    local_24e = local_1Cc[0];
    local_2Cl[0] = local_24e;
    func_006619F6((S_00663133_8 *)(int)local_2Cl, (S_005D2B8F_C *)D_00BEE1E0);
    func_00662598((P_009E5084 *)((int)local_4i + 12), (S_005D2B8F_C *)(int)local_4Cm);
    func_006619F6((S_00663133_8 *)(int)local_2Cl, (S_005D2B8F_C *)(int)local_4Cm);
    func_00663133((S_00663133_8 *)(int)local_2Cl);
    func_006631C7((S_00660E0B_8 *)(int)local_2Cl);
    D_008941FC = local_4i->f02;
    D_00B4F404 = func_005D1F6B((S_005D1F6B_8 *)&D_008941F0, D_00BD27D8 + 112, 12, D_00B4F404);
    if (!D_00DB2454 && D_008941F0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008941F0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00523E8C ff7 func_00523E8C */
void func_00523E8C(void)
{
    s16 local_64j[2];
    s16 local_60g;
    int local_5Ck[8];
    s16 local_3Ci;
    s16 local_38f;
    s16 local_34[2];
    s16 local_30e;
    s16 local_2Ce;
    s16 local_28c[8];
    int local_18p;
    int local_14a;
    int local_10n;
    s16 local_Cj;
    int local_8h;
    S_00523E8C_m4 *local_4i;

    local_4i = (S_00523E8C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18p = 6;
    local_14a = 6;
    local_10n = 5;
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_2Ce + local_Cj * 2) = 0;
        local_34[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_38f + local_Cj * 2) = 0;
    }
    local_3Ci = local_4i->f02 < 12 ? 8 : 20 - local_4i->f02;
    local_64j[1] = 0;
    local_64j[0] = local_64j[1];
    local_60g = local_4i->f14;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_28c + 2), (int *)(int)&local_8h);
    local_28c[0] = 0x2000;
    local_30e = local_28c[0];
    local_38f = local_30e;
    func_00662598((P_009E5084 *)(int)local_64j, (S_005D2B8F_C *)(int)local_5Ck);
    func_006619F6((S_00663133_8 *)(int)&local_38f, (S_005D2B8F_C *)(int)local_5Ck);
    func_00663133((S_00663133_8 *)(int)&local_38f);
    func_006631C7((S_00660E0B_8 *)(int)&local_38f);
    D_0089420C = local_4i->f16 % 3;
    D_00894200 = func_00688985(*(int *)((char *)&local_18p + (local_4i->f16 / 3) * 4), D_00B4F408);
    D_00894204 = func_00688945(*(int *)((char *)&local_18p + (local_4i->f16 / 3) * 4), D_00B4F408);
    D_0089420A = local_3Ci * 16;
    D_00894209 = D_0089420A;
    D_00894208 = D_00894209;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00894200, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E += 20;
        local_4i->f14 += 512;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052410B ff7 func_0052410B */
void func_0052410B(void)
{
    s16 local_5Cm[2];
    s16 local_58;
    int local_54e[4];
    int local_44f[2];
    int local_3Ch[2];
    S_0052410B_m34 *local_34b;
    int local_30p[8];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34b = (S_0052410B_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894210 = func_00688905(3, D_00B4F408);
    local_58 = 0;
    local_5Cm[0] = local_58;
    local_5Cm[1] = local_34b->f14;
    func_00662598((P_009E5084 *)(int)local_5Cm, (S_005D2B8F_C *)(int)local_54e);
    local_Cj = 0x1000;
    local_8h = local_34b->f18;
    local_10a = local_8h;
    func_00662E50((S_005D2B8F_C *)(int)local_54e, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_44f + 2) = local_34b->f04;
    *(int *)((char *)local_44f + 6) = local_34b->f06;
    *(int *)((char *)local_3Ch + 2) = local_34b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54e, (S_00660E0B_8 *)(int)local_30p);
    func_00663133((S_00663133_8 *)(int)local_30p);
    func_006631C7((S_00660E0B_8 *)(int)local_30p);
    func_00662E1F(0, 0, 0);
    D_0089421A = local_34b->f02 * 200;
    D_00B4F404 = func_005D1B14((S_005D1B14_8 *)&D_00894210, D_00BD27D8 + 112, 12, D_00B4F404);
    if (D_00DB2454) {
    } else {
        local_34b->f18 += 512;
        local_34b->f14 += 128;
        local_34b->f06 += local_34b->f0E;
        local_34b->f02++;
        if (local_34b->f02 == 20) {
            local_34b->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052428D ff7 func_0052428D */
void func_0052428D(void)
{
    s16 local_5Cm[2];
    s16 local_58;
    int local_54e[4];
    int local_44f[2];
    int local_3Ch[2];
    S_0052428D_m34 *local_34b;
    int local_30p[8];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34b = (S_0052428D_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_58 = 0;
    local_5Cm[0] = local_58;
    local_5Cm[1] = local_34b->f02 * 64;
    func_00662598((P_009E5084 *)(int)local_5Cm, (S_005D2B8F_C *)(int)local_54e);
    local_8h = local_34b->f02 * 240 + 0x600;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_54e, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_44f + 2) = local_34b->f04;
    *(int *)((char *)local_44f + 6) = 0;
    *(int *)((char *)local_3Ch + 2) = local_34b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54e, (S_00660E0B_8 *)(int)local_30p);
    func_00663133((S_00663133_8 *)(int)local_30p);
    func_006631C7((S_00660E0B_8 *)(int)local_30p);
    func_00662E1F(0, 0, 0);
    D_00894224 = 40;
    D_00894220 = func_00688905(0, D_00B4F408);
    D_0089422A = 128 - local_34b->f02 * 6;
    D_00B4F404 = func_005D1B14((S_005D1B14_8 *)&D_00894220, D_00BD27D8 + 112, 12, D_00B4F404);
    func_00662598((P_009E5084 *)(int)local_5Cm, (S_005D2B8F_C *)(int)local_54e);
    local_8h = local_34b->f02 * 320 + 0x800;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_54e, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_44f + 2) = local_34b->f04;
    *(int *)((char *)local_44f + 6) = 0;
    *(int *)((char *)local_3Ch + 2) = local_34b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54e, (S_00660E0B_8 *)(int)local_30p);
    func_00663133((S_00663133_8 *)(int)local_30p);
    func_006631C7((S_00660E0B_8 *)(int)local_30p);
    D_00894224 = 40;
    D_00894220 = func_00688905(2, D_00B4F408);
    D_0089422A = 128 - local_34b->f02 * 6;
    D_00B4F404 = func_005D1B14((S_005D1B14_8 *)&D_00894220, D_00BD27D8 + 112, 12, D_00B4F404);
    func_00662598((P_009E5084 *)(int)local_5Cm, (S_005D2B8F_C *)(int)local_54e);
    local_8h = local_34b->f02 * 240 + 0x600;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_54e, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_44f + 2) = local_34b->f04;
    *(int *)((char *)local_44f + 6) = 0;
    *(int *)((char *)local_3Ch + 2) = local_34b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54e, (S_00660E0B_8 *)(int)local_30p);
    func_00663133((S_00663133_8 *)(int)local_30p);
    func_006631C7((S_00660E0B_8 *)(int)local_30p);
    D_00894224 = 168;
    D_00894220 = func_00688905(1, D_00B4F408);
    D_0089422A = local_34b->f02 * 48 + 0xc00;
    D_00B4F404 = func_005D1B14((S_005D1B14_8 *)&D_00894220, D_00BD27D8 + 112, 12, D_00B4F404);
    D_00894224 = 168;
    D_00894220 = func_00688905(4, D_00B4F408);
    D_0089422A = local_34b->f02 * 96;
    D_00B4F404 = func_005D1B14((S_005D1B14_8 *)&D_00894220, D_00BD27D8 + 112, 12, D_00B4F404);
    if (D_00DB2454) {
    } else {
        local_34b->f02++;
        if (local_34b->f02 == 20) {
            local_34b->f00 = 0xffff;
        }
    }
}
