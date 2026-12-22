#include "game.h"

/* @draft 0x004F1D90 ff7 func_004F1D90 */
void func_004F1D90(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B3AF70) {
        local_E4o = 23;
        local_4i = (S_00428FFC_mC *)D_008318B8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/CLUB2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B3AF70, local_18e);
    }
}

/* @draft 0x004F1E20 ff7 func_004F1E20 */
void func_004F1E20(int arg0, int arg1)
{
    func_004F1D90();
    func_004F1E3A(arg0, arg1);
}

/* @draft 0x004F1E3A ff7 func_004F1E3A */
void func_004F1E3A(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00B3AF48 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B3AF18 = local_4i;
            }
        }
    }
    D_00B3AF4C = arg1;
    func_005BEBC0((int)func_004F1ECB);
}

/* @draft 0x004F1ECB ff7 func_004F1ECB */
void func_004F1ECB(void)
{
    s16 *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *local_Cb = 0xffff;
    func_005D2D70(D_00B3AF18, D_00BD2828[D_00B3AF18].f2B, (P_00BADF18 *)(int)&local_8);
    local_Cb = (s16 *)(func_005BEBC0((int)func_004F1F6F) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&local_8;
    func_004F291C();
    local_Cb = (s16 *)(func_005BEBC0((int)func_004F29C9) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&local_8;
}

/* @draft 0x004F1F6F ff7 func_004F1F6F */
void func_004F1F6F(void)
{
    S_004F1F6F_m5C *local_5Cm;
    int local_58[8];
    S_004F1F6F_m38 *local_38h;
    int local_34f;
    int local_30d;
    int local_2Ch;
    int unused_28m[2];
    int local_20c;
    int local_1Cd;
    int unused_18j[2];
    int local_10o;
    int local_Ck;
    int unused_8l[2];

    local_38h = (S_004F1F6F_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_38h->f02 == 2) {
            local_5Cm = (S_004F1F6F_m5C *)(func_005BEBC0((int)func_004F2240) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_5Cm + 4) = *(Block8 *)&D_00B3AF30;
            local_1Cd = D_00BD2828[D_00B3AF4C].f168 - D_00B3AF32;
            if (local_1Cd < 0) {
                local_1Cd *= -1;
            }
            local_5Cm->f0A = local_1Cd;
            local_5Cm->f0E = 0xfed4;
            local_5Cm->f18 = 0x2000;
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B3AF30), 469);
        }
        if (local_38h->f02 == 24) {
            local_5Cm = (S_004F1F6F_m5C *)(func_005BEBC0((int)func_004F2495) * 32 + (int)&D_00BECDC8[0].f00);
            local_5Cm->f06 = 0xfef6;
            local_5Cm->f0E = 33;
            local_5Cm->f14 = 0;
            func_005BFF63(32, 64, 470);
        }
        if (local_38h->f02 == 72) {
            func_005D2D70(D_00B3AF18, D_00BD2828[D_00B3AF18].f2B, (P_00BADF18 *)((int)local_38h + 4));
            local_34f = local_38h->f04 - D_00BE3808;
            local_30d = 0;
            local_2Ch = local_38h->f08 - D_00BE380C;
            local_1Cd = func_00663370((P_00A21A58 *)(int)&local_34f, (P_00A21A58 *)(int)&local_34f);
            local_1Cd = func_006631F6(local_1Cd) / 12;
            local_20c = func_005D31B0((P_00A97BB4 *)D_00831AE8, (P_00A97BB4 *)(int)&local_34f, (P_00A21A58 *)(int)&local_10o);
            func_005D3261(local_20c, (S_005D3261_C *)(int)local_58, (S_005D3261_10 *)(int)&local_10o);
            func_00661763((S_005D2B8F_C *)(int)local_58, (P_00A21A58 *)D_00831AE8, (S_00661763_10 *)(int)&local_34f);
            if (local_Ck < 0) {
                local_20c *= -1;
            }
            local_5Cm = (S_004F1F6F_m5C *)(func_005BEBC0((int)func_004F26D0) * 32 + (int)&D_00BECDC8[0].f00);
            local_5Cm->f04 = D_00BE3808;
            local_5Cm->f06 = local_38h->f06;
            local_5Cm->f08 = D_00BE380C;
            local_5Cm->f0C = local_1Cd * local_34f >> 12;
            local_5Cm->f0E = 0;
            local_5Cm->f10 = local_1Cd * local_2Ch >> 12;
            local_5Cm->f14 = local_20c;
            local_5Cm->f18 = 0x2666;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_38h + 4)), 471);
        }
        if (local_38h->f02 >= 90) {
            local_38h->f00 = 0xffff;
        }
        local_38h->f02++;
    }
}

