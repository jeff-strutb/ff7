#include "game.h"

/* @draft 0x00731D20 ff7 func_00731D20 */
void func_00731D20(S_00731D20_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(3, 240, 0);
            arg0->f38 = (int)func_00731D8E;
        } else {
            arg0->f38 = (int)func_00731E20;
        }
    }
    if (arg0->f04 - 234 == 2) {
        func_00731E99(arg0);
    }
}

/* @draft 0x00731D8E ff7 func_00731D8E */
void func_00731D8E(S_00731D8E_8 *arg0)
{
    arg0->f1E = -func_00661FF8(func_00661FF8(arg0->f84 * 32) >> 4) >> 3;
    arg0->f24 = 0;
    if (arg0->f84++ > 120 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
}

/* @draft 0x00731E20 ff7 func_00731E20 */
void func_00731E20(S_00731D20_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
    if (arg0->f04 - 234 == 2) {
        func_00731E99(arg0);
    }
}

/* @draft 0x00731E99 ff7 func_00731E99 */
void func_00731E99(S_00731D20_8 *arg0)
{
    arg0->f22 = func_00661FF8(func_00661FF8(arg0->f86++ * 32) >> 4) >> 3;
    arg0->f24 = 0;
}

/* @draft 0x00731EF4 ff7 func_00731EF4 */
void func_00731EF4(S_00731EF4_8 *arg0)
{
    if (arg0->f84) {
        if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
            arg0->f00 = 0;
        }
    } else if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(2, 268, 0);
        }
        arg0->f84 = 1;
    }
}

/* WHAT IT DOES: Starts a set of three actors.
 * HOW: On the first call it plays sound 3, makes two copies of the actor with f6A and f72 changed over and,
 *      when the third byte of f10 of the game ends in 7, calls func_00732FE7 with the direction of the rider.
 *      After that it only names the next function.
 * Entry: arg0 = the actor
 * Exit: f38 = the function to call from now on; it stops early when there is no room for a copy */
/* @implements 0x00731FA0 ff7 func_00731FA0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00731FA0(S_00731FA0_8 *arg0)
{
    S_00733058_m4 *local_4i;

    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(3, 240, 0);
            arg0->f14 = 0;
            arg0->f6A = -0x24c0;
            arg0->f6E = -0x24000;
            arg0->f72 = -0x3480;
            arg0->f04++;
            arg0->f38 = (int)func_0073219F;
            local_4i = func_00732130();
            if (!local_4i) {
                return;
            }
            *(Block144 *)local_4i = *(Block144 *)arg0;
            local_4i->f6A = -arg0->f72;
            arg0->f6E = -0x24800;
            local_4i->f72 = arg0->f6A;
            local_4i->f04 = arg0->f04 + 1;
            local_4i = func_00732130();
            if (!local_4i) {
                return;
            }
            *(Block144 *)local_4i = *(Block144 *)arg0;
            local_4i->f6A = arg0->f72;
            arg0->f6E = -0x23800;
            local_4i->f72 = -arg0->f6A;
            local_4i->f04 = arg0->f04 + 2;
            if ((D_00917950->f10 >> 16 & 0xf) == 7) {
                func_00732FE7(arg0->f02, (int)(D_00917950->f1D0 * 651.8986f) + 0x800, (S_00732FE7_10 *)((int)arg0 + 38), (S_00732FE7_14 *)((int)arg0 + 106));
            }
        } else {
            arg0->f38 = (int)func_00732244;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00732130 ff7 func_00732130 */
S_00733058_m4 *func_00732130(void)
{
    int local_Cb;
    S_00733058_m4 *local_8;
    int local_4i;

    local_Cb = 32;
    for (local_4i = D_00DCEC7C; local_Cb--; local_4i = local_4i + 1 & 0x1f) {
        local_8 = (S_00733058_m4 *)(local_4i * 144 + (int)D_00DCDA60);
        if (!local_8->f00) {
            D_00DCEC7C = local_4i + 1 & 0x1f;
            return local_8;
        }
    }
    return 0;
}

/* @draft 0x0073219F ff7 func_0073219F */
void func_0073219F(S_0073219F_8 *arg0)
{
    if (arg0->f84++ > 40 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    } else {
        arg0->f26 += arg0->f6A;
        arg0->f2A += arg0->f6E;
        arg0->f2E += arg0->f72;
        arg0->f6E += 0x1000;
    }
}

/* @draft 0x00732244 ff7 func_00732244 */
void func_00732244(S_00732244_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
}

/* @draft 0x0073229F ff7 func_0073229F */
void func_0073229F(S_007323FB_8 *arg0)
{
    S_0073229F_m4 *local_4i;

    func_007323AE(arg0);
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(3, 393, 0);
            arg0->f6A = arg0->f7C >> 1;
            arg0->f6E = -0x20000;
            arg0->f72 = arg0->f80 >> 1;
            arg0->f04++;
            arg0->f38 = (int)func_007323FB;
            local_4i = (S_0073229F_m4 *)func_00660AC0(39);
            *(Block144 *)local_4i = *(Block144 *)arg0;
            local_4i->f04++;
            func_00732512(local_4i, 0, -768, (S_00732512_14 *)((int)local_4i + 144));
            func_00732512(local_4i, 0x800, 768, (S_00732512_14 *)((int)local_4i + 144));
        } else {
            arg0->f38 = (int)func_007324A9;
        }
    }
}

/* @draft 0x007323AE ff7 func_007323AE */
void func_007323AE(S_007323FB_8 *arg0)
{
    int local_4i;

    local_4i = arg0->f86 & 0x1f;
    arg0->f86++;
    if (local_4i > 16) {
        local_4i = 32 - local_4i;
    }
    arg0->f10 = local_4i * 128;
}

/* @draft 0x007323FB ff7 func_007323FB */
void func_007323FB(S_007323FB_8 *arg0)
{
    func_007323AE(arg0);
    arg0->f2A += arg0->f6E;
    if (arg0->f2A > arg0->f32) {
        arg0->f00 = 0;
    } else {
        arg0->f6E += 0x1000;
        arg0->f26 += arg0->f6A;
        arg0->f2E += arg0->f72;
        arg0->f1E += 32;
        arg0->f24 = 0;
        if (arg0->f6E > 0x8000) {
            arg0->f8A++;
        }
    }
}

/* @draft 0x007324A9 ff7 func_007324A9 */
void func_007324A9(S_007323FB_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    } else {
        func_007323AE(arg0);
    }
}

/* @draft 0x00732512 ff7 func_00732512 */
void func_00732512(S_0073229F_m4 *arg0, s16 arg1, s16 arg2, S_00732512_14 *arg3)
{
    S_00733058_m4 *local_4i;

    local_4i = func_00732130();
    if (!local_4i) {
    } else {
        *(Block144 *)local_4i = *(Block144 *)arg0;
        local_4i->f20 += arg1;
        local_4i->f24 = 0;
        func_0065F03D(arg2, (S_0065EE1B_8 *)((int)arg3 + 64));
        func_0065ED27((S_0065ED27_8 *)((int)arg3 + 64), (S_0065ED27_C *)((int)arg0 + 106), (S_0065ED27_10 *)((int)arg3 + 32));
        local_4i->f6A = arg3->f20;
        local_4i->f72 = arg3->f28;
    }
}

/* @draft 0x0073259F ff7 func_0073259F */
void func_0073259F(S_007323FB_8 *arg0)
{
    func_007323AE(arg0);
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(3, 393, 0);
            arg0->f6A = arg0->f7C >> 1;
            arg0->f6E = -0x20000;
            arg0->f72 = arg0->f80 >> 1;
            arg0->f38 = (int)func_007323FB;
        } else {
            arg0->f38 = (int)func_007324A9;
        }
    }
}

/* @draft 0x00732624 ff7 func_00732624 */
void func_00732624(S_00732624_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(2, 268, 0);
        }
        arg0->f38 = (int)func_00732668;
    }
}

/* @draft 0x00732668 ff7 func_00732668 */
void func_00732668(S_00732668_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
}

/* @draft 0x007326C3 ff7 func_007326C3 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_007326C3(S_007326C3_8 *arg0)
{
    int local_4i;

    if (arg0->f01) {
        arg0->f00 = 0;
        func_0071FD41(3, 249, 0);
        D_00917950->f7C += D_00956630[arg0->f3C];
    } else {
        local_4i = arg0->f84;
        arg0->f84++;
        arg0->f04 = (local_4i >> 3 & 3) + 240;
        arg0->f2A += func_00661FF8(local_4i * 32) * 2;
        if (abs(D_00DCEC6C - arg0->f02) <= 1) {
            arg0->f38 = (int)func_0073278F;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0073278F ff7 func_0073278F */
void func_0073278F(S_0073278F_8 *arg0)
{
    int local_4i;

    if (arg0->f88++ > 120 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    } else {
        local_4i = arg0->f84;
        arg0->f84++;
        arg0->f04 = (local_4i >> 3 & 3) + 240;
        arg0->f2A += arg0->f6E;
        arg0->f6E -= 0x800;
    }
}

/* @draft 0x0073284D ff7 func_0073284D */
void func_0073284D(S_0073284D_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            arg0->f38 = (int)func_0073289D;
            func_0071FD41(1, 268, 127);
        } else {
            arg0->f38 = (int)func_0073290D;
        }
    }
}

/* @draft 0x0073289D ff7 func_0073289D */
void func_0073289D(S_0073289D_8 *arg0)
{
    arg0->f1E += func_00661FF8(arg0->f84++ >> 1) >> 2;
    arg0->f24 = 0;
    if (arg0->f1E > 0x480) {
        arg0->f38 = (int)func_0073290D;
    }
}

/* @draft 0x0073290D ff7 func_0073290D */
void func_0073290D(S_0073290D_8 *arg0)
{
    if (arg0->f86++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
}

/* @draft 0x00732968 ff7 func_00732968 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00732968(S_00732CB3_8 *arg0)
{
    func_00732A43(arg0);
    arg0->f26 += arg0->f6A;
    arg0->f2E += arg0->f72;
    arg0->f06 = func_00732A2B(arg0->f48++ >> 1);
    if (abs(*(int *)((char *)arg0 + arg0->f76 * 4 + 60) - arg0->f26) < 0x8000) {
        arg0->f76 ^= 1;
        arg0->f6A = -arg0->f6A;
        arg0->f72 = -arg0->f72;
        arg0->f44 = 16;
        arg0->f38 = (int)func_00732A82;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00732A2B ff7 func_00732A2B */
s16 func_00732A2B(int arg0)
{
    return D_009566D0[arg0 % 6];
}

/* @draft 0x00732A43 ff7 func_00732A43 */
void func_00732A43(S_00732CB3_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            arg0->f38 = (int)func_00732B12;
        } else {
            arg0->f38 = (int)func_00732C11;
        }
    }
}

