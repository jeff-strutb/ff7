#include "game.h"

/* @draft 0x0064E410 ff7 func_0064E410 */
int func_0064E410(S_0063922B_m4 *arg0, S_0064DC80_C *arg1, S_0064E410_10 *arg2, int arg3, int arg4, S_0064FC6E_18 *arg5)
{
    int local_1Ck[1];
    int local_18f[1];
    int local_14d;
    int local_10c;
    int local_Ch;
    u8 local_8g[4];
    u8 local_4i[4];

    local_8g[2] = arg2->f0F * 256 & 0xff00 | arg2->f0E & 0xff;
    local_8g[1] = arg2->f11 * 256 & 0xff00 | arg2->f10 & 0xff;
    local_8g[0] = arg2->f13 * 256 & 0xff00 | arg2->f12 & 0xff;
    local_4i[2] = arg2->f09 * 256 & 0xff00 | arg2->f08 & 0xff;
    local_4i[1] = arg2->f0B * 256 & 0xff00 | arg2->f0A & 0xff;
    local_4i[0] = arg2->f0D * 256 & 0xff00 | arg2->f0C & 0xff;
    *(s16 *)local_1Ck = arg2->f01 * 256 & 0xff00 | arg2->f00 & 0xff;
    *(s16 *)((char *)local_1Ck + 2) = arg2->f03 * 256 & 0xff00 | arg2->f02 & 0xff;
    *(s16 *)local_18f = arg2->f05 * 256 & 0xff00 | arg2->f04 & 0xff;
    *(s16 *)((char *)local_18f + 2) = arg2->f07 * 256 & 0xff00 | arg2->f06 & 0xff;
    local_10c = local_1Ck[0];
    local_Ch = local_18f[0];
    if (D_00D767A0[arg3] && arg5) {
        func_0064FC6E(arg0, (S_0064F840_14 *)(int)&local_10c, arg2, arg3, arg5);
        D_00D767A0[arg3] = 0;
    }
    for (local_14d = 0; local_14d < arg1->f00; local_14d++) {
        if (*(int *)((char *)arg1 + local_14d * 12 + 8)) {
            func_0064F5F0(arg0, (S_0064F840_14 *)(int)&local_10c, (int)arg2, arg3, arg4, 1);
        }
    }
    return 1;
}
