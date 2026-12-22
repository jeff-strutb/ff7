#include "game.h"

/* @draft 0x004489D0 ff7 func_004489D0 */
void func_004489D0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_009E44B8) {
        local_E4o = 7;
        local_4i = (S_00428FFC_mC *)D_007CE530;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("weapon/weapon3", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_009E44B8, local_18e);
    }
}

/* @draft 0x00448A60 ff7 func_00448A60 */
void func_00448A60(int arg0, int arg1)
{
    func_004489D0();
    func_00448A7A(arg0, arg1);
}

/* @draft 0x00448A7A ff7 func_00448A7A */
void func_00448A7A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00448ABB);
    D_009E4498 = arg0;
    D_009E449C = arg1;
}

/* @draft 0x00448ABB ff7 func_00448ABB */
void func_00448ABB(void)
{
    S_00448ABB_m4 *local_4i;

    local_4i = (S_00448ABB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_00448ABB_m4 *)(func_005BEBC0((int)func_00448B16) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1C = 0;
    func_005BFE39(D_009E4498, (S_005BFE39_C *)&D_009E4490);
}

/* @draft 0x00448B16 ff7 func_00448B16 */
void func_00448B16(void)
{
    S_00448B16_m24 *local_24k;
    S_00448B16_m20 *local_20i;
    S_00448B16_m1C *local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    s16 local_4i;

    if (D_00DB2454) {
        return;
    }
    local_20i = (S_00448B16_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_20i->f02 < 64) {
        func_005D2D70(D_009E449C, D_00BD2828[D_009E449C].f34, (P_00BADF18 *)&D_009E4208);
        D_009E420E = D_00BD2828[D_009E449C].f12 + 256;
        D_009E44A8 = D_009E4490 - D_009E4208;
        D_009E44AC = D_009E4492 - D_009E420A;
        D_009E44B0 = D_009E4494 - D_009E420C;
        func_00663370((P_00A21A58 *)&D_009E44A8, (P_00A21A58 *)&D_009E44A8);
    }
    if (local_20i->f02 >= 6 && local_20i->f02 <= 40) {
        if (local_20i->f02 < 20) {
            local_18e = 3;
        } else if (local_20i->f02 < 30) {
            local_18e = 2;
        } else {
            local_18e = 1;
        }
        local_Ci = 0x4cc;
        for (local_8h = 0; local_8h < local_18e; local_8h++) {
            local_24k = (S_00448B16_m24 *)(func_005BEBC0((int)func_004496C2) * 32 + (int)&D_00BECDC8[0].f00);
            local_10 = rand() % 0x1000;
            local_14b = D_009E420E / 3 * 2 + rand() % 100;
            local_24k->f04 = D_009E4208 + (func_00661FBD(local_10) * local_14b >> 12);
            local_24k->f06 = D_009E420A + (200 - rand() % 400);
            local_24k->f08 = D_009E420C + (func_00661FF8(local_10) * local_14b >> 12);
            local_14b = rand() % 90 + 90;
            local_24k->f0C = func_00661FBD(local_10) * local_14b >> 12;
            local_24k->f0E = -(rand() % 20 + 26);
            local_24k->f10 = func_00661FF8(local_10) * local_14b >> 12;
            local_10 = rand() % 0x600 + 0xd00;
            local_24k->f14 = local_Ci * local_10 >> 12;
        }
    }
    if (local_20i->f02 == 14) {
        local_Ci = 0x14cc;
        D_009E44A0 = D_009E4208 + (D_009E44A8 * 240 >> 12);
        D_009E44A2 = D_009E420A + (D_009E44AC * 240 >> 12);
        D_009E44A4 = D_009E420C + (D_009E44B0 * 240 >> 12);
        for (local_8h = 0; local_8h < 3; local_8h++) {
            local_1Cj = (S_00448B16_m1C *)(func_005BEBC0((int)func_0044946A) * 32 + (int)&D_00BECDC8[0].f00);
            local_10 = (rand() % 0x400 + 512) * local_8h;
            local_14b = 280 - rand() % 560;
            local_14b += local_8h * 70;
            local_1Cj->f04 = D_009E44A0 + (func_00661FBD(local_10) * local_14b >> 12);
            local_1Cj->f06 = D_009E44A2 + -(rand() % 160 + 80);
            local_1Cj->f08 = D_009E44A4 + (func_00661FF8(local_10) * local_14b >> 12);
            local_10 = rand() % 0x900 + 0xb00;
            local_1Cj->f0C = rand() % 0x1000;
            local_1Cj->f0E = rand() % 128 + 64;
            local_1Cj->f10 = local_1Cj->f0C >> 1;
            local_1Cj->f12 = rand() % 96 + 32;
            local_1Cj->f14 = 0;
            local_1Cj->f16 = local_Ci * local_10 >> 12;
            local_1Cj->f1C = rand() % 6;
            local_1Cj->f1E = rand() % 14 + 28;
            local_1Cj->f16 = local_1Cj->f16 / local_1Cj->f1E;
        }
    }
    if (local_20i->f02 == 20) {
        local_1Cj = (S_00448B16_m1C *)(func_005BEBC0((int)func_0044A0C9) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Cj->f1C = 0;
    }
    if (local_20i->f02 >= 64 && (local_20i->f02 <= 94 && !(local_20i->f02 & 1))) {
        local_1Cj = (S_00448B16_m1C *)(func_005BEBC0((int)func_00449861) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_1Cj + 4) = *(Block8 *)&D_009E4490;
        local_1Cj->f04 += 0x898 - rand() % 0x1130;
        local_1Cj->f06 = -(rand() % 700 + 150);
        local_1Cj->f08 += 0x44c - rand() % 0x898;
        local_1Cj->f1C = local_20i->f1C;
        local_20i->f1C++;
        if (local_20i->f1C >= 8) {
            local_20i->f1C = 0;
        }
    }
    if (local_20i->f02 == 60) {
        local_1Cj = (S_00448B16_m1C *)(func_005BEBC0((int)func_0044930C) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_1Cj + 4) = *(Block8 *)&D_009E4208;
        local_1Cj->f16 = 0xaaa;
        local_1Cj->f14 = 0xaaa;
    }
    if (local_20i->f02 >= 66 && local_20i->f02 <= 110) {
        D_00BEE208 = (local_20i->f02 & 1) * 80;
    }
    if (local_20i->f02 == 6) {
        func_005BFF63(40, func_005C0035((P_009E5084 *)&D_009E4208), 463);
    }
    if (local_20i->f02 == 44) {
        func_005BFF63(40, func_005C0035((P_009E5084 *)&D_009E4208), 120);
    }
    if (local_20i->f02 == 20) {
        func_005BFF63(41, func_005C0035((P_009E5084 *)&D_009E4208), 535);
    }
    if (local_20i->f02 < 20) {
        D_00BF757A = 0;
        D_00BF7579 = D_00BF757A;
        D_00BF7578 = D_00BF7579;
        local_4i = 0;
    } else if (local_20i->f02 >= 20 && local_20i->f02 < 60) {
        local_4i = (local_20i->f02 - 20) * 51;
    } else if (local_20i->f02 >= 122) {
        local_4i = 0x800 - (local_20i->f02 - 122) * 256;
    } else {
        local_4i = 0x800;
    }
    if (local_20i->f02 == 120) {
        for (local_8h = 0; local_8h < 10; local_8h++) {
            if (D_009E4498 & 1 << local_8h) {
                func_005C00C8(local_8h);
            }
        }
    }
    if (local_20i->f02 >= 130) {
        D_00BEE208 = 0;
        local_4i = 0;
        local_20i->f00 = 0xffff;
    }
    D_00BF757C = local_4i;
    local_20i->f02++;
}

/* @draft 0x0044930C ff7 func_0044930C */
void func_0044930C(void)
{
    int unused_54b[8];
    S_0044930C_m34 *local_34;
    int unused_30m[7];
    S_005D1B14_8 *local_14n;
    int unused_10g[4];

    local_34 = (S_0044930C_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_34 + 4), local_34->f14, -(local_34->f14 >> 4));
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(4, D_009E44B8);
    local_14n->f04 = 136;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    if (local_34->f02 >= 1) {
        local_14n->f0A = (local_34->f02 - 1) * 819;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_34->f02 >= 6) {
        local_34->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_34->f14 += local_34->f16;
        if (local_34->f14 > 0x7000) {
            local_34->f14 = 0x7000;
        }
        local_34->f16 += local_34->f16 >> 3;
        local_34->f02++;
    }
}

/* @draft 0x0044946A ff7 func_0044946A */
void func_0044946A(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_0044946A_m24 *local_24g;
    int unused_20p;
    s16 local_1Ch[2];
    s16 local_18c;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_0044946A_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_24g->f1C > 0) {
        if (!D_00DB2454) {
            local_24g->f1C--;
        }
    } else {
        local_1Ch[0] = local_24g->f0C;
        local_1Ch[1] = 0;
        local_18c = local_24g->f10;
        func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
        *(int *)((char *)local_34h + 2) = local_24g->f04;
        *(int *)((char *)local_34h + 6) = local_24g->f06;
        *(int *)((char *)local_2Cl + 2) = local_24g->f08;
        local_8h = local_24g->f14;
        local_Cj = local_8h;
        local_10a = local_Cj;
        func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
        func_00663133((S_00663133_8 *)(int)local_44j);
        func_006631C7((S_00660E0B_8 *)(int)local_44j);
        local_14p = (S_005D1B14_8 *)func_00660AC0(0);
        local_14p->f00 = func_00688905(6, D_009E44B8);
        local_14p->f04 = 8;
        local_14p->f08 = 0;
        local_14p->f0A = 128;
        local_14p->f0C = 32;
        local_14p->f0E = 0;
        if (local_24g->f02 >= 36) {
            local_14p->f0A = 128 - (local_24g->f02 - 36) * 16;
        }
        D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
        if (local_24g->f02 >= 44) {
            local_24g->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            local_24g->f0C += local_24g->f0E;
            local_24g->f10 += local_24g->f12;
            local_24g->f0E--;
            if (local_24g->f0E < 1) {
                local_24g->f0E = 1;
            }
            local_24g->f12--;
            if (local_24g->f12 < 1) {
                local_24g->f12 = 1;
            }
            if (local_24g->f02 < local_24g->f1E) {
                local_24g->f14 += local_24g->f16;
            }
            local_24g->f02++;
        }
    }
}

