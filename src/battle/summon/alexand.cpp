#include "game.h"

/* @draft 0x00501360 ff7 func_00501360 */
void func_00501360(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B40F24) {
        local_E4o = 15;
        local_4i = (S_00428FFC_mC *)D_0088D8F0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/ALEXAND", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B40F24, local_18e);
        func_0073F54D(D_00871750);
    }
}

/* @draft 0x00501401 ff7 func_00501401 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00501401(int arg0, int arg1)
{
    int unused_8l[2];

    memcpy(D_00871768, D_00876B00, 0x5394);
    D_00B3F26A = 0;
    D_00B3F266 = D_00B3F26A;
    D_00B3F262 = D_00B3F266;
    D_00B40F2C = 0;
    D_00B40F2A = D_00B40F2C;
    D_00B40F28 = D_00B40F2A;
    D_00B3F240 = 0;
    func_00501360();
    func_00501484(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00501484 ff7 func_00501484 */
void func_00501484(int arg0, int arg1)
{
    int local_8a;
    s16 local_4i;

    func_005BFE39(D_00B3F228 = arg0, (S_005BFE39_C *)(int)&local_8a);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00B40F2A = 0x800;
        D_00B3F26A = local_4i + 0x1388;
    } else {
        D_00B3F26A = local_4i - 0x1388;
    }
    func_00662598((P_009E5084 *)&D_00B40F28, (S_005D2B8F_C *)&D_00B3F250);
    func_005024F0();
    func_005BEBC0((int)func_00502523);
    if (rand() & 0x100) {
        func_00501567((int)D_0088DA30, (int)&D_00B3F250, arg1);
    } else {
        func_00501567((int)D_0088DB50, (int)&D_00B3F250, arg1);
    }
    func_005BEBC0((int)func_005025CE);
    D_00BEE214 |= 8;
}

