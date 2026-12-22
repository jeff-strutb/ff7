#include "game.h"

/* @draft 0x00564300 ff7 func_00564300 */
void func_00564300(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B66640) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089EB80;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/aleiz", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B66640, local_18e);
    }
}

/* @draft 0x00564390 ff7 func_00564390 */
int func_00564390(int arg0, int arg1)
{
    func_00564300();
    D_00B665E4 = 0;
    func_00564428(arg0, arg1);
    return 0;
}

/* @draft 0x005643B6 ff7 func_005643B6 */
int func_005643B6(int arg0, int arg1)
{
    func_00564300();
    D_00B665E4 = 0;
    func_00564D66(arg0, arg1);
    return 0;
}

/* @draft 0x005643DC ff7 func_005643DC */
int func_005643DC(int arg0, int arg1)
{
    func_00564300();
    D_00B665E4 = 1;
    func_00564D66(arg0, arg1);
    return 0;
}

/* @draft 0x00564402 ff7 func_00564402 */
int func_00564402(int arg0, int arg1)
{
    func_00564300();
    D_00B665E4 = 1;
    func_00564428(arg0, arg1);
    return 0;
}

/* @draft 0x00564428 ff7 func_00564428 */
void func_00564428(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00564485);
    D_00B665E8 = arg0;
    D_00B665EC = arg1;
    func_005BFF63(32, func_005C00A2(arg0), 382);
}

/* @draft 0x00564485 ff7 func_00564485 */
void func_00564485(void)
{
    S_00564485_m20 *local_20h;
    S_00564485_m1C *local_1Ci;
    int local_18d;
    int local_14c;
    int local_10a;
    int local_Cj;
    s16 local_8i[4];

    local_10a = 0;
    for (local_14c = 0; local_10a < 10; local_10a++) {
        if (D_00B665E8 & 1 << local_10a) {
            local_14c++;
            if (local_14c == 1) {
                local_18d = local_10a;
            }
        }
    }
    local_20h = (S_00564485_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20h->f00 = 0xffff;
    local_20h = (S_00564485_m20 *)(func_005BEBC0((int)func_0056467F) * 32 + (int)&D_00BECDC8[0].f00);
    if (local_14c == 1) {
        func_005D2D70(local_18d, D_00BD2828[local_18d].f2B, (P_00BADF18 *)((int)local_20h + 4));
        func_005D2D70(local_18d, D_00BD2828[local_18d].f35, (P_00BADF18 *)(int)local_8i);
        local_20h->f06 = local_8i[1] - 448;
        local_Cj = D_00BD2828[local_18d].f12 + 224;
        if (local_Cj > 950) {
            local_Cj = 950;
        }
        local_1Ci = (S_00564485_m1C *)(func_005BEBC0((int)func_00564AFF) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_1Ci + 4) = *(Block8 *)((char *)local_20h + 4);
        local_1Ci->f0E = local_Cj;
        local_1Ci->f10 = local_Cj * 2;
    } else {
        func_005BFE39(D_00B665E8, (S_005BFE39_C *)((int)local_20h + 4));
        local_20h->f06 = 0xf9e0;
        local_Cj = 0xa80;
        local_1Ci = (S_00564485_m1C *)(func_005BEBC0((int)func_005647B4) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_1Ci + 4) = *(Block8 *)((char *)local_20h + 4);
        local_1Ci->f0E = local_Cj;
    }
    local_20h->f06 -= 672;
    local_20h->f0C = D_00BD2828[D_00B665EC].f160 + 0x800 & 0xfff;
    local_20h->f14 = 42;
}

/* @draft 0x0056467F ff7 func_0056467F */
void func_0056467F(void)
{
    S_0056467F_mC *local_Cb;
    int local_8;
    S_004FAA1C_m14 *local_4i;

    local_Cb = (S_0056467F_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_Cb->f02 == 1) {
        local_4i = func_005BFA10(1);
        *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_Cb + 4);
        local_4i->f10 = local_Cb->f0C;
    } else if (local_Cb->f02 == 32) {
        func_005BFA10(2);
    }
    if (local_Cb->f02 > 1 && local_Cb->f02 < 17) {
        D_00BD7A54 += local_Cb->f14;
    }
    if (local_Cb->f02 > 32 && local_Cb->f02 < 48) {
        D_00BD7A54 -= local_Cb->f14;
    }
    if (local_Cb->f02 == 40) {
        for (local_8 = 0; local_8 < 10; local_8++) {
            if (D_00B665E8 & 1 << local_8) {
                func_005C00C8(local_8);
            }
        }
    }
    if (local_Cb->f02 >= 45) {
        local_Cb->f00 = 0xffff;
    }
    local_Cb->f02++;
}

