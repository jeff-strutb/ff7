#include "game.h"

/* @draft 0x006BAB30 ff7 func_006BAB30 */
int func_006BAB30(void)
{
    return D_00DB28F8;
}

/* @draft 0x006BAB3C ff7 func_006BAB3C */
void func_006BAB3C(char *arg0, int arg1)
{
    D_00DB28F8 = 1;
    D_0090C2E0 = arg1;
    if (func_00675C8B()->f48 < 30.0) {
        D_00DB28FC = 20;
    } else {
        D_00DB28FC = 40;
    }
    D_00DB27FC = (S_006EBCC3_10 *)arg0;
    D_00DB2904 = 1;
}

/* @draft 0x006BAB8B ff7 func_006BAB8B */
void func_006BAB8B(int arg0, int arg1, int arg2)
{
    D_00DB2900 = arg0;
    if (arg0) {
        D_0090C2E4 = arg1;
        D_0090C2E8 = arg2;
    } else {
        D_00DB28F8 = 0;
    }
}

/* @draft 0x006BABBD ff7 func_006BABBD */
void func_006BABBD(void)
{
    int local_1Ck;
    int local_18g;
    int local_14e;
    int local_10;
    int local_Cj;
    int local_8i[2];

    if (!D_00DB28F8) {
    } else {
        local_10 = func_006EB662((char *)D_00DB27FC);
        switch (D_00DB28F8) {
        case 1:
            local_Cj = local_10 / 3 * D_00DB2904;
            local_14e = D_00DB2904 * 17;
            if (!D_00DB2900) {
                local_18g = 300;
                local_1Ck = 229;
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g - local_Cj / 2, local_1Ck - local_14e / 2, local_Cj, local_14e);
            } else {
                local_18g = D_0090C2E4;
                local_1Ck = D_0090C2E8;
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g + (local_10 + 27) / 2 - local_Cj / 2, local_1Ck + 26 - local_14e / 2, local_Cj, local_14e);
            }
            D_00DB2904++;
            if (D_00DB2904 == 3) {
                D_00DB2904 = 2;
                D_00DB28F8 = 2;
            }
            break;
        case 2:
            if (!D_00DB2900) {
                local_18g = 300;
                local_1Ck = 229;
                func_006EBCC3(local_18g - local_10 / 2, local_1Ck - 14, (char *)D_00DB27FC, D_0090C2E0, 0);
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g - local_10 / 2 - 13, local_1Ck - 27, local_10 + 27, 51);
            } else {
                local_18g = D_0090C2E4;
                local_1Ck = D_0090C2E8;
                func_006EBCC3(local_18g + 13, local_1Ck + 13, (char *)D_00DB27FC, D_0090C2E0, 0);
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g, local_1Ck, local_10 + 27, 51);
            }
            if (D_00DB28FC) {
                D_00DB28FC--;
            }
            if (D_00DB28FC < 20 && 1) {
                if (!D_00DB2900 && !D_00DB28FC) {
                    D_00DB28F8 = 3;
                } else {
                    if (func_0070E3E6()) {
                        D_00DB28F8 = 3;
                    }
                }
            }
            break;
        case 3:
            local_Cj = local_10 / 3 * D_00DB2904;
            local_14e = D_00DB2904 * 17;
            if (!D_00DB2900) {
                local_18g = 300;
                local_1Ck = 229;
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g - local_Cj / 2, local_1Ck - local_14e / 2, local_Cj, local_14e);
            } else {
                local_18g = D_0090C2E4;
                local_1Ck = D_0090C2E8;
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g + (local_10 + 27) / 2 - local_Cj / 2, local_1Ck + 26 - local_14e / 2, local_Cj, local_14e);
            }
            D_00DB2904--;
            if (!D_00DB2904) {
                D_00DB28F8 = 0;
            }
        }
        func_006DDDF3();
        func_006DDE5F((int *)D_0090C1F0);
        func_006E7BC0((S_006E7BC0_8 *)(int)local_8i, 0);
        func_006DDE29();
    }
}

/* @draft 0x006BAF2D ff7 func_006BAF2D */
void func_006BAF2D(void)
{
    int local_1Ck;
    int local_18g;
    int local_14e;
    int local_10;
    int local_Cj;
    int local_8i[2];

    if (!D_00DB28F8) {
    } else {
        local_10 = func_006F0718((char *)D_00DB27FC);
        switch (D_00DB28F8) {
        case 1:
            local_Cj = local_10 / 3 * D_00DB2904;
            local_14e = D_00DB2904 * 8;
            if (!D_00DB2900) {
                local_18g = 150;
                local_1Ck = 115;
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g - local_Cj / 2, local_1Ck - local_14e / 2, local_Cj, local_14e);
            } else {
                local_18g = D_0090C2E4;
                local_1Ck = D_0090C2E8;
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g + (local_10 + 14) / 2 - local_Cj / 2, local_1Ck + 13 - local_14e / 2, local_Cj, local_14e);
            }
            D_00DB2904++;
            if (D_00DB2904 == 3) {
                D_00DB2904 = 2;
                D_00DB28F8 = 2;
            }
            break;
        case 2:
            if (!D_00DB2900) {
                local_18g = 150;
                local_1Ck = 115;
                func_006F0CEA(local_18g - local_10 / 2, local_1Ck - 7, (char *)D_00DB27FC, D_0090C2E0, 0);
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g - local_10 / 2 - 7, local_1Ck - 14, local_10 + 14, 26);
            } else {
                local_18g = D_0090C2E4;
                local_1Ck = D_0090C2E8;
                func_006F0CEA(local_18g + 7, local_1Ck + 7, (char *)D_00DB27FC, D_0090C2E0, 0);
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g, local_1Ck, local_10 + 14, 26);
            }
            if (D_00DB28FC) {
                D_00DB28FC--;
            }
            if (D_00DB28FC < 20 && 1) {
                if (!D_00DB2900 && !D_00DB28FC) {
                    D_00DB28F8 = 3;
                } else {
                    if (func_0070E3E6()) {
                        D_00DB28F8 = 3;
                    }
                }
            }
            break;
        case 3:
            local_Cj = local_10 / 3 * D_00DB2904;
            local_14e = D_00DB2904 * 8;
            if (!D_00DB2900) {
                local_18g = 150;
                local_1Ck = 115;
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g - local_Cj / 2, local_1Ck - local_14e / 2, local_Cj, local_14e);
            } else {
                local_18g = D_0090C2E4;
                local_1Ck = D_0090C2E8;
                func_006DDD61((S_006DDD61_8 *)(int)local_8i, local_18g + (local_10 + 14) / 2 - local_Cj / 2, local_1Ck + 13 - local_14e / 2, local_Cj, local_14e);
            }
            D_00DB2904--;
            if (!D_00DB2904) {
                D_00DB28F8 = 0;
            }
        }
        func_006DDDF3();
        func_006DDE5F((int *)D_0090C1F0);
        func_006E9652((S_006E9652_8 *)(int)local_8i, 0);
        func_006DDE29();
    }
}

/* @draft 0x006BB29D ff7 func_006BB29D */
int func_006BB29D(int arg0)
{
    if (arg0 < 128) {
        return D_00DAE752[arg0].f00;
    }
    if (arg0 < 256) {
        return D_00DAFD18[arg0 - 128].f2A;
    }
    if (arg0 < 288) {
        return D_00DAE2CA[arg0 - 256].f1E;
    }
    return D_00DAE0D4[arg0 - 288].f02;
}

/* @draft 0x006BB314 ff7 func_006BB314 */
int func_006BB314(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_8a = D_0090AFE8[D_00DB1818[arg0]];
    switch (arg1) {
    case 0:
        local_4i = D_00DAFD18[D_00DB1374[D_0090AFE8[local_8a]].f1C].f04;
        break;
    case 1:
        local_4i = D_00DAE2CA[D_00DB1374[D_0090AFE8[local_8a]].f1D].f00;
        break;
    case 2:
        local_4i = 0;
        break;
    case 3:
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x006BB3BC ff7 func_006BB3BC */
void func_006BB3BC(int arg0, int arg1, int arg2)
{
    switch (arg1) {
    case 0:
        D_00DABA81[arg0].f01 += arg2;
        break;
    case 1:
        D_00DABA81[arg0].f02 += arg2;
        break;
    case 2:
        D_00DABA81[arg0].f03 += arg2;
        break;
    case 3:
        D_00DABA81[arg0].f04 += arg2;
        break;
    case 4:
        D_00DABA81[arg0].f05 += arg2;
        break;
    case 5:
        D_00DABA81[arg0].f06 += arg2;
    }
}

/* @draft 0x006BB4CC ff7 func_006BB4CC */
void func_006BB4CC(int arg0, int arg1, int arg2)
{
    switch (arg1) {
    case 0:
        D_00DABA81[arg0].f41 |= arg2;
        break;
    case 1:
        D_00DABA81[arg0].f3F |= arg2;
        break;
    case 2:
        D_00DABA81[arg0].f3D |= arg2;
    }
}

/* @draft 0x006BB55E ff7 func_006BB55E */
void func_006BB55E(int arg0, int arg1)
{
    D_00DABA81[arg0].f3B |= arg1;
}

/* @draft 0x006BB587 ff7 func_006BB587 */
void func_006BB587(int arg0, int arg1)
{
    if (arg1 > 64) {
    } else {
        D_00DABA81[arg0].f43 |= 1 << arg1;
    }
}

/* @draft 0x006BB5BE ff7 func_006BB5BE */
void func_006BB5BE(int arg0, int arg1)
{
    if (arg1 > 64) {
    } else {
        D_00DABA81[arg0].f47 |= 1 << arg1;
    }
}

/* @draft 0x006BB5F5 ff7 func_006BB5F5 */
void func_006BB5F5(int arg0, int arg1)
{
    D_00DABA81[arg0].f47 |= arg1;
}

/* @draft 0x006BB61B ff7 func_006BB61B */
void func_006BB61B(int arg0)
{
    int local_28k;
    S_006BB61B_m24 *local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    S_006BB61B_mC *local_Ci;
    int local_8h;
    int local_4i;

    if (D_00DB1818[arg0] == 255) {
    } else {
        local_28k = D_0090AFE8[D_00DB1818[arg0]];
        D_00DABA81[arg0].f3B = 0;
        D_00DABA81[arg0].f3D = 0;
        D_00DABA81[arg0].f3F = 0;
        D_00DABA81[arg0].f41 = 0;
        D_00DABA81[arg0].f43 = 0;
        D_00DABA81[arg0].f47 = 0;
        *(Block44 *)((char *)D_00DABE88 + arg0 * 1088) = *(Block44 *)((char *)D_00DAFD18 + D_00DB1374[local_28k].f1C * 44);
        D_00DABA81[arg0].f0F = D_00DB1374[local_28k].f2C;
        D_00DABA81[arg0].f13 = D_00DB1374[local_28k].f30;
        D_00DABA81[arg0].f11 = D_00DB1374[local_28k].f2E;
        D_00DABA81[arg0].f15 = D_00DB1374[local_28k].f32;
        D_00DABA81[arg0].f01 = 0;
        D_00DABA81[arg0].f05 = 0;
        D_00DABA81[arg0].f02 = 0;
        D_00DABA81[arg0].f04 = 0;
        D_00DABA81[arg0].f03 = 0;
        D_00DABA81[arg0].f06 = 0;
        for (local_20f = 0; local_20f < 4; local_20f++) {
            func_006BB3BC(arg0, *(u8 *)((char *)D_00DABA81 + arg0 * 1088 + local_20f + 0x41b), *(u8 *)((char *)D_00DABA81 + arg0 * 1088 + local_20f + 0x41f));
        }
        func_006BB55E(arg0, D_00DABA81[arg0].f417);
        func_006BB587(arg0, D_00DABA81[arg0].f40C);
        local_Ci = func_006C1B2E(D_00DB1374[local_28k].f1D);
        for (local_20f = 0; local_20f < 4; local_20f++) {
            func_006BB3BC(arg0, *(u8 *)((char *)local_Ci + local_20f + 24), *(u8 *)((char *)local_Ci + local_20f + 28));
        }
        func_006BB4CC(arg0, local_Ci->f01, local_Ci->f14);
        func_006BB5BE(arg0, local_Ci->f06);
        if (D_00DB1374[local_28k].f1E != 255) {
            local_24i = func_006C1B3E(D_00DB1374[local_28k].f1E);
            for (local_20f = 0; local_20f < 2; local_20f++) {
                func_006BB3BC(arg0, *(u8 *)((char *)local_24i + local_20f), *(u8 *)((char *)local_24i + local_20f + 2));
            }
            func_006BB4CC(arg0, local_24i->f04, local_24i->f06);
            func_006BB5F5(arg0, local_24i->f08);
        }
        local_10a = D_00DB1374[local_28k].f02 + D_00DB1374[local_28k].f08 + D_00DABA81[arg0].f01;
        local_14c = D_00DB1374[local_28k].f06 + D_00DB1374[local_28k].f0C + D_00DABA81[arg0].f05;
        local_8h = D_00DB1374[local_28k].f03 + D_00DB1374[local_28k].f09 + D_00DABA81[arg0].f02;
        local_1Cg = D_00DB1374[local_28k].f05 + D_00DB1374[local_28k].f0B + D_00DABA81[arg0].f04;
        local_18e = D_00DB1374[local_28k].f04 + D_00DB1374[local_28k].f0A + D_00DABA81[arg0].f03;
        local_4i = D_00DB1374[local_28k].f07 + D_00DB1374[local_28k].f0D + D_00DABA81[arg0].f06;
        if (D_00DB1374[local_28k].f1E + 288 == 313) {
            local_10a += 15;
            local_14c += 15;
            local_8h += 15;
            local_1Cg += 15;
            local_18e += 15;
            local_4i += 10;
        }
        if (local_10a > 255) {
            local_10a = 255;
        }
        if (local_14c > 255) {
            local_14c = 255;
        }
        if (local_8h > 255) {
            local_8h = 255;
        }
        if (local_1Cg > 255) {
            local_1Cg = 255;
        }
        if (local_18e > 255) {
            local_18e = 255;
        }
        if (local_4i > 255) {
            local_4i = 255;
        }
        D_00DABA81[arg0].f01 = local_10a;
        D_00DABA81[arg0].f05 = local_14c;
        D_00DABA81[arg0].f02 = local_8h;
        D_00DABA81[arg0].f04 = local_1Cg;
        D_00DABA81[arg0].f03 = local_18e;
        D_00DABA81[arg0].f06 = local_4i;
    }
}

/* @draft 0x006BBC1A ff7 func_006BBC1A */
void func_006BBC1A(int arg0, int arg1, int arg2, int arg3)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    s16 local_14e[2];
    s16 local_10c[2];
    s16 local_Ch[2];
    s16 local_8g[2];
    int local_4i;

    local_14e[0] = arg0 + 30;
    local_14e[1] = arg1 + 66;
    local_10c[0] = 105;
    local_10c[1] = 2;
    local_Ch[0] = D_00DB1374[arg2].f2C;
    local_8g[1] = D_00DB1374[arg2].f2C;
    local_Ch[1] = D_00DB1374[arg2].f38;
    local_8g[0] = 0;
    local_4i = -0x7fff7f01;
    func_006EC54C((S_006EC54C_8 *)(int)local_14e, arg3);
    local_14e[0] = arg0 + 30;
    local_14e[1] = arg1 + 88;
    local_10c[0] = 105;
    local_10c[1] = 2;
    local_Ch[0] = D_00DB1374[arg2].f30;
    local_8g[1] = D_00DB1374[arg2].f30;
    local_Ch[1] = D_00DB1374[arg2].f3A;
    local_8g[0] = 0;
    local_4i = -0x7fff0080;
    func_006EC54C((S_006EC54C_8 *)(int)local_14e, arg3);
    local_1Cl = !D_00DB1374[arg2].f2C;
    local_18g = (D_00DB1374[arg2].f2C > D_00DB1374[arg2].f38 / 4) + 6;
    local_20k = (D_00DB1374[arg2].f30 > D_00DB1374[arg2].f3A / 4) + 6;
    if (D_00DB1374[arg2].f1F & 0x10) {
        func_006EBCC3(arg0 + 60, arg1 + 24, D_0090C138, 3, arg3);
    }
    if (D_00DB1374[arg2].f1F & 0x20) {
        func_006EBCC3(arg0 + 60, arg1 + 24, D_0090C124, 3, arg3);
    }
    func_006EBCC3(arg0, arg1, (char *)(arg2 * 132 + (int)&D_00DB1374[0].f10), local_1Cl ? 2 : 7, arg3);
    func_006EC4B7(arg0, arg1 + 28, (u8 *)D_0090C300, 5, arg3);
    func_006EF8F4(arg0 + 30, arg1 + 28, D_00DB1374[arg2].f01, 2, local_1Cl ? 2 : 7, arg3);
    func_006EC4B7(arg0, arg1 + 51, (u8 *)D_0090C2F0, 5, arg3);
    func_006EF8F4(arg0 + 30, arg1 + 49, D_00DB1374[arg2].f2C, 4, local_1Cl ? 2 : local_18g, arg3);
    func_006EF8F4(arg0 + 87, arg1 + 49, D_00DB1374[arg2].f38, 4, local_1Cl ? 2 : 7, arg3);
    func_006EC4B7(arg0, arg1 + 73, (u8 *)D_0090C2F8, 5, arg3);
    func_006EF8F4(arg0 + 30, arg1 + 71, D_00DB1374[arg2].f30, 4, local_1Cl ? 2 : local_20k, arg3);
    func_006EF8F4(arg0 + 87, arg1 + 71, D_00DB1374[arg2].f3A, 4, local_1Cl ? 2 : 7, arg3);
    func_006EDDBB(arg0 + 79, arg1 + 71, 216, 0, 4, 8, 1, 0, 0, arg3);
    func_006EDDBB(arg0 + 79, arg1 + 49, 216, 0, 4, 8, 1, 0, 0, arg3);
}

/* @draft 0x006BC03E ff7 func_006BC03E */
void func_006BC03E(int arg0, int arg1, int arg2, int arg3)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    s16 local_14e[2];
    s16 local_10c[2];
    s16 local_Ch[2];
    s16 local_8g[2];
    int local_4i;

    local_14e[0] = arg0 + 15;
    local_14e[1] = arg1 + 33;
    local_10c[0] = 53;
    local_10c[1] = 1;
    local_Ch[0] = D_00DB1374[arg2].f2C;
    local_8g[1] = D_00DB1374[arg2].f2C;
    local_Ch[1] = D_00DB1374[arg2].f38;
    local_8g[0] = 0;
    local_4i = -0x7fff7f01;
    func_006F15BA((S_006F15BA_8 *)(int)local_14e, arg3);
    local_14e[0] = arg0 + 15;
    local_14e[1] = arg1 + 44;
    local_10c[0] = 53;
    local_10c[1] = 1;
    local_Ch[0] = D_00DB1374[arg2].f30;
    local_8g[1] = D_00DB1374[arg2].f30;
    local_Ch[1] = D_00DB1374[arg2].f3A;
    local_8g[0] = 0;
    local_4i = -0x7fff0080;
    func_006F15BA((S_006F15BA_8 *)(int)local_14e, arg3);
    local_1Cl = !D_00DB1374[arg2].f2C;
    local_18g = (D_00DB1374[arg2].f2C > D_00DB1374[arg2].f38 / 4) + 6;
    local_20k = (D_00DB1374[arg2].f30 > D_00DB1374[arg2].f3A / 4) + 6;
    if (D_00DB1374[arg2].f1F & 0x10) {
        func_006F0CEA(arg0 + 30, arg1 + 12, D_0090C138, 3, arg3);
    }
    if (D_00DB1374[arg2].f1F & 0x20) {
        func_006F0CEA(arg0 + 30, arg1 + 12, D_0090C124, 3, arg3);
    }
    func_006F0CEA(arg0, arg1, (char *)(arg2 * 132 + (int)&D_00DB1374[0].f10), local_1Cl ? 2 : 7, arg3);
    func_006F1517(arg0, arg1 + 14, (u8 *)D_0090C300, 5, arg3);
    func_006F3116(arg0 + 15, arg1 + 14, D_00DB1374[arg2].f01, 2, local_1Cl ? 2 : 7, arg3);
    func_006F1517(arg0, arg1 + 26, (u8 *)D_0090C2F0, 5, arg3);
    func_006F3116(arg0 + 15, arg1 + 25, D_00DB1374[arg2].f2C, 4, local_1Cl ? 2 : local_18g, arg3);
    func_006F3116(arg0 + 44, arg1 + 25, D_00DB1374[arg2].f38, 4, local_1Cl ? 2 : 7, arg3);
    func_006F1517(arg0, arg1 + 37, (u8 *)D_0090C2F8, 5, arg3);
    func_006F3116(arg0 + 15, arg1 + 36, D_00DB1374[arg2].f30, 4, local_1Cl ? 2 : local_20k, arg3);
    func_006F3116(arg0 + 44, arg1 + 36, D_00DB1374[arg2].f3A, 4, local_1Cl ? 2 : 7, arg3);
    func_006F2F00(arg0 + 40, arg1 + 36, 216, 0, 4, 8, 1, 0, 0, arg3);
    func_006F2F00(arg0 + 40, arg1 + 25, 216, 0, 4, 8, 1, 0, 0, arg3);
}

