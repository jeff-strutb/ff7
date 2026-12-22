/* @flags /Od /Ob1 */
#include "game.h"

/* @draft 0x005EF440 ff7 Object::func_005EF440 */
S_005EF440_m4 *Object::func_005EF440(void)
{
    ((S_005EF440_m4 *)this)->fC0 = this->func_005EF80D(12, 4, D_008F75D0, 128);
    ((S_005EF440_m4 *)this)->fC4 = this->func_005EF80D(12, 4, "co1.tim", 128);
    ((S_005EF440_m4 *)this)->fCC = this->func_005EF80D(10, 4, 0, 0);
    ((S_005EF440_m4 *)this)->fD0 = this->func_005EF80D(12, 4, "waku2.tim", 128);
    ((S_005EF440_m4 *)this)->fC8 = this->func_005EF80D(12, 4, "pause.tim", 128);
    ((S_005EF440_m4 *)this)->f88 = this->func_005EF80D(2, 4, 0, 0);
    ((S_005EF440_m4 *)this)->f8C = this->func_005EF80D(3, 4, 0, 0);
    ((S_005EF440_m4 *)this)->f90 = func_0065E6F0(8);
    ((S_005EF440_m4 *)this)->f94 = this->func_005EF80D(2, 1, 0, 0);
    ((S_005EF440_m4 *)this)->f98 = this->func_005EF80D(3, 1, 0, 0);
    ((S_005EF440_m4 *)this)->f9C = func_0065E6F0(8);
    ((S_005EF440_m4 *)this)->fA0 = this->func_005EF80D(12, 4, "rail.tim", 0);
    ((S_005EF440_m4 *)this)->fA4 = this->func_005EF80D(13, 4, "rail.tim", 0);
    ((S_005EF440_m4 *)this)->fA8 = func_0065E6F0(8);
    ((S_005EF440_m4 *)this)->fAC = this->func_005EF80D(12, 4, "sight.tim", 128);
    ((S_005EF440_m4 *)this)->fB4 = this->func_005EF80D(12, 1, "beam1.tim", 0);
    ((S_005EF440_m4 *)this)->fB8 = this->func_005EF80D(12, 1, "beam2.tim", 0);
    ((S_005EF440_m4 *)this)->fBC = this->func_005EF80D(12, 1, "beam3.tim", 0);
    ((S_005EF440_m4 *)this)->fB0 = ((S_005EF440_m4 *)this)->fB4;
    ((S_005EF440_m4 *)this)->fD4 = this->func_005EF80D(8, 0, 0, 0x4000);
    ((S_005EF440_m4 *)this)->f80 = (S_005EF440_m4 *)this;
    ((S_005EF440_m4 *)this)->f84 = (S_005EF440_m4 *)((int)this + 64);
    func_0066BF60(((S_005EF440_m4 *)this)->f80);
    func_0066BF60(((S_005EF440_m4 *)this)->f84);
    return (S_005EF440_m4 *)this;
}

/* @draft 0x005EF698 ff7 Object::func_005EF698 */
void Object::func_005EF698(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    func_00670996(((S_005EF698_m10 *)this)->f88);
    func_00670996(((S_005EF698_m10 *)this)->f8C);
    func_00670996(((S_005EF698_m10 *)this)->f94);
    func_00670996(((S_005EF698_m10 *)this)->f98);
    func_00670996(((S_005EF698_m10 *)this)->fA0);
    func_00670996(((S_005EF698_m10 *)this)->fA4);
    func_00670996(((S_005EF698_m10 *)this)->fAC);
    func_00670996(((S_005EF698_m10 *)this)->fB4);
    func_00670996(((S_005EF698_m10 *)this)->fB8);
    func_00670996(((S_005EF698_m10 *)this)->fBC);
    func_00670996(((S_005EF698_m10 *)this)->fC0);
    func_00670996(((S_005EF698_m10 *)this)->fC4);
    func_00670996(((S_005EF698_m10 *)this)->fCC);
    func_00670996(((S_005EF698_m10 *)this)->fD0);
    func_00670996(((S_005EF698_m10 *)this)->fC8);
    func_00670996(((S_005EF698_m10 *)this)->fD4);
    local_4i = ((S_005EF698_m10 *)this)->f90;
    func_0065E70A(local_4i);
    local_8 = ((S_005EF698_m10 *)this)->f9C;
    func_0065E70A(local_8);
    local_Cb = ((S_005EF698_m10 *)this)->fA8;
    func_0065E70A(local_Cb);
}

/* @draft 0x005EF80D ff7 Object::func_005EF80D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *Object::func_005EF80D(int arg0, int arg1, char *arg2, int arg3)
{
    int local_7Cm[2];
    int local_74g;
    int unused_70n[6];
    S_00428FFC_mC *local_58f;
    int unused_54o[7];
    int local_38d;
    int local_34c;
    int local_30p;
    int unused_2Cn[8];
    int local_Cj;
    S_0040AA70_m8 *local_8h;
    S_00428FFC_mC *local_4i;

    local_8h = func_00675C8B();
    local_4i = 0;
    memset((char *)(int)local_7Cm, 0, 116);
    func_00673D06(arg1, (S_00673C7E_8 *)(int)local_7Cm);
    local_58f = func_00407791();
    if (arg1 != 4) {
        func_00673D79(arg1, (S_00673C7E_8 *)(int)local_7Cm);
    }
    local_74g = 0;
    local_38d = 1;
    local_34c = 9;
    local_30p = 0;
    local_Cj |= arg3;
    local_4i = func_00670A6F(1, arg0, (S_00673C7E_8 *)(int)local_7Cm, arg2, local_8h->f910);
    if (local_4i) {
        *(int *)((char *)local_4i + 52) |= 2;
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005EF8CA ff7 Object::func_005EF8CA */
void Object::func_005EF8CA(int arg0, int *arg1)
{
    float local_14i;
    float local_10e;
    int unused_Cl[2];
    int local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        this->func_005F25A9((S_005F26C9_8 *)(arg0 + local_4i * 8), ((S_005EF8CA_m18 *)this)->f84, (S_005F25A9_10 *)(int)&local_14i);
        arg1[local_4i] = (int)local_10e << 16 | (u16)(int)local_14i;
    }
}

/* @draft 0x005EF93A ff7 Object::func_005EF93A */
void Object::func_005EF93A(int arg0, int *arg1)
{
    float local_14i;
    float local_10e;
    int unused_Cl[2];
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        this->func_005F25A9((S_005F26C9_8 *)(arg0 + local_4i * 8), ((S_005EF93A_m18 *)this)->f84, (S_005F25A9_10 *)(int)&local_14i);
        arg1[local_4i] = (int)local_10e << 16 | (u16)(int)local_14i;
    }
}

/* @draft 0x005EF9AA ff7 Object::func_005EF9AA */
void Object::func_005EF9AA(S_005EF9AA_8 *arg0)
{
    int local_Cb;
    s16 local_8;
    S_005F26C9_8 *local_4i;

    local_4i = arg0->f00;
    local_8 = arg0->f0C->f04;
    for (local_Cb = local_8; local_Cb > 0; local_Cb--) {
        this->func_005F0447(local_4i, ((S_005EF9AA_m10 *)this)->f88, ((S_005EF9AA_m10 *)this)->f8C, ((S_005EF9AA_m10 *)this)->f94, ((S_005EF9AA_m10 *)this)->f98, ((S_005EF9AA_m10 *)this)->f90, ((S_005EF9AA_m10 *)this)->f9C);
        *(int *)&local_4i += 36;
    }
}

/* @draft 0x005EFA3A ff7 Object::func_005EFA3A */
void Object::func_005EFA3A(S_005EFA3A_8 *arg0)
{
    int local_Cb;
    s16 local_8;
    S_005F26C9_8 *local_4i;

    local_4i = arg0->f00;
    local_8 = arg0->f0C->f04;
    for (local_Cb = local_8; local_Cb > 0; local_Cb--) {
        this->func_005F0447(local_4i, ((S_005EFA3A_m10 *)this)->f88, ((S_005EFA3A_m10 *)this)->f8C, ((S_005EFA3A_m10 *)this)->f94, ((S_005EFA3A_m10 *)this)->f98, ((S_005EFA3A_m10 *)this)->f90, ((S_005EFA3A_m10 *)this)->f9C);
        *(int *)&local_4i += 36;
    }
}

/* One of the two sets of texture coordinates for the corners of a quad. */
inline S_005EFACA_m64 *QuadTexture(int arg0)
{
    return arg0 ? (S_005EFACA_m64 *)&D_008F7550[0].f00 : (S_005EFACA_m64 *)D_008F7570;
}

