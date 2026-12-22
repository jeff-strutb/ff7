/* @flags /Od /Ob1 /GX */
#include "game.h"

/* The pictures of the score display. */
struct C_0065E030 {
    char _00[24];

    C_0065E030(char **names);
    ~C_0065E030();
};

/* The score display, as it is made. */
struct ScoreDisplay {
    int f00;
    C_0065E030 *pictures;
    char _08[100];
    S_00428FFC_mC *f6C;
    u8 f70;
    char _71[3];
    int f74;
};

extern char *D_008FF680[];
extern char *D_008FF698[];

/* Draws one part of a picture: its place and size on the screen, its place and size in the picture,
 * the colour and the depth. */
inline void DrawPart(S_006587CF_m74 *picture, int kind, int x, int y, int w, int h, int u, int v, int uw, int vh, u32 r, u32 g, u32 b, float depth)
{
    ((Object *)picture)->func_0065E25E(kind, picture->f0C * (float)x, picture->f0C * (float)y, picture->f0C * (float)w, picture->f0C * (float)h, (float)u, (float)v, (float)uw, (float)vh, r << 16 | 0xff000000 | g << 8 | b, depth);
}

/* @draft 0x006581D0 ff7 Object::func_006581D0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *Object::func_006581D0(void)
{
    int local_7Cj[2];
    int local_74f;
    int unused_70j[25];
    int local_Cg;
    S_0040AA70_m8 *local_8g;
    S_00428FFC_mC *local_4i;

    local_8g = func_00675C8B();
    local_4i = 0;
    memset((char *)(int)local_7Cj, 0, 116);
    func_00673D06(0, (S_00673C7E_8 *)(int)local_7Cj);
    local_74f = D_00D76FD8;
    func_00673D79(0, (S_00673C7E_8 *)(int)local_7Cj);
    local_Cg |= 0x4000;
    local_4i = func_00670A6F(1, 8, (S_00673C7E_8 *)(int)local_7Cj, 0, local_8g->f910);
    *(int *)((char *)local_4i + 52) |= 2;
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the score display: loads its pictures and puts its parts in place.
 * HOW: Takes six picture names when D_00D76FDC is 1 and two otherwise; the list of nine ends at the first
 *      zero. If a constructor throws, the memory it was to fill is freed by code the compiler adds.
 * Entry: this = the display
 * Exit: returns this */
