#include "game.h"

/* @draft 0x0075EE20 ff7 func_0075EE20 */
void func_0075EE20(void)
{
}

/* @draft 0x0075EE25 ff7 func_0075EE25 */
void func_0075EE25(char *arg0)
{
}

/* @draft 0x0075EE2A ff7 func_0075EE2A */
void func_0075EE2A(void)
{
    int local_4i;

    D_00CB2214 = 0;
    for (local_4i = 0; local_4i < 4; local_4i++) {
        func_0075EE94(local_4i);
    }
    if (*(u16 *)((char *)D_00CB0C98 + 4)) {
        D_00E2C760 = (P_00E2C760 *)((int)D_00CB0C98 + *(u16 *)((char *)D_00CB0C98 + 4));
    } else {
        D_00E2C760 = 0;
    }
}

/* @draft 0x0075EE94 ff7 func_0075EE94 */
void func_0075EE94(s16 arg0)
{
    int local_4i;

    switch (arg0) {
    case 1:
        D_00CF0C68[arg0].f06 = 8;
        break;
    default:
        D_00CF0C68[arg0].f06 = 149;
    }
    D_00CF0C68[arg0].f2C = 0;
    D_00CF0C68[arg0].f19 = 0;
    D_00CF0C68[arg0].f04 = 8;
    D_00CF0C68[arg0].f08 = 304;
    D_00CF0C68[arg0].f0A = 73;
    D_00CF0C68[arg0].f0C = 1;
    D_00CF0C68[arg0].f0E = 1;
    D_00CF0C68[arg0].f1B = 0;
    D_00CF0C68[arg0].f1C = 0;
    D_00CF0C68[arg0].f1D = 6;
    D_00CF0C68[arg0].f28 = 0;
    D_00CF0C68[arg0].f2A = 0;
    D_00CF0C68[arg0].f2E = 0;
    D_00CB2010[arg0] = 255;
    for (local_4i = 0; local_4i < 8; local_4i++) {
        *(u8 *)((char *)D_00E2C768 + local_4i + arg0 * 8) = 0;
        *(s16 *)((char *)D_00E2C720 + arg0 * 16 + local_4i * 2) = 0;
    }
    D_00E2C7F0[arg0] = 0;
}

/* @draft 0x0075EFED ff7 func_0075EFED */
int func_0075EFED(s16 arg0)
{
    switch (D_00CF0C68[arg0].f2C) {
    case 1:
        return 0;
        break;
    case 2:
    case 4:
    case 6:
    case 8:
    case 11:
    case 13:
        D_00CF0C68[arg0].f2C = 7;
        return 1;
        break;
    default:
        return 1;
    }
}

/* @draft 0x0075F073 ff7 func_0075F073 */
void func_0075F073(s16 arg0, s16 arg1, s16 arg2)
{
    D_00CF0C68[arg0].f19 = arg1;
    D_00CF0C68[arg0].f2E = arg2;
}

/* @draft 0x0075F09A ff7 func_0075F09A */
void func_0075F09A(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00CF0C68[local_4i].f2C = 0;
        D_00CF0C68[local_4i].f12 = 0;
        D_00CB2010[local_4i] = 255;
        D_00E2C7F0[local_4i] = 0;
    }
    D_00CB2214 = 0;
}

/* @draft 0x0075F0F8 ff7 func_0075F0F8 */
void func_0075F0F8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4)
{
    if (arg1 < 8) {
        arg1 = 8;
    }
    if (arg1 + arg3 > 312) {
        arg1 = 312 - arg3;
    }
    if (arg2 < 8) {
        arg2 = 8;
    }
    if (arg2 + arg4 > 224) {
        arg2 = 224 - arg4;
    }
    D_00CF0C68[arg0].f04 = arg1;
    D_00CF0C68[arg0].f06 = arg2;
    D_00CF0C68[arg0].f08 = arg3;
    D_00CF0C68[arg0].f0A = arg4;
}

