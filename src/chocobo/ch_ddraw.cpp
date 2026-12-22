#include "game.h"

/* @draft 0x0076F6A0 ff7 func_0076F6A0 */
void func_0076F6A0(S_0040AA70_m8 *arg0)
{
    D_00E65208 = arg0->f74;
    D_00E6520C = arg0->f7C;
    D_00E65210 = arg0->f80;
}

/* @draft 0x0076F6CB ff7 func_0076F6CB */
int func_0076F6CB(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (func_00677761(local_4i)) {
        func_0076F6A0(local_4i);
    }
    return 1;
}

/* @draft 0x0076F6FC ff7 func_0076F6FC */
void func_0076F6FC(void)
{
    S_0040AA70_m8 *local_4i;

    if (D_00E65208) {
        local_4i = func_00675C8B();
        func_00678F0B(local_4i);
        D_00E65208 = 0;
        D_00E6520C = 0;
    }
}

/* @draft 0x0076F735 ff7 func_0076F735 */
int func_0076F735(S_0040AA70_m8 *arg0)
{
    S_0076F735_m4 *local_4i;

    local_4i = (S_0076F735_m4 *)((int)arg0 + 0x79c);
    if (local_4i->f30 == 5 && (local_4i->f34 == 6 && local_4i->f38 == 5)) {
        D_00E651F8 = 0;
    } else {
        D_00E651F8 = 1;
    }
    D_00E651FC = local_4i->f40;
    D_00E65200 = local_4i->f44;
    D_00E65204 = local_4i->f48;
    return 1;
}

/* @draft 0x0076F7A1 ff7 func_0076F7A1 */
int func_0076F7A1(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0066006C(local_4i);
    return 1;
}

/* @draft 0x0076F7C2 ff7 func_0076F7C2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0076F7C2(int *arg0, int *arg1, int *arg2)
{
    int local_70[4];
    int local_60f;
    int unused_5Ca[4];
    int local_4Cb;
    int unused_48h[17];
    int local_4i;

    memset((char *)(int)local_70, 0, 108);
    local_70[0] = 108;
    local_4i = ((Com25_4 *)arg0)->m25(0, (int)local_70, 1, 0);
    if (local_4i) {
        return 0;
    }
    *arg1 = local_4Cb;
    *arg2 = local_60f;
    return !local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0076F81D ff7 func_0076F81D */
int func_0076F81D(int *arg0)
{
    ((Com32_1 *)arg0)->m32(0);
    return 1;
}

/* @draft 0x0076F838 ff7 func_0076F838 */
int func_0076F838(int *arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    int local_8a;
    int *local_4i;

    while (1) {
        local_4i = arg0;
        local_8a = ((Com5_5 *)local_4i)->m5(arg3, arg1, arg2, arg4, arg5);
        switch (local_8a) {
        case 0:
            return 1;
        case -0x7789fe3e:
            break;
        case -0x7789fde4:
            return 1;
        default:
            return 0;
        }
    }
    return 1;
}

/* @draft 0x0076F8AF ff7 func_0076F8AF */
int func_0076F8AF(int *arg0, int arg1, int arg2, S_0076F8AF_14 *arg3, int arg4)
{
    int local_8a;
    int *local_4i;

    while (1) {
        local_4i = arg0;
        local_8a = ((Com7_5 *)local_4i)->m7(arg3->f00, arg3->f04, arg1, arg2, arg4);
        switch (local_8a) {
        case 0:
            return 1;
        case -0x7789fe3e:
            break;
        case -0x7789fde4:
            return 1;
        default:
            return 0;
        }
    }
    return 1;
}

/* @draft 0x0076F92B ff7 func_0076F92B */
void func_0076F92B(int *arg0, int arg1, int arg2)
{
    int local_8a;
    int local_4i;

    local_8a = arg1;
    local_4i = arg1;
    ((Com29_2 *)arg0)->m29(arg2, (int)&local_8a);
}

/* @draft 0x0076F955 ff7 func_0076F955 */
int *func_0076F955(int arg0, int arg1)
{
    int *local_74j;
    int local_70h;
    int local_6Ci;
    int local_68d;
    int local_64b;
    int unused_60j[22];
    int local_8g;
    int local_4i;

    local_70h = 108;
    local_6Ci = 7;
    local_8g = 64;
    local_8g |= 0x800;
    local_64b = arg0;
    local_68d = arg1;
    local_4i = ((Com6_3 *)D_00E65208)->m6((int)&local_70h, (int)&local_74j, 0);
    if (local_4i) {
        return 0;
    }
    func_0076F92B(local_74j, 0, 8);
    return local_74j;
}

/* @draft 0x0076F9C5 ff7 func_0076F9C5 */
S_005F42BB_m4 *func_0076F9C5(int arg0, int arg1)
{
    S_005F42BB_m4 *local_4i;

    local_4i = func_0065F871(arg0 * arg1 * 2, "C:\\FF7\\chocobo\\ch_ddraw.cpp", 228);
    if (!local_4i) {
        return 0;
    }
    return local_4i;
}
