#include "game.h"

/* @draft 0x004D5620 ff7 func_004D5620 */
void func_004D5620(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B364B8) {
        local_E4o = 25;
        local_4i = (S_00428FFC_mC *)D_00825570;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/tupon", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B364B8, local_18e);
        func_0073F54D(D_00825030);
    }
}

/* @draft 0x004D56C1 ff7 func_004D56C1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_004D56C1(int arg0, int arg1)
{
    memset((char *)&D_00B364C0, 0, 30);
    D_00B364E4 = 0;
    D_00B364E2 = D_00B364E4;
    D_00B364E0 = D_00B364E2;
    D_00B2C7EC = 0;
    D_00B2C7EA = D_00B2C7EC;
    D_00B2C7E8 = D_00B2C7EA;
    D_00B2C7F4 = 0;
    D_00B2C7F2 = D_00B2C7F4;
    D_00B2C7F0 = D_00B2C7F2;
    D_00B2C7D0 = 0;
    func_004D575F(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004D575F ff7 func_004D575F */
void func_004D575F(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    s16 local_4i;

    func_004D5620();
    func_005BFE39(D_00B2C834 = arg0, (S_005BFE39_C *)(int)&local_8);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00B364E2 = 0x800;
        D_00B364DA = local_4i + 0x1b58;
    } else {
        D_00B364DA = local_4i - 0x1b58;
    }
    func_00662598((P_009E5084 *)&D_00B364E0, (S_005D2B8F_C *)&D_00B364C0);
    for (local_Cb = 0; local_Cb < 10; local_Cb++) {
        D_00B2C860[local_Cb] = D_00BD2828[local_Cb].f168;
    }
    func_004D6838();
    func_005BEBC0((int)func_004D686B);
    if (D_00B2C834 & ~D_00BEE73C) {
        D_00B2C7B8 = 15;
    } else {
        D_00B2C7B8 = 0;
    }
    func_004D587C((int)D_00825770, (int)&D_00B364C0, arg1);
    func_005BEBC0((int)func_004D6916);
    D_00BEE214 |= 8;
}

