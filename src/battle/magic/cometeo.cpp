#include "game.h"

/* @draft 0x005A4190 ff7 func_005A4190 */
void func_005A4190(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC71D8) {
        local_E4o = 9;
        local_4i = (S_00428FFC_mC *)D_008E3BD0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/COMETEO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC71D8, local_18e);
        func_0073F54D(D_008E3BC8);
    }
}

/* @draft 0x005A4231 ff7 func_005A4231 */
void func_005A4231(int arg0, int arg1)
{
    D_00BC71C0 = (S_0044246C_m50 *)D_00D7FB00;
    func_005A4190();
    func_005A4255(arg0, arg1);
}

/* WHAT IT DOES: Starts the cometeo effect.
 * HOW: Starts the loader task, keeps actor and target mask, works out the middle of the
 *      targets, starts the main task and plays the sound there. Each empty if (0) is a test the
 *      compiler left out: no code of it is left, only a gap in the order the registers are
 *      used.
 * Entry: the target mask, the second value for the effect.
 * Exit: nothing; D_00BC71C4, D_00BC71C8 and D_00BC71D0 are set. */
/* @implements 0x005A4255 ff7 func_005A4255 */
void func_005A4255(int arg0, int arg1)
{
    s16 *local_4i;

    func_005BEBC0((int)func_005A5438);
    D_00BC71C4 = arg0;
    D_00BC71C8 = arg1;
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00BC71D0);
    if (0) {
        /* left out by the compiler */
    }
    local_4i = (s16 *)(func_005BEBC0((int)func_005A42C9) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = 0;
    func_005BFF63(33, func_005C00A2(arg0), 0);
}

/* @draft 0x005A42C9 ff7 func_005A42C9 */
void func_005A42C9(void)
{
    int local_14i;
    S_005A42C9_m10 *local_10d;
    S_004FAA1C_m14 *local_Cf;
    S_005A42C9_m8 *local_8f;
    int local_4i;

    local_8f = (S_005A42C9_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_8f->f02;
        if (!local_4i) {
            func_005BFBD5(0x800, 8);
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
        } else {
            local_4i -= 8;
            if (local_4i >= 0) {
                if (local_4i - 20 >= 0 && !((local_4i - 20) % 8)) {
                    local_14i = D_00BF7518[local_8f->f00];
                    if (local_14i != 255) {
                        local_Cf = func_005BFA10(10);
                        local_Cf->f00 = local_14i;
                        local_Cf->f10 = local_8f->f00;
                        local_8f->f00++;
                    }
                }
                if (local_4i < 60) {
                    if (!(local_4i % 10)) {
                        local_10d = (S_005A42C9_m10 *)(func_005BEBC0((int)func_005A4474) * 32 + (int)&D_00BECDC8[0].f00);
                        local_10d->f04 = D_00BC71D0 + rand() % 0x1770 + (-0xbb8);
                        local_10d->f06 = 0;
                        local_10d->f08 = D_00BC71D4 + rand() % 0x1770 + (-0xbb8);
                    }
                } else {
                    local_8f->f00 = 0xffff;
                    func_0073BF7B(148, 15);
                    func_0073BF7B(412, 15);
                }
            }
        }
        local_8f->f02++;
    }
}

