#include "game.h"

/* @draft 0x00729520 ff7 Object::func_00729520 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00729520_m78 *Object::func_00729520(void)
{
    int local_74d;
    int local_70l[28];

    local_74d = 0;
    memset((char *)(int)local_70l, 0, 112);
    ((S_00729520_m78 *)this)->f118 = func_00675C8B();
    ((S_00729520_m78 *)this)->f11C = ((S_00729520_m78 *)this)->f118->f2E0;
    ((S_00729520_m78 *)this)->f50 = ((S_00729520_m78 *)this)->f118->f2FC;
    ((S_00729520_m78 *)this)->f94 = (float *)((int)((S_00729520_m78 *)this)->f118 + 0x890);
    func_0067CEAA(((S_00729520_m78 *)this)->f94, (S_0067CD44_C *)((int)this + 216));
    func_00673D06(4, (S_00673C7E_8 *)(int)&local_74d);
    ((S_00729520_m78 *)this)->f00 = func_00670A6F(1, 2, (S_00673C7E_8 *)(int)&local_74d, 0, ((S_00729520_m78 *)this)->f118->f910);
    ((S_00729520_m78 *)this)->f08 = func_00670A6F(1, 10, (S_00673C7E_8 *)(int)&local_74d, 0, ((S_00729520_m78 *)this)->f118->f910);
    return (S_00729520_m78 *)this;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00729611 ff7 Object::func_00729611 */
void Object::func_00729611(void)
{
    func_00670996(((S_00729611_m4 *)this)->f00);
    func_00670996(((S_00729611_m4 *)this)->f08);
}

/* @draft 0x00729639 ff7 Object::func_00729639 */
void Object::func_00729639(int arg0)
{
    *(Block64 *)((char *)this + 16) = *(Block64 *)arg0;
    func_0066C3F4((int)this + 16, ((S_00729639_m4 *)this)->f50, (int)this + 84);
    func_0066C3F4((int)this + 84, ((S_00729639_m4 *)this)->f94, (int)this + 152);
}

/* WHAT IT DOES: Multiplies a point by a matrix.
 * HOW: Each of the four results is the sum over a column of the matrix, with the last row added. Hand-
 *      written assembly in the original.
 * Entry: arg0 = the matrix, four rows of four; arg1 = x, y, z; arg2 = where the result goes
 * Exit: arg2 holds x, y, z, w */
/* @draft 0x0072969A ff7 func_0072969A */
void func_0072969A(int arg0, int arg1, int arg2)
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

/* @draft 0x00729724 ff7 Object::func_00729724 */
void Object::func_00729724(int arg0, int arg1)
{
    func_0072969A((int)this + 152, arg0, arg1);
}

/* WHAT IT DOES: Divides a point by its depth.
 * HOW: Works out 1 / w once and multiplies by it. Hand-written assembly in the original.
 * Entry: arg0 = x, y, z, w; arg1 = where the result goes
 * Exit: arg1 holds x / w, y / w, z / w, 1 / w */
/* @draft 0x0072974B ff7 Object::func_0072974B */
void Object::func_0072974B(int arg0, int arg1)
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

/* @draft 0x0072978C ff7 Object::func_0072978C */
void Object::func_0072978C(int arg0, int arg1)
{
    int local_10m[4];

    this->func_00729724(arg0, (int)local_10m);
    this->func_0072974B((int)local_10m, arg1);
}

/* WHAT IT DOES: Cuts a triangle at the near side of the view.
 * HOW: Counts the corners nearer than 0.5. With one or two of them outside, new corners are made on the
 *      edges that cross the limit, with a colour between those of the two ends.
 * Entry: arg0 = three corners; arg1 = their colours; arg2 = where the corners go; arg3 = where the colours
 *      go; arg4 = where 1 / w goes
 * Exit: returns the number of corners left: 0, 3 or 4 */
