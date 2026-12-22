#include "game.h"

/* @draft 0x004F8A40 ff7 func_004F8A40 */
void func_004F8A40(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B3B498) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_0084DC48;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SPADE1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B3B498, local_18e);
    }
}

/* @draft 0x004F8AD0 ff7 func_004F8AD0 */
void func_004F8AD0(int arg0, int arg1)
{
    func_004F8AE5(arg0, arg1);
}

/* @draft 0x004F8AE5 ff7 func_004F8AE5 */
void func_004F8AE5(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_004F8A40();
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    D_00B3B490 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B3B460 = local_4i;
            }
        }
    }
    D_00B3B494 = arg1;
    func_005BEBC0((int)func_004F8B85);
}

/* @draft 0x004F8B85 ff7 func_004F8B85 */
void func_004F8B85(void)
{
    s16 *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *local_Cb = 0xffff;
    func_005D2D70(D_00B3B460, D_00BD2828[D_00B3B460].f2B, (P_00BADF18 *)(int)&local_8);
    local_Cb = (s16 *)(func_005BEBC0((int)func_004F8C29) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&local_8;
    func_004F95D6();
    local_Cb = (s16 *)(func_005BEBC0((int)func_004F9683) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&local_8;
}

/* @draft 0x004F8C29 ff7 func_004F8C29 */
void func_004F8C29(void)
{
    S_004F8C29_m5C *local_5Cm;
    int local_58[8];
    S_004F8C29_m38 *local_38h;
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

    local_38h = (S_004F8C29_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_38h->f02 == 2) {
            local_5Cm = (S_004F8C29_m5C *)(func_005BEBC0((int)func_004F8EFA) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_5Cm + 4) = *(Block8 *)D_00B3B478;
            local_1Cd = D_00BD2828[D_00B3B494].f168 - D_00B3B47A;
            if (local_1Cd < 0) {
                local_1Cd *= -1;
            }
            local_5Cm->f0A = local_1Cd;
            local_5Cm->f0E = 0xfed4;
            local_5Cm->f18 = 0x2000;
            func_005BFF63(32, func_005C0035((P_009E5084 *)D_00B3B478), 469);
        }
        if (local_38h->f02 == 24) {
            local_5Cm = (S_004F8C29_m5C *)(func_005BEBC0((int)func_004F914F) * 32 + (int)&D_00BECDC8[0].f00);
            local_5Cm->f06 = 0xfef6;
            local_5Cm->f0E = 33;
            local_5Cm->f14 = 0;
            func_005BFF63(32, 64, 470);
        }
        if (local_38h->f02 == 72) {
            func_005D2D70(D_00B3B460, D_00BD2828[D_00B3B460].f2B, (P_00BADF18 *)((int)local_38h + 4));
            local_34f = local_38h->f04 - D_00BE3808;
            local_30d = 0;
            local_2Ch = local_38h->f08 - D_00BE380C;
            local_1Cd = func_00663370((P_00A21A58 *)(int)&local_34f, (P_00A21A58 *)(int)&local_34f);
            local_1Cd = func_006631F6(local_1Cd) / 12;
            local_20c = func_005D31B0((P_00A97BB4 *)D_0084DC60, (P_00A97BB4 *)(int)&local_34f, (P_00A21A58 *)(int)&local_10o);
            func_005D3261(local_20c, (S_005D3261_C *)(int)local_58, (S_005D3261_10 *)(int)&local_10o);
            func_00661763((S_005D2B8F_C *)(int)local_58, (P_00A21A58 *)D_0084DC60, (S_00661763_10 *)(int)&local_34f);
            if (local_Ck < 0) {
                local_20c *= -1;
            }
            local_5Cm = (S_004F8C29_m5C *)(func_005BEBC0((int)func_004F938A) * 32 + (int)&D_00BECDC8[0].f00);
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

/* @draft 0x004F8EFA ff7 func_004F8EFA */
void func_004F8EFA(void)
{
    S_004F8EFA_m78 *local_78h;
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

    local_78h = (S_004F8EFA_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_78h->f02 <= 8) {
        local_60c = local_78h->f02 * 128;
    } else {
        local_60c = 0x400;
    }
    local_1Cc[0] = 0;
    local_1Cc[1] = D_00B3B47E;
    local_18a = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_3Ch);
    func_005D3261(-local_60c, (S_005D3261_C *)(int)local_5Cg, (S_005D3261_10 *)D_0084DC70);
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
    local_14n->f00 = func_00688905(0, D_00B3B498);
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

/* @draft 0x004F914F ff7 func_004F914F */
void func_004F914F(void)
{
    S_004F914F_m78 *local_78i;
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

    local_78i = (S_004F914F_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    local_14->f00 = func_00688905(0, D_00B3B498);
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

/* @draft 0x004F938A ff7 func_004F938A */
void func_004F938A(void)
{
    S_004F938A_m78 *local_78i;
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

    local_78i = (S_004F938A_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    local_14a->f00 = func_00688905(0, D_00B3B498);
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
                func_00438BA6(D_00B3B460, 280);
            } else {
                func_00438BA6(D_00B3B460, 24);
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

/* @draft 0x004F95D6 ff7 func_004F95D6 */
void func_004F95D6(void)
{
    int local_28g[8];
    s16 local_8[2];
    s16 local_4i;

    func_005D2D70(D_00B3B494, D_00BD2828[D_00B3B494].f35, (P_00BADF18 *)D_00B3B478);
    D_00B3B47A -= 224;
    D_00B3B47E = D_00BD2828[D_00B3B494].f160;
    local_8[0] = 0;
    local_8[1] = D_00B3B47E;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8, (S_00663133_8 *)(int)local_28g);
    func_00661763((S_005D2B8F_C *)(int)local_28g, (P_00A21A58 *)D_0084DC60, (S_00661763_10 *)D_00B3B480);
    func_00661763((S_005D2B8F_C *)(int)local_28g, (P_00A21A58 *)D_0084DC70, (S_00661763_10 *)D_00B3B468);
}

/* @draft 0x004F9683 ff7 func_004F9683 */
void func_004F9683(void)
{
    S_004F9683_m4 *local_4i;

    local_4i = (S_004F9683_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 90) {
            if (D_00B3B47E >= 0x400 && D_00B3B47E < 0xc00) {
                func_00438BA6(D_00B3B460, 277);
            } else {
                func_00438BA6(D_00B3B460, 21);
            }
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 227);
        }
        if (local_4i->f02 == 91) {
            func_005C00C8(D_00B3B460);
        }
        if (local_4i->f02 >= 96) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}
