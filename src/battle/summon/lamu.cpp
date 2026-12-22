#include "game.h"

/* @draft 0x00596EC0 ff7 func_00596EC0 */
void func_00596EC0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BBE378) {
        local_E4o = 18;
        local_4i = (S_00428FFC_mC *)D_008BA5B0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/LAMU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BBE378, local_18e);
        func_0073F54D(D_008B6608);
    }
}

/* @draft 0x00596F61 ff7 func_00596F61 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00596F61(int arg0, int arg1)
{
    memcpy(D_008B6A60, D_008B7F88, 0x1524);
    D_008BA718 = (P_008BA718 *)D_008B6B3C;
    D_00BBE384 = 0;
    D_00BBE382 = D_00BBE384;
    D_00BBE380 = D_00BBE382;
    D_008BA724 = 0;
    D_008BA720 = D_008BA724;
    D_008BA722 = 0xe69c;
    func_00596EC0();
    func_00596FDF(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00596FDF ff7 func_00596FDF */
void func_00596FDF(int arg0, int arg1)
{
    S_005BFE39_C *local_8a;
    int local_4i;

    local_8a = (S_005BFE39_C *)func_00660AC0(0);
    D_00BBDE7E = 0;
    D_00BBDE7A = D_00BBDE7E;
    func_005BFE39(D_00BBDEB0 = arg0, local_8a);
    if (local_8a->f04 < D_00BD2828[arg1].f16A) {
        D_00BBDE82 = local_8a->f04 + 0x1388;
        D_00BBE382 = 0x800;
    } else {
        D_00BBDE82 = local_8a->f04 - 0x1388;
        D_00BBE382 = 0;
    }
    func_00662598((P_009E5084 *)&D_00BBE380, (S_005D2B8F_C *)D_00BBDE68);
    for (local_4i = 0; local_4i < 10; local_4i++) {
        if (D_00BBDEB0 & 1 << local_4i) {
            *(Block8 *)((char *)D_00BBDEB8 + local_4i * 8) = *(Block8 *)((char *)D_00BD2828 + local_4i * 6892 + 358);
        }
    }
    func_005BEBC0((int)func_00598071);
    if (rand() & 0x100) {
        func_00597136((int)D_008BA728, (int)D_00BBDE68, arg1);
    } else {
        func_00597136((int)D_008BA7F0, (int)D_00BBDE68, arg1);
    }
    D_00BEE214 |= 8;
}

