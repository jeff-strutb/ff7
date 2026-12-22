#include "game.h"

/* A colour that is copied as a record. */
struct ColorWord {
    int word;
};

/* @draft 0x006A16C0 ff7 func_006A16C0 */
int func_006A16C0(int arg0, S_006A1AEE_m4 *arg1)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    if (arg1) {
        local_4i = 0;
        switch (arg0) {
        case 1:
            local_4i |= 0x100;
            break;
        case 2:
            local_4i |= 0x200;
            break;
        case 4:
            local_4i |= 1;
            break;
        default:
            local_4i |= 4;
            local_4i |= 0x40;
        }
        if (func_006646C9(((Com5_4 *)func_00675C8B()->f74)->m5(local_4i, (int)arg1->f2C, (int)arg1 + 48, 0), "C:\\lib\\src\\graphics\\dx_pal.cpp", 42)) {
            local_8a = 1;
        } else {
            local_8a = 0;
        }
    }
    return local_8a;
}

/* @draft 0x006A1780 ff7 func_006A1780 */
int func_006A1780(S_00428FFC_mC *arg0, int *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg0 && (arg1 && func_006646C9(((Com31_1 *)arg1)->m31((int)arg0->f30), "C:\\lib\\src\\graphics\\dx_pal.cpp", 62))) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x006A17CC ff7 func_006A17CC */
void func_006A17CC(int arg0, int arg1, S_006A17CC_10 *arg2, int arg3, S_006A17CC_18 *arg4)
{
    int local_4i;

    if (arg2 && arg4) {
        for (local_4i = 0; local_4i < arg0; local_4i++) {
            arg4[arg3 + local_4i].f00 = arg2[arg1 + local_4i].f02;
            arg4[arg3 + local_4i].f01 = arg2[arg1 + local_4i].f01;
            arg4[arg3 + local_4i].f02 = arg2[arg1 + local_4i].f00;
            arg4[arg3 + local_4i].f03 = 0;
        }
    }
}

/* @draft 0x006A1858 ff7 func_006A1858 */
void func_006A1858(int arg0, int arg1, S_006A1858_10 *arg2, int arg3, S_006A1858_18 *arg4)
{
    int local_4i;

    if (arg2 && arg4) {
        for (local_4i = 0; local_4i < arg0; local_4i++) {
            arg4[arg3 + local_4i].f08 = (float)arg2[arg1 + local_4i].f02;
            arg4[arg3 + local_4i].f04 = (float)arg2[arg1 + local_4i].f01;
            arg4[arg3 + local_4i].f00 = (float)arg2[arg1 + local_4i].f00;
            arg4[arg3 + local_4i].f0C = (float)arg2[arg1 + local_4i].f03;
        }
    }
}

/* @draft 0x006A192B ff7 func_006A192B */
void func_006A192B(int arg0, int arg1, int *arg2, int arg3, int *arg4)
{
    int local_8a;
    S_0040AA70_m8 *local_4i;

    if (arg2 && arg4) {
        local_4i = func_00675C8B();
        for (local_8a = 0; local_8a < arg0; local_8a++) {
            arg4[(arg3 + local_8a)] = func_006859E1(arg2[(arg1 + local_8a)], local_4i);
        }
    }
}

/* @draft 0x006A198A ff7 func_006A198A */
void func_006A198A(int arg0, int arg1, int arg2, int *arg3, int *arg4, int *arg5)
{
    int local_4i;

    if (arg3 && arg5) {
        for (local_4i = 0; local_4i < arg0; local_4i++) {
            arg5[(arg2 + local_4i)] = arg4[arg3[(arg1 + local_4i)]];
        }
    }
}

/* @draft 0x006A19DA ff7 func_006A19DA */
void func_006A19DA(S_006A1AEE_m4 *arg0)
{
    if (arg0) {
        func_0065F610((int)arg0->f24, "C:\\lib\\src\\graphics\\dx_pal.cpp", 136);
        func_0065F610((int)arg0->f28, "C:\\lib\\src\\graphics\\dx_pal.cpp", 137);
        func_0065F610((int)arg0->f34, "C:\\lib\\src\\graphics\\dx_pal.cpp", 138);
        func_0065F610((int)arg0->f38, "C:\\lib\\src\\graphics\\dx_pal.cpp", 139);
        if (arg0->f14 && arg0->f18) {
            func_0065F610((int)arg0->f18, "C:\\lib\\src\\graphics\\dx_pal.cpp", 143);
        }
        if (arg0->f2C) {
            if (arg0->f30) {
                ((Com2_0 *)arg0->f30)->m2();
                arg0->f30 = 0;
            }
            func_0065F610((int)arg0->f2C, "C:\\lib\\src\\graphics\\dx_pal.cpp", 154);
        }
        func_0065F610(arg0->f3C, "C:\\lib\\src\\graphics\\dx_pal.cpp", 157);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_pal.cpp", 158);
    }
}

/* WHAT IT DOES: creates a palette record with its tables.
 * HOW: The record is cleared and gets the number of colors, of colors for each palette and of
 *      palettes, rounded up. Three tables with an entry for each color, and at least as many as
 *      arg1 bits can name, are always made; the colors themselves are the ones given or a new
 *      empty table. Bit 0 of arg0 adds the colors as floats and bit 1 keeps a copy of the original
 *      colors. The tables are then filled from the colors, and func_006A16C0 makes the palettes of
 *      the device when the driver is number 0.
 * Entry: arg0 the options, arg1 the bits per pixel, arg2 the colors for each palette, arg3 all the
 *      colors, arg4 the colors or 0.
 * Exit: the record, or 0 when something could not be made; what was made is freed then. */
