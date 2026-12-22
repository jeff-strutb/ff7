#include "game.h"

/* @draft 0x005806C0 ff7 func_005806C0 */
void func_005806C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA1EE8) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008A6270;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/STOP", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA1EE8, local_18e);
    }
}

/* @draft 0x00580750 ff7 func_00580750 */
void func_00580750(int arg0, int arg1)
{
    func_00580765(arg0, arg1);
}

/* @draft 0x00580765 ff7 func_00580765 */
void func_00580765(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005806C0();
    func_005BFCAE(arg0, arg1, 1, (int)func_005807BC);
    func_005BFF63(32, func_005C00A2(arg0), 87);
}

/* @draft 0x005807BC ff7 func_005807BC */
void func_005807BC(int arg0)
{
    S_005807BC_m10 *local_10i;
    S_005807BC_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (S_005807BC_m10 *)(func_005BEBC0((int)func_00580C7C) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_10i + 4));
    local_10i->f0C = 0;
    local_10i->f0E = D_00BD2828[arg0].f160;
    local_4i = D_00BD2828[arg0].f12 + 256;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_10i->f10 = local_4i;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_8e = local_4i << 12;
    local_10i->f14 = 0;
    local_10i->f1A = local_8e / 1000;
    local_10i->f16 = local_10i->f1A;
    local_10i->f16 = local_10i->f16 / 4;
    local_10i->f1A = local_10i->f1A / 10;
    local_10i->f1C = arg0;
    local_Cd = (S_005807BC_mC *)(func_005BEBC0((int)func_00580EAE) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = 0;
    local_Cd->f0E = local_10i->f0E;
    local_Cd->f12 = local_4i * 200 / 1000;
    local_Cd->f10 = local_10i->f10 + local_Cd->f12;
    local_Cd->f12 = local_Cd->f12 / 10;
    local_Cd->f14 = 0;
    local_Cd->f1A = local_8e / 0x460;
    local_Cd->f16 = local_Cd->f1A;
    local_Cd->f16 = local_Cd->f16 / 8;
    local_Cd->f1A = local_Cd->f1A / 10;
    local_Cd = (S_005807BC_mC *)(func_005BEBC0((int)func_00581105) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = 0x800;
    local_Cd->f0E = local_10i->f0E;
    local_Cd->f12 = local_4i * 264 / 1000;
    local_Cd->f10 = local_10i->f10 + local_Cd->f12;
    local_Cd->f12 = local_Cd->f12 / 10;
    local_Cd->f1A = local_8e / 1000;
    local_Cd->f14 = local_Cd->f1A;
    local_Cd->f16 = local_Cd->f14 / 8;
    local_Cd->f14 <<= 1;
    local_Cd->f18 = local_Cd->f14;
    local_Cd->f1A = local_Cd->f1A / 10;
    local_Cd = (S_005807BC_mC *)(func_005BEBC0((int)func_00580EAE) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = 0;
    local_Cd->f0E = local_10i->f0E;
    local_Cd->f12 = local_4i * 200 / 1000;
    local_Cd->f10 = local_10i->f10 - local_Cd->f12;
    local_Cd->f12 = local_Cd->f12 / 10;
    local_Cd->f14 = 0;
    local_Cd->f1A = local_8e / 0x460;
    local_Cd->f16 = local_Cd->f1A;
    local_Cd->f16 = local_Cd->f16 / 8;
    local_Cd->f1A = local_Cd->f1A / 10;
    local_Cd = (S_005807BC_mC *)(func_005BEBC0((int)func_00581105) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = 0x800;
    local_Cd->f0E = local_10i->f0E;
    local_Cd->f12 = local_4i * 264 / 1000;
    local_Cd->f10 = local_10i->f10 - local_Cd->f12;
    local_Cd->f12 = local_Cd->f12 / 10;
    local_Cd->f1A = local_8e / 1000;
    local_Cd->f14 = local_Cd->f1A;
    local_Cd->f16 = local_Cd->f14 / 8;
    local_Cd->f14 <<= 1;
    local_Cd->f18 = local_Cd->f14;
    local_Cd->f1A = local_Cd->f1A / 10;
}

/* @draft 0x00580C7C ff7 func_00580C7C */
void func_00580C7C(void)
{
    s16 local_74i[2];
    s16 local_70j;
    S_00580C7C_m6C *local_6Cj;
    s16 local_68h[2];
    s16 local_64e;
    int unused_60p;
    int local_5Cf[8];
    int local_3Ch[4];
    int local_2Ch[1];
    int local_28b[2];
    int unused_20m;
    s16 local_1Cc[2];
    s16 local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_6Cj = (S_00580C7C_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74i[0] = 0;
    local_74i[1] = local_6Cj->f0E;
    local_70j = local_6Cj->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_74i, (S_00663133_8 *)(int)local_3Ch);
    local_1Cc[0] = 0;
    local_1Cc[1] = local_6Cj->f0E;
    local_18a = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_5Cf);
    local_68h[0] = 0;
    local_68h[1] = 0;
    local_64e = -local_6Cj->f10;
    func_006616C7((S_005D2B8F_C *)(int)local_5Cf, (P_009E5084 *)(int)local_68h, (S_006616C7_10 *)(int)(char *)((char *)local_2Ch + 2));
    *(int *)((char *)local_2Ch + 2) += local_6Cj->f04;
    *(int *)((char *)local_28b + 2) += local_6Cj->f06;
    *(int *)((char *)local_28b + 6) += local_6Cj->f08;
    local_8i = local_6Cj->f14;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ch, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_3Ch);
    func_00663133((S_00663133_8 *)(int)local_3Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ch);
    local_14n = (S_005D1B14_8 *)D_00BA1ED8;
    local_14n->f00 = func_00688905(1, D_00BA1EE8);
    local_14n->f04 = 128;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_6Cj->f02 >= 35) {
        local_6Cj->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_6Cj->f02 == 25) {
            func_005C00C8(local_6Cj->f1C);
        }
        if (local_6Cj->f02 < 4) {
            local_6Cj->f14 += local_6Cj->f16;
        }
        if (local_6Cj->f02 >= 25) {
            local_6Cj->f0C += 128;
            local_6Cj->f14 -= local_6Cj->f1A;
        }
        local_6Cj->f02++;
    }
}

