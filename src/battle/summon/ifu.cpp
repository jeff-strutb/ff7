#include "game.h"

/* @draft 0x00592690 ff7 func_00592690 */
void func_00592690(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BBDE3C) {
        local_E4o = 23;
        local_4i = (S_00428FFC_mC *)D_008B5EE8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/IFU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BBDE3C, local_18e);
        func_0073F54D(D_008AE690);
    }
}

/* @draft 0x00592731 ff7 func_00592731 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00592731(int arg0, int arg1)
{
    memcpy(D_008AE6A8, D_008AF9B0, 0x1308);
    D_00BBDE44 = 0;
    D_00BBDE42 = D_00BBDE44;
    D_00BBDE40 = D_00BBDE42;
    memset((char *)&D_00BBDDB8, 0, 30);
    D_00BBDDC8 = 0xfd00;
    D_00BBDDB8 = D_00BBDDC8;
    D_00BBDDC0 = 768;
    D_00BBDDCE = -1000;
    D_00BBDE14 = 0;
    D_00BBDE12 = D_00BBDE14;
    D_00BBDE10 = D_00BBDE12;
    D_00BBDDA4 = 0x400;
    D_00BBDDA0 = D_00BBDDA4;
    D_00BBDDA8 = 256;
    D_00BBDD68 = 256;
    D_00BBDD6A = 0x800;
    D_00BBDD6C = 0;
    memset((char *)&D_00BBD650, 0, 30);
    D_00BBD660 = 0x400;
    D_00BBD658 = D_00BBD660;
    D_00BBD650 = D_00BBD658;
    D_00BBD662 = 0;
    D_00BBD666 = -0x9c4;
    D_00BBD66A = 0x5dc;
    func_00592690();
    func_0059286E(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0059286E ff7 func_0059286E */
void func_0059286E(int arg0, int arg1)
{
    S_005BFE39_C *local_4i;

    local_4i = (S_005BFE39_C *)func_00660AC0(0);
    D_00BBDE2E = 0;
    D_00BBDE2A = D_00BBDE2E;
    func_005BFE39(D_00BBDD60 = arg0, local_4i);
    if (local_4i->f04 < D_00BD2828[arg1].f16A) {
        D_00BBDE32 = local_4i->f04 + 0x1388;
        D_00BBDE42 = 0x800;
    } else {
        D_00BBDE32 = local_4i->f04 - 0x1388;
    }
    func_00662598((P_009E5084 *)&D_00BBDE40, (S_005D2B8F_C *)D_00BBDE18);
    func_005BEBC0((int)func_00593A05);
    if (rand() & 0x100) {
        func_00592966((int)D_008B60C0, (int)D_00BBDE18, arg1);
    } else {
        func_00592966((int)D_008B61A8, (int)D_00BBDE18, arg1);
    }
    D_00BEE214 |= 8;
}

