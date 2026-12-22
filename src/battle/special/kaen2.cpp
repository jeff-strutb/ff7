#include "game.h"

/* @draft 0x00535BA0 ff7 func_00535BA0 */
void func_00535BA0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B56678) {
        local_E4o = 13;
        local_4i = (S_00428FFC_mC *)D_00898930;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KAEN2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B56678, local_18e);
    }
}

/* @draft 0x00535C30 ff7 func_00535C30 */
void func_00535C30(int arg0, int arg1)
{
    func_00535C45(arg0, arg1);
}

/* @draft 0x00535C45 ff7 func_00535C45 */
void func_00535C45(int arg0, int arg1)
{
    func_00535BA0();
    func_005BFCAE(arg0, arg1, 4, (int)func_00535C66);
}

/* @draft 0x00535C66 ff7 func_00535C66 */
void func_00535C66(int arg0, int arg1)
{
    S_00535C66_m4 *local_4i;

    local_4i = (S_00535C66_m4 *)(func_005BEBC0((int)func_00535CE7) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
}

/* @draft 0x00535CE7 ff7 func_00535CE7 */
void func_00535CE7(void)
{
    s16 local_48j[2];
    s16 local_44g;
    int unused_40a;
    s16 local_3C[2];
    s16 local_38d;
    int local_34b[8];
    S_00535CE7_m14 *local_14p;
    int unused_10k;
    s16 local_Cj;
    int unused_8k;
    S_00535CE7_m4 *local_4i;

    local_4i = (S_00535CE7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 12 && !(local_4i->f02 % 4)) {
            local_14p = (S_00535CE7_m14 *)(func_005BED02((int)func_005360A9) * 32 + (int)&D_00BEDA50[0].f00);
            local_14p->f04 = local_4i->f04;
            local_14p->f06 = local_4i->f06;
            local_14p->f08 = local_4i->f08;
            local_14p->f16 = 2;
            local_14p = (S_00535CE7_m14 *)(func_005BEBC0((int)func_00536505) * 32 + (int)&D_00BECDC8[0].f00);
            local_14p->f04 = local_4i->f04;
            local_14p->f06 = local_4i->f06;
            local_14p->f08 = local_4i->f08;
            local_14p->f0C = (local_4i->f0C - local_4i->f04) / 8;
            local_14p->f0E = (local_4i->f0E - local_4i->f06) / 8;
            local_14p->f10 = (local_4i->f10 - local_4i->f08) / 8;
            func_00430CA2(355, local_4i->f1E, 0);
        }
        if (local_4i->f02 == 14) {
            for (local_Cj = 0; local_Cj < 8; local_Cj++) {
                local_14p = (S_00535CE7_m14 *)(func_005BEBC0((int)func_00536271) * 32 + (int)&D_00BECDC8[0].f00);
                local_14p->f04 = local_4i->f0C + rand() % 400 + (-200);
                local_14p->f08 = local_4i->f10 + rand() % 400 + (-200);
                local_14p->f06 = 0;
                func_005D2F8C(-250, 100, (P_00BADF18 *)((int)local_14p + 12));
                local_14p->f16 = rand() % 20;
            }
            func_00430CA2(124, local_4i->f1C, 0);
        }
        if (local_4i->f02 > 11 && local_4i->f02 < 19) {
            for (local_Cj = 0; local_Cj < 2; local_Cj++) {
                local_14p = (S_00535CE7_m14 *)(func_005BED02((int)func_005360A9) * 32 + (int)&D_00BEDA50[0].f00);
                local_14p->f04 = local_4i->f0C + rand() % 0x4b0 + (-600);
                local_14p->f06 = local_4i->f0E + rand() % 0x4b0 + (-600);
                local_14p->f08 = local_4i->f10 + rand() % 0x4b0 + (-600);
                local_48j[0] = rand() % 0x4b0 - 600;
                local_48j[1] = 0;
                local_44g = rand() % 0x4b0 - 600;
                local_3C[0] = 0;
                local_3C[1] = 0xff60;
                local_38d = 0;
                func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_34b);
                func_006617FF((S_005D2B8F_C *)(int)local_34b, (P_009E5084 *)(int)local_3C, (P_00BADF18 *)((int)local_14p + 12));
                local_14p->f16 = 1;
            }
        }
        if (local_4i->f02 == 15) {
            func_005C00C8(local_4i->f1C);
        }
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005360A9 ff7 func_005360A9 */
void func_005360A9(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_005360A9_m4 *local_4i;

    local_4i = (S_005360A9_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_10i = 10;
    local_Cd = 11;
    local_8e = 8;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f16 - 2 ? 0x3000 : 0x2000, 0);
    D_00898A38 = func_00688985(*(int *)((char *)&local_10i + local_4i->f16 * 4), D_00B56678);
    D_00898A3C = func_00688945(*(int *)((char *)&local_10i + local_4i->f16 * 4), D_00B56678);
    D_00898A44 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00898A38, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        if (local_4i->f16 == 1) {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
            local_4i->f0C -= local_4i->f0C / 8;
            local_4i->f0E -= local_4i->f0E / 8;
            local_4i->f10 -= local_4i->f10 / 8;
        }
        if (D_00898A38) {
            local_4i->f02++;
            if (local_4i->f02 >= D_00898A38->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00536271 ff7 func_00536271 */
void func_00536271(void)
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
    S_00536271_m4 *local_4i;

    local_4i = (S_00536271_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00898A48 = func_00688985(12, D_00B56678);
    D_00898A4C = func_00688945(12, D_00B56678);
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
    local_1Cd[0] = local_4i->f16 < 4 ? 0x1400 : 0x2000;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_00898A54 = local_4i->f16;
    D_00898A53 = local_30g - 8 ? 46 : 44;
    D_00898A52 = local_30g * 16;
    D_00898A51 = D_00898A52;
    D_00898A50 = D_00898A51;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00898A48, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x00536505 ff7 func_00536505 */
void func_00536505(void)
{
    int local_90h[4];
    int local_80j[2];
    int local_78f[2];
    S_00536505_m70 *local_70h;
    int local_6Ch;
    int local_68f;
    int local_64c;
    int local_60d;
    int local_5Cd;
    int local_58b;
    int local_54o;
    int local_50p;
    int unused_4Cl[2];
    S_00536505_m44 *local_44n;
    int local_40l[8];
    int local_20m[8];

    local_44n = (S_00536505_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00898A80 = func_00688985(9, D_00B56678);
    D_00898A84 = func_00688945(9, D_00B56678);
    local_6Ch = 0;
    local_68f = 1;
    local_64c = 2;
    local_60d = 3;
    local_5Cd = 4;
    local_58b = 5;
    local_54o = 6;
    local_50p = 7;
    func_005D2B8F((P_00A76A1C *)((int)local_44n + 12), (S_005D2B8F_C *)(int)local_40l);
    func_00662598((P_009E5084 *)D_00898A58, (S_005D2B8F_C *)(int)local_90h);
    func_00661AF5((S_005D2B8F_C *)(int)local_40l, (S_005D2B8F_C *)(int)local_90h, (S_00663133_8 *)(int)local_90h);
    func_00662E50((S_005D2B8F_C *)(int)local_90h, (P_00A97BB4 *)D_00898A60);
    *(int *)((char *)local_80j + 2) = local_44n->f04;
    *(int *)((char *)local_80j + 6) = local_44n->f06;
    *(int *)((char *)local_78f + 2) = local_44n->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_90h, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00898A70 = func_00688905(*(int *)((char *)&local_6Ch + (local_44n->f02 % 8) * 4), D_00B56678);
    D_00B56674 = func_005D1B14((S_005D1B14_8 *)&D_00898A70, D_00BD27D8 + 112, 12, D_00B56674);
    func_005D2AB4((P_009E5084 *)((int)local_44n + 4), 0x1000, 0);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00898A80, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_44n->f04 += local_44n->f0C;
        local_44n->f06 += local_44n->f0E;
        local_44n->f08 += local_44n->f10;
        local_44n->f02++;
        if (local_44n->f02 == 8) {
            local_70h = (S_00536505_m70 *)(func_005BED02((int)func_005360A9) * 32 + (int)&D_00BEDA50[0].f00);
            local_70h->f04 = local_44n->f04 + rand() % 800 + (-400);
            local_70h->f06 = local_44n->f06 + rand() % 800 + (-400);
            local_70h->f08 = local_44n->f08 + rand() % 800 + (-400);
            local_70h->f16 = 0;
            local_44n->f00 = 0xffff;
        }
    }
}
