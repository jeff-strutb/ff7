/* @flags /Od /Ob1 */
#include "game.h"

/* @draft 0x00659E70 ff7 Object::func_00659E70 */
S_00659E70_m90 *Object::func_00659E70(void)
{
    int local_8Cj[16];
    float local_4Cf;
    float local_48b;
    float local_44m;
    int local_40m[16];

    ((S_00659E70_m90 *)this)->f00 = func_00675C8B();
    this->func_0065A033();
    local_4Cf = (float)-((S_00659E70_m90 *)this)->f18 * 1.0f;
    local_48b = (float)-((S_00659E70_m90 *)this)->f1C * 1.0f;
    local_44m = (float)-((S_00659E70_m90 *)this)->f20 * 1.0f;
    func_0066BF60((S_005EF440_m4 *)(int)local_8Cj);
    func_0067B421((S_0067B3D1_8 *)(int)&local_4Cf, (S_005EF440_m4 *)(int)local_8Cj);
    func_0067C291((int)local_8Cj, ((S_00659E70_m90 *)this)->f00);
    func_0066BF60((S_005EF440_m4 *)(int)local_40m);
    func_0067C30C((int)local_40m, ((S_00659E70_m90 *)this)->f00);
    func_00719020(((S_00659E70_m90 *)this)->f00);
    ((S_00659E70_m90 *)this)->fB0 = (float)(int)((S_00659E70_m90 *)this)->f00->f850;
    ((S_00659E70_m90 *)this)->fB4 = (float)(int)((S_00659E70_m90 *)this)->f00->f854;
    ((S_00659E70_m90 *)this)->fA8 = (float)(int)((S_00659E70_m90 *)this)->f00->f848;
    ((S_00659E70_m90 *)this)->fAC = (float)(int)((S_00659E70_m90 *)this)->f00->f84C;
    ((int (*)(int, int, int, int, int, int, int, int))func_0067C37E)(0x4260999a, 0x42480000, 0x471c4000, 0, 0, *(int *)((char *)this + 176), *(int *)((char *)this + 176), (int)((S_00659E70_m90 *)this)->f00);
    ((S_00659E70_m90 *)this)->fB8 = 0x471c0e00;
    ((S_00659E70_m90 *)this)->fBC = 0x38000000;
    return (S_00659E70_m90 *)this;
}

/* @draft 0x0065A033 ff7 Object::func_0065A033 */
void Object::func_0065A033(void)
{
    int unused_10c;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = Entry_00D76F64(32);
    if (local_4i >= D_00D76F5C) {
        local_8e = 0;
    } else {
        local_8e = D_00D76F58 + local_4i;
    }
    ((S_0065A033_m14 *)this)->f58 = local_8e;
    local_Cd = Entry_00D76F64(33);
    ((S_0065A033_m14 *)this)->f5C = local_Cd >= D_00D76F5C ? 0 : D_00D76F58 + local_Cd;
    if (D_00D76FE0 & 1) {
        ((S_0065A033_m14 *)this)->f04 = 7;
    } else if (D_00D76FE0 & 2) {
        ((S_0065A033_m14 *)this)->f04 = 6;
    } else {
        ((S_0065A033_m14 *)this)->f04 = 1;
    }
    ((S_0065A033_m14 *)this)->f18 = 0;
    ((S_0065A033_m14 *)this)->f1C = 0;
    ((S_0065A033_m14 *)this)->f20 = -0x7d0;
    ((S_0065A033_m14 *)this)->f08 = 0;
    ((S_0065A033_m14 *)this)->f0C = 0;
    ((S_0065A033_m14 *)this)->f10 = 0;
    ((S_0065A033_m14 *)this)->f28 = 0;
    ((S_0065A033_m14 *)this)->f2C = 0;
    ((S_0065A033_m14 *)this)->f30 = 0;
    ((S_0065A033_m14 *)this)->f38 = 0;
    ((S_0065A033_m14 *)this)->f3C = 0;
    ((S_0065A033_m14 *)this)->f40 = 0;
    ((S_0065A033_m14 *)this)->f48 = 0;
    ((S_0065A033_m14 *)this)->f4C = 0;
    ((S_0065A033_m14 *)this)->f50 = -500;
    ((S_0065A033_m14 *)this)->f88 = 0;
    ((S_0065A033_m14 *)this)->f9C = 0;
    ((S_0065A033_m14 *)this)->fA0 = 0;
    ((S_0065A033_m14 *)this)->fA2 = 0;
    ((S_0065A033_m14 *)this)->fA4 = 0;
}