/* @draft 0x004F2240 ff7 func_004F2240 */
void func_004F2240(void)
{
    S_004F2240_m78 *local_78h;
    s16 local_74j[2];
    s16 local_70;
    s16 local_6Ck[2];
    s16 local_68e;
    int unused_64p;
    int local_60c;
    int local_5Cg[8];
    int local_3Ch[4];
    int local_2Ce[2];
    int local_24c[2];
    s16 local_1Cc[2];
    s16 local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_78h = (S_004F2240_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_78h->f02 <= 8) {
        local_60c = local_78h->f02 * 128;
    } else {
        local_60c = 0x400;
    }
    local_1Cc[0] = 0;
    local_1Cc[1] = D_00B3AF36;
    local_18a = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_3Ch);
    func_005D3261(-local_60c, (S_005D3261_C *)(int)local_5Cg, (S_005D3261_10 *)D_00831AF8);
    func_00661BF4((S_005D2B8F_C *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_5Cg);
    local_6Ck[0] = 0;
    local_6Ck[1] = local_78h->f0A;
    local_68e = 0;
    func_006617FF((S_005D2B8F_C *)(int)local_5Cg, (P_009E5084 *)(int)local_6Ck, (P_00BADF18 *)(int)local_6Ck);
    local_74j[0] = 0;
    local_74j[1] = 0;
    local_70 = 0x800;
    func_0066239E((P_00B3F1F0 *)(int)local_74j, (S_00663133_8 *)(int)local_3Ch);
    func_00661BF4((S_005D2B8F_C *)(int)local_5Cg, (S_00660E0B_8 *)(int)local_3Ch);
    *(int *)((char *)local_2Ce + 2) = local_78h->f04 + local_6Ck[0];
    *(int *)((char *)local_2Ce + 6) = local_78h->f06 + local_6Ck[1];
    *(int *)((char *)local_24c + 2) = local_78h->f08 + local_68e;
    local_8i = local_78h->f18;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ch, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_3Ch);
    func_00663133((S_00663133_8 *)(int)local_3Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ch);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(0, D_00B3AF70);
    local_14n->f04 = 0;
    local_14n->f08 = 0;
    local_14n->f0A = 128;
    local_14n->f0C = 32;
    local_14n->f0E = 0;
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_78h->f02 >= 18) {
        local_78h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_78h->f02 >= 8) {
            local_78h->f06 += local_78h->f0E;
            local_78h->f0E += local_78h->f0E / 6;
        }
        local_78h->f02++;
    }
}

