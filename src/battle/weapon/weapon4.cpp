#include "game.h"

/* @draft 0x004446A0 ff7 func_004446A0 */
void func_004446A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_009E3FC4) {
        local_E4o = 9;
        local_4i = (S_00428FFC_mC *)D_007CE208;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("weapon/weapon4", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_009E3FC4, local_18e);
    }
}

/* @draft 0x00444730 ff7 func_00444730 */
void func_00444730(int arg0, int arg1)
{
    func_004446A0();
    func_0044474A(arg0, arg1);
}

/* @draft 0x0044474A ff7 func_0044474A */
void func_0044474A(int arg0, int arg1)
{
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_004447EB);
    D_009E3EE0 = arg0;
    local_4i = 0;
    for (D_009E3EE8 = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            D_009E3EF0[D_009E3EE8] = local_4i;
            D_009E3EE8++;
        }
    }
    D_009E3EE4 = arg1;
    D_00BEC99C = 1;
}

/* @draft 0x004447EB ff7 func_004447EB */
void func_004447EB(void)
{
    S_004447EB_m4 *local_4i;

    local_4i = (S_004447EB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_004447EB_m4 *)(func_005BEBC0((int)func_00444846) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1C = 0;
    func_005BFE39(D_009E3EE0, (S_005BFE39_C *)D_009E3ED8);
}

/* @draft 0x00444846 ff7 func_00444846 */
void func_00444846(void)
{
    S_00444846_m2C *local_2C;
    S_00444846_m28 *local_28h;
    S_00444846_m24 *local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    func_005D2D70(D_009E3EE4, D_00BD2828[D_009E3EE4].f2B, (P_00BADF18 *)&D_009E3ED0);
    if (D_00DB2454) {
    } else {
        local_28h = (S_00444846_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_28h->f02) {
            local_24f = (S_00444846_m24 *)(func_005BEBC0((int)func_00447445) * 32 + (int)&D_00BECDC8[0].f00);
            local_24f->f1C = local_28h->f1C;
            local_28h->f1C++;
            local_24f = (S_00444846_m24 *)(func_005BEBC0((int)func_00446E9B) * 32 + (int)&D_00BECDC8[0].f00);
            local_24f->f1C = local_28h->f1C;
            local_28h->f1C++;
            local_24f = (S_00444846_m24 *)(func_005BEBC0((int)func_00446896) * 32 + (int)&D_00BECDC8[0].f00);
            local_24f->f1C = local_28h->f1C;
            local_28h->f1C++;
        }
        if (local_28h->f02 == 92) {
            local_8h[0] = D_009E3ED0 - 0xbb8;
            local_8h[1] = D_009E3ED2 + 200;
            local_4i = D_009E3ED4 + 200;
            local_Cj = 0;
            for (local_10a = 0; local_10a < 0x1770; local_Cj++) {
                local_24f = (S_00444846_m24 *)(func_005BEBC0((int)func_004464DB) * 32 + (int)&D_00BECDC8[0].f00);
                local_14p = rand() % 500 + 400 & ~0x1;
                if (local_10a + local_14p > 0x1770) {
                    local_14p = 0x1770 - local_10a + 2;
                }
                local_10a += local_14p;
                local_24f->f14 = local_14p;
                local_24f->f04 = local_8h[0] + (local_14p >> 1);
                local_24f->f06 = local_8h[1];
                local_24f->f08 = local_4i;
                local_8h[0] += local_14p;
                local_24f->f18 = rand() % 8 + 20;
                local_24f->f1A = local_24f->f14 / (30 - local_24f->f18);
            }
            local_8h[0] = D_009E3ED0 - 0xaf0;
            local_8h[1] = D_009E3ED2 + 300;
            local_4i = D_009E3ED4 + 300;
            local_Cj = 0;
            for (local_10a = 0; local_10a < 0x15e0; local_Cj++) {
                local_24f = (S_00444846_m24 *)(func_005BEBC0((int)func_00446120) * 32 + (int)&D_00BECDC8[0].f00);
                local_14p = rand() % 300 + 200 & ~0x1;
                if (local_10a + local_14p > 0x15e0) {
                    local_14p = 0x15e0 - local_10a + 2;
                }
                local_10a += local_14p;
                local_24f->f14 = local_14p;
                local_24f->f04 = local_8h[0] + (local_14p >> 1);
                local_24f->f06 = local_8h[1];
                local_24f->f08 = local_4i;
                local_8h[0] += local_14p;
                local_24f->f18 = rand() % 6 + 18;
                local_24f->f1A = local_24f->f14 / (26 - local_24f->f18);
            }
            local_8h[0] = D_009E3ED0 - 0xa28;
            local_8h[1] = D_009E3ED2 + 300;
            local_4i = D_009E3ED4 + 100;
            local_Cj = 0;
            for (local_10a = 0; local_10a < 0x1450; local_Cj++) {
                local_24f = (S_00444846_m24 *)(func_005BEBC0((int)func_00445D1F) * 32 + (int)&D_00BECDC8[0].f00);
                local_14p = rand() % 220 + 180 & ~0x1;
                if (local_10a + local_14p > 0x1450) {
                    local_14p = 0x1450 - local_10a + 2;
                }
                local_10a += local_14p;
                local_24f->f14 = local_14p;
                local_24f->f04 = local_8h[0] + (local_14p >> 1);
                local_24f->f06 = local_8h[1];
                local_24f->f08 = local_4i;
                local_8h[0] += local_14p;
                local_24f->f18 = rand() % 6 + 18;
                local_24f->f1A = local_24f->f14 / (26 - local_24f->f18);
                local_18b = rand() % 160 + 60;
                if (D_009E3ED0 > local_8h[0]) {
                    local_24f->f16 = local_18b;
                } else {
                    local_24f->f16 = -local_18b;
                }
            }
        }
        if (local_28h->f02 == 126) {
            local_10a = 0x2a1a;
            for (local_Cj = 0; local_Cj < D_009E3EE8; local_Cj++) {
                local_24f = (S_00444846_m24 *)(func_005BEBC0((int)func_00445B10) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_Cj, D_00BD2828[local_Cj].f2B, (P_00BADF18 *)((int)local_24f + 4));
                local_14p = D_00BD2828[local_Cj].f12 * 3;
                local_24f->f04 += rand() % (local_14p * 2) - local_14p;
                local_24f->f06 = 0;
                local_24f->f08 += rand() % (local_14p * 2) - local_14p;
                local_24f->f0C = rand() % 0x1000;
                local_14p = rand() % 20 + 10;
                if (local_24f->f0C & 1) {
                    local_24f->f0E = local_14p;
                } else {
                    local_24f->f0E = -local_14p;
                }
                local_14p = rand() % 0x600 + 0xc00;
                local_18b = local_10a * local_14p >> 12;
                local_24f->f14 = local_18b;
                local_24f->f18 = 0;
                local_24f->f1A = local_18b / 2;
                local_24f->f1C = rand() % 6;
            }
            local_1Ch = 6 - local_Cj;
            for (local_Cj = 0; local_Cj < local_1Ch; local_Cj++) {
                local_24f = (S_00444846_m24 *)(func_005BEBC0((int)func_00445B10) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_24f + 4) = *(Block8 *)&D_009E3ED0;
                local_24f->f04 += rand() % 0x157c - 0xabe;
                local_24f->f06 = 0;
                local_24f->f08 += rand() % 0xbb8 - 0x5dc;
                local_24f->f0C = rand() % 0x1000;
                local_14p = rand() % 20 + 10;
                if (local_24f->f0C & 1) {
                    local_24f->f0E = local_14p;
                } else {
                    local_24f->f0E = -local_14p;
                }
                local_14p = rand() % 0x600 + 0xc00;
                local_18b = local_10a * local_14p >> 12;
                local_24f->f14 = local_18b;
                local_24f->f18 = 0;
                local_24f->f1A = local_18b / 2;
                local_24f->f1C = rand() % 6;
            }
        }
        if (local_28h->f02 >= 128 && local_28h->f02 <= 132) {
            local_10a = 0xbb8;
            local_14p = local_10a * 2;
            for (local_Cj = 0; local_Cj < 10; local_Cj++) {
                local_18b = rand() % 3;
                local_2C = (S_00444846_m2C *)(func_005BEBC0((int)func_004458AF) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_2C + 4) = *(Block8 *)&D_009E3ED0;
                local_2C->f04 += rand() % local_14p - local_10a;
                local_2C->f06 = -(rand() % (local_10a >> 2) + 450);
                local_2C->f08 += rand() % local_14p - local_10a;
                local_2C->f0E = -(rand() % 350 + 190);
                local_2C->f12 = rand() % 32 + 18;
                local_2C->f10 = rand() % 0x1000;
                local_2C->f0C = local_2C->f10;
                local_2C->f0A = local_2C->f0C;
                local_2C->f16 = rand() % 180 + 96;
                local_2C->f1A = rand() % 200 + 78;
                local_1Ch = (D_007CE330[local_18b] << 12) / D_007CE320[local_18b];
                local_20g = rand() % 0xc00 + 0x500;
                local_2C->f14 = local_1Ch * local_20g >> 12;
                local_2C->f18 = local_18b;
                local_2C->f1C = rand() % 10 + 12;
                local_2C->f1E = local_2C->f1C - 6;
            }
        }
        if (local_28h->f02 == 128) {
            for (local_Cj = 0; local_Cj < D_009E3EE8; local_Cj++) {
                local_10a = D_009E3EF0[local_Cj];
                local_2C = (S_00444846_m2C *)(func_005BEBC0((int)func_0044534C) * 32 + (int)&D_00BECDC8[0].f00);
                local_2C->f1C = local_10a;
            }
        }
        if (local_28h->f02 == 124) {
            func_005BFAB7(1);
        }
        if (local_28h->f02 == 125) {
            func_005BFBAC(4);
        }
        if (local_28h->f02 == 1) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_009E3ED0), 396);
        }
        if (local_28h->f02 == 92) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_009E3ED0), 304);
        }
        if (local_28h->f02 == 126) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)D_009E3ED8), 374);
        }
        if (local_28h->f02 >= 160) {
            local_28h->f00 = 0xffff;
            D_00BEC99C = 0;
        }
        local_28h->f02++;
    }
}