/* @draft 0x00597136 ff7 func_00597136 */
void func_00597136(int arg0, int arg1, int arg2)
{
    S_00597136_m4 *local_4i;

    local_4i = (S_00597136_m4 *)(func_005BEBC0((int)func_00597176) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x00597176 ff7 func_00597176 */
void func_00597176(void)
{
    s16 local_120o;
    int unused_11Co[64];
    S_00597176_m1C *local_1Cj;
    P_009E5084 *local_18e;
    int local_14b;
    int local_10;
    S_00597176_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_00597176_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_1Cj = (S_00597176_m1C *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_1Cj + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00BBE352 = 0;
            D_00BBDE8A = 0;
            D_00BBE35C = 0xffff;
            D_00BBDE94 = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00BBE352 || !D_00BBDE8A) {
            local_120o = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_120o & 0x40) {
                D_00BBE348 = (P_00BBE348 *)D_00BBE350;
                D_00BBE34C = (P_00BBE34C *)D_00BBDE88;
            } else {
                D_00BBE348 = (P_00BBE348 *)D_00BBDE88;
                D_00BBE34C = (P_00BBE34C *)D_00BBE350;
            }
            D_00BBE348->f00 = local_120o & ~0xc0;
            switch ((u32)D_00BBE348->f00) {
            case 0:
                D_00BBE348->f02 = func_00598037((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00BBE348->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBE348->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBE348->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00BBE348->f02 = func_00598037((int *)((int)local_Ci + 12));
                D_00BBE348->f20 = (*local_Ci->f0C - D_00BBE348->f10) / D_00BBE348->f02;
                local_Ci->f0C++;
                D_00BBE348->f22 = (*local_Ci->f0C - D_00BBE348->f12) / D_00BBE348->f02;
                local_Ci->f0C++;
                D_00BBE348->f24 = (*local_Ci->f0C - D_00BBE348->f14) / D_00BBE348->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00BBE34C->f10 - D_00BBE348->f10;
                local_18e->f02 = D_00BBE34C->f12 - D_00BBE348->f12;
                local_18e->f04 = D_00BBE34C->f14 - D_00BBE348->f14;
                D_00BBE348->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00BBE348 + 24) = *(Block8 *)((char *)D_00BBE348 + 16);
                D_00BBE348->f02 = func_00598037((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBE348->f20 = (local_18e->f00 - D_00BBE348->f10) / D_00BBE348->f02;
                D_00BBE348->f22 = (local_18e->f02 - D_00BBE348->f12) / D_00BBE348->f02;
                D_00BBE348->f24 = (local_18e->f04 - D_00BBE348->f14) / D_00BBE348->f02;
                switch (D_00BBE34C->f00) {
                case 2:
                    local_1Cj->f00 = D_00BBE34C->f10 + D_00BBE34C->f20 * D_00BBE34C->f02;
                    local_1Cj->f02 = D_00BBE34C->f12 + D_00BBE34C->f22 * D_00BBE34C->f02;
                    local_1Cj->f04 = D_00BBE34C->f14 + D_00BBE34C->f24 * D_00BBE34C->f02;
                    break;
                default:
                    local_1Cj->f00 = D_00BBE34C->f10;
                    local_1Cj->f02 = D_00BBE34C->f12;
                    local_1Cj->f04 = D_00BBE34C->f14;
                }
                local_18e->f00 -= local_1Cj->f00;
                local_18e->f02 -= local_1Cj->f02;
                local_18e->f04 -= local_1Cj->f04;
                D_00BBE348->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00BBE348->f04) / D_00BBE348->f02;
                break;
            case 4:
                D_00BBE348->f02 = func_00598037((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00BBE348->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00BBE348->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00BBE348->f14;
                local_Ci->f0C++;
                D_00BBE348->f18 = (local_18e->f00 - D_00BBE348->f20 * D_00BBE348->f02) * 2 / (D_00BBE348->f02 * D_00BBE348->f02);
                D_00BBE348->f1A = (local_18e->f02 - D_00BBE348->f22 * D_00BBE348->f02) * 2 / (D_00BBE348->f02 * D_00BBE348->f02);
                D_00BBE348->f1C = (local_18e->f04 - D_00BBE348->f24 * D_00BBE348->f02) * 2 / (D_00BBE348->f02 * D_00BBE348->f02);
                break;
            case 5:
                D_00BBE348->f02 = func_00598037((int *)((int)local_Ci + 12));
                D_00BBE348->f04 = 0;
                D_00BBE348->f08 = 0x1000 / D_00BBE348->f02;
                D_00BBE348->f18 = D_00BBE348->f10;
                D_00BBE348->f1A = D_00BBE348->f12;
                D_00BBE348->f1C = D_00BBE348->f14;
                D_00BBE348->f20 = *local_Ci->f0C - D_00BBE348->f10;
                local_Ci->f0C++;
                D_00BBE348->f22 = *local_Ci->f0C - D_00BBE348->f12;
                local_Ci->f0C++;
                D_00BBE348->f24 = *local_Ci->f0C - D_00BBE348->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00BBE348->f0C = *local_Ci->f0C++)) {
                    D_00BBE348->f0C = local_Ci->f14;
                }
                D_00BBE348->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00BBE348->f0C = 0xffff;
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00BBE348 = (P_00BBE348 *)D_00BBE350;
        D_00BBE34C = (P_00BBE34C *)D_00BBDE88;
        for (local_14b = 0; local_14b < 2; local_14b++) {
            switch ((u32)D_00BBE348->f00) {
            case 0:
                break;
            case 4:
                D_00BBE348->f20 += D_00BBE348->f18;
                D_00BBE348->f22 += D_00BBE348->f1A;
                D_00BBE348->f24 += D_00BBE348->f1C;
            case 2:
                D_00BBE348->f10 += D_00BBE348->f20;
                D_00BBE348->f12 += D_00BBE348->f22;
                D_00BBE348->f14 += D_00BBE348->f24;
                break;
            case 3:
                D_00BBE348->f18 += D_00BBE348->f20;
                D_00BBE348->f1A += D_00BBE348->f22;
                D_00BBE348->f1C += D_00BBE348->f24;
                D_00BBE348->f04 += D_00BBE348->f08;
                local_8h->f00 = D_00BBE34C->f10 - D_00BBE348->f18;
                local_8h->f04 = D_00BBE34C->f12 - D_00BBE348->f1A;
                local_8h->f08 = D_00BBE34C->f14 - D_00BBE348->f1C;
                func_00663433(local_8h, local_18e);
                D_00BBE348->f10 = D_00BBE34C->f10 - (local_18e->f00 * D_00BBE348->f04 >> 12);
                D_00BBE348->f12 = D_00BBE34C->f12 - (local_18e->f02 * D_00BBE348->f04 >> 12);
                D_00BBE348->f14 = D_00BBE34C->f14 - (local_18e->f04 * D_00BBE348->f04 >> 12);
                break;
            case 5:
                D_00BBE348->f04 += D_00BBE348->f08;
                local_4i = D_00BBE348->f04;
                local_4i = func_00661FF8(func_00661FF8(local_4i / 4) / 4);
                D_00BBE348->f10 = D_00BBE348->f18 + (D_00BBE348->f20 * local_4i >> 12);
                D_00BBE348->f12 = D_00BBE348->f1A + (D_00BBE348->f22 * local_4i >> 12);
                D_00BBE348->f14 = D_00BBE348->f1C + (D_00BBE348->f24 * local_4i >> 12);
            }
            D_00BBE348->f02--;
            D_00BBE348 = (P_00BBE348 *)D_00BBDE88;
            D_00BBE34C = (P_00BBE34C *)D_00BBE350;
        }
    } else {
        return;
    }
    if (local_Ci->f10) {
        func_00663133(local_Ci->f10);
        func_006631C7((S_00660E0B_8 *)local_Ci->f10);
        if (D_00BBE35C == -1) {
            func_0066298C((P_009E5084 *)&D_00BBE360, local_8h, (int *)(int)&local_10);
            D_00BE3808 = local_8h->f00;
            D_00BE380A = local_8h->f04;
            D_00BE380C = local_8h->f08;
        } else {
            func_0066189E((P_009E5084 *)&D_00BBE360, local_8h);
            if (D_00BBE35E != -1) {
                func_005D2D70(D_00BBE35C, D_00BBE35E, (P_00BADF18 *)local_18e);
            } else {
                local_18e->f00 = D_00BD2828[D_00BBE35C].f166;
                local_18e->f02 = D_00BD2828[D_00BBE35C].f168;
                local_18e->f04 = D_00BD2828[D_00BBE35C].f16A;
            }
            D_00BE3808 = local_8h->f00 + local_18e->f00;
            D_00BE380A = local_8h->f04 + local_18e->f02;
            D_00BE380C = local_8h->f08 + local_18e->f04;
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
        }
        if (D_00BBDE94 == -1) {
            func_0066298C((P_009E5084 *)&D_00BBDE98, local_8h, (int *)(int)&local_10);
            D_00BEC850 = local_8h->f00;
            D_00BEC852 = local_8h->f04;
            D_00BEC854 = local_8h->f08;
        } else {
            func_0066189E((P_009E5084 *)&D_00BBDE98, local_8h);
            if (D_00BBDE96 != -1) {
                func_005D2D70(D_00BBDE94, D_00BBDE96, (P_00BADF18 *)local_18e);
            } else {
                local_18e->f00 = D_00BD2828[D_00BBDE94].f166;
                local_18e->f02 = D_00BD2828[D_00BBDE94].f168;
                local_18e->f04 = D_00BD2828[D_00BBDE94].f16A;
            }
            D_00BEC850 = local_8h->f00 + local_18e->f00;
            D_00BEC852 = local_8h->f04 + local_18e->f02;
            D_00BEC854 = local_8h->f08 + local_18e->f04;
        }
    } else {
        *(int *)&D_00BE3808 = D_00BBE360;
        *(int *)&D_00BE380C = D_00BBE364;
        *(int *)&D_00BEC850 = D_00BBDE98;
        *(int *)&D_00BEC854 = D_00BBDE9C;
    }
}

/* @draft 0x00598037 ff7 func_00598037 */
s16 func_00598037(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00BBDE4E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00598071 ff7 func_00598071 */
void func_00598071(void)
{
    S_00598071_m20 *local_20k;
    int local_1Cl;
    P_009E5084 *local_18g;
    S_004FAA1C_m14 *local_14e;
    int local_10c;
    S_00598071_mC *local_Ch;
    S_00598071_m8 *local_8g;
    int local_4i;

    local_Ch = (S_00598071_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_18g = (P_009E5084 *)func_00660AC0(0);
    local_8g = (S_00598071_m8 *)((int)local_18g + 8);
    local_4i = local_Ch->f02;
    if (local_4i < 4) {
        if (!local_4i) {
            func_005BFBD5(0x800, 4);
            D_00BF7578 = 0;
            D_00BF7579 = 0;
            D_00BF757A = 0;
        }
    } else {
        local_4i -= 4;
        if (local_4i < 15) {
            if (!local_4i) {
                local_20k = (S_00598071_m20 *)(func_005BEBC0((int)func_00598907) * 32 + (int)&D_00BECDC8[0].f00);
                local_20k->f08 = 0;
                local_20k->f06 = 0;
                local_20k->f04 = 0;
                local_20k->f10 = 0;
                local_20k->f0E = 0;
                local_20k->f0C = 0;
                local_20k->f02 = 15;
                func_005BFF63(34, 64, 1);
            }
            if (!(local_4i % 4)) {
                local_20k = (S_00598071_m20 *)(func_005BEBC0((int)func_0059884C) * 32 + (int)&D_00BECDC8[0].f00);
                local_18g->f00 = D_008BA718->f00 + rand() % 100 + (-50);
                local_18g->f02 = D_008BA718->f02;
                local_18g->f04 = D_008BA718->f04 + rand() % 100 + (-50);
                func_00663133((S_00663133_8 *)D_00BBDE68);
                func_006631C7((S_00660E0B_8 *)D_00BBDE68);
                func_0066298C(local_18g, (P_00A21A58 *)local_8g, (int *)(int)&local_10c);
                local_20k->f04 = local_8g->f00;
                local_20k->f06 = local_8g->f04;
                local_20k->f08 = local_8g->f08;
            }
        } else {
            local_4i -= 15;
            if (local_4i < 5) {
            } else {
                local_4i -= 5;
                if (local_4i < 10) {
                    if (!local_4i) {
                        func_005BEBC0((int)func_00598D99);
                        func_005BFF63(34, 64, 0);
                    }
                } else {
                    local_4i -= 10;
                    if (local_4i < 10) {
                        if (!local_4i) {
                            local_20k = (S_00598071_m20 *)(func_005BEBC0((int)func_00598F74) * 32 + (int)&D_00BECDC8[0].f00);
                            local_20k->f00 = 0;
                            func_00598763(50);
                        }
                    } else {
                        local_4i -= 10;
                        if (local_4i < 45) {
                            if (!local_4i) {
                                func_00598763(30);
                            }
                        } else {
                            local_4i -= 45;
                            if (local_4i < 15) {
                                if (!local_4i) {
                                    func_00598763(10);
                                }
                                if (local_4i == 14) {
                                    func_005BFAB7(1);
                                }
                            } else {
                                local_4i -= 15;
                                if (local_4i < 50) {
                                    if (!local_4i) {
                                        func_00598763(0);
                                        func_005BFBAC(10);
                                        local_14e = func_005BFA10(1);
                                        local_14e->f04 = D_00BBDE7A;
                                        local_14e->f06 = D_008BA718->f02;
                                        local_14e->f08 = D_00BBDE82;
                                        local_14e->f10 = D_00BBE382 ^ 0x800;
                                        func_005BFF63(34, 64, 2);
                                    }
                                    if (local_4i == 10) {
                                        func_005BFF63(34, 64, 3);
                                    }
                                } else {
                                    local_4i -= 50;
                                    if (local_4i < 30) {
                                        if (!local_4i) {
                                            D_008BA718 = (P_008BA718 *)&D_008BA720;
                                        }
                                        func_0059AE08();
                                    } else {
                                        local_4i -= 30;
                                        if (local_4i < 10) {
                                            func_0059AE08();
                                            if (!local_4i) {
                                                local_20k = (S_00598071_m20 *)(func_005BEBC0((int)func_00599FEB) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_18g->f00 = D_008BA720;
                                                local_18g->f02 = D_008BA722;
                                                local_18g->f04 = D_008BA724;
                                                func_00663133((S_00663133_8 *)D_00BBDE68);
                                                func_006631C7((S_00660E0B_8 *)D_00BBDE68);
                                                func_0066298C(local_18g, (P_00A21A58 *)local_8g, (int *)(int)&local_10c);
                                                local_20k->f04 = local_8g->f00;
                                                local_20k->f06 = local_8g->f04;
                                                local_20k->f08 = local_8g->f08;
                                                local_20k = (S_00598071_m20 *)(func_005BEBC0((int)func_0059A408) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_20k->f04 = local_8g->f00;
                                                local_20k->f06 = local_8g->f04;
                                                local_20k->f08 = local_8g->f08;
                                                func_005BFF63(34, 64, 4);
                                            }
                                        } else {
                                            local_4i -= 10;
                                            if (local_4i < 15) {
                                                if (!local_4i) {
                                                    func_005BEBC0((int)func_0059A662);
                                                    func_005BEBC0((int)func_0059AC0D);
                                                }
                                            } else {
                                                local_4i -= 15;
                                                if (local_4i < 30) {
                                                    if (!local_4i) {
                                                        local_14e = func_005BFA10(2);
                                                        func_0059AECF(50);
                                                    }
                                                } else {
                                                    local_4i -= 30;
                                                    if (local_4i < 20) {
                                                        if (!local_4i) {
                                                            func_0059AECF(0);
                                                            for (local_1Cl = 0; local_1Cl < 10; local_1Cl++) {
                                                                if (D_00BBDEB0 & 1 << local_1Cl) {
                                                                    local_20k = (S_00598071_m20 *)(func_005BEBC0((int)func_0059AAC4) * 32 + (int)&D_00BECDC8[0].f00);
                                                                    func_005D2D70(local_1Cl, D_00BD2828[local_1Cl].f2B, (P_00BADF18 *)((int)local_20k + 4));
                                                                    func_005C00C8(local_1Cl);
                                                                    *(Block8 *)((char *)D_00BD2828 + local_1Cl * 6892 + 358) = *(Block8 *)((char *)D_00BBDEB8 + local_1Cl * 8);
                                                                }
                                                            }
                                                        }
                                                    } else {
                                                        func_005BFBD5(0, 4);
                                                        D_00BEE214 = 0;
                                                        local_Ch->f00 = 0xffff;
                                                        func_0073BF7B(314, 15);
                                                        func_0073BF7B(315, 15);
                                                        func_0073BF7B(316, 15);
                                                        func_0073BF7B(317, 15);
                                                        func_0073BF7B(318, 15);
                                                        func_0073BF7B(319, 15);
                                                        func_0073BF7B(320, 15);
                                                        func_0073BF7B(321, 15);
                                                        func_0073BF7B(322, 15);
                                                        func_0073BF7B(323, 15);
                                                        func_0073BF7B(324, 15);
                                                        func_0073BF7B(325, 15);
                                                        func_0073BF7B(326, 15);
                                                        func_0073BF7B(327, 15);
                                                        func_0073BF7B(328, 15);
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
    local_Ch->f02++;
}

/* @draft 0x00598763 ff7 func_00598763 */
void func_00598763(int arg0)
{
    if (arg0) {
        if (!D_00BBE388) {
            D_00BBE388 = (s16 *)(func_005BEBC0((int)func_005987B6) * 32 + (int)&D_00BECDC8[0].f00);
        }
        *D_00BBE388 = arg0;
    } else if (D_00BBE388) {
        *D_00BBE388 = 0xffff;
    }
}

/* @draft 0x005987B6 ff7 func_005987B6 */
void func_005987B6(void)
{
    S_005987B6_m4 *local_4i;

    local_4i = (S_005987B6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4i->f02 & 1) {
        D_00BE3808 += local_4i->f00;
        D_00BEC850 += local_4i->f00;
    } else {
        D_00BE3808 -= local_4i->f00;
        D_00BEC850 -= local_4i->f00;
    }
    if (!D_00DB2454) {
        local_4i->f02++;
    }
}

/* @draft 0x0059884C ff7 func_0059884C */
void func_0059884C(void)
{
    S_0059884C_m4 *local_4i;

    local_4i = (S_0059884C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BA8E8 = func_00428470(3, D_0099F688);
    local_4i->f06 = D_008BA718->f02;
    D_008BA8DC = local_4i->f02 * 32;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x4000, -128);
    D_00BEC990 = func_005D2532((S_005D2532_8 *)D_008BA8D8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00598907 ff7 func_00598907 */
void func_00598907(void)
{
    S_00663133_8 *local_8a;
    S_00598907_m4 *local_4i;

    local_4i = (S_00598907_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = (S_00663133_8 *)func_00660AC0(0);
    func_00662598((P_009E5084 *)((int)local_4i + 12), (S_005D2B8F_C *)local_8a);
    local_8a->f12 = D_008BA718->f00;
    local_8a->f16 = D_008BA718->f02;
    local_8a->f1A = D_008BA718->f04;
    func_00661945((S_005D2B8F_C *)D_00BBDE68, (char *)local_8a, (S_00660E0B_8 *)local_8a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_8a, (S_00660E0B_8 *)local_8a);
    func_005D2C8B((S_005D2C8B_8 *)local_8a);
    func_00662E50((S_005D2B8F_C *)local_8a, (P_00A97BB4 *)D_008BA900);
    func_00663133(local_8a);
    func_006631C7((S_00660E0B_8 *)local_8a);
    func_00666D40();
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(0, D_00BBE378));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(1, D_00BBE378));
    D_008BA8F8 = 3 - (local_4i->f02 & 3);
    D_00BEC990 = func_00598A7A((S_00598A7A_8 *)D_008BA8F0, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02--;
        if (!local_4i->f02) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00598A7A ff7 func_00598A7A */
S_0044246C_m50 *func_00598A7A(S_00598A7A_8 *arg0, int arg1, int arg2, int arg3)
{
    int unused_2Ch;
    S_00441CD3_m80 *local_28h;
    P_00824EA0 *local_24f;
    int local_20g;
    int local_1Ch;
    P_00A2AB88 *local_18b;
    S_00598A7A_m14 *local_14p;
    s16 local_10a;
    s16 local_Cj;
    int local_8h;
    int local_4i;

    local_18b = (P_00A2AB88 *)func_00660AC0(192);
    local_28h = func_00666D07();
    local_14p = (S_00598A7A_m14 *)(arg0->f00 + 8);
    for (local_1Ch = 0; local_1Ch < arg0->f08; local_1Ch++) {
        local_14p = (S_00598A7A_m14 *)(local_14p->f02 * 10 * 2 + (int)local_14p + 4);
    }
    local_20g = local_14p->f02;
    *(int *)&local_14p += 4;
    for (local_1Ch = 0; local_1Ch < local_20g; local_1Ch++) {
        local_Cj = local_14p->f10 & 0xff;
        local_10a = local_14p->f12 & 0xff;
        local_18b->f10 = local_14p->f04 * 8;
        local_18b->f00 = local_18b->f10;
        local_18b->f18 = (local_14p->f04 + local_Cj) * 8;
        local_18b->f08 = local_18b->f18;
        local_18b->f0A = local_14p->f06 * 8;
        local_18b->f02 = local_18b->f0A;
        local_18b->f1A = (local_14p->f06 + local_10a) * 8;
        local_18b->f12 = local_18b->f1A;
        local_18b->f1C = 0;
        local_18b->f14 = 0;
        local_18b->f0C = 0;
        local_18b->f04 = 0;
        local_24f = func_0066767F(local_18b, (S_006672BF_C *)((int)local_18b + 8), (S_006672BF_10 *)((int)local_18b + 16), (S_006672BF_14 *)((int)local_18b + 24), (int)&local_4i, (int *)(int)&local_8h);
        if (!(local_8h & 0x60000)) {
            local_28h->f00 = 0x9000000;
            local_28h->f04 = arg0->f04;
            local_28h->f0E = local_14p->f0E;
            local_28h->f16 = local_14p->f0C;
            local_8h = local_14p->f00;
            if (local_8h & 0x200) {
                local_Cj = local_14p->f10 >> 8 & 0xff;
                local_10a = local_14p->f12 >> 8 & 0xff;
            }
            if (local_8h & 1) {
                local_28h->f1C = local_14p->f08 + local_Cj + (-1);
                local_28h->f0C = local_28h->f1C;
                local_28h->f24 = local_14p->f08;
                local_28h->f14 = local_28h->f24;
            } else {
                local_28h->f1C = local_14p->f08;
                local_28h->f0C = local_28h->f1C;
                local_28h->f24 = local_14p->f08 + local_Cj;
                local_28h->f14 = local_28h->f24;
            }
            if (local_8h & 2) {
                local_28h->f15 = local_14p->f0A + local_10a + (-1);
                local_28h->f0D = local_28h->f15;
                local_28h->f25 = local_14p->f0A;
                local_28h->f1D = local_28h->f25;
            } else {
                local_28h->f15 = local_14p->f0A;
                local_28h->f0D = local_28h->f15;
                local_28h->f25 = local_14p->f0A + local_10a;
                local_28h->f1D = local_28h->f25;
            }
            func_00669EEE((S_00669EEE_m64 *)local_28h);
        }
        local_14p++;
    }
    return (S_0044246C_m50 *)local_28h;
}

/* @draft 0x00598D99 ff7 func_00598D99 */
void func_00598D99(void)
{
    S_00598D99_m14 *local_14i;
    P_009E5084 *local_10d;
    int local_Cf;
    S_00598D99_m8 *local_8f;
    S_00598D99_m4 *local_4i;

    local_8f = (S_00598D99_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10d = (P_009E5084 *)func_00660AC0(0);
    local_4i = (S_00598D99_m4 *)((int)local_10d + 8);
    if (D_00DB2454) {
    } else {
        if (!(local_8f->f02 % 1)) {
            local_14i = (S_00598D99_m14 *)(func_005BEBC0((int)func_00598907) * 32 + (int)&D_00BECDC8[0].f00);
            local_14i->f08 = 0;
            local_14i->f06 = 0;
            local_14i->f04 = 0;
            local_14i->f0C = (rand() & 0x3ff) - 512;
            local_14i->f0E = 0;
            local_14i->f10 = (rand() & 0x3ff) - 512;
            local_14i->f02 = 3;
        }
        if (!(local_8f->f02 % 4)) {
            local_14i = (S_00598D99_m14 *)(func_005BEBC0((int)func_0059884C) * 32 + (int)&D_00BECDC8[0].f00);
            local_10d->f00 = D_008BA718->f00 + rand() % 100 + (-50);
            local_10d->f02 = D_008BA718->f02;
            local_10d->f04 = D_008BA718->f04 + rand() % 100 + (-50);
            func_00663133((S_00663133_8 *)D_00BBDE68);
            func_006631C7((S_00660E0B_8 *)D_00BBDE68);
            func_0066298C(local_10d, (P_00A21A58 *)local_4i, (int *)(int)&local_Cf);
            local_14i->f04 = local_4i->f00;
            local_14i->f06 = local_4i->f04;
            local_14i->f08 = local_4i->f08;
        }
        local_8f->f02++;
        if (local_8f->f02 >= 157) {
            local_8f->f00 = 0xffff;
        }
    }
}

/* @draft 0x00598F74 ff7 func_00598F74 */
void func_00598F74(void)
{
    int unused_2Ch;
    S_00598F74_m28 *local_28h;
    P_00A21A58 *local_24f;
    P_009E5084 *local_20g;
    S_00598F74_m1C *local_1Ch;
    int local_18b;
    int local_14p;
    S_00598F74_m10 *local_10a;
    S_00598F74_mC *local_Cj;
    int unused_8k;
    int local_4i;

    local_10a = (S_00598F74_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_24f = func_00660AC0(0);
    local_20g = (P_009E5084 *)((int)local_24f + 30);
    local_Cj = (S_00598F74_mC *)((int)local_20g + 8);
    func_00661945((S_005D2B8F_C *)D_00BBDE68, D_008BA940, (S_00660E0B_8 *)local_24f);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_24f, (S_00660E0B_8 *)local_24f);
    func_00663133((S_00663133_8 *)local_24f);
    func_006631C7((S_00660E0B_8 *)local_24f);
    func_00666D40();
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(14, D_00BBE378));
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(15, D_00BBE378));
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(16, D_00BBE378));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(17, D_00BBE378));
    D_00BEC990 = func_005993A1((S_005993A1_8 *)D_008BA930, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        while (!local_10a->f02) {
            if (local_10a->f00 == 8) {
                local_10a->f00 = 0xffff;
                return;
            }
            local_10a->f02 = D_008BA970[local_10a->f00];
            if (local_10a->f02 && !(local_10a->f00 & 1)) {
                func_00599EEA((S_00599EEA_8 *)D_008B6A64, (S_00599EEA_C *)D_008BA960[local_10a->f00 >> 1], (S_00599EEA_10 *)D_00BBDF08, D_008BA970[local_10a->f00]);
            }
            local_10a->f00++;
        }
        if ((local_10a->f00 & 1) == 1) {
            func_00599F78((S_00599F78_8 *)D_008B6A64, (S_00599F78_C *)D_00BBDF08);
        }
        local_10a->f02--;
        if (local_10a->f00 < 8) {
            for (local_18b = 0; local_18b < 3; local_18b++) {
                local_1Ch = (S_00598F74_m1C *)((int)D_008B6A64 + rand() % 136 * 8);
                local_28h = (S_00598F74_m28 *)(func_005BEBC0((int)func_00599BAD) * 32 + (int)&D_00BECDC8[0].f00);
                local_28h->f04 = local_1Ch->f00;
                local_28h->f06 = local_1Ch->f02;
                local_28h->f08 = local_1Ch->f04;
                local_4i = rand() % 256;
                local_28h->f0C = local_1Ch->f00 * local_4i >> 12;
                local_28h->f0E = -(rand() % 100 + 200);
                local_28h->f10 = local_1Ch->f04 * local_4i >> 12;
                local_28h->f18 = (rand() & 0xf) - 8;
                local_28h->f19 = (rand() & 0xf) - 8;
                local_28h->f1A = (rand() & 0xf) - 8;
                local_28h->f1C = rand() % 0x1000 + 0x1000;
            }
            func_00663133((S_00663133_8 *)D_00BBDE68);
            func_006631C7((S_00660E0B_8 *)D_00BBDE68);
            for (local_18b = 0; local_18b < 3; local_18b++) {
                local_28h = (S_00598F74_m28 *)(func_005BEBC0((int)func_00599E13) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i = rand() & 0xfff;
                local_20g->f00 = func_00661FF8(local_4i) * 0x9c4 >> 12;
                local_20g->f02 = 0;
                local_20g->f04 = func_00661FBD(local_4i) * 0x9c4 >> 12;
                func_0066298C(local_20g, (P_00A21A58 *)local_Cj, (int *)(int)&local_14p);
                local_28h->f04 = local_Cj->f00;
                local_28h->f06 = local_Cj->f04;
                local_28h->f08 = local_Cj->f08;
                local_28h->f1C = rand() % 0x3000 + 0x1000;
            }
        }
    }
}

/* @draft 0x005993A1 ff7 func_005993A1 */
S_0044246C_m50 *func_005993A1(S_005993A1_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_005993A1_m48 *local_48j;
    int unused_44c;
    S_005993A1_m40 *local_40i;
    int local_3Ci;
    S_005993A1_m38 *local_38f;
    S_005993A1_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_005993A1_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_005993A1_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_005993A1_m40 *)func_00666D07();
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 2;
    local_10o = local_38f->f00 & 0x19f | arg0->f0C;
    *(int *)&local_38f += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + *(s16 *)((char *)local_38f + 16));
        local_Ck = (P_00A488B4 *)(local_14n + *(s16 *)((char *)local_38f + 18));
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f14);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch > 0) {
                local_40i->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_4Cl);
                local_40i->f0C = local_38f->f08;
                local_40i->f14 = local_38f->f0C;
                local_40i->f1C = *(s16 *)((char *)local_38f + 14);
                local_40i->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24c[0] = local_38f->f06 & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_40i + 4));
                        *(u8 *)((char *)local_40i + 7) = 36;
                    } else {
                        local_40i->f04 = local_24c[0];
                    }
                } else {
                    local_40i->f04 = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_40i + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40i);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_48j = (S_005993A1_m48 *)local_40i;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_48j->f00 = 0x9000000;
                local_48j->f0C = local_38f->f08;
                local_48j->f14 = local_38f->f0C;
                local_48j->f1C = *(s16 *)((char *)local_38f + 14);
                local_48j->f24 = local_38f->f10;
                local_48j->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24c[0] = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_48j + 4));
                        *(u8 *)((char *)local_48j + 7) = 44;
                    } else {
                        local_48j->f04 = local_24c[0];
                    }
                } else {
                    local_24c[0] = arg0->f0A & 0xff;
                    local_48j->f04 = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_48j + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_48j);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28b = (S_005993A1_m28 *)local_48j;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                local_28b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_4Cl);
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_28b + 4), (P_00A76A28 *)((int)local_28b + 12), (P_00A76A28 *)((int)local_28b + 20));
                } else {
                    local_28b->f04 = local_38f->f08;
                    local_28b->f0C = local_38f->f0C;
                    local_28b->f14 = local_38f->f10;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_28b + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_28b);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_34 = (S_005993A1_m34 *)local_28b;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f1C);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_34->f00 = 0x8000000;
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_34 + 4), (P_00A76A28 *)((int)local_34 + 12), (P_00A76A28 *)((int)local_34 + 20));
                    func_0066BCF7((S_0066BCF7_8 *)((int)local_38f + 20), arg0->f0A, (P_00A76A28 *)((int)local_34 + 28));
                } else {
                    local_34->f04 = local_38f->f08;
                    local_34->f0C = local_38f->f0C;
                    local_34->f14 = local_38f->f10;
                    local_34->f1C = *(int *)((char *)local_38f + 20);
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_34 + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_34);
            }
        }
        *(int *)&local_38f += 24;
    }
    return (S_0044246C_m50 *)local_34;
}

