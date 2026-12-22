#include "game.h"

/* @draft 0x0065E730 ff7 func_0065E730 */
void func_0065E730(void)
{
}

/* @draft 0x0065E735 ff7 func_0065E735 */
int func_0065E735(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    D_00D7EAD0 = arg0;
    D_00D7EAD4 = arg1;
    D_00D7EAD8 = arg2;
    D_00D7EADC = arg3;
    D_00D7EAE0 = arg4;
    D_00D7EAE4 = arg5;
    D_00D7EAE8 = func_0065E6F0(arg2 * arg3 + 1);
    D_00D7EAEC = D_00D7EAE8;
    *(u8 *)D_00D7EAEC = 0;
    return 1;
}

/* @draft 0x0065E7A0 ff7 func_0065E7A0 */
int func_0065E7A0(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = (int)&arg1;
    local_8a = vsprintf((int)D_00D7EAEC, arg0, local_4i);
    if (local_8a > 0) {
        *(int *)&D_00D7EAEC += local_8a;
    }
    local_4i = 0;
    return local_8a;
}

/* @draft 0x0065E7E8 ff7 func_0065E7E8 */
void func_0065E7E8(int arg0)
{
    D_00D7EAEC = D_00D7EAE8;
}

/* @draft 0x0065E7F7 ff7 func_0065E7F7 */
void func_0065E7F7(void)
{
    S_005F42BB_m4 *local_4i;

    local_4i = D_00D7EAE8;
    func_0065E70A((int)local_4i);
}
