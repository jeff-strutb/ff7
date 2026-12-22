#include "game.h"

/* @draft 0x004A5A30 ff7 func_004A5A30 */
void func_004A5A30(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0680) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_007FA258;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/odin2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0680, local_18e);
        func_0073F54D(D_007F9E98);
    }
}

/* @draft 0x004A5AD1 ff7 func_004A5AD1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_004A5AD1(int arg0, int arg1)
{
    memset((char *)&D_00ADEC48, 0, 30);
    memset((char *)&D_00AE0268, 0, 30);
    D_00AE0268 = 0x1000;
    D_00AE0270 = 0x800;
    D_00ADF230 = -0xc00;
    D_00ADF22C = 0;
    D_00AE0248 = 0;
    D_007FA2C0 = 0;
    D_007FA2C2 = 0xfc7c;
    D_007FA2C4 = 0xf830;
    func_004A5B55(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004A5B55 ff7 func_004A5B55 */
void func_004A5B55(int arg0, int arg1)
{
    s16 *local_Cb;
    int local_8;
    s16 local_4i;

    D_00BEC990 = (S_0044246C_m50 *)func_00666D07();
    func_004A5A30();
    D_00AE02C4 = func_005BFDEF(arg0) * 15;
    D_00ADF108 = D_00AE02C4;
    func_005BFE39(D_00AE0260 = arg0, (S_005BFE39_C *)(int)&local_8);
    if (local_4i > D_00BD2828[arg1].f16A) {
        D_00AE06A2 = local_4i - 0x1388;
    } else {
        D_00AE06AA = 0x800;
        D_00AE06A2 = local_4i + 0x1388;
    }
    func_00662598((P_009E5084 *)D_00AE06A8, (S_005D2B8F_C *)D_00AE0688);
    local_Cb = (s16 *)(func_005BEBC0((int)func_004A8AF6) * 32 + (int)&D_00BECDC8[0].f00);
    *local_Cb = 0;
    func_005BEBC0((int)func_004A6C28);
    if (rand() & 0x100) {
        func_004A5C6C((int)D_007FA2C8, (int)D_00AE0688, arg1);
    } else {
        func_004A5C6C((int)D_007FA3C0, (int)D_00AE0688, arg1);
    }
}