/* @draft 0x00501567 ff7 func_00501567 */
void func_00501567(int arg0, int arg1, int arg2)
{
    S_00501567_m4 *local_4i;

    local_4i = (S_00501567_m4 *)(func_005BEBC0((int)func_005015A7) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x005015A7 ff7 func_005015A7 */
void func_005015A7(void)
{
    s16 local_120o;
    int unused_11Co[64];
    S_005015A7_m1C *local_1Cj;
    P_009E5084 *local_18e;
    int local_14b;
    int local_10;
    S_005015A7_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_005015A7_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_1Cj = (S_005015A7_m1C *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_1Cj + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00B40EEA = 0;
            D_00B3F1FA = 0;
            D_00B40EF4 = 0xffff;
            D_00B3F204 = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00B40EEA || !D_00B3F1FA) {
            local_120o = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_120o & 0x40) {
                D_00B3F270 = (P_00B3F270 *)&D_00B40EE8;
                D_00B3F278 = (P_00B3F278 *)&D_00B3F1F8;
            } else {
                D_00B3F270 = (P_00B3F270 *)&D_00B3F1F8;
                D_00B3F278 = (P_00B3F278 *)&D_00B40EE8;
            }
            D_00B3F270->f00 = local_120o & ~0xc0;
            switch ((u32)D_00B3F270->f00) {
            case 0:
                D_00B3F270->f02 = func_005024B6((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00B3F270->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B3F270->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B3F270->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00B3F270->f02 = func_005024B6((int *)((int)local_Ci + 12));
                D_00B3F270->f20 = (*local_Ci->f0C - D_00B3F270->f10) / D_00B3F270->f02;
                local_Ci->f0C++;
                D_00B3F270->f22 = (*local_Ci->f0C - D_00B3F270->f12) / D_00B3F270->f02;
                local_Ci->f0C++;
                D_00B3F270->f24 = (*local_Ci->f0C - D_00B3F270->f14) / D_00B3F270->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00B3F278->f10 - D_00B3F270->f10;
                local_18e->f02 = D_00B3F278->f12 - D_00B3F270->f12;
                local_18e->f04 = D_00B3F278->f14 - D_00B3F270->f14;
                D_00B3F270->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00B3F270 + 24) = *(Block8 *)((char *)D_00B3F270 + 16);
                D_00B3F270->f02 = func_005024B6((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B3F270->f20 = (local_18e->f00 - D_00B3F270->f10) / D_00B3F270->f02;
                D_00B3F270->f22 = (local_18e->f02 - D_00B3F270->f12) / D_00B3F270->f02;
                D_00B3F270->f24 = (local_18e->f04 - D_00B3F270->f14) / D_00B3F270->f02;
                switch (D_00B3F278->f00) {
                case 2:
                    local_1Cj->f00 = D_00B3F278->f10 + D_00B3F278->f20 * D_00B3F278->f02;
                    local_1Cj->f02 = D_00B3F278->f12 + D_00B3F278->f22 * D_00B3F278->f02;
                    local_1Cj->f04 = D_00B3F278->f14 + D_00B3F278->f24 * D_00B3F278->f02;
                    break;
                default:
                    local_1Cj->f00 = D_00B3F278->f10;
                    local_1Cj->f02 = D_00B3F278->f12;
                    local_1Cj->f04 = D_00B3F278->f14;
                }
                local_18e->f00 -= local_1Cj->f00;
                local_18e->f02 -= local_1Cj->f02;
                local_18e->f04 -= local_1Cj->f04;
                D_00B3F270->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00B3F270->f04) / D_00B3F270->f02;
                break;
            case 4:
                D_00B3F270->f02 = func_005024B6((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00B3F270->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00B3F270->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00B3F270->f14;
                local_Ci->f0C++;
                D_00B3F270->f18 = (local_18e->f00 - D_00B3F270->f20 * D_00B3F270->f02) * 2 / (D_00B3F270->f02 * D_00B3F270->f02);
                D_00B3F270->f1A = (local_18e->f02 - D_00B3F270->f22 * D_00B3F270->f02) * 2 / (D_00B3F270->f02 * D_00B3F270->f02);
                D_00B3F270->f1C = (local_18e->f04 - D_00B3F270->f24 * D_00B3F270->f02) * 2 / (D_00B3F270->f02 * D_00B3F270->f02);
                break;
            case 5:
                D_00B3F270->f02 = func_005024B6((int *)((int)local_Ci + 12));
                D_00B3F270->f04 = 0;
                D_00B3F270->f08 = 0x1000 / D_00B3F270->f02;
                D_00B3F270->f18 = D_00B3F270->f10;
                D_00B3F270->f1A = D_00B3F270->f12;
                D_00B3F270->f1C = D_00B3F270->f14;
                D_00B3F270->f20 = *local_Ci->f0C - D_00B3F270->f10;
                local_Ci->f0C++;
                D_00B3F270->f22 = *local_Ci->f0C - D_00B3F270->f12;
                local_Ci->f0C++;
                D_00B3F270->f24 = *local_Ci->f0C - D_00B3F270->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00B3F270->f0C = *local_Ci->f0C++)) {
                    D_00B3F270->f0C = local_Ci->f14;
                }
                D_00B3F270->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00B3F270->f0C = 0xffff;
                break;
            case 8:
                D_00B3F270->f02 = func_005024B6((int *)((int)local_Ci + 12));
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00B3F270 = (P_00B3F270 *)&D_00B40EE8;
        D_00B3F278 = (P_00B3F278 *)&D_00B3F1F8;
        for (local_14b = 0; local_14b < 2; local_14b++) {
            switch ((u32)D_00B3F270->f00) {
            case 0:
                break;
            case 4:
                D_00B3F270->f20 += D_00B3F270->f18;
                D_00B3F270->f22 += D_00B3F270->f1A;
                D_00B3F270->f24 += D_00B3F270->f1C;
            case 2:
                D_00B3F270->f10 += D_00B3F270->f20;
                D_00B3F270->f12 += D_00B3F270->f22;
                D_00B3F270->f14 += D_00B3F270->f24;
                break;
            case 3:
                D_00B3F270->f18 += D_00B3F270->f20;
                D_00B3F270->f1A += D_00B3F270->f22;
                D_00B3F270->f1C += D_00B3F270->f24;
                D_00B3F270->f04 += D_00B3F270->f08;
                local_8h->f00 = D_00B3F278->f10 - D_00B3F270->f18;
                local_8h->f04 = D_00B3F278->f12 - D_00B3F270->f1A;
                local_8h->f08 = D_00B3F278->f14 - D_00B3F270->f1C;
                func_00663433(local_8h, local_18e);
                D_00B3F270->f10 = D_00B3F278->f10 - (local_18e->f00 * D_00B3F270->f04 >> 12);
                D_00B3F270->f12 = D_00B3F278->f12 - (local_18e->f02 * D_00B3F270->f04 >> 12);
                D_00B3F270->f14 = D_00B3F278->f14 - (local_18e->f04 * D_00B3F270->f04 >> 12);
                break;
            case 5:
                D_00B3F270->f04 += D_00B3F270->f08;
                local_4i = D_00B3F270->f04;
                local_4i = func_00661FF8(func_00661FF8(local_4i / 4) / 4);
                D_00B3F270->f10 = D_00B3F270->f18 + (D_00B3F270->f20 * local_4i >> 12);
                D_00B3F270->f12 = D_00B3F270->f1A + (D_00B3F270->f22 * local_4i >> 12);
                D_00B3F270->f14 = D_00B3F270->f1C + (D_00B3F270->f24 * local_4i >> 12);
            }
            D_00B3F270->f02--;
            D_00B3F270 = (P_00B3F270 *)&D_00B3F1F8;
            D_00B3F278 = (P_00B3F278 *)&D_00B40EE8;
        }
    }
    if (local_Ci->f10) {
        if (D_00B40EE8 != 8) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00B40EF4 == -1) {
                func_0066298C((P_009E5084 *)&D_00B40EF8, local_8h, (int *)(int)&local_10);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B40EF8, local_8h);
                if (D_00B40EF6 != -1) {
                    func_005D2D70(D_00B40EF4, D_00B40EF6, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B40EF4].f166;
                    local_18e->f02 = D_00BD2828[D_00B40EF4].f168;
                    local_18e->f04 = D_00BD2828[D_00B40EF4].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00B3F1F8 != 8) {
            if (D_00B3F204 == -1) {
                func_0066298C((P_009E5084 *)&D_00B3F208, local_8h, (int *)(int)&local_10);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B3F208, local_8h);
                if (D_00B3F206 != -1) {
                    func_005D2D70(D_00B3F204, D_00B3F206, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B3F204].f166;
                    local_18e->f02 = D_00BD2828[D_00B3F204].f168;
                    local_18e->f04 = D_00BD2828[D_00B3F204].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00B40EE8 != 8) {
            *(int *)&D_00BE3808 = D_00B40EF8;
            *(int *)&D_00BE380C = D_00B40EFC;
        }
        if (D_00B3F1F8 != 8) {
            *(int *)&D_00BEC850 = D_00B3F208;
            *(int *)&D_00BEC854 = D_00B3F20C;
        }
    }
}

/* @draft 0x005024B6 ff7 func_005024B6 */
s16 func_005024B6(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00B3E906[-local_4i];
    }
    return local_4i;
}

/* @draft 0x005024F0 ff7 func_005024F0 */
void func_005024F0(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B3CA20[local_4i] = 0;
    }
}

/* @draft 0x00502523 ff7 func_00502523 */
void func_00502523(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 200; local_Cb++) {
        if (D_00B3CA20[local_Cb]) {
            ((int (*)(int))D_00B3CA20[local_Cb])(local_Cb * 24 + (int)&D_00B3FC20[0].f00);
            if (D_00B3FC20[local_Cb].f00 == -1) {
                D_00B3CA20[local_Cb] = 0;
            } else {
                local_4i++;
            }
        }
    }
    if (!local_4i && D_00BF756C <= 1) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x005025CE ff7 func_005025CE */
void func_005025CE(void)
{
    int local_7Cl;
    int local_78i;
    int local_74j;
    int local_70;
    int local_6Cj;
    int local_68h;
    int local_64h;
    int local_60e;
    int local_5Ch;
    int local_58f;
    int local_54f;
    int local_50c;
    int local_4Cf;
    int local_48d;
    int local_44d;
    int local_40b;
    int local_3Ce;
    int local_38b;
    int local_34c;
    int local_30p;
    int local_2Cc;
    int local_28a;
    int local_24a;
    S_005025CE_m20 *local_20n;
    int local_1Ca;
    int local_18o;
    S_004FAA1C_m14 *local_14o;
    S_005025CE_m10 *local_10l;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_10l = (S_005025CE_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3FC08 & 1)) {
        D_00B3FC08 |= 1;
        D_00B3FC14 = (P_00B3FC14 *)func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00B3F250, (S_00660E0B_8 *)D_00B3F280);
    if (D_00DB2454) {
        return;
    }
    if (0) {
        local_34c = D_00B40F50 % 512;
        D_00B40F50++;
        local_38b = 100;
        local_24a = 256;
        local_40b = 256;
        local_2Cc = 0;
        local_30p = 0;
        local_3Ce = 0;
        local_28a = -1;
        if (func_00429924(D_0088DA1C)) {
            func_00669D29(local_34c, local_38b, local_24a, local_40b, local_2Cc, local_30p, local_3Ce, 0x3f800000, local_28a, 0, func_00429924(D_0088DA1C));
        }
        local_34c = (D_00B40F50 + 256) % 512;
        if (func_00429924(D_0088DA20)) {
            func_00669D29(local_34c, local_38b, local_24a, local_40b, local_2Cc, local_30p, local_3Ce, 0x3f800000, local_28a, 0, func_00429924(D_0088DA20));
        }
    }
    if (local_10l->f02 == 105) {
        D_00BF7578 = 0;
        D_00BF7579 = 0;
        D_00BF757A = 0;
        func_005BFBD5(0x400, 50);
    }
    local_Ck = local_10l->f02;
    if (local_Ck < 5) {
        if (!local_Ck) {
            func_005034E6();
        }
    } else {
        local_Ck -= 5;
        if (local_Ck < 10) {
            if (!local_Ck) {
                local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00503955) * 32 + (int)&D_00BECDC8[0].f00);
                local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_0050473A) * 32 + (int)&D_00BECDC8[0].f00);
                local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00503365) * 32 + (int)&D_00BECDC8[0].f00);
            }
            if (!local_Ck) {
                func_005BFF63(34, 64, 0);
            }
        } else {
            local_Ck -= 10;
            if (local_Ck < 30) {
                if (local_Ck == 28) {
                    local_14o = func_005BFA10(1);
                    local_14o->f04 = 0;
                    local_14o->f06 = 0x4e20;
                    local_14o->f08 = D_00B3F26A;
                    local_14o->f10 = D_00B40F2A + 0x800;
                }
                if (local_Ck == 29) {
                    D_00BD7916 = 0;
                    D_00BD7915 = D_00BD7916;
                    D_00BD7914 = D_00BD7915;
                    D_00BD7900 = 0x1000;
                    func_005BEBC0((int)func_00507848);
                }
            } else {
                local_Ck -= 30;
                if (local_Ck < 30) {
                } else {
                    local_Ck -= 30;
                    if (local_Ck < 30) {
                        if (!local_Ck) {
                            local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00504CE2) * 32 + (int)&D_00BECDC8[0].f00);
                        }
                        if (local_Ck == 10) {
                            func_005BFF63(34, 64, 1);
                        }
                    } else {
                        local_Ck -= 30;
                        if (local_Ck < 40) {
                            if (!local_Ck) {
                                local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00505B33) * 32 + (int)&D_00BECDC8[0].f00);
                            }
                        } else {
                            local_Ck -= 40;
                            if (local_Ck < 10) {
                            } else {
                                local_Ck -= 10;
                                if (local_Ck < 35) {
                                    if (local_Ck == 24) {
                                        local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00505CCF) * 32 + (int)&D_00BECDC8[0].f00);
                                    }
                                    if (local_Ck == 24) {
                                        for (local_18o = 0; local_18o < 20; local_18o++) {
                                            for (local_1Ca = 0; local_1Ca < 2; local_1Ca++) {
                                                local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00505D9E) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_4i = (local_18o << 12) / 20 + rand() % 204;
                                                local_20n->f04 = D_0088DEE0[local_1Ca].f00 + (func_00661FF8(local_4i) * 800 >> 12);
                                                local_20n->f06 = 0;
                                                local_20n->f08 = D_0088DEE0[local_1Ca].f04 + (func_00661FBD(local_4i) * 800 >> 12);
                                                if (0) {
                                                    local_44d = 100;
                                                } else {
                                                    local_44d = rand() % 50 + 50;
                                                }
                                                local_8i = local_44d;
                                                local_20n->f0C = local_8i * func_00661FF8(local_4i) >> 12;
                                                if (0) {
                                                    local_48d = 50;
                                                } else {
                                                    local_48d = rand() % 20 + 30;
                                                }
                                                local_20n->f0E = -local_48d;
                                                local_20n->f10 = local_8i * func_00661FBD(local_4i) >> 12;
                                                if (0) {
                                                    local_4Cf = 0x4000;
                                                } else {
                                                    local_4Cf = rand() % 0x2000 + 0x2000;
                                                }
                                                local_20n->f18 = local_4Cf;
                                            }
                                        }
                                    }
                                    if (!local_Ck) {
                                        func_005BFF63(34, 64, 2);
                                        func_0073BF7B(525, 0);
                                        func_0073BF7B(526, 0);
                                        func_0073BF7B(527, 0);
                                    }
                                } else {
                                    local_Ck -= 35;
                                    if (local_Ck < 25) {
                                        if (!local_Ck) {
                                            local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00505E7E) * 32 + (int)&D_00BECDC8[0].f00);
                                        }
                                    } else {
                                        local_Ck -= 25;
                                        if (local_Ck < 30) {
                                            if (!local_Ck) {
                                                local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_005062C0) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_20n->f00 = 0;
                                                local_20n->f04 = rand() & 0xfff;
                                                local_4i = local_20n->f04;
                                                local_20n->f0C = 119;
                                                local_20n->f06 = rand() % 0x800 - 0x400;
                                                if (0) {
                                                    local_50c = 0x3000;
                                                } else {
                                                    local_50c = rand() % 0x2000 + 0x1000;
                                                }
                                                local_20n->f0E = -local_50c / 30;
                                                if (0) {
                                                    local_54f = 640;
                                                } else {
                                                    local_54f = rand() % 256 + 384;
                                                }
                                                local_20n->f08 = local_54f;
                                                if (0) {
                                                    local_58f = 0x7d0;
                                                } else {
                                                    local_58f = rand() % 1000 + 1000;
                                                }
                                                local_20n->f18 = *(u16 *)&local_58f;
                                                local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_005062C0) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_20n->f00 = 1;
                                                local_20n->f04 = local_4i + (rand() & 0x7ff) + 0x400;
                                                local_20n->f0C = 119;
                                                local_20n->f06 = rand() % 0x800 - 0x400;
                                                if (0) {
                                                    local_5Ch = 0x3000;
                                                } else {
                                                    local_5Ch = rand() % 0x2000 + 0x1000;
                                                }
                                                local_20n->f0E = local_5Ch / 30;
                                                if (0) {
                                                    local_60e = 640;
                                                } else {
                                                    local_60e = rand() % 256 + 384;
                                                }
                                                local_20n->f08 = -local_60e;
                                                if (0) {
                                                    local_64h = 0x7d0;
                                                } else {
                                                    local_64h = rand() % 1000 + 1000;
                                                }
                                                local_20n->f18 = *(u16 *)&local_64h;
                                                func_005BFF63(34, 64, 3);
                                                func_0073BF7B(528, 1);
                                                func_0073BF7B(529, 1);
                                                func_0073BF7B(530, 1);
                                            }
                                        } else {
                                            local_Ck -= 30;
                                            if (local_Ck < 5) {
                                                if (!local_Ck) {
                                                    local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00506CF7) * 32 + (int)&D_00BECDC8[0].f00);
                                                    local_20n->f04 = 0;
                                                    local_20n->f06 = 0;
                                                    local_20n->f08 = 0x1388;
                                                    local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00506E0D) * 32 + (int)&D_00BECDC8[0].f00);
                                                }
                                            } else {
                                                local_Ck -= 5;
                                                if (local_Ck < 20) {
                                                    if (!local_Ck) {
                                                        local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00507167) * 32 + (int)&D_00BECDC8[0].f00);
                                                        for (local_18o = 0; local_18o < 40; local_18o++) {
                                                            local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_0050740F) * 32 + (int)&D_00BECDC8[0].f00);
                                                            local_20n->f00 = rand() % 3;
                                                            local_4i = rand() & 0xfff;
                                                            if (0) {
                                                                local_68h = 0x1388;
                                                            } else {
                                                                local_68h = rand() % 0x1194 + 500;
                                                            }
                                                            local_8i = local_68h;
                                                            local_20n->f04 = local_8i * func_00661FF8(local_4i) >> 12;
                                                            local_20n->f06 = 0;
                                                            local_20n->f08 = (local_8i * func_00661FBD(local_4i) >> 12) + 0x1388;
                                                            if (0) {
                                                                local_6Cj = 700;
                                                            } else {
                                                                local_6Cj = rand() % 600 + 100;
                                                            }
                                                            local_20n->f0E = -local_6Cj;
                                                            if (0) {
                                                                local_70 = 800;
                                                            } else {
                                                                local_70 = rand() % 600 + 200;
                                                            }
                                                            local_20n->f1A = -local_70;
                                                            if (0) {
                                                                local_74j = 592;
                                                            } else {
                                                                local_74j = rand() % 512 + 80;
                                                            }
                                                            local_20n->f18 = local_74j;
                                                            local_20n->f14 = rand() & 0xffffff;
                                                        }
                                                        for (local_18o = 0; local_18o < 100; local_18o++) {
                                                            local_4i = rand() & 0xfff;
                                                            if (0) {
                                                                local_78i = 0x1388;
                                                            } else {
                                                                local_78i = rand() % 0x1194 + 500;
                                                            }
                                                            local_8i = local_78i;
                                                            D_00B3FC14->f00 = local_8i * func_00661FF8(local_4i) >> 12;
                                                            D_00B3FC14->f04 = (local_8i * func_00661FBD(local_4i) >> 12) + 0x1388;
                                                            for (local_1Ca = 0; local_1Ca < 3; local_1Ca++) {
                                                                if (0) {
                                                                    local_7Cl = 0x700;
                                                                } else {
                                                                    local_7Cl = rand() % 0x500 + 512;
                                                                }
                                                                local_4i += local_7Cl;
                                                                *(s16 *)((char *)D_00B3F2A8 + local_18o * 24 + local_1Ca * 8) = D_00B3FC14->f00 + (func_00661FF8(local_4i) * 1000 >> 12);
                                                                *(s16 *)((char *)D_00B3F2A8 + local_18o * 24 + local_1Ca * 8 + 2) = 0;
                                                                *(s16 *)((char *)D_00B3F2A8 + local_18o * 24 + local_1Ca * 8 + 4) = D_00B3FC14->f04 + (func_00661FBD(local_4i) * 1000 >> 12);
                                                            }
                                                        }
                                                        func_005BEBC0((int)func_00507702);
                                                    }
                                                } else {
                                                    local_Ck -= 20;
                                                    if (local_Ck < 21) {
                                                        if (!local_Ck) {
                                                            local_20n = (S_005025CE_m20 *)(func_005BEBC0((int)func_00507333) * 32 + (int)&D_00BECDC8[0].f00);
                                                        }
                                                        if (local_Ck == 2) {
                                                            func_005BFAB7(10);
                                                        }
                                                        if (local_Ck == 19) {
                                                            func_005BFBD5(0, 1);
                                                            func_005BFA10(2);
                                                        }
                                                    } else {
                                                        D_00BEE214 = 0;
                                                        func_005BFBAC(8);
                                                        for (local_18o = 0; local_18o < 10; local_18o++) {
                                                            if (D_00B3F228 & 1 << local_18o) {
                                                                func_005C00C8(local_18o);
                                                            }
                                                        }
                                                        local_10l->f00 = 0xffff;
                                                        if (D_0088DA1C >= 0) {
                                                            func_00429868(D_0088DA1C);
                                                            D_0088DA1C = -1;
                                                        }
                                                        if (D_0088DA24 >= 0) {
                                                            func_00429868(D_0088DA24);
                                                            D_0088DA24 = -1;
                                                        }
                                                        if (D_0088DA20 >= 0) {
                                                            func_00429868(D_0088DA20);
                                                            D_0088DA20 = -1;
                                                        }
                                                        if (D_0088DA28 >= 0) {
                                                            func_00429868(D_0088DA28);
                                                            D_0088DA28 = -1;
                                                        }
                                                        func_0073BF7B(531, 2);
                                                        func_0073BF7B(532, 2);
                                                        func_0073BF7B(533, 2);
                                                        func_0073BF7B(534, 3);
                                                        func_0073BF7B(535, 3);
                                                        func_0073BF7B(536, 3);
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
    local_10l->f02++;
}

/* @draft 0x00503365 ff7 func_00503365 */
void func_00503365(void)
{
    int local_Cb;
    S_00503365_m8 *local_8;
    int local_4i;

    local_8 = (S_00503365_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        *(int *)&D_00B3CD44 = 0;
        *(int *)&D_00B3FC0C = *(int *)&D_00B3CD44;
        local_4i = local_8->f02;
        if (local_4i < 40) {
            *(int *)&D_00B3FC0C = 50;
        } else {
            local_4i -= 40;
            if (local_4i < 30) {
                *(int *)&D_00B3CD44 = 50;
            } else {
                local_4i -= 30;
                if (local_4i < 10) {
                    local_Cb = (local_4i << 12) / 10;
                    *(int *)&D_00B3FC0C = (0x1000 - local_Cb) * 50 >> 12;
                } else {
                    local_8->f00 = 0xffff;
                    return;
                }
            }
        }
        if (local_8->f02 & 1) {
            D_00BE380A += D_00B3FC0C;
            D_00BEC852 += D_00B3FC0C;
            D_00BE380C += D_00B3CD44;
            D_00BEC854 += D_00B3CD44;
        } else {
            D_00BE380A -= D_00B3FC0C;
            D_00BEC852 -= D_00B3FC0C;
            D_00BE380C -= D_00B3CD44;
            D_00BEC854 -= D_00B3CD44;
        }
        local_8->f02++;
    }
}

/* @draft 0x005034E6 ff7 func_005034E6 */
void func_005034E6(void)
{
    int local_20m[8];

    if (D_0099E20C == 2) {
        D_0088DCC0 = D_0099C3FC;
        D_0088DCC2 = D_0099C400;
        D_0088DCC4 = 192;
        D_0088DCC6 = 256;
    } else {
        D_0088DCC0 = D_0099C3FC;
        D_0088DCC2 = D_0099C400;
        D_0088DCC4 = 96;
        D_0088DCC6 = 128;
    }
    D_0088DCB0 = D_00B3F250;
    D_0088DCA0 = D_0088DCB0;
    if (D_00B40F2A) {
        D_0088DCBA = D_00B3F26A;
    } else {
        D_0088DCBA = -D_00B3F26A;
    }
    func_00661945((S_005D2B8F_C *)D_0088DC80, (char *)&D_0088DCA0, (S_00660E0B_8 *)(int)local_20m);
    func_005035BD((S_00663133_8 *)(int)local_20m, (S_005035BD_C *)&D_0088DCC0);
}

/* @draft 0x005035BD ff7 func_005035BD */
void func_005035BD(S_00663133_8 *arg0, S_005035BD_C *arg1)
{
    S_00428FFC_mC *local_8a;
    S_004A9F41_m10 *local_4i;

    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)arg0);
    if (D_0099F688 && *(int *)D_0099F688) {
        local_8a = (S_00428FFC_mC *)*(int *)D_0099F688;
        local_4i = func_0042989E();
        if (local_4i) {
            local_4i->f00 = 1;
            local_4i->f04 = func_005E37AE(1, local_8a);
            func_006612A9(arg0, (S_006612A9_C *)((int)local_4i + 136));
            local_4i->fC8 = 0;
            local_4i->fCC = 12;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_0088DA20 = local_4i->f114;
        }
        local_4i = func_0042989E();
        if (local_4i) {
            local_4i->f00 = 1;
            local_4i->f04 = func_005E37AE(1, local_8a);
            func_006612A9(arg0, (S_006612A9_C *)((int)local_4i + 136));
            local_4i->fC8 = 0;
            local_4i->fCC = 12;
            local_4i->fD0 = 1;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_0088DA28 = local_4i->f114;
        }
        local_4i = func_0042989E();
        if (local_4i) {
            local_4i->f00 = 1;
            local_4i->f04 = func_005E37AE(1, local_8a);
            func_006612A9(arg0, (S_006612A9_C *)((int)local_4i + 136));
            local_4i->fC8 = 0;
            local_4i->fCC = 4;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_0088DA1C = local_4i->f114;
        }
        local_4i = func_0042989E();
        if (local_4i) {
            local_4i->f00 = 1;
            local_4i->f04 = func_005E37AE(1, local_8a);
            func_006612A9(arg0, (S_006612A9_C *)((int)local_4i + 136));
            local_4i->fC8 = 0;
            local_4i->fCC = 4;
            local_4i->fD0 = 1;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_0088DA24 = local_4i->f114;
        }
    }
}

