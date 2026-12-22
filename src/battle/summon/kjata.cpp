#include "game.h"

/* @draft 0x004F9760 ff7 func_004F9760 */
void func_004F9760(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B3C9EC) {
        local_E4o = 31;
        local_4i = (S_00428FFC_mC *)D_00870B88;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/KJATA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B3C9EC, local_18e);
        func_0073F54D(D_0084DCE0);
    }
}

/* @draft 0x004F9801 ff7 func_004F9801 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_004F9801(int arg0, int arg1)
{
    memcpy((char *)&D_0084DCF8, D_0084F320, 0x1624);
    D_00B3C9DA = 0;
    D_00B3C9D6 = D_00B3C9DA;
    D_00B3C9D2 = D_00B3C9D6;
    D_00B3C124 = 0;
    D_00B3C122 = D_00B3C124;
    D_00B3C120 = D_00B3C122;
    D_00B3C9E0 = 0;
    D_00B3C0A8 = 0;
    D_00B3C9E4 = 0;
    D_00B3C0AC = 0;
    D_00B3B4B0 = 0;
    func_004F9760();
    func_004F98A7(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004F98A7 ff7 func_004F98A7 */
void func_004F98A7(int arg0, int arg1)
{
    int local_8a;
    s16 local_4i;

    func_005BFE39(D_00B3C114 = arg0, (S_005BFE39_C *)(int)&local_8a);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00B3C122 = 0x800;
    }
    func_00662598((P_009E5084 *)&D_00B3C120, (S_005D2B8F_C *)&D_00B3C9C0);
    D_00B3C9DA = local_4i;
    D_00B3C12C = (S_004FEBB8_18 *)D_00850948;
    D_00B3C1EC = (S_004FD556_18 *)((int)D_00B3C12C + 0x8c0);
    if (rand() & 0x100) {
        func_004F997D((int)D_00870E80, (int)&D_00B3C9C0, arg1);
    } else {
        func_004F997D((int)D_00871008, (int)&D_00B3C9C0, arg1);
    }
    func_005BEBC0((int)func_004FAA1C);
    D_00BEE214 |= 8;
}

