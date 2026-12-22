#include "game.h"

/* @draft 0x005A7D40 ff7 func_005A7D40 */
void func_005A7D40(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC7228) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_008E8C78;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/GRAV5", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC7228, local_18e);
    }
}

/* @draft 0x005A7DD0 ff7 func_005A7DD0 */
void func_005A7DD0(int arg0, int arg1)
{
    func_005A7D40();
    func_005A7DEA(arg0, arg1);
}

/* @draft 0x005A7DEA ff7 func_005A7DEA */
void func_005A7DEA(int arg0, int arg1)
{
    func_005BEBC0((int)func_005A9565);
    D_00BC7210 = (S_0044246C_m50 *)func_00666D07();
    func_005BFE39(D_00BC7214 = arg0, (S_005BFE39_C *)&D_00BC7220);
    D_00BC7222 += 0xfc18;
    func_005BEBC0((int)func_005A7E5E);
    func_005BFF63(32, func_005C00A2(arg0), 147);
}

/* @draft 0x005A7E5E ff7 func_005A7E5E */
void func_005A7E5E(void)
{
    int local_14i;
    int unused_10;
    int local_Cf;
    S_005A7E5E_m8 *local_8f;
    int unused_4m;

    local_8f = (S_005A7E5E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8f->f02) {
            func_005BFBD5(0x800, 4);
            D_00BF7578 = 128;
            D_00BF7579 = 128;
            D_00BF757A = 128;
        }
        if (local_8f->f02 == 4) {
            func_005BEBC0((int)func_005A8271);
        }
        if (local_8f->f02 == 4) {
            local_14i = func_005BEBC0((int)func_005A8A33) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_14i + 4) = *(Block8 *)&D_00BC7220;
        }
        if (local_8f->f02 == 10) {
            local_14i = func_005BEBC0((int)func_005A7FD3) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_14i + 4) = *(Block8 *)&D_00BC7220;
        }
        if (local_8f->f02 == 54) {
            func_005BEBC0((int)func_005A9319);
        }
        if (local_8f->f02 == 69) {
            for (local_Cf = 0; local_Cf < 10; local_Cf++) {
                if (D_00BC7214 & 1 << local_Cf) {
                    func_005C00C8(local_Cf);
                }
            }
        }
        if (local_8f->f02 == 69) {
            local_8f->f00 = 0xffff;
        }
        local_8f->f02++;
    }
}

