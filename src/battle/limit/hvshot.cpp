#include "game.h"

/* @draft 0x005AD530 ff7 func_005AD530 */
void func_005AD530(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BCBAF8) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008E92B0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/HVSHOT", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BCBAF8, local_18e);
    }
}

/* @draft 0x005AD5C0 ff7 func_005AD5C0 */
int func_005AD5C0(int arg0, int arg1)
{
    func_005AD530();
    func_005AD5DC(arg0, arg1);
    return 0;
}

/* @draft 0x005AD5DC ff7 func_005AD5DC */
void func_005AD5DC(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_005AD5F8);
}

/* @draft 0x005AD5F8 ff7 func_005AD5F8 */
void func_005AD5F8(s16 arg0, s16 arg1)
{
    S_005AD5F8_m4 *local_4i;

    local_4i = (S_005AD5F8_m4 *)(func_005BEBC0((int)func_005AD631) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
}

/* @draft 0x005AD631 ff7 func_005AD631 */
void func_005AD631(void)
{
    s16 local_78h[2];
    s16 local_74j;
    int local_70[4];
    int local_60h[2];
    int local_58e[2];
    int local_50f[8];
    int local_30d;
    int local_2Ch;
    int local_28e;
    int unused_24n;
    S_005AD631_m20 *local_20c;
    int local_1Cc;
    s16 local_18a[2];
    s16 local_14n;
    int local_10o;
    S_005AD631_mC *local_Ck;
    int local_8i;
    int local_4i;

    local_Ck = (S_005AD631_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_Ck->f02;
        if (local_4i < 0) {
        } else {
            local_4i = local_4i;
            if (local_4i < 22) {
                if (!local_4i) {
                    local_20c = (S_005AD631_m20 *)(func_005BEBC0((int)func_005ADBDE) * 32 + (int)&D_00BECDC8[0].f00);
                    local_20c->f04 = local_Ck->f04;
                    local_20c->f06 = local_Ck->f06;
                    func_005BFF63(32, func_005C0035((P_009E5084 *)(local_Ck->f06 * 0x1aec + (int)&D_00BD2828[0].f166)), 40);
                }
                if (local_4i < 14) {
                    func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(local_Ck->f06 * 64 + (int)D_00BD24E0), (S_00663133_8 *)(int)local_50f);
                    for (local_1Cc = 0; local_1Cc < 2; local_1Cc++) {
                        local_20c = (S_005AD631_m20 *)(func_005BEBC0((int)func_005ADDE8) * 32 + (int)&D_00BECDC8[0].f00);
                        local_18a[1] = 0;
                        local_18a[0] = local_18a[1];
                        local_14n = -(rand() % 1000 + 1000);
                        local_78h[0] = (rand() & 0x3ff) - 512;
                        local_78h[1] = (rand() & 0x3ff) - 512;
                        local_74j = 0;
                        func_00662598((P_009E5084 *)(int)local_78h, (S_005D2B8F_C *)(int)local_70);
                        *(int *)((char *)local_58e + 2) = -180;
                        *(int *)((char *)local_60h + 6) = *(int *)((char *)local_58e + 2);
                        *(int *)((char *)local_60h + 2) = *(int *)((char *)local_60h + 6);
                        func_00661945((S_005D2B8F_C *)(int)local_50f, (char *)(int)local_70, (S_00660E0B_8 *)(int)local_70);
                        func_00663133((S_00663133_8 *)(int)local_70);
                        func_006631C7((S_00660E0B_8 *)(int)local_70);
                        func_0066298C((P_009E5084 *)(int)local_18a, (P_00A21A58 *)(int)&local_30d, (int *)(int)&local_10o);
                        local_20c->f08 = local_30d;
                        local_20c->f0A = local_2Ch;
                        local_20c->f0C = local_28e;
                        local_20c->f10 = (*(int *)((char *)local_60h + 2) - local_30d) / 8;
                        local_20c->f12 = (*(int *)((char *)local_60h + 6) - local_2Ch) / 8;
                        local_20c->f14 = (*(int *)((char *)local_58e + 2) - local_28e) / 8;
                        local_20c->f00 = rand() % 3;
                        local_20c->f18 = 0x1000;
                    }
                }
            } else {
                local_4i -= 22;
                if (local_4i < 7) {
                    if (!local_4i) {
                        func_005BFBAC(2);
                        func_005C00C8(local_Ck->f04);
                        for (local_1Cc = 0; local_1Cc < 50; local_1Cc++) {
                            local_8i = func_005BEBC0((int)func_005ADF84);
                            local_20c = (S_005AD631_m20 *)(local_8i * 32 + (int)&D_00BECDC8[0].f00);
                            func_005D2D70(local_Ck->f04, D_00BD2828[local_Ck->f04].f2B, (P_00BADF18 *)((int)local_20c + 8));
                            local_18a[1] = 0;
                            local_18a[0] = local_18a[1];
                            local_14n = -100 - rand() % 200;
                            local_78h[0] = (rand() & 0x7ff) - 0x400;
                            local_78h[1] = D_00BD2828[local_Ck->f06].f160 + (rand() & 0x7ff) + 0x400;
                            local_74j = 0;
                            func_00662598((P_009E5084 *)(int)local_78h, (S_005D2B8F_C *)(int)local_70);
                            func_006617FF((S_005D2B8F_C *)(int)local_70, (P_009E5084 *)(int)local_18a, (P_00BADF18 *)((int)local_20c + 16));
                            local_20c->f18 = rand() % 0x1800 + 0x800;
                            local_20c->f00 = rand() % 3;
                            D_00BCB4B8[local_8i].f00 = rand() & 0xfff;
                            D_00BCB4B8[local_8i].f02 = rand() & 0xfff;
                            D_00BCB4B8[local_8i].f04 = rand() & 0xfff;
                            D_00BCB4B8[local_8i].f08 = rand() % 150 + 50;
                            D_00BCB4B8[local_8i].f0A = rand() % 150 + 50;
                            D_00BCB4B8[local_8i].f0C = rand() % 150 + 50;
                        }
                        for (local_1Cc = 0; local_1Cc < 30; local_1Cc++) {
                            local_20c = (S_005AD631_m20 *)(func_005BEBC0((int)func_005AE27B) * 32 + (int)&D_00BECDC8[0].f00);
                            func_005D2D70(local_Ck->f04, D_00BD2828[local_Ck->f04].f2B, (P_00BADF18 *)((int)local_20c + 8));
                            local_18a[1] = 0;
                            local_18a[0] = local_18a[1];
                            local_14n = -500 - rand() % 300;
                            local_78h[0] = (rand() & 0x7ff) - 0x400;
                            local_78h[1] = D_00BD2828[local_Ck->f06].f160 + (rand() & 0x7ff) + 0x400;
                            local_74j = 0;
                            func_00662598((P_009E5084 *)(int)local_78h, (S_005D2B8F_C *)(int)local_70);
                            func_006617FF((S_005D2B8F_C *)(int)local_70, (P_009E5084 *)(int)local_18a, (P_00BADF18 *)((int)local_20c + 16));
                            local_20c->f18 = rand() % 0x1800 + 0x800;
                            local_20c->f00 = rand() % 3;
                        }
                    }
                } else {
                    local_4i -= 7;
                    if (local_4i < 15) {
                    } else {
                        local_Ck->f00 = 0xffff;
                    }
                }
            }
        }
        local_Ck->f02++;
    }
}

