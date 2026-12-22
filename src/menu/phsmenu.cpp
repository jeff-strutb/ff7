#include "game.h"

/* @draft 0x006F6250 ff7 func_006F6250 */
void func_006F6250(int arg0, int arg1)
{
    int local_8a;
    S_006F6250_m4 *local_4i;

    local_8a = D_00DBB754;
    local_4i = (S_006F6250_m4 *)&D_00DB1374[0].f00;
    func_006EBCC3(arg0 + 93, arg1, (char *)func_006BCCDB(local_4i[local_8a].f1C + 128), 7, 0x3dced917);
    func_006EBCC3(arg0 + 93, arg1 + 67, (char *)func_006BCCDB(local_4i[local_8a].f1D + 256), 7, 0x3dced917);
    if (local_4i[local_8a].f1E != 255) {
        func_006EBCC3(arg0 + 93, arg1 + 137, (char *)func_006BCCDB(local_4i[local_8a].f1E + 288), 7, 0x3dced917);
    }
    func_006EBCC3(arg0 + 27, arg1, D_00910AE2, 5, 0x3dced917);
    func_006EBCC3(arg0 + 27, arg1 + 67, D_00910AF8, 5, 0x3dced917);
    func_006EBCC3(arg0 + 27, arg1 + 137, D_00910B0E, 5, 0x3dced917);
    func_006F642A(arg0 + 77, arg1 + 34, (u8 *)(local_4i[local_8a].f1C * 44 + (int)&D_00DAFD18[0].f1C), (int *)((int)local_4i + local_8a * 132 + 64));
    func_006F642A(arg0 + 77, arg1 + 103, (u8 *)(local_4i[local_8a].f1D * 36 + (int)&D_00DAE2CA[0].f07), (int *)((int)local_4i + local_8a * 132 + 96));
}

/* @draft 0x006F642A ff7 func_006F642A */
void func_006F642A(int arg0, int arg1, u8 *arg2, int *arg3)
{
    int local_10i;
    s16 local_Cd[2];
    s16 local_8e[2];
    int local_4i;

    for (local_10i = 0; local_10i < 8; local_10i++) {
        if (arg2[local_10i]) {
            if ((arg3[local_10i] & 0xff) != 255) {
                local_4i = func_006C1EB3(arg3[local_10i] & 0xff);
                func_006EDDBB(arg0 + local_10i * 28, arg1, 128, 32, 16, 16, local_4i, 1, 0, 0x3dcccccd);
            }
            if (arg2[local_10i] > 4) {
                func_006EDDBB(arg0 + local_10i * 28, arg1, 128, 48, 16, 16, 1, 0, 0, 0x3dced917);
            } else {
                func_006EDDBB(arg0 + local_10i * 28, arg1, 112, 32, 16, 16, 1, 0, 0, 0x3dced917);
            }
        }
    }
    for (local_10i = 0; local_10i < 8; local_10i++) {
        if (arg2[local_10i] && (arg2[local_10i] == 3 || arg2[local_10i] == 7)) {
            func_006EDDBB(arg0 + local_10i * 28 + (-12), arg1, 112, 48, 16, 16, 1, 0, 0, 0x3dcd013b);
        }
    }
    local_Cd[0] = arg0 - 3;
    local_Cd[1] = arg1;
    local_8e[0] = 226;
    local_8e[1] = 24;
    func_006ECBCC((S_006ECBCC_8 *)(int)local_Cd, 0.101f);
}

