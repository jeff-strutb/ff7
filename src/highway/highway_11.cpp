#include "game.h"

/* @draft 0x0065C3E0 ff7 Object::func_0065C3E0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_0065C3E0_m84 *Object::func_0065C3E0(int *arg0, int arg1)
{
    int local_80j;
    int local_7Cj[2];
    int local_74h;
    int unused_70l[6];
    s8 *local_58c;
    int unused_54n[7];
    int local_38b;
    int local_34p;
    int local_30a;
    int unused_2Cl[9];
    int local_8h;
    S_0040AA70_m8 *local_4i;

    ((S_0065C3E0_m84 *)this)->f04 = arg1;
    local_4i = func_00675C8B();
    for (local_8h = 0; arg0[local_8h]; local_8h++) {
    }
    ((S_0065C3E0_m84 *)this)->f00 = local_8h;
    ((S_0065C3E0_m84 *)this)->f08 = (int *)func_0065E6F0(((S_0065C3E0_m84 *)this)->f00 * 4);
    ((S_0065C3E0_m84 *)this)->f0C = (int *)func_0065E6F0(((S_0065C3E0_m84 *)this)->f00 * 4);
    ((S_0065C3E0_m84 *)this)->f10 = (int *)func_0065E6F0(((S_0065C3E0_m84 *)this)->f00 * 4);
    ((S_0065C3E0_m84 *)this)->f14 = (int *)func_0065E6F0(((S_0065C3E0_m84 *)this)->f00 * 4);
    for (local_8h = 0; local_8h < ((S_0065C3E0_m84 *)this)->f00; local_8h++) {
        memset((char *)(int)local_7Cj, 0, 116);
        func_00673D06(4, (S_00673C7E_8 *)(int)local_7Cj);
        local_74h = D_00D76FD8;
        local_58c = D_00D76F54;
        if (D_008FF2B8) {
            local_38b = 1;
            local_34p = 8;
            local_30a = 0;
        }
        if (local_4i->fA60 == 1) {
            local_80j = *arg0;
        } else {
            local_80j = arg0[local_8h];
        }
        ((S_0065C3E0_m84 *)this)->f08[local_8h] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
        ((S_0065C3E0_m84 *)this)->f10[local_8h] = (int)func_00670A6F(1, 4, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
        ((S_0065C3E0_m84 *)this)->f0C[local_8h] = 0;
        ((S_0065C3E0_m84 *)this)->f14[local_8h] = 0;
    }
    return (S_0065C3E0_m84 *)this;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065C5C8 ff7 Object::func_0065C5C8 */