/* @draft 0x0065825E ff7 Object::func_0065825E */
Object *Object::func_0065825E(void)
{
    char *local_30l[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int local_34c;
    int local_38e;

    if (D_00D76FDC == 1) {
        for (local_34c = 0; local_34c <= 5; local_34c++) {
            local_30l[local_34c] = D_008FF680[local_34c];
        }
    } else {
        for (local_38e = 0; local_38e <= 1; local_38e++) {
            local_30l[local_38e] = D_008FF698[local_38e];
        }
    }
    ((ScoreDisplay *)this)->pictures = new C_0065E030(local_30l);
    ((ScoreDisplay *)this)->f00 = 0;
    if (!D_00D76FDC) {
        this->func_0065840E();
    }
    ((ScoreDisplay *)this)->f6C = this->func_006581D0();
    ((ScoreDisplay *)this)->f70 = 0;
    ((ScoreDisplay *)this)->f74 = 0;
    return this;
}

/* WHAT IT DOES: Frees the pictures and the text of the score display.
 * HOW: The pictures have a destructor. The other handle goes to func_00670996.
 * Entry: this = the display
 * Exit: nothing */
/* @implements 0x006583AE ff7 Object::func_006583AE */
void Object::func_006583AE(void)
{
    delete ((ScoreDisplay *)this)->pictures;
    func_00670996(((ScoreDisplay *)this)->f6C);
}

/* @draft 0x0065840E ff7 Object::func_0065840E */
void Object::func_0065840E(void)
{
    S_0065840E_m4 *local_4i;

    local_4i = (S_0065840E_m4 *)((int)this + 8);
    local_4i->f50 = 217;
    local_4i->f52 = 40;
    local_4i->f54 = local_4i->f50 + 2;
    local_4i->f56 = local_4i->f52 + 9;
    local_4i->f58 = 0;
    local_4i->f5C = 0;
    local_4i->f59 = 0;
    local_4i->f5D = 84;
    local_4i->f5A = 28;
    local_4i->f5E = 84;
    local_4i->f5B = 56;
    local_4i->f5F = 84;
    local_4i->f60 = 84;
    local_4i->f61 = 16;
    local_4i->f62 = 14;
    local_4i->f63 = 69;
    local_4i->f28 = 217;
    local_4i->f2A = 20;
    local_4i->f2C = local_4i->f28 + 2;
    local_4i->f2E = local_4i->f2A + 9;
    local_4i->f30 = 0;
    local_4i->f34 = 0;
    local_4i->f31 = 0;
    local_4i->f35 = 28;
    local_4i->f32 = 28;
    local_4i->f36 = 28;
    local_4i->f33 = 56;
    local_4i->f37 = 28;
    local_4i->f38 = 84;
    local_4i->f39 = 16;
    local_4i->f3A = 14;
    local_4i->f3B = 69;
    local_4i->f3C = 20;
    local_4i->f3E = 20;
    local_4i->f40 = local_4i->f3C + 17;
    local_4i->f42 = local_4i->f3E + 9;
    local_4i->f44 = 0;
    local_4i->f48 = 34;
    local_4i->f45 = 0;
    local_4i->f49 = 56;
    local_4i->f46 = 28;
    local_4i->f4A = 56;
    local_4i->f47 = 56;
    local_4i->f4B = 56;
    local_4i->f4C = 84;
    local_4i->f4D = 16;
    local_4i->f4E = 14;
    local_4i->f4F = 1;
    local_4i->f14 = 20;
    local_4i->f16 = 40;
    local_4i->f18 = local_4i->f14 + 17;
    local_4i->f1A = local_4i->f16 + 9;
    local_4i->f1C = 0;
    local_4i->f20 = 34;
    local_4i->f1D = 0;
    local_4i->f21 = 0;
    local_4i->f1E = 28;
    local_4i->f22 = 0;
    local_4i->f1F = 56;
    local_4i->f23 = 0;
    local_4i->f24 = 84;
    local_4i->f25 = 16;
    local_4i->f26 = 14;
    local_4i->f27 = 1;
    local_4i->f00 = 116;
    local_4i->f02 = 200;
    local_4i->f04 = local_4i->f00 + 25;
    local_4i->f06 = local_4i->f02 + 17;
    local_4i->f08 = 0;
    local_4i->f0C = 68;
    local_4i->f09 = 0;
    local_4i->f0D = 112;
    local_4i->f0A = 44;
    local_4i->f0E = 112;
    local_4i->f0B = 88;
    local_4i->f0F = 112;
    local_4i->f10 = 92;
    local_4i->f11 = 24;
    local_4i->f12 = 22;
    local_4i->f13 = 1;
}

/* @draft 0x006586CA ff7 Object::func_006586CA */
void Object::func_006586CA(void)
{
    S_006586CA_m8 *local_8a;
    int local_4i;

    local_8a = (S_006586CA_m8 *)&D_00D76F18[0].f00;
    for (local_4i = 0; local_4i < 5; local_4i++) {
        if (!(rand() % 30) && (local_8a[local_4i].f09 == 1 && local_8a[local_4i].f02 > 10)) {
            local_8a[local_4i].f09 = 3;
        }
        if (local_8a[local_4i].f09 > 1) {
            local_8a[local_4i].f09--;
        }
        this->func_006587CF(local_4i, local_8a[local_4i].f08, local_8a[local_4i].f09);
        if (local_8a[local_4i].f08 > 0) {
            local_8a[local_4i].f08 -= 8;
        }
    }
}

/* WHAT IT DOES: Draws one bar of the score display with its two pictures.
 * HOW: The length of the bar is 64 times the value over its limit, less one. An empty value makes the first
 *      picture dark. The bar goes from one colour to the other with arg1.
 * Entry: this = the display; arg0 = the part; arg1 = how far the colour has gone; arg2 = which of the two
 *      pictures
 * Exit: nothing */
/* @implements 0x006587CF ff7 Object::func_006587CF */
void Object::func_006587CF(s16 arg0, u8 arg1, u8 arg2)
{
    u8 local_28a;
    u8 local_24a;
    u8 local_20n;
    u8 local_1Ca;
    u8 local_18o;
    int local_14o;
    S_006587CF_m10 *local_10l;
    S_006587CF_mC *local_Ck;
    u8 local_8i;
    float local_4i;

    local_10l = (S_006587CF_m10 *)&D_00D76F18[0].f00;
    local_4i = 1.0f * D_00D7EAC8->fBC;
    if (local_10l[arg0].f00) {
        local_14o = local_10l[arg0].f02 * 64 / local_10l[arg0].f00 - 1;
    } else {
        local_14o = 0;
    }
    local_24a = arg1 * 2;
    local_8i = 128 - arg1;
    local_20n = 0;
    if (local_10l[arg0].f02 <= 0) {
        local_1Ca = 48;
        local_28a = 48;
        local_18o = 48;
        local_14o = 0;
    } else {
        local_1Ca = 128;
        local_28a = 128;
        local_18o = 128;
    }
    local_Ck = (S_006587CF_mC *)((int)this + arg0 * 20 + 8);
    DrawPart(((S_006587CF_m80 *)this)->f04, 1, local_Ck->f00 + local_Ck->f13, local_Ck->f02 + 1, local_Ck->f12, local_Ck->f12, *(u8 *)((char *)local_Ck + arg2 + 8), *(u8 *)((char *)local_Ck + arg2 + 12), local_Ck->f12 * 2, local_Ck->f12 * 2, local_1Ca, local_28a, local_18o, local_4i);
    DrawPart(((S_006587CF_m80 *)this)->f04, 0, local_Ck->f00, local_Ck->f02, local_Ck->f10, local_Ck->f11, local_Ck->f08, local_Ck->f0C, local_Ck->f10 * 2, local_Ck->f11 * 2, 128, 128, 128, local_4i);
    if (local_14o) {
        DrawPart(((S_006587CF_m80 *)this)->f04, 0, local_Ck->f04, local_Ck->f06, local_14o, 4, 0, 118, 2, 10, local_24a, local_8i, local_20n, local_4i);
    }
}

/* @draft 0x00658B43 ff7 Object::func_00658B43 */
void Object::func_00658B43(int arg0, int arg1, int arg2, s16 arg3, int arg4)
{
    S_00658B43_m2C *local_2C;
    S_00658B43_m2C *local_28h;
    int local_24f;
    s8 local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_18b = 0x2710;
    local_14p = 1000;
    local_10a = 100;
    local_Cj = 10;
    local_8h = 1;
    local_20g = 1;
    local_1Ch = arg0 + 1;
    for (local_4i = 0; local_4i < 5; local_4i++) {
        local_24f = 0;
        while (local_1Ch > *(int *)((char *)&local_18b + local_4i * 4)) {
            local_24f++;
            local_1Ch -= *(int *)((char *)&local_18b + local_4i * 4);
        }
        if (local_24f) {
            local_20g = 0;
        }
        if (!arg0 && local_4i == 4) {
            local_20g = 0;
        }
        if (arg3 == 1 || (local_24f || !local_20g)) {
            if (local_24f < 5) {
                local_28h = ((S_00658B43_m30 *)this)->f04;
                ((Object *)local_28h)->func_0065E25E(4, (float)(arg1 + local_4i * 10) * local_28h->f0C, (float)arg2 * local_28h->f0C, local_28h->f0C * 16.0f, local_28h->f0C * 16.0f, (float)(local_24f * 32), 0.0f, 32.0f, 32.0f, -1, *(float *)&arg4);
            } else {
                local_2C = ((S_00658B43_m30 *)this)->f04;
                ((Object *)local_2C)->func_0065E25E(4, (float)(arg1 + local_4i * 10) * local_2C->f0C, (float)arg2 * local_2C->f0C, local_2C->f0C * 16.0f, local_2C->f0C * 16.0f, (float)((local_24f - 5) * 32), 32.0f, 32.0f, 32.0f, -1, *(float *)&arg4);
            }
        }
    }
}

/* @draft 0x00658D12 ff7 Object::func_00658D12 */
void Object::func_00658D12(int arg0, int arg1, int arg2, s16 arg3, int arg4)
{
    S_00658D12_m28 *local_28k;
    int local_24i;
    s8 local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_18e = 0x2710;
    local_14c = 1000;
    local_10a = 100;
    local_Ci = 10;
    local_8h = 1;
    local_20f = 1;
    local_1Cg = arg0 + 1;
    for (local_4i = 0; local_4i < 5; local_4i++) {
        local_24i = 0;
        while (local_1Cg > *(int *)((char *)&local_18e + local_4i * 4)) {
            local_24i++;
            local_1Cg -= *(int *)((char *)&local_18e + local_4i * 4);
        }
        if (local_24i) {
            local_20f = 0;
        }
        if (!arg0 && local_4i == 4) {
            local_20f = 0;
        }
        if (arg3 == 1 || (local_24i || !local_20f)) {
            local_28k = ((S_00658D12_m2C *)this)->f04;
            ((Object *)local_28k)->func_0065E25E(5, (float)(local_4i * 8 + arg1) * local_28k->f0C, (float)arg2 * local_28k->f0C, local_28k->f0C * 8.0f, local_28k->f0C * 16.0f, (float)(local_24i * 16), 0.0f, 16.0f, 32.0f, -1, *(float *)&arg4);
        }
    }
}

/* @draft 0x00658E49 ff7 Object::func_00658E49 */
void Object::func_00658E49(void)
{
    S_00658E49_mC *local_Cb;
    S_00658E49_mC *local_8;
    float local_4i;

    local_4i = 1.0f * D_00D7EAC8->fBC;
    local_8 = ((S_00658E49_m10 *)this)->f04;
    ((Object *)local_8)->func_0065E25E(3, local_8->f0C * 18.0f, local_8->f0C * 20.0f, local_8->f0C * 108.0f, local_8->f0C * 20.0f, 0.0f, 64.0f, 216.0f, 40.0f, -1, 2.0f * local_4i);
    this->func_00658D12(D_00D77004, 85, 24, 1, *(int *)&local_4i);
    local_Cb = ((S_00658E49_m10 *)this)->f04;
    ((Object *)local_Cb)->func_0065E25E(3, local_Cb->f0C * 200.0f, local_Cb->f0C * 20.0f, local_Cb->f0C * 109.0f, local_Cb->f0C * 27.0f, 0.0f, 0.0f, 218.0f, 54.0f, -1, 2.0f * local_4i);
    this->func_00658B43(D_00D77000, 253, 26, 1, *(int *)&local_4i);
    if (((S_00658E49_m10 *)this)->f00 == 1) {
        ((Object *)((S_00658E49_m10 *)this)->f04)->func_0065E461(0, *(int *)&local_4i, 0.0f, 0.0f);
    }
    if (((S_00658E49_m10 *)this)->f00 == 3) {
        ((Object *)((S_00658E49_m10 *)this)->f04)->func_0065E461(1, *(int *)&local_4i, 0.0f, 56.0f);
    }
    if (((S_00658E49_m10 *)this)->f00 == 2) {
        ((Object *)((S_00658E49_m10 *)this)->f04)->func_0065E461(2, *(int *)&local_4i, 0.0f, 0.0f);
    }
}

/* @draft 0x00658FDC ff7 Object::func_00658FDC */
void Object::func_00658FDC(void)
{
    if (D_00D76FDC == 1) {
        this->func_00658E49();
    } else {
        this->func_006586CA();
    }
}

/* @draft 0x00659002 ff7 Object::func_00659002 */
void Object::func_00659002(void)
{
    u8 local_4i[4];

    if (((S_00659002_m8 *)this)->f74) {
        if (((S_00659002_m8 *)this)->f70 <= 250) {
            ((S_00659002_m8 *)this)->f70 += 5;
        }
        local_4i[0] = 0;
        local_4i[1] = 0;
        local_4i[2] = 0;
        local_4i[3] = ((S_00659002_m8 *)this)->f70;
        func_006716A4(0, 0, 640, 480, *(int *)local_4i, 0, 0, (S_00428FFC_mC *)((S_00659002_m8 *)this)->f6C);
        func_00660965(1, func_00675C8B());
        func_0066093A((int)((S_00659002_m8 *)this)->f6C, func_00675C8B());
        func_0066DFF5(((S_00659002_m8 *)this)->f6C);
    }
}

/* WHAT IT DOES: Frees the memory of a new in Object::func_0065825E when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB4E0 ff7 by Object::func_0065825E */
