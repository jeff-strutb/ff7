#include "game.h"

/* @draft 0x00442920 ff7 func_00442920 */
void func_00442920(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_009E1948) {
        local_E4o = 20;
        local_4i = (S_00428FFC_mC *)D_007CDE38;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("weapon/dia_u", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_009E1948, local_18e);
    }
}

/* @draft 0x004429B0 ff7 func_004429B0 */
void func_004429B0(int arg0, int arg1)
{
    D_009E194C = 0;
    func_004429CE(arg0, arg1);
}

/* @draft 0x004429CE ff7 func_004429CE */
void func_004429CE(int arg0, int arg1)
{
    s16 local_Cb[2];
    s16 local_8;
    S_004429CE_m4 *local_4i;

    D_00BEC990 = (S_0044246C_m50 *)func_00666D07();
    func_00442920();
    D_009E193C = arg1;
    D_009E1938 = arg0;
    local_4i = (S_004429CE_m4 *)(func_005BEBC0((int)func_00442AD7) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)&D_009E1930);
    func_005BFE39(arg0, (S_005BFE39_C *)((int)local_4i + 4));
    local_Cb[0] = local_4i->f04 - D_009E1930;
    local_Cb[1] = local_4i->f06 - 800 - D_009E1932;
    local_8 = local_4i->f08 - D_009E1934;
    func_005D2B8F((P_00A76A1C *)(int)local_Cb, (S_005D2B8F_C *)D_009E1900);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0xe00, 20);
}