/* @draft 0x00580EAE ff7 func_00580EAE */
void func_00580EAE(void)
{
    s16 local_78h[2];
    s16 local_74j;
    S_00580EAE_m70 *local_70;
    s16 local_6Ck[2];
    s16 local_68e;
    int unused_64p;
    int local_60c[8];
    int local_40e[4];
    int local_30e[1];
    int local_2Ce[2];
    int unused_24m[2];
    s16 local_1Cc[2];
    s16 local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_70 = (S_00580EAE_m70 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_70->f02 < 3) {
        if (!D_00DB2454) {
            local_70->f02++;
        }
    } else {
        local_78h[0] = 0;
        local_78h[1] = local_70->f0E;
        local_74j = local_70->f0C;
        func_0066239E((P_00B3F1F0 *)(int)local_78h, (S_00663133_8 *)(int)local_40e);
        local_1Cc[0] = 0;
        local_1Cc[1] = local_70->f0E;
        local_18a = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_60c);
        local_6Ck[0] = 0;
        local_6Ck[1] = 0;
        local_68e = -local_70->f10;
        func_006616C7((S_005D2B8F_C *)(int)local_60c, (P_009E5084 *)(int)local_6Ck, (S_006616C7_10 *)(int)(char *)((char *)local_30e + 2));
        *(int *)((char *)local_30e + 2) += local_70->f04;
        *(int *)((char *)local_2Ce + 2) += local_70->f06;
        *(int *)((char *)local_2Ce + 6) += local_70->f08;
        local_8i = local_70->f14;
        local_Ck = local_8i;
        local_10o = local_Ck;
        func_00662E50((S_005D2B8F_C *)(int)local_40e, (P_00A97BB4 *)(int)&local_10o);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40e, (S_00660E0B_8 *)(int)local_40e);
        func_00663133((S_00663133_8 *)(int)local_40e);
        func_006631C7((S_00660E0B_8 *)(int)local_40e);
        local_14n = (S_005D1B14_8 *)D_00BA1ED8;
        local_14n->f00 = func_00688905(2, D_00BA1EE8);
        local_14n->f04 = 40;
        local_14n->f08 = 0;
        local_14n->f0A = 128;
        local_14n->f0C = 32;
        local_14n->f0E = 0;
        D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
        if (local_70->f02 >= 35) {
            local_70->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            if (local_70->f02 < 11) {
                local_70->f14 += local_70->f16;
            }
            if (local_70->f02 >= 25) {
                local_70->f0C += 128;
                local_70->f14 -= local_70->f1A;
                local_70->f10 -= local_70->f12;
            }
            local_70->f02++;
        }
    }
}