/* @draft 0x004F997D ff7 func_004F997D */
void func_004F997D(int arg0, int arg1, int arg2)
{
    S_004F997D_m4 *local_4i;

    local_4i = (S_004F997D_m4 *)(func_005BEBC0((int)func_004F99BD) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x004F99BD ff7 func_004F99BD */
void func_004F99BD(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_004F99BD_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_004F99BD_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_004F99BD_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_004F99BD_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00B3C98A = 0;
            D_00B3C0DA = 0;
            D_00B3C994 = 0xffff;
            D_00B3C0E4 = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00B3C98A || !D_00B3C0DA) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00B3C134 = (P_00B3C134 *)&D_00B3C988;
                D_00B3C160 = (P_00B3C160 *)&D_00B3C0D8;
            } else {
                D_00B3C134 = (P_00B3C134 *)&D_00B3C0D8;
                D_00B3C160 = (P_00B3C160 *)&D_00B3C988;
            }
            D_00B3C134->f00 = local_12C & ~0xc0;
            switch ((u32)D_00B3C134->f00) {
            case 0:
                D_00B3C134->f02 = func_004FA903((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00B3C134->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B3C134->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B3C134->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00B3C134->f02 = func_004FA903((int *)((int)local_Ci + 12));
                D_00B3C134->f20 = (*local_Ci->f0C - D_00B3C134->f10) / D_00B3C134->f02;
                local_Ci->f0C++;
                D_00B3C134->f22 = (*local_Ci->f0C - D_00B3C134->f12) / D_00B3C134->f02;
                local_Ci->f0C++;
                D_00B3C134->f24 = (*local_Ci->f0C - D_00B3C134->f14) / D_00B3C134->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00B3C160->f10 - D_00B3C134->f10;
                local_18e->f02 = D_00B3C160->f12 - D_00B3C134->f12;
                local_18e->f04 = D_00B3C160->f14 - D_00B3C134->f14;
                D_00B3C134->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00B3C134 + 24) = *(Block8 *)((char *)D_00B3C134 + 16);
                D_00B3C134->f02 = func_004FA903((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B3C134->f20 = (local_18e->f00 - D_00B3C134->f10) / D_00B3C134->f02;
                D_00B3C134->f22 = (local_18e->f02 - D_00B3C134->f12) / D_00B3C134->f02;
                D_00B3C134->f24 = (local_18e->f04 - D_00B3C134->f14) / D_00B3C134->f02;
                switch (D_00B3C160->f00) {
                case 2:
                    local_20f->f00 = D_00B3C160->f10 + D_00B3C160->f20 * D_00B3C160->f02;
                    local_20f->f02 = D_00B3C160->f12 + D_00B3C160->f22 * D_00B3C160->f02;
                    local_20f->f04 = D_00B3C160->f14 + D_00B3C160->f24 * D_00B3C160->f02;
                    break;
                default:
                    local_20f->f00 = D_00B3C160->f10;
                    local_20f->f02 = D_00B3C160->f12;
                    local_20f->f04 = D_00B3C160->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00B3C134->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00B3C134->f04) / D_00B3C134->f02;
                break;
            case 4:
                D_00B3C134->f02 = func_004FA903((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00B3C134->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00B3C134->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00B3C134->f14;
                local_Ci->f0C++;
                D_00B3C134->f18 = (local_18e->f00 - D_00B3C134->f20 * D_00B3C134->f02) * 2 / (D_00B3C134->f02 * D_00B3C134->f02);
                D_00B3C134->f1A = (local_18e->f02 - D_00B3C134->f22 * D_00B3C134->f02) * 2 / (D_00B3C134->f02 * D_00B3C134->f02);
                D_00B3C134->f1C = (local_18e->f04 - D_00B3C134->f24 * D_00B3C134->f02) * 2 / (D_00B3C134->f02 * D_00B3C134->f02);
                break;
            case 5:
                D_00B3C134->f02 = func_004FA903((int *)((int)local_Ci + 12));
                D_00B3C134->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B3C134->f04 = 0;
                D_00B3C134->f08 = 0x1000 / D_00B3C134->f02;
                D_00B3C134->f18 = D_00B3C134->f10;
                D_00B3C134->f1A = D_00B3C134->f12;
                D_00B3C134->f1C = D_00B3C134->f14;
                D_00B3C134->f20 = *local_Ci->f0C - D_00B3C134->f10;
                local_Ci->f0C++;
                D_00B3C134->f22 = *local_Ci->f0C - D_00B3C134->f12;
                local_Ci->f0C++;
                D_00B3C134->f24 = *local_Ci->f0C - D_00B3C134->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00B3C134->f0C = *local_Ci->f0C++)) {
                    D_00B3C134->f0C = local_Ci->f14;
                }
                D_00B3C134->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00B3C134->f0C = 0xffff;
                break;
            case 9:
                D_00B3C134->f02 = func_004FA903((int *)((int)local_Ci + 12));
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
        D_00B3C134 = (P_00B3C134 *)&D_00B3C988;
        D_00B3C160 = (P_00B3C160 *)&D_00B3C0D8;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00B3C134->f00) {
            case 0:
                break;
            case 4:
                D_00B3C134->f20 += D_00B3C134->f18;
                D_00B3C134->f22 += D_00B3C134->f1A;
                D_00B3C134->f24 += D_00B3C134->f1C;
            case 2:
                D_00B3C134->f10 += D_00B3C134->f20;
                D_00B3C134->f12 += D_00B3C134->f22;
                D_00B3C134->f14 += D_00B3C134->f24;
                break;
            case 3:
                D_00B3C134->f18 += D_00B3C134->f20;
                D_00B3C134->f1A += D_00B3C134->f22;
                D_00B3C134->f1C += D_00B3C134->f24;
                D_00B3C134->f04 += D_00B3C134->f08;
                local_8h->f00 = D_00B3C160->f10 - D_00B3C134->f18;
                local_8h->f04 = D_00B3C160->f12 - D_00B3C134->f1A;
                local_8h->f08 = D_00B3C160->f14 - D_00B3C134->f1C;
                func_00663433(local_8h, local_18e);
                D_00B3C134->f10 = D_00B3C160->f10 - (local_18e->f00 * D_00B3C134->f04 >> 12);
                D_00B3C134->f12 = D_00B3C160->f12 - (local_18e->f02 * D_00B3C134->f04 >> 12);
                D_00B3C134->f14 = D_00B3C160->f14 - (local_18e->f04 * D_00B3C134->f04 >> 12);
                break;
            case 5:
                D_00B3C134->f04 += D_00B3C134->f08;
                local_4i = D_00B3C134->f04;
                local_4i = func_004FA93D(local_4i, D_00B3C134->f28);
                D_00B3C134->f10 = D_00B3C134->f18 + (D_00B3C134->f20 * local_4i >> 12);
                D_00B3C134->f12 = D_00B3C134->f1A + (D_00B3C134->f22 * local_4i >> 12);
                D_00B3C134->f14 = D_00B3C134->f1C + (D_00B3C134->f24 * local_4i >> 12);
            }
            D_00B3C134->f02--;
            D_00B3C134 = (P_00B3C134 *)&D_00B3C0D8;
            D_00B3C160 = (P_00B3C160 *)&D_00B3C988;
        }
    }
    if (local_Ci->f10) {
        if (D_00B3C988 != 9) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00B3C994 == -1) {
                func_0066298C((P_009E5084 *)&D_00B3C998, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B3C998, local_8h);
                if (D_00B3C996 != -1) {
                    func_005D2D70(D_00B3C994, D_00B3C996, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B3C994].f166;
                    local_18e->f02 = D_00BD2828[D_00B3C994].f168;
                    local_18e->f04 = D_00BD2828[D_00B3C994].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00B3C0D8 != 9) {
            if (D_00B3C0E4 == -1) {
                func_0066298C((P_009E5084 *)&D_00B3C0E8, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B3C0E8, local_8h);
                if (D_00B3C0E6 != -1) {
                    func_005D2D70(D_00B3C0E4, D_00B3C0E6, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B3C0E4].f166;
                    local_18e->f02 = D_00BD2828[D_00B3C0E4].f168;
                    local_18e->f04 = D_00BD2828[D_00B3C0E4].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00B3C988 != 9) {
            *(int *)&D_00BE3808 = D_00B3C998;
            *(int *)&D_00BE380C = D_00B3C99C;
        }
        if (D_00B3C0D8 != 9) {
            *(int *)&D_00BEC850 = D_00B3C0E8;
            *(int *)&D_00BEC854 = D_00B3C0EC;
        }
    }
}

/* @draft 0x004FA903 ff7 func_004FA903 */
s16 func_004FA903(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00B3C07E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x004FA93D ff7 func_004FA93D */
int func_004FA93D(int arg0, int arg1)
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

/* @draft 0x004FAA1C ff7 func_004FAA1C */
void func_004FAA1C(void)
{
    int unused_24e;
    S_004FAA1C_m20 *local_20i;
    int unused_1C;
    int local_18e;
    S_004FAA1C_m14 *local_14c;
    S_004FAA1C_m10 *local_10a;
    int local_Cj;
    int unused_8l[2];

    local_10a = (S_004FAA1C_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3B4AC & 1)) {
        D_00B3B4AC |= 1;
        D_00B3C1FC = (P_00B3C1FC *)func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00B3C9C0, (S_00660E0B_8 *)D_00B3C138);
    if (D_00DB2454) {
    } else {
        local_Cj = local_10a->f02;
        if (local_Cj < 5) {
            if (!local_Cj) {
                D_00BF7578 = 64;
                D_00BF7579 = 64;
                D_00BF757A = 0;
                func_005BFBD5(0xa00, 5);
                func_005BEBC0((int)func_005012E7);
            }
        } else {
            local_Cj -= 5;
            if (local_Cj < 10) {
                if (!local_Cj) {
                    local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FB203) * 32 + (int)&D_00BECDC8[0].f00);
                    local_20i->f00 = 10;
                    local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FB8D3) * 32 + (int)&D_00BECDC8[0].f00);
                    local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FCB8C) * 32 + (int)&D_00BECDC8[0].f00);
                }
                if (local_Cj == 5) {
                    func_005BFF63(34, 64, 1);
                }
            } else {
                local_Cj -= 10;
                if (local_Cj < 35) {
                    if (!local_Cj) {
                        func_005BEBC0((int)func_004FCDE1);
                    }
                } else {
                    local_Cj -= 35;
                    if (local_Cj < 30) {
                        if (local_Cj == 15) {
                            func_004FB0DF((int *)D_00871470, 5);
                            local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FD098) * 32 + (int)&D_00BECDC8[0].f00);
                        }
                    } else {
                        local_Cj -= 30;
                        if (local_Cj < 20) {
                            if (local_Cj == 10) {
                                local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FE63C) * 32 + (int)&D_00BECDC8[0].f00);
                                func_005BFF63(34, 64, 0);
                            }
                            if (local_Cj == 15) {
                                local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FE920) * 32 + (int)&D_00BECDC8[0].f00);
                                local_20i->f04 = 0;
                                local_20i->f06 = 0xfc18;
                                local_20i->f08 = 0;
                            }
                        } else {
                            local_Cj -= 20;
                            if (local_Cj < 20) {
                            } else {
                                local_Cj -= 20;
                                if (local_Cj < 15) {
                                    if (!local_Cj) {
                                        func_004FB0DF((int *)D_00871474, 5);
                                        local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FEA3E) * 32 + (int)&D_00BECDC8[0].f00);
                                    }
                                } else {
                                    local_Cj -= 15;
                                    if (local_Cj < 30) {
                                        if (!local_Cj) {
                                            local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FEECA) * 32 + (int)&D_00BECDC8[0].f00);
                                            local_20i->f08 = 0;
                                            local_20i->f06 = 0;
                                            local_20i->f04 = 0;
                                            local_20i->f10 = 0;
                                            local_20i->f0E = 0;
                                            local_20i->f0C = 0;
                                            local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FF152) * 32 + (int)&D_00BECDC8[0].f00);
                                            local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_00500283) * 32 + (int)&D_00BECDC8[0].f00);
                                        }
                                    } else {
                                        local_Cj -= 30;
                                        if (local_Cj < 25) {
                                            if (!local_Cj) {
                                                func_004FB0DF((int *)D_00B3CA14, 5);
                                                func_004FF52E();
                                                local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FF79E) * 32 + (int)&D_00BECDC8[0].f00);
                                            }
                                            if (local_Cj == 1) {
                                                local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FF562) * 32 + (int)&D_00BECDC8[0].f00);
                                            }
                                            if (!local_Cj) {
                                                local_14c = func_005BFA10(7);
                                                local_14c->f10 = 4;
                                                local_14c->f0C = (int)D_00850948;
                                            }
                                            if (local_Cj == 15) {
                                                func_005BFF63(34, 64, 2);
                                                func_0073BF7B(623, 1);
                                                func_0073BF7B(624, 1);
                                                func_0073BF7B(625, 1);
                                            }
                                        } else {
                                            local_Cj -= 25;
                                            if (local_Cj < 25) {
                                            } else {
                                                local_Cj -= 25;
                                                if (local_Cj < 15) {
                                                    if (!local_Cj) {
                                                        local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FFC0A) * 32 + (int)&D_00BECDC8[0].f00);
                                                        local_20i = (S_004FAA1C_m20 *)(func_005BEBC0((int)func_004FFF8F) * 32 + (int)&D_00BECDC8[0].f00);
                                                    }
                                                    if (local_Cj == 14) {
                                                        local_14c = func_005BFA10(1);
                                                        func_00663133((S_00663133_8 *)&D_00B3C9C0);
                                                        func_006631C7((S_00660E0B_8 *)&D_00B3C9C0);
                                                        func_0066298C((P_009E5084 *)D_00871478, (P_00A21A58 *)D_00B3C1FC, (int *)((int)D_00B3C1FC + 16));
                                                        local_14c->f04 = D_00B3C1FC->f00;
                                                        local_14c->f06 = D_00B3C1FC->f04;
                                                        local_14c->f08 = D_00B3C1FC->f08;
                                                        local_14c->f10 = D_00B3C122 + 0x800;
                                                        D_00BD78F2 = 0xd00;
                                                    }
                                                } else {
                                                    local_Cj -= 15;
                                                    if (local_Cj < 30) {
                                                        if (!local_Cj) {
                                                            func_005BFBD5(0, 10);
                                                        }
                                                    } else {
                                                        local_Cj -= 30;
                                                        if (local_Cj < 45) {
                                                            if (!local_Cj) {
                                                                func_005BEBC0((int)func_005004EF);
                                                                func_005BFCAE(0x3f0, 0, 0, (int)func_00500F0F);
                                                            }
                                                            if (local_Cj == 8) {
                                                                func_0050116F(120, 0, 20, 10);
                                                                func_005BFF63(34, 64, 3);
                                                                func_0073BF7B(626, 0);
                                                                func_0073BF7B(627, 0);
                                                                func_0073BF7B(628, 0);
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
        local_Cj -= 45;
        if (local_Cj < 30) {
            if (!local_Cj) {
                for (local_18e = 0; local_18e < 10; local_18e++) {
                    if (D_00B3C114 & 1 << local_18e) {
                        func_005C00C8(local_18e);
                    }
                }
            }
            if (local_Cj == 28) {
                local_14c = func_005BFA10(2);
            }
        } else {
            D_00BEE214 = 0;
            local_10a->f00 = 0xffff;
            if (D_00870E78 >= 0) {
                func_00429868(D_00870E78);
                D_00870E78 = -1;
            }
            func_0073BF7B(629, 2);
            func_0073BF7B(630, 2);
            func_0073BF7B(631, 2);
            func_0073BF7B(632, 3);
            func_0073BF7B(633, 3);
            func_0073BF7B(634, 3);
        }
        local_10a->f02++;
    }
}

/* Four bytes that are copied whole. */
struct TaskWord {
    u8 bytes[4];
};

/* WHAT IT DOES: Starts a task that moves the shared colour to a new one.
 * HOW: The task gets the present colour, the new one as one word, and a step so that it takes the given
 *      number of frames.
 * Entry: the colour, the number of frames. Exit: nothing. */
/* @implements 0x004FB0DF ff7 func_004FB0DF */
void func_004FB0DF(int *arg0, int arg1)
{
    S_004FB0DF_m4 *local_4i;

    local_4i = (S_004FB0DF_m4 *)(func_005BEBC0((int)func_004FB149) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = D_00BF7578;
    local_4i->f05 = D_00BF7579;
    local_4i->f06 = D_00BF757A;
    *(TaskWord *)&local_4i->f08 = *(TaskWord *)arg0;
    local_4i->f0C = 0;
    local_4i->f0E = 0x1000 / arg1;
}

/* @draft 0x004FB149 ff7 func_004FB149 */
void func_004FB149(void)
{
    u8 local_8a[4];
    S_004FB149_m4 *local_4i;

    local_4i = (S_004FB149_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f0C += local_4i->f0E;
        if (local_4i->f0C >= 0x1000) {
            local_4i->f0C = 0x1000;
            local_4i->f00 = 0xffff;
        }
        func_00662E1F(local_4i->f08, local_4i->f09, local_4i->f0A);
        func_0066BCF7((S_0066BCF7_8 *)((int)local_4i + 4), local_4i->f0C, (P_00A76A28 *)(int)local_8a);
        D_00BF7578 = local_8a[0];
        D_00BF7579 = local_8a[1];
        D_00BF757A = local_8a[2];
    }
}

/* @draft 0x004FB203 ff7 func_004FB203 */
void func_004FB203(void)
{
    int local_14i;
    S_004FB203_m10 *local_10d;
    int local_Cf;
    S_004FB203_m8 *local_8f;
    int local_4i;

    local_8f = (S_004FB203_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!(local_8f->f02 % 1)) {
        for (local_Cf = 0; local_Cf < 2; local_Cf++) {
            local_10d = (S_004FB203_m10 *)(func_005BEBC0((int)func_004FB36C) * 32 + (int)&D_00BECDC8[0].f00);
            local_10d->f08 = 0;
            local_10d->f04 = 0;
            local_10d->f06 = 0xd8f0;
            D_00B3B4B0 = D_00B3B4B0 + (rand() & 0x3ff) + 512;
            if (0) {
                local_14i = 800;
            } else {
                local_14i = rand() % 700 + 100;
            }
            local_4i = local_14i;
            local_10d->f0C = local_4i * func_00661FF8(D_00B3B4B0) >> 12;
            local_10d->f0E = 1000;
            local_10d->f10 = local_4i * func_00661FBD(D_00B3B4B0) >> 12;
            local_10d->f16 = 10;
            local_8f->f00--;
            if (!local_8f->f00) {
                local_8f->f00 = 0xffff;
                return;
            }
        }
    }
    local_8f->f02++;
}

/* @draft 0x004FB36C ff7 func_004FB36C */
void func_004FB36C(void)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int unused_18n;
    int local_14p;
    S_004FB36C_m10 *local_10a;
    S_004FB36C_mC *local_Cj;
    S_004FB36C_m8 *local_8h;
    int local_4i;

    local_Cj = (S_004FB36C_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3B4A0 & 1)) {
        D_00B3B4A0 |= 1;
        D_00B3C204 = (P_00B3C204 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    local_10a = (S_004FB36C_m10 *)(D_00B3C9E0 * 20 + (int)&D_00B3B4B8[0].f00);
    if (!local_Cj->f02) {
        local_10a->f00 = 0;
        local_10a->f01 = (rand() & 0xf) + 16;
        local_10a->f02 = D_00B3C0A8;
        local_10a->f0C = local_Cj->f04;
        local_10a->f0E = local_Cj->f06;
        local_10a->f10 = local_Cj->f08;
        local_10a->f0A = 0;
        local_10a->f08 = 0;
        if (0) {
            local_1Ch = 500;
        } else {
            local_1Ch = rand() % 500;
        }
        local_10a->f04 = local_1Ch;
        if (0) {
            local_20g = 0x5dc;
        } else {
            local_20g = rand() % 300 + 0x4b0;
        }
        local_10a->f06 = local_20g;
        local_10a->f03 = 0;
        local_10a++;
        local_8h = (S_004FB36C_m8 *)(D_00B3C0A8 * 12 + (int)D_00B3C170);
        local_8h->f02 = 0;
        local_8h->f00 = 0;
        local_8h->f06 = 0;
        local_8h->f0A = 0;
        local_Cj->f00 = D_00B3C9E0;
        D_00B3C9E0++;
        D_00B3C0A8++;
    }
    for (local_14p = 0; local_14p < 2; local_14p++) {
        local_Cj->f04 += local_Cj->f0C;
        local_Cj->f06 += local_Cj->f0E;
        local_Cj->f08 += local_Cj->f10;
        local_Cj->f0C = local_Cj->f0C * 0xe00 >> 12;
        local_Cj->f10 = local_Cj->f10 * 0xe00 >> 12;
        local_10a->f00 = local_Cj->f00;
        local_10a->f01 = rand() & 0xf | 0x10;
        local_10a->f0C = local_Cj->f04;
        local_10a->f0E = local_Cj->f06;
        local_10a->f10 = local_Cj->f08;
        local_10a->f0A = 0;
        local_10a->f08 = 0;
        if (0) {
            local_24f = 500;
        } else {
            local_24f = rand() % 500;
        }
        local_10a->f04 = local_24f;
        if (0) {
            local_28h = 0x5dc;
        } else {
            local_28h = rand() % 300 + 0x4b0;
        }
        local_10a->f06 = local_28h;
        local_10a->f03 = 0;
        D_00B3B4B8[local_Cj->f00].f01 &= 0xf;
        local_Cj->f00 = D_00B3C9E0;
        D_00B3C9E0++;
        local_Cj->f02++;
        if (local_Cj->f02 >= 14) {
            local_Cj->f00 = 0xffff;
            break;
        }
        local_Cj->f16--;
        if (!local_Cj->f16) {
            if (local_Cj->f02 == 10) {
                local_10a->f01 &= 0xf;
                local_10a->f03 = 128;
            }
            local_4i = rand() % (14 - local_Cj->f02) + 1;
            for (local_14p = 0; local_14p < local_4i + 1; local_14p++) {
                local_Cj->f00 = D_00B3B4B8[local_Cj->f00].f00;
            }
            local_Cj->f04 = D_00B3B4B8[local_Cj->f00].f0C;
            local_Cj->f06 = D_00B3B4B8[local_Cj->f00].f0E;
            local_Cj->f08 = D_00B3B4B8[local_Cj->f00].f10;
            D_00B3C204->f00 = local_Cj->f04 - D_00B3B4B8[D_00B3B4B8[local_Cj->f00].f00].f0C;
            D_00B3C204->f02 = local_Cj->f06 - D_00B3B4B8[D_00B3B4B8[local_Cj->f00].f00].f0E;
            D_00B3C204->f04 = local_Cj->f08 - D_00B3B4B8[D_00B3B4B8[local_Cj->f00].f00].f10;
            D_00B3C204->f08 = 0;
            D_00B3C204->f0A = 0;
            if (0) {
                local_2C = 512;
            } else {
                local_2C = rand() % 384 + 128;
            }
            D_00B3C204->f0C = local_2C;
            if (D_00B3C204->f00 < 0) {
                D_00B3C204->f0C = -D_00B3C204->f0C;
            }
            func_00662598((P_009E5084 *)((int)D_00B3C204 + 8), (S_005D2B8F_C *)((int)D_00B3C204 + 16));
            func_006617FF((S_005D2B8F_C *)((int)D_00B3C204 + 16), (P_009E5084 *)D_00B3C204, (P_00BADF18 *)((int)local_Cj + 12));
            local_Cj->f16 = local_4i;
        }
        local_10a++;
    }
}

/* @draft 0x004FB8D3 ff7 func_004FB8D3 */
void func_004FB8D3(void)
{
    int local_18;
    int unused_14a;
    int local_10e;
    int local_Cg;
    S_004FB8D3_m8 *local_8g;
    int local_4i;

    local_8g = (S_004FB8D3_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C070 & 1)) {
        D_00B3C070 |= 1;
        D_00B3C164 = (P_009E5084 *)func_00660AC0(0);
    }
    local_4i = local_8g->f02;
    if (local_4i < 45) {
        if (!D_00DB2454) {
            func_004FC651();
        }
        func_004FBFB8();
    } else {
        local_4i -= 45;
        if (local_4i < 15) {
            if (!local_4i) {
                func_004FC8BD();
            }
            local_10e = (local_4i << 12) / 15;
            local_Cg = func_004FA93D(local_10e, 960);
            local_18 = local_10e < 0x800 ? 0 : local_10e - 0x800;
            func_00661945((S_005D2B8F_C *)D_00B3C138, D_00870E48, (S_00660E0B_8 *)((int)D_00B3C164 + 24));
            D_00B3C164->f00 = 0 * local_4i >> 12;
            D_00B3C164->f02 = local_10e << 12 >> 12;
            D_00B3C164->f04 = 0 * local_4i >> 12;
            func_00662598(D_00B3C164, (S_005D2B8F_C *)((int)D_00B3C164 + 54));
            D_00B3C164->f10 = (0 * local_4i >> 12) + 0x1000;
            D_00B3C164->f0C = D_00B3C164->f10;
            D_00B3C164->f08 = D_00B3C164->f0C;
            func_00662E50((S_005D2B8F_C *)((int)D_00B3C164 + 54), (P_00A97BB4 *)((int)D_00B3C164 + 8));
            func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(29, D_00B3C9EC));
            func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(30, D_00B3C9EC));
            D_00BEC990 = func_004FBB1C((S_004FBB1C_8 *)D_00870E38, D_00BD27D8 + 112, 12, (int)D_00BEC990, D_00B3B4B4, D_00B3C1EC, D_00B3C130, local_Cg, local_18, (S_005D2B8F_C *)((int)D_00B3C164 + 24), (S_005D2B8F_C *)((int)D_00B3C164 + 54));
        } else {
            local_8g->f00 = 0xffff;
            return;
        }
    }
    if (!D_00DB2454) {
        local_8g->f02++;
    }
}

