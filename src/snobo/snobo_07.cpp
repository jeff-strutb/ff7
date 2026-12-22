#include "game.h"

/* @draft 0x0072B5C0 ff7 func_0072B5C0 */
void func_0072B5C0(S_0072B5C0_8 *arg0)
{
    if (arg0->f01) {
        D_00DCD784 = arg0->f02;
        if (arg0->f01 & 2) {
            arg0->f6A = arg0->f7C;
            arg0->f6E = -0x28000;
            arg0->f72 = arg0->f80;
            func_0071FD41(3, 240, 0);
            arg0->f14 = 0;
            arg0->f38 = (int)func_0072B69D;
        } else {
            arg0->f38 = (int)func_0072B642;
        }
    }
}

/* @draft 0x0072B642 ff7 func_0072B642 */
void func_0072B642(S_0072E6A4_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
}

/* @draft 0x0072B69D ff7 func_0072B69D */
void func_0072B69D(S_0072B69D_8 *arg0)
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

/* @draft 0x0072B753 ff7 func_0072B753 */
void func_0072B753(S_0072B753_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(3, 240, 0);
            arg0->f38 = (int)func_0072B7B8;
        } else {
            arg0->f38 = (int)func_0072B642;
        }
    }
    if (arg0->f3C == 2) {
        func_0072B84A(arg0);
    }
}

/* @draft 0x0072B7B8 ff7 func_0072B7B8 */
void func_0072B7B8(S_0072B7B8_8 *arg0)
{
    arg0->f1E = -func_00661FF8(func_00661FF8(arg0->f84 * 32) >> 4) >> 3;
    arg0->f24 = 0;
    if (arg0->f84++ > 120 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
}

/* @draft 0x0072B84A ff7 func_0072B84A */
void func_0072B84A(S_0072B753_8 *arg0)
{
    arg0->f22 = func_00661FF8(func_00661FF8(arg0->f86++ * 32) >> 4) >> 3;
    arg0->f24 = 0;
}

/* @draft 0x0072B8A5 ff7 func_0072B8A5 */
void func_0072B8A5(S_0072B8A5_8 *arg0)
{
    int local_4i;

    if (arg0->f2E - (int)D_00917950->f174 > (int)D_00700000) {
    } else {
        local_4i = (int)D_00917950->f180 >> 1;
        if (local_4i < 0x8000) {
            local_4i = 0x8000;
        }
        arg0->f72 = local_4i;
        arg0->f6A = arg0->f84 ? -local_4i : local_4i;
        arg0->f8A = 0;
        arg0->f14 = 64;
        arg0->f38 = (int)func_0072B945;
    }
}

/* @draft 0x0072B945 ff7 func_0072B945 */
void func_0072B945(S_0072CA94_8 *arg0)
{
    int local_4i;

    if (arg0->f01) {
        func_0072BAA4(arg0);
    } else {
        local_4i = (int)D_00917950->f174 - arg0->f2E >> 12;
        if (local_4i > 512) {
            arg0->f00 = 0;
        } else {
            arg0->f26 += arg0->f6A;
            arg0->f2E += arg0->f72;
            arg0->f2A = func_0072BA78(arg0->f2E);
            local_4i = arg0->f26 >> 12 & 0xfffff;
            if (arg0->f84) {
                if (local_4i < 0xf0364) {
                    arg0->f20 += 128;
                    arg0->f24 = 0;
                    arg0->f6E = -0x10000;
                    if (local_4i < 0xefde6) {
                        arg0->f38 = (int)func_0072BF8D;
                    }
                }
            } else if (local_4i > 0xf0364) {
                arg0->f20 -= 128;
                arg0->f24 = 0;
                arg0->f6E = -0x10000;
                if (local_4i > 0xf08e5) {
                    arg0->f38 = (int)func_0072BF8D;
                }
            }
        }
    }
}

/* @draft 0x0072BA78 ff7 func_0072BA78 */
int func_0072BA78(int arg0)
{
    arg0 = (arg0 >> 12) - 0xb042;
    return arg0 * 0x5865 / 0x14a33 + 0x10a36 << 12;
}

/* @draft 0x0072BAA4 ff7 func_0072BAA4 */
void func_0072BAA4(S_0072CA94_8 *arg0)
{
    arg0->f14 = 0;
    arg0->f6A = arg0->f7C * 3 / 4;
    arg0->f6E = -0x20000;
    arg0->f72 = arg0->f80 * 3 / 4;
    arg0->f38 = (int)func_0072BB0A;
    func_0071FD41(3, 309, 0);
}

/* @draft 0x0072BB0A ff7 func_0072BB0A */
void func_0072BB0A(S_0072BB0A_8 *arg0)
{
    S_0072BD02_m4 *local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_8e = (int)D_00917950->f174 - arg0->f2E >> 12;
    if (local_8e > 512) {
        arg0->f00 = 0;
    } else {
        arg0->f04 = 211;
        arg0->f06 = 212;
        arg0->f26 += arg0->f6A;
        arg0->f2E += arg0->f72;
        local_4i = func_0072BA78(arg0->f2E);
        arg0->f6E += 0x1000;
        local_Cd = arg0->f2A + arg0->f6E;
        if (arg0->f6E > 0 && local_Cd > local_4i - 0x40000) {
            local_Cd = local_4i;
            arg0->f04 = 226;
            arg0->f06 = 0;
            arg0->f20 = 512;
            arg0->f38 = (int)func_0072BE46;
            arg0->f6E = -0x20000;
            arg0->f6A >>= 1;
            arg0->f72 >>= 1;
            arg0->f84 = 0;
            D_00954362 = arg0->f26;
            D_00954366 = local_Cd;
            D_0095436A = arg0->f2E;
            local_10i = func_0072BD02(func_0072BE20(arg0->f2E), (int)D_00954340, 1);
            local_8e = arg0->f2E - (int)D_00917950->f174 >> 12;
            if (local_8e > 0 && local_8e < 0x1000) {
                func_0071FD41(4, 427, 127 - (local_8e >> 5));
            }
        }
        arg0->f2A = local_Cd;
        if (arg0->f86++ < 64) {
            arg0->f1E += -32;
            arg0->f24 = 0;
        }
    }
}

/* @draft 0x0072BD02 ff7 func_0072BD02 */
S_0072BD02_m4 *func_0072BD02(s16 arg0, int arg1, u8 arg2)
{
    S_0072BD02_m4 *local_4i;

    local_4i = func_0072BDB1();
    if (local_4i) {
        local_4i->f00 = arg2;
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

/* @draft 0x0072BDB1 ff7 func_0072BDB1 */
S_0072BD02_m4 *func_0072BDB1(void)
{
    int local_Cb;
    S_0072BD02_m4 *local_8;
    int local_4i;

    local_Cb = 32;
    for (local_4i = D_00DCD788; local_Cb--; local_4i = local_4i + 1 & 0x1f) {
        local_8 = (S_0072BD02_m4 *)(local_4i * 144 + (int)D_00DCC580);
        if (!local_8->f00) {
            D_00DCD788 = local_4i + 1 & 0x1f;
            return local_8;
        }
    }
    return 0;
}

/* @draft 0x0072BE20 ff7 func_0072BE20 */
int func_0072BE20(int arg0)
{
    arg0 = (arg0 >> 12) - 0xb042;
    return arg0 * 57 / 0x14a33 + 142;
}

/* @draft 0x0072BE46 ff7 func_0072BE46 */
void func_0072BE46(S_0072BE46_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    } else {
        arg0->f26 += arg0->f6A;
        arg0->f6E += 0x1000;
        arg0->f2A += arg0->f6E;
        arg0->f2E += arg0->f72;
        arg0->f1E += 0xfe00;
        arg0->f24 = 0;
    }
}

/* @draft 0x0072BF06 ff7 func_0072BF06 */
void func_0072BF06(S_0072BF06_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(3, 309, 0);
        }
        arg0->f84 = 0;
        arg0->f38 = (int)func_0072B642;
    }
    arg0->f04 = D_00954388[arg0->f84 >> 2 & 3];
    arg0->f84++;
}

/* @draft 0x0072BF8D ff7 func_0072BF8D */
void func_0072BF8D(S_0072BF8D_8 *arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = (int)D_00917950->f174 - arg0->f2E >> 12;
    if (local_8 > 512) {
        arg0->f00 = 0;
    } else {
        arg0->f04 = 211;
        arg0->f06 = 212;
        arg0->f26 += arg0->f6A;
        arg0->f2E += arg0->f72;
        local_4i = func_0072BA78(arg0->f2E);
        arg0->f6E += 0x1000;
        local_Cb = arg0->f2A + arg0->f6E;
        if (arg0->f6E > 0 && local_Cb > local_4i - 0x40000) {
            arg0->f00 = 0;
        } else {
            arg0->f2A = local_Cb;
            arg0->f1E += 0xffc0;
            arg0->f24 = 0;
        }
    }
}

/* @draft 0x0072C073 ff7 func_0072C073 */
void func_0072C073(S_0072C073_8 *arg0)
{
    if (arg0->f2E - (int)D_00917950->f174 > 0x200000) {
    } else {
        arg0->f8A = 0;
        arg0->f72 = (int)D_00917950->f180;
        arg0->f14 = 64;
        arg0->f38 = (int)func_0072C0D0;
    }
}

/* @draft 0x0072C0D0 ff7 func_0072C0D0 */
void func_0072C0D0(S_0072CA94_8 *arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (arg0->f01) {
        func_0072BAA4(arg0);
    } else {
        local_Cb = (int)D_00917950->f174;
        local_8 = arg0->f72 + (arg0->f2E > local_Cb ? -0x400 : 0x800);
        if (local_8 < 0x4000) {
            local_8 = 0x4000;
        }
        arg0->f72 = local_8;
        local_8 = arg0->f2E + arg0->f72;
        local_4i = local_Cb - local_8;
        if (D_00917950->f15C > 512) {
            if (local_4i > 0x80000) {
                local_8 = local_Cb - 0x80000;
                if (arg0->f72 < (int)D_00917950->f180) {
                    arg0->f72 = (int)D_00917950->f180;
                }
            } else if (local_4i < -0x1000000) {
                local_8 = local_Cb + 0x1000000;
            }
        }
        arg0->f2E = local_8;
        arg0->f2A = func_0072BA78(arg0->f2E);
        arg0->f84 += 16;
        arg0->f26 += func_00661FBD(arg0->f84) * 16;
        if (local_8 > arg0->f3C) {
            arg0->f86 = 0;
            arg0->f38 = (int)func_0072C249;
        }
    }
}

/* @draft 0x0072C249 ff7 func_0072C249 */
void func_0072C249(S_0072CA94_8 *arg0)
{
    if (arg0->f01) {
        func_0072BAA4(arg0);
    } else {
        arg0->f84 += 16;
        arg0->f26 += func_00661FBD(arg0->f84) * 8;
        arg0->f2E += arg0->f72;
        arg0->f2A = func_0072BA78(arg0->f2E);
        arg0->f88 += 8;
        arg0->f20 += arg0->f88;
        arg0->f24 = 0;
        if (arg0->f86++ > 30) {
            arg0->f14 = 0;
            arg0->f6E = -0x20000;
            arg0->f38 = (int)func_0072BB0A;
        }
    }
}

/* @draft 0x0072C349 ff7 func_0072C349 */
void func_0072C349(S_0072C349_8 *arg0)
{
    int local_4i;

    if (arg0->f2E - (int)D_00917950->f174 > (int)D_00700000) {
    } else {
        local_4i = (int)D_00917950->f180 >> 1;
        if (local_4i < 0x8000) {
            local_4i = 0x8000;
        }
        arg0->f72 = local_4i;
        arg0->f6A = arg0->f84 ? -local_4i : local_4i;
        arg0->f8A = 0;
        arg0->f14 = 64;
        arg0->f38 = (int)func_0072C3E9;
    }
}

