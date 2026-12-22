#include "game.h"

/* @draft 0x00576EB0 ff7 func_00576EB0 */
void func_00576EB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B9C770) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_008A2A58;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/sflea", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B9C770, local_18e);
    }
}

/* @draft 0x00576F40 ff7 func_00576F40 */
void func_00576F40(int arg0, int arg1)
{
    func_00576EB0();
    func_00576F5A(arg0, arg1);
}

/* @draft 0x00576F5A ff7 func_00576F5A */
void func_00576F5A(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B9C710 = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_00576FFE);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    D_00B9C717 = 0;
}

/* @draft 0x00576FFE ff7 func_00576FFE */
void func_00576FFE(void)
{
    S_00576FFE_m18 *local_18;
    int unused_14a;
    int local_10e;
    int local_Cg;
    u8 local_8g[4];
    s16 local_4i;

    if (D_00B9C717) {
        func_00662E1F(D_00B9C714, D_00B9C715, D_00B9C716);
        local_8g[2] = 0;
        local_8g[1] = local_8g[2];
        local_8g[0] = local_8g[1];
        func_0066BCF7((S_0066BCF7_8 *)(int)local_8g, D_00B9C718, (P_00A76A28 *)(int)local_8g);
        D_00B9C717 = 1;
        func_005773EE(local_8g[0], local_8g[1], local_8g[2]);
        D_00BEE214 |= 7;
    } else {
        D_00BEE214 &= 0xf8;
    }
    if (D_00DB2454) {
    } else {
        local_18 = (S_00576FFE_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_18->f02) {
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                D_00B9C720[local_Cg].f00 = D_00BD2828[local_Cg].f14;
                D_00B9C720[local_Cg].f02 = D_00BD2828[local_Cg].f24;
                D_00B9C720[local_Cg].f04 = D_00BD2828[local_Cg].f28;
                D_00B9C720[local_Cg].f05 = D_00BD2828[local_Cg].f29;
                D_00B9C720[local_Cg].f06 = D_00BD2828[local_Cg].f2A;
                D_00BD2828[local_Cg].f25 |= 1;
                D_00BD2828[local_Cg].f14 = 0;
                D_00BD2828[local_Cg].f2A = 0;
                D_00BD2828[local_Cg].f29 = 0;
                D_00BD2828[local_Cg].f28 = 0;
            }
        }
        if (local_18->f02 < 8) {
            local_10e = local_18->f02 * 512;
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                D_00BD2828[local_Cg].f14 = local_10e;
            }
        } else if (local_18->f02 >= 85) {
            local_10e = 0x1000 - (local_18->f02 - 85) * 512;
            if (local_10e < 0) {
                local_10e = 0;
            }
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                D_00BD2828[local_Cg].f14 = local_10e;
            }
        }
        if (local_18->f02 < 8) {
            local_4i = local_18->f02 * 512;
            if (local_4i > 0x1000) {
                local_4i = 0x1000;
            }
        } else if (local_18->f02 >= 85) {
            local_4i = 0x1000 - (local_18->f02 - 85) * 512;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0x1000;
        }
        if (local_18->f02 == 8) {
            func_005BEBC0((int)func_0057756F);
        }
        if (local_18->f02 >= 93) {
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                D_00BD2828[local_Cg].f25 &= 0xfe;
                D_00BD2828[local_Cg].f14 = D_00B9C720[local_Cg].f00;
                D_00BD2828[local_Cg].f24 = D_00B9C720[local_Cg].f02;
                D_00BD2828[local_Cg].f28 = D_00B9C720[local_Cg].f04;
                D_00BD2828[local_Cg].f29 = D_00B9C720[local_Cg].f05;
                D_00BD2828[local_Cg].f2A = D_00B9C720[local_Cg].f06;
            }
            local_4i = 0;
            local_18->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_18->f02++;
    }
}

