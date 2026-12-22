#include "game.h"

/* @draft 0x006ACB60 ff7 func_006ACB60 */
void func_006ACB60(S_006ACB60_8 *arg0, S_00428FFC_mC *arg1)
{
    if (arg0) {
        arg1->f60 = arg0->f20;
        arg1->f5C = arg0->f08;
        arg1->f34 = arg0->f0C;
        arg1->f38 = arg0->f14;
        arg1->f48 = arg0->f04;
    }
}

/* @draft 0x006ACBA7 ff7 func_006ACBA7 */
S_006ACB60_8 *func_006ACBA7(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    return (S_006ACB60_8 *)((int (*)(int, int))local_4i->f5C)((int)arg0, (int)arg1);
}
