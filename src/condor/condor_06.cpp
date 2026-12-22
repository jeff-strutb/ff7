#include "game.h"

/* @draft 0x005FD310 ff7 func_005FD310 */
void func_005FD310(void)
{
    s16 local_30k;
    s16 local_2Ck;
    s16 local_28i;
    s16 local_24g;
    s16 local_20d;
    S_005FD310_m1C *local_1Ch;
    int *local_18c;
    s16 local_14p;
    s16 local_10a;
    S_0040AA70_m8 *local_Cj;
    s16 local_8h;
    S_005FD310_m4 *local_4i;

    local_1Ch = (S_005FD310_m1C *)D_00C66380;
    local_18c = &D_00C52030[0].f00;
    D_00C532A4 = D_00CAE348;
    D_00C53C88 = 0;
    D_00C66908 = D_00C53C88;
    D_00C66318 = D_00C66908;
    if (D_00C532A4 > 7) {
        local_8h = 96;
        D_00C6694C = 256;
        D_00C66950 = (D_00C532A4 / 7 + 1) * 32 + 16;
    } else {
        local_8h = D_00C532A4 / 2 * 32;
        D_00C6694C = D_00C532A4 * 32 + 32;
        if (!(D_00C532A4 & 1)) {
            local_8h -= 16;
            D_00C6694C -= 16;
        }
        D_00C66950 = 48;
    }
    if (D_00C66300 != 3) {
        local_2Ck = D_00CAE370;
        local_30k = D_00CAE372;
    } else {
        local_2Ck = D_00C66918;
        local_30k = D_00C6691A;
    }
    if (local_2Ck - D_00C521B0 - local_8h <= 64) {
        local_2Ck = D_00C521B0 + local_8h + 64;
    } else if (local_2Ck + D_00C6694C - D_00C521B0 - local_8h >= 272) {
        local_2Ck = D_00C521B0 + 320 - D_00C6694C + local_8h + (-8);
    }
    local_10a = local_2Ck - 256 - local_8h;
    local_20d = local_10a;
    local_14p = local_30k - 496;
    local_24g = local_14p;
    D_00C644A4 = local_2Ck - local_8h - 16;
    D_00C644A8 = local_30k - 16;
    for (local_28i = 0; local_28i < D_00C532A4; local_28i++) {
        local_4i = (S_005FD310_m4 *)*local_18c;
        if (((int)local_4i - (int)&D_00CAE388[0].f00) / 120 == D_00C5202C) {
            D_00C66318 = local_28i;
        }
        local_1Ch->f08 = local_4i->f50;
        local_1Ch->f00 = local_1Ch->f08;
        local_1Ch->f0A = local_4i->f52;
        local_1Ch->f02 = local_1Ch->f0A;
        local_1Ch->f0C = local_4i->f54;
        local_1Ch->f04 = local_1Ch->f0C;
        local_1Ch->f18 = (S_005FD310_m4 *)*local_18c;
        local_1Ch->f1E = ((int)local_4i - (int)&D_00CAE388[0].f00) / 120;
        local_1Ch->f20 = local_4i->f62;
        local_1Ch->f22 = local_4i->f34;
        func_005FC49B(local_4i->f48, local_4i->f4A, local_10a + 256, local_14p + 512);
        local_1Ch->f24 = D_00C6697C;
        local_1Ch->f26 = D_00C66980;
        local_1Ch->f29 = 0;
        local_1Ch->f28 = 0;
        local_1Ch->f10 = local_10a;
        local_1Ch->f12 = local_14p;
        local_4i->f54 = D_00C66958 - 80;
        local_4i->f62 = 0;
        local_10a += 32;
        if (local_28i == 6 || local_28i == 13) {
            local_10a = local_20d;
            local_14p += 32;
        }
        local_1Ch++;
        local_18c += 2;
    }
    D_00C53C90 = 15;
    D_00CAE354 = 1;
    func_00609D1C();
    D_00CB048C = D_00C5202C;
    local_1Ch = (S_005FD310_m1C *)(D_00C66318 * 44 + (int)D_00C66380);
    D_00C5202C = ((int)local_1Ch->f18 - (int)&D_00CAE388[0].f00) / 120;
    func_00609232(D_00CAE388[D_00C5202C].f06, D_00C5202C);
    func_0060983D();
    while (!D_00C53C88) {
        func_0065FE40((int)D_00CB04E0);
        func_005FD8C8((S_00663133_8 *)&D_00C53C60[0].f00, (int)D_00C52130);
        func_005F7D0B();
        func_005FB6C4();
        func_005FF2AE();
        func_005F81BA();
        local_Cj = func_00675C8B();
        local_Cj->f28 += 1.0;
        local_Cj->f40 += 1.0;
        func_006600F6(local_Cj);
        func_005F4E81(local_Cj);
    }
}

