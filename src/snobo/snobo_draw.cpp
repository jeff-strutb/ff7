#include "game.h"

/* @draft 0x00722C50 ff7 func_00722C50 */
void func_00722C50(void)
{
    int local_4i;

    D_00917950->f144 = 0;
    D_00917950->f140 = 0;
    for (local_4i = 0; local_4i < 14; local_4i++) {
        if (func_0041AAE4(D_00947CF8[local_4i].f00)) {
            D_00917950->f144 |= D_00947CF8[local_4i].f04;
        }
        if (func_0041AAD7(D_00947CF8[local_4i].f00)) {
            D_00917950->f140 |= D_00947CF8[local_4i].f04;
        }
    }
}

/* @draft 0x00722D0C ff7 Object::func_00722D0C */
int Object::func_00722D0C(void)
{
    return (int)this;
}

/* @draft 0x00722D1A ff7 Object::func_00722D1A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
u8 Object::func_00722D1A(void)
{
    int local_84f;
    int local_80f;
    int local_7Cg;
    int local_78;
    int local_74n[28];
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_78 = 0;
    memset((char *)(int)local_74n, 0, 112);
    ((int *)this)[1] = (int)this->func_00723163(12, 4, "cfont.tim", 128);
    ((int *)this)[2] = (int)this->func_00723163(12, 4, "cfont.tim", 128);
    if (!((int *)this)[1]) {
        return 0;
    }
    if (!((int *)this)[2]) {
        return 0;
    }
    ((int *)this)[3] = (int)this->func_00723163(12, 4, "waku.tim", 128);
    if (!((int *)this)[3]) {
        return 0;
    }
    if (D_00DC9C44 == 1) {
        local_7Cg = 0xc80;
        ((int *)this)[6] = (int)this->func_00723163(12, 4, "bg0A.tim", local_7Cg);
        ((int *)this)[7] = (int)this->func_00723163(12, 4, "bg0B.tim", local_7Cg);
        ((int *)this)[8] = (int)this->func_00723163(12, 4, "bg0C.tim", local_7Cg);
        ((int *)this)[9] = (int)this->func_00723163(12, 4, "bg0D.tim", local_7Cg);
        ((int *)this)[10] = (int)this->func_00723163(12, 4, "bg0E.tim", local_7Cg);
        ((int *)this)[11] = (int)this->func_00723163(12, 4, "bg0F.tim", local_7Cg);
        ((int *)this)[12] = (int)this->func_00723163(12, 4, "bg0G.tim", local_7Cg);
        ((int *)this)[13] = (int)this->func_00723163(12, 4, "bg0H.tim", local_7Cg);
        for (local_80f = 0; local_80f < 8; local_80f++) {
            if (!((int *)this)[local_80f + 6]) {
                return 0;
            }
        }
    } else {
        for (local_84f = 0; local_84f < 8; local_84f++) {
            ((int *)this)[local_84f + 6] = 0;
        }
    }
    ((int *)this)[5] = (int)this->func_00723163(10, 4, 0, 0xc00);
    *(int *)this = (int)this->func_00723163(8, 0, 0, 0x4800);
    ((int *)this)[4] = (int)this->func_00723163(8, 0, 0, 0);
    ((int *)this)[14] = (int)this->func_00723163(12, 4, (char *)D_00947F50, 0);
    ((int *)this)[15] = (int)this->func_00723163(12, 0, (char *)D_00947F54, 0);
    D_00DC9C94 = this->func_00723163(12, 4, (char *)D_00947F58, 0);
    D_00DC9C90 = this->func_00723163(12, 4, (char *)D_00947F5C, 0);
    if (!((int *)this)[14]) {
        return 0;
    }
    if (!((int *)this)[15]) {
        return 0;
    }
    if (!D_00DC9C94) {
        return 0;
    }
    if (!D_00DC9C90) {
        return 0;
    }
    this->func_00723226();
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0072308C ff7 Object::func_0072308C */
void Object::func_0072308C(void)
{
    int local_4i;

    func_00670996((S_00428FFC_mC *)((int *)this)[1]);
    func_00670996((S_00428FFC_mC *)((int *)this)[2]);
    func_00670996((S_00428FFC_mC *)((int *)this)[3]);
    func_00670996((S_00428FFC_mC *)((int *)this)[4]);
    func_00670996((S_00428FFC_mC *)((int *)this)[5]);
    func_00670996((S_00428FFC_mC *)*(int *)this);
    if (D_00DC9C44 == 1) {
        for (local_4i = 0; local_4i < 8; local_4i++) {
            func_00670996((S_00428FFC_mC *)((int *)this)[local_4i + 6]);
        }
    }
    func_00670996((S_00428FFC_mC *)((int *)this)[14]);
    func_00670996((S_00428FFC_mC *)((int *)this)[15]);
    func_00670996(D_00DC9C94);
    func_00670996(D_00DC9C90);
}

/* @draft 0x00723163 ff7 Object::func_00723163 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *Object::func_00723163(int arg0, int arg1, char *arg2, int arg3)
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
    local_58f = func_00407802();
    if (arg1 != 4) {
        func_00673D79(arg1, (S_00673C7E_8 *)(int)local_7Cm);
    }
    local_74g = 0;
    local_38d = 1;
    local_34c = 10;
    local_30p = 0;
    if (arg3) {
        local_Cj |= arg3;
    }
    local_4i = func_00670A6F(1, arg0, (S_00673C7E_8 *)(int)local_7Cm, arg2, local_8h->f910);
    if (local_4i) {
        *(int *)((char *)local_4i + 52) |= 2;
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00723226 ff7 Object::func_00723226 */
void Object::func_00723226(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    D_00DC9CDC = (int)local_4i->f848;
    D_00DC9CB8 = (int)local_4i->f84C;
    D_00DC9CBC = 640 / (int)local_4i->f850;
    D_00DC9CB4 = 480 / (int)local_4i->f854;
}

/* @draft 0x00723280 ff7 Object::func_00723280 */
void Object::func_00723280(void)
{
    if (D_00917950->f6E) {
        if (D_00917950->f68) {
            D_00917950->f60 = timeGetTime();
            if (!D_00917950->f64) {
                D_00917950->f64 = D_00917950->f60;
            }
            D_00917950->f10 += D_00917950->f60 - D_00917950->f64;
            if (D_00917950->f10 > (int)D_005B8D7F) {
                D_00917950->f10 = (int)D_005B8D7F;
            }
            D_00917950->f64 = D_00917950->f60;
        }
        if (D_00917950->f0C & 1) {
            D_00917950->f6A = D_00917950->f15C * 150 / 0x800;
        }
    }
    this->func_007233C7(D_00917950->f10, 16, 48);
    this->func_0072373D(D_00917950->f6A, 519, 48);
    this->func_007247FF();
    if (D_00917950->f6C) {
        D_00917950->f64 = timeGetTime();
        if (D_00DC9C44 == 1) {
            this->func_00723821();
        }
    }
}

