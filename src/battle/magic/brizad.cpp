#include "game.h"

/* @draft 0x005B64B0 ff7 func_005B64B0 */
void func_005B64B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD243C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008F3958;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f08 = func_005DFEA7("MAGIC/BRIZAD", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD243C, local_18e);
    }
}

/* @draft 0x005B6537 ff7 func_005B6537 */
void func_005B6537(int arg0, int arg1)
{
    func_005B64B0();
    func_005BFCAE(arg0, arg1, 4, (int)func_005B6575);
    func_005BFF63(32, func_005C00A2(D_00BEE7A8), 24);
}

/* @draft 0x005B6575 ff7 func_005B6575 */
void func_005B6575(s16 arg0)
{
    S_005B6575_m4 *local_4i;

    local_4i = (S_005B6575_m4 *)(func_005BEBC0((int)func_005B65A3) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
}

/* @draft 0x005B65A3 ff7 func_005B65A3 */
void func_005B65A3(void)
{
    S_005B65A3_m10 *local_10i;
    int unused_Ch;
    S_005B65A3_m8 *local_8e;
    int unused_4m;

    local_8e = (S_005B65A3_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        if (!local_8e->f02) {
            local_10i = (S_005B65A3_m10 *)(func_005BEBC0((int)func_005B668D) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_8e->f04, D_00BD2828[local_8e->f04].f2B, (P_00BADF18 *)((int)local_10i + 16));
            local_10i->f0C = 0;
            local_10i->f0A = 0;
            local_10i->f08 = 0;
            local_10i->f18 = func_005BFF24(local_8e->f04);
            func_005C00C8(local_8e->f04);
        }
        if (!local_8e->f02) {
            local_8e->f00 = 0xffff;
        }
        local_8e->f02++;
    }
}

/* @draft 0x005B668D ff7 func_005B668D */
void func_005B668D(void)
{
    int local_48j[4];
    int local_38g[2];
    int local_30i[2];
    int local_28g;
    int unused_24p;
    int local_20e;
    int unused_1Cp[2];
    S_005B668D_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_14p = (S_005B668D_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28g = local_14p->f02 * 877 * local_14p->f18 >> 12;
    local_8h = local_28g <= 0x7fff ? local_28g : 0x7fff;
    local_Cj = local_8h;
    local_10a = local_Cj;
    if (local_14p->f02 < 0) {
        local_20e = 0;
    } else {
        local_20e = local_14p->f02 * 292;
    }
    func_00662598((P_009E5084 *)((int)local_14p + 8), (S_005D2B8F_C *)(int)local_48j);
    func_00662E50((S_005D2B8F_C *)(int)local_48j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_38g + 2) = local_14p->f10;
    *(int *)((char *)local_38g + 6) = local_14p->f12;
    *(int *)((char *)local_30i + 2) = local_14p->f14;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48j, (S_00660E0B_8 *)(int)local_48j);
    func_00663133((S_00663133_8 *)(int)local_48j);
    func_006631C7((S_00660E0B_8 *)(int)local_48j);
    func_00662E1F(0, 0, 0);
    D_008F397A = local_20e;
    D_008F3970 = func_00688905(0, D_00BD243C);
    D_00BD2438 = func_005D1B14((S_005D1B14_8 *)&D_008F3970, D_00BD27D8 + 112, 12, D_00BD2438);
    if (!D_00DB2454) {
        local_14p->f02++;
        if (local_14p->f02 >= 15) {
            local_14p->f00 = 0xffff;
        }
    }
}