/* @implements 0x007297BB ff7 Object::func_007297BB */
int Object::func_007297BB(S_007297BB_8 *arg0, int *arg1, int arg2, int *arg3, int *arg4)
{
    float local_B8b;
    float local_B4b;
    float local_B0c;
    float local_ACf;
    float local_A8c;
    float local_A4p;
    float local_A0p;
    float local_9Ci;
    float local_98g;
    int local_94g;
    float local_90g;
    float local_8Cg;
    float local_88d;
    float local_84d;
    int local_80f;
    float local_7C;
    float local_78e;
    float local_74;
    int local_70c;
    float local_6Cf;
    int local_68d;
    int local_64d;
    int local_60d;
    int local_5Cd;
    float local_58a;
    float local_54b;
    float local_50b;
    float local_4C;
    int local_48o;
    float local_44;
    int local_40p;
    int local_3Cd;
    float local_38p;
    float local_34a;
    int local_30n;
    float local_2Ca;
    int local_28n;
    int local_24o;
    int local_20o;
    float local_1C;
    int local_18l;
    int local_14;
    int local_10l;
    int local_Cl;
    int local_8i;
    int local_4i;

    local_14 = 0;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        *(int *)((char *)&local_10l + local_4i * 4) = *(float *)((char *)arg0 + local_4i * 16 + 8) < 0.5f;
        if (*(int *)((char *)&local_10l + local_4i * 4)) {
            local_14++;
        }
    }
    if (!local_14) {
        for (local_18l = 0; local_18l < 3; local_18l++) {
            local_1C = 1.0f / *(float *)((char *)arg0 + local_18l * 16 + 12);
            *(Block16 *)((char *)arg2 + local_18l * 16) = *(Block16 *)((char *)arg0 + local_18l * 16);
            arg3[local_18l] = arg1[local_18l];
            arg4[local_18l] = *(int *)&local_1C;
        }
        return 3;
    }
    if (local_14 == 1) {
        if (local_10l) {
            local_40p = 0;
            local_28n = 1;
            local_3Cd = 2;
        }
        if (local_Cl) {
            local_40p = 1;
            local_28n = 2;
            local_3Cd = 0;
        }
        if (local_8i) {
            local_40p = 2;
            local_28n = 0;
            local_3Cd = 1;
        }
        local_54b = (0.5f - *(float *)((char *)arg0 + local_40p * 16 + 8)) / (*(float *)((char *)arg0 + local_28n * 16 + 8) - *(float *)((char *)arg0 + local_40p * 16 + 8));
        local_58a = (0.5f - *(float *)((char *)arg0 + local_40p * 16 + 8)) / (*(float *)((char *)arg0 + local_3Cd * 16 + 8) - *(float *)((char *)arg0 + local_40p * 16 + 8));
        local_50b = *(float *)((char *)arg0 + local_40p * 16) + (*(float *)((char *)arg0 + local_28n * 16) - *(float *)((char *)arg0 + local_40p * 16)) * local_54b;
        local_4C = *(float *)((char *)arg0 + local_40p * 16 + 4) + (*(float *)((char *)arg0 + local_28n * 16 + 4) - *(float *)((char *)arg0 + local_40p * 16 + 4)) * local_54b;
        local_44 = *(float *)((char *)arg0 + local_40p * 16 + 12) + (*(float *)((char *)arg0 + local_28n * 16 + 12) - *(float *)((char *)arg0 + local_40p * 16 + 12)) * local_54b;
        local_48o = 0x3f000000;
        local_38p = *(float *)((char *)arg0 + local_40p * 16) + (*(float *)((char *)arg0 + local_3Cd * 16) - *(float *)((char *)arg0 + local_40p * 16)) * local_58a;
        local_34a = *(float *)((char *)arg0 + local_40p * 16 + 4) + (*(float *)((char *)arg0 + local_3Cd * 16 + 4) - *(float *)((char *)arg0 + local_40p * 16 + 4)) * local_58a;
        local_2Ca = *(float *)((char *)arg0 + local_40p * 16 + 12) + (*(float *)((char *)arg0 + local_3Cd * 16 + 12) - *(float *)((char *)arg0 + local_40p * 16 + 12)) * local_58a;
        local_30n = 0x3f000000;
        ((int (*)(int, int, int, int))func_0072A20C)(local_40p * 4 + (int)arg1, local_28n * 4 + (int)arg1, *(int *)&local_54b, (int)&local_24o);
        ((int (*)(int, int, int, int))func_0072A20C)(local_40p * 4 + (int)arg1, local_3Cd * 4 + (int)arg1, *(int *)&local_58a, (int)&local_20o);
        if (!local_40p) {
            *(Block16 *)arg2 = *(Block16 *)&local_50b;
            *arg3 = local_24o;
            *(Block16 *)((char *)arg2 + 16) = *(Block16 *)((char *)arg0 + 16);
            arg3[1] = arg1[1];
            *(Block16 *)((char *)arg2 + 32) = *(Block16 *)((char *)arg0 + 32);
            arg3[2] = arg1[2];
            *(Block16 *)((char *)arg2 + 48) = *(Block16 *)&local_38p;
            arg3[3] = local_20o;
            return 4;
        }
        if (local_40p == 1) {
            *(Block16 *)arg2 = *(Block16 *)arg0;
            *arg3 = *arg1;
            *(Block16 *)((char *)arg2 + 16) = *(Block16 *)&local_38p;
            arg3[1] = local_20o;
            *(Block16 *)((char *)arg2 + 32) = *(Block16 *)&local_50b;
            arg3[2] = local_24o;
            *(Block16 *)((char *)arg2 + 48) = *(Block16 *)((char *)arg0 + 32);
            arg3[3] = arg1[2];
            return 4;
        }
        *(Block16 *)arg2 = *(Block16 *)arg0;
        *arg3 = *arg1;
        *(Block16 *)((char *)arg2 + 16) = *(Block16 *)((char *)arg0 + 16);
        arg3[1] = arg1[1];
        *(Block16 *)((char *)arg2 + 32) = *(Block16 *)&local_38p;
        arg3[2] = local_20o;
        *(Block16 *)((char *)arg2 + 48) = *(Block16 *)&local_50b;
        arg3[3] = local_24o;
        return 4;
    }
    if (local_14 == 2) {
        if (!local_10l) {
            local_94g = 0;
            local_60d = 1;
            local_68d = 2;
        } else if (!local_Cl) {
            local_94g = 1;
            local_60d = 2;
            local_68d = 0;
        } else {
            local_94g = 2;
            local_60d = 0;
            local_68d = 1;
        }
        local_8Cg = (0.5f - *(float *)((char *)arg0 + local_60d * 16 + 8)) / (*(float *)((char *)arg0 + local_94g * 16 + 8) - *(float *)((char *)arg0 + local_60d * 16 + 8));
        local_90g = (0.5f - *(float *)((char *)arg0 + local_68d * 16 + 8)) / (*(float *)((char *)arg0 + local_94g * 16 + 8) - *(float *)((char *)arg0 + local_68d * 16 + 8));
        local_88d = *(float *)((char *)arg0 + local_60d * 16) + (*(float *)((char *)arg0 + local_94g * 16) - *(float *)((char *)arg0 + local_60d * 16)) * local_8Cg;
        local_84d = *(float *)((char *)arg0 + local_60d * 16 + 4) + (*(float *)((char *)arg0 + local_94g * 16 + 4) - *(float *)((char *)arg0 + local_60d * 16 + 4)) * local_8Cg;
        local_7C = *(float *)((char *)arg0 + local_60d * 16 + 12) + (*(float *)((char *)arg0 + local_94g * 16 + 12) - *(float *)((char *)arg0 + local_60d * 16 + 12)) * local_8Cg;
        local_80f = 0x3f000000;
        local_78e = *(float *)((char *)arg0 + local_68d * 16) + (*(float *)((char *)arg0 + local_94g * 16) - *(float *)((char *)arg0 + local_68d * 16)) * local_90g;
        local_74 = *(float *)((char *)arg0 + local_68d * 16 + 4) + (*(float *)((char *)arg0 + local_94g * 16 + 4) - *(float *)((char *)arg0 + local_68d * 16 + 4)) * local_90g;
        local_6Cf = *(float *)((char *)arg0 + local_68d * 16 + 12) + (*(float *)((char *)arg0 + local_94g * 16 + 12) - *(float *)((char *)arg0 + local_68d * 16 + 12)) * local_90g;
        local_70c = 0x3f000000;
        ((int (*)(int, int, int, int))func_0072A20C)(local_60d * 4 + (int)arg1, local_94g * 4 + (int)arg1, *(int *)&local_8Cg, (int)&local_64d);
        ((int (*)(int, int, int, int))func_0072A20C)(local_68d * 4 + (int)arg1, local_94g * 4 + (int)arg1, *(int *)&local_90g, (int)&local_5Cd);
        if (!local_94g) {
            local_A0p = 1.0f / arg0->f0C;
            local_98g = 1.0f / local_7C;
            local_9Ci = 1.0f / local_6Cf;
            *(Block16 *)arg2 = *(Block16 *)arg0;
            *arg3 = *arg1;
            *(Block16 *)((char *)arg2 + 16) = *(Block16 *)&local_88d;
            arg3[1] = local_64d;
            *(Block16 *)((char *)arg2 + 32) = *(Block16 *)&local_78e;
            arg3[2] = local_5Cd;
            *arg4 = *(int *)&local_A0p;
            arg4[1] = *(int *)&local_98g;
            arg4[2] = *(int *)&local_9Ci;
            return 3;
        }
        if (local_94g == 1) {
            local_ACf = 1.0f / local_6Cf;
            local_A4p = 1.0f / arg0->f1C;
            local_A8c = 1.0f / local_7C;
            *(Block16 *)arg2 = *(Block16 *)&local_78e;
            *arg3 = local_5Cd;
            *(Block16 *)((char *)arg2 + 16) = *(Block16 *)((char *)arg0 + 16);
            arg3[1] = arg1[1];
            *(Block16 *)((char *)arg2 + 32) = *(Block16 *)&local_88d;
            arg3[2] = local_64d;
            *arg4 = *(int *)&local_ACf;
            arg4[1] = *(int *)&local_A4p;
            arg4[2] = *(int *)&local_A8c;
            return 3;
        }
        local_B8b = 1.0f / local_7C;
        local_B0c = 1.0f / local_6Cf;
        local_B4b = 1.0f / arg0->f2C;
        *(Block16 *)arg2 = *(Block16 *)&local_88d;
        *arg3 = local_64d;
        *(Block16 *)((char *)arg2 + 16) = *(Block16 *)&local_78e;
        arg3[1] = local_5Cd;
        *(Block16 *)((char *)arg2 + 32) = *(Block16 *)((char *)arg0 + 32);
        arg3[2] = arg1[2];
        *arg4 = *(int *)&local_B8b;
        arg4[1] = *(int *)&local_B0c;
        arg4[2] = *(int *)&local_B4b;
        return 3;
    }
    return 0;
}

