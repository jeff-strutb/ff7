#include "game.h"

/* @draft 0x006AD8B0 ff7 func_006AD8B0 */
S_006AD8B0_m4 *func_006AD8B0(int arg0, S_006AD8B0_m4 *arg1, S_006AD8B0_10 *arg2)
{
    int local_Cb;
    int local_8;
    S_006AD8B0_m4 *local_4i;

    local_8 = 0;
    local_4i = arg1;
    for (local_Cb = 0; local_Cb < arg0; local_Cb++) {
        if (local_4i->f10 & arg2->f398 && local_4i->f18 & arg2->f39C) {
            if (local_4i->f1C) {
                if (arg2->f308 & 4) {
                    local_8 = 1;
                    break;
                }
            } else if (arg2->f308 & 1) {
                local_8 = 1;
                break;
            }
        }
        *(int *)&local_4i += 36;
    }
    if (!local_8) {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x006AD95F ff7 func_006AD95F */
S_006AD8B0_m4 *func_006AD95F(int arg0, S_006AD8B0_10 *arg1)
{
    S_006AD8B0_m4 *local_Cb;
    int local_8;
    S_006AD8B0_m4 *local_4i;

    local_4i = 0;
    local_8 = D_0090AE90[arg0];
    local_Cb = (S_006AD8B0_m4 *)D_0090AEA8[arg0];
    if (local_Cb) {
        local_4i = func_006AD8B0(local_8, local_Cb, arg1);
    }
    return local_4i;
}