/* @draft 0x00503955 ff7 func_00503955 */
void func_00503955(void)
{
    int local_28k;
    int local_24i;
    int unused_20b;
    int local_1Cg;
    int unused_18o;
    int local_14c;
    int local_10a;
    S_00503955_mC *local_Ci;
    int local_8h;
    int unused_4m;

    local_Ci = (S_00503955_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28k = 0;
    if (!(D_00B3CA1C & 1)) {
        D_00B3CA1C |= 1;
        D_00B3F1E0 = (P_00B3F1E0 *)func_00660AC0(0);
    }
    local_8h = local_Ci->f02;
    if (!local_8h) {
    } else {
        local_8h--;
        if (local_8h < 40) {
            if (!(local_8h % 4)) {
                func_00503C4A((int *)D_00871768, (S_00503CE7_C *)D_0088DCF8[local_8h / 4], (S_00503C4A_10 *)D_00B3CD48);
            }
            local_14c = (local_8h % 4 + 1 << 12) / 4;
            func_00503CE7((int *)D_00871768, (S_00503CE7_C *)D_0088DCF8[local_8h / 4], (S_00503CE7_10 *)D_00B3CD48, local_14c);
        } else {
            local_8h -= 40;
            if (local_8h < 60) {
            } else {
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        func_00661945((S_005D2B8F_C *)D_00B3F280, D_0088DCD8, (S_00660E0B_8 *)((int)D_00B3F1E0 + 32));
        func_00663133((S_00663133_8 *)((int)D_00B3F1E0 + 32));
        func_006631C7((S_00660E0B_8 *)((int)D_00B3F1E0 + 32));
        func_00666D40();
        func_00666D6A(9, 4, func_00429924(D_0088DA1C));
        func_00666D6A(9, 1, func_00429924(D_0088DA1C));
        func_00666D6A(11, 4, func_00429924(D_0088DA20));
        func_00666D6A(11, 1, func_00429924(D_0088DA20));
        func_00662E1F(0, 0, 0);
        D_00BEC990 = func_00503DA7((S_00503DA7_8 *)D_0088DCC8, local_28k * 0x400 + (int)D_00B3E9E0, 8, (int)D_00BEC990);
        D_00B3F1E0->f1A = 0;
        D_00B3F1E0->f12 = 0;
        D_00B3F1E0->f0A = 0;
        D_00B3F1E0->f02 = 0;
        local_1Cg = 0;
        for (local_10a = 0; local_10a < 2; local_10a++) {
            local_24i = (local_10a << 12) / 2;
            D_00B3F1E0->f0C = (local_24i * 0x2e88 >> 12) - 0x16e4;
            D_00B3F1E0->f04 = D_00B3F1E0->f0C;
            local_24i = (local_10a + 1 << 12) / 2;
            D_00B3F1E0->f1C = (local_24i * 0x2e88 >> 12) - 0x16e4;
            D_00B3F1E0->f14 = D_00B3F1E0->f1C;
        }
    }
    if (!D_00DB2454) {
        local_Ci->f02++;
    }
}

/* @draft 0x00503C4A ff7 func_00503C4A */
void func_00503C4A(int *arg0, S_00503CE7_C *arg1, S_00503C4A_10 *arg2)
{
    int local_Cb;
    int local_8;
    S_00503C4A_m4 *local_4i;

    local_8 = *arg0 / 8;
    local_4i = (S_00503C4A_m4 *)((int)arg0 + 4);
    for (local_Cb = 0; local_Cb < local_8; local_Cb++) {
        arg2->f00 = local_4i->f00 - arg1->f00;
        arg2->f02 = local_4i->f02 - arg1->f02;
        arg2->f04 = local_4i->f04 - arg1->f04;
        local_4i++;
        arg1++;
        arg2++;
    }
}

/* @draft 0x00503CE7 ff7 func_00503CE7 */
void func_00503CE7(int *arg0, S_00503CE7_C *arg1, S_00503CE7_10 *arg2, int arg3)
{
    int local_Cb;
    int local_8;
    S_00503CE7_m4 *local_4i;

    local_8 = *arg0 / 8;
    local_4i = (S_00503CE7_m4 *)((int)arg0 + 4);
    arg3 = 0x1000 - arg3;
    for (local_Cb = 0; local_Cb < local_8; local_Cb++) {
        local_4i->f00 = arg1->f00 + (arg2->f00 * arg3 >> 12);
        local_4i->f02 = arg1->f02 + (arg2->f02 * arg3 >> 12);
        local_4i->f04 = arg1->f04 + (arg2->f04 * arg3 >> 12);
        local_4i++;
        arg1++;
        arg2++;
    }
}

/* @draft 0x00503DA7 ff7 func_00503DA7 */
S_0044246C_m50 *func_00503DA7(S_00503DA7_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_50i;
    S_00503DA7_m4C *local_4Cm;
    int unused_48c;
    S_00503DA7_m44 *local_44h;
    int local_40f;
    s16 local_3C;
    S_00503DA7_m38 *local_38f;
    S_00503DA7_m34 *local_34;
    int local_30e;
    int local_2Ce;
    S_00503DA7_m28 *local_28c;
    int local_24p[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_00503DA7_m38 *)(local_14n + *arg0->f00);
    local_44h = (S_00503DA7_m44 *)func_00666D07();
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 2;
    local_10o = local_38f->f00 & 0x19f | arg0->f0C;
    *(int *)&local_38f += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_40f = 0; local_40f < local_1Cc; local_40f++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        if (local_4i->f02 < local_Ck->f02 && local_4i->f02 < local_18a->f02) {
            local_3C = local_4i->f02;
        } else if (local_Ck->f02 < local_18a->f02) {
            local_3C = local_Ck->f02;
        } else {
            local_3C = local_18a->f02;
        }
        local_4i = (P_00A9D7E0 *)(local_14n + *(s16 *)((char *)local_38f + 16));
        local_Ck = (P_00A488B4 *)(local_14n + *(s16 *)((char *)local_38f + 18));
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f14);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ce = 1;
            } else {
                func_00667540((int *)(int)&local_2Ce);
            }
            if (local_2Ce > 0) {
                local_44h->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_50i);
                *(int *)((char *)local_44h + 12) = local_38f->f08;
                *(s16 *)((char *)local_44h + 20) = local_38f->f0C;
                *(s16 *)((char *)local_44h + 28) = *(s16 *)((char *)local_38f + 14);
                local_44h->f16 = local_10o;
                if (D_0099E20C != 2) {
                    local_44h->f0C >>= 1;
                    local_44h->f0D >>= 1;
                    local_44h->f14 >>= 1;
                    local_44h->f15 >>= 1;
                    local_44h->f1C >>= 1;
                    local_44h->f1D >>= 1;
                }
                if (arg0->f04 & 0x80) {
                    local_24p[0] = local_38f->f06 & 0xff;
                    local_24p[0] = local_24p[0] << 16 | 0x24000000 | local_24p[0] * 256 | local_24p[0];
                    if (local_3C) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24p, local_3C >> 2, (P_00A76A28 *)((int)local_44h + 4));
                        *(u8 *)((char *)local_44h + 7) = 36;
                    } else {
                        local_44h->f04 = local_24p[0];
                    }
                } else {
                    local_44h->f04 = local_24p[0] << 16 | 0x24000000 | local_24p[0] * 256 | local_24p[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_44h + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_44h);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_4Cm = (S_00503DA7_m4C *)local_44h;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_40f = 0; local_40f < local_1Cc; local_40f++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        if (local_4i->f02 < local_Ck->f02 && local_4i->f02 < local_18a->f02) {
            local_3C = local_4i->f02;
        } else if (local_Ck->f02 < local_18a->f02) {
            local_3C = local_Ck->f02;
        } else {
            local_3C = local_18a->f02;
        }
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ce = 1;
            } else {
                func_00667540((int *)(int)&local_2Ce);
            }
            if (local_2Ce >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_50i);
                local_4Cm->f00 = 0x9000000;
                *(int *)((char *)local_4Cm + 12) = local_38f->f08;
                *(s16 *)((char *)local_4Cm + 20) = local_38f->f0C;
                *(s16 *)((char *)local_4Cm + 28) = *(s16 *)((char *)local_38f + 14);
                *(s16 *)((char *)local_4Cm + 36) = local_38f->f10;
                local_4Cm->f16 = local_10o;
                if (D_0099E20C != 2) {
                    local_4Cm->f0C >>= 1;
                    local_4Cm->f0D >>= 1;
                    local_4Cm->f14 >>= 1;
                    local_4Cm->f15 >>= 1;
                    local_4Cm->f1C >>= 1;
                    local_4Cm->f1D >>= 1;
                    local_4Cm->f24 >>= 1;
                    local_4Cm->f25 >>= 1;
                }
                if (arg0->f04 & 0x80) {
                    local_24p[0] = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_24p[0] = local_24p[0] << 16 | 0x2c000000 | local_24p[0] * 256 | local_24p[0];
                    if (local_3C) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24p, local_3C >> 2, (P_00A76A28 *)((int)local_4Cm + 4));
                        *(u8 *)((char *)local_4Cm + 7) = 44;
                    } else {
                        local_4Cm->f04 = local_24p[0];
                    }
                } else {
                    local_24p[0] = arg0->f0A & 0xff;
                    local_4Cm->f04 = local_24p[0] << 16 | 0x2c000000 | local_24p[0] * 256 | local_24p[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_4Cm + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_4Cm);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28c = (S_00503DA7_m28 *)local_4Cm;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_40f = 0; local_40f < local_1Cc; local_40f++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ce = 1;
            } else {
                func_00667540((int *)(int)&local_2Ce);
            }
            if (local_2Ce >= 0) {
                local_28c->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_50i);
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_28c + 4), (P_00A76A28 *)((int)local_28c + 12), (P_00A76A28 *)((int)local_28c + 20));
                } else {
                    local_28c->f04 = local_38f->f08;
                    local_28c->f0C = local_38f->f0C;
                    local_28c->f14 = local_38f->f10;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_28c + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_28c);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_34 = (S_00503DA7_m34 *)local_28c;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_40f = 0; local_40f < local_1Cc; local_40f++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f1C);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ce = 1;
            } else {
                func_00667540((int *)(int)&local_2Ce);
            }
            if (local_2Ce >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_50i);
                local_34->f00 = 0x8000000;
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_34 + 4), (P_00A76A28 *)((int)local_34 + 12), (P_00A76A28 *)((int)local_34 + 20));
                    func_0066BCF7((S_0066BCF7_8 *)((int)local_38f + 40), arg0->f0A, (P_00A76A28 *)((int)local_34 + 28));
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

