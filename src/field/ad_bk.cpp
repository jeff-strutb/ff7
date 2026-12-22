#include "game.h"

/* @draft 0x00642600 ff7 func_00642600 */
void func_00642600(void)
{
    D_00CF1508 = 0;
    D_00CF150A = 0;
    D_00CF1520 = 4;
    D_00CF1522 = 0;
    D_00CF1524 = 0;
    D_00CF150C = 0;
    D_00CF1524 = 0;
    if (D_00CF1504) {
        func_0065F610((int)D_00CF1504, "C:\\FF7\\field\\src\\ad_bk.cpp", 58);
        D_00CF1504 = 0;
    }
    D_00CF14A8 = 0;
    D_00CF14AA = 0;
    D_00CF14AC = 0;
    D_00CF14B4 = 0;
    if (D_00CF14B0) {
        func_0065F610((int)D_00CF14B0, "C:\\FF7\\field\\src\\ad_bk.cpp", 68);
        D_00CF14B0 = 0;
    }
    D_00CF153C = 0;
    D_00CF153E = 0;
    D_00CF1540 = 0;
    D_00CF1548 = 0;
    D_00CF1554 = 0;
    D_00CF1558 = 0;
    if (D_00CF1544) {
        func_0065F610((int)D_00CF1544, "C:\\FF7\\field\\src\\ad_bk.cpp", 79);
        D_00CF1544 = 0;
    }
    D_00CF14D4 = 0;
    D_00CF14D6 = 0;
    D_00CF14D8 = 0;
    D_00CF14E0 = 1;
    D_00CF14EC = 0;
    D_00CF14F0 = 0;
    if (D_00CF14DC) {
        func_0065F610((int)D_00CF14DC, "C:\\FF7\\field\\src\\ad_bk.cpp", 92);
        D_00CF14DC = 0;
    }
}

/* @draft 0x0064277D ff7 func_0064277D */
void func_0064277D(void)
{
    u16 local_4i;

    if (!D_00CF14B4) {
    } else {
        if (D_00CF0B10) {
            func_0065F610((int)D_00CF0B10, "C:\\FF7\\field\\src\\ad_bk.cpp", 106);
            D_00CF0B10 = 0;
        }
        if (D_00CF14B0) {
            for (local_4i = 0; local_4i < D_00CF14AC; local_4i++) {
                *(int *)((char *)D_00CF14B0 + local_4i * 4188 + 0x103c) = 0;
                *(s16 *)((char *)D_00CF14B0 + local_4i * 4188 + 0x1038) = 0;
                *(int *)((char *)D_00CF14B0 + local_4i * 4188 + 0x1040) = 0;
            }
            func_0065F610((int)D_00CF14B0, "C:\\FF7\\field\\src\\ad_bk.cpp", 117);
            D_00CF14B0 = 0;
        }
        D_00CF14A8 = 0;
        D_00CF14AA = 0;
        D_00CF14B4 = 0;
    }
}

/* @draft 0x0064288C ff7 func_0064288C */
void func_0064288C(void)
{
    u16 local_4i;

    if (D_00CF1504) {
        func_0065F610((int)D_00CF1504, "C:\\FF7\\field\\src\\ad_bk.cpp", 134);
        D_00CF1504 = 0;
    }
    D_00CF14F8 = 0;
    D_00CF1524 = 0;
    func_0064277D();
    if (D_00CF1554) {
        D_00CF1554 = 0;
        if (D_00CF1544) {
            for (local_4i = 0; local_4i < D_00CF1540; local_4i++) {
                D_00CF1544[local_4i].f103C = 0;
                D_00CF1544[local_4i].f1038 = 0;
                D_00CF1544[local_4i].f1040 = 0;
            }
            func_0065F610((int)D_00CF1544, "C:\\FF7\\field\\src\\ad_bk.cpp", 153);
            D_00CF1544 = 0;
        }
    }
    if (D_00CF14EC) {
        D_00CF14EC = 0;
        if (D_00CF14DC) {
            for (local_4i = 0; local_4i < D_00CF14D8; local_4i++) {
                D_00CF14DC[local_4i].f103C = 0;
                D_00CF14DC[local_4i].f1038 = 0;
                D_00CF14DC[local_4i].f1040 = 0;
            }
            func_0065F610((int)D_00CF14DC, "C:\\FF7\\field\\src\\ad_bk.cpp", 170);
            D_00CF14DC = 0;
        }
    }
    func_0063F335();
    func_00620A90();
}

