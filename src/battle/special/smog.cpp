#include "game.h"

/* @draft 0x00540A80 ff7 func_00540A80 */
void func_00540A80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5C2E8) {
        local_E4o = 10;
        local_4i = (S_00428FFC_mC *)D_0089A078;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SMOG", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5C2E8, local_18e);
    }
}

/* @draft 0x00540B10 ff7 func_00540B10 */
void func_00540B10(int arg0, int arg1)
{
    func_00540A80();
    func_00540B2A(arg0, arg1);
}

/* @draft 0x00540B2A ff7 func_00540B2A */
void func_00540B2A(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_00540B5A);
    func_00430CA2(138, arg1, 64);
}

/* @draft 0x00540B5A ff7 func_00540B5A */
void func_00540B5A(int arg0, int arg1)
{
    S_00540B5A_m4 *local_4i;

    local_4i = (S_00540B5A_m4 *)(func_005BEBC0((int)func_00540BD0) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f18 = arg0;
}

/* @draft 0x00540BD0 ff7 func_00540BD0 */
void func_00540BD0(void)
{
    int unused_4C;
    s16 local_48g[2];
    s16 local_44e;
    S_00540BD0_m40 *local_40g;
    int unused_3Cb;
    s16 local_38a;
    s16 local_34p[2];
    s16 local_30a;
    S_00540BD0_m2C *local_2Cb;
    int unused_28g;
    int local_24m[9];

    local_2Cb = (S_00540BD0_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_2Cb->f02) {
            local_34p[0] = local_2Cb->f0C - local_2Cb->f04;
            local_34p[1] = local_2Cb->f0E - local_2Cb->f06;
            local_30a = local_2Cb->f10 - local_2Cb->f08;
            func_005D2B8F((P_00A76A1C *)(int)local_34p, (S_005D2B8F_C *)(int)local_24m);
            local_48g[0] = 0;
            local_48g[1] = 0;
            local_44e = 300;
            func_006617FF((S_005D2B8F_C *)(int)local_24m, (P_009E5084 *)(int)local_48g, (P_00BADF18 *)(int)local_48g);
            for (local_38a = 0; local_38a < 6; local_38a++) {
                local_40g = (S_00540BD0_m40 *)(func_005BEBC0((int)func_00541649) * 32 + (int)&D_00BECDC8[0].f00);
                local_40g->f0C = local_34p[0] / 14;
                local_40g->f0E = local_34p[1] / 14;
                local_40g->f10 = local_30a / 14;
                local_40g->f04 = local_2Cb->f04 + local_48g[0] * (6 - local_38a);
                local_40g->f06 = local_2Cb->f06 + local_48g[1] * (6 - local_38a);
                local_40g->f08 = local_2Cb->f08 + local_44e * (6 - local_38a);
                local_40g->f14 = local_38a;
            }
        }
        if (local_2Cb->f02 == 8) {
            local_40g = (S_00540BD0_m40 *)(func_005BEBC0((int)func_00541123) * 32 + (int)&D_00BECDC8[0].f00);
            local_40g->f04 = local_2Cb->f0C + rand() % 600 + (-300);
            local_40g->f06 = local_2Cb->f0E + rand() % 600 + (-300);
            local_40g->f08 = local_2Cb->f10 + rand() % 600 + (-300);
            local_40g->f16 = 1;
            for (local_38a = 0; local_38a < 4; local_38a++) {
                local_40g = (S_00540BD0_m40 *)(func_005BEBC0((int)func_00541123) * 32 + (int)&D_00BECDC8[0].f00);
                local_40g->f04 = local_2Cb->f0C + rand() % 0x4b0 + (-600);
                local_40g->f06 = local_2Cb->f0E + rand() % 0x4b0 + (-600);
                local_40g->f08 = local_2Cb->f10 + rand() % 0x4b0 + (-600);
                local_40g->f16 = 0;
            }
            for (local_38a = 0; local_38a < 12; local_38a++) {
                local_40g = (S_00540BD0_m40 *)(func_005BEBC0((int)func_0054123C) * 32 + (int)&D_00BECDC8[0].f00);
                local_40g->f04 = local_2Cb->f0C;
                local_40g->f06 = local_2Cb->f0E;
                local_40g->f08 = local_2Cb->f10;
                local_48g[0] = 0;
                local_48g[1] = 0;
                local_44e = 200;
                local_34p[0] = rand() % 0x1000;
                local_34p[1] = rand() % 0x1000;
                local_30a = 0;
                func_00662598((P_009E5084 *)(int)local_34p, (S_005D2B8F_C *)(int)local_24m);
                func_006617FF((S_005D2B8F_C *)(int)local_24m, (P_009E5084 *)(int)local_48g, (P_00BADF18 *)((int)local_40g + 12));
                local_40g->f16 = 0;
            }
        }
        if (local_2Cb->f02 > 8 && local_2Cb->f02 < 28) {
            local_40g = (S_00540BD0_m40 *)(func_005BEBC0((int)func_00541123) * 32 + (int)&D_00BECDC8[0].f00);
            local_40g->f04 = local_2Cb->f0C + rand() % 1000 + (-500);
            local_40g->f06 = local_2Cb->f0E + rand() % 1000 + (-500);
            local_40g->f08 = local_2Cb->f10 + rand() % 1000 + (-500);
            local_40g->f16 = 6;
            local_40g = (S_00540BD0_m40 *)(func_005BEBC0((int)func_00541123) * 32 + (int)&D_00BECDC8[0].f00);
            local_40g->f04 = local_2Cb->f0C + rand() % 1000 + (-500);
            local_40g->f06 = local_2Cb->f0E + rand() % 1000 + (-500);
            local_40g->f08 = local_2Cb->f10 + rand() % 1000 + (-500);
            local_40g->f16 = rand() % 4 + 2;
        }
        if (local_2Cb->f02 == 25) {
            func_005C00C8(local_2Cb->f18);
        }
        local_2Cb->f02++;
        if (local_2Cb->f02 == 30) {
            local_2Cb->f00 = 0xffff;
        }
    }
}