/* @draft 0x0075F1A4 ff7 func_0075F1A4 */
void func_0075F1A4(s16 arg0, s16 arg1, s16 arg2)
{
    D_00CF0C68[arg0].f04 += arg1;
    D_00CF0C68[arg0].f06 += arg2;
}

/* @draft 0x0075F1E9 ff7 func_0075F1E9 */
void func_0075F1E9(s16 arg0, s16 arg1)
{
    D_00CF0C68[arg0].f0A = arg1;
}

/* @draft 0x0075F200 ff7 func_0075F200 */
int func_0075F200(u8 arg0, u8 arg1)
{
    switch (D_00CF0C68[arg0].f2C) {
    case 0:
        if (func_0075F9E6(arg0, arg1)) {
            return 1;
        }
        break;
    case 1:
        func_0075FC16(arg0);
        break;
    case 2:
        func_0075FDB2(arg0);
        break;
    case 8:
        func_00760D99(arg0);
        break;
    case 12:
        func_00760DFF(arg0);
        break;
    case 13:
        if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 2;
        }
        break;
    case 3:
        if (!D_00E2C7F0[arg0]) {
            D_00CF0C68[arg0].f2C = 2;
        } else {
            D_00E2C7F0[arg0]--;
        }
        break;
    case 4:
        if (D_00CB1088->f80 & 0x20 && D_00CF0C68[arg0].f16 == (D_00CF0C68[arg0].f0A - 9) / 16 + D_00E2CC08[arg0] + (-1)) {
            D_00CF0C68[arg0].f2C = 8;
            D_00CF0C68[arg0].f10 -= 2;
            D_00E2CC08[arg0]++;
        }
        break;
    case 6:
        if (D_00CF0C68[arg0].f2E & 1) {
        } else if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 7;
            func_00760FA7(arg0);
        }
        break;
    case 14:
        if (D_00CB1088->f80 & 0x20) {
            func_00760F0E(arg0);
        }
        break;
    case 11:
        if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 12;
            D_00E2C7E8[arg0] = D_00CF0C68[arg0].f16 * 16 + 17;
            D_00CF0C68[arg0].f10 -= 2;
        }
        break;
    case 9:
        func_00760F0E(arg0);
        break;
    case 5:
    case 7:
        if (func_00760FA7(arg0)) {
            return 1;
        }
    }
    return 0;
}

/* @draft 0x0075F551 ff7 func_0075F551 */
int func_0075F551(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s16 *arg4)
{
    switch (D_00CF0C68[arg0].f2C) {
    case 0:
        if (func_0075F9E6(arg0, arg1)) {
            return 1;
        }
        break;
    case 1:
        func_0075FC16(arg0);
        break;
    case 2:
        func_0075FDB2(arg0);
        break;
    case 8:
        func_00760D99(arg0);
        break;
    case 12:
        func_00760DFF(arg0);
        break;
    case 13:
        if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 2;
        }
        break;
    case 3:
        if (!D_00E2C7F0[arg0]) {
            D_00CF0C68[arg0].f2C = 2;
        } else {
            D_00E2C7F0[arg0]--;
        }
        break;
    case 4:
        if (D_00CB1088->f80 & 0x20 && D_00CF0C68[arg0].f16 == (D_00CF0C68[arg0].f0A - 9) / 16 + D_00E2CC08[arg0] + (-1)) {
            D_00CF0C68[arg0].f2C = 8;
            D_00CF0C68[arg0].f10 -= 2;
            D_00E2CC08[arg0]++;
        }
        break;
    case 6:
        if (D_00CF0C68[arg0].f2E & 1) {
        } else {
            D_00CF0C68[arg0].f1A = 1;
            if (D_00CB1088->f70 & 0x1000) {
                if (*arg4 > arg2) {
                    func_0075F9D7();
                }
                (*arg4)--;
            }
            if (D_00CB1088->f70 & 0x4000) {
                if (*arg4 < arg3) {
                    func_0075F9D7();
                }
                (*arg4)++;
            }
            if (*arg4 < arg2) {
                *arg4 = arg2;
            }
            if (*arg4 > arg3) {
                *arg4 = arg3;
            }
            D_00CF0C68[arg0].f24 = 5;
            D_00CF0C68[arg0].f26 = *arg4 * 16 + 6;
            if (D_00CB1088->f80 & 0x20) {
                func_0075F9D7();
                D_00CF0C68[arg0].f2C = 7;
                func_00760FA7(arg0);
            }
        }
        break;
    case 14:
        if (D_00CB1088->f80 & 0x20) {
            func_00760F0E(arg0);
        }
        break;
    case 11:
        if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 12;
            D_00E2C7E8[arg0] = D_00CF0C68[arg0].f16 * 16 + 17;
            D_00CF0C68[arg0].f10 -= 2;
        }
        break;
    case 9:
        func_00760F0E(arg0);
        break;
    case 5:
    case 7:
        if (func_00760FA7(arg0)) {
            D_00CF0C68[arg0].f1A = 0;
            return 1;
        }
        D_00CF0C68[arg0].f1A ^= 1;
    }
    return 0;
}

