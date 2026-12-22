#include "game.h"

/* @draft 0x005C7F70 ff7 func_005C7F70 */
void func_005C7F70(int *arg0, int *arg1, int arg2)
{
    int local_4i;

    arg2 >>= 2;
    for (local_4i = 0; local_4i < arg2; local_4i++) {
        arg0[local_4i] = arg1[local_4i];
    }
}

/* @draft 0x005C7FB1 ff7 func_005C7FB1 */
int func_005C7FB1(u32 arg0)
{
    int local_4i;

    local_4i = 0;
    for (local_4i = 0; 1; local_4i++) {
        arg0 >>= 1;
        if (!arg0) {
            break;
        }
    }
    return local_4i;
}

/* @draft 0x005C7FF0 ff7 func_005C7FF0 */
int func_005C7FF0(u32 arg0)
{
    int local_4i;

    local_4i = 0;
    while (arg0) {
        if (arg0 & 1) {
            local_4i++;
        }
        arg0 >>= 1;
    }
    return local_4i;
}

/* @draft 0x005C8025 ff7 func_005C8025 */
int func_005C8025(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    local_8a = func_005C7FF0(arg0);
    if (local_8a) {
        local_8a = func_005C8B11() * local_8a >> 8;
        for (local_4i = 1; local_4i; local_4i *= 2) {
            if (arg0 & local_4i && (--local_8a) < 0) {
                break;
            }
        }
    }
    return local_4i;
}

/* @draft 0x005C8096 ff7 func_005C8096 */
int func_005C8096(u32 arg0, int arg1, u32 arg2, int arg3)
{
    u32 local_4i;

    local_4i = arg0;
    if (arg3) {
        arg0 += arg1;
        if (arg0 < local_4i) {
            arg0 = arg2;
        }
        if (arg0 > arg2) {
            arg0 = arg2;
        }
    } else {
        arg0 -= arg1;
        if (arg0 > local_4i) {
            arg0 = 0;
        }
    }
    return arg0;
}