/* @draft 0x00541123 ff7 func_00541123 */
void func_00541123(void)
{
    S_00541123_m4 *local_4i;

    local_4i = (S_00541123_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), D_0089A150[local_4i->f16], 0);
    D_0089A14C = local_4i->f02;
    D_0089A140 = func_00688985(D_0089A160[local_4i->f16], D_00B5C2E8);
    if (local_4i->f16 != 6) {
        D_0089A144 = func_00688945(D_0089A160[local_4i->f16], D_00B5C2E8);
    } else {
        D_0089A144 = func_00428470(3, D_0099F688);
    }
    D_00B5C2E4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089A140, D_00BD27D8 + 112, 12, D_00B5C2E4);
    if (!D_00DB2454 && D_0089A140) {
        local_4i->f02++;
        if (local_4i->f02 == D_0089A140->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054123C ff7 func_0054123C */
void func_0054123C(void)
{
    S_0054123C_m4 *local_4i;

    local_4i = (S_0054123C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    func_00666D40();
    func_00541386(8, local_4i->f16, 800, 120 - local_4i->f02 * 6);
    local_4i->f16 += 256;
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0C -= local_4i->f0C / 8;
        local_4i->f0E -= local_4i->f0E / 8;
        local_4i->f10 -= local_4i->f10 / 8;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00541386 ff7 func_00541386 */
void func_00541386(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    P_00824EA0 *local_4Cl;
    int local_48j;
    int local_44g;
    s16 local_40i;
    S_00541386_m3C *local_3Ci;
    s16 local_38f[2];
    s16 local_34g;
    s16 local_30d[2];
    s16 local_2Ch;
    s16 local_28b;
    s16 local_24c[2];
    s16 local_20p;
    s16 local_1Cc[2];
    s16 local_18a;
    int local_14n;
    s16 local_10o;
    s16 local_Ck;
    int local_8i;
    s16 local_4i;

    local_14n = arg3 << 16 | 0x2e000000 | arg3 * 256 | arg3;
    local_10o = 0;
    local_40i = 0x78c8;
    local_3Ci = (S_00541386_m3C *)func_00666D07();
    *(u8 *)((char *)local_3Ci + 7) |= 2;
    local_3Ci->f00 = local_3Ci->f00 & 0xffffff | 0x9000000;
    *(u8 *)((char *)local_3Ci + 7) = 44;
    local_4Cl = func_00688945(9, D_00B5C2E8);
    if (local_4Cl) {
        func_00666D6A(11, 1, (S_00428FFC_mC *)local_4Cl);
    }
    for (local_28b = 0; local_28b < 8; local_28b++) {
        local_4i = func_00661FF8(arg1 + local_28b * arg2) * arg0 >> 12;
        local_Ck = func_00661FF8(arg1 + (local_28b + 1) * arg2) * arg0 >> 12;
        local_1Cc[0] = local_4i - 64;
        local_24c[0] = local_4i + 64;
        local_30d[0] = local_Ck - 64;
        local_38f[0] = local_Ck + 64;
        local_24c[1] = local_28b * 128 / 8 - 64;
        local_1Cc[1] = local_24c[1];
        local_38f[1] = (local_28b + 1) * 128 / 8 - 64;
        local_30d[1] = local_38f[1];
        local_1Cc[0] <<= 3;
        local_24c[0] <<= 3;
        local_30d[0] <<= 3;
        local_38f[0] <<= 3;
        local_1Cc[1] <<= 3;
        local_24c[1] <<= 3;
        local_30d[1] <<= 3;
        local_38f[1] <<= 3;
        local_34g = 0;
        local_2Ch = local_34g;
        local_20p = local_2Ch;
        local_18a = local_20p;
        local_44g = func_006679A5((P_00A2AB88 *)(int)local_1Cc, (S_006672BF_C *)(int)local_24c, (S_006672BF_10 *)(int)local_30d, (S_006672BF_14 *)(int)local_38f, (int)&local_8i, (int *)(int)&local_48j);
        if (local_44g > 0) {
            local_3Ci->f00 = 0x9000000;
            local_3Ci->f04 = local_14n;
            local_3Ci->f1C = 0;
            local_3Ci->f0C = 0;
            local_3Ci->f24 = 128;
            local_3Ci->f14 = 128;
            local_3Ci->f15 = local_28b * 128 / 8;
            local_3Ci->f0D = local_3Ci->f15;
            local_3Ci->f25 = (local_28b + 1) * 128 / 8;
            local_3Ci->f1D = local_3Ci->f25;
            local_3Ci->f16 = local_10o;
            local_3Ci->f0E = local_40i;
            func_00669EEE((S_00669EEE_m64 *)local_3Ci);
        }
    }
    D_00B5C2E4 = (S_0044246C_m50 *)local_3Ci;
}

/* @draft 0x00541649 ff7 func_00541649 */
void func_00541649(void)
{
    S_00541649_m4 *local_4i;

    local_4i = (S_00541649_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089A180 = func_00688985(0, D_00B5C2E8);
    D_0089A184 = func_00688945(0, D_00B5C2E8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), D_0089A190[local_4i->f14] * 6 >> 2, 0);
    D_0089A18A = 128 - local_4i->f02 * 4;
    D_0089A189 = D_0089A18A;
    D_0089A188 = D_0089A189;
    D_00B5C2E4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089A180, D_00BD27D8 + 112, 12, D_00B5C2E4);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 8) {
            local_4i->f00 = 0xffff;
        }
    }
}
