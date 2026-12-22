#include "game.h"

/* @draft 0x00473950 ff7 func_00473950 */
void func_00473950(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A4A110) {
        local_E4o = 7;
        local_4i = (S_00428FFC_mC *)D_007E94A0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/EVA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A4A110, local_18e);
    }
}

/* @draft 0x004739E0 ff7 func_004739E0 */
int func_004739E0(int arg0, int arg1)
{
    P_00824EA0 *local_4i;

    func_00473950();
    D_00A4A102 = 0;
    D_00A4A0FE = D_00A4A102;
    D_00A4A0FA = D_00A4A0FE;
    D_00A483D4 = 0;
    D_00A483D2 = D_00A483D4;
    D_00A483D0 = D_00A483D2;
    D_00A4888C = 0;
    D_00A48920 = 0;
    D_00A4890C = func_00666D07();
    D_00A48910 = 0;
    local_4i = func_00688905(0, D_00A4A110);
    if (local_4i) {
        func_006735AA((int)func_00473A98, local_4i->f04);
    }
    func_00473AF4(arg0, arg1);
    return 0;
}

/* @draft 0x00473A98 ff7 func_00473A98 */
void func_00473A98(int arg0, int arg1, S_00473A98_10 *arg2)
{
    S_00473A98_m8 *local_8a;
    int local_4i;

    local_4i = D_007E9530[D_00A48910];
    local_8a = (S_00473A98_m8 *)(local_4i + arg0 * 8);
    arg2->f00 = (float)local_8a->f00;
    arg2->f04 = (float)local_8a->f02;
    arg2->f08 = (float)local_8a->f04;
}

/* @draft 0x00473AF4 ff7 func_00473AF4 */
void func_00473AF4(int arg0, int arg1)
{
    int local_8i[2];

    func_005BEBC0((int)func_004765E2);
    func_005BFE39(D_00A48914 = arg0, (S_005BFE39_C *)(int)local_8i);
    D_00A483D2 = D_00BD2828[arg1].f160 + 0x800;
    func_00662598((P_009E5084 *)&D_00A483D0, (S_005D2B8F_C *)D_00A4A0E8);
    D_00A4A0FA = D_00BD2828[arg1].f166;
    D_00A4A102 = D_00BD2828[arg1].f16A;
    func_00474BAE();
    func_005BEBC0((int)func_00474BE1);
    if (rand() & 0x100) {
        func_00473BF2((int)D_007E9558, (int)D_00A4A0E8, arg1);
    } else {
        func_00473BF2((int)D_007E9608, (int)D_00A4A0E8, arg1);
    }
    func_005BEBC0((int)func_00474C8C);
    D_00BEC99C = 1;
    D_00BEE214 |= 8;
}