/* @draft 0x0072C3E9 ff7 func_0072C3E9 */
void func_0072C3E9(S_0072C51C_8 *arg0)
{
    int local_4i;

    if (arg0->f01) {
        func_0072C51C(arg0);
    } else {
        local_4i = (int)D_00917950->f174 - arg0->f2E >> 12;
        if (local_4i > 512) {
            arg0->f00 = 0;
        } else {
            arg0->f26 += arg0->f6A;
            arg0->f2E += arg0->f72;
            arg0->f2A = func_0072BA78(arg0->f2E);
            local_4i = arg0->f26 >> 12 & 0xfffff;
            if (arg0->f84) {
                if (local_4i < 0xf0364) {
                    arg0->f20 += 128;
                    arg0->f24 = 0;
                    arg0->f6E = -0x10000;
                    if (local_4i < 0xefde6) {
                        arg0->f38 = (int)func_0072BF8D;
                    }
                }
            } else if (local_4i > 0xf0364) {
                arg0->f20 -= 128;
                arg0->f24 = 0;
                arg0->f6E = -0x10000;
                if (local_4i > 0xf08e5) {
                    arg0->f38 = (int)func_0072BF8D;
                }
            }
        }
    }
}

/* @draft 0x0072C51C ff7 func_0072C51C */
void func_0072C51C(S_0072C51C_8 *arg0)
{
    S_0072BD02_m4 *local_4i;

    D_00954442 = arg0->f26;
    D_00954446 = arg0->f2A;
    D_0095444A = arg0->f2E;
    D_0095443A = arg0->f1E;
    D_0095443C = arg0->f20;
    local_4i = func_0072BD02(D_00917950->fEC, (int)D_00954420, 1);
    local_4i->f6A = arg0->f6A * 4 / 5;
    local_4i->f6E = -0x22000;
    local_4i->f72 = arg0->f72 * 4 / 5;
    arg0->f01 = 0;
    arg0->f6A = arg0->f7C * 3 / 4;
    arg0->f6E = -0x20000;
    arg0->f72 = arg0->f80 * 3 / 4;
    arg0->f04 = 201;
    arg0->f06 = 208;
    arg0->f14 = 0;
    arg0->f38 = (int)func_0072C634;
    func_0071FD41(3, 309, 0);
}

/* @draft 0x0072C634 ff7 func_0072C634 */
void func_0072C634(S_0072C634_8 *arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = (int)D_00917950->f174 - arg0->f2E >> 12;
    if (local_8 > 512) {
        arg0->f00 = 0;
    } else {
        arg0->f26 += arg0->f6A;
        arg0->f2E += arg0->f72;
        local_4i = func_0072BA78(arg0->f2E);
        arg0->f6E += 0x1000;
        local_Cb = arg0->f2A + arg0->f6E;
        if (arg0->f6E > 0 && local_Cb > local_4i - 0x40000) {
            arg0->f00 = 1;
            arg0->f02 = func_0072BE20(arg0->f2E);
            arg0->f04 = 213;
            arg0->f06 = 0;
            arg0->f14 = 64;
            arg0->f2A = local_4i;
            arg0->f1E = 0xff56;
            arg0->f20 = 0;
            arg0->f24 = 0;
            arg0->f38 = (int)func_0072BF06;
            arg0->f18 = 64;
            arg0->f16 = 64;
            arg0->f1D = 10;
            arg0->f1C = 10;
            local_8 = arg0->f2E - (int)D_00917950->f174 >> 12;
            if (local_8 > 0 && local_8 < 0x1000) {
                func_0071FD41(4, 427, 127 - (local_8 >> 5));
            }
        } else {
            arg0->f2A = local_Cb;
            if (arg0->f86++ < 64) {
                arg0->f1E += -32;
                arg0->f24 = 0;
            }
        }
    }
}

/* @draft 0x0072C800 ff7 func_0072C800 */
void func_0072C800(S_0072C800_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    }
    arg0->f26 += arg0->f6A;
    arg0->f6E += 0x1000;
    arg0->f2A += arg0->f6E;
    arg0->f2E += arg0->f72;
    arg0->f1E += 0xfe00;
    arg0->f24 = 0;
}

/* @draft 0x0072C8BE ff7 func_0072C8BE */
void func_0072C8BE(S_0072C8BE_8 *arg0)
{
    if (arg0->f2E - (int)D_00917950->f174 > 0x200000) {
    } else {
        arg0->f8A = 0;
        arg0->f72 = (int)D_00917950->f180;
        arg0->f14 = 64;
        arg0->f38 = (int)func_0072C91B;
    }
}

/* @draft 0x0072C91B ff7 func_0072C91B */
void func_0072C91B(S_0072C51C_8 *arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (arg0->f01) {
        func_0072C51C(arg0);
    } else {
        local_Cb = (int)D_00917950->f174;
        local_8 = arg0->f72 + (arg0->f2E > local_Cb ? -0x400 : 0x800);
        if (local_8 < 0x4000) {
            local_8 = 0x4000;
        }
        arg0->f72 = local_8;
        local_8 = arg0->f2E + arg0->f72;
        local_4i = local_Cb - local_8;
        if (D_00917950->f15C > 512) {
            if (local_4i > 0x80000) {
                local_8 = local_Cb - 0x80000;
                if (arg0->f72 < (int)D_00917950->f180) {
                    arg0->f72 = (int)D_00917950->f180;
                }
            } else if (local_4i < -0x1000000) {
                local_8 = local_Cb + 0x1000000;
            }
        }
        arg0->f2E = local_8;
        arg0->f2A = func_0072BA78(arg0->f2E);
        arg0->f84 += 32;
        arg0->f26 += func_00661FBD(arg0->f84) * 32;
        if (local_8 > arg0->f3C) {
            arg0->f86 = 0;
            arg0->f38 = (int)func_0072CA94;
        }
    }
}

/* @draft 0x0072CA94 ff7 func_0072CA94 */
void func_0072CA94(S_0072CA94_8 *arg0)
{
    if (arg0->f01) {
        func_0072BAA4(arg0);
    } else {
        arg0->f84 += 16;
        arg0->f26 += func_00661FBD(arg0->f84) * 8;
        arg0->f2E += arg0->f72;
        arg0->f2A = func_0072BA78(arg0->f2E);
        arg0->f88 += 8;
        arg0->f20 += arg0->f88;
        arg0->f24 = 0;
        if (arg0->f86++ > 30) {
            arg0->f14 = 0;
            arg0->f6E = -0x20000;
            arg0->f38 = (int)func_0072C634;
        }
    }
}

/* WHAT IT DOES: Starts a set of three actors.
 * HOW: On the first call it plays sound 3, makes two copies of the actor with f6A and f72 changed over and
 *      calls the function of the actor kind in f3C. After that it only names the next function.
 * Entry: arg0 = the actor
 * Exit: f38 = the function to call from now on; it stops early when there is no room for a copy */
/* @implements 0x0072CB94 ff7 func_0072CB94 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0072CB94(S_0072CB94_8 *arg0)
{
    S_0072BD02_m4 *local_4i;

    if (!arg0->f01) {
        return;
    }
    if (arg0->f01 & 2) {
        arg0->f14 = 0;
        func_0071FD41(3, 240, 0);
        arg0->f14 = 0;
        arg0->f6A = -0x1260;
        arg0->f6E = -0x24000;
        arg0->f72 = -0x1a40;
        arg0->f04++;
        arg0->f38 = (int)func_0072CD45;
        local_4i = func_0072BDB1();
        if (!local_4i) {
            return;
        }
        *(Block144 *)local_4i = *(Block144 *)arg0;
        local_4i->f6A = -arg0->f72;
        arg0->f6E = -0x24800;
        local_4i->f72 = arg0->f6A;
        local_4i->f04 = arg0->f04 + 1;
        local_4i = func_0072BDB1();
        if (!local_4i) {
            return;
        }
        *(Block144 *)local_4i = *(Block144 *)arg0;
        local_4i->f6A = arg0->f72;
        arg0->f6E = -0x23800;
        local_4i->f72 = -arg0->f6A;
        local_4i->f04 = arg0->f04 + 2;
        switch ((u32)arg0->f3C) {
        case 1:
            func_0072CDEA(arg0);
            break;
        case 2:
            func_0072D3A4(arg0);
            break;
        case 3:
            func_0072D416(arg0, 0);
            break;
        case 4:
            func_0072D416(arg0, 1);
        }
    } else {
        arg0->f38 = (int)func_0072B642;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0072CD45 ff7 func_0072CD45 */
void func_0072CD45(S_0072CD45_8 *arg0)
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

/* @draft 0x0072CDEA ff7 func_0072CDEA */
void func_0072CDEA(S_0072CB94_8 *arg0)
{
    S_0072BD02_m4 *local_8a;
    S_0072BD02_m4 *local_4i;

    D_009544F8 = 216;
    D_009544FA = 217;
    D_0095451A = arg0->f26;
    D_0095451E = arg0->f2A;
    D_00954522 = arg0->f2E;
    D_00954526 = D_0095451E + (int)D_00600000;
    D_0095452C = (int)func_0072CFA1;
    local_4i = func_0072BD02(arg0->f02, (int)&D_009544F8, 1);
    D_009544F8 = 0;
    D_009544FA = 0;
    D_0095452C = (int)func_0072CF55;
    local_4i->f3C = func_0072BD02(arg0->f02, (int)&D_009544F8, 1);
    D_009544F8 = 220;
    D_009544FA = 0;
    D_0095451A = arg0->f26;
    D_0095451E = arg0->f2A - 0x22000;
    D_00954522 = arg0->f2E - 0x80000;
    D_0095452C = 0;
    local_8a = func_0072BD02(arg0->f02, (int)&D_009544F8, 1);
    local_4i->f40 = local_8a;
    local_8a->f6E = -0x18000;
    D_009544F8 = 221;
    D_009544FA = 0;
    D_0095452C = 0;
    local_8a = func_0072BD02(arg0->f02, (int)&D_009544F8, 1);
    local_4i->f44 = local_8a;
    local_8a->f6E = -0x1e000;
}

/* @draft 0x0072CF55 ff7 func_0072CF55 */
void func_0072CF55(S_0072CF55_8 *arg0)
{
    int local_4i;

    if ((local_4i = arg0->f84++) > 60) {
        arg0->f04 = local_4i & 4 ? 222 : 0;
    }
}

/* @draft 0x0072CFA1 ff7 func_0072CFA1 */
void func_0072CFA1(S_0072CFA1_8 *arg0)
{
    S_0072CFA1_m4 *local_4i;

    if (arg0->f84++ > 120) {
        arg0->f84 = 0;
        arg0->f04 = 218;
        arg0->f06 = 219;
        arg0->f38 = (int)func_0072D0B8;
        arg0->f14 = 64;
        arg0->f16 = 128;
        local_4i = arg0->f40;
        local_4i->f38 = (int)func_0072D226;
        local_4i->f14 = 192;
        local_4i->f16 = 64;
        local_4i->f1D = 12;
        local_4i->f1C = 12;
        local_4i->f1B = 12;
        local_4i->f1A = 12;
        local_4i->f6A = (int)D_00917950->f16C - local_4i->f26 >> 4;
        local_4i->f72 = (int)D_00917950->f174 - local_4i->f2E >> 4;
        local_4i = arg0->f44;
        local_4i->f38 = (int)func_0072D31F;
        local_4i->f6A = (16 - (rand() & 0x1f)) * 0x800;
    }
}