/* @draft 0x0044534C ff7 func_0044534C */
void func_0044534C(void)
{
    S_0044534C_m4C *local_4Cm;
    int local_48h[8];
    int local_28f;
    int unused_24p[3];
    s16 local_18e[2];
    s16 local_14c;
    s16 local_10a[2];
    s16 local_Ci;
    s16 local_8h[2];
    s16 local_4i;

    if (D_00DB2454) {
        return;
    }
    local_4Cm = (S_0044534C_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28f = local_4Cm->f1C;
    if (!local_4Cm->f02) {
        *(Block8 *)((char *)D_009E3F18 + local_28f * 8) = *(Block8 *)((char *)D_00BD2828 + local_28f * 6892 + 358);
        *(Block8 *)((char *)D_009E3F68 + local_28f * 8) = *(Block8 *)((char *)D_00BD2828 + local_28f * 6892 + 350);
        D_009E3FB8[local_28f] = D_00BD2828[local_28f].f25;
        D_00BD2828[local_28f].f25 |= 0x11;
        func_00445824(local_28f, (s16 *)((int)local_4Cm + 12), (s16 *)(int)local_18e);
        func_005D2D70(local_28f, D_00BD2828[local_28f].f2B, (P_00BADF18 *)((int)local_4Cm + 4));
        local_4Cm->f14 = rand() % 180 + 168;
        local_4Cm->f16 = rand() % 208 + 150;
        local_4Cm->f18 = -(rand() % 200 + 550);
        local_4Cm->f1A = rand() % 14 + 34;
        local_4Cm->f12 = D_009E3F18[local_28f].f02;
        local_4Cm->f02++;
    } else {
        local_4Cm->f12 += local_4Cm->f18;
        local_4Cm->f18 += local_4Cm->f1A;
        local_4Cm->f1A += local_4Cm->f1A >> 4;
        D_00BD2828[local_28f].f15E += local_4Cm->f14;
        D_00BD2828[local_28f].f162 += local_4Cm->f16;
        func_00662598((P_009E5084 *)(local_28f * 0x1aec + (int)&D_00BD2828[0].f15E), (S_005D2B8F_C *)(int)local_48h);
        local_18e[0] = local_4Cm->f04 - D_009E3F18[local_28f].f00;
        local_18e[1] = local_4Cm->f06 - D_009E3F18[local_28f].f02;
        local_14c = local_4Cm->f08 - D_009E3F18[local_28f].f04;
        func_006617FF((S_005D2B8F_C *)(int)local_48h, (P_009E5084 *)(int)local_18e, (P_00BADF18 *)(int)local_8h);
        local_10a[0] = D_009E3F18[local_28f].f00 + local_18e[0] - local_8h[0];
        local_10a[1] = D_009E3F18[local_28f].f02 + local_18e[1] - local_8h[1] + local_4Cm->f12 - local_4Cm->f06;
        local_Ci = D_009E3F18[local_28f].f04 + local_14c - local_4i;
        if (local_4Cm->f12 < D_009E3F18[local_28f].f02 && local_4Cm->f14) {
            *(Block8 *)((char *)D_00BD2828 + local_28f * 6892 + 358) = *(Block8 *)local_10a;
        } else if (local_4Cm->f14 && local_4Cm->f16) {
            *(Block8 *)((char *)D_00BD2828 + local_28f * 6892 + 358) = *(Block8 *)((char *)D_009E3F18 + local_28f * 8);
            D_00BD2828[local_28f].f168 = local_4Cm->f06;
            D_00BD2828[local_28f].f15E = 0x800;
            D_00BD2828[local_28f].f160 = (local_4Cm->f14 + local_4Cm->f16) * 4;
            D_00BD2828[local_28f].f162 = 0;
            local_4Cm->f16 = 0;
            local_4Cm->f14 = 0;
            func_005C00C8(local_28f);
        }
        if (local_4Cm->f02 >= 30) {
            *(Block8 *)((char *)D_00BD2828 + local_28f * 6892 + 358) = *(Block8 *)((char *)D_009E3F18 + local_28f * 8);
            *(Block8 *)((char *)D_00BD2828 + local_28f * 6892 + 350) = *(Block8 *)((char *)D_009E3F68 + local_28f * 8);
            if (!(D_009E3FB8[local_28f] & 0x10)) {
                D_00BD2828[local_28f].f25 &= 0xef;
            }
            if (!(D_009E3FB8[local_28f] & 1)) {
                D_00BD2828[local_28f].f25 &= 0xfe;
            }
            local_4Cm->f00 = 0xffff;
        }
        local_4Cm->f02++;
    }
}

/* @draft 0x00445824 ff7 func_00445824 */
void func_00445824(s16 arg0, s16 *arg1, s16 *arg2)
{
    int local_14i;
    int local_10e;
    int local_Ch;
    s16 local_8i[4];

    local_Ch = 0x7fff;
    local_14i = -0x8000;
    for (local_10e = 0; local_10e < D_00BD2828[arg0].f10; local_10e++) {
        func_005D2D70(arg0, local_10e, (P_00BADF18 *)(int)local_8i);
        if (local_8i[1] < local_Ch) {
            local_Ch = local_8i[1];
        }
        if (local_8i[1] > local_14i) {
            local_14i = local_8i[1];
        }
    }
    *arg1 = local_Ch;
    *arg2 = local_14i;
}

/* @draft 0x004458AF ff7 func_004458AF */
void func_004458AF(void)
{
    S_004458AF_m6C *local_6C;
    int local_68g[4];
    int local_58h[2];
    int local_50e[2];
    int unused_48o[2];
    s16 local_40e[2];
    s16 local_3Ce;
    int unused_38l[9];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_6C = (S_004458AF_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40e[0] = local_6C->f0C;
    local_40e[1] = 0;
    local_3Ce = local_6C->f10;
    func_0066239E((P_00B3F1F0 *)(int)local_40e, (S_00663133_8 *)(int)local_68g);
    *(int *)((char *)local_58h + 2) = local_6C->f04;
    *(int *)((char *)local_58h + 6) = local_6C->f06;
    *(int *)((char *)local_50e + 2) = local_6C->f08;
    local_8h = local_6C->f14;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_68g, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_68g, (S_00660E0B_8 *)(int)local_68g);
    func_00663133((S_00663133_8 *)(int)local_68g);
    func_006631C7((S_00660E0B_8 *)(int)local_68g);
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(D_007CE2C0[local_6C->f18], D_009E3FC4);
    local_14a->f04 = 0;
    local_14a->f08 = 0;
    local_14a->f0A = 128;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    if (local_6C->f02 >= local_6C->f1E) {
        local_14a->f04 |= 8;
        local_14a->f00 = func_00688905(D_007CE2D0[local_6C->f18], D_009E3FC4);
        local_14a->f0A = 128 - (local_6C->f02 - local_6C->f1E) * 21;
    }
    D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_6C->f02 >= local_6C->f1C) {
        local_6C->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_6C->f06 += local_6C->f0E;
        local_6C->f0E += local_6C->f12;
        if (local_6C->f0E > -50) {
            local_6C->f0E = 0xffce;
        } else {
            local_6C->f12 += local_6C->f12 >> 4;
        }
        local_6C->f0C += local_6C->f16;
        local_6C->f10 += local_6C->f1A;
        local_6C->f02++;
    }
}