/* WHAT IT DOES: Draws a textured quad twice, each corner darkened by its depth.
 * HOW: Gets the depth of the four corners and from it a grey for each. If no corner is in front of the
 *      near limit, nothing is drawn. If all are, the corners are projected here and written as two
 *      quads of finished vertices. If only some are, two polygons with view coordinates are queued for
 *      clipping. The second quad uses the other set of texture coordinates or the other corner order.
 * Entry: the array that holds corners 0 and 2, and the address of the one that holds corners 1 and 3.
 * Exit: nothing. */
/* @implements 0x005EFACA ff7 Object::func_005EFACA */
void Object::func_005EFACA(S_005F26C9_8 *arg0, int arg1)
{
    int local_D8a;
    S_00428FFC_mC *local_D4a;
    S_005EFACA_mD0 *local_D0b;
    S_005EFACA_mCC *local_CCf;
    S_005EFACA_mC8 *local_C8b;
    S_005EFACA_mC4 *local_C4c;
    S_005EFACA_mC0 *local_C0p;
    S_005EFACA_mBC *local_BC;
    S_005EFACA_mB8 *local_B8p;
    S_005EFACA_mC4 *local_B4;
    int local_B0a;
    int local_ACd;
    int local_A8n;
    int local_A4n;
    int local_A0n;
    int local_9Ch;
    int local_98e;
    int local_94e;
    int local_90b;
    int local_8Ce;
    int local_88b;
    int local_84c;
    int local_80d;
    int local_7Cg;
    int local_78p;
    int local_74a;
    float local_70a;
    int local_6Ce;
    float local_68b;
    S_005EFACA_m64 *local_64b;
    S_00428FFC_mC *local_60o;
    int local_5Cb;
    int local_58o;
    int local_54p;
    int local_50p;
    int local_4Cc;
    S_005F26C9_8 *local_48m;
    int local_44m;
    int local_40n;
    int local_3Cb;
    S_00428FFC_mC *local_38n;
    S_00428FFC_mC *local_34o;
    S_00428FFC_mC *local_30l;
    int local_2Co[3];
    int local_20[3];
    int local_14m[3];
    int local_8i;
    int local_4i;

    local_4i = -1;
    local_64b = QuadTexture(0);
    local_8i = 0;
    local_50p = 0;
    local_48m = arg0;
    local_44m = arg1 + 8;
    local_40n = (int)arg0 + 64;
    local_3Cb = arg1 + 72;
    for (local_4Cc = 0; local_4Cc < 4; local_4Cc++) {
        local_70a = this->func_005F26C9((S_005F26C9_8 *)*(int *)((char *)&local_48m + local_4Cc * 4), ((S_005EFACA_mDC *)this)->f80);
        if (local_70a < 0.0f) {
            local_8i = 1;
        }
        if (local_70a > 0.0f) {
            local_50p = 1;
        }
        local_68b = this->func_005F27A8(local_70a);
        local_6Ce = (int)(local_68b * 255.0f);
        *(int *)((char *)&local_60o + local_4Cc * 4) = local_6Ce << 16 | ~0xffffff | local_6Ce * 256 | local_6Ce;
    }
    if (local_50p) {
        if (!local_8i) {
            func_0066DC3B(2, ((S_005EFACA_mDC *)this)->fA0);
            this->func_005F25A9(arg0, ((S_005EFACA_mDC *)this)->f84, (S_005F25A9_10 *)(int)&local_80d);
            this->func_005F25A9((S_005F26C9_8 *)(arg1 + 8), ((S_005EFACA_mDC *)this)->f84, (S_005F25A9_10 *)(int)&local_90b);
            this->func_005F25A9((S_005F26C9_8 *)((int)arg0 + 64), ((S_005EFACA_mDC *)this)->f84, (S_005F25A9_10 *)(int)&local_A0n);
            this->func_005F25A9((S_005F26C9_8 *)(arg1 + 72), ((S_005EFACA_mDC *)this)->f84, (S_005F25A9_10 *)(int)&local_B0a);
            local_B4 = (S_005EFACA_mC4 *)((S_005EFACA_mDC *)this)->fA0->f70;
            local_B4->f00 = local_80d;
            local_B4->f04 = local_7Cg;
            local_B4->f08 = local_78p;
            local_B4->f0C = local_74a;
            local_B4->f10 = local_60o;
            local_B4->f14 = local_4i;
            local_B4->f18 = (S_00428FFC_mC *)D_008F7550[0].f00;
            local_B4->f1C = (S_005F42BB_m4 *)D_008F7550[0].f04;
            local_B8p = (S_005EFACA_mB8 *)((int)((S_005EFACA_mDC *)this)->fA0->f70 + 64);
            local_B8p->f00 = local_90b;
            local_B8p->f04 = local_8Ce;
            local_B8p->f08 = local_88b;
            local_B8p->f0C = local_84c;
            local_B8p->f10 = local_5Cb;
            local_B8p->f14 = local_4i;
            local_B8p->f18 = D_008F7558;
            local_B8p->f1C = D_008F755C;
            local_BC = (S_005EFACA_mBC *)((int)((S_005EFACA_mDC *)this)->fA0->f70 + 32);
            local_BC->f00 = local_A0n;
            local_BC->f04 = local_9Ch;
            local_BC->f08 = local_98e;
            local_BC->f0C = local_94e;
            local_BC->f10 = local_58o;
            local_BC->f14 = local_4i;
            local_BC->f18 = D_008F7560;
            local_BC->f1C = D_008F7564;
            local_C0p = (S_005EFACA_mC0 *)((int)((S_005EFACA_mDC *)this)->fA0->f70 + 96);
            local_C0p->f00 = local_B0a;
            local_C0p->f04 = local_ACd;
            local_C0p->f08 = local_A8n;
            local_C0p->f0C = local_A4n;
            local_C0p->f10 = local_54p;
            local_C0p->f14 = local_4i;
            local_C0p->f18 = D_008F7568;
            local_C0p->f1C = D_008F756C;
            *(int *)((char *)((S_005EFACA_mDC *)this)->fA0 + 112) += (int)((S_005EFACA_mDC *)this)->fA0->f40;
            local_C4c = (S_005EFACA_mC4 *)((S_005EFACA_mDC *)this)->fA0->f70;
            local_C4c->f00 = local_80d;
            local_C4c->f04 = local_7Cg;
            local_C4c->f08 = local_78p;
            local_C4c->f0C = local_74a;
            local_C4c->f10 = local_60o;
            local_C4c->f14 = local_4i;
            local_C4c->f18 = local_64b->f00;
            local_C4c->f1C = local_64b->f04;
            local_C8b = (S_005EFACA_mC8 *)((int)((S_005EFACA_mDC *)this)->fA0->f70 + 32);
            local_C8b->f00 = local_90b;
            local_C8b->f04 = local_8Ce;
            local_C8b->f08 = local_88b;
            local_C8b->f0C = local_84c;
            local_C8b->f10 = local_5Cb;
            local_C8b->f14 = local_4i;
            local_C8b->f18 = local_64b->f08;
            local_C8b->f1C = local_64b->f0C;
            local_CCf = (S_005EFACA_mCC *)((int)((S_005EFACA_mDC *)this)->fA0->f70 + 64);
            local_CCf->f00 = local_A0n;
            local_CCf->f04 = local_9Ch;
            local_CCf->f08 = local_98e;
            local_CCf->f0C = local_94e;
            local_CCf->f10 = local_58o;
            local_CCf->f14 = local_4i;
            local_CCf->f18 = local_64b->f10;
            local_CCf->f1C = local_64b->f14;
            local_D0b = (S_005EFACA_mD0 *)((int)((S_005EFACA_mDC *)this)->fA0->f70 + 96);
            local_D0b->f00 = local_B0a;
            local_D0b->f04 = local_ACd;
            local_D0b->f08 = local_A8n;
            local_D0b->f0C = local_A4n;
            local_D0b->f10 = local_54p;
            local_D0b->f14 = local_4i;
            local_D0b->f18 = local_64b->f18;
            local_D0b->f1C = local_64b->f1C;
        } else {
            local_D4a = 0;
            this->func_005F265B(arg0, ((S_005EFACA_mDC *)this)->f80, (S_005F265B_10 *)(int)&local_38n);
            this->func_005F265B((S_005F26C9_8 *)(arg1 + 8), ((S_005EFACA_mDC *)this)->f80, (S_005F265B_10 *)(int)local_2Co);
            this->func_005F265B((S_005F26C9_8 *)((int)arg0 + 64), ((S_005EFACA_mDC *)this)->f80, (S_005F265B_10 *)(int)local_20);
            this->func_005F265B((S_005F26C9_8 *)(arg1 + 72), ((S_005EFACA_mDC *)this)->f80, (S_005F265B_10 *)(int)local_14m);
            func_006725DB(((S_005EFACA_mDC *)this)->fA8, ((S_005EFACA_mDC *)this)->fA4);
            func_0066BF60(((S_005EFACA_mDC *)this)->fA8->f00);
            local_D4a = ((S_005EFACA_mDC *)this)->fA8->f04;
            for (local_4Cc = 0; local_4Cc < 4; local_4Cc++) {
                *(int *)((char *)local_D4a + local_4Cc * 12 + 12) = *(int *)((char *)&local_38n + local_4Cc * 12);
                *(int *)((char *)local_D4a + local_4Cc * 12 + 16) = *(int *)((char *)&local_34o + local_4Cc * 12);
                *(int *)((char *)local_D4a + local_4Cc * 12 + 20) = *(int *)((char *)&local_30l + local_4Cc * 12);
                *(int *)((char *)local_D4a + local_4Cc * 4 + 92) = *(int *)((char *)&local_60o + local_4Cc * 4);
                *(int *)((char *)local_D4a + local_4Cc * 4 + 108) = 0x3f000000;
                *(int *)((char *)local_D4a + local_4Cc * 8 + 60) = *(int *)((char *)local_64b + local_4Cc * 8);
                *(int *)((char *)local_D4a + local_4Cc * 8 + 64) = *(int *)((char *)local_64b + local_4Cc * 8 + 4);
            }
            func_006725DB(((S_005EFACA_mDC *)this)->fA8, ((S_005EFACA_mDC *)this)->fA4);
            func_0066BF60(((S_005EFACA_mDC *)this)->fA8->f00);
            local_D4a = ((S_005EFACA_mDC *)this)->fA8->f04;
            for (local_4Cc = 0; local_4Cc < 4; local_4Cc++) {
                local_D8a = local_4Cc;
                if (local_4Cc == 1) {
                    local_D8a = 2;
                } else if (local_4Cc == 2) {
                    local_D8a = 1;
                }
                *(int *)((char *)local_D4a + local_D8a * 12 + 12) = *(int *)((char *)&local_38n + local_4Cc * 12);
                *(int *)((char *)local_D4a + local_D8a * 12 + 16) = *(int *)((char *)&local_34o + local_4Cc * 12);
                *(int *)((char *)local_D4a + local_D8a * 12 + 20) = *(int *)((char *)&local_30l + local_4Cc * 12);
                *(int *)((char *)local_D4a + local_D8a * 4 + 92) = *(int *)((char *)&local_60o + local_4Cc * 4);
                *(int *)((char *)local_D4a + local_D8a * 4 + 108) = 0x3f000000;
                *(int *)((char *)local_D4a + local_D8a * 8 + 60) = D_008F7550[local_4Cc].f00;
                *(int *)((char *)local_D4a + local_D8a * 8 + 64) = D_008F7550[local_4Cc].f04;
            }
        }
    }
}