/* @draft 0x0072D0B8 ff7 func_0072D0B8 */
void func_0072D0B8(S_0072D0B8_8 *arg0)
{
    u8 *local_4i;

    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f01 = 0;
            arg0->f14 = 0;
            arg0->f6A = arg0->f7C;
            arg0->f6E = -0x20000;
            arg0->f72 = arg0->f80;
            arg0->f04 = 202;
            arg0->f06 = 208;
            local_4i = arg0->f3C;
            *local_4i = 0;
            arg0->f38 = (int)func_0072C634;
            func_0071FD41(3, 309, 0);
        } else {
            arg0->f84 = 0;
            arg0->f38 = (int)func_0072D1A3;
        }
    } else if (arg0->f84++ == 60) {
        arg0->f04 = 216;
        arg0->f06 = 217;
    }
}

/* @draft 0x0072D1A3 ff7 func_0072D1A3 */
void func_0072D1A3(S_0072D1A3_8 *arg0)
{
    S_0072D1A3_m4 *local_4i;

    if (arg0->f84++ > 60) {
        local_4i = arg0->f3C;
        if (arg0->f8A++ > 30) {
            arg0->f00 = 0;
            local_4i->f00 = 0;
        } else {
            local_4i->f8A = arg0->f8A;
        }
    }
}

/* @draft 0x0072D226 ff7 func_0072D226 */
void func_0072D226(S_0072D226_8 *arg0)
{
    int local_8a;
    int local_4i;

    arg0->f26 += arg0->f6A;
    arg0->f2E += arg0->f72;
    arg0->f6E += 0x1000;
    local_8a = arg0->f2A + arg0->f6E;
    local_4i = func_0072BA78(arg0->f2E);
    if (local_8a > local_4i) {
        local_8a = local_4i;
        arg0->f14 = 0;
        arg0->f38 = (int)func_0072B642;
    }
    arg0->f2A = local_8a;
    if (arg0->f86++ < 21) {
        arg0->f1E += 96;
        arg0->f24 = 0;
    }
    if (arg0->f01) {
        arg0->f14 = 0;
        arg0->f01 = 0;
        func_0071FD41(3, 240, 0);
    }
}

/* @draft 0x0072D31F ff7 func_0072D31F */
void func_0072D31F(S_0072D31F_8 *arg0)
{
    int local_8a;
    int local_4i;

    arg0->f26 += arg0->f6A;
    arg0->f2E -= 0x4000;
    arg0->f6E += 0x1000;
    local_8a = arg0->f2A + arg0->f6E;
    local_4i = func_0072BA78(arg0->f2E) + 32;
    if (local_8a > local_4i) {
        local_8a = local_4i;
        arg0->f38 = (int)func_0072B642;
    }
    arg0->f2A = local_8a;
}

/* @draft 0x0072D3A4 ff7 func_0072D3A4 */
void func_0072D3A4(S_0072CB94_8 *arg0)
{
    S_0072BD02_m4 *local_4i;

    *(Block16 *)D_00954562 = *(Block16 *)((char *)arg0 + 38);
    local_4i = func_0072BD02(D_00917950->fEC, (int)D_00954540, 1);
    *(Block16 *)((char *)local_4i + 106) = *(Block16 *)((char *)arg0 + 106);
}

/* @draft 0x0072D416 ff7 func_0072D416 */
void func_0072D416(S_0072CB94_8 *arg0, int arg1)
{
    S_0072BD02_m4 *local_4i;

    D_009545C0 = arg1 ? 32 : -32;
    *(Block16 *)D_009545AA = *(Block16 *)((char *)arg0 + 38);
    local_4i = func_0072BD02(D_00917950->fEC, (int)D_00954588, 1);
    *(Block16 *)((char *)local_4i + 106) = *(Block16 *)((char *)arg0 + 106);
}

/* @draft 0x0072D499 ff7 func_0072D499 */
void func_0072D499(S_0072D499_8 *arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = (int)D_00917950->f174 - arg0->f2E >> 12;
    if (local_8 > 512) {
        arg0->f00 = 0;
    } else {
        arg0->f26 += arg0->f6A;
        arg0->f2E += arg0->f72;
        local_4i = func_0072BA78(arg0->f2E);
        arg0->f6E += 0x1000;
        local_Cb = arg0->f2A + arg0->f6E;
        if (arg0->f6E > 0 && local_Cb > local_4i - 0x40000) {
            arg0->f00 = 1;
            arg0->f04 = 219;
            arg0->f06 = 218;
            arg0->f14 = 64;
            arg0->f2A = local_4i;
            arg0->f1E = 0;
            arg0->f20 = 0;
            arg0->f24 = 0;
            arg0->f18 = 64;
            arg0->f16 = 64;
            arg0->f1D = 10;
            arg0->f1C = 10;
            arg0->f86 = 0;
            arg0->f84 = 0;
            arg0->f38 = (int)func_0072D62B;
            func_0071FD41(3, 56, 0);
        } else {
            arg0->f2A = local_Cb;
            if (arg0->f86++ < 64) {
                arg0->f1E += -64;
                arg0->f24 = 0;
            }
        }
    }
}

/* @draft 0x0072D62B ff7 func_0072D62B */
void func_0072D62B(S_0072D62B_8 *arg0)
{
    int local_8a;
    S_0072D62B_m4 *local_4i;

    local_4i = (S_0072D62B_m4 *)func_00660AC0(0);
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f01 = 0;
            arg0->f14 = 0;
            arg0->f6A = arg0->f7C;
            arg0->f6E = -0x20000;
            arg0->f72 = arg0->f80;
            arg0->f04 = 202;
            arg0->f06 = 208;
            arg0->f38 = (int)func_0072C634;
            func_0071FD41(3, 309, 0);
        } else {
            arg0->f84 = 0;
            arg0->f38 = (int)func_0072B642;
        }
    } else if (arg0->f86) {
        if (arg0->f1E != 0x400) {
            arg0->f1E += 128;
            arg0->f24 = 0;
        }
    } else if (arg0->f84++ < 15) {
    } else {
        arg0->f20 += arg0->f3C;
        local_8a = arg0->f20;
        arg0->f20 = local_8a;
        arg0->f24 = 0;
        func_0072D86F((S_0065EE1B_8 *)((int)local_4i + 68), local_8a);
        local_4i->f62 = 0;
        local_4i->f66 = 0xf400;
        func_0065EA66((S_0065EA66_8 *)((int)local_4i + 68), (S_0065EA66_C *)((int)local_4i + 98), (int)local_4i + 86);
        arg0->f26 += local_4i->f56 * 16;
        arg0->f2E += local_4i->f5E * 16;
        arg0->f2A = func_0072BA78(arg0->f2E);
        local_8a = arg0->f26;
        local_8a = local_8a >> 12 & 0xfffff;
        if (local_8a > 0xf0900 || local_8a < 0xefda0) {
            arg0->f86 = 1;
            arg0->f04 = 227;
            arg0->f06 = 228;
        }
        arg0->f04 = 201;
        arg0->f06 = func_0072D885(arg0->f84 >> 1);
    }
}

/* @draft 0x0072D86F ff7 func_0072D86F */
void func_0072D86F(S_0065EE1B_8 *arg0, s16 arg1)
{
    func_0065F03D(arg1, arg0);
}

/* @draft 0x0072D885 ff7 func_0072D885 */
s16 func_0072D885(int arg0)
{
    return D_00954660[arg0 % 6];
}

/* @draft 0x0072D89D ff7 func_0072D89D */
void func_0072D89D(S_0072D89D_8 *arg0)
{
    int local_Cb;
    S_0072D89D_m8 *local_8;
    S_0072D89D_m4 *local_4i;

    local_4i = (S_0072D89D_m4 *)func_00660AC0(0);
    local_8 = arg0->f3C;
    if (arg0->f84) {
        if (arg0->f86++ > 60 && (arg0->f8A++, local_8->f8A++, arg0->f8A > 30)) {
            arg0->f00 = 0;
            local_8->f00 = 0;
            return;
        }
    } else if (arg0->f01) {
        D_00DCD784 = arg0->f02;
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            local_4i->f62 = arg0->f7C >> 12;
            local_4i->f66 = arg0->f80 >> 12;
            func_0072D86F((S_0065EE1B_8 *)((int)local_4i + 68), 256);
            func_0065EA66((S_0065EA66_8 *)((int)local_4i + 68), (S_0065EA66_C *)((int)local_4i + 98), (int)local_4i + 86);
            arg0->f6A = local_4i->f56 << 12;
            arg0->f6E = -0x28000;
            arg0->f72 = local_4i->f5E << 12;
            arg0->f38 = (int)func_0072DBE7;
            func_0072D86F((S_0065EE1B_8 *)((int)local_4i + 68), 0xf00);
            func_0065EA66((S_0065EA66_8 *)((int)local_4i + 68), (S_0065EA66_C *)((int)local_4i + 98), (int)local_4i + 86);
            local_8->f6A = local_4i->f56 << 12;
            local_8->f6E = -0x28000;
            local_8->f72 = local_4i->f5E << 12;
            local_8->f38 = (int)func_0072DBE7;
            local_8->f04 = 202;
            local_8->f06 = 208;
            func_0071FD41(3, 309, 0);
        } else {
            arg0->f84 = 1;
        }
    }
    local_4i->f62 = 0;
    local_4i->f64 = 0;
    local_Cb = arg0->f40;
    local_4i->f66 = func_00661FBD(arg0->f86++ << local_Cb);
    arg0->f22 = func_00661FF8(arg0->f86 << local_Cb);
    arg0->f24 = 0;
    func_0072D86F((S_0065EE1B_8 *)((int)local_4i + 68), arg0->f20 + 0x400);
    func_0065EB5B((S_0065EB5B_8 *)((int)local_4i + 68), (S_0065EB5B_C *)((int)local_4i + 98), (int)local_4i + 98);
    local_Cb = arg0->f44;
    arg0->f26 += local_4i->f62 << local_Cb;
    local_8->f26 = arg0->f26;
    arg0->f2E += local_4i->f66 << local_Cb;
    local_8->f2E = arg0->f2E;
    local_8->f06 = func_0072D885(local_8->f86++ >> 2);
}

/* @draft 0x0072DBE7 ff7 func_0072DBE7 */
void func_0072DBE7(S_0072DBE7_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    } else {
        arg0->f02 = D_00917950->fEC;
        arg0->f26 += arg0->f6A;
        arg0->f6E += 0x1000;
        arg0->f2A += arg0->f6E;
        arg0->f2E += arg0->f72;
        arg0->f1E += 128;
        arg0->f24 = 0;
    }
}

/* @draft 0x0072DCBB ff7 func_0072DCBB */
void func_0072DCBB(S_0072DDB8_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            func_0072DDB8(arg0);
            return;
        }
        arg0->f38 = (int)func_0072B642;
    }
    if (arg0->f84++ > 15) {
        arg0->f6E = -0x10000;
        arg0->f38 = (int)func_0072DD2E;
    }
}

/* @draft 0x0072DD2E ff7 func_0072DD2E */
void func_0072DD2E(S_0072DDB8_8 *arg0)
{
    if (arg0->f01 & 2) {
        func_0072DDB8(arg0);
    } else {
        arg0->f6E += 0x1000;
        arg0->f2A += arg0->f6E;
        if (arg0->f2A > arg0->f32) {
            arg0->f84 = 0;
            arg0->f2A = arg0->f32;
            arg0->f06 = 229;
            arg0->f38 = (int)func_0072DCBB;
        } else {
            arg0->f06 = 208;
        }
    }
}

