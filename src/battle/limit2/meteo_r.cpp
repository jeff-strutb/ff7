#include "game.h"

/* @draft 0x004C1530 ff7 func_004C1530 */
void func_004C1530(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AF4F68) {
        local_E4o = 11;
        local_4i = (S_00428FFC_mC *)D_00822100;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit2/meteo_r", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AF4F68, local_18e);
    }
}

/* @draft 0x004C15C0 ff7 func_004C15C0 */
int func_004C15C0(int arg0, int arg1)
{
    func_004C1530();
    func_004C15DC(arg0, arg1);
    return 0;
}

/* @draft 0x004C15DC ff7 func_004C15DC */
void func_004C15DC(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_004C161D);
    D_00AF4F00 = arg0;
    D_00AF4F04 = arg1;
}

/* @draft 0x004C161D ff7 func_004C161D */
void func_004C161D(void)
{
    S_004C161D_m8 *local_8a;
    P_00A21A58 *local_4i;

    local_8a = (S_004C161D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    func_005D2D70(D_00AF4F04, D_00BD2828[D_00AF4F04].f2B, (P_00BADF18 *)D_00AF4EF8);
    D_00AF4EFE = D_00BD2828[D_00AF4F04].f12;
    local_8a = (S_004C161D_m8 *)(func_005BEBC0((int)func_004C1B12) * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f1C = 0;
    local_4i = func_00660AC0(0);
    local_4i->f00 = (int)D_00821D88;
    func_004C16C9((S_004C1721_8 *)local_4i);
}

/* @draft 0x004C16C9 ff7 func_004C16C9 */
int func_004C16C9(S_004C1721_8 *arg0)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    local_4i++;
    local_4i = func_004C1721(arg0, local_8a, local_4i);
    return arg0->f0C;
}

/* @draft 0x004C1721 ff7 func_004C1721 */
int *func_004C1721(S_004C1721_8 *arg0, int arg1, int *arg2)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    S_004C1721_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_004C1721_m4 *local_4i;

    arg0->f98 = 0;
    arg0->f9C = 0;
    arg0->fA0 = -0x1000;
    local_2C = *arg2;
    local_1Ch = 0;
    local_24f = 0;
    local_4i = (S_004C1721_m4 *)((int)arg2 + 4);
    for (local_18b = 0; local_18b < local_2C; local_18b++, local_4i++) {
        local_14p = (S_004C1721_m14 *)(arg1 + local_4i->f00);
        local_8h = local_14p->f00;
        local_Cj = local_14p->f02;
        local_10a = local_14p->f04;
        local_14p = (S_004C1721_m14 *)(arg1 + local_4i->f02);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_004C1721_m14 *)(arg1 + local_4i->f04);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_004C1721_m14 *)(arg1 + local_4i->f06);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_4i->f10 = 0;
        local_4i->f0E = 0;
        local_4i->f0C = 0;
        local_4i->f08 = 0;
        local_8h /= 4;
        local_Cj /= 4;
        local_10a /= 4;
        arg0->fA8 = local_8h;
        arg0->fAC = 0;
        arg0->fB0 = local_10a;
        func_00663370((P_00A21A58 *)((int)arg0 + 168), (P_00A21A58 *)((int)arg0 + 168));
        local_20g = func_005D31B0((P_00A97BB4 *)((int)arg0 + 152), (P_00A97BB4 *)((int)arg0 + 168), (P_00A21A58 *)((int)arg0 + 184));
        if (arg0->fBC > 0) {
            local_20g = 0x1000 - local_20g;
        }
        *(s16 *)((char *)D_00AF4F08 + local_24f * 4) = local_20g;
        *(u8 *)((char *)D_00AF4F08 + local_24f * 4 + 2) = local_18b;
        *(u8 *)((char *)D_00AF4F08 + local_24f * 4 + 3) = 0;
        local_24f++;
    }
    local_20g = local_2C;
    for (local_18b = 0; local_18b < local_20g - 1; local_18b++) {
        for (local_1Ch = local_18b + 1; local_1Ch < local_20g; local_1Ch++) {
            if (*(s16 *)((char *)D_00AF4F08 + local_18b * 4) > *(s16 *)((char *)D_00AF4F08 + local_1Ch * 4)) {
                local_24f = D_00AF4F08[local_18b];
                D_00AF4F08[local_18b] = D_00AF4F08[local_1Ch];
                D_00AF4F08[local_1Ch] = local_24f;
            }
        }
    }
    local_1Ch = 255;
    local_28h = 256 % local_20g;
    local_4i = (S_004C1721_m4 *)((int)arg2 + 4);
    for (local_18b = 0; local_18b < local_20g; local_18b++) {
        local_Cj = *(u8 *)((char *)D_00AF4F08 + local_18b * 4 + 2);
        if (local_18b < local_20g - local_28h) {
            local_24f = local_1Ch - 256 / local_20g;
        } else {
            local_24f = local_1Ch - 256 / local_20g - 1;
            if (local_24f < 0) {
                local_24f = 0;
            }
        }
        local_4i[local_Cj].f0C = local_1Ch;
        local_4i[local_Cj].f08 = local_1Ch;
        local_4i[local_Cj].f10 = local_24f;
        local_4i[local_Cj].f0E = local_24f;
        local_4i[local_Cj].f0F = 255;
        local_4i[local_Cj].f09 = 255;
        local_4i[local_Cj].f11 = 128;
        local_4i[local_Cj].f0D = 128;
        local_1Ch = local_24f;
    }
    return (int *)local_4i;
}

