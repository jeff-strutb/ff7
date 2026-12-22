#include "game.h"

/* @draft 0x0065B7B0 ff7 Object::func_0065B7B0 */
int Object::func_0065B7B0(int arg0, int arg1, int arg2, S_0040AA70_m8 *arg3)
{
    int local_4i;

    local_4i = 0;
    if (!D_008FF2B8) {
        *(int *)this = (int)func_00691BF5(local_4i, arg0);
    } else {
        *(int *)this = func_006915E1(arg2 + 64, local_4i, arg0);
    }
    if (*(int *)this) {
        func_00692002(arg1, *(int *)this, arg2, (int)arg3);
        func_0069250D(1, (S_00428FFC_mC *)*(int *)this);
        return 1;
    }
    return 0;
}

/* @draft 0x0065B83F ff7 Object::func_0065B83F */
int Object::func_0065B83F(int arg0, S_0040AA70_m8 *arg1, S_006908CE_m8 *arg2)
{
    ((S_0065B83F_m4 *)this)->f14 = func_0069412E(arg0, 0, ((S_0065B83F_m4 *)this)->f00, arg1);
    if (((S_0065B83F_m4 *)this)->f14) {
        func_0069456D(0, arg2, ((S_0065B83F_m4 *)this)->f14);
        ((S_0065B83F_m4 *)this)->f14->f28 = 0;
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Loads one animation by its name.
 * HOW: Func_00690C4C gets the name with ".anm" and the name with ".A"; when it answers 0 nothing is loaded.
 *      D_008FF2B8 decides which of the two loaders reads the second name.
 * Entry: arg0 = the model file; arg1 = the name
 * Exit: returns the animation, or 0 */
/* @implements 0x0065B89E ff7 Object::func_0065B89E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_006908CE_m8 *Object::func_0065B89E(int arg0, int arg1)
{
    S_006908CE_m8 *local_204n;
    int local_200[64];
    int local_100a[64];

    strcpy((char *)(int)local_200, (char *)arg1);
    strcat((char *)(int)local_200, ".anm");
    strcpy((char *)(int)local_100a, (char *)arg1);
    strcat((char *)(int)local_100a, ".A");
    if (!func_00690C4C((S_00428FFC_mC *)(int)local_200, (S_00428FFC_mC *)(int)local_100a)) {
        return 0;
    }
    if (!D_008FF2B8) {
        local_204n = func_00690A46((S_00428FFC_mC *)(int)local_100a);
    } else {
        local_204n = func_006908CE((S_0067D642_8 *)(arg0 + 64), (S_00428FFC_mC *)(int)local_100a);
    }
    return local_204n;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads a list of animations.
 * HOW: Counts the names up to the first zero, takes memory for as many, and loads them one after the other.
 *      A name that starts with a star is left out.
 * Entry: this = the list to fill; arg0 = the folder, or 0; arg1 = the names; arg2 = the model file
 * Exit: returns 1, or 0 when memory or a file is missing */
/* @implements 0x0065B9AA ff7 Object::func_0065B9AA */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int Object::func_0065B9AA(int arg0, int *arg1, int arg2)
{
    int local_10Cp;
    int local_108i;
    S_006908CE_m8 *local_104e;
    int local_100a[64];

    local_108i = 0;
    local_104e = 0;
    while (arg1[local_108i]) {
        local_108i++;
    }
    ((S_0065B9AA_m110 *)this)->f0C = local_108i;
    ((S_0065B9AA_m110 *)this)->f10 = (int *)func_0065E6F0(((S_0065B9AA_m110 *)this)->f0C * 4);
    if (!((S_0065B9AA_m110 *)this)->f10) {
        return 0;
    }
    local_108i = 0;
    for (local_10Cp = 0; local_10Cp < ((S_0065B9AA_m110 *)this)->f0C; local_10Cp++) {
        if (*(s8 *)arg1[local_10Cp] == 42) {
            continue;
        }
        if (arg0 && strlen((char *)arg0) > 0) {
            strcpy((char *)(int)local_100a, (char *)arg0);
            strcat((char *)(int)local_100a, "\\");
            strcat((char *)(int)local_100a, (char *)arg1[local_10Cp]);
        } else {
            strcpy((char *)(int)local_100a, (char *)arg1[local_10Cp]);
        }
        local_104e = this->func_0065B89E(arg2, (int)local_100a);
        if (local_104e) {
            ((S_0065B9AA_m110 *)this)->f10[local_108i] = (int)local_104e;
            local_108i++;
        } else {
            return 0;
        }
    }
    ((S_0065B9AA_m110 *)this)->f0C = local_108i;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065BBBB ff7 Object::func_0065BBBB */
int Object::func_0065BBBB(S_0065BBBB_8 *arg0, S_00673C7E_8 *arg1, S_0040AA70_m8 *arg2)
{
    if (!this->func_0065B7B0(arg0->f04, arg0->f08, (int)arg1, arg2)) {
        return 0;
    }
    if (!this->func_0065B9AA(arg0->f0C, (int *)((int)arg0 + 16), (int)arg1)) {
        return 0;
    }
    if (!this->func_0065B83F(arg0->f38, arg2, (S_006908CE_m8 *)*((S_0065BBBB_m4 *)this)->f10)) {
        return 0;
    }
    return 1;
}

/* @draft 0x0065BC39 ff7 Object::func_0065BC39 */
void Object::func_0065BC39(void)
{
    int *local_8a;
    int local_4i;

    func_006913EE(((S_0065BC39_mC *)this)->f00);
    ((S_0065BC39_mC *)this)->f00 = 0;
    for (local_4i = 0; local_4i < ((S_0065BC39_mC *)this)->f0C; local_4i++) {
        func_0069058E((S_00428FFC_mC *)((S_0065BC39_mC *)this)->f10[local_4i]);
        ((S_0065BC39_mC *)this)->f10[local_4i] = 0;
    }
    ((S_0065BC39_mC *)this)->f14->f34 = 0;
    ((S_0065BC39_mC *)this)->f14->fB4 = 0;
    func_006940D7(((S_0065BC39_mC *)this)->f14);
    ((S_0065BC39_mC *)this)->f14 = 0;
    local_8a = ((S_0065BC39_mC *)this)->f10;
    func_0065E70A((int)local_8a);
}

/* @draft 0x0065BCEC ff7 Object::func_0065BCEC */
S_0065BCEC_m4 *Object::func_0065BCEC(int arg0)
{
    ((S_0065BCEC_m4 *)this)->f14->f00 = arg0;
    func_0069250D(arg0, ((S_0065BCEC_m4 *)this)->f14->fB4);
    return (S_0065BCEC_m4 *)this;
}

/* @draft 0x0065BD20 ff7 Object::func_0065BD20 */
void Object::func_0065BD20(int arg0, int arg1, int arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg1) {
        ((S_0065BD20_m8 *)this)->f04 += arg1;
    } else {
        ((S_0065BD20_m8 *)this)->f04 = arg0;
    }
    if (((S_0065BD20_m8 *)this)->f04 < 0) {
        ((S_0065BD20_m8 *)this)->f04 = 0;
    }
    if (((S_0065BD20_m8 *)this)->f04 >= ((S_0065BD20_m8 *)this)->f0C) {
        ((S_0065BD20_m8 *)this)->f04 = ((S_0065BD20_m8 *)this)->f0C - 1;
    }
    local_4i = (S_00428FFC_mC *)((S_0065BD20_m8 *)this)->f10[((S_0065BD20_m8 *)this)->f04];
    if (local_4i) {
        ((S_0065BD20_m8 *)this)->f14->f00 = 1;
        ((S_0065BD20_m8 *)this)->f14->f04 = 0;
        ((S_0065BD20_m8 *)this)->f14->f0C = 1;
        ((S_0065BD20_m8 *)this)->f14->f28 = 0;
        ((S_0065BD20_m8 *)this)->f14->f14 = 1;
        ((S_0065BD20_m8 *)this)->f14->f1C = 1;
        ((S_0065BD20_m8 *)this)->f14->f20 = ((S_0065BD20_m8 *)this)->f08;
        ((S_0065BD20_m8 *)this)->f14->f34 = local_4i;
        ((S_0065BD20_m8 *)this)->f14->f08 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 4);
        func_0065FE40((int)((S_0065BD20_m8 *)this)->f14 + 196);
        func_0065FE55((int)((S_0065BD20_m8 *)this)->f14 + 188, (int)((S_0065BD20_m8 *)this)->f14 + 196);
        ((int (*)(int, int))func_00690B12)(((S_0065BD20_m8 *)this)->f14->f30, (int)local_4i);
        if (arg2) {
            func_006842C2(((S_0065BD20_m8 *)this)->f14->f34, ((S_0065BD20_m8 *)this)->f14->fB4);
        }
    }
}

/* @draft 0x0065BE83 ff7 Object::func_0065BE83 */
void Object::func_0065BE83(S_0040AA70_m8 *arg0)
{
    S_0065BE83_m8 *local_Cb;
    S_0065BE83_m8 *local_8;
    int local_4i;

    if (((S_0065BE83_m10 *)this)->f04 < 0 || ((S_0065BE83_m10 *)this)->f04 >= ((S_0065BE83_m10 *)this)->f0C) {
        ((S_0065BE83_m10 *)this)->f04 = 0;
    }
    local_4i = *(int *)((char *)((S_0065BE83_m10 *)this)->f10[((S_0065BE83_m10 *)this)->f04] + 4) - 1;
    if (((S_0065BE83_m10 *)this)->f08 < 0) {
        ((S_0065BE83_m10 *)this)->f08 = 0;
    }
    if (((S_0065BE83_m10 *)this)->f08 > local_4i) {
        ((S_0065BE83_m10 *)this)->f08 = local_4i;
    }
    local_8 = ((S_0065BE83_m10 *)this)->f14;
    local_8->f20 = ((S_0065BE83_m10 *)this)->f08;
    if (((S_0065BE83_m10 *)this)->f14->f00) {
        local_Cb = ((S_0065BE83_m10 *)this)->f14;
        func_0068376A(((S_0065BE83_m10 *)this)->f08, (S_006908CE_m8 *)((S_0065BE83_m10 *)this)->f10[((S_0065BE83_m10 *)this)->f04], (S_0068376A_10 *)((int)local_Cb + 56), ((S_0065BE83_m10 *)this)->f00, arg0);
    }
}

/* WHAT IT DOES: Loads the models of all ten actor kinds.
 * HOW: Table D_00900260 has 60 bytes for each kind; its first word says how many models the kind has.
 * Entry: this = the list to fill; arg0 = the loading settings; arg1 = the game
 * Exit: returns 1, or 0 when memory or a model is missing */
/* @implements 0x0065BF4B ff7 Object::func_0065BF4B */
int Object::func_0065BF4B(S_00673C7E_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_18;
    int local_14g;
    int local_10e;
    int *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (int *)D_00900260;
    local_10e = 10;
    ((S_0065BF4B_m1C *)this)->f00 = 0;
    for (local_8g = 0; local_8g < local_10e; local_8g++) {
        ((S_0065BF4B_m1C *)this)->f00 += *(int *)((char *)local_Cg + local_8g * 60);
    }
    ((S_0065BF4B_m1C *)this)->f08 = func_0065E6F0(((S_0065BF4B_m1C *)this)->f00 * 24);
    if (!((S_0065BF4B_m1C *)this)->f08) {
        return 0;
    }
    local_4i = 0;
    for (local_8g = 0; local_8g < local_10e; local_8g++) {
        for (local_14g = 0; local_14g < *(int *)((char *)local_Cg + local_8g * 60); local_14g++) {
            local_18 = ((Object *)&((Block24 *)((S_0065BF4B_m1C *)this)->f08)[local_4i])->func_0065BBBB((S_0065BBBB_8 *)((int)local_Cg + local_8g * 60), arg0, arg1);
            if (!local_18) {
                return 0;
            }
            local_4i++;
        }
    }
    return 1;
}

/* @draft 0x0065C054 ff7 Object::func_0065C054 */
void Object::func_0065C054(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < ((S_0065C054_mC *)this)->f00; local_4i++) {
        ((Object *)(((S_0065C054_mC *)this)->f08 + local_4i * 24))->func_0065BC39();
    }
    local_8a = ((S_0065C054_mC *)this)->f08;
    func_0065E70A(local_8a);
}