/* @draft 0x007233C7 ff7 Object::func_007233C7 */
void Object::func_007233C7(int arg0, s16 arg1, s16 arg2)
{
    int local_4i;

    local_4i = -1;
    if (D_00917950->f270 == 1) {
        this->func_00723645((u32 *)(int)&arg0, (S_007235AA_C *)D_00DC9C98);
        this->func_00725BB4(D_0094845C, arg1, arg2, local_4i, ((S_007233C7_m8 *)this)->f04);
        if (D_00DC9C44 == 1 || D_00917950->f7E) {
            this->func_007235AA(D_00947F60, (S_007235AA_C *)D_00DC9C98, 16);
            this->func_00725BB4(D_00947F60, arg1 + 72, arg2, local_4i, ((S_007233C7_m8 *)this)->f04);
        } else {
            this->func_00725BB4(D_00947F70, arg1 + 72, arg2, local_4i, ((S_007233C7_m8 *)this)->f04);
        }
        if (!D_00DC9C44) {
            if (D_00917950->f7E) {
                this->func_007234F3((u32 *)((int)D_00917950 + D_00917950->f7E * 4 + 16), arg1, arg2 + 30);
            } else {
                this->func_007234F3(0, arg1, arg2 + 30);
            }
        }
    }
}

/* @draft 0x007234F3 ff7 Object::func_007234F3 */
void Object::func_007234F3(u32 *arg0, s16 arg1, s16 arg2)
{
    int local_4i;

    local_4i = -1;
    this->func_00725BB4("BEST", arg1, arg2, local_4i, ((S_007234F3_m8 *)this)->f04);
    if (arg0 && *arg0) {
        this->func_00723645(arg0, (S_007235AA_C *)D_00DC9CC0);
        this->func_007235AA("00'00\"000", (S_007235AA_C *)D_00DC9CC0, 48);
        this->func_00725BB4("00'00\"000", arg1 + 72, arg2, local_4i, ((S_007234F3_m8 *)this)->f04);
    } else {
        this->func_00725BB4(D_00947F90, arg1 + 72, arg2, local_4i, ((S_007234F3_m8 *)this)->f04);
    }
}

/* @draft 0x007235AA ff7 Object::func_007235AA */
void Object::func_007235AA(char *arg0, S_007235AA_C *arg1, s8 arg2)
{
    *(u8 *)arg0 = arg1->f00 + arg2;
    *(u8 *)((char *)arg0 + 1) = arg1->f04 + arg2;
    *(u8 *)((char *)arg0 + 3) = arg1->f08 + arg2;
    *(u8 *)((char *)arg0 + 4) = arg1->f0C + arg2;
    *(u8 *)((char *)arg0 + 6) = arg1->f10 + arg2;
    *(u8 *)((char *)arg0 + 7) = arg1->f14 + arg2;
    if (!D_00DC9C44) {
        *(u8 *)((char *)arg0 + 8) = arg1->f18 + arg2;
    } else {
        *(u8 *)((char *)arg0 + 8) = 0;
    }
}

/* @draft 0x00723645 ff7 Object::func_00723645 */
void Object::func_00723645(u32 *arg0, S_007235AA_C *arg1)
{
    u32 local_Cb;
    u32 local_8;
    u32 local_4i;

    local_4i = *arg0 / 0xea60;
    arg1->f00 = local_4i / 10;
    arg1->f04 = local_4i - arg1->f00 * 10;
    local_Cb = (*arg0 - local_4i * 1000 * 60) / 1000;
    arg1->f08 = local_Cb / 10;
    arg1->f0C = local_Cb - arg1->f08 * 10;
    local_8 = *arg0 - local_4i * 1000 * 60 - local_Cb * 1000;
    arg1->f10 = local_8 / 100;
    arg1->f14 = (local_8 - arg1->f10 * 100) / 10;
    arg1->f18 = local_8 - arg1->f10 * 100 - arg1->f14 * 10;
}

/* @draft 0x0072373D ff7 Object::func_0072373D */
void Object::func_0072373D(u16 arg0, s16 arg1, s16 arg2)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g[1];
    int local_4i;

    local_8g[0] = D_00948468;
    local_4i = D_0094846C;
    local_10e = -1;
    local_14g = arg0 / 100;
    local_18 = (arg0 - local_14g * 100) / 10;
    local_Cg = arg0 - local_14g * 100 - local_18 * 10;
    if (D_00917950->f270 == 1) {
        if (local_14g) {
            *(u8 *)((char *)local_8g + 2) = local_14g + 16;
        }
        if (local_14g || local_18) {
            *(u8 *)((char *)local_8g + 3) = local_18 + 16;
        }
        *(u8 *)&local_4i = local_Cg + 16;
        this->func_00725BB4((char *)(int)local_8g, arg1 - 112, arg2, local_10e, ((S_0072373D_m1C *)this)->f04);
    }
}

/* @draft 0x0072380E ff7 Object::func_0072380E */
void Object::func_0072380E(void)
{
    this->func_007249BE();
}

/* @draft 0x00723821 ff7 Object::func_00723821 */
void Object::func_00723821(void)
{
    int local_8a;
    s16 local_4i;

    local_4i = D_00948500;
    if (D_00917950->f270 == 1) {
        local_8a = this->func_007247AC();
        this->func_00725BB4((char *)(int)&local_4i, 268, 229, local_8a, ((S_00723821_mC *)this)->f08);
        this->func_00723F54(128);
        this->func_007249BE();
    }
}

/* @draft 0x00723888 ff7 Object::func_00723888 */
void Object::func_00723888(s16 arg0, s16 arg1)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    S_00723888_m4 *local_4i;

    local_4i = (S_00723888_m4 *)(arg0 * 20 + (int)D_00947FE8);
    local_8f = local_4i->f00;
    local_Cf = local_4i->f02;
    if (D_00917950->f270 == 1) {
        local_14i = this->func_007247AC();
        for (local_10d = 0; local_10d < local_4i->f04; local_10d++, local_Cf += 32) {
            this->func_00725BB4((char *)local_4i->f10[local_10d], local_8f, local_Cf, local_10d == arg1 ? local_14i : -1, ((S_00723888_m18 *)this)->f08);
        }
        this->func_00725BB4(D_00948504, local_8f - 18, arg1 * 32 + local_4i->f02, local_14i, ((S_00723888_m18 *)this)->f08);
        this->func_00723A40(local_4i->f06, local_4i->f08, local_4i->f0A, local_4i->f0C);
    }
}

/* @draft 0x00723998 ff7 Object::func_00723998 */
void Object::func_00723998(s16 arg0)
{
    this->func_00723888(0, arg0);
}

/* @draft 0x007239B4 ff7 Object::func_007239B4 */
void Object::func_007239B4(s16 arg0)
{
    this->func_00723888(1, arg0);
}

/* @draft 0x007239D0 ff7 Object::func_007239D0 */
void Object::func_007239D0(s16 arg0)
{
    this->func_00723888(2, arg0);
}

