#include "game.h"

/* @draft 0x004B4620 ff7 func_004B4620 */
void func_004B4620(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE32BC) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_007FFB40;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT2/MEIKYO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE32BC, local_18e);
    }
}

/* @draft 0x004B46B0 ff7 func_004B46B0 */
int func_004B46B0(int arg0, int arg1)
{
    func_004B4620();
    D_00AE1B40 = (S_0044246C_m50 *)D_00D7FB00;
    func_004B46D6(arg0, arg1);
    return 0;
}

/* @draft 0x004B46D6 ff7 func_004B46D6 */
void func_004B46D6(int arg0, int arg1)
{
    s16 local_4i;

    D_00AE32B8 = arg0;
    func_005BEBC0((int)func_004B4727);
    for (local_4i = 0; local_4i < 300; local_4i++) {
        D_00AE1B48[local_4i].f00 = 0;
    }
}

/* @draft 0x004B4727 ff7 func_004B4727 */
void func_004B4727(void)
{
    int unused_4Cf[13];
    S_004B4727_m18 *local_18g;
    int unused_14o[2];
    s16 local_Cg;
    int unused_8n;
    S_004B4727_m4 *local_4i;

    local_4i = (S_004B4727_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_004B48B1();
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 60) {
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                if (D_00AE32B8 & 1 << local_Cg) {
                    local_18g = (S_004B4727_m18 *)(func_005BEBC0((int)func_004B4C11) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_Cg, D_00BD2828[local_Cg].f2B, (P_00BADF18 *)((int)local_18g + 4));
                    local_18g->f18 = D_00BD2828[local_Cg].f12 / 2;
                    if (local_18g->f18 > 800) {
                        local_18g->f18 = 800;
                    }
                }
            }
            func_00430CA2(304, -1, 64);
        }
        if (local_4i->f02 == 100) {
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                if (D_00AE32B8 & 1 << local_Cg) {
                    func_005C00C8(local_Cg);
                }
            }
            func_00430CA2(108, -1, 64);
        }
        local_4i->f02++;
        if (local_4i->f02 == 110) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B48B1 ff7 func_004B48B1 */
void func_004B48B1(void)
{
    s16 local_8a;
    S_004B491E_8 *local_4i;

    local_8a = 0;
    for (local_4i = (S_004B491E_8 *)&D_00AE1B48[0].f00; local_8a < 300; local_8a++, local_4i++) {
        switch (local_4i->f00) {
        case 1:
            func_004B4A28(local_4i);
            break;
        case 2:
            func_004B491E(local_4i);
        }
    }
}

/* @draft 0x004B491E ff7 func_004B491E */
void func_004B491E(S_004B491E_8 *arg0)
{
    D_007FFB80 = func_00688985(2, D_00AE32BC);
    D_007FFB84 = func_00688945(2, D_00AE32BC);
    func_005D2AB4((P_009E5084 *)((int)arg0 + 4), 0x800, 0);
    D_007FFB8A = 128 - arg0->f02 * 8;
    D_007FFB89 = D_007FFB8A;
    D_007FFB88 = D_007FFB89;
    D_00AE1B40 = func_005D1F6B((S_005D1F6B_8 *)&D_007FFB80, D_00BD27D8 + 112, 12, D_00AE1B40);
    if (D_00DB2454) {
    } else {
        arg0->f04 += arg0->f0C;
        arg0->f06 += arg0->f0E;
        arg0->f08 += arg0->f10;
        arg0->f02++;
        if (arg0->f02 == 16) {
            arg0->f00 = 0;
        }
    }
}

/* @draft 0x004B4A28 ff7 func_004B4A28 */
void func_004B4A28(S_004B491E_8 *arg0)
{
    u8 local_44j[4];
    int local_40h;
    s16 local_3Cl[2];
    s16 local_38f;
    s16 local_34[2];
    s16 local_30e;
    int local_2Cf;
    int local_28p[4];
    int local_18a[2];
    int local_10o[2];
    int local_8h;
    S_004B4A28_m4 *local_4i;

    func_00662598((P_009E5084 *)((int)arg0 + 12), (S_005D2B8F_C *)(int)local_28p);
    *(int *)((char *)local_18a + 2) = arg0->f04;
    *(int *)((char *)local_18a + 6) = arg0->f06;
    *(int *)((char *)local_10o + 2) = arg0->f08;
    func_00663133((S_00663133_8 *)(int)local_28p);
    func_006631C7((S_00660E0B_8 *)(int)local_28p);
    func_00666D40();
    local_30e = (10 - arg0->f02) * 600;
    local_34[1] = 0;
    local_34[0] = local_34[1];
    func_00662A63((P_009E5084 *)(int)local_34, (S_00662A63_C *)(int)local_34, (int *)(int)&local_40h);
    local_38f = (10 - arg0->f02) * 200;
    local_3Cl[1] = 0;
    local_3Cl[0] = local_3Cl[1];
    func_00662A63((P_009E5084 *)(int)local_3Cl, (S_00662A63_C *)(int)local_3Cl, (int *)(int)&local_40h);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_4i = (S_004B4A28_m4 *)D_00AE1B40;
    local_4i->f00 = local_4i->f00 & 0xffffff | 0x4000000;
    local_4i->f07 = 80;
    if (1) {
        local_4i->f07 = local_4i->f07 | 2;
        local_44j[3] = local_4i->f07;
    } else {
        local_4i->f07 = local_4i->f07 & ~0x2;
        local_44j[3] = local_4i->f07;
    }
    local_2Cf = func_00667605((P_00A9D7E0 *)(int)local_34, (int)&local_8h, (int *)(int)&local_40h);
    if (local_2Cf > 0) {
        local_4i->f06 = 0;
        local_4i->f05 = 0;
        local_4i->f04 = 0;
        local_4i->f0C = 0;
        local_4i->f0E = 128;
        local_4i->f0D = 128;
        func_0066762B((S_00667052_8 *)(int)local_3Cl, (int)&local_8h, (int *)(int)&local_40h);
        func_00669EEE((S_00669EEE_m64 *)local_4i);
    }
    if (D_00DB2454) {
    } else {
        arg0->f02++;
        if (arg0->f02 == 10) {
            arg0->f00 = 0;
        }
    }
}