/* @draft 0x005F03F2 ff7 Object::func_005F03F2 */
void Object::func_005F03F2(S_005F26C9_8 *arg0)
{
    this->func_005F0447(arg0, ((S_005F03F2_m4 *)this)->f88, ((S_005F03F2_m4 *)this)->f8C, ((S_005F03F2_m4 *)this)->f94, ((S_005F03F2_m4 *)this)->f98, ((S_005F03F2_m4 *)this)->f90, ((S_005F03F2_m4 *)this)->f9C);
}

/* One of the two sets of texture coordinates for the corners of a triangle. */
inline S_005F0447_m6C *TriangleTexture(int arg0)
{
    return arg0 ? (S_005F0447_m6C *)D_008F7590 : (S_005F0447_m6C *)D_008F75B0;
}

/* WHAT IT DOES: Draws a triangle with a colour for each corner, darkened by its depth.
 * HOW: Gets the depth of the three corners and from it a light value for each. If none is in front of
 *      the near limit, nothing is drawn. Bit 1 of the colour's high byte chooses the second list. If no
 *      corner lies more than 100 behind, the corners are projected here and written as finished
 *      vertices. If one does, a polygon with view coordinates is queued for clipping.
 * Entry: the triangle, and for each of the two choices a vertex list, a polygon list and its state.
 * Exit: nothing. */
/* @implements 0x005F0447 ff7 Object::func_005F0447 */
void Object::func_005F0447(S_005F26C9_8 *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3, S_00428FFC_mC *arg4, S_006725DB_8 *arg5, S_006725DB_8 *arg6)
{
    S_005F0447_mAC *local_ACe;
    S_005F0447_mA8 *local_A8b;
    S_005F0447_mA4 *local_A4c;
    int local_A0c;
    int local_9Ci;
    int local_98;
    int local_94f;
    int local_90g;
    int local_8Cj;
    int local_88d;
    int local_84d;
    int local_80e;
    int local_7C;
    int local_78e;
    int local_74;
    float local_70c;
    S_005F0447_m6C *local_6Cf;
    S_00428FFC_mC *local_68d;
    int local_64d;
    int local_60a;
    S_006725DB_8 *local_5Cd;
    S_00428FFC_mC *local_58b;
    S_005F26C9_8 *local_54b;
    int local_50b;
    int local_4Cb;
    S_00428FFC_mC *local_48o;
    S_00428FFC_mC *local_44p;
    S_00428FFC_mC *local_40a;
    int local_3Cd[3];
    int local_30n[3];
    S_00428FFC_mC *local_24n;
    S_00428FFC_mC *local_20o;
    S_00428FFC_mC *local_1C;
    S_00428FFC_mC *local_18o;
    int local_14;
    float local_10l;
    int local_Cl;
    int local_8i;
    int local_4i;

    local_4i = -1;
    local_14 = 0;
    local_64d = 0;
    local_6Cf = TriangleTexture(0);
    local_18o = 0;
    local_54b = arg0;
    local_50b = (int)arg0 + 8;
    local_4Cb = (int)arg0 + 16;
    for (local_60a = 0; local_60a < 3; local_60a++) {
        local_70c = this->func_005F26C9((S_005F26C9_8 *)*(int *)((char *)&local_54b + local_60a * 4), ((S_005F0447_mB0 *)this)->f80);
        if (local_70c < -100.0f) {
            local_14 = 1;
        }
        if (local_70c > 0.0f) {
            local_64d = 1;
        }
        *(float *)((char *)&local_10l + local_60a * 4) = this->func_005F27A8(local_70c);
    }
    if (local_64d) {
        if (arg0->f1B & 2) {
            local_58b = arg3;
            local_68d = arg4;
            local_5Cd = arg6;
        } else {
            local_58b = arg1;
            local_68d = arg2;
            local_5Cd = arg5;
        }
        if (!local_14) {
            func_0066DC3B(1, local_58b);
            this->func_005F25A9(arg0, ((S_005F0447_mB0 *)this)->f84, (S_005F25A9_10 *)(int)&local_80e);
            this->func_005F25A9((S_005F26C9_8 *)((int)arg0 + 8), ((S_005F0447_mB0 *)this)->f84, (S_005F25A9_10 *)(int)&local_90g);
            this->func_005F25A9((S_005F26C9_8 *)((int)arg0 + 16), ((S_005F0447_mB0 *)this)->f84, (S_005F25A9_10 *)(int)&local_A0c);
            local_24n = this->func_005F2807((int *)((int)arg0 + 24), local_10l);
            local_20o = this->func_005F2807((int *)((int)arg0 + 28), *(float *)&local_Cl);
            local_1C = this->func_005F2807((int *)((int)arg0 + 32), *(float *)&local_8i);
            local_A4c = (S_005F0447_mA4 *)local_58b->f70;
            local_A4c->f00 = local_80e;
            local_A4c->f04 = local_7C;
            local_A4c->f08 = local_78e;
            local_A4c->f0C = local_74;
            local_A4c->f10 = local_24n;
            local_A4c->f14 = local_4i;
            local_A4c->f18 = 0;
            local_A4c->f1C = 0;
            local_A8b = (S_005F0447_mA8 *)((int)local_58b->f70 + 64);
            local_A8b->f00 = local_90g;
            local_A8b->f04 = local_8Cj;
            local_A8b->f08 = local_88d;
            local_A8b->f0C = local_84d;
            local_A8b->f10 = local_20o;
            local_A8b->f14 = local_4i;
            local_A8b->f18 = 0;
            local_A8b->f1C = 0;
            local_ACe = (S_005F0447_mAC *)((int)local_58b->f70 + 32);
            local_ACe->f00 = local_A0c;
            local_ACe->f04 = local_9Ci;
            local_ACe->f08 = local_98;
            local_ACe->f0C = local_94f;
            local_ACe->f10 = local_1C;
            local_ACe->f14 = local_4i;
            local_ACe->f18 = 0;
            local_ACe->f1C = 0;
        } else {
            this->func_005F265B(arg0, ((S_005F0447_mB0 *)this)->f80, (S_005F265B_10 *)(int)&local_48o);
            this->func_005F265B((S_005F26C9_8 *)((int)arg0 + 8), ((S_005F0447_mB0 *)this)->f80, (S_005F265B_10 *)(int)local_30n);
            this->func_005F265B((S_005F26C9_8 *)((int)arg0 + 16), ((S_005F0447_mB0 *)this)->f80, (S_005F265B_10 *)(int)local_3Cd);
            local_24n = this->func_005F2807((int *)((int)arg0 + 24), local_10l);
            local_1C = this->func_005F2807((int *)((int)arg0 + 28), *(float *)&local_Cl);
            local_20o = this->func_005F2807((int *)((int)arg0 + 32), *(float *)&local_8i);
            func_006725DB(local_5Cd, local_68d);
            func_0066BF60(local_5Cd->f00);
            local_18o = local_5Cd->f04;
            for (local_60a = 0; local_60a < 3; local_60a++) {
                *(int *)((char *)local_18o + local_60a * 12 + 12) = *(int *)((char *)&local_48o + local_60a * 12);
                *(int *)((char *)local_18o + local_60a * 12 + 16) = *(int *)((char *)&local_44p + local_60a * 12);
                *(int *)((char *)local_18o + local_60a * 12 + 20) = *(int *)((char *)&local_40a + local_60a * 12);
                *(int *)((char *)local_18o + local_60a * 4 + 92) = *(int *)((char *)&local_24n + local_60a * 4);
                *(int *)((char *)local_18o + local_60a * 4 + 108) = 0x3f000000;
                *(int *)((char *)local_18o + local_60a * 8 + 60) = (int)local_6Cf[local_60a].f00;
                *(int *)((char *)local_18o + local_60a * 8 + 64) = (int)local_6Cf[local_60a].f04;
            }
        }
    }
}