/* @draft 0x00599BAD ff7 func_00599BAD */
void func_00599BAD(void)
{
    S_00663133_8 *local_14i;
    P_009E5084 *local_10d;
    S_00599BAD_mC *local_Cf;
    P_00A97BB4 *local_8f;
    int local_4i;

    local_Cf = (S_00599BAD_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i = (S_00663133_8 *)func_00660AC0(0);
    local_10d = (P_009E5084 *)((int)local_14i + 30);
    local_8f = (P_00A97BB4 *)((int)local_10d + 8);
    local_4i = local_Cf->f02;
    if (local_4i < 8) {
        D_008BA914 = 128;
        D_008BA91A = 0;
        D_008BA910 = func_00688905(2, D_00BBE378);
    } else {
        local_4i -= 8;
        if (local_4i < 4) {
            D_008BA914 = 136;
            D_008BA91A = (local_4i << 12) / 4;
            D_008BA910 = func_00688905(3, D_00BBE378);
        } else {
            local_Cf->f00 = 0xffff;
            return;
        }
    }
    local_10d->f00 = local_Cf->f14 * 16;
    local_10d->f02 = local_Cf->f15 * 16;
    local_10d->f04 = local_Cf->f16 * 16;
    func_00662598(local_10d, (S_005D2B8F_C *)local_14i);
    local_8f->f08 = local_Cf->f1C;
    local_8f->f04 = local_8f->f08;
    local_8f->f00 = local_8f->f04;
    func_00662E50((S_005D2B8F_C *)local_14i, local_8f);
    local_14i->f12 = local_Cf->f04;
    local_14i->f16 = local_Cf->f06;
    local_14i->f1A = local_Cf->f08;
    func_00661945((S_005D2B8F_C *)D_00BBDE68, (char *)local_14i, (S_00660E0B_8 *)local_14i);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_14i, (S_00660E0B_8 *)local_14i);
    func_00663133(local_14i);
    func_006631C7((S_00660E0B_8 *)local_14i);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008BA910, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cf->f02++;
        local_Cf->f04 += local_Cf->f0C;
        local_Cf->f06 += local_Cf->f0E;
        local_Cf->f08 += local_Cf->f10;
        local_Cf->f14 += local_Cf->f18;
        local_Cf->f15 += local_Cf->f19;
        local_Cf->f16 += local_Cf->f1A;
    }
}

