#include "game.h"

/* @draft 0x005B6810 ff7 func_005B6810 */
void func_005B6810(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD2450) {
        local_E4o = 7;
        local_4i = (S_00428FFC_mC *)D_008F39A0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/THUNDER4", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD2450, local_18e);
    }
}

/* @draft 0x005B68A0 ff7 func_005B68A0 */
void func_005B68A0(int arg0, int arg1)
{
    func_005B6810();
    func_005B68BA(arg0, arg1);
}

/* WHAT IT DOES: Starts the first bolt of the thunder4 effect.
 * HOW: Keeps the target mask, works out the middle of the targets, starts the bolt task and
 *      plays the sound in the middle. Each empty if (0) is a test the compiler left out: no
 *      code of it is left, only a gap in the order the registers are used.
 * Entry: the target mask, a value for the task (f06).
 * Exit: nothing; D_00BD2444 and D_00BD2448 are set. */
/* @implements 0x005B68BA ff7 func_005B68BA */
void func_005B68BA(int arg0, int arg1)
{
    S_005B68BA_m4 *local_4i;
    if (0) {
        /* left out by the compiler */
    }

    D_00BD2444 = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00BD2448);
    local_4i = (S_005B68BA_m4 *)(func_005BEBC0((int)func_005B691F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = D_00BEE490;
    local_4i->f06 = arg1;
    func_005BFF63(32, 64, 86);
}

/* @draft 0x005B691F ff7 func_005B691F */
void func_005B691F(void)
{
    int unused_4C[2];
    S_005B691F_m44 *local_44h;
    int unused_40a[8];
    S_005B691F_m20 *local_20d;
    int local_1Ch;
    int local_18c;
    int unused_14k;
    S_005B691F_m10 *local_10n;
    int unused_Co[2];
    int local_4i;

    local_10n = (S_005B691F_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_10n->f02) {
            D_00BF7578 = 0;
            D_00BF7579 = 0;
            D_00BF757A = 0;
            func_005BFBD5(0x800, 4);
        }
        if (local_10n->f02 >= 6 && (local_10n->f02 < 26 && !((local_10n->f02 - 6) % 4))) {
            local_20d = (S_005B691F_m20 *)(func_005BEBC0((int)func_005B6D13) * 32 + (int)&D_00BECDC8[0].f00);
            local_20d->f08 = D_00BD2448 + rand() % 0xbb8 * 2 + (-0xbb8);
            local_20d->f0A = 0;
            local_20d->f0C = D_00BD244C + rand() % 0x5dc * 2 + (-0x5dc);
            for (local_18c = 0; local_18c < 3; local_18c++) {
                local_44h = (S_005B691F_m44 *)(func_005BEBC0((int)func_005B6F1D) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_44h + 4) = *(Block8 *)((char *)local_20d + 8);
                local_44h->f0C = rand() % 200 - 100;
                local_44h->f0E = -(rand() % 200 + 200);
                local_44h->f10 = rand() % 200 - 100;
                local_44h->f18 = rand() % 10 - 5;
                local_44h->f19 = rand() % 20 - 10;
                local_44h->f1A = rand() % 40 - 20;
                local_44h->f1C = rand() % 0x2400 + 0x400;
                local_44h->f00 = 0;
            }
            local_4i = func_005BEBC0((int)func_005B7542) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_4i + 8) = *(Block8 *)((char *)local_20d + 8);
        }
        if (local_10n->f02 == 40) {
            for (local_18c = 0; local_18c < 10; local_18c++) {
                if (D_00BD2444 & 1 << local_18c) {
                    func_005C00C8(local_18c);
                }
            }
        }
        if (local_10n->f02 >= 24 && local_10n->f02 < 28) {
            for (local_18c = 0; local_18c < 1; local_18c++) {
                for (local_1Ch = 0; local_1Ch < 10; local_1Ch++) {
                    if (D_00BD2444 & 1 << local_1Ch) {
                        local_20d = (S_005B691F_m20 *)(func_005BEBC0((int)func_005B746A) * 32 + (int)&D_00BECDC8[0].f00);
                        func_005D2D70(local_1Ch, D_00BD2828[local_1Ch].f2B, (P_00BADF18 *)((int)local_20d + 8));
                        local_20d->f08 += rand() % 0x960 - 0x4b0;
                        local_20d->f0A += rand() % 0x960 - 0x4b0;
                        local_20d->f0C += rand() % 0x960 - 0x4b0;
                    }
                }
            }
        }
        if (local_10n->f02 == 36) {
            func_005BEBC0((int)func_005B7293);
        }
        if (local_10n->f02 == 68) {
            func_005BFBD5(0, 4);
        }
        if (local_10n->f02 == 68) {
            local_10n->f00 = 0xffff;
        }
        local_10n->f02++;
    }
}