/* @draft 0x005F0934 ff7 Object::func_005F0934 */
void Object::func_005F0934(void)
{
    S_005F0934_m14 *local_14i;
    S_005F0934_m10 *local_10d;
    S_005F0934_mC *local_Cf;
    S_005F0934_m8 *local_8f;
    int local_4i;

    local_4i = -1;
    if (func_0066DC3B(1, ((S_005F0934_m18 *)this)->fAC)) {
        local_8f = (S_005F0934_m8 *)((S_005F0934_m18 *)this)->fAC->f70;
        local_8f->f00 = (float)(D_00C31208 * D_008F747C - D_00C30DA8 / 2) + (float)D_00C30E34;
        local_8f->f04 = (float)(D_00C3120C * D_008F7480 - D_00C30DA8 / 2) + (float)D_00C30E38;
        local_8f->f08 = 0x3f7ca1ad;
        local_8f->f0C = 0x3f800000;
        local_8f->f10 = local_4i;
        local_8f->f14 = -0x1000000;
        local_8f->f18 = 0;
        local_8f->f1C = 0;
        local_Cf = (S_005F0934_mC *)((int)((S_005F0934_m18 *)this)->fAC->f70 + 32);
        local_Cf->f00 = (float)(D_00C31208 * D_008F747C - D_00C30DA8 / 2) + (float)D_00C30E34;
        local_Cf->f04 = (float)(D_00C3120C * D_008F7480 + D_00C30DA8 / 2) + (float)D_00C30E38;
        local_Cf->f08 = 0x3f7ca1ad;
        local_Cf->f0C = 0x3f800000;
        local_Cf->f10 = local_4i;
        local_Cf->f14 = -0x1000000;
        local_Cf->f18 = 0;
        local_Cf->f1C = 0x3f800000;
        local_10d = (S_005F0934_m10 *)((int)((S_005F0934_m18 *)this)->fAC->f70 + 64);
        local_10d->f00 = (float)(D_00C31208 * D_008F747C + D_00C30DA8 / 2) + (float)D_00C30E34;
        local_10d->f04 = (float)(D_00C3120C * D_008F7480 - D_00C30DA8 / 2) + (float)D_00C30E38;
        local_10d->f08 = 0x3f7ca1ad;
        local_10d->f0C = 0x3f800000;
        local_10d->f10 = local_4i;
        local_10d->f14 = -0x1000000;
        local_10d->f18 = 0x3f800000;
        local_10d->f1C = 0;
        local_14i = (S_005F0934_m14 *)((int)((S_005F0934_m18 *)this)->fAC->f70 + 96);
        local_14i->f00 = (float)(D_00C31208 * D_008F747C + D_00C30DA8 / 2) + (float)D_00C30E34;
        local_14i->f04 = (float)(D_00C3120C * D_008F7480 + D_00C30DA8 / 2) + (float)D_00C30E38;
        local_14i->f08 = 0x3f7ca1ad;
        local_14i->f0C = 0x3f800000;
        local_14i->f10 = local_4i;
        local_14i->f14 = -0x1000000;
        local_14i->f18 = 0x3f800000;
        local_14i->f1C = 0x3f800000;
    }
}