/* @draft 0x0065A1CA ff7 Object::func_0065A1CA */
void Object::func_0065A1CA(int arg0, int arg1, int arg2)
{
    int local_4Ck;
    int local_48d;
    int local_44p;
    int local_40m[16];

    local_4Ck = arg0;
    local_48d = arg1;
    local_44p = arg2;
    func_0067B421((S_0067B3D1_8 *)(int)&local_4Ck, (S_005EF440_m4 *)(int)local_40m);
    func_0067C2BF((int)local_40m, (S_0067C2BF_C *)*(int *)this);
}

/* @draft 0x0065A20D ff7 Object::func_0065A20D */
void Object::func_0065A20D(int arg0, int arg1, int arg2)
{
    S_006612A9_C *local_4i;

    local_4i = D_00D76F50->f00;
    *(int *)((char *)local_4i + 48) = arg0;
    *(int *)((char *)local_4i + 52) = arg1;
    *(int *)((char *)local_4i + 56) = arg2;
}

/* @draft 0x0065A241 ff7 Object::func_0065A241 */
void Object::func_0065A241(int arg0, int arg1)
{
    int local_40m[16];

    if (!arg0) {
        ((int (*)(int, int))func_0067B4B3)(arg1, (int)local_40m);
    } else if (arg0 == 1) {
        ((int (*)(int, int))func_0067B511)(arg1, (int)local_40m);
    } else if (arg0 == 2) {
        ((int (*)(int, int))func_0067B56E)(arg1, (int)local_40m);
    }
    func_0067C2BF((int)local_40m, (S_0067C2BF_C *)*(int *)this);
}

/* @draft 0x0065A2A8 ff7 Object::func_0065A2A8 */
void Object::func_0065A2A8(void)
{
    int local_90i;
    int local_8Ci;
    int local_88g;
    int unused_84l;
    int local_80[8];
    int local_60d[16];
    float local_20b;
    float local_1Cf;
    float local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i[2];

    if (((S_0065A2A8_m94 *)this)->f04 == 7) {
        ((Object *)D_00D7EAB0)->func_00657ABB(D_00D76FF4 + 0x2300, 0, (S_006523B4_m20 *)(int)&local_90i, (S_00657ABB_14 *)(int)local_8i);
        func_0066239E((P_00B3F1F0 *)(int)local_8i, (S_00663133_8 *)(int)local_80);
        func_00660CBB((S_005D2B8F_C *)(int)local_80, (S_00660CBB_C *)(int)local_60d);
        func_0066BFAC((S_005EF440_m4 *)(int)local_60d);
        local_20b = (float)-local_90i * 1.0f;
        local_1Cf = (float)-(local_8Ci - 180) * 1.0f;
        local_18a = (float)-local_88g * 1.0f;
        func_0066C948((int)local_60d, (int)&local_20b, (int)&local_14n);
        *(Block64 *)D_00D76F50->f00 = *(Block64 *)local_60d;
        *(int *)((char *)D_00D76F50->f00 + 48) = local_14n;
        *(int *)((char *)D_00D76F50->f00 + 52) = local_10o;
        *(int *)((char *)D_00D76F50->f00 + 56) = local_Ck;
    } else if (((S_0065A2A8_m94 *)this)->f04 == 6) {
    } else {
        this->func_0065A3EC(D_00D76FE8);
    }
}