/* @draft 0x00445B10 ff7 func_00445B10 */
void func_00445B10(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_00445B10_m24 *local_24g;
    int unused_20p;
    s16 local_1Ch[2];
    s16 local_18c;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_00445B10_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_24g->f1C > 0) {
        if (!D_00DB2454) {
            local_24g->f1C--;
        }
    } else {
        local_1Ch[0] = 0;
        local_1Ch[1] = local_24g->f0C;
        local_18c = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
        *(int *)((char *)local_34h + 2) = local_24g->f04;
        *(int *)((char *)local_34h + 6) = local_24g->f06;
        *(int *)((char *)local_2Cl + 2) = local_24g->f08;
        local_8h = local_24g->f14;
        local_10a = local_8h;
        local_Cj = local_24g->f18;
        func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
        func_00663133((S_00663133_8 *)(int)local_44j);
        func_006631C7((S_00660E0B_8 *)(int)local_44j);
        local_14p = (S_005D1B14_8 *)func_00660AC0(0);
        local_14p->f00 = func_00688905(2, D_009E3FC4);
        local_14p->f04 = 8;
        local_14p->f08 = 0;
        local_14p->f0A = 128;
        local_14p->f0C = 32;
        local_14p->f0E = 0;
        if (local_24g->f02 >= 12) {
            local_14p->f0A = 128 - (local_24g->f02 - 12) * 16;
        }
        D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
        if (local_24g->f02 >= 20) {
            local_24g->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            local_24g->f0C += local_24g->f0E;
            local_24g->f18 += local_24g->f1A;
            local_24g->f1A -= local_24g->f1A / 2;
            if (local_24g->f18 < 0) {
                local_24g->f18 = 0;
            }
            local_24g->f02++;
        }
    }
}