/* @draft 0x005647B4 ff7 func_005647B4 */
void func_005647B4(void)
{
    S_005647B4_m24 *local_24k;
    S_005647B4_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_24k = (S_005647B4_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_24k->f02 >= 18 && local_24k->f02 <= 21) {
        local_18e = 0x22aa;
        for (local_14b = 0; local_14b < 16; local_14b++) {
            local_20i = (S_005647B4_m20 *)(func_005BEBC0((int)func_005649AB) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20i + 4) = *(Block8 *)((char *)local_24k + 4);
            local_10 = rand() % 0x1000 - 0x800;
            local_Ci = 0;
            local_8h = rand() % 0x1000 - 0x800;
            func_00663370((P_00A21A58 *)(int)&local_10, (P_00A21A58 *)(int)&local_10);
            local_1Cj = local_24k->f0E + rand() % 448;
            local_20i->f0C = local_20i->f04 + (local_1Cj * local_10 >> 12);
            local_20i->f0E = 0;
            local_20i->f10 = local_20i->f08 + (local_1Cj * local_8h >> 12);
            local_20i->f0C = (local_20i->f0C - local_20i->f04) / 16;
            local_20i->f0E = -(rand() % 60 + 250);
            local_20i->f10 = (local_20i->f10 - local_20i->f08) / 16;
            local_1Cj = rand() % 0xc00 + 0xa00;
            local_20i->f14 = local_18e * local_1Cj >> 12;
            local_20i->f18 = -local_20i->f06 / 24;
        }
    }
    if (local_24k->f02 >= 45) {
        local_24k->f00 = 0xffff;
    }
    local_24k->f02++;
}

/* @draft 0x005649AB ff7 func_005649AB */
void func_005649AB(void)
{
    S_005649AB_m4 *local_4i;

    if (D_00B665E4) {
        D_0089EBB6 = 0x7947;
    }
    local_4i = (S_005649AB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089EBAC = (local_4i->f02 >> 1) * 32;
    D_0089EBB8 = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, -(local_4i->f14 >> 4));
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_0089EBA8, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 14) {
        local_4i->f00 = 0xffff;
    }
    if (local_4i->f06 > 0) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E += local_4i->f18;
        local_4i->f18 -= local_4i->f18 >> 4;
        local_4i->f02++;
    }
}

/* @draft 0x00564AFF ff7 func_00564AFF */
void func_00564AFF(void)
{
    S_00564AFF_m14 *local_14i;
    S_00564AFF_m10 *local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_14i = (S_00564AFF_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_14i->f02 >= 18 && local_14i->f02 <= 28) {
        local_8f = 0x22aa;
        for (local_4i = 0; local_4i < 2; local_4i++) {
            local_10d = (S_00564AFF_m10 *)(func_005BEBC0((int)func_00564C66) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cf = rand() % 0xc00 + 0xa00;
            local_10d->f04 = local_14i->f04 + rand() % local_14i->f10 - local_14i->f0E;
            local_10d->f06 = local_14i->f06 + rand() % 100 + (-300);
            local_10d->f08 = local_14i->f08 + rand() % local_14i->f10 - local_14i->f0E;
            local_10d->f0E = local_8f * local_Cf >> 12;
            local_10d->f12 = local_14i->f0E / 6 + rand() % 100;
        }
    }
    if (local_14i->f02 >= 45) {
        local_14i->f00 = 0xffff;
    }
    local_14i->f02++;
}

/* @draft 0x00564C66 ff7 func_00564C66 */
void func_00564C66(void)
{
    S_00564C66_m4 *local_4i;

    if (D_00B665E4) {
        D_0089EBCE = 0x7947;
    }
    local_4i = (S_00564C66_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089EBC4 = (local_4i->f02 & 7) * 32;
    D_0089EBD0 = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f0E, -(local_4i->f0E >> 4));
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_0089EBC0, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 10) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f06 += local_4i->f12;
        local_4i->f12 -= local_4i->f12 >> 3;
        local_4i->f02++;
    }
}

