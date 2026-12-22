#include "game.h"

/* @draft 0x0070FEE0 ff7 func_0070FEE0 */
int func_0070FEE0(int arg0)
{
    int local_8a;
    int local_4i;

    if (arg0 == 255) {
        return 0;
    }
    local_8a = 0;
    for (local_4i = local_8a; local_8a < 200; local_8a++) {
        if ((D_00DB1A9C[local_8a] & 0xff) == arg0) {
            local_4i++;
        }
    }
    return local_4i;
}

/* @draft 0x0070FF3A ff7 func_0070FF3A */
void func_0070FF3A(int arg0)
{
    D_00DB52FC = 1;
    D_00DC5D0C = arg0;
    D_00DC5D14 = D_00914AD8[arg0].f01;
    D_00DC5D10 = D_00914AD8[arg0].f00;
    D_00DC5D18 = 0;
}

/* @draft 0x0070FF7E ff7 func_0070FF7E */
void func_0070FF7E(void)
{
    func_006EB650(128);
    func_006EBCC3(D_00916E10 + 118 - func_006EB662((char *)(D_00DC5D10 * 20 + (int)")TEM")) / 2, 13, (char *)(D_00DC5D10 * 20 + (int)")TEM"), 7, 0);
    func_006DDEE0((P_00DC5CF8 *)&D_00916E10, 0.0f);
}

/* @draft 0x0070FFE7 ff7 func_0070FFE7 */
void func_0070FFE7(void)
{
    func_006EB650(128);
    func_006F0CEA(D_00916E18 + 59 - func_006F0718((char *)(D_00DC5D10 * 20 + (int)")TEM")) / 2, 7, (char *)(D_00DC5D10 * 20 + (int)")TEM"), 7, 0);
    func_006E3FDD((P_00DC5CF8 *)&D_00916E18, 0.0f);
}

/* @draft 0x00710050 ff7 func_00710050 */
void func_00710050(int arg0)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    u32 local_4i;

    for (local_14c = 0; local_14c < 3; local_14c++) {
        if (D_00DB1818[local_14c] == 255) {
            continue;
        }
        local_28k = D_00DB1818[local_14c];
        local_18e = local_28k % 3 * 189 + 23;
        local_1Cg = local_28k / 3 * 54 + 311;
        local_4i = arg0 & 0x7f;
        if (local_4i > 63) {
            local_4i = 63 - (local_4i - 64);
        }
        func_006ECB6A(local_18e, local_1Cg, 40, 51, local_4i * 4);
    }
    for (local_14c = 0; local_14c < 9; local_14c++) {
        if (!(D_00DB23C6 & 1 << local_14c)) {
            continue;
        }
        local_4i = local_14c % 3;
        local_20f = local_14c > 2;
        local_18e = local_14c % 3 * 189 + 23;
        local_1Cg = local_14c / 3 * 54 + 311;
        func_006DD026(local_18e, local_1Cg, 40, 51, local_14c, 0x3e4ccccd);
        local_10a = D_00DAFD18[D_00DB1374[local_14c].f1C].f04;
        local_Ci = local_10a;
        local_8h = D_00DAE2CA[D_00DB1374[local_14c].f1D].f00;
        local_24i = local_8h;
        local_28k = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
        switch (*(s16 *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 4)) {
        case 0:
            if (local_28k < 128) {
                continue;
            }
            if (local_28k < 256) {
                if (D_00DAFD18[local_28k - 128].f0E & 1 << local_14c) {
                    local_Ci = D_00DAFD18[local_28k - 128].f04;
                } else {
                    continue;
                }
            } else if (local_28k < 288) {
                if (D_00DAE2CA[local_28k - 256].f10 & 1 << local_14c) {
                    local_24i = D_00DAE2CA[local_28k - 256].f00;
                } else {
                    continue;
                }
            } else if (local_28k < 320) {
                continue;
            }
            break;
        case 1:
            continue;
        case 2:
            continue;
        }
        if (local_Ci > local_10a) {
            local_4i = 6;
        } else if (local_Ci < local_10a) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006EBCC3(local_18e + 48, local_1Cg + 30, D_009143BA, 5, 0x3e4ccccd);
        func_006EBCC3(local_18e + 48, local_1Cg + 4, D_009143B8, 5, 0x3e4ccccd);
        func_006EF8F4(local_18e + 80, local_1Cg + 9, local_10a, 3, 7, 0x3e4ccccd);
        func_006EBDCC(local_18e + 115, local_1Cg + 9, 218, 5, 0x3e4ccccd);
        func_006EF8F4(local_18e + 128, local_1Cg + 9, local_Ci, 3, local_4i, 0x3e4ccccd);
        if (local_24i > local_8h) {
            local_4i = 6;
        } else if (local_24i < local_8h) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006EF8F4(local_18e + 80, local_1Cg + 34, local_8h, 3, 7, 0x3e4ccccd);
        func_006EBDCC(local_18e + 115, local_1Cg + 34, 218, 5, 0x3e4ccccd);
        func_006EF8F4(local_18e + 128, local_1Cg + 34, local_24i, 3, local_4i, 0x3e4ccccd);
    }
}

/* @draft 0x00710481 ff7 func_00710481 */
void func_00710481(int arg0)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    u32 local_4i;

    for (local_14c = 0; local_14c < 3; local_14c++) {
        if (D_00DB1818[local_14c] == 255) {
            continue;
        }
        local_28k = D_00DB1818[local_14c];
        local_18e = local_28k % 3 * 96 + 12;
        local_1Cg = local_28k / 3 * 27 + 156;
        local_4i = arg0 & 0x7f;
        if (local_4i > 63) {
            local_4i = 63 - (local_4i - 64);
        }
        func_006F1BE4(local_18e, local_1Cg, 20, 26, local_4i * 4);
    }
    for (local_14c = 0; local_14c < 9; local_14c++) {
        if (!(D_00DB23C6 & 1 << local_14c)) {
            continue;
        }
        local_4i = local_14c % 3;
        local_20f = local_14c > 2;
        local_18e = local_14c % 3 * 96 + 12;
        local_1Cg = local_14c / 3 * 27 + 156;
        func_006E32AC(local_18e, local_1Cg, 20, 26, local_14c, 0x3e4ccccd);
        local_10a = D_00DAFD18[D_00DB1374[local_14c].f1C].f04;
        local_Ci = local_10a;
        local_8h = D_00DAE2CA[D_00DB1374[local_14c].f1D].f00;
        local_24i = local_8h;
        local_28k = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
        switch (*(s16 *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 4)) {
        case 0:
            if (local_28k < 128) {
                continue;
            }
            if (local_28k < 256) {
                if (D_00DAFD18[local_28k - 128].f0E & 1 << local_14c) {
                    local_Ci = D_00DAFD18[local_28k - 128].f04;
                } else {
                    continue;
                }
            } else if (local_28k < 288) {
                if (D_00DAE2CA[local_28k - 256].f10 & 1 << local_14c) {
                    local_24i = D_00DAE2CA[local_28k - 256].f00;
                } else {
                    continue;
                }
            } else if (local_28k < 320) {
                continue;
            }
            break;
        case 1:
            continue;
        case 2:
            continue;
        }
        if (local_Ci > local_10a) {
            local_4i = 6;
        } else if (local_Ci < local_10a) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006F0CEA(local_18e + 24, local_1Cg + 15, D_009143BA, 5, 0x3e4ccccd);
        func_006F0CEA(local_18e + 24, local_1Cg + 2, D_009143B8, 5, 0x3e4ccccd);
        func_006F3116(local_18e + 40, local_1Cg + 5, local_10a, 3, 7, 0x3e4ccccd);
        func_006F0DF3(local_18e + 58, local_1Cg + 5, 218, 5, 0x3e4ccccd);
        func_006F3116(local_18e + 64, local_1Cg + 5, local_Ci, 3, local_4i, 0x3e4ccccd);
        if (local_24i > local_8h) {
            local_4i = 6;
        } else if (local_24i < local_8h) {
            local_4i = 2;
        } else {
            local_4i = 7;
        }
        func_006F3116(local_18e + 40, local_1Cg + 17, local_8h, 3, 7, 0x3e4ccccd);
        func_006F0DF3(local_18e + 58, local_1Cg + 17, 218, 5, 0x3e4ccccd);
        func_006F3116(local_18e + 64, local_1Cg + 17, local_24i, 3, local_4i, 0x3e4ccccd);
    }
}

/* @draft 0x007108A6 ff7 func_007108A6 */
void func_007108A6(void)
{
    D_00DC5D08 = (u32 *)D_00916518;
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC8130, 0, 0, 3, 1, 0, 0, 3, 1, 0, 0, 1, 0, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)&D_00DC81A0, 0, 0, 2, 10, 0, 0, 2, 160, 0, 0, 2, 0, 0, 1);
    func_006EAEF0((S_006EAEF0_8 *)D_00DC81D8, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 0);
    if (D_00DB28F4 != 1) {
        D_00DC5CF8 = (P_00DC5CF8 *)D_00916D20;
    } else {
        D_00DC5CF8 = (P_00DC5CF8 *)D_00916D98;
    }
    func_006B7D53(0);
    D_00916D1C = 0;
}

/* @draft 0x00710969 ff7 func_00710969 */
int func_00710969(void)
{
    return 99 - func_00710985() - func_00710A33();
}