/* @draft 0x00445D1F ff7 func_00445D1F */
void func_00445D1F(void)
{
    int unused_B4n;
    int local_B0c[4];
    S_00445D1F_mA0 *local_A0c;
    int local_9Ci[4];
    s16 local_8Ci[2];
    s16 local_88g;
    int local_84d[4];
    s16 local_74e[2];
    s16 local_70f;
    int local_6Ci[4];
    int local_5Cf;
    s16 local_58d[2];
    s16 local_54d;
    int unused_50m;
    s16 local_4Cd[2];
    s16 local_48b;
    int unused_44k;
    s16 local_40p[2];
    s16 local_3Cd;
    int local_38p[4];
    s16 local_28n[2];
    s16 local_24o;
    int local_20o[4];
    S_00445D1F_m10 *local_10l;
    int local_Ck;
    S_00445D1F_m8 *local_8i;
    int unused_4m;

    local_A0c = (S_00445D1F_mA0 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74e[0] = local_A0c->f04 - (local_A0c->f14 >> 1);
    local_4Cd[0] = local_74e[0];
    local_28n[0] = local_4Cd[0];
    local_8Ci[0] = local_A0c->f04 + (local_A0c->f14 >> 1);
    local_58d[0] = local_8Ci[0];
    local_40p[0] = local_58d[0];
    local_40p[1] = local_A0c->f06;
    local_28n[1] = local_40p[1];
    local_58d[1] = 0;
    local_4Cd[1] = local_58d[1];
    local_8Ci[1] = local_A0c->f06 - 500;
    local_74e[1] = local_8Ci[1];
    local_88g = local_A0c->f08;
    local_70f = local_88g;
    local_54d = local_70f;
    local_48b = local_54d;
    local_3Cd = local_48b;
    local_24o = local_3Cd;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_10l = (S_00445D1F_m10 *)func_00666D07();
    local_8i = (S_00445D1F_m8 *)((int)local_10l + 36);
    func_0066749B((P_00A9D7E0 *)(int)local_28n, (P_00A488B4 *)(int)local_40p, (P_00A488B4 *)(int)local_4Cd);
    func_006674CD();
    func_0066751C((int *)(int)&local_Ck);
    func_00666ACA(0, (int)local_38p);
    func_00666ACA(1, (int)local_20o);
    func_00666ACA(2, (int)local_B0c);
    local_5Cf = local_Ck >> 2;
    if (local_5Cf > 0) {
        func_0066749B((P_00A9D7E0 *)(int)local_58d, (P_00A488B4 *)(int)local_74e, (P_00A488B4 *)(int)local_8Ci);
        func_006674CD();
        func_00666ACA(0, (int)local_9Ci);
        func_00666ACA(1, (int)local_84d);
        func_00666ACA(2, (int)local_6Ci);
        local_10l->f04 = (int)D_0070A060;
        local_10l->f0C = (int)D_0070A060;
        local_10l->f14 = 0x305020;
        local_10l->f1C = 0x305020;
        local_8i->f04 = 0;
        local_8i->f0C = 0;
        local_8i->f14 = (int)D_0070A060;
        local_8i->f1C = (int)D_0070A060;
        local_10l->f00 = local_10l->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_10l + 7) = 58;
        func_00666BBB(0, (int)local_38p);
        func_00666BBB(1, (int)local_20o);
        func_00666BBB(2, (int)local_B0c);
        func_00666BBB(3, (int)local_9Ci);
        func_00669EEE((S_00669EEE_m64 *)local_10l);
        func_00666BBB(0, (int)local_84d);
        func_00666BBB(1, (int)local_6Ci);
        func_00666BBB(2, (int)local_38p);
        func_00666BBB(3, (int)local_20o);
        local_8i->f00 = local_8i->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_8i + 7) = 58;
        func_00669EEE((S_00669EEE_m64 *)local_8i);
    }
    D_00C10118 = (S_0044246C_m50 *)local_8i;
    if (local_A0c->f02 >= 26) {
        local_A0c->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_A0c->f02 >= local_A0c->f18) {
            local_A0c->f14 -= local_A0c->f1A;
            local_A0c->f1A += local_A0c->f1A >> 5;
            if (local_A0c->f14 < 2) {
                local_A0c->f14 = 2;
            }
            local_A0c->f04 += local_A0c->f16;
            local_A0c->f16 += local_A0c->f16 >> 5;
        }
        local_A0c->f02++;
    }
}