/* @draft 0x00599E13 ff7 func_00599E13 */
void func_00599E13(void)
{
    S_00599E13_m4 *local_4i;

    local_4i = (S_00599E13_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BA920 = func_00688985(5, D_00BBE378);
    D_008BA924 = func_00688945(5, D_00BBE378);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f1C, -1000);
    D_008BA92C = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008BA920, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_008BA920) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008BA920->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00599EEA ff7 func_00599EEA */
void func_00599EEA(S_00599EEA_8 *arg0, S_00599EEA_C *arg1, S_00599EEA_10 *arg2, int arg3)
{
    int local_4i;

    for (local_4i = 0; local_4i < 136; local_4i++) {
        arg2->f00 = (arg1->f00 - arg0->f00) / arg3;
        arg2->f02 = (arg1->f02 - arg0->f02) / arg3;
        arg2->f04 = (arg1->f04 - arg0->f04) / arg3;
        arg0++;
        arg1++;
        arg2++;
    }
}

/* @draft 0x00599F78 ff7 func_00599F78 */
void func_00599F78(S_00599F78_8 *arg0, S_00599F78_C *arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < 136; local_4i++) {
        arg0->f00 += arg1->f00;
        arg0->f02 += arg1->f02;
        arg0->f04 += arg1->f04;
        arg0++;
        arg1++;
    }
}

