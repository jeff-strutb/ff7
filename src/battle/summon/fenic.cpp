#include "game.h"

/* @draft 0x00514FD0 ff7 func_00514FD0 */
void func_00514FD0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4BDC0) {
        local_E4o = 9;
        local_4i = (S_00428FFC_mC *)D_008905C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/FENIC", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4BDC0, local_18e);
        func_0073F54D(D_008905B8);
    }
}

/* @draft 0x00515071 ff7 func_00515071 */
int func_00515071(int arg0, int arg1)
{
    D_00B4BD58 = (S_0044246C_m50 *)func_00666D07();
    func_00514FD0();
    func_00515097(arg0, arg1);
    return 0;
}

/* @draft 0x00515097 ff7 func_00515097 */
void func_00515097(int arg0, int arg1)
{
    int local_8a;
    s16 local_4i;

    func_005BFE39(D_00B4BD50 = arg0, (S_005BFE39_C *)(int)&local_8a);
    if (local_4i > D_00BD2828[arg1].f16A) {
        D_00B4BDE2 = local_4i - 0x1388;
    } else {
        D_00B4BDEA = 0x800;
        D_00B4BDE2 = local_4i + 0x1388;
    }
    func_00662598((P_009E5084 *)D_00B4BDE8, (S_005D2B8F_C *)D_00B4BDC8);
    if (rand() & 0x100) {
        func_00515168((int)D_00890690, (int)D_00B4BDC8, arg1);
    } else {
        func_00515168((int)D_00890740, (int)D_00B4BDC8, arg1);
    }
    func_005BEBC0((int)func_00516207);
    D_00BEE214 |= 8;
}