/* @implements 0x006A1AEE ff7 func_006A1AEE */
S_00428FFC_mC *func_006A1AEE(S_00428FFC_mC *arg0, int arg1, int arg2, int arg3, int *arg4)
{
    S_0040AA70_m8 *local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    S_006A1AEE_m4 *local_4i;

    local_Cf = 1;
    local_4i = (S_006A1AEE_m4 *)func_0065FA29(1, 64, "C:\\lib\\src\\graphics\\dx_pal.cpp", 169);
    if (local_4i) {
        local_4i->f00 = arg0;
        local_4i->f08 = arg1;
        local_4i->f04 = arg3;
        local_4i->f10 = arg2;
        local_4i->f0C = arg3 / arg2;
        if (arg3 % arg2) {
            local_4i->f0C++;
        }
        local_8f = arg3;
        if (1 << arg1 > local_8f) {
            local_8f = 1 << arg1;
        }
        local_4i->f2C = func_0065FA29(local_8f, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 190);
        local_4i->f34 = func_0065FA29(local_8f, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 191);
        local_4i->f38 = func_0065FA29(local_8f, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 192);
        if (local_4i->f2C && (local_4i->f34 && local_4i->f38)) {
            if (arg4) {
                local_4i->f18 = arg4;
                local_Cf = 0;
            } else {
                local_4i->f14 = 1;
                local_4i->f18 = (int *)func_0065FA29(arg3, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 203);
                if (local_4i->f18) {
                    local_Cf = 0;
                } else {
                    local_Cf = 1;
                }
            }
            if (!local_Cf && (int)local_4i->f00 & 1) {
                local_4i->f24 = func_0065FA29(arg3, 16, "C:\\lib\\src\\graphics\\dx_pal.cpp", 216);
                if (local_4i->f24) {
                    if (arg4) {
                        func_006A1858(arg3, 0, (S_006A1858_10 *)arg4, 0, (S_006A1858_18 *)local_4i->f24);
                    }
                    local_Cf = 0;
                } else {
                    local_Cf = 1;
                }
            }
            if (!local_Cf && (int)local_4i->f00 & 2) {
                local_4i->f28 = (int *)func_0065FA29(arg3, 4, "C:\\lib\\src\\graphics\\dx_pal.cpp", 234);
                if (local_4i->f28) {
                    if (arg4) {
                        for (local_10d = 0; local_10d < arg3; local_10d++) {
                            ((ColorWord *)local_4i->f28)[local_10d] = ((ColorWord *)arg4)[local_10d];
                        }
                    }
                    local_Cf = 0;
                } else {
                    local_Cf = 1;
                }
            }
            if (!local_Cf) {
                if (arg4) {
                    func_006A17CC(arg3, 0, (S_006A17CC_10 *)arg4, 0, (S_006A17CC_18 *)local_4i->f2C);
                    func_006A192B(arg3, 0, arg4, 0, (int *)local_4i->f34);
                    func_006A1858(arg3, 0, (S_006A1858_10 *)arg4, 0, (S_006A1858_18 *)local_4i->f24);
                }
                local_14i = func_00675C8B();
                if (!local_14i->fA60) {
                    if (func_006A16C0(arg1, local_4i)) {
                    } else {
                        local_Cf = 1;
                    }
                }
            }
        }
    }
    if (local_Cf) {
        func_006A19DA(local_4i);
        local_4i = 0;
    }
    return (S_00428FFC_mC *)local_4i;
}

/* @draft 0x006A1E00 ff7 func_006A1E00 */
int func_006A1E00(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    if (arg3) {
        local_4i = 0;
        if (func_006646C9(((Com6_4 *)arg3->f30)->m6(local_4i, arg2, arg1, *(int *)((char *)arg3 + 44) + arg0 * 4), "C:\\lib\\src\\graphics\\dx_pal.cpp", 305)) {
            local_8a = 1;
        }
    }
    return local_8a;
}

/* @draft 0x006A1E6A ff7 func_006A1E6A */
int func_006A1E6A(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3, S_00428FFC_mC *arg4)
{
    int local_Cb;
    S_0040AA70_m8 *local_8;
    int local_4i;

    local_4i = 0;
    if (arg3 && (arg4 && *(int *)((char *)arg4 + 12))) {
        local_8 = func_00675C8B();
        if (local_8->f984 && local_8->f2E0) {
            ((Com23_2 *)local_8->f2E0)->m23(50, 0);
        }
        if (arg4 && *(int *)((char *)arg4 + 8)) {
            local_Cb = ((Com24_0 *)*(int *)((char *)arg4 + 8))->m24();
            if (local_Cb == -0x7789fe3e) {
                arg4 = func_00687155(arg4);
                if (arg4) {
                    arg3 = arg4->f8C;
                } else {
                    arg3 = 0;
                }
            }
        }
        if (func_006A1E00(arg0, arg1, arg2, arg3) && func_006646C9(((Com4_2 *)*(int *)((char *)arg4 + 12))->m4(arg2, arg1), "C:\\lib\\src\\graphics\\dx_pal.cpp", 356)) {
            if (D_00DA434C && local_8->f984) {
                ((Com23_2 *)local_8->f2E0)->m23(1, (int)arg4->f7C);
            }
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x006A1FBC ff7 func_006A1FBC */
int func_006A1FBC(int arg0, int arg1, S_006A17CC_10 *arg2, int arg3, S_006A1FBC_18 *arg4)
{
    int local_4i;

    local_4i = 0;
    if (arg4) {
        func_006A17CC(arg1, arg0, arg2, arg3, arg4->f2C);
        local_4i = 1;
    }
    return local_4i;
}
