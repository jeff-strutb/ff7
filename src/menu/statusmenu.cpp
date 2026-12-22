#include "game.h"

/* @draft 0x006F9920 ff7 func_006F9920 */
void func_006F9920(void)
{
    D_00DBBA70 = 0;
    D_00DBBA60 = D_00DB2870;
    if (D_00DB28F4 != 1) {
        D_00DBBA64 = (P_00DC5CF8 *)D_00912018;
        D_00DBBA68 = (s16 *)D_00912028;
        D_00DBBA6C = (P_00DBBA6C *)D_00912038;
    } else {
        D_00DBBA64 = (P_00DC5CF8 *)D_00912020;
        D_00DBBA68 = (s16 *)D_00912030;
        D_00DBBA6C = (P_00DBBA6C *)D_00912050;
    }
}

/* @draft 0x006F9980 ff7 func_006F9980 */
void func_006F9980(void)
{
    func_006BC462(103, 18, D_00DBBA60, 0x3dcccccd);
    func_006DCE1B(13, 9, D_00DBBA60, 0x3dcccccd);
}

/* @draft 0x006F99B4 ff7 func_006F99B4 */
void func_006F99B4(void)
{
    func_006BC888(52, 9, D_00DBBA60, 0x3dcccccd);
    func_006E308E(7, 5, D_00DBBA60, 0x3dcccccd);
}

/* @draft 0x006F99E8 ff7 func_006F99E8 */
void func_006F99E8(int arg0, int arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    S_006EBCC3_10 *local_4i;

    local_10d = 0;
    for (local_8f = local_10d; local_10d < 27; local_10d++) {
        if (local_10d == 19) {
            continue;
        }
        local_14i = local_10d;
        local_4i = func_004195AC(8, 11, 8);
        switch (arg2) {
        case 0:
            local_Cf = D_00DABA81[D_00DBBA60].f43 & 1 << local_14i;
            break;
        case 1:
            local_Cf = D_00DABA81[D_00DBBA60].f47 & 1 << local_14i;
        }
    }
}

/* @draft 0x006F9A8C ff7 func_006F9A8C */
void func_006F9A8C(int arg0, int arg1, int arg2)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_006EBCC3_10 *local_8g;
    int local_4i;

    local_4i = 0;
    local_18f = 0;
    local_14d = 0;
    for (local_Ch = local_14d; local_14d < 9; local_14d++) {
        local_1Ck = local_14d;
        local_8g = func_004195AC(8, 11, 8);
        switch (arg2) {
        case 0:
            local_10c = D_00DABA81[D_00DBBA60].f3B & 1 << local_1Ck;
            break;
        case 1:
            local_10c = D_00DABA81[D_00DBBA60].f3D & 1 << local_1Ck;
            break;
        case 2:
            local_10c = D_00DABA81[D_00DBBA60].f3F & 1 << local_1Ck;
            break;
        case 3:
            local_10c = D_00DABA81[D_00DBBA60].f41 & 1 << local_1Ck;
        }
        if (D_00DB28F4 != 1) {
            if (local_14d == 6) {
                local_18f = 0;
                arg1 += 30;
            }
            func_006EB80E(arg0 + local_14d * 23 + 177, arg1 + arg2 * 34, local_10c ? 7 : 0, local_8g[local_14d].f01 * 256 | local_8g[local_14d].f00, 0x3dcccccd);
        } else {
            if (local_14d == 6) {
                local_18f = 0;
                arg1 += 15;
            }
            func_006EB80E(arg0 + local_14d * 12 + 89, arg1 + arg2 * 17, local_10c ? 7 : 0, local_8g[local_14d].f01 * 256 | local_8g[local_14d].f00, 0x3dcccccd);
        }
    }
}

