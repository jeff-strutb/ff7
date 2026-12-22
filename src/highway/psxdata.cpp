#include "game.h"

/* @draft 0x00651E80 ff7 Object::func_00651E80 */
S_005F42BB_m4 *Object::func_00651E80(int *arg0, S_00428FFC_mC *arg1)
{
    S_005F42BB_m4 *local_18;
    S_00428FFC_mC *local_14g;
    S_00428FFC_mC *local_10e;
    S_00428FFC_mC *local_Cg;
    int local_8g;
    S_005F42BB_m4 *local_4i;

    func_0068E7FC(D_00D76F54, 0);
    if (D_008FF2B8) {
        local_10e = arg1;
        local_Cg = func_006750F2((char *)local_10e, 8);
        if (!local_Cg) {
            return 0;
        }
        local_8g = func_00675A0A(local_Cg, 8);
        local_4i = func_0065E6F0(local_8g);
        if (!local_4i) {
            return 0;
        }
        if (!func_00675A5E(local_Cg, 8, (int)local_4i, local_8g)) {
            local_18 = local_4i;
            func_0065E70A((int)local_18);
            return 0;
        }
        *arg0 = local_8g;
    } else {
        local_14g = arg1;
        local_4i = func_0067DF89(arg0, (char *)local_14g);
    }
    return local_4i;
}

/* @draft 0x00651F53 ff7 Object::func_00651F53 */
int Object::func_00651F53(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    u32 local_8a;
    u32 local_4i;

    if (!((S_00651F53_mC *)this)->f10) {
        local_4i = 0;
        ((S_00651F53_mC *)this)->f00 = this->func_00651E80((int *)((int)this + 4), arg1);
        if (!((S_00651F53_mC *)this)->f00) {
            return 0;
        }
        ((S_00651F53_mC *)this)->f0C = (int *)this->func_00651E80((int *)(int)&local_4i, arg0);
        if (!((S_00651F53_mC *)this)->f0C) {
            func_0065F610((int)((S_00651F53_mC *)this)->f00, "C:\\FF7\\highway\\psxdata.cpp", 83);
            ((S_00651F53_mC *)this)->f00 = 0;
            return 0;
        }
        ((S_00651F53_mC *)this)->f08 = *((S_00651F53_mC *)this)->f0C;
        for (local_8a = 0; local_8a < local_4i >> 2; local_8a++) {
            ((S_00651F53_mC *)this)->f0C[local_8a] -= ((S_00651F53_mC *)this)->f08;
        }
        ((S_00651F53_mC *)this)->f10 = 1;
    }
    return ((S_00651F53_mC *)this)->f10;
}

/* @draft 0x00652039 ff7 Object::func_00652039 */
void Object::func_00652039(void)
{
    int local_8a;
    int local_4i;

    if (D_008FF2B8) {
        local_4i = ((S_00652039_mC *)this)->f0C;
        func_0065E70A(local_4i);
        local_8a = ((S_00652039_mC *)this)->f00;
        func_0065E70A(local_8a);
    } else {
        if (((S_00652039_mC *)this)->f0C) {
            func_0065F610(((S_00652039_mC *)this)->f0C, "C:\\FF7\\highway\\psxdata.cpp", 116);
        }
        if (((S_00652039_mC *)this)->f00) {
            func_0065F610(((S_00652039_mC *)this)->f00, "C:\\FF7\\highway\\psxdata.cpp", 118);
        }
    }
    ((S_00652039_mC *)this)->f0C = 0;
    ((S_00652039_mC *)this)->f00 = 0;
    ((S_00652039_mC *)this)->f10 = 0;
}

/* @draft 0x006520D5 ff7 Object::func_006520D5 */
void Object::func_006520D5(void)
{
    if (((S_006520D5_m4 *)this)->f0C) {
        func_0065F610(((S_006520D5_m4 *)this)->f0C, "C:\\FF7\\highway\\psxdata.cpp", 132);
    }
    if (((S_006520D5_m4 *)this)->f00) {
        func_0065F610(((S_006520D5_m4 *)this)->f00, "C:\\FF7\\highway\\psxdata.cpp", 134);
    }
    ((S_006520D5_m4 *)this)->f0C = 0;
    ((S_006520D5_m4 *)this)->f00 = 0;
}
