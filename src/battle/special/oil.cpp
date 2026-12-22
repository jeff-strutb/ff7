#include "game.h"

/* @draft 0x00549360 ff7 func_00549360 */
void func_00549360(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5F760) {
        local_E4o = 12;
        local_4i = (S_00428FFC_mC *)D_0089B130;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/OIL", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5F760, local_18e);
    }
}

/* @draft 0x005493F0 ff7 func_005493F0 */
void func_005493F0(int arg0, int arg1)
{
    func_00549405(arg0, arg1);
}

/* @draft 0x00549405 ff7 func_00549405 */
void func_00549405(int arg0, int arg1)
{
    func_00549360();
    func_005BFCAE(arg0, arg1, 4, (int)func_0054943A);
    func_00430CA2(213, arg1, 0);
}

/* @draft 0x0054943A ff7 func_0054943A */
void func_0054943A(int arg0, int arg1)
{
    S_0054943A_m8 *local_8a;
    int unused_4m;

    local_8a = (S_0054943A_m8 *)(func_005BEBC0((int)func_005494B2) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_8a + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 12));
    local_8a->f1C = arg0;
}

/* @draft 0x005494B2 ff7 func_005494B2 */
void func_005494B2(void)
{
    int unused_48d[11];
    S_005494B2_m1C *local_1Cl;
    int unused_18a;
    s16 local_14e;
    s16 local_10c;
    S_005494B2_mC *local_Ch;
    s16 local_8g[2];
    s16 local_4i;

    local_Ch = (S_005494B2_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Ch->f02) {
            local_1Cl = (S_005494B2_m1C *)(func_005BEBC0((int)func_005499B3) * 32 + (int)&D_00BECDC8[0].f00);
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
        if (local_Ch->f02 == 15) {
            local_1Cl = (S_005494B2_m1C *)(func_005BEBC0((int)func_00549B40) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cl->f04 = local_Ch->f0C;
            local_1Cl->f06 = 0;
            local_1Cl->f08 = local_Ch->f10;
            func_00430CA2(10, local_Ch->f1C, 0);
        }
        if (local_Ch->f02 == 40) {
            func_005C00C8(local_Ch->f1C);
        }
        if (local_Ch->f02 > 4 && local_Ch->f02 < 9) {
            for (local_14e = 0; local_14e < 2; local_14e++) {
                local_1Cl = (S_005494B2_m1C *)(func_005BED02((int)func_00549876) * 32 + (int)&D_00BEDA50[0].f00);
                func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Cl + 4));
                local_1Cl->f04 += rand() % 0x4b0 - 600;
                local_1Cl->f06 += rand() % 0x4b0 - 600;
                local_1Cl->f08 += rand() % 0x4b0 - 600;
                local_1Cl->f1A = 0;
            }
            local_1Cl = (S_005494B2_m1C *)(func_005BED02((int)func_00549876) * 32 + (int)&D_00BEDA50[0].f00);
            func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Cl + 4));
            local_1Cl->f04 += rand() % 600 - 300;
            local_1Cl->f06 += rand() % 600 - 300;
            local_1Cl->f08 += rand() % 600 - 300;
            local_1Cl->f1A = 1;
        }
        local_Ch->f02++;
        if (local_Ch->f02 == 50) {
            local_Ch->f00 = 0xffff;
        }
    }
}

/* @draft 0x00549876 ff7 func_00549876 */
void func_00549876(void)
{
    S_00663133_8 *local_8a;
    S_00549876_m4 *local_4i;

    local_4i = (S_00549876_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f1A ? 0x2000 : 0x1800, 0);
    D_0089B22C = local_4i->f02;
    D_0089B22A = local_4i->f1A - 4 ? 96 : 64;
    D_0089B229 = D_0089B22A;
    D_0089B228 = D_0089B229;
    D_0089B220 = func_00688985(D_0089B230[local_4i->f1A], D_00B5F760);
    D_0089B224 = func_00688945(D_0089B230[local_4i->f1A], D_00B5F760);
    if (local_8a->f1A > 0) {
        D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089B220, D_00BD27D8 + 112, 12, D_00BEC990);
    }
    if (D_00DB2454) {
    } else if (D_0089B220) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089B220->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005499B3 ff7 func_005499B3 */
void func_005499B3(void)
{
    int local_64[4];
    int local_54f[2];
    int local_4Cg[2];
    S_005499B3_m44 *local_44;
    int local_40o[8];
    int local_20m[8];

    local_44 = (S_005499B3_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089B238 = func_00688905(0, D_00B5F760);
    func_005D2B8F((P_00A76A1C *)((int)local_44 + 12), (S_005D2B8F_C *)(int)local_40o);
    func_0066239E((P_00B3F1F0 *)D_0089B258, (S_00663133_8 *)(int)local_64);
    func_00661AF5((S_005D2B8F_C *)(int)local_40o, (S_005D2B8F_C *)(int)local_64, (S_00663133_8 *)(int)local_64);
    D_0089B24C = local_44->f18 * D_0089B260 / 4;
    func_00662E50((S_005D2B8F_C *)(int)local_64, (P_00A97BB4 *)&D_0089B248);
    *(int *)((char *)local_54f + 2) = local_44->f04;
    *(int *)((char *)local_54f + 6) = local_44->f06;
    *(int *)((char *)local_4Cg + 2) = local_44->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00B5F75C = func_005D1B14((S_005D1B14_8 *)&D_0089B238, D_00BD27D8 + 112, 12, D_00B5F75C);
    if (D_00DB2454) {
    } else {
        if (local_44->f02 < 4) {
            D_0089B260++;
        } else {
            D_0089B248 -= 0x800;
            D_0089B250 -= 0x800;
        }
        local_44->f02++;
        if (local_44->f02 == 8) {
            local_44->f00 = 0xffff;
        }
    }
}

/* @draft 0x00549B40 ff7 func_00549B40 */
void func_00549B40(void)
{
    s16 local_74j[2];
    s16 local_70;
    int unused_6Ce[2];
    int local_64e[4];
    int local_54c[2];
    int local_4Cg[2];
    int unused_44m[4];
    S_00549B40_m34 *local_34c;
    int local_30a[8];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34c = (S_00549B40_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74j[0] = 0x400;
    local_70 = 0;
    local_74j[1] = local_70;
    func_00662598((P_009E5084 *)(int)local_74j, (S_005D2B8F_C *)(int)local_64e);
    local_8h = 0x2800;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_64e, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_54c + 2) = local_34c->f04;
    *(int *)((char *)local_54c + 6) = local_34c->f06;
    *(int *)((char *)local_4Cg + 2) = local_34c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64e, (S_00660E0B_8 *)(int)local_30a);
    D_0089B268 = func_00688905(D_0089B278[local_34c->f02 % 8], D_00B5F760);
    D_0089B272 = D_00B5F764 * 12;
    func_00663133((S_00663133_8 *)(int)local_30a);
    func_006631C7((S_00660E0B_8 *)(int)local_30a);
    D_00B5F75C = func_005D1B14((S_005D1B14_8 *)&D_0089B268, D_00BD27D8 + 112, 12, D_00B5F75C);
    if (D_00DB2454) {
    } else {
        if (local_34c->f02 < 8) {
            D_00B5F764++;
        }
        if (local_34c->f02 > 12) {
            D_00B5F764--;
        }
        local_34c->f02++;
        if (local_34c->f02 == 20) {
            local_34c->f00 = 0xffff;
        }
    }
}
