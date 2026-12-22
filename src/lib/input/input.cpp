#include "game.h"

/* WHAT IT DOES: Starts DirectInput and sets up its two devices.
 * HOW: Makes the DirectInput object for the program. Each of the two set-up routines that
 * succeeds is followed by its acquire routine, and the last call's result is kept.
 * Entry: the game object, which holds the program instance.
 * Exit: returns 1, or 0 if DirectInput could not be made. */
/* @implements 0x0041EE10 ff7 func_0041EE10 */
int func_0041EE10(S_0040AA70_m8 *arg0)
{
    if (func_006646C9(DirectInputCreateA((int)arg0->f58, 0x300, (int)&D_0099F584, 0), "C:\\lib\\src\\input\\input.cpp", 15)) {
        if (func_0041F30C(arg0)) {
            func_0041F460();
        }
        if (func_0041EEF9(arg0)) {
            func_0041F03E();
        }
        D_0099F570 = func_0041F90E();
        return 1;
    }
    return 0;
}

/* @draft 0x0041EE7E ff7 func_0041EE7E */
void func_0041EE7E(void)
{
    func_0041F4A5();
    func_0041F080();
    if (D_0099F584) {
        ((Com2_0 *)D_0099F584)->m2();
        D_0099F584 = 0;
    }
    if (D_0099F2A0) {
        ((Com2_0 *)D_0099F2A0)->m2();
        D_0099F2A0 = 0;
    }
    if (D_0099F140) {
        ((Com2_0 *)D_0099F140)->m2();
        D_0099F140 = 0;
    }
}

/* @draft 0x0041EEF9 ff7 func_0041EEF9 */
int func_0041EEF9(S_0040AA70_m8 *arg0)
{
    if (!func_006646C9(((Com3_3 *)D_0099F584)->m3((int)D_007AE160, (int)&D_0099F2A0, 0), "C:\\lib\\src\\input\\input.cpp", 58)) {
        return 0;
    }
    if (!func_006646C9(((Com11_1 *)D_0099F2A0)->m11((int)D_007A3910), "C:\\lib\\src\\input\\input.cpp", 60)) {
        return 0;
    }
    if (!func_006646C9(((Com13_2 *)D_0099F2A0)->m13(arg0->f5C, 5), "C:\\lib\\src\\input\\input.cpp", 62)) {
        return 0;
    }
    D_0099F2A4 = 20;
    D_0099F2A8 = 16;
    D_0099F2AC = 0;
    D_0099F2B0 = 0;
    D_0099F2B4 = 64;
    if (!func_006646C9(((Com6_2 *)D_0099F2A0)->m6(1, (int)&D_0099F2A4), "C:\\lib\\src\\input\\input.cpp", 71)) {
        return 0;
    }
    D_0099F2B8 = 44;
    if (!func_006646C9(((Com3_1 *)D_0099F2A0)->m3((int)&D_0099F2B8), "C:\\lib\\src\\input\\input.cpp", 75)) {
        return 0;
    }
    return 1;
}

/* @draft 0x0041F03E ff7 func_0041F03E */
int func_0041F03E(void)
{
    if (D_0099F2A0 && !D_0099F304) {
        D_0099F304 = func_006646C9(((Com7_0 *)D_0099F2A0)->m7(), "C:\\lib\\src\\input\\input.cpp", 84);
    }
    return D_0099F304;
}

/* @draft 0x0041F080 ff7 func_0041F080 */
void func_0041F080(void)
{
    if (D_0099F2A0) {
        ((Com8_0 *)D_0099F2A0)->m8();
    }
    D_0099F304 = 0;
}

/* WHAT IT DOES: Reads the state of one input device, 16 bytes.
 * HOW: Asks the device for its state. If the device was lost, it is acquired again and asked
 * once more.
 * Entry: nothing.
 * Exit: returns the state buffer, or 0 if there is no device or it could not be read. */
/* @implements 0x0041F0A9 ff7 func_0041F0A9 */
P_00999C8C *func_0041F0A9(void)
{
    int local_4i;

    if (D_0099F2A0) {
        local_4i = ((Com9_2 *)D_0099F2A0)->m9(16, (int)D_0099F2F4);
        if (!local_4i) {
            return (P_00999C8C *)D_0099F2F4;
        }
        if (local_4i == -0x7ff8ffe2) {
            D_0099F304 = 0;
            if (func_0041F03E() && func_006646C9(((Com9_2 *)D_0099F2A0)->m9(16, (int)D_0099F2F4), "C:\\lib\\src\\input\\input.cpp", 114)) {
                return (P_00999C8C *)D_0099F2F4;
            }
        }
    }
    return 0;
}

