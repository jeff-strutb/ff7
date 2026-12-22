#include "game.h"

/* @draft 0x007651A0 ff7 func_007651A0 */
int func_007651A0(void)
{
    int local_8a;
    int local_4i;

    if (D_00E62FD0) {
        for (local_4i = 0; local_4i < D_00E62FD4; local_4i++) {
            if (D_00E62FD0[local_4i].f34) {
                if (D_00E62FD0[local_4i].f34->fB4) {
                    func_006913EE(D_00E62FD0[local_4i].f34->fB4);
                }
                func_0065F610((int)D_00E62FD0[local_4i].f34, "C:\\FF7\\chocobo\\ch_chr.cpp", 139);
                D_00E62FD0[local_4i].f34 = 0;
            }
            for (local_8a = 0; local_8a < D_00E62FD0[local_4i].f12; local_8a++) {
                if (D_00E62FD0[local_4i].f38 && D_00E62FD0[local_4i].f38[local_8a]) {
                    func_0069058E((S_00428FFC_mC *)D_00E62FD0[local_4i].f38[local_8a]);
                    D_00E62FD0[local_4i].f38[local_8a] = 0;
                }
            }
            if (D_00E62FD0[local_4i].f38) {
                func_0065F610((int)D_00E62FD0[local_4i].f38, "C:\\FF7\\chocobo\\ch_chr.cpp", 153);
                D_00E62FD0[local_4i].f38 = 0;
            }
        }
        func_0065F610((int)D_00E62FD0, "C:\\FF7\\chocobo\\ch_chr.cpp", 158);
        D_00E62FD0 = 0;
    }
    return 1;
}