/* @draft 0x00732A82 ff7 func_00732A82 */
void func_00732A82(S_00732CB3_8 *arg0)
{
    func_00732A43(arg0);
    arg0->f20 += arg0->f76 ? -128 : 128;
    arg0->f24 = 0;
    arg0->f06 = func_00732A2B(arg0->f48++ >> 1);
    arg0->f44--;
    if (!arg0->f44) {
        arg0->f38 = (int)func_00732968;
    }
}

/* @draft 0x00732B12 ff7 func_00732B12 */
void func_00732B12(S_00732B12_8 *arg0)
{
    if (arg0->f01 & 2) {
        arg0->f01 = 0;
        arg0->f6A = arg0->f7C;
        arg0->f6E = -0x20000;
        arg0->f72 = arg0->f80;
        func_0071FD41(3, 309, 0);
        arg0->f04 = 261;
        arg0->f06 = 267;
        D_00DCEC6C = arg0->f02;
    }
    arg0->f2A += arg0->f6E;
    if (arg0->f2A > arg0->f32) {
        arg0->f00 = 0;
    } else {
        arg0->f6E += 0x1000;
        arg0->f26 += arg0->f6A;
        arg0->f2E += arg0->f72;
        arg0->f20 += 256;
        arg0->f24 = 0;
        arg0->f02 = D_00917950->fEC;
    }
}

/* @draft 0x00732C11 ff7 func_00732C11 */
void func_00732C11(S_00732C11_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
}

/* @draft 0x00732C6C ff7 func_00732C6C */
void func_00732C6C(S_00732C6C_8 *arg0)
{
    if ((int)D_00917950->f174 < arg0->f40) {
        if (D_00917950->f15C > 512) {
            arg0->f38 = (int)func_00732CB3;
        } else {
            arg0->f38 = (int)func_00732F12;
        }
    }
}

/* @draft 0x00732CB3 ff7 func_00732CB3 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00732CB3(S_00732CB3_8 *arg0)
{
    func_00732A43(arg0);
    arg0->f26 += arg0->f6A;
    arg0->f2E += arg0->f72;
    arg0->f06 = func_00732A2B(arg0->f48++ >> 1);
    if (abs(arg0->f3C - arg0->f26) < 0x10000) {
        arg0->f06 = 262;
        arg0->f38 = (int)func_00732D4F;
        arg0->f44 = 8;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00732D4F ff7 func_00732D4F */
void func_00732D4F(S_00732CB3_8 *arg0)
{
    func_00732A43(arg0);
    arg0->f20 += arg0->f6A > 0 ? -128 : 128;
    arg0->f24 = 0;
    arg0->f06 = func_00732A2B(arg0->f48++ >> 1);
    arg0->f44--;
    if (!arg0->f44) {
        arg0->f38 = (int)func_00732DF8;
        arg0->f44 = arg0->f2A;
        arg0->f48 = 8;
    }
}

/* @draft 0x00732DF8 ff7 func_00732DF8 */
void func_00732DF8(S_00732DF8_8 *arg0)
{
    if (arg0->f01 & 2) {
        arg0->f14 = 0;
        arg0->f38 = (int)func_00732B12;
    } else {
        if (arg0->f48 > 0) {
            arg0->f06 = 262;
            if (arg0->f01 & 1) {
                arg0->f38 = (int)func_00732C11;
                return;
            }
        } else if (arg0->f48 < 0) {
            arg0->f06 = 267;
            arg0->f2A += arg0->f6E;
            arg0->f6E += 0x1000;
            if (arg0->f6E > 0 && arg0->f2A >= arg0->f44) {
                arg0->f2A = arg0->f44;
                arg0->f48 = 16;
            }
        } else if (D_00DCEC6C == arg0->f02) {
            arg0->f38 = (int)func_00732F23;
            arg0->f44 = 14;
            arg0->f48 = 0;
            D_00DCEC6C = 0;
        } else {
            arg0->f6E = -0x8000;
        }
        arg0->f48--;
    }
}

/* @draft 0x00732F12 ff7 func_00732F12 */
void func_00732F12(S_00732CB3_8 *arg0)
{
    func_00732A43(arg0);
}

/* @draft 0x00732F23 ff7 func_00732F23 */
void func_00732F23(S_00732CB3_8 *arg0)
{
    int local_4i;

    func_00732A43(arg0);
    local_4i = arg0->f44;
    arg0->f44--;
    if (local_4i > 0) {
        arg0->f20 += arg0->f6A > 0 ? 128 : -128;
        arg0->f24 = 0;
        arg0->f06 = func_00732A2B(arg0->f48++ >> 1);
    } else if (local_4i > -180) {
        arg0->f06 = 262;
    } else {
        arg0->f04 = 261;
        arg0->f44 = 12;
        arg0->f38 = (int)func_00732D4F;
    }
}

/* @draft 0x00732FE7 ff7 func_00732FE7 */
void func_00732FE7(s16 arg0, s16 arg1, S_00732FE7_10 *arg2, S_00732FE7_14 *arg3)
{
    S_00733058_m4 *local_4i;

    D_00956744 = arg1;
    D_0095674A = arg2->f00;
    D_0095674E = arg2->f04;
    D_00956752 = arg2->f08;
    local_4i = func_00733058(arg0, (int)D_00956728);
    local_4i->f6A = arg3->f00;
    local_4i->f6E = arg3->f04 - 0x1000;
    local_4i->f72 = arg3->f08;
}

/* @draft 0x00733058 ff7 func_00733058 */
S_00733058_m4 *func_00733058(s16 arg0, int arg1)
{
    S_00733058_m4 *local_4i;

    local_4i = func_00732130();
    if (local_4i) {
        local_4i->f00 = 1;
        local_4i->f01 = 0;
        local_4i->f02 = arg0;
        *(Block72 *)((char *)local_4i + 4) = *(Block72 *)arg1;
        local_4i->f6A = 0;
        local_4i->f6E = 0;
        local_4i->f72 = 0;
        local_4i->f76 = 0;
        local_4i->f84 = 0;
        local_4i->f86 = 0;
        local_4i->f88 = 0;
        local_4i->f8A = 0;
        local_4i->f8C = 0;
    }
    return local_4i;
}

/* @draft 0x00733105 ff7 func_00733105 */
void func_00733105(S_00733105_8 *arg0)
{
    arg0->f8A = (arg0->f02 - D_00917950->fEC > 2 ? -1 : 0) & 0xffff;
    if (func_007331BB((S_007331BB_8 *)((int)D_00917950 + 364), (S_007331BB_C *)((int)arg0 + 38)) < D_00917950->f15C + 0x400) {
        arg0->f38 = (int)func_0073320A;
        if (arg0->f3C & 1) {
            arg0->f14 = 96;
            arg0->f16 = 256;
            arg0->f18 = 256;
        } else {
            arg0->f14 = 64;
            arg0->f16 = 256;
            arg0->f18 = 256;
        }
    }
}

/* @draft 0x007331BB ff7 func_007331BB */
int func_007331BB(S_007331BB_8 *arg0, S_007331BB_C *arg1)
{
    int local_8a;
    int local_4i;

    local_4i = (int)arg0->f00 - arg1->f00 >> 12;
    local_8a = (int)arg0->f08 - arg1->f08 >> 12;
    return func_006631F6(local_4i * local_4i + local_8a * local_8a);
}

/* @draft 0x0073320A ff7 func_0073320A */
void func_0073320A(S_0073320A_8 *arg0)
{
    if (arg0->f84++ < 8) {
        arg0->f0C = 1;
        arg0->f10 = (8 - arg0->f84) * 128;
    } else {
        arg0->f0C = 0;
    }
    arg0->f6E += 0x1000;
    arg0->f2A += arg0->f6E;
    if (arg0->f2A > arg0->f32) {
        arg0->f38 = (int)func_0073331C;
        arg0->f84 = 60;
    }
    if (!arg0->f86 && arg0->f2A > arg0->f32 - 0x20000) {
        func_0071FD41(3, 427, 0);
        arg0->f86 = 1;
    }
    if (arg0->f01 & 2) {
        func_0071FD41(2, 240, 0);
        arg0->f01 = 0;
        arg0->f14 = 0;
    }
}

/* @draft 0x0073331C ff7 func_0073331C */
void func_0073331C(S_0073331C_8 *arg0)
{
    if (arg0->f84) {
        arg0->f84--;
        if (arg0->f01 & 2) {
            func_0071FD41(2, 240, 0);
            arg0->f01 = 0;
            arg0->f14 = 0;
        }
    } else {
        arg0->f14 = 0;
        if (arg0->f8A++ > 30) {
            arg0->f00 = 0;
        }
    }
}

/* @draft 0x007333B1 ff7 func_007333B1 */
void func_007333B1(S_007333B1_8 *arg0)
{
    if (arg0->f02 - D_00917950->fEC > 3) {
    } else if (arg0->f84--) {
        arg0->f8A = 0xffff;
    } else {
        arg0->f8A = 0;
        arg0->f14 = 160;
        arg0->f6E = 0x8000;
        arg0->f84 = arg0->f48;
        arg0->f88 = 0;
        arg0->f26 = arg0->f3C;
        arg0->f2A = arg0->f40 + ((rand() & 0xf) << 16);
        arg0->f2E = arg0->f44;
        arg0->f38 = (int)func_00733481;
    }
}

