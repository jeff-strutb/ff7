#include "game.h"

/* @draft 0x00659240 ff7 Object::func_00659240 */
void Object::func_00659240(s16 arg0)
{
    func_006613F9((S_006613F9_8 *)this);
    ((S_006613F9_8 *)this)->f60 = D_00D7EABC;
    ((S_006613F9_8 *)this)->f6C = arg0;
    ((S_006613F9_8 *)this)->f64 = 0;
    ((S_006613F9_8 *)this)->f70 = 0;
    ((S_006613F9_8 *)this)->f74 = 0;
}

/* @draft 0x0065928D ff7 Object::func_0065928D */
void Object::func_0065928D(S_0065928D_8 *arg0, P_009E5084 *arg1)
{
    func_00662598(arg1, (S_005D2B8F_C *)this);
    ((S_005D2B8F_C *)this)->f12 = arg0->f00;
    ((S_005D2B8F_C *)this)->f16 = arg0->f04;
    ((S_005D2B8F_C *)this)->f1A = arg0->f08;
}

/* @draft 0x006592CD ff7 Object::func_006592CD */
void Object::func_006592CD(S_006592CD_8 *arg0)
{
    s16 local_4i;

    ((S_006599C3_8 *)this)->f60 = arg0;
    local_4i = arg0->f6E + 1;
    ((S_006599C3_8 *)this)->f6E = local_4i;
    ((Object *)D_00D7EABC)->func_006599C3((S_006599C3_8 *)this, local_4i);
}

/* @draft 0x00659312 ff7 Object::func_00659312 */
void Object::func_00659312(void)
{
    ((S_00659312_m4 *)this)->f70->f74 = ((S_00659312_m4 *)this)->f74;
    ((S_00659312_m4 *)this)->f74->f70 = ((S_00659312_m4 *)this)->f70;
}

/* @draft 0x0065933B ff7 Object::func_0065933B */
void Object::func_0065933B(void)
{
    this->func_00659312();
    ((Object *)D_00D7EABC)->func_0065989A(((S_0065933B_m4 *)this)->f6C);
}

/* @draft 0x00659361 ff7 Object::func_00659361 */
void Object::func_00659361(s16 arg0, s16 arg1)
{
    ((S_00659361_m4 *)this)->f68 = ((Object *)D_00D7EAC0)->func_00659E34(arg0);
    ((S_00659361_m4 *)this)->f6C = arg1;
    ((S_00659361_m4 *)this)->f64 = arg0;
}

/* @draft 0x0065939A ff7 Object::func_0065939A */
void Object::func_0065939A(s16 arg0)
{
    ((S_0065939A_m4 *)this)->f68 = ((Object *)D_00D7EAC0)->func_00659E34(arg0);
    ((S_0065939A_m4 *)this)->f64 = arg0;
}

/* @draft 0x006593C8 ff7 Object::func_006593C8 */
S_006593C8_m4 *Object::func_006593C8(S_005D2B8F_C *arg0)
{
    S_006593C8_m4 *local_4i;

    local_4i = (S_006593C8_m4 *)this;
    arg0->f00 = local_4i->f00;
    arg0->f02 = local_4i->f02;
    arg0->f04 = local_4i->f04;
    arg0->f06 = local_4i->f06;
    arg0->f08 = local_4i->f08;
    arg0->f0A = local_4i->f0A;
    arg0->f0C = local_4i->f0C;
    arg0->f0E = local_4i->f0E;
    arg0->f10 = local_4i->f10;
    arg0->f12 = local_4i->f12;
    arg0->f16 = local_4i->f16;
    arg0->f1A = local_4i->f1A;
    if ((int)((S_006593C8_m4 *)this)->f60 != (int)D_00D7EABC) {
        func_00661945(((S_006593C8_m4 *)this)->f60, (char *)arg0, (S_00660E0B_8 *)arg0);
    }
    arg0->f12 -= D_00D7EAC8->f08;
    arg0->f16 -= D_00D7EAC8->f0C;
    arg0->f1A -= D_00D7EAC8->f10;
    return (S_006593C8_m4 *)this;
}

/* @draft 0x006594E3 ff7 Object::func_006594E3 */
void Object::func_006594E3(int arg0)
{
    u8 local_88f[12];
    int local_7C;
    int local_78c;
    int unused_74f[12];
    int local_44n[16];
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (!((S_00663133_8 *)this)->f68) {
    } else {
        func_0065966F((S_00663133_8 *)this, (S_006612A9_C *)((int)this + 32));
        if ((int)((S_00663133_8 *)this)->f60 != (int)D_00D7EABC) {
            func_0065966F(((S_00663133_8 *)this)->f60, (S_006612A9_C *)(int)local_44n);
            func_0067A615((S_006612A9_C *)(int)local_44n, (S_005EF440_m4 *)((int)this + 32));
        }
        ((S_00663133_8 *)this)->f50 -= (float)D_00D7EAC8->f08 * 1.0f;
        ((S_00663133_8 *)this)->f54 -= (float)D_00D7EAC8->f0C * 1.0f;
        ((S_00663133_8 *)this)->f58 -= (float)D_00D7EAC8->f10 * 1.0f;
        func_0067A615(D_00D76F50->f00, (S_005EF440_m4 *)((int)this + 32));
        func_006741A6((int)this + 32, (int *)((S_00663133_8 *)this)->f68, local_4i);
        func_0068B6D5(18, (S_0043033C_m14 *)(int)local_88f);
        local_78c = (int)func_0065153D;
        local_88f[1] = 1;
        local_7C = (int)func_0065152D;
        D_00D76F50->f14 = (S_006612A9_C *)((int)this + 32);
        func_0068BDEF((S_0042F358_m48 *)(int)local_88f, (S_00428FFC_mC *)*(int *)((char *)((S_00663133_8 *)this)->f68 + 4));
        func_0068B135(((S_00663133_8 *)this)->f68, local_4i);
    }
}

