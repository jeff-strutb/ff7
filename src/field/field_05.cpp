#include "game.h"

/* @draft 0x0064DB90 ff7 func_0064DB90 */
int func_0064DB90(S_0063922B_m4 *arg0, S_0064DB90_C *arg1)
{
    s16 local_14i;
    s16 local_10d;
    s16 local_Cf;
    int local_8f;
    s16 local_4i;

    local_Cf = arg1->f01 * 256 & 0xff00 | arg1->f00 & 0xff;
    local_10d = arg1->f03 * 256 & 0xff00 | arg1->f02 & 0xff;
    local_14i = arg1->f05 * 256 & 0xff00 | arg1->f04 & 0xff;
    local_4i = arg1->f07 * 256 & 0xff00 | arg1->f06 & 0xff;
    local_8f = (s16)(arg1->f09 * 256 & 0xff00 | arg1->f08 & 0xff);
    func_0064B589(arg0, local_Cf, local_10d, local_14i, local_4i, local_8f);
    return 1;
}