/* @draft 0x006F65D5 ff7 func_006F65D5 */
void func_006F65D5(int arg0, int arg1)
{
    int local_8a;
    S_006F65D5_m4 *local_4i;

    local_8a = D_00DBB754;
    local_4i = (S_006F65D5_m4 *)&D_00DB1374[0].f00;
    func_006F0CEA(arg0 + 47, arg1, (char *)func_006BCCDB(local_4i[local_8a].f1C + 128), 7, 0x3dced917);
    func_006F0CEA(arg0 + 47, arg1 + 34, (char *)func_006BCCDB(local_4i[local_8a].f1D + 256), 7, 0x3dced917);
    if (local_4i[local_8a].f1E != 255) {
        func_006F0CEA(arg0 + 47, arg1 + 69, (char *)func_006BCCDB(local_4i[local_8a].f1E + 288), 7, 0x3dced917);
    }
    func_006F0CEA(arg0 + 14, arg1, D_00910AE2, 5, 0x3dced917);
    func_006F0CEA(arg0 + 14, arg1 + 34, D_00910AF8, 5, 0x3dced917);
    func_006F0CEA(arg0 + 14, arg1 + 69, D_00910B0E, 5, 0x3dced917);
    func_006F67A9(arg0 + 39, arg1 + 17, (u8 *)(local_4i[local_8a].f1C * 44 + (int)&D_00DAFD18[0].f1C), (int *)((int)local_4i + local_8a * 132 + 64));
    func_006F67A9(arg0 + 39, arg1 + 52, (u8 *)(local_4i[local_8a].f1D * 36 + (int)&D_00DAE2CA[0].f07), (int *)((int)local_4i + local_8a * 132 + 96));
}

/* @draft 0x006F67A9 ff7 func_006F67A9 */
void func_006F67A9(int arg0, int arg1, u8 *arg2, int *arg3)
{
    int local_10i;
    s16 local_Cd[2];
    s16 local_8e[2];
    int local_4i;

    for (local_10i = 0; local_10i < 8; local_10i++) {
        if (arg2[local_10i]) {
            if ((arg3[local_10i] & 0xff) != 255) {
                local_4i = func_006C1EB3(arg3[local_10i] & 0xff);
                func_006F2F00(arg0 + local_10i * 14, arg1, 128, 32, 16, 16, local_4i, 1, 0, 0x3dcccccd);
            }
            if (arg2[local_10i] > 4) {
                func_006F2F00(arg0 + local_10i * 14, arg1, 128, 48, 16, 16, 1, 0, 0, 0x3dced917);
            } else {
                func_006F2F00(arg0 + local_10i * 14, arg1, 112, 32, 16, 16, 1, 0, 0, 0x3dced917);
            }
        }
    }
    for (local_10i = 0; local_10i < 8; local_10i++) {
        if (arg2[local_10i] && (arg2[local_10i] == 3 || arg2[local_10i] == 7)) {
            func_006F2F00(arg0 + local_10i * 14 + (-7), arg1, 112, 48, 16, 16, 1, 0, 0, 0x3dcd013b);
        }
    }
    local_Cd[0] = arg0 - 2;
    local_Cd[1] = arg1;
    local_8e[0] = 113;
    local_8e[1] = 12;
    func_006F1C5F((S_006F1C5F_8 *)(int)local_Cd, 0.101f);
}

/* @draft 0x006F6954 ff7 func_006F6954 */
void func_006F6954(void)
{
    D_00DBB768 = D_00910B40;
    switch (D_00910B40) {
    case 0:
        if (D_00DB23C4 & 1 << D_00DB1818[D_00DBB764]) {
            func_0073B9CA(3);
            return;
        }
        D_00DBB73C = D_00DB1818[D_00DBB764];
        D_00DBB75C = (u8 *)(D_00DBB764 + (int)&D_00DB1818[0]);
        D_00DBB728 = D_00DBB764;
        break;
    case 1:
        if (D_00DB23C4 & 1 << *(u8 *)((char *)D_00DBB730 + D_00DBB704 + D_00DBB710 * 3)) {
            func_0073B9CA(3);
            return;
        }
        D_00DBB73C = *(u8 *)((char *)D_00DBB730 + D_00DBB704 + D_00DBB710 * 3);
        D_00DBB75C = (u8 *)((int)&D_00DBB730[0].f00 + D_00DBB704 + D_00DBB710 * 3);
        D_00DBB724 = D_00DBB704;
        D_00DBB728 = D_00DBB710;
    }
    D_00DBB700 = 1;
    D_00DBB708 = D_00DBB764;
}

