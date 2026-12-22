#include "game.h"

/* @draft 0x005A6B60 ff7 func_005A6B60 */
void func_005A6B60(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC7200) {
        local_E4o = 9;
        local_4i = (S_00428FFC_mC *)D_008E7E80;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/COMET", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC7200, local_18e);
        func_0073F54D(D_008E7E78);
    }
}

/* @draft 0x005A6C01 ff7 func_005A6C01 */
void func_005A6C01(int arg0, int arg1)
{
    D_00BC71F8 = (S_0044246C_m50 *)D_00D7FB00;
    func_005A6B60();
    func_005A6C25(arg0, arg1);
}

/* WHAT IT DOES: Starts the comet effect.
 * HOW: Starts the task that loads it, keeps the target mask, and hands the real start to the
 *      shared starter. Each empty if (0) is a test the compiler left out: no code of it is
 *      left, only a gap in the order the registers are used.
 * Entry: the actor, the target mask.
 * Exit: nothing; D_00BC71FC is set. */
/* @implements 0x005A6C25 ff7 func_005A6C25 */
void func_005A6C25(int arg0, int arg1)
{
    func_005BEBC0((int)func_005A7CF2);
    D_00BC71FC = arg1;
    if (0) {
        /* left out by the compiler */
    }
    func_005BFCAE(arg0, arg1, 0, (int)func_005A6C56);
}

/* @draft 0x005A6C56 ff7 func_005A6C56 */
void func_005A6C56(int arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_005A6CA7) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
}

/* @draft 0x005A6CA7 ff7 func_005A6CA7 */
void func_005A6CA7(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int unused_14o;
    S_005A6CA7_m10 *local_10c;
    int local_Ch;
    S_005A6CA7_m8 *local_8g;
    int local_4i;

    local_8g = (S_005A6CA7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_8g->f02;
        if (!local_4i) {
            func_005BFBD5(0x800, 4);
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
        }
        local_4i -= 4;
        if (!local_4i) {
            local_10c = (S_005A6CA7_m10 *)(func_005BEBC0((int)func_005A7120) * 32 + (int)&D_00BECDC8[0].f00);
            local_10c->f04 = D_00BD2828[D_00BC71FC].f166 + (func_00661FF8(D_00BD2828[D_00BC71FC].f160) * 0x7d0 >> 12);
            local_10c->f06 = 0xec78;
            local_10c->f08 = D_00BD2828[D_00BC71FC].f16A + (func_00661FBD(D_00BD2828[D_00BC71FC].f160) * 0x7d0 >> 12);
            local_10c->f0C = (local_8g->f04 - local_10c->f04) / 15;
            local_20k = local_10c->f0C;
            local_10c->f0E = (0 - local_10c->f06) / 15;
            local_1Cl = local_10c->f0E;
            local_10c->f10 = (local_8g->f08 - local_10c->f08) / 15;
            local_18g = local_10c->f10;
            func_00663370((P_00A21A58 *)(int)&local_20k, (P_00A21A58 *)(int)&local_20k);
            local_10c->f04 -= local_20k * 300 >> 12;
            local_10c->f06 -= local_1Cl * 300 >> 12;
            local_10c->f08 -= local_18g * 300 >> 12;
            func_005BFF63(33, 64, 0);
        }
        if (local_4i == 15) {
            local_10c = (S_005A6CA7_m10 *)(func_005BEBC0((int)func_005A7697) * 32 + (int)&D_00BECDC8[0].f00);
            local_10c->f04 = local_8g->f04;
            local_10c->f06 = 0;
            local_10c->f08 = local_8g->f08;
            for (local_Ch = 0; local_Ch < 10; local_Ch++) {
                local_10c = (S_005A6CA7_m10 *)(func_005BEBC0((int)func_005A7898) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_10c + 4) = *(Block8 *)((char *)local_8g + 4);
                local_10c->f06 = 0;
                local_10c->f0C = rand() % 500 - 250;
                local_10c->f0E = -(rand() % 200 + 300);
                local_10c->f10 = rand() % 500 - 250;
                local_10c->f18 = (rand() & 0x3f) - 32;
                local_10c->f19 = (rand() & 0x3f) - 32;
                local_10c->f1A = (rand() & 0x3f) - 32;
                local_10c->f1C = rand() % 0xc00 + 512;
                local_10c->f00 = 0;
                local_10c->f1E = rand() & 1;
            }
            func_005BFAB7(1);
        }
        if (local_4i == 16) {
            func_005BFBAC(8);
        }
        if (local_4i == 15) {
            func_005C00C8(local_8g->f00);
        }
        if (local_4i >= 15 && local_4i < 35) {
            for (local_Ch = 0; local_Ch < 1; local_Ch++) {
                local_10c = (S_005A6CA7_m10 *)(func_005BEBC0((int)func_005A7C21) * 32 + (int)&D_00BECDC8[0].f00);
                local_10c->f04 = local_8g->f04 + rand() % 0x7d0 + (-1000);
                local_10c->f06 = 0 - rand() % 1000;
                local_10c->f08 = local_8g->f08 + rand() % 0x7d0 + (-1000);
            }
        }
        if (local_4i == 35) {
            local_8g->f00 = 0xffff;
            func_0073BF7B(76, 15);
            func_0073BF7B(77, 15);
        }
        local_8g->f02++;
    }
}

