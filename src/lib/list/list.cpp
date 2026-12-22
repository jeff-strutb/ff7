#include "game.h"

/* @draft 0x006996C0 ff7 func_006996C0 */
S_00699C6D_mC *func_006996C0(int *arg0)
{
    return (S_00699C6D_mC *)(*arg0 ? calloc(1, 8) : (int)func_0065FA29(1, 8, "C:\\lib\\src\\list\\list.cpp", 19));
}

/* @draft 0x006996FA ff7 func_006996FA */
void func_006996FA(S_00699940_m8 *arg0, S_00699940_C *arg1)
{
    if (arg0) {
        if (arg1->f00) {
            free((int)arg0);
        } else {
            func_0065F610((int)arg0, "C:\\lib\\src\\list\\list.cpp", 35);
        }
    }
}

/* @draft 0x0069972E ff7 func_0069972E */
void func_0069972E(S_00699940_m8 *arg0, S_00699940_C *arg1)
{
    if (arg0) {
        func_0069972E(arg0->f00, arg1);
        if (arg1->f14) {
            ((int (*)(int))arg1->f14)((int)arg0->f04);
        }
        func_006996FA(arg0, arg1);
    }
}

/* @draft 0x00699774 ff7 func_00699774 */
S_00699940_C *func_00699774(int arg0)
{
    S_00699940_C *local_4i;

    local_4i = (S_00699940_C *)calloc(1, 32);
    if (local_4i) {
        local_4i->f00 = 1;
        local_4i->f04 = 1;
        local_4i->f14 = arg0;
    }
    return local_4i;
}

/* @draft 0x006997B0 ff7 func_006997B0 */
S_00428FFC_mC *func_006997B0(S_00428FFC_mC *arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 32, "C:\\lib\\src\\list\\list.cpp", 76);
    if (local_4i) {
        local_4i->f04 = 1e-45f;
        *(int *)((char *)local_4i + 20) = (int)arg0;
    }
    return local_4i;
}

/* @draft 0x006997EA ff7 func_006997EA */
void func_006997EA(S_00699940_C *arg0)
{
    if (arg0) {
        func_0069972E(arg0->f0C, arg0);
        if (arg0->f00) {
            free((int)arg0);
        } else {
            func_0065F610((int)arg0, "C:\\lib\\src\\list\\list.cpp", 98);
        }
    }
}

/* @draft 0x00699831 ff7 func_00699831 */
void func_00699831(S_00698356_m4 *arg0)
{
    func_006997EA((S_00699940_C *)arg0->f00);
    arg0->f00 = 0;
}

/* @draft 0x0069984D ff7 func_0069984D */
int func_0069984D(S_00428FFC_mC *arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = (S_00428FFC_mC *)*(int *)((char *)arg0 + 8);
    }
    return (int)local_4i;
}

/* @draft 0x0069986E ff7 func_0069986E */
void func_0069986E(int arg0, S_00428FFC_mC *arg1)
{
    S_00699C6D_mC *local_4i;

    if (arg1) {
        local_4i = func_006996C0((int *)arg1);
        if (local_4i) {
            if (!*(int *)((char *)arg1 + 12)) {
                *(int *)((char *)arg1 + 16) = (int)local_4i;
            }
            local_4i->f00 = (S_00699C6D_mC *)*(int *)((char *)arg1 + 12);
            local_4i->f04 = arg0;
            *(int *)((char *)arg1 + 12) = (int)local_4i;
            (*(int *)((char *)arg1 + 8))++;
        }
    }
}

/* @draft 0x006998CF ff7 func_006998CF */
void func_006998CF(int arg0, S_00428FFC_mC *arg1)
{
    S_00699C6D_mC *local_8a;
    S_00699C6D_mC *local_4i;

    if (arg1) {
        local_8a = func_006996C0((int *)arg1);
        if (local_8a) {
            local_4i = (S_00699C6D_mC *)*(int *)((char *)arg1 + 16);
            if (local_4i) {
                local_4i->f00 = local_8a;
            } else {
                *(int *)((char *)arg1 + 12) = (int)local_8a;
            }
            *(int *)((char *)arg1 + 16) = (int)local_8a;
            local_8a->f00 = 0;
            local_8a->f04 = arg0;
            (*(int *)((char *)arg1 + 8))++;
        }
    }
}

/* @draft 0x00699940 ff7 func_00699940 */
void func_00699940(S_0065F610_mD8 *arg0, S_00699940_C *arg1)
{
    S_00699940_m8 *local_8a;
    S_00699940_m8 *local_4i;

    if (arg1) {
        local_4i = 0;
        local_8a = arg1->f0C;
        while (local_8a) {
            if ((int)local_8a->f04 == (int)arg0) {
                if ((int)arg1->f10 == (int)local_8a) {
                    arg1->f10 = local_4i;
                }
                if (local_4i) {
                    local_4i->f00 = local_8a->f00;
                } else {
                    arg1->f0C = local_8a->f00;
                }
                if (arg1->f14) {
                    ((int (*)(int))arg1->f14)((int)local_8a->f04);
                }
                func_006996FA(local_8a, arg1);
                arg1->f08--;
                break;
            }
            local_4i = local_8a;
            local_8a = local_8a->f00;
        }
    }
}

