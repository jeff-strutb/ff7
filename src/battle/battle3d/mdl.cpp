#include "game.h"

/* The compare against this zero is in the original though nothing uses its result. The compiler
 * drops such a compare unless one side is volatile. */
static volatile const float g_rest_angle = 0.0f;

/* WHAT IT DOES: Builds a model and its parts from the hierarchy data of a battle model file.
 * HOW: Reads the number of parts and allocates the model. With parts, a first pass loads the geometry of
 *      every part and a second pass fills in the parent, a number and the object of each. A count of zero
 *      or less gives a model of one part. The number that belongs to the whole model is compared with zero
 *      and the result is not used.
 * Entry: the loader state, two values that are not read, the file data, the render settings, the renderer
 *      record, the parent. Exit: the model, or 0 when there is no data or no memory. */
/* @implements 0x005E84C0 ff7 func_005E84C0 */
S_00428FFC_mC *func_005E84C0(S_005DFD30_8 *arg0, int arg1, int arg2, int *arg3, S_00695761_mD0 *arg4, S_00673C7E_8 *arg5, S_00428FFC_mC *arg6)
{
    int local_50i;
    int *local_4Cm;
    S_00428FFC_mC *local_48g;
    S_00698728_mCC *local_44h;
    int *local_40i;
    int *local_3Ci;
    int *local_38f;
    S_00428FFC_mC *local_34;
    S_00698728_mCC *local_30e;
    int *local_2Ch;
    int *local_28b;
    int local_24c;
    float local_20p;
    int local_1Cd;
    S_00428FFC_mC *local_18a;
    int *local_14n;
    S_00428FFC_mC *local_10o;
    S_00428FFC_mC *local_Ck;
    int local_8i;
    int local_4i;

    local_10o = 0;
    local_8i = 0;
    if (arg3) {
        local_14n = arg3;
        local_8i = *local_14n;
        local_14n++;
        if (local_8i > 0) {
            local_10o = func_00691548(local_8i);
        } else {
            local_10o = func_00691548(local_8i + 1);
        }
        if (local_10o) {
            local_18a = func_005E43A8(2, (int)arg4);
            if (local_18a) {
                *(int *)((char *)local_18a + 4) = (int)arg6;
                local_18a->f1614 = arg5;
            }
            if (local_8i > 0) {
                local_24c = *(s16 *)local_14n;
                *(int *)&local_14n += 2;
                local_20p = (float)*(s16 *)local_14n;
                *(int *)&local_14n += 2;
                local_4i = *local_14n;
                local_14n++;
                if (local_20p == g_rest_angle) {
                }
                local_18a->f00 = 0.0f;
                local_28b = local_14n;
                for (local_1Cd = 0; local_1Cd < *(int *)((char *)local_10o + 16); local_1Cd++) {
                    *(int *)&local_14n += 2;
                    *(int *)&local_14n += 2;
                    local_4i = *local_14n;
                    local_14n++;
                    if (local_4i) {
                        local_2Ch = (int *)((int)arg3 + local_4i);
                        arg0->f34 = local_1Cd;
                        local_30e = func_005E444F(arg0, local_2Ch, (S_005E444F_10 *)local_18a, arg4);
                    }
                }
                local_14n = local_28b;
                func_005E6F5B(local_18a, (S_00695D52_18 *)arg4);
                local_18a->f00 = 1e-45f;
                local_Ck = (S_00428FFC_mC *)*(int *)((char *)local_10o + 20);
                for (local_1Cd = 0; local_1Cd < *(int *)((char *)local_10o + 16); local_1Cd++) {
                    local_Ck->f00 = 0.0f;
                    local_Ck->f04 = 0.0f;
                    *(int *)((char *)local_Ck + 8) = *(s16 *)local_14n;
                    *(int *)&local_14n += 2;
                    (*(int *)((char *)local_Ck + 8))--;
                    local_Ck->f0C = (float)*(s16 *)local_14n;
                    *(int *)&local_14n += 2;
                    local_4i = *local_14n;
                    local_14n++;
                    local_Ck->f14 = 0.0f;
                    if (local_4i) {
                        local_Ck->f10 = 1e-45f;
                    } else {
                        local_Ck->f10 = 0.0f;
                    }
                    if (*(int *)((char *)local_Ck + 16) > 0) {
                        *(int *)((char *)local_Ck + 24) = (int)func_0065FA29(1, 8, "C:\\FF7\\src\\battle\\battle3d\\mdl.cpp", 167);
                        if (*(int *)((char *)local_Ck + 24)) {
                            local_34 = (S_00428FFC_mC *)*(int *)((char *)local_Ck + 24);
                            local_38f = (int *)((int)arg3 + local_4i);
                            if (!arg0->f30) {
                                arg0->f34 = local_1Cd;
                            }
                            *(int *)((char *)local_34 + 4) = (int)func_005E7515(arg0, local_38f, arg4, arg5, local_18a, arg6);
                        }
                    }
                    *(int *)&local_Ck += 28;
                }
            } else {
                local_Ck = (S_00428FFC_mC *)*(int *)((char *)local_10o + 20);
                if (local_Ck) {
                    local_18a->f00 = 0.0f;
                    local_3Ci = local_14n;
                    *(int *)&local_14n += 2;
                    *(int *)&local_14n += 2;
                    local_4i = *local_14n;
                    local_14n++;
                    if (local_4i) {
                        local_40i = (int *)((int)arg3 + local_4i);
                        if (!arg0->f30) {
                            arg0->f34 = 0;
                        }
                        local_44h = func_005E444F(arg0, local_40i, (S_005E444F_10 *)local_18a, arg4);
                    }
                    local_14n = local_3Ci;
                    func_005E6F5B(local_18a, (S_00695D52_18 *)arg4);
                    local_18a->f00 = 1e-45f;
                    local_Ck->f00 = 0.0f;
                    local_Ck->f04 = 0.0f;
                    *(int *)((char *)local_Ck + 8) = -1;
                    *(int *)&local_14n += 2;
                    local_Ck->f0C = (float)*(s16 *)local_14n;
                    local_Ck->f0C = 0.0f;
                    *(int *)&local_14n += 2;
                    local_4i = *local_14n;
                    local_14n++;
                    local_Ck->f10 = 1e-45f;
                    *(int *)((char *)local_Ck + 24) = (int)func_0065FA29(1, 8, "C:\\FF7\\src\\battle\\battle3d\\mdl.cpp", 259);
                    if (*(int *)((char *)local_Ck + 24)) {
                        local_48g = (S_00428FFC_mC *)*(int *)((char *)local_Ck + 24);
                        local_4Cm = (int *)((int)arg3 + local_4i);
                        *(int *)((char *)local_48g + 4) = (int)func_005E7515(arg0, local_4Cm, arg4, arg5, local_18a, arg6);
                    }
                }
            }
            func_005E4378(local_18a);
            local_50i = 0;
            func_00692002(local_50i, (int)local_10o, (int)arg5, (int)func_00675C8B());
        }
    }
    return local_10o;
}

/* @draft 0x005E891B ff7 func_005E891B */
void func_005E891B(void)
{
    S_00428FFC_mC *local_D8b;
    S_00673C7E_8 *local_D4p;
    S_005F42BB_m4 *local_D0n;
    S_00428FFC_mC *local_CC;
    int local_C8l[17];
    int local_84a;
    S_005F42BB_m4 *local_80p;
    S_00695761_mD0 *local_7Cp;
    int local_78j[29];
    S_005DFD30_8 *local_4i;

    local_D4p = (S_00673C7E_8 *)(int)local_78j;
    func_00673C7E(local_D4p);
    local_4i = (S_005DFD30_8 *)(int)local_C8l;
    func_005DFD30(local_4i);
    local_7Cp = 0;
    local_CC = (S_00428FFC_mC *)"ARTHUR.MDL";
    local_80p = func_0067DF89((int *)(int)&local_84a, (char *)local_CC);
    if (local_80p) {
        local_D0n = local_80p;
        local_D8b = func_005E84C0(local_4i, 0, 0, (int *)local_D0n, local_7Cp, local_D4p, local_CC);
        func_0065F610((int)local_80p, "C:\\FF7\\src\\battle\\battle3d\\mdl.cpp", 335);
    }
}