/* @draft 0x006F9C7D ff7 func_006F9C7D */
void func_006F9C7D(int arg0)
{
    int local_4i;

    local_4i = D_0090AFE8[D_00DB1818[D_00DBBA60]];
    if (D_00DB28F4 != 1) {
        func_006BFA66(D_00DB27F8);
        func_006F9980();
        switch (D_00DBBA70) {
        case 0:
            func_006FBBBB(297, 137);
            func_006FA7D2(283, 313);
            func_006FAEF4(60, 120);
            func_006FB6AC(arg0);
            break;
        case 1:
        case 2:
            func_006F9FB1(63, 154);
            func_006FB6AC(arg0);
        }
        func_006DDEE0(D_00DBBA64, 0.2f);
    } else {
        func_006BFEC7(D_00DB27F8);
        func_006F99B4();
        switch (D_00DBBA70) {
        case 0:
            func_006FBCF6(149, 69);
            func_006FAB66(142, 157);
            func_006FB2E2(30, 60);
            func_006FB93A(arg0);
            break;
        case 1:
        case 2:
            func_006FA3C7(32, 77);
            func_006FB93A(arg0);
        }
        func_006E3FDD(D_00DBBA64, 0.2f);
    }
    if (!func_006BF9C8()) {
        switch (D_00DBBA70) {
        case 0:
            if (func_0041AAE4(32)) {
                func_0073B9CA(1);
                D_00DBBA70 = 1;
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    func_006BF9D2(5, 0);
                    func_006BCCAE(0);
                }
            }
            break;
        case 1:
            if (func_0041AAE4(32)) {
                func_0073B9CA(1);
                D_00DBBA70 = 2;
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    func_006BF9D2(5, 0);
                    func_006BCCAE(0);
                }
            }
            break;
        case 2:
            if (func_0041AAE4(32)) {
                func_0073B9CA(1);
                D_00DBBA70 = 0;
            } else {
                if (func_0041AAE4(64)) {
                    func_0073B9CA(4);
                    func_006BF9D2(5, 0);
                    func_006BCCAE(0);
                }
            }
        }
        if (func_006EB5B1(4)) {
            func_0073B9CA(1);
            do {
                D_00DBBA60--;
                if (D_00DBBA60 < 0) {
                    D_00DBBA60 = 2;
                }
            } while (D_00DB1818[D_00DBBA60] == 255);
        } else {
            if (func_006EB5B1(8)) {
                func_0073B9CA(1);
                do {
                    D_00DBBA60++;
                    if (D_00DBBA60 > 2) {
                        D_00DBBA60 = 0;
                    }
                } while (D_00DB1818[D_00DBBA60] == 255);
            }
        }
    }
}

/* @draft 0x006F9FB1 ff7 func_006F9FB1 */
void func_006F9FB1(int arg0, int arg1)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    switch (D_00DBBA70) {
    case 1:
        func_006EBCC3(arg0 - 27, arg1 - 34, D_00911E80, 5, 0x3dcccccd);
        func_006EBCC3(arg0, arg1, D_00911E9E, 5, 0x3dcccccd);
        func_006EBCC3(arg0, arg1 + 73, D_00911EBC, 5, 0x3dcccccd);
        func_006EBCC3(arg0, arg1 + 146, D_00911ECB, 5, 0x3dcccccd);
        func_006EBCC3(arg0, arg1 + 219, D_00911EDA, 5, 0x3dcccccd);
        for (local_18f = 0; local_18f < 4; local_18f++) {
            local_4i = arg0 + 75;
            local_Ch = 0;
            for (local_8g = local_Ch; local_Ch < 9; local_Ch++) {
                local_1Ck = 1 << local_Ch;
                switch (local_18f) {
                case 0:
                    local_14d = D_00DABA81[D_00DBBA60].f3B & local_1Ck;
                    break;
                case 1:
                    local_14d = D_00DABA81[D_00DBBA60].f3D & local_1Ck;
                    break;
                case 2:
                    local_14d = D_00DABA81[D_00DBBA60].f3F & local_1Ck;
                    break;
                case 3:
                    local_14d = D_00DABA81[D_00DBBA60].f41 & local_1Ck;
                }
                local_10c = func_006EB662((char *)(local_Ch * 10 + (int)D_00911C00));
                if (local_10c + local_4i > 583) {
                    local_8g++;
                    local_4i = arg0 + 75;
                }
                func_006EBCC3(local_4i, arg1 + local_18f * 72 + local_8g * 30, (char *)(local_Ch * 10 + (int)D_00911C00), local_14d ? 7 : 0, 0x3dced917);
                local_10c = func_006EB662((char *)(local_Ch * 10 + (int)D_00911C00));
                local_4i = local_4i + local_10c + 17;
            }
        }
        break;
    case 2:
        arg0 -= 27;
        arg1 -= 4;
        func_006EBCC3(arg0 - 23, arg1 - 30, D_00911E8F, 5, 0x3dced917);
        func_006EBCC3(arg0 - 17, arg1, D_00911E9E, 5, 0x3dced917);
        func_006EBCC3(arg0 - 17, arg1 + 154, D_00911EAD, 5, 0x3dced917);
        for (local_18f = 0; local_18f < 2; local_18f++) {
            local_4i = arg0 + 58;
            local_Ch = 0;
            for (local_8g = local_Ch; local_Ch < 27; local_Ch++) {
                if (local_Ch == 19) {
                    continue;
                }
                local_1Ck = 1 << local_Ch;
                switch (local_18f) {
                case 0:
                    local_14d = D_00DABA81[D_00DBBA60].f43 & local_1Ck;
                    break;
                case 1:
                    local_14d = D_00DABA81[D_00DBBA60].f47 & local_1Ck;
                }
                local_10c = func_006EB662((char *)(local_Ch * 20 + (int)D_00911C60));
                if (local_10c + local_4i > 583) {
                    local_8g++;
                    local_4i = arg0 + 58;
                }
                func_006EBCC3(local_4i, arg1 + local_18f * 154 + local_8g * 30, (char *)(local_Ch * 20 + (int)D_00911C60), local_14d ? 7 : 0, 0x3dcccccd);
                local_10c = func_006EB662((char *)(local_Ch * 20 + (int)D_00911C60));
                local_4i = local_4i + local_10c + 10;
            }
        }
    }
}

