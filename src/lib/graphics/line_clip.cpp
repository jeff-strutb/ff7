#include "game.h"

/* WHAT IT DOES: Multiplies two integers and divides by a third.
 * HOW: Hand-written assembly in the original: the product has 64 bits, so that it cannot run over.
 * Entry: the two factors and the divisor.
 * Exit: the quotient without its remainder. */
/* @draft 0x006A3200 ff7 func_006A3200 */
int func_006A3200(int value, int factor, int divisor)
{
    return (int)((__int64)value * factor / divisor);
}

/* WHAT IT DOES: clips a line to the viewport and prepares it for drawing.
 * HOW: A line that goes up is turned round first. A line outside is turned away. One that crosses
 *      an edge is moved to it, and func_006A3200 gives the change of the other coordinate from the
 *      slope. Lines without a height or a width need no slope. The test for far coordinates at the
 *      start is switched off.
 * Entry: arg0 and arg1 the first point, arg2 and arg3 the second. arg4 the line record. arg5 the
 *      graphics record; f848, f84C, f858 and f85C are the edges.
 * Exit: f00 of the record is 0 when the line can be drawn, with its ends in f08 to f14, the
 *      differences in f18 and f1C, the height in f20 and the number of rows in f24. It is 1 when
 *      nothing is left. */