/* @draft 0x005773EE ff7 func_005773EE */
void func_005773EE(u8 arg0, u8 arg1, u8 arg2)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    S_005773EE_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_005773EE_mC *)func_00666D07();
    local_18f = 30;
    local_8g = 0;
    local_10c = 319;
    local_1Ck = 0x60000;
    local_4i = arg0 | arg1 * 256 | arg2 << 16;
    for (local_14d = 0; local_14d < local_18f; local_14d++) {
        *(int *)((char *)local_Ch + 16) = local_8g;
        *(int *)((char *)local_Ch + 20) = local_10c;
        local_8g += local_1Ck;
        local_10c += local_1Ck;
        *(int *)((char *)local_Ch + 8) = local_8g;
        *(int *)((char *)local_Ch + 12) = local_10c;
        local_Ch->f04 = local_4i;
        local_Ch->f00 = local_Ch->f00 & 0xffffff | 0x5000000;
        *(u8 *)((char *)local_Ch + 7) = 40;
        func_006669F7(0.99999f, 1.0f);
        local_Ch->f10 <<= 1;
        local_Ch->f12 <<= 1;
        local_Ch->f0C <<= 1;
        local_Ch->f0E <<= 1;
        local_Ch->f08 <<= 1;
        local_Ch->f0A <<= 1;
        local_Ch->f14 <<= 1;
        local_Ch->f16 <<= 1;
        func_00669EEE((S_00669EEE_m64 *)local_Ch);
    }
    D_00C10118 = (S_0044246C_m50 *)local_Ch;
}

/* @draft 0x0057756F ff7 func_0057756F */
void func_0057756F(void)
{
    S_0057756F_m8 *local_8a;
    S_0057756F_m4 *local_4i;

    local_8a = (S_0057756F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_0057756F_m8 *)(func_005BEBC0((int)func_00577B7E) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B9C710, D_00BD2828[D_00B9C710].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_8a->f0C = 0;
    local_8a->f14 = D_00BD2828[D_00B9C710].f12 + 512;
    if (local_8a->f14 > 0x76c) {
        local_8a->f14 = 0x76c;
    }
    local_8a->f06 = -local_8a->f14;
    local_4i = (S_0057756F_m4 *)(func_005BEBC0((int)func_00577684) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
    local_4i->f14 = local_8a->f14 * 2;
    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_8a + 4)), 372);
}

/* @draft 0x00577684 ff7 func_00577684 */
void func_00577684(void)
{
    S_00577684_mC *local_Cb;
    S_00577684_m8 *local_8;
    S_00577684_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8 = (S_00577684_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_8->f02 == 44) {
            local_4i = (S_00577684_m4 *)(func_005BEBC0((int)func_0057792D) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8 + 4);
            local_4i->f06 = 0;
            local_4i->f14 = 0;
            local_4i->f16 = (local_8->f14 << 12) / 288 / 24;
            local_Cb = (S_00577684_mC *)(func_005BEBC0((int)func_005777BF) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            local_Cb->f06 = -(local_8->f14 >> 1);
            local_Cb->f0C = 0;
            local_Cb->f12 = local_8->f14 >> 3;
            local_Cb->f14 = 0;
            local_Cb->f16 = (local_8->f14 << 12) / 384 / 24;
            local_8->f00 = 0xffff;
        }
        local_8->f02++;
    }
}

/* @draft 0x005777BF ff7 func_005777BF */
void func_005777BF(void)
{
    int unused_44b[8];
    S_005777BF_m24 *local_24e;
    int unused_20k[7];
    u8 local_4i;

    local_24e = (S_005777BF_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_24e + 4), local_24e->f14, -local_24e->f12);
    local_4i = 128;
    if (local_24e->f02 >= 22) {
        local_4i -= (local_24e->f02 - 22) * 16;
    }
    D_008A2AF2 = local_4i;
    D_008A2AF1 = D_008A2AF2;
    D_008A2AF0 = D_008A2AF1;
    D_008A2AF4 = local_24e->f0C;
    D_008A2AE8 = func_00688985(2, D_00B9C770);
    D_008A2AEC = func_00688945(2, D_00B9C770);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A2AE8, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_24e->f02 >= 30) {
        local_24e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_24e->f14 += local_24e->f16;
        if (local_24e->f14 < 0) {
            local_24e->f14 = 0x7000;
        }
        if (local_24e->f02 > 4) {
            local_24e->f0C++;
        }
        if (local_24e->f0C > 15) {
            local_24e->f0C = 15;
        }
        local_24e->f02++;
    }
}