/* @draft 0x00515168 ff7 func_00515168 */
void func_00515168(int arg0, int arg1, int arg2)
{
    S_00515168_m4 *local_4i;

    local_4i = (S_00515168_m4 *)(func_005BEBC0((int)func_005151A8) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x005151A8 ff7 func_005151A8 */
void func_005151A8(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_005151A8_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_005151A8_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_005151A8_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_005151A8_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00B4BD8A = 0;
            D_00B4B482 = 0;
            D_00B4BD94 = 0xffff;
            D_00B4B48C = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00B4BD8A || !D_00B4B482) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00B4BD74 = (P_00B4BD74 *)&D_00B4BD88;
                D_00B4BD78 = (P_00B4BD78 *)&D_00B4B480;
            } else {
                D_00B4BD74 = (P_00B4BD74 *)&D_00B4B480;
                D_00B4BD78 = (P_00B4BD78 *)&D_00B4BD88;
            }
            D_00B4BD74->f00 = local_12C & ~0xc0;
            switch ((u32)D_00B4BD74->f00) {
            case 0:
                D_00B4BD74->f02 = func_005160EE((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00B4BD74->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B4BD74->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B4BD74->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00B4BD74->f02 = func_005160EE((int *)((int)local_Ci + 12));
                D_00B4BD74->f20 = (*local_Ci->f0C - D_00B4BD74->f10) / D_00B4BD74->f02;
                local_Ci->f0C++;
                D_00B4BD74->f22 = (*local_Ci->f0C - D_00B4BD74->f12) / D_00B4BD74->f02;
                local_Ci->f0C++;
                D_00B4BD74->f24 = (*local_Ci->f0C - D_00B4BD74->f14) / D_00B4BD74->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00B4BD78->f10 - D_00B4BD74->f10;
                local_18e->f02 = D_00B4BD78->f12 - D_00B4BD74->f12;
                local_18e->f04 = D_00B4BD78->f14 - D_00B4BD74->f14;
                D_00B4BD74->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00B4BD74 + 24) = *(Block8 *)((char *)D_00B4BD74 + 16);
                D_00B4BD74->f02 = func_005160EE((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B4BD74->f20 = (local_18e->f00 - D_00B4BD74->f10) / D_00B4BD74->f02;
                D_00B4BD74->f22 = (local_18e->f02 - D_00B4BD74->f12) / D_00B4BD74->f02;
                D_00B4BD74->f24 = (local_18e->f04 - D_00B4BD74->f14) / D_00B4BD74->f02;
                switch (D_00B4BD78->f00) {
                case 2:
                    local_20f->f00 = D_00B4BD78->f10 + D_00B4BD78->f20 * D_00B4BD78->f02;
                    local_20f->f02 = D_00B4BD78->f12 + D_00B4BD78->f22 * D_00B4BD78->f02;
                    local_20f->f04 = D_00B4BD78->f14 + D_00B4BD78->f24 * D_00B4BD78->f02;
                    break;
                default:
                    local_20f->f00 = D_00B4BD78->f10;
                    local_20f->f02 = D_00B4BD78->f12;
                    local_20f->f04 = D_00B4BD78->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00B4BD74->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00B4BD74->f04) / D_00B4BD74->f02;
                break;
            case 4:
                D_00B4BD74->f02 = func_005160EE((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00B4BD74->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00B4BD74->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00B4BD74->f14;
                local_Ci->f0C++;
                D_00B4BD74->f18 = (local_18e->f00 - D_00B4BD74->f20 * D_00B4BD74->f02) * 2 / (D_00B4BD74->f02 * D_00B4BD74->f02);
                D_00B4BD74->f1A = (local_18e->f02 - D_00B4BD74->f22 * D_00B4BD74->f02) * 2 / (D_00B4BD74->f02 * D_00B4BD74->f02);
                D_00B4BD74->f1C = (local_18e->f04 - D_00B4BD74->f24 * D_00B4BD74->f02) * 2 / (D_00B4BD74->f02 * D_00B4BD74->f02);
                break;
            case 5:
                D_00B4BD74->f02 = func_005160EE((int *)((int)local_Ci + 12));
                D_00B4BD74->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00B4BD74->f04 = 0;
                D_00B4BD74->f08 = 0x1000 / D_00B4BD74->f02;
                D_00B4BD74->f18 = D_00B4BD74->f10;
                D_00B4BD74->f1A = D_00B4BD74->f12;
                D_00B4BD74->f1C = D_00B4BD74->f14;
                D_00B4BD74->f20 = *local_Ci->f0C - D_00B4BD74->f10;
                local_Ci->f0C++;
                D_00B4BD74->f22 = *local_Ci->f0C - D_00B4BD74->f12;
                local_Ci->f0C++;
                D_00B4BD74->f24 = *local_Ci->f0C - D_00B4BD74->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00B4BD74->f0C = *local_Ci->f0C++)) {
                    D_00B4BD74->f0C = local_Ci->f14;
                }
                D_00B4BD74->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00B4BD74->f0C = 0xffff;
                break;
            case 9:
                D_00B4BD74->f02 = func_005160EE((int *)((int)local_Ci + 12));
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
        D_00B4BD74 = (P_00B4BD74 *)&D_00B4BD88;
        D_00B4BD78 = (P_00B4BD78 *)&D_00B4B480;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00B4BD74->f00) {
            case 0:
                break;
            case 4:
                D_00B4BD74->f20 += D_00B4BD74->f18;
                D_00B4BD74->f22 += D_00B4BD74->f1A;
                D_00B4BD74->f24 += D_00B4BD74->f1C;
            case 2:
                D_00B4BD74->f10 += D_00B4BD74->f20;
                D_00B4BD74->f12 += D_00B4BD74->f22;
                D_00B4BD74->f14 += D_00B4BD74->f24;
                break;
            case 3:
                D_00B4BD74->f18 += D_00B4BD74->f20;
                D_00B4BD74->f1A += D_00B4BD74->f22;
                D_00B4BD74->f1C += D_00B4BD74->f24;
                D_00B4BD74->f04 += D_00B4BD74->f08;
                local_8h->f00 = D_00B4BD78->f10 - D_00B4BD74->f18;
                local_8h->f04 = D_00B4BD78->f12 - D_00B4BD74->f1A;
                local_8h->f08 = D_00B4BD78->f14 - D_00B4BD74->f1C;
                func_00663433(local_8h, local_18e);
                D_00B4BD74->f10 = D_00B4BD78->f10 - (local_18e->f00 * D_00B4BD74->f04 >> 12);
                D_00B4BD74->f12 = D_00B4BD78->f12 - (local_18e->f02 * D_00B4BD74->f04 >> 12);
                D_00B4BD74->f14 = D_00B4BD78->f14 - (local_18e->f04 * D_00B4BD74->f04 >> 12);
                break;
            case 5:
                D_00B4BD74->f04 += D_00B4BD74->f08;
                local_4i = D_00B4BD74->f04;
                local_4i = func_00516128(local_4i, D_00B4BD74->f28);
                D_00B4BD74->f10 = D_00B4BD74->f18 + (D_00B4BD74->f20 * local_4i >> 12);
                D_00B4BD74->f12 = D_00B4BD74->f1A + (D_00B4BD74->f22 * local_4i >> 12);
                D_00B4BD74->f14 = D_00B4BD74->f1C + (D_00B4BD74->f24 * local_4i >> 12);
            }
            D_00B4BD74->f02--;
            D_00B4BD74 = (P_00B4BD74 *)&D_00B4B480;
            D_00B4BD78 = (P_00B4BD78 *)&D_00B4BD88;
        }
    }
    if (local_Ci->f10) {
        if (D_00B4BD88 != 9) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00B4BD94 == -1) {
                func_0066298C((P_009E5084 *)&D_00B4BD98, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B4BD98, local_8h);
                if (D_00B4BD96 != -1) {
                    func_005D2D70(D_00B4BD94, D_00B4BD96, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B4BD94].f166;
                    local_18e->f02 = D_00BD2828[D_00B4BD94].f168;
                    local_18e->f04 = D_00BD2828[D_00B4BD94].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00B4B480 != 9) {
            if (D_00B4B48C == -1) {
                func_0066298C((P_009E5084 *)&D_00B4B490, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00B4B490, local_8h);
                if (D_00B4B48E != -1) {
                    func_005D2D70(D_00B4B48C, D_00B4B48E, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00B4B48C].f166;
                    local_18e->f02 = D_00BD2828[D_00B4B48C].f168;
                    local_18e->f04 = D_00BD2828[D_00B4B48C].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00B4BD88 != 9) {
            *(int *)&D_00BE3808 = D_00B4BD98;
            *(int *)&D_00BE380C = D_00B4BD9C;
        }
        if (D_00B4B480 != 9) {
            *(int *)&D_00BEC850 = D_00B4B490;
            *(int *)&D_00BEC854 = D_00B4B494;
        }
    }
}

/* @draft 0x005160EE ff7 func_005160EE */
s16 func_005160EE(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00B44466[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00516128 ff7 func_00516128 */
int func_00516128(int arg0, int arg1)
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

/* @draft 0x00516207 ff7 func_00516207 */
void func_00516207(void)
{
    int local_40j;
    int local_3Cn;
    int local_38g;
    int local_34i;
    int local_30f;
    int local_2Cj;
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18p;
    S_00516207_m14 *local_14a;
    int local_10n;
    S_004FAA1C_m14 *local_Cj;
    S_00516207_m8 *local_8h;
    int local_4i;

    local_8h = (S_00516207_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B4BDB4 & 1)) {
        D_00B4BDB4 |= 1;
        D_00B4BD84 = (P_00B4BD84 *)func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00B4BDC8, (S_00660E0B_8 *)D_00B44448);
    if (D_00DB2454) {
        return;
    }
    if (0) {
        local_28 = D_00B4BE48 % 512;
        D_00B4BE48++;
        local_2Cj = 100;
        local_18p = 256;
        local_34i = 256;
        local_20b = 0;
        local_24e = 0;
        local_30f = 0;
        local_1Cf = -1;
        if (func_00429924(D_008908D8)) {
            func_00669D29(local_28, local_2Cj, local_18p, local_34i, local_20b, local_24e, local_30f, 0x3f800000, local_1Cf, 0, func_00429924(D_008908D8));
        }
    }
    local_4i = local_8h->f02;
    if (local_4i < 10) {
        if (!local_4i) {
            D_00890940 = D_0099C3FC;
            D_00890942 = D_0099C400;
            D_00B4BE42 = func_006615D2() * 24;
            func_00518267((S_00518267_8 *)D_00B4BE40, (S_00518267_C *)&D_00890940);
            func_005184E1();
        }
    } else {
        local_4i -= 10;
        if (local_4i < 45) {
            if (!local_4i) {
                local_14a = (S_00516207_m14 *)(func_005BEBC0((int)func_00516A3F) * 32 + (int)&D_00BECDC8[0].f00);
                local_14a->f04 = 0;
                local_14a->f06 = 0xf3cb;
                local_14a->f08 = 0;
                local_14a->f0C = 0;
                local_14a->f0E = 156;
                local_14a->f10 = 0;
                local_14a->f14 = 0x1000;
                func_005BEBC0((int)func_00518863);
            }
            if (!local_4i) {
                func_005BFF63(34, 64, 0);
            }
        } else {
            local_4i -= 45;
            if (local_4i < 20) {
                if (!local_4i) {
                    func_005BFF63(34, 64, 1);
                }
                if (!local_4i) {
                    local_14a = (S_00516207_m14 *)(func_005BEBC0((int)func_00516D83) * 32 + (int)&D_00BECDC8[0].f00);
                    local_14a->f04 = 0;
                    local_14a->f06 = 0;
                    local_14a->f08 = 0;
                }
                if (local_4i == 19) {
                    local_Cj = func_005BFA10(1);
                    local_Cj->f04 = D_00B4BDDA;
                    local_Cj->f06 = 0xfc18;
                    local_Cj->f08 = D_00B4BDE2;
                    local_Cj->f10 = D_00B4BDEA ^ 0x800;
                }
            } else {
                local_4i -= 20;
                if (local_4i < 20) {
                    if (!local_4i) {
                        local_14a = (S_00516207_m14 *)(func_005BEBC0((int)func_0051702E) * 32 + (int)&D_00BECDC8[0].f00);
                        local_14a = (S_00516207_m14 *)(func_005BEBC0((int)func_0051728A) * 32 + (int)&D_00BECDC8[0].f00);
                        func_005BEBC0((int)func_00518A6F);
                        func_005BEBC0((int)func_00518B77);
                    }
                } else {
                    local_4i -= 20;
                    if (local_4i < 25) {
                        if (local_4i < 15) {
                            func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)D_00BD7C68, (S_00663133_8 *)((int)D_00B4BD84 + 24));
                            func_00663133((S_00663133_8 *)D_00B4BDC8);
                            func_006631C7((S_00660E0B_8 *)((int)D_00B4BD84 + 24));
                            func_0066298C((P_009E5084 *)D_00890948, (P_00A21A58 *)((int)D_00B4BD84 + 8), (int *)((int)D_00B4BD84 + 56));
                            D_00BEC850 = D_00B4BD84->f08;
                            D_00BEC852 = D_00B4BD84->f0C;
                            D_00BEC854 = D_00B4BD84->f10;
                            func_0066298C((P_009E5084 *)D_00890950, (P_00A21A58 *)((int)D_00B4BD84 + 8), (int *)((int)D_00B4BD84 + 56));
                            D_00BE3808 = D_00B4BD84->f08;
                            D_00BE380A = D_00B4BD84->f0C;
                            D_00BE380C = D_00B4BD84->f10;
                        }
                    } else {
                        local_4i -= 25;
                        if (local_4i < 10) {
                            if (!local_4i) {
                                local_14a = (S_00516207_m14 *)(func_005BEBC0((int)func_00518D9D) * 32 + (int)&D_00BECDC8[0].f00);
                                for (local_10n = 0; local_10n < 100; local_10n++) {
                                    D_00890688[local_10n].f00 = 0;
                                    D_00890688[local_10n].f02 = 0xf830;
                                    D_00890688[local_10n].f04 = 0;
                                    if (0) {
                                        local_38g = 0x600;
                                    } else {
                                        local_38g = rand() % 0x400 + 512;
                                    }
                                    D_00890688[local_10n].f10 = local_38g;
                                    D_00B4BD84->f00 = rand() & 0x1ff;
                                    D_00B4BD84->f02 = 0;
                                    if (0) {
                                        local_3Cn = 0x1000;
                                    } else {
                                        local_3Cn = rand() % 0x1000;
                                    }
                                    D_00B4BD84->f04 = local_3Cn;
                                    func_00662598((P_009E5084 *)D_00B4BD84, (S_005D2B8F_C *)((int)D_00B4BD84 + 24));
                                    D_00B4BD84->f00 = 0;
                                    if (0) {
                                        local_40j = 500;
                                    } else {
                                        local_40j = rand() % 200 + 300;
                                    }
                                    D_00B4BD84->f02 = -local_40j;
                                    D_00B4BD84->f04 = 0;
                                    func_006617FF((S_005D2B8F_C *)((int)D_00B4BD84 + 24), (P_009E5084 *)D_00B4BD84, (P_00BADF18 *)((int)D_00890688 + local_10n * 20 + 8));
                                }
                            }
                        } else {
                            local_4i -= 10;
                            if (local_4i < 20) {
                                if (!local_4i) {
                                    local_14a = (S_00516207_m14 *)(func_005BEBC0((int)func_00517745) * 32 + (int)&D_00BECDC8[0].f00);
                                    local_14a->f04 = 0;
                                    local_14a->f06 = 0xf448;
                                    local_14a->f08 = 0;
                                }
                            } else {
                                local_4i -= 20;
                                if (local_4i < 20) {
                                    if (!local_4i) {
                                        func_005BFF63(34, 64, 2);
                                    }
                                    if (!local_4i) {
                                        local_14a = (S_00516207_m14 *)(func_005BEBC0((int)func_00517BEA) * 32 + (int)&D_00BECDC8[0].f00);
                                        local_14a->f04 = 0;
                                        local_14a->f06 = 0xf448;
                                        local_14a->f08 = 0xfc18;
                                        local_14a = (S_00516207_m14 *)(func_005BEBC0((int)func_00517869) * 32 + (int)&D_00BECDC8[0].f00);
                                        local_14a->f04 = 0;
                                        local_14a->f06 = 0xf448;
                                        local_14a->f08 = 0x36b0;
                                        local_14a->f0C = 0;
                                        local_14a->f0E = 0xf448;
                                        local_14a->f10 = 0xe4a8;
                                        local_14a = (S_00516207_m14 *)(func_005BEBC0((int)func_00517F76) * 32 + (int)&D_00BECDC8[0].f00);
                                    }
                                } else {
                                    local_4i -= 20;
                                    if (local_4i < 45) {
                                        if (local_4i == 43) {
                                            local_Cj = func_005BFA10(2);
                                        }
                                    } else {
                                        for (local_10n = 0; local_10n < 10; local_10n++) {
                                            if (D_00B4BD50 & 1 << local_10n) {
                                                func_005C00C8(local_10n);
                                            }
                                        }
                                        D_00BEE214 = 0;
                                        local_8h->f00 = 0xffff;
                                        if (D_008908D8 >= 0) {
                                            func_00429868(D_008908D8);
                                            D_008908D8 = -1;
                                        }
                                        func_0073BF7B(497, 15);
                                        func_0073BF7B(498, 15);
                                        func_0073BF7B(499, 15);
                                        func_0073BF7B(500, 15);
                                        func_0073BF7B(501, 15);
                                        func_0073BF7B(502, 15);
                                        func_0073BF7B(503, 15);
                                        func_0073BF7B(504, 15);
                                        func_0073BF7B(505, 15);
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

/* @draft 0x00516A3F ff7 func_00516A3F */
void func_00516A3F(void)
{
    S_00516A3F_mC *local_Cb;
    int local_8;
    S_00516A3F_m4 *local_4i;

    local_4i = (S_00516A3F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890800 = func_00688985(6, D_00B4BDC0);
    D_00890804 = func_00688945(6, D_00B4BDC0);
    func_00516BD4((P_009E5084 *)((int)local_4i + 4), 0x400, 0);
    D_00B4BD58 = func_005D1F6B((S_005D1F6B_8 *)&D_00890800, D_00BD27D8 + 112, 12, D_00B4BD58);
    if (!D_00DB2454) {
        local_8 = (u8)(local_4i->f02 * 192) + 192;
        while (local_8 >= 256) {
            local_Cb = (S_00516A3F_mC *)(func_005BEBC0((int)func_00516CAF) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = local_4i->f04 + rand() % 400 + (-200);
            local_Cb->f06 = local_4i->f06 + rand() % 400 + (-200);
            local_Cb->f08 = local_4i->f08 + rand() % 400 + (-200);
            local_Cb->f14 = 0x1000;
            local_8 -= 256;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 20) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f06 += local_4i->f0E;
        }
    }
}

/* @draft 0x00516BD4 ff7 func_00516BD4 */
int func_00516BD4(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00B4BE00 = arg1;
    D_00B4BDF8 = D_00B4BE00;
    D_00B4BDF0 = D_00B4BDF8;
    func_00663133((S_00663133_8 *)D_00B44448);
    func_006631C7((S_00660E0B_8 *)D_00B44448);
    func_0066298C(arg0, (P_00A21A58 *)&D_00B4BE02, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00B4BE02, (P_00A21A58 *)(int)&local_14i);
        D_00B4BE02 += local_14i * arg2 >> 12;
        D_00B4BE06 += local_10d * arg2 >> 12;
        D_00B4BE0A += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00B4BDF0);
    func_006631C7((S_00660E0B_8 *)&D_00B4BDF0);
    return (int)&D_00B4BDF0;
}

/* @draft 0x00516CAF ff7 func_00516CAF */
void func_00516CAF(void)
{
    S_00516CAF_m4 *local_4i;

    local_4i = (S_00516CAF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008907F0 = func_00688985(7, D_00B4BDC0);
    D_008907F4 = func_00688945(7, D_00B4BDC0);
    func_00516BD4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_008907FC = local_4i->f02;
    D_00B4BD58 = func_005D1F6B((S_005D1F6B_8 *)&D_008907F0, D_00BD27D8 + 112, 12, D_00B4BD58);
    if (!D_00DB2454 && D_008907F0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008907F0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00516D83 ff7 func_00516D83 */
void func_00516D83(void)
{
    S_00663133_8 *local_1Ck;
    int unused_18b;
    S_005D2B8F_C *local_14d;
    P_009E5084 *local_10c;
    S_00516D83_mC *local_Ch;
    P_00A97BB4 *local_8g;
    int local_4i;

    local_Ch = (S_00516D83_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14d = (S_005D2B8F_C *)func_00660AC0(0);
    local_10c = (P_009E5084 *)((int)local_14d + 30);
    local_8g = (P_00A97BB4 *)((int)local_10c + 8);
    local_1Ck = (S_00663133_8 *)((int)local_8g + 16);
    local_4i = local_Ch->f02;
    if (local_4i < 20) {
        local_8g->f08 = (local_4i << 12) / 20;
        local_8g->f04 = local_8g->f08;
        local_8g->f00 = local_8g->f04;
        D_0089081A = 0;
    } else {
        local_4i -= 20;
        if (local_4i < 0) {
            local_8g->f08 = 0x1000;
            local_8g->f04 = 0x1000;
            local_8g->f00 = 0x1000;
            D_0089081A = 0;
        } else {
            local_4i = local_4i;
            if (local_4i < 45) {
                local_8g->f08 = local_4i * 0x800 / 45 + 0x1000;
                local_8g->f04 = local_8g->f08;
                local_8g->f00 = local_8g->f04;
                D_0089081A = (local_4i << 12) / 45;
            } else {
                local_Ch->f00 = 0xffff;
                return;
            }
        }
    }
    local_10c->f00 = 0;
    local_10c->f02 = local_Ch->f02 * 128;
    local_10c->f04 = 0;
    func_00662598(local_10c, local_14d);
    func_00662E50(local_14d, local_8g);
    local_14d->f12 = local_Ch->f04;
    local_14d->f16 = local_Ch->f06;
    local_14d->f1A = local_Ch->f08;
    func_00661945((S_005D2B8F_C *)D_00B44448, (char *)local_14d, (S_00660E0B_8 *)local_1Ck);
    func_00663133(local_1Ck);
    func_006631C7((S_00660E0B_8 *)local_1Ck);
    func_00662E1F(0, 0, 0);
    D_00890810 = func_00688905(0, D_00B4BDC0);
    D_00B4BD58 = func_005D1B14((S_005D1B14_8 *)&D_00890810, D_00BD27D8 + 112, 12, D_00B4BD58);
    local_10c->f02 = local_Ch->f02 * -128;
    func_00662598(local_10c, local_14d);
    func_00662E50(local_14d, local_8g);
    func_00661AF5((S_005D2B8F_C *)D_00B44448, local_14d, local_1Ck);
    func_00663133(local_1Ck);
    D_00890810 = func_00688905(1, D_00B4BDC0);
    D_00B4BD58 = func_005D1B14((S_005D1B14_8 *)&D_00890810, D_00BD27D8 + 112, 12, D_00B4BD58);
    if (!D_00DB2454) {
        local_Ch->f02++;
    }
}

/* @draft 0x0051702E ff7 func_0051702E */
void func_0051702E(void)
{
    S_0051702E_m14 *local_14i;
    int local_10d;
    S_0051702E_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = (S_0051702E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_10d = 0; local_10d < 3; local_10d++) {
            local_14i = (S_0051702E_m14 *)(func_005BEBC0((int)func_00517153) * 32 + (int)&D_00BECDC8[0].f00);
            local_14i->f14 = rand() % 0x600 + 512;
            local_8f = rand() % 1000 + 500;
            local_4i = rand() & 0xfff;
            local_14i->f04 = func_00661FF8(local_4i) * local_8f >> 12;
            local_14i->f06 = 0xfe0c;
            local_14i->f08 = func_00661FBD(local_4i) * local_8f >> 12;
            local_14i->f0E = -(rand() % 500 + 500);
        }
        local_Cf->f02++;
        if (local_Cf->f02 >= 45) {
            local_Cf->f00 = 0xffff;
        }
    }
}

/* @draft 0x00517153 ff7 func_00517153 */
void func_00517153(void)
{
    S_00517153_m8 *local_8a;
    int local_4i;

    local_8a = (S_00517153_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890820 = func_00688985(6, D_00B4BDC0);
    D_00890824 = func_00688945(6, D_00B4BDC0);
    local_4i = local_8a->f02;
    if (local_4i < 10) {
        D_00890828 = 0x2e808080;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_0089082A = local_4i * -128 / 5 + 128;
            D_00890829 = D_0089082A;
            *(u8 *)&D_00890828 = D_00890829;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    func_00516BD4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, 0);
    D_00B4BD58 = func_005D1F6B((S_005D1F6B_8 *)&D_00890820, D_00BD27D8 + 112, 12, D_00B4BD58);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f06 += local_8a->f0E;
        local_8a->f0E = local_8a->f0E * 0xd00 >> 12;
    }
}

/* @draft 0x0051728A ff7 func_0051728A */
void func_0051728A(void)
{
    S_0051728A_m14 *local_14i;
    int unused_10;
    int local_Cf;
    S_0051728A_m8 *local_8f;
    int unused_4m;

    local_8f = (S_0051728A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8f->f02) {
            for (local_Cf = 0; local_Cf < 20; local_Cf++) {
                D_00B4BD60[local_Cf] = 0;
            }
        }
        if (!(local_8f->f02 % 1)) {
            local_14i = (S_0051728A_m14 *)(func_005BEBC0((int)func_0051744D) * 32 + (int)&D_00BECDC8[0].f00);
            D_00B4BE10 = rand() % 20;
            while (D_00B4BD60[D_00B4BE10]) {
                D_00B4BE10 = (D_00B4BE10 + 1) % 20;
            }
            D_00B4BD60[D_00B4BE10] = 1;
            D_00B4BE10 = (D_00B4BE10 << 12) / 20 + rand() % 153;
            local_14i->f04 = func_00661FF8(D_00B4BE10) * 0x5dc >> 12;
            local_14i->f06 = 0xfe0c;
            local_14i->f08 = func_00661FBD(D_00B4BE10) * 0x5dc >> 12;
            local_14i->f0C = 0;
            local_14i->f0E = D_00B4BE10;
            local_14i->f10 = 0;
            local_14i->f14 = rand() % 250 + 50;
            local_14i->f16 = rand() % 16 + 16;
        }
        local_8f->f02++;
        if (local_8f->f02 >= 20) {
            local_8f->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051744D ff7 func_0051744D */
void func_0051744D(void)
{
    int *local_2C;
    int local_28h;
    S_00663133_8 *local_24f;
    int local_20g;
    int local_1Ch;
    int *local_18b;
    S_0051744D_m14 *local_14p;
    S_00441CD3_m80 *local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_14p = (S_0051744D_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_24f = (S_00663133_8 *)func_00660AC0(0);
    local_28h = (int)local_24f + 30;
    local_2C = (int *)(local_28h + 30);
    local_4i = (int)local_2C + 4;
    local_18b = (int *)(local_4i + 4);
    local_8h = (int)local_18b + 4;
    local_Cj = local_14p->f02;
    if (local_Cj < 5) {
        local_1Ch = local_14p->f14 * local_Cj / 5;
    } else {
        local_Cj -= 5;
        if (local_Cj < 30) {
            local_1Ch = local_14p->f14;
        } else {
            local_Cj -= 30;
            if (local_Cj < 5) {
                if (!D_00DB2454) {
                    local_14p->f0C -= local_14p->f16;
                }
                local_1Ch = local_14p->f14;
            } else {
                local_Cj -= 5;
                if (local_Cj < 5) {
                    if (!D_00DB2454) {
                        local_14p->f0C -= local_14p->f16;
                    }
                    local_1Ch = local_14p->f14 + (0 - local_14p->f14) * local_Cj / 5;
                } else {
                    local_14p->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    D_00890840 = -local_1Ch;
    D_00890830 = D_00890840;
    D_00890848 = local_1Ch;
    D_00890838 = D_00890848;
    func_00662598((P_009E5084 *)((int)local_14p + 12), (S_005D2B8F_C *)local_24f);
    local_24f->f12 = local_14p->f04;
    local_24f->f16 = local_14p->f06;
    local_24f->f1A = local_14p->f08;
    func_00661945((S_005D2B8F_C *)D_00B44448, (char *)local_24f, (S_00660E0B_8 *)local_24f);
    func_00663133(local_24f);
    func_006631C7((S_00660E0B_8 *)local_24f);
    func_00666D40();
    local_10a = func_00666D07();
    D_0089083A = 0xfc18;
    D_00890832 = D_0089083A;
    D_0089084A = 0;
    D_00890842 = D_0089084A;
    for (local_20g = 0; local_20g < 8; local_20g++) {
        *local_2C = (int)func_0066767F((P_00A2AB88 *)&D_00890830, (S_006672BF_C *)&D_00890838, (S_006672BF_10 *)&D_00890840, (S_006672BF_14 *)&D_00890848, local_4i, local_18b);
        if (!(*local_18b & 0x60000)) {
            local_10a->f00 = 0x5000000;
            local_10a->f04 = 0x2a408080;
            func_00669EEE((S_00669EEE_m64 *)local_10a);
            *(int *)&local_10a += 24;
        }
        D_00890832 += 0xfc18;
        D_0089083A += 0xfc18;
        D_00890842 += 0xfc18;
        D_0089084A += 0xfc18;
    }
    if (!D_00DB2454) {
        local_14p->f02++;
    }
}

/* @draft 0x00517745 ff7 func_00517745 */
void func_00517745(void)
{
    S_00517745_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00517745_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = local_Cb->f02;
    if (local_8 < 5) {
        D_00890862 = local_8 * -0x1000 / 5 + 0x1000;
    } else {
        local_8 -= 5;
        if (local_8 < 5) {
            D_00890862 = 0;
        } else {
            local_8 -= 5;
            if (local_8 < 5) {
                D_00890862 = (local_8 << 12) / 5;
            } else {
                local_Cb->f00 = 0xffff;
                return;
            }
        }
    }
    local_4i = local_Cb->f02 * 768 / 15 + 0x800;
    func_00516BD4((P_009E5084 *)((int)local_Cb + 4), local_4i, -1000);
    D_00890858 = func_00688905(3, D_00B4BDC0);
    D_00B4BD58 = func_005D1B14((S_005D1B14_8 *)&D_00890858, D_00BD27D8 + 112, 12, D_00B4BD58);
    if (!D_00DB2454) {
        local_Cb->f02++;
    }
}

/* @draft 0x00517869 ff7 func_00517869 */
void func_00517869(void)
{
    S_005D2B8F_C *local_20k;
    S_00663133_8 *local_1Cl;
    S_00663133_8 *local_18g;
    int local_14e;
    P_00B3F1F0 *local_10c;
    S_00517869_mC *local_Ch;
    P_00A21A58 *local_8g;
    int local_4i;

    local_Ch = (S_00517869_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18g = (S_00663133_8 *)func_00660AC0(0);
    local_1Cl = (S_00663133_8 *)((int)local_18g + 30);
    local_20k = (S_005D2B8F_C *)((int)local_1Cl + 30);
    local_8g = (P_00A21A58 *)((int)local_20k + 30);
    local_10c = (P_00B3F1F0 *)((int)local_8g + 16);
    local_4i = local_Ch->f02;
    if (local_4i < 50) {
        D_00890882 = 0;
        D_00890872 = D_00890882;
    } else {
        local_4i -= 50;
        if (local_4i < 15) {
            D_00890882 = (local_4i << 12) / 15;
            D_00890872 = D_00890882;
        } else {
            local_Ch->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)D_00890898, local_20k);
    local_20k->f12 = 0;
    local_20k->f16 = 0;
    local_20k->f1A = 0;
    func_00661945((S_005D2B8F_C *)D_00B44448, (char *)local_20k, (S_00660E0B_8 *)local_20k);
    local_10c->f00 = 0;
    local_10c->f02 = 0x800;
    local_10c->f04 = local_Ch->f02 * 32;
    func_0066239E(local_10c, local_18g);
    local_18g->f12 = local_Ch->f04;
    local_18g->f16 = local_Ch->f06;
    local_18g->f1A = local_Ch->f08;
    func_00662E50((S_005D2B8F_C *)local_18g, (P_00A97BB4 *)D_00890888);
    func_00661945(local_20k, (char *)local_18g, (S_00660E0B_8 *)local_1Cl);
    func_00663133(local_1Cl);
    func_006631C7((S_00660E0B_8 *)local_1Cl);
    func_0066189E((P_009E5084 *)D_008908A0, local_8g);
    func_00662E1F(0, 0, 0);
    D_00890868 = func_00688905(4, D_00B4BDC0);
    D_00B4BD58 = func_005D1B14((S_005D1B14_8 *)&D_00890868, D_00BD27D8 + 0xb18, 0, D_00B4BD58);
    for (local_14e = 1; local_14e < 4; local_14e++) {
        local_1Cl->f12 += local_8g->f00;
        local_1Cl->f16 += local_8g->f04;
        local_1Cl->f1A += local_8g->f08;
        func_006631C7((S_00660E0B_8 *)local_1Cl);
        D_00B4BD58 = func_005D1B14((S_005D1B14_8 *)&D_00890868, D_00BD27D8 + 0xb18, 0, D_00B4BD58);
    }
    local_10c->f04 = local_Ch->f02 * 32;
    func_0066239E(local_10c, local_18g);
    local_18g->f12 = local_Ch->f0C;
    local_18g->f16 = local_Ch->f0E;
    local_18g->f1A = local_Ch->f10;
    func_00662E50((S_005D2B8F_C *)local_18g, (P_00A97BB4 *)D_00890888);
    func_00661945(local_20k, (char *)local_18g, (S_00660E0B_8 *)local_18g);
    func_00663133(local_18g);
    func_006631C7((S_00660E0B_8 *)local_18g);
    D_00890878 = func_00688905(5, D_00B4BDC0);
    D_00B4BD58 = func_005D1B14((S_005D1B14_8 *)&D_00890878, D_00BD27D8 + 0xb18, 0, D_00B4BD58);
    if (!D_00DB2454) {
        local_Ch->f02++;
    }
    local_Ch->f08 += 1000;
    if (local_Ch->f08 >= 0x3a98) {
        local_Ch->f08 -= 0x2400;
    }
}

/* @draft 0x00517BEA ff7 func_00517BEA */
void func_00517BEA(void)
{
    S_00517BEA_mC *local_Cb;
    int local_8;
    S_00517BEA_m4 *local_4i;

    local_4i = (S_00517BEA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_8 = (u8)(local_4i->f02 * 256) + 256;
        while (local_8 >= 256) {
            local_Cb = (S_00517BEA_mC *)(func_005BEBC0((int)func_00517D2B) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            local_Cb->f0C = 0;
            local_Cb->f0E = 0;
            D_00B4BE14 = D_00B4BE14 + (rand() & 0x7ff) + 0x400 & 0xfff;
            local_Cb->f10 = D_00B4BE14;
            local_Cb->f14 = rand() % 200 + 100;
            local_Cb->f16 = rand() % 48 + 16;
            if (rand() & 1) {
                local_Cb->f16 = -local_Cb->f16;
            }
            local_8 -= 256;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 54) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00517D2B ff7 func_00517D2B */
void func_00517D2B(void)
{
    int *local_2C;
    S_00663133_8 *local_28h;
    int *local_24f;
    int *local_20g;
    int local_1Ch;
    S_00517D2B_m18 *local_18b;
    int *local_14p;
    S_00517D2B_m10 *local_10a;
    int local_Cj;
    S_00662B3D_C *local_8h;
    int *local_4i;

    local_10a = (S_00517D2B_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28h = (S_00663133_8 *)func_00660AC0(0);
    local_2C = (int *)((int)local_28h + 30);
    local_4i = (int *)((int)local_2C + 4);
    local_14p = (int *)((int)local_4i + 4);
    local_8h = (S_00662B3D_C *)((int)local_14p + 4);
    local_20g = (int *)((int)local_8h + 4);
    local_24f = (int *)((int)local_20g + 4);
    local_Cj = local_10a->f02;
    if (local_Cj < 5) {
        local_1Ch = local_10a->f14 * local_Cj / 5;
    } else {
        local_Cj -= 5;
        if (local_Cj < 1) {
            local_1Ch = local_10a->f14;
        } else {
            local_Cj--;
            if (local_Cj < 5) {
                local_1Ch = local_10a->f14 + (0 - local_10a->f14) * local_Cj / 5;
            } else {
                local_10a->f00 = 0xffff;
                return;
            }
        }
    }
    D_008908A8 = -local_1Ch;
    D_008908B0 = local_1Ch;
    func_00663133((S_00663133_8 *)D_00B44448);
    func_006631C7((S_00660E0B_8 *)D_00B44448);
    *local_2C = func_00662B3D((P_009E5084 *)((int)local_10a + 4), local_8h, local_4i, local_14p);
    func_006615B1(local_20g, local_24f);
    func_00662598((P_009E5084 *)((int)local_10a + 12), (S_005D2B8F_C *)local_28h);
    local_28h->f12 = (local_8h->f00 - *local_20g) * 8;
    local_28h->f16 = (local_8h->f02 - *local_24f) * 8;
    local_28h->f1A = func_006615D2() * 8;
    func_00663133(local_28h);
    func_006631C7((S_00660E0B_8 *)local_28h);
    func_00666D40();
    local_18b = (S_00517D2B_m18 *)func_00666D07();
    func_00667651((P_00A9D7E0 *)&D_008908A8, (P_00A488B4 *)&D_008908B0, (P_00A488B4 *)D_008908B8, (int)local_4i, local_14p);
    if (!(*local_14p & 0x60000)) {
        local_18b->f00 = 0x6000000;
        local_18b->f0C = 0x32001010;
        local_18b->f04 = 0x32001010;
        local_18b->f14 = 0x32ffffff;
        func_00669EEE((S_00669EEE_m64 *)local_18b);
    }
    if (!D_00DB2454) {
        local_10a->f02++;
        local_10a->f10 += local_10a->f16;
    }
}

/* @draft 0x00517F76 ff7 func_00517F76 */
void func_00517F76(void)
{
    int local_18;
    S_00517F76_m14 *local_14g;
    int local_10e;
    S_00517F76_mC *local_Cg;
    int unused_8n;
    int local_4i;

    local_Cg = (S_00517F76_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_10e = (local_Cg->f02 * 512 & 0xff) + 512;
    while (local_10e >= 256) {
        local_14g = (S_00517F76_m14 *)(func_005BEBC0((int)func_005180B7) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = rand() & 0xfff;
        local_14g->f04 = func_00661FF8(local_4i) * 0x708 >> 12;
        local_14g->f06 = func_00661FBD(local_4i) * 0x708 >> 12;
        local_14g->f08 = 0;
        local_14g->f10 = rand() % 200 + 300;
        if (0) {
            local_18 = 0x3000;
        } else {
            local_18 = rand() % 0x2000 + 0x1000;
        }
        local_14g->f14 = local_18;
        local_10e -= 256;
    }
    local_Cg->f02++;
    if (local_Cg->f02 >= 35) {
        local_Cg->f00 = 0xffff;
    }
}

/* @draft 0x005180B7 ff7 func_005180B7 */
void func_005180B7(void)
{
    S_005180B7_m4 *local_4i;

    local_4i = (S_005180B7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B4BD54 & 1)) {
        D_00B4BD54 |= 1;
        D_00B4B4AC = (P_00B4B4AC *)func_00660AC0(0);
    }
    D_008908C0 = func_00688985(8, D_00B4BDC0);
    D_008908C4 = func_00688945(8, D_00B4BDC0);
    func_00662598((P_009E5084 *)D_008908D0, (S_005D2B8F_C *)((int)D_00B4B4AC + 24));
    D_00B4B4AC->f2A = 0;
    D_00B4B4AC->f2E = -0xbb8;
    D_00B4B4AC->f32 = 0;
    func_00663133((S_00663133_8 *)((int)D_00B4B4AC + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00B4B4AC + 24));
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)((int)D_00B4B4AC + 8), (int *)((int)D_00B4B4AC + 56));
    D_00B4B4AC->f00 = D_00B4B4AC->f08;
    D_00B4B4AC->f02 = D_00B4B4AC->f0C;
    D_00B4B4AC->f04 = D_00B4B4AC->f10;
    func_00516BD4((P_009E5084 *)D_00B4B4AC, local_4i->f14, 0);
    D_00B4BD58 = func_005D1F6B((S_005D1F6B_8 *)&D_008908C0, D_00BD27D8 + 112, 12, D_00B4BD58);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f08 += local_4i->f10;
    }
}

/* @draft 0x00518267 ff7 func_00518267 */
void func_00518267(S_00518267_8 *arg0, S_00518267_C *arg1)
{
    int local_80j[16];
    int local_40i;
    int local_3Ci;
    int local_38c;
    int local_34e;
    int local_30c[8];
    S_00428FFC_mC *local_10a;
    S_004A9F41_m10 *local_Ci;
    S_00663133_8 *local_8h;
    int unused_4m;

    if (!D_00B4BDEA) {
        D_008908F2 = -arg0->f00 - D_00B4BDDA;
        D_008908F6 = -arg0->f04 - D_00B4BDE2;
        D_008908FA = arg0->f02;
        local_8h = (S_00663133_8 *)D_008908E0;
    } else {
        D_00890912 = arg0->f00 - D_00B4BDDA;
        D_00890916 = arg0->f04 - D_00B4BDE2;
        D_0089091A = arg0->f02;
        local_8h = (S_00663133_8 *)D_00890900;
    }
    func_00663133(local_8h);
    func_006631C7((S_00660E0B_8 *)local_8h);
    if (D_0099F688 && *(int *)D_0099F688) {
        local_10a = (S_00428FFC_mC *)*(int *)D_0099F688;
        local_Ci = func_0042989E();
        if (local_Ci) {
            local_Ci->f00 = 1;
            local_Ci->f04 = func_005E37AE(1, local_10a);
            func_006612A9(local_8h, (S_006612A9_C *)((int)local_Ci + 136));
            if (0) {
                local_34e = 4;
                local_Ci->f00 = 2;
                local_Ci->f08 = D_00BD2828[local_34e].fBA0;
                local_Ci->f0C = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)D_00BD2828[local_34e].fBA8 + 12) + D_00BD2828[local_34e].fBA4 * 4);
                local_Ci->f10 = (S_0042F358_m94 *)*(int *)((char *)D_00BD2828[local_34e].fBA8 + 4);
                func_00429328(local_34e, D_00BD2828[local_34e].f2B, (S_00663133_8 *)(int)local_30c);
                local_40i = 0;
                local_3Ci = 0x441c4000;
                local_38c = 0x44ea6000;
                func_0067B421((S_0067B3D1_8 *)(int)&local_40i, (S_005EF440_m4 *)(int)local_80j);
                *(Block64 *)((char *)local_Ci + 136) = *(Block64 *)local_80j;
            }
            local_Ci->fC8 = 0;
            local_Ci->fCC = 12;
            local_Ci->fD0 = 1;
            local_Ci->fD0 = 4;
            local_Ci->fDC = arg1->f00;
            local_Ci->fE0 = arg1->f02;
            local_Ci->fE4 = arg1->f04;
            local_Ci->fE8 = arg1->f06;
            local_Ci->f10C = 1;
            local_Ci->f110 = 1;
            D_008908D8 = local_Ci->f114;
        }
    }
}

/* @draft 0x005184E1 ff7 func_005184E1 */
void func_005184E1(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_005184E1_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    for (local_Ch = 0; local_Ch < 32; local_Ch++) {
        local_4i = local_Ch * 3;
        local_8g = local_4i + 3 < 96 ? local_4i + 3 : 95;
        for (local_14e = 0; local_14e < 16; local_14e++) {
            local_10c = (S_005184E1_m10 *)((int)D_00B44480 + local_Ch * 896 + local_14e * 56);
            local_10c->f00 = (int)&D_00B433C8[0].f00 + local_Ch * 128 + local_14e * 8;
            local_10c->f04 = (int)&D_00B433C8[0].f00 + local_Ch * 128 + (local_14e + 1) % 16 * 8;
            local_10c->f08 = (int)&D_00B433C8[0].f00 + (local_Ch + 1) * 128 + local_14e * 8;
            local_10c->f0C = (int)&D_00B433C8[0].f00 + (local_Ch + 1) * 128 + (local_14e + 1) % 16 * 8;
            local_18g = (local_14e << 12) / 16;
            local_20k = (local_14e + 1 << 12) / 16;
            for (local_1Cl = 0; local_1Cl < 1; local_1Cl++) {
                *(int *)((char *)local_10c + local_1Cl * 40 + 16) = 0x9000000;
                *(int *)((char *)local_10c + local_1Cl * 40 + 20) = 0x2c808080;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 28) = (local_4i * func_00661FF8(local_18g) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 29) = (local_4i * func_00661FBD(local_18g) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 36) = (local_4i * func_00661FF8(local_20k) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 37) = (local_4i * func_00661FBD(local_20k) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 44) = (local_8g * func_00661FF8(local_18g) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 45) = (local_8g * func_00661FBD(local_18g) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 52) = (local_8g * func_00661FF8(local_20k) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 40 + 53) = (local_8g * func_00661FBD(local_20k) >> 12) + 96;
                *(s16 *)((char *)local_10c + local_1Cl * 40 + 38) = 332;
            }
        }
    }
    for (local_Ch = 0; local_Ch < 33; local_Ch++) {
        local_4i = local_Ch < 32 ? local_Ch * 3 * 24 : 0x8e8;
        for (local_14e = 0; local_14e < 16; local_14e++) {
            local_18g = (local_14e << 12) / 16;
            *(s16 *)((char *)D_00B433C8 + local_Ch * 128 + local_14e * 8) = local_4i * func_00661FF8(local_18g) >> 12;
            *(s16 *)((char *)D_00B433C8 + local_Ch * 128 + local_14e * 8 + 2) = 0;
            *(s16 *)((char *)D_00B433C8 + local_Ch * 128 + local_14e * 8 + 4) = -local_4i * func_00661FBD(local_18g) >> 12;
        }
    }
}

/* @draft 0x00518863 ff7 func_00518863 */
void func_00518863(void)
{
    P_00824EA0 *local_20k;
    int local_1Cl;
    S_00518863_m18 *local_18g;
    int local_14e;
    int local_10c;
    S_00518863_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_00518863_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = local_Ch->f02;
    if (local_8g < 20) {
    } else {
        local_8g -= 20;
        if (local_8g < 24) {
            func_005189E4(local_8g * 2, 20, -(local_8g * -150 / 24 + 150));
        } else {
            if (local_8g == 24) {
                local_Ch->f02++;
                return;
            }
            local_Ch->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)D_00B44448);
    func_006631C7((S_00660E0B_8 *)D_00B44448);
    D_00B4BE18 = 0;
    func_00666D40();
    func_00666D6A(11, 4, func_00429924(D_008908D8));
    for (local_14e = 0; local_14e < 32; local_14e++) {
        for (local_1Cl = 0; local_1Cl < 16; local_1Cl++) {
            local_18g = (S_00518863_m18 *)((int)D_00B44480 + local_14e * 896 + local_1Cl * 56);
            local_20k = func_0066767F(local_18g->f00, local_18g->f04, local_18g->f08, local_18g->f0C, (int)&local_4i, (int *)(int)&local_10c);
            func_00669EEE((S_00669EEE_m64 *)((int)local_18g + 16));
        }
    }
    if (!D_00DB2454) {
        local_Ch->f02++;
    }
}

/* @draft 0x005189E4 ff7 func_005189E4 */
void func_005189E4(int arg0, int arg1, int arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    for (local_8 = 0; local_8 < 33; local_8++) {
        if (local_8 <= arg0 && (arg0 - local_8 < arg1 && !((arg0 - local_8) % 8))) {
            local_4i = arg2;
        } else {
            local_4i = 0;
        }
        for (local_Cb = 0; local_Cb < 16; local_Cb++) {
            *(s16 *)((char *)D_00B433C8 + local_8 * 128 + local_Cb * 8 + 2) = local_4i;
        }
    }
}

/* @draft 0x00518A6F ff7 func_00518A6F */
void func_00518A6F(void)
{
    S_00518A6F_m8 *local_8a;
    int local_4i;

    local_8a = (S_00518A6F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B4BDB8 & 1)) {
        D_00B4BDB8 |= 1;
        D_00B4B4B0 = (P_00B4B4B0 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        local_4i = local_8a->f02;
        if (local_4i < 45) {
            D_00890682 = local_4i * -0x5dc / 45 - 1000;
        } else {
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
        func_00663133((S_00663133_8 *)D_00B4BDC8);
        func_006631C7((S_00660E0B_8 *)D_00B4BDC8);
        func_0066298C((P_009E5084 *)&D_00890680, (P_00A21A58 *)D_00B4B4B0, (int *)((int)D_00B4B4B0 + 16));
        D_00BD7A52 = D_00B4B4B0->f00;
        D_00BD7A54 = D_00B4B4B0->f04;
        D_00BD7A56 = D_00B4B4B0->f08;
    }
}

/* @draft 0x00518B77 ff7 func_00518B77 */
void func_00518B77(void)
{
    int unused_Cj;
    S_00518B77_m8 *local_8;
    int local_4i;

    local_8 = (S_00518B77_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00B4BD7C & 1)) {
        D_00B4BD7C |= 1;
        D_00B4BDBC = (P_00B4BDBC *)func_00660AC0(0);
    }
    local_4i = local_8->f02;
    if (local_4i < 50) {
        D_0089092A = 0;
    } else {
        local_4i -= 50;
        if (local_4i < 10) {
            D_0089092A = (local_4i << 12) / 10;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    D_00B4BE28 = (local_8->f02 << 12) / 60 + 0x800;
    D_00B4BE20 = D_00B4BE28;
    func_00663133((S_00663133_8 *)D_00B44448);
    func_006631C7((S_00660E0B_8 *)D_00B44448);
    D_00B4BDBC->f00 = D_00890680;
    D_00B4BDBC->f02 = D_00890682 - 300;
    D_00B4BDBC->f04 = D_00890684;
    func_0066298C((P_009E5084 *)D_00B4BDBC, (P_00A21A58 *)((int)D_00B4BDBC + 8), (int *)((int)D_00B4BDBC + 40));
    func_00663370((P_00A21A58 *)((int)D_00B4BDBC + 8), (P_00A21A58 *)((int)D_00B4BDBC + 24));
    D_00B4BE32 = D_00B4BDBC->f08 + (D_00B4BDBC->f18 * 1000 >> 12);
    D_00B4BE36 = D_00B4BDBC->f0C + (D_00B4BDBC->f1C * 1000 >> 12);
    D_00B4BE3A = D_00B4BDBC->f10 + (D_00B4BDBC->f20 * 1000 >> 12);
    func_00663133((S_00663133_8 *)&D_00B4BE20);
    func_006631C7((S_00660E0B_8 *)&D_00B4BE20);
    D_00890920 = func_00688905(2, D_00B4BDC0);
    D_00B4BD58 = func_005D1B14((S_005D1B14_8 *)&D_00890920, D_00BD27D8 + 112, 12, D_00B4BD58);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00518D9D ff7 func_00518D9D */
void func_00518D9D(void)
{
    int local_14i;
    int local_10d;
    S_00518D9D_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = (S_00518D9D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890930 = func_00688985(6, D_00B4BDC0);
    D_00890934 = func_00688945(6, D_00B4BDC0);
    local_8f = local_Cf->f02;
    if (local_8f < 5) {
        local_14i = (local_8f << 12) / 5;
        local_4i = local_14i;
        D_00890938 = 0x2e808080;
    } else {
        local_8f -= 5;
        if (local_8f < 20) {
            local_4i = 0x1000;
            D_00890938 = 0x2e808080;
        } else {
            local_8f -= 20;
            if (local_8f < 5) {
                local_14i = (local_8f << 12) / 5;
                local_4i = 0x1000;
                D_0089093A = (local_14i * -128 >> 12) + 128;
                D_00890939 = D_0089093A;
                *(u8 *)&D_00890938 = D_00890939;
            } else {
                local_Cf->f00 = 0xffff;
                return;
            }
        }
    }
    for (local_10d = 0; local_10d < 100; local_10d++) {
        func_00516BD4((P_009E5084 *)((int)D_00890688 + local_10d * 20), D_00890688[local_10d].f10 * local_4i >> 12, 0);
        D_00B4BD58 = func_005D1F6B((S_005D1F6B_8 *)&D_00890930, D_00BD27D8 + 112, 12, D_00B4BD58);
        if (!D_00DB2454) {
            D_00890688[local_10d].f00 += D_00890688[local_10d].f08;
            D_00890688[local_10d].f02 += D_00890688[local_10d].f0A;
            D_00890688[local_10d].f04 += D_00890688[local_10d].f0C;
            D_00890688[local_10d].f08 = D_00890688[local_10d].f08 * 0xf00 >> 12;
            D_00890688[local_10d].f0A = D_00890688[local_10d].f0A * 0xf00 >> 12;
            D_00890688[local_10d].f0C = D_00890688[local_10d].f0C * 0xf00 >> 12;
        }
    }
    if (!D_00DB2454) {
        local_Cf->f02++;
    }
}
