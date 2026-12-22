#include "game.h"

/* @draft 0x0075CD20 ff7 func_0075CD20 */
void func_0075CD20(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 0x400; local_4i++) {
        D_00DB1EC4[local_4i] = 0;
    }
}

/* @draft 0x0075CD4F ff7 func_0075CD4F */
int func_0075CD4F(void)
{
    return *(u16 *)D_00DB1EC4 < 1000 ? 0 : *(u16 *)D_00DB1EC4 < 0x62c ? (D_00DB1F3E & 1 | (*(u16 *)D_00DB1EC4 >= 0x654) * 2) + 1 : (*(u16 *)D_00DB1EC4 >= 0x654 | (D_00DB224A & 0x10 ? 1 : 0) * 2) + 5;
}

/* @draft 0x0075CDE3 ff7 func_0075CDE3 */
int func_0075CDE3(void)
{
    return *(u16 *)D_00DB1EC4 >= 1000 && *(u16 *)D_00DB1EC4 < 0x4b0;
}

/* @draft 0x0075CE1E ff7 func_0075CE1E */
int func_0075CE1E(void)
{
    return D_00DB22C2;
}

/* WHAT IT DOES: Brings the world map back to the state in the save data.
 * HOW: Adds up the last 128 bytes of the area and calls func_00742B60 with 2 when the low byte of the sum
 *      is not 0. Reads the two arguments, takes the view mode, the angle and the setting of
 *      func_0075E4CF from their bits, starts the parts of the map one after another, and puts back or
 *      clears the three saved places.
 * Entry: two addresses of values, each may be 0, and whether to skip the last part.
 * Exit: nothing. */
/* @implements 0x0075CE2A ff7 func_0075CE2A */
void func_0075CE2A(int *arg0, int *arg1, int arg2)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int unused_10m;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 0;
    for (local_Ch = 896; local_Ch < 0x400; local_Ch++) {
        local_4i += D_00DB1EC4[local_Ch];
    }
    if (local_4i & 0xff) {
        func_00742B60(2);
    }
    D_00E2BE6C = arg0 ? *arg0 : 0;
    D_00E2BE7C = arg1 ? *arg1 : 0;
    local_8g = D_00DB22BC >> 12 & 3;
    func_00743591(local_8g >= 0 && local_8g < 3 ? local_8g : 0);
    if ((!D_00E2BE6C && !D_00E2BE7C) || (D_00E2BE6C == 1 || D_00E2BE6C == 2)) {
        func_00743479(D_00DB22BC & 0xfff);
    }
    func_0075E4CF(D_00DB22BC >> 14 & 3);
    func_0075D3C8(&D_00DB1FCD[0], (S_0075D3C8_C *)&D_00DB1818[0], 0);
    func_00749BC1(D_00DB1EA0);
    func_0074EEC9(D_00DB22B8);
    func_00746626(D_00DB227A);
    func_00757160((S_0075C31A_m4 *)D_00DB227C);
    if (arg2) {
        *(u16 *)&D_00DB1EE2 &= 0xfcff;
    } else {
        func_0074EC76(D_00DB22BF);
        if (D_00E2BE6C == 1) {
            for (local_Ch = 0; local_Ch < 3; local_Ch++) {
                if (D_00DB22AC[local_Ch]) {
                    func_00757263();
                    func_00757B2B(local_Ch + 21);
                    local_1Ck = D_00DB22AC[local_Ch] & 0xffff;
                    local_18f = 0;
                    local_14d = D_00DB22AC[local_Ch] >> 16 & 0xffff;
                    func_0075839F((S_007583B7_C *)(int)&local_1Ck);
                }
            }
        } else {
            for (local_Ch = 0; local_Ch < 3; local_Ch++) {
                D_00DB22AC[local_Ch] = 0;
            }
        }
    }
    func_0075D37B();
}