/* @draft 0x005ADBDE ff7 func_005ADBDE */
void func_005ADBDE(void)
{
    S_005ADBDE_m38 *local_38g;
    int local_34f[8];
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int unused_4m;

    local_38g = (S_005ADBDE_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14d = local_38g->f02;
    if (local_14d < 22) {
        local_8g = local_14d * 0xe00 / 22 + 512;
        local_Ch = local_8g;
        local_10c = local_Ch;
        if (!D_00DB2454) {
            D_00BCBB04 += 640;
            D_00BCBB0C -= 448;
        }
        func_00662598((P_009E5084 *)D_00BCBB00, (S_005D2B8F_C *)D_008E92F0);
        func_00662E50((S_005D2B8F_C *)D_008E92F0, (P_00A97BB4 *)(int)&local_10c);
        func_00661945((S_005D2B8F_C *)(local_38g->f06 * 64 + (int)D_00BD24E0), D_008E92F0, (S_00660E0B_8 *)(int)local_34f);
        func_00663133((S_00663133_8 *)(int)local_34f);
        func_006631C7((S_00660E0B_8 *)(int)local_34f);
        D_008E9314 = 0;
        D_008E9310 = func_00688905(0, D_00BCBAF8);
        D_00BCB4B0 = func_005D1B14((S_005D1B14_8 *)&D_008E9310, D_00BD27D8 + 112, 12, D_00BCB4B0);
        func_00662598((P_009E5084 *)D_00BCBB08, (S_005D2B8F_C *)D_008E92F0);
        func_00662E50((S_005D2B8F_C *)D_008E92F0, (P_00A97BB4 *)(int)&local_10c);
        func_00661945((S_005D2B8F_C *)(local_38g->f06 * 64 + (int)D_00BD24E0), D_008E92F0, (S_00660E0B_8 *)(int)local_34f);
        func_00662E50((S_005D2B8F_C *)(int)local_34f, (P_00A97BB4 *)D_008E9320);
        func_00663133((S_00663133_8 *)(int)local_34f);
        D_008E9314 = 8;
        D_008E9310 = func_00688905(1, D_00BCBAF8);
        D_00BCB4B0 = func_005D1B14((S_005D1B14_8 *)&D_008E9310, D_00BD27D8 + 112, 12, D_00BCB4B0);
        if (local_14d == 21) {
            func_005BFAB7(1);
            local_38g->f00 = 0xffff;
        }
    } else {
        local_38g->f00 = 0xffff;
    }
    if (!D_00DB2454) {
        local_38g->f02++;
    }
}

/* @draft 0x005ADDE8 ff7 func_005ADDE8 */
void func_005ADDE8(void)
{
    S_005ADDE8_m8 *local_8a;
    int local_4i;

    local_8a = (S_005ADDE8_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8a->f02;
    if (local_4i < 4) {
        D_008E9338[local_8a->f00].f02 = local_4i * 128 / 4;
        D_008E9338[local_8a->f00].f01 = D_008E9338[local_8a->f00].f02;
        D_008E9338[local_8a->f00].f00 = D_008E9338[local_8a->f00].f01;
    } else {
        local_4i -= 4;
        if (local_4i < 4) {
            D_008E9338[local_8a->f00].f02 = 128;
            D_008E9338[local_8a->f00].f01 = 128;
            D_008E9338[local_8a->f00].f00 = 128;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    D_008E9338[local_8a->f00].f08 = (int)func_00688945(2, D_00BCBAF8);
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), local_8a->f18, -0x7d0);
    D_00BCB4B0 = func_005D2532((S_005D2532_8 *)(local_8a->f00 * 20 + (int)D_008E9330), D_00BD27D8 + 112, 12, D_00BCB4B0);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f08 += local_8a->f10;
        local_8a->f0A += local_8a->f12;
        local_8a->f0C += local_8a->f14;
    }
}

/* @draft 0x005ADF84 ff7 func_005ADF84 */
void func_005ADF84(void)
{
    int local_3Cn[4];
    int local_2Cl[4];
    int local_1Cj;
    S_005ADF84_m18 *local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_18e = (S_005ADF84_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14b = local_18e->f02;
    if (local_14b < 14) {
        D_008E9378[local_18e->f00].f02 = 128;
        D_008E9378[local_18e->f00].f01 = 128;
        D_008E9378[local_18e->f00].f00 = 128;
        D_008E9378[local_18e->f00].f03 = 44;
    } else {
        local_14b -= 14;
        if (local_14b < 8) {
            D_008E9378[local_18e->f00].f02 = local_14b * -128 / 8 + 128;
            D_008E9378[local_18e->f00].f01 = D_008E9378[local_18e->f00].f02;
            D_008E9378[local_18e->f00].f00 = D_008E9378[local_18e->f00].f01;
            D_008E9378[local_18e->f00].f03 = 46;
        } else {
            local_18e->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)(D_00BE3A68 * 16 + (int)&D_00BCB4B8[0].f00), (S_005D2B8F_C *)(int)local_3Cn);
    local_8h = local_18e->f18;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_3Cn, (P_00A97BB4 *)(int)&local_10);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_18e + 8), (P_00A21A58 *)(int)(char *)((char *)local_2Cl + 2), (int *)(int)&local_1Cj);
    func_00663133((S_00663133_8 *)(int)local_3Cn);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cn);
    D_008E9378[local_18e->f00].f08 = (int)func_00688945(2, D_00BCBAF8);
    D_00BCB4B0 = func_005D2532((S_005D2532_8 *)(local_18e->f00 * 20 + (int)D_008E9370), D_00BD27D8 + 112, 12, D_00BCB4B0);
    if (!D_00DB2454) {
        local_18e->f02++;
        local_18e->f08 += local_18e->f10;
        local_18e->f0A += local_18e->f12;
        local_18e->f0C += local_18e->f14;
        local_18e->f12 += 10;
        D_00BCB4B8[D_00BE3A68].f00 += D_00BCB4B8[D_00BE3A68].f08;
        D_00BCB4B8[D_00BE3A68].f02 += D_00BCB4B8[D_00BE3A68].f0A;
        D_00BCB4B8[D_00BE3A68].f04 += D_00BCB4B8[D_00BE3A68].f0C;
        if (local_18e->f0A > 0) {
            local_18e->f00 = 0xffff;
        }
    }
}

