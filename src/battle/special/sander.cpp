#include "game.h"

/* @draft 0x0053DA10 ff7 func_0053DA10 */
void func_0053DA10(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5A040) {
        local_E4o = 13;
        local_4i = (S_00428FFC_mC *)D_00899BF0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/sander", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5A040, local_18e);
    }
}

/* @draft 0x0053DAA0 ff7 func_0053DAA0 */
void func_0053DAA0(int arg0, int arg1)
{
    func_0053DAB5(arg0, arg1);
}

/* @draft 0x0053DAB5 ff7 func_0053DAB5 */
void func_0053DAB5(int arg0, int arg1)
{
    func_005BEBC0((int)func_0053DB23);
    func_0053DA10();
    func_005BFCAE(arg0, arg1, 4, (int)func_0053DB5D);
    func_00430CA2(281, arg1, 0);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0xc00, 10);
}

/* @draft 0x0053DB23 ff7 func_0053DB23 */
void func_0053DB23(void)
{
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00BF756C <= 1) {
        func_005BFBD5(0, 10);
        *local_4i = 0xffff;
    }
}

/* @draft 0x0053DB5D ff7 func_0053DB5D */
void func_0053DB5D(int arg0, int arg1)
{
    S_0053DB5D_m4 *local_4i;

    local_4i = (S_0053DB5D_m4 *)(func_005BEBC0((int)func_0053DBD1) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)&D_00B5A020);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0053DBD1 ff7 func_0053DBD1 */
