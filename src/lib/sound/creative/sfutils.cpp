#include "game.h"

/* @draft 0x00740FA0 ff7 func_00740FA0 */
int func_00740FA0(void)
{
    int local_4i;

    D_00DD7D5C = LoadLibraryA((int)"SFMAN32.DLL");
    if (!D_00DD7D5C) {
        return 0;
    }
    D_00DD7D74 = (int *)GetProcAddress(D_00DD7D5C, (int)"SFManager");
    if (!D_00DD7D74) {
        FreeLibrary(D_00DD7D5C);
        return 0;
    }
    local_4i = ((int (*)(int, int))*D_00DD7D74)(0x10001, (int)&D_00DD7D6C);
    if (!D_00DD7D6C) {
        FreeLibrary(D_00DD7D5C);
        return 0;
    }
    return 1;
}

/* @draft 0x0074102B ff7 func_0074102B */
u16 func_0074102B(int *arg0, s16 *arg1, int *arg2)
{
    u16 local_4i;

    if (func_00740FA0()) {
        local_4i = func_0074117A(arg0, arg2);
        if (local_4i == 0xffff) {
            return local_4i;
        }
        *arg1 = func_00741906(local_4i);
        func_0074113D(local_4i);
        func_00741435(local_4i);
        func_007410C9(local_4i);
        func_0074156F(local_4i);
        func_00741153(local_4i);
        return local_4i;
    }
    return 0xffff;
}

/* @draft 0x007410C9 ff7 func_007410C9 */
int func_007410C9(s16 arg0)
{
    int local_114;
    int local_110k;
    int unused_10Cd;
    s16 local_108d;
    int local_104c[64];
    int local_4i;

    local_114 = 255;
    local_110k = (int)local_104c;
    local_4i = ((int (*)(s16, int))D_00DD7D6C->f24)(arg0, (int)&local_114);
    D_00DD7D64 = local_108d;
    return local_4i;
}

/* @draft 0x00741117 ff7 func_00741117 */
int func_00741117(s16 arg0)
{
    int local_4i;

    local_4i = ((int (*)(s16, s16))D_00DD7D6C->f28)(arg0, D_00DD7D64);
    return local_4i;
}

/* @draft 0x0074113D ff7 func_0074113D */
int func_0074113D(s16 arg0)
{
    return ((int (*)(s16))D_00DD7D6C->f10)(arg0);
}

/* @draft 0x00741153 ff7 func_00741153 */
void func_00741153(s16 arg0)
{
    ((int (*)(s16))D_00DD7D6C->f14)(arg0);
}

/* @draft 0x00741169 ff7 func_00741169 */
void func_00741169(s16 arg0)
{
    FreeLibrary(D_00DD7D5C);
}

/* @draft 0x0074117A ff7 func_0074117A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
u16 func_0074117A(int *arg0, int *arg1)
{
    s16 local_B4c;
    int local_B0p[2];
    int unused_A8k[23];
    u32 local_4Ch[8];
    u16 local_2Cj;
    int local_28;
    u16 local_24e;
    int local_20b;
    u32 local_1Cf;
    int local_18p;
    u32 local_14a;
    u16 local_10n;
    int local_Cj;
    u8 local_8h;
    int local_4i;

    *(int *)&local_8h = 128;
    local_Cj = 64;
    local_18p = 32;
    local_28 = 0x80000;
    local_4i = ((int (*)(int))D_00DD7D6C->f00)((int)&D_00DD7D60);
    if (!D_00DD7D60) {
        return 0xffff;
    }
    local_1Cf = 0;
    local_2Cj = 0xffff;
    for (local_24e = 0; local_24e < D_00DD7D60; local_24e++) {
        local_4Ch[local_24e] = 0;
        memset((char *)(int)&local_B4c, 0, 102);
        local_B4c = 102;
        ((int (*)(u16, int))D_00DD7D6C->f04)(local_24e, (int)&local_B4c);
        if (!(*(int *)((char *)local_B0p + 2) & 0x40000000)) {
            if (!(*(int *)((char *)local_B0p + 2) & ~0x7fffffff)) {
                if (func_0074113D(local_24e)) {
                    continue;
                }
                ((int (*)(u16, int, int))D_00DD7D6C->f1C)(local_24e, (int)&local_14a, (int)&local_20b);
                if (local_14a > local_1Cf) {
                    local_1Cf = local_14a;
                }
                local_4Ch[local_24e] = local_14a / local_28 & 0xff;
                local_4Ch[local_24e] += local_Cj;
                if (local_4Ch[local_24e] == local_Cj) {
                    local_4Ch[local_24e] = 0;
                }
                func_00741153(local_24e);
            } else {
                local_4Ch[local_24e] = local_8h;
            }
        } else {
            local_4Ch[local_24e] = 0;
        }
    }
    local_10n = D_00DD7D60;
    while (local_10n > 0) {
        local_2Cj = 0;
        local_10n--;
        for (local_24e = 0; local_24e < D_00DD7D60; local_24e++) {
            if (local_4Ch[local_24e] > local_4Ch[local_2Cj]) {
                local_2Cj = local_24e;
            }
        }
        if (func_0074113D(local_2Cj)) {
            local_4Ch[local_2Cj] = 0;
        } else {
            local_10n = 0;
        }
    }
    if (local_18p == local_4Ch[local_2Cj]) {
        *arg1 = 0;
        *arg0 = 0;
    } else {
        *arg1 = 1;
        *arg0 = local_1Cf;
    }
    func_00741153(local_2Cj);
    return local_2Cj;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00741435 ff7 func_00741435 */