/* @draft 0x0075D07B ff7 func_0075D07B */
void func_0075D07B(void)
{
    u16 local_18i[4];
    int local_10d;
    int unused_C;
    int local_8f;
    int local_4i;

    if (!func_0074344E() && func_007434F0() != 3) {
        func_00743479(0);
    }
    D_00DB22BC = func_00743458() & 0xfff | func_0074344E() << 12 & 0x3000 | func_0075E4F3() << 14 & 0xc000;
    D_00DB22C1 = func_007578E5();
    if (D_00DB22C1 == 3 && func_00757ADA(((int (*)())func_0075C6D6)())) {
        D_00DB22C1 = 43;
    }
    func_0075C24E();
    D_00DB22C2 = func_007434F0();
    D_00DB22B8 = func_0074EF28();
    D_00DB227A = func_0074661C();
    if (D_00DB22C2 == 3) {
        D_00DB22BF = func_0074EEBD();
        for (local_8f = 0; local_8f < 3; local_8f++) {
            if (func_007581F7(local_8f + 21)) {
                func_00758913((int)local_18i);
                D_00DB22AC[local_8f] = local_18i[0] | local_10d << 16;
            } else {
                D_00DB22AC[local_8f] = 0;
            }
        }
    }
    local_4i = 0;
    for (local_8f = 896; local_8f < 0x3ff; local_8f++) {
        local_4i += D_00DB1EC4[local_8f];
    }
    D_00DB22C3 = -local_4i;
}

/* @draft 0x0075D1E9 ff7 func_0075D1E9 */
void func_0075D1E9(int *arg0, int *arg1, int *arg2)
{
    if (arg0) {
        *arg0 = D_00E2BE6C;
    }
    if (arg1) {
        *arg1 = D_00E2BE7C;
    }
    if (arg2) {
        *arg2 = D_00E2BE74 | (D_00E2BE68 != 0) << 29;
    }
    D_00DB1EE2 |= 0x300;
    func_0075D07B();
}

/* @draft 0x0075D247 ff7 func_0075D247 */
void func_0075D247(void)
{
    if (D_00DB22C1 >= 3) {
        if (D_00DB22C1 < 43) {
            func_007581F7(D_00DB22C1);
            func_0075C724();
        } else {
            func_007581F7(19);
            func_0075C724();
            func_007581F7(3);
            func_0075C724();
        }
        func_00743680(((int (*)())func_00758066)());
    }
}

/* @draft 0x0075D2A9 ff7 func_0075D2A9 */
void func_0075D2A9(int arg0)
{
    S_0075D2A9_m4 *local_4i;

    D_00E2BE6C = 0;
    D_00E2BE7C = arg0;
    local_4i = (S_0075D2A9_m4 *)(((arg0 >> 8) * 2 + (-2) & 0x1fe | arg0 & 1) * 12 + (int)D_00E29318);
    D_00CB243A = local_4i->f06;
    D_00CB243C = local_4i->f00;
    D_00CB243E = local_4i->f02;
    D_00CB245A = local_4i->f04;
    D_00CB245C = local_4i->f08;
}

/* @draft 0x0075D32C ff7 func_0075D32C */
void func_0075D32C(int arg0)
{
    if (arg0 & 0x40000000) {
        func_0075D2A9(0x2100);
    }
    D_00E2BE6C = 1;
    D_00E2BE74 = arg0;
}

/* @draft 0x0075D35D ff7 func_0075D35D */
void func_0075D35D(int arg0)
{
    D_00DB1EA4 = arg0;
    D_00E2BE68 = 1;
    D_00DB1F23 = 1;
}

/* @draft 0x0075D37B ff7 func_0075D37B */
void func_0075D37B(void)
{
    D_00E2BE68 = 0;
    D_00DB1F23 = 0;
}

/* @draft 0x0075D391 ff7 func_0075D391 */
void func_0075D391(void)
{
    D_00E2BE6C = 2;
    D_00E2BE7C = 0;
    D_00E2BE74 = 0;
}

/* @draft 0x0075D3B4 ff7 func_0075D3B4 */
int func_0075D3B4(void)
{
    return D_00E2BE6C;
}

/* @draft 0x0075D3BE ff7 func_0075D3BE */
int func_0075D3BE(void)
{
    return D_00E2BE7C;
}