/* @draft 0x0072DDB8 ff7 func_0072DDB8 */
void func_0072DDB8(S_0072DDB8_8 *arg0)
{
    arg0->f00 = 2;
    arg0->f84 = 0;
    arg0->f14 = 0;
    arg0->f6A = arg0->f7C;
    arg0->f6E = -0x20000;
    arg0->f72 = arg0->f80;
    arg0->f38 = (int)func_0072DE18;
    func_0071FD41(3, 309, 0);
}

/* @draft 0x0072DE18 ff7 func_0072DE18 */
void func_0072DE18(S_0072DE18_8 *arg0)
{
    if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    } else {
        arg0->f26 += arg0->f6A;
        arg0->f6E += 0x1000;
        arg0->f2A += arg0->f6E;
        arg0->f2E += arg0->f72;
        arg0->f1E += 128;
        arg0->f24 = 0;
    }
}

/* @draft 0x0072DED8 ff7 func_0072DED8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0072DED8(S_0072DED8_8 *arg0)
{
    int local_4i;

    if (arg0->f01) {
        arg0->f00 = 0;
        func_0071FD41(3, 249, 0);
        switch (arg0->f3C) {
        case 3:
            func_0072E108(0, 0);
            D_00917950->f80 = 1;
            break;
        case 4:
            func_0072E168(0, 0);
            D_00917950->f82 = 1;
            break;
        default:
            D_00917950->f7C += D_00954700[arg0->f3C];
        }
    } else {
        local_4i = arg0->f84;
        arg0->f84++;
        arg0->f04 = (local_4i >> 3 & 3) + 184;
        arg0->f10 = arg0->f10 & 0xf | (local_4i >> 3 & 3) * 16;
        arg0->f2A += func_00661FF8(local_4i * 32) * 2;
        if (D_00DCD784 && abs(D_00DCD784 - arg0->f02) <= 1) {
            arg0->f38 = (int)func_0072E02D;
            D_00DCD784 = 0;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0072E02D ff7 func_0072E02D */
void func_0072E02D(S_0072E02D_8 *arg0)
{
    int local_4i;

    if (arg0->f88++ > 60 && arg0->f8A++ > 30) {
        arg0->f00 = 0;
    } else {
        local_4i = arg0->f84;
        arg0->f84++;
        arg0->f04 = (local_4i >> 3 & 3) + 184;
        arg0->f10 = arg0->f10 & 0xf | (local_4i >> 3 & 3) * 16;
        arg0->f2A += arg0->f6E;
        arg0->f6E -= 0x800;
    }
}

/* @draft 0x0072E108 ff7 func_0072E108 */
void func_0072E108(s16 arg0, int arg1)
{
    D_00954254 = (int)func_0072E12B;
    func_0072BD02(arg0, (int)D_00954220, 2);
}

/* @draft 0x0072E12B ff7 func_0072E12B */
void func_0072E12B(S_0072E12B_8 *arg0)
{
    ((Object *)D_00DC92BC)->func_00724F42();
    if (arg0->f84++ > 60) {
        arg0->f00 = 0;
    }
}

/* @draft 0x0072E168 ff7 func_0072E168 */
void func_0072E168(s16 arg0, int arg1)
{
    D_00954254 = (int)func_0072E18B;
    func_0072BD02(arg0, (int)D_00954220, 2);
}

/* @draft 0x0072E18B ff7 func_0072E18B */
void func_0072E18B(S_0072E18B_8 *arg0)
{
    ((Object *)D_00DC92BC)->func_00724AA0();
    if (arg0->f84++ > 60) {
        arg0->f00 = 0;
    }
}

/* @draft 0x0072E1C8 ff7 func_0072E1C8 */
void func_0072E1C8(S_0072E1C8_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            arg0->f38 = (int)func_0072E218;
            func_0071FD41(1, 268, 127);
        } else {
            arg0->f38 = (int)func_0072B642;
        }
    }
}

/* @draft 0x0072E218 ff7 func_0072E218 */
void func_0072E218(S_0072E218_8 *arg0)
{
    arg0->f1E -= func_00661FF8(arg0->f86++ >> 1) >> 2;
    arg0->f24 = 0;
    if (arg0->f1E < -0x480) {
        arg0->f38 = (int)func_0072B642;
    }
}

/* @draft 0x0072E288 ff7 func_0072E288 */
void func_0072E288(S_0072E288_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            arg0->f38 = (int)func_0072E2D8;
            func_0071FD41(1, 268, 127);
        } else {
            arg0->f38 = (int)func_0072B642;
        }
    }
}

/* @draft 0x0072E2D8 ff7 func_0072E2D8 */
void func_0072E2D8(S_0072E2D8_8 *arg0)
{
    arg0->f1E += func_00661FF8(arg0->f86++ >> 1) >> 2;
    arg0->f24 = 0;
    if (arg0->f1E > 0x480) {
        arg0->f38 = (int)func_0072B642;
    }
}

/* @draft 0x0072E348 ff7 func_0072E348 */
void func_0072E348(S_0072E348_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(2, 268, 0);
        }
        arg0->f38 = (int)func_0072B642;
    }
}

/* @draft 0x0072E38C ff7 func_0072E38C */
void func_0072E38C(S_0072E38C_8 *arg0)
{
    if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f14 = 0;
            func_0071FD41(2, 268, 0);
            arg0->f38 = D_00917950->fF0 & 0x800 ? (int)func_0072E404 : (int)func_0072E466;
        } else {
            arg0->f38 = (int)func_0072B642;
        }
    }
}

/* @draft 0x0072E404 ff7 func_0072E404 */
void func_0072E404(S_0072E404_8 *arg0)
{
    arg0->f84 += 8;
    arg0->f1E -= arg0->f84;
    arg0->f24 = 0;
    if (arg0->f1E < -0x500) {
        arg0->f84 = 0;
        arg0->f38 = (int)func_0072B642;
    }
}

/* @draft 0x0072E466 ff7 func_0072E466 */
void func_0072E466(S_0072E466_8 *arg0)
{
    arg0->f84 += 8;
    arg0->f1E += arg0->f84;
    arg0->f24 = 0;
    if (arg0->f1E > 0x500) {
        arg0->f84 = 0;
        arg0->f38 = (int)func_0072B642;
    }
}

/* @draft 0x0072E4C8 ff7 func_0072E4C8 */
void func_0072E4C8(S_0072E5B7_8 *arg0)
{
    int local_4i;

    if (func_0072E5B7(arg0)) {
    } else {
        local_4i = arg0->f86 * 32 + arg0->f88;
        arg0->f26 = arg0->f3C + func_00661FF8(local_4i) * 448;
        arg0->f2E = arg0->f40 + func_00661FBD(local_4i) * 448;
        arg0->f2A = 0;
        arg0->f20 += 32;
        arg0->f24 = 0;
        local_4i = arg0->f86 * 64 + arg0->f88;
        arg0->f2A = arg0->f44 + func_00661FF8(local_4i) * 64;
        arg0->f86++;
    }
}

/* @draft 0x0072E5B7 ff7 func_0072E5B7 */
int func_0072E5B7(S_0072E5B7_8 *arg0)
{
    if (arg0->f84) {
        if (arg0->f84++ > 60 && arg0->f8A++ > 30) {
            arg0->f00 = 0;
            return 1;
        }
    } else if (arg0->f01) {
        if (arg0->f01 & 2) {
            arg0->f84 = 0;
            arg0->f14 = 0;
            arg0->f6A = arg0->f7C;
            arg0->f72 = arg0->f80;
            arg0->f38 = (int)func_0072E6A4;
            func_0071FD41(2, 268, 0);
            return 1;
        }
        arg0->f84 = 1;
    }
    return 0;
}

/* @draft 0x0072E6A4 ff7 func_0072E6A4 */
void func_0072E6A4(S_0072E6A4_8 *arg0)
{
    func_0072B642(arg0);
    arg0->f26 += arg0->f6A;
    arg0->f2E += arg0->f72;
    arg0->f6E -= 0xc00;
    arg0->f2A += arg0->f6E;
    arg0->f20 += arg0->f48;
    arg0->f24 = 0;
    arg0->f48 += arg0->f48 < 0 ? -4 : 4;
}

/* @draft 0x0072E73C ff7 func_0072E73C */
void func_0072E73C(S_0072E5B7_8 *arg0)
{
    int local_4i;

    if (func_0072E5B7(arg0)) {
    } else {
        local_4i = arg0->f86 * 32 + arg0->f88;
        arg0->f86++;
        arg0->f2A = arg0->f44 + func_00661FF8(local_4i) * 32;
        arg0->f20 += arg0->f48;
        arg0->f24 = 0;
    }
}

/* @draft 0x0072E7C5 ff7 func_0072E7C5 */
void func_0072E7C5(s16 arg0, int arg1)
{
    if (arg1 && D_00917950->f22 >= 70) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954998);
    }
}

/* @draft 0x0072E7F1 ff7 func_0072E7F1 */
void func_0072E7F1(s16 arg0, S_0072E86B_10 *arg1)
{
    if (arg1->f08 != 4 && D_00917950->f80) {
    } else {
        D_009546F0 = arg1->f08;
        D_009546C4 = arg1->f08;
        func_0072E86B(arg0, (S_0072E86B_C *)D_009546B8, arg1);
        D_009546DE -= 0x80000;
        func_0072BD02(arg0, (int)D_009546B8, 1);
    }
}

/* @draft 0x0072E86B ff7 func_0072E86B */
void func_0072E86B(s16 arg0, S_0072E86B_C *arg1, S_0072E86B_10 *arg2)
{
    S_0072E86B_m4 *local_4i;

    local_4i = (S_0072E86B_m4 *)(D_00917950->f248 + arg0 * 12);
    arg1->f1C = arg2->f00;
    arg1->f22 = arg2->f02 + local_4i->f00 << 12;
    arg1->f26 = arg2->f04 + local_4i->f04 << 12;
    arg1->f2A = arg2->f06 + local_4i->f08 << 12;
}

/* @draft 0x0072E8D9 ff7 func_0072E8D9 */
void func_0072E8D9(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E968(arg0, D_009549A8);
        if (D_00917950->f80 && (D_00917950->f24 && D_00917950->f24 < 0x1050000)) {
            func_0072E7F1(arg0, (S_0072E86B_10 *)D_009549B8);
        }
    }
    if (!D_00917950->f68 && D_00917950->fEC == *(int *)&arg0) {
        D_00917950->f7E = 1;
        D_00917950->f68 = 1;
    }
}

/* @draft 0x0072E968 ff7 func_0072E968 */
void func_0072E968(s16 arg0, char *arg1)
{
    D_009547A0 = *(s16 *)((char *)arg1 + 8);
    D_009547A2 = *(s16 *)((char *)arg1 + 10);
    func_0072E86B(arg0, (S_0072E86B_C *)&D_009547A0, (S_0072E86B_10 *)arg1);
    func_0072BD02(arg0, (int)&D_009547A0, 1);
}

/* @draft 0x0072E9B2 ff7 func_0072E9B2 */
void func_0072E9B2(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009549C8);
    }
}

/* @draft 0x0072E9CF ff7 func_0072E9CF */
void func_0072E9CF(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009549D8);
    }
}

/* @draft 0x0072E9EC ff7 func_0072E9EC */
void func_0072E9EC(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009549E8);
    }
}

/* @draft 0x0072EA09 ff7 func_0072EA09 */
void func_0072EA09(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009549F8);
    }
}