/* @draft 0x005A4474 ff7 func_005A4474 */
void func_005A4474(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int unused_10m;
    S_005A4474_mC *local_Ch;
    int local_8g;
    S_005A4474_m4 *local_4i;

    local_4i = (S_005A4474_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_Ch = (S_005A4474_mC *)(func_005BEBC0((int)func_005A4866) * 32 + (int)&D_00BECDC8[0].f00);
            local_Ch->f04 = D_00BD2828[D_00BC71C8].f166 + (func_00661FF8(D_00BD2828[D_00BC71C8].f160) * 0xbb8 >> 12);
            local_Ch->f06 = 0xe890;
            local_Ch->f08 = D_00BD2828[D_00BC71C8].f16A + (func_00661FBD(D_00BD2828[D_00BC71C8].f160) * 0xbb8 >> 12);
            local_Ch->f0C = (local_4i->f04 - local_Ch->f04) / 10;
            local_1Ck = local_Ch->f0C;
            local_Ch->f0E = (local_4i->f06 - local_Ch->f06) / 10;
            local_18f = local_Ch->f0E;
            local_Ch->f10 = (local_4i->f08 - local_Ch->f08) / 10;
            local_14d = local_Ch->f10;
            func_00663370((P_00A21A58 *)(int)&local_1Ck, (P_00A21A58 *)(int)&local_1Ck);
            local_Ch->f04 -= local_1Ck * 500 >> 12;
            local_Ch->f06 -= local_18f * 500 >> 12;
            local_Ch->f08 -= local_14d * 500 >> 12;
        }
        if (local_4i->f02 == 9) {
            local_Ch = (S_005A4474_mC *)(func_005BEBC0((int)func_005A4DDD) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Ch + 4) = *(Block8 *)((char *)local_4i + 4);
            for (local_8g = 0; local_8g < 5; local_8g++) {
                local_Ch = (S_005A4474_mC *)(func_005BEBC0((int)func_005A4FDE) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_Ch + 4) = *(Block8 *)((char *)local_4i + 4);
                local_Ch->f06 = 0;
                local_Ch->f0C = rand() % 500 - 250;
                local_Ch->f0E = -(rand() % 200 + 300);
                local_Ch->f10 = rand() % 500 - 250;
                local_Ch->f18 = (rand() & 0x3f) - 32;
                local_Ch->f19 = (rand() & 0x3f) - 32;
                local_Ch->f1A = (rand() & 0x3f) - 32;
                local_Ch->f1C = rand() % 0xe00 + 512;
                local_Ch->f00 = 0;
                local_Ch->f1E = rand() & 1;
            }
        }
        if (local_4i->f02 >= 10 && local_4i->f02 < 25) {
            for (local_8g = 0; local_8g < 1; local_8g++) {
                local_Ch = (S_005A4474_mC *)(func_005BEBC0((int)func_005A5367) * 32 + (int)&D_00BECDC8[0].f00);
                local_Ch->f04 = local_4i->f04 + rand() % 0xa00 + (-0x500);
                local_Ch->f06 = local_4i->f06 - rand() % 0x500;
                local_Ch->f08 = local_4i->f08 + rand() % 0xa00 + (-0x500);
            }
        }
        if (local_4i->f02 == 25) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005A4866 ff7 func_005A4866 */
void func_005A4866(void)
{
    S_00663133_8 *local_30k;
    S_00663133_8 *local_2Ck;
    S_005A4866_m28 *local_28i;
    S_00663133_8 *local_24g;
    P_009E5084 *local_20d;
    int local_1Ch;
    s16 local_18c[2];
    s16 local_14p;
    int local_10a;
    S_005A4866_mC *local_Cj;
    S_005A4866_m8 *local_8h;
    int local_4i;

    local_Cj = (S_005A4866_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E3C88 = func_00688905(0, D_00BC71D8);
    D_008E3C98 = func_00688905(1, D_00BC71D8);
    if (D_0099F688) {
        D_008E3CD8 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_008E3CD8 = 0;
    }
    local_24g = (S_00663133_8 *)func_00660AC0(0);
    local_2Ck = (S_00663133_8 *)((int)local_24g + 30);
    local_30k = (S_00663133_8 *)((int)local_2Ck + 30);
    local_20d = (P_009E5084 *)((int)local_30k + 30);
    local_8h = (S_005A4866_m8 *)((int)local_20d + 8);
    local_18c[0] = -local_Cj->f0C;
    local_18c[1] = -local_Cj->f0E;
    local_14p = -local_Cj->f10;
    func_005D2B8F((P_00A76A1C *)(int)local_18c, (S_005D2B8F_C *)local_24g);
    local_24g->f12 = local_Cj->f04;
    local_24g->f16 = local_Cj->f06;
    local_24g->f1A = local_Cj->f08;
    func_00662E50((S_005D2B8F_C *)local_24g, (P_00A97BB4 *)D_008E3CA8);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_24g, (S_00660E0B_8 *)local_2Ck);
    func_00663133(local_2Ck);
    func_006631C7((S_00660E0B_8 *)local_2Ck);
    D_00BC71C0 = func_005D1B14((S_005D1B14_8 *)&D_008E3C98, D_00BD27D8 + 112, 12, D_00BC71C0);
    func_00662598((P_009E5084 *)&D_00BC71E0, (S_005D2B8F_C *)local_30k);
    func_00661945((S_005D2B8F_C *)local_2Ck, (char *)local_30k, (S_00660E0B_8 *)local_30k);
    func_00663133(local_30k);
    D_00BC71C0 = func_005D1B14((S_005D1B14_8 *)&D_008E3C88, D_00BD27D8 + 112, 12, D_00BC71C0);
    D_008E3CCA = local_Cj->f04;
    D_008E3CD2 = local_Cj->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_008E3CB8, (S_00660E0B_8 *)local_2Ck);
    func_00663133(local_2Ck);
    func_006631C7((S_00660E0B_8 *)local_2Ck);
    D_00BC71C0 = func_005D1B14((S_005D1B14_8 *)&D_008E3CD8, D_00BD27D8 + 0x4078, 1, D_00BC71C0);
    if (!D_00DB2454) {
        func_00663133(local_24g);
        func_006631C7((S_00660E0B_8 *)local_24g);
        for (local_1Ch = 0; local_1Ch < 3; local_1Ch++) {
            local_4i = (local_1Ch << 12) / 3 + rand() % 0x555;
            local_20d->f00 = func_00661FF8(local_4i) * 1000 >> 12;
            local_20d->f02 = func_00661FBD(local_4i) * 1000 >> 12;
            local_20d->f04 = rand() % 1000;
            func_0066298C(local_20d, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            local_28i = (S_005A4866_m28 *)(func_005BEBC0((int)func_005A4C9F) * 32 + (int)&D_00BECDC8[0].f00);
            local_28i->f04 = local_8h->f00;
            local_28i->f06 = local_8h->f04;
            local_28i->f08 = local_8h->f08;
            local_20d->f04 = 0;
            func_0066189E(local_20d, (P_00A21A58 *)local_8h);
            local_28i->f0C = -local_8h->f00 / 6;
            local_28i->f0E = -local_8h->f04 / 6;
            local_28i->f10 = -local_8h->f08 / 6;
        }
        D_008E3CA0 ^= 0x80;
        D_00BC71E0 += 128;
        D_00BC71E2 += 256;
        D_00BC71E4 += 384;
        local_Cj->f02++;
        if (local_Cj->f02 >= 10) {
            local_Cj->f00 = 0xffff;
        }
        local_Cj->f04 += local_Cj->f0C;
        local_Cj->f06 += local_Cj->f0E;
        local_Cj->f08 += local_Cj->f10;
    }
}

/* @draft 0x005A4C9F ff7 func_005A4C9F */
void func_005A4C9F(void)
{
    S_00669EEE_m64 *local_14i;
    int local_10d;
    int local_Cf;
    S_005A4C9F_m8 *local_8f;
    int local_4i;

    local_8f = (S_005A4C9F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i = (S_00669EEE_m64 *)D_00BC71C0;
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

/* @draft 0x005A4DDD ff7 func_005A4DDD */
void func_005A4DDD(void)
{
    P_00A21A58 *local_Cb;
    S_005A4DDD_m8 *local_8;
    int local_4i;

    local_8 = (S_005A4DDD_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        D_008E3CEC = 136;
        D_008E3CF2 = local_4i * -0x1000 / 10 + 0x1000;
        func_00662E1F(255, 255, 255);
    } else {
        local_4i -= 10;
        if (local_4i < 0) {
            D_008E3CEC = 136;
            D_008E3CF2 = 0;
        } else {
            local_4i = local_4i;
            if (local_4i < 10) {
                D_008E3CEC = 136;
                D_008E3CF2 = (local_4i << 12) / 10;
                func_00662E1F(0, 0, 0);
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    D_008E3D08 = local_8->f02 * 0x1200 / 10 + 0x800;
    D_008E3D00 = D_008E3D08;
    D_008E3CF8 = D_008E3D00;
    D_008E3D0A = local_8->f04;
    D_008E3D12 = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_008E3CF8, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    D_008E3CE8 = func_00688905(2, D_00BC71D8);
    D_00BC71C0 = func_005D1B14((S_005D1B14_8 *)&D_008E3CE8, D_00BD27D8 + 112, 12, D_00BC71C0);
    D_008E3CE8 = func_00688905(3, D_00BC71D8);
    D_008E3CEC = 136;
    D_00BC71C0 = func_005D1B14((S_005D1B14_8 *)&D_008E3CE8, D_00BD27D8 + 112, 12, D_00BC71C0);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x005A4FDE ff7 func_005A4FDE */
void func_005A4FDE(void)
{
    s16 local_3Cn[2];
    s16 local_38h;
    int local_34f[4];
    int local_24d[2];
    int local_1Ch[2];
    S_005A4FDE_m14 *local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_14c = (S_005A4FDE_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!local_14c->f1E) {
        D_008E3D18 = func_00688905(4, D_00BC71D8);
    } else {
        D_008E3D18 = func_00688905(5, D_00BC71D8);
    }
    if (local_14c->f00 < 2) {
        D_008E3D1C = 128;
        D_008E3D22 = 0;
    } else {
        D_008E3D1C = 136;
        D_008E3D22 = (local_14c->f02 << 12) / 8;
        if (!local_14c->f1E) {
            D_008E3D18 = func_00688905(6, D_00BC71D8);
        } else {
            D_008E3D18 = func_00688905(7, D_00BC71D8);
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
    D_00BC71C0 = func_005D1B14((S_005D1B14_8 *)&D_008E3D18, D_00BD27D8 + 112, 12, D_00BC71C0);
    D_008E3D3A = local_14c->f04;
    D_008E3D3E = 0;
    D_008E3D42 = local_14c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_008E3D28, (S_00660E0B_8 *)(int)local_34f);
    func_00663133((S_00663133_8 *)(int)local_34f);
    func_006631C7((S_00660E0B_8 *)(int)local_34f);
    D_00BC71C0 = func_005D1B14((S_005D1B14_8 *)D_008E3D48, D_00BD27D8 + 0x4078, 1, D_00BC71C0);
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

/* @draft 0x005A5367 ff7 func_005A5367 */
void func_005A5367(void)
{
    S_005A5367_m4 *local_4i;

    local_4i = (S_005A5367_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E3D58 = func_00688985(8, D_00BC71D8);
    D_008E3D5C = func_00688945(8, D_00BC71D8);
    D_008E3D64 = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2500, 0);
    D_00BC71C0 = func_005D1F6B((S_005D1F6B_8 *)&D_008E3D58, D_00BD27D8 + 112, 12, D_00BC71C0);
    if (!D_00DB2454 && D_008E3D58) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008E3D58->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A5438 ff7 func_005A5438 */
void func_005A5438(void)
{
    S_005A5438_m4 *local_4i;

    local_4i = (S_005A5438_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f02 ^= 1;
    if (D_00BF756C <= 1) {
        func_005BFBD5(0, 4);
        local_4i->f00 = 0xffff;
    }
}
