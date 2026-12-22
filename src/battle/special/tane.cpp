#include "game.h"

/* @draft 0x0055D1B0 ff7 func_0055D1B0 */
void func_0055D1B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B645F0) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_0089E6D0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/TANE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B645F0, local_18e);
    }
}

/* @draft 0x0055D240 ff7 func_0055D240 */
void func_0055D240(int arg0, int arg1)
{
    func_0055D1B0();
    func_005BFCAE(arg0, arg1, 4, (int)func_0055D272);
    func_00430CA2(100, arg1, 64);
}

/* @draft 0x0055D272 ff7 func_0055D272 */
void func_0055D272(int arg0, int arg1)
{
    S_0055D272_m4 *local_4i;

    local_4i = (S_0055D272_m4 *)(func_005BEBC0((int)func_0055D2E8) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0055D2E8 ff7 func_0055D2E8 */
void func_0055D2E8(void)
{
    s16 local_54i[2];
    s16 local_50j;
    int local_4Cj;
    int local_48h[4];
    int local_38e[2];
    int local_30g[2];
    S_0055D2E8_m28 *local_28;
    int unused_24o;
    s16 local_20b;
    s16 local_1Cf[2];
    s16 local_18p;
    S_0055D2E8_m14 *local_14a;
    int unused_10j;
    s16 local_Cj[2];
    s16 local_8h;
    int unused_4m;

    local_14a = (S_0055D2E8_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_14a->f02 < 15) {
            local_54i[1] = func_00662033(local_14a->f0C - local_14a->f04, local_14a->f10 - local_14a->f08);
            local_50j = 0;
            local_54i[0] = local_50j;
            func_00662598((P_009E5084 *)(int)local_54i, (S_005D2B8F_C *)(int)local_48h);
            *(int *)((char *)local_30g + 2) = 0;
            *(int *)((char *)local_38e + 6) = *(int *)((char *)local_30g + 2);
            *(int *)((char *)local_38e + 2) = *(int *)((char *)local_38e + 6);
            func_00663133((S_00663133_8 *)(int)local_48h);
            func_006631C7((S_00660E0B_8 *)(int)local_48h);
            local_1Cf[0] = (local_14a->f0C - local_14a->f04) / 8;
            local_1Cf[1] = (local_14a->f0E - local_14a->f06) / 8;
            local_18p = (local_14a->f10 - local_14a->f08) / 8;
            for (local_20b = 0; local_20b < 2; local_20b++) {
                local_28 = (S_0055D2E8_m28 *)(func_005BEBC0((int)func_0055D727) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cj[0] = rand() % 300 - 150;
                local_Cj[1] = rand() % 300 - 150;
                local_8h = rand() % 100 - 50;
                func_00662A63((P_009E5084 *)(int)local_Cj, (S_00662A63_C *)(int)local_Cj, (int *)(int)&local_4Cj);
                local_28->f04 = local_14a->f04 + local_Cj[0];
                local_28->f06 = local_14a->f06 + local_Cj[1];
                local_28->f08 = local_14a->f08 + local_8h;
                local_28->f0C = local_1Cf[0];
                local_28->f0E = local_1Cf[1];
                local_28->f10 = local_18p;
                local_28->f18 = local_54i[1];
                local_28->f1A = 0xfc00;
                local_28->f14 = rand() % 2;
            }
        }
        if (local_14a->f02 == 15) {
            func_005C00C8(local_14a->f1C);
        }
        if (local_14a->f02 > 8 && local_14a->f02 < 28) {
            local_28 = (S_0055D2E8_m28 *)(func_005BEBC0((int)func_0055D650) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_14a->f1C, D_00BD2828[D_00BEE490].f2B, (P_00BADF18 *)((int)local_28 + 4));
            local_28->f04 += rand() % 800 - 400;
            local_28->f06 += rand() % 800 - 400;
            local_28->f08 += rand() % 800 - 400;
            local_28->f14 = 0x3000;
            local_28->f16 = -D_00BD2828[D_00BEE490].f12;
        }
        local_14a->f02++;
        if (local_14a->f02 == 40) {
            local_14a->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055D650 ff7 func_0055D650 */
void func_0055D650(void)
{
    S_0055D650_m4 *local_4i;

    local_4i = (S_0055D650_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E710 = func_00688985(2, D_00B645F0);
    D_0089E714 = func_00688945(2, D_00B645F0);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, local_4i->f16);
    D_0089E71C = local_4i->f02;
    D_00B645EC = func_005D1F6B((S_005D1F6B_8 *)&D_0089E710, D_00BD27D8 + 112, 12, D_00B645EC);
    if (!D_00DB2454 && D_0089E710) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089E710->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055D727 ff7 func_0055D727 */
void func_0055D727(void)
{
    s16 local_64j[2];
    s16 local_60h;
    int local_5Ch[4];
    int local_4Cf[2];
    int local_44d[2];
    int unused_3Cp[4];
    S_0055D727_m2C *local_2Cd;
    s16 local_28n;
    int local_24l[8];
    s16 local_4i;

    local_2Cd = (S_0055D727_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E730 = func_00688905(0, D_00B645F0);
    D_0089E740 = func_00688905(1, D_00B645F0);
    local_64j[0] = local_2Cd->f1A;
    local_64j[1] = local_2Cd->f18;
    local_60h = 0;
    func_00662598((P_009E5084 *)(int)local_64j, (S_005D2B8F_C *)(int)local_5Ch);
    func_00662E50((S_005D2B8F_C *)(int)local_5Ch, (P_00A97BB4 *)D_0089E720);
    *(int *)((char *)local_4Cf + 2) = local_2Cd->f04;
    *(int *)((char *)local_4Cf + 6) = local_2Cd->f06;
    *(int *)((char *)local_44d + 2) = local_2Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Ch, (S_00660E0B_8 *)(int)local_24l);
    func_00663133((S_00663133_8 *)(int)local_24l);
    func_006631C7((S_00660E0B_8 *)(int)local_24l);
    D_0089E73E = 0;
    D_0089E73A = 128;
    if (local_2Cd->f14) {
        D_00B645EC = func_005D1B14((S_005D1B14_8 *)&D_0089E730, D_00BD27D8 + 112, 12, D_00B645EC);
    } else {
        D_00B645EC = func_005D1B14((S_005D1B14_8 *)&D_0089E740, D_00BD27D8 + 112, 12, D_00B645EC);
    }
    if (D_00DB2454) {
    } else {
        if (local_2Cd->f02 == 8) {
            local_4i = rand() & 0xfff;
            local_28n = rand() % 6;
            local_2Cd->f0C = func_00661FBD(local_4i) * local_28n >> 8;
            local_2Cd->f10 = func_00661FF8(local_4i) * local_28n >> 8;
            local_2Cd->f0E = 0xff00;
            local_2Cd->f1A = rand() & 0xfff;
            local_2Cd->f18 = rand() & 0xfff;
        }
        if (local_2Cd->f02 > 8) {
            local_2Cd->f1A += 128;
            local_2Cd->f0E += 52;
        }
        local_2Cd->f04 += local_2Cd->f0C;
        local_2Cd->f06 += local_2Cd->f0E;
        local_2Cd->f08 += local_2Cd->f10;
        if (local_2Cd->f06 > 0) {
            local_2Cd->f0E = -(local_2Cd->f0E >> 1);
            local_2Cd->f06 = 0;
        }
        local_2Cd->f02++;
        if (local_2Cd->f02 == 30) {
            local_2Cd->f00 = 0xffff;
        }
    }
}
