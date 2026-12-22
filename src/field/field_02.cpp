#include "game.h"

/* @draft 0x006491B0 ff7 func_006491B0 */
void func_006491B0(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 18; local_4i++) {
        D_00CF2860[local_4i].f00 = 1;
    }
    *(Block1024 *)D_00CF1FB0 = *(Block1024 *)D_008FE130;
    *(Block1920 *)D_00CF1830 = *(Block1920 *)D_008FE530;
    *(Block238 *)D_00CF1740 = *(Block238 *)D_008FECB0;
    *(Block102 *)D_00CF23B0 = *(Block102 *)D_008FEDA0;
}
