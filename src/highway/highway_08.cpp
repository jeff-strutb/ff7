#include "game.h"

/* @draft 0x00659A20 ff7 Object::func_00659A20 */
S_00659A20_mC *Object::func_00659A20(void)
{
    int local_8a;
    int local_4i;

    if (!D_00D7EAC4) {
        local_8a = 0;
        while (D_008FF708[local_8a]) {
            local_8a++;
        }
        D_00D7EAC4 = local_8a;
    }
    ((S_00659A20_mC *)this)->f00 = (int *)func_0065E6F0(D_00D7EAC4 * 4);
    ((S_00659A20_mC *)this)->f04 = func_0065E6F0(D_00D7EAC4);
    for (local_4i = 0; local_4i < D_00D7EAC4; local_4i++) {
        *(u8 *)((char *)((S_00659A20_mC *)this)->f04 + local_4i) = 0;
        ((S_00659A20_mC *)this)->f00[local_4i] = 0;
    }
    return (S_00659A20_mC *)this;
}

/* @draft 0x00659AC7 ff7 Object::func_00659AC7 */
void Object::func_00659AC7(void)
{
    u8 *local_Cb;
    int *local_8;
    int local_4i;

    for (local_4i = 0; local_4i < D_00D7EAC4; local_4i++) {
        if (((S_00659AC7_m10 *)this)->f04[local_4i] && ((S_00659AC7_m10 *)this)->f00[local_4i]) {
            func_00673D8D((int *)((S_00659AC7_m10 *)this)->f00[local_4i], func_00675C8B());
        }
        ((S_00659AC7_m10 *)this)->f00[local_4i] = 0;
        ((S_00659AC7_m10 *)this)->f04[local_4i] = 0;
    }
    local_8 = ((S_00659AC7_m10 *)this)->f00;
    func_0065E70A((int)local_8);
    local_Cb = ((S_00659AC7_m10 *)this)->f04;
    func_0065E70A((int)local_Cb);
}

/* @todo 0x00659B72 ff7 Object::func_00659B72: add dword ptr [ebp - 0x15c], 2 */

/* @draft 0x00659E34 ff7 Object::func_00659E34 */
int Object::func_00659E34(int arg0)
{
    if (!*(int *)this || arg0 >= D_00D7EAC4) {
        return 0;
    }
    return *(int *)((char *)*(int *)this + arg0 * 4);
}
