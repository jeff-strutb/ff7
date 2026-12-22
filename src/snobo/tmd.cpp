/* @flags /Od /Ob1 */
#include "game.h"

/* A colour made from the number a model holds. */
struct C_00729500 {
    int value;

    C_00729500(int colour);
};

/* The part of the drawer that fades a colour with its depth. */
struct Fader {
    int func_00728993(C_00729500 colour, float depth, int mode);
};

/* A model's colour with red and blue changed over, as the screen wants it. */
inline u32 SwapColour(u32 c)
{
    return (c & 0xff0000) >> 16 | 0xff000000 | c & 0xff00 | (c & 0xff) << 16;
}

/* @draft 0x00727C60 ff7 Object::func_00727C60 */
u8 Object::func_00727C60(S_00428FFC_mC *arg0, int arg1)
{
    S_0040AA70_m8 *local_4i;

    if (!this->func_00727D03(arg0)) {
        return 0;
    }
    if (!this->func_00728012(arg1)) {
        return 0;
    }
    local_4i = func_00675C8B();
    ((S_00727C60_m8 *)this)->f14 = (float)(int)local_4i->f850 / 640.0f;
    ((S_00727C60_m8 *)this)->f18 = (float)(int)local_4i->f854 / 480.0f;
    return 1;
}

/* @draft 0x00727CD5 ff7 Object::func_00727CD5 */
void Object::func_00727CD5(void)
{
    this->func_007282B4();
    this->func_00727E64();
}

/* @draft 0x00727CF0 ff7 Object::func_00727CF0 */
void Object::func_00727CF0(void)
{
    this->func_00727CD5();
}

/* @draft 0x00727D03 ff7 Object::func_00727D03 */
u8 Object::func_00727D03(S_00428FFC_mC *arg0)
{
    S_00727D03_m1C *local_1Ck;
    int local_18f;
    S_00727D03_m14 *local_14d;
    S_005F42BB_m4 *local_10c;
    int local_Ch;
    S_00428FFC_mC *local_8g;
    u32 local_4i;

    local_8g = func_006750F2((char *)arg0, 10);
    if (!local_8g) {
        return 0;
    }
    local_Ch = func_00675A0A(local_8g, 10);
    local_10c = func_0065F871(local_Ch, "C:\\FF7\\snobo\\tmd.cpp", 266);
    if (!local_10c) {
        return 0;
    }
    if (!func_00675A5E(local_8g, 10, (int)local_10c, local_Ch)) {
        free((int)local_10c);
        return 0;
    }
    ((S_00727D03_m20 *)this)->f04 = local_10c;
    local_4i = (int)((S_00727D03_m20 *)this)->f04;
    if (((S_00727D03_m20 *)this)->f04) {
        local_14d = (S_00727D03_m14 *)local_4i;
        ((S_00727D03_m20 *)this)->f00 = local_14d->f08;
        if (local_14d->f04 & ~0x7fffffff) {
            return 0;
        }
        local_4i += 12;
        local_1Ck = (S_00727D03_m1C *)local_4i;
        local_4i >>= 2;
        for (local_18f = local_14d->f08; local_18f--; *(int *)&local_1Ck += 28) {
            local_1Ck->f00 += local_4i * 4;
            local_1Ck->f08 += local_4i * 4;
            local_1Ck->f10 += local_4i * 4;
        }
        local_14d->f04 |= ~0x7fffffff;
        return 1;
    }
    return 0;
}

/* @draft 0x00727E64 ff7 Object::func_00727E64 */
void Object::func_00727E64(void)
{
    func_0065F610(((S_00727E64_m4 *)this)->f04, "C:\\FF7\\snobo\\tmd.cpp", 322);
    ((S_00727E64_m4 *)this)->f04 = 0;
}