/* @draft 0x006999F7 ff7 func_006999F7 */
void func_006999F7(S_00428FFC_mC *arg0, int arg1, S_00428FFC_mC *arg2)
{
    if (arg2 && arg0) {
        *(int *)((char *)arg2 + 24) = (int)arg0;
        func_00699A28((S_00699A28_8 *)*(int *)((char *)arg2 + 12), arg1, arg2);
    }
}

/* @draft 0x00699A28 ff7 func_00699A28 */
void func_00699A28(S_00699A28_8 *arg0, int arg1, S_00428FFC_mC *arg2)
{
    if (arg0 && ((int (*)(int, int))*(int *)((char *)arg2 + 24))(arg0->f04, arg1)) {
        func_00699A28(arg0->f00, arg1, arg2);
    }
}

/* @draft 0x00699A61 ff7 func_00699A61 */
void func_00699A61(int arg0, int arg1, S_00699940_C *arg2)
{
    S_00699940_m8 *local_4i;

    if (arg2 && arg0) {
        arg2->f18 = arg0;
        local_4i = arg2->f0C;
        while (local_4i) {
            if (((int (*)(int, int))arg0)((int)local_4i->f04, arg1)) {
                local_4i = local_4i->f00;
            } else {
                break;
            }
        }
    }
}

/* @draft 0x00699AB0 ff7 func_00699AB0 */
void func_00699AB0(int arg0)
{
    func_0065F610(arg0, "C:\\lib\\src\\list\\list.cpp", 266);
}

/* @draft 0x00699ACB ff7 func_00699ACB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_005F42BB_m4 *func_00699ACB(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    S_00699ACB_mC *local_Cb;
    S_005F42BB_m4 *local_8;
    S_005F42BB_m4 *local_4i;

    local_4i = 0;
    if (arg2 && (func_0069984D(arg2) > 0 && (local_4i = func_0065F871(arg1 * func_0069984D(arg2), "C:\\lib\\src\\list\\list.cpp", 279)) != 0)) {
        local_8 = local_4i;
        local_Cb = (S_00699ACB_mC *)*(int *)((char *)arg2 + 12);
        while (local_Cb) {
            if (arg0) {
                memcpy((char *)local_8, (char *)local_Cb->f04, arg1);
            } else {
                memcpy((char *)local_8, (char *)((int)local_Cb + 4), arg1);
            }
            local_Cb = local_Cb->f00;
            *(int *)&local_8 += arg1;
        }
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00699B93 ff7 func_00699B93 */
S_0065F610_mD8 *func_00699B93(int *arg0, int arg1, int arg2, S_00699940_C *arg3)
{
    S_00699940_m8 *local_Cb;
    int local_8;
    S_0065F610_mD8 *local_4i;

    local_8 = 0;
    local_4i = 0;
    *arg0 = -1;
    if (arg3 && arg1) {
        local_Cb = arg3->f0C;
        while (local_Cb) {
            if (((int (*)(int, int))arg1)(arg2, (int)local_Cb->f04)) {
                *arg0 = local_8;
                local_4i = local_Cb->f04;
                break;
            }
            local_Cb = local_Cb->f00;
            local_8++;
        }
    }
    return local_4i;
}

/* @draft 0x00699C0D ff7 func_00699C0D */
int func_00699C0D(int *arg0, int arg1, S_0065F610_mD8 *arg2, S_00699940_C *arg3)
{
    S_0065F610_mD8 *local_Cb;
    int local_8;
    int local_4i;

    local_8 = 0;
    local_4i = 0;
    *arg0 = -1;
    if (arg3 && arg1) {
        local_Cb = func_00699B93(arg0, arg1, (int)arg2, arg3);
        arg2 = local_Cb;
        if (*arg0 >= 0) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x00699C6D ff7 func_00699C6D */
void func_00699C6D(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_10i;
    S_00699C6D_mC *local_Cd;
    S_00699C6D_mC *local_8e;
    S_00699C6D_mC *local_4i;

    if (arg2 && arg0) {
        local_4i = 0;
        local_8e = (S_00699C6D_mC *)*(int *)((char *)arg2 + 12);
        if (local_8e) {
            local_10i = 0;
            while (local_8e) {
                if (((int (*)(int, int))arg0)(arg1, local_8e->f04) <= 0) {
                    local_Cd = func_006996C0((int *)arg2);
                    if (local_Cd) {
                        local_Cd->f00 = local_8e;
                        local_Cd->f04 = arg1;
                        if (local_4i) {
                            local_4i->f00 = local_Cd;
                        } else {
                            *(int *)((char *)arg2 + 12) = (int)local_Cd;
                        }
                    }
                    local_10i = 1;
                    break;
                }
                local_4i = local_8e;
                local_8e = local_8e->f00;
            }
            if (!local_10i) {
                func_006998CF(arg1, arg2);
            }
        } else {
            func_006998CF(arg1, arg2);
        }
    }
}

/* @draft 0x00699D47 ff7 func_00699D47 */
int func_00699D47(int arg0, int arg1)
{
    return arg0 == arg1;
}
