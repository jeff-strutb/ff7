#include "game.h"

/* @draft 0x00750E30 ff7 func_00750E30 */
void func_00750E30(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 31; local_4i++) {
        D_00E26C48[local_4i].f00 = (local_4i + 1) * 84 + (int)&D_00E26C48[0].f00;
    }
    D_00E26C48[local_4i].f00 = 0;
    D_00E26C28 = (S_00751AA3_m4 *)&D_00E26C48[0].f00;
    D_00E1EBF4 = 0;
    D_00E26C38 = D_00E1EBF4;
    D_00E26C30 = D_00E26C38;
    D_00E26BF8 = 0;
    for (local_4i = 0; local_4i < 2; local_4i++) {
        D_00E26C22[local_4i].f00 = 0;
    }
}

/* @draft 0x00750ED8 ff7 func_00750ED8 */
void func_00750ED8(S_007575DD_m4 *arg0, int arg1)
{
    int local_64i;
    int local_60j;
    int local_5Cj;
    s16 local_58[2];
    s16 local_54h[2];
    s16 local_50e[2];
    s16 local_4Ch[2];
    s16 local_48f[4];
    int local_40[2];
    s16 local_38c;
    s16 local_34e;
    s16 local_30b;
    int unused_2C;
    s16 local_28c;
    s16 local_24p;
    s16 local_20a;
    int local_1Cd;
    int local_18n;
    s16 local_14o;
    int local_10o;
    s16 local_Ck;
    int local_8i;
    int local_4i;

    local_8i = arg0->f4A & 0x1f;
    *(int *)&local_Ck = arg0->f3C + arg0->f3E;
    D_00E1E7E8 = local_Ck;
    *(Block16 *)&D_00E1E7C8 = *(Block16 *)((char *)arg0 + 28);
    D_00E1E7DC = 0;
    D_00E1E7DA = D_00E1E7DC;
    D_00E1E7D8 = D_00E1E7DA;
    D_00E1E7E4 = 0;
    D_00E1E7E2 = D_00E1E7E4;
    D_00E1E7E0 = D_00E1E7E2;
    if (arg0->f50 == 3) {
        if (arg1 && (func_0075EE09() && func_007436C4() >= 0)) {
            if (arg0->f0C - arg0->f1C > 0) {
                local_5Cj = arg0->f0C - arg0->f1C;
            } else {
                local_5Cj = -(arg0->f0C - arg0->f1C);
            }
            if (arg0->f14 - arg0->f24 > 0) {
                local_60j = arg0->f14 - arg0->f24;
            } else {
                local_60j = -(arg0->f14 - arg0->f24);
            }
            if (local_5Cj + local_60j > 100) {
                local_18n = D_00E26BF8 % 3;
                local_1Cd = D_00E26BF8 % 6;
                local_10o = func_007434D9();
                *(int *)&local_14o = *(int *)&local_Ck + local_10o * 4;
                *(Block16 *)&D_00E1E7C8 = *(Block16 *)((char *)arg0 + 12);
                D_00E1E7E0 = 300;
                D_00E1E7E2 = 400 - (local_10o >= 0 ? local_10o : 0);
                D_00E1E7E4 = 0xffa6;
                func_00751AA3(local_14o, 0, (local_10o * 4 < 200 ? 36 : 39) + local_18n, 0);
                func_00751AA3(local_14o, 0, local_1Cd + 50, 0);
                D_00E1E7E0 = 0xfed4;
                D_00E1E7E2 = (local_10o <= 0 ? local_10o : 0) + 400;
                func_00751AA3(local_14o, 0, (local_10o * 4 > -200 ? 39 : 36) + local_18n, 0);
                func_00751AA3(local_14o, 0, local_1Cd + 50, 0);
                D_00E1E7E0 = 0;
                D_00E1E7E2 = 300;
                D_00E1E7E4 = 0xfed4;
                func_00751AA3(local_14o, 0, local_18n + 42, 0);
                func_00751AA3(local_14o, 0, local_1Cd + 50, 0);
            }
        }
        if (local_8i >= 3 && (local_8i <= 7 && (arg0->f10 < arg0->f42 + 1000 && !(arg0->f53 % 3)))) {
            D_00E1E7E4 = 0;
            D_00E1E7E2 = D_00E1E7E4;
            D_00E1E7E0 = D_00E1E7E2;
            D_00E1E7D8 = arg0->f0C - arg0->f1C >> 1;
            D_00E1E7DA = 50;
            D_00E1E7DC = arg0->f14 - arg0->f24 >> 1;
            if (D_00E1E7D8 > 0) {
                local_64i = D_00E1E7D8;
            } else {
                local_64i = -D_00E1E7D8;
            }
            if (local_64i + (D_00E1E7DC > 0 ? D_00E1E7DC : -D_00E1E7DC) > 25) {
                D_00E1E7C8 -= D_00E1E7D8 * 4;
                D_00E1E7CC = arg0->f42;
                D_00E1E7D0 -= D_00E1E7DC * 4;
                func_00751AA3(0, 0x700, 0, 0);
                func_00751AA3(0, 0x900, 1, 0);
            }
        }
    } else {
        if (arg1 && (func_00757ADA(arg0->f50) && ((arg0->f53 == 2 || arg0->f53 == 14) && 0x1110701 >> local_8i & 1))) {
            D_00E1E7D8 = arg0->f0C - arg0->f1C;
            D_00E1E7DA = 100;
            D_00E1E7DC = arg0->f14 - arg0->f24;
            D_00E1E7C8 -= D_00E1E7D8;
            D_00E1E7CC += 100;
            D_00E1E7D0 -= D_00E1E7DC;
            func_00751AA3(0, 0x800, (local_8i != 10) + 5, 50);
        } else {
            if (local_8i == 10 && (func_007434F0() != 3 && arg1)) {
                if (func_007579B5(7, arg0->f50) && (arg0->f53 == 1 || arg0->f53 == 8)) {
                    D_00E1E7E4 = 40;
                    func_00751AA3((arg0->f53 >> 3 ? 0x400 : 0xc00) + *(int *)&local_Ck, 0, arg0->f53 >> 3 ? 2 : 3, 0);
                } else {
                    if (func_00757ADA(arg0->f50) && (arg0->f53 == 1 || arg0->f53 == 13)) {
                        D_00E1E7E4 = 120;
                        func_00751AA3((arg0->f53 >> 3 ? 0xc00 : 0x400) + *(int *)&local_Ck, 0, 4, 0);
                    }
                }
            } else {
                if (func_007579B5(7, arg0->f50) && (((local_8i & 0xf) == 8 || local_8i == 28) && (arg0->f53 == 1 || arg0->f53 == 8))) {
                    D_00E1E7D8 = 0;
                    D_00E1E7DA = 20;
                    D_00E1E7DC = 0;
                    func_00751AA3(0, 0, 8, 0);
                } else {
                    if (func_007579B5(32, arg0->f50) && !func_00758198()) {
                        if (arg1 && !(arg0->f53 % 3)) {
                            D_00E1E7E0 = 400;
                            func_00751AA3(local_Ck, 0, 9, 0);
                            D_00E1E7E0 = 0xfe0c;
                            func_00751AA3(local_Ck, 0, 9, 0);
                        }
                    } else {
                        if (arg1 && ((func_007579B5(7, arg0->f50) || func_00757ADA(arg0->f50)) && ((local_8i == 1 || local_8i == 25) && !(arg0->f53 % 3)))) {
                            D_00E1E7CC += 300;
                            func_00751AA3(local_Ck, 0, 10, 0);
                        } else {
                            if (func_007579B5(7, arg0->f50) && local_8i == 7) {
                                if (arg1 && (arg0->f53 == 1 || arg0->f53 == 8)) {
                                    D_00E1E7D8 = arg0->f0C - arg0->f1C;
                                    D_00E1E7DC = arg0->f14 - arg0->f24;
                                    func_00751AA3(0, 0x800, 12, 0);
                                }
                            } else {
                                if (arg1 && (func_00757ADA(arg0->f50) && (local_8i >= 3 && (local_8i <= 7 && (arg0->f53 == 1 || arg0->f53 == 13))))) {
                                    D_00E1E7E4 = 0xff9c;
                                    func_00751AA3(local_Ck, 0, 13, 0);
                                } else if (arg1 && arg0->f50 == 6) {
                                    if ((local_8i == 1 || local_8i == 25) && !(arg0->f53 % 3)) {
                                        D_00E1E7CC += 300;
                                        func_00751AA3(0, 0, 14, 0);
                                    } else if (!(arg0->f53 % 3)) {
                                        local_28c = (local_8i != 4) + 15;
                                        D_00E1E7DA = 20;
                                        D_00E1E7E2 = 100;
                                        D_00E1E7E4 = 0xfed4;
                                        D_00E1E7E0 = 150;
                                        *(int *)((char *)local_40 + 2) = 0;
                                        *(int *)((char *)local_48f + 6) = *(int *)((char *)local_40 + 2);
                                        *(int *)((char *)local_48f + 2) = *(int *)((char *)local_48f + 6);
                                        func_006631C7((S_00660E0B_8 *)(int)local_58);
                                        local_48f[0] = 0x1000;
                                        local_50e[0] = local_48f[0];
                                        local_58[0] = local_50e[0];
                                        local_4Ch[1] = 0;
                                        local_4Ch[0] = local_4Ch[1];
                                        local_50e[1] = local_4Ch[0];
                                        local_54h[1] = local_50e[1];
                                        local_54h[0] = local_54h[1];
                                        local_58[1] = local_54h[0];
                                        func_007592DD((S_007592DD_8 *)(int)&local_24p);
                                        func_0066217C(*(int *)&local_Ck, (S_005D2B8F_C *)(int)local_58);
                                        func_0066206B(local_24p, (S_005D2B8F_C *)(int)local_58);
                                        func_0066228D(local_20a, (S_005D2B8F_C *)(int)local_58);
                                        func_00663133((S_00663133_8 *)(int)local_58);
                                        func_0066298C((P_009E5084 *)&D_00E1E7E0, (P_00A21A58 *)(int)&local_38c, (int *)(int)&local_4i);
                                        D_00E1E7E0 = local_38c;
                                        D_00E1E7E2 = local_34e;
                                        D_00E1E7E4 = local_30b;
                                        func_00751AA3(0, 0, local_28c, 10);
                                        func_00663133((S_00663133_8 *)(int)local_58);
                                        D_00E1E7E0 = 0xff6a;
                                        D_00E1E7E2 = 100;
                                        D_00E1E7E4 = 0xfed4;
                                        func_0066298C((P_009E5084 *)&D_00E1E7E0, (P_00A21A58 *)(int)&local_38c, (int *)(int)&local_4i);
                                        D_00E1E7E0 = local_38c;
                                        D_00E1E7E2 = local_34e;
                                        D_00E1E7E4 = local_30b;
                                        func_00751AA3(0, 0, local_28c, 10);
                                    }
                                } else if (arg1 && arg0->f50 == 13) {
                                    if (func_007434F0() == 2 && !(arg0->f53 & 7)) {
                                        D_00E1E7E2 = 200;
                                        D_00E1E7E4 = 0xfe70;
                                        D_00E1E7DA = 50;
                                        func_00751AA3(local_Ck, local_Ck, 17, 0);
                                    } else {
                                        if (!func_007434F0()) {
                                            D_00E1E7E2 = 240;
                                            D_00E1E7E4 = 0xfe0c;
                                            func_00751AA3(local_Ck, 0, (D_00E26BF8 & 3) + 45, 0);
                                        }
                                    }
                                } else if (arg1 && (arg0->f50 == 30 && !(arg0->f53 & 0xf))) {
                                    D_00E1E7E0 = 600;
                                    D_00E1E7E2 = 1000;
                                    D_00E1E7E4 = 0xfe70;
                                    D_00E1E7DA = 50;
                                    func_00751AA3(local_Ck, local_Ck, 17, 0);
                                    D_00E1E7E0 = 0xfda8;
                                    D_00E1E7E2 = 1000;
                                    D_00E1E7E4 = 0xfe70;
                                    D_00E1E7DA = 50;
                                    func_00751AA3(local_Ck, local_Ck, 17, 0);
                                } else if (arg1 && (arg0->f50 == 8 && !(arg0->f53 & 3))) {
                                    D_00E1E7E4 = 0xfd44;
                                    func_00751AA3(local_Ck, 0, 18, 0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Starts one effect picture near a place on the world map.
 * HOW: Takes a record from the free list to the used list, turns two offsets by the given angles, and fills
 *      in the place, the movement, the kind and the colour.
 * Entry: the angle for the place, the angle for the movement, the kind, and a value kept in the record.
 * Exit: nothing; nothing happens when no record is free. */
/* @implements 0x00751AA3 ff7 func_00751AA3 */
void func_00751AA3(s16 arg0, s16 arg1, s16 arg2, u8 arg3)
{
    int local_44j;
    int local_40h;
    int local_3Cl;
    int unused_38p;
    int local_34[4];
    int local_24e[2];
    int local_1Cf[2];
    int local_14p;
    s16 local_10a[2];
    s16 local_Cj;
    int local_8h;
    S_00751AA3_m4 *local_4i;

    local_4i = D_00E26C28;
    if (local_4i) {
        D_00E26C28 = local_4i->f00;
        local_4i->f00 = D_00E26C30;
        D_00E26C30 = local_4i;
        *(int *)((char *)local_1Cf + 2) = 0;
        *(int *)((char *)local_24e + 6) = *(int *)((char *)local_1Cf + 2);
        *(int *)((char *)local_24e + 2) = *(int *)((char *)local_24e + 6);
        func_006631C7((S_00660E0B_8 *)(int)local_34);
        local_Cj = 0;
        local_10a[0] = local_Cj;
        local_10a[1] = arg1;
        func_0066239E((P_00B3F1F0 *)(int)local_10a, (S_00663133_8 *)(int)local_34);
        func_00663133((S_00663133_8 *)(int)local_34);
        func_0066298C((P_009E5084 *)&D_00E1E7D8, (P_00A21A58 *)(int)&local_44j, (int *)(int)&local_14p);
        local_4i->f14 = local_44j;
        local_4i->f16 = local_40h;
        local_4i->f18 = local_3Cl;
        *(Block16 *)((char *)local_4i + 4) = *(Block16 *)&D_00E1E7C8;
        local_10a[1] = arg0;
        func_0066239E((P_00B3F1F0 *)(int)local_10a, (S_00663133_8 *)(int)local_34);
        func_00663133((S_00663133_8 *)(int)local_34);
        func_0066298C((P_009E5084 *)&D_00E1E7E0, (P_00A21A58 *)(int)&local_44j, (int *)(int)&local_14p);
        local_4i->f04 = D_00E1E7C8 + local_44j;
        local_4i->f08 = D_00E1E7CC + local_40h;
        local_4i->f0C = D_00E1E7D0 + local_3Cl;
        local_4i->f1A = D_00E1E7E8 ^ 0x800;
        local_4i->f1F = arg3;
        local_4i->f1C = D_0095EC78[arg2].f00;
        local_4i->f1E = D_0095EC78[arg2].f01;
        local_4i->f1D = D_0095ED68[local_4i->f1C].f00 & ~0x80;
        local_4i->f10 = 0;
        for (local_8h = 0; local_8h < 2; local_8h++) {
            local_4i->f20 = (D_0095ED68[local_4i->f1C].f01 & 0x1c) - 8 ? 128 : 0;
            local_4i->f50 = (D_0095ED68[local_4i->f1C].f01 & 0x1c) - 8 ? 0x80808080 : 0x80000000;
            local_4i->f4C = D_00E1D9EC;
        }
    }
}

/* @draft 0x00751CD5 ff7 func_00751CD5 */
void func_00751CD5(void)
{
    S_00751CD5_m4 *local_4i;

    D_00E1E7D8 = 0;
    D_00E1E7DA = 50;
    D_00E1E7DC = 0;
    D_00E1E7E8 = 0;
    func_00758948((int)&D_00E1E7C8);
    D_00E1E7E4 = 0;
    D_00E1E7E2 = D_00E1E7E4;
    D_00E1E7E0 = D_00E1E7E2;
    func_00751AA3(0, 0, 7, 0);
    local_4i = (S_00751CD5_m4 *)(D_0095EC94 * 12 + (int)&D_0095ED68[0].f00);
    local_4i->f03 = 16;
    local_4i->f02 = 16;
}

/* @draft 0x00751D63 ff7 func_00751D63 */
void func_00751D63(S_007575DD_m4 *arg0, int arg1)
{
    int local_Cb;
    int local_8;
    S_00751D63_m4 *local_4i;

    local_8 = arg0->f3C + arg0->f3E;
    D_00E1E7E8 = arg0->f3C;
    *(Block16 *)&D_00E1E7C8 = *(Block16 *)((char *)arg0 + 28);
    D_00E1E7DC = 0;
    D_00E1E7DA = D_00E1E7DC;
    D_00E1E7D8 = D_00E1E7DA;
    D_00E1E7E4 = 0;
    D_00E1E7E2 = D_00E1E7E4;
    D_00E1E7E0 = D_00E1E7E2;
    switch (arg1) {
    case 20:
    case 21:
    case 22:
        D_00E1E7E2 = func_0074344E() ? 300 : 600;
        D_00E1E7E4 = 0xff38;
        func_00751AA3(arg0->f3C, 0, arg1, 0);
        break;
    case 23:
        D_00E1E7E2 = func_0074344E() ? 300 : 600;
        D_00E1E7E4 = 0xff38;
        D_00E1E7DA = 50;
        func_00751AA3(arg0->f3C, 0, arg1, 0);
        break;
    case 1:
        D_00E1E7E8 = 0;
        D_00E1E7E4 = 500;
        D_00E1E7DC = 30;
        func_00751AA3(0, 0, 28, 0);
        D_00E1E7E4 = 0xfe0c;
        D_00E1E7DC = 0xffe2;
        func_00751AA3(0, 0, 32, 0);
        D_00E1E7E4 = 353;
        D_00E1E7DC = 21;
        D_00E1E7E0 = 353;
        D_00E1E7D8 = 21;
        func_00751AA3(0, 0, 35, 0);
        D_00E1E7E0 = 0xfe9f;
        D_00E1E7D8 = 0xffeb;
        func_00751AA3(0, 0, 29, 0);
        D_00E1E7E4 = 0xfe9f;
        D_00E1E7DC = 0xffeb;
        func_00751AA3(0, 0, 31, 0);
        D_00E1E7E0 = 353;
        D_00E1E7D8 = 21;
        func_00751AA3(0, 0, 33, 0);
        D_00E1E7E4 = 0;
        D_00E1E7DC = 0;
        D_00E1E7E0 = 500;
        D_00E1E7D8 = 30;
        func_00751AA3(0, 0, 34, 0);
        D_00E1E7E0 = 0xfe0c;
        D_00E1E7D8 = 0xffe2;
        func_00751AA3(0, 0, 30, 0);
        break;
    case 2:
        local_Cb = func_00749DA8() * 16;
        D_00E1E7D8 = func_00661FBD(local_Cb) >> 6;
        D_00E1E7DA = 120;
        D_00E1E7E4 = 500;
        func_00751AA3(local_Cb, 0, 49, 20);
        break;
    case 3:
        D_00E1E7E2 = 300;
        D_00E1E7E4 = 0xfc18;
        D_00E1E7DA = 20;
        D_00E1E7DC = 0xfff6;
        func_00751AA3(arg0->f3C, arg0->f3C + func_00749DA8() * 8 + (-0x400), 56, 1);
        break;
    case 4:
        D_00E1E7E0 = 30;
        D_00E1E7E2 = 400;
        D_00E1E7E4 = 500;
        func_00751AA3(arg0->f3C, 0, 57, 0);
        local_4i = (S_00751D63_m4 *)(D_0095ED5C * 12 + (int)&D_0095ED68[0].f00);
        local_4i->f03 = 11;
        local_4i->f02 = 11;
        break;
    case 5:
        D_00E1E7E0 = 30;
        D_00E1E7E2 = 400;
        D_00E1E7E4 = 500;
        func_00751AA3(arg0->f3C, 0, 58, 0);
        break;
    case 6:
        D_00E1E7DA = 50;
        D_00E1E7E8 = 0;
        func_00751AA3(0, 0, 7, 0);
        local_4i = (S_00751D63_m4 *)(D_0095EC94 * 12 + (int)&D_0095ED68[0].f00);
        local_4i->f03 = 16;
        local_4i->f02 = 16;
    }
}

/* @draft 0x00752195 ff7 func_00752195 */
void func_00752195(int arg0, int arg1, int arg2, int arg3)
{
    S_00752195_m4 *local_4i;

    local_4i = (S_00752195_m4 *)((int)D_00E26C20 + arg0 * 4);
    local_4i->f00 = arg1;
    local_4i->f01 = arg2;
    local_4i->f02 = arg3;
    local_4i->f03 = 0;
}

/* @draft 0x007521CB ff7 func_007521CB */
void func_007521CB(int arg0)
{
    D_00E26C22[arg0].f00 = 0;
}

/* @draft 0x007521DB ff7 func_007521DB */
void func_007521DB(void)
{
    S_007521DB_m4 *local_4i;

    if (D_00E26C38 && D_00E1EBF4) {
        D_00E1EBF4->f00 = D_00E26C28;
        D_00E26C28 = D_00E26C38;
        D_00E1EBF4 = 0;
        D_00E26C38 = D_00E1EBF4;
    }
    func_007522AD();
    func_0075309D();
    for (local_4i = (S_007521DB_m4 *)D_00E26C20; (u32)(int)local_4i < (int)&D_00E26C28; local_4i++) {
        if (local_4i->f02 > 0 && local_4i->f03-- <= 1) {
            if (func_007581F7(local_4i->f00)) {
                local_4i->f03 = local_4i->f02;
                func_00751D63(func_0075790F(), local_4i->f01);
            } else {
                local_4i->f02 = 0;
            }
        }
    }
}

/* @draft 0x007522AD ff7 func_007522AD */
void func_007522AD(void)
{
    int local_90i[8];
    int local_70[8];
    int local_50h;
    int local_4Ch[8];
    int local_2Cj;
    int local_28;
    s16 local_24e[2];
    s16 local_20c;
    s16 local_1Cc[2];
    s16 local_18a;
    int local_14n[2];
    int local_Cj;
    int unused_8k;
    S_00751AA3_m4 *local_4i;

    local_1Cc[0] = 0;
    local_1Cc[1] = -func_00743458();
    local_18a = 0;
    func_00662598((P_009E5084 *)(int)local_1Cc, (S_005D2B8F_C *)(int)local_70);
    local_1Cc[0] = -func_00743586();
    func_00662598((P_009E5084 *)(int)local_1Cc, (S_005D2B8F_C *)(int)local_4Ch);
    func_007465EB((int)local_14n);
    for (local_4i = D_00E26C30; local_4i; local_4i = local_4i->f00) {
        local_28 = local_4i->f04 - local_14n[0];
        local_2Cj = local_4i->f08 - D_00DD7FEC;
        local_50h = local_4i->f0C - local_Cj;
        if (local_28 > -0x7530 && (local_28 < 0x7530 && (local_50h > -0x7530 && local_50h < 0x7530))) {
            local_24e[0] = local_28;
            local_24e[1] = local_2Cj - func_0075914A(local_28, local_50h);
            local_20c = local_50h;
            if (local_4i->f1E) {
                local_18a = 0;
                local_1Cc[0] = local_18a;
                local_1Cc[1] = local_4i->f1A;
                func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_90i);
                func_00663133((S_00663133_8 *)(int)local_90i);
            } else {
                func_00663133((S_00663133_8 *)(int)local_4Ch);
            }
            func_00752433((S_00752433_8 *)((int)local_4i + 36), (S_00752433_C *)(local_4i->f1C * 12 + (int)&D_0095ED68[0].f00), (P_009E5084 *)(int)local_24e, local_4i->f1E);
        }
    }
}

/* WHAT IT DOES: Draws a picture at a place on the world map.
 * HOW: Makes the four corners from the size in the picture's entry, brings them into view space and
 *      projects them. Goes on only when all four are in front of the camera and the depth, the
 *      smallest of the four, is in range. Then writes four finished vertices to the picture's list.
 * Entry: the draw record, the picture's entry, the place, and whether the second side of the picture
 *        runs along z (not 0) or along y (0).
 * Exit: nothing; the draw record is changed. */
/* @implements 0x00752433 ff7 func_00752433 */
void func_00752433(S_00752433_8 *arg0, S_00752433_C *arg1, P_009E5084 *arg2, s16 arg3)
{
    S_00752433_m1D4 *local_1D4e;
    S_00752433_m1D0 *local_1D0e;
    S_00752433_m1CC *local_1CCh;
    S_00752433_m1C8 *local_1C8e;
    float local_1C4f;
    float local_1C0f;
    float local_1BCi;
    float local_1B8f;
    float local_1B4f;
    float local_1B0d;
    float local_1AC;
    float local_1A8c;
    s16 local_1A4d[2];
    s16 local_1A0d;
    int local_19Cn;
    float local_198j;
    float local_194k;
    int local_190k[8];
    int local_170k[2];
    float local_168h;
    float local_164h;
    int local_160i[2];
    float local_158h;
    float local_154j;
    int local_150j[2];
    float local_148j;
    s16 local_144j[2];
    s16 local_140j;
    int local_13Cj[2];
    float local_134g;
    s16 local_130g[2];
    s16 local_12Ck;
    int local_128g;
    int local_124h;
    int local_120i;
    int unused_11Cc;
    s16 local_118h[2];
    s16 local_114i;
    s16 local_110f[2];
    s16 local_10Ci;
    int local_108f;
    int local_104f[16];
    float local_C4k;
    float local_C0k;
    float local_BCn;
    float local_B8k;
    float local_B4k;
    float local_B0h;
    float local_ACk;
    float local_A8h;
    float local_A4h;
    float local_A0h;
    float local_9Cb;
    float local_98o;
    float local_94o;
    float local_90o;
    float local_8Cb;
    int local_88l[16];
    float local_48m;
    float local_44m;
    float local_40n;
    float local_3Cb;
    float local_38n;
    float local_34o;
    float local_30o;
    float local_2Cb;
    float local_28l;
    float local_24l;
    float local_20;
    float local_1Co;
    float local_18l;
    float local_14m;
    s16 local_10m;
    s16 local_Cl;
    s16 local_8i;
    int unused_4m;

    local_120i = 0;
    local_124h = local_120i;
    local_128g = local_124h;
    func_00663226((S_00660E0B_8 *)(int)local_190k, (S_00663226_C *)(int)&local_128g);
    func_006631C7((S_00660E0B_8 *)(int)local_190k);
    local_1A4d[0] = -arg1->f02 * 8;
    if (arg3) {
        local_1A4d[1] = 0;
        local_1A0d = -arg1->f03 * 8;
    } else {
        local_1A4d[1] = -arg1->f03 * 8;
        local_1A0d = 0;
    }
    func_0066298C((P_009E5084 *)(int)local_1A4d, (P_00A21A58 *)(int)&local_10m, (int *)(int)&local_108f);
    local_110f[0] = local_10m;
    local_110f[1] = local_Cl;
    local_10Ci = local_8i;
    local_1A4d[0] += arg1->f02 * 16;
    func_0066298C((P_009E5084 *)(int)local_1A4d, (P_00A21A58 *)(int)&local_10m, (int *)(int)&local_108f);
    local_118h[0] = local_10m;
    local_118h[1] = local_Cl;
    local_114i = local_8i;
    if (arg3) {
        local_1A0d += arg1->f03 * 16;
    } else {
        local_1A4d[1] += arg1->f03 * 16;
    }
    func_0066298C((P_009E5084 *)(int)local_1A4d, (P_00A21A58 *)(int)&local_10m, (int *)(int)&local_108f);
    local_144j[0] = local_10m;
    local_144j[1] = local_Cl;
    local_140j = local_8i;
    local_1A4d[0] -= arg1->f02 * 16;
    func_0066298C((P_009E5084 *)(int)local_1A4d, (P_00A21A58 *)(int)&local_10m, (int *)(int)&local_108f);
    local_130g[0] = local_10m;
    local_130g[1] = local_Cl;
    local_12Ck = local_8i;
    arg0->f1C = arg1->f04;
    arg0->f0C = arg0->f1C;
    arg0->f24 = arg1->f06;
    arg0->f14 = arg0->f24;
    arg0->f15 = arg1->f05;
    arg0->f0D = arg0->f15;
    arg0->f25 = arg1->f07;
    arg0->f1D = arg0->f25;
    arg0->f0E = arg1->f08;
    switch ((u32)(arg1->f01 & 3)) {
    case 0:
        arg0->f28 = D_00E1D9EC;
        break;
    case 1:
        arg0->f28 = D_00E1D9F0;
        break;
    case 2:
        arg0->f28 = arg1->f08 == 20 ? D_00E1D9F4 : D_00E1D9EC;
        break;
    case 3:
        arg0->f28 = D_00E1D9F8;
        break;
    default:
        arg0->f28 = D_00E1D9EC;
    }
    func_00743567();
    func_0066298C(arg2, (P_00A21A58 *)(int)&local_10m, (int *)(int)&local_108f);
    func_00663226((S_00660E0B_8 *)(int)local_190k, (S_00663226_C *)(int)&local_10m);
    func_006631C7((S_00660E0B_8 *)(int)local_190k);
    func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_88l);
    func_0067C95F((int)local_88l, (int)local_104f);
    local_2Cb = (float)local_110f[0];
    local_28l = (float)local_110f[1];
    local_24l = (float)local_10Ci;
    local_48m = (float)local_118h[0];
    local_44m = (float)local_118h[1];
    local_40n = (float)local_114i;
    local_A4h = (float)local_130g[0];
    local_A0h = (float)local_130g[1];
    local_9Cb = (float)local_12Ck;
    local_C4k = (float)local_144j[0];
    local_C0k = (float)local_144j[1];
    local_BCn = (float)local_140j;
    func_0066C8B0((int)local_104f, (int)&local_2Cb, (int)&local_20);
    if (local_14m > 0.0f) {
        func_0066C9BD((int)local_88l, (int)&local_2Cb, (int)local_13Cj);
        func_0066C8B0((int)local_104f, (int)&local_48m, (int)&local_3Cb);
        if (local_30o > 0.0f) {
            func_0066C9BD((int)local_88l, (int)&local_48m, (int)local_150j);
            func_0066C8B0((int)local_104f, (int)&local_A4h, (int)&local_98o);
            if (local_8Cb > 0.0f) {
                func_0066C9BD((int)local_88l, (int)&local_A4h, (int)local_160i);
                func_0066C8B0((int)local_104f, (int)&local_C4k, (int)&local_B8k);
                if (local_ACk > 0.0f) {
                    func_0066C9BD((int)local_88l, (int)&local_C4k, (int)local_170k);
                    local_19Cn = (int)((local_134g < local_148j ? local_134g : local_148j) < local_158h ? (local_134g < local_148j ? local_134g : local_148j) : local_158h);
                    local_19Cn = (local_19Cn < func_00755240(local_168h) ? local_19Cn : func_00755240(local_168h)) >> 4;
                    if (local_19Cn >= 0 && (local_19Cn < 0x1000 && (func_0066DC3B(1, arg0->f28) && func_00742B29()))) {
                        local_1A8c = (float)arg0->f0C * arg0->f28->f24;
                        local_1B8f = (float)arg0->f0D * arg0->f28->f28;
                        local_1AC = (float)arg0->f14 * arg0->f28->f24;
                        local_1BCi = (float)arg0->f15 * arg0->f28->f28;
                        local_1B0d = (float)arg0->f1C * arg0->f28->f24;
                        local_1C0f = (float)arg0->f1D * arg0->f28->f28;
                        local_1B4f = (float)arg0->f24 * arg0->f28->f24;
                        local_1C4f = (float)arg0->f25 * arg0->f28->f28;
                        local_154j = 1.0f / local_14m;
                        local_164h = 1.0f / local_30o;
                        local_194k = 1.0f / local_8Cb;
                        local_198j = 1.0f / local_ACk;
                        arg0->f08 = func_00755240(local_20 * local_154j);
                        arg0->f0A = func_00755240(local_1Co * local_154j);
                        arg0->f10 = func_00755240(local_3Cb * local_164h);
                        arg0->f12 = func_00755240(local_38n * local_164h);
                        arg0->f18 = func_00755240(local_98o * local_194k);
                        arg0->f1A = func_00755240(local_94o * local_194k);
                        arg0->f20 = func_00755240(local_B8k * local_198j);
                        arg0->f22 = func_00755240(local_B4k * local_198j);
                        if (local_18l < local_34o) {
                            local_A8h = local_18l;
                        } else {
                            local_A8h = local_34o;
                            local_154j = local_164h;
                        }
                        if (local_A8h > local_90o) {
                            local_A8h = local_90o;
                            local_154j = local_194k;
                        }
                        if (local_A8h > local_B0h) {
                            local_A8h = local_B0h;
                            local_154j = local_198j;
                        }
                        local_A8h *= local_154j;
                        local_1C8e = (S_00752433_m1C8 *)arg0->f28->f70;
                        local_1C8e->f00 = (float)arg0->f08;
                        local_1C8e->f04 = (float)arg0->f0A;
                        local_1C8e->f08 = *(int *)&local_A8h;
                        local_1C8e->f0C = 0x3f800000;
                        local_1C8e->f10 = arg0->f2C;
                        local_1C8e->f14 = -0x1000000;
                        local_1C8e->f18 = *(int *)&local_1A8c;
                        local_1C8e->f1C = *(int *)&local_1B8f;
                        local_1CCh = (S_00752433_m1CC *)((int)arg0->f28->f70 + 32);
                        local_1CCh->f00 = (float)arg0->f10;
                        local_1CCh->f04 = (float)arg0->f12;
                        local_1CCh->f08 = *(int *)&local_A8h;
                        local_1CCh->f0C = 0x3f800000;
                        local_1CCh->f10 = arg0->f2C;
                        local_1CCh->f14 = -0x1000000;
                        local_1CCh->f18 = *(int *)&local_1AC;
                        local_1CCh->f1C = *(int *)&local_1BCi;
                        local_1D0e = (S_00752433_m1D0 *)((int)arg0->f28->f70 + 64);
                        local_1D0e->f00 = (float)arg0->f18;
                        local_1D0e->f04 = (float)arg0->f1A;
                        local_1D0e->f08 = *(int *)&local_A8h;
                        local_1D0e->f0C = 0x3f800000;
                        local_1D0e->f10 = arg0->f2C;
                        local_1D0e->f14 = -0x1000000;
                        local_1D0e->f18 = *(int *)&local_1B0d;
                        local_1D0e->f1C = *(int *)&local_1C0f;
                        local_1D4e = (S_00752433_m1D4 *)((int)arg0->f28->f70 + 96);
                        local_1D4e->f00 = (float)arg0->f20;
                        local_1D4e->f04 = (float)arg0->f22;
                        local_1D4e->f08 = *(int *)&local_A8h;
                        local_1D4e->f0C = 0x3f800000;
                        local_1D4e->f10 = arg0->f2C;
                        local_1D4e->f14 = -0x1000000;
                        local_1D4e->f18 = *(int *)&local_1B4f;
                        local_1D4e->f1C = *(int *)&local_1C4f;
                        *arg0->f28->f78 = arg0->f0E;
                        arg0->f28->f7C = (S_00428FFC_mC *)arg0->f0E;
                    }
                }
            }
        }
    }
}

/* @draft 0x0075309D ff7 func_0075309D */
void func_0075309D(void)
{
    S_0075309D_m14 *local_14i;
    u8 local_10d[4];
    S_00751AA3_m4 *local_Cf;
    S_0075309D_m8 *local_8f;
    S_00751AA3_m4 *local_4i;

    local_Cf = 0;
    local_4i = D_00E26C30;
    while (local_4i) {
        local_14i = (S_0075309D_m14 *)((int)local_4i + 36);
        local_4i->f04 += local_4i->f14;
        local_4i->f08 += local_4i->f16;
        local_4i->f0C += local_4i->f18;
        local_4i->f16 -= local_4i->f1F;
        local_8f = (S_0075309D_m8 *)(local_4i->f1C * 12 + (int)&D_0095ED68[0].f00);
        if (local_8f->f01 == 2) {
            local_4i->f20--;
            local_14i->f06 = local_4i->f20;
            local_14i->f05 = local_14i->f06;
            local_14i->f04 = local_14i->f05;
            *(int *)local_10d = local_14i->f2C;
            if (local_4i->f1C == 124) {
                local_10d[0]--;
                local_10d[1] = local_10d[0];
                local_10d[2] = local_10d[1];
                local_14i->f2C = *(int *)local_10d;
            } else {
                local_10d[0] = 0;
                local_10d[1] = local_10d[0];
                local_10d[2] = local_10d[1];
                local_10d[3]--;
                local_14i->f2C = *(int *)local_10d;
            }
        } else {
            switch (local_8f->f01 & 0x1c) {
            case 4:
                local_4i->f20 -= 12;
                if (local_4i->f20 < 0) {
                    local_4i->f20 = 0;
                }
                local_14i->f06 = local_4i->f20;
                local_14i->f05 = local_14i->f06;
                local_14i->f04 = local_14i->f05;
                *(int *)local_10d = local_14i->f2C;
                local_10d[0] = local_4i->f20;
                local_10d[1] = local_10d[0];
                local_10d[2] = local_10d[1];
                local_14i->f2C = *(int *)local_10d;
                local_8f->f03 += 16;
                local_8f->f02 = local_8f->f03;
                break;
            case 8:
                if (local_4i->f10) {
                    local_4i->f20 -= 8;
                    if (local_4i->f20 < 0) {
                        local_4i->f20 = 0;
                    }
                    local_14i->f06 = local_4i->f20;
                    local_14i->f05 = local_14i->f06;
                    local_14i->f04 = local_14i->f05;
                    *(int *)local_10d = local_14i->f2C;
                    local_10d[0] = local_4i->f20;
                    local_10d[1] = local_10d[0];
                    local_10d[2] = local_10d[1];
                    local_14i->f2C = *(int *)local_10d;
                } else {
                    local_4i->f20 += 8;
                    local_14i->f06 = local_4i->f20;
                    local_14i->f05 = local_14i->f06;
                    local_14i->f04 = local_14i->f05;
                    if (local_14i->f04 >= 128) {
                        local_4i->f10 = 1;
                    }
                }
                break;
            case 12:
                if (!local_4i->f10) {
                    local_4i->f10 = 1;
                    local_4i->f16 = 200;
                    local_4i->f1F = 30;
                }
                break;
            case 16:
                local_4i->f20 -= 16;
                if (local_4i->f20 < 0) {
                    local_4i->f20 = 0;
                }
                local_14i->f06 = local_4i->f20;
                local_14i->f05 = local_14i->f06;
                local_14i->f04 = local_14i->f05;
                *(int *)local_10d = local_14i->f2C;
                local_10d[0] = local_4i->f20;
                local_10d[1] = local_10d[0];
                local_10d[2] = local_10d[1];
                local_14i->f2C = *(int *)local_10d;
                break;
            case 20:
                local_4i->f20 -= 8;
                if (local_4i->f20 < 0) {
                    local_4i->f20 = 0;
                }
                local_14i->f06 = local_4i->f20;
                local_14i->f05 = local_14i->f06;
                local_14i->f04 = local_14i->f05;
                *(int *)local_10d = local_14i->f2C;
                local_10d[0] = local_4i->f20;
                local_10d[1] = local_10d[0];
                local_10d[2] = local_10d[1];
                local_14i->f2C = *(int *)local_10d;
                break;
            case 24:
                local_8f->f03 += local_8f->f02 < 32 ? local_8f->f02 & 0xf ? 3 : -5 : 0;
                local_8f->f02 = local_8f->f03;
            }
        }
        local_4i->f1D--;
        if (!local_4i->f1D && (local_4i->f1C++, local_4i->f1D = D_0095ED68[local_4i->f1C].f00, local_4i->f1D & 0x80)) {
            if ((local_8f->f01 & 0x1c) == 24) {
                while (local_4i->f1C--, local_4i->f1D = D_0095ED68[local_4i->f1C].f00, !(local_4i->f1D & 0x80)) {
                }
                local_4i->f1D &= 0x7f;
            } else {
                if (local_Cf) {
                    local_Cf->f00 = local_4i->f00;
                } else {
                    D_00E26C30 = local_4i->f00;
                }
                local_4i->f00 = D_00E26C38;
                D_00E26C38 = local_4i;
                if (!D_00E1EBF4) {
                    D_00E1EBF4 = local_4i;
                }
                local_4i = local_Cf ? local_Cf->f00 : D_00E26C30;
                continue;
            }
        }
        local_Cf = local_4i;
        local_4i = local_4i->f00;
    }
    D_00E26BF8++;
}

/* @draft 0x00753632 ff7 func_00753632 */
void func_00753632(S_00753632_8 *arg0, S_00753632_C *arg1)
{
    int local_4i;

    if (arg0 && arg1) {
        for (local_4i = 0; local_4i < 1; local_4i++) {
            arg0->f2C = -0x7fbfbfc0;
            arg0->f0E = 0;
            arg0->f1C = arg1->f00;
            arg0->f0C = arg0->f1C;
            arg0->f15 = arg1->f02;
            arg0->f0D = arg0->f15;
            arg0->f24 = arg1->f00 + arg1->f04;
            arg0->f14 = arg0->f24;
            arg0->f25 = arg1->f02 + arg1->f06;
            arg0->f1D = arg0->f25;
        }
    }
}

/* WHAT IT DOES: Draws a flat picture on the ground of the world map.
 * HOW: Makes the four corners from half width and half length, turns them by the angle and by three more
 *      that come from the draw record and the view, and projects them. Draws only when all four are in
 *      front of the camera and the depth, the smallest of the four, is in range.
 * Entry: half width, half length, height, angle, the draw record, and an offset for the screen y.
 * Exit: nothing; the draw record's screen places are changed. */
/* @implements 0x007536F4 ff7 func_007536F4 */
void func_007536F4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, S_007536F4_18 *arg4, s16 arg5)
{
    S_007536F4_m1E0 *local_1E0e;
    S_007536F4_m1DC *local_1DCh;
    S_007536F4_m1D8 *local_1D8e;
    S_007536F4_m1D4 *local_1D4e;
    float local_1D0f;
    float local_1CCi;
    float local_1C8f;
    float local_1C4f;
    float local_1C0c;
    float local_1BCf;
    float local_1B8c;
    float local_1B4c;
    int local_1B0;
    int unused_1ACg[2];
    float local_1A4;
    float local_1A0e;
    int local_19Ck[8];
    int local_17Ck[2];
    float local_174h;
    float local_170h;
    int local_16Cm[2];
    float local_164i;
    float local_160j;
    int local_15C[8];
    int local_13Cj[2];
    float local_134g;
    int local_130g[2];
    float local_128g;
    s16 local_124h[2];
    s16 local_120i;
    int local_11Cl[16];
    float local_DCo;
    float local_D8i;
    float local_D4i;
    float local_D0j;
    float local_CCm;
    float local_C8j;
    float local_C4k;
    float local_C0k;
    float local_BCn;
    int local_B8h;
    float local_B4h;
    float local_B0h;
    float local_ACk;
    float local_A8i;
    float local_A4i;
    int local_A0[18];
    s16 local_58p[2];
    s16 local_54m;
    float local_50m;
    int local_4Cp;
    float local_48m;
    float local_44n;
    float local_40o;
    float local_3Cb;
    float local_38n;
    int unused_34g[3];
    int local_28l;
    int local_24l;
    int local_20;
    float local_1Cp;
    float local_18m;
    float local_14m;
    float local_10m;
    int unused_Cp[3];

    local_124h[0] = arg4->f1E;
    local_124h[1] = -D_00DD7FEC;
    local_120i = arg4->f26;
    func_007434FA((int)local_124h);
    local_DCo = (float)arg0;
    local_50m = local_DCo;
    local_D4i = (float)arg1;
    local_B4h = local_D4i;
    local_BCn = -local_50m;
    local_28l = *(int *)&local_BCn;
    local_48m = -local_B4h;
    local_20 = *(int *)&local_48m;
    local_D8i = (float)arg2;
    local_B8h = *(int *)&local_D8i;
    local_4Cp = local_B8h;
    local_24l = local_4Cp;
    local_54m = 0;
    local_58p[0] = local_54m;
    local_58p[1] = arg3;
    func_0066239E((P_00B3F1F0 *)(int)local_58p, (S_00663133_8 *)(int)local_19Ck);
    func_00661DFD((S_005D2B8F_C *)(int)local_19Ck, (S_00660E0B_8 *)(int)local_15C);
    func_00663133((S_00663133_8 *)(int)local_15C);
    func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_A0);
    func_0067C95F((int)local_A0, (int)local_11Cl);
    func_0066C8B0((int)local_11Cl, (int)&local_28l, (int)&local_1Cp);
    func_0066C8B0((int)local_11Cl, (int)&local_50m, (int)&local_44n);
    func_0066C8B0((int)local_11Cl, (int)&local_BCn, (int)&local_B0h);
    func_0066C8B0((int)local_11Cl, (int)&local_DCo, (int)&local_D0j);
    local_160j = 1.0f / local_10m;
    local_170h = 1.0f / local_38n;
    local_1A0e = 1.0f / local_A4i;
    local_1A4 = 1.0f / local_C4k;
    arg4->f08 = func_00755240(local_1Cp * local_160j);
    arg4->f0A = func_00755240(local_18m * local_160j);
    arg4->f10 = func_00755240(local_44n * local_170h);
    arg4->f12 = func_00755240(local_40o * local_170h);
    arg4->f18 = func_00755240(local_B0h * local_1A0e);
    arg4->f1A = func_00755240(local_ACk * local_1A0e);
    arg4->f20 = func_00755240(local_D0j * local_1A4);
    arg4->f22 = func_00755240(local_CCm * local_1A4);
    func_0066C9BD((int)local_A0, (int)&local_28l, (int)local_130g);
    func_0066C9BD((int)local_A0, (int)&local_50m, (int)local_13Cj);
    func_0066C9BD((int)local_A0, (int)&local_BCn, (int)local_16Cm);
    func_0066C9BD((int)local_A0, (int)&local_DCo, (int)local_17Ck);
    local_1B0 = (int)((local_128g < local_134g ? local_128g : local_134g) < local_164i ? (local_128g < local_134g ? local_128g : local_134g) : local_164i);
    arg4->f0A += arg5;
    arg4->f12 += arg5;
    arg4->f1A += arg5;
    arg4->f22 += arg5;
    local_1B0 = (local_1B0 < func_00755240(local_174h) ? local_1B0 : func_00755240(local_174h)) >> 4;
    if (local_1B0 >= 0 && (local_1B0 < 0x1000 && (func_00755240(local_10m) > 0 && (func_00755240(local_38n) > 0 && (func_00755240(local_A4i) > 0 && (func_00755240(local_C4k) > 0 && (func_0066DC3B(1, arg4->f28) && func_00742B29()))))))) {
        local_1B4c = (float)arg4->f0C * arg4->f28->f24;
        local_1C4f = (float)arg4->f0D * arg4->f28->f28;
        local_1B8c = (float)arg4->f14 * arg4->f28->f24;
        local_1C8f = (float)arg4->f15 * arg4->f28->f28;
        local_1BCf = (float)arg4->f1C * arg4->f28->f24;
        local_1CCi = (float)arg4->f1D * arg4->f28->f28;
        local_1C0c = (float)arg4->f24 * arg4->f28->f24;
        local_1D0f = (float)arg4->f25 * arg4->f28->f28;
        if (local_14m < local_3Cb) {
            local_C0k = local_14m;
        } else {
            local_C0k = local_3Cb;
            local_160j = local_170h;
        }
        if (local_C0k > local_A8i) {
            local_C0k = local_A8i;
            local_160j = local_1A0e;
        }
        if (local_C0k > local_C8j) {
            local_C0k = local_C8j;
            local_160j = local_1A4;
        }
        local_C0k *= local_160j;
        local_1D4e = (S_007536F4_m1D4 *)arg4->f28->f70;
        local_1D4e->f00 = (float)arg4->f08;
        local_1D4e->f04 = (float)arg4->f0A;
        local_1D4e->f08 = *(int *)&local_C0k;
        local_1D4e->f0C = 0x3f800000;
        local_1D4e->f10 = arg4->f2C;
        local_1D4e->f14 = -0x1000000;
        local_1D4e->f18 = *(int *)&local_1B4c;
        local_1D4e->f1C = *(int *)&local_1C4f;
        local_1D8e = (S_007536F4_m1D8 *)((int)arg4->f28->f70 + 32);
        local_1D8e->f00 = (float)arg4->f10;
        local_1D8e->f04 = (float)arg4->f12;
        local_1D8e->f08 = *(int *)&local_C0k;
        local_1D8e->f0C = 0x3f800000;
        local_1D8e->f10 = arg4->f2C;
        local_1D8e->f14 = -0x1000000;
        local_1D8e->f18 = *(int *)&local_1B8c;
        local_1D8e->f1C = *(int *)&local_1C8f;
        local_1DCh = (S_007536F4_m1DC *)((int)arg4->f28->f70 + 64);
        local_1DCh->f00 = (float)arg4->f18;
        local_1DCh->f04 = (float)arg4->f1A;
        local_1DCh->f08 = *(int *)&local_C0k;
        local_1DCh->f0C = 0x3f800000;
        local_1DCh->f10 = arg4->f2C;
        local_1DCh->f14 = -0x1000000;
        local_1DCh->f18 = *(int *)&local_1BCf;
        local_1DCh->f1C = *(int *)&local_1CCi;
        local_1E0e = (S_007536F4_m1E0 *)((int)arg4->f28->f70 + 96);
        local_1E0e->f00 = (float)arg4->f20;
        local_1E0e->f04 = (float)arg4->f22;
        local_1E0e->f08 = *(int *)&local_C0k;
        local_1E0e->f0C = 0x3f800000;
        local_1E0e->f10 = arg4->f2C;
        local_1E0e->f14 = -0x1000000;
        local_1E0e->f18 = *(int *)&local_1C0c;
        local_1E0e->f1C = *(int *)&local_1D0f;
        *arg4->f28->f78 = arg4->f0E;
        arg4->f28->f7C = (S_00428FFC_mC *)arg4->f0E;
    }
}

/* WHAT IT DOES: Draws the flat picture on the ground below a model on the world map.
 * HOW: The higher the model is above the ground, the darker the colour and the smaller the picture. The
 *      model's kind gives the ratio of width to length.
 * Entry: the model.
 * Exit: nothing. */
/* @implements 0x0075405A ff7 func_0075405A */
void func_0075405A(S_007575DD_m4 *arg0)
{
    S_007536F4_18 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    int local_4i;

    local_4i = 32 - (arg0->f10 - arg0->f48 >> 8);
    if (local_4i < 0) {
        local_4i = 0;
    }
    local_10i = (S_007536F4_18 *)((int)arg0 + 144);
    local_10i->f06 = local_4i;
    local_10i->f05 = local_4i;
    local_10i->f04 = local_4i;
    local_4i = 100 - (arg0->f10 - arg0->f48 >> 6);
    switch ((u32)arg0->f50) {
    case 4:
    case 19:
    case 41:
    case 42:
        local_8e = local_4i * 3 >> 1;
        local_Cd = local_8e;
        break;
    case 3:
        local_Cd = local_4i * 2;
        local_8e = local_4i * 3 * 2;
        break;
    case 11:
        local_Cd = local_4i * 3 * 2;
        local_8e = local_4i * 3 * 4;
        break;
    default:
        local_Cd = local_4i;
        local_8e = local_4i;
    }
    func_007536F4(local_Cd, local_8e, arg0->f48, arg0->f3C + 0x800 + arg0->f3E + func_007434D9() * 4, local_10i, 0);
}

/* @draft 0x007541D4 ff7 func_007541D4 */
void func_007541D4(int arg0)
{
}

/* @draft 0x007541D9 ff7 func_007541D9 */
void func_007541D9(S_005EF440_m4 *arg0)
{
    func_0066BF60(arg0);
    arg0->f14 = 0.0f;
    arg0->f18 = 1.0f;
    arg0->f24 = -1.0f;
    arg0->f28 = 0.0f;
}

/* @draft 0x00754212 ff7 func_00754212 */
void func_00754212(S_0067ADA6_8 *arg0, S_00754212_C *arg1, S_0067ADA6_10 *arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = arg1->f00;
    local_8 = arg1->f04;
    local_4i = arg1->f08;
    func_0067ADA6(arg0, (S_0067ADA6_C *)(int)&local_Cb, arg2);
}

/* @draft 0x0075424A ff7 func_0075424A */
int func_0075424A(int arg0)
{
    if (arg0 == 18 || (arg0 == 17 || arg0 == 27)) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Prepares a model of the world map for drawing.
 * HOW: Builds its matrix from the place, the turn and the view, and sets the fields of the draw
 *      record. Its f01 becomes 14 on some kinds of ground and for kind 29. Some kinds also get
 *      an alpha that depends on depth. Each empty if (0) is a test the compiler left out: no
 *      code of it is left, only a gap in the order the registers are used.
 * Entry: the draw record, the model or 0, two values for the draw record, and the place.
 * Exit: nothing. */
/* @implements 0x0075426A ff7 func_0075426A */
void func_0075426A(S_0075426A_8 *arg0, S_007575DD_m4 *arg1, s16 arg2, s16 arg3, S_007436CE_C *arg4)
{
    int local_290k;
    int local_28Co[2];
    int local_284l[1];
    int unused_280e[10];
    u8 local_258j;
    int unused_254j[3];
    int local_248h;
    int local_244h;
    s16 local_240i;
    int local_23Ci[16];
    int local_1FCa[16];
    int local_1BCc[16];
    int local_17Cj[16];
    u8 local_13Ch;
    int local_138f[16];
    int local_F8j[16];
    int local_B8h[6];
    int local_A0[2];
    int local_98o;
    int local_94l;
    int local_90l;
    int unused_8Cf;
    int local_88[16];
    int local_48[16];
    S_0040AA70_m8 *local_8i;
    int local_4i;

    local_4i = (int)&D_00E1E7C8;
    local_13Ch = arg1 ? arg1->f50 : -1;
    func_007436CE(arg0, arg4, (S_00660E0B_8 *)(int)local_B8h, local_13Ch == func_007578E5());
    local_240i = arg1 ? arg1->f4A & 0x1f : 0;
    local_8i = func_00675C8B();
    func_0066BF60((S_005EF440_m4 *)(int)local_17Cj);
    func_0067C291((int)local_17Cj, local_8i);
    func_00660F25((S_00663133_8 *)(int)local_B8h, (S_00660F25_C *)(int)local_F8j);
    arg0->f54 *= 1.40625f;
    arg0->f58 *= 1.40625f;
    arg0->f5C *= 1.40625f;
    func_007541D9((S_005EF440_m4 *)(int)local_88);
    func_00754212((S_0067ADA6_8 *)(int)local_F8j, (S_00754212_C *)((int)arg0 + 72), (S_0067ADA6_10 *)(int)&local_98o);
    *(int *)((char *)arg0 + 72) = local_98o;
    *(int *)((char *)arg0 + 76) = local_94l;
    *(int *)((char *)arg0 + 80) = local_90l;
    ((int (*)(int, int))func_0067B5CB)(*(int *)((char *)arg0 + 84), (int)local_48);
    ((int (*)(int, int))func_0067B686)(*(int *)((char *)arg0 + 88), (int)local_138f);
    func_0066BFDE((int)local_48, (int)local_138f, (int)local_1FCa);
    func_0066BFDE((int)local_F8j, (int)local_1FCa, (int)local_23Ci);
    func_0066BFDE((int)local_23Ci, (int)local_88, (int)local_1BCc);
    func_0066BFAC((S_005EF440_m4 *)((int)arg0 + 112));
    func_0067B8F1((S_0067B8F1_8 *)(int)local_1BCc, (S_0067B8F1_C *)((int)arg0 + 112));
    arg0->f54 = 0.0f;
    arg0->f58 = 0.0f;
    arg0->f5C = 0.0f;
    arg0->f20 = arg2;
    arg0->f30 = arg3;
    arg0->f24 = 1;
    arg0->f01 = 0;
    if ((0x60400fa >> local_240i & 1 && (func_007434F0() != 2 && (local_13Ch != 3 && local_13Ch != 25))) || local_13Ch == 29) {
        arg0->f01 = 14;
    }
    if (arg1 && (arg1->f5E == 14 && arg0->f01 <= 0)) {
        func_007541D4((int)arg0);
    }
    if (arg1) {
        arg1->f5E = arg0->f01;
    }
    if (0) {
        /* left out by the compiler */
    }
    if (local_13Ch == 18 || (local_13Ch == 17 || (local_13Ch == 26 || (local_13Ch == 27 || (local_13Ch == 28 || local_13Ch == 30))))) {
        local_248h = 255 - (*(int *)((char *)local_A0 + 2) / 4 - 0xfa0 >> 3);
        if (local_248h < 0) {
            local_248h = 0;
        } else if (local_248h > 255) {
            local_248h = 255;
        }
        local_244h = func_0075424A(local_13Ch) ? 11 : 9;
        func_0068B6D5(local_244h, (S_0043033C_m14 *)(int)local_28Co);
        local_290k = func_00660ADA();
        local_284l[0] = local_290k;
        *(u8 *)((char *)local_284l + 3) = local_248h;
        if (local_244h == 11) {
            local_258j = 0;
        }
        func_00684603((S_0042F358_m48 *)(int)local_28Co, arg0->f40);
    }
}

/* @draft 0x00754686 ff7 func_00754686 */
void func_00754686(s16 arg0, s16 arg1)
{
    float local_20k;
    float local_1Cl;
    float local_18g;
    int local_14e;
    int unused_10m;
    S_0075426A_8 *local_Ch;
    S_0040AA70_m8 *local_8g;
    int local_4i;

    local_4i = (int)&D_00E1E7C8;
    local_Ch = func_0075EBE7(arg0);
    local_8g = func_00675C8B();
    if (local_Ch) {
        local_18g = (float)D_0095F438[arg1].f00 * 0.003921569f;
        local_1Cl = (float)D_0095F438[arg1].f02 * 0.003921569f;
        local_20k = (float)D_0095F438[arg1].f04 * 0.003921569f;
        local_14e = 0x3f800000;
        func_0068455D(local_Ch->f40, (int)local_8g);
        func_006844B0((int)&local_20k, local_Ch->f40, (int)local_8g);
        func_0068476B(local_Ch->f40);
    }
}

/* @draft 0x0075474A ff7 func_0075474A */
void func_0075474A(int arg0)
{
    D_00E26C3C = 0;
    D_00E26C40 = 0;
}

/* @draft 0x00754763 ff7 func_00754763 */
void func_00754763(int arg0)
{
    D_00E26C3C = arg0;
}

/* @draft 0x00754770 ff7 func_00754770 */
void func_00754770(int arg0)
{
    int local_4i;

    if (D_00E26C3C) {
        local_4i = arg0 == 1 ? 24 : D_00E26C40 - 1 ? 16 : 20;
        func_00736F40(local_4i, D_00E1EBF0[arg0 - 1], 4, 0, 0, 0, 0, 0, 0);
    }
    D_00E26C34 = D_00E26C40;
    D_00E26C40 = arg0;
}

/* @draft 0x007547EA ff7 func_007547EA */
void func_007547EA(void)
{
    func_00754770(D_00E26C40);
}

/* @draft 0x007547FD ff7 func_007547FD */
int func_007547FD(void)
{
    return D_00E26C40;
}

/* @draft 0x00754807 ff7 func_00754807 */
void func_00754807(int arg0)
{
    func_0073B9CA(arg0);
    if (arg0 == 11) {
        func_00749A20();
    } else if (arg0 == 433) {
        func_00749A48();
    }
}

/* @draft 0x00754833 ff7 func_00754833 */
void func_00754833(void)
{
    func_0073BD24();
    func_0073E36D(0);
}

/* @draft 0x00754847 ff7 func_00754847 */
void func_00754847(int arg0)
{
    func_007390F7(arg0);
}

/* @draft 0x00754858 ff7 func_00754858 */
void func_00754858(u8 arg0, u8 arg1)
{
    func_0073E39F(arg1, arg0);
}

/* @draft 0x0075486D ff7 func_0075486D */
void func_0075486D(void)
{
    D_00E276D4 = 0;
}

/* @draft 0x0075487C ff7 func_0075487C */
void func_0075487C(int arg0)
{
    if (arg0 > D_00E276D4) {
        D_00E276D4 = arg0;
        func_0073B7C6(64, arg0, 0, 0, 0);
    } else if (arg0 == -D_00E276D4) {
        D_00E276D4 = 0;
        func_0073BD24();
        func_0073E36D(0);
    }
}

/* @draft 0x007548D0 ff7 func_007548D0 */
void func_007548D0(int arg0)
{
    switch (arg0) {
    case 0:
    case 9:
        D_00E1EBF0 = (u8 *)D_0095EC58;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        D_00E1EBF0 = (u8 *)D_0095EC60;
        break;
    case 11:
        D_00E1EBF0 = (u8 *)D_0095EC68;
        break;
    case 12:
        D_00E1EBF0 = (u8 *)D_0095EC70;
    }
}
