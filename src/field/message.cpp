#include "game.h"

/* @draft 0x006308B0 ff7 func_006308B0 */
void func_006308B0(void)
{
    int local_4i;

    D_00CB2214 = 0;
    for (local_4i = 0; local_4i < 4; local_4i++) {
        func_00630954(local_4i);
    }
    if (*(u16 *)((char *)D_00CB0C98 + 4)) {
        D_00CB1F98 = (P_00CB1F98 *)((int)D_00CB0C98 + *(u16 *)((char *)D_00CB0C98 + 4));
    } else {
        D_00CB1F98 = 0;
    }
}

/* @draft 0x0063091A ff7 func_0063091A */
void func_0063091A(void)
{
    if (*(u16 *)((char *)D_00CB0C98 + 4)) {
        D_00CB1F98 = (P_00CB1F98 *)((int)D_00CB0C98 + *(u16 *)((char *)D_00CB0C98 + 4));
    } else {
        D_00CB1F98 = 0;
    }
}

/* @draft 0x00630954 ff7 func_00630954 */
void func_00630954(s16 arg0)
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
    D_00CF0C68[arg0].f0A = 74;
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
        *(u8 *)((char *)D_00CB1290 + local_4i + arg0 * 8) = 0;
        *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + local_4i * 2) = 0;
    }
    D_00CB0C90[arg0] = 0;
}

/* @draft 0x00630AAD ff7 func_00630AAD */
int func_00630AAD(s16 arg0)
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

/* @draft 0x00630B33 ff7 func_00630B33 */
void func_00630B33(s16 arg0, s16 arg1, s16 arg2)
{
    D_00CF0C68[arg0].f19 = arg1;
    D_00CF0C68[arg0].f2E = arg2;
}

/* @draft 0x00630B5A ff7 func_00630B5A */
void func_00630B5A(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00CF0C68[local_4i].f2C = 0;
        D_00CF0C68[local_4i].f12 = 0;
        D_00CB2010[local_4i] = 255;
        D_00CB0C90[local_4i] = 0;
    }
    D_00CB2214 = 0;
}

/* @draft 0x00630BB8 ff7 func_00630BB8 */
void func_00630BB8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4)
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

/* @draft 0x00630C64 ff7 func_00630C64 */
void func_00630C64(s16 arg0, s16 arg1, s16 arg2)
{
    D_00CF0C68[arg0].f04 += arg1;
    D_00CF0C68[arg0].f06 += arg2;
}

/* @draft 0x00630CA9 ff7 func_00630CA9 */
void func_00630CA9(s16 arg0, s16 arg1)
{
    D_00CF0C68[arg0].f0A = arg1;
}

/* @draft 0x00630CC0 ff7 func_00630CC0 */
int func_00630CC0(u8 arg0, u8 arg1)
{
    switch (D_00CF0C68[arg0].f2C) {
    case 0:
        if (func_006314F6(arg0, arg1)) {
            return 1;
        }
        break;
    case 1:
        func_00631719(arg0);
        break;
    case 2:
        func_006318B5(arg0);
        break;
    case 8:
        func_00632C1A(arg0);
        break;
    case 12:
        func_00632C80(arg0);
        break;
    case 13:
        if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 2;
        }
        break;
    case 3:
        if (!D_00CB0C90[arg0]) {
            D_00CF0C68[arg0].f2C = 2;
        } else {
            D_00CB0C90[arg0]--;
        }
        break;
    case 4:
        if (D_00CB1088->f80 & 0x20 && D_00CF0C68[arg0].f16 == (D_00CF0C68[arg0].f0A - 9) / 16 + D_00CB1F18[arg0] + (-1)) {
            D_00CF0C68[arg0].f2C = 8;
            D_00CF0C68[arg0].f10 -= 2;
            D_00CB1F18[arg0]++;
        }
        break;
    case 6:
        if (D_00CF0C68[arg0].f2E & 1) {
        } else if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 7;
            func_00632E28(arg0);
        }
        break;
    case 14:
        if (D_00CB1088->f80 & 0x20) {
            func_00632D8F(arg0);
        }
        break;
    case 11:
        if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 12;
            D_00CB2B78[arg0] = D_00CF0C68[arg0].f16 * 16 + 17;
            D_00CF0C68[arg0].f10 -= 2;
        }
        break;
    case 9:
        func_00632D8F(arg0);
        break;
    case 5:
    case 7:
        if (func_00632E28(arg0)) {
            return 1;
        }
    }
    return 0;
}

