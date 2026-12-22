#include "game.h"

/* @draft 0x00525E30 ff7 func_00525E30 */
void func_00525E30(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4F458) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_00894658;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/JIBASIRI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4F458, local_18e);
    }
}

/* @draft 0x00525EC0 ff7 func_00525EC0 */
void func_00525EC0(int arg0, int arg1)
{
    func_00525ED5(arg0, arg1);
}

/* @draft 0x00525ED5 ff7 func_00525ED5 */
void func_00525ED5(int arg0, int arg1)
{
    func_00525E30();
    func_005BFCAE(arg0, arg1, 4, (int)func_00525EF6);
}

/* @draft 0x00525EF6 ff7 func_00525EF6 */
void func_00525EF6(int arg0, int arg1)
{
    S_00525EF6_m4 *local_4i;

    local_4i = (S_00525EF6_m4 *)(func_005BEBC0((int)func_00525F6A) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)&D_00B4F438);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x00525F6A ff7 func_00525F6A */
void func_00525F6A(void)
{
    int unused_48c[13];
    S_00525F6A_m14 *local_14g;
    int unused_10o;
    s16 local_Cg;
    s16 local_8g;
    S_00525F6A_m4 *local_4i;

    local_4i = (S_00525F6A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00B4F45C, 0, 0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 16) {
            D_00B4F45C += 4;
        }
        if (local_4i->f02 > 14) {
            D_00B4F45C -= 4;
        }
        if (!local_4i->f02) {
            local_14g = (S_00525F6A_m14 *)(func_005BEBC0((int)func_005268C7) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = D_00B4F438;
            local_14g->f06 = 0;
            local_14g->f08 = D_00B4F43C;
            local_14g->f0C = (local_4i->f0C - D_00B4F438) / 10;
            local_14g->f10 = (local_4i->f10 - D_00B4F43C) / 10;
            local_14g->f0E = 0;
            func_00736F40(40, 64, 371, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 == 10) {
            for (local_Cg = 0; local_Cg < 8; local_Cg++) {
                local_14g = (S_00525F6A_m14 *)(func_005BEBC0((int)func_00526633) * 32 + (int)&D_00BECDC8[0].f00);
                local_14g->f04 = local_4i->f0C + rand() % 400 + (-200);
                local_14g->f08 = local_4i->f10 + rand() % 400 + (-200);
                local_14g->f06 = 0;
                local_8g = rand() % 0x1000;
                local_14g->f0C = func_00661FBD(local_8g) * 100 >> 12;
                local_14g->f10 = func_00661FF8(local_8g) * 100 >> 12;
                local_14g->f0E = -rand() % 200 - 100;
                local_14g->f16 = rand() % 20;
            }
            local_14g = (S_00525F6A_m14 *)(func_005BEBC0((int)func_005264D4) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f04 = local_4i->f0C;
            local_14g->f06 = 0;
            local_14g->f08 = local_4i->f10;
            func_00736F40(41, 64, 250, 0, 0, 0, 0, 0, 0);
        }
        if (local_4i->f02 > 6 && local_4i->f02 < 14) {
            local_14g = (S_00525F6A_m14 *)(func_005BED02((int)func_005263BC) * 32 + (int)&D_00BEDA50[0].f00);
            local_14g->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
            local_14g->f06 = local_4i->f0E + rand() % 0x4b0 + (-600);
            local_14g->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
            local_14g->f16 = 0;
            local_14g = (S_00525F6A_m14 *)(func_005BED02((int)func_005263BC) * 32 + (int)&D_00BEDA50[0].f00);
            local_14g->f04 = local_4i->f0C + rand() % 0x640 + (-800);
            local_14g->f06 = local_4i->f0E + rand() % 0x640 + (-800);
            local_14g->f08 = local_4i->f10 + rand() % 0x640 + (-800);
            local_14g->f16 = 1;
            D_00BEC852 += 32 - local_4i->f02 % 2 * 64;
        }
        if (local_4i->f02 == 12) {
            func_005C00C8(local_4i->f1C);
        }
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005263BC ff7 func_005263BC */
void func_005263BC(void)
{
    int local_Cb;
    int local_8;
    S_005263BC_m4 *local_4i;

    local_4i = (S_005263BC_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_Cb = 2;
    local_8 = 3;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008946D0 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B4F458);
    if (local_4i->f16 != 1) {
        D_008946D4 = func_00688945(*(int *)((char *)&local_Cb + local_4i->f16 * 4), D_00B4F458);
    } else {
        D_008946D4 = func_00428470(3, D_0099F688);
    }
    D_008946DC = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008946D0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_008946D0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008946D0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005264D4 ff7 func_005264D4 */
void func_005264D4(void)
{
    int unused_50d;
    s16 local_4Ck[2];
    s16 local_48f;
    int local_44d[4];
    int local_34c[2];
    int local_2Cd[2];
    S_005264D4_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_005264D4_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008946E0 = func_00688905(1, D_00B4F458);
    local_4Ck[0] = 0;
    local_4Ck[1] = local_24o->f02 * 64;
    local_48f = 0;
    func_00662598((P_009E5084 *)(int)local_4Ck, (S_005D2B8F_C *)(int)local_44d);
    D_00B4F450 = local_24o->f02 * 256 + 0x3000;
    D_00B4F448 = D_00B4F450;
    D_00B4F44C = local_24o->f02 * 256 + 0x2000;
    func_00662E50((S_005D2B8F_C *)(int)local_44d, (P_00A97BB4 *)&D_00B4F448);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44d, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_008946EA = 128 - local_24o->f02 * 4;
    D_00B4F440 = func_005D1B14((S_005D1B14_8 *)&D_008946E0, D_00BD27D8 + 112, 12, D_00B4F440);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 30) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00526633 ff7 func_00526633 */
void func_00526633(void)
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
    S_00526633_m4 *local_4i;

    local_4i = (S_00526633_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894700 = func_00688985(4, D_00B4F458);
    D_00894704 = func_00688945(4, D_00B4F458);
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
    D_0089470C = local_4i->f16;
    D_0089470B = local_30g - 8 ? 46 : 44;
    D_0089470A = local_30g * 16;
    D_00894709 = D_0089470A;
    D_00894708 = D_00894709;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00894700, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x005268C7 ff7 func_005268C7 */
void func_005268C7(void)
{
    S_005268C7_mC *local_Cb;
    s16 local_8;
    S_005268C7_m4 *local_4i;

    local_4i = (S_005268C7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_Cb = (S_005268C7_mC *)(func_005BEBC0((int)func_00526B90) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f0C = local_4i->f04;
        local_Cb->f10 = local_4i->f08;
        local_Cb->f0E = 0;
        local_Cb->f16 = local_4i->f02;
        local_4i->f04 += local_4i->f0C;
        local_4i->f08 += local_4i->f10;
        local_Cb = (S_005268C7_mC *)(func_005BEBC0((int)func_00526633) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = local_4i->f04;
        local_Cb->f08 = local_4i->f08;
        local_Cb->f06 = 0;
        local_8 = rand() % 0x1000;
        local_Cb->f0C = func_00661FBD(local_8) * 100 >> 12;
        local_Cb->f10 = func_00661FF8(local_8) * 100 >> 12;
        local_Cb->f0E = -rand() % 200 - 100;
        local_Cb->f16 = rand() % 16 + 4;
        local_Cb = (S_005268C7_mC *)(func_005BEBC0((int)func_00526ABD) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = local_4i->f04 + rand() % 600 + (-300);
        local_Cb->f08 = local_4i->f08 + rand() % 600 + (-300);
        local_Cb->f06 = 0;
        local_4i->f02++;
        if (local_4i->f02 == 12) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00526ABD ff7 func_00526ABD */
void func_00526ABD(void)
{
    int unused_8d;
    S_00526ABD_m4 *local_4i;

    local_4i = (S_00526ABD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008946F0 = func_00688985(5, D_00B4F458);
    D_008946F4 = func_00688945(5, D_00B4F458);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_008946FC = local_4i->f02;
    D_00B4F440 = func_005D1F6B((S_005D1F6B_8 *)&D_008946F0, D_00BD27D8 + 112, 12, D_00B4F440);
    if (!D_00DB2454 && D_008946F0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008946F0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00526B90 ff7 func_00526B90 */
void func_00526B90(void)
{
    int local_80j[4];
    int local_70[2];
    int local_68h[2];
    s16 local_60f[2];
    s16 local_5Cf;
    S_00526B90_m58 *local_58d;
    int local_54b[8];
    int local_34p[9];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_58d = (S_00526B90_m58 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00894718 = func_00688905(0, D_00B4F458);
    local_60f[0] = local_58d->f0C - D_00B4F438;
    local_60f[1] = 0;
    local_5Cf = local_58d->f10 - D_00B4F43C;
    func_005D2B8F((P_00A76A1C *)(int)local_60f, (S_005D2B8F_C *)(int)local_54b);
    func_00662598((P_009E5084 *)D_00894710, (S_005D2B8F_C *)(int)local_80j);
    func_00661AF5((S_005D2B8F_C *)(int)local_54b, (S_005D2B8F_C *)(int)local_80j, (S_00663133_8 *)(int)local_80j);
    local_8h = local_58d->f16 * 384 + 0xe00;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_80j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_70 + 2) = local_58d->f0C;
    *(int *)((char *)local_70 + 6) = 0;
    *(int *)((char *)local_68h + 2) = local_58d->f10;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_80j, (S_00660E0B_8 *)(int)local_34p);
    func_00663133((S_00663133_8 *)(int)local_34p);
    func_006631C7((S_00660E0B_8 *)(int)local_34p);
    D_00894722 = 96 - local_58d->f02 * 24;
    D_00B4F440 = func_005D1B14((S_005D1B14_8 *)&D_00894718, D_00BD27D8 + 112, 12, D_00B4F440);
    if (D_00DB2454) {
    } else {
        local_58d->f02++;
        if (local_58d->f02 == 4) {
            local_58d->f00 = 0xffff;
        }
    }
}