/* @draft 0x004FBB1C ff7 func_004FBB1C */
S_0044246C_m50 *func_004FBB1C(S_004FBB1C_8 *arg0, int arg1, int arg2, int arg3, S_004FBB1C_18 *arg4, S_004FD556_18 *arg5, S_004FD556_1C *arg6, s16 arg7, s16 arg8, S_005D2B8F_C *arg9, S_005D2B8F_C *arg10)
{
    int local_48i;
    S_00663133_8 *local_44j;
    int unused_40;
    S_0044246C_m50 *local_3Cl;
    int local_38e;
    P_00A9D7E0 *local_34g;
    S_004FBB1C_m30 *local_30d;
    int local_2Ch[2];
    int local_24b[2];
    int local_1Cf;
    S_004FBB1C_m18 *local_18p;
    int local_14a;
    s16 local_10n;
    S_004FBB1C_mC *local_Cj;
    int unused_8k;
    S_004FBB1C_m4 *local_4i;

    func_00662E1F(0, 0, 0);
    local_34g = (P_00A9D7E0 *)func_00660AC0(192);
    local_44j = (S_00663133_8 *)((int)local_34g + 40);
    local_14a = (int)arg0->f00 + 4;
    local_30d = (S_004FBB1C_m30 *)(local_14a + *arg0->f00);
    local_3Cl = (S_0044246C_m50 *)func_00666D07();
    local_1Cf = local_30d->f00;
    *(int *)&local_30d += 2;
    local_10n = local_30d->f00 & 0x19f | arg0->f0C;
    *(int *)&local_30d += 2;
    local_4i = (S_004FBB1C_m4 *)(local_14a + local_30d->f00);
    local_Cj = (S_004FBB1C_mC *)(local_14a + local_30d->f02);
    local_18p = (S_004FBB1C_m18 *)(local_14a + local_30d->f04);
    for (local_38e = 0; local_38e < local_1Cf; local_38e++) {
        local_34g->f20 = (local_4i->f00 + local_Cj->f00 + local_18p->f00) / 3;
        local_34g->f22 = (local_4i->f02 + local_Cj->f02 + local_18p->f02) / 3;
        local_34g->f24 = (local_4i->f04 + local_Cj->f04 + local_18p->f04) / 3;
        local_34g->f00 = local_4i->f00 - local_34g->f20;
        local_34g->f02 = local_4i->f02 - local_34g->f22;
        local_34g->f04 = local_4i->f04 - local_34g->f24;
        local_34g->f08 = local_Cj->f00 - local_34g->f20;
        local_34g->f0A = local_Cj->f02 - local_34g->f22;
        local_34g->f0C = local_Cj->f04 - local_34g->f24;
        local_34g->f10 = local_18p->f00 - local_34g->f20;
        local_34g->f12 = local_18p->f02 - local_34g->f22;
        local_34g->f14 = local_18p->f04 - local_34g->f24;
        arg10->f12 = (local_34g->f20 + arg5->f00) * arg7 + arg4->f00 * (0x1000 - arg7) >> 12;
        arg10->f16 = (local_34g->f22 + arg5->f02) * arg7 + arg4->f02 * (0x1000 - arg7) >> 12;
        arg10->f1A = (local_34g->f24 + arg5->f04) * arg7 + arg4->f04 * (0x1000 - arg7) >> 12;
        arg4++;
        arg5++;
        func_00661945(arg9, (char *)arg10, (S_00660E0B_8 *)local_44j);
        func_00663133(local_44j);
        func_006631C7((S_00660E0B_8 *)local_44j);
        func_00666D40();
        func_0066749B(local_34g, (P_00A488B4 *)((int)local_34g + 8), (P_00A488B4 *)((int)local_34g + 16));
        func_006674CD();
        local_4i = (S_004FBB1C_m4 *)(local_14a + local_30d->f10);
        local_Cj = (S_004FBB1C_mC *)(local_14a + local_30d->f12);
        local_18p = (S_004FBB1C_m18 *)(local_14a + local_30d->f14);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_3Cl->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_48i);
            local_3Cl->f16 = 44;
            local_24b[0] = (int)D_00808080;
            func_0066BCF7((S_0066BCF7_8 *)(int)local_24b, arg8, (P_00A76A28 *)(int)local_24b);
            local_3Cl->f04 = local_24b[0] | 0x26000000;
            local_3Cl->f0C = arg6->f00 | 0x78080000;
            local_3Cl->f14 = arg6->f02;
            local_3Cl->f1C = arg6->f04;
            if (arg8) {
                local_3Cl->f00 = 0x7000000;
                func_00669EEE((S_00669EEE_m64 *)local_3Cl);
                local_3Cl->f16 = local_10n;
                local_24b[0] = local_30d->f06;
                local_24b[0] = local_24b[0] | local_24b[0] * 256 | local_24b[0] << 16;
                func_0066BCF7((S_0066BCF7_8 *)(int)local_24b, 0x1000 - arg8, (P_00A76A28 *)(int)local_24b);
                local_3Cl->f04 = local_24b[0] | 0x26000000;
                local_3Cl->f0C = local_30d->f08;
                local_3Cl->f14 = local_30d->f0C;
                local_3Cl->f1C = local_30d->f0E;
                func_00669EEE((S_00669EEE_m64 *)local_3Cl);
            }
        }
        *(int *)&local_30d += 16;
        *(int *)&arg6 += 6;
    }
    return local_3Cl;
}

/* @draft 0x004FBFB8 ff7 func_004FBFB8 */
void func_004FBFB8(void)
{
    int local_4DCb;
    S_004FBFB8_m4D8 *local_4D8l;
    S_004FBFB8_m4D4 *local_4D4m;
    int unused_4D0;
    int local_4CCk;
    int local_4C8i;
    s16 local_4C4[2];
    s16 local_4C0g[598];
    u8 local_14a;
    int local_10n;
    u8 local_Cj;
    S_004FBFB8_m8 *local_8h;
    int local_4i;

    if (!(D_00B3C128 & 1)) {
        D_00B3C128 |= 1;
        D_00B3C074 = (P_00A2AB88 *)func_00660AC0(0);
    }
    local_4D8l = (S_004FBFB8_m4D8 *)func_00666D07();
    func_00663133((S_00663133_8 *)D_00B3C138);
    func_006631C7((S_00660E0B_8 *)D_00B3C138);
    func_00666D40();
    local_8h = (S_004FBFB8_m8 *)&D_00B3B4B8[0].f00;
    for (local_4CCk = 0; local_4CCk < D_00B3C9E0; local_4CCk++) {
        *(s16 *)((char *)local_4C4 + local_4CCk * 8) = local_8h->f0C + (func_00661FF8(local_8h->f08) * local_8h->f04 >> 12) + (func_00661FF8(local_8h->f0A) * local_8h->f04 >> 12);
        *(s16 *)((char *)local_4C4 + local_4CCk * 8 + 2) = local_8h->f0E;
        *(s16 *)((char *)local_4C0g + local_4CCk * 8) = local_8h->f10 + (func_00661FBD(local_8h->f08) * local_8h->f04 >> 12) + (func_00661FBD(local_8h->f0A) * local_8h->f04 >> 12);
        local_4i = local_8h->f00;
        if (local_4i) {
            local_4C8i = local_4i * 20 + (int)&D_00B3B4B8[0].f00;
            D_00B3C074->f00 = *(s16 *)((char *)local_4C4 + local_4i * 8) - local_8h->f06 / 2;
            D_00B3C074->f08 = D_00B3C074->f00 + local_8h->f06;
            D_00B3C074->f0A = *(s16 *)((char *)local_4C4 + local_4i * 8 + 2);
            D_00B3C074->f02 = D_00B3C074->f0A;
            D_00B3C074->f0C = *(s16 *)((char *)local_4C0g + local_4i * 8);
            D_00B3C074->f04 = D_00B3C074->f0C;
            D_00B3C074->f10 = *(s16 *)((char *)local_4C4 + local_4CCk * 8) - local_8h->f06 / 2;
            D_00B3C074->f18 = D_00B3C074->f10 + local_8h->f06;
            D_00B3C074->f1A = *(s16 *)((char *)local_4C4 + local_4CCk * 8 + 2);
            D_00B3C074->f12 = D_00B3C074->f1A;
            D_00B3C074->f1C = *(s16 *)((char *)local_4C0g + local_4CCk * 8);
            D_00B3C074->f14 = D_00B3C074->f1C;
            D_00B3C074->f50 = func_0066767F(D_00B3C074, (S_006672BF_C *)((int)D_00B3C074 + 8), (S_006672BF_10 *)((int)D_00B3C074 + 16), (S_006672BF_14 *)((int)D_00B3C074 + 24), (int)D_00B3C074 + 84, (int *)((int)D_00B3C074 + 88));
            if (!(D_00B3C074->f58 & 0x60000)) {
                local_10n = local_8h->f01;
                local_Cj = (local_8h->f01 & 3) * 64;
                local_14a = (local_8h->f01 & 4) * 16;
                local_4D8l->f00 = 0x9000000;
                local_4D8l->f04 = 0x2e808080;
                local_4D8l->f0C = D_008711A0[local_10n].f00 | 0x78080000;
                local_4D8l->f14 = D_008711A0[local_10n].f02 | 0x2c0000;
                local_4D8l->f1C = D_008711A0[local_10n].f04;
                local_4D8l->f24 = D_008711A0[local_10n].f06;
                func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(28, D_00B3C9EC));
                func_00669EEE((S_00669EEE_m64 *)local_4D8l);
            }
        }
        if (local_8h->f03 && !D_00DB2454) {
            if (!((local_8h->f03 & 0x7f) % 3)) {
                local_4D4m = (S_004FBFB8_m4D4 *)(func_005BEBC0((int)func_004FC49C) * 32 + (int)&D_00BECDC8[0].f00);
                local_4D4m->f04 = (D_00B3C074->f10 + D_00B3C074->f18) / 2;
                local_4D4m->f06 = D_00B3C074->f12;
                local_4D4m->f08 = D_00B3C074->f14;
                if (0) {
                    local_4DCb = 0x7000;
                } else {
                    local_4DCb = rand() % 0x1000 + 0x6000;
                }
                local_4D4m->f14 = local_4DCb;
            }
            local_8h->f03 = local_8h->f03 + 1 | 0x80;
        }
        local_8h++;
    }
    D_00BEC990 = (S_0044246C_m50 *)local_4D8l;
}

/* @draft 0x004FC49C ff7 func_004FC49C */
void func_004FC49C(void)
{
    S_004FC49C_m4 *local_4i;

    local_4i = (S_004FC49C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00871190 = func_00688985(23, D_00B3C9EC);
    D_00871194 = func_00428470(3, D_0099F688);
    func_004FC576((P_009E5084 *)((int)local_4i + 4), local_4i->f14, -1000);
    D_0087119C = local_4i->f02 | 0x8000;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00871190, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_00871190) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00871190->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004FC576 ff7 func_004FC576 */
int func_004FC576(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00B3CA00 = arg1;
    D_00B3C9F8 = D_00B3CA00;
    D_00B3C9F0 = D_00B3C9F8;
    func_00663133((S_00663133_8 *)D_00B3C138);
    func_006631C7((S_00660E0B_8 *)D_00B3C138);
    func_0066298C(arg0, (P_00A21A58 *)&D_00B3CA02, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00B3CA02, (P_00A21A58 *)(int)&local_14i);
        D_00B3CA02 += local_14i * arg2 >> 12;
        D_00B3CA06 += local_10d * arg2 >> 12;
        D_00B3CA0A += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00B3C9F0);
    func_006631C7((S_00660E0B_8 *)&D_00B3C9F0);
    return (int)&D_00B3C9F0;
}