/* @draft 0x004D587C ff7 func_004D587C */
void func_004D587C(int arg0, int arg1, int arg2)
{
    S_004D587C_m4 *local_4i;

    local_4i = (S_004D587C_m4 *)(func_005BEBC0((int)func_004D58BC) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x004D58BC ff7 func_004D58BC */
void func_004D58BC(void)
{
    s16 local_124n;
    int unused_120l[64];
    S_004D58BC_m20 *local_20f;
    int local_1Cg;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_004D58BC_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_004D58BC_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_004D58BC_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00B36342 = 0;
            D_00B2C802 = 0;
            D_00B3634C = 0xffff;
            D_00B2C80C = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00B36342 || !D_00B2C802) {
            local_124n = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_124n & 0x40) {
                D_00B2C854 = (P_00B2C854 *)&D_00B36340;
                D_00B2C858 = (P_00B2C858 *)&D_00B2C800;
            } else {
                D_00B2C854 = (P_00B2C854 *)&D_00B2C800;
                D_00B2C858 = (P_00B2C858 *)&D_00B36340;
            }
            D_00B2C854->f00 = local_124n & ~0xc0;
            switch ((u32)D_00B2C854->f00) {
            case 0:
                D_00B2C854->f02 = func_004D67FE((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00B2C854->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B2C854->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B2C854->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00B2C854->f02 = func_004D67FE((int *)((int)local_Ci + 12));
                D_00B2C854->f20 = (*local_Ci->f0C - D_00B2C854->f10) / D_00B2C854->f02;
                local_Ci->f0C++;
                D_00B2C854->f22 = (*local_Ci->f0C - D_00B2C854->f12) / D_00B2C854->f02;
                local_Ci->f0C++;
                D_00B2C854->f24 = (*local_Ci->f0C - D_00B2C854->f14) / D_00B2C854->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00B2C858->f10 - D_00B2C854->f10;
                local_18e->f02 = D_00B2C858->f12 - D_00B2C854->f12;
                local_18e->f04 = D_00B2C858->f14 - D_00B2C854->f14;
                D_00B2C854->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00B2C854 + 24) = *(Block8 *)((char *)D_00B2C854 + 16);
                D_00B2C854->f02 = func_004D67FE((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B2C854->f20 = (local_18e->f00 - D_00B2C854->f10) / D_00B2C854->f02;
                D_00B2C854->f22 = (local_18e->f02 - D_00B2C854->f12) / D_00B2C854->f02;
                D_00B2C854->f24 = (local_18e->f04 - D_00B2C854->f14) / D_00B2C854->f02;
                switch (D_00B2C858->f00) {
                case 2:
                    local_20f->f00 = D_00B2C858->f10 + D_00B2C858->f20 * D_00B2C858->f02;
                    local_20f->f02 = D_00B2C858->f12 + D_00B2C858->f22 * D_00B2C858->f02;
                    local_20f->f04 = D_00B2C858->f14 + D_00B2C858->f24 * D_00B2C858->f02;
                    break;
                default:
                    local_20f->f00 = D_00B2C858->f10;
                    local_20f->f02 = D_00B2C858->f12;
                    local_20f->f04 = D_00B2C858->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00B2C854->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00B2C854->f04) / D_00B2C854->f02;
                break;
            case 4:
                D_00B2C854->f02 = func_004D67FE((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00B2C854->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00B2C854->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00B2C854->f14;
                local_Ci->f0C++;
                D_00B2C854->f18 = (local_18e->f00 - D_00B2C854->f20 * D_00B2C854->f02) * 2 / (D_00B2C854->f02 * D_00B2C854->f02);
                D_00B2C854->f1A = (local_18e->f02 - D_00B2C854->f22 * D_00B2C854->f02) * 2 / (D_00B2C854->f02 * D_00B2C854->f02);
                D_00B2C854->f1C = (local_18e->f04 - D_00B2C854->f24 * D_00B2C854->f02) * 2 / (D_00B2C854->f02 * D_00B2C854->f02);
                break;
            case 5:
                D_00B2C854->f02 = func_004D67FE((int *)((int)local_Ci + 12));
                D_00B2C854->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B2C854->f04 = 0;
                D_00B2C854->f08 = 0x1000 / D_00B2C854->f02;
                D_00B2C854->f18 = D_00B2C854->f10;
                D_00B2C854->f1A = D_00B2C854->f12;
                D_00B2C854->f1C = D_00B2C854->f14;
                D_00B2C854->f20 = *local_Ci->f0C - D_00B2C854->f10;
                local_Ci->f0C++;
                D_00B2C854->f22 = *local_Ci->f0C - D_00B2C854->f12;
                local_Ci->f0C++;
                D_00B2C854->f24 = *local_Ci->f0C - D_00B2C854->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00B2C854->f0C = *local_Ci->f0C++)) {
                    D_00B2C854->f0C = local_Ci->f14;
                }
                D_00B2C854->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00B2C854->f0C = 0xffff;
                break;
            case 8:
                D_00B2C854->f02 = func_004D67FE((int *)((int)local_Ci + 12));
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00B2C854 = (P_00B2C854 *)&D_00B36340;
        D_00B2C858 = (P_00B2C858 *)&D_00B2C800;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00B2C854->f00) {
            case 0:
                break;
            case 4:
                D_00B2C854->f20 += D_00B2C854->f18;
                D_00B2C854->f22 += D_00B2C854->f1A;
                D_00B2C854->f24 += D_00B2C854->f1C;
            case 2:
                D_00B2C854->f10 += D_00B2C854->f20;
                D_00B2C854->f12 += D_00B2C854->f22;
                D_00B2C854->f14 += D_00B2C854->f24;
                break;
            case 3:
                D_00B2C854->f18 += D_00B2C854->f20;
                D_00B2C854->f1A += D_00B2C854->f22;
                D_00B2C854->f1C += D_00B2C854->f24;
                D_00B2C854->f04 += D_00B2C854->f08;
                local_8h->f00 = D_00B2C858->f10 - D_00B2C854->f18;
                local_8h->f04 = D_00B2C858->f12 - D_00B2C854->f1A;
                local_8h->f08 = D_00B2C858->f14 - D_00B2C854->f1C;
                func_00663433(local_8h, local_18e);
                D_00B2C854->f10 = D_00B2C858->f10 - (local_18e->f00 * D_00B2C854->f04 >> 12);
                D_00B2C854->f12 = D_00B2C858->f12 - (local_18e->f02 * D_00B2C854->f04 >> 12);
                D_00B2C854->f14 = D_00B2C858->f14 - (local_18e->f04 * D_00B2C854->f04 >> 12);
                break;
            case 5:
                D_00B2C854->f04 += D_00B2C854->f08;
                local_4i = D_00B2C854->f04;
                for (local_1Cg = 0; local_1Cg < D_00B2C854->f28; local_1Cg++) {
                    local_4i = func_00661FF8(local_4i / 4);
                }
                D_00B2C854->f10 = D_00B2C854->f18 + (D_00B2C854->f20 * local_4i >> 12);
                D_00B2C854->f12 = D_00B2C854->f1A + (D_00B2C854->f22 * local_4i >> 12);
                D_00B2C854->f14 = D_00B2C854->f1C + (D_00B2C854->f24 * local_4i >> 12);
            }
            D_00B2C854->f02--;
            D_00B2C854 = (P_00B2C854 *)&D_00B2C800;
            D_00B2C858 = (P_00B2C858 *)&D_00B36340;
        }
    }
    if (local_Ci->f10) {
        if (D_00B36340 != 8) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00B3634C == -1) {
                func_0066298C((P_009E5084 *)&D_00B36350, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B36350, local_8h);
                if (D_00B3634E != -1) {
                    func_005D2D70(D_00B3634C, D_00B3634E, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B3634C].f166;
                    local_18e->f02 = D_00BD2828[D_00B3634C].f168;
                    local_18e->f04 = D_00BD2828[D_00B3634C].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00B2C800 != 8) {
            if (D_00B2C80C == -1) {
                func_0066298C((P_009E5084 *)&D_00B2C810, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B2C810, local_8h);
                if (D_00B2C80E != -1) {
                    func_005D2D70(D_00B2C80C, D_00B2C80E, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B2C80C].f166;
                    local_18e->f02 = D_00BD2828[D_00B2C80C].f168;
                    local_18e->f04 = D_00BD2828[D_00B2C80C].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00B36340 != 8) {
            *(int *)&D_00BE3808 = D_00B36350;
            *(int *)&D_00BE380C = D_00B36354;
        }
        if (D_00B2C800 != 8) {
            *(int *)&D_00BEC850 = D_00B2C810;
            *(int *)&D_00BEC854 = D_00B2C814;
        }
    }
}

/* @draft 0x004D67FE ff7 func_004D67FE */
s16 func_004D67FE(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00B2C7B6[-local_4i];
    }
    return local_4i;
}

/* @draft 0x004D6838 ff7 func_004D6838 */
void func_004D6838(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 300; local_4i++) {
        D_00B2C2D8[local_4i] = 0;
    }
}

/* @draft 0x004D686B ff7 func_004D686B */
void func_004D686B(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 300; local_Cb++) {
        if (D_00B2C2D8[local_Cb]) {
            ((int (*)(int))D_00B2C2D8[local_Cb])(local_Cb * 28 + (int)&D_00B34268[0].f00);
            if (D_00B34268[local_Cb].f00 == -1) {
                D_00B2C2D8[local_Cb] = 0;
            } else {
                local_4i++;
            }
        }
    }
    if (!local_4i && D_00BF756C <= 1) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x004D6916 ff7 func_004D6916 */
void func_004D6916(void)
{
    S_004D6916_m14 *local_14i;
    int local_10d;
    S_004FAA1C_m14 *local_Cf;
    S_004D6916_m8 *local_8f;
    int local_4i;

    local_8f = (S_004D6916_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00B364C0, (S_00660E0B_8 *)D_00B2C790);
    if (D_00DB2454) {
    } else {
        local_4i = local_8f->f02;
        if (local_4i < 5) {
            if (!local_4i) {
                func_005BEBC0((int)func_004D70E4);
                func_005BFBD5(0x1000, 5);
            }
        } else {
            local_4i -= 5;
            if (local_4i < 50) {
                if (!local_4i) {
                    local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004D7240) * 32 + (int)&D_00BECDC8[0].f00);
                    local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004D7829) * 32 + (int)&D_00BECDC8[0].f00);
                }
                if (!local_4i) {
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 50;
                if (local_4i < 10) {
                } else {
                    local_4i -= 10;
                    if (local_4i < 10) {
                        if (local_4i == 9) {
                            local_Cf = func_005BFA10(1);
                            local_Cf->f04 = 0;
                            local_Cf->f06 = 0xb1e0;
                            local_Cf->f08 = D_00B364DA;
                            local_Cf->f10 = D_00B364E2 + 0x800;
                            func_005BEBC0((int)func_004DAF7F);
                        }
                    } else {
                        local_4i -= 10;
                        if (local_4i < 15) {
                            if (!local_4i) {
                                local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004D7D1A) * 32 + (int)&D_00BECDC8[0].f00);
                                *(Block8 *)((char *)local_14i + 4) = *(Block8 *)D_00825A40;
                                *(Block8 *)((char *)local_14i + 12) = *(Block8 *)D_00825A48;
                            }
                        } else {
                            local_4i -= 15;
                            if (local_4i < 30) {
                            } else {
                                local_4i -= 30;
                                if (local_4i < 35) {
                                    if (!local_4i) {
                                        func_005BFF63(34, 64, 1);
                                    }
                                    if (local_4i == 34) {
                                        func_004D8F9F();
                                    }
                                } else {
                                    local_4i -= 35;
                                    if (local_4i < 15) {
                                        if (!local_4i) {
                                            local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004D7F4F) * 32 + (int)&D_00BECDC8[0].f00);
                                        }
                                    } else {
                                        local_4i -= 15;
                                        if (local_4i < 30) {
                                            if (!local_4i) {
                                                local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004D82E6) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_14i->f04 = rand() & 0xfff;
                                                local_14i->f06 = rand() & 0xfff;
                                                local_14i->f08 = rand() & 0xfff;
                                                local_14i->f10 = 0;
                                                local_14i->f0E = 0;
                                                local_14i->f0C = 0;
                                            }
                                            if (!local_4i) {
                                                local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004D9284) * 32 + (int)&D_00BECDC8[0].f00);
                                            }
                                        } else {
                                            local_4i -= 30;
                                            if (local_4i < 20) {
                                            } else {
                                                local_4i -= 20;
                                                if (local_4i < 30) {
                                                } else {
                                                    local_4i -= 30;
                                                    if (local_4i < 35) {
                                                        if (local_4i == 34) {
                                                            func_005BEBC0((int)func_004DA0F2);
                                                        }
                                                        if (local_4i == 30) {
                                                            func_005BEBC0((int)func_004DB1DE);
                                                        }
                                                        if (local_4i == 30) {
                                                            func_005BFF63(34, 64, 2);
                                                            func_0073BF7B(538, 0);
                                                            func_0073BF7B(539, 0);
                                                            func_0073BF7B(540, 0);
                                                        }
                                                    } else {
                                                        local_4i -= 35;
                                                        if (local_4i < 25) {
                                                            if (!local_4i) {
                                                                local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004D9FF6) * 32 + (int)&D_00BECDC8[0].f00);
                                                            }
                                                            if (local_4i == 23) {
                                                                func_005BFA10(2);
                                                            }
                                                        } else {
                                                            local_4i -= 25;
                                                            if (local_4i < 45) {
                                                                if (!local_4i) {
                                                                    local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004DA64F) * 32 + (int)&D_00BECDC8[0].f00);
                                                                    local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004DA486) * 32 + (int)&D_00BECDC8[0].f00);
                                                                    local_14i = (S_004D6916_m14 *)(func_005BEBC0((int)func_004DB0CF) * 32 + (int)&D_00BECDC8[0].f00);
                                                                }
                                                                if (!local_4i) {
                                                                    func_005BFF63(34, 64, 3);
                                                                    func_0073BF7B(541, 1);
                                                                    func_0073BF7B(542, 1);
                                                                    func_0073BF7B(543, 1);
                                                                }
                                                                if (local_4i == 10 && D_00BEE73C) {
                                                                    func_005BFCAE(D_00BEE73C, 0, 2, (int)func_004DAC96);
                                                                }
                                                            } else {
                                                                local_4i -= 45;
                                                                if (local_4i < 50) {
                                                                    if (local_4i == 25) {
                                                                        func_004D6F68(15);
                                                                    }
                                                                    if (local_4i == 49) {
                                                                        for (local_10d = 0; local_10d < 10; local_10d++) {
                                                                            if (D_00B2C834 & 1 << local_10d) {
                                                                                D_00BD2828[local_10d].f168 = D_00B2C860[local_10d];
                                                                            }
                                                                        }
                                                                        D_00BF757C = 0;
                                                                        D_00BEE214 &= 0xfb;
                                                                    }
                                                                } else {
                                                                    func_004D70BB(5);
                                                                    if (D_00B2C834 & ~D_00BEE73C) {
                                                                        for (local_10d = 0; local_10d < 10; local_10d++) {
                                                                            if (D_00B2C834 & ~D_00BEE73C & 1 << local_10d) {
                                                                                func_005C00C8(local_10d);
                                                                            }
                                                                        }
                                                                    }
                                                                    D_00BEE214 = 0;
                                                                    local_8f->f00 = 0xffff;
                                                                    if (D_00825764 >= 0) {
                                                                        func_00429868(D_00825764);
                                                                        D_00825764 = -1;
                                                                    }
                                                                    if (D_00825768 >= 0) {
                                                                        func_00429868(D_00825768);
                                                                        D_00825768 = -1;
                                                                    }
                                                                    func_0073BF7B(544, 2);
                                                                    func_0073BF7B(545, 2);
                                                                    func_0073BF7B(546, 2);
                                                                    func_0073BF7B(547, 3);
                                                                    func_0073BF7B(548, 3);
                                                                    func_0073BF7B(549, 3);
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
            }
        }
        local_8f->f02++;
    }
}