/* @draft 0x006FA3C7 ff7 func_006FA3C7 */
void func_006FA3C7(int arg0, int arg1)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    switch (D_00DBBA70) {
    case 1:
        func_006F0CEA(arg0 - 14, arg1 - 17, D_00911E80, 5, 0x3dcccccd);
        func_006F0CEA(arg0, arg1, D_00911E9E, 5, 0x3dcccccd);
        func_006F0CEA(arg0, arg1 + 37, D_00911EBC, 5, 0x3dcccccd);
        func_006F0CEA(arg0, arg1 + 74, D_00911ECB, 5, 0x3dcccccd);
        func_006F0CEA(arg0, arg1 + 111, D_00911EDA, 5, 0x3dcccccd);
        for (local_18f = 0; local_18f < 4; local_18f++) {
            local_4i = arg0 + 38;
            local_Ch = 0;
            for (local_8g = local_Ch; local_Ch < 9; local_Ch++) {
                local_1Ck = 1 << local_Ch;
                switch (local_18f) {
                case 0:
                    local_14d = D_00DABA81[D_00DBBA60].f3B & local_1Ck;
                    break;
                case 1:
                    local_14d = D_00DABA81[D_00DBBA60].f3D & local_1Ck;
                    break;
                case 2:
                    local_14d = D_00DABA81[D_00DBBA60].f3F & local_1Ck;
                    break;
                case 3:
                    local_14d = D_00DABA81[D_00DBBA60].f41 & local_1Ck;
                }
                local_10c = func_006F0718((char *)(local_Ch * 10 + (int)D_00911C00));
                if (local_10c + local_4i > 292) {
                    local_8g++;
                    local_4i = arg0 + 38;
                }
                func_006F0CEA(local_4i, arg1 + local_18f * 36 + local_8g * 15, (char *)(local_Ch * 10 + (int)D_00911C00), local_14d ? 7 : 0, 0x3dced917);
                local_10c = func_006F0718((char *)(local_Ch * 10 + (int)D_00911C00));
                local_4i = local_4i + local_10c + 9;
            }
        }
        break;
    case 2:
        arg0 -= 14;
        arg1 -= 2;
        func_006F0CEA(arg0 - 12, arg1 - 15, D_00911E8F, 5, 0x3dced917);
        func_006F0CEA(arg0 - 9, arg1, D_00911E9E, 5, 0x3dced917);
        func_006F0CEA(arg0 - 9, arg1 + 77, D_00911EAD, 5, 0x3dced917);
        for (local_18f = 0; local_18f < 2; local_18f++) {
            local_4i = arg0 + 29;
            local_Ch = 0;
            for (local_8g = local_Ch; local_Ch < 27; local_Ch++) {
                if (local_Ch == 19) {
                    continue;
                }
                local_1Ck = 1 << local_Ch;
                switch (local_18f) {
                case 0:
                    local_14d = D_00DABA81[D_00DBBA60].f43 & local_1Ck;
                    break;
                case 1:
                    local_14d = D_00DABA81[D_00DBBA60].f47 & local_1Ck;
                }
                local_10c = func_006F0718((char *)(local_Ch * 20 + (int)D_00911C60));
                if (local_10c + local_4i > 292) {
                    local_8g++;
                    local_4i = arg0 + 29;
                }
                func_006F0CEA(local_4i, arg1 + local_18f * 77 + local_8g * 15, (char *)(local_Ch * 20 + (int)D_00911C60), local_14d ? 7 : 0, 0x3dcccccd);
                local_10c = func_006F0718((char *)(local_Ch * 20 + (int)D_00911C60));
                local_4i = local_4i + local_10c + 5;
            }
        }
    }
}