/* @draft 0x0072EA26 ff7 func_0072EA26 */
void func_0072EA26(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A08);
    }
}

/* @draft 0x0072EA43 ff7 func_0072EA43 */
void func_0072EA43(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A18);
    }
}

/* @draft 0x0072EA60 ff7 func_0072EA60 */
void func_0072EA60(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A28);
    }
}

/* @draft 0x0072EA7D ff7 func_0072EA7D */
void func_0072EA7D(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A38);
    }
}

/* @draft 0x0072EA9A ff7 func_0072EA9A */
void func_0072EA9A(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A48);
    }
}

/* @draft 0x0072EAB7 ff7 func_0072EAB7 */
void func_0072EAB7(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A58);
    }
}

/* @draft 0x0072EAD4 ff7 func_0072EAD4 */
void func_0072EAD4(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A68);
    }
}

/* @draft 0x0072EAF1 ff7 func_0072EAF1 */
void func_0072EAF1(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A78);
    }
}

/* @draft 0x0072EB0E ff7 func_0072EB0E */
void func_0072EB0E(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A88);
    }
}

/* @draft 0x0072EB2B ff7 func_0072EB2B */
void func_0072EB2B(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954A98);
    }
}

/* @draft 0x0072EB48 ff7 func_0072EB48 */
void func_0072EB48(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954AA8);
    }
}

/* @draft 0x0072EB65 ff7 func_0072EB65 */
void func_0072EB65(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954AB8);
    }
}

/* @draft 0x0072EB82 ff7 func_0072EB82 */
void func_0072EB82(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EB9F(arg0, (S_0072E86B_10 *)D_00954AC8);
    }
}

/* @draft 0x0072EB9F ff7 func_0072EB9F */
void func_0072EB9F(s16 arg0, S_0072E86B_10 *arg1)
{
    if (D_00917950->f80) {
    } else {
        D_00954670 = arg1->f08 + 230;
        func_0072E86B(arg0, (S_0072E86B_C *)&D_00954670, arg1);
        D_0095469E = D_00954696;
        func_0072BD02(arg0, (int)&D_00954670, 1);
    }
}

/* @draft 0x0072EBFC ff7 func_0072EBFC */
void func_0072EBFC(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00954AD8);
    }
}

/* @draft 0x0072EC19 ff7 func_0072EC19 */
void func_0072EC19(s16 arg0, S_0072E86B_10 *arg1)
{
    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)&D_00954268, arg1);
        D_00954296 = D_0095428E;
        D_00954268 = arg1->f08 + 178;
        func_0072BD02(arg0, (int)&D_00954268, 1);
    }
}

/* @draft 0x0072EC78 ff7 func_0072EC78 */
void func_0072EC78(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954B00);
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00954AE8);
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00954AF2);
    }
}

/* @draft 0x0072ECB9 ff7 func_0072ECB9 */
void func_0072ECB9(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954B10);
    }
}

/* @draft 0x0072ECD6 ff7 func_0072ECD6 */
void func_0072ECD6(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954B20);
    }
}

/* @draft 0x0072ECF3 ff7 func_0072ECF3 */
void func_0072ECF3(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954B30);
    }
}

/* @draft 0x0072ED10 ff7 func_0072ED10 */
void func_0072ED10(int arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954B40);
    }
    if (arg0 == D_00917950->fEC) {
        func_0072ED44();
    }
}

/* WHAT IT DOES: Takes the rider into state 12 or 10 when he flies over the middle faces of a piece at the
 *      right height.
 * HOW: Only on faces 24 to 47 and 256 or more above the ground: below 448 he takes state 12, below 456
 *      state 10, both with sound 2. Nothing is done when he is in one of the two already.
 * Entry: nothing
 * Exit: nothing */
/* @implements 0x0072ED44 ff7 func_0072ED44 */
void func_0072ED44(void)
{
    int local_4i;

    if (D_00917950->fEE >= 24 && D_00917950->fEE <= 47) {
        switch ((u8)D_00917950->f154) {
        case 10:
        case 12:
            break;
        default:
            local_4i = (int)D_00917950->f160 - (int)D_00917950->f170 >> 12;
            if (local_4i < 256) {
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

/* @draft 0x0072EE26 ff7 func_0072EE26 */
void func_0072EE26(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EE55(arg0, (S_0072E86B_10 *)D_00954B50);
        func_0072EEC3(arg0, (S_0072E86B_10 *)D_00954B58);
    }
}

/* @draft 0x0072EE55 ff7 func_0072EE55 */
void func_0072EE55(s16 arg0, S_0072E86B_10 *arg1)
{
    S_0072BD02_m4 *local_4i;

    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)D_009542F8, arg1);
        local_4i = func_0072BD02(arg0, (int)D_009542F8, 2);
        local_4i->f8A = 0xffff;
        local_4i->f84 = !(arg1->f00 & 0x800);
    }
}

/* @draft 0x0072EEC3 ff7 func_0072EEC3 */
void func_0072EEC3(s16 arg0, S_0072E86B_10 *arg1)
{
    if (D_00917950->f80) {
    } else {
        D_00954710 = arg1->f08 + 174;
        func_0072E86B(arg0, (S_0072E86B_C *)&D_00954710, arg1);
        func_0072BD02(arg0, (int)&D_00954710, 1);
    }
}

/* @draft 0x0072EF16 ff7 func_0072EF16 */
void func_0072EF16(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EE55(arg0, (S_0072E86B_10 *)D_00954B68);
        func_0072EEC3(arg0, (S_0072E86B_10 *)D_00954B70);
    }
}

/* @draft 0x0072EF45 ff7 func_0072EF45 */
void func_0072EF45(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954B80);
    }
}

/* @draft 0x0072EF62 ff7 func_0072EF62 */
void func_0072EF62(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954B90);
        func_0072EF91(arg0, (S_0072E86B_10 *)D_00954BA0);
    }
}

/* @draft 0x0072EF91 ff7 func_0072EF91 */
void func_0072EF91(s16 arg0, S_0072E86B_10 *arg1)
{
    S_0072BD02_m4 *local_4i;

    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)D_00954390, arg1);
        local_4i = func_0072BD02(arg0, (int)D_00954390, 2);
        local_4i->f84 = arg1->f08;
        local_4i->f3C = (S_0072BD02_m4 *)((int)local_4i->f2E + (arg1->f0A << 12));
        local_4i->f8A = 0xffff;
    }
}

/* @draft 0x0072F00D ff7 func_0072F00D */
void func_0072F00D(s16 arg0, S_0072E86B_10 *arg1)
{
    D_009544E8 = arg1->f08;
    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)D_009544B0, arg1);
        func_0072BD02(arg0, (int)D_009544B0, 1);
    }
}

/* @draft 0x0072F05C ff7 func_0072F05C */
void func_0072F05C(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954BB0);
        func_0072EF91(arg0, (S_0072E86B_10 *)D_00954BC0);
    }
}

/* @draft 0x0072F08B ff7 func_0072F08B */
void func_0072F08B(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954BD0);
    }
}

/* @draft 0x0072F0A8 ff7 func_0072F0A8 */
void func_0072F0A8(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954BE0);
    }
}

/* @draft 0x0072F0C5 ff7 func_0072F0C5 */
void func_0072F0C5(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954BF0);
    }
}

/* @draft 0x0072F0E2 ff7 func_0072F0E2 */
void func_0072F0E2(s16 arg0, int arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < 5; local_4i++) {
            func_0072EEC3(arg0, (S_0072E86B_10 *)((int)D_00954C00 + local_4i * 5 * 2));
        }
    }
}

/* @draft 0x0072F125 ff7 func_0072F125 */
void func_0072F125(s16 arg0, int arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < 6; local_4i++) {
            func_0072EEC3(arg0, (S_0072E86B_10 *)((int)D_00954C38 + local_4i * 5 * 2));
        }
    }
}

/* @draft 0x0072F168 ff7 func_0072F168 */
void func_0072F168(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F197(arg0, (S_0072E86B_10 *)D_00954C78);
        func_0072EEC3(arg0, (S_0072E86B_10 *)D_00954C80);
    }
}

/* @draft 0x0072F197 ff7 func_0072F197 */
void func_0072F197(s16 arg0, S_0072E86B_10 *arg1)
{
    S_0072BD02_m4 *local_4i;

    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)D_009543D8, arg1);
        local_4i = func_0072BD02(arg0, (int)D_009543D8, 2);
        local_4i->f8A = 0xffff;
        local_4i->f84 = !(arg1->f00 & 0x800);
    }
}

/* @draft 0x0072F205 ff7 func_0072F205 */
void func_0072F205(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F197(arg0, (S_0072E86B_10 *)D_00954C90);
        func_0072EEC3(arg0, (S_0072E86B_10 *)D_00954C98);
    }
}

/* @draft 0x0072F234 ff7 func_0072F234 */
void func_0072F234(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954CA8);
    }
}

/* @draft 0x0072F251 ff7 func_0072F251 */
void func_0072F251(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954CB8);
    }
}

/* @draft 0x0072F26E ff7 func_0072F26E */
void func_0072F26E(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954CC8);
        func_0072F29D(arg0, (S_0072E86B_10 *)D_00954CD8);
    }
}

/* @draft 0x0072F29D ff7 func_0072F29D */
void func_0072F29D(s16 arg0, S_0072E86B_10 *arg1)
{
    S_0072BD02_m4 *local_4i;

    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)D_00954468, arg1);
        local_4i = func_0072BD02(arg0, (int)D_00954468, 2);
        local_4i->f84 = arg1->f08;
        local_4i->f3C = (S_0072BD02_m4 *)((int)local_4i->f2E + (arg1->f0A << 12));
        local_4i->f8A = 0xffff;
    }
}

/* @draft 0x0072F319 ff7 func_0072F319 */
void func_0072F319(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954CE8);
        func_0072F29D(arg0, (S_0072E86B_10 *)D_00954CF8);
    }
}

/* @draft 0x0072F348 ff7 func_0072F348 */
void func_0072F348(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954D08);
        func_0072F29D(arg0, (S_0072E86B_10 *)D_00954D18);
    }
}

/* @draft 0x0072F377 ff7 func_0072F377 */
void func_0072F377(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954D28);
    }
}

/* @draft 0x0072F394 ff7 func_0072F394 */
void func_0072F394(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954D38);
    }
}

/* @draft 0x0072F3B1 ff7 func_0072F3B1 */
void func_0072F3B1(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954D48);
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954D52);
    }
}

/* @draft 0x0072F3E0 ff7 func_0072F3E0 */
void func_0072F3E0(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954D60);
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954D6A);
    }
}

/* @draft 0x0072F40F ff7 func_0072F40F */
void func_0072F40F(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954D78);
        func_0072F00D(arg0, (S_0072E86B_10 *)D_00954D82);
    }
}

/* @draft 0x0072F43E ff7 func_0072F43E */
void func_0072F43E(int arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954D90);
    }
    if (arg0 == D_00917950->fEC) {
        func_0072ED44();
    }
}

/* @draft 0x0072F472 ff7 func_0072F472 */
void func_0072F472(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954DA0);
    }
}

/* @draft 0x0072F48F ff7 func_0072F48F */
void func_0072F48F(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E968(arg0, D_00954DB0);
    }
}

/* @draft 0x0072F4AC ff7 func_0072F4AC */
void func_0072F4AC(s16 arg0, int arg1)
{
    if (arg1 && D_00917950->f258->f42) {
        func_0072E968(arg0, D_00954DC0);
    }
}