/* @draft 0x0041F133 ff7 func_0041F133 */
S_0041ACBB_m14 *func_0041F133(void)
{
    int local_8a;
    int local_4i;

    local_4i = 1;
    if (D_0099F2A0) {
        local_8a = ((Com10_4 *)D_0099F2A0)->m10(16, (int)D_0099F2E4, (int)&local_4i, 0);
        if (!local_8a || local_8a == 1) {
            D_0099F308 = 0;
            return (S_0041ACBB_m14 *)(local_4i ? D_0099F2E4 : 0);
        }
        if (local_8a == -0x7ff8ffe2) {
            D_0099F304 = 0;
            func_0041F03E();
        }
    }
    return 0;
}

/* @draft 0x0041F1AC ff7 func_0041F1AC */
int func_0041F1AC(void)
{
    int local_8a;
    int local_4i;

    local_4i = -1;
    if (D_0099F2A0) {
        local_8a = ((Com10_4 *)D_0099F2A0)->m10(16, 0, (int)&local_4i, 0);
        D_0099F308 = 0;
        if (!local_8a || local_8a == 1) {
            return local_4i;
        }
        if (local_8a == -0x7ff8ffe2) {
            D_0099F304 = 0;
            func_0041F03E();
        }
    }
    return 0;
}

/* @draft 0x0041F219 ff7 func_0041F219 */
int func_0041F219(void)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    if (D_0099F2A0) {
        if (D_0099F308) {
            return 1;
        }
        local_8a = ((Com10_4 *)D_0099F2A0)->m10(16, 0, (int)&local_4i, 0);
        D_0099F308 = local_8a == 1;
        if (D_0099F308) {
            return 1;
        }
        if (local_8a == -0x7ff8ffe2) {
            D_0099F304 = 0;
            func_0041F03E();
        }
    }
    return 0;
}

/* @draft 0x0041F29A ff7 func_0041F29A */
int func_0041F29A(void)
{
    int local_8a;
    int local_4i;

    local_4i = -1;
    if (D_0099F2A0) {
        local_8a = ((Com10_4 *)D_0099F2A0)->m10(16, 0, (int)&local_4i, 1);
        if (!local_8a) {
            return local_4i;
        }
        if (local_8a == 1) {
            D_0099F308 = 1;
            return local_4i;
        }
        if (local_8a == -0x7ff8ffe2) {
            D_0099F304 = 0;
            func_0041F03E();
        }
    }
    return 0;
}

/* @draft 0x0041F30C ff7 func_0041F30C */
int func_0041F30C(S_0040AA70_m8 *arg0)
{
    if (!func_006646C9(((Com3_3 *)D_0099F584)->m3((int)D_007AE170, (int)&D_0099F140, 0), "C:\\lib\\src\\input\\input.cpp", 230)) {
        return 0;
    }
    if (!func_006646C9(((Com11_1 *)D_0099F140)->m11((int)D_007A4930), "C:\\lib\\src\\input\\input.cpp", 232)) {
        return 0;
    }
    if (!func_006646C9(((Com13_2 *)D_0099F140)->m13(arg0->f5C, 6), "C:\\lib\\src\\input\\input.cpp", 234)) {
        return 0;
    }
    D_0099F144 = 20;
    D_0099F148 = 16;
    D_0099F14C = 0;
    D_0099F150 = 0;
    D_0099F154 = 32;
    if (!func_006646C9(((Com6_2 *)D_0099F140)->m6(1, (int)&D_0099F144), "C:\\lib\\src\\input\\input.cpp", 243)) {
        return 0;
    }
    D_0099F158 = 44;
    if (!func_006646C9(((Com3_1 *)D_0099F140)->m3((int)&D_0099F158), "C:\\lib\\src\\input\\input.cpp", 247)) {
        return 0;
    }
    return 1;
}

/* @draft 0x0041F460 ff7 func_0041F460 */
int func_0041F460(void)
{
    if (D_0099F140 && !D_0099F294) {
        D_0099F294 = func_006646C9(((Com7_0 *)D_0099F140)->m7(), "C:\\lib\\src\\input\\input.cpp", 256);
    }
    return D_0099F294;
}

/* @draft 0x0041F4A5 ff7 func_0041F4A5 */
void func_0041F4A5(void)
{
    if (D_0099F140) {
        ((Com8_0 *)D_0099F140)->m8();
    }
    D_0099F294 = 0;
}

/* WHAT IT DOES: Reads the state of all 256 keys.
 * HOW: Asks the keyboard for its state. If the device was lost, it is acquired again and asked
 * once more.
 * Entry: nothing.
 * Exit: returns the state buffer, or 0 if there is no device or it could not be read. */
/* @implements 0x0041F4CE ff7 func_0041F4CE */
u8 *func_0041F4CE(void)
{
    int local_4i;

    if (D_0099F140) {
        local_4i = ((Com9_2 *)D_0099F140)->m9(256, (int)D_0099F194);
        if (!local_4i) {
            return (u8 *)D_0099F194;
        }
        if (local_4i == -0x7ff8ffe2) {
            D_0099F294 = 0;
            if (func_0041F460() && func_006646C9(((Com9_2 *)D_0099F140)->m9(256, (int)D_0099F194), "C:\\lib\\src\\input\\input.cpp", 297)) {
                return (u8 *)D_0099F194;
            }
        }
    }
    return 0;
}