/* @draft 0x006F6A83 ff7 func_006F6A83 */
void func_006F6A83(void)
{
    int local_8a;
    u8 local_4i;

    switch (D_00910B40) {
    case 0:
        if (D_00DB23C4 & 1 << D_00DB1818[D_00DBB764]) {
            func_0073B9CA(3);
            return;
        }
        D_00DBB740 = D_00DB1818[D_00DBB764];
        D_00DBB720 = (u8 *)(D_00DBB764 + (int)&D_00DB1818[0]);
        break;
    case 1:
        if (D_00DB23C4 & 1 << *(u8 *)((char *)D_00DBB730 + D_00DBB704 + D_00DBB710 * 3)) {
            func_0073B9CA(3);
            return;
        }
        D_00DBB740 = *(u8 *)((char *)D_00DBB730 + D_00DBB704 + D_00DBB710 * 3);
        D_00DBB720 = (u8 *)((int)&D_00DBB730[0].f00 + D_00DBB704 + D_00DBB710 * 3);
    }
    D_00DBB700 = 0;
    if (*D_00DBB75C == *D_00DBB720 && *D_00DBB720 != 255) {
        D_00910B3C = D_00910B40;
        D_00910B40 = 2;
        D_00DBB754 = *D_00DBB720;
    }
    local_4i = *D_00DBB75C;
    *D_00DBB75C = *D_00DBB720;
    *D_00DBB720 = local_4i;
    for (local_8a = 0; local_8a < 3; local_8a++) {
        if (D_00DB1818[local_8a] != 255) {
            func_006BB61B(local_8a);
            func_005CB23C(local_8a);
        }
    }
}

/* @draft 0x006F6C35 ff7 func_006F6C35 */
void func_006F6C35(void)
{
    switch (D_00DBB700) {
    case 0:
        func_006F6954();
        break;
    case 1:
        func_006F6A83();
    }
}

/* @draft 0x006F6C5F ff7 func_006F6C5F */
void func_006F6C5F(int arg0)
{
    u8 local_Cb;
    int local_8;
    int local_4i;

    local_Cb = D_00DB1818[0];
    for (local_8 = 0; local_8 < 9; local_8++) {
        D_00DB1818[0] = local_8;
        func_006BB61B(0);
        func_005CB23C(0);
    }
    D_00DB1818[0] = local_Cb;
    func_006BB61B(0);
    func_005CB23C(0);
    D_00DBB748 = arg0;
    D_00DBB700 = 0;
    if (D_00DB28F4 != 1) {
        D_00DBB70C = (P_00DBB70C *)D_00910B58;
    } else {
        D_00DBB70C = (P_00DBB70C *)D_00910B78;
    }
    if (D_00DBB748) {
        func_006B7D53(0);
    } else {
        func_006B7D53(2);
    }
    D_00910B40 = 0;
    for (local_8 = 0; local_8 < 9; local_8++) {
        *(u8 *)((char *)D_00DBB730 + local_8) = 255;
    }
    local_8 = 0;
    for (local_4i = local_8; local_8 < 9; local_8++) {
        if (D_00DB1818[0] != local_8 && (D_00DB1819 != local_8 && (D_00DB181A != local_8 && D_00DB23C6 & 1 << local_8))) {
            *(u8 *)((char *)D_00DBB730 + local_4i) = local_8;
            local_4i++;
        }
    }
    D_00DBB710 = 0;
    D_00DBB704 = D_00DBB710;
    D_00DBB708 = D_00DBB704;
    D_00DBB764 = D_00DBB708;
}

/* @draft 0x006F6DE2 ff7 func_006F6DE2 */
int func_006F6DE2(void)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    for (local_4i = local_8a; local_8a < 3; local_8a++) {
        if (D_00DB1818[local_8a] != 255) {
            local_4i++;
        }
    }
    if (D_00DBB748) {
        if (local_4i != D_00DBB714) {
            return 0;
        }
    } else if (local_4i != 3) {
        return 0;
    }
    return 1;
}