/* @draft 0x00564D66 ff7 func_00564D66 */
void func_00564D66(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00564DA7);
    D_00B665E8 = arg0;
    D_00B665EC = arg1;
}

/* @draft 0x00564DA7 ff7 func_00564DA7 */
void func_00564DA7(void)
{
    S_00564DA7_m14 *local_14i;
    int unused_10;
    int local_Cf;
    int local_8f;
    int unused_4m;

    local_8f = 0;
    for (local_Cf = 0; local_8f < 10; local_8f++) {
        if (D_00B665E8 & 1 << local_8f) {
            local_Cf++;
            if (local_Cf == 1) {
                D_00B665E0 = local_8f;
            }
        }
    }
    local_14i = (S_00564DA7_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i->f00 = 0xffff;
    if (local_Cf == 1) {
        if (D_00B665E4) {
            local_14i = (S_00564DA7_m14 *)(func_005BEBC0((int)func_00565B0F) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(D_00B665E0, D_00BD2828[D_00B665E0].f2B, (P_00BADF18 *)((int)local_14i + 4));
            local_14i->f06 = D_00BD2828[D_00B665E0].f168;
            local_14i->f06 -= 0xa00;
            func_005BFF63(32, func_005C00A2(D_00B665E8), 423);
        } else {
            local_14i = (S_00564DA7_m14 *)(func_005BEBC0((int)func_005653F4) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(D_00B665E0, D_00BD2828[D_00B665E0].f2B, (P_00BADF18 *)((int)local_14i + 4));
            local_14i->f06 = D_00BD2828[D_00B665E0].f168;
            func_005BFF63(32, func_005C00A2(D_00B665E8), 423);
        }
        local_14i->f0C = D_00BD2828[D_00B665E0].f160;
        local_14i->f0E = 700;
        local_14i->f10 = 0;
    } else {
        local_14i = (S_00564DA7_m14 *)(func_005BEBC0((int)func_005653F4) * 32 + (int)&D_00BECDC8[0].f00);
        func_005BFE39(D_00B665E8, (S_005BFE39_C *)((int)local_14i + 4));
        local_14i->f06 = D_00BD2828[D_00B665EC].f168;
        local_14i->f0C = D_00BD2828[D_00B665EC].f160;
        local_14i->f0E = 0x578;
        local_14i->f10 = 1;
        func_005BFF63(32, func_005C00A2(D_00B665E8), 423);
    }
    local_14i = (S_00564DA7_m14 *)(func_005BEBC0((int)func_00565023) * 32 + (int)&D_00BECDC8[0].f00);
}

/* @draft 0x00565023 ff7 func_00565023 */
void func_00565023(void)
{
    S_00565023_m14 *local_14i;
    int unused_10;
    int local_Cf;
    int local_8f;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_14i = (S_00565023_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_14i->f02) {
            for (local_8f = 0; local_8f < 10; local_8f++) {
                D_00B665F0[local_8f].f00 = D_00BD2828[local_8f].f14;
                D_00B665F0[local_8f].f02 = D_00BD2828[local_8f].f24;
                D_00B665F0[local_8f].f04 = D_00BD2828[local_8f].f28;
                D_00B665F0[local_8f].f05 = D_00BD2828[local_8f].f29;
                D_00B665F0[local_8f].f06 = D_00BD2828[local_8f].f2A;
                D_00BD2828[local_8f].f25 |= 1;
                D_00BD2828[local_8f].f14 = 0;
                D_00BD2828[local_8f].f2A = 0;
                D_00BD2828[local_8f].f29 = 0;
                D_00BD2828[local_8f].f28 = 0;
            }
        }
        if (local_14i->f02 < 10) {
            local_Cf = local_14i->f02 * 409;
            for (local_8f = 0; local_8f < 10; local_8f++) {
                D_00BD2828[local_8f].f14 = local_Cf;
            }
        } else if (local_14i->f02 >= 67) {
            local_Cf = 0x1000 - (local_14i->f02 - 67) * 512;
            for (local_8f = 0; local_8f < 10; local_8f++) {
                if (D_00B665E8 & 1 << local_8f) {
                    continue;
                }
                D_00BD2828[local_8f].f14 = local_Cf;
            }
        }
        if (local_14i->f02 >= 38 && local_14i->f02 <= 56) {
            local_Cf = 0x1000 - (local_14i->f02 - 38) * 227;
            for (local_8f = 0; local_8f < 10; local_8f++) {
                if (D_00B665E8 & 1 << local_8f) {
                    D_00BD2828[local_8f].f14 = local_Cf;
                }
            }
        }
        if (local_14i->f02 < 10) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = local_14i->f02 * 409;
        } else if (local_14i->f02 >= 67) {
            local_4i = 0x1000 - (local_14i->f02 - 67) * 512;
        } else {
            local_4i = 0x1000;
        }
        D_00BF757C = local_4i;
        if (local_14i->f02 >= 75) {
            for (local_8f = 0; local_8f < 10; local_8f++) {
                D_00BD2828[local_8f].f25 &= 0xfe;
                D_00BD2828[local_8f].f14 = D_00B665F0[local_8f].f00;
                D_00BD2828[local_8f].f24 = D_00B665F0[local_8f].f02;
                D_00BD2828[local_8f].f28 = D_00B665F0[local_8f].f04;
                D_00BD2828[local_8f].f29 = D_00B665F0[local_8f].f05;
                D_00BD2828[local_8f].f2A = D_00B665F0[local_8f].f06;
            }
            D_00BF757C = 0;
            local_14i->f00 = 0xffff;
        }
        local_14i->f02++;
    }
}

/* @draft 0x005653F4 ff7 func_005653F4 */
void func_005653F4(void)
{
    S_005653F4_m1C *local_1Ck;
    S_005653F4_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_005653F4_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 >= 10 && local_1Ck->f02 <= 32) {
            local_8g = local_1Ck->f02 % 3;
            if (!local_8g) {
                local_8g = (local_1Ck->f0E << 12) / 700;
                local_18f = (S_005653F4_m18 *)(func_005BEBC0((int)func_0056592D) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f0C = 0x800;
                local_18f->f0E = local_8g >> 1;
                local_18f->f10 = local_8g / 8;
                local_18f->f12 = local_8g / 3 * 2;
                local_18f->f14 = local_18f->f12 / 8;
            }
        }
        if (local_1Ck->f02 >= 24 && local_1Ck->f02 <= 38) {
            local_Ch = local_1Ck->f0E;
            local_10c = local_Ch * 2;
            local_4i = local_1Ck->f10 + 4;
            for (local_8g = 0; local_8g < local_4i; local_8g++) {
                local_18f = (S_005653F4_m18 *)(func_005BEBC0((int)func_005657F2) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f04 += rand() % local_10c - local_Ch;
                local_18f->f06 += -(rand() % 233);
                local_18f->f08 += rand() % local_10c - local_Ch;
                local_18f->f0E = 0x555;
                local_14d = rand() % 0xc00 + 0x800;
                local_18f->f0E = local_18f->f0E * local_14d >> 12;
                local_18f->f10 = local_18f->f0E >> 4;
                local_18f->f12 = -(rand() % 120 + 100);
            }
        }
        if (local_1Ck->f02 == 28) {
            local_18f = (S_005653F4_m18 *)(func_005BEBC0((int)func_005656F9) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f0C = local_1Ck->f0C;
            local_18f->f14 = 0xffb0;
        }
        if (local_1Ck->f02 == 60) {
            for (local_8g = 0; local_8g < 10; local_8g++) {
                if (D_00B665E8 & 1 << local_8g) {
                    func_005C00C8(local_8g);
                }
            }
        }
        if (local_1Ck->f02 >= 75) {
            local_1Ck->f00 = 0xffff;
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x005656F9 ff7 func_005656F9 */
void func_005656F9(void)
{
    S_005656F9_mC *local_Cb;
    int unused_8g;
    S_004FAA1C_m14 *local_4i;

    if (D_00DB2454) {
    } else {
        local_Cb = (S_005656F9_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_Cb->f02 == 1) {
            local_4i = func_005BFA10(1);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_Cb + 4);
            local_4i->f10 = local_Cb->f0C;
        } else if (local_Cb->f02 == 26) {
            func_005BFA10(2);
        }
        if (local_Cb->f02 > 1 && local_Cb->f02 < 16) {
            D_00BD7A54 += local_Cb->f14 >> 1;
        } else if (local_Cb->f02 >= 16) {
            D_00BD7A54 += local_Cb->f14;
        }
        if (local_Cb->f02 >= 42) {
            local_Cb->f00 = 0xffff;
        }
        local_Cb->f02++;
    }
}

/* @draft 0x005657F2 ff7 func_005657F2 */
void func_005657F2(void)
{
    S_005657F2_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_005657F2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f0E, -(local_8a->f0E >> 3));
    local_4i = 128 - local_8a->f02 * 6;
    D_0089EBE2 = local_4i;
    D_0089EBE1 = D_0089EBE2;
    D_0089EBE0 = D_0089EBE1;
    D_0089EBD8 = func_00688985(0, D_00B66640);
    D_0089EBDC = func_00688945(0, D_00B66640);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EBD8, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 16) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_8a->f06 += local_8a->f12;
        if (local_8a->f0E < 0) {
            local_8a->f0E = 0;
        }
        local_8a->f12 -= local_8a->f12 >> 4;
        local_8a->f02++;
    }
}

/* @draft 0x0056592D ff7 func_0056592D */
void func_0056592D(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_0056592D_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_0056592D_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = local_20g->f0C;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f0E;
    local_10a = local_8h;
    local_Cj = local_20g->f12;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(1, D_00B66640);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_20g->f02 >= 2) {
        local_14p->f0A = 128 - (local_20g->f02 - 2) * 16;
    } else {
        local_14p->f0A = 128;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20g->f02 >= 10) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f0E += local_20g->f10;
        local_20g->f12 -= local_20g->f14;
        if (local_20g->f12 < 0) {
            local_20g->f12 = 0;
        }
        local_20g->f14 -= local_20g->f14 >> 4;
        local_20g->f02++;
    }
}

