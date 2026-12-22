#include "game.h"

/* @draft 0x0054F9C0 ff7 func_0054F9C0 */
void func_0054F9C0(int arg0, int arg1)
{
    func_0054FA65(arg0, arg1);
}

/* @draft 0x0054F9D5 ff7 func_0054F9D5 */
void func_0054F9D5(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B6070C) {
        local_E4o = 21;
        local_4i = (S_00428FFC_mC *)D_0089CB20;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/TRIANGLE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B6070C, local_18e);
    }
}

/* @draft 0x0054FA65 ff7 func_0054FA65 */
void func_0054FA65(int arg0, int arg1)
{
    func_0054F9D5();
    func_005BFCAE(arg0, arg1, 4, (int)func_0054FA9A);
    func_00430CA2(255, arg1, 0);
}

/* @draft 0x0054FA9A ff7 func_0054FA9A */
void func_0054FA9A(int arg0, int arg1)
{
    S_0054FA9A_m4 *local_4i;

    local_4i = (S_0054FA9A_m4 *)(func_005BEBC0((int)func_0054FB10) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0054FB10 ff7 func_0054FB10 */
void func_0054FB10(void)
{
    int unused_4Cf[13];
    S_0054FB10_m18 *local_18f;
    int unused_14p;
    s16 local_10c;
    int unused_Cl;
    S_0054FB10_m8 *local_8g;
    int unused_4m;

    local_8g = (S_0054FB10_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8g->f02) {
            local_18f = (S_0054FB10_m18 *)(func_005BEBC0((int)func_00550207) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = 0;
            local_18f->f06 = 0xfda8;
            local_18f->f08 = 0xf95c;
            local_18f->f0C = (local_8g->f0C - local_18f->f04) / 5;
            local_18f->f0E = (-0x7d0 - local_18f->f06) / 5;
            local_18f->f10 = (local_8g->f10 - local_18f->f08) / 5;
            local_18f->f18 = 0x6000;
            local_18f->f16 = 0;
        }
        if (local_8g->f02 == 38) {
            local_18f = (S_0054FB10_m18 *)(func_005BEBC0((int)func_005506AB) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = local_8g->f0C;
            local_18f->f06 = local_8g->f0E;
            local_18f->f08 = local_8g->f10;
            local_18f = (S_0054FB10_m18 *)(func_005BEBC0((int)func_005508EF) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = local_8g->f0C;
            local_18f->f06 = local_8g->f0E;
            local_18f->f08 = local_8g->f10;
            D_00BF757A = 32;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            func_005BFBD5(0x1000, 10);
        }
        if (local_8g->f02 == 60) {
            local_18f = (S_0054FB10_m18 *)(func_005BEBC0((int)func_0055008D) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = local_8g->f0C;
            local_18f->f06 = local_8g->f0E;
            local_18f->f08 = local_8g->f10;
        }
        if (local_8g->f02 == 63) {
            func_005C00C8(local_8g->f1C);
            func_00430CA2(149, local_8g->f1C, 0);
        }
        if (local_8g->f02 > 58 && local_8g->f02 < 63) {
            local_18f = (S_0054FB10_m18 *)(func_005BEBC0((int)func_0054FF39) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = local_8g->f0C;
            local_18f->f06 = local_8g->f0E;
            local_18f->f08 = local_8g->f10;
            local_18f->f04 += rand() % 600 - 300;
            local_18f->f06 += rand() % 600 - 300;
            local_18f->f08 += rand() % 600 - 300;
            local_18f->f14 = rand() % 4;
            for (local_10c = 0; local_10c < 2; local_10c++) {
                local_18f = (S_0054FB10_m18 *)(func_005BEBC0((int)func_0054FF39) * 32 + (int)&D_00BECDC8[0].f00);
                local_18f->f04 = local_8g->f0C;
                local_18f->f06 = local_8g->f0E;
                local_18f->f08 = local_8g->f10;
                local_18f->f04 += rand() % 0x640 - 800;
                local_18f->f06 += rand() % 0x640 - 800;
                local_18f->f08 += rand() % 0x640 - 800;
                local_18f->f14 = 4;
            }
        }
        local_8g->f02++;
        if (local_8g->f02 == 80) {
            func_005BFBD5(0, 10);
            local_8g->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054FF39 ff7 func_0054FF39 */
void func_0054FF39(void)
{
    S_0054FF39_m4 *local_4i;

    local_4i = (S_0054FF39_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14 - 4 ? 0x2000 : 0x2000, 0);
    D_0089CCD4 = local_4i->f02;
    D_0089CCD2 = local_4i->f14 - 4 ? 96 : 64;
    D_0089CCD1 = D_0089CCD2;
    D_0089CCD0 = D_0089CCD1;
    D_0089CCC8 = func_00688985(D_0089CCD8[local_4i->f14], D_00B6070C);
    if (local_4i->f14 != 4) {
        D_0089CCCC = func_00688945(D_0089CCD8[local_4i->f14], D_00B6070C);
    } else {
        D_0089CCCC = func_00428470(3, D_0099F688);
    }
    D_00B60708 = func_005D1F6B((S_005D1F6B_8 *)&D_0089CCC8, D_00BD27D8 + 112, 12, D_00B60708);
    if (D_00DB2454) {
    } else if (D_0089CCC8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089CCC8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055008D ff7 func_0055008D */
void func_0055008D(void)
{
    int local_4Cm;
    int local_48h[8];
    s16 local_28g;
    s16 local_24e[2];
    s16 local_20b;
    s16 local_1Cc;
    s16 local_18n[8];
    s16 local_8h;
    S_0055008D_m4 *local_4i;

    local_4i = (S_0055008D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089CCF0 = func_00688905(8, D_00B6070C);
    for (local_8h = 0; local_8h < 3; local_8h++) {
        *(s16 *)((char *)&local_1Cc + local_8h * 2) = 0;
        local_24e[local_8h + 1] = 0;
        *(s16 *)((char *)&local_28g + local_8h * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_18n + 2), (int *)(int)&local_4Cm);
    local_18n[0] = local_4i->f02 * 600 + 0x800;
    local_20b = local_18n[0];
    local_28g = local_20b;
    func_00662598((P_009E5084 *)D_0089CD00, (S_005D2B8F_C *)(int)local_48h);
    func_006619F6((S_00663133_8 *)(int)&local_28g, (S_005D2B8F_C *)(int)local_48h);
    func_00663133((S_00663133_8 *)(int)&local_28g);
    func_006631C7((S_00660E0B_8 *)(int)&local_28g);
    func_00662E1F(0, 0, 0);
    D_0089CCFA = local_4i->f02 * 256;
    D_00B60708 = func_005D1B14((S_005D1B14_8 *)&D_0089CCF0, D_00BD27D8 + 112, 12, D_00B60708);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 16) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00550207 ff7 func_00550207 */
void func_00550207(void)
{
    int local_B4b[4];
    int local_A4c[2];
    int local_9Ci[2];
    s16 local_94g[2];
    s16 local_90d;
    int local_8Ch[8];
    int local_6Ci[4];
    int local_5Cf[2];
    int local_54d[2];
    int unused_4Cp;
    s16 local_48b;
    s16 local_44[2];
    s16 local_40p;
    S_00550207_m3C *local_3Cd;
    int unused_38i[10];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_3Cd = (S_00550207_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089CD18 = func_00688905(6, D_00B6070C);
    D_0089CD40 = func_00688905(7, D_00B6070C);
    if (local_3Cd->f02 >= 15 || !(local_3Cd->f02 % 2)) {
        local_94g[0] = local_3Cd->f16;
        local_94g[1] = local_3Cd->f16 + 0x800;
        local_90d = 0;
        func_00662598((P_009E5084 *)(int)local_94g, (S_005D2B8F_C *)(int)local_6Ci);
        local_8i = local_3Cd->f18;
        local_Ck = local_8i;
        local_10o = local_Ck;
        func_00662E50((S_005D2B8F_C *)(int)local_6Ci, (P_00A97BB4 *)(int)&local_10o);
        *(int *)((char *)local_5Cf + 2) = local_3Cd->f04;
        *(int *)((char *)local_5Cf + 6) = local_3Cd->f06;
        *(int *)((char *)local_54d + 2) = local_3Cd->f08;
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_6Ci, (S_00660E0B_8 *)(int)local_8Ch);
        func_00663133((S_00663133_8 *)(int)local_8Ch);
        func_006631C7((S_00660E0B_8 *)(int)local_8Ch);
        func_00662E1F(0, 0, 0);
        D_0089CD12 = D_00B60710;
        D_0089CD08 = func_00688905(D_0089CD28[local_3Cd->f02 % 6], D_00B6070C);
        D_00B60708 = func_005D1B14((S_005D1B14_8 *)&D_0089CD08, D_00BD27D8 + 112, 12, D_00B60708);
        D_0089CD22 = 0x1000 - D_00B60710 * 32;
        D_00B60708 = func_005D1B14((S_005D1B14_8 *)&D_0089CD18, D_00BD27D8 + 112, 12, D_00B60708);
        D_0089CD4A = 0x1000 - D_00B60710 * 32;
        D_00B60708 = func_005D1B14((S_005D1B14_8 *)&D_0089CD40, D_00BD27D8 + 112, 12, D_00B60708);
        local_94g[0] = local_3Cd->f16;
        local_94g[1] = local_3Cd->f16 + 0x800;
        local_90d = 0;
        func_00662598((P_009E5084 *)(int)local_94g, (S_005D2B8F_C *)(int)local_6Ci);
        for (local_48b = 0; local_48b < 3; local_48b++) {
            local_44[0] = 0x4d8;
            local_44[1] = local_48b * 0x555;
            local_40p = 0;
            func_00662598((P_009E5084 *)(int)local_44, (S_005D2B8F_C *)(int)local_8Ch);
            func_00661AF5((S_005D2B8F_C *)(int)local_6Ci, (S_005D2B8F_C *)(int)local_8Ch, (S_00663133_8 *)(int)local_B4b);
            func_00662E50((S_005D2B8F_C *)(int)local_B4b, (P_00A97BB4 *)(int)&local_10o);
            *(int *)((char *)local_A4c + 2) = local_3Cd->f04;
            *(int *)((char *)local_A4c + 6) = local_3Cd->f06;
            *(int *)((char *)local_9Ci + 2) = local_3Cd->f08;
            func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_B4b, (S_00660E0B_8 *)(int)local_B4b);
            func_00663133((S_00663133_8 *)(int)local_B4b);
            func_006631C7((S_00660E0B_8 *)(int)local_B4b);
            D_0089CD4A = 0x1000 - D_00B60710 * 32;
            D_00B60708 = func_005D1B14((S_005D1B14_8 *)&D_0089CD40, D_00BD27D8 + 112, 12, D_00B60708);
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_3Cd->f02 < 15) {
            D_00B60710 += 8;
        }
        if (local_3Cd->f02 >= 15 && local_3Cd->f02 < 20) {
            local_3Cd->f04 += local_3Cd->f0C;
            local_3Cd->f06 += local_3Cd->f0E;
            local_3Cd->f08 += local_3Cd->f10;
            local_3Cd->f16 += 128;
        }
        if (local_3Cd->f02 >= 20 && local_3Cd->f02 < 25) {
            local_3Cd->f16 += 128;
        }
        if (local_3Cd->f02 >= 25) {
            local_3Cd->f16 += 256;
            local_3Cd->f18 -= 0x7d0;
            local_3Cd->f06 += 80;
            D_00B60710 -= 4;
        }
        local_3Cd->f02++;
        if (local_3Cd->f02 == 40) {
            local_3Cd->f00 = 0xffff;
        }
    }
}

/* @draft 0x005506AB ff7 func_005506AB */
void func_005506AB(void)
{
    s16 local_2Ck[2];
    s16 local_28g;
    int local_24e[4];
    int local_14p[2];
    int local_Cj[2];
    S_005506AB_m4 *local_4i;

    local_4i = (S_005506AB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_2Ck[1] = local_4i->f02 * 64;
    local_28g = 0;
    local_2Ck[0] = local_28g;
    func_0066239E((P_00B3F1F0 *)(int)local_2Ck, (S_00663133_8 *)(int)local_24e);
    D_0089CD70 = 0x3000;
    D_0089CD68 = D_0089CD70;
    func_00662E50((S_005D2B8F_C *)(int)local_24e, (P_00A97BB4 *)&D_0089CD68);
    *(int *)((char *)local_14p + 2) = local_4i->f04;
    *(int *)((char *)local_14p + 6) = 0;
    *(int *)((char *)local_Cj + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_24e, (S_00660E0B_8 *)(int)local_24e);
    func_00663133((S_00663133_8 *)(int)local_24e);
    func_006631C7((S_00660E0B_8 *)(int)local_24e);
    D_0089CD82 = D_00B60714 * 4;
    D_0089CD78 = func_00688905(D_0089CD88[local_4i->f02 % 4], D_00B6070C);
    D_00B60708 = func_005D1B14((S_005D1B14_8 *)&D_0089CD78, D_00BD27D8 + 112, 12, D_00B60708);
    local_2Ck[1] = -local_4i->f02 * 64;
    local_28g = 0;
    local_2Ck[0] = local_28g;
    func_0066239E((P_00B3F1F0 *)(int)local_2Ck, (S_00663133_8 *)(int)local_24e);
    D_0089CD70 = 0x5000;
    D_0089CD68 = D_0089CD70;
    func_00662E50((S_005D2B8F_C *)(int)local_24e, (P_00A97BB4 *)&D_0089CD68);
    *(int *)((char *)local_14p + 2) = local_4i->f04;
    *(int *)((char *)local_14p + 6) = 0;
    *(int *)((char *)local_Cj + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_24e, (S_00660E0B_8 *)(int)local_24e);
    func_00663133((S_00663133_8 *)(int)local_24e);
    func_006631C7((S_00660E0B_8 *)(int)local_24e);
    D_00B60708 = func_005D1B14((S_005D1B14_8 *)&D_0089CD78, D_00BD27D8 + 112, 12, D_00B60708);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 8) {
            D_00B60714++;
        }
        if (local_4i->f02 > 12) {
            D_00B60714--;
        }
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005508EF ff7 func_005508EF */
void func_005508EF(void)
{
    S_005508EF_m8 *local_8a;
    S_005508EF_m4 *local_4i;

    local_4i = (S_005508EF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089CD98 = func_00688985(20, D_00B6070C);
    D_0089CD9C = func_00688945(20, D_00B6070C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), func_00661FF8(local_4i->f02 * 102) << 14 >> 12, 0);
    D_0089CDA4 = local_4i->f02 % 2;
    D_00B60708 = func_005D1F6B((S_005D1F6B_8 *)&D_0089CD98, D_00BD27D8 + 112, 12, D_00B60708);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 12) {
            local_8a = (S_005508EF_m8 *)(func_005BED02((int)func_00550A84) * 32 + (int)&D_00BEDA50[0].f00);
            local_8a->f04 = local_4i->f04;
            local_8a->f06 = local_4i->f06;
            local_8a->f08 = local_4i->f08;
            local_8a->f0E = 0;
            local_8a->f0C = 0;
            local_8a->f10 = D_0089CDA8[local_4i->f02] * 340 + rand() % 200 + (-100);
            local_8a->f14 = rand() % 2;
        }
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00550A84 ff7 func_00550A84 */
void func_00550A84(void)
{
    int unused_54d[2];
    int local_4Ck[8];
    s16 local_2Ci;
    s16 local_28[2];
    s16 local_24e;
    s16 local_20c;
    s16 local_1Cd[8];
    s16 local_Ci;
    int local_8h;
    S_00550A84_m4 *local_4i;

    local_4i = (S_00550A84_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    for (local_Ci = 0; local_Ci < 3; local_Ci++) {
        *(s16 *)((char *)&local_20c + local_Ci * 2) = 0;
        local_28[local_Ci + 1] = 0;
        *(s16 *)((char *)&local_2Ci + local_Ci * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x3000;
    local_24e = local_1Cd[0];
    local_2Ci = local_24e;
    func_00662598((P_009E5084 *)((int)local_4i + 12), (S_005D2B8F_C *)(int)local_4Ck);
    func_006619F6((S_00663133_8 *)(int)&local_2Ci, (S_005D2B8F_C *)(int)local_4Ck);
    func_00663133((S_00663133_8 *)(int)&local_2Ci);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Ci);
    D_0089CD5C = local_4i->f02;
    D_0089CD50 = func_00688985(D_0089CD60[local_4i->f14], D_00B6070C);
    D_0089CD54 = func_00688945(D_0089CD60[local_4i->f14], D_00B6070C);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089CD50, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else if (D_0089CD50) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089CD50->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
