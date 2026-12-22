#include "game.h"

/* @draft 0x005B9780 ff7 func_005B9780 */
void func_005B9780(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD24D4) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008F40A8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/FIRE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD24D4, local_18e);
    }
}

/* @draft 0x005B9810 ff7 func_005B9810 */
void func_005B9810(int arg0, int arg1)
{
    func_005B9780();
    func_005BFCAE(arg0, arg1, 0, (int)func_005B984E);
    func_005BFF63(32, func_005C00A2(D_00BEE7A8), 9);
}

/* @draft 0x005B984E ff7 func_005B984E */
void func_005B984E(int arg0)
{
    S_005B984E_m4 *local_4i;

    local_4i = (S_005B984E_m4 *)(func_005BEBC0((int)func_005B989E) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = 0;
    local_4i->f12 = -D_00BD2828[arg0].f12;
}

/* @draft 0x005B989E ff7 func_005B989E */
void func_005B989E(void)
{
    S_005B989E_m1C *local_1Cl;
    int unused_18o[2];
    S_005B989E_m10 *local_10a;
    int unused_Cp[3];

    local_10a = (S_005B989E_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_10a->f02) {
            func_005C00C8(local_10a->f04);
        }
        if (!(local_10a->f02 & 1)) {
            local_1Cl = (S_005B989E_m1C *)(func_005BEBC0((int)func_005B9996) * 32 + (int)&D_00BECDC8[0].f00);
            local_10a->f06 = (local_10a->f06 + (rand() & 0xf) + 1) % D_00BD2828[local_10a->f04].f10;
            func_005D2D70(local_10a->f04, local_10a->f06, (P_00BADF18 *)((int)local_1Cl + 8));
            local_1Cl->f12 = local_10a->f12;
        }
        local_10a->f02++;
        if (local_10a->f02 >= 5) {
            local_10a->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B9996 ff7 func_005B9996 */
void func_005B9996(void)
{
    S_005B9996_m4 *local_4i;

    local_4i = (S_005B9996_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F40D0 = func_00688985(0, D_00BD24D4);
    D_008F40D4 = func_00688945(0, D_00BD24D4);
    if (D_008F40D0) {
        D_008F40D0->f20 = func_00688945(0, D_00BD24D4);
        *(int *)((char *)D_008F40D0 + 36) = (int)func_00688945(1, D_00BD24D4);
    }
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), 0x1000, local_4i->f12);
    D_008F40DC = local_4i->f02;
    D_00BD24D0 = func_005D1F6B((S_005D1F6B_8 *)&D_008F40D0, D_00BD27D8 + 112, 12, D_00BD24D0);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 14) {
            local_4i->f00 = 0xffff;
        }
    }
}