/* @draft 0x004A5C6C ff7 func_004A5C6C */
void func_004A5C6C(int arg0, int arg1, int arg2)
{
    S_004A5C6C_m4 *local_4i;

    local_4i = (S_004A5C6C_m4 *)(func_005BEBC0((int)func_004A5CAC) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x004A5CAC ff7 func_004A5CAC */
void func_004A5CAC(void)
{
    s16 local_124n;
    int unused_120l[64];
    S_004A5CAC_m20 *local_20f;
    int local_1Cg;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_004A5CAC_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_004A5CAC_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_004A5CAC_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00AE063A = 0;
            D_00ADF1EA = 0;
            D_00AE0644 = 0xffff;
            D_00ADF1F4 = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00AE063A || !D_00ADF1EA) {
            local_124n = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_124n & 0x40) {
                D_00AE02B0 = (P_00AE02B0 *)&D_00AE0638;
                D_00AE02B8 = (P_00AE02B8 *)&D_00ADF1E8;
            } else {
                D_00AE02B0 = (P_00AE02B0 *)&D_00ADF1E8;
                D_00AE02B8 = (P_00AE02B8 *)&D_00AE0638;
            }
            D_00AE02B0->f00 = local_124n & ~0xc0;
            switch ((u32)D_00AE02B0->f00) {
            case 0:
                D_00AE02B0->f02 = func_004A6BEE((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00AE02B0->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AE02B0->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AE02B0->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00AE02B0->f02 = func_004A6BEE((int *)((int)local_Ci + 12));
                D_00AE02B0->f20 = (*local_Ci->f0C - D_00AE02B0->f10) / D_00AE02B0->f02;
                local_Ci->f0C++;
                D_00AE02B0->f22 = (*local_Ci->f0C - D_00AE02B0->f12) / D_00AE02B0->f02;
                local_Ci->f0C++;
                D_00AE02B0->f24 = (*local_Ci->f0C - D_00AE02B0->f14) / D_00AE02B0->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00AE02B8->f10 - D_00AE02B0->f10;
                local_18e->f02 = D_00AE02B8->f12 - D_00AE02B0->f12;
                local_18e->f04 = D_00AE02B8->f14 - D_00AE02B0->f14;
                D_00AE02B0->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00AE02B0 + 24) = *(Block8 *)((char *)D_00AE02B0 + 16);
                D_00AE02B0->f02 = func_004A6BEE((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AE02B0->f20 = (local_18e->f00 - D_00AE02B0->f10) / D_00AE02B0->f02;
                D_00AE02B0->f22 = (local_18e->f02 - D_00AE02B0->f12) / D_00AE02B0->f02;
                D_00AE02B0->f24 = (local_18e->f04 - D_00AE02B0->f14) / D_00AE02B0->f02;
                switch (D_00AE02B8->f00) {
                case 2:
                    local_20f->f00 = D_00AE02B8->f10 + D_00AE02B8->f20 * D_00AE02B8->f02;
                    local_20f->f02 = D_00AE02B8->f12 + D_00AE02B8->f22 * D_00AE02B8->f02;
                    local_20f->f04 = D_00AE02B8->f14 + D_00AE02B8->f24 * D_00AE02B8->f02;
                    break;
                default:
                    local_20f->f00 = D_00AE02B8->f10;
                    local_20f->f02 = D_00AE02B8->f12;
                    local_20f->f04 = D_00AE02B8->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00AE02B0->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00AE02B0->f04) / D_00AE02B0->f02;
                break;
            case 4:
                D_00AE02B0->f02 = func_004A6BEE((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00AE02B0->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00AE02B0->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00AE02B0->f14;
                local_Ci->f0C++;
                D_00AE02B0->f18 = (local_18e->f00 - D_00AE02B0->f20 * D_00AE02B0->f02) * 2 / (D_00AE02B0->f02 * D_00AE02B0->f02);
                D_00AE02B0->f1A = (local_18e->f02 - D_00AE02B0->f22 * D_00AE02B0->f02) * 2 / (D_00AE02B0->f02 * D_00AE02B0->f02);
                D_00AE02B0->f1C = (local_18e->f04 - D_00AE02B0->f24 * D_00AE02B0->f02) * 2 / (D_00AE02B0->f02 * D_00AE02B0->f02);
                break;
            case 5:
                D_00AE02B0->f02 = func_004A6BEE((int *)((int)local_Ci + 12));
                D_00AE02B0->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AE02B0->f04 = 0;
                D_00AE02B0->f08 = 0x1000 / D_00AE02B0->f02;
                D_00AE02B0->f18 = D_00AE02B0->f10;
                D_00AE02B0->f1A = D_00AE02B0->f12;
                D_00AE02B0->f1C = D_00AE02B0->f14;
                D_00AE02B0->f20 = *local_Ci->f0C - D_00AE02B0->f10;
                local_Ci->f0C++;
                D_00AE02B0->f22 = *local_Ci->f0C - D_00AE02B0->f12;
                local_Ci->f0C++;
                D_00AE02B0->f24 = *local_Ci->f0C - D_00AE02B0->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00AE02B0->f0C = *local_Ci->f0C++)) {
                    D_00AE02B0->f0C = local_Ci->f14;
                }
                D_00AE02B0->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00AE02B0->f0C = 0xffff;
                break;
            case 8:
                D_00AE02B0->f02 = func_004A6BEE((int *)((int)local_Ci + 12));
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00AE02B0 = (P_00AE02B0 *)&D_00AE0638;
        D_00AE02B8 = (P_00AE02B8 *)&D_00ADF1E8;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00AE02B0->f00) {
            case 0:
                break;
            case 4:
                D_00AE02B0->f20 += D_00AE02B0->f18;
                D_00AE02B0->f22 += D_00AE02B0->f1A;
                D_00AE02B0->f24 += D_00AE02B0->f1C;
            case 2:
                D_00AE02B0->f10 += D_00AE02B0->f20;
                D_00AE02B0->f12 += D_00AE02B0->f22;
                D_00AE02B0->f14 += D_00AE02B0->f24;
                break;
            case 3:
                D_00AE02B0->f18 += D_00AE02B0->f20;
                D_00AE02B0->f1A += D_00AE02B0->f22;
                D_00AE02B0->f1C += D_00AE02B0->f24;
                D_00AE02B0->f04 += D_00AE02B0->f08;
                local_8h->f00 = D_00AE02B8->f10 - D_00AE02B0->f18;
                local_8h->f04 = D_00AE02B8->f12 - D_00AE02B0->f1A;
                local_8h->f08 = D_00AE02B8->f14 - D_00AE02B0->f1C;
                func_00663433(local_8h, local_18e);
                D_00AE02B0->f10 = D_00AE02B8->f10 - (local_18e->f00 * D_00AE02B0->f04 >> 12);
                D_00AE02B0->f12 = D_00AE02B8->f12 - (local_18e->f02 * D_00AE02B0->f04 >> 12);
                D_00AE02B0->f14 = D_00AE02B8->f14 - (local_18e->f04 * D_00AE02B0->f04 >> 12);
                break;
            case 5:
                D_00AE02B0->f04 += D_00AE02B0->f08;
                local_4i = D_00AE02B0->f04;
                for (local_1Cg = 0; local_1Cg < D_00AE02B0->f28; local_1Cg++) {
                    local_4i = func_00661FF8(local_4i / 4);
                }
                D_00AE02B0->f10 = D_00AE02B0->f18 + (D_00AE02B0->f20 * local_4i >> 12);
                D_00AE02B0->f12 = D_00AE02B0->f1A + (D_00AE02B0->f22 * local_4i >> 12);
                D_00AE02B0->f14 = D_00AE02B0->f1C + (D_00AE02B0->f24 * local_4i >> 12);
            }
            D_00AE02B0->f02--;
            D_00AE02B0 = (P_00AE02B0 *)&D_00ADF1E8;
            D_00AE02B8 = (P_00AE02B8 *)&D_00AE0638;
        }
    }
    if (local_Ci->f10) {
        if (D_00AE0638 != 8) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00AE0644 == -1) {
                func_0066298C((P_009E5084 *)&D_00AE0648, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00AE0648, local_8h);
                if (D_00AE0646 != -1) {
                    func_005D2D70(D_00AE0644, D_00AE0646, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00AE0644].f166;
                    local_18e->f02 = D_00BD2828[D_00AE0644].f168;
                    local_18e->f04 = D_00BD2828[D_00AE0644].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00ADF1E8 != 8) {
            if (D_00ADF1F4 == -1) {
                func_0066298C((P_009E5084 *)&D_00ADF1F8, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00ADF1F8, local_8h);
                if (D_00ADF1F6 != -1) {
                    func_005D2D70(D_00ADF1F4, D_00ADF1F6, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00ADF1F4].f166;
                    local_18e->f02 = D_00BD2828[D_00ADF1F4].f168;
                    local_18e->f04 = D_00BD2828[D_00ADF1F4].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00AE0638 != 8) {
            *(int *)&D_00BE3808 = D_00AE0648;
            *(int *)&D_00BE380C = D_00AE064C;
        }
        if (D_00ADF1E8 != 8) {
            *(int *)&D_00BEC850 = D_00ADF1F8;
            *(int *)&D_00BEC854 = D_00ADF1FC;
        }
    }
}

/* @draft 0x004A6BEE ff7 func_004A6BEE */
s16 func_004A6BEE(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00ADF106[-local_4i];
    }
    return local_4i;
}

/* @draft 0x004A6C28 ff7 func_004A6C28 */
void func_004A6C28(void)
{
    s16 *local_18;
    int local_14g;
    int local_10e;
    S_004FAA1C_m14 *local_Cg;
    S_004A6C28_m8 *local_8g;
    int local_4i;

    local_8g = (S_004A6C28_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AE066C & 1)) {
        D_00AE066C |= 1;
        D_00AE02BC = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_0099F688) {
        D_007FA5A0 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_007FA5A0 = 0;
    }
    if (D_00ADF22C) {
        local_4i = D_00AE0248 % 5;
        local_14g = (local_4i << 12) / 5;
        D_007FA5BA = (func_00661FF8(local_14g) * 0x400 >> 12) + 0x400;
        func_00429328(3, 18, (S_00663133_8 *)D_00BD7E08);
        func_00663133((S_00663133_8 *)D_00BD7E08);
        func_006631C7((S_00660E0B_8 *)D_00BD7E08);
        func_00662E1F(0, 0, 0);
        func_00666D40();
        D_00BEC990 = func_004A7381((S_004A7381_8 *)D_007FA5B0, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    }
    if (D_00DB2454) {
    } else {
        local_4i = local_8g->f02;
        if (local_4i < 84) {
        } else {
            local_4i -= 84;
            if (local_4i < 60) {
                if (!local_4i) {
                    local_Cg = func_005BFA10(1);
                    local_Cg->f04 = 0;
                    local_Cg->f06 = 0x8ad0;
                    local_Cg->f08 = 0;
                    local_Cg->f10 = D_00AE06AA + 0x800;
                    D_007FA578->f28 = 0;
                    D_007FA578->f29 = 0;
                    D_007FA578->f2A = 0;
                    D_007FA578->f14 = 0x1000;
                    D_007FA578->f06 = 512;
                    D_00ADF22C = 1;
                }
            } else {
                local_4i -= 60;
                if (local_4i < 25) {
                    if (!local_4i) {
                        D_007FA578->f14 = 0;
                        D_007FA578->f06 = 0x1000;
                        D_007FA2C2 = 0xec78;
                        D_007FA2C4 = 0xee6c;
                    }
                    D_00AE0248++;
                } else {
                    local_4i -= 25;
                    if (local_4i < 35) {
                        if (!local_4i) {
                            local_8g->f0E = 0xff6a;
                        }
                        if (local_4i < 15) {
                            func_004A7785(3);
                        }
                        D_007FA2C2 += local_8g->f0E;
                        D_007FA2C4 += 100;
                        local_8g->f0E += 5;
                        D_00AE0248++;
                    } else {
                        local_4i -= 35;
                        if (local_4i < 25) {
                            if (!local_4i) {
                                D_007FA2C2 = 0xfed4;
                                D_007FA2C4 = 0xf448;
                            }
                            if (local_4i < 19) {
                                if (D_007FA2C2 < 0) {
                                    D_007FA2C2 += 15;
                                    D_007FA2C4 += 300;
                                }
                                D_00AE0248++;
                            }
                            if (local_4i == 10) {
                                func_005BEBC0((int)func_004A7973);
                                local_18 = (s16 *)(func_005BEBC0((int)func_004A83A1) * 32 + (int)&D_00BECDC8[0].f00);
                                *local_18 = 0;
                            }
                        } else {
                            local_4i -= 25;
                            if (local_4i < 15) {
                                if (!local_4i) {
                                    D_007FA2C2 = 0xff6a;
                                    D_007FA2C4 = 0;
                                }
                                if (local_4i < 9) {
                                    if (D_007FA2C2 < 0) {
                                        D_007FA2C2 += 15;
                                        D_007FA2C4 += 300;
                                    }
                                    D_00AE0248++;
                                }
                                if (!local_4i) {
                                    func_005BEBC0((int)func_004A7973);
                                    local_18 = (s16 *)(func_005BEBC0((int)func_004A83A1) * 32 + (int)&D_00BECDC8[0].f00);
                                    *local_18 = 0;
                                }
                            } else {
                                local_4i -= 15;
                                if (local_4i < 15) {
                                    if (!local_4i) {
                                        D_007FA2C2 = 0xff6a;
                                        D_007FA2C4 = 0;
                                    }
                                    if (local_4i < 9) {
                                        if (D_007FA2C2 < 0) {
                                            D_007FA2C2 += 15;
                                            D_007FA2C4 += 300;
                                        }
                                        D_00AE0248++;
                                    }
                                    if (!local_4i) {
                                        func_005BEBC0((int)func_004A7973);
                                        local_18 = (s16 *)(func_005BEBC0((int)func_004A83A1) * 32 + (int)&D_00BECDC8[0].f00);
                                        *local_18 = 0;
                                    }
                                } else {
                                    local_4i -= 15;
                                    if (local_4i < D_00AE02C4) {
                                        if (!local_4i) {
                                            D_007FA578->f25 |= 2;
                                            D_00ADF22C = 0;
                                        }
                                        local_8g->f02++;
                                        return;
                                    }
                                    local_4i -= D_00AE02C4;
                                    if (local_4i < 15) {
                                        if (!local_4i) {
                                            D_007FA578->f25 &= 0xfc;
                                            D_00ADF22C = 1;
                                            D_007FA2C2 = 0xf9c0;
                                            D_007FA2C4 = 0;
                                        }
                                        if (local_4i < 8) {
                                            D_007FA2C2 += 200;
                                        } else if (local_4i == 8) {
                                            local_8g->f0E = 0xfe0c;
                                            D_007FA578->f2A = 0;
                                            D_007FA578->f29 = 0;
                                            D_007FA578->f28 = 0;
                                            D_007FA578->f14 = 0;
                                            for (local_10e = 0; local_10e < D_007FA578->f10; local_10e++) {
                                                *(u8 *)((char *)D_007FA578 + local_10e + 63) = 8;
                                            }
                                        } else {
                                            D_007FA578->f14 = (local_4i - 8 << 12) / 7;
                                            D_007FA2C2 += local_8g->f0E;
                                            local_8g->f0E += 50;
                                        }
                                        D_007FA2C4 += 500;
                                        if (local_4i) {
                                            D_007FA592 = D_007FA2C0;
                                            D_007FA596 = 0;
                                            D_007FA59A = D_007FA2C4 - 1000;
                                            func_00661945((S_005D2B8F_C *)D_00AE0290, D_007FA580, (S_00660E0B_8 *)((int)D_00AE02BC + 24));
                                            func_00663133((S_00663133_8 *)((int)D_00AE02BC + 24));
                                            func_006631C7((S_00660E0B_8 *)((int)D_00AE02BC + 24));
                                            D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007FA5A0, D_00BD27D8 + 0x4078, 0, D_00BEC990);
                                        }
                                        if (local_4i == 14) {
                                            func_005BFA10(2);
                                        }
                                        D_00AE0248++;
                                    } else {
                                        local_8g->f00 = 0xffff;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        func_006617FF((S_005D2B8F_C *)D_00AE0688, (P_009E5084 *)&D_007FA2C0, D_00AE02BC);
        D_007FA578->f166 = D_00AE069A + D_00AE02BC->f00;
        D_007FA578->f168 = D_00AE069E + D_00AE02BC->f02;
        D_007FA578->f16A = D_00AE06A2 + D_00AE02BC->f04;
        local_8g->f02++;
    }
}

/* @draft 0x004A7381 ff7 func_004A7381 */
S_0044246C_m50 *func_004A7381(S_004A7381_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cm[4];
    int local_3Ck;
    S_004A7381_m38 *local_38h;
    S_004A7381_m34 *local_34f;
    int local_30g;
    int local_2Cg;
    S_004A7381_m28 *local_28e;
    int unused_24n[2];
    int local_1Cf;
    P_00A488B4 *local_18p;
    int local_14a;
    int unused_10j;
    P_00A488B4 *local_Cj;
    int unused_8k;
    P_00A9D7E0 *local_4i;

    local_14a = (int)arg0->f00 + 4;
    local_38h = (S_004A7381_m38 *)(local_14a + *arg0->f00);
    *(int *)&local_38h += 4;
    *(int *)&local_38h += 4;
    local_1Cf = local_38h->f00;
    *(int *)&local_38h += 4;
    local_28e = (S_004A7381_m28 *)func_00666D07();
    local_4i = (P_00A9D7E0 *)(local_14a + local_38h->f00);
    local_Cj = (P_00A488B4 *)(local_14a + local_38h->f02);
    local_18p = (P_00A488B4 *)(local_14a + local_38h->f04);
    for (local_3Ck = 0; local_3Ck < local_1Cf; local_3Ck++) {
        func_0066749B(local_4i, local_Cj, local_18p);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14a + *(s16 *)((char *)local_38h + 20));
        local_Cj = (P_00A488B4 *)(local_14a + *(s16 *)((char *)local_38h + 22));
        local_18p = (P_00A488B4 *)(local_14a + local_38h->f18);
        func_0066750E((int *)(int)&local_30g);
        if (!(local_30g & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Cg = 1;
            } else {
                func_00667540((int *)(int)&local_2Cg);
            }
            if (local_2Cg >= 0) {
                local_28e->f00 = 0x6000000;
                func_0066752E((int *)(int)local_4Cm);
                local_4Cm[0] -= 96;
                if (local_4Cm[0] < 64) {
                    local_4Cm[0] = 64;
                }
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38h + 8), (S_0066BCF7_8 *)((int)local_38h + 12), (S_0066BCF7_8 *)((int)local_38h + 16), arg0->f0A, (P_00A76A28 *)((int)local_28e + 4), (P_00A76A28 *)((int)local_28e + 12), (P_00A76A28 *)((int)local_28e + 20));
                    *(u8 *)((char *)local_28e + 7) = 48;
                } else {
                    local_28e->f04 = local_38h->f08;
                    local_28e->f0C = local_38h->f0C;
                    local_28e->f14 = local_38h->f10;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_28e + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_28e);
            }
        }
        *(int *)&local_38h += 20;
    }
    local_1Cf = local_38h->f00;
    *(int *)&local_38h += 4;
    local_34f = (S_004A7381_m34 *)local_28e;
    local_4i = (P_00A9D7E0 *)(local_14a + local_38h->f00);
    local_Cj = (P_00A488B4 *)(local_14a + local_38h->f02);
    local_18p = (P_00A488B4 *)(local_14a + local_38h->f04);
    for (local_3Ck = 0; local_3Ck < local_1Cf; local_3Ck++) {
        func_0066749B(local_4i, local_Cj, local_18p);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14a + local_38h->f18);
        local_Cj = (P_00A488B4 *)(local_14a + local_38h->f1A);
        local_18p = (P_00A488B4 *)(local_14a + local_38h->f1C);
        func_0066750E((int *)(int)&local_30g);
        if (!(local_30g & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Cg = 1;
            } else {
                func_00667540((int *)(int)&local_2Cg);
            }
            if (local_2Cg >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14a + local_38h->f06));
                func_006674FB();
                func_0066752E((int *)(int)local_4Cm);
                local_4Cm[0] -= 96;
                if (local_4Cm[0] < 64) {
                    local_4Cm[0] = 64;
                }
                local_34f->f00 = 0x8000000;
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38h + 8), (S_0066BCF7_8 *)((int)local_38h + 12), (S_0066BCF7_8 *)((int)local_38h + 16), arg0->f0A, (P_00A76A28 *)((int)local_34f + 4), (P_00A76A28 *)((int)local_34f + 12), (P_00A76A28 *)((int)local_34f + 20));
                    func_0066BCF7((S_0066BCF7_8 *)((int)local_38h + 20), arg0->f0A, (P_00A76A28 *)((int)local_34f + 28));
                    *(u8 *)((char *)local_34f + 7) = 56;
                } else {
                    local_34f->f04 = local_38h->f08;
                    local_34f->f0C = local_38h->f0C;
                    local_34f->f14 = local_38h->f10;
                    local_34f->f1C = local_38h->f14;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_34f + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_34f);
            }
        }
        *(int *)&local_38h += 24;
    }
    return (S_0044246C_m50 *)local_34f;
}