/* @draft 0x004C1B12 ff7 func_004C1B12 */
void func_004C1B12(void)
{
    S_004C1B12_m1C *local_1Ck;
    S_004C1B12_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_004FAA1C_m14 *local_8g;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_004C1B12_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_1Ck->f02) {
            func_0073BEB3(392, 0);
            func_0073BEB3(250, 0);
        }
        if (local_1Ck->f02 == 1) {
            local_Ch = D_00AF4EFE + 288;
            local_18f = (S_004C1B12_m18 *)(func_005BEBC0((int)func_004C2265) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)D_00AF4EF8;
            local_18f->f06 = 0;
            local_18f->f0C = 0;
            local_18f->f0E = 0xfee0;
            local_18f->f10 = (local_Ch << 12) / 750;
            local_18f->f12 = local_18f->f10 / 9;
            local_18f->f14 = 0;
            local_18f->f16 = local_18f->f10 / 9 * 2;
            func_0073BEB3(48, 0);
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 539);
        }
        if (local_1Ck->f02 == 25) {
            func_005D2D70(D_00AF4F04, D_00BD2828[D_00AF4F04].f2B, (P_00BADF18 *)D_00AF4EF8);
            for (local_Ch = 0; local_Ch < 8; local_Ch++) {
                local_18f = (S_004C1B12_m18 *)(func_005BEBC0((int)func_004C2CCF) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)D_00AF4EF8;
                local_18f->f04 += rand() % 400 - 200;
                local_18f->f08 += rand() % 400 - 200;
                D_00AF4EFA += rand() % 60 + local_Ch * 4 + 150;
                local_18f->f18 = 0x2000 - local_Ch * 512;
                local_18f->f1A = rand() % 30 + local_Ch + 80;
            }
            func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 48);
        }
        if (local_1Ck->f02 == 28) {
            local_Ch = D_00AF4EFE + 576;
            local_10c = local_Ch * 8;
            local_18f = (S_004C1B12_m18 *)(func_005BEBC0((int)func_004C20FF) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(D_00AF4F04, D_00BD2828[D_00AF4F04].f2B, (P_00BADF18 *)((int)local_18f + 4));
            local_18f->f18 = (local_10c << 12) / 1000;
            local_18f->f1A = (local_10c - local_Ch << 12) / 1000 / 8;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 392);
        }
        if (local_1Ck->f02 == 40) {
            func_005D2D70(D_00AF4F04, D_00BD2828[D_00AF4F04].f2B, (P_00BADF18 *)D_00AF4EF8);
            for (local_Ch = 0; local_Ch < 8; local_Ch++) {
                local_10c = D_00BF7518[local_Ch];
                if (local_10c == 255) {
                    break;
                }
                local_18f = (S_004C1B12_m18 *)(func_005BEBC0((int)func_004C2DBB) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_10c, D_00BD2828[local_10c].f2B, (P_00BADF18 *)((int)local_18f + 4));
                local_14d = D_00BD2828[local_10c].f12 + 288;
                if (local_14d > 0x76c) {
                    local_14d = 0x76c;
                }
                local_18f->f04 += rand() % (local_14d * 2) - local_14d;
                local_18f->f06 = 0;
                local_18f->f08 += rand() % (local_14d * 2) - local_14d;
                local_18f->f0A = rand() % 9 + (local_Ch >> 1) + 1;
                local_18f->f0C = local_Ch;
                local_18f->f0E = local_10c;
                local_18f->f18 = rand() % 768 + 0x500;
                local_18f->f1C = 0;
            }
        }
        if (local_1Ck->f02 < 16) {
            D_00BF7578 = 84;
            D_00BF7579 = 28;
            D_00BF757A = 4;
            local_4i = local_1Ck->f02 * 144;
        } else if (local_1Ck->f02 >= 67) {
            local_4i = 0x900 - (local_1Ck->f02 - 67) * 288;
        } else {
            local_4i = 0x900;
        }
        if (local_1Ck->f02 >= 50 && !(local_1Ck->f02 % 3)) {
            local_Ch = D_00BF7518[local_1Ck->f1C];
            if (local_Ch != 255) {
                local_8g = func_005BFA10(10);
                local_8g->f00 = local_Ch;
                local_8g->f10 = local_1Ck->f1C;
                local_1Ck->f1C++;
            }
        }
        if (local_1Ck->f02 >= 75) {
            local_4i = 0;
            local_1Ck->f00 = 0xffff;
            func_0073BF7B(48, 15);
            func_0073BF7B(392, 15);
            func_0073BF7B(250, 15);
        }
        D_00BF757C = local_4i;
        local_1Ck->f02++;
    }
}