/* @draft 0x0075F9D7 ff7 func_0075F9D7 */
void func_0075F9D7(void)
{
    func_0073B9CA(1);
}

/* @draft 0x0075F9E6 ff7 func_0075F9E6 */
int func_0075F9E6(s16 arg0, s16 arg1)
{
    if (!D_00E2C760) {
        func_0075EE25(D_0095F780);
        return 1;
    }
    if (D_00CB2010[arg0] != 255) {
        return 0;
    }
    D_00CB2010[arg0] = D_00CB2014;
    D_00CF0C68[arg0].f0C = D_00CF0C68[arg0].f08 / 4;
    D_00CF0C68[arg0].f0E = D_00CF0C68[arg0].f0A / 4;
    if (D_00CF0C68[arg0].f0E < 8) {
        D_00CF0C68[arg0].f0E = 8;
    }
    if (D_00CF0C68[arg0].f0C < 8) {
        D_00CF0C68[arg0].f0C = 8;
    }
    D_00CF0C68[arg0].f10 = 0;
    D_00CF0C68[arg0].f12 = 0;
    D_00CF0C68[arg0].f14 = 0;
    D_00CF0C68[arg0].f16 = 0;
    D_00CF0C68[arg0].f1A = 0;
    D_00CF0C68[arg0].f00 = arg0 * 256 + (int)&D_00E2C808[0].f00;
    D_00E2C808[arg0].f00 = 255;
    D_00E2C7F8[arg0] = (int)D_00E2C760;
    D_00E2C7F8[arg0] += *(u8 *)((char *)D_00E2C760 + arg1 * 2 + 2);
    D_00E2C7F8[arg0] += *(u8 *)((char *)D_00E2C760 + arg1 * 2 + 3) * 256;
    D_00E2C7D8[arg0] = 1;
    D_00E2C7D0[arg0] = 0;
    D_00E2CC08[arg0] = 0;
    D_00E2C7E0[arg0] = 0;
    D_00E2C718[arg0] = 0;
    D_00E2C7C8[arg0] = 0xffff;
    D_00CF0C68[arg0].f2C = 1;
    D_00CB2214++;
    return 0;
}

