#include "game.h"

/* @draft 0x00534DF0 ff7 func_00534DF0 */
void func_00534DF0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    D_00B5666C = 0;
    D_00B56668 = 16;
    if (D_0099F688 && !D_00B56670) {
        local_E4o = 20;
        local_4i = (S_00428FFC_mC *)D_008985D8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/REIKI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B56670, local_18e);
    }
}

/* @draft 0x00534E92 ff7 func_00534E92 */
void func_00534E92(int arg0, int arg1)
{
    func_00534EA7(arg0, arg1);
}

/* @draft 0x00534EA7 ff7 func_00534EA7 */
void func_00534EA7(int arg0, int arg1)
{
    int local_4i;

    func_00534DF0();
    D_00B56634 = arg0;
    local_4i = func_005BEBC0((int)func_00534F25) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_4i + 12));
    func_00430CA2(356, arg1, 0);
}

/* @draft 0x00534F25 ff7 func_00534F25 */
void func_00534F25(void)
{
    int unused_48c[13];
    S_00534F25_m14 *local_14g;
    int unused_10o;
    s16 local_Cg;
    int unused_8n;
    S_00534F25_m4 *local_4i;

    local_4i = (S_00534F25_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_14g = (S_00534F25_m14 *)(func_005BEBC0((int)func_00535144) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = 0;
            local_14g->f06 = 0xfb50;
            local_14g->f08 = 0;
            local_14g = (S_00534F25_m14 *)(func_005BEBC0((int)func_005353D3) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = 0;
            local_14g->f06 = 0xfb50;
            local_14g->f08 = 0;
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            func_005BFBD5(0x1000, 16);
        }
        if (local_4i->f02 == 12) {
            func_005BEBC0((int)func_005350A2);
        }
        if (local_4i->f02 == 28) {
            func_005BFBD5(0, 16);
        }
        if (local_4i->f02 == 35) {
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                if (D_00B56634 & 1 << local_Cg) {
                    func_005C00C8(local_Cg);
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 50) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005350A2 ff7 func_005350A2 */
void func_005350A2(void)
{
    S_005350A2_m4 *local_4i;

    local_4i = (S_005350A2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(0, 0, D_00B5666C);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 16) {
            D_00B5666C += 15;
        }
        if (local_4i->f02 > 16) {
            D_00B5666C -= 15;
        }
        local_4i->f02++;
        if (local_4i->f02 == 32) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00535144 ff7 func_00535144 */
void func_00535144(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_00535144_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00535144_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008987A0 = func_00688985(18, D_00B56670);
    D_008987A4 = func_00688945(18, D_00B56670);
    local_48e = 0;
    local_4Cj[0] = local_48e;
    local_4Cj[1] = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cj, (S_00663133_8 *)(int)local_44c);
    D_00B56660 = local_24o->f02 * 0x400;
    D_00B5665C = D_00B56660;
    D_00B56658 = D_00B5665C;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00B56658);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00898768 = func_00688905(1, D_00B56670);
    D_0089876C = 168;
    D_00898772 = 0x1000 - D_00B56668 * 128;
    D_00B56630 = func_005D1B14((S_005D1B14_8 *)&D_00898768, D_00BD27D8 + 112, 12, D_00B56630);
    D_00898768 = func_00688905(D_00898778[local_24o->f02 % 10], D_00B56670);
    D_0089876C = 40;
    D_00898772 = D_00B56668 * 8;
    D_00B56630 = func_005D1B14((S_005D1B14_8 *)&D_00898768, D_00BD27D8 + 112, 12, D_00B56630);
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), 0x2000, 0);
    D_008987AA = D_00B56668 * 8;
    D_008987A9 = D_008987AA;
    D_008987A8 = D_008987A9;
    D_00B56630 = func_005D1F6B((S_005D1F6B_8 *)&D_008987A0, D_00BD27D8 + 112, 12, D_00B56630);
    if (D_00DB2454) {
    } else {
        D_00BEC852 += 32 - local_24o->f02 % 2 * 64;
        if (local_24o->f02 > 14) {
            D_00B56668--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 30) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x005353D3 ff7 func_005353D3 */
void func_005353D3(void)
{
    int unused_60d;
    s16 local_5Cj[2];
    s16 local_58h;
    int local_54f[4];
    int local_44c[2];
    int local_3Ch[2];
    S_005353D3_m34 *local_34c;
    s16 local_30p;
    S_005353D3_m2C *local_2Cd;
    int local_28o[8];
    s16 local_8h;
    s16 local_4i;

    local_2Cd = (S_005353D3_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008987F0 = func_00688905(0, D_00B56670);
    D_00898800 = func_00688985(19, D_00B56670);
    D_00898804 = func_00688945(19, D_00B56670);
    local_5Cj[0] = 0;
    local_5Cj[1] = local_2Cd->f02 * 64;
    local_58h = 0;
    func_00662598((P_009E5084 *)(int)local_5Cj, (S_005D2B8F_C *)(int)local_54f);
    D_00B56650 = local_2Cd->f02 * 0x7d0;
    D_00B5664C = D_00B56650;
    D_00B56648 = D_00B5664C;
    func_00662E50((S_005D2B8F_C *)(int)local_54f, (P_00A97BB4 *)&D_00B56648);
    *(int *)((char *)local_44c + 2) = local_2Cd->f04;
    *(int *)((char *)local_44c + 6) = local_2Cd->f06;
    *(int *)((char *)local_3Ch + 2) = local_2Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54f, (S_00660E0B_8 *)(int)local_28o);
    func_00663133((S_00663133_8 *)(int)local_28o);
    func_006631C7((S_00660E0B_8 *)(int)local_28o);
    D_008987FA = 128 - local_2Cd->f02 * 6;
    D_00B56630 = func_005D1B14((S_005D1B14_8 *)&D_008987F0, D_00BD27D8 + 112, 12, D_00B56630);
    local_5Cj[1] = 0;
    local_58h = local_5Cj[1];
    local_5Cj[0] = 0x400;
    func_0066239E((P_00B3F1F0 *)(int)local_5Cj, (S_00663133_8 *)(int)local_54f);
    D_00B56650 = local_2Cd->f02 * 800;
    D_00B5664C = D_00B56650;
    D_00B56648 = D_00B5664C;
    func_00662E50((S_005D2B8F_C *)(int)local_54f, (P_00A97BB4 *)&D_00B56648);
    *(int *)((char *)local_44c + 2) = local_2Cd->f04;
    *(int *)((char *)local_44c + 6) = 0;
    *(int *)((char *)local_3Ch + 2) = local_2Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54f, (S_00660E0B_8 *)(int)local_28o);
    func_00663133((S_00663133_8 *)(int)local_28o);
    func_006631C7((S_00660E0B_8 *)(int)local_28o);
    D_0089880A = 128 - local_2Cd->f02 * 6;
    D_00898809 = D_0089880A;
    D_00898808 = D_00898809;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00898800, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_8h = local_2Cd->f02 * 240;
        local_34c = (S_005353D3_m34 *)(func_005BEBC0((int)func_00535A98) * 32 + (int)&D_00BECDC8[0].f00);
        for (local_30p = 0; local_30p < 2; local_30p++) {
            local_4i = rand() % 0x1000;
            local_34c->f04 = func_00661FBD(local_4i) * local_8h >> 12;
            local_34c->f08 = func_00661FF8(local_4i) * local_8h >> 12;
            local_34c->f06 = 0;
            local_34c->f16 = rand() % 16;
        }
        local_34c = (S_005353D3_m34 *)(func_005BEBC0((int)func_00535921) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = rand() % 0x1000;
        local_34c->f04 = func_00661FBD(local_4i) * local_8h >> 12;
        local_34c->f08 = func_00661FF8(local_4i) * local_8h >> 12;
        local_34c->f06 = 0;
        local_34c->f16 = rand() % 4;
        local_34c->f14 = rand() % 0x1000;
        for (local_30p = 0; local_30p < 4; local_30p++) {
            local_34c = (S_005353D3_m34 *)(func_005BEBC0((int)func_00535850) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = rand() % 0x1000;
            local_34c->f04 = func_00661FBD(local_4i) * local_8h >> 12;
            local_34c->f08 = func_00661FF8(local_4i) * local_8h >> 12;
            local_34c->f06 = 0;
        }
        local_2Cd->f02++;
        if (local_2Cd->f02 == 20) {
            local_2Cd->f00 = 0xffff;
        }
    }
}

/* @draft 0x00535850 ff7 func_00535850 */
void func_00535850(void)
{
    S_00535850_m4 *local_4i;

    local_4i = (S_00535850_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008987B0 = func_00688985(17, D_00B56670);
    D_008987B4 = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008987BC = local_4i->f02;
    D_00B56630 = func_005D1F6B((S_005D1F6B_8 *)&D_008987B0, D_00BD27D8 + 112, 12, D_00B56630);
    if (!D_00DB2454 && D_008987B0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008987B0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00535921 ff7 func_00535921 */
void func_00535921(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_00535921_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00535921_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cj[1] = 0;
    local_4Cj[0] = local_4Cj[1];
    local_48e = local_24o->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cj, (S_00663133_8 *)(int)local_44c);
    D_00B56640 = 0x1000;
    D_00B5663C = D_00B56640;
    D_00B56638 = D_00B5663C;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00B56638);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_008987CA = 128 - local_24o->f02 * 8;
    D_008987C0 = func_00688905(D_008987D0[local_24o->f16], D_00B56670);
    D_00B56630 = func_005D1B14((S_005D1B14_8 *)&D_008987C0, D_00BD27D8 + 112, 12, D_00B56630);
    if (D_00DB2454) {
    } else {
        local_24o->f06 -= 100;
        local_24o->f14 += 256;
        local_24o->f02++;
        if (local_24o->f02 == 15) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00535A98 ff7 func_00535A98 */
void func_00535A98(void)
{
    S_00535A98_m4 *local_4i;

    local_4i = (S_00535A98_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008987E0 = func_00688985(16, D_00B56670);
    D_008987E4 = func_00688945(16, D_00B56670);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008987EC = local_4i->f16;
    D_008987EA = 128 - local_4i->f02 * 8;
    D_008987E9 = D_008987EA;
    D_008987E8 = D_008987E9;
    D_00B56630 = func_005D1F6B((S_005D1F6B_8 *)&D_008987E0, D_00BD27D8 + 112, 12, D_00B56630);
    if (D_00DB2454) {
    } else {
        local_4i->f06 -= 300;
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}
