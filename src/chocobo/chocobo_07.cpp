#include "game.h"

/* @draft 0x007730F0 ff7 func_007730F0 */
s16 func_007730F0(s16 arg0, s16 arg1)
{
    if (arg0 > 0xfff) {
        return 0x400;
    }
    if (arg0 < -0xfff) {
        return 0xc00;
    }
    arg0 = arg0 + 0x1000;
    arg0 &= 0x1fff;
    if (arg1 > 0) {
        return D_0096E460[arg0] + 0x400 & 0xfff;
    }
    return D_0096E460[0x2000 - arg0] + 0xc00 & 0xfff;
}

/* @draft 0x0077316F ff7 func_0077316F */
int func_0077316F(S_0077316F_8 *arg0, S_0077316F_C *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int unused_4m;

    local_10i = arg1->f00 - arg0->f00;
    local_Cd = arg1->f02 - arg0->f02;
    local_8e = arg1->f04 - arg0->f04;
    func_00663370((P_00A21A58 *)(int)&local_10i, (P_00A21A58 *)(int)&local_10i);
    return ((int (*)(s16, s16))func_007730F0)(local_10i, local_8e);
}
