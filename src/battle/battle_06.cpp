#include "game.h"

/* @draft 0x00434600 ff7 func_00434600 */
void func_00434600(int arg0, int arg1)
{
    arg0 = func_00432B66(arg0);
    D_0099A1C0[arg0].f04 = 0;
    D_0099C3CA &= ~(1 << arg0);
}

/* @draft 0x0043463E ff7 func_0043463E */
void func_0043463E(int arg0)
{
    func_004373F1(arg0);
}

/* @draft 0x0043464F ff7 func_0043464F */
void func_0043464F(int arg0, int arg1)
{
    if (arg0 < 3) {
        func_004375AA(arg0);
        D_00DABA81[arg0].f19 = 0;
        D_00999F4E &= ~(1 << arg0);
    }
}

/* @draft 0x00434693 ff7 func_00434693 */
void func_00434693(int arg0)
{
    func_004373F1(arg0);
    if (D_0099C3B4 & 1 << arg0) {
        if (D_0099A1C0[arg0].f04 == 0xffff) {
            func_00437390(arg0);
        } else {
            D_0099C3B4 &= ~(1 << arg0);
        }
    }
}

/* @draft 0x004346FF ff7 func_004346FF */
void func_004346FF(int arg0, int arg1)
{
    func_00434600(arg0, arg1);
    func_0043464F(arg0, arg1);
    func_004373F1(arg0);
    D_0099C3B4 &= ~(1 << arg0);
    D_0099C3CC &= ~(1 << arg0);
}

/* @draft 0x00434766 ff7 func_00434766 */
void func_00434766(int arg0, s16 arg1)
{
    func_00433030(10, arg1);
}

/* @draft 0x0043477A ff7 func_0043477A */
void func_0043477A(int arg0, int arg1)
{
    func_00434600(arg0, arg1);
    func_004373F1(arg0);
    D_0099C3B4 &= ~(1 << arg0);
}

/* @draft 0x004347B8 ff7 func_004347B8 */
void func_004347B8(int arg0, int arg1)
{
    func_00431FE7(arg1);
}

/* @draft 0x004347C9 ff7 func_004347C9 */
void func_004347C9(int arg0)
{
    func_004373F1(arg0);
    D_0099C3CC |= 1 << arg0;
    if (D_0099C3B4 & 1 << arg0) {
        func_00432A12(arg0, func_0043737B(arg0), 0, 0);
    }
}

/* @draft 0x0043482C ff7 func_0043482C */
void func_0043482C(int arg0)
{
    D_0099C3CC &= ~(1 << arg0);
}

/* @draft 0x0043484E ff7 func_0043484E */
void func_0043484E(int arg0, int arg1)
{
    if (arg1) {
        func_004346FF(arg0, arg1);
        D_0099C3D2 |= 1 << arg0;
    } else {
        D_0099C3D2 &= ~(1 << arg0);
        if (D_0099C3B4 & 1 << arg0) {
            func_004373F1(arg0);
            func_00432A12(arg0, -1, 0, 0);
        }
    }
}

/* @draft 0x004348D9 ff7 func_004348D9 */
void func_004348D9(int arg0)
{
    u16 local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = 0;
    local_10i = 0xffff;
    for (local_8e = 0; local_8e < 320; local_8e++) {
        if (D_0099DA04[local_8e].f00 != 0xffff && !(D_0099DA04[local_8e].f04 & 1)) {
            local_4i++;
        }
    }
    if (local_4i) {
        local_Cd = D_0099C3D8 % local_4i;
        for (local_8e = 0; local_8e < 320; local_8e++) {
            if (D_0099DA04[local_8e].f00 != 0xffff && (!(D_0099DA04[local_8e].f04 & 1) && (--local_Cd) < 0)) {
                local_10i = func_004349F0(local_8e);
                break;
            }
        }
        if (local_10i != 0xffff) {
            func_004350A9(1, arg0, 2, local_10i);
        }
    }
}

/* @draft 0x004349F0 ff7 func_004349F0 */
s16 func_004349F0(int arg0)
{
    s16 local_4i;

    local_4i = 0xffff;
    if (D_0099DA04[arg0].f02) {
        D_0099DA04[arg0].f02--;
        local_4i = D_0099DA04[arg0].f00;
        if (!D_0099DA04[arg0].f02) {
            D_0099DA04[arg0].f00 = 0xffff;
            D_0099DA04[arg0].f04 = 10;
        }
        D_0099D7C1 = 255;
    }
    return local_4i;
}

