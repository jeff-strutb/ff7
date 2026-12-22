#include "game.h"

/* @draft 0x00433480 ff7 func_00433480 */
int func_00433480(int arg0, int arg1, int arg2)
{
    int local_44f;
    int local_40p[8];
    int local_20m[8];

    func_004334F0(arg1, arg2, arg0, (int *)(int)local_40p, 0, 0);
    for (local_44f = 0; local_44f < 8; local_44f++) {
        if (local_40p[local_44f] & arg1) {
            break;
        }
        if (local_20m[local_44f] & arg2) {
            break;
        }
    }
    if (local_44f == 8) {
        local_44f = 3;
    }
    return local_44f;
}

/* @draft 0x004334F0 ff7 func_004334F0 */
void func_004334F0(int arg0, int arg1, int arg2, int *arg3, int arg4, int arg5)
{
    int local_18;
    int local_14g;
    int local_10e;
    u8 *local_Cg;
    S_004334F0_m8 *local_8g;
    int local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        arg3[local_4i] = 0;
        arg3[local_4i + 8] = 0;
    }
    if (arg2 < 3) {
        local_8g = (S_004334F0_m8 *)(arg2 * 0x440 + (int)D_00DABA80);
        arg3[4] = local_8g->f3E;
        arg3[5] = local_8g->f40;
        arg3[6] = local_8g->f42;
    } else if (arg2 >= 4) {
        local_Cg = (u8 *)(D_00999E44[arg2 - 4].f00 * 184 + (int)D_0099A54C);
        for (local_4i = 0; (u32)local_4i < 8; local_4i++) {
            local_14g = local_Cg[local_4i + 40];
            local_10e = local_Cg[local_4i + 48];
            if (local_14g != 255) {
                local_18 = local_14g / 32;
                arg3[(local_10e + local_18 * 8)] |= 1 << local_14g % 32;
            }
        }
    }
    arg3[13] |= func_004344D8(arg2, arg4, arg5);
    if (arg4 && D_0099C78C[arg2].f00 & 0x100000) {
        arg3[6] |= 0x1ff;
        arg3[5] |= 0x7e00;
    }
    arg3[6] |= D_0099C78C[arg2].f26;
    arg3[5] |= D_0099C78C[arg2].f54;
    if (arg3[5] & 0x10 || arg3[13] & 8) {
        arg3[5] |= 0x10;
        arg3[13] |= 8;
    }
    for (local_4i = 0; local_4i < 8; local_4i++) {
        arg3[local_4i] &= arg0;
        arg3[local_4i + 8] &= arg1;
        if (local_4i == 5 && arg3[local_4i + 8] != arg1) {
            arg3[local_4i + 8] = 0;
        }
    }
}

/* @draft 0x00433763 ff7 func_00433763 */
void func_00433763(int arg0, int arg1, int arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    for (local_8 = 0; local_8 < 10; local_8++) {
        D_0099C78C[local_8].f0B = 3;
        if (arg0 & 1 << local_8) {
            local_Cb = func_00433480(local_8, arg1, arg2);
            if (local_Cb != 3) {
                D_0099C78C[local_8].f0B = local_Cb;
                local_4i |= 1 << local_8;
            }
        }
    }
    D_0099C75E = local_4i;
}

/* @draft 0x004337F7 ff7 func_004337F7 */
void func_004337F7(void)
{
    int local_58j;
    int local_54h;
    int local_50f;
    int local_4Cg;
    u16 local_48a;
    int local_44;
    int local_40n[13];
    int local_Ck;
    int unused_8l[2];

    local_48a = 0;
    local_54h = 0;
    local_44 = D_0098E4BC->f44;
    for (local_4Cg = 0; local_4Cg < 3; local_4Cg++) {
        local_54h |= *(int *)((char *)D_0098E4BC + local_4Cg * 4 + 128);
    }
    local_58j = D_0098E4BC->f0C != 4;
    local_50f = D_0098E4BC->f84 & 1 ? 1 : 0;
    func_004334F0(local_44, local_54h, D_0098E4BC->f208, (int *)(int)local_40n, local_58j, local_50f);
    if (D_0098E4BC->f48 && local_Ck) {
        local_Ck = 0;
    }
    for (local_4Cg = 0; local_4Cg < 16; local_4Cg++) {
        if (local_40n[local_4Cg]) {
            local_48a |= 1 << local_4Cg % 8;
        }
    }
    D_0098E4BC->f230 = local_48a;
    if (!(D_0098E4BC->f6C & 0x80)) {
        D_0098E4BC->f230 = 0;
    }
}

