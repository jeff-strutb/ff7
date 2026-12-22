#include "game.h"

/* @draft 0x00447A20 ff7 func_00447A20 */
void func_00447A20(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_009E4000) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_007CE408;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("weapon/beam1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_009E4000, local_18e);
        func_0073F54D(D_007CE3F8);
    }
}

/* @draft 0x00447AC1 ff7 func_00447AC1 */
void func_00447AC1(int arg0, int arg1)
{
    D_009E3FE4 = 0;
    func_00447A20();
    func_00447B09(arg0, arg1);
}

/* @draft 0x00447AE5 ff7 func_00447AE5 */
void func_00447AE5(int arg0, int arg1)
{
    D_009E3FE4 = 1;
    func_00447A20();
    func_00447B09(arg0, arg1);
}

/* @draft 0x00447B09 ff7 func_00447B09 */
void func_00447B09(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00447B9A);
    D_009E3FE0 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_009E3FC8 = local_4i;
            }
        }
    }
    D_009E3FE8 = arg1;
}

/* @draft 0x00447B9A ff7 func_00447B9A */
void func_00447B9A(void)
{
    S_00447B9A_m4 *local_4i;

    local_4i = (S_00447B9A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_00447B9A_m4 *)(func_005BEBC0((int)func_00447C28) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f14 = 0;
    func_005D2D70(D_009E3FC8, D_00BD2828[D_009E3FC8].f2B, (P_00BADF18 *)&D_009E3FD8);
    D_009E3FDE = D_00BD2828[D_009E3FC8].f12 + 256;
}

/* @draft 0x00447C28 ff7 func_00447C28 */
void func_00447C28(void)
{
    int local_24k;
    S_00447C28_m20 *local_20i;
    S_00447C28_m1C *local_1Cj;
    S_00447C28_m18 *local_18e;
    int unused_14n;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    func_005D2D70(D_009E3FE8, D_00BD2828[D_009E3FE8].f2B, (P_00BADF18 *)&D_009E3FD0);
    D_009E3FD6 = D_00BD2828[D_009E3FE8].f12 + 256;
    D_009E3FF0 = D_009E3FD8 - D_009E3FD0;
    D_009E3FF4 = D_009E3FDA - D_009E3FD2;
    D_009E3FF8 = D_009E3FDC - D_009E3FD4;
    func_00663370((P_00A21A58 *)&D_009E3FF0, (P_00A21A58 *)&D_009E3FF0);
    if (D_00DB2454) {
    } else {
        local_1Cj = (S_00447C28_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Cj->f02 == 1) {
            local_18e = (S_00447C28_m18 *)(func_005BEBC0((int)func_00448842) * 32 + (int)&D_00BECDC8[0].f00);
            local_18e->f0C = 0x6000;
            local_18e->f0E = local_18e->f0C / 5;
        }
        if (local_1Cj->f02 == 6) {
            local_18e = (S_00447C28_m18 *)(func_005BEBC0((int)func_00448392) * 32 + (int)&D_00BECDC8[0].f00);
            local_18e->f0C = 0x666;
        }
        if (local_1Cj->f02 == 16) {
            local_8h = 0x2440;
            for (local_4i = 0; local_4i < 3; local_4i++) {
                local_18e = (S_00447C28_m18 *)(func_005BEBC0((int)func_00448261) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18e + 4) = *(Block8 *)&D_009E3FD8;
                local_18e->f04 += 400 - rand() % 800;
                local_18e->f06 += 400 - rand() % 800;
                local_18e->f08 += 400 - rand() % 800;
                local_Ci = rand() % 0xa00 + 0xc00;
                local_18e->f0C = local_8h * local_Ci >> 12;
                local_18e->f14 = rand() % 6;
            }
        }
        if (local_1Cj->f02 >= 18 && local_1Cj->f02 <= 21) {
            local_8h = 0x666;
            for (local_4i = 0; local_4i < 10; local_4i++) {
                local_20i = (S_00447C28_m20 *)(func_005BEBC0((int)func_004480C2) * 32 + (int)&D_00BECDC8[0].f00);
                local_Ci = rand() % 0x1000;
                local_10 = (D_009E3FDE >> 1) + rand() % 100;
                local_20i->f04 = D_009E3FD8 + (func_00661FBD(local_Ci) * local_10 >> 12);
                local_20i->f06 = D_009E3FDA + rand() % 180 + 30;
                local_20i->f08 = D_009E3FDC + (func_00661FF8(local_Ci) * local_10 >> 12);
                local_10 = rand() % 180 + 50;
                local_20i->f0C = func_00661FBD(local_Ci) * local_10 >> 12;
                local_20i->f0E = -(rand() % 60 + 20);
                local_20i->f10 = func_00661FF8(local_Ci) * local_10 >> 12;
                local_Ci = rand() % 0xa00 + 0x800;
                local_20i->f14 = local_8h * local_Ci >> 12;
            }
        }
        if (local_1Cj->f02 == 7) {
            func_005BFF63(40, func_005C0035((P_009E5084 *)&D_009E3FD0), 577);
        }
        if (local_1Cj->f02 == 16) {
            local_24k = func_005C0035((P_009E5084 *)&D_009E3FD8);
            func_005BFF63(41, local_24k, 466);
            func_005BFF63(42, local_24k, 466);
        }
        if (local_1Cj->f02 == 26) {
            func_005C00C8(D_009E3FC8);
        }
        if (local_1Cj->f02 >= 40) {
            local_1Cj->f00 = 0xffff;
            func_0073BF7B(577, 15);
            func_0073BF7B(466, 15);
        }
        local_1Cj->f02++;
    }
}

/* @draft 0x004480C2 ff7 func_004480C2 */
void func_004480C2(void)
{
    S_004480C2_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_004480C2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8a->f02 >= 10) {
        local_4i = 128 - (local_8a->f02 - 10) * 21;
    } else {
        local_4i = 128;
    }
    D_007CE4AA = local_4i;
    D_007CE4A9 = D_007CE4AA;
    D_007CE4A8 = D_007CE4A9;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, -(local_8a->f14 >> 3));
    D_007CE4A0 = func_00688985(0, D_009E4000);
    D_007CE4A4 = func_00688945(0, D_009E4000);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE4A0, D_00BD27D8 + 112, 12, D_00C10118);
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