/* @draft 0x005AE27B ff7 func_005AE27B */
void func_005AE27B(void)
{
    S_005AE27B_m8 *local_8a;
    int local_4i;

    local_8a = (S_005AE27B_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8a->f02;
    if (local_4i < 14) {
        D_008E93B8[local_8a->f00].f02 = 128;
        D_008E93B8[local_8a->f00].f01 = 128;
        D_008E93B8[local_8a->f00].f00 = 128;
    } else {
        local_4i -= 14;
        if (local_4i < 8) {
            D_008E93B8[local_8a->f00].f02 = local_4i * -128 / 8 + 128;
            D_008E93B8[local_8a->f00].f01 = D_008E93B8[local_8a->f00].f02;
            D_008E93B8[local_8a->f00].f00 = D_008E93B8[local_8a->f00].f01;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), local_8a->f18, 0);
    D_008E93B8[local_8a->f00].f08 = (int)func_00688945(2, D_00BCBAF8);
    D_00BCB4B0 = func_005D2532((S_005D2532_8 *)(local_8a->f00 * 20 + (int)D_008E93B0), D_00BD27D8 + 112, 12, D_00BCB4B0);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f08 += local_8a->f10;
        local_8a->f0A += local_8a->f12;
        local_8a->f0C += local_8a->f14;
        if (local_8a->f0A > 0) {
            local_8a->f00 = 0xffff;
        }
    }
}