/* @draft 0x004C20FF ff7 func_004C20FF */
void func_004C20FF(void)
{
    int unused_40b[8];
    S_004C20FF_m20 *local_20d;
    int unused_1Cp[2];
    S_005D1B14_8 *local_14n;
    int unused_10g[4];

    local_20d = (S_004C20FF_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_20d + 4), local_20d->f18, -576);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(4, D_00AF4F68);
    local_14n->f04 = 136;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    if (local_20d->f02 < 6) {
        local_14n->f0A = 0x1000 - local_20d->f02 * 682;
    } else if (local_20d->f02 >= 17) {
        local_14n->f0A = (local_20d->f02 - 17) * 409;
    } else {
        local_14n->f0A = 0;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20d->f02 >= 27) {
        local_20d->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_20d->f02 < 8) {
            local_20d->f18 -= local_20d->f1A;
        }
        local_20d->f02++;
    }
}

/* @draft 0x004C2265 ff7 func_004C2265 */
void func_004C2265(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004C2265_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_004C2265_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004C2265_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20g->f0C;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f10;
    local_10a = local_8h;
    local_Cj = local_20g->f14;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    func_00666D40();
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(7, D_00AF4F68));
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(8, D_00AF4F68));
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(9, D_00AF4F68));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(10, D_00AF4F68));
    local_14p = (S_004C2265_m14 *)func_00660AC0(0);
    local_14p->f00 = (int *)D_00821D88;
    local_14p->f04 = 40;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= 12) {
        local_14p->f0A -= (local_20g->f02 - 12) * 16;
    }
    D_00C10118 = func_004C24C3(local_14p, D_00BD27D8 + 112, 12, (int)D_00C10118);
    if (local_20g->f02 >= 20) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E >> 6;
        local_20g->f10 += local_20g->f12;
        if (local_20g->f02 < 9) {
            local_20g->f14 += local_20g->f16;
        }
        local_20g->f02++;
    }
}

/* @draft 0x004C24C3 ff7 func_004C24C3 */
S_0044246C_m50 *func_004C24C3(S_004C2265_m14 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_004C24C3_m48 *local_48j;
    int unused_44c;
    S_004C24C3_m40 *local_40i;
    int local_3Ci;
    S_004C24C3_m38 *local_38f;
    S_004C24C3_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_004C24C3_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_004C24C3_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_004C24C3_m40 *)func_00666D07();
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
    local_48j = (S_004C24C3_m48 *)local_40i;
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
    local_28b = (S_004C24C3_m28 *)local_48j;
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
    local_34 = (S_004C24C3_m34 *)local_28b;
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

