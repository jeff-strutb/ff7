#include "game.h"

/* @draft 0x006B53E0 ff7 func_006B53E0 */
int func_006B53E0(int arg0, int arg1, int arg2, int arg3, S_006B53E0_18 *arg4, S_0040AA70_m8 *arg5)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_8g = arg0 + arg2 + (-1);
    local_1Ck = arg1 + arg3 + (-1);
    if (arg0 >= (int)arg5->f848 && local_8g <= (int)arg5->f858) {
        if (arg1 >= (int)arg5->f84C && local_1Ck <= (int)arg5->f85C) {
            local_14d = 0;
        } else {
            local_14d = 4;
            if (arg1 <= (int)arg5->f85C && local_1Ck >= (int)arg5->f84C) {
                local_10c = (int)arg5->f84C - arg1;
                if (local_10c > 0) {
                } else {
                    local_10c = 0;
                }
                local_Ch = local_1Ck - (int)arg5->f85C;
                if (local_Ch > 0) {
                } else {
                    local_Ch = 0;
                }
                local_14d = 2;
                arg4->f04 = 0;
                arg4->f08 = 0;
                arg4->f0C = local_10c;
                arg4->f10 = local_Ch;
            }
        }
    } else if (arg1 >= (int)arg5->f84C && local_1Ck <= (int)arg5->f85C) {
        local_14d = 4;
        if (arg0 <= (int)arg5->f858 && local_8g >= (int)arg5->f848) {
            local_4i = (int)arg5->f848 - arg0;
            if (local_4i > 0) {
            } else {
                local_4i = 0;
            }
            local_18f = local_8g - (int)arg5->f858;
            if (local_18f > 0) {
            } else {
                local_18f = 0;
            }
            local_14d = 1;
            arg4->f04 = local_4i;
            arg4->f08 = local_18f;
            arg4->f0C = 0;
            arg4->f10 = 0;
        }
    } else {
        local_14d = 4;
        if (arg1 <= (int)arg5->f85C && (local_1Ck >= (int)arg5->f84C && (arg0 <= (int)arg5->f858 && local_8g >= (int)arg5->f848))) {
            local_10c = (int)arg5->f84C - arg1;
            if (local_10c > 0) {
            } else {
                local_10c = 0;
            }
            local_Ch = local_1Ck - (int)arg5->f85C;
            if (local_Ch > 0) {
            } else {
                local_Ch = 0;
            }
            local_4i = (int)arg5->f848 - arg0;
            if (local_4i > 0) {
            } else {
                local_4i = 0;
            }
            local_18f = local_8g - (int)arg5->f858;
            if (local_18f > 0) {
            } else {
                local_18f = 0;
            }
            local_14d = 3;
            arg4->f04 = local_4i;
            arg4->f08 = local_18f;
            arg4->f0C = local_10c;
            arg4->f10 = local_Ch;
        }
    }
    arg4->f00 = local_14d;
    return local_14d;
}