/* @draft 0x0072A20C ff7 func_0072A20C */
void func_0072A20C(int *arg0, int *arg1, float arg2, int *arg3)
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

/* WHAT IT DOES: Cuts a triangle of one colour at the near side of the view.
 * HOW: As func_007297BB does, but there are no colours to work out.
 * Entry: arg0 = three corners; arg1 = where the corners go
 * Exit: returns the number of corners left: 0, 3 or 4 */
/* @implements 0x0072A2FA ff7 Object::func_0072A2FA */
int Object::func_0072A2FA(S_0072A2FA_8 *arg0, int arg1)
{
    int local_80i;
    float local_7Cl;
    float local_78i;
    float local_74j;
    float local_70;
    int local_6Cj;
    float local_68h;
    float local_64h;
    float local_60e;
    int local_5Ch;
    float local_58f;
    int local_54f;
    int local_50c;
    float local_4Cf;
    float local_48d;
    float local_44d;
    float local_40b;
    int local_3Ce;
    float local_38b;
    int local_34c;
    int local_30p;
    float local_2Cc;
    float local_28a;
    int local_24a;
    float local_20n;
    int local_1Ca;
    int local_18o;
    int local_14o;
    int local_10l;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_14o = 0;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        *(int *)((char *)&local_10l + local_4i * 4) = arg0[local_4i].f08 < 0.5f;
        if (*(int *)((char *)&local_10l + local_4i * 4)) {
            local_14o++;
        }
    }
    if (!local_14o) {
        for (local_18o = 0; local_18o < 3; local_18o++) {
            *(Block16 *)((char *)arg1 + local_18o * 16) = *(Block16 *)((char *)arg0 + local_18o * 16);
        }
        return 3;
    }
    if (local_14o == 1) {
        if (local_10l) {
            local_34c = 0;
            local_1Ca = 1;
            local_30p = 2;
        }
        if (local_Ck) {
            local_34c = 1;
            local_1Ca = 2;
            local_30p = 0;
        }
        if (local_8i) {
            local_34c = 2;
            local_1Ca = 0;
            local_30p = 1;
        }
        local_48d = (0.5f - arg0[local_34c].f08) / (arg0[local_1Ca].f08 - arg0[local_34c].f08);
        local_4Cf = (0.5f - arg0[local_34c].f08) / (arg0[local_30p].f08 - arg0[local_34c].f08);
        local_44d = arg0[local_34c].f00 + (arg0[local_1Ca].f00 - arg0[local_34c].f00) * local_48d;
        local_40b = arg0[local_34c].f04 + (arg0[local_1Ca].f04 - arg0[local_34c].f04) * local_48d;
        local_38b = arg0[local_34c].f0C + (arg0[local_1Ca].f0C - arg0[local_34c].f0C) * local_48d;
        local_3Ce = 0x3f000000;
        local_2Cc = arg0[local_34c].f00 + (arg0[local_30p].f00 - arg0[local_34c].f00) * local_4Cf;
        local_28a = arg0[local_34c].f04 + (arg0[local_30p].f04 - arg0[local_34c].f04) * local_4Cf;
        local_20n = arg0[local_34c].f0C + (arg0[local_30p].f0C - arg0[local_34c].f0C) * local_4Cf;
        local_24a = 0x3f000000;
        if (!local_34c) {
            *(Block16 *)arg1 = *(Block16 *)&local_44d;
            *(Block16 *)((char *)arg1 + 16) = *(Block16 *)((char *)arg0 + 16);
            *(Block16 *)((char *)arg1 + 32) = *(Block16 *)((char *)arg0 + 32);
            *(Block16 *)((char *)arg1 + 48) = *(Block16 *)&local_2Cc;
            return 4;
        }
        if (local_34c == 1) {
            *(Block16 *)arg1 = *(Block16 *)arg0;
            *(Block16 *)((char *)arg1 + 16) = *(Block16 *)&local_2Cc;
            *(Block16 *)((char *)arg1 + 32) = *(Block16 *)&local_44d;
            *(Block16 *)((char *)arg1 + 48) = *(Block16 *)((char *)arg0 + 32);
            return 4;
        }
        *(Block16 *)arg1 = *(Block16 *)arg0;
        *(Block16 *)((char *)arg1 + 16) = *(Block16 *)((char *)arg0 + 16);
        *(Block16 *)((char *)arg1 + 32) = *(Block16 *)&local_2Cc;
        *(Block16 *)((char *)arg1 + 48) = *(Block16 *)&local_44d;
        return 4;
    }
    if (local_14o == 2) {
        if (!local_10l) {
            local_80i = 0;
            local_50c = 1;
            local_54f = 2;
        } else if (!local_Ck) {
            local_80i = 1;
            local_50c = 2;
            local_54f = 0;
        } else {
            local_80i = 2;
            local_50c = 0;
            local_54f = 1;
        }
        local_78i = (0.5f - arg0[local_50c].f08) / (arg0[local_80i].f08 - arg0[local_50c].f08);
        local_7Cl = (0.5f - arg0[local_54f].f08) / (arg0[local_80i].f08 - arg0[local_54f].f08);
        local_74j = arg0[local_50c].f00 + (arg0[local_80i].f00 - arg0[local_50c].f00) * local_78i;
        local_70 = arg0[local_50c].f04 + (arg0[local_80i].f04 - arg0[local_50c].f04) * local_78i;
        local_68h = arg0[local_50c].f0C + (arg0[local_80i].f0C - arg0[local_50c].f0C) * local_78i;
        local_6Cj = 0x3f19999a;
        local_64h = arg0[local_54f].f00 + (arg0[local_80i].f00 - arg0[local_54f].f00) * local_7Cl;
        local_60e = arg0[local_54f].f04 + (arg0[local_80i].f04 - arg0[local_54f].f04) * local_7Cl;
        local_58f = arg0[local_54f].f0C + (arg0[local_80i].f0C - arg0[local_54f].f0C) * local_7Cl;
        local_5Ch = 0x3f19999a;
        if (!local_80i) {
            *(Block16 *)arg1 = *(Block16 *)arg0;
            *(Block16 *)((char *)arg1 + 16) = *(Block16 *)&local_74j;
            *(Block16 *)((char *)arg1 + 32) = *(Block16 *)&local_64h;
            return 3;
        }
        if (local_80i == 1) {
            *(Block16 *)arg1 = *(Block16 *)&local_64h;
            *(Block16 *)((char *)arg1 + 16) = *(Block16 *)((char *)arg0 + 16);
            *(Block16 *)((char *)arg1 + 32) = *(Block16 *)&local_74j;
            return 3;
        }
        *(Block16 *)arg1 = *(Block16 *)&local_74j;
        *(Block16 *)((char *)arg1 + 16) = *(Block16 *)&local_64h;
        *(Block16 *)((char *)arg1 + 32) = *(Block16 *)((char *)arg0 + 32);
        return 3;
    }
    return 0;
}

