#include "game.h"

/* @draft 0x004AE7B0 ff7 func_004AE7B0 */
void func_004AE7B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0EA8) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007FC598;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT2/JINRAI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0EA8, local_18e);
    }
}

/* @draft 0x004AE840 ff7 func_004AE840 */
int func_004AE840(int arg0, int arg1)
{
    func_004AE7B0();
    func_004AE85C(arg0, arg1);
    return 0;
}

/* @draft 0x004AE85C ff7 func_004AE85C */
void func_004AE85C(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_004AE878);
}

/* @draft 0x004AE878 ff7 func_004AE878 */
void func_004AE878(int arg0, int arg1)
{
    S_004AE878_m4 *local_4i;

    local_4i = (S_004AE878_m4 *)(func_005BEBC0((int)func_004AE8F9) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
}

/* @draft 0x004AE8F9 ff7 func_004AE8F9 */
void func_004AE8F9(void)
{
    S_004AE8F9_m8 *local_8a;
    S_004AE8F9_m4 *local_4i;

    local_4i = (S_004AE8F9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 22 || local_4i->f02 == 55) {
            local_8a = (S_004AE8F9_m8 *)(func_005BEBC0((int)func_004AE9FC) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f0C;
            local_8a->f06 = local_4i->f0E;
            local_8a->f08 = local_4i->f10;
            func_00430CA2(341, local_4i->f1E, 0);
        }
        if (local_4i->f02 == 30) {
            func_00430CA2(48, local_4i->f1E, 0);
        }
        if (local_4i->f02 == 55) {
            func_005C00C8(local_4i->f1C);
        }
        local_4i->f02++;
        if (local_4i->f02 == 70) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004AE9FC ff7 func_004AE9FC */
void func_004AE9FC(void)
{
    S_004AE9FC_m4 *local_4i;

    local_4i = (S_004AE9FC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC5B0 = func_00688985(0, D_00AE0EA8);
    D_007FC5B4 = func_00688945(0, D_00AE0EA8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_007FC5BC = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FC5B0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_007FC5B0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007FC5B0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