/* @draft 0x00765360 ff7 func_00765360 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00765360(S_00673C7E_8 *arg0, S_0040AA70_m8 *arg1, int arg2)
{
    int local_518f;
    int local_514d[64];
    S_00765360_m414 *local_414g;
    int local_410h[64];
    int local_310g[64];
    u16 local_210e;
    u16 local_20Cf;
    S_00765360_m208 *local_208d;
    int local_204b;
    int local_200o[64];
    int local_100a[64];

    if (!arg2) {
        local_204b = 31;
        local_414g = (S_00765360_m414 *)D_00961140;
    } else {
        local_204b = 35;
        local_414g = (S_00765360_m414 *)D_00961238;
    }
    D_00E62FD4 = local_204b;
    D_00E62FD6 = 0;
    D_00E62FD0 = (P_00E62FD0 *)func_0065F871(D_00E62FD4 * 60, "C:\\FF7\\chocobo\\ch_chr.cpp", 187);
    if (!D_00E62FD0) {
        return 0;
    }
    if (D_00963834) {
        arg0->f44 = 1;
        arg0->f48 = 7;
        arg0->f4C = 0;
    }
    for (local_20Cf = 0; local_20Cf < D_00E62FD4; local_20Cf++) {
        local_208d = (S_00765360_m208 *)((int)D_00E62FD0 + local_20Cf * 60);
        local_208d->f00 = 0;
        local_208d->f02 = 0;
        local_208d->f04 = 0;
        local_208d->f08 = 128;
        local_208d->f07 = 128;
        local_208d->f06 = 128;
        local_208d->f0C = 640;
        if (local_414g[local_20Cf].f04 == 1) {
            local_208d->f1C = 1;
        } else {
            local_208d->f1C = 0;
        }
        if (!local_208d->f1C) {
            func_00673C7E(arg0);
            if (D_00963834) {
                arg0->f44 = 1;
                arg0->f48 = 7;
                arg0->f4C = 0;
            }
            arg0->f00 |= 0x2100000;
            func_00673D79(4, arg0);
        } else {
            func_00673C7E(arg0);
            if (D_00963834) {
                arg0->f44 = 1;
                arg0->f48 = 7;
                arg0->f4C = 0;
            }
            arg0->f00 |= 0x2100000;
            func_00673D79(1, arg0);
        }
        arg0->f38 = (float)local_208d->f0C / 4096.0f * 30.4309f;
        local_208d->f10 = local_20Cf;
        local_208d->f12 = D_009602A0[local_414g[local_20Cf].f00].f00;
        if (local_20Cf >= 16 || local_20Cf < 6) {
            local_208d->f2C = 1;
        } else {
            local_208d->f2C = 0;
        }
        local_208d->f20 = 0;
        local_208d->f28 = 1;
        local_208d->f30 = 0;
        local_208d->f32 = 0;
        local_208d->f24 = 0;
        if (arg2 && (local_20Cf == 17 || (local_20Cf == 19 || (local_20Cf == 22 || local_20Cf == 31)))) {
            local_208d->f24 = 1;
        }
        local_208d->f38 = (int *)func_0065F871(local_208d->f12 * 4, "C:\\FF7\\chocobo\\ch_chr.cpp", 251);
        for (local_210e = 0; local_210e < local_208d->f12; local_210e++) {
            strcpy((char *)(int)local_100a, D_00E2CC28);
            if (!D_00963834) {
                strcat((char *)(int)local_100a, (char *)*(int *)((char *)D_009602A0 + local_414g[local_20Cf].f00 * 48 + local_210e * 4 + 8));
            } else {
                strcat((char *)(int)local_100a, (char *)*(int *)((char *)D_009609F4 + local_414g[local_20Cf].f00 * 48 + local_210e * 4 + 4));
            }
            local_208d->f38[local_210e] = (int)func_00770300(arg0, (S_00428FFC_mC *)(int)local_100a);
            func_00690B12((float)local_208d->f0C / 4096.0f * 30.4309f, (S_00428FFC_mC *)local_208d->f38[local_210e]);
        }
        if (local_208d->f12 > 0) {
            strcpy((char *)(int)local_100a, D_00E2CC28);
            if (!D_00963834) {
                strcat((char *)(int)local_100a, (char *)D_009602A0[local_414g[local_20Cf].f00].f04);
            } else {
                strcat((char *)(int)local_100a, (char *)D_009609F4[local_414g[local_20Cf].f00].f00);
            }
            _splitpath((int)local_100a, (int)&local_518f, (int)local_410h, (int)local_514d, (int)local_310g);
            strcpy((char *)(int)local_200o, (char *)(int)&local_518f);
            strcat((char *)(int)local_200o, (char *)(int)local_410h);
            local_208d->f34 = func_00770499(30, (S_006908CE_m8 *)*local_208d->f38, arg0, arg1, (int)local_100a, (int)local_200o);
            for (local_210e = 0; local_210e < local_208d->f12; local_210e++) {
                func_006842C2((S_00428FFC_mC *)local_208d->f38[local_210e], local_208d->f34->fB4);
            }
            func_007704E9(local_208d, 0);
            if (!local_208d->f34) {
                return 0;
            }
            local_208d->f34->f00 = 1;
        }
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00765AD0 ff7 func_00765AD0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00765AD0(S_00673C7E_8 *arg0, S_0040AA70_m8 *arg1, int arg2)
{
    int *local_88e;
    int local_84;
    int local_80l[32];

    if (D_00963834) {
        arg0->f44 = 1;
        arg0->f48 = 7;
        arg0->f4C = 0;
    }
    if (!arg2) {
        D_00E63F6C = 36;
        if (!D_00963834) {
            if (D_00E2D054 == 2) {
                local_88e = (int *)D_009614F0;
            } else {
                local_88e = (int *)D_009613D0;
            }
        } else if (D_00E2D054 == 2) {
            local_88e = (int *)D_00961580;
        } else {
            local_88e = (int *)D_00961460;
        }
        strcpy((char *)(int)local_80l, D_00E2CC28);
        strcat((char *)(int)local_80l, "data\\long\\lsprite");
        D_00E63F68 = (int *)D_00961610;
    } else {
        D_00E63F6C = 7;
        if (!D_00963834) {
            if (D_00E2D054 == 2) {
                local_88e = (int *)D_00961390;
            } else {
                local_88e = (int *)D_00961350;
            }
        } else if (D_00E2D054 == 2) {
            local_88e = (int *)D_009613B0;
        } else {
            local_88e = (int *)D_00961370;
        }
        strcpy((char *)(int)local_80l, D_00E2CC28);
        strcat((char *)(int)local_80l, "data\\short\\ssprite");
        D_00E63F68 = (int *)D_00961A10;
    }
    for (local_84 = 0; local_84 < D_00E63F6C; local_84++) {
        if (!arg2) {
            if (local_84 != 3 && (local_84 != 6 && local_84 != 33)) {
                func_00673D06(4, arg0);
                if (D_00963834) {
                    arg0->f44 = 1;
                    arg0->f48 = 7;
                    arg0->f4C = 0;
                }
                D_00E63248[local_84].f44 = 0;
            } else {
                func_00673D06(1, arg0);
                if (D_00963834) {
                    arg0->f44 = 1;
                    arg0->f48 = 7;
                    arg0->f4C = 0;
                }
                D_00E63248[local_84].f44 = 1;
            }
            arg0->f24 = (S_00428FFC_mC *)(int)local_80l;
            arg0->f00 |= 0x10;
        } else {
            if (local_84) {
                func_00673D06(4, arg0);
                if (D_00963834) {
                    arg0->f44 = 1;
                    arg0->f48 = 7;
                    arg0->f4C = 0;
                }
                D_00E63248[local_84].f44 = 0;
            } else {
                func_00673D06(1, arg0);
                if (D_00963834) {
                    arg0->f44 = 1;
                    arg0->f48 = 7;
                    arg0->f4C = 0;
                }
                D_00E63248[local_84].f44 = 1;
            }
            arg0->f24 = (S_00428FFC_mC *)(int)local_80l;
            arg0->f00 |= 0x10;
        }
        D_00E63248[local_84].f48 = (int)func_00670A6F(1, 12, arg0, (char *)local_88e[local_84], arg1->f910);
        D_00E63248[local_84].f4C = 1;
        D_00E63248[local_84].f50 = 0;
        D_00E63248[local_84].f3C = D_00E2D07C;
        D_00E63248[local_84].f38 = D_00E2D07C;
        D_00E63248[local_84].f02 = 128;
        D_00E63248[local_84].f01 = 128;
        D_00E63248[local_84].f00 = 128;
        D_00E63248[local_84].f40 = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00765F18 ff7 func_00765F18 */
