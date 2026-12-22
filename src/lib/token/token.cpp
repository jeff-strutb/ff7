#include "game.h"

/* @draft 0x006AC490 ff7 func_006AC490 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_006AC490(s8 arg0, s8 *arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    local_8 = strlen((char *)arg1);
    for (local_Cb = 0; local_Cb < local_8; local_Cb++) {
        if (arg0 == arg1[local_Cb]) {
            local_4i++;
        }
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006AC4EE ff7 func_006AC4EE */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_006AC4EE(s8 arg0, s8 *arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = -1;
    local_8 = strlen((char *)arg1);
    for (local_Cb = 0; local_Cb < local_8; local_Cb++) {
        if (arg0 == arg1[local_Cb]) {
            local_4i = local_Cb;
            break;
        }
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006AC54B ff7 func_006AC54B */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_006AC54B(int arg0, s8 *arg1)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    s8 local_8g;
    int local_4i;

    local_10c = 0;
    local_14d = strlen((char *)arg1);
    local_18f = 0;
    if (arg0) {
        local_18f = 2;
    }
    if (local_14d > 0) {
        local_Ch = 1;
        for (local_1Ck = local_14d - 1; local_1Ck >= local_18f; local_1Ck--) {
            local_8g = arg1[local_1Ck];
            if (isdigit(local_8g)) {
                local_4i = local_8g - 48;
            } else {
                local_4i = toupper(local_8g) - 55;
            }
            local_10c += local_4i * local_Ch;
            local_Ch *= 16;
        }
    }
    return local_10c;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006AC605 ff7 func_006AC605 */
float func_006AC605(s8 *arg0)
{
    float local_4i;

    local_4i = atof((int)arg0);
    return local_4i;
}

/* @draft 0x006AC61C ff7 func_006AC61C */
S_00428FFC_mC *func_006AC61C(s8 *arg0)
{
    return (S_00428FFC_mC *)atoi((int)arg0);
}

/* @draft 0x006AC62D ff7 func_006AC62D */
void func_006AC62D(S_006AC677_m1C *arg0)
{
    if (arg0) {
        func_0065F610((int)arg0->f04, "C:\\lib\\src\\token\\token.cpp", 108);
        func_0065F610((int)arg0->f0C, "C:\\lib\\src\\token\\token.cpp", 109);
        func_0065F610((int)arg0, "C:\\lib\\src\\token\\token.cpp", 110);
    }
}

/* @draft 0x006AC677 ff7 func_006AC677 */
S_006AC677_m1C *func_006AC677(int arg0, S_0067D642_8 *arg1, S_00428FFC_mC *arg2)
{
    int local_20k;
    S_006AC677_m1C *local_1Cl;
    int local_18g;
    int local_14e;
    s8 *local_10c;
    int local_Ch;
    int local_8g;
    S_005F42BB_m4 *local_4i;

    local_20k = 1;
    local_1Cl = (S_006AC677_m1C *)func_0065FA29(1, 20, "C:\\lib\\src\\token\\token.cpp", 126);
    if (local_1Cl) {
        local_8g = 1;
        local_4i = func_0067DECF(arg1, local_8g, (int *)(int)&local_Ch, arg2);
        if (local_4i && local_Ch > 0) {
            local_1Cl->f08 = local_Ch;
            local_1Cl->f0C = local_4i;
            local_1Cl->f10 = arg0;
            local_10c = (s8 *)local_4i;
            local_10c[local_Ch] = 0;
            if (arg0) {
                ((int (*)(int, int))arg0)(local_Ch, (int)local_10c);
            }
            for (local_18g = 0; local_18g < local_Ch; local_18g++) {
                if (isspace(local_10c[local_18g])) {
                    local_10c[local_18g] = 0;
                }
            }
            local_18g = 0;
            local_14e = 0;
            while (local_18g <= local_Ch) {
                while (local_18g <= local_Ch && !local_10c[local_18g]) {
                    local_18g++;
                }
                if (local_18g < local_Ch) {
                    local_14e++;
                }
                while (local_18g <= local_Ch && local_10c[local_18g]) {
                    local_18g++;
                }
            }
            local_1Cl->f00 = local_14e;
            local_1Cl->f04 = (int *)func_0065FA29(local_14e, 4, "C:\\lib\\src\\token\\token.cpp", 178);
            local_18g = 0;
            local_14e = 0;
            while (local_18g <= local_Ch) {
                while (local_18g <= local_Ch && !local_10c[local_18g]) {
                    local_18g++;
                }
                if (local_18g < local_Ch) {
                    local_1Cl->f04[local_14e] = (int)local_10c + local_18g;
                    local_14e++;
                }
                while (local_18g <= local_Ch && local_10c[local_18g]) {
                    local_18g++;
                }
            }
            if (local_14e == local_1Cl->f00) {
                local_20k = 0;
            }
        }
        if (local_20k) {
            func_006AC62D(local_1Cl);
            local_1Cl = 0;
        }
    }
    return local_1Cl;
}

/* @draft 0x006AC88E ff7 func_006AC88E */
S_006AC677_m1C *func_006AC88E(int arg0, S_00428FFC_mC *arg1)
{
    int local_10m[4];

    func_0067D5E6(0, (int *)(int)local_10m);
    return func_006AC677(arg0, (S_0067D642_8 *)(int)local_10m, arg1);
}

/* @draft 0x006AC8BA ff7 func_006AC8BA */
S_00428FFC_mC *func_006AC8BA(int arg0, S_006AC677_m1C *arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg1 && (arg0 >= 0 && arg0 < arg1->f00)) {
        local_4i = (S_00428FFC_mC *)atoi(arg1->f04[arg0]);
    }
    return local_4i;
}

/* @draft 0x006AC8FA ff7 func_006AC8FA */
float func_006AC8FA(int arg0, S_006AC677_m1C *arg1)
{
    float local_4i;

    local_4i = 0.0f;
    if (arg1 && (arg0 >= 0 && arg0 < arg1->f00)) {
        local_4i = func_006AC605((s8 *)arg1->f04[arg0]);
    }
    return local_4i;
}

/* @draft 0x006AC93A ff7 func_006AC93A */
s8 *func_006AC93A(int arg0, S_006AC677_m1C *arg1)
{
    s8 *local_4i;

    local_4i = (s8 *)D_00DA4364;
    if (arg1 && (arg0 >= 0 && arg0 < arg1->f00)) {
        local_4i = (s8 *)arg1->f04[arg0];
    }
    return local_4i;
}

/* @draft 0x006AC971 ff7 func_006AC971 */
void func_006AC971(int arg0, s8 *arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < arg0; local_4i++) {
        if (arg1[local_4i] == 44) {
            arg1[local_4i] = 0;
        }
    }
}

