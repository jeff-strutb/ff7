#include "game.h"

/* @draft 0x005AA880 ff7 func_005AA880 */
void func_005AA880(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC7514) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_008E8EC0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/GRAV2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC7514, local_18e);
    }
}

/* @draft 0x005AA910 ff7 func_005AA910 */
void func_005AA910(int arg0, int arg1)
{
    func_005AA880();
    func_005BFCAE(arg0, arg1, 8, (int)func_005AA931);
}

/* @draft 0x005AA931 ff7 func_005AA931 */
void func_005AA931(s16 arg0, s16 arg1)
{
    S_005AA931_m4 *local_4i;

    local_4i = (S_005AA931_m4 *)(func_005BEBC0((int)func_005AA96A) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
}

/* @draft 0x005AA96A ff7 func_005AA96A */
void func_005AA96A(void)
{
    S_005AA96A_m10 *local_10i;
    S_005AA96A_mC *local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_Cd = (S_005AA96A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cd->f02) {
            local_10i = (S_005AA96A_m10 *)(func_005BEBC0((int)func_005AACCC) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cd->f06, D_00BD2828[local_Cd->f06].f2B, (P_00BADF18 *)((int)local_10i + 8));
            func_005D2D70(local_Cd->f04, D_00BD2828[local_Cd->f04].f2B, (P_00BADF18 *)(int)local_8e);
            local_10i->f10 = (local_8e[0] - local_10i->f08) / 8;
            local_10i->f12 = (local_8e[1] - local_10i->f0A) / 8;
            local_10i->f14 = (local_4i - local_10i->f0C) / 8;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_10i + 8)), 80);
        }
        if (local_Cd->f02 == 8) {
            local_10i = (S_005AA96A_m10 *)(func_005BEBC0((int)func_005AAE59) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cd->f04, D_00BD2828[local_Cd->f04].f2B, (P_00BADF18 *)((int)local_10i + 8));
            local_10i->f18 = -D_00BD2828[local_Cd->f04].f12;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_10i + 8)), 75);
        }
        if (local_Cd->f02 == 8) {
            func_005D2D70(local_Cd->f04, D_00BD2828[local_Cd->f04].f2B, (P_00BADF18 *)(int)local_8e);
            local_10i = (S_005AA96A_m10 *)(func_005BEBC0((int)func_005AAF88) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 8) = *(Block8 *)local_8e;
            local_10i->f18 = -D_00BD2828[local_Cd->f04].f12;
            local_10i->f14 = 0;
            local_10i->f12 = 0;
            local_10i->f10 = 0;
            local_10i = (S_005AA96A_m10 *)(func_005BEBC0((int)func_005AAF88) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 8) = *(Block8 *)local_8e;
            local_10i->f18 = -D_00BD2828[local_Cd->f04].f12;
            local_10i->f10 = 0;
            local_10i->f12 = 0x400;
            local_10i->f14 = 0;
        }
        if (local_Cd->f02 == 8) {
            local_10i = (S_005AA96A_m10 *)(func_005BEBC0((int)func_005AB1C5) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cd->f04, D_00BD2828[local_Cd->f04].f2B, (P_00BADF18 *)((int)local_10i + 8));
            local_10i->f18 = -D_00BD2828[local_Cd->f04].f12;
        }
        if (local_Cd->f02 == 8) {
            func_005C00C8(local_Cd->f04);
        }
        if (local_Cd->f02 >= 8) {
            local_Cd->f00 = 0xffff;
        }
        local_Cd->f02++;
    }
}