/* @draft 0x0050473A ff7 func_0050473A */
void func_0050473A(void)
{
    int local_44i;
    int local_40k;
    int local_3Ck;
    int local_38h;
    int local_34f;
    int local_30g;
    int local_2Cg;
    int local_28e;
    int local_24b;
    int unused_20m;
    S_0050473A_m1C *local_1Cc;
    int local_18a;
    int local_14n;
    int unused_10i;
    S_0050473A_mC *local_Ck;
    int local_8i;
    int unused_4m;

    local_Ck = (S_0050473A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3E91C & 1)) {
        D_00B3E91C |= 1;
        D_00B3F1F4 = func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    local_8i = local_Ck->f02;
    if (local_8i < 10) {
        local_18a = 1;
    } else {
        local_8i -= 10;
        if (local_8i < 30) {
            local_18a = 2;
        } else {
            local_8i -= 30;
            if (local_8i < 30) {
                local_18a = 4;
            } else {
                local_18a = 6;
            }
        }
    }
    for (local_14n = 0; local_14n < local_18a; local_14n++) {
        local_1Cc = func_00504A28((int)func_00504A94);
        local_1Cc->f06 = 0;
        switch (rand() % 3) {
        case 0:
            if (0) {
                local_24b = 0x1770;
            } else {
                local_24b = rand() % 0xfa0 + 0x7d0;
            }
            local_1Cc->f04 = local_24b;
            if (0) {
                local_28e = 0x1770;
            } else {
                local_28e = rand() % 0x2ee0 - 0x1770;
            }
            local_1Cc->f08 = local_28e;
            break;
        case 1:
            if (0) {
                local_2Cg = 0x1770;
            } else {
                local_2Cg = rand() % 0xfa0 + 0x7d0;
            }
            local_1Cc->f04 = -local_2Cg;
            if (0) {
                local_30g = 0x1770;
            } else {
                local_30g = rand() % 0x2ee0 - 0x1770;
            }
            local_1Cc->f08 = local_30g;
            break;
        case 2:
            if (0) {
                local_34f = 0x1770;
            } else {
                local_34f = rand() % 0x2ee0 - 0x1770;
            }
            local_1Cc->f04 = local_34f;
            if (0) {
                local_38h = 0x1770;
            } else {
                local_38h = rand() % 0xfa0 + 0x7d0;
            }
            local_1Cc->f08 = local_38h;
        }
        if (0) {
            local_3Ck = 100;
        } else {
            local_3Ck = rand() % 80 + 20;
        }
        local_1Cc->f0E = -local_3Ck;
        if (0) {
            local_40k = 64;
        } else {
            local_40k = rand() % 64;
        }
        local_1Cc->f0C = -local_40k;
        if (0) {
            local_44i = 0x5000;
        } else {
            local_44i = rand() % 0x3800 + 0x1800;
        }
        local_1Cc->f14 = local_44i;
    }
    local_Ck->f02++;
    if (local_Ck->f02 >= 140) {
        local_Ck->f00 = 0xffff;
    }
}

