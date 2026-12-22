#include "game.h"

/* @draft 0x00414E90 ff7 func_00414E90 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00414E90(S_00428FFC_mC *arg0, int arg1, int arg2, int *arg3, int arg4)
{
    S_005F42BB_m4 *local_8a;
    int local_4i;

    local_8a = func_0067DF89((int *)(int)&local_4i, (char *)arg0);
    if (local_8a) {
        if (!arg2) {
            arg2 = local_4i;
            *arg3 = (int)local_8a;
            if (arg4) {
                ((int (*)())arg4)();
            }
        } else {
            *arg3 = (int)func_0065F871(arg2, "C:\\lib\\src\\file\\smcdfile.cpp", 68);
            if (*arg3) {
                memcpy((char *)*arg3, (char *)((int)local_8a + arg1), arg2);
                if (arg4) {
                    ((int (*)())arg4)();
                }
            } else {
                arg2 = 0;
                *arg3 = 0;
            }
            func_0065F610((int)local_8a, "C:\\lib\\src\\file\\smcdfile.cpp", 81);
        }
    } else {
        arg2 = 0;
        *arg3 = 0;
    }
    return arg2;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00414F59 ff7 func_00414F59 */
int func_00414F59(S_00428FFC_mC *arg0, int arg1, int *arg2, int arg3)
{
    S_005F42BB_m4 *local_8a;
    int local_4i;

    local_8a = func_0067DF89((int *)(int)&local_4i, (char *)arg0);
    if (local_8a) {
        *arg2 = (int)func_0065F871(arg1, "C:\\lib\\src\\file\\smcdfile.cpp", 128);
        func_0041CE80((u8 *)local_8a, (u8 *)*arg2);
        if (arg3) {
            ((int (*)())arg3)();
        }
        func_0065F610((int)local_8a, "C:\\lib\\src\\file\\smcdfile.cpp", 136);
    } else {
        *arg2 = 0;
    }
    return local_4i;
}