/* @draft 0x004D6F68 ff7 func_004D6F68 */
void func_004D6F68(int arg0)
{
    if (D_00B36508) {
    } else {
        D_00B36508 = (P_00B36508 *)(func_005BEBC0((int)func_004D6FB4) * 32 + (int)&D_00BECDC8[0].f00);
        D_00B36508->f04 = 0;
        D_00B36508->f0C = 0x10000 / arg0;
    }
}

/* @draft 0x004D6FB4 ff7 func_004D6FB4 */
void func_004D6FB4(void)
{
    int local_8a;
    S_004D6FB4_m4 *local_4i;

    local_4i = (S_004D6FB4_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008258C0 = D_0099C3FC;
    D_008258C2 = D_0099C400;
    D_008258C4 = D_0099C40C;
    D_008258C6 = D_0099C418;
    if (!D_00DB2454 && local_4i->f0C) {
        local_4i->f04 += local_4i->f0C;
        if (local_4i->f04 <= 0) {
            local_4i->f00 = 0xffff;
            D_00B36508 = 0;
            return;
        }
        if (local_4i->f04 > 0xffff) {
            local_4i->f04 = 0xffff;
            local_4i->f0C = 0;
        }
    }
    local_8a = (u8)(local_4i->f04 >> 8);
    D_008258BE = local_8a;
    D_008258BD = D_008258BE;
    D_008258BC = D_008258BD;
    func_006669F7(0.1f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)D_008258B8);
}

/* @draft 0x004D70BB ff7 func_004D70BB */
void func_004D70BB(int arg0)
{
    if (!D_00B36508) {
    } else {
        D_00B36508->f0C = (0 - D_00B36508->f04) / arg0;
    }
}

/* @draft 0x004D70E4 ff7 func_004D70E4 */
void func_004D70E4(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    S_004D70E4_m8 *local_8f;
    int local_4i;

    local_8f = (S_004D70E4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_8f->f02 % 16;
        local_14i = (local_4i << 12) / 16;
        local_Cf = local_8f->f02 / 16 % 6;
        local_10d = (local_Cf + 1) % 6;
        D_00BF7578 = D_008258C8[local_Cf].f00 + ((D_008258C8[local_10d].f00 - D_008258C8[local_Cf].f00) * local_14i >> 12);
        D_00BF7579 = D_008258C8[local_Cf].f01 + ((D_008258C8[local_10d].f01 - D_008258C8[local_Cf].f01) * local_14i >> 12);
        D_00BF757A = D_008258C8[local_Cf].f02 + ((D_008258C8[local_10d].f02 - D_008258C8[local_Cf].f02) * local_14i >> 12);
        local_8f->f02++;
        if (local_8f->f02 >= 405) {
            D_00BF7578 = 0;
            D_00BF7579 = 0;
            D_00BF757A = 0;
            local_8f->f00 = 0xffff;
        }
    }
}

/* @draft 0x004D7240 ff7 func_004D7240 */
void func_004D7240(void)
{
    int local_38j;
    int local_34h;
    int local_30i;
    int local_2Ci;
    int local_28g;
    S_004D7240_m24 *local_24d;
    int local_20e;
    int unused_1Cp;
    int local_18p;
    int local_14a;
    S_004D7240_m10 *local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_10n = (S_004D7240_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8h = local_10n->f02;
    if (local_8h < 60) {
        local_18p = (local_8h << 12) / 60;
        local_20e = (local_18p * 128 >> 12) + 128;
        local_28g = local_18p;
        local_14a = (local_18p * 0xc00 >> 12) + 0x400;
    } else {
        local_8h -= 60;
        if (local_8h < 25) {
            local_20e = 256;
            local_28g = 0x1000;
            local_14a = 0x1000;
        } else {
            local_10n->f00 = 0xffff;
            return;
        }
    }
    local_20e = (local_20e * local_10n->f02 & 0xff) + local_20e;
    while (local_20e >= 256) {
        local_24d = (S_004D7240_m24 *)(func_005BEBC0((int)func_004D74B9) * 32 + (int)&D_00BECDC8[0].f00);
        local_24d->f00 = local_10n->f02;
        local_4i = rand() & 0xfff;
        if (0) {
            local_2Ci = 300;
        } else {
            local_2Ci = rand() % 300;
        }
        local_Cj = local_2Ci;
        local_24d->f04 = local_Cj * func_00661FF8(local_4i) >> 12;
        if (0) {
            local_30i = -0xfa0;
        } else {
            local_30i = rand() % 0xfa0 - 0x1f40;
        }
        local_24d->f06 = local_30i * local_28g >> 12;
        local_24d->f08 = local_Cj * func_00661FBD(local_4i) >> 12;
        if (0) {
            local_34h = 50;
        } else {
            local_34h = rand() % 20 + 30;
        }
        local_24d->f0E = local_34h * local_28g >> 12;
        local_24d->f14 = rand() % 64 - 32 >> 4;
        local_24d->f15 = rand() & 0xff;
        local_24d->f16 = rand() % 64 - 32 >> 4;
        if (0) {
            local_38j = 0x900;
        } else {
            local_38j = rand() % 512 + 0x700;
        }
        local_24d->f18 = local_38j * local_14a >> 12;
        local_20e -= 256;
    }
    local_10n->f02++;
}

/* @draft 0x004D74B9 ff7 func_004D74B9 */
void func_004D74B9(void)
{
    int local_10i;
    int local_Cd;
    S_004D74B9_m8 *local_8e;
    int local_4i;

    local_8e = (S_004D74B9_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2C850 & 1)) {
        D_00B2C850 |= 1;
        D_00B2C7F8 = (P_009E5084 *)func_00660AC0(0);
    }
    D_008258E0 = func_00688905(2, D_00B364B8);
    if (local_8e->f02 + local_8e->f00 >= 90) {
        local_4i = local_8e->f02 + local_8e->f00 + (-90);
        if (local_4i >= 10) {
            local_8e->f00 = 0xffff;
            return;
        }
        local_10i = (local_4i << 12) / 10;
        D_008258EA = local_10i;
        for (local_Cd = 0; local_Cd < 3; local_Cd++) {
            local_10i = func_00661FF8(local_10i / 4);
        }
        D_00B2C7F8->f10 = local_8e->f18 * ((local_10i << 12 >> 12) + 0x1000) >> 12;
        D_00B2C7F8->f08 = D_00B2C7F8->f10;
        D_00B2C7F8->f0C = local_8e->f18;
    } else {
        local_4i = local_8e->f02;
        if (local_4i < 5) {
            local_10i = (local_4i << 12) / 5;
            D_008258EA = 0x1000 - local_10i;
        } else {
            local_4i -= 5;
            if (local_4i < 5) {
                D_008258EA = 0;
            } else {
                local_4i -= 5;
                if (local_4i < 5) {
                    local_10i = (local_4i << 12) / 5;
                    D_008258EA = local_10i;
                } else {
                    local_8e->f00 = 0xffff;
                    return;
                }
            }
        }
        local_10i = (local_8e->f02 << 12) / 15;
        D_00B2C7F8->f10 = local_8e->f18 * ((local_10i * -0x800 >> 12) + 0x1000) >> 12;
        D_00B2C7F8->f0C = D_00B2C7F8->f10;
        D_00B2C7F8->f08 = D_00B2C7F8->f0C;
    }
    D_00B2C7F8->f00 = local_8e->f14 * 16;
    D_00B2C7F8->f02 = local_8e->f15 * 16;
    D_00B2C7F8->f04 = local_8e->f16 * 16;
    func_00662598(D_00B2C7F8, (S_005D2B8F_C *)((int)D_00B2C7F8 + 24));
    func_00662E50((S_005D2B8F_C *)((int)D_00B2C7F8 + 24), (P_00A97BB4 *)((int)D_00B2C7F8 + 8));
    D_00B2C7F8->f2A = local_8e->f04;
    D_00B2C7F8->f2E = local_8e->f06;
    D_00B2C7F8->f32 = local_8e->f08;
    func_00661945((S_005D2B8F_C *)D_00B2C790, (char *)((int)D_00B2C7F8 + 24), (S_00660E0B_8 *)((int)D_00B2C7F8 + 24));
    func_00663133((S_00663133_8 *)((int)D_00B2C7F8 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00B2C7F8 + 24));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008258E0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8e->f02++;
        local_8e->f06 += local_8e->f0E;
        local_8e->f15 += 16;
    }
}