/* @draft 0x007239EC ff7 Object::func_007239EC */
void Object::func_007239EC(s16 arg0)
{
    this->func_00723888(3, arg0);
}

/* @draft 0x00723A08 ff7 Object::func_00723A08 */
void Object::func_00723A08(s16 arg0)
{
    this->func_00723888(4, arg0);
}

/* @draft 0x00723A24 ff7 Object::func_00723A24 */
void Object::func_00723A24(s16 arg0)
{
    this->func_00723888(5, arg0);
}

/* @draft 0x00723A40 ff7 Object::func_00723A40 */
void Object::func_00723A40(int arg0, int arg1, int arg2, int arg3)
{
    S_00723A40_m14 *local_14i;
    S_00723A40_m10 *local_10d;
    S_00723A40_mC *local_Cf;
    S_00723A40_m8 *local_8f;
    u8 local_4i[4];

    func_0066DC3B(1, ((S_00723A40_m18 *)this)->f0C);
    local_8f = (S_00723A40_m8 *)((S_00723A40_m18 *)this)->f0C->f70;
    local_8f->f00 = (float)(arg0 / D_00DC9CBC) + (float)D_00DC9CDC;
    local_8f->f04 = (float)(arg1 / D_00DC9CB4) + (float)D_00DC9CB8;
    local_8f->f08 = 0;
    local_8f->f0C = 0x3f800000;
    local_8f->f10 = -1;
    local_8f->f14 = -0x1000000;
    local_8f->f18 = 0;
    local_8f->f1C = 0;
    local_Cf = (S_00723A40_mC *)((int)((S_00723A40_m18 *)this)->f0C->f70 + 32);
    local_Cf->f00 = (float)(arg0 / D_00DC9CBC) + (float)D_00DC9CDC;
    local_Cf->f04 = (float)((arg1 + arg3) / D_00DC9CB4) + (float)D_00DC9CB8;
    local_Cf->f08 = 0;
    local_Cf->f0C = 0x3f800000;
    local_Cf->f10 = -1;
    local_Cf->f14 = -0x1000000;
    local_Cf->f18 = 0;
    local_Cf->f1C = 0x3f800000;
    local_10d = (S_00723A40_m10 *)((int)((S_00723A40_m18 *)this)->f0C->f70 + 64);
    local_10d->f00 = (float)((arg0 + arg2) / D_00DC9CBC) + (float)D_00DC9CDC;
    local_10d->f04 = (float)(arg1 / D_00DC9CB4) + (float)D_00DC9CB8;
    local_10d->f08 = 0;
    local_10d->f0C = 0x3f800000;
    local_10d->f10 = -1;
    local_10d->f14 = -0x1000000;
    local_10d->f18 = 0x3f800000;
    local_10d->f1C = 0;
    local_14i = (S_00723A40_m14 *)((int)((S_00723A40_m18 *)this)->f0C->f70 + 96);
    local_14i->f00 = (float)((arg0 + arg2) / D_00DC9CBC) + (float)D_00DC9CDC;
    local_14i->f04 = (float)((arg1 + arg3) / D_00DC9CB4) + (float)D_00DC9CB8;
    local_14i->f08 = 0;
    local_14i->f0C = 0x3f800000;
    local_14i->f10 = -1;
    local_14i->f14 = -0x1000000;
    local_14i->f18 = 0x3f800000;
    local_14i->f1C = 0x3f800000;
    local_4i[0] = 0;
    local_4i[1] = 0;
    local_4i[2] = 0;
    local_4i[3] = 127;
    this->func_00723FCE((int *)(int)local_4i, arg0 + 4, arg1 + 2, arg2 - 8, arg3 - 4, ((S_00723A40_m18 *)this)->f10);
}

/* @draft 0x00723CB0 ff7 Object::func_00723CB0 */
void Object::func_00723CB0(void)
{
    int local_4Cm;
    int local_48g;
    S_00723CB0_m44 *local_44e;
    u8 local_40g;
    s16 local_3Ch;
    s16 local_38a;
    int local_34p;
    int local_30a[9];
    s16 local_Cj;
    s16 local_8h;
    S_00723CB0_m4 *local_4i;

    if (D_00917950->f270 == 1) {
        local_4i = (S_00723CB0_m4 *)(int)local_30a;
        local_8h = (int)(D_00DC9250 * 4096.0f / 6.28318530718);
        local_Cj = (int)(D_00DC9254 * 4096.0f / 6.28318530718);
        local_38a = local_8h;
        if (local_38a >= 0x800) {
            local_38a |= 0xf000;
        }
        local_34p = -(local_38a >> 2) - 64;
        if (D_00DC9C44 == 1) {
            local_38a = 0x400 - (local_Cj >> 2) & 0x3ff;
            local_40g = local_38a & 0xc0;
            local_3Ch = local_38a >> 8;
            local_38a = -((local_38a & 0x3f) + 160);
            while (1) {
                local_4i->f04 = 0x65000000;
                local_4i->f08 = local_34p << 16 | *(int *)&local_38a & 0xffff;
                local_4i->f0C = local_40g;
                local_4i->f10 = (int)D_00800040;
                this->func_00724206((S_00724206_8 *)local_4i, local_3Ch);
                local_38a += 64;
                if (local_38a >= 160) {
                    break;
                }
                local_40g += 64;
                if (!local_40g) {
                    local_3Ch = local_3Ch + 1 & 3;
                }
            }
        }
        local_34p += 96;
        if (!D_00DC9C44) {
            local_48g = 3;
            local_44e = (S_00723CB0_m44 *)D_00948598;
        } else {
            local_48g = 2;
            local_44e = (S_00723CB0_m44 *)D_009485A4;
        }
        for (; local_48g--; local_44e++) {
            local_4i->f0C = local_44e->f04;
            local_4i->f04 = local_4i->f0C;
            local_4i->f1C = local_44e->f08;
            local_4i->f14 = local_4i->f1C;
            local_4Cm = local_34p + local_44e->f00 << 16;
            local_4i->f08 = local_4Cm | 0xff60;
            local_4i->f10 = local_4Cm | 0xa0;
            local_4Cm += local_44e->f02 << 16;
            local_4i->f18 = local_4Cm | 0xff60;
            local_4i->f20 = local_4Cm | 0xa0;
            this->func_007244DF((S_007244DF_8 *)local_4i);
        }
        this->func_0072491A();
    }
}

/* @draft 0x00723F13 ff7 Object::func_00723F13 */
void Object::func_00723F13(u8 arg0)
{
    u8 local_4i[4];

    local_4i[0] = 255;
    local_4i[1] = 255;
    local_4i[2] = 255;
    local_4i[3] = arg0;
    this->func_00723FCE((int *)(int)local_4i, 0, 0, 640, 480, (S_00428FFC_mC *)*(int *)this);
}

