#include "game.h"

/* @draft 0x006B8120 ff7 func_006B8120 */
void func_006B8120(void)
{
    int local_4i;

    func_006EAEF0((S_006EAEF0_8 *)D_00DB2670, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
    D_0090BF44 = 0;
    D_00DB26D8 = 0;
    for (local_4i = 0; local_4i < 4; local_4i++) {
        *(int *)((char *)D_00DB26C0 + local_4i * 4) = D_00910688[local_4i];
    }
    if (D_00DB28F4 != 1) {
        D_00DB26A8 = (P_00DB26A8 *)D_0090BF10;
    } else {
        D_00DB26A8 = (P_00DB26A8 *)D_0090BF20;
    }
    D_00DB26DC = func_0073A250();
    if (D_00DB26DC) {
        D_00DB26B8 = func_0073F530();
    } else {
        D_00DB26B8 = 100;
    }
    D_00DB26D0 = func_0073F526();
}

/* @draft 0x006B81E5 ff7 func_006B81E5 */
void func_006B81E5(int arg0)
{
    int local_24k;
    u16 local_20i;
    int local_1Cj;
    int local_18e;
    int local_14c;
    int local_10a[2];
    s16 local_8g[2];
    s16 local_4i[2];

    if (D_00DB28F4 != 1) {
        func_006BFA66(D_00DB27F8);
        switch ((u32)D_0090BF44) {
        case 0:
            func_006EBCC3(16, 13, (char *)func_004195AC(8, D_00DB26D8 + 55, 8), 7, 0x3dcccccd);
            func_006E1578(6, D_00DB26D8 * 40 + D_00DB26A8->f0A + 32, 0x3dcccccd);
            break;
        case 1:
        case 2:
            if (arg0 & 2) {
                func_006E1578(6, D_00DB26D8 * 40 + D_00DB26A8->f0A + 32, 0x3dcccccd);
            }
            func_006B9C8D(arg0);
            break;
        case 3:
            local_24k = 0;
            func_006C4032((int *)(int)&local_24k);
            break;
        case 10:
            if (arg0 & 2) {
                func_006E1578(6, D_00DB26D8 * 40 + D_00DB26A8->f0A + 32, 0x3dcccccd);
            }
            local_18e = D_00DB26A8->f08 + 277;
            local_1Cj = D_00DB26A8->f0A + 75;
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 264, D_00DB26A8->f0A + 62, 314, 92);
            func_006DDEE0((P_00DC5CF8 *)(int)local_10a, 0.01f);
            if (D_00DB26DC) {
                local_8g[0] = 354;
                local_8g[1] = local_1Cj;
                local_4i[0] = 214;
                local_4i[1] = 22;
                func_006ECBCC((S_006ECBCC_8 *)(int)local_8g, 0.001f);
                local_8g[0] = D_00DB26B8 * 2 + 354;
                local_8g[1] = local_1Cj;
                local_4i[0] = 13;
                local_4i[1] = 22;
                func_006ED2FB((S_006ED2FB_8 *)(int)local_8g, 0x38d1b717);
                func_006EFDFF(local_18e + 36, local_1Cj + 4, D_00DB26B8, 3, 7, 0);
            } else {
                func_006EBCC3(354, local_1Cj, D_0090BF61, 0, 0);
            }
            local_8g[0] = 354;
            local_8g[1] = local_1Cj + 38;
            local_4i[0] = 214;
            local_4i[1] = 22;
            func_006ECBCC((S_006ECBCC_8 *)(int)local_8g, 0.001f);
            local_8g[0] = D_00DB26D0 * 2 + 354;
            local_8g[1] = local_1Cj + 38;
            local_4i[0] = 13;
            local_4i[1] = 22;
            func_006ED2FB((S_006ED2FB_8 *)(int)local_8g, 0x38d1b717);
            func_006EFDFF(local_18e + 36, local_1Cj + 42, D_00DB26D0, 3, 7, 0);
            func_006EDDBB(D_00DB26A8->f08 + 272, local_1Cj - 10, 50, 64, 16, 16, 11, 0, 0, 0);
            func_006EDDBB(D_00DB26A8->f08 + 272, local_1Cj + 26, 66, 64, 16, 16, 11, 0, 0, 0);
            func_006E1578(D_00DB26A8->f08 + 224, local_1Cj + D_00DB2674 * 38, 0);
        }
        if (D_0090BF44 != 3) {
            func_006B9357();
            func_006DDDF3();
            func_006DDE5F((int *)&D_00DB26C0[0].f00);
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 264, D_00DB26A8->f0A + 9, 102, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_10a, 0.1f);
            func_006DDE29();
            for (local_14c = 0; local_14c < 2; local_14c++) {
                func_006DDEE0((P_00DC5CF8 *)(local_14c * 8 + (int)D_00DB26A8), 0.2f);
            }
        } else if (local_24k) {
            D_0090BF44 = 0;
        }
    } else {
        func_006BFEC7(D_00DB27F8);
        switch ((u32)D_0090BF44) {
        case 0:
            func_006F0CEA(8, 7, (char *)func_004195AC(8, D_00DB26D8 + 55, 8), 7, 0x3dcccccd);
            func_006E6F3D(3, D_00DB26D8 * 20 + D_00DB26A8->f0A + 16, 0x3dcccccd);
            break;
        case 1:
        case 2:
            if (arg0 & 2) {
                func_006E6F3D(3, D_00DB26D8 * 20 + D_00DB26A8->f0A + 16, 0x3dcccccd);
            }
            func_006B9C8D(arg0);
            break;
        case 3:
            local_24k = 0;
            func_006C4032((int *)(int)&local_24k);
            break;
        case 10:
            if (arg0 & 2) {
                func_006E6F3D(3, D_00DB26D8 * 20 + D_00DB26A8->f0A + 16, 0x3dcccccd);
            }
            local_18e = D_00DB26A8->f08 + 139;
            local_1Cj = D_00DB26A8->f0A + 38;
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 132, D_00DB26A8->f0A + 31, 157, 46);
            func_006E3FDD((P_00DC5CF8 *)(int)local_10a, 0.01f);
            if (D_00DB26DC) {
                local_8g[0] = 177;
                local_8g[1] = local_1Cj;
                local_4i[0] = 107;
                local_4i[1] = 11;
                func_006F1C5F((S_006F1C5F_8 *)(int)local_8g, 0.001f);
                local_8g[0] = D_00DB26B8 + 177;
                local_8g[1] = local_1Cj;
                local_4i[0] = 7;
                local_4i[1] = 11;
                func_006F23D3((S_006F23D3_8 *)(int)local_8g, 0x38d1b717);
                func_006F3646(local_18e + 18, local_1Cj + 2, D_00DB26B8, 3, 7, 0);
            } else {
                func_006F0CEA(177, local_1Cj, D_0090BF61, 0, 0);
            }
            local_8g[0] = 177;
            local_8g[1] = local_1Cj + 19;
            local_4i[0] = 107;
            local_4i[1] = 11;
            func_006F1C5F((S_006F1C5F_8 *)(int)local_8g, 0.001f);
            local_8g[0] = D_00DB26D0 + 177;
            local_8g[1] = local_1Cj + 19;
            local_4i[0] = 7;
            local_4i[1] = 11;
            func_006F23D3((S_006F23D3_8 *)(int)local_8g, 0x38d1b717);
            func_006F3646(local_18e + 18, local_1Cj + 21, D_00DB26D0, 3, 7, 0);
            func_006F2F00(D_00DB26A8->f08 + 136, local_1Cj - 5, 50, 64, 16, 16, 11, 0, 0, 0);
            func_006F2F00(D_00DB26A8->f08 + 136, local_1Cj + 13, 66, 64, 16, 16, 11, 0, 0, 0);
            func_006E6F3D(D_00DB26A8->f08 + 112, local_1Cj + D_00DB2674 * 19, 0);
        }
        if (D_0090BF44 != 3) {
            func_006B97E4();
            func_006DDDF3();
            func_006DDE5F((int *)&D_00DB26C0[0].f00);
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 132, D_00DB26A8->f0A + 5, 51, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_10a, 0.1f);
            func_006DDE29();
            for (local_14c = 0; local_14c < 2; local_14c++) {
                func_006E3FDD((P_00DC5CF8 *)(local_14c * 8 + (int)D_00DB26A8), 0.2f);
            }
        } else if (local_24k) {
            D_0090BF44 = 0;
        }
    }
    if (!func_006BF9C8()) {
        switch (D_0090BF44) {
        case 0:
            if (func_006EB572(0x1000, 1)) {
                func_0073B9CA(1);
                D_00DB26D8--;
                if (D_00DB26D8 < 0) {
                    D_00DB26D8 = 9;
                }
            } else {
                if (func_006EB572(0x4000, 2)) {
                    func_0073B9CA(1);
                    D_00DB26D8++;
                    D_00DB26D8 %= 10;
                } else {
                    switch ((u32)D_00DB26D8) {
                    case 2:
                        local_20i = D_00DB23FA >> 2 & 3;
                        if (func_006EB572(0x8000, 8) && local_20i) {
                            func_0073B9CA(1);
                            local_20i--;
                            D_00DB23FA &= 0xfff3;
                            D_00DB23FA |= local_20i * 4;
                            func_0041A8DD();
                        }
                        if (func_006EB572(0x2000, 4) && local_20i != 1) {
                            func_0073B9CA(1);
                            local_20i++;
                            D_00DB23FA &= 0xfff3;
                            D_00DB23FA |= local_20i * 4;
                            func_006C480B();
                        }
                        break;
                    case 3:
                        local_20i = D_00DB23FA >> 4 & 3;
                        if (func_006EB572(0x8000, 8) && local_20i) {
                            func_0073B9CA(1);
                            local_20i--;
                            D_00DB23FA &= 0xffcf;
                            D_00DB23FA |= local_20i * 16;
                        }
                        if (func_006EB572(0x2000, 4) && local_20i != 1) {
                            func_0073B9CA(1);
                            local_20i++;
                            D_00DB23FA &= 0xffcf;
                            D_00DB23FA |= local_20i * 16;
                        }
                        break;
                    case 4:
                        local_20i = D_00DB23FA >> 6 & 3;
                        if (func_006EB572(0x8000, 8) && local_20i) {
                            local_20i--;
                            func_0073B9CA(1);
                            D_00DB23FA &= 0xff3f;
                            D_00DB23FA |= local_20i * 64;
                        }
                        if (func_006EB572(0x2000, 4) && local_20i != 2) {
                            local_20i++;
                            func_0073B9CA(1);
                            D_00DB23FA &= 0xff3f;
                            D_00DB23FA |= local_20i * 64;
                        }
                        break;
                    case 5:
                        if (func_006EB4D7(0x8000, 8) && D_00DB23F8) {
                            if (arg0 & 4) {
                                func_0073B9CA(1);
                            }
                            D_00DB23F8--;
                        }
                        if (func_006EB4D7(0x2000, 4) && D_00DB23F8 != 255) {
                            if (arg0 & 4) {
                                func_0073B9CA(1);
                            }
                            D_00DB23F8++;
                        }
                        break;
                    case 6:
                        if (func_006EB4D7(0x8000, 8) && D_00DB23F9) {
                            if (arg0 & 4) {
                                func_0073B9CA(1);
                            }
                            D_00DB23F9--;
                        }
                        if (func_006EB4D7(0x2000, 4) && D_00DB23F9 != 255) {
                            if (arg0 & 4) {
                                func_0073B9CA(1);
                            }
                            D_00DB23F9++;
                        }
                        break;
                    case 7:
                        if (func_006EB4D7(0x8000, 8) && D_00DB240C) {
                            if (arg0 & 4) {
                                func_0073B9CA(1);
                            }
                            D_00DB240C--;
                        }
                        if (func_006EB4D7(0x2000, 4) && D_00DB240C != 255) {
                            if (arg0 & 4) {
                                func_0073B9CA(1);
                            }
                            D_00DB240C++;
                        }
                        break;
                    case 8:
                        local_20i = D_00DB23FA >> 8 & 3;
                        if (func_006EB572(0x8000, 8) && local_20i) {
                            func_0073B9CA(1);
                            local_20i--;
                            D_00DB23FA &= 0xfcff;
                            D_00DB23FA |= local_20i * 256;
                        }
                        if (func_006EB572(0x2000, 4) && local_20i != 1) {
                            func_0073B9CA(1);
                            local_20i++;
                            D_00DB23FA &= 0xfcff;
                            D_00DB23FA |= local_20i * 256;
                        }
                        break;
                    case 9:
                        local_20i = D_00DB23FA >> 10 & 7;
                        if (func_006EB572(0x8000, 8) && local_20i) {
                            func_0073B9CA(1);
                            local_20i--;
                            D_00DB23FA &= 0xe3ff;
                            D_00DB23FA |= local_20i * 0x400;
                        }
                        if (func_006EB572(0x2000, 4) && local_20i != 5) {
                            func_0073B9CA(1);
                            local_20i++;
                            D_00DB23FA &= 0xe3ff;
                            D_00DB23FA |= local_20i * 0x400;
                        }
                    }
                }
            }
            if (func_0041AAE4(32)) {
                switch (D_00DB26D8) {
                case 0:
                    func_0073B9CA(1);
                    D_0090BF44 = 1;
                    break;
                case 1:
                    func_0073B9CA(1);
                    D_0090BF44 = 10;
                    break;
                case 2:
                    local_20i = D_00DB23FA >> 2 & 3;
                    if (local_20i == 1) {
                        func_0073B9CA(1);
                        D_0090BF44 = 3;
                        func_006C3FEB();
                    }
                }
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    func_006B9C6E();
                    func_006BF9D2(5, 0);
                    func_006BCCAE(0);
                }
            }
            break;
        case 10:
            if (func_0041AAE4(64)) {
                func_0073B9CA(4);
                D_0090BF44 = 0;
            }
            func_006EAF72((S_006EAF72_8 *)D_00DB2670);
            switch (D_00DB2674) {
            case 0:
                if (func_006EB5B1(0x8000)) {
                    if (D_00DB26B8 && D_00DB26DC) {
                        func_0073B9CA(1);
                        D_00DB26B8--;
                        func_0073F50A(D_00DB26B8);
                        func_0073909A(D_00DB26B8);
                    }
                } else {
                    if (func_006EB5B1(0x2000) && (D_00DB26B8 != 100 && D_00DB26DC)) {
                        func_0073B9CA(1);
                        D_00DB26B8++;
                        func_0073F50A(D_00DB26B8);
                        func_0073909A(D_00DB26B8);
                    }
                }
                break;
            case 1:
                if (func_006EB5B1(0x8000)) {
                    if (D_00DB26D0) {
                        func_0073B9CA(1);
                        D_00DB26D0--;
                        func_0073F4FD(D_00DB26D0);
                    }
                } else {
                    if (func_006EB5B1(0x2000) && D_00DB26D0 != 100) {
                        func_0073B9CA(1);
                        D_00DB26D0++;
                        func_0073F4FD(D_00DB26D0);
                    }
                }
            }
        }
    }
}

