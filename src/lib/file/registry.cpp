#include "game.h"

/* @draft 0x006A21B0 ff7 func_006A21B0 */
void func_006A21B0(int *arg0)
{
    if (arg0) {
        func_006997EA((S_00699940_C *)*arg0);
        func_0065F610((int)arg0, "C:\\lib\\src\\file\\registry.cpp", 14);
    }
}

/* @draft 0x006A21DC ff7 func_006A21DC */
int *func_006A21DC(S_00428FFC_mC *arg0)
{
    int local_8a;
    int *local_4i;

    local_8a = 1;
    local_4i = (int *)func_0065FA29(1, 4, "C:\\lib\\src\\file\\registry.cpp", 24);
    if (local_4i) {
        *local_4i = (int)func_006997B0(arg0);
        if (*local_4i) {
            local_8a = 0;
        }
    }
    if (local_8a) {
        func_006A21B0(local_4i);
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x006A2245 ff7 func_006A2245 */
S_0065F610_mD8 *func_006A2245(S_00428FFC_mC *arg0, int arg1, int *arg2)
{
    S_0065F610_mD8 *local_Cb;
    S_0065F610_mD8 *local_8;
    int local_4i;

    local_8 = 0;
    if (arg2) {
        local_Cb = func_00699B93((int *)(int)&local_4i, arg1, (int)arg0, (S_00699940_C *)*arg2);
        local_8 = local_Cb;
    }
    return local_8;
}

/* @draft 0x006A2282 ff7 func_006A2282 */
S_0065F610_mD8 *func_006A2282(int arg0, int arg1, int arg2, int *arg3)
{
    S_00699940_m8 *local_8a;
    S_0065F610_mD8 *local_4i;

    local_4i = 0;
    if (arg3) {
        local_8a = (S_00699940_m8 *)*(int *)((char *)*arg3 + 12);
        while (local_8a) {
            if (((int (*)(int, int, int))arg2)(arg0, arg1, (int)local_8a->f04)) {
                local_4i = local_8a->f04;
                break;
            }
            local_8a = local_8a->f00;
        }
    }
    return local_4i;
}

/* @draft 0x006A22DB ff7 func_006A22DB */
void func_006A22DB(S_00428FFC_mC *arg0, int *arg1)
{
    if (arg1) {
        func_006998CF((int)arg0, (S_00428FFC_mC *)*arg1);
    }
}

/* @draft 0x006A22F8 ff7 func_006A22F8 */
void func_006A22F8(S_0065F610_mD8 *arg0, int *arg1)
{
    if (arg1) {
        func_00699940(arg0, (S_00699940_C *)*arg1);
    }
}

/* @draft 0x006A2315 ff7 func_006A2315 */
void func_006A2315(int arg0, int arg1, int *arg2)
{
    if (arg2) {
        func_00699A61(arg0, arg1, (S_00699940_C *)*arg2);
    }
}
