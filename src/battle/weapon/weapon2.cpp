#include "game.h"

/* @draft 0x0044EB80 ff7 func_0044EB80 */
void func_0044EB80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A0EA4C) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007D8B78;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("WEAPON/WEAPON2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A0EA4C, local_18e);
        func_0073F54D(D_007D8B70);
    }
}

/* @draft 0x0044EC21 ff7 func_0044EC21 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0044EC21(int arg0, int arg1)
{
    D_00A0EA44 = 0;
    D_00A0EA42 = D_00A0EA44;
    D_00A0EA40 = D_00A0EA42;
    memset((char *)&D_009F9918, 0, 30);
    func_0044EB80();
    func_0044EC70(arg0, arg1);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0044EC70 ff7 func_0044EC70 */
void func_0044EC70(int arg0, int arg1)
{
    int unused_Cp[3];

    D_009F98E0 = arg0;
    D_009F9932 = -0x7d0;
    func_00662598((P_009E5084 *)&D_00A0EA40, (S_005D2B8F_C *)&D_009F9918);
    if (rand() & 0x100) {
        func_0044ECF0((int)D_007D8BA8, (int)&D_009F9918, arg1);
    } else {
        func_0044ECF0((int)D_007D8BA8, (int)&D_009F9918, arg1);
    }
    func_005BEBC0((int)func_0044FED3);
    D_00BEC99C = 1;
}

