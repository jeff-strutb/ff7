#include "game.h"

/* @draft 0x00419DC0 ff7 func_00419DC0 */
void func_00419DC0(P_009997D8 *arg0)
{
    D_009997D8 = arg0;
}

/* @draft 0x00419DCD ff7 func_00419DCD */
s16 func_00419DCD(void)
{
    s16 local_4i;

    local_4i = 0xffff;
    if (D_009997D8->f00 | D_009997D8->f01 * 256) {
        local_4i = D_009997D8->f04 | D_009997D8->f05 * 256;
    }
    return local_4i;
}

/* @draft 0x00419E1A ff7 func_00419E1A */
u16 func_00419E1A(void)
{
    s16 local_4i;

    local_4i = 0;
    if (D_009997D8->f00 | D_009997D8->f01 * 256) {
        local_4i = D_009997D8->f02 | D_009997D8->f03 * 256;
    }
    return local_4i;
}

/* @draft 0x00419E67 ff7 func_00419E67 */
int func_00419E67(u8 *arg0)
{
    u16 local_Cb;
    int local_8;
    u16 local_4i;

    local_8 = -1;
    local_4i = D_009997D8->f00 | D_009997D8->f01 * 256;
    if (local_4i) {
        local_8 = func_0041D270((u8 *)((int)D_009997D8 + 6), arg0);
        local_Cb = D_009997D8->f02 | D_009997D8->f03 * 256;
        if (local_8 == local_Cb) {
            D_009997D8 = (P_009997D8 *)((int)D_009997D8 + local_4i + 6);
        }
    }
    return local_8;
}

/* @draft 0x00419F01 ff7 func_00419F01 */
int func_00419F01(S_00419F01_8 *arg0, u8 *arg1, int arg2)
{
    int local_8a;
    u16 local_4i;

    local_8a = -1;
    while (local_4i = arg0->f00 | arg0->f01 * 256, local_4i) {
        if ((arg0->f04 | arg0->f05 * 256) == arg2) {
            local_8a = func_0041D270((u8 *)((int)arg0 + 6), arg1);
            break;
        }
        arg0 = (S_00419F01_8 *)((int)arg0 + local_4i + 6);
    }
    return local_8a;
}

/* @draft 0x00419F81 ff7 func_00419F81 */
void func_00419F81(S_00419F81_8 *arg0, u8 *arg1)
{
    int local_14i;
    u32 local_10d;
    int local_Cf;
    int local_8f;
    int *local_4i;

    local_10d = arg0->f00;
    local_8f = arg0->f04;
    local_Cf = func_0041D270((u8 *)((int)arg0 + 8), arg1);
    local_8f = (u32)local_8f >> 2;
    local_4i = (int *)((int)arg1 + (local_10d >> 2) * 4);
    for (local_14i = 0; local_14i < local_8f; local_14i++) {
        local_4i[local_14i] = 0;
    }
}