/* @draft 0x004FC651 ff7 func_004FC651 */
void func_004FC651(void)
{
    int local_14i;
    S_004FC651_m10 *local_10d;
    S_004FC651_mC *local_Cf;
    S_004FC651_m8 *local_8f;
    int local_4i;

    local_Cf = (S_004FC651_mC *)(D_00B3C9E0 * 20 + (int)&D_00B3B4B8[0].f00);
    for (local_14i = 0; local_14i < D_00B3C9E0; local_14i++) {
        *(int *)&local_Cf -= 20;
        local_4i = local_Cf->f00;
        if (!local_4i) {
            local_8f = (S_004FC651_m8 *)(local_Cf->f02 * 12 + (int)D_00B3C170);
            local_8f->f00 += rand() % 512 - 256;
            local_8f->f02 += rand() % 512 - 256;
            local_8f->f06 += rand() % 512 - 256;
            local_8f->f04 += func_00661FF8(local_8f->f06) * 256 >> 12;
            local_8f->f0A += rand() % 32 - 16;
            local_8f->f08 += func_00661FF8(local_8f->f0A) * 256 >> 12;
            local_Cf->f01 = rand() & 0xf;
            local_Cf->f08 += func_00661FF8(local_8f->f00) * 256 >> 12;
            local_Cf->f0A += func_00661FF8(local_8f->f02) * 256 >> 12;
            local_Cf->f04 = (func_00661FF8(local_8f->f04) * 250 >> 12) + 250;
            local_Cf->f06 = (func_00661FF8(local_8f->f08) * 150 >> 12) + 0x546;
        } else {
            local_10d = (S_004FC651_m10 *)(local_4i * 20 + (int)&D_00B3B4B8[0].f00);
            local_Cf->f08 = local_10d->f08;
            local_Cf->f0A = local_10d->f0A;
            local_Cf->f04 = local_10d->f04 + 100;
            local_Cf->f06 = local_10d->f06;
            local_Cf->f01 = local_Cf->f01 & 0x10 | local_10d->f01 & 0xf;
        }
    }
}

/* @draft 0x004FC8BD ff7 func_004FC8BD */
void func_004FC8BD(void)
{
    S_004FD556_18 *local_4E0o;
    int local_4DCo;
    u16 local_4D8m;
    int local_4D4k;
    int local_4D0h;
    int unused_4CCd[301];
    s16 local_18c;
    S_004FC8BD_m14 *local_14p;
    S_004FBB1C_18 *local_10a;
    S_004FEBB8_18 *local_Cj;
    S_004FD556_1C *local_8h;
    int unused_4m;

    D_00B3C0B8 = 0;
    D_00B3C0BA = 0xfda8;
    D_00B3C0BC = 0;
    D_00B3C0BE = 600;
    D_00B3C098 = 0xfc18;
    D_00B3C09A = 0xfe0c;
    D_00B3C09C = 0;
    D_00B3C09E = 0xfe0c;
    D_00B3B4B4 = (S_004FBB1C_18 *)D_00851208;
    local_10a = D_00B3B4B4;
    D_00B3C1EC = (S_004FD556_18 *)D_00851AC8;
    local_4E0o = D_00B3C1EC;
    local_Cj = D_00B3C12C;
    D_00B3C130 = (S_004FD556_1C *)((int)D_00B3C1EC + 0x1a40);
    local_8h = D_00B3C130;
    local_14p = (S_004FC8BD_m14 *)&D_00B3B4B8[0].f00;
    for (local_4D0h = 0; local_4D0h < D_00B3C9E0; local_4D0h++) {
        if (local_14p->f00) {
            for (local_4D4k = 0; local_4D4k < 2; local_4D4k++) {
                local_10a->f00 = local_14p->f0C + (func_00661FF8(local_14p->f08) * local_14p->f04 >> 12) + (func_00661FF8(local_14p->f0A) * local_14p->f04 >> 12);
                local_10a->f02 = local_14p->f0E;
                local_10a->f04 = local_14p->f10 + (func_00661FBD(local_14p->f08) * local_14p->f04 >> 12) + (func_00661FBD(local_14p->f0A) * local_14p->f04 >> 12);
                local_4E0o->f00 = local_Cj->f00 + (local_10a->f00 * 0x400 >> 12);
                local_4E0o->f02 = local_Cj->f02 + (local_10a->f02 * 0x400 >> 12);
                local_4E0o->f04 = local_Cj->f04 + (local_10a->f04 * 0x400 >> 12);
                local_18c = D_00B3B4B8[local_4D0h].f01;
                local_4D8m = (local_18c & 3) * 64 + ((local_18c & 4) << 12);
                for (local_4DCo = 0; local_4DCo < 3; local_4DCo++) {
                    local_8h->f00 = *(u16 *)((char *)D_008712A0 + local_4D4k * 6 + local_4DCo * 2) + local_4D8m;
                    *(int *)&local_8h += 2;
                }
                local_10a++;
                local_4E0o++;
                local_Cj++;
            }
        }
        local_14p++;
    }
}

/* @draft 0x004FCB8C ff7 func_004FCB8C */
void func_004FCB8C(void)
{
    int local_18;
    S_004FCB8C_m14 *local_14g;
    S_004FCB8C_m10 *local_10e;
    int unused_Ck;
    int local_8g;
    int unused_4m;

    local_10e = (S_004FCB8C_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8g = local_10e->f02;
    if (local_8g < 10) {
    } else {
        local_8g -= 10;
        if (local_8g < 62) {
            if (!(local_8g % 2)) {
                local_14g = (S_004FCB8C_m14 *)(func_005BEBC0((int)func_004FCC8D) * 32 + (int)&D_00BECDC8[0].f00);
                local_14g->f04 = rand() % 400 - 200;
                local_14g->f06 = rand() % 400 - 200;
                if (0) {
                    local_18 = 128;
                } else {
                    local_18 = rand() % 96 + 32;
                }
                local_14g->f14 = local_18;
            }
        } else {
            local_10e->f00 = 0xffff;
        }
    }
    local_10e->f02++;
}

/* @draft 0x004FCC8D ff7 func_004FCC8D */
void func_004FCC8D(void)
{
    int local_10i;
    S_004FCC8D_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_004FCC8D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008712B8 = func_00688905(3, D_00B3C9EC);
    local_8e = local_Cd->f02;
    if (local_8e < 1) {
        local_10i = local_8e << 12;
        local_4i = local_Cd->f14 * local_10i >> 12;
        D_008712C2 = 0;
    } else {
        local_8e--;
        if (local_8e < 2) {
            local_10i = (local_8e << 12) / 2;
            local_4i = local_Cd->f14;
            D_008712C2 = local_10i;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    D_008712D8 = local_4i;
    D_008712D0 = D_008712D8;
    D_008712C8 = D_008712D0;
    D_008712DA = local_Cd->f04;
    D_008712DE = local_Cd->f06;
    func_00663133((S_00663133_8 *)&D_008712C8);
    func_006631C7((S_00660E0B_8 *)&D_008712C8);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008712B8, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x004FCDE1 ff7 func_004FCDE1 */
void func_004FCDE1(void)
{
    int local_2C;
    S_004FEBB8_18 *local_28h;
    s16 local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    s16 *local_14p;
    S_004FCDE1_m10 *local_10a;
    S_004FCDE1_mC *local_Cj;
    S_004FCDE1_m8 *local_8h;
    S_004FCDE1_m4 *local_4i;

    local_14p = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C0D0 & 1)) {
        D_00B3C0D0 |= 1;
        D_00B3C0CC = func_00660AC0(0);
    }
    local_1Ch = (int)D_0084DCFC;
    local_10a = (S_004FCDE1_m10 *)(local_1Ch + D_0084DCF8);
    D_00B3C12C = (S_004FEBB8_18 *)D_00850948;
    local_28h = D_00B3C12C;
    local_24f = local_10a->f00;
    *(int *)&local_10a += 4;
    for (local_18b = 0; local_18b < local_24f; local_18b++) {
        local_4i = (S_004FCDE1_m4 *)(local_1Ch + local_10a->f00);
        local_8h = (S_004FCDE1_m8 *)(local_1Ch + local_10a->f02);
        local_Cj = (S_004FCDE1_mC *)(local_1Ch + local_10a->f04);
        D_00B3C0CC->f00 = local_Cj->f00 - local_8h->f00;
        D_00B3C0CC->f04 = local_Cj->f02 - local_8h->f02;
        D_00B3C0CC->f08 = local_Cj->f04 - local_8h->f04;
        D_00B3C0CC->f10 = (P_00824EA0 *)(local_8h->f00 - local_4i->f00);
        D_00B3C0CC->f14 = local_8h->f02 - local_4i->f02;
        D_00B3C0CC->f18 = (P_00824EA0 *)(local_8h->f04 - local_4i->f04);
        func_006635F2(D_00B3C0CC, (P_00A21A58 *)((int)D_00B3C0CC + 16), (S_00660C64_8 *)((int)D_00B3C0CC + 32));
        while ((int)D_00B3C0CC->f20 < -0x4000 || ((int)D_00B3C0CC->f20 > 0x4000 || (D_00B3C0CC->f24 < -0x4000 || (D_00B3C0CC->f24 > 0x4000 || (D_00B3C0CC->f28 < -0x4000 || D_00B3C0CC->f28 > 0x4000))))) {
            *(int *)((char *)D_00B3C0CC + 32) >>= 1;
            D_00B3C0CC->f24 >>= 1;
            D_00B3C0CC->f28 >>= 1;
        }
        func_00663370((P_00A21A58 *)((int)D_00B3C0CC + 32), (P_00A21A58 *)((int)D_00B3C0CC + 32));
        if (1) {
            local_2C = 0x7d0;
        } else {
            local_2C = rand() % 0 + 0x7d0;
        }
        local_20g = local_2C;
        local_28h->f00 = (int)D_00B3C0CC->f20 * local_20g >> 12;
        local_28h->f02 = D_00B3C0CC->f24 * local_20g >> 12;
        local_28h->f04 = D_00B3C0CC->f28 * local_20g >> 12;
        local_10a += 2;
        local_28h++;
    }
    *local_14p = 0xffff;
}

/* @draft 0x004FD098 ff7 func_004FD098 */
void func_004FD098(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int unused_Cl;
    S_004FD098_m8 *local_8g;
    int local_4i;

    local_8g = (S_004FD098_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C078 & 1)) {
        D_00B3C078 |= 1;
        D_00B3B4A4 = (P_009E5084 *)func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00B3C138, D_00870E48, (S_00660E0B_8 *)((int)D_00B3B4A4 + 24));
    local_4i = local_8g->f02;
    if (local_4i < 15) {
        local_14d = (local_4i << 12) / 15;
        local_10c = 0x1000 - func_004FA93D(local_14d, -767);
        local_18f = local_14d < 0x800 ? 0x800 - local_14d : 0;
        if (local_14d >= 0xc00) {
            D_00B3B4A4->f04 = 0;
            D_00B3B4A4->f02 = 0;
            D_00B3B4A4->f00 = 0;
        } else {
            local_1Ck = 0x800 - (local_14d << 12) / 0xc00;
            D_00B3B4A4->f00 = 0 * local_4i >> 12;
            D_00B3B4A4->f02 = local_1Ck << 12 >> 12;
            D_00B3B4A4->f04 = 0 * local_4i >> 12;
        }
        func_00662598(D_00B3B4A4, (S_005D2B8F_C *)((int)D_00B3B4A4 + 54));
        D_00B3B4A4->f10 = (0 * local_4i >> 12) + 0x1000;
        D_00B3B4A4->f0C = D_00B3B4A4->f10;
        D_00B3B4A4->f08 = D_00B3B4A4->f0C;
        func_00662E50((S_005D2B8F_C *)((int)D_00B3B4A4 + 54), (P_00A97BB4 *)((int)D_00B3B4A4 + 8));
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(24, D_00B3C9EC));
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(25, D_00B3C9EC));
        D_00BEC990 = func_004FD556((S_004FD556_8 *)D_00870E38, D_00BD27D8 + 112, 12, (int)D_00BEC990, D_00B3C1EC, D_00B3C130, local_10c, local_18f, (S_005D2B8F_C *)((int)D_00B3B4A4 + 24), (S_005D2B8F_C *)((int)D_00B3B4A4 + 54));
    } else {
        local_4i -= 15;
        if (local_4i < 20) {
            func_00663133((S_00663133_8 *)((int)D_00B3B4A4 + 24));
            func_006631C7((S_00660E0B_8 *)((int)D_00B3B4A4 + 24));
            func_00666D40();
            func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(24, D_00B3C9EC));
            func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(25, D_00B3C9EC));
            func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(26, D_00B3C9EC));
            func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(27, D_00B3C9EC));
            D_00BEC990 = func_004FDE30((S_004FDE30_8 *)D_00870E38, D_00BD27D8 + 112, 12, (int)D_00BEC990);
        } else {
            local_4i -= 20;
            if (local_4i < 20) {
                local_14d = (local_4i << 12) / 20;
                local_10c = func_004FA93D(local_14d, 767);
                local_18f = local_14d < 0x800 ? 0 : local_14d * 2 + (-0x1000);
                D_00B3B4A4->f00 = local_14d << 12 >> 12;
                D_00B3B4A4->f02 = local_14d << 13 >> 12;
                D_00B3B4A4->f04 = 0 * local_4i >> 12;
                func_00662598(D_00B3B4A4, (S_005D2B8F_C *)((int)D_00B3B4A4 + 54));
                D_00B3B4A4->f10 = (local_18f * -0x800 >> 12) + 0x1000;
                D_00B3B4A4->f0C = D_00B3B4A4->f10;
                D_00B3B4A4->f08 = D_00B3B4A4->f0C;
                func_00662E50((S_005D2B8F_C *)((int)D_00B3B4A4 + 54), (P_00A97BB4 *)((int)D_00B3B4A4 + 8));
                func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(24, D_00B3C9EC));
                func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(25, D_00B3C9EC));
                D_00BEC990 = func_004FD99F((S_004FD99F_8 *)D_00870E38, D_00BD27D8 + 112, 12, (int)D_00BEC990, D_00B3C12C, local_10c, local_18f, (S_005D2B8F_C *)((int)D_00B3B4A4 + 24), (S_005D2B8F_C *)((int)D_00B3B4A4 + 54));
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