/* @draft 0x00723F54 ff7 Object::func_00723F54 */
void Object::func_00723F54(u8 arg0)
{
    u8 local_4i[4];

    local_4i[0] = 0;
    local_4i[1] = 0;
    local_4i[2] = 0;
    local_4i[3] = arg0;
    this->func_00723FCE((int *)(int)local_4i, 0, 0, 640, 480, (S_00428FFC_mC *)*(int *)this);
}

/* @draft 0x00723F95 ff7 Object::func_00723F95 */
void Object::func_00723F95(int arg0)
{
    int local_4i[1];

    local_4i[0] = arg0;
    *(u8 *)((char *)local_4i + 3) = 255;
    this->func_00723FCE((int *)(int)local_4i, 0, 0, 640, 480, (S_00428FFC_mC *)*(int *)this);
}

/* @draft 0x00723FCE ff7 Object::func_00723FCE */
void Object::func_00723FCE(int *arg0, int arg1, int arg2, int arg3, int arg4, S_00428FFC_mC *arg5)
{
    S_00723FCE_m10 *local_10i;
    S_00723FCE_mC *local_Cd;
    S_00723FCE_m8 *local_8e;
    S_00723FCE_m4 *local_4i;

    if (D_00917950->f270 == 1) {
        func_0066DC3B(1, arg5);
        local_4i = (S_00723FCE_m4 *)arg5->f70;
        local_4i->f00 = (float)(arg1 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_4i->f04 = (float)(arg2 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_4i->f08 = 0;
        local_4i->f0C = 0x3f800000;
        local_4i->f10 = *arg0;
        local_4i->f14 = -0x1000000;
        local_4i->f18 = 0;
        local_4i->f1C = 0;
        local_8e = (S_00723FCE_m8 *)((int)arg5->f70 + 32);
        local_8e->f00 = (float)(arg1 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_8e->f04 = (float)((arg2 + arg4) / D_00DC9CB4) + (float)D_00DC9CB8;
        local_8e->f08 = 0;
        local_8e->f0C = 0x3f800000;
        local_8e->f10 = *arg0;
        local_8e->f14 = -0x1000000;
        local_8e->f18 = 0;
        local_8e->f1C = 0x3f800000;
        local_Cd = (S_00723FCE_mC *)((int)arg5->f70 + 64);
        local_Cd->f00 = (float)((arg1 + arg3) / D_00DC9CBC) + (float)D_00DC9CDC;
        local_Cd->f04 = (float)(arg2 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_Cd->f08 = 0;
        local_Cd->f0C = 0x3f800000;
        local_Cd->f10 = *arg0;
        local_Cd->f14 = -0x1000000;
        local_Cd->f18 = 0x3f800000;
        local_Cd->f1C = 0;
        local_10i = (S_00723FCE_m10 *)((int)arg5->f70 + 96);
        local_10i->f00 = (float)((arg1 + arg3) / D_00DC9CBC) + (float)D_00DC9CDC;
        local_10i->f04 = (float)((arg2 + arg4) / D_00DC9CB4) + (float)D_00DC9CB8;
        local_10i->f08 = 0;
        local_10i->f0C = 0x3f800000;
        local_10i->f10 = *arg0;
        local_10i->f14 = -0x1000000;
        local_10i->f18 = 0x3f800000;
        local_10i->f1C = 0x3f800000;
    }
}

/* @draft 0x00724206 ff7 Object::func_00724206 */
void Object::func_00724206(S_00724206_8 *arg0, int arg1)
{
    S_00724206_m30 *local_30k;
    S_00724206_m2C *local_2Ck;
    S_00724206_m28 *local_28i;
    S_00724206_m24 *local_24g;
    S_00724206_m20 *local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_20d = (S_00724206_m20 *)D_00948060;
    local_Cj = -1;
    local_8h = arg0->f0C / 128 + arg1 * 2;
    local_10a = arg0->f0C / 64;
    if (local_10a & 1) {
        local_20d = (S_00724206_m20 *)D_00948080;
    }
    func_0066DC3B(1, (S_00428FFC_mC *)((int *)this)[local_8h + 6]);
    local_14p = arg0->f08 * 2 + 320;
    local_18c = arg0->f0A * 2 + 240;
    local_4i = arg0->f10 * 2;
    local_1Ch = arg0->f12 * 2;
    local_24g = (S_00724206_m24 *)*(int *)((char *)((int *)this)[local_8h + 6] + 112);
    local_24g->f00 = (float)(local_14p / D_00DC9CBC) + (float)D_00DC9CDC;
    local_24g->f04 = (float)(local_18c / D_00DC9CB4) + (float)D_00DC9CB8;
    local_24g->f08 = 0x3f7ff972;
    local_24g->f0C = 0x3f800000;
    local_24g->f10 = local_Cj;
    local_24g->f14 = -0x1000000;
    local_24g->f18 = local_20d->f00;
    local_24g->f1C = local_20d->f04;
    local_28i = (S_00724206_m28 *)(*(int *)((char *)((int *)this)[local_8h + 6] + 112) + 32);
    local_28i->f00 = (float)(local_14p / D_00DC9CBC) + (float)D_00DC9CDC;
    local_28i->f04 = (float)((local_18c + local_1Ch) / D_00DC9CB4) + (float)D_00DC9CB8;
    local_28i->f08 = 0x3f7ff972;
    local_28i->f0C = 0x3f800000;
    local_28i->f10 = local_Cj;
    local_28i->f14 = -0x1000000;
    local_28i->f18 = local_20d->f08;
    local_28i->f1C = local_20d->f0C;
    local_2Ck = (S_00724206_m2C *)(*(int *)((char *)((int *)this)[local_8h + 6] + 112) + 64);
    local_2Ck->f00 = (float)((local_14p + local_4i) / D_00DC9CBC) + (float)D_00DC9CDC;
    local_2Ck->f04 = (float)(local_18c / D_00DC9CB4) + (float)D_00DC9CB8;
    local_2Ck->f08 = 0x3f7ff972;
    local_2Ck->f0C = 0x3f800000;
    local_2Ck->f10 = local_Cj;
    local_2Ck->f14 = -0x1000000;
    local_2Ck->f18 = local_20d->f10;
    local_2Ck->f1C = local_20d->f14;
    local_30k = (S_00724206_m30 *)(*(int *)((char *)((int *)this)[local_8h + 6] + 112) + 96);
    local_30k->f00 = (float)((local_14p + local_4i) / D_00DC9CBC) + (float)D_00DC9CDC;
    local_30k->f04 = (float)((local_18c + local_1Ch) / D_00DC9CB4) + (float)D_00DC9CB8;
    local_30k->f08 = 0x3f7ff972;
    local_30k->f0C = 0x3f800000;
    local_30k->f10 = local_Cj;
    local_30k->f14 = -0x1000000;
    local_30k->f18 = local_20d->f18;
    local_30k->f1C = local_20d->f1C;
}

/* @draft 0x007244DF ff7 Object::func_007244DF */
void Object::func_007244DF(S_007244DF_8 *arg0)
{
    S_007244DF_m10 *local_10i;
    S_007244DF_mC *local_Cd;
    S_007244DF_m8 *local_8e;
    S_007244DF_m4 *local_4i;

    func_0066DC3B(1, ((S_007244DF_m14 *)this)->f14);
    local_4i = (S_007244DF_m4 *)((S_007244DF_m14 *)this)->f14->f70;
    local_4i->f00 = (float)D_00DC9CDC + 0.0f;
    local_4i->f04 = (float)((arg0->f0A * 2 + 240) / D_00DC9CB4) + (float)D_00DC9CB8;
    local_4i->f08 = 0x3f7fff58;
    local_4i->f0C = 0x3f800000;
    local_4i->f10 = arg0->f04 << 16 | ~0xffffff | arg0->f05 * 256 | arg0->f06;
    local_4i->f14 = -0x1000000;
    local_4i->f18 = 0;
    local_4i->f1C = 0;
    local_8e = (S_007244DF_m8 *)((int)((S_007244DF_m14 *)this)->f14->f70 + 32);
    local_8e->f00 = (float)D_00DC9CDC + 0.0f;
    local_8e->f04 = (float)((arg0->f1A * 2 + 240) / D_00DC9CB4) + (float)D_00DC9CB8;
    local_8e->f08 = 0x3f7fff58;
    local_8e->f0C = 0x3f800000;
    local_8e->f10 = arg0->f14 << 16 | ~0xffffff | arg0->f15 * 256 | arg0->f16;
    local_8e->f14 = -0x1000000;
    local_8e->f18 = 0;
    local_8e->f1C = 0;
    local_Cd = (S_007244DF_mC *)((int)((S_007244DF_m14 *)this)->f14->f70 + 64);
    local_Cd->f00 = (float)(640 / D_00DC9CBC) + (float)D_00DC9CDC;
    local_Cd->f04 = (float)((arg0->f12 * 2 + 240) / D_00DC9CB4) + (float)D_00DC9CB8;
    local_Cd->f08 = 0x3f7fff58;
    local_Cd->f0C = 0x3f800000;
    local_Cd->f10 = arg0->f0C << 16 | ~0xffffff | arg0->f0D * 256 | arg0->f0E;
    local_Cd->f14 = -0x1000000;
    local_Cd->f18 = 0;
    local_Cd->f1C = 0;
    local_10i = (S_007244DF_m10 *)((int)((S_007244DF_m14 *)this)->f14->f70 + 96);
    local_10i->f00 = (float)(640 / D_00DC9CBC) + (float)D_00DC9CDC;
    local_10i->f04 = (float)((arg0->f22 * 2 + 240) / D_00DC9CB4) + (float)D_00DC9CB8;
    local_10i->f08 = 0x3f7fff58;
    local_10i->f0C = 0x3f800000;
    local_10i->f10 = arg0->f1C << 16 | ~0xffffff | arg0->f1D * 256 | arg0->f1E;
    local_10i->f14 = -0x1000000;
    local_10i->f18 = 0;
    local_10i->f1C = 0;
}

/* @draft 0x007247AC ff7 Object::func_007247AC */
int Object::func_007247AC(void)
{
    int local_4i;

    local_4i = D_00917950->f0C & 0xf;
    if (local_4i >= 8) {
        local_4i = 15 - local_4i;
    }
    local_4i = local_4i * 16 + 143;
    return local_4i << 16 | ~0xffffff | local_4i * 256 | local_4i;
}

/* @draft 0x007247FF ff7 Object::func_007247FF */
void Object::func_007247FF(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0066070A(2, 0, local_4i);
    func_0066E00A(((S_007247FF_m8 *)this)->f04, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_007247FF_m8 *)this)->f04);
    func_0066E00A(D_00DC9C94, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DC9C94);
    func_0066E00A(D_00DC9C90, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DC9C90);
    func_0066E00A(((S_007247FF_m8 *)this)->f38, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_007247FF_m8 *)this)->f38);
    func_00660965(1, local_4i);
    func_0066E00A(((S_007247FF_m8 *)this)->f3C, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_007247FF_m8 *)this)->f3C);
    func_0066E00A(((S_007247FF_m8 *)this)->f00, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_007247FF_m8 *)this)->f00);
    func_00660965(0, local_4i);
    func_0066070A(2, 1, local_4i);
}

