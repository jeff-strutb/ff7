#include "game.h"

/* @draft 0x0040A420 ff7 func_0040A420 */
int func_0040A420(void)
{
    return !RegOpenKeyExA(-0x7ffffffe, (int)D_007AC620, 0, 0x20019, (int)&D_00991D9C);
}

/* @draft 0x0040A446 ff7 func_0040A446 */
int func_0040A446(void)
{
    return !RegCloseKey(D_00991D9C);
}

/* @draft 0x0040A45C ff7 func_0040A45C */
int func_0040A45C(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC698, 0, 0x20019, (int)&local_8a)) {
        local_4i = func_0040A89D(local_8a, arg0);
        RegCloseKey(local_8a);
    }
    return local_4i;
}

/* @draft 0x0040A4AC ff7 func_0040A4AC */
int func_0040A4AC(u8 *arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC698, 0, 0x20019, (int)&local_8a)) {
        local_4i = func_0040A7E3(local_8a, arg0);
        RegCloseKey(local_8a);
    } else {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x0040A505 ff7 func_0040A505 */
int func_0040A505(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC6D0, 0, 0x20019, (int)&local_8a)) {
        local_4i = func_0040A949(local_8a, arg0);
        RegCloseKey(local_8a);
    } else {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x0040A55E ff7 func_0040A55E */
int func_0040A55E(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC6D0, 0, 0x20019, (int)&local_8a)) {
        local_4i = func_0040A8F3(local_8a, arg0);
        RegCloseKey(local_8a);
    }
    return local_4i;
}

