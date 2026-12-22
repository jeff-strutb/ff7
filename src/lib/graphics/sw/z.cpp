#include "game.h"

/* @draft 0x006A4880 ff7 func_006A4880 */
void func_006A4880(S_00428FFC_mC *arg0)
{
    if (arg0) {
        if (*(int *)((char *)arg0 + 24)) {
            func_0065F610(*(int *)((char *)arg0 + 28), "C:\\lib\\src\\graphics\\sw\\z.cpp", 18);
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\sw\\z.cpp", 21);
    }
}

/* @draft 0x006A48BD ff7 func_006A48BD */
S_00428FFC_mC *func_006A48BD(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 48, "C:\\lib\\src\\graphics\\sw\\z.cpp", 29);
    if (local_4i) {
        local_4i->f04 = 1e-45f;
        *(int *)((char *)local_4i + 8) = (int)arg3;
        *(int *)((char *)local_4i + 12) = arg2;
        *(int *)((char *)local_4i + 16) = arg0 * arg1 * arg2;
        *(int *)((char *)local_4i + 20) = arg0 * arg2;
        local_4i->f18 = 1e-45f;
        *(int *)((char *)local_4i + 28) = (int)func_0065FA29(arg0 * arg1, arg2, "C:\\lib\\src\\graphics\\sw\\z.cpp", 40);
        if (!*(int *)((char *)local_4i + 28)) {
            func_006A4880(local_4i);
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x006A4969 ff7 func_006A4969 */
S_00428FFC_mC *func_006A4969(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 48, "C:\\lib\\src\\graphics\\sw\\z.cpp", 55);
    if (local_4i) {
        local_4i->f04 = 1e-45f;
        *(int *)((char *)local_4i + 8) = (int)arg3;
        *(int *)((char *)local_4i + 12) = arg2;
        *(int *)((char *)local_4i + 16) = arg0 * arg1 * arg2;
        *(int *)((char *)local_4i + 20) = (int)arg4;
        local_4i->f18 = 0.0f;
        *(int *)((char *)local_4i + 28) = (int)arg5;
        if (!*(int *)((char *)local_4i + 28)) {
            func_006A4880(local_4i);
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x006A49F5 ff7 func_006A49F5 */
void func_006A49F5(S_006A49F5_8 *arg0)
{
    if (arg0 && arg0->f18) {
        func_0069A378(arg0->f08, arg0->f10, arg0->f1C);
    }
}

/* @draft 0x006A4A26 ff7 func_006A4A26 */
void func_006A4A26(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3, S_006A4A26_18 *arg4)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (arg4) {
        if (arg4->f00 <= 0) {
            local_Cb = 1;
            local_8 = arg4->f1C;
            switch (arg4->f0C) {
            case 1:
                local_4i = arg2;
                local_8 += arg0;
                break;
            case 2:
                local_4i = arg2 * 2;
                local_8 += arg0 * 2;
                break;
            case 4:
                local_4i = arg2 * 4;
                local_8 += arg0 * 4;
                break;
            default:
                local_Cb = 0;
            }
            if (local_Cb) {
                local_8 += arg1 * arg4->f14;
                func_0069A4DF(arg4->f08, local_4i, (int)arg3, arg4->f14 - local_4i, local_8);
            }
            arg4->f00 = arg4->f04 - 1;
        } else {
            arg4->f00--;
        }
    }
}