/* @draft 0x004C2CCF ff7 func_004C2CCF */
void func_004C2CCF(void)
{
    S_004C2CCF_m4 *local_4i;

    local_4i = (S_004C2CCF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00822264 = local_4i->f02 * 32;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, -(local_4i->f18 >> 3));
    D_00822270 = func_00428470(1, D_0099F688);
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_00822260, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 7) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f06 += local_4i->f1A;
        local_4i->f1A -= local_4i->f1A >> 4;
        local_4i->f02++;
    }
}

/* @draft 0x004C2DBB ff7 func_004C2DBB */
void func_004C2DBB(void)
{
    S_004C2DBB_m1C *local_1Ck;
    S_004C2DBB_m18 *local_18g;
    int unused_14o[2];
    int local_Cg;
    S_004C2DBB_m8 *local_8g;
    int unused_4m;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_004C2DBB_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f1C < local_1Ck->f0A) {
            local_1Ck->f1C++;
        } else {
            if (!local_1Ck->f02) {
                local_8g = (S_004C2DBB_m8 *)(func_005BEBC0((int)func_004C3108) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_8g + 4) = *(Block8 *)D_00AF4EF8;
                local_8g->f0C = (local_1Ck->f04 - local_8g->f04) / 6;
                local_8g->f0E = (local_1Ck->f06 - local_8g->f06) / 6;
                local_8g->f10 = (local_1Ck->f08 - local_8g->f08) / 6;
                local_8g->f1C = local_1Ck->f18;
            }
            if (local_1Ck->f02 == 5) {
                local_Cg = local_1Ck->f18 * 700 / 0xa00;
                local_Cg += local_Cg >> 1;
                local_18g = (S_004C2DBB_m18 *)(func_005BEBC0((int)func_004C3977) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18g + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18g->f0C = rand() % 0x1000;
                local_18g->f0E = rand() % 240 + 300;
                local_18g->f18 = 0;
                local_18g->f1A = (local_Cg << 12) / 600 / 2;
                local_18g = (S_004C2DBB_m18 *)(func_005BEBC0((int)func_004C3B5F) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18g + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18g->f0C = rand() % 0x1000;
                local_18g->f0E = -(rand() % 240 + 300);
                local_18g->f18 = 0;
                local_18g->f1A = (local_Cg << 12) / 600 / 2;
                local_18g = (S_004C2DBB_m18 *)(func_005BEBC0((int)func_004C3D47) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18g + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18g->f1A = (local_Cg << 12) / 700 / 3;
                local_18g->f18 = local_18g->f1A;
                func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 250);
            }
            if (local_1Ck->f02 == 7) {
                local_18g = (S_004C2DBB_m18 *)(func_005BEBC0((int)func_004C36C7) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18g + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18g->f18 = local_1Ck->f18 * 0x500 / 0xa00;
                local_18g->f1C = local_1Ck->f0C;
            }
            if (local_1Ck->f02 >= local_1Ck->f0C * 3 + 20) {
                local_1Ck->f00 = 0xffff;
            }
            local_1Ck->f02++;
        }
    }
}

/* @draft 0x004C3108 ff7 func_004C3108 */
void func_004C3108(void)
{
    s16 local_34k;
    S_00663133_8 *local_30;
    S_00663133_8 *local_2Cl;
    S_004C3108_m28 *local_28f;
    S_00663133_8 *local_24d;
    P_009E5084 *local_20e;
    int local_1Ce;
    s16 local_18c[2];
    s16 local_14a;
    int local_10n;
    S_004C3108_mC *local_Cj;
    S_004C3108_m8 *local_8h;
    int local_4i;

    local_Cj = (S_004C3108_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00822208 = local_Cj->f1C;
    D_00822204 = D_00822208;
    D_00822200 = D_00822204;
    local_34k = (local_Cj->f1C << 12) / 0xa00;
    D_00822220 = local_34k;
    D_00822218 = D_00822220;
    D_00822210 = D_00822218;
    local_24d = (S_00663133_8 *)func_00660AC0(0);
    local_2Cl = (S_00663133_8 *)((int)local_24d + 30);
    local_30 = (S_00663133_8 *)((int)local_2Cl + 30);
    local_20e = (P_009E5084 *)((int)local_30 + 30);
    local_8h = (S_004C3108_m8 *)((int)local_20e + 8);
    local_18c[0] = -local_Cj->f0C;
    local_18c[1] = -local_Cj->f0E;
    local_14a = -local_Cj->f10;
    func_005D2B8F((P_00A76A1C *)(int)local_18c, (S_005D2B8F_C *)local_24d);
    local_24d->f12 = local_Cj->f04;
    local_24d->f16 = local_Cj->f06;
    local_24d->f1A = local_Cj->f08;
    func_00662E50((S_005D2B8F_C *)local_24d, (P_00A97BB4 *)&D_00822200);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_24d, (S_00660E0B_8 *)local_2Cl);
    func_00663133(local_2Cl);
    func_006631C7((S_00660E0B_8 *)local_2Cl);
    D_008221F0 = func_00688905(6, D_00AF4F68);
    D_00C10118 = func_005D1B14((S_005D1B14_8 *)&D_008221F0, D_00BD27D8 + 112, 12, D_00C10118);
    func_00662598((P_009E5084 *)&D_00AF4F70, (S_005D2B8F_C *)local_30);
    func_00661945((S_005D2B8F_C *)local_2Cl, (char *)local_30, (S_00660E0B_8 *)local_30);
    func_00663133(local_30);
    D_008221E0 = func_00688905(5, D_00AF4F68);
    D_00C10118 = func_005D1B14((S_005D1B14_8 *)&D_008221E0, D_00BD27D8 + 112, 12, D_00C10118);
    D_00822222 = local_Cj->f04;
    D_0082222A = local_Cj->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00822210, (S_00660E0B_8 *)local_2Cl);
    func_00663133(local_2Cl);
    func_006631C7((S_00660E0B_8 *)local_2Cl);
    if (D_0099F688) {
        D_00822230 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_00822230 = 0;
    }
    D_00C10118 = func_005D1B14((S_005D1B14_8 *)&D_00822230, D_00BD27D8 + 0x4078, 1, D_00C10118);
    if (!D_00DB2454) {
        func_00663133(local_24d);
        func_006631C7((S_00660E0B_8 *)local_24d);
        for (local_1Ce = 0; local_1Ce < 1; local_1Ce++) {
            local_4i = (local_1Ce << 12) + rand() % 0x1000;
            local_20e->f00 = func_00661FF8(local_4i) * 1000 >> 12;
            local_20e->f02 = func_00661FBD(local_4i) * 1000 >> 12;
            local_20e->f04 = rand() % 1000;
            func_0066298C(local_20e, (P_00A21A58 *)local_8h, (int *)(int)&local_10n);
            local_28f = (S_004C3108_m28 *)(func_005BEBC0((int)func_004C359B) * 32 + (int)&D_00BECDC8[0].f00);
            local_28f->f04 = local_8h->f00;
            local_28f->f06 = local_8h->f04;
            local_28f->f08 = local_8h->f08;
            local_20e->f04 = 0;
            func_0066189E(local_20e, (P_00A21A58 *)local_8h);
            local_28f->f0C = -local_8h->f00 / 3;
            local_28f->f0E = -local_8h->f04 / 3;
            local_28f->f10 = -local_8h->f08 / 3;
        }
        D_008221F8 ^= 0x80;
        D_00AF4F70 += 128;
        D_00AF4F72 += 256;
        D_00AF4F74 += 384;
        local_Cj->f02++;
        if (local_Cj->f02 >= 6) {
            local_Cj->f00 = 0xffff;
        }
        local_Cj->f04 += local_Cj->f0C;
        local_Cj->f06 += local_Cj->f0E;
        local_Cj->f08 += local_Cj->f10;
    }
}