/* @draft 0x006BC462 ff7 func_006BC462 */
void func_006BC462(int arg0, int arg1, int arg2, int arg3)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    s16 local_14b[2];
    s16 local_10[2];
    s16 local_Ci[2];
    s16 local_8h[2];
    int local_4i;

    local_24k = D_0090AFE8[D_00DB1818[arg2]];
    local_14b[0] = arg0 + 30;
    local_14b[1] = arg1 + 66;
    local_10[0] = 105;
    local_10[1] = 2;
    local_Ci[0] = D_00DABA81[arg2].f0F;
    local_8h[1] = D_00DABA81[arg2].f0F;
    local_Ci[1] = D_00DABA81[arg2].f11;
    local_8h[0] = 0;
    local_4i = -0x7fff7f01;
    func_006EC54C((S_006EC54C_8 *)(int)local_14b, arg3);
    local_14b[0] = arg0 + 30;
    local_14b[1] = arg1 + 88;
    local_10[0] = 105;
    local_10[1] = 2;
    local_Ci[0] = D_00DABA81[arg2].f13;
    local_8h[1] = D_00DABA81[arg2].f13;
    local_Ci[1] = D_00DABA81[arg2].f15;
    local_8h[0] = 0;
    local_4i = -0x7fff0080;
    func_006EC54C((S_006EC54C_8 *)(int)local_14b, arg3);
    local_1Cj = !D_00DABA81[arg2].f0F;
    local_18e = (D_00DABA81[arg2].f0F > D_00DABA81[arg2].f11 / 4) + 6;
    local_20i = (D_00DABA81[arg2].f13 > D_00DABA81[arg2].f15 / 4) + 6;
    func_006EBCC3(arg0, arg1, (char *)(local_24k * 132 + (int)&D_00DB1374[0].f10), local_1Cj ? 2 : 7, arg3);
    func_006EC4B7(arg0, arg1 + 29, (u8 *)D_0090C300, 5, arg3);
    func_006EF8F4(arg0 + 30, arg1 + 29, D_00DB1374[local_24k].f01, 2, local_1Cj ? 2 : 7, arg3);
    func_006EC4B7(arg0, arg1 + 51, (u8 *)D_0090C2F0, 5, arg3);
    func_006EF8F4(arg0 + 30, arg1 + 49, D_00DABA81[arg2].f0F, 4, local_1Cj ? 2 : local_18e, arg3);
    func_006EF8F4(arg0 + 87, arg1 + 49, D_00DABA81[arg2].f11, 4, local_1Cj ? 2 : 7, arg3);
    func_006EC4B7(arg0, arg1 + 73, (u8 *)D_0090C2F8, 5, arg3);
    func_006EF8F4(arg0 + 30, arg1 + 71, D_00DABA81[arg2].f13, 4, local_1Cj ? 2 : local_20i, arg3);
    func_006EF8F4(arg0 + 87, arg1 + 71, D_00DABA81[arg2].f15, 4, local_1Cj ? 2 : 7, arg3);
    func_006EDDBB(arg0 + 79, arg1 + 71, 216, 0, 4, 8, 1, 0, 0, arg3);
    func_006EDDBB(arg0 + 79, arg1 + 49, 216, 0, 4, 8, 1, 0, 0, arg3);
    if (D_00DB1374[local_24k].f1F & 0x10) {
        func_006EBCC3(arg0 + 60, arg1 + 25, D_0090C138, 3, arg3);
    }
    if (D_00DB1374[local_24k].f1F & 0x20) {
        func_006EBCC3(arg0 + 60, arg1 + 25, D_0090C124, 3, arg3);
    }
}

/* @draft 0x006BC888 ff7 func_006BC888 */
void func_006BC888(int arg0, int arg1, int arg2, int arg3)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    s16 local_14b[2];
    s16 local_10[2];
    s16 local_Ci[2];
    s16 local_8h[2];
    int local_4i;

    local_24k = D_0090AFE8[D_00DB1818[arg2]];
    local_14b[0] = arg0 + 15;
    local_14b[1] = arg1 + 33;
    local_10[0] = 53;
    local_10[1] = 1;
    local_Ci[0] = D_00DABA81[arg2].f0F;
    local_8h[1] = D_00DABA81[arg2].f0F;
    local_Ci[1] = D_00DABA81[arg2].f11;
    local_8h[0] = 0;
    local_4i = -0x7fff7f01;
    func_006F15BA((S_006F15BA_8 *)(int)local_14b, arg3);
    local_14b[0] = arg0 + 15;
    local_14b[1] = arg1 + 44;
    local_10[0] = 53;
    local_10[1] = 1;
    local_Ci[0] = D_00DABA81[arg2].f13;
    local_8h[1] = D_00DABA81[arg2].f13;
    local_Ci[1] = D_00DABA81[arg2].f15;
    local_8h[0] = 0;
    local_4i = -0x7fff0080;
    func_006F15BA((S_006F15BA_8 *)(int)local_14b, arg3);
    local_1Cj = !D_00DABA81[arg2].f0F;
    local_18e = (D_00DABA81[arg2].f0F > D_00DABA81[arg2].f11 / 4) + 6;
    local_20i = (D_00DABA81[arg2].f13 > D_00DABA81[arg2].f15 / 4) + 6;
    func_006F0CEA(arg0, arg1, (char *)(local_24k * 132 + (int)&D_00DB1374[0].f10), local_1Cj ? 2 : 7, arg3);
    func_006F1517(arg0, arg1 + 15, (u8 *)D_0090C300, 5, arg3);
    func_006F3116(arg0 + 15, arg1 + 15, D_00DB1374[local_24k].f01, 2, local_1Cj ? 2 : 7, arg3);
    func_006F1517(arg0, arg1 + 26, (u8 *)D_0090C2F0, 5, arg3);
    func_006F3116(arg0 + 15, arg1 + 25, D_00DABA81[arg2].f0F, 4, local_1Cj ? 2 : local_18e, arg3);
    func_006F3116(arg0 + 44, arg1 + 25, D_00DABA81[arg2].f11, 4, local_1Cj ? 2 : 7, arg3);
    func_006F1517(arg0, arg1 + 37, (u8 *)D_0090C2F8, 5, arg3);
    func_006F3116(arg0 + 15, arg1 + 36, D_00DABA81[arg2].f13, 4, local_1Cj ? 2 : local_20i, arg3);
    func_006F3116(arg0 + 44, arg1 + 36, D_00DABA81[arg2].f15, 4, local_1Cj ? 2 : 7, arg3);
    func_006F2F00(arg0 + 40, arg1 + 36, 216, 0, 4, 8, 1, 0, 0, arg3);
    func_006F2F00(arg0 + 40, arg1 + 25, 216, 0, 4, 8, 1, 0, 0, arg3);
    if (D_00DB1374[local_24k].f1F & 0x10) {
        func_006F0CEA(arg0 + 30, arg1 + 13, D_0090C138, 3, arg3);
    }
    if (D_00DB1374[local_24k].f1F & 0x20) {
        func_006F0CEA(arg0 + 30, arg1 + 13, D_0090C124, 3, arg3);
    }
}

/* @draft 0x006BCCAE ff7 func_006BCCAE */
void func_006BCCAE(int arg0)
{
    D_00DB28D0 = D_00DB28D4;
    D_00DB28D4 = arg0;
}

/* @draft 0x006BCCC6 ff7 func_006BCCC6 */
S_006EBCC3_10 *func_006BCCC6(int arg0)
{
    return func_004195AC(13, arg0, 8);
}

/* @draft 0x006BCCDB ff7 func_006BCCDB */
S_006EBCC3_10 *func_006BCCDB(int arg0)
{
    return func_004195AC(4, arg0, 8);
}

/* @draft 0x006BCCF0 ff7 func_006BCCF0 */
void func_006BCCF0(void)
{
    s16 local_30k;
    int local_2Cl;
    int unused_28p;
    s16 local_24e;
    s16 local_20b;
    s16 local_1Cc;
    s16 local_18n;
    int unused_14h[3];
    int local_8i[2];

    local_2Cl = (int)&D_0099DA04[0].f00;
    if (D_00DB28E8 == 2 && ((func_006EB5B1(0x800) || func_006EB5B1(32)) && (!D_00DB2864 && D_00DB27E8 == 5))) {
        func_0073B9CA(1);
        if (D_0098F978) {
            D_00DB1E9C += D_0098F978;
            D_0098F978 = 0;
        }
        D_00DB28E8 = 3;
        D_00DB2800 = 0 - D_00DB2800;
    }
    D_00DB2864 += D_00DB2800;
    if (D_00DB2864 <= 0 && D_00DB28E8 != 3) {
        D_00DB28E8 = 2;
        D_00DB2864 = 0;
        if (D_00DB28A4) {
            D_00DB28A4 = 0;
        }
        if (D_00DB2710) {
            local_30k = D_00DB27E8;
            if (func_006EB572(0x1000, 1)) {
                func_0073B9CA(1);
                D_00DB27E8--;
                if (D_00DB27E8 < 0) {
                    D_00DB27E8 = 5;
                }
            } else {
                if (func_006EB572(0x4000, 2)) {
                    func_0073B9CA(1);
                    D_00DB27E8++;
                    D_00DB27E8 %= 6;
                }
            }
            local_18n = D_00DB27E8 - local_30k;
            if (D_00DB27E8 && D_00DB27E8 != 5) {
                while (1) {
                    if (D_0098F9A0[D_00DB27E8 - 1].f00 != -1) {
                        break;
                    }
                    D_00DB27E8 += local_18n;
                    if (!D_00DB27E8 || D_00DB27E8 == 5) {
                        break;
                    }
                }
            }
            if (func_0041AAE4(0x800) || func_0041AAE4(32)) {
                if (!D_00DB27E8) {
                    func_0073B9CA(1);
                    for (local_20b = 0; local_20b < 4; local_20b++) {
                        D_0098F9A0[local_20b].f04 = 1;
                    }
                    D_00DB27E8 = 5;
                } else if (D_00DB27E8 && D_00DB27E8 != 5) {
                    func_0073B9CA(1);
                    D_0098F9A0[D_00DB27E8 - 1].f04 ^= 1;
                }
            }
        }
        if (D_0098F978) {
            D_0098F978--;
            D_00DB1E9C++;
            if (D_00DB2874 & 2) {
                func_0073B320(64, 44, 1);
            }
        }
    } else {
        if (D_00DB2864 > 255 && D_00DB28E8 == 3) {
            D_00DB2864 = 255;
            D_00DB28E8 = 4;
        }
        func_006C380E(D_00DB2864, 0x3e4ccccd);
    }
    func_006EDDBB(591, 86, 248, 16, 8, 8, 7, 0, 0, 0x3ecccccd);
    func_006EF8F4(470, 86, D_00DB1E9C, 10, 7, 0x3ecccccd);
    func_006EDDBB(281, 86, 248, 16, 8, 8, 7, 0, 0, 0x3e99999a);
    func_006EF8F4(196, 86, D_0098F978, 7, 7, 0x3e99999a);
    if (D_00DB2710) {
        if (!D_00DB27E8) {
            local_1Cc = 0;
            local_24e = D_0090C308;
        } else if (D_00DB27E8 == 5) {
            local_1Cc = 0;
            local_24e = D_0090C30C;
        } else {
            local_1Cc = 33;
            local_24e = D_0090C30A + (D_00DB27E8 - 1) * 67;
        }
        func_006E1578(local_1Cc, local_24e, 0x3e4dd2f2);
        for (local_20b = 0; local_20b < 4; local_20b++) {
            if (D_0098F9A0[local_20b].f00 != -1) {
                func_006EF8F4(305, local_20b * 67 + 178, D_0098F9A0[local_20b].f02, 2, D_0098F9A0[local_20b].f04 ? 0 : 7, 0x3e4ccccd);
                if (D_0098F9A0[local_20b].f04) {
                    func_006EF8F4(598, local_20b * 67 + 178, D_0098F9A0[local_20b].f02, 2, 7, 0x3e99999a);
                }
            }
        }
    }
    func_006EBCC3(53, 81, (char *)func_004195AC(8, 24, 8), 7, 0x3e4ccccd);
    func_006EBCC3(378, 81, (char *)func_004195AC(8, 25, 8), 7, 0x3e4ccccd);
    if (D_00DB2710) {
        func_006EBCC3(27, 26, (char *)func_004195AC(8, 21, 8), 7, 0x3e4ccccd);
        func_006EBCC3(50, 133, (char *)func_004195AC(8, 26, 8), 7, 0x3e4ccccd);
        func_006EBCC3(365, 133, (char *)func_004195AC(8, 28, 8), 7, 0x3e4ccccd);
        func_006EBCC3(50, 433, (char *)func_004195AC(8, 27, 8), 7, 0x3e4ccccd);
        for (local_20b = 0; local_20b < 4; local_20b++) {
            if (D_0098F9A0[local_20b].f00 != -1) {
                func_006EBCC3(95, local_20b * 67 + 178, (char *)func_004195AC(4, D_0098F9A0[local_20b].f00, 8), D_0098F9A0[local_20b].f04 ? 0 : 7, 0x3e4ccccd);
                if (D_0098F9A0[local_20b].f04) {
                    func_006EBCC3(418, local_20b * 67 + 178, (char *)func_004195AC(4, D_0098F9A0[local_20b].f00, 8), 7, 0x3e4ccccd);
                }
            }
        }
    } else {
        func_006EBCC3(27, 26, (char *)func_004195AC(8, 22, 8), 7, 0x3e4ccccd);
        func_006EBCC3(40, 133, (char *)func_004195AC(8, 29, 8), 7, 0x3e4ccccd);
    }
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 0, 640, 69);
    func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.3f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 69, 352, 51);
    func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.3f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, 282, 69, 358, 51);
    func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.4f);
    if (D_00DB2710) {
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 120, 352, 360);
        func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.201f);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 282, 120, 358, 360);
        func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.301f);
    } else {
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 120, 640, 360);
        func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.201f);
    }
}

