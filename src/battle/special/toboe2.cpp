#include "game.h"

/* @draft 0x00543450 ff7 func_00543450 */
void func_00543450(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5E964) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_0089A408;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/toboe2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5E964, local_18e);
    }
}

/* @draft 0x005434E0 ff7 func_005434E0 */
void func_005434E0(int arg0, int arg1)
{
    func_00543450();
    func_005434FA(arg0, arg1);
}

/* @draft 0x005434FA ff7 func_005434FA */
void func_005434FA(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_00543527);
    func_00430CA2(96, arg1, 64);
}

/* @draft 0x00543527 ff7 func_00543527 */
void func_00543527(int arg0, int arg1)
{
    S_00543527_mC *local_Cd;
    int unused_8l[2];

    local_Cd = (S_00543527_mC *)(func_005BEBC0((int)func_0054359F) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_Cd + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_Cd + 12));
    local_Cd->f18 = arg0;
}

/* @draft 0x0054359F ff7 func_0054359F */
void func_0054359F(void)
{
    int unused_4C[2];
    int local_44g;
    s16 local_40i[2];
    s16 local_3Ci;
    S_0054359F_m38 *local_38c;
    S_004FAA1C_m14 *local_34e;
    s16 local_30b;
    s16 local_2Cf[2];
    s16 local_28a;
    S_0054359F_m24 *local_24n;
    int local_20o[4];
    int local_10l[2];
    int local_8i[2];

    local_24n = (S_0054359F_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_24n->f02 < 10 && !(local_24n->f02 % 1)) {
            local_38c = (S_0054359F_m38 *)(func_005BEBC0((int)func_0054399B) * 32 + (int)&D_00BECDC8[0].f00);
            local_38c->f04 = local_24n->f04;
            local_38c->f06 = local_24n->f06;
            local_38c->f08 = local_24n->f08;
            local_38c->f0C = (local_24n->f0C - local_24n->f04) / 20;
            local_38c->f0E = (local_24n->f0E - local_24n->f06) / 20;
            local_38c->f10 = (local_24n->f10 - local_24n->f08) / 20;
            local_38c->f14 = 0x800;
        }
        if (local_24n->f02 == 20) {
            local_38c = (S_0054359F_m38 *)(func_005BEBC0((int)func_00543B2E) * 32 + (int)&D_00BECDC8[0].f00);
            local_38c->f04 = local_24n->f0C;
            local_38c->f06 = local_24n->f0E;
            local_38c->f08 = local_24n->f10;
        }
        if (local_24n->f02 >= 20 && local_24n->f02 < 28) {
            for (local_30b = 0; local_30b < 2; local_30b++) {
                local_38c = (S_0054359F_m38 *)(func_005BEBC0((int)func_00543878) * 32 + (int)&D_00BECDC8[0].f00);
                local_38c->f04 = local_24n->f0C;
                local_38c->f06 = local_24n->f0E;
                local_38c->f08 = local_24n->f10;
                local_40i[0] = 0;
                local_40i[1] = 0;
                local_3Ci = 160;
                local_2Cf[0] = rand() % 0x1000;
                local_2Cf[1] = rand() % 0x1000;
                local_28a = 0;
                func_00662598((P_009E5084 *)(int)local_2Cf, (S_005D2B8F_C *)(int)local_20o);
                *(int *)((char *)local_8i + 2) = 0;
                *(int *)((char *)local_10l + 6) = *(int *)((char *)local_8i + 2);
                *(int *)((char *)local_10l + 2) = *(int *)((char *)local_10l + 6);
                func_00663133((S_00663133_8 *)(int)local_20o);
                func_006631C7((S_00660E0B_8 *)(int)local_20o);
                func_00662A63((P_009E5084 *)(int)local_40i, (S_00662A63_C *)((int)local_38c + 12), (int *)(int)&local_44g);
                local_38c->f14 = rand() % 4 * 0x400 + 0x1000;
            }
        }
        local_24n->f02++;
        if (local_24n->f02 == 40) {
            local_34e = func_005BFA10(4);
            local_34e->f00 = local_24n->f18;
            local_24n->f00 = 0xffff;
        }
    }
}