/* @draft 0x00446120 ff7 func_00446120 */
void func_00446120(void)
{
    int unused_B4n;
    int local_B0c[4];
    S_00446120_mA0 *local_A0c;
    int local_9Ci[4];
    s16 local_8Ci[2];
    s16 local_88g;
    int local_84d[4];
    s16 local_74e[2];
    s16 local_70f;
    int local_6Ci[4];
    int local_5Cf;
    s16 local_58d[2];
    s16 local_54d;
    int unused_50m;
    s16 local_4Cd[2];
    s16 local_48b;
    int unused_44k;
    s16 local_40p[2];
    s16 local_3Cd;
    int local_38p[4];
    s16 local_28n[2];
    s16 local_24o;
    int local_20o[4];
    S_00446120_m10 *local_10l;
    int local_Ck;
    S_00446120_m8 *local_8i;
    int unused_4m;

    local_A0c = (S_00446120_mA0 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74e[0] = local_A0c->f04 - (local_A0c->f14 >> 1);
    local_4Cd[0] = local_74e[0];
    local_28n[0] = local_4Cd[0];
    local_8Ci[0] = local_A0c->f04 + (local_A0c->f14 >> 1);
    local_58d[0] = local_8Ci[0];
    local_40p[0] = local_58d[0];
    local_40p[1] = local_A0c->f06;
    local_28n[1] = local_40p[1];
    local_58d[1] = 0;
    local_4Cd[1] = local_58d[1];
    local_8Ci[1] = local_A0c->f06 - 500;
    local_74e[1] = local_8Ci[1];
    local_88g = local_A0c->f08;
    local_70f = local_88g;
    local_54d = local_70f;
    local_48b = local_54d;
    local_3Cd = local_48b;
    local_24o = local_3Cd;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_10l = (S_00446120_m10 *)func_00666D07();
    local_8i = (S_00446120_m8 *)((int)local_10l + 36);
    func_0066749B((P_00A9D7E0 *)(int)local_28n, (P_00A488B4 *)(int)local_40p, (P_00A488B4 *)(int)local_4Cd);
    func_006674CD();
    func_0066751C((int *)(int)&local_Ck);
    func_00666ACA(0, (int)local_38p);
    func_00666ACA(1, (int)local_20o);
    func_00666ACA(2, (int)local_B0c);
    local_5Cf = local_Ck >> 2;
    if (local_5Cf > 0) {
        func_0066749B((P_00A9D7E0 *)(int)local_58d, (P_00A488B4 *)(int)local_74e, (P_00A488B4 *)(int)local_8Ci);
        func_006674CD();
        func_00666ACA(0, (int)local_9Ci);
        func_00666ACA(1, (int)local_84d);
        func_00666ACA(2, (int)local_6Ci);
        local_10l->f04 = (int)D_00B07070;
        local_10l->f0C = (int)D_00B07070;
        local_10l->f14 = (int)D_00603030;
        local_10l->f1C = (int)D_00603030;
        local_8i->f04 = 0;
        local_8i->f0C = 0;
        local_8i->f14 = (int)D_00B07070;
        local_8i->f1C = (int)D_00B07070;
        local_10l->f00 = local_10l->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_10l + 7) = 58;
        func_00666BBB(0, (int)local_38p);
        func_00666BBB(1, (int)local_20o);
        func_00666BBB(2, (int)local_B0c);
        func_00666BBB(3, (int)local_9Ci);
        func_00669EEE((S_00669EEE_m64 *)local_10l);
        func_00666BBB(0, (int)local_84d);
        func_00666BBB(1, (int)local_6Ci);
        func_00666BBB(2, (int)local_38p);
        func_00666BBB(3, (int)local_20o);
        local_8i->f00 = local_8i->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_8i + 7) = 58;
        func_00669EEE((S_00669EEE_m64 *)local_8i);
    }
    D_00C10118 = (S_0044246C_m50 *)local_8i;
    if (local_A0c->f02 >= 26) {
        local_A0c->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_A0c->f02 >= local_A0c->f18) {
            local_A0c->f14 -= local_A0c->f1A;
            local_A0c->f1A += local_A0c->f1A >> 5;
            if (local_A0c->f14 < 2) {
                local_A0c->f14 = 2;
            }
        }
        local_A0c->f02++;
    }
}