/* @draft 0x005FD7A2 ff7 func_005FD7A2 */
s16 func_005FD7A2(void)
{
    if (D_00C53C84 == 1) {
        return 1;
    }
    if (D_00C5202C != -1) {
        func_0060983D();
        D_00C66300 = 2;
        D_00CADFE0 = 0;
        D_00CB047C = 0xfff8;
        D_00CADE8C = D_00CB047C;
        D_00CB0480 = 1;
        D_00CADE88 = D_00CB0480;
        func_00609D1C();
        func_005FE770();
    }
    return 0;
}

/* @draft 0x005FD815 ff7 func_005FD815 */
void func_005FD815(void)
{
    D_00C5202C = 0xffff;
    D_00C52170 = 256;
    D_00C521A0 = 0;
}

/* @draft 0x005FD837 ff7 func_005FD837 */
void func_005FD837(void)
{
    D_00C66300 = 1;
    func_00609CF9();
    D_00C5202C = 0xffff;
    D_00C52150 = 1;
}

/* @draft 0x005FD85D ff7 func_005FD85D */
void func_005FD85D(void)
{
    func_005FB3C6(1, 4);
    func_005FB3C6(0, 1);
    func_005FB3C6(0, 2);
    func_005FB3C6(0, 3);
    D_00CAE380 = D_00C521B0;
    D_00C532A0 = D_00C521B4;
    D_00C53C90 = 14;
    D_00C521B0 = 0;
    D_00C521B4 = 6;
}