/* @draft 0x006F6E50 ff7 func_006F6E50 */
void func_006F6E50(int arg0)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_10e = 0;
    if (D_00DBB748) {
        if (!D_00DBB718) {
            if (!func_00718D70(-15)) {
                D_00DBB718 = 1;
            }
        } else {
            if (D_00DBB718 == 2 && func_00718D70(15) == 255) {
                D_00DBB718 = -1;
                D_00DB28CC = 0;
            }
        }
    }
    if ((D_00DBB748 && D_00DBB718 == 1) || (!func_006BF9C8() && !D_00DBB748)) {
        local_14g = D_00910B40 ? D_00DBB704 : 0;
        if (func_006EB572(0x1000, 1)) {
            switch (D_00910B40) {
            case 0:
                func_0073B9CA(1);
                D_00DBB764--;
                if (D_00DBB764 < 0) {
                    D_00DBB764 = 2;
                }
                break;
            case 1:
                if (D_00DBB710 > 0) {
                    func_0073B9CA(1);
                    D_00DBB710--;
                } else {
                    D_00DBB710 = 0;
                }
            }
        } else {
            if (func_006EB572(0x4000, 2)) {
                switch (D_00910B40) {
                case 0:
                    func_0073B9CA(1);
                    D_00DBB764++;
                    D_00DBB764 %= 3;
                    break;
                case 1:
                    if (D_00DBB710 < 2) {
                        func_0073B9CA(1);
                        D_00DBB710++;
                    } else {
                        D_00DBB710 = 2;
                    }
                }
            } else {
                if (func_006EB5C2(0x8000, 8, D_00DBB704)) {
                    switch (D_00910B40) {
                    case 1:
                        if (!local_14g) {
                            D_00910B40 = 0;
                        } else if (D_00DBB704 > 0) {
                            func_0073B9CA(1);
                            D_00DBB704--;
                        } else {
                            D_00DBB704 = 0;
                        }
                    }
                } else {
                    if (func_006EB572(0x2000, 4)) {
                        switch (D_00910B40) {
                        case 0:
                            D_00910B40 = 1;
                            break;
                        case 1:
                            if (D_00DBB704 < 2) {
                                func_0073B9CA(1);
                                D_00DBB704++;
                            } else {
                                D_00DBB704 = 2;
                            }
                        }
                    }
                }
            }
        }
        if (func_0041AAE4(32)) {
            switch (D_00910B40) {
            case 0:
            case 1:
                func_0073B9CA(1);
                func_006F6C35();
                break;
            case 2:
                func_0073B9CA(4);
                D_00910B40 = D_00910B3C;
                local_10e = 1;
                D_00DBB708 = D_00DBB764;
            }
        } else {
            if (func_0041AAE4(64)) {
                switch (D_00910B40) {
                case 0:
                    if (D_00DBB700) {
                        func_0073B9CA(4);
                        D_00DBB700 = 0;
                        local_10e = 1;
                    }
                    break;
                case 1:
                    if (D_00DBB700) {
                        D_00DBB700 = 0;
                        local_10e = 1;
                    }
                    break;
                case 2:
                    func_0073B9CA(4);
                    D_00910B40 = D_00910B3C;
                    local_10e = 1;
                }
            }
        }
        if (D_00DBB748) {
            if ((func_0041AAE4(0x800) || (func_0041AAE4(64) && !D_00DBB700)) && !local_10e) {
                if (!func_006F6DE2()) {
                    func_0073B9CA(3);
                } else {
                    func_0073B9CA(1);
                    D_00DBB718 = 2;
                    func_006C3DC9(0);
                }
            }
        } else {
            if (func_0041AAE4(64) && (!D_00DBB700 && !local_10e)) {
                if (!func_006F6DE2()) {
                    func_0073B9CA(3);
                } else {
                    func_006C24BB();
                    D_00DB270C = 1;
                    func_006BF9D2(5, 0);
                    func_006BCCAE(0);
                    func_0073B9CA(4);
                }
            }
        }
    }
    if (D_00DB28F4 != 1) {
        if (D_00DBB748) {
            func_006EBCC3(508, 14, D_00910800, 7, 0);
            func_006DDEE0((P_00DC5CF8 *)D_00910B48, 0.1f);
            if (arg0 & 0x80) {
                func_006EBCC3(26, 13, (char *)((D_00DBB714 + 1) * 38 + (int)D_00910800), 7, 0x3dcccccd);
            } else if (D_00DBB71C) {
                if (D_00DBB71C < 6) {
                    func_006EBCC3(26, 13, "3PLIT", 7, 0x3dcccccd);
                } else {
                    func_006EBCC3(26, 13, "3PLIT", 7, 0x3dcccccd);
                }
            } else {
                func_006EBCC3(26, 13, "3ELECT", 7, 0x3dcccccd);
            }
        } else {
            func_006BFA66(D_00DB27F8);
            func_006EBCC3(27, 13, "0LEASE", 7, 0x3dcccccd);
        }
        if (D_00DBB700) {
            switch (D_00DBB768) {
            case 0:
                if (arg0 & 2) {
                    func_006E1578(-5, D_00DBB70C->f0A + D_00DBB728 * 137 + 62, 0x3dcccccd);
                }
                break;
            case 1:
                if (arg0 & 2) {
                    func_006E1578(D_00DBB70C->f18 + D_00DBB724 * 77 + 14, D_00DBB70C->f1A + D_00DBB728 * 99 + 54, 0x3dcccccd);
                }
            }
        }
        switch (D_00910B40) {
        case 0:
            func_006E1578(0, D_00DBB70C->f0A + D_00DBB764 * 137 + 69, 0x3dcf0d84);
            break;
        case 1:
            func_006E1578(D_00DBB70C->f18 + D_00DBB704 * 77 + 19, D_00DBB70C->f1A + D_00DBB710 * 99 + 60, 0x3dcd0679);
            local_18 = *(u8 *)((char *)D_00DBB730 + D_00DBB704 + D_00DBB710 * 3);
            if (local_18 != 255) {
                func_006BBC1A(D_00DBB70C->f10 + 131, D_00DBB70C->f12 + 17, local_18, 0x3dced917);
                if (func_006BF9C8() != 5) {
                    func_006DD026(D_00DBB70C->f10 + 38, D_00DBB70C->f12 + 9, 80, 96, local_18, 0x3dced917);
                }
            }
            break;
        case 2:
            if (D_00910B3C == 1) {
                local_18 = *(u8 *)((char *)D_00DBB730 + D_00DBB704 + D_00DBB710 * 3);
                func_006BBC1A(D_00DBB70C->f10 + 131, D_00DBB70C->f12 + 17, local_18, 0x3dcccccd);
                if (func_006BF9C8() != 5) {
                    func_006DD026(D_00DBB70C->f10 + 38, D_00DBB70C->f12 + 9, 80, 96, local_18, 0x3dced917);
                }
            } else if (arg0 & 2) {
                func_006E1578(0, D_00DBB70C->f0A + D_00DBB708 * 137 + 69, 0x3dcccccd);
            }
            func_006F6250(320, 309);
            func_006F7D0C(arg0);
        }
        if (D_00910B40 != 2) {
            for (local_Cg = 0; local_Cg < 3; local_Cg++) {
                for (local_8g = 0; local_8g < 3; local_8g++) {
                    local_18 = *(u8 *)((char *)D_00DBB730 + local_8g + local_Cg * 3);
                    if (local_18 != 255 && func_006BF9C8() != 5) {
                        func_006DD026(D_00DBB70C->f18 + local_8g * 77 + 45, D_00DBB70C->f1A + local_Cg * 99 + 13, 67, 80, local_18, 0x3dced917);
                    }
                }
            }
        }
        for (local_4i = 0; local_4i < 3; local_4i++) {
            if (D_00DB1818[local_4i] != 255) {
                local_18 = D_0090AFE8[D_00DB1818[local_4i]];
                func_006BC462(134, D_00DBB70C->f0A + local_4i * 137 + 26, local_4i, 0x3dcccccd);
                if (func_006BF9C8() != 5) {
                    func_006DD026(32, D_00DBB70C->f0A + local_4i * 137 + 17, 80, 96, local_18, 0x3de147ae);
                }
            }
        }
        for (local_4i = 0; local_4i < 3; local_4i++) {
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DBB70C + local_4i * 8), 0.3f);
        }
        func_006DDEE0((P_00DC5CF8 *)((int)D_00DBB70C + 24), 0.4f);
    } else {
        if (D_00DBB748) {
            func_006F0CEA(262, 7, D_00910800, 7, 0);
            func_006E3FDD((P_00DC5CF8 *)D_00910B50, 0.1f);
            if (arg0 & 0x80) {
                func_006F0CEA(13, 7, (char *)((D_00DBB714 + 1) * 38 + (int)D_00910800), 7, 0x3dcccccd);
            } else if (D_00DBB71C) {
                if (D_00DBB71C < 6) {
                    func_006F0CEA(13, 7, "3PLIT", 7, 0x3dcccccd);
                } else {
                    func_006F0CEA(13, 7, "3PLIT", 7, 0x3dcccccd);
                }
            } else {
                func_006F0CEA(13, 7, "3ELECT", 7, 0x3dcccccd);
            }
        } else {
            func_006BFEC7(D_00DB27F8);
            func_006F0CEA(13, 7, "0LEASE", 7, 0x3dcccccd);
        }
        if (D_00DBB700) {
            switch (D_00DBB768) {
            case 0:
                if (arg0 & 2) {
                    func_006E6F3D(-3, D_00DBB70C->f0A + D_00DBB728 * 69 + 31, 0x3dcccccd);
                }
                break;
            case 1:
                if (arg0 & 2) {
                    func_006E6F3D(D_00DBB70C->f18 + D_00DBB724 * 39 + 7, D_00DBB70C->f1A + D_00DBB728 * 50 + 28, 0x3dcccccd);
                }
            }
        }
        switch (D_00910B40) {
        case 0:
            func_006E6F3D(0, D_00DBB70C->f0A + D_00DBB764 * 69 + 35, 0x3dcf0d84);
            break;
        case 1:
            func_006E6F3D(D_00DBB70C->f18 + D_00DBB704 * 39 + 10, D_00DBB70C->f1A + D_00DBB710 * 50 + 31, 0x3dcd0679);
            local_18 = *(u8 *)((char *)D_00DBB730 + D_00DBB704 + D_00DBB710 * 3);
            if (local_18 != 255) {
                func_006BC03E(D_00DBB70C->f10 + 66, D_00DBB70C->f12 + 9, local_18, 0x3dced917);
                if (func_006BF9C8() != 5) {
                    func_006E32AC(D_00DBB70C->f10 + 19, D_00DBB70C->f12 + 5, 40, 48, local_18, 0x3dced917);
                }
            }
            break;
        case 2:
            if (D_00910B3C == 1) {
                local_18 = *(u8 *)((char *)D_00DBB730 + D_00DBB704 + D_00DBB710 * 3);
                func_006BC03E(D_00DBB70C->f10 + 66, D_00DBB70C->f12 + 9, local_18, 0x3dcccccd);
                if (func_006BF9C8() != 5) {
                    func_006E32AC(D_00DBB70C->f10 + 19, D_00DBB70C->f12 + 5, 40, 48, local_18, 0x3dced917);
                }
            } else if (arg0 & 2) {
                func_006E6F3D(0, D_00DBB70C->f0A + D_00DBB708 * 69 + 35, 0x3dcccccd);
            }
            func_006F65D5(160, 155);
            func_006F7ED9(arg0);
        }
        if (D_00910B40 != 2) {
            for (local_Cg = 0; local_Cg < 3; local_Cg++) {
                for (local_8g = 0; local_8g < 3; local_8g++) {
                    local_18 = *(u8 *)((char *)D_00DBB730 + local_8g + local_Cg * 3);
                    if (local_18 != 255 && func_006BF9C8() != 5) {
                        func_006E32AC(D_00DBB70C->f18 + local_8g * 39 + 23, D_00DBB70C->f1A + local_Cg * 50 + 7, 34, 40, local_18, 0x3dced917);
                    }
                }
            }
        }
        for (local_4i = 0; local_4i < 3; local_4i++) {
            if (D_00DB1818[local_4i] != 255) {
                local_18 = D_0090AFE8[D_00DB1818[local_4i]];
                func_006BC888(67, D_00DBB70C->f0A + local_4i * 69 + 13, local_4i, 0x3dcccccd);
                if (func_006BF9C8() != 5) {
                    func_006E32AC(16, D_00DBB70C->f0A + local_4i * 69 + 9, 40, 48, local_18, 0x3de147ae);
                }
            }
        }
        for (local_4i = 0; local_4i < 3; local_4i++) {
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DBB70C + local_4i * 8), 0.3f);
        }
        func_006E3FDD((P_00DC5CF8 *)((int)D_00DBB70C + 24), 0.4f);
    }
}

