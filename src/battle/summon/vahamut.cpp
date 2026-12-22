#include "game.h"

/* @draft 0x00497700 ff7 func_00497700 */
void func_00497700(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AA1138) {
        local_E4o = 28;
        local_4i = (S_00428FFC_mC *)D_007F2638;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/VAHAMUT", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AA1138, local_18e);
        func_0073F54D(D_007F1D18);
    }
}

/* @draft 0x004977A1 ff7 func_004977A1 */
void func_004977A1(int arg0, S_004977A1_C *arg1, S_004977A1_10 *arg2)
{
    float local_8a;
    S_004977A1_m4 *local_4i;

    local_8a = (float)D_00AA10E8 / 40.0f;
    local_4i = (S_004977A1_m4 *)((int)D_007F1D30 + arg0 * 8);
    arg2->f00 = ((float)local_4i->f00 - arg1->f00) * local_8a + arg1->f00;
    arg2->f04 = ((float)local_4i->f02 - arg1->f04) * local_8a + arg1->f04;
    arg2->f08 = ((float)local_4i->f04 - arg1->f08) * local_8a + arg1->f08;
}

/* @draft 0x00497829 ff7 func_00497829 */
int func_00497829(int arg0, int arg1)
{
    P_00824EA0 *local_4i;

    D_00AA10DC = func_00666D07();
    func_00497700();
    local_4i = func_00688905(2, D_00AA1138);
    if (local_4i) {
        D_00AA10E8 = 0;
        func_006735AA((int)func_004977A1, local_4i->f04);
    }
    func_00497889(arg0, arg1);
    return 0;
}

/* @draft 0x00497889 ff7 func_00497889 */
void func_00497889(int arg0, int arg1)
{
    int local_8a;
    s16 local_4i;

    func_005BFE39(D_00AA10D4 = arg0, (S_005BFE39_C *)(int)&local_8a);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00AA1052 = local_4i + 0x2710;
        D_00AA1142 = 0x800;
    } else {
        D_00AA1052 = local_4i - 0x2710;
    }
    func_00662598((P_009E5084 *)D_00AA1140, (S_005D2B8F_C *)D_00AA1038);
    func_005BEBC0((int)func_0049AD5C);
    func_005BEBC0((int)func_00498A06);
    if (rand() & 0x100) {
        func_00497967((int)D_007F2870, (int)D_00AA1038, arg1);
    } else {
        func_00497967((int)D_007F29A0, (int)D_00AA1038, arg1);
    }
    D_00BEE214 |= 8;
}