/* @draft 0x005F0BF1 ff7 Object::func_005F0BF1 */
void Object::func_005F0BF1(void)
{
    S_005F0BF1_m48 *local_48i;
    S_005F0BF1_m44 *local_44j;
    S_005F0BF1_m40 *local_40h;
    S_005F0BF1_m3C *local_3Cl;
    S_005F0BF1_m38 *local_38e;
    S_005F0BF1_m34 *local_34g;
    S_005F0BF1_m30 *local_30d;
    S_005F0BF1_m3C *local_2Ch;
    S_005F0BF1_m28 *local_28e;
    S_005F0BF1_m24 *local_24b;
    S_005F0BF1_m20 *local_20c;
    S_005F0BF1_m3C *local_1Cc;
    S_005F0BF1_m18 *local_18a;
    S_005F0BF1_m14 *local_14n;
    S_005F0BF1_m10 *local_10o;
    S_005F0BF1_m3C *local_Ck;
    int local_8i;
    int local_4i;

    local_4i = -1;
    ((int *)this)[44] = ((int *)this)[D_00C38D8C + 45];
    local_8i = D_00C31200 >> 3;
    func_0066DFF5((S_0066EFC8_8 *)((int *)this)[44]);
    if (func_0066DC3B(4, (S_00428FFC_mC *)((int *)this)[44])) {
        local_Ck = (S_005F0BF1_m3C *)*(int *)((char *)((int *)this)[44] + 112);
        local_Ck->f00 = (float)D_00C30FC8 + (float)local_8i;
        local_Ck->f04 = (float)D_00C30FD8;
        local_Ck->f08 = 0x3f7ca1ad;
        local_Ck->f0C = 0x3f800000;
        local_Ck->f10 = local_4i;
        local_Ck->f14 = -0x1000000;
        local_Ck->f18 = 0;
        local_Ck->f1C = 0;
        local_10o = (S_005F0BF1_m10 *)(*(int *)((char *)((int *)this)[44] + 112) + 32);
        local_10o->f00 = (float)(D_00C31208 * D_008F747C) + (float)D_00C30E34;
        local_10o->f04 = (float)(D_00C3120C * D_008F7480) + (float)D_00C30E38;
        local_10o->f08 = 0x3f7ca1ad;
        local_10o->f0C = 0x3f800000;
        local_10o->f10 = local_4i;
        local_10o->f14 = -0x1000000;
        local_10o->f18 = 0;
        local_10o->f1C = 0x3f800000;
        local_14n = (S_005F0BF1_m14 *)(*(int *)((char *)((int *)this)[44] + 112) + 64);
        local_14n->f00 = (float)D_00C30FC8 - (float)local_8i;
        local_14n->f04 = (float)D_00C30FD8;
        local_14n->f08 = 0x3f7ca1ad;
        local_14n->f0C = 0x3f800000;
        local_14n->f10 = local_4i;
        local_14n->f14 = -0x1000000;
        local_14n->f18 = 0x3f800000;
        local_14n->f1C = 0;
        local_18a = (S_005F0BF1_m18 *)(*(int *)((char *)((int *)this)[44] + 112) + 96);
        local_18a->f00 = (float)(D_00C31208 * D_008F747C) + (float)D_00C30E34;
        local_18a->f04 = (float)(D_00C3120C * D_008F7480) + (float)D_00C30E38;
        local_18a->f08 = 0x3f7ca1ad;
        local_18a->f0C = 0x3f800000;
        local_18a->f10 = local_4i;
        local_18a->f14 = -0x1000000;
        local_18a->f18 = 0x3f800000;
        local_18a->f1C = 0x3f800000;
        *(int *)((char *)((int *)this)[44] + 112) += *(int *)((char *)((int *)this)[44] + 64);
        local_1Cc = (S_005F0BF1_m3C *)*(int *)((char *)((int *)this)[44] + 112);
        local_1Cc->f00 = (float)D_00C30FC8 + (float)local_8i;
        local_1Cc->f04 = (float)D_00C30FD8;
        local_1Cc->f08 = 0x3f7ca1ad;
        local_1Cc->f0C = 0x3f800000;
        local_1Cc->f10 = local_4i;
        local_1Cc->f14 = -0x1000000;
        local_1Cc->f18 = 0;
        local_1Cc->f1C = 0;
        local_20c = (S_005F0BF1_m20 *)(*(int *)((char *)((int *)this)[44] + 112) + 64);
        local_20c->f00 = (float)(D_00C31208 * D_008F747C) + (float)D_00C30E34;
        local_20c->f04 = (float)(D_00C3120C * D_008F7480) + (float)D_00C30E38;
        local_20c->f08 = 0x3f7ca1ad;
        local_20c->f0C = 0x3f800000;
        local_20c->f10 = local_4i;
        local_20c->f14 = -0x1000000;
        local_20c->f18 = 0;
        local_20c->f1C = 0x3f800000;
        local_24b = (S_005F0BF1_m24 *)(*(int *)((char *)((int *)this)[44] + 112) + 32);
        local_24b->f00 = (float)D_00C30FC8 - (float)local_8i;
        local_24b->f04 = (float)D_00C30FD8;
        local_24b->f08 = 0x3f7ca1ad;
        local_24b->f0C = 0x3f800000;
        local_24b->f10 = local_4i;
        local_24b->f14 = -0x1000000;
        local_24b->f18 = 0x3f800000;
        local_24b->f1C = 0;
        local_28e = (S_005F0BF1_m28 *)(*(int *)((char *)((int *)this)[44] + 112) + 96);
        local_28e->f00 = (float)(D_00C31208 * D_008F747C) + (float)D_00C30E34;
        local_28e->f04 = (float)(D_00C3120C * D_008F7480) + (float)D_00C30E38;
        local_28e->f08 = 0x3f7ca1ad;
        local_28e->f0C = 0x3f800000;
        local_28e->f10 = local_4i;
        local_28e->f14 = -0x1000000;
        local_28e->f18 = 0x3f800000;
        local_28e->f1C = 0x3f800000;
        *(int *)((char *)((int *)this)[44] + 112) += *(int *)((char *)((int *)this)[44] + 64);
        local_2Ch = (S_005F0BF1_m3C *)*(int *)((char *)((int *)this)[44] + 112);
        local_2Ch->f00 = (float)D_00C311FC + (float)local_8i;
        local_2Ch->f04 = (float)D_00C311F8;
        local_2Ch->f08 = 0x3f7ca1ad;
        local_2Ch->f0C = 0x3f800000;
        local_2Ch->f10 = local_4i;
        local_2Ch->f14 = -0x1000000;
        local_2Ch->f18 = 0;
        local_2Ch->f1C = 0;
        local_30d = (S_005F0BF1_m30 *)(*(int *)((char *)((int *)this)[44] + 112) + 32);
        local_30d->f00 = (float)(D_00C31208 * D_008F747C) + (float)D_00C30E34;
        local_30d->f04 = (float)(D_00C3120C * D_008F7480) + (float)D_00C30E38;
        local_30d->f08 = 0x3f7ca1ad;
        local_30d->f0C = 0x3f800000;
        local_30d->f10 = local_4i;
        local_30d->f14 = -0x1000000;
        local_30d->f18 = 0;
        local_30d->f1C = 0x3f800000;
        local_34g = (S_005F0BF1_m34 *)(*(int *)((char *)((int *)this)[44] + 112) + 64);
        local_34g->f00 = (float)D_00C311FC - (float)local_8i;
        local_34g->f04 = (float)D_00C311F8;
        local_34g->f08 = 0x3f7ca1ad;
        local_34g->f0C = 0x3f800000;
        local_34g->f10 = local_4i;
        local_34g->f14 = -0x1000000;
        local_34g->f18 = 0x3f800000;
        local_34g->f1C = 0;
        local_38e = (S_005F0BF1_m38 *)(*(int *)((char *)((int *)this)[44] + 112) + 96);
        local_38e->f00 = (float)(D_00C31208 * D_008F747C) + (float)D_00C30E34;
        local_38e->f04 = (float)(D_00C3120C * D_008F7480) + (float)D_00C30E38;
        local_38e->f08 = 0x3f7ca1ad;
        local_38e->f0C = 0x3f800000;
        local_38e->f10 = local_4i;
        local_38e->f14 = -0x1000000;
        local_38e->f18 = 0x3f800000;
        local_38e->f1C = 0x3f800000;
        *(int *)((char *)((int *)this)[44] + 112) += *(int *)((char *)((int *)this)[44] + 64);
        local_3Cl = (S_005F0BF1_m3C *)*(int *)((char *)((int *)this)[44] + 112);
        local_3Cl->f00 = (float)D_00C311FC + (float)local_8i;
        local_3Cl->f04 = (float)D_00C311F8;
        local_3Cl->f08 = 0x3f7ca1ad;
        local_3Cl->f0C = 0x3f800000;
        local_3Cl->f10 = local_4i;
        local_3Cl->f14 = -0x1000000;
        local_3Cl->f18 = 0;
        local_3Cl->f1C = 0;
        local_40h = (S_005F0BF1_m40 *)(*(int *)((char *)((int *)this)[44] + 112) + 64);
        local_40h->f00 = (float)(D_00C31208 * D_008F747C) + (float)D_00C30E34;
        local_40h->f04 = (float)(D_00C3120C * D_008F7480) + (float)D_00C30E38;
        local_40h->f08 = 0x3f7ca1ad;
        local_40h->f0C = 0x3f800000;
        local_40h->f10 = local_4i;
        local_40h->f14 = -0x1000000;
        local_40h->f18 = 0;
        local_40h->f1C = 0x3f800000;
        local_44j = (S_005F0BF1_m44 *)(*(int *)((char *)((int *)this)[44] + 112) + 32);
        local_44j->f00 = (float)D_00C311FC - (float)local_8i;
        local_44j->f04 = (float)D_00C311F8;
        local_44j->f08 = 0x3f7ca1ad;
        local_44j->f0C = 0x3f800000;
        local_44j->f10 = local_4i;
        local_44j->f14 = -0x1000000;
        local_44j->f18 = 0x3f800000;
        local_44j->f1C = 0;
        local_48i = (S_005F0BF1_m48 *)(*(int *)((char *)((int *)this)[44] + 112) + 96);
        local_48i->f00 = (float)(D_00C31208 * D_008F747C) + (float)D_00C30E34;
        local_48i->f04 = (float)(D_00C3120C * D_008F7480) + (float)D_00C30E38;
        local_48i->f08 = 0x3f7ca1ad;
        local_48i->f0C = 0x3f800000;
        local_48i->f10 = local_4i;
        local_48i->f14 = -0x1000000;
        local_48i->f18 = 0x3f800000;
        local_48i->f1C = 0x3f800000;
    }
}