/* @draft 0x0075FC16 ff7 func_0075FC16 */
void func_0075FC16(s16 arg0)
{
    if (D_00CB2010[arg0] != D_00CB2014) {
    } else {
        D_00CF0C68[arg0].f0C += D_00CF0C68[arg0].f08 / 4;
        if (D_00CF0C68[arg0].f0C < 8) {
            D_00CF0C68[arg0].f0C = 8;
        }
        if (D_00CF0C68[arg0].f0C > D_00CF0C68[arg0].f08) {
            D_00CF0C68[arg0].f0C = D_00CF0C68[arg0].f08;
        }
        D_00CF0C68[arg0].f0E += D_00CF0C68[arg0].f0A / 4;
        if (D_00CF0C68[arg0].f0E < 8) {
            D_00CF0C68[arg0].f0E = 8;
        }
        if (D_00CF0C68[arg0].f0E > D_00CF0C68[arg0].f0A) {
            D_00CF0C68[arg0].f0E = D_00CF0C68[arg0].f0A;
        }
        if (D_00CF0C68[arg0].f0C == D_00CF0C68[arg0].f08 && D_00CF0C68[arg0].f0E == D_00CF0C68[arg0].f0A) {
            D_00CF0C68[arg0].f2C = 2;
        }
    }
}