/* @draft 0x00642A80 ff7 func_00642A80 */
void func_00642A80(void)
{
    u16 local_4i;

    if (D_00CF1504) {
        func_0065F610((int)D_00CF1504, "C:\\FF7\\field\\src\\ad_bk.cpp", 186);
        D_00CF1504 = 0;
    }
    D_00CF14F8 = 0;
    D_00CF1524 = 0;
    func_0064277D();
    if (D_00CF1554) {
        D_00CF1554 = 0;
        if (D_00CF1544) {
            for (local_4i = 0; local_4i < D_00CF1540; local_4i++) {
                D_00CF1544[local_4i].f103C = 0;
                D_00CF1544[local_4i].f1038 = 0;
                D_00CF1544[local_4i].f1040 = 0;
            }
            func_0065F610((int)D_00CF1544, "C:\\FF7\\field\\src\\ad_bk.cpp", 205);
            D_00CF1544 = 0;
        }
    }
    if (D_00CF14EC) {
        D_00CF14EC = 0;
        if (D_00CF14DC) {
            for (local_4i = 0; local_4i < D_00CF14D8; local_4i++) {
                D_00CF14DC[local_4i].f103C = 0;
                D_00CF14DC[local_4i].f1038 = 0;
                D_00CF14DC[local_4i].f1040 = 0;
            }
            func_0065F610((int)D_00CF14DC, "C:\\FF7\\field\\src\\ad_bk.cpp", 222);
            D_00CF14DC = 0;
        }
    }
    func_0063F407();
    func_00620A90();
}

/* @draft 0x00642C74 ff7 func_00642C74 */
void func_00642C74(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < D_00CF14AC; local_4i++) {
        D_00CF0B10[local_4i].f00 = local_4i;
        D_00CF0B10[local_4i].f02 = *(s16 *)((char *)D_00CF14B0 + local_4i * 4188 + 50);
    }
    qsort((int)D_00CF0B10, D_00CF14AC, 4, (int)func_00642D0D);
}

/* @draft 0x00642D0D ff7 func_00642D0D */
int func_00642D0D(S_00642D0D_8 *arg0, S_00642D0D_C *arg1)
{
    if (arg0->f02 > arg1->f02) {
        return -1;
    }
    if (arg0->f02 == arg1->f02) {
        return 0;
    }
    return 1;
}

/* @draft 0x00642D4C ff7 func_00642D4C */
void func_00642D4C(void)
{
    int unused_4m;
}

/* @draft 0x00642D54 ff7 func_00642D54 */
int func_00642D54(int arg0, int arg1, int arg2, int arg3)
{
    int local_4i;

    local_4i = arg1 - arg0;
    if (local_4i > -0x80000 && local_4i < 0x80000) {
        arg0 += local_4i * arg3 / arg2;
    } else {
        arg0 += local_4i / arg2 * arg3;
    }
    return arg0;
}

/* @draft 0x00642DA2 ff7 func_00642DA2 */
int func_00642DA2(int arg0, int arg1, int arg2, int arg3)
{
    u8 local_8a;
    int local_4i;

    local_8a = (arg3 << 12) / arg2 / 32 + 128;
    local_4i = arg1 - arg0;
    arg0 += (func_00636470(local_8a) + 0x1000) * local_4i / 0x2000;
    return arg0;
}

/* @draft 0x00642DFF ff7 func_00642DFF */
int func_00642DFF(P_009E5084 *arg0, S_00662B3D_C *arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    func_00663133((S_00663133_8 *)&D_00CF0A88[0].f00);
    func_006631C7((S_00660E0B_8 *)&D_00CF0A88[0].f00);
    func_00661436(D_00CF08B4, D_00CF08B8);
    local_8 = func_00662B3D(arg0, arg1, (int *)(int)&local_4i, (int *)(int)&local_Cb);
    func_00661436(D_00CF08A4, D_00CF08A8);
    return local_8;
}