/* @draft 0x005FD8C8 ff7 func_005FD8C8 */
int func_005FD8C8(S_00663133_8 *arg0, int arg1)
{
    s16 local_10i;
    int local_Cd;
    int local_8e;
    S_005FD8C8_m4 *local_4i;

    local_Cd = 0;
    func_005FAD44();
    D_00C64530 = D_00CB0980 << 15 | D_00CB0988 << 14 | D_00CB098C << 13 | D_00CB0984 << 12 | D_00CB09B4 * 0x800 | D_00CB09B8 * 256 | D_00CB0994 * 128 | D_00CB09A0 * 64 | D_00CB0998 * 32 | D_00CB099C * 16 | D_00CB09A4 * 8 | D_00CB09A8 * 2 | D_00CB09AC * 4 | D_00CB09B0;
    D_00C66304 = D_00C64530 ^ D_00C662FC;
    D_00C66304 &= D_00C64530;
    D_00C662FC = D_00C64530;
    if ((D_00C64530 & 0x90f) == 0x90f) {
        local_Cd = 1;
    }
    if (D_00CADEBC) {
        local_Cd = D_00CADEBC;
    }
    D_00C662F8 = 0;
    if (D_00C64530 & 0xf00f) {
        if (D_00C66304 & 0xf00f) {
            D_00CADE68 = 10;
            D_00C662F8 = D_00C66304;
        }
        D_00CADE68--;
        if (D_00CADE68 < 0) {
            D_00CADE68 = 3;
            D_00C662F8 = D_00C64530 & 0xf00f;
        }
    } else {
        D_00CADE68 = 10;
    }
    if (D_00C53C90) {
        func_005FC8DF();
    } else if (D_00C6449C) {
        if (D_00C66304 & 0xa0) {
            if (D_00C66304 & 0x20) {
                D_00C52A60 = 0;
            } else {
                D_00C52A60 = 1;
            }
            local_4i = (S_005FD8C8_m4 *)(D_00C644EC * 120 + (int)&D_00CAE388[0].f00);
            func_005FC49B(D_00CAE370, D_00CAE372, local_4i->f48, local_4i->f4A);
            D_00C66988 = D_00C6697C;
            D_00C6698C = D_00C66980;
            D_00C53C90 = 2;
            func_005FC30F();
        }
        if (D_00C66304 & 0x50) {
            D_00CAE354 = 0;
            D_00C6449C = 0;
            func_00609CF9();
            func_00609232(D_00CAE388[D_00C5202C].f06, D_00C5202C);
        }
    } else {
        if (D_00C66304 & 0x20) {
            switch (D_00C66300) {
            case 3:
                if (D_00CAE34C) {
                    D_00CAE34C = 0;
                    func_005FB3C6(1, 4);
                    D_00C66908 = 0;
                    func_0060333D();
                    if (D_00C66908 != 2) {
                        func_005FD815();
                        D_00CAE354 = 1;
                        D_00CB0468 = 30;
                        D_00C646CE = 0xfff8;
                        D_00C646D0 = -24 - D_00CB0468 / 4 % 3;
                        D_00C53C90 = 3;
                        D_00C66300 = 1;
                        func_005FC49B(D_00C66918, D_00C6691A, D_00CAE370, D_00CAE372);
                        D_00C66988 = D_00C6697C;
                        D_00C6698C = D_00C66980;
                        func_005FC30F();
                    }
                } else {
                    func_005FB3C6(3, 4);
                }
                break;
            case 2:
                func_005FB3C6(1, 4);
                func_005FB3C6(0, 1);
                func_005FB3C6(0, 2);
                func_005FB3C6(0, 3);
                func_006031A0();
                break;
            case 1:
                if (D_00C5202C != -1) {
                    func_005FB3C6(1, 4);
                    local_10i = func_0060296D((S_0060296D_8 *)&D_00CAE370);
                    if (D_00CAE348) {
                        if (D_00CAE348 == 1) {
                            if (D_00CAE388[D_00C5202C].f06 < 16) {
                                func_005FD7A2();
                            }
                        } else {
                            func_005FD310();
                        }
                    }
                } else {
                    D_00C5219C = 192;
                    if (D_00CAE34C) {
                        D_00C52194++;
                    } else {
                        func_005FB3C6(3, 4);
                    }
                }
            }
        }
        if (D_00C66304 & 0x40) {
            if (D_00C53C84 == 1) {
                func_005FB3C6(1, 4);
                D_00C53C90 = 10;
                D_00CAE354 = 1;
                D_00C5202C = 0xffff;
                func_00609D1C();
                D_00CADE88 = 16;
                D_00C6462E = D_00C521B0 + 48;
                D_00C64630 = D_00C521B4 + D_00CADE88 + 76;
                D_008F7B70 = 13;
                func_00609232(-1, 0);
            } else {
                switch (D_00C66300) {
                case 2:
                    func_005FB3C6(4, 4);
                    D_00C66300 = 1;
                    func_00609CF9();
                    break;
                case 3:
                    func_005FB3C6(4, 4);
                    D_00C53C90 = 2;
                    func_005FC49B(D_00C66918, D_00C6691A, D_00CAE370, D_00CAE372);
                    D_00C66988 = D_00C6697C;
                    D_00C6698C = D_00C66980;
                    func_005FC30F();
                }
            }
        }
        if (D_00C66300 <= 1) {
            D_00CAE34C = 0;
            if (D_00C64530 & 0xf000) {
                func_005FE6E1();
                if (D_00C64530 & 0x80) {
                    func_005FE6E1();
                }
                func_005FE5AC();
                func_005FD815();
                D_00C52150 = 1;
            } else {
                D_00CADE6C = 0;
                if (D_00C52150 == 1) {
                    D_00C52150 = 0;
                    D_00C5202C = func_0060296D((S_0060296D_8 *)&D_00CAE370);
                    func_0060983D();
                    D_00CADD40 = D_00CAE370;
                    D_00CADD42 = D_00CAE372;
                    if (D_00C5202C != -1 && !D_00CAE388[D_00C5202C].f00) {
                        D_00C5202C = 0xffff;
                    }
                    if (D_00C5202C != -1) {
                        if (D_00C5202C >= 20) {
                            D_00C64498 = 1;
                        } else {
                            D_00C64498 = 0;
                        }
                        local_8e = 0;
                        local_10i = D_00CAE388[D_00C5202C].f48;
                        if (local_10i < D_00CADD40) {
                            local_8e |= 0x8000;
                        }
                        if (local_10i > D_00CADD40) {
                            local_8e |= 0x2000;
                        }
                        local_10i = D_00CAE388[D_00C5202C].f4A;
                        if (local_10i < D_00CADD42) {
                            local_8e |= 0x1000;
                        }
                        if (local_10i > D_00CADD42) {
                            local_8e |= 0x4000;
                        }
                        D_00CADD40 = D_00CAE370;
                        D_00CADD42 = D_00CAE372;
                        if (local_8e) {
                            func_005FE83F(local_8e);
                        }
                        D_00CAE370 = D_00CAE388[D_00C5202C].f48;
                        D_00CAE372 = D_00CAE388[D_00C5202C].f4A;
                    }
                }
                func_005FE5AC();
                if (D_00C5202C != -1) {
                    D_00CADD40 = D_00CAE370;
                    D_00CADD42 = D_00CAE372;
                    local_8e = 0;
                    local_10i = D_00CAE388[D_00C5202C].f48;
                    if (local_10i < D_00CADD40) {
                        local_8e |= 0x8000;
                    }
                    if (local_10i > D_00CADD40) {
                        local_8e |= 0x2000;
                    }
                    local_10i = D_00CAE388[D_00C5202C].f4A;
                    if (local_10i < D_00CADD42) {
                        local_8e |= 0x1000;
                    }
                    if (local_10i > D_00CADD42) {
                        local_8e |= 0x4000;
                    }
                    D_00CADD40 = D_00CAE370;
                    D_00CADD42 = D_00CAE372;
                    if (local_8e) {
                        func_005FE83F(local_8e);
                    }
                    D_00CAE370 = D_00CAE388[D_00C5202C].f48;
                    D_00CAE372 = D_00CAE388[D_00C5202C].f4A;
                }
            }
        } else if (D_00C66300 == 2) {
            if (D_00C662F8 & 0x1000) {
                func_005FB3C6(1, 4);
                if (!D_00CADFE0) {
                    D_00CADFE0 = D_00C66984;
                    D_00CADE88 = D_00CB0480 + D_00C66984 * 16;
                }
                D_00CADFE0--;
                D_00CADE88 -= 16;
            }
            if (D_00C662F8 & 0x4000) {
                func_005FB3C6(1, 4);
                if (D_00CADFE0 == D_00C66984 - 1) {
                    D_00CADFE0 = 0xffff;
                    D_00CADE88 = D_00CB0480 - 16;
                }
                D_00CADFE0++;
                D_00CADE88 += 16;
            }
        } else {
            D_00CAE34C = 0;
            if (D_00C64530 & 0xf000) {
                func_005FE6E1();
                if (D_00C64530 & 0x80) {
                    func_005FE6E1();
                }
                D_00C66960 = 3;
            } else {
                D_00CADE6C = 0;
                D_00CAE384 = func_0060296D((S_0060296D_8 *)&D_00C66918);
                if (D_00CAE384 != -1) {
                    D_00C66918 = D_00CAE388[D_00CAE384].f48;
                    D_00C6691A = D_00CAE388[D_00CAE384].f4A;
                    if (D_00C5202C == D_00CAE384) {
                        D_00C66960 = 4;
                    } else if (D_00CAE388[D_00CAE384].f06 <= 15) {
                        if (D_00CAE388[D_00C5202C].f06 == 12) {
                            D_00C66960 = 2;
                        } else {
                            D_00C66960 = 3;
                        }
                    } else {
                        D_00C66960 = 0;
                    }
                } else {
                    D_00C66960 = 3;
                }
            }
            if (!D_00C53C90) {
                func_005FE688();
            }
        }
        if (D_00C66304 & 0x800 && (!D_00C53C90 && D_00C53C84 != 1)) {
            func_005FB3C6(1, 4);
            D_00C53C90 = 9;
            D_00C53C5C = D_00C52184;
            if (D_00CB09F0) {
                D_00CB09F0 = 0;
            } else {
                D_00CB09F0 = 1;
            }
            func_00609D3F();
            D_00CB0464 = D_00CB0488;
            func_0060916C();
            func_005FB3C6(0, 1);
            func_005FB3C6(0, 2);
            func_005FB3C6(0, 3);
            D_00C66968 = D_00CAE370 - D_00C521B0;
            D_00C6696C = D_00CAE372 - D_00C521B4;
            D_00CAE370 = D_00C521B0 + 160;
            D_00CAE372 = D_00C521B4 + 104;
        }
        if (D_00C66304 & 0x100 && (D_00C66300 <= 1 && (!D_00C53C90 && D_00C53C84 != 1))) {
            func_005FD85D();
        }
        if (D_00C66304 & 1) {
            func_005FB3C6(1, 4);
            if (D_00C66964 > 1) {
                D_00C66964--;
            }
        }
        if (D_00C66304 & 2) {
            func_005FB3C6(1, 4);
            if (D_00C66964 < 4) {
                D_00C66964++;
            }
        }
        if (D_00C66304 & 4) {
            func_005FB3C6(1, 4);
            if (D_00C66964 > 1) {
                D_00C66964--;
            }
        }
        if (D_00C66304 & 8) {
            func_005FB3C6(1, 4);
            if (D_00C66964 < 4) {
                D_00C66964++;
            }
        }
    }
    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)arg0);
    return local_Cd;
}