/* @draft 0x0065C0A7 ff7 Object::func_0065C0A7 */
void Object::func_0065C0A7(S_0040AA70_m8 *arg0)
{
    int local_24[2];
    int local_1Ci;
    int local_18d;
    S_0065C0A7_m14 *local_14c;
    int local_10a[2];
    S_0065FE93_8 *local_8g;
    int local_4i;

    local_8g = (S_0065FE93_8 *)(int)local_10a;
    func_0065FE40((int)local_8g);
    for (local_4i = 0; local_4i < ((S_0065C0A7_m28 *)this)->f00; local_4i++) {
        local_18d = 0;
        local_14c = ((S_0065C0A7_m28 *)this)->f08[local_4i].f14;
        if (!local_14c || !local_14c->f00) {
            continue;
        }
        if (func_0065FE93(local_8g, (S_0065FE93_C *)((int)local_14c + 196)) >= 0) {
            if (local_14c->f28) {
                local_1Ci = 1;
                if (!local_14c->f24) {
                    local_14c->f20 += local_14c->f0C;
                }
                func_0065FE70((int)local_8g, (int)local_14c + 196, (int)local_24);
                if ((float)(u32)local_24[0] > arg0->f30) {
                    local_1Ci = 0;
                    *(Block8 *)((char *)local_14c + 196) = *(Block8 *)local_8g;
                    func_0065FE55((int)local_14c + 188, (int)local_14c + 196);
                }
                if (local_1Ci) {
                    while (func_0065FE93(local_8g, (S_0065FE93_C *)((int)local_14c + 196)) >= 0) {
                        func_0065FE55((int)local_14c + 188, (int)local_14c + 196);
                        if (!local_14c->f24) {
                            local_14c->f20 += local_14c->f0C;
                        } else {
                            break;
                        }
                    }
                }
            } else {
                if (func_0065FE93(local_8g, (S_0065FE93_C *)((int)local_14c + 196)) >= 0) {
                    *(Block8 *)((char *)local_14c + 196) = *(Block8 *)local_8g;
                    func_0065FE55((int)local_14c + 188, (int)local_14c + 196);
                }
                if (!local_14c->f24) {
                    local_14c->f20 += local_14c->f0C;
                }
            }
            if (local_14c->f20 >= local_14c->f08) {
                if (local_14c->f18) {
                    local_14c->f20 = local_14c->f08 - 1;
                    local_18d = 1;
                } else {
                    local_14c->f20 = local_14c->f04;
                    if (local_14c->f10) {
                        local_18d = 1;
                    } else if (local_14c->f14 > 0) {
                        local_14c->f14--;
                        local_18d = 1;
                    } else if (local_14c->fD0) {
                        local_18d = ((int (*)(int))local_14c->fD0)((int)local_14c);
                    } else {
                        func_0069250D(0, local_14c->fB4);
                    }
                }
            } else {
                local_18d = 1;
            }
        } else {
            local_18d = 1;
        }
        if (local_18d) {
            ((Object *)((int)((S_0065C0A7_m28 *)this)->f08 + local_4i * 24))->func_0065BE83(arg0);
        }
    }
}

/* @draft 0x0065C370 ff7 Object::func_0065C370 */
void Object::func_0065C370(S_0040AA70_m8 *arg0)
{
    int *local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < ((S_0065C370_mC *)this)->f00; local_4i++) {
        local_8a = ((S_0065C370_mC *)this)->f08[local_4i].f14;
        if (local_8a && *local_8a) {
            ((Object *)((int)((S_0065C370_mC *)this)->f08 + local_4i * 24))->func_0065BE83(arg0);
        }
    }
}