/* @draft 0x006F7D0C ff7 func_006F7D0C */
void func_006F7D0C(int arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = 174;
    local_Cd = 51;
    local_10i = D_00DBB754;
    local_8e = local_10i;
    func_006ED506(425, local_4i + 44, D_00DB1374[local_10i].f21 * 2, 13, -0x7f7fdfe0, 0x3dcd013b);
    func_006EDDBB(421, local_4i + 45, 136, 8, 64, 8, 7, 0, 0, 0x3dced917);
    func_006EDDBB(584, local_4i + 17, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    func_006EDDBB(584, local_4i + 71, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    func_006EF8F4(local_Cd + 413, local_4i + 17, D_00DB1374[local_10i].f3C, 10, 7, 0x3dced917);
    func_006EF8F4(local_Cd + 413, local_4i + 71, D_00DB1374[local_10i].f80, 10, 7, 0x3dced917);
    func_006EBCC3(local_Cd + 367 - func_006EB662((char *)func_004195AC(8, 9, 8)), local_4i + 12, (char *)func_004195AC(8, 9, 8), 7, 0x3dced917);
    func_006EBCC3(local_Cd + 367 - func_006EB662((char *)func_004195AC(8, 44, 8)), local_4i + 66, (char *)func_004195AC(8, 44, 8), 7, 0x3dced917);
}

/* @draft 0x006F7ED9 ff7 func_006F7ED9 */
void func_006F7ED9(int arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = 87;
    local_Cd = 26;
    local_10i = D_00DBB754;
    local_8e = local_10i;
    func_006F261D(213, local_4i + 23, D_00DB1374[local_10i].f21, 6, -0x7f7fdfe0, 0x3dcd013b);
    func_006F2F00(211, local_4i + 23, 136, 8, 64, 8, 7, 0, 0, 0x3dced917);
    func_006F2F00(292, local_4i + 9, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    func_006F2F00(292, local_4i + 36, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    func_006F3116(local_Cd + 207, local_4i + 9, D_00DB1374[local_10i].f3C, 10, 7, 0x3dced917);
    func_006F3116(local_Cd + 207, local_4i + 36, D_00DB1374[local_10i].f80, 10, 7, 0x3dced917);
    func_006F0CEA(local_Cd + 184 - func_006F0718((char *)func_004195AC(8, 9, 8)), local_4i + 6, (char *)func_004195AC(8, 9, 8), 7, 0x3dced917);
    func_006F0CEA(local_Cd + 184 - func_006F0718((char *)func_004195AC(8, 44, 8)), local_4i + 33, (char *)func_004195AC(8, 44, 8), 7, 0x3dced917);
}

/* @draft 0x006F80A4 ff7 func_006F80A4 */
void func_006F80A4(int arg0)
{
    u8 local_8a;
    int local_4i;

    if (!D_00DBB770) {
        D_00DB27F8 = 9;
        D_00DBB714 = arg0;
        D_00DBB71C = 0;
        if (!arg0) {
            D_00DBB714 = 3;
        } else if (arg0 < 4) {
            D_00DBB714 = arg0;
        } else {
            D_00DBB71C = arg0;
            switch (arg0 - 4) {
            case 0:
            case 1:
            case 2:
            case 3:
                D_00DBB714 = 3;
                break;
            case 4:
                D_00DBB714 = 2;
            }
        }
        D_00DBB718 = 0;
        D_00DBB74C = D_00DBB718;
        func_006F6C5F(1);
        D_00DBB744 = 0;
        func_0041B048(200, 50);
        D_00DB28CC = 1;
        D_00DBB770 = D_00DB28CC;
    }
    func_006F6E50(D_00DBB74C);
    if (D_00DBB718 == -1) {
        D_00DB28CC = 0;
        D_00DBB770 = D_00DB28CC;
    }
    D_00DBB744 ^= 1;
    D_00DBB74C++;
    if (D_00DBB770 != 1 && D_00DBB718 == -1) {
        for (local_4i = 0; local_4i < 3; local_4i++) {
            local_8a = D_00DB1818[local_4i];
            if (local_8a == 255) {
                continue;
            }
            func_006BB61B(local_4i);
            func_005CB23C(local_4i);
        }
        func_006C25A8();
        func_006C1EDE();
        D_00DB28DC = 1;
    }
}

/* @draft 0x006F8245 ff7 func_006F8245 */
void func_006F8245(void)
{
    D_00DBB770 = 0;
}
