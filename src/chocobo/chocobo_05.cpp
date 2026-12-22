#include "game.h"

/* @draft 0x00767830 ff7 func_00767830 */
int func_00767830(int arg0)
{
    if (!arg0) {
        return (int)D_0096B7E0;
    }
    return (int)D_0096B960;
}

/* @draft 0x00767847 ff7 func_00767847 */
void func_00767847(s16 arg0, s16 arg1)
{
    if (D_00E62710 == -1) {
        D_00E626F8 = 255;
        D_00E64440 = arg1;
        D_00E64444 = arg0;
    } else {
        D_00E644C8 = -1;
        if (arg0 != -1) {
            D_00E62C0C = arg1;
            D_00E62624 = D_00E62C0C;
            *(Block20 *)&D_00E626F8 = *(Block20 *)((char *)D_00E62714->f38 + (arg0 - 1) * 20);
        }
    }
}

/* @draft 0x007678BF ff7 func_007678BF */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_007678BF(S_00660E0B_8 *arg0, P_009E5084 *arg1, S_007678BF_10 *arg2)
{
    int local_1D4e[16];
    int local_194m[16];
    int local_154;
    int local_150l[16];
    float local_110j;
    int unused_10Cb[4];
    int local_FCa;
    int local_F8k;
    int local_F4l;
    int local_F0i;
    int unused_ECg[21];
    int local_98n[16];
    int local_58o;
    int local_54p;
    int local_50m;
    int unused_4Ck;
    float local_48;
    float local_44l;
    int local_40m[16];

    local_FCa = 0;
    local_F8k = 0xfff;
    local_F4l = 0;
    memset((char *)(int)&local_F0i, 0, 4);
    local_58o = arg2->f00 - arg1->f00;
    local_54p = arg2->f02 - arg1->f02;
    local_50m = arg2->f04 - arg1->f04;
    local_58o = -local_58o;
    local_48 = atan2((float)local_54p, sqrt((float)(local_58o * local_58o + local_50m * local_50m)));
    local_44l = ((float (*)(int))func_00679908)(*(int *)&local_48);
    ((int (*)(int, int))func_0067B4B3)(*(int *)&local_44l, (int)local_194m);
    local_48 = atan2((float)local_58o, (float)local_50m);
    local_110j = ((float (*)(int))func_00679908)(*(int *)&local_48);
    ((int (*)(int, int))func_0067B511)(*(int *)&local_110j, (int)local_40m);
    local_154 = 0x43340000;
    ((int (*)(int, int))func_0067B56E)(local_154, (int)local_150l);
    func_0066BFDE((int)local_40m, (int)local_194m, (int)local_1D4e);
    func_0066BFDE((int)local_1D4e, (int)local_150l, (int)local_98n);
    func_0066BFAC((S_005EF440_m4 *)(int)local_98n);
    func_00660E0B(arg0, (S_00660E0B_C *)(int)local_98n);
    func_006616C7((S_005D2B8F_C *)arg0, arg1, (S_006616C7_10 *)(int)&local_58o);
    arg0->f12 = -local_58o;
    arg0->f16 = -local_54p;
    arg0->f1A = -local_50m;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00767A60 ff7 func_00767A60 */
void func_00767A60(void)
{
    func_0076814F();
    switch (D_00E626F8) {
    default:
        D_00E6270C = (D_00E62B18 + D_00E626CC + (-10)) % D_00E626CC;
        D_00E625D0 = (D_00E6270C + D_00E62BE4[D_00E62B18].f12) % D_00E626CC;
        D_00E644BA = D_00E2D0DC + D_0096B7C8[D_00E62634].f00;
        D_00E644B8 = (D_00E644B8 + D_00E62B28 - (func_00661FF8(D_00E62B4A) >> D_0096B7C8[D_00E62634].f04)) / 2;
        D_00E644BC = (D_00E644BC + D_00E62B2C - (-func_00661FBD(D_00E62B4A) >> D_0096B7C8[D_00E62634].f04)) / 2;
        D_00E644C2 = (D_00E644C2 * 3 + D_00E62740[D_00E62C0C].f12 + D_0096B7C8[D_00E62634].f02) / 4;
        D_00E644C0 = (D_00E62740[D_00E62C0C].f10 * 7 + D_00E62B28) / 8;
        D_00E644C4 = (D_00E62740[D_00E62C0C].f14 * 7 + D_00E62B2C) / 8;
        break;
    case 1:
        *(int *)&D_00E644B8 = D_00E626FC;
        *(int *)&D_00E644BC = D_00E62700;
        if (D_00E626F9) {
            D_00E6270C = (D_00E62740[D_00E62C0C].f00 + D_00E626CC + (-60)) % D_00E626CC;
            D_00E625D0 = (D_00E6270C + 120) % D_00E626CC;
            D_00E644C0 = D_00E62740[D_00E62C0C].f10;
            D_00E644C2 = D_00E62740[D_00E62C0C].f12;
            D_00E644C4 = D_00E62740[D_00E62C0C].f14;
        } else {
            D_00E6270C = D_00E62702;
            D_00E625D0 = D_00E6270A;
            *(int *)&D_00E644C0 = D_00E62704;
            *(int *)&D_00E644C4 = D_00E62708;
        }
        break;
    case 2:
        if (D_00E62B18 > D_00E62740[D_00E62C0C].f00) {
            D_00E6270C = (D_00E62740[D_00E62C0C].f00 + D_00E626CC + (-100)) % D_00E626CC;
            D_00E625D0 = D_00E62B18 + 10;
        } else {
            D_00E6270C = D_00E62B18 - 15;
            D_00E625D0 = (D_00E62740[D_00E62C0C].f00 + D_00E626CC + 100) % D_00E626CC;
        }
        D_00E644BA = D_00E62B2A + D_00E626FA;
        D_00E644B8 = D_00E62B28 - (func_00661FF8(D_00E62B4A) >> D_0096B7C8[D_00E62634].f04);
        D_00E644BC = D_00E62B2C - (-func_00661FBD(D_00E62B4A) >> D_0096B7C8[D_00E62634].f04);
        D_00E644C0 = (D_00E62740[D_00E62C0C].f10 + D_00E62B28) / 2;
        D_00E644C2 = (D_00E62740[D_00E62C0C].f12 + D_00E62B2A) / 2 + 200;
        D_00E644C4 = (D_00E62740[D_00E62C0C].f14 + D_00E62B2C) / 2;
        break;
    case 3:
        D_00E6270C = (D_00E62740[D_00E62C0C].f00 + D_00E626CC + (-60)) % D_00E626CC;
        D_00E625D0 = (D_00E6270C + 120) % D_00E626CC;
        D_00E644B8 = D_00E62740[D_00E62C0C].f10;
        D_00E644BA = D_00E62740[D_00E62C0C].f12;
        D_00E644BC = D_00E62740[D_00E62C0C].f14;
        D_00E644BA += func_00661FBD(D_00E62600 * 16) / *(s16 *)&D_00E626FC + D_00E626FE;
        D_00E644B8 -= func_00661FBD(D_00E62600 * 16) / *(s16 *)&D_00E62700;
        D_00E644BC -= func_00661FF8(D_00E62600 * 16) / D_00E62702;
        D_00E644C0 = D_00E62740[D_00E62C0C].f10;
        D_00E644C2 = D_00E62740[D_00E62C0C].f12;
        D_00E644C4 = D_00E62740[D_00E62C0C].f14;
        break;
    case 10:
        D_00E6270C = D_00E626CC - 20;
        D_00E625D0 = 70;
        D_00E644B8 = D_00E62740[D_00E62C0C].f10;
        D_00E644BA = D_00E62740[D_00E62C0C].f12;
        D_00E644BC = D_00E62740[D_00E62C0C].f14;
        D_00E644BA += 800;
        D_00E644B8 -= func_00661FBD(D_00E62600 * 16) / 6;
        D_00E644BC -= func_00661FF8(D_00E62600 * 16) / 6;
        D_00E644C0 = D_00E62740[D_00E62C0C].f10;
        D_00E644C2 = D_00E62740[D_00E62C0C].f12;
        D_00E644C4 = D_00E62740[D_00E62C0C].f14;
        D_00E644C2 += 200;
    }
    func_00768269();
}

/* @draft 0x0076814F ff7 func_0076814F */
void func_0076814F(void)
{
    int local_4i;

    if (D_00E626F8 == 2) {
        switch (D_00E626F9) {
        case 0:
            local_4i = 0;
            break;
        case 1:
            local_4i = D_00E62740[D_00E62C0C].f04 / 2;
            break;
        case 2:
            local_4i = D_00E62740[D_00E62C0C].f04;
            break;
        case 3:
            local_4i = D_00E62740[D_00E62C0C].f04 * 2;
        }
        if (D_00E644C8) {
            func_0076B97E(D_00E62C0C, local_4i, D_00E62702);
            D_00E644C8 = 0;
        }
    } else {
        func_0076B6FD(D_00E62C0C);
    }
    if ((D_00E626C8 && !D_00E62710) || (D_00E62710 && D_00E62740[0].f7E)) {
        D_00E62C0C = D_00E6271C;
        D_00E626F8 = 10;
        D_00E6263C = 1;
    }
}

/* @draft 0x00768269 ff7 func_00768269 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00768269(void)
{
    s16 local_40k[2];
    int local_38h;
    int local_34f;
    int local_30g;
    int local_2Cg;
    s16 local_28e[2];
    s16 local_24c[2];
    s16 local_20p[2];
    s16 local_1Cd[2];
    s16 local_18n[4];
    int local_10o[2];
    int local_8h;
    S_0040AA70_m8 *local_4i;

    local_38h = 0;
    local_34f = 0;
    local_30g = 0;
    memset((char *)(int)&local_2Cg, 0, 4);
    local_8h = 0;
    local_40k[0] = 0;
    local_40k[1] = 0;
    s16 local_3Ck[2] = {0};
    if (D_00E6263C) {
        *(int *)&D_00E643F8 = *(int *)&D_00E644B8;
        *(int *)&D_00E643FC = *(int *)&D_00E644BC;
        *(int *)&D_00E64488 = *(int *)&D_00E644C0;
        *(int *)&D_00E6448C = *(int *)&D_00E644C4;
        D_00E6263C = 0;
    }
    local_28e[0] = 0;
    local_28e[1] = 0;
    local_24c[0] = 0;
    local_24c[1] = 0;
    local_20p[0] = 0;
    local_20p[1] = 0;
    local_1Cd[0] = 0;
    local_1Cd[1] = 0;
    local_18n[0] = 0;
    *(int *)((char *)local_18n + 2) = 0;
    *(int *)((char *)local_18n + 6) = 0;
    *(int *)((char *)local_10o + 2) = 0;
    D_00E64488 = (D_00E64488 * 3 + D_00E644C0) / 4;
    D_00E6448A = (D_00E6448A * 7 + D_00E644C2) / 8;
    D_00E6448C = (D_00E6448C * 3 + D_00E644C4) / 4;
    D_00E643F8 = (D_00E643F8 * 3 + D_00E644B8) / 4;
    D_00E643FA = (D_00E643FA * 7 + D_00E644BA) / 8;
    D_00E643FC = (D_00E643FC * 3 + D_00E644BC) / 4;
    func_007678BF((S_00660E0B_8 *)(int)local_28e, (P_009E5084 *)&D_00E643F8, (S_007678BF_10 *)&D_00E64488);
    *(Block30 *)D_00E62720 = *(Block30 *)local_28e;
    *(Block30 *)D_00E65398 = *(Block30 *)D_00E62720;
    func_006632D3((int)D_00E65398, (S_006632D3_C *)D_00E64498);
    func_00663133((S_00663133_8 *)D_00E64498);
    func_006631C7((S_00660E0B_8 *)D_00E64498);
    local_4i = func_00675C8B();
    func_00771B59(local_4i);
    func_00660CBB((S_005D2B8F_C *)D_00E65398, (S_00660CBB_C *)D_00E64400);
    func_0067C95F((int)D_00E64400, (int)D_00E64448);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x007684A6 ff7 func_007684A6 */
void func_007684A6(s16 arg0)
{
    if (arg0 > 128) {
        D_00E62714->f40[arg0 - 128].f08 = 0xffff;
    } else {
        D_00E62714->f40[arg0].f08 = 1;
    }
}