/* @draft 0x005AACCC ff7 func_005AACCC */
void func_005AACCC(void)
{
    int local_8a;
    S_005AACCC_m4 *local_4i;

    local_4i = (S_005AACCC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f08 += local_4i->f10;
        local_4i->f0A += local_4i->f12;
        local_4i->f0C += local_4i->f14;
        local_8a = func_005BEBC0((int)func_005AAD8C) * 32 + (int)&D_00BECDC8[0].f00;
        *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        local_4i->f02++;
        if (local_4i->f02 >= 8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005AAD8C ff7 func_005AAD8C */
void func_005AAD8C(void)
{
    S_00663133_8 *local_8a;
    S_005AAD8C_m4 *local_4i;

    local_4i = (S_005AAD8C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E8F28 = func_00688985(0, D_00BC7514);
    D_008E8F2C = func_00688945(0, D_00BC7514);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0xd00, 0);
    if (local_8a->f1A > 0) {
        D_008E8F34 = local_4i->f02;
        D_00BC7510 = func_005D1F6B((S_005D1F6B_8 *)&D_008E8F28, D_00BD27D8 + 112, 12, D_00BC7510);
    }
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 5) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005AAE59 ff7 func_005AAE59 */
void func_005AAE59(void)
{
    S_00663133_8 *local_10i;
    S_005AAE59_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_005AAE59_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_Cd->f02 * -0x3000 / 40 + 0x3000;
    local_8e = local_Cd->f02;
    if (local_8e < 20) {
        D_008E8F42 = local_8e * 128 / 20;
        D_008E8F41 = D_008E8F42;
        D_008E8F40 = D_008E8F41;
    } else {
        local_8e -= 20;
        if (local_8e < 20) {
            D_008E8F42 = 128;
            D_008E8F41 = D_008E8F42;
            D_008E8F40 = D_008E8F41;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    D_008E8F48 = func_00688945(4, D_00BC7514);
    local_10i = func_005D2AB4((P_009E5084 *)((int)local_Cd + 8), local_4i, local_Cd->f18);
    if (local_10i->f1A > 0) {
        D_00BC7510 = func_005D2532((S_005D2532_8 *)D_008E8F38, D_00BD27D8 + 112, 12, D_00BC7510);
    }
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x005AAF88 ff7 func_005AAF88 */
void func_005AAF88(void)
{
    int local_34h[8];
    int local_14g;
    S_005AAF88_m10 *local_10e;
    s16 local_Cg[2];
    s16 local_8g;
    int local_4i;

    local_10e = (S_005AAF88_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_10e->f02;
    if (local_4i < 5) {
        D_008E8F5A = local_4i * 128 / 5;
        D_008E8F59 = D_008E8F5A;
        D_008E8F58 = D_008E8F59;
    } else {
        local_4i -= 5;
        if (local_4i < 15) {
            D_008E8F5A = 128;
            D_008E8F59 = D_008E8F5A;
            D_008E8F58 = D_008E8F59;
        } else {
            local_4i -= 15;
            if (local_4i < 5) {
                D_008E8F5A = local_4i * -128 / 5 + 128;
                D_008E8F59 = D_008E8F5A;
                D_008E8F58 = D_008E8F59;
            } else {
                local_10e->f00 = 0xffff;
                return;
            }
        }
    }
    D_008E8F60 = func_00688945(4, D_00BC7514);
    for (local_14g = 0; local_14g < 16; local_14g++) {
        local_Cg[0] = func_00661FF8((local_14g << 12) / 16) * 500 >> 12;
        local_Cg[1] = func_00661FBD((local_14g << 12) / 16) * 500 >> 12;
        local_8g = 0;
        func_00662598((P_009E5084 *)((int)local_10e + 16), (S_005D2B8F_C *)(int)local_34h);
        func_006617FF((S_005D2B8F_C *)(int)local_34h, (P_009E5084 *)(int)local_Cg, (P_00BADF18 *)(int)local_Cg);
        local_Cg[0] += local_10e->f08;
        local_Cg[1] += local_10e->f0A;
        local_8g += local_10e->f0C;
        func_005D2AB4((P_009E5084 *)(int)local_Cg, 0x600, local_10e->f18);
        D_00BC7510 = func_005D2532((S_005D2532_8 *)D_008E8F50, D_00BD27D8 + 112, 12, D_00BC7510);
    }
    if (!D_00DB2454) {
        local_10e->f10 += 80;
        local_10e->f12 += 64;
        local_10e->f14 += 80;
        local_10e->f02++;
    }
}

/* @draft 0x005AB1C5 ff7 func_005AB1C5 */
void func_005AB1C5(void)
{
    S_005AB1C5_m8 *local_8a;
    int local_4i;

    local_8a = (S_005AB1C5_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8a->f02;
    if (local_4i < 5) {
        D_008E8F72 = local_4i * 128 / 5;
        D_008E8F71 = D_008E8F72;
        D_008E8F70 = D_008E8F71;
    } else {
        local_4i -= 5;
        if (local_4i < 35) {
            D_008E8F72 = 128;
            D_008E8F71 = D_008E8F72;
            D_008E8F70 = D_008E8F71;
        } else {
            local_4i -= 35;
            if (local_4i < 5) {
                D_008E8F72 = local_4i * -128 / 5 + 128;
                D_008E8F71 = D_008E8F72;
                D_008E8F70 = D_008E8F71;
            } else {
                local_8a->f00 = 0xffff;
                return;
            }
        }
    }
    D_008E8F68 = func_00688985(1, D_00BC7514);
    D_008E8F6C = func_00688945(1, D_00BC7514);
    if (D_008E8F68) {
        D_008E8F68->f20 = func_00688945(1, D_00BC7514);
        *(int *)((char *)D_008E8F68 + 36) = (int)func_00688945(2, D_00BC7514);
        *(int *)((char *)D_008E8F68 + 40) = (int)func_00688945(3, D_00BC7514);
    }
    D_008E8F74 = local_8a->f02 % 12;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), 0x2000, local_8a->f18);
    D_00BC7510 = func_005D1F6B((S_005D1F6B_8 *)&D_008E8F68, D_00BD27D8 + 112, 12, D_00BC7510);
    if (!D_00DB2454) {
        local_8a->f02++;
    }
}
