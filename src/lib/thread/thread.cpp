#include "game.h"

/* @draft 0x00687AA0 ff7 func_00687AA0 */
void func_00687AA0(int arg0, S_00687AA0_C *arg1)
{
    if (arg1) {
        func_0065FBC2(16, (int)arg1);
        arg1->f00 = 0;
        arg1->f04 = 0x10000;
        arg1->f08 = arg0;
    }
}

/* @draft 0x00687AD5 ff7 func_00687AD5 */
void func_00687AD5(S_00428FFC_mC *arg0)
{
    if (arg0 && *(int *)((char *)arg0 + 24)) {
        func_0065F610((int)arg0, "C:\\lib\\src\\thread\\thread.cpp", 35);
    }
}

/* @draft 0x00687AFC ff7 func_00687AFC */
S_00428FFC_mC *func_00687AFC(int arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = func_0065FA29(1, 36, "C:\\lib\\src\\thread\\thread.cpp", 59);
        if (local_4i) {
            local_4i = func_00687B4D(local_4i, arg0);
            local_4i->f18 = 1e-45f;
        }
    }
    return local_4i;
}

/* @draft 0x00687B4D ff7 func_00687B4D */
S_00428FFC_mC *func_00687B4D(S_00428FFC_mC *arg0, int arg1)
{
    if (arg0) {
        func_0065FBC2(36, (int)arg0);
        *(Block16 *)arg0 = *(Block16 *)arg1;
    }
    return arg0;
}

/* @draft 0x00687B85 ff7 func_00687B85 */
S_00428FFC_mC *func_00687B85(S_00428FFC_mC *arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = (S_00428FFC_mC *)*(int *)((char *)arg0 + 20);
    }
    return local_4i;
}

/* @draft 0x00687BA6 ff7 func_00687BA6 */
void func_00687BA6(int arg0, S_00687BFE_8 *arg1)
{
    if (arg1) {
        arg1->f14 = arg0;
    }
}

/* @draft 0x00687BBA ff7 func_00687BBA */
void func_00687BBA(S_00687BFE_8 *arg0)
{
    S_00687BFE_8 *local_4i;

    local_4i = arg0;
    if (local_4i) {
        if (local_4i->f08) {
            func_00687BA6(2, local_4i);
            ((int (*)())local_4i->f08)();
        }
        func_00687BA6(3, local_4i);
    }
    _endthread();
}

/* @draft 0x00687BFE ff7 func_00687BFE */
int func_00687BFE(S_00687BFE_8 *arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    if (arg0) {
        func_00687BA6(1, arg0);
        switch (arg0->f00) {
        case 0:
            local_8a = _beginthread((int)func_00687BBA, arg0->f04, (int)arg0);
            if (local_8a != -1) {
                arg0->f1C = local_8a;
                local_4i = 1;
            } else {
                func_006648F0("THREAD ERROR: THREAD COULD NOT BE CREATED \n");
            }
        }
    }
    return local_4i;
}

/* @draft 0x00687C76 ff7 func_00687C76 */
void func_00687C76(S_00428FFC_mC *arg0, S_00687C76_C *arg1)
{
    int local_D8p[50];
    int local_10d;
    int local_Cf;
    S_00428FFC_mC *local_8f;
    int local_4i;

    if (arg0 && (arg1 && arg1->f00 > 0)) {
        local_Cf = 0;
        local_4i = 0;
        for (local_10d = 0; local_10d < arg1->f04; local_10d++) {
            if (arg1->f0C[local_10d] == (int)arg0) {
                local_4i = local_10d;
                local_Cf = 1;
                break;
            }
        }
        if (local_Cf) {
            if (!func_00687B85(arg0) || (int)func_00687B85(arg0) == 3) {
                arg1->f0C[local_4i] = 0;
                func_00687AD5(arg0);
                local_8f = arg0;
                func_006A118A(local_8f, arg1->f08);
                arg1->f00--;
            } else {
                sprintf((int)local_D8p, (int)"THREAD SYSTEM WARNING: ATTEMPTED TO FREE RUNNING THREAD %s \n", *(int *)((char *)arg0 + 12) ? *(int *)((char *)arg0 + 12) : (int)D_00DA4268);
                func_006648F0((char *)(int)local_D8p);
            }
        } else {
            func_006648F0("THREAD SYSTEM ERROR: ATTEMPTED TO FREE THREAD NOT IN THREAD SYSTEM \n");
        }
    }
}

/* @draft 0x00687DB9 ff7 func_00687DB9 */
void func_00687DB9(S_00687C76_C *arg0)
{
    S_00428FFC_mC *local_Cb;
    int local_8;
    int local_4i;

    if (arg0) {
        if (arg0->f0C) {
            if (arg0->f00 > 0) {
                local_4i = 0;
                while (!local_4i) {
                    for (local_8 = 0; local_8 < arg0->f04; local_8++) {
                        local_Cb = (S_00428FFC_mC *)arg0->f0C[local_8];
                        if (local_Cb) {
                            func_00687C76(local_Cb, arg0);
                        }
                    }
                    if (!arg0->f00) {
                        local_4i = 1;
                    }
                }
            }
            func_0065F610((int)arg0->f0C, "C:\\lib\\src\\thread\\thread.cpp", 306);
        }
        func_006A0D80(arg0->f08);
        func_0065F610((int)arg0, "C:\\lib\\src\\thread\\thread.cpp", 311);
    }
}

/* @draft 0x00687E82 ff7 func_00687E82 */
S_00428FFC_mC *func_00687E82(int arg0)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 16, "C:\\lib\\src\\thread\\thread.cpp", 319);
    if (local_4i) {
        local_8a = 1;
        *(int *)((char *)local_4i + 4) = arg0;
        *(int *)((char *)local_4i + 12) = (int)func_0065FA29(arg0, 4, "C:\\lib\\src\\thread\\thread.cpp", 328);
        if (*(int *)((char *)local_4i + 12)) {
            *(int *)((char *)local_4i + 8) = (int)func_006A0F70(36, arg0 * 36, 0);
            if (*(int *)((char *)local_4i + 8)) {
                local_8a = 0;
            }
        }
        if (local_8a) {
            func_006648F0("THREAD SYSTEM ERROR: THREAD SYSTEM COULD NOT BE CREATED \n");
            func_00687DB9((S_00687C76_C *)local_4i);
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x00687F38 ff7 func_00687F38 */
S_00428FFC_mC *func_00687F38(int arg0, S_00687F38_C *arg1)
{
    S_00428FFC_mC *local_10i;
    int local_Cd;
    S_00428FFC_mC *local_8e;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0 && arg1) {
        if (arg1->f00 < arg1->f04) {
            local_10i = func_006A1035(arg1->f08);
            local_8e = local_10i;
            if (local_8e) {
                local_4i = local_8e;
                local_4i = func_00687B4D(local_4i, arg0);
                if (local_4i) {
                    for (local_Cd = 0; local_Cd < arg1->f04; local_Cd++) {
                        if (!arg1->f0C[local_Cd]) {
                            arg1->f0C[local_Cd] = (int)local_4i;
                            break;
                        }
                    }
                    arg1->f00++;
                }
            }
        } else {
            func_006648F0("THREAD SYSTEM ERROR: OUT OF THREADS \n");
        }
    }
    return local_4i;
}