/* @draft 0x004D7829 ff7 func_004D7829 */
void func_004D7829(void)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    S_004D7829_m24 *local_24d;
    int local_20e;
    int unused_1Ca;
    int local_18c;
    int local_14a;
    S_004D7829_m10 *local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_10n = (S_004D7829_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8h = local_10n->f02;
    if (local_8h < 60) {
        local_18c = (local_8h << 12) / 60;
        local_20e = (local_18c * 48 >> 12) + 16;
        local_28f = local_18c;
        local_14a = (local_18c * 0xc00 >> 12) + 0x400;
    } else {
        local_8h -= 60;
        if (local_8h < 25) {
            local_20e = 64;
            local_28f = 0x1000;
            local_14a = 0x1000;
        } else {
            local_10n->f00 = 0xffff;
            return;
        }
    }
    local_20e = (local_20e * local_10n->f02 & 0xff) + local_20e;
    while (local_20e >= 256) {
        local_24d = (S_004D7829_m24 *)(func_005BEBC0((int)func_004D7A40) * 32 + (int)&D_00BECDC8[0].f00);
        local_24d->f00 = local_10n->f02;
        local_4i = rand() & 0xfff;
        if (0) {
            local_2Cl = 200;
        } else {
            local_2Cl = rand() % 200;
        }
        local_Cj = local_2Cl;
        local_24d->f04 = local_Cj * func_00661FF8(local_4i) >> 12;
        if (0) {
            local_30 = -0xfa0;
        } else {
            local_30 = rand() % 0xfa0 - 0x1f40;
        }
        local_24d->f06 = local_30 * local_28f >> 12;
        local_24d->f08 = local_Cj * func_00661FBD(local_4i) >> 12;
        local_24d->f0C = 0;
        local_24d->f0E = rand() & 0xfff;
        local_24d->f10 = 0;
        if (0) {
            local_34k = 0x850;
        } else {
            local_34k = rand() % 592 + 0x600;
        }
        local_24d->f18 = local_34k * local_14a >> 12;
        local_20e -= 256;
    }
    local_10n->f02++;
}

/* @draft 0x004D7A40 ff7 func_004D7A40 */
void func_004D7A40(void)
{
    int local_10i;
    int local_Cd;
    S_004D7A40_m8 *local_8e;
    int local_4i;

    local_8e = (S_004D7A40_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2C7B0 & 1)) {
        D_00B2C7B0 |= 1;
        D_00B2C7D8 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_008258F0 = func_00688905(3, D_00B364B8);
    if (local_8e->f02 + local_8e->f00 >= 90) {
        local_4i = local_8e->f02 + local_8e->f00 + (-90);
        if (local_4i >= 10) {
            local_8e->f00 = 0xffff;
            return;
        }
        local_10i = (local_4i << 12) / 10;
        D_008258FA = local_10i;
        for (local_Cd = 0; local_Cd < 3; local_Cd++) {
            local_10i = func_00661FF8(local_10i / 4);
        }
        D_00B2C7D8->f08 = local_8e->f18 * ((local_10i << 12 >> 12) + 0x1000) >> 12;
        D_00B2C7D8->f00 = D_00B2C7D8->f08;
        D_00B2C7D8->f04 = 0x400;
    } else {
        local_4i = local_8e->f02;
        if (local_4i < 10) {
            local_10i = (local_4i << 12) / 10;
            D_008258FA = 0x1000 - local_10i;
        } else {
            local_4i -= 10;
            if (local_4i < 10) {
                D_008258FA = 0;
            } else {
                local_4i -= 10;
                if (local_4i < 10) {
                    local_10i = (local_4i << 12) / 10;
                    D_008258FA = local_10i;
                } else {
                    local_8e->f00 = 0xffff;
                    return;
                }
            }
        }
        D_00B2C7D8->f08 = local_8e->f18;
        D_00B2C7D8->f00 = D_00B2C7D8->f08;
        D_00B2C7D8->f04 = 0x400;
    }
    func_00662598((P_009E5084 *)((int)local_8e + 12), (S_005D2B8F_C *)((int)D_00B2C7D8 + 16));
    D_00B2C7D8->f22 = local_8e->f04;
    D_00B2C7D8->f26 = local_8e->f06;
    D_00B2C7D8->f2A = local_8e->f08;
    func_00662E50((S_005D2B8F_C *)((int)D_00B2C7D8 + 16), D_00B2C7D8);
    func_00661945((S_005D2B8F_C *)D_00B2C790, (char *)((int)D_00B2C7D8 + 16), (S_00660E0B_8 *)((int)D_00B2C7D8 + 16));
    func_00663133((S_00663133_8 *)((int)D_00B2C7D8 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00B2C7D8 + 16));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008258F0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8e->f02++;
        local_8e->f0E += 64;
    }
}