/* @draft 0x004FD556 ff7 func_004FD556 */
S_0044246C_m50 *func_004FD556(S_004FD556_8 *arg0, int arg1, int arg2, int arg3, S_004FD556_18 *arg4, S_004FD556_1C *arg5, s16 arg6, s16 arg7, S_005D2B8F_C *arg8, S_005D2B8F_C *arg9)
{
    int local_48i;
    S_00663133_8 *local_44j;
    int unused_40;
    S_0044246C_m50 *local_3Cl;
    int local_38e;
    P_00A9D7E0 *local_34g;
    S_004FD556_m30 *local_30d;
    int local_2Ch[2];
    int local_24b[2];
    int local_1Cf;
    S_004FD556_m18 *local_18p;
    int local_14a;
    s16 local_10n;
    S_004FD556_mC *local_Cj;
    int unused_8k;
    S_004FD556_m4 *local_4i;

    func_00662E1F(0, 0, 0);
    local_34g = (P_00A9D7E0 *)func_00660AC0(192);
    local_44j = (S_00663133_8 *)((int)local_34g + 40);
    local_14a = (int)arg0->f00 + 4;
    local_30d = (S_004FD556_m30 *)(local_14a + *arg0->f00);
    local_3Cl = (S_0044246C_m50 *)func_00666D07();
    local_1Cf = local_30d->f00;
    *(int *)&local_30d += 2;
    local_10n = local_30d->f00 & 0x19f | arg0->f0C;
    *(int *)&local_30d += 2;
    local_4i = (S_004FD556_m4 *)(local_14a + local_30d->f00);
    local_Cj = (S_004FD556_mC *)(local_14a + local_30d->f02);
    local_18p = (S_004FD556_m18 *)(local_14a + local_30d->f04);
    for (local_38e = 0; local_38e < local_1Cf; local_38e++) {
        local_34g->f20 = (local_4i->f00 + local_Cj->f00 + local_18p->f00) / 3;
        local_34g->f22 = (local_4i->f02 + local_Cj->f02 + local_18p->f02) / 3;
        local_34g->f24 = (local_4i->f04 + local_Cj->f04 + local_18p->f04) / 3;
        local_34g->f00 = local_4i->f00 - local_34g->f20;
        local_34g->f02 = local_4i->f02 - local_34g->f22;
        local_34g->f04 = local_4i->f04 - local_34g->f24;
        local_34g->f08 = local_Cj->f00 - local_34g->f20;
        local_34g->f0A = local_Cj->f02 - local_34g->f22;
        local_34g->f0C = local_Cj->f04 - local_34g->f24;
        local_34g->f10 = local_18p->f00 - local_34g->f20;
        local_34g->f12 = local_18p->f02 - local_34g->f22;
        local_34g->f14 = local_18p->f04 - local_34g->f24;
        arg9->f12 = local_34g->f20 + (arg4->f00 * arg6 >> 12);
        arg9->f16 = local_34g->f22 + (arg4->f02 * arg6 >> 12);
        arg9->f1A = local_34g->f24 + (arg4->f04 * arg6 >> 12);
        arg4++;
        func_00661945(arg8, (char *)arg9, (S_00660E0B_8 *)local_44j);
        func_00663133(local_44j);
        func_006631C7((S_00660E0B_8 *)local_44j);
        func_00666D40();
        func_0066749B(local_34g, (P_00A488B4 *)((int)local_34g + 8), (P_00A488B4 *)((int)local_34g + 16));
        func_006674CD();
        local_4i = (S_004FD556_m4 *)(local_14a + local_30d->f10);
        local_Cj = (S_004FD556_mC *)(local_14a + local_30d->f12);
        local_18p = (S_004FD556_m18 *)(local_14a + local_30d->f14);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_3Cl->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_48i);
            local_3Cl->f16 = local_10n;
            local_24b[0] = local_30d->f06;
            local_24b[0] = local_24b[0] | local_24b[0] * 256 | local_24b[0] << 16;
            func_0066BCF7((S_0066BCF7_8 *)(int)local_24b, arg7, (P_00A76A28 *)(int)local_24b);
            local_3Cl->f04 = local_24b[0] | 0x26000000;
            local_3Cl->f0C = local_30d->f08;
            local_3Cl->f14 = local_30d->f0C;
            local_3Cl->f1C = local_30d->f0E;
            func_00669EEE((S_00669EEE_m64 *)local_3Cl);
            if (arg7) {
                local_3Cl->f00 = 0x7000000;
                local_3Cl->f16 = 44;
                local_24b[0] = (int)D_00808080;
                func_0066BCF7((S_0066BCF7_8 *)(int)local_24b, 0x1000 - arg7, (P_00A76A28 *)(int)local_24b);
                local_3Cl->f04 = local_24b[0] | 0x26000000;
                local_3Cl->f0C = arg5->f00 | 0x78080000;
                local_3Cl->f14 = arg5->f02;
                local_3Cl->f1C = arg5->f04;
                func_00669EEE((S_00669EEE_m64 *)local_3Cl);
            }
        }
        *(int *)&local_30d += 16;
        *(int *)&arg5 += 6;
    }
    return local_3Cl;
}

/* @draft 0x004FD99F ff7 func_004FD99F */
S_0044246C_m50 *func_004FD99F(S_004FD99F_8 *arg0, int arg1, int arg2, int arg3, S_004FEBB8_18 *arg4, s16 arg5, s16 arg6, S_005D2B8F_C *arg7, S_005D2B8F_C *arg8)
{
    int local_48i;
    S_00663133_8 *local_44j;
    int unused_40;
    S_0044246C_m50 *local_3Cl;
    int local_38e;
    P_00A9D7E0 *local_34g;
    S_004FD99F_m30 *local_30d;
    int local_2Ch[2];
    int local_24b[2];
    int local_1Cf;
    S_004FD99F_m18 *local_18p;
    int local_14a;
    s16 local_10n;
    S_004FD99F_mC *local_Cj;
    int unused_8k;
    S_004FD99F_m4 *local_4i;

    D_00870E68 = func_00688985(7, D_00B3C9EC);
    D_00870E6C = func_00688945(7, D_00B3C9EC);
    func_00662E1F(0, 0, 0);
    local_34g = (P_00A9D7E0 *)func_00660AC0(192);
    local_44j = (S_00663133_8 *)((int)local_34g + 40);
    local_14a = (int)arg0->f00 + 4;
    local_30d = (S_004FD99F_m30 *)(local_14a + *arg0->f00);
    local_3Cl = (S_0044246C_m50 *)func_00666D07();
    local_1Cf = local_30d->f00;
    *(int *)&local_30d += 2;
    local_10n = local_30d->f00 & 0x19f | arg0->f0C;
    *(int *)&local_30d += 2;
    local_4i = (S_004FD99F_m4 *)(local_14a + local_30d->f00);
    local_Cj = (S_004FD99F_mC *)(local_14a + local_30d->f02);
    local_18p = (S_004FD99F_m18 *)(local_14a + local_30d->f04);
    for (local_38e = 0; local_38e < local_1Cf; local_38e++) {
        local_34g->f20 = (local_4i->f00 + local_Cj->f00 + local_18p->f00) / 3;
        local_34g->f22 = (local_4i->f02 + local_Cj->f02 + local_18p->f02) / 3;
        local_34g->f24 = (local_4i->f04 + local_Cj->f04 + local_18p->f04) / 3;
        local_34g->f00 = local_4i->f00 - local_34g->f20;
        local_34g->f02 = local_4i->f02 - local_34g->f22;
        local_34g->f04 = local_4i->f04 - local_34g->f24;
        local_34g->f08 = local_Cj->f00 - local_34g->f20;
        local_34g->f0A = local_Cj->f02 - local_34g->f22;
        local_34g->f0C = local_Cj->f04 - local_34g->f24;
        local_34g->f10 = local_18p->f00 - local_34g->f20;
        local_34g->f12 = local_18p->f02 - local_34g->f22;
        local_34g->f14 = local_18p->f04 - local_34g->f24;
        arg8->f12 = local_34g->f20 + (arg4->f00 * arg5 >> 12);
        arg8->f16 = local_34g->f22 + (arg4->f02 * arg5 >> 12);
        arg8->f1A = local_34g->f24 + (arg4->f04 * arg5 >> 12);
        arg4++;
        func_00661945(arg7, (char *)arg8, (S_00660E0B_8 *)local_44j);
        func_00663133(local_44j);
        func_006631C7((S_00660E0B_8 *)local_44j);
        func_00666D40();
        func_0066749B(local_34g, (P_00A488B4 *)((int)local_34g + 8), (P_00A488B4 *)((int)local_34g + 16));
        func_006674CD();
        local_4i = (S_004FD99F_m4 *)(local_14a + local_30d->f10);
        local_Cj = (S_004FD99F_mC *)(local_14a + local_30d->f12);
        local_18p = (S_004FD99F_m18 *)(local_14a + local_30d->f14);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_3Cl->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_48i);
            local_3Cl->f16 = local_10n;
            local_24b[0] = local_30d->f06;
            local_24b[0] = local_24b[0] | local_24b[0] * 256 | local_24b[0] << 16;
            func_0066BCF7((S_0066BCF7_8 *)(int)local_24b, arg6, (P_00A76A28 *)(int)local_24b);
            local_3Cl->f04 = local_24b[0] | 0x26000000;
            local_3Cl->f0C = local_30d->f08;
            local_3Cl->f14 = local_30d->f0C;
            local_3Cl->f1C = local_30d->f0E;
            func_00669EEE((S_00669EEE_m64 *)local_3Cl);
            if (arg6 && !(local_38e & 1)) {
                local_44j->f10 = arg6 << 13 >> 12;
                local_44j->f08 = local_44j->f10;
                local_44j->f00 = local_44j->f08;
                local_44j->f0E = 0;
                local_44j->f0C = 0;
                local_44j->f0A = 0;
                local_44j->f06 = 0;
                local_44j->f04 = 0;
                local_44j->f02 = 0;
                func_00663133(local_44j);
                func_00666D40();
                local_3Cl = func_005D1F6B((S_005D1F6B_8 *)&D_00870E68, D_00BD27D8 + 112, 12, local_3Cl);
            }
        }
        *(int *)&local_30d += 16;
    }
    return local_3Cl;
}

/* @draft 0x004FDE30 ff7 func_004FDE30 */
S_0044246C_m50 *func_004FDE30(S_004FDE30_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_004FDE30_m48 *local_48j;
    int unused_44c;
    S_004FDE30_m40 *local_40i;
    int local_3Ci;
    S_004FDE30_m38 *local_38f;
    S_004FDE30_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_004FDE30_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_004FDE30_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_004FDE30_m40 *)func_00666D07();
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
    local_48j = (S_004FDE30_m48 *)local_40i;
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
    local_28b = (S_004FDE30_m28 *)local_48j;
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
    local_34 = (S_004FDE30_m34 *)local_28b;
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