/* @draft 0x00581105 ff7 func_00581105 */
void func_00581105(void)
{
    s16 local_80i[2];
    s16 local_7Cm;
    S_00581105_m78 *local_78f;
    s16 local_74h[2];
    s16 local_70h;
    int unused_6Cd;
    int local_68f;
    int local_64c;
    int local_60d[8];
    int local_40e[4];
    int local_30b[1];
    int local_2Cf[2];
    int unused_24l[2];
    s16 local_1Cd[2];
    s16 local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_78f = (S_00581105_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_78f->f02 < 15) {
        if (!D_00DB2454) {
            local_78f->f02++;
        }
    } else {
        local_80i[0] = 0;
        local_80i[1] = local_78f->f0E;
        local_7Cm = local_78f->f0C;
        func_0066239E((P_00B3F1F0 *)(int)local_80i, (S_00663133_8 *)(int)local_40e);
        local_1Cd[0] = 0;
        local_1Cd[1] = local_78f->f0E;
        local_18a = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_1Cd, (S_00663133_8 *)(int)local_60d);
        local_74h[0] = 0;
        local_74h[1] = 0;
        local_70h = -local_78f->f10;
        func_006616C7((S_005D2B8F_C *)(int)local_60d, (P_009E5084 *)(int)local_74h, (S_006616C7_10 *)(int)(char *)((char *)local_30b + 2));
        *(int *)((char *)local_30b + 2) += local_78f->f04;
        *(int *)((char *)local_2Cf + 2) += local_78f->f06;
        *(int *)((char *)local_2Cf + 6) += local_78f->f08;
        local_8i = local_78f->f14;
        local_Ck = local_8i;
        local_10o = local_Ck;
        func_00662E50((S_005D2B8F_C *)(int)local_40e, (P_00A97BB4 *)(int)&local_10o);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40e, (S_00660E0B_8 *)(int)local_60d);
        func_00663133((S_00663133_8 *)(int)local_60d);
        func_006631C7((S_00660E0B_8 *)(int)local_60d);
        local_14n = (S_005D1B14_8 *)D_00BA1ED8;
        local_14n->f00 = func_00688905(0, D_00BA1EE8);
        local_14n->f04 = 160;
        local_14n->f08 = 0;
        local_14n->f0A = 0;
        local_14n->f0C = 0;
        local_14n->f0E = 0;
        D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
        local_14n->f04 = 168;
        for (local_64c = 0; local_64c < 4; local_64c++) {
            local_68f = D_008A62B0[local_64c] + (local_78f->f02 - 15) * 256;
            if (local_68f < 0x800 || local_68f >= 0x1000) {
                continue;
            }
            local_7Cm = local_68f;
            func_0066239E((P_00B3F1F0 *)(int)local_80i, (S_00663133_8 *)(int)local_40e);
            local_68f = local_10o + local_78f->f16;
            local_68f = local_68f > local_78f->f18 ? local_78f->f18 : local_68f;
            local_8i = local_68f;
            local_Ck = local_8i;
            local_10o = local_Ck;
            func_00662E50((S_005D2B8F_C *)(int)local_40e, (P_00A97BB4 *)(int)&local_10o);
            func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40e, (S_00660E0B_8 *)(int)local_60d);
            func_00663133((S_00663133_8 *)(int)local_60d);
            func_006631C7((S_00660E0B_8 *)(int)local_60d);
            func_00662E1F(0, 0, 0);
            local_14n->f0A = D_008A62B8[local_64c];
            D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
        }
        if (local_78f->f02 >= 35) {
            local_78f->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            if (local_78f->f02 < 23) {
                local_78f->f0C += 256;
                local_78f->f14 -= local_78f->f16;
            }
            if (local_78f->f02 >= 25) {
                local_78f->f0C += 128;
                local_78f->f14 -= local_78f->f1A;
                local_78f->f10 -= local_78f->f12;
            }
            local_78f->f02++;
        }
    }
}