/* @draft 0x004D7D1A ff7 func_004D7D1A */
void func_004D7D1A(void)
{
    int local_10i;
    S_004D7D1A_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_004D7D1A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00825900 = func_00688905(0, D_00B364B8);
    local_8e = local_Cd->f02;
    if (local_8e < 3) {
        local_10i = (local_8e << 12) / 3;
        local_4i = local_10i * 0x800 >> 12;
        D_0082590A = 0;
    } else {
        local_8e -= 3;
        if (local_8e < 12) {
            local_10i = (local_8e << 12) / 12;
            local_4i = (0x1000 - local_10i) * 0x800 >> 12;
            D_0082590A = local_10i;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_00662E1F(0, 0, 0);
    func_004D7E74((P_009E5084 *)((int)local_Cd + 4), local_4i, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_00825900, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    func_004D7E74((P_009E5084 *)((int)local_Cd + 12), local_4i, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_00825900, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x004D7E74 ff7 func_004D7E74 */
int func_004D7E74(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00B364F8 = arg1;
    D_00B364F0 = D_00B364F8;
    D_00B364E8 = D_00B364F0;
    func_00663133((S_00663133_8 *)D_00B2C790);
    func_006631C7((S_00660E0B_8 *)D_00B2C790);
    func_0066298C(arg0, (P_00A21A58 *)&D_00B364FA, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00B364FA, (P_00A21A58 *)(int)&local_14i);
        D_00B364FA += local_14i * arg2 >> 12;
        D_00B364FE += local_10d * arg2 >> 12;
        D_00B36502 += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00B364E8);
    func_006631C7((S_00660E0B_8 *)&D_00B364E8);
    return (int)&D_00B364E8;
}

/* @draft 0x004D7F4F ff7 func_004D7F4F */
void func_004D7F4F(void)
{
    int local_1Ck;
    int local_18f;
    S_004D7F4F_m14 *local_14d;
    int local_10c;
    S_004D7F4F_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_004D7F4F_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2C838 & 1)) {
        D_00B2C838 |= 1;
        D_00B2C7E0 = func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    for (local_10c = 0; local_10c < 2; local_10c++) {
        local_14d = (S_004D7F4F_m14 *)(func_005BEBC0((int)func_004D80E7) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_14d + 4) = *(Block8 *)&D_00825960;
        local_4i = rand() & 0xfff;
        if (0) {
            local_18f = 0x7d0;
        } else {
            local_18f = rand() % 0x7d0;
        }
        local_8g = local_18f;
        local_14d->f0C = (local_8g * func_00661FF8(local_4i) >> 12) - D_00825960;
        local_14d->f0E = -D_00825962;
        local_14d->f10 = (local_8g * func_00661FBD(local_4i) >> 12) + 0x1b58 - D_00825964;
        if (0) {
            local_1Ck = 0x3000;
        } else {
            local_1Ck = rand() % 0x1000 + 0x2000;
        }
        local_14d->f18 = local_1Ck;
    }
    local_Ch->f02++;
    if (local_Ch->f02 >= 40) {
        local_Ch->f00 = 0xffff;
    }
}

/* @draft 0x004D80E7 ff7 func_004D80E7 */
void func_004D80E7(void)
{
    int local_10i;
    int local_Cd;
    S_004D80E7_m8 *local_8e;
    int local_4i;

    local_8e = (S_004D80E7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2C82C & 1)) {
        D_00B2C82C |= 1;
        D_00B2C84C = (P_009E5084 *)func_00660AC0(0);
    }
    local_4i = local_8e->f02;
    if (local_4i < 16) {
        local_Cd = (local_4i << 12) / 16;
        D_00B2C84C->f00 = local_8e->f04 + (local_8e->f0C * local_Cd >> 12);
        D_00B2C84C->f02 = local_8e->f06 + (local_8e->f0E * local_Cd >> 12);
        D_00B2C84C->f04 = local_8e->f08 + (local_8e->f10 * local_Cd >> 12);
        D_00B2C84C->f02 += (local_8e->f10 * func_00661FF8(local_Cd / 2) >> 12) * 640 >> 12;
        D_00B2C84C->f04 -= (local_8e->f0E * func_00661FF8(local_Cd / 2) >> 12) * 640 >> 12;
        local_10i = local_Cd * 16 >> 12;
    } else {
        local_8e->f00 = 0xffff;
        return;
    }
    func_004D7E74(D_00B2C84C, local_8e->f18, 0);
    D_00825950 = func_00688985(D_00825910[local_10i], D_00B364B8);
    D_00825954 = func_00688945(D_00825910[local_10i], D_00B364B8);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00825950, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x004D82E6 ff7 func_004D82E6 */
void func_004D82E6(void)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    S_004D82E6_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = (S_004D82E6_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2C78C & 1)) {
        D_00B2C78C |= 1;
        D_00B2C7CC = func_00660AC0(0);
    }
    if (!local_Ci->f02 && !D_00DB2454) {
        func_004D8526();
    }
    if (local_Ci->f02 < 10) {
        local_10a = local_Ci->f02 * 128 / 10;
    } else {
        local_10a = 128;
    }
    if (!D_00DB2454) {
        local_8h = local_Ci->f02;
        if (local_8h < 50) {
            local_18e = (local_8h << 12) / 50;
            local_28k = (local_18e * 0x4a38 >> 12) + 1000;
            local_4i = (local_18e * 0xbb8 >> 12) + 1000;
            local_24i = (local_18e * 900 >> 12) + 100;
            local_20f = 0x1000 - local_18e;
            for (local_1Cg = 0; local_1Cg < 1; local_1Cg++) {
                local_20f = func_00661FF8(local_20f / 4);
            }
            local_20f = 0x1000 - local_20f;
            local_18e = local_20f << 12 >> 12;
            local_14c = (local_18e * -0x800 >> 12) + 0x800;
        } else {
            local_8h -= 50;
            if (local_8h < 120) {
                local_28k = 0x4e20;
                local_4i = 0xfa0;
                local_24i = 1000;
                local_14c = 0;
            } else {
                local_8h -= 120;
                if (local_8h < 15) {
                    local_18e = (local_8h << 12) / 15;
                    local_10a = (local_18e * -128 >> 12) + 128;
                    local_28k = 0x4e20;
                    local_4i = 0xfa0;
                    local_24i = 1000;
                    local_14c = 0;
                } else {
                    local_Ci->f00 = 0xffff;
                    return;
                }
            }
        }
        func_004D8BB9(local_28k, local_4i, local_24i, local_14c);
    }
    func_004D8769(local_Ci->f02 * 128, local_10a);
    if (!D_00DB2454) {
        local_Ci->f02++;
    }
}

/* @draft 0x004D8526 ff7 func_004D8526 */
void func_004D8526(void)
{
    S_004D8526_m30 *local_30k;
    int local_2Ck;
    u8 local_28i;
    u8 local_24g;
    s16 local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    u8 local_10a;
    int local_Cj;
    u8 local_8h;
    u8 local_4i;

    for (local_14p = 0; local_14p < 16; local_14p++) {
        if (local_14p < 8) {
            local_2Ck = local_14p;
            local_10a = 0;
            local_20d = 0x3fb0;
        } else {
            local_2Ck = local_14p - 8;
            local_10a = 0;
            local_20d = 0x3f70;
        }
        local_Cj = (local_2Ck << 12) / 8;
        local_4i = 127 - local_2Ck * 16;
        local_Cj = (local_2Ck + 1 << 12) / 8;
        local_8h = 128 - (local_2Ck + 1) * 16;
        for (local_18c = 0; local_18c < 16; local_18c++) {
            local_2Ck = local_18c % 8;
            if (local_2Ck < 4) {
                local_24g = local_2Ck * 16 + local_10a;
                local_28i = local_24g + 15;
            } else {
                local_2Ck = 8 - local_2Ck;
                local_24g = local_2Ck * 16 + local_10a + (-1);
                local_28i = local_24g - 15;
            }
            for (local_1Ch = 0; local_1Ch < 2; local_1Ch++) {
                local_30k = (S_004D8526_m30 *)((int)D_00B2F768 + local_14p * 0x500 + local_18c * 80 + local_1Ch * 40);
                local_30k->f00 = 0x9000000;
                local_30k->f04 = 0x2e808080;
                local_30k->f1C = local_24g;
                local_30k->f0C = local_24g;
                local_30k->f24 = local_28i;
                local_30k->f14 = local_28i;
                local_30k->f15 = local_8h;
                local_30k->f0D = local_8h;
                local_30k->f25 = local_4i;
                local_30k->f1D = local_4i;
                local_30k->f0E = local_20d;
                local_30k->f16 = 175;
            }
        }
    }
    for (local_14p = 0; local_14p < 16; local_14p++) {
        D_00B36370[local_14p].f00 = 0;
        D_00B36370[local_14p].f02 = local_14p * 1000 / 15;
        D_00B36370[local_14p].f04 = 0x1b58;
        D_00B36370[local_14p].f10 = 1000;
    }
}

/* The scratch record at D_00B2F75C: the centre of a ring and the points of the last two rings. */
struct FunnelWork {
    /* 0x000 */ s16 centre[4];
    /* 0x008 */ s16 unk08[4];
    /* 0x010 */ s16 ring[2][16][4];
};

/* WHAT IT DOES: Draws a tube of 15 bands of 16 quads around a line of centres.
 * HOW: Two rings of points are kept in the scratch record. Each step works out the next ring from a list of
 *      centres and radii, turned by a small angle, and draws the band between it and the one before. The
 *      first seven bands have other textures than the rest.
 * Entry: the angle, the brightness. Exit: nothing; the set of packets is swapped. */
/* @implements 0x004D8769 ff7 func_004D8769 */
void func_004D8769(int arg0, int arg1)
{
    int local_18;
    S_004D8769_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    if (!(D_00B2C830 & 1)) {
        D_00B2C830 |= 1;
        D_00B2F75C = (P_00B2F75C *)func_00660AC0(0);
    }
    func_00663133((S_00663133_8 *)D_00B2C790);
    func_006631C7((S_00660E0B_8 *)D_00B2C790);
    func_00666D40();
    local_10e = arg1 | arg1 * 256 | arg1 << 16 | 0x2e000000;
    *(Block8 *)D_00B2F75C = *(Block8 *)D_00B36370;
    local_4i = D_00B36370[0].f10;
    local_18 = 0;
    for (local_8g = 0; local_8g < 16; local_8g++) {
        ((FunnelWork *)D_00B2F75C)->ring[local_18][local_8g][0] = D_00B2F75C->f00 + (local_4i * func_00661FF8((local_8g << 12) / 16 + arg0) >> 12);
        ((FunnelWork *)D_00B2F75C)->ring[local_18][local_8g][1] = D_00B2F75C->f02;
        ((FunnelWork *)D_00B2F75C)->ring[local_18][local_8g][2] = D_00B2F75C->f04 + (local_4i * func_00661FBD((local_8g << 12) / 16 + arg0) >> 12);
    }
    for (local_8g = 1; local_8g < 16; local_8g++) {
        *(Block8 *)D_00B2F75C = *(Block8 *)((char *)D_00B36370 + local_8g * 20);
        local_4i = D_00B36370[local_8g].f10;
        local_18 ^= 1;
        arg0 -= 64;
        for (local_Cg = 0; local_Cg < 16; local_Cg++) {
            ((FunnelWork *)D_00B2F75C)->ring[local_18][local_Cg][0] = D_00B2F75C->f00 + (local_4i * func_00661FF8((local_Cg << 12) / 16 + arg0) >> 12);
            ((FunnelWork *)D_00B2F75C)->ring[local_18][local_Cg][1] = D_00B2F75C->f02;
            ((FunnelWork *)D_00B2F75C)->ring[local_18][local_Cg][2] = D_00B2F75C->f04 + (local_4i * func_00661FBD((local_Cg << 12) / 16 + arg0) >> 12);
        }
        for (local_Cg = 0; local_Cg < 16; local_Cg++) {
            local_14g = (S_004D8769_m14 *)((int)D_00B2F768 + (local_8g - 1) * 0x500 + local_Cg * 80 + D_00B3650C * 40);
            D_00B2F75C->f110 = func_0066767F((P_00A2AB88 *)((FunnelWork *)D_00B2F75C)->ring[local_18][local_Cg], (S_006672BF_C *)((FunnelWork *)D_00B2F75C)->ring[local_18][(local_Cg + 1) % 16], (S_006672BF_10 *)((FunnelWork *)D_00B2F75C)->ring[local_18 ^ 1][local_Cg], (S_006672BF_14 *)((FunnelWork *)D_00B2F75C)->ring[local_18 ^ 1][(local_Cg + 1) % 16], (int)D_00B2F75C + 276, (int *)((int)D_00B2F75C + 280));
            if (!(D_00B2F75C->f118 & 0x60000)) {
                local_14g->f04 = local_10e;
                if (local_8g < 8) {
                    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(23, D_00B364B8));
                    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(24, D_00B364B8));
                    func_00669EEE((S_00669EEE_m64 *)local_14g);
                } else {
                    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(21, D_00B364B8));
                    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(22, D_00B364B8));
                    func_00669EEE((S_00669EEE_m64 *)local_14g);
                }
            }
        }
    }
    D_00B3650C ^= 1;
}

