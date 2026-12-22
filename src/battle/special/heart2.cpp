#include "game.h"

/* @draft 0x004F5240 ff7 func_004F5240 */
void func_004F5240(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B3B3D4) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_0084D9F0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/heart2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B3B3D4, local_18e);
    }
}

/* @draft 0x004F52D0 ff7 func_004F52D0 */
void func_004F52D0(int arg0, int arg1)
{
    func_004F5240();
    func_004F52EA(arg0, arg1);
}

/* @draft 0x004F52EA ff7 func_004F52EA */
void func_004F52EA(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00B3AFE8 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B3AFB8 = local_4i;
            }
        }
    }
    D_00B3AFF4 = arg1;
    func_005BEBC0((int)func_004F537B);
}

/* @draft 0x004F537B ff7 func_004F537B */
void func_004F537B(void)
{
    s16 *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *local_Cb = 0xffff;
    func_005D2D70(D_00B3AFB8, D_00BD2828[D_00B3AFB8].f2B, (P_00BADF18 *)(int)&local_8);
    local_Cb = (s16 *)(func_005BEBC0((int)func_004F541F) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&local_8;
    func_004F5DCC();
    local_Cb = (s16 *)(func_005BEBC0((int)func_004F5E79) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&local_8;
}

/* @draft 0x004F541F ff7 func_004F541F */
void func_004F541F(void)
{
    S_004F541F_m5C *local_5Cm;
    int local_58[8];
    S_004F541F_m38 *local_38h;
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

    local_38h = (S_004F541F_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_38h->f02 == 2) {
            local_5Cm = (S_004F541F_m5C *)(func_005BEBC0((int)func_004F56F0) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_5Cm + 4) = *(Block8 *)D_00B3AFD0;
            local_1Cd = D_00BD2828[D_00B3AFF4].f168 - D_00B3AFD2;
            if (local_1Cd < 0) {
                local_1Cd *= -1;
            }
            local_5Cm->f0A = local_1Cd;
            local_5Cm->f0E = 0xfed4;
            local_5Cm->f18 = 0x2000;
            func_005BFF63(32, func_005C0035((P_009E5084 *)D_00B3AFD0), 469);
        }
        if (local_38h->f02 == 24) {
            local_5Cm = (S_004F541F_m5C *)(func_005BEBC0((int)func_004F5945) * 32 + (int)&D_00BECDC8[0].f00);
            local_5Cm->f06 = 0xfef6;
            local_5Cm->f0E = 33;
            local_5Cm->f14 = 0;
            func_005BFF63(32, 64, 470);
        }
        if (local_38h->f02 == 72) {
            func_005D2D70(D_00B3AFB8, D_00BD2828[D_00B3AFB8].f2B, (P_00BADF18 *)((int)local_38h + 4));
            local_34f = local_38h->f04 - D_00BE3808;
            local_30d = 0;
            local_2Ch = local_38h->f08 - D_00BE380C;
            local_1Cd = func_00663370((P_00A21A58 *)(int)&local_34f, (P_00A21A58 *)(int)&local_34f);
            local_1Cd = func_006631F6(local_1Cd) / 12;
            local_20c = func_005D31B0((P_00A97BB4 *)D_0084DA58, (P_00A97BB4 *)(int)&local_34f, (P_00A21A58 *)(int)&local_10o);
            func_005D3261(local_20c, (S_005D3261_C *)(int)local_58, (S_005D3261_10 *)(int)&local_10o);
            func_00661763((S_005D2B8F_C *)(int)local_58, (P_00A21A58 *)D_0084DA58, (S_00661763_10 *)(int)&local_34f);
            if (local_Ck < 0) {
                local_20c *= -1;
            }
            local_5Cm = (S_004F541F_m5C *)(func_005BEBC0((int)func_004F5B80) * 32 + (int)&D_00BECDC8[0].f00);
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

/* @draft 0x004F56F0 ff7 func_004F56F0 */
void func_004F56F0(void)
{
    S_004F56F0_m78 *local_78h;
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

    local_78h = (S_004F56F0_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_78h->f02 <= 8) {
        local_60c = local_78h->f02 * 128;
    } else {
        local_60c = 0x400;
    }
    local_1Cc[0] = 0;
    local_1Cc[1] = D_00B3AFD6;
    local_18a = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_3Ch);
    func_005D3261(-local_60c, (S_005D3261_C *)(int)local_5Cg, (S_005D3261_10 *)D_0084DA68);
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
    local_14n->f00 = func_00688905(0, D_00B3B3D4);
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

/* @draft 0x004F5945 ff7 func_004F5945 */
void func_004F5945(void)
{
    S_004F5945_m78 *local_78i;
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

    local_78i = (S_004F5945_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    local_14->f00 = func_00688905(0, D_00B3B3D4);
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

/* @draft 0x004F5B80 ff7 func_004F5B80 */
void func_004F5B80(void)
{
    S_004F5B80_m78 *local_78i;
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

    local_78i = (S_004F5B80_m78 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    local_14a->f00 = func_00688905(0, D_00B3B3D4);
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
                func_00438BA6(D_00B3AFB8, 280);
            } else {
                func_00438BA6(D_00B3AFB8, 24);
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

/* @draft 0x004F5DCC ff7 func_004F5DCC */
void func_004F5DCC(void)
{
    int local_28g[8];
    s16 local_8[2];
    s16 local_4i;

    func_005D2D70(D_00B3AFF4, D_00BD2828[D_00B3AFF4].f35, (P_00BADF18 *)D_00B3AFD0);
    D_00B3AFD2 -= 224;
    D_00B3AFD6 = D_00BD2828[D_00B3AFF4].f160;
    local_8[0] = 0;
    local_8[1] = D_00B3AFD6;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8, (S_00663133_8 *)(int)local_28g);
    func_00661763((S_005D2B8F_C *)(int)local_28g, (P_00A21A58 *)D_0084DA58, (S_00661763_10 *)D_00B3AFD8);
    func_00661763((S_005D2B8F_C *)(int)local_28g, (P_00A21A58 *)D_0084DA68, (S_00661763_10 *)D_00B3AFC0);
}

/* @draft 0x004F5E79 ff7 func_004F5E79 */
void func_004F5E79(void)
{
    S_004F5E79_m8 *local_8a;
    int local_4i;

    local_8a = (S_004F5E79_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8a->f02 == 90) {
            local_4i = D_00BD2828[D_00B3AFB8].f12 + 224;
            if (local_4i > 0x76c) {
                local_4i = 0x76c;
            }
            D_00B3AFF8 = (local_4i << 12) / 560;
            D_00B3B3C0 = local_4i * 0x1388 / 0x50f;
            D_00B3B3D0 = D_00B3AFF8 * 0x3000 / 0x2500;
            D_00B3AFEC = D_00B3AFF8 * 0x500 / 0x2500;
            D_00B3AFF0 = D_00B3AFF8 * 0x1200 / 0x2500;
            func_004F5F82(D_00B3AFB8, D_00B3AFF4);
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}

/* @draft 0x004F5F82 ff7 func_004F5F82 */
void func_004F5F82(int arg0, int arg1)
{
    S_005AC3BA_m18 *local_18;
    P_00824EA0 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    func_005BFE39(D_00B3AFE8, (S_005BFE39_C *)&D_00B3B3C8);
    local_14g = func_00688945(2, D_00B3B3D4);
    local_18 = local_14g->f0C->f14->f8C->f18;
    local_4i = local_18->f04;
    local_18++;
    for (local_Cg = 0; local_Cg < 14; local_Cg++) {
        local_8g = local_18->f00;
        *(int *)&local_18 += 4;
        D_00B3B000[local_Cg].f00 = 0;
        D_00B3B000[local_Cg].f04 = local_4i;
        for (local_10e = 0; local_10e < 14; local_10e++) {
            *(int *)((char *)D_00B3B000 + local_10e * 64 + ((local_10e + local_Cg) % 14) * 4 + 8) = local_8g;
        }
    }
    func_005BEBC0((int)func_004F6087);
    func_005BFF63(32, func_005C00A2(D_00B3AFE8), 79);
}

/* @draft 0x004F6087 ff7 func_004F6087 */
void func_004F6087(void)
{
    S_004F6087_m10 *local_10i;
    int local_Cd;
    int unused_8h;
    S_004F6087_m4 *local_4i;

    local_4i = (S_004F6087_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_10i = (S_004F6087_m10 *)(func_005BEBC0((int)func_004F63C0) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)&D_00B3B3C8;
        }
        if (local_4i->f02 >= 0 && local_4i->f02 < 30) {
            for (local_Cd = 0; local_Cd < 3; local_Cd++) {
                local_10i = (S_004F6087_m10 *)(func_005BEBC0((int)func_004F65B9) * 32 + (int)&D_00BECDC8[0].f00);
                local_10i->f04 = D_00B3B3C8 + rand() % (D_00B3B3C0 * 2) - D_00B3B3C0;
                local_10i->f06 = -rand() % D_00B3B3C0;
                local_10i->f08 = D_00B3B3CC + rand() % (D_00B3B3C0 * 2) - D_00B3B3C0;
                local_10i->f0C = (D_00B3B3C8 - local_10i->f04) / 32;
                local_10i->f0E = -local_10i->f06 / 32;
                local_10i->f10 = (D_00B3B3CC - local_10i->f08) / 32;
                local_10i->f14 = D_00B3AFEC + rand() % (D_00B3AFF0 - D_00B3AFEC);
            }
        }
        if (local_4i->f02 == 2) {
            local_10i = (S_004F6087_m10 *)(func_005BEBC0((int)func_004F673E) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)&D_00B3B3C8;
            local_10i->f06 = 0;
        }
        if (local_4i->f02 == 20) {
            for (local_Cd = 0; local_Cd < 10; local_Cd++) {
                if (D_00B3AFE8 & 1 << local_Cd) {
                    if (D_00BEE73C & 1 << local_Cd) {
                        local_10i = (S_004F6087_m10 *)(func_005BEBC0((int)func_004F68ED) * 32 + (int)&D_00BECDC8[0].f00);
                        *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)D_00BD2828 + local_Cd * 6892 + 358);
                        local_10i->f14 = D_00BD2828[local_Cd].f06;
                        local_10i->f16 = local_Cd;
                        local_10i->f0C = (D_00B3B3C8 - local_10i->f04) / 30;
                        local_10i->f0E = (D_00B3B3CA - local_10i->f06) / 30;
                        local_10i->f10 = (D_00B3B3CC - local_10i->f08) / 30;
                    } else {
                        func_005C00C8(local_Cd);
                    }
                }
            }
        }
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004F63C0 ff7 func_004F63C0 */
void func_004F63C0(void)
{
    int local_2Cl[8];
    S_004F63C0_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_004F63C0_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8e = local_Cd->f02;
    if (local_8e < 20) {
        local_4i = D_00B3AFF8 * local_8e / 20;
    } else {
        local_8e -= 20;
        if (local_8e < 40) {
            local_4i = D_00B3AFF8;
        } else {
            local_8e -= 40;
            if (local_8e < 10) {
                local_4i = D_00B3AFF8 + (0 - D_00B3AFF8) * local_8e / 10;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    D_0084DAA6 = local_4i;
    D_0084DA98 = D_0084DAA6;
    D_0084DAA2 = -local_4i;
    D_0084DAAA = local_Cd->f04;
    D_0084DAAE = 0;
    D_0084DAB2 = local_Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_0084DA98, (S_00660E0B_8 *)(int)local_2Cl);
    func_00663133((S_00663133_8 *)(int)local_2Cl);
    func_006631C7((S_00660E0B_8 *)(int)local_2Cl);
    D_0084DA78 = func_00688985(1, D_00B3B3D4);
    D_0084DA7C = func_00688945(1, D_00B3B3D4);
    D_0084DA88 = func_00688985(2, D_00B3B3D4);
    D_0084DA8C = func_00688945(2, D_00B3B3D4);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0084DA88, D_00BD27D8 + 112, 12, D_00C10118);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0084DA78, D_00BD27D8 + 112, 12, D_00C10118);
    func_0067334D(0, 16, (S_00428FFC_mC *)(local_Cd->f02 % 14 * 64 + (int)&D_00B3B000[0].f00), 0, (S_00428FFC_mC *)D_0084DA8C);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x004F65B9 ff7 func_004F65B9 */
void func_004F65B9(void)
{
    S_004F65B9_m10 *local_10i;
    s16 local_Cd[2];
    s16 local_8e;
    int local_4i;

    local_10i = (S_004F65B9_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_10i->f02;
    if (local_4i < 2) {
        D_0084DAD2 = local_4i * 128 / 2;
        D_0084DAD1 = D_0084DAD2;
        D_0084DAD0 = D_0084DAD1;
    } else {
        local_4i -= 2;
        if (local_4i < 30) {
            D_0084DAD2 = 128;
            D_0084DAD1 = D_0084DAD2;
            D_0084DAD0 = D_0084DAD1;
        } else {
            local_10i->f00 = 0xffff;
            return;
        }
    }
    local_Cd[0] = local_10i->f04;
    local_Cd[1] = local_10i->f06 - (func_00661FF8(local_10i->f02 * 0x800 / 32) * 1000 >> 12);
    local_8e = local_10i->f08;
    D_0084DAD8 = func_00688945(4, D_00B3B3D4);
    func_005D2AB4((P_009E5084 *)(int)local_Cd, local_10i->f14, 0);
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_0084DAC8, D_00BD27D8 + 112, 12, D_00C10118);
    if (!D_00DB2454) {
        local_10i->f02++;
        local_10i->f04 += local_10i->f0C;
        local_10i->f06 += local_10i->f0E;
        local_10i->f08 += local_10i->f10;
    }
}

/* @draft 0x004F673E ff7 func_004F673E */
void func_004F673E(void)
{
    int local_48g[4];
    int local_38f[2];
    int local_30e[2];
    S_004F673E_m28 *local_28p;
    int local_24o[8];
    int local_4i;

    local_28p = (S_004F673E_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_28p->f02;
    if (local_4i < 20) {
        D_0084DAE8 = D_00B3B3D0 * local_4i / 20;
        D_0084DAE0 = D_0084DAE8;
        D_0084DAFA = 128;
    } else {
        local_4i -= 20;
        if (local_4i < 30) {
            D_0084DAE8 = D_00B3B3D0;
            D_0084DAE0 = D_0084DAE8;
            D_0084DAFA = 128;
        } else {
            local_4i -= 30;
            if (local_4i < 10) {
                D_0084DAE8 = D_00B3B3D0;
                D_0084DAE0 = D_0084DAE8;
                D_0084DAFA = local_4i * -128 / 10 + 128;
            } else {
                local_28p->f00 = 0xffff;
                return;
            }
        }
    }
    D_00B3B3DA = local_28p->f02 * 32;
    func_00662598((P_009E5084 *)D_00B3B3D8, (S_005D2B8F_C *)(int)local_48g);
    func_00662E50((S_005D2B8F_C *)(int)local_48g, (P_00A97BB4 *)&D_0084DAE0);
    *(int *)((char *)local_38f + 2) = local_28p->f04;
    *(int *)((char *)local_38f + 6) = 0;
    *(int *)((char *)local_30e + 2) = local_28p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48g, (S_00660E0B_8 *)(int)local_24o);
    func_00663133((S_00663133_8 *)(int)local_24o);
    func_006631C7((S_00660E0B_8 *)(int)local_24o);
    D_0084DAF0 = func_00688905(3, D_00B3B3D4);
    D_00C10118 = func_005D1B14((S_005D1B14_8 *)&D_0084DAF0, D_00BD27D8 + 112, 12, D_00C10118);
    if (!D_00DB2454) {
        local_28p->f02++;
    }
}

/* @draft 0x004F68ED ff7 func_004F68ED */
void func_004F68ED(void)
{
    int unused_Cj;
    S_004F68ED_m8 *local_8;
    int local_4i;

    local_8 = (S_004F68ED_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_4i = local_8->f02;
    if (local_4i < 30) {
        D_00BD2828[local_8->f16].f06 = local_8->f14 + (0 - local_8->f14) * local_4i / 30;
    } else {
        *(Block8 *)((char *)D_00BD2828 + local_8->f16 * 6892 + 358) = *(Block8 *)((char *)local_8 + 4);
        D_00BD2828[local_8->f16].f06 = local_8->f14;
        func_0042E189(local_8->f16);
        local_8->f00 = 0xffff;
        return;
    }
    D_00BD2828[local_8->f16].f166 += local_8->f0C;
    D_00BD2828[local_8->f16].f168 += local_8->f0E;
    D_00BD2828[local_8->f16].f16A += local_8->f10;
    local_8->f02++;
}