/* @draft 0x004C359B ff7 func_004C359B */
void func_004C359B(void)
{
    S_00669EEE_m64 *local_14i;
    int local_10d;
    int local_Cf;
    S_004C359B_m8 *local_8f;
    int local_4i;

    local_8f = (S_004C359B_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i = (S_00669EEE_m64 *)func_00666D07();
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_10d = func_00667605((P_00A9D7E0 *)((int)local_8f + 4), (int)&local_4i, (int *)(int)&local_Cf);
    if (!(local_Cf & 0x60000)) {
        local_14i->f00 = local_14i->f00 & 0xffffff | 0x2000000;
        local_14i->f07 = 104;
        local_14i->f04 = 255;
        local_14i->f05 = rand() & 0xff;
        local_14i->f06 = 0;
        func_00669EEE(local_14i);
    }
    if (!D_00DB2454) {
        if (local_8f->f02 < 3) {
            local_8f->f04 += local_8f->f0C;
            local_8f->f06 += local_8f->f0E;
            local_8f->f08 += local_8f->f10;
        }
        local_8f->f02++;
        if (local_8f->f02 >= 5) {
            local_8f->f00 = 0xffff;
        }
    }
}

/* @draft 0x004C36C7 ff7 func_004C36C7 */
void func_004C36C7(void)
{
    S_004C36C7_m20 *local_20k;
    int local_1Cl;
    int local_18g;
    int unused_14o;
    int local_10c;
    int unused_Cl;
    S_004C36C7_m8 *local_8g;
    int local_4i;

    local_20k = (S_004C36C7_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = (S_004C36C7_m8 *)(local_20k->f1C * 0x600 + (int)D_00AF2AF8);
    D_00822250 = func_00688985(0, D_00AF4F68);
    D_00822254 = func_00688945(0, D_00AF4F68);
    for (local_4i = 0; local_4i < 64; local_4i++) {
        if (local_8g[local_4i].f00) {
            D_0082225C = local_8g[local_4i].f02;
            func_005D2AB4((P_009E5084 *)((int)local_8g + local_4i * 24 + 4), local_8g[local_4i].f16, -(local_8g[local_4i].f16 >> 3));
            D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00822250, D_00BD27D8 + 112, 12, D_00C10118);
            if (!D_00DB2454) {
                if (local_8g[local_4i].f02 >= 7) {
                    local_8g[local_4i].f00 = 0;
                }
                local_8g[local_4i].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_20k->f02 >= 16) {
            local_20k->f00 = 0xffff;
        }
        if (local_20k->f02 < 6) {
            local_18g = local_20k->f18;
            local_1Cl = local_18g * 2;
            for (local_4i = 0; local_4i < 2; local_4i++) {
                for (local_10c = 0; local_10c < 64 && local_8g[local_10c].f00; local_10c++) {
                }
                if (local_10c >= 64) {
                    break;
                }
                local_8g[local_10c].f00 = 1;
                local_8g[local_10c].f02 = 0;
                local_8g[local_10c].f04 = local_20k->f04 + (rand() % local_1Cl - local_18g);
                local_8g[local_10c].f06 = local_20k->f06 - rand() % local_18g;
                local_8g[local_10c].f08 = local_20k->f08 + (rand() % local_1Cl - local_18g);
                local_8g[local_10c].f16 = rand() % 0x800 + 0x2000;
            }
        }
        local_20k->f02++;
    }
}

/* @draft 0x004C3977 ff7 func_004C3977 */
void func_004C3977(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004C3977_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004C3977_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20g->f0C;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f18;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(1, D_00AF4F68);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= 8) {
        local_14p->f0A = 128 - (local_20g->f02 - 8) * 16;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20g->f02 >= 16) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E / 5;
        local_20g->f18 += local_20g->f1A;
        local_20g->f1A -= local_20g->f1A >> 2;
        local_20g->f02++;
    }
}

/* @draft 0x004C3B5F ff7 func_004C3B5F */
void func_004C3B5F(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004C3B5F_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004C3B5F_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20g->f0C;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f18;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(2, D_00AF4F68);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= 8) {
        local_14p->f0A = 128 - (local_20g->f02 - 8) * 16;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20g->f02 >= 16) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0C += local_20g->f0E;
        local_20g->f0E -= local_20g->f0E / 5;
        local_20g->f18 += local_20g->f1A;
        local_20g->f1A -= local_20g->f1A >> 2;
        local_20g->f02++;
    }
}

/* @draft 0x004C3D47 ff7 func_004C3D47 */
void func_004C3D47(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004C3D47_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004C3D47_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f18;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(3, D_00AF4F68);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_20g->f02 >= 4) {
        local_14p->f0A = (local_20g->f02 - 4) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20g->f02 >= 12) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f18 += local_20g->f1A;
        local_20g->f02++;
    }
}
