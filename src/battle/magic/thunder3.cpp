#include "game.h"

/* @draft 0x005B76A0 ff7 func_005B76A0 */
void func_005B76A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD2458) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_008F3BA8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/THUNDER3", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD2458, local_18e);
    }
}

/* @draft 0x005B7730 ff7 func_005B7730 */
void func_005B7730(int arg0, int arg1)
{
    func_005B76A0();
    D_00BD2454 = func_00666D07();
    func_005B7754(arg0, arg1);
}

/* @draft 0x005B7754 ff7 func_005B7754 */
void func_005B7754(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_005B777E);
    func_005BFF63(32, 64, 70);
}

/* @draft 0x005B777E ff7 func_005B777E */
void func_005B777E(int arg0, s16 arg1)
{
    S_005B777E_m4 *local_4i;

    local_4i = (S_005B777E_m4 *)(func_005BEBC0((int)func_005B77DB) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
}

/* @draft 0x005B77DB ff7 func_005B77DB */
void func_005B77DB(void)
{
    S_005B77DB_m1C *local_1Ck;
    S_005B77DB_m18 *local_18f;
    int local_14d;
    S_005B77DB_m10 *local_10c;
    s16 local_Ch[2];
    s16 local_8g;
    int local_4i;

    local_10c = (S_005B77DB_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_10c->f02) {
            func_005BFBD5(0x800, 4);
            D_00BF7578 = 0;
            D_00BF7579 = 0;
            D_00BF757A = 0;
        }
        local_4i = local_10c->f02 - 4;
        if (!local_4i) {
            local_18f = (S_005B77DB_m18 *)(func_005BEBC0((int)func_005B7BDA) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f08 = local_10c->f08;
            local_18f->f0A = 0;
            local_18f->f0C = local_10c->f0C;
            local_18f->f18 = -D_00BD2828[local_10c->f04].f12;
        }
        if (local_4i == 4) {
            func_005C00C8(local_10c->f04);
        }
        if (local_4i >= 2 && local_4i < 3) {
            for (local_14d = 0; local_14d < 10; local_14d++) {
                local_1Ck = (S_005B77DB_m1C *)(func_005BEBC0((int)func_005B7D70) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ck->f04 = local_10c->f08;
                local_1Ck->f06 = 0;
                local_1Ck->f08 = local_10c->f0C;
                local_1Ck->f0C = rand() % 200 - 100;
                local_1Ck->f0E = -(rand() % 200 + 200);
                local_1Ck->f10 = rand() % 200 - 100;
                local_1Ck->f18 = rand() % 40 - 20;
                local_1Ck->f19 = rand() % 20 - 10;
                local_1Ck->f1A = rand() % 10 - 5;
                local_1Ck->f1C = rand() % 0x1e00 + 512;
                local_1Ck->f00 = 0;
            }
        }
        if (local_4i >= 0 && local_4i < 16) {
            for (local_14d = 0; local_14d < 3; local_14d++) {
                local_Ch[0] = local_10c->f08 + rand() % 0x640 + (-800);
                local_Ch[1] = 0;
                local_8g = local_10c->f0C + rand() % 0x640 + (-800);
                func_005BE686((int)local_Ch, 0x3000, 0x3000);
            }
        }
        if (local_4i >= 1 && local_4i < 16) {
            for (local_14d = 0; local_14d < 1; local_14d++) {
                local_18f = (S_005B77DB_m18 *)(func_005BEBC0((int)func_005B80E5) * 32 + (int)&D_00BECDC8[0].f00);
                local_18f->f08 = local_10c->f08 + rand() % 0x7d0 + (-1000);
                local_18f->f0A = local_10c->f0A + rand() % 0x7d0 + (-1000);
                local_18f->f0C = local_10c->f0C + rand() % 0x7d0 + (-1000);
            }
        }
        if (local_4i == 2) {
            local_18f = (S_005B77DB_m18 *)(func_005BEBC0((int)func_005B81BD) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 8) = *(Block8 *)((char *)local_10c + 8);
            local_18f->f14 = 0;
            local_18f->f12 = 0;
            local_18f->f10 = 0;
        }
        if (local_4i == 2) {
            local_18f = (S_005B77DB_m18 *)(func_005BEBC0((int)func_005B837B) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f08 = local_10c->f08;
            local_18f->f0A = 0;
            local_18f->f0C = local_10c->f0C;
        }
        if (local_4i == 30) {
            func_005BFBD5(0, 4);
            local_10c->f00 = 0xffff;
        }
        local_10c->f02++;
    }
}

/* @draft 0x005B7BDA ff7 func_005B7BDA */
void func_005B7BDA(void)
{
    P_00824EA0 *local_18;
    P_00824EA0 *local_14g;
    u8 local_10e[4];
    S_005B7BDA_m8 *local_8g;
    int local_4i;

    local_8g = (S_005B7BDA_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18 = 0;
    local_14g = 0;
    local_10e[0] = 128;
    local_10e[1] = 128;
    local_10e[2] = 128;
    local_10e[3] = 46;
    s16 local_Cg[2] = {0};
    local_18 = func_00688985(0, D_00BD2458);
    local_14g = func_00688945(0, D_00BD2458);
    local_4i = local_8g->f02;
    if (local_4i < 0) {
        D_008F3C20 = 256;
    } else {
        local_4i = local_4i;
        if (local_4i < 0) {
            D_008F3C20 = local_4i * 0x2400 / 0 + 256;
        } else {
            local_4i = local_4i;
            if (local_4i < 1) {
                D_008F3C20 = 0x2500;
            } else {
                local_4i--;
                if (local_4i < 8) {
                    D_008F3C20 = 0 * local_4i / 8 + 0x2500;
                    local_10e[2] = 128 - local_4i * 128 / 8;
                    local_10e[1] = local_10e[2];
                    local_10e[0] = local_10e[1];
                } else {
                    local_8g->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    func_005D2A15((P_009E5084 *)((int)local_8g + 8), local_8g->f18, (S_005D2B8F_C *)&D_008F3C20);
    func_00663133((S_00663133_8 *)&D_008F3C20);
    func_006631C7((S_00660E0B_8 *)&D_008F3C20);
    D_00BD2454 = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)(int)&local_18, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BD2454);
    if (!D_00DB2454) {
        local_8g->f02++;
    }
}

/* @draft 0x005B7D70 ff7 func_005B7D70 */
void func_005B7D70(void)
{
    s16 local_3Cn[2];
    s16 local_38h;
    int local_34f[4];
    int local_24d[2];
    int local_1Ch[2];
    S_005B7D70_m14 *local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_14c = (S_005B7D70_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_14c->f00 < 1) {
        D_008F3C44 = 128;
        D_008F3C4A = 0;
        D_008F3C40 = func_00688905(1, D_00BD2458);
    } else {
        D_008F3C44 = 136;
        D_008F3C4A = (local_14c->f02 << 12) / 8;
        D_008F3C40 = func_00688905(2, D_00BD2458);
    }
    if (D_0099F688) {
        D_008F3C50 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_008F3C50 = 0;
    }
    local_3Cn[0] = local_14c->f14 * 16;
    local_3Cn[1] = local_14c->f15 * 16;
    local_38h = local_14c->f16 * 16;
    func_00662598((P_009E5084 *)(int)local_3Cn, (S_005D2B8F_C *)(int)local_34f);
    *(int *)((char *)local_24d + 2) = local_14c->f04;
    *(int *)((char *)local_24d + 6) = local_14c->f06;
    *(int *)((char *)local_1Ch + 2) = local_14c->f08;
    local_8h = local_14c->f1C;
    local_Ci = local_8h;
    local_10a = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_34f, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34f, (S_00660E0B_8 *)(int)local_34f);
    func_00663133((S_00663133_8 *)(int)local_34f);
    func_006631C7((S_00660E0B_8 *)(int)local_34f);
    func_00662E1F(0, 0, 0);
    D_00BD2454 = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_008F3C40, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BD2454);
    D_008F3C72 = local_14c->f04;
    D_008F3C76 = 0;
    D_008F3C7A = local_14c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_008F3C60, (S_00660E0B_8 *)(int)local_34f);
    func_00663133((S_00663133_8 *)(int)local_34f);
    func_006631C7((S_00660E0B_8 *)(int)local_34f);
    D_008F3C5A = D_008F3C4A;
    D_00BD2454 = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_008F3C50, D_00BD27D8 + 0x4078, 1, (S_0044246C_m50 *)D_00BD2454);
    if (!D_00DB2454) {
        if (local_14c->f00 >= 1 && (++local_14c->f02) >= 8) {
            local_14c->f00 = 0xffff;
        } else {
            local_14c->f04 += local_14c->f0C;
            local_14c->f06 += local_14c->f0E;
            local_14c->f08 += local_14c->f10;
            local_14c->f0E += 30;
            if (local_14c->f06 > 0) {
                local_14c->f06 = -local_14c->f06;
                local_14c->f0E = -local_14c->f0E / 4;
                local_14c->f0C >>= 1;
                local_14c->f10 >>= 1;
                local_14c->f18 >>= 1;
                local_14c->f19 >>= 1;
                local_14c->f1A >>= 1;
                local_14c->f00++;
            }
            local_14c->f14 += local_14c->f18;
            local_14c->f15 += local_14c->f19;
            local_14c->f16 += local_14c->f1A;
        }
    }
}

/* @draft 0x005B80E5 ff7 func_005B80E5 */
void func_005B80E5(void)
{
    S_005B80E5_m4 *local_4i;

    local_4i = (S_005B80E5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3C80 = func_00688985(3, D_00BD2458);
    D_008F3C84 = func_00688945(3, D_00BD2458);
    D_008F3C8C = local_4i->f02 >> 8;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0x2000, 0);
    D_00BD2454 = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_008F3C80, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BD2454);
    if (!D_00DB2454) {
        local_4i->f02 += 256;
        if (D_008F3C80 && local_4i->f02 >> 8 >= D_008F3C80->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B81BD ff7 func_005B81BD */
void func_005B81BD(void)
{
    int local_3Cn[4];
    int local_2Cl[2];
    int local_24f[2];
    int local_1Cg;
    S_005B81BD_m18 *local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_18e = (S_005B81BD_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3C90 = func_00688905(4, D_00BD2458);
    local_1Cg = local_18e->f02 & 0xf;
    D_008F3C98 = (local_1Cg & 1) * 128 | (local_1Cg >> 1 & 3) * 64 * 256;
    D_008F3C9C = local_1Cg >> 3 | 0x20;
    local_8h = local_18e->f02 * 0x2800 / 23;
    local_Ci = local_8h;
    local_10a = local_Ci;
    local_14c = local_18e->f02;
    if (local_14c < 15) {
        D_008F3C9A = 128;
    } else {
        local_14c -= 15;
        if (local_14c < 8) {
            D_008F3C9A = local_14c * -128 / 8 + 128;
        } else {
            local_18e->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_18e + 16), (S_005D2B8F_C *)(int)local_3Cn);
    *(int *)((char *)local_2Cl + 2) = local_18e->f08;
    *(int *)((char *)local_2Cl + 6) = local_18e->f0A;
    *(int *)((char *)local_24f + 2) = local_18e->f0C;
    func_00662E50((S_005D2B8F_C *)(int)local_3Cn, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Cn, (S_00660E0B_8 *)(int)local_3Cn);
    func_00663133((S_00663133_8 *)(int)local_3Cn);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cn);
    D_00BD2454 = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_008F3C90, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BD2454);
    if (!D_00DB2454) {
        local_18e->f10 = local_18e->f10;
        local_18e->f12 = local_18e->f12;
        local_18e->f14 = local_18e->f14;
        local_18e->f02++;
    }
}

/* @draft 0x005B837B ff7 func_005B837B */
void func_005B837B(void)
{
    S_005B837B_m2C *local_2Cl;
    int local_28e[8];
    int local_8e;
    int local_4i;

    local_2Cl = (S_005B837B_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3CA0 = func_00688905(5, D_00BD2458);
    local_8e = local_2Cl->f02;
    if (local_8e < 8) {
        D_008F3CAA = 128;
    } else {
        local_8e -= 8;
        if (local_8e < 8) {
            D_008F3CAA = local_8e * -128 / 8 + 128;
        } else {
            local_2Cl->f00 = 0xffff;
            return;
        }
    }
    local_4i = local_2Cl->f02 * 0x6000 / 16;
    D_008F3CBE = local_4i;
    D_008F3CB0 = D_008F3CBE;
    D_008F3CBA = -local_4i;
    D_008F3CC2 = local_2Cl->f08;
    D_008F3CC6 = local_2Cl->f0A;
    D_008F3CCA = local_2Cl->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_008F3CB0, (S_00660E0B_8 *)(int)local_28e);
    func_00663133((S_00663133_8 *)(int)local_28e);
    func_006631C7((S_00660E0B_8 *)(int)local_28e);
    D_00BD2454 = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_008F3CA0, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00BD2454);
    if (!D_00DB2454) {
        local_2Cl->f02++;
    }
}