/* @draft 0x005A7120 ff7 func_005A7120 */
void func_005A7120(void)
{
    S_00663133_8 *local_30k;
    S_00663133_8 *local_2Ck;
    S_005A7120_m28 *local_28i;
    S_00663133_8 *local_24g;
    int local_20d;
    P_009E5084 *local_1Ch;
    s16 local_18c[2];
    s16 local_14p;
    int local_10a;
    S_005A7120_mC *local_Cj;
    S_005A7120_m8 *local_8h;
    int local_4i;

    local_Cj = (S_005A7120_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E7F38 = func_00688905(0, D_00BC7200);
    D_008E7F48 = func_00688905(1, D_00BC7200);
    if (D_0099F688) {
        D_008E7F88 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_008E7F88 = 0;
    }
    local_24g = (S_00663133_8 *)func_00660AC0(0);
    local_2Ck = (S_00663133_8 *)((int)local_24g + 30);
    local_30k = (S_00663133_8 *)((int)local_2Ck + 30);
    local_1Ch = (P_009E5084 *)((int)local_30k + 30);
    local_8h = (S_005A7120_m8 *)((int)local_1Ch + 8);
    local_18c[0] = -local_Cj->f0C;
    local_18c[1] = -local_Cj->f0E;
    local_14p = -local_Cj->f10;
    func_005D2B8F((P_00A76A1C *)(int)local_18c, (S_005D2B8F_C *)local_24g);
    local_24g->f12 = local_Cj->f04;
    local_24g->f16 = local_Cj->f06;
    local_24g->f1A = local_Cj->f08;
    func_00662E50((S_005D2B8F_C *)local_24g, (P_00A97BB4 *)D_008E7F58);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_24g, (S_00660E0B_8 *)local_2Ck);
    func_00663133(local_2Ck);
    func_006631C7((S_00660E0B_8 *)local_2Ck);
    D_00BC71F8 = func_005D1B14((S_005D1B14_8 *)&D_008E7F48, D_00BD27D8 + 112, 12, D_00BC71F8);
    func_00662598((P_009E5084 *)&D_00BC7208, (S_005D2B8F_C *)local_30k);
    func_00661945((S_005D2B8F_C *)local_2Ck, (char *)local_30k, (S_00660E0B_8 *)local_30k);
    func_00663133(local_30k);
    D_00BC71F8 = func_005D1B14((S_005D1B14_8 *)&D_008E7F38, D_00BD27D8 + 112, 12, D_00BC71F8);
    D_008E7F7A = local_Cj->f04;
    D_008E7F82 = local_Cj->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_008E7F68, (S_00660E0B_8 *)local_2Ck);
    func_00663133(local_2Ck);
    func_006631C7((S_00660E0B_8 *)local_2Ck);
    D_00BC71F8 = func_005D1B14((S_005D1B14_8 *)&D_008E7F88, D_00BD27D8 + 0x4078, 1, D_00BC71F8);
    if (!D_00DB2454) {
        func_00663133(local_24g);
        func_006631C7((S_00660E0B_8 *)local_24g);
        for (local_20d = 0; local_20d < 3; local_20d++) {
            local_4i = (local_20d << 12) / 3 + rand() % 0x555;
            local_1Ch->f00 = func_00661FF8(local_4i) * 1000 >> 12;
            local_1Ch->f02 = func_00661FBD(local_4i) * 1000 >> 12;
            local_1Ch->f04 = rand() % 1000;
            func_0066298C(local_1Ch, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            local_28i = (S_005A7120_m28 *)(func_005BEBC0((int)func_005A7559) * 32 + (int)&D_00BECDC8[0].f00);
            local_28i->f04 = local_8h->f00;
            local_28i->f06 = local_8h->f04;
            local_28i->f08 = local_8h->f08;
            local_1Ch->f04 = 0;
            func_0066189E(local_1Ch, (P_00A21A58 *)local_8h);
            local_28i->f0C = -local_8h->f00 / 6;
            local_28i->f0E = -local_8h->f04 / 6;
            local_28i->f10 = -local_8h->f08 / 6;
        }
        D_008E7F50 ^= 0x80;
        D_00BC7208 += 128;
        D_00BC720A += 256;
        D_00BC720C += 384;
        local_Cj->f02++;
        if (local_Cj->f02 >= 15) {
            local_Cj->f00 = 0xffff;
        }
        local_Cj->f04 += local_Cj->f0C;
        local_Cj->f06 += local_Cj->f0E;
        local_Cj->f08 += local_Cj->f10;
    }
}