/* @draft 0x00433932 ff7 func_00433932 */
void func_00433932(int arg0)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_8f = D_0099C78C[arg0].f00;
    local_Cf = 0;
    local_4i = 0;
    local_10d = 0;
    if (local_8f & ~0x7fffffff) {
        switch (D_0099C3CE) {
        case 0:
        case 3:
            local_8f |= 0x400;
            break;
        case 1:
            local_8f |= 0x2000000;
        }
    }
    if (!(local_8f & 0x401)) {
        local_Cf = D_0099C3AE;
        local_10d = 34;
        if (!(local_8f & 0x200)) {
            local_Cf *= 2;
            local_10d *= 2;
            if (local_8f & 0x100) {
                local_Cf *= 2;
                local_10d *= 2;
            }
        }
    }
    if (arg0 < 3) {
        local_14i = func_005C7E23(arg0, D_0099C78C[arg0].f14, 5);
        local_4i = local_Cf * (local_14i + 50) / D_0099C3B0;
    } else {
        local_4i = local_Cf * D_0099C78C[arg0].f14 / D_0099C3B0;
    }
    if (local_8f & 0x2004004) {
        local_4i = 0;
    }
    D_0099A1C0[arg0].f00 = local_Cf;
    D_0099A1C0[arg0].f02 = local_4i;
    D_0099A1C0[arg0].f0A = local_10d;
}

/* @draft 0x00433AAE ff7 func_00433AAE */
void func_00433AAE(int arg0, int arg1, int arg2)
{
    int local_4i;

    local_4i = func_00434494(arg1);
    if (local_4i >= 0) {
        *(u8 *)((char *)D_0099A1C0 + arg0 * 68 + local_4i + 16) = D_007AD3E0[local_4i];
    }
}

/* @draft 0x00433AE4 ff7 func_00433AE4 */
void func_00433AE4(int arg0, int arg1, int arg2)
{
    int local_4i;

    local_4i = func_00434494(arg1);
    if (local_4i >= 0) {
        *(u8 *)((char *)D_0099A1C0 + arg0 * 68 + local_4i + 16) = 0;
        if (1 << local_4i & 0xd8b) {
            func_005C7D20(arg0);
        }
    }
}

/* @draft 0x00433B31 ff7 func_00433B31 */
void func_00433B31(int arg0, int arg1, int arg2)
{
    func_00433932(arg0);
}

/* @draft 0x00433B42 ff7 func_00433B42 */
void func_00433B42(int arg0, int arg1, int arg2)
{
    u16 local_10i;
    u16 local_Cd;
    int local_8e;
    int local_4i;

    if (arg0 >= 3) {
        D_0099C78C[arg0].f04 &= ~0x18;
    }
    if (arg0 < 3) {
        D_0099A468[arg0].f08 = 0;
        if (D_0099A1C0[arg0].f29 & 8) {
            D_0099A1C0[arg0].f29 &= 0xf7;
            D_0099C78C[arg0].f04 &= ~0x10;
            func_005C7D5A(arg0, 3, 0, 0, 0, 0, 0);
        }
        D_0099C78C[arg0].f30 = D_0099A468[arg0].f12;
        func_004350A9(2, arg0, 24, 0);
    }
    if (arg0 < 3) {
        local_4i = D_0099A468[arg0].f06;
        if (local_4i >= 4) {
            D_0099C78C[local_4i].f00 &= ~0x400000;
        }
    }
    D_0099C78C[arg0].f2C = 0;
    func_00433B31(arg0, arg1, arg2);
    D_0099A1C0[arg0].f06 = 0;
    D_0099B13C[arg0].f00 = 255;
    func_00433082(arg0);
    for (local_8e = 0; local_8e < 16; local_8e++) {
        *(u8 *)((char *)D_0099A1C0 + arg0 * 68 + local_8e + 16) = 0;
    }
    for (local_8e = 0; local_8e < 8; local_8e++) {
        *(u8 *)((char *)D_0099A1C0 + arg0 * 68 + local_8e + 32) = 0;
    }
    if (!(D_0099C3D4 & 1 << arg0)) {
        if (D_0099C78C[arg0].f50) {
            local_Cd = D_0099C78C[arg0].f50;
            D_0099C78C[arg0].f50 = 0;
            D_00DB1E9C += local_Cd;
            func_005C7CC9(10, 84, 1, (u16 *)(int)&local_Cd);
        }
        if (D_0099C78C[arg0].f52 != 0xffff) {
            local_10i = D_0099C78C[arg0].f52;
            D_0099C78C[arg0].f52 = 0xffff;
            func_004350A9(0, D_0098E4BC->f00, 3, local_10i);
            func_005C7CC9(10, 82, 1, (u16 *)(int)&local_10i);
        }
    }
    func_004350A9(0, arg0, 2, 0);
    func_005C7D20(arg0);
    func_005C7F04(arg0, 1);
}

