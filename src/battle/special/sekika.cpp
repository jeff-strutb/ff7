#include "game.h"

/* @draft 0x0051C380 ff7 func_0051C380 */
void func_0051C380(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4C768) {
        local_E4o = 18;
        local_4i = (S_00428FFC_mC *)D_00893178;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SEKIKA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4C768, local_18e);
    }
}

/* @draft 0x0051C410 ff7 func_0051C410 */
void func_0051C410(int arg0, int arg1)
{
    func_0051C380();
    D_00B4C76C = 0;
    func_0051C433(arg0, arg1);
}

/* @draft 0x0051C433 ff7 func_0051C433 */
void func_0051C433(int arg0, int arg1)
{
    int unused_Cp[3];

    func_005BFCAE(arg0, arg1, 4, (int)func_0051C57F);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 10);
    func_00430CA2(98, arg1, 64);
    func_0051C496();
}

/* @draft 0x0051C496 ff7 func_0051C496 */
void func_0051C496(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    for (local_Cb = 0; local_Cb < 128; local_Cb++) {
        local_8 = rand() % 180;
        local_4i = rand() % 0x1000;
        D_00B4C348[local_Cb].f04 = 0;
        D_00B4C348[local_Cb].f02 = 0;
        D_00B4C348[local_Cb].f00 = 0;
        D_00B4BF18[local_Cb].f00 = func_00661FBD(local_4i) * local_8 >> 12;
        D_00B4BF18[local_Cb].f04 = func_00661FF8(local_4i) * local_8 >> 12;
        D_00B4BF18[local_Cb].f02 = -rand() % 100 - 100;
    }
}

/* @draft 0x0051C57F ff7 func_0051C57F */
void func_0051C57F(int arg0, int arg1)
{
    s16 local_Cb[2];
    s16 local_8;
    S_0051C57F_m4 *local_4i;

    local_4i = (S_0051C57F_m4 *)(func_005BEBC0((int)func_0051C655) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_Cb[0] = local_4i->f0C - local_4i->f04;
    local_Cb[1] = local_4i->f0E - local_4i->f06;
    local_8 = local_4i->f10 - local_4i->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_Cb, (S_005D2B8F_C *)D_00B4C320);
    func_00430CA2(98, arg1, 0);
}

/* @draft 0x0051C655 ff7 func_0051C655 */
void func_0051C655(void)
{
    s16 local_48j[2];
    s16 local_44g;
    int local_40i;
    s16 local_3Ci[2];
    s16 local_38c;
    int local_34e[4];
    int local_24b[2];
    int local_1Cf[2];
    S_0051C655_m14 *local_14a;
    s16 local_10n;
    S_0051C655_mC *local_Cj;
    s16 local_8h;
    s16 local_4i;

    local_Cj = (S_0051C655_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cj->f02) {
            D_00B4C340 = local_Cj->f0C - local_Cj->f04;
            D_00B4C342 = local_Cj->f0E - local_Cj->f06;
            D_00B4C344 = local_Cj->f10 - local_Cj->f08;
            local_4i = func_006631F6(D_00B4C340 * D_00B4C340 + D_00B4C342 * D_00B4C342 + D_00B4C344 * D_00B4C344);
            for (local_10n = 0; local_10n < 4; local_10n++) {
                local_14a = (S_0051C655_m14 *)(func_005BEBC0((int)func_0051DC51) * 32 + (int)&D_00BECDC8[0].f00);
                local_14a->f04 = local_Cj->f04;
                local_14a->f06 = local_Cj->f06;
                local_14a->f08 = local_Cj->f08;
                local_14a->f0E = func_00662033(local_Cj->f0C - local_Cj->f04, local_Cj->f10 - local_Cj->f08);
                local_14a->f14 = local_4i * 0x1500 / 0xaf0;
                local_14a->f1A = local_10n;
                local_14a->f18 = local_4i;
            }
        }
        if (local_Cj->f02 == 45) {
            local_14a = (S_0051C655_m14 *)(func_005BEBC0((int)func_0051CC6C) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_14a + 4));
            func_00430CA2(392, local_Cj->f1C, 0);
        }
        if (local_Cj->f02 >= 45 && local_Cj->f02 < 57) {
            local_14a = (S_0051C655_m14 *)(func_005BEBC0((int)func_0051CB43) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_14a + 4));
            local_14a->f04 += rand() % 0x4b0 - 600;
            local_14a->f06 += rand() % 0x4b0 - 600;
            local_14a->f08 += rand() % 0x4b0 - 600;
            local_14a->f1A = rand() % 3;
            local_14a->f14 = rand() % 3 * 0x800 + 0x1000;
            local_8h = rand() % 0x1000;
            local_3Ci[0] = func_00661FBD(local_8h) * 60 >> 12;
            local_3Ci[1] = func_00661FF8(local_8h) * 60 >> 12;
            local_38c = 0;
            local_44g = 0;
            local_48j[0] = local_44g;
            local_48j[1] = rand() % 0x1000;
            func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_34e);
            *(int *)((char *)local_1Cf + 2) = 0;
            *(int *)((char *)local_24b + 6) = *(int *)((char *)local_1Cf + 2);
            *(int *)((char *)local_24b + 2) = *(int *)((char *)local_24b + 6);
            func_00663133((S_00663133_8 *)(int)local_34e);
            func_006631C7((S_00660E0B_8 *)(int)local_34e);
            func_00662A63((P_009E5084 *)(int)local_3Ci, (S_00662A63_C *)((int)local_14a + 12), (int *)(int)&local_40i);
        }
        if (local_Cj->f02 == 55) {
            local_14a = (S_0051C655_m14 *)(func_005BEBC0((int)func_0051D04E) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_14a + 4));
            local_14a = (S_0051C655_m14 *)(func_005BEBC0((int)func_0051CDE6) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_14a + 4));
            local_14a->f06 -= 0x578;
            func_00430CA2(316, local_Cj->f1C, 0);
        }
        if (local_Cj->f02 == 85) {
            func_005C00C8(local_Cj->f1C);
            func_00430CA2(393, local_Cj->f1C, 0);
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 100) {
            local_Cj->f00 = 0xffff;
            func_005BFBD5(0, 10);
        }
    }
}