/* @draft 0x005B6D13 ff7 func_005B6D13 */
void func_005B6D13(void)
{
    P_00824EA0 *local_24k;
    P_00824EA0 *local_20i;
    u8 local_1Cj[4];
    int local_14b;
    S_005B6D13_m10 *local_10;
    s16 local_Ci[2];
    s16 local_8h;
    int local_4i;

    local_10 = (S_005B6D13_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_24k = 0;
    local_20i = 0;
    local_1Cj[0] = 128;
    local_1Cj[1] = 128;
    local_1Cj[2] = 128;
    local_1Cj[3] = 46;
    s16 local_18e[2] = {0};
    local_24k = func_00688985(0, D_00BD2450);
    local_20i = func_00688945(0, D_00BD2450);
    local_4i = local_10->f02;
    if (local_4i < 0) {
        D_008F3A30 = 0;
    } else {
        local_4i = local_4i;
        if (local_4i < 0) {
            D_008F3A30 = local_4i * 0x2500 / 0;
        } else {
            local_4i = local_4i;
            if (local_4i < 1) {
                D_008F3A30 = 0x2500;
            } else {
                local_4i--;
                if (local_4i < 4) {
                    D_008F3A30 = 0 * local_4i / 4 + 0x2500;
                    local_1Cj[2] = 128 - local_4i * 128 / 4;
                    local_1Cj[1] = local_1Cj[2];
                    local_1Cj[0] = local_1Cj[1];
                } else {
                    local_10->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    func_005D2A15((P_009E5084 *)((int)local_10 + 8), -500, (S_005D2B8F_C *)&D_008F3A30);
    func_00663133((S_00663133_8 *)&D_008F3A30);
    func_006631C7((S_00660E0B_8 *)&D_008F3A30);
    D_00BD2440 = func_005D1F6B((S_005D1F6B_8 *)(int)&local_24k, D_00BD27D8 + 112, 12, D_00BD2440);
    if (!D_00DB2454) {
        for (local_14b = 0; local_14b < 3; local_14b++) {
            local_Ci[0] = local_10->f08 + rand() % 0x640 + (-800);
            local_Ci[1] = 0;
            local_8h = local_10->f0C + rand() % 0x640 + (-800);
            func_005BE686((int)local_Ci, 0x3000, 0x3000);
        }
        local_10->f02++;
    }
}

/* @draft 0x005B6F1D ff7 func_005B6F1D */
void func_005B6F1D(void)
{
    s16 local_3Cn[2];
    s16 local_38h;
    int local_34f[4];
    int local_24d[2];
    int local_1Ch[2];
    S_005B6F1D_m14 *local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_14c = (S_005B6F1D_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_0099F688) {
        D_008F3A60 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_008F3A60 = 0;
    }
    if (local_14c->f00 < 1) {
        D_008F3A50 = func_00688905(1, D_00BD2450);
        D_008F3A54 = 128;
        D_008F3A5A = 0;
    } else {
        D_008F3A50 = func_00688905(2, D_00BD2450);
        D_008F3A54 = 136;
        D_008F3A5A = (local_14c->f02 << 12) / 4;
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
    D_00BD2440 = func_005D1B14((S_005D1B14_8 *)&D_008F3A50, D_00BD27D8 + 112, 12, D_00BD2440);
    D_008F3A82 = local_14c->f04;
    D_008F3A86 = 0;
    D_008F3A8A = local_14c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_008F3A70, (S_00660E0B_8 *)(int)local_34f);
    func_00663133((S_00663133_8 *)(int)local_34f);
    func_006631C7((S_00660E0B_8 *)(int)local_34f);
    D_008F3A6A = D_008F3A5A;
    D_00BD2440 = func_005D1B14((S_005D1B14_8 *)&D_008F3A60, D_00BD27D8 + 0x4078, 1, D_00BD2440);
    if (!D_00DB2454) {
        if (local_14c->f00 >= 1 && (++local_14c->f02) >= 4) {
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

/* @draft 0x005B7293 ff7 func_005B7293 */
void func_005B7293(void)
{
    int local_Cb;
    S_005B7293_m8 *local_8;
    int local_4i;

    local_8 = (S_005B7293_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = local_8->f02 & 7;
    if (local_Cb < 4) {
        D_008F3AA0 = 0x1800;
    } else {
        local_Cb -= 4;
        D_008F3AA0 = 0xe800;
    }
    if (local_Cb < 2) {
        D_008F3A90 = func_00688985(4, D_00BD2450);
        D_008F3A94 = func_00688945(4, D_00BD2450);
    } else {
        D_008F3A90 = func_00688985(5, D_00BD2450);
        D_008F3A94 = func_00688945(5, D_00BD2450);
    }
    D_008F3A9C = local_Cb & 1;
    local_4i = local_8->f02;
    if (local_4i < 4) {
        D_008F3A9A = local_4i * 128 / 4;
        D_008F3A99 = D_008F3A9A;
        D_008F3A98 = D_008F3A99;
    } else {
        local_4i -= 4;
        if (local_4i < 15) {
            D_008F3A9A = 128;
            D_008F3A99 = D_008F3A9A;
            D_008F3A98 = D_008F3A99;
        } else {
            local_4i -= 15;
            if (local_4i < 4) {
                D_008F3A9A = local_4i * -128 / 4 + 128;
                D_008F3A99 = D_008F3A9A;
                D_008F3A98 = D_008F3A99;
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    D_008F3ABA = func_006615D2() * 8;
    func_00663133((S_00663133_8 *)&D_008F3AA0);
    func_006631C7((S_00660E0B_8 *)&D_008F3AA0);
    D_00BD2440 = func_005D1F6B((S_005D1F6B_8 *)&D_008F3A90, D_00BD27D8 + 0x4084, 3, D_00BD2440);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x005B746A ff7 func_005B746A */
void func_005B746A(void)
{
    S_005B746A_m4 *local_4i;

    local_4i = (S_005B746A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3AC0 = func_00688985(3, D_00BD2450);
    D_008F3AC4 = func_00688945(3, D_00BD2450);
    D_008F3ACC = local_4i->f02 >> 8;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0x3000, 0);
    D_00BD2440 = func_005D1F6B((S_005D1F6B_8 *)&D_008F3AC0, D_00BD27D8 + 112, 12, D_00BD2440);
    if (!D_00DB2454) {
        local_4i->f02 += 256;
        if (D_008F3AC0 && local_4i->f02 >> 8 >= D_008F3AC0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B7542 ff7 func_005B7542 */
void func_005B7542(void)
{
    S_005B7542_m2C *local_2Cl;
    int local_28e[8];
    int local_8e;
    int local_4i;

    local_2Cl = (S_005B7542_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3AD0 = func_00688905(6, D_00BD2450);
    local_8e = local_2Cl->f02;
    if (local_8e < 8) {
        D_008F3ADA = 128;
    } else {
        local_8e -= 8;
        if (local_8e < 8) {
            D_008F3ADA = local_8e * -128 / 8 + 128;
        } else {
            local_2Cl->f00 = 0xffff;
            return;
        }
    }
    local_4i = local_2Cl->f02 * 0x4800 / 16;
    D_008F3AEE = local_4i;
    D_008F3AE0 = D_008F3AEE;
    D_008F3AEA = -local_4i;
    D_008F3AF2 = local_2Cl->f08;
    D_008F3AF6 = local_2Cl->f0A;
    D_008F3AFA = local_2Cl->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_008F3AE0, (S_00660E0B_8 *)(int)local_28e);
    func_00663133((S_00663133_8 *)(int)local_28e);
    func_006631C7((S_00660E0B_8 *)(int)local_28e);
    D_00BD2440 = func_005D1B14((S_005D1B14_8 *)&D_008F3AD0, D_00BD27D8 + 112, 12, D_00BD2440);
    if (!D_00DB2454) {
        local_2Cl->f02++;
    }
}
