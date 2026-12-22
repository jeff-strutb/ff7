#include "game.h"

/* @draft 0x0070E8D0 ff7 func_0070E8D0 */
void func_0070E8D0(void)
{
    S_0070E8D0_m14 *local_14i;
    int local_10d;
    int local_Cf;
    u8 *local_8f;
    u8 local_4i;

    local_8f = func_0041F4CE();
    local_Cf = 0;
    local_10d = 0;
    do {
        local_14i = func_0041F565();
        if (local_14i && (local_14i->f04 & 0x80 && local_14i->f00 < 59)) {
            if (local_8f) {
                local_4i = local_8f[42] & 0x80 || local_8f[54] & 0x80;
            }
            if (D_00913BF0[local_14i->f00].f08) {
                switch (local_14i->f00) {
                case 57:
                    func_0073B9CA(1);
                    func_0070EDC4(0);
                    break;
                case 14:
                    func_0073B9CA(4);
                    func_0070EE83();
                    break;
                default:
                    if (local_4i && D_00913BF0[local_14i->f00].f08 & 2) {
                        switch (local_14i->f00) {
                        case 39:
                            local_Cf = -1;
                            local_10d = 0;
                            break;
                        case 13:
                            local_Cf = 8;
                            local_10d = 2;
                            break;
                        default:
                            local_Cf = 0;
                            local_10d = -3;
                        }
                        D_00DC5B20[0].f00 = D_00913BF0[local_14i->f00].f00 + local_Cf;
                        D_00DC5B20[0].f04 = D_00913BF0[local_14i->f00].f04 + local_10d;
                        func_0073B9CA(1);
                        func_0070EDC4(func_0070ED5A(D_00DC5CDC, D_00DC5B20[0].f00, D_00DC5B20[0].f04));
                    } else if (D_00913BF0[local_14i->f00].f08 & 1 && !local_4i) {
                        D_00DC5B20[0].f00 = D_00913BF0[local_14i->f00].f00 + local_Cf;
                        D_00DC5B20[0].f04 = D_00913BF0[local_14i->f00].f04 + local_10d;
                        func_0073B9CA(1);
                        func_0070EDC4(func_0070ED5A(D_00DC5CDC, D_00DC5B20[0].f00, D_00DC5B20[0].f04));
                    }
                }
            }
        }
    } while (local_14i);
}

/* @draft 0x0070EB0B ff7 func_0070EB0B */
void func_0070EB0B(void)
{
    D_00913594 = 0;
    D_00DC5CDC = 2;
    D_00DC5B20[0].f00 = 0;
    D_00DC5B20[0].f04 = 0;
    D_00DC5B20[0].f10 = 0;
    D_00DC5B20[0].f14 = 0;
    D_00DC5B20[0].f08 = 10;
    D_00DC5B20[0].f0C = 9;
    D_00DC5B20[0].f18 = 10;
    D_00DC5B20[0].f1C = 9;
    D_00DC5B20[0].f28 = 0;
    D_00DC5B20[0].f2C = 0;
    D_00DC5B20[0].f20 = 0;
    D_00DC5B20[0].f24 = 0;
    D_00DC5B20[0].f30 = 0;
    D_00DC5B20[0].f34 = 0;
    D_00DC5B58 = 0;
    D_00DC5B5C = 0;
    D_00DC5B68 = 0;
    D_00DC5B6C = 0;
    D_00DC5B60 = 1;
    D_00DC5B64 = 4;
    D_00DC5B70 = 1;
    D_00DC5B74 = 4;
    D_00DC5B80 = 0;
    D_00DC5B84 = 1;
    D_00DC5B78 = 0;
    D_00DC5B7C = 0;
    D_00DC5B88 = 0;
    D_00DC5B8C = 0;
    if (D_00DC5CE0 == 6) {
        func_0070EC9A(6);
    }
    if (D_00DC5CE0 == 7) {
        func_0070EC9A(7);
    }
    if (D_00DC5CE0 >= 100) {
        D_00DC5CE0 = 9;
        func_006B7D53(1);
    } else {
        func_006B7D53(0);
    }
    func_0070ECD1();
    func_0041F5E8();
    func_0070FE9E();
}

/* @draft 0x0070EC9A ff7 func_0070EC9A */
void func_0070EC9A(int arg0)
{
    int local_4i;

    local_4i = (int)D_009135B8;
    *(Block132 *)((char *)D_00DB1374 + arg0 * 132) = *(Block132 *)((char *)local_4i + arg0 * 132);
}

