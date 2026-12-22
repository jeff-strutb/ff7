#include "game.h"

/* @draft 0x0069E230 ff7 func_0069E230 */
void func_0069E230(S_0069E324_8 *arg0)
{
    if (arg0) {
        func_0065F610((int)arg0->f08, "C:\\lib\\src\\stack\\stack.cpp", 12);
        func_0065F610((int)arg0, "C:\\lib\\src\\stack\\stack.cpp", 13);
    }
}

/* @draft 0x0069E264 ff7 func_0069E264 */
S_0069E324_8 *func_0069E264(int arg0)
{
    S_0069E324_8 *local_4i;

    local_4i = (S_0069E324_8 *)func_0065FA29(1, 12, "C:\\lib\\src\\stack\\stack.cpp", 21);
    if (local_4i) {
        local_4i->f00 = arg0;
        local_4i->f04 = 0;
        local_4i->f08 = (int *)func_0065FA29(arg0, 4, "C:\\lib\\src\\stack\\stack.cpp", 26);
        if (!local_4i->f08) {
            func_0069E230(local_4i);
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x0069E2D4 ff7 func_0069E2D4 */
void func_0069E2D4(int arg0, S_0069E2D4_C *arg1)
{
    if (arg1 && arg1->f00) {
        if (arg1->f04 < arg1->f00) {
            arg1->f08[arg1->f04] = arg0;
            arg1->f04++;
        } else {
            func_006648F0("ERROR: STACK OVERFLOW \n");
        }
    }
}

/* @draft 0x0069E324 ff7 func_0069E324 */
void func_0069E324(S_0069E324_8 *arg0)
{
    if (arg0 && arg0->f00) {
        if (arg0->f04 < arg0->f00) {
            arg0->f04++;
        } else {
            func_006648F0("ERROR: STACK OVERFLOW \n");
        }
    }
}

/* @draft 0x0069E362 ff7 func_0069E362 */
int func_0069E362(S_0069E324_8 *arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0) {
        if (arg0->f04 > 0) {
            arg0->f04--;
            local_4i = arg0->f08[arg0->f04];
        } else {
            func_006648F0("ERROR: STACK UNDERFLOW \n");
        }
    }
    return local_4i;
}

/* @draft 0x0069E3B3 ff7 func_0069E3B3 */
S_005EF440_m4 *func_0069E3B3(S_0069E324_8 *arg0)
{
    S_005EF440_m4 *local_4i;

    local_4i = 0;
    if (arg0 && arg0->f04 > 0) {
        local_4i = (S_005EF440_m4 *)arg0->f08[arg0->f04 - 1];
    }
    return local_4i;
}