/* @draft 0x0075FDB2 ff7 func_0075FDB2 */
void func_0075FDB2(s16 arg0)
{
    u16 local_18;
    s16 local_14g;
    s16 local_10e;
    s16 local_Cg;
    u8 *local_8g;
    u16 local_4i;

    if (D_00CB2010[arg0] != D_00CB2014) {
        return;
    }
    if (D_00CF0C68[arg0].f2E & 2) {
        local_10e = 256;
        local_Cg = 1;
    } else {
        if (D_00CB1088->f78 & 0x20) {
            D_00E2C7D8[arg0]++;
            if (D_00E2C7D8[arg0] > 128) {
                D_00E2C7D8[arg0] = 128;
            }
        } else {
            D_00E2C7D8[arg0]--;
            if (D_00E2C7D8[arg0] <= 1) {
                D_00E2C7D8[arg0] = 1;
            }
        }
        if (D_00DB240C < 128) {
            local_10e = (128 - D_00DB240C >> 5) + 2;
            local_Cg = 1;
        } else {
            local_10e = 2;
            local_Cg = (D_00DB240C - 128 >> 5) + 1;
        }
    }
    D_00E2C7D0[arg0] += local_10e + (D_00E2C7D8[arg0] >> 4) * local_Cg;
    while (D_00E2C7D0[arg0] > local_Cg) {
        switch ((u32)*(u8 *)D_00E2C7F8[arg0]) {
        case 255:
            D_00CF0C68[arg0].f2C = 6;
            D_00E2C7D0[arg0] = 0;
            goto L_00760CF4;
        case 231:
            if (D_00CF0C68[arg0].f16 == (D_00CF0C68[arg0].f0A - 9) / 16 + D_00E2CC08[arg0] + (-1)) {
                D_00CF0C68[arg0].f2C = 4;
                D_00E2C7D8[arg0] = 1;
                D_00E2C7D0[arg0] = 0;
                goto L_00760CF4;
            }
            *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00E2C7F8[arg0];
            D_00E2C7F8[arg0]++;
            D_00CF0C68[arg0].f14++;
            D_00CF0C68[arg0].f16++;
            break;
        case 232:
        case 233:
            D_00E2C7F8[arg0]++;
            D_00CF0C68[arg0].f2C = 14;
            D_00E2C7D8[arg0] = 1;
            D_00E2C7D0[arg0] = 0;
            goto L_00760CF4;
        case 234:
        case 235:
        case 236:
        case 237:
        case 238:
        case 239:
        case 240:
        case 241:
        case 242:
            local_4i = *(u8 *)D_00E2C7F8[arg0] - 234;
            local_8g = func_006C1B78(local_4i);
            if (local_8g[D_00E2C7E0[arg0]] == 255 || D_00E2C7E0[arg0] >= 9) {
                D_00E2C7F8[arg0]++;
                D_00E2C7E0[arg0] = 0;
            } else {
                *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = local_8g[D_00E2C7E0[arg0]];
                D_00CF0C68[arg0].f14++;
                D_00E2C7E0[arg0]++;
                D_00CF0C68[arg0].f12++;
                D_00E2C7D0[arg0] -= local_Cg;
            }
            break;
        case 243:
        case 244:
        case 245:
            local_4i = D_00DB1EDA[*(u8 *)D_00E2C7F8[arg0]];
            if (local_4i == 255) {
                if (D_00E2C7E0[arg0] >= 9) {
                    D_00E2C7F8[arg0]++;
                    D_00E2C7E0[arg0] = 0;
                } else {
                    *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = 210;
                    D_00CF0C68[arg0].f14++;
                    D_00E2C7E0[arg0]++;
                    D_00CF0C68[arg0].f12++;
                    D_00E2C7D0[arg0] -= local_Cg;
                }
            } else {
                local_8g = func_006C1B78(local_4i);
                if (local_8g[D_00E2C7E0[arg0]] == 255 || D_00E2C7E0[arg0] >= 9) {
                    D_00E2C7F8[arg0]++;
                    D_00E2C7E0[arg0] = 0;
                } else {
                    *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = local_8g[D_00E2C7E0[arg0]];
                    D_00CF0C68[arg0].f14++;
                    D_00E2C7E0[arg0]++;
                    D_00CF0C68[arg0].f12++;
                    D_00E2C7D0[arg0] -= local_Cg;
                }
            }
            break;
        case 254:
            *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00E2C7F8[arg0];
            D_00E2C7F8[arg0]++;
            D_00CF0C68[arg0].f14++;
            switch ((u32)*(u8 *)D_00E2C7F8[arg0]) {
            case 220:
                D_00CF0C68[arg0].f14--;
                D_00E2C7F8[arg0]++;
                D_00CF0C68[arg0].f2C = 13;
                D_00E2C7D8[arg0] = 1;
                D_00E2C7D0[arg0] = 0;
                goto L_00760CF4;
            case 224:
                D_00CF0C68[arg0].f14--;
                D_00E2C7F8[arg0]++;
                D_00CF0C68[arg0].f2C = 11;
                D_00E2C7D8[arg0] = 1;
                D_00E2C7D0[arg0] = 0;
                goto L_00760CF4;
            case 222:
            case 223:
            case 225:
                D_00CF0C68[arg0].f14--;
                D_00E2C7F8[arg0]--;
                if (D_00E2C7C8[arg0] == -1) {
                    local_4i = func_007610ED(arg0);
                    switch (*(u8 *)((char *)D_00E2C7F8[arg0] + 1)) {
                    case 222:
                        func_00761525(local_4i, (u8 *)(arg0 * 16 + (int)&D_00E2C788[0].f00));
                        break;
                    case 225:
                        func_007615E2(local_4i, (u8 *)(arg0 * 16 + (int)&D_00E2C788[0].f00));
                        break;
                    case 223:
                        func_007616C5(local_4i, (u8 *)(arg0 * 16 + (int)&D_00E2C788[0].f00));
                    }
                    D_00E2C7C8[arg0]++;
                } else if (*(u8 *)((char *)D_00E2C788 + arg0 * 16 + D_00E2C7C8[arg0]) == 255 || D_00E2C7C8[arg0] >= 16) {
                    D_00E2C7F8[arg0] += 2;
                    D_00E2C7C8[arg0] = 0xffff;
                    D_00E2C718[arg0]++;
                } else {
                    *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)((char *)D_00E2C788 + arg0 * 16 + D_00E2C7C8[arg0]);
                    D_00CF0C68[arg0].f14++;
                    D_00E2C7C8[arg0]++;
                    D_00CF0C68[arg0].f12++;
                    D_00E2C7D0[arg0] -= local_Cg;
                }
                break;
            case 226:
                D_00CF0C68[arg0].f14--;
                D_00E2C7F8[arg0]--;
                if (D_00E2C7C8[arg0] == -1) {
                    local_4i = *(u8 *)((char *)D_00E2C7F8[arg0] + 2);
                    local_4i |= *(u8 *)((char *)D_00E2C7F8[arg0] + 3) * 256;
                    local_18 = *(u8 *)((char *)D_00E2C7F8[arg0] + 4);
                    local_18 |= *(u8 *)((char *)D_00E2C7F8[arg0] + 5) * 256;
                    for (local_14g = 0; local_14g < local_18; local_14g++) {
                        *(u8 *)((char *)D_00E2C788 + arg0 * 16 + local_14g) = *(u8 *)((char *)D_00DB1EC4 + local_4i + local_14g);
                    }
                    *(u8 *)((char *)D_00E2C788 + arg0 * 16 + local_14g) = 255;
                    D_00E2C7C8[arg0]++;
                } else if (*(u8 *)((char *)D_00E2C788 + arg0 * 16 + D_00E2C7C8[arg0]) == 255) {
                    D_00E2C7F8[arg0] += 6;
                    D_00E2C7C8[arg0] = 0xffff;
                } else {
                    *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)((char *)D_00E2C788 + arg0 * 16 + D_00E2C7C8[arg0]);
                    D_00CF0C68[arg0].f14++;
                    D_00E2C7C8[arg0]++;
                    D_00CF0C68[arg0].f12++;
                    D_00E2C7D0[arg0] -= local_Cg;
                }
                break;
            case 210:
            case 211:
            case 212:
            case 213:
            case 214:
            case 215:
            case 216:
            case 217:
            case 218:
            case 219:
            case 233:
                *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00E2C7F8[arg0];
                D_00E2C7F8[arg0]++;
                D_00CF0C68[arg0].f14++;
                break;
            case 221:
                D_00CF0C68[arg0].f2C = 3;
                D_00E2C7F8[arg0]++;
                D_00CF0C68[arg0].f14++;
                D_00E2C7F0[arg0] = *(u8 *)D_00E2C7F8[arg0];
                D_00E2C7F8[arg0]++;
                D_00CF0C68[arg0].f14++;
                D_00E2C7F0[arg0] |= *(u8 *)D_00E2C7F8[arg0] * 256;
                D_00E2C7F8[arg0]++;
                D_00CF0C68[arg0].f14++;
                goto L_00760CF4;
            default:
                *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00E2C7F8[arg0];
                D_00E2C7F8[arg0]++;
                D_00CF0C68[arg0].f14++;
                D_00CF0C68[arg0].f12++;
                D_00E2C7D0[arg0] -= local_Cg;
            }
            break;
        case 250:
        case 251:
        case 252:
        case 253:
            *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00E2C7F8[arg0];
            D_00E2C7F8[arg0]++;
            D_00CF0C68[arg0].f14++;
        default:
            *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00E2C7F8[arg0];
            D_00E2C7F8[arg0]++;
            D_00CF0C68[arg0].f14++;
            D_00CF0C68[arg0].f12++;
            D_00E2C7D0[arg0] -= local_Cg;
        }
    }