/* @draft 0x00504A28 ff7 func_00504A28 */
S_0050473A_m1C *func_00504A28(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00B3CA20[local_4i]) {
            D_00B3CA20[local_4i] = arg0;
            D_00B3FC20[local_4i].f00 = 0;
            D_00B3FC20[local_4i].f02 = 0;
            return (S_0050473A_m1C *)(local_4i * 24 + (int)&D_00B3FC20[0].f00);
        }
    }
    return 0;
}

/* @draft 0x00504A94 ff7 func_00504A94 */
void func_00504A94(S_00504A94_8 *arg0)
{
    int local_8a;
    int local_4i;

    func_00504B84((P_009E5084 *)((int)arg0 + 4), arg0->f02, arg0->f14);
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 > D_00B3F23C) {
            arg0->f00 = 0xffff;
        } else {
            arg0->f06 += arg0->f0E;
            local_8a = func_00661FF8(arg0->f0C);
            local_4i = func_00661FBD(arg0->f0C);
            arg0->f04 = local_4i * arg0->f04 + local_8a * arg0->f08 >> 12;
            arg0->f08 = -local_8a * arg0->f04 + local_4i * arg0->f08 >> 12;
        }
    }
}

/* @draft 0x00504B84 ff7 func_00504B84 */
void func_00504B84(P_009E5084 *arg0, int arg1, int arg2)
{
    D_0088DD20 = func_00688985(2, D_00B40F24);
    D_0088DD24 = func_00688945(2, D_00B40F24);
    D_00B3F23C = D_0088DD20->f00->f04;
    func_00504C07(arg0, arg2, 0);
    D_0088DD2C = arg1;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088DD20, D_00BD27D8 + 112, 12, D_00BEC990);
}

/* @draft 0x00504C07 ff7 func_00504C07 */
int func_00504C07(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00B40F40 = arg1;
    D_00B40F38 = D_00B40F40;
    D_00B40F30 = D_00B40F38;
    func_00663133((S_00663133_8 *)D_00B3F280);
    func_006631C7((S_00660E0B_8 *)D_00B3F280);
    func_0066298C(arg0, (P_00A21A58 *)&D_00B40F42, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00B40F42, (P_00A21A58 *)(int)&local_14i);
        D_00B40F42 += local_14i * arg2 >> 12;
        D_00B40F46 += local_10d * arg2 >> 12;
        D_00B40F4A += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00B40F30);
    func_006631C7((S_00660E0B_8 *)&D_00B40F30);
    return (int)&D_00B40F30;
}

/* @draft 0x00504CE2 ff7 func_00504CE2 */
void func_00504CE2(void)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_00504CE2_m14 *local_14b;
    int local_10;
    int local_Ci;
    S_00504CE2_m8 *local_8h;
    int local_4i;

    local_8h = (S_00504CE2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3CA18 & 1)) {
        D_00B3CA18 |= 1;
        D_00B3F1E4 = func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    for (local_10 = 0; local_10 < 3; local_10++) {
        local_14b = (S_00504CE2_m14 *)(func_005BEBC0((int)func_00504EED) * 32 + (int)&D_00BECDC8[0].f00);
        local_14b->f00 = rand() % 3;
        if (0) {
            local_18e = 0xb00;
        } else {
            local_18e = rand() % 0xe00 - 768;
        }
        local_4i = local_18e;
        local_14b->f04 = func_00661FBD(local_4i) * 0xbb8 >> 12;
        if (0) {
            local_1Cj = -0xbb8;
        } else {
            local_1Cj = rand() % 0xfa0 - 0x1b58;
        }
        local_14b->f06 = local_1Cj + D_00BD7A54;
        local_14b->f08 = (func_00661FF8(local_4i) * 0x5dc >> 12) - 500;
        if (0) {
            local_20i = 150;
        } else {
            local_20i = rand() % 70 + 80;
        }
        local_Ci = local_20i;
        local_14b->f0C = local_Ci * func_00661FBD(local_4i) >> 12;
        local_14b->f0E = 0;
        local_14b->f10 = local_Ci * func_00661FF8(local_4i) >> 12;
        if (0) {
            local_24k = 336;
        } else {
            local_24k = rand() % 256 + 80;
        }
        local_14b->f18 = local_24k;
    }
    local_8h->f02++;
    if (local_8h->f02 >= 50) {
        local_8h->f00 = 0xffff;
    }
}

/* @draft 0x00504EED ff7 func_00504EED */
void func_00504EED(void)
{
    S_00504EED_m8 *local_8a;
    int local_4i;

    local_8a = (S_00504EED_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3F1EC & 1)) {
        D_00B3F1EC |= 1;
        D_00B3F27C = (P_00B3F1F0 *)func_00660AC0(0);
    }
    local_4i = local_8a->f02;
    if (local_4i < 10) {
        D_0088DD34 = 128;
        D_0088DD3A = 0;
        func_00666D6A(9, 4, func_00429924(D_0088DA1C));
        func_00666D6A(11, 4, func_00429924(D_0088DA20));
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_0088DD34 = 136;
            D_0088DD3A = (local_4i << 12) / 5;
            func_00666D6A(9, 1, func_00429924(D_0088DA24));
            func_00666D6A(11, 1, func_00429924(D_0088DA28));
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    D_00B3F27C->f00 = local_8a->f14 * 16;
    D_00B3F27C->f02 = local_8a->f15 * 16;
    D_00B3F27C->f04 = local_8a->f16 * 16;
    func_0066239E(D_00B3F27C, (S_00663133_8 *)((int)D_00B3F27C + 24));
    D_00B3F27C->f2A = local_8a->f04;
    D_00B3F27C->f2E = local_8a->f06;
    D_00B3F27C->f32 = local_8a->f08;
    D_00B3F27C->f10 = local_8a->f18;
    D_00B3F27C->f0C = D_00B3F27C->f10;
    D_00B3F27C->f08 = D_00B3F27C->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00B3F27C + 24), (P_00A97BB4 *)((int)D_00B3F27C + 8));
    func_00661945((S_005D2B8F_C *)D_00B3F280, (char *)((int)D_00B3F27C + 24), (S_00660E0B_8 *)((int)D_00B3F27C + 24));
    func_00663133((S_00663133_8 *)((int)D_00B3F27C + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00B3F27C + 24));
    D_0088DD30 = D_0088DD40[local_8a->f00];
    func_00662E1F(0, 0, 0);
    func_00666D40();
    D_00BEC990 = func_00505251((S_00505251_8 *)&D_0088DD30, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f04 += local_8a->f0C;
        local_8a->f06 += local_8a->f0E;
        if (local_8a->f06 > 0) {
            local_8a->f00 = 0xffff;
        } else {
            local_8a->f08 += local_8a->f10;
            local_8a->f0C = local_8a->f0C * 0xf00 >> 12;
            local_8a->f0E = (local_8a->f0E * 0xf00 >> 12) + 50;
            local_8a->f10 = local_8a->f10 * 0xf00 >> 12;
            local_8a->f14 += 8;
            local_8a->f15 += 16;
            local_8a->f16 += 32;
        }
    }
}