/* @draft 0x00631011 ff7 func_00631011 */
int func_00631011(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s16 *arg4)
{
    switch (D_00CF0C68[arg0].f2C) {
    case 0:
        if (func_006314F6(arg0, arg1)) {
            return 1;
        }
        break;
    case 1:
        func_00631719(arg0);
        break;
    case 2:
        func_006318B5(arg0);
        break;
    case 8:
        func_00632C1A(arg0);
        break;
    case 12:
        func_00632C80(arg0);
        break;
    case 13:
        if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 2;
        }
        break;
    case 3:
        if (!D_00CB0C90[arg0]) {
            D_00CF0C68[arg0].f2C = 2;
        } else {
            D_00CB0C90[arg0]--;
        }
        break;
    case 4:
        if (D_00CB1088->f80 & 0x20 && D_00CF0C68[arg0].f16 == (D_00CF0C68[arg0].f0A - 9) / 16 + D_00CB1F18[arg0] + (-1)) {
            D_00CF0C68[arg0].f2C = 8;
            D_00CF0C68[arg0].f10 -= 2;
            D_00CB1F18[arg0]++;
        }
        break;
    case 6:
        if (D_00CF0C68[arg0].f2E & 1) {
        } else {
            D_00CF0C68[arg0].f1A = 1;
            if (D_00CB1088->f70 & 0x1000) {
                if (*arg4 > arg2) {
                    func_00631497();
                }
                (*arg4)--;
            }
            if (D_00CB1088->f70 & 0x4000) {
                if (*arg4 < arg3) {
                    func_00631497();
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
                func_00631497();
                D_00CF0C68[arg0].f2C = 7;
                func_00632E28(arg0);
            }
        }
        break;
    case 14:
        if (D_00CB1088->f80 & 0x20) {
            func_00632D8F(arg0);
        }
        break;
    case 11:
        if (D_00CB1088->f80 & 0x20) {
            D_00CF0C68[arg0].f2C = 12;
            D_00CB2B78[arg0] = D_00CF0C68[arg0].f16 * 16 + 17;
            D_00CF0C68[arg0].f10 -= 2;
        }
        break;
    case 9:
        func_00632D8F(arg0);
        break;
    case 5:
    case 7:
        if (func_00632E28(arg0)) {
            D_00CF0C68[arg0].f1A = 0;
            return 1;
        }
        D_00CF0C68[arg0].f1A ^= 1;
    }
    return 0;
}