/* @draft 0x004FE63C ff7 func_004FE63C */
void func_004FE63C(void)
{
    int local_10i;
    S_004FE63C_mC *local_Cd;
    int local_8e;
    S_004FE63C_m4 *local_4i;

    local_4i = (S_004FE63C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_8e = 0; local_8e < 3; local_8e++) {
        local_Cd = (S_004FE63C_mC *)(func_005BEBC0((int)func_004FE735) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cd->f04 = 0;
        local_Cd->f06 = 0xfc18;
        local_Cd->f08 = 0;
        if (0) {
            local_10i = 0x500;
        } else {
            local_10i = rand() % 0x400 + 256;
        }
        local_Cd->f0C = local_10i;
        local_Cd->f0E = rand() & 0xfff;
        local_Cd->f10 = 0;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 5) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x004FE735 ff7 func_004FE735 */
void func_004FE735(void)
{
    int local_Cb;
    S_004FE735_m8 *local_8;
    int local_4i;

    local_8 = (S_004FE735_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C1E8 & 1)) {
        D_00B3C1E8 |= 1;
        D_00B3C0C0 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_008712E8 = func_00688905(4, D_00B3C9EC);
    D_00B3C0C0->f08 = 0x4000;
    D_00B3C0C0->f04 = 0x4000;
    local_4i = local_8->f02;
    if (local_4i < 3) {
        local_Cb = (local_4i << 12) / 3;
        D_00B3C0C0->f00 = local_Cb << 14 >> 12;
        D_008712F2 = 0;
    } else {
        local_4i -= 3;
        if (local_4i < 3) {
            local_Cb = (local_4i << 12) / 3;
            D_00B3C0C0->f00 = 0x4000;
            D_008712F2 = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00B3C0C0 + 16));
    D_00B3C0C0->f22 = local_8->f04;
    D_00B3C0C0->f26 = local_8->f06;
    D_00B3C0C0->f2A = local_8->f08;
    func_00662E50((S_005D2B8F_C *)((int)D_00B3C0C0 + 16), D_00B3C0C0);
    func_00661945((S_005D2B8F_C *)D_00B3C138, (char *)((int)D_00B3C0C0 + 16), (S_00660E0B_8 *)((int)D_00B3C0C0 + 16));
    func_00663133((S_00663133_8 *)((int)D_00B3C0C0 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00B3C0C0 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008712E8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x004FE920 ff7 func_004FE920 */
void func_004FE920(void)
{
    int local_14i;
    int local_10d;
    S_004FE920_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = (S_004FE920_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008712F8 = func_00688905(3, D_00B3C9EC);
    local_8f = local_Cf->f02;
    if (local_8f < 5) {
        local_10d = (local_8f << 12) / 5;
        local_4i = (local_10d * 0x5800 >> 12) + 0x800;
        local_14i = 0;
    } else {
        local_8f -= 5;
        if (local_8f < 5) {
            local_10d = (local_8f << 12) / 5;
            local_4i = 0x6000;
            local_14i = local_10d;
        } else {
            local_Cf->f00 = 0xffff;
            return;
        }
    }
    func_00662E1F(0, 0, 0);
    D_00871302 = local_14i;
    func_004FC576((P_009E5084 *)((int)local_Cf + 4), local_4i, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008712F8, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cf->f02++;
    }
}

/* @draft 0x004FEA3E ff7 func_004FEA3E */
void func_004FEA3E(void)
{
    int local_10i;
    int local_Cd;
    S_004FEA3E_m8 *local_8e;
    int local_4i;

    local_8e = (S_004FEA3E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C1F0 & 1)) {
        D_00B3C1F0 |= 1;
        D_00B3C0C8 = (P_009E5084 *)func_00660AC0(0);
    }
    D_00871308 = func_00688985(7, D_00B3C9EC);
    D_0087130C = func_00688945(7, D_00B3C9EC);
    local_4i = local_8e->f02;
    if (local_4i < 25) {
        local_10i = (local_4i << 12) / 25;
        local_Cd = 0x1000 - func_004FA93D(local_10i, -384);
    } else {
        local_8e->f00 = 0xffff;
        return;
    }
    func_00661945((S_005D2B8F_C *)D_00B3C138, D_00870E48, (S_00660E0B_8 *)((int)D_00B3C0C8 + 8));
    D_00B3C0C8->f00 = 0;
    D_00B3C0C8->f02 = 0;
    D_00B3C0C8->f04 = 0;
    func_00662598(D_00B3C0C8, (S_005D2B8F_C *)((int)D_00B3C0C8 + 38));
    D_00BEC990 = func_004FEBB8((S_004FEBB8_8 *)D_00870E38, D_00BD27D8 + 112, 12, D_00BEC990, D_00B3C12C, local_Cd, (S_005D2B8F_C *)((int)D_00B3C0C8 + 8), (S_005D2B8F_C *)((int)D_00B3C0C8 + 38), (S_005D1F6B_8 *)&D_00871308);
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x004FEBB8 ff7 func_004FEBB8 */
S_0044246C_m50 *func_004FEBB8(S_004FEBB8_8 *arg0, int arg1, int arg2, S_0044246C_m50 *arg3, S_004FEBB8_18 *arg4, s16 arg5, S_005D2B8F_C *arg6, S_005D2B8F_C *arg7, S_005D1F6B_8 *arg8)
{
    int unused_44d;
    S_00663133_8 *local_40h;
    int unused_3Cf;
    int local_38e;
    S_004FEBB8_m34 *local_34g;
    S_004FEBB8_m30 *local_30d;
    int unused_2Cb[4];
    int local_1Cf;
    S_004FEBB8_m18 *local_18p;
    int local_14a;
    s16 local_10n;
    S_004FEBB8_mC *local_Cj;
    int unused_8k;
    S_004FEBB8_m4 *local_4i;

    local_34g = (S_004FEBB8_m34 *)func_00660AC0(192);
    local_40h = (S_00663133_8 *)((int)local_34g + 40);
    local_14a = (int)arg0->f00 + 4;
    local_30d = (S_004FEBB8_m30 *)(local_14a + *arg0->f00);
    local_1Cf = local_30d->f00;
    *(int *)&local_30d += 2;
    local_10n = local_30d->f00 & 0x19f | arg0->f0C;
    *(int *)&local_30d += 2;
    for (local_38e = 0; local_38e < local_1Cf; local_38e += 2) {
        local_4i = (S_004FEBB8_m4 *)(local_14a + local_30d->f00);
        local_Cj = (S_004FEBB8_mC *)(local_14a + local_30d->f02);
        local_18p = (S_004FEBB8_m18 *)(local_14a + local_30d->f04);
        local_34g->f20 = (local_4i->f00 + local_Cj->f00 + local_18p->f00) / 3;
        local_34g->f22 = (local_4i->f02 + local_Cj->f02 + local_18p->f02) / 3;
        local_34g->f24 = (local_4i->f04 + local_Cj->f04 + local_18p->f04) / 3;
        local_34g->f00 = local_4i->f00 - local_34g->f20;
        local_34g->f02 = local_4i->f02 - local_34g->f22;
        local_34g->f04 = local_4i->f04 - local_34g->f24;
        local_34g->f08 = local_Cj->f00 - local_34g->f20;
        local_34g->f0A = local_Cj->f02 - local_34g->f22;
        local_34g->f0C = local_Cj->f04 - local_34g->f24;
        local_34g->f10 = local_18p->f00 - local_34g->f20;
        local_34g->f12 = local_18p->f02 - local_34g->f22;
        local_34g->f14 = local_18p->f04 - local_34g->f24;
        arg7->f12 = (local_34g->f20 + arg4->f00) * arg5 >> 12;
        arg7->f16 = (local_34g->f22 + arg4->f02) * arg5 >> 12;
        arg7->f1A = (local_34g->f24 + arg4->f04) * arg5 >> 12;
        arg4 += 2;
        func_00661945(arg6, (char *)arg7, (S_00660E0B_8 *)local_40h);
        local_40h->f10 = 0x2000;
        local_40h->f08 = 0x2000;
        local_40h->f00 = 0x2000;
        local_40h->f0E = 0;
        local_40h->f0C = 0;
        local_40h->f0A = 0;
        local_40h->f06 = 0;
        local_40h->f04 = 0;
        local_40h->f02 = 0;
        func_00663133(local_40h);
        func_006631C7((S_00660E0B_8 *)local_40h);
        func_00666D40();
        arg3 = func_005D1F6B(arg8, D_00BD27D8 + 112, 12, arg3);
        local_30d += 4;
    }
    return arg3;
}

/* @draft 0x004FEECA ff7 func_004FEECA */
void func_004FEECA(void)
{
    int local_10i;
    S_004FEECA_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_004FEECA_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C110 & 1)) {
        D_00B3C110 |= 1;
        D_00B3C0B0 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_00871318 = func_00688905(1, D_00B3C9EC);
    local_8e = local_Cd->f02;
    if (local_8e < 10) {
        local_10i = (local_8e << 12) / 10;
        D_00871322 = 0x1000 - local_10i;
    } else {
        local_8e -= 10;
        if (local_8e < 20) {
            D_00871322 = 0;
        } else {
            local_8e -= 20;
            if (local_8e < 10) {
                local_10i = (local_8e << 12) / 10;
                D_00871322 = local_10i;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    local_8e = local_Cd->f02;
    if (local_8e < 10) {
        local_10i = (local_8e << 12) / 10;
        local_4i = local_10i * 0x1200 >> 12;
    } else {
        local_8e -= 10;
        if (local_8e < 30) {
            local_4i = 0x1200;
        } else {
            local_8e -= 30;
            if (local_8e < 0) {
                local_10i = (local_8e << 12) / 0;
                local_4i = (local_10i * -0x1200 >> 12) + 0x1200;
            }
        }
    }
    func_00662598((P_009E5084 *)((int)local_Cd + 12), (S_005D2B8F_C *)((int)D_00B3C0B0 + 16));
    D_00B3C0B0->f22 = local_Cd->f04;
    D_00B3C0B0->f26 = local_Cd->f06;
    D_00B3C0B0->f2A = local_Cd->f08;
    D_00B3C0B0->f08 = local_4i;
    D_00B3C0B0->f04 = local_4i;
    D_00B3C0B0->f00 = local_4i;
    func_00662E50((S_005D2B8F_C *)((int)D_00B3C0B0 + 16), D_00B3C0B0);
    func_00661945((S_005D2B8F_C *)D_00B3C138, (char *)((int)D_00B3C0B0 + 16), (S_00660E0B_8 *)((int)D_00B3C0B0 + 16));
    func_00663133((S_00663133_8 *)((int)D_00B3C0B0 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00B3C0B0 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_00871318, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f0E += 80;
        local_Cd->f02++;
    }
}

/* @draft 0x004FF152 ff7 func_004FF152 */
void func_004FF152(void)
{
    int local_14i;
    S_004FF152_m10 *local_10d;
    S_004FF152_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = (S_004FF152_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!(local_Cf->f02 % 2)) {
        local_10d = (S_004FF152_m10 *)(func_005BEBC0((int)func_004FF281) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = rand() & 0xfff;
        if (0) {
            local_14i = 0x5dc;
        } else {
            local_14i = rand() % 500 + 1000;
        }
        local_8f = local_14i;
        local_10d->f04 = local_8f * func_00661FF8(local_4i) >> 12;
        local_10d->f06 = 0;
        local_10d->f08 = local_8f * func_00661FBD(local_4i) >> 12;
        local_10d->f10 = 0;
        local_10d->f0E = 0;
        local_10d->f0C = 0;
    }
    local_Cf->f02++;
    if (local_Cf->f02 >= 30) {
        local_Cf->f0E += 64;
        local_Cf->f00 = 0xffff;
    }
}

/* @draft 0x004FF281 ff7 func_004FF281 */
void func_004FF281(void)
{
    int local_14i;
    S_004FF281_m10 *local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_10d = (S_004FF281_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C0C4 & 1)) {
        D_00B3C0C4 |= 1;
        D_00B3C10C = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_00871328 = func_00688905(2, D_00B3C9EC);
    local_4i = local_10d->f02;
    if (local_4i < 5) {
        local_14i = (local_4i << 12) / 5;
        D_00871332 = 0x1000 - local_14i;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            D_00871332 = 0;
        } else {
            local_4i -= 5;
            if (local_4i < 5) {
                local_14i = (local_4i << 12) / 5;
                D_00871332 = local_14i;
            } else {
                local_10d->f00 = 0xffff;
                return;
            }
        }
    }
    local_4i = local_10d->f02;
    if (local_4i < 15) {
        local_14i = (local_4i << 12) / 15;
        local_8f = local_14i << 13 >> 12;
        local_Cf = local_14i * 0x1800 >> 12;
    } else {
        local_4i -= 15;
        if (local_4i < 0) {
            local_8f = 0x2000;
            local_Cf = 0x1800;
        } else {
            local_4i = local_4i;
            if (local_4i < 0) {
                local_14i = (local_4i << 12) / 0;
                local_8f = (local_14i * -0x2000 >> 12) + 0x2000;
                local_Cf = (local_14i * -0x1800 >> 12) + 0x1800;
            }
        }
    }
    func_00662598((P_009E5084 *)((int)local_10d + 12), (S_005D2B8F_C *)((int)D_00B3C10C + 16));
    D_00B3C10C->f22 = local_10d->f04;
    D_00B3C10C->f26 = local_10d->f06;
    D_00B3C10C->f2A = local_10d->f08;
    D_00B3C10C->f08 = local_8f;
    D_00B3C10C->f00 = local_8f;
    D_00B3C10C->f04 = local_Cf;
    func_00662E50((S_005D2B8F_C *)((int)D_00B3C10C + 16), D_00B3C10C);
    func_00661945((S_005D2B8F_C *)D_00B3C138, (char *)((int)D_00B3C10C + 16), (S_00660E0B_8 *)((int)D_00B3C10C + 16));
    func_00663133((S_00663133_8 *)((int)D_00B3C10C + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00B3C10C + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_00871328, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_10d->f0E += 80;
        local_10d->f02++;
    }
}

/* @draft 0x004FF52E ff7 func_004FF52E */
void func_004FF52E(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 160; local_4i++) {
        D_00B3C208[local_4i].f00 = 0;
    }
}

/* @draft 0x004FF562 ff7 func_004FF562 */
void func_004FF562(void)
{
    int local_10i;
    S_004FF562_mC *local_Cd;
    int local_8e;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C07C & 1)) {
        D_00B3C07C |= 1;
        D_00B3C108 = (P_00B3C108 *)func_00660AC0(0);
    }
    D_00B3C108->f10 = 0x2800;
    D_00B3C108->f08 = 0x2800;
    D_00B3C108->f00 = 0x2800;
    D_00B3C108->f0E = 0;
    D_00B3C108->f0C = 0;
    D_00B3C108->f0A = 0;
    D_00B3C108->f06 = 0;
    D_00B3C108->f04 = 0;
    D_00B3C108->f02 = 0;
    D_00B3C108->f2C = 0x2e808080;
    D_00B3C108->f30 = 0;
    local_10i = 0;
    local_Cd = (S_004FF562_mC *)&D_00B3C208[0].f00;
    for (local_8e = 0; local_8e < 160; local_8e++) {
        if (local_Cd->f00) {
            func_00663133((S_00663133_8 *)D_00B3C138);
            func_006631C7((S_00660E0B_8 *)D_00B3C138);
            func_0066298C((P_009E5084 *)((int)local_Cd + 4), (P_00A21A58 *)((int)D_00B3C108 + 18), (int *)((int)D_00B3C108 + 32));
            func_00663133((S_00663133_8 *)D_00B3C108);
            func_006631C7((S_00660E0B_8 *)D_00B3C108);
            D_00B3C108->f24 = func_00688985(D_00870DF8[local_Cd->f02], D_00B3C9EC);
            D_00B3C108->f28 = func_00688945(D_00870DF8[local_Cd->f02], D_00B3C9EC);
            D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)((int)D_00B3C108 + 36), D_00BD27D8 + 112, 12, D_00BEC990);
            if (!D_00DB2454) {
                local_Cd->f02++;
                if (local_Cd->f02 >= 16) {
                    local_Cd->f00 = 0;
                }
                local_Cd->f06 -= 50;
            }
            local_10i++;
        }
        *(int *)&local_Cd += 12;
    }
    if (!local_10i) {
        *local_4i = 0xffff;
    }
}

/* @draft 0x004FF79E ff7 func_004FF79E */
void func_004FF79E(void)
{
    S_004FF79E_mC *local_Cb;
    S_004FF79E_m8 *local_8;
    int local_4i;

    local_8 = (S_004FF79E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_8->f02 % 1)) {
            local_Cb = (S_004FF79E_mC *)(func_005BEBC0((int)func_004FF882) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f00 = 0;
            local_Cb->f08 = 0;
            local_Cb->f06 = 0;
            local_Cb->f04 = 0;
            local_4i = rand() & 0xfff;
            local_Cb->f0C = func_00661FF8(local_4i);
            local_Cb->f0E = 0;
            local_Cb->f10 = func_00661FBD(local_4i);
        }
        local_8->f02++;
        if (local_8->f02 >= 10) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x004FF882 ff7 func_004FF882 */
void func_004FF882(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    S_004FF882_m8 *local_8f;
    int local_4i;

    local_8f = (S_004FF882_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C118 & 1)) {
        D_00B3C118 |= 1;
        D_00B3C1F8 = (P_009E5084 *)func_00660AC0(0);
    }
    D_00871338 = func_00688985(7, D_00B3C9EC);
    D_0087133C = func_00688945(7, D_00B3C9EC);
    if (!D_00DB2454) {
        local_4i = local_8f->f02 % 12;
        if (!local_4i) {
            if (local_8f->f00 >= 3) {
                local_8f->f00 = 0xffff;
                return;
            }
            local_Cf = (local_8f->f00 << 12) / 2;
            D_00B3C1F8->f08 = -local_8f->f04;
            D_00B3C1F8->f0C = 0;
            D_00B3C1F8->f10 = -0x1388 - local_8f->f08;
            local_10d = func_006631F6(func_00663433((P_00A21A58 *)((int)D_00B3C1F8 + 8), D_00B3C1F8));
            local_10d = local_10d * (0x2000 - local_Cf) >> 12;
            local_8f->f0C = local_8f->f0C * (0x1000 - local_Cf) + D_00B3C1F8->f00 * local_Cf >> 12;
            local_8f->f0E = local_8f->f0E * (0x1000 - local_Cf) + D_00B3C1F8->f02 * local_Cf >> 12;
            local_8f->f10 = local_8f->f10 * (0x1000 - local_Cf) + D_00B3C1F8->f04 * local_Cf >> 12;
            local_Cf = 0x1000 / (3 - local_8f->f00);
            local_8f->f16 = local_10d * local_Cf / 10 >> 12;
            if (0) {
                local_14i = 0xbb8;
            } else {
                local_14i = rand() % 1000 + 0x7d0;
            }
            local_8f->f14 = *(u16 *)&local_14i;
            local_8f->f00++;
        }
        if (local_4i < 10) {
            local_Cf = (local_4i << 12) / 10;
            local_8f->f04 += local_8f->f0C * local_8f->f16 >> 12;
            local_8f->f06 = -local_8f->f14 * func_00661FF8(local_Cf / 2) >> 12;
            local_8f->f08 += local_8f->f10 * local_8f->f16 >> 12;
        } else {
            local_8f->f06 = 0;
        }
        func_004FFBAB((int)local_8f + 4);
    }
    func_004FC576((P_009E5084 *)((int)local_8f + 4), 0x2800, 0);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00871338, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8f->f02++;
    }
}

/* @draft 0x004FFBAB ff7 func_004FFBAB */
S_004FFBAB_m4 *func_004FFBAB(int arg0)
{
    S_004FFBAB_m4 *local_4i;

    local_4i = (S_004FFBAB_m4 *)(D_00B3C9E4 * 12 + (int)&D_00B3C208[0].f00);
    D_00B3C9E4++;
    D_00B3C9E4 %= 160;
    local_4i->f00 = 1;
    local_4i->f02 = 0;
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)arg0;
    return local_4i;
}

/* @draft 0x004FFC0A ff7 func_004FFC0A */
void func_004FFC0A(void)
{
    int local_18;
    int local_14g;
    int unused_10o;
    S_004FFC0A_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_004FFC0A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C0A0 & 1)) {
        D_00B3C0A0 |= 1;
        D_00B3C15C = func_00660AC0(0);
    }
    D_00871348 = func_00688905(0, D_00B3C9EC);
    D_00871358 = func_00688905(6, D_00B3C9EC);
    local_8g = local_Cg->f02;
    if (local_8g < 0) {
        local_14g = (local_8g << 12) / 0;
        local_18 = 0x1000 - local_14g;
    } else {
        local_8g = local_8g;
        if (local_8g < 20) {
            local_18 = 0;
        } else {
            local_8g -= 20;
            if (local_8g < 10) {
                local_14g = (local_8g << 12) / 10;
                local_18 = local_14g;
            } else {
                local_Cg->f00 = 0xffff;
                return;
            }
        }
    }
    local_8g = local_Cg->f02;
    if (local_8g < 30) {
        local_14g = (local_8g << 12) / 30;
        local_14g = func_004FA93D(local_14g, 767);
        local_4i = local_14g * 0x1400 >> 12;
    } else {
        local_8g -= 30;
        if (local_8g < 0) {
            local_4i = 0x1400;
        } else {
            local_8g = local_8g;
            if (local_8g < 0) {
                local_14g = (local_8g << 12) / 0;
                local_4i = (local_14g * -0x1400 >> 12) + 0x1400;
            }
        }
    }
    func_00662E1F(0, 0, 0);
    D_00B3C15C->f08 = local_4i;
    D_00B3C15C->f04 = local_4i;
    D_00B3C15C->f00 = local_4i;
    D_00B3C9B8 = local_4i;
    func_00661945((S_005D2B8F_C *)D_00B3C138, D_00871368, (S_00660E0B_8 *)((int)D_00B3C15C + 16));
    func_00662E50((S_005D2B8F_C *)((int)D_00B3C15C + 16), (P_00A97BB4 *)D_00B3C15C);
    D_00871352 = local_18;
    func_00663133((S_00663133_8 *)((int)D_00B3C15C + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00B3C15C + 16));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_00871348, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00661945((S_005D2B8F_C *)D_00B3C138, D_00871388, (S_00660E0B_8 *)((int)D_00B3C15C + 16));
    func_00662E50((S_005D2B8F_C *)((int)D_00B3C15C + 16), (P_00A97BB4 *)D_00B3C15C);
    D_00871352 = local_18 / 2 + 0x800;
    func_00663133((S_00663133_8 *)((int)D_00B3C15C + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00B3C15C + 16));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_00871348, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00661945((S_005D2B8F_C *)D_00B3C138, D_008713A8, (S_00660E0B_8 *)((int)D_00B3C15C + 16));
    func_00662E50((S_005D2B8F_C *)((int)D_00B3C15C + 16), (P_00A97BB4 *)D_00B3C15C);
    D_00871362 = local_18;
    func_00663133((S_00663133_8 *)((int)D_00B3C15C + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00B3C15C + 16));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_00871358, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        func_0066217C(64, (S_005D2B8F_C *)D_00871368);
        func_0066217C(-64, (S_005D2B8F_C *)D_00871388);
        local_Cg->f02++;
    }
}

