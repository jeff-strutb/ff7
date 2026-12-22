#include "game.h"

/* @draft 0x004DCE20 ff7 func_004DCE20 */
void func_004DCE20(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B365C0) {
        local_E4o = 15;
        local_4i = (S_00428FFC_mC *)D_00826078;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SYAKU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B365C0, local_18e);
    }
}

/* @draft 0x004DCEB0 ff7 func_004DCEB0 */
void func_004DCEB0(int arg0, int arg1)
{
    func_004DCE20();
    D_00B365B0 = 0;
    D_00B365BC = 8;
    D_00B365B8 = 8;
    func_004DCEE5(arg0, arg1);
}

/* @draft 0x004DCEE5 ff7 func_004DCEE5 */
void func_004DCEE5(int arg0, int arg1)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int unused_10m;
    S_004DCEE5_mC *local_Ch;
    s16 local_8g[2];
    s16 local_4i;

    D_00B365AC = arg0;
    local_Ch = (S_004DCEE5_mC *)(func_005BEBC0((int)func_004DD02D) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_Ch + 4));
    func_005D2EB0(arg0, (S_005D2EB0_C *)&D_00B365A0);
    local_8g[0] = D_00B365A0 - local_Ch->f04;
    local_1Ck = local_8g[0];
    local_8g[1] = D_00B365A2 - local_Ch->f06;
    local_18f = local_8g[1];
    local_4i = D_00B365A4 - local_Ch->f08;
    local_14d = local_4i;
    func_005D2B8F((P_00A76A1C *)(int)local_8g, (S_005D2B8F_C *)D_00B36580);
    func_00663370((P_00A21A58 *)(int)&local_1Ck, (P_00A21A58 *)(int)&local_1Ck);
    local_Ch->f0C = local_1Ck * 600 >> 12;
    local_Ch->f0E = local_18f * 600 >> 12;
    local_Ch->f10 = local_14d * 600 >> 12;
    local_Ch->f1E = arg1;
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 16);
}