/* @draft 0x004B4C11 ff7 func_004B4C11 */
void func_004B4C11(void)
{
    int local_80i;
    s16 local_7Cm[2];
    s16 local_78f;
    int unused_74;
    int local_70e[4];
    int local_60f[2];
    int local_58f[2];
    s16 local_50c;
    s16 local_4Cg;
    s16 local_48a[2];
    s16 local_44b;
    S_004B4C11_m40 *local_40p;
    int unused_3Co;
    int local_38p[9];
    S_004B4C11_m14 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_40p = (S_004B4C11_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0066239E((P_00B3F1F0 *)D_00AE32C0, (S_00663133_8 *)(int)local_70e);
    local_8i = local_40p->f18 * local_40p->f02;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_70e, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_60f + 2) = local_40p->f04;
    *(int *)((char *)local_60f + 6) = -3;
    *(int *)((char *)local_58f + 2) = local_40p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70e, (S_00660E0B_8 *)(int)local_38p);
    func_00663133((S_00663133_8 *)(int)local_38p);
    func_006631C7((S_00660E0B_8 *)(int)local_38p);
    func_00662E1F(0, 0, 0);
    D_007FFB9A = local_40p->f02 * 100;
    D_007FFB90 = func_00688905(0, D_00AE32BC);
    D_00AE1B40 = func_005D1B14((S_005D1B14_8 *)&D_007FFB90, D_00BD27D8 + 112, 12, D_00AE1B40);
    func_0066239E((P_00B3F1F0 *)D_00AE32C0, (S_00663133_8 *)(int)local_70e);
    local_8i = local_40p->f18 * local_40p->f02;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_70e, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_60f + 2) = local_40p->f04;
    *(int *)((char *)local_60f + 6) = -3;
    *(int *)((char *)local_58f + 2) = local_40p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70e, (S_00660E0B_8 *)(int)local_38p);
    func_00663133((S_00663133_8 *)(int)local_38p);
    func_006631C7((S_00660E0B_8 *)(int)local_38p);
    D_007FFB90 = func_00688905(1, D_00AE32BC);
    D_00AE1B40 = func_005D1B14((S_005D1B14_8 *)&D_007FFB90, D_00BD27D8 + 112, 12, D_00AE1B40);
    if (D_00DB2454) {
    } else {
        if (local_40p->f02 < 20) {
            for (local_4Cg = 0; local_4Cg < (20 - local_40p->f02) / 4 + 1; local_4Cg++) {
                local_14n = func_004B501B(1);
                local_14n->f04 = local_40p->f04;
                local_14n->f06 = local_40p->f06;
                local_14n->f08 = local_40p->f08;
                local_14n->f0C = rand() % 0x1000;
                local_14n->f0E = rand() % 0x1000;
                local_14n->f10 = 0;
            }
        }
        if (local_40p->f02 == 35) {
            for (local_4Cg = 0; local_4Cg < 2; local_4Cg++) {
                for (local_50c = 0; local_50c < 16; local_50c++) {
                    local_14n = func_004B501B(2);
                    if (local_14n) {
                        local_14n->f04 = local_40p->f04;
                        local_14n->f06 = local_40p->f06;
                        local_14n->f08 = local_40p->f08;
                        local_7Cm[0] = func_00661FF8(local_50c * 256) * 200 >> 12;
                        local_7Cm[1] = 0;
                        local_78f = func_00661FBD(local_50c * 256) * 200 >> 12;
                        local_48a[1] = 0;
                        local_48a[0] = local_48a[1];
                        local_44b = local_4Cg * 0x400 - 512;
                        func_00662792((S_00662792_8 *)(int)local_48a, (S_00660E0B_8 *)(int)local_70e);
                        *(int *)((char *)local_58f + 2) = 0;
                        *(int *)((char *)local_60f + 6) = *(int *)((char *)local_58f + 2);
                        *(int *)((char *)local_60f + 2) = *(int *)((char *)local_60f + 6);
                        func_00663133((S_00663133_8 *)(int)local_70e);
                        func_006631C7((S_00660E0B_8 *)(int)local_70e);
                        func_00662A63((P_009E5084 *)(int)local_7Cm, (S_00662A63_C *)((int)local_14n + 12), (int *)(int)&local_80i);
                    }
                }
            }
        }
        local_40p->f02++;
        if (local_40p->f02 == 40) {
            local_40p->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B501B ff7 func_004B501B */
S_004B4C11_m14 *func_004B501B(s16 arg0)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 300; local_4i++) {
        if (!D_00AE1B48[local_4i].f00) {
            D_00AE1B48[local_4i].f00 = arg0;
            D_00AE1B48[local_4i].f02 = 0;
            return (S_004B4C11_m14 *)(local_4i * 20 + (int)&D_00AE1B48[0].f00);
        }
    }
    return 0;
}
