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

/* WHAT IT DOES: Loads every model named in D_008FF708.
 * HOW: The number of a name decides setting f38 (9 or 2) and the drawing mode (1 or 6). A name that stood
 *      earlier in the list shares the model already loaded. The folder is changed for the time of the loading.
 * Entry: this = the list of models, with room for D_00D7EAC4 of them
 * Exit: f00 holds the models, f04 a 1 for each model that this entry loaded itself */
/* @implements 0x00659B72 ff7 Object::func_00659B72 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::func_00659B72(void)
{
    int local_150n;
    u8 local_14Co[200];
    int local_84e;
    S_00673C7E_8 local_80a;
    S_00428FFC_mC *local_Cg;
    int local_8f;
    int local_4h;

    local_4h = 6;
    local_84e = 0;
    func_00673C7E(&local_80a);
    local_80a.f08 = D_00D76FD8;
    local_80a.f00 |= 0x20;
    local_80a.f00 |= 0x8000000;
    local_80a.f00 |= 0x2000000;
    local_Cg = func_00407720();
    func_0068E7FC((s8 *)local_Cg, local_14Co);
    for (local_8f = 0; local_8f < D_00D7EAC4; local_8f++) {
        if (local_8f == 163 || local_8f == 165 || local_8f == 167 || local_8f == 174) {
            local_80a.f38 = 9.0f;
        } else {
            local_80a.f38 = 2.0f;
        }
        if (local_8f == 153 || local_8f == 154 || local_8f == 155 || local_8f == 148 || local_8f == 149 || local_8f == 150 || local_8f == 151 || local_8f == 170 || local_8f == 171 || local_8f == 172) {
            func_00673D79(1, &local_80a);
        } else {
            func_00673D79(local_4h, &local_80a);
        }
        for (local_150n = 0; local_150n < local_8f; local_150n++) {
            if (!strcmp((char *)D_008FF708[local_8f], (char *)D_008FF708[local_150n])) {
                (*(int **)this)[local_8f] = (*(int **)this)[local_150n];
                goto next;
            }
        }
        if (D_008FF2B8) {
            local_80a.f44 = 1;
            local_80a.f48 = 8;
            local_80a.f4C = 0;
        }
        (*(int **)this)[local_8f] = (int)func_0067412A(&local_80a, (S_00428FFC_mC *)D_008FF708[local_8f], func_00675C8B());
        if ((*(int **)this)[local_8f]) {
            (*(u8 **)((int)this + 4))[local_8f] = 1;
        }
    next:;
    }
    func_0068E7FC((s8 *)local_14Co, 0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00659E34 ff7 Object::func_00659E34 */
int Object::func_00659E34(int arg0)
{
    if (!*(int *)this || arg0 >= D_00D7EAC4) {
        return 0;
    }
    return *(int *)((char *)*(int *)this + arg0 * 4);
}