void Object::func_0065C5C8(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, u8 arg6, u8 arg7)
{
    S_0065C5C8_m1DC *local_1DCh;
    int local_1D8e;
    int local_1D4e;
    int local_1D0f;
    int local_1CCi;
    int local_1C8f;
    int local_1C4c;
    S_0065C5C8_m1C0 *local_1C0c;
    int local_1BCf;
    int local_1B8c;
    int local_1B4d;
    int local_1B0;
    int local_1ACh;
    int local_1A8a;
    S_00428FFC_mC *local_1A4b;
    S_0065C5C8_m1A0 *local_1A0b;
    int local_19Ck;
    int local_198h;
    int local_194i;
    int local_190i;
    int local_18Ci;
    S_00428FFC_mC *local_188f;
    S_0065C5C8_m184 *local_184;
    int local_180f;
    int local_17Cj;
    int local_178g;
    int local_174g;
    int local_170d;
    S_00428FFC_mC *local_16Ch;
    float local_168d;
    int local_164e;
    float local_160f;
    int local_15Ci;
    int local_158e;
    int local_154c[9];
    int local_130c[16];
    int local_F0g;
    int local_ECk[20];
    int local_9Cb;
    int local_98o[5];
    int local_84o[4];
    S_0040AA70_m8 *local_74m;
    int local_70m;
    int local_6Cp;
    int local_68n;
    int local_64n;
    int local_60n;
    int local_5C;
    int local_58k;
    int local_54;
    int local_50k;
    int local_4Co;
    int local_48l;
    int local_44l;
    int local_40m[16];

    local_74m = func_00675C8B();
    local_15Ci = (int)(arg6 ? D_00900788 : D_009007A8);
    if (arg0 < 0 || arg0 >= ((S_0065C5C8_m1E0 *)this)->f00) {
    } else {
        *(Block12 *)&local_70m = *(Block12 *)arg5;
        *(Block12 *)&local_64n = *(Block12 *)arg4;
        *(Block12 *)&local_58k = *(Block12 *)arg3;
        *(Block12 *)&local_4Co = *(Block12 *)arg2;
        for (local_9Cb = 0; local_9Cb < 4; local_9Cb++) {
            local_168d = func_006514FB(D_00D76F50->f00, (S_006514FB_C *)((int)&local_70m + local_9Cb * 12));
            local_160f = ((float (*)(int))func_006514A3)(*(int *)&local_168d);
            local_164e = (int)(local_160f * 255.0f);
            local_84o[local_9Cb] = local_164e << 16 | ~0xffffff | local_164e * 256 | local_164e;
        }
        func_0066C3F4((int)D_00D76F50->f00, (int)local_74m + 0x890, (int)local_130c);
        for (local_9Cb = 0; local_9Cb < 4; local_9Cb++) {
            func_0065D479((int)local_130c, (int)&local_70m + local_9Cb * 12, (int)local_40m + local_9Cb * 16);
        }
        local_F0g = func_0065CCAE((S_0065CCAE_8 *)(int)local_40m, local_15Ci, (int *)(int)local_84o, (int)local_ECk, (int)&local_158e, (int *)(int)local_98o);
        if (local_F0g == 4) {
            local_16Ch = (S_00428FFC_mC *)((S_0065C5C8_m1E0 *)this)->f08[arg0];
            if (func_0066DC3B(1, local_16Ch)) {
                for (local_170d = 0; local_170d < 4; local_170d++) {
                    func_0065D51C((int)local_ECk + local_170d * 16, (int)&local_180f);
                    local_184 = (S_0065C5C8_m184 *)((int)local_16Ch->f70 + local_170d * 32);
                    local_184->f00 = local_180f;
                    local_184->f04 = local_17Cj;
                    local_184->f08 = local_178g;
                    local_184->f0C = local_174g;
                    local_184->f10 = local_98o[local_170d];
                    local_184->f18 = *(int *)((char *)&local_158e + local_170d * 8);
                    local_184->f1C = *(int *)((char *)local_154c + local_170d * 8);
                }
                ((S_0065C5C8_m1E0 *)this)->f0C[arg0] = 1;
            }
        } else if (local_F0g == 3) {
            local_188f = (S_00428FFC_mC *)((S_0065C5C8_m1E0 *)this)->f10[arg0];
            if (func_0066DC3B(1, local_188f)) {
                for (local_18Ci = 0; local_18Ci < 3; local_18Ci++) {
                    func_0065D51C((int)local_ECk + local_18Ci * 16, (int)&local_19Ck);
                    local_1A0b = (S_0065C5C8_m1A0 *)((int)local_188f->f70 + local_18Ci * 32);
                    local_1A0b->f00 = local_19Ck;
                    local_1A0b->f04 = local_198h;
                    local_1A0b->f08 = local_194i;
                    local_1A0b->f0C = local_190i;
                    local_1A0b->f10 = local_98o[local_18Ci];
                    local_1A0b->f18 = *(int *)((char *)&local_158e + local_18Ci * 8);
                    local_1A0b->f1C = *(int *)((char *)local_154c + local_18Ci * 8);
                }
                ((S_0065C5C8_m1E0 *)this)->f14[arg0] = 1;
            }
        } else if (local_F0g == 5) {
            local_1A4b = (S_00428FFC_mC *)((S_0065C5C8_m1E0 *)this)->f08[arg0];
            if (func_0066DC3B(1, local_1A4b)) {
                for (local_1A8a = 0; local_1A8a < 4; local_1A8a++) {
                    local_1BCf = D_009007C8[local_1A8a];
                    func_0065D51C((int)local_ECk + local_1BCf * 16, (int)&local_1B8c);
                    local_1C0c = (S_0065C5C8_m1C0 *)((int)local_1A4b->f70 + local_1A8a * 32);
                    local_1C0c->f00 = local_1B8c;
                    local_1C0c->f04 = local_1B4d;
                    local_1C0c->f08 = local_1B0;
                    local_1C0c->f0C = local_1ACh;
                    local_1C0c->f10 = local_98o[local_1BCf];
                    local_1C0c->f18 = *(int *)((char *)&local_158e + local_1BCf * 8);
                    local_1C0c->f1C = *(int *)((char *)local_154c + local_1BCf * 8);
                }
                ((S_0065C5C8_m1E0 *)this)->f0C[arg0] = 1;
            }
            local_1A4b = (S_00428FFC_mC *)((S_0065C5C8_m1E0 *)this)->f10[arg0];
            if (func_0066DC3B(1, local_1A4b)) {
                for (local_1C4c = 0; local_1C4c < 3; local_1C4c++) {
                    local_1D8e = D_009007D8[local_1C4c];
                    func_0065D51C((int)local_ECk + local_1D8e * 16, (int)&local_1D4e);
                    local_1DCh = (S_0065C5C8_m1DC *)((int)local_1A4b->f70 + local_1C4c * 32);
                    local_1DCh->f00 = local_1D4e;
                    local_1DCh->f04 = local_1D0f;
                    local_1DCh->f08 = local_1CCi;
                    local_1DCh->f0C = local_1C8f;
                    local_1DCh->f10 = local_98o[local_1D8e];
                    local_1DCh->f18 = *(int *)((char *)&local_158e + local_1D8e * 8);
                    local_1DCh->f1C = *(int *)((char *)local_154c + local_1D8e * 8);
                }
                ((S_0065C5C8_m1E0 *)this)->f14[arg0] = 1;
            }
        }
    }
}