/* @draft 0x006FA7D2 ff7 func_006FA7D2 */
void func_006FA7D2(int arg0, int arg1)
{
    int local_8a;
    S_006FA7D2_m4 *local_4i;

    local_8a = D_0090AFE8[D_00DB1818[D_00DBBA60]];
    local_4i = (S_006FA7D2_m4 *)&D_00DB1374[0].f00;
    func_006EBCC3(arg0 + 93, arg1, (char *)func_006BCCDB(local_4i[local_8a].f1C + 128), 7, 0x3dcccccd);
    func_006EBCC3(arg0 + 93, arg1 + 64, (char *)func_006BCCDB(local_4i[local_8a].f1D + 256), 7, 0x3dcccccd);
    if (local_4i[local_8a].f1E != 255) {
        func_006EBCC3(arg0 + 93, arg1 + 128, (char *)func_006BCCDB(local_4i[local_8a].f1E + 288), 7, 0x3dcccccd);
    }
    func_006EBCC3(arg0 + 26, arg1, D_00911FD9, 5, 0x3dcccccd);
    func_006EBCC3(arg0 + 26, arg1 + 64, D_00911FE8, 5, 0x3dcccccd);
    func_006EBCC3(arg0 + 26, arg1 + 128, D_00911FF7, 5, 0x3dcccccd);
    func_006FA9BB(arg0 + 77, arg1 + 32, (u8 *)(local_4i[local_8a].f1C * 44 + (int)&D_00DAFD18[0].f1C), (int *)((int)local_4i + local_8a * 132 + 64));
    func_006FA9BB(arg0 + 77, arg1 + 96, (u8 *)(local_4i[local_8a].f1D * 36 + (int)&D_00DAE2CA[0].f07), (int *)((int)local_4i + local_8a * 132 + 96));
}

/* @draft 0x006FA9BB ff7 func_006FA9BB */
void func_006FA9BB(int arg0, int arg1, u8 *arg2, int *arg3)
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

/* @draft 0x006FAB66 ff7 func_006FAB66 */
void func_006FAB66(int arg0, int arg1)
{
    int local_8a;
    S_006FAB66_m4 *local_4i;

    local_8a = D_0090AFE8[D_00DB1818[D_00DBBA60]];
    local_4i = (S_006FAB66_m4 *)&D_00DB1374[0].f00;
    func_006F0CEA(arg0 + 47, arg1, (char *)func_006BCCDB(local_4i[local_8a].f1C + 128), 7, 0x3dcccccd);
    func_006F0CEA(arg0 + 47, arg1 + 32, (char *)func_006BCCDB(local_4i[local_8a].f1D + 256), 7, 0x3dcccccd);
    if (local_4i[local_8a].f1E != 255) {
        func_006F0CEA(arg0 + 47, arg1 + 64, (char *)func_006BCCDB(local_4i[local_8a].f1E + 288), 7, 0x3dcccccd);
    }
    func_006F0CEA(arg0 + 13, arg1, D_00911FD9, 5, 0x3dcccccd);
    func_006F0CEA(arg0 + 13, arg1 + 32, D_00911FE8, 5, 0x3dcccccd);
    func_006F0CEA(arg0 + 13, arg1 + 64, D_00911FF7, 5, 0x3dcccccd);
    func_006FAD49(arg0 + 39, arg1 + 16, (u8 *)(local_4i[local_8a].f1C * 44 + (int)&D_00DAFD18[0].f1C), (int *)((int)local_4i + local_8a * 132 + 64));
    func_006FAD49(arg0 + 39, arg1 + 48, (u8 *)(local_4i[local_8a].f1D * 36 + (int)&D_00DAE2CA[0].f07), (int *)((int)local_4i + local_8a * 132 + 96));
}

