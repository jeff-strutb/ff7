#include "game.h"

/* @draft 0x004ECDE0 ff7 func_004ECDE0 */
void func_004ECDE0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B3A810) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_008315A0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/joker2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B3A810, local_18e);
    }
}

/* @draft 0x004ECE70 ff7 func_004ECE70 */
void func_004ECE70(int arg0, int arg1)
{
    func_004ECDE0();
    func_004ECE8A(arg0, arg1);
}

/* @draft 0x004ECE8A ff7 func_004ECE8A */
void func_004ECE8A(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00B3A808 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B3A7D8 = local_4i;
            }
        }
    }
    D_00B3A80C = arg1;
    func_005BEBC0((int)func_004ECF1B);
}

/* @draft 0x004ECF1B ff7 func_004ECF1B */
void func_004ECF1B(void)
{
    s16 *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *local_Cb = 0xffff;
    func_005D2D70(D_00B3A7D8, D_00BD2828[D_00B3A7D8].f2B, (P_00BADF18 *)(int)&local_8);
    local_Cb = (s16 *)(func_005BEBC0((int)func_004ECFBF) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&local_8;
    func_004ED96C();
    local_Cb = (s16 *)(func_005BEBC0((int)func_004EDA19) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&local_8;
}

/* @draft 0x004ECFBF ff7 func_004ECFBF */
void func_004ECFBF(void)
{
    S_004ECFBF_m5C *local_5Cm;
    int local_58[8];
    S_004ECFBF_m38 *local_38h;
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

    local_38h = (S_004ECFBF_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_38h->f02 == 2) {
            local_5Cm = (S_004ECFBF_m5C *)(func_005BEBC0((int)func_004ED290) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_5Cm + 4) = *(Block8 *)D_00B3A7F0;
            local_1Cd = D_00BD2828[D_00B3A80C].f168 - D_00B3A7F2;
            if (local_1Cd < 0) {
                local_1Cd *= -1;
            }
            local_5Cm->f0A = local_1Cd;
            local_5Cm->f0E = 0xfed4;
            local_5Cm->f18 = 0x2000;
            func_005BFF63(32, func_005C0035((P_009E5084 *)D_00B3A7F0), 469);
        }
        if (local_38h->f02 == 24) {
            local_5Cm = (S_004ECFBF_m5C *)(func_005BEBC0((int)func_004ED4E5) * 32 + (int)&D_00BECDC8[0].f00);
            local_5Cm->f06 = 0xfef6;
            local_5Cm->f0E = 33;
            local_5Cm->f14 = 0;
            func_005BFF63(32, 64, 470);
        }
        if (local_38h->f02 == 72) {
            func_005D2D70(D_00B3A7D8, D_00BD2828[D_00B3A7D8].f2B, (P_00BADF18 *)((int)local_38h + 4));
            local_34f = local_38h->f04 - D_00BE3808;
            local_30d = 0;
            local_2Ch = local_38h->f08 - D_00BE380C;
            local_1Cd = func_00663370((P_00A21A58 *)(int)&local_34f, (P_00A21A58 *)(int)&local_34f);
            local_1Cd = func_006631F6(local_1Cd) / 12;
            local_20c = func_005D31B0((P_00A97BB4 *)D_00831608, (P_00A97BB4 *)(int)&local_34f, (P_00A21A58 *)(int)&local_10o);
            func_005D3261(local_20c, (S_005D3261_C *)(int)local_58, (S_005D3261_10 *)(int)&local_10o);
            func_00661763((S_005D2B8F_C *)(int)local_58, (P_00A21A58 *)D_00831608, (S_00661763_10 *)(int)&local_34f);
            if (local_Ck < 0) {
                local_20c *= -1;
            }
            local_5Cm = (S_004ECFBF_m5C *)(func_005BEBC0((int)func_004ED720) * 32 + (int)&D_00BECDC8[0].f00);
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

/* @draft 0x004ED290 ff7 func_004ED290 */
void func_004ED290(void)
{
    S_004ED290_m78 *local_78h;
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

    local_78h = (S_004ED290_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_78h->f02 <= 8) {
        local_60c = local_78h->f02 * 128;
    } else {
        local_60c = 0x400;
    }
    local_1Cc[0] = 0;
    local_1Cc[1] = D_00B3A7F6;
    local_18a = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_3Ch);
    func_005D3261(-local_60c, (S_005D3261_C *)(int)local_5Cg, (S_005D3261_10 *)D_00831618);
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
    local_14n->f00 = func_00688905(0, D_00B3A810);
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

/* @draft 0x004ED4E5 ff7 func_004ED4E5 */
void func_004ED4E5(void)
{
    S_004ED4E5_m78 *local_78i;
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

    local_78i = (S_004ED4E5_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    local_14->f00 = func_00688905(0, D_00B3A810);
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

/* @draft 0x004ED720 ff7 func_004ED720 */
void func_004ED720(void)
{
    S_004ED720_m78 *local_78i;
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

    local_78i = (S_004ED720_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    local_14a->f00 = func_00688905(0, D_00B3A810);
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
                func_00438BA6(D_00B3A7D8, 280);
            } else {
                func_00438BA6(D_00B3A7D8, 24);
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

/* @draft 0x004ED96C ff7 func_004ED96C */
void func_004ED96C(void)
{
    int local_28g[8];
    s16 local_8[2];
    s16 local_4i;

    func_005D2D70(D_00B3A80C, D_00BD2828[D_00B3A80C].f35, (P_00BADF18 *)D_00B3A7F0);
    D_00B3A7F2 -= 224;
    D_00B3A7F6 = D_00BD2828[D_00B3A80C].f160;
    local_8[0] = 0;
    local_8[1] = D_00B3A7F6;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8, (S_00663133_8 *)(int)local_28g);
    func_00661763((S_005D2B8F_C *)(int)local_28g, (P_00A21A58 *)D_00831608, (S_00661763_10 *)D_00B3A7F8);
    func_00661763((S_005D2B8F_C *)(int)local_28g, (P_00A21A58 *)D_00831618, (S_00661763_10 *)D_00B3A7E0);
}

/* @draft 0x004EDA19 ff7 func_004EDA19 */
void func_004EDA19(void)
{
    S_004EDA19_m4 *local_4i;

    local_4i = (S_004EDA19_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 90) {
            func_004EDA7D(D_00B3A7D8, D_00B3A80C);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004EDA7D ff7 func_004EDA7D */
void func_004EDA7D(int arg0, int arg1)
{
    func_004EDAAE(arg0, arg1);
    func_005BFF63(32, func_005C00A2(D_00B3A808), 87);
}

/* @draft 0x004EDAAE ff7 func_004EDAAE */
void func_004EDAAE(int arg0, int arg1)
{
    S_004EDAAE_m10 *local_10i;
    S_004EDAAE_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (S_004EDAAE_m10 *)(func_005BEBC0((int)func_004EDF6E) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_10i + 4));
    local_10i->f0C = 0;
    local_10i->f0E = D_00BD2828[arg0].f160;
    local_4i = D_00BD2828[arg0].f12 + 256;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_10i->f10 = local_4i;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_8e = local_4i << 12;
    local_10i->f14 = 0;
    local_10i->f1A = local_8e / 1000;
    local_10i->f16 = local_10i->f1A;
    local_10i->f16 = local_10i->f16 / 4;
    local_10i->f1A = local_10i->f1A / 10;
    local_10i->f1C = arg0;
    local_Cd = (S_004EDAAE_mC *)(func_005BEBC0((int)func_004EE1A6) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = 0;
    local_Cd->f0E = local_10i->f0E;
    local_Cd->f12 = local_4i * 200 / 1000;
    local_Cd->f10 = local_10i->f10 + local_Cd->f12;
    local_Cd->f12 = local_Cd->f12 / 10;
    local_Cd->f14 = 0;
    local_Cd->f1A = local_8e / 0x460;
    local_Cd->f16 = local_Cd->f1A;
    local_Cd->f16 = local_Cd->f16 / 8;
    local_Cd->f1A = local_Cd->f1A / 10;
    local_Cd = (S_004EDAAE_mC *)(func_005BEBC0((int)func_004EE403) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = 0x800;
    local_Cd->f0E = local_10i->f0E;
    local_Cd->f12 = local_4i * 264 / 1000;
    local_Cd->f10 = local_10i->f10 + local_Cd->f12;
    local_Cd->f12 = local_Cd->f12 / 10;
    local_Cd->f1A = local_8e / 1000;
    local_Cd->f14 = local_Cd->f1A;
    local_Cd->f16 = local_Cd->f14 / 8;
    local_Cd->f14 <<= 1;
    local_Cd->f18 = local_Cd->f14;
    local_Cd->f1A = local_Cd->f1A / 10;
    local_Cd = (S_004EDAAE_mC *)(func_005BEBC0((int)func_004EE1A6) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = 0;
    local_Cd->f0E = local_10i->f0E;
    local_Cd->f12 = local_4i * 200 / 1000;
    local_Cd->f10 = local_10i->f10 - local_Cd->f12;
    local_Cd->f12 = local_Cd->f12 / 10;
    local_Cd->f14 = 0;
    local_Cd->f1A = local_8e / 0x460;
    local_Cd->f16 = local_Cd->f1A;
    local_Cd->f16 = local_Cd->f16 / 8;
    local_Cd->f1A = local_Cd->f1A / 10;
    local_Cd = (S_004EDAAE_mC *)(func_005BEBC0((int)func_004EE403) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = 0x800;
    local_Cd->f0E = local_10i->f0E;
    local_Cd->f12 = local_4i * 264 / 1000;
    local_Cd->f10 = local_10i->f10 - local_Cd->f12;
    local_Cd->f12 = local_Cd->f12 / 10;
    local_Cd->f1A = local_8e / 1000;
    local_Cd->f14 = local_Cd->f1A;
    local_Cd->f16 = local_Cd->f14 / 8;
    local_Cd->f14 <<= 1;
    local_Cd->f18 = local_Cd->f14;
    local_Cd->f1A = local_Cd->f1A / 10;
}

/* @draft 0x004EDF6E ff7 func_004EDF6E */
void func_004EDF6E(void)
{
    s16 local_74i[2];
    s16 local_70j;
    S_004EDF6E_m6C *local_6Cj;
    s16 local_68h[2];
    s16 local_64e;
    int unused_60p;
    int local_5Cf[8];
    int local_3Ch[4];
    int local_2Ch[1];
    int local_28b[2];
    int unused_20m;
    s16 local_1Cc[2];
    s16 local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_6Cj = (S_004EDF6E_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74i[0] = 0;
    local_74i[1] = local_6Cj->f0E;
    local_70j = local_6Cj->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_74i, (S_00663133_8 *)(int)local_3Ch);
    local_1Cc[0] = 0;
    local_1Cc[1] = local_6Cj->f0E;
    local_18a = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_5Cf);
    local_68h[0] = 0;
    local_68h[1] = 0;
    local_64e = -local_6Cj->f10;
    func_006616C7((S_005D2B8F_C *)(int)local_5Cf, (P_009E5084 *)(int)local_68h, (S_006616C7_10 *)(int)(char *)((char *)local_2Ch + 2));
    *(int *)((char *)local_2Ch + 2) += local_6Cj->f04;
    *(int *)((char *)local_28b + 2) += local_6Cj->f06;
    *(int *)((char *)local_28b + 6) += local_6Cj->f08;
    local_8i = local_6Cj->f14;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ch, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_3Ch);
    func_00663133((S_00663133_8 *)(int)local_3Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ch);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(3, D_00B3A810);
    local_14n->f04 = 128;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_6Cj->f02 >= 35) {
        local_6Cj->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_6Cj->f02 == 25) {
            func_005C00C8(local_6Cj->f1C);
        }
        if (local_6Cj->f02 < 4) {
            local_6Cj->f14 += local_6Cj->f16;
        }
        if (local_6Cj->f02 >= 25) {
            local_6Cj->f0C += 128;
            local_6Cj->f14 -= local_6Cj->f1A;
        }
        local_6Cj->f02++;
    }
}

/* @draft 0x004EE1A6 ff7 func_004EE1A6 */
void func_004EE1A6(void)
{
    s16 local_78h[2];
    s16 local_74j;
    S_004EE1A6_m70 *local_70;
    s16 local_6Ck[2];
    s16 local_68e;
    int unused_64p;
    int local_60c[8];
    int local_40e[4];
    int local_30e[1];
    int local_2Ce[2];
    int unused_24m[2];
    s16 local_1Cc[2];
    s16 local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_70 = (S_004EE1A6_m70 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_70->f02 < 3) {
        if (!D_00DB2454) {
            local_70->f02++;
        }
    } else {
        local_78h[0] = 0;
        local_78h[1] = local_70->f0E;
        local_74j = local_70->f0C;
        func_0066239E((P_00B3F1F0 *)(int)local_78h, (S_00663133_8 *)(int)local_40e);
        local_1Cc[0] = 0;
        local_1Cc[1] = local_70->f0E;
        local_18a = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_60c);
        local_6Ck[0] = 0;
        local_6Ck[1] = 0;
        local_68e = -local_70->f10;
        func_006616C7((S_005D2B8F_C *)(int)local_60c, (P_009E5084 *)(int)local_6Ck, (S_006616C7_10 *)(int)(char *)((char *)local_30e + 2));
        *(int *)((char *)local_30e + 2) += local_70->f04;
        *(int *)((char *)local_2Ce + 2) += local_70->f06;
        *(int *)((char *)local_2Ce + 6) += local_70->f08;
        local_8i = local_70->f14;
        local_Ck = local_8i;
        local_10o = local_Ck;
        func_00662E50((S_005D2B8F_C *)(int)local_40e, (P_00A97BB4 *)(int)&local_10o);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40e, (S_00660E0B_8 *)(int)local_40e);
        func_00663133((S_00663133_8 *)(int)local_40e);
        func_006631C7((S_00660E0B_8 *)(int)local_40e);
        local_14n = (S_005D1B14_8 *)func_00660AC0(0);
        local_14n->f00 = func_00688905(4, D_00B3A810);
        local_14n->f04 = 40;
        local_14n->f08 = 0;
        local_14n->f0A = 128;
        local_14n->f0C = 32;
        local_14n->f0E = 0;
        D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
        if (local_70->f02 >= 35) {
            local_70->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            if (local_70->f02 < 11) {
                local_70->f14 += local_70->f16;
            }
            if (local_70->f02 >= 25) {
                local_70->f0C += 128;
                local_70->f14 -= local_70->f1A;
                local_70->f10 -= local_70->f12;
            }
            local_70->f02++;
        }
    }
}

/* @draft 0x004EE403 ff7 func_004EE403 */
void func_004EE403(void)
{
    s16 local_80i[2];
    s16 local_7Cm;
    S_004EE403_m78 *local_78f;
    s16 local_74h[2];
    s16 local_70h;
    int unused_6Cd;
    int local_68f;
    int local_64c;
    int local_60d[8];
    int local_40e[4];
    int local_30b[1];
    int local_2Cf[2];
    int unused_24l[2];
    s16 local_1Cd[2];
    s16 local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_78f = (S_004EE403_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_78f->f02 < 15) {
        if (!D_00DB2454) {
            local_78f->f02++;
        }
    } else {
        local_80i[0] = 0;
        local_80i[1] = local_78f->f0E;
        local_7Cm = local_78f->f0C;
        func_0066239E((P_00B3F1F0 *)(int)local_80i, (S_00663133_8 *)(int)local_40e);
        local_1Cd[0] = 0;
        local_1Cd[1] = local_78f->f0E;
        local_18a = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_1Cd, (S_00663133_8 *)(int)local_60d);
        local_74h[0] = 0;
        local_74h[1] = 0;
        local_70h = -local_78f->f10;
        func_006616C7((S_005D2B8F_C *)(int)local_60d, (P_009E5084 *)(int)local_74h, (S_006616C7_10 *)(int)(char *)((char *)local_30b + 2));
        *(int *)((char *)local_30b + 2) += local_78f->f04;
        *(int *)((char *)local_2Cf + 2) += local_78f->f06;
        *(int *)((char *)local_2Cf + 6) += local_78f->f08;
        local_8i = local_78f->f14;
        local_Ck = local_8i;
        local_10o = local_Ck;
        func_00662E50((S_005D2B8F_C *)(int)local_40e, (P_00A97BB4 *)(int)&local_10o);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40e, (S_00660E0B_8 *)(int)local_60d);
        func_00663133((S_00663133_8 *)(int)local_60d);
        func_006631C7((S_00660E0B_8 *)(int)local_60d);
        local_14n = (S_005D1B14_8 *)func_00660AC0(0);
        local_14n->f00 = func_00688905(1, D_00B3A810);
        local_14n->f04 = 160;
        local_14n->f08 = 0;
        local_14n->f0A = 0;
        local_14n->f0C = 0;
        local_14n->f0E = 0;
        D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
        local_14n->f04 = 168;
        local_14n->f00 = func_00688905(2, D_00B3A810);
        for (local_64c = 0; local_64c < 4; local_64c++) {
            local_68f = D_00831628[local_64c] + (local_78f->f02 - 15) * 256;
            if (local_68f < 0x800 || local_68f >= 0x1000) {
                continue;
            }
            local_7Cm = local_68f;
            func_0066239E((P_00B3F1F0 *)(int)local_80i, (S_00663133_8 *)(int)local_40e);
            local_68f = local_10o + local_78f->f16;
            local_68f = local_68f > local_78f->f18 ? local_78f->f18 : local_68f;
            local_8i = local_68f;
            local_Ck = local_8i;
            local_10o = local_Ck;
            func_00662E50((S_005D2B8F_C *)(int)local_40e, (P_00A97BB4 *)(int)&local_10o);
            func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40e, (S_00660E0B_8 *)(int)local_60d);
            func_00663133((S_00663133_8 *)(int)local_60d);
            func_006631C7((S_00660E0B_8 *)(int)local_60d);
            func_00662E1F(0, 0, 0);
            local_14n->f0A = D_00831630[local_64c];
            D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
        }
        if (local_78f->f02 >= 35) {
            local_78f->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            if (local_78f->f02 < 23) {
                local_78f->f0C += 256;
                local_78f->f14 -= local_78f->f16;
            }
            if (local_78f->f02 >= 25) {
                local_78f->f0C += 128;
                local_78f->f14 -= local_78f->f1A;
                local_78f->f10 -= local_78f->f12;
            }
            local_78f->f02++;
        }
    }
}
