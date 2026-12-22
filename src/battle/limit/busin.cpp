#include "game.h"

/* @draft 0x0046B630 ff7 func_0046B630 */
void func_0046B630(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A452E8) {
        local_E4o = 16;
        local_4i = (S_00428FFC_mC *)D_007E3938;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/BUSIN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A452E8, local_18e);
    }
}

/* @draft 0x0046B6C0 ff7 func_0046B6C0 */
int func_0046B6C0(int arg0, int arg1)
{
    func_0046B630();
    D_00A452EC = 0;
    D_00A43928 = 0;
    D_00A452C0 = 128;
    D_00A4393C = 0;
    D_00A43974 = 0;
    D_00A43924 = 0;
    D_00A43960 = 0x2000;
    D_00A43964 = 0;
    D_00A43968 = 0;
    D_00A439A0 = 0x2000;
    D_00A4399C = D_00A439A0;
    D_00A43998 = D_00A4399C;
    D_00A43948 = 0x2000;
    D_00A43944 = D_00A43948;
    D_00A43940 = D_00A43944;
    D_00A43980 = 256;
    D_00A43988 = 0x400;
    D_00A43984 = D_00A43988;
    D_00A452B8 = 0;
    D_00A452B4 = D_00A452B8;
    D_00A452B0 = D_00A452B4;
    D_00A439A8 = 0;
    D_00A43958 = 0;
    D_00A43994 = 64;
    func_0046B7CD(arg0, arg1);
    return 0;
}

/* @draft 0x0046B7CD ff7 func_0046B7CD */
void func_0046B7CD(int arg0, int arg1)
{
    int unused_10a[2];
    S_0046B7CD_m8 *local_8;
    s16 local_4i;

    D_00A43954 = arg0;
    D_00A43970 = arg1;
    func_005BFE39(arg0, (S_005BFE39_C *)D_00A43930);
    local_8 = (S_0046B7CD_m8 *)(func_005BEBC0((int)func_0046B97B) * 32 + (int)&D_00BECDC8[0].f00);
    local_8->f04 = D_00BD2828[arg1].f166;
    local_8->f06 = D_00BD2828[arg1].f168;
    local_8->f08 = D_00BD2828[arg1].f16A;
    local_8->f0C = D_00BD2828[D_00BF7518[0]].f166;
    local_8->f0E = D_00BD2828[D_00BF7518[0]].f168;
    local_8->f10 = D_00BD2828[D_00BF7518[0]].f16A;
    local_4i = D_00BD2828[D_00BF7518[0]].f12 + 0x5dc;
    local_8->f10 += local_8->f08 > local_8->f10 ? local_4i : -local_4i;
    local_8->f0C = (local_8->f0C - local_8->f04) / 4;
    local_8->f10 = (local_8->f10 - local_8->f08) / 4;
    D_00BF7579 = 0;
    D_00BF757A = D_00BF7579;
    D_00BF7578 = 96;
    func_005BFBD5(0x1000, 10);
    D_00BEC99C = 1;
    func_0046E490();
}

