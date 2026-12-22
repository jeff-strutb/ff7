#include "game.h"

/* @draft 0x007643A0 ff7 func_007643A0 */
P_00E62714_44 *func_007643A0(int arg0)
{
    if (!arg0) {
        D_00E62C50 = (int *)D_0095FC80;
        D_00E62C54 = 9;
        return (P_00E62714_44 *)D_0095FCA8;
    }
    D_00E62C50 = (int *)D_0095FDF8;
    D_00E62C54 = 7;
    return (P_00E62714_44 *)D_0095FE18;
}

/* @draft 0x007643DF ff7 func_007643DF */
void func_007643DF(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < D_00E62C54; local_4i++) {
        func_0073BEB3(D_00E62C50[local_4i], 0);
    }
}

/* @draft 0x0076441C ff7 func_0076441C */
void func_0076441C(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < D_00E62C54; local_4i++) {
        func_0073BF7B(D_00E62C50[local_4i], 15);
    }
}