int func_00741435(s16 arg0)
{
    S_007415F8_m8 *local_14i;
    u16 local_10d;
    u16 local_Cf;
    S_007415F8_m8 *local_8f;
    int local_4i;

    local_8f = 0;
    for (local_10d = 1; local_10d < 128; local_10d++) {
        local_Cf = local_10d;
        if (((int (*)(s16, int))D_00DD7D6C->f18)(arg0, (int)&local_Cf) != -1 && local_10d == local_Cf) {
            local_14i = (S_007415F8_m8 *)func_0065F871(0x418, "C:\\lib\\src\\sound\\creative\\sfutils.cpp", 313);
            if (!local_14i) {
                local_14i = D_00DD7D78;
                while (local_14i) {
                    func_0065F610((int)local_14i, "C:\\lib\\src\\sound\\creative\\sfutils.cpp", 321);
                    local_14i = local_14i->f414;
                }
                return 0;
            }
            local_14i->f414 = 0;
            local_14i->f00 = local_Cf;
            local_4i = (int)local_14i + 4;
            func_00741839(arg0, local_Cf, local_4i);
            if (!D_00DD7D78) {
                D_00DD7D78 = local_14i;
            }
            if (local_8f) {
                local_8f->f414 = local_14i;
            }
            local_8f = local_14i;
        }
    }
    return 1;
}