/* @draft 0x0075D3C8 ff7 func_0075D3C8 */
void func_0075D3C8(u8 *arg0, S_0075D3C8_C *arg1, int arg2)
{
    int local_14i;
    int local_10d;
    u32 local_Cf;
    u32 local_8f;
    u32 local_4i;

    local_14i = 1 << *arg0 | 1 << arg0[1] | 1 << arg0[2];
    local_10d = 1 << arg1->f00 | 1 << arg1->f01 | 1 << arg1->f02;
    if (arg2) {
        func_0075C405(local_14i, local_10d);
    }
    local_4i = local_14i & ~local_10d;
    for (local_8f = 0; local_8f < 3; local_8f++) {
        if (local_4i & 1 << arg0[local_8f]) {
            arg0[local_8f] = 255;
        }
    }
    local_4i = ~local_14i & local_10d;
    local_Cf = 0;
    for (local_8f = local_Cf; local_4i; local_8f++, local_4i >>= 1) {
        if (local_4i & 1) {
            while (local_Cf < 3 && arg0[local_Cf] != 255) {
                local_Cf++;
            }
            if (local_Cf >= 3) {
                break;
            }
            arg0[local_Cf] = local_8f;
            local_Cf++;
        }
    }
}

/* @draft 0x0075D51E ff7 func_0075D51E */
int func_0075D51E(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (D_00DB1FCD[0] && (D_00DB1FCE && D_00DB1FCF)) {
        if (D_00DB1FCD[0] != 2 && (D_00DB1FCE != 2 && D_00DB1FCF != 2)) {
            if (D_00DB1FCD[0] != 8 && (D_00DB1FCE != 8 && D_00DB1FCF != 8)) {
                local_4i = 0;
            } else {
                local_4i = 2;
            }
            local_8 = local_4i;
        } else {
            local_8 = 1;
        }
        local_Cb = local_8;
    } else {
        local_Cb = 0;
    }
    return local_Cb;
}

/* @draft 0x0075D5CC ff7 func_0075D5CC */
void func_0075D5CC(void)
{
    int local_4i;

    func_0075D3C8(&D_00DB1FCD[0], (S_0075D3C8_C *)&D_00DB1818[0], func_007434F0() != 2);
    if (func_007434F0() != 2) {
        if (func_0075C710()) {
            local_4i = (int)func_0075C703;
        } else {
            local_4i = (int)func_007582B2;
        }
        ((int (*)(int))local_4i)(func_0075D51E());
    }
}

/* WHAT IT DOES: Copies one of the map's texts into the save area.
 * HOW: Copies bytes to places 872 to 895, up to and with the end mark 255.
 * Entry: the number of the text.
 * Exit: nothing. */
/* @implements 0x0075D623 ff7 func_0075D623 */
void func_0075D623(s16 arg0)
{
    int local_8a;
    u8 *local_4i;

    local_4i = func_00743AD5(arg0);
    local_8a = 872;
    while (local_8a < 896 && (D_00DB1EC4[local_8a++] = *local_4i++) != 255) {
    }
}

/* @draft 0x0075D682 ff7 func_0075D682 */
void func_0075D682(int arg0)
{
    D_00DB22C0 = arg0;
}

/* @draft 0x0075D68F ff7 func_0075D68F */
int func_0075D68F(void)
{
    return D_00DB22C0;
}

/* @draft 0x0075D69B ff7 func_0075D69B */
int func_0075D69B(void)
{
    return D_00DAAB72 & 8 ? 1 : 0;
}

/* @draft 0x0075D6B1 ff7 func_0075D6B1 */
void func_0075D6B1(void)
{
    D_00E2BE70 = 0;
    func_0075D6C5();
}

/* @draft 0x0075D6C5 ff7 func_0075D6C5 */
void func_0075D6C5(void)
{
    D_00E2BE64 = -140;
}

/* @draft 0x0075D6D4 ff7 func_0075D6D4 */
void func_0075D6D4(void)
{
    D_00E2BE64 = -30;
}

/* @draft 0x0075D6E3 ff7 func_0075D6E3 */
void func_0075D6E3(int arg0)
{
    D_00E2BE78 = arg0;
}