/* @draft 0x0065CCAE ff7 func_0065CCAE */
int func_0065CCAE(S_0065CCAE_8 *arg0, int arg1, int *arg2, int arg3, int arg4, int *arg5)
{
    float local_48j;
    int local_44g;
    int local_40i;
    int local_3Ci;
    float local_38f;
    int local_34;
    int local_30e;
    int local_2Ce;
    int local_28c;
    float local_24p;
    int local_20a;
    int local_1Ca;
    int local_18o;
    int local_14[4];
    int local_4i;

    local_18o = 0;
    for (local_4i = 0; local_4i < 4; local_4i++) {
        local_14[local_4i] = arg0[local_4i].f08 < 0.0f;
        if (local_14[local_4i]) {
            local_18o++;
        }
    }
    if (!local_18o) {
        for (local_4i = 0; local_4i < 4; local_4i++) {
            *(Block16 *)((char *)arg3 + local_4i * 16) = *(Block16 *)((char *)arg0 + local_4i * 16);
            ((Block8 *)arg4)[local_4i] = ((Block8 *)arg1)[local_4i];
            arg5[local_4i] = arg2[local_4i];
        }
        return 4;
    }
    if (local_18o == 1) {
        local_1Ca = 0;
        for (local_4i = 1; local_4i < 4; local_4i++) {
            if (local_14[local_4i]) {
                local_1Ca = local_4i;
            }
        }
        for (local_4i = 0; local_4i < 5; local_4i++) {
            local_20a = *(int *)((char *)D_009006A8 + local_1Ca * 20 + local_4i * 4);
            if (local_20a >= 0) {
                *(Block16 *)((char *)arg3 + local_4i * 16) = *(Block16 *)((char *)arg0 + local_20a * 16);
                ((Block8 *)arg4)[local_4i] = ((Block8 *)arg1)[local_20a];
                arg5[local_4i] = arg2[local_20a];
            } else {
                if (local_20a == -local_1Ca) {
                    local_20a = 0;
                } else {
                    local_20a = -local_20a;
                }
                local_24p = (0.0f - arg0[local_1Ca].f08) / (arg0[local_20a].f08 - arg0[local_1Ca].f08);
                ((int (*)(int, int, int, int))func_0065D41D)((int)arg0 + local_1Ca * 16, (int)arg0 + local_20a * 16, *(int *)&local_24p, arg3 + local_4i * 16);
                ((int (*)(int, int, int, int))func_0065D3CB)(local_1Ca * 8 + arg1, local_20a * 8 + arg1, *(int *)&local_24p, local_4i * 8 + arg4);
                ((int (*)(int, int, int, int))func_0065D2DD)(local_1Ca * 4 + (int)arg2, local_20a * 4 + (int)arg2, *(int *)&local_24p, local_4i * 4 + (int)arg5);
            }
        }
        return 5;
    }
    if (local_18o == 2) {
        local_28c = -1;
        local_2Ce = -1;
        local_30e = -1;
        for (local_4i = 0; local_4i < 4; local_4i++) {
            if (local_14[local_4i]) {
                if (local_28c < 0) {
                    local_28c = local_4i;
                } else {
                    local_2Ce = local_4i;
                }
            }
        }
        for (local_34 = 0; local_34 < 4; local_34++) {
            if (local_28c == D_009006F8[local_34].f00 && local_2Ce == D_009006F8[local_34].f04) {
                local_30e = local_34;
            }
        }
        for (local_34 = 0; local_34 < 4; local_34++) {
            if (*(int *)((char *)D_00900718 + local_30e * 16 + local_34 * 4) == -1) {
                *(Block16 *)((char *)arg3 + local_34 * 16) = *(Block16 *)((char *)arg0 + local_34 * 16);
                ((Block8 *)arg4)[local_34] = ((Block8 *)arg1)[local_34];
                arg5[local_34] = arg2[local_34];
            } else {
                local_3Ci = *(int *)((char *)D_00900718 + local_30e * 16 + local_34 * 4);
                local_38f = (0.0f - arg0[local_34].f08) / (arg0[local_3Ci].f08 - arg0[local_34].f08);
                ((int (*)(int, int, int, int))func_0065D41D)((int)arg0 + local_34 * 16, (int)arg0 + local_3Ci * 16, *(int *)&local_38f, arg3 + local_34 * 16);
                ((int (*)(int, int, int, int))func_0065D3CB)(local_34 * 8 + arg1, local_3Ci * 8 + arg1, *(int *)&local_38f, local_34 * 8 + arg4);
                ((int (*)(int, int, int, int))func_0065D2DD)(local_34 * 4 + (int)arg2, local_3Ci * 4 + (int)arg2, *(int *)&local_38f, local_34 * 4 + (int)arg5);
            }
        }
        return 4;
    }
    if (local_18o == 3) {
        local_40i = -1;
        for (local_4i = 0; local_4i < 4; local_4i++) {
            if (!local_14[local_4i]) {
                local_40i = local_4i;
            }
        }
        for (local_4i = 0; local_4i < 3; local_4i++) {
            local_44g = *(int *)((char *)D_00900758 + local_40i * 12 + local_4i * 4);
            if (local_44g == local_40i) {
                *(Block16 *)((char *)arg3 + local_4i * 16) = *(Block16 *)((char *)arg0 + local_40i * 16);
                ((Block8 *)arg4)[local_4i] = ((Block8 *)arg1)[local_40i];
                arg5[local_4i] = arg2[local_40i];
            } else {
                local_48j = (0.0f - arg0[local_44g].f08) / (arg0[local_40i].f08 - arg0[local_44g].f08);
                ((int (*)(int, int, int, int))func_0065D41D)((int)arg0 + local_44g * 16, (int)arg0 + local_40i * 16, *(int *)&local_48j, arg3 + local_4i * 16);
                ((int (*)(int, int, int, int))func_0065D3CB)(local_44g * 8 + arg1, local_40i * 8 + arg1, *(int *)&local_48j, local_4i * 8 + arg4);
                ((int (*)(int, int, int, int))func_0065D2DD)(local_44g * 4 + (int)arg2, local_40i * 4 + (int)arg2, *(int *)&local_48j, local_4i * 4 + (int)arg5);
            }
        }
        return 3;
    }
    return 0;
}