/* @draft 0x004D8BB9 ff7 func_004D8BB9 */
void func_004D8BB9(int arg0, int arg1, int arg2, int arg3)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (!(D_00B3636C & 1)) {
        D_00B3636C |= 1;
        D_00B2C788 = (P_00BADF18 *)func_00660AC0(0);
    }
    for (local_8e = 15; local_8e >= 0; local_8e--) {
        local_10i = (local_8e << 12) / 15;
        if (local_8e > 0) {
            D_00B36370[local_8e].f08 = D_00B36370[local_8e - 1].f08 + rand() % 32 + (-16);
            D_00B36370[local_8e].f0A = D_00B36370[local_8e - 1].f0A + rand() % 32 + (-16);
            D_00B36370[local_8e].f0C = D_00B36370[local_8e - 1].f0C + rand() % 32 + (-16);
        } else {
            D_00B36370[local_8e].f08 = D_00B2C7E8;
            D_00B36370[local_8e].f0A = D_00B2C7EA;
            D_00B36370[local_8e].f0C = D_00B2C7EC;
            D_00B2C7F0 += rand() % 256 - 128;
            D_00B2C7F2 += rand() % 256 - 128;
            D_00B2C7F4 += rand() % 256 - 128;
            D_00B2C7E8 += func_00661FF8(D_00B2C7F0) * 512 >> 12;
            D_00B2C7EA += func_00661FF8(D_00B2C7F2) * 512 >> 12;
            D_00B2C7EC += func_00661FF8(D_00B2C7F4) * 512 >> 12;
        }
        D_00B2C788->f00 = func_00661FF8(D_00B36370[local_8e].f08) * 512 >> 12;
        D_00B2C788->f02 = func_00661FF8(D_00B36370[local_8e].f0A) * 512 >> 12;
        D_00B2C788->f04 = func_00661FF8(D_00B36370[local_8e].f0C) * 512 >> 12;
        func_00662598((P_009E5084 *)D_00B2C788, (S_005D2B8F_C *)((int)D_00B2C788 + 24));
        D_00B2C788->f00 = arg2 * ((local_10i * 0xe00 >> 12) + 512) >> 12;
        D_00B2C788->f02 = 0;
        D_00B2C788->f04 = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00B2C788 + 24), (P_009E5084 *)D_00B2C788, D_00B2C788);
        D_00B36370[local_8e].f00 = D_00B2C788->f00;
        D_00B36370[local_8e].f02 = -(arg0 * local_10i >> 12) + (D_00B2C788->f02 >> 4);
        D_00B36370[local_8e].f04 = D_00B2C788->f04 + 0x1b58;
        local_4i = func_00661FF8((local_10i * 0x800 >> 12) + arg3);
        for (local_Cd = 0; local_Cd < 1; local_Cd++) {
            local_4i = func_00661FF8(local_4i / 4);
        }
        D_00B36370[local_8e].f10 = arg1 * (0x1000 - (local_4i * 0x800 >> 12)) >> 12;
    }
}

/* @draft 0x004D8F9F ff7 func_004D8F9F */
void func_004D8F9F(void)
{
    int local_20m[8];

    if (D_0099E20C != 2) {
        D_008259A8 = D_0099C3FC;
        D_008259AA = D_0099C400;
        D_008259AE = 128;
        D_008259AC = D_008259AE;
    } else {
        D_008259A8 = D_0099C3FC;
        D_008259AA = D_0099C400;
        D_008259AE = 256;
        D_008259AC = D_008259AE;
    }
    D_00825998 = D_00B364C0;
    D_00825988 = D_00825998;
    if (D_00B364E2) {
        D_008259A2 = D_00B364DA;
    } else {
        D_008259A2 = -D_00B364DA;
    }
    func_00661945((S_005D2B8F_C *)D_00825968, (char *)&D_00825988, (S_00660E0B_8 *)(int)local_20m);
    func_004D907C((S_00663133_8 *)(int)local_20m, (S_004D907C_C *)&D_008259A8);
}

/* @draft 0x004D907C ff7 func_004D907C */
void func_004D907C(S_00663133_8 *arg0, S_004D907C_C *arg1)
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
            local_4i->fC8 = 1;
            local_4i->fCC = 12;
            local_4i->fD0 = 1;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_00825768 = local_4i->f114;
        }
        local_4i = func_0042989E();
        if (local_4i) {
            local_4i->f00 = 1;
            local_4i->f04 = func_005E37AE(1, local_8a);
            func_006612A9(arg0, (S_006612A9_C *)((int)local_4i + 136));
            local_4i->fC8 = 1;
            local_4i->fCC = 4;
            local_4i->fD0 = 1;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_00825764 = local_4i->f114;
        }
    }
}

/* @draft 0x004D9284 ff7 func_004D9284 */
void func_004D9284(void)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    S_004D9284_m24 *local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    u8 local_14p;
    u8 local_10a;
    S_004D9284_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = (S_004D9284_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_20d = 0; local_20d < 2; local_20d++) {
        local_24g = (S_004D9284_m24 *)(func_005BEBC0((int)func_004D9472) * 32 + (int)&D_00BECDC8[0].f00);
        local_24g->f00 = rand() % 3;
        local_4i = rand() & 0xfff;
        if (0) {
            local_28i = 0x1388;
        } else {
            local_28i = rand() % 0xfa0 + 1000;
        }
        local_8h = local_28i;
        local_18c = local_8h * func_00661FF8(local_4i) >> 12;
        local_1Ch = local_8h * func_00661FBD(local_4i) >> 12;
        local_24g->f04 = local_18c;
        local_24g->f06 = 0;
        local_24g->f08 = local_1Ch + 0x1b58;
        if (0) {
            local_2Ck = 600;
        } else {
            local_2Ck = rand() % 200 + 400;
        }
        local_24g->f0E = -local_2Ck;
        local_24g->f14 = rand() & 0xffffff;
        if (0) {
            local_30k = 512;
        } else {
            local_30k = rand() % 384 + 128;
        }
        local_24g->f18 = local_30k;
        local_10a = (local_18c + 0x1388) * 40 / 0x2710 + 20;
        local_14p = (local_1Ch + 0x1388) * 40 / 0x2710 + 20;
        local_24g->f1A = local_14p * 256 | local_10a;
    }
    local_Cj->f02++;
    if (local_Cj->f02 >= 50) {
        local_Cj->f00 = 0xffff;
    }
}

/* @draft 0x004D9472 ff7 func_004D9472 */
void func_004D9472(void)
{
    S_004D9472_m4 *local_4i;

    local_4i = (S_004D9472_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2C848 & 1)) {
        D_00B2C848 |= 1;
        D_00B2C2D4 = (P_009E5084 *)func_00660AC0(0);
    }
    D_00B2C2D4->f00 = local_4i->f14 * 16;
    D_00B2C2D4->f02 = local_4i->f15 * 16;
    D_00B2C2D4->f04 = local_4i->f16 * 16;
    func_00662598(D_00B2C2D4, (S_005D2B8F_C *)((int)D_00B2C2D4 + 24));
    D_00B2C2D4->f2A = local_4i->f04;
    D_00B2C2D4->f2E = local_4i->f06;
    D_00B2C2D4->f32 = local_4i->f08;
    D_00B2C2D4->f10 = local_4i->f18;
    D_00B2C2D4->f0C = D_00B2C2D4->f10;
    D_00B2C2D4->f08 = D_00B2C2D4->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00B2C2D4 + 24), (P_00A97BB4 *)((int)D_00B2C2D4 + 8));
    func_00661945((S_005D2B8F_C *)D_00B2C790, (char *)((int)D_00B2C2D4 + 24), (S_00660E0B_8 *)((int)D_00B2C2D4 + 24));
    func_004D9644((S_00663133_8 *)((int)D_00B2C2D4 + 24), local_4i->f00, local_4i->f1A);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 15) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f06 += local_4i->f0E;
            local_4i->f14++;
            local_4i->f15 += 16;
            local_4i->f16 += 32;
        }
    }
}

/* @draft 0x004D9644 ff7 func_004D9644 */
void func_004D9644(S_00663133_8 *arg0, int arg1, s16 arg2)
{
    D_008259B0 = D_008259C0[arg1];
    D_008259B8 = arg2;
    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)arg0);
    func_00666D40();
    func_00666D6A(9, 4, func_00429924(D_00825764));
    func_00666D6A(9, 1, func_00429924(D_00825764));
    func_00666D6A(11, 4, func_00429924(D_00825768));
    func_00666D6A(11, 1, func_00429924(D_00825768));
    D_00BEC990 = func_004D9714((S_004D9714_8 *)&D_008259B0, D_00BD27D8 + 112, 12, (int)D_00BEC990);
}

/* @draft 0x004D9714 ff7 func_004D9714 */
S_0044246C_m50 *func_004D9714(S_004D9714_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_004D9714_m48 *local_48j;
    int unused_44c;
    S_004D9714_m40 *local_40i;
    int local_3Ci;
    S_004D9714_m38 *local_38f;
    S_004D9714_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_004D9714_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_004D9714_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_004D9714_m40 *)func_00666D07();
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
    local_48j = (S_004D9714_m48 *)local_40i;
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
    local_28b = (S_004D9714_m28 *)local_48j;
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
    local_34 = (S_004D9714_m34 *)local_28b;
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