/* @draft 0x0072F4DC ff7 func_0072F4DC */
void func_0072F4DC(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E968(arg0, D_00954DD0);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954DE0);
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954DF0);
        if (D_00917950->f80 && (D_00917950->f38 && D_00917950->f38 < 0x1200000)) {
            func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954DF8);
        }
    }
    if (!D_00917950->f68 && D_00917950->fEC == *(int *)&arg0) {
        D_00917950->f7E = 2;
        D_00917950->f68 = 1;
    }
}

/* @draft 0x0072F58E ff7 func_0072F58E */
void func_0072F58E(s16 arg0, S_0072E86B_10 *arg1)
{
    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)D_009547E8, arg1);
        func_0072BD02(arg0, (int)D_009547E8, 1);
    }
}

/* @draft 0x0072F5CF ff7 func_0072F5CF */
void func_0072F5CF(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954E08);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954E10);
    }
}

/* @draft 0x0072F5FE ff7 func_0072F5FE */
void func_0072F5FE(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954E20);
    }
}

/* @draft 0x0072F61B ff7 func_0072F61B */
void func_0072F61B(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954E28);
    }
}

/* @draft 0x0072F638 ff7 func_0072F638 */
void func_0072F638(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954E30);
    }
}

/* @draft 0x0072F655 ff7 func_0072F655 */
void func_0072F655(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954E38);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954E40);
    }
}

/* @draft 0x0072F684 ff7 func_0072F684 */
void func_0072F684(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954E50);
    }
}

/* @draft 0x0072F6A1 ff7 func_0072F6A1 */
void func_0072F6A1(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954E58);
    }
}

/* @draft 0x0072F6BE ff7 func_0072F6BE */
void func_0072F6BE(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954E60);
        func_0072F58E(arg0, (S_0072E86B_10 *)D_00954E68);
    }
}

/* @draft 0x0072F6ED ff7 func_0072F6ED */
void func_0072F6ED(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954E70);
    }
}

/* @draft 0x0072F70A ff7 func_0072F70A */
void func_0072F70A(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954E80);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072F733 ff7 func_0072F733 */
void func_0072F733(s16 arg0, S_0072E86B_10 *arg1)
{
    S_0072BD02_m4 *local_4i;

    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)D_00954878, arg1);
        local_4i = func_0072BD02(arg0, (int)D_00954878, 1);
    }
}

/* @draft 0x0072F77A ff7 func_0072F77A */
void func_0072F77A(int arg0)
{
    if (D_00917950->fEC != arg0) {
    } else if (*(u8 *)((char *)D_00917950 + 340) == 11) {
    } else if ((int)D_00917950->f160 - (int)D_00917950->f170 >> 12 > 576) {
        func_0072F7DF();
    }
}

/* @draft 0x0072F7DF ff7 func_0072F7DF */
void func_0072F7DF(void)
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

/* @draft 0x0072F846 ff7 func_0072F846 */
void func_0072F846(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954E88);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072F86F ff7 func_0072F86F */
void func_0072F86F(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954E90);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072F898 ff7 func_0072F898 */
void func_0072F898(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954E98);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072F8C1 ff7 func_0072F8C1 */
void func_0072F8C1(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954EA0);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072F8EA ff7 func_0072F8EA */
void func_0072F8EA(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954EB8);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954EA8);
    }
    func_0072F77A(*(int *)&arg0);
}

/* @draft 0x0072F925 ff7 func_0072F925 */
void func_0072F925(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954EC0);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072F94E ff7 func_0072F94E */
void func_0072F94E(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954EC8);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072F977 ff7 func_0072F977 */
void func_0072F977(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954ED0);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072F9A0 ff7 func_0072F9A0 */
void func_0072F9A0(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954ED8);
    }
}

/* @draft 0x0072F9BD ff7 func_0072F9BD */
void func_0072F9BD(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954EE8);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072F9E6 ff7 func_0072F9E6 */
void func_0072F9E6(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954EF0);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954EF8);
    }
    func_0072F77A(*(int *)&arg0);
}

/* @draft 0x0072FA21 ff7 func_0072FA21 */
void func_0072FA21(int arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954F00);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072FA4A ff7 func_0072FA4A */
void func_0072FA4A(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F10);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F18);
    }
    func_0072F77A(*(int *)&arg0);
}

/* @draft 0x0072FA85 ff7 func_0072FA85 */
void func_0072FA85(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F20);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072FAAE ff7 func_0072FAAE */
void func_0072FAAE(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F28);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F30);
    }
    func_0072F77A(*(int *)&arg0);
}

/* @draft 0x0072FAE9 ff7 func_0072FAE9 */
void func_0072FAE9(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F38);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F40);
    }
    func_0072F77A(*(int *)&arg0);
}

/* @draft 0x0072FB24 ff7 func_0072FB24 */
void func_0072FB24(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F48);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072FB4D ff7 func_0072FB4D */
void func_0072FB4D(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F50);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F58);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954F60);
    }
    func_0072F77A(*(int *)&arg0);
}

/* @draft 0x0072FB9A ff7 func_0072FB9A */
void func_0072FB9A(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F70);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072FBC3 ff7 func_0072FBC3 */
void func_0072FBC3(int arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F78);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072FBEC ff7 func_0072FBEC */
void func_0072FBEC(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954F80);
    }
}

/* @draft 0x0072FC09 ff7 func_0072FC09 */
void func_0072FC09(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F90);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954F98);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954FA0);
    }
    func_0072F77A(*(int *)&arg0);
}

/* @draft 0x0072FC56 ff7 func_0072FC56 */
void func_0072FC56(int arg0)
{
    func_0072F77A(arg0);
}

/* @draft 0x0072FC67 ff7 func_0072FC67 */
void func_0072FC67(int arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954FA8);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072FC90 ff7 func_0072FC90 */
void func_0072FC90(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954FB8);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954FC0);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954FC8);
    }
    func_0072F77A(*(int *)&arg0);
}

/* @draft 0x0072FCDD ff7 func_0072FCDD */
void func_0072FCDD(int arg0)
{
    func_0072F77A(arg0);
}

/* @draft 0x0072FCEE ff7 func_0072FCEE */
void func_0072FCEE(int arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954FD0);
    }
    func_0072F77A(arg0);
}

/* @draft 0x0072FD17 ff7 func_0072FD17 */
void func_0072FD17(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954FE0);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954FE8);
        func_0072F733(arg0, (S_0072E86B_10 *)D_00954FF0);
    }
    func_0072F77A(*(int *)&arg0);
}

/* @draft 0x0072FD64 ff7 func_0072FD64 */
void func_0072FD64(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00954FF8);
    }
}

/* @draft 0x0072FD81 ff7 func_0072FD81 */
void func_0072FD81(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955008);
    }
}

/* @draft 0x0072FD9E ff7 func_0072FD9E */
void func_0072FD9E(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955018);
    }
}

/* @draft 0x0072FDBB ff7 func_0072FDBB */
void func_0072FDBB(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955028);
        func_0072FDFC(arg0, (S_0072E86B_10 *)D_00955038);
        func_0072FDFC(arg0, (S_0072E86B_10 *)D_00955042);
    }
}

/* @draft 0x0072FDFC ff7 func_0072FDFC */
void func_0072FDFC(s16 arg0, S_0072E86B_10 *arg1)
{
    S_0072BD02_m4 *local_4i;

    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)D_00954908, arg1);
        local_4i = func_0072BD02(arg0, (int)D_00954908, 1);
        local_4i->f88 = arg1->f08;
        local_4i->f3C = local_4i->f26;
        local_4i->f40 = local_4i->f2E;
        local_4i->f44 = (S_0072BD02_m4 *)(local_4i->f2A - 0x60000);
    }
}

/* @draft 0x0072FE7D ff7 func_0072FE7D */
void func_0072FE7D(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_00955050);
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_0095505E);
    }
}

/* @draft 0x0072FEAC ff7 func_0072FEAC */
void func_0072FEAC(s16 arg0, S_0072E86B_10 *arg1)
{
    S_0072BD02_m4 *local_4i;

    if (D_00917950->f80) {
    } else {
        func_0072E86B(arg0, (S_0072E86B_C *)D_00954950, arg1);
        local_4i = func_0072BD02(arg0, (int)D_00954950, 1);
        local_4i->f88 = arg1->f0C;
        local_4i->f48 = arg1->f0A;
        local_4i->f44 = (S_0072BD02_m4 *)(local_4i->f2A - (arg1->f08 << 12));
    }
}

/* @draft 0x0072FF29 ff7 func_0072FF29 */
void func_0072FF29(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_00955070);
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_0095507E);
    }
}

/* @draft 0x0072FF58 ff7 func_0072FF58 */
void func_0072FF58(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_00955090);
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_0095509E);
    }
}

/* @draft 0x0072FF87 ff7 func_0072FF87 */
void func_0072FF87(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_009550B0);
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_009550BE);
    }
}

/* @draft 0x0072FFB6 ff7 func_0072FFB6 */
void func_0072FFB6(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_009550D0);
    }
}

/* @draft 0x0072FFD3 ff7 func_0072FFD3 */
void func_0072FFD3(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_009550E0);
        func_0072FEAC(arg0, (S_0072E86B_10 *)D_009550EE);
    }
}

/* @draft 0x00730002 ff7 func_00730002 */
void func_00730002(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EB9F(arg0, (S_0072E86B_10 *)D_00955100);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955110);
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955120);
        func_0072EC19(arg0, (S_0072E86B_10 *)D_0095512A);
    }
}

/* @draft 0x00730055 ff7 func_00730055 */
void func_00730055(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730072(arg0, (S_0072E86B_10 *)D_00955138);
    }
}

/* @draft 0x00730072 ff7 func_00730072 */
void func_00730072(s16 arg0, S_0072E86B_10 *arg1)
{
    if (D_00917950->f80) {
    } else {
        D_009542E8 = arg1->f08;
        D_009542B0 = arg1->f08 + 178;
        func_0072E86B(arg0, (S_0072E86B_C *)&D_009542B0, arg1);
        func_0072BD02(arg0, (int)&D_009542B0, 1);
    }
}

/* @draft 0x007300D3 ff7 func_007300D3 */
void func_007300D3(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955148);
    }
}

/* @draft 0x007300F0 ff7 func_007300F0 */
void func_007300F0(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955158);
    }
}

/* @draft 0x0073010D ff7 func_0073010D */
void func_0073010D(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955168);
    }
}

/* @draft 0x0073012A ff7 func_0073012A */
void func_0073012A(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955178);
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955188);
    }
}

/* @draft 0x00730159 ff7 func_00730159 */
void func_00730159(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955198);
    }
}

/* @draft 0x00730176 ff7 func_00730176 */
void func_00730176(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009551A8);
        func_0072EC19(arg0, (S_0072E86B_10 *)D_009551B8);
        func_0072EC19(arg0, (S_0072E86B_10 *)D_009551C2);
    }
}

/* @draft 0x007301B7 ff7 func_007301B7 */
void func_007301B7(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_009551D0);
    }
}

/* @draft 0x007301D4 ff7 func_007301D4 */
void func_007301D4(s16 arg0, S_0072E86B_10 *arg1)
{
    if (D_00917950->f80) {
    } else {
        D_00954758 = arg1->f08 + 174;
        func_0072E86B(arg0, (S_0072E86B_C *)&D_00954758, arg1);
        func_0072BD02(arg0, (int)&D_00954758, 1);
    }
}

/* @draft 0x00730227 ff7 func_00730227 */
void func_00730227(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_009551E0);
    }
}

/* @draft 0x00730244 ff7 func_00730244 */
void func_00730244(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_009551F0);
    }
}