/* @draft 0x004496C2 ff7 func_004496C2 */
void func_004496C2(void)
{
    S_004496C2_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_004496C2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8a->f02 >= 10) {
        local_4i = 128 - (local_8a->f02 - 10) * 21;
    } else {
        local_4i = 128;
    }
    D_007CE61A = local_4i;
    D_007CE619 = D_007CE61A;
    D_007CE618 = D_007CE619;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, -(local_8a->f14 >> 3));
    D_007CE610 = func_00688985(0, D_009E44B8);
    D_007CE614 = func_00688945(0, D_009E44B8);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE610, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 16) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_8a->f04 += local_8a->f0C;
        local_8a->f06 += local_8a->f0E;
        local_8a->f08 += local_8a->f10;
        local_8a->f0C -= local_8a->f0C >> 3;
        local_8a->f0E += local_8a->f0E >> 3;
        local_8a->f10 -= local_8a->f10 >> 3;
        local_8a->f02++;
    }
}

/* @draft 0x00449861 ff7 func_00449861 */
void func_00449861(void)
{
    S_00449861_m18 *local_18;
    S_00449861_m14 *local_14g;
    S_00449861_m10 *local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14g = (S_00449861_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_14g->f02) {
            if (!(local_14g->f1C & 1)) {
                local_10e = (S_00449861_m10 *)(func_005BEBC0((int)func_00449F08) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_10e + 4) = *(Block8 *)&D_009E4208;
                local_10e->f16 = 0x61d;
                local_10e->f14 = 0x61d;
            }
            local_18 = (S_00449861_m18 *)(func_005BEBC0((int)func_00449D43) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18 + 4) = *(Block8 *)&D_009E4208;
            local_18->f0C = (local_14g->f04 - local_18->f04) / 8;
            local_18->f0E = (local_14g->f06 - local_18->f06) / 8;
            local_18->f10 = (local_14g->f08 - local_18->f08) / 8;
            local_18->f14 = 0xc80;
            local_18->f18 = local_14g->f1C;
            D_009E4008[local_18->f18].f08 = 0;
            D_009E4008[local_18->f18].f04 = 0;
            D_009E4008[local_18->f18].f00 = 0;
            D_009E4008[local_18->f18].f0C = 6;
            D_009E4008[local_18->f18].f10 = -1;
            *(Block8 *)((char *)D_009E4210 + local_18->f18 * 80) = *(Block8 *)((char *)local_18 + 4);
            func_00449B7A((int *)(local_18->f18 * 64 + (int)&D_009E4008[0].f00), (P_009E5084 *)(local_18->f18 * 80 + (int)D_009E4210));
        }
        if (local_14g->f02 == 11) {
            local_8g = 0x30c0;
            for (local_4i = 0; local_4i < 3; local_4i++) {
                local_10e = (S_00449861_m10 *)(func_005BEBC0((int)func_00449C47) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_10e + 4) = *(Block8 *)((char *)local_14g + 4);
                local_10e->f04 += 600 - rand() % 0x4b0;
                local_10e->f06 += 600 - rand() % 0x4b0;
                local_10e->f08 += 600 - rand() % 0x4b0;
                local_Cg = rand() % 0xa00 + 0xc00;
                local_10e->f14 = local_8g * local_Cg >> 12;
                local_10e->f1C = rand() % 6;
            }
            local_14g->f00 = 0xffff;
        }
        if (local_14g->f02 >= 30) {
            local_14g->f00 = 0xffff;
        }
        local_14g->f02++;
    }
}