/* @draft 0x00442AD7 ff7 func_00442AD7 */
void func_00442AD7(void)
{
    s16 local_48j[2];
    s16 local_44g;
    int unused_40a;
    s16 local_3C[2];
    s16 local_38d;
    int local_34b[8];
    S_00442AD7_m14 *local_14p;
    int unused_10k;
    s16 local_Cj;
    s16 local_8h;
    S_00442AD7_m4 *local_4i;

    local_4i = (S_00442AD7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_14p = (S_00442AD7_m14 *)(func_005BEBC0((int)func_004435D8) * 32 + (int)&D_00BECDC8[0].f00);
            local_14p->f04 = D_009E1930;
            local_14p->f06 = D_009E1932;
            local_14p->f08 = D_009E1934;
            func_00736F40(40, func_005C0035((P_009E5084 *)(D_009E193C * 0x1aec + (int)&D_00BD2828[0].f166)), 680, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 >= 0 && local_4i->f02 < 20) {
            local_14p = (S_00442AD7_m14 *)(func_005BEBC0((int)func_004436C6) * 32 + (int)&D_00BECDC8[0].f00);
            local_14p->f04 = D_009E1930;
            local_14p->f06 = D_009E1932;
            local_14p->f08 = D_009E1934;
            local_3C[0] = 0;
            local_3C[1] = 0;
            local_38d = 0xfa0;
            local_48j[0] = rand() % 0x640 - 800;
            local_48j[1] = rand() % 0x640 - 800;
            local_44g = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_48j, (S_00663133_8 *)(int)local_34b);
            func_006617FF((S_005D2B8F_C *)(int)local_34b, (P_009E5084 *)(int)local_3C, (P_00BADF18 *)(int)local_3C);
            local_14p->f04 += local_3C[0];
            local_14p->f06 += local_3C[1];
            local_14p->f08 += local_38d;
            local_14p->f0C = -local_3C[0] / 15;
            local_14p->f0E = -local_3C[1] / 15;
            local_14p->f10 = -local_38d / 15;
        }
        if (local_4i->f02 >= 10 && local_4i->f02 < 25) {
            for (local_Cj = 0; local_Cj < 4; local_Cj++) {
                local_14p = (S_00442AD7_m14 *)(func_005BEBC0((int)func_004437CE) * 32 + (int)&D_00BECDC8[0].f00);
                local_14p->f0C = rand() % 0x640 - 800;
                local_14p->f0E = 0;
                local_14p->f10 = rand() % 0x1000;
                local_14p->f1A = 0x1f40;
            }
        }
        if (local_4i->f02 >= 60 && (local_4i->f02 < 75 && !(local_4i->f02 % 5))) {
            local_14p = (S_00442AD7_m14 *)(func_005BEBC0((int)func_004434ED) * 32 + (int)&D_00BECDC8[0].f00);
            local_14p->f04 = D_009E1930;
            local_14p->f06 = D_009E1932;
            local_14p->f08 = D_009E1934;
        }
        if (local_4i->f02 == 30) {
            func_00736F40(41, func_005C0035((P_009E5084 *)(D_009E193C * 0x1aec + (int)&D_00BD2828[0].f166)), 302, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 >= 30 && local_4i->f02 < 60) {
            for (local_Cj = 0; local_Cj < 4; local_Cj++) {
                local_14p = (S_00442AD7_m14 *)(func_005BEBC0((int)func_00443C99) * 32 + (int)&D_00BECDC8[0].f00);
                local_8h = rand() % 0x1000;
                local_14p->f04 = D_009E1930 + (func_00661FBD(local_8h) * 600 >> 12);
                local_14p->f06 = D_009E1932 + (func_00661FF8(local_8h) * 600 >> 12);
                local_14p->f08 = D_009E1934;
                local_3C[0] = local_4i->f04 + (func_00661FBD(local_8h) * 0x7d0 >> 12);
                local_3C[1] = 0;
                local_38d = local_4i->f08 - (func_00661FF8(local_8h) * 0x7d0 >> 12);
                local_3C[0] = local_3C[0] - local_14p->f04;
                local_3C[1] = local_3C[1] - local_14p->f06;
                local_38d = local_38d - local_14p->f08;
                func_00663508((S_00663508_8 *)(int)local_3C, (S_00663508_C *)(int)local_3C);
                local_14p->f0C = local_3C[0] * 1000 >> 12;
                local_14p->f0E = local_3C[1] * 1000 >> 12;
                local_14p->f10 = local_38d * 1000 >> 12;
                local_14p->f16 = rand() % 2;
                local_14p->f14 = local_8h;
            }
        }
        if (local_4i->f02 >= 35 && local_4i->f02 < 50) {
            for (local_Cj = 0; local_Cj < 3; local_Cj++) {
                local_14p = (S_00442AD7_m14 *)(func_005BED02((int)func_00443E68) * 32 + (int)&D_00BEDA50[0].f00);
                local_8h = rand() % 0x1000;
                local_3C[0] = 0;
                local_3C[1] = -rand() % 0x4b0;
                local_38d = 0;
                local_48j[0] = rand() % 0x800 - 0x400;
                local_48j[1] = rand() % 0x1000;
                local_44g = 0;
                func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_34b);
                func_006617FF((S_005D2B8F_C *)(int)local_34b, (P_009E5084 *)(int)local_3C, (P_00BADF18 *)(int)local_3C);
                local_14p->f04 = local_4i->f04 + local_3C[0];
                local_14p->f06 = local_4i->f06 + local_3C[1];
                local_14p->f08 = local_4i->f08 + local_38d;
                local_14p->f0C = local_3C[0] / 4;
                local_14p->f0E = local_3C[1] / 4;
                local_14p->f10 = local_38d / 4;
                local_14p->f16 = rand() % 2;
            }
        }
        if (local_4i->f02 >= 40 && local_4i->f02 < 55) {
            for (local_Cj = 0; local_Cj < 3; local_Cj++) {
                local_14p = (S_00442AD7_m14 *)(func_005BEBC0((int)func_0044399F) * 32 + (int)&D_00BECDC8[0].f00);
                local_8h = rand() % 0x1000;
                local_3C[0] = 0;
                local_3C[1] = -rand() % 0x5dc;
                local_38d = 0;
                local_48j[0] = rand() % 0x800 - 0x400;
                local_48j[1] = rand() % 0x1000;
                local_44g = 0;
                func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_34b);
                func_006617FF((S_005D2B8F_C *)(int)local_34b, (P_009E5084 *)(int)local_3C, (P_00BADF18 *)(int)local_3C);
                local_14p->f04 = local_4i->f04 + local_3C[0];
                local_14p->f06 = local_4i->f06 + local_3C[1];
                local_14p->f08 = local_4i->f08 + local_38d;
                local_14p->f0C = local_3C[0] / 4;
                local_14p->f0E = local_3C[1] / 4;
                local_14p->f10 = local_38d / 4;
                local_14p->f16 = rand() % 2;
                local_14p->f18 = 12;
            }
        }
        if (local_4i->f02 == 60) {
            local_14p = (S_00442AD7_m14 *)(func_005BEBC0((int)func_00444003) * 32 + (int)&D_00BECDC8[0].f00);
            local_14p->f04 = D_009E1930;
            local_14p->f06 = D_009E1932;
            local_14p->f08 = D_009E1934;
            local_14p = (S_00442AD7_m14 *)(func_005BEBC0((int)func_004441C6) * 32 + (int)&D_00BECDC8[0].f00);
            local_14p->f04 = D_009E1930;
            local_14p->f06 = D_009E1932;
            local_14p->f08 = D_009E1934;
            local_3C[0] = 0;
            local_3C[1] = 0;
            local_38d = 0x4b0;
            func_006617FF((S_005D2B8F_C *)D_009E1900, (P_009E5084 *)(int)local_3C, (P_00BADF18 *)((int)local_14p + 12));
        }
        if (local_4i->f02 == 60) {
            D_009E1940 = local_4i->f04;
            D_009E1942 = 0xfc18;
            D_009E1944 = local_4i->f08;
            D_009E194C = 1;
        }
        if (local_4i->f02 == 70) {
            local_14p = (S_00442AD7_m14 *)(func_005BEBC0((int)func_0044460C) * 32 + (int)&D_00BECDC8[0].f00);
            func_00736F40(40, func_005C0035((P_009E5084 *)(D_009E193C * 0x1aec + (int)&D_00BD2828[0].f166)), 374, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 == 80) {
            func_00736F40(41, 0, 0, 0, 0, 0, 0, 0, 0);
            for (local_Cj = 0; local_Cj < 10; local_Cj++) {
                if (D_009E1938 & 1 << local_Cj) {
                    func_005C00C8(local_Cj);
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 90) {
            func_005BFBD5(0, 10);
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004434ED ff7 func_004434ED */
void func_004434ED(void)
{
    S_004434ED_m4 *local_4i;

    local_4i = (S_004434ED_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CDFC8 = func_00688905(0, D_009E1948);
    func_005D301C((P_009E5084 *)((int)local_4i + 4), (P_009E5084 *)D_007CDFD8, func_00661FF8(local_4i->f02 * 51) * 0x6000 >> 12, -1000);
    func_00662E1F(0, 0, 0);
    D_007CDFD2 = func_00661FF8(local_4i->f02 * 51) << 12 >> 12;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CDFC8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004435D8 ff7 func_004435D8 */
void func_004435D8(void)
{
    S_004435D8_m4 *local_4i;

    local_4i = (S_004435D8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CDFE0 = func_00688905(2, D_009E1948);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), func_00661FF8(local_4i->f02 * 12) * 0x6000 >> 12, -1000);
    func_00662E1F(0, 0, 0);
    D_007CDFEA = 0x1000 - (func_00661FF8(local_4i->f02 * 25) << 12 >> 12);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CDFE0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 80) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004436C6 ff7 func_004436C6 */
void func_004436C6(void)
{
    S_004436C6_m4 *local_4i;

    local_4i = (S_004436C6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CDFF8 = func_00688905(1, D_009E1948);
    func_005D301C((P_009E5084 *)((int)local_4i + 4), (P_009E5084 *)D_007CE008, func_00661FF8(local_4i->f02 * 68) * 0x800 >> 12, -1000);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CDFF8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004437CE ff7 func_004437CE */
void func_004437CE(void)
{
    int local_70j[8];
    int local_50h[4];
    int local_40g[2];
    int local_38d[2];
    int unused_30m;
    S_004437CE_m2C *local_2Cd;
    int unused_28h;
    int local_24m[9];

    local_2Cd = (S_004437CE_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CE020 = func_00688905(3, D_009E1948);
    func_00662792((S_00662792_8 *)((int)local_2Cd + 12), (S_00660E0B_8 *)(int)local_70j);
    D_009E18D8 = 0;
    D_009E18DA = 0;
    D_009E18DC = local_2Cd->f1A;
    func_006617FF((S_005D2B8F_C *)(int)local_70j, (P_009E5084 *)&D_009E18D8, (P_00BADF18 *)&D_009E18D8);
    D_009E18D8 += D_009E1930;
    D_009E18DA += D_009E1932;
    D_009E18DC += D_009E1934;
    func_0066239E((P_00B3F1F0 *)D_007CE030, (S_00663133_8 *)(int)local_50h);
    func_00661AF5((S_005D2B8F_C *)(int)local_70j, (S_005D2B8F_C *)(int)local_50h, (S_00663133_8 *)(int)local_50h);
    func_00662E50((S_005D2B8F_C *)(int)local_50h, (P_00A97BB4 *)D_007CE010);
    *(int *)((char *)local_40g + 2) = D_009E18D8;
    *(int *)((char *)local_40g + 6) = D_009E18DA;
    *(int *)((char *)local_38d + 2) = D_009E18DC;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_50h, (S_00660E0B_8 *)(int)local_24m);
    func_00663133((S_00663133_8 *)(int)local_24m);
    func_006631C7((S_00660E0B_8 *)(int)local_24m);
    func_00662E1F(0, 0, 0);
    D_007CE02A = func_00661FBD(local_2Cd->f02 * 68) << 12 >> 12;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CE020, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_2Cd->f1A -= 533;
        local_2Cd->f02++;
        if (local_2Cd->f02 == 15) {
            local_2Cd->f00 = 0xffff;
        }
    }
}

/* @draft 0x0044399F ff7 func_0044399F */
void func_0044399F(void)
{
    int local_Cb;
    int local_8;
    S_0044399F_m4 *local_4i;

    local_4i = (S_0044399F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 16;
    local_8 = 17;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x4000, 0);
    D_007CE038 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_009E1948);
    D_007CE03C = func_00688945(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_009E1948);
    D_007CE044 = local_4i->f02 >> 1;
    D_007CE042 = local_4i->f18 * 10;
    D_007CE041 = D_007CE042;
    D_007CE040 = D_007CE041;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE038, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f0C -= local_4i->f0C / 8;
        local_4i->f0E -= local_4i->f0E / 8;
        local_4i->f10 -= local_4i->f10 / 8;
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_009E194C) {
            local_4i->f18--;
            if (!local_4i->f18) {
                local_4i->f00 = 0xffff;
                return;
            }
            D_009E1928 = local_4i->f04 - D_009E1940;
            D_009E192A = local_4i->f06 - D_009E1942;
            D_009E192C = 0;
            D_009E1920 = func_006631F6(D_009E1928 * D_009E1928 + D_009E192A * D_009E192A);
            if (!D_009E1920) {
                local_4i->f00 = 0xffff;
                return;
            }
            if (D_009E1920 < 0x7d0) {
                D_009E1920 = (0x7d0 - D_009E1920) * 400 / 0x7d0;
                func_00663508((S_00663508_8 *)&D_009E1928, (S_00663508_C *)&D_009E1928);
                local_4i->f04 += D_009E1928 * D_009E1920 >> 12;
                local_4i->f06 += D_009E192A * D_009E1920 >> 12;
            }
        }
        if (D_007CE038) {
            local_4i->f02++;
            if (local_4i->f02 >= D_007CE038->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00443C99 ff7 func_00443C99 */
void func_00443C99(void)
{
    int local_60j[4];
    int local_50g[2];
    int local_48h[2];
    int local_40g;
    int local_3Cg;
    int local_38d;
    int local_34c;
    int local_30p;
    int local_2Cd;
    s16 local_28o;
    S_00443C99_m24 *local_24l;
    int local_20m[8];

    local_24l = (S_00443C99_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40g = 4;
    local_3Cg = 5;
    local_38d = 6;
    local_34c = 7;
    local_30p = 8;
    local_2Cd = 9;
    func_005D2B8F((P_00A76A1C *)((int)local_24l + 12), (S_005D2B8F_C *)(int)local_60j);
    D_007CE050 = (func_00661FF8(local_24l->f02 * 128) << 12 >> 12) + 0x1000;
    func_00662E50((S_005D2B8F_C *)(int)local_60j, (P_00A97BB4 *)D_007CE048);
    *(int *)((char *)local_50g + 2) = local_24l->f04;
    *(int *)((char *)local_50g + 6) = local_24l->f06;
    *(int *)((char *)local_48h + 2) = local_24l->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_60j, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    for (local_28o = 0; local_28o < 3; local_28o++) {
        D_007CE058 = func_00688905(*(int *)((char *)&local_40g + (local_24l->f16 * 3 + local_28o) * 4), D_009E1948);
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CE058, D_00BD27D8 + 112, 12, D_00BEC990);
    }
    if (D_00DB2454) {
    } else {
        local_24l->f04 += local_24l->f0C;
        local_24l->f06 += local_24l->f0E;
        local_24l->f08 += local_24l->f10;
        local_24l->f02++;
        if (local_24l->f02 == 8 || local_24l->f06 > 0) {
            local_24l->f00 = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one moving picture of the effect and slows it down.
 * HOW: The picture is placed at f04 with a size of 0x2800. When f16 is set the frame word gets
 *      the flag 0x8000 and the value 64 stands beside it. The speed loses an eighth for each
 *      frame, and the slot is freed after the last picture.
 * Entry: the task slot of the running effect in the second list (D_00BE44A4).
 * Exit: nothing. */
/* @implements 0x00443E68 ff7 func_00443E68 */
void func_00443E68(void)
{
    S_00443E68_m4 *local_4i;

    local_4i = (S_00443E68_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2800, 0);
    D_007CE068 = func_00688985(18, D_009E1948);
    D_007CE06C = func_00688945(18, D_009E1948);
    D_007CE074 = local_4i->f02;
    if (local_4i->f16) {
        *(u16 *)&D_007CE074 |= 0x8000;
        D_007CE076 = 64;
    }
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE068, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
        return;
    }
    local_4i->f0C -= local_4i->f0C / 8;
    local_4i->f0E -= local_4i->f0E / 8;
    local_4i->f10 -= local_4i->f10 / 8;
    local_4i->f04 += local_4i->f0C;
    local_4i->f06 += local_4i->f0E;
    local_4i->f08 += local_4i->f10;
    if (D_007CE068) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007CE068->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00444003 ff7 func_00444003 */
void func_00444003(void)
{
    int local_58j[4];
    int local_48h[2];
    int local_40f[2];
    s16 local_38c;
    S_00444003_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_00444003_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_007CE0A0, (S_005D2B8F_C *)(int)local_58j);
    func_00661AF5((S_005D2B8F_C *)D_009E1900, (S_005D2B8F_C *)(int)local_58j, (S_00663133_8 *)(int)local_58j);
    local_8h = 0x6000 - local_34e->f02 * 450;
    local_10a = local_8h;
    local_38c = local_34e->f02 <= 6 ? local_34e->f02 : 6;
    local_Ci = local_38c * 0x708;
    func_00662E50((S_005D2B8F_C *)(int)local_58j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_48h + 2) = local_34e->f04;
    *(int *)((char *)local_48h + 6) = local_34e->f06;
    *(int *)((char *)local_40f + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58j, (S_00660E0B_8 *)(int)local_30c);
    func_00663133((S_00663133_8 *)(int)local_30c);
    func_006631C7((S_00660E0B_8 *)(int)local_30c);
    func_00662E1F(0, 0, 0);
    D_007CE09A = func_00661FF8(local_34e->f02 * 51) * 0x800 >> 12;
    D_007CE090 = func_00688905(13, D_009E1948);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CE090, D_00BD27D8 + 112, 12, D_00BEC990);
    D_007CE090 = func_00688905(14, D_009E1948);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CE090, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004441C6 ff7 func_004441C6 */
void func_004441C6(void)
{
    int unused_54c[3];
    int local_48e[4];
    int local_38c[2];
    int local_30c[2];
    S_004441C6_m28 *local_28a;
    S_004441C6_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_004441C6_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_007CE0D8, (S_005D2B8F_C *)(int)local_48e);
    func_00661AF5((S_005D2B8F_C *)D_009E1900, (S_005D2B8F_C *)(int)local_48e, (S_00663133_8 *)(int)local_48e);
    func_00662E50((S_005D2B8F_C *)(int)local_48e, (P_00A97BB4 *)D_007CE0A8);
    *(int *)((char *)local_38c + 2) = local_24o->f04;
    *(int *)((char *)local_38c + 6) = local_24o->f06;
    *(int *)((char *)local_30c + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48e, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_007CE0C2 = func_00661FBD(local_24o->f02 * 51) * 128 >> 12;
    D_007CE0C8 = func_00688985(19, D_009E1948);
    D_007CE0CC = func_00688945(19, D_009E1948);
    D_007CE0B8 = func_00688905(10, D_009E1948);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CE0B8, D_00BD27D8 + 112, 12, D_00BEC990);
    D_007CE0B8 = func_00688905(11, D_009E1948);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CE0B8, D_00BD27D8 + 112, 12, D_00BEC990);
    D_007CE0B8 = func_00688905(12, D_009E1948);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CE0B8, D_00BD27D8 + 112, 12, D_00BEC990);
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), 0x4000, 0);
    D_007CE0D2 = func_00661FF8(local_24o->f02 * 51) * 128 >> 12;
    D_007CE0D1 = D_007CE0D2;
    D_007CE0D0 = D_007CE0D1;
    D_007CE0D4 = local_24o->f02 % 2;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE0C8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_24o->f04 += local_24o->f0C;
        local_24o->f06 += local_24o->f0E;
        local_24o->f08 += local_24o->f10;
        local_28a = (S_004441C6_m28 *)(func_005BEBC0((int)func_004444A1) * 32 + (int)&D_00BECDC8[0].f00);
        local_28a->f04 = local_24o->f04;
        local_28a->f06 = local_24o->f06;
        local_28a->f08 = local_24o->f08;
        local_24o->f02++;
        if (local_24o->f02 == 6) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x004444A1 ff7 func_004444A1 */
void func_004444A1(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004444A1_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004444A1_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CE080 = func_00688905(15, D_009E1948);
    if (local_34e->f02 > 2) {
        func_00662598((P_009E5084 *)D_007CE078, (S_005D2B8F_C *)(int)local_54j);
        func_00661AF5((S_005D2B8F_C *)D_009E1900, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
        local_8h = 0x6000 - local_34e->f02 * 600;
        local_Ci = local_8h;
        local_10 = local_Ci;
        func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
        *(int *)((char *)local_44h + 2) = local_34e->f04;
        *(int *)((char *)local_44h + 6) = local_34e->f06;
        *(int *)((char *)local_3C + 2) = local_34e->f08;
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
        func_00663133((S_00663133_8 *)(int)local_30b);
        func_006631C7((S_00660E0B_8 *)(int)local_30b);
        func_00662E1F(0, 0, 0);
        D_007CE08A = func_00661FF8(local_34e->f02 * 51) << 12 >> 12;
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CE080, D_00BD27D8 + 112, 12, D_00BEC990);
    }
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0044460C ff7 func_0044460C */
void func_0044460C(void)
{
    u8 local_8a;
    S_0044460C_m4 *local_4i;

    local_4i = (S_0044460C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *(s16 *)&local_8a = func_00661FF8(local_4i->f02 * 68) * 255 >> 12;
    D_00BEC990 = func_005BD3A6(local_8a, local_8a, local_8a);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}