/* @draft 0x00642E6B ff7 func_00642E6B */
void func_00642E6B(S_00642E6B_8 *arg0)
{
    if (arg0->f00 == 1) {
        if (!arg0->f01) {
            arg0->f0C = 0;
            arg0->f06 = 0;
            arg0->f08 = (s16)(D_008FB9A0[arg0->f02] * arg0->f04) / 256;
            arg0->f02++;
            arg0->f01 = 1;
        } else if (arg0->f0A < arg0->f0C) {
            arg0->f0C = 0;
            arg0->f06 = arg0->f08;
            if (arg0->f06 < 0) {
                arg0->f08 = (s16)(D_008FB9A0[arg0->f02] * arg0->f04) / 256;
            } else {
                arg0->f08 = -(s16)(D_008FB9A0[arg0->f02] * arg0->f04) / 256;
            }
            arg0->f02++;
        } else {
            arg0->f0C++;
            arg0->f03 = func_00642DA2(arg0->f06, arg0->f08, arg0->f0A, arg0->f0C);
        }
    } else if (arg0->f01 == 1) {
        if (arg0->f0A < arg0->f0C) {
            arg0->f0C = 0;
            arg0->f06 = arg0->f08;
            arg0->f08 = 0;
            arg0->f02++;
            arg0->f01 = 0;
        } else {
            arg0->f0C++;
            arg0->f03 = func_00642DA2(arg0->f06, arg0->f08, arg0->f0A, arg0->f0C);
        }
    } else if (arg0->f0A == arg0->f0C) {
        arg0->f03 = 0;
    } else {
        arg0->f0C++;
        arg0->f03 = func_00642DA2(arg0->f06, arg0->f08, arg0->f0A, arg0->f0C);
    }
}

/* @draft 0x006430CC ff7 func_006430CC */
void func_006430CC(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (!D_00CB2457) {
        switch (D_00CB2455) {
        case 0:
            D_00CB2C94 = 0;
            D_00CB2CA0 = 0;
            D_00CB2CA4 = 0;
            D_00CB2457 = 2;
            break;
        case 1:
            D_00CB2C94 = 1;
            D_00CB2457 = 1;
            break;
        case 2:
            D_00CB2C94 = 1;
            D_00CB2C98 = D_00CB2458;
            D_00CB2C9C = 0;
            D_00CB2CA8 = D_00CB2CA0;
            D_00CB2CAC = D_00CB2CA4;
            D_00CB2457 = 1;
            break;
        case 3:
            D_00CB2C94 = 1;
            D_00CB2C98 = D_00CB2458;
            D_00CB2C9C = 0;
            D_00CB2CA8 = D_00CB2CA0;
            D_00CB2CAC = D_00CB2CA4;
            D_00CB2457 = 1;
            break;
        case 4:
            D_00CB2C94 = 1;
            D_00CB2CA0 = D_00CB2442;
            D_00CB2CA4 = D_00CB2444;
            D_00CB2457 = 2;
            break;
        case 5:
            D_00CB2C94 = 1;
            D_00CB2C98 = D_00CB2458;
            D_00CB2C9C = 0;
            D_00CB2CA8 = D_00CB2CA0;
            D_00CB2CAC = D_00CB2CA4;
            D_00CB2CB0 = D_00CB2442;
            D_00CB2CB4 = D_00CB2444;
            D_00CB2457 = 1;
            break;
        case 6:
            D_00CB2C94 = 1;
            D_00CB2C98 = D_00CB2458;
            D_00CB2C9C = 0;
            D_00CB2CA8 = D_00CB2CA0;
            D_00CB2CAC = D_00CB2CA4;
            D_00CB2CB0 = D_00CB2442;
            D_00CB2CB4 = D_00CB2444;
            D_00CB2457 = 1;
        }
    }
}