/* @draft 0x00434A74 ff7 func_00434A74 */
void func_00434A74(int arg0, u8 arg1)
{
    D_0099A1C0[arg0].f0E |= arg1;
}

/* @draft 0x00434A94 ff7 func_00434A94 */
void func_00434A94(int arg0, int arg1)
{
    func_00437CBE(arg0, arg1);
    D_0099A1C0[arg0].f0E |= 9;
}

/* @draft 0x00434AC3 ff7 func_00434AC3 */
void func_00434AC3(void)
{
    D_0099C3CC &= 0xfc0f;
    D_0099C3D2 &= 0xfc0f;
    D_0099C3B4 &= 0xfc0f;
    D_0099C3CA &= 0xfc0f;
}

/* @draft 0x00434B0E ff7 func_00434B0E */
void func_00434B0E(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (!(D_0099C3CC & 1 << local_4i) && D_0099C3CA & 1 << local_4i) {
            D_0099C3CA &= ~(1 << local_4i);
            D_0099C3B4 |= 1 << local_4i;
        }
    }
}

/* @draft 0x00434B9A ff7 func_00434B9A */
void func_00434B9A(int arg0, int arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < 320; local_4i++) {
        if (D_0099DA04[local_4i].f00 == arg1) {
            if (!(D_0099DA04[local_4i].f04 & 9)) {
                func_004349F0(local_4i);
            }
            break;
        }
    }
}

/* @draft 0x00434BF6 ff7 func_00434BF6 */
void func_00434BF6(void)
{
}

/* @draft 0x00434BFB ff7 func_00434BFB */
void func_00434BFB(int arg0)
{
    int local_Cb;
    s16 local_8;
    S_006EBCC3_10 *local_4i;

    local_8 = D_00999EA4[arg0].f00;
    local_4i = func_004193B2(38);
    local_Cb = func_0041D17A(local_4i, (u16 *)(int)&local_8);
    D_0099C3C6 = local_Cb + 256;
    D_0099C3C8 = 15;
}

/* @draft 0x00434C50 ff7 func_00434C50 */
void func_00434C50(int arg0, int arg1)
{
    func_004350A9(2, arg0, 20, arg1);
    D_0099C78C[arg0].f52 = arg1;
}

/* @draft 0x00434C7A ff7 func_00434C7A */
void func_00434C7A(int arg0, int arg1)
{
    int local_4i;

    local_4i = 1 << D_007AD3F0[arg1];
    D_0099C78C[arg0].f00 &= ~local_4i;
}

/* @draft 0x00434CB6 ff7 func_00434CB6 */
void func_00434CB6(int arg0)
{
    func_004325F7(arg0, 3, 2, 54, 0);
}

/* @draft 0x00434CCF ff7 func_00434CCF */
void func_00434CCF(int arg0)
{
    if (D_0099C78C[arg0].f00 & 0x2000) {
        D_0099C78C[arg0].f00 &= ~0x2000;
        D_0099C78C[arg0].f00 |= 0x4000;
    }
}

/* @draft 0x00434D20 ff7 func_00434D20 */
void func_00434D20(int arg0)
{
    if (D_0099C78C[arg0].f00 & 8) {
        D_0099A1C0[arg0].f16 = 10;
        func_004325F7(arg0, 3, 35, 0, 0);
    }
}

/* @draft 0x00434D59 ff7 func_00434D59 */
void func_00434D59(void)
{
}

/* @draft 0x00434D5E ff7 func_00434D5E */
void func_00434D5E(void)
{
}

/* @draft 0x00434D63 ff7 func_00434D63 */
void func_00434D63(int arg0)
{
    if (arg0 < 3) {
        D_0099A468[arg0].f0A = 0;
        D_0099A468[arg0].f08 = 0;
        func_004350A9(0, arg0, 1, 0);
    }
}

/* @draft 0x00434D9E ff7 func_00434D9E */
void func_00434D9E(int arg0, int arg1)
{
    func_004350A9(0, arg0, 13, arg1);
}

