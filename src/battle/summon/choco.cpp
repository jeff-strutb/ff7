#include "game.h"

/* @draft 0x00509730 ff7 func_00509730 */
void func_00509730(S_00509730_m4 *arg0, S_00509730_C *arg1)
{
    S_00509730_mC *local_Cb;
    int local_8;
    S_00509730_m4 *local_4i;

    local_4i = arg0;
    if (arg1) {
        local_Cb = arg1->f30->f6C;
        if (local_Cb) {
            for (local_8 = 0; local_8 < arg1->f30->f34; local_8++) {
                if (local_Cb->f30) {
                    if (local_4i->f04 == 2) {
                        local_4i->f08 = arg1->f50[local_8];
                        local_4i->f10 = (int)arg1->f50 + local_8 * 4;
                        arg1->f50[local_8] = 0;
                        local_4i->f00 = 1;
                    }
                    if (local_4i->f04 == 3) {
                        local_4i->f0C = arg1->f50[local_8];
                        local_4i->f14 = (int)arg1->f50 + local_8 * 4;
                        arg1->f50[local_8] = 0;
                        local_4i->f00 = 1;
                    }
                    local_4i->f04++;
                }
                *(int *)&local_Cb += 56;
            }
        }
    }
}

/* @draft 0x0050983A ff7 func_0050983A */
void func_0050983A(void)
{
    if (D_00B41090) {
        *D_00B410A0 = D_00B41098;
        *D_00B410A4 = D_00B4109C;
        D_00B41090 = 0;
    }
}

/* @draft 0x0050986C ff7 func_0050986C */
void func_0050986C(S_00428FFC_mC *arg0)
{
    int unused_8d;
    int local_4i;

    if (!D_00B41090) {
        D_00B41094 = 0;
        local_4i = (int)&D_00B41090;
        func_006846B8(local_4i, (int)func_00509730, arg0);
    }
}

/* @draft 0x005098A5 ff7 func_005098A5 */
void func_005098A5(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B41170) {
        local_E4o = 19;
        local_4i = (S_00428FFC_mC *)D_0088E570;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/CHOCO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B41170, local_18e);
        func_0073F54D(D_0088E560);
    }
}

/* @draft 0x00509946 ff7 func_00509946 */
int func_00509946(int arg0, int arg1)
{
    func_005098A5();
    D_0088E732 = 0;
    D_0088E730 = D_0088E732;
    D_0088E734 = 0xc568;
    func_00509980(arg0, arg1);
    return 0;
}

/* @draft 0x00509980 ff7 func_00509980 */
void func_00509980(int arg0, int arg1)
{
    int local_8a;
    s16 local_4i;

    func_005BFE39(D_00B410EC = arg0, (S_005BFE39_C *)(int)&local_8a);
    D_00B41166 = 0;
    D_00B41162 = D_00B41166;
    D_00B4116A = local_4i;
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00B4117A = 0x800;
    }
    func_00662598((P_009E5084 *)D_00B41178, (S_005D2B8F_C *)D_00B41150);
    func_005BEBC0((int)func_0050A950);
    if (rand() & 0x100) {
        func_00509A40((int)D_0088E738, (int)D_00B41150, arg1);
    } else {
        func_00509A40((int)D_0088E7D8, (int)D_00B41150, arg1);
    }
}