/* @draft 0x00733481 ff7 func_00733481 */
void func_00733481(S_00733481_8 *arg0)
{
    int local_4i;

    local_4i = arg0->f84;
    arg0->f84--;
    if (!local_4i) {
        if (arg0->f86) {
            arg0->f00 = 0;
        } else {
            arg0->f14 = 0;
            arg0->f84 = (rand() & 0x1f) + 8;
            arg0->f38 = (int)func_007333B1;
            arg0->f8A = 0xffff;
        }
    } else {
        if (local_4i < 16) {
            arg0->f8A++;
        }
        if (arg0->f01) {
            arg0->f01 = 0;
            arg0->f14 = 0;
            arg0->f86 = 1;
            func_0071FD41(2, 240, 0);
        }
        arg0->f26 += arg0->f6A;
        arg0->f2E += arg0->f72;
        arg0->f2A += arg0->f6E;
        arg0->f6E += 0x1000;
        arg0->f22 += -arg0->f6A >> 11;
        arg0->f24 = 0;
        if (arg0->f2A > arg0->f32) {
            arg0->f2A = arg0->f32;
            arg0->f6E = -arg0->f6E >> 1;
            if (arg0->f88++ < 3) {
                func_00733641((7 - (arg0->f02 - D_00917950->fEC)) * 16);
            }
        }
    }
}

/* @draft 0x00733641 ff7 func_00733641 */
void func_00733641(s16 arg0)
{
    if (arg0 >= D_00DCEC84 || D_00917950->f0C - D_00DCEC80 > 10) {
        D_00DCEC80 = D_00917950->f0C;
        D_00DCEC84 = arg0;
        func_0071FD41(4, 427, arg0);
    }
}

/* @draft 0x0073369E ff7 func_0073369E */
void func_0073369E(S_0073369E_8 *arg0)
{
    if (arg0->f02 - D_00917950->fEC > 3) {
    } else if (arg0->f84--) {
        arg0->f8A = 0xffff;
    } else {
        arg0->f14 = 160;
        arg0->f26 = arg0->f3C;
        arg0->f2A = arg0->f40;
        arg0->f2E = arg0->f44;
        arg0->f84 = D_00956888[arg0->f48 >> 1];
        arg0->f8A = 0;
        arg0->f38 = (int)func_00733754;
    }
}

/* @draft 0x00733754 ff7 func_00733754 */
void func_00733754(S_00733754_8 *arg0)
{
    int local_4i;

    if (arg0->f01) {
        arg0->f01 = 0;
        arg0->f14 = 0;
        arg0->f86 = 1;
        func_0071FD41(2, 240, 0);
    }
    local_4i = arg0->f84;
    arg0->f84--;
    if (!local_4i) {
        if (arg0->f86) {
            arg0->f00 = 0;
        } else {
            arg0->f01 = 0;
            arg0->f38 = (int)func_0073369E;
            arg0->f84 = (rand() & 0x1f) + 8;
        }
    } else if (local_4i < 16) {
        arg0->f8A++;
    }
    arg0->f26 += arg0->f6A;
    arg0->f2A += arg0->f6E;
    arg0->f2E += arg0->f72;
    arg0->f1E += D_00956890[arg0->f48];
    arg0->f24 = 0;
}

/* @draft 0x00733877 ff7 func_00733877 */
void func_00733877(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x800, 0, (S_0073389B_14 *)D_009568E8);
    }
}

/* @draft 0x0073389B ff7 func_0073389B */
void func_0073389B(s16 arg0, s16 arg1, s16 arg2, S_0073389B_14 *arg3)
{
    D_00956620 = arg2;
    D_009565E8 = 240;
    D_009565F4 = arg2;
    D_00956604 = arg1;
    D_0095660A = arg3->f00;
    D_0095660E = arg3->f04 - 0x80000;
    D_00956612 = arg3->f08;
    func_00733058(arg0, (int)&D_009565E8);
}

/* @draft 0x00733900 ff7 func_00733900 */
void func_00733900(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733924(arg0, 0xadc, 0, (S_00733924_14 *)D_009568F8);
    }
}

/* @draft 0x00733924 ff7 func_00733924 */
void func_00733924(s16 arg0, s16 arg1, s16 arg2, S_00733924_14 *arg3)
{
    D_00956438 = arg2 + 237;
    D_00956454 = arg1;
    D_0095645A = arg3->f00;
    D_0095645E = arg3->f04;
    D_00956462 = arg3->f08;
    func_00733058(arg0, (int)&D_00956438);
}

/* @draft 0x00733977 ff7 func_00733977 */
void func_00733977(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xb42, 0, (S_0073389B_14 *)D_00956908);
    }
}

/* @draft 0x0073399B ff7 func_0073399B */
void func_0073399B(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xb73, 0, (S_0073389B_14 *)D_00956918);
    }
}

/* @draft 0x007339BF ff7 func_007339BF */
void func_007339BF(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x772, 0, (S_0073389B_14 *)D_00956928);
    }
}

/* @draft 0x007339E3 ff7 func_007339E3 */
void func_007339E3(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0x43a, 0, (S_00733A20_14 *)D_00956938);
        func_00733A20(arg0, 0x43a, 0, (S_00733A20_14 *)D_00956944);
    }
}

/* @draft 0x00733A20 ff7 func_00733A20 */
void func_00733A20(s16 arg0, s16 arg1, s16 arg2, S_00733A20_14 *arg3)
{
    D_009563A8 = arg2 + 234;
    D_009563C4 = arg1;
    D_009563CA = arg3->f00;
    D_009563D6 = arg3->f04;
    D_009563CE = D_009563D6;
    D_009563D2 = arg3->f08;
    if (arg2 == 2) {
        D_009563DC = (int)func_00733C2F;
    } else {
        D_009563DC = (int)func_00733A9C;
    }
    func_00733058(arg0, (int)&D_009563A8);
}

/* @draft 0x00733A9C ff7 func_00733A9C */
void func_00733A9C(S_00733A9C_8 *arg0)
{
    if (arg0->f01) {
        D_00DCEC6C = arg0->f02;
        if (arg0->f01 & 2) {
            arg0->f6A = arg0->f7C;
            arg0->f6E = -0x28000;
            arg0->f72 = arg0->f80;
            func_0071FD41(3, 240, 0);
            arg0->f14 = 0;
            arg0->f38 = (int)func_00733B1E;
        } else {
            arg0->f38 = (int)func_00733BD4;
        }
    }
}

/* @draft 0x00733B1E ff7 func_00733B1E */
void func_00733B1E(S_00733B1E_8 *arg0)
{
    if (arg0->f2A > arg0->f32) {
        arg0->f00 = 0;
    } else {
        arg0->f02 = D_00917950->fEC;
        arg0->f26 += arg0->f6A;
        arg0->f2A += arg0->f6E;
        arg0->f2E += arg0->f72;
        arg0->f6E += 0x1000;
        arg0->f1E -= 32;
        arg0->f24 = 0;
        if (arg0->f6E > 0) {
            arg0->f8A++;
        }
    }
}

/* @draft 0x00733BD4 ff7 func_00733BD4 */
void func_00733BD4(S_00733BD4_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
}

/* @draft 0x00733C2F ff7 func_00733C2F */
void func_00733C2F(S_00733A9C_8 *arg0)
{
    if (arg0->f01) {
        func_00733A9C(arg0);
    } else {
        if (arg0->f84-- < 0) {
            arg0->f6E = -0x8000;
            arg0->f84 = (rand() & 0x1f) + 32;
        }
        arg0->f2A += arg0->f6E;
        arg0->f6E += 0x1000;
        if (arg0->f2A > arg0->f32) {
            arg0->f2A = arg0->f32;
            arg0->f6E = 0;
        }
    }
}

/* @draft 0x00733CDE ff7 func_00733CDE */
void func_00733CDE(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x41c, 0, (S_0073389B_14 *)D_00956950);
    }
}

/* @draft 0x00733D02 ff7 func_00733D02 */
void func_00733D02(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x41d, 0, (S_0073389B_14 *)D_00956978);
        func_00733A20(arg0, 0x41d, 0, (S_00733A20_14 *)D_00956984);
        func_00733A20(arg0, 0x41d, 0, (S_00733A20_14 *)D_00956990);
    }
}

/* @draft 0x00733D58 ff7 func_00733D58 */
void func_00733D58(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0x48d, 0, (S_00733A20_14 *)D_009569A0);
        func_00733A20(arg0, 0x48d, 0, (S_00733A20_14 *)D_009569AC);
        func_0073389B(arg0, 0x48d, 0, (S_0073389B_14 *)D_009569B8);
    }
}

/* @draft 0x00733DAE ff7 func_00733DAE */
void func_00733DAE(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733DD2(arg0, 0x726, 0, (S_00733DD2_14 *)D_009569C8);
    }
}

/* @draft 0x00733DD2 ff7 func_00733DD2 */
void func_00733DD2(s16 arg0, s16 arg1, s16 arg2, S_00733DD2_14 *arg3)
{
    D_009563F0 = arg2 + 234;
    D_0095640C = arg1;
    D_00956412 = arg3->f00;
    D_00956416 = arg3->f04;
    D_0095641A = arg3->f08;
    func_00733058(arg0, (int)&D_009563F0);
}

/* @draft 0x00733E25 ff7 func_00733E25 */
void func_00733E25(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x8c4, 0, (S_0073389B_14 *)D_009569D8);
    }
}

/* @draft 0x00733E49 ff7 func_00733E49 */
void func_00733E49(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xc00, 0, (S_0073389B_14 *)D_009569E8);
    }
}

/* @draft 0x00733E6D ff7 func_00733E6D */
void func_00733E6D(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733924(arg0, 0xf1e, 0, (S_00733924_14 *)D_009569F8);
    }
}

/* @draft 0x00733E91 ff7 func_00733E91 */
void func_00733E91(void)
{
}

/* @draft 0x00733E96 ff7 func_00733E96 */
void func_00733E96(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733924(arg0, 0xb90, 2, (S_00733924_14 *)D_00956A08);
    }
}

/* @draft 0x00733EBA ff7 func_00733EBA */
void func_00733EBA(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x858, 0, (S_0073389B_14 *)D_00956A18);
    }
}

/* @draft 0x00733EDE ff7 func_00733EDE */
void func_00733EDE(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0xe3a, 1, (S_00733A20_14 *)D_00956A28);
    }
}

/* @draft 0x00733F02 ff7 func_00733F02 */
void func_00733F02(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0xd1c, 1, (S_00733A20_14 *)D_00956A38);
    }
}