/* @draft 0x00434DB7 ff7 func_00434DB7 */
void func_00434DB7(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        local_Cb = 1 << local_4i;
        if (arg1 & local_Cb) {
            D_0099C75A &= ~local_Cb;
            D_0099C768 &= ~local_Cb;
            D_00DB1818[local_4i] = 255;
            D_00999EA4[local_4i].f00 = 255;
            D_0099C78C[local_4i].f08 = 255;
            D_0099C78C[local_4i].f0C = 255;
            D_0099C78C[local_4i].f00 = 0;
            D_0099C78C[local_4i].f04 = 0;
            D_0099A1C0[local_4i].f06 = 0;
            for (local_8 = 0; local_8 < 16; local_8++) {
                *(u8 *)((char *)D_0099A1C0 + local_4i * 68 + local_8 + 16) = 0;
            }
            for (local_8 = 0; local_8 < 64; local_8++) {
                if (D_0099AF3C[local_8].f02 == local_4i) {
                    D_0099AF3C[local_8].f02 = 255;
                }
            }
            func_00433932(local_4i);
            func_00433082(local_4i);
            func_004350A9(0, local_4i, 2, 0);
        }
    }
}

/* @draft 0x00434F14 ff7 func_00434F14 */
void func_00434F14(int arg0, s16 arg1)
{
    s16 local_4i;

    local_4i = arg1;
    func_005C7CC9(arg0, 83, 1, (u16 *)(int)&local_4i);
}

/* @draft 0x00434F38 ff7 func_00434F38 */
void func_00434F38(int arg0, int arg1)
{
    func_004350A9(0, arg0, 12, arg1);
}

/* @draft 0x00434F51 ff7 func_00434F51 */
void func_00434F51(int arg0)
{
    D_0099A1C0[arg0].f29 |= 0x40;
}

/* @draft 0x00434F71 ff7 func_00434F71 */
void func_00434F71(int arg0, int arg1)
{
    int local_4i;

    local_4i = D_00DAAC7C[arg1].f09;
    func_005C7D5A(arg0, 52, 2, local_4i, 0, 9, D_0099C78C[arg0].f00);
}

/* @draft 0x00434FAF ff7 func_00434FAF */
void func_00434FAF(int arg0, int arg1)
{
    if (arg0 < 3) {
        if (arg1) {
            D_00DABA81[arg0].f11 = D_0099C78C[arg0].f30;
            D_00DABA81[arg0].f15 = D_0099C78C[arg0].f2A;
        } else {
            D_00DABA81[arg0].f11 = D_0099A468[arg0].f12;
            D_00DABA81[arg0].f15 = D_0099A468[arg0].f10;
        }
    }
}

/* @draft 0x00435036 ff7 func_00435036 */
void func_00435036(void)
{
}

/* @draft 0x0043503B ff7 func_0043503B */
void func_0043503B(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        for (local_8a = 0; local_8a < 128; local_8a++) {
            *(u8 *)((char *)D_0099F930 + local_4i * 512 + local_8a * 4) = 255;
        }
        D_0099FF30[local_4i] = 0;
        D_0099FF40[local_4i] = 0;
    }
}

/* @draft 0x004350A9 ff7 func_004350A9 */
void func_004350A9(int arg0, int arg1, int arg2, int arg3)
{
    int local_8a;
    S_004350A9_m4 *local_4i;

    local_8a = D_0099FF40[arg0];
    local_4i = (S_004350A9_m4 *)((int)&D_0099F930[0].f00 + arg0 * 512 + local_8a * 4);
    if (local_4i->f00 == 255) {
        local_4i->f02 = arg3;
        local_4i->f01 = arg2;
        local_4i->f00 = arg1;
        D_0099FF40[arg0] = func_00435113(local_8a);
    }
}

/* @draft 0x00435113 ff7 func_00435113 */
int func_00435113(int arg0)
{
    arg0++;
    arg0 &= 0x7f;
    return arg0;
}

/* @draft 0x0043512D ff7 func_0043512D */
void func_0043512D(int arg0)
{
    int *local_Cb;
    int local_8;
    S_0043512D_m4 *local_4i;

    while (local_8 = D_0099FF30[arg0], local_4i = (S_0043512D_m4 *)((int)&D_0099F930[0].f00 + arg0 * 512 + local_8 * 4), local_4i->f00 != 255) {
        local_Cb = (int *)D_007B8AC0[arg0];
        ((int (*)(int, int))local_Cb[local_4i->f01])(local_4i->f00, local_4i->f02);
        local_4i->f00 = 255;
        D_0099FF30[arg0] = func_00435113(local_8);
    }
}