/* @draft 0x004FFF8F ff7 func_004FFF8F */
void func_004FFF8F(void)
{
    S_004FFF8F_m10 *local_10i;
    int local_Cd;
    S_004FFF8F_m8 *local_8e;
    int local_4i;

    local_8e = (S_004FFF8F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_Cd = 0; local_Cd < 1; local_Cd++) {
            local_10i = (S_004FFF8F_m10 *)(func_005BEBC0((int)func_00500080) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = rand() & 0xfff;
            local_10i->f04 = func_00661FF8(local_4i) * 0x111c >> 12;
            local_10i->f08 = func_00661FBD(local_4i) * 0x111c >> 12;
            local_10i->f0C = 0xff00;
            local_10i->f0E = local_4i;
            local_10i->f10 = 0;
        }
        local_8e->f02++;
        if (local_8e->f02 >= 20) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x00500080 ff7 func_00500080 */
void func_00500080(void)
{
    int local_10i;
    S_00500080_mC *local_Cd;
    int local_8e;
    int unused_4m;

    local_Cd = (S_00500080_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C0A4 & 1)) {
        D_00B3C0A4 |= 1;
        D_00B3C168 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_008713C8 = func_00688905(5, D_00B3C9EC);
    D_00B3C168->f08 = 0x2000;
    D_00B3C168->f04 = 0x2000;
    local_8e = local_Cd->f02;
    if (local_8e < 3) {
        local_10i = (local_8e << 12) / 3;
        D_00B3C168->f00 = local_10i << 13 >> 12;
        D_008713D2 = 0;
    } else {
        local_8e -= 3;
        if (local_8e < 5) {
            local_10i = (local_8e << 12) / 5;
            D_00B3C168->f00 = 0x2000;
            D_008713D2 = local_10i;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_Cd + 12), (S_005D2B8F_C *)((int)D_00B3C168 + 16));
    D_00B3C168->f22 = local_Cd->f04 * D_00B3C9B8 >> 12;
    D_00B3C168->f26 = 0;
    D_00B3C168->f2A = (local_Cd->f08 * D_00B3C9B8 >> 12) - 0x1388;
    func_00661945((S_005D2B8F_C *)D_00B3C138, (char *)((int)D_00B3C168 + 16), (S_00660E0B_8 *)((int)D_00B3C168 + 16));
    func_00662E50((S_005D2B8F_C *)((int)D_00B3C168 + 16), D_00B3C168);
    func_00663133((S_00663133_8 *)((int)D_00B3C168 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00B3C168 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008713C8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x00500283 ff7 func_00500283 */
void func_00500283(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    S_00500283_m10 *local_10c;
    S_00500283_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_00500283_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!(local_Ch->f02 % 2)) {
        local_10c = (S_00500283_m10 *)(func_005BEBC0((int)func_005003DC) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = rand() & 0xfff;
        if (0) {
            local_14d = 0x5dc;
        } else {
            local_14d = rand() % 1000 + 500;
        }
        local_8g = local_14d;
        local_10c->f04 = local_8g * func_00661FF8(local_4i) >> 12;
        if (0) {
            local_18f = 0;
        } else {
            local_18f = rand() % 1000 - 1000;
        }
        local_10c->f06 = *(u16 *)&local_18f;
        local_10c->f08 = local_8g * func_00661FBD(local_4i) >> 12;
        if (0) {
            local_1Ck = 0x1000;
        } else {
            local_1Ck = rand() % 0xe00 + 512;
        }
        local_10c->f14 = local_1Ck;
    }
    local_Ch->f02++;
    if (local_Ch->f02 >= 30) {
        local_Ch->f00 = 0xffff;
    }
}

/* @draft 0x005003DC ff7 func_005003DC */
void func_005003DC(void)
{
    int local_10i;
    S_005003DC_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_005003DC_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008713D8 = func_00688905(3, D_00B3C9EC);
    local_8e = local_Cd->f02;
    if (local_8e < 2) {
        local_10i = (local_8e << 12) / 2;
        local_4i = local_Cd->f14 * local_10i >> 12;
        D_008713E2 = 0;
    } else {
        local_8e -= 2;
        if (local_8e < 4) {
            local_10i = (local_8e << 12) / 4;
            local_4i = local_Cd->f14;
            D_008713E2 = local_10i;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_004FC576((P_009E5084 *)((int)local_Cd + 4), local_4i, 0);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008713D8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* The round surface at D_008713E8: 33 rings of 16 points, then one record of 24 words for each quad
 * between two rings. */
struct WaveMesh {
    /* 0x0000 */ s16 points[33][16][4];
    /* 0x1080 */ int prims[32][16][24];
};

/* WHAT IT DOES: Draws a round surface whose waves die down.
 * HOW: Waits 13 frames, building the mesh on the first. Then the waves get lower over 30 frames and stay
 *      flat for 32 more. All 32 rings of 16 quads are drawn in one colour, from one of two sets of packets.
 * Entry: nothing. Exit: nothing; the task is ended or its frame count goes up. */
/* @implements 0x005004EF ff7 func_005004EF */
void func_005004EF(void)
{
    int local_20k;
    int local_1Cl;
    S_005004EF_m18 *local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    S_005004EF_m8 *local_8g;
    int local_4i;

    local_8g = (S_005004EF_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B3C9E8 & 1)) {
        D_00B3C9E8 |= 1;
        D_00B3C9B4 = func_00660AC0(0);
    }
    local_4i = local_8g->f02;
    if (local_4i < 13) {
        if (!local_4i) {
            func_005007C8();
            func_005009CE();
        }
    } else {
        if (!D_00DB2454) {
            local_4i -= 13;
            if (local_4i < 30) {
                for (local_14e = 0; local_14e < 1; local_14e++) {
                    local_10c = (local_4i + local_14e << 12) / 30;
                    local_Ch = (local_10c * -1000 >> 12) + 1000;
                    func_00500E76(-((func_00661FF8(local_10c * 5) + 0x1000) / 2) * local_Ch >> 12);
                }
            } else {
                local_4i -= 30;
                if (local_4i < 32) {
                    for (local_14e = 0; local_14e < 1; local_14e++) {
                        func_00500E76(0);
                    }
                } else {
                    local_8g->f00 = 0xffff;
                    return;
                }
            }
        }
        func_00662E1F(D_00BF7578, D_00BF7579, D_00BF757A);
        func_0066BCF7((S_0066BCF7_8 *)D_00871438, D_00BF757C, (P_00A76A28 *)(int)&local_20k);
        local_20k = local_20k & 0xffffff | 0x2c000000;
        func_00663133((S_00663133_8 *)D_00B3C138);
        func_006631C7((S_00660E0B_8 *)D_00B3C138);
        D_00B3C0AC = 0;
        func_00666D40();
        func_00666D6A(11, 4, func_00429924(D_00870E78));
        for (local_14e = 0; local_14e < 32; local_14e++) {
            for (local_1Cl = 0; local_1Cl < 16; local_1Cl++) {
                local_18g = (S_005004EF_m18 *)(((WaveMesh *)D_008713E8)->prims[local_14e][local_1Cl]);
                D_00B3C9B4->f00 = (int)func_0066767F(local_18g->f00, local_18g->f04, local_18g->f08, local_18g->f0C, (int)D_00B3C9B4 + 4, (int *)((int)D_00B3C9B4 + 8));
                if (!(D_00B3C9B4->f08 & 0x60000)) {
                    local_18g[D_00B3C0AC].f14 = local_20k;
                    func_00669EEE((S_00669EEE_m64 *)((int)local_18g + D_00B3C0AC * 40 + 16));
                }
            }
        }
        D_00B3C0AC ^= 1;
    }
    if (!D_00DB2454) {
        local_8g->f02++;
    }
}

/* @draft 0x005007C8 ff7 func_005007C8 */
void func_005007C8(void)
{
    int local_20m[8];

    if (D_0099E20C != 2) {
        D_00871430 = D_0099C3FC;
        D_00871432 = D_0099C400;
        D_00871436 = 128;
        D_00871434 = D_00871436;
    } else {
        D_00871430 = D_0099C3FC;
        D_00871432 = D_0099C400;
        D_00871436 = 256;
        D_00871434 = D_00871436;
    }
    D_00871420 = D_00B3C9C0;
    D_00871410 = D_00871420;
    if (D_00B3C122) {
        D_0087142A = D_00B3C9DA;
    } else {
        D_0087142A = -D_00B3C9DA;
    }
    func_00661945((S_005D2B8F_C *)D_008713F0, (char *)&D_00871410, (S_00660E0B_8 *)(int)local_20m);
    func_005008A5((S_00663133_8 *)(int)local_20m, (S_005008A5_C *)&D_00871430);
}

/* @draft 0x005008A5 ff7 func_005008A5 */
void func_005008A5(S_00663133_8 *arg0, S_005008A5_C *arg1)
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
            D_00870E78 = local_4i->f114;
        }
    }
}

/* WHAT IT DOES: Builds the mesh of the round surface: the quads of 32 rings and the points of 33.
 * HOW: Each quad gets the addresses of its four points and texture coordinates from a circle that grows
 *      with the ring. The coordinates are halved in low resolution. The points lie on circles in one plane,
 *      moved back by 5000.
 * Entry: nothing. Exit: nothing; the mesh is filled in. */
/* @implements 0x005009CE ff7 func_005009CE */
void func_005009CE(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_005009CE_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    for (local_Ch = 0; local_Ch < 32; local_Ch++) {
        local_4i = local_Ch * 4;
        local_8g = local_4i + 4 < 128 ? local_4i + 4 : 127;
        for (local_14e = 0; local_14e < 16; local_14e++) {
            local_10c = (S_005009CE_m10 *)(((WaveMesh *)D_008713E8)->prims[local_Ch][local_14e]);
            local_10c->f00 = (int)D_008713E8 + local_Ch * 128 + local_14e * 8;
            local_10c->f04 = (int)D_008713E8 + local_Ch * 128 + (local_14e + 1) % 16 * 8;
            local_10c->f08 = (int)D_008713E8 + (local_Ch + 1) * 128 + local_14e * 8;
            local_10c->f0C = (int)D_008713E8 + (local_Ch + 1) * 128 + (local_14e + 1) % 16 * 8;
            local_18g = (local_14e << 12) / 16;
            local_20k = (local_14e + 1 << 12) / 16;
            for (local_1Cl = 0; local_1Cl < 1; local_1Cl++) {
                *(int *)((char *)local_10c + local_1Cl * 40 + 16) = 0x9000000;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 28) = (local_4i * func_00661FF8(local_18g) >> 12) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 29) = (local_4i * func_00661FBD(local_18g) >> 12) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 36) = (local_4i * func_00661FF8(local_20k) >> 12) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 37) = (local_4i * func_00661FBD(local_20k) >> 12) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 44) = (local_8g * func_00661FF8(local_18g) >> 12) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 45) = (local_8g * func_00661FBD(local_18g) >> 12) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 52) = (local_8g * func_00661FF8(local_20k) >> 12) + 128;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 53) = (local_8g * func_00661FBD(local_20k) >> 12) + 128;
                *(s16 *)((char *)local_10c + local_1Cl * 40 + 38) = 300;
                if (D_0099E20C != 2) {
                    *(u8 *)((char *)local_10c + local_1Cl * 40 + 28) >>= 1;
                    *(u8 *)((char *)local_10c + local_1Cl * 40 + 29) >>= 1;
                    *(u8 *)((char *)local_10c + local_1Cl * 40 + 36) >>= 1;
                    *(u8 *)((char *)local_10c + local_1Cl * 40 + 37) >>= 1;
                    *(u8 *)((char *)local_10c + local_1Cl * 40 + 44) >>= 1;
                    *(u8 *)((char *)local_10c + local_1Cl * 40 + 45) >>= 1;
                    *(u8 *)((char *)local_10c + local_1Cl * 40 + 52) >>= 1;
                    *(u8 *)((char *)local_10c + local_1Cl * 40 + 53) >>= 1;
                }
            }
        }
    }
    for (local_Ch = 0; local_Ch < 33; local_Ch++) {
        local_4i = local_Ch < 32 ? local_Ch * 4 * 96 : 0x2fa0;
        for (local_14e = 0; local_14e < 16; local_14e++) {
            local_18g = (local_14e << 12) / 16;
            *(s16 *)((char *)D_008713E8 + local_Ch * 128 + local_14e * 8) = local_4i * func_00661FF8(local_18g) >> 12;
            *(s16 *)((char *)D_008713E8 + local_Ch * 128 + local_14e * 8 + 2) = 0;
            *(s16 *)((char *)D_008713E8 + local_Ch * 128 + local_14e * 8 + 4) = (-local_4i * func_00661FBD(local_18g) >> 12) - 0x1388;
        }
    }
}

