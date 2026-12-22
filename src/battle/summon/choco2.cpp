#include "game.h"

/* @draft 0x00507A60 ff7 func_00507A60 */
void func_00507A60(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B41000) {
        local_E4o = 17;
        local_4i = (S_00428FFC_mC *)D_0088E098;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/CHOCO2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B41000, local_18e);
        func_0073F54D(D_0088E090);
    }
}

/* @draft 0x00507B01 ff7 func_00507B01 */
int func_00507B01(int arg0, int arg1)
{
    func_00507A60();
    func_00507B1D(arg0, arg1);
    return 0;
}

/* @draft 0x00507B1D ff7 func_00507B1D */
void func_00507B1D(int arg0, int arg1)
{
    int local_8a;
    s16 local_4i;

    func_005BFE39(D_00B40FA0 = arg0, (S_005BFE39_C *)(int)&local_8a);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00B4102A = 0x800;
    }
    D_00B41022 = local_4i;
    func_0066239E((P_00B3F1F0 *)D_00B41028, (S_00663133_8 *)D_00B41008);
    func_005BEBC0((int)func_00508B5D);
    if (rand() & 0x100) {
        func_00507BD4((int)D_0088E1F0, (int)D_00B41008, arg1);
    } else {
        func_00507BD4((int)D_0088E270, (int)D_00B41008, arg1);
    }
    D_00BEE214 |= 8;
}