/* @draft 0x00730261 ff7 func_00730261 */
void func_00730261(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955200);
    }
}

/* @draft 0x0073027E ff7 func_0073027E */
void func_0073027E(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955210);
    }
}

/* @draft 0x0073029B ff7 func_0073029B */
void func_0073029B(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955220);
    }
}

/* @draft 0x007302B8 ff7 func_007302B8 */
void func_007302B8(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955230);
    }
}

/* @draft 0x007302D5 ff7 func_007302D5 */
void func_007302D5(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955240);
        func_007301D4(arg0, (S_0072E86B_10 *)D_0095524A);
    }
}

/* @draft 0x00730304 ff7 func_00730304 */
void func_00730304(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955258);
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955262);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955270);
    }
}

/* @draft 0x00730345 ff7 func_00730345 */
void func_00730345(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955280);
    }
}

/* @draft 0x00730362 ff7 func_00730362 */
void func_00730362(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955290);
    }
}

/* @draft 0x0073037F ff7 func_0073037F */
void func_0073037F(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_009552A0);
    }
}

/* @draft 0x0073039C ff7 func_0073039C */
void func_0073039C(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_009552B0);
    }
}

/* @draft 0x007303B9 ff7 func_007303B9 */
void func_007303B9(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_009552C0);
    }
}

/* @draft 0x007303D6 ff7 func_007303D6 */
void func_007303D6(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_009552D0);
        func_007301D4(arg0, (S_0072E86B_10 *)D_009552DA);
    }
}

/* @draft 0x00730405 ff7 func_00730405 */
void func_00730405(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_009552E8);
    }
}

/* @draft 0x00730422 ff7 func_00730422 */
void func_00730422(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_009552F8);
    }
}

/* @draft 0x0073043F ff7 func_0073043F */
void func_0073043F(s16 arg0, int arg1)
{
    if (arg1) {
        func_007301D4(arg0, (S_0072E86B_10 *)D_00955308);
    }
}

/* @draft 0x0073045C ff7 func_0073045C */
void func_0073045C(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955318);
        func_00730072(arg0, (S_0072E86B_10 *)D_00955328);
    }
}

/* @draft 0x0073048B ff7 func_0073048B */
void func_0073048B(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955338);
    }
}

/* @draft 0x007304A8 ff7 func_007304A8 */
void func_007304A8(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EB9F(arg0, (S_0072E86B_10 *)D_00955348);
    }
}

/* @draft 0x007304C5 ff7 func_007304C5 */
void func_007304C5(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955358);
    }
}

/* @draft 0x007304E2 ff7 func_007304E2 */
void func_007304E2(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EB9F(arg0, (S_0072E86B_10 *)D_00955368);
    }
}

/* @draft 0x007304FF ff7 func_007304FF */
void func_007304FF(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730072(arg0, (S_0072E86B_10 *)D_00955378);
    }
}

/* @draft 0x0073051C ff7 func_0073051C */
void func_0073051C(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EB9F(arg0, (S_0072E86B_10 *)D_00955388);
    }
}

/* @draft 0x00730539 ff7 func_00730539 */
void func_00730539(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955398);
    }
}

/* @draft 0x00730556 ff7 func_00730556 */
void func_00730556(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EB9F(arg0, (S_0072E86B_10 *)D_009553A8);
    }
}

/* @draft 0x00730573 ff7 func_00730573 */
void func_00730573(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730072(arg0, (S_0072E86B_10 *)D_009553B8);
    }
}

/* @draft 0x00730590 ff7 func_00730590 */
void func_00730590(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EB9F(arg0, (S_0072E86B_10 *)D_009553C8);
    }
}

/* @draft 0x007305AD ff7 func_007305AD */
void func_007305AD(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009553D8);
    }
}

/* @draft 0x007305CA ff7 func_007305CA */
void func_007305CA(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EB9F(arg0, (S_0072E86B_10 *)D_009553E8);
    }
}

/* @draft 0x007305E7 ff7 func_007305E7 */
void func_007305E7(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009553F8);
    }
}

/* @draft 0x00730604 ff7 func_00730604 */
void func_00730604(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955408);
    }
}

/* @draft 0x00730621 ff7 func_00730621 */
void func_00730621(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955418);
    }
}

/* @draft 0x0073063E ff7 func_0073063E */
void func_0073063E(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955428);
    }
}

/* @draft 0x0073065B ff7 func_0073065B */
void func_0073065B(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EB9F(arg0, (S_0072E86B_10 *)D_00955438);
    }
}

/* @draft 0x00730678 ff7 func_00730678 */
void func_00730678(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955448);
    }
}

/* @draft 0x00730695 ff7 func_00730695 */
void func_00730695(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730072(arg0, (S_0072E86B_10 *)D_00955458);
        func_00730072(arg0, (S_0072E86B_10 *)D_00955462);
    }
}

/* @draft 0x007306C4 ff7 func_007306C4 */
void func_007306C4(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955470);
    }
}

/* @draft 0x007306E1 ff7 func_007306E1 */
void func_007306E1(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E968(arg0, "V\t");
    }
}

/* @draft 0x007306FE ff7 func_007306FE */
void func_007306FE(s16 arg0, int arg1)
{
    if (arg1 && D_00917950->f258->f82) {
        func_0072E968(arg0, D_00955490);
    }
}

/* @draft 0x00730731 ff7 func_00730731 */
void func_00730731(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E968(arg0, D_009554A0);
        if (D_00917950->f80 && (D_00917950->f4C && D_00917950->f4C < 0x1350000)) {
            func_0072E7F1(arg0, (S_0072E86B_10 *)D_009554B0);
        }
    }
    if (!D_00917950->f68 && D_00917950->fEC == *(int *)&arg0) {
        D_00917950->f7E = 3;
        D_00917950->f68 = 1;
    }
}

/* @draft 0x007307C0 ff7 func_007307C0 */
void func_007307C0(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009554C0);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009554CA);
    }
}

/* @draft 0x007307EF ff7 func_007307EF */
void func_007307EF(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009554D8);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009554E2);
    }
}

/* @draft 0x0073081E ff7 func_0073081E */
void func_0073081E(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009554F0);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009554FA);
    }
}

/* @draft 0x0073084D ff7 func_0073084D */
void func_0073084D(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955508);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955512);
    }
}

/* @draft 0x0073087C ff7 func_0073087C */
void func_0073087C(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955520);
    }
}

/* @draft 0x00730899 ff7 func_00730899 */
void func_00730899(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955530);
    }
}

/* @draft 0x007308B6 ff7 func_007308B6 */
void func_007308B6(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955540);
    }
}

/* @draft 0x007308D3 ff7 func_007308D3 */
void func_007308D3(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955550);
    }
}

/* @draft 0x007308F0 ff7 func_007308F0 */
void func_007308F0(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955560);
    }
}

/* @draft 0x0073090D ff7 func_0073090D */
void func_0073090D(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955570);
    }
}

/* @draft 0x0073092A ff7 func_0073092A */
void func_0073092A(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955580);
    }
}

/* @draft 0x00730947 ff7 func_00730947 */
void func_00730947(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955590);
    }
}

/* @draft 0x00730964 ff7 func_00730964 */
void func_00730964(s16 arg0, S_0072E86B_10 *arg1)
{
    if (D_00917950->f80) {
    } else {
        D_009548F4 = arg1->f0C ? 0 : (int)func_00730A08;
        func_0072E86B(arg0, (S_0072E86B_C *)&D_009548C0, arg1);
        D_009548F8 = arg1->f0A;
        D_009548C0 = arg1->f0A ? 241 : 246;
        D_009548EE = D_009548E6;
        D_009548E6 -= arg1->f08 << 12;
        func_0072BD02(arg0, (int)&D_009548C0, 1);
    }
}

/* @draft 0x00730A08 ff7 func_00730A08 */
void func_00730A08(S_00730A08_8 *arg0)
{
    arg0->f8A = (arg0->f02 - D_00917950->fEC > 2 ? -1 : 0) & 0xffff;
    if (func_00730ABA((S_00730ABA_8 *)((int)D_00917950 + 364), (S_00730ABA_C *)((int)arg0 + 38)) < D_00917950->f15C + 0x400) {
        arg0->f38 = (int)func_00730B09;
        if (arg0->f3C) {
            arg0->f14 = 384;
            arg0->f16 = 256;
            arg0->f18 = 256;
        } else {
            arg0->f14 = 64;
            arg0->f16 = 256;
            arg0->f18 = 256;
        }
    }
}

/* @draft 0x00730ABA ff7 func_00730ABA */
int func_00730ABA(S_00730ABA_8 *arg0, S_00730ABA_C *arg1)
{
    int local_8a;
    int local_4i;

    local_4i = (int)arg0->f00 - arg1->f00 >> 12;
    local_8a = (int)arg0->f08 - arg1->f08 >> 12;
    return func_006631F6(local_4i * local_4i + local_8a * local_8a);
}

/* @draft 0x00730B09 ff7 func_00730B09 */
void func_00730B09(S_00730B09_8 *arg0)
{
    if (D_00DC9C44 == 1) {
        if (arg0->f84++ < 8) {
            arg0->f0C = 1;
            arg0->f10 = (8 - arg0->f84) * 128;
        } else {
            arg0->f0C = 0;
        }
    }
    arg0->f6E += 0x1000;
    arg0->f2A += arg0->f6E;
    if (arg0->f2A > arg0->f32) {
        arg0->f38 = (int)func_00730C24;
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

/* @draft 0x00730C24 ff7 func_00730C24 */
void func_00730C24(S_00730C24_8 *arg0)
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

/* @draft 0x00730CB9 ff7 func_00730CB9 */
void func_00730CB9(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009555A0);
    }
}

/* @draft 0x00730CD6 ff7 func_00730CD6 */
void func_00730CD6(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009555B0);
    }
}

/* @draft 0x00730CF3 ff7 func_00730CF3 */
void func_00730CF3(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009555C0);
    }
}

/* @draft 0x00730D10 ff7 func_00730D10 */
void func_00730D10(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009555D0);
    }
}

/* @draft 0x00730D2D ff7 func_00730D2D */
void func_00730D2D(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009555E0);
    }
}

/* @draft 0x00730D4A ff7 func_00730D4A */
void func_00730D4A(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009555F0);
    }
}

/* @draft 0x00730D67 ff7 func_00730D67 */
void func_00730D67(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955600);
    }
}

/* @draft 0x00730D84 ff7 func_00730D84 */
void func_00730D84(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955610);
    }
}

/* @draft 0x00730DA1 ff7 func_00730DA1 */
void func_00730DA1(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955620);
    }
}

/* @draft 0x00730DBE ff7 func_00730DBE */
void func_00730DBE(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955630);
    }
}

/* @draft 0x00730DDB ff7 func_00730DDB */
void func_00730DDB(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955640);
    }
}

/* @draft 0x00730DF8 ff7 func_00730DF8 */
void func_00730DF8(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955650);
    }
}

/* @draft 0x00730E15 ff7 func_00730E15 */
void func_00730E15(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955660);
    }
}

/* @draft 0x00730E32 ff7 func_00730E32 */
void func_00730E32(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955670);
    }
}

/* @draft 0x00730E4F ff7 func_00730E4F */
void func_00730E4F(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955680);
    }
}

/* @draft 0x00730E6C ff7 func_00730E6C */
void func_00730E6C(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955690);
    }
}

/* @draft 0x00730E89 ff7 func_00730E89 */
void func_00730E89(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009556A0);
    }
}

