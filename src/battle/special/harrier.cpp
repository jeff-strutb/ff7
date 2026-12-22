#include "game.h"

/* @draft 0x0054E640 ff7 func_0054E640 */
void func_0054E640(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B606D0) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_0089C910;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/HARRIER", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B606D0, local_18e);
    }
}

/* @draft 0x0054E6D0 ff7 func_0054E6D0 */
void func_0054E6D0(int arg0, int arg1)
{
    func_0054E6E5(arg0, arg1);
}

/* @draft 0x0054E6E5 ff7 func_0054E6E5 */
void func_0054E6E5(int arg0, int arg1)
{
    func_0054E640();
    func_005BFCAE(arg0, arg1, 4, (int)func_0054E717);
    func_00430CA2(101, arg1, 64);
}

/* @draft 0x0054E717 ff7 func_0054E717 */
void func_0054E717(int arg0, int arg1)
{
    S_0054E717_mC *local_Cb;
    s16 local_8[2];
    s16 local_4i;

    local_Cb = (S_0054E717_mC *)(func_005BEBC0((int)func_0054E7F7) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f31, (P_00BADF18 *)((int)local_Cb + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_Cb + 12));
    local_Cb->f1C = arg0;
    local_8[0] = (local_Cb->f0C - local_Cb->f04) / 8;
    local_8[1] = (local_Cb->f0E - local_Cb->f06) / 8;
    local_4i = (local_Cb->f10 - local_Cb->f08) / 8;
    func_005D2B8F((P_00A76A1C *)(int)local_8, (S_005D2B8F_C *)D_00B606A8);
}