void func_00765F18(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < D_00E63F6C; local_4i++) {
        if (D_00E63248[local_4i].f4C) {
            func_00670996((S_00428FFC_mC *)D_00E63248[local_4i].f48);
            D_00E63248[local_4i].f48 = 0;
            D_00E63248[local_4i].f4C = 0;
        }
    }
}

/* @draft 0x00765F83 ff7 func_00765F83 */
void func_00765F83(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < D_00E63F6C; local_4i++) {
        if (D_00E63248[local_4i].f4C && D_00E63248[local_4i].f50) {
            D_00E63248[local_4i].f50 = 0;
        }
    }
}

/* @draft 0x00765FF1 ff7 func_00765FF1 */
void func_00765FF1(S_0040AA70_m8 *arg0)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < D_00E63F6C; local_4i++) {
        if (D_00E63248[local_4i].f4C && (D_00E63248[local_4i].f50 && !D_00E63248[local_4i].f44)) {
            func_0066E00A((S_00428FFC_mC *)D_00E63248[local_4i].f48, arg0);
        }
    }
}

/* @draft 0x0076607C ff7 func_0076607C */
void func_0076607C(S_0040AA70_m8 *arg0)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < D_00E63F6C; local_4i++) {
        if (D_00E63248[local_4i].f4C && (D_00E63248[local_4i].f50 && D_00E63248[local_4i].f44)) {
            func_0066E00A((S_00428FFC_mC *)D_00E63248[local_4i].f48, arg0);
        }
    }
}