/* @implements 0x006A3221 ff7 func_006A3221 */
void func_006A3221(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3, S_006A3221_18 *arg4, S_0040AA70_m8 *arg5)
{
    int local_28k;
    S_00428FFC_mC *local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    arg4->f00 = 1;
    /* Switched off: far coordinates are not turned away. */
    if (0) {
        if ((int)arg0 > 0x10000 || (int)arg0 < -0x10000 || (int)arg2 > 0x10000 || (int)arg2 < -0x10000 || (int)arg1 > 0x10000 || (int)arg1 < -0x10000 || (int)arg3 > 0x10000 || (int)arg3 < -0x10000) {
            return;
        }
    }
    local_14c = (int)arg3 - (int)arg1;
    arg4->f1C = local_14c;
    if (local_14c) {
        if (local_14c < 0) {
            local_24i = arg0;
            arg0 = arg2;
            arg2 = local_24i;
            local_24i = arg1;
            arg1 = arg3;
            arg3 = local_24i;
            local_10a = -local_14c;
        } else {
            local_10a = local_14c;
        }
        arg4->f20 = local_10a;
        if ((int)arg1 <= (int)arg5->f85C && (int)arg3 >= (int)arg5->f84C) {
            local_18e = (int)arg2 - (int)arg0;
            arg4->f18 = local_18e;
            if (local_18e) {
                if (local_18e < 0) {
                    if ((int)arg0 >= (int)arg5->f848 && (int)arg2 <= (int)arg5->f858) {
                        local_20f = (int)arg5->f84C - (int)arg1;
                        if (local_20f > 0 && (arg1 = arg5->f84C, local_Ci = func_006A3200(local_20f, local_18e, local_10a), *(int *)&arg0 += local_Ci, (int)arg0 < (int)arg5->f848)) {
                            return;
                        }
                        local_1Cg = (int)arg3 - (int)arg5->f85C;
                        if (local_1Cg > 0 && (arg3 = arg5->f85C, local_Ci = func_006A3200(local_1Cg, local_18e, local_10a), *(int *)&arg2 -= local_Ci, (int)arg2 > (int)arg5->f858)) {
                            return;
                        }
                        local_4i = (int)arg5->f848 - (int)arg2;
                        if (local_4i > 0 && (arg2 = arg5->f848, local_8h = func_006A3200(local_4i, local_10a, local_18e), *(int *)&arg3 += local_8h, (int)arg3 < (int)arg5->f84C)) {
                            return;
                        }
                        local_28k = (int)arg0 - (int)arg5->f858;
                        if (local_28k > 0 && (arg0 = arg5->f858, local_8h = func_006A3200(local_28k, local_10a, local_18e), *(int *)&arg1 -= local_8h, (int)arg1 > (int)arg5->f85C)) {
                            return;
                        }
                        arg4->f24 = (int)arg3 - (int)arg1 + 1;
                        arg4->f08 = arg0;
                        arg4->f0C = arg1;
                        arg4->f10 = arg2;
                        arg4->f14 = arg3;
                        arg4->f00 = 0;
                    }
                } else if ((int)arg2 >= (int)arg5->f848 && (int)arg0 <= (int)arg5->f858) {
                    local_20f = (int)arg5->f84C - (int)arg1;
                    if (local_20f > 0 && (arg1 = arg5->f84C, local_Ci = func_006A3200(local_20f, local_18e, local_10a), *(int *)&arg0 += local_Ci, (int)arg0 > (int)arg5->f858)) {
                        return;
                    }
                    local_1Cg = (int)arg3 - (int)arg5->f85C;
                    if (local_1Cg > 0 && (arg3 = arg5->f85C, local_Ci = func_006A3200(local_1Cg, local_18e, local_10a), *(int *)&arg2 -= local_Ci, (int)arg2 < (int)arg5->f848)) {
                        return;
                    }
                    local_4i = (int)arg5->f848 - (int)arg0;
                    if (local_4i > 0 && (arg0 = arg5->f848, local_8h = func_006A3200(local_4i, local_10a, local_18e), *(int *)&arg1 += local_8h, (int)arg1 > (int)arg5->f85C)) {
                        return;
                    }
                    local_28k = (int)arg2 - (int)arg5->f858;
                    if (local_28k > 0 && (arg2 = arg5->f858, local_8h = func_006A3200(local_28k, local_10a, local_18e), *(int *)&arg3 -= local_8h, (int)arg3 < (int)arg5->f84C)) {
                        return;
                    }
                    arg4->f24 = (int)arg3 - (int)arg1 + 1;
                    arg4->f08 = arg0;
                    arg4->f0C = arg1;
                    arg4->f10 = arg2;
                    arg4->f14 = arg3;
                    arg4->f00 = 0;
                }
            } else if ((int)arg0 >= (int)arg5->f848 && ((int)arg2 <= (int)arg5->f858 && ((int)arg1 <= (int)arg5->f85C && (int)arg3 >= (int)arg5->f84C))) {
                local_20f = (int)arg5->f84C - (int)arg1;
                if (local_20f > 0) {
                    arg1 = arg5->f84C;
                }
                local_1Cg = (int)arg3 - (int)arg5->f85C;
                if (local_1Cg > 0) {
                    arg3 = arg5->f85C;
                }
                arg4->f24 = (int)arg3 - (int)arg1 + 1;
                arg4->f08 = arg0;
                arg4->f0C = arg1;
                arg4->f10 = arg2;
                arg4->f14 = arg3;
                arg4->f00 = 0;
            }
        }
    } else {
        arg4->f20 = 0;
        if ((int)arg1 <= (int)arg5->f85C && (int)arg1 >= (int)arg5->f84C) {
            local_18e = (int)arg2 - (int)arg0;
            arg4->f18 = local_18e;
            if (local_18e) {
                if (local_18e < 0) {
                    if ((int)arg0 >= (int)arg5->f848 && (int)arg2 <= (int)arg5->f858) {
                        local_4i = (int)arg5->f848 - (int)arg2;
                        if (local_4i > 0) {
                            arg2 = arg5->f848;
                        }
                        local_28k = (int)arg0 - (int)arg5->f858;
                        if (local_28k > 0) {
                            arg0 = arg5->f858;
                        }
                        arg4->f24 = (int)arg3 - (int)arg1 + 1;
                        arg4->f08 = arg0;
                        arg4->f0C = arg1;
                        arg4->f10 = arg2;
                        arg4->f14 = arg3;
                        arg4->f00 = 0;
                    }
                } else if ((int)arg2 >= (int)arg5->f848 && (int)arg0 <= (int)arg5->f858) {
                    local_4i = (int)arg5->f848 - (int)arg0;
                    if (local_4i > 0) {
                        arg0 = arg5->f848;
                    }
                    local_28k = (int)arg2 - (int)arg5->f858;
                    if (local_28k > 0) {
                        arg2 = arg5->f858;
                    }
                    arg4->f24 = 1;
                    arg4->f08 = arg0;
                    arg4->f0C = arg1;
                    arg4->f10 = arg2;
                    arg4->f14 = arg3;
                    arg4->f00 = 0;
                }
            } else if ((int)arg0 >= (int)arg5->f848 && (int)arg2 <= (int)arg5->f858) {
                arg4->f24 = 1;
                arg4->f08 = arg0;
                arg4->f0C = arg1;
                arg4->f10 = arg2;
                arg4->f14 = arg3;
                arg4->f00 = 0;
            }
        }
    }
}

/* @draft 0x006A3946 ff7 func_006A3946 */
void func_006A3946(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3, int arg4, S_0040AA70_m8 *arg5)
{
    int local_28h[2];
    int local_20g;
    int local_1Ch;
    int local_18p;
    int local_14o;
    int unused_10g[4];

    func_006A3221(arg0, arg1, arg2, arg3, (S_006A3221_18 *)(int)local_28h, arg5);
    if (!local_28h[0]) {
        func_006A3BD7(local_20g, local_1Ch, local_18p, local_14o, arg4, arg5);
    }
}
