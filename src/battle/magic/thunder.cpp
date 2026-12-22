#include "game.h"

/* @draft 0x005B8DA0 ff7 func_005B8DA0 */
void func_005B8DA0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD2470) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008F3E88;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/THUNDER", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD2470, local_18e);
    }
}

/* @draft 0x005B8E30 ff7 func_005B8E30 */
void func_005B8E30(int arg0, int arg1)
{
    func_005B8DA0();
    func_005B8E4A(arg0, arg1);
}

/* @draft 0x005B8E4A ff7 func_005B8E4A */
void func_005B8E4A(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 2, (int)func_005B8E66);
}

/* @draft 0x005B8E66 ff7 func_005B8E66 */
void func_005B8E66(int arg0)
{
    S_005B8E66_m4 *local_4i;

    local_4i = (S_005B8E66_m4 *)(func_005BEBC0((int)func_005B8EED) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f14 = arg0;
    local_4i->f1C = -D_00BD2828[arg0].f12;
    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 11);
}

/* @draft 0x005B8EED ff7 func_005B8EED */
void func_005B8EED(void)
{
    S_005B8EED_m8 *local_8a;
    S_005B8EED_m4 *local_4i;

    local_4i = (S_005B8EED_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        if (!local_4i->f02) {
            local_8a = (S_005B8EED_m8 *)(func_005BEBC0((int)func_005B9205) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
            local_8a->f06 = 0;
            local_8a->f1C = local_4i->f1C;
            func_005C00C8(local_4i->f14);
        }
        if (!local_4i->f02) {
            local_8a = (S_005B8EED_m8 *)(func_005BEBC0((int)func_005B90B1) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
            local_8a->f06 = 0;
            local_8a->f16 = 0x1000;
            local_8a->f18 = 512;
            local_8a->f1C = local_4i->f1C;
        }
        if (local_4i->f02 >= 2) {
            local_8a = (S_005B8EED_m8 *)(func_005BEBC0((int)func_005B92CD) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f04 + rand() % 1000 + (-500);
            local_8a->f06 = local_4i->f06 + rand() % 1000 + (-500);
            local_8a->f08 = local_4i->f08 + rand() % 1000 + (-500);
            local_8a->f1A = rand() & 3;
            local_8a->f1C = local_4i->f1C;
        }
        if (local_4i->f02++ == 15) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B90B1 ff7 func_005B90B1 */
void func_005B90B1(void)
{
    S_005B90B1_m24 *local_24e;
    int local_20m[8];

    local_24e = (S_005B90B1_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3EC8 = func_00688905(2, D_00BD2470);
    if (local_24e->f02 < 8) {
        D_008F3ED2 = 128;
    } else if (local_24e->f02 < 16) {
        D_008F3ED2 = 128 - (local_24e->f02 - 8) * 16;
    } else {
        local_24e->f00 = 0xffff;
        return;
    }
    D_00BD2486 = local_24e->f16;
    D_00BD2478 = D_00BD2486;
    D_00BD2482 = -local_24e->f16;
    D_00BD248A = local_24e->f04;
    D_00BD248E = local_24e->f06;
    D_00BD2492 = local_24e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00BD2478, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00BD2468 = func_005D1B14((S_005D1B14_8 *)&D_008F3EC8, D_00BD27D8 + 112, 12, D_00BD2468);
    if (!D_00DB2454) {
        local_24e->f02++;
        local_24e->f16 += local_24e->f18;
    }
}

/* @draft 0x005B9205 ff7 func_005B9205 */
void func_005B9205(void)
{
    S_005B9205_m4 *local_4i;

    local_4i = (S_005B9205_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3ED8 = func_00688985(0, D_00BD2470);
    D_008F3EDC = func_00688945(0, D_00BD2470);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, local_4i->f1C);
    D_008F3EE4 = local_4i->f02 >> 1;
    D_00BD2468 = func_005D1F6B((S_005D1F6B_8 *)&D_008F3ED8, D_00BD27D8 + 112, 12, D_00BD2468);
    if (!D_00DB2454 && local_4i->f02++ == 8) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005B92CD ff7 func_005B92CD */
void func_005B92CD(void)
{
    S_00663133_8 *local_8a;
    S_005B92CD_m4 *local_4i;

    local_4i = (S_005B92CD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3EE8 = func_00688985(1, D_00BD2470);
    D_008F3EEC = func_00688945(1, D_00BD2470);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, local_4i->f1C);
    if (local_4i->f1A & 1) {
        local_8a->f00 = -local_8a->f00;
    }
    if (local_4i->f1A & 2) {
        local_8a->f08 = -local_8a->f08;
    }
    func_00663133(local_8a);
    func_006631C7((S_00660E0B_8 *)local_8a);
    D_008F3EF4 = local_4i->f02;
    D_00BD2468 = func_005D1F6B((S_005D1F6B_8 *)&D_008F3EE8, D_00BD27D8 + 112, 12, D_00BD2468);
    if (!D_00DB2454 && local_4i->f02++ == 7) {
        local_4i->f00 = 0xffff;
    }
}