/* @draft 0x0065A3EC ff7 Object::func_0065A3EC */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::func_0065A3EC(int arg0)
{
    u8 local_424f;
    S_00650C1E_m18 *local_420g;
    int local_41Co[4];
    int local_40Co[2];
    int local_404i[2];
    int local_3FCo;
    int local_3F8l;
    int local_3F4m[78];
    s16 local_2BCf[2];
    S_0065A3EC_m2B4 *local_2B4p;
    int local_2B0a[20];
    s16 local_260i[2];
    int local_258e[8];
    int local_238[2];
    int local_230f[78];
    int local_F8;
    int local_F4l;
    int local_F0i;
    int local_ECl;
    int local_E8j;
    int local_E4j;
    s16 local_E0j[2];
    S_005D2B8F_C *local_D8g;
    s16 local_D4[2];
    int local_CCl[20];
    int local_7Cp[8];
    int local_5Cp;
    int local_58n;
    int local_54n;
    int local_50n;
    s16 local_4Cn[2];
    int local_44l;
    int local_40m[8];
    int local_20m[8];

    local_2BCf[0] = 0;
    local_2BCf[1] = 0;
    s16 local_2B8p[2] = {0};
    local_F0i = 0;
    local_ECl = 0;
    local_E8j = 0;
    memset((char *)(int)&local_E4j, 0, 4);
    local_5Cp = 0;
    local_58n = 0;
    local_54n = 0;
    memset((char *)(int)&local_50n, 0, 4);
    local_D4[0] = 0;
    local_D4[1] = 0;
    s16 local_D0i[2] = {0};
    local_E0j[0] = 0;
    local_E0j[1] = 0;
    s16 local_DC[2] = {0};
    local_260i[0] = 0;
    local_260i[1] = 0;
    s16 local_25C[2] = {0};
    local_4Cn[0] = 0;
    local_4Cn[1] = 0;
    s16 local_48[2] = {0};
    local_2B4p = 0;
    local_D8g = 0;
    local_F4l = 0;
    local_2B4p = (S_0065A3EC_m2B4 *)(local_F4l * 424 + (int)&D_00D7C9B8[0].f40);
    local_D8g = (S_005D2B8F_C *)D_00D7C9B8[local_F4l].f18;
    *(int *)((char *)&local_3FCo + local_F4l * 16) = local_D8g->f12 - ((S_0065A3EC_m428 *)this)->f18;
    *(int *)((char *)&local_3F8l + local_F4l * 16) = local_D8g->f16 - ((S_0065A3EC_m428 *)this)->f1C;
    *(int *)((char *)local_3F4m + local_F4l * 16) = local_D8g->f1A - ((S_0065A3EC_m428 *)this)->f20;
    local_CCl[local_F4l] = func_0065B409(*(int *)((char *)&local_3FCo + local_F4l * 16) * *(int *)((char *)&local_3FCo + local_F4l * 16) + *(int *)((char *)&local_3F8l + local_F4l * 16) * *(int *)((char *)&local_3F8l + local_F4l * 16) + *(int *)((char *)local_3F4m + local_F4l * 16) * *(int *)((char *)local_3F4m + local_F4l * 16));
    local_2B0a[local_F4l] = local_CCl[local_F4l] >> 5;
    func_00663370((P_00A21A58 *)((int)&local_3FCo + local_F4l * 16), (P_00A21A58 *)((int)local_238 + local_F4l * 16));
    local_44l = D_00D7EACC - (func_00662033(*(int *)((char *)local_230f + local_F4l * 16), *(int *)((char *)local_238 + local_F4l * 16)) - 0x400);
    if (local_44l > 0x800) {
        local_44l -= 0x1000;
    }
    if (local_44l < -0x800) {
        local_44l += 0x1000;
    }
    local_44l >>= 2;
    local_44l += 64;
    if (local_44l > 127) {
        local_44l = 127;
    }
    if (local_44l < 0) {
        local_44l = 0;
    }
    if (local_2B0a[local_F4l] > 90) {
        local_2B0a[local_F4l] = 90;
    }
    if (local_2B0a[local_F4l] < 0) {
        local_2B0a[local_F4l] = 0;
    }
    D_00D76F80 = 127 - local_2B0a[local_F4l];
    D_00D76F74 = 127 - local_2B0a[local_F4l];
    func_006519C6(local_44l, 2);
    func_006519C6(local_44l, 4);
    func_0065193D(D_00D76F80, 1);
    func_0065193D(D_00D76F80, 4);
    ((S_0065A3EC_m428 *)this)->f8C = local_CCl[0];
    ((S_0065A3EC_m428 *)this)->f94 = 0x7fffffff;
    ((S_0065A3EC_m428 *)this)->f98 = 0;
    for (local_F4l = 1; local_F4l <= 5; local_F4l++) {
        local_2B4p = (S_0065A3EC_m2B4 *)(local_F4l * 424 + (int)&D_00D7C9B8[0].f40);
        if (!D_00D7C9B8[local_F4l].f18) {
            continue;
        }
        local_D8g = (S_005D2B8F_C *)D_00D7C9B8[local_F4l].f18;
        *(int *)((char *)&local_3FCo + local_F4l * 16) = local_D8g->f12 - ((S_0065A3EC_m428 *)this)->f18;
        *(int *)((char *)&local_3F8l + local_F4l * 16) = local_D8g->f16 - ((S_0065A3EC_m428 *)this)->f1C;
        *(int *)((char *)local_3F4m + local_F4l * 16) = local_D8g->f1A - ((S_0065A3EC_m428 *)this)->f20;
        local_CCl[local_F4l] = func_0065B409(*(int *)((char *)&local_3FCo + local_F4l * 16) * *(int *)((char *)&local_3FCo + local_F4l * 16) + *(int *)((char *)&local_3F8l + local_F4l * 16) * *(int *)((char *)&local_3F8l + local_F4l * 16) + *(int *)((char *)local_3F4m + local_F4l * 16) * *(int *)((char *)local_3F4m + local_F4l * 16));
        local_2B0a[local_F4l] = local_CCl[local_F4l] >> 5;
        if (local_CCl[local_F4l] < ((S_0065A3EC_m428 *)this)->f8C && (local_F4l >= 1 && local_2B4p->f00 != 5)) {
            ((S_0065A3EC_m428 *)this)->f8C = local_CCl[local_F4l];
        }
        if (local_CCl[local_F4l] < ((S_0065A3EC_m428 *)this)->f94 && (local_F4l >= 2 && local_2B4p->f00 != 5)) {
            ((S_0065A3EC_m428 *)this)->f98 = local_F4l;
            ((S_0065A3EC_m428 *)this)->f94 = local_CCl[local_F4l];
        }
    }
    if (((S_0065A3EC_m428 *)this)->f98) {
        func_00663370((P_00A21A58 *)((int)&local_3FCo + ((S_0065A3EC_m428 *)this)->f98 * 16), (P_00A21A58 *)((int)local_238 + ((S_0065A3EC_m428 *)this)->f98 * 16));
        local_44l = D_00D7EACC - (func_00662033(*(int *)((char *)local_230f + ((S_0065A3EC_m428 *)this)->f98 * 16), *(int *)((char *)local_238 + ((S_0065A3EC_m428 *)this)->f98 * 16)) - 0x400);
        if (local_44l > 0x800) {
            local_44l -= 0x1000;
        }
        if (local_44l < -0x800) {
            local_44l += 0x1000;
        }
        local_44l >>= 2;
        local_44l += 64;
        if (local_44l > 127) {
            local_44l = 127;
        }
        if (local_44l < 0) {
            local_44l = 0;
        }
        if (local_2B0a[((S_0065A3EC_m428 *)this)->f98] > 90) {
            local_2B0a[((S_0065A3EC_m428 *)this)->f98] = 90;
        }
        if (local_2B0a[((S_0065A3EC_m428 *)this)->f98] < 0) {
            local_2B0a[((S_0065A3EC_m428 *)this)->f98] = 0;
        }
        D_00D76FB0 = 127 - local_2B0a[((S_0065A3EC_m428 *)this)->f98];
        func_006519C6(local_44l, 3);
        func_0065193D(D_00D76FB0, 3);
    } else {
        func_0065193D(0, 3);
    }
    local_2B4p = (S_0065A3EC_m2B4 *)&D_00D7C9B8[0].f40;
    ((S_0065A3EC_m428 *)this)->f88 = 0;
    if (((S_0065A3EC_m428 *)this)->f8C < 800) {
        ((S_0065A3EC_m428 *)this)->f88 = (800 - ((S_0065A3EC_m428 *)this)->f8C) / 4;
    }
    local_F8 = (local_2B4p->f20 - 0x55730) / 0x800;
    if (local_F8 < 0) {
        local_F8 = 0;
    }
    if (local_F8 > ((S_0065A3EC_m428 *)this)->f88) {
        ((S_0065A3EC_m428 *)this)->f88 = local_F8;
    }
    switch ((u32)((S_0065A3EC_m428 *)this)->f04) {
    case 1:
        local_260i[0] = -(local_2B4p->f18 >> 9) * 4 / 3;
        local_260i[1] = 85;
        local_25C[0] = local_2B4p->f20 >> 9;
        local_4Cn[0] = local_2B4p->f18 >> 8;
        local_4Cn[1] = 120;
        local_48[0] = local_2B4p->f20 >> 8;
        ((Object *)D_00D7EAB0)->func_00657ABB(arg0 + local_25C[0], local_260i[0], (S_006523B4_m20 *)((int)this + 24), (S_00657ABB_14 *)(int)local_E0j);
        ((Object *)D_00D7EAB0)->func_0065792F(arg0 + local_48[0], local_4Cn[0], (S_0065792F_10 *)((int)this + 40));
        ((S_0065A3EC_m428 *)this)->f1C -= local_260i[1];
        ((S_0065A3EC_m428 *)this)->f2C -= local_4Cn[1];
        ((S_0065A3EC_m428 *)this)->f2C += local_F8 * 2;
        break;
    case 4:
        this->func_0065B556(((S_0065A3EC_m428 *)this)->f70, ((S_0065A3EC_m428 *)this)->f68, (S_0065B556_10 *)((int)this + 116), 1);
        local_260i[0] = -(local_2B4p->f18 >> 9) * 4 / 3 + ((S_0065A3EC_m428 *)this)->f74;
        local_260i[1] = 85;
        local_25C[0] = (local_2B4p->f20 >> 9) + ((S_0065A3EC_m428 *)this)->f7C;
        local_4Cn[0] = local_2B4p->f18 >> 8;
        local_4Cn[1] = 120;
        local_48[0] = local_2B4p->f20 >> 8;
        ((Object *)D_00D7EAB0)->func_00657ABB(arg0 + local_25C[0], local_260i[0], (S_006523B4_m20 *)((int)this + 24), (S_00657ABB_14 *)(int)local_E0j);
        ((Object *)D_00D7EAB0)->func_0065792F(arg0 + local_48[0], local_4Cn[0], (S_0065792F_10 *)((int)this + 40));
        ((S_0065A3EC_m428 *)this)->f1C -= local_260i[1];
        ((S_0065A3EC_m428 *)this)->f1C -= ((S_0065A3EC_m428 *)this)->f78;
        ((S_0065A3EC_m428 *)this)->f2C -= local_4Cn[1];
        ((S_0065A3EC_m428 *)this)->f2C += local_F8 * 2;
        ((S_0065A3EC_m428 *)this)->f70 += ((S_0065A3EC_m428 *)this)->f84;
        if (((S_0065A3EC_m428 *)this)->f70 > ((S_0065A3EC_m428 *)this)->f6C) {
            ((S_0065A3EC_m428 *)this)->f04 = 1;
        }
        break;
    case 5:
        ((Object *)D_00D7EAB0)->func_00657ABB(((S_0065A3EC_m428 *)this)->f9C, ((S_0065A3EC_m428 *)this)->f48 + ((S_0065A3EC_m428 *)this)->fA0, (S_006523B4_m20 *)((int)this + 24), (S_00657ABB_14 *)(int)local_E0j);
        ((Object *)D_00D7EAB0)->func_0065792F(arg0 + (local_2B4p->f20 >> 8), local_2B4p->f18 >> 8, (S_0065792F_10 *)((int)this + 40));
        ((S_0065A3EC_m428 *)this)->f1C -= ((S_0065A3EC_m428 *)this)->fA2;
        ((S_0065A3EC_m428 *)this)->f74 = ((S_0065A3EC_m428 *)this)->f48;
        ((S_0065A3EC_m428 *)this)->f78 = ((S_0065A3EC_m428 *)this)->f4C;
        ((S_0065A3EC_m428 *)this)->f7C = ((S_0065A3EC_m428 *)this)->f50;
        break;
    case 0:
        ((Object *)D_00D7EAB0)->func_00657ABB(arg0 + ((S_0065A3EC_m428 *)this)->f50, ((S_0065A3EC_m428 *)this)->f48, (S_006523B4_m20 *)((int)this + 24), (S_00657ABB_14 *)(int)local_E0j);
        ((Object *)D_00D7EAB0)->func_0065792F(arg0 + ((S_0065A3EC_m428 *)this)->f40 + (local_2B4p->f20 >> 8), ((S_0065A3EC_m428 *)this)->f38, (S_0065792F_10 *)((int)this + 40));
        ((S_0065A3EC_m428 *)this)->f2C += ((S_0065A3EC_m428 *)this)->f3C;
        ((S_0065A3EC_m428 *)this)->f1C += ((S_0065A3EC_m428 *)this)->f4C;
        ((S_0065A3EC_m428 *)this)->f74 = ((S_0065A3EC_m428 *)this)->f48;
        ((S_0065A3EC_m428 *)this)->f78 = ((S_0065A3EC_m428 *)this)->f4C;
        ((S_0065A3EC_m428 *)this)->f7C = ((S_0065A3EC_m428 *)this)->f50;
    }
    local_F0i = ((S_0065A3EC_m428 *)this)->f28 - ((S_0065A3EC_m428 *)this)->f18;
    local_ECl = ((S_0065A3EC_m428 *)this)->f2C - (((S_0065A3EC_m428 *)this)->f1C - ((S_0065A3EC_m428 *)this)->f88);
    local_E8j = ((S_0065A3EC_m428 *)this)->f30 - ((S_0065A3EC_m428 *)this)->f20;
    ((S_0065A3EC_m428 *)this)->f08 = ((S_0065A3EC_m428 *)this)->f28;
    ((S_0065A3EC_m428 *)this)->f0C = ((S_0065A3EC_m428 *)this)->f2C - (((S_0065A3EC_m428 *)this)->f88 >> 1);
    ((S_0065A3EC_m428 *)this)->f10 = ((S_0065A3EC_m428 *)this)->f30;
    if (func_0065B409(local_F0i * local_F0i + local_ECl * local_ECl + local_E8j * local_E8j) > 0x1000) {
        func_00663370((P_00A21A58 *)(int)&local_F0i, (P_00A21A58 *)(int)&local_5Cp);
        local_D4[0] = func_0065B3E8(local_58n, func_0065B409(local_5Cp * local_5Cp + local_54n * local_54n));
        local_D4[1] = func_0065B3E8(local_54n, local_5Cp) - 0x400;
        local_D0i[0] = 0;
    } else {
        local_D4[0] = func_0065B3E8(local_ECl, func_0065B409(local_F0i * local_F0i + local_E8j * local_E8j));
        local_D4[1] = func_0065B3E8(local_E8j, local_F0i) - 0x400;
        local_D0i[0] = 0;
    }
    func_006613F9((S_006613F9_8 *)(int)local_258e);
    func_006613F9((S_006613F9_8 *)(int)local_41Co);
    func_006613F9((S_006613F9_8 *)(int)local_20m);
    func_006613F9((S_006613F9_8 *)(int)local_40m);
    func_006613F9((S_006613F9_8 *)(int)local_7Cp);
    *(int *)((char *)local_40Co + 2) = local_F0i;
    *(int *)((char *)local_40Co + 6) = local_ECl;
    *(int *)((char *)local_404i + 2) = local_E8j;
    local_2B8p[0] = local_DC[0];
    local_424f = local_2B8p[0] ? 1 : 0;
    local_420g = D_00D7EAB8;
    local_420g->f00 = local_424f;
    func_0065F0CA(local_2B8p[0], (S_0065EE1B_8 *)(int)local_40m);
    func_0065F157((S_0065F157_8 *)(int)local_D4, (s16 *)(int)local_20m);
    func_0065F2B5((S_0065EA66_8 *)(int)local_20m, (S_0065F2B5_C *)(int)local_41Co, (S_0065EE85_8 *)(int)local_258e);
    func_0065F2B5((S_0065EA66_8 *)(int)local_20m, (S_0065F2B5_C *)(int)local_41Co, (S_0065EE85_8 *)(int)local_7Cp);
    func_0065F2B5((S_0065EA66_8 *)(int)local_40m, (S_0065F2B5_C *)(int)local_258e, (S_0065EE85_8 *)(int)local_258e);
    func_006612A9((S_00663133_8 *)(int)local_258e, D_00D76F50->f00);
    func_006612A9((S_00663133_8 *)(int)local_41Co, D_00D76F50->f04);
    func_006612A9((S_00663133_8 *)(int)local_20m, D_00D76F50->f08);
    func_006612A9((S_00663133_8 *)(int)local_40m, D_00D76F50->f0C);
    func_006612A9((S_00663133_8 *)(int)local_7Cp, D_00D76F50->f10);
    D_00D7EACC = local_D4[1];
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065B3E8 ff7 func_0065B3E8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0065B3E8(int arg0, int arg1)
{
    return (int)(atan2((float)arg0, (float)arg1) * 4096.0 / 6.28318530718);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065B409 ff7 func_0065B409 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0065B409(int arg0)
{
    return (int)sqrt((float)(u32)arg0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0065B42D ff7 Object::func_0065B42D */
void Object::func_0065B42D(u8 arg0, int arg1, int arg2)
{
    ((S_0065B42D_m4 *)this)->f04 = arg1;
    this->func_0065B486(arg0);
    ((S_0065B42D_m4 *)this)->f68 = ((S_0065B42D_m4 *)this)->f60;
    ((S_0065B42D_m4 *)this)->f70 = 0;
    ((S_0065B42D_m4 *)this)->f6C = (((S_0065B42D_m4 *)this)->f64 - 1 << 16) - 1;
    ((S_0065B42D_m4 *)this)->f84 = arg2;
}

/* @draft 0x0065B486 ff7 Object::func_0065B486 */
void Object::func_0065B486(s8 arg0)
{
    int unused_1Cg;
    int local_18f;
    int local_14d;
    int local_10c;
    int *local_Ch;
    int *local_8g;
    int local_4i;

    local_10c = Entry_00D76F64(32);
    if (local_10c >= D_00D76F5C) {
        local_Ch = 0;
    } else {
        local_Ch = (int *)(D_00D76F58 + local_10c);
    }
    local_14d = Entry_00D76F64(33);
    if (local_14d >= D_00D76F5C) {
        local_8g = 0;
    } else {
        local_8g = (int *)(D_00D76F58 + local_14d);
    }
    ((S_0065B486_m20 *)this)->f64 = local_Ch[arg0];
    local_4i = local_8g[arg0];
    local_18f = Entry_00D76F64(34);
    ((S_0065B486_m20 *)this)->f60 = (local_18f >= D_00D76F5C ? 0 : D_00D76F58 + local_18f) + local_4i;
}

/* @draft 0x0065B556 ff7 Object::func_0065B556 */
void Object::func_0065B556(int arg0, S_0065B556_C *arg1, S_0065B556_10 *arg2, s8 arg3)
{
    s16 local_28k[2];
    s16 local_24i;
    int local_20f;
    s16 local_1Cg[2];
    s16 local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int unused_8k;
    int local_4i;

    local_4i = (u32)(arg0 & ~0xffff) >> 16;
    local_20f = arg0 & 0xffff;
    local_1Cg[0] = *(s16 *)((char *)arg1 + local_4i * 8);
    local_1Cg[1] = *(s16 *)((char *)arg1 + local_4i * 8 + 2);
    local_18e = *(s16 *)((char *)arg1 + local_4i * 8 + 4);
    local_28k[0] = *(s16 *)((char *)arg1 + local_4i * 8 + 8);
    local_28k[1] = *(s16 *)((char *)arg1 + local_4i * 8 + 10);
    local_24i = *(s16 *)((char *)arg1 + local_4i * 8 + 12);
    local_14c = local_28k[0] - local_1Cg[0];
    local_10a = local_28k[1] - local_1Cg[1];
    local_Ci = local_24i - local_18e;
    local_14c *= local_20f;
    local_10a *= local_20f;
    local_Ci *= local_20f;
    local_14c >>= 16;
    local_10a >>= 16;
    local_Ci >>= 16;
    if (!arg3) {
        arg2->f00 = -*(s16 *)((char *)arg1 + local_4i * 8) - local_14c;
        arg2->f04 = -*(s16 *)((char *)arg1 + local_4i * 8 + 2) - local_10a;
        arg2->f08 = -*(s16 *)((char *)arg1 + local_4i * 8 + 4) - local_Ci;
    } else {
        arg2->f00 = -*(s16 *)((char *)arg1 + local_4i * 8) - local_14c;
        arg2->f04 = *(s16 *)((char *)arg1 + local_4i * 8 + 2) + local_10a;
        arg2->f08 = *(s16 *)((char *)arg1 + local_4i * 8 + 4) + local_Ci;
    }
}

/* @draft 0x0065B6BE ff7 Object::func_0065B6BE */
void Object::func_0065B6BE(void)
{
    ((S_0065B6BE_m4 *)this)->fA0 = 90;
    ((S_0065B6BE_m4 *)this)->fA2 = 180;
    ((S_0065B6BE_m4 *)this)->f9C = D_00D76FE8 + 0x29e0;
    ((S_0065B6BE_m4 *)this)->f04 = 5;
}

/* @draft 0x0065B700 ff7 Object::func_0065B700 */
void Object::func_0065B700(void)
{
    ((S_0065B700_m4 *)this)->fA0 = 90;
    ((S_0065B700_m4 *)this)->fA2 = 180;
    ((S_0065B700_m4 *)this)->f9C = D_00D76FE8 + 0x14f0;
    ((S_0065B700_m4 *)this)->f04 = 5;
}

/* @draft 0x0065B742 ff7 Object::func_0065B742 */
void Object::func_0065B742(int arg0, u8 arg1)
{
    S_0065B742_m4 *local_4i;

    local_4i = (S_0065B742_m4 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    this->func_0065B486(arg1);
    local_4i->fCC = 1;
    local_4i->fD0 = ((S_0065B742_m8 *)this)->f60;
    local_4i->fD8 = 0;
    local_4i->fD4 = (((S_0065B742_m8 *)this)->f64 - 1 << 16) - 1;
}
