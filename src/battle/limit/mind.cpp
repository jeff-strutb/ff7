#include "game.h"

/* @draft 0x004AC360 ff7 func_004AC360 */
void func_004AC360(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0DE0) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_007FC130;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/MIND", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0DE0, local_18e);
    }
}

/* @draft 0x004AC3F0 ff7 func_004AC3F0 */
int func_004AC3F0(int arg0, int arg1)
{
    func_004AC360();
    func_004AC40C(arg0, arg1);
    return 0;
}

/* @draft 0x004AC40C ff7 func_004AC40C */
void func_004AC40C(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_004AC428);
}

/* @draft 0x004AC428 ff7 func_004AC428 */
void func_004AC428(s16 arg0, s16 arg1)
{
    S_004AC428_m4 *local_4i;

    local_4i = (S_004AC428_m4 *)(func_005BEBC0((int)func_004AC461) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
}

/* @draft 0x004AC461 ff7 func_004AC461 */
void func_004AC461(void)
{
    s16 local_7Cl[2];
    s16 local_78i;
    int local_74g[4];
    int local_64h[2];
    int local_5Ch[2];
    int local_54f[8];
    int local_34g;
    int local_30d;
    int local_2Ch;
    int unused_28m;
    S_004AC461_m24 *local_24c;
    int local_20p;
    int unused_1Co;
    s16 local_18a[2];
    s16 local_14n;
    int local_10o;
    S_004AC461_mC *local_Ck;
    int unused_8l;
    int local_4i;

    local_Ck = (S_004AC461_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_Ck->f02;
        if (local_4i < 0) {
        } else {
            local_4i = local_4i;
            if (local_4i < 22) {
                if (!local_4i) {
                    local_24c = (S_004AC461_m24 *)(func_005BEBC0((int)func_004AC851) * 32 + (int)&D_00BECDC8[0].f00);
                    local_24c->f04 = local_Ck->f04;
                    local_24c->f06 = local_Ck->f06;
                    func_005BFF63(32, func_005C0035((P_009E5084 *)(local_Ck->f06 * 0x1aec + (int)&D_00BD2828[0].f166)), 40);
                }
                if (local_4i < 14) {
                    func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(local_Ck->f06 * 64 + (int)D_00BD24E0), (S_00663133_8 *)(int)local_54f);
                    for (local_20p = 0; local_20p < 2; local_20p++) {
                        local_24c = (S_004AC461_m24 *)(func_005BEBC0((int)func_004ACA5A) * 32 + (int)&D_00BECDC8[0].f00);
                        local_18a[1] = 0;
                        local_18a[0] = local_18a[1];
                        local_14n = -(rand() % 1000 + 1000);
                        local_7Cl[0] = (rand() & 0x3ff) - 512;
                        local_7Cl[1] = (rand() & 0x3ff) - 512;
                        local_78i = 0;
                        func_00662598((P_009E5084 *)(int)local_7Cl, (S_005D2B8F_C *)(int)local_74g);
                        *(int *)((char *)local_5Ch + 2) = -180;
                        *(int *)((char *)local_64h + 6) = *(int *)((char *)local_5Ch + 2);
                        *(int *)((char *)local_64h + 2) = *(int *)((char *)local_64h + 6);
                        func_00661945((S_005D2B8F_C *)(int)local_54f, (char *)(int)local_74g, (S_00660E0B_8 *)(int)local_74g);
                        func_00663133((S_00663133_8 *)(int)local_74g);
                        func_006631C7((S_00660E0B_8 *)(int)local_74g);
                        func_0066298C((P_009E5084 *)(int)local_18a, (P_00A21A58 *)(int)&local_34g, (int *)(int)&local_10o);
                        local_24c->f08 = local_34g;
                        local_24c->f0A = local_30d;
                        local_24c->f0C = local_2Ch;
                        local_24c->f10 = (*(int *)((char *)local_64h + 2) - local_34g) / 8;
                        local_24c->f12 = (*(int *)((char *)local_64h + 6) - local_30d) / 8;
                        local_24c->f14 = (*(int *)((char *)local_5Ch + 2) - local_2Ch) / 8;
                        local_24c->f00 = rand() % 3;
                        local_24c->f18 = 0x1000;
                    }
                }
            } else {
                local_4i -= 22;
                if (local_4i < 7) {
                    if (!local_4i) {
                        func_005BFBAC(2);
                        func_005C00C8(local_Ck->f04);
                    }
                    if (local_4i < 3) {
                        for (local_20p = 0; local_20p < 20; local_20p++) {
                            local_24c = (S_004AC461_m24 *)(func_005BEBC0((int)func_004ACBBF) * 32 + (int)&D_00BECDC8[0].f00);
                            func_005D2D70(local_Ck->f04, D_00BD2828[local_Ck->f04].f2B, (P_00BADF18 *)((int)local_24c + 8));
                            local_18a[1] = 0;
                            local_18a[0] = local_18a[1];
                            local_14n = -300 - rand() % 500;
                            local_7Cl[0] = (rand() & 0x3ff) - 512;
                            local_7Cl[1] = D_00BD2828[local_Ck->f06].f160 + (rand() & 0x3ff) + (-512);
                            local_78i = 0;
                            func_00662598((P_009E5084 *)(int)local_7Cl, (S_005D2B8F_C *)(int)local_74g);
                            func_006617FF((S_005D2B8F_C *)(int)local_74g, (P_009E5084 *)(int)local_18a, (P_00BADF18 *)((int)local_24c + 16));
                            local_24c->f18 = rand() % 0x800 + 0x800;
                            local_24c->f00 = rand() % 3;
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

/* @draft 0x004AC851 ff7 func_004AC851 */
void func_004AC851(void)
{
    int unused_54d[7];
    S_004AC851_m38 *local_38h;
    int local_34g[8];
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int unused_4m;

    local_38h = (S_004AC851_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC190 = func_00688905(0, D_00AE0DE0);
    local_14e = local_38h->f02;
    if (local_14e < 22) {
        local_8g = local_14e * 448 / 22 + 64;
        local_Ch = local_8g;
        local_10c = local_Ch;
        if (!D_00DB2454) {
            D_00AE0DEC += 640;
            D_00AE0DF4 -= 448;
        }
        func_00662598((P_009E5084 *)D_00AE0DE8, (S_005D2B8F_C *)D_007FC170);
        func_00662E50((S_005D2B8F_C *)D_007FC170, (P_00A97BB4 *)(int)&local_10c);
        func_00661945((S_005D2B8F_C *)(local_38h->f06 * 64 + (int)D_00BD24E0), D_007FC170, (S_00660E0B_8 *)(int)local_34g);
        func_00663133((S_00663133_8 *)(int)local_34g);
        func_006631C7((S_00660E0B_8 *)(int)local_34g);
        D_007FC194 = 0;
        D_00AE0798 = func_005D1B14((S_005D1B14_8 *)&D_007FC190, D_00BD27D8 + 112, 12, D_00AE0798);
        func_00662598((P_009E5084 *)D_00AE0DF0, (S_005D2B8F_C *)D_007FC170);
        func_00662E50((S_005D2B8F_C *)D_007FC170, (P_00A97BB4 *)(int)&local_10c);
        func_00661945((S_005D2B8F_C *)(local_38h->f06 * 64 + (int)D_00BD24E0), D_007FC170, (S_00660E0B_8 *)(int)local_34g);
        func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)D_007FC1A0);
        func_00663133((S_00663133_8 *)(int)local_34g);
        D_007FC194 = 8;
        D_007FC190 = func_00688905(1, D_00AE0DE0);
        D_00AE0798 = func_005D1B14((S_005D1B14_8 *)&D_007FC190, D_00BD27D8 + 96, 12, D_00AE0798);
        if (local_14e == 21) {
            func_005BFAB7(1);
            local_38h->f00 = 0xffff;
        }
    } else {
        local_38h->f00 = 0xffff;
    }
    if (!D_00DB2454) {
        local_38h->f02++;
    }
}

/* @draft 0x004ACA5A ff7 func_004ACA5A */
void func_004ACA5A(void)
{
    S_004ACA5A_m8 *local_8a;
    int local_4i;

    local_8a = (S_004ACA5A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC1B0 = func_00688985(2, D_00AE0DE0);
    D_007FC1B4 = func_00688945(2, D_00AE0DE0);
    local_4i = local_8a->f02;
    if (local_4i < 4) {
        D_007FC1BA = local_4i * 128 / 4;
        D_007FC1B9 = D_007FC1BA;
        D_007FC1B8 = D_007FC1B9;
    } else {
        local_4i -= 4;
        if (local_4i < 4) {
            D_007FC1BA = 128;
            D_007FC1B9 = D_007FC1BA;
            D_007FC1B8 = D_007FC1B9;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), local_8a->f18, 0);
    D_007FC1BC = local_8a->f00;
    D_00AE0798 = func_005D1F6B((S_005D1F6B_8 *)&D_007FC1B0, D_00BD27D8 + 112, 12, D_00AE0798);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f08 += local_8a->f10;
        local_8a->f0A += local_8a->f12;
        local_8a->f0C += local_8a->f14;
    }
}

/* @draft 0x004ACBBF ff7 func_004ACBBF */
void func_004ACBBF(void)
{
    S_004ACBBF_m8 *local_8a;
    int local_4i;

    local_8a = (S_004ACBBF_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC1C0 = func_00688985(2, D_00AE0DE0);
    D_007FC1C4 = func_00688945(2, D_00AE0DE0);
    local_4i = local_8a->f02;
    if (local_4i < 5) {
        D_007FC1CA = 128;
        D_007FC1C9 = D_007FC1CA;
        D_007FC1C8 = D_007FC1C9;
    } else {
        local_4i -= 5;
        if (local_4i < 10) {
            D_007FC1CA = local_4i * -128 / 10 + 128;
            D_007FC1C9 = D_007FC1CA;
            D_007FC1C8 = D_007FC1C9;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), local_8a->f18, 0);
    D_007FC1CC = local_8a->f00;
    D_00AE0798 = func_005D1F6B((S_005D1F6B_8 *)&D_007FC1C0, D_00BD27D8 + 112, 12, D_00AE0798);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f08 += local_8a->f10;
        local_8a->f0A += local_8a->f12;
        local_8a->f0C += local_8a->f14;
        local_8a->f10 = local_8a->f10 * 0xf00 >> 12;
        local_8a->f12 = local_8a->f12 * 0xf00 >> 12;
        local_8a->f14 = local_8a->f14 * 0xf00 >> 12;
        if (local_8a->f0A > 0) {
            local_8a->f00 = 0xffff;
        }
    }
}