/* @draft 0x005FE5AC ff7 func_005FE5AC */
s16 func_005FE5AC(void)
{
    s16 local_Cb[2];
    s16 local_8;
    s16 local_4i;

    if (D_00C53C90) {
        return 1;
    }
    if (D_00C6449C) {
        return 1;
    }
    if (D_00C5202C != -1) {
        return 1;
    }
    if (D_00C52180 >= 20) {
        return 1;
    }
    if (D_00C53C84 == 1) {
        if (D_00CAE372 >= 672) {
            return 1;
        }
    } else if (D_00CAE372 >= D_00C52198) {
        return 1;
    }
    local_Cb[0] = D_00CAE370;
    local_Cb[1] = 0x400 - D_00CAE372;
    local_8 = 0xffd8;
    local_4i = func_00606E90(0, (S_00606E90_C *)(int)local_Cb);
    if (local_4i == 1) {
        return 1;
    }
    D_00CAE34C = 1;
    return 0;
}

/* @draft 0x005FE688 ff7 func_005FE688 */
s16 func_005FE688(void)
{
    s16 local_Cb[2];
    s16 local_8;
    s16 local_4i;

    local_Cb[0] = D_00C66918;
    local_Cb[1] = 0x400 - D_00C6691A;
    local_8 = 0xffd8;
    local_4i = func_00606FA2(0, (S_00606FA2_C *)(int)local_Cb);
    if (local_4i == 1) {
        return 1;
    }
    D_00CAE34C = 1;
    return 0;
}

