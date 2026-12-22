#include "game.h"

/* @draft 0x0054F200 ff7 func_0054F200 */
void func_0054F200(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B606F0) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_0089CA78;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/MIZU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B606F0, local_18e);
    }
}

/* @draft 0x0054F290 ff7 func_0054F290 */
void func_0054F290(int arg0, int arg1)
{
    D_00B606D8 = 1;
    D_00B606E0 = 0x2000;
    D_00B606E4 = 0;
    D_00B606E8 = 0x2000;
    func_0054F2CC(arg0, arg1);
}

/* @draft 0x0054F2CC ff7 func_0054F2CC */
void func_0054F2CC(int arg0, int arg1)
{
    func_0054F200();
    func_005BFCAE(arg0, arg1, 4, (int)func_0054F301);
    func_00430CA2(235, arg1, 0);
}

/* @draft 0x0054F301 ff7 func_0054F301 */
void func_0054F301(int arg0, int arg1)
{
    S_0054F301_m8 *local_8a;
    int unused_4m;

    local_8a = (S_0054F301_m8 *)(func_005BEBC0((int)func_0054F379) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_8a + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 12));
    local_8a->f1C = arg0;
}

/* @draft 0x0054F379 ff7 func_0054F379 */
void func_0054F379(void)
{
    int unused_48d[11];
    S_0054F379_m1C *local_1Cl;
    int unused_18a;
    s16 local_14e;
    s16 local_10c;
    S_0054F379_mC *local_Ch;
    s16 local_8g[2];
    s16 local_4i;

    local_Ch = (S_0054F379_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Ch->f02) {
            local_1Cl = (S_0054F379_m1C *)(func_005BEBC0((int)func_0054F825) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cl->f14 = func_00662033(local_Ch->f0C - local_Ch->f04, local_Ch->f10 - local_Ch->f08);
            local_1Cl->f04 = local_Ch->f04;
            local_1Cl->f06 = local_Ch->f06;
            local_1Cl->f08 = local_Ch->f08;
            local_1Cl->f0C = local_Ch->f0C - local_Ch->f04;
            local_8g[0] = local_1Cl->f0C;
            local_1Cl->f0E = local_Ch->f0E - local_Ch->f06;
            local_8g[1] = local_1Cl->f0E;
            local_1Cl->f10 = local_Ch->f10 - local_Ch->f08;
            local_4i = local_1Cl->f10;
            local_10c = func_006631F6(local_8g[0] * local_8g[0] + local_8g[1] * local_8g[1] + local_4i * local_4i);
            local_1Cl->f18 = (local_10c << 12) / 0xaf0;
        }
        if (local_Ch->f02 == 10) {
            func_005C00C8(local_Ch->f1C);
        }
        if (local_Ch->f02 > 5 && local_Ch->f02 < 10) {
            for (local_14e = 0; local_14e < 2; local_14e++) {
                local_1Cl = (S_0054F379_m1C *)(func_005BEBC0((int)func_0054F6DC) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Cl + 4));
                local_1Cl->f04 += rand() % 0x4b0 - 600;
                local_1Cl->f06 += rand() % 0x4b0 - 600;
                local_1Cl->f08 += rand() % 0x4b0 - 600;
                local_1Cl->f1A = 0;
            }
            local_1Cl = (S_0054F379_m1C *)(func_005BEBC0((int)func_0054F6DC) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Cl + 4));
            local_1Cl->f04 += rand() % 600 - 300;
            local_1Cl->f06 += rand() % 600 - 300;
            local_1Cl->f08 += rand() % 600 - 300;
            local_1Cl->f1A = 1;
        }
        local_Ch->f02++;
        if (local_Ch->f02 == 15) {
            local_Ch->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054F6DC ff7 func_0054F6DC */
void func_0054F6DC(void)
{
    int local_Cb;
    int local_8;
    S_0054F6DC_m4 *local_4i;

    local_4i = (S_0054F6DC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 1;
    local_8 = 2;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f1A ? 0x2000 : 0x1800, 0);
    D_0089CAC4 = local_4i->f02;
    D_0089CAC2 = 96;
    D_0089CAC1 = D_0089CAC2;
    D_0089CAC0 = D_0089CAC1;
    D_0089CAB8 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00B606F0);
    if (local_4i->f1A != 1) {
        D_0089CABC = func_00688945(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00B606F0);
    } else {
        D_0089CABC = func_00428470(3, D_0099F688);
    }
    D_00B606DC = func_005D1F6B((S_005D1F6B_8 *)&D_0089CAB8, D_00BD27D8 + 112, 12, D_00B606DC);
    if (D_00DB2454) {
    } else if (D_0089CAB8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089CAB8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054F825 ff7 func_0054F825 */
void func_0054F825(void)
{
    int local_64[4];
    int local_54f[2];
    int local_4Cg[2];
    S_0054F825_m44 *local_44;
    int local_40o[8];
    int local_20m[8];

    local_44 = (S_0054F825_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089CAC8 = func_00688905(0, D_00B606F0);
    func_005D2B8F((P_00A76A1C *)((int)local_44 + 12), (S_005D2B8F_C *)(int)local_40o);
    func_0066239E((P_00B3F1F0 *)D_0089CAD8, (S_00663133_8 *)(int)local_64);
    func_00661AF5((S_005D2B8F_C *)(int)local_40o, (S_005D2B8F_C *)(int)local_64, (S_00663133_8 *)(int)local_64);
    D_00B606E4 = local_44->f18 * D_00B606D8 / 4;
    func_00662E50((S_005D2B8F_C *)(int)local_64, (P_00A97BB4 *)&D_00B606E0);
    *(int *)((char *)local_54f + 2) = local_44->f04;
    *(int *)((char *)local_54f + 6) = local_44->f06;
    *(int *)((char *)local_4Cg + 2) = local_44->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00B606DC = func_005D1B14((S_005D1B14_8 *)&D_0089CAC8, D_00BD27D8 + 112, 12, D_00B606DC);
    if (D_00DB2454) {
    } else {
        if (local_44->f02 < 4) {
            D_00B606D8++;
        } else {
            D_00B606E0 -= 0x800;
            D_00B606E8 -= 0x800;
        }
        local_44->f02++;
        if (local_44->f02 == 8) {
            local_44->f00 = 0xffff;
        }
    }
}