/* @draft 0x0072491A ff7 Object::func_0072491A */
void Object::func_0072491A(void)
{
    int local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0066070A(2, 0, local_4i);
    func_0066E00A((S_00428FFC_mC *)((int *)this)[5], local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((int *)this)[5]);
    if (D_00DC9C44 == 1) {
        for (local_8a = 0; local_8a < 8; local_8a++) {
            func_0066E00A((S_00428FFC_mC *)((int *)this)[local_8a + 6], local_4i);
            func_0066DFF5((S_0066EFC8_8 *)((int *)this)[local_8a + 6]);
        }
    }
    func_0066070A(2, 1, local_4i);
}

/* @draft 0x007249BE ff7 Object::func_007249BE */
void Object::func_007249BE(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0066070A(2, 0, local_4i);
    func_00660965(1, local_4i);
    if (!D_00DC9C44) {
        func_0066E00A(((S_007249BE_m8 *)this)->f10, local_4i);
        func_0066DFF5((S_0066EFC8_8 *)((S_007249BE_m8 *)this)->f10);
    } else {
        func_0066E00A(((S_007249BE_m8 *)this)->f00, local_4i);
        func_0066DFF5((S_0066EFC8_8 *)((S_007249BE_m8 *)this)->f00);
    }
    func_00660965(0, local_4i);
    func_0066E00A(((S_007249BE_m8 *)this)->f0C, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_007249BE_m8 *)this)->f0C);
    func_0066E00A(((S_007249BE_m8 *)this)->f08, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_007249BE_m8 *)this)->f08);
    func_0066070A(2, 1, local_4i);
}