/* @draft 0x006BD50C ff7 func_006BD50C */
void func_006BD50C(void)
{
    s16 local_30k;
    int local_2Cl;
    int unused_28p;
    s16 local_24e;
    s16 local_20b;
    s16 local_1Cc;
    s16 local_18n;
    int unused_14h[3];
    int local_8i[2];

    local_2Cl = (int)&D_0099DA04[0].f00;
    if (D_00DB28E8 == 2 && ((func_006EB5B1(0x800) || func_006EB5B1(32)) && (!D_00DB2864 && D_00DB27E8 == 5))) {
        func_0073B9CA(1);
        if (D_0098F978) {
            D_00DB1E9C += D_0098F978;
            D_0098F978 = 0;
        }
        D_00DB28E8 = 3;
        D_00DB2800 = 0 - D_00DB2800;
    }
    D_00DB2864 += D_00DB2800;
    if (D_00DB2864 <= 0 && D_00DB28E8 != 3) {
        D_00DB28E8 = 2;
        D_00DB2864 = 0;
        if (D_00DB28A4) {
            D_00DB28A4 = 0;
        }
        if (D_00DB2710) {
            local_30k = D_00DB27E8;
            if (func_006EB572(0x1000, 1)) {
                func_0073B9CA(1);
                D_00DB27E8--;
                if (D_00DB27E8 < 0) {
                    D_00DB27E8 = 5;
                }
            } else {
                if (func_006EB572(0x4000, 2)) {
                    func_0073B9CA(1);
                    D_00DB27E8++;
                    D_00DB27E8 %= 6;
                }
            }
            local_18n = D_00DB27E8 - local_30k;
            if (D_00DB27E8 && D_00DB27E8 != 5) {
                while (1) {
                    if (D_0098F9A0[D_00DB27E8 - 1].f00 != -1) {
                        break;
                    }
                    D_00DB27E8 += local_18n;
                    if (!D_00DB27E8 || D_00DB27E8 == 5) {
                        break;
                    }
                }
            }
            if (func_0041AAE4(0x800) || func_0041AAE4(32)) {
                if (!D_00DB27E8) {
                    func_0073B9CA(1);
                    for (local_20b = 0; local_20b < 4; local_20b++) {
                        D_0098F9A0[local_20b].f04 = 1;
                    }
                    D_00DB27E8 = 5;
                } else if (D_00DB27E8 && D_00DB27E8 != 5) {
                    func_0073B9CA(1);
                    D_0098F9A0[D_00DB27E8 - 1].f04 ^= 1;
                }
            }
        }
        if (D_0098F978) {
            D_0098F978--;
            D_00DB1E9C++;
            if (D_00DB2874 & 2) {
                func_0073B320(64, 44, 1);
            }
        }
    } else {
        if (D_00DB2864 > 255 && D_00DB28E8 == 3) {
            D_00DB2864 = 255;
            D_00DB28E8 = 4;
        }
        func_006C380E(D_00DB2864, 0x3e4ccccd);
    }
    func_006F2F00(296, 43, 248, 16, 8, 8, 7, 0, 0, 0x3ecccccd);
    func_006F3116(235, 43, D_00DB1E9C, 10, 7, 0x3ecccccd);
    func_006F2F00(141, 43, 248, 16, 8, 8, 7, 0, 0, 0x3e99999a);
    func_006F3116(98, 43, D_0098F978, 7, 7, 0x3e99999a);
    if (D_00DB2710) {
        if (!D_00DB27E8) {
            local_1Cc = 0;
            local_24e = D_0090C310;
        } else if (D_00DB27E8 == 5) {
            local_1Cc = 0;
            local_24e = D_0090C312;
        } else {
            local_1Cc = 17;
            local_24e = D_0090C311 + (D_00DB27E8 - 1) * 34;
        }
        func_006E6F3D(local_1Cc, local_24e, 0x3e4dd2f2);
        for (local_20b = 0; local_20b < 4; local_20b++) {
            if (D_0098F9A0[local_20b].f00 != -1) {
                func_006F3116(153, local_20b * 34 + 89, D_0098F9A0[local_20b].f02, 2, D_0098F9A0[local_20b].f04 ? 0 : 7, 0x3e4ccccd);
                if (D_0098F9A0[local_20b].f04) {
                    func_006F3116(300, local_20b * 34 + 89, D_0098F9A0[local_20b].f02, 2, 7, 0x3e99999a);
                }
            }
        }
    }
    func_006F0CEA(27, 42, (char *)func_004195AC(8, 24, 8), 7, 0x3e4ccccd);
    func_006F0CEA(189, 42, (char *)func_004195AC(8, 25, 8), 7, 0x3e4ccccd);
    if (D_00DB2710) {
        func_006F0CEA(14, 13, (char *)func_004195AC(8, 21, 8), 7, 0x3e4ccccd);
        func_006F0CEA(25, 67, (char *)func_004195AC(8, 26, 8), 7, 0x3e4ccccd);
        func_006F0CEA(183, 67, (char *)func_004195AC(8, 28, 8), 7, 0x3e4ccccd);
        func_006F0CEA(25, 217, (char *)func_004195AC(8, 27, 8), 7, 0x3e4ccccd);
        for (local_20b = 0; local_20b < 4; local_20b++) {
            if (D_0098F9A0[local_20b].f00 != -1) {
                func_006F0CEA(48, local_20b * 34 + 89, (char *)func_004195AC(4, D_0098F9A0[local_20b].f00, 8), D_0098F9A0[local_20b].f04 ? 0 : 7, 0x3e4ccccd);
                if (D_0098F9A0[local_20b].f04) {
                    func_006F0CEA(209, local_20b * 34 + 89, (char *)func_004195AC(4, D_0098F9A0[local_20b].f00, 8), 7, 0x3e4ccccd);
                }
            }
        }
    } else {
        func_006F0CEA(14, 13, (char *)func_004195AC(8, 22, 8), 7, 0x3e4ccccd);
        func_006F0CEA(20, 67, (char *)func_004195AC(8, 29, 8), 7, 0x3e4ccccd);
    }
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 0, 320, 35);
    func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.3f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 35, 176, 26);
    func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.3f);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, 141, 35, 179, 26);
    func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.4f);
    if (D_00DB2710) {
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 60, 176, 180);
        func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.201f);
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 141, 60, 179, 180);
        func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.301f);
    } else {
        func_006DDD61((S_006DDD61_8 *)(int)local_8i, 0, 60, 320, 180);
        func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.201f);
    }
}

/* @draft 0x006BDD14 ff7 func_006BDD14 */
void func_006BDD14(void)
{
    int local_44j;
    int local_40h;
    s16 local_3Cl;
    int unused_38a;
    u8 local_34g;
    s16 local_30d;
    int unused_2Cb[2];
    int local_24b[2];
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    u8 local_Cj;
    int local_8h;
    int local_4i;

    if (D_00DB28EC) {
        local_18p = func_005C8113(func_0041AAE4(-1));
    }
    local_8h = 0;
    local_14a = 69 - D_00DB2714 * 69 / 20;
    local_10n = 294 - D_00DB2714 * 294 / 20;
    local_1Cf = 69;
    local_44j = D_00DB2714 * 282 / 20;
    local_4i = 69;
    if (D_00DB28EC) {
        if (!D_00DB2804 && D_00DB2724 < D_00DB2730) {
            func_0073B320(64, 481, 2);
            D_00DB2804 = 150;
            D_00DB27F4 = D_00DB2810[D_00DB2724];
            D_00DB2724++;
        }
        if (D_00DB2804) {
            func_006BE8B6(216, local_14a + 26);
            D_00DB2804--;
        }
    }
    func_006EDDBB(local_10n + 281, local_1Cf + 19, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    func_006EF8F4(local_10n + 173, local_1Cf + 17, D_0098F970, 9, 7, 0x3dced917);
    func_006EDDBB(local_44j + 281, local_4i + 19, 248, 8, 8, 8, 7, 0, 0, 0x3de76c8b);
    func_006EF8F4(local_44j + 173, local_4i + 17, D_0098F974, 9, 7, 0x3de76c8b);
    func_006EBCC3(local_8h + 27, local_14a + 26, (char *)func_004195AC(8, 16, 8), 7, 0x3dcccccd);
    func_006EBCC3(local_10n + 57, local_1Cf + 13, (char *)func_004195AC(8, 19, 8), 7, 0x3dced917);
    func_006EBCC3(local_44j + 120, local_4i + 13, (char *)func_004195AC(8, 20, 8), 7, 0x3de76c8b);
    func_006DDD61((S_006DDD61_8 *)(int)local_24b, local_8h, local_14a, 640, 69);
    func_006DDEE0((P_00DC5CF8 *)(int)local_24b, 0.101f);
    func_006DDD61((S_006DDD61_8 *)(int)local_24b, local_10n, local_1Cf, 352, 51);
    func_006DDEE0((P_00DC5CF8 *)(int)local_24b, 0.101f);
    func_006DDD61((S_006DDD61_8 *)(int)local_24b, local_44j, local_4i, 358, 51);
    func_006DDEE0((P_00DC5CF8 *)(int)local_24b, 0.113f);
    for (local_30d = 0; local_30d < 3; local_30d++) {
        local_34g = D_0090AFE8[D_00DB1818[local_30d]];
        local_3Cl = (local_30d * 120 + 120) * D_00DB2714 / 20;
        if (D_00DB1818[local_30d] != 255 && D_0098F97C[local_30d].f09) {
            if (D_00DB2888[local_30d].f00 != D_0098F97C[local_30d].f09) {
                func_0073B9CA(384);
                D_00DB2888[local_30d].f03 = 80;
            }
            if (D_00DB2888[local_30d].f03) {
                func_006BE7B1(58, local_3Cl + 64);
                D_00DB2888[local_30d].f03--;
            }
            D_00DB2888[local_30d].f00 = D_0098F97C[local_30d].f09;
            if (D_00DB28EC) {
                if (!D_00DB2888[local_30d].f02) {
                    while (D_00DB2888[local_30d].f01 != 16) {
                        if (!(D_00BF8060[local_30d] & 1 << D_00DB2888[local_30d].f01)) {
                            D_00DB2888[local_30d].f01++;
                            continue;
                        }
                        func_0073B320(64, 481, 2);
                        D_00DB2888[local_30d].f02 = 80;
                        D_00BF8060[local_30d] &= ~(1 << D_00DB2888[local_30d].f01);
                        D_00DB2888[local_30d].f01++;
                        break;
                    }
                }
                if (!D_00DB2888[local_30d].f05 && !D_00DB2888[local_30d].f02) {
                    while (D_00DB2888[local_30d].f04 != 10) {
                        if (!(D_0098F97C[local_30d].f0A & 1 << D_00DB2888[local_30d].f04)) {
                            D_00DB2888[local_30d].f04++;
                            continue;
                        }
                        func_0073B320(64, 481, 2);
                        D_00DB2888[local_30d].f05 = 80;
                        D_00DB2888[local_30d].f04++;
                        break;
                    }
                }
            }
            if (D_00DB2888[local_30d].f02) {
                if (D_00DB2888[local_30d].f01 - 1 < 8) {
                    local_40h = *(int *)((char *)D_00DB1374 + local_34g * 132 + D_00DB2888[local_30d].f01 * 4 + 60) & 0xff;
                } else {
                    local_40h = *(int *)((char *)D_00DB1374 + local_34g * 132 + D_00DB2888[local_30d].f01 * 4 + 60) & 0xff;
                }
                func_006BE803(251, local_3Cl + 9, local_40h);
                D_00DB2888[local_30d].f02--;
            }
            if (D_00DB2888[local_30d].f05) {
                func_006BE97B(251, local_3Cl + 9, local_30d, D_00DB2888[local_30d].f04 - 1);
                D_00DB2888[local_30d].f05--;
            }
            *(s16 *)&local_Cj = !D_00DABA81[local_30d].f0F ? 2 : (D_00DABA81[local_30d].f0F >= D_00DABA81[local_30d].f11 / 4) + 6;
            func_006EBCC3(377, local_3Cl + 19, (char *)func_004195AC(8, 9, 8), local_Cj, 0x3dcd013b);
            func_006EBCC3(178, local_3Cl + 73, (char *)func_004195AC(8, 43, 8), local_Cj, 0x3dcd013b);
            func_006EBCC3(307, local_3Cl + 73, (char *)func_004195AC(8, 44, 8), local_Cj, 0x3dcd013b);
            func_006EBCC3(141, local_3Cl + 24, (char *)(local_34g * 132 + (int)&D_00DB1374[0].f10), local_Cj, 0);
            func_006ED506(448, local_3Cl + 52, D_0098F97C[local_30d].f08 * 2, 11, -0x6f7fdfe0, 0x3dcd013b);
            func_006EDDBB(448, local_3Cl + 51, 136, 8, 64, 8, 7, 0, 0, 0x3dcf0d84);
            func_006EDDBB(570, local_3Cl + 28, 248, 8, 8, 8, *(s16 *)&local_Cj, 0, 0, 0x3dcd013b);
            func_006EDDBB(570, local_3Cl + 79, 248, 8, 8, 8, *(s16 *)&local_Cj, 0, 0, 0x3dcd013b);
            func_006EF8F4(450, local_3Cl + 26, D_0098F97C[local_30d].f04, 10, local_Cj, 0x3dcd013b);
            func_006EF8F4(450, local_3Cl + 77, D_0098F97C[local_30d].f00, 10, local_Cj, 0x3dcd013b);
            func_006EF8F4(240, local_3Cl + 77, D_0098F97C[local_30d].f09, 2, local_Cj, 0x3dcd013b);
            func_006DCE1B(35, local_3Cl + 9, local_30d, 0x3dcccccd);
        }
        func_006DDD61((S_006DDD61_8 *)(int)local_24b, 0, local_3Cl, 640, 120);
        func_006DDEE0((P_00DC5CF8 *)(int)local_24b, 0.101f);
    }
    if (D_00DB2714 == 20 && (D_00DB28EC && (func_0041AAE4(-1) && !local_18p))) {
        D_00DB28A4 = 1;
        D_00DB280C = 0 - D_00DB280C;
        D_00DB2800 = 0xfffa;
        D_00DB28E8 = 1;
        D_00DB2864 = 255;
    }
    D_00DB2714 += D_00DB280C;
    if (!D_00DB28E8 && (D_00DB2714 < 20 && (D_00DB2714 = 20, func_0041AAE4(-1)))) {
        D_00DB28EC = 1;
        for (local_30d = 0; local_30d < 4; local_30d++) {
            D_0098F9A0[local_30d].f04 = 0;
        }
    }
    if (D_00DB2714 > 100) {
        D_00DB2714 = 100;
    }
    if (D_00DB28EC && (local_18p && D_00DB2874 & 2)) {
        func_0073B320(64, 45, 1);
    }
}

/* @draft 0x006BE7B1 ff7 func_006BE7B1 */
void func_006BE7B1(int arg0, int arg1)
{
    int local_8i[2];

    func_006EBCC3(arg0 + 13, arg1 + 13, D_0090C110, 6, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, arg0, arg1, 128, 43);
    func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.0f);
}