/* @draft 0x006432D8 ff7 func_006432D8 */
void func_006432D8(P_00CF0B04 *arg0, S_006432D8_C *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (arg0->f14 == 1) {
        local_8e = -((arg0->f0C + 160 - arg1->f00) * (arg0->f10 - 160 - (arg0->f0C + 160)) + (arg0->f0E + 120 - arg1->f02) * (arg0->f12 - 120 - (arg0->f0E + 120)));
        local_Cd = (arg0->f10 - 160 - (arg0->f0C + 160)) * (arg0->f10 - 160 - (arg0->f0C + 160)) + (arg0->f12 - 120 - (arg0->f0E + 120)) * (arg0->f12 - 120 - (arg0->f0E + 120)) >> 8;
        local_10i = arg0->f10 - 160 - (arg0->f0C + 160);
        local_4i = arg0->f12 - 120 - (arg0->f0E + 120);
        arg1->f00 = (local_8e * local_10i / local_Cd >> 8) + arg0->f0C + 160;
        arg1->f02 = (local_8e * local_4i / local_Cd >> 8) + arg0->f0E + 120;
    }
    if (arg0->f14 == 2) {
        local_8e = -((arg0->f0C + 160 - arg1->f00) * (arg0->f10 - 160 - (arg0->f0C + 160)) + (arg0->f12 - 120 - arg1->f02) * (arg0->f0E + 120 - (arg0->f12 - 120)));
        local_Cd = (arg0->f10 - 160 - (arg0->f0C + 160)) * (arg0->f10 - 160 - (arg0->f0C + 160)) + (arg0->f0E - 120 - (arg0->f12 - 120)) * (arg0->f0E + 120 - (arg0->f12 - 120)) >> 8;
        local_10i = arg0->f10 - 160 - (arg0->f0C + 160);
        local_4i = arg0->f0E + 120 - (arg0->f12 - 120);
        arg1->f00 = (local_8e * local_10i / local_Cd >> 8) + arg0->f0C + 160;
        arg1->f02 = (local_8e * local_4i / local_Cd >> 8) + arg0->f12 + (-120);
    }
}

/* @draft 0x006435A6 ff7 func_006435A6 */
void func_006435A6(S_006435A6_8 *arg0)
{
    if (arg0->f00 > D_00CF0B04->f10 - 160) {
        arg0->f00 = D_00CF0B04->f10 - 160;
    }
    if (arg0->f00 < D_00CF0B04->f0C + 160) {
        arg0->f00 = D_00CF0B04->f0C + 160;
    }
    if (arg0->f02 > D_00CF0B04->f12 - 120) {
        arg0->f02 = D_00CF0B04->f12 - 120;
    }
    if (arg0->f02 < D_00CF0B04->f0E + 120) {
        arg0->f02 = D_00CF0B04->f0E + 120;
    }
}

/* @draft 0x0064365F ff7 func_0064365F */
void func_0064365F(void)
{
    D_00CF1580 = 0;
    D_00CF1584 = 0;
    D_00CF1588 = 0;
    D_00CF158C = 0;
}

/* @draft 0x00643688 ff7 func_00643688 */
void func_00643688(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3)
{
    if (D_00CB24DE) {
        *arg0 += D_00CF1580 * D_00CB24DE;
        D_00CF1580++;
        if (*arg0 < 160) {
            *arg0 = 160;
            D_00CF1580 = 0;
        }
        if (*arg0 > D_00CF0B04->f10 - D_00CF0B04->f0C - 160) {
            *arg0 = D_00CF0B04->f10 - D_00CF0B04->f0C - 160;
            D_00CF1580 = 0;
        }
    }
    if (D_00CB24E0) {
        *arg1 += D_00CF1584 * D_00CB24E0;
        D_00CF1584++;
        if (*arg1 < 120) {
            *arg1 = 120;
            D_00CF1584 = 0;
        }
        if (*arg1 > D_00CF0B04->f12 - D_00CF0B04->f0E - 120) {
            *arg1 = D_00CF0B04->f12 - D_00CF0B04->f0E - 120;
            D_00CF1584 = 0;
        }
    }
    if (D_00CB24E2) {
        *arg2 += D_00CF1588 * D_00CB24E2;
        D_00CF1588++;
        if (*arg2 < 160) {
            *arg2 = 160;
            D_00CF1588 = 0;
        }
        if (*arg2 > D_00CF0B04->f10 - D_00CF0B04->f0C - 160) {
            *arg2 = D_00CF0B04->f10 - D_00CF0B04->f0C - 160;
            D_00CF1588 = 0;
        }
    }
    if (D_00CB24E4) {
        *arg3 += D_00CF158C * D_00CB24E4;
        D_00CF158C++;
        if (*arg3 < 120) {
            *arg3 = 120;
            D_00CF158C = 0;
        }
        if (*arg3 > D_00CF0B04->f12 - D_00CF0B04->f0E - 120) {
            *arg3 = D_00CF0B04->f12 - D_00CF0B04->f0E - 120;
            D_00CF158C = 0;
        }
    }
}

