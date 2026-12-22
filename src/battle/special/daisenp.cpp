#include "game.h"

/* @draft 0x00531360 ff7 func_00531360 */
void func_00531360(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B52388) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008970C0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/daisenp", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B52388, local_18e);
    }
}

/* @draft 0x005313F0 ff7 func_005313F0 */
void func_005313F0(int arg0, int arg1)
{
    D_00B52348 = 0;
    func_00531360();
    func_00531438(arg0, arg1);
}

/* @draft 0x00531414 ff7 func_00531414 */
void func_00531414(int arg0, int arg1)
{
    D_00B52348 = 1;
    func_00531360();
    func_00531438(arg0, arg1);
}

/* @draft 0x00531438 ff7 func_00531438 */
void func_00531438(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00531496);
    D_00B5234C = arg0;
    D_00B51988 = 0;
    func_005BFF63(32, func_005C00A2(arg0), 362);
}

/* @draft 0x00531496 ff7 func_00531496 */
void func_00531496(void)
{
    S_00531496_m24 *local_24k;
    int local_20i;
    s16 local_1Cj[2];
    s16 local_18e;
    int local_14b;
    s16 local_10[2];
    s16 local_Ci;
    int unused_8k;
    int local_4i;

    local_24k = (S_00531496_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_24k->f00 = 0xffff;
    local_24k = (S_00531496_m24 *)(func_005BEBC0((int)func_005316EB) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B5234C, (S_005BFE39_C *)((int)local_24k + 4));
    local_24k->f06 = 0;
    if (D_00B52348) {
        local_24k->f0C = rand() % 0x1000;
        local_24k->f0E = rand() % 96 + 72;
        local_24k->f10 = 0xd80;
        local_24k->f12 = local_24k->f10 * 2;
        local_24k->f14 = 0x2507;
        local_14b = 0x7e0;
        local_20i = local_14b * 2;
        local_10[0] = (rand() % local_20i - local_14b) * 3;
        local_Ci = (rand() % local_20i - local_14b) * 3;
        local_1Cj[0] = local_24k->f04 - local_10[0];
        local_1Cj[1] = 0;
        local_18e = local_24k->f08 - local_Ci;
        local_10[0] = local_24k->f04 + local_10[0];
        local_10[1] = 0;
        local_Ci = local_24k->f08 + local_Ci;
        *(int *)&D_00B52350 = *(int *)local_10;
        *(int *)&D_00B52354 = *(int *)&local_Ci;
        *(Block8 *)((char *)local_24k + 4) = *(Block8 *)&D_00B52350;
        D_00B52358 = local_1Cj[0] - local_10[0];
        D_00B5235C = 0;
        D_00B52360 = local_18e - local_Ci;
        local_4i = func_00663370((P_00A21A58 *)&D_00B52358, (P_00A21A58 *)&D_00B52358);
        local_4i = func_006631F6(local_4i) / 60;
        D_00B52368 = -D_00B52360;
        D_00B5236C = 0;
        D_00B52370 = D_00B52358;
        D_00B52378 = local_4i * D_00B52358 >> 12;
        D_00B5237C = 0;
        D_00B52380 = local_4i * D_00B52360 >> 12;
        local_24k->f18 = local_4i;
    } else {
        local_24k->f10 = 0x900;
        local_24k->f12 = local_24k->f10 * 2;
        local_24k->f14 = 0x1ea0;
    }
    *(Block8 *)&D_00B51980 = *(Block8 *)((char *)local_24k + 4);
}

/* @draft 0x005316EB ff7 func_005316EB */
void func_005316EB(void)
{
    S_005316EB_m1C *local_1Ck;
    S_005316EB_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_005316EB_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 > 1 && local_1Ck->f02 < 45) {
            local_10c = D_00B51988;
            local_18f = (S_005316EB_m18 *)(func_005BEBC0((int)func_00531D45) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f18 = local_10c;
            local_8g = (D_00B52348 != 0) + 4;
            for (local_Ch = 0; local_Ch < local_8g; local_Ch++) {
                local_14d = rand() % 0x1000 + 0x800;
                D_00B51990[local_10c].f00 = local_1Ck->f04 + rand() % local_1Ck->f12 - local_1Ck->f10;
                D_00B51990[local_10c].f02 = 0;
                D_00B51990[local_10c].f04 = local_1Ck->f08 + rand() % local_1Ck->f12 - local_1Ck->f10;
                D_00B51990[local_10c].f06 = local_1Ck->f14 * local_14d >> 12;
                local_10c++;
                if (local_10c >= 311) {
                    local_10c = 0;
                }
            }
            D_00B51988 = local_10c;
        }
        if (local_1Ck->f02 > 4 && local_1Ck->f02 < 50) {
            for (local_Ch = 0; local_Ch < 3; local_Ch++) {
                local_14d = rand() % 0xa00 + 0xc00;
                local_18f = (S_005316EB_m18 *)(func_005BEBC0((int)func_00531B80) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f0C = (D_00B51988 + local_Ch & 0xfff) * 64;
                local_18f->f0E = rand() % 28 + 32;
                local_18f->f10 = local_1Ck->f14 * local_14d >> 12;
                if (D_00B52348) {
                    local_18f->f12 = rand() % 110 + 32;
                    local_18f->f14 = -(rand() % 220 + 400);
                    local_18f->f16 = rand() % 80 + 100;
                } else {
                    local_18f->f12 = rand() % 180 + 48;
                    local_18f->f14 = -(rand() % 260 + 500);
                    local_18f->f16 = rand() % 100 + 120;
                }
            }
        }
        if (local_1Ck->f02 < 8) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = local_1Ck->f02 * 256;
        } else if (local_1Ck->f02 >= 48) {
            local_4i = 0x800 - (local_1Ck->f02 - 48) * 170;
        } else {
            local_4i = 0x800;
        }
        if (local_1Ck->f02 == 55) {
            for (local_Ch = 0; local_Ch < 10; local_Ch++) {
                if (D_00B5234C & 1 << local_Ch) {
                    func_005C00C8(local_Ch);
                }
            }
        }
        if (local_1Ck->f02 >= 60) {
            local_4i = 0;
            local_1Ck->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        if (D_00B52348) {
            D_00B52350 += D_00B52378;
            D_00B52352 = 0;
            D_00B52354 += D_00B52380;
            local_Ch = func_00661FF8(local_1Ck->f0C);
            local_1Ck->f0C += local_1Ck->f0E;
            local_10c = local_1Ck->f18 * 8;
            local_14d = local_10c * local_Ch >> 12;
            local_1Ck->f04 = (local_14d * D_00B52368 >> 12) + D_00B52350;
            local_1Ck->f06 = 0;
            local_1Ck->f08 = (local_14d * D_00B52370 >> 12) + D_00B52354;
        }
        *(Block8 *)&D_00B51980 = *(Block8 *)((char *)local_1Ck + 4);
        local_1Ck->f02++;
    }
}

/* @draft 0x00531B80 ff7 func_00531B80 */
void func_00531B80(void)
{
    int local_34h[8];
    S_00531B80_m14 *local_14g;
    s16 local_10e[2];
    s16 local_Cg;
    s16 local_8g[2];
    s16 local_4i;

    local_14g = (S_00531B80_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008970E4 = local_14g->f02;
    local_8g[0] = 0;
    local_8g[1] = local_14g->f0C;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8g, (S_00663133_8 *)(int)local_34h);
    local_10e[0] = local_14g->f12;
    local_10e[1] = 0;
    local_Cg = 0;
    func_006617FF((S_005D2B8F_C *)(int)local_34h, (P_009E5084 *)(int)local_10e, (P_00BADF18 *)(int)local_10e);
    local_10e[0] += local_14g->f04;
    local_10e[1] += local_14g->f06;
    local_Cg += local_14g->f08;
    func_005D2AB4((P_009E5084 *)(int)local_10e, local_14g->f10, -(local_14g->f10 >> 2));
    D_008970D8 = func_00688985(0, D_00B52388);
    D_008970DC = func_00688945(0, D_00B52388);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008970D8, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_14g->f02 >= 11) {
        local_14g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_14g->f06 += local_14g->f14;
        local_14g->f0C -= local_14g->f0E;
        local_14g->f10 += local_14g->f10 >> 8;
        local_14g->f12 += local_14g->f16;
        local_14g->f16 += local_14g->f16 >> 4;
        local_14g->f02++;
    }
}