/* @draft 0x0057792D ff7 func_0057792D */
void func_0057792D(void)
{
    s16 local_70i[2];
    s16 local_6C;
    int local_68g;
    S_0057792D_m64 *local_64;
    s16 local_60h[2];
    s16 local_5Ch;
    s16 local_58e[2];
    s16 local_54f;
    s16 local_50c[2];
    s16 local_4Cf;
    S_0057792D_m48 *local_48d;
    s16 local_44a[2];
    s16 local_40c;
    int local_3Cf[4];
    int local_2Cc[2];
    int local_24a[2];
    P_00824EA0 *local_1Cd;
    int local_18n;
    int local_14o;
    int local_10o;
    int local_Ck;
    int unused_8l;
    int local_4i;

    local_64 = (S_0057792D_m64 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_70i[0] = 0x400;
    local_70i[1] = 0;
    local_6C = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_70i, (S_00663133_8 *)(int)local_3Cf);
    *(int *)((char *)local_2Cc + 2) = local_64->f04;
    *(int *)((char *)local_2Cc + 6) = local_64->f06;
    *(int *)((char *)local_24a + 2) = local_64->f08;
    local_Ck = local_64->f14;
    local_10o = local_Ck;
    local_14o = local_10o;
    func_00662E50((S_005D2B8F_C *)(int)local_3Cf, (P_00A97BB4 *)(int)&local_14o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Cf, (S_00660E0B_8 *)(int)local_3Cf);
    func_00663133((S_00663133_8 *)(int)local_3Cf);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cf);
    local_48d = (S_0057792D_m48 *)func_00666D07();
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(0, D_00B9C770));
    local_44a[0] = 0xfee0;
    local_44a[1] = 0xfee0;
    local_40c = 0;
    local_50c[0] = 288;
    local_50c[1] = 0xfee0;
    local_4Cf = 0;
    local_58e[0] = 0xfee0;
    local_58e[1] = 288;
    local_54f = 0;
    local_60h[0] = 288;
    local_60h[1] = 288;
    local_5Ch = 0;
    local_4i = 128;
    if (local_64->f02 >= 22) {
        local_4i -= (local_64->f02 - 22) * 16;
    }
    local_4i = local_4i | local_4i * 256 | local_4i << 16;
    local_1Cd = func_0066767F((P_00A2AB88 *)(int)local_44a, (S_006672BF_C *)(int)local_50c, (S_006672BF_10 *)(int)local_58e, (S_006672BF_14 *)(int)local_60h, (int)&local_18n, (int *)(int)&local_68g);
    local_48d->f00 = local_48d->f00 & 0xffffff | 0x9000000;
    *(u8 *)((char *)local_48d + 7) = 44;
    local_48d->f04 = local_4i | 0x2e000000;
    local_48d->f16 = 79;
    local_48d->f0E = 0x7908;
    local_48d->f0C = 0x8000;
    local_48d->f14 = 0x8080;
    local_48d->f1C = 0xff00;
    local_48d->f24 = 0xff80;
    func_00669EEE((S_00669EEE_m64 *)local_48d);
    D_00C10118 = (S_0044246C_m50 *)local_48d;
    if (local_64->f02 >= 30) {
        local_64->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_64->f14 += local_64->f16;
        if (local_64->f14 < 0) {
            local_64->f14 = 0x7000;
        }
        local_64->f02++;
    }
}