/* @draft 0x00724AA0 ff7 Object::func_00724AA0 */
void Object::func_00724AA0(void)
{
    S_00724AA0_m14 *local_14i;
    S_00724AA0_m10 *local_10d;
    S_00724AA0_mC *local_Cf;
    S_00724AA0_m8 *local_8f;
    int local_4i;

    if (D_00917950->f270 == 1) {
        local_4i = this->func_007247AC() & ~0x2f000000;
        func_0066DC3B(1, ((S_00724AA0_m18 *)this)->f3C);
        local_8f = (S_00724AA0_m8 *)((S_00724AA0_m18 *)this)->f3C->f70;
        local_8f->f00 = (float)(140 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_8f->f04 = (float)(124 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_8f->f08 = 0;
        local_8f->f0C = 0x3f800000;
        local_8f->f10 = local_4i;
        local_8f->f14 = -0x1000000;
        local_8f->f18 = 0;
        local_8f->f1C = 0;
        local_Cf = (S_00724AA0_mC *)((int)((S_00724AA0_m18 *)this)->f3C->f70 + 32);
        local_Cf->f00 = (float)(140 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_Cf->f04 = (float)(196 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_Cf->f08 = 0;
        local_Cf->f0C = 0x3f800000;
        local_Cf->f10 = local_4i;
        local_Cf->f14 = -0x1000000;
        local_Cf->f18 = 0;
        local_Cf->f1C = 0x3f100000;
        local_10d = (S_00724AA0_m10 *)((int)((S_00724AA0_m18 *)this)->f3C->f70 + 64);
        local_10d->f00 = (float)(500 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_10d->f04 = (float)(124 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_10d->f08 = 0;
        local_10d->f0C = 0x3f800000;
        local_10d->f10 = local_4i;
        local_10d->f14 = -0x1000000;
        local_10d->f18 = 0x3f340000;
        local_10d->f1C = 0;
        local_14i = (S_00724AA0_m14 *)((int)((S_00724AA0_m18 *)this)->f3C->f70 + 96);
        local_14i->f00 = (float)(500 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_14i->f04 = (float)(196 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_14i->f08 = 0;
        local_14i->f0C = 0x3f800000;
        local_14i->f10 = local_4i;
        local_14i->f14 = -0x1000000;
        local_14i->f18 = 0x3f340000;
        local_14i->f1C = 0x3f100000;
    }
}

/* @draft 0x00724CF1 ff7 Object::func_00724CF1 */
void Object::func_00724CF1(void)
{
    S_00724CF1_m14 *local_14i;
    S_00724CF1_m10 *local_10d;
    S_00724CF1_mC *local_Cf;
    S_00724CF1_m8 *local_8f;
    int local_4i;

    if (D_00917950->f270 == 1) {
        local_4i = this->func_007247AC() & ~0x2f000000;
        func_0066DC3B(1, ((S_00724CF1_m18 *)this)->f38);
        local_8f = (S_00724CF1_m8 *)((S_00724CF1_m18 *)this)->f38->f70;
        local_8f->f00 = (float)(90 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_8f->f04 = (float)(134 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_8f->f08 = 0;
        local_8f->f0C = 0x3f800000;
        local_8f->f10 = local_4i;
        local_8f->f14 = -0x1000000;
        local_8f->f18 = 0;
        local_8f->f1C = 0x3eca5295;
        local_Cf = (S_00724CF1_mC *)((int)((S_00724CF1_m18 *)this)->f38->f70 + 32);
        local_Cf->f00 = (float)(90 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_Cf->f04 = (float)(284 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_Cf->f08 = 0;
        local_Cf->f0C = 0x3f800000;
        local_Cf->f10 = local_4i;
        local_Cf->f14 = -0x1000000;
        local_Cf->f18 = 0;
        local_Cf->f1C = 0x3f800000;
        local_10d = (S_00724CF1_m10 *)((int)((S_00724CF1_m18 *)this)->f38->f70 + 64);
        local_10d->f00 = (float)(550 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_10d->f04 = (float)(134 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_10d->f08 = 0;
        local_10d->f0C = 0x3f800000;
        local_10d->f10 = local_4i;
        local_10d->f14 = -0x1000000;
        local_10d->f18 = 0x3f800000;
        local_10d->f1C = 0x3eca5295;
        local_14i = (S_00724CF1_m14 *)((int)((S_00724CF1_m18 *)this)->f38->f70 + 96);
        local_14i->f00 = (float)(550 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_14i->f04 = (float)(284 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_14i->f08 = 0;
        local_14i->f0C = 0x3f800000;
        local_14i->f10 = local_4i;
        local_14i->f14 = -0x1000000;
        local_14i->f18 = 0x3f800000;
        local_14i->f1C = 0x3f800000;
    }
}

/* @draft 0x00724F42 ff7 Object::func_00724F42 */
void Object::func_00724F42(void)
{
    S_00724F42_m14 *local_14i;
    S_00724F42_m10 *local_10d;
    S_00724F42_mC *local_Cf;
    S_00724F42_m8 *local_8f;
    int local_4i;

    if (D_00917950->f270 == 1) {
        local_4i = this->func_007247AC() & ~0x2f000000;
        func_0066DC3B(1, ((S_00724F42_m18 *)this)->f38);
        local_8f = (S_00724F42_m8 *)((S_00724F42_m18 *)this)->f38->f70;
        local_8f->f00 = (float)(132 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_8f->f04 = (float)(128 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_8f->f08 = 0;
        local_8f->f0C = 0x3f800000;
        local_8f->f10 = local_4i;
        local_8f->f14 = -0x1000000;
        local_8f->f18 = 0;
        local_8f->f1C = 0;
        local_Cf = (S_00724F42_mC *)((int)((S_00724F42_m18 *)this)->f38->f70 + 32);
        local_Cf->f00 = (float)(132 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_Cf->f04 = (float)(226 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_Cf->f08 = 0;
        local_Cf->f0C = 0x3f800000;
        local_Cf->f10 = local_4i;
        local_Cf->f14 = -0x1000000;
        local_Cf->f18 = 0;
        local_Cf->f1C = 0x3eca5295;
        local_10d = (S_00724F42_m10 *)((int)((S_00724F42_m18 *)this)->f38->f70 + 64);
        local_10d->f00 = (float)(508 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_10d->f04 = (float)(128 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_10d->f08 = 0;
        local_10d->f0C = 0x3f800000;
        local_10d->f10 = local_4i;
        local_10d->f14 = -0x1000000;
        local_10d->f18 = 0x3f51408e;
        local_10d->f1C = 0;
        local_14i = (S_00724F42_m14 *)((int)((S_00724F42_m18 *)this)->f38->f70 + 96);
        local_14i->f00 = (float)(508 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_14i->f04 = (float)(226 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_14i->f08 = 0;
        local_14i->f0C = 0x3f800000;
        local_14i->f10 = local_4i;
        local_14i->f14 = -0x1000000;
        local_14i->f18 = 0x3f51408e;
        local_14i->f1C = 0x3eca5295;
    }
}

/* @draft 0x00725193 ff7 Object::func_00725193 */
void Object::func_00725193(int arg0)
{
    S_00725193_m18 *local_18;
    S_00725193_m14 *local_14g;
    S_00725193_m10 *local_10e;
    S_00725193_mC *local_Cg;
    S_00725193_m8 *local_8g;
    int local_4i;

    local_4i = -1;
    if (D_00917950->f270 == 1 && arg0 < 12) {
        local_8g = (S_00725193_m8 *)(arg0 * 36 + (int)D_00947DA0);
        func_0066DC3B(1, (S_00428FFC_mC *)*local_8g->f20);
        local_Cg = (S_00725193_mC *)*(int *)((char *)*local_8g->f20 + 112);
        local_Cg->f00 = (float)(local_8g->f00 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_Cg->f04 = (float)(local_8g->f04 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_Cg->f08 = 0;
        local_Cg->f0C = 0x3f800000;
        local_Cg->f10 = local_4i;
        local_Cg->f14 = -0x1000000;
        local_Cg->f18 = local_8g->f10;
        local_Cg->f1C = local_8g->f14;
        local_10e = (S_00725193_m10 *)(*(int *)((char *)*local_8g->f20 + 112) + 32);
        local_10e->f00 = (float)(local_8g->f00 / D_00DC9CBC) + (float)D_00DC9CDC;
        local_10e->f04 = (float)((local_8g->f04 + local_8g->f0C) / D_00DC9CB4) + (float)D_00DC9CB8;
        local_10e->f08 = 0;
        local_10e->f0C = 0x3f800000;
        local_10e->f10 = local_4i;
        local_10e->f14 = -0x1000000;
        local_10e->f18 = local_8g->f10;
        local_10e->f1C = local_8g->f1C;
        local_14g = (S_00725193_m14 *)(*(int *)((char *)*local_8g->f20 + 112) + 64);
        local_14g->f00 = (float)((local_8g->f00 + local_8g->f08) / D_00DC9CBC) + (float)D_00DC9CDC;
        local_14g->f04 = (float)(local_8g->f04 / D_00DC9CB4) + (float)D_00DC9CB8;
        local_14g->f08 = 0;
        local_14g->f0C = 0x3f800000;
        local_14g->f10 = local_4i;
        local_14g->f14 = -0x1000000;
        local_14g->f18 = local_8g->f18;
        local_14g->f1C = local_8g->f14;
        local_18 = (S_00725193_m18 *)(*(int *)((char *)*local_8g->f20 + 112) + 96);
        local_18->f00 = (float)((local_8g->f00 + local_8g->f08) / D_00DC9CBC) + (float)D_00DC9CDC;
        local_18->f04 = (float)((local_8g->f04 + local_8g->f0C) / D_00DC9CB4) + (float)D_00DC9CB8;
        local_18->f08 = 0;
        local_18->f0C = 0x3f800000;
        local_18->f10 = local_4i;
        local_18->f14 = -0x1000000;
        local_18->f18 = local_8g->f18;
        local_18->f1C = local_8g->f1C;
    }
}

/* @draft 0x0072542C ff7 Object::func_0072542C */
void Object::func_0072542C(P_00A21A58 *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    if (D_00917950->f270 == 1) {
        local_8a = arg1 * 16;
        if (local_8a > 256) {
            local_8a = 256;
        }
        if (local_8a) {
            this->func_00723A40(320 - (local_8a >> 4) * 11, 200 - (local_8a >> 4) * 6, (local_8a >> 4) * 22, (local_8a >> 4) * 12);
        }
        if (arg1 >= 16) {
            arg0->f00 = (arg1 - 16 >> 4) + 1;
            if (arg0->f00 > 5) {
                arg0->f00 = 5;
            }
            for (arg0->f04 = 0; arg0->f04 < arg0->f00; arg0->f04++) {
                switch (arg0->f04) {
                case 0:
                    this->func_00725BB4((char *)D_009480A0[arg0->f04], 170, 124, -1, ((S_0072542C_mC *)this)->f08);
                    this->func_0072578E(D_00917950->f72, 344, 124, -1);
                    this->func_00725BB4((char *)D_009480B8[arg0->f04], 360, 124, -1, ((S_0072542C_mC *)this)->f08);
                    break;
                case 1:
                    this->func_00725BB4((char *)D_009480A0[arg0->f04], 170, 154, -1, ((S_0072542C_mC *)this)->f08);
                    this->func_0072578E(D_00917950->f74, 344, 154, -1);
                    this->func_00725BB4((char *)D_009480B8[arg0->f04], 360, 154, -1, ((S_0072542C_mC *)this)->f08);
                    break;
                case 2:
                    this->func_00725BB4((char *)D_009480A0[arg0->f04], 170, 184, -1, ((S_0072542C_mC *)this)->f08);
                    this->func_0072578E(D_00917950->f76, 344, 184, -1);
                    this->func_00725BB4((char *)D_009480B8[arg0->f04], 360, 184, -1, ((S_0072542C_mC *)this)->f08);
                    break;
                case 3:
                    local_4i = this->func_007247AC();
                    this->func_00725BB4((char *)D_009480A0[arg0->f04], 170, 224, local_4i, ((S_0072542C_mC *)this)->f08);
                    this->func_0072578E(D_00917950->f78, 344, 224, local_4i);
                    this->func_00725BB4((char *)D_009480B8[arg0->f04], 360, 224, local_4i, ((S_0072542C_mC *)this)->f08);
                    break;
                case 4:
                    this->func_00725BB4((char *)D_009480A0[arg0->f04], 170, 254, -1, ((S_0072542C_mC *)this)->f08);
                    this->func_0072578E(*(u8 *)((char *)D_00917950 + D_00917950->f7E + 31), 344, 254, -1);
                    this->func_00725BB4((char *)D_009480B8[arg0->f04], 360, 254, -1, ((S_0072542C_mC *)this)->f08);
                }
            }
        }
    }
}

/* @draft 0x0072578E ff7 Object::func_0072578E */
void Object::func_0072578E(u16 arg0, s16 arg1, s16 arg2, int arg3)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i[1];

    local_4i[0] = D_00948568;
    local_Cd = arg0 / 100;
    local_10i = (arg0 - local_Cd * 100) / 10;
    local_8e = arg0 - local_Cd * 100 - local_10i * 10;
    if (local_Cd) {
        *(u8 *)local_4i = local_Cd + 48;
    }
    if (local_Cd || local_10i) {
        *(u8 *)((char *)local_4i + 1) = local_10i + 48;
    }
    *(u8 *)((char *)local_4i + 2) = local_8e + 48;
    this->func_00725BB4((char *)(int)local_4i, arg1 - 28, arg2, arg3, ((S_0072578E_m14 *)this)->f08);
}

/* @draft 0x00725840 ff7 Object::func_00725840 */
void Object::func_00725840(int arg0, int arg1, int arg2)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_14e = -1;
    local_10c = -1;
    local_Ch = -1;
    local_8g = -1;
    local_4i = -1;
    if (D_00917950->f270 == 1) {
        local_1Cl = arg2 * 16;
        if (local_1Cl > 256) {
            local_1Cl = 256;
        }
        if (local_1Cl) {
            this->func_00723A40(320 - (local_1Cl >> 4) * 8, 200 - (local_1Cl >> 4) * 6, (local_1Cl >> 4) * 16, (local_1Cl >> 4) * 12);
        }
        local_18g = arg2 - 16 >> 2;
        if (local_18g > 5) {
            local_18g = 5;
        }
        if (local_18g > 0) {
            D_009480D7 = arg0 + 65;
            this->func_00725BB4("COURSE A RECORD", 216, 120, -1, ((S_00725840_m24 *)this)->f08);
            if (arg1 <= 4) {
                *(int *)((char *)&local_14e + arg1 * 4) = this->func_007247AC();
            }
            for (local_20k = 0; local_20k < local_18g; local_20k++) {
                switch (local_20k) {
                case 0:
                    this->func_00725BB4((char *)D_00948100[local_20k], 220, 150, local_14e, ((S_00725840_m24 *)this)->f08);
                    this->func_00725B2E((u32 *)((int)D_00917950 + arg0 * 20 + 36), 284, 150, local_14e);
                    break;
                case 1:
                    this->func_00725BB4((char *)D_00948100[local_20k], 220, 178, local_10c, ((S_00725840_m24 *)this)->f08);
                    this->func_00725B2E((u32 *)((int)D_00917950 + arg0 * 20 + 40), 284, 178, local_10c);
                    break;
                case 2:
                    this->func_00725BB4((char *)D_00948100[local_20k], 220, 206, local_Ch, ((S_00725840_m24 *)this)->f08);
                    this->func_00725B2E((u32 *)((int)D_00917950 + arg0 * 20 + 44), 284, 206, local_Ch);
                    break;
                case 3:
                    this->func_00725BB4((char *)D_00948100[local_20k], 220, 234, local_8g, ((S_00725840_m24 *)this)->f08);
                    this->func_00725B2E((u32 *)((int)D_00917950 + arg0 * 20 + 48), 284, 234, local_8g);
                    break;
                case 4:
                    this->func_00725BB4((char *)D_00948100[local_20k], 220, 262, local_4i, ((S_00725840_m24 *)this)->f08);
                    this->func_00725B2E((u32 *)((int)D_00917950 + arg0 * 20 + 52), 284, 262, local_4i);
                }
            }
        }
    }
}

/* @draft 0x00725B2E ff7 Object::func_00725B2E */
void Object::func_00725B2E(u32 *arg0, s16 arg1, s16 arg2, int arg3)
{
    int local_20e[7];
    S_007235AA_C *local_4i;

    local_4i = (S_007235AA_C *)(int)local_20e;
    this->func_00723645(arg0, local_4i);
    if (*arg0) {
        this->func_007235AA("00'00\"000", local_4i, 48);
        this->func_00725BB4("00'00\"000", arg1, arg2, arg3, ((S_00725B2E_m24 *)this)->f08);
    } else {
        this->func_00725BB4(D_00947F90, arg1, arg2, arg3, ((S_00725B2E_m24 *)this)->f08);
    }
}

/* WHAT IT DOES: Draws a line of text on the screen.
 * HOW: Every letter takes 8 bytes of D_00948118: its place in the picture, its size and its step. A blank
 *      is 14 wide. The letters 40 to 43 are the accents and go over the letter before them.
 * Entry: arg0 = the text; arg1, arg2 = x, y; arg3 = the colour; arg4 = the picture with the letters
 * Exit: four corners are written for each letter */
/* @implements 0x00725BB4 ff7 Object::func_00725BB4 */
void Object::func_00725BB4(char *arg0, int arg1, int arg2, int arg3, S_00428FFC_mC *arg4)
{
    S_00725BB4_m30 *local_30k;
    S_00725BB4_m2C *local_2Ck;
    S_00725BB4_m28 *local_28i;
    S_00725BB4_m24 *local_24g;
    u32 local_20d;
    u32 local_1Ch;
    S_00725BB4_m18 *local_18c;
    float local_14p;
    u8 local_10a;
    float local_Cj;
    float local_8h;
    float local_4i;

    if (!arg4) {
        return;
    }
    while (local_10a = *(u8 *)arg0++) {
        if (local_10a == 32) {
            arg1 += 14;
            continue;
        }
        if (local_10a >= 40 && local_10a <= 43) {
            local_1Ch = arg1 - ((local_18c->f04 & 0xff) >> 1) - 4;
            local_20d = arg2 - 6;
            local_18c = (S_00725BB4_m18 *)&((int *)D_00948118)[(local_10a - 16) * 2];
        } else {
            local_1Ch = arg1;
            local_20d = arg2;
            local_18c = (S_00725BB4_m18 *)&((int *)D_00948118)[(local_10a - 16) * 2];
            arg1 = arg1 + (local_18c->f04 & 0xff) + (-2);
        }
        if (func_0066DC3B(1, arg4)) {
            local_8h = (float)(local_18c->f00 & 0xff) / 256.0f;
            local_Cj = (float)((local_18c->f00 & 0xff) + (local_18c->f04 & 0xffff)) / 256.0f;
            local_4i = (float)(local_18c->f00 >> 8) / 256.0f;
            local_14p = (float)((local_18c->f00 >> 8) + (local_18c->f04 >> 16)) / 256.0f;
            local_24g = (S_00725BB4_m24 *)arg4->f70;
            local_24g->f00 = (float)(local_1Ch / D_00DC9CBC) + (float)D_00DC9CDC;
            local_24g->f04 = (float)(local_20d / D_00DC9CB4) + (float)D_00DC9CB8;
            local_24g->f08 = 0;
            local_24g->f0C = 0x3f800000;
            local_24g->f10 = arg3;
            local_24g->f14 = -0x1000000;
            local_24g->f18 = *(int *)&local_8h;
            local_24g->f1C = *(int *)&local_4i;
            local_28i = (S_00725BB4_m28 *)((int)arg4->f70 + 32);
            local_28i->f00 = (float)(local_1Ch / D_00DC9CBC) + (float)D_00DC9CDC;
            local_28i->f04 = (float)((local_20d + (local_18c->f04 >> 16)) / D_00DC9CB4) + (float)D_00DC9CB8;
            local_28i->f08 = 0;
            local_28i->f0C = 0x3f800000;
            local_28i->f10 = arg3;
            local_28i->f14 = -0x1000000;
            local_28i->f18 = *(int *)&local_8h;
            local_28i->f1C = *(int *)&local_14p;
            local_2Ck = (S_00725BB4_m2C *)((int)arg4->f70 + 64);
            local_2Ck->f00 = (float)((local_1Ch + (local_18c->f04 & 0xffff)) / D_00DC9CBC) + (float)D_00DC9CDC;
            local_2Ck->f04 = (float)(local_20d / D_00DC9CB4) + (float)D_00DC9CB8;
            local_2Ck->f08 = 0;
            local_2Ck->f0C = 0x3f800000;
            local_2Ck->f10 = arg3;
            local_2Ck->f14 = -0x1000000;
            local_2Ck->f18 = *(int *)&local_Cj;
            local_2Ck->f1C = *(int *)&local_4i;
            local_30k = (S_00725BB4_m30 *)((int)arg4->f70 + 96);
            local_30k->f00 = (float)((local_1Ch + (local_18c->f04 & 0xffff)) / D_00DC9CBC) + (float)D_00DC9CDC;
            local_30k->f04 = (float)((local_20d + (local_18c->f04 >> 16)) / D_00DC9CB4) + (float)D_00DC9CB8;
            local_30k->f08 = 0;
            local_30k->f0C = 0x3f800000;
            local_30k->f10 = arg3;
            local_30k->f14 = -0x1000000;
            local_30k->f18 = *(int *)&local_Cj;
            local_30k->f1C = *(int *)&local_14p;
        }
    }
}