/* @draft 0x00733F26 ff7 func_00733F26 */
void func_00733F26(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0xc00, 1, (S_00733A20_14 *)D_00956A48);
    }
}

/* @draft 0x00733F4A ff7 func_00733F4A */
void func_00733F4A(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0xae5, 1, (S_00733A20_14 *)D_00956A58);
    }
}

/* @draft 0x00733F6E ff7 func_00733F6E */
void func_00733F6E(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x83a, 0, (S_0073389B_14 *)D_00956A68);
    }
}

/* @draft 0x00733F92 ff7 func_00733F92 */
void func_00733F92(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xee5, 0, (S_0073389B_14 *)D_00956A78);
    }
}

/* @draft 0x00733FB6 ff7 func_00733FB6 */
void func_00733FB6(void)
{
}

/* @draft 0x00733FBB ff7 func_00733FBB */
void func_00733FBB(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733DD2(arg0, 0xe00, 0, (S_00733DD2_14 *)D_00956A88);
    }
}

/* @draft 0x00733FDF ff7 func_00733FDF */
void func_00733FDF(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xa00, 0, (S_0073389B_14 *)D_00956A98);
        func_0073389B(arg0, 0xa00, 1, (S_0073389B_14 *)D_00956AA4);
    }
}

/* @draft 0x0073401C ff7 func_0073401C */
void func_0073401C(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xa00, 2, (S_0073389B_14 *)D_00956AB0);
    }
}

/* @draft 0x00734040 ff7 func_00734040 */
void func_00734040(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xa00, 0, (S_0073389B_14 *)D_00956AC0);
    }
}

/* @draft 0x00734064 ff7 func_00734064 */
void func_00734064(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xa00, 0, (S_0073389B_14 *)D_00956AD0);
    }
}

/* @draft 0x00734088 ff7 func_00734088 */
void func_00734088(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xa00, 1, (S_0073389B_14 *)D_00956AE0);
    }
}

/* @draft 0x007340AC ff7 func_007340AC */
void func_007340AC(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0xa00, 0, (S_0073389B_14 *)D_00956AF0);
    }
}

/* @draft 0x007340D0 ff7 func_007340D0 */
void func_007340D0(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073410D(arg0, 0xa00, 0, (S_0073410D_14 *)D_00956B00);
        func_0073410D(arg0, 0xa00, 0, (S_0073410D_14 *)D_00956B0C);
    }
}

/* @draft 0x0073410D ff7 func_0073410D */
void func_0073410D(s16 arg0, s16 arg1, s16 arg2, S_0073410D_14 *arg3)
{
    D_00956898 = D_009568E0[arg2];
    D_009568B4 = arg1;
    D_009568BA = arg3->f00;
    D_009568BE = arg3->f04;
    D_009568C2 = arg3->f08;
    func_00733058(arg0, (int)&D_00956898);
}

/* WHAT IT DOES: Takes the rider into state 12 or 10 when he flies over the middle faces of piece arg0 at
 *      the right height.
 * HOW: Only on faces 24 to 47 and 80 or more above the ground: below 448 he takes state 12, below 456 state
 *      10, both with sound 2. Nothing is done when he is in one of the two already.
 * Entry: arg0 = the piece; arg1 = 1 to call func_0073389B with the table D_00956B18 first
 * Exit: nothing */
/* @implements 0x00734164 ff7 func_00734164 */
void func_00734164(int arg0, int arg1)
{
    int local_4i;

    if (arg1) {
        func_0073389B(arg0, 0xa00, 2, (S_0073389B_14 *)D_00956B18);
    }
    if (arg0 == D_00917950->fEC && (D_00917950->fEE >= 24 && D_00917950->fEE <= 47)) {
        switch ((u8)D_00917950->f154) {
        case 10:
        case 12:
            break;
        default:
            local_4i = (int)((D_00917950->f160 - D_00917950->f170) / 4096.0);
            if (local_4i < 80) {
                return;
            }
            if (local_4i < 448) {
                D_00917950->f154 = 12;
                func_0071FD41(2, 240, 0);
            } else if (local_4i < 456) {
                D_00917950->f154 = 10;
                func_0071FD41(2, 240, 0);
            }
        }
    }
}

/* @draft 0x00734270 ff7 func_00734270 */
void func_00734270(int arg0, int arg1)
{
    S_00734270_m4 *local_4i;

    if (arg1) {
        local_4i = (S_00734270_m4 *)(D_00917950->f248 + arg0 * 12);
        D_00DCEC70 = local_4i->f00 - 602 << 12;
        D_00DCEC74 = local_4i->f04 + 2 << 12;
        D_00DCEC78 = local_4i->f08 - 442 << 12;
        func_0073410D(arg0, 0xa00, 0, (S_0073410D_14 *)&D_00DCEC70);
    }
}

/* @draft 0x007342E8 ff7 func_007342E8 */
void func_007342E8(int arg0, int arg1)
{
    S_007342E8_m4 *local_4i;

    if (arg1) {
        local_4i = (S_007342E8_m4 *)(D_00917950->f248 + arg0 * 12);
        D_00DCDA30 = local_4i->f00 + 0x6c1 << 12;
        D_00DCDA34 = local_4i->f04 + 2 << 12;
        D_00DCDA38 = local_4i->f08 - 0xadb << 12;
        func_0073410D(arg0, 0xa00, 0, (S_0073410D_14 *)&D_00DCDA30);
    }
}

/* @draft 0x00734360 ff7 func_00734360 */
void func_00734360(int arg0, int arg1)
{
    S_00734360_m4 *local_4i;

    if (arg1) {
        local_4i = (S_00734360_m4 *)(D_00917950->f248 + arg0 * 12);
        D_00DCDA50 = local_4i->f00 + 15 << 12;
        D_00DCDA54 = local_4i->f04 - 317 << 12;
        D_00DCDA58 = local_4i->f08 - 712 << 12;
        func_0073389B(arg0, 0xa00, 0, (S_0073389B_14 *)&D_00DCDA50);
    }
}

/* @draft 0x007343D7 ff7 func_007343D7 */
void func_007343D7(int arg0, int arg1)
{
    S_007343D7_m4 *local_4i;

    if (arg1) {
        local_4i = (S_007343D7_m4 *)(D_00917950->f248 + arg0 * 12);
        D_00DCDA00 = local_4i->f00 + 0x5b7 << 12;
        D_00DCDA04 = local_4i->f04 - 317 << 12;
        D_00DCDA08 = local_4i->f08 - 0x870 << 12;
        func_0073389B(arg0, 0xa00, 0, (S_0073389B_14 *)&D_00DCDA00);
    }
}

/* @draft 0x00734451 ff7 func_00734451 */
void func_00734451(int arg0, int arg1)
{
    S_00734451_m4 *local_4i;

    if (arg1) {
        local_4i = (S_00734451_m4 *)(D_00917950->f248 + arg0 * 12);
        D_00DCDA40 = local_4i->f00 - 161 << 12;
        D_00DCDA44 = local_4i->f04 - 378 << 12;
        D_00DCDA48 = local_4i->f08 - 887 << 12;
        func_0073389B(arg0, 0xa00, 1, (S_0073389B_14 *)&D_00DCDA40);
    }
}

/* @draft 0x007344CB ff7 func_007344CB */
void func_007344CB(int arg0, int arg1)
{
    S_007344CB_m4 *local_4i;

    if (arg1) {
        local_4i = (S_007344CB_m4 *)(D_00917950->f248 + arg0 * 12);
        D_00DCEC60 = local_4i->f00 + 0x507 << 12;
        D_00DCEC64 = local_4i->f04 - 378 << 12;
        D_00DCEC68 = local_4i->f08 - 0x91f << 12;
        func_0073389B(arg0, 0xa00, 1, (S_0073389B_14 *)&D_00DCEC60);
    }
}

/* @draft 0x00734545 ff7 func_00734545 */
void func_00734545(s16 arg0, int arg1)
{
    S_00734545_m4 *local_4i;

    if (arg1) {
        local_4i = (S_00734545_m4 *)(D_00917950->f248 + *(int *)&arg0 * 12);
        D_00DCD9F0 = local_4i->f00 + 208 << 12;
        D_00DCD9F4 = local_4i->f04 - 307 << 12;
        D_00DCD9F8 = local_4i->f08 - 0x7ac << 12;
        func_0073389B(arg0, 0xa00, 1, (S_0073389B_14 *)&D_00DCD9F0);
        D_00DCD9F4 = local_4i->f04 + 333 << 12;
        func_00733DD2(arg0, 0xa00, 1, (S_00733DD2_14 *)&D_00DCD9F0);
    }
}

/* @draft 0x007345F1 ff7 func_007345F1 */
void func_007345F1(s16 arg0, int arg1)
{
    S_007345F1_m4 *local_4i;

    if (arg1) {
        local_4i = (S_007345F1_m4 *)(D_00917950->f248 + *(int *)&arg0 * 12);
        D_00DCDA20 = local_4i->f00 + 208 << 12;
        D_00DCDA24 = local_4i->f04 - 371 << 12;
        D_00DCDA28 = local_4i->f08 - 0x7ac << 12;
        func_0073389B(arg0, 0xa00, 2, (S_0073389B_14 *)&D_00DCDA20);
        D_00DCDA24 = local_4i->f04 + 333 << 12;
        func_00733DD2(arg0, 0xa00, 1, (S_00733DD2_14 *)&D_00DCDA20);
    }
}

/* @draft 0x0073469D ff7 func_0073469D */
void func_0073469D(void)
{
}

/* @draft 0x007346A2 ff7 func_007346A2 */
void func_007346A2(void)
{
}

/* @draft 0x007346A7 ff7 func_007346A7 */
void func_007346A7(int arg0, int arg1)
{
    if (arg1) {
        func_007346BE(arg0);
    }
}