/* @draft 0x0065966F ff7 func_0065966F */
void func_0065966F(S_00663133_8 *arg0, S_006612A9_C *arg1)
{
    func_006612A9(arg0, arg1);
    if (0) {
        arg1->f30 *= 1.0f;
        arg1->f34 *= 1.0f;
        arg1->f38 *= 1.0f;
    }
}

/* @draft 0x006596C0 ff7 Object::func_006596C0 */
void Object::func_006596C0(int arg0, int arg1, u8 arg2)
{
    S_006612A9_C *local_48h;
    int local_44c[13];
    float local_10c;
    int unused_Ca[2];
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0065966F((S_00663133_8 *)this, (S_006612A9_C *)((int)this + 32));
    local_48h = arg2 ? D_00D76F50->f00 : D_00D76F50->f00;
    *(Block64 *)local_44c = *(Block64 *)local_48h;
    func_0066BFAC((S_005EF440_m4 *)(int)local_44c);
    local_10c -= 1200.0f;
    func_0067A615((S_006612A9_C *)(int)local_44c, (S_005EF440_m4 *)((int)this + 32));
    func_006741A6((int)this + 32, (int *)((S_00663133_8 *)this)->f68, local_4i);
    func_0068B135(((S_00663133_8 *)this)->f68, local_4i);
}

/* @draft 0x0065977D ff7 Object::func_0065977D */
S_0065977D_mC *Object::func_0065977D(void)
{
    int local_8a;
    int local_4i;

    this->func_00659240(0);
    ((S_0065977D_mC *)this)->f6E = 0;
    ((S_0065977D_mC *)this)->fC558 = 0;
    for (local_8a = 0; local_8a < 400; local_8a++) {
        *(s16 *)((char *)this + local_8a * 2 + 0xc55a) = local_8a + 1;
    }
    for (local_4i = 0; local_4i < 10; local_4i++) {
        *(int *)((char *)this + local_4i * 120 + 232) = 0;
        *(int *)((char *)this + local_4i * 120 + 236) = (int)this + local_4i * 120 + 0x528;
        *(int *)((char *)this + local_4i * 120 + 0x598) = (int)this + local_4i * 120 + 120;
        *(int *)((char *)this + local_4i * 120 + 0x59c) = 0;
    }
    return (S_0065977D_mC *)this;
}

/* @draft 0x0065985C ff7 Object::func_0065985C */
s16 Object::func_0065985C(void)
{
    s16 local_4i;

    local_4i = ((s16 *)this)[25260];
    ((s16 *)this)[25260] = ((s16 *)this)[((s16 *)this)[25260] + 25261];
    return local_4i;
}

/* @draft 0x0065989A ff7 Object::func_0065989A */
void Object::func_0065989A(s16 arg0)
{
    ((s16 *)this)[arg0 + 25261] = ((s16 *)this)[25260];
    ((s16 *)this)[25260] = arg0;
}

/* WHAT IT DOES: Puts a new object on the road at a place and with the angles given.
 * HOW: Takes a free slot of 120 bytes, copies the model into it, sets its kind, then its place and angles.
 * Entry: this = the list of objects; arg0 = the kind; arg1 = the model; arg2 to arg4 = x, y, z; arg5 to
 *      arg7 = the angles
 * Exit: returns the slot */
/* @implements 0x006598CE ff7 Object::func_006598CE */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_006592CD_8 *Object::func_006598CE(s16 arg0, S_006592CD_8 *arg1, int arg2, int arg3, int arg4, s16 arg5, s16 arg6, s16 arg7)
{
    s16 local_20k[4] = {arg5, arg6, arg7};
    S_006592CD_8 *local_18g;
    int local_14e[4] = {arg2, arg3, arg4};
    s16 local_4i;

    local_4i = this->func_0065985C();
    local_18g = (S_006592CD_8 *)((int)this + local_4i * 120 + 0x9d8);
    ((Object *)local_18g)->func_006592CD(arg1);
    ((Object *)local_18g)->func_00659361(arg0, local_4i);
    ((Object *)local_18g)->func_0065928D((S_0065928D_8 *)(int)local_14e, (P_009E5084 *)(int)local_20k);
    return local_18g;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00659963 ff7 Object::func_00659963 */
int Object::func_00659963(s16 arg0, S_006592CD_8 *arg1, S_0065928D_8 *arg2, P_009E5084 *arg3)
{
    int local_8a;
    s16 local_4i;

    local_4i = this->func_0065985C();
    local_8a = (int)this + local_4i * 120 + 0x9d8;
    ((Object *)local_8a)->func_006592CD(arg1);
    ((Object *)local_8a)->func_00659361(arg0, local_4i);
    ((Object *)local_8a)->func_0065928D(arg2, arg3);
    return local_8a;
}

/* @draft 0x006599C3 ff7 Object::func_006599C3 */
void Object::func_006599C3(S_006599C3_8 *arg0, int arg1)
{
    arg0->f70 = (S_006599C3_8 *)*(int *)((char *)this + arg1 * 120 + 0x598);
    arg0->f74 = arg0->f70->f74;
    *(int *)((char *)*(int *)((char *)this + arg1 * 120 + 0x598) + 116) = (int)arg0;
    *(int *)((char *)this + arg1 * 120 + 0x598) = (int)arg0;
}