/* @draft 0x00631497 ff7 func_00631497 */
void func_00631497(void)
{
    func_0061372D();
    D_00CF15C8->f00 = 48;
    D_00CF15C8->f04 = 1;
    D_00CF15C8->f08 = 64;
    func_00736F40(D_00CF15C8->f00, D_00CF15C8->f04, D_00CF15C8->f08, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x006314F6 ff7 func_006314F6 */
int func_006314F6(s16 arg0, s16 arg1)
{
    if (!D_00CB1F98) {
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
    D_00CF0C68[arg0].f00 = arg0 * 256 + (int)&D_00CB1AD8[0].f00;
    D_00CB1AD8[arg0].f00 = 255;
    D_00CB0C28[arg0] = (int)D_00CB1F98;
    D_00CB0C28[arg0] += *(u8 *)((char *)D_00CB1F98 + arg1 * 2 + 2);
    D_00CB0C28[arg0] += *(u8 *)((char *)D_00CB1F98 + arg1 * 2 + 3) * 256;
    D_00CB0CA0[arg0] = 1;
    D_00CB1AC8[arg0] = 0;
    D_00CB1F18[arg0] = 0;
    D_00CB0CE0[arg0] = 0;
    D_00CB2570[arg0] = 0;
    D_00CB12B0[arg0] = 0xffff;
    D_00CF0C68[arg0].f2C = 1;
    D_00CB2214++;
    return 0;
}

/* @draft 0x00631719 ff7 func_00631719 */
void func_00631719(s16 arg0)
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

/* @draft 0x006318B5 ff7 func_006318B5 */
void func_006318B5(s16 arg0)
{
    u16 local_1Ck;
    s16 local_18f;
    s16 local_14d;
    s16 local_10c;
    int local_Ch;
    u8 *local_8g;
    u16 local_4i;

    local_Ch = 0;
    if (D_00CB2010[arg0] != D_00CB2014) {
        return;
    }
    if (D_00CF0C68[arg0].f2E & 2) {
        local_14d = 256;
        local_10c = 1;
    } else {
        if (D_00CB1088->f78 & 0x20) {
            D_00CB0CA0[arg0]++;
            if (D_00CB0CA0[arg0] > 128) {
                D_00CB0CA0[arg0] = 128;
            }
        } else {
            D_00CB0CA0[arg0]--;
            if (D_00CB0CA0[arg0] <= 1) {
                D_00CB0CA0[arg0] = 1;
            }
        }
        if (D_00DB240C < 128) {
            local_14d = (128 - D_00DB240C >> 5) + 2;
            local_10c = 1;
        } else {
            local_14d = 2;
            local_10c = (D_00DB240C - 128 >> 5) + 1;
        }
    }
    D_00CB1AC8[arg0] += local_14d + (D_00CB0CA0[arg0] >> 4) * local_10c;
    while (D_00CB1AC8[arg0] > local_10c) {
        switch ((u32)*(u8 *)D_00CB0C28[arg0]) {
        case 255:
            D_00CF0C68[arg0].f2C = 6;
            D_00CB1AC8[arg0] = 0;
            goto L_00632B5A;
        case 231:
            if (D_00CF0C68[arg0].f16 == (D_00CF0C68[arg0].f0A - 9) / 16 + D_00CB1F18[arg0] + (-1)) {
                D_00CF0C68[arg0].f2C = 4;
                D_00CB0CA0[arg0] = 1;
                D_00CB1AC8[arg0] = 0;
                goto L_00632B5A;
            }
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00CB0C28[arg0];
            D_00CB0C28[arg0]++;
            D_00CF0C68[arg0].f14++;
            D_00CF0C68[arg0].f16++;
            break;
        case 232:
        case 233:
            D_00CB0C28[arg0]++;
            D_00CF0C68[arg0].f2C = 14;
            D_00CB0CA0[arg0] = 1;
            D_00CB1AC8[arg0] = 0;
            goto L_00632B5A;
        case 225:
            D_00CB0C28[arg0]++;
            for (local_18f = 0; local_18f < 4; local_18f++) {
                *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 0;
                D_00CF0C68[arg0].f14++;
                D_00CF0C68[arg0].f12++;
            }
            break;
        case 224:
            D_00CB0C28[arg0]++;
            for (local_18f = 0; local_18f < 10; local_18f++) {
                *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 0;
                D_00CF0C68[arg0].f14++;
                D_00CF0C68[arg0].f12++;
            }
            break;
        case 226:
            D_00CB0C28[arg0]++;
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 12;
            D_00CF0C68[arg0].f14++;
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 0;
            D_00CF0C68[arg0].f14++;
            D_00CF0C68[arg0].f12 += 2;
            break;
        case 227:
            D_00CB0C28[arg0]++;
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 14;
            D_00CF0C68[arg0].f14++;
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 2;
            D_00CF0C68[arg0].f14++;
            D_00CF0C68[arg0].f12 += 2;
            break;
        case 228:
            D_00CB0C28[arg0]++;
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 169;
            D_00CF0C68[arg0].f14++;
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 2;
            D_00CF0C68[arg0].f14++;
            D_00CF0C68[arg0].f12 += 2;
            break;
        case 234:
        case 235:
        case 236:
        case 237:
        case 238:
        case 239:
        case 240:
        case 241:
        case 242:
            local_4i = *(u8 *)D_00CB0C28[arg0] - 234;
            local_8g = func_006C1B78(local_4i);
            if (local_8g[D_00CB0CE0[arg0]] == 255 || D_00CB0CE0[arg0] >= 9) {
                D_00CB0C28[arg0]++;
                D_00CB0CE0[arg0] = 0;
            } else {
                *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = local_8g[D_00CB0CE0[arg0]];
                D_00CF0C68[arg0].f14++;
                D_00CB0CE0[arg0]++;
                D_00CF0C68[arg0].f12++;
                D_00CB1AC8[arg0] -= local_10c;
            }
            break;
        case 243:
        case 244:
        case 245:
            local_4i = D_00DB1EDA[*(u8 *)D_00CB0C28[arg0]];
            if (local_4i == 255) {
                if (D_00CB0CE0[arg0] >= 9) {
                    D_00CB0C28[arg0]++;
                    D_00CB0CE0[arg0] = 0;
                } else {
                    *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 169;
                    D_00CF0C68[arg0].f14++;
                    D_00CB0CE0[arg0]++;
                    D_00CF0C68[arg0].f12++;
                    D_00CB1AC8[arg0] -= local_10c;
                }
            } else {
                local_8g = func_006C1B78(local_4i);
                if (local_8g[D_00CB0CE0[arg0]] == 255 || D_00CB0CE0[arg0] >= 9) {
                    D_00CB0C28[arg0]++;
                    D_00CB0CE0[arg0] = 0;
                } else {
                    *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = local_8g[D_00CB0CE0[arg0]];
                    D_00CF0C68[arg0].f14++;
                    D_00CB0CE0[arg0]++;
                    D_00CF0C68[arg0].f12++;
                    D_00CB1AC8[arg0] -= local_10c;
                }
            }
            break;
        case 254:
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00CB0C28[arg0];
            D_00CB0C28[arg0]++;
            D_00CF0C68[arg0].f14++;
            switch ((u32)*(u8 *)D_00CB0C28[arg0]) {
            case 220:
                D_00CF0C68[arg0].f14--;
                D_00CB0C28[arg0]++;
                D_00CF0C68[arg0].f2C = 13;
                D_00CB0CA0[arg0] = 1;
                D_00CB1AC8[arg0] = 0;
                goto L_00632B5A;
            case 224:
                D_00CF0C68[arg0].f14--;
                D_00CB0C28[arg0]++;
                D_00CF0C68[arg0].f2C = 11;
                D_00CB0CA0[arg0] = 1;
                D_00CB1AC8[arg0] = 0;
                goto L_00632B5A;
            case 222:
            case 223:
            case 225:
                D_00CF0C68[arg0].f14--;
                D_00CB0C28[arg0]--;
                if (D_00CB12B0[arg0] == -1) {
                    local_4i = func_00632F6B(arg0);
                    switch (*(u8 *)((char *)D_00CB0C28[arg0] + 1)) {
                    case 222:
                        func_006333A3(local_4i, (u8 *)(arg0 * 16 + (int)&D_00CB1250[0].f00));
                        break;
                    case 225:
                        func_00633460(local_4i, (u8 *)(arg0 * 16 + (int)&D_00CB1250[0].f00));
                        break;
                    case 223:
                        func_00633543(local_4i, (u8 *)(arg0 * 16 + (int)&D_00CB1250[0].f00));
                    }
                    D_00CB12B0[arg0]++;
                } else if (*(u8 *)((char *)D_00CB1250 + arg0 * 16 + D_00CB12B0[arg0]) == 255 || D_00CB12B0[arg0] >= 16) {
                    D_00CB0C28[arg0] += 2;
                    D_00CB12B0[arg0] = 0xffff;
                    D_00CB2570[arg0]++;
                } else {
                    *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)((char *)D_00CB1250 + arg0 * 16 + D_00CB12B0[arg0]);
                    D_00CF0C68[arg0].f14++;
                    D_00CB12B0[arg0]++;
                    D_00CF0C68[arg0].f12++;
                    D_00CB1AC8[arg0] -= local_10c;
                }
                break;
            case 226:
                D_00CF0C68[arg0].f14--;
                D_00CB0C28[arg0]--;
                if (D_00CB12B0[arg0] == -1) {
                    local_4i = *(u8 *)((char *)D_00CB0C28[arg0] + 2);
                    local_4i |= *(u8 *)((char *)D_00CB0C28[arg0] + 3) * 256;
                    local_1Ck = *(u8 *)((char *)D_00CB0C28[arg0] + 4);
                    local_1Ck |= *(u8 *)((char *)D_00CB0C28[arg0] + 5) * 256;
                    for (local_18f = 0; local_18f < local_1Ck; local_18f++) {
                        *(u8 *)((char *)D_00CB1250 + arg0 * 16 + local_18f) = *(u8 *)((char *)D_00DB1EC4 + local_4i + local_18f);
                    }
                    *(u8 *)((char *)D_00CB1250 + arg0 * 16 + local_18f) = 255;
                    D_00CB12B0[arg0]++;
                } else if (*(u8 *)((char *)D_00CB1250 + arg0 * 16 + D_00CB12B0[arg0]) == 255) {
                    D_00CB0C28[arg0] += 6;
                    D_00CB12B0[arg0] = 0xffff;
                } else {
                    *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)((char *)D_00CB1250 + arg0 * 16 + D_00CB12B0[arg0]);
                    D_00CF0C68[arg0].f14++;
                    D_00CB12B0[arg0]++;
                    D_00CF0C68[arg0].f12++;
                    D_00CB1AC8[arg0] -= local_10c;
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
                *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00CB0C28[arg0];
                D_00CB0C28[arg0]++;
                D_00CF0C68[arg0].f14++;
                break;
            case 221:
                D_00CF0C68[arg0].f2C = 3;
                D_00CB0C28[arg0]++;
                D_00CF0C68[arg0].f14++;
                D_00CB0C90[arg0] = *(u8 *)D_00CB0C28[arg0];
                D_00CB0C28[arg0]++;
                D_00CF0C68[arg0].f14++;
                D_00CB0C90[arg0] |= *(u8 *)D_00CB0C28[arg0] * 256;
                D_00CB0C28[arg0]++;
                D_00CF0C68[arg0].f14++;
                goto L_00632B5A;
            default:
                *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00CB0C28[arg0];
                D_00CB0C28[arg0]++;
                D_00CF0C68[arg0].f14++;
                D_00CF0C68[arg0].f12++;
                D_00CB1AC8[arg0] -= local_10c;
            }
            break;
        case 250:
        case 251:
        case 252:
        case 253:
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00CB0C28[arg0];
            D_00CB0C28[arg0]++;
            D_00CF0C68[arg0].f14++;
        default:
            *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = *(u8 *)D_00CB0C28[arg0];
            D_00CB0C28[arg0]++;
            D_00CF0C68[arg0].f14++;
            D_00CF0C68[arg0].f12++;
            D_00CB1AC8[arg0] -= local_10c;
        }
    }
L_00632B5A:
    *(u8 *)((char *)D_00CB1AD8 + arg0 * 256 + D_00CF0C68[arg0].f14) = 255;
}

/* @draft 0x00632C1A ff7 func_00632C1A */
void func_00632C1A(s16 arg0)
{
    if (D_00CB2010[arg0] != D_00CB2014) {
    } else if (D_00CF0C68[arg0].f10 & 0xf) {
        D_00CF0C68[arg0].f10 -= 2;
    } else {
        D_00CF0C68[arg0].f2C = 2;
    }
}

/* @draft 0x00632C80 ff7 func_00632C80 */
void func_00632C80(s16 arg0)
{
    if (D_00CB2010[arg0] != D_00CB2014) {
    } else if (D_00CF0C68[arg0].f10 + D_00CB2B78[arg0] > 0) {
        D_00CF0C68[arg0].f10 -= D_00CB0CA0[arg0] >> 2;
        if (D_00CB1088->f78 & 0x20) {
            D_00CB0CA0[arg0]++;
            if (D_00CB0CA0[arg0] > 128) {
                D_00CB0CA0[arg0] = 128;
            }
        } else {
            D_00CB0CA0[arg0]--;
            if (D_00CB0CA0[arg0] <= 1) {
                D_00CB0CA0[arg0] = 1;
            }
        }
    } else {
        D_00CF0C68[arg0].f2C = 9;
    }
}

/* @draft 0x00632D8F ff7 func_00632D8F */
void func_00632D8F(s16 arg0)
{
    if (D_00CB2010[arg0] != D_00CB2014) {
    } else {
        D_00CF0C68[arg0].f14 = 0;
        D_00CF0C68[arg0].f12 = 0;
        D_00CF0C68[arg0].f10 = 0;
        D_00CF0C68[arg0].f16 = 0;
        D_00CF0C68[arg0].f2C = 2;
        D_00CB1AD8[arg0].f00 = 255;
        D_00CB1F18[arg0] = 0;
        D_00CB0CA0[arg0] = 1;
    }
}

/* @draft 0x00632E28 ff7 func_00632E28 */
int func_00632E28(s16 arg0)
{
    if (D_00CB2010[arg0] != D_00CB2014) {
        return 0;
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

/* @draft 0x00632F6B ff7 func_00632F6B */
s16 func_00632F6B(s16 arg0)
{
    s16 local_8a;
    u16 local_4i;

    switch ((u32)*(u8 *)((char *)D_00CB1290 + arg0 * 8 + D_00CB2570[arg0])) {
    case 0:
        local_8a = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2);
        break;
    case 1:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2);
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 2:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2);
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 3:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2) + 256;
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 4:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2) + 256;
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 11:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2) + 512;
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 12:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2) + 512;
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 13:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2) + 768;
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 15:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2) + 0x400;
        local_8a = D_00DB1EC4[local_4i];
        break;
    case 14:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2) + 768;
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 7:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2) + 0x400;
        local_8a = D_00DB1EC4[local_4i];
        local_8a |= D_00DB1EC5[local_4i] * 256;
        break;
    case 5:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2);
        local_8a = D_00CB2B80[local_4i];
        break;
    case 6:
        local_4i = *(s16 *)((char *)D_00CB1F50 + arg0 * 16 + D_00CB2570[arg0] * 2);
        local_8a = D_00CB2B80[local_4i];
        local_8a |= D_00CB2B81[local_4i] * 256;
        break;
    default:
        local_8a = 0;
    }
    return local_8a;
}