/* @draft 0x0070ECD1 ff7 func_0070ECD1 */
void func_0070ECD1(void)
{
    int local_4i;

    local_4i = 0;
    for (D_00DC5CD8 = local_4i; local_4i < 15; local_4i++, D_00DC5CD8++) {
        D_00DC5BD8[local_4i] = *(u8 *)((char *)D_00913378 + D_00DC5CE0 * 12 + local_4i);
        if (*(u8 *)((char *)D_00913378 + D_00DC5CE0 * 12 + local_4i) == 255) {
            D_00DC5BD9[local_4i] = 255;
            if (local_4i > 8) {
                D_00DC5CD8 = 8;
            }
            break;
        }
    }
}

/* @draft 0x0070ED5A ff7 func_0070ED5A */
int func_0070ED5A(int arg0, int arg1, int arg2)
{
    int local_4i;

    switch (arg0) {
    case 0:
        local_4i = *(u8 *)((char *)D_009134D8 + arg1 + arg2 * 10);
        break;
    case 1:
        local_4i = *(u8 *)((char *)D_00913538 + arg1 + arg2 * 10);
        break;
    case 2:
        local_4i = *(u8 *)((char *)D_00913430 + arg1 + arg2 * 10);
    }
    return local_4i;
}

/* @draft 0x0070EDC4 ff7 func_0070EDC4 */
void func_0070EDC4(u8 arg0)
{
    if (D_00DC5CE0 != 9) {
        if (D_00DC5CD8 != 8) {
            D_00DC5BD8[D_00DC5CD8] = arg0;
            D_00DC5CD8++;
            D_00DC5BD8[D_00DC5CD8] = 255;
        } else {
            D_00DC5BD8[D_00DC5CD8] = arg0;
            D_00DC5BD9[D_00DC5CD8] = 255;
        }
    } else if (D_00DC5CD8 != 5) {
        D_00DC5BD8[D_00DC5CD8] = arg0;
        D_00DC5CD8++;
        D_00DC5BD8[D_00DC5CD8] = 255;
    } else {
        D_00DC5BD8[D_00DC5CD8] = arg0;
        D_00DC5BD9[D_00DC5CD8] = 255;
    }
}

/* @draft 0x0070EE83 ff7 func_0070EE83 */
void func_0070EE83(void)
{
    if (!D_00DC5CD8) {
    } else if (D_00DC5CE0 != 9) {
        if (D_00DC5CD8 != 8) {
            D_00DC5CD8--;
            D_00DC5BD8[D_00DC5CD8] = 255;
        } else if (D_00DC5BD8[D_00DC5CD8] == 255) {
            D_00DC5CD8--;
            D_00DC5BD8[D_00DC5CD8] = 255;
        } else {
            D_00DC5BD8[D_00DC5CD8] = 255;
        }
    } else if (D_00DC5CD8 != 5) {
        D_00DC5CD8--;
        D_00DC5BD8[D_00DC5CD8] = 255;
    } else if (D_00DC5BD8[D_00DC5CD8] == 255) {
        D_00DC5CD8--;
        D_00DC5BD8[D_00DC5CD8] = 255;
    } else {
        D_00DC5BD8[D_00DC5CD8] = 255;
    }
}

/* WHAT IT DOES: Draws the screen where a name is typed in and handles its input, for one frame.
 * HOW: Fades in and out, moves the cursor over the letters or over the four choices beside them, and
 *      draws both for the 640 by 480 or the 320 by 240 screen. The choice that ends it copies the name to
 *      the character's record, or to D_00DB20C4 for number 9.
 * Entry: frame counter, for the blinking. Exit: nothing; D_00DC5BD0 becomes -1 when the screen has faded
 *      out. */
