#include "game.h"

/* @draft 0x006498B0 ff7 func_006498B0 */
int func_006498B0(void)
{
    return 1;
}

/* @draft 0x006498BA ff7 func_006498BA */
int func_006498BA(void)
{
    return 1;
}

/* @draft 0x006498C4 ff7 func_006498C4 */
int func_006498C4(void)
{
    return 0;
}

/* @draft 0x006498CB ff7 func_006498CB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_006498CB(int arg0)
{
    float local_4i;

    local_4i = (float)arg0 / 4096.0f;
    return (int)(sqrt(local_4i) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006498EF ff7 func_006498EF */
void func_006498EF(S_006498EF_8 *arg0, S_006498EF_C *arg1, S_006498EF_10 *arg2)
{
    arg2->f00 = arg0->f04 * arg1->f08 - arg0->f08 * arg1->f04;
    arg2->f04 = arg0->f08 * arg1->f00 - arg0->f00 * arg1->f08;
    arg2->f08 = arg0->f00 * arg1->f04 - arg0->f04 * arg1->f00;
}

/* @draft 0x00649955 ff7 func_00649955 */
void func_00649955(P_00A21A58 *arg0, P_00A21A58 *arg1)
{
    func_00663370(arg0, arg1);
}

/* @draft 0x0064996A ff7 func_0064996A */
void func_0064996A(u16 arg0, int *arg1, s16 *arg2, s16 *arg3, int *arg4)
{
    *arg1 = arg0 >> 7 & 3;
    *arg2 = arg0 * 64 & 0x7c0;
    *arg3 = (arg0 * 16 & 0x100) + (arg0 >> 2 & 0x200);
    *arg4 = arg0 >> 5 & 3;
}

/* @draft 0x006499DA ff7 func_006499DA */
void func_006499DA(u16 arg0, s16 *arg1)
{
    *arg1 = (arg0 >> 6) - 480;
}

/* @draft 0x006499F5 ff7 func_006499F5 */
void func_006499F5(s16 *arg0, u8 arg1, u8 arg2)
{
    *arg0 = arg1 + arg2 * 256;
}

/* @draft 0x00649A16 ff7 func_00649A16 */
void func_00649A16(S_00649A16_8 *arg0, S_00649A16_C *arg1, S_00649A16_10 *arg2)
{
    arg0->f00 = arg1->f00 - arg2->f00;
    arg0->f04 = arg1->f02 - arg2->f02;
    arg0->f08 = arg1->f04 - arg2->f04;
}

/* @draft 0x00649A5A ff7 func_00649A5A */
int func_00649A5A(S_00649A5A_8 *arg0, S_00649A5A_C *arg1, S_00649A5A_10 *arg2, S_00649A5A_14 *arg3)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    local_14i = -arg0->f04 * arg1->f08 + arg1->f04 * arg0->f08;
    local_10d = -arg0->f08 * arg1->f00 + arg0->f00 * arg1->f08;
    local_Cf = -arg0->f00 * arg1->f04 + arg1->f00 * arg0->f04;
    arg0->f00 = arg3->f00;
    arg0->f04 = arg3->f02;
    arg0->f08 = arg3->f04;
    local_4i = local_14i * arg0->f00 + local_10d * arg0->f04 + local_Cf * arg0->f08 - local_14i * arg2->f00 - local_10d * arg2->f04;
    if (local_Cf) {
        return local_4i / local_Cf;
    }
    return local_4i;
}