/* @draft 0x00727E92 ff7 Object::func_00727E92 */
void Object::func_00727E92(u8 *arg0, u8 *arg1)
{
    u32 local_20k;
    u8 *local_1Cl;
    int local_18g;
    u32 local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    u8 *local_4i;

    local_Ch = 0;
    local_8g = local_Ch;
    local_14e = (int)arg0 + *(int *)arg0 + 4;
    arg0 += 4;
    local_1Cl = arg1;
    while (1) {
        if (!local_Ch) {
            local_Ch = 8;
            if ((int)arg0 >= local_14e) {
                break;
            }
            local_8g = *arg0;
            arg0++;
        }
        if (local_8g & 1) {
            if ((int)arg0 >= local_14e) {
                break;
            }
            *arg1 = *arg0;
            arg1++;
            arg0++;
        } else {
            if ((int)arg0 >= local_14e) {
                break;
            }
            local_18g = *arg0;
            arg0++;
            local_10c = *arg0;
            arg0++;
            local_18g |= (local_10c & 0xf0) * 16;
            local_20k = (int)arg1 + (local_10c & 0xf) + 3;
            local_4i = (u8 *)((int)arg1 - ((int)arg1 - (int)local_1Cl - (local_18g - 0xfee) & 0xfff));
            while ((u32)(int)local_4i < (int)local_1Cl) {
                *arg1 = 0;
                arg1++;
                local_4i++;
            }
            while ((int)arg1 < local_20k) {
                *arg1 = *local_4i;
                arg1++;
                local_4i++;
            }
        }
        local_8g >>= 1;
        local_Ch--;
    }
}

/* @draft 0x00728012 ff7 Object::func_00728012 */
u8 Object::func_00728012(int arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    for (local_8e = 0; local_8e < 16; local_8e++) {
        local_10i = 2 - D_00953B60[local_8e].f04;
        D_00953B60[local_8e].f00 = local_8e;
        D_00953B60[local_8e].f08 = D_00953B60[local_8e].f10 >> 6 & 0xf;
        D_00953B60[local_8e].f0C = D_00953B60[local_8e].f14 >> 8 & 1;
        D_00953B60[local_8e].f20 = D_00953B60[local_8e].f10 - D_00953B60[local_8e].f08 * 64;
        D_00953B60[local_8e].f24 = D_00953B60[local_8e].f14 - D_00953B60[local_8e].f0C * 256;
        *(int *)((char *)D_00953B60 + local_8e * 76 + 60) = D_00953B60[local_8e].f20 << local_10i;
        *(int *)((char *)D_00953B60 + local_8e * 76 + 64) = D_00953B60[local_8e].f24;
        *(int *)((char *)D_00953B60 + local_8e * 76 + 68) = D_00953B60[local_8e].f18 << local_10i;
        *(int *)((char *)D_00953B60 + local_8e * 76 + 72) = D_00953B60[local_8e].f1C;
        if (local_8e >= 12 && local_8e <= 15) {
            local_Cd = 0x1000000;
        } else {
            local_Cd = 0;
        }
        D_00953B60[local_8e].f38 = (int)this->func_007281EE(D_00953B60[local_8e].f30, D_00953B60[local_8e].f34, D_00953B60[local_8e].f2C, local_Cd);
        if (!D_00953B60[local_8e].f38) {
            return 0;
        }
    }
    ((S_00728012_m14 *)this)->f0C = this->func_007281EE(2, 0, 0, 0x4000);
    return 1;
}