/* @draft 0x00592966 ff7 func_00592966 */
void func_00592966(int arg0, int arg1, int arg2)
{
    S_00592966_m4 *local_4i;

    local_4i = (S_00592966_m4 *)(func_005BEBC0((int)func_005929A6) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x005929A6 ff7 func_005929A6 */
void func_005929A6(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_005929A6_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_005929A6_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_005929A6_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_005929A6_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00BBDDE2 = 0;
            D_00BBDD2A = 0;
            D_00BBDDEC = 0xffff;
            D_00BBDD34 = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00BBDDE2 || !D_00BBDD2A) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00BBDD98 = (P_00BBDD98 *)&D_00BBDDE0;
                D_00BBDD9C = (P_00BBDD9C *)&D_00BBDD28;
            } else {
                D_00BBDD98 = (P_00BBDD98 *)&D_00BBDD28;
                D_00BBDD9C = (P_00BBDD9C *)&D_00BBDDE0;
            }
            D_00BBDD98->f00 = local_12C & ~0xc0;
            switch ((u32)D_00BBDD98->f00) {
            case 0:
                D_00BBDD98->f02 = func_005938EC((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00BBDD98->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBDD98->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBDD98->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00BBDD98->f02 = func_005938EC((int *)((int)local_Ci + 12));
                D_00BBDD98->f20 = (*local_Ci->f0C - D_00BBDD98->f10) / D_00BBDD98->f02;
                local_Ci->f0C++;
                D_00BBDD98->f22 = (*local_Ci->f0C - D_00BBDD98->f12) / D_00BBDD98->f02;
                local_Ci->f0C++;
                D_00BBDD98->f24 = (*local_Ci->f0C - D_00BBDD98->f14) / D_00BBDD98->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00BBDD9C->f10 - D_00BBDD98->f10;
                local_18e->f02 = D_00BBDD9C->f12 - D_00BBDD98->f12;
                local_18e->f04 = D_00BBDD9C->f14 - D_00BBDD98->f14;
                D_00BBDD98->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00BBDD98 + 24) = *(Block8 *)((char *)D_00BBDD98 + 16);
                D_00BBDD98->f02 = func_005938EC((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBDD98->f20 = (local_18e->f00 - D_00BBDD98->f10) / D_00BBDD98->f02;
                D_00BBDD98->f22 = (local_18e->f02 - D_00BBDD98->f12) / D_00BBDD98->f02;
                D_00BBDD98->f24 = (local_18e->f04 - D_00BBDD98->f14) / D_00BBDD98->f02;
                switch (D_00BBDD9C->f00) {
                case 2:
                    local_20f->f00 = D_00BBDD9C->f10 + D_00BBDD9C->f20 * D_00BBDD9C->f02;
                    local_20f->f02 = D_00BBDD9C->f12 + D_00BBDD9C->f22 * D_00BBDD9C->f02;
                    local_20f->f04 = D_00BBDD9C->f14 + D_00BBDD9C->f24 * D_00BBDD9C->f02;
                    break;
                default:
                    local_20f->f00 = D_00BBDD9C->f10;
                    local_20f->f02 = D_00BBDD9C->f12;
                    local_20f->f04 = D_00BBDD9C->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00BBDD98->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00BBDD98->f04) / D_00BBDD98->f02;
                break;
            case 4:
                D_00BBDD98->f02 = func_005938EC((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00BBDD98->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00BBDD98->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00BBDD98->f14;
                local_Ci->f0C++;
                D_00BBDD98->f18 = (local_18e->f00 - D_00BBDD98->f20 * D_00BBDD98->f02) * 2 / (D_00BBDD98->f02 * D_00BBDD98->f02);
                D_00BBDD98->f1A = (local_18e->f02 - D_00BBDD98->f22 * D_00BBDD98->f02) * 2 / (D_00BBDD98->f02 * D_00BBDD98->f02);
                D_00BBDD98->f1C = (local_18e->f04 - D_00BBDD98->f24 * D_00BBDD98->f02) * 2 / (D_00BBDD98->f02 * D_00BBDD98->f02);
                break;
            case 5:
                D_00BBDD98->f02 = func_005938EC((int *)((int)local_Ci + 12));
                D_00BBDD98->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBDD98->f04 = 0;
                D_00BBDD98->f08 = 0x1000 / D_00BBDD98->f02;
                D_00BBDD98->f18 = D_00BBDD98->f10;
                D_00BBDD98->f1A = D_00BBDD98->f12;
                D_00BBDD98->f1C = D_00BBDD98->f14;
                D_00BBDD98->f20 = *local_Ci->f0C - D_00BBDD98->f10;
                local_Ci->f0C++;
                D_00BBDD98->f22 = *local_Ci->f0C - D_00BBDD98->f12;
                local_Ci->f0C++;
                D_00BBDD98->f24 = *local_Ci->f0C - D_00BBDD98->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00BBDD98->f0C = *local_Ci->f0C++)) {
                    D_00BBDD98->f0C = local_Ci->f14;
                }
                D_00BBDD98->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00BBDD98->f0C = 0xffff;
                break;
            case 9:
                D_00BBDD98->f02 = func_005938EC((int *)((int)local_Ci + 12));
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
        D_00BBDD98 = (P_00BBDD98 *)&D_00BBDDE0;
        D_00BBDD9C = (P_00BBDD9C *)&D_00BBDD28;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00BBDD98->f00) {
            case 0:
                break;
            case 4:
                D_00BBDD98->f20 += D_00BBDD98->f18;
                D_00BBDD98->f22 += D_00BBDD98->f1A;
                D_00BBDD98->f24 += D_00BBDD98->f1C;
            case 2:
                D_00BBDD98->f10 += D_00BBDD98->f20;
                D_00BBDD98->f12 += D_00BBDD98->f22;
                D_00BBDD98->f14 += D_00BBDD98->f24;
                break;
            case 3:
                D_00BBDD98->f18 += D_00BBDD98->f20;
                D_00BBDD98->f1A += D_00BBDD98->f22;
                D_00BBDD98->f1C += D_00BBDD98->f24;
                D_00BBDD98->f04 += D_00BBDD98->f08;
                local_8h->f00 = D_00BBDD9C->f10 - D_00BBDD98->f18;
                local_8h->f04 = D_00BBDD9C->f12 - D_00BBDD98->f1A;
                local_8h->f08 = D_00BBDD9C->f14 - D_00BBDD98->f1C;
                func_00663433(local_8h, local_18e);
                D_00BBDD98->f10 = D_00BBDD9C->f10 - (local_18e->f00 * D_00BBDD98->f04 >> 12);
                D_00BBDD98->f12 = D_00BBDD9C->f12 - (local_18e->f02 * D_00BBDD98->f04 >> 12);
                D_00BBDD98->f14 = D_00BBDD9C->f14 - (local_18e->f04 * D_00BBDD98->f04 >> 12);
                break;
            case 5:
                D_00BBDD98->f04 += D_00BBDD98->f08;
                local_4i = D_00BBDD98->f04;
                local_4i = func_00593926(local_4i, D_00BBDD98->f28);
                D_00BBDD98->f10 = D_00BBDD98->f18 + (D_00BBDD98->f20 * local_4i >> 12);
                D_00BBDD98->f12 = D_00BBDD98->f1A + (D_00BBDD98->f22 * local_4i >> 12);
                D_00BBDD98->f14 = D_00BBDD98->f1C + (D_00BBDD98->f24 * local_4i >> 12);
            }
            D_00BBDD98->f02--;
            D_00BBDD98 = (P_00BBDD98 *)&D_00BBDD28;
            D_00BBDD9C = (P_00BBDD9C *)&D_00BBDDE0;
        }
    }
    if (local_Ci->f10) {
        if (D_00BBDDE0 != 9) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00BBDDEC == -1) {
                func_0066298C((P_009E5084 *)&D_00BBDDF0, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00BBDDF0, local_8h);
                if (D_00BBDDEE != -1) {
                    func_005D2D70(D_00BBDDEC, D_00BBDDEE, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00BBDDEC].f166;
                    local_18e->f02 = D_00BD2828[D_00BBDDEC].f168;
                    local_18e->f04 = D_00BD2828[D_00BBDDEC].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00BBDD28 != 9) {
            if (D_00BBDD34 == -1) {
                func_0066298C((P_009E5084 *)&D_00BBDD38, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00BBDD38, local_8h);
                if (D_00BBDD36 != -1) {
                    func_005D2D70(D_00BBDD34, D_00BBDD36, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00BBDD34].f166;
                    local_18e->f02 = D_00BD2828[D_00BBDD34].f168;
                    local_18e->f04 = D_00BD2828[D_00BBDD34].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00BBDDE0 != 9) {
            *(int *)&D_00BE3808 = D_00BBDDF0;
            *(int *)&D_00BE380C = D_00BBDDF4;
        }
        if (D_00BBDD28 != 9) {
            *(int *)&D_00BEC850 = D_00BBDD38;
            *(int *)&D_00BEC854 = D_00BBDD3C;
        }
    }
}

/* @draft 0x005938EC ff7 func_005938EC */
s16 func_005938EC(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00BBD66E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00593926 ff7 func_00593926 */
int func_00593926(int arg0, int arg1)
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

/* @draft 0x00593A05 ff7 func_00593A05 */
void func_00593A05(void)
{
    S_00593A05_m14 *local_14i;
    int local_10d;
    S_004FAA1C_m14 *local_Cf;
    S_00593A05_m8 *local_8f;
    int local_4i;

    local_8f = (S_00593A05_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BBDD54 & 1)) {
        D_00BBDD54 |= 1;
        D_00BBDDB0 = (S_00663133_8 *)func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00BBDE18, (S_00660E0B_8 *)D_00BBDD78);
    if (D_00DB2454) {
    } else {
        local_4i = local_8f->f02;
        if (local_4i < 4) {
            if (!local_4i) {
                func_005BFBD5(0x400, 4);
                D_00BF7578 = 128;
                D_00BF7579 = 0;
                D_00BF757A = 0;
            }
        } else {
            local_4i -= 4;
            if (local_4i < 10) {
                if (!local_4i) {
                    func_005BEBC0((int)func_00594022);
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 10;
                if (local_4i < 10) {
                    if (!local_4i) {
                        local_Cf = func_005BFA10(1);
                        local_Cf->f04 = D_00BBDE2A;
                        local_Cf->f06 = D_00BBDE2E;
                        local_Cf->f08 = D_00BBDE32;
                        local_Cf->f10 = D_00BBDE42 ^ 0x800;
                        func_005BEBC0((int)func_00594B77);
                        func_005BEBC0((int)func_00594CF2);
                        func_005BEBC0((int)func_00596672);
                    }
                } else {
                    local_4i -= 10;
                    if (local_4i < 20) {
                    } else {
                        local_4i -= 20;
                        if (local_4i < 50) {
                            if (!local_4i) {
                                func_005BFF63(34, 64, 1);
                            }
                            if (local_4i < 5) {
                                local_14i = (S_00593A05_m14 *)(func_005BEBC0((int)func_00596AEE) * 32 + (int)&D_00BECDC8[0].f00);
                                local_14i->f04 = 0;
                                local_14i->f06 = rand() % 1000 - 0xdac;
                                local_14i->f08 = 0;
                                local_14i->f0C = 0;
                                local_14i->f0E = rand() & 0xfff;
                                local_14i->f10 = 0;
                                local_14i->f14 = rand() % 128 + 384;
                            }
                        } else {
                            local_4i -= 50;
                            if (local_4i < 21) {
                                if (!local_4i) {
                                    func_005BFF63(34, 64, 2);
                                    func_0073BF7B(428, 0);
                                    func_0073BF7B(429, 0);
                                    func_0073BF7B(430, 0);
                                }
                            } else {
                                local_4i -= 21;
                                if (local_4i < 29) {
                                    func_00429328(3, 5, (S_00663133_8 *)D_00BD7B64);
                                    func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)D_00BD7B64, D_00BBDDB0);
                                    func_00663133(D_00BBDDB0);
                                    func_006631C7((S_00660E0B_8 *)D_00BBDDB0);
                                    func_0066298C((P_009E5084 *)D_008B63F0, (P_00A21A58 *)((int)D_00BBDDB0 + 30), (int *)((int)D_00BBDDB0 + 48));
                                    for (local_10d = 0; local_10d < 2; local_10d++) {
                                        local_14i = (S_00593A05_m14 *)(func_005BEBC0((int)func_00596D15) * 32 + (int)&D_00BECDC8[0].f00);
                                        local_14i->f04 = D_00BBDDB0->f1E;
                                        local_14i->f06 = D_00BBDDB0->f22;
                                        local_14i->f08 = D_00BBDDB0->f26;
                                        local_14i->f0C = D_008B63E0[local_10d].f00 + rand() % 10 + (-5);
                                        local_14i->f0E = D_008B63E0[local_10d].f02 + rand() % 10 + (-5);
                                        local_14i->f10 = D_008B63E0[local_10d].f04 + rand() % 10 + (-5);
                                        local_14i->f14 = rand() % 512 + 512;
                                    }
                                } else {
                                    local_4i -= 29;
                                    if (local_4i < 18) {
                                        if (!local_4i) {
                                            func_005BEBC0((int)func_00596853);
                                        }
                                    } else {
                                        local_4i -= 18;
                                        if (local_4i < 20) {
                                            if (!local_4i) {
                                                func_005BEBC0((int)func_00595002);
                                            }
                                            if (!local_4i) {
                                                func_005BFF63(34, 64, 3);
                                                func_0073BF7B(431, 1);
                                                func_0073BF7B(432, 1);
                                                func_0073BF7B(433, 1);
                                            }
                                        } else {
                                            local_4i -= 20;
                                            if (local_4i < 15) {
                                                if (!local_4i) {
                                                    func_005BEBC0((int)func_00595701);
                                                    local_Cf = func_005BFA10(2);
                                                }
                                            } else {
                                                local_4i -= 15;
                                                if (local_4i < 15) {
                                                    if (!local_4i) {
                                                        for (local_10d = 0; local_10d < 10; local_10d++) {
                                                            if (D_00BBDD60 & 1 << local_10d) {
                                                                func_005C00C8(local_10d);
                                                            }
                                                        }
                                                        func_005BEBC0((int)func_00595975);
                                                    }
                                                } else {
                                                    func_005BFBD5(0, 4);
                                                    D_00BEE214 = 0;
                                                    local_8f->f00 = 0xffff;
                                                    if (D_008B60B4 >= 0) {
                                                        func_00429868(D_008B60B4);
                                                        D_008B60B4 = -1;
                                                    }
                                                    if (D_008B60B8 >= 0) {
                                                        func_00429868(D_008B60B8);
                                                        D_008B60B8 = -1;
                                                    }
                                                    if (D_008B60BC >= 0) {
                                                        func_00429868(D_008B60BC);
                                                        D_008B60BC = -1;
                                                    }
                                                    func_0073BF7B(434, 2);
                                                    func_0073BF7B(435, 2);
                                                    func_0073BF7B(436, 2);
                                                    func_0073BF7B(437, 3);
                                                    func_0073BF7B(438, 3);
                                                    func_0073BF7B(439, 3);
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

/* @draft 0x00594022 ff7 func_00594022 */
void func_00594022(void)
{
    S_00594022_m18 *local_18;
    P_00A21A58 *local_14g;
    S_00594022_m10 *local_10e;
    int local_Cg;
    S_00594022_m8 *local_8g;
    int local_4i;

    local_8g = (S_00594022_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14g = func_00660AC0(0);
    local_4i = local_8g->f02;
    if (local_4i < 10) {
        D_008B62C8 = (local_4i << 12) / 10;
        D_008B62C0 = D_008B62C8;
        D_008B62B8 = D_008B62C0;
    } else {
        local_4i -= 10;
        if (local_4i < 30) {
            D_008B62C8 = 0x1000;
            D_008B62C0 = D_008B62C8;
            D_008B62B8 = D_008B62C0;
        } else {
            local_8g->f00 = 0xffff;
            return;
        }
    }
    func_00661945((S_005D2B8F_C *)D_00BBDE18, (char *)&D_008B62B8, (S_00660E0B_8 *)local_14g);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_14g, (S_00660E0B_8 *)local_14g);
    func_00663133((S_00663133_8 *)local_14g);
    func_006631C7((S_00660E0B_8 *)local_14g);
    D_008B62A8 = func_00688905(0, D_00BBDE3C);
    func_00666D40();
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(19, D_00BBDE3C));
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(20, D_00BBDE3C));
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(21, D_00BBDE3C));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(22, D_00BBDE3C));
    D_00BEC990 = func_0059436B((S_0059436B_8 *)D_008B6298, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008B62A8, D_00BD27D8 + 0x406c, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_4i = local_8g->f02;
        if (local_4i < 36) {
            if (!(local_4i % 4)) {
                local_10e = (S_00594022_m10 *)D_008B62D8[local_4i / 4];
                local_18 = (S_00594022_m18 *)D_008AE6AC;
                for (local_Cg = 0; local_Cg < 202; local_Cg++) {
                    D_00BBCFF8[local_Cg].f00 = (local_10e->f00 - local_18->f00) / 4;
                    D_00BBCFF8[local_Cg].f02 = (local_10e->f02 - local_18->f02) / 4;
                    D_00BBCFF8[local_Cg].f04 = (local_10e->f04 - local_18->f04) / 4;
                    local_10e++;
                    local_18++;
                }
            }
            local_18 = (S_00594022_m18 *)D_008AE6AC;
            for (local_Cg = 0; local_Cg < 202; local_Cg++) {
                local_18->f00 += D_00BBCFF8[local_Cg].f00;
                local_18->f02 += D_00BBCFF8[local_Cg].f02;
                local_18->f04 += D_00BBCFF8[local_Cg].f04;
                local_18++;
            }
        }
        local_8g->f02++;
    }
}

/* @draft 0x0059436B ff7 func_0059436B */
S_0044246C_m50 *func_0059436B(S_0059436B_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_0059436B_m48 *local_48j;
    int unused_44c;
    S_0059436B_m40 *local_40i;
    int local_3Ci;
    S_0059436B_m38 *local_38f;
    S_0059436B_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_0059436B_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_0059436B_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_0059436B_m40 *)func_00666D07();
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
    local_48j = (S_0059436B_m48 *)local_40i;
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
    local_28b = (S_0059436B_m28 *)local_48j;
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
    local_34 = (S_0059436B_m34 *)local_28b;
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

/* @draft 0x00594B77 ff7 func_00594B77 */
void func_00594B77(void)
{
    P_00A21A58 *local_Cb;
    S_00594B77_m8 *local_8;
    int local_4i;

    local_8 = (S_00594B77_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    D_008B6300 = func_00688905(1, D_00BBDE3C);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        D_008B6320 = local_4i * 0x800 / 10 + 0x2000;
        D_008B6310 = D_008B6320;
        D_008B6318 = local_4i * 0x3000 / 10;
        D_008B630A = 0;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_008B6320 = 0x2800;
            D_008B6310 = D_008B6320;
            D_008B6318 = 0x3000;
            D_008B630A = (local_4i << 12) / 5;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00661945((S_005D2B8F_C *)D_00BBDE18, (char *)&D_008B6310, (S_00660E0B_8 *)local_Cb);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_Cb, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008B6300, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00594CF2 ff7 func_00594CF2 */
void func_00594CF2(void)
{
    S_00663133_8 *local_18;
    S_00594CF2_m14 *local_14g;
    P_00A97BB4 *local_10e;
    P_00A97BB4 *local_Cg;
    int local_8g;
    int local_4i;

    local_14g = (S_00594CF2_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008B6330 = func_00688905(2, D_00BBDE3C);
    local_18 = (S_00663133_8 *)func_00660AC0(0);
    local_Cg = (P_00A97BB4 *)((int)local_18 + 30);
    local_10e = (P_00A97BB4 *)((int)local_Cg + 16);
    local_4i = local_14g->f02;
    if (local_4i < 30) {
        local_Cg->f08 = 0x1a00;
        local_Cg->f04 = 0x1a00;
        local_Cg->f00 = 0x1a00;
        local_10e->f08 = 0x1c00;
        local_10e->f04 = 0x1c00;
        local_10e->f00 = 0x1c00;
        D_008B633A = 0;
        local_8g = local_4i * -0x7d0 / 30 - 0x4b0;
    } else {
        local_4i -= 30;
        if (local_4i < 50) {
            local_Cg->f04 = (local_4i * 0x5000 / 50 + 0x1000) * 0x1a00 >> 12;
            local_Cg->f08 = ((local_4i << 12) / 50 + 0x1000) * 0x1a00 >> 12;
            local_Cg->f00 = local_Cg->f08;
            local_10e->f00 = (local_4i * 0x5000 / 50 + 0x1000) * 0x1c00 >> 12;
            local_10e->f08 = ((local_4i << 12) / 50 + 0x1000) * 0x1c00 >> 12;
            local_10e->f04 = local_10e->f08;
            D_008B633A = (local_4i << 12) / 50;
            local_8g = -0xc80;
        } else {
            local_14g->f00 = 0xffff;
            return;
        }
    }
    func_00662E1F(0, 0, 0);
    D_00BBDE4A = local_14g->f02 * 64;
    func_00662598((P_009E5084 *)D_00BBDE48, (S_005D2B8F_C *)local_18);
    func_00662F73((S_005D2B8F_C *)local_18, local_Cg);
    local_18->f12 = 0;
    local_18->f16 = local_8g;
    local_18->f1A = 0;
    func_00661945((S_005D2B8F_C *)D_00BBDD78, (char *)local_18, (S_00660E0B_8 *)local_18);
    func_00663133(local_18);
    func_006631C7((S_00660E0B_8 *)local_18);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008B6330, D_00BD27D8 + 112, 12, D_00BEC990);
    D_00BBDE4A = local_14g->f02 * 64;
    func_00662598((P_009E5084 *)D_00BBDE48, (S_005D2B8F_C *)local_18);
    func_00662F73((S_005D2B8F_C *)local_18, local_10e);
    local_18->f12 = 0;
    local_18->f16 = local_8g;
    local_18->f1A = 0;
    func_00661945((S_005D2B8F_C *)D_00BBDD78, (char *)local_18, (S_00660E0B_8 *)local_18);
    func_00663133(local_18);
    func_006631C7((S_00660E0B_8 *)local_18);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008B6330, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_14g->f02++;
    }
}

/* @draft 0x00595002 ff7 func_00595002 */
void func_00595002(void)
{
    S_00663133_8 *local_28k;
    S_00595002_m24 *local_24i;
    P_00A21A58 *local_20f;
    int local_1Cg;
    P_009E5084 *local_18e;
    P_009E5084 *local_14c;
    int local_10a;
    S_00595002_mC *local_Ci;
    S_00595002_m8 *local_8h;
    int local_4i;

    local_Ci = (S_00595002_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20f = func_00660AC0(0);
    local_28k = (S_00663133_8 *)((int)local_20f + 30);
    local_18e = (P_009E5084 *)((int)local_28k + 30);
    local_8h = (S_00595002_m8 *)((int)local_18e + 8);
    local_4i = local_Ci->f02;
    if (local_4i < 20) {
        D_00BBDDC8 = -(local_4i * 0x1500 / 20 + 768);
        D_00BBDDD2 = local_4i * 0x7530 / 20 - 0x1388;
    } else {
        local_Ci->f00 = 0xffff;
        return;
    }
    func_00661945((S_005D2B8F_C *)D_00BBDE18, (char *)&D_00BBDDB8, (S_00660E0B_8 *)local_20f);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_20f, (S_00660E0B_8 *)local_28k);
    func_00663133(local_28k);
    func_006631C7((S_00660E0B_8 *)local_28k);
    func_00666D40();
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(15, D_00BBDE3C));
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(16, D_00BBDE3C));
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(17, D_00BBDE3C));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(18, D_00BBDE3C));
    D_00BEC990 = func_0059436B((S_0059436B_8 *)D_008B6370, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        if (!(local_Ci->f02 % 2)) {
            local_24i = (S_00595002_m24 *)(func_005BEBC0((int)func_00595571) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = D_00BBDDCA;
            local_24i->f06 = D_00BBDDCE;
            local_24i->f08 = D_00BBDDD2 - 1000;
            local_24i->f0C = rand() % 256 + 768;
            local_24i->f0E = rand() % 512 + 0x400;
        }
        func_00663133((S_00663133_8 *)local_20f);
        func_006631C7((S_00660E0B_8 *)local_20f);
        for (local_1Cg = 0; local_1Cg < 15; local_1Cg++) {
            local_24i = (S_00595002_m24 *)(func_005BEBC0((int)func_0059536D) * 32 + (int)&D_00BECDC8[0].f00);
            local_14c = (P_009E5084 *)D_008B458C;
            *(int *)&local_14c += rand() % 137 * 8;
            func_0066298C(local_14c, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            local_24i->f04 = local_8h->f00;
            local_24i->f06 = local_8h->f04;
            local_24i->f08 = local_8h->f08;
            local_18e->f00 = local_14c->f00 / 2;
            local_18e->f02 = local_14c->f02 / 2;
            local_18e->f04 = rand() % 50;
            func_0066189E(local_18e, (P_00A21A58 *)local_8h);
            local_24i->f0C = local_8h->f00;
            local_24i->f0E = local_8h->f04;
            local_24i->f10 = local_8h->f08;
            local_24i->f02 = 15;
        }
        local_Ci->f02++;
    }
}

/* @draft 0x0059536D ff7 func_0059536D */
void func_0059536D(void)
{
    S_00669EEE_m64 *local_18;
    int local_14g;
    P_00A21A58 *local_10e;
    int local_Cg;
    S_0059536D_m8 *local_8g;
    int local_4i;

    local_8g = (S_0059536D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10e = func_00660AC0(0);
    local_18 = (S_00669EEE_m64 *)func_00666D07();
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    local_14g = func_00662D3E((P_009E5084 *)((int)local_8g + 4), (S_004A9F41_10 *)((int)local_18 + 8), (P_00A21A58 *)(int)&local_4i, (int *)(int)&local_Cg);
    if (local_18->f08 < *(int *)&D_0099C3FC || (local_18->f08 > D_0099D7B8 || (local_18->f0A < *(int *)&D_0099C400 || local_18->f0A > D_0099E848))) {
        local_8g->f00 = 0xffff;
    } else {
        if (!(local_Cg & 0x60000)) {
            func_006669F7(func_00660AE7(), func_00660AF4());
            local_18->f00 = local_18->f00 & 0xffffff | 0x3000000;
            local_18->f07 = 96;
            local_18->f04 = 255;
            local_18->f05 = rand() & 0xff;
            local_18->f06 = 0;
            local_18->f0C = D_0099E858;
            local_18->f0E = D_0099E858;
            func_00669EEE(local_18);
            D_00BEC990 = (S_0044246C_m50 *)local_18;
        }
        if (!D_00DB2454) {
            local_8g->f04 += local_8g->f0C;
            local_8g->f06 += local_8g->f0E;
            local_8g->f08 += local_8g->f10;
            local_8g->f0C = local_8g->f0C * 0xe00 >> 12;
            local_8g->f0E = local_8g->f0E * 0xe00 >> 12;
            local_8g->f10 = local_8g->f10 * 0xe00 >> 12;
            local_8g->f02--;
            if (!local_8g->f02) {
                local_8g->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00595571 ff7 func_00595571 */
void func_00595571(void)
{
    P_00A21A58 *local_Cb;
    S_00595571_m8 *local_8;
    int local_4i;

    local_8 = (S_00595571_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    D_008B6340 = func_00688905(3, D_00BBDE3C);
    local_4i = local_8->f02;
    if (local_4i < 5) {
        D_008B634A = 0;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            D_008B634A = (local_4i << 12) / 5;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    D_008B6358 = (local_8->f0C - 768) * local_8->f02 / 10 + 768;
    D_008B6350 = D_008B6358;
    D_008B6360 = (local_8->f0E - 768) * local_8->f02 / 10 + 768;
    D_008B6362 = local_8->f04;
    D_008B6366 = local_8->f06;
    D_008B636A = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BBDD78, (char *)&D_008B6350, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008B6340, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00595701 ff7 func_00595701 */
void func_00595701(void)
{
    S_00595701_mC *local_Cb;
    int local_8;
    S_00595701_m4 *local_4i;

    local_4i = (S_00595701_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_8 = 0; local_8 < 3; local_8++) {
            local_Cb = (S_00595701_mC *)(func_005BEBC0((int)func_005957FC) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = rand() % 0x1770 - 0xbb8;
            local_Cb->f08 = rand() % 0x2710;
            local_Cb->f0C = rand() % 0x1000 + 0x1800;
            local_Cb->f0E = rand() % 0x1000 + 0x1800;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 6) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005957FC ff7 func_005957FC */
void func_005957FC(void)
{
    P_00A21A58 *local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_005957FC_m4 *local_4i;

    local_4i = (S_005957FC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28h = 4;
    local_24f = 5;
    local_20g = 6;
    local_1Ch = 7;
    local_18b = 8;
    local_14p = 9;
    local_10a = 10;
    local_Cj = 11;
    local_8h = 12;
    local_2C = func_00660AC0(0);
    D_008B63A2 = local_4i->f04;
    D_008B63A6 = 0;
    D_008B63AA = local_4i->f08;
    D_008B639C = local_4i->f0C;
    D_008B6398 = local_4i->f0E;
    func_00661945((S_005D2B8F_C *)D_00BBDD78, D_008B6390, (S_00660E0B_8 *)local_2C);
    func_00663133((S_00663133_8 *)local_2C);
    func_006631C7((S_00660E0B_8 *)local_2C);
    D_008B6380 = func_00688985(*(int *)((char *)&local_28h + (local_4i->f02 % 9) * 4), D_00BBDE3C);
    D_008B6384 = func_00688945(*(int *)((char *)&local_28h + (local_4i->f02 % 9) * 4), D_00BBDE3C);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008B6380, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 9) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00595975 ff7 func_00595975 */
void func_00595975(void)
{
    S_004A9F41_m10 *local_38j;
    s16 local_34h[2];
    s16 local_30i[2];
    s16 local_2Ci[2];
    s16 local_28g[2];
    s16 local_24d[2];
    s16 local_20e[2];
    s8 local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    S_00595975_m8 *local_8h;
    int local_4i;

    local_8h = (S_00595975_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!local_8h->f02) {
        D_00BBDD20 = (P_00BBDD20 *)D_00BBD690;
        for (local_10n = 0; local_10n < 21; local_10n++) {
            local_14a = local_10n * 8;
            local_18p = local_10n < 20 ? local_10n * 8 + 8 : 166;
            D_00BBDD20->f00 = 0x9000000;
            D_00BBDD20->f04 = 0x2e8080ff;
            D_00BBDD20->f16 = 268;
            D_00BBDD20->f1C = 1;
            D_00BBDD20->f0C = 1;
            D_00BBDD20->f24 = 254;
            D_00BBDD20->f14 = 254;
            D_00BBDD20->f15 = local_14a;
            D_00BBDD20->f0D = local_14a;
            D_00BBDD20->f25 = local_18p;
            D_00BBDD20->f1D = local_18p;
            D_00BBDD20->f12 = local_14a * D_0099E858 + *(int *)&D_0099C400;
            D_00BBDD20->f0A = D_00BBDD20->f12;
            D_00BBDD20->f22 = local_18p * D_0099E858 + *(int *)&D_0099C400;
            D_00BBDD20->f1A = D_00BBDD20->f22;
            D_00BBDD20++;
        }
        for (local_10n = 0; local_10n < 11; local_10n++) {
            local_14a = local_10n * 8;
            local_18p = local_10n * 8 + 8;
            D_00BBDD20->f00 = 0x9000000;
            D_00BBDD20->f04 = 0x2e8080ff;
            D_00BBDD20->f16 = 268;
            D_00BBDD20->f1C = 1;
            D_00BBDD20->f0C = 1;
            D_00BBDD20->f24 = 64;
            D_00BBDD20->f14 = 64;
            if (!local_10n) {
                D_00BBDD20->f15 = 1;
                D_00BBDD20->f0D = 1;
            } else {
                D_00BBDD20->f15 = local_14a;
                D_00BBDD20->f0D = local_14a;
            }
            D_00BBDD20->f25 = local_18p;
            D_00BBDD20->f1D = local_18p;
            D_00BBDD20->f12 = local_14a * D_0099E858 + *(int *)&D_0099C400;
            D_00BBDD20->f0A = D_00BBDD20->f12;
            D_00BBDD20->f22 = local_18p * D_0099E858 + *(int *)&D_0099C400;
            D_00BBDD20->f1A = D_00BBDD20->f22;
            D_00BBDD20++;
        }
        for (local_10n = 0; local_10n < 10; local_10n++) {
            local_14a = local_10n * 8;
            local_18p = local_10n < 9 ? local_10n * 8 + 8 : 78;
            D_00BBDD20->f00 = 0x9000000;
            D_00BBDD20->f04 = 0x2e8080ff;
            D_00BBDD20->f16 = 268;
            D_00BBDD20->f1C = 1;
            D_00BBDD20->f0C = 1;
            D_00BBDD20->f24 = 64;
            D_00BBDD20->f14 = 64;
            if (!local_10n) {
                D_00BBDD20->f15 = 1;
                D_00BBDD20->f0D = 1;
            } else {
                D_00BBDD20->f15 = local_14a;
                D_00BBDD20->f0D = local_14a;
            }
            D_00BBDD20->f25 = local_18p;
            D_00BBDD20->f1D = local_18p;
            D_00BBDD20->f12 = (local_14a + 88) * D_0099E858 + *(int *)&D_0099C400;
            D_00BBDD20->f0A = D_00BBDD20->f12;
            D_00BBDD20->f22 = (local_18p + 88) * D_0099E858 + *(int *)&D_0099C400;
            D_00BBDD20->f1A = D_00BBDD20->f22;
            D_00BBDD20++;
        }
        local_24d[0] = 0;
        local_24d[1] = 0;
        local_20e[0] = 256;
        local_20e[1] = 166;
        local_2Ci[0] = 512;
        local_2Ci[1] = 0;
        local_28g[0] = 65;
        local_28g[1] = 88;
        local_34h[0] = 512;
        local_34h[1] = 176;
        local_30i[0] = 65;
        local_30i[1] = 88;
        switch (D_0099E20C) {
        case 0:
            local_2Ci[0] = 256;
            local_34h[0] = 256;
            local_34h[1] = 88;
            break;
        case 1:
            local_24d[0] = D_0099C3FC;
            local_24d[1] = D_0099C400;
            local_2Ci[0] = *(int *)&D_0099C3FC + 256;
            local_2Ci[1] = D_0099C400;
            local_34h[0] = *(int *)&D_0099C3FC + 256;
            local_34h[1] = *(int *)&D_0099C400 + 88;
            break;
        default:
            local_24d[0] = 0;
            local_24d[1] = 0;
            local_2Ci[0] = 512;
            local_2Ci[1] = 0;
            local_34h[0] = 512;
            local_34h[1] = 176;
        }
        if (D_0099F688) {
            local_38j = func_0042989E();
            if (local_38j) {
                if (!D_0099E240) {
                    local_38j->f108 = 0;
                }
                local_38j->f00 = 0;
                local_38j->fC8 = 1;
                local_38j->fCC = 12;
                local_38j->fD0 = 4;
                local_38j->fDC = local_24d[0];
                local_38j->fE0 = local_24d[1];
                local_38j->fE4 = local_20e[0];
                local_38j->fE8 = local_20e[1];
                local_38j->f10C = D_0099E858;
                local_38j->f110 = D_0099E858;
                D_008B60B4 = local_38j->f114;
            }
            local_38j = func_0042989E();
            if (local_38j) {
                local_38j->f108 = 0;
                local_38j->f00 = 0;
                local_38j->fC8 = 1;
                local_38j->fCC = 12;
                local_38j->fD0 = 4;
                local_38j->fDC = local_2Ci[0];
                local_38j->fE0 = local_2Ci[1];
                local_38j->fE4 = local_28g[0];
                local_38j->fE8 = local_28g[1];
                local_38j->f10C = D_0099E858;
                local_38j->f110 = D_0099E858;
                D_008B60B8 = local_38j->f114;
            }
            local_38j = func_0042989E();
            if (local_38j) {
                local_38j->f108 = 0;
                local_38j->f00 = 0;
                local_38j->fC8 = 1;
                local_38j->fCC = 12;
                local_38j->fD0 = 1;
                local_38j->fD0 = 4;
                local_38j->fDC = local_34h[0];
                local_38j->fE0 = local_34h[1];
                local_38j->fE4 = local_30i[0];
                local_38j->fE8 = local_30i[1];
                local_38j->f10C = D_0099E858;
                local_38j->f110 = D_0099E858;
                D_008B60BC = local_38j->f114;
            }
        }
    }
    local_4i = local_8h->f02;
    if (local_4i < 5) {
        local_1Cf = local_4i * 127 / 5 + 128;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            local_1Cf = local_4i * -127 / 5 + 255;
        } else {
            local_8h->f00 = 0xffff;
            return;
        }
    }
    if (local_8h->f02) {
        func_005BD3A6(local_1Cf - 128, 0, 0);
        D_00BBDD20 = (P_00BBDD20 *)D_00BBD690;
        for (local_Cj = 0; local_Cj < 21; local_Cj++) {
            local_14a = local_Cj * 8;
            local_18p = local_Cj < 20 ? local_Cj * 8 + 8 : 166;
            *(u8 *)((char *)D_00BBDD20 + 4) = local_1Cf;
            D_00BBDD20->f08 = func_00661FF8((local_14a + local_8h->f02 * 8) * 64) + 512 >> 10;
            D_00BBDD20->f10 = D_00BBDD20->f08 + 255;
            D_00BBDD20->f18 = func_00661FF8((local_18p + local_8h->f02 * 8) * 64) + 512 >> 10;
            D_00BBDD20->f20 = D_00BBDD20->f18 + 255;
            D_00BBDD20->f08 = D_00BBDD20->f08 * D_0099E858 + *(int *)&D_0099C3FC;
            D_00BBDD20->f10 = D_00BBDD20->f10 * D_0099E858 + *(int *)&D_0099C3FC;
            D_00BBDD20->f18 = D_00BBDD20->f18 * D_0099E858 + *(int *)&D_0099C3FC;
            D_00BBDD20->f20 = D_00BBDD20->f20 * D_0099E858 + *(int *)&D_0099C3FC;
            func_00666D6A(11, 4, func_00429924(D_008B60B4));
            func_00666D6A(11, 1, func_00429924(D_008B60B4));
            func_006669F7(0.1f, 1.0f);
            func_00669EEE((S_00669EEE_m64 *)D_00BBDD20);
            D_00BBDD20++;
        }
        for (local_Cj = 0; local_Cj < 11; local_Cj++) {
            local_14a = local_Cj * 8;
            local_18p = local_Cj * 8 + 8;
            *(u8 *)((char *)D_00BBDD20 + 4) = local_1Cf;
            D_00BBDD20->f08 = (func_00661FF8((local_14a + local_8h->f02 * 8) * 64) + 512 >> 10) + 255;
            D_00BBDD20->f10 = D_00BBDD20->f08 + 65;
            D_00BBDD20->f18 = (func_00661FF8((local_18p + local_8h->f02 * 8) * 64) + 512 >> 10) + 255;
            D_00BBDD20->f20 = D_00BBDD20->f18 + 65;
            D_00BBDD20->f08 = D_00BBDD20->f08 * D_0099E858 + *(int *)&D_0099C3FC;
            D_00BBDD20->f10 = D_00BBDD20->f10 * D_0099E858 + *(int *)&D_0099C3FC;
            D_00BBDD20->f18 = D_00BBDD20->f18 * D_0099E858 + *(int *)&D_0099C3FC;
            D_00BBDD20->f20 = D_00BBDD20->f20 * D_0099E858 + *(int *)&D_0099C3FC;
            func_00666D6A(11, 4, func_00429924(D_008B60B8));
            func_00666D6A(11, 1, func_00429924(D_008B60B8));
            func_006669F7(0.1f, 1.0f);
            func_00669EEE((S_00669EEE_m64 *)D_00BBDD20);
            D_00BBDD20++;
        }
        for (local_Cj = 0; local_Cj < 10; local_Cj++) {
            local_14a = local_Cj * 8 + 88;
            local_18p = local_Cj < 9 ? local_Cj * 8 + 96 : 166;
            *(u8 *)((char *)D_00BBDD20 + 4) = local_1Cf;
            D_00BBDD20->f08 = (func_00661FF8((local_14a + local_8h->f02 * 8) * 64) + 512 >> 10) + 255;
            D_00BBDD20->f10 = D_00BBDD20->f08 + 65;
            D_00BBDD20->f18 = (func_00661FF8((local_18p + local_8h->f02 * 8) * 64) + 512 >> 10) + 255;
            D_00BBDD20->f20 = D_00BBDD20->f18 + 65;
            D_00BBDD20->f08 = D_00BBDD20->f08 * D_0099E858 + *(int *)&D_0099C3FC;
            D_00BBDD20->f10 = D_00BBDD20->f10 * D_0099E858 + *(int *)&D_0099C3FC;
            D_00BBDD20->f18 = D_00BBDD20->f18 * D_0099E858 + *(int *)&D_0099C3FC;
            D_00BBDD20->f20 = D_00BBDD20->f20 * D_0099E858 + *(int *)&D_0099C3FC;
            func_00666D6A(11, 4, func_00429924(D_008B60BC));
            func_00666D6A(11, 1, func_00429924(D_008B60BC));
            func_006669F7(0.1f, 1.0f);
            func_00669EEE((S_00669EEE_m64 *)D_00BBDD20);
            D_00BBDD20++;
        }
    }
    if (!D_00DB2454) {
        local_8h->f02++;
    }
}

/* @draft 0x00596672 ff7 func_00596672 */
void func_00596672(void)
{
    S_00596672_m8 *local_8a;
    int local_4i;

    local_8a = (S_00596672_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BBDE38 & 1)) {
        D_00BBDE38 |= 1;
        D_00BBDD58 = (P_00BBDD58 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        local_4i = local_8a->f02;
        if (local_4i < 30) {
            D_00BBDE12 = local_4i * -0x7d0 / 30;
        } else {
            local_4i -= 30;
            if (local_4i < 100) {
            } else {
                local_4i -= 100;
                if (local_4i < 15) {
                    D_00BBDE10 = D_00BBDE10;
                    D_00BBDE12 += -10;
                    D_00BBDE14 += 0xffec;
                } else {
                    local_4i -= 15;
                    if (local_4i < 3) {
                        D_00BBDE10 = D_00BBDE10;
                        D_00BBDE12 += 1000;
                        D_00BBDE14 += 0x7d0;
                    } else {
                        local_4i -= 3;
                        if (local_4i < 20) {
                            D_00BBDE10 = 0;
                            D_00BBDE12 = 500;
                            D_00BBDE14 = local_4i * 0x7530 / 20 - 0x1388;
                        } else {
                            local_8a->f00 = 0xffff;
                            return;
                        }
                    }
                }
            }
        }
        func_00663133((S_00663133_8 *)D_00BBDE18);
        func_006631C7((S_00660E0B_8 *)D_00BBDE18);
        func_0066298C((P_009E5084 *)&D_00BBDE10, (P_00A21A58 *)D_00BBDD58, (int *)((int)D_00BBDD58 + 16));
        D_00BD7A52 = D_00BBDD58->f00;
        D_00BD7A54 = D_00BBDD58->f04;
        D_00BD7A56 = D_00BBDD58->f08;
        local_8a->f02++;
    }
}

/* @draft 0x00596853 ff7 func_00596853 */
void func_00596853(void)
{
    int local_Cb;
    S_00596853_m8 *local_8;
    int local_4i;

    local_8 = (S_00596853_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BBD684 & 1)) {
        D_00BBD684 |= 1;
        D_00BBDD74 = func_00660AC0(0);
    }
    local_Cb = local_8->f02 & 1 ? 0 : 0x800;
    local_4i = local_8->f02;
    if (local_4i < 15) {
        local_Cb = (local_Cb - 0x1000) * local_4i / 15 + 0x1000;
        if (!D_00DB2454) {
            D_00BBD662 = D_00BBD662;
            D_00BBD666 -= 10;
            D_00BBD66A -= 20;
        }
    } else {
        local_4i -= 15;
        if (local_4i < 3) {
            local_Cb = 0;
            if (!D_00DB2454) {
                D_00BBD662 = D_00BBD662;
                D_00BBD666 += 1000;
                D_00BBD66A += 0x7d0;
            }
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)&D_00BBDD68, (S_005D2B8F_C *)&D_00BBD650);
    func_00662E50((S_005D2B8F_C *)&D_00BBD650, (P_00A97BB4 *)&D_00BBDDA0);
    func_00661945((S_005D2B8F_C *)D_00BBDD78, (char *)&D_00BBD650, (S_00660E0B_8 *)D_00BBDD74);
    func_00663133((S_00663133_8 *)D_00BBDD74);
    func_006631C7((S_00660E0B_8 *)D_00BBDD74);
    func_00662E1F(0, 0, 0);
    D_008B63BA = local_Cb;
    func_00666D40();
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(15, D_00BBDE3C));
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(16, D_00BBDE3C));
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(17, D_00BBDE3C));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(18, D_00BBDE3C));
    D_00BEC990 = func_0059436B((S_0059436B_8 *)D_008B63B0, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
        D_00BBDD6C += local_8->f02 * 48 / 18 + 16;
        D_00BBDDA8 = local_8->f02 * 0x700 / 15 + 256;
    }
}

/* @draft 0x00596AEE ff7 func_00596AEE */
void func_00596AEE(void)
{
    int local_Cb;
    S_00596AEE_m8 *local_8;
    int local_4i;

    local_8 = (S_00596AEE_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BBDDD8 & 1)) {
        D_00BBDDD8 |= 1;
        D_00BBDD5C = (S_00660E0B_8 *)func_00660AC0(0);
    }
    D_008B63C0 = func_00688905(13, D_00BBDE3C);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        D_008B63CA = local_4i * -0x1000 / 10 + 0x1000;
    } else {
        local_4i -= 10;
        if (local_4i < 10) {
            D_008B63CA = (local_4i << 12) / 10;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    local_Cb = (local_8->f02 << 12) / 20;
    D_00BBDD5C->f26 = local_8->f14 * ((func_00661FF8(local_Cb / 4) * 0x3000 >> 12) + 0x1000) >> 12;
    D_00BBDD5C->f1E = D_00BBDD5C->f26;
    D_00BBDD5C->f22 = local_8->f14;
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)D_00BBDD5C);
    D_00BBDD5C->f12 = local_8->f04;
    D_00BBDD5C->f16 = local_8->f06;
    D_00BBDD5C->f1A = local_8->f08;
    func_00662E50((S_005D2B8F_C *)D_00BBDD5C, (P_00A97BB4 *)((int)D_00BBDD5C + 30));
    func_00661945((S_005D2B8F_C *)D_00BBDD78, (char *)D_00BBDD5C, D_00BBDD5C);
    func_00663133((S_00663133_8 *)D_00BBDD5C);
    func_006631C7(D_00BBDD5C);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008B63C0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
        local_8->f0E += 128;
    }
}

/* @draft 0x00596D15 ff7 func_00596D15 */
void func_00596D15(void)
{
    S_00596D15_m4 *local_4i;

    local_4i = (S_00596D15_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00BBDD64 & 1)) {
        D_00BBDD64 |= 1;
        D_00BBDD70 = (P_00BADF18 *)func_00660AC0(0);
    }
    D_008B63D0 = func_00688985(14, D_00BBDE3C);
    D_008B63D4 = func_00688945(14, D_00BBDE3C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_008B63DC = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008B63D0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 16) {
            local_4i->f00 = 0xffff;
        } else {
            func_006617FF((S_005D2B8F_C *)D_00BBDE18, (P_009E5084 *)((int)local_4i + 12), D_00BBDD70);
            local_4i->f04 -= D_00BBDD70->f00;
            local_4i->f06 += D_00BBDD70->f02;
            local_4i->f08 -= D_00BBDD70->f04;
            local_4i->f0C = local_4i->f0C * 0xf00 >> 12;
            local_4i->f0E = local_4i->f0E * 0xf00 >> 12;
            local_4i->f10 = (local_4i->f10 * 0xf00 >> 12) + 5;
        }
    }
}