/* @draft 0x00599FEB ff7 func_00599FEB */
void func_00599FEB(void)
{
    S_00599FEB_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00599FEB_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = local_Cb->f02;
    if (local_8 < 5) {
        local_4i = local_8 * 0x800 / 5;
    } else {
        local_Cb->f00 = 0xffff;
        return;
    }
    func_005D2AB4((P_009E5084 *)((int)local_Cb + 4), local_4i, 0);
    func_00666D40();
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(11, D_00BBE378));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(12, D_00BBE378));
    D_008BA988 = local_Cb->f02 % D_008B67AC;
    D_00BEC990 = func_0059A0E9((S_0059A0E9_8 *)D_008BA980, D_00BD27D8 + 0x4084, 0, (int)D_00BEC990);
    if (!D_00DB2454) {
        local_Cb->f02++;
    }
}

/* @draft 0x0059A0E9 ff7 func_0059A0E9 */
S_0044246C_m50 *func_0059A0E9(S_0059A0E9_8 *arg0, int arg1, int arg2, int arg3)
{
    int unused_2Ch;
    S_00441CD3_m80 *local_28h;
    P_00824EA0 *local_24f;
    int local_20g;
    int local_1Ch;
    P_00A2AB88 *local_18b;
    S_0059A0E9_m14 *local_14p;
    s16 local_10a;
    s16 local_Cj;
    int local_8h;
    int local_4i;

    local_18b = (P_00A2AB88 *)func_00660AC0(192);
    local_28h = func_00666D07();
    local_14p = (S_0059A0E9_m14 *)(arg0->f00 + 8);
    for (local_1Ch = 0; local_1Ch < arg0->f08; local_1Ch++) {
        local_14p = (S_0059A0E9_m14 *)(local_14p->f02 * 10 * 2 + (int)local_14p + 4);
    }
    local_20g = local_14p->f02;
    *(int *)&local_14p += 4;
    for (local_1Ch = 0; local_1Ch < local_20g; local_1Ch++) {
        local_Cj = local_14p->f10 & 0xff;
        local_10a = local_14p->f12 & 0xff;
        local_18b->f10 = local_14p->f04 * 32;
        local_18b->f00 = local_18b->f10;
        local_18b->f18 = (local_14p->f04 + local_Cj) * 32;
        local_18b->f08 = local_18b->f18;
        local_18b->f0A = local_14p->f06 * 32;
        local_18b->f02 = local_18b->f0A;
        local_18b->f1A = (local_14p->f06 + local_10a) * 32;
        local_18b->f12 = local_18b->f1A;
        local_18b->f1C = 0;
        local_18b->f14 = 0;
        local_18b->f0C = 0;
        local_18b->f04 = 0;
        local_24f = func_0066767F(local_18b, (S_006672BF_C *)((int)local_18b + 8), (S_006672BF_10 *)((int)local_18b + 16), (S_006672BF_14 *)((int)local_18b + 24), (int)&local_4i, (int *)(int)&local_8h);
        if (!(local_8h & 0x60000)) {
            local_28h->f00 = 0x9000000;
            local_28h->f04 = arg0->f04;
            local_28h->f0E = local_14p->f0E;
            local_28h->f16 = local_14p->f0C;
            local_8h = local_14p->f00;
            if (local_8h & 0x200) {
                local_Cj = local_14p->f10 >> 8 & 0xff;
                local_10a = local_14p->f12 >> 8 & 0xff;
            }
            if (local_8h & 1) {
                local_28h->f1C = local_14p->f08 + local_Cj + (-1);
                local_28h->f0C = local_28h->f1C;
                local_28h->f24 = local_14p->f08;
                local_28h->f14 = local_28h->f24;
            } else {
                local_28h->f1C = local_14p->f08;
                local_28h->f0C = local_28h->f1C;
                local_28h->f24 = local_14p->f08 + local_Cj;
                local_28h->f14 = local_28h->f24;
            }
            if (local_8h & 2) {
                local_28h->f15 = local_14p->f0A + local_10a + (-1);
                local_28h->f0D = local_28h->f15;
                local_28h->f25 = local_14p->f0A;
                local_28h->f1D = local_28h->f25;
            } else {
                local_28h->f15 = local_14p->f0A;
                local_28h->f0D = local_28h->f15;
                local_28h->f25 = local_14p->f0A + local_10a;
                local_28h->f1D = local_28h->f25;
            }
            func_00669EEE((S_00669EEE_m64 *)local_28h);
        }
        local_14p++;
    }
    return (S_0044246C_m50 *)local_28h;
}