/* @draft 0x00449B7A ff7 func_00449B7A */
void func_00449B7A(int *arg0, P_009E5084 *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    arg0[5] = arg0[4];
    arg0[4] = *arg0;
    local_4i = arg0[4];
    local_8e = arg0[1];
    local_Cd = arg0[2];
    local_10i = arg0[3];
    arg0[local_4i + 6] = (int)arg1;
    local_4i++;
    local_Cd++;
    if (local_4i >= local_10i) {
        local_4i = 0;
    }
    if (local_Cd >= local_10i) {
        local_Cd = local_10i;
    }
    if (local_4i == local_8e) {
        local_8e++;
        local_Cd--;
        if (local_8e >= local_10i) {
            local_8e = 0;
        }
    }
    *arg0 = local_4i;
    arg0[1] = local_8e;
    arg0[2] = local_Cd;
    arg0[3] = local_10i;
}

/* @draft 0x00449C47 ff7 func_00449C47 */
void func_00449C47(void)
{
    S_00449C47_m4 *local_4i;

    local_4i = (S_00449C47_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4i->f1C > 0) {
        if (!D_00DB2454) {
            local_4i->f1C--;
        }
    } else {
        D_007CE5EC = local_4i->f02;
        func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, -(local_4i->f14 >> 3));
        D_007CE5E0 = func_00688985(1, D_009E44B8);
        D_007CE5E4 = func_00688945(1, D_009E44B8);
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE5E0, D_00BD27D8 + 112, 12, D_00C10118);
        if (local_4i->f02 >= 15) {
            local_4i->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            local_4i->f02++;
        }
    }
}