/* @draft 0x00710985 ff7 func_00710985 */
int func_00710985(void)
{
    s16 local_8a;
    int local_4i;

    *(int *)&local_8a = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
    switch (*(s16 *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 4)) {
    case 0:
        local_4i = func_006C2117(local_8a);
        if (local_4i == 0xffff) {
            local_4i = 0;
        } else {
            local_4i >>= 9;
        }
        break;
    case 1:
        local_4i = func_0070FEE0(*(int *)&local_8a & 0xff);
        break;
    case 2:
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x00710A33 ff7 func_00710A33 */
int func_00710A33(void)
{
    int local_14i;
    int local_10d;
    u32 local_Cf;
    u32 local_8f;
    int local_4i;

    local_10d = 0;
    local_14i = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
    for (local_8f = 0; local_8f < 9; local_8f++) {
        if (!(D_00DB23C6 & 1 << local_8f)) {
            continue;
        }
        switch (*(s16 *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 4)) {
        case 0:
            if (local_14i < 128) {
            } else if (local_14i < 256) {
                if (D_00DB1374[local_8f].f1C + 128 == local_14i) {
                    local_10d++;
                }
            } else if (local_14i < 288) {
                if (D_00DB1374[local_8f].f1D + 256 == local_14i) {
                    local_10d++;
                }
            } else if (local_14i < 320 && D_00DB1374[local_8f].f1E + 288 == local_14i) {
                local_10d++;
            }
            break;
        case 1:
            for (local_Cf = 0; local_Cf < 8; local_Cf++) {
                if ((*(int *)((char *)D_00DB1374 + local_8f * 132 + local_Cf * 4 + 64) & 0xff) == (local_14i & 0xff)) {
                    local_10d++;
                }
            }
            for (local_Cf = 0; local_Cf < 8; local_Cf++) {
                if ((*(int *)((char *)D_00DB1374 + local_8f * 132 + local_Cf * 4 + 96) & 0xff) == (local_14i & 0xff)) {
                    local_10d++;
                }
            }
            break;
        case 2:
            local_4i = 0;
        }
    }
    return local_10d;
}

/* @draft 0x00710C1E ff7 func_00710C1E */
int func_00710C1E(void)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    for (local_8a = 0; local_8a < 200; local_8a++) {
        if (D_00DB1A9C[local_8a] == -1) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* WHAT IT DOES: Draws the shop and handles its input, for one frame.
 * HOW: D_00916D1C is the step: 0 the row at the top, 1 what the shop sells, 2 and 3 the items and the
 *      materia to sell, 4 and 5 how many to buy or sell, 6 items or materia. The drawing stands there
 *      twice, for the 640 by 480 and the 320 by 240 screen. An item sells for half its price.
 * Entry: frame counter, for the blinking. Exit: 0. */
/* @implements 0x00710C63 ff7 func_00710C63 */
int func_00710C63(int arg0)
{
    int local_48i;
    int local_44j;
    int local_40h;
    int local_3Cl;
    int local_38e;
    int local_34g;
    int local_30d;
    int local_2Ch;
    int local_28b;
    int local_24c;
    int local_20p;
    int local_1Cd;
    int local_18n;
    int local_14o;
    s16 local_10l[4];
    int local_8i;
    S_006EBCC3_10 *local_4i;

    if (!D_00DC5D1C) {
        if (!func_00718D70(-10)) {
            D_00DC5D1C = 1;
        }
    } else {
        if (D_00DC5D1C == 2 && func_00718D70(10) == 255) {
            D_00DC5D1C = -1;
            D_00DB28CC = 0;
            D_00DC8360 = D_00DB28CC;
        }
    }
    D_00DC5CFC = (P_00DC5CFC *)D_00DC5D2C;
    D_00BF7FC0 = (S_005CD1E8_m4 *)D_00DC5D2C;
    if (D_00DB28F4 != 1) {
        func_0070FF7E();
        switch ((u32)D_00916D1C) {
        case 6:
            func_006E1578(D_00DC5CF8->f50 + D_00DC8280 * 67 + (-22), D_00DC5CF8->f52 + 17, 0);
            func_006EBCC3(D_00DC5CF8->f50 + 20, D_00DC5CF8->f52 + 13, ")TEM", 7, 0x3dcccccd);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 80), 0.1f);
            if (arg0 & 2) {
                func_006E1578(D_00DC5CF8->f38 + D_00DC8130 * 50 + (-32), D_00DC5CF8->f3A + 17, 0);
            }
            func_006EBCC3(D_00DC5CF8->f38 + 17, D_00DC5CF8->f3A + 13, "\"UY", 7, 0x3dcccccd);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 56), 0.1f);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 64), 0.2f);
            func_006EBCC3(20, 13, (char *)(D_00DC5D14 * 460 + (int)"7HAT"), 7, 0x3e4ccccd);
            break;
        case 0:
            func_006EBCC3(20, 13, (char *)(D_00DC5D14 * 460 + (int)D_00914740), 7, 0x3e4ccccd);
            func_006E1578(D_00DC5CF8->f38 + D_00DC8130 * 50 + (-32), D_00DC5CF8->f3A + 17, 0);
            func_006EBCC3(D_00DC5CF8->f38 + 17, D_00DC5CF8->f3A + 13, "\"UY", 7, 0x3dcccccd);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 56), 0.1f);
            break;
        case 3:
            local_20p = func_0070FEE0(D_00DB1A9C[D_00DC81DC + D_00DC81EC] & 0xff);
            local_3Cl = func_00715F69(D_00DB1A9C[D_00DC81DC + D_00DC81EC] & 0xff);
            func_006E1578(363, D_00DC81DC * 26 + 214, 0);
            func_006EBCC3(20, 13, (char *)(D_00DC5D14 * 460 + (int)"7HAT"), 7, 0);
            if (D_00DB1A9C[D_00DC81DC + D_00DC81EC] != -1) {
                func_006EBCC3(27, D_00DC5CF8->f62 + 13, (char *)func_004195AC(13, D_00DB1A9C[D_00DC81DC + D_00DC81EC] & 0xff, 0), 7, 0x3dcccccd);
            }
            D_00BF7FC4 = 1;
            func_005CCFE8(D_00DB1A9C[D_00DC81DC + D_00DC81EC]);
            func_007145D5(D_00DB1A9C[D_00DC81DC + D_00DC81EC], arg0);
            func_006F02EA(0, 197, 640, 277);
            local_38e = (D_00DC8208 != 0) + 10;
            for (local_1Cd = 0; local_1Cd < local_38e; local_1Cd++) {
                if (D_00DB1A9C[local_1Cd + D_00DC81EC] != -1) {
                    func_006EBCC3(447, local_1Cd * 26 + D_00DC81FC * 6 + 210, (char *)func_006BCCC6(D_00DB1A9C[local_1Cd + D_00DC81EC] & 0xff), 7, 0x3dcccccd);
                }
            }
            D_00DC5CE8 = 10;
            D_00DC5CEA = 200;
            D_00DC5CEC = D_00DC81EC;
            D_00DC5CEE = 618;
            D_00DC5CF0 = 197;
            D_00DC5CF2 = 17;
            D_00DC5CF4 = 277;
            func_006ED430((S_006ED430_8 *)&D_00DC5CE8, 0x3e99999a);
            for (local_1Cd = 0; local_1Cd < local_38e; local_1Cd++) {
                local_8i = func_006C1EB3(D_00DB1A9C[local_1Cd + D_00DC81EC] & 0xff);
                if (D_00DB1A9C[local_1Cd + D_00DC81EC] != -1) {
                    func_006EDDBB(403, local_1Cd * 26 + D_00DC81FC * 6 + 210, 128, 32, 16, 16, local_8i, 0, 0, 0x3dcccccd);
                }
            }
            func_006F0502();
            func_006EF8F4(D_00DC5CF8->f30 + 58, D_00DC5CF8->f32 - 9, func_00715EB9(D_00DB1A9C[D_00DC81DC + D_00DC81EC]) + D_00DB1E9C, 10, 7, 0);
            func_006EF8F4(207, D_00DC5CF8->f32 - 2, func_00715F1A(D_00DB1A9C[D_00DC81DC + D_00DC81EC]), 10, 7, 0);
            func_006EF8F4(207, D_00DC5CF8->f32 - 28, func_00715EB9(D_00DB1A9C[D_00DC81DC + D_00DC81EC]), 10, 7, 0);
            func_006EF8F4(D_00DC5CF8->f30 + 58, D_00DC5CF8->f32 + 24, D_00DB1E9C, 10, 7, 0);
            func_006EF8F4(58, D_00DC5CF8->f32 + 24, local_20p, 10, 7, 0);
            func_006EF8F4(230, D_00DC5CF8->f32 + 24, local_3Cl, 8, 7, 0);
            func_006EBCC3(D_00DC5CF8->f30 + 30, D_00DC5CF8->f32 + 19, D_009143D4, 5, 0);
            func_006EBCC3(30, D_00DC5CF8->f32 + 19, D_009143E8, 5, 0);
            func_006EBCC3(188, D_00DC5CF8->f32 + 19, D_009143FC, 5, 0);
            func_006EBCC3(D_00DC5CF8->f30 - 63, D_00DC5CF8->f32 - 13, "'IL", 5, 0);
            func_006EBCC3(30, D_00DC5CF8->f32 - 6, "0RICE", 5, 0);
            func_006EBCC3(30, D_00DC5CF8->f32 - 32, "0RICE", 5, 0);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 88), 0.0f);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 96), 0.1f);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 104), 0.2f);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 112), 0.3f);
            break;
        case 4:
            local_40h = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
            D_00DC5CF8->f4A = D_00DC5CF8->f12 + D_00DC816C * 34 + 13;
            func_006DDD61((S_006DDD61_8 *)(int)local_10l, D_00DC5CF8->f48 + D_00DC5CF8->f4C + (-400), D_00DC5CF8->f4A + D_00DC5CF8->f4E + (-6), 400, 103);
            func_006EF8F4(D_00DC5CF8->f48 + 67, D_00DC5CF8->f4A + 21, D_00DC5D24, 10, 7, 0);
            func_006EF8F4(D_00DC5CF8->f48 + 67, D_00DC5CF8->f4A + 49, D_00DC5D08[(local_40h & 0x1ff)] * D_00DC5D24, 10, 7, 0);
            func_006EBCC3(D_00DC5CF8->f48 + 10, D_00DC5CF8->f4A + 17, "(OW", 5, 0);
            func_006EBCC3(D_00DC5CF8->f48 + 10, D_00DC5CF8->f4A + 45, D_00914410, 5, 0);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 72), 0.0f);
            if (local_40h >= 128 && local_40h < 256) {
                local_14o = 1;
            } else if (local_40h >= 256 && local_40h < 288) {
                local_14o = 2;
            } else {
                local_14o = 0;
            }
            if (local_14o) {
                func_006EBCC3(local_10l[0] + 27, local_10l[1] + 19, (char *)func_004195AC(8, 40, 8), 5, 0);
                func_006EBCC3(local_10l[0] + 27, local_10l[1] + 51, (char *)func_004195AC(8, 41, 8), 5, 0);
                switch (local_14o) {
                case 1:
                    func_00715C3D(local_10l[0] + 153, local_10l[1] + 19, (u8 *)((local_40h - 128) * 44 + (int)&D_00DAFD18[0].f1C));
                    local_44j = D_00DAFD18[local_40h - 128].f06;
                    break;
                case 2:
                    func_00715C3D(local_10l[0] + 153, local_10l[1] + 19, (u8 *)((local_40h - 256) * 36 + (int)&D_00DAE2CA[0].f07));
                    local_44j = D_00DAE2CA[local_40h - 256].f0F;
                }
                switch (local_44j) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    local_44j = 4;
                }
                func_006EBCC3(local_10l[0] + 243 - func_006EB662((char *)((local_44j + 19) * 22 + (int)D_00914488)) / 2, local_10l[1] + 51, (char *)((local_44j + 19) * 22 + (int)D_00914488), 7, 0);
                func_006DDEE0((P_00DC5CF8 *)(int)local_10l, 0.01f);
            }
        case 1:
            local_20p = func_00710985();
            local_3Cl = func_00710A33();
            switch (D_00916D1C) {
            case 1:
                func_006EBCC3(20, 13, (char *)(D_00DC5D14 * 460 + (int)"7HAT"), 7, 0);
                break;
            case 4:
                func_006EBCC3(20, 13, (char *)(D_00DC5D14 * 460 + (int)"(OW"), 7, 0);
            }
            func_006EF8F4(D_00DC5CF8->f30 + 25, D_00DC5CF8->f32 + 47, D_00DB1E9C, 10, 7, 0x3dcccccd);
            func_006EF8F4(D_00DC5CF8->f30 + 25, D_00DC5CF8->f32 + 120, local_20p, 10, 7, 0x3dcccccd);
            func_006EF8F4(D_00DC5CF8->f30 + 25, D_00DC5CF8->f32 + 171, local_3Cl, 10, 7, 0x3dcccccd);
            func_006EBCC3(D_00DC5CF8->f30 + 30, D_00DC5CF8->f32 + 21, D_009143D4, 5, 0x3dcccccd);
            func_006EBCC3(D_00DC5CF8->f30 + 30, D_00DC5CF8->f32 + 94, D_009143E8, 5, 0x3dcccccd);
            func_006EBCC3(D_00DC5CF8->f30 + 30, D_00DC5CF8->f32 + 146, D_009143FC, 5, 0x3dcccccd);
            local_40h = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
            switch (*(s16 *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 4)) {
            case 0:
                func_006EBCC3(27, D_00DC5CF8->f0A + 13, (char *)func_004195AC(4, local_40h, 0), 7, 0);
                break;
            case 1:
                func_006EBCC3(27, D_00DC5CF8->f0A + 13, (char *)func_004195AC(13, local_40h & 0xff, 0), 7, 0);
            }
            func_006F02EA(D_00DC5CF8->f10, D_00DC5CF8->f12 + 9, D_00DC5CF8->f14, D_00DC5CF8->f16 - 15);
            local_38e = (D_00DC8198 != 0) + 5;
            for (local_34g = 0; local_34g < local_38e; local_34g++) {
                if (local_34g + D_00DC817C >= D_00914AD8[D_00DC5D0C].f02) {
                    break;
                }
                local_30d = D_00DC818C * 9 + D_00DC5CF8->f12 + local_34g * 36 + 17;
                local_40h = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (local_34g + D_00DC817C) * 8 + 8);
                switch (*(s16 *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (local_34g + D_00DC817C) * 8 + 4)) {
                case 0:
                    func_006EBCC3(73, local_30d, (char *)func_004195AC(4, local_40h, 8), 7, 0x3dcccccd);
                    func_007143A7(43, local_30d - 6, local_40h, 0, 0x3dcccccd);
                    func_006EF8F4(260, local_30d, D_00DC5D08[(local_40h & 0x1ff)], 10, 7, 0x3dcccccd);
                    break;
                case 1:
                    func_006EBCC3(67, local_30d, (char *)func_004195AC(13, local_40h & 0xff, 8), 7, 0);
                    local_8i = func_006C1EB3(local_40h & 0xff);
                    func_006EDDBB(43, local_30d, 128, 32, 16, 16, local_8i, 0, 0, 0x3dcccccd);
                    func_006EF8F4(260, local_30d, D_00DC5D08[(local_40h & 0xff) + 384], 10, 7, 0x3dcccccd);
                }
            }
            if (D_00914AD8[D_00DC5D0C].f02 > 5) {
                local_30d = D_00914AD8[D_00DC5D0C].f02 > 5 ? 5 : D_00914AD8[D_00DC5D0C].f02;
                D_00DC5CE8 = 5;
                D_00DC5CEA = D_00914AD8[D_00DC5D0C].f02;
                D_00DC5CEC = D_00DC817C;
                D_00DC5CEE = D_00DC5CF8->f10 + D_00DC5CF8->f14 + (-28);
                D_00DC5CF0 = D_00DC5CF8->f12 + 7;
                D_00DC5CF2 = 17;
                D_00DC5CF4 = D_00DC5CF8->f16 - 13;
                func_006ED430((S_006ED430_8 *)&D_00DC5CE8, 0x3dcccccd);
            }
            func_006F0502();
            if (D_00916D1C != 4) {
                func_006E1578(0, D_00DC5CF8->f12 + D_00DC816C * 36 + 24, 0x3dcccccd);
            } else if (arg0 & 2) {
                func_006E1578(0, D_00DC5CF8->f12 + D_00DC816C * 36 + 24, 0x3dcccccd);
            }
            func_00710050(arg0);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 8), 0.0f);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 24), 0.2f);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 48), 0.1f);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 16), 0.2f);
            break;
        case 5:
            if (!D_00DC81A0) {
                local_48i = D_00DC5D28 * 64 + 320;
            } else {
                local_48i = D_00DC5D28 * -64;
            }
            local_20p = D_00DB181C[D_00DC81A4 * 2 + D_00DC81A0 + D_00DC81B4 * 2] >> 9;
            local_3Cl = func_0071605D(D_00DB181C[D_00DC81A4 * 2 + D_00DC81A0 + D_00DC81B4 * 2] & 0x1ff);
            local_40h = D_00DB181C[D_00DC81A4 * 2 + D_00DC81A0 + D_00DC81B4 * 2] & 0x1ff;
            func_006EBCC3(20, 13, (char *)(D_00DC5D14 * 460 + (int)"(OW"), 7, 0x3c23d70a);
            func_006EBCC3(local_48i + 30, 124, "(OW", 5, 0x3c23d70a);
            func_006EBCC3(local_48i + 30, 150, D_00914410, 5, 0x3c23d70a);
            func_006EBCC3(local_48i + 30, 176, "'IL", 5, 0x3c23d70a);
            func_006EBCC3(local_48i + 110, 285, D_009143D4, 5, 0x3c23d70a);
            func_006EBCC3(local_48i + 110, 358, D_009143E8, 5, 0x3c23d70a);
            func_006EBCC3(local_48i + 110, 409, D_009143FC, 5, 0x3c23d70a);
            func_006EF8F4(local_48i + 138, 129, D_00DC5D24, 10, 7, 0x3c23d70a);
            func_006EF8F4(local_48i + 138, 154, (D_00DC5D08[(local_40h & 0x1ff)] >> 1) * D_00DC5D24, 10, 7, 0x3c23d70a);
            func_006EF8F4(local_48i + 138, 206, D_00DB1E9C + (D_00DC5D08[(local_40h & 0x1ff)] >> 1) * D_00DC5D24, 10, 7, 0x3c23d70a);
            func_006EF8F4(local_48i + 138, 315, D_00DB1E9C, 10, 7, 0x3c23d70a);
            func_006EF8F4(local_48i + 138, 388, local_20p, 10, 7, 0x3c23d70a);
            func_006EF8F4(local_48i + 138, 439, local_3Cl, 10, 7, 0x3c23d70a);
            func_006DDD61((S_006DDD61_8 *)(int)local_10l, local_48i, 96, 300, 384);
            func_006DDEE0((P_00DC5CF8 *)(int)local_10l, 0.01f);
            if (D_00DC5D28) {
                D_00DC5D28--;
            }
        case 2:
            if (D_00916D1C == 5) {
                if (arg0 & 2) {
                    func_006E1578(D_00DC81A0 * 277 + 5, D_00DC81A4 * 36 + 125, 0);
                }
            } else {
                func_006EBCC3(20, 13, (char *)(D_00DC5D14 * 460 + (int)"7HAT"), 7, 0);
                func_006E1578(D_00DC81A0 * 277 + 5, D_00DC81A4 * 36 + 125, 0);
            }
            local_40h = D_00DC81B4 * 2 + D_00DC81A0 + D_00DC81A4 * 2;
            if (D_00DB181C[local_40h] != 0xffff) {
                func_006EBCC3(27, 64, (char *)func_004195AC(4, D_00DB181C[local_40h] & 0x1ff, 0), 7, 0x3dcccccd);
            }
            D_00DC5CE8 = 10;
            D_00DC5CEA = 160;
            D_00DC5CEC = D_00DC81B4;
            D_00DC5CEE = 618;
            D_00DC5CF0 = 103;
            D_00DC5CF2 = 17;
            D_00DC5CF4 = 371;
            func_006ED430((S_006ED430_8 *)&D_00DC5CE8, 0x3dcccccd);
            func_006F02EA(0, 103, 640, 371);
            local_38e = (D_00DC81D0 != 0) + 10;
            for (local_2Ch = 0; local_2Ch < local_38e; local_2Ch++) {
                local_48i = D_00DC81B4 * 2 + local_2Ch * 2;
                for (local_28b = 0; local_28b < 2; local_28b++) {
                    if (D_00DB181C[local_48i + local_28b] != 0xffff) {
                        local_40h = D_00DB181C[local_48i + local_28b] & 0x1ff;
                        local_18n = func_006BB29D(local_40h);
                        local_8i = local_18n & 1 ? 0 : 7;
                        local_4i = func_004195AC(4, local_40h, 8);
                        func_006EBCC3(local_28b * 293 + 73, local_2Ch * 36 + D_00DC81C4 * 9 + 124, (char *)local_4i, local_8i, 0x3dcccccd);
                    }
                }
            }
            for (local_2Ch = 0; local_2Ch < local_38e; local_2Ch++) {
                local_48i = D_00DC81B4 * 2 + local_2Ch * 2;
                for (local_28b = 0; local_28b < 2; local_28b++) {
                    if (D_00DB181C[local_48i + local_28b] != 0xffff) {
                        local_40h = D_00DB181C[local_48i + local_28b] & 0x1ff;
                        local_24c = D_00DB181C[local_48i + local_28b] >> 9;
                        local_18n = func_006BB29D(local_40h);
                        local_8i = local_18n & 1 ? 0 : 7;
                        func_007143A7(local_28b * 293 + 43, local_2Ch * 36 + D_00DC81C4 * 9 + 116, local_40h, 0, 0x3dced917);
                        func_006EBDCC(local_28b * 293 + 242, local_2Ch * 36 + D_00DC81C4 * 9 + 129, 213, local_8i, 0x3dced917);
                        func_006EF8F4(local_28b * 294 + 244, local_2Ch * 36 + D_00DC81C4 * 9 + 127, local_24c, 3, local_8i, 0x3e4ccccd);
                    }
                }
            }
            func_006F0502();
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 8), 0.1f);
            func_006DDEE0((P_00DC5CF8 *)((int)D_00DC5CF8 + 64), 0.2f);
        }
        func_006DDEE0(D_00DC5CF8, 0.2f);
    } else {
        func_0070FFE7();
        switch ((u32)D_00916D1C) {
        case 6:
            func_006E6F3D(D_00DC5CF8->f50 + D_00DC8280 * 33 + (-11), D_00DC5CF8->f52 + 9, 0);
            func_006F0CEA(D_00DC5CF8->f50 + 10, D_00DC5CF8->f52 + 7, ")TEM", 7, 0x3dcccccd);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 80), 0.1f);
            if (arg0 & 2) {
                func_006E6F3D(D_00DC5CF8->f38 + D_00DC8130 * 25 + (-16), D_00DC5CF8->f3A + 9, 0);
            }
            func_006F0CEA(D_00DC5CF8->f38 + 9, D_00DC5CF8->f3A + 7, "\"UY", 7, 0x3dcccccd);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 56), 0.1f);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 64), 0.2f);
            func_006F0CEA(10, 7, (char *)(D_00DC5D14 * 460 + (int)"7HAT"), 7, 0x3e4ccccd);
            break;
        case 0:
            func_006F0CEA(10, 7, (char *)(D_00DC5D14 * 460 + (int)D_00914740), 7, 0x3e4ccccd);
            func_006E6F3D(D_00DC5CF8->f38 + D_00DC8130 * 25 + (-16), D_00DC5CF8->f3A + 9, 0);
            func_006F0CEA(D_00DC5CF8->f38 + 9, D_00DC5CF8->f3A + 7, "\"UY", 7, 0x3dcccccd);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 56), 0.1f);
            break;
        case 3:
            local_20p = func_0070FEE0(D_00DB1A9C[D_00DC81DC + D_00DC81EC] & 0xff);
            local_3Cl = func_00715F69(D_00DB1A9C[D_00DC81DC + D_00DC81EC] & 0xff);
            func_006E6F3D(182, D_00DC81DC * 13 + 107, 0);
            func_006F0CEA(10, 7, (char *)(D_00DC5D14 * 460 + (int)"7HAT"), 7, 0);
            if (D_00DB1A9C[D_00DC81DC + D_00DC81EC] != -1) {
                func_006F0CEA(14, D_00DC5CF8->f62 + 7, (char *)func_004195AC(13, D_00DB1A9C[D_00DC81DC + D_00DC81EC] & 0xff, 0), 7, 0x3dcccccd);
            }
            D_00BF7FC4 = 1;
            func_005CCFE8(D_00DB1A9C[D_00DC81DC + D_00DC81EC]);
            func_0071514C(D_00DB1A9C[D_00DC81DC + D_00DC81EC], arg0);
            func_006F3B5E(0, 99, 320, 139);
            local_38e = (D_00DC8208 != 0) + 10;
            for (local_1Cd = 0; local_1Cd < local_38e; local_1Cd++) {
                if (D_00DB1A9C[local_1Cd + D_00DC81EC] != -1) {
                    func_006F0CEA(224, local_1Cd * 13 + D_00DC81FC * 3 + 105, (char *)func_006BCCC6(D_00DB1A9C[local_1Cd + D_00DC81EC] & 0xff), 7, 0x3dcccccd);
                }
            }
            D_00DC5CE8 = 10;
            D_00DC5CEA = 200;
            D_00DC5CEC = D_00DC81EC;
            D_00DC5CEE = 309;
            D_00DC5CF0 = 99;
            D_00DC5CF2 = 9;
            D_00DC5CF4 = 139;
            func_006F2547((S_006F2547_8 *)&D_00DC5CE8, 0x3e99999a);
            for (local_1Cd = 0; local_1Cd < local_38e; local_1Cd++) {
                local_8i = func_006C1EB3(D_00DB1A9C[local_1Cd + D_00DC81EC] & 0xff);
                if (D_00DB1A9C[local_1Cd + D_00DC81EC] != -1) {
                    func_006F2F00(202, local_1Cd * 13 + D_00DC81FC * 3 + 105, 128, 32, 16, 16, local_8i, 0, 0, 0x3dcccccd);
                }
            }
            func_006F3CA6();
            func_006F3116(D_00DC5CF8->f30 + 29, D_00DC5CF8->f32 - 5, func_00715EB9(D_00DB1A9C[D_00DC81DC + D_00DC81EC]) + D_00DB1E9C, 10, 7, 0);
            func_006F3116(104, D_00DC5CF8->f32 - 1, func_00715F1A(D_00DB1A9C[D_00DC81DC + D_00DC81EC]), 10, 7, 0);
            func_006F3116(104, D_00DC5CF8->f32 - 14, func_00715EB9(D_00DB1A9C[D_00DC81DC + D_00DC81EC]), 10, 7, 0);
            func_006F3116(D_00DC5CF8->f30 + 29, D_00DC5CF8->f32 + 12, D_00DB1E9C, 10, 7, 0);
            func_006F3116(29, D_00DC5CF8->f32 + 12, local_20p, 10, 7, 0);
            func_006F3116(115, D_00DC5CF8->f32 + 12, local_3Cl, 8, 7, 0);
            func_006F0CEA(D_00DC5CF8->f30 + 15, D_00DC5CF8->f32 + 10, D_009143D4, 5, 0);
            func_006F0CEA(15, D_00DC5CF8->f32 + 10, D_009143E8, 5, 0);
            func_006F0CEA(94, D_00DC5CF8->f32 + 10, D_009143FC, 5, 0);
            func_006F0CEA(D_00DC5CF8->f30 - 32, D_00DC5CF8->f32 - 7, "'IL", 5, 0);
            func_006F0CEA(15, D_00DC5CF8->f32 - 3, "0RICE", 5, 0);
            func_006F0CEA(15, D_00DC5CF8->f32 - 16, "0RICE", 5, 0);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 88), 0.0f);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 96), 0.1f);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 104), 0.2f);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 112), 0.3f);
            break;
        case 4:
            local_40h = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
            D_00DC5CF8->f4A = D_00DC5CF8->f12 + D_00DC816C * 17 + 7;
            func_006DDD61((S_006DDD61_8 *)(int)local_10l, D_00DC5CF8->f48 + D_00DC5CF8->f4C + (-200), D_00DC5CF8->f4A + D_00DC5CF8->f4E + (-3), 200, 52);
            func_006F3116(D_00DC5CF8->f48 + 34, D_00DC5CF8->f4A + 11, D_00DC5D24, 10, 7, 0);
            func_006F3116(D_00DC5CF8->f48 + 34, D_00DC5CF8->f4A + 25, D_00DC5D08[(local_40h & 0x1ff)] * D_00DC5D24, 10, 7, 0);
            func_006F0CEA(D_00DC5CF8->f48 + 5, D_00DC5CF8->f4A + 9, "(OW", 5, 0);
            func_006F0CEA(D_00DC5CF8->f48 + 5, D_00DC5CF8->f4A + 23, D_00914410, 5, 0);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 72), 0.0f);
            if (local_40h >= 128 && local_40h < 256) {
                local_14o = 1;
            } else if (local_40h >= 256 && local_40h < 288) {
                local_14o = 2;
            } else {
                local_14o = 0;
            }
            if (local_14o) {
                func_006F0CEA(local_10l[0] + 14, local_10l[1] + 10, (char *)func_004195AC(8, 40, 8), 5, 0);
                func_006F0CEA(local_10l[0] + 14, local_10l[1] + 26, (char *)func_004195AC(8, 41, 8), 5, 0);
                switch (local_14o) {
                case 1:
                    func_00715D7B(local_10l[0] + 77, local_10l[1] + 10, (u8 *)((local_40h - 128) * 44 + (int)&D_00DAFD18[0].f1C));
                    local_44j = D_00DAFD18[local_40h - 128].f06;
                    break;
                case 2:
                    func_00715D7B(local_10l[0] + 77, local_10l[1] + 10, (u8 *)((local_40h - 256) * 36 + (int)&D_00DAE2CA[0].f07));
                    local_44j = D_00DAE2CA[local_40h - 256].f0F;
                }
                switch (local_44j) {
                case 0:
                case 1:
                case 2:
                case 3:
                    break;
                default:
                    local_44j = 4;
                }
                func_006F0CEA(local_10l[0] + 122 - func_006F0718((char *)((local_44j + 19) * 22 + (int)D_00914488)) / 2, local_10l[1] + 26, (char *)((local_44j + 19) * 22 + (int)D_00914488), 7, 0);
                func_006E3FDD((P_00DC5CF8 *)(int)local_10l, 0.01f);
            }
        case 1:
            local_20p = func_00710985();
            local_3Cl = func_00710A33();
            switch (D_00916D1C) {
            case 1:
                func_006F0CEA(10, 7, (char *)(D_00DC5D14 * 460 + (int)"7HAT"), 7, 0);
                break;
            case 4:
                func_006F0CEA(10, 7, (char *)(D_00DC5D14 * 460 + (int)"(OW"), 7, 0);
            }
            func_006F3116(D_00DC5CF8->f30 + 13, D_00DC5CF8->f32 + 24, D_00DB1E9C, 10, 7, 0x3dcccccd);
            func_006F3116(D_00DC5CF8->f30 + 13, D_00DC5CF8->f32 + 60, local_20p, 10, 7, 0x3dcccccd);
            func_006F3116(D_00DC5CF8->f30 + 13, D_00DC5CF8->f32 + 86, local_3Cl, 10, 7, 0x3dcccccd);
            func_006F0CEA(D_00DC5CF8->f30 + 15, D_00DC5CF8->f32 + 11, D_009143D4, 5, 0x3dcccccd);
            func_006F0CEA(D_00DC5CF8->f30 + 15, D_00DC5CF8->f32 + 47, D_009143E8, 5, 0x3dcccccd);
            func_006F0CEA(D_00DC5CF8->f30 + 15, D_00DC5CF8->f32 + 73, D_009143FC, 5, 0x3dcccccd);
            local_40h = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
            switch (*(s16 *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 4)) {
            case 0:
                func_006F0CEA(14, D_00DC5CF8->f0A + 7, (char *)func_004195AC(4, local_40h, 0), 7, 0);
                break;
            case 1:
                func_006F0CEA(14, D_00DC5CF8->f0A + 7, (char *)func_004195AC(13, local_40h & 0xff, 0), 7, 0);
            }
            func_006F3B5E(D_00DC5CF8->f10, D_00DC5CF8->f12 + 5, D_00DC5CF8->f14, D_00DC5CF8->f16 - 8);
            local_38e = (D_00DC8198 != 0) + 5;
            for (local_34g = 0; local_34g < local_38e; local_34g++) {
                if (local_34g + D_00DC817C >= D_00914AD8[D_00DC5D0C].f02) {
                    break;
                }
                local_30d = D_00DC818C * 5 + D_00DC5CF8->f12 + local_34g * 18 + 9;
                local_40h = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (local_34g + D_00DC817C) * 8 + 8);
                switch (*(s16 *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (local_34g + D_00DC817C) * 8 + 4)) {
                case 0:
                    func_006F0CEA(37, local_30d, (char *)func_004195AC(4, local_40h, 8), 7, 0x3dcccccd);
                    func_007144BE(22, local_30d - 3, local_40h, 0, 0x3dcccccd);
                    func_006F3116(130, local_30d, D_00DC5D08[(local_40h & 0x1ff)], 10, 7, 0x3dcccccd);
                    break;
                case 1:
                    func_006F0CEA(34, local_30d, (char *)func_004195AC(13, local_40h & 0xff, 8), 7, 0);
                    local_8i = func_006C1EB3(local_40h & 0xff);
                    func_006F2F00(22, local_30d, 128, 32, 16, 16, local_8i, 0, 0, 0x3dcccccd);
                    func_006F3116(130, local_30d, D_00DC5D08[(local_40h & 0xff) + 384], 10, 7, 0x3dcccccd);
                }
            }
            if (D_00914AD8[D_00DC5D0C].f02 > 5) {
                local_30d = D_00914AD8[D_00DC5D0C].f02 > 5 ? 5 : D_00914AD8[D_00DC5D0C].f02;
                D_00DC5CE8 = 5;
                D_00DC5CEA = D_00914AD8[D_00DC5D0C].f02;
                D_00DC5CEC = D_00DC817C;
                D_00DC5CEE = D_00DC5CF8->f10 + D_00DC5CF8->f14 + (-14);
                D_00DC5CF0 = D_00DC5CF8->f12 + 4;
                D_00DC5CF2 = 9;
                D_00DC5CF4 = D_00DC5CF8->f16 - 7;
                func_006F2547((S_006F2547_8 *)&D_00DC5CE8, 0x3dcccccd);
            }
            func_006F3CA6();
            if (D_00916D1C != 4) {
                func_006E6F3D(0, D_00DC5CF8->f12 + D_00DC816C * 18 + 12, 0x3dcccccd);
            } else if (arg0 & 2) {
                func_006E6F3D(0, D_00DC5CF8->f12 + D_00DC816C * 18 + 12, 0x3dcccccd);
            }
            func_00710481(arg0);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 8), 0.0f);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 24), 0.2f);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 48), 0.1f);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 16), 0.2f);
            break;
        case 5:
            if (!D_00DC81A0) {
                local_48i = D_00DC5D28 * 32 + 160;
            } else {
                local_48i = D_00DC5D28 * -32;
            }
            local_20p = D_00DB181C[D_00DC81A4 * 2 + D_00DC81A0 + D_00DC81B4 * 2] >> 9;
            local_3Cl = func_0071605D(D_00DB181C[D_00DC81A4 * 2 + D_00DC81A0 + D_00DC81B4 * 2] & 0x1ff);
            local_40h = D_00DB181C[D_00DC81A4 * 2 + D_00DC81A0 + D_00DC81B4 * 2] & 0x1ff;
            func_006F0CEA(10, 7, (char *)(D_00DC5D14 * 460 + (int)"(OW"), 7, 0x3c23d70a);
            func_006F0CEA(local_48i + 15, 62, "(OW", 5, 0x3c23d70a);
            func_006F0CEA(local_48i + 15, 75, D_00914410, 5, 0x3c23d70a);
            func_006F0CEA(local_48i + 15, 88, "'IL", 5, 0x3c23d70a);
            func_006F0CEA(local_48i + 55, 143, D_009143D4, 5, 0x3c23d70a);
            func_006F0CEA(local_48i + 55, 179, D_009143E8, 5, 0x3c23d70a);
            func_006F0CEA(local_48i + 55, 203, D_009143FC, 5, 0x3c23d70a);
            func_006F3116(local_48i + 69, 65, D_00DC5D24, 10, 7, 0x3c23d70a);
            func_006F3116(local_48i + 69, 77, (D_00DC5D08[(local_40h & 0x1ff)] >> 1) * D_00DC5D24, 10, 7, 0x3c23d70a);
            func_006F3116(local_48i + 69, 103, D_00DB1E9C + (D_00DC5D08[(local_40h & 0x1ff)] >> 1) * D_00DC5D24, 10, 7, 0x3c23d70a);
            func_006F3116(local_48i + 69, 158, D_00DB1E9C, 10, 7, 0x3c23d70a);
            func_006F3116(local_48i + 69, 194, local_20p, 10, 7, 0x3c23d70a);
            func_006F3116(local_48i + 69, 220, local_3Cl, 10, 7, 0x3c23d70a);
            func_006DDD61((S_006DDD61_8 *)(int)local_10l, local_48i, 48, 150, 192);
            func_006E3FDD((P_00DC5CF8 *)(int)local_10l, 0.01f);
            if (D_00DC5D28) {
                D_00DC5D28--;
            }
        case 2:
            if (D_00916D1C == 5) {
                if (arg0 & 2) {
                    func_006E6F3D(D_00DC81A0 * 139 + 3, D_00DC81A4 * 18 + 63, 0);
                }
            } else {
                func_006F0CEA(10, 7, (char *)(D_00DC5D14 * 460 + (int)"7HAT"), 7, 0);
                func_006E6F3D(D_00DC81A0 * 139 + 3, D_00DC81A4 * 18 + 63, 0);
            }
            local_40h = D_00DC81B4 * 2 + D_00DC81A0 + D_00DC81A4 * 2;
            if (D_00DB181C[local_40h] != 0xffff) {
                func_006F0CEA(14, 32, (char *)func_004195AC(4, D_00DB181C[local_40h] & 0x1ff, 0), 7, 0x3dcccccd);
            }
            D_00DC5CE8 = 10;
            D_00DC5CEA = 160;
            D_00DC5CEC = D_00DC81B4;
            D_00DC5CEE = 309;
            D_00DC5CF0 = 52;
            D_00DC5CF2 = 9;
            D_00DC5CF4 = 185;
            func_006F2547((S_006F2547_8 *)&D_00DC5CE8, 0x3dcccccd);
            func_006F3B5E(0, 52, 320, 185);
            local_38e = (D_00DC81D0 != 0) + 10;
            for (local_2Ch = 0; local_2Ch < local_38e; local_2Ch++) {
                local_48i = D_00DC81B4 * 2 + local_2Ch * 2;
                for (local_28b = 0; local_28b < 2; local_28b++) {
                    if (D_00DB181C[local_48i + local_28b] != 0xffff) {
                        local_40h = D_00DB181C[local_48i + local_28b] & 0x1ff;
                        local_18n = func_006BB29D(local_40h);
                        local_8i = local_18n & 1 ? 0 : 7;
                        local_4i = func_004195AC(4, local_40h, 8);
                        func_006F0CEA(local_28b * 146 + 37, local_2Ch * 18 + D_00DC81C4 * 5 + 62, (char *)local_4i, local_8i, 0x3dcccccd);
                    }
                }
            }
            for (local_2Ch = 0; local_2Ch < local_38e; local_2Ch++) {
                local_48i = D_00DC81B4 * 2 + local_2Ch * 2;
                for (local_28b = 0; local_28b < 2; local_28b++) {
                    if (D_00DB181C[local_48i + local_28b] != 0xffff) {
                        local_40h = D_00DB181C[local_48i + local_28b] & 0x1ff;
                        local_24c = D_00DB181C[local_48i + local_28b] >> 9;
                        local_18n = func_006BB29D(local_40h);
                        local_8i = local_18n & 1 ? 0 : 7;
                        func_007144BE(local_28b * 146 + 21, local_2Ch * 18 + D_00DC81C4 * 5 + 59, local_40h, 0, 0x3dced917);
                        func_006F0DF3(local_28b * 146 + 122, local_2Ch * 18 + D_00DC81C4 * 5 + 65, 213, local_8i, 0x3dced917);
                        func_006F3116(local_28b * 147 + 126, local_2Ch * 18 + D_00DC81C4 * 5 + 64, local_24c, 3, local_8i, 0x3e4ccccd);
                    }
                }
            }
            func_006F3CA6();
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 8), 0.1f);
            func_006E3FDD((P_00DC5CF8 *)((int)D_00DC5CF8 + 64), 0.2f);
        }
        func_006E3FDD(D_00DC5CF8, 0.2f);
    }
    if (D_00DC5D1C == 1) {
        func_006EAF72((S_006EAF72_8 *)(D_00916D1C * 56 + (int)&D_00DC8130));
        switch ((u32)D_00916D1C) {
        case 0:
            if (func_0041AAE4(32)) {
                switch (D_00DC8130) {
                case 0:
                    func_0073B9CA(1);
                    local_30d = D_00914AD8[D_00DC5D0C].f02 > 5 ? 5 : D_00914AD8[D_00DC5D0C].f02;
                    func_006EAEF0((S_006EAEF0_8 *)D_00DC8168, 0, 0, 1, local_30d, 0, 0, 1, D_00914AD8[D_00DC5D0C].f02, 0, 0, 0, 0, 0, 1);
                    D_00916D1C = 1;
                    D_00DB26F0 = 0;
                    break;
                case 1:
                    func_006EAEF0((S_006EAEF0_8 *)&D_00DC8280, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0, 1);
                    D_00916D1C = 6;
                    D_00DB26F0 = 0;
                    break;
                case 2:
                    func_0073B9CA(1);
                    D_00DC5D1C = 2;
                    func_006C3DC9(0);
                }
            } else {
                if (func_0041AAE4(64)) {
                    D_00DC5D1C = 2;
                    func_0073B9CA(4);
                    func_006C3DC9(0);
                }
            }
            break;
        case 1:
            if (func_0041AAE4(32)) {
                local_40h = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
                switch (*(s16 *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 4)) {
                case 0:
                    if (D_00DC5D08[local_40h] <= D_00DB1E9C && func_00710969() > 0) {
                        func_0073B9CA(1);
                        D_00916D1C = 4;
                        D_00DC5D24 = 1;
                    } else {
                        func_0073B9CA(3);
                    }
                    break;
                case 1:
                    local_40h = local_40h & 0xff;
                    if (D_00DC5D08[local_40h + 384] <= D_00DB1E9C) {
                        if (func_00710C1E()) {
                            func_006C22AA(local_40h);
                            D_00DB1E9C -= D_00DC5D08[local_40h + 384];
                            func_0073B9CA(264);
                        } else {
                            func_0073B9CA(3);
                        }
                    } else {
                        func_0073B9CA(3);
                    }
                }
            } else {
                if (func_0041AAE4(64)) {
                    D_00916D1C = 0;
                    D_00DB26F0 = 1;
                    func_0073B9CA(4);
                }
            }
            break;
        case 2:
            if (func_0041AAE4(32)) {
                local_40h = D_00DB181C[D_00DC81A4 * 2 + D_00DC81A0 + D_00DC81B4 * 2];
                if (local_40h != 0xffff && !(func_006BB29D(local_40h & 0x1ff) & 1)) {
                    func_0073B9CA(1);
                    D_00DC5D28 = 10;
                    D_00DC5D24 = 1;
                    D_00916D1C = 5;
                } else {
                    func_0073B9CA(3);
                }
            } else {
                if (func_0041AAE4(64)) {
                    D_00916D1C = 6;
                    func_0073B9CA(4);
                }
            }
            break;
        case 3:
            if (!D_00DC8208) {
                if (func_0041AAE4(32)) {
                    if (D_00DB1A9C[D_00DC81DC + D_00DC81EC] != -1) {
                        func_0073B9CA(264);
                        D_00DB1E9C += func_00715EB9(D_00DB1A9C[D_00DC81DC + D_00DC81EC]);
                        D_00DB1A9C[D_00DC81DC + D_00DC81EC] = -1;
                    } else {
                        func_0073B9CA(3);
                    }
                } else {
                    if (func_0041AAE4(64)) {
                        D_00916D1C = 6;
                        func_006C39C8(0);
                        func_0073B9CA(4);
                    }
                }
            }
            break;
        case 4:
            local_40h = *(int *)((char *)D_00914AD8 + D_00DC5D0C * 84 + (D_00DC816C + D_00DC817C) * 8 + 8);
            if (func_0041AAE4(32)) {
                func_006C1E3C(D_00DC5D08[local_40h] * D_00DC5D24);
                func_0073B9CA(264);
                func_006C21BA(local_40h | D_00DC5D24 * 512);
                D_00916D1C = 1;
            } else {
                if (func_006EB572(0x2000, 4) && D_00DC5D24 < func_00710969()) {
                    if (D_00DC5D08[local_40h] * (D_00DC5D24 + 1) <= D_00DB1E9C) {
                        D_00DC5D24++;
                    }
                } else {
                    if (func_006EB572(0x1000, 1) && D_00DC5D24 + 10 < func_00710969()) {
                        if (D_00DC5D08[local_40h] * (D_00DC5D24 + 10) <= D_00DB1E9C) {
                            D_00DC5D24 += 10;
                        }
                    } else {
                        if (func_006EB572(0x8000, 8)) {
                            D_00DC5D24--;
                            if (D_00DC5D24 < 1) {
                                D_00DC5D24 = 1;
                            }
                        } else {
                            if (func_006EB572(0x4000, 2)) {
                                D_00DC5D24 -= 10;
                                if (D_00DC5D24 < 1) {
                                    D_00DC5D24 = 1;
                                }
                            } else {
                                if (func_0041AAE4(64)) {
                                    D_00916D1C = 1;
                                    func_0073B9CA(4);
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 5:
            if (!D_00DC5D28) {
                local_24c = D_00DB181C[D_00DC81A4 * 2 + D_00DC81A0 + D_00DC81B4 * 2] >> 9;
                local_40h = D_00DB181C[D_00DC81A4 * 2 + D_00DC81A0 + D_00DC81B4 * 2] & 0x1ff;
                if (func_0041AAE4(32)) {
                    func_006C201F(local_40h | D_00DC5D24 * 512);
                    func_006C1E79((D_00DC5D08[local_40h] >> 1) * D_00DC5D24);
                    func_0073B9CA(264);
                    D_00916D1C = 2;
                } else {
                    if (func_0041AAE4(64)) {
                        D_00916D1C = 2;
                        func_0073B9CA(4);
                    } else {
                        if (func_006EB572(0x2000, 4) && D_00DC5D24 < local_24c) {
                            D_00DC5D24++;
                        } else {
                            if (func_006EB572(0x1000, 1) && D_00DC5D24 + 10 < local_24c) {
                                D_00DC5D24 += 10;
                            } else {
                                if (func_006EB572(0x8000, 8)) {
                                    D_00DC5D24--;
                                    if (D_00DC5D24 < 1) {
                                        D_00DC5D24 = 1;
                                    }
                                } else {
                                    if (func_006EB572(0x4000, 2)) {
                                        D_00DC5D24 -= 10;
                                        if (D_00DC5D24 < 1) {
                                            D_00DC5D24 = 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 6:
            if (func_0041AAE4(32)) {
                func_0073B9CA(1);
                if (D_00DC8280) {
                    func_006EAEF0((S_006EAEF0_8 *)D_00DC81D8, 0, 0, 1, 10, 0, 0, 1, 200, 0, 0, 0, 0, 0, 1);
                    D_00916D1C = 3;
                } else {
                    D_00916D1C = 2;
                }
            } else {
                if (func_0041AAE4(64)) {
                    D_00916D1C = 0;
                    func_0073B9CA(4);
                    D_00DB26F0 = 1;
                }
            }
        }
    }
    return 0;
}

/* @draft 0x007143A7 ff7 func_007143A7 */
void func_007143A7(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (arg2 < 128) {
        local_10i = 0;
    } else if (arg2 < 256) {
        local_4i = arg2 - 128;
        if (local_4i < 16) {
            local_10i = 1;
        } else if (local_4i < 32) {
            local_10i = 3;
        } else if (local_4i < 48) {
            local_10i = 2;
        } else if (local_4i < 62) {
            local_10i = 5;
        } else if (local_4i < 73) {
            local_10i = 4;
        } else if (local_4i < 87) {
            local_10i = 9;
        } else if (local_4i < 101) {
            local_10i = 6;
        } else if (local_4i < 114) {
            local_10i = 7;
        } else {
            local_10i = 8;
        }
    } else if (arg2 < 288) {
        local_10i = 10;
    } else {
        local_10i = 11;
    }
    local_8e = (local_10i & 1) * 16 + 96;
    local_Cd = local_10i / 2 * 16 + 112;
    func_006EDDBB(arg0, arg1, local_8e, local_Cd, 16, 16, 1, 0, 0, arg4);
}

/* @draft 0x007144BE ff7 func_007144BE */
void func_007144BE(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (arg2 < 128) {
        local_10i = 0;
    } else if (arg2 < 256) {
        local_4i = arg2 - 128;
        if (local_4i < 16) {
            local_10i = 1;
        } else if (local_4i < 32) {
            local_10i = 3;
        } else if (local_4i < 48) {
            local_10i = 2;
        } else if (local_4i < 62) {
            local_10i = 5;
        } else if (local_4i < 73) {
            local_10i = 4;
        } else if (local_4i < 87) {
            local_10i = 9;
        } else if (local_4i < 101) {
            local_10i = 6;
        } else if (local_4i < 114) {
            local_10i = 7;
        } else {
            local_10i = 8;
        }
    } else if (arg2 < 288) {
        local_10i = 10;
    } else {
        local_10i = 11;
    }
    local_8e = (local_10i & 1) * 16 + 96;
    local_Cd = local_10i / 2 * 16 + 112;
    func_006F2F00(arg0, arg1, local_8e, local_Cd, 16, 16, 1, 0, 0, arg4);
}

/* @draft 0x007145D5 ff7 func_007145D5 */
void func_007145D5(int arg0, int arg1)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    s16 local_10a[2];
    s16 local_Ci[2];
    int local_8h;
    S_006EBCC3_10 *local_4i;

    local_14c = arg0 & 0xff;
    if (arg0 != -1) {
        local_4i = func_004195AC(8, 11, 8);
        local_20f = D_00DAF546[local_14c].f0E;
        if (local_20f < 9) {
            func_006EBCC3(40, 244, (char *)(local_20f * 10 + (int)D_00911C00), 6, 0x3dcccccd);
        }
        func_006EBCC3(40, 214, (char *)func_006BCCC6(local_14c), 7, 0x3dced917);
        local_8h = func_006C1EB3(arg0 & 0xff);
        func_006EDDBB(13, 212, 128, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
        if (local_14c != 48 && (local_14c != 73 && (local_14c != 90 && local_14c != 44))) {
            for (local_1Cg = 0; local_1Cg < D_00DC5CFC->f01; local_1Cg++) {
                if (local_1Cg < D_00DC5CFC->f00) {
                    func_006EDDBB(local_1Cg * 25 + 207, 212, 144, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                } else {
                    func_006EDDBB(local_1Cg * 25 + 207, 212, 144, 48, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                }
            }
            func_006EF8F4(250, 270, D_00DC5CFC->f04, 7, 7, 0x3dcccccd);
            local_24i = (u32)arg0 >> 8 & 0xffffff;
            if (local_24i != 0xffffff) {
                func_006EF8F4(238, 244, local_24i, 8, 7, 0x3dcccccd);
            } else {
                func_006EBCC3(250, 244, D_00914124, 7, 0x3dcccccd);
            }
            func_006EBCC3(108, 270, "4O", 5, 0x3dcccccd);
            func_006EBCC3(187, 300, "%QUIP", 5, 0x3dcccccd);
            func_006EBCC3(207, 244, D_009140FC, 5, 0x3dcccccd);
            func_006EBCC3(8, 300, "!BILITY", 5, 0x3dcccccd);
            func_006EBCC3(187, 300, "%QUIP", 5, 0x3dcccccd);
            switch (D_00BF7F64) {
            case 1:
                local_1Cg = 0;
                for (local_18e = local_1Cg; local_1Cg < 5; local_1Cg++) {
                    if (*(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 26) != 255) {
                        local_8h = *(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 27) ? 7 : 0;
                        func_006EBCC3(40, local_18e * 26 + 326, (char *)func_004195AC(0, *(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 26), 8), local_8h, 0x3dced917);
                        local_18e++;
                    }
                }
                break;
            case 2:
                func_006EBCC3(33, 326, (char *)func_004195AC(1, D_00DC5CFC->f1A, 8), 7, 0x3dced917);
                break;
            case 3:
            case 19:
                local_1Cg = 0;
                for (local_18e = local_1Cg; local_1Cg < 5; local_1Cg++) {
                    if (*(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 26) != 255) {
                        local_8h = *(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 27) ? 7 : 0;
                        func_006EBCC3(40, local_18e * 26 + 326, (char *)func_004195AC(5, *(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 26), 8), local_8h, 0x3dced917);
                        local_18e++;
                    }
                }
                break;
            default:
                switch (local_14c) {
                case 0:
                    func_006EBCC3(30, 326, D_009142B4, 7, 0);
                    func_006EFDFF(140, 330, D_00DC5CFC->f1B, 2, 6, 0x3dced917);
                    func_006EBDCC(127, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(163, 330, 211, 7, 0x3dced917);
                    break;
                case 1:
                    func_006EBCC3(30, 326, D_009142A0, 7, 0x3dcccccd);
                    func_006EFDFF(140, 330, D_00DC5CFC->f1B, 2, 6, 0x3dcccccd);
                    func_006EBDCC(127, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(163, 330, 211, 7, 0x3dced917);
                    break;
                case 2:
                    func_006EBCC3(30, 326, D_0091419C, 7, 0x3dcccccd);
                    func_006EFDFF(143, 330, D_00DC5CFC->f1B, 2, 6, 0x3dcccccd);
                    func_006EBDCC(130, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(166, 330, 211, 7, 0x3dced917);
                    break;
                case 3:
                    func_006EBCC3(30, 326, D_009141C4, 7, 0);
                    func_006EFDFF(113, 328, D_00DC5CFC->f1B, 2, 6, 0x3dcccccd);
                    func_006EBDCC(100, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(137, 330, 211, 7, 0x3dced917);
                    break;
                case 4:
                    func_006EBCC3(18, 326, D_009141D8, 7, 0x3dcccccd);
                    func_006EFDFF(100, 330, D_00DC5CFC->f1B, 2, 6, 0x3dcccccd);
                    func_006EBDCC(87, 328, 179, 7, 0x3dced917);
                    func_006EBDCC(123, 328, 211, 7, 0x3dced917);
                    break;
                case 16:
                    func_006EBCC3(30, 326, D_009141B0, 7, 0x3dcccccd);
                    func_006EFDFF(113, 330, D_00DC5CFC->f1B, 3, 6, 0x3dcccccd);
                    func_006EBDCC(102, 330, 179, 7, 0x3dced917);
                    func_006EBDCC(148, 330, 211, 7, 0x3dced917);
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    func_006EBCC3(30, 326, (char *)((local_14c + 25) * 20 + (int)D_00914070), 7, 0x3dcccccd);
                    break;
                default:
                    func_006EBCC3(30, 326, (char *)func_006BCCC6(local_14c), 7, 0x3dcccccd);
                }
            }
            func_00714FC1();
        } else {
            switch (local_14c) {
            case 44:
                local_28k = (u32)arg0 >> 8;
                func_006F02EA(40, 306, 300, 156);
                for (local_1Cg = 0; local_1Cg < 7; local_1Cg++) {
                    for (local_20f = 0; local_20f < 2; local_20f++) {
                        if (local_28k & 1 << (local_20f + local_1Cg * 2 + arg1 / 26 * 2) % 24) {
                            func_006EBCC3(local_20f ? 203 : 48, local_1Cg * 26 + 309 - arg1 % 26, (char *)func_004195AC(2, (local_20f + local_1Cg * 2 + arg1 / 26 * 2) % 24, 8), 7, 0x3dcccccd);
                        }
                    }
                }
                func_006F0502();
                local_10a[0] = 40;
                local_10a[1] = 304;
                local_Ci[0] = 300;
                local_Ci[1] = 161;
                func_006ECBCC((S_006ECBCC_8 *)(int)local_10a, 0.11f);
                for (local_1Cg = 0; local_1Cg < 24; local_1Cg++) {
                    if (local_28k & 1 << local_1Cg) {
                        func_006EDDBB(local_1Cg % 12 * 25 + 40, local_1Cg / 12 * 29 + 246, 144, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                    } else {
                        func_006EDDBB(local_1Cg % 12 * 25 + 40, local_1Cg / 12 * 29 + 246, 144, 48, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                    }
                }
            }
        }
    }
}

/* @draft 0x00714FC1 ff7 func_00714FC1 */
void func_00714FC1(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    for (local_8 = local_Cb; local_Cb < 8; local_Cb++) {
        if (*(s16 *)((char *)D_00DC5CFC + local_Cb * 2 + 10)) {
            if (func_0071511D(*(s16 *)((char *)D_00DC5CFC + local_Cb * 2 + 10))) {
                func_006EBDCC(300, local_8 * 24 + 330, 225, 7, 0x3dcccccd);
                local_4i = 2;
            } else {
                func_006EBDCC(300, local_8 * 24 + 330, 179, 7, 0x3dcccccd);
                local_4i = 6;
            }
            func_006EFDFF(313, local_8 * 24 + 330, func_0071512B(*(s16 *)((char *)D_00DC5CFC + local_Cb * 2 + 10)), 2, local_4i, 0x3dcccccd);
            func_006EBCC3(200, local_8 * 24 + 326, (char *)((local_Cb + 20) * 20 + (int)D_00914070), 7, 0x3dcccccd);
            if (local_Cb > 5) {
                func_006EBDCC(337, local_8 * 24 + 328, 211, 7, 0x3dcccccd);
            }
            local_8++;
        }
    }
}

/* @draft 0x0071511D ff7 func_0071511D */
int func_0071511D(int arg0)
{
    return arg0 < 0;
}

/* @draft 0x0071512B ff7 func_0071512B */
int func_0071512B(int arg0)
{
    return arg0 < 0 ? 0 - arg0 : arg0;
}

/* @draft 0x0071514C ff7 func_0071514C */
void func_0071514C(int arg0, int arg1)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    s16 local_10a[2];
    s16 local_Ci[2];
    int local_8h;
    S_006EBCC3_10 *local_4i;

    local_14c = arg0 & 0xff;
    if (arg0 != -1) {
        local_4i = func_004195AC(8, 11, 8);
        local_20f = D_00DAF546[local_14c].f0E;
        if (local_20f < 9) {
            func_006F0CEA(20, 122, (char *)(local_20f * 10 + (int)D_00911C00), 6, 0x3dcccccd);
        }
        func_006F0CEA(20, 107, (char *)func_006BCCC6(local_14c), 7, 0x3dced917);
        local_8h = func_006C1EB3(arg0 & 0xff);
        func_006F2F00(7, 106, 128, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
        if (local_14c != 48 && (local_14c != 73 && (local_14c != 90 && local_14c != 44))) {
            for (local_1Cg = 0; local_1Cg < D_00DC5CFC->f01; local_1Cg++) {
                if (local_1Cg < D_00DC5CFC->f00) {
                    func_006F2F00(local_1Cg * 13 + 104, 106, 144, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                } else {
                    func_006F2F00(local_1Cg * 13 + 104, 106, 144, 48, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                }
            }
            func_006F3116(125, 135, D_00DC5CFC->f04, 7, 7, 0x3dcccccd);
            local_24i = (u32)arg0 >> 8 & 0xffffff;
            if (local_24i != 0xffffff) {
                func_006F3116(119, 122, local_24i, 8, 7, 0x3dcccccd);
            } else {
                func_006F0CEA(125, 122, D_00914124, 7, 0x3dcccccd);
            }
            func_006F0CEA(54, 135, "4O", 5, 0x3dcccccd);
            func_006F0CEA(94, 150, "%QUIP", 5, 0x3dcccccd);
            func_006F0CEA(104, 122, D_009140FC, 5, 0x3dcccccd);
            func_006F0CEA(4, 150, "!BILITY", 5, 0x3dcccccd);
            func_006F0CEA(94, 150, "%QUIP", 5, 0x3dcccccd);
            switch (D_00BF7F64) {
            case 1:
                local_1Cg = 0;
                for (local_18e = local_1Cg; local_1Cg < 5; local_1Cg++) {
                    if (*(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 26) != 255) {
                        local_8h = *(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 27) ? 7 : 0;
                        func_006F0CEA(20, local_18e * 13 + 163, (char *)func_004195AC(0, *(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 26), 8), local_8h, 0x3dced917);
                        local_18e++;
                    }
                }
                break;
            case 2:
                func_006F0CEA(17, 163, (char *)func_004195AC(1, D_00DC5CFC->f1A, 8), 7, 0x3dced917);
                break;
            case 3:
            case 19:
                local_1Cg = 0;
                for (local_18e = local_1Cg; local_1Cg < 5; local_1Cg++) {
                    if (*(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 26) != 255) {
                        local_8h = *(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 27) ? 7 : 0;
                        func_006F0CEA(20, local_18e * 13 + 163, (char *)func_004195AC(5, *(u8 *)((char *)D_00DC5CFC + local_1Cg * 2 + 26), 8), local_8h, 0x3dced917);
                        local_18e++;
                    }
                }
                break;
            default:
                switch (local_14c) {
                case 0:
                    func_006F0CEA(15, 163, D_009142B4, 7, 0);
                    func_006F3646(70, 165, D_00DC5CFC->f1B, 2, 6, 0x3dced917);
                    func_006F0DF3(64, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(82, 165, 211, 7, 0x3dced917);
                    break;
                case 1:
                    func_006F0CEA(15, 163, D_009142A0, 7, 0x3dcccccd);
                    func_006F3646(70, 165, D_00DC5CFC->f1B, 2, 6, 0x3dcccccd);
                    func_006F0DF3(64, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(82, 165, 211, 7, 0x3dced917);
                    break;
                case 2:
                    func_006F0CEA(15, 163, D_0091419C, 7, 0x3dcccccd);
                    func_006F3646(72, 165, D_00DC5CFC->f1B, 2, 6, 0x3dcccccd);
                    func_006F0DF3(65, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(83, 165, 211, 7, 0x3dced917);
                    break;
                case 3:
                    func_006F0CEA(15, 163, D_009141C4, 7, 0);
                    func_006F3646(57, 164, D_00DC5CFC->f1B, 2, 6, 0x3dcccccd);
                    func_006F0DF3(50, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(69, 165, 211, 7, 0x3dced917);
                    break;
                case 4:
                    func_006F0CEA(9, 163, D_009141D8, 7, 0x3dcccccd);
                    func_006F3646(50, 165, D_00DC5CFC->f1B, 2, 6, 0x3dcccccd);
                    func_006F0DF3(44, 164, 179, 7, 0x3dced917);
                    func_006F0DF3(62, 164, 211, 7, 0x3dced917);
                    break;
                case 16:
                    func_006F0CEA(15, 163, D_009141B0, 7, 0x3dcccccd);
                    func_006F3646(57, 165, D_00DC5CFC->f1B, 3, 6, 0x3dcccccd);
                    func_006F0DF3(51, 165, 179, 7, 0x3dced917);
                    func_006F0DF3(74, 165, 211, 7, 0x3dced917);
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    func_006F0CEA(15, 163, (char *)((local_14c + 25) * 20 + (int)D_00914070), 7, 0x3dcccccd);
                    break;
                default:
                    func_006F0CEA(15, 163, (char *)func_006BCCC6(local_14c), 7, 0x3dcccccd);
                }
            }
            func_00715AE4();
        } else {
            switch (local_14c) {
            case 44:
                local_28k = (u32)arg0 >> 8;
                func_006F3B5E(20, 153, 150, 78);
                for (local_1Cg = 0; local_1Cg < 7; local_1Cg++) {
                    for (local_20f = 0; local_20f < 2; local_20f++) {
                        if (local_28k & 1 << (local_20f + local_1Cg * 2 + arg1 / 13 * 2) % 24) {
                            func_006F0CEA(local_20f ? 102 : 24, local_1Cg * 13 + 155 - arg1 % 13, (char *)func_004195AC(2, (local_20f + local_1Cg * 2 + arg1 / 13 * 2) % 24, 8), 7, 0x3dcccccd);
                        }
                    }
                }
                func_006F3CA6();
                local_10a[0] = 20;
                local_10a[1] = 152;
                local_Ci[0] = 150;
                local_Ci[1] = 81;
                func_006F1C5F((S_006F1C5F_8 *)(int)local_10a, 0.11f);
                for (local_1Cg = 0; local_1Cg < 24; local_1Cg++) {
                    if (local_28k & 1 << local_1Cg) {
                        func_006F2F00(local_1Cg % 12 * 13 + 20, local_1Cg / 12 * 15 + 123, 144, 32, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                    } else {
                        func_006F2F00(local_1Cg % 12 * 13 + 20, local_1Cg / 12 * 15 + 123, 144, 48, 16, 16, local_8h, 0, 0, 0x3dcccccd);
                    }
                }
            }
        }
    }
}

/* @draft 0x00715AE4 ff7 func_00715AE4 */
void func_00715AE4(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    for (local_8 = local_Cb; local_Cb < 8; local_Cb++) {
        if (*(s16 *)((char *)D_00DC5CFC + local_Cb * 2 + 10)) {
            if (func_0071511D(*(s16 *)((char *)D_00DC5CFC + local_Cb * 2 + 10))) {
                func_006F0DF3(150, local_8 * 12 + 165, 225, 7, 0x3dcccccd);
                local_4i = 2;
            } else {
                func_006F0DF3(150, local_8 * 12 + 165, 179, 7, 0x3dcccccd);
                local_4i = 6;
            }
            func_006F3646(157, local_8 * 12 + 165, func_0071512B(*(s16 *)((char *)D_00DC5CFC + local_Cb * 2 + 10)), 2, local_4i, 0x3dcccccd);
            func_006F0CEA(100, local_8 * 12 + 163, (char *)((local_Cb + 20) * 20 + (int)D_00914070), 7, 0x3dcccccd);
            if (local_Cb > 5) {
                func_006F0DF3(169, local_8 * 12 + 164, 211, 7, 0x3dcccccd);
            }
            local_8++;
        }
    }
}

/* @draft 0x00715C3D ff7 func_00715C3D */
void func_00715C3D(int arg0, int arg1, u8 *arg2)
{
    int local_Cb;
    s16 local_8[2];
    s16 local_4i[2];

    for (local_Cb = 0; local_Cb < 8; local_Cb++) {
        if (arg2[local_Cb]) {
            if (arg2[local_Cb] > 4) {
                func_006EDDBB(arg0 + local_Cb * 27, arg1, 128, 48, 16, 16, 1, 0, 0, 0x3c23d70a);
            } else {
                func_006EDDBB(arg0 + local_Cb * 27, arg1, 112, 32, 16, 16, 1, 0, 0, 0x3c23d70a);
            }
        }
    }
    for (local_Cb = 0; local_Cb < 8; local_Cb++) {
        if (arg2[local_Cb] && (arg2[local_Cb] == 3 || arg2[local_Cb] == 7)) {
            func_006EDDBB(arg0 + local_Cb * 27 + (-13), arg1, 112, 48, 16, 16, 1, 0, 0, 0);
        }
    }
    local_8[0] = arg0 - 3;
    local_8[1] = arg1;
    local_4i[0] = 213;
    local_4i[1] = 24;
    func_006ECBCC((S_006ECBCC_8 *)(int)local_8, 0.01f);
}

/* @draft 0x00715D7B ff7 func_00715D7B */
void func_00715D7B(int arg0, int arg1, u8 *arg2)
{
    int local_Cb;
    s16 local_8[2];
    s16 local_4i[2];

    for (local_Cb = 0; local_Cb < 8; local_Cb++) {
        if (arg2[local_Cb]) {
            if (arg2[local_Cb] > 4) {
                func_006F2F00(arg0 + local_Cb * 14, arg1, 128, 48, 16, 16, 1, 0, 0, 0x3c23d70a);
            } else {
                func_006F2F00(arg0 + local_Cb * 14, arg1, 112, 32, 16, 16, 1, 0, 0, 0x3c23d70a);
            }
        }
    }
    for (local_Cb = 0; local_Cb < 8; local_Cb++) {
        if (arg2[local_Cb] && (arg2[local_Cb] == 3 || arg2[local_Cb] == 7)) {
            func_006F2F00(arg0 + local_Cb * 14 + (-7), arg1, 112, 48, 16, 16, 1, 0, 0, 0);
        }
    }
    local_8[0] = arg0 - 2;
    local_8[1] = arg1;
    local_4i[0] = 107;
    local_4i[1] = 12;
    func_006F1C5F((S_006F1C5F_8 *)(int)local_8, 0.01f);
}

/* @draft 0x00715EB9 ff7 func_00715EB9 */
int func_00715EB9(int arg0)
{
    int local_4i;

    if (arg0 == -1) {
        return 0;
    }
    if (D_00DC5D08[(arg0 & 0xff) + 384] == 1) {
        return 1;
    }
    local_4i = (u32)arg0 >> 8;
    if (local_4i == 0xffffff) {
        local_4i = D_00DC5D08[(arg0 & 0xff) + 384] * 70;
    }
    return local_4i;
}

/* @draft 0x00715F1A ff7 func_00715F1A */
int func_00715F1A(int arg0)
{
    int local_4i;

    if (arg0 == -1) {
        return 0;
    }
    if (D_00DC5D08[(arg0 & 0xff) + 384] == 1) {
        return 1;
    }
    local_4i = D_00DC5D08[(arg0 & 0xff) + 384] * 70;
    return local_4i;
}

/* @draft 0x00715F69 ff7 func_00715F69 */
int func_00715F69(u8 arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    if (*(int *)&arg0 == 255) {
        return 0;
    }
    for (local_4i = 0; local_4i < 9; local_4i++) {
        if (!(D_00DB23C6 & 1 << local_4i)) {
            continue;
        }
        for (local_8 = 0; local_8 < 8; local_8++) {
            if ((*(int *)((char *)D_00DB1374 + local_4i * 132 + local_8 * 4 + 64) & 0xff) == arg0) {
                local_Cb++;
            }
        }
        for (local_8 = 0; local_8 < 8; local_8++) {
            if ((*(int *)((char *)D_00DB1374 + local_4i * 132 + local_8 * 4 + 96) & 0xff) == arg0) {
                local_Cb++;
            }
        }
    }
    return local_Cb;
}

/* @draft 0x0071605D ff7 func_0071605D */
int func_0071605D(int arg0)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    for (local_4i = 0; local_4i < 9; local_4i++) {
        if (!(D_00DB23C6 & 1 << local_4i)) {
            continue;
        }
        if (arg0 < 128) {
        } else if (arg0 < 256) {
            if (D_00DB1374[local_4i].f1C + 128 == arg0) {
                local_8a++;
            }
        } else if (arg0 < 288) {
            if (D_00DB1374[local_4i].f1D + 256 == arg0) {
                local_8a++;
            }
        } else if (arg0 < 320 && D_00DB1374[local_4i].f1E + 288 == arg0) {
            local_8a++;
        }
    }
    return local_8a;
}

/* @draft 0x0071614B ff7 func_0071614B */
void func_0071614B(void)
{
    func_006B80DB();
}

/* @draft 0x00716155 ff7 func_00716155 */
void func_00716155(int arg0)
{
    if (!D_00DC8360) {
        func_0070FF3A(arg0);
        D_00DC5D1C = 0;
        D_00DC5D00 = D_00DC5D1C;
        func_007108A6();
        D_00DC5D20 = 0;
        D_00DB27F8 = 15;
        func_0041B048(200, 50);
        D_00DB28CC = 1;
        D_00DC8360 = D_00DB28CC;
    }
    if (D_00DC5D1C != -1 && D_00DC8360 == 1) {
        func_00710C63(D_00DC5D00);
        if (D_00DC5D1C == -1) {
            D_00DB28CC = 0;
            D_00DC8360 = D_00DB28CC;
        }
        D_00DC5D20 ^= 1;
        D_00DC5D00++;
    }
    if (D_00DC8360 != 1 && D_00DC5D1C == -1) {
        func_0071614B();
        D_00DB28DC = 1;
    }
}