/* @draft 0x004A7785 ff7 func_004A7785 */
void func_004A7785(int arg0)
{
    int local_10i;
    int local_Cd;
    S_004A7785_m8 *local_8e;
    int local_4i;

    for (local_4i = 0; local_4i < arg0; local_4i++) {
        local_8e = (S_004A7785_m8 *)(func_005BEBC0((int)func_004A789C) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cd = D_007FA540[rand() % 6];
        func_005D2D70(3, local_Cd, (P_00BADF18 *)((int)local_8e + 4));
        local_8e->f04 += rand() % 400 - 200;
        local_8e->f06 += rand() % 400 - 200;
        local_8e->f08 += rand() % 400 - 200;
        if (0) {
            local_10i = 0x2000;
        } else {
            local_10i = rand() % 0x1000 + 0x1000;
        }
        local_8e->f1C = local_10i;
    }
}

/* @draft 0x004A789C ff7 func_004A789C */
void func_004A789C(void)
{
    S_004A789C_m4 *local_4i;

    local_4i = (S_004A789C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FA530 = func_00688985(4, D_00AE0680);
    D_007FA534 = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f1C, 0);
    D_007FA53C = local_4i->f02 | 0x8000;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FA530, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_007FA530) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007FA530->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004A7973 ff7 func_004A7973 */
void func_004A7973(void)
{
    S_004A7973_m8 *local_8a;
    S_004A7973_m4 *local_4i;

    local_4i = (S_004A7973_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_8a = (S_004A7973_m8 *)(func_005BEBC0((int)func_004A7A38) * 32 + (int)&D_00BECDC8[0].f00);
        local_8a->f00 = local_4i->f02;
        func_00429328(3, 18, (S_00663133_8 *)D_00BD7E08);
        func_005D29A0((S_005D29A0_8 *)D_00AE0290, (S_00663133_8 *)D_00BD7E08, (S_00663133_8 *)(local_4i->f02 * 30 + (int)D_00AE0520));
        local_8a->f14 = local_4i->f02 * 30 + (int)D_00AE0520;
        local_4i->f02++;
        if (local_4i->f02 >= 9) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004A7A38 ff7 func_004A7A38 */
void func_004A7A38(void)
{
    int unused_Cj;
    S_004A7A38_m8 *local_8;
    int local_4i;

    local_8 = (S_004A7A38_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00ADF224 & 1)) {
        D_00ADF224 |= 1;
        D_00AE067C = func_00660AC0(0);
    }
    local_4i = local_8->f02 + local_8->f00;
    if (local_4i < 15) {
        if (local_8->f02 < 9) {
            D_007FA55A = (local_8->f02 << 12) / 9;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    } else {
        local_8->f00 = 0xffff;
        return;
    }
    func_00661945((S_005D2B8F_C *)D_00AE0290, (char *)local_8->f14, (S_00660E0B_8 *)D_00AE067C);
    func_00663133((S_00663133_8 *)D_00AE067C);
    func_006631C7((S_00660E0B_8 *)D_00AE067C);
    func_00662E1F(0, 0, 0);
    func_00666D40();
    D_00BEC990 = func_004A7B69((S_004A7B69_8 *)D_007FA550, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x004A7B69 ff7 func_004A7B69 */
S_0044246C_m50 *func_004A7B69(S_004A7B69_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_50i;
    int local_4Cm;
    S_004A7B69_m48 *local_48g;
    int unused_44b;
    S_004A7B69_m40 *local_40f;
    int local_3C;
    S_004A7B69_m38 *local_38f;
    S_004A7B69_m34 *local_34;
    int local_30e;
    int local_2Ce;
    S_004A7B69_m28 *local_28c;
    int local_24p[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_004A7B69_m38 *)(local_14n + *arg0->f00);
    local_50i = arg0->f0E << 16 | arg0->f08;
    local_40f = (S_004A7B69_m40 *)func_00666D07();
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 2;
    local_10o = (local_38f->f00 & 0x19f) + arg0->f0C;
    *(int *)&local_38f += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3C = 0; local_3C < local_1Cc; local_3C++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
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
                local_40f->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_4Cm);
                local_40f->f0C = local_38f->f08 + local_50i;
                local_40f->f14 = *(s16 *)((char *)local_38f + 12) + local_50i;
                local_40f->f1C = *(s16 *)((char *)local_38f + 14) + local_50i;
                local_40f->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24p[0] = local_38f->f06 & 0xff;
                    local_24p[0] = local_24p[0] << 16 | 0x24000000 | local_24p[0] * 256 | local_24p[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24p, arg0->f0A, (P_00A76A28 *)((int)local_40f + 4));
                        *(u8 *)((char *)local_40f + 7) = 36;
                    } else {
                        local_40f->f04 = local_24p[0];
                    }
                } else {
                    local_40f->f04 = local_24p[0] << 16 | 0x24000000 | local_24p[0] * 256 | local_24p[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_40f + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40f);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_48g = (S_004A7B69_m48 *)local_40f;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3C = 0; local_3C < local_1Cc; local_3C++) {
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
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cm);
                local_48g->f00 = 0x9000000;
                local_48g->f0C = local_38f->f08 + local_50i;
                local_48g->f14 = *(s16 *)((char *)local_38f + 12) + local_50i;
                local_48g->f1C = *(s16 *)((char *)local_38f + 14) + local_50i;
                local_48g->f24 = *(s16 *)((char *)local_38f + 16) + local_50i;
                local_48g->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24p[0] = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_24p[0] = local_24p[0] << 16 | 0x2c000000 | local_24p[0] * 256 | local_24p[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24p, arg0->f0A, (P_00A76A28 *)((int)local_48g + 4));
                        *(u8 *)((char *)local_48g + 7) = 44;
                    } else {
                        local_48g->f04 = local_24p[0];
                    }
                } else {
                    local_24p[0] = arg0->f0A & 0xff;
                    local_48g->f04 = local_24p[0] << 16 | 0x2c000000 | local_24p[0] * 256 | local_24p[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_48g + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_48g);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28c = (S_004A7B69_m28 *)local_48g;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3C = 0; local_3C < local_1Cc; local_3C++) {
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
                func_0066752E((int *)(int)&local_4Cm);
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
    local_34 = (S_004A7B69_m34 *)local_28c;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3C = 0; local_3C < local_1Cc; local_3C++) {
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
                func_0066752E((int *)(int)&local_4Cm);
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

/* @draft 0x004A83A1 ff7 func_004A83A1 */
void func_004A83A1(void)
{
    S_004A83A1_m10 *local_10i;
    int local_Cd;
    int local_8e;
    S_004A83A1_m4 *local_4i;

    local_4i = (S_004A83A1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AE0678 & 1)) {
        D_00AE0678 |= 1;
        D_00ADEC68 = (P_00ADEC68 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        func_00429328(3, 18, (S_00663133_8 *)D_00BD7E08);
        func_005D29A0((S_005D29A0_8 *)D_00AE0290, (S_00663133_8 *)D_00BD7E08, (S_00663133_8 *)((int)D_00ADEC68 + 72));
        func_00663133((S_00663133_8 *)((int)D_00ADEC68 + 72));
        func_006631C7((S_00660E0B_8 *)((int)D_00ADEC68 + 72));
        func_0066298C((P_009E5084 *)D_007FA568, (P_00A21A58 *)((int)D_00ADEC68 + 40), (int *)((int)D_00ADEC68 + 104));
        func_0066298C((P_009E5084 *)D_007FA570, (P_00A21A58 *)((int)D_00ADEC68 + 56), (int *)((int)D_00ADEC68 + 104));
        if (local_4i->f00) {
            *(Block8 *)D_00ADEC68 = *(Block8 *)((char *)D_00AE02C8 + (local_4i->f00 - 1) * 16);
            *(Block8 *)((char *)D_00ADEC68 + 8) = *(Block8 *)((char *)D_00AE02C8 + (local_4i->f00 - 1) * 16 + 8);
            for (local_8e = 1; local_8e <= 4; local_8e++) {
                local_Cd = (local_8e << 12) / 4;
                D_00ADEC68->f10 = D_00ADEC68->f28 * local_Cd + D_00ADEC68->f00 * (0x1000 - local_Cd) >> 12;
                D_00ADEC68->f12 = D_00ADEC68->f2C * local_Cd + D_00ADEC68->f02 * (0x1000 - local_Cd) >> 12;
                D_00ADEC68->f14 = D_00ADEC68->f30 * local_Cd + D_00ADEC68->f04 * (0x1000 - local_Cd) >> 12;
                D_00ADEC68->f18 = D_00ADEC68->f38 * local_Cd + D_00ADEC68->f08 * (0x1000 - local_Cd) >> 12;
                D_00ADEC68->f1A = D_00ADEC68->f3C * local_Cd + D_00ADEC68->f0A * (0x1000 - local_Cd) >> 12;
                D_00ADEC68->f1C = D_00ADEC68->f40 * local_Cd + D_00ADEC68->f0C * (0x1000 - local_Cd) >> 12;
                func_004A8874((S_004A8874_8 *)((int)D_00ADEC68 + 16), (S_004A8874_C *)((int)D_00ADEC68 + 24), 0x578, (S_004A8874_14 *)((int)D_00ADEC68 + 32));
                D_00AE02C8[local_4i->f00].f00 = D_00ADEC68->f10 + D_00ADEC68->f20;
                D_00AE02C8[local_4i->f00].f02 = D_00ADEC68->f12 + D_00ADEC68->f22;
                D_00AE02C8[local_4i->f00].f04 = D_00ADEC68->f14 + D_00ADEC68->f24;
                D_00AE02C8[local_4i->f00].f08 = D_00ADEC68->f18 + D_00ADEC68->f20 * 2;
                D_00AE02C8[local_4i->f00].f0A = D_00ADEC68->f1A + D_00ADEC68->f22 * 2;
                D_00AE02C8[local_4i->f00].f0C = D_00ADEC68->f1C + D_00ADEC68->f24 * 2;
                local_10i = (S_004A83A1_m10 *)(func_005BEBC0((int)func_004A892B) * 32 + (int)&D_00BECDC8[0].f00);
                local_10i->f00 = local_8e + local_4i->f02 * 4 + (-1);
                local_10i->f02 = 4 - local_8e;
                local_10i->f18 = local_4i->f00 * 16 + (int)&D_00AE02C8[0].f00;
                local_4i->f00++;
            }
        } else {
            D_00AE02C8[local_4i->f00].f00 = D_00ADEC68->f28;
            D_00AE02C8[local_4i->f00].f02 = D_00ADEC68->f2C;
            D_00AE02C8[local_4i->f00].f04 = D_00ADEC68->f30;
            D_00AE02C8[local_4i->f00].f08 = D_00ADEC68->f38;
            D_00AE02C8[local_4i->f00].f0A = D_00ADEC68->f3C;
            D_00AE02C8[local_4i->f00].f0C = D_00ADEC68->f40;
            local_4i->f00++;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 9) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004A8874 ff7 func_004A8874 */
void func_004A8874(S_004A8874_8 *arg0, S_004A8874_C *arg1, int arg2, S_004A8874_14 *arg3)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int unused_4m;

    local_10i = arg1->f00 - arg0->f00;
    local_Cd = arg1->f02 - arg0->f02;
    local_8e = arg1->f04 - arg0->f04;
    func_00663370((P_00A21A58 *)(int)&local_10i, (P_00A21A58 *)(int)&local_10i);
    arg3->f00 = arg0->f00 + (local_10i * arg2 >> 12) - arg1->f00;
    arg3->f02 = arg0->f02 + (local_Cd * arg2 >> 12) - arg1->f02;
    arg3->f04 = arg0->f04 + (local_8e * arg2 >> 12) - arg1->f04;
}

/* @draft 0x004A892B ff7 func_004A892B */
void func_004A892B(void)
{
    P_00824EA0 *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_004A892B_m14 *local_14b;
    int local_10;
    S_004A892B_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = (S_004A892B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = local_Ci->f02 + local_Ci->f00;
    if (local_8h < 36) {
        if (local_Ci->f02 >= 36) {
            local_Ci->f00 = 0xffff;
            return;
        }
        local_18e = (local_Ci->f02 + 1 << 12) / 36;
        local_1Cj = (local_Ci->f02 << 12) / 36;
    } else {
        local_8h -= 36;
        if (local_8h < 24) {
            local_18e = (local_Ci->f02 - local_8h + 1 << 12) / 36;
            local_1Cj = (local_Ci->f02 - local_8h << 12) / 36;
        } else {
            local_Ci->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)D_00AE0290);
    func_006631C7((S_00660E0B_8 *)D_00AE0290);
    func_00666D40();
    local_14b = (S_004A892B_m14 *)func_00666D07();
    local_24k = func_0066767F((P_00A2AB88 *)((int)local_Ci->f18 - 16), (S_006672BF_C *)((int)local_Ci->f18 - 8), local_Ci->f18, (S_006672BF_14 *)((int)local_Ci->f18 + 8), (int)&local_4i, (int *)(int)&local_10);
    if (!(local_10 & 0x60000)) {
        local_14b->f00 = 0x8000000;
        func_0066BCF7((S_0066BCF7_8 *)D_007FA560, local_18e, (P_00A76A28 *)(int)&local_20i);
        local_14b->f0C = local_20i | 0x3a000000;
        local_14b->f04 = local_14b->f0C;
        func_0066BCF7((S_0066BCF7_8 *)D_007FA560, local_1Cj, (P_00A76A28 *)(int)&local_20i);
        local_14b->f1C = local_20i;
        local_14b->f14 = local_20i;
        func_00669EEE((S_00669EEE_m64 *)local_14b);
        D_00BEC990 = (S_0044246C_m50 *)local_14b;
    }
    if (!D_00DB2454) {
        local_Ci->f02 += 4;
    }
}

/* @draft 0x004A8AF6 ff7 func_004A8AF6 */
void func_004A8AF6(void)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28g;
    int local_24d;
    int local_20e;
    int local_1Cf;
    int local_18p;
    S_004A8AF6_m14 *local_14a;
    int unused_10i[2];
    S_004A8AF6_m8 *local_8h;
    int local_4i;

    local_8h = (S_004A8AF6_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00ADF1C0 & 1)) {
        D_00ADF1C0 |= 1;
        D_00AE0514 = func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00AE0688, (S_00660E0B_8 *)D_00AE0290);
    if (D_00DB2454) {
    } else {
        if (0) {
            local_28g = D_00AE06BC % 512;
            D_00AE06BC++;
            local_2Cl = 0;
            local_18p = 256;
            local_34k = 256;
            local_20e = 0;
            local_24d = 0;
            local_30 = 0;
            local_1Cf = -1;
            if (func_00429924(D_007FA520)) {
                func_00669D29(local_28g, local_2Cl, local_18p, local_34k, local_20e, local_24d, local_30, 0x3f800000, local_1Cf, 0, func_00429924(D_007FA520));
            }
        }
        local_4i = local_8h->f02;
        if (local_4i < 10) {
            if (!local_4i) {
                D_00BF7578 = 0;
                D_00BF7579 = 0;
                D_00BF757A = 0;
                func_005BFBD5(0x1000, 10);
            }
            if (local_4i == 9) {
                D_00BEE214 |= 0xf;
            }
        } else {
            local_4i -= 10;
            if (local_4i < 50) {
                if (!local_4i) {
                    local_14a = (S_004A8AF6_m14 *)(func_005BEBC0((int)func_004A908A) * 32 + (int)&D_00BECDC8[0].f00);
                    local_14a->f04 = 0;
                    local_14a->f06 = 0;
                    local_14a->f08 = 0xec78;
                    local_14a = (S_004A8AF6_m14 *)(func_005BEBC0((int)func_004A939F) * 32 + (int)&D_00BECDC8[0].f00);
                    local_14a->f04 = 0;
                    local_14a->f06 = 0;
                    local_14a->f08 = 0xec78;
                }
                if (!local_4i) {
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 50;
                if (local_4i < 25) {
                } else {
                    local_4i -= 25;
                    if (local_4i < 40) {
                        if (!local_4i) {
                            local_14a = (S_004A8AF6_m14 *)(func_005BEBC0((int)func_004A94AF) * 32 + (int)&D_00BECDC8[0].f00);
                            local_14a = (S_004A8AF6_m14 *)(func_005BEBC0((int)func_004A9597) * 32 + (int)&D_00BECDC8[0].f00);
                            local_14a->f04 = 0;
                            local_14a->f06 = 0xffba;
                            local_14a->f08 = 0xfc78;
                        }
                    } else {
                        local_4i -= 40;
                        if (local_4i < 20) {
                        } else {
                            local_4i -= 20;
                            if (local_4i < 25) {
                                if (!local_4i) {
                                    func_005BFF63(34, 64, 1);
                                }
                            } else {
                                local_4i -= 25;
                                if (local_4i < 35) {
                                    if (!local_4i) {
                                        D_00BEE214 &= 0xf0;
                                        func_005BFBD5(0, 35);
                                    }
                                } else {
                                    local_4i -= 35;
                                    if (local_4i < 25) {
                                        if (local_4i == 18) {
                                            func_005BEBC0((int)func_004AAA1F);
                                            func_004AA9CA();
                                        }
                                        if (local_4i == 24) {
                                            func_004AA9CA();
                                        }
                                        if (local_4i == 10) {
                                            func_005BFF63(34, 64, 2);
                                            func_0073BF7B(569, 0);
                                            func_0073BF7B(570, 0);
                                            func_0073BF7B(571, 0);
                                        }
                                    } else {
                                        local_4i -= 25;
                                        if (local_4i < 15) {
                                            if (local_4i == 8) {
                                                func_005BEBC0((int)func_004AAA1F);
                                                func_004AA9CA();
                                            }
                                            if (local_4i == 14) {
                                                func_004AA9CA();
                                            }
                                            if (!local_4i) {
                                                func_005BFF63(34, 64, 2);
                                                func_0073BF7B(572, 1);
                                                func_0073BF7B(573, 1);
                                                func_0073BF7B(574, 1);
                                            }
                                        } else {
                                            local_4i -= 15;
                                            if (local_4i < 15) {
                                                if (local_4i == 8) {
                                                    func_005BEBC0((int)func_004AAA1F);
                                                    func_004AA9CA();
                                                }
                                                if (local_4i == 14) {
                                                    D_00BF7578 = 0;
                                                    D_00BF7579 = 0;
                                                    D_00BF757A = 0;
                                                    D_00BF757C = 0x800;
                                                    local_14a = (S_004A8AF6_m14 *)(func_005BEBC0((int)func_004A9878) * 32 + (int)&D_00BECDC8[0].f00);
                                                    local_14a->f00 = 0;
                                                    func_004AA9CA();
                                                }
                                                if (!local_4i) {
                                                    func_005BFF63(34, 64, 2);
                                                    func_0073BF7B(583, 2);
                                                    func_0073BF7B(584, 2);
                                                    func_0073BF7B(585, 2);
                                                }
                                            } else {
                                                local_4i -= 15;
                                                if (local_4i < 0) {
                                                } else {
                                                    local_4i = local_4i;
                                                    if (local_4i < D_00AE02C4) {
                                                        if (local_4i == D_00AE02C4 - 1) {
                                                            D_00BF757C = 0;
                                                        }
                                                    } else {
                                                        local_4i -= D_00AE02C4;
                                                        if (local_4i < 15) {
                                                            if (!local_4i) {
                                                                func_005BFF63(34, 64, 4);
                                                            }
                                                        } else {
                                                            local_8h->f00 = 0xffff;
                                                            if (D_007FA520 >= 0) {
                                                                func_00429868(D_007FA520);
                                                                D_007FA520 = -1;
                                                            }
                                                            func_0073BF7B(419, 15);
                                                            func_0073BF7B(586, 4);
                                                            func_0073BF7B(587, 4);
                                                            func_0073BF7B(588, 4);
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
        local_8h->f02++;
    }
}

/* @draft 0x004A908A ff7 func_004A908A */
void func_004A908A(void)
{
    int local_14i;
    S_00660E0B_8 *local_10d;
    int local_Cf;
    S_004A908A_m8 *local_8f;
    int local_4i;

    local_8f = (S_004A908A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FA4B8 = func_00688985(1, D_00AE0680);
    D_007FA4BC = func_00688945(1, D_00AE0680);
    local_14i = 0x10000;
    func_0066BF0E(local_14i, (S_00428FFC_mC *)D_007FA4BC);
    if (!local_8f->f02) {
        D_007FA4C8 = 0x400;
    }
    local_4i = local_8f->f02;
    if (local_4i < 10) {
        local_Cf = (local_4i << 12) / 10;
        D_007FA4C2 = local_Cf * 128 >> 12;
        D_007FA4C1 = D_007FA4C2;
        *(u8 *)&D_007FA4C0 = D_007FA4C1;
    } else {
        local_4i -= 10;
        if (local_4i < 125) {
            local_Cf = (local_4i << 12) / 125;
            D_007FA4C0 = 0x2e808080;
        } else {
            local_4i -= 125;
            if (local_4i < 25) {
                if (!local_4i) {
                    local_8f->f04 = 0;
                    local_8f->f06 = 0xecdc;
                    local_8f->f08 = 0xe1f4;
                }
            } else {
                local_8f->f00 = 0xffff;
                return;
            }
        }
    }
    local_10d = func_004A92C4((P_009E5084 *)((int)local_8f + 4), 0x2000, 0);
    local_10d->f12 += D_007FA4C8;
    func_006631C7(local_10d);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FA4B8, D_00BD27D8 + 0x4068, 0, D_00BEC990);
    local_10d->f12 -= 0x1000;
    func_006631C7(local_10d);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FA4B8, D_00BD27D8 + 0x4068, 0, D_00BEC990);
    local_10d->f12 += 0x2000;
    func_006631C7(local_10d);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FA4B8, D_00BD27D8 + 0x4068, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8f->f02++;
        D_007FA4C8 -= 16;
    }
}

/* @draft 0x004A92C4 ff7 func_004A92C4 */
S_00660E0B_8 *func_004A92C4(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00ADEC58 = arg1;
    D_00ADEC50 = D_00ADEC58;
    D_00ADEC48 = D_00ADEC50;
    func_00663133((S_00663133_8 *)D_00AE0290);
    func_006631C7((S_00660E0B_8 *)D_00AE0290);
    func_0066298C(arg0, (P_00A21A58 *)&D_00ADEC5A, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00ADEC5A, (P_00A21A58 *)(int)&local_14i);
        D_00ADEC5A += local_14i * arg2 >> 12;
        D_00ADEC5E += local_10d * arg2 >> 12;
        D_00ADEC62 += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00ADEC48);
    func_006631C7((S_00660E0B_8 *)&D_00ADEC48);
    return (S_00660E0B_8 *)&D_00ADEC48;
}

/* @draft 0x004A939F ff7 func_004A939F */
void func_004A939F(void)
{
    int local_Cb;
    S_004A939F_m8 *local_8;
    int local_4i;

    local_8 = (S_004A939F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FA4D0 = func_00688985(2, D_00AE0680);
    D_007FA4D4 = func_00688945(2, D_00AE0680);
    local_Cb = 0x10000;
    func_0066BF0E(local_Cb, (S_00428FFC_mC *)D_007FA4D4);
    local_4i = local_8->f02;
    if (local_4i < 135) {
    } else {
        local_4i -= 135;
        if (local_4i < 25) {
            if (!local_4i) {
                local_8->f04 = 0;
                local_8->f06 = 0xecdc;
                local_8->f08 = 0xe1f4;
            }
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_004A92C4((P_009E5084 *)((int)local_8 + 4), 0x2000, 0);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FA4D0, D_00BD27D8 + 0x406c, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x004A94AF ff7 func_004A94AF */
void func_004A94AF(void)
{
    S_004A94AF_m4 *local_4i;

    local_4i = (S_004A94AF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AE02C0 & 1)) {
        D_00AE02C0 |= 1;
        D_00AE0664 = func_00660AC0(0);
    }
    D_007FA4E0 = func_00688905(0, D_00AE0680);
    func_00661945((S_005D2B8F_C *)D_00AE0290, D_007FA4F0, (S_00660E0B_8 *)D_00AE0664);
    func_00663133((S_00663133_8 *)D_00AE0664);
    func_006631C7((S_00660E0B_8 *)D_00AE0664);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007FA4E0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004A9597 ff7 func_004A9597 */
void func_004A9597(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    S_004A9597_m8 *local_8f;
    int local_4i;

    local_8f = (S_004A9597_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FA510 = func_00688985(3, D_00AE0680);
    D_007FA514 = func_00688945(3, D_00AE0680);
    local_14i = 0x8000;
    func_0066BF0E(local_14i, (S_00428FFC_mC *)D_007FA514);
    local_4i = local_8f->f02;
    if (local_4i < 35) {
        *(int *)&D_007FA518 = 0x2e000000;
    } else {
        local_4i -= 35;
        if (local_4i < 10) {
            local_10d = (local_4i << 12) / 10;
            D_007FA518 = local_10d * 64 >> 12;
            D_007FA519 = local_10d * 64 >> 12;
            D_007FA51A = local_10d * 64 >> 12;
        } else {
            local_4i -= 10;
            if (local_4i < 15) {
                D_007FA518 = 64;
                D_007FA519 = 64;
                D_007FA51A = 64;
            } else {
                local_8f->f00 = 0xffff;
                return;
            }
        }
    }
    func_004A97D9((P_009E5084 *)((int)local_8f + 4), 0, (S_004A97D9_10 *)&D_00AE0268);
    func_00663133((S_00663133_8 *)&D_00AE0268);
    local_Cf = D_00AE027A;
    D_00AE027A = local_Cf + D_00ADF230;
    func_006631C7((S_00660E0B_8 *)&D_00AE0268);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FA510, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    D_00AE027A += 0x800;
    func_006631C7((S_00660E0B_8 *)&D_00AE0268);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FA510, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    D_00AE027A += 0x800;
    func_006631C7((S_00660E0B_8 *)&D_00AE0268);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FA510, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8f->f02++;
        D_00ADF230 += 8;
        if (D_00ADF230 >= -0x400) {
            D_00ADF230 -= 0x800;
        }
    }
}

/* @draft 0x004A97D9 ff7 func_004A97D9 */
S_004A97D9_10 *func_004A97D9(P_009E5084 *arg0, int arg1, S_004A97D9_10 *arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    func_00663133((S_00663133_8 *)D_00AE0290);
    func_006631C7((S_00660E0B_8 *)D_00AE0290);
    func_0066298C(arg0, (P_00A21A58 *)((int)arg2 + 18), (int *)(int)&local_4i);
    if (arg1) {
        func_00663370((P_00A21A58 *)((int)arg2 + 18), (P_00A21A58 *)(int)&local_14i);
        arg2->f12 += local_14i * arg1 >> 12;
        arg2->f16 += local_10d * arg1 >> 12;
        arg2->f1A += local_Cf * arg1 >> 12;
    }
    return arg2;
}

/* @draft 0x004A9878 ff7 func_004A9878 */
void func_004A9878(void)
{
    int local_Cb;
    s16 *local_8;
    S_004A9878_m4 *local_4i;

    local_4i = (S_004A9878_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00ADF228 & 1)) {
        D_00ADF228 |= 1;
        D_00ADF0F8 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    if (!(local_4i->f02 % 15)) {
        while (!(D_00AE0260 & 1 << local_4i->f00)) {
            local_4i->f00++;
        }
        if (D_00BEE73C & 1 << local_4i->f00) {
            D_00AE0508[local_4i->f00] = D_00BD2828[local_4i->f00].f25;
            D_00BD2828[local_4i->f00].f25 |= 0x10;
            func_005BFF63(32, 64, 419);
        } else {
            func_005C00C8(local_4i->f00);
        }
        func_005D2D70(local_4i->f00, D_00BD2828[local_4i->f00].f2B, (P_00BADF18 *)&D_00ADF100);
        if (0) {
            local_Cb = 512;
        } else {
            local_Cb = rand() % 0x400 - 512;
        }
        D_00ADF0F8->f00 = local_Cb;
        D_00ADF0F8->f02 = 0x400;
        D_00ADF0F8->f04 = -(rand() & 0x7ff);
        func_00662598((P_009E5084 *)D_00ADF0F8, (S_005D2B8F_C *)((int)D_00ADF0F8 + 8));
        D_00ADF0F8->f00 = D_00BD2828[local_4i->f00].f12 * 20;
        D_00ADF0F8->f02 = 0;
        D_00ADF0F8->f04 = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00ADF0F8 + 8), (P_009E5084 *)D_00ADF0F8, D_00ADF0F8);
        *(s16 *)&D_00AE0670 = D_00ADF0F8->f00 + *(s16 *)&D_00ADF100;
        D_00AE0672 = D_00ADF0F8->f02 + D_00ADF102;
        *(s16 *)&D_00AE0674 = D_00ADF0F8->f04 + *(s16 *)&D_00ADF104;
    } else if (local_4i->f02 % 15 == 3) {
        if (D_00BEE73C & 1 << local_4i->f00) {
            local_8 = (s16 *)(func_005BEBC0((int)func_004A9BA2) * 32 + (int)&D_00BECDC8[0].f00);
            *local_8 = local_4i->f00;
            local_4i->f00++;
        } else {
            local_4i->f00++;
        }
    }
    *(int *)&D_00BE3808 = D_00AE0670;
    *(int *)&D_00BE380C = D_00AE0674;
    *(int *)&D_00BEC850 = D_00ADF100;
    *(int *)&D_00BEC854 = D_00ADF104;
    local_4i->f02++;
    if (local_4i->f02 >= D_00AE02C4) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x004A9BA2 ff7 func_004A9BA2 */
void func_004A9BA2(void)
{
    int unused_18a[4];
    S_004A9BA2_m8 *local_8;
    int local_4i;

    local_8 = (S_004A9BA2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AE0250 & 1)) {
        D_00AE0250 |= 1;
        D_00AE0240 = func_00660AC0(0);
    }
    local_4i = local_8->f02;
    if (!local_4i) {
        if (D_0099E20C != 2) {
            D_007FA528 = D_0099C3FC;
            D_007FA52A = D_0099C400;
            D_007FA52E = 128;
            D_007FA52C = D_007FA52E;
        } else {
            D_007FA528 = D_0099C3FC;
            D_007FA52A = D_0099C400;
            D_007FA52E = 256;
            D_007FA52C = D_007FA52E;
        }
        if (!D_00DB2454) {
            func_004A9F41(local_8->f00, (S_004A9F41_C *)&D_007FA528, (S_004A9F41_10 *)((int)local_8 + 4));
            D_00BD2828[local_8->f00].f25 = D_00AE0508[local_8->f00];
            func_0042E189(local_8->f00);
            D_00AE0668 = 0;
            func_004AA486((S_004AA486_8 *)((int)local_8 + 4), D_00AE0668);
            D_00AE0630 = 0;
            D_00AE02B4 = 0;
            D_00AE0238 = 8;
            D_00AE0264 = 0x2c808080;
            D_00AE0288 = 64;
            D_00AE0288 |= D_00AE0288 << 16 | D_00AE0288 * 256;
            func_005BFAB7(1);
        }
    } else if (local_4i < 1) {
    } else {
        local_4i--;
        if (local_4i < 6) {
            if (!local_4i) {
                func_005BFBAC(3);
            }
            D_00AE0630 += D_00AE0238;
            D_00AE02B4 -= D_00AE0238;
            D_00AE0238 = D_00AE0238 * 0xff0 >> 12;
            func_004AA87D(D_00AE0630, D_00AE0668, D_00AE06B8, 0);
            func_004AA87D(D_00AE02B4, D_00AE0668, D_00AE06B8, 1);
        } else {
            local_4i -= 6;
            if (local_4i < 2) {
                D_00AE0630 += D_00AE0238;
                D_00AE02B4 -= D_00AE0238;
                D_00AE0238 = D_00AE0238 * 0xff0 >> 12;
                D_00AE0264 -= D_00AE0288;
                func_004AA87D(D_00AE0630, D_00AE0668, D_00AE06B8, 0);
                func_004AA87D(D_00AE02B4, D_00AE0668, D_00AE06B8, 1);
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
        func_00666D6A(11, 4, func_00429924(D_007FA520));
        func_00666D6A(11, 1, func_00429924(D_007FA520));
        ((int (*)(int, int))func_006669F7)(*(int *)&D_00AE0244, *(int *)&D_00AE023C);
        func_00669EEE((S_00669EEE_m64 *)(D_00AE06B8 * 80 + (int)&D_00ADF120[0].f00));
        ((int (*)(int, int))func_006669F7)(*(int *)&D_00AE0244, *(int *)&D_00AE023C);
        func_00669EEE((S_00669EEE_m64 *)(D_00AE06B8 * 80 + (int)D_00ADF148));
    }
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x004A9F41 ff7 func_004A9F41 */
void func_004A9F41(int arg0, S_004A9F41_C *arg1, S_004A9F41_10 *arg2)
{
    int unused_50d[8];
    int local_30;
    int local_2Cl;
    int local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    S_00428FFC_mC *local_14a;
    S_004A9F41_m10 *local_10n;
    S_00663133_8 *local_Cj;
    int local_8h;
    int local_4i;

    if (D_007FA520 >= 0) {
        func_00429868(D_007FA520);
        D_007FA520 = -1;
    }
    func_00429328(arg0, 0, (S_00663133_8 *)((int)D_00BD299C + arg0 * 0x1aec + D_00BD2828[arg0].f2B * 52));
    local_Cj = (S_00663133_8 *)((int)D_00BD299C + arg0 * 0x1aec + D_00BD2828[arg0].f2B * 52);
    func_00663133(local_Cj);
    func_006631C7((S_00660E0B_8 *)local_Cj);
    func_00666D40();
    arg2->f04 = func_00662D3E((P_009E5084 *)D_00AE06B0, arg2, (P_00A21A58 *)(int)&local_4i, (int *)(int)&local_8h);
    D_00AE0244 = func_00660AE7();
    D_00AE023C = func_00660AF4();
    if (D_0099F688 && *(int *)D_0099F688) {
        local_14a = (S_00428FFC_mC *)*(int *)D_0099F688;
        local_10n = func_0042989E();
        if (local_10n) {
            local_10n->f00 = 2;
            local_10n->f08 = D_00BD2828[arg0].fBA0;
            local_10n->f0C = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)D_00BD2828[arg0].fBA8 + 12) + D_00BD2828[arg0].fBA4 * 4);
            local_10n->f10 = (S_0042F358_m94 *)*(int *)((char *)D_00BD2828[arg0].fBA8 + 4);
            func_006612A9(local_Cj, (S_006612A9_C *)((int)local_10n + 136));
            local_10n->fC8 = 1;
            local_10n->fCC = 12;
            local_10n->fD0 = 1;
            local_10n->fD0 = 4;
            switch (D_0099E20C) {
            case 0:
                local_28f = 0;
                local_30 = 37;
                local_18c = 0;
                local_20e = 0;
                local_24d = 320;
                local_2Cl = 240;
                local_1Ce = 166;
                break;
            case 1:
                local_28f = 0;
                local_30 = 37;
                local_18c = 160;
                local_20e = 120;
                local_24d = 320;
                local_2Cl = 240;
                local_1Ce = 166;
                break;
            case 2:
                local_28f = 0;
                local_30 = 74;
                local_18c = 0;
                local_20e = 0;
                local_24d = 640;
                local_2Cl = 480;
                local_1Ce = 332;
            }
            local_10n->fDC = arg1->f00;
            local_10n->fE0 = arg1->f02;
            local_10n->fE4 = arg1->f04;
            local_10n->fE8 = arg1->f06;
            local_10n->fF4 = local_18c;
            local_10n->fF8 = local_20e;
            local_10n->fEC = local_28f;
            if (D_0099E20C == 2) {
                local_10n->fFC = local_24d;
                local_10n->f100 = local_2Cl;
                local_10n->f104 = 0;
                local_10n->fEC = local_28f;
                local_10n->fF0 = 0;
                local_10n->fDC = arg2->f00 - 128;
                local_10n->fE0 = arg2->f02 - 128;
                *(Block64 *)((char *)local_10n + 136) = *(Block64 *)((char *)D_00BD362C + arg0 * 6892);
                *(Block116 *)((char *)local_10n + 20) = *(Block116 *)((char *)D_00ADEC70 + arg0 * 116);
                local_10n->f80 = 0;
                local_10n->f84 = 0;
            } else if (D_0099E20C == 1) {
                local_10n->fFC = local_24d;
                local_10n->f100 = local_2Cl;
                local_10n->f104 = 0;
                local_10n->fEC = local_28f;
                local_10n->fF0 = 0;
                local_10n->fDC = arg2->f00 - 64;
                local_10n->fE0 = arg2->f02 - 64;
                *(Block64 *)((char *)local_10n + 136) = *(Block64 *)((char *)D_00BD362C + arg0 * 6892);
                *(Block116 *)((char *)local_10n + 20) = *(Block116 *)((char *)D_00ADEC70 + arg0 * 116);
                local_10n->f80 = 0;
                local_10n->f84 = 0;
            } else {
                local_10n->fFC = local_24d;
                local_10n->f100 = local_2Cl;
                local_10n->f104 = 0;
                local_10n->fEC = local_28f;
                local_10n->fF0 = 0;
                local_10n->fDC = arg2->f00 - 64;
                local_10n->fE0 = arg2->f02 - 64;
                *(Block64 *)((char *)local_10n + 136) = *(Block64 *)((char *)D_00BD362C + arg0 * 6892);
                *(Block116 *)((char *)local_10n + 20) = *(Block116 *)((char *)D_00ADEC70 + arg0 * 116);
                local_10n->f80 = 0;
                local_10n->f84 = 0;
            }
            local_10n->f10C = 1;
            local_10n->f110 = 1;
            D_007FA520 = local_10n->f114;
        }
    }
}

/* @draft 0x004AA486 ff7 func_004AA486 */
void func_004AA486(S_004AA486_8 *arg0, int arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    for (local_Cd = 0; local_Cd < 1; local_Cd++) {
        for (local_10i = 0; local_10i < 2; local_10i++) {
            *(int *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40) = 0x9000000;
            *(int *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 4) = 0x2c808080;
            *(s16 *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 22) = 300;
            *(u8 *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 28) = 0;
            *(u8 *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 12) = 0;
            *(u8 *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 36) = 255;
            *(u8 *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 20) = 255;
            if (D_0099E20C != 2) {
                *(u8 *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 12) >>= 1;
                *(u8 *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 20) >>= 1;
                *(u8 *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 28) >>= 1;
                *(u8 *)((char *)D_00ADF120 + local_Cd * 80 + local_10i * 40 + 36) >>= 1;
            }
        }
        D_00ADF120[local_Cd].f15 = 0;
        D_00ADF120[local_Cd].f0D = 0;
        D_00ADF120[local_Cd].f35 = (arg1 * -128 >> 12) + 128;
        D_00ADF120[local_Cd].f1D = D_00ADF120[local_Cd].f35;
        D_00ADF120[local_Cd].f3D = (arg1 * 127 >> 12) + 128;
        D_00ADF120[local_Cd].f25 = D_00ADF120[local_Cd].f3D;
        D_00ADF120[local_Cd].f4D = 255;
        D_00ADF120[local_Cd].f45 = 255;
        if (D_0099E20C != 2) {
            D_00ADF120[local_Cd].f1D >>= 1;
            D_00ADF120[local_Cd].f35 >>= 1;
            D_00ADF120[local_Cd].f25 >>= 1;
            D_00ADF120[local_Cd].f3D >>= 1;
            D_00ADF120[local_Cd].f45 >>= 1;
            D_00ADF120[local_Cd].f4D >>= 1;
        }
    }
    if (D_0099E20C == 2) {
        local_4i = 128;
        local_8e = 127;
    } else {
        local_4i = 64;
        local_8e = 63;
    }
    D_00ADF1E0 = arg0->f00 - local_4i;
    D_00ADF1D8 = D_00ADF1E0;
    D_00ADF1C8[0].f08 = D_00ADF1D8;
    D_00ADF1C8[0].f00 = D_00ADF1C8[0].f08;
    D_00ADF1E4 = arg0->f00 + local_8e;
    D_00ADF1DC = D_00ADF1E4;
    D_00ADF1C8[0].f0C = D_00ADF1DC;
    D_00ADF1C8[0].f04 = D_00ADF1C8[0].f0C;
    D_00ADF1C8[0].f06 = arg0->f02 - local_4i;
    D_00ADF1C8[0].f02 = D_00ADF1C8[0].f06;
    D_00ADF1DA = arg0->f02 + (arg1 * -local_4i >> 12);
    D_00ADF1C8[0].f0A = D_00ADF1DA;
    D_00ADF1DE = arg0->f02 + (arg1 * local_8e >> 12);
    D_00ADF1C8[0].f0E = D_00ADF1DE;
    D_00ADF1E6 = arg0->f02 + local_8e;
    D_00ADF1E2 = D_00ADF1E6;
}

/* WHAT IT DOES: Places the four corners of one quad, tilted by a slope.
 * HOW: The horizontal offset is added to the base corners. The vertical one is the offset times the slope.
 *      Two corners share each horizontal position, so the value is stored in one and copied to the other.
 * Entry: the offset, the slope, the set of packets, the half. Exit: nothing; the quad is changed. */
/* @implements 0x004AA87D ff7 func_004AA87D */
void func_004AA87D(int arg0, int arg1, int arg2, int arg3)
{
    int local_4i;

    if (arg1 < 0) {
        arg0 = -arg0;
    }
    local_4i = arg1 * arg0 >> 12;
    *(s16 *)((char *)D_00ADF120 + arg2 * 80 + arg3 * 40 + 8) = *(s16 *)((char *)D_00ADF120 + arg2 * 80 + arg3 * 40 + 24) = D_00ADF1C8[arg3].f00 + arg0;
    *(s16 *)((char *)D_00ADF120 + arg2 * 80 + arg3 * 40 + 16) = *(s16 *)((char *)D_00ADF120 + arg2 * 80 + arg3 * 40 + 32) = D_00ADF1C8[arg3].f04 + arg0;
    *(s16 *)((char *)D_00ADF120 + arg2 * 80 + arg3 * 40 + 10) = D_00ADF1C8[arg3].f02 + local_4i;
    *(s16 *)((char *)D_00ADF120 + arg2 * 80 + arg3 * 40 + 18) = D_00ADF1C8[arg3].f06 + local_4i;
    *(s16 *)((char *)D_00ADF120 + arg2 * 80 + arg3 * 40 + 26) = D_00ADF1C8[arg3].f0A + local_4i;
    *(s16 *)((char *)D_00ADF120 + arg2 * 80 + arg3 * 40 + 34) = D_00ADF1C8[arg3].f0E + local_4i;
}

/* @draft 0x004AA9CA ff7 func_004AA9CA */
void func_004AA9CA(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 10; local_4i++) {
        if (D_00AE0260 & 1 << local_4i) {
            D_00BE3A70[local_4i].f0C ^= 2;
        }
    }
}

/* @draft 0x004AAA1F ff7 func_004AAA1F */
void func_004AAA1F(void)
{
    S_004AAA1F_m4 *local_4i;

    local_4i = (S_004AAA1F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            D_00BF7578 = 128;
            D_00BF7579 = 128;
            D_00BF757A = 128;
            D_00BF757C = 0x1000;
        } else if (local_4i->f02 == 6) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            D_00BF757C = 0x800;
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}