/* @draft 0x006AC9AC ff7 func_006AC9AC */
void func_006AC9AC(int arg0, s8 *arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < arg0; local_4i++) {
        if (arg1[local_4i] == 44) {
            arg1[local_4i] = 0;
        }
        if (arg1[local_4i] == 61) {
            arg1[local_4i] = 0;
        }
    }
}

/* @draft 0x006AC9FE ff7 func_006AC9FE */
u8 *func_006AC9FE(int arg0, int *arg1, S_00428FFC_mC *arg2)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    s8 *local_10;
    int local_Ci;
    S_006AC677_m1C *local_8h;
    u8 *local_4i;

    local_4i = 0;
    local_8h = func_006AC88E(arg0, arg2);
    if (local_8h) {
        local_1Cj = 0;
        local_24k = 0;
        local_Ci = 0;
        local_14b = 0;
        for (local_20i = 0; local_20i < local_8h->f00; local_20i++) {
            local_10 = func_006AC93A(local_20i, local_8h);
            if (*local_10 == 123) {
                local_Ci = local_20i + 1;
                local_1Cj = 1;
            } else if (local_1Cj) {
                if (*local_10 == 125) {
                    local_14b = local_20i;
                    break;
                }
                if (*local_10 != 44) {
                    local_24k++;
                }
            }
        }
        *arg1 = local_24k;
        local_4i = (u8 *)func_0065FA29(local_24k, 1, "C:\\lib\\src\\token\\token.cpp", 364);
        if (local_4i) {
            local_18e = 0;
            for (local_20i = local_Ci; local_20i < local_14b; local_20i++) {
                local_10 = func_006AC93A(local_20i, local_8h);
                if (*local_10 != 44) {
                    local_4i[local_18e] = func_006AC54B(1, local_10);
                    local_18e++;
                }
            }
        }
        func_006AC62D(local_8h);
    }
    return local_4i;
}