/* @draft 0x0041F565 ff7 func_0041F565 */
S_0070E8D0_m14 *func_0041F565(void)
{
    int local_8a;
    int local_4i;

    local_4i = 1;
    if (D_0099F140) {
        local_8a = ((Com10_4 *)D_0099F140)->m10(16, (int)D_0099F184, (int)&local_4i, 0);
        if (!local_8a || local_8a == 1) {
            if (!local_4i) {
                return 0;
            }
            D_0099F298 = 0;
            return (S_0070E8D0_m14 *)(local_4i ? D_0099F184 : 0);
        }
        if (local_8a == -0x7ff8ffe2) {
            D_0099F294 = 0;
            func_0041F460();
        }
    }
    return 0;
}

/* @draft 0x0041F5E8 ff7 func_0041F5E8 */
int func_0041F5E8(void)
{
    int local_8a;
    int local_4i;

    local_4i = -1;
    if (D_0099F140) {
        local_8a = ((Com10_4 *)D_0099F140)->m10(16, 0, (int)&local_4i, 0);
        D_0099F298 = 0;
        if (!local_8a || local_8a == 1) {
            return local_4i;
        }
        if (local_8a == -0x7ff8ffe2) {
            D_0099F294 = 0;
            func_0041F460();
        }
    }
    return 0;
}

/* @draft 0x0041F655 ff7 func_0041F655 */
int func_0041F655(void)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    if (D_0099F140) {
        if (D_0099F298) {
            return 1;
        }
        local_8a = ((Com10_4 *)D_0099F140)->m10(16, 0, (int)&local_4i, 0);
        D_0099F298 = local_8a == 1;
        if (D_0099F298) {
            return 1;
        }
        if (local_8a == -0x7ff8ffe2) {
            D_0099F294 = 0;
            func_0041F460();
        }
    }
    return 0;
}

/* @draft 0x0041F6D6 ff7 func_0041F6D6 */
int func_0041F6D6(void)
{
    int local_8a;
    int local_4i;

    local_4i = -1;
    if (D_0099F140) {
        local_8a = ((Com10_4 *)D_0099F140)->m10(16, 0, (int)&local_4i, 1);
        if (!local_8a) {
            return local_4i;
        }
        if (local_8a == 1) {
            D_0099F298 = 1;
            return local_4i;
        }
        if (local_8a == -0x7ff8ffe2) {
            D_0099F294 = 0;
            func_0041F460();
        }
    }
    return 0;
}

/* @draft 0x0041F748 ff7 func_0041F748 */
P_00999DCC *func_0041F748(void)
{
    S_0041F748_m8 *local_8a;
    int local_4i;

    if (D_0099F570 && (local_8a = (S_0041F748_m8 *)D_0099F4A4, local_8a->f00 = 52, local_8a->f04 = 131, (local_4i = joyGetPosEx(0, (int)local_8a)) == 0)) {
        D_0099F4F0 = local_8a->f20 & 1;
        D_0099F4F4 = local_8a->f20 & 2;
        D_0099F4F8 = local_8a->f20 & 4;
        D_0099F4FC = local_8a->f20 & 8;
        D_0099F500 = local_8a->f20 & 0x10;
        D_0099F504 = local_8a->f20 & 0x20;
        D_0099F508 = local_8a->f20 & 0x40;
        D_0099F50C = local_8a->f20 & 0x80;
        D_0099F510 = local_8a->f20 & 0x100;
        D_0099F514 = local_8a->f20 & 0x200;
        D_0099F518 = local_8a->f20 & 0x400;
        D_0099F51C = local_8a->f20 & 0x800;
        D_0099F520 = local_8a->f20 & 0x1000;
        D_0099F524 = local_8a->f20 & 0x2000;
        D_0099F528 = local_8a->f20 & 0x4000;
        D_0099F52C = local_8a->f20 & 0x8000;
        D_0099F4D8 = local_8a->f08;
        D_0099F4DC = local_8a->f0C;
        D_0099F4E0 = D_0099F4DC < D_0099F57C;
        D_0099F4E4 = D_0099F4DC > D_0099F580;
        D_0099F4E8 = D_0099F4D8 < D_0099F574;
        D_0099F4EC = D_0099F4D8 > D_0099F580;
        return (P_00999DCC *)&D_0099F4D8;
    }
    return 0;
}

/* @draft 0x0041F90E ff7 func_0041F90E */
int func_0041F90E(void)
{
    int local_4i;

    local_4i = joyGetDevCapsA(0, (int)D_0099F310, 404);
    if (!local_4i) {
        D_0099F574 = (int)((float)(u32)D_0099F338 * 0.35);
        D_0099F578 = (int)((float)(u32)D_0099F338 * 0.65);
        D_0099F57C = (int)((float)(u32)D_0099F340 * 0.35);
        D_0099F580 = (int)((float)(u32)D_0099F340 * 0.65);
        return 1;
    }
    return 0;
}