/* @draft 0x00509A40 ff7 func_00509A40 */
void func_00509A40(int arg0, int arg1, int arg2)
{
    S_00509A40_m4 *local_4i;

    local_4i = (S_00509A40_m4 *)(func_005BEBC0((int)func_00509A80) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x00509A80 ff7 func_00509A80 */
void func_00509A80(void)
{
    s16 local_20k;
    S_00509A80_m1C *local_1Cl;
    P_009E5084 *local_18g;
    int local_14e;
    int local_10c;
    S_00509A80_mC *local_Ch;
    P_00A21A58 *local_8g;
    int local_4i;

    local_Ch = (S_00509A80_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18g = (P_009E5084 *)func_00660AC0(0);
    local_1Cl = (S_00509A80_m1C *)((int)local_18g + 8);
    local_8g = (P_00A21A58 *)((int)local_1Cl + 8);
    if (!D_00DB2454) {
        if (!local_Ch->f02) {
            D_00B41122 = 0;
            D_00B410C2 = 0;
            D_00B4112C = 0xffff;
            D_00B410CC = 0xffff;
            local_Ch->f02 = 1;
        }
        while (!D_00B41122 || !D_00B410C2) {
            local_20k = *local_Ch->f0C;
            local_Ch->f0C++;
            if (local_20k & 0x40) {
                D_00B41118 = (P_00B41118 *)D_00B41120;
                D_00B4111C = (P_00B4111C *)D_00B410C0;
            } else {
                D_00B41118 = (P_00B41118 *)D_00B410C0;
                D_00B4111C = (P_00B4111C *)D_00B41120;
            }
            D_00B41118->f00 = local_20k & ~0xc0;
            switch ((u32)D_00B41118->f00) {
            case 0:
                D_00B41118->f02 = func_0050A916((int *)((int)local_Ch + 12));
                break;
            case 1:
                D_00B41118->f10 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_00B41118->f12 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_00B41118->f14 = *local_Ch->f0C;
                local_Ch->f0C++;
                break;
            case 2:
                D_00B41118->f02 = func_0050A916((int *)((int)local_Ch + 12));
                D_00B41118->f20 = (*local_Ch->f0C - D_00B41118->f10) / D_00B41118->f02;
                local_Ch->f0C++;
                D_00B41118->f22 = (*local_Ch->f0C - D_00B41118->f12) / D_00B41118->f02;
                local_Ch->f0C++;
                D_00B41118->f24 = (*local_Ch->f0C - D_00B41118->f14) / D_00B41118->f02;
                local_Ch->f0C++;
                break;
            case 3:
                local_18g->f00 = D_00B4111C->f10 - D_00B41118->f10;
                local_18g->f02 = D_00B4111C->f12 - D_00B41118->f12;
                local_18g->f04 = D_00B4111C->f14 - D_00B41118->f14;
                D_00B41118->f04 = func_006631F6(local_18g->f00 * local_18g->f00 + local_18g->f02 * local_18g->f02 + local_18g->f04 * local_18g->f04);
                *(Block8 *)((char *)D_00B41118 + 24) = *(Block8 *)((char *)D_00B41118 + 16);
                D_00B41118->f02 = func_0050A916((int *)((int)local_Ch + 12));
                local_18g->f00 = *local_Ch->f0C;
                local_Ch->f0C++;
                local_18g->f02 = *local_Ch->f0C;
                local_Ch->f0C++;
                local_18g->f04 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_00B41118->f20 = (local_18g->f00 - D_00B41118->f10) / D_00B41118->f02;
                D_00B41118->f22 = (local_18g->f02 - D_00B41118->f12) / D_00B41118->f02;
                D_00B41118->f24 = (local_18g->f04 - D_00B41118->f14) / D_00B41118->f02;
                switch (D_00B4111C->f00) {
                case 2:
                    local_1Cl->f00 = D_00B4111C->f10 + D_00B4111C->f20 * D_00B4111C->f02;
                    local_1Cl->f02 = D_00B4111C->f12 + D_00B4111C->f22 * D_00B4111C->f02;
                    local_1Cl->f04 = D_00B4111C->f14 + D_00B4111C->f24 * D_00B4111C->f02;
                    break;
                default:
                    local_1Cl->f00 = D_00B4111C->f10;
                    local_1Cl->f02 = D_00B4111C->f12;
                    local_1Cl->f04 = D_00B4111C->f14;
                }
                local_18g->f00 -= local_1Cl->f00;
                local_18g->f02 -= local_1Cl->f02;
                local_18g->f04 -= local_1Cl->f04;
                D_00B41118->f08 = (func_006631F6(local_18g->f00 * local_18g->f00 + local_18g->f02 * local_18g->f02 + local_18g->f04 * local_18g->f04) - D_00B41118->f04) / D_00B41118->f02;
                break;
            case 4:
                D_00B41118->f02 = func_0050A916((int *)((int)local_Ch + 12));
                local_18g->f00 = *local_Ch->f0C - D_00B41118->f10;
                local_Ch->f0C++;
                local_18g->f02 = *local_Ch->f0C - D_00B41118->f12;
                local_Ch->f0C++;
                local_18g->f04 = *local_Ch->f0C - D_00B41118->f14;
                local_Ch->f0C++;
                D_00B41118->f18 = (local_18g->f00 - D_00B41118->f20 * D_00B41118->f02) * 2 / (D_00B41118->f02 * D_00B41118->f02);
                D_00B41118->f1A = (local_18g->f02 - D_00B41118->f22 * D_00B41118->f02) * 2 / (D_00B41118->f02 * D_00B41118->f02);
                D_00B41118->f1C = (local_18g->f04 - D_00B41118->f24 * D_00B41118->f02) * 2 / (D_00B41118->f02 * D_00B41118->f02);
                break;
            case 5:
                D_00B41118->f02 = func_0050A916((int *)((int)local_Ch + 12));
                D_00B41118->f04 = 0;
                D_00B41118->f08 = 0x1000 / D_00B41118->f02;
                D_00B41118->f18 = D_00B41118->f10;
                D_00B41118->f1A = D_00B41118->f12;
                D_00B41118->f1C = D_00B41118->f14;
                D_00B41118->f20 = *local_Ch->f0C - D_00B41118->f10;
                local_Ch->f0C++;
                D_00B41118->f22 = *local_Ch->f0C - D_00B41118->f12;
                local_Ch->f0C++;
                D_00B41118->f24 = *local_Ch->f0C - D_00B41118->f14;
                local_Ch->f0C++;
                break;
            case 6:
                if (!(D_00B41118->f0C = *local_Ch->f0C++)) {
                    D_00B41118->f0C = local_Ch->f14;
                }
                D_00B41118->f0E = *local_Ch->f0C;
                local_Ch->f0C++;
                break;
            case 7:
                D_00B41118->f0C = 0xffff;
                break;
            default:
                local_Ch->f00 = 0xffff;
                return;
            }
        }
        D_00B41118 = (P_00B41118 *)D_00B41120;
        D_00B4111C = (P_00B4111C *)D_00B410C0;
        for (local_14e = 0; local_14e < 2; local_14e++) {
            switch ((u32)D_00B41118->f00) {
            case 0:
                break;
            case 4:
                D_00B41118->f20 += D_00B41118->f18;
                D_00B41118->f22 += D_00B41118->f1A;
                D_00B41118->f24 += D_00B41118->f1C;
            case 2:
                D_00B41118->f10 += D_00B41118->f20;
                D_00B41118->f12 += D_00B41118->f22;
                D_00B41118->f14 += D_00B41118->f24;
                break;
            case 3:
                D_00B41118->f18 += D_00B41118->f20;
                D_00B41118->f1A += D_00B41118->f22;
                D_00B41118->f1C += D_00B41118->f24;
                D_00B41118->f04 += D_00B41118->f08;
                local_8g->f00 = D_00B4111C->f10 - D_00B41118->f18;
                local_8g->f04 = D_00B4111C->f12 - D_00B41118->f1A;
                local_8g->f08 = D_00B4111C->f14 - D_00B41118->f1C;
                func_00663433(local_8g, local_18g);
                D_00B41118->f10 = D_00B4111C->f10 - (local_18g->f00 * D_00B41118->f04 >> 12);
                D_00B41118->f12 = D_00B4111C->f12 - (local_18g->f02 * D_00B41118->f04 >> 12);
                D_00B41118->f14 = D_00B4111C->f14 - (local_18g->f04 * D_00B41118->f04 >> 12);
                break;
            case 5:
                D_00B41118->f04 += D_00B41118->f08;
                local_4i = D_00B41118->f04;
                local_4i = func_00661FF8(func_00661FF8(local_4i / 4) / 4);
                D_00B41118->f10 = D_00B41118->f18 + (D_00B41118->f20 * local_4i >> 12);
                D_00B41118->f12 = D_00B41118->f1A + (D_00B41118->f22 * local_4i >> 12);
                D_00B41118->f14 = D_00B41118->f1C + (D_00B41118->f24 * local_4i >> 12);
            }
            D_00B41118->f02--;
            D_00B41118 = (P_00B41118 *)D_00B410C0;
            D_00B4111C = (P_00B4111C *)D_00B41120;
        }
    }
    if (local_Ch->f10) {
        func_00663133(local_Ch->f10);
        func_006631C7((S_00660E0B_8 *)local_Ch->f10);
        if (D_00B4112C == -1) {
            func_0066298C((P_009E5084 *)&D_00B41130, local_8g, (int *)(int)&local_10c);
            D_00BE3808 = local_8g->f00;
            D_00BE380A = local_8g->f04;
            D_00BE380C = local_8g->f08;
        } else {
            func_0066189E((P_009E5084 *)&D_00B41130, local_8g);
            if (D_00B4112E != -1) {
                func_005D2D70(D_00B4112C, D_00B4112E, (P_00BADF18 *)local_18g);
            } else {
                local_18g->f00 = D_00BD2828[D_00B4112C].f166;
                local_18g->f02 = D_00BD2828[D_00B4112C].f168;
                local_18g->f04 = D_00BD2828[D_00B4112C].f16A;
            }
            D_00BE3808 = local_8g->f00 + local_18g->f00;
            D_00BE380A = local_8g->f04 + local_18g->f02;
            D_00BE380C = local_8g->f08 + local_18g->f04;
            func_00663133(local_Ch->f10);
            func_006631C7((S_00660E0B_8 *)local_Ch->f10);
        }
        if (D_00B410CC == -1) {
            func_0066298C((P_009E5084 *)&D_00B410D0, local_8g, (int *)(int)&local_10c);
            D_00BEC850 = local_8g->f00;
            D_00BEC852 = local_8g->f04;
            D_00BEC854 = local_8g->f08;
        } else {
            func_0066189E((P_009E5084 *)&D_00B410D0, local_8g);
            if (D_00B410CE != -1) {
                func_005D2D70(D_00B410CC, D_00B410CE, (P_00BADF18 *)local_18g);
            } else {
                local_18g->f00 = D_00BD2828[D_00B410CC].f166;
                local_18g->f02 = D_00BD2828[D_00B410CC].f168;
                local_18g->f04 = D_00BD2828[D_00B410CC].f16A;
            }
            D_00BEC850 = local_8g->f00 + local_18g->f00;
            D_00BEC852 = local_8g->f04 + local_18g->f02;
            D_00BEC854 = local_8g->f08 + local_18g->f04;
        }
    } else {
        *(int *)&D_00BE3808 = D_00B41130;
        *(int *)&D_00BE380C = D_00B41134;
        *(int *)&D_00BEC850 = D_00B410D0;
        *(int *)&D_00BEC854 = D_00B410D4;
    }
}

/* @draft 0x0050A916 ff7 func_0050A916 */
s16 func_0050A916(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00B410A6[-local_4i];
    }
    return local_4i;
}

/* @draft 0x0050A950 ff7 func_0050A950 */
void func_0050A950(void)
{
    S_0050A950_m14 *local_14i;
    int local_10d;
    S_004FAA1C_m14 *local_Cf;
    S_0050A950_m8 *local_8f;
    int local_4i;

    local_8f = (S_0050A950_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00B41150, (S_00660E0B_8 *)D_00B410F8);
    if (D_00DB2454) {
    } else {
        local_4i = local_8f->f02;
        if (local_4i < 5) {
            if (local_4i == 4) {
                local_Cf = func_005BFA10(1);
                local_Cf->f04 = 0;
                local_Cf->f06 = 0;
                local_Cf->f08 = D_00B4116A - 0x3a98;
                local_Cf->f10 = D_00B4117A + 0x800;
            }
        } else {
            local_4i -= 5;
            if (local_4i < 20) {
                if (!local_4i) {
                    local_14i = (S_0050A950_m14 *)(func_005BEBC0((int)func_0050AC4A) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005BEBC0((int)func_0050B113);
                }
                if (!local_4i) {
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 20;
                if (local_4i < 20) {
                } else {
                    local_4i -= 20;
                    if (local_4i < 20) {
                    } else {
                        local_4i -= 20;
                        if (local_4i < 20) {
                            if (!local_4i) {
                                local_14i = (S_0050A950_m14 *)(func_005BEBC0((int)func_0050AFED) * 32 + (int)&D_00BECDC8[0].f00);
                                local_14i = (S_0050A950_m14 *)(func_005BEBC0((int)func_0050B3F3) * 32 + (int)&D_00BECDC8[0].f00);
                            }
                            if (!local_4i) {
                                func_005BFF63(34, 64, 1);
                            }
                        } else {
                            local_4i -= 20;
                            if (local_4i < 25) {
                                if (!local_4i) {
                                    local_14i = (S_0050A950_m14 *)(func_005BEBC0((int)func_0050B267) * 32 + (int)&D_00BECDC8[0].f00);
                                    local_14i->f04 = 50;
                                    local_14i->f06 = 0xfe0c;
                                    local_14i->f08 = 0xec78;
                                    local_14i = (S_0050A950_m14 *)(func_005BEBC0((int)func_0050B646) * 32 + (int)&D_00BECDC8[0].f00);
                                }
                            } else {
                                local_4i -= 25;
                                if (local_4i < 5) {
                                } else {
                                    local_4i -= 5;
                                    if (local_4i < 20) {
                                        if (local_4i == 18) {
                                            local_Cf = func_005BFA10(2);
                                        }
                                    } else {
                                        local_4i -= 20;
                                        if (local_4i < 15) {
                                            if (!local_4i) {
                                                for (local_10d = 0; local_10d < 10; local_10d++) {
                                                    if (D_00B410EC & 1 << local_10d) {
                                                        func_005C00C8(local_10d);
                                                    }
                                                }
                                            }
                                        } else {
                                            local_8f->f00 = 0xffff;
                                            func_0073BF7B(589, 15);
                                            func_0073BF7B(590, 15);
                                            func_0073BF7B(591, 15);
                                            func_0073BF7B(592, 15);
                                            func_0073BF7B(593, 15);
                                            func_0073BF7B(594, 15);
                                            func_0050983A();
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        local_8f->f02++;
    }
}

/* @draft 0x0050AC4A ff7 func_0050AC4A */
void func_0050AC4A(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    S_0050AC4A_m14 *local_14e;
    int local_10c;
    int local_Ch;
    S_0050AC4A_m8 *local_8g;
    int local_4i;

    local_8g = (S_0050AC4A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_10c = 0; local_10c < 3; local_10c++) {
        local_14e = (S_0050AC4A_m14 *)(func_005BEBC0((int)func_0050ADD0) * 32 + (int)&D_00BECDC8[0].f00);
        local_14e->f04 = D_0088E730;
        local_14e->f06 = D_0088E732;
        local_14e->f08 = D_0088E734;
        if (0) {
            local_18g = 200;
        } else {
            local_18g = rand() % 100 + 100;
        }
        local_Ch = local_18g;
        local_4i = rand() & 0x7ff;
        local_14e->f0C = func_00661FBD(local_4i) * local_Ch >> 12;
        if (0) {
            local_1Cl = 50;
        } else {
            local_1Cl = rand() % 30 + 20;
        }
        local_14e->f0E = -local_1Cl;
        local_14e->f10 = -func_00661FF8(local_4i) * local_Ch >> 12;
        if (0) {
            local_20k = 0x1800;
        } else {
            local_20k = rand() % 0x800 + 0x1000;
        }
        local_14e->f14 = local_20k;
    }
    local_8g->f02++;
    if (local_8g->f02 >= 60) {
        local_8g->f00 = 0xffff;
    }
}

/* @draft 0x0050ADD0 ff7 func_0050ADD0 */
void func_0050ADD0(void)
{
    S_0050ADD0_m4 *local_4i;

    local_4i = (S_0050ADD0_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0050AF12((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_0088E870 = func_00688985(D_0088E6F0[local_4i->f02], D_00B41170);
    D_0088E874 = func_00688945(D_0088E6F0[local_4i->f02], D_00B41170);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088E870, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 16) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
            local_4i->f0C = local_4i->f0C * 0xe00 >> 12;
            local_4i->f10 = local_4i->f10 * 0xe00 >> 12;
        }
    }
}

/* @draft 0x0050AF12 ff7 func_0050AF12 */
int func_0050AF12(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00B41190 = arg1;
    D_00B41188 = D_00B41190;
    D_00B41180 = D_00B41188;
    func_00663133((S_00663133_8 *)D_00B410F8);
    func_006631C7((S_00660E0B_8 *)D_00B410F8);
    func_0066298C(arg0, (P_00A21A58 *)&D_00B41192, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00B41192, (P_00A21A58 *)(int)&local_14i);
        D_00B41192 += local_14i * arg2 >> 12;
        D_00B41196 += local_10d * arg2 >> 12;
        D_00B4119A += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00B41180);
    func_006631C7((S_00660E0B_8 *)&D_00B41180);
    return (int)&D_00B41180;
}

/* @draft 0x0050AFED ff7 func_0050AFED */
void func_0050AFED(void)
{
    S_0050AFED_m8 *local_8a;
    int local_4i;

    local_8a = (S_0050AFED_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088E890 = func_00688945(18, D_00B41170);
    local_4i = local_8a->f02 % 7;
    if (local_4i < 3) {
        D_0088E8A0 = (local_4i << 12) / 3 + 0x1000;
        D_0088E898 = D_0088E8A0;
    } else {
        local_4i -= 3;
        D_0088E8A0 = local_4i * -0x1000 / 4 + 0x2000;
        D_0088E898 = D_0088E8A0;
    }
    D_0088E8B2 = func_006615D2() * 8;
    func_00663133((S_00663133_8 *)&D_0088E898);
    func_006631C7((S_00660E0B_8 *)&D_0088E898);
    D_00BEC990 = func_005D2532((S_005D2532_8 *)D_0088E880, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8a->f02++;
        if (local_8a->f02 >= 20) {
            local_8a->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050B113 ff7 func_0050B113 */
void func_0050B113(void)
{
    S_0050B113_m8 *local_8a;
    int local_4i;

    local_8a = (S_0050B113_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B410F0 & 1)) {
        D_00B410F0 |= 1;
        D_00B410F4 = (P_00B410F4 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        local_4i = local_8a->f02;
        if (local_4i < 60) {
            D_0088E734 = local_4i * 0x3a98 / 60 - 0x3a98;
        } else {
            local_4i -= 60;
            if (local_4i < 20) {
                if (local_4i == 19) {
                    D_00BD7A4C += 0x400;
                    D_0088E734 = 0xec78;
                    D_0088E730 = 0xfd12;
                }
            } else {
                local_4i -= 20;
                if (local_4i < 50) {
                } else {
                    local_8a->f00 = 0xffff;
                    return;
                }
            }
        }
        func_00663133((S_00663133_8 *)D_00B41150);
        func_006631C7((S_00660E0B_8 *)D_00B41150);
        func_0066298C((P_009E5084 *)&D_0088E730, (P_00A21A58 *)D_00B410F4, (int *)((int)D_00B410F4 + 16));
        D_00BD7A52 = D_00B410F4->f00;
        D_00BD7A54 = D_00B410F4->f04;
        D_00BD7A56 = D_00B410F4->f08;
        local_8a->f02++;
    }
}

/* @draft 0x0050B267 ff7 func_0050B267 */
void func_0050B267(void)
{
    int local_Cb;
    S_0050B267_m8 *local_8;
    int local_4i;

    local_8 = (S_0050B267_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B41148 & 1)) {
        D_00B41148 |= 1;
        D_00B410E8 = (P_009E5084 *)func_00660AC0(0);
    }
    D_0088E8B8 = func_00688985(16, D_00B41170);
    D_0088E8BC = func_00688945(16, D_00B41170);
    local_4i = local_8->f0E;
    for (local_Cb = 0; local_Cb < 4; local_Cb++) {
        D_00B410E8->f00 = local_8->f04 + (func_00661FF8(local_4i) * 150 >> 12);
        D_00B410E8->f02 = local_8->f06;
        D_00B410E8->f04 = local_8->f08 + (func_00661FBD(local_4i) * 150 >> 12);
        func_0050AF12(D_00B410E8, 0x500, 0);
        D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088E8B8, D_00BD27D8 + 112, 12, D_00BEC990);
        local_4i += 0x400;
    }
    if (!D_00DB2454) {
        local_8->f02++;
        if (local_8->f02 >= 35) {
            local_8->f00 = 0xffff;
        } else {
            local_8->f0E += 64;
        }
    }
}

/* @draft 0x0050B3F3 ff7 func_0050B3F3 */
void func_0050B3F3(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    S_0050B3F3_mC *local_Ch;
    int local_8g;
    S_0050B3F3_m4 *local_4i;

    local_4i = (S_0050B3F3_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_8g = 0; local_8g < 3; local_8g++) {
        local_Ch = (S_0050B3F3_mC *)(func_005BEBC0((int)func_0050B560) * 32 + (int)&D_00BECDC8[0].f00);
        if (0) {
            local_10c = 0x7d0;
        } else {
            local_10c = rand() % 0xfa0 - 0x7d0;
        }
        local_Ch->f04 = local_10c;
        local_Ch->f06 = 0;
        if (0) {
            local_14d = 0;
        } else {
            local_14d = rand() % 0xbb8 - 0xbb8;
        }
        local_Ch->f08 = local_14d;
        local_Ch->f0C = 0;
        if (0) {
            local_18f = 50;
        } else {
            local_18f = rand() % 30 + 20;
        }
        local_Ch->f0E = -local_18f;
        local_Ch->f10 = 0;
        if (0) {
            local_1Ck = 0x3000;
        } else {
            local_1Ck = rand() % 0x2000 + 0x1000;
        }
        local_Ch->f14 = local_1Ck;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 50) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0050B560 ff7 func_0050B560 */
void func_0050B560(void)
{
    S_0050B560_m4 *local_4i;

    local_4i = (S_0050B560_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0050AF12((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_0088E8C8 = func_00688985(D_0088E6F0[local_4i->f02], D_00B41170);
    D_0088E8CC = func_00688945(D_0088E6F0[local_4i->f02], D_00B41170);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088E8C8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 16) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f06 += local_4i->f0E;
        }
    }
}

/* @draft 0x0050B646 ff7 func_0050B646 */
void func_0050B646(void)
{
    int local_28g[8];
    int local_8;
    S_0050B646_m4 *local_4i;

    local_4i = (S_0050B646_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00BD8494) {
        func_0050986C((S_00428FFC_mC *)D_00BD8494[1]);
    }
    D_0088E928 = func_00688985(17, D_00B41170);
    D_0088E92C = func_00688945(17, D_00B41170);
    func_00429328(3, 13, (S_00663133_8 *)(int)local_28g);
    func_00663133((S_00663133_8 *)(int)local_28g);
    func_006631C7((S_00660E0B_8 *)(int)local_28g);
    func_0066298C((P_009E5084 *)D_0088E8D8, (P_00A21A58 *)D_0088E8FA, (int *)(int)&local_8);
    func_0066298C((P_009E5084 *)D_0088E8E0, (P_00A21A58 *)D_0088E91A, (int *)(int)&local_8);
    D_0088E934 = local_4i->f02 & 7;
    func_00663133((S_00663133_8 *)D_0088E8E8);
    func_006631C7((S_00660E0B_8 *)D_0088E8E8);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088E928, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    func_00663133((S_00663133_8 *)D_0088E908);
    func_006631C7((S_00660E0B_8 *)D_0088E908);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088E928, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 50) {
            local_4i->f00 = 0xffff;
        }
    }
}