/* @draft 0x004F2495 ff7 func_004F2495 */
void func_004F2495(void)
{
    S_004F2495_m78 *local_78i;
    s16 local_74g[2];
    s16 local_70h;
    int unused_6Cd[3];
    int local_60c;
    int local_5Cg[8];
    int local_3Ce[4];
    int local_2Cf[2];
    int local_24a[2];
    s16 local_1Ca[2];
    s16 local_18o;
    S_005D1B14_8 *local_14;
    int unused_10g[4];

    local_78i = (S_004F2495_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74g[0] = 0x400;
    local_74g[1] = 0;
    local_70h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_74g, (S_00663133_8 *)(int)local_3Ce);
    *(int *)((char *)local_2Cf + 2) = 0;
    *(int *)((char *)local_2Cf + 6) = local_78i->f06 - 40;
    *(int *)((char *)local_24a + 2) = 896;
    local_1Ca[0] = 0;
    local_1Ca[1] = local_78i->f14;
    local_18o = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ca, (S_00663133_8 *)(int)local_5Cg);
    func_00661BF4((S_005D2B8F_C *)(int)local_5Cg, (S_00660E0B_8 *)(int)local_3Ce);
    func_00663133((S_00663133_8 *)(int)local_3Ce);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ce);
    local_14 = (S_005D1B14_8 *)func_00660AC0(0);
    local_14->f00 = func_00688905(0, D_00B3AF70);
    local_14->f04 = 0;
    local_14->f08 = 0;
    local_14->f0A = 128;
    local_14->f0C = 32;
    local_14->f0E = 0;
    D_00C10118 = func_005D1B14(local_14, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_78i->f02 >= 48) {
        local_78i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_78i->f02 < 8) {
            local_78i->f06 += local_78i->f0E;
            local_78i->f0E -= local_78i->f0E >> 5;
            if (local_78i->f0E < 2) {
                local_78i->f0E = 1;
            }
        } else if (local_78i->f02 < 40) {
            local_60c = (local_78i->f02 - 8) * 128;
            local_78i->f06 = func_00661FF8(local_60c) * 24 >> 12;
            if (local_78i->f02 >= 22 && local_78i->f02 < 34) {
                local_78i->f14 -= 170;
            }
        } else {
            local_78i->f06 += local_78i->f0E;
            local_78i->f0E += local_78i->f0E >> 2;
        }
        local_78i->f02++;
    }
}

/* @draft 0x004F26D0 ff7 func_004F26D0 */
void func_004F26D0(void)
{
    S_004F26D0_m78 *local_78i;
    s16 local_74g[2];
    s16 local_70h;
    int unused_6Cd[3];
    int local_60f;
    int unused_5Cb[8];
    int local_3Ch[4];
    int local_2Ce[2];
    int local_24c[2];
    int unused_1Co[2];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_78i = (S_004F26D0_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74g[0] = 0;
    local_74g[1] = local_78i->f14;
    local_70h = 0x800;
    func_0066239E((P_00B3F1F0 *)(int)local_74g, (S_00663133_8 *)(int)local_3Ch);
    *(int *)((char *)local_2Ce + 2) = local_78i->f04;
    *(int *)((char *)local_2Ce + 6) = local_78i->f06;
    *(int *)((char *)local_24c + 2) = local_78i->f08;
    local_8h = local_78i->f18;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ch, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_3Ch);
    func_00663133((S_00663133_8 *)(int)local_3Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ch);
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(0, D_00B3AF70);
    local_14a->f04 = 0;
    local_14a->f08 = 0;
    local_14a->f0A = 128;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    if (local_78i->f02 >= 12) {
        local_14a->f04 = 8;
        local_14a->f0A = 128 - (local_78i->f02 - 12) * 16;
    }
    D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_78i->f02 >= 20) {
        local_78i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_78i->f02 == 10) {
            local_60f = func_005C0035((P_009E5084 *)((int)local_78i + 4));
            if (local_60f > 64) {
                func_00438BA6(D_00B3AF18, 280);
            } else {
                func_00438BA6(D_00B3AF18, 24);
            }
            func_005BFF63(32, local_60f, 472);
        }
        local_78i->f04 += local_78i->f0C;
        local_78i->f08 += local_78i->f10;
        local_78i->f0C += local_78i->f0C >> 4;
        local_78i->f10 += local_78i->f10 >> 4;
        local_78i->f02++;
    }
}

/* @draft 0x004F291C ff7 func_004F291C */
void func_004F291C(void)
{
    int local_28g[8];
    s16 local_8[2];
    s16 local_4i;

    func_005D2D70(D_00B3AF4C, D_00BD2828[D_00B3AF4C].f35, (P_00BADF18 *)&D_00B3AF30);
    D_00B3AF32 -= 224;
    D_00B3AF36 = D_00BD2828[D_00B3AF4C].f160;
    local_8[0] = 0;
    local_8[1] = D_00B3AF36;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8, (S_00663133_8 *)(int)local_28g);
    func_00661763((S_005D2B8F_C *)(int)local_28g, (P_00A21A58 *)D_00831AE8, (S_00661763_10 *)D_00B3AF38);
    func_00661763((S_005D2B8F_C *)(int)local_28g, (P_00A21A58 *)D_00831AF8, (S_00661763_10 *)D_00B3AF20);
}