/* @draft 0x007346BE ff7 func_007346BE */
void func_007346BE(int arg0)
{
    int local_10i;
    int local_Cd;
    S_007346BE_m8 *local_8e;
    S_007346BE_m4 *local_4i;

    local_8e = (S_007346BE_m8 *)(D_00917950->f248 + arg0 * 12);
    local_4i = (S_007346BE_m4 *)((int)D_00956B28 + (arg0 & 3) * 12 * 2);
    for (local_Cd = 4; local_Cd--; *(int *)&local_4i += 6) {
        local_10i = D_00956B88[D_00DCEC8C];
        D_00DCDA10 = local_8e->f00 + local_4i->f00 + local_10i << 12;
        D_00DCDA14 = local_8e->f04 + local_4i->f02 << 12;
        D_00DCDA18 = local_8e->f08 + local_4i->f04 + local_10i << 12;
        func_007347C7(arg0, local_Cd & 1 ? 0xd80 : 0xe80, (S_007347C7_10 *)&D_00DCDA10, 1);
        D_00DCEC8C++;
        if (D_00DCEC8C >= 4) {
            D_00DCEC8C = 0;
        }
    }
}

/* @draft 0x007347C7 ff7 func_007347C7 */
void func_007347C7(s16 arg0, s16 arg1, S_007347C7_10 *arg2, int arg3)
{
    D_00956640 = arg3 + 230;
    D_0095665C = arg1;
    D_00956662 = arg2->f00;
    D_00956666 = arg2->f04;
    D_0095666A = arg2->f08;
    func_00733058(arg0, (int)&D_00956640);
}

/* @draft 0x00734819 ff7 func_00734819 */
void func_00734819(int arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x600, 0, (S_0073389B_14 *)D_00956B98);
        func_007346BE(arg0);
    }
}

/* @draft 0x00734849 ff7 func_00734849 */
void func_00734849(int arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x600, 0, (S_0073389B_14 *)D_00956BA8);
        func_007346BE(arg0);
    }
}

/* @draft 0x00734879 ff7 func_00734879 */
void func_00734879(int arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x600, 0, (S_0073389B_14 *)D_00956BB8);
        func_007346BE(arg0);
    }
}

/* @draft 0x007348A9 ff7 func_007348A9 */
void func_007348A9(int arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x600, 0, (S_0073389B_14 *)D_00956BC8);
        func_007346BE(arg0);
    }
}

/* @draft 0x007348D9 ff7 func_007348D9 */
void func_007348D9(int arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x600, 0, (S_0073389B_14 *)D_00956BD8);
        func_007346BE(arg0);
    }
}

/* @draft 0x00734909 ff7 func_00734909 */
void func_00734909(int arg0, int arg1)
{
    if (arg1) {
        func_0073389B(arg0, 0x600, 0, (S_0073389B_14 *)D_00956BE8);
        func_007346BE(arg0);
    }
}

/* @draft 0x00734939 ff7 func_00734939 */
void func_00734939(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0xa00, 2, (S_00733A20_14 *)D_00956BF8);
        func_00733A20(arg0, 0xa00, 2, (S_00733A20_14 *)D_00956C04);
        func_0073389B(arg0, 0xa00, 0, (S_0073389B_14 *)D_00956C10);
    }
}

/* @draft 0x0073498F ff7 func_0073498F */
void func_0073498F(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0xdc5, 2, (S_00733A20_14 *)D_00956C20);
    }
}

/* @draft 0x007349B3 ff7 func_007349B3 */
void func_007349B3(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0xe45, 2, (S_00733A20_14 *)D_00956C30);
        func_00733A20(arg0, 0xe45, 2, (S_00733A20_14 *)D_00956C3C);
        func_0073389B(arg0, 0xe28, 1, (S_0073389B_14 *)D_00956C48);
    }
}

/* @draft 0x00734A09 ff7 func_00734A09 */
void func_00734A09(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733DD2(arg0, 0xf55, 2, (S_00733DD2_14 *)D_00956C58);
    }
}

/* @draft 0x00734A2D ff7 func_00734A2D */
void func_00734A2D(s16 arg0, int arg1)
{
    if (arg1 && D_00917950->f78 > 60) {
        func_0073389B(arg0, 0xbe3, 3, (S_0073389B_14 *)D_00956C68);
    }
}

/* @draft 0x00734A5F ff7 func_00734A5F */
void func_00734A5F(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956C78);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956C84);
    }
}

/* @draft 0x00734A8E ff7 func_00734A8E */
void func_00734A8E(s16 arg0, S_00734A8E_C *arg1)
{
    D_009565BC = 568;
    D_009565C2 = arg1->f00;
    D_009565C6 = arg1->f04;
    D_009565CA = arg1->f08;
    func_00733058(arg0, (int)D_009565A0);
}

/* @draft 0x00734AD0 ff7 func_00734AD0 */
void func_00734AD0(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956C90);
    }
}

/* @draft 0x00734AED ff7 func_00734AED */
void func_00734AED(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734B1E(arg0, 0, (S_00734B1E_10 *)D_00956CB0);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956CA0);
    }
}

/* @draft 0x00734B1E ff7 func_00734B1E */
void func_00734B1E(s16 arg0, s16 arg1, S_00734B1E_10 *arg2)
{
    S_00733058_m4 *local_4i;

    D_00956824 = D_00956880[arg1];
    D_00956840 = arg2->f00;
    D_00956844 = arg2->f04 - 0x80000;
    D_00956848 = arg2->f08;
    D_0095684C = arg1;
    local_4i = func_00733058(arg0, (int)D_00956808);
    local_4i->f6A = D_00956850[arg1].f00;
    local_4i->f6E = D_00956850[arg1].f04;
    local_4i->f72 = D_00956850[arg1].f08;
    local_4i->f8A = 0xffff;
}

/* @draft 0x00734BC5 ff7 func_00734BC5 */
void func_00734BC5(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956CC0);
        func_00734B1E(arg0, 1, (S_00734B1E_10 *)D_00956CD0);
    }
}

/* @draft 0x00734BF6 ff7 func_00734BF6 */
void func_00734BF6(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956CE0);
        func_00734B1E(arg0, 0, (S_00734B1E_10 *)D_00956CF0);
    }
}

/* @draft 0x00734C27 ff7 func_00734C27 */
void func_00734C27(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956D00);
        func_00734B1E(arg0, 1, (S_00734B1E_10 *)D_00956D10);
    }
}

/* @draft 0x00734C58 ff7 func_00734C58 */
void func_00734C58(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956D20);
        func_00734B1E(arg0, 0, (S_00734B1E_10 *)D_00956D30);
    }
}

/* @draft 0x00734C89 ff7 func_00734C89 */
void func_00734C89(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956D40);
        func_00734B1E(arg0, 1, (S_00734B1E_10 *)D_00956D50);
    }
}

/* @draft 0x00734CBA ff7 func_00734CBA */
void func_00734CBA(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734B1E(arg0, 0, (S_00734B1E_10 *)D_00956D60);
    }
}

/* @draft 0x00734CD9 ff7 func_00734CD9 */
void func_00734CD9(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956D70);
    }
}

/* @draft 0x00734CF6 ff7 func_00734CF6 */
void func_00734CF6(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956D80);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956D8C);
    }
}

/* @draft 0x00734D25 ff7 func_00734D25 */
void func_00734D25(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956D98);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956DA4);
    }
}

/* @draft 0x00734D54 ff7 func_00734D54 */
void func_00734D54(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956DB0);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956DBC);
    }
}

/* @draft 0x00734D83 ff7 func_00734D83 */
void func_00734D83(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734B1E(arg0, 2, (S_00734B1E_10 *)D_00956DC8);
    }
}

/* @draft 0x00734DA2 ff7 func_00734DA2 */
void func_00734DA2(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734B1E(arg0, 3, (S_00734B1E_10 *)D_00956DF0);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956DD8);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956DE4);
    }
}

/* @draft 0x00734DE5 ff7 func_00734DE5 */
void func_00734DE5(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734B1E(arg0, 3, (S_00734B1E_10 *)D_00956E00);
        func_00734B1E(arg0, 0, (S_00734B1E_10 *)D_00956E0C);
    }
}

/* @draft 0x00734E18 ff7 func_00734E18 */
void func_00734E18(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956E18);
    }
}

/* @draft 0x00734E35 ff7 func_00734E35 */
void func_00734E35(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734B1E(arg0, 1, (S_00734B1E_10 *)D_00956E38);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956E28);
    }
}

/* @draft 0x00734E66 ff7 func_00734E66 */
void func_00734E66(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956E58);
        func_00734B1E(arg0, 0, (S_00734B1E_10 *)D_00956E48);
    }
}

/* @draft 0x00734E97 ff7 func_00734E97 */
void func_00734E97(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734B1E(arg0, 2, (S_00734B1E_10 *)D_00956E68);
        func_00734B1E(arg0, 1, (S_00734B1E_10 *)D_00956E74);
    }
}

/* @draft 0x00734ECA ff7 func_00734ECA */
void func_00734ECA(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956E80);
    }
}

/* @draft 0x00734EE7 ff7 func_00734EE7 */
void func_00734EE7(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956E90);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956E9C);
    }
}

/* @draft 0x00734F16 ff7 func_00734F16 */
void func_00734F16(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956EA8);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956EB4);
    }
}

/* @draft 0x00734F45 ff7 func_00734F45 */
void func_00734F45(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956EC0);
        func_00734B1E(arg0, 3, (S_00734B1E_10 *)D_00956ED0);
        func_00734B1E(arg0, 2, (S_00734B1E_10 *)D_00956EDC);
    }
}

/* @draft 0x00734F8A ff7 func_00734F8A */
void func_00734F8A(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956EE8);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956EF4);
    }
}

/* @draft 0x00734FB9 ff7 func_00734FB9 */
void func_00734FB9(s16 arg0, int arg1)
{
    if (arg1) {
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956F00);
        func_00734A8E(arg0, (S_00734A8E_C *)D_00956F0C);
    }
}

/* @draft 0x00734FE8 ff7 func_00734FE8 */
void func_00734FE8(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073500A(arg0, 0xa38, (S_0073500A_10 *)D_00956F18);
    }
}

/* @draft 0x0073500A ff7 func_0073500A */
void func_0073500A(s16 arg0, s16 arg1, S_0073500A_10 *arg2)
{
    S_00733058_m4 *local_4i;

    D_009566A4 = arg1;
    D_009566AA = arg2->f00;
    D_009566AE = arg2->f04;
    D_009566B6 = arg2->f04 + (int)D_00600000;
    D_009566B2 = arg2->f08;
    D_009566C0 = arg2->f0C;
    D_009566C4 = arg2->f10;
    local_4i = func_00733058(arg0, (int)D_00956688);
    local_4i->f6A = arg2->f14;
    local_4i->f72 = arg2->f18;
    local_4i->f76 = arg2->f1C;
}