/* @draft 0x00500E76 ff7 func_00500E76 */
void func_00500E76(s16 arg0)
{
    int local_8a;
    int local_4i;

    for (local_4i = 32; local_4i > 0; local_4i--) {
        for (local_8a = 0; local_8a < 16; local_8a++) {
            *(s16 *)((char *)D_008713E8 + local_4i * 128 + local_8a * 8 + 2) = *(s16 *)((char *)D_008713E8 + (local_4i - 1) * 128 + local_8a * 8 + 2);
        }
    }
    for (local_4i = 0; local_4i < 16; local_4i++) {
        *(s16 *)((char *)D_008713E8 + local_4i * 8 + 2) = arg0;
    }
}

/* @draft 0x00500F0F ff7 func_00500F0F */
void func_00500F0F(s16 arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_00500F3C) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
}

/* @draft 0x00500F3C ff7 func_00500F3C */
void func_00500F3C(void)
{
    S_00500F3C_m10 *local_10i;
    S_00500F3C_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_00500F3C_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = (S_00500F3C_m10 *)(local_Cd->f00 * 0x1aec + (int)&D_00BD2828[0].f00);
    if (!(D_00B3C200 & 1)) {
        D_00B3C200 |= 1;
        D_00B3B4A8 = (P_009E5084 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        if (!local_Cd->f02) {
            local_Cd->f06 = local_10i->f168;
            local_Cd->f04 = local_10i->f25;
        }
        D_00B3B4A8->f02 = 0;
        D_00B3B4A8->f00 = 0;
        D_00B3B4A8->f04 = 0xec78;
        func_006617FF((S_005D2B8F_C *)&D_00B3C9C0, D_00B3B4A8, (P_00BADF18 *)D_00B3B4A8);
        D_00B3B4A8->f08 = local_10i->f166 - (D_00B3B4A8->f00 + D_00B3C9D2);
        D_00B3B4A8->f0C = 0;
        D_00B3B4A8->f10 = local_10i->f16A - (D_00B3B4A8->f04 + D_00B3C9DA);
        local_8e = func_006631F6(func_00663370((P_00A21A58 *)((int)D_00B3B4A8 + 8), (P_00A21A58 *)((int)D_00B3B4A8 + 8)));
        local_4i = (local_8e % 384 << 12) / 384;
        local_8e /= 384;
        local_10i->f168 = D_008713E8[local_8e].f02 * (0x1000 - local_4i) + D_008713E8[local_8e + 1].f02 * local_4i >> 12;
        if (local_10i->f168 != local_Cd->f06) {
            local_10i->f25 |= 0x10;
        }
        local_Cd->f02++;
        if (local_Cd->f02 >= 75) {
            local_10i->f168 = local_Cd->f06;
            local_10i->f25 = local_10i->f25 & ~0x10 | local_Cd->f04 & 0x10;
            local_Cd->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050116F ff7 func_0050116F */
void func_0050116F(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    S_0050116F_m4 *local_4i;

    local_4i = (S_0050116F_m4 *)(func_005BEBC0((int)func_005011BE) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    local_4i->f08 = arg2;
    local_4i->f0A = arg3;
}

/* @draft 0x005011BE ff7 func_005011BE */
void func_005011BE(void)
{
    int local_10i;
    S_005011BE_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_005011BE_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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

/* @draft 0x005012E7 ff7 func_005012E7 */
void func_005012E7(void)
{
    S_005012E7_m4 *local_4i;

    local_4i = (S_005012E7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_005BFAB7(7);
        }
        if (local_4i->f02 == 12) {
            func_005BFBAC(10);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}