/* @draft 0x00543878 ff7 func_00543878 */
void func_00543878(void)
{
    S_00543878_m4 *local_4i;

    local_4i = (S_00543878_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_0089A452 = 128 - local_4i->f02 * 10;
    D_0089A451 = D_0089A452;
    D_0089A450 = D_0089A451;
    D_0089A44C = func_00688945(2, D_00B5E964);
    D_0089A448 = func_00688985(2, D_00B5E964);
    D_00B5E960 = func_005D1F6B((S_005D1F6B_8 *)&D_0089A448, D_00BD27D8 + 112, 12, D_00B5E960);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 12) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054399B ff7 func_0054399B */
void func_0054399B(void)
{
    int local_74j[4];
    int local_64h[2];
    int local_5Ch[2];
    S_0054399B_m54 *local_54c;
    int local_50d[8];
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_54c = (S_0054399B_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2B8F((P_00A76A1C *)((int)local_54c + 12), (S_005D2B8F_C *)(int)local_30c);
    func_00662598((P_009E5084 *)D_0089A468, (S_005D2B8F_C *)(int)local_74j);
    func_00661AF5((S_005D2B8F_C *)(int)local_30c, (S_005D2B8F_C *)(int)local_74j, (S_00663133_8 *)(int)local_74j);
    local_8h = local_54c->f14;
    local_Ci = local_8h;
    local_10a = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_74j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_64h + 2) = local_54c->f04;
    *(int *)((char *)local_64h + 6) = local_54c->f06;
    *(int *)((char *)local_5Ch + 2) = local_54c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74j, (S_00660E0B_8 *)(int)local_50d);
    func_00663133((S_00663133_8 *)(int)local_50d);
    func_006631C7((S_00660E0B_8 *)(int)local_50d);
    func_00662E1F(0, 0, 0);
    D_0089A458 = func_00688905(0, D_00B5E964);
    D_00B5E960 = func_005D1B14((S_005D1B14_8 *)&D_0089A458, D_00BD27D8 + 112, 12, D_00B5E960);
    if (D_00DB2454) {
    } else {
        local_54c->f04 += local_54c->f0C;
        local_54c->f06 += local_54c->f0E;
        local_54c->f08 += local_54c->f10;
        local_54c->f14 += 400;
        local_54c->f02++;
        if (local_54c->f02 == 20) {
            local_54c->f00 = 0xffff;
        }
    }
}

/* @draft 0x00543B2E ff7 func_00543B2E */
void func_00543B2E(void)
{
    int local_4Cm;
    int local_48h[8];
    s16 local_28g;
    s16 local_24e[2];
    s16 local_20b;
    s16 local_1Cc;
    s16 local_18n[8];
    s16 local_8h;
    S_00543B2E_m4 *local_4i;

    local_4i = (S_00543B2E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    for (local_8h = 0; local_8h < 3; local_8h++) {
        *(s16 *)((char *)&local_1Cc + local_8h * 2) = 0;
        local_24e[local_8h + 1] = 0;
        *(s16 *)((char *)&local_28g + local_8h * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_18n + 2), (int *)(int)&local_4Cm);
    local_18n[0] = local_4i->f02 * 600 + 0x800;
    local_20b = local_18n[0];
    local_28g = local_20b;
    func_00662598((P_009E5084 *)D_0089A480, (S_005D2B8F_C *)(int)local_48h);
    func_006619F6((S_00663133_8 *)(int)&local_28g, (S_005D2B8F_C *)(int)local_48h);
    func_00663133((S_00663133_8 *)(int)&local_28g);
    func_006631C7((S_00660E0B_8 *)(int)&local_28g);
    func_00662E1F(0, 0, 0);
    D_0089A47A = local_4i->f02 * 256;
    D_0089A470 = func_00688905(1, D_00B5E964);
    D_00B5E960 = func_005D1B14((S_005D1B14_8 *)&D_0089A470, D_00BD27D8 + 112, 12, D_00B5E960);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}