/* @draft 0x0065D2DD ff7 func_0065D2DD */
void func_0065D2DD(int *arg0, int *arg1, float arg2, int *arg3)
{
    int local_2C;
    int local_28i;
    int local_24f;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14a;
    int local_10n;
    u8 local_Ck[8];
    u8 local_4i[4];

    *(int *)((char *)local_Ck + 4) = *arg0;
    *(int *)local_Ck = *arg1;
    local_10n = local_Ck[0] - local_Ck[4];
    local_4i[0] = (int)((float)local_10n * arg2 + (float)(local_14a = local_Ck[4]));
    local_18c = local_Ck[1] - local_Ck[5];
    local_4i[1] = (int)((float)local_18c * arg2 + (float)(local_1Ch = local_Ck[5]));
    local_20d = local_Ck[2] - local_Ck[6];
    local_4i[2] = (int)((float)local_20d * arg2 + (float)(local_24f = local_Ck[6]));
    local_28i = local_Ck[3] - local_Ck[7];
    local_4i[3] = (int)((float)local_28i * arg2 + (float)(local_2C = local_Ck[7]));
    *arg3 = *(int *)local_4i;
}

/* @draft 0x0065D3CB ff7 func_0065D3CB */
void func_0065D3CB(int arg0, int arg1, float arg2, int arg3)
{
    float local_18;
    float local_14g;
    float local_10e;
    float local_Cg;
    float local_8g;
    float local_4i;

    *(Block8 *)&local_10e = *(Block8 *)arg0;
    *(Block8 *)&local_18 = *(Block8 *)arg1;
    local_8g = (local_18 - local_10e) * arg2 + local_10e;
    local_4i = (local_14g - local_Cg) * arg2 + local_Cg;
    *(Block8 *)arg3 = *(Block8 *)&local_8g;
}