/* @draft 0x006FAD49 ff7 func_006FAD49 */
void func_006FAD49(int arg0, int arg1, u8 *arg2, int *arg3)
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
    local_8e[0] = 114;
    local_8e[1] = 12;
    func_006F1C5F((S_006F1C5F_8 *)(int)local_Cd, 0.101f);
}

/* @draft 0x006FAEF4 ff7 func_006FAEF4 */
void func_006FAEF4(int arg0, int arg1)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_24k = D_00DB1818[D_00DBBA60];
    for (local_14b = 0; local_14b < 6; local_14b++) {
        func_006EBCC3(arg0, arg1 + local_14b * 24, (char *)((local_14b + 10) * 15 + (int)D_00911E80), 5, 0x3dcccccd);
    }
    func_006EF8F4(arg0 + 141, arg1, D_00DABA81[D_00DBBA60].f01, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 24, D_00DABA81[D_00DBBA60].f05, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 48, D_00DABA81[D_00DBBA60].f02, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 72, D_00DABA81[D_00DBBA60].f03, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 96, D_00DABA81[D_00DBBA60].f04, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 120, D_00DABA81[D_00DBBA60].f06, 3, 7, 0x3dcccccd);
    arg1 += 176;
    for (local_14b = 0; local_14b < 7; local_14b++) {
        func_006EBCC3(arg0, arg1 + local_14b * 24, (char *)((local_14b + 16) * 15 + (int)D_00911E80), 5, 0x3dcccccd);
    }
    local_10 = D_00DABA81[D_00DBBA60].f07;
    local_4i = D_00DAFD18[D_00DB1374[D_0090AFE8[local_24k]].f1C].f08;
    local_8h = D_00DABA81[D_00DBBA60].f09;
    local_Ci = D_00DABA81[D_00DBBA60].f05 / 4 + D_00DAE2CA[D_00DB1374[D_0090AFE8[local_24k]].f1D].f02;
    local_20i = D_00DABA81[D_00DBBA60].f0B;
    local_18e = D_00DABA81[D_00DBBA60].f0D;
    local_1Cj = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_24k]].f1D].f03;
    func_006EF8F4(arg0 + 141, arg1, local_10, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 24, local_4i, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 48, local_8h, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 72, local_Ci, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 96, local_20i, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 120, local_18e, 3, 7, 0x3dcccccd);
    func_006EF8F4(arg0 + 141, arg1 + 144, local_1Cj, 3, 7, 0x3dcccccd);
}

