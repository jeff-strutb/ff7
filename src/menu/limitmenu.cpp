#include "game.h"

/* @draft 0x006F8260 ff7 func_006F8260 */
void func_006F8260(void)
{
    func_006EAEF0((S_006EAEF0_8 *)&D_00DBB780, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)&D_00DBB784[0].f34, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0, 0);
    D_00911B98 = 1;
    D_00DBB9B0 = D_00DB2870;
    if (D_00DB28F4 != 1) {
        D_00DBB778 = (P_00DC5CF8 *)D_00911BA0;
    } else {
        D_00DBB778 = (P_00DC5CF8 *)D_00911BC0;
    }
}

/* WHAT IT DOES: Draws the limit menu and handles its input, for one frame.
 * HOW: Marks which of the four levels the character has a limit of, draws them, and then runs the step in
 *      D_00911B98: 0 choose a level to set, 1 the row at the top, 2 choose a level to look at, 3 its
 *      limits, 4 the question before the change. A yes copies the three limits of the level to the
 *      character's battle data. The drawing stands there twice, for the 640 by 480 and the 320 by 240
 *      screen.
 * Entry: frame counter, its bit 1 makes the cursors that wait blink. Exit: nothing. */
/* @implements 0x006F82EA ff7 func_006F82EA */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_006F82EA(int arg0)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    u8 local_8g[4];
    int local_4i;

    for (local_10c = 0; local_10c < 4; local_10c++) {
        local_8g[local_10c] = 0;
        for (local_14d = 0; local_14d < 3; local_14d++) {
            if (D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBB9B0]]].f22 & 1 << local_10c * 3 + local_14d) {
                local_8g[local_10c] = 1;
            }
        }
    }
    local_1Ck = (int)D_00910D94;
    if (D_00DB28F4 != 1) {
        func_006BFA66(D_00DB27F8);
        if (!func_006BF9C8()) {
            switch ((u32)D_00911B98) {
            case 0:
                if (arg0 & 2) {
                    func_006E1578(D_00DBB784[0].f34 * 80 + 293, 84, 0x3dcccccd);
                }
                func_006E1578(D_00DBB780 * 292, D_00DBB778->f0A + D_00DBB784[0].f00 * 137 + 81, 0x3dcccccd);
                func_006EBCC3(42, D_00DBB778->f0A + 13, "3ET", 7, 0x3dcccccd);
                break;
            case 1:
                func_006E1578(D_00DBB784[0].f34 * 80 + 293, 84, 0x3dcccccd);
                break;
            case 2:
                if (arg0 & 2) {
                    func_006E1578(D_00DBB784[0].f34 * 80 + 293, 84, 0x3dcccccd);
                }
                func_006E1578(D_00DBB7F0 * 292, D_00DBB778->f0A + D_00DBB7F4 * 137 + 82, 0x3dcccccd);
                func_006EBCC3(42, D_00DBB778->f0A + 13, "3ELECT", 7, 0x3dcccccd);
                break;
            case 3:
                if (arg0 & 2) {
                    func_006E1578(D_00DBB784[0].f34 * 80 + 293, 84, 0);
                }
                func_006E1578(D_00DBB7F0 * 292 + 28, D_00DBB778->f0A + 9 + D_00DBB7F4 * 137 + D_00DBB82C * 34 + 96, 0);
                func_006EBCC3(42, D_00DBB778->f0A + 13, (char *)func_004195AC(3, func_005C85F4(D_0090AFE8[D_00DB1818[D_00DBB9B0]], D_00DBB7F0 * 3 + D_00DBB7F4 * 6 + D_00DBB82C), 0), 7, 0x3dced917);
                break;
            case 4:
                func_006E1578(D_00DBB778->f18 + 88, D_00DBB778->f1A + D_00DBB864 * 26 + 120, 0);
                func_006EBCC3(D_00DBB778->f18 + 14, D_00DBB778->f1A + 13, "4O", 7, 0);
                func_006EBCC3(D_00DBB778->f18 + 14, D_00DBB778->f1A + 47, "IT", 7, 0);
                func_006EBCC3(D_00DBB778->f18 + 14, D_00DBB778->f1A + 81, "#HANGE", 7, 0);
                func_006EBCC3(D_00DBB778->f18 + 134, D_00DBB778->f1A + 116, D_00910D00, 7, 0);
                func_006EBCC3(D_00DBB778->f18 + 134, D_00DBB778->f1A + 141, D_00910D24, 7, 0);
                func_006DDEE0((P_00DC5CF8 *)((int)D_00DBB778 + 24), 0.0f);
            }
        }
        func_006F9336(arg0);
        for (local_14d = 0; local_14d < 2; local_14d++) {
            for (local_10c = 0; local_10c < 2; local_10c++) {
                if (local_8g[local_14d * 2 + local_10c]) {
                    local_4i = 7;
                } else {
                    local_4i = 0;
                }
                func_006EBCC3(local_10c * 292 + 56, D_00DBB778->f12 + local_14d * 137 + 30, (char *)((local_14d * 2 + local_10c) * 36 + (int)D_00910B98), local_4i, 0x3e99999a);
                for (local_Ch = 0; local_Ch < 3; local_Ch++) {
                    if (D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBB9B0]]].f22 & 1 << local_10c * 3 + local_14d * 6 + local_Ch) {
                        func_006EBCC3(local_10c * 293 + 75, D_00DBB778->f12 + 13 + local_14d * 137 + local_Ch * 34 + 43, (char *)func_004195AC(3, func_005C85F4(D_0090AFE8[D_00DB1818[D_00DBB9B0]], local_10c * 3 + local_14d * 6 + local_Ch), 8), local_4i, 0x3dced917);
                    }
                }
            }
        }
        func_006DDEE0(D_00DBB778, 0.101f);
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DBB778 + 8), 0.201f);
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DBB778 + 16), 0.301f);
    } else {
        func_006BFEC7(D_00DB27F8);
        if (!func_006BF9C8()) {
            switch ((u32)D_00911B98) {
            case 0:
                if (arg0 & 2) {
                    func_006E6F3D(D_00DBB784[0].f34 * 40 + 147, 42, 0x3dcccccd);
                }
                func_006E6F3D(D_00DBB780 * 146, D_00DBB778->f0A + D_00DBB784[0].f00 * 69 + 41, 0x3dcccccd);
                func_006F0CEA(21, D_00DBB778->f0A + 7, "3ET", 7, 0x3dcccccd);
                break;
            case 1:
                func_006E6F3D(D_00DBB784[0].f34 * 40 + 147, 42, 0x3dcccccd);
                break;
            case 2:
                if (arg0 & 2) {
                    func_006E6F3D(D_00DBB784[0].f34 * 40 + 147, 42, 0x3dcccccd);
                }
                func_006E6F3D(D_00DBB7F0 * 146, D_00DBB778->f0A + D_00DBB7F4 * 69 + 42, 0x3dcccccd);
                func_006F0CEA(21, D_00DBB778->f0A + 7, "3ELECT", 7, 0x3dcccccd);
                break;
            case 3:
                if (arg0 & 2) {
                    func_006E6F3D(D_00DBB784[0].f34 * 40 + 147, 42, 0);
                }
                func_006E6F3D(D_00DBB7F0 * 146 + 14, D_00DBB778->f0A + 5 + D_00DBB7F4 * 69 + D_00DBB82C * 17 + 48, 0);
                func_006F0CEA(21, D_00DBB778->f0A + 7, (char *)func_004195AC(3, func_005C85F4(D_0090AFE8[D_00DB1818[D_00DBB9B0]], D_00DBB7F0 * 3 + D_00DBB7F4 * 6 + D_00DBB82C), 0), 7, 0x3dced917);
                break;
            case 4:
                func_006E6F3D(D_00DBB778->f18 + 44, D_00DBB778->f1A + D_00DBB864 * 13 + 61, 0);
                func_006F0CEA(D_00DBB778->f18 + 7, D_00DBB778->f1A + 7, "4O", 7, 0);
                func_006F0CEA(D_00DBB778->f18 + 7, D_00DBB778->f1A + 24, "IT", 7, 0);
                func_006F0CEA(D_00DBB778->f18 + 7, D_00DBB778->f1A + 41, "#HANGE", 7, 0);
                func_006F0CEA(D_00DBB778->f18 + 67, D_00DBB778->f1A + 58, D_00910D00, 7, 0);
                func_006F0CEA(D_00DBB778->f18 + 67, D_00DBB778->f1A + 71, D_00910D24, 7, 0);
                func_006E3FDD((P_00DC5CF8 *)((int)D_00DBB778 + 24), 0.0f);
            }
        }
        func_006F9504(arg0);
        for (local_14d = 0; local_14d < 2; local_14d++) {
            for (local_10c = 0; local_10c < 2; local_10c++) {
                if (local_8g[local_14d * 2 + local_10c]) {
                    local_4i = 7;
                } else {
                    local_4i = 0;
                }
                func_006F0CEA(local_10c * 146 + 28, D_00DBB778->f12 + local_14d * 69 + 15, (char *)((local_14d * 2 + local_10c) * 36 + (int)D_00910B98), local_4i, 0x3e99999a);
                for (local_Ch = 0; local_Ch < 3; local_Ch++) {
                    if (D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBB9B0]]].f22 & 1 << local_10c * 3 + local_14d * 6 + local_Ch) {
                        func_006F0CEA(local_10c * 146 + 38, D_00DBB778->f12 + 7 + local_14d * 69 + local_Ch * 17 + 22, (char *)func_004195AC(3, func_005C85F4(D_0090AFE8[D_00DB1818[D_00DBB9B0]], local_10c * 3 + local_14d * 6 + local_Ch), 8), local_4i, 0x3dced917);
                    }
                }
            }
        }
        func_006E3FDD(D_00DBB778, 0.101f);
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DBB778 + 8), 0.201f);
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DBB778 + 16), 0.301f);
    }
    if (!func_006BF9C8() && !func_006BAB30()) {
        func_006EAF72((S_006EAF72_8 *)(D_00911B98 * 56 + (int)&D_00DBB780));
        switch ((u32)D_00911B98) {
        case 0:
            if (func_0041AAE4(64)) {
                D_00911B98 = 1;
            } else {
                if (func_0041AAE4(32)) {
                    if (local_8g[D_00DBB784[0].f00 * 2 + D_00DBB780]) {
                        func_006EAEF0((S_006EAEF0_8 *)D_00DBB860, 0, 1, 1, 2, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0);
                        D_00911B98 = 4;
                    } else {
                        func_0073B9CA(3);
                    }
                }
            }
            break;
        case 1:
            if (func_0041AAE4(64)) {
                func_0073B9CA(4);
                func_006BF9D2(5, 0);
                func_006BCCAE(0);
            } else {
                if (func_0041AAE4(32)) {
                    if (!D_00DBB784[0].f34) {
                        func_006EAEF0((S_006EAEF0_8 *)&D_00DBB780, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0, 0);
                        D_00911B98 = 0;
                    } else {
                        func_006EAEF0((S_006EAEF0_8 *)&D_00DBB7F0, 0, 0, 2, 2, 0, 0, 2, 2, 0, 0, 1, 1, 0, 0);
                        D_00911B98 = 2;
                    }
                } else {
                    if (func_006EB5B1(4)) {
                        func_0073B9CA(1);
                        do {
                            D_00DBB9B0--;
                            if (D_00DBB9B0 < 0) {
                                D_00DBB9B0 = 2;
                            }
                        } while (D_00DB1818[D_00DBB9B0] == 255);
                    } else {
                        if (func_006EB5B1(8)) {
                            func_0073B9CA(1);
                            do {
                                D_00DBB9B0++;
                                if (D_00DBB9B0 > 2) {
                                    D_00DBB9B0 = 0;
                                }
                            } while (D_00DB1818[D_00DBB9B0] == 255);
                        }
                    }
                }
            }
            break;
        case 2:
            if (func_0041AAE4(32)) {
                if (local_8g[D_00DBB7F4 * 2 + D_00DBB7F0]) {
                    D_00911B98 = 3;
                    local_14d = 0;
                    for (local_18f = local_14d; local_14d < 3; local_14d++) {
                        if (D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBB9B0]]].f22 & 1 << (D_00DBB7F4 * 2 + D_00DBB7F0) * 3 + local_14d) {
                            local_18f++;
                        }
                    }
                    func_006EAEF0((S_006EAEF0_8 *)D_00DBB828, 0, 0, 1, local_18f, 0, 0, 1, local_18f, 0, 0, 0, 1, 0, 0);
                } else {
                    func_0073B9CA(3);
                }
            } else {
                if (func_0041AAE4(64)) {
                    D_00911B98 = 1;
                    func_0073B9CA(4);
                }
            }
            break;
        case 3:
            if (func_0041AAE4(64)) {
                D_00911B98 = 2;
                func_0073B9CA(4);
            }
            break;
        case 4:
            if (func_0041AAE4(32)) {
                if (!D_00DBB784[D_00911B98].f00) {
                    func_0073B9CA(1);
                    D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBB9B0]]].f0F = 0;
                    for (local_Ch = 0; local_Ch < 3; local_Ch++) {
                        *(u8 *)((char *)D_00DABA81 + D_00DBB9B0 * 1088 + local_Ch + 171) = func_005C85F4(D_0090AFE8[D_00DB1818[D_00DBB9B0]], D_00DBB780 * 3 + D_00DBB784[0].f00 * 6 + local_Ch);
                        memcpy((char *)((int)D_00DABB34 + D_00DBB9B0 * 0x440 + local_Ch * 28), (char *)(local_1Ck + func_005C85F4(D_0090AFE8[D_00DB1818[D_00DBB9B0]], D_00DBB780 * 3 + D_00DBB784[0].f00 * 6 + local_Ch) * 28), 28);
                    }
                    D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBB9B0]]].f0E = D_00DBB784[0].f00 * 2 + D_00DBB780 + 1;
                    func_006BAB3C(",IMIT", 7);
                    D_00911B98 = 1;
                } else {
                    func_0073B9CA(1);
                    D_00911B98 = 0;
                }
            } else {
                if (func_006EB561(64)) {
                    func_0073B9CA(4);
                    D_00911B98 = 0;
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006F9336 ff7 func_006F9336 */
void func_006F9336(int arg0)
{
    int local_8a;
    u8 local_4i;

    func_006BC462(109, 20, D_00DBB9B0, 0x3dcccccd);
    func_006DCE1B(18, 9, D_00DBB9B0, 0x3dcccccd);
    func_006EBCC3(327, 19, ",IMIT", 7, 0x3dcccccd);
    local_4i = D_0090AFE8[D_00DB1818[D_00DBB9B0]];
    if (D_00DB1374[local_4i].f0F == 255) {
        local_8a = D_0090C1C8[arg0 >> 1 & 7];
    } else if (D_00DB1374[local_4i].f1F & 0x10) {
        local_8a = D_0090C1C8[0];
    } else if (D_00DB1374[local_4i].f1F & 0x20) {
        local_8a = D_0090C1D0;
    } else {
        local_8a = -0x7f7fdfb0;
    }
    func_006ED506(341, 44, D_00DB1374[local_4i].f0F * 116 / 256, 11, local_8a, 0x3dcccccd);
    func_006EDDBB(337, 43, 136, 8, 64, 8, 7, 0, 0, 0x3dcccccd);
    func_006EF8F4(420, 23, D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBB9B0]]].f0E, 1, 7, 0x3dcccccd);
    func_006EBCC3(337, 81, D_00910C4C, 7, 0x3dcccccd);
    func_006EBCC3(417, 81, D_00910C70, 7, 0x3dcccccd);
}