/* @draft 0x004F29C9 ff7 func_004F29C9 */
void func_004F29C9(void)
{
    S_004F29C9_m8 *local_8a;
    s16 local_4i;

    local_8a = (S_004F29C9_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8a->f02 == 90) {
            func_004F2AD8(D_00B3AF18, D_00B3AF4C);
        }
        if (local_8a->f02 < 78) {
            local_4i = 0;
        } else if (local_8a->f02 < 90) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = (local_8a->f02 - 78) * 341;
        } else if (local_8a->f02 >= 142) {
            local_4i = 0x1000 - (local_8a->f02 - 142) * 512;
        } else {
            local_4i = 0x1000;
        }
        if (local_8a->f02 >= 150) {
            local_4i = 0;
            local_8a->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_8a->f02++;
    }
}

/* @draft 0x004F2AD8 ff7 func_004F2AD8 */
void func_004F2AD8(int arg0, int arg1)
{
    S_004F2AD8_m10 *local_10g;
    int local_Cg;
    int unused_8l[2];

    local_10g = (S_004F2AD8_m10 *)(func_005BEBC0((int)func_004F2BA5) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_10g + 4));
    local_Cg = D_00BD2828[arg0].f12 + 672;
    if (local_Cg > 0x76c) {
        local_Cg = 0x76c;
    }
    local_10g->f1C = local_Cg;
    func_005D2D70(arg1, D_00BD2828[arg1].f35, (P_00BADF18 *)&D_00B3AF30);
    D_00B3AF32 -= 504;
    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_10g + 4)), 473);
}