/* @draft 0x006FB2E2 ff7 func_006FB2E2 */
void func_006FB2E2(int arg0, int arg1)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_24k = D_00DB1818[D_00DBBA60];
    for (local_14b = 0; local_14b < 6; local_14b++) {
        func_006F0CEA(arg0, arg1 + local_14b * 12, (char *)((local_14b + 10) * 15 + (int)D_00911E80), 5, 0x3dcccccd);
    }
    func_006F3116(arg0 + 71, arg1, D_00DABA81[D_00DBBA60].f01, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 12, D_00DABA81[D_00DBBA60].f05, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 24, D_00DABA81[D_00DBBA60].f02, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 36, D_00DABA81[D_00DBBA60].f03, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 48, D_00DABA81[D_00DBBA60].f04, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 60, D_00DABA81[D_00DBBA60].f06, 3, 7, 0x3dcccccd);
    arg1 += 88;
    for (local_14b = 0; local_14b < 7; local_14b++) {
        func_006F0CEA(arg0, arg1 + local_14b * 12, (char *)((local_14b + 16) * 15 + (int)D_00911E80), 5, 0x3dcccccd);
    }
    local_10 = D_00DABA81[D_00DBBA60].f07;
    local_4i = D_00DAFD18[D_00DB1374[D_0090AFE8[local_24k]].f1C].f08;
    local_8h = D_00DABA81[D_00DBBA60].f09;
    local_Ci = D_00DABA81[D_00DBBA60].f05 / 4 + D_00DAE2CA[D_00DB1374[D_0090AFE8[local_24k]].f1D].f02;
    local_20i = D_00DABA81[D_00DBBA60].f0B;
    local_18e = D_00DABA81[D_00DBBA60].f0D;
    local_1Cj = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_24k]].f1D].f03;
    func_006F3116(arg0 + 71, arg1, local_10, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 12, local_4i, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 24, local_8h, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 36, local_Ci, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 48, local_20i, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 60, local_18e, 3, 7, 0x3dcccccd);
    func_006F3116(arg0 + 71, arg1 + 72, local_1Cj, 3, 7, 0x3dcccccd);
}

/* @draft 0x006FB6AC ff7 func_006FB6AC */
void func_006FB6AC(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = D_0090AFE8[D_00DB1818[D_00DBBA60]];
    local_4i = local_Cb;
    if (D_00DB1374[local_4i].f0F == 255) {
        local_8 = D_0090C1C8[arg0 >> 1 & 7];
    } else if (D_00DB1374[local_4i].f1F & 0x10) {
        local_8 = D_0090C1C8[0];
    } else if (D_00DB1374[local_4i].f1F & 0x20) {
        local_8 = D_0090C1D0;
    } else {
        local_8 = -0x7f7fdfb0;
    }
    func_006ED506(407, 90, D_00DB1374[local_4i].f0F * 116 / 256, 12, local_8, 0x3dcccccd);
    func_006EDDBB(403, 90, 136, 8, 64, 8, 7, 0, 0, 0x3dcd013b);
    func_006EBCC3(247, 13, (char *)func_004195AC(8, 9, 8), 7, 0x3dcccccd);
    func_006ED506(329, 42, D_00DB1374[local_Cb].f21 * 2, 12, -0x7f7fdfe0, 0x3dcccccd);
    func_006EDDBB(328, 42, 136, 8, 64, 8, 7, 0, 0, 0x3dcd013b);
    func_006EDDBB(458, 18, 248, 8, 8, 8, 7, 0, 0, 0x3dcccccd);
    func_006EDDBB(522, 68, 248, 8, 8, 8, 7, 0, 0, 0x3dcccccd);
    func_006EF8F4(337, 16, D_00DB1374[local_Cb].f3C, 10, 7, 0x3dcccccd);
    func_006EF8F4(400, 66, D_00DB1374[local_Cb].f80, 10, 7, 0x3dcccccd);
    func_006EBCC3(247, 62, (char *)func_004195AC(8, 44, 8), 7, 0x3dcccccd);
    func_006EBCC3(249, 90, ",IMIT", 7, 0x3dcccccd);
    func_006EF8F4(func_006EB662(",IMIT") + 249, 94, D_00DB1374[local_Cb].f0E, 1, 7, 0x3dcccccd);
}