/* @draft 0x0073509F ff7 func_0073509F */
void func_0073509F(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073500A(arg0, 0x1238, (S_0073500A_10 *)D_00956F38);
    }
}

/* @draft 0x007350C1 ff7 func_007350C1 */
void func_007350C1(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073500A(arg0, 0xa38, (S_0073500A_10 *)D_00956F58);
    }
}

/* @draft 0x007350E3 ff7 func_007350E3 */
void func_007350E3(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073500A(arg0, 0x1238, (S_0073500A_10 *)D_00956F78);
    }
}

/* @draft 0x00735105 ff7 func_00735105 */
void func_00735105(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073500A(arg0, 0xa38, (S_0073500A_10 *)D_00956F98);
    }
}

/* @draft 0x00735127 ff7 func_00735127 */
void func_00735127(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073500A(arg0, 0xa38, (S_0073500A_10 *)D_00956FB8);
        func_0073500A(arg0, 0x1238, (S_0073500A_10 *)D_00956FD8);
    }
}

/* @draft 0x00735160 ff7 func_00735160 */
void func_00735160(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00956FF8);
    }
}

/* @draft 0x00735182 ff7 func_00735182 */
void func_00735182(s16 arg0, s16 arg1, S_00735182_10 *arg2)
{
    D_0095649C = arg1;
    D_009564A2 = arg2->f00;
    D_009564A6 = arg2->f04;
    D_009564AA = arg2->f08;
    func_00733058(arg0, (int)D_00956480);
}

/* @draft 0x007351C5 ff7 func_007351C5 */
void func_007351C5(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00957008);
    }
}

/* @draft 0x007351E7 ff7 func_007351E7 */
void func_007351E7(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735209(arg0, 0xd8e, (S_00735209_10 *)D_00957018);
    }
}

/* @draft 0x00735209 ff7 func_00735209 */
void func_00735209(s16 arg0, s16 arg1, S_00735209_10 *arg2)
{
    S_00733058_m4 *local_4i;

    D_009566FC = arg1;
    D_00956702 = arg2->f00;
    D_00956706 = arg2->f04;
    D_0095670E = arg2->f04 + (int)D_00600000;
    D_0095670A = arg2->f08;
    D_00956718 = arg2->f0C;
    D_0095671C = arg2->f10;
    local_4i = func_00733058(arg0, (int)D_009566E0);
    local_4i->f6A = arg2->f14;
    local_4i->f72 = arg2->f18;
}

/* @draft 0x00735292 ff7 func_00735292 */
void func_00735292(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00957038);
    }
}

/* @draft 0x007352B4 ff7 func_007352B4 */
void func_007352B4(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735209(arg0, 0x58e, (S_00735209_10 *)D_00957048);
    }
}

/* @draft 0x007352D6 ff7 func_007352D6 */
void func_007352D6(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00957068);
    }
}

/* @draft 0x007352F8 ff7 func_007352F8 */
void func_007352F8(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00957078);
    }
}

/* @draft 0x0073531A ff7 func_0073531A */
void func_0073531A(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735209(arg0, 0xd8e, (S_00735209_10 *)D_00957088);
        func_00735209(arg0, 0xd8e, (S_00735209_10 *)D_009570A8);
    }
}

/* @draft 0x00735353 ff7 func_00735353 */
void func_00735353(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_009570C8);
    }
}

/* @draft 0x00735375 ff7 func_00735375 */
void func_00735375(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_009570D8);
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_009570E4);
    }
}

/* @draft 0x007353AE ff7 func_007353AE */
void func_007353AE(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735209(arg0, 0x58e, (S_00735209_10 *)D_009570F0);
        func_00735209(arg0, 0xd8e, (S_00735209_10 *)D_00957110);
    }
}

/* @draft 0x007353E7 ff7 func_007353E7 */
void func_007353E7(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00957130);
    }
}

/* @draft 0x00735409 ff7 func_00735409 */
void func_00735409(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00957140);
    }
}

/* @draft 0x0073542B ff7 func_0073542B */
void func_0073542B(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00957150);
    }
}

/* @draft 0x0073544D ff7 func_0073544D */
void func_0073544D(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00957160);
    }
}

/* @draft 0x0073546F ff7 func_0073546F */
void func_0073546F(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_00957170);
        func_00735182(arg0, 0x98e, (S_00735182_10 *)D_0095717C);
    }
}

/* @draft 0x007354A8 ff7 func_007354A8 */
void func_007354A8(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735209(arg0, 0xd8e, (S_00735209_10 *)D_00957188);
        func_00735209(arg0, 0x58e, (S_00735209_10 *)D_009571A8);
    }
}

/* @draft 0x007354E1 ff7 func_007354E1 */
void func_007354E1(s16 arg0, int arg1)
{
    if (arg1 && D_00917950->f78 > 80) {
        func_0073389B(arg0, 0x955, 3, (S_0073389B_14 *)D_009571C8);
    }
}

/* @draft 0x00735513 ff7 func_00735513 */
void func_00735513(int arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0xd1c, 0, (S_00735543_14 *)D_009571D8);
    }
    func_007355A9(arg0);
}

/* @draft 0x00735543 ff7 func_00735543 */
void func_00735543(s16 arg0, s16 arg1, s16 arg2, S_00735543_14 *arg3)
{
    D_009564C8 = arg2 * 3 + 248;
    D_009564E4 = arg1;
    D_009564EA = arg3->f00;
    D_009564F2 = arg3->f08;
    D_009564EE = arg3->f04;
    D_009564F6 = arg3->f04 + 0x400000;
    func_00733058(arg0, (int)&D_009564C8);
}

/* @draft 0x007355A9 ff7 func_007355A9 */
void func_007355A9(int arg0)
{
    if (D_00917950->fEC != arg0) {
    } else if (*(u8 *)((char *)D_00917950 + 340) == 11) {
    } else if ((int)(D_00917950->f160 - D_00917950->f170) >> 12 > 576) {
        func_00735602();
    }
}

/* @draft 0x00735602 ff7 func_00735602 */
void func_00735602(void)
{
    int local_4i;

    D_00917950->f154 = 11;
    local_4i = (int)D_00917950->f17C;
    if (local_4i < 0) {
        local_4i = -local_4i;
    }
    if (local_4i < 0x40000) {
        local_4i = 0x40000;
    }
    D_00917950->f17C = (float)local_4i;
    func_0071FD41(2, 268, 0);
}

/* @draft 0x00735669 ff7 func_00735669 */
void func_00735669(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0xd1c, 1, (S_00735543_14 *)D_009571E8);
        func_00735543(arg0, 0xd1c, 2, (S_00735543_14 *)D_009571F4);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x007356B2 ff7 func_007356B2 */
void func_007356B2(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0xd1c, 0, (S_00735543_14 *)D_00957200);
        func_0073571A(arg0, 0xd1c, 249, (S_0073571A_14 *)D_0095720C);
        func_0073571A(arg0, 0x151c, 252, (S_0073571A_14 *)D_00957218);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x0073571A ff7 func_0073571A */
void func_0073571A(s16 arg0, s16 arg1, s16 arg2, S_0073571A_14 *arg3)
{
    D_00956510 = arg2;
    D_0095652C = arg1;
    D_00956532 = arg3->f00;
    D_00956536 = arg3->f04;
    D_0095653A = arg3->f08;
    D_0095653E = arg3->f04 + 0x400000;
    func_00733058(arg0, (int)&D_00956510);
}

/* @draft 0x00735778 ff7 func_00735778 */
void func_00735778(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0x51c, 1, (S_00735543_14 *)D_00957228);
        func_00735543(arg0, 0x51c, 2, (S_00735543_14 *)D_00957234);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x007357C1 ff7 func_007357C1 */
void func_007357C1(int arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0x51c, 0, (S_00735543_14 *)D_00957240);
    }
    func_007355A9(arg0);
}

/* @draft 0x007357F1 ff7 func_007357F1 */
void func_007357F1(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0x51c, 1, (S_00735543_14 *)D_00957250);
        func_00735543(arg0, 0x51c, 2, (S_00735543_14 *)D_0095725C);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x0073583A ff7 func_0073583A */
void func_0073583A(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0x51c, 0, (S_00735543_14 *)D_00957268);
        func_0073571A(arg0, 0x51c, 255, (S_0073571A_14 *)D_00957274);
        func_0073571A(arg0, 0xd1c, 249, (S_0073571A_14 *)D_00957280);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x007358A2 ff7 func_007358A2 */
void func_007358A2(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0x51c, 1, (S_00735543_14 *)D_00957290);
        func_00735543(arg0, 0x51c, 2, (S_00735543_14 *)D_0095729C);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x007358EB ff7 func_007358EB */
void func_007358EB(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0x51c, 0, (S_00735543_14 *)D_009572A8);
        func_0073571A(arg0, 0x51c, 252, (S_0073571A_14 *)D_009572B4);
        func_0073571A(arg0, 0xd1c, 255, (S_0073571A_14 *)D_009572C0);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x00735953 ff7 func_00735953 */
void func_00735953(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0x51c, 1, (S_00735543_14 *)D_009572D0);
        func_00735543(arg0, 0x51c, 2, (S_00735543_14 *)D_009572DC);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x0073599C ff7 func_0073599C */
void func_0073599C(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0x51c, 0, (S_00735543_14 *)D_009572E8);
        func_0073571A(arg0, 0x51c, 252, (S_0073571A_14 *)D_009572F4);
        func_0073571A(arg0, 0xd1c, 255, (S_0073571A_14 *)D_00957300);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x00735A04 ff7 func_00735A04 */
void func_00735A04(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0x51c, 1, (S_00735543_14 *)D_00957310);
        func_00735543(arg0, 0x51c, 2, (S_00735543_14 *)D_0095731C);
        func_0073571A(arg0, 0x51c, 249, (S_0073571A_14 *)D_00957328);
        func_0073571A(arg0, 0xd1c, 252, (S_0073571A_14 *)D_00957334);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x00735A85 ff7 func_00735A85 */
void func_00735A85(int arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0xd1c, 0, (S_00735543_14 *)D_00957340);
    }
    func_007355A9(arg0);
}

