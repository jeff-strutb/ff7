#include "game.h"

/* @draft 0x005EE590 ff7 Object::func_005EE590 */
int Object::func_005EE590(char *arg0, char *arg1)
{
    u32 local_8a;
    u32 local_4i;

    if (!((S_005EE590_mC *)this)->f10) {
        local_4i = 0;
        ((S_005EE590_mC *)this)->f00 = this->func_005EE6B3((S_00428FFC_mC *)arg1, (int *)((int)this + 4));
        ((S_005EE590_mC *)this)->f0C = this->func_005EE6B3((S_00428FFC_mC *)arg0, (int *)(int)&local_4i);
        ((S_005EE590_mC *)this)->f08 = *((S_005EE590_mC *)this)->f0C;
        for (local_8a = 0; local_8a < local_4i >> 2; local_8a++) {
            ((S_005EE590_mC *)this)->f0C[local_8a] -= ((S_005EE590_mC *)this)->f08;
        }
        ((S_005EE590_mC *)this)->f10 = 1;
    }
    return ((S_005EE590_mC *)this)->f10;
}

/* @draft 0x005EE63C ff7 Object::func_005EE63C */
void Object::func_005EE63C(void)
{
    if (((S_005EE63C_m4 *)this)->f0C) {
        func_0065F610(((S_005EE63C_m4 *)this)->f0C, "C:\\FF7\\coaster\\psxdata_c.cpp", 70);
    }
    if (((S_005EE63C_m4 *)this)->f00) {
        func_0065F610(((S_005EE63C_m4 *)this)->f00, "C:\\FF7\\coaster\\psxdata_c.cpp", 72);
    }
    ((S_005EE63C_m4 *)this)->f0C = 0;
    ((S_005EE63C_m4 *)this)->f00 = 0;
    ((S_005EE63C_m4 *)this)->f10 = 0;
}

/* @draft 0x005EE6A0 ff7 Object::func_005EE6A0 */
void Object::func_005EE6A0(void)
{
    this->func_005EE63C();
}

/* @draft 0x005EE6B3 ff7 Object::func_005EE6B3 */
int *Object::func_005EE6B3(S_00428FFC_mC *arg0, int *arg1)
{
    S_005F42BB_m4 *local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    local_8a = 0;
    local_4i = func_006750F2((char *)arg0, 9);
    if (local_4i) {
        *arg1 = func_00675A0A(local_4i, 9);
        if (*arg1) {
            local_8a = func_0065F871(*arg1, "C:\\FF7\\coaster\\psxdata_c.cpp", 100);
            if (local_8a && !func_00675A5E(local_4i, 9, (int)local_8a, *arg1)) {
                free((int)local_8a);
                local_8a = 0;
            }
        }
    }
    return (int *)local_8a;
}
