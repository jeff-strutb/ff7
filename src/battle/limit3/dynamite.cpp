#include "game.h"

/* @draft 0x004B5090 ff7 func_004B5090 */
void func_004B5090(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE32E0) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_007FFBE0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT3/DYNAMITE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE32E0, local_18e);
    }
}

/* @draft 0x004B5120 ff7 func_004B5120 */
int func_004B5120(int arg0, int arg1)
{
    func_004B5090();
    D_00AE32C8 = 0;
    D_00AE32CA = 0xff4c;
    D_00AE32CC = 0;
    D_00AE32D8 = 0;
    D_00AE32DA = 0;
    D_00AE32DC = 80;
    D_00AE32D0 = (S_0044246C_m50 *)D_00D7FB00;
    func_004B52FD(arg0, arg1);
    return 0;
}

/* @draft 0x004B517C ff7 func_004B517C */
void func_004B517C(int arg0, int arg1, S_004B517C_10 *arg2)
{
    float local_18;
    S_00428FFC_mC *local_14g;
    int unused_10o;
    int local_Cg;
    int local_8g;
    S_00428FFC_mC *local_4i;

    arg1--;
    arg2->f00 = 0;
    arg2->f02 = 0;
    arg2->f04 = 0;
    local_8g = D_00BD2828[arg0].fBA0;
    local_4i = (S_00428FFC_mC *)D_00BD2828[arg0].fBA8;
    if (local_4i) {
        local_14g = 0;
        local_Cg = D_00BD2828[arg0].fBA4;
        if (D_00BD2828[arg0].f1AC4) {
            if (local_Cg >= 0 && local_Cg < *(int *)((char *)local_4i + 16)) {
                local_14g = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_4i + 20) + local_Cg * 4);
            }
        } else if (local_Cg >= 0 && local_Cg < *(int *)((char *)local_4i + 8)) {
            local_14g = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_4i + 12) + local_Cg * 4);
        }
        if (local_14g) {
            *(int *)&local_18 = *(int *)((char *)*(int *)((char *)*(int *)((char *)local_14g + 20) + D_00BD2828[arg0].fBA0 * 8 + 4) + arg1 * 12);
            arg2->f00 = (int)(local_18 * 11.377778f);
            *(int *)&local_18 = *(int *)((char *)*(int *)((char *)*(int *)((char *)local_14g + 20) + D_00BD2828[arg0].fBA0 * 8 + 4) + arg1 * 12 + 4);
            arg2->f02 = (int)(local_18 * 11.377778f);
            *(int *)&local_18 = *(int *)((char *)*(int *)((char *)*(int *)((char *)local_14g + 20) + D_00BD2828[arg0].fBA0 * 8 + 4) + arg1 * 12 + 8);
            arg2->f04 = (int)(local_18 * 11.377778f);
        }
    }
}