/* @draft 0x0065D41D ff7 func_0065D41D */
void func_0065D41D(S_0065D41D_8 *arg0, S_0065D41D_C *arg1, float arg2, S_0065D41D_14 *arg3)
{
    arg3->f00 = (arg1->f00 - arg0->f00) * arg2 + arg0->f00;
    arg3->f04 = (arg1->f04 - arg0->f04) * arg2 + arg0->f04;
    arg3->f08 = 0;
    arg3->f0C = (arg1->f0C - arg0->f0C) * arg2 + arg0->f0C;
}

/* @draft 0x0065D479 ff7 func_0065D479 */
void func_0065D479(int arg0, int arg1, int arg2)
{
    func_0065D492(arg0, arg1, arg2);
}

/* WHAT IT DOES: Multiplies a point by a matrix.
 * HOW: Each of the four results is the sum over a column of the matrix, with the last row added. Hand-
 *      written assembly in the original.
 * Entry: arg0 = the matrix, four rows of four; arg1 = x, y, z; arg2 = where the result goes
 * Exit: arg2 holds x, y, z, w */
/* @draft 0x0065D492 ff7 func_0065D492 */
void func_0065D492(int arg0, int arg1, int arg2)
{
    float *local_Cf;
    float *local_8c;
    float *local_4h;

    local_4h = (float *)arg0;
    local_8c = (float *)arg1;
    local_Cf = (float *)arg2;
    local_Cf[0] = local_8c[0] * local_4h[0] + local_8c[1] * local_4h[4] + local_8c[2] * local_4h[8] + local_4h[12];
    local_Cf[1] = local_8c[0] * local_4h[1] + local_8c[1] * local_4h[5] + local_8c[2] * local_4h[9] + local_4h[13];
    local_Cf[2] = local_8c[0] * local_4h[2] + local_8c[1] * local_4h[6] + local_8c[2] * local_4h[10] + local_4h[14];
    local_Cf[3] = local_8c[0] * local_4h[3] + local_8c[1] * local_4h[7] + local_8c[2] * local_4h[11] + local_4h[15];
}