/* @draft 0x006BE803 ff7 func_006BE803 */
void func_006BE803(int arg0, int arg1, int arg2)
{
    int unused_1C[4];
    int local_Cg[2];
    int local_4i;

    local_4i = func_006C1EB3(arg2);
    func_006EDDBB(arg0 + 13, arg1 + 11, 128, 32, 16, 16, local_4i, 0, 0, 0);
    func_006EBCC3(arg0 + 40, arg1 + 11, (char *)func_006BCCC6(arg2), 7, 0);
    func_006EBCC3(arg0 + 93, arg1 + 39, D_0090C110, 6, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_Cg, arg0, arg1, 208, 69);
    func_006DDEE0((P_00DC5CF8 *)(int)local_Cg, 0.0f);
}

/* @draft 0x006BE8B6 ff7 func_006BE8B6 */
void func_006BE8B6(int arg0, int arg1)
{
    int local_Cd[2];
    int local_4i;

    local_4i = func_006C1EB3(D_00DB27F4);
    func_006EDDBB(arg0 + 13, arg1 + 11, 128, 32, 16, 16, local_4i, 0, 0, 0);
    func_006EBCC3(arg0 + 53, arg1 + 39, (char *)func_004195AC(8, 37, 8), 7, 0);
    func_006EBCC3(arg0 + 40, arg1 + 11, (char *)func_006BCCC6(D_00DB27F4), 7, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_Cd, arg0, arg1, 217, 75);
    func_006DDEE0((P_00DC5CF8 *)(int)local_Cd, 0.0f);
}

/* @draft 0x006BE97B ff7 func_006BE97B */
void func_006BE97B(int arg0, int arg1, int arg2, int arg3)
{
    int local_8i[2];

    func_006EBCC3(arg0 + 78, arg1 + 39, (char *)func_004195AC(8, 36, 8), 7, 0);
    func_006EBCC3(arg0 + 13, arg1 + 11, (char *)func_004195AC(3, func_005C85F4(D_0090AFE8[D_00DB1818[arg2]], arg3), 8), 6, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, arg0, arg1, 217, 75);
    func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.0f);
}

/* @draft 0x006BEA1E ff7 func_006BEA1E */
void func_006BEA1E(void)
{
    int local_44j;
    int local_40h;
    s16 local_3Cl;
    int unused_38a;
    u8 local_34g;
    s16 local_30d;
    int unused_2Cb[2];
    int local_24b[2];
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    u8 local_Cj;
    int local_8h;
    int local_4i;

    if (D_00DB28EC) {
        local_18p = func_005C8113(func_0041AAE4(-1));
    }
    local_8h = 0;
    local_14a = 35 - D_00DB2714 * 35 / 20;
    local_10n = 147 - D_00DB2714 * 147 / 20;
    local_1Cf = 35;
    local_44j = D_00DB2714 * 141 / 20;
    local_4i = 35;
    if (D_00DB28EC) {
        if (!D_00DB2804 && D_00DB2724 < D_00DB2730) {
            func_0073B320(64, 481, 2);
            D_00DB2804 = 150;
            D_00DB27F4 = D_00DB2810[D_00DB2724];
            D_00DB2724++;
        }
        if (D_00DB2804) {
            func_006BF5A1(108, local_14a + 13);
            D_00DB2804--;
        }
    }
    func_006F2F00(local_10n + 141, local_1Cf + 10, 248, 8, 8, 8, 7, 0, 0, 0x3dced917);
    func_006F3116(local_10n + 87, local_1Cf + 9, D_0098F970, 9, 7, 0x3dced917);
    func_006F2F00(local_44j + 141, local_4i + 10, 248, 8, 8, 8, 7, 0, 0, 0x3de76c8b);
    func_006F3116(local_44j + 87, local_4i + 9, D_0098F974, 9, 7, 0x3de76c8b);
    func_006F0CEA(local_8h + 14, local_14a + 13, (char *)func_004195AC(8, 16, 8), 7, 0x3dcccccd);
    func_006F0CEA(local_10n + 29, local_1Cf + 7, (char *)func_004195AC(8, 19, 8), 7, 0x3dced917);
    func_006F0CEA(local_44j + 60, local_4i + 7, (char *)func_004195AC(8, 20, 8), 7, 0x3de76c8b);
    func_006DDD61((S_006DDD61_8 *)(int)local_24b, local_8h, local_14a, 320, 35);
    func_006E3FDD((P_00DC5CF8 *)(int)local_24b, 0.101f);
    func_006DDD61((S_006DDD61_8 *)(int)local_24b, local_10n, local_1Cf, 176, 26);
    func_006E3FDD((P_00DC5CF8 *)(int)local_24b, 0.101f);
    func_006DDD61((S_006DDD61_8 *)(int)local_24b, local_44j, local_4i, 179, 26);
    func_006E3FDD((P_00DC5CF8 *)(int)local_24b, 0.113f);
    for (local_30d = 0; local_30d < 3; local_30d++) {
        local_34g = D_0090AFE8[D_00DB1818[local_30d]];
        local_3Cl = (local_30d * 60 + 60) * D_00DB2714 / 20;
        if (D_00DB1818[local_30d] != 255 && D_0098F97C[local_30d].f09) {
            if (D_00DB2888[local_30d].f00 != D_0098F97C[local_30d].f09) {
                func_0073B9CA(384);
                D_00DB2888[local_30d].f03 = 80;
            }
            if (D_00DB2888[local_30d].f03) {
                func_006BF4A2(29, local_3Cl + 32);
                D_00DB2888[local_30d].f03--;
            }
            D_00DB2888[local_30d].f00 = D_0098F97C[local_30d].f09;
            if (D_00DB28EC) {
                if (!D_00DB2888[local_30d].f02) {
                    while (D_00DB2888[local_30d].f01 != 16) {
                        if (!(D_00BF8060[local_30d] & 1 << D_00DB2888[local_30d].f01)) {
                            D_00DB2888[local_30d].f01++;
                            continue;
                        }
                        func_0073B320(64, 481, 2);
                        D_00DB2888[local_30d].f02 = 80;
                        D_00BF8060[local_30d] &= ~(1 << D_00DB2888[local_30d].f01);
                        D_00DB2888[local_30d].f01++;
                        break;
                    }
                }
                if (!D_00DB2888[local_30d].f05 && !D_00DB2888[local_30d].f02) {
                    while (D_00DB2888[local_30d].f04 != 10) {
                        if (!(D_0098F97C[local_30d].f0A & 1 << D_00DB2888[local_30d].f04)) {
                            D_00DB2888[local_30d].f04++;
                            continue;
                        }
                        func_0073B320(64, 481, 2);
                        D_00DB2888[local_30d].f05 = 80;
                        D_00DB2888[local_30d].f04++;
                        break;
                    }
                }
            }
            if (D_00DB2888[local_30d].f02) {
                if (D_00DB2888[local_30d].f01 - 1 < 8) {
                    local_40h = *(int *)((char *)D_00DB1374 + local_34g * 132 + D_00DB2888[local_30d].f01 * 4 + 60) & 0xff;
                } else {
                    local_40h = *(int *)((char *)D_00DB1374 + local_34g * 132 + D_00DB2888[local_30d].f01 * 4 + 60) & 0xff;
                }
                func_006BF4F1(125, local_3Cl + 4, local_40h);
                D_00DB2888[local_30d].f02--;
            }
            if (D_00DB2888[local_30d].f05) {
                func_006BF663(125, local_3Cl + 4, local_30d, D_00DB2888[local_30d].f04 - 1);
                D_00DB2888[local_30d].f05--;
            }
            *(s16 *)&local_Cj = !D_00DABA81[local_30d].f0F ? 2 : (D_00DABA81[local_30d].f0F >= D_00DABA81[local_30d].f11 / 4) + 6;
            func_006F0CEA(189, local_3Cl + 10, (char *)func_004195AC(8, 9, 8), local_Cj, 0x3dcd013b);
            func_006F0CEA(89, local_3Cl + 37, (char *)func_004195AC(8, 43, 8), local_Cj, 0x3dcd013b);
            func_006F0CEA(154, local_3Cl + 37, (char *)func_004195AC(8, 44, 8), local_Cj, 0x3dcd013b);
            func_006F0CEA(72, local_3Cl + 12, (char *)(local_34g * 132 + (int)&D_00DB1374[0].f10), local_Cj, 0);
            func_006F261D(224, local_3Cl + 26, D_0098F97C[local_30d].f08, 6, -0x6f7fdfe0, 0x3dcd013b);
            func_006F2F00(224, local_3Cl + 26, 136, 8, 64, 8, 7, 0, 0, 0x3dcf0d84);
            func_006F2F00(285, local_3Cl + 14, 248, 8, 8, 8, *(s16 *)&local_Cj, 0, 0, 0x3dcd013b);
            func_006F2F00(285, local_3Cl + 40, 248, 8, 8, 8, *(s16 *)&local_Cj, 0, 0, 0x3dcd013b);
            func_006F3116(225, local_3Cl + 13, D_0098F97C[local_30d].f04, 10, local_Cj, 0x3dcd013b);
            func_006F3116(225, local_3Cl + 39, D_0098F97C[local_30d].f00, 10, local_Cj, 0x3dcd013b);
            func_006F3116(120, local_3Cl + 39, D_0098F97C[local_30d].f09, 2, local_Cj, 0x3dcd013b);
            func_006E308E(18, local_3Cl + 5, local_30d, 0x3dcccccd);
        }
        func_006DDD61((S_006DDD61_8 *)(int)local_24b, 0, local_3Cl, 320, 60);
        func_006E3FDD((P_00DC5CF8 *)(int)local_24b, 0.101f);
    }
    if (D_00DB2714 == 20 && (D_00DB28EC && (func_0041AAE4(-1) && !local_18p))) {
        D_00DB28A4 = 1;
        D_00DB280C = 0 - D_00DB280C;
        D_00DB2800 = 0xfffa;
        D_00DB28E8 = 1;
        D_00DB2864 = 255;
    }
    D_00DB2714 += D_00DB280C;
    if (!D_00DB28E8 && (D_00DB2714 < 20 && (D_00DB2714 = 20, func_0041AAE4(-1)))) {
        D_00DB28EC = 1;
        for (local_30d = 0; local_30d < 4; local_30d++) {
            D_0098F9A0[local_30d].f04 = 0;
        }
    }
    if (D_00DB2714 > 100) {
        D_00DB2714 = 100;
    }
    if (D_00DB28EC && (local_18p && D_00DB2874 & 2)) {
        func_0073B320(64, 45, 1);
    }
}

/* @draft 0x006BF4A2 ff7 func_006BF4A2 */
void func_006BF4A2(int arg0, int arg1)
{
    int local_8i[2];

    func_006F0CEA(arg0 + 7, arg1 + 7, D_0090C110, 6, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, arg0, arg1, 64, 22);
    func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.0f);
}

/* @draft 0x006BF4F1 ff7 func_006BF4F1 */
void func_006BF4F1(int arg0, int arg1, int arg2)
{
    int unused_1C[4];
    int local_Cg[2];
    int local_4i;

    local_4i = func_006C1EB3(arg2);
    func_006F2F00(arg0 + 7, arg1 + 6, 128, 32, 16, 16, local_4i, 0, 0, 0);
    func_006F0CEA(arg0 + 20, arg1 + 6, (char *)func_006BCCC6(arg2), 7, 0);
    func_006F0CEA(arg0 + 47, arg1 + 20, D_0090C110, 6, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_Cg, arg0, arg1, 104, 35);
    func_006E3FDD((P_00DC5CF8 *)(int)local_Cg, 0.0f);
}

/* @draft 0x006BF5A1 ff7 func_006BF5A1 */
void func_006BF5A1(int arg0, int arg1)
{
    int local_Cd[2];
    int local_4i;

    local_4i = func_006C1EB3(D_00DB27F4);
    func_006F2F00(arg0 + 7, arg1 + 6, 128, 32, 16, 16, local_4i, 0, 0, 0);
    func_006F0CEA(arg0 + 27, arg1 + 20, (char *)func_004195AC(8, 37, 8), 7, 0);
    func_006F0CEA(arg0 + 20, arg1 + 6, (char *)func_006BCCC6(D_00DB27F4), 7, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_Cd, arg0, arg1, 109, 38);
    func_006E3FDD((P_00DC5CF8 *)(int)local_Cd, 0.0f);
}

/* @draft 0x006BF663 ff7 func_006BF663 */
void func_006BF663(int arg0, int arg1, int arg2, int arg3)
{
    int local_8i[2];

    func_006F0CEA(arg0 + 39, arg1 + 20, (char *)func_004195AC(8, 36, 8), 7, 0);
    func_006F0CEA(arg0 + 7, arg1 + 6, (char *)func_004195AC(3, func_005C85F4(D_0090AFE8[D_00DB1818[arg2]], arg3), 8), 6, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, arg0, arg1, 109, 38);
    func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.0f);
}

/* @draft 0x006BF703 ff7 func_006BF703 */
void func_006BF703(void)
{
    if (!D_00DB28F0) {
        D_00DB28F0 = 1;
    }
    D_00DB27F8 ^= 1;
    if (D_00DB28E8 == 5) {
        D_00DB286C = 255;
        func_006BF9BE();
        D_00CB1ED8 = 0;
        D_00DB28E0 = 1;
    }
    if (D_00DB28F4 != 1) {
        switch (D_00DB28E8) {
        case 0:
            func_006BDD14();
            break;
        case 1:
            func_006BDD14();
            func_006BCCF0();
            break;
        case 2:
            D_00DB26F0 = 0;
        case 3:
            func_006BCCF0();
            break;
        case 4:
            func_006C380E(D_00DB2864, 0x3dcccccd);
            D_00DB28E8 = 5;
        }
    } else {
        switch (D_00DB28E8) {
        case 0:
            func_006BEA1E();
            break;
        case 1:
            func_006BEA1E();
            func_006BD50C();
            break;
        case 2:
            D_00DB26F0 = 0;
        case 3:
            func_006BD50C();
            break;
        case 4:
            func_006C380E(D_00DB2864, 0x3dcccccd);
            D_00DB28E8 = 5;
        }
    }
    D_00DB2874++;
    if (D_00DB28F0 && (D_00DB28E8 == 5 && !D_00CB1ED8)) {
        D_00DB28DC = 1;
    }
}