/* @draft 0x00505251 ff7 func_00505251 */
S_0044246C_m50 *func_00505251(S_00505251_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_00505251_m48 *local_48j;
    int unused_44c;
    S_00505251_m40 *local_40i;
    int local_3Ci;
    S_00505251_m38 *local_38f;
    S_00505251_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_00505251_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_00505251_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_00505251_m40 *)func_00666D07();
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
                *(int *)((char *)local_40i + 12) = local_38f->f08;
                *(s16 *)((char *)local_40i + 20) = local_38f->f0C;
                *(s16 *)((char *)local_40i + 28) = *(s16 *)((char *)local_38f + 14);
                local_40i->f16 = local_10o;
                if (D_0099E20C != 2) {
                    local_40i->f0C >>= 1;
                    local_40i->f0D >>= 1;
                    local_40i->f14 >>= 1;
                    local_40i->f15 >>= 1;
                    local_40i->f1C >>= 1;
                    local_40i->f1D >>= 1;
                }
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
    local_48j = (S_00505251_m48 *)local_40i;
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
                *(int *)((char *)local_48j + 12) = local_38f->f08;
                *(s16 *)((char *)local_48j + 20) = local_38f->f0C;
                *(s16 *)((char *)local_48j + 28) = *(s16 *)((char *)local_38f + 14);
                *(s16 *)((char *)local_48j + 36) = local_38f->f10;
                local_48j->f16 = local_10o;
                if (D_0099E20C != 2) {
                    local_48j->f0C >>= 1;
                    local_48j->f0D >>= 1;
                    local_48j->f14 >>= 1;
                    local_48j->f15 >>= 1;
                    local_48j->f1C >>= 1;
                    local_48j->f1D >>= 1;
                    local_48j->f24 >>= 1;
                    local_48j->f25 >>= 1;
                }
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
    local_28b = (S_00505251_m28 *)local_48j;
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
    local_34 = (S_00505251_m34 *)local_28b;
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

/* @draft 0x00505B33 ff7 func_00505B33 */
void func_00505B33(void)
{
    int local_18;
    int local_14g;
    S_0050473A_m1C *local_10e;
    int local_Cg;
    S_00505B33_m8 *local_8g;
    int local_4i;

    local_8g = (S_00505B33_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_Cg = 0; local_Cg < 4; local_Cg++) {
        local_10e = func_00504A28((int)func_00505C61);
        local_4i = rand() & 0x7ff;
        local_10e->f04 = func_00661FBD(local_4i) * 0xbb8 >> 12;
        if (0) {
            local_14g = -1000;
        } else {
            local_14g = rand() % 0x1388 - 0x1770;
        }
        local_10e->f06 = local_14g;
        local_10e->f08 = (func_00661FF8(local_4i) * 0x5dc >> 12) - 500;
        if (0) {
            local_18 = 0x4000;
        } else {
            local_18 = rand() % 0x3000 + 0x1000;
        }
        local_10e->f14 = *(u16 *)&local_18;
    }
    local_8g->f02++;
    if (local_8g->f02 >= 45) {
        local_8g->f00 = 0xffff;
    }
}

/* @draft 0x00505C61 ff7 func_00505C61 */
void func_00505C61(S_00505C61_8 *arg0)
{
    func_00504B84((P_009E5084 *)((int)arg0 + 4), arg0->f02, arg0->f14);
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 >= D_00B3F23C) {
            arg0->f00 = 0xffff;
        } else {
            arg0->f06 += 130;
        }
    }
}

/* @draft 0x00505CCF ff7 func_00505CCF */
void func_00505CCF(void)
{
    s16 local_8a;
    S_00505CCF_m4 *local_4i;

    local_4i = (S_00505CCF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        *(int *)&local_8a = (local_4i->f02 << 12) / 10;
        *(int *)&local_8a = (0x1000 - *(int *)&local_8a) * 40 >> 12;
        if (local_4i->f02 & 1) {
            D_00BE380A += local_8a;
            D_00BEC852 += local_8a;
        } else {
            D_00BE380A -= local_8a;
            D_00BEC852 -= local_8a;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00505D9E ff7 func_00505D9E */
void func_00505D9E(void)
{
    S_00505D9E_m4 *local_4i;

    local_4i = (S_00505D9E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00504B84((P_009E5084 *)((int)local_4i + 4), local_4i->f02, local_4i->f18);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00B3F23C) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
            local_4i->f0C = local_4i->f0C * 0xf00 >> 12;
            local_4i->f10 = local_4i->f10 * 0xf00 >> 12;
        }
    }
}

/* @draft 0x00505E7E ff7 func_00505E7E */
void func_00505E7E(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_0050473A_m1C *local_10c;
    int local_Ch;
    S_00505E7E_m8 *local_8g;
    int unused_4m;

    local_8g = (S_00505E7E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3CD40 & 1)) {
        D_00B3CD40 |= 1;
        D_00B3F274 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    if (!local_8g->f02) {
        for (local_Ch = 0; local_Ch < 3; local_Ch++) {
            D_00B40F10[local_Ch] = 0;
        }
    }
    for (local_Ch = 0; local_Ch < 3; local_Ch++) {
        if (!D_00B40F10[local_Ch]--) {
            if (0) {
                local_14e = 0x700;
            } else {
                local_14e = rand() % 0x600 + 256;
            }
            D_00B3F248[local_Ch] = *(u16 *)&local_14e;
            if (0) {
                local_18g = 5;
            } else {
                local_18g = rand() % 3 + 2;
            }
            D_00B40F10[local_Ch] = local_18g;
            if (0) {
                local_1Cl = 400;
            } else {
                local_1Cl = rand() % 300 + 100;
            }
            D_00B3F230[local_Ch] = local_1Cl;
        }
        D_00B3F274->f00 = 0;
        D_00B3F274->f02 = D_00B3F248[local_Ch];
        D_00B3F274->f04 = 0xfee0;
        func_00662598((P_009E5084 *)D_00B3F274, (S_005D2B8F_C *)((int)D_00B3F274 + 8));
        local_10c = func_00504A28((int)func_00506175);
        D_00B3F274->f00 = 0xfed4;
        D_00B3F274->f02 = 0;
        D_00B3F274->f04 = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00B3F274 + 8), (P_009E5084 *)D_00B3F274, D_00B3F274);
        local_10c->f04 = D_00B3F274->f00 + D_0088DD60;
        local_10c->f06 = D_00B3F274->f02 + D_0088DD62;
        local_10c->f08 = D_00B3F274->f04 + D_0088DD64;
        D_00B3F274->f00 = -D_00B3F230[local_Ch];
        D_00B3F274->f02 = 0;
        D_00B3F274->f04 = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00B3F274 + 8), (P_009E5084 *)D_00B3F274, (P_00BADF18 *)((int)local_10c + 12));
        if (0) {
            local_20k = 0x1800;
        } else {
            local_20k = rand() % 0x800 + 0x1000;
        }
        local_10c->f14 = local_20k;
    }
    local_8g->f02++;
    if (local_8g->f02 >= 5) {
        local_8g->f00 = 0xffff;
    }
}

/* @draft 0x00506175 ff7 func_00506175 */
void func_00506175(S_00506175_8 *arg0)
{
    D_0088DD50 = func_00688985(2, D_00B40F24);
    D_0088DD54 = func_00688945(2, D_00B40F24);
    func_00504C07((P_009E5084 *)((int)arg0 + 4), arg0->f14, 0);
    D_0088DD5C = arg0->f02 * D_00B3F23C / 10 | 0x8000;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088DD50, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 >= 10) {
            arg0->f00 = 0xffff;
        } else {
            arg0->f04 += arg0->f0C;
            arg0->f06 += arg0->f0E;
            arg0->f08 += arg0->f10;
            arg0->f0C = arg0->f0C * 0xe00 >> 12;
            arg0->f0E = arg0->f0E * 0xe00 >> 12;
            arg0->f10 = arg0->f10 * 0xe00 >> 12;
        }
    }
}

/* @draft 0x005062C0 ff7 func_005062C0 */
void func_005062C0(void)
{
    S_005062C0_m14 *local_14i;
    int local_10d;
    S_005062C0_mC *local_Cf;
    int unused_8m;
    int local_4i;

    local_Cf = (S_005062C0_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B40EE0 & 1)) {
        D_00B40EE0 |= 1;
        D_00B40F18 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        D_00B40F18->f00 = 0;
        D_00B40F18->f02 = local_Cf->f08;
        D_00B40F18->f04 = 0;
        func_00662598((P_009E5084 *)D_00B40F18, (S_005D2B8F_C *)((int)D_00B40F18 + 16));
        for (local_10d = 0; local_10d < 2; local_10d++) {
            D_00B40F18->f08 = func_00661FBD(local_Cf->f04) * 0xbb8 >> 12;
            D_00B40F18->f0A = 0;
            D_00B40F18->f0C = (func_00661FF8(local_Cf->f04) * 1000 >> 12) + (local_Cf->f18 * func_00661FF8(local_Cf->f06) >> 12);
            func_006617FF((S_005D2B8F_C *)((int)D_00B40F18 + 16), (P_009E5084 *)((int)D_00B40F18 + 8), (P_00BADF18 *)((int)D_00B40F18 + 8));
            D_00B40F18->f0C += 0x1388;
            local_Cf->f04 += local_Cf->f0C;
            local_Cf->f06 += local_Cf->f0E;
            D_00B40F18->f00 = func_00661FBD(local_Cf->f04) * 0xbb8 >> 12;
            D_00B40F18->f02 = 0;
            D_00B40F18->f04 = (func_00661FF8(local_Cf->f04) * 1000 >> 12) + (local_Cf->f18 * func_00661FF8(local_Cf->f06) >> 12);
            func_006617FF((S_005D2B8F_C *)((int)D_00B40F18 + 16), (P_009E5084 *)D_00B40F18, D_00B40F18);
            D_00B40F18->f04 += 0x1388;
            local_14i = (S_005062C0_m14 *)(func_005BEBC0((int)func_00506637) * 32 + (int)&D_00BECDC8[0].f00);
            local_14i->f00 = local_Cf->f00;
            local_14i->f02 = 1 - local_10d;
            if (local_Cf->f02 < 10) {
                local_14i->f1C = 0;
                local_14i->f1E = 0;
            } else {
                local_4i = local_10d + local_Cf->f02 * 2 + (-20);
                local_14i->f1E = (local_4i << 12) / 10;
                local_4i++;
                local_14i->f1C = (local_4i << 12) / 10;
            }
            *(Block8 *)((char *)local_14i + 4) = *(Block8 *)D_00B40F18;
            *(Block8 *)((char *)local_14i + 12) = *(Block8 *)((char *)D_00B40F18 + 8);
            local_14i = (S_005062C0_m14 *)(func_005BEBC0((int)func_0050692A) * 32 + (int)&D_00BECDC8[0].f00);
            local_14i->f00 = local_Cf->f02;
            *(Block8 *)((char *)local_14i + 4) = *(Block8 *)D_00B40F18;
            *(Block8 *)((char *)local_14i + 12) = *(Block8 *)((char *)D_00B40F18 + 8);
        }
        local_Cf->f02++;
        if (local_Cf->f02 >= 15) {
            local_Cf->f00 = 0xffff;
        }
    }
}