/* @draft 0x00565B0F ff7 func_00565B0F */
void func_00565B0F(void)
{
    S_00565B0F_m1C *local_1Ck;
    S_00565B0F_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_00565B0F_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 >= 10 && local_1Ck->f02 <= 32) {
            local_8g = local_1Ck->f02 % 3;
            if (!local_8g) {
                local_8g = (local_1Ck->f0E << 12) / 700;
                local_18f = (S_00565B0F_m18 *)(func_005BEBC0((int)func_0056592D) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f0C = 0;
                local_18f->f0E = local_8g >> 1;
                local_18f->f10 = local_8g / 8;
                local_18f->f12 = local_8g / 3 * 2;
                local_18f->f14 = local_18f->f12 / 8;
            }
        }
        if (local_1Ck->f02 >= 24 && local_1Ck->f02 <= 38) {
            local_Ch = local_1Ck->f0E;
            local_10c = local_Ch * 2;
            local_4i = local_1Ck->f10 + 4;
            for (local_8g = 0; local_8g < local_4i; local_8g++) {
                local_18f = (S_00565B0F_m18 *)(func_005BEBC0((int)func_005657F2) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f04 += rand() % local_10c - local_Ch;
                local_18f->f06 += rand() % 233 + 100;
                local_18f->f08 += rand() % local_10c - local_Ch;
                local_18f->f0E = 0x555;
                local_14d = rand() % 0xc00 + 0x800;
                local_18f->f0E = local_18f->f0E * local_14d >> 12;
                local_18f->f10 = local_18f->f0E >> 4;
                local_18f->f12 = rand() % 100 + 90;
            }
        }
        if (local_1Ck->f02 == 28) {
            local_18f = (S_00565B0F_m18 *)(func_005BEBC0((int)func_005656F9) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            local_18f->f06 += 512;
            local_18f->f0C = local_1Ck->f0C;
            local_18f->f14 = 60;
        }
        if (local_1Ck->f02 == 60) {
            for (local_8g = 0; local_8g < 10; local_8g++) {
                if (D_00B665E8 & 1 << local_8g) {
                    func_005C00C8(local_8g);
                }
            }
        }
        if (local_1Ck->f02 >= 75) {
            local_1Ck->f00 = 0xffff;
        }
        local_1Ck->f02++;
    }
}