/* @draft 0x005FE6E1 ff7 func_005FE6E1 */
s16 func_005FE6E1(void)
{
    D_00CADE6C++;
    if (D_00CADE6C > 16) {
        D_00CADE6C = 16;
    }
    func_005FE83F(D_00C64530);
    if (D_00CADE6C <= 2) {
        return 0;
    }
    func_005FE83F(D_00C64530);
    if (D_00CADE6C <= 3) {
        return 0;
    }
    func_005FE83F(D_00C64530);
    func_005FE83F(D_00C64530);
    return 0;
}

/* @draft 0x005FE770 ff7 func_005FE770 */
void func_005FE770(void)
{
    switch (D_00CAE388[D_00C5202C].f13) {
    case 0:
        D_00C66984 = 1;
        D_00C66358 = 2;
        break;
    case 1:
        D_00C66984 = 1;
        D_00C66358 = 3;
        break;
    case 2:
        D_00C66984 = 1;
        D_00C66358 = 3;
        break;
    case 3:
    case 4:
        D_00C66984 = 2;
        D_00C66358 = 5;
        D_00C66360 = 2;
        break;
    case 5:
        D_00C66984 = 1;
        D_00C66358 = 3;
        break;
    case 6:
        D_00C66984 = 2;
        D_00C66358 = 3;
        D_00C66360 = 0;
        break;
    case 7:
        D_00C66984 = 0;
        break;
    default:
        D_00C66984 = 0;
    }
}

/* @draft 0x005FE83F ff7 func_005FE83F */
void func_005FE83F(int arg0)
{
    S_005FE88B_C *local_4i;

    if (!D_00C6449C) {
        local_4i = (S_005FE88B_C *)&D_00C66918;
    } else {
        local_4i = (S_005FE88B_C *)&D_00CAE370;
    }
    if (D_00C66300 != 3 && !D_00C53C90) {
        local_4i = (S_005FE88B_C *)&D_00CAE370;
    }
    func_005FE88B(arg0, local_4i);
}