/* @draft 0x004F2BA5 ff7 func_004F2BA5 */
void func_004F2BA5(void)
{
    S_004F2BA5_m40 *local_40k;
    S_004F2BA5_m3C *local_3Ck;
    int unused_38b;
    int local_34f;
    int local_30d;
    int local_2Ch;
    int local_28b;
    int local_24c;
    int unused_20k;
    int local_1Ca;
    int local_18o;
    int local_14;
    int local_10m[4];

    local_40k = (S_004F2BA5_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_2Ch = D_00BE3808 - (D_00B3AF30 + local_40k->f04 >> 1);
    local_28b = 0;
    local_24c = D_00BE380C - (D_00B3AF34 + local_40k->f08 >> 1);
    func_00663370((P_00A21A58 *)(int)&local_2Ch, (P_00A21A58 *)(int)&local_2Ch);
    local_14 = func_005D31B0((P_00A97BB4 *)D_00831AD8, (P_00A97BB4 *)(int)&local_2Ch, (P_00A21A58 *)(int)local_10m);
    func_005D3261(local_14, (S_005D3261_C *)D_00B3AF50, (S_005D3261_10 *)(int)local_10m);
    if (D_00DB2454) {
    } else {
        if (!local_40k->f02) {
            local_3Ck = (S_004F2BA5_m3C *)(func_005BEBC0((int)func_004F410F) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_3Ck + 4) = *(Block8 *)&D_00B3AF30;
            local_3Ck->f14 = 0;
            local_3Ck->f16 = rand() % 72 + 64;
            local_3Ck->f18 = 0;
            local_3Ck->f1A = rand() % 58 + 44;
            local_3Ck->f1C = 0x5b6;
        }
        if (!local_40k->f02) {
            local_3Ck = (S_004F2BA5_m3C *)(func_005BEBC0((int)func_004F3F20) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_3Ck + 4) = *(Block8 *)&D_00B3AF30;
            local_3Ck->f14 = 224;
            local_3Ck->f16 = -(rand() % 30 + 24);
            local_3Ck->f18 = 0xff9c;
            local_3Ck->f1A = rand() % 20 + 12;
            local_3Ck->f1C = 0x560;
        }
        if (!local_40k->f02) {
            local_3Ck = (S_004F2BA5_m3C *)(func_005BEBC0((int)func_004F3D40) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_3Ck + 4) = *(Block8 *)&D_00B3AF30;
            local_3Ck->f14 = 18;
            local_3Ck->f16 = -(rand() % 40 + 36);
            local_3Ck->f18 = 36;
            local_3Ck->f1A = rand() % 32 + 22;
            local_3Ck->f1C = 0x53b;
        }
        if (local_40k->f02 == 6) {
            local_18o = local_40k->f1C;
            local_1Ca = local_18o * 2;
            for (local_14 = 0; local_14 < 5; local_14++) {
                local_3Ck = (S_004F2BA5_m3C *)(func_005BEBC0((int)func_004F374D) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_3Ck + 4) = *(Block8 *)&D_00B3AF30;
                *(Block8 *)((char *)local_3Ck + 12) = *(Block8 *)((char *)local_40k + 4);
                local_3Ck->f0C += rand() % local_1Ca - local_18o;
                local_3Ck->f0E = 0;
                local_3Ck->f10 += rand() % local_1Ca - local_18o;
            }
            for (local_14 = 0; local_14 < 5; local_14++) {
                local_3Ck = (S_004F2BA5_m3C *)(func_005BEBC0((int)func_004F39DE) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_3Ck + 4) = *(Block8 *)&D_00B3AF30;
                *(Block8 *)((char *)local_3Ck + 12) = *(Block8 *)((char *)local_40k + 4);
                local_3Ck->f0C += rand() % local_1Ca - local_18o;
                local_3Ck->f0E = 0;
                local_3Ck->f10 += rand() % local_1Ca - local_18o;
            }
        }
        if (local_40k->f02 >= 10 && local_40k->f02 <= 49) {
            local_1Ca = local_40k->f1C;
            local_18o = local_1Ca >> 1;
            local_30d = 0xc80;
            for (local_14 = 0; local_14 < 1; local_14++) {
                local_3Ck = (S_004F2BA5_m3C *)(func_005BEBC0((int)func_004F3C6F) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_3Ck + 4) = *(Block8 *)((char *)local_40k + 4);
                local_3Ck->f04 += rand() % local_1Ca - local_18o;
                local_3Ck->f06 += rand() % local_1Ca - local_18o;
                local_3Ck->f08 += rand() % local_1Ca - local_18o;
                local_34f = rand() % 0xe00 + 0xa00;
                local_3Ck->f1C = local_30d * local_34f >> 12;
            }
        }
        if (local_40k->f02 >= 14 && (local_40k->f02 <= 39 && local_40k->f02 & 1)) {
            local_14 = rand() % 4 + 12;
            local_18o = local_40k->f1C / 3 * 2;
            local_1Ca = local_18o * 2;
            local_3Ck = (S_004F2BA5_m3C *)(func_005BEBC0((int)func_004F326D) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_3Ck + 4) = *(Block8 *)&D_00B3AF30;
            local_3Ck->f0A = local_14;
            *(Block8 *)((char *)local_3Ck + 12) = *(Block8 *)((char *)local_40k + 4);
            local_3Ck->f0C += rand() % local_1Ca - local_18o;
            local_3Ck->f0E = 0;
            local_3Ck->f10 += rand() % local_1Ca - local_18o;
            local_3Ck->f0C = (local_3Ck->f0C - local_3Ck->f04) / local_14;
            local_3Ck->f0E = (local_3Ck->f0E - local_3Ck->f06) / local_14;
            local_3Ck->f10 = (local_3Ck->f10 - local_3Ck->f08) / local_14;
            local_3Ck->f12 = rand() % 6;
            local_3Ck->f18 = 0;
            local_3Ck->f14 = 0;
            local_3Ck->f16 = rand() % 96 + 48;
            local_3Ck->f1A = local_3Ck->f16 >> 1;
            local_30d = rand() % 0xe00 + 0xa00;
            local_34f = local_30d * 0x6e4 >> 12;
            local_3Ck->f1C = local_34f >> 1;
            local_3Ck->f1E = (local_34f >> 1) / local_14;
        }
        if (local_40k->f02 == 55) {
            func_005C00C8(D_00B3AF18);
        }
        if (local_40k->f02 >= 60) {
            local_40k->f00 = 0xffff;
        }
        local_40k->f02++;
    }
}

/* @draft 0x004F326D ff7 func_004F326D */
void func_004F326D(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_004F326D_m24 *local_24g;
    S_004F326D_m20 *local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_004F326D_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = local_24g->f14;
    local_1Ch[1] = 0;
    local_18c = local_24g->f18;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
    *(int *)((char *)local_34h + 2) = local_24g->f04;
    *(int *)((char *)local_34h + 6) = local_24g->f06;
    *(int *)((char *)local_2Cl + 2) = local_24g->f08;
    local_8h = local_24g->f1C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
    func_00663133((S_00663133_8 *)(int)local_44j);
    func_006631C7((S_00660E0B_8 *)(int)local_44j);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(D_00831A88[local_24g->f12], D_00B3AF70);
    local_14p->f04 = 0;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_24g->f02 >= local_24g->f0A + 4 || local_24g->f06 >= -120) {
        local_20d = (S_004F326D_m20 *)(func_005BEBC0((int)func_004F3578) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_20d + 4) = *(Block8 *)((char *)local_24g + 4);
        local_20d->f06 = 0;
        local_20d->f14 = local_24g->f14;
        local_20d->f16 = rand() % 68 + 78;
        local_20d->f1C = local_24g->f1C + rand() % 512 + 256;
        local_20d->f1E = local_24g->f1C * 2;
        local_24g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_24g->f04 += local_24g->f0C;
        local_24g->f06 += local_24g->f0E;
        local_24g->f08 += local_24g->f10;
        local_24g->f0C -= local_24g->f0C >> 6;
        local_24g->f0E -= local_24g->f0E >> 6;
        local_24g->f10 -= local_24g->f10 >> 6;
        local_24g->f14 += local_24g->f16;
        local_24g->f18 += local_24g->f1A;
        local_24g->f1C += local_24g->f1E;
        local_24g->f1E += local_24g->f1E >> 6;
        local_24g->f02++;
    }
}