/* @draft 0x005F1537 ff7 Object::func_005F1537 */
void Object::func_005F1537(void)
{
    S_005F1537_m18 *local_18;
    S_005F1537_m14 *local_14g;
    S_005F1537_m10 *local_10e;
    S_005F1537_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_4i = D_00C31200 * 128 >> 7;
    local_8g = D_008F7480 * 220 - D_00C31200 * D_008F7480 + D_00C30E38;
    if (func_0066DC3B(1, ((S_005F1537_m1C *)this)->fCC)) {
        local_Cg = (S_005F1537_mC *)((S_005F1537_m1C *)this)->fCC->f70;
        local_Cg->f00 = (float)(D_008F747C * 20) + (float)D_00C30E34;
        local_Cg->f04 = (float)local_8g;
        local_Cg->f08 = 0;
        local_Cg->f0C = 0x3f800000;
        local_Cg->f10 = 128 - local_4i << 16 | ~0xffffff | local_4i * 256;
        local_Cg->f14 = -0x1000000;
        local_Cg->f18 = 0;
        local_Cg->f1C = 0;
        local_10e = (S_005F1537_m10 *)((int)((S_005F1537_m1C *)this)->fCC->f70 + 32);
        local_10e->f00 = (float)(D_008F747C * 20) + (float)D_00C30E34;
        local_10e->f04 = (float)(D_008F7480 * 220) + (float)D_00C30E38;
        local_10e->f08 = 0;
        local_10e->f0C = 0x3f800000;
        local_10e->f10 = -0x800000;
        local_10e->f14 = -0x1000000;
        local_10e->f18 = 0;
        local_10e->f1C = 0;
        local_14g = (S_005F1537_m14 *)((int)((S_005F1537_m1C *)this)->fCC->f70 + 64);
        local_14g->f00 = (float)(D_008F747C * 28) + (float)D_00C30E34;
        local_14g->f04 = (float)local_8g;
        local_14g->f08 = 0;
        local_14g->f0C = 0x3f800000;
        local_14g->f10 = 128 - local_4i << 16 | ~0xffffff | local_4i * 256;
        local_14g->f14 = -0x1000000;
        local_14g->f18 = 0;
        local_14g->f1C = 0;
        local_18 = (S_005F1537_m18 *)((int)((S_005F1537_m1C *)this)->fCC->f70 + 96);
        local_18->f00 = (float)(D_008F747C * 28) + (float)D_00C30E34;
        local_18->f04 = (float)(D_008F7480 * 220) + (float)D_00C30E38;
        local_18->f08 = 0;
        local_18->f0C = 0x3f800000;
        local_18->f10 = -0x800000;
        local_18->f14 = -0x1000000;
        local_18->f18 = 0;
        local_18->f1C = 0;
    }
}

/* @draft 0x005F17A8 ff7 Object::func_005F17A8 */
void Object::func_005F17A8(void)
{
    S_005F17A8_m14 *local_14i;
    S_005F17A8_m10 *local_10d;
    S_005F17A8_mC *local_Cf;
    S_005F17A8_m8 *local_8f;
    int local_4i;

    local_4i = -1;
    if (func_0066DC3B(1, ((S_005F17A8_m18 *)this)->fD0)) {
        local_8f = (S_005F17A8_m8 *)((S_005F17A8_m18 *)this)->fD0->f70;
        local_8f->f00 = (float)(D_008F747C * 18) + (float)D_00C30E34;
        local_8f->f04 = (float)(D_008F7480 * 86) + (float)D_00C30E38;
        local_8f->f08 = 0;
        local_8f->f0C = 0x3f800000;
        local_8f->f10 = local_4i;
        local_8f->f14 = -0x1000000;
        local_8f->f18 = 0;
        local_8f->f1C = 0;
        local_Cf = (S_005F17A8_mC *)((int)((S_005F17A8_m18 *)this)->fD0->f70 + 32);
        local_Cf->f00 = (float)(D_008F747C * 18) + (float)D_00C30E34;
        local_Cf->f04 = (float)(D_008F7480 * 226) + (float)D_00C30E38;
        local_Cf->f08 = 0;
        local_Cf->f0C = 0x3f800000;
        local_Cf->f10 = local_4i;
        local_Cf->f14 = -0x1000000;
        local_Cf->f18 = 0;
        local_Cf->f1C = 0x3f800000;
        local_10d = (S_005F17A8_m10 *)((int)((S_005F17A8_m18 *)this)->fD0->f70 + 64);
        local_10d->f00 = (float)(D_008F747C * 30) + (float)D_00C30E34;
        local_10d->f04 = (float)(D_008F7480 * 86) + (float)D_00C30E38;
        local_10d->f08 = 0;
        local_10d->f0C = 0x3f800000;
        local_10d->f10 = local_4i;
        local_10d->f14 = -0x1000000;
        local_10d->f18 = 0x3f800000;
        local_10d->f1C = 0;
        local_14i = (S_005F17A8_m14 *)((int)((S_005F17A8_m18 *)this)->fD0->f70 + 96);
        local_14i->f00 = (float)(D_008F747C * 30) + (float)D_00C30E34;
        local_14i->f04 = (float)(D_008F7480 * 226) + (float)D_00C30E38;
        local_14i->f08 = 0;
        local_14i->f0C = 0x3f800000;
        local_14i->f10 = local_4i;
        local_14i->f14 = -0x1000000;
        local_14i->f18 = 0x3f800000;
        local_14i->f1C = 0x3f800000;
    }
}

/* @draft 0x005F19E1 ff7 Object::func_005F19E1 */
void Object::func_005F19E1(void)
{
    S_005F19E1_m1C *local_1Ck;
    S_005F19E1_m18 *local_18f;
    S_005F19E1_m14 *local_14d;
    S_005F19E1_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = D_008F747C * 200 + D_00C30E34;
    local_Ch = D_008F7480 * 311 + D_00C30E34;
    if (D_00C30DFC >= 0x270f) {
        local_Ch += D_008F747C * 15 + D_00C30E34;
    }
    local_8g = -1;
    if (func_0066DC3B(1, ((S_005F19E1_m20 *)this)->fC4)) {
        local_10c = (S_005F19E1_m10 *)((S_005F19E1_m20 *)this)->fC4->f70;
        local_10c->f00 = (float)local_4i;
        local_10c->f04 = (float)(D_008F7480 * 192) + (float)D_00C30E38;
        local_10c->f08 = 0;
        local_10c->f0C = 0x3f800000;
        local_10c->f10 = local_8g;
        local_10c->f14 = -0x1000000;
        local_10c->f18 = 0;
        local_10c->f1C = 0;
        local_14d = (S_005F19E1_m14 *)((int)((S_005F19E1_m20 *)this)->fC4->f70 + 32);
        local_14d->f00 = (float)local_4i;
        local_14d->f04 = (float)(D_008F7480 * 223) + (float)D_00C30E38;
        local_14d->f08 = 0;
        local_14d->f0C = 0x3f800000;
        local_14d->f10 = local_8g;
        local_14d->f14 = -0x1000000;
        local_14d->f18 = 0;
        local_14d->f1C = 0x3f800000;
        local_18f = (S_005F19E1_m18 *)((int)((S_005F19E1_m20 *)this)->fC4->f70 + 64);
        local_18f->f00 = (float)local_Ch;
        local_18f->f04 = (float)(D_008F7480 * 192) + (float)D_00C30E38;
        local_18f->f08 = 0;
        local_18f->f0C = 0x3f800000;
        local_18f->f10 = local_8g;
        local_18f->f14 = -0x1000000;
        local_18f->f18 = 0x3f800000;
        local_18f->f1C = 0;
        local_1Ck = (S_005F19E1_m1C *)((int)((S_005F19E1_m20 *)this)->fC4->f70 + 96);
        local_1Ck->f00 = (float)local_Ch;
        local_1Ck->f04 = (float)(D_008F7480 * 223) + (float)D_00C30E38;
        local_1Ck->f08 = 0;
        local_1Ck->f0C = 0x3f800000;
        local_1Ck->f10 = local_8g;
        local_1Ck->f14 = -0x1000000;
        local_1Ck->f18 = 0x3f800000;
        local_1Ck->f1C = 0x3f800000;
    }
}