/* @draft 0x005FE88B ff7 func_005FE88B */
void func_005FE88B(int arg0, S_005FE88B_C *arg1)
{
    s16 local_18[2];
    int unused_14a;
    int local_10e;
    int local_Cg;
    s16 local_8g;
    s16 local_4i;

    if (!D_00CB0958) {
        local_18[0] = arg1->f00 - D_00C521B0;
        local_18[1] = arg1->f02 - D_00C521B4;
        if (arg0 & 0x1000) {
            local_Cg = 0;
            if (local_18[1] > 104) {
                local_Cg++;
            } else {
                D_00C521B4--;
                if (D_00C521B4 > 0x8000) {
                    D_00C521B4 = 0;
                    local_Cg++;
                } else {
                    D_00C662EC++;
                }
            }
            if (local_Cg) {
                local_18[1]--;
                if (local_18[1] < 0) {
                    local_18[1] = 0;
                }
            }
        }
        if (arg0 & 0x4000) {
            local_Cg = 0;
            if (local_18[1] < 104) {
                local_Cg++;
            } else {
                D_00C521B4++;
                if (D_00C521B4 > 804) {
                    D_00C521B4 = 804;
                    local_Cg++;
                } else {
                    D_00C662EC--;
                }
            }
            if (local_Cg) {
                local_18[1]++;
                if (local_18[1] >= 204) {
                    local_18[1] = 204;
                }
            }
        }
        if (arg0 & 0x8000) {
            local_Cg = 0;
            if (local_18[0] > 160) {
                local_Cg++;
            } else {
                D_00C521B0--;
                if (D_00C521B0 > 0x8000) {
                    D_00C521B0 = 0;
                    D_00C662E8 &= ~0x7;
                    local_Cg++;
                } else {
                    D_00C662E8++;
                }
            }
            if (local_Cg) {
                local_18[0]--;
                if (local_18[0] < 0) {
                    local_18[0] = 0;
                }
            }
        }
        if (arg0 & 0x2000) {
            local_Cg = 0;
            if (local_18[0] < 160) {
                local_Cg++;
            } else {
                D_00C521B0++;
                if (D_00C521B0 > 192) {
                    D_00C521B0 = 192;
                    D_00C662E8 &= ~0x7;
                    local_Cg++;
                } else {
                    D_00C662E8--;
                }
            }
            if (local_Cg) {
                local_18[0]++;
                if (local_18[0] >= 320) {
                    local_18[0] = 320;
                }
            }
        }
        arg1->f00 = local_18[0] + D_00C521B0;
        arg1->f02 = local_18[1] + D_00C521B4;
    } else {
        local_18[0] = arg1->f00 - D_00C521B0;
        local_18[1] = arg1->f02 - D_00C521B4;
        local_4i = D_00C521B0;
        local_8g = D_00C521B4;
        if (arg0 & 0x1000) {
            local_Cg = 0;
            local_10e = D_00CB0970;
            if (local_18[1] > 104) {
                local_Cg++;
            } else {
                local_8g -= D_00CB0970;
                if (local_8g < 0) {
                    local_10e = 0 - local_8g;
                    D_00C662EC += local_10e;
                    local_8g = 0;
                    local_Cg++;
                } else {
                    D_00C662EC += D_00CB0970;
                }
            }
            if (local_Cg) {
                local_18[1] -= local_10e;
                if (local_18[1] < 0) {
                    local_18[1] = 0;
                }
            }
            D_00C521B4 = local_8g;
        }
        if (arg0 & 0x4000) {
            local_Cg = 0;
            local_10e = D_00CB0970;
            if (local_18[1] < 104) {
                local_Cg++;
            } else {
                D_00C521B4 += D_00CB0970;
                if (D_00C521B4 > 804) {
                    local_10e = D_00C521B4 - 804;
                    D_00C662EC += local_10e;
                    D_00C521B4 = 804;
                    local_Cg++;
                } else {
                    D_00C662EC -= D_00CB0970;
                }
            }
            if (local_Cg) {
                local_18[1] += local_10e;
                if (local_18[1] >= 204) {
                    local_18[1] = 204;
                }
            }
        }
        if (arg0 & 0x8000) {
            local_Cg = 0;
            local_10e = D_00CB096C;
            if (local_18[0] > 160) {
                local_Cg++;
            } else {
                local_4i -= D_00CB096C;
                if (local_4i < 0) {
                    local_10e = 0 - local_4i;
                    local_4i = 0;
                    D_00C662E8 &= ~0x7;
                    D_00C662E8 += local_10e;
                    local_Cg++;
                } else {
                    D_00C662E8 += D_00CB096C;
                }
            }
            if (local_Cg) {
                local_18[0] -= local_10e;
                if (local_18[0] < 0) {
                    local_18[0] = 0;
                }
            }
            D_00C521B0 = local_4i;
        }
        if (arg0 & 0x2000) {
            local_Cg = 0;
            local_10e = D_00CB096C;
            if (local_18[0] < 160) {
                local_Cg++;
            } else {
                D_00C521B0 += D_00CB096C;
                if (D_00C521B0 > 192) {
                    local_10e = D_00C521B0 - 192;
                    D_00C662EC += local_10e;
                    D_00C521B0 = 192;
                    D_00C662E8 &= ~0x7;
                    local_Cg++;
                } else {
                    D_00C662E8 -= D_00CB096C;
                }
            }
            if (local_Cg) {
                local_18[0] += local_10e;
                if (local_18[0] >= 320) {
                    local_18[0] = 320;
                }
            }
        }
        arg1->f00 = local_18[0] + D_00C521B0;
        arg1->f02 = local_18[1] + D_00C521B4;
    }
}