/* @draft 0x004F3578 ff7 func_004F3578 */
void func_004F3578(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004F3578_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004F3578_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20g->f14;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f1C;
    local_10a = local_8h;
    local_Cj = local_20g->f1E;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(3, D_00B3AF70);
    local_14p->f04 = 40;
    local_14p->f08 = 0;
    local_14p->f0A = 128 - local_20g->f02 * 12;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20g->f02 >= 10) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f14 += local_20g->f16;
        local_20g->f16 -= local_20g->f16 >> 3;
        local_20g->f1C += local_20g->f1C >> 3;
        local_20g->f1E -= local_20g->f1E >> 3;
        local_20g->f02++;
    }
}

/* @draft 0x004F374D ff7 func_004F374D */
void func_004F374D(void)
{
    int local_8Ck[4];
    int local_7Cm[2];
    int local_74g[2];
    S_004F374D_m6C *local_6Ck;
    int local_68e;
    int local_64f;
    int local_60f;
    int unused_5Cb[2];
    int local_54d;
    int local_50a;
    s16 local_4C[2];
    s16 local_48o;
    int local_44[8];
    int local_24a[4];
    int local_14n;
    int local_10o;
    int local_Ck;
    int unused_8l;
    u8 local_4i;

    local_6Ck = (S_004F374D_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4C[0] = 0;
    local_4C[1] = 0;
    local_48o = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_4C, (S_00663133_8 *)(int)local_8Ck);
    *(int *)((char *)local_7Cm + 2) = local_6Ck->f04;
    *(int *)((char *)local_7Cm + 6) = local_6Ck->f06;
    *(int *)((char *)local_74g + 2) = local_6Ck->f08;
    func_00661BF4((S_005D2B8F_C *)D_00B3AF50, (S_00660E0B_8 *)(int)local_8Ck);
    local_68e = local_6Ck->f0C - local_6Ck->f04;
    local_64f = local_6Ck->f0E - local_6Ck->f06;
    local_60f = local_6Ck->f10 - local_6Ck->f08;
    local_50a = func_00663370((P_00A21A58 *)(int)&local_68e, (P_00A21A58 *)(int)&local_68e);
    local_50a = func_006631F6(local_50a);
    local_54d = func_005D31B0((P_00A97BB4 *)D_00831AC8, (P_00A97BB4 *)(int)&local_68e, (P_00A21A58 *)(int)local_24a);
    func_005D3261(local_54d, (S_005D3261_C *)(int)local_44, (S_005D3261_10 *)(int)local_24a);
    func_00661BF4((S_005D2B8F_C *)(int)local_44, (S_00660E0B_8 *)(int)local_8Ck);
    local_Ck = 0x2000;
    local_14n = local_Ck;
    local_10o = (local_50a << 12) / 0x780;
    if (local_10o > 0x7fff) {
        local_10o = 0x7fff;
    }
    func_00662E50((S_005D2B8F_C *)(int)local_8Ck, (P_00A97BB4 *)(int)&local_14n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_8Ck, (S_00660E0B_8 *)(int)local_8Ck);
    func_00663133((S_00663133_8 *)(int)local_8Ck);
    func_006631C7((S_00660E0B_8 *)(int)local_8Ck);
    if (local_6Ck->f02 < 12) {
        D_00831B14 = local_6Ck->f02;
    } else {
        D_00831B14 = (local_6Ck->f02 - 12) % 4 + 12;
    }
    if (local_6Ck->f02 >= 36) {
        local_4i = 128 - (local_6Ck->f02 - 36) * 10;
    } else {
        local_4i = 128;
    }
    D_00831B12 = local_4i;
    D_00831B11 = D_00831B12;
    D_00831B10 = D_00831B11;
    D_00831B08 = func_00688985(1, D_00B3AF70);
    D_00831B0C = func_00688945(1, D_00B3AF70);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00831B08, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_6Ck->f02 >= 48) {
        local_6Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_6Ck->f02++;
    }
}