/* @draft 0x006333A3 ff7 func_006333A3 */
void func_006333A3(u16 arg0, u8 *arg1)
{
    int local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_10i = 0;
    local_8e = 0x2710;
    for (local_Cd = 0; local_8e > 1; local_8e = local_8e / 10) {
        local_4i = arg0 / local_8e;
        if (local_10i || local_4i) {
            local_10i = 1;
            arg1[local_Cd] = D_008FBAA0[local_4i];
            local_Cd++;
        }
        arg0 -= local_4i * local_8e;
    }
    arg1[local_Cd] = D_008FBAA0[arg0];
    arg1[local_Cd + 1] = 255;
}

/* @draft 0x00633460 ff7 func_00633460 */
void func_00633460(u16 arg0, u8 *arg1)
{
    int local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_10i = 0;
    local_8e = 0x2710;
    for (local_Cd = 0; local_8e > 1; local_8e = local_8e / 10) {
        local_4i = arg0 / local_8e;
        if (local_10i || local_4i) {
            local_10i = 1;
            arg1[local_Cd] = D_008FBAA0[local_4i];
            local_Cd++;
        } else if (!local_10i) {
            arg1[local_Cd] = 0;
            local_Cd++;
        }
        arg0 -= local_4i * local_8e;
    }
    arg1[local_Cd] = D_008FBAA0[arg0];
    arg1[local_Cd + 1] = 255;
}