/* @draft 0x00507BD4 ff7 func_00507BD4 */
void func_00507BD4(int arg0, int arg1, int arg2)
{
    S_00507BD4_m4 *local_4i;

    local_4i = (S_00507BD4_m4 *)(func_005BEBC0((int)func_00507C14) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x00507C14 ff7 func_00507C14 */
void func_00507C14(void)
{
    s16 local_120o;
    int unused_11Co[64];
    S_00507C14_m1C *local_1Cj;
    P_009E5084 *local_18e;
    int local_14b;
    int local_10;
    S_00507C14_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_00507C14_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_1Cj = (S_00507C14_m1C *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_1Cj + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00B40FDA = 0;
            D_00B40F7A = 0;
            D_00B40FE4 = 0xffff;
            D_00B40F84 = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00B40FDA || !D_00B40F7A) {
            local_120o = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_120o & 0x40) {
                D_00B40FAC = (P_00B40FAC *)&D_00B40FD8;
                D_00B40FB0 = (P_00B40FB0 *)&D_00B40F78;
            } else {
                D_00B40FAC = (P_00B40FAC *)&D_00B40F78;
                D_00B40FB0 = (P_00B40FB0 *)&D_00B40FD8;
            }
            D_00B40FAC->f00 = local_120o & ~0xc0;
            switch ((u32)D_00B40FAC->f00) {
            case 0:
                D_00B40FAC->f02 = func_00508B23((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00B40FAC->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B40FAC->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B40FAC->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00B40FAC->f02 = func_00508B23((int *)((int)local_Ci + 12));
                D_00B40FAC->f20 = (*local_Ci->f0C - D_00B40FAC->f10) / D_00B40FAC->f02;
                local_Ci->f0C++;
                D_00B40FAC->f22 = (*local_Ci->f0C - D_00B40FAC->f12) / D_00B40FAC->f02;
                local_Ci->f0C++;
                D_00B40FAC->f24 = (*local_Ci->f0C - D_00B40FAC->f14) / D_00B40FAC->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00B40FB0->f10 - D_00B40FAC->f10;
                local_18e->f02 = D_00B40FB0->f12 - D_00B40FAC->f12;
                local_18e->f04 = D_00B40FB0->f14 - D_00B40FAC->f14;
                D_00B40FAC->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00B40FAC + 24) = *(Block8 *)((char *)D_00B40FAC + 16);
                D_00B40FAC->f02 = func_00508B23((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B40FAC->f20 = (local_18e->f00 - D_00B40FAC->f10) / D_00B40FAC->f02;
                D_00B40FAC->f22 = (local_18e->f02 - D_00B40FAC->f12) / D_00B40FAC->f02;
                D_00B40FAC->f24 = (local_18e->f04 - D_00B40FAC->f14) / D_00B40FAC->f02;
                switch (D_00B40FB0->f00) {
                case 2:
                    local_1Cj->f00 = D_00B40FB0->f10 + D_00B40FB0->f20 * D_00B40FB0->f02;
                    local_1Cj->f02 = D_00B40FB0->f12 + D_00B40FB0->f22 * D_00B40FB0->f02;
                    local_1Cj->f04 = D_00B40FB0->f14 + D_00B40FB0->f24 * D_00B40FB0->f02;
                    break;
                default:
                    local_1Cj->f00 = D_00B40FB0->f10;
                    local_1Cj->f02 = D_00B40FB0->f12;
                    local_1Cj->f04 = D_00B40FB0->f14;
                }
                local_18e->f00 -= local_1Cj->f00;
                local_18e->f02 -= local_1Cj->f02;
                local_18e->f04 -= local_1Cj->f04;
                D_00B40FAC->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00B40FAC->f04) / D_00B40FAC->f02;
                break;
            case 4:
                D_00B40FAC->f02 = func_00508B23((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00B40FAC->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00B40FAC->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00B40FAC->f14;
                local_Ci->f0C++;
                D_00B40FAC->f18 = (local_18e->f00 - D_00B40FAC->f20 * D_00B40FAC->f02) * 2 / (D_00B40FAC->f02 * D_00B40FAC->f02);
                D_00B40FAC->f1A = (local_18e->f02 - D_00B40FAC->f22 * D_00B40FAC->f02) * 2 / (D_00B40FAC->f02 * D_00B40FAC->f02);
                D_00B40FAC->f1C = (local_18e->f04 - D_00B40FAC->f24 * D_00B40FAC->f02) * 2 / (D_00B40FAC->f02 * D_00B40FAC->f02);
                break;
            case 5:
                D_00B40FAC->f02 = func_00508B23((int *)((int)local_Ci + 12));
                D_00B40FAC->f04 = 0;
                D_00B40FAC->f08 = 0x1000 / D_00B40FAC->f02;
                D_00B40FAC->f18 = D_00B40FAC->f10;
                D_00B40FAC->f1A = D_00B40FAC->f12;
                D_00B40FAC->f1C = D_00B40FAC->f14;
                D_00B40FAC->f20 = *local_Ci->f0C - D_00B40FAC->f10;
                local_Ci->f0C++;
                D_00B40FAC->f22 = *local_Ci->f0C - D_00B40FAC->f12;
                local_Ci->f0C++;
                D_00B40FAC->f24 = *local_Ci->f0C - D_00B40FAC->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00B40FAC->f0C = *local_Ci->f0C++)) {
                    D_00B40FAC->f0C = local_Ci->f14;
                }
                D_00B40FAC->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00B40FAC->f0C = 0xffff;
                break;
            case 8:
                D_00B40FAC->f02 = func_00508B23((int *)((int)local_Ci + 12));
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00B40FAC = (P_00B40FAC *)&D_00B40FD8;
        D_00B40FB0 = (P_00B40FB0 *)&D_00B40F78;
        for (local_14b = 0; local_14b < 2; local_14b++) {
            switch ((u32)D_00B40FAC->f00) {
            case 0:
                break;
            case 4:
                D_00B40FAC->f20 += D_00B40FAC->f18;
                D_00B40FAC->f22 += D_00B40FAC->f1A;
                D_00B40FAC->f24 += D_00B40FAC->f1C;
            case 2:
                D_00B40FAC->f10 += D_00B40FAC->f20;
                D_00B40FAC->f12 += D_00B40FAC->f22;
                D_00B40FAC->f14 += D_00B40FAC->f24;
                break;
            case 3:
                D_00B40FAC->f18 += D_00B40FAC->f20;
                D_00B40FAC->f1A += D_00B40FAC->f22;
                D_00B40FAC->f1C += D_00B40FAC->f24;
                D_00B40FAC->f04 += D_00B40FAC->f08;
                local_8h->f00 = D_00B40FB0->f10 - D_00B40FAC->f18;
                local_8h->f04 = D_00B40FB0->f12 - D_00B40FAC->f1A;
                local_8h->f08 = D_00B40FB0->f14 - D_00B40FAC->f1C;
                func_00663433(local_8h, local_18e);
                D_00B40FAC->f10 = D_00B40FB0->f10 - (local_18e->f00 * D_00B40FAC->f04 >> 12);
                D_00B40FAC->f12 = D_00B40FB0->f12 - (local_18e->f02 * D_00B40FAC->f04 >> 12);
                D_00B40FAC->f14 = D_00B40FB0->f14 - (local_18e->f04 * D_00B40FAC->f04 >> 12);
                break;
            case 5:
                D_00B40FAC->f04 += D_00B40FAC->f08;
                local_4i = D_00B40FAC->f04;
                local_4i = func_00661FF8(func_00661FF8(local_4i / 4) / 4);
                D_00B40FAC->f10 = D_00B40FAC->f18 + (D_00B40FAC->f20 * local_4i >> 12);
                D_00B40FAC->f12 = D_00B40FAC->f1A + (D_00B40FAC->f22 * local_4i >> 12);
                D_00B40FAC->f14 = D_00B40FAC->f1C + (D_00B40FAC->f24 * local_4i >> 12);
            }
            D_00B40FAC->f02--;
            D_00B40FAC = (P_00B40FAC *)&D_00B40F78;
            D_00B40FB0 = (P_00B40FB0 *)&D_00B40FD8;
        }
    }
    if (local_Ci->f10) {
        if (D_00B40FD8 != 8) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00B40FE4 == -1) {
                func_0066298C((P_009E5084 *)&D_00B40FE8, local_8h, (int *)(int)&local_10);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B40FE8, local_8h);
                if (D_00B40FE6 != -1) {
                    func_005D2D70(D_00B40FE4, D_00B40FE6, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B40FE4].f166;
                    local_18e->f02 = D_00BD2828[D_00B40FE4].f168;
                    local_18e->f04 = D_00BD2828[D_00B40FE4].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00B40F78 != 8) {
            if (D_00B40F84 == -1) {
                func_0066298C((P_009E5084 *)&D_00B40F88, local_8h, (int *)(int)&local_10);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B40F88, local_8h);
                if (D_00B40F86 != -1) {
                    func_005D2D70(D_00B40F84, D_00B40F86, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B40F84].f166;
                    local_18e->f02 = D_00BD2828[D_00B40F84].f168;
                    local_18e->f04 = D_00BD2828[D_00B40F84].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00B40FD8 != 8) {
            *(int *)&D_00BE3808 = D_00B40FE8;
            *(int *)&D_00BE380C = D_00B40FEC;
        }
        if (D_00B40F78 != 8) {
            *(int *)&D_00BEC850 = D_00B40F88;
            *(int *)&D_00BEC854 = D_00B40F8C;
        }
    }
}

/* @draft 0x00508B23 ff7 func_00508B23 */
s16 func_00508B23(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00B40F5E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00508B5D ff7 func_00508B5D */
void func_00508B5D(void)
{
    int local_14i;
    int local_10d;
    S_004FAA1C_m14 *local_Cf;
    S_00508B5D_m8 *local_8f;
    int local_4i;

    local_8f = (S_00508B5D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00B41008, (S_00660E0B_8 *)D_00B40FB8);
    if (D_00DB2454) {
    } else {
        local_4i = local_8f->f02;
        if (local_4i < 1) {
        } else {
            local_4i--;
            if (local_4i < 15) {
                if (!local_4i) {
                    local_14i = func_005BEBC0((int)func_00508E24) * 32 + (int)&D_00BECDC8[0].f00;
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 15;
                if (local_4i < 15) {
                    if (local_4i == 14) {
                        local_Cf = func_005BFA10(1);
                        local_Cf->f04 = 0;
                        local_Cf->f06 = 0xd8f0;
                        local_Cf->f08 = D_00B41022;
                        local_Cf->f10 = D_00B4102A;
                    }
                } else {
                    local_4i -= 15;
                    if (local_4i < 12) {
                        if (!local_4i) {
                            func_005BEBC0((int)func_00509602);
                            func_005BEBC0((int)func_00509663);
                        }
                    } else {
                        local_4i -= 12;
                        if (local_4i < 48) {
                            if (local_4i < 3) {
                            } else {
                                local_4i -= 3;
                                if (local_4i < 30) {
                                    if (!local_4i) {
                                        local_14i = func_005BEBC0((int)func_00508FEE) * 32 + (int)&D_00BECDC8[0].f00;
                                        local_14i = func_005BEBC0((int)func_0050918E) * 32 + (int)&D_00BECDC8[0].f00;
                                        local_14i = func_005BEBC0((int)func_00509565) * 32 + (int)&D_00BECDC8[0].f00;
                                    }
                                } else {
                                    local_4i -= 30;
                                    if (local_4i < 15) {
                                        if (!local_4i) {
                                            D_00BD7916 = 0;
                                            D_00BD7915 = D_00BD7916;
                                            D_00BD7914 = D_00BD7915;
                                            for (local_10d = 0; local_10d < D_00BD78FC; local_10d++) {
                                                D_00BD792B[local_10d] |= 8;
                                            }
                                        }
                                        D_00BD7900 = (local_4i << 12) / 15;
                                        if (local_4i == 14) {
                                            func_005BFA10(2);
                                        }
                                    }
                                }
                            }
                        } else {
                            for (local_10d = 0; local_10d < 10; local_10d++) {
                                if (D_00B40FA0 & 1 << local_10d) {
                                    func_005C00C8(local_10d);
                                }
                            }
                            D_00BEE214 = 0;
                            local_8f->f00 = 0xffff;
                            func_0073BF7B(507, 15);
                            func_0073BF7B(508, 15);
                            func_0073BF7B(509, 15);
                        }
                    }
                }
            }
        }
        local_8f->f02++;
    }
}

/* @draft 0x00508E24 ff7 func_00508E24 */
void func_00508E24(void)
{
    int local_Cb;
    S_00508E24_m8 *local_8;
    int local_4i;

    local_8 = (S_00508E24_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B40FA8 & 1)) {
        D_00B40FA8 |= 1;
        D_00B40FA4 = func_00660AC0(0);
    }
    if (D_0099F688) {
        D_0088E2F0 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_0088E2F0 = 0;
    }
    local_4i = local_8->f02;
    if (local_4i < 45) {
        local_Cb = (local_4i << 12) / 45;
        D_00B41060 = (local_Cb * 0x6000 >> 12) + 0x1000;
        D_00B41050 = D_00B41060;
        D_0088E2FA = 0x1000 - local_Cb;
    } else {
        local_4i -= 45;
        if (local_4i < 30) {
            D_00B41060 = 0x6000;
            D_00B41050 = D_00B41060;
            D_0088E2FA = 0;
        } else {
            local_4i -= 30;
            if (local_4i < 15) {
                local_Cb = (local_4i << 12) / 15;
                D_00B41060 = 0x6000;
                D_00B41050 = D_00B41060;
                D_0088E2FA = local_Cb;
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    func_00661945((S_005D2B8F_C *)D_00B40FB8, (char *)&D_00B41050, (S_00660E0B_8 *)D_00B40FA4);
    func_00663133((S_00663133_8 *)D_00B40FA4);
    func_006631C7((S_00660E0B_8 *)D_00B40FA4);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_0088E2F0, D_00BD27D8 + 0x4078, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00508FEE ff7 func_00508FEE */
void func_00508FEE(void)
{
    int local_10i;
    int local_Cd;
    S_00508FEE_m8 *local_8e;
    int local_4i;

    local_8e = (S_00508FEE_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B40F74 & 1)) {
        D_00B40F74 |= 1;
        D_00B40F58 = func_00660AC0(0);
    }
    D_0088E300 = func_00688905(0, D_00B41000);
    local_4i = local_8e->f02;
    if (local_4i < 10) {
        D_0088E30A = 0;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_0088E30A = (local_4i << 12) / 5;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    local_10i = (local_8e->f02 << 12) / 15;
    for (local_Cd = 0; local_Cd < 0; local_Cd++) {
        local_10i = func_00661FF8(local_10i / 4);
    }
    D_00B41080 = (local_10i * 0x5000 >> 12) + 0x1000;
    D_00B41078 = D_00B41080;
    D_00B41070 = D_00B41078;
    func_00661945((S_005D2B8F_C *)D_00B40FB8, (char *)&D_00B41070, (S_00660E0B_8 *)D_00B40F58);
    func_00663133((S_00663133_8 *)D_00B40F58);
    func_006631C7((S_00660E0B_8 *)D_00B40F58);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_0088E300, D_00BD27D8 + 0x406c, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x0050918E ff7 func_0050918E */
void func_0050918E(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    S_0050918E_m14 *local_14e;
    int local_10c;
    int local_Ch;
    S_0050918E_m8 *local_8g;
    int local_4i;

    local_8g = (S_0050918E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_10c = 0; local_10c < 15; local_10c++) {
        local_14e = (S_0050918E_m14 *)(func_005BEBC0((int)func_0050932E) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = rand() & 0xfff;
        if (0) {
            local_18g = 300;
        } else {
            local_18g = rand() % 200 + 100;
        }
        local_Ch = local_18g;
        local_14e->f04 = func_00661FF8(local_4i) * 0xdac >> 12;
        local_14e->f06 = 0;
        local_14e->f08 = func_00661FBD(local_4i) * 0xdac >> 12;
        local_14e->f0C = local_Ch * func_00661FF8(local_4i) >> 12;
        if (0) {
            local_1Cl = 150;
        } else {
            local_1Cl = rand() % 100 + 50;
        }
        local_14e->f0E = -local_1Cl;
        local_14e->f10 = local_Ch * func_00661FBD(local_4i) >> 12;
        if (0) {
            local_20k = 0x8000;
        } else {
            local_20k = rand() % 0x4000 + 0x4000;
        }
        local_14e->f14 = local_20k;
    }
    local_8g->f02++;
    if (local_8g->f02 >= 6) {
        local_8g->f00 = 0xffff;
    }
}

/* @draft 0x0050932E ff7 func_0050932E */
void func_0050932E(void)
{
    S_0050932E_m4 *local_4i;

    local_4i = (S_0050932E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0050948A((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_0088E350 = func_00688985(D_0088E310[local_4i->f02], D_00B41000);
    D_0088E354 = func_00688945(D_0088E310[local_4i->f02], D_00B41000);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088E350, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 16) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
            local_4i->f0C = local_4i->f0C * 0xf00 >> 12;
            local_4i->f0E = local_4i->f0E * 0x1100 >> 12;
            local_4i->f10 = local_4i->f10 * 0xf00 >> 12;
        }
    }
}

/* @draft 0x0050948A ff7 func_0050948A */
int func_0050948A(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00B41040 = arg1;
    D_00B41038 = D_00B41040;
    D_00B41030 = D_00B41038;
    func_00663133((S_00663133_8 *)D_00B40FB8);
    func_006631C7((S_00660E0B_8 *)D_00B40FB8);
    func_0066298C(arg0, (P_00A21A58 *)&D_00B41042, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00B41042, (P_00A21A58 *)(int)&local_14i);
        D_00B41042 += local_14i * arg2 >> 12;
        D_00B41046 += local_10d * arg2 >> 12;
        D_00B4104A += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00B41030);
    func_006631C7((S_00660E0B_8 *)&D_00B41030);
    return (int)&D_00B41030;
}

/* @draft 0x00509565 ff7 func_00509565 */
void func_00509565(void)
{
    s16 local_8a;
    S_00509565_m4 *local_4i;

    local_4i = (S_00509565_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 & 1)) {
            *(int *)&local_8a = local_4i->f02 * -500 / 30 + 500;
            D_00BEC852 -= local_8a;
            D_00BE380A -= local_8a;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00509602 ff7 func_00509602 */
void func_00509602(void)
{
    S_00509602_m4 *local_4i;

    local_4i = (S_00509602_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        D_00BD7A54 -= 0xfd66;
        local_4i->f02++;
        if (local_4i->f02 >= 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00509663 ff7 func_00509663 */
void func_00509663(void)
{
    int local_14i;
    u8 local_10d[4];
    s16 local_Cf[2];
    s16 local_8f[2];
    S_00509663_m4 *local_4i;

    local_4i = (S_00509663_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i = 0x3000000;
    local_10d[0] = 0;
    local_10d[1] = 0;
    local_10d[2] = 0;
    local_10d[3] = 96;
    local_Cf[0] = 0;
    local_Cf[1] = 0;
    local_8f[0] = 640;
    local_8f[1] = 332;
    local_Cf[0] = D_0099C3FC;
    local_Cf[1] = D_0099C400;
    local_8f[0] = D_0099C40C;
    local_8f[1] = D_0099C418;
    func_006669F7(0.974f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)(int)&local_14i);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 12) {
            local_4i->f00 = 0xffff;
        }
    }
}
