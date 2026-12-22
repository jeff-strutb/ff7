#include "game.h"

/* @draft 0x0064E620 ff7 func_0064E620 */
int func_0064E620(S_0063922B_m4 *arg0, S_0064E620_C *arg1, S_0064EA90_C *arg2)
{
    int local_18;
    int local_14g;
    int local_10e;
    S_00428FFC_mC *local_Cg;
    int local_8g;
    S_0064E620_C *local_4i;

    local_4i = arg1;
    local_Cg = arg0->fB4;
    arg1->f04 = 1;
    if (D_00CF0B18 == 461) {
        for (local_8g = 0; local_8g < arg1->f00; local_8g++) {
            arg1[local_8g].f08 = 0;
        }
    }
    func_006846B8((int)local_4i, (int)func_0064AC2C, local_Cg);
    local_10e = arg2->f00;
    if (local_10e > 0) {
        for (local_8g = 0; local_8g < local_10e; local_8g++) {
            local_14g = *(u8 *)((char *)arg2 + local_8g * 2 + 1);
            if (local_14g >= arg1->f00) {
                continue;
            }
            local_18 = *(u8 *)((char *)arg2 + local_8g * 2 + 2);
            arg1[local_14g].f08 = local_18;
        }
    }
    arg1->f04 = 1;
    func_006846B8((int)local_4i, (int)func_0064ABBE, local_Cg);
    return 1;
}