/* @draft 0x004D9FF6 ff7 func_004D9FF6 */
void func_004D9FF6(void)
{
    S_004D9FF6_m4 *local_4i;

    local_4i = (S_004D9FF6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2F760 & 1)) {
        D_00B2F760 |= 1;
        D_00B36338 = func_00660AC0(0);
    }
    D_008259D0 = func_00688905(1, D_00B364B8);
    func_00661945((S_005D2B8F_C *)D_00B2C790, D_008259E0, (S_00660E0B_8 *)D_00B36338);
    func_00663133((S_00663133_8 *)D_00B36338);
    func_006631C7((S_00660E0B_8 *)D_00B36338);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008259D0, D_00BD27D8 + 0x406c, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 120) {
            local_4i->f00 = 0xffff;
        } else {
            func_0066217C(16, (S_005D2B8F_C *)D_008259E0);
        }
    }
}

/* @draft 0x004DA0F2 ff7 func_004DA0F2 */
void func_004DA0F2(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    S_004DA0F2_m8 *local_8g;
    int local_4i;

    local_8g = (S_004DA0F2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B2F758 & 1)) {
        D_00B2F758 |= 1;
        D_00B2C7D4 = (P_00B2C7D4 *)func_00660AC0(0);
    }
    if (!D_00DB2454) {
        if (!local_8g->f02) {
            D_00B2C840 = *(int *)&D_00BD7A52;
            D_00B2C844 = *(int *)&D_00BD7A56;
        }
        local_4i = local_8g->f02;
        if (local_4i < 10) {
            local_14g = (local_8g->f02 + 1 << 12) / 10;
            local_18 = 0x1000 - local_14g;
            for (local_10e = 0; local_10e < 2; local_10e++) {
                local_18 = func_00661FF8(local_18 / 4);
            }
            local_18 = 0x1000 - local_18;
            local_14g = local_18 * 0xa00 + local_14g * 0x600 >> 12;
            D_00BEE1FE = local_14g * 0x800 >> 12;
        } else {
            local_4i -= 10;
            if (local_4i < 10) {
                local_14g = 0x1000 - (local_4i << 12) / 15 - 5;
                local_Cg = local_14g * 32 >> 12;
                D_00BEE1FE = (local_4i & 1 ? local_Cg : -local_Cg) + 0x800;
            } else {
                local_4i -= 10;
                if (local_4i < 100) {
                    D_00BEE1FE = 0x800;
                } else {
                    D_00BEE1FE = 0;
                    local_8g->f00 = 0xffff;
                }
            }
        }
    }
    if (D_00BD7A5C == (int)D_00BEE1E0) {
        D_00B2C7D4->f00 = -D_00BEE1FE;
        D_00BD7A4A = D_00B2C7D4->f00;
        D_00B2C7D4->f04 = 0;
        D_00B2C7D4->f02 = 0;
        func_00662598((P_009E5084 *)D_00B2C7D4, (S_005D2B8F_C *)((int)D_00B2C7D4 + 24));
        func_00663133((S_00663133_8 *)((int)D_00B2C7D4 + 24));
        D_00B2C7D4->f00 = *(s16 *)&D_00B2C840 - D_00BEC850;
        D_00B2C7D4->f02 = D_00B2C842 - D_00BEC852;
        D_00B2C7D4->f04 = *(s16 *)&D_00B2C844 - D_00BEC854;
        func_0066189E((P_009E5084 *)&D_00B2C840, (P_00A21A58 *)((int)D_00B2C7D4 + 8));
        D_00BD7A52 = D_00BEC850 + *(int *)((char *)D_00B2C7D4 + 8);
        D_00BD7A54 = D_00BEC852 + *(int *)((char *)D_00B2C7D4 + 12);
        D_00BD7A56 = D_00BEC854 + *(int *)((char *)D_00B2C7D4 + 16);
    }
    func_00662598((P_009E5084 *)&D_00BEE1FE, (S_005D2B8F_C *)((int)D_00B2C7D4 + 24));
    func_00663133((S_00663133_8 *)((int)D_00B2C7D4 + 24));
    func_0066189E((P_009E5084 *)&D_00BEC850, (P_00A21A58 *)((int)D_00B2C7D4 + 8));
    D_00BEC850 = D_00B2C7D4->f08;
    D_00BEC852 = D_00B2C7D4->f0C;
    D_00BEC854 = D_00B2C7D4->f10;
    func_0066189E((P_009E5084 *)&D_00BE3808, (P_00A21A58 *)((int)D_00B2C7D4 + 8));
    D_00BE3808 = D_00B2C7D4->f08;
    D_00BE380A = D_00B2C7D4->f0C;
    D_00BE380C = D_00B2C7D4->f10;
    if (!D_00DB2454) {
        local_8g->f02++;
    }
}

/* @draft 0x004DA486 ff7 func_004DA486 */
void func_004DA486(void)
{
    S_00441CD3_m80 *local_Cb;
    int local_8;
    S_004DA486_m4 *local_4i;

    local_4i = (S_004DA486_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B364B0 & 1)) {
        D_00B364B0 |= 1;
        D_00B2C7DC = func_00660AC0(0);
    }
    local_Cb = func_00666D07();
    func_00663133((S_00663133_8 *)D_00B2C790);
    func_006631C7((S_00660E0B_8 *)D_00B2C790);
    func_00666D40();
    for (local_8 = 0; local_8 < D_00B2C7D0; local_8++) {
        func_006679A5((P_00A2AB88 *)(local_8 * 48 + (int)D_00B2C880), (S_006672BF_C *)(local_8 * 48 + (int)D_00B2C888), (S_006672BF_10 *)(local_8 * 48 + (int)&D_00B2C878[0].f00), (S_006672BF_14 *)(local_8 * 48 + (int)D_00B2C890), (int)D_00B2C7DC, (int *)((int)D_00B2C7DC + 4));
        if (!(D_00B2C7DC->f04 & 0x60000)) {
            local_Cb->f00 = 0x5000000;
            local_Cb->f04 = 0x28000000;
            func_00669EEE((S_00669EEE_m64 *)local_Cb);
        }
        func_006679A5((P_00A2AB88 *)(local_8 * 48 + (int)&D_00B2C878[0].f00), (S_006672BF_C *)(local_8 * 48 + (int)D_00B2C890), (S_006672BF_10 *)(local_8 * 48 + (int)D_00B2C8A0), (S_006672BF_14 *)(local_8 * 48 + (int)D_00B2C898), (int)D_00B2C7DC, (int *)((int)D_00B2C7DC + 4));
        if (!(D_00B2C7DC->f04 & 0x60000)) {
            local_Cb->f00 = 0x5000000;
            local_Cb->f04 = 0x28000000;
            func_00669EEE((S_00669EEE_m64 *)local_Cb);
        }
    }
    D_00BEC990 = (S_0044246C_m50 *)local_Cb;
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 45) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DA64F ff7 func_004DA64F */
void func_004DA64F(void)
{
    int local_30k;
    int local_2Ck;
    S_004DA64F_m28 *local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    u8 local_14p;
    u8 local_10a;
    S_004DA64F_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = (S_004DA64F_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_20d = 0; local_20d < 5; local_20d++) {
        local_28i = func_004DA8DD((int)func_004DA949);
        local_28i->f00 = rand() % 3;
        local_4i = rand() & 0xfff;
        if (0) {
            local_2Ck = 0x2710;
        } else {
            local_2Ck = rand() % 0x1b58 + 0xbb8;
        }
        local_8h = local_2Ck;
        local_18c = local_8h * func_00661FF8(local_4i) >> 12;
        local_1Ch = local_8h * func_00661FBD(local_4i) >> 12;
        local_28i->f04 = local_18c;
        local_28i->f06 = 0;
        local_28i->f08 = local_1Ch + 0x1b58;
        local_28i->f0E = 0;
        local_28i->f14 = rand() & 0xffffff;
        if (0) {
            local_30k = 0x700;
        } else {
            local_30k = rand() % 0x600 + 256;
        }
        local_28i->f18 = *(u16 *)&local_30k;
        local_10a = (local_18c + 0x2710) * 80 / 0x4e20;
        local_14p = (local_1Ch + 0x2710) * 80 / 0x4e20;
        local_28i->f1A = local_14p * 256 | local_10a;
        local_8h = local_28i->f18 * 0x1388 >> 12;
        for (local_24g = 0; local_24g < 6; local_24g++) {
            local_4i = local_24g * 682 + rand() % 512;
            *(s16 *)((char *)D_00B2C878 + D_00B2C7D0 * 48 + local_24g * 8) = (local_8h * func_00661FF8(local_4i) >> 12) + local_18c;
            *(s16 *)((char *)D_00B2C878 + D_00B2C7D0 * 48 + local_24g * 8 + 2) = 0;
            *(s16 *)((char *)D_00B2C878 + D_00B2C7D0 * 48 + local_24g * 8 + 4) = (local_8h * func_00661FBD(local_4i) >> 12) + local_1Ch + 0x1b58;
        }
        D_00B2C7D0++;
    }
    local_Cj->f02++;
    if (local_Cj->f02 >= 50) {
        local_Cj->f00 = 0xffff;
    }
}