/* @draft 0x00497967 ff7 func_00497967 */
void func_00497967(int arg0, int arg1, int arg2)
{
    S_00497967_m4 *local_4i;

    local_4i = (S_00497967_m4 *)(func_005BEBC0((int)func_004979A7) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x004979A7 ff7 func_004979A7 */
void func_004979A7(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_004979A7_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_004979A7_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_004979A7_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_004979A7_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00AA110A = 0;
            D_00AA10A2 = 0;
            D_00AA1114 = 0xffff;
            D_00AA10AC = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00AA110A || !D_00AA10A2) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00AA10EC = (P_00AA10EC *)&D_00AA1108;
                D_00AA10F4 = (P_00AA10F4 *)&D_00AA10A0;
            } else {
                D_00AA10EC = (P_00AA10EC *)&D_00AA10A0;
                D_00AA10F4 = (P_00AA10F4 *)&D_00AA1108;
            }
            D_00AA10EC->f00 = local_12C & ~0xc0;
            switch ((u32)D_00AA10EC->f00) {
            case 0:
                D_00AA10EC->f02 = func_004988ED((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00AA10EC->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AA10EC->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AA10EC->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00AA10EC->f02 = func_004988ED((int *)((int)local_Ci + 12));
                D_00AA10EC->f20 = (*local_Ci->f0C - D_00AA10EC->f10) / D_00AA10EC->f02;
                local_Ci->f0C++;
                D_00AA10EC->f22 = (*local_Ci->f0C - D_00AA10EC->f12) / D_00AA10EC->f02;
                local_Ci->f0C++;
                D_00AA10EC->f24 = (*local_Ci->f0C - D_00AA10EC->f14) / D_00AA10EC->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00AA10F4->f10 - D_00AA10EC->f10;
                local_18e->f02 = D_00AA10F4->f12 - D_00AA10EC->f12;
                local_18e->f04 = D_00AA10F4->f14 - D_00AA10EC->f14;
                D_00AA10EC->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00AA10EC + 24) = *(Block8 *)((char *)D_00AA10EC + 16);
                D_00AA10EC->f02 = func_004988ED((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AA10EC->f20 = (local_18e->f00 - D_00AA10EC->f10) / D_00AA10EC->f02;
                D_00AA10EC->f22 = (local_18e->f02 - D_00AA10EC->f12) / D_00AA10EC->f02;
                D_00AA10EC->f24 = (local_18e->f04 - D_00AA10EC->f14) / D_00AA10EC->f02;
                switch (D_00AA10F4->f00) {
                case 2:
                    local_20f->f00 = D_00AA10F4->f10 + D_00AA10F4->f20 * D_00AA10F4->f02;
                    local_20f->f02 = D_00AA10F4->f12 + D_00AA10F4->f22 * D_00AA10F4->f02;
                    local_20f->f04 = D_00AA10F4->f14 + D_00AA10F4->f24 * D_00AA10F4->f02;
                    break;
                default:
                    local_20f->f00 = D_00AA10F4->f10;
                    local_20f->f02 = D_00AA10F4->f12;
                    local_20f->f04 = D_00AA10F4->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00AA10EC->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00AA10EC->f04) / D_00AA10EC->f02;
                break;
            case 4:
                D_00AA10EC->f02 = func_004988ED((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00AA10EC->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00AA10EC->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00AA10EC->f14;
                local_Ci->f0C++;
                D_00AA10EC->f18 = (local_18e->f00 - D_00AA10EC->f20 * D_00AA10EC->f02) * 2 / (D_00AA10EC->f02 * D_00AA10EC->f02);
                D_00AA10EC->f1A = (local_18e->f02 - D_00AA10EC->f22 * D_00AA10EC->f02) * 2 / (D_00AA10EC->f02 * D_00AA10EC->f02);
                D_00AA10EC->f1C = (local_18e->f04 - D_00AA10EC->f24 * D_00AA10EC->f02) * 2 / (D_00AA10EC->f02 * D_00AA10EC->f02);
                break;
            case 5:
                D_00AA10EC->f02 = func_004988ED((int *)((int)local_Ci + 12));
                D_00AA10EC->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AA10EC->f04 = 0;
                D_00AA10EC->f08 = 0x1000 / D_00AA10EC->f02;
                D_00AA10EC->f18 = D_00AA10EC->f10;
                D_00AA10EC->f1A = D_00AA10EC->f12;
                D_00AA10EC->f1C = D_00AA10EC->f14;
                D_00AA10EC->f20 = *local_Ci->f0C - D_00AA10EC->f10;
                local_Ci->f0C++;
                D_00AA10EC->f22 = *local_Ci->f0C - D_00AA10EC->f12;
                local_Ci->f0C++;
                D_00AA10EC->f24 = *local_Ci->f0C - D_00AA10EC->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00AA10EC->f0C = *local_Ci->f0C++)) {
                    D_00AA10EC->f0C = local_Ci->f14;
                }
                D_00AA10EC->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00AA10EC->f0C = 0xffff;
                break;
            case 9:
                D_00AA10EC->f02 = func_004988ED((int *)((int)local_Ci + 12));
                break;
            case 8:
                D_00BF762C = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00AA10EC = (P_00AA10EC *)&D_00AA1108;
        D_00AA10F4 = (P_00AA10F4 *)&D_00AA10A0;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00AA10EC->f00) {
            case 0:
                break;
            case 4:
                D_00AA10EC->f20 += D_00AA10EC->f18;
                D_00AA10EC->f22 += D_00AA10EC->f1A;
                D_00AA10EC->f24 += D_00AA10EC->f1C;
            case 2:
                D_00AA10EC->f10 += D_00AA10EC->f20;
                D_00AA10EC->f12 += D_00AA10EC->f22;
                D_00AA10EC->f14 += D_00AA10EC->f24;
                break;
            case 3:
                D_00AA10EC->f18 += D_00AA10EC->f20;
                D_00AA10EC->f1A += D_00AA10EC->f22;
                D_00AA10EC->f1C += D_00AA10EC->f24;
                D_00AA10EC->f04 += D_00AA10EC->f08;
                local_8h->f00 = D_00AA10F4->f10 - D_00AA10EC->f18;
                local_8h->f04 = D_00AA10F4->f12 - D_00AA10EC->f1A;
                local_8h->f08 = D_00AA10F4->f14 - D_00AA10EC->f1C;
                func_00663433(local_8h, local_18e);
                D_00AA10EC->f10 = D_00AA10F4->f10 - (local_18e->f00 * D_00AA10EC->f04 >> 12);
                D_00AA10EC->f12 = D_00AA10F4->f12 - (local_18e->f02 * D_00AA10EC->f04 >> 12);
                D_00AA10EC->f14 = D_00AA10F4->f14 - (local_18e->f04 * D_00AA10EC->f04 >> 12);
                break;
            case 5:
                D_00AA10EC->f04 += D_00AA10EC->f08;
                local_4i = D_00AA10EC->f04;
                local_4i = func_00498927(local_4i, D_00AA10EC->f28);
                D_00AA10EC->f10 = D_00AA10EC->f18 + (D_00AA10EC->f20 * local_4i >> 12);
                D_00AA10EC->f12 = D_00AA10EC->f1A + (D_00AA10EC->f22 * local_4i >> 12);
                D_00AA10EC->f14 = D_00AA10EC->f1C + (D_00AA10EC->f24 * local_4i >> 12);
            }
            D_00AA10EC->f02--;
            D_00AA10EC = (P_00AA10EC *)&D_00AA10A0;
            D_00AA10F4 = (P_00AA10F4 *)&D_00AA1108;
        }
    }
    if (local_Ci->f10) {
        if (D_00AA1108 != 9) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00AA1114 == -1) {
                func_0066298C((P_009E5084 *)&D_00AA1118, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00AA1118, local_8h);
                if (D_00AA1116 != -1) {
                    func_005D2D70(D_00AA1114, D_00AA1116, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00AA1114].f166;
                    local_18e->f02 = D_00BD2828[D_00AA1114].f168;
                    local_18e->f04 = D_00BD2828[D_00AA1114].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00AA10A0 != 9) {
            if (D_00AA10AC == -1) {
                func_0066298C((P_009E5084 *)&D_00AA10B0, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00AA10B0, local_8h);
                if (D_00AA10AE != -1) {
                    func_005D2D70(D_00AA10AC, D_00AA10AE, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00AA10AC].f166;
                    local_18e->f02 = D_00BD2828[D_00AA10AC].f168;
                    local_18e->f04 = D_00BD2828[D_00AA10AC].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00AA1108 != 9) {
            *(int *)&D_00BE3808 = D_00AA1118;
            *(int *)&D_00BE380C = D_00AA111C;
        }
        if (D_00AA10A0 != 9) {
            *(int *)&D_00BEC850 = D_00AA10B0;
            *(int *)&D_00BEC854 = D_00AA10B4;
        }
    }
}

/* @draft 0x004988ED ff7 func_004988ED */
s16 func_004988ED(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00AA1086[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00498927 ff7 func_00498927 */
int func_00498927(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = arg0;
    if (arg1 > 0) {
        local_8 = arg1 >> 8;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
    } else {
        arg1 = -arg1;
        local_8 = arg1 >> 8;
        arg0 = 0x1000 - arg0;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
    }
    local_8 = (arg1 & 0xff) + 1;
    arg0 = arg0 * local_8 + local_Cb * (256 - local_8) >> 8;
    return arg0;
}

/* @draft 0x00498A06 ff7 func_00498A06 */
void func_00498A06(void)
{
    S_00498A06_m20 *local_20k;
    P_00A21A58 *local_1Cl;
    int local_18g;
    int unused_14o;
    S_00498A06_m10 *local_10c;
    int local_Ch;
    int local_8g;
    S_00498A06_m4 *local_4i;

    local_10c = (S_00498A06_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AA10CC & 1)) {
        D_00AA10CC |= 1;
        D_00AA1100 = func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00AA1038, (S_00660E0B_8 *)D_00AA1060);
    if (D_00DB2454) {
    } else {
        local_1Cl = func_00660AC0(0);
        local_Ch = (int)local_1Cl + 8;
        local_8g = local_10c->f02;
        if (local_8g < 10) {
            if (!local_8g) {
                D_00BF757A = 0;
                D_00BF7579 = D_00BF757A;
                D_00BF7578 = D_00BF7579;
                func_005BFBD5(0x1000, 5);
            }
            if (local_8g == 9) {
                D_00BEE214 |= 7;
            }
        } else {
            local_8g -= 10;
            if (local_8g < 45) {
                if (!local_8g) {
                    local_20k = (S_00498A06_m20 *)(func_005BEBC0((int)func_00499197) * 32 + (int)&D_00BECDC8[0].f00);
                    local_20k = (S_00498A06_m20 *)(func_005BEBC0((int)func_004994B0) * 32 + (int)&D_00BECDC8[0].f00);
                }
                if (!local_8g) {
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_8g -= 45;
                if (local_8g < 30) {
                } else {
                    local_8g -= 30;
                    if (local_8g < 10) {
                        if (!local_8g) {
                            local_20k = (S_00498A06_m20 *)(func_005BEBC0((int)func_0049A4CB) * 32 + (int)&D_00BECDC8[0].f00);
                        }
                    } else {
                        local_8g -= 10;
                        if (local_8g < 60) {
                            if (local_8g == 50) {
                                func_005BFF63(34, 64, 1);
                            }
                        } else {
                            local_8g -= 60;
                            if (local_8g < 55) {
                                if (!local_8g) {
                                    D_00BEE214 &= 0xf8;
                                    func_005BFBD5(0x800, 55);
                                    D_00BF7578 = 0;
                                    D_00BF7579 = 0;
                                    D_00BF757A = 0;
                                }
                            } else {
                                local_8g -= 55;
                                if (local_8g < 35) {
                                } else {
                                    local_8g -= 35;
                                    if (local_8g < 40) {
                                        if (local_8g == 10) {
                                            local_20k = (S_00498A06_m20 *)(func_005BEBC0((int)func_0049A029) * 32 + (int)&D_00BECDC8[0].f00);
                                        }
                                        if (local_8g == 5) {
                                            local_20k = (S_00498A06_m20 *)(func_005BEBC0((int)func_0049A159) * 32 + (int)&D_00BECDC8[0].f00);
                                        }
                                        if (local_8g == 10) {
                                            func_005BFF63(34, 64, 2);
                                            func_0073BF7B(636, 0);
                                            func_0073BF7B(637, 0);
                                            func_0073BF7B(638, 0);
                                        }
                                    } else {
                                        local_8g -= 40;
                                        if (local_8g < 5) {
                                            if (!local_8g) {
                                                local_20k = (S_00498A06_m20 *)(func_005BEBC0((int)func_0049A71B) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_20k->f10 = 0;
                                                local_20k->f0E = 0;
                                                local_20k->f0C = 0;
                                            }
                                        } else {
                                            local_8g -= 5;
                                            if (local_8g < 15) {
                                            } else {
                                                local_8g -= 15;
                                                if (local_8g < 10) {
                                                } else {
                                                    local_8g -= 10;
                                                    if (local_8g < 15) {
                                                        if (!local_8g) {
                                                            local_20k = (S_00498A06_m20 *)(func_005BEBC0((int)func_00499DDD) * 32 + (int)&D_00BECDC8[0].f00);
                                                            func_0049901F(100, 0, 15, 30);
                                                        }
                                                        if (local_8g < 10 && !(local_8g % 2)) {
                                                            local_20k = (S_00498A06_m20 *)(func_005BEBC0((int)func_00499BA3) * 32 + (int)&D_00BECDC8[0].f00);
                                                            local_20k->f04 = rand() % 0x1770 - 0xbb8;
                                                            local_20k->f06 = rand() % 0x1388 - 0x1388;
                                                            local_20k->f08 = rand() % 0x1770 + 0x1b58;
                                                            local_20k->f0C = rand() & 0xfff;
                                                            local_20k->f0E = rand() & 0xfff;
                                                            local_20k->f10 = rand() & 0xfff;
                                                            local_20k->f16 = rand() % 128 + 256;
                                                            local_20k->f14 = local_20k->f16;
                                                            local_4i = (S_00498A06_m4 *)(func_005BEBC0((int)func_0049998A) * 32 + (int)&D_00BECDC8[0].f00);
                                                            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_20k + 4);
                                                            *(Block8 *)((char *)local_4i + 12) = *(Block8 *)((char *)local_20k + 12);
                                                            local_4i->f16 = rand() % 512 + 0x400;
                                                            local_4i->f14 = local_4i->f16;
                                                            local_4i = (S_00498A06_m4 *)(func_005BEBC0((int)func_00499793) * 32 + (int)&D_00BECDC8[0].f00);
                                                            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_20k + 4);
                                                            local_4i->f14 = 0x1000;
                                                        }
                                                        if (!local_8g) {
                                                            func_005BFF63(34, 64, 3);
                                                            func_0073BF7B(639, 1);
                                                            func_0073BF7B(640, 1);
                                                            func_0073BF7B(641, 1);
                                                        }
                                                    } else {
                                                        local_8g -= 15;
                                                        if (local_8g < 30) {
                                                            if (!local_8g) {
                                                                for (local_18g = 0; local_18g < 10; local_18g++) {
                                                                    if (D_00AA10D4 & 1 << local_18g) {
                                                                        func_005C00C8(local_18g);
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            func_005BFBD5(0, 5);
                                                            D_00BEE214 = 0;
                                                            local_10c->f00 = 0xffff;
                                                            func_0073BF7B(642, 2);
                                                            func_0073BF7B(643, 2);
                                                            func_0073BF7B(644, 2);
                                                            func_0073BF7B(645, 3);
                                                            func_0073BF7B(646, 3);
                                                            func_0073BF7B(647, 3);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        local_10c->f02++;
    }
}

/* @draft 0x0049901F ff7 func_0049901F */
void func_0049901F(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    S_0049901F_m4 *local_4i;

    local_4i = (S_0049901F_m4 *)(func_005BEBC0((int)func_0049906E) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    local_4i->f08 = arg2;
    local_4i->f0A = arg3;
}

/* @draft 0x0049906E ff7 func_0049906E */
void func_0049906E(void)
{
    int local_10i;
    S_0049906E_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_0049906E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_8e = local_Cd->f02;
        if (local_8e < local_Cd->f06) {
            local_10i = (local_8e << 12) / local_Cd->f06;
            local_4i = local_Cd->f04 * local_10i >> 12;
        } else {
            local_8e -= local_Cd->f06;
            if (local_8e < local_Cd->f08) {
                local_4i = local_Cd->f04;
            } else {
                local_8e -= local_Cd->f08;
                if (local_8e < local_Cd->f0A) {
                    local_10i = (local_8e << 12) / local_Cd->f0A;
                    local_4i = local_Cd->f04 * (0x1000 - local_10i) >> 12;
                } else {
                    local_Cd->f00 = 0xffff;
                    D_00BEE208 = 0;
                    return;
                }
            }
        }
        D_00BEE208 = local_Cd->f02 & 1 ? local_4i : -local_4i;
        local_Cd->f02++;
    }
}

/* @draft 0x00499197 ff7 func_00499197 */
void func_00499197(void)
{
    S_00499197_m18 *local_18;
    P_009E5084 *local_14g;
    int local_10e;
    int *local_Cg;
    S_00499197_m8 *local_8g;
    S_00499197_m4 *local_4i;

    local_8g = (S_00499197_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_14g = (P_009E5084 *)func_00660AC0(0);
        local_4i = (S_00499197_m4 *)((int)local_14g + 8);
        local_Cg = (int *)((int)local_4i + 16);
        func_00663133((S_00663133_8 *)D_00AA1038);
        func_006631C7((S_00660E0B_8 *)D_00AA1038);
        for (local_10e = 0; local_10e < 2; local_10e++) {
            local_18 = (S_00499197_m18 *)(func_005BEBC0((int)func_004992F8) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f00 = rand() % 0x7d0 - 1000;
            local_14g->f02 = 0xb1e0;
            local_14g->f04 = rand() % 0x7d0 - 1000;
            func_0066298C(local_14g, (P_00A21A58 *)local_4i, local_Cg);
            local_18->f04 = local_4i->f00;
            local_18->f06 = local_4i->f04;
            local_18->f08 = local_4i->f08;
            local_18->f14 = rand() % 0x1000 + 0x1000;
        }
        local_8g->f02++;
        if (local_8g->f02 >= 41) {
            local_8g->f00 = 0xffff;
        }
    }
}

/* @draft 0x004992F8 ff7 func_004992F8 */
void func_004992F8(void)
{
    S_004992F8_m8 *local_8a;
    int local_4i;

    local_8a = (S_004992F8_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00AA10F8 = (S_005D1F6B_8 *)func_00660AC0(0);
    local_4i = local_8a->f02;
    if (local_4i < 4) {
        D_00AA10F8->f0A = local_4i * 128 / 4;
        D_00AA10F8->f09 = D_00AA10F8->f0A;
        D_00AA10F8->f08 = D_00AA10F8->f09;
    } else {
        local_4i -= 4;
        if (local_4i < 4) {
            D_00AA10F8->f0A = local_4i * -128 / 4 + 128;
            D_00AA10F8->f09 = D_00AA10F8->f0A;
            D_00AA10F8->f08 = D_00AA10F8->f09;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    if (!local_8a->f00) {
        D_00AA10F8->f00 = func_00688985(0, D_00AA1138);
        D_00AA10F8->f04 = func_00688945(0, D_00AA1138);
    } else {
        D_00AA10F8->f00 = func_00688985(1, D_00AA1138);
        D_00AA10F8->f04 = func_00688945(1, D_00AA1138);
    }
    D_00AA10F8->f0B = 46;
    D_00AA10F8->f0C = 0;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, 0);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1F6B(D_00AA10F8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_8a->f02++;
    }
}

/* WHAT IT DOES: Draws two layers of a model that turn against each other while they fade in and out.
 * HOW: The frame number gives the strength over four phases of 10, 25, 50 and 60 frames. Each layer gets
 *      its height, its angle and a scale of two. During 30 frames a further value goes up and is given to
 *      the textures. Each empty if (0) is a test the compiler left out: no code of it is left, only a gap
 *      in the order the registers are used.
 * Entry: nothing. Exit: nothing; the task is ended or its frame count goes up. */
/* @implements 0x004994B0 ff7 func_004994B0 */
void func_004994B0(void)
{
    S_00663133_8 *local_1Ck;
    S_005D2B8F_C *local_18f;
    int unused_14p;
    S_004994B0_m10 *local_10c;
    P_00A97BB4 *local_Ch;
    int local_8g;
    int unused_4m;

    local_10c = (S_004994B0_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18f = (S_005D2B8F_C *)func_00660AC0(0);
    local_1Ck = (S_00663133_8 *)((int)local_18f + 30);
    local_Ch = (P_00A97BB4 *)((int)local_1Ck + 30);
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    local_8g = local_10c->f02;
    if (local_8g < 10) {
        D_007F2AE2 = 0x1000;
    } else {
        local_8g -= 10;
        if (local_8g < 25) {
            D_007F2AE2 = local_8g * -0x1000 / 25 + 0x1000;
        } else {
            local_8g -= 25;
            if (local_8g < 50) {
                D_007F2AE2 = 0;
            } else {
                local_8g -= 50;
                if (local_8g < 60) {
                    D_007F2AE2 = (local_8g << 12) / 60;
                } else {
                    local_10c->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    local_18f->f12 = 0;
    local_18f->f16 = -0x4e84;
    local_18f->f1A = 0;
    D_00AA116A = local_10c->f02 * 16;
    func_00662598((P_009E5084 *)D_00AA1168, local_18f);
    local_Ch->f08 = 0x2000;
    local_Ch->f04 = 0x2000;
    local_Ch->f00 = 0x2000;
    func_00662E50(local_18f, local_Ch);
    func_00661945((S_005D2B8F_C *)D_00AA1038, (char *)local_18f, (S_00660E0B_8 *)local_1Ck);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_1Ck, (S_00660E0B_8 *)local_1Ck);
    func_00663133(local_1Ck);
    func_006631C7((S_00660E0B_8 *)local_1Ck);
    D_007F2ADC = 160;
    D_007F2AD8 = func_00688905(2, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2AD8, D_00BD27D8 + 0x406c, 0, (S_0044246C_m50 *)D_00AA10DC);
    local_18f->f16 = -0x4e20;
    D_00AA116A = local_10c->f02 * -16;
    func_00662598((P_009E5084 *)D_00AA1168, local_18f);
    local_Ch->f08 = 0x2000;
    local_Ch->f04 = 0x2000;
    local_Ch->f00 = 0x2000;
    func_00662E50(local_18f, local_Ch);
    func_00661945((S_005D2B8F_C *)D_00AA1060, (char *)local_18f, (S_00660E0B_8 *)local_1Ck);
    func_00663133(local_1Ck);
    func_006631C7((S_00660E0B_8 *)local_1Ck);
    D_007F2ADC = 168;
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2AD8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_8g = local_10c->f02;
        if (local_8g < 35) {
        } else {
            local_8g -= 35;
            if (local_8g < 30) {
                D_00AA10E8 = local_8g + 1;
                if (D_007F2AD8) {
                    func_006735AA((int)func_004977A1, D_007F2AD8->f04);
                }
            }
        }
        local_10c->f02++;
    }
}

/* @draft 0x00499793 ff7 func_00499793 */
void func_00499793(void)
{
    S_00499793_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00499793_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = local_Cb->f02;
    if (local_8 < 4) {
        local_4i = local_8 * 0x1600 / 4 + 512;
        D_007F2AF2 = 0;
    } else {
        local_8 -= 4;
        if (local_8 < 4) {
            local_4i = 0x1800;
            D_007F2AF2 = (local_8 << 12) / 4;
        } else {
            local_Cb->f00 = 0xffff;
            return;
        }
    }
    local_4i = local_4i * local_Cb->f14 >> 12;
    func_004998AF((P_009E5084 *)((int)local_Cb + 4), local_4i, 0);
    func_00662E1F(0, 0, 0);
    D_007F2AE8 = func_00688905(27, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2AE8, D_00BD27D8 + 0x4084, 0, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_Cb->f02++;
    }
}

/* @draft 0x004998AF ff7 func_004998AF */
int func_004998AF(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00AA1158 = arg1;
    D_00AA1150 = D_00AA1158;
    D_00AA1148 = D_00AA1150;
    func_00663133((S_00663133_8 *)D_00AA1060);
    func_006631C7((S_00660E0B_8 *)D_00AA1060);
    func_0066298C(arg0, (P_00A21A58 *)&D_00AA115A, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00AA115A, (P_00A21A58 *)(int)&local_14i);
        D_00AA115A += local_14i * arg2 >> 12;
        D_00AA115E += local_10d * arg2 >> 12;
        D_00AA1162 += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00AA1148);
    func_006631C7((S_00660E0B_8 *)&D_00AA1148);
    return (int)&D_00AA1148;
}

/* @draft 0x0049998A ff7 func_0049998A */
void func_0049998A(void)
{
    S_00663133_8 *local_10i;
    S_0049998A_mC *local_Cd;
    P_00A97BB4 *local_8e;
    int local_4i;

    local_Cd = (S_0049998A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = (S_00663133_8 *)func_00660AC0(0);
    local_8e = (P_00A97BB4 *)((int)local_10i + 30);
    local_4i = local_Cd->f02;
    if (local_4i < 10) {
        D_007F2B02 = 0;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_007F2B02 = (local_4i << 12) / 5;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    local_8e->f08 = local_Cd->f14;
    local_8e->f04 = local_8e->f08;
    local_8e->f00 = local_8e->f04;
    func_00499B4B((S_00499B4B_8 *)((int)local_Cd + 12), (S_005D2B8F_C *)local_10i);
    local_10i->f12 = local_Cd->f04;
    local_10i->f16 = local_Cd->f06;
    local_10i->f1A = local_Cd->f08;
    func_00662E50((S_005D2B8F_C *)local_10i, local_8e);
    func_00661945((S_005D2B8F_C *)D_00AA1038, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    func_00662E1F(0, 0, 0);
    D_007F2AF8 = func_00688905(26, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2AF8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_Cd->f14 += local_Cd->f16;
        local_Cd->f16 = local_Cd->f16 * 0xf00 >> 12;
        local_Cd->f02++;
    }
}

/* @draft 0x00499B4B ff7 func_00499B4B */
void func_00499B4B(S_00499B4B_8 *arg0, S_005D2B8F_C *arg1)
{
    s16 local_8a[2];
    s16 local_4i;

    local_8a[0] = 0;
    local_8a[1] = arg0->f02;
    local_4i = 0;
    func_00662598((P_009E5084 *)(int)local_8a, arg1);
    func_0066206B(arg0->f00, arg1);
    func_0066228D(arg0->f04, arg1);
}

/* @draft 0x00499BA3 ff7 func_00499BA3 */
void func_00499BA3(void)
{
    int unused_10c;
    S_00499BA3_mC *local_Cd;
    int unused_8h;
    int local_4i;

    local_Cd = (S_00499BA3_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AA1134 & 1)) {
        D_00AA1134 |= 1;
        D_00AA10E0 = (P_00AA10E0 *)func_00660AC0(0);
    }
    local_4i = local_Cd->f02;
    if (local_4i < 15) {
        func_00662E1F(255, 128, 0);
        D_007F2B12 = local_4i * -0x1000 / 15 + 0x1000;
    } else {
        local_4i -= 15;
        if (local_4i < 10) {
            func_00662E1F(0, 0, 0);
            D_007F2B12 = (local_4i << 12) / 10;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_00499B4B((S_00499B4B_8 *)((int)local_Cd + 12), (S_005D2B8F_C *)((int)D_00AA10E0 + 24));
    D_00AA10E0->f2A = local_Cd->f04;
    D_00AA10E0->f2E = local_Cd->f06;
    D_00AA10E0->f32 = local_Cd->f08;
    D_00AA10E0->f10 = local_Cd->f14;
    D_00AA10E0->f0C = D_00AA10E0->f10;
    D_00AA10E0->f08 = D_00AA10E0->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00AA10E0 + 24), (P_00A97BB4 *)((int)D_00AA10E0 + 8));
    func_00661945((S_005D2B8F_C *)D_00AA1060, (char *)((int)D_00AA10E0 + 24), (S_00660E0B_8 *)((int)D_00AA10E0 + 24));
    func_00663133((S_00663133_8 *)((int)D_00AA10E0 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00AA10E0 + 24));
    D_007F2B08 = func_00688905(9, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2B08, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_Cd->f14 += local_Cd->f16;
        local_Cd->f16 = local_Cd->f16 * 0xf00 >> 12;
        local_Cd->f0E += 64;
        local_Cd->f02++;
    }
}

/* @draft 0x00499DDD ff7 func_00499DDD */
void func_00499DDD(void)
{
    S_00499DDD_m18 *local_18;
    P_009E5084 *local_14g;
    int *local_10e;
    S_00499DDD_mC *local_Cg;
    S_00499DDD_m8 *local_8g;
    int local_4i;

    local_Cg = (S_00499DDD_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_14g = (P_009E5084 *)func_00660AC0(0);
        local_8g = (S_00499DDD_m8 *)((int)local_14g + 8);
        local_10e = (int *)((int)local_8g + 16);
        func_00663133((S_00663133_8 *)D_00AA1038);
        func_006631C7((S_00660E0B_8 *)D_00AA1038);
        local_4i = (u8)(local_Cg->f02 * 512) + 512;
        while (local_4i >= 256) {
            local_4i -= 256;
            local_18 = (S_00499DDD_m18 *)(func_005BEBC0((int)func_00499F5F) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f00 = rand() % 0x1f40 - 0xfa0;
            local_14g->f02 = rand() % 0xfa0 - 0xfa0;
            local_14g->f04 = rand() % 0x2710 + 0x1388;
            func_0066298C(local_14g, (P_00A21A58 *)local_8g, local_10e);
            local_18->f04 = local_8g->f00;
            local_18->f06 = local_8g->f04;
            local_18->f08 = local_8g->f08;
            local_18->f14 = rand() % 0x3800 + 0x3000;
        }
        local_Cg->f02++;
        if (local_Cg->f02 >= 15) {
            local_Cg->f00 = 0xffff;
        }
    }
}

/* @draft 0x00499F5F ff7 func_00499F5F */
void func_00499F5F(void)
{
    S_00499F5F_m4 *local_4i;

    local_4i = (S_00499F5F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, -256);
    D_007F2B18 = func_00688985(local_4i->f02 + 10, D_00AA1138);
    D_007F2B1C = func_00688945(local_4i->f02 + 10, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_007F2B18, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 16) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0049A029 ff7 func_0049A029 */
void func_0049A029(void)
{
    S_0049A029_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_0049A029_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = local_Cb->f02;
    if (local_8 < 25) {
        local_4i = local_8 * 384 / 25;
        D_007F2B32 = 0;
    } else {
        local_8 -= 25;
        if (local_8 < 5) {
            local_4i = 384;
            D_007F2B32 = 0;
        } else {
            local_8 -= 5;
            if (local_8 < 5) {
                local_4i = local_8 * 0xe80 / 5 + 384;
                D_007F2B32 = (local_8 << 12) / 5;
            } else {
                local_Cb->f00 = 0xffff;
                return;
            }
        }
    }
    func_004998AF((P_009E5084 *)&D_007F2868, local_4i, 0);
    func_00662E1F(0, 0, 0);
    D_007F2B28 = func_00688905(5, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2B28, D_00BD27D8 + 0x4084, 0, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_Cb->f02++;
    }
}

/* @draft 0x0049A159 ff7 func_0049A159 */
void func_0049A159(void)
{
    int local_14i;
    int local_10d;
    S_0049A159_mC *local_Cf;
    int local_8f;
    S_0049A159_m4 *local_4i;

    local_4i = (S_0049A159_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8f = (local_4i->f02 * 0x400 & 0xff) + 0x400;
    while (local_8f >= 256) {
        local_Cf = (S_0049A159_mC *)(func_005BEBC0((int)func_0049A293) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cf->f0C = rand() & 0xfff;
        local_Cf->f0E = 0xfc00;
        if (0) {
            local_10d = 0x400;
        } else {
            local_10d = rand() % 0x800 - 0x400;
        }
        local_Cf->f10 = local_10d;
        if (0) {
            local_14i = 500;
        } else {
            local_14i = rand() % -500 + 1000;
        }
        local_Cf->f04 = local_14i;
        local_Cf->f06 = -local_Cf->f04 / 10;
        local_8f -= 256;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 30) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0049A293 ff7 func_0049A293 */
void func_0049A293(void)
{
    S_0049A293_mC *local_Cb;
    int local_8;
    S_0049A293_m4 *local_4i;

    local_4i = (S_0049A293_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AA10D8 & 1)) {
        D_00AA10D8 |= 1;
        D_00AA10FC = (P_00AA10FC *)func_00660AC0(0);
    }
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f06;
    }
    func_00662598((P_009E5084 *)((int)local_4i + 12), (S_005D2B8F_C *)((int)D_00AA10FC + 16));
    D_00AA10FC->f22 = D_007F2868;
    D_00AA10FC->f26 = D_007F286A;
    D_00AA10FC->f2A = D_007F286C;
    func_00661945((S_005D2B8F_C *)D_00AA1060, (char *)((int)D_00AA10FC + 16), (S_00660E0B_8 *)((int)D_00AA10FC + 16));
    func_00663133((S_00663133_8 *)((int)D_00AA10FC + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00AA10FC + 16));
    func_00666D40();
    local_Cb = (S_0049A293_mC *)D_00AA10DC;
    local_8 = (local_4i->f02 << 12) / 10;
    local_8 = func_00498927(local_8, 511);
    D_00AA10FC->f00 = local_4i->f04;
    D_00AA10FC->f02 = 0;
    D_00AA10FC->f04 = 0;
    D_00AA10FC->f08 = local_4i->f04 + ((0x1000 - local_8) * 500 >> 12);
    D_00AA10FC->f0C = 0;
    D_00AA10FC->f0A = 0;
    D_00AA10FC->f30 = func_006678B3((P_00A9D7E0 *)D_00AA10FC, (P_00A488B4 *)((int)D_00AA10FC + 8), (P_00A488B4 *)((int)D_00AA10FC + 8), (int)D_00AA10FC + 52, (int *)((int)D_00AA10FC + 56));
    if (!(D_00AA10FC->f38 & 0x60000)) {
        local_Cb->f00 = 0x4000000;
        local_Cb->f04 = 0x5200ffff;
        local_Cb->f0C = 0x2008080;
        func_00669EEE((S_00669EEE_m64 *)local_Cb);
    }
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0049A4CB ff7 func_0049A4CB */
void func_0049A4CB(void)
{
    S_00663133_8 *local_14i;
    int local_10d;
    int local_Cf;
    S_0049A4CB_m8 *local_8f;
    int unused_4m;

    local_8f = (S_0049A4CB_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i = (S_00663133_8 *)func_00660AC0(0);
    local_10d = (local_8f->f02 << 12) / 55;
    local_Cf = (D_00BD7A54 + 0x6b6c << 12) / 0x7d0;
    D_007F2B7C = local_Cf <= 0x7fff ? local_Cf : 0x7fff;
    D_00AA1172 = local_8f->f02 * 128;
    func_00662598((P_009E5084 *)D_00AA1170, (S_005D2B8F_C *)local_14i);
    func_00662E50((S_005D2B8F_C *)local_14i, (P_00A97BB4 *)D_007F2B78);
    local_14i->f12 = D_00BD7A52;
    local_14i->f16 = D_00BD7A54 + 0x7d0;
    local_14i->f1A = D_00BD7A56;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_14i, (S_00660E0B_8 *)local_14i);
    func_00663133(local_14i);
    func_006631C7((S_00660E0B_8 *)local_14i);
    func_00662E1F(0, 0, 0);
    D_007F2B42 = local_10d;
    D_007F2B38 = func_00688905(3, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2B38, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    func_00661AF5((S_005D2B8F_C *)D_00AA1060, (S_005D2B8F_C *)D_007F2B58, local_14i);
    func_00663133(local_14i);
    if (D_00AA1178) {
        D_007F2B52 = local_10d + (0 * local_Cf >> 12);
    } else {
        D_007F2B52 = local_10d + ((0x1000 - local_10d) * 256 >> 12);
    }
    D_00AA1178 ^= 1;
    D_007F2B48 = func_00688905(4, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2B48, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_8f->f02++;
        if (local_8f->f02 >= 55) {
            local_8f->f00 = 0xffff;
        }
        local_8f->f06 += local_8f->f0E;
        func_0066217C(-160, (S_005D2B8F_C *)D_007F2B58);
    }
}

/* @draft 0x0049A71B ff7 func_0049A71B */
void func_0049A71B(void)
{
    int local_1Ck;
    S_0049A71B_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_0049A71B_m8 *local_8g;
    int local_4i;

    local_8g = (S_0049A71B_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AA109C & 1)) {
        D_00AA109C |= 1;
        D_00AA10E4 = (P_009E5084 *)func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00AA1060, D_007F2BD8, (S_00660E0B_8 *)((int)D_00AA10E4 + 8));
    if (!local_8g->f02) {
        D_00AA10E4->f00 = 0x630;
        D_00AA10E4->f02 = 0;
        D_00AA10E4->f04 = 0;
        func_00662598(D_00AA10E4, (S_005D2B8F_C *)D_007F2BD8);
    }
    local_4i = local_8g->f02;
    if (local_4i < 30) {
        local_10c = (local_4i << 12) / 30;
        local_1Ck = local_10c * 0x3a98 >> 12;
        local_14d = local_1Ck;
        D_007F2BD2 = 0;
        D_007F2BC2 = D_007F2BD2;
        if (!D_00DB2454 && !(local_4i % 5)) {
            local_18f = (S_0049A71B_m18 *)(func_005BEBC0((int)func_0049AB7A) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f18 = (int)D_007F2BD8;
            local_18f->f08 = local_14d;
        }
    } else {
        local_4i -= 30;
        if (local_4i < 5) {
            local_10c = (local_4i << 12) / 5;
            local_14d = 0x3a98;
            local_1Ck = (local_10c * -0x3a98 >> 12) + 0x3a98;
            D_007F2BD2 = local_10c;
            D_007F2BC2 = D_007F2BD2;
            if (!D_00DB2454 && !local_4i) {
                local_18f = (S_0049A71B_m18 *)(func_005BEBC0((int)func_00499793) * 32 + (int)&D_00BECDC8[0].f00);
                D_00AA10E4->f00 = 0;
                D_00AA10E4->f02 = 0;
                D_00AA10E4->f04 = 0xc568;
                func_006617FF((S_005D2B8F_C *)((int)D_00AA10E4 + 8), D_00AA10E4, (P_00BADF18 *)D_00AA10E4);
                local_18f->f04 = D_00AA10E4->f00 + D_00AA10E4->f1A;
                local_18f->f06 = D_00AA10E4->f02 + D_00AA10E4->f1E;
                local_18f->f08 = D_00AA10E4->f04 + D_00AA10E4->f22;
                local_18f->f14 = 0x2000;
            }
        } else {
            local_8g->f00 = 0xffff;
            return;
        }
    }
    D_007F2C12 = -local_14d + 1000;
    func_00661945((S_005D2B8F_C *)((int)D_00AA10E4 + 8), D_007F2BF8, (S_00660E0B_8 *)((int)D_00AA10E4 + 38));
    func_00662E50((S_005D2B8F_C *)((int)D_00AA10E4 + 38), (P_00A97BB4 *)D_007F2C18);
    func_00663133((S_00663133_8 *)D_007F2BF8);
    func_006631C7((S_00660E0B_8 *)((int)D_00AA10E4 + 38));
    func_00662E1F(0, 0, 0);
    D_007F2BB8 = func_00688905(6, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2BB8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    func_00662598((P_009E5084 *)((int)local_8g + 12), (S_005D2B8F_C *)((int)D_00AA10E4 + 38));
    D_00AA10E4->f38 = 0;
    D_00AA10E4->f3C = 0;
    D_00AA10E4->f40 = -local_14d;
    func_00661945((S_005D2B8F_C *)((int)D_00AA10E4 + 8), (char *)((int)D_00AA10E4 + 38), (S_00660E0B_8 *)((int)D_00AA10E4 + 38));
    local_Ch = (local_1Ck << 12) / 0x708;
    D_007F2C30 = local_Ch < 0x7fff ? local_Ch : 0x7fff;
    func_00662E50((S_005D2B8F_C *)((int)D_00AA10E4 + 38), (P_00A97BB4 *)D_007F2C28);
    func_00663133((S_00663133_8 *)((int)D_00AA10E4 + 38));
    func_006631C7((S_00660E0B_8 *)((int)D_00AA10E4 + 38));
    D_007F2BC8 = func_00688905(7, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2BC8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_8g->f02++;
        local_8g->f10 += 128;
    }
}

/* @draft 0x0049AB7A ff7 func_0049AB7A */
void func_0049AB7A(void)
{
    int local_Cb;
    S_0049AB7A_m8 *local_8;
    int local_4i;

    local_8 = (S_0049AB7A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AA10D0 & 1)) {
        D_00AA10D0 |= 1;
        D_00AA1080 = func_00660AC0(0);
    }
    local_4i = local_8->f02;
    if (local_4i < 5) {
        D_007F2B92 = 0;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            D_007F2B92 = (local_4i << 12) / 5;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00661945((S_005D2B8F_C *)D_00AA1060, (char *)local_8->f18, (S_00660E0B_8 *)((int)D_00AA1080 + 24));
    D_007F2BB2 = -local_8->f08;
    func_00661945((S_005D2B8F_C *)((int)D_00AA1080 + 24), D_007F2B98, (S_00660E0B_8 *)((int)D_00AA1080 + 24));
    local_Cb = (local_8->f02 << 12) / 10;
    local_Cb = func_00498927(local_Cb, 0x3ff);
    D_00AA1080->f08 = local_Cb * 0x1200 >> 12;
    D_00AA1080->f04 = D_00AA1080->f08;
    D_00AA1080->f00 = D_00AA1080->f04;
    func_00662E50((S_005D2B8F_C *)((int)D_00AA1080 + 24), (P_00A97BB4 *)D_00AA1080);
    func_00663133((S_00663133_8 *)((int)D_00AA1080 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00AA1080 + 24));
    func_00662E1F(0, 0, 0);
    D_007F2B88 = func_00688905(8, D_00AA1138);
    D_00AA10DC = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007F2B88, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00AA10DC);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x0049AD5C ff7 func_0049AD5C */
void func_0049AD5C(void)
{
    int local_14i;
    S_004FAA1C_m14 *local_10d;
    S_0049AD5C_mC *local_Cf;
    S_0049AD5C_m8 *local_8f;
    int local_4i;

    local_8f = (S_0049AD5C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cf = (S_0049AD5C_mC *)D_00BD78EC;
    if (!(D_00AA1058 & 1)) {
        D_00AA1058 |= 1;
        D_00AA10F0 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        local_4i = local_8f->f02;
        if (local_4i < 84) {
        } else {
            local_4i -= 84;
            if (local_4i < 60) {
                if (!local_4i) {
                    local_10d = func_005BFA10(1);
                    func_006617FF((S_005D2B8F_C *)D_00AA1038, (P_009E5084 *)D_007F2C40, D_00AA10F0);
                    local_10d->f04 = D_00AA10F0->f00 + D_00AA104A;
                    local_10d->f06 = D_00AA10F0->f02 + D_00AA104E;
                    local_10d->f08 = D_00AA10F0->f04 + D_00AA1052;
                    local_10d->f10 = D_00AA1142 + 0x800;
                    local_Cf->f06 = 0xc00;
                }
                local_14i = (local_4i << 12) / 60;
                local_14i = func_00498927(local_14i, 640);
                D_007F2C42 = (local_14i * 0x5bcc >> 12) - 0x6b6c;
            } else {
                local_4i -= 60;
                if (local_4i < 65) {
                    local_14i = (local_4i << 12) / 65;
                    local_14i = func_00498927(local_14i, -511);
                    D_007F2C42 = (local_14i * -0xbb8 >> 12) - 0xfa0;
                } else {
                    local_4i -= 65;
                    if (local_4i < 105) {
                        if (!local_4i) {
                            D_007F2C42 = 0xe4a8;
                        }
                        if (local_4i == 104) {
                            func_005BFA10(2);
                            local_8f->f00 = 0xffff;
                        }
                    }
                }
            }
        }
        func_006617FF((S_005D2B8F_C *)D_00AA1038, (P_009E5084 *)D_007F2C40, D_00AA10F0);
        local_Cf->f166 = D_00AA10F0->f00 + D_00AA104A;
        local_Cf->f168 = D_00AA10F0->f02 + D_00AA104E;
        local_Cf->f16A = D_00AA10F0->f04 + D_00AA1052;
        local_8f->f02++;
    }
}