/* @draft 0x00577B7E ff7 func_00577B7E */
void func_00577B7E(void)
{
    int local_50j[8];
    S_00577B7E_m30 *local_30;
    S_00577B7E_m2C *local_2Cl;
    s16 local_28f[2];
    s16 local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    S_00577B7E_m14 *local_14a;
    s16 local_10n[2];
    s16 local_Cj;
    S_004FAA1C_m14 *local_8h;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_30 = (S_00577B7E_m30 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_30->f0C < 18) {
            local_14a = (S_00577B7E_m14 *)(func_005BEBC0((int)func_005782E8) * 32 + (int)&D_00BECDC8[0].f00);
            local_10n[0] = D_008A2B28[local_30->f0C];
            local_10n[1] = D_008A2B88[local_30->f0C];
            local_Cj = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_10n, (S_00663133_8 *)(int)local_50j);
            local_28f[0] = 0x1450;
            local_28f[1] = 0;
            local_24d = 0;
            func_006617FF((S_005D2B8F_C *)(int)local_50j, (P_009E5084 *)(int)local_28f, (P_00BADF18 *)(int)local_28f);
            local_28f[0] += local_30->f04;
            local_28f[1] += local_30->f06;
            local_24d += local_30->f08;
            *(Block8 *)((char *)local_14a + 4) = *(Block8 *)local_28f;
            local_14a->f0C = (local_30->f04 - local_28f[0]) / 8;
            local_14a->f0E = (local_30->f06 - local_28f[1]) / 8;
            local_14a->f10 = (local_30->f08 - local_24d) / 8;
            local_14a->f14 = -(local_30->f14 >> 2);
            local_14a->f18 = 0;
            local_30->f0C++;
        }
        if (local_30->f02 > 24 && local_30->f02 < 37) {
            local_1Ce = 0xa28;
            local_20e = local_1Ce >> 1;
            for (local_18c = 0; local_18c < 2; local_18c++) {
                local_2Cl = (S_00577B7E_m2C *)(func_005BEBC0((int)func_0057821F) * 32 + (int)&D_00BECDC8[0].f00);
                local_2Cl->f04 = local_30->f04 + rand() % local_1Ce - local_20e;
                local_2Cl->f06 = local_30->f06 + rand() % local_1Ce - local_20e;
                local_2Cl->f08 = local_30->f08 + rand() % local_1Ce - local_20e;
            }
        }
        if (local_30->f0C < 62 && local_30->f02 > 45) {
            for (local_18c = 0; local_18c < 4; local_18c++) {
                local_20e = local_30->f0C - 18;
                local_14a = (S_00577B7E_m14 *)(func_005BEBC0((int)func_005782E8) * 32 + (int)&D_00BECDC8[0].f00);
                local_10n[0] = D_008A2B28[local_20e];
                local_10n[1] = D_008A2B88[local_20e];
                local_Cj = 0;
                func_0066239E((P_00B3F1F0 *)(int)local_10n, (S_00663133_8 *)(int)local_50j);
                local_28f[0] = 0x1450;
                local_28f[1] = 0;
                local_24d = 0;
                func_006617FF((S_005D2B8F_C *)(int)local_50j, (P_009E5084 *)(int)local_28f, (P_00BADF18 *)(int)local_28f);
                local_28f[0] += local_30->f04;
                local_28f[1] += local_30->f06;
                local_24d += local_30->f08;
                *(Block8 *)((char *)local_14a + 4) = *(Block8 *)((char *)local_30 + 4);
                local_14a->f0C = (local_28f[0] - local_30->f04) / 21;
                local_14a->f0E = (local_28f[1] - local_30->f06) / 21;
                local_14a->f10 = (local_24d - local_30->f08) / 21;
                local_14a->f14 = 0;
                local_14a->f16 = rand() % 0x1c00 + 0x400;
                local_14a->f18 = 1;
                local_30->f0C++;
            }
            for (local_18c = 0; local_18c < 4; local_18c++) {
                local_14a = (S_00577B7E_m14 *)(func_005BEBC0((int)func_005782E8) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ce = rand() % 0x1000;
                local_20e = rand() % 0x1000;
                local_10n[0] = local_1Ce;
                local_10n[1] = local_20e;
                local_Cj = 0;
                func_0066239E((P_00B3F1F0 *)(int)local_10n, (S_00663133_8 *)(int)local_50j);
                local_28f[0] = 0x1450;
                local_28f[1] = 0;
                local_24d = 0;
                func_006617FF((S_005D2B8F_C *)(int)local_50j, (P_009E5084 *)(int)local_28f, (P_00BADF18 *)(int)local_28f);
                local_28f[0] += local_30->f04;
                local_28f[1] += local_30->f06;
                local_24d += local_30->f08;
                *(Block8 *)((char *)local_14a + 4) = *(Block8 *)((char *)local_30 + 4);
                local_14a->f0C = (local_28f[0] - local_30->f04) / 21;
                local_14a->f0E = (local_28f[1] - local_30->f06) / 21;
                local_14a->f10 = (local_24d - local_30->f08) / 21;
                local_14a->f14 = 0;
                local_14a->f16 = rand() % 0x1c00 + 0x400;
                local_14a->f18 = 1;
            }
        }
        if (local_30->f02 == 24) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_30 + 4)), 373);
        } else if (local_30->f02 == 45) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_30 + 4)), 374);
        }
        if (local_30->f02 < 10) {
            D_00B9C716 = 255;
            D_00B9C715 = D_00B9C716;
            D_00B9C714 = D_00B9C715;
            D_00B9C717 = 1;
            local_4i = local_30->f02 * 409;
        } else if (local_30->f02 >= 71) {
            local_4i = 0x1000 - (local_30->f02 - 71) * 682;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0x1000;
        }
        if (local_30->f02 == 65) {
            if (D_00BF7620 & 1 << D_00B9C710) {
                local_8h = func_005BFA10(6);
            } else {
                local_8h = func_005BFA10(9);
            }
            local_8h->f00 = D_00B9C710;
        }
        if (local_30->f02 >= 77) {
            D_00B9C717 = 0;
            local_30->f00 = 0xffff;
        }
        D_00B9C718 = local_4i;
        local_30->f02++;
    }
}