/* @draft 0x006BF87C ff7 func_006BF87C */
void func_006BF87C(void)
{
    int unused_34p[8];
    int local_14p;
    int unused_10g[4];

    D_00DB28F0 = 0;
    D_00DB52FC = 1;
    func_005C8113(0);
    D_00DB2724 = 0;
    D_00DB2804 = 0;
    for (local_14p = 0; local_14p < 3; local_14p++) {
        D_00DB2888[local_14p].f00 = D_0098F97C[local_14p].f09;
        D_00DB2888[local_14p].f01 = 0;
        D_00DB2888[local_14p].f02 = 0;
        D_00DB2888[local_14p].f03 = 0;
        D_00DB2888[local_14p].f04 = 0;
        D_00DB2888[local_14p].f05 = 0;
    }
    D_00DB27F8 = 0;
    D_00DB28E8 = D_00DB27F8;
    D_00DB28EC = D_00DB28E8;
    D_00DB286C = D_00DB28EC;
    D_00DB2714 = 100;
    D_00DB280C = 0xfffd;
    D_00DB2710 = 0;
    for (local_14p = 0; local_14p < 4; local_14p++) {
        if (D_0098F9A0[local_14p].f00 != -1) {
            D_00DB2710 = 1;
        }
    }
    D_00DB27E8 = D_00DB2710 ? 0 : 5;
    D_00DB26F0 = 1;
}

/* @draft 0x006BF9BE ff7 func_006BF9BE */
void func_006BF9BE(void)
{
    func_005C845D();
}

/* @draft 0x006BF9C8 ff7 func_006BF9C8 */
int func_006BF9C8(void)
{
    return D_00DB287C;
}

/* @draft 0x006BF9D2 ff7 func_006BF9D2 */
void func_006BF9D2(int arg0, int arg1)
{
    arg1--;
    D_00DB287C = arg0;
    D_00DB2708 = D_00DB27F0;
    D_00DB27F0 = arg1;
    switch (arg0) {
    case 0:
        break;
    case 2:
        D_0090C1C4 = 16;
        break;
    case 4:
        D_0090C1C4 = 16;
        break;
    case 5:
        D_00DB273C[0].f00 = D_00DB2708;
        D_00DB2808 = 0;
        D_0090C1C4 = 16;
    }
}