/* @draft 0x00730EA6 ff7 func_00730EA6 */
void func_00730EA6(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009556B0);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009556C0);
    }
}

/* @draft 0x00730ED5 ff7 func_00730ED5 */
void func_00730ED5(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009556D0);
    }
}

/* @draft 0x00730EF2 ff7 func_00730EF2 */
void func_00730EF2(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009556E0);
    }
}

/* @draft 0x00730F0F ff7 func_00730F0F */
void func_00730F0F(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_009556F0);
    }
}

/* @draft 0x00730F2C ff7 func_00730F2C */
void func_00730F2C(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730964(arg0, (S_0072E86B_10 *)D_00955700);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955710);
    }
}

/* @draft 0x00730F5B ff7 func_00730F5B */
void func_00730F5B(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955720);
    }
}

/* @draft 0x00730F78 ff7 func_00730F78 */
void func_00730F78(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_00955730);
    }
}

/* @draft 0x00730F95 ff7 func_00730F95 */
void func_00730F95(s16 arg0, S_0072E86B_10 *arg1)
{
    if (D_00917950->f80) {
    } else {
        if (arg1->f08) {
            D_00954830 = 242;
            D_00954840 = 256;
        } else {
            D_00954830 = 243;
            D_00954840 = 192;
        }
        func_0072E86B(arg0, (S_0072E86B_C *)&D_00954830, arg1);
        func_0072BD02(arg0, (int)&D_00954830, 1);
    }
}

/* @draft 0x00731007 ff7 func_00731007 */
void func_00731007(void)
{
}

/* @draft 0x0073100C ff7 func_0073100C */
void func_0073100C(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_00955740);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955750);
    }
}

/* @draft 0x0073103B ff7 func_0073103B */
void func_0073103B(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_00955760);
    }
}

/* @draft 0x00731058 ff7 func_00731058 */
void func_00731058(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_00955770);
    }
}

/* @draft 0x00731075 ff7 func_00731075 */
void func_00731075(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_00955780);
    }
}

/* @draft 0x00731092 ff7 func_00731092 */
void func_00731092(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955790);
    }
}

/* @draft 0x007310AF ff7 func_007310AF */
void func_007310AF(void)
{
}

/* @draft 0x007310B4 ff7 func_007310B4 */
void func_007310B4(void)
{
}

/* @draft 0x007310B9 ff7 func_007310B9 */
void func_007310B9(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_009557A0);
    }
}

/* @draft 0x007310D6 ff7 func_007310D6 */
void func_007310D6(void)
{
}

/* @draft 0x007310DB ff7 func_007310DB */
void func_007310DB(void)
{
}

/* @draft 0x007310E0 ff7 func_007310E0 */
void func_007310E0(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_009557B0);
    }
}

/* @draft 0x007310FD ff7 func_007310FD */
void func_007310FD(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_009557C0);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009557D0);
    }
}

/* @draft 0x0073112C ff7 func_0073112C */
void func_0073112C(void)
{
}

/* @draft 0x00731131 ff7 func_00731131 */
void func_00731131(void)
{
}

/* @draft 0x00731136 ff7 func_00731136 */
void func_00731136(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_009557E0);
    }
}

/* @draft 0x00731153 ff7 func_00731153 */
void func_00731153(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_009557F0);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955800);
    }
}

/* @draft 0x00731182 ff7 func_00731182 */
void func_00731182(s16 arg0, int arg1)
{
    if (arg1) {
        func_00730F95(arg0, (S_0072E86B_10 *)D_00955810);
        func_00730F95(arg0, (S_0072E86B_10 *)D_0095581A);
    }
}

/* @draft 0x007311B1 ff7 func_007311B1 */
void func_007311B1(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955828);
    }
}

/* @draft 0x007311CE ff7 func_007311CE */
void func_007311CE(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955838);
    }
}

/* @draft 0x007311EB ff7 func_007311EB */
void func_007311EB(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955848);
    }
}

/* @draft 0x00731208 ff7 func_00731208 */
void func_00731208(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955858);
    }
}

/* @draft 0x00731225 ff7 func_00731225 */
void func_00731225(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955868);
    }
}

/* @draft 0x00731242 ff7 func_00731242 */
void func_00731242(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955878);
    }
}

/* @draft 0x0073125F ff7 func_0073125F */
void func_0073125F(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_00955888);
    }
}

/* @draft 0x0073127C ff7 func_0073127C */
void func_0073127C(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955898);
    }
}

/* @draft 0x00731299 ff7 func_00731299 */
void func_00731299(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072EC19(arg0, (S_0072E86B_10 *)D_009558A8);
    }
}

/* @draft 0x007312B6 ff7 func_007312B6 */
void func_007312B6(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009558B8);
    }
}

/* @draft 0x007312D3 ff7 func_007312D3 */
void func_007312D3(s16 arg0, int arg1)
{
    if (arg1) {
        func_00731302(arg0, (S_0072E86B_10 *)D_009558C8);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_009558D8);
    }
}

/* @draft 0x00731302 ff7 func_00731302 */
void func_00731302(s16 arg0, S_0072E86B_10 *arg1)
{
    S_0072BD02_m4 *local_8a;
    S_0072BD02_m4 *local_4i;

    if (D_00917950->f80) {
    } else {
        if (arg1->f0E) {
            D_009545D0 = 232;
            D_009545E0 = 160;
            D_009545E2 = 256;
            D_009545E4 = 224;
        } else {
            D_009545D0 = 233;
            D_009545E0 = 96;
            D_009545E2 = 192;
            D_009545E4 = 160;
        }
        func_0072E86B(arg0, (S_0072E86B_C *)&D_009545D0, arg1);
        local_4i = func_0072BD02(arg0, (int)&D_009545D0, 1);
        local_4i->f2A -= (arg1->f0E ? 128 : 64) << 12;
        D_0095463E = local_4i->f2A - ((arg1->f0E ? 128 : 64) << 12);
        D_00954634 = arg1->f00;
        local_8a = func_0072BD02(arg0, (int)D_00954618, 1);
        local_4i->f3C = local_8a;
        local_4i->f40 = (S_0072BD02_m4 *)arg1->f0A;
        local_4i->f44 = (S_0072BD02_m4 *)arg1->f0C;
        local_4i->f86 = arg1->f08;
    }
}

/* @draft 0x0073143E ff7 func_0073143E */
void func_0073143E(s16 arg0, int arg1)
{
    if (arg1) {
        func_00731302(arg0, (S_0072E86B_10 *)D_009558E8);
    }
}

/* @draft 0x0073145B ff7 func_0073145B */
void func_0073145B(s16 arg0, int arg1)
{
    if (arg1) {
        func_00731302(arg0, (S_0072E86B_10 *)D_009558F8);
        func_00731302(arg0, (S_0072E86B_10 *)D_00955908);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955918);
    }
}

/* @draft 0x0073149C ff7 func_0073149C */
void func_0073149C(s16 arg0, int arg1)
{
    if (arg1) {
        func_00731302(arg0, (S_0072E86B_10 *)D_00955928);
    }
}

/* @draft 0x007314B9 ff7 func_007314B9 */
void func_007314B9(s16 arg0, int arg1)
{
    if (arg1) {
        func_00731302(arg0, (S_0072E86B_10 *)D_00955938);
        func_00731302(arg0, (S_0072E86B_10 *)D_00955948);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955958);
    }
}

/* @draft 0x007314FA ff7 func_007314FA */
void func_007314FA(s16 arg0, int arg1)
{
    if (arg1) {
        func_00731302(arg0, (S_0072E86B_10 *)D_00955968);
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955978);
    }
}

/* @draft 0x00731529 ff7 func_00731529 */
void func_00731529(s16 arg0, int arg1)
{
    if (arg1) {
        func_00731302(arg0, (S_0072E86B_10 *)D_00955988);
    }
}

/* @draft 0x00731546 ff7 func_00731546 */
void func_00731546(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E7F1(arg0, (S_0072E86B_10 *)D_00955998);
    }
}

/* @draft 0x00731563 ff7 func_00731563 */
void func_00731563(s16 arg0, int arg1)
{
    if (arg1) {
        func_0072E968(arg0, D_009559A8);
    }
}

/* @draft 0x00731580 ff7 func_00731580 */
void func_00731580(void)
{
    int local_8a;
    int *local_4i;

    local_8a = 160;
    local_4i = (int *)&D_00DCC300[0];
    while (local_8a--) {
        *local_4i = 0;
        local_4i++;
    }
    D_00DCD784 = 0;
}

/* @draft 0x007315C5 ff7 func_007315C5 */
void func_007315C5(s16 arg0)
{
    int local_4i;

    local_4i = 0;
    if (!D_00DCC300[arg0]) {
        D_00DCC300[arg0] = 1;
        local_4i = 1;
    }
    if (D_009559B8[arg0]) {
        ((int (*)(int, int))D_009559B8[arg0])(arg0, local_4i);
    }
}

/* @draft 0x0073161A ff7 func_0073161A */
void func_0073161A(void)
{
    int local_8a;
    u8 *local_4i;

    local_8a = 32;
    for (local_4i = (u8 *)D_00DCC580; local_8a--; local_4i += 144) {
        *local_4i = 0;
    }
    D_00DCD788 = 0;
    D_00DCD780 = 0;
}

/* WHAT IT DOES: Moves the actors of the slope, puts them into the list of things to draw and looks for
 *      hits.
 * HOW: Goes over the 32 actors of D_00DCC580. One behind the rider is taken out. The function in f38 is
 *      called, the turn of the actor is made once and kept, and the rider is compared with the height and the
 *      circle of the actor.
 * Entry: arg0 = the work area
 * Exit: nothing */
/* @implements 0x00731669 ff7 func_00731669 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00731669(S_00731669_8 *arg0)
{
    S_00731669_m28 *local_28k;
    S_00731669_m24 *local_24i;
    s16 *local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    S_00731669_mC *local_Ci;
    S_00731669_m8 *local_8h;
    int local_4i;

    arg0->f24 = D_00917950->fEC;
    arg0->f02 = D_00917950->f6E;
    local_8h = (S_00731669_m8 *)((int)arg0 + 0x4ec);
    local_8h->f00 = (int)D_00917950->f16C >> 12;
    local_8h->f04 = (int)D_00917950->f170 >> 12;
    local_8h->f08 = (int)D_00917950->f174 >> 12;
    local_1Cg = 0;
    for (local_Ci = (S_00731669_mC *)D_00DCC580; local_1Cg < 32; local_1Cg++, local_Ci++) {
        if (!local_Ci->f00) {
            continue;
        }
        if (!(local_Ci->f00 & 2) && local_Ci->f02 < arg0->f24) {
            local_Ci->f00 = 0;
            D_00DCD788 = local_1Cg;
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
            func_0066239E((P_00B3F1F0 *)((int)local_Ci + 30), (S_00663133_8 *)((int)arg0 + 68));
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
        if (D_00917950->f270 && local_Ci->f04) {
            local_24i = (S_00731669_m24 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
            D_00DCC2F0++;
            memcpy((char *)local_24i, (char *)((int)arg0 + 108), 64);
            local_24i->f40 = 0;
            local_24i->f42 = local_Ci->f04;
            local_24i->f44 = local_Ci->f0C;
            local_24i->f48 = local_Ci->f10;
            if (local_Ci->f06) {
                local_28k = (S_00731669_m28 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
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
        if (!(local_Ci->f00 & 2) && local_Ci->f02 != arg0->f24) {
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
            } else if (local_14c == 129) {
                local_14c = 12;
                D_00917950->f178 *= 0.25f;
                D_00917950->f180 *= 0.25f;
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