/* @draft 0x0057821F ff7 func_0057821F */
void func_0057821F(void)
{
    S_0057821F_m4 *local_4i;

    local_4i = (S_0057821F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_008A2B14 = D_008A2AD0[local_4i->f02];
    D_008A2B08 = func_00688985(1, D_00B9C770);
    D_008A2B0C = func_00688945(1, D_00B9C770);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A2B08, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 11) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* @draft 0x005782E8 ff7 func_005782E8 */
void func_005782E8(void)
{
    S_005782E8_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_10i = (S_005782E8_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_10i->f18) {
        local_8e = local_10i->f16;
        D_008A2B24 = 7 - (local_10i->f02 >> 1);
        local_Cd = 14;
        local_4i = 128;
        if (local_10i->f02 >= 8) {
            local_4i -= (local_10i->f02 - 8) * 21;
        }
        D_008A2B22 = local_4i;
        D_008A2B21 = D_008A2B22;
        D_008A2B20 = D_008A2B21;
    } else {
        local_8e = 0x2000 - local_10i->f02 * 512;
        D_008A2B24 = local_10i->f02;
        local_Cd = 7;
    }
    func_005D2AB4((P_009E5084 *)((int)local_10i + 4), local_8e, local_10i->f14);
    D_008A2B18 = func_00688985(1, D_00B9C770);
    D_008A2B1C = func_00688945(1, D_00B9C770);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A2B18, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_10i->f02 >= local_Cd) {
        local_10i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_10i->f04 += local_10i->f0C;
        local_10i->f06 += local_10i->f0E;
        local_10i->f08 += local_10i->f10;
        local_10i->f02++;
    }
}
