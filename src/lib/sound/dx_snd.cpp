#include "game.h"

/* WHAT IT DOES: Lists the sound devices.
 * HOW: Clears the count and lets the system call back for each device.
 * Entry: address for the start of the list.
 * Exit: returns the count of devices. */
/* @implements 0x007402B0 ff7 func_007402B0 */
int func_007402B0(int *arg0)
{
    *arg0 = (int)&D_00DD7C00[0].f00;
    D_00DD7CF0 = 0;
    func_00740F2D(DirectSoundEnumerateA((int)func_007403D6, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 17);
    return D_00DD7CF0;
}

/* @draft 0x007402E9 ff7 func_007402E9 */
void func_007402E9(void)
{
    int local_4i;

    if (!D_00DD7CF0) {
    } else {
        for (local_4i = 0; local_4i < D_00DD7CF0; local_4i++) {
            if (D_00DD7C00[local_4i].f00) {
                func_0065F610(D_00DD7C00[local_4i].f00, "C:\\lib\\src\\sound\\dx_snd.cpp", 30);
                D_00DD7C00[local_4i].f00 = 0;
            }
            if (D_00DD7C00[local_4i].f04) {
                func_0065F610(D_00DD7C00[local_4i].f04, "C:\\lib\\src\\sound\\dx_snd.cpp", 35);
                D_00DD7C00[local_4i].f04 = 0;
            }
            if (D_00DD7C00[local_4i].f08) {
                func_0065F610(D_00DD7C00[local_4i].f08, "C:\\lib\\src\\sound\\dx_snd.cpp", 40);
                D_00DD7C00[local_4i].f08 = 0;
            }
        }
    }
}

/* WHAT IT DOES: Takes one sound device into the list.
 * HOW: Copies the 16-byte id, if there is one, and the two texts into memory of their own.
 * Entry: the id or 0, the description, the module's name, one value that is not used.
 * Exit: returns 1, so that the listing goes on. */
/* @implements 0x007403D6 ff7 func_007403D6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int __stdcall func_007403D6(int arg0, int arg1, int arg2, int arg3)
{
    D_00DD7C00[D_00DD7CF0].f00 = 0;
    if (arg0) {
        D_00DD7C00[D_00DD7CF0].f00 = (int)func_0065F871(16, "C:\\lib\\src\\sound\\dx_snd.cpp", 51);
        memcpy((char *)D_00DD7C00[D_00DD7CF0].f00, (char *)arg0, 16);
    }
    D_00DD7C00[D_00DD7CF0].f04 = (int)func_0065F871(strlen((char *)arg1) + 1, "C:\\lib\\src\\sound\\dx_snd.cpp", 54);
    if (D_00DD7C00[D_00DD7CF0].f04) {
        strcpy((char *)D_00DD7C00[D_00DD7CF0].f04, (char *)arg1);
    }
    D_00DD7C00[D_00DD7CF0].f08 = (int)func_0065F871(strlen((char *)arg2) + 1, "C:\\lib\\src\\sound\\dx_snd.cpp", 56);
    if (D_00DD7C00[D_00DD7CF0].f08) {
        strcpy((char *)D_00DD7C00[D_00DD7CF0].f08, (char *)arg2);
    }
    D_00DD7CF0++;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts DirectSound.
 * HOW: Makes the object for a device and asks for exclusive use. If that is refused the object
 * is given back.
 * Entry: the window, the device.
 * Exit: returns 1 if it worked, else 0. */
/* @implements 0x0074052B ff7 func_0074052B */
int func_0074052B(int arg0, int arg1)
{
    int local_4i;

    local_4i = 0;
    if (func_00740F2D(DirectSoundCreate(arg1, (int)&D_00DD7D58, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 68)) {
        if (func_00740F2D(((Com6_2 *)D_00DD7D58)->m6(arg0, 3), "C:\\lib\\src\\sound\\dx_snd.cpp", 73)) {
            local_4i = 1;
        } else {
            ((Com2_0 *)D_00DD7D58)->m2();
            D_00DD7D58 = 0;
        }
    } else {
        D_00DD7D58 = 0;
    }
    return local_4i;
}

/* @draft 0x007405BE ff7 func_007405BE */
void func_007405BE(void)
{
    if (D_00DD7D58) {
        ((Com2_0 *)D_00DD7D58)->m2();
        D_00DD7D58 = 0;
    }
}

/* @draft 0x007405E7 ff7 func_007405E7 */
int func_007405E7(void)
{
    D_00DD7CF8 = 96;
    if (D_00DD7D58 && !func_00740F2D(((Com4_1 *)D_00DD7D58)->m4((int)&D_00DD7CF8), "C:\\lib\\src\\sound\\dx_snd.cpp", 108)) {
        return 0;
    }
    return (int)&D_00DD7CF8;
}

/* @draft 0x00740632 ff7 func_00740632 */
int *func_00740632(int arg0)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int *local_4i;

    local_4i = 0;
    if (D_00DD7D58) {
        local_18 = 20;
        local_14g = 1;
        local_10e = 0;
        local_8g = 0;
        local_Cg = 0;
        if (func_00740F2D(((Com3_3 *)D_00DD7D58)->m3((int)&local_18, (int)&local_4i, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 131)) {
            if (arg0) {
                func_00740F2D(((Com14_1 *)local_4i)->m14(arg0), "C:\\lib\\src\\sound\\dx_snd.cpp", 135);
            }
            func_00740F2D(((Com12_3 *)local_4i)->m12(0, 0, 1), "C:\\lib\\src\\sound\\dx_snd.cpp", 139);
        } else {
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x00740700 ff7 func_00740700 */
int *func_00740700(int arg0, int arg1)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int *local_4i;

    local_4i = 0;
    if (D_00DD7D58) {
        local_18 = 20;
        local_14g = 0x100ea;
        local_10e = arg0;
        local_8g = arg1;
        local_Cg = 0;
        if (!func_00740F2D(((Com3_3 *)D_00DD7D58)->m3((int)&local_18, (int)&local_4i, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 165)) {
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x00740777 ff7 func_00740777 */
int *func_00740777(int *arg0)
{
    int *local_4i;

    if (arg0 && (D_00DD7D58 && func_00740F2D(((Com5_2 *)D_00DD7D58)->m5((int)arg0, (int)&local_4i), "C:\\lib\\src\\sound\\dx_snd.cpp", 182))) {
        return local_4i;
    }
    return 0;
}

/* @draft 0x007407C6 ff7 func_007407C6 */
void func_007407C6(int *arg0)
{
    if (arg0) {
        func_00740F2D(((Com2_0 *)arg0)->m2(), "C:\\lib\\src\\sound\\dx_snd.cpp", 196);
    }
}

/* @draft 0x007407F0 ff7 func_007407F0 */
int func_007407F0(int *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
{
    int local_4i;

    if (arg0) {
        local_4i = ((Com11_7 *)arg0)->m11(arg6, arg1, arg2, arg3, arg4, arg5, 0);
        switch (local_4i) {
        case -0x7787ff6a:
            if (func_00740F2D(((Com20_0 *)arg0)->m20(), "C:\\lib\\src\\sound\\dx_snd.cpp", 211)) {
                func_00740F2D(((Com11_7 *)arg0)->m11(arg6, arg1, arg2, arg3, arg4, arg5, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 214);
                return 1;
            }
        case 0:
            return 1;
        }
    }
    return 0;
}

/* @draft 0x007408B0 ff7 func_007408B0 */
void func_007408B0(int *arg0, int arg1, int arg2, int arg3, int arg4)
{
    if (arg0) {
        func_00740F2D(((Com19_4 *)arg0)->m19(arg1, arg2, arg3, arg4), "C:\\lib\\src\\sound\\dx_snd.cpp", 232);
    }
}

/* @draft 0x007408EA ff7 func_007408EA */
void func_007408EA(int *arg0, int arg1)
{
    if (arg0) {
        func_00740F2D(((Com13_1 *)arg0)->m13(arg1), "C:\\lib\\src\\sound\\dx_snd.cpp", 243);
    }
}

/* @draft 0x00740918 ff7 func_00740918 */
int func_00740918(int *arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0) {
        func_00740F2D(((Com4_2 *)arg0)->m4((int)&local_4i, 0), "C:\\lib\\src\\sound\\dx_snd.cpp", 253);
    }
    return local_4i;
}

/* @draft 0x00740955 ff7 func_00740955 */
int func_00740955(int *arg0, int arg1)
{
    int local_4i;

    if (arg0) {
        local_4i = ((Com12_3 *)arg0)->m12(0, 0, arg1);
        switch (local_4i) {
        case -0x7787ff6a:
            func_00740F2D(((Com20_0 *)arg0)->m20(), "C:\\lib\\src\\sound\\dx_snd.cpp", 270);
            return -1;
        case 0:
            return 1;
        }
    }
    return 0;
}

/* @draft 0x007409C0 ff7 func_007409C0 */
void func_007409C0(int *arg0)
{
    if (arg0) {
        func_00740F2D(((Com18_0 *)arg0)->m18(), "C:\\lib\\src\\sound\\dx_snd.cpp", 285);
    }
}

/* @draft 0x007409EA ff7 func_007409EA */
int func_007409EA(int *arg0, int arg1)
{
    if (arg1 < -0x2710 || arg1 > 0x2710) {
        return 0;
    }
    if (arg0) {
        return func_00740F2D(((Com16_1 *)arg0)->m16(arg1), "C:\\lib\\src\\sound\\dx_snd.cpp", 296);
    }
    return 0;
}

/* @draft 0x00740A32 ff7 func_00740A32 */
int func_00740A32(int *arg0, int arg1)
{
    if (arg1 < -0x2710 || arg1 > 0) {
        return 0;
    }
    if (arg0) {
        return func_00740F2D(((Com15_1 *)arg0)->m15(arg1), "C:\\lib\\src\\sound\\dx_snd.cpp", 309);
    }
    return 0;
}

/* @draft 0x00740A77 ff7 func_00740A77 */
int func_00740A77(int *arg0, u32 arg1)
{
    if (arg1 < 100 || arg1 > 0x186a0) {
        return 0;
    }
    if (arg0) {
        return func_00740F2D(((Com17_1 *)arg0)->m17(arg1), "C:\\lib\\src\\sound\\dx_snd.cpp", 322);
    }
    return 0;
}