/* @draft 0x0054E7F7 ff7 func_0054E7F7 */
void func_0054E7F7(void)
{
    int unused_54d[2];
    int local_4Cj;
    s16 local_48h[2];
    s16 local_44e;
    int unused_40o[8];
    S_0054E7F7_m20 *local_20e;
    int unused_1Ca;
    s16 local_18c;
    s16 local_14a[2];
    s16 local_10n;
    S_0054E7F7_mC *local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    local_Cj = (S_0054E7F7_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cj->f02) {
            local_48h[0] = 0;
            local_48h[1] = 0;
            local_44e = 200;
            D_00B606BA = local_Cj->f04;
            D_00B606BE = local_Cj->f06;
            D_00B606C2 = local_Cj->f08;
            func_00663133((S_00663133_8 *)D_00B606A8);
            func_006631C7((S_00660E0B_8 *)D_00B606A8);
            func_00662A63((P_009E5084 *)(int)local_48h, (S_00662A63_C *)((int)local_Cj + 4), (int *)(int)&local_4Cj);
            local_20e = (S_0054E7F7_m20 *)(func_005BEBC0((int)func_0054EDAA) * 32 + (int)&D_00BECDC8[0].f00);
            local_20e->f04 = local_Cj->f04;
            local_20e->f06 = local_Cj->f06;
            local_20e->f08 = local_Cj->f08;
        }
        if (local_Cj->f02 < 15) {
            D_00B606BA = local_Cj->f04;
            D_00B606BE = local_Cj->f06;
            D_00B606C2 = local_Cj->f08;
            func_00663133((S_00663133_8 *)D_00B606A8);
            func_006631C7((S_00660E0B_8 *)D_00B606A8);
            local_14a[0] = (local_Cj->f0C - local_Cj->f04) / 8;
            local_14a[1] = (local_Cj->f0E - local_Cj->f06) / 8;
            local_10n = (local_Cj->f10 - local_Cj->f08) / 8;
            for (local_18c = 0; local_18c < 3; local_18c++) {
                local_20e = (S_0054E7F7_m20 *)(func_005BEBC0((int)func_0054F066) * 32 + (int)&D_00BECDC8[0].f00);
                local_8h[0] = func_00661FBD(local_Cj->f02 * 512 + local_18c * 0x555) >> 5;
                local_8h[1] = func_00661FF8(local_Cj->f02 * 512 + local_18c * 0x555) >> 5;
                local_4i = rand() % 100 - 50;
                func_00662A63((P_009E5084 *)(int)local_8h, (S_00662A63_C *)((int)local_20e + 4), (int *)(int)&local_4Cj);
                local_20e->f0C = local_14a[0];
                local_20e->f0E = local_14a[1];
                local_20e->f10 = local_10n;
            }
        }
        if (local_Cj->f02 >= 5 && local_Cj->f02 < 15) {
            local_20e = (S_0054E7F7_m20 *)(func_005BEBC0((int)func_0054EEED) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cj->f1C, D_00BD2828[D_00BEE490].f2B, (P_00BADF18 *)((int)local_20e + 4));
            local_20e->f04 += rand() % 800 - 400;
            local_20e->f06 += rand() % 800 - 400;
            local_20e->f08 += rand() % 800 - 400;
            local_20e->f1A = 1;
            local_20e = (S_0054E7F7_m20 *)(func_005BEBC0((int)func_0054EEED) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_20e + 4));
            local_20e->f04 += rand() % 800 - 400;
            local_20e->f06 += rand() % 800 - 400;
            local_20e->f08 += rand() % 800 - 400;
            local_20e->f1A = 2;
        }
        if (local_Cj->f02 > 15 && local_Cj->f02 < 19) {
            for (local_18c = 0; local_18c < 2; local_18c++) {
                local_20e = (S_0054E7F7_m20 *)(func_005BEBC0((int)func_0054EEED) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_20e + 4));
                local_20e->f04 += rand() % 800 - 400;
                local_20e->f06 += rand() % 800 - 400;
                local_20e->f08 += rand() % 800 - 400;
                D_00B606C8 = rand() % 0x1000;
                local_20e->f0C = func_00661FBD(D_00B606C8) * 50 >> 12;
                local_20e->f10 = func_00661FF8(D_00B606C8) * 50 >> 12;
                local_20e->f0E = -rand() % 100;
                local_20e->f1A = 0;
            }
        }
        if (local_Cj->f02 == 15) {
            func_005C00C8(local_Cj->f1C);
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 40) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054EDAA ff7 func_0054EDAA */
void func_0054EDAA(void)
{
    int local_24i[4];
    int local_14e[2];
    int local_Ch[2];
    S_0054EDAA_m4 *local_4i;

    local_4i = (S_0054EDAA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C988 = func_00688985(5, D_00B606D0);
    D_0089C98C = func_00688945(5, D_00B606D0);
    func_00662598((P_009E5084 *)D_0089C998, (S_005D2B8F_C *)(int)local_24i);
    func_00661AF5((S_005D2B8F_C *)D_00B606A8, (S_005D2B8F_C *)(int)local_24i, (S_00663133_8 *)(int)local_24i);
    func_00662E50((S_005D2B8F_C *)(int)local_24i, (P_00A97BB4 *)D_0089C9A0);
    *(int *)((char *)local_14e + 2) = local_4i->f04;
    *(int *)((char *)local_14e + 6) = local_4i->f06;
    *(int *)((char *)local_Ch + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_24i, (S_00660E0B_8 *)(int)local_24i);
    func_00663133((S_00663133_8 *)(int)local_24i);
    func_006631C7((S_00660E0B_8 *)(int)local_24i);
    if (D_0089C988) {
        D_0089C994 = local_4i->f02 % D_0089C988->f00->f04;
    }
    D_00B606CC = func_005D1F6B((S_005D1F6B_8 *)&D_0089C988, D_00BD27D8 + 112, 12, D_00B606CC);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054EEED ff7 func_0054EEED */
void func_0054EEED(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_0054EEED_m4 *local_4i;

    local_4i = (S_0054EEED_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = 2;
    local_Cd = 3;
    local_8e = 4;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), D_0089C9C0[local_4i->f1A], 0);
    D_0089C9B0 = func_00688985(*(int *)((char *)&local_10i + local_4i->f1A * 4), D_00B606D0);
    if (local_4i->f1A != 2) {
        D_0089C9B4 = func_00688945(*(int *)((char *)&local_10i + local_4i->f1A * 4), D_00B606D0);
    } else {
        D_0089C9B4 = func_00428470(3, D_0099F688);
    }
    D_0089C9BC = local_4i->f02;
    D_00B606CC = func_005D1F6B((S_005D1F6B_8 *)&D_0089C9B0, D_00BD27D8 + 112, 12, D_00B606CC);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f1A) {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
        }
        if (D_0089C9B0) {
            local_4i->f02++;
            if (local_4i->f02 >= D_0089C9B0->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0054F066 ff7 func_0054F066 */
void func_0054F066(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_0054F066_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_0054F066_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0066239E((P_00B3F1F0 *)D_0089C9E8, (S_00663133_8 *)(int)local_54g);
    func_00661AF5((S_005D2B8F_C *)D_00B606A8, (S_005D2B8F_C *)(int)local_54g, (S_00663133_8 *)(int)local_54g);
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)D_0089C9C8);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_54g);
    func_00663133((S_00663133_8 *)(int)local_54g);
    func_006631C7((S_00660E0B_8 *)(int)local_54g);
    func_00662E1F(0, 0, 0);
    D_0089C9D8 = func_00688905(0, D_00B606D0);
    D_00B606CC = func_005D1B14((S_005D1B14_8 *)&D_0089C9D8, D_00BD27D8 + 112, 12, D_00B606CC);
    D_0089C9D8 = func_00688905(1, D_00B606D0);
    D_00B606CC = func_005D1B14((S_005D1B14_8 *)&D_0089C9D8, D_00BD27D8 + 112, 12, D_00B606CC);
    if (D_00DB2454) {
    } else {
        local_24o->f04 += local_24o->f0C;
        local_24o->f06 += local_24o->f0E;
        local_24o->f08 += local_24o->f10;
        local_24o->f02++;
        if (local_24o->f02 == 8) {
            local_24o->f00 = 0xffff;
        }
    }
}