/* @draft 0x00531D45 ff7 func_00531D45 */
void func_00531D45(void)
{
    S_00531D45_m20 *local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int unused_10m;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_20k = (S_00531D45_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008970F4 = local_20k->f02;
    local_8g = local_20k->f18;
    D_008970E8 = func_00688985(0, D_00B52388);
    D_008970EC = func_00688945(0, D_00B52388);
    for (local_4i = 0; local_4i < 4; local_4i++) {
        if (!D_00DB2454) {
            local_1Cl = D_00B51980 - D_00B51990[local_8g].f00;
            local_18g = D_00B51982 - D_00B51990[local_8g].f02;
            local_14e = D_00B51984 - D_00B51990[local_8g].f04;
            local_Ch = func_00663370((P_00A21A58 *)(int)&local_1Cl, (P_00A21A58 *)(int)&local_1Cl);
            local_Ch = func_006631F6(local_Ch) >> 5;
            D_00B51990[local_8g].f00 += local_Ch * local_1Cl >> 12;
            D_00B51990[local_8g].f02 += local_Ch * local_18g >> 12;
            D_00B51990[local_8g].f04 += local_Ch * local_14e >> 12;
        }
        func_005D2AB4((P_009E5084 *)((int)&D_00B51990[0].f00 + local_8g * 8), D_00B51990[local_8g].f06, -(D_00B51990[local_8g].f06 >> 2));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008970E8, D_00BD27D8 + 112, 12, D_00C10118);
        local_8g++;
        if (local_8g >= 311) {
            local_8g = 0;
        }
    }
    if (local_20k->f02 >= 11) {
        local_20k->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20k->f02++;
    }
}