/* @draft 0x0046B97B ff7 func_0046B97B */
void func_0046B97B(void)
{
    int local_54i;
    s16 local_50j[2];
    s16 local_4Cj;
    int local_48h[4];
    int local_38e[2];
    int local_30g[2];
    S_0046B97B_m28 *local_28;
    int unused_24o;
    S_004FAA1C_m14 *local_20b;
    s16 local_1Cf;
    s16 local_18p;
    s16 local_14a;
    s16 local_10n[2];
    s16 local_Cj;
    S_0046B97B_m8 *local_8h;
    s16 local_4i;

    local_8h = (S_0046B97B_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8h->f02) {
            func_0073BEB3(654, 0);
            func_0073BEB3(577, 0);
            func_0073BEB3(645, 0);
        }
        if (local_8h->f02 >= 69 && local_8h->f02 < 72) {
            D_00BD2828[D_00A43970].f166 += local_8h->f0C;
            D_00BD2828[D_00A43970].f16A += local_8h->f10;
            func_0046D4C8((S_0046D4C8_8 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166), 200, -100, 2);
        }
        if (local_8h->f02 == 69) {
            func_00736F40(40, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 26, 0, 0, 0, 0, 0, 0);
        }
        if (local_8h->f02 == 18 || (local_8h->f02 == 185 || local_8h->f02 == 245)) {
            D_00BE3A70[D_00A43970].f0C |= 2;
        }
        if (local_8h->f02 == 60 || (local_8h->f02 == 235 || local_8h->f02 == 270)) {
            D_00BE3A70[D_00A43970].f0C &= 0xfffc;
        }
        if (!local_8h->f02) {
            local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046D938) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(D_00A43970, D_00BD2828[D_00A43970].f2B, (P_00BADF18 *)((int)local_28 + 4));
            local_28->f06 = 0;
            func_00736F40(40, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 654, 0, 0, 0, 0, 0, 0);
        }
        if (local_8h->f02 == 20) {
            local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046D0E7) * 32 + (int)&D_00BECDC8[0].f00);
            local_28->f18 = 0x6000;
            func_00736F40(41, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 392, 0, 0, 0, 0, 0, 0);
        }
        if (local_8h->f02 == 30) {
            func_00736F40(40, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 0, 0, 0, 0, 0, 0, 0);
        }
        if (local_8h->f02 == 185) {
            local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046E02A) * 32 + (int)&D_00BECDC8[0].f00);
            local_28->f18 = 128;
        }
        if (local_8h->f02 == 185) {
            func_00736F40(40, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 577, 0, 0, 0, 0, 0, 0);
        }
        if (local_8h->f02 == 219) {
            func_00736F40(40, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 393, 0, 0, 0, 0, 0, 0);
        }
        if (local_8h->f02 == 171) {
            local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046DD6A) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(D_00A43970, D_00BD2828[D_00A43970].f2B, (P_00BADF18 *)((int)local_28 + 4));
            local_28->f06 = 0;
            func_00736F40(40, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 48, 0, 0, 0, 0, 0, 0);
        }
        if (local_8h->f02 >= 171 && local_8h->f02 < 181) {
            func_005D2D70(D_00A43970, D_00BD2828[D_00A43970].f36, (P_00BADF18 *)(int)local_10n);
            func_0046D4C8((S_0046D4C8_8 *)(int)local_10n, 100, 100, 1);
        }
        if (local_8h->f02 == 169) {
            local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046CDA6) * 32 + (int)&D_00BECDC8[0].f00);
            local_28->f04 = 0;
            local_28->f06 = 0xfc18;
            local_28->f08 = 0x3e80;
        }
        if (local_8h->f02 == 250) {
            func_005BEBC0((int)func_0046E3D1);
        }
        if (D_00A439A8 < 15 && local_8h->f02 == D_007E3B88[D_00A439A8] + 42) {
            D_00A43920 = D_00BF7518[D_00A439A8];
            D_00A43978 = D_00BD2828[D_00A43920].f166;
            D_00A4397A = D_00BD2828[D_00A43920].f168;
            D_00A4397C = D_00BD2828[D_00A43920].f16A;
            if (D_00A4397C < local_8h->f08) {
                D_00A43938 = 0;
            } else {
                D_00A43938 = 0x800;
            }
            local_14a = D_00BD2828[D_00A43920].f12 + 0x5dc;
            D_00A43918 = D_00A43978 + (func_00661FF8(D_00A43938) * local_14a >> 12);
            D_00A4391A = 0;
            D_00A4391C = D_00A4397C + (func_00661FBD(D_00A43938) * local_14a >> 12);
            D_00BD2828[D_00A43970].f166 = D_00A43918;
            D_00BD2828[D_00A43970].f168 = D_00A4391A;
            D_00BD2828[D_00A43970].f16A = D_00A4391C;
            D_00BD2828[D_00A43970].f15E = 0;
            D_00BD2828[D_00A43970].f160 = D_00A43938;
            D_00BD2828[D_00A43970].f162 = 0;
            D_00A43958 = D_007E3BA8[D_00A439A8] - D_007E3B88[D_00A439A8];
            func_005BF2F8(D_00A43970, -1, 800, 0x208020, 4, D_007E3B8A[D_00A439A8] - D_007E3B88[D_00A439A8]);
            func_005D2D70(D_00A43970, D_00BD2828[D_00A43970].f36, (P_00BADF18 *)(int)local_10n);
            func_0046D4C8((S_0046D4C8_8 *)(int)local_10n, 200, -100, 4);
        }
        if (D_00A43958 > 0) {
            D_00A43958--;
            if (!D_00A43958) {
                local_20b = func_005BFA10(10);
                local_20b->f00 = D_00A43920;
                local_20b->f10 = D_00A439A8;
                local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046D72E) * 32 + (int)&D_00BECDC8[0].f00);
                local_28->f1C = D_00A43920;
                local_28->f18 = D_007E3C08[D_00A439A8];
                local_28->f14 = D_007E3C28[D_00A439A8];
                if (D_00A439A8 != 14) {
                    local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046C962) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(D_00A43920, D_00BD2828[D_00A43920].f2B, (P_00BADF18 *)((int)local_28 + 4));
                    local_14a = D_007E3BE8[D_00A439A8];
                    if (local_14a == -1) {
                        local_50j[0] = 0x400;
                        local_50j[1] = 0;
                        local_4Cj = 0;
                    } else {
                        local_50j[0] = 0;
                        local_50j[1] = D_00A43938;
                        local_4Cj = local_14a;
                    }
                    local_28->f0C = local_50j[0];
                    local_28->f0E = local_50j[1];
                    local_28->f10 = local_4Cj;
                    local_28->f18 = D_007E3BC8[D_00A439A8];
                    local_28->f1A = 0;
                    local_28->f14 = 4;
                    local_18p = D_007E3C48[D_00A439A8];
                    if (local_18p > 0) {
                        local_18p <<= 1;
                        local_14a = 0x1000 / local_18p;
                        for (local_1Cf = 0; local_1Cf < local_18p; local_1Cf++) {
                            local_4i = rand() % 200 + 200;
                            local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046CC38) * 32 + (int)&D_00BECDC8[0].f00);
                            func_005D2D70(D_00A43920, D_00BD2828[D_00A43920].f2B, (P_00BADF18 *)((int)local_28 + 4));
                            local_10n[0] = func_00661FF8(local_1Cf * local_14a) * local_4i >> 12;
                            local_10n[1] = 0;
                            local_Cj = func_00661FBD(local_1Cf * local_14a) * local_4i >> 12;
                            func_0066239E((P_00B3F1F0 *)(int)local_50j, (S_00663133_8 *)(int)local_48h);
                            *(int *)((char *)local_30g + 2) = 0;
                            *(int *)((char *)local_38e + 6) = *(int *)((char *)local_30g + 2);
                            *(int *)((char *)local_38e + 2) = *(int *)((char *)local_38e + 6);
                            func_00663133((S_00663133_8 *)(int)local_48h);
                            func_006631C7((S_00660E0B_8 *)(int)local_48h);
                            func_00662A63((P_009E5084 *)(int)local_10n, (S_00662A63_C *)((int)local_28 + 12), (int *)(int)&local_54i);
                            local_28->f18 = rand() % 0x6000 + 0x2000;
                        }
                    }
                    local_14a = D_007E3C68[D_00A439A8];
                    if (local_14a > 0) {
                        local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046DED5) * 32 + (int)&D_00BECDC8[0].f00);
                        func_005D2D70(D_00A43920, D_00BD2828[D_00A43920].f2B, (P_00BADF18 *)((int)local_28 + 4));
                        local_28->f06 = 0;
                        local_28->f18 = local_14a;
                    }
                    if (D_00A439A8 <= 13) {
                        if (D_00A439A8 == 13) {
                            D_00BEE214 |= 7;
                            D_00BF7578 = 0;
                            D_00BF7579 = 0;
                            D_00BF757A = 0;
                        } else {
                            D_00BF7578 = D_007E3C88[D_00A439A8].f00;
                            D_00BF7579 = D_007E3C88[D_00A439A8].f02;
                            D_00BF757A = D_007E3C88[D_00A439A8].f04;
                        }
                    }
                    func_00736F40(40, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 316, 0, 0, 0, 0, 0, 0);
                    func_00736F40(41, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 27, 0, 0, 0, 0, 0, 0);
                } else {
                    for (local_1Cf = 0; local_1Cf < 4; local_1Cf++) {
                        local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046CACD) * 32 + (int)&D_00BECDC8[0].f00);
                        func_005D2D70(D_00A43920, D_00BD2828[D_00A43920].f2B, (P_00BADF18 *)((int)local_28 + 4));
                        local_28->f0C = 0;
                        local_28->f0E = 0;
                        local_28->f10 = local_1Cf * 512;
                        local_28->f18 = D_007E3BE4;
                        local_28->f1A = 0;
                        local_28->f14 = 6;
                    }
                    for (local_1Cf = 0; local_1Cf < D_007E3C64; local_1Cf++) {
                        local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046CC38) * 32 + (int)&D_00BECDC8[0].f00);
                        func_005D2D70(D_00A43920, D_00BD2828[D_00A43920].f2B, (P_00BADF18 *)((int)local_28 + 4));
                        local_10n[0] = 0;
                        local_10n[1] = 0;
                        local_Cj = rand() % 200 + 400;
                        local_50j[0] = rand() % 0x1000;
                        local_50j[1] = rand() % 0x1000;
                        local_4Cj = 0;
                        func_0066239E((P_00B3F1F0 *)(int)local_50j, (S_00663133_8 *)(int)local_48h);
                        *(int *)((char *)local_30g + 2) = 0;
                        *(int *)((char *)local_38e + 6) = *(int *)((char *)local_30g + 2);
                        *(int *)((char *)local_38e + 2) = *(int *)((char *)local_38e + 6);
                        func_00663133((S_00663133_8 *)(int)local_48h);
                        func_006631C7((S_00660E0B_8 *)(int)local_48h);
                        func_00662A63((P_009E5084 *)(int)local_10n, (S_00662A63_C *)((int)local_28 + 12), (int *)(int)&local_54i);
                        local_28->f18 = rand() % 0x2000 + 0x6000;
                    }
                    func_00736F40(40, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 645, 0, 0, 0, 0, 0, 0);
                    func_00736F40(41, func_005C0035((P_009E5084 *)(D_00A43970 * 0x1aec + (int)&D_00BD2828[0].f166)), 554, 0, 0, 0, 0, 0, 0);
                }
                if (D_00A439A8 >= 5) {
                    local_28 = (S_0046B97B_m28 *)(func_005BEBC0((int)func_0046D3CD) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(D_00A43920, D_00BD2828[D_00A43920].f2B, (P_00BADF18 *)((int)local_28 + 4));
                    local_28->f18 = 0x3000;
                    local_28->f1A = 0;
                }
                D_00A439A8++;
            }
        }
        if (local_8h->f02 == 265) {
            D_00BEE214 &= 0xf8;
            D_00BF757C = 0;
        }
        local_8h->f02++;
        if (local_8h->f02 == 280) {
            D_00BEC99C = 0;
            D_00A452EC = 1;
            local_8h->f00 = 0xffff;
            func_0073BF7B(654, 15);
            func_0073BF7B(392, 15);
            func_0073BF7B(26, 15);
            func_0073BF7B(316, 15);
            func_0073BF7B(27, 15);
            func_0073BF7B(48, 15);
            func_0073BF7B(577, 15);
            func_0073BF7B(393, 15);
            func_0073BF7B(645, 15);
            func_0073BF7B(554, 15);
            func_0073BF7B(6, 15);
        }
    }
}