/* @draft 0x005FEED0 ff7 func_005FEED0 */
void func_005FEED0(int arg0)
{
    int local_10i;
    int local_Cd;
    s16 local_8e;
    s16 local_4i;

    if (!D_00CB0958) {
        if (arg0 & 0x1000) {
            D_00C521B4--;
            if (D_00C521B4 > 0x8000) {
                D_00C521B4 = 0;
                local_Cd++;
            } else {
                D_00C662EC++;
            }
        }
        if (arg0 & 0x4000) {
            D_00C521B4++;
            if (D_00C521B4 > 804) {
                D_00C521B4 = 804;
                local_Cd++;
            } else {
                D_00C662EC--;
            }
        }
        if (arg0 & 0x8000) {
            D_00C521B0--;
            if (D_00C521B0 > 0x8000) {
                D_00C521B0 = 0;
                D_00C662E8 &= ~0x7;
                local_Cd++;
            } else {
                D_00C662E8++;
            }
        }
        if (arg0 & 0x2000) {
            D_00C521B0++;
            if (D_00C521B0 > 192) {
                D_00C521B0 = 192;
                D_00C662E8 &= ~0x7;
                local_Cd++;
            } else {
                D_00C662E8--;
            }
        }
    } else {
        local_8e = D_00C521B4;
        local_4i = D_00C521B0;
        if (arg0 & 0x1000) {
            local_10i = D_00CB0970;
            local_8e -= D_00CB0970;
            if (local_8e < 0) {
                local_10i = 0 - local_8e;
                local_8e = 0;
                D_00C662EC += local_10i;
                local_Cd++;
            } else {
                D_00C662EC += D_00CB0970;
            }
            D_00C521B4 = local_8e;
        }
        if (arg0 & 0x4000) {
            D_00C521B4 += D_00CB0970;
            if (D_00C521B4 > 804) {
                local_10i = D_00C521B4 - 804;
                D_00C521B4 = 804;
                D_00C662EC -= local_10i;
                local_Cd++;
            } else {
                D_00C662EC -= D_00CB0970;
            }
        }
        if (arg0 & 0x8000) {
            local_4i -= D_00CB096C;
            if (local_4i < 0) {
                local_10i = 0 - local_4i;
                local_4i = 0;
                D_00C662E8 &= ~0x7;
                D_00C662E8 += local_10i;
                local_Cd++;
            } else {
                D_00C662E8 += D_00CB096C;
            }
            D_00C521B0 = local_4i;
        }
        if (arg0 & 0x2000) {
            D_00C521B0 += D_00CB096C;
            if (D_00C521B0 > 192) {
                D_00C521B0 = 192;
                local_10i = D_00C521B0 - 192;
                D_00C662E8 &= ~0x7;
                D_00C662E8 -= local_10i;
                local_Cd++;
            } else {
                D_00C662E8 -= D_00CB096C;
            }
        }
    }
}