void func_0053DBD1(void)
{
    s16 local_48j[2];
    s16 local_44g;
    int local_40i;
    s16 local_3Ci[2];
    s16 local_38c;
    int local_34e[4];
    int local_24b[2];
    int local_1Cf[2];
    S_0053DBD1_m14 *local_14a;
    int unused_10j;
    s16 local_Cj;
    s16 local_8h;
    S_0053DBD1_m4 *local_4i;

    local_4i = (S_0053DBD1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_14a = (S_0053DBD1_m14 *)(func_005BEBC0((int)func_0053E66C) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = D_00B5A020;
            local_14a->f06 = 0;
            local_14a->f08 = D_00B5A024;
            local_14a->f0C = (local_4i->f0C - D_00B5A020) / 10;
            local_14a->f10 = (local_4i->f10 - D_00B5A024) / 10;
            local_14a->f0E = 0;
        }
        if (local_4i->f02 == 10) {
            for (local_Cj = 0; local_Cj < 12; local_Cj++) {
                local_14a = (S_0053DBD1_m14 *)(func_005BED02((int)func_0053E313) * 32 + (int)&D_00BEDA50[0].f00);
                local_14a->f04 = local_4i->f0C;
                local_14a->f06 = 0;
                local_14a->f08 = local_4i->f10;
                local_8h = -rand() % 0x400;
                local_14a->f14 = local_8h;
                local_3Ci[0] = func_00661FBD(local_8h) * 160 >> 12;
                local_3Ci[1] = func_00661FF8(local_8h) * 160 >> 12;
                local_38c = 0;
                local_44g = 0;
                local_48j[0] = local_44g;
                local_48j[1] = local_Cj * 256;
                local_14a->f16 = local_48j[1];
                func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_34e);
                *(int *)((char *)local_1Cf + 2) = 0;
                *(int *)((char *)local_24b + 6) = *(int *)((char *)local_1Cf + 2);
                *(int *)((char *)local_24b + 2) = *(int *)((char *)local_24b + 6);
                func_00663133((S_00663133_8 *)(int)local_34e);
                func_006631C7((S_00660E0B_8 *)(int)local_34e);
                func_00662A63((P_009E5084 *)(int)local_3Ci, (S_00662A63_C *)((int)local_14a + 12), (int *)(int)&local_40i);
            }
        }
        if (local_4i->f02 >= 10 && (local_4i->f02 < 22 && !(local_4i->f02 % 4))) {
            local_8h = local_4i->f02 - 10 >> 2;
            local_14a = (S_0053DBD1_m14 *)(func_005BEBC0((int)func_0053E511) * 32 + (int)&D_00BECDC8[0].f00);
            local_14a->f04 = local_4i->f0C + (func_00661FF8(local_8h * 0x555) * 600 >> 12);
            local_14a->f06 = 0;
            local_14a->f08 = local_4i->f10 + (func_00661FBD(local_8h * 0x555) * 600 >> 12);
        }
        if (local_4i->f02 > 10 && local_4i->f02 <= 13) {
            for (local_Cj = 0; local_Cj < 2; local_Cj++) {
                local_14a = (S_0053DBD1_m14 *)(func_005BEBC0((int)func_0053E1F2) * 32 + (int)&D_00BECDC8[0].f00);
                local_14a->f04 = local_4i->f0C + rand() % 0x640 + (-800);
                local_14a->f06 = -rand() % 500;
                local_14a->f08 = local_4i->f10 + rand() % 0x640 + (-800);
            }
            func_00430CA2(124, local_4i->f1C, 0);
        }
        if (local_4i->f02 > 26 && local_4i->f02 < 34) {
            local_14a = (S_0053DBD1_m14 *)(func_005BED02((int)func_0053E111) * 32 + (int)&D_00BEDA50[0].f00);
            local_14a->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14a->f06 = local_4i->f0E + -rand() % 500 + (-200);
            local_14a->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14a->f16 = rand() % 2 + 2;
            local_14a = (S_0053DBD1_m14 *)(func_005BED02((int)func_0053E111) * 32 + (int)&D_00BEDA50[0].f00);
            local_14a->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14a->f06 = local_4i->f0E + -rand() % 500 + (-200);
            local_14a->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14a->f16 = rand() % 2;
        }
        if (local_4i->f02 == 30) {
            func_005C00C8(local_4i->f1C);
        }
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053E111 ff7 func_0053E111 */
void func_0053E111(void)
{
    S_0053E111_m4 *local_4i;

    local_4i = (S_0053E111_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00899CFC = func_00688945(D_00899D08[local_4i->f16], D_00B5A040);
    D_00899CF8 = func_00688985(D_00899D08[local_4i->f16], D_00B5A040);
    D_00899D04 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00899CF8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == D_00899CF8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053E1F2 ff7 func_0053E1F2 */
void func_0053E1F2(void)
{
    s16 local_8a;
    S_0053E1F2_m4 *local_4i;

    local_4i = (S_0053E1F2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = local_4i->f02 < 8 ? local_4i->f02 : 7;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f02 * 192 + 0x2000, 0);
    D_00899D24 = local_8a;
    D_00899D22 = 96 - local_4i->f02 * 4;
    D_00899D21 = D_00899D22;
    D_00899D20 = D_00899D21;
    D_00899D1C = func_00688945(11, D_00B5A040);
    D_00899D18 = func_00688985(11, D_00B5A040);
    D_00B5A028 = func_005D1F6B((S_005D1F6B_8 *)&D_00899D18, D_00BD27D8 + 112, 12, D_00B5A028);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 24) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053E313 ff7 func_0053E313 */
void func_0053E313(void)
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
    S_0053E313_m4 *local_4i;

    local_4i = (S_0053E313_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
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
    D_00899D42 = 128 - local_4i->f02 * 16;
    D_00899D41 = D_00899D42;
    D_00899D40 = D_00899D41;
    D_00899D3C = func_00688945(10, D_00B5A040);
    D_00899D38 = func_00688985(10, D_00B5A040);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00899D38, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x0053E511 ff7 func_0053E511 */
void func_0053E511(void)
{
    int unused_50d;
    s16 local_4Ck[2];
    s16 local_48f;
    int local_44d[4];
    int local_34c[2];
    int local_2Cd[2];
    S_0053E511_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0053E511_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Ck[0] = 0;
    local_4Ck[1] = local_24o->f02 * 64;
    local_48f = 0;
    func_00662598((P_009E5084 *)(int)local_4Ck, (S_005D2B8F_C *)(int)local_44d);
    D_00B5A038 = local_24o->f02 * 256 + 0x3000;
    D_00B5A030 = D_00B5A038;
    D_00B5A034 = local_24o->f02 * 256 + 0x2000;
    func_00662E50((S_005D2B8F_C *)(int)local_44d, (P_00A97BB4 *)&D_00B5A030);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44d, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00899D82 = 128 - local_24o->f02 * 4;
    D_00899D78 = func_00688905(1, D_00B5A040);
    D_00B5A028 = func_005D1B14((S_005D1B14_8 *)&D_00899D78, D_00BD27D8 + 112, 12, D_00B5A028);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 30) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053E66C ff7 func_0053E66C */
void func_0053E66C(void)
{
    S_0053E66C_mC *local_Cb;
    s16 local_8;
    S_0053E66C_m4 *local_4i;

    local_4i = (S_0053E66C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_Cb = (S_0053E66C_mC *)(func_005BEBC0((int)func_0053EAB4) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f0C = local_4i->f04;
        local_Cb->f10 = local_4i->f08;
        local_Cb->f0E = 0;
        local_Cb->f16 = local_4i->f02 % 4 + 3;
        local_4i->f04 += local_4i->f0C;
        local_4i->f08 += local_4i->f10;
        if (!(local_4i->f02 % 2)) {
            local_Cb = (S_0053E66C_mC *)(func_005BEBC0((int)func_0053E821) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = local_4i->f04;
            local_Cb->f08 = local_4i->f08;
            local_Cb->f06 = 0;
            local_8 = rand() % 0x1000;
            local_Cb->f0C = func_00661FBD(local_8) * 100 >> 12;
            local_Cb->f10 = func_00661FF8(local_8) * 100 >> 12;
            local_Cb->f0E = -rand() % 200 - 100;
            local_Cb->f16 = rand() % 16 + 4;
        }
        local_4i->f02++;
        if (local_4i->f02 == 14) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053E821 ff7 func_0053E821 */
void func_0053E821(void)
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
    S_0053E821_m4 *local_4i;

    local_4i = (S_0053E821_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
    D_00899D34 = local_4i->f16;
    D_00899D33 = local_30g - 8 ? 46 : 44;
    D_00899D32 = local_30g * 16;
    D_00899D31 = D_00899D32;
    D_00899D30 = D_00899D31;
    D_00899D2C = func_00688945(5, D_00B5A040);
    D_00899D28 = func_00688985(5, D_00B5A040);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00899D28, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x0053EAB4 ff7 func_0053EAB4 */
void func_0053EAB4(void)
{
    int local_80j[4];
    int local_70[2];
    int local_68h[2];
    s16 local_60e[2];
    s16 local_5Cf;
    S_0053EAB4_m58 *local_58d;
    int local_54a[8];
    int local_34c[8];
    s16 local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_58d = (S_0053EAB4_m58 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_60e[0] = local_58d->f0C - D_00B5A020;
    local_60e[1] = local_58d->f0E - D_00B5A022;
    local_5Cf = local_58d->f10 - D_00B5A024;
    local_14a = func_006631F6(local_60e[0] * local_60e[0] + local_60e[1] * local_60e[1] + local_5Cf * local_5Cf);
    func_005D2B8F((P_00A76A1C *)(int)local_60e, (S_005D2B8F_C *)(int)local_54a);
    func_0066239E((P_00B3F1F0 *)D_00899D58, (S_00663133_8 *)(int)local_80j);
    func_00661AF5((S_005D2B8F_C *)(int)local_54a, (S_005D2B8F_C *)(int)local_80j, (S_00663133_8 *)(int)local_80j);
    local_10n = (local_14a << 12) / 0x7d0;
    local_8h = 0x2000;
    local_Cj = local_8h;
    func_00662E50((S_005D2B8F_C *)(int)local_80j, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_70 + 2) = D_00B5A020;
    *(int *)((char *)local_70 + 6) = D_00B5A022;
    *(int *)((char *)local_68h + 2) = D_00B5A024;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_80j, (S_00660E0B_8 *)(int)local_34c);
    func_00663133((S_00663133_8 *)(int)local_34c);
    func_006631C7((S_00660E0B_8 *)(int)local_34c);
    D_00899D52 = 128 - local_58d->f02 * 32;
    D_00899D51 = D_00899D52;
    D_00899D50 = D_00899D51;
    D_00899D54 = local_58d->f16;
    D_00899D4C = func_00688945(2, D_00B5A040);
    D_00899D48 = func_00688985(2, D_00B5A040);
    if (D_00899D48) {
        D_00899D48->f20 = func_00688945(2, D_00B5A040);
        *(int *)((char *)D_00899D48 + 36) = (int)func_00688945(3, D_00B5A040);
        *(int *)((char *)D_00899D48 + 40) = (int)func_00688945(4, D_00B5A040);
    }
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00899D48, D_00BD27D8 + 112, 12, D_00BEC990);
    local_60e[0] = local_58d->f0C - D_00B5A020;
    local_60e[1] = 0;
    local_5Cf = local_58d->f10 - D_00B5A024;
    func_005D2B8F((P_00A76A1C *)(int)local_60e, (S_005D2B8F_C *)(int)local_54a);
    func_00662598((P_009E5084 *)D_00899D60, (S_005D2B8F_C *)(int)local_80j);
    func_00661AF5((S_005D2B8F_C *)(int)local_54a, (S_005D2B8F_C *)(int)local_80j, (S_00663133_8 *)(int)local_80j);
    local_8h = 0x1000 - local_58d->f02 * 512;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_80j, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_70 + 2) = local_58d->f0C;
    *(int *)((char *)local_70 + 6) = 0;
    *(int *)((char *)local_68h + 2) = local_58d->f10;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_80j, (S_00660E0B_8 *)(int)local_34c);
    func_00663133((S_00663133_8 *)(int)local_34c);
    func_006631C7((S_00660E0B_8 *)(int)local_34c);
    D_00899D72 = 96 - local_58d->f02 * 24;
    D_00899D68 = func_00688905(0, D_00B5A040);
    D_00B5A028 = func_005D1B14((S_005D1B14_8 *)&D_00899D68, D_00BD27D8 + 112, 12, D_00B5A028);
    if (D_00DB2454) {
    } else {
        local_58d->f02++;
        if (local_58d->f02 == 4) {
            local_58d->f00 = 0xffff;
        }
    }
}