/* @draft 0x004464DB ff7 func_004464DB */
void func_004464DB(void)
{
    int unused_B4n;
    int local_B0c[4];
    S_004464DB_mA0 *local_A0c;
    int local_9Ci[4];
    s16 local_8Ci[2];
    s16 local_88g;
    int local_84d[4];
    s16 local_74e[2];
    s16 local_70f;
    int local_6Ci[4];
    int local_5Cf;
    s16 local_58d[2];
    s16 local_54d;
    int unused_50m;
    s16 local_4Cd[2];
    s16 local_48b;
    int unused_44k;
    s16 local_40p[2];
    s16 local_3Cd;
    int local_38p[4];
    s16 local_28n[2];
    s16 local_24o;
    int local_20o[4];
    S_004464DB_m10 *local_10l;
    int local_Ck;
    S_004464DB_m8 *local_8i;
    int unused_4m;

    local_A0c = (S_004464DB_mA0 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74e[0] = local_A0c->f04 - (local_A0c->f14 >> 1);
    local_4Cd[0] = local_74e[0];
    local_28n[0] = local_4Cd[0];
    local_8Ci[0] = local_A0c->f04 + (local_A0c->f14 >> 1);
    local_58d[0] = local_8Ci[0];
    local_40p[0] = local_58d[0];
    local_40p[1] = local_A0c->f06;
    local_28n[1] = local_40p[1];
    local_58d[1] = 0;
    local_4Cd[1] = local_58d[1];
    local_8Ci[1] = local_A0c->f06 - 400;
    local_74e[1] = local_8Ci[1];
    local_88g = local_A0c->f08;
    local_70f = local_88g;
    local_54d = local_70f;
    local_48b = local_54d;
    local_3Cd = local_48b;
    local_24o = local_3Cd;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_10l = (S_004464DB_m10 *)func_00666D07();
    local_8i = (S_004464DB_m8 *)((int)local_10l + 36);
    func_0066749B((P_00A9D7E0 *)(int)local_28n, (P_00A488B4 *)(int)local_40p, (P_00A488B4 *)(int)local_4Cd);
    func_006674CD();
    func_0066751C((int *)(int)&local_Ck);
    func_00666ACA(0, (int)local_38p);
    func_00666ACA(1, (int)local_20o);
    func_00666ACA(2, (int)local_B0c);
    local_5Cf = local_Ck >> 2;
    if (local_5Cf > 0) {
        func_0066749B((P_00A9D7E0 *)(int)local_58d, (P_00A488B4 *)(int)local_74e, (P_00A488B4 *)(int)local_8Ci);
        func_006674CD();
        func_00666ACA(0, (int)local_9Ci);
        func_00666ACA(1, (int)local_84d);
        func_00666ACA(2, (int)local_6Ci);
        local_10l->f04 = (int)D_00B0B0B0;
        local_10l->f0C = (int)D_00B0B0B0;
        local_10l->f14 = (int)D_00707070;
        local_10l->f1C = (int)D_00707070;
        local_8i->f04 = 0;
        local_8i->f0C = 0;
        local_8i->f14 = (int)D_00B0B0B0;
        local_8i->f1C = (int)D_00B0B0B0;
        local_10l->f00 = local_10l->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_10l + 7) = 58;
        func_00666BBB(0, (int)local_38p);
        func_00666BBB(1, (int)local_20o);
        func_00666BBB(2, (int)local_B0c);
        func_00666BBB(3, (int)local_9Ci);
        func_00669EEE((S_00669EEE_m64 *)local_10l);
        func_00666BBB(0, (int)local_84d);
        func_00666BBB(1, (int)local_6Ci);
        func_00666BBB(2, (int)local_38p);
        func_00666BBB(3, (int)local_20o);
        local_8i->f00 = local_8i->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_8i + 7) = 58;
        func_00669EEE((S_00669EEE_m64 *)local_8i);
    }
    D_00C10118 = (S_0044246C_m50 *)local_8i;
    if (local_A0c->f02 >= 30) {
        local_A0c->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_A0c->f02 >= local_A0c->f18) {
            local_A0c->f14 -= local_A0c->f1A;
            local_A0c->f1A += local_A0c->f1A >> 4;
            if (local_A0c->f14 < 2) {
                local_A0c->f14 = 2;
            }
        }
        local_A0c->f02++;
    }
}