/* @draft 0x00643936 ff7 func_00643936 */
void func_00643936(S_00662B3D_C *arg0)
{
    s16 local_8a[2];
    s16 local_4i;

    local_8a[0] = D_00CB2D20[D_00CB2456].f0C >> 12;
    local_8a[1] = D_00CB2D20[D_00CB2456].f10 >> 12;
    local_4i = (s16)(D_00CB2D20[D_00CB2456].f14 >> 12) + D_00CB244E;
    func_00642DFF((P_009E5084 *)(int)local_8a, arg0);
    arg0->f00 -= D_00CF08B4;
    arg0->f02 -= D_00CF08B8;
}

/* @draft 0x006439D2 ff7 func_006439D2 */
void func_006439D2(void)
{
    s16 local_8i[4];

    if (D_00CB2457 == 1) {
        switch (D_00CB2455) {
        case 0:
            break;
        case 1:
            func_00643936((S_00662B3D_C *)(int)local_8i);
            func_006435A6((S_006435A6_8 *)(int)local_8i);
            D_00CB2CA0 = -local_8i[0];
            D_00CB2CA4 = -local_8i[1];
            break;
        case 2:
            func_00643936((S_00662B3D_C *)(int)local_8i);
            func_006435A6((S_006435A6_8 *)(int)local_8i);
            if (!D_00CB2C98) {
                D_00CB2457 = 2;
                break;
            }
            D_00CB2CA0 = func_00642D54(D_00CB2CA8, -local_8i[0], D_00CB2C98, D_00CB2C9C);
            D_00CB2CA4 = func_00642D54(D_00CB2CAC, -local_8i[1], D_00CB2C98, D_00CB2C9C);
            if (D_00CB2C98 == D_00CB2C9C) {
                D_00CB2457 = 2;
                break;
            }
            D_00CB2C9C++;
            break;
        case 3:
            func_00643936((S_00662B3D_C *)(int)local_8i);
            func_006435A6((S_006435A6_8 *)(int)local_8i);
            if (!D_00CB2C98) {
                D_00CB2457 = 2;
                break;
            }
            D_00CB2CA0 = func_00642DA2(D_00CB2CA8, -local_8i[0], D_00CB2C98, D_00CB2C9C);
            D_00CB2CA4 = func_00642DA2(D_00CB2CAC, -local_8i[1], D_00CB2C98, D_00CB2C9C);
            if (D_00CB2C98 == D_00CB2C9C) {
                D_00CB2457 = 2;
                break;
            }
            D_00CB2C9C++;
            break;
        case 5:
            if (!D_00CB2C98) {
                D_00CB2457 = 2;
                break;
            }
            D_00CB2CA0 = func_00642D54(D_00CB2CA8, D_00CB2CB0, D_00CB2C98, D_00CB2C9C);
            D_00CB2CA4 = func_00642D54(D_00CB2CAC, D_00CB2CB4, D_00CB2C98, D_00CB2C9C);
            if (D_00CB2C98 == D_00CB2C9C) {
                D_00CB2457 = 2;
                break;
            }
            D_00CB2C9C++;
            break;
        case 6:
            if (!D_00CB2C98) {
                D_00CB2457 = 2;
            } else {
                D_00CB2CA0 = func_00642DA2(D_00CB2CA8, D_00CB2CB0, D_00CB2C98, D_00CB2C9C);
                D_00CB2CA4 = func_00642DA2(D_00CB2CAC, D_00CB2CB4, D_00CB2C98, D_00CB2C9C);
                if (D_00CB2C98 == D_00CB2C9C) {
                    D_00CB2457 = 2;
                } else {
                    D_00CB2C9C++;
                }
            }
        }
    }
}