/* @draft 0x00449D43 ff7 func_00449D43 */
void func_00449D43(void)
{
    S_00449D43_m2C *local_2Ck;
    int *local_28f;
    int local_24d;
    int local_20c;
    int local_1Cd;
    int local_18o;
    int unused_14g[5];

    local_2Ck = (S_00449D43_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28f = (int *)(local_2Ck->f18 * 64 + (int)&D_009E4008[0].f00);
    local_24d = local_2Ck->f18 * 80 + (int)D_009E4210;
    local_1Cd = 0xc80;
    D_007CE5F0 = func_00688985(3, D_009E44B8);
    D_007CE5F4 = func_00688945(3, D_009E44B8);
    local_18o = local_28f[1];
    for (local_20c = 0; local_20c < local_28f[2]; local_18o++, local_20c++) {
        if (local_18o >= local_28f[3]) {
            local_18o = 0;
        }
        func_005D2AB4((P_009E5084 *)local_28f[local_18o + 6], local_1Cd, -(local_1Cd >> 4));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE5F0, D_00BD27D8 + 112, 12, D_00C10118);
        local_1Cd += local_1Cd / 3;
    }
    if (local_2Ck->f02 >= 11) {
        local_2Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        *(Block8 *)((char *)local_24d + *local_28f * 8) = *(Block8 *)((char *)local_2Ck + 4);
        func_00449B7A(local_28f, (P_009E5084 *)(local_24d + *local_28f * 8));
        if (local_2Ck->f02 < 8) {
            local_2Ck->f04 += local_2Ck->f0C;
            local_2Ck->f06 += local_2Ck->f0E;
            local_2Ck->f08 += local_2Ck->f10;
        }
        local_2Ck->f02++;
    }
}

