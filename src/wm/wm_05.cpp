#include "game.h"

/* @draft 0x0075EA90 ff7 func_0075EA90 */
void func_0075EA90(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 43; local_4i++) {
        D_00E2C6E0[local_4i] = 255;
        D_00E2BEA8[local_4i] = 0;
    }
    D_00E2BE98 = 0;
    D_00E2BEA0 = 0;
    D_00E2C6DC = 0;
    D_00E2BE90 = D_00E2C6DC;
    D_00E2C710 = D_00E2BE90;
    D_00E2BEA4 = 0;
    D_00E2C6D8 = 0;
    D_00E2C714 = D_00E2C6D8;
    D_00E2BE94 = D_00E2C714;
    D_00E2BE9C = D_00E2BE94;
    D_00E2C70C = 0;
}

/* @draft 0x0075EB3A ff7 func_0075EB3A */
void func_0075EB3A(void)
{
    int local_4i;

    if (D_00E2C6DC) {
        D_00E2C6DC = 0;
        D_00E2C6D8 = 3;
        for (local_4i = 0; local_4i < 43; local_4i++) {
            D_00E2BEA8[local_4i] = 0;
        }
        for (local_4i = 32; local_4i < 43; local_4i++) {
            D_00E2C6E0[local_4i] = 255;
        }
    }
}

/* @draft 0x0075EBA7 ff7 func_0075EBA7 */
void func_0075EBA7(void)
{
    if (D_00E2C6DC && !func_00757326()) {
        func_0075EB3A();
    }
    if (D_00E2C6D8) {
        D_00E2C6D8--;
        if (!D_00E2C6D8) {
            func_00746944();
        }
    }
}

/* @draft 0x0075EBE7 ff7 func_0075EBE7 */
S_0075426A_8 *func_0075EBE7(s16 arg0)
{
    int local_8a;
    int local_4i;

    if (arg0 < 0 || arg0 >= 43) {
        arg0 = 0;
    }
    if (D_00E2C6E0[arg0] < 0) {
        if (arg0 < 3) {
            func_0075ECE6(arg0);
        } else if (arg0 < 32) {
            return 0;
        }
    }
    if (arg0 < 3) {
        return (S_0075426A_8 *)(D_00E2C710 ? D_00E1DA18 : 0);
    }
    if (arg0 < 32) {
        return (S_0075426A_8 *)(D_00E2BE90 ? (D_00E2C6E0[arg0] - 1) * 184 + (int)D_00E1DDF0 : 0);
    }
    if (D_00E2C6DC) {
        local_4i = D_00E2C6E0[arg0] - 13;
        if (!D_00E2BEA8[arg0]) {
            local_8a = D_00E2BE98->f10 + local_4i * 36;
            D_00E2BEA8[arg0] = 1;
        }
        return 0;
    }
    return 0;
}

/* @draft 0x0075ECE6 ff7 func_0075ECE6 */
void func_0075ECE6(s16 arg0)
{
    if (!D_00E2BE94 && func_00749A89(2)) {
        D_00E2C710 = 0;
        func_0074FC15(arg0);
        D_00E2BE94 = 1;
    }
    D_00E2C714 = arg0;
    func_0075ED32();
}

/* @draft 0x0075ED32 ff7 func_0075ED32 */
void func_0075ED32(void)
{
    if (D_00E2BE94) {
        D_00E2BE94 = 0;
        func_00749B1E(2);
        func_0075ED59();
    }
}

/* @draft 0x0075ED59 ff7 func_0075ED59 */
void func_0075ED59(void)
{
    D_00E2C710 = 1;
    D_00E2C6E2 = 255;
    D_00E2C6E1 = D_00E2C6E2;
    D_00E2C6E0[0] = D_00E2C6E1;
    D_00E2C6E0[D_00E2C714] = 0;
}

/* @draft 0x0075ED92 ff7 func_0075ED92 */
void func_0075ED92(s16 arg0)
{
    D_00E2BE9C = arg0;
    func_0075EDA5();
}

/* @draft 0x0075EDA5 ff7 func_0075EDA5 */
void func_0075EDA5(void)
{
    int local_4i;

    for (local_4i = 3; local_4i < 32; local_4i++) {
        D_00E2C6E0[local_4i] = *(u8 *)((char *)D_0095F5D0 + D_00E2BE9C * 32 + local_4i);
    }
    D_00E2BE90 = 1;
}

/* @draft 0x0075EDED ff7 func_0075EDED */
void func_0075EDED(void)
{
    D_00E2BE94 = 0;
}

/* @draft 0x0075EDFC ff7 func_0075EDFC */
void func_0075EDFC(int arg0)
{
    D_00E2C70C = arg0;
}

/* @draft 0x0075EE09 ff7 func_0075EE09 */
int func_0075EE09(void)
{
    return D_00E2C70C;
}