/* @draft 0x005A7FD3 ff7 func_005A7FD3 */
void func_005A7FD3(void)
{
    S_00663133_8 *local_1Ck;
    S_00663133_8 *local_18f;
    P_00BADF18 *local_14d;
    int local_10c;
    S_005A7FD3_mC *local_Ch;
    P_00A21A58 *local_8g;
    int local_4i;

    local_Ch = (S_005A7FD3_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E8CE0 = func_00688905(3, D_00BC7228);
    local_14d = (P_00BADF18 *)func_00660AC0(0);
    local_18f = (S_00663133_8 *)((int)local_14d + 8);
    local_1Ck = (S_00663133_8 *)((int)local_18f + 30);
    local_8g = (P_00A21A58 *)((int)local_1Ck + 30);
    local_4i = local_Ch->f02;
    if (local_4i < 15) {
        D_008E8CEA = local_4i * -0x1000 / 15 + 0x1000;
    } else {
        local_4i -= 15;
        if (local_4i < 30) {
            D_008E8CEA = 0;
        } else {
            local_4i -= 30;
            if (local_4i < 10) {
                D_008E8CEA = (local_4i << 12) / 10;
            } else {
                local_Ch->f00 = 0xffff;
                return;
            }
        }
    }
    func_006617FF((S_005D2B8F_C *)D_00BEE1E0, (P_009E5084 *)((int)local_Ch + 4), local_14d);
    local_14d->f00 += D_00BEE1F2;
    local_14d->f02 += D_00BEE1F6;
    local_14d->f04 += D_00BEE1FA;
    func_005D2B8F((P_00A76A1C *)local_14d, (S_005D2B8F_C *)local_18f);
    local_8g->f00 = 0x9c4;
    local_8g->f04 = 0x9c4;
    local_8g->f08 = 0x4000;
    func_00662E50((S_005D2B8F_C *)local_18f, (P_00A97BB4 *)local_8g);
    D_00BC7230 = 0x400;
    D_00BC7232 = local_Ch->f02 * 24;
    func_0066239E((P_00B3F1F0 *)&D_00BC7230, local_1Ck);
    func_00661AF5((S_005D2B8F_C *)local_18f, (S_005D2B8F_C *)local_1Ck, local_18f);
    local_18f->f12 = local_14d->f00;
    local_18f->f16 = local_14d->f02;
    local_18f->f1A = local_14d->f04;
    func_00663133(local_18f);
    local_14d->f00 = 0;
    local_14d->f02 = 0;
    local_14d->f04 = 0xfc18;
    func_0066189E((P_009E5084 *)local_14d, local_8g);
    for (local_10c = 0; local_10c < 1; local_10c++) {
        func_006631C7((S_00660E0B_8 *)local_18f);
        D_00BC7210 = func_005D1B14((S_005D1B14_8 *)&D_008E8CE0, D_00BD27D8 + 112, 12, D_00BC7210);
        local_18f->f12 += local_8g->f00;
        local_18f->f16 += local_8g->f04;
        local_18f->f1A += local_8g->f08;
    }
    if (!D_00DB2454) {
        local_Ch->f02++;
    }
}

/* @draft 0x005A8271 ff7 func_005A8271 */
void func_005A8271(void)
{
    S_005A8271_m1C *local_1Ck;
    S_005D2B8F_C *local_18f;
    P_009E5084 *local_14d;
    int local_10c;
    P_00BADF18 *local_Ch;
    S_005A8271_m8 *local_8g;
    int local_4i;

    local_8g = (S_005A8271_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ch = (P_00BADF18 *)func_00660AC0(0);
    local_14d = (P_009E5084 *)((int)local_Ch + 8);
    local_18f = (S_005D2B8F_C *)((int)local_14d + 8);
    if (D_00DB2454) {
    } else {
        local_4i = local_8g->f02;
        if (local_4i < 15) {
            for (local_10c = 0; local_10c < 2; local_10c++) {
                local_1Ck = (S_005A8271_m1C *)(func_005BEBC0((int)func_005A84CB) * 32 + (int)&D_00BECDC8[0].f00);
                local_Ch->f00 = rand() % 0xbb8 + 0xbb8;
                local_Ch->f02 = 0;
                local_Ch->f04 = 0;
                local_14d->f00 = 0;
                local_14d->f02 = rand() & 0xfff;
                local_14d->f04 = rand() % 0xa00 - 256;
                func_00662598(local_14d, local_18f);
                func_006617FF(local_18f, (P_009E5084 *)local_Ch, local_Ch);
                local_1Ck->f04 = D_00BC7220 + local_Ch->f00;
                local_1Ck->f06 = D_00BC7222 + local_Ch->f02;
                local_1Ck->f08 = D_00BC7224 + local_Ch->f04;
                local_1Ck->f0C = -local_Ch->f00 / 10;
                local_1Ck->f0E = -local_Ch->f02 / 10;
                local_1Ck->f10 = -local_Ch->f04 / 10;
            }
        } else {
            local_4i -= 15;
            if (local_4i < 10) {
            } else {
                for (local_10c = 0; local_10c < 3; local_10c++) {
                    local_1Ck = (S_005A8271_m1C *)(func_005BEBC0((int)func_005A8628) * 32 + (int)&D_00BECDC8[0].f00);
                    *(Block8 *)((char *)local_1Ck + 4) = *(Block8 *)&D_00BC7220;
                    local_1Ck->f0C = local_10c * 512 / 3;
                    local_1Ck->f0E = 0;
                    local_1Ck->f10 = local_10c * 0x800 / 3;
                }
                local_8g->f00 = 0xffff;
            }
        }
        local_8g->f02++;
    }
}

/* @draft 0x005A84CB ff7 func_005A84CB */
void func_005A84CB(void)
{
    u8 local_Cb[4];
    S_005A84CB_m8 *local_8;
    int local_4i;

    local_8 = (S_005A84CB_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8->f02;
    if (local_4i < 5) {
        local_Cb[2] = local_4i * 128 / 5;
        local_Cb[1] = local_Cb[2];
        local_Cb[0] = local_Cb[1];
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            local_Cb[2] = 128;
            local_Cb[1] = local_Cb[2];
            local_Cb[0] = local_Cb[1];
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    if (!D_00DB2454) {
        local_8->f02++;
        local_8->f04 += local_8->f0C;
        local_8->f06 += local_8->f0E;
        local_8->f08 += local_8->f10;
    }
    func_005A85B3((P_009E5084 *)((int)local_8 + 4), (S_005A85B3_C *)(int)local_Cb, -14);
}

/* @draft 0x005A85B3 ff7 func_005A85B3 */
void func_005A85B3(P_009E5084 *arg0, S_005A85B3_C *arg1, int arg2)
{
    D_008E8D00 = func_00688945(4, D_00BC7228);
    func_005D2AB4(arg0, 0x900, arg2);
    D_008E8CF8 = arg1->f00;
    D_008E8CF9 = arg1->f01;
    D_008E8CFA = arg1->f02;
    D_00BC7210 = func_005D2532((S_005D2532_8 *)D_008E8CF0, D_00BD27D8 + 112, 12, D_00BC7210);
}

/* @draft 0x005A8628 ff7 func_005A8628 */
void func_005A8628(void)
{
    int local_20k;
    S_005A8628_m1C *local_1Cl;
    S_005D2B8F_C *local_18g;
    int local_14e;
    P_00BADF18 *local_10c;
    S_005A8628_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_005A8628_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10c = (P_00BADF18 *)func_00660AC0(0);
    local_18g = (S_005D2B8F_C *)((int)local_10c + 8);
    local_8g = local_Ch->f02;
    if (local_8g < 5) {
        local_20k = local_8g * 1000 / 5;
    } else {
        local_8g -= 5;
        if (local_8g < 20) {
            local_20k = 1000;
        } else {
            func_00662598((P_009E5084 *)((int)local_Ch + 12), local_18g);
            for (local_14e = 0; local_14e < 12; local_14e++) {
                local_1Cl = (S_005A8628_m1C *)(func_005BEBC0((int)func_005A8946) * 32 + (int)&D_00BECDC8[0].f00);
                local_10c->f00 = func_00661FF8((local_14e << 12) / 12) * 1000 >> 12;
                local_10c->f02 = 0;
                local_10c->f04 = func_00661FBD((local_14e << 12) / 12) * 1000 >> 12;
                func_006617FF(local_18g, (P_009E5084 *)local_10c, local_10c);
                local_1Cl->f04 = local_10c->f00 + local_Ch->f04;
                local_1Cl->f06 = local_10c->f02 + local_Ch->f06;
                local_1Cl->f08 = local_10c->f04 + local_Ch->f08;
                local_4i = rand() % 0x700 + 0x500;
                local_1Cl->f0C = local_10c->f00 * local_4i >> 12;
                local_1Cl->f0E = local_10c->f02 * local_4i >> 12;
                local_1Cl->f10 = local_10c->f04 * local_4i >> 12;
            }
            local_Ch->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_Ch + 12), local_18g);
    for (local_14e = 0; local_14e < 12; local_14e++) {
        local_10c->f00 = local_20k * func_00661FF8((local_14e << 12) / 12) >> 12;
        local_10c->f02 = 0;
        local_10c->f04 = local_20k * func_00661FBD((local_14e << 12) / 12) >> 12;
        func_006617FF(local_18g, (P_009E5084 *)local_10c, local_10c);
        local_10c->f00 += local_Ch->f04;
        local_10c->f02 += local_Ch->f06;
        local_10c->f04 += local_Ch->f08;
        func_005A85B3((P_009E5084 *)local_10c, (S_005A85B3_C *)D_008E8D04, D_00BC7218 - 14);
    }
    if (!D_00DB2454) {
        local_Ch->f02++;
        local_Ch->f0C += 8;
        local_Ch->f0E += 128;
        local_Ch->f10 += 32;
    }
}

/* @draft 0x005A8946 ff7 func_005A8946 */
void func_005A8946(void)
{
    u8 local_Cb[4];
    S_005A8946_m8 *local_8;
    int local_4i;

    local_8 = (S_005A8946_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        local_Cb[2] = 128;
        local_Cb[1] = local_Cb[2];
        local_Cb[0] = local_Cb[1];
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            local_Cb[2] = local_4i * -128 / 5 + 128;
            local_Cb[1] = local_Cb[2];
            local_Cb[0] = local_Cb[1];
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    if (!D_00DB2454) {
        local_8->f02++;
        local_8->f04 += local_8->f0C;
        local_8->f06 += local_8->f0E;
        local_8->f08 += local_8->f10;
    }
    func_005A85B3((P_009E5084 *)((int)local_8 + 4), (S_005A85B3_C *)(int)local_Cb, -14);
}

/* @draft 0x005A8A33 ff7 func_005A8A33 */
void func_005A8A33(void)
{
    P_00A21A58 *local_14i;
    S_005A8A33_m10 *local_10d;
    int local_Cf;
    int local_8f;
    S_00663133_8 *local_4i;

    local_10d = (S_005A8A33_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E8D18 = func_00688985(0, D_00BC7228);
    D_008E8D1C = func_00688945(0, D_00BC7228);
    if (D_008E8D18) {
        D_008E8D18->f20 = func_00688945(0, D_00BC7228);
        *(int *)((char *)D_008E8D18 + 36) = (int)func_00688945(1, D_00BC7228);
        *(int *)((char *)D_008E8D18 + 40) = (int)func_00688945(2, D_00BC7228);
    }
    local_14i = func_00660AC0(0);
    local_Cf = local_10d->f02;
    if (local_Cf < 15) {
        local_8f = local_Cf * 0x3000 / 15;
    } else {
        local_Cf -= 15;
        if (local_Cf < 35) {
            local_8f = 0x3000;
        } else {
            local_Cf -= 35;
            if (local_Cf < 15) {
                local_8f = local_Cf * -0x3000 / 15 + 0x3000;
            } else {
                local_10d->f00 = 0xffff;
                return;
            }
        }
    }
    D_00BC7218 = local_8f * -500 >> 12;
    local_4i = func_005D2AB4((P_009E5084 *)((int)local_10d + 4), local_8f, D_00BC7218);
    *(Block30 *)local_14i = *(Block30 *)local_4i;
    func_00662E50((S_005D2B8F_C *)local_14i, (P_00A97BB4 *)D_008E8D28);
    func_00663133((S_00663133_8 *)local_14i);
    if (D_008E8D18) {
        D_008E8D24 = local_10d->f02 % D_008E8D18->f00->f04;
    } else {
        D_008E8D24 = 0;
    }
    D_00BC7210 = func_005D1F6B((S_005D1F6B_8 *)&D_008E8D18, D_00BD27D8 + 108, 12, D_00BC7210);
    *(Block30 *)local_14i = *(Block30 *)local_4i;
    func_00662E50((S_005D2B8F_C *)local_14i, (P_00A97BB4 *)D_008E8D38);
    func_00663133((S_00663133_8 *)local_14i);
    if (D_008E8D18) {
        D_008E8D24 = (local_10d->f02 + 5) % D_008E8D18->f00->f04;
    } else {
        D_008E8D24 = 0;
    }
    D_00BC7210 = func_005D1F6B((S_005D1F6B_8 *)&D_008E8D18, D_00BD27D8 + 108, 12, D_00BC7210);
    func_00663133(local_4i);
    func_00666D40();
    D_00BC7210 = func_005A8CD8((S_005A8CD8_8 *)D_008E8D08, D_00BD27D8 + 112, 12, (int)D_00BC7210);
    if (!D_00DB2454) {
        local_10d->f02++;
    }
}

/* @draft 0x005A8CD8 ff7 func_005A8CD8 */
S_0044246C_m50 *func_005A8CD8(S_005A8CD8_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_48i;
    S_005A8CD8_m44 *local_44j;
    int unused_40;
    S_005A8CD8_m3C *local_3Cl;
    int local_38e;
    S_005A8CD8_m34 *local_34g;
    S_005A8CD8_m30 *local_30d;
    int local_2Ch;
    int local_28e;
    S_005A8CD8_m24 *local_24b;
    int unused_20m;
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_34g = (S_005A8CD8_m34 *)(local_14n + *arg0->f00);
    local_3Cl = (S_005A8CD8_m3C *)func_00666D07();
    local_1Cc = local_34g->f00;
    *(int *)&local_34g += 2;
    local_10o = local_34g->f00 & 0x1f | arg0->f0C;
    *(int *)&local_34g += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_34g->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_34g->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_34g->f04);
    for (local_38e = 0; local_38e < local_1Cc; local_38e++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + *(s16 *)((char *)local_34g + 16));
        local_Ck = (P_00A488B4 *)(local_14n + *(s16 *)((char *)local_34g + 18));
        local_18a = (P_00A488B4 *)(local_14n + local_34g->f14);
        func_0066750E((int *)(int)&local_2Ch);
        if (!(local_2Ch & 0x60000)) {
            func_00667540((int *)(int)&local_28e);
            if (local_28e > 0) {
                local_3Cl->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_48i);
                local_3Cl->f0C = local_34g->f08;
                local_3Cl->f14 = local_34g->f0C;
                local_3Cl->f1C = *(s16 *)((char *)local_34g + 14);
                local_3Cl->f16 = local_10o;
                local_3Cl->f04 = 0x24808080;
                func_00669EEE((S_00669EEE_m64 *)local_3Cl);
            }
        }
        *(int *)&local_34g += 16;
    }
    local_1Cc = local_34g->f00;
    *(int *)&local_34g += 4;
    local_3Cl = (S_005A8CD8_m3C *)func_00666D07();
    local_4i = (P_00A9D7E0 *)(local_14n + local_34g->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_34g->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_34g->f04);
    for (local_38e = 0; local_38e < local_1Cc; local_38e++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_34g->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_34g->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_34g->f18);
        func_0066750E((int *)(int)&local_2Ch);
        if (!(local_2Ch & 0x60000)) {
            func_00667540((int *)(int)&local_28e);
            if (local_28e >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_34g->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_48i);
                local_44j->f00 = 0x9000000;
                local_44j->f0C = local_34g->f08;
                local_44j->f14 = local_34g->f0C;
                local_44j->f1C = *(s16 *)((char *)local_34g + 14);
                local_44j->f24 = local_34g->f10;
                local_44j->f16 = local_10o;
                local_44j->f04 = 0x2c808080;
                func_00669EEE((S_00669EEE_m64 *)local_44j);
            }
        }
        *(int *)&local_34g += 20;
    }
    local_1Cc = local_34g->f00;
    *(int *)&local_34g += 4;
    local_24b = (S_005A8CD8_m24 *)func_00666D07();
    local_4i = (P_00A9D7E0 *)(local_14n + local_34g->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_34g->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_34g->f04);
    for (local_38e = 0; local_38e < local_1Cc; local_38e++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_34g->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_34g->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_34g->f18);
        func_0066750E((int *)(int)&local_2Ch);
        if (!(local_2Ch & 0x60000)) {
            func_00667540((int *)(int)&local_28e);
            if (local_28e >= 0) {
                func_0066752E((int *)(int)&local_48i);
                local_24b->f00 = 0x6000000;
                if (arg0->f0A > 0) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_34g + 8), (S_0066BCF7_8 *)((int)local_34g + 12), (S_0066BCF7_8 *)((int)local_34g + 16), arg0->f0A, (P_00A76A28 *)((int)local_24b + 4), (P_00A76A28 *)((int)local_24b + 12), (P_00A76A28 *)((int)local_24b + 20));
                    *(u8 *)((char *)local_24b + 7) = 50;
                } else {
                    local_24b->f04 = local_34g->f08 | 0x2000000;
                    local_24b->f0C = local_34g->f0C;
                    local_24b->f14 = local_34g->f10;
                }
                func_00669EEE((S_00669EEE_m64 *)local_24b);
            }
        }
        *(int *)&local_34g += 20;
    }
    local_1Cc = local_34g->f00;
    *(int *)&local_34g += 4;
    local_30d = (S_005A8CD8_m30 *)func_00666D07();
    local_4i = (P_00A9D7E0 *)(local_14n + local_34g->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_34g->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_34g->f04);
    for (local_38e = 0; local_38e < local_1Cc; local_38e++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_34g->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_34g->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_34g->f1C);
        func_0066750E((int *)(int)&local_2Ch);
        if (!(local_2Ch & 0x60000)) {
            func_00667540((int *)(int)&local_28e);
            if (local_28e >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_34g->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_48i);
                local_30d->f00 = 0x8000000;
                if (arg0->f0A > 0) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_34g + 8), (S_0066BCF7_8 *)((int)local_34g + 12), (S_0066BCF7_8 *)((int)local_34g + 16), arg0->f0A, (P_00A76A28 *)((int)local_30d + 4), (P_00A76A28 *)((int)local_30d + 12), (P_00A76A28 *)((int)local_30d + 20));
                    func_0066BCF7((S_0066BCF7_8 *)((int)local_34g + 20), arg0->f0A, (P_00A76A28 *)((int)local_30d + 28));
                    *(u8 *)((char *)local_30d + 7) = 58;
                } else {
                    local_30d->f04 = local_34g->f08 | 0x2000000;
                    local_30d->f0C = local_34g->f0C;
                    local_30d->f14 = local_34g->f10;
                    local_30d->f1C = *(int *)((char *)local_34g + 20);
                }
                func_00669EEE((S_00669EEE_m64 *)local_30d);
            }
        }
        *(int *)&local_34g += 24;
    }
    return (S_0044246C_m50 *)local_30d;
}