/* @draft 0x007281EE ff7 Object::func_007281EE */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *Object::func_007281EE(int arg0, int arg1, int arg2, int arg3)
{
    int local_7Cm[2];
    int local_74g;
    int unused_70n[6];
    S_00428FFC_mC *local_58e;
    int unused_54p[7];
    int local_38c;
    int local_34e;
    int local_30c;
    int unused_2Co[2];
    int local_24a;
    int unused_20j[5];
    int local_Cj;
    S_0040AA70_m8 *local_8h;
    S_00428FFC_mC *local_4i;

    local_8h = func_00675C8B();
    local_4i = 0;
    memset((char *)(int)local_7Cm, 0, 116);
    func_00673D06(arg1, (S_00673C7E_8 *)(int)local_7Cm);
    local_58e = func_00407802();
    if (arg1 != 4) {
        func_00673D79(arg1, (S_00673C7E_8 *)(int)local_7Cm);
    }
    local_74g = 0;
    local_38c = 1;
    local_34e = 10;
    local_30c = 0;
    local_Cj |= arg3;
    if (arg3 & 0x1000000) {
        local_24a |= 1;
        local_24a |= 2;
    }
    local_4i = func_00670A6F(1, arg0, (S_00673C7E_8 *)(int)local_7Cm, (char *)arg2, local_8h->f910);
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x007282B4 ff7 Object::func_007282B4 */
void Object::func_007282B4(void)
{
    int local_4i;

    func_00670996(((S_007282B4_m8 *)this)->f0C);
    ((S_007282B4_m8 *)this)->f0C = 0;
    for (local_4i = 0; local_4i < 16; local_4i++) {
        func_00670996((S_00428FFC_mC *)D_00953B60[local_4i].f38);
        D_00953B60[local_4i].f38 = 0;
    }
}

/* @draft 0x00728319 ff7 Object::func_00728319 */
void Object::func_00728319(int arg0, int arg1, int arg2, int arg3)
{
    float local_20k;
    float local_1Cl;
    float local_18g;
    int local_14e;
    S_00728319_m10 *local_10c;
    int local_Ch;
    P_00A21A58 *local_8g;
    S_00728319_m4 *local_4i;

    if (arg1 < 0 || arg1 >= ((S_00728319_m24 *)this)->f00) {
    } else {
        local_8g = func_00660AC0(0);
        local_4i = (S_00728319_m4 *)(((S_00728319_m24 *)this)->f04 + arg1 * 28 + 12);
        local_10c = local_4i->f00;
        local_14e = local_4i->f04;
        ((Object *)D_00917950->f274)->func_00729639(arg0);
        for (local_Ch = 0; local_Ch < local_14e && local_Ch < 84; local_Ch++) {
            local_20k = (float)local_10c[local_Ch].f00;
            local_1Cl = (float)local_10c[local_Ch].f02;
            local_18g = (float)local_10c[local_Ch].f04;
            ((Object *)D_00917950->f274)->func_00729724((int)&local_20k, (int)local_8g + local_Ch * 16 + 16);
        }
        switch (arg2) {
        case 0:
            this->func_00728496(local_4i->f10, local_4i->f14, arg3);
            break;
        case 1:
            this->func_007285E9((S_00728706_8 *)local_4i->f10, local_4i->f14, arg3);
            break;
        case 2:
            this->func_00728D79((S_00728D79_8 *)local_4i->f10, local_4i->f14, arg3);
            break;
        case 3:
            this->func_00728706(local_4i->f10, local_4i->f14, arg3);
        }
    }
}

/* WHAT IT DOES: Draws the plain faces of a model, each corner with a colour of its own.
 * HOW: Changes red and blue over and hands the three corners and colours to the drawer.
 * Entry: this = the model; arg0 = the faces; arg1 = how many; arg2 = not used
 * Exit: nothing */
/* @implements 0x00728496 ff7 Object::func_00728496 */
void Object::func_00728496(S_00728706_8 *arg0, int arg1, int arg2)
{
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    P_00A21A58 *local_4i;

    local_4i = func_00660AC0(0);
    for (local_20g = 0; local_20g < arg1; local_20g++, arg0++) {
        local_1Ch = arg0->f10;
        local_18b = arg0->f14;
        local_14p = arg0->f12;
        local_10a = SwapColour(arg0->f04);
        local_Cj = SwapColour(arg0->f0C);
        local_8h = SwapColour(arg0->f08);
        ((Object *)D_00917950->f274)->func_0072AE6B((int)local_4i + local_1Ch * 16 + 16, (int)local_4i + local_18b * 16 + 16, (int)local_4i + local_14p * 16 + 16, local_10a, local_Cj, local_8h);
    }
}

/* WHAT IT DOES: Draws the plain faces of a model, darker the further away they are.
 * HOW: Func_00728993 works out the colour of each corner from its depth.
 * Entry: this = the model; arg0 = the faces; arg1 = how many; arg2 = handed on to func_00728993
 * Exit: nothing */
/* @implements 0x007285E9 ff7 Object::func_007285E9 */
void Object::func_007285E9(S_00728706_8 *arg0, int arg1, int arg2)
{
    int local_30k;
    int local_2Ci[3];
    int local_20d;
    int local_1Cf[3];
    int local_10n[3];
    P_00A21A58 *local_4h;

    local_4h = func_00660AC0(0);
    for (local_20d = 0; local_20d < arg1; local_20d++, arg0++) {
        local_1Cf[0] = arg0->f10;
        local_1Cf[1] = arg0->f14;
        local_1Cf[2] = arg0->f12;
        local_2Ci[0] = arg0->f04;
        local_2Ci[1] = arg0->f0C;
        local_2Ci[2] = arg0->f08;
        for (local_30k = 0; local_30k < 3; local_30k++) {
            local_10n[local_30k] = ((Fader *)this)->func_00728993(local_2Ci[local_30k], *(float *)((int)local_4h + local_1Cf[local_30k] * 16 + 24), arg2);
        }
        ((Object *)D_00917950->f274)->func_0072AE6B((int)local_4h + local_1Cf[0] * 16 + 16, (int)local_4h + local_1Cf[1] * 16 + 16, (int)local_4h + local_1Cf[2] * 16 + 16, local_10n[0], local_10n[1], local_10n[2]);
    }
}

/* WHAT IT DOES: Draws the faces of a model with the fourth part of the colour lowered.
 * HOW: Changes red and blue over and lowers the fourth part of the colour. The corners are divided by their
 *      depth and written into the buffer of the drawing mode.
 * Entry: this = the model; arg0 = the faces; arg1 = how many; arg2 = 1 to give them depth 0
 * Exit: three corners are written for each face when there is room */
/* @implements 0x00728706 ff7 Object::func_00728706 */
void Object::func_00728706(S_00728706_8 *arg0, int arg1, int arg2)
{
    S_00728706_m38 *local_38f;
    int local_34;
    int local_30e;
    int local_2Ch;
    int local_28b;
    int local_24c;
    int local_20p;
    int local_1Cd;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    P_00A21A58 *local_4i;

    local_4i = func_00660AC0(0);
    for (local_20p = 0; local_20p < arg1; local_20p++, arg0++) {
        local_1Cd = arg0->f10;
        local_18a = arg0->f14;
        local_14n = arg0->f12;
        if (arg2) {
            local_10o = SwapColour(arg0->f04) & 0xeffffff;
            local_Ck = SwapColour(arg0->f0C) & 0xeffffff;
            local_8i = SwapColour(arg0->f08) & 0xeffffff;
        } else {
            local_10o = SwapColour(arg0->f04) & 0x5fffffff;
            local_Ck = SwapColour(arg0->f0C) & 0x5fffffff;
            local_8i = SwapColour(arg0->f08) & 0x5fffffff;
        }
        if (func_0066DC3B(1, ((S_00728706_m54 *)this)->f0C)) {
            for (local_24c = 0; local_24c < 3; local_24c++) {
                ((Object *)D_00917950->f274)->func_0072974B((int)local_4i + *(int *)((char *)&local_1Cd + local_24c * 4) * 16 + 16, (int)&local_34);
                if (arg2) {
                    local_2Ch = 0;
                }
                local_38f = (S_00728706_m38 *)((int)((S_00728706_m54 *)this)->f0C->f70 + local_24c * 32);
                local_38f->f00 = local_34;
                local_38f->f04 = local_30e;
                local_38f->f08 = local_2Ch;
                local_38f->f0C = local_28b;
                local_38f->f10 = *(int *)((char *)&local_10o + local_24c * 4);
            }
        }
    }
}

/* @draft 0x00728993 ff7 Object::func_00728993 */
int Object::func_00728993(u8 arg0, float arg1, int arg2)
{
    u8 local_8i[8];

    if (arg1 < 0.0f) {
        *(int *)((char *)local_8i + 4) = 0x3f800000;
    } else if (arg1 > 4096.0f) {
        *(int *)((char *)local_8i + 4) = 0;
    } else {
        *(float *)((char *)local_8i + 4) = 1.0f - (arg1 - 0.0f) * 0.00024414062f;
    }
    local_8i[0] = (int)((float)arg0 * *(float *)((char *)local_8i + 4));
    local_8i[1] = (int)((float)(*(int *)((char *)&arg0 + 1) & 0xff) * *(float *)((char *)local_8i + 4));
    local_8i[2] = (int)((float)(*(int *)((char *)&arg0 + 2) & 0xff) * *(float *)((char *)local_8i + 4));
    return local_8i[0] << 16 | ~0xffffff | local_8i[1] * 256 | local_8i[2];
}

/* WHAT IT DOES: Finds the picture page that a face with a picture belongs to.
 * HOW: The answer is kept in the face with bit 0x8000 set, so the search is done once. The three fields of
 *      the page word must agree and the place in the picture must be inside the window of the page.
 * Entry: this = the model; arg0 = the face
 * Exit: returns the entry of D_00953B60, or 0 */
/* @implements 0x00728A62 ff7 Object::func_00728A62 */
S_00728C33_10 *Object::func_00728A62(S_00728D79_8 *arg0)
{
    u16 local_2C;
    u16 local_28h;
    u16 local_24f;
    u16 local_20g;
    u16 local_1Ch;
    u16 local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    u16 local_4i;

    local_4i = arg0->f0A;
    if ((local_4i & 0x8000) == 0x8000) {
        return (S_00728C33_10 *)((local_4i & 0x7fff) * 76 + (int)&D_00953B60[0].f00);
    }
    for (local_8h = 0; local_8h < 16; local_8h++) {
        local_Cj = local_4i >> 7 & 3;
        local_10a = local_4i & 0xf;
        local_14p = local_4i >> 4 & 1;
        if (local_Cj == D_00953B60[local_8h].f04 && local_10a == D_00953B60[local_8h].f08 && local_14p == D_00953B60[local_8h].f0C) {
            local_24f = arg0->f04 & 0xff;
            local_28h = arg0->f04 >> 8 & 0xff;
            local_20g = D_00953B60[local_8h].f3C;
            local_18b = D_00953B60[local_8h].f40;
            local_2C = D_00953B60[local_8h].f44;
            local_1Ch = D_00953B60[local_8h].f48;
            if (local_24f >= local_20g && local_24f < local_20g + local_2C && local_28h >= local_18b && local_28h < local_18b + local_1Ch) {
                arg0->f0A = local_8h | 0x8000;
                return (S_00728C33_10 *)(local_8h * 76 + (int)&D_00953B60[0].f00);
            }
        }
    }
    return 0;
}

/* @draft 0x00728C33 ff7 Object::func_00728C33 */
int Object::func_00728C33(int arg0, u16 arg1, S_00728C33_10 *arg2)
{
    int local_14i;
    u8 local_10d;
    u8 local_Cf;
    float local_8f;
    float local_4i;

    local_Cf = arg1 & 0xff;
    local_10d = arg1 >> 8 & 0xff;
    if (arg2->f00 >= 12 && arg2->f00 <= 15) {
        local_14i = 0;
        if (local_Cf && (local_Cf == 159 || (local_Cf + 1) % 40)) {
            local_14i += 2;
        }
        if (local_10d % 128) {
            local_14i++;
        }
        *(Block8 *)&local_8f = *(Block8 *)((char *)D_00954020 + local_14i * 8);
        *(Block8 *)arg0 = *(Block8 *)&local_8f;
        return arg0;
    }
    local_8f = (float)(local_Cf - arg2->f3C) / (float)arg2->f44;
    local_4i = (float)(local_10d - arg2->f40) / (float)arg2->f48;
    if (!D_00DC9C44 && arg2->f00 == 10) {
        local_8f = 1.0f - local_8f;
    }
    *(Block8 *)arg0 = *(Block8 *)&local_8f;
    return arg0;
}

/* @draft 0x00728D79 ff7 Object::func_00728D79 */
void Object::func_00728D79(S_00728D79_8 *arg0, int arg1, int arg2)
{
    int local_6Cl[2];
    int local_64j[2];
    int local_5Cm[2];
    S_00728D79_m54 *local_54g;
    int local_50h;
    int local_4Ck;
    int local_48e;
    int local_44f;
    int local_40g;
    S_00728C33_10 *local_3Cg;
    S_00428FFC_mC *local_38d;
    int local_34e;
    int local_30b;
    int local_2Cf;
    int local_28c;
    int local_24p;
    int local_20a;
    int local_1Cd;
    int local_18n;
    int local_14o;
    int local_10o;
    int local_Ck;
    P_00A21A58 *local_8i;
    int local_4i;

    local_4i = -1;
    local_24p = -1;
    local_8i = func_00660AC0(0);
    for (local_34e = 0; local_34e < arg1; local_34e++, arg0++) {
        local_3Cg = this->func_00728A62(arg0);
        if (local_3Cg) {
            local_38d = local_3Cg->f38;
            local_30b = arg0->f14;
            local_2Cf = arg0->f18;
            local_28c = arg0->f16;
            *(Block8 *)&local_20a = *(Block8 *)this->func_00728C33((int)local_5Cm, arg0->f04, local_3Cg);
            *(Block8 *)&local_18n = *(Block8 *)this->func_00728C33((int)local_64j, arg0->f0C, local_3Cg);
            *(Block8 *)&local_10o = *(Block8 *)this->func_00728C33((int)local_6Cl, arg0->f08, local_3Cg);
            if (!local_3Cg->f34) {
                *(int *)&local_3Cg += (arg2 >> 4 & 0xf) * 76;
                local_38d = local_3Cg->f38;
                local_24p = D_00954040[arg2 & 0xf];
            }
            local_3Cg->f28 = 1;
            if (func_0066DC3B(1, local_38d)) {
                for (local_40g = 0; local_40g < 3; local_40g++) {
                    ((Object *)D_00917950->f274)->func_0072974B((int)local_8i + *(int *)((char *)&local_30b + local_40g * 4) * 16 + 16, (int)&local_50h);
                    local_54g = (S_00728D79_m54 *)((int)local_38d->f70 + local_40g * 32);
                    local_54g->f00 = local_50h;
                    local_54g->f04 = local_4Ck;
                    local_54g->f08 = local_48e;
                    local_54g->f0C = local_44f;
                    local_54g->f10 = local_24p;
                    local_54g->f14 = local_4i;
                    local_54g->f18 = *(int *)((char *)&local_20a + local_40g * 8);
                    local_54g->f1C = *(int *)((char *)&local_1Cd + local_40g * 8);
                }
            }
        }
    }
}

/* @draft 0x00728F7B ff7 Object::func_00728F7B */
void Object::func_00728F7B(void)
{
    int local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    ((Object *)D_00917950->f274)->func_0072B352();
    for (local_8a = 0; local_8a < 16; local_8a++) {
        if (D_00953B60[local_8a].f28) {
            if (D_00953B60[local_8a].f34 != 4) {
                func_00660965(1, local_4i);
                func_0066070A(2, 0, local_4i);
                func_0066E00A((S_00428FFC_mC *)D_00953B60[local_8a].f38, local_4i);
                func_0066DFF5((S_0066EFC8_8 *)D_00953B60[local_8a].f38);
                func_00660965(0, local_4i);
                func_0066070A(2, 1, local_4i);
            } else {
                func_0066E00A((S_00428FFC_mC *)D_00953B60[local_8a].f38, local_4i);
                func_0066DFF5((S_0066EFC8_8 *)D_00953B60[local_8a].f38);
            }
            D_00953B60[local_8a].f28 = 0;
        }
    }
    func_00660965(1, local_4i);
    func_0066E00A(((S_00728F7B_mC *)this)->f0C, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)((S_00728F7B_mC *)this)->f0C);
    func_00660965(0, local_4i);
}