/* @draft 0x005A7559 ff7 func_005A7559 */
void func_005A7559(void)
{
    S_00669EEE_m64 *local_14i;
    int local_10d;
    int local_Cf;
    S_005A7559_m8 *local_8f;
    int local_4i;

    local_8f = (S_005A7559_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i = (S_00669EEE_m64 *)D_00BC71F8;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_10d = func_00667605((P_00A9D7E0 *)((int)local_8f + 4), (int)&local_4i, (int *)(int)&local_Cf);
    if (!(local_Cf & 0x60000)) {
        local_14i->f00 = local_14i->f00 & 0xffffff | 0x2000000;
        local_14i->f07 = 104;
        local_14i->f07 |= 2;
        local_14i->f04 = 255;
        local_14i->f05 = rand() & 0xff;
        local_14i->f06 = 0;
        func_00669EEE(local_14i);
    }
    if (!D_00DB2454) {
        if (local_8f->f02 < 6) {
            local_8f->f04 += local_8f->f0C;
            local_8f->f06 += local_8f->f0E;
            local_8f->f08 += local_8f->f10;
        }
        local_8f->f02++;
        if (local_8f->f02 >= 8) {
            local_8f->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A7697 ff7 func_005A7697 */
void func_005A7697(void)
{
    P_00A21A58 *local_Cb;
    S_005A7697_m8 *local_8;
    int local_4i;

    local_8 = (S_005A7697_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        D_008E7F9C = 136;
        D_008E7FA2 = local_4i * -0x1000 / 10 + 0x1000;
        func_00662E1F(255, 255, 255);
    } else {
        local_4i -= 10;
        if (local_4i < 0) {
            D_008E7F9C = 136;
            D_008E7FA2 = 0;
        } else {
            local_4i = local_4i;
            if (local_4i < 15) {
                D_008E7F9C = 136;
                D_008E7FA2 = (local_4i << 12) / 15;
                func_00662E1F(0, 0, 0);
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    D_008E7FB8 = local_8->f02 * 0x1600 / 25 + 0xa00;
    D_008E7FB0 = D_008E7FB8;
    D_008E7FA8 = D_008E7FB0;
    D_008E7FBA = local_8->f04;
    D_008E7FC2 = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_008E7FA8, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    D_008E7F98 = func_00688905(2, D_00BC7200);
    D_00BC71F8 = func_005D1B14((S_005D1B14_8 *)&D_008E7F98, D_00BD27D8 + 112, 12, D_00BC71F8);
    D_008E7F98 = func_00688905(3, D_00BC7200);
    D_008E7F9C = 136;
    D_00BC71F8 = func_005D1B14((S_005D1B14_8 *)&D_008E7F98, D_00BD27D8 + 112, 12, D_00BC71F8);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x005A7898 ff7 func_005A7898 */
void func_005A7898(void)
{
    s16 local_3Cn[2];
    s16 local_38h;
    int local_34f[4];
    int local_24d[2];
    int local_1Ch[2];
    S_005A7898_m14 *local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_14c = (S_005A7898_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!local_14c->f1E) {
        D_008E7FC8 = func_00688905(4, D_00BC7200);
    } else {
        D_008E7FC8 = func_00688905(5, D_00BC7200);
    }
    if (local_14c->f00 < 2) {
        D_008E7FCC = 128;
        D_008E7FD2 = 0;
    } else {
        D_008E7FCC = 136;
        D_008E7FD2 = (local_14c->f02 << 12) / 8;
        if (!local_14c->f1E) {
            D_008E7FC8 = func_00688905(6, D_00BC7200);
        } else {
            D_008E7FC8 = func_00688905(7, D_00BC7200);
        }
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
    D_00BC71F8 = func_005D1B14((S_005D1B14_8 *)&D_008E7FC8, D_00BD27D8 + 112, 12, D_00BC71F8);
    D_008E7FEA = local_14c->f04;
    D_008E7FEE = 0;
    D_008E7FF2 = local_14c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_008E7FD8, (S_00660E0B_8 *)(int)local_34f);
    func_00663133((S_00663133_8 *)(int)local_34f);
    func_006631C7((S_00660E0B_8 *)(int)local_34f);
    D_00BC71F8 = func_005D1B14((S_005D1B14_8 *)D_008E7FF8, D_00BD27D8 + 0x4078, 1, D_00BC71F8);
    if (!D_00DB2454) {
        if (local_14c->f00 >= 2 && (++local_14c->f02) >= 8) {
            local_14c->f00 = 0xffff;
        } else {
            local_14c->f04 += local_14c->f0C;
            local_14c->f06 += local_14c->f0E;
            local_14c->f08 += local_14c->f10;
            local_14c->f0E += 50;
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

/* @draft 0x005A7C21 ff7 func_005A7C21 */
void func_005A7C21(void)
{
    S_005A7C21_m4 *local_4i;

    local_4i = (S_005A7C21_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E8008 = func_00688985(8, D_00BC7200);
    D_008E800C = func_00688945(8, D_00BC7200);
    D_008E8014 = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2800, 0);
    D_00BC71F8 = func_005D1F6B((S_005D1F6B_8 *)&D_008E8008, D_00BD27D8 + 112, 12, D_00BC71F8);
    if (!D_00DB2454 && D_008E8008) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008E8008->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A7CF2 ff7 func_005A7CF2 */
void func_005A7CF2(void)
{
    S_005A7CF2_m4 *local_4i;

    local_4i = (S_005A7CF2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f02 ^= 1;
    if (D_00BF756C <= 1) {
        func_005BFBD5(0, 4);
        local_4i->f00 = 0xffff;
    }
}