/* @draft 0x00449F08 ff7 func_00449F08 */
void func_00449F08(void)
{
    int local_54j[4];
    int local_44g[2];
    int local_3Cl[2];
    S_00449F08_m34 *local_34g;
    int local_30d[4];
    int local_20e;
    int unused_1Cp[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34g = (S_00449F08_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20e = func_005D31B0((P_00A97BB4 *)D_007CE5C0, (P_00A97BB4 *)&D_009E44A8, (P_00A21A58 *)(int)local_30d);
    func_005D3261(local_20e, (S_005D3261_C *)(int)local_54j, (S_005D3261_10 *)(int)local_30d);
    *(int *)((char *)local_44g + 2) = local_34g->f04;
    *(int *)((char *)local_44g + 6) = local_34g->f06;
    *(int *)((char *)local_3Cl + 2) = local_34g->f08;
    local_8h = local_34g->f14;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_54j);
    func_00663133((S_00663133_8 *)(int)local_54j);
    func_006631C7((S_00660E0B_8 *)(int)local_54j);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(5, D_009E44B8);
    local_14p->f04 = 168;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_34g->f02 >= 4) {
        local_14p->f0A = (local_34g->f02 - 4) * 682;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_34g->f02 >= 10) {
        local_34g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_34g->f14 += local_34g->f16;
        local_34g->f16 += local_34g->f16 >> 4;
        local_34g->f02++;
    }
}

/* @draft 0x0044A0C9 ff7 func_0044A0C9 */
void func_0044A0C9(void)
{
    int local_18;
    S_0044A0C9_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    S_0044A0C9_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_14g = (S_0044A0C9_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_14g->f02 < 13) {
            local_18 = (local_14g->f02 >> 2) + 1;
        } else {
            local_18 = (26 - local_14g->f02 >> 2) + 1;
        }
        if (local_18) {
            for (local_8g = 0; local_8g < local_18; local_8g++) {
                local_4i = (S_0044A0C9_m4 *)(func_005BEBC0((int)func_0044A265) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i->f04 = rand() % 0x1000 - 0x800;
                local_4i->f08 = rand() % 0x1000 - 0x800;
                local_4i->f0C = rand() % 0x800;
                func_00663370((P_00A21A58 *)((int)local_4i + 4), (P_00A21A58 *)((int)local_4i + 4));
                local_Cg = 0x17c0;
                local_10e = rand() % 0xa00 + 0xa00;
                local_Cg = local_Cg * local_10e >> 12;
                local_4i->f18 = 0;
                local_4i->f14 = 0;
                local_4i->f16 = local_Cg / 5;
                local_4i->f1A = local_Cg / 5;
            }
        }
        if (local_14g->f02 >= 26) {
            local_14g->f00 = 0xffff;
        }
        local_14g->f02++;
    }
}

/* @draft 0x0044A265 ff7 func_0044A265 */
void func_0044A265(void)
{
    int local_5Cm[4];
    int local_4Cj[2];
    int local_44h[2];
    int local_3Ci;
    int local_38f;
    int local_34;
    int local_30e;
    int local_2Cf;
    S_0044A265_m28 *local_28p;
    int local_24a[4];
    int local_14n;
    int local_10o;
    int local_Ck;
    int unused_8l[2];

    local_28p = (S_0044A265_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *(Block16 *)&local_3Ci = *(Block16 *)((char *)local_28p + 4);
    local_2Cf = func_005D31B0((P_00A97BB4 *)D_007CE5D0, (P_00A97BB4 *)(int)&local_3Ci, (P_00A21A58 *)(int)local_24a);
    func_005D3261(local_2Cf, (S_005D3261_C *)(int)local_5Cm, (S_005D3261_10 *)(int)local_24a);
    *(int *)((char *)local_4Cj + 2) = D_009E4208;
    *(int *)((char *)local_4Cj + 6) = D_009E420A;
    *(int *)((char *)local_44h + 2) = D_009E420C;
    local_Ck = local_28p->f14;
    local_14n = local_Ck;
    local_10o = local_28p->f18;
    func_00662E50((S_005D2B8F_C *)(int)local_5Cm, (P_00A97BB4 *)(int)&local_14n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Cm, (S_00660E0B_8 *)(int)local_5Cm);
    func_00663133((S_00663133_8 *)(int)local_5Cm);
    func_006631C7((S_00660E0B_8 *)(int)local_5Cm);
    D_007CE600 = func_00688985(2, D_009E44B8);
    D_007CE604 = func_00688945(2, D_009E44B8);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE600, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_28p->f02 >= 10) {
        local_28p->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_28p->f02 < 5) {
            local_28p->f14 += local_28p->f16;
        } else {
            local_28p->f14 -= local_28p->f16;
            local_28p->f16 += local_28p->f16 >> 5;
            if (local_28p->f14 < 0) {
                local_28p->f14 = 0;
            }
        }
        local_28p->f18 += local_28p->f1A;
        local_28p->f1A += local_28p->f1A >> 5;
        if (local_28p->f18 > 0x7000) {
            local_28p->f18 = 0x7000;
        }
        local_28p->f02++;
    }
}