/* @draft 0x0044ECF0 ff7 func_0044ECF0 */
void func_0044ECF0(int arg0, int arg1, int arg2)
{
    S_0044ECF0_m4 *local_4i;

    local_4i = (S_0044ECF0_m4 *)(func_005BEBC0((int)func_0044ED30) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x0044ED30 ff7 func_0044ED30 */
void func_0044ED30(void)
{
    s16 local_130n;
    int unused_12Cn[66];
    int local_24f;
    S_0044ED30_m20 *local_20g;
    int unused_1Cb;
    P_009E5084 *local_18b;
    int local_14p;
    int local_10a;
    S_0044ED30_mC *local_Cj;
    S_0044ED30_m8 *local_8h;
    int local_4i;

    local_Cj = (S_0044ED30_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18b = (P_009E5084 *)func_00660AC0(0);
    local_20g = (S_0044ED30_m20 *)((int)local_18b + 8);
    local_8h = (S_0044ED30_m8 *)((int)local_20g + 8);
    local_24f = (int)local_8h + 16;
    if (!D_00DB2454) {
        if (!local_Cj->f02) {
            D_009F9942 = 0;
            D_009E50AA = 0;
            D_009F994C = 0xffff;
            D_009E50B4 = 0xffff;
            local_Cj->f02 = 1;
        }
        while (!D_009F9942 || !D_009E50AA) {
            local_130n = *local_Cj->f0C;
            local_Cj->f0C++;
            if (local_130n & 0x40) {
                D_009F98EC = (P_009F98EC *)&D_009F9940;
                D_009F9910 = (P_009F9910 *)&D_009E50A8;
            } else {
                D_009F98EC = (P_009F98EC *)&D_009E50A8;
                D_009F9910 = (P_009F9910 *)&D_009F9940;
            }
            D_009F98EC->f00 = local_130n & ~0xc0;
            switch ((u32)D_009F98EC->f00) {
            case 0:
                D_009F98EC->f02 = func_0044FCE2((int *)((int)local_Cj + 12));
                break;
            case 1:
                D_009F98EC->f10 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_009F98EC->f12 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_009F98EC->f14 = *local_Cj->f0C;
                local_Cj->f0C++;
                break;
            case 2:
                D_009F98EC->f02 = func_0044FCE2((int *)((int)local_Cj + 12));
                D_009F98EC->f20 = (*local_Cj->f0C - D_009F98EC->f10) / D_009F98EC->f02;
                local_Cj->f0C++;
                D_009F98EC->f22 = (*local_Cj->f0C - D_009F98EC->f12) / D_009F98EC->f02;
                local_Cj->f0C++;
                D_009F98EC->f24 = (*local_Cj->f0C - D_009F98EC->f14) / D_009F98EC->f02;
                local_Cj->f0C++;
                break;
            case 3:
                local_18b->f00 = D_009F9910->f10 - D_009F98EC->f10;
                local_18b->f02 = D_009F9910->f12 - D_009F98EC->f12;
                local_18b->f04 = D_009F9910->f14 - D_009F98EC->f14;
                D_009F98EC->f04 = func_006631F6(local_18b->f00 * local_18b->f00 + local_18b->f02 * local_18b->f02 + local_18b->f04 * local_18b->f04);
                *(Block8 *)((char *)D_009F98EC + 24) = *(Block8 *)((char *)D_009F98EC + 16);
                D_009F98EC->f02 = func_0044FCE2((int *)((int)local_Cj + 12));
                local_18b->f00 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18b->f02 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18b->f04 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_009F98EC->f20 = (local_18b->f00 - D_009F98EC->f10) / D_009F98EC->f02;
                D_009F98EC->f22 = (local_18b->f02 - D_009F98EC->f12) / D_009F98EC->f02;
                D_009F98EC->f24 = (local_18b->f04 - D_009F98EC->f14) / D_009F98EC->f02;
                switch (D_009F9910->f00) {
                case 2:
                    local_20g->f00 = D_009F9910->f10 + D_009F9910->f20 * D_009F98EC->f02;
                    local_20g->f02 = D_009F9910->f12 + D_009F9910->f22 * D_009F98EC->f02;
                    local_20g->f04 = D_009F9910->f14 + D_009F9910->f24 * D_009F98EC->f02;
                    break;
                default:
                    local_20g->f00 = D_009F9910->f10;
                    local_20g->f02 = D_009F9910->f12;
                    local_20g->f04 = D_009F9910->f14;
                }
                local_18b->f00 -= local_20g->f00;
                local_18b->f02 -= local_20g->f02;
                local_18b->f04 -= local_20g->f04;
                D_009F98EC->f08 = (func_006631F6(local_18b->f00 * local_18b->f00 + local_18b->f02 * local_18b->f02 + local_18b->f04 * local_18b->f04) - D_009F98EC->f04) / D_009F98EC->f02;
                break;
            case 4:
                D_009F98EC->f02 = func_0044FCE2((int *)((int)local_Cj + 12));
                local_18b->f00 = *local_Cj->f0C - D_009F98EC->f10;
                local_Cj->f0C++;
                local_18b->f02 = *local_Cj->f0C - D_009F98EC->f12;
                local_Cj->f0C++;
                local_18b->f04 = *local_Cj->f0C - D_009F98EC->f14;
                local_Cj->f0C++;
                D_009F98EC->f18 = (local_18b->f00 - D_009F98EC->f20 * D_009F98EC->f02) * 2 / (D_009F98EC->f02 * D_009F98EC->f02);
                D_009F98EC->f1A = (local_18b->f02 - D_009F98EC->f22 * D_009F98EC->f02) * 2 / (D_009F98EC->f02 * D_009F98EC->f02);
                D_009F98EC->f1C = (local_18b->f04 - D_009F98EC->f24 * D_009F98EC->f02) * 2 / (D_009F98EC->f02 * D_009F98EC->f02);
                break;
            case 5:
                D_009F98EC->f02 = func_0044FCE2((int *)((int)local_Cj + 12));
                D_009F98EC->f28 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_009F98EC->f04 = 0;
                D_009F98EC->f08 = 0x1000 / D_009F98EC->f02;
                D_009F98EC->f18 = D_009F98EC->f10;
                D_009F98EC->f1A = D_009F98EC->f12;
                D_009F98EC->f1C = D_009F98EC->f14;
                D_009F98EC->f20 = *local_Cj->f0C - D_009F98EC->f10;
                local_Cj->f0C++;
                D_009F98EC->f22 = *local_Cj->f0C - D_009F98EC->f12;
                local_Cj->f0C++;
                D_009F98EC->f24 = *local_Cj->f0C - D_009F98EC->f14;
                local_Cj->f0C++;
                break;
            case 6:
                if (!(D_009F98EC->f0C = *local_Cj->f0C++)) {
                    D_009F98EC->f0C = local_Cj->f14;
                }
                D_009F98EC->f0E = *local_Cj->f0C;
                local_Cj->f0C++;
                func_0044FE08(D_009F98EC->f0C, D_009F98EC->f0E, (S_0044FE08_10 *)local_Cj->f10, local_18b);
                D_009F98EC->f10 -= local_18b->f00;
                D_009F98EC->f12 -= local_18b->f02;
                D_009F98EC->f14 -= local_18b->f04;
                break;
            case 7:
                func_0044FE08(D_009F98EC->f0C, D_009F98EC->f0E, (S_0044FE08_10 *)local_Cj->f10, local_18b);
                D_009F98EC->f10 += local_18b->f00;
                D_009F98EC->f12 += local_18b->f02;
                D_009F98EC->f14 += local_18b->f04;
                D_009F98EC->f0C = 0xffff;
                break;
            case 9:
                D_009F98EC->f02 = func_0044FCE2((int *)((int)local_Cj + 12));
                break;
            case 8:
                D_00BF762C = *local_Cj->f0C;
                local_Cj->f0C++;
                break;
            default:
                local_Cj->f00 = 0xffff;
                return;
            }
        }
        D_009F98EC = (P_009F98EC *)&D_009F9940;
        D_009F9910 = (P_009F9910 *)&D_009E50A8;
        for (local_14p = 0; local_14p < 2; local_14p++) {
            switch ((u32)D_009F98EC->f00) {
            case 0:
                break;
            case 4:
                D_009F98EC->f20 += D_009F98EC->f18;
                D_009F98EC->f22 += D_009F98EC->f1A;
                D_009F98EC->f24 += D_009F98EC->f1C;
            case 2:
                D_009F98EC->f10 += D_009F98EC->f20;
                D_009F98EC->f12 += D_009F98EC->f22;
                D_009F98EC->f14 += D_009F98EC->f24;
                break;
            case 3:
                D_009F98EC->f18 += D_009F98EC->f20;
                D_009F98EC->f1A += D_009F98EC->f22;
                D_009F98EC->f1C += D_009F98EC->f24;
                D_009F98EC->f04 += D_009F98EC->f08;
                *(int *)local_8h = D_009F9910->f10 - D_009F98EC->f18;
                *(int *)((char *)local_8h + 4) = D_009F9910->f12 - D_009F98EC->f1A;
                *(int *)((char *)local_8h + 8) = D_009F9910->f14 - D_009F98EC->f1C;
                func_00663433((P_00A21A58 *)local_8h, local_18b);
                D_009F98EC->f10 = D_009F9910->f10 - (local_18b->f00 * D_009F98EC->f04 >> 12);
                D_009F98EC->f12 = D_009F9910->f12 - (local_18b->f02 * D_009F98EC->f04 >> 12);
                D_009F98EC->f14 = D_009F9910->f14 - (local_18b->f04 * D_009F98EC->f04 >> 12);
                break;
            case 5:
                D_009F98EC->f04 += D_009F98EC->f08;
                local_4i = D_009F98EC->f04;
                local_4i = func_0044FD1C(local_4i, D_009F98EC->f28);
                D_009F98EC->f10 = D_009F98EC->f18 + (D_009F98EC->f20 * local_4i >> 12);
                D_009F98EC->f12 = D_009F98EC->f1A + (D_009F98EC->f22 * local_4i >> 12);
                D_009F98EC->f14 = D_009F98EC->f1C + (D_009F98EC->f24 * local_4i >> 12);
            }
            D_009F98EC->f02--;
            D_009F98EC = (P_009F98EC *)&D_009E50A8;
            D_009F9910 = (P_009F9910 *)&D_009F9940;
        }
    }
    if (local_Cj->f10) {
        if (D_009F9940 != 9) {
            func_00663133(local_Cj->f10);
            func_006631C7((S_00660E0B_8 *)local_Cj->f10);
            if (D_009F994C == -1) {
                func_0066298C((P_009E5084 *)&D_009F9950, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            } else {
                func_0044FE08(D_009F994C, D_009F994E, (S_0044FE08_10 *)local_Cj->f10, local_18b);
                local_18b->f00 += D_009F9950;
                local_18b->f02 += D_009F9952;
                local_18b->f04 += D_009F9954;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
                func_0066298C(local_18b, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            }
            D_00BE3808 = local_8h->f00;
            D_00BE380A = local_8h->f04;
            D_00BE380C = local_8h->f08;
        }
        if (D_009E50A8 != 9) {
            if (D_009E50B4 == -1) {
                func_0066298C((P_009E5084 *)&D_009E50B8, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            } else {
                func_0044FE08(D_009E50B4, D_009E50B6, (S_0044FE08_10 *)local_Cj->f10, local_18b);
                local_18b->f00 += D_009E50B8;
                local_18b->f02 += D_009E50BA;
                local_18b->f04 += D_009E50BC;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
                func_0066298C(local_18b, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            }
            D_00BEC850 = local_8h->f00;
            D_00BEC852 = local_8h->f04;
            D_00BEC854 = local_8h->f08;
        }
    } else {
        if (D_009F9940 != 9) {
            *(int *)&D_00BE3808 = D_009F9950;
            *(int *)&D_00BE380C = D_009F9954;
        }
        if (D_009E50A8 != 9) {
            *(int *)&D_00BEC850 = D_009E50B8;
            *(int *)&D_00BEC854 = D_009E50BC;
        }
    }
}

/* @draft 0x0044FCE2 ff7 func_0044FCE2 */
s16 func_0044FCE2(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_009E5086[-local_4i];
    }
    return local_4i;
}

/* @draft 0x0044FD1C ff7 func_0044FD1C */
int func_0044FD1C(int arg0, int arg1)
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
    } else if (arg1 < 0) {
        arg1 = -arg1;
        local_8 = arg1 >> 8;
        arg0 = 0x1000 - arg0;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
    } else {
        return arg0;
    }
    local_8 = (arg1 & 0xff) + 1;
    arg0 = arg0 * local_8 + local_Cb * (256 - local_8) >> 8;
    return arg0;
}

/* @draft 0x0044FE08 ff7 func_0044FE08 */
void func_0044FE08(int arg0, int arg1, S_0044FE08_10 *arg2, P_009E5084 *arg3)
{
    int local_20m[8];

    if (arg1 != -1) {
        func_005D2D70(arg0, arg1, (P_00BADF18 *)arg3);
    } else {
        arg3->f00 = D_00BD2828[arg0].f166;
        arg3->f02 = D_00BD2828[arg0].f168;
        arg3->f04 = D_00BD2828[arg0].f16A;
    }
    arg3->f00 -= arg2->f12;
    arg3->f02 -= arg2->f16;
    arg3->f04 -= arg2->f1A;
    func_00663251((int)arg2, (S_00663133_8 *)(int)local_20m);
    func_006617FF((S_005D2B8F_C *)(int)local_20m, arg3, (P_00BADF18 *)arg3);
}

/* @draft 0x0044FED3 ff7 func_0044FED3 */
void func_0044FED3(void)
{
    int unused_Cj;
    S_0044FED3_m8 *local_8;
    int local_4i;

    local_8 = (S_0044FED3_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_009F9918, (S_00660E0B_8 *)D_009F98F0);
    if (D_00DB2454) {
    } else {
        local_4i = local_8->f02;
        if (local_4i < 5) {
        } else {
            local_4i -= 5;
            if (local_4i < 30) {
                if (!local_4i) {
                    func_005BEBC0((int)func_0045002D);
                    func_005BEBC0((int)func_00450EB2);
                    func_005BEBC0((int)func_00450909);
                    func_005BFCAE(7, 0, 0, (int)func_0045185A);
                    func_005BEBC0((int)func_004512F1);
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 30;
                if (local_4i < 60) {
                } else {
                    local_4i -= 60;
                    if (local_4i < 30) {
                    } else {
                        D_00BEC99C = 0;
                        local_8->f00 = 0xffff;
                        if (D_007D8BA0 >= 0) {
                            func_00429868(D_007D8BA0);
                            D_007D8BA0 = -1;
                        }
                        func_0073BF7B(261, 15);
                        func_0073BF7B(383, 15);
                        func_0073BF7B(638, 15);
                    }
                }
            }
        }
        local_8->f02++;
    }
}

/* @draft 0x0045002D ff7 func_0045002D */
void func_0045002D(void)
{
    int local_1Ck;
    int unused_18a[2];
    int local_10e;
    int local_Cg;
    S_0045002D_m8 *local_8g;
    int local_4i;

    local_8g = (S_0045002D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A0EA34 & 1)) {
        D_00A0EA34 |= 1;
        D_009F98E8 = func_00660AC0(0);
    }
    if (!local_8g->f02) {
        func_004501E6();
        func_004503E6();
        local_8g->f02++;
    } else {
        local_4i = local_8g->f02;
        if (local_4i < 30) {
            local_10e = (local_4i << 12) / 30;
            D_009E50A0 = local_10e;
            local_10e = func_0044FD1C(local_10e, 0x3ff);
            local_1Ck = (0 * local_4i >> 12) + 128;
            local_Cg = (local_10e * -80 >> 12) + 128;
            func_00450821(local_10e * 1000 >> 12, local_Cg, local_1Ck);
        } else {
            local_4i -= 30;
            if (local_4i < 60) {
                D_009E50A0 = 0x1000;
            } else {
                local_4i -= 60;
                if (local_4i < 30) {
                    local_10e = (30 - local_4i << 12) / 30;
                    D_009E50A0 = local_10e;
                    local_10e = func_0044FD1C(local_10e, 0);
                    local_1Ck = (0 * local_4i >> 12) + 128;
                    local_Cg = (local_10e * -80 >> 12) + 128;
                    func_00450821(local_10e * 1000 >> 12, local_Cg, local_1Ck);
                } else {
                    local_8g->f00 = 0xffff;
                    return;
                }
            }
        }
        if (!D_00DB2454) {
            local_8g->f02++;
        }
    }
}

/* @draft 0x004501E6 ff7 func_004501E6 */
void func_004501E6(void)
{
    int local_20m[8];

    if (D_0099E20C == 2) {
        D_007D8C40 = D_0099C3FC;
        D_007D8C42 = D_0099C400;
        D_007D8C44 = 128;
        D_007D8C46 = 255;
    } else {
        D_007D8C40 = D_0099C3FC;
        D_007D8C42 = D_0099C400;
        D_007D8C44 = 64;
        D_007D8C46 = 128;
    }
    D_007D8C30 = D_009F9918;
    D_007D8C20 = D_007D8C30;
    if (D_00A0EA42) {
        D_007D8C3A = D_009F9932;
    } else {
        D_007D8C3A = -D_009F9932;
    }
    func_00661945((S_005D2B8F_C *)D_007D8C00, (char *)&D_007D8C20, (S_00660E0B_8 *)(int)local_20m);
    func_004502BD((S_00663133_8 *)(int)local_20m, (S_004502BD_C *)&D_007D8C40);
}

/* @draft 0x004502BD ff7 func_004502BD */
void func_004502BD(S_00663133_8 *arg0, S_004502BD_C *arg1)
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
            local_4i->fD0 = 1;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_007D8BA0 = local_4i->f114;
        }
    }
}

/* WHAT IT DOES: Builds the mesh of the shock wave: 16 rings of 16 pieces.
 * HOW: Each piece keeps pointers to its four points and two primitives, whose texture places
 *      are the points themselves, 128 in the middle. The points stand on 17 flat circles, 256
 *      units apart, and each ring gets its colour.
 * Entry: nothing.
 * Exit: D_007D8BFC is filled and the radius D_009E50A0 is 0. */
/* @implements 0x004503E6 ff7 func_004503E6 */
void func_004503E6(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_004503E6_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    for (local_Ch = 0; local_Ch < 16; local_Ch++) {
        local_4i = local_Ch * 4;
        local_8g = local_4i + 4 < 64 ? local_4i + 4 : 63;
        for (local_14e = 0; local_14e < 16; local_14e++) {
            local_10c = (S_004503E6_m10 *)((int)D_007D8BFC + 0x880 + local_Ch * 0x1480 + local_14e * 328);
            local_10c->f00 = (int)D_007D8BFC + local_Ch * 128 + local_14e * 8;
            local_10c->f04 = (int)D_007D8BFC + local_Ch * 128 + (local_14e + 1) % 16 * 8;
            local_10c->f08 = (int)D_007D8BFC + (local_Ch + 1) * 128 + local_14e * 8;
            local_10c->f0C = (int)D_007D8BFC + (local_Ch + 1) * 128 + (local_14e + 1) % 16 * 8;
            local_18g = (local_14e << 12) / 16;
            local_20k = (local_14e + 1 << 12) / 16;
            for (local_1Cl = 0; local_1Cl < 1; local_1Cl++) {
                *(int *)((char *)local_10c + local_1Cl * 52 + 16) = 0xc000000;
                *(s16 *)((char *)local_10c + local_1Cl * 52 + 42) = 302;
            }
            for (local_1Cl = 0; local_1Cl < 1; local_1Cl++) {
                *(int *)((char *)local_10c + local_1Cl * 52 + 120) = 0xc000000;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 132) = (local_4i * func_00661FF8(local_18g) >> 11) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 133) = (local_4i * func_00661FBD(local_18g) >> 11) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 144) = (local_4i * func_00661FF8(local_20k) >> 11) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 145) = (local_4i * func_00661FBD(local_20k) >> 11) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 156) = (local_8g * func_00661FF8(local_18g) >> 11) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 157) = (local_8g * func_00661FBD(local_18g) >> 11) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 168) = (local_8g * func_00661FF8(local_20k) >> 11) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 169) = (local_8g * func_00661FBD(local_20k) >> 11) + 128;
                *(s16 *)((char *)local_10c + local_1Cl * 52 + 146) = 172;
                *(s16 *)((char *)local_10c + local_1Cl * 52 + 134) = 0x3ff0;
            }
        }
    }
    for (local_Ch = 0; local_Ch < 17; local_Ch++) {
        local_4i = local_Ch < 16 ? local_Ch * 4 * 64 : 0xfc0;
        for (local_14e = 0; local_14e < 16; local_14e++) {
            local_18g = (local_14e << 12) / 16;
            *(s16 *)((char *)D_007D8BFC + local_Ch * 128 + local_14e * 8) = local_4i * func_00661FF8(local_18g) >> 12;
            *(s16 *)((char *)D_007D8BFC + local_Ch * 128 + local_14e * 8 + 2) = 0;
            *(s16 *)((char *)D_007D8BFC + local_Ch * 128 + local_14e * 8 + 4) = -local_4i * func_00661FBD(local_18g) >> 12;
        }
        *(int *)((char *)D_007D8BFC + local_Ch * 4 + 0x15080) = 0x3c808080;
    }
    D_009E50A0 = 0;
}