/* @draft 0x0072AA4D ff7 Object::func_0072AA4D */
void Object::func_0072AA4D(S_007297BB_8 *arg0, int *arg1)
{
    S_0072AA4D_mDC *local_DCd;
    float local_D8a;
    float local_D4b;
    float local_D0c;
    S_0072AA4D_mCC *local_CCc;
    float local_C8o;
    float local_C4a;
    float local_C0;
    S_0072AA4D_mBC *local_BCa;
    float local_B8n;
    float local_B4o;
    float local_B0o;
    float local_ACb;
    int local_A8l;
    float local_A4l;
    int local_A0m;
    int *local_9Cf;
    int local_98p;
    S_0072AA4D_m94 *local_94p;
    int local_90a;
    int local_8C;
    int local_88n;
    int local_84;
    int local_80o;
    int local_7Cc;
    S_00428FFC_mC *local_78o;
    float local_74m;
    int local_70m;
    S_0072AA4D_m94 *local_6Ca;
    S_00428FFC_mC *local_68n;
    int local_64k[3];
    float local_58k[13];
    int local_24m;
    float local_20m[4];
    int local_10m[4];

    local_24m = this->func_007297BB(arg0, arg1, (int)local_64k, (int *)(int)local_10m, (int *)(int)local_20m);
    if (local_24m == 3) {
        local_68n = ((S_0072AA4D_mE0 *)this)->f00;
        if (func_0066DC3B(1, local_68n)) {
            local_6Ca = (S_0072AA4D_m94 *)local_68n->f70;
            local_70m = 0;
            while (local_70m < 3) {
                local_74m = local_20m[local_70m];
                local_6Ca->f10 = local_10m[local_70m];
                ((S_0072AA4D_mE0 *)this)->f04 = 1;
                local_BCa = (S_0072AA4D_mBC *)((int)local_64k + local_70m * 16);
                local_B0o = local_BCa->f00 * local_74m;
                local_B4o = local_BCa->f04 * local_74m;
                local_B8n = local_BCa->f08 * local_74m;
                local_6Ca->f00 = *(int *)&local_B0o;
                local_6Ca->f04 = *(int *)&local_B4o;
                local_6Ca->f08 = *(int *)&local_B8n;
                local_6Ca->f0C = *(int *)&local_74m;
                local_70m++;
                *(int *)&local_6Ca += 32;
            }
        }
    } else if (local_24m == 4) {
        local_90a = 0;
        local_8C = 1;
        local_88n = 2;
        local_84 = 0;
        local_80o = 2;
        local_7Cc = 3;
        local_78o = ((S_0072AA4D_mE0 *)this)->f00;
        if (func_0066DC3B(2, local_78o)) {
            local_9Cf = (int *)(int)&local_90a;
            local_94p = (S_0072AA4D_m94 *)local_78o->f70;
            for (local_98p = 0; local_98p < 4; local_98p++) {
                local_20m[local_98p] = 1.0f / *(float *)((char *)local_58k + local_98p * 16);
            }
            for (local_98p = 0; local_98p < 3; local_98p++) {
                local_A0m = *local_9Cf;
                local_9Cf++;
                local_A4l = local_20m[local_A0m];
                local_94p->f10 = local_10m[local_A0m];
                local_CCc = (S_0072AA4D_mCC *)((int)local_64k + local_A0m * 16);
                local_C0 = local_CCc->f00 * local_A4l;
                local_C4a = local_CCc->f04 * local_A4l;
                local_C8o = local_CCc->f08 * local_A4l;
                local_94p->f00 = *(int *)&local_C0;
                local_94p->f04 = *(int *)&local_C4a;
                local_94p->f08 = *(int *)&local_C8o;
                local_94p->f0C = *(int *)&local_A4l;
                *(int *)&local_94p += 32;
            }
            *(int *)((char *)local_78o + 112) += (int)local_78o->f40;
            local_94p = (S_0072AA4D_m94 *)local_78o->f70;
            for (local_98p = 0; local_98p < 3; local_98p++) {
                local_A8l = *local_9Cf;
                local_9Cf++;
                local_ACb = local_20m[local_A8l];
                local_94p->f10 = local_10m[local_A8l];
                local_DCd = (S_0072AA4D_mDC *)((int)local_64k + local_A8l * 16);
                local_D0c = local_DCd->f00 * local_ACb;
                local_D4b = local_DCd->f04 * local_ACb;
                local_D8a = local_DCd->f08 * local_ACb;
                local_94p->f00 = *(int *)&local_D0c;
                local_94p->f04 = *(int *)&local_D4b;
                local_94p->f08 = *(int *)&local_D8a;
                local_94p->f0C = *(int *)&local_ACb;
                *(int *)&local_94p += 32;
            }
            ((S_0072AA4D_mE0 *)this)->f04 = 1;
        }
    }
}