/* @draft 0x0059A408 ff7 func_0059A408 */
void func_0059A408(void)
{
    int local_10i;
    S_0059A408_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_0059A408_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8e = local_Cd->f02;
    if (local_8e < 10) {
        local_4i = local_8e * 0x800 / 5;
        local_10i = 0x3200ffff;
    } else {
        local_8e -= 10;
        if (local_8e < 5) {
            local_10i = local_8e * -255 / 5 + 255;
            local_10i = local_10i * 256 | 0x32000000 | local_10i;
            local_4i = 0x2000;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_Cd + 4), local_4i, 0);
    func_00666D40();
    func_0059A4E0(local_10i);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x0059A4E0 ff7 func_0059A4E0 */
void func_0059A4E0(int arg0)
{
    int local_24k;
    int local_20i;
    P_009E5084 *local_1Cj;
    S_0059A4E0_m18 *local_18e;
    int local_14b;
    int local_10;
    int *local_Ci;
    int *local_8h;
    int local_4i;

    local_1Cj = (P_009E5084 *)func_00660AC0(0);
    local_8h = (int *)((int)local_1Cj + 8);
    local_Ci = (int *)((int)local_8h + 4);
    local_10 = 0;
    local_1Cj->f00 = 0;
    local_1Cj->f02 = 0;
    local_1Cj->f04 = 0;
    local_24k = func_00662D3E(local_1Cj, (S_004A9F41_10 *)local_8h, (P_00A21A58 *)(int)&local_4i, (int *)(int)&local_14b) >> 2;
    local_1Cj->f02 = 0x640;
    func_00662D3E(local_1Cj, (S_004A9F41_10 *)local_Ci, (P_00A21A58 *)(int)&local_4i, (int *)(int)&local_14b);
    local_18e = (S_0059A4E0_m18 *)func_00666D07();
    for (local_20i = 0; local_20i < 16; local_20i++) {
        local_10 += 256;
        local_18e->f00 = 0x6000000;
        local_18e->f04 = arg0;
        local_18e->f14 = 0;
        local_18e->f0C = 0;
        local_18e->f08 = *local_8h;
        local_18e->f10 = *local_Ci;
        local_1Cj->f00 = func_00661FF8(local_10) * 0x640 >> 12;
        local_1Cj->f02 = func_00661FBD(local_10) * 0x640 >> 12;
        func_00662D3E(local_1Cj, (S_004A9F41_10 *)local_Ci, (P_00A21A58 *)(int)&local_4i, (int *)(int)&local_14b);
        local_18e->f18 = *local_Ci;
        func_006669F7(func_00660AE7(), func_00660AF4());
        func_00669EEE((S_00669EEE_m64 *)local_18e);
    }
    D_00BEC990 = (S_0044246C_m50 *)local_18e;
}

/* @draft 0x0059A662 ff7 func_0059A662 */
void func_0059A662(void)
{
    S_0059A662_mC *local_Cb;
    int local_8;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_8 = 0; local_8 < 8; local_8++) {
            local_Cb = (S_0059A662_mC *)(func_005BEBC0((int)func_0059A740) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f08 = 0;
            local_Cb->f06 = 0;
            local_Cb->f04 = 0;
            local_Cb->f0C = rand() % 432 - 0x600;
            local_Cb->f0E = (local_8 << 12) / 8 + rand() % 256;
            local_Cb->f10 = 0;
        }
        *local_4i = 0xffff;
    }
}