/* @draft 0x00433DFD ff7 func_00433DFD */
void func_00433DFD(int arg0, int arg1, int arg2)
{
    if (!D_0099C78C[arg0].f2C) {
        D_0099C78C[arg0].f2C = D_0099C78C[arg0].f30;
    }
    if (arg0 >= 3) {
        D_0099C78C[arg0].f04 |= 0x18;
    }
    D_0099C78C[arg0].f04 &= ~0x2000;
    D_00999EA4[arg0].f04 = D_0099A1C0[arg0].f2B;
    func_00433B31(arg0, arg1, arg2);
    if (D_0099C78C[arg0].f00 & 0x200000) {
        func_00433AAE(arg0, 21, 1);
    }
    if (D_0099C78C[arg0].f00 & (int)D_00800000) {
        func_004350A9(0, arg0, 8, 0);
    }
    D_0099C3E8 &= ~(1 << arg0);
}

/* @draft 0x00433EFA ff7 func_00433EFA */
void func_00433EFA(int arg0, int arg1, int arg2)
{
    if (!(D_0099C78C[arg0].f00 & 0x2804444)) {
        func_004350A9(0, arg0, 6, 0);
    }
    if (!(D_0099C78C[arg0].f00 & 0x2004404) && (D_0099C3CA & 1 << arg0 && D_0099B13C[arg0].f00 != 255)) {
        func_004324FA((S_004324FA_m4 *)((int)&D_0099B13C[0].f00 + arg0 * 8));
        D_0099B13C[arg0].f00 = 255;
    }
}

/* @draft 0x00433F88 ff7 func_00433F88 */
void func_00433F88(int arg0)
{
    func_004350A9(0, arg0, 8, 0);
}

/* @draft 0x00433F9F ff7 func_00433F9F */
void func_00433F9F(int arg0, int arg1, int arg2)
{
    if (!(D_0099C78C[arg0].f00 & (int)D_00800040)) {
        func_004350A9(0, arg0, 9, 0);
        func_00433EFA(arg0, arg1, arg2);
    }
}

/* @draft 0x00433FE0 ff7 func_00433FE0 */
void func_00433FE0(int arg0, int arg1, int arg2)
{
    func_00433B31(arg0, arg1, arg2);
    func_00433AAE(arg0, arg1, arg2);
    func_004350A9(0, arg0, 4, 0);
    D_0099C78C[arg0].f00 &= ~0x400000;
    if (arg1 == 14) {
        D_0099C78C[arg0].f00 &= ~0x800804c;
    }
}

/* @draft 0x00434061 ff7 func_00434061 */
void func_00434061(int arg0, int arg1, int arg2)
{
    func_00433B31(arg0, arg1, arg2);
    func_00433AE4(arg0, arg1, arg2);
    func_00433EFA(arg0, arg1, arg2);
}

/* @draft 0x004340A2 ff7 func_004340A2 */
void func_004340A2(int arg0)
{
    func_004350A9(2, arg0, 21, 15);
}

/* @draft 0x004340B9 ff7 func_004340B9 */
void func_004340B9(int arg0, int arg1, int arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    local_8 = D_0099C78C[arg0].f30 >> 5;
    local_4i = D_0099C78C[arg0].f00;
    if (local_4i & ~0x7fffffff && D_0099C3CE == 1) {
        local_4i |= 0x8000000;
    }
    if (local_4i & 0x8000) {
        local_Cb += local_8;
    }
    if (local_4i & 0x8000000) {
        local_Cb -= local_8;
    }
    D_0099A1C0[arg0].f06 = local_Cb;
    if (arg2) {
        func_00433AAE(arg0, arg1, arg2);
    } else {
        func_00433AE4(arg0, arg1, arg2);
    }
}

/* @draft 0x0043417D ff7 func_0043417D */
void func_0043417D(int arg0)
{
    D_0099A1C0[arg0].f28 = 3;
}

