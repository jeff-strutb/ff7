#include "game.h"

/* @draft 0x0065E030 ff7 Object::func_0065E030 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_0065E030_m80 *Object::func_0065E030(int *arg0)
{
    int local_7Cm[2];
    int local_74g;
    int unused_70n[6];
    s8 *local_58f;
    int unused_54o[7];
    int local_38d;
    int local_34c;
    int local_30p;
    int unused_2Cn[8];
    int local_Cj;
    int local_8h;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    for (local_8h = 0; arg0[local_8h]; local_8h++) {
    }
    ((S_0065E030_m80 *)this)->f00 = local_8h;
    ((S_0065E030_m80 *)this)->f04 = (int *)func_0065E6F0(((S_0065E030_m80 *)this)->f00 * 4);
    ((S_0065E030_m80 *)this)->f08 = (S_0065E030_m80_8 *)func_0065E6F0(((S_0065E030_m80 *)this)->f00 * 8);
    for (local_8h = 0; local_8h < ((S_0065E030_m80 *)this)->f00; local_8h++) {
        memset((char *)(int)local_7Cm, 0, 116);
        func_00673D06(4, (S_00673C7E_8 *)(int)local_7Cm);
        local_74g = D_00D76FD8;
        local_58f = D_00D76F54;
        if (D_008FF2B8) {
            local_38d = 1;
            local_34c = 8;
            local_30p = 0;
        }
        local_Cj |= 0x80;
        local_Cj |= 0x800;
        ((S_0065E030_m80 *)this)->f04[local_8h] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cm, (char *)arg0[local_8h], local_4i->f910);
        if (((S_0065E030_m80 *)this)->f04[local_8h]) {
            ((S_0065E030_m80 *)this)->f08[local_8h].f00 = 1.0f / *(float *)((char *)((S_0065E030_m80 *)this)->f04[local_8h] + 36);
            ((S_0065E030_m80 *)this)->f08[local_8h].f04 = 1.0f / *(float *)((char *)((S_0065E030_m80 *)this)->f04[local_8h] + 40);
        }
    }
    ((S_0065E030_m80 *)this)->f10 = D_00D7EAC8->fA8;
    ((S_0065E030_m80 *)this)->f14 = D_00D7EAC8->fAC;
    ((S_0065E030_m80 *)this)->f0C = D_00D7EAC8->fB0 / 320.0f;
    return (S_0065E030_m80 *)this;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065E1E5 ff7 Object::func_0065E1E5 */
void Object::func_0065E1E5(void)
{
    int *local_Cb;
    int local_8;
    int local_4i;

    for (local_4i = 0; local_4i < ((S_0065E1E5_m10 *)this)->f00; local_4i++) {
        if (((S_0065E1E5_m10 *)this)->f04[local_4i]) {
            func_00670996((S_00428FFC_mC *)((S_0065E1E5_m10 *)this)->f04[local_4i]);
        }
    }
    local_8 = ((S_0065E1E5_m10 *)this)->f08;
    func_0065E70A(local_8);
    local_Cb = ((S_0065E1E5_m10 *)this)->f04;
    func_0065E70A((int)local_Cb);
}

/* @draft 0x0065E25E ff7 Object::func_0065E25E */
void Object::func_0065E25E(int arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, int arg9, float arg10)
{
    S_0065E25E_m14 *local_14i;
    S_0065E25E_m10 *local_10d;
    S_0065E25E_mC *local_Cf;
    S_0065E25E_m8 *local_8f;
    S_00428FFC_mC *local_4i;

    local_4i = (S_00428FFC_mC *)((S_0065E25E_m18 *)this)->f04[arg0];
    arg1 += ((S_0065E25E_m18 *)this)->f10;
    arg2 += ((S_0065E25E_m18 *)this)->f14;
    arg5 *= local_4i->f24;
    arg6 *= local_4i->f28;
    arg7 *= local_4i->f24;
    arg8 *= local_4i->f28;
    if (func_0066DC3B(1, local_4i)) {
        local_8f = (S_0065E25E_m8 *)local_4i->f70;
        local_8f->f00 = *(int *)&arg1;
        local_8f->f04 = *(int *)&arg2;
        local_8f->f08 = *(int *)&arg10;
        local_8f->f0C = 0x3f800000;
        local_8f->f10 = arg9;
        local_8f->f14 = -0x1000000;
        local_8f->f18 = *(int *)&arg5;
        local_8f->f1C = *(int *)&arg6;
        local_Cf = (S_0065E25E_mC *)((int)local_4i->f70 + 32);
        local_Cf->f00 = *(int *)&arg1;
        local_Cf->f04 = arg2 + arg4;
        local_Cf->f08 = *(int *)&arg10;
        local_Cf->f0C = 0x3f800000;
        local_Cf->f10 = arg9;
        local_Cf->f14 = -0x1000000;
        local_Cf->f18 = *(int *)&arg5;
        local_Cf->f1C = arg6 + arg8;
        local_10d = (S_0065E25E_m10 *)((int)local_4i->f70 + 64);
        local_10d->f00 = arg1 + arg3;
        local_10d->f04 = *(int *)&arg2;
        local_10d->f08 = *(int *)&arg10;
        local_10d->f0C = 0x3f800000;
        local_10d->f10 = arg9;
        local_10d->f14 = -0x1000000;
        local_10d->f18 = arg5 + arg7;
        local_10d->f1C = *(int *)&arg6;
        local_14i = (S_0065E25E_m14 *)((int)local_4i->f70 + 96);
        local_14i->f00 = arg1 + arg3;
        local_14i->f04 = arg2 + arg4;
        local_14i->f08 = *(int *)&arg10;
        local_14i->f0C = 0x3f800000;
        local_14i->f10 = arg9;
        local_14i->f14 = -0x1000000;
        local_14i->f18 = arg5 + arg7;
        local_14i->f1C = arg6 + arg8;
        func_0066E00A(local_4i, func_00675C8B());
        func_0066DFF5((S_0066EFC8_8 *)local_4i);
    }
}