/* @draft 0x004DA8DD ff7 func_004DA8DD */
S_004DA64F_m28 *func_004DA8DD(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 300; local_4i++) {
        if (!D_00B2C2D8[local_4i]) {
            D_00B2C2D8[local_4i] = arg0;
            D_00B34268[local_4i].f00 = 0;
            D_00B34268[local_4i].f02 = 0;
            return (S_004DA64F_m28 *)(local_4i * 28 + (int)&D_00B34268[0].f00);
        }
    }
    return 0;
}

/* @draft 0x004DA949 ff7 func_004DA949 */
void func_004DA949(S_004DA949_8 *arg0)
{
    int local_Cb;
    int local_8;
    S_004DA64F_m28 *local_4i;

    if (!(D_00B2C7FC & 1)) {
        D_00B2C7FC |= 1;
        D_00B2C83C = (P_009E5084 *)func_00660AC0(0);
    }
    D_00B2C83C->f00 = arg0->f14 * 16;
    D_00B2C83C->f02 = arg0->f15 * 16;
    D_00B2C83C->f04 = arg0->f16 * 16;
    func_00662598(D_00B2C83C, (S_005D2B8F_C *)((int)D_00B2C83C + 24));
    D_00B2C83C->f2A = arg0->f04;
    D_00B2C83C->f2E = arg0->f06;
    D_00B2C83C->f32 = arg0->f08;
    D_00B2C83C->f10 = arg0->f18;
    D_00B2C83C->f0C = D_00B2C83C->f10;
    D_00B2C83C->f08 = D_00B2C83C->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00B2C83C + 24), (P_00A97BB4 *)((int)D_00B2C83C + 8));
    func_00661945((S_005D2B8F_C *)D_00B2C790, (char *)((int)D_00B2C83C + 24), (S_00660E0B_8 *)((int)D_00B2C83C + 24));
    func_004D9644((S_00663133_8 *)((int)D_00B2C83C + 24), arg0->f00, arg0->f1A);
    if (!D_00DB2454) {
        arg0->f06 += arg0->f0E;
        if (arg0->f06 <= -0x4e20) {
            local_4i = func_004DA8DD((int)func_004DABD7);
            if (local_4i) {
                local_4i->f04 = arg0->f04;
                local_4i->f06 = 0xb1e0;
                local_4i->f08 = arg0->f08;
                if (0) {
                    local_8 = 0x8000;
                } else {
                    local_8 = rand() % 0x5000 + 0x3000;
                }
                local_4i->f18 = *(u16 *)&local_8;
            }
            if (!arg0->f02++) {
                arg0->f06 = 0xb1e0;
                if (0) {
                    local_Cb = 300;
                } else {
                    local_Cb = rand() % 200 + 100;
                }
                arg0->f0E = local_Cb;
            } else {
                arg0->f00 = 0xffff;
            }
        } else {
            arg0->f0E = (arg0->f0E * 0xf80 >> 12) - 50;
            arg0->f14++;
            arg0->f15 += 8;
            arg0->f16 += 16;
        }
    }
}

/* @draft 0x004DABD7 ff7 func_004DABD7 */
void func_004DABD7(S_004DABD7_8 *arg0)
{
    D_00825A00 = func_00688985(20, D_00B364B8);
    D_00825A04 = func_00688945(20, D_00B364B8);
    func_004D7E74((P_009E5084 *)((int)arg0 + 4), arg0->f18, -1000);
    D_00825A0C = arg0->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00825A00, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_00825A00) {
        arg0->f02++;
        if (arg0->f02 == D_00825A00->f00->f04) {
            arg0->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DAC96 ff7 func_004DAC96 */
void func_004DAC96(s16 arg0)
{
    S_004DAC96_m4 *local_4i;

    local_4i = (S_004DAC96_m4 *)(func_005BEBC0((int)func_004DACCC) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = arg0;
    local_4i->f0E = 0;
}

/* @draft 0x004DACCC ff7 func_004DACCC */
void func_004DACCC(void)
{
    int local_1Ck;
    int local_18f;
    S_004DACCC_m14 *local_14d;
    S_004DA64F_m28 *local_10c;
    int local_Ch;
    S_004DACCC_m8 *local_8g;
    int local_4i;

    local_8g = (S_004DACCC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_14d = (S_004DACCC_m14 *)(local_8g->f00 * 0x1aec + (int)&D_00BD2828[0].f00);
    local_8g->f0E -= 50;
    local_14d->f168 += local_8g->f0E;
    if (local_14d->f168 - local_14d->f12 <= -0x4e20) {
        local_14d->f168 = local_14d->f12 - 0x4e20;
        for (local_Ch = 0; local_Ch < 5; local_Ch++) {
            local_10c = func_004DA8DD((int)func_004DAEC0);
            if (local_10c) {
                local_4i = local_Ch * 819 + rand() % 819;
                local_10c->f04 = local_14d->f166 + (local_14d->f12 * func_00661FF8(local_4i) >> 12);
                local_10c->f06 = 0xb1e0;
                local_10c->f08 = local_14d->f16A + (local_14d->f12 * func_00661FBD(local_4i) >> 12);
                if (0) {
                    local_18f = 0x8000;
                } else {
                    local_18f = rand() % 0x5000 + 0x3000;
                }
                local_10c->f18 = local_18f;
            }
        }
        if (!local_8g->f02) {
            if (0) {
                local_1Ck = 400;
            } else {
                local_1Ck = rand() % 200 + 200;
            }
            local_8g->f0E = *(u16 *)&local_1Ck;
            local_8g->f02++;
        } else {
            func_005C00C8(local_8g->f00);
            local_8g->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DAEC0 ff7 func_004DAEC0 */
void func_004DAEC0(S_004DAEC0_8 *arg0)
{
    D_00825A10 = func_00688985(20, D_00B364B8);
    D_00825A14 = func_00688945(20, D_00B364B8);
    func_005D2AB4((P_009E5084 *)((int)arg0 + 4), arg0->f18, -1000);
    D_00825A1C = arg0->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00825A10, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_00825A10) {
        arg0->f02++;
        if (arg0->f02 == D_00825A10->f00->f04) {
            arg0->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DAF7F ff7 func_004DAF7F */
void func_004DAF7F(void)
{
    int local_10i;
    int local_Cd;
    S_004DAF7F_m8 *local_8e;
    int local_4i;

    local_8e = (S_004DAF7F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else if (!local_8e->f02) {
        local_8e->f02++;
    } else {
        local_4i = local_8e->f02;
        if (local_4i == 1) {
            D_00BD7A54 = 0xf448;
            D_00BD7916 = 0;
            D_00BD7915 = D_00BD7916;
            D_00BD7914 = D_00BD7915;
            D_00BD7900 = 0x1000;
            D_00BD78F2 = 0xc00;
            for (local_Cd = 0; local_Cd < D_00BD78FC; local_Cd++) {
                D_00BD792B[local_Cd] |= 8;
            }
        }
        if (local_4i >= 5) {
            local_10i = (local_4i - 5 << 12) / 10;
            D_00BD7900 = 0x1000 - local_10i;
        }
        local_8e->f02++;
        if (local_8e->f02 >= 15) {
            for (local_Cd = 0; local_Cd < D_00BD78FC; local_Cd++) {
                D_00BD792B[local_Cd] &= 0xf7;
            }
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DB0CF ff7 func_004DB0CF */
void func_004DB0CF(void)
{
    int local_10i;
    int local_Cd;
    S_004DB0CF_m8 *local_8e;
    int local_4i;

    local_8e = (S_004DB0CF_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = 0;
    D_00825A30 = D_0099C3FC;
    D_00825A32 = D_0099C400;
    D_00825A34 = D_0099C40C;
    D_00825A36 = D_0099C418;
    local_4i = local_8e->f02;
    if (local_4i < 20) {
        local_Cd = (local_4i << 12) / 20;
        func_00662E1F(255, 255, 255);
        func_0066BCF7((S_0066BCF7_8 *)D_00825A38, local_Cd, (P_00A76A28 *)(local_10i * 16 + (int)D_00825A2C));
        func_006669F7(0.9999f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)(local_10i * 16 + (int)D_00825A28));
    } else {
        D_00BEE214 |= 4;
        local_8e->f00 = 0xffff;
        return;
    }
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x004DB1DE ff7 func_004DB1DE */
void func_004DB1DE(void)
{
    S_004DB1DE_m4 *local_4i;

    local_4i = (S_004DB1DE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_004D6F68(4);
        } else if (local_4i->f02 == 4) {
            func_004D70BB(4);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}