/* @draft 0x0072AE6B ff7 Object::func_0072AE6B */
void Object::func_0072AE6B(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    int local_3Cn;
    int local_38g;
    int local_34i;
    int local_30f;
    int local_2Cj;
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    *(Block16 *)&local_3Cn = *(Block16 *)arg0;
    *(Block16 *)&local_2Cj = *(Block16 *)arg1;
    *(Block16 *)&local_1Cf = *(Block16 *)arg2;
    local_Cj = arg3;
    local_8h = arg4;
    local_4i = arg5;
    this->func_0072AA4D((S_007297BB_8 *)(int)&local_3Cn, (int *)(int)&local_Cj);
}

/* @draft 0x0072AEEA ff7 Object::func_0072AEEA */
void Object::func_0072AEEA(S_0072AEEA_8 *arg0, S_0072AEEA_C *arg1, S_0072AEEA_10 *arg2, S_0072AEEA_14 *arg3, int arg4)
{
    S_0072AEEA_mDC *local_DCd;
    int local_D8a;
    int local_D4b;
    int local_D0c;
    int local_CCf;
    int local_C8o;
    int local_C4p;
    S_0072AEEA_mC0 *local_C0;
    int local_BCd;
    int local_B8a;
    int local_B4n;
    int local_B0n;
    int local_ACb;
    int local_A8o;
    int local_A4o;
    int local_A0l[16];
    int local_60c;
    S_0072AEEA_m5C *local_5Cg;
    int local_58d;
    int local_54d;
    int local_50a;
    int local_4Cd;
    int local_48b;
    int local_44b;
    int local_40c;
    int local_3Cc;
    int local_38;
    int local_34a;
    int local_30a;
    int local_2Cd;
    int local_28n;
    int local_24n;
    int local_20o;
    int local_1C;
    int local_18o;
    int local_14;
    int local_10l;
    int local_Cl;
    int local_8i;
    int local_4i;

    if (arg0->f08 < 0.5f && (arg1->f08 < 0.5f && (arg2->f08 < 0.5f && arg3->f08 < 0.5f))) {
        local_4i = 0;
    } else if (arg0->f08 < 0.5f || (arg1->f08 < 0.5f || (arg2->f08 < 0.5f || arg3->f08 < 0.5f))) {
        local_4i = 1;
    } else {
        local_4i = 2;
    }
    if (!local_4i) {
    } else {
        local_44b = arg0->f00;
        local_40c = arg0->f04;
        local_3Cc = *(int *)((char *)arg0 + 8);
        local_38 = arg0->f0C;
        local_34a = arg2->f00;
        local_30a = arg2->f04;
        local_2Cd = *(int *)((char *)arg2 + 8);
        local_28n = arg2->f0C;
        local_24n = arg1->f00;
        local_20o = arg1->f04;
        local_1C = *(int *)((char *)arg1 + 8);
        local_18o = arg1->f0C;
        local_14 = arg3->f00;
        local_10l = arg3->f04;
        local_Cl = *(int *)((char *)arg3 + 8);
        local_8i = arg3->f0C;
        if (local_4i == 2) {
            if (func_0066DC3B(1, ((S_0072AEEA_mE0 *)this)->f08)) {
                for (local_48b = 0; local_48b < 4; local_48b++) {
                    this->func_0072974B((int)&local_44b + local_48b * 16, (int)&local_58d);
                    local_5Cg = (S_0072AEEA_m5C *)((int)((S_0072AEEA_mE0 *)this)->f08->f70 + local_48b * 32);
                    local_5Cg->f00 = local_58d;
                    local_5Cg->f04 = local_54d;
                    local_5Cg->f08 = local_50a;
                    local_5Cg->f0C = local_4Cd;
                    local_5Cg->f10 = arg4;
                }
                ((S_0072AEEA_mE0 *)this)->f0C = 1;
            }
        } else {
            for (local_60c = 0; local_60c < 2; local_60c++) {
                local_A4o = this->func_0072A2FA((S_0072A2FA_8 *)((int)&local_44b + local_60c * 16), (int)local_A0l);
                if (local_A4o == 3) {
                    if (func_0066DC3B(1, ((S_0072AEEA_mE0 *)this)->f00)) {
                        for (local_A8o = 0; local_A8o < 3; local_A8o++) {
                            local_BCd = local_60c ? 2 - local_A8o : local_A8o;
                            this->func_0072974B((int)local_A0l + local_A8o * 16, (int)&local_B8a);
                            local_C0 = (S_0072AEEA_mC0 *)((int)((S_0072AEEA_mE0 *)this)->f00->f70 + local_BCd * 32);
                            local_C0->f00 = local_B8a;
                            local_C0->f04 = local_B4n;
                            local_C0->f08 = local_B0n;
                            local_C0->f0C = local_ACb;
                            local_C0->f10 = arg4;
                        }
                    }
                    ((S_0072AEEA_mE0 *)this)->f04 = 1;
                } else if (local_A4o == 4) {
                    if (func_0066DC3B(1, ((S_0072AEEA_mE0 *)this)->f08)) {
                        for (local_C4p = 0; local_C4p < 4; local_C4p++) {
                            local_D8a = *(int *)((char *)D_00954200 + local_60c * 16 + local_C4p * 4);
                            this->func_0072974B((int)local_A0l + local_D8a * 16, (int)&local_D4b);
                            local_DCd = (S_0072AEEA_mDC *)((int)((S_0072AEEA_mE0 *)this)->f08->f70 + local_C4p * 32);
                            local_DCd->f00 = local_D4b;
                            local_DCd->f04 = local_D0c;
                            local_DCd->f08 = local_CCf;
                            local_DCd->f0C = local_C8o;
                            local_DCd->f10 = arg4;
                        }
                    }
                    ((S_0072AEEA_mE0 *)this)->f0C = 1;
                }
            }
        }
    }
}

/* @draft 0x0072B352 ff7 Object::func_0072B352 */
void Object::func_0072B352(void)
{
    if (((S_0072B352_m4 *)this)->f04) {
        func_0066E00A(((S_0072B352_m4 *)this)->f00, ((S_0072B352_m4 *)this)->f118);
        func_0066DFF5((S_0066EFC8_8 *)((S_0072B352_m4 *)this)->f00);
        ((S_0072B352_m4 *)this)->f04 = 0;
    }
    if (((S_0072B352_m4 *)this)->f0C) {
        func_0066E00A(((S_0072B352_m4 *)this)->f08, ((S_0072B352_m4 *)this)->f118);
        func_0066DFF5((S_0066EFC8_8 *)((S_0072B352_m4 *)this)->f08);
        ((S_0072B352_m4 *)this)->f0C = 0;
    }
}