/* @draft 0x00473BF2 ff7 func_00473BF2 */
void func_00473BF2(int arg0, int arg1, int arg2)
{
    S_00473BF2_m4 *local_4i;

    local_4i = (S_00473BF2_m4 *)(func_005BEBC0((int)func_00473C32) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x00473C32 ff7 func_00473C32 */
void func_00473C32(void)
{
    s16 local_124n;
    int unused_120l[64];
    S_00473C32_m20 *local_20f;
    int local_1Cg;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_00473C32_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_00473C32_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_00473C32_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00A4A0BA = 0;
            D_00A488E2 = 0;
            D_00A4A0C4 = 0xffff;
            D_00A488EC = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00A4A0BA || !D_00A488E2) {
            local_124n = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_124n & 0x40) {
                D_00A48924 = (P_00A48924 *)&D_00A4A0B8;
                D_00A48928 = (P_00A48928 *)&D_00A488E0;
            } else {
                D_00A48924 = (P_00A48924 *)&D_00A488E0;
                D_00A48928 = (P_00A48928 *)&D_00A4A0B8;
            }
            D_00A48924->f00 = local_124n & ~0xc0;
            switch ((u32)D_00A48924->f00) {
            case 0:
                D_00A48924->f02 = func_00474B74((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00A48924->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A48924->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A48924->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00A48924->f02 = func_00474B74((int *)((int)local_Ci + 12));
                D_00A48924->f20 = (*local_Ci->f0C - D_00A48924->f10) / D_00A48924->f02;
                local_Ci->f0C++;
                D_00A48924->f22 = (*local_Ci->f0C - D_00A48924->f12) / D_00A48924->f02;
                local_Ci->f0C++;
                D_00A48924->f24 = (*local_Ci->f0C - D_00A48924->f14) / D_00A48924->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00A48928->f10 - D_00A48924->f10;
                local_18e->f02 = D_00A48928->f12 - D_00A48924->f12;
                local_18e->f04 = D_00A48928->f14 - D_00A48924->f14;
                D_00A48924->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00A48924 + 24) = *(Block8 *)((char *)D_00A48924 + 16);
                D_00A48924->f02 = func_00474B74((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A48924->f20 = (local_18e->f00 - D_00A48924->f10) / D_00A48924->f02;
                D_00A48924->f22 = (local_18e->f02 - D_00A48924->f12) / D_00A48924->f02;
                D_00A48924->f24 = (local_18e->f04 - D_00A48924->f14) / D_00A48924->f02;
                switch (D_00A48928->f00) {
                case 2:
                    local_20f->f00 = D_00A48928->f10 + D_00A48928->f20 * D_00A48928->f02;
                    local_20f->f02 = D_00A48928->f12 + D_00A48928->f22 * D_00A48928->f02;
                    local_20f->f04 = D_00A48928->f14 + D_00A48928->f24 * D_00A48928->f02;
                    break;
                default:
                    local_20f->f00 = D_00A48928->f10;
                    local_20f->f02 = D_00A48928->f12;
                    local_20f->f04 = D_00A48928->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00A48924->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00A48924->f04) / D_00A48924->f02;
                break;
            case 4:
                D_00A48924->f02 = func_00474B74((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00A48924->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00A48924->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00A48924->f14;
                local_Ci->f0C++;
                D_00A48924->f18 = (local_18e->f00 - D_00A48924->f20 * D_00A48924->f02) * 2 / (D_00A48924->f02 * D_00A48924->f02);
                D_00A48924->f1A = (local_18e->f02 - D_00A48924->f22 * D_00A48924->f02) * 2 / (D_00A48924->f02 * D_00A48924->f02);
                D_00A48924->f1C = (local_18e->f04 - D_00A48924->f24 * D_00A48924->f02) * 2 / (D_00A48924->f02 * D_00A48924->f02);
                break;
            case 5:
                D_00A48924->f02 = func_00474B74((int *)((int)local_Ci + 12));
                D_00A48924->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A48924->f04 = 0;
                D_00A48924->f08 = 0x1000 / D_00A48924->f02;
                D_00A48924->f18 = D_00A48924->f10;
                D_00A48924->f1A = D_00A48924->f12;
                D_00A48924->f1C = D_00A48924->f14;
                D_00A48924->f20 = *local_Ci->f0C - D_00A48924->f10;
                local_Ci->f0C++;
                D_00A48924->f22 = *local_Ci->f0C - D_00A48924->f12;
                local_Ci->f0C++;
                D_00A48924->f24 = *local_Ci->f0C - D_00A48924->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00A48924->f0C = *local_Ci->f0C++)) {
                    D_00A48924->f0C = local_Ci->f14;
                }
                D_00A48924->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00A48924->f0C = 0xffff;
                break;
            case 8:
                D_00A48924->f02 = func_00474B74((int *)((int)local_Ci + 12));
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00A48924 = (P_00A48924 *)&D_00A4A0B8;
        D_00A48928 = (P_00A48928 *)&D_00A488E0;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00A48924->f00) {
            case 0:
                break;
            case 4:
                D_00A48924->f20 += D_00A48924->f18;
                D_00A48924->f22 += D_00A48924->f1A;
                D_00A48924->f24 += D_00A48924->f1C;
            case 2:
                D_00A48924->f10 += D_00A48924->f20;
                D_00A48924->f12 += D_00A48924->f22;
                D_00A48924->f14 += D_00A48924->f24;
                break;
            case 3:
                D_00A48924->f18 += D_00A48924->f20;
                D_00A48924->f1A += D_00A48924->f22;
                D_00A48924->f1C += D_00A48924->f24;
                D_00A48924->f04 += D_00A48924->f08;
                local_8h->f00 = D_00A48928->f10 - D_00A48924->f18;
                local_8h->f04 = D_00A48928->f12 - D_00A48924->f1A;
                local_8h->f08 = D_00A48928->f14 - D_00A48924->f1C;
                func_00663433(local_8h, local_18e);
                D_00A48924->f10 = D_00A48928->f10 - (local_18e->f00 * D_00A48924->f04 >> 12);
                D_00A48924->f12 = D_00A48928->f12 - (local_18e->f02 * D_00A48924->f04 >> 12);
                D_00A48924->f14 = D_00A48928->f14 - (local_18e->f04 * D_00A48924->f04 >> 12);
                break;
            case 5:
                D_00A48924->f04 += D_00A48924->f08;
                local_4i = D_00A48924->f04;
                for (local_1Cg = 0; local_1Cg < D_00A48924->f28; local_1Cg++) {
                    local_4i = func_00661FF8(local_4i / 4);
                }
                D_00A48924->f10 = D_00A48924->f18 + (D_00A48924->f20 * local_4i >> 12);
                D_00A48924->f12 = D_00A48924->f1A + (D_00A48924->f22 * local_4i >> 12);
                D_00A48924->f14 = D_00A48924->f1C + (D_00A48924->f24 * local_4i >> 12);
            }
            D_00A48924->f02--;
            D_00A48924 = (P_00A48924 *)&D_00A488E0;
            D_00A48928 = (P_00A48928 *)&D_00A4A0B8;
        }
    }
    if (local_Ci->f10) {
        if (D_00A4A0B8 != 8) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00A4A0C4 == -1) {
                func_0066298C((P_009E5084 *)&D_00A4A0C8, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00A4A0C8, local_8h);
                if (D_00A4A0C6 != -1) {
                    func_005D2D70(D_00A4A0C4, D_00A4A0C6, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00A4A0C4].f166;
                    local_18e->f02 = D_00BD2828[D_00A4A0C4].f168;
                    local_18e->f04 = D_00BD2828[D_00A4A0C4].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00A488E0 != 8) {
            if (D_00A488EC == -1) {
                func_0066298C((P_009E5084 *)&D_00A488F0, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00A488F0, local_8h);
                if (D_00A488EE != -1) {
                    func_005D2D70(D_00A488EC, D_00A488EE, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00A488EC].f166;
                    local_18e->f02 = D_00BD2828[D_00A488EC].f168;
                    local_18e->f04 = D_00BD2828[D_00A488EC].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00A4A0B8 != 8) {
            *(int *)&D_00BE3808 = D_00A4A0C8;
            *(int *)&D_00BE380C = D_00A4A0CC;
        }
        if (D_00A488E0 != 8) {
            *(int *)&D_00BEC850 = D_00A488F0;
            *(int *)&D_00BEC854 = D_00A488F4;
        }
    }
}

/* @draft 0x00474B74 ff7 func_00474B74 */
s16 func_00474B74(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00A488BE[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00474BAE ff7 func_00474BAE */
void func_00474BAE(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 300; local_4i++) {
        D_00A483D8[local_4i] = 0;
    }
}

/* @draft 0x00474BE1 ff7 func_00474BE1 */
void func_00474BE1(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 300; local_Cb++) {
        if (D_00A483D8[local_Cb]) {
            ((int (*)(int))D_00A483D8[local_Cb])(local_Cb * 20 + (int)&D_00A48940[0].f00);
            if (D_00A48940[local_Cb].f00 == -1) {
                D_00A483D8[local_Cb] = 0;
            } else {
                local_4i++;
            }
        }
    }
    if (!local_4i && D_00BF756C <= 1) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x00474C8C ff7 func_00474C8C */
void func_00474C8C(void)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    S_00474C8C_m18 *local_18e;
    int local_14b;
    S_00474C8C_m10 *local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_10 = (S_00474C8C_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00A4A0E8, (S_00660E0B_8 *)D_00A48890);
    if (D_00DB2454) {
        return;
    }
    local_Ci = local_10->f02;
    if (local_Ci < 14) {
        if (!local_Ci) {
            D_00BF7578 = 0;
            D_00BF7579 = 0;
            D_00BF757A = 0;
            func_005BFBD5(0x800, 10);
        }
        if (!local_Ci) {
            local_18e = (S_00474C8C_m18 *)(func_005BEBC0((int)func_004750FA) * 32 + (int)&D_00BECDC8[0].f00);
        }
        if (!local_Ci) {
            func_005BFF63(32, 64, 578);
        }
    } else {
        local_Ci -= 14;
        if (local_Ci < 8) {
        } else {
            local_Ci -= 8;
            if (local_Ci < 8) {
            } else {
                local_Ci -= 8;
                if (local_Ci < 10) {
                } else {
                    local_Ci -= 10;
                    if (local_Ci < 25) {
                        if (!local_Ci) {
                            local_18e = (S_00474C8C_m18 *)(func_005BEBC0((int)func_004755F7) * 32 + (int)&D_00BECDC8[0].f00);
                            func_005BFBD5(0, 25);
                        }
                    } else {
                        local_Ci -= 25;
                        if (local_Ci < 10) {
                            if (!local_Ci) {
                                local_18e = (S_00474C8C_m18 *)(func_005BEBC0((int)func_004756E7) * 32 + (int)&D_00BECDC8[0].f00);
                            }
                        } else {
                            local_Ci -= 10;
                            if (local_Ci < 5) {
                            } else {
                                local_Ci -= 5;
                                if (local_Ci < 5) {
                                } else {
                                    local_Ci -= 5;
                                    if (local_Ci < 20) {
                                    } else {
                                        local_Ci -= 20;
                                        if (local_Ci < 10) {
                                            if (!local_Ci) {
                                                local_18e = (S_00474C8C_m18 *)(func_005BEBC0((int)func_004757FD) * 32 + (int)&D_00BECDC8[0].f00);
                                                for (local_14b = 0; local_14b < 3; local_14b++) {
                                                    local_18e = (S_00474C8C_m18 *)(func_005BEBC0((int)func_004758F9) * 32 + (int)&D_00BECDC8[0].f00);
                                                    local_18e->f00 = rand() % 10;
                                                    local_4i = (local_14b << 12) / 3 + rand() % 341;
                                                    if (0) {
                                                        local_1Cj = 500;
                                                    } else {
                                                        local_1Cj = rand() % 100 + 400;
                                                    }
                                                    local_8h = local_1Cj;
                                                    local_18e->f04 = local_8h;
                                                    if (0) {
                                                        local_20i = -0x2134;
                                                    } else {
                                                        local_20i = rand() % 0x5dc - 0x2710;
                                                    }
                                                    local_18e->f06 = local_20i;
                                                    local_18e->f08 = rand() % 40 - 20;
                                                    local_18e->f0C = 512;
                                                    local_18e->f0E = local_4i;
                                                    local_18e->f10 = 0;
                                                    local_18e->f18 = rand() % 64 - 32;
                                                }
                                                local_18e = (S_00474C8C_m18 *)(func_005BEBC0((int)func_00475B27) * 32 + (int)&D_00BECDC8[0].f00);
                                                for (local_14b = 0; local_14b < 5; local_14b++) {
                                                    local_18e = (S_00474C8C_m18 *)(func_005BEBC0((int)func_00475E0C) * 32 + (int)&D_00BECDC8[0].f00);
                                                    local_18e->f04 = 0;
                                                    local_18e->f06 = 0xfda8;
                                                    local_18e->f08 = 0x1000;
                                                    local_18e->f0C = local_14b * 1000 / 5;
                                                    local_18e->f0E = local_14b * 0x4b0 / 5;
                                                    local_18e->f10 = 0 * local_4i / 5;
                                                    if (0) {
                                                        local_24k = 0x400;
                                                    } else {
                                                        local_24k = rand() % 768 + 256;
                                                    }
                                                    local_18e->f14 = *(u16 *)&local_24k;
                                                }
                                            }
                                        } else {
                                            local_Ci -= 10;
                                            if (local_Ci < 20) {
                                            } else {
                                                local_Ci -= 20;
                                                if (local_Ci < 30) {
                                                    if (!local_Ci) {
                                                        local_18e = (S_00474C8C_m18 *)(func_005BEBC0((int)func_00475FCF) * 32 + (int)&D_00BECDC8[0].f00);
                                                        func_005BFCAE(D_00A48914, 0, 0, (int)func_004762E4);
                                                    }
                                                } else {
                                                    D_00BEE214 = 0;
                                                    local_10->f00 = 0xffff;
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
    local_10->f02++;
}

/* @draft 0x004750FA ff7 func_004750FA */
void func_004750FA(void)
{
    int local_28k;
    int local_24i;
    S_004750FA_m20 *local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    S_004750FA_m10 *local_10n;
    int local_Ck;
    int unused_8l[2];

    local_10n = (S_004750FA_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_Ck = local_10n->f02;
    if (local_Ck < 22) {
        local_18b = (local_Ck << 12) / 22;
        local_1Ch = local_18b << 12 >> 12;
        local_14p = 0;
    } else {
        local_Ck -= 22;
        if (local_Ck < 18) {
            local_1Ch = 0x1000;
            local_14p = 0;
        } else {
            local_Ck -= 18;
            if (local_Ck < 20) {
                local_18b = (local_Ck << 12) / 20;
                local_1Ch = 0x1000 - local_18b << 12 >> 12;
                local_14p = 1;
            } else {
                local_10n->f00 = 0xffff;
                return;
            }
        }
    }
    local_1Ch = (local_1Ch * local_10n->f02 & 0xff) + local_1Ch;
    while (local_1Ch >= 256) {
        local_20g = func_004752B8((int)func_00475324);
        if (0) {
            local_24i = 0x7d0;
        } else {
            local_24i = rand() % 0xfa0 - 0x7d0;
        }
        local_20g->f04 = local_24i >> local_14p;
        local_20g->f06 = rand() % 500 - 0x1388;
        if (0) {
            local_28k = 0x7d0;
        } else {
            local_28k = rand() % 0xfa0 - 0x7d0;
        }
        local_20g->f08 = local_28k >> local_14p;
        local_20g->f0C = 0;
        local_20g->f0E = 500;
        local_20g->f10 = 0xffce;
        local_1Ch -= 256;
    }
    local_10n->f02++;
}

/* @draft 0x004752B8 ff7 func_004752B8 */
S_004750FA_m20 *func_004752B8(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 300; local_4i++) {
        if (!D_00A483D8[local_4i]) {
            D_00A483D8[local_4i] = arg0;
            D_00A48940[local_4i].f00 = 0;
            D_00A48940[local_4i].f02 = 0;
            return (S_004750FA_m20 *)(local_4i * 20 + (int)&D_00A48940[0].f00);
        }
    }
    return 0;
}

/* @draft 0x00475324 ff7 func_00475324 */
void func_00475324(S_00475324_8 *arg0)
{
    S_00475324_m8 *local_8a;
    S_004750FA_m20 *local_4i;

    if (!(D_00A48938 & 1)) {
        D_00A48938 |= 1;
        D_00A488B4 = (P_00A488B4 *)func_00660AC0(0);
    }
    D_00A488B4->f00 = arg0->f04 + arg0->f0C;
    D_00A488B4->f02 = arg0->f06 + arg0->f0E;
    D_00A488B4->f04 = arg0->f08 + arg0->f10;
    if (D_00A488B4->f02 > 0) {
        local_4i = func_004752B8((int)func_004754D8);
        local_4i->f04 = D_00A488B4->f00;
        local_4i->f06 = 0;
        local_4i->f08 = D_00A488B4->f04;
        arg0->f00 = 0xffff;
    } else {
        func_00663133((S_00663133_8 *)D_00A48890);
        func_006631C7((S_00660E0B_8 *)D_00A48890);
        func_00666D40();
        local_8a = (S_00475324_m8 *)func_00666D07();
        D_00A488B4->f08 = func_006678B3((P_00A9D7E0 *)((int)arg0 + 4), D_00A488B4, D_00A488B4, (int)D_00A488B4 + 12, (int *)((int)D_00A488B4 + 16));
        if (!(D_00A488B4->f10 & 0x60000)) {
            local_8a->f00 = 0x4000000;
            local_8a->f04 = 0x52202020;
            local_8a->f0C = (int)D_00606060;
            func_00669EEE((S_00669EEE_m64 *)local_8a);
            D_00A4890C = (S_00441CD3_m80 *)local_8a;
        }
        if (!D_00DB2454) {
            arg0->f04 = D_00A488B4->f00;
            arg0->f06 = D_00A488B4->f02;
            arg0->f08 = D_00A488B4->f04;
        }
    }
}

/* @draft 0x004754D8 ff7 func_004754D8 */
void func_004754D8(S_004754D8_8 *arg0)
{
    if (!(D_00A4892C & 1)) {
        D_00A4892C |= 1;
        D_00A48918 = func_00660AC0(0);
    }
    D_007E96B8 = func_00688985(6, D_00A4A110);
    D_007E96BC = func_00688945(6, D_00A4A110);
    D_007E96DA = arg0->f04;
    D_007E96E2 = arg0->f08;
    func_00661945((S_005D2B8F_C *)D_00A48890, D_007E96C8, (S_00660E0B_8 *)D_00A48918);
    func_00663133((S_00663133_8 *)D_00A48918);
    func_006631C7((S_00660E0B_8 *)D_00A48918);
    D_007E96C4 = arg0->f02;
    D_00A4890C = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_007E96B8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A4890C);
    if (!D_00DB2454 && D_007E96B8) {
        arg0->f02++;
        if (arg0->f02 >= D_007E96B8->f00->f04) {
            arg0->f00 = 0xffff;
        }
    }
}

/* @draft 0x004755F7 ff7 func_004755F7 */
void func_004755F7(void)
{
    int local_1Ck;
    int unused_18b;
    int local_14d;
    S_004755F7_m10 *local_10c;
    int unused_Cl;
    int local_8g;
    int local_4i;

    local_10c = (S_004755F7_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = local_10c->f02;
    if (local_8g < 25) {
        local_1Ck = (local_8g << 12) / 25;
        local_14d = local_1Ck * 255 >> 12;
        local_14d = local_14d | local_14d * 256 | local_14d << 16;
        local_4i = 0xa00;
    } else {
        local_8g -= 25;
        if (local_8g < 10) {
            local_14d = 0xffffff;
            local_4i = 0xa00;
        } else {
            local_8g -= 10;
            if (local_8g < 30) {
                local_1Ck = (local_8g << 12) / 30;
                local_14d = 0xffffff;
                local_4i = (local_1Ck * 0x3e00 >> 12) + 0xa00;
            } else {
                local_10c->f00 = 0xffff;
                return;
            }
        }
    }
    if (!D_00DB2454) {
        local_10c->f02++;
    }
}

/* @draft 0x004756E7 ff7 func_004756E7 */
void func_004756E7(void)
{
    int local_Cb;
    S_004756E7_m8 *local_8;
    int local_4i;

    local_8 = (S_004756E7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A48934 & 1)) {
        D_00A48934 |= 1;
        D_00A4891C = func_00660AC0(0);
    }
    D_007E9708 = func_00688905(2, D_00A4A110);
    local_4i = local_8->f02;
    if (local_4i < 40) {
        local_Cb = (local_4i << 12) / 40;
        D_007E9710 = local_Cb * 16 >> 12;
    } else {
        local_8->f00 = 0xffff;
        return;
    }
    func_00661945((S_005D2B8F_C *)D_00A48890, D_007E9718, (S_00660E0B_8 *)D_00A4891C);
    func_00663133((S_00663133_8 *)D_00A4891C);
    func_006631C7((S_00660E0B_8 *)D_00A4891C);
    D_00A4890C = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007E9708, D_00BD27D8 + 0x406c, 0, (S_0044246C_m50 *)D_00A4890C);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x004757FD ff7 func_004757FD */
void func_004757FD(void)
{
    S_004757FD_m4 *local_4i;

    local_4i = (S_004757FD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A108 & 1)) {
        D_00A4A108 |= 1;
        D_00A4A0B0 = func_00660AC0(0);
    }
    D_007E9738 = func_00688905(3, D_00A4A110);
    func_00661945((S_005D2B8F_C *)D_00A48890, D_007E9748, (S_00660E0B_8 *)D_00A4A0B0);
    func_00663133((S_00663133_8 *)D_00A4A0B0);
    func_006631C7((S_00660E0B_8 *)D_00A4A0B0);
    D_00A4890C = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007E9738, D_00BD27D8 + 0x406c, 0, (S_0044246C_m50 *)D_00A4890C);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            local_4i->f00 = 0xffff;
        } else {
            func_0066217C(-4, (S_005D2B8F_C *)D_007E9748);
        }
    }
}

/* @draft 0x004758F9 ff7 func_004758F9 */
void func_004758F9(void)
{
    s16 local_18i[2];
    int unused_10k[3];
    S_004758F9_m4 *local_4i;

    local_4i = (S_004758F9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18i[0] = 0;
    local_18i[1] = 0;
    s16 local_14e[2] = {0};
    if (!(D_00A4A0B4 & 1)) {
        D_00A4A0B4 |= 1;
        D_00A48888 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007E9768 = func_00688905(0, D_00A4A110);
    D_00A48910 = local_4i->f00;
    if (D_007E9768) {
        func_006735AA((int)func_00473A98, D_007E9768->f04);
    }
    func_00662598((P_009E5084 *)((int)local_4i + 12), (S_005D2B8F_C *)((int)D_00A48888 + 16));
    D_00A48888->f22 = local_4i->f04 * func_00661FF8(local_4i->f0E) >> 12;
    D_00A48888->f26 = local_4i->f06;
    D_00A48888->f2A = local_4i->f04 * func_00661FBD(local_4i->f0E) >> 12;
    D_00A48888->f08 = 256;
    D_00A48888->f04 = 256;
    D_00A48888->f00 = 256;
    func_00662E50((S_005D2B8F_C *)((int)D_00A48888 + 16), D_00A48888);
    func_00661945((S_005D2B8F_C *)D_00A48890, (char *)((int)D_00A48888 + 16), (S_00660E0B_8 *)((int)D_00A48888 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A48888 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A48888 + 16));
    D_00A4890C = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007E9768, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A4890C);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f00 = (local_4i->f00 + 1) % 10;
            local_4i->f06 += local_4i->f08;
            local_4i->f0E += local_4i->f18;
        }
    }
}

/* @draft 0x00475B27 ff7 func_00475B27 */
void func_00475B27(void)
{
    S_00475B27_m14 *local_14i;
    int local_10d;
    S_00475B27_mC *local_Cf;
    int unused_8m;
    int local_4i;

    local_Cf = (S_00475B27_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_10d = 0; local_10d < 1; local_10d++) {
            local_14i = (S_00475B27_m14 *)(func_005BEBC0((int)func_00475C21) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = rand() & 0xfff;
            local_14i->f04 = func_00661FF8(local_4i) * 500 >> 12;
            local_14i->f06 = 0xd8f0;
            local_14i->f08 = func_00661FBD(local_4i) * 500 >> 12;
            local_14i->f0C = 512;
            local_14i->f0E = local_4i;
            local_14i->f10 = 0;
        }
        local_Cf->f02++;
        if (local_Cf->f02 >= 20) {
            local_Cf->f00 = 0xffff;
        }
    }
}

/* @draft 0x00475C21 ff7 func_00475C21 */
void func_00475C21(void)
{
    int local_Cb;
    S_00475C21_m8 *local_8;
    int local_4i;

    local_8 = (S_00475C21_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A488D4 & 1)) {
        D_00A488D4 |= 1;
        D_00A488B0 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007E9778 = func_00688905(1, D_00A4A110);
    D_00A488B0->f08 = 0x1000;
    D_00A488B0->f04 = 0x1000;
    local_4i = local_8->f02;
    if (local_4i < 5) {
        local_Cb = (local_4i << 12) / 5;
        D_00A488B0->f00 = local_Cb << 12 >> 12;
        D_007E9782 = 0;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            local_Cb = (local_4i << 12) / 5;
            D_00A488B0->f00 = 0x1000;
            D_007E9782 = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00A488B0 + 16));
    D_00A488B0->f22 = local_8->f04;
    D_00A488B0->f26 = local_8->f06;
    D_00A488B0->f2A = local_8->f08;
    func_00662E50((S_005D2B8F_C *)((int)D_00A488B0 + 16), D_00A488B0);
    func_00661945((S_005D2B8F_C *)D_00A48890, (char *)((int)D_00A488B0 + 16), (S_00660E0B_8 *)((int)D_00A488B0 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A488B0 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A488B0 + 16));
    func_00662E1F(0, 0, 0);
    D_00A4890C = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007E9778, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A4890C);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00475E0C ff7 func_00475E0C */
void func_00475E0C(void)
{
    int local_Cb;
    S_00475E0C_m8 *local_8;
    int local_4i;

    local_8 = (S_00475E0C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E9788 = func_00688905(4, D_00A4A110);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        local_Cb = (local_4i << 12) / 10;
        D_00A4A14A = local_8->f04 + (local_8->f0C * local_Cb >> 12);
        D_00A4A14E = local_8->f06 + (local_8->f0E * local_Cb >> 12);
        D_00A4A152 = local_8->f08 + (local_8->f10 * local_Cb >> 12);
        D_007E9792 = 0;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            local_Cb = (local_4i << 12) / 5;
            D_00A4A14A = local_8->f04 + local_8->f0C;
            D_00A4A14E = local_8->f06 + local_8->f0E;
            D_00A4A152 = local_8->f08 + local_8->f10;
            D_007E9792 = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    D_00A4A148 = local_8->f14;
    D_00A4A140 = D_00A4A148;
    D_00A4A138 = D_00A4A140;
    func_00663133((S_00663133_8 *)&D_00A4A138);
    func_006631C7((S_00660E0B_8 *)&D_00A4A138);
    func_00662E1F(0, 0, 0);
    D_00A4890C = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007E9788, D_00BD27D8 + 0x4084, 0, (S_0044246C_m50 *)D_00A4890C);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00475FCF ff7 func_00475FCF */
void func_00475FCF(void)
{
    S_00475FCF_m14 *local_14i;
    int local_10d;
    int unused_C;
    S_00475FCF_m8 *local_8f;
    int unused_4m;

    local_8f = (S_00475FCF_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_10d = (u8)(local_8f->f02 * 256) + 256;
        while (local_10d >= 256) {
            local_14i = (S_00475FCF_m14 *)(func_005BEBC0((int)func_004760F6) * 32 + (int)&D_00BECDC8[0].f00);
            D_00A48920 = D_00A48920 + (rand() & 0x7ff) + 0x400;
            local_14i->f04 = func_00661FF8(D_00A48920) * 500 >> 12;
            local_14i->f06 = 0xe2b4;
            local_14i->f08 = func_00661FBD(D_00A48920) * 500 >> 12;
            local_14i->f0C = 192;
            local_14i->f0E = D_00A48920;
            local_14i->f10 = 0;
            local_10d -= 256;
        }
        local_8f->f02++;
        if (local_8f->f02 >= 15) {
            local_8f->f00 = 0xffff;
        }
    }
}

/* @draft 0x004760F6 ff7 func_004760F6 */
void func_004760F6(void)
{
    int local_Cb;
    S_004760F6_m8 *local_8;
    int local_4i;

    local_8 = (S_004760F6_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A0E4 & 1)) {
        D_00A4A0E4 |= 1;
        D_00A48930 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007E9798 = func_00688905(1, D_00A4A110);
    D_00A48930->f08 = 0x2000;
    D_00A48930->f04 = 0x2000;
    local_4i = local_8->f02;
    if (local_4i < 5) {
        local_Cb = (local_4i << 12) / 5;
        D_00A48930->f00 = local_Cb * 0x3000 >> 12;
        D_007E97A2 = 0;
    } else {
        local_4i -= 5;
        if (local_4i < 10) {
            local_Cb = (local_4i << 12) / 10;
            D_00A48930->f00 = 0x3000;
            D_007E97A2 = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00A48930 + 16));
    D_00A48930->f22 = local_8->f04;
    D_00A48930->f26 = local_8->f06;
    D_00A48930->f2A = local_8->f08;
    func_00662E50((S_005D2B8F_C *)((int)D_00A48930 + 16), D_00A48930);
    func_00661945((S_005D2B8F_C *)D_00A48890, (char *)((int)D_00A48930 + 16), (S_00660E0B_8 *)((int)D_00A48930 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A48930 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A48930 + 16));
    func_00662E1F(0, 0, 0);
    D_00A4890C = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007E9798, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A4890C);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x004762E4 ff7 func_004762E4 */
void func_004762E4(int arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_00476335) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
}

/* @draft 0x00476335 ff7 func_00476335 */
void func_00476335(void)
{
    int local_10i;
    S_00476335_mC *local_Cd;
    int local_8e;
    S_00476335_m4 *local_4i;

    local_4i = (S_00476335_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_8e = 0; local_8e < 1; local_8e++) {
        local_Cd = (S_00476335_mC *)(func_005BEBC0((int)func_00476483) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cd->f00 = rand() % 3;
        local_Cd->f04 = local_4i->f04 + rand() % 0x640 + (-800);
        local_Cd->f06 = local_4i->f06 + rand() % 0x640 + (-800);
        local_Cd->f08 = local_4i->f08 + rand() % 0x640 + (-800);
        if (0) {
            local_10i = 0x2000;
        } else {
            local_10i = rand() % 0x800 + 0x1800;
        }
        local_Cd->f14 = local_10i;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 15) {
        func_005C00C8(local_4i->f00);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00476483 ff7 func_00476483 */
void func_00476483(void)
{
    int local_8a;
    S_00476483_m4 *local_4i;

    local_4i = (S_00476483_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E97A8 = func_00688985(5, D_00A4A110);
    D_007E97AC = func_00688945(5, D_00A4A110);
    D_007E97B4 = local_4i->f02;
    local_8a = (D_007E97B4 << 12) / D_007E97A8->f00->f04;
    func_00662E1F(D_007E97C0[local_4i->f00].f00, D_007E97C0[local_4i->f00].f01, D_007E97C0[local_4i->f00].f02);
    func_0066BCF7((S_0066BCF7_8 *)D_007E97B8, local_8a, (P_00A76A28 *)D_007E97B0);
    D_007E97B3 = 46;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, -500);
    D_00A4890C = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_007E97A8, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A4890C);
    if (!D_00DB2454) {
        if (D_007E97A8 && (++local_4i->f02) >= D_007E97A8->f00->f04) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f06 += 0xffec;
        }
    }
}

/* @draft 0x004765E2 ff7 func_004765E2 */
void func_004765E2(void)
{
    S_004765E2_m4 *local_4i;

    local_4i = (S_004765E2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f02 ^= 1;
    if (D_00BF756C <= 2) {
        local_4i->f00 = 0xffff;
        D_00BEC99C = 0;
    }
}