/* @draft 0x005F1C25 ff7 Object::func_005F1C25 */
void Object::func_005F1C25(void)
{
    S_005F1C25_m14 *local_14i;
    S_005F1C25_m10 *local_10d;
    S_005F1C25_mC *local_Cf;
    S_005F1C25_m8 *local_8f;
    int local_4i;

    local_4i = -1;
    if (func_0066DC3B(1, ((S_005F1C25_m18 *)this)->fC8)) {
        local_8f = (S_005F1C25_m8 *)((S_005F1C25_m18 *)this)->fC8->f70;
        local_8f->f00 = (float)(D_008F747C * 200) + (float)D_00C30E34;
        local_8f->f04 = (float)(D_008F7480 * 192) + (float)D_00C30E38;
        local_8f->f08 = 0;
        local_8f->f0C = 0x3f800000;
        local_8f->f10 = local_4i;
        local_8f->f14 = -0x1000000;
        local_8f->f18 = 0;
        local_8f->f1C = 0;
        local_Cf = (S_005F1C25_mC *)((int)((S_005F1C25_m18 *)this)->fC8->f70 + 32);
        local_Cf->f00 = (float)(D_008F747C * 200) + (float)D_00C30E34;
        local_Cf->f04 = (float)(D_008F7480 * 224) + (float)D_00C30E38;
        local_Cf->f08 = 0;
        local_Cf->f0C = 0x3f800000;
        local_Cf->f10 = local_4i;
        local_Cf->f14 = -0x1000000;
        local_Cf->f18 = 0;
        local_Cf->f1C = 0x3f800000;
        local_10d = (S_005F1C25_m10 *)((int)((S_005F1C25_m18 *)this)->fC8->f70 + 64);
        local_10d->f00 = (float)(D_008F747C * 311) + (float)D_00C30E34;
        local_10d->f04 = (float)(D_008F7480 * 192) + (float)D_00C30E38;
        local_10d->f08 = 0;
        local_10d->f0C = 0x3f800000;
        local_10d->f10 = local_4i;
        local_10d->f14 = -0x1000000;
        local_10d->f18 = 0x3f800000;
        local_10d->f1C = 0;
        local_14i = (S_005F1C25_m14 *)((int)((S_005F1C25_m18 *)this)->fC8->f70 + 96);
        local_14i->f00 = (float)(D_008F747C * 311) + (float)D_00C30E34;
        local_14i->f04 = (float)(D_008F7480 * 224) + (float)D_00C30E38;
        local_14i->f08 = 0;
        local_14i->f0C = 0x3f800000;
        local_14i->f10 = local_4i;
        local_14i->f14 = -0x1000000;
        local_14i->f18 = 0x3f800000;
        local_14i->f1C = 0x3f800000;
    }
}

/* @draft 0x005F1E70 ff7 Object::func_005F1E70 */
void Object::func_005F1E70(void)
{
    S_005F1E70_m24 *local_24k;
    S_005F1E70_m20 *local_20i;
    S_005F1E70_m1C *local_1Cj;
    S_005F1E70_m18 *local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_10 = -1;
    local_8h = D_008F747C * 204 + D_00C30E34;
    local_14b = D_008F747C * 243 + D_00C30E34;
    local_4i = D_008F7480 * 200 + D_00C30E38;
    local_Ci = D_008F7480 * 232 + D_00C30E38;
    func_0066DC3B(1, ((S_005F1E70_m28 *)this)->fC0);
    local_18e = (S_005F1E70_m18 *)((S_005F1E70_m28 *)this)->fC0->f70;
    local_18e->f00 = (float)local_8h;
    local_18e->f04 = (float)local_4i;
    local_18e->f08 = 0;
    local_18e->f0C = 0x3f800000;
    local_18e->f10 = local_10;
    local_18e->f14 = -0x1000000;
    local_18e->f18 = 0;
    local_18e->f1C = 0;
    local_1Cj = (S_005F1E70_m1C *)((int)((S_005F1E70_m28 *)this)->fC0->f70 + 32);
    local_1Cj->f00 = (float)local_8h;
    local_1Cj->f04 = (float)local_Ci;
    local_1Cj->f08 = 0;
    local_1Cj->f0C = 0x3f800000;
    local_1Cj->f10 = local_10;
    local_1Cj->f14 = -0x1000000;
    local_1Cj->f18 = 0;
    local_1Cj->f1C = 0x3f800000;
    local_20i = (S_005F1E70_m20 *)((int)((S_005F1E70_m28 *)this)->fC0->f70 + 64);
    local_20i->f00 = (float)local_14b;
    local_20i->f04 = (float)local_4i;
    local_20i->f08 = 0;
    local_20i->f0C = 0x3f800000;
    local_20i->f10 = local_10;
    local_20i->f14 = -0x1000000;
    local_20i->f18 = 0x3e3cbcbd;
    local_20i->f1C = 0;
    local_24k = (S_005F1E70_m24 *)((int)((S_005F1E70_m28 *)this)->fC0->f70 + 96);
    local_24k->f00 = (float)local_14b;
    local_24k->f04 = (float)local_Ci;
    local_24k->f08 = 0;
    local_24k->f0C = 0x3f800000;
    local_24k->f10 = local_10;
    local_24k->f14 = -0x1000000;
    local_24k->f18 = 0x3e3cbcbd;
    local_24k->f1C = 0x3f800000;
    this->func_005F2089(D_00C30DFC, D_008F747C * 236, D_008F7480 * 200, 0);
}

/* @draft 0x005F2089 ff7 Object::func_005F2089 */
void Object::func_005F2089(int arg0, s16 arg1, s16 arg2, s16 arg3)
{
    S_005F2089_m3C *local_3Cn;
    S_005F2089_m38 *local_38g;
    S_005F2089_m34 *local_34i;
    S_005F2089_m30 *local_30f;
    float local_2Cj;
    float local_28;
    float local_24e;
    float local_20b;
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = 4;
    local_8h = 1000;
    local_10n = -1;
    local_18p = 1;
    local_14a = arg0 + 1;
    if (arg0 > 0x270f) {
        local_4i = 5;
        local_8h = 0x2710;
    }
    for (local_Cj = 0; local_Cj < local_4i; local_Cj++) {
        local_1Cf = 0;
        while (local_14a > local_8h) {
            local_1Cf++;
            local_14a -= local_8h;
        }
        if (local_1Cf) {
            local_18p = 0;
        }
        if (!arg0 && local_8h == 1) {
            local_18p = 0;
        }
        if (arg3 == 1 || (local_1Cf || !local_18p)) {
            local_20b = (float)(arg1 + local_Cj * (D_008F747C * 13)) + (float)D_00C30E34;
            local_24e = (float)arg2 + (float)D_00C30E38;
            local_28 = (float)(local_1Cf * 16 + 48) / 255.0f;
            local_2Cj = (float)(local_1Cf * 16 + 64) / 255.0f;
            func_0066DC3B(1, ((S_005F2089_m40 *)this)->fC0);
            local_30f = (S_005F2089_m30 *)((S_005F2089_m40 *)this)->fC0->f70;
            local_30f->f00 = *(int *)&local_20b;
            local_30f->f04 = *(int *)&local_24e;
            local_30f->f08 = 0;
            local_30f->f0C = 0x3f800000;
            local_30f->f10 = local_10n;
            local_30f->f14 = -0x1000000;
            local_30f->f18 = *(int *)&local_28;
            local_30f->f1C = 0;
            local_34i = (S_005F2089_m34 *)((int)((S_005F2089_m40 *)this)->fC0->f70 + 32);
            local_34i->f00 = *(int *)&local_20b;
            local_34i->f04 = (float)(D_008F7480 * 29) + local_24e;
            local_34i->f08 = 0;
            local_34i->f0C = 0x3f800000;
            local_34i->f10 = local_10n;
            local_34i->f14 = -0x1000000;
            local_34i->f18 = *(int *)&local_28;
            local_34i->f1C = 0x3f800000;
            local_38g = (S_005F2089_m38 *)((int)((S_005F2089_m40 *)this)->fC0->f70 + 64);
            local_38g->f00 = (float)(D_008F747C * 15) + local_20b;
            local_38g->f04 = *(int *)&local_24e;
            local_38g->f08 = 0;
            local_38g->f0C = 0x3f800000;
            local_38g->f10 = local_10n;
            local_38g->f14 = -0x1000000;
            local_38g->f18 = *(int *)&local_2Cj;
            local_38g->f1C = 0;
            local_3Cn = (S_005F2089_m3C *)((int)((S_005F2089_m40 *)this)->fC0->f70 + 96);
            local_3Cn->f00 = (float)(D_008F747C * 15) + local_20b;
            local_3Cn->f04 = (float)(D_008F7480 * 29) + local_24e;
            local_3Cn->f08 = 0;
            local_3Cn->f0C = 0x3f800000;
            local_3Cn->f10 = local_10n;
            local_3Cn->f14 = -0x1000000;
            local_3Cn->f18 = *(int *)&local_2Cj;
            local_3Cn->f1C = 0x3f800000;
        }
        local_8h /= 10;
    }
}