/* @draft 0x0040A5AE ff7 func_0040A5AE */
int func_0040A5AE(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC698, 0, 0x20019, (int)&local_8a)) {
        local_4i = func_0040A85E(local_8a, arg0);
        RegCloseKey(local_8a);
    } else {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x0040A607 ff7 func_0040A607 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0040A607(int arg0)
{
    if (arg0) {
        return !RegSetValueExA(D_00991D9C, (int)D_007AC678, 0, 1, arg0, strlen((char *)arg0) + 1);
    }
    return !RegDeleteValueA(D_00991D9C, (int)D_007AC678);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0040A659 ff7 func_0040A659 */
int func_0040A659(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC6D0, 0, 0x20019, (int)&local_8a)) {
        local_4i = func_0040A97C(local_8a, arg0);
        RegCloseKey(local_8a);
    } else {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x0040A6B2 ff7 func_0040A6B2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0040A6B2(int arg0)
{
    int local_10Cp;
    int local_108i[64];
    int local_8e;
    int local_4i;

    local_4i = 256;
    local_10Cp = RegQueryValueExA(D_00991D9C, (int)D_007AC678, 0, (int)&local_8e, (int)local_108i, (int)&local_4i);
    if (!local_10Cp) {
        strcpy((char *)arg0, (char *)(int)local_108i);
        return 1;
    }
    arg0 = 0;
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0040A731 ff7 func_0040A731 */
int func_0040A731(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC6D0, 0, 0x20019, (int)&local_8a)) {
        local_4i = func_0040A9A7(local_8a, arg0);
        RegCloseKey(local_8a);
    } else {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x0040A78A ff7 func_0040A78A */
int func_0040A78A(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC6D0, 0, 0x20019, (int)&local_8a)) {
        local_4i = func_0040AA24(local_8a, arg0);
        RegCloseKey(local_8a);
    } else {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x0040A7E3 ff7 func_0040A7E3 */
int func_0040A7E3(int arg0, u8 *arg1)
{
    u32 local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = 1;
    local_4i = 16;
    if (!RegQueryValueExA(arg0, (int)D_007AC660, 0, (int)&local_8e, (int)arg1, (int)&local_4i)) {
        if (arg1 && !local_4i) {
            for (local_10i = 0; local_10i < 16; local_10i++) {
                arg1[local_10i] = 255;
            }
            local_Cd = 0;
        }
    } else {
        local_Cd = 0;
    }
    return local_Cd;
}

/* @draft 0x0040A85E ff7 func_0040A85E */
int func_0040A85E(int arg0, int arg1)
{
    if (arg1) {
        return !RegSetValueExA(arg0, (int)D_007AC660, 0, 3, arg1, 16);
    }
    return !RegDeleteValueA(arg0, (int)D_007AC660);
}

/* @draft 0x0040A89D ff7 func_0040A89D */
int func_0040A89D(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = 4;
    return !RegQueryValueExA(arg0, (int)D_007AC670, 0, (int)&local_8a, arg1, (int)&local_4i);
}

/* @draft 0x0040A8D0 ff7 func_0040A8D0 */
int func_0040A8D0(int arg0, int arg1)
{
    return !RegSetValueExA(arg0, (int)D_007AC670, 0, 4, arg1, 4);
}

/* @draft 0x0040A8F3 ff7 func_0040A8F3 */
int func_0040A8F3(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = 4;
    return !RegQueryValueExA(arg0, (int)D_007AC690, 0, (int)&local_8a, arg1, (int)&local_4i);
}

/* @draft 0x0040A926 ff7 func_0040A926 */
int func_0040A926(int arg0, int arg1)
{
    return !RegSetValueExA(arg0, (int)D_007AC690, 0, 4, arg1, 4);
}

/* @draft 0x0040A949 ff7 func_0040A949 */
int func_0040A949(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = 4;
    return !RegQueryValueExA(arg0, (int)D_007AC650, 0, (int)&local_8a, arg1, (int)&local_4i);
}

/* @draft 0x0040A97C ff7 func_0040A97C */
int func_0040A97C(int arg0, int arg1)
{
    if (!RegSetValueExA(arg0, (int)D_007AC650, 0, 4, arg1, 4)) {
        return 1;
    }
    return 0;
}

/* @draft 0x0040A9A7 ff7 func_0040A9A7 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0040A9A7(int arg0, int arg1)
{
    int local_10Cp;
    int local_108i[64];
    int local_8e;
    int local_4i;

    local_4i = 256;
    local_10Cp = RegQueryValueExA(arg0, (int)D_007AC680, 0, (int)&local_8e, (int)local_108i, (int)&local_4i);
    if (!local_10Cp) {
        strcpy((char *)arg1, (char *)(int)local_108i);
        return 1;
    }
    arg1 = 0;
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0040AA24 ff7 func_0040AA24 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0040AA24(int arg0, int arg1)
{
    if (arg1) {
        return !RegSetValueExA(arg0, (int)D_007AC680, 0, 1, arg1, strlen((char *)arg1) + 1);
    }
    return !RegDeleteValueA(arg0, (int)D_007AC680);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0040AA70 ff7 func_0040AA70 */
int func_0040AA70(void)
{
    S_0040AA70_m8 *local_8a;
    int local_4i;

    local_8a = func_00675C8B();
    if (local_8a->fA60 == 1) {
        if (func_00404D80() == 2) {
            local_4i = 40;
        } else if (local_8a->f30 < 266000000.0) {
            local_4i = 25;
        } else {
            local_4i = 17;
        }
    } else {
        local_4i = 17;
    }
    D_00991DBC = 0;
    D_00991DA0 = 0;
    InitializeCriticalSection((int)D_00991DA4);
    D_00991DA0 = timeSetEvent(local_4i, 17, (int)func_0040AB41, 0, 1);
    return D_00991DA0 != 0;
}

/* @draft 0x0040AB12 ff7 func_0040AB12 */
void func_0040AB12(void)
{
    if (D_00991DA0) {
        timeKillEvent(D_00991DA0);
        D_00991DA0 = 0;
        DeleteCriticalSection((int)D_00991DA4);
    }
}

/* @draft 0x0040AB41 ff7 func_0040AB41 */
void __stdcall func_0040AB41(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    if (func_00675C8B()->fA54) {
    } else {
        EnterCriticalSection((int)D_00991DA4);
        D_00991DBC++;
        if ((!D_00DB2454 && !D_00DB2458) || 0) {
            D_00DB1EA8 += 0x444;
            if (D_00DB1EA8 >> 16) {
                D_00DB1EA0++;
                D_00DB1EA8 &= 0xffff;
            }
            D_00DB1EAC += 0x444;
            if (D_00DB1EAC >> 16) {
                if (!(D_00DB1F23 & 2)) {
                    if (D_00DB1EA4) {
                        D_00DB1EA4--;
                    }
                } else {
                    D_00DB1EA4++;
                }
                D_00DB1EAC &= 0xffff;
            }
        }
        LeaveCriticalSection((int)D_00991DA4);
    }
}

/* @draft 0x0040AC44 ff7 func_0040AC44 */
int func_0040AC44(void)
{
    return D_00991DBC;
}