/* WHAT IT DOES: Divides a point by its depth.
 * HOW: Works out 1 / w once and multiplies by it. Hand-written assembly in the original.
 * Entry: arg0 = x, y, z, w; arg1 = where the result goes
 * Exit: arg1 holds x / w, y / w, z / w, 1 / w */
/* @draft 0x0065D51C ff7 func_0065D51C */
void func_0065D51C(int arg0, int arg1)
{
    float local_Cf;
    float *local_8c;
    float *local_4h;

    local_4h = (float *)arg0;
    local_8c = (float *)arg1;
    local_Cf = 1.0f / local_4h[3];
    local_8c[0] = local_4h[0] * local_Cf;
    local_8c[1] = local_4h[1] * local_Cf;
    local_8c[2] = local_4h[2] * local_Cf;
    local_8c[3] = local_Cf;
}

/* @draft 0x0065D556 ff7 Object::func_0065D556 */
void Object::func_0065D556(void)
{
    int local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0066070A(14, 1, local_4i);
    for (local_8a = 0; local_8a < ((S_0065D556_mC *)this)->f00; local_8a++) {
        if (((S_0065D556_mC *)this)->f0C[local_8a]) {
            func_0066E00A((S_00428FFC_mC *)((S_0065D556_mC *)this)->f08[local_8a], local_4i);
            ((S_0065D556_mC *)this)->f0C[local_8a] = 0;
        }
        if (((S_0065D556_mC *)this)->f14[local_8a]) {
            func_0066E00A((S_00428FFC_mC *)((S_0065D556_mC *)this)->f10[local_8a], local_4i);
            ((S_0065D556_mC *)this)->f14[local_8a] = 0;
        }
    }
    func_0066070A(14, 0, local_4i);
}

/* @draft 0x0065D61C ff7 Object::func_0065D61C */
void Object::func_0065D61C(void)
{
    int local_14i;
    int *local_10d;
    int local_Cf;
    int *local_8f;
    int local_4i;

    for (local_4i = 0; local_4i < ((S_0065D61C_m18 *)this)->f00; local_4i++) {
        if (((S_0065D61C_m18 *)this)->f08[local_4i]) {
            func_00670996((S_00428FFC_mC *)((S_0065D61C_m18 *)this)->f08[local_4i]);
        }
        if (((S_0065D61C_m18 *)this)->f10[local_4i]) {
            func_00670996((S_00428FFC_mC *)((S_0065D61C_m18 *)this)->f10[local_4i]);
        }
    }
    local_8f = ((S_0065D61C_m18 *)this)->f08;
    func_0065E70A((int)local_8f);
    local_Cf = ((S_0065D61C_m18 *)this)->f0C;
    func_0065E70A(local_Cf);
    local_10d = ((S_0065D61C_m18 *)this)->f10;
    func_0065E70A((int)local_10d);
    local_14i = ((S_0065D61C_m18 *)this)->f14;
    func_0065E70A(local_14i);
}