/* @draft 0x00448261 ff7 func_00448261 */
void func_00448261(void)
{
    S_00448261_m4 *local_4i;

    local_4i = (S_00448261_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4i->f14 > 0) {
        if (!D_00DB2454) {
            local_4i->f14--;
        }
    } else {
        if (D_009E3FE4) {
            D_007CE4B8 = 128;
            D_007CE4B9 = 112;
            D_007CE4BA = 32;
        } else {
            D_007CE4B8 = 128;
            D_007CE4B9 = 128;
            D_007CE4BA = 128;
        }
        D_007CE4BC = local_4i->f02;
        func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f0C, -(local_4i->f0C >> 3));
        D_007CE4B0 = func_00688985(1, D_009E4000);
        D_007CE4B4 = func_00688945(1, D_009E4000);
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007CE4B0, D_00BD27D8 + 112, 12, D_00C10118);
        if (local_4i->f02 >= 15) {
            local_4i->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            local_4i->f02++;
        }
    }
}

/* @draft 0x00448392 ff7 func_00448392 */
void func_00448392(void)
{
    int local_B8b[4];
    int local_A8b[2];
    int local_A0c[2];
    S_00448392_m98 *local_98i;
    s16 local_94f[2];
    s16 local_90f;
    int local_8Cj;
    int local_88g;
    int local_84d;
    int unused_80l[2];
    int local_78e;
    int local_74f;
    int local_70c;
    s16 local_6Cf[2];
    s16 local_68d;
    int local_64d[8];
    int local_44a;
    int local_40b;
    int local_3Cf;
    int unused_38l;
    int local_34p;
    int local_30p;
    int local_2Cd;
    int unused_28j;
    int local_24n;
    int local_20n;
    int local_1C;
    int unused_18i;
    S_005D1B14_8 *local_14;
    int local_10l;
    int local_Cl;
    int local_8i;
    int unused_4m;

    local_98i = (S_00448392_m98 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8Cj = D_009E3FD8 - D_009E3FD0;
    local_88g = 0;
    local_84d = D_009E3FDC - D_009E3FD4;
    local_70c = func_00663370((P_00A21A58 *)(int)&local_8Cj, (P_00A21A58 *)(int)&local_8Cj);
    local_74f = func_005D31B0((P_00A97BB4 *)D_007CE490, (P_00A97BB4 *)(int)&local_8Cj, (P_00A21A58 *)(int)&local_24n);
    func_005D3261(local_74f, (S_005D3261_C *)(int)local_64d, (S_005D3261_10 *)(int)&local_24n);
    local_24n = D_009E3FD8 - D_009E3FD0;
    local_20n = D_009E3FDA - D_009E3FD2;
    local_1C = D_009E3FDC - D_009E3FD4;
    local_78e = func_00663370((P_00A21A58 *)(int)&local_24n, (P_00A21A58 *)(int)&local_24n);
    local_74f = func_005D31B0((P_00A97BB4 *)(int)&local_8Cj, (P_00A97BB4 *)(int)&local_24n, (P_00A21A58 *)(int)&local_34p);
    func_005D3261(local_74f, (S_005D3261_C *)(int)local_B8b, (S_005D3261_10 *)(int)&local_34p);
    func_00661BF4((S_005D2B8F_C *)(int)local_B8b, (S_00660E0B_8 *)(int)local_64d);
    local_44a = D_009E3FD8 - D_009E3FD0;
    local_40b = D_009E3FDA - D_009E3FD2;
    local_3Cf = D_009E3FDC - D_009E3FD4;
    local_34p = D_00BE3808 - D_009E3FD0;
    local_30p = D_00BE380A - D_009E3FD2;
    local_2Cd = D_00BE380C - D_009E3FD4;
    local_74f = local_44a * local_34p + local_40b * local_30p + local_3Cf * local_2Cd >> 12;
    *(int *)local_94f = *(int *)&D_009E3FD0;
    *(int *)&local_90f = *(int *)&D_009E3FD4;
    local_94f[0] += local_74f * local_24n >> 12;
    local_94f[1] += local_74f * local_20n >> 12;
    local_90f += local_74f * local_1C >> 12;
    local_34p = D_00BE3808 - local_94f[0];
    local_30p = D_00BE380A - local_94f[1];
    local_2Cd = D_00BE380C - local_90f;
    func_00663370((P_00A21A58 *)(int)&local_34p, (P_00A21A58 *)(int)&local_34p);
    local_74f = func_005D31B0((P_00A97BB4 *)D_007CE480, (P_00A97BB4 *)(int)&local_34p, (P_00A21A58 *)(int)&local_44a);
    func_0066365F((P_00A97BB4 *)(int)&local_24n, (P_00A97BB4 *)(int)&local_34p, (P_00A21A58 *)(int)&local_44a);
    if (local_40b > 0) {
        local_74f = -local_74f;
    }
    local_6Cf[0] = local_74f;
    local_6Cf[1] = 0;
    local_68d = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_6Cf, (S_00663133_8 *)(int)local_B8b);
    *(int *)((char *)local_A8b + 2) = D_009E3FD0;
    *(int *)((char *)local_A8b + 6) = D_009E3FD2;
    *(int *)((char *)local_A0c + 2) = D_009E3FD4;
    func_00661BF4((S_005D2B8F_C *)(int)local_64d, (S_00660E0B_8 *)(int)local_B8b);
    local_74f = (func_006631F6(local_78e) << 12) / 0x5f5;
    if (local_98i->f02 < 3) {
        local_74f = local_74f / 3 * local_98i->f02;
    }
    local_10l = local_74f;
    local_8i = local_98i->f0C;
    local_Cl = local_8i;
    func_00662E50((S_005D2B8F_C *)(int)local_B8b, (P_00A97BB4 *)(int)&local_10l);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_B8b, (S_00660E0B_8 *)(int)local_B8b);
    func_00663133((S_00663133_8 *)(int)local_B8b);
    func_006631C7((S_00660E0B_8 *)(int)local_B8b);
    local_14 = (S_005D1B14_8 *)func_00660AC0(0);
    local_14->f00 = func_00688905((D_009E3FE4 != 0) + 2, D_009E4000);
    local_14->f04 = 136;
    local_14->f08 = 0;
    local_14->f0A = 0;
    local_14->f0C = 0;
    local_14->f0E = 0;
    if (local_98i->f02 >= 4) {
        local_14->f0A = (local_98i->f02 - 4) * 682;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_98i->f02 >= 10) {
        local_98i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_98i->f02++;
    }
}

/* @draft 0x00448842 ff7 func_00448842 */
void func_00448842(void)
{
    int unused_54b[8];
    S_00448842_m34 *local_34;
    int unused_30m[7];
    S_005D1B14_8 *local_14n;
    int unused_10g[4];

    local_34 = (S_00448842_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)&D_009E3FD0, local_34->f0C, -(local_34->f0C >> 3));
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905((D_009E3FE4 != 0) + 4, D_009E4000);
    local_14n->f04 = 136;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    if (local_34->f02 < 6) {
        local_14n->f0A = 0x1000 - local_34->f02 * 682;
    } else if (local_34->f02 >= 10) {
        local_14n->f0A = (local_34->f02 - 10) * 682;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_34->f02 >= 16) {
        local_34->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_34->f02 < 6) {
            local_34->f0C -= local_34->f0E;
            local_34->f0E -= local_34->f0E / 9;
        }
        local_34->f02++;
    }
}