/* @draft 0x00446896 ff7 func_00446896 */
void func_00446896(void)
{
    int local_6Cl[8];
    S_00446896_m4C *local_4Cm;
    int local_48g;
    int local_44h;
    int local_40f;
    int local_3C;
    int local_38c;
    S_00446896_m34 *local_34e;
    int local_30e;
    int unused_2Ca;
    s16 local_28c[4];
    s16 local_20p[4];
    s16 local_18a[2];
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_4Cm = (S_00446896_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_34e = (S_00446896_m34 *)(local_4Cm->f1C * 0x960 + (int)D_009E1950);
    func_005D2D70(D_009E3EE4, 8, (P_00BADF18 *)(int)local_20p);
    func_005D2D70(D_009E3EE4, 10, (P_00BADF18 *)(int)local_28c);
    local_18a[0] = 0;
    local_18a[1] = 0x800;
    local_14n = 0;
    D_007CE2E0 = func_00688985(0, D_009E3FC4);
    D_007CE2E4 = func_00688945(0, D_009E3FC4);
    for (local_30e = 0; local_30e < 100; local_30e++) {
        if (local_34e[local_30e].f00) {
            D_007CE2EC = local_34e[local_30e].f02;
            local_38c = local_34e[local_30e].f10;
            if (local_38c & 1) {
                local_34e[local_30e].f08 = D_009E3ED4 + local_38c;
            } else {
                local_34e[local_30e].f08 = D_009E3ED4 - local_38c;
            }
            func_0066239E((P_00B3F1F0 *)(int)local_18a, (S_00663133_8 *)(int)local_6Cl);
            local_8i = local_34e[local_30e].f16;
            local_Ck = local_8i;
            local_10o = local_Ck;
            func_00662E50((S_005D2B8F_C *)(int)local_6Cl, (P_00A97BB4 *)(int)&local_10o);
            func_005D2AB4((P_009E5084 *)((int)local_34e + local_30e * 24 + 4), local_34e[local_30e].f16, -(local_34e[local_30e].f16 >> 3));
            D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE2E0, D_00BD27D8 + 112, 12, D_00C10118);
            if (!D_00DB2454) {
                local_34e[local_30e].f04 += local_34e[local_30e].f0C;
                local_34e[local_30e].f06 += local_34e[local_30e].f0E;
                local_34e[local_30e].f0C -= local_34e[local_30e].f0C >> 3;
                local_34e[local_30e].f0E -= local_34e[local_30e].f0E >> 3;
                if (local_34e[local_30e].f02 >= 7) {
                    local_34e[local_30e].f00 = 0;
                }
                local_34e[local_30e].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_4Cm->f02 >= 118) {
            local_4Cm->f00 = 0xffff;
        }
        if (local_4Cm->f02 >= 32 && local_4Cm->f02 <= 111) {
            local_40f = 0x1900;
            local_48g = local_4Cm->f02 >> 4;
            if (!local_48g) {
                local_48g = 1;
            }
            if (local_48g >= 2) {
                local_48g = 2;
            }
            for (local_30e = 0; local_30e < local_48g; local_30e++) {
                for (local_3C = 0; local_3C < 100 && local_34e[local_3C].f00; local_3C++) {
                }
                if (local_3C >= 100) {
                    break;
                }
                local_34e[local_3C].f00 = 1;
                local_34e[local_3C].f02 = 0;
                local_34e[local_3C].f04 = local_20p[0] - (rand() % 0x44c - 700);
                local_34e[local_3C].f06 = local_20p[1] + rand() % 0x578 + (-900);
                local_34e[local_3C].f08 = rand() % 1000 + 700;
                local_34e[local_3C].f0C = -(rand() % 55 + 30);
                local_34e[local_3C].f0E = rand() % 40 + 28;
                local_44h = rand() % 0xb00 + 0xb00;
                local_34e[local_3C].f16 = local_40f * local_44h >> 12;
            }
            for (local_30e = 0; local_30e < local_48g; local_30e++) {
                for (local_3C = 0; local_3C < 100 && local_34e[local_3C].f00; local_3C++) {
                }
                if (local_3C >= 100) {
                    break;
                }
                local_34e[local_3C].f00 = 1;
                local_34e[local_3C].f02 = 0;
                local_34e[local_3C].f04 = local_28c[0] - (rand() % 0x834 - 0x514) + 700;
                local_34e[local_3C].f06 = local_28c[1] + rand() % 0x4b0 + (-600);
                local_34e[local_3C].f08 = rand() % 900 + 700;
                local_34e[local_3C].f0C = -(rand() % 105 + 60);
                local_34e[local_3C].f0E = rand() % 40 + 28;
                local_44h = rand() % 0x800 + 0xa00;
                local_34e[local_3C].f16 = local_40f * local_44h >> 12;
            }
        }
        local_4Cm->f02++;
    }
}

/* @draft 0x00446E9B ff7 func_00446E9B */
void func_00446E9B(void)
{
    S_00446E9B_m34 *local_34k;
    int local_30;
    int local_2Ci;
    int local_28g;
    int local_24e;
    int local_20b;
    S_00446E9B_m1C *local_1Cc;
    int local_18a;
    int unused_14i;
    s16 local_10l[4];
    s16 local_8i[4];

    local_34k = (S_00446E9B_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Cc = (S_00446E9B_m1C *)(local_34k->f1C * 0x960 + (int)D_009E1950);
    func_005D2D70(D_009E3EE4, 21, (P_00BADF18 *)(int)local_8i);
    func_005D2D70(D_009E3EE4, 23, (P_00BADF18 *)(int)local_10l);
    D_007CE2F0 = func_00688985(0, D_009E3FC4);
    D_007CE2F4 = func_00688945(0, D_009E3FC4);
    for (local_18a = 0; local_18a < 100; local_18a++) {
        if (local_1Cc[local_18a].f00) {
            D_007CE2FC = local_1Cc[local_18a].f02;
            local_20b = local_1Cc[local_18a].f10;
            if (local_20b & 1) {
                local_1Cc[local_18a].f08 = D_009E3ED4 + local_20b;
            } else {
                local_1Cc[local_18a].f08 = D_009E3ED4 - local_20b;
            }
            func_005D2AB4((P_009E5084 *)((int)local_1Cc + local_18a * 24 + 4), local_1Cc[local_18a].f16, -(local_1Cc[local_18a].f16 >> 3));
            D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE2F0, D_00BD27D8 + 112, 12, D_00C10118);
            if (!D_00DB2454) {
                local_1Cc[local_18a].f04 += local_1Cc[local_18a].f0C;
                local_1Cc[local_18a].f06 += local_1Cc[local_18a].f0E;
                local_1Cc[local_18a].f0C -= local_1Cc[local_18a].f0C >> 3;
                local_1Cc[local_18a].f0E -= local_1Cc[local_18a].f0E >> 3;
                if (local_1Cc[local_18a].f02 >= 7) {
                    local_1Cc[local_18a].f00 = 0;
                }
                local_1Cc[local_18a].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_34k->f02 >= 118) {
            local_34k->f00 = 0xffff;
        }
        if (local_34k->f02 >= 32 && local_34k->f02 <= 111) {
            local_28g = 0x1900;
            local_30 = local_34k->f02 >> 4;
            if (!local_30) {
                local_30 = 1;
            }
            if (local_30 >= 2) {
                local_30 = 2;
            }
            for (local_18a = 0; local_18a < local_30; local_18a++) {
                for (local_24e = 0; local_24e < 100 && local_1Cc[local_24e].f00; local_24e++) {
                }
                if (local_24e >= 100) {
                    break;
                }
                local_1Cc[local_24e].f00 = 1;
                local_1Cc[local_24e].f02 = 0;
                local_1Cc[local_24e].f04 = local_8i[0] + rand() % 0x44c + (-700);
                local_1Cc[local_24e].f06 = local_8i[1] + rand() % 0x578 + (-900);
                local_1Cc[local_24e].f08 = rand() % 1000 + 700;
                local_1Cc[local_24e].f0C = rand() % 55 + 30;
                local_1Cc[local_24e].f0E = rand() % 40 + 28;
                local_2Ci = rand() % 0xb00 + 0xb00;
                local_1Cc[local_24e].f16 = local_28g * local_2Ci >> 12;
            }
            for (local_18a = 0; local_18a < local_30; local_18a++) {
                for (local_24e = 0; local_24e < 100 && local_1Cc[local_24e].f00; local_24e++) {
                }
                if (local_24e >= 100) {
                    break;
                }
                local_1Cc[local_24e].f00 = 1;
                local_1Cc[local_24e].f02 = 0;
                local_1Cc[local_24e].f04 = local_10l[0] + rand() % 0x834 + (-0x7d0);
                local_1Cc[local_24e].f06 = local_10l[1] + rand() % 0x4b0 + (-600);
                local_1Cc[local_24e].f08 = rand() % 900 + 700;
                local_1Cc[local_24e].f0C = rand() % 105 + 60;
                local_1Cc[local_24e].f0E = rand() % 40 + 28;
                local_2Ci = rand() % 0x800 + 0xa00;
                local_1Cc[local_24e].f16 = local_28g * local_2Ci >> 12;
            }
        }
        local_34k->f02++;
    }
}

/* @draft 0x00447445 ff7 func_00447445 */
void func_00447445(void)
{
    S_00447445_m24 *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int unused_10l;
    S_00447445_mC *local_Ci;
    int local_8h;
    int unused_4m;

    local_24k = (S_00447445_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ci = (S_00447445_mC *)(local_24k->f1C * 0x960 + (int)D_009E1950);
    D_007CE300 = func_00688985(1, D_009E3FC4);
    D_007CE304 = func_00688945(1, D_009E3FC4);
    for (local_8h = 0; local_8h < 100; local_8h++) {
        if (local_Ci[local_8h].f00) {
            D_007CE30C = local_Ci[local_8h].f02;
            func_005D2AB4((P_009E5084 *)((int)local_Ci + local_8h * 24 + 4), local_Ci[local_8h].f16, -(local_Ci[local_8h].f16 >> 3));
            D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE300, D_00BD27D8 + 112, 12, D_00C10118);
            if (!D_00DB2454) {
                local_Ci[local_8h].f04 += local_Ci[local_8h].f0C;
                local_Ci[local_8h].f06 += local_Ci[local_8h].f0E;
                local_Ci[local_8h].f08 += local_Ci[local_8h].f10;
                local_Ci[local_8h].f0C -= local_Ci[local_8h].f0C >> 4;
                local_Ci[local_8h].f0E -= local_Ci[local_8h].f0E >> 4;
                local_Ci[local_8h].f10 -= local_Ci[local_8h].f10 >> 4;
                if (local_Ci[local_8h].f02 >= 15) {
                    local_Ci[local_8h].f00 = 0;
                }
                local_Ci[local_8h].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 >= 91) {
            local_24k->f00 = 0xffff;
        }
        if (local_24k->f02 >= 1 && local_24k->f02 <= 76) {
            local_18e = 0x1900;
            local_20i = local_24k->f02 >> 3;
            if (!local_20i) {
                local_20i = 1;
            }
            if (local_20i >= 3) {
                local_20i = 3;
            }
            for (local_8h = 0; local_8h < local_20i; local_8h++) {
                for (local_14b = 0; local_14b < 100 && local_Ci[local_14b].f00; local_14b++) {
                }
                if (local_14b >= 100) {
                    break;
                }
                local_Ci[local_14b].f00 = 1;
                local_Ci[local_14b].f02 = 0;
                local_Ci[local_14b].f04 = rand() % 0xa28 + 400;
                local_Ci[local_14b].f06 = D_009E3ED2 - 400;
                local_Ci[local_14b].f08 = D_009E3ED4 + rand() % 300 + (-150);
                local_Ci[local_14b].f0C = rand() % 55 + 30;
                local_Ci[local_14b].f0E = rand() % 80 + 160;
                local_Ci[local_14b].f10 = -(rand() % 60 + 20);
                local_1Cj = rand() % 0x800 + 0xb00;
                local_Ci[local_14b].f16 = local_18e * local_1Cj >> 12;
            }
            for (local_8h = 0; local_8h < local_20i; local_8h++) {
                for (local_14b = 0; local_14b < 100 && local_Ci[local_14b].f00; local_14b++) {
                }
                if (local_14b >= 100) {
                    break;
                }
                local_Ci[local_14b].f00 = 1;
                local_Ci[local_14b].f02 = 0;
                local_Ci[local_14b].f04 = -(rand() % 0xa28 + 400);
                local_Ci[local_14b].f06 = D_009E3ED2 - 400;
                local_Ci[local_14b].f08 = D_009E3ED4 - (rand() % 300 - 150);
                local_Ci[local_14b].f0C = -(rand() % 55 + 30);
                local_Ci[local_14b].f0E = rand() % 80 + 160;
                local_Ci[local_14b].f10 = rand() % 60 + 20;
                local_1Cj = rand() % 0x800 + 0xb00;
                local_Ci[local_14b].f16 = local_18e * local_1Cj >> 12;
            }
        }
        local_24k->f02++;
    }
}