/* @draft 0x006B9357 ff7 func_006B9357 */
void func_006B9357(void)
{
    int local_10i;
    int local_Cd;
    s16 local_8e[2];
    s16 local_4i[2];

    local_10i = D_00DB26A8->f0A + 66;
    func_006EBCC3(62, D_00DB26A8->f0A + 28, "7INDOW", 5, 0x3dcccccd);
    for (local_Cd = 1; local_Cd < 9; local_Cd++) {
        func_006EBCC3(62, local_10i + (local_Cd - 1) * 40, (char *)(local_Cd * 48 + (int)"7INDOW"), 5, 0x3dcccccd);
    }
    func_006EBCC3(62, local_10i + (local_Cd - 1) * 40, "-AGIC", 5, 0x3dcccccd);
    for (local_Cd = 0; local_Cd < 2; local_Cd++) {
        func_006EBCC3(264, local_10i, D_0090BF48, 7, 0x3dcccccd);
        func_006EBCC3(local_Cd * 13 * 8 + 264, local_10i + 40, (char *)((local_Cd + 18) * 48 + (int)"7INDOW"), (D_00DB23FA >> 2 & 3) - local_Cd ? 0 : 7, 0x3dcccccd);
        func_006EBCC3(local_Cd * 13 * 8 + 264, local_10i + 80, (char *)((local_Cd + 20) * 48 + (int)"7INDOW"), (D_00DB23FA >> 4 & 3) - local_Cd ? 0 : 7, 0x3dcccccd);
        func_006EBCC3(local_Cd * 13 * 8 + 264, local_10i + 280, (char *)((local_Cd + 25) * 48 + (int)"7INDOW"), (D_00DB23FA >> 8 & 3) - local_Cd ? 0 : 7, 0x3dcccccd);
    }
    for (local_Cd = 0; local_Cd < 2; local_Cd++) {
        func_006EBCC3(local_Cd * 11 * 8 + 264, local_10i + 120, (char *)((local_Cd + 22) * 48 + (int)"7INDOW"), (D_00DB23FA >> 6 & 3) - local_Cd ? 0 : 7, 0x3dcccccd);
    }
    func_006EBCC3(530, local_10i + 120, D_0090B9E8, (D_00DB23FA >> 6 & 3) - 2 ? 0 : 7, 0x3dcccccd);
    for (local_Cd = 0; local_Cd < 3; local_Cd++) {
        func_006EBCC3(local_Cd * 88 + 341, local_10i + 320, (char *)((*(s8 *)((char *)D_0090BF30 + (D_00DB23FA >> 10 & 7) * 3 + local_Cd) + 34) * 48 + (int)"7INDOW"), 7, 0x3dcccccd);
    }
    func_006EBCC3(264, local_10i + 320, D_0090BC88, 7, 0x3dcccccd);
    func_006EFDFF(304, local_10i + 324, (D_00DB23FA >> 10 & 7) + 1, 1, 7, 0x3dcccccd);
    local_8e[0] = D_00DB23F8 + 294;
    local_8e[1] = local_10i + 160;
    local_4i[0] = 13;
    local_4i[1] = 22;
    func_006ED2FB((S_006ED2FB_8 *)(int)local_8e, 0x3dcccccd);
    local_8e[0] = D_00DB23F9 + 294;
    local_8e[1] = local_10i + 200;
    local_4i[0] = 13;
    local_4i[1] = 22;
    func_006ED2FB((S_006ED2FB_8 *)(int)local_8e, 0x3dcccccd);
    local_8e[0] = D_00DB240C + 294;
    local_8e[1] = local_10i + 240;
    local_4i[0] = 13;
    local_4i[1] = 22;
    func_006ED2FB((S_006ED2FB_8 *)(int)local_8e, 0x3dcccccd);
    for (local_Cd = 0; local_Cd < 3; local_Cd++) {
        func_006EBCC3(243, local_10i + (local_Cd + 4) * 40 + 4, D_0090BAD8, 7, 0x3dcccccd);
        func_006EBCC3(568, local_10i + (local_Cd + 4) * 40 + 4, D_0090BAA8, 7, 0x3dcccccd);
        local_8e[0] = 294;
        local_8e[1] = local_10i + (local_Cd + 4) * 40;
        local_4i[0] = 268;
        local_4i[1] = 22;
        func_006ECBCC((S_006ECBCC_8 *)(int)local_8e, 0.101f);
    }
}

