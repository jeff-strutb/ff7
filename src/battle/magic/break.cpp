#include "game.h"

/* @draft 0x005A1CD0 ff7 func_005A1CD0 */
void func_005A1CD0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC718C) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008BF878;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/BREAK", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC718C, local_18e);
    }
}

/* @draft 0x005A1D60 ff7 func_005A1D60 */
void func_005A1D60(int arg0, int arg1)
{
    func_005A1CD0();
    func_005BFCAE(arg0, arg1, 0, (int)func_005A1D9A);
    func_005BFF63(32, func_005C00A2(arg0), 85);
}

/* @draft 0x005A1D9A ff7 func_005A1D9A */
void func_005A1D9A(int arg0)
{
    S_005A1D9A_m4 *local_4i;

    local_4i = (S_005A1D9A_m4 *)(func_005BEBC0((int)func_005A1E03) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = arg0;
    local_4i->f0C = func_005BFF24(arg0) / 2;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
}

/* @draft 0x005A1E03 ff7 func_005A1E03 */
void func_005A1E03(void)
{
    S_005A1E03_m8 *local_8a;
    S_005A1E03_m4 *local_4i;

    local_4i = (S_005A1E03_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = (S_005A1E03_m8 *)(func_005BEBC0((int)func_005A1F80) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f04;
            local_8a->f06 = 0;
            local_8a->f08 = local_4i->f08;
            local_8a->f0C = local_4i->f0C;
        }
        if (local_4i->f02 == 15) {
            local_8a = (S_005A1E03_m8 *)(func_005BEBC0((int)func_005A2170) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f04;
            local_8a->f06 = 0;
            local_8a->f08 = local_4i->f08;
            local_8a->f0C = local_4i->f0C;
        }
        if (local_4i->f02 == 20) {
            local_8a = (S_005A1E03_m8 *)(func_005BEBC0((int)func_005A235E) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f04;
            local_8a->f06 = 0;
            local_8a->f08 = local_4i->f08;
            local_8a->f0C = local_4i->f0C;
        }
        if (local_4i->f02 == 20) {
            func_005C00C8(local_4i->f00);
        }
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005A1F80 ff7 func_005A1F80 */
void func_005A1F80(void)
{
    S_00663133_8 *local_10i;
    S_005A1F80_mC *local_Cd;
    int local_8e;
    P_00A97BB4 *local_4i;

    local_Cd = (S_005A1F80_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BF8C8 = func_00688905(0, D_00BC718C);
    local_10i = (S_00663133_8 *)func_00660AC0(0);
    local_4i = (P_00A97BB4 *)((int)local_10i + 30);
    local_4i->f08 = (local_Cd->f02 * 848 / 25 + 256) * local_Cd->f0C >> 12;
    local_4i->f00 = local_4i->f08;
    local_4i->f04 = local_Cd->f02 * 896 / 25 * local_Cd->f0C >> 12;
    if (local_4i->f08 > 0x7fff) {
        local_4i->f08 = 0x7fff;
    }
    if (local_4i->f04 > 0x7fff) {
        local_4i->f04 = 0x7fff;
    }
    local_8e = local_Cd->f02;
    if (local_8e < 15) {
        D_008BF8D2 = 128;
    } else {
        local_8e -= 15;
        if (local_8e < 10) {
            D_008BF8D2 = local_8e * -128 / 10 + 128;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)D_00BC7190, (S_005D2B8F_C *)local_10i);
    local_10i->f12 = local_Cd->f04;
    local_10i->f16 = local_Cd->f06;
    local_10i->f1A = local_Cd->f08;
    func_00662E50((S_005D2B8F_C *)local_10i, local_4i);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00BC7188 = func_005D1B14((S_005D1B14_8 *)&D_008BF8C8, D_00BD27D8 + 112, 12, D_00BC7188);
    if (!D_00DB2454) {
        D_00BC7192 -= 192;
        local_Cd->f02++;
    }
}

/* @draft 0x005A2170 ff7 func_005A2170 */
void func_005A2170(void)
{
    int local_18;
    P_00A21A58 *local_14g;
    int local_10e;
    S_005A2170_mC *local_Cg;
    int local_8g;
    P_00A97BB4 *local_4i;

    local_Cg = (S_005A2170_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14g = func_00660AC0(0);
    local_4i = (P_00A97BB4 *)((int)local_14g + 30);
    local_8g = local_Cg->f02;
    if (local_8g < 5) {
        D_008BF8DC = 136;
        D_008BF8E2 = local_8g * -0x1000 / 5 + 0x1000;
        D_008BF8D8 = func_00688905(2, D_00BC718C);
    } else {
        local_8g -= 5;
        if (local_8g < 15) {
            D_008BF8DC = 128;
            D_008BF8E2 = 0;
            D_008BF8D8 = func_00688905(1, D_00BC718C);
        } else {
            local_8g -= 15;
            if (local_8g < 10) {
                D_008BF8DC = 136;
                D_008BF8E2 = (local_8g << 12) / 10;
                D_008BF8D8 = func_00688905(2, D_00BC718C);
            } else {
                local_Cg->f00 = 0xffff;
                return;
            }
        }
    }
    local_10e = local_Cg->f0C * 768 >> 12;
    if (local_10e <= 0x7fff) {
        local_18 = local_10e;
    } else {
        local_18 = 0x7fff;
    }
    local_4i->f08 = local_18;
    local_4i->f04 = local_18;
    local_4i->f00 = local_18;
    D_008BF8FA = local_Cg->f04;
    D_008BF902 = local_Cg->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_008BF8E8, (S_00660E0B_8 *)local_14g);
    func_00662E50((S_005D2B8F_C *)local_14g, local_4i);
    func_00663133((S_00663133_8 *)local_14g);
    func_006631C7((S_00660E0B_8 *)local_14g);
    D_00BC7188 = func_005D1B14((S_005D1B14_8 *)&D_008BF8D8, D_00BD27D8 + 112, 12, D_00BC7188);
    if (!D_00DB2454) {
        local_Cg->f02++;
    }
}

/* @draft 0x005A235E ff7 func_005A235E */
void func_005A235E(void)
{
    P_00A21A58 *local_10i;
    int local_Cd;
    S_005A235E_m8 *local_8e;
    int local_4i;

    local_8e = (S_005A235E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BF928 = func_00688905(3, D_00BC718C);
    local_10i = func_00660AC0(0);
    local_Cd = (local_8e->f02 * 0x1100 / 20 + 0x400) * local_8e->f0C >> 12;
    D_008BF918 = local_Cd <= 0x7fff ? local_Cd : 0x7fff;
    D_008BF908 = D_008BF918;
    D_008BF91A = local_8e->f04;
    D_008BF922 = local_8e->f08;
    local_4i = local_8e->f02;
    if (local_4i < 0) {
        D_008BF932 = 0;
    } else {
        local_4i = local_4i;
        if (local_4i < 20) {
            D_008BF932 = (local_4i << 12) / 20;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    func_00662E1F(0, 0, 0);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_008BF908, (S_00660E0B_8 *)local_10i);
    func_00663133((S_00663133_8 *)local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00BC7188 = func_005D1B14((S_005D1B14_8 *)&D_008BF928, D_00BD27D8 + 112, 12, D_00BC7188);
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}