/* @draft 0x004F39DE ff7 func_004F39DE */
void func_004F39DE(void)
{
    int local_8Ck[4];
    int local_7Cm[2];
    int local_74g[2];
    S_004F39DE_m6C *local_6Ck;
    int local_68e;
    int local_64f;
    int local_60f;
    int unused_5Cb[2];
    int local_54d;
    int local_50a;
    s16 local_4C[2];
    s16 local_48o;
    int local_44[8];
    int local_24a[4];
    int local_14n;
    int local_10o;
    int local_Ck;
    int unused_8l;
    u8 local_4i;

    local_6Ck = (S_004F39DE_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4C[0] = 0;
    local_4C[1] = 0;
    local_48o = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_4C, (S_00663133_8 *)(int)local_8Ck);
    *(int *)((char *)local_7Cm + 2) = local_6Ck->f04;
    *(int *)((char *)local_7Cm + 6) = local_6Ck->f06;
    *(int *)((char *)local_74g + 2) = local_6Ck->f08;
    func_00661BF4((S_005D2B8F_C *)D_00B3AF50, (S_00660E0B_8 *)(int)local_8Ck);
    local_68e = local_6Ck->f0C - local_6Ck->f04;
    local_64f = local_6Ck->f0E - local_6Ck->f06;
    local_60f = local_6Ck->f10 - local_6Ck->f08;
    local_50a = func_00663370((P_00A21A58 *)(int)&local_68e, (P_00A21A58 *)(int)&local_68e);
    local_50a = func_006631F6(local_50a);
    local_54d = func_005D31B0((P_00A97BB4 *)D_00831AC8, (P_00A97BB4 *)(int)&local_68e, (P_00A21A58 *)(int)local_24a);
    func_005D3261(local_54d, (S_005D3261_C *)(int)local_44, (S_005D3261_10 *)(int)local_24a);
    func_00661BF4((S_005D2B8F_C *)(int)local_44, (S_00660E0B_8 *)(int)local_8Ck);
    local_Ck = 0x2000;
    local_14n = local_Ck;
    local_10o = (local_50a << 12) / 0x780;
    if (local_10o > 0x7fff) {
        local_10o = 0x7fff;
    }
    func_00662E50((S_005D2B8F_C *)(int)local_8Ck, (P_00A97BB4 *)(int)&local_14n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_8Ck, (S_00660E0B_8 *)(int)local_8Ck);
    func_00663133((S_00663133_8 *)(int)local_8Ck);
    func_006631C7((S_00660E0B_8 *)(int)local_8Ck);
    if (local_6Ck->f02 < 4) {
        D_00831B24 = local_6Ck->f02;
    } else {
        D_00831B24 = (local_6Ck->f02 - 4) % 4 + 4;
    }
    if (local_6Ck->f02 >= 36) {
        local_4i = 128 - (local_6Ck->f02 - 36) * 10;
    } else {
        local_4i = 128;
    }
    D_00831B22 = local_4i;
    D_00831B21 = D_00831B22;
    D_00831B20 = D_00831B21;
    D_00831B18 = func_00688985(2, D_00B3AF70);
    D_00831B1C = func_00688945(2, D_00B3AF70);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00831B18, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_6Ck->f02 >= 48) {
        local_6Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_6Ck->f02++;
    }
}

