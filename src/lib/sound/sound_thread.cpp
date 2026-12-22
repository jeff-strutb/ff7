#include "game.h"

/* @draft 0x0073FB00 ff7 func_0073FB00 */
void func_0073FB00(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        if (*(int *)((char *)D_00DD7BA8 + D_00DD7BF4 * 16 + local_4i * 4)) {
            func_0073BEB3(*(int *)((char *)D_00DD7BA8 + D_00DD7BF4 * 16 + local_4i * 4), 0);
        }
    }
}

/* @draft 0x0073FB5E ff7 func_0073FB5E */
void func_0073FB5E(void)
{
    func_00687AD5((S_00428FFC_mC *)D_00DD7BB0[D_00DD7BF4]);
    D_00DD7BB0[D_00DD7BF4] = 0;
}

/* @draft 0x0073FB89 ff7 func_0073FB89 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073FB89(int *arg0)
{
    int local_14e;
    int local_10m[4];

    for (local_14e = 0; local_14e < 16; local_14e++) {
        if (D_00DD7BB0[local_14e]) {
            if (0) {
                OutputDebugStringA((int)"ERROR: SOUND THREAD ALREADY IN USE \n");
            }
            return;
        }
        D_00DD7BB0[local_14e] = *(int *)((char *)arg0 + local_14e * 16);
    }
    D_00DD7BA8 = arg0;
    func_00687AA0((int)func_0073FB00, (S_00687AA0_C *)(int)local_10m);
    D_00DD7BF4 = 0;
    D_00DD7BB0[0] = (int)func_00687AFC((int)local_10m);
    if (D_00DD7BB0[0]) {
        func_00687BFE((S_00687BFE_8 *)D_00DD7BB0[0]);
        if (0) {
            OutputDebugStringA((int)"SOUND THREAD START \n");
        }
        D_00DD7BF0 = 1;
    } else {
        if (0) {
            OutputDebugStringA((int)"ERROR: COULD NOT START SOUND THREAD \n");
        }
        memset((char *)&D_00DD7BB0[0], 0, 64);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073FC71 ff7 func_0073FC71 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073FC71(void)
{
    int local_14e[4];
    S_00428FFC_mC *local_4i;

    if (D_00DD7BB0[D_00DD7BF4]) {
        local_4i = func_00687B85((S_00428FFC_mC *)D_00DD7BB0[D_00DD7BF4]);
        if ((int)local_4i == 3) {
            if (0) {
                OutputDebugStringA((int)"SOUND THREAD END \n");
            }
            func_0073FB5E();
            D_00DD7BF4++;
            if (D_00DD7BF4 == 16) {
                D_00DD7BF0 = 0;
                D_00DD7BF4 = D_00DD7BF0;
            } else if (*(int *)((char *)D_00DD7BA8 + D_00DD7BF4 * 16)) {
                func_00687AA0((int)func_0073FB00, (S_00687AA0_C *)(int)local_14e);
                D_00DD7BB0[D_00DD7BF4] = (int)func_00687AFC((int)local_14e);
                if (D_00DD7BB0[D_00DD7BF4]) {
                    func_00687BFE((S_00687BFE_8 *)D_00DD7BB0[D_00DD7BF4]);
                    if (0) {
                        OutputDebugStringA((int)"\tSOUND THREAD START \n");
                    }
                    D_00DD7BF0 = 1;
                } else {
                    if (0) {
                        OutputDebugStringA((int)"\tERROR: COULD NOT START SOUND THREAD \n");
                    }
                    memset((char *)&D_00DD7BB0[0], 0, 64);
                    D_00DD7BF0 = 0;
                    D_00DD7BF4 = D_00DD7BF0;
                }
            } else {
                D_00DD7BF0 = 0;
                D_00DD7BF4 = D_00DD7BF0;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073FDCD ff7 func_0073FDCD */
void func_0073FDCD(int arg0)
{
    S_00428FFC_mC *local_4i;

    if (arg0 < D_00DD7BF4) {
    } else if (!D_00DD7BF0) {
    } else {
        while ((local_4i = (S_00428FFC_mC *)D_00DD7BB0[arg0]) != 0) {
            func_0073FC71();
        }
    }
}