/* @draft 0x006F9504 ff7 func_006F9504 */
void func_006F9504(int arg0)
{
    int local_8a;
    u8 local_4i;

    func_006BC888(55, 10, D_00DBB9B0, 0x3dcccccd);
    func_006E308E(9, 5, D_00DBB9B0, 0x3dcccccd);
    func_006F0CEA(164, 10, ",IMIT", 7, 0x3dcccccd);
    local_4i = D_0090AFE8[D_00DB1818[D_00DBB9B0]];
    if (D_00DB1374[local_4i].f0F == 255) {
        local_8a = D_0090C1C8[arg0 >> 1 & 7];
    } else if (D_00DB1374[local_4i].f1F & 0x10) {
        local_8a = D_0090C1C8[0];
    } else if (D_00DB1374[local_4i].f1F & 0x20) {
        local_8a = D_0090C1D0;
    } else {
        local_8a = -0x7f7fdfb0;
    }
    func_006F261D(171, 22, D_00DB1374[local_4i].f0F * 58 / 256, 6, local_8a, 0x3dcccccd);
    func_006F2F00(169, 22, 136, 8, 64, 8, 7, 0, 0, 0x3dcccccd);
    func_006F3116(210, 12, D_00DB1374[D_0090AFE8[D_00DB1818[D_00DBB9B0]]].f0E, 1, 7, 0x3dcccccd);
    func_006F0CEA(169, 41, D_00910C4C, 7, 0x3dcccccd);
    func_006F0CEA(209, 41, D_00910C70, 7, 0x3dcccccd);
}

/* @draft 0x006F96D2 ff7 func_006F96D2 */
void func_006F96D2(void)
{
}

/* @draft 0x006F96D7 ff7 func_006F96D7 */
void func_006F96D7(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_10d = (int)D_00910D94;
    for (local_Cf = 0; local_Cf < 3; local_Cf++) {
        if (D_00DB1818[local_Cf] == 255) {
            continue;
        }
        local_14i = D_0090AFE8[D_00DB1818[local_Cf]];
        local_4i = D_00DB1374[local_14i].f0E - 1;
        for (local_8f = 0; local_8f < 3; local_8f++) {
            *(u8 *)((char *)D_00DABA81 + local_Cf * 1088 + local_8f + 171) = func_005C85F4(local_14i, local_4i * 3 + local_8f);
            *(Block28 *)((char *)D_00DABB34 + local_Cf * 1088 + local_8f * 28) = *(Block28 *)((char *)local_10d + func_005C85F4(local_14i, local_4i * 3 + local_8f) * 28);
        }
    }
}