/* @draft 0x004B52FD ff7 func_004B52FD */
void func_004B52FD(int arg0, int arg1)
{
    S_004B52FD_m4 *local_4i;

    D_00AE32D4 = arg0;
    local_4i = (S_004B52FD_m4 *)(func_005BEBC0((int)func_004B5349) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(arg0, (S_005BFE39_C *)((int)local_4i + 12));
    local_4i->f1E = arg1;
}

/* @draft 0x004B5349 ff7 func_004B5349 */
void func_004B5349(void)
{
    S_004B5349_m10 *local_10i;
    int unused_Ch;
    s16 local_8e;
    S_004B5349_m4 *local_4i;

    local_4i = (S_004B5349_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_0073BEB3(278, 0);
            func_0073BEB3(250, 0);
        }
        if (local_4i->f02 == 17) {
            local_10i = (S_004B5349_m10 *)(func_005BEBC0((int)func_004B5B53) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f1E = local_4i->f1E;
        }
        if (local_4i->f02 == 42) {
            func_00430CA2(278, local_4i->f1E, 64);
        }
        if (local_4i->f02 == 70) {
            local_10i = (S_004B5349_m10 *)(func_005BEBC0((int)func_004B564A) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_4i->f1E, D_00BD2828[local_4i->f1E].f34, (P_00BADF18 *)((int)local_10i + 4));
            local_10i->f14 = func_00662033(local_4i->f0C - local_10i->f04, local_4i->f10 - local_10i->f08);
            local_10i->f0C = (local_4i->f0C - local_10i->f04) / 20;
            local_10i->f0E = 0xff38;
            local_10i->f10 = (local_4i->f10 - local_10i->f08) / 20;
        }
        if (local_4i->f02 == 110) {
            for (local_8e = 0; local_8e < 10; local_8e++) {
                if (D_00AE32D4 & 1 << local_8e) {
                    func_005C00C8(local_8e);
                }
            }
        }
        if (local_4i->f02 == 90) {
            local_10i = (S_004B5349_m10 *)(func_005BEBC0((int)func_004B60CA) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f04 = local_4i->f0C;
            local_10i->f06 = 0;
            local_10i->f08 = local_4i->f10;
            for (local_8e = 0; local_8e < 20; local_8e++) {
                local_10i = (S_004B5349_m10 *)(func_005BEBC0((int)func_004B5E50) * 32 + (int)&D_00BECDC8[0].f00);
                local_10i->f04 = local_4i->f0C;
                local_10i->f08 = local_4i->f10;
                local_10i->f06 = 0;
                func_005D2F8C(-300, 50, (P_00BADF18 *)((int)local_10i + 12));
                local_10i->f1A = rand() % 3;
            }
            func_00430CA2(250, -1, 64);
        }
        local_4i->f02++;
        if (local_4i->f02 == 120) {
            local_4i->f00 = 0xffff;
            func_0073BF7B(278, 15);
            func_0073BF7B(250, 15);
        }
    }
}

/* @draft 0x004B564A ff7 func_004B564A */
void func_004B564A(void)
{
    int local_68g[4];
    int local_58e[2];
    int local_50c[2];
    int unused_48l;
    S_004B564A_m44 *local_44p;
    int unused_40h[8];
    int local_20m[8];

    local_44p = (S_004B564A_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FFC30 = func_00688905(0, D_00AE32E0);
    D_00AE32EC = -local_44p->f02 * 512;
    D_00AE32EA = local_44p->f14 + 0x400;
    func_0066239E((P_00B3F1F0 *)D_00AE32E8, (S_00663133_8 *)(int)local_68g);
    func_00662E50((S_005D2B8F_C *)(int)local_68g, (P_00A97BB4 *)D_007FFC20);
    *(int *)((char *)local_58e + 2) = local_44p->f04;
    *(int *)((char *)local_58e + 6) = local_44p->f06;
    *(int *)((char *)local_50c + 2) = local_44p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_68g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00AE32D0 = func_005D1B14((S_005D1B14_8 *)&D_007FFC30, D_00BD27D8 + 112, 12, D_00AE32D0);
    func_004B57DB((S_004B57DB_8 *)((int)local_44p + 4), (P_00B3F1F0 *)D_00AE32E8, 0);
    if (D_00DB2454) {
    } else {
        local_44p->f04 += local_44p->f0C;
        local_44p->f06 += local_44p->f0E;
        local_44p->f08 += local_44p->f10;
        local_44p->f0E += 20;
        local_44p->f02++;
        if (local_44p->f02 == 20) {
            local_44p->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B57DB ff7 func_004B57DB */
void func_004B57DB(S_004B57DB_8 *arg0, P_00B3F1F0 *arg1, s16 arg2)
{
    u8 local_5Cm[4];
    s16 local_58[2];
    s16 local_54h;
    s16 local_50e[2];
    s16 local_4Ci;
    int local_48c;
    S_00669EEE_m64 *local_44d;
    int local_40b[4];
    int local_30c[2];
    int local_28p[2];
    int local_20a;
    s16 local_1Ca;
    int local_18o[3];
    int local_Ck[2];
    S_004B57DB_m4 *local_4i;

    func_0066239E(arg1, (S_00663133_8 *)(int)local_40b);
    func_0066217C(arg2, (S_005D2B8F_C *)(int)local_40b);
    *(int *)((char *)local_30c + 2) = arg0->f00;
    *(int *)((char *)local_30c + 6) = arg0->f02;
    *(int *)((char *)local_28p + 2) = arg0->f04;
    func_00663133((S_00663133_8 *)(int)local_40b);
    func_006631C7((S_00660E0B_8 *)(int)local_40b);
    func_00666D40();
    func_00662A63((P_009E5084 *)&D_00AE32C8, (S_00662A63_C *)(int)local_50e, (int *)(int)&local_48c);
    for (local_1Ca = 0; local_1Ca < 10; local_1Ca++) {
        local_58[0] = rand() % 0x1000;
        local_58[1] = rand() % 0x1000;
        local_54h = 0;
        func_00662598((P_009E5084 *)(int)local_58, (S_005D2B8F_C *)(int)local_40b);
        *(int *)((char *)local_30c + 2) = local_50e[0];
        *(int *)((char *)local_30c + 6) = local_50e[1];
        *(int *)((char *)local_28p + 2) = local_4Ci;
        func_00663133((S_00663133_8 *)(int)local_40b);
        func_006631C7((S_00660E0B_8 *)(int)local_40b);
        func_00666D40();
        D_00AE32DC = rand() % 100 + 100;
        func_00662A63((P_009E5084 *)&D_00AE32D8, (S_00662A63_C *)(int)local_Ck, (int *)(int)&local_48c);
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        local_4i = (S_004B57DB_m4 *)D_00AE32D0;
        local_4i->f00 = local_4i->f00 & 0xffffff | 0x4000000;
        local_4i->f07 = 80;
        if (1) {
            local_4i->f07 = local_4i->f07 | 2;
            local_5Cm[3] = local_4i->f07;
        } else {
            local_4i->f07 = local_4i->f07 & ~0x2;
            local_5Cm[3] = local_4i->f07;
        }
        local_20a = func_00667605((P_00A9D7E0 *)(int)local_50e, (int)local_18o, (int *)(int)&local_48c);
        if (local_20a > 0) {
            local_4i->f0E = 0;
            local_4i->f06 = 0;
            local_4i->f05 = 0;
            local_4i->f04 = 0;
            local_4i->f0D = 64;
            local_4i->f0C = 128;
            func_0066762B((S_00667052_8 *)(int)local_Ck, (int)local_18o, (int *)(int)&local_48c);
            func_00669EEE((S_00669EEE_m64 *)local_4i);
        }
        local_58[0] = rand() % 0x1000;
        local_58[1] = rand() % 0x1000;
        local_54h = 0;
        func_00662598((P_009E5084 *)(int)local_58, (S_005D2B8F_C *)(int)local_40b);
        func_00663133((S_00663133_8 *)(int)local_40b);
        func_006631C7((S_00660E0B_8 *)(int)local_40b);
        func_00666D40();
        D_00AE32DC = rand() % 100 + 100;
        func_00662A63((P_009E5084 *)&D_00AE32D8, (S_00662A63_C *)(int)local_Ck, (int *)(int)&local_48c);
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        local_44d = (S_00669EEE_m64 *)D_00AE32D0;
        local_44d->f00 = local_44d->f00 & 0xffffff | 0x2000000;
        local_44d->f07 = 104;
        if (1) {
            local_44d->f07 = local_44d->f07 | 2;
            local_5Cm[2] = local_44d->f07;
        } else {
            local_44d->f07 = local_44d->f07 & ~0x2;
            local_5Cm[2] = local_44d->f07;
        }
        local_20a = func_00667605((P_00A9D7E0 *)(int)local_Ck, (int)local_18o, (int *)(int)&local_48c);
        if (local_20a > 0) {
            local_44d->f04 = 128;
            local_44d->f05 = 64;
            local_44d->f06 = 0;
            func_00669EEE(local_44d);
        }
    }
}

/* @draft 0x004B5B53 ff7 func_004B5B53 */
void func_004B5B53(void)
{
    int local_98h;
    s16 local_94i[2];
    s16 local_90f;
    s16 local_8Cj[2];
    s16 local_88d;
    s16 local_84e[2];
    s16 local_80;
    int unused_7Cl;
    int local_78p[4];
    int local_68b[2];
    int local_60o[2];
    int unused_58j[3];
    S_004B5B53_m4C *local_4Cp;
    int unused_48h[9];
    int local_24l[8];
    s16 local_4i;

    local_4Cp = (S_004B5B53_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FFC50 = func_00688905(0, D_00AE32E0);
    func_005D2D70(local_4Cp->f1E, D_00BD2828[local_4Cp->f1E].f31, (P_00BADF18 *)(int)local_84e);
    local_94i[0] = *(s16 *)((char *)D_00BD2828 + local_4Cp->f1E * 6892 + D_00BD2828[local_4Cp->f1E].f31 * 52 + 402);
    local_94i[1] = *(s16 *)((char *)D_00BD2828 + local_4Cp->f1E * 6892 + D_00BD2828[local_4Cp->f1E].f31 * 52 + 404);
    local_90f = *(s16 *)((char *)D_00BD2828 + local_4Cp->f1E * 6892 + D_00BD2828[local_4Cp->f1E].f31 * 52 + 406);
    local_4i = D_00BD2828[local_4Cp->f1E].f160;
    func_004B517C(local_4Cp->f1E, D_00BD2828[local_4Cp->f1E].f31, (S_004B517C_10 *)(int)local_94i);
    func_0066239E((P_00B3F1F0 *)(int)local_94i, (S_00663133_8 *)(int)local_78p);
    func_0066217C(local_4i, (S_005D2B8F_C *)(int)local_78p);
    local_8Cj[0] = 20;
    local_8Cj[1] = 0xffce;
    local_88d = 0xffe2;
    *(int *)((char *)local_68b + 2) = local_84e[0];
    *(int *)((char *)local_68b + 6) = local_84e[1];
    *(int *)((char *)local_60o + 2) = local_80;
    func_00663133((S_00663133_8 *)(int)local_78p);
    func_006631C7((S_00660E0B_8 *)(int)local_78p);
    func_00662A63((P_009E5084 *)(int)local_8Cj, (S_00662A63_C *)(int)local_84e, (int *)(int)&local_98h);
    local_94i[0] -= 600;
    local_90f -= 400;
    func_0066239E((P_00B3F1F0 *)(int)local_94i, (S_00663133_8 *)(int)local_78p);
    func_0066217C(local_4i, (S_005D2B8F_C *)(int)local_78p);
    func_00662E50((S_005D2B8F_C *)(int)local_78p, (P_00A97BB4 *)D_007FFC40);
    *(int *)((char *)local_68b + 2) = local_84e[0];
    *(int *)((char *)local_68b + 6) = local_84e[1];
    *(int *)((char *)local_60o + 2) = local_80;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_78p, (S_00660E0B_8 *)(int)local_24l);
    func_00663133((S_00663133_8 *)(int)local_24l);
    func_006631C7((S_00660E0B_8 *)(int)local_24l);
    func_00662E1F(0, 0, 0);
    D_00AE32D0 = func_005D1B14((S_005D1B14_8 *)&D_007FFC50, D_00BD27D8 + 112, 12, D_00AE32D0);
    if (local_4Cp->f02 >= 25) {
        func_004B57DB((S_004B57DB_8 *)(int)local_84e, (P_00B3F1F0 *)(int)local_94i, local_4i);
    }
    if (D_00DB2454) {
    } else {
        local_4Cp->f02++;
        if (local_4Cp->f02 == 53) {
            local_4Cp->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B5E50 ff7 func_004B5E50 */
void func_004B5E50(void)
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
    S_004B5E50_m4 *local_4i;

    local_4i = (S_004B5E50_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FFC60 = func_00688985(2, D_00AE32E0);
    D_007FFC64 = func_00688945(2, D_00AE32E0);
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
    local_1Cd[0] = 0x800;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_007FFC6C = local_4i->f1A;
    D_007FFC6B = local_30g - 8 ? 46 : 44;
    D_007FFC6A = local_30g * 16;
    D_007FFC69 = D_007FFC6A;
    D_007FFC68 = D_007FFC69;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FFC60, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x004B60CA ff7 func_004B60CA */
void func_004B60CA(void)
{
    int unused_90o;
    s16 local_8Ci[2];
    s16 local_88g;
    int unused_84l[3];
    int local_78e[4];
    int local_68[2];
    int local_60d[2];
    int unused_58m[4];
    S_004B60CA_m48 *local_48b;
    int unused_44k;
    int local_40a[12];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_48b = (S_004B60CA_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FFC78 = func_00688905(1, D_00AE32E0);
    local_8Ci[1] = local_48b->f02 * 32;
    local_88g = 0;
    local_8Ci[0] = local_88g;
    func_0066239E((P_00B3F1F0 *)(int)local_8Ci, (S_00663133_8 *)(int)local_78e);
    local_8h = local_48b->f02 * 200 + 0x400;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_78e, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_68 + 2) = local_48b->f04;
    *(int *)((char *)local_68 + 6) = local_48b->f06;
    *(int *)((char *)local_60d + 2) = local_48b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_78e, (S_00660E0B_8 *)(int)local_40a);
    func_00663133((S_00663133_8 *)(int)local_40a);
    func_006631C7((S_00660E0B_8 *)(int)local_40a);
    D_007FFC82 = local_48b->f02 * 120;
    D_00AE32D0 = func_005D1B14((S_005D1B14_8 *)&D_007FFC78, D_00BD27D8 + 112, 12, D_00AE32D0);
    if (D_00DB2454) {
    } else {
        local_48b->f02++;
        if (local_48b->f02 == 30) {
            local_48b->f00 = 0xffff;
        }
    }
}