/* @draft 0x0059A740 ff7 func_0059A740 */
void func_0059A740(void)
{
    S_00663133_8 *local_18;
    P_009E5084 *local_14g;
    int local_10e;
    S_0059A740_mC *local_Cg;
    P_00A97BB4 *local_8g;
    int local_4i;

    local_Cg = (S_0059A740_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BA9B0 = func_00428470(3, D_0099F688);
    local_18 = (S_00663133_8 *)func_00660AC0(0);
    local_8g = (P_00A97BB4 *)((int)local_18 + 30);
    local_14g = (P_009E5084 *)((int)local_8g + 16);
    local_4i = local_Cg->f02;
    if (local_4i < 2) {
        local_8g->f08 = local_4i * 0x7000 / 2;
        local_8g->f04 = local_8g->f08;
        local_8g->f00 = local_8g->f04;
        D_008BA996 = 128;
        D_008BA995 = D_008BA996;
        D_008BA994 = D_008BA995;
    } else {
        local_4i -= 2;
        if (local_4i < 38) {
            local_8g->f08 = 0x7000;
            local_8g->f04 = 0x7000;
            local_8g->f00 = 0x7000;
            D_008BA996 = 128;
            D_008BA995 = D_008BA996;
            D_008BA994 = D_008BA995;
        } else {
            local_4i -= 38;
            if (local_4i < 5) {
                local_8g->f08 = 0x7000;
                local_8g->f04 = 0x7000;
                local_8g->f00 = 0x7000;
                D_008BA996 = local_4i * -128 / 5 + 128;
                D_008BA995 = D_008BA996;
                D_008BA994 = D_008BA995;
            } else {
                local_Cg->f00 = 0xffff;
                return;
            }
        }
    }
    func_00662598((P_009E5084 *)((int)local_Cg + 12), (S_005D2B8F_C *)local_18);
    local_18->f12 = D_008BA718->f00;
    local_18->f16 = D_008BA718->f02;
    local_18->f1A = D_008BA718->f04;
    func_00661945((S_005D2B8F_C *)D_00BBDE68, (char *)local_18, (S_00660E0B_8 *)local_18);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_18, (S_00660E0B_8 *)local_18);
    func_005D2C8B((S_005D2C8B_8 *)local_18);
    func_00662E50((S_005D2B8F_C *)local_18, local_8g);
    func_00663133(local_18);
    func_006631C7((S_00660E0B_8 *)local_18);
    func_00666D40();
    D_008BA998 = local_Cg->f02 & 7;
    if (D_008BA998 < 4) {
        D_008BA990 = (int)D_008B66D8;
        func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(6, D_00BBE378));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(7, D_00BBE378));
    } else {
        D_008BA990 = (int)D_008B6740;
        D_008BA998 -= 4;
        func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(8, D_00BBE378));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(9, D_00BBE378));
    }
    D_00BEC990 = func_00598A7A((S_00598A7A_8 *)&D_008BA990, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    local_14g->f00 = 0;
    local_14g->f02 = 0xf840;
    local_14g->f04 = 0;
    func_0066298C(local_14g, (P_00A21A58 *)D_008BA9CA, (int *)(int)&local_10e);
    func_00663133((S_00663133_8 *)D_008BA9B8);
    func_006631C7((S_00660E0B_8 *)D_008BA9B8);
    D_00BEC990 = func_005D2532((S_005D2532_8 *)D_008BA9A0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cg->f0E += 80;
        local_Cg->f02++;
    }
}