/* @draft 0x004F3C6F ff7 func_004F3C6F */
void func_004F3C6F(void)
{
    S_004F3C6F_m10 *local_10e;
    int unused_Cp[3];

    local_10e = (S_004F3C6F_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00831B34 = local_10e->f02;
    func_005D2AB4((P_009E5084 *)((int)local_10e + 4), local_10e->f1C, -(local_10e->f1C >> 4));
    D_00831B28 = func_00688985(22, D_00B3AF70);
    D_00831B2C = func_00428470(3, D_0099F688);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00831B28, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_10e->f02 >= 3) {
        local_10e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_10e->f02++;
    }
}

/* @draft 0x004F3D40 ff7 func_004F3D40 */
void func_004F3D40(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004F3D40_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004F3D40_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = local_20g->f14;
    local_1Ch[1] = local_20g->f18;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f1C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(11, D_00B3AF70);
    local_14p->f04 = 168;
    local_14p->f08 = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_20g->f02 < 8) {
        local_14p->f0A = 0x1000 - local_20g->f02 * 512;
    } else if (local_20g->f02 >= 46) {
        local_14p->f0A = (local_20g->f02 - 46) * 512;
    } else {
        local_14p->f0A = 0;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20g->f02 >= 54) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f14 += local_20g->f16;
        local_20g->f18 += local_20g->f1A;
        local_20g->f02++;
    }
}

/* @draft 0x004F3F20 ff7 func_004F3F20 */
void func_004F3F20(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_004F3F20_m24 *local_24g;
    int local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_004F3F20_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = local_24g->f14;
    local_1Ch[1] = 0;
    local_18c = local_24g->f18;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
    *(int *)((char *)local_34h + 2) = local_24g->f04;
    *(int *)((char *)local_34h + 6) = local_24g->f06;
    *(int *)((char *)local_2Cl + 2) = local_24g->f08;
    local_8h = local_24g->f1C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
    func_00663133((S_00663133_8 *)(int)local_44j);
    func_006631C7((S_00660E0B_8 *)(int)local_44j);
    local_20d = local_24g->f02 % 10;
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(D_00831AA0[local_20d], D_00B3AF70);
    local_14p->f04 = 40;
    local_14p->f08 = 0;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_24g->f02 < 8) {
        local_14p->f0A = local_24g->f02 * 24;
    } else if (local_24g->f02 >= 46) {
        local_14p->f0A = 192 - (local_24g->f02 - 46) * 24;
    } else {
        local_14p->f0A = 192;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_24g->f02 >= 54) {
        local_24g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_24g->f14 += local_24g->f16;
        local_24g->f18 += local_24g->f1A;
        local_24g->f02++;
    }
}

/* @draft 0x004F410F ff7 func_004F410F */
void func_004F410F(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_004F410F_m24 *local_24g;
    int local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_004F410F_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = local_24g->f14;
    local_1Ch[1] = 0;
    local_18c = local_24g->f18;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
    *(int *)((char *)local_34h + 2) = local_24g->f04;
    *(int *)((char *)local_34h + 6) = local_24g->f06;
    *(int *)((char *)local_2Cl + 2) = local_24g->f08;
    local_8h = local_24g->f1C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
    func_00663133((S_00663133_8 *)(int)local_44j);
    func_006631C7((S_00660E0B_8 *)(int)local_44j);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(4, D_00B3AF70);
    local_14p->f04 = 40;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    local_20d = local_24g->f02 % 6;
    if (local_20d < 3) {
        local_14p->f0A = local_20d * 42;
    } else {
        local_14p->f0A = 128 - (local_20d - 3) * 42;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_24g->f02 >= 54) {
        local_24g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_24g->f14 += local_24g->f16;
        local_24g->f18 += local_24g->f1A;
        local_24g->f02++;
    }
}