/* @draft 0x005F2387 ff7 Object::func_005F2387 */
void Object::func_005F2387(u8 arg0)
{
    S_005F2387_m14 *local_14i;
    S_005F2387_m10 *local_10d;
    S_005F2387_mC *local_Cf;
    S_005F2387_m8 *local_8f;
    int local_4i[1];

    *(u8 *)local_4i = 0;
    *(u8 *)((char *)local_4i + 1) = 0;
    *(u8 *)((char *)local_4i + 2) = 0;
    *(u8 *)((char *)local_4i + 3) = arg0;
    func_0066DC3B(1, ((S_005F2387_m18 *)this)->fD4);
    local_8f = (S_005F2387_m8 *)((S_005F2387_m18 *)this)->fD4->f70;
    local_8f->f00 = (float)D_00C30E34 + 0.0f;
    local_8f->f04 = (float)D_00C30E38 + 0.0f;
    local_8f->f08 = 0;
    local_8f->f0C = 0x3f800000;
    local_8f->f10 = local_4i[0];
    local_8f->f14 = -0x1000000;
    local_8f->f18 = 0;
    local_8f->f1C = 0;
    local_Cf = (S_005F2387_mC *)((int)((S_005F2387_m18 *)this)->fD4->f70 + 32);
    local_Cf->f00 = (float)D_00C30E34 + 0.0f;
    local_Cf->f04 = (float)(D_008F7480 * 240) + (float)D_00C30E38;
    local_Cf->f08 = 0;
    local_Cf->f0C = 0x3f800000;
    local_Cf->f10 = local_4i[0];
    local_Cf->f14 = -0x1000000;
    local_Cf->f18 = 0;
    local_Cf->f1C = 0x3f800000;
    local_10d = (S_005F2387_m10 *)((int)((S_005F2387_m18 *)this)->fD4->f70 + 64);
    local_10d->f00 = (float)(D_008F747C * 320) + (float)D_00C30E34;
    local_10d->f04 = (float)D_00C30E38 + 0.0f;
    local_10d->f08 = 0;
    local_10d->f0C = 0x3f800000;
    local_10d->f10 = local_4i[0];
    local_10d->f14 = -0x1000000;
    local_10d->f18 = 0x3f800000;
    local_10d->f1C = 0;
    local_14i = (S_005F2387_m14 *)((int)((S_005F2387_m18 *)this)->fD4->f70 + 96);
    local_14i->f00 = (float)(D_008F747C * 320) + (float)D_00C30E34;
    local_14i->f04 = (float)(D_008F7480 * 240) + (float)D_00C30E38;
    local_14i->f08 = 0;
    local_14i->f0C = 0x3f800000;
    local_14i->f10 = local_4i[0];
    local_14i->f14 = -0x1000000;
    local_14i->f18 = 0x3f800000;
    local_14i->f1C = 0x3f800000;
}

/* @draft 0x005F25A9 ff7 Object::func_005F25A9 */
void Object::func_005F25A9(S_005F26C9_8 *arg0, int arg1, S_005F25A9_10 *arg2)
{
    float local_10i;
    float local_Cd;
    float local_8e;
    float local_4i;

    local_10i = (float)arg0->f00;
    local_Cd = (float)arg0->f02;
    local_8e = (float)arg0->f04;
    func_0066C8B0(arg1, (int)&local_10i, (int)arg2);
    if (arg2->f0C == 0.0f) {
        arg2->f0C = 0.1f;
    }
    local_4i = 1.0f / arg2->f0C;
    arg2->f00 *= local_4i;
    arg2->f04 *= local_4i;
    arg2->f08 *= local_4i;
    arg2->f0C = local_4i;
}

/* @draft 0x005F265B ff7 Object::func_005F265B */
int Object::func_005F265B(S_005F26C9_8 *arg0, S_005F26C9_C *arg1, S_005F265B_10 *arg2)
{
    float local_Cb;
    float local_8;
    float local_4i;

    local_Cb = (float)arg0->f00;
    local_8 = (float)arg0->f02;
    local_4i = (float)arg0->f04;
    func_0066C948((int)arg1, (int)&local_Cb, (int)arg2);
    if (arg2->f08 > 0.0f) {
        return 1;
    }
    return 0;
}

/* @draft 0x005F26C9 ff7 Object::func_005F26C9 */
float Object::func_005F26C9(S_005F26C9_8 *arg0, S_005F26C9_C *arg1)
{
    float local_10i;
    float local_Cd;
    float local_8e;
    float local_4i;

    local_Cd = (float)arg0->f00;
    local_8e = (float)arg0->f02;
    local_4i = (float)arg0->f04;
    local_10i = arg1->f08 * local_Cd + arg1->f18 * local_8e + arg1->f28 * local_4i + arg1->f38;
    return local_10i;
}

/* @draft 0x005F272F ff7 Object::func_005F272F */
void Object::func_005F272F(S_005D2B8F_C *arg0)
{
    S_0067B8F1_C *local_4Ck;
    S_0040AA70_m8 *local_48d;
    int local_44p[16];
    int local_4i;

    local_48d = func_00675C8B();
    local_4Ck = local_48d->f2FC;
    local_4i = (int)local_48d + 0x890;
    func_00660CBB(arg0, (S_00660CBB_C *)(int)local_44p);
    func_0066C3F4((int)local_44p, (int)local_4Ck, ((S_005F272F_m50 *)this)->f80);
    func_0066C3F4(((S_005F272F_m50 *)this)->f80, local_4i, ((S_005F272F_m50 *)this)->f84);
}

/* @draft 0x005F27A8 ff7 Object::func_005F27A8 */
float Object::func_005F27A8(float arg0)
{
    if ((float)D_00C30E00 > arg0) {
        return 1.0f;
    }
    if ((float)D_00C30E04 < arg0) {
        return 0.0f;
    }
    return 1.0f - (arg0 - (float)D_00C30E00) / (float)(D_00C30E04 - D_00C30E00);
}

/* WHAT IT DOES: Scales a colour by a light value and changes its byte order.
 * HOW: Multiplies the first three bytes by the light value, puts the first in bits 16 to 23, the second
 *      in bits 8 to 15 and the third in bits 0 to 7, and sets the high byte to 255.
 * Entry: the colour, and the light value.
 * Exit: the new colour. */
/* @implements 0x005F2807 ff7 Object::func_005F2807 */
S_00428FFC_mC *Object::func_005F2807(int *arg0, float arg1)
{
    u8 local_4i[4];

    *(int *)local_4i = *arg0;
    local_4i[0] = (int)((float)local_4i[0] * arg1);
    local_4i[1] = (int)((float)local_4i[1] * arg1);
    local_4i[2] = (int)((float)local_4i[2] * arg1);
    return (S_00428FFC_mC *)(local_4i[0] << 16 | ~0xffffff | local_4i[1] * 256 | local_4i[2]);
}

/* @draft 0x005F2894 ff7 Object::func_005F2894 */
void Object::func_005F2894(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0066E00A(((S_005F2894_m8 *)this)->f88, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->f88);
    func_0066093A((int)((S_005F2894_m8 *)this)->f8C, local_4i);
    func_0066DFF5(((S_005F2894_m8 *)this)->f8C);
    func_00660965(1, local_4i);
    func_0066E00A(((S_005F2894_m8 *)this)->f94, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->f94);
    func_0066093A((int)((S_005F2894_m8 *)this)->f98, local_4i);
    func_0066DFF5(((S_005F2894_m8 *)this)->f98);
    func_0066E00A(((S_005F2894_m8 *)this)->fB0, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fB0);
    func_00660965(0, local_4i);
    func_0066E00A(((S_005F2894_m8 *)this)->fA0, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fA0);
    func_0066093A((int)((S_005F2894_m8 *)this)->fA4, local_4i);
    func_0066DFF5(((S_005F2894_m8 *)this)->fA4);
    func_0066E00A(((S_005F2894_m8 *)this)->fAC, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fAC);
    func_0066E00A(((S_005F2894_m8 *)this)->fCC, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fCC);
    func_0066E00A(((S_005F2894_m8 *)this)->fD0, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fD0);
    func_0066E00A(((S_005F2894_m8 *)this)->fCC, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fCC);
    func_0066E00A(((S_005F2894_m8 *)this)->fD0, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fD0);
    func_0066E00A(((S_005F2894_m8 *)this)->fC4, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fC4);
    func_0066E00A(((S_005F2894_m8 *)this)->fC0, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fC0);
    func_0066E00A(((S_005F2894_m8 *)this)->fC8, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fC8);
    func_00660965(1, local_4i);
    func_0066E00A(((S_005F2894_m8 *)this)->fD4, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_005F2894_m8 *)this)->fD4);
}