/* @draft 0x007290CB ff7 Object::func_007290CB */
void Object::func_007290CB(S_007290CB_8 *arg0, int arg1)
{
    S_007290CB_mA4 *local_A4b;
    S_007290CB_mA0 *local_A0c;
    S_007290CB_m9C *local_9Cl;
    S_007290CB_m98 *local_98;
    S_007290CB_m94 *local_94f;
    float local_90g;
    int local_8Cj;
    int local_88d;
    int local_84d;
    float local_80f;
    S_007290CB_m94 *local_7C;
    int local_78b;
    int local_74;
    int local_70d;
    int local_6Cg;
    int local_68a;
    int local_64b;
    s16 local_60b;
    int local_5Cb;
    int local_58o[12];
    int local_28a;
    int local_24a;
    int local_20n;
    int unused_1Cm;
    u8 local_18o;
    float local_14o;
    float local_10l;
    int unused_Co;
    int local_8i;
    int local_4i;

    local_4i = -1;
    local_5Cb = -1;
    local_7C = (S_007290CB_m94 *)D_00954080;
    local_78b = (int)D_009540A0;
    local_74 = (int)D_009540C0;
    local_70d = (int)D_009540E0;
    if (!D_00917950->f270 || (arg0->f12 > 2 || arg0->f14 < 128)) {
    } else {
        if (!D_00DC9C44) {
            if (D_00917950->f13C->f0C[D_00917950->fEA] & 0x10) {
                return;
            }
        } else if (D_00917950->f13A & 4) {
            return;
        }
        local_8Cj = 0;
        local_88d = 0;
        local_84d = 0;
        func_0066BF60((S_005EF440_m4 *)(int)local_58o);
        func_0071996E((S_0071996E_8 *)(int)&local_6Cg);
        local_28a = local_6Cg;
        local_24a = local_68a;
        local_20n = local_64b;
        ((Object *)D_00917950->f274)->func_00729639((int)local_58o);
        ((Object *)D_00917950->f274)->func_0072978C((int)&local_8Cj, (int)&local_14o);
        local_60b = arg0->f14 >> 3 | 0xff;
        local_18o = local_60b * 255 / 255;
        local_5Cb = local_18o << 16 | ~0xffffff | local_18o * 256 | local_18o;
        if (arg1) {
            D_00DC9CEC++;
        }
        local_94f = (S_007290CB_m94 *)*(int *)((char *)&local_7C + (D_00DC9CEC >> 1 & 3) * 4);
        local_10l -= 36.0f * ((S_007290CB_mA8 *)this)->f18;
        local_80f = 64.0f * ((S_007290CB_mA8 *)this)->f14;
        local_90g = 64.0f * ((S_007290CB_mA8 *)this)->f18;
        if (func_0066DC3B(1, D_00953EDC)) {
            local_98 = (S_007290CB_m98 *)D_00953EDC->f70;
            local_98->f00 = local_14o - local_80f;
            local_98->f04 = local_10l - local_90g;
            local_98->f08 = 0;
            local_98->f0C = local_8i;
            local_98->f10 = local_5Cb;
            local_98->f14 = local_4i;
            local_98->f18 = local_94f->f00;
            local_98->f1C = local_94f->f04;
            local_9Cl = (S_007290CB_m9C *)((int)D_00953EDC->f70 + 32);
            local_9Cl->f00 = local_14o - local_80f;
            local_9Cl->f04 = local_10l + local_90g;
            local_9Cl->f08 = 0;
            local_9Cl->f0C = local_8i;
            local_9Cl->f10 = local_5Cb;
            local_9Cl->f14 = local_4i;
            local_9Cl->f18 = local_94f->f08;
            local_9Cl->f1C = local_94f->f0C;
            local_A0c = (S_007290CB_mA0 *)((int)D_00953EDC->f70 + 64);
            local_A0c->f00 = local_14o + local_80f;
            local_A0c->f04 = local_10l - local_90g;
            local_A0c->f08 = 0;
            local_A0c->f0C = local_8i;
            local_A0c->f10 = local_5Cb;
            local_A0c->f14 = local_4i;
            local_A0c->f18 = local_94f->f10;
            local_A0c->f1C = local_94f->f14;
            local_A4b = (S_007290CB_mA4 *)((int)D_00953EDC->f70 + 96);
            local_A4b->f00 = local_14o + local_80f;
            local_A4b->f04 = local_10l + local_90g;
            local_A4b->f08 = 0;
            local_A4b->f0C = local_8i;
            local_A4b->f10 = local_5Cb;
            local_A4b->f14 = local_4i;
            local_A4b->f18 = local_94f->f18;
            local_A4b->f1C = local_94f->f1C;
            D_00953ECC = 1;
        }
    }
}