/* @draft 0x00735AB5 ff7 func_00735AB5 */
void func_00735AB5(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0xd1c, 1, (S_00735543_14 *)D_00957350);
        func_00735543(arg0, 0xd1c, 2, (S_00735543_14 *)D_0095735C);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x00735AFE ff7 func_00735AFE */
void func_00735AFE(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0xd1c, 0, (S_00735543_14 *)D_00957368);
        func_0073571A(arg0, 0x151c, 255, (S_0073571A_14 *)D_00957374);
        func_0073571A(arg0, 0x151c, 252, (S_0073571A_14 *)D_00957380);
        func_0073571A(arg0, 0xd1c, 252, (S_0073571A_14 *)D_0095738C);
        func_0073571A(arg0, 0xd1c, 255, (S_0073571A_14 *)D_00957398);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x00735BA2 ff7 func_00735BA2 */
void func_00735BA2(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735543(arg0, 0xd1c, 1, (S_00735543_14 *)D_009573A8);
        func_00735543(arg0, 0xd1c, 2, (S_00735543_14 *)D_009573B4);
    }
    func_007355A9(*(int *)&arg0);
}

/* @draft 0x00735BEB ff7 func_00735BEB */
void func_00735BEB(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_009573C0);
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_009573CC);
    }
}

/* @draft 0x00735C1E ff7 func_00735C1E */
void func_00735C1E(s16 arg0, s16 arg1, S_00735C1E_10 *arg2)
{
    D_00956558 = arg1 + 257;
    D_00956574 = 0xe00;
    D_0095657A = arg2->f00;
    D_0095657E = arg2->f04;
    D_00956582 = arg2->f08;
    func_00733058(arg0, (int)&D_00956558);
}

/* @draft 0x00735C6F ff7 func_00735C6F */
void func_00735C6F(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_009573D8);
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_009573E4);
    }
}

/* @draft 0x00735CA2 ff7 func_00735CA2 */
void func_00735CA2(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 0, (S_00735CDF_14 *)D_009573F0);
        func_00735CDF(arg0, 0x600, 1, (S_00735CDF_14 *)D_009573FC);
    }
}

/* @draft 0x00735CDF ff7 func_00735CDF */
void func_00735CDF(s16 arg0, s16 arg1, s16 arg2, S_00735CDF_14 *arg3)
{
    int local_8a;
    S_00733058_m4 *local_4i;

    local_8a = (arg2 & 1 ? -192 : 192) << 12;
    D_009567D4 = arg1;
    D_009567F0 = arg3->f00 + local_8a;
    D_009567F4 = arg3->f04 - 0x400000;
    D_009567F8 = arg3->f08 + local_8a;
    D_009567E6 = arg3->f04 - 0x80000;
    D_009567FC = arg2 & 2 ? 104 : 144;
    local_4i = func_00733058(arg0, (int)D_009567B8);
    local_8a = D_00956800[arg2] << 12;
    local_4i->f6A = local_8a;
    local_4i->f72 = local_8a;
    local_4i->f8A = 0xffff;
}

/* @draft 0x00735DAC ff7 func_00735DAC */
void func_00735DAC(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_00957408);
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_00957414);
    }
}

/* @draft 0x00735DDF ff7 func_00735DDF */
void func_00735DDF(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 0, (S_00735CDF_14 *)D_00957420);
        func_00735CDF(arg0, 0x600, 1, (S_00735CDF_14 *)D_0095742C);
    }
}

/* @draft 0x00735E1C ff7 func_00735E1C */
void func_00735E1C(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_00957438);
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_00957444);
    }
}

/* @draft 0x00735E4F ff7 func_00735E4F */
void func_00735E4F(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_00957450);
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_0095745C);
    }
}

/* @draft 0x00735E82 ff7 func_00735E82 */
void func_00735E82(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_00957468);
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_00957474);
    }
}

/* @draft 0x00735EB5 ff7 func_00735EB5 */
void func_00735EB5(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 3, (S_00735CDF_14 *)D_00957480);
    }
}

/* @draft 0x00735ED9 ff7 func_00735ED9 */
void func_00735ED9(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 2, (S_00735CDF_14 *)D_00957490);
    }
}

/* @draft 0x00735EFD ff7 func_00735EFD */
void func_00735EFD(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_009574A0);
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_009574AC);
    }
}

/* @draft 0x00735F30 ff7 func_00735F30 */
void func_00735F30(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_009574B8);
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_009574C4);
    }
}

/* @draft 0x00735F63 ff7 func_00735F63 */
void func_00735F63(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 1, (S_00735CDF_14 *)D_009574D0);
        func_00735CDF(arg0, 0x600, 0, (S_00735CDF_14 *)D_009574DC);
    }
}

/* @draft 0x00735FA0 ff7 func_00735FA0 */
void func_00735FA0(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 3, (S_00735CDF_14 *)D_009574E8);
    }
}

/* @draft 0x00735FC4 ff7 func_00735FC4 */
void func_00735FC4(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 2, (S_00735CDF_14 *)D_009574F8);
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_00957508);
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_00957514);
    }
}

/* @draft 0x00736010 ff7 func_00736010 */
void func_00736010(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 3, (S_00735CDF_14 *)D_00957520);
    }
}

/* @draft 0x00736034 ff7 func_00736034 */
void func_00736034(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 2, (S_00735CDF_14 *)D_00957530);
    }
}

/* @draft 0x00736058 ff7 func_00736058 */
void func_00736058(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735CDF(arg0, 0x600, 1, (S_00735CDF_14 *)D_00957540);
    }
}

/* @draft 0x0073607C ff7 func_0073607C */
void func_0073607C(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_00957550);
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_0095755C);
    }
}

/* @draft 0x007360AF ff7 func_007360AF */
void func_007360AF(int arg0)
{
    s16 local_4i;

    if (arg0 != D_00917950->fEC) {
    } else {
        local_4i = D_00917950->fEE - 60 >> 1;
        if (local_4i < 0) {
        } else if (*(s8 *)((char *)D_00917950 + 340) == 11) {
        } else if ((int)(D_00917950->f160 - D_00917950->f170) >> 12 > D_00957568[local_4i]) {
            func_00735602();
        }
    }
}

/* @draft 0x00736133 ff7 func_00736133 */
void func_00736133(int arg0)
{
    s16 local_4i;

    if (arg0 != D_00917950->fEC) {
    } else {
        local_4i = D_00917950->fEE - 48 >> 1;
        if (local_4i < 0) {
        } else if (*(s8 *)((char *)D_00917950 + 340) == 11) {
        } else if ((int)(D_00917950->f160 - D_00917950->f170) >> 12 > D_00957568[local_4i]) {
            func_00735602();
        }
    }
}

/* @draft 0x007361B7 ff7 func_007361B7 */
void func_007361B7(s16 arg0, int arg1)
{
    if (arg1) {
        func_00735C1E(arg0, 0, (S_00735C1E_10 *)D_00957580);
        func_00735C1E(arg0, 1, (S_00735C1E_10 *)D_0095758C);
    }
}

/* @draft 0x007361EA ff7 func_007361EA */
void func_007361EA(s16 arg0, int arg1)
{
    if (arg1 && D_00917950->f78 > 80) {
        func_0073389B(arg0, 0x785, 3, (S_0073389B_14 *)D_00957598);
    }
}

/* @draft 0x0073621C ff7 func_0073621C */
void func_0073621C(int arg0, int arg1)
{
    if (arg1) {
        func_0071FD41(4, 205, 0);
    }
}

/* @draft 0x00736238 ff7 func_00736238 */
void func_00736238(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0, 0, (S_0073628B_14 *)D_009575A8);
        func_0073628B(arg0, 0xa00, 2, (S_0073628B_14 *)D_009575B8);
        func_0073628B(arg0, 0x400, 3, (S_0073628B_14 *)D_009575C8);
    }
}

/* @draft 0x0073628B ff7 func_0073628B */
void func_0073628B(s16 arg0, s16 arg1, s16 arg2, S_0073628B_14 *arg3)
{
    S_00733058_m4 *local_4i;

    if (arg2 & 2) {
        D_009567A4 = 0;
        D_00956780 = 0;
    } else {
        D_009567A4 = (int)func_00733105;
    }
    D_00956770 = (arg2 & 1) + 268;
    D_0095678C = arg1;
    D_00956792 = arg3->f00;
    D_00956796 = arg3->f04 - arg3->f0C;
    D_0095679E = arg3->f04 + 0x20000;
    D_0095679A = arg3->f08;
    D_009567A8 = arg2;
    local_4i = func_00733058(arg0, (int)&D_00956770);
}

/* @draft 0x00736333 ff7 func_00736333 */
void func_00736333(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0x800, 0, (S_0073628B_14 *)D_009575D8);
        func_0073628B(arg0, 768, 2, (S_0073628B_14 *)D_009575E8);
    }
}

/* @draft 0x00736370 ff7 func_00736370 */
void func_00736370(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0xc00, 2, (S_0073628B_14 *)D_009575F8);
        func_0073628B(arg0, 0, 1, (S_0073628B_14 *)D_00957608);
        func_0073628B(arg0, 0x700, 2, (S_0073628B_14 *)D_00957618);
    }
}

/* @draft 0x007363C3 ff7 func_007363C3 */
void func_007363C3(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0x600, 2, (S_0073628B_14 *)D_00957628);
        func_0073628B(arg0, 0xc00, 2, (S_0073628B_14 *)D_00957638);
    }
}

/* @draft 0x00736400 ff7 func_00736400 */
void func_00736400(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0x600, 2, (S_0073628B_14 *)D_00957648);
        func_0073628B(arg0, 0xc00, 2, (S_0073628B_14 *)D_00957658);
    }
}

/* @draft 0x0073643D ff7 func_0073643D */
void func_0073643D(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0xe00, 0, (S_0073628B_14 *)D_00957668);
        func_0073628B(arg0, 0x700, 0, (S_0073628B_14 *)D_00957678);
        func_0073628B(arg0, 256, 0, (S_0073628B_14 *)D_00957680);
        func_0073628B(arg0, 768, 0, (S_0073628B_14 *)D_00957688);
    }
}