/* @draft 0x006B97E4 ff7 func_006B97E4 */
void func_006B97E4(void)
{
    int local_10i;
    int local_Cd;
    s16 local_8e[2];
    s16 local_4i[2];

    local_10i = D_00DB26A8->f0A + 33;
    func_006F0CEA(31, D_00DB26A8->f0A + 14, "7INDOW", 5, 0x3dcccccd);
    for (local_Cd = 1; local_Cd < 9; local_Cd++) {
        func_006F0CEA(31, local_10i + (local_Cd - 1) * 20, (char *)(local_Cd * 48 + (int)"7INDOW"), 5, 0x3dcccccd);
    }
    func_006F0CEA(31, local_10i + (local_Cd - 1) * 20, "-AGIC", 5, 0x3dcccccd);
    for (local_Cd = 0; local_Cd < 2; local_Cd++) {
        func_006F0CEA(132, local_10i, D_0090BF48, 7, 0x3dcccccd);
        func_006F0CEA(local_Cd * 13 * 4 + 132, local_10i + 20, (char *)((local_Cd + 18) * 48 + (int)"7INDOW"), (D_00DB23FA >> 2 & 3) - local_Cd ? 0 : 7, 0x3dcccccd);
        func_006F0CEA(local_Cd * 13 * 4 + 132, local_10i + 40, (char *)((local_Cd + 20) * 48 + (int)"7INDOW"), (D_00DB23FA >> 4 & 3) - local_Cd ? 0 : 7, 0x3dcccccd);
        func_006F0CEA(local_Cd * 13 * 4 + 132, local_10i + 140, (char *)((local_Cd + 25) * 48 + (int)"7INDOW"), (D_00DB23FA >> 8 & 3) - local_Cd ? 0 : 7, 0x3dcccccd);
    }
    for (local_Cd = 0; local_Cd < 2; local_Cd++) {
        func_006F0CEA(local_Cd * 11 * 4 + 132, local_10i + 60, (char *)((local_Cd + 22) * 48 + (int)"7INDOW"), (D_00DB23FA >> 6 & 3) - local_Cd ? 0 : 7, 0x3dcccccd);
    }
    func_006F0CEA(265, local_10i + 60, D_0090B9E8, (D_00DB23FA >> 6 & 3) - 2 ? 0 : 7, 0x3dcccccd);
    for (local_Cd = 0; local_Cd < 3; local_Cd++) {
        func_006F0CEA(local_Cd * 48 + 170, local_10i + 160, (char *)((*(s8 *)((char *)D_0090BF30 + (D_00DB23FA >> 10 & 7) * 3 + local_Cd) + 34) * 48 + (int)"7INDOW"), 7, 0x3dcccccd);
    }
    func_006F0CEA(132, local_10i + 160, D_0090BC88, 7, 0x3dcccccd);
    func_006F3646(152, local_10i + 162, (D_00DB23FA >> 10 & 7) + 1, 1, 7, 0x3dcccccd);
    local_8e[0] = (D_00DB23F8 >> 1) + 147;
    local_8e[1] = local_10i + 80;
    local_4i[0] = 7;
    local_4i[1] = 11;
    func_006F23D3((S_006F23D3_8 *)(int)local_8e, 0x3dcccccd);
    local_8e[0] = (D_00DB23F9 >> 1) + 147;
    local_8e[1] = local_10i + 100;
    local_4i[0] = 7;
    local_4i[1] = 11;
    func_006F23D3((S_006F23D3_8 *)(int)local_8e, 0x3dcccccd);
    local_8e[0] = (D_00DB240C >> 1) + 147;
    local_8e[1] = local_10i + 120;
    local_4i[0] = 7;
    local_4i[1] = 11;
    func_006F23D3((S_006F23D3_8 *)(int)local_8e, 0x3dcccccd);
    for (local_Cd = 0; local_Cd < 3; local_Cd++) {
        func_006F0CEA(122, local_10i + (local_Cd + 4) * 20 + 1, D_0090BAD8, 7, 0x3dcccccd);
        func_006F0CEA(284, local_10i + (local_Cd + 4) * 20 + 1, D_0090BAA8, 7, 0x3dcccccd);
        local_8e[0] = 147;
        local_8e[1] = local_10i + (local_Cd + 4) * 20;
        local_4i[0] = 134;
        local_4i[1] = 11;
        func_006F1C5F((S_006F1C5F_8 *)(int)local_8e, 0.101f);
    }
}