/* @draft 0x0059AAC4 ff7 func_0059AAC4 */
void func_0059AAC4(void)
{
    S_0059AAC4_m8 *local_8a;
    int local_4i;

    local_8a = (S_0059AAC4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BA9D8 = func_00688985(10, D_00BBE378);
    D_008BA9DC = func_00688945(10, D_00BBE378);
    local_4i = local_8a->f02;
    if (local_4i < 0) {
        D_008BA9E2 = 128;
        D_008BA9E1 = D_008BA9E2;
        D_008BA9E0 = D_008BA9E1;
    } else {
        local_4i = local_4i;
        if (local_4i < 20) {
            D_008BA9E2 = local_4i * -128 / 20 + 128;
            D_008BA9E1 = D_008BA9E2;
            D_008BA9E0 = D_008BA9E1;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), 0x4000, -500);
    if (D_008BA9D8) {
        D_008BA9E4 = local_8a->f02 % D_008BA9D8->f00->f04;
    } else {
        D_008BA9E4 = 0;
    }
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008BA9D8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8a->f02++;
    }
}

/* @draft 0x0059AC0D ff7 func_0059AC0D */
void func_0059AC0D(void)
{
    S_0059AC0D_mC *local_Cb;
    int local_8;
    S_0059AC0D_m4 *local_4i;

    local_4i = (S_0059AC0D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_8 = 0; local_8 < 2; local_8++) {
            local_Cb = (S_0059AC0D_mC *)(func_005BEBC0((int)func_0059ACEF) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = rand() % 0xa00 - 0x500;
            local_Cb->f06 = rand() % 0x780 - 960;
            local_Cb->f08 = 0x1000;
            local_Cb->f1C = rand() % 0xc00 + 0x400;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 45) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0059ACEF ff7 func_0059ACEF */
void func_0059ACEF(void)
{
    S_0059ACEF_m4 *local_4i;

    local_4i = (S_0059ACEF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BA9E8 = func_00688985(13, D_00BBE378);
    D_008BA9EC = func_00688945(13, D_00BBE378);
    D_008BAA00 = local_4i->f1C;
    D_008BA9F8 = D_008BAA00;
    D_008BAA0A = local_4i->f04;
    D_008BAA0E = local_4i->f06;
    D_008BAA12 = local_4i->f08;
    func_00663133((S_00663133_8 *)&D_008BA9F8);
    func_006631C7((S_00660E0B_8 *)&D_008BA9F8);
    D_008BA9F4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008BA9E8, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (D_008BA9E8 && local_4i->f02 >= D_008BA9E8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0059AE08 ff7 func_0059AE08 */
void func_0059AE08(void)
{
    int local_34h[8];
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int unused_4m;

    func_00429328(3, 45, (S_00663133_8 *)D_00BD8384);
    func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)D_00BD8384, (S_00663133_8 *)(int)local_34h);
    func_00663133((S_00663133_8 *)(int)local_34h);
    func_006631C7((S_00660E0B_8 *)(int)local_34h);
    func_0066298C((P_009E5084 *)D_008BAA18, (P_00A21A58 *)(int)&local_10e, (int *)(int)&local_14g);
    local_10e -= D_00BBDE7A;
    local_Cg -= D_00BBDE7E;
    local_8g -= D_00BBDE82;
    func_00663251((int)D_00BBDE68, (S_00663133_8 *)(int)local_34h);
    func_00661763((S_005D2B8F_C *)(int)local_34h, (P_00A21A58 *)(int)&local_10e, (S_00661763_10 *)(int)&local_10e);
    D_008BA720 = local_10e;
    D_008BA722 = local_Cg;
    D_008BA724 = local_8g;
}

/* @draft 0x0059AECF ff7 func_0059AECF */
void func_0059AECF(int arg0)
{
    if (arg0) {
        if (!D_00BBE38C) {
            D_00BBE38C = (s16 *)(func_005BEBC0((int)func_0059AF2C) * 32 + (int)&D_00BECDC8[0].f00);
        }
        *D_00BBE38C = arg0;
    } else if (D_00BBE38C) {
        *D_00BBE38C = 0xffff;
        D_00BBE38C = 0;
    }
}

/* @draft 0x0059AF2C ff7 func_0059AF2C */
void func_0059AF2C(void)
{
    int local_8a;
    S_0059AF2C_m4 *local_4i;

    local_4i = (S_0059AF2C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    for (local_8a = 0; local_8a < 10; local_8a++) {
        if (D_00BBDEB0 & 1 << local_8a) {
            if (local_4i->f02 & 1) {
                D_00BD2828[local_8a].f166 += local_4i->f00;
            } else {
                D_00BD2828[local_8a].f166 -= local_4i->f00;
            }
        }
    }
    if (!D_00DB2454) {
        local_4i->f02++;
    }
}