/* @draft 0x00506637 ff7 func_00506637 */
void func_00506637(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_00506637_m10 *local_10c;
    int unused_Cl;
    int local_8g;
    int local_4i;

    local_10c = (S_00506637_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3F224 & 1)) {
        D_00B3F224 |= 1;
        D_00B3FC18 = func_00660AC0(0);
    }
    D_00B3FC10 = (P_00B3FC10 *)func_00666D07();
    *(u8 *)((char *)D_00B3FC10 + 7) |= 2;
    func_00663133((S_00663133_8 *)D_00B3F280);
    func_006631C7((S_00660E0B_8 *)D_00B3F280);
    func_00666D40();
    func_00667651((P_00A9D7E0 *)((int)D_0088DD68 + local_10c->f00 * 8), (P_00A488B4 *)((int)local_10c + 4), (P_00A488B4 *)((int)local_10c + 12), (int)D_00B3FC18 + 4, (int *)((int)D_00B3FC18 + 8));
    if (!(D_00B3FC18->f08 & 0x60000)) {
        local_14e = (local_10c->f02 << 12) / 6;
        local_4i = local_10c->f1C + ((0x1000 - local_10c->f1C) * local_14e >> 12);
        local_14e = (local_10c->f02 + 1 << 12) / 6;
        local_8g = local_10c->f1E + ((0x1000 - local_10c->f1E) * local_14e >> 12);
        local_20k = func_0050681E(local_4i);
        local_1Cl = local_20k;
        local_18g = func_0050681E(local_8g);
        D_00B3FC10->f04 = local_1Cl | 0x32000000;
        D_00B3FC10->f0C = local_20k;
        D_00B3FC10->f14 = local_18g;
        D_00B3FC10->f00 = 0x6000000;
        func_00669EEE((S_00669EEE_m64 *)D_00B3FC10);
        D_00BEC990 = (S_0044246C_m50 *)D_00B3FC10;
    }
    if (!D_00DB2454) {
        local_10c->f02 += 2;
        if (local_10c->f02 >= 6) {
            local_10c->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050681E ff7 func_0050681E */
int func_0050681E(int arg0)
{
    u8 local_Cb;
    u8 local_8;
    u8 local_4i;

    if (arg0 < 0x555) {
        arg0 *= 3;
        local_8 = (arg0 * -128 >> 12) + 128;
        local_Cb = (arg0 * -64 >> 12) + 128;
        local_4i = (0 * D_00BE3A68 >> 12) + 128;
    } else {
        arg0 -= 0x555;
        if (arg0 < 0x555) {
            arg0 *= 3;
            local_8 = arg0 * 32 >> 12;
            local_Cb = (arg0 * -64 >> 12) + 64;
            local_4i = (arg0 * -64 >> 12) + 128;
        } else {
            arg0 -= 0x555;
            if (arg0 < 0x555) {
                arg0 *= 3;
                local_8 = (arg0 * -32 >> 12) + 32;
                local_Cb = 0 * D_00BE3A68 >> 12;
                local_4i = (arg0 * -64 >> 12) + 64;
            } else {
                return 0;
            }
        }
    }
    return local_8 | local_Cb * 256 | local_4i << 16;
}

/* @draft 0x0050692A ff7 func_0050692A */
void func_0050692A(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    S_0050692A_m8 *local_8f;
    int local_4i;

    local_8f = (S_0050692A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3F22C & 1)) {
        D_00B3F22C |= 1;
        D_00B3F2A0 = (P_00A2AB88 *)func_00660AC0(0);
    }
    D_00B3F238 = (P_00B3F238 *)func_00666D07();
    *(u8 *)((char *)D_00B3F238 + 7) |= 2;
    func_00663133((S_00663133_8 *)D_00B3F280);
    func_006631C7((S_00660E0B_8 *)D_00B3F280);
    func_00666D40();
    local_4i = local_8f->f02 + local_8f->f00;
    if (local_4i < 15) {
        local_10d = 100;
        local_Cf = (int)D_00808080;
    } else {
        local_4i -= 15;
        if (local_4i < 15) {
            local_14i = (local_4i << 12) / 15;
            local_10d = (local_14i * 900 >> 12) + 100;
            local_Cf = (0 * local_4i >> 12) + 128 | ((local_14i * -128 >> 12) + 128) * 256 | (local_14i * -128 >> 12) + 128 << 16;
        } else {
            local_10d = 1000;
            local_Cf = 128;
        }
    }
    D_00B3F2A0->f10 = local_8f->f04;
    D_00B3F2A0->f00 = D_00B3F2A0->f10;
    D_00B3F2A0->f04 = local_8f->f08 - local_10d;
    D_00B3F2A0->f14 = local_8f->f08;
    D_00B3F2A0->f12 = 0;
    D_00B3F2A0->f02 = 0;
    D_00B3F2A0->f18 = local_8f->f0C;
    D_00B3F2A0->f08 = D_00B3F2A0->f18;
    D_00B3F2A0->f0C = local_8f->f10 - local_10d;
    D_00B3F2A0->f1C = local_8f->f10;
    D_00B3F2A0->f1A = 0;
    D_00B3F2A0->f0A = 0;
    func_006679A5(D_00B3F2A0, (S_006672BF_C *)((int)D_00B3F2A0 + 8), (S_006672BF_10 *)((int)D_00B3F2A0 + 16), (S_006672BF_14 *)((int)D_00B3F2A0 + 24), (int)D_00B3F2A0 + 32, (int *)((int)D_00B3F2A0 + 36));
    if (!(D_00B3F2A0->f24 & 0x60000)) {
        D_00B3F238->f00 = 0x8000000;
        D_00B3F238->f0C = 0x3a000000;
        D_00B3F238->f04 = 0x3a000000;
        D_00B3F238->f1C = local_Cf;
        D_00B3F238->f14 = local_Cf;
        func_00669EEE((S_00669EEE_m64 *)D_00B3F238);
    }
    D_00B3F2A0->f04 += local_10d;
    D_00B3F2A0->f14 += local_10d;
    D_00B3F2A0->f0C += local_10d;
    D_00B3F2A0->f1C += local_10d;
    func_006679A5(D_00B3F2A0, (S_006672BF_C *)((int)D_00B3F2A0 + 8), (S_006672BF_10 *)((int)D_00B3F2A0 + 16), (S_006672BF_14 *)((int)D_00B3F2A0 + 24), (int)D_00B3F2A0 + 32, (int *)((int)D_00B3F2A0 + 36));
    if (!(D_00B3F2A0->f24 & 0x60000)) {
        D_00B3F238->f00 = 0x8000000;
        D_00B3F238->f0C = local_Cf | 0x3a000000;
        D_00B3F238->f04 = D_00B3F238->f0C;
        D_00B3F238->f1C = 0x3a000000;
        D_00B3F238->f14 = 0x3a000000;
        func_00669EEE((S_00669EEE_m64 *)D_00B3F238);
    }
    D_00BEC990 = (S_0044246C_m50 *)D_00B3F238;
    if (!D_00DB2454) {
        local_8f->f02++;
        if (local_8f->f02 + local_8f->f00 >= 35) {
            local_8f->f00 = 0xffff;
        }
    }
}

/* @draft 0x00506CF7 ff7 func_00506CF7 */
void func_00506CF7(void)
{
    int local_10i;
    S_00506CF7_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_00506CF7_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088DD78 = func_00688905(0, D_00B40F24);
    local_8e = local_Cd->f02;
    if (local_8e < 5) {
        D_0088DD82 = 0;
    } else {
        local_8e -= 5;
        if (local_8e < 0) {
            local_10i = (local_8e << 12) / 0;
            D_0088DD82 = local_10i;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    local_10i = (local_Cd->f02 << 12) / 5;
    local_4i = (local_10i * 0x5b00 >> 12) + 0x500;
    func_00504C07((P_009E5084 *)((int)local_Cd + 4), local_4i, 0);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_0088DD78, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x00506E0D ff7 func_00506E0D */
void func_00506E0D(void)
{
    int local_18;
    int local_14g;
    S_00506E0D_m10 *local_10e;
    int local_Cg;
    S_00506E0D_m8 *local_8g;
    int local_4i;

    local_8g = (S_00506E0D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_Cg = 0; local_Cg < 3; local_Cg++) {
        local_10e = (S_00506E0D_m10 *)(func_005BEBC0((int)func_00506F8D) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = local_Cg * 0xe00 / 3 + rand() % 0x4aa + (-256);
        local_10e->f04 = func_00661FF8(local_4i) * 1000 >> 12;
        local_10e->f06 = 0;
        local_10e->f08 = (func_00661FBD(local_4i) * 1000 >> 12) + 0x1388;
        if (0) {
            local_14g = 768;
        } else {
            local_14g = rand() % 256 + 512;
        }
        local_10e->f0C = -local_14g;
        local_10e->f0E = local_4i;
        local_10e->f10 = 0;
        if (0) {
            local_18 = 0x2000;
        } else {
            local_18 = rand() % 0x1000 + 0x1000;
        }
        local_10e->f18 = local_18;
    }
    local_8g->f02++;
    if (local_8g->f02 >= 3) {
        local_8g->f00 = 0xffff;
    }
}

/* @draft 0x00506F8D ff7 func_00506F8D */
void func_00506F8D(void)
{
    int local_Cb;
    S_00506F8D_m8 *local_8;
    int local_4i;

    local_8 = (S_00506F8D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B40F20 & 1)) {
        D_00B40F20 |= 1;
        D_00B3E900 = (S_00663133_8 *)func_00660AC0(0);
    }
    D_00B3E900->f32 = 0x1000;
    D_00B3E900->f2E = 0x1000;
    local_4i = local_8->f02;
    if (local_4i < 5) {
        local_Cb = (local_4i << 12) / 5;
        D_00B3E900->f2A = local_8->f18 * local_Cb >> 12;
        D_0088DE2A = 0;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            local_Cb = (local_4i << 12) / 5;
            D_00B3E900->f2A = local_8->f18;
            D_0088DE2A = local_Cb << 12 >> 12;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)D_00B3E900);
    D_00B3E900->f12 = local_8->f04;
    D_00B3E900->f16 = local_8->f06;
    D_00B3E900->f1A = local_8->f08;
    func_00662E50((S_005D2B8F_C *)D_00B3E900, (P_00A97BB4 *)((int)D_00B3E900 + 42));
    func_00661945((S_005D2B8F_C *)D_00B3F280, (char *)D_00B3E900, (S_00660E0B_8 *)D_00B3E900);
    func_00663133(D_00B3E900);
    func_006631C7((S_00660E0B_8 *)D_00B3E900);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_00505251((S_00505251_8 *)D_0088DE20, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00507167 ff7 func_00507167 */
void func_00507167(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    S_00507167_m8 *local_8f;
    int local_4i;

    local_8f = (S_00507167_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3F220 & 1)) {
        D_00B3F220 |= 1;
        D_00B3F244 = func_00660AC0(0);
    }
    D_0088DE30 = func_00688905(1, D_00B40F24);
    local_4i = local_8f->f02;
    if (local_4i < 15) {
        D_0088DE3A = 0;
    } else {
        local_4i -= 15;
        if (local_4i < 10) {
            D_0088DE3A = (local_4i << 12) / 10;
        } else {
            local_8f->f00 = 0xffff;
            return;
        }
    }
    local_10d = (local_8f->f02 << 12) / 25;
    local_14i = local_10d;
    for (local_Cf = 0; local_Cf < 4; local_Cf++) {
        local_14i = func_00661FF8(local_14i / 4);
    }
    local_10d = (local_14i * 0x600 >> 12) + (local_10d * 0xa00 >> 12);
    D_0088DE50 = (0 * local_4i >> 12) + 0x2500;
    D_0088DE40 = D_0088DE50;
    D_0088DE48 = local_10d * 0x3500 >> 12;
    func_00661945((S_005D2B8F_C *)D_00B3F280, (char *)&D_0088DE40, (S_00660E0B_8 *)D_00B3F244);
    func_00663133((S_00663133_8 *)D_00B3F244);
    func_006631C7((S_00660E0B_8 *)D_00B3F244);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_0088DE30, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8f->f02++;
    }
}

/* @draft 0x00507333 ff7 func_00507333 */
void func_00507333(void)
{
    int local_8a;
    S_00507333_m4 *local_4i;

    local_4i = (S_00507333_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = local_4i->f02 * 256 >> 8;
    if (local_8a >= 12) {
        local_4i->f00 = 0xffff;
    } else {
        func_00663133((S_00663133_8 *)D_0088DEA0);
        func_006631C7((S_00660E0B_8 *)D_0088DEA0);
        D_0088DE90 = func_00688985(D_0088DE60[local_8a], D_00B40F24);
        D_0088DE94 = func_00688945(D_0088DE60[local_8a], D_00B40F24);
        D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088DE90, D_00BD27D8 + 0x4084, 0, D_00BEC990);
        if (!D_00DB2454) {
            local_4i->f02++;
        }
    }
}

/* @draft 0x0050740F ff7 func_0050740F */
void func_0050740F(void)
{
    S_0050740F_m8 *local_8a;
    int local_4i;

    local_8a = (S_0050740F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3E904 & 1)) {
        D_00B3E904 |= 1;
        D_00B3F1F0 = (P_00B3F1F0 *)func_00660AC0(0);
    }
    local_4i = local_8a->f02;
    if (local_4i < 8) {
        D_0088DEC4 = 128;
        D_0088DECA = 0;
        func_00666D6A(9, 4, func_00429924(D_0088DA1C));
        func_00666D6A(11, 4, func_00429924(D_0088DA20));
    } else {
        local_4i -= 8;
        if (local_4i < 6) {
            D_0088DEC4 = 136;
            D_0088DECA = (local_4i << 12) / 6;
            func_00666D6A(9, 1, func_00429924(D_0088DA24));
            func_00666D6A(11, 1, func_00429924(D_0088DA28));
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    D_00B3F1F0->f00 = local_8a->f14 * 16;
    D_00B3F1F0->f02 = local_8a->f15 * 16;
    D_00B3F1F0->f04 = local_8a->f16 * 16;
    func_0066239E(D_00B3F1F0, (S_00663133_8 *)((int)D_00B3F1F0 + 24));
    D_00B3F1F0->f2A = local_8a->f04;
    D_00B3F1F0->f2E = local_8a->f06;
    D_00B3F1F0->f32 = local_8a->f08;
    D_00B3F1F0->f10 = local_8a->f18;
    D_00B3F1F0->f0C = D_00B3F1F0->f10;
    D_00B3F1F0->f08 = D_00B3F1F0->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00B3F1F0 + 24), (P_00A97BB4 *)((int)D_00B3F1F0 + 8));
    func_00661945((S_005D2B8F_C *)D_00B3F280, (char *)((int)D_00B3F1F0 + 24), (S_00660E0B_8 *)((int)D_00B3F1F0 + 24));
    func_00663133((S_00663133_8 *)((int)D_00B3F1F0 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00B3F1F0 + 24));
    D_0088DEC0 = D_0088DED0[local_8a->f00];
    func_00662E1F(0, 0, 0);
    func_00666D40();
    D_00BEC990 = func_00505251((S_00505251_8 *)&D_0088DEC0, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f06 += local_8a->f1A - 30;
        local_8a->f1A = local_8a->f1A * 0xd00 >> 12;
        local_8a->f14 += 4;
        local_8a->f15 += 8;
        local_8a->f16 += 21;
    }
}

/* @draft 0x00507702 ff7 func_00507702 */
void func_00507702(void)
{
    S_00507702_mC *local_Cb;
    int local_8;
    S_00507702_m4 *local_4i;

    local_4i = (S_00507702_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B40F1C & 1)) {
        D_00B40F1C |= 1;
        D_00B3F1E8 = func_00660AC0(0);
    }
    local_Cb = (S_00507702_mC *)func_00666D07();
    *(u8 *)((char *)local_Cb + 7) |= 2;
    func_00663133((S_00663133_8 *)D_00B3F280);
    func_006631C7((S_00660E0B_8 *)D_00B3F280);
    func_00666D40();
    for (local_8 = 0; local_8 < 100; local_8++) {
        func_006678B3((P_00A9D7E0 *)(local_8 * 24 + (int)&D_00B3F2A8[0].f00), (P_00A488B4 *)(local_8 * 24 + (int)D_00B3F2B0), (P_00A488B4 *)(local_8 * 24 + (int)D_00B3F2B8), (int)D_00B3F1E8, (int *)((int)D_00B3F1E8 + 4));
        if (!(D_00B3F1E8->f04 & 0x60000)) {
            local_Cb->f00 = 0x4000000;
            local_Cb->f04 = 0x20000000;
            func_00669EEE((S_00669EEE_m64 *)local_Cb);
        }
    }
    D_00BEC990 = (S_0044246C_m50 *)local_Cb;
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 41) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00507848 ff7 func_00507848 */
void func_00507848(void)
{
    int local_10i;
    int local_Cd;
    S_00507848_m8 *local_8e;
    int local_4i;

    local_8e = (S_00507848_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8e->f02 >= 30 && local_8e->f02 < 40) {
            local_4i = local_8e->f02 - 30;
            local_10i = (local_4i << 12) / 10;
            if (local_8e->f02 & 1) {
                D_00BD7A56 = D_00B3F26A + (local_10i * 1000 >> 12);
            } else {
                D_00BD7A56 = D_00B3F26A - (local_10i * 1000 >> 12);
            }
        } else {
            D_00BD7A56 = D_00B3F26A;
        }
        if (local_8e->f02 < 30) {
            local_10i = (local_8e->f02 + 1 << 12) / 30;
            local_10i = 0x1000 - local_10i;
            for (local_Cd = 0; local_Cd < 2; local_Cd++) {
                local_10i = func_00661FF8(local_10i / 4);
            }
            local_10i = 0x1000 - local_10i;
            D_00BD78F2 = (local_10i * 0x800 >> 12) + 0x800;
            D_00BD7900 = 0x1000 - local_10i;
        }
        local_4i = local_8e->f02;
        if (local_4i < 40) {
            local_10i = (local_4i + 1 << 12) / 40;
            local_10i = 0x1000 - local_10i;
            for (local_Cd = 0; local_Cd < 2; local_Cd++) {
                local_10i = func_00661FF8(local_10i / 4);
            }
            local_10i = 0x1000 - local_10i;
            D_00BD7A54 = (local_10i * -0x5208 >> 12) + 0x4e20;
        } else {
            local_4i -= 40;
            if (local_4i < 5) {
                D_00BD7A54 += 200;
            } else {
                local_8e->f00 = 0xffff;
                return;
            }
        }
        local_8e->f02++;
    }
}