/* @draft 0x006B9C6E ff7 func_006B9C6E */
void func_006B9C6E(void)
{
    func_0040741A(D_00DB26B8, D_00DB26D0);
    func_006C4825();
}

/* @draft 0x006B9C8D ff7 func_006B9C8D */
void func_006B9C8D(int arg0)
{
    int local_20h;
    int local_1Ci;
    int local_18d;
    int local_14c;
    int local_10a[2];
    s16 local_8g[2];
    s16 local_4i[2];

    if (!D_00DB26E4) {
        D_00DB26B4 = 0;
        D_00DB26B0 = 0;
        D_00DB26BC = 0;
        D_00DB26AC = 0;
        D_00DB26D4 = 0;
        D_00DB26E4 = 1;
    }
    if (D_00DB28F4 != 1) {
        switch (D_00DB26B4) {
        case 0:
            func_006E1578(D_00DB26B0 * 102 + D_00DB26A8->f08 + 216, D_00DB26BC * 42 + D_00DB26A8->f0A + 8, 0);
            break;
        case 1:
            if (arg0 & 2) {
                func_006E1578(D_00DB26B0 * 102 + D_00DB26A8->f08 + 216, D_00DB26BC * 42 + D_00DB26A8->f0A + 8, 0x38d1b717);
            }
            local_18d = D_00DB26A8->f08 + 277;
            local_1Ci = D_00DB26A8->f0A + 75;
            func_006EBDCC(local_18d, local_1Ci, D_0090BEF8, 2, 0x3a83126f);
            func_006EBDCC(local_18d, local_1Ci + 26, D_0090BEFE, 4, 0x3a83126f);
            func_006EBDCC(local_18d, local_1Ci + 51, D_0090BF04, 1, 0x3a83126f);
            for (local_14c = 0; local_14c < 3; local_14c++) {
                switch (local_14c) {
                case 0:
                    func_006EFDFF(local_18d + 32, local_1Ci + local_14c * 26, D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f02, 3, 7, 0x3a83126f);
                    local_8g[0] = D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f02 + 354;
                    local_8g[1] = D_00DB26A8->f0A + local_14c * 26 + 71;
                    local_4i[0] = 13;
                    local_4i[1] = 22;
                    func_006ED2FB((S_006ED2FB_8 *)(int)local_8g, 0x38d1b717);
                    break;
                case 1:
                    func_006EFDFF(local_18d + 32, local_1Ci + local_14c * 26, D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f01, 3, 7, 0x3a83126f);
                    local_8g[0] = D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f01 + 354;
                    local_8g[1] = D_00DB26A8->f0A + local_14c * 26 + 71;
                    local_4i[0] = 13;
                    local_4i[1] = 22;
                    func_006ED2FB((S_006ED2FB_8 *)(int)local_8g, 0x38d1b717);
                    break;
                case 2:
                    func_006EFDFF(local_18d + 32, local_1Ci + local_14c * 26, D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f00, 3, 7, 0x3a83126f);
                    local_8g[0] = D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f00 + 354;
                    local_8g[1] = D_00DB26A8->f0A + local_14c * 26 + 71;
                    local_4i[0] = 13;
                    local_4i[1] = 22;
                    func_006ED2FB((S_006ED2FB_8 *)(int)local_8g, 0x38d1b717);
                }
                local_8g[0] = 354;
                local_8g[1] = D_00DB26A8->f0A + local_14c * 26 + 71;
                local_4i[0] = 268;
                local_4i[1] = 22;
                func_006ECBCC((S_006ECBCC_8 *)(int)local_8g, 0.001f);
            }
            func_006E1578(226, D_00DB26D4 * 26 + D_00DB26A8->f0A + 72, 0);
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 264, D_00DB26A8->f0A + 62, 368, 92);
            func_006DDEE0((P_00DC5CF8 *)(int)local_10a, 0.01f);
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 397, D_00DB26A8->f0A + 14, 45, 42);
            func_006DDE99((S_006DDE99_8 *)(int)local_10a, *(int *)((char *)D_00DB26C0 + (D_00DB26BC + D_00DB26B0 * 2) * 4), 0);
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 392, D_00DB26A8->f0A + 8, 51, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_10a, 0.0f);
        }
    } else {
        switch (D_00DB26B4) {
        case 0:
            func_006E6F3D(D_00DB26B0 * 51 + D_00DB26A8->f08 + 108, D_00DB26BC * 21 + D_00DB26A8->f0A + 4, 0);
            break;
        case 1:
            if (arg0 & 2) {
                func_006E6F3D(D_00DB26B0 * 51 + D_00DB26A8->f08 + 108, D_00DB26BC * 21 + D_00DB26A8->f0A + 4, 0x38d1b717);
            }
            local_18d = D_00DB26A8->f08 + 139;
            local_1Ci = D_00DB26A8->f0A + 39;
            func_006F0DF3(local_18d, local_1Ci, D_0090BEF8, 2, 0x3a83126f);
            func_006F0DF3(local_18d, local_1Ci + 13, D_0090BEFE, 4, 0x3a83126f);
            func_006F0DF3(local_18d, local_1Ci + 26, D_0090BF04, 1, 0x3a83126f);
            for (local_14c = 0; local_14c < 3; local_14c++) {
                switch (local_14c) {
                case 0:
                    func_006F3646(local_18d + 16, local_1Ci + local_14c * 13, D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f02, 3, 7, 0x3a83126f);
                    local_8g[0] = (D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f02 >> 1) + 177;
                    local_8g[1] = D_00DB26A8->f0A + local_14c * 13 + 36;
                    local_4i[0] = 7;
                    local_4i[1] = 11;
                    func_006F23D3((S_006F23D3_8 *)(int)local_8g, 0x38d1b717);
                    break;
                case 1:
                    func_006F3646(local_18d + 16, local_1Ci + local_14c * 13, D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f01, 3, 7, 0x3a83126f);
                    local_8g[0] = (D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f01 >> 1) + 177;
                    local_8g[1] = D_00DB26A8->f0A + local_14c * 13 + 36;
                    local_4i[0] = 7;
                    local_4i[1] = 11;
                    func_006F23D3((S_006F23D3_8 *)(int)local_8g, 0x38d1b717);
                    break;
                case 2:
                    func_006F3646(local_18d + 16, local_1Ci + local_14c * 13, D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f00, 3, 7, 0x3a83126f);
                    local_8g[0] = (D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f00 >> 1) + 177;
                    local_8g[1] = D_00DB26A8->f0A + local_14c * 13 + 36;
                    local_4i[0] = 7;
                    local_4i[1] = 11;
                    func_006F23D3((S_006F23D3_8 *)(int)local_8g, 0x38d1b717);
                }
                local_8g[0] = 177;
                local_8g[1] = D_00DB26A8->f0A + local_14c * 13 + 36;
                local_4i[0] = 134;
                local_4i[1] = 11;
                func_006F1C5F((S_006F1C5F_8 *)(int)local_8g, 0.001f);
            }
            func_006E6F3D(113, D_00DB26D4 * 13 + D_00DB26A8->f0A + 36, 0);
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 132, D_00DB26A8->f0A + 31, 184, 46);
            func_006E3FDD((P_00DC5CF8 *)(int)local_10a, 0.01f);
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 199, D_00DB26A8->f0A + 7, 23, 21);
            func_006DDE99((S_006DDE99_8 *)(int)local_10a, *(int *)((char *)D_00DB26C0 + (D_00DB26BC + D_00DB26B0 * 2) * 4), 0);
            func_006DDD61((S_006DDD61_8 *)(int)local_10a, D_00DB26A8->f08 + 196, D_00DB26A8->f0A + 4, 26, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_10a, 0.0f);
        }
    }
    if (func_006EB572(0x1000, 1)) {
        func_0073B9CA(1);
        switch (D_00DB26B4) {
        case 0:
            D_00DB26BC ^= 1;
            break;
        case 1:
            D_00DB26D4--;
            if (D_00DB26D4 < 0) {
                D_00DB26D4 = 2;
            }
        }
    } else {
        if (func_006EB572(0x4000, 2)) {
            func_0073B9CA(1);
            switch (D_00DB26B4) {
            case 0:
                D_00DB26BC ^= 1;
                break;
            case 1:
                D_00DB26D4++;
                D_00DB26D4 %= 3;
            }
        } else {
            switch (D_00DB26B4) {
            case 0:
                if (func_006EB572(0x8000, 8)) {
                    func_0073B9CA(1);
                    D_00DB26B0 ^= 1;
                }
                if (func_006EB572(0x2000, 4)) {
                    func_0073B9CA(1);
                    D_00DB26B0 ^= 1;
                }
                break;
            case 1:
                switch (D_00DB26D4) {
                case 0:
                    if (func_006EB4D7(0x8000, 8) && D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f02) {
                        if (arg0 & 4) {
                            func_0073B9CA(1);
                        }
                        D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f02--;
                    }
                    if (func_006EB4D7(0x2000, 4) && D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f02 != 255) {
                        if (arg0 & 4) {
                            func_0073B9CA(1);
                        }
                        D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f02++;
                    }
                    break;
                case 1:
                    if (func_006EB4D7(0x8000, 8) && D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f01) {
                        if (arg0 & 4) {
                            func_0073B9CA(1);
                        }
                        D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f01--;
                    }
                    if (func_006EB4D7(0x2000, 4) && D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f01 != 255) {
                        if (arg0 & 4) {
                            func_0073B9CA(1);
                        }
                        D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f01++;
                    }
                    break;
                case 2:
                    if (func_006EB4D7(0x8000, 8) && D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f00) {
                        if (arg0 & 4) {
                            func_0073B9CA(1);
                        }
                        D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f00--;
                    }
                    if (func_006EB4D7(0x2000, 4) && D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f00 != 255) {
                        if (arg0 & 4) {
                            func_0073B9CA(1);
                        }
                        D_00DB26C0[D_00DB26BC + D_00DB26B0 * 2].f00++;
                    }
                }
            }
        }
    }
    if (func_0041AAE4(32)) {
        switch (D_00DB26B4) {
        case 0:
            func_0073B9CA(1);
            D_00DB26B4 = 1;
            D_0090BF44 = 2;
        }
    } else {
        if (func_0041AAE4(64)) {
            func_0073B9CA(4);
            switch (D_00DB26B4) {
            case 0:
                D_00DB26B4 = -1;
                for (local_14c = 0; local_14c < 4; local_14c++) {
                    local_20h = local_14c * 3;
                    D_00910698[local_20h] = D_00DB26C0[local_14c].f02;
                    D_00910699[local_20h] = D_00DB26C0[local_14c].f01;
                    D_0091069A[local_20h] = D_00DB26C0[local_14c].f00;
                }
                func_006DDE5F((int *)&D_00DB26C0[0].f00);
                D_00DB26E4 = 0;
                D_0090BF44 = 0;
                func_0041A18E(0);
                break;
            case 1:
                D_00DB26B4 = 0;
                D_0090BF44 = 1;
                break;
            case 2:
                D_0090BF44 = 1;
                D_00DB26B4 = 1;
            }
        }
    }
}

/* @draft 0x006BAB06 ff7 func_006BAB06 */
void func_006BAB06(int arg0, int arg1)
{
    func_0073F50A(arg0);
    func_0073909A(arg0);
    func_0073F4FD(arg1);
}