/* @draft 0x006BFA66 ff7 func_006BFA66 */
void func_006BFA66(int arg0)
{
    int local_1Ck;
    u8 local_18g;
    int local_14e[2];
    u8 local_Cg;
    int local_8g;
    u8 local_4i;

    local_8g = 0;
    local_Cg = 0;
    switch (D_00DB287C) {
    case 0:
        D_00DB2868 = 51;
        func_006EBCC3(508, 13, (char *)(D_00DB27F0 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        break;
    case 2:
        if (D_0090C1C4) {
            D_0090C1C4--;
        } else {
            ((int (*)(int))D_0090C200[D_00DB28D4])(0);
            D_00DB287C = 3;
        }
        local_1Ck = D_00DB27F0 * 26 * D_0090C1C4 / 16;
        func_006EBCC3(508, local_1Ck + 13, (char *)(D_00DB27F0 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        D_00DB2868 = D_0090C1C4 * 286 / 16 + 51;
        break;
    case 4:
        if (D_0090C1C4) {
            D_0090C1C4--;
        } else {
            D_00DB287C = 3;
            ((int (*)(int))D_0090C200[D_00DB28D4])(0);
        }
        func_006EBCC3(508, 13, (char *)(D_00DB2708 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        D_00DB2868 = 51;
        break;
    case 3:
        if (D_0090C1C4 < 15) {
            D_0090C1C4++;
        } else {
            D_00DB287C = 0;
            if (D_00DB28D4 == 10) {
                D_00DB26F0 = 1;
            } else {
                D_00DB26F0 = 0;
            }
        }
        D_00DB2868 = 51;
        func_006EBCC3(508, 13, (char *)(D_00DB27F0 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        break;
    case 1:
        D_00DB2868 = 312;
        if (D_00DB2880 != 1) {
            local_8g = D_00DB2714 * 100 / 10 - 100;
        }
        for (local_18g = 0; local_18g < 11; local_18g++) {
            if (D_00DB2704 & 1 << local_18g) {
                func_006EBCC3(508, local_8g + local_18g * 26 + 13, (char *)(local_18g * 20 + (int)D_0090BF80), D_00DB2718 & 1 << local_18g ? 0 : 7, 0x3a83126f);
            }
        }
        break;
    case 5:
        if (D_0090C1C4) {
            D_0090C1C4--;
            if (!D_0090C1C4 && D_00DB2880 == 2) {
                D_00DB2880 = -1;
                D_00DB287C = 1;
            }
        } else {
            D_00DB287C = 6;
        }
        func_006EBCC3(508, 13, (char *)(D_00DB2708 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        D_00DB2868 = 51;
        break;
    case 6:
        if (D_0090C1C4 < 15) {
            D_0090C1C4++;
        } else {
            D_00DB287C = 1;
            D_00DB26F0 = 1;
        }
        local_1Ck = D_00DB2708 * 26 * D_00DB2808 / 16;
        func_006EBCC3(508, local_1Ck + 13, (char *)(D_00DB2708 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        D_00DB2868 = D_00DB2808 * 261 / 16 + 51;
        D_00DB2808++;
    }
    func_006DDD61((S_006DDD61_8 *)(int)local_14e, 476, local_8g, 164, D_00DB2868);
    func_006DDEE0((P_00DC5CF8 *)(int)local_14e, 0.001f);
    if ((D_00DB287C && D_00DB287C != 1) || D_00DB2880 == -1) {
        local_4i = 255 - D_0090C1C4 * 16;
        func_006C380E(local_4i, 0x3dcccccd);
    }
}

/* @draft 0x006BFEC7 ff7 func_006BFEC7 */
void func_006BFEC7(int arg0)
{
    int local_1Ck;
    u8 local_18g;
    int local_14e[2];
    u8 local_Cg;
    int local_8g;
    u8 local_4i;

    local_8g = 0;
    local_Cg = 0;
    switch (D_00DB287C) {
    case 0:
        D_00DB2868 = 26;
        func_006F0CEA(262, 7, (char *)(D_00DB27F0 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        break;
    case 2:
        if (D_0090C1C4) {
            D_0090C1C4--;
        } else {
            ((int (*)(int))D_0090C200[D_00DB28D4])(0);
            D_00DB287C = 3;
        }
        local_1Ck = D_00DB27F0 * 13 * D_0090C1C4 / 16;
        func_006F0CEA(262, local_1Ck + 7, (char *)(D_00DB27F0 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        D_00DB2868 = D_0090C1C4 * 143 / 16 + 26;
        break;
    case 4:
        if (D_0090C1C4) {
            D_0090C1C4--;
        } else {
            D_00DB287C = 3;
            ((int (*)(int))D_0090C200[D_00DB28D4])(0);
        }
        func_006F0CEA(262, 7, (char *)(D_00DB2708 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        D_00DB2868 = 26;
        break;
    case 3:
        if (D_0090C1C4 < 15) {
            D_0090C1C4++;
        } else {
            D_00DB287C = 0;
            if (D_00DB28D4 == 10) {
                D_00DB26F0 = 1;
            } else {
                D_00DB26F0 = 0;
            }
        }
        D_00DB2868 = 26;
        func_006F0CEA(262, 7, (char *)(D_00DB27F0 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        break;
    case 1:
        D_00DB2868 = 156;
        if (D_00DB2880 != 1) {
            local_8g = D_00DB2714 * 100 / 10 - 100;
        }
        for (local_18g = 0; local_18g < 11; local_18g++) {
            if (D_00DB2704 & 1 << local_18g) {
                func_006F0CEA(262, local_8g + local_18g * 13 + 7, (char *)(local_18g * 20 + (int)D_0090BF80), D_00DB2718 & 1 << local_18g ? 0 : 7, 0x3a83126f);
            }
        }
        break;
    case 5:
        if (D_0090C1C4) {
            D_0090C1C4--;
            if (!D_0090C1C4 && D_00DB2880 == 2) {
                D_00DB2880 = -1;
                D_00DB287C = 1;
            }
        } else {
            D_00DB287C = 6;
        }
        func_006F0CEA(262, 7, (char *)(D_00DB2708 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        D_00DB2868 = 26;
        break;
    case 6:
        if (D_0090C1C4 < 15) {
            D_0090C1C4++;
        } else {
            D_00DB287C = 1;
            D_00DB26F0 = 1;
        }
        local_1Ck = D_00DB2708 * 13 * D_00DB2808 / 16;
        func_006F0CEA(262, local_1Ck + 7, (char *)(D_00DB2708 * 20 + (int)D_0090BF80), 7, 0x3a83126f);
        D_00DB2868 = D_00DB2808 * 130 / 16 + 26;
        D_00DB2808++;
    }
    func_006DDD61((S_006DDD61_8 *)(int)local_14e, 246, local_8g, 74, D_00DB2868);
    func_006E3FDD((P_00DC5CF8 *)(int)local_14e, 0.001f);
    if ((D_00DB287C && D_00DB287C != 1) || D_00DB2880 == -1) {
        local_4i = 255 - D_0090C1C4 * 16;
        func_006C380E(local_4i, 0x3dcccccd);
    }
}

/* @draft 0x006C0325 ff7 func_006C0325 */
void func_006C0325(int arg0)
{
    func_006EAEF0((S_006EAEF0_8 *)D_00DB2738, 0, 0, 1, 11, 0, 0, 1, 11, 0, 0, 0, 1, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)D_00DB2770, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)D_00DB27A8, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    D_00DB26F0 = 1;
}

/* @draft 0x006C03AF ff7 func_006C03AF */
int func_006C03AF(int arg0)
{
    int local_4i;

    if (arg0 > 0x57e3f) {
        arg0 = 0x57e3f;
    }
    local_4i = arg0 / D_0090C2C8;
    local_4i *= 10;
    arg0 %= D_0090C2C8;
    local_4i += arg0 / D_0090C2CC;
    return local_4i;
}

/* @draft 0x006C03FF ff7 func_006C03FF */
int func_006C03FF(int arg0)
{
    int local_4i;

    if (arg0 > 0x57e3f) {
        arg0 = 0x57e3f;
    }
    arg0 %= D_0090C2C8;
    arg0 %= D_0090C2CC;
    local_4i = arg0 / D_0090C2D0;
    local_4i *= 10;
    arg0 %= D_0090C2D0;
    local_4i += arg0 / D_0090C2D4;
    return local_4i;
}

/* @draft 0x006C0469 ff7 func_006C0469 */
int func_006C0469(int arg0)
{
    int local_4i;

    if (arg0 > 0x57e3f) {
        arg0 = 0x57e3f;
    }
    arg0 %= D_0090C2C8;
    arg0 %= D_0090C2CC;
    arg0 %= D_0090C2D0;
    arg0 %= D_0090C2D4;
    local_4i = arg0 / D_0090C2D8;
    local_4i *= 10;
    arg0 %= D_0090C2D8;
    local_4i += arg0 / D_0090C2DC;
    return local_4i;
}

/* @draft 0x006C04ED ff7 func_006C04ED */
void func_006C04ED(void)
{
    D_00DB2880 = 2;
    func_006C3DC9(0);
}

/* @draft 0x006C0506 ff7 func_006C0506 */
void func_006C0506(int arg0)
{
    int local_480f;
    int unused_47Cf;
    u8 local_478d;
    int local_474b[272];
    int local_34;
    int local_30e;
    S_00428FFC_mC *local_2Cf;
    u8 local_28p;
    int local_24a[6];
    int local_Cj;
    int local_8h;
    int local_4i;

    if (!D_00DB2910 && D_00DB2880 != 2) {
        D_00DB2908 = 0;
        D_00DB290C = 0;
        D_00DB2910 = 1;
    }
    if (D_00DB270C) {
        func_006C1EDE();
    }
    D_00DB2704 = D_00DB1EE0;
    D_00DB2704 |= D_00DB1EE1 * 256;
    D_00DB2704 |= 0x400;
    D_00DB2718 = *(u8 *)&D_00DB1EE2;
    D_00DB2718 |= D_00DB1EE3 * 256;
    D_00DB2718 &= 0xfbff;
    if (D_00DB2133 & 1) {
        D_00DB2718 |= 0x40;
        D_00DB2718 |= 1;
    }
    if (func_006BF9C8() == 1 && D_00DB2880 == 1) {
        func_006EAF72((S_006EAF72_8 *)(D_00DB290C * 56 + (int)D_00DB2738));
        if (func_0041AAE4(32)) {
            switch (D_00DB290C) {
            case 0:
                if (D_00DB2704 & 1 << D_00DB273C[0].f00 && !(D_00DB2718 & 1 << D_00DB273C[0].f00)) {
                    switch (D_00DB273C[0].f00) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                        func_0073B9CA(1);
                        D_00DB290C = 1;
                        break;
                    case 5:
                        D_00DB290C = 2;
                        break;
                    case 0:
                    case 7:
                    case 8:
                    case 9:
                        func_0073B9CA(D_00DB273C[0].f00 - 8 ? 1 : 451);
                        func_006BF9D2(2, D_0090C1B8[D_00DB273C[0].f00]);
                        func_006BCCAE(D_0090C1B8[D_00DB273C[0].f00]);
                        D_00DB290C = 0;
                        break;
                    case 10:
                        func_00675C8B()->fA54 = 1;
                    }
                }
                break;
            case 1:
                if (D_00DB1818[D_00DB2774] == 255) {
                    func_0073B9CA(3);
                } else {
                    func_006BF9D2(2, D_0090C1B8[D_00DB273C[0].f00]);
                    func_006BCCAE(D_0090C1B8[D_00DB273C[0].f00]);
                    func_0073B9CA(1);
                    D_00DB2870 = D_00DB2774;
                    D_00DB290C = 0;
                }
                break;
            case 2:
                if (!D_00DB2908) {
                    D_00DB26F4 = D_00DB27AC;
                    D_00DB2908 = 1;
                    func_0073B9CA(1);
                } else {
                    D_00DB2908 = 0;
                    if (D_00DB26F4 == D_00DB27AC) {
                        if (D_00DB1818[D_00DB26F4] != 255) {
                            D_00DB1374[D_0090AFE8[D_00DB1818[D_00DB26F4]]].f20 ^= 1;
                            func_0073B9CA(1);
                        }
                    } else {
                        func_0073B9CA(1);
                        local_28p = D_00DB1818[D_00DB27AC];
                        D_00DB1818[D_00DB27AC] = D_00DB1818[D_00DB26F4];
                        D_00DB1818[D_00DB26F4] = local_28p;
                        *(Block1088 *)local_474b = *(Block1088 *)((char *)D_00DABA80 + D_00DB26F4 * 1088);
                        *(Block1088 *)((char *)D_00DABA80 + D_00DB26F4 * 1088) = *(Block1088 *)((char *)D_00DABA80 + D_00DB27AC * 1088);
                        *(Block1088 *)((char *)D_00DABA80 + D_00DB27AC * 1088) = *(Block1088 *)local_474b;
                        local_2Cf = (S_00428FFC_mC *)D_00DB25FC[D_00DB27AC];
                        D_00DB25FC[D_00DB27AC] = D_00DB25FC[D_00DB26F4];
                        D_00DB25FC[D_00DB26F4] = (int)local_2Cf;
                    }
                }
            }
        }
        if (func_0041AAE4(64)) {
            func_0073B9CA(4);
            switch (D_00DB290C) {
            case 0:
                D_00DB2880 = 2;
                D_00DB280C = 3;
                D_00DB2910 = 0;
                func_006C3DC9(0);
                break;
            case 1:
                D_00DB290C = 0;
                break;
            case 2:
                if (!D_00DB2908) {
                    D_00DB290C = 0;
                }
                D_00DB2908 = 0;
            }
        }
    }
    if (D_00DB28F4 != 1) {
        if (func_006BF9C8() == 1 && D_00DB2880 == 1) {
            switch (D_00DB290C) {
            case 0:
                func_006E1578(454, D_00DB273C[0].f00 * 26 + 18, 0x38d1b717);
                break;
            case 2:
                if (arg0 & 2 && D_00DB2908) {
                    func_006E1578(-5, D_00DB26F4 * 120 + 78, 0x38d1b717);
                }
            case 1:
                if (arg0 & 2) {
                    func_006E1578(454, D_00DB273C[0].f00 * 26 + 18, 0x38d1b717);
                }
                func_006E1578(0, D_00DB273C[D_00DB290C].f00 * 120 + 90, 0x38e8c8ac);
            }
        }
        func_006BFA66(D_00DB273C[0].f00);
        local_4i = 325;
        local_Cj = 168 - D_00DB2714 * 168 / 10 + 420;
        func_006EBCC3(local_4i + 16, local_Cj + 18, (char *)&D_00DB222C[0], 7, 0x3dcccccd);
        func_006DDD61((S_006DDD61_8 *)(int)local_24a, local_4i, local_Cj, 315, 58);
        func_006DDEE0((P_00DC5CF8 *)(int)local_24a, 0.1f);
        local_4i = 783 - D_00DB2714 * 307 / 10;
        local_Cj = 348;
        func_006EF8F4(local_4i + 66, local_Cj + 16, func_006C03AF(D_00DB1EA0), 2, 7, 0x3e4ccccd);
        func_006EBDCC(local_4i + 87, local_Cj + 18, 213, D_00DB1EA8 < 0x8000 ? 7 : 0, 0x3e4ccccd);
        func_006EFDFF(local_4i + 97, local_Cj + 16, func_006C03FF(D_00DB1EA0), 2, 7, 0x3e4ccccd);
        func_006EBDCC(local_4i + 118, local_Cj + 18, 213, 7, 0x3e4ccccd);
        func_006EFDFF(local_4i + 128, local_Cj + 16, func_006C0469(D_00DB1EA0), 2, 7, 0x3e4ccccd);
        func_006EBCC3(local_4i + 2, local_Cj + 12, D_0090C098, 7, 0x3e4ccccd);
        func_006EF8F4(local_4i + 32, local_Cj + 46, D_00DB1E9C, 10, 7, 0x3e4ccccd);
        func_006EBCC3(local_4i + 6, local_Cj + 42, (char *)&D_0090C0AC[0], 7, 0x3e4ccccd);
        func_006DDD61((S_006DDD61_8 *)(int)local_24a, local_4i - 4, local_Cj, 168, 72);
        func_006DDEE0((P_00DC5CF8 *)(int)local_24a, 0.2f);
        local_4i = D_00DB2714 * 307 / 10 - 307;
        local_Cj = 24;
        for (local_34 = 0; local_34 < 3; local_34++) {
            if (D_00DB1818[local_34] == 255) {
                continue;
            }
            local_478d = D_0090AFE8[D_00DB1818[local_34]];
            local_8h = local_34 * 120 + 36;
            local_30e = !(D_00DB1374[local_478d].f20 & 1) * 48;
            func_006BC462(local_4i + 172, local_8h + 13, local_34, 0x3e99999a);
            func_006DCE1B(local_4i + local_30e + 35, local_8h + 11, local_34, 0x3e99999a);
            func_006ED506(local_4i + 343, local_8h + 54, D_00DB1374[local_478d].f21 * 2, 12, -0x6f7fdfe0, 0x3e99999a);
            if (D_00DB1374[local_478d].f0F == 255) {
                local_480f = D_0090C1C8[arg0 >> 1 & 7];
            } else if (D_00DB1374[local_478d].f1F & 0x10) {
                local_480f = D_0090C1C8[0];
            } else if (D_00DB1374[local_478d].f1F & 0x20) {
                local_480f = D_0090C1D0;
            } else {
                local_480f = -0x6f7fdfb0;
            }
            func_006ED506(local_4i + 345, local_8h + 95, D_00DB1374[local_478d].f0F * 116 / 256, 12, local_480f, 0x3e99999a);
            func_006EDDBB(local_4i + 341, local_8h + 54, 136, 8, 64, 8, 7, 0, 0, 0x3e9a1cac);
            func_006EDDBB(local_4i + 341, local_8h + 95, 136, 8, 64, 8, 7, 0, 0, 0x3e9a1cac);
            func_006EBCC3(local_4i + 327, local_8h + 33, "NEXT", 7, 0x3e99999a);
            func_006EBCC3(local_4i + 327, local_8h + 74, ",IMIT", 7, 0x3e99999a);
            func_006EF8F4(local_4i + 434, local_8h + 78, D_00DB1374[D_0090AFE8[D_00DB1818[local_34]]].f0E, 1, 7, 0x3e99999a);
        }
        func_006DDD61((S_006DDD61_8 *)(int)local_24a, local_4i, local_Cj, 520, 422);
        func_006DDEE0((P_00DC5CF8 *)(int)local_24a, 0.4f);
    } else {
        if (func_006BF9C8() == 1 && D_00DB2880 == 1) {
            switch (D_00DB290C) {
            case 0:
                func_006E6F3D(237, D_00DB273C[0].f00 * 13 + 9, 0x38d1b717);
                break;
            case 2:
                if (arg0 & 2 && D_00DB2908) {
                    func_006E6F3D(-2, D_00DB26F4 * 60 + 39, 0x38d1b717);
                }
            case 1:
                if (arg0 & 2) {
                    func_006E6F3D(237, D_00DB273C[0].f00 * 13 + 9, 0x38d1b717);
                }
                func_006E6F3D(0, D_00DB273C[D_00DB290C].f00 * 60 + 45, 0x38e8c8ac);
            }
        }
        func_006BFEC7(D_00DB273C[0].f00);
        local_4i = 162;
        local_Cj = 84 - D_00DB2714 * 84 / 10 + 210;
        func_006F0CEA(local_4i + 8, local_Cj + 9, (char *)&D_00DB222C[0], 7, 0x3dcccccd);
        func_006DDD61((S_006DDD61_8 *)(int)local_24a, local_4i, local_Cj, 158, 29);
        func_006E3FDD((P_00DC5CF8 *)(int)local_24a, 0.1f);
        local_4i = 400 - D_00DB2714 * 154 / 10;
        local_Cj = 174;
        func_006F3116(local_4i + 27, local_Cj + 8, func_006C03AF(D_00DB1EA0), 2, 7, 0x3e4ccccd);
        func_006F0DF3(local_4i + 38, local_Cj + 9, 213, D_00DB1EA8 < 0x8000 ? 7 : 0, 0x3e4ccccd);
        func_006F3646(local_4i + 43, local_Cj + 8, func_006C03FF(D_00DB1EA0), 2, 7, 0x3e4ccccd);
        func_006F0DF3(local_4i + 53, local_Cj + 9, 213, 7, 0x3e4ccccd);
        func_006F3646(local_4i + 58, local_Cj + 8, func_006C0469(D_00DB1EA0), 2, 7, 0x3e4ccccd);
        func_006F0CEA(local_4i + 1, local_Cj + 6, D_0090C098, 7, 0x3e4ccccd);
        func_006F3116(local_4i + 10, local_Cj + 23, D_00DB1E9C, 10, 7, 0x3e4ccccd);
        func_006F0CEA(local_4i + 3, local_Cj + 21, (char *)&D_0090C0AC[0], 7, 0x3e4ccccd);
        func_006DDD61((S_006DDD61_8 *)(int)local_24a, local_4i - 2, local_Cj, 76, 36);
        func_006E3FDD((P_00DC5CF8 *)(int)local_24a, 0.2f);
        local_4i = D_00DB2714 * 154 / 10 - 154;
        local_Cj = 12;
        for (local_34 = 0; local_34 < 3; local_34++) {
            if (D_00DB1818[local_34] == 255) {
                continue;
            }
            local_478d = D_0090AFE8[D_00DB1818[local_34]];
            local_8h = local_34 * 60 + 18;
            local_30e = !(D_00DB1374[local_478d].f20 & 1) * 24;
            func_006BC888(local_4i + 86, local_8h + 7, local_34, 0x3e99999a);
            func_006E308E(local_4i + local_30e + 18, local_8h + 6, local_34, 0x3e99999a);
            func_006F261D(local_4i + 172, local_8h + 27, D_00DB1374[local_478d].f21, 6, -0x6f7fdfe0, 0x3e99999a);
            if (D_00DB1374[local_478d].f0F == 255) {
                local_480f = D_0090C1C8[arg0 >> 1 & 7];
            } else if (D_00DB1374[local_478d].f1F & 0x10) {
                local_480f = D_0090C1C8[0];
            } else if (D_00DB1374[local_478d].f1F & 0x20) {
                local_480f = D_0090C1D0;
            } else {
                local_480f = -0x6f7fdfb0;
            }
            func_006F261D(local_4i + 173, local_8h + 48, D_00DB1374[local_478d].f0F * 58 / 256, 6, local_480f, 0x3e99999a);
            func_006F2F00(local_4i + 171, local_8h + 27, 136, 8, 64, 8, 7, 0, 0, 0x3e9a1cac);
            func_006F2F00(local_4i + 171, local_8h + 48, 136, 8, 64, 8, 7, 0, 0, 0x3e9a1cac);
            func_006F0CEA(local_4i + 164, local_8h + 17, "NEXT", 7, 0x3e99999a);
            func_006F0CEA(local_4i + 164, local_8h + 37, ",IMIT", 7, 0x3e99999a);
            func_006F3116(local_4i + 217, local_8h + 39, D_00DB1374[D_0090AFE8[D_00DB1818[local_34]]].f0E, 1, 7, 0x3e99999a);
        }
        func_006DDD61((S_006DDD61_8 *)(int)local_24a, local_4i, local_Cj, 260, 211);
        func_006E3FDD((P_00DC5CF8 *)(int)local_24a, 0.4f);
    }
    switch (D_00DB2880) {
    case 0:
        D_00DB2714 += D_00DB280C;
        if (D_00DB2714 < 10) {
            D_00DB2714 = 10;
            D_00DB2880 = 1;
        }
        break;
    case 2:
        D_00DB2714 += D_00DB280C;
        if (D_00DB2714 > 70) {
            D_00DB2880 = -1;
        }
    }
}

/* @draft 0x006C172A ff7 func_006C172A */
int func_006C172A(S_006EBCC3_10 *arg0)
{
    int local_1Ck;
    int local_18g;
    int local_14e[2];
    u16 local_Cg;
    int local_8g;
    int local_4i;

    if (!D_00DB28D8) {
        func_0041B048(200, 50);
        D_00DB287C = 1;
        D_00DB2880 = 0;
        D_00DB2708 = D_00DB2880;
        D_00DB27F0 = D_00DB2708;
        D_00DB28D0 = 0;
        D_00DB28D4 = 0;
        D_00DB52FC = 0;
        D_00DB2868 = D_00DB28F4 ? 156 : 312;
        D_00DB28D8 = 1;
        if (!arg0) {
            func_006BAB8B(0, 0, 0);
            D_00DB1318 = 0;
        } else {
            func_0070E3CF(arg0);
            D_00DB1318 = 1;
        }
        local_Cg = D_00DB1EE0;
        local_Cg |= D_00DB1EE1 * 256;
        if (local_Cg & 4) {
            D_00DB2878 = 1;
        } else {
            D_00DB2878 = 0;
        }
        for (local_Cg = 0; local_Cg < 3; local_Cg++) {
            if (D_00DB1818[local_Cg] == 255) {
                continue;
            }
            func_006BB61B(local_Cg);
            func_005CB23C(local_Cg);
            func_005CB097();
        }
        D_00DB2714 = 70;
        D_00DB280C = 0xfffd;
        D_00DB2880 = 0;
        D_00DB2720 = D_00DB2880;
        func_006C0325(0);
        D_00DB27F8 = 0;
    }
    func_0070E888();
    if (D_00DB1318 && (D_00DB2880 != -1 && D_00DB2720 & 0x10)) {
        if (D_00DB28F4 != 1) {
            local_4i = 53;
            local_8g = 418;
            func_006EBCC3(local_4i + 13, local_8g + 13, D_0090C0E8, 4, 0);
            local_1Ck = func_006EB662(D_0090C0E8);
            func_006DDD61((S_006DDD61_8 *)(int)local_14e, local_4i, local_8g, local_1Ck + 27, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_14e, 0.0f);
        } else {
            local_4i = 27;
            local_8g = 209;
            func_006F0CEA(local_4i + 7, local_8g + 7, D_0090C0E8, 4, 0);
            local_1Ck = func_006F0718(D_0090C0E8);
            func_006DDD61((S_006DDD61_8 *)(int)local_14e, local_4i, local_8g, local_1Ck + 14, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_14e, 0.0f);
        }
    }
    if (D_00DB28F4 != 1) {
        func_006BABBD();
    } else {
        func_006BAF2D();
    }
    local_18g = func_006BF9C8();
    if (local_18g == 2 || (local_18g == 4 || local_18g == 5)) {
        ((int (*)(int))D_0090C258[D_00DB28D0])(D_00DB2720);
    } else {
        ((int (*)(int))D_0090C258[D_00DB28D4])(D_00DB2720);
    }
    D_00DB27F8 ^= 1;
    D_00DB2720++;
    if (D_00DB2880 == -1) {
        D_00DB1318 = 0;
        D_00DB28D8 = 0;
        if (!arg0 && !D_00DF5BD4) {
            D_00CB2439 = 0;
        }
        D_00DB28DC = 1;
    }
    return 0;
}

/* @draft 0x006C1A96 ff7 func_006C1A96 */
int func_006C1A96(int arg0)
{
    return D_00DB1374[0].f01;
}

/* @draft 0x006C1AA2 ff7 func_006C1AA2 */
u8 *func_006C1AA2(int arg0)
{
    if (D_00DB1818[arg0] == 255) {
        return 0;
    }
    return (u8 *)(D_00DB1374[D_0090AFE8[D_00DB1818[arg0]]].f1D * 36 + (int)&D_00DAE2CA[0].f07);
}

/* @draft 0x006C1AE8 ff7 func_006C1AE8 */
u8 *func_006C1AE8(int arg0)
{
    if (D_00DB1818[arg0] == 255) {
        return 0;
    }
    return (u8 *)(D_00DB1374[D_0090AFE8[D_00DB1818[arg0]]].f1C * 44 + (int)&D_00DAFD18[0].f1C);
}

/* @draft 0x006C1B2E ff7 func_006C1B2E */
S_006BB61B_mC *func_006C1B2E(int arg0)
{
    return (S_006BB61B_mC *)(arg0 * 36 + (int)D_00DAE2C8);
}

/* @draft 0x006C1B3E ff7 func_006C1B3E */
S_006BB61B_m24 *func_006C1B3E(int arg0)
{
    return (S_006BB61B_m24 *)(arg0 * 16 + (int)D_00DAE0C8);
}

/* @draft 0x006C1B4E ff7 func_006C1B4E */
P_00BF7F60 *func_006C1B4E(int arg0)
{
    if (D_00DB1818[arg0] == 255) {
        return 0;
    }
    return (P_00BF7F60 *)(arg0 * 0x440 + (int)D_00DABA80);
}

/* @draft 0x006C1B78 ff7 func_006C1B78 */
u8 *func_006C1B78(int arg0)
{
    return (u8 *)(D_0090AFE8[arg0] * 132 + (int)&D_00DB1374[0].f10);
}

/* @draft 0x006C1B92 ff7 func_006C1B92 */
void func_006C1B92(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    if (D_00DB1818[arg0] == 255) {
    } else {
        local_8a = D_0090AFE8[D_00DB1818[arg0]];
        local_4i = D_00DABA81[arg0].f0F - arg1;
        if (local_4i < 0) {
            D_00DABA81[arg0].f0F = 0;
        } else {
            D_00DABA81[arg0].f0F = local_4i;
        }
        D_00DB1374[local_8a].f2C = D_00DABA81[arg0].f0F;
    }
}

/* @draft 0x006C1C2A ff7 func_006C1C2A */
void func_006C1C2A(int arg0, s16 arg1)
{
    int local_4i;

    if (D_00DB1818[arg0] == 255) {
    } else {
        local_4i = D_0090AFE8[D_00DB1818[arg0]];
        D_00DABA81[arg0].f0F += arg1;
        if (D_00DABA81[arg0].f0F > D_00DABA81[arg0].f11) {
            D_00DABA81[arg0].f0F = D_00DABA81[arg0].f11;
        }
        D_00DB1374[local_4i].f2C = D_00DABA81[arg0].f0F;
    }
}

/* @draft 0x006C1CE7 ff7 func_006C1CE7 */
void func_006C1CE7(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    if (D_00DB1818[arg0] == 255) {
    } else {
        local_8a = D_0090AFE8[D_00DB1818[arg0]];
        local_4i = D_00DABA81[arg0].f13 - arg1;
        if (local_4i < 0) {
            D_00DABA81[arg0].f13 = 0;
        } else {
            D_00DABA81[arg0].f13 = local_4i;
        }
        D_00DB1374[local_8a].f30 = D_00DABA81[arg0].f13;
    }
}

/* @draft 0x006C1D7F ff7 func_006C1D7F */
void func_006C1D7F(int arg0, s16 arg1)
{
    int local_4i;

    if (D_00DB1818[arg0] == 255) {
    } else {
        local_4i = D_0090AFE8[D_00DB1818[arg0]];
        D_00DABA81[arg0].f13 += arg1;
        if (D_00DABA81[arg0].f13 > D_00DABA81[arg0].f15) {
            D_00DABA81[arg0].f13 = D_00DABA81[arg0].f15;
        }
        D_00DB1374[local_4i].f30 = D_00DABA81[arg0].f13;
    }
}

/* @draft 0x006C1E3C ff7 func_006C1E3C */
int func_006C1E3C(u32 arg0)
{
    int local_4i;

    if (arg0 > D_00DB1E9C) {
        local_4i = D_00DB1E9C;
        D_00DB1E9C = 0;
        return local_4i;
    }
    D_00DB1E9C -= arg0;
    return arg0;
}

/* @draft 0x006C1E79 ff7 func_006C1E79 */
void func_006C1E79(int arg0)
{
    if (D_00DB1E9C + arg0 < D_00DB1E9C) {
        D_00DB1E9C = -1;
    } else {
        D_00DB1E9C += arg0;
    }
}

/* @draft 0x006C1EA9 ff7 func_006C1EA9 */
int func_006C1EA9(void)
{
    return D_00DB1E9C;
}

/* @draft 0x006C1EB3 ff7 func_006C1EB3 */
int func_006C1EB3(int arg0)
{
    return D_0090C2B0[D_0090C2B8[D_00DAF546[arg0 & 0xff].f0F & 0xf]];
}

/* @draft 0x006C1EDE ff7 func_006C1EDE */
void func_006C1EDE(void)
{
    func_006F96D7();
    D_00DB270C = 0;
}

/* @draft 0x006C1EF2 ff7 func_006C1EF2 */
void func_006C1EF2(int arg0)
{
    func_0070FDC2(arg0);
}

/* @draft 0x006C1F03 ff7 func_006C1F03 */
void func_006C1F03(int arg0)
{
    func_006F80A4(arg0);
}

/* @draft 0x006C1F14 ff7 func_006C1F14 */
void func_006C1F14(int arg0)
{
    func_00716155(arg0);
}

/* @draft 0x006C1F25 ff7 func_006C1F25 */
int func_006C1F25(void)
{
    int local_4i;

    local_4i = func_00718553();
    return local_4i;
}

/* @draft 0x006C1F38 ff7 func_006C1F38 */
void func_006C1F38(void)
{
    func_006F616A();
}

/* @draft 0x006C1F42 ff7 func_006C1F42 */
void func_006C1F42(void)
{
    func_0070DB21();
}

/* @draft 0x006C1F4C ff7 func_006C1F4C */
void func_006C1F4C(void)
{
    func_0070DEF2();
}

/* @draft 0x006C1F56 ff7 func_006C1F56 */
void func_006C1F56(int arg0)
{
    func_0070E076(arg0);
}

/* @draft 0x006C1F67 ff7 func_006C1F67 */
void func_006C1F67(int arg0)
{
    func_0070E2CC(arg0);
}

/* @draft 0x006C1F78 ff7 func_006C1F78 */
void func_006C1F78(int arg0)
{
    func_0070E196(arg0);
}

/* @draft 0x006C1F89 ff7 func_006C1F89 */
void func_006C1F89(void)
{
}

/* @draft 0x006C1F8E ff7 func_006C1F8E */
void func_006C1F8E(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        if (D_00DB23C6 & 1 << D_0090C318[local_4i]) {
            D_00DB2088[local_4i] = D_00DB1374[D_0090C318[local_4i]].f01;
        }
    }
}

/* @draft 0x006C1FF3 ff7 func_006C1FF3 */
void func_006C1FF3(void)
{
    func_006F467E();
}

/* @draft 0x006C1FFD ff7 func_006C1FFD */
void func_006C1FFD(int arg0)
{
    func_006F46FA(arg0);
}

/* @draft 0x006C200E ff7 func_006C200E */
void func_006C200E(int arg0)
{
    func_006F4A9A(arg0);
}

/* @draft 0x006C201F ff7 func_006C201F */
s16 func_006C201F(u16 arg0)
{
    int local_10i;
    int local_Cd;
    s16 local_8e;
    int local_4i;

    local_10i = arg0 & 0x1ff;
    local_Cd = arg0 >> 9;
    local_8e = 0xffff;
    for (local_4i = 0; local_4i < 320; local_4i++) {
        if (D_00DB181C[local_4i] != 0xffff && local_10i == (D_00DB181C[local_4i] & 0x1ff)) {
            if (local_Cd < D_00DB181C[local_4i] >> 9) {
                local_8e = arg0 | local_Cd * 512;
                D_00DB181C[local_4i] = ((D_00DB181C[local_4i] >> 9) - local_Cd) * 512 | local_10i;
            } else {
                local_8e = D_00DB181C[local_4i];
                D_00DB181C[local_4i] = 0xffff;
            }
            return local_8e;
        }
    }
    return local_8e;
}

/* @draft 0x006C2117 ff7 func_006C2117 */
u16 func_006C2117(u16 arg0)
{
    int local_14i;
    int unused_10;
    int local_Cf;
    s16 local_8f;
    int local_4i;

    local_14i = arg0 & 0x1ff;
    local_Cf = arg0 >> 9;
    local_8f = 0xffff;
    for (local_4i = 0; local_4i < 320; local_4i++) {
        if (D_00DB181C[local_4i] != 0xffff && local_14i == (D_00DB181C[local_4i] & 0x1ff)) {
            local_8f = D_00DB181C[local_4i];
            return local_8f;
        }
    }
    return local_8f;
}

/* @draft 0x006C21A8 ff7 func_006C21A8 */
void func_006C21A8(void)
{
    func_0073B9CA(415);
}

/* @draft 0x006C21BA ff7 func_006C21BA */
void func_006C21BA(u16 arg0)
{
    int local_10i;
    int unused_Ch;
    int local_8e;
    int local_4i;

    local_10i = arg0 & 0x1ff;
    local_8e = arg0 >> 9;
    for (local_4i = 0; local_4i < 320; local_4i++) {
        if (D_00DB181C[local_4i] != 0xffff && local_10i == (D_00DB181C[local_4i] & 0x1ff)) {
            local_8e += D_00DB181C[local_4i] >> 9;
            if (local_8e > 99) {
                local_8e = 99;
            }
            D_00DB181C[local_4i] = local_8e * 512 | local_10i;
            return;
        }
    }
    for (local_4i = 0; local_4i < 320; local_4i++) {
        if (D_00DB181C[local_4i] == 0xffff) {
            D_00DB181C[local_4i] = arg0;
            break;
        }
    }
}

/* @draft 0x006C22AA ff7 func_006C22AA */
int func_006C22AA(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (D_00DB1A9C[local_4i] == -1) {
            D_00DB1A9C[local_4i] = arg0;
            if (func_006C1EB3(arg0 & 0xff) == 10) {
                D_00DB1F0F |= 1;
            }
            if ((arg0 & 0xff) == 44) {
                D_00DB1F0F |= 2;
            }
            return -1;
        }
    }
    return arg0;
}

/* @draft 0x006C2333 ff7 func_006C2333 */
void func_006C2333(void)
{
    D_00DB2730 = 0;
}

/* @draft 0x006C233F ff7 func_006C233F */
void func_006C233F(int arg0)
{
    u8 local_Cb;
    int local_8;
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (D_00DB1A9C[local_4i] == -1) {
            D_00DB1A9C[local_4i] = arg0;
            if (func_006C1EB3(arg0 & 0xff) == 10) {
                D_00DB1F0F |= 1;
            }
            if ((arg0 & 0xff) == 44) {
                D_00DB1F0F |= 2;
            }
            func_006C2489(arg0 & 0xff);
            return;
        }
    }
    local_8 = -1;
    local_Cb = 255;
    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (D_0090C158[D_00DB1A9C[local_4i] & 0xff] < local_Cb) {
            local_Cb = D_0090C158[D_00DB1A9C[local_4i] & 0xff];
            local_8 = D_00DB1A9C[local_4i];
        }
    }
    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (D_00DB1A9C[local_4i] == local_8) {
            D_00DB1A9C[local_4i] = arg0;
            break;
        }
    }
}

/* @draft 0x006C2489 ff7 func_006C2489 */
void func_006C2489(int arg0)
{
    D_00DB2810[D_00DB2730] = arg0;
    D_00DB2730++;
}

/* @draft 0x006C24AD ff7 func_006C24AD */
int func_006C24AD(int arg0, int arg1)
{
    return 0;
}

/* @draft 0x006C24B4 ff7 func_006C24B4 */
int func_006C24B4(int arg0, int arg1)
{
    return 0;
}

/* @draft 0x006C24BB ff7 func_006C24BB */
void func_006C24BB(void)
{
    u8 local_2228l;
    int local_2224i;
    int local_2220e;
    int unused_221C[2183];

    for (local_2224i = 0; local_2224i < 9; local_2224i++) {
        if (D_00DB2608[local_2224i]) {
            func_00670A45((int *)((int)&D_00DB2608[0] + local_2224i * 4));
        }
    }
    for (local_2220e = 0; local_2220e < 3; local_2220e++) {
        local_2228l = D_00DB1818[local_2220e];
        if (local_2228l == 255) {
            continue;
        }
        func_006BB61B(local_2220e);
        func_005CB23C(local_2220e);
        func_005CB097();
        func_006B7C7A(local_2228l, local_2220e);
    }
}

/* @draft 0x006C25A8 ff7 func_006C25A8 */
void func_006C25A8(void)
{
    u8 local_14g;
    int local_10;
    int unused_Cp[3];

    for (local_10 = 0; local_10 < 3; local_10++) {
        local_14g = D_00DB1818[local_10];
        if (local_14g == 255) {
            continue;
        }
        func_006BB61B(local_10);
        func_005CB23C(local_10);
        func_005CB097();
    }
}

/* @draft 0x006C2606 ff7 func_006C2606 */
void func_006C2606(void)
{
    int unused_Cj;
    int local_8;
    int unused_4m;

    D_00DB270C = 0;
    func_006C1EDE();
    func_006C25A8();
    D_00DB23F8 = 128;
    D_00DB23F9 = 128;
    D_00DB240C = 128;
    D_00DB23FA = 65;
    for (local_8 = 0; local_8 < 16; local_8++) {
        D_00DB23FC[local_8] = local_8;
    }
}

/* @draft 0x006C2668 ff7 func_006C2668 */
void func_006C2668(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00DB1818[local_4i] != 255 && D_00DB1374[D_0090AFE8[D_00DB1818[local_4i]]].f1E + 288 == 315) {
            func_006C1C2A(local_4i, 3);
            if (D_00DABA81[local_4i].f0F != D_00DABA81[local_4i].f11) {
                D_00DABA81[local_4i].f0F &= 0xfffe;
                D_00DB1374[D_00DB1818[local_4i]].f2C &= 0xfffe;
            }
        }
    }
}

/* @draft 0x006C2762 ff7 func_006C2762 */
void func_006C2762(void)
{
    int local_10g;
    int local_Cg;
    int unused_8l[2];

    for (local_Cg = 0; local_Cg < 9; local_Cg++) {
        if (D_00DB2608[local_Cg]) {
            func_00670A45((int *)((int)&D_00DB2608[0] + local_Cg * 4));
        }
    }
    for (local_Cg = 0; local_Cg < 3; local_Cg++) {
        local_10g = D_00DB1818[local_Cg];
        if (local_10g == 255) {
            continue;
        }
    }
}

/* @draft 0x006C27D9 ff7 func_006C27D9 */
void func_006C27D9(void)
{
}

/* @draft 0x006C27DE ff7 func_006C27DE */
void func_006C27DE(void)
{
}

/* @draft 0x006C27E3 ff7 func_006C27E3 */
void func_006C27E3(S_0040AA70_m8 *arg0)
{
    int local_DCb;
    int local_D8n;
    int local_D4l;
    int local_D0h;
    int local_CCj;
    int unused_C8n[50];

    if (D_00DB28C0) {
        func_006C3ADA((int)arg0);
    }
    if (D_00DB28B4) {
        D_00DB28C0 = 0;
    } else {
        D_00DB28C0 = 1;
    }
    func_0065FE40((int)D_00DB26F8);
    local_DCb = 1;
    if (!D_00DB1318) {
        func_0041A18E(0);
    }
    func_0068DF39((S_0068DF39_8 *)arg0->f300);
    func_00670912(arg0->f910);
    local_D0h = 0;
    local_D4l = 0;
    local_D8n = 0;
    local_CCj = 0x3f800000;
    func_0066022C((int)&local_D8n, arg0);
    func_0066011A(D_00DB26F0, 1, 0, arg0);
    if (func_00660990(0, arg0)) {
        if (D_00DB28B4) {
            func_006C3DBC(0);
        } else {
            func_006C3DBC(1);
        }
        func_006C3C43();
        func_006C2B93();
        if (1 && D_00DB28B4) {
            D_00DB28C0 = 1;
            D_00DB28B4 = 0;
            func_006C3DBC(1);
            arg0->f40 += 1.0;
            func_0068DF39((S_0068DF39_8 *)arg0->f300);
            func_00670912(arg0->f910);
            func_0065FE40((int)D_00DB26F8);
            if (!D_00DB1318) {
                func_0041A18E(0);
            }
            func_006C3C43();
            func_006C2B93();
        }
        func_006609BB(arg0);
    }
    func_006847EB(arg0->f794);
    if (D_00DB28DC) {
        if (D_00DB28E0) {
            D_00CB108C = D_0099C41C;
            D_00DB28E0 = 0;
            func_006C3351();
        } else {
            switch (D_00CB108C) {
            case 20:
                D_00CB2434 = 20;
                if (D_00DB28C8) {
                    D_00CB108C = 22;
                    D_00DB28C8 = 0;
                } else {
                    D_00CB108C = 21;
                }
                break;
            case 5:
                func_0061C4E7();
                D_00CB245E = 2;
                D_00CB2434 = 5;
                D_00DB28E0 = 0;
                D_00CB108C = 1;
                switch (D_00CB2439) {
                case 6:
                case 7:
                    func_006B80DB();
                }
                func_006C3351();
                break;
            case 3:
                func_006C3351();
            }
        }
        D_00DB28DC = 0;
        func_00666807((S_00666807_8 *)D_00DB2848, arg0);
        if (D_00DF5BD4) {
            D_00DB2850 = (int)func_00741CB5;
            D_00DB285C = (int)func_00741C40;
            D_00DB2860 = (int)func_00741C45;
            D_00DB2858 = (int)func_00742009;
            D_00DB2854 = (int)func_00741F37;
            func_006667B2((int)D_00DB2848, arg0);
        } else {
            D_00DB2850 = (int)func_00408EE6;
            D_00DB285C = (int)func_00409D31;
            D_00DB2860 = (int)func_00409D79;
            D_00DB2858 = (int)func_00409026;
            D_00DB2854 = (int)func_00409007;
            func_006667B2((int)D_00DB2848, arg0);
        }
    }
    func_0065FE40((int)D_00DB2728);
    func_0065FE70((int)D_00DB2728, (int)D_00DB26F8, (int)D_00DB2840);
    D_00DB2920 = func_0065FEFD((S_0065FEFD_8 *)D_00DB2840);
    func_0073ACD3();
}

/* @draft 0x006C2B93 ff7 func_006C2B93 */
void func_006C2B93(void)
{
    S_0040AA70_m8 *local_4i;

    if (!func_006C3DB2()) {
    } else {
        local_4i = func_00675C8B();
        func_00660965(0, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066093A((int)D_00DB25E4, local_4i);
        func_0066E00A(D_00DB25D8, local_4i);
        if (D_00DB28F4 != 1) {
            func_0066E00A(D_00DB25B0, local_4i);
            func_0066E00A(D_00DB25B8, local_4i);
            func_0066E00A(D_00DB25C0, local_4i);
            func_0066E00A(D_00DB25B4, local_4i);
            func_0066E00A(D_00DB25BC, local_4i);
            func_0066E00A(D_00DB25F4, local_4i);
            func_0066E00A(D_00DB25F8, local_4i);
        } else {
            func_0066E00A(D_00DB2634, local_4i);
            func_0066E00A(D_00DB25C0, local_4i);
            func_0066E00A(D_00DB2630, local_4i);
        }
        if (D_00DB28D4 == 9 || D_00DB28CC) {
            func_0066E00A((S_00428FFC_mC *)D_00DB2608[0], local_4i);
            func_0066E00A(D_00DB260C, local_4i);
            func_0066E00A(D_00DB2610, local_4i);
            func_0066E00A(D_00DB2614, local_4i);
            func_0066E00A(D_00DB2618, local_4i);
            func_0066E00A(D_00DB261C, local_4i);
            func_0066E00A(D_00DB2620, local_4i);
            func_0066E00A(D_00DB2624, local_4i);
            func_0066E00A(D_00DB2628, local_4i);
        } else {
            func_0066E00A((S_00428FFC_mC *)D_00DB25FC[0], local_4i);
            func_0066E00A(D_00DB2600, local_4i);
            func_0066E00A(D_00DB2604, local_4i);
        }
        if (D_00CB108C == 20) {
            func_0066070A(2, 1, local_4i);
            func_0066E00A(D_00DB262C, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB262C);
        }
        func_00660965(1, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066E00A(D_00DB25E8, local_4i);
        func_0066E00A(D_00DB25DC, local_4i);
        func_0066E00A(D_00DB25E0, local_4i);
        if (D_00DB28F4 != 1) {
            func_0066E00A(D_00DB25C4, local_4i);
            func_0066E00A(D_00DB25C8, local_4i);
            func_0066E00A(D_00DB25D0, local_4i);
            func_0066E00A(D_00DB25CC, local_4i);
            func_0066E00A(D_00DB25D4, local_4i);
        } else {
            func_0066E00A(D_00DB2638, local_4i);
            func_0066E00A(D_00DB263C, local_4i);
        }
        func_0066070A(9, 1, local_4i);
        func_0066E00A(D_00DB25F0, local_4i);
        func_0066014A(D_00DB2644, D_00DB2648, D_00DB264C, D_00DB2650, local_4i);
    }
}

/* @draft 0x006C2F20 ff7 func_006C2F20 */
void func_006C2F20(u8 *arg0, s8 *arg1)
{
    int local_4i;

    local_4i = 0;
    while (arg1[local_4i]) {
        arg0[local_4i] = *(u8 *)((char *)arg1 + local_4i) - 32;
        local_4i++;
    }
    arg0[local_4i] = 255;
}

/* @draft 0x006C2F65 ff7 func_006C2F65 */
void func_006C2F65(void)
{
    int local_34i[5];
    int local_20e[5];
    S_0040AA70_m8 *local_Ch;
    int unused_8l[2];

    local_Ch = func_00675C8B();
    D_00DB1EA0 += !((int)local_Ch->f28 % 60);
    if (D_00DB28F4 != 1) {
        func_006EF8F4(320, 0, D_00DB273C[0].f00, 2, 7, 0);
        func_006EF8F4(360, 0, D_00DB2874, 10, 7, 0);
        func_006EF8F4(600, 0, D_00DB28B0, 2, 6, 0);
    } else {
        func_006F3116(160, 0, D_00DB273C[0].f00, 2, 7, 0);
        func_006F3116(180, 0, D_00DB2874, 10, 7, 0);
        func_006F3116(300, 0, D_00DB28B0, 2, 6, 0);
    }
    if (D_00DB28F4 != 1) {
        _itoa(D_00DB2880, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006EBCC3(0, 240, (char *)(int)local_20e, 0, 0);
        _itoa(D_00DB280C, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006EBCC3(0, 270, (char *)(int)local_20e, 0, 0);
        _itoa(D_0090C1C4, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006EBCC3(0, 130, (char *)(int)local_20e, 0, 0);
        _itoa(D_00DB287C, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006EBCC3(0, 190, (char *)(int)local_20e, 0, 0);
        _itoa(D_00DB2714, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006EBCC3(0, 310, (char *)(int)local_20e, 0, 0);
        func_006EF8F4(0, 0, (int)(local_Ch->f48 + 0.5), 2, 7, 0);
    } else {
        _itoa(D_00DB2880, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006F0CEA(0, 120, (char *)(int)local_20e, 0, 0);
        _itoa(D_00DB280C, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006F0CEA(0, 135, (char *)(int)local_20e, 0, 0);
        _itoa(D_0090C1C4, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006F0CEA(0, 65, (char *)(int)local_20e, 0, 0);
        _itoa(D_00DB287C, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006F0CEA(0, 95, (char *)(int)local_20e, 0, 0);
        _itoa(D_00DB2714, (int)local_34i, 10);
        func_006C2F20((u8 *)(int)local_20e, (s8 *)(int)local_34i);
        func_006F0CEA(0, 155, (char *)(int)local_20e, 0, 0);
        func_006F3116(0, 0, (int)(local_Ch->f48 + 0.5), 2, 7, 0);
    }
}

/* @draft 0x006C32FA ff7 func_006C32FA */
void func_006C32FA(void)
{
    u8 local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        local_8a = D_00DB1818[local_4i];
        if (local_8a == 255) {
            continue;
        }
        func_006B7C7A(local_8a, local_4i);
    }
}

/* @draft 0x006C3351 ff7 func_006C3351 */
void func_006C3351(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00DB25FC[local_4i]) {
            func_00670A45((int *)((int)&D_00DB25FC[0] + local_4i * 4));
        }
    }
}

/* @draft 0x006C3393 ff7 func_006C3393 */
void func_006C3393(void)
{
    int local_4i;

    if (func_00404D80() == 2) {
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25F4);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25F8);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25B0);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25B4);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25B8);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25BC);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25C4);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25C8);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25CC);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25D0);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25D4);
    } else {
        func_0066DFF5((S_0066EFC8_8 *)D_00DB2630);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB2634);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB2638);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB263C);
    }
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25E0);
    func_006710B8(D_00DB25E4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25E8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25EC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25F0);
    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00DB25FC[local_4i]) {
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25FC[local_4i]);
        }
    }
    for (local_4i = 0; local_4i < 9; local_4i++) {
        if (D_00DB2608[local_4i]) {
            func_0066DFF5((S_0066EFC8_8 *)D_00DB2608[local_4i]);
        }
    }
}

/* @draft 0x006C3570 ff7 func_006C3570 */
void func_006C3570(S_006C3570_8 *arg0)
{
    int local_4i;

    func_006648F0("START OF MENU SYSTEM!!!\n");
    func_0073DE0B(127, 5);
    D_00DB28C4 = 1;
    func_006B7628(1);
    if (D_00CB1ED8 == 4) {
        func_006C32FA();
    } else {
        switch (D_00CB108C) {
        case 5:
            switch (D_00CB2439) {
            case 9:
                func_006C32FA();
            }
            break;
        case 3:
            func_006C32FA();
        }
    }
    D_00DB28A8 = arg0->f30 / D_0090C150;
    local_4i = func_00404D80();
    if (!local_4i) {
        D_00DB2644 = 0;
        D_00DB2648 = 0;
        D_00DB264C = 320;
        D_00DB2650 = 240;
        D_00DB28F4 = 1;
    } else if (local_4i == 1) {
        D_00DB2644 = 160;
        D_00DB2648 = 120;
        D_00DB264C = 320;
        D_00DB2650 = 240;
        D_00DB28F4 = 1;
    } else {
        D_00DB2644 = 0;
        D_00DB2648 = 0;
        D_00DB264C = 640;
        D_00DB2650 = 480;
        D_00DB28F4 = 0;
    }
    switch (D_00CB108C) {
    case 20:
        D_00DB26F0 = 1;
        break;
    case 5:
        switch ((u32)D_00CB2439) {
        case 7:
            func_006F8245();
        case 6:
            D_00DB26F0 = 0;
            break;
        case 8:
        case 14:
            D_00DB26F0 = 1;
        }
    }
    func_006C3DC9(1);
    func_006C3DBC(1);
    D_00DB28B4 = 0;
    D_00DB28C0 = 0;
    D_00DB28D8 = 0;
    D_00DB28CC = D_00DB28D8;
}

/* @draft 0x006C3773 ff7 func_006C3773 */
void func_006C3773(void)
{
    if (!D_00DF5BD4) {
        if (D_00CB2434 == 20 || D_00CB108C == 20) {
            if (D_00DB262C) {
                func_00670A45((int *)&D_00DB262C);
            }
            if (D_00CB108C == 20) {
                func_007170EF();
            }
        } else if (D_00CB108C == 5 && (D_00CB2439 == 14 || D_00DB28D4 == 10)) {
            func_007170EF();
        }
    }
    func_006C3393();
    func_006B7628(0);
    D_00DB28C4 = 0;
    func_006648F0("END OF MENU SYSTEM!!!\n");
}

/* @draft 0x006C380E ff7 func_006C380E */
void func_006C380E(u8 arg0, int arg1)
{
    S_006C380E_m14 *local_14i;
    S_006C380E_m10 *local_10d;
    S_006C380E_mC *local_Cf;
    S_006C380E_m8 *local_8f;
    int local_4i[1];

    if (D_00DB28B4) {
    } else {
        *(u8 *)local_4i = 0;
        *(u8 *)((char *)local_4i + 1) = local_4i[0];
        *(u8 *)((char *)local_4i + 2) = *(u8 *)((char *)local_4i + 1);
        *(u8 *)((char *)local_4i + 3) = arg0;
        if (func_0066DC3B(1, D_00DB25F0)) {
            local_8f = (S_006C380E_m8 *)D_00DB25F0->f70;
            local_8f->f00 = (float)D_00DB2644 + 0.0f;
            local_8f->f04 = (float)D_00DB2648 + 0.0f;
            local_8f->f08 = arg1;
            local_8f->f0C = 0x3f800000;
            local_8f->f10 = local_4i[0];
            local_8f->f14 = -0x1000000;
            local_Cf = (S_006C380E_mC *)((int)D_00DB25F0->f70 + 32);
            local_Cf->f00 = (float)D_00DB2644 + 0.0f;
            local_Cf->f04 = (float)D_00DB2648 + 0.0f + (float)D_00DB2650;
            local_Cf->f08 = arg1;
            local_Cf->f0C = 0x3f800000;
            local_Cf->f10 = local_4i[0];
            local_Cf->f14 = -0x1000000;
            local_10d = (S_006C380E_m10 *)((int)D_00DB25F0->f70 + 64);
            local_10d->f00 = (float)D_00DB2644 + 0.0f + (float)D_00DB264C;
            local_10d->f04 = (float)D_00DB2648 + 0.0f;
            local_10d->f08 = arg1;
            local_10d->f0C = 0x3f800000;
            local_10d->f10 = local_4i[0];
            local_10d->f14 = -0x1000000;
            local_14i = (S_006C380E_m14 *)((int)D_00DB25F0->f70 + 96);
            local_14i->f00 = (float)D_00DB2644 + 0.0f + (float)D_00DB264C;
            local_14i->f04 = (float)D_00DB2648 + 0.0f + (float)D_00DB2650;
            local_14i->f08 = arg1;
            local_14i->f0C = 0x3f800000;
            local_14i->f10 = local_4i[0];
            local_14i->f14 = -0x1000000;
        }
    }
}

/* @draft 0x006C39C8 ff7 func_006C39C8 */
void func_006C39C8(int arg0)
{
    D_00DB26F0 = arg0;
}

/* @draft 0x006C39D5 ff7 func_006C39D5 */
void func_006C39D5(void)
{
    int local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00660965(0, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A((S_00428FFC_mC *)D_00DB2608[0], local_4i);
    func_0066E00A(D_00DB260C, local_4i);
    func_0066E00A(D_00DB2610, local_4i);
    func_0066E00A(D_00DB2614, local_4i);
    func_0066E00A(D_00DB2618, local_4i);
    func_0066E00A(D_00DB261C, local_4i);
    func_0066E00A(D_00DB2620, local_4i);
    func_0066E00A(D_00DB2624, local_4i);
    func_0066E00A(D_00DB2628, local_4i);
    for (local_8a = 0; local_8a < 9; local_8a++) {
        func_0066DFF5((S_0066EFC8_8 *)D_00DB2608[local_8a]);
    }
}

/* @draft 0x006C3ADA ff7 func_006C3ADA */
void func_006C3ADA(int arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    func_0065FE40((int)D_00DB2728);
    func_0065FE70((int)D_00DB2728, (int)D_00DB26F8, (int)local_10e);
    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e) - 274088.3;
    if (!D_00DB28B4) {
        if (local_8i[0] <= D_00DB28A8) {
            while (local_8i[0] < D_00DB28A8) {
                func_0065FE40((int)D_00DB2728);
                func_0065FE70((int)D_00DB2728, (int)D_00DB26F8, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_00DB28B4 = 0;
            *(int *)&D_00DB28B8 = 0;
            D_00DB28BC = 0;
        } else {
            D_00DB28B8 = local_8i[0] - D_00DB28A8;
            if (func_006C3DD6()) {
                D_00DB28B4 = 1;
            } else {
                D_00DB28B4 = 0;
            }
        }
    } else {
        while (D_00DB28A8 - D_00DB28B8 > local_8i[0]) {
            func_0065FE40((int)D_00DB2728);
            func_0065FE70((int)D_00DB2728, (int)D_00DB26F8, (int)local_10e);
            local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        }
        D_00DB28B4 = 0;
        *(int *)&D_00DB28B8 = 0;
        D_00DB28BC = 0;
    }
}

/* @draft 0x006C3C43 ff7 func_006C3C43 */
void func_006C3C43(void)
{
    switch (D_00CB1ED8) {
    case 0:
        break;
    case 4:
        func_006BF703();
    }
    switch (D_00CB108C) {
    case 20:
        D_00DB28C8 = 0;
        D_00DB28C8 = func_006C1F25();
        break;
    case 5:
        switch (D_00CB2439) {
        case 6:
            func_006C1EF2(D_00CB243A);
            break;
        case 7:
            func_006C1F03(D_00CB243A);
            break;
        case 8:
            func_006C1F14(D_00CB243A);
            break;
        case 9:
            if (D_00CB243A == 1) {
                func_006C172A(D_00CB1FA0);
            } else {
                func_006C172A(0);
            }
            break;
        case 14:
            func_006C1F38();
            break;
        case 18:
            func_006C1F78(D_00CB243A);
            D_00DB28DC = 1;
            break;
        case 19:
            func_006C1F67(D_00CB243A);
            D_00DB28DC = 1;
        }
        break;
    case 3:
        func_006C172A(0);
    }
}

/* @draft 0x006C3DB2 ff7 func_006C3DB2 */
int func_006C3DB2(void)
{
    return D_0090C14C;
}

/* @draft 0x006C3DBC ff7 func_006C3DBC */
void func_006C3DBC(int arg0)
{
    D_0090C14C = arg0;
}

/* @draft 0x006C3DC9 ff7 func_006C3DC9 */
void func_006C3DC9(int arg0)
{
    D_00DB28B0 = arg0;
}

/* @draft 0x006C3DD6 ff7 func_006C3DD6 */
int func_006C3DD6(void)
{
    return D_00DB28B0;
}
