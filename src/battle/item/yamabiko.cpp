#include "game.h"

/* @draft 0x00465AA0 ff7 func_00465AA0 */
void func_00465AA0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A330B0) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007E3350;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("ITEM/YAMABIKO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A330B0, local_18e);
    }
}

/* @draft 0x00465B30 ff7 func_00465B30 */
void func_00465B30(int arg0, int arg1)
{
    func_00465AA0();
    func_00465B4A(arg0, arg1);
}

/* @draft 0x00465B4A ff7 func_00465B4A */
void func_00465B4A(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_00465B66);
}

/* @draft 0x00465B66 ff7 func_00465B66 */
void func_00465B66(int arg0)
{
    S_00465B66_m4 *local_4i;

    local_4i = (S_00465B66_m4 *)(func_005BEBC0((int)func_00465C23) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f0E = D_00BD2828[arg0].f12 * 0x1800 >> 12;
    local_4i->f0C = local_4i->f0E;
    local_4i->f12 = -D_00BD2828[arg0].f12 << 12 >> 12;
    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 308);
}

/* @draft 0x00465C23 ff7 func_00465C23 */
void func_00465C23(void)
{
    S_00465C23_m10 *local_10i;
    int local_Cd;
    S_00465C23_m8 *local_8e;
    int local_4i;

    local_8e = (S_00465C23_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8e->f02 < 15) {
            for (local_Cd = 0; local_Cd < 7; local_Cd++) {
                local_10i = (S_00465C23_m10 *)(func_005BEBC0((int)func_00465DC1) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_8e + 4);
                local_4i = rand() & 0x7ff;
                local_4i = local_4i < 0x400 ? func_00661FF8(local_4i) - 0x1000 : 0x1000 - func_00661FF8(local_4i);
                local_10i->f0C = local_8e->f0C * local_4i >> 12;
                local_4i = rand() & 0x7ff;
                local_4i = local_4i < 0x400 ? func_00661FF8(local_4i) - 0x1000 : 0x1000 - func_00661FF8(local_4i);
                local_10i->f0E = local_8e->f0E * local_4i >> 12;
                local_10i->f10 = rand() % 0x1000 + 0x2000;
                local_10i->f12 = local_8e->f12;
            }
        } else {
            func_005C00C8(local_8e->f00);
            local_8e->f00 = 0xffff;
        }
        local_8e->f02++;
    }
}

/* @draft 0x00465DC1 ff7 func_00465DC1 */
void func_00465DC1(void)
{
    S_00663133_8 *local_8a;
    S_00465DC1_m4 *local_4i;

    local_4i = (S_00465DC1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3368 = func_00688985(0, D_00A330B0);
    D_007E336C = func_00688945(0, D_00A330B0);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f10, local_4i->f12);
    local_8a->f12 += local_4i->f0C;
    local_8a->f16 += local_4i->f0E;
    func_006631C7((S_00660E0B_8 *)local_8a);
    D_007E3374 = local_4i->f02;
    D_00A330AC = func_005D1F6B((S_005D1F6B_8 *)&D_007E3368, D_00BD27D8 + 112, 12, D_00A330AC);
    if (!D_00DB2454 && D_007E3368) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007E3368->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