/* @draft 0x00450821 ff7 func_00450821 */
void func_00450821(int arg0, int arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_8f = (arg0 << 12) / 1000;
    for (local_Cf = 0; local_Cf < 16; local_Cf++) {
        local_14i = (local_Cf << 12) / 15;
        local_14i = func_0044FD1C(local_14i, -0x3ff);
        for (local_10d = 0; local_10d < 16; local_10d++) {
            *(s16 *)((char *)D_007D8BFC + local_Cf * 128 + local_10d * 8 + 2) = arg0 * (0x1000 - local_14i) >> 12;
        }
        local_4i = arg1 + ((arg2 - arg1) * (local_8f * local_14i >> 12) >> 12);
        *(int *)((char *)D_007D8BFC + local_Cf * 4 + 0x15080) = local_4i | 0x3c000000 | local_4i * 256 | local_4i << 16;
    }
}

/* @draft 0x00450909 ff7 func_00450909 */
void func_00450909(void)
{
    S_00450909_m4 *local_4i;

    local_4i = (S_00450909_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4i->f02 < 120) {
        func_00450966((int)D_009F98F0);
    } else {
        local_4i->f00 = 0xffff;
        return;
    }
    if (!D_00DB2454) {
        local_4i->f02++;
    }
}

/* WHAT IT DOES: Draws the shock wave with the texture D_007D8BA0.
 * HOW: The matrix is copied and stretched by the radius D_009E50A0. Each piece is projected,
 *      takes its texture place from its own points, scaled by the radius, and the colours of
 *      its ring. Outside of screen mode 2 the texture place is halved.
 * Entry: the matrix of the wave.
 * Exit: nothing. */