/* @draft 0x005A9319 ff7 func_005A9319 */
void func_005A9319(void)
{
    S_005A9319_mC *local_Cb;
    S_005A9319_m8 *local_8;
    int unused_4m;

    local_8 = (S_005A9319_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_8->f02 % 4)) {
            local_Cb = (S_005A9319_mC *)(func_005BEBC0((int)func_005A93E7) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&D_00BC7220;
            local_Cb->f0C = (rand() & 0x3ff) - 512;
            local_Cb->f0E = 0;
            local_Cb->f10 = (rand() & 0x3ff) - 512;
        }
        local_8->f02++;
        if (local_8->f02 >= 16) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x005A93E7 ff7 func_005A93E7 */
void func_005A93E7(void)
{
    S_00663133_8 *local_14i;
    S_005A93E7_m10 *local_10d;
    P_00A97BB4 *local_Cf;
    int local_8f;
    int unused_4m;

    local_10d = (S_005A93E7_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i = (S_00663133_8 *)func_00660AC0(0);
    local_Cf = (P_00A97BB4 *)((int)local_14i + 30);
    local_8f = local_10d->f02;
    if (local_8f < 1) {
        D_008E8D52 = 0;
    } else {
        local_8f--;
        if (local_8f < 15) {
            D_008E8D52 = (local_8f << 12) / 15;
        } else {
            local_10d->f00 = 0xffff;
            return;
        }
    }
    local_Cf->f08 = local_10d->f02 * 0x6000 / 16;
    local_Cf->f04 = local_Cf->f08;
    local_Cf->f00 = local_Cf->f04;
    func_00662598((P_009E5084 *)((int)local_10d + 12), (S_005D2B8F_C *)local_14i);
    func_00662E50((S_005D2B8F_C *)local_14i, local_Cf);
    local_14i->f12 = local_10d->f04;
    local_14i->f16 = local_10d->f06;
    local_14i->f1A = local_10d->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_14i, (S_00660E0B_8 *)local_14i);
    func_00663133(local_14i);
    func_006631C7((S_00660E0B_8 *)local_14i);
    func_00666D40();
    func_00662E1F(0, 0, 0);
    D_00BC7210 = func_005A8CD8((S_005A8CD8_8 *)D_008E8D48, D_00BD27D8 + 112, 12, (int)D_00BC7210);
    if (!D_00DB2454) {
        local_10d->f02++;
    }
}

/* @draft 0x005A9565 ff7 func_005A9565 */
void func_005A9565(void)
{
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00BF756C <= 1) {
        func_005BFBD5(0, 4);
        *local_4i = 0xffff;
    }
}