/* @implements 0x0070EF7E ff7 func_0070EF7E */
void func_0070EF7E(int arg0)
{
    int local_10g;
    int local_Cg;
    int local_8i[2];

    if (!D_00DC5BD0) {
        if (!func_00718D70(-10)) {
            D_00DC5BD0 = 1;
        }
    } else {
        if (D_00DC5BD0 == 2 && func_00718D70(10) == 255) {
            D_00DC5BD0 = -1;
        }
    }
    if (D_00DB28F4 != 1) {
        if (D_00DC5BD0 == 1) {
            local_Cg = D_00DC5B20[D_00913594].f00;
            func_006EAF72((S_006EAF72_8 *)(D_00913594 * 56 + (int)&D_00DC5B20[0].f00));
            if (D_00DC59E8) {
                func_0070E8D0();
            }
            if (func_006EB5B1(4)) {
                func_0073B9CA(1);
            } else {
                if (func_006EB5B1(8)) {
                    func_0073B9CA(1);
                }
            }
            if (D_00DC5CDC == 2 && D_00DC5B20[0].f04 > 6) {
                D_00DC5B20[0].f04 = 6;
            }
            switch (D_00913594) {
            case 0:
                func_006E1578(D_00DC5B20[D_00913594].f00 * 33 + 33, D_00DC5B20[D_00913594].f04 * 34 + 214, 0x3dcccccd);
                if (func_006EB572(0x2000, 4) && (local_Cg == D_00DC5B20[D_00913594].f00 && !func_006EB4D7(0x5000, 3))) {
                    func_0073B9CA(1);
                    D_00913594 = 1;
                } else {
                    if (func_006EB5B1(32)) {
                        func_0073B9CA(1);
                        func_0070EDC4(func_0070ED5A(D_00DC5CDC, D_00DC5B20[0].f00, D_00DC5B20[0].f04));
                    } else {
                        if (func_006EB5B1(64)) {
                            func_0073B9CA(4);
                            func_0070EE83();
                        }
                    }
                }
                break;
            case 1:
                func_006E1578(460, D_00DC5B20[D_00913594].f04 * 34 + 332, 0x3dced917);
                if (func_006EB572(0x8000, 8) && local_Cg == D_00DC5B20[D_00913594].f00) {
                    func_0073B9CA(1);
                    D_00913594 = 0;
                }
                if (func_006EB5B1(32)) {
                    func_0073B9CA(1);
                    switch ((u32)D_00DC5B20[D_00913594].f04) {
                    case 0:
                        func_0070EDC4(0);
                        break;
                    case 1:
                        func_0070EE83();
                        break;
                    case 2:
                        if (D_00DC5CD8) {
                            if (D_00DC5CE0 != 9) {
                                for (local_Cg = 0; local_Cg < 9; local_Cg++) {
                                    *(u8 *)((char *)D_00DB1374 + D_00DC5CE0 * 132 + local_Cg + 16) = D_00DC5BD8[local_Cg];
                                    if (!D_00DC5CE0) {
                                        D_00DB169C[local_Cg] = D_00DC5BD8[local_Cg];
                                    }
                                }
                                *(u8 *)((char *)D_00DB1374 + D_00DC5CE0 * 132 + local_Cg + 16) = 255;
                            } else {
                                for (local_Cg = 0; local_Cg < 6; local_Cg++) {
                                    D_00DB20C4[local_Cg] = D_00DC5BD8[local_Cg];
                                }
                                D_00DB20C4[local_Cg] = 255;
                            }
                            D_00DC5BD0 = 2;
                            func_006C3DC9(0);
                        }
                        break;
                    case 3:
                        func_0070ECD1();
                    }
                }
            }
            if (func_006EB5B1(0x800)) {
                D_00913594 = 1;
                D_00DC5B20[D_00913594].f04 = 2;
                func_0073B9CA(1);
            }
        }
        for (local_10g = 0; local_10g < 9; local_10g++) {
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                switch (D_00DC5CDC) {
                case 0:
                    break;
                case 2:
                    if (local_10g < 7) {
                        func_006EB80E(local_Cg * 33 + 80, local_10g * 34 + 210, 7, *(u8 *)((char *)D_00913430 + local_Cg + local_10g * 10), 0x3dced917);
                    }
                }
            }
        }
        for (local_10g = 0; local_10g < 4; local_10g++) {
            func_006EBCC3(507, local_10g * 34 + 330, (char *)((int)D_00913408 + local_10g * 8), 7, 0x3dcccccd);
        }
        if (D_00DC5CE0 != 9) {
            for (local_Cg = 0; local_Cg < 9; local_Cg++) {
                if (local_Cg == D_00DC5CD8) {
                    func_006DDD2A(local_Cg * 22 + 167, local_Cg * 22 + 185, 141, arg0 & 4 ? 0xa0ffff00 : 0xa0808000);
                } else {
                    func_006DDD2A(local_Cg * 22 + 167, local_Cg * 22 + 185, 141, -0x5f000001);
                }
            }
        } else {
            for (local_Cg = 0; local_Cg < 6; local_Cg++) {
                if (local_Cg == D_00DC5CD8) {
                    func_006DDD2A(local_Cg * 22 + 167, local_Cg * 22 + 185, 141, arg0 & 4 ? 0xa0ffff00 : 0xa0808000);
                } else {
                    func_006DDD2A(local_Cg * 22 + 167, local_Cg * 22 + 185, 141, -0x5f000001);
                }
            }
        }
        for (local_Cg = 0; local_Cg < 9; local_Cg++) {
            if (D_00DC5BD8[local_Cg] == 255) {
                break;
            }
            func_006EB80E(local_Cg * 22 + 167, 111, 7, D_00DC5BD8[local_Cg], 0x3dcccccd);
        }
        func_006EBCC3(53, 30, (char *)func_004195AC(8, 10, 8), 7, 0x3dced917);
        func_006DD026(37, 77, 80, 96, D_00DC5CE0, 0x3dced917);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 0, 640, 67);
        func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.101f);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 67, 640, 120);
        func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.2f);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 187, 473, 293);
        func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.2f);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 467, 187, 173, 293);
        func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.3f);
    } else {
        if (D_00DC5BD0 == 1) {
            local_Cg = D_00DC5B20[D_00913594].f00;
            func_006EAF72((S_006EAF72_8 *)(D_00913594 * 56 + (int)&D_00DC5B20[0].f00));
            if (D_00DC59E8) {
                func_0070E8D0();
            }
            if (func_006EB5B1(4)) {
                func_0073B9CA(1);
            } else {
                if (func_006EB5B1(8)) {
                    func_0073B9CA(1);
                }
            }
            if (D_00DC5CDC == 2 && D_00DC5B20[0].f04 > 6) {
                D_00DC5B20[0].f04 = 6;
            }
            switch (D_00913594) {
            case 0:
                func_006E6F3D(D_00DC5B20[D_00913594].f00 * 17 + 17, D_00DC5B20[D_00913594].f04 * 17 + 107, 0x3dcccccd);
                if (func_006EB572(0x2000, 4) && (local_Cg == D_00DC5B20[D_00913594].f00 && !func_006EB4D7(0x5000, 3))) {
                    func_0073B9CA(1);
                    D_00913594 = 1;
                } else {
                    if (func_006EB5B1(32)) {
                        func_0073B9CA(1);
                        func_0070EDC4(func_0070ED5A(D_00DC5CDC, D_00DC5B20[0].f00, D_00DC5B20[0].f04));
                    } else {
                        if (func_006EB5B1(64)) {
                            func_0073B9CA(4);
                            func_0070EE83();
                        }
                    }
                }
                break;
            case 1:
                func_006E6F3D(230, D_00DC5B20[D_00913594].f04 * 17 + 166, 0x3dced917);
                if (func_006EB572(0x8000, 8) && local_Cg == D_00DC5B20[D_00913594].f00) {
                    func_0073B9CA(1);
                    D_00913594 = 0;
                }
                if (func_006EB5B1(32)) {
                    func_0073B9CA(1);
                    switch ((u32)D_00DC5B20[D_00913594].f04) {
                    case 0:
                        func_0070EDC4(0);
                        break;
                    case 1:
                        func_0070EE83();
                        break;
                    case 2:
                        if (D_00DC5CD8) {
                            if (D_00DC5CE0 != 9) {
                                for (local_Cg = 0; local_Cg < 9; local_Cg++) {
                                    *(u8 *)((char *)D_00DB1374 + D_00DC5CE0 * 132 + local_Cg + 16) = D_00DC5BD8[local_Cg];
                                    if (!D_00DC5CE0) {
                                        D_00DB169C[local_Cg] = D_00DC5BD8[local_Cg];
                                    }
                                }
                                *(u8 *)((char *)D_00DB1374 + D_00DC5CE0 * 132 + local_Cg + 16) = 255;
                            } else {
                                for (local_Cg = 0; local_Cg < 6; local_Cg++) {
                                    D_00DB20C4[local_Cg] = D_00DC5BD8[local_Cg];
                                }
                                D_00DB20C4[local_Cg] = 255;
                            }
                            D_00DC5BD0 = 2;
                            func_006C3DC9(0);
                        }
                        break;
                    case 3:
                        func_0070ECD1();
                    }
                }
            }
            if (func_006EB5B1(0x800)) {
                D_00913594 = 1;
                D_00DC5B20[D_00913594].f04 = 2;
                func_0073B9CA(1);
            }
        }
        for (local_10g = 0; local_10g < 9; local_10g++) {
            for (local_Cg = 0; local_Cg < 10; local_Cg++) {
                switch (D_00DC5CDC) {
                case 0:
                    break;
                case 2:
                    if (local_10g < 7) {
                        func_006F08C1(local_Cg * 17 + 40, local_10g * 17 + 105, 7, *(u8 *)((char *)D_00913430 + local_Cg + local_10g * 10), 0x3dced917);
                    }
                }
            }
        }
        for (local_10g = 0; local_10g < 4; local_10g++) {
            func_006F0CEA(254, local_10g * 17 + 165, (char *)((int)D_00913408 + local_10g * 8), 7, 0x3dcccccd);
        }
        if (D_00DC5CE0 != 9) {
            for (local_Cg = 0; local_Cg < 9; local_Cg++) {
                if (local_Cg == D_00DC5CD8) {
                    func_006E3F2F(local_Cg * 11 + 84, local_Cg * 11 + 93, 71, arg0 & 4 ? 0xa0ffff00 : 0xa0808000);
                } else {
                    func_006E3F2F(local_Cg * 11 + 84, local_Cg * 11 + 93, 71, -0x5f000001);
                }
            }
        } else {
            for (local_Cg = 0; local_Cg < 6; local_Cg++) {
                if (local_Cg == D_00DC5CD8) {
                    func_006E3F2F(local_Cg * 11 + 84, local_Cg * 11 + 93, 71, arg0 & 4 ? 0xa0ffff00 : 0xa0808000);
                } else {
                    func_006E3F2F(local_Cg * 11 + 84, local_Cg * 11 + 93, 71, -0x5f000001);
                }
            }
        }
        for (local_Cg = 0; local_Cg < 9; local_Cg++) {
            if (D_00DC5BD8[local_Cg] == 255) {
                break;
            }
            func_006F08C1(local_Cg * 11 + 84, 56, 7, D_00DC5BD8[local_Cg], 0x3dcccccd);
        }
        func_006F0CEA(27, 15, (char *)func_004195AC(8, 10, 8), 7, 0x3dced917);
        func_006E32AC(19, 39, 40, 48, D_00DC5CE0, 0x3dced917);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 0, 320, 34);
        func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.101f);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 34, 320, 60);
        func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.2f);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 92, 236, 147);
        func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.2f);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 233, 92, 87, 147);
        func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.3f);
    }
}