/* @draft 0x0065E461 ff7 Object::func_0065E461 */
void Object::func_0065E461(int arg0, int arg1, float arg2, float arg3)
{
    S_0065E461_m48 *local_48i;
    S_0065E461_m44 *local_44j;
    S_0065E461_m40 *local_40h;
    S_0040560D_m70 *local_3Cl;
    S_00428FFC_mC *local_38e;
    float local_34g;
    S_00428FFC_mC *local_30d;
    S_00428FFC_mC *local_2Ch;
    float local_28e;
    float local_24b;
    float local_20c;
    float local_1Cc;
    float local_18a;
    float local_14n;
    float local_10o;
    S_0065E461_mC *local_Ck;
    int local_8i;
    float local_4i;

    local_38e = (S_00428FFC_mC *)((S_0065E461_m4C *)this)->f04[arg0];
    local_Ck = (S_0065E461_mC *)(((S_0065E461_m4C *)this)->f08 + arg0 * 8);
    local_4i = ((S_0065E461_m4C *)this)->f0C / 2.0f;
    local_20c = D_00D7EAC8->fB0 / 2.0f;
    local_34g = D_00D7EAC8->fB4 / 2.0f;
    local_10o = local_Ck->f00 * local_4i;
    local_14n = local_Ck->f04 * local_4i;
    local_18a = ((S_0065E461_m4C *)this)->f10 + local_20c - local_10o / 2.0f + arg2 * local_4i;
    local_1Cc = ((S_0065E461_m4C *)this)->f14 + local_34g - local_14n / 2.0f + arg3 * local_4i;
    local_30d = (S_00428FFC_mC *)*(int *)((char *)local_38e + 36);
    local_2Ch = (S_00428FFC_mC *)*(int *)((char *)local_38e + 40);
    local_28e = 1.0f - local_38e->f24;
    local_24b = 1.0f - local_38e->f28;
    local_8i = -1;
    if (func_0066DC3B(1, local_38e)) {
        local_3Cl = (S_0040560D_m70 *)local_38e->f70;
        local_3Cl->f00 = local_18a;
        local_3Cl->f04 = local_1Cc;
        local_3Cl->f08 = arg1;
        local_3Cl->f0C = 0x3f800000;
        local_3Cl->f10 = local_8i;
        local_3Cl->f14 = -0x1000000;
        local_3Cl->f18 = local_30d;
        local_3Cl->f1C = local_2Ch;
        local_40h = (S_0065E461_m40 *)((int)local_38e->f70 + 32);
        local_40h->f00 = *(int *)&local_18a;
        local_40h->f04 = local_1Cc + local_14n;
        local_40h->f08 = arg1;
        local_40h->f0C = 0x3f800000;
        local_40h->f10 = local_8i;
        local_40h->f14 = -0x1000000;
        local_40h->f18 = local_30d;
        local_40h->f1C = *(int *)&local_24b;
        local_44j = (S_0065E461_m44 *)((int)local_38e->f70 + 64);
        local_44j->f00 = local_18a + local_10o;
        local_44j->f04 = *(int *)&local_1Cc;
        local_44j->f08 = arg1;
        local_44j->f0C = 0x3f800000;
        local_44j->f10 = local_8i;
        local_44j->f14 = -0x1000000;
        local_44j->f18 = *(int *)&local_28e;
        local_44j->f1C = local_2Ch;
        local_48i = (S_0065E461_m48 *)((int)local_38e->f70 + 96);
        local_48i->f00 = local_18a + local_10o;
        local_48i->f04 = local_1Cc + local_14n;
        local_48i->f08 = arg1;
        local_48i->f0C = 0x3f800000;
        local_48i->f10 = local_8i;
        local_48i->f14 = -0x1000000;
        local_48i->f18 = *(int *)&local_28e;
        local_48i->f1C = *(int *)&local_24b;
        func_0066E00A(local_38e, func_00675C8B());
        func_0066DFF5((S_0066EFC8_8 *)local_38e);
    }
}
