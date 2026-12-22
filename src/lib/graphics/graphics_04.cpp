#include "game.h"

/* @draft 0x006A13B0 ff7 func_006A13B0 */
void func_006A13B0(int arg0, S_006A13B0_C *arg1)
{
    S_006A13B0_m10 *local_10i;
    int *local_Cd;
    S_006A13B0_m8 *local_8e;
    int local_4i;

    if (arg1 && arg0 < arg1->f0C) {
        local_8e = (S_006A13B0_m8 *)(arg0 * arg1->f10 * 4 + arg1->f18);
        if (arg1->f28) {
            local_Cd = (int *)(arg0 * arg1->f10 * 4 + arg1->f28);
            for (local_4i = 0; local_4i < arg1->f10; local_4i++) {
                local_8e->f00 = *local_Cd;
                local_Cd++;
                local_8e++;
            }
        } else if (arg1->f24) {
            local_10i = (S_006A13B0_m10 *)(arg1->f24 + arg0 * arg1->f10 * 16);
            for (local_4i = 0; local_4i < arg1->f10; local_4i++) {
                *(u8 *)((char *)local_8e + 2) = (int)local_10i->f08;
                *(u8 *)((char *)local_8e + 1) = (int)local_10i->f04;
                *(u8 *)local_8e = (int)local_10i->f00;
                *(u8 *)((char *)local_8e + 3) = (int)local_10i->f0C;
                local_10i++;
                local_8e++;
            }
        }
    }
}

/* @draft 0x006A14E0 ff7 func_006A14E0 */
void func_006A14E0(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (arg2 && (arg1 < *(int *)((char *)arg2 + 12) && *(int *)((char *)arg2 + 36))) {
        local_4i = *(int *)((char *)arg2 + 36) + arg1 * *(int *)((char *)arg2 + 16) * 16;
        local_Cb = *(int *)((char *)arg2 + 24) + arg1 * *(int *)((char *)arg2 + 16) * 4;
        for (local_8 = 0; local_8 < *(int *)((char *)arg2 + 16); local_8++) {
            func_0068D6F2(arg0, local_4i, local_Cb);
            local_4i += 16;
            local_Cb += 4;
        }
    }
}

/* @draft 0x006A157B ff7 func_006A157B */
void func_006A157B(int arg0, int arg1, int arg2, int arg3, S_00428FFC_mC *arg4)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (arg4 && (arg3 < *(int *)((char *)arg4 + 12) && *(int *)((char *)arg4 + 36))) {
        local_4i = *(int *)((char *)arg4 + 36) + arg3 * *(int *)((char *)arg4 + 16) * 16;
        local_Cb = *(int *)((char *)arg4 + 24) + arg3 * *(int *)((char *)arg4 + 16) * 4;
        for (local_8 = 0; local_8 < *(int *)((char *)arg4 + 16); local_8++) {
            ((int (*)(int, int, int, int, int))func_0068D79D)(arg0, arg1, arg2, local_4i, local_Cb);
            local_4i += 16;
            local_Cb += 4;
        }
    }
}

/* @draft 0x006A1622 ff7 func_006A1622 */
void func_006A1622(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (arg2 && (arg1 < *(int *)((char *)arg2 + 12) && *(int *)((char *)arg2 + 36))) {
        local_4i = *(int *)((char *)arg2 + 36) + arg1 * *(int *)((char *)arg2 + 16) * 16;
        local_Cb = *(int *)((char *)arg2 + 24) + arg1 * *(int *)((char *)arg2 + 16) * 4;
        for (local_8 = 0; local_8 < *(int *)((char *)arg2 + 16); local_8++) {
            func_0068C0A7(arg0, local_4i, local_Cb);
            local_4i += 16;
            local_Cb += 4;
        }
    }
}