/* @draft 0x00633543 ff7 func_00633543 */
void func_00633543(u16 arg0, u8 *arg1)
{
    int local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_10i = 0;
    local_8e = 0x1000;
    for (local_Cd = 0; local_8e > 1; local_8e = local_8e / 16) {
        local_4i = arg0 / local_8e;
        if (local_10i || local_4i) {
            local_10i = 1;
            arg1[local_Cd] = D_008FBAA0[local_4i];
            local_Cd++;
        }
        arg0 -= local_4i * local_8e;
    }
    arg1[local_Cd] = D_008FBAA0[arg0];
    arg1[local_Cd + 1] = 255;
}

/* @draft 0x00633601 ff7 func_00633601 */
int func_00633601(s16 arg0)
{
    P_00CB1F98 *local_18;
    s16 local_14g;
    s16 local_10e;
    int local_Cg;
    u8 *local_8g;
    s16 local_4i;

    local_Cg = 0;
    if (!D_00CB1F98) {
        return 0;
    }
    local_18 = D_00CB1F98;
    *(int *)&local_18 += *(u8 *)((char *)D_00CB1F98 + arg0 * 2 + 2);
    *(int *)&local_18 += *(u8 *)((char *)D_00CB1F98 + arg0 * 2 + 3) * 256;
    local_14g = 0;
    local_10e = 0;
    while (local_10e < 23) {
        switch (local_18->f00) {
        case 255:
            goto L_00633827;
        case 226:
            (*(int *)&local_18)++;
            D_00DB222C[local_10e] = 12;
            local_10e++;
            D_00DB222C[local_10e] = 0;
            local_10e++;
            break;
        case 227:
            (*(int *)&local_18)++;
            D_00DB222C[local_10e] = 14;
            local_10e++;
            D_00DB222C[local_10e] = 2;
            local_10e++;
            break;
        case 228:
            (*(int *)&local_18)++;
            D_00DB222C[local_10e] = 169;
            local_10e++;
            D_00DB222C[local_10e] = 2;
            local_10e++;
            break;
        case 234:
        case 235:
        case 236:
        case 237:
        case 238:
        case 239:
        case 240:
        case 241:
        case 242:
            local_4i = local_18->f00 - 234;
            local_8g = func_006C1B78(local_4i);
            if (local_8g[local_14g] == 255 || local_14g >= 9) {
                (*(int *)&local_18)++;
                local_14g = 0;
            } else {
                D_00DB222C[local_10e] = local_8g[local_14g];
                local_14g++;
                local_10e++;
            }
            break;
        case 250:
        case 251:
        case 252:
        case 253:
        case 254:
            D_00DB222C[local_10e] = local_18->f00;
            (*(int *)&local_18)++;
            local_10e++;
            break;
        default:
            D_00DB222C[local_10e] = local_18->f00;
            (*(int *)&local_18)++;
            local_10e++;
        }
    }
L_00633827:
    D_00DB222C[local_10e] = 255;
    return 1;
}

/* @draft 0x00633879 ff7 func_00633879 */
void func_00633879(s16 arg0, s16 arg1)
{
    P_00CB1F98 *local_Cb;
    s16 local_8;
    u8 *local_4i;

    if (!D_00CB1F98) {
    } else {
        local_Cb = D_00CB1F98;
        *(int *)&local_Cb += *(u8 *)((char *)D_00CB1F98 + arg1 * 2 + 2);
        *(int *)&local_Cb += *(u8 *)((char *)D_00CB1F98 + arg1 * 2 + 3) * 256;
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
