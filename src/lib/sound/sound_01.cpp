#include "game.h"

/* @draft 0x0073FE10 ff7 func_0073FE10 */
int func_0073FE10(int arg0)
{
    int local_14i;
    u16 local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    if (func_00740FA0()) {
        D_00DD7BFC = 0xffff;
        if (arg0 == -1) {
            D_00DD7BFC = func_0074117A((int *)(int)&local_8f, (int *)(int)&local_14i);
        } else {
            local_Cf = func_00741A20();
            if (local_Cf) {
                for (local_10d = 0; local_10d < local_Cf; local_10d++) {
                    if (arg0 == func_00741906(local_10d)) {
                        D_00DD7BFC = local_10d;
                    }
                }
            }
        }
        if (D_00DD7BFC != 0xffff && (D_00DD7BF8 = !func_0074113D(D_00DD7BFC)) != 0) {
            func_00741435(D_00DD7BFC);
            func_007410C9(D_00DD7BFC);
            func_0074156F(D_00DD7BFC);
            func_007418AE(D_00DD7BFC, (int *)(int)&local_8f, (int *)(int)&local_4i);
            return local_8f;
        }
        func_00741169(D_00DD7BFC);
    }
    return 0;
}

/* @draft 0x0073FF2C ff7 func_0073FF2C */
void func_0073FF2C(void)
{
    if (D_00DD7BF8) {
        func_0074156F(D_00DD7BFC);
        func_00741117(D_00DD7BFC);
        func_007415F8(D_00DD7BFC);
        func_00741153(D_00DD7BFC);
        func_00741169(D_00DD7BFC);
    }
}

/* @draft 0x0073FF88 ff7 func_0073FF88 */
int func_0073FF88(int arg0)
{
    int local_4i;

    if (D_00DD7BF8 && arg0) {
        func_0074156F(D_00DD7BFC);
        local_4i = func_00741674(D_00DD7BFC, 1, arg0);
        if (!local_4i) {
            return 1;
        }
        OutputDebugStringA(func_00741B2C(local_4i));
    }
    return 0;
}

/* WHAT IT DOES: Loads a sound font into a bank of the chosen device.
 * HOW: Calls the loader for the device. An error is written to the debug output as text.
 * Entry: name of the file, the bank for each of the two records.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0073FFEB ff7 func_0073FFEB */
int func_0073FFEB(int arg0, s16 arg1, s16 arg2)
{
    int local_4i;

    if (D_00DD7BF8 && arg0) {
        local_4i = func_007416B6(D_00DD7BFC, 0x8000, arg1, 0x8000, arg2, arg0);
        if (!local_4i) {
            return 1;
        }
        OutputDebugStringA(func_00741B2C(local_4i));
    }
    return 0;
}

/* @draft 0x0074004E ff7 func_0074004E */
int func_0074004E(void)
{
    int local_4i;

    if (D_00DD7BF8) {
        local_4i = func_00741A3F(D_00DD7BFC);
        if (!local_4i) {
            return 1;
        }
        OutputDebugStringA(func_00741B2C(local_4i));
    }
    return 0;
}