/* @draft 0x0043418F ff7 func_0043418F */
void func_0043418F(int arg0, int arg1, int arg2)
{
    switch (D_0099C3CE) {
    case 1:
        func_004340B9(arg0, arg1, arg2);
    case 0:
    case 3:
        if (arg2) {
            func_00433FE0(arg0, arg1, arg2);
        } else {
            func_00434061(arg0, arg1, arg2);
        }
    }
    if (D_0099C3CE == 3) {
        D_0099C78C[arg0].f16 = arg2 ? 19 : 0;
    }
}

/* @draft 0x0043421E ff7 func_0043421E */
void func_0043421E(int arg0, int arg1, int arg2)
{
    int local_4i;

    func_004350A9(0, arg0, 10, arg2);
    if (arg2) {
        func_004356E0(arg0);
    } else {
        for (local_4i = 0; local_4i < 3; local_4i++) {
            if (D_0099A468[local_4i].f06 == arg0) {
                D_0099A468[local_4i].f06 = 0;
                func_004350A9(0, local_4i, 6, 0);
            }
        }
        func_005C7D20(arg0);
    }
}

/* @draft 0x004342A6 ff7 func_004342A6 */
void func_004342A6(int arg0)
{
    func_005C7D20(arg0);
}

/* @draft 0x004342B7 ff7 func_004342B7 */
int func_004342B7(void)
{
    int local_2C;
    u8 local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = 0;
    for (local_8h = 0; local_8h < 10; local_8h++) {
        if (D_0099C78C[local_8h].f00 & 1) {
            D_0099C78C[local_8h].f00 &= ~~(D_0099A1C0[local_8h].f34 | ~0x7fffe7fe);
        }
    }
    for (local_8h = 0; local_8h < 10; local_8h++) {
        local_14p = D_0099C78C[local_8h].f00;
        local_10a = D_0099C78C[local_8h].f44;
        local_Cj = 0;
        D_0099C78C[local_8h].f44 = D_0099C78C[local_8h].f00;
        if (D_0099C78C[local_8h].f08 == -1) {
            continue;
        }
        if (local_10a != local_14p) {
            local_20g = 1;
            local_18b = local_10a ^ local_14p;
            for (local_1Ch = 0; local_1Ch < 32; local_1Ch++) {
                if (local_20g & local_18b) {
                    local_24f = local_20g & local_14p ? 1 : 0;
                    if (local_24f) {
                        local_28h = D_007B89C0[local_1Ch];
                    } else {
                        local_28h = D_007B89E0[local_1Ch];
                    }
                    if (local_28h != 255) {
                        local_2C = 1 << local_28h & ~0x6000;
                        if (!(local_Cj & local_2C)) {
                            local_Cj |= local_2C;
                            ((int (*)(int, int, int))D_007B8980[local_28h])(local_8h, local_1Ch, local_24f);
                        }
                    }
                }
                local_20g *= 2;
            }
        }
        if (D_0099C78C[local_8h].f44 != D_0099C78C[local_8h].f00) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x00434494 ff7 func_00434494 */
int func_00434494(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = -1;
    for (local_8a = 0; local_8a < 16; local_8a++) {
        if (D_007AD3F0[local_8a] == arg0) {
            local_4i = local_8a;
        }
    }
    return local_4i;
}

/* @draft 0x004344D8 ff7 func_004344D8 */
int func_004344D8(int arg0, int arg1, int arg2)
{
    int local_4i;

    local_4i = D_0099A1C0[arg0].f34;
    if (D_0099A1C0[arg0].f29 & 8) {
        local_4i |= (int)D_00800840;
    }
    if (arg1) {
        if (D_0099C78C[arg0].f00 & 0x20000000) {
            local_4i |= 0x5fffffff;
        }
        if (D_0099C78C[arg0].f00 & 0x10000000) {
            local_4i |= 1;
        }
    }
    if (D_0099C78C[arg0].f00 & 0x1000000) {
        local_4i |= 0x7fffffff;
    }
    if (local_4i & 0x300) {
        local_4i |= 0x300;
    }
    if (arg0 < 3 && arg2) {
        local_4i &= ~0x1;
    }
    if (D_0099C78C[arg0].f04 & 0x1000) {
        local_4i |= 1;
    }
    if (local_4i & 1) {
        local_4i |= 0x200000;
    }
    if (!(D_0098E4BC->f6C & 0x80)) {
        local_4i = 0;
    }
    return local_4i;
}