/* @draft 0x0051CB43 ff7 func_0051CB43 */
void func_0051CB43(void)
{
    S_0051CB43_m4 *local_4i;

    local_4i = (S_0051CB43_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_008932FC = local_4i->f02;
    D_008932F0 = func_00688985(D_00893300[local_4i->f1A], D_00B4C768);
    D_008932F4 = func_00688945(D_00893300[local_4i->f1A], D_00B4C768);
    D_00B4C758 = func_005D1F6B((S_005D1F6B_8 *)&D_008932F0, D_00BD27D8 + 112, 12, D_00B4C758);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_008932F0) {
            local_4i->f02++;
            if (local_4i->f02 == D_008932F0->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0051CC6C ff7 func_0051CC6C */
void func_0051CC6C(void)
{
    int local_5Cm;
    int local_58[9];
    s16 local_34f;
    s16 local_30g[2];
    s16 local_2Ch;
    s16 local_28b;
    s16 local_24p[8];
    s16 local_14a;
    int unused_10i;
    S_0051CC6C_mC *local_Ck;
    int unused_8l[2];

    local_Ck = (S_0051CC6C_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893330 = func_00688905(2, D_00B4C768);
    for (local_14a = 0; local_14a < 3; local_14a++) {
        *(s16 *)((char *)&local_28b + local_14a * 2) = 0;
        local_30g[local_14a + 1] = 0;
        *(s16 *)((char *)&local_34f + local_14a * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_Ck + 4), (P_00A21A58 *)(int)(char *)((char *)local_24p + 2), (int *)(int)&local_5Cm);
    local_24p[0] = local_Ck->f02 * 600 + 0x800;
    local_2Ch = local_24p[0];
    local_34f = local_2Ch;
    func_00662598((P_009E5084 *)D_00893340, (S_005D2B8F_C *)(int)local_58);
    func_006619F6((S_00663133_8 *)(int)&local_34f, (S_005D2B8F_C *)(int)local_58);
    func_00663133((S_00663133_8 *)(int)&local_34f);
    func_006631C7((S_00660E0B_8 *)(int)&local_34f);
    func_00662E1F(0, 0, 0);
    D_0089333A = local_Ck->f02 * 256;
    D_00B4C758 = func_005D1B14((S_005D1B14_8 *)&D_00893330, D_00BD27D8 + 112, 12, D_00B4C758);
    if (D_00DB2454) {
    } else {
        local_Ck->f02++;
        if (local_Ck->f02 == 15) {
            local_Ck->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051CDE6 ff7 func_0051CDE6 */
void func_0051CDE6(void)
{
    S_0051CDE6_mC *local_Cb;
    s16 local_8;
    S_0051CDE6_m4 *local_4i;

    local_4i = (S_0051CDE6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i->f06 += 190;
        for (local_8 = 0; local_8 < 3; local_8++) {
            local_Cb = (S_0051CDE6_mC *)(func_005BEBC0((int)func_0051CEF9) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = local_4i->f04;
            local_Cb->f06 = local_4i->f06;
            local_Cb->f08 = local_4i->f08;
            local_Cb->f16 = rand() % 0x1000;
            local_Cb->f18 = func_00661FF8(local_4i->f02 * 128) * 800 + 400 >> 12;
        }
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051CEF9 ff7 func_0051CEF9 */
void func_0051CEF9(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_0051CEF9_m4 *local_4i;

    local_4i = (S_0051CEF9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893310 = func_00688985(16, D_00B4C768);
    D_00893314 = func_00428470(1, D_0099F688);
    local_Cb[0] = local_4i->f04 + (func_00661FBD(local_4i->f16) * local_4i->f18 >> 12);
    local_8 = local_4i->f08 + (func_00661FF8(local_4i->f16) * local_4i->f18 >> 12);
    local_Cb[1] = local_4i->f06;
    func_005D2AB4((P_009E5084 *)(int)local_Cb, 0x2000, 0);
    D_0089331C = local_4i->f02;
    D_00B4C758 = func_005D1F6B((S_005D1F6B_8 *)&D_00893310, D_00BD27D8 + 112, 12, D_00B4C758);
    if (!D_00DB2454) {
        local_4i->f06 -= 50;
        local_4i->f16 += 256;
        if (D_00893310) {
            local_4i->f02++;
            if (local_4i->f02 == D_00893310->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0051D04E ff7 func_0051D04E */
void func_0051D04E(void)
{
    int local_54j[8];
    int local_34i[4];
    int local_24g[2];
    int local_1Ch[2];
    S_0051D04E_m14 *local_14b;
    s16 local_10;
    S_0051D04E_mC *local_Ci;
    s16 local_8h;
    s16 local_4i;

    local_Ci = (S_0051D04E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_00B4C770, (S_005D2B8F_C *)(int)local_34i);
    func_00662E50((S_005D2B8F_C *)(int)local_34i, (P_00A97BB4 *)D_00893348);
    *(int *)((char *)local_24g + 2) = local_Ci->f04;
    *(int *)((char *)local_24g + 6) = local_Ci->f06;
    *(int *)((char *)local_1Ch + 2) = local_Ci->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34i, (S_00660E0B_8 *)(int)local_34i);
    if (local_Ci->f02 < 30) {
        func_00663133((S_00663133_8 *)(int)local_34i);
        func_006631C7((S_00660E0B_8 *)(int)local_34i);
        D_00893368 = D_00893378[local_Ci->f02 < 16 ? local_Ci->f02 >> 1 : 7];
        D_00893358 = func_00688905(D_00893398[local_Ci->f02 < 16 ? local_Ci->f02 >> 1 : 7], D_00B4C768);
        D_00B4C758 = func_005D1B14((S_005D1B14_8 *)&D_00893358, D_00BD27D8 + 112, 12, D_00B4C758);
    } else {
        D_00893372 = 128 - (local_Ci->f02 * 8 + (-240));
        func_00662598((P_009E5084 *)D_00B4C770, (S_005D2B8F_C *)(int)local_54j);
        func_0066206B((local_Ci->f02 - 30) * 256, (S_005D2B8F_C *)(int)local_54j);
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(17, D_00B4C768));
        D_00B4C758 = func_0051D354((S_0051D354_8 *)&D_00893368, D_00BD27D8 + 112, 12, (int)D_00B4C758, (S_0051D354_18 *)&D_00B4C348[0].f00, (S_005D2B8F_C *)(int)local_34i, (S_005D2B8F_C *)(int)local_54j);
    }
    if (D_00DB2454) {
    } else {
        if (local_Ci->f02 == 30) {
            for (local_10 = 0; local_10 < 24; local_10++) {
                local_14b = (S_0051D04E_m14 *)(func_005BEBC0((int)func_0051DA3A) * 32 + (int)&D_00BECDC8[0].f00);
                local_14b->f04 = local_Ci->f04;
                local_14b->f06 = local_Ci->f06;
                local_14b->f08 = local_Ci->f08;
                local_4i = rand() % 0x1000;
                local_8h = rand() % 400;
                local_14b->f0C = func_00661FBD(local_4i) * local_8h >> 12;
                local_14b->f10 = func_00661FF8(local_4i) * local_8h >> 12;
                local_14b->f0E = -rand() % 400;
            }
        }
        if (local_Ci->f02 >= 30) {
            func_0051DB60();
        }
        local_Ci->f02++;
        if (local_Ci->f02 == 45) {
            local_Ci->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051D354 ff7 func_0051D354 */
S_0044246C_m50 *func_0051D354(S_0051D354_8 *arg0, int arg1, int arg2, int arg3, S_0051D354_18 *arg4, S_005D2B8F_C *arg5, S_005D2B8F_C *arg6)
{
    int local_4Cl;
    S_00663133_8 *local_48j;
    int unused_44c;
    S_0051D354_m40 *local_40i;
    int local_3Ci;
    P_00A9D7E0 *local_38f;
    S_0051D354_m34 *local_34;
    s16 local_30e;
    int local_2Ch[2];
    S_0051D354_m40 *local_24b;
    int unused_20m;
    int local_1Cc;
    S_0051D354_m18 *local_18a;
    int local_14n;
    s16 local_10o;
    S_0051D354_mC *local_Ck;
    int unused_8l;
    S_0051D354_m4 *local_4i;

    local_38f = (P_00A9D7E0 *)func_00660AC0(192);
    local_48j = (S_00663133_8 *)((int)local_38f + 40);
    local_14n = (int)arg0->f00 + 4;
    local_34 = (S_0051D354_m34 *)(local_14n + *arg0->f00);
    local_40i = (S_0051D354_m40 *)func_00666D07();
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 2;
    local_10o = local_34->f00 & 0x19f | arg0->f0C;
    *(int *)&local_34 += 2;
    local_4i = (S_0051D354_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0051D354_mC *)(local_14n + local_34->f02);
    local_18a = (S_0051D354_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0051D354_m4 *)(local_14n + local_34->f10);
        local_Ck = (S_0051D354_mC *)(local_14n + local_34->f12);
        local_18a = (S_0051D354_m18 *)(local_14n + local_34->f14);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_40i->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_4Cl);
            local_40i->f0C = local_34->f08;
            local_40i->f14 = local_34->f0C;
            local_40i->f1C = local_34->f0E;
            local_40i->f16 = local_10o;
            if (arg0->f04 & 0x80) {
                local_30e = local_34->f06 & 0xff;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            } else {
                local_30e = arg0->f0A;
                local_40i->f04 = local_30e << 16 | 0x24000000 | local_30e * 256 | local_30e;
            }
            *(u8 *)((char *)local_40i + 7) |= arg0->f04 & 8 ? 2 : 0;
            func_00669EEE((S_00669EEE_m64 *)local_40i);
        }
        *(int *)&local_34 += 16;
    }
    *(int *)&local_34 += 4;
    local_1Cc = local_34->f00;
    *(int *)&local_34 += 4;
    local_24b = local_40i;
    local_4i = (S_0051D354_m4 *)(local_14n + local_34->f00);
    local_Ck = (S_0051D354_mC *)(local_14n + local_34->f02);
    local_18a = (S_0051D354_m18 *)(local_14n + local_34->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        local_38f->f20 = (local_4i->f00 + local_Ck->f00 + local_18a->f00) / 3;
        local_38f->f22 = (local_4i->f02 + local_Ck->f02 + local_18a->f02) / 3;
        local_38f->f24 = (local_4i->f04 + local_Ck->f04 + local_18a->f04) / 3;
        local_38f->f00 = local_4i->f00 - local_38f->f20;
        local_38f->f02 = local_4i->f02 - local_38f->f22;
        local_38f->f04 = local_4i->f04 - local_38f->f24;
        local_38f->f08 = local_Ck->f00 - local_38f->f20;
        local_38f->f0A = local_Ck->f02 - local_38f->f22;
        local_38f->f0C = local_Ck->f04 - local_38f->f24;
        local_38f->f10 = local_18a->f00 - local_38f->f20;
        local_38f->f12 = local_18a->f02 - local_38f->f22;
        local_38f->f14 = local_18a->f04 - local_38f->f24;
        arg6->f12 = local_38f->f20 + arg4->f00;
        arg6->f16 = local_38f->f22 + arg4->f02;
        arg6->f1A = local_38f->f24 + arg4->f04;
        arg4++;
        func_00661945(arg5, (char *)arg6, (S_00660E0B_8 *)local_48j);
        func_00663133(local_48j);
        func_006631C7((S_00660E0B_8 *)local_48j);
        func_00666D40();
        func_0066749B(local_38f, (P_00A488B4 *)((int)local_38f + 8), (P_00A488B4 *)((int)local_38f + 16));
        func_006674CD();
        local_4i = (S_0051D354_m4 *)(local_14n + local_34->f14);
        local_Ck = (S_0051D354_mC *)(local_14n + local_34->f16);
        local_18a = (S_0051D354_m18 *)(local_14n + local_34->f18);
        func_0066750E((int *)(int)local_2Ch);
        if (!(local_2Ch[0] & 0x60000)) {
            local_24b->f00 = 0x6000000;
            func_0066752E((int *)(int)&local_4Cl);
            func_0066BDE1((S_0066BCF7_8 *)((int)local_34 + 8), (S_0066BCF7_8 *)((int)local_34 + 12), (S_0066BCF7_8 *)((int)local_34 + 16), arg0->f0A, (P_00A76A28 *)((int)local_24b + 4), (P_00A76A28 *)((int)local_24b + 12), (P_00A76A28 *)((int)local_24b + 20));
            *(u8 *)((char *)local_24b + 7) = arg0->f04 & 8 ? 50 : 48;
            func_00669EEE((S_00669EEE_m64 *)local_24b);
        }
        *(int *)&local_34 += 20;
    }
    return (S_0044246C_m50 *)local_24b;
}

/* @draft 0x0051DA3A ff7 func_0051DA3A */
void func_0051DA3A(void)
{
    S_0051DA3A_m4 *local_4i;

    local_4i = (S_0051DA3A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893320 = func_00688985(16, D_00B4C768);
    D_00893324 = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_0089332C = local_4i->f02;
    D_00B4C758 = func_005D1F6B((S_005D1F6B_8 *)&D_00893320, D_00BD27D8 + 112, 12, D_00B4C758);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E += 20;
        if (D_00893320) {
            local_4i->f02++;
            if (local_4i->f02 == D_00893320->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0051DB60 ff7 func_0051DB60 */
void func_0051DB60(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 128; local_4i++) {
        D_00B4C348[local_4i].f00 += D_00B4BF18[local_4i].f00;
        D_00B4C348[local_4i].f02 += D_00B4BF18[local_4i].f02;
        D_00B4C348[local_4i].f04 += D_00B4BF18[local_4i].f04;
        D_00B4BF18[local_4i].f02 += 20;
        if (D_00B4C348[local_4i].f02 > 0) {
            D_00B4C348[local_4i].f02 = 0;
            D_00B4BF18[local_4i].f02 = -D_00B4BF18[local_4i].f02;
        }
    }
}

/* @draft 0x0051DC51 ff7 func_0051DC51 */
void func_0051DC51(void)
{
    s16 local_80i[2];
    s16 local_7Cm;
    s16 local_78f[2];
    s16 local_74h;
    int local_70e[4];
    int local_60f[2];
    int local_58f[2];
    S_0051DC51_m50 *local_50c;
    int unused_4Ca[2];
    int local_44a;
    s16 local_40c[2];
    s16 local_3Cc;
    S_0051DC51_m38 *local_38;
    int unused_34j[8];
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_38 = (S_0051DC51_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14n = (local_38->f1A >> 1) * 2 + (-1);
    local_80i[0] = func_00661FF8(local_38->f02 * 256) / 40 * local_14n;
    local_40c[0] = local_80i[0];
    local_80i[1] = (func_00661FF8(local_38->f02 * 128) >> 5) * local_14n;
    local_40c[1] = local_80i[1];
    local_7Cm = 0;
    local_3Cc = local_7Cm;
    local_80i[0] -= 0x400;
    func_00662598((P_009E5084 *)(int)local_80i, (S_005D2B8F_C *)(int)local_70e);
    func_00661AF5((S_005D2B8F_C *)D_00B4C320, (S_005D2B8F_C *)(int)local_70e, (S_00663133_8 *)(int)local_70e);
    local_Ck = local_38->f14;
    local_8i = 0x3000;
    local_10o = local_8i;
    func_00662E50((S_005D2B8F_C *)(int)local_70e, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_60f + 2) = local_38->f04;
    *(int *)((char *)local_60f + 6) = local_38->f06;
    *(int *)((char *)local_58f + 2) = local_38->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70e, (S_00660E0B_8 *)(int)local_70e);
    func_00663133((S_00663133_8 *)(int)local_70e);
    func_006631C7((S_00660E0B_8 *)(int)local_70e);
    func_00662E1F(0, 0, 0);
    if (!(local_38->f1A % 2)) {
        D_008933B8 = func_00688905(1, D_00B4C768);
    } else {
        D_008933B8 = func_00688905(0, D_00B4C768);
    }
    D_008933C2 = !(local_38->f1A % 2) ? 0x1000 - D_00B4C76C * 32 : 0x1000 - D_00B4C76C * 24;
    D_00B4C758 = func_005D1B14((S_005D1B14_8 *)&D_008933B8, D_00BD27D8 + 112, 12, D_00B4C758);
    if (D_00DB2454) {
        return;
    }
    if (!(local_38->f1A % 2)) {
        local_50c = (S_0051DC51_m50 *)(func_005BEBC0((int)func_0051DFD8) * 32 + (int)&D_00BECDC8[0].f00);
        local_50c->f04 = local_38->f04;
        local_50c->f06 = local_38->f06;
        local_50c->f08 = local_38->f08;
        local_78f[0] = 0;
        local_78f[1] = 0;
        local_74h = local_38->f18;
        func_00662598((P_009E5084 *)(int)local_40c, (S_005D2B8F_C *)(int)local_70e);
        func_00661AF5((S_005D2B8F_C *)D_00B4C320, (S_005D2B8F_C *)(int)local_70e, (S_00663133_8 *)(int)local_70e);
        *(int *)((char *)local_60f + 2) = local_50c->f04;
        *(int *)((char *)local_60f + 6) = local_50c->f06;
        *(int *)((char *)local_58f + 2) = local_50c->f08;
        func_00663133((S_00663133_8 *)(int)local_70e);
        func_006631C7((S_00660E0B_8 *)(int)local_70e);
        func_00662A63((P_009E5084 *)(int)local_78f, (S_00662A63_C *)((int)local_50c + 4), (int *)(int)&local_44a);
        local_50c->f0C = 0;
        local_50c->f0E = local_38->f0E;
        local_50c->f10 = 0;
        local_50c->f1A = 0;
    }
    if (local_38->f02 < 8) {
        D_00B4C76C++;
    }
    if (local_38->f02 > 24) {
        D_00B4C76C--;
    }
    local_38->f02++;
    if (local_38->f02 == 32) {
        local_38->f00 = 0xffff;
    }
}

/* @draft 0x0051DFD8 ff7 func_0051DFD8 */
void func_0051DFD8(void)
{
    S_0051DFD8_m4 *local_4i;

    local_4i = (S_0051DFD8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2400, 0);
    if (!local_4i->f1A) {
        D_008932E0 = func_00688985(11, D_00B4C768);
        D_008932E4 = func_00688945(11, D_00B4C768);
    } else {
        D_008932E0 = func_00688985(12, D_00B4C768);
        D_008932E4 = func_00688945(12, D_00B4C768);
    }
    D_008932EC = local_4i->f02;
    D_00B4C758 = func_005D1F6B((S_005D1F6B_8 *)&D_008932E0, D_00BD27D8 + 112, 12, D_00B4C758);
    if (!D_00DB2454 && D_008932E0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008932E0->f00->f04) {
            if (!local_4i->f1A) {
                local_4i->f1A = 1;
                local_4i->f02 = 0;
            } else {
                local_4i->f00 = 0xffff;
            }
        }
    }
}
