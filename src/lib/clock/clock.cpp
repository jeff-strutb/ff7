#include "game.h"

/* @todo 0x0065FE40 ff7 func_0065FE40: rdtsc  */

/* @todo 0x0065FE55 ff7 func_0065FE55: add dword ptr [ecx], eax */

/* @todo 0x0065FE70 ff7 func_0065FE70: sub of an unset register */

/* @draft 0x0065FE93 ff7 func_0065FE93 */
int func_0065FE93(S_0065FE93_8 *arg0, S_0065FE93_C *arg1)
{
    int local_4i;

    if (arg0->f04 == arg1->f04) {
        if (arg0->f00 == arg1->f00) {
            local_4i = 0;
        } else if (arg0->f00 > arg1->f00) {
            local_4i = 1;
        } else {
            local_4i = -1;
        }
    } else if (arg0->f04 > arg1->f04) {
        local_4i = 1;
    } else {
        local_4i = -1;
    }
    return local_4i;
}

/* @draft 0x0065FEFD ff7 func_0065FEFD */
double func_0065FEFD(S_0065FEFD_8 *arg0)
{
    return (float)arg0->f04 * 4294967296.0 + (double)(u32)arg0->f00;
}

/* @draft 0x0065FF27 ff7 func_0065FF27 */
void func_0065FF27(double arg0, int arg1, S_0065FF27_10 *arg2)
{
    arg2->f04 = (int)(arg0 / 4294967296.0);
    arg2->f00 = (int)(arg0 - (float)arg2->f04 * 4294967296.0);
}

/* @draft 0x0065FF59 ff7 func_0065FF59 */
double func_0065FF59(S_0065FEFD_8 *arg0)
{
    int local_24[2];
    u32 local_1Cj;
    u32 local_18e;
    double local_14p;
    int local_Cj[2];
    int local_4i;

    local_1Cj = 1000;
    local_18e = 1;
    if (local_18e > 0) {
        local_1Cj /= local_18e;
    }
    local_4i = timeGetTime();
    while (-1 - local_4i <= local_1Cj * 2) {
        local_4i = timeGetTime();
    }
    local_4i = timeGetTime();
    while (local_4i == timeGetTime()) {
    }
    local_4i = timeGetTime();
    func_0065FE40((int)local_24);
    while (timeGetTime() - local_4i <= local_1Cj) {
    }
    func_0065FE40((int)local_Cj);
    func_0065FE70((int)local_Cj, (int)local_24, (int)arg0);
    local_14p = func_0065FEFD(arg0);
    return local_14p;
}