/* @draft 0x006FB93A ff7 func_006FB93A */
void func_006FB93A(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = D_0090AFE8[D_00DB1818[D_00DBBA60]];
    local_4i = local_Cb;
    if (D_00DB1374[local_4i].f0F == 255) {
        local_8 = D_0090C1C8[arg0 >> 1 & 7];
    } else if (D_00DB1374[local_4i].f1F & 0x10) {
        local_8 = D_0090C1C8[0];
    } else if (D_00DB1374[local_4i].f1F & 0x20) {
        local_8 = D_0090C1D0;
    } else {
        local_8 = -0x7f7fdfb0;
    }
    func_006F261D(204, 45, D_00DB1374[local_4i].f0F * 58 / 256, 6, local_8, 0x3dcccccd);
    func_006F2F00(202, 45, 136, 8, 64, 8, 7, 0, 0, 0x3dcd013b);
    func_006F0CEA(124, 7, (char *)func_004195AC(8, 9, 8), 7, 0x3dcccccd);
    func_006F261D(164, 21, D_00DB1374[local_Cb].f21, 6, -0x7f7fdfe0, 0x3dcccccd);
    func_006F2F00(164, 21, 136, 8, 64, 8, 7, 0, 0, 0x3dcd013b);
    func_006F2F00(229, 9, 248, 8, 8, 8, 7, 0, 0, 0x3dcccccd);
    func_006F2F00(261, 34, 248, 8, 8, 8, 7, 0, 0, 0x3dcccccd);
    func_006F3116(169, 8, D_00DB1374[local_Cb].f3C, 10, 7, 0x3dcccccd);
    func_006F3116(200, 33, D_00DB1374[local_Cb].f80, 10, 7, 0x3dcccccd);
    func_006F0CEA(124, 31, (char *)func_004195AC(8, 44, 8), 7, 0x3dcccccd);
    func_006F0CEA(125, 45, ",IMIT", 7, 0x3dcccccd);
    func_006F3116(func_006F0718(",IMIT") + 125, 47, D_00DB1374[local_Cb].f0E, 1, 7, 0x3dcccccd);
}

/* @draft 0x006FBBBB ff7 func_006FBBBB */
void func_006FBBBB(int arg0, int arg1)
{
    int local_1Ck;
    int local_18g;
    int local_14e;
    int local_10;
    int local_Cj[2];
    S_006FBBBB_m4 *local_4i;

    local_4i = (S_006FBBBB_m4 *)(D_00DBBA60 * 0x440 + (int)D_00DABA80);
    local_1Ck = local_4i->f21;
    for (local_10 = 0; local_10 < local_1Ck; local_10++) {
        for (local_14e = 0; local_14e < 4; local_14e++) {
            if (*(u8 *)((char *)local_4i + (local_14e + local_10 * 4) * 6 + 76) != 255) {
                local_18g = local_1Ck > 1 && local_10 > 0 ? 8 : 0;
                func_006EBCC3(arg0 + (local_18g + local_10 * 73) + 10, arg1 + local_14e * 26 + 11, (char *)func_004195AC(5, *(u8 *)((char *)local_4i + (local_14e + local_10 * 4) * 6 + 76), 8), 7, 0x3dcccccd);
            }
        }
    }
    func_006DDD61((S_006DDD61_8 *)(int)local_Cj, arg0, arg1, D_00DBBA68[local_1Ck - 1], D_00DBBA6C->f06);
    func_006DDEE0((P_00DC5CF8 *)(int)local_Cj, 0.1f);
}

/* @draft 0x006FBCF6 ff7 func_006FBCF6 */
void func_006FBCF6(int arg0, int arg1)
{
    int local_1Ck;
    int local_18g;
    int local_14e;
    int local_10;
    int local_Cj[2];
    S_006FBCF6_m4 *local_4i;

    local_4i = (S_006FBCF6_m4 *)(D_00DBBA60 * 0x440 + (int)D_00DABA80);
    local_1Ck = local_4i->f21;
    for (local_10 = 0; local_10 < local_1Ck; local_10++) {
        for (local_14e = 0; local_14e < 4; local_14e++) {
            if (*(u8 *)((char *)local_4i + (local_14e + local_10 * 4) * 6 + 76) != 255) {
                local_18g = local_1Ck > 1 && local_10 > 0 ? 8 : 0;
                func_006F0CEA(arg0 + (local_18g + local_10 * 37) + 5, arg1 + local_14e * 13 + 6, (char *)func_004195AC(5, *(u8 *)((char *)local_4i + (local_14e + local_10 * 4) * 6 + 76), 8), 7, 0x3dcccccd);
            }
        }
    }
    func_006DDD61((S_006DDD61_8 *)(int)local_Cj, arg0, arg1, D_00DBBA68[local_1Ck - 1], D_00DBBA6C->f06);
    func_006E3FDD((P_00DC5CF8 *)(int)local_Cj, 0.1f);
}

/* @draft 0x006FBE31 ff7 func_006FBE31 */
void func_006FBE31(void)
{
}