L_00760CF4:
    *(u8 *)((char *)D_00E2C808 + arg0 * 256 + D_00CF0C68[arg0].f14) = 255;
}

/* @draft 0x00760D99 ff7 func_00760D99 */
void func_00760D99(s16 arg0)
{
    if (D_00CB2010[arg0] != D_00CB2014) {
    } else if (D_00CF0C68[arg0].f10 & 0xf) {
        D_00CF0C68[arg0].f10 -= 2;
    } else {
        D_00CF0C68[arg0].f2C = 2;
    }
}

/* @draft 0x00760DFF ff7 func_00760DFF */
void func_00760DFF(s16 arg0)
{
    if (D_00CB2010[arg0] != D_00CB2014) {
    } else if (D_00CF0C68[arg0].f10 + D_00E2C7E8[arg0] > 0) {
        D_00CF0C68[arg0].f10 -= D_00E2C7D8[arg0] >> 2;
        if (D_00CB1088->f78 & 0x20) {
            D_00E2C7D8[arg0]++;
            if (D_00E2C7D8[arg0] > 128) {
                D_00E2C7D8[arg0] = 128;
            }
        } else {
            D_00E2C7D8[arg0]--;
            if (D_00E2C7D8[arg0] <= 1) {
                D_00E2C7D8[arg0] = 1;
            }
        }
    } else {
        D_00CF0C68[arg0].f2C = 9;
    }
}

