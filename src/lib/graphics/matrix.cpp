#include "game.h"

/* @draft 0x0066BE40 ff7 func_0066BE40 */
void func_0066BE40(int arg0, S_0066BE40_C *arg1)
{
    if (arg1) {
        arg1->fA8 &= arg0;
    }
}

/* @draft 0x0066BE60 ff7 func_0066BE60 */
void func_0066BE60(int arg0, S_00428FFC_mC *arg1)
{
    if (arg1) {
        arg1->fA8 |= arg0;
    }
}

/* @draft 0x0066BE80 ff7 func_0066BE80 */
void func_0066BE80(int arg0, S_0066BE80_C *arg1)
{
    if (arg1) {
        func_0066BE40(arg0, arg1->f04);
    }
}

/* @draft 0x0066BE9E ff7 func_0066BE9E */
void func_0066BE9E(int arg0, S_00428FFC_mC *arg1)
{
    if (arg1) {
        func_0066BE60(arg0, (S_00428FFC_mC *)*(int *)((char *)arg1 + 4));
    }
}

/* @draft 0x0066BEBC ff7 func_0066BEBC */
void func_0066BEBC(int arg0, S_006747B8_10 *arg1)
{
    func_006747B8(arg0, (int)func_0066BE40, arg1);
}

/* @draft 0x0066BED6 ff7 func_0066BED6 */
void func_0066BED6(int arg0, S_006747B8_10 *arg1)
{
    func_006747B8(arg0, (int)func_0066BE60, arg1);
}

/* @draft 0x0066BEF0 ff7 func_0066BEF0 */
void func_0066BEF0(int arg0, S_0066BEF0_C *arg1)
{
    if (arg1) {
        func_0066BE40(arg0, arg1->f14);
    }
}

/* @draft 0x0066BF0E ff7 func_0066BF0E */
void func_0066BF0E(int arg0, S_00428FFC_mC *arg1)
{
    if (arg1) {
        func_0066BE60(arg0, (S_00428FFC_mC *)*(int *)((char *)arg1 + 20));
    }
}

/* @draft 0x0066BF2C ff7 func_0066BF2C */
void func_0066BF2C(int arg0, S_00428FFC_mC *arg1)
{
    func_006846B8(arg0, (int)func_0066BE40, arg1);
}

/* @draft 0x0066BF46 ff7 func_0066BF46 */
void func_0066BF46(int arg0, S_00428FFC_mC *arg1)
{
    func_006846B8(arg0, (int)func_0066BE60, arg1);
}

/* @draft 0x0066BF60 ff7 func_0066BF60 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0066BF60(S_005EF440_m4 *arg0)
{
    int local_4i;

    local_4i = 0x3f800000;
    *(int *)arg0 = local_4i;
    memset((char *)((int)arg0 + 4), 0, 16);
    *(int *)((char *)arg0 + 20) = local_4i;
    memset((char *)((int)arg0 + 24), 0, 16);
    *(int *)((char *)arg0 + 40) = local_4i;
    memset((char *)((int)arg0 + 44), 0, 16);
    arg0->f3C = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0066BFAC ff7 func_0066BFAC */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0066BFAC(S_005EF440_m4 *arg0)
{
    int local_4i;

    local_4i = 0x3f800000;
    memset((char *)((int)arg0 + 12), 0, 4);
    memset((char *)((int)arg0 + 28), 0, 4);
    memset((char *)((int)arg0 + 44), 0, 16);
    arg0->f3C = local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @todo 0x0066BFDE ff7 func_0066BFDE: fxch st(4) */

/* @todo 0x0066C13D ff7 func_0066C13D: fxch st(4) */

/* @todo 0x0066C3F4 ff7 func_0066C3F4: fxch st(4) */

/* @todo 0x0066C6AB ff7 func_0066C6AB: fxch st(4) */

/* @todo 0x0066C846 ff7 func_0066C846: fxch st(4) */

/* @todo 0x0066C8B0 ff7 func_0066C8B0: fxch st(4) */

/* @todo 0x0066C948 ff7 func_0066C948: fxch st(4) */

/* @todo 0x0066C9BD ff7 func_0066C9BD: fxch st(2) */

/* @todo 0x0066C9EE ff7 func_0066C9EE: fxch st(4) */

/* @todo 0x0066CA58 ff7 func_0066CA58: fxch st(4) */