/* @draft 0x007364AC ff7 func_007364AC */
void func_007364AC(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0, 2, (S_0073628B_14 *)D_009576A8);
        func_0073628B(arg0, 0x800, 2, (S_0073628B_14 *)D_009576B8);
        func_0073628B(arg0, 0x400, 3, (S_0073628B_14 *)D_009576C8);
    }
}

/* @draft 0x007364FF ff7 func_007364FF */
void func_007364FF(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0, 0, (S_0073628B_14 *)D_009576D8);
        func_0073628B(arg0, 256, 2, (S_0073628B_14 *)D_009576E8);
    }
}

/* @draft 0x00736539 ff7 func_00736539 */
void func_00736539(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0, 0, (S_0073628B_14 *)D_009576F8);
        func_0073628B(arg0, 0x500, 2, (S_0073628B_14 *)D_00957708);
    }
}

/* @draft 0x00736573 ff7 func_00736573 */
void func_00736573(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0, 0, (S_0073628B_14 *)D_00957718);
        func_0073628B(arg0, 0, 3, (S_0073628B_14 *)D_00957728);
    }
}

/* @draft 0x007365AA ff7 func_007365AA */
void func_007365AA(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0, 2, (S_0073628B_14 *)D_00957738);
        func_0073628B(arg0, 0xc00, 0, (S_0073628B_14 *)D_00957748);
    }
}

/* @draft 0x007365E4 ff7 func_007365E4 */
void func_007365E4(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 768, 2, (S_0073628B_14 *)D_00957758);
        func_0073628B(arg0, 0xf00, 3, (S_0073628B_14 *)D_00957768);
    }
}

/* @draft 0x00736621 ff7 func_00736621 */
void func_00736621(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0, 0, (S_0073628B_14 *)D_00957778);
        func_0073628B(arg0, 0x400, 0, (S_0073628B_14 *)D_00957788);
        func_0073628B(arg0, 0x800, 2, (S_0073628B_14 *)D_00957798);
        func_0073628B(arg0, 0xc00, 2, (S_0073628B_14 *)D_009577A8);
    }
}

/* @draft 0x0073668D ff7 func_0073668D */
void func_0073668D(s16 arg0, int arg1)
{
    if (arg1) {
        func_0073628B(arg0, 0, 1, (S_0073628B_14 *)D_009577B8);
        func_0073628B(arg0, 512, 2, (S_0073628B_14 *)D_009577C8);
    }
}

/* @draft 0x007366C7 ff7 func_007366C7 */
void func_007366C7(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_009577D8);
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_009577E4);
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_009577F0);
    }
}

/* @draft 0x0073671D ff7 func_0073671D */
void func_0073671D(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_00957800);
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_0095780C);
    }
}

/* @draft 0x0073675A ff7 func_0073675A */
void func_0073675A(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_00957818);
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_00957824);
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_00957830);
    }
}

/* @draft 0x007367B0 ff7 func_007367B0 */
void func_007367B0(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_00957840);
        func_00733A20(arg0, 0x12ab, 2, (S_00733A20_14 *)D_0095784C);
    }
}

/* @draft 0x007367ED ff7 func_007367ED */
void func_007367ED(s16 arg0, int arg1)
{
    if (arg1) {
        func_00733DD2(arg0, 683, 2, (S_00733DD2_14 *)D_00957858);
        func_00733DD2(arg0, 683, 2, (S_00733DD2_14 *)D_00957864);
    }
}

/* @draft 0x0073682A ff7 func_0073682A */
void func_0073682A(void)
{
    int local_8a;
    int *local_4i;

    local_8a = 151;
    local_4i = (int *)&D_00DCD790[0];
    while (local_8a--) {
        *local_4i = 0;
        local_4i++;
    }
    D_00DCEC6C = 0;
}

/* @draft 0x0073686F ff7 func_0073686F */
void func_0073686F(s16 arg0)
{
    int local_4i;

    local_4i = 0;
    if (!D_00DCD790[arg0]) {
        D_00DCD790[arg0] = 1;
        local_4i = 1;
    }
    if (D_00957870[arg0]) {
        ((int (*)(int, int))D_00957870[arg0])(arg0, local_4i);
    }
}

/* @draft 0x007368C4 ff7 func_007368C4 */
void func_007368C4(void)
{
    int local_8a;
    u8 *local_4i;

    local_8a = 32;
    for (local_4i = (u8 *)D_00DCDA60; local_8a--; local_4i += 144) {
        *local_4i = 0;
    }
    D_00DCEC7C = 0;
}

/* WHAT IT DOES: Moves the actors of the slope, puts them into the list of things to draw and looks for
 *      hits.
 * HOW: Goes over the 32 actors of D_00DCDA60. One behind the rider is taken out. The function in f38 is
 *      called, the turn of the actor is made once and kept, and the rider is compared with the height and the
 *      circle of the actor.
 * Entry: arg0 = the work area
 * Exit: nothing */
/* @implements 0x0073690A ff7 func_0073690A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0073690A(S_0073690A_8 *arg0)
{
    S_0073690A_m28 *local_28k;
    S_0073690A_m24 *local_24i;
    s16 *local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    S_0073690A_mC *local_Ci;
    S_0073690A_m8 *local_8h;
    int local_4i;

    arg0->f24 = D_00917950->fEC;
    arg0->f02 = D_00917950->f6E;
    local_8h = (S_0073690A_m8 *)((int)arg0 + 0x4ec);
    local_8h->f00 = (int)D_00917950->f16C >> 12;
    local_8h->f04 = (int)D_00917950->f170 >> 12;
    local_8h->f08 = (int)D_00917950->f174 >> 12;
    local_1Cg = 0;
    for (local_Ci = (S_0073690A_mC *)D_00DCDA60; local_1Cg < 32; local_1Cg++, local_Ci++) {
        if (!local_Ci->f00) {
            continue;
        }
        if (local_Ci->f02 < arg0->f24) {
            local_Ci->f00 = 0;
            D_00DCEC7C = local_1Cg;
            continue;
        }
        if (arg0->f02 && (local_Ci->f38 && (((int (*)(int))local_Ci->f38)((int)local_Ci), !local_Ci->f00))) {
            continue;
        }
        if (local_Ci->f8A == 0xffff) {
            continue;
        }
        if (D_00917950->f270 && (local_Ci->f8A && (local_Ci->f8C++, local_Ci->f8C & 1))) {
            continue;
        }
        if (!local_Ci->f24) {
            func_00662598((P_009E5084 *)((int)local_Ci + 30), (S_005D2B8F_C *)((int)arg0 + 68));
            local_18e = local_Ci->f08;
            if (local_18e) {
                local_20f = (s16 *)((int)arg0 + 68);
                local_14c = 9;
                while (local_14c--) {
                    *local_20f <<= local_18e;
                    local_20f++;
                }
            }
            memcpy((char *)((int)local_Ci + 76), (char *)((int)arg0 + 68), 30);
            local_Ci->f24 = 1;
        } else {
            memcpy((char *)((int)arg0 + 68), (char *)((int)local_Ci + 76), 30);
        }
        arg0->f56 = (local_Ci->f26 >> 12) - arg0->f18;
        arg0->f5A = (local_Ci->f2A >> 12) - arg0->f1C;
        arg0->f5E = (local_Ci->f2E >> 12) - arg0->f20;
        func_00660CBB((S_005D2B8F_C *)((int)arg0 + 68), (S_00660CBB_C *)((int)arg0 + 108));
        if (D_00917950->f270) {
            local_24i = (S_0073690A_m24 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
            D_00DCC2F0++;
            memcpy((char *)local_24i, (char *)((int)arg0 + 108), 64);
            local_24i->f40 = 0;
            local_24i->f42 = local_Ci->f04;
            local_24i->f44 = local_Ci->f0C;
            local_24i->f48 = local_Ci->f10;
            if (local_Ci->f06) {
                local_28k = (S_0073690A_m28 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
                D_00DCC2F0++;
                local_28k->f40 = 2;
                local_28k->f42 = local_Ci->f06;
                local_28k->f44 = local_Ci->f0C;
                local_28k->f48 = local_Ci->f10;
            }
        }
        if (!local_Ci->f14) {
            continue;
        }
        if (local_Ci->f02 != arg0->f24) {
            continue;
        }
        switch ((u8)D_00917950->f154) {
        case 10:
        case 12:
        case 14:
            if (D_00917950->f156 < 8) {
                continue;
            }
        }
        local_18e = local_Ci->f2A >> 12;
        local_14c = local_18e - local_Ci->f16;
        if (local_8h->f04 < local_14c) {
            continue;
        }
        local_14c = local_18e + 256;
        if (local_8h->f04 > local_14c) {
            continue;
        }
        local_14c = local_18e - local_Ci->f18;
        local_10a = local_8h->f04 < local_14c;
        local_4i = local_Ci->f14;
        local_14c = abs(local_8h->f00 - (local_Ci->f26 >> 12));
        if (local_14c > local_4i) {
            continue;
        }
        local_18e = abs(local_8h->f08 - (local_Ci->f2E >> 12));
        if (local_18e > local_4i) {
            continue;
        }
        local_14c = func_006631F6(local_14c * local_14c + local_18e * local_18e);
        if (local_14c > local_4i) {
            continue;
        }
        local_Ci->f01 |= 1;
        if (local_Ci->f1A == 255) {
            continue;
        }
        func_0071B966();
        if (D_00917950->f15C > 256) {
            local_10a += 2;
            local_Ci->f01 |= 2;
            local_Ci->f7C = (int)D_00917950->f178;
            local_Ci->f80 = (int)D_00917950->f180;
        }
        if (*(u8 *)((char *)local_Ci + local_10a + 26)) {
            local_14c = *(u8 *)((char *)local_Ci + local_10a + 26);
            if (local_14c == 128) {
                if (*(s8 *)((char *)D_00917950 + 340) == 11) {
                    local_14c = 12;
                } else {
                    local_14c = D_00917950->f15C > 640 ? 8 : 12;
                }
            }
            if (local_14c == 8) {
                if (D_00917950->fEE % 12 >= 6) {
                    local_14c++;
                }
                D_00917950->f178 -= D_00917950->f178 * 0.5f;
                D_00917950->f180 -= D_00917950->f180 * 0.5f;
            }
            D_00917950->f154 = local_14c;
        } else {
            D_00917950->f180 = 0.0f;
            D_00917950->f178 = 0.0f;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