/* @draft 0x00760F0E ff7 func_00760F0E */
void func_00760F0E(s16 arg0)
{
    if (D_00CB2010[arg0] != D_00CB2014) {
    } else {
        D_00CF0C68[arg0].f14 = 0;
        D_00CF0C68[arg0].f12 = 0;
        D_00CF0C68[arg0].f10 = 0;
        D_00CF0C68[arg0].f16 = 0;
        D_00CF0C68[arg0].f2C = 2;
        D_00E2C808[arg0].f00 = 255;
        D_00E2CC08[arg0] = 0;
        D_00E2C7D8[arg0] = 1;
    }
}

/* @draft 0x00760FA7 ff7 func_00760FA7 */
int func_00760FA7(s16 arg0)
{
    if (D_00CB2010[arg0] != D_00CB2014) {
        return 1;
    }
    if (D_00CF0C68[arg0].f0C < 8) {
        D_00CF0C68[arg0].f0C = 8;
    } else {
        D_00CF0C68[arg0].f0C -= D_00CF0C68[arg0].f08 / 4;
    }
    if (D_00CF0C68[arg0].f0E < 8) {
        D_00CF0C68[arg0].f0E = 8;
    } else {
        D_00CF0C68[arg0].f0E -= D_00CF0C68[arg0].f0A / 4;
    }
    if (D_00CF0C68[arg0].f0C <= 8 && D_00CF0C68[arg0].f0E <= 8) {
        D_00CF0C68[arg0].f12 = 0;
        D_00CF0C68[arg0].f2C = 0;
        D_00CB2010[arg0] = 255;
        D_00CB2214--;
        return 1;
    }
    return 0;
}

/* @draft 0x007610ED ff7 func_007610ED */
s16 func_007610ED(s16 arg0)
{
    s16 local_8a;
    u16 local_4i;

    switch ((u32)*(u8 *)((char *)D_00E2C768 + arg0 * 8 + D_00E2C718[arg0])) {
    case 0:
        local_8a = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2);
        break;
    case 1:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2);
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 2:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2);
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 3:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2) + 256;
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 4:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2) + 256;
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 11:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2) + 512;
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 12:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2) + 512;
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 13:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2) + 768;
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 15:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2) + 0x400;
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 14:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2) + 768;
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 7:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2) + 0x400;
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 5:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2);
        local_8a = D_00CB2B80[local_4i];
        break;
    case 6:
        local_4i = *(s16 *)((char *)D_00E2C720 + arg0 * 16 + D_00E2C718[arg0] * 2);
        local_8a = D_00CB2B80[local_4i];
        local_8a |= D_00CB2B81[local_4i] * 256;
        break;
    default:
        local_8a = 0;
    }
    return local_8a;
}

/* @draft 0x00761525 ff7 func_00761525 */
void func_00761525(u16 arg0, u8 *arg1)
{
    int local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_10i = 0;
    local_Cd = 0x2710;
    for (local_8e = 0; local_Cd > 1; local_Cd = local_Cd / 10) {
        local_4i = arg0 / local_Cd;
        if (local_10i || local_4i) {
            local_10i = 1;
            arg1[local_8e] = D_0095F770[local_4i];
            local_8e++;
        }
        arg0 -= local_4i * local_Cd;
    }
    arg1[local_8e] = D_0095F770[arg0];
    arg1[local_8e + 1] = 255;
}