/* @draft 0x0046C962 ff7 func_0046C962 */
void func_0046C962(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0046C962_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0046C962_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3A78 = func_00688905(0, D_00A452E8);
    func_0066239E((P_00B3F1F0 *)((int)local_34e + 12), (S_00663133_8 *)(int)local_54j);
    local_8h = local_34e->f18 * local_34e->f1A / 100;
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
    D_007E3A82 = local_34e->f02 * 409;
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3A78, D_00BD27D8 + 112, 12, D_00A43950);
    if (D_00DB2454) {
    } else {
        local_34e->f1A += (100 - local_34e->f1A) / local_34e->f14;
        local_34e->f02++;
        if (local_34e->f02 == 10) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046CACD ff7 func_0046CACD */
void func_0046CACD(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0046CACD_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0046CACD_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3A88 = func_00688905(1, D_00A452E8);
    func_0066239E((P_00B3F1F0 *)((int)local_34e + 12), (S_00663133_8 *)(int)local_54j);
    local_8h = local_34e->f18 * local_34e->f1A / 150;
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
    D_007E3A92 = local_34e->f02 * 273;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007E3A88, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_34e->f1A += (150 - local_34e->f1A) / local_34e->f14;
        local_34e->f02++;
        if (local_34e->f02 == 15) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046CC38 ff7 func_0046CC38 */
void func_0046CC38(void)
{
    int local_44h[4];
    int local_34[2];
    int local_2Cf[2];
    S_0046CC38_m24 *local_24n;
    int local_20m[8];

    local_24n = (S_0046CC38_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3A98 = func_00688905(3, D_00A452E8);
    func_005D2B8F((P_00A76A1C *)((int)local_24n + 12), (S_005D2B8F_C *)(int)local_44h);
    D_00A43968 = func_00661FF8(local_24n->f02 * 204) * local_24n->f18 >> 12;
    func_00662E50((S_005D2B8F_C *)(int)local_44h, (P_00A97BB4 *)&D_00A43960);
    *(int *)((char *)local_34 + 2) = local_24n->f04;
    *(int *)((char *)local_34 + 6) = local_24n->f06;
    *(int *)((char *)local_2Cf + 2) = local_24n->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44h, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3A98, D_00BD27D8 + 112, 12, D_00A43950);
    if (D_00DB2454) {
    } else {
        local_24n->f04 += local_24n->f0C;
        local_24n->f06 += local_24n->f0E;
        local_24n->f08 += local_24n->f10;
        local_24n->f02++;
        if (local_24n->f02 == 10) {
            local_24n->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046CDA6 ff7 func_0046CDA6 */
void func_0046CDA6(void)
{
    int unused_44d;
    s16 local_40i;
    s16 local_3Ci[2];
    int unused_34n[8];
    S_0046CDA6_m14 *local_14c;
    int local_10a;
    S_0046CDA6_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = (S_0046CDA6_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Ci[0] = 0;
    local_3Ci[1] = 0;
    s16 local_38c[2] = {0};
    D_007E3AD8 = func_00688985(14, D_00A452E8);
    D_007E3ADC = func_00688945(14, D_00A452E8);
    local_38c[0] = -local_Ci->f02 * 32;
    func_0046D064((S_0046D064_8 *)((int)local_Ci + 4), (P_009E5084 *)(int)local_3Ci, 0x4000);
    D_007E3AE2 = D_00A43924 * 8;
    D_007E3AE1 = D_007E3AE2;
    D_007E3AE0 = D_007E3AE1;
    D_00A43950 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3AD8, D_00BD27D8 + 0x4070, 1, D_00A43950);
    local_38c[0] = local_Ci->f02 * 32;
    func_0046D064((S_0046D064_8 *)((int)local_Ci + 4), (P_009E5084 *)(int)local_3Ci, 0x3000);
    D_007E3AE2 = D_00A43924 * 8;
    D_007E3AE1 = D_007E3AE2;
    D_007E3AE0 = D_007E3AE1;
    D_00A43950 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3AD8, D_00BD27D8 + 0x4070, 1, D_00A43950);
    if (D_00DB2454) {
    } else {
        local_40i = 8 - (func_00661FF8(local_Ci->f02 * 14 + 0x400) * 8 >> 12);
        for (local_10a = 0; local_10a < local_40i; local_10a++) {
            local_14c = (S_0046CDA6_m14 *)(func_0046E6F0() * 32 + (int)D_00A439B0);
            local_14c->f04 = 0;
            local_14c->f06 = 0xfc18;
            local_14c->f08 = 0x36b0;
            local_14c->f10 = 0xfb50;
            local_14c->f0E = 80;
            local_14c->f18 = local_Ci->f02 * 120 + 0x800;
            local_4i = rand() % 0x1000;
            local_14c->f14 = local_4i;
            local_8h = rand() % 500 + 500;
            local_14c->f04 += func_00661FBD(local_4i) * local_8h >> 12;
            local_14c->f06 += func_00661FF8(local_4i) * local_8h >> 12;
        }
        if (local_Ci->f02 < 16) {
            D_00A43924++;
        }
        local_Ci->f02++;
        if (local_Ci->f02 == 85) {
            local_Ci->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046D064 ff7 func_0046D064 */
int func_0046D064(S_0046D064_8 *arg0, P_009E5084 *arg1, s16 arg2)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int unused_4m;

    func_00662598(arg1, (S_005D2B8F_C *)D_00A452C8);
    local_8e = arg2;
    local_Cd = local_8e;
    local_10i = local_Cd;
    func_00662E50((S_005D2B8F_C *)D_00A452C8, (P_00A97BB4 *)(int)&local_10i);
    D_00A452DA = arg0->f00;
    D_00A452DE = arg0->f02;
    D_00A452E2 = arg0->f04;
    func_00663133((S_00663133_8 *)D_00A452C8);
    func_006631C7((S_00660E0B_8 *)D_00A452C8);
    return (int)D_00A452C8;
}

/* @draft 0x0046D0E7 ff7 func_0046D0E7 */
void func_0046D0E7(void)
{
    s16 local_50g[2];
    s16 local_4Ci;
    int unused_48n[8];
    S_0046D0E7_m28 *local_28p;
    S_0046D0E7_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_0046D0E7_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3AE8 = func_00688905(6, D_00A452E8);
    func_005D2D70(D_00A43970, D_00BD2828[D_00A43970].f31, (P_00BADF18 *)(int)local_50g);
    local_50g[1] -= 700;
    func_005D2AB4((P_009E5084 *)(int)local_50g, local_24o->f18, 200);
    func_00662E1F(0, 0, 0);
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3AE8, D_00BD27D8 + 112, 12, D_00A43950);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 10) {
            local_24o->f18 = local_24o->f18 * 192 / 256;
            D_00A43928++;
        } else if (local_24o->f02 < 28) {
            local_28p = (S_0046D0E7_m28 *)(func_005BEBC0((int)func_0046D29C) * 32 + (int)&D_00BECDC8[0].f00);
            local_28p->f04 = local_50g[0];
            local_28p->f06 = local_50g[1];
            local_28p->f08 = local_4Ci;
            local_28p->f14 = rand() % 0x1000;
        }
        if (local_24o->f02 >= 32) {
            local_24o->f18 = local_24o->f18 * 224 / 256;
        }
        local_24o->f02++;
        if (local_24o->f02 == 40) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046D29C ff7 func_0046D29C */
void func_0046D29C(void)
{
    int local_48h;
    int local_44c[4];
    int local_34c[4];
    S_0046D29C_m24 *local_24n;
    int unused_20g[8];

    local_24n = (S_0046D29C_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3AA8 = func_00688905(7, D_00A452E8);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_24n + 4), (P_00A21A58 *)(int)(char *)((char *)local_34c + 2), (int *)(int)&local_48h);
    D_00A452FC = local_24n->f14;
    func_00662598((P_009E5084 *)D_00A452F8, (S_005D2B8F_C *)(int)local_44c);
    D_00A43998 = func_00661FF8(local_24n->f02 * 256) * 0x7f00 >> 12;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00A43998);
    func_00663133((S_00663133_8 *)(int)local_44c);
    func_006631C7((S_00660E0B_8 *)(int)local_44c);
    func_00662E1F(0, 0, 0);
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3AA8, D_00BD27D8 + 112, 12, D_00A43950);
    if (D_00DB2454) {
    } else {
        local_24n->f02++;
        if (local_24n->f02 == 8) {
            local_24n->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046D3CD ff7 func_0046D3CD */
void func_0046D3CD(void)
{
    int unused_44p[8];
    S_0046D3CD_m24 *local_24p;
    int unused_20g[8];

    local_24p = (S_0046D3CD_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3AF8 = func_00688905(4, D_00A452E8);
    func_005D2AB4((P_009E5084 *)((int)local_24p + 4), local_24p->f18, 0);
    func_00662E1F(0, 0, 0);
    D_007E3B02 = local_24p->f1A;
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3AF8, D_00BD27D8 + 112, 12, D_00A43950);
    if (D_00DB2454) {
    } else {
        if (local_24p->f02 < 2) {
            local_24p->f18 += 0x2000;
        }
        if (local_24p->f02 >= 2) {
            local_24p->f1A += 680;
        }
        local_24p->f02++;
        if (local_24p->f02 == 8) {
            local_24p->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046D4C8 ff7 func_0046D4C8 */
void func_0046D4C8(S_0046D4C8_8 *arg0, s16 arg1, s16 arg2, s16 arg3)
{
    S_0046D4C8_mC *local_Cb;
    s16 local_8;
    s16 local_4i;

    for (local_8 = 0; local_8 < arg3; local_8++) {
        local_Cb = (S_0046D4C8_mC *)(func_005BEBC0((int)func_0046D5B7) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = arg0->f00;
        local_Cb->f06 = arg0->f02;
        local_Cb->f08 = arg0->f04;
        local_4i = rand() % 0x1000;
        local_Cb->f0C = func_00661FF8(local_4i) * arg1 >> 12;
        local_Cb->f10 = func_00661FBD(local_4i) * arg1 >> 12;
        local_Cb->f18 = rand() % 0x1800 + 0x1000;
        local_Cb->f0E = arg2;
    }
}

/* @draft 0x0046D5B7 ff7 func_0046D5B7 */
void func_0046D5B7(void)
{
    S_0046D5B7_m4 *local_4i;

    local_4i = (S_0046D5B7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3B08 = func_00688985(13, D_00A452E8);
    D_007E3B0C = func_00688945(13, D_00A452E8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, 0);
    D_007E3B14 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3B08, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0C = local_4i->f0C * 192 / 256;
        local_4i->f0E = local_4i->f0E * 192 / 256;
        local_4i->f10 = local_4i->f10 * 192 / 256;
        if (D_007E3B08) {
            local_4i->f02++;
            if (local_4i->f02 == D_007E3B08->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0046D72E ff7 func_0046D72E */
void func_0046D72E(void)
{
    S_0046D72E_mC *local_Cb;
    s16 local_8;
    S_0046D72E_m4 *local_4i;

    local_4i = (S_0046D72E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_Cb = (S_0046D72E_mC *)(func_005BEBC0((int)func_0046D864) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(local_4i->f1C, D_00BD2828[local_4i->f1C].f2B, (P_00BADF18 *)((int)local_Cb + 4));
        local_8 = D_00BD2828[local_4i->f1C].f12;
        local_Cb->f04 += rand() % local_8 * 2 - local_8;
        local_Cb->f06 += rand() % local_8 * 2 - local_8;
        local_Cb->f08 += rand() % local_8 * 2 - local_8;
        local_Cb->f18 = local_4i->f18;
        local_4i->f02++;
        if (local_4i->f02 == local_4i->f14) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046D864 ff7 func_0046D864 */
void func_0046D864(void)
{
    S_0046D864_m4 *local_4i;

    local_4i = (S_0046D864_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3B18 = func_00688985(12, D_00A452E8);
    D_007E3B1C = func_00688945(12, D_00A452E8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, 0);
    D_007E3B24 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3B18, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_007E3B18) {
        local_4i->f02++;
        if (local_4i->f02 == D_007E3B18->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046D938 ff7 func_0046D938 */
void func_0046D938(void)
{
    int local_50g[4];
    int local_40g[2];
    int local_38d[2];
    int unused_30l[3];
    S_0046D938_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0046D938_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00A4530A = local_24o->f02 * 128;
    func_0066239E((P_00B3F1F0 *)D_00A45308, (S_00663133_8 *)(int)local_50g);
    D_00A452B8 = 0x6000;
    D_00A452B0 = D_00A452B8;
    func_00662E50((S_005D2B8F_C *)(int)local_50g, (P_00A97BB4 *)&D_00A452B0);
    *(int *)((char *)local_40g + 2) = local_24o->f04;
    *(int *)((char *)local_40g + 6) = local_24o->f06;
    *(int *)((char *)local_38d + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_50g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00666D40();
    func_0046DB44(D_00A452C0);
    D_00A4530A = local_24o->f02 * 196;
    func_0066239E((P_00B3F1F0 *)D_00A45308, (S_00663133_8 *)(int)local_50g);
    D_00A452B8 = 0x7000;
    D_00A452B0 = D_00A452B8;
    func_00662E50((S_005D2B8F_C *)(int)local_50g, (P_00A97BB4 *)&D_00A452B0);
    *(int *)((char *)local_40g + 2) = local_24o->f04;
    *(int *)((char *)local_40g + 6) = local_24o->f06;
    *(int *)((char *)local_38d + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_50g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00666D40();
    func_0046DB44(D_00A452C0);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 20) {
            D_00A452B4 += (20 - local_24o->f02) * 100;
        }
        if (local_24o->f02 < 48) {
            func_0046D4C8((S_0046D4C8_8 *)((int)local_24o + 4), 600, -100, 4);
        }
        if (local_24o->f02 >= 52) {
            D_00A452C0 -= 16;
        }
        local_24o->f02++;
        if (local_24o->f02 == 60) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046DB44 ff7 func_0046DB44 */
void func_0046DB44(s16 arg0)
{
    int local_48i;
    P_00824EA0 *local_44j;
    int local_40h;
    int local_3Cl;
    int local_38e;
    s16 local_34g;
    S_0046DB44_m30 *local_30d;
    s16 local_2Ch[2];
    s16 local_28e;
    s16 local_24b;
    s16 local_20c[2];
    s16 local_1Cc;
    s16 local_18a[2];
    s16 local_14n;
    s16 local_10o[2];
    s16 local_Ck;
    s16 local_8i;
    int local_4i;

    local_8i = 0;
    local_34g = 0x7948;
    local_38e = arg0 | arg0 * 256 | arg0 << 16;
    local_30d = (S_0046DB44_m30 *)func_00666D07();
    *(u8 *)((char *)local_30d + 7) |= 2;
    for (local_24b = 0; local_24b < 32; local_24b++) {
        local_20c[0] = func_00661FF8(local_24b * 128) * 100 >> 12;
        local_10o[0] = local_20c[0];
        local_1Cc = func_00661FBD(local_24b * 128) * 100 >> 12;
        local_Ck = local_1Cc;
        local_2Ch[0] = func_00661FF8((local_24b + 1) * 128) * 100 >> 12;
        local_18a[0] = local_2Ch[0];
        local_28e = func_00661FBD((local_24b + 1) * 128) * 100 >> 12;
        local_14n = local_28e;
        local_18a[1] = 0xfe70;
        local_10o[1] = local_18a[1];
        local_2Ch[1] = 0;
        local_20c[1] = local_2Ch[1];
        local_3Cl = func_006679A5((P_00A2AB88 *)(int)local_10o, (S_006672BF_C *)(int)local_18a, (S_006672BF_10 *)(int)local_20c, (S_006672BF_14 *)(int)local_2Ch, (int)&local_4i, (int *)(int)&local_40h);
        if (local_3Cl > 0) {
            local_30d->f00 = 0x9000000;
            local_30d->f04 = local_38e | 0x2e000000;
            local_30d->f1C = local_24b * 8;
            local_30d->f0C = local_30d->f1C;
            local_30d->f14 = local_24b * 8 + 8;
            if (!local_30d->f14) {
                local_48i = 255;
            } else {
                local_48i = local_30d->f14;
            }
            local_30d->f24 = local_48i;
            local_30d->f14 = local_48i;
            local_30d->f15 = 128;
            local_30d->f0D = 128;
            local_30d->f25 = 255;
            local_30d->f1D = 255;
            local_30d->f16 = local_8i;
            local_30d->f0E = local_34g;
            local_44j = func_00688945(15, D_00A452E8);
            if (local_44j) {
                func_00666D6A(11, 1, (S_00428FFC_mC *)local_44j);
            }
            func_00669EEE((S_00669EEE_m64 *)local_30d);
        }
    }
    D_00A43950 = (S_0044246C_m50 *)local_30d;
}

/* @draft 0x0046DD6A ff7 func_0046DD6A */
void func_0046DD6A(void)
{
    int local_50g[4];
    int local_40g[2];
    int local_38d[2];
    int unused_30l[3];
    S_0046DD6A_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0046DD6A_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3B38 = func_00688905(8, D_00A452E8);
    D_00A45312 = local_24o->f02 * 128;
    func_0066239E((P_00B3F1F0 *)D_00A45310, (S_00663133_8 *)(int)local_50g);
    D_007E3B50 = func_00661FF8(local_24o->f02 * 64) * 0x7f00 >> 12;
    D_007E3B48 = D_007E3B50;
    func_00662E50((S_005D2B8F_C *)(int)local_50g, (P_00A97BB4 *)&D_007E3B48);
    *(int *)((char *)local_40g + 2) = local_24o->f04;
    *(int *)((char *)local_40g + 6) = local_24o->f06;
    *(int *)((char *)local_38d + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_50g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_007E3B42 = func_00661FF8(local_24o->f02 * 128) * 128 >> 12;
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3B38, D_00BD27D8 + 112, 12, D_00A43950);
    if (D_00DB2454) {
    } else {
        func_0046D4C8((S_0046D4C8_8 *)((int)local_24o + 4), 600, -100, 1);
        local_24o->f02++;
        if (local_24o->f02 == 16) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046DED5 ff7 func_0046DED5 */
void func_0046DED5(void)
{
    int local_50g[4];
    int local_40g[2];
    int local_38d[2];
    int unused_30l[3];
    S_0046DED5_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0046DED5_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3B58 = func_00688905(9, D_00A452E8);
    D_00A4531A = local_24o->f02 * 128;
    func_0066239E((P_00B3F1F0 *)D_00A45318, (S_00663133_8 *)(int)local_50g);
    D_007E3B70 = func_00661FF8(local_24o->f02 * 64) * local_24o->f18 >> 12;
    D_007E3B68 = D_007E3B70;
    func_00662E50((S_005D2B8F_C *)(int)local_50g, (P_00A97BB4 *)&D_007E3B68);
    *(int *)((char *)local_40g + 2) = local_24o->f04;
    *(int *)((char *)local_40g + 6) = local_24o->f06;
    *(int *)((char *)local_38d + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_50g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_007E3B62 = local_24o->f02 * 256;
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3B58, D_00BD27D8 + 112, 12, D_00A43950);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 16) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046E02A ff7 func_0046E02A */
void func_0046E02A(void)
{
    s16 local_54g[2];
    s16 local_50e;
    int unused_4Cb[8];
    S_0046E02A_m2C *local_2Cf;
    s16 local_28a;
    S_0046E02A_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_0046E02A_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3B78 = func_00688905(6, D_00A452E8);
    func_005D2D70(D_00A43970, D_00BD2828[D_00A43970].f31, (P_00BADF18 *)(int)local_54g);
    local_28a = D_00BD2828[D_00A43970].f160;
    local_50e += local_28a ? -500 : 500;
    local_54g[1] += 700;
    func_005D2AB4((P_009E5084 *)(int)local_54g, local_24o->f18, 200);
    func_00662E1F(0, 0, 0);
    D_007E3B82 = D_00A4393C;
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3B78, D_00BD27D8 + 112, 12, D_00A43950);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 10) {
            local_28a = 10 - local_24o->f02;
            local_24o->f18 += local_28a * 20;
        }
        if (local_24o->f02 < 28) {
            local_2Cf = (S_0046E02A_m2C *)(func_005BEBC0((int)func_0046E25A) * 32 + (int)&D_00BECDC8[0].f00);
            local_2Cf->f04 = local_54g[0];
            local_2Cf->f06 = local_54g[1];
            local_2Cf->f08 = local_50e;
            local_2Cf->f14 = rand() % 0x1000;
            local_2Cf->f18 = rand() % 0x1000 + 0x2000;
        }
        if (local_24o->f02 >= 32) {
            local_28a = 40 - local_24o->f02;
            local_24o->f18 += local_28a * 200;
            D_00A4393C += 512;
        }
        local_24o->f02++;
        if (local_24o->f02 == 40) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046E25A ff7 func_0046E25A */
void func_0046E25A(void)
{
    int local_48h;
    int local_44c[4];
    int local_34c[4];
    S_0046E25A_m24 *local_24n;
    int unused_20g[8];

    local_24n = (S_0046E25A_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3AB8 = func_00688905(10, D_00A452E8);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_24n + 4), (P_00A21A58 *)(int)(char *)((char *)local_34c + 2), (int *)(int)&local_48h);
    D_00A45304 = local_24n->f14;
    func_00662598((P_009E5084 *)D_00A45300, (S_005D2B8F_C *)(int)local_44c);
    D_00A43940 = func_00661FF8(local_24n->f02 * 256) * 0x7f00 >> 12;
    D_00A43944 = local_24n->f18;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00A43940);
    func_00663133((S_00663133_8 *)(int)local_44c);
    func_006631C7((S_00660E0B_8 *)(int)local_44c);
    func_00662E1F(0, 0, 0);
    D_007E3AC2 = 0x1000 - (func_00661FF8(local_24n->f02 * 256) << 12 >> 12);
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3AB8, D_00BD27D8 + 112, 12, D_00A43950);
    if (D_00DB2454) {
    } else {
        local_24n->f14 += 96;
        local_24n->f02++;
        if (local_24n->f02 == 8) {
            local_24n->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046E3D1 ff7 func_0046E3D1 */
void func_0046E3D1(void)
{
    S_0046E3D1_m4 *local_4i;

    local_4i = (S_0046E3D1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00A43974, D_00A43974, D_00A43974);
    if (D_00DB2454) {
    } else {
        D_00A43974 = func_00661FF8(local_4i->f02 * 102) * 384 >> 12;
        D_00A43974 = D_00A43974 > 255 ? 255 : D_00A43974;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046E490 ff7 func_0046E490 */
void func_0046E490(void)
{
    s16 local_8a;
    S_0046E490_m4 *local_4i;

    local_4i = (S_0046E490_m4 *)D_00A439B0;
    for (local_8a = 0; local_8a < 200; local_8a++) {
        local_4i->f02 = 0;
        local_4i->f00 = 0;
        local_4i += 8;
    }
    func_005BEBC0((int)func_0046E4EA);
}

/* @draft 0x0046E4EA ff7 func_0046E4EA */
void func_0046E4EA(void)
{
    S_0046E4EA_m8 *local_8a;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = (S_0046E4EA_m8 *)D_00A439B0;
    for (D_00A43990 = 0; D_00A43990 < 200; D_00A43990++) {
        if (local_8a->f00 == 1) {
            func_0046E584();
            if (local_8a->f00 == -1) {
                local_8a->f02 = 0;
                local_8a->f00 = 0;
            }
        }
        local_8a += 8;
    }
    if (D_00A452EC == 1) {
        *local_4i = 0xffff;
    }
}

/* @draft 0x0046E584 ff7 func_0046E584 */
void func_0046E584(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_0046E584_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0046E584_m24 *)(D_00A43990 * 32 + (int)D_00A439B0);
    D_007E3AC8 = func_00688905(11, D_00A452E8);
    func_005D2B8F((P_00A76A1C *)((int)local_24o + 12), (S_005D2B8F_C *)(int)local_20m);
    local_4Cj[0] = 0xfc00;
    local_4Cj[1] = local_24o->f14 + 0x400;
    local_48e = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cj, (S_00663133_8 *)(int)local_44c);
    func_00661AF5((S_005D2B8F_C *)(int)local_20m, (S_005D2B8F_C *)(int)local_44c, (S_00663133_8 *)(int)local_44c);
    D_00A43984 = local_24o->f18;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_00A43980);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00663133((S_00663133_8 *)(int)local_44c);
    func_006631C7((S_00660E0B_8 *)(int)local_44c);
    func_00662E1F(0, 0, 0);
    D_00A43950 = func_005D1B14((S_005D1B14_8 *)&D_007E3AC8, D_00BD27D8 + 0x4070, 1, D_00A43950);
    if (D_00DB2454) {
    } else {
        local_24o->f06 += local_24o->f0E;
        local_24o->f08 += local_24o->f10;
        local_24o->f02++;
        if (local_24o->f02 == 12) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046E6F0 ff7 func_0046E6F0 */
s16 func_0046E6F0(void)
{
    s16 local_8a;
    s16 *local_4i;

    local_4i = (s16 *)D_00A439B0;
    for (local_8a = 0; local_8a < 200; local_8a++) {
        if (!*local_4i) {
            *local_4i = 1;
            return local_8a;
        }
        local_4i += 16;
    }
    local_8a = 0;
    func_00430CA2(6, -1, 64);
    return local_8a;
}