/* @draft 0x0074156F ff7 func_0074156F */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0074156F(s16 arg0)
{
    u16 local_Cb;
    int local_8;
    s16 local_4i;

    memset((char *)(int)&local_4i, 0, 4);
    local_4i = 0;
    local_8 = ((int (*)(s16, int))D_00DD7D6C->f38)(arg0, (int)&local_4i);
    if (local_8) {
        return local_8;
    }
    local_Cb = 1;
    while (local_Cb < 128) {
        local_4i = local_Cb;
        local_Cb++;
        local_8 = ((int (*)(s16, int))D_00DD7D6C->f38)(arg0, (int)&local_4i);
        if (local_8) {
            return local_8;
        }
    }
    return local_8;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x007415F8 ff7 func_007415F8 */
int func_007415F8(u16 arg0)
{
    S_007415F8_m8 *local_8a;
    S_007415F8_m8 *local_4i;

    if (!D_00DD7D78) {
        return 0;
    }
    local_8a = D_00DD7D78;
    while (local_8a) {
        if (func_00741674(arg0, local_8a->f00, (int)local_8a + 4)) {
            return 0;
        }
        local_4i = local_8a->f414;
        func_0065F610((int)local_8a, "C:\\lib\\src\\sound\\creative\\sfutils.cpp", 405);
        local_8a = local_4i;
    }
    return 1;
}

/* @draft 0x00741674 ff7 func_00741674 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00741674(int arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int unused_C;
    s16 local_8f;
    s16 local_4i;

    local_14i = 128;
    local_8f = 0;
    local_10d = arg2;
    memset((char *)(int)&local_4i, 0, 4);
    local_4i = arg1;
    return ((int (*)(s16, int, int))D_00DD7D6C->f2C)(arg0, (int)&local_4i, (int)&local_14i);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x007416B6 ff7 func_007416B6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_007416B6(s16 arg0, u16 arg1, s16 arg2, u16 arg3, s16 arg4, int arg5)
{
    s16 local_220n[2];
    s16 local_21Co[2];
    int local_218i;
    int local_214h;
    int unused_210b;
    s16 local_20Cg;
    int local_208b[129];
    int local_4i;

    local_220n[0] = arg1;
    local_220n[1] = arg2;
    local_21Co[0] = arg3;
    local_21Co[1] = arg4;
    local_218i = 516;
    local_20Cg = 0;
    local_214h = (int)local_208b;
    strcpy((char *)local_214h, (char *)arg5);
    local_4i = ((int (*)(s16, int, int, int))D_00DD7D6C->f3C)(arg0, (int)local_220n, (int)local_21Co, (int)&local_218i);
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Loads a sound font bank into the first free slot of a device.
 * HOW: Fills in the file's record and tries slot after slot, 0 to 9, until one takes it.
 * Entry: the device, two more values of which the second is the file's name.
 * Exit: returns 0, or the error of the last try. */
/* @implements 0x00741764 ff7 func_00741764 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00741764(s16 arg0, int arg1, int arg2)
{
    int local_1Ck;
    int local_18f;
    int unused_14p;
    s16 local_10c;
    u16 local_Ch[2];
    s16 local_8g[2];
    int local_4i;

    local_1Ck = 128;
    local_10c = 0;
    local_18f = arg2;
    memset((char *)(int)local_Ch, 0, 4);
    memset((char *)(int)local_8g, 0, 4);
    local_Ch[0] = 0x8000;
    local_8g[0] = 0x8000;
    for (local_Ch[1] = 0; local_Ch[1] < 10; local_Ch[1]++) {
        local_8g[1] = local_Ch[1];
        local_4i = ((int (*)(s16, int, int, int))D_00DD7D6C->f3C)(arg0, (int)local_Ch, (int)local_8g, (int)&local_1Ck);
        if (!local_4i) {
            return local_4i;
        }
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x007417F1 ff7 func_007417F1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_007417F1(s16 arg0, int arg1, int arg2, s16 arg3)
{
    int local_18;
    int local_14g;
    int unused_10o;
    s16 local_Cg;
    s16 local_8g;
    int local_4i;

    local_18 = 128;
    local_Cg = 0;
    local_14g = arg1;
    memset((char *)(int)&local_8g, 0, 4);
    local_8g = arg3;
    local_4i = ((int (*)(s16, int, int))D_00DD7D6C->f2C)(arg0, (int)&local_8g, (int)&local_18);
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00741839 ff7 func_00741839 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00741839(s16 arg0, u16 arg1, int arg2)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    s16 local_4i;

    if (!arg1) {
        return 0;
    }
    memset((char *)(int)&local_18, 0, 14);
    memset((char *)(int)&local_4i, 0, 4);
    local_14g = arg2;
    local_18 = 128;
    local_4i = arg1;
    local_8g = ((int (*)(s16, int, int))D_00DD7D6C->f34)(arg0, (int)&local_4i, (int)&local_18);
    OutputDebugStringA(func_00741B2C(local_8g));
    return local_8g;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x007418AE ff7 func_007418AE */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_007418AE(s16 arg0, int *arg1, int *arg2)
{
    int local_68f;
    int local_64o[2];
    int unused_5Ci[23];

    memset((char *)(int)&local_68f, 0, 102);
    if (*(int *)((char *)local_64o + 2) & ~0x7fffffff) {
        return 0;
    }
    ((int (*)(s16, int, int))D_00DD7D6C->f1C)(arg0, (int)arg1, (int)arg2);
    if (*arg2 == *arg1) {
        return 1;
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* The parts of the sound font manager's and the system's device records that hold the name. */
struct S_00741906_bank {
    char f00[22];
    char f16[80];
};
struct S_00741906_midi {
    char f00[8];
    char f08[44];
};
extern "C" __declspec(dllimport) unsigned int __stdcall midiOutGetNumDevs(void);

/* WHAT IT DOES: Finds the system's MIDI device that is a sound font device.
 * HOW: Asks the sound font manager for the device's name and compares it with the name of each
 * MIDI device of the system.
 * Entry: number of the sound font device.
 * Exit: returns the number of the MIDI device, or 0xffff. */
/* @implements 0x00741906 ff7 func_00741906 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00741906(s16 arg0)
{
    S_00741906_midi midi_caps;
    S_00741906_bank bank_caps;
    u32 device_count;
    u32 device;

    if (((int (*)(s16, int))D_00DD7D6C->f04)(arg0, (int)&bank_caps)) {
        return 0xffff;
    }
    device_count = midiOutGetNumDevs();
    for (device = 0; device < device_count; device++) {
        if (midiOutGetDevCapsA(device, (int)&midi_caps, 52)) {
            return 0xffff;
        }
        if (!strcmp(midi_caps.f08, bank_caps.f16)) {
            return device;
        }
    }
    return 0xffff;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00741A20 ff7 func_00741A20 */
int func_00741A20(void)
{
    u16 local_4i;

    ((int (*)(int))D_00DD7D6C->f00)((int)&local_4i);
    return local_4i;
}

/* @draft 0x00741A3F ff7 func_00741A3F */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00741A3F(s16 arg0)
{
    s16 local_8a[2];
    int local_4i;

    memset((char *)(int)local_8a, 0, 4);
    local_8a[0] = 0x8000;
    local_8a[1] = 0;
    local_4i = ((int (*)(s16, int))D_00DD7D6C->f44)(arg0, (int)local_8a);
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
