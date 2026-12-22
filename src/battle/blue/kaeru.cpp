#include "game.h"

/* @draft 0x0056FF40 ff7 func_0056FF40 */
void func_0056FF40(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B96820) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A0DC0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/kaeru", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B96820, local_18e);
    }
}

/* @draft 0x0056FFD0 ff7 func_0056FFD0 */
void func_0056FFD0(int arg0, int arg1)
{
    func_0056FF40();
    func_0056FFEA(arg0, arg1);
}

/* @draft 0x0056FFEA ff7 func_0056FFEA */
void func_0056FFEA(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B96108 = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_00570090);
    D_00B9610C = 0;
    func_005BFF63(32, func_005C00A2(arg0), 155);
}

/* @draft 0x00570090 ff7 func_00570090 */
void func_00570090(void)
{
    S_00570090_mC *local_Cb;
    S_00570090_m8 *local_8;
    int local_4i;

    local_Cb = (S_00570090_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb->f00 = 0xffff;
    local_Cb = (S_00570090_mC *)(func_005BEBC0((int)func_005701B4) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B96108, D_00BD2828[D_00B96108].f2B, (P_00BADF18 *)((int)local_Cb + 4));
    local_4i = D_00BD2828[D_00B96108].f12 + 224;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_Cb->f0C = local_4i;
    local_Cb->f0E = local_Cb->f0C * 2;
    local_Cb->f10 = -(local_Cb->f06 * 2);
    local_Cb->f14 = (local_4i << 12) / 450;
    local_8 = (S_00570090_m8 *)(func_005BEBC0((int)func_005704A1) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_8 + 4) = *(Block8 *)((char *)local_Cb + 4);
    local_8->f0C = (local_4i << 12) / 0x5dc;
    local_8->f0E = local_4i;
}

/* @draft 0x005701B4 ff7 func_005701B4 */
void func_005701B4(void)
{
    S_005701B4_m18 *local_18;
    S_005701B4_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int unused_4m;

    if (D_00DB2454) {
    } else {
        local_18 = (S_005701B4_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_18->f02 > 17 && local_18->f02 < 54) {
            local_Cg = D_00B9610C;
            local_14g = (S_005701B4_m14 *)(func_005BEBC0((int)func_00570387) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f18 = local_Cg;
            for (local_8g = 0; local_8g < 4; local_8g++) {
                local_10e = rand() % 0x1000 + 0x800;
                D_00B96110[local_Cg].f00 = local_18->f04 + rand() % local_18->f0E - local_18->f0C;
                D_00B96110[local_Cg].f02 = -(rand() % local_18->f10);
                D_00B96110[local_Cg].f04 = local_18->f08 + rand() % local_18->f0E - local_18->f0C;
                D_00B96110[local_Cg].f06 = local_18->f14 * local_10e >> 12;
                local_Cg++;
                if (local_Cg >= 222) {
                    local_Cg = 0;
                }
            }
            D_00B9610C = local_Cg;
        }
        if (local_18->f02 == 17) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_18 + 4)), 308);
        }
        if (local_18->f02 == 30) {
            func_005C00C8(D_00B96108);
        }
        if (local_18->f02 >= 60) {
            local_18->f00 = 0xffff;
        }
        local_18->f02++;
    }
}

/* @draft 0x00570387 ff7 func_00570387 */
void func_00570387(void)
{
    S_00570387_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00570387_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A0DF4 = local_Cb->f02;
    local_8 = local_Cb->f18;
    D_008A0DE8 = func_00688985(0, D_00B96820);
    D_008A0DEC = func_00688945(0, D_00B96820);
    for (local_4i = 0; local_4i < 4; local_4i++) {
        func_005D2AB4((P_009E5084 *)((int)&D_00B96110[0].f00 + local_8 * 8), D_00B96110[local_8].f06, -(D_00B96110[local_8].f06 >> 2));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A0DE8, D_00BD27D8 + 112, 12, D_00C10118);
        local_8++;
        if (local_8 >= 222) {
            local_8 = 0;
        }
    }
    if (local_Cb->f02 >= 11) {
        local_Cb->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_Cb->f02++;
    }
}

/* @draft 0x005704A1 ff7 func_005704A1 */
void func_005704A1(void)
{
    S_005704A1_m40 *local_40k;
    S_005704A1_m3C *local_3Cl;
    int local_38f;
    int local_34e;
    int local_30b;
    int unused_2Co[2];
    int local_24n[4];
    int local_14[4];
    int local_4i;

    local_40k = (S_005704A1_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_38f = D_00BE3808 - local_40k->f04;
    local_34e = 0;
    local_30b = D_00BE380C - local_40k->f08;
    func_00663370((P_00A21A58 *)(int)&local_38f, (P_00A21A58 *)(int)local_14);
    local_4i = func_005D31B0((P_00A97BB4 *)D_008A0E08, (P_00A97BB4 *)(int)local_14, (P_00A21A58 *)(int)local_24n);
    func_005D3261(local_4i, (S_005D3261_C *)D_00B96800, (S_005D3261_10 *)(int)local_24n);
    if (D_00DB2454) {
    } else {
        if (local_40k->f02 >= 1 && local_40k->f02 <= 20) {
            local_3Cl = (S_005704A1_m3C *)(func_005BEBC0((int)func_005705F8) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_3Cl + 4) = *(Block8 *)((char *)local_40k + 4);
            local_3Cl->f0C = local_40k->f0C;
            local_3Cl->f10 = (7 - (local_40k->f02 & 7)) * 512;
            local_3Cl->f12 = 96;
            local_3Cl->f16 = local_40k->f0E >> 2;
            local_3Cl->f14 = local_3Cl->f16;
        }
        if (local_40k->f02 > 20) {
            local_40k->f00 = 0xffff;
        }
        local_40k->f02++;
    }
}

/* @draft 0x005705F8 ff7 func_005705F8 */
void func_005705F8(void)
{
    int local_38g[8];
    S_005705F8_m18 *local_18f;
    s16 local_14d[2];
    s16 local_10c;
    s16 local_Ch[2];
    s16 local_8g;
    u8 local_4i;

    local_18f = (S_005705F8_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ch[0] = 0;
    local_Ch[1] = 0;
    local_8g = local_18f->f10;
    local_14d[0] = 0;
    local_14d[1] = -local_18f->f14;
    local_10c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_Ch, (S_00663133_8 *)(int)local_38g);
    func_006617FF((S_005D2B8F_C *)(int)local_38g, (P_009E5084 *)(int)local_14d, (P_00BADF18 *)(int)local_14d);
    func_006617FF((S_005D2B8F_C *)D_00B96800, (P_009E5084 *)(int)local_14d, (P_00BADF18 *)(int)local_14d);
    local_14d[0] += local_18f->f04;
    local_14d[1] += local_18f->f06;
    local_10c += local_18f->f08;
    if (local_18f->f02 >= 8) {
        local_4i = 128 - (local_18f->f02 - 8) * 32;
        D_008A0E02 = local_4i;
        D_008A0E01 = D_008A0E02;
        D_008A0E00 = D_008A0E01;
    }
    func_005D2AB4((P_009E5084 *)(int)local_14d, local_18f->f0C, -(local_18f->f0C >> 2));
    D_008A0DF8 = func_00688985(1, D_00B96820);
    D_008A0DFC = func_00688945(1, D_00B96820);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A0DF8, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_18f->f02 >= 12) {
        local_18f->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_18f->f10 += local_18f->f12;
        local_18f->f14 += local_18f->f16;
        local_18f->f02++;
    }
}