/* @draft 0x0070FD3B ff7 func_0070FD3B */
void func_0070FD3B(void)
{
    if (D_00DC5CE0 != 9 && D_00DC5CE0) {
        func_005C72A6((S_005C7542_C *)(D_0090AFE8[D_00DC5CE0] * 132 + (int)&D_00DB1374[0].f00));
        D_00DB1374[D_00DC5CE0].f2C = D_00DB1374[D_00DC5CE0].f2E;
        D_00DB1374[D_00DC5CE0].f30 = D_00DB1374[D_00DC5CE0].f32;
    }
    func_0070FEBD();
}

/* @draft 0x0070FDC2 ff7 func_0070FDC2 */
void func_0070FDC2(int arg0)
{
    if (!D_00DC5CE4) {
        D_00DC5CE0 = arg0;
        D_00DC5BD0 = 0;
        D_00DC5C18 = D_00DC5BD0;
        func_0070EB0B();
        D_00DC59E8 = 0;
        func_0041B048(200, 50);
        D_00DB28CC = 1;
        D_00DC5CE4 = D_00DB28CC;
    }
    if (D_00DC5BD0 != -1 && D_00DC5CE4 == 1) {
        func_0070EF7E(D_00DC5C18);
        if (D_00DC5BD0 == -1) {
            D_00DB28CC = 0;
            D_00DC5CE4 = D_00DB28CC;
        }
        D_00DC59E8 ^= 1;
        D_00DC5C18++;
    }
    if (D_00DC5CE4 != 1 && D_00DC5BD0 == -1) {
        func_0070FD3B();
        D_00DB28DC = 1;
    }
}

/* @draft 0x0070FE9E ff7 func_0070FE9E */
void func_0070FE9E(void)
{
    *(Block300 *)D_00DC59F0 = *(Block300 *)((char *)D_00999C94 + 4);
    func_0041A8DD();
}

/* @draft 0x0070FEBD ff7 func_0070FEBD */
void func_0070FEBD(void)
{
    *(Block300 *)((char *)D_00999C94 + 4) = *(Block300 *)D_00DC59F0;
}
