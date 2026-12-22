#include "game.h"

/* @draft 0x00571150 ff7 func_00571150 */
void func_00571150(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B9682C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008A0F88;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/hanmmer", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B9682C, local_18e);
    }
}

/* @draft 0x005711E0 ff7 func_005711E0 */
void func_005711E0(int arg0, int arg1)
{
    func_00571150();
    func_005711FA(arg0, arg1);
}

/* @draft 0x005711FA ff7 func_005711FA */
void func_005711FA(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFCAE(arg0, arg1, 5, (int)func_00571233);
}

/* @draft 0x00571233 ff7 func_00571233 */
void func_00571233(int arg0)
{
    S_00571233_m10 *local_10i;
    S_00571233_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (S_00571233_m10 *)(func_005BEBC0((int)func_005713D8) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f35, (P_00BADF18 *)((int)local_10i + 4));
    local_8e = D_00BD2828[arg0].f12 + 288;
    if (local_8e > 0x76c) {
        local_8e = 0x76c;
    }
    local_10i->f0C = 0;
    local_10i->f0E = 0xff00;
    local_10i->f10 = D_00BD2828[arg0].f160;
    local_10i->f12 = 0;
    local_10i->f14 = (local_8e << 12) / 750 / 8;
    local_4i = local_8e * 750;
    local_10i->f16 = local_4i / 650;
    local_10i->f18 = local_4i / 900;
    local_10i->f1A = arg0;
    local_Cd = (S_00571233_mC *)(func_005BEBC0((int)func_00571622) * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8e > 0x4f2) {
        local_8e = 0x4f2;
    }
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = local_8e / 2;
    local_Cd->f0E = local_Cd->f0C / 2;
    local_Cd->f12 = (local_8e << 12) / 350;
    local_Cd->f14 = local_8e * 50 / 600;
    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_10i + 4)), 164);
}

/* @draft 0x005713D8 ff7 func_005713D8 */
void func_005713D8(void)
{
    s16 local_74i[2];
    s16 local_70j;
    S_005713D8_m6C *local_6Cj;
    int unused_68a;
    s16 local_64e[2];
    s16 local_60f;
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

    local_6Cj = (S_005713D8_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74i[0] = 0;
    local_74i[1] = 0;
    local_70j = local_6Cj->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_74i, (S_00663133_8 *)(int)local_3Ch);
    local_64e[0] = local_6Cj->f16;
    local_64e[1] = 0;
    local_60f = 0;
    local_1Cc[0] = 0;
    local_1Cc[1] = local_6Cj->f10 + 0x400;
    local_18a = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_5Cf);
    func_00661AF5((S_005D2B8F_C *)(int)local_5Cf, (S_005D2B8F_C *)(int)local_3Ch, (S_00663133_8 *)(int)local_3Ch);
    func_006616C7((S_005D2B8F_C *)(int)local_5Cf, (P_009E5084 *)(int)local_64e, (S_006616C7_10 *)(int)(char *)((char *)local_2Ch + 2));
    *(int *)((char *)local_2Ch + 2) += local_6Cj->f04;
    *(int *)((char *)local_28b + 2) += local_6Cj->f06 - local_6Cj->f18;
    *(int *)((char *)local_28b + 6) += local_6Cj->f08;
    local_8i = local_6Cj->f12;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ch, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_3Ch);
    func_00663133((S_00663133_8 *)(int)local_3Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ch);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(0, D_00B9682C);
    local_14n->f04 = 128;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_6Cj->f02 >= 26) {
        local_6Cj->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_6Cj->f02 == 16) {
            func_005C00C8(local_6Cj->f1A);
        }
        if (local_6Cj->f02 >= 10 && local_6Cj->f02 < 14) {
            local_6Cj->f0C += local_6Cj->f0E;
        }
        if (local_6Cj->f02 < 8) {
            local_6Cj->f12 += local_6Cj->f14;
        }
        local_6Cj->f02++;
    }
}

/* @draft 0x00571622 ff7 func_00571622 */
void func_00571622(void)
{
    S_00571622_m24 *local_24k;
    S_00571622_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_24k = (S_00571622_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 >= 14 && local_24k->f02 <= 17) {
            for (local_14b = 0; local_14b < 9; local_14b++) {
                local_20i = (S_00571622_m20 *)(func_005BEBC0((int)func_005717CC) * 32 + (int)&D_00BECDC8[0].f00);
                local_10 = rand() % 0x4b0 - 600;
                local_Ci = 0;
                local_8h = rand() % 0x4b0 - 600;
                func_00663370((P_00A21A58 *)(int)&local_10, (P_00A21A58 *)(int)&local_10);
                local_1Cj = local_24k->f0C - local_24k->f0E + rand() % (local_24k->f0E * 2);
                local_20i->f04 = local_24k->f04 + (local_1Cj * local_10 >> 12);
                local_20i->f06 = local_24k->f06;
                local_20i->f08 = local_24k->f08 + (local_1Cj * local_8h >> 12);
                local_20i->f12 = local_24k->f12;
                local_18e = local_24k->f14 + rand() % 32;
                local_20i->f16 = local_18e * local_10 >> 12;
                local_20i->f18 = local_18e * local_8h >> 12;
            }
        }
        if (local_24k->f02 >= 26) {
            local_24k->f00 = 0xffff;
        }
        local_24k->f02++;
    }
}

/* @draft 0x005717CC ff7 func_005717CC */
void func_005717CC(void)
{
    S_005717CC_m4 *local_4i;

    local_4i = (S_005717CC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A0FB0 = func_00428470(3, D_0099F688);
    D_008A0FA4 = local_4i->f02 * 32;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f12, 0);
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_008A0FA0, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 7) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f16;
        local_4i->f08 += local_4i->f18;
        local_4i->f02++;
    }
}
