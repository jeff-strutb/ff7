#include "game.h"

/* @draft 0x00526D10 ff7 func_00526D10 */
void func_00526D10(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4F470) {
        local_E4o = 13;
        local_4i = (S_00428FFC_mC *)D_008947A0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/TELE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4F470, local_18e);
    }
}

/* @draft 0x00526DA0 ff7 func_00526DA0 */
void func_00526DA0(int arg0, int arg1)
{
    func_00526D10();
    func_00526DBA(arg0, arg1);
}

/* @draft 0x00526DBA ff7 func_00526DBA */
void func_00526DBA(int arg0, int arg1)
{
    S_00526DBA_m4 *local_4i;

    D_00B4F46C = arg0;
    local_4i = (S_00526DBA_m4 *)(func_005BEBC0((int)func_00526E28) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
    func_005D2D70(arg1, D_00BD2828[arg1].f3A, (P_00BADF18 *)&D_00B4F460);
    func_005BFE39(arg0, (S_005BFE39_C *)((int)local_4i + 4));
}

/* @draft 0x00526E28 ff7 func_00526E28 */
void func_00526E28(void)
{
    S_00526E28_m8 *local_8a;
    S_00526E28_m4 *local_4i;

    local_4i = (S_00526E28_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = (S_00526E28_m8 *)(func_005BEBC0((int)func_00526F40) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f04 + 0x1000;
            local_8a->f06 = 0;
            local_8a->f08 = local_4i->f08;
            local_8a->f0C = 0xfdde;
            local_8a->f10 = 0;
            local_8a->f0E = 0;
            func_00736F40(40, 64, 371, 0, 0, 0, 0, 0, 0);
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            func_005BFBD5(0xc00, 10);
        }
        local_4i->f02++;
        if (local_4i->f02 == 45) {
            local_4i->f00 = 0xffff;
            func_005BFBD5(0, 10);
        }
    }
}

/* @draft 0x00526F40 ff7 func_00526F40 */
void func_00526F40(void)
{
    s16 local_1Ck[4];
    S_00526F40_m14 *local_14g;
    s16 local_10e;
    s16 local_Cg;
    S_00526F40_m8 *local_8g;
    int local_4i;

    local_8g = (S_00526F40_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894948 = func_00688985(3, D_00B4F470);
    D_0089494C = func_00688945(3, D_00B4F470);
    D_00894958 = func_00688905(1, D_00B4F470);
    func_005D2AB4((P_009E5084 *)&D_00B4F460, 0x3000, 0);
    if (D_00894948) {
        D_00894954 = local_8g->f02 % D_00894948->f00->f04;
    }
    D_00B4F468 = func_005D1F6B((S_005D1F6B_8 *)&D_00894948, D_00BD27D8 + 112, 12, D_00B4F468);
    func_005D2AB4((P_009E5084 *)&D_00B4F460, 0x1000, 0);
    func_00662E1F(0, 0, 0);
    D_00B4F468 = func_005D1B14((S_005D1B14_8 *)&D_00894958, D_00BD27D8 + 112, 12, D_00B4F468);
    if (D_00DB2454) {
    } else {
        local_14g = (S_00526F40_m14 *)(func_005BEBC0((int)func_005276E6) * 32 + (int)&D_00BECDC8[0].f00);
        local_14g->f0C = local_8g->f04;
        local_14g->f10 = local_8g->f08;
        local_14g->f0E = 0;
        local_14g->f16 = local_8g->f02 % 2 + 3;
        local_8g->f04 += local_8g->f0C;
        if (!(local_8g->f02 % 2)) {
            local_14g = (S_00526F40_m14 *)(func_005BEBC0((int)func_00527452) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = local_8g->f04;
            local_14g->f08 = local_8g->f08;
            local_14g->f06 = 0;
            local_Cg = rand() % 0x1000;
            local_14g->f0C = func_00661FBD(local_Cg) * 100 >> 12;
            local_14g->f10 = func_00661FF8(local_Cg) * 100 >> 12;
            local_14g->f0E = -rand() % 200 - 100;
            local_14g->f16 = rand() % 16 + 4;
        }
        local_14g = (S_00526F40_m14 *)(func_005BED02((int)func_00527344) * 32 + (int)&D_00BEDA50[0].f00);
        local_14g->f04 = local_8g->f04 + rand() % 200 + (-100);
        local_14g->f08 = local_8g->f08 + rand() % 200 + (-100);
        local_14g->f06 = 0;
        local_14g->f16 = 5;
        for (local_10e = 0; local_10e < 10; local_10e++) {
            if (D_00B4F46C & 1 << local_10e) {
                func_005D2D70(local_10e, D_00BD2828[local_10e].f2B, (P_00BADF18 *)(int)local_1Ck);
                local_4i = local_1Ck[0] - local_8g->f04;
                if (local_4i < 0) {
                    local_4i = -local_4i;
                }
                if (local_4i < 600) {
                    local_14g = (S_00526F40_m14 *)(func_005BEBC0((int)func_005278A2) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_10e, D_00BD2828[local_10e].f2B, (P_00BADF18 *)((int)local_14g + 12));
                    D_00B4F46C ^= 1 << local_10e;
                    local_14g->f1C = local_10e;
                    func_00736F40(41, 64, 374, 0, 0, 0, 0, 0, 0);
                }
            }
        }
        local_8g->f02++;
        if (local_8g->f02 == 15) {
            local_8g->f00 = 0xffff;
        }
    }
}

/* @draft 0x00527344 ff7 func_00527344 */
void func_00527344(void)
{
    S_00527344_m4 *local_4i;

    local_4i = (S_00527344_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008948A8 = func_00688985(D_008948B8[local_4i->f16], D_00B4F470);
    if (local_4i->f16 != 5) {
        D_008948AC = func_00688945(D_008948B8[local_4i->f16], D_00B4F470);
    } else {
        D_008948AC = func_00428470(1, D_0099F688);
    }
    D_008948B4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008948A8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_008948A8) {
        local_4i->f02++;
        if (local_4i->f02 == D_008948A8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00527452 ff7 func_00527452 */
void func_00527452(void)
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
    S_00527452_m4 *local_4i;

    local_4i = (S_00527452_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008948E0 = func_00688985(4, D_00B4F470);
    D_008948E4 = func_00688945(4, D_00B4F470);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 7 ? 8 : 15 - local_4i->f02;
    local_58j[1] = 0;
    local_58j[0] = local_58j[1];
    local_54g = local_4i->f14;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = local_4i->f16 < 4 ? 0x1400 : 0x2000;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_008948EC = local_4i->f16;
    D_008948EB = local_30g - 8 ? 46 : 44;
    D_008948EA = local_30g * 16;
    D_008948E9 = D_008948EA;
    D_008948E8 = D_008948E9;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008948E0, D_00BD27D8 + 112, 12, D_00BEC990);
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
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005276E6 ff7 func_005276E6 */
void func_005276E6(void)
{
    int local_70j[4];
    int local_60h[2];
    int local_58f[2];
    s16 local_50d[2];
    s16 local_4Cd;
    S_005276E6_m48 *local_48o;
    int local_44m[8];
    int local_24l[8];
    s16 local_4i;

    local_48o = (S_005276E6_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894900 = func_00688905(2, D_00B4F470);
    func_00662598((P_009E5084 *)D_00894920, (S_005D2B8F_C *)(int)local_70j);
    local_50d[0] = local_48o->f0C - D_00B4F460;
    local_50d[1] = local_48o->f0E - D_00B4F462;
    local_4Cd = local_48o->f10 - D_00B4F464;
    local_4i = func_006631F6(local_50d[0] * local_50d[0] + local_50d[1] * local_50d[1] + local_4Cd * local_4Cd);
    func_005D2B8F((P_00A76A1C *)(int)local_50d, (S_005D2B8F_C *)(int)local_44m);
    func_00661AF5((S_005D2B8F_C *)(int)local_44m, (S_005D2B8F_C *)(int)local_70j, (S_00663133_8 *)(int)local_70j);
    D_00894914 = (local_4i << 12) / 0xa28;
    func_00662E50((S_005D2B8F_C *)(int)local_70j, (P_00A97BB4 *)D_00894910);
    *(int *)((char *)local_60h + 2) = D_00B4F460;
    *(int *)((char *)local_60h + 6) = D_00B4F462;
    *(int *)((char *)local_58f + 2) = D_00B4F464;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70j, (S_00660E0B_8 *)(int)local_24l);
    func_00663133((S_00663133_8 *)(int)local_24l);
    func_006631C7((S_00660E0B_8 *)(int)local_24l);
    func_00662E1F(0, 0, 0);
    D_0089490A = local_48o->f02 * 0x400;
    D_00B4F468 = func_005D1B14((S_005D1B14_8 *)&D_00894900, D_00BD27D8 + 112, 12, D_00B4F468);
    if (D_00DB2454) {
    } else {
        local_48o->f02++;
        if (local_48o->f02 == 4) {
            local_48o->f00 = 0xffff;
        }
    }
}

/* @draft 0x005278A2 ff7 func_005278A2 */
void func_005278A2(void)
{
    s16 local_44j[2];
    s16 local_40i;
    s16 local_3Ci[2];
    s16 local_38c;
    int local_34e[8];
    S_005278A2_m14 *local_14c;
    s16 local_10a;
    s16 local_Ci;
    S_005278A2_m8 *local_8h;
    s16 local_4i;

    local_8h = (S_005278A2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8h->f02) {
            for (local_10a = 0; local_10a < 12; local_10a++) {
                local_14c = (S_005278A2_m14 *)(func_005BED02((int)func_00527E25) * 32 + (int)&D_00BEDA50[0].f00);
                local_14c->f04 = local_8h->f0C;
                local_14c->f06 = 0;
                local_14c->f08 = local_8h->f10;
                local_Ci = -rand() % 0x400;
                local_14c->f14 = local_Ci;
                local_3Ci[0] = func_00661FBD(local_Ci) * 160 >> 12;
                local_3Ci[1] = func_00661FF8(local_Ci) * 160 >> 12;
                local_38c = 0;
                local_40i = 0;
                local_44j[0] = local_40i;
                local_44j[1] = local_10a * 256;
                local_14c->f16 = local_44j[1];
                func_00662598((P_009E5084 *)(int)local_44j, (S_005D2B8F_C *)(int)local_34e);
                func_006617FF((S_005D2B8F_C *)(int)local_34e, (P_009E5084 *)(int)local_3Ci, (P_00BADF18 *)((int)local_14c + 12));
            }
        }
        if (local_8h->f02 < 12 && !(local_8h->f02 % 4)) {
            local_Ci = local_8h->f02 >> 2;
            local_4i = D_00BD2828[local_8h->f1C].f12;
            local_14c = (S_005278A2_m14 *)(func_005BEBC0((int)func_00528022) * 32 + (int)&D_00BECDC8[0].f00);
            local_14c->f04 = local_8h->f0C + (func_00661FF8(local_Ci * 0x555) * local_4i >> 12);
            local_14c->f06 = 0;
            local_14c->f08 = local_8h->f10 + (func_00661FBD(local_Ci * 0x555) * local_4i >> 12);
        }
        if (local_8h->f02 < 6) {
            for (local_10a = 0; local_10a < 2; local_10a++) {
                local_14c = (S_005278A2_m14 *)(func_005BEBC0((int)func_00527D04) * 32 + (int)&D_00BECDC8[0].f00);
                local_14c->f04 = local_8h->f0C + rand() % 0x640 + (-800);
                local_14c->f06 = -rand() % 500;
                local_14c->f08 = local_8h->f10 + rand() % 0x640 + (-800);
            }
        }
        if (local_8h->f02 > 18 && local_8h->f02 < 30) {
            local_14c = (S_005278A2_m14 *)(func_005BED02((int)func_00527344) * 32 + (int)&D_00BEDA50[0].f00);
            local_14c->f04 = local_8h->f0C + rand() % 0x4b0 + (-600);
            local_14c->f06 = local_8h->f0E + -rand() % 500 + (-200);
            local_14c->f08 = local_8h->f10 + rand() % 0x4b0 + (-600);
            local_14c->f16 = rand() % 2 + 2;
            local_14c = (S_005278A2_m14 *)(func_005BED02((int)func_00527344) * 32 + (int)&D_00BEDA50[0].f00);
            local_14c->f04 = local_8h->f0C + rand() % 0x4b0 + (-600);
            local_14c->f06 = local_8h->f0E + -rand() % 500 + (-200);
            local_14c->f08 = local_8h->f10 + rand() % 0x4b0 + (-600);
            local_14c->f16 = rand() % 2;
        }
        if (local_8h->f02 == 20) {
            func_005C00C8(local_8h->f1C);
        }
        local_8h->f02++;
        if (local_8h->f02 == 30) {
            local_8h->f00 = 0xffff;
        }
    }
}

/* @draft 0x00527D04 ff7 func_00527D04 */
void func_00527D04(void)
{
    s16 local_8a;
    S_00527D04_m4 *local_4i;

    local_4i = (S_00527D04_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008948D0 = func_00688985(12, D_00B4F470);
    D_008948D4 = func_00688945(12, D_00B4F470);
    local_8a = local_4i->f02 < 8 ? local_4i->f02 : 7;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f02 * 192 + 0x2000, 0);
    D_008948DC = local_8a;
    D_008948DA = 96 - local_4i->f02 * 4;
    D_008948D9 = D_008948DA;
    D_008948D8 = D_008948D9;
    D_00B4F468 = func_005D1F6B((S_005D1F6B_8 *)&D_008948D0, D_00BD27D8 + 112, 12, D_00B4F468);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 24) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00527E25 ff7 func_00527E25 */
void func_00527E25(void)
{
    s16 local_54j[2];
    s16 local_50g;
    int local_4Ch[8];
    s16 local_2Cj;
    s16 local_28e[2];
    s16 local_24b;
    s16 local_20p;
    s16 local_1Cd[8];
    s16 local_Cj;
    int local_8h;
    S_00527E25_m4 *local_4i;

    local_4i = (S_00527E25_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_008948F0 = func_00688985(11, D_00B4F470);
    D_008948F4 = func_00688945(11, D_00B4F470);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cj + local_Cj * 2) = 0;
    }
    local_50g = local_4i->f14 + 0x400;
    local_54j[0] = 0;
    local_54j[1] = local_4i->f16;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x6000;
    local_24b = local_1Cd[0];
    local_2Cj = local_24b;
    func_006619F6((S_00663133_8 *)(int)&local_2Cj, (S_005D2B8F_C *)D_00BEE1E0);
    func_00662598((P_009E5084 *)(int)local_54j, (S_005D2B8F_C *)(int)local_4Ch);
    func_006619F6((S_00663133_8 *)(int)&local_2Cj, (S_005D2B8F_C *)(int)local_4Ch);
    func_00663133((S_00663133_8 *)(int)&local_2Cj);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cj);
    D_008948FA = 128 - local_4i->f02 * 16;
    D_008948F9 = D_008948FA;
    D_008948F8 = D_008948F9;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008948F0, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x00528022 ff7 func_00528022 */
void func_00528022(void)
{
    int local_44h[4];
    int local_34[2];
    int local_2Cf[2];
    S_00528022_m24 *local_24n;
    int local_20m[8];

    local_24n = (S_00528022_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894928 = func_00688905(0, D_00B4F470);
    func_00662598((P_009E5084 *)D_00B4F478, (S_005D2B8F_C *)(int)local_44h);
    D_00894940 = (func_00661FF8(local_24n->f02 * 34) << 13 >> 12) + 0x2000;
    D_00894938 = D_00894940;
    func_00662E50((S_005D2B8F_C *)(int)local_44h, (P_00A97BB4 *)&D_00894938);
    *(int *)((char *)local_34 + 2) = local_24n->f04;
    *(int *)((char *)local_34 + 6) = local_24n->f06;
    *(int *)((char *)local_2Cf + 2) = local_24n->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44h, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00894932 = func_00661FBD(local_24n->f02 * 34) * 128 >> 12;
    D_00B4F468 = func_005D1B14((S_005D1B14_8 *)&D_00894928, D_00BD27D8 + 112, 12, D_00B4F468);
    if (D_00DB2454) {
    } else {
        local_24n->f02++;
        if (local_24n->f02 == 30) {
            local_24n->f00 = 0xffff;
        }
    }
}