/* @draft 0x0075D6F0 ff7 func_0075D6F0 */
void func_0075D6F0(void)
{
    int local_2C[2];
    int local_24i;
    int unused_20a;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10n[2];
    int local_8h;
    int unused_4m;

    local_14p = func_007434F0();
    if (!D_00CB2473 && (local_14p != 2 && (!func_0074EC1E() && func_00743676()))) {
        local_1Ch = func_00758370();
        func_00758948((int)local_10n);
        func_007589B2((int)local_2C);
        if (func_00757919(71) && D_00E2BE78) {
            if (!local_1Ch && (local_10n[0] != local_2C[0] || local_8h != local_24i)) {
                if (D_00E2BE64 == 8 || D_00E2BE64 == 16) {
                    func_006C2668();
                }
                if (D_00E2BE64++ >= 16) {
                    D_00E2BE64 = 0;
                    local_18b = func_0075D7F1();
                    if (local_18b != -1) {
                        func_00758615((S_007583B7_C *)(int)local_2C);
                        func_0074398D(local_18b);
                    }
                }
            }
        } else {
            D_00E2BE64 = 0;
        }
    }
}

/* @draft 0x0075D7F1 ff7 func_0075D7F1 */
int func_0075D7F1(void)
{
    int local_38j;
    int local_34h;
    int local_30i;
    int local_2Ci;
    int local_28g;
    int local_24d;
    int local_20e;
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    S_0075D7F1_m4 *local_4i;

    local_8h = 0;
    local_18p = 0;
    local_24d = 0;
    local_28g = -1;
    local_20e = func_007582E6();
    local_1Cf = func_00758312();
    if (func_0075DE05()) {
        if (local_1Cf < 0) {
            local_1Cf = 0;
        } else if (local_1Cf > 15) {
            local_1Cf = 15;
        }
        if (local_20e == 16) {
            local_20e = 0;
        }
        if (local_20e == 24) {
            local_20e = 8;
        }
        if (D_0095F560[local_1Cf].f00 == local_20e) {
            local_20e = 0;
        } else if (D_0095F560[local_1Cf].f01 == local_20e) {
            local_20e = 1;
        } else if (D_0095F560[local_1Cf].f02 == local_20e) {
            local_20e = 2;
        } else if (D_0095F560[local_1Cf].f03 == local_20e) {
            local_20e = 3;
        } else {
            local_20e = 0;
        }
        local_4i = (S_0075D7F1_m4 *)((int)D_00DD8200 + local_1Cf * 128 + local_20e * 32);
        local_10n = (u8)(local_4i->f00 >> 8);
        D_00E2BE70 += local_10n ? func_0075DE05() * 0x400 / local_10n : 0x7fff;
        if (func_00749DA8() < D_00E2BE70 >> 8 && local_4i->f00 & 1) {
            if (func_00749DA8() < D_0095F5A0[local_1Cf] && ((func_007582E6() == 1 || func_007582E6() == 25) && func_0075DE71())) {
                local_2Ci = func_006C1A96(0);
                for (local_30i = 0; local_30i < 8 && local_2Ci > D_00DD8160[local_30i].f00; local_30i++) {
                }
                if (local_30i >= 8) {
                    local_30i = 7;
                }
                local_28g = (D_00DD8160[local_30i].f02 & 0x3ff) + (func_007582E6() == 25);
                local_24d = 1;
            } else {
                D_00E2BE70 = 0;
                if (func_00758341() && (func_0075DE65() && func_00757919(7))) {
                    local_Cj = (func_00749DA8() << 12) / func_0075DE65();
                    local_14a = local_4i->f16;
                    if (local_14a > local_Cj) {
                        local_28g = local_4i->f16 & 0x3ff;
                    } else {
                        local_14a += local_4i->f18;
                        if (local_14a > local_Cj) {
                            local_28g = local_4i->f18 & 0x3ff;
                        } else {
                            local_14a += local_4i->f1A;
                            if (local_14a > local_Cj) {
                                local_28g = local_4i->f1A & 0x3ff;
                            } else {
                                local_14a += local_4i->f1C;
                                if (local_14a > local_Cj) {
                                    local_28g = local_4i->f1C & 0x3ff;
                                }
                            }
                        }
                    }
                    for (local_34h = 0; local_34h < 32 && D_00DD8180[local_34h].f00 != local_28g; local_34h++) {
                    }
                    if (local_34h < 32) {
                        func_0075D682(D_00DD8180[local_34h].f02);
                    }
                    local_18p = local_28g != -1;
                }
                local_8h = func_00749DA8() < func_0075DE27();
                if (!local_8h) {
                    if (func_0075DE80() && local_28g < 0) {
                        local_Cj = func_00749DA8() << func_0075DE4E() + 8;
                        local_14a = local_4i->f0E;
                        if (local_14a > local_Cj) {
                            local_28g = local_4i->f0E & 0x3ff;
                        } else {
                            local_14a += local_4i->f10;
                            if (local_14a > local_Cj) {
                                local_28g = local_4i->f10 & 0x3ff;
                            }
                        }
                    }
                    if (func_0075DE8A() && local_28g < 0) {
                        local_Cj = func_00749DA8() * 256;
                        local_14a = local_4i->f12;
                        if (local_14a > local_Cj) {
                            local_28g = local_4i->f12 & 0x3ff;
                        }
                    }
                    if (func_0075DEDC() && local_28g < 0) {
                        local_Cj = func_00749DA8() << func_0075DE4E() + 8;
                        local_14a = local_4i->f14;
                        if (local_14a > local_Cj) {
                            local_28g = local_4i->f14 & 0x3ff;
                        }
                    }
                }
                if (local_28g < 0) {
                    local_38j = 0;
                    do {
                        local_Cj = func_00749DA8() * 256;
                        local_14a = local_4i->f02;
                        if (local_14a > local_Cj) {
                            local_28g = local_4i->f02 & 0x3ff;
                        } else {
                            local_14a += local_4i->f04;
                            if (local_14a > local_Cj) {
                                local_28g = local_4i->f04 & 0x3ff;
                            } else {
                                local_14a += local_4i->f06;
                                if (local_14a > local_Cj) {
                                    local_28g = local_4i->f06 & 0x3ff;
                                } else {
                                    local_14a += local_4i->f08;
                                    if (local_14a > local_Cj) {
                                        local_28g = local_4i->f08 & 0x3ff;
                                    } else {
                                        local_14a += local_4i->f0A;
                                        if (local_14a > local_Cj) {
                                            local_28g = local_4i->f0A & 0x3ff;
                                        } else {
                                            local_14a += local_4i->f0C;
                                            if (local_14a > local_Cj) {
                                                local_28g = local_4i->f0C & 0x3ff;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } while (local_38j++ < 1 && local_28g == D_00DB2278);
                }
            }
        }
    }
    if (local_28g != -1) {
        D_00DB2278 = local_28g;
        func_00754763(1);
        func_00754770((local_18p != 0) + 4);
    }
    return local_28g | local_8h << 31 | local_24d << 30;
}

/* @draft 0x0075DE05 ff7 func_0075DE05 */
int func_0075DE05(void)
{
    return D_00DAE0C1 * ((D_00DAE0C1 > 16) + 1);
}

/* @draft 0x0075DE27 ff7 func_0075DE27 */
int func_0075DE27(void)
{
    int local_4i;

    local_4i = D_00DAE0C3 & 0x7f;
    return local_4i * ((local_4i > 16) + 1);
}

/* @draft 0x0075DE4E ff7 func_0075DE4E */
int func_0075DE4E(void)
{
    return D_00DAE0C3 & 0x80 ? 1 : 0;
}

/* @draft 0x0075DE65 ff7 func_0075DE65 */
int func_0075DE65(void)
{
    return D_00DAE0C2;
}

/* @draft 0x0075DE71 ff7 func_0075DE71 */
int func_0075DE71(void)
{
    return D_00DB2049 & 1;
}

/* @draft 0x0075DE80 ff7 func_0075DE80 */
int func_0075DE80(void)
{
    return 1;
}

/* @draft 0x0075DE8A ff7 func_0075DE8A */
int func_0075DE8A(void)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    for (local_8a = 0; local_8a < 3; local_8a++) {
        local_4i += D_00DB1818[local_8a] != 255;
    }
    return local_4i > 1;
}

/* @draft 0x0075DEDC ff7 func_0075DEDC */
int func_0075DEDC(void)
{
    return 1;
}