/* @draft 0x004DD02D ff7 func_004DD02D */
void func_004DD02D(void)
{
    s16 local_48j[2];
    s16 local_44g;
    int local_40i;
    s16 local_3Ci[2];
    s16 local_38c;
    int local_34e[4];
    int local_24b[2];
    int local_1Cf[2];
    S_004DD02D_m14 *local_14a;
    int unused_10j;
    s16 local_Cj;
    int unused_8k;
    S_004DD02D_m4 *local_4i;

    local_4i = (S_004DD02D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_14a = (S_004DD02D_m14 *)(func_005BEBC0((int)func_004DD4B8) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a = (S_004DD02D_m14 *)(func_005BEBC0((int)func_004DD70E) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            func_00430CA2(372, local_4i->f1E, 64);
        }
        if (local_4i->f02 == 20) {
            local_14a = (S_004DD02D_m14 *)(func_005BEBC0((int)func_004DD801) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a = (S_004DD02D_m14 *)(func_005BEBC0((int)func_004DD9B4) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f04;
            local_14a->f06 = local_4i->f06;
            local_14a->f08 = local_4i->f08;
            local_14a->f0C = local_4i->f0C;
            local_14a->f0E = local_4i->f0E;
            local_14a->f10 = local_4i->f10;
            func_00430CA2(374, local_4i->f1E, 64);
        }
        if (local_4i->f02 == 20) {
            func_005BEBC0((int)func_004DD416);
        }
        if (local_4i->f02 == 54) {
            func_005BFBD5(0, 16);
        }
        if (local_4i->f02 > 36 && local_4i->f02 < 44) {
            for (local_Cj = 0; local_Cj < 10; local_Cj++) {
                if (D_00B365AC & 1 << local_Cj) {
                    local_14a = (S_004DD02D_m14 *)(func_005BED02((int)func_004DD5FE) * 32 + (int)&D_00BEDA50[0].f00);
                    func_005D2D70(local_Cj, D_00BD2828[local_Cj].f2B, (P_00BADF18 *)((int)local_14a + 4));
                    local_3Ci[1] = 80;
                    local_38c = 0;
                    local_3Ci[0] = local_38c;
                    local_48j[0] = rand() % 0x1000;
                    local_44g = rand() % 0x1000;
                    local_48j[1] = 0;
                    func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_34e);
                    *(int *)((char *)local_1Cf + 2) = 0;
                    *(int *)((char *)local_24b + 6) = *(int *)((char *)local_1Cf + 2);
                    *(int *)((char *)local_24b + 2) = *(int *)((char *)local_24b + 6);
                    func_00663133((S_00663133_8 *)(int)local_34e);
                    func_006631C7((S_00660E0B_8 *)(int)local_34e);
                    func_00662A63((P_009E5084 *)(int)local_3Ci, (S_00662A63_C *)((int)local_14a + 12), (int *)(int)&local_40i);
                }
            }
        }
        if (local_4i->f02 == 40) {
            for (local_Cj = 0; local_Cj < 10; local_Cj++) {
                if (D_00B365AC & 1 << local_Cj) {
                    func_005C00C8(local_Cj);
                }
            }
            func_00430CA2(250, -1, 64);
        }
        if (local_4i->f02 > 20) {
            D_00BEC852 += 16 - local_4i->f02 % 2 * 32;
        }
        local_4i->f02++;
        if (local_4i->f02 == 70) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DD416 ff7 func_004DD416 */
void func_004DD416(void)
{
    S_004DD416_m4 *local_4i;

    local_4i = (S_004DD416_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00B365B0, 0, 0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 16) {
            D_00B365B0 += 15;
        }
        if (local_4i->f02 > 34) {
            D_00B365B0 -= 15;
        }
        local_4i->f02++;
        if (local_4i->f02 == 50) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DD4B8 ff7 func_004DD4B8 */
void func_004DD4B8(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004DD4B8_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004DD4B8_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00826200 = func_00688905(6, D_00B365C0);
    func_00662598((P_009E5084 *)D_008261F8, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B36580, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
    local_8h = local_34e->f02 * 0x5dc;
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
    D_0082620A = local_34e->f02 * 256;
    D_00B365A8 = func_005D1B14((S_005D1B14_8 *)&D_00826200, D_00BD27D8 + 112, 12, D_00B365A8);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DD5FE ff7 func_004DD5FE */
void func_004DD5FE(void)
{
    S_004DD5FE_m4 *local_4i;

    local_4i = (S_004DD5FE_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_00826228 = func_00688985(14, D_00B365C0);
    D_0082622C = func_00688945(14, D_00B365C0);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x4000, 0);
    D_00826234 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00826228, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_00826228) {
            local_4i->f02++;
            if (local_4i->f02 >= D_00826228->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x004DD70E ff7 func_004DD70E */
void func_004DD70E(void)
{
    s16 local_8a;
    S_004DD70E_m4 *local_4i;

    local_4i = (S_004DD70E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00826238 = func_00688985(11, D_00B365C0);
    D_0082623C = func_00688945(11, D_00B365C0);
    local_8a = func_00661FF8(local_4i->f02 * 51) * 128 >> 12;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_8a * 128 + 0x1000, 0);
    D_00826244 = local_4i->f02 % 2;
    D_00B365A8 = func_005D1F6B((S_005D1F6B_8 *)&D_00826238, D_00BD27D8 + 112, 12, D_00B365A8);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DD801 ff7 func_004DD801 */
void func_004DD801(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004DD801_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004DD801_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_00826258, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B36580, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
    local_8h = 0x4000 - local_34e->f02 * 300;
    local_10 = local_8h;
    local_Ci = local_34e->f02 * 900;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_00826252 = 0x1000 - D_00B365BC * 256;
    D_00826248 = func_00688905(0, D_00B365C0);
    D_00B365A8 = func_005D1B14((S_005D1B14_8 *)&D_00826248, D_00BD27D8 + 112, 12, D_00B365A8);
    D_00826248 = func_00688905(1, D_00B365C0);
    D_00B365A8 = func_005D1B14((S_005D1B14_8 *)&D_00826248, D_00BD27D8 + 112, 12, D_00B365A8);
    if (D_00DB2454) {
    } else {
        if (local_34e->f02 > 12) {
            D_00B365BC--;
        }
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DD9B4 ff7 func_004DD9B4 */
void func_004DD9B4(void)
{
    int unused_4Cf;
    int local_48e[4];
    int local_38c[2];
    int local_30c[2];
    S_004DD9B4_m28 *local_28a;
    S_004DD9B4_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_004DD9B4_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00826280 = func_00688985(11, D_00B365C0);
    D_00826284 = func_00688945(11, D_00B365C0);
    func_00662598((P_009E5084 *)D_00826290, (S_005D2B8F_C *)(int)local_48e);
    func_00661AF5((S_005D2B8F_C *)D_00B36580, (S_005D2B8F_C *)(int)local_48e, (S_00663133_8 *)(int)local_48e);
    func_00662E50((S_005D2B8F_C *)(int)local_48e, (P_00A97BB4 *)D_00826260);
    *(int *)((char *)local_38c + 2) = local_24o->f04;
    *(int *)((char *)local_38c + 6) = local_24o->f06;
    *(int *)((char *)local_30c + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48e, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0082627A = D_00B365B8 * 16;
    D_00826270 = func_00688905(2, D_00B365C0);
    D_00B365A8 = func_005D1B14((S_005D1B14_8 *)&D_00826270, D_00BD27D8 + 112, 12, D_00B365A8);
    D_00826270 = func_00688905(3, D_00B365C0);
    D_00B365A8 = func_005D1B14((S_005D1B14_8 *)&D_00826270, D_00BD27D8 + 112, 12, D_00B365A8);
    D_00826270 = func_00688905(4, D_00B365C0);
    D_00B365A8 = func_005D1B14((S_005D1B14_8 *)&D_00826270, D_00BD27D8 + 112, 12, D_00B365A8);
    func_005D2AB4((P_009E5084 *)((int)local_24o + 4), 0x4000, 0);
    D_0082628A = D_00B365B8 * 20;
    D_00826289 = D_0082628A;
    D_00826288 = D_00826289;
    D_0082628C = local_24o->f02 % 2;
    D_00B365A8 = func_005D1F6B((S_005D1F6B_8 *)&D_00826280, D_00BD27D8 + 112, 12, D_00B365A8);
    if (D_00DB2454) {
    } else {
        local_24o->f04 += local_24o->f0C;
        local_24o->f06 += local_24o->f0E;
        local_24o->f08 += local_24o->f10;
        if (!(local_24o->f02 % 2)) {
            local_28a = (S_004DD9B4_m28 *)(func_005BEBC0((int)func_004DE1E3) * 32 + (int)&D_00BECDC8[0].f00);
            local_28a->f04 = local_24o->f04;
            local_28a->f06 = local_24o->f06;
            local_28a->f08 = local_24o->f08;
        }
        if (local_24o->f06 < 0) {
            local_28a = (S_004DD9B4_m28 *)(func_005BEBC0((int)func_004DDE0F) * 32 + (int)&D_00BECDC8[0].f00);
            local_28a->f04 = local_24o->f04;
            local_28a->f08 = local_24o->f08;
            local_28a->f06 = 0;
            D_00B365B4 = rand() % 0x1000;
            local_28a->f0C = func_00661FBD(D_00B365B4) * 120 >> 12;
            local_28a->f10 = func_00661FF8(D_00B365B4) * 120 >> 12;
            local_28a->f0E = -rand() % 300 - 50;
            local_28a->f16 = rand() % 7;
            if (!(local_24o->f02 % 3)) {
                local_28a = (S_004DD9B4_m28 *)(func_005BEBC0((int)func_004DE089) * 32 + (int)&D_00BECDC8[0].f00);
                local_28a->f04 = local_24o->f04 + rand() % 0xfa0 + (-0x7d0);
                local_28a->f08 = local_24o->f08 + rand() % 0xfa0 + (-0x7d0);
                local_28a->f06 = 0;
                local_28a->f16 = rand() % 4;
            }
        }
        if (local_24o->f02 > 12) {
            D_00B365B8--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DDE0F ff7 func_004DDE0F */
void func_004DDE0F(void)
{
    s16 local_58j[2];
    s16 local_54g;
    int local_50h[8];
    s16 local_30g;
    s16 local_2Cg;
    s16 local_28e[2];
    s16 local_24c;
    s16 local_20p;
    s16 local_1Cd[8];
    s16 local_Cj;
    int local_8h;
    S_004DDE0F_m4 *local_4i;

    local_4i = (S_004DDE0F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008261B8 = func_00688985(13, D_00B365C0);
    D_008261BC = func_00688945(13, D_00B365C0);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 12 ? 8 : 20 - local_4i->f02;
    local_58j[1] = 0;
    local_58j[0] = local_58j[1];
    local_54g = local_4i->f14;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x2000;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_008261C4 = local_4i->f16;
    D_008261C3 = local_30g - 8 ? 46 : 44;
    D_008261C2 = local_30g * 16;
    D_008261C1 = D_008261C2;
    D_008261C0 = D_008261C1;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008261B8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (local_4i->f06 > 0) {
            local_4i->f06 = 0;
            local_4i->f0E *= -1;
        }
        local_4i->f0E += 20;
        local_4i->f14 += 512;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DE089 ff7 func_004DE089 */
void func_004DE089(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_004DE089_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_004DE089_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cj[1] = 0;
    local_4Cj[0] = local_4Cj[1];
    local_48e = local_24o->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cj, (S_00663133_8 *)(int)local_44c);
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)D_008261C8);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_008261E2 = 128 - local_24o->f02 * 6;
    D_008261D8 = func_00688905(D_008261E8[local_24o->f16], D_00B365C0);
    D_00B365A8 = func_005D1B14((S_005D1B14_8 *)&D_008261D8, D_00BD27D8 + 112, 12, D_00B365A8);
    if (D_00DB2454) {
    } else {
        local_24o->f06 -= 200;
        local_24o->f14 += 256;
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x004DE1E3 ff7 func_004DE1E3 */
void func_004DE1E3(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_004DE1E3_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004DE1E3_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00826218 = func_00688905(5, D_00B365C0);
    if (local_34e->f02 > 2) {
        func_00662598((P_009E5084 *)D_00826210, (S_005D2B8F_C *)(int)local_54j);
        func_00661AF5((S_005D2B8F_C *)D_00B36580, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
        local_8h = 0x4000 - local_34e->f02 * 400;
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
        D_00826222 = local_34e->f02 * 200;
        D_00B365A8 = func_005D1B14((S_005D1B14_8 *)&D_00826218, D_00BD27D8 + 112, 12, D_00B365A8);
    }
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}
