#include "game.h"

/* @draft 0x00740AC0 ff7 func_00740AC0 */
void __stdcall func_00740AC0(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_4i;

    local_4i = arg1;
}

/* @draft 0x00740AD0 ff7 func_00740AD0 */
void func_00740AD0(int arg0, int arg1, S_00740AD0_10 *arg2)
{
    *(Block18 *)arg2 = *(Block18 *)arg1;
    arg2->f00 = 1;
    arg2->f0E = 16;
    arg2->f0C = arg2->f02 * arg2->f0E / 8;
    arg2->f08 = arg2->f04 * arg2->f0C;
    arg2->f10 = 0;
}

/* @draft 0x00740B52 ff7 func_00740B52 */
int func_00740B52(int arg0, int arg1)
{
    int local_4i;

    if (func_00740231(acmStreamSize(), (char *)arg0, arg1)) {
        return local_4i;
    }
    return 0;
}

/* @draft 0x00740B88 ff7 func_00740B88 */
int func_00740B88(int arg0, int arg1)
{
    int local_4i;

    if (func_00740231(acmStreamSize(), (char *)arg0, arg1)) {
        return local_4i;
    }
    return 0;
}

/* @draft 0x00740BBE ff7 func_00740BBE */
int func_00740BBE(int arg0, int arg1, int arg2, int arg3)
{
    switch (arg3) {
    case 0:
        return func_00740231(acmStreamOpen(), (char *)arg0, 0);
        break;
    case 1:
        return func_00740231(acmStreamOpen(), (char *)arg0, 0);
        break;
    default:
        return 0;
    }
}

/* @draft 0x00740C36 ff7 func_00740C36 */
void func_00740C36(int arg0, int arg1, int arg2)
{
    switch (arg2) {
    case 0:
        func_00740231(acmStreamConvert(), (char *)arg0, arg1);
        break;
    case 1:
        func_00740231(acmStreamConvert(), (char *)arg0, arg1);
    }
}

/* @draft 0x00740C98 ff7 func_00740C98 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00740C98(int arg0, S_00740C98_C *arg1, S_005F42BB_m4 *arg2, int arg3, S_005F42BB_m4 *arg4, int arg5)
{
    memset((char *)arg1, 0, 84);
    arg1->f00 = 84;
    arg1->f0C = arg2;
    arg1->f10 = arg3;
    arg1->f1C = arg4;
    arg1->f20 = arg5;
    func_00740231(acmStreamPrepareHeader(), (char *)arg0, (int)arg1);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00740CFA ff7 func_00740CFA */
void func_00740CFA(int arg0, int arg1)
{
    func_00740231(acmStreamUnprepareHeader(), (char *)arg0, arg1);
}

/* @draft 0x00740D21 ff7 func_00740D21 */
void func_00740D21(int arg0)
{
    func_00740231(acmStreamClose(), (char *)arg0, 0);
}