/* @draft 0x00643D25 ff7 func_00643D25 */
void func_00643D25(void)
{
    s16 local_38j[8];
    s16 local_28i[2];
    s16 local_24f;
    s16 local_20d[4];
    s16 local_18e[2];
    s16 local_14c;
    s16 local_10a;
    s16 local_Ci;
    s16 local_8h;
    s16 local_4i;

    D_00CF0B04->f20 += D_00CB24DE;
    D_00CF0B04->f22 += D_00CB24E0;
    D_00CF0B04->f20 = D_00CF0B04->f20 % (D_00CF0B04->f18 * 16);
    D_00CF0B04->f22 = D_00CF0B04->f22 % (D_00CF0B04->f1A * 16);
    D_00CF0B04->f24 += D_00CB24E2;
    D_00CF0B04->f26 += D_00CB24E4;
    D_00CF0B04->f24 = D_00CF0B04->f24 % (D_00CF0B04->f1C * 16);
    D_00CF0B04->f26 = D_00CF0B04->f26 % (D_00CF0B04->f1E * 16);
    func_006614DC(D_00CF0B08->f24);
    if (!D_00CB2CE8 || D_00CB2472) {
        if (!D_00CB2C94) {
            switch (D_00CB244C) {
            case 0:
                break;
            case 1:
                D_00CB244E = (u8)(func_00642D54(D_00CB2450, D_00CB2452, D_00CB244A, D_00CB244B) & 0xff);
                if (D_00CB244B == D_00CB244A) {
                    D_00CB244C = 3;
                } else {
                    D_00CB244B++;
                }
                break;
            case 2:
                D_00CB244E = (u8)(func_00642DA2(D_00CB2450, D_00CB2452, D_00CB244A, D_00CB244B) & 0xff);
                if (D_00CB244B == D_00CB244A) {
                    D_00CB244C = 3;
                } else {
                    D_00CB244B++;
                }
            }
            local_18e[0] = D_00CB2D20[D_00CB2CDC].f0C >> 12;
            local_18e[1] = D_00CB2D20[D_00CB2CDC].f10 >> 12;
            local_14c = (s16)(D_00CB2D20[D_00CB2CDC].f14 >> 12) + D_00CB244E;
            D_00CB2CD8 = func_00642DFF((P_009E5084 *)(int)local_18e, (S_00662B3D_C *)(int)local_38j);
            local_38j[0] -= D_00CF08B4;
            local_38j[1] -= D_00CF08B8;
            func_006435A6((S_006435A6_8 *)(int)local_38j);
            func_006432D8(D_00CF0B04, (S_006432D8_C *)(int)local_38j);
            D_00CB2CA0 = -local_38j[0];
            D_00CB2CA4 = -local_38j[1];
            local_4i = (s16)(local_38j[0] * D_00CF0B04->f28 >> 8) + (D_00CF0B04->f20 >> 4);
            local_8h = (s16)(local_38j[1] * D_00CF0B04->f2A >> 8) + (D_00CF0B04->f22 >> 4);
            local_4i = local_4i % D_00CF0B04->f18;
            local_8h = local_8h % D_00CF0B04->f1A;
            local_Ci = (s16)(local_38j[0] * D_00CF0B04->f2C >> 8) + (D_00CF0B04->f24 >> 4);
            local_10a = (s16)(local_38j[1] * D_00CF0B04->f2E >> 8) + (D_00CF0B04->f26 >> 4);
            local_Ci = local_Ci % D_00CF0B04->f1C;
            local_10a = local_10a % D_00CF0B04->f1E;
            D_00CF0C18 = (s16)(D_00CB2CB8 - local_38j[0] + D_00CB24C5) - 160;
            D_00CF0C1C = (s16)(D_00CB2CBC - local_38j[1] + D_00CB24D3) - 120;
            D_00CB2CC0 = 320 - D_00CB2CB8 + local_38j[0] - D_00CB24C5;
            D_00CB2CC4 = 232 - D_00CB2CBC + local_38j[1] - D_00CB24D3;
            D_00CB2CC8 = 320 - D_00CB2CB8 + local_4i - D_00CB24C5;
            D_00CB2CCC = 232 - D_00CB2CBC + local_8h - D_00CB24D3;
            D_00CB2CD0 = 320 - D_00CB2CB8 + local_Ci - D_00CB24C5;
            D_00CB2CD4 = 232 - D_00CB2CBC + local_10a - D_00CB24D3;
            local_28i[0] = (s16)(D_00CB2D20[D_00CB2CDC].f0C >> 12) + D_00CB2D20[D_00CB2CDC].f40;
            local_28i[1] = (s16)(D_00CB2D20[D_00CB2CDC].f10 >> 12) + D_00CB2D20[D_00CB2CDC].f48;
            local_24f = (s16)(D_00CB2D20[D_00CB2CDC].f14 >> 12) + D_00CB2D20[D_00CB2CDC].f50 + (s16)(D_00CB2448 * 128 >> 9);
            func_00642DFF((P_009E5084 *)(int)local_28i, (S_00662B3D_C *)(int)local_20d);
            D_00CB1AC4 = local_20d[0] * D_00CF08A0 + D_00CF08AC + D_00CF0C18 * D_00CF08A0;
            D_00CB1AC0 = local_20d[1] * D_00CF08A0 + D_00CF08B0 + D_00CF0C1C * D_00CF08A0 - D_00CF08A0 * 8;
        } else {
            local_4i = (s16)(-D_00CB2CA0 * D_00CF0B04->f28 >> 8) + (D_00CF0B04->f20 >> 4);
            local_8h = (s16)(-D_00CB2CA4 * D_00CF0B04->f2A >> 8) + (D_00CF0B04->f22 >> 4);
            local_4i = local_4i % D_00CF0B04->f18;
            local_8h = local_8h % D_00CF0B04->f1A;
            local_Ci = (s16)(-D_00CB2CA0 * D_00CF0B04->f2C >> 8) + (D_00CF0B04->f24 >> 4);
            local_10a = (s16)(-D_00CB2CA4 * D_00CF0B04->f2E >> 8) + (D_00CF0B04->f26 >> 4);
            local_Ci = local_Ci % D_00CF0B04->f1C;
            local_10a = local_10a % D_00CF0B04->f1E;
            D_00CF0C18 = (s16)(D_00CB2CB8 - D_00CF0B08->f20 + D_00CB2CA0 + D_00CB24C5) - 160;
            D_00CF0C1C = (s16)(D_00CB2CBC + D_00CF0B08->f22 + D_00CB2CA4 + D_00CB24D3) - 120;
            D_00CB2CC0 = 320 - D_00CB2CB8 - D_00CB2CA0 - D_00CB24C5;
            D_00CB2CC4 = 232 - D_00CB2CBC - D_00CB2CA4 - D_00CB24D3;
            D_00CB2CC4 += D_00CF08F8;
            D_00CB2CC8 = 320 - D_00CB2CB8 + local_4i - D_00CB24C5;
            D_00CB2CCC = 232 - D_00CB2CBC + local_8h - D_00CB24D3;
            D_00CB2CD0 = 320 - D_00CB2CB8 + local_Ci - D_00CB24C5;
            D_00CB2CD4 = 232 - D_00CB2CBC + local_10a - D_00CB24D3;
            if (D_00CB2D20[D_00CB2CDC].f62) {
                local_28i[0] = (s16)(D_00CB2D20[D_00CB2CDC].f0C >> 12) + D_00CB2D20[D_00CB2CDC].f40;
                local_28i[1] = (s16)(D_00CB2D20[D_00CB2CDC].f10 >> 12) + D_00CB2D20[D_00CB2CDC].f48;
                local_24f = (s16)(D_00CB2D20[D_00CB2CDC].f14 >> 12) + D_00CB2D20[D_00CB2CDC].f50 + (s16)(D_00CB2448 * 128 >> 9);
                func_00642DFF((P_009E5084 *)(int)local_28i, (S_00662B3D_C *)(int)local_20d);
                D_00CB1AC4 = local_20d[0] * D_00CF08A0 + D_00CF08AC + D_00CF0C18 * D_00CF08A0;
                D_00CB1AC0 = local_20d[1] * D_00CF08A0 + D_00CF08B0 + D_00CF0C1C * D_00CF08A0 - D_00CF08A0 * 8;
            }
        }
    } else {
        D_00CF0938 = 1;
        if (D_00CB2471 == 1) {
            D_00CF0C18 = (s16)(D_00CB2CB8 + D_00CB2CA0) - 160;
            D_00CF0C1C = (s16)(D_00CB2CBC + D_00CB2CA4) - 120;
        } else {
            D_00CF0C18 = (s16)(D_00CB2CB8 - D_00CF0B08->f20) - 160;
            D_00CF0C1C = (s16)(D_00CB2CBC + D_00CF0B08->f22) - 120;
        }
    }
}