/* @draft 0x007615E2 ff7 func_007615E2 */
void func_007615E2(u16 arg0, u8 *arg1)
{
    int local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_10i = 0;
    local_Cd = 0x2710;
    for (local_8e = 0; local_Cd > 1; local_Cd = local_Cd / 10) {
        local_4i = arg0 / local_Cd;
        if (local_10i || local_4i) {
            local_10i = 1;
            arg1[local_8e] = D_0095F770[local_4i];
            local_8e++;
        } else if (!local_10i) {
            arg1[local_8e] = 63;
            local_8e++;
        }
        arg0 -= local_4i * local_Cd;
    }
    arg1[local_8e] = D_0095F770[arg0];
    arg1[local_8e + 1] = 255;
}

/* @draft 0x007616C5 ff7 func_007616C5 */
void func_007616C5(u16 arg0, u8 *arg1)
{
    int local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_10i = 0;
    local_Cd = 0x1000;
    for (local_8e = 0; local_Cd > 1; local_Cd = local_Cd / 16) {
        local_4i = arg0 / local_Cd;
        if (local_10i || local_4i) {
            local_10i = 1;
            arg1[local_8e] = D_0095F770[local_4i];
            local_8e++;
        }
        arg0 -= local_4i * local_Cd;
    }
    arg1[local_8e] = D_0095F770[arg0];
    arg1[local_8e + 1] = 255;
}

/* @draft 0x00761783 ff7 func_00761783 */
int func_00761783(s16 arg0)
{
    P_00E2C760 *local_14i;
    s16 local_10d;
    s16 local_Cf;
    u8 *local_8f;
    s16 local_4i;

    if (!D_00E2C760) {
        func_0075EE25("No mes data!");
        return 0;
    }
    local_14i = D_00E2C760;
    *(int *)&local_14i += *(u8 *)((char *)D_00E2C760 + arg0 * 2 + 2);
    *(int *)&local_14i += *(u8 *)((char *)D_00E2C760 + arg0 * 2 + 3) * 256;
    local_10d = 0;
    local_Cf = 0;
    while (local_Cf < 23) {
        switch (local_14i->f00) {
        case 255:
            goto L_007618F9;
        case 234:
        case 235:
        case 236:
        case 237:
        case 238:
        case 239:
        case 240:
        case 241:
        case 242:
            local_4i = local_14i->f00 - 234;
            local_8f = func_006C1B78(local_4i);
            if (local_8f[local_10d] == 255 || local_10d >= 9) {
                (*(int *)&local_14i)++;
                local_10d = 0;
            } else {
                D_00DB222C[local_Cf] = local_8f[local_10d];
                local_10d++;
                local_Cf++;
            }
            break;
        case 250:
        case 251:
        case 252:
        case 253:
        case 254:
            D_00DB222C[local_Cf] = local_14i->f00;
            (*(int *)&local_14i)++;
            local_Cf++;
        default:
            D_00DB222C[local_Cf] = local_14i->f00;
            (*(int *)&local_14i)++;
            local_Cf++;
        }
    }
L_007618F9:
    D_00DB222C[local_Cf] = 255;
    return 1;
}

/* @draft 0x00761937 ff7 func_00761937 */
void func_00761937(s16 arg0, s16 arg1)
{
    P_00E2C760 *local_Cb;
    s16 local_8;
    u8 *local_4i;

    if (!D_00E2C760) {
        func_0075EE25("No mes data!");
    } else {
        local_Cb = D_00E2C760;
        *(int *)&local_Cb += *(u8 *)((char *)D_00E2C760 + arg1 * 2 + 2);
        *(int *)&local_Cb += *(u8 *)((char *)D_00E2C760 + arg1 * 2 + 3) * 256;
        local_8 = 0;
        local_4i = func_006C1B78(arg0);
        while (local_Cb->f00 != 255) {
            *local_4i = local_Cb->f00;
            local_4i++;
            (*(int *)&local_Cb)++;
            local_8++;
        }
        if (local_8 < 9) {
            *local_4i = 255;
        }
    }
}