/* @implements 0x00450966 ff7 func_00450966 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00450966(int arg0)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    S_00450966_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    if (!(D_009F9938 & 1)) {
        D_009F9938 |= 1;
        D_009F98DC = func_00660AC0(0);
    }
    D_009F98DC->f4A = D_009E50A0;
    D_009F98DC->f46 = D_009E50A0;
    D_009F98DC->f42 = D_009E50A0;
    *(Block30 *)((int)D_009F98DC + 36) = *(Block30 *)arg0;
    func_00662E50((S_005D2B8F_C *)((int)D_009F98DC + 36), (P_00A97BB4 *)((int)D_009F98DC + 66));
    func_00663133((S_00663133_8 *)((int)D_009F98DC + 36));
    func_006631C7((S_00660E0B_8 *)((int)D_009F98DC + 36));
    func_00666D40();
    for (local_Ch = 0; local_Ch < 16; local_Ch++) {
        local_4i = local_Ch * 4;
        local_8g = local_4i + 4 < 64 ? local_4i + 4 : 63;
        for (local_14d = 0; local_14d < 16; local_14d++) {
            local_10c = (S_00450966_m10 *)((int)D_007D8BFC + 0x880 + local_Ch * 0x1480 + local_14d * 328);
            D_009F98DC->f18 = func_0066767F(local_10c->f00, local_10c->f04, local_10c->f08, local_10c->f0C, (int)D_009F98DC + 28, (int *)((int)D_009F98DC + 32));
            if (!((int)D_009F98DC->f20 & 0x60000)) {
                local_18f = (local_14d << 12) / 16;
                local_1Ck = (local_14d + 1 << 12) / 16;
                *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 28) = ((local_4i * func_00661FF8(local_18f) >> 12) * D_009E50A0 >> 12) + 64;
                *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 29) = ((local_4i * func_00661FBD(local_18f) >> 11) * D_009E50A0 >> 12) + 128;
                *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 40) = ((local_4i * func_00661FF8(local_1Ck) >> 12) * D_009E50A0 >> 12) + 64;
                *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 41) = ((local_4i * func_00661FBD(local_1Ck) >> 11) * D_009E50A0 >> 12) + 128;
                *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 52) = ((local_8g * func_00661FF8(local_18f) >> 12) * D_009E50A0 >> 12) + 64;
                *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 53) = ((local_8g * func_00661FBD(local_18f) >> 11) * D_009E50A0 >> 12) + 128;
                *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 64) = ((local_8g * func_00661FF8(local_1Ck) >> 12) * D_009E50A0 >> 12) + 64;
                *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 65) = ((local_8g * func_00661FBD(local_1Ck) >> 11) * D_009E50A0 >> 12) + 128;
                if (D_0099E20C != 2) {
                    *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 28) >>= 1;
                    *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 29) >>= 1;
                    *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 40) >>= 1;
                    *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 41) >>= 1;
                    *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 52) >>= 1;
                    *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 53) >>= 1;
                    *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 64) >>= 1;
                    *(u8 *)((char *)local_10c + D_00A0EA50 * 52 + 65) >>= 1;
                }
                *(int *)((char *)local_10c + D_00A0EA50 * 52 + 32) = *(int *)((char *)D_007D8BFC + local_Ch * 4 + 0x15080);
                *(int *)((char *)local_10c + D_00A0EA50 * 52 + 20) = *(int *)((char *)local_10c + D_00A0EA50 * 52 + 32);
                *(int *)((char *)local_10c + D_00A0EA50 * 52 + 56) = *(int *)((char *)D_007D8BFC + local_Ch * 4 + 0x15084);
                *(int *)((char *)local_10c + D_00A0EA50 * 52 + 44) = *(int *)((char *)local_10c + D_00A0EA50 * 52 + 56);
                func_00666D6A(15, 4, func_00429924(D_007D8BA0));
                func_00666D6A(15, 1, func_00429924(D_007D8BA0));
                func_00669EEE((S_00669EEE_m64 *)((int)local_10c + D_00A0EA50 * 52 + 16));
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00450EB2 ff7 func_00450EB2 */
void func_00450EB2(void)
{
    int local_40k[4];
    int local_30i[2];
    int local_28g[2];
    int unused_20o[2];
    int local_18b;
    int unused_14[2];
    int local_Ci;
    S_00450EB2_m8 *local_8h;
    int local_4i;

    local_8h = (S_00450EB2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8h->f02;
    if (local_4i < 30) {
        local_18b = (local_4i << 12) / 30;
        local_Ci = 0x1000 - local_18b;
    } else {
        local_4i -= 30;
        if (local_4i < 60) {
            local_Ci = 0;
        } else {
            local_4i -= 60;
            if (local_4i < 30) {
                local_18b = (local_4i << 12) / 30;
                local_Ci = local_18b;
            } else {
                local_8h->f00 = 0xffff;
                return;
            }
        }
    }
    func_0066239E((P_00B3F1F0 *)D_00A0EA58, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_28g + 2) = 0;
    *(int *)((char *)local_30i + 6) = *(int *)((char *)local_28g + 2);
    *(int *)((char *)local_30i + 2) = *(int *)((char *)local_30i + 6);
    func_00661945((S_005D2B8F_C *)D_009F98F0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00451041((int)local_40k, ((local_Ci - 0x1000) * 0x800 >> 12) + 0x1000);
    D_00A0EA5A += 256;
    func_0066239E((P_00B3F1F0 *)D_00A0EA60, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_28g + 2) = 0;
    *(int *)((char *)local_30i + 6) = *(int *)((char *)local_28g + 2);
    *(int *)((char *)local_30i + 2) = *(int *)((char *)local_30i + 6);
    func_00661945((S_005D2B8F_C *)D_009F98F0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00451041((int)local_40k, ((local_Ci - 0x1000) * 0x800 >> 12) + 0x1000);
    D_00A0EA62 += 128;
    if (!D_00DB2454) {
        local_8h->f02++;
    }
}

/* WHAT IT DOES: Draws the coloured layer of the shock wave.
 * HOW: The matrix is copied and stretched by the radius D_009E50A0. Each piece is projected,
 *      and the colours of its ring are mixed with black by the strength.
 * Entry: the matrix of the wave, the strength (0x1000 is black).
 * Exit: nothing. */
/* @implements 0x00451041 ff7 func_00451041 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00451041(int arg0, int arg1)
{
    int local_Cb;
    S_00451041_m8 *local_8;
    int local_4i;

    if (!(D_009F9914 & 1)) {
        D_009F9914 |= 1;
        D_009E509C = func_00660AC0(0);
    }
    D_009E509C->f4A = D_009E50A0;
    D_009E509C->f46 = D_009E50A0;
    D_009E509C->f42 = D_009E50A0;
    *(Block30 *)((int)D_009E509C + 36) = *(Block30 *)arg0;
    func_00662E50((S_005D2B8F_C *)((int)D_009E509C + 36), (P_00A97BB4 *)((int)D_009E509C + 66));
    func_00663133((S_00663133_8 *)((int)D_009E509C + 36));
    func_006631C7((S_00660E0B_8 *)((int)D_009E509C + 36));
    func_00666D40();
    for (local_4i = 0; local_4i < 16; local_4i++) {
        for (local_Cb = 0; local_Cb < 16; local_Cb++) {
            local_8 = (S_00451041_m8 *)((int)D_007D8BFC + 0x880 + local_4i * 0x1480 + local_Cb * 328);
            D_009E509C->f18 = func_0066767F(local_8->f00, local_8->f04, local_8->f08, local_8->f0C, (int)D_009E509C + 28, (int *)((int)D_009E509C + 32));
            if (!((int)D_009E509C->f20 & 0x60000)) {
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)(local_4i * 4 + (int)D_007D8BFC + 0x15080), arg1, (P_00A76A28 *)((int)D_009E509C + 82));
                *(u8 *)((char *)D_009E509C + 85) = 62;
                *(int *)((char *)local_8 + D_00A0EA54 * 52 + 136) = D_009E509C->f52;
                *(int *)((char *)local_8 + D_00A0EA54 * 52 + 124) = *(int *)((char *)local_8 + D_00A0EA54 * 52 + 136);
                func_0066BCF7((S_0066BCF7_8 *)(local_4i * 4 + (int)D_007D8BFC + 0x15084), arg1, (P_00A76A28 *)((int)D_009E509C + 82));
                *(int *)((char *)local_8 + D_00A0EA54 * 52 + 160) = D_009E509C->f52;
                *(int *)((char *)local_8 + D_00A0EA54 * 52 + 148) = *(int *)((char *)local_8 + D_00A0EA54 * 52 + 160);
                func_00666D6A(15, 4, (S_00428FFC_mC *)func_00688945(0, D_00A0EA4C));
                func_00666D6A(15, 1, (S_00428FFC_mC *)func_00688945(1, D_00A0EA4C));
                func_00669EEE((S_00669EEE_m64 *)((int)local_8 + D_00A0EA54 * 52 + 120));
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004512F1 ff7 func_004512F1 */
void func_004512F1(void)
{
    int local_20k;
    S_004512F1_m1C *local_1Cl;
    int local_18g;
    int local_14e;
    S_004512F1_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_10c = (S_004512F1_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8g = local_10c->f02;
    if (local_8g < 30) {
        local_14e = (local_8g << 12) / 30;
        local_18g = local_14e * 768 >> 12;
    } else {
        local_8g -= 30;
        if (local_8g < 60) {
            local_18g = 768;
        } else {
            local_8g -= 60;
            if (local_8g < 30) {
                local_14e = (local_8g << 12) / 30;
                local_18g = (0x1000 - local_14e) * 768 >> 12;
            } else {
                local_10c->f00 = 0xffff;
                return;
            }
        }
    }
    D_00A0EA70 += local_18g;
    while (local_18g >= 256) {
        local_1Cl = (S_004512F1_m1C *)(func_005BEBC0((int)func_00451598) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = rand() & 0xfff;
        local_Ch = (D_009E50A0 << 12 >> 12) * (rand() & 0xfff) >> 12;
        local_1Cl->f04 = func_00661FF8(local_4i) * local_Ch >> 12;
        local_1Cl->f08 = func_00661FBD(local_4i) * local_Ch >> 12;
        local_1Cl->f06 = func_004514AF((S_004514AF_8 *)((int)local_1Cl + 4));
        if (0) {
            local_20k = 300;
        } else {
            local_20k = rand() % 100 + 200;
        }
        local_1Cl->f0E = -local_20k;
        local_18g -= 256;
    }
    local_10c->f02++;
}

/* WHAT IT DOES: Tells how high the shock wave stands at a place on the ground.
 * HOW: The distance from the middle is divided by the radius, which gives the ring and the part
 *      of the way to the next one. The height is mixed from the two rings.
 * Entry: a place (x at +0, z at +4).
 * Exit: the height, 0 outside the wave or with no wave. */
/* @implements 0x004514AF ff7 func_004514AF */
int func_004514AF(S_004514AF_8 *arg0)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    if (!D_009E50A0) {
        return 0;
    }
    local_Cf = arg0->f04 - D_009F9932;
    local_4i = func_006631F6(arg0->f00 * arg0->f00 + local_Cf * local_Cf) / 64;
    local_4i = (local_4i << 12) / D_009E50A0;
    if (local_4i / 4 < 16) {
        local_10d = *(s16 *)((char *)D_007D8BFC + (local_4i / 4) * 128 + 2);
        local_14i = *(s16 *)((char *)D_007D8BFC + (local_4i / 4 + 1) * 128 + 2);
        local_8f = (local_4i % 4 << 12) / 4;
        return local_10d + ((local_14i - local_10d) * local_8f >> 12);
    }
    return 0;
}

/* @draft 0x00451598 ff7 func_00451598 */
void func_00451598(void)
{
    S_00451598_m58 *local_58i;
    int unused_54d[2];
    float local_4Cj;
    float local_48h;
    int unused_44a[2];
    int local_3C;
    int local_38c;
    int local_34e;
    int unused_30o[2];
    int local_28b;
    int local_24c;
    int unused_20[2];
    int local_18a;
    int local_14n;
    int unused_10i;
    S_00451598_mC *local_Ck;
    int local_8i;
    int local_4i;

    local_Ck = (S_00451598_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_009F98D8 & 1)) {
        D_009F98D8 |= 1;
        D_009E5080 = (P_009E5080 *)func_00660AC0(0);
    }
    local_58i = (S_00451598_m58 *)func_00666D07();
    local_8i = local_Ck->f02;
    if (local_8i < 10) {
        local_58i->f04 = D_007D8C58;
    } else {
        local_8i -= 10;
        if (local_8i < 5) {
            local_34e = (local_8i << 12) / 5;
            func_0066BCF7((S_0066BCF7_8 *)&D_007D8C58, local_34e, (P_00A76A28 *)((int)local_58i + 4));
            *(u8 *)((char *)local_58i + 7) = 42;
        } else {
            local_Ck->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)D_009F98F0);
    func_006631C7((S_00660E0B_8 *)D_009F98F0);
    func_00666D40();
    D_009E5080->f28 = func_00662D3E((P_009E5084 *)((int)local_Ck + 4), (S_004A9F41_10 *)((int)local_58i + 8), (P_00A21A58 *)((int)D_009E5080 + 44), (int *)((int)D_009E5080 + 48));
    if (!(D_009E5080->f30 & 0x60000)) {
        local_4i = 2;
        local_58i->f00 = 0x5000000;
        local_58i->f10 = local_58i->f08;
        local_58i->f14 = local_58i->f10 + local_4i;
        local_58i->f0C = local_58i->f14;
        local_58i->f0E = local_58i->f0A;
        local_58i->f16 = local_58i->f0E + local_4i;
        local_58i->f12 = local_58i->f16;
        local_4Cj = func_00660AE7();
        local_3C = *(int *)&local_4Cj;
        local_28b = local_3C;
        local_18a = local_28b;
        local_48h = func_00660AF4();
        local_38c = *(int *)&local_48h;
        local_24c = local_38c;
        local_14n = local_24c;
        func_00666A17(local_18a, local_14n, local_3C, local_38c, local_28b, local_24c, *(int *)&local_4Cj, *(int *)&local_48h);
        func_00669EEE((S_00669EEE_m64 *)local_58i);
    }
    if (!D_00DB2454) {
        local_Ck->f02++;
        D_009E5080->f00 = 0;
        D_009E5080->f02 = 128;
        D_009E5080->f04 = 0;
        func_0066239E((P_00B3F1F0 *)D_009E5080, (S_00663133_8 *)((int)D_009E5080 + 8));
        D_009E5080->f00 = local_Ck->f04;
        D_009E5080->f02 = local_Ck->f06 + local_Ck->f0E;
        D_009E5080->f04 = local_Ck->f08;
        func_006617FF((S_005D2B8F_C *)((int)D_009E5080 + 8), (P_009E5084 *)D_009E5080, (P_00BADF18 *)((int)local_Ck + 4));
        local_Ck->f0E = local_Ck->f0E * 0xe00 >> 12;
    }
}

/* @draft 0x0045185A ff7 func_0045185A */
void func_0045185A(int arg0)
{
    if (D_00BD2828[arg0].f25 & 0x80 && (!(D_00BD2828[arg0].f25 & 4) && !(D_00BD2828[arg0].f25 & 2))) {
        *(s16 *)(D_009F98E0 & 1 << arg0 ? func_005BEBC0((int)func_00451C14) * 32 + (int)&D_00BECDC8[0].f00 : func_005BEBC0((int)func_0045190B) * 32 + (int)&D_00BECDC8[0].f00) = arg0;
    }
}

/* @draft 0x0045190B ff7 func_0045190B */
void func_0045190B(void)
{
    S_00451C14_m1C *local_10i;
    int unused_Ch;
    S_00451C14_m8 *local_8e;
    int local_4i;

    local_8e = (S_00451C14_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = (S_00451C14_m1C *)(local_8e->f00 * 0x1aec + (int)&D_00BD2828[0].f00);
    if (D_00DB2454) {
    } else if (!local_8e->f02) {
        *(Block8 *)((char *)local_8e + 4) = *(Block8 *)((char *)local_10i + 358);
        local_8e->f14 = local_10i->f25;
        local_10i->f25 |= 0x10;
        local_8e->f02++;
    } else {
        local_4i = local_8e->f02;
        if (local_4i < 120) {
            func_00451A12(local_10i, local_8e);
            if (local_4i == 119) {
                local_10i->f168 = local_8e->f06;
                local_10i->f25 = local_10i->f25 & ~0x14 | local_8e->f14 & 0x14;
            }
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
        local_8e->f02++;
    }
}

/* @draft 0x00451A12 ff7 func_00451A12 */
void func_00451A12(S_00451C14_m1C *arg0, S_00451C14_m8 *arg1)
{
    if (!(D_00A0EA48 & 1)) {
        D_00A0EA48 |= 1;
        D_009E5084 = (P_009E5084 *)func_00660AC0(0);
    }
    if (D_0099F688) {
        D_007D8C48 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_007D8C48 = 0;
    }
    arg0->f168 = arg1->f06 + func_004514AF((S_004514AF_8 *)((int)arg0 + 358));
    if (!(arg1->f14 & 0x10)) {
        D_009E5084->f04 = 0;
        D_009E5084->f02 = 0;
        D_009E5084->f00 = 0;
        func_00662598(D_009E5084, (S_005D2B8F_C *)((int)D_009E5084 + 24));
        if (arg0->f0C == -1) {
            D_009E5084->f2E = -arg1->f06;
            D_009E5084->f2A = D_009E5084->f2E;
            D_009E5084->f32 = 0;
        } else {
            D_009E5084->f2A = arg0->f19A;
            D_009E5084->f2E = -arg1->f06;
            D_009E5084->f32 = arg0->f19E + arg0->f0C;
        }
        D_009E5084->f08 = arg0->f08;
        D_009E5084->f0C = 0;
        D_009E5084->f10 = arg0->f0A;
        func_00662E50((S_005D2B8F_C *)((int)D_009E5084 + 24), (P_00A97BB4 *)((int)D_009E5084 + 8));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 320), (char *)((int)D_009E5084 + 24), (S_00660E0B_8 *)((int)D_009E5084 + 24));
        func_00663133((S_00663133_8 *)((int)D_009E5084 + 24));
        func_006631C7((S_00660E0B_8 *)((int)D_009E5084 + 24));
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007D8C48, D_00BD27D8 + 0x406c, 0, D_00BEC990);
    }
}

/* @draft 0x00451C14 ff7 func_00451C14 */
void func_00451C14(void)
{
    S_00451C14_m1C *local_1Ck;
    S_00451C14_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_00451C14_m8 *local_8g;
    int local_4i;

    local_8g = (S_00451C14_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ck = (S_00451C14_m1C *)(local_8g->f00 * 0x1aec + (int)&D_00BD2828[0].f00);
    local_18f = (S_00451C14_m18 *)(local_8g->f00 * 64 + (int)D_00BD24D8);
    if (!(D_009F98E4 & 1)) {
        D_009F98E4 |= 1;
        D_00A0EA38 = (P_00A0EA38 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else if (!local_8g->f02) {
        *(Block8 *)((char *)local_8g + 4) = *(Block8 *)((char *)local_1Ck + 358);
        *(Block8 *)((char *)local_8g + 12) = *(Block8 *)((char *)local_1Ck + 350);
        local_8g->f14 = local_1Ck->f25;
        local_1Ck->f25 |= 0x10;
        local_8g->f02++;
    } else {
        local_4i = local_8g->f02;
        if (local_4i < 90) {
            func_00451A12(local_1Ck, local_8g);
            if (local_4i < 15) {
            } else {
                local_4i -= 15;
                if (local_4i < 60) {
                    if (!local_4i) {
                        func_005C00C8(local_8g->f00);
                    }
                    local_14d = (local_4i << 12) / 60;
                    local_Ch = func_0044FD1C(local_14d, -767);
                    D_00A0EA6A += local_14d * 256 >> 12;
                    func_0066239E((P_00B3F1F0 *)D_00A0EA68, (S_00663133_8 *)((int)D_00A0EA38 + 16));
                    D_00A0EA38->f00 = local_8g->f04 * (0x1000 - local_Ch) >> 12;
                    D_00A0EA38->f02 = 0;
                    D_00A0EA38->f04 = (local_8g->f08 - D_009F9932) * (0x1000 - local_Ch) >> 12;
                    func_006617FF((S_005D2B8F_C *)((int)D_00A0EA38 + 16), (P_009E5084 *)D_00A0EA38, (P_00BADF18 *)((int)D_00A0EA38 + 8));
                    local_1Ck->f166 = D_00A0EA38->f08;
                    local_1Ck->f16A = D_00A0EA38->f0C + D_009F9932;
                    local_1Ck->f160 += 256;
                } else {
                    local_4i -= 60;
                    if (local_4i < 15) {
                        local_14d = (local_4i << 12) / 15;
                        local_1Ck->f2A = 0;
                        local_1Ck->f29 = 0;
                        local_1Ck->f28 = 0;
                        local_1Ck->f14 = local_14d;
                        for (local_10c = 0; local_10c < local_1Ck->f10; local_10c++) {
                            *(u8 *)((char *)local_1Ck + local_10c + 63) |= 8;
                        }
                        for (local_10c = 0; local_10c < local_18f->f3C; local_10c++) {
                            *(u8 *)((char *)local_18f + local_10c + 62) |= 8;
                        }
                        local_1Ck->f160 += 256;
                    }
                }
            }
        } else {
            *(Block8 *)((char *)local_1Ck + 358) = *(Block8 *)((char *)local_8g + 4);
            *(Block8 *)((char *)local_1Ck + 350) = *(Block8 *)((char *)local_8g + 12);
            local_1Ck->f25 |= 6;
            local_8g->f00 = 0xffff;
            return;
        }
        local_8g->f02++;
    }
}
