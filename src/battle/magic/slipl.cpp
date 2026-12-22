#include "game.h"

/* @draft 0x00588C80 ff7 func_00588C80 */
void func_00588C80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA383C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008A9F30;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/SLIPL", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA383C, local_18e);
    }
}

/* @draft 0x00588D10 ff7 func_00588D10 */
void func_00588D10(int arg0, int arg1)
{
    func_00588D25(arg0, arg1);
}

/* @draft 0x00588D25 ff7 func_00588D25 */
void func_00588D25(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_00588C80();
    func_005BFCAE(arg0, arg1, 1, (int)func_00588D7C);
    func_005BFF63(32, func_005C00A2(arg0), 73);
}

/* @draft 0x00588D7C ff7 func_00588D7C */
void func_00588D7C(int arg0)
{
    S_00588D7C_m18 *local_18i;
    S_00588D7C_m14 *local_14e;
    int unused_10k[3];
    int local_4i;

    local_18i = (S_00588D7C_m18 *)(func_005BEBC0((int)func_00588F75) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_18i + 4));
    local_18i->f06 -= local_18i->f06 >> 1;
    local_18i->f0E = 0;
    local_18i->f0C = 0;
    local_18i->f10 = D_00BD2828[arg0].f12 * 2;
    if (local_18i->f10 > 0x76c) {
        local_18i->f10 = 0x76c;
    }
    local_4i = local_18i->f10 / 38;
    local_18i->f12 = local_4i <= 0 ? 1 : local_4i;
    local_4i = -(local_18i->f06 * 3 / 55);
    local_18i->f14 = local_4i < 22 ? 22 : local_4i;
    local_18i->f16 = 0x400;
    local_4i = 188;
    local_18i->f18 = local_4i < 32 ? 32 : local_4i;
    local_18i->f1A = arg0;
    local_14e = (S_00588D7C_m14 *)(func_005BEBC0((int)func_0058929B) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_14e + 4) = *(Block8 *)((char *)local_18i + 4);
    local_14e->f10 = D_00BD2828[arg0].f12;
    local_14e->f12 = local_14e->f10 * 2;
    local_14e->f14 = D_00BD2828[arg0].f08 + D_00BD2828[arg0].f0A;
    local_14e->f14 = local_14e->f14 < 0x1000 ? 0x1000 : local_14e->f14;
}

/* @draft 0x00588F75 ff7 func_00588F75 */
void func_00588F75(void)
{
    s16 local_70i[2];
    s16 local_6C;
    S_00588F75_m68 *local_68g;
    s16 local_64h[2];
    s16 local_60e;
    int local_5Ci[8];
    int local_3Cg[4];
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

    local_68g = (S_00588F75_m68 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_70i[0] = 0x800;
    local_70i[1] = local_68g->f0C + 0x400;
    local_6C = 0;
    func_00662598((P_009E5084 *)(int)local_70i, (S_005D2B8F_C *)(int)local_3Cg);
    local_1Cc[0] = 0;
    local_1Cc[1] = local_68g->f0E;
    local_18a = 0;
    func_00662598((P_009E5084 *)(int)local_1Cc, (S_005D2B8F_C *)(int)local_5Ci);
    local_64h[0] = local_68g->f10;
    local_64h[1] = 0;
    local_60e = 0;
    func_006616C7((S_005D2B8F_C *)(int)local_5Ci, (P_009E5084 *)(int)local_64h, (S_006616C7_10 *)(int)(char *)((char *)local_2Ch + 2));
    *(int *)((char *)local_2Ch + 2) += local_68g->f04;
    *(int *)((char *)local_28b + 2) += local_68g->f06;
    *(int *)((char *)local_28b + 6) += local_68g->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Cg, (S_00660E0B_8 *)(int)local_5Ci);
    local_8i = local_68g->f16;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_5Ci, (P_00A97BB4 *)(int)&local_10o);
    func_00663133((S_00663133_8 *)(int)local_5Ci);
    func_006631C7((S_00660E0B_8 *)(int)local_5Ci);
    local_14n->f00 = func_00688905(0, D_00BA383C);
    local_14n->f04 = 8;
    local_14n->f08 = 0;
    local_14n->f0A = 128;
    local_14n->f0C = 32;
    local_14n->f0E = 0;
    if (local_68g->f02 < 6) {
        local_14n->f0A -= (6 - local_68g->f02) * 21;
    } else if (local_68g->f02 >= 38) {
        local_14n->f0A -= (local_68g->f02 - 38) * 7;
    }
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_68g->f02 >= 55) {
        local_68g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_68g->f02 == 38) {
            func_005C00C8(local_68g->f1A);
        }
        local_68g->f0C -= 256;
        if (local_68g->f02 >= 32) {
            local_68g->f0C += (local_68g->f02 - 32) * 11;
        }
        local_68g->f0E -= 256;
        local_68g->f10 -= local_68g->f12;
        if (local_68g->f10 <= 0) {
            local_68g->f10 = 0;
        }
        local_68g->f06 -= local_68g->f14;
        if (local_68g->f02 >= 38) {
            local_68g->f06 -= local_68g->f14;
        }
        local_68g->f16 += local_68g->f18;
        if (local_68g->f02 >= 38) {
            local_68g->f16 += local_68g->f18 >> 1;
        }
        local_68g->f02++;
    }
}

/* @draft 0x0058929B ff7 func_0058929B */
void func_0058929B(void)
{
    S_0058929B_mC *local_Cb;
    S_0058929B_m8 *local_8;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_Cb = (S_0058929B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_Cb->f02 > 8) {
            for (local_4i = 0; local_4i < 2; local_4i++) {
                local_8 = (S_0058929B_m8 *)(func_005BEBC0((int)func_005893D1) * 32 + (int)&D_00BECDC8[0].f00);
                local_8->f04 = local_Cb->f04 + rand() % local_Cb->f12 - local_Cb->f10;
                local_8->f06 = local_Cb->f06 + rand() % local_Cb->f12 - local_Cb->f10;
                local_8->f08 = local_Cb->f08 + rand() % local_Cb->f12 - local_Cb->f10;
                local_8->f14 = local_Cb->f14;
                local_8->f12 = local_8->f14;
            }
        }
        if (local_Cb->f02 > 30) {
            local_Cb->f00 = 0xffff;
        }
        local_Cb->f02++;
    }
}

/* @draft 0x005893D1 ff7 func_005893D1 */
void func_005893D1(void)
{
    S_005893D1_m8 *local_8a;
    int unused_4m;

    local_8a = (S_005893D1_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A9F4C = local_8a->f02 * 32;
    D_008A9F60 = local_8a->f12;
    D_008A9F68 = local_8a->f14;
    func_005D2A15((P_009E5084 *)((int)local_8a + 4), -(local_8a->f12 >> 4), (S_005D2B8F_C *)&D_008A9F60);
    func_00663133((S_00663133_8 *)&D_008A9F60);
    func_006631C7((S_00660E0B_8 *)&D_008A9F60);
    D_008A9F58 = func_00428470(1, D_0099F688);
    func_005D2532((S_005D2532_8 *)D_008A9F48, D_00BD27D8 + 112, 12, 0);
    if (!D_00DB2454) {
        local_8a->f02++;
        if (local_8a->f02 >= 7) {
            local_8a->f00 = 0xffff;
        }
    }
}
