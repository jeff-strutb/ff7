#include "game.h"

/* @draft 0x007634D0 ff7 func_007634D0 */
void func_007634D0(int arg0, int arg1)
{
    D_00E2D050 = arg0;
    D_00E2D054 = arg1;
    if (arg1 == 2) {
        func_00763696(0, 8, 640, 464);
        D_00E2D068 = 2;
        D_00E2D080 = 232.0f;
        D_00E2D06C = 0;
        D_00E2D070 = 0;
        D_00E2D074 = 8;
        D_00E2D084 = (int)D_0096BBB8;
        D_00E2D088 = (int)D_0096BED0;
        D_00E2D08C = (int)&D_0096D868[0].f00;
        D_00E2D090 = (int)D_0096D358;
        D_00E2D094 = (int)D_0096C1E8;
        D_00E2D09C = (P_00E2D09C *)D_0095FF98;
        D_00E2D0A0 = (S_00770619_8 *)D_00960028;
        D_00E2D078 = 11;
        D_00E2D0A4 = (int)func_0076CEDB;
        D_00E2D098 = (P_00E2D098 *)D_0096CEC0;
        D_00E2D07C = 32;
    } else {
        D_00E2D084 = (int)D_0096C398;
        D_00E2D088 = (int)D_0096C668;
        D_00E2D08C = (int)D_0096DB38;
        D_00E2D090 = (int)D_0096D5E0;
        D_00E2D094 = (int)D_0096C980;
        D_00E2D09C = (P_00E2D09C *)D_009600B8;
        D_00E2D0A0 = (S_00770619_8 *)D_00960148;
        D_00E2D078 = 10;
        D_00E2D0A4 = (int)func_0076CD3C;
        D_00E2D098 = (P_00E2D098 *)D_0096D070;
        D_00E2D07C = 16;
        D_00E2D068 = 1;
        D_00E2D080 = 232.0f;
        D_00E2D074 = 4;
        if (!arg1) {
            func_00763696(0, 4, 320, 232);
            D_00E2D06C = 0;
            D_00E2D070 = 0;
        } else {
            func_00763696(160, 124, 320, 232);
            D_00E2D06C = 160;
            D_00E2D070 = 120;
        }
    }
}

/* @draft 0x00763696 ff7 func_00763696 */
void func_00763696(int arg0, int arg1, int arg2, int arg3)
{
    D_00E2D058 = arg0;
    D_00E2D060 = arg2;
    D_00E2D05C = arg1;
    D_00E2D064 = arg3;
}

/* @draft 0x007636BD ff7 func_007636BD */
void func_007636BD(S_007636BD_8 *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        func_00673D8D(arg0->f0C, arg1);
        func_0065F610((int)arg0, "C:\\FF7\\chocobo\\ch_app.cpp", 171);
    }
}

/* @draft 0x007636F1 ff7 func_007636F1 */
S_007636F1_m4 *func_007636F1(void)
{
    S_007636F1_m4 *local_4i;

    local_4i = (S_007636F1_m4 *)func_0065FA29(1, 16, "C:\\FF7\\chocobo\\ch_app.cpp", 179);
    if (local_4i) {
        local_4i->f00 = 1;
        local_4i->f04 = 1;
        local_4i->f08 = 4;
    }
    return local_4i;
}

/* @draft 0x00763738 ff7 func_00763738 */
void func_00763738(void)
{
    D_00E62C4C = (P_00E62C4C *)D_00E2D028;
}

/* @draft 0x00763747 ff7 func_00763747 */
void func_00763747(S_0040AA70_m8 *arg0)
{
    int local_108k[33];
    int local_84;
    int unused_80a[32];

    local_84 = 0;
    D_00963834 = 1;
    D_00E2D0B0 = 0;
    if (1) {
        arg0->f9A0 = 0x42c80000;
        arg0->f9A4 = 80000.0f;
        arg0->f984 = 1;
        ((int (*)(double))func_0066146A)(D_00E2D080);
        func_00682A60((int *)(int)local_108k);
        local_108k[0] = 0x8051;
        func_00682A6E((int *)(int)local_108k);
        func_00661426(0);
        local_84 = 1;
        D_00E2D0B8 = 0;
        func_00673C71(0x100000);
        func_00660965(0, arg0);
        func_0076F6A0(arg0);
        func_0076FA00();
        func_00763738();
        func_0073DDA3(127);
        D_00E2D0A8 = arg0->f30 / 30.0;
        func_0076F735(arg0);
        func_0066014A(D_00E2D058, D_00E2D05C, D_00E2D060, D_00E2D064, arg0);
        D_00E2D0BC = 1;
        func_0076388F();
    }
}

/* @draft 0x0076388F ff7 func_0076388F */
void func_0076388F(void)
{
    s16 local_94i[2];
    s16 local_90g;
    int local_8Ch;
    int local_88c;
    int local_84p;
    int unused_80f;
    S_00673C7E_8 *local_7Cp;
    S_0040AA70_m8 *local_78j;
    int local_74l[29];

    local_78j = func_00675C8B();
    local_7Cp = (S_00673C7E_8 *)(int)local_74l;
    func_00673C7E(local_7Cp);
    local_7Cp->f00 |= 0x100000;
    func_00673D79(4, local_7Cp);
    func_007725E0(local_78j, local_7Cp);
    func_00661628(0, 0);
    local_94i[0] = 0;
    local_94i[1] = 0;
    local_90g = 0x800;
    func_0066239E((P_00B3F1F0 *)(int)local_94i, (S_00663133_8 *)D_00E65398);
    local_8Ch = 320;
    local_88c = 240;
    local_84p = 900;
    func_00663226((S_00660E0B_8 *)D_00E65398, (S_00663226_C *)(int)&local_8Ch);
    func_00663133((S_00663133_8 *)D_00E65398);
    func_006631C7((S_00660E0B_8 *)D_00E65398);
    func_00660CBB((S_005D2B8F_C *)D_00E65398, (S_00660CBB_C *)D_00E64400);
    func_00771B59(local_78j);
}

/* @draft 0x00763988 ff7 func_00763988 */
void func_00763988(void)
{
    if (D_00E62714) {
        if (!D_00963834) {
            if (D_00E62714->f08) {
                func_0065F610((int)D_00E62714->f08, "C:\\FF7\\chocobo\\ch_app.cpp", 377);
                D_00E62714->f08 = 0;
            }
            if (D_00E62714->f10) {
                func_0065F610((int)D_00E62714->f10, "C:\\FF7\\chocobo\\ch_app.cpp", 382);
                D_00E62714->f10 = 0;
            }
            if (D_00E62714->f18) {
                func_0065F610((int)D_00E62714->f18, "C:\\FF7\\chocobo\\ch_app.cpp", 387);
                D_00E62714->f18 = 0;
            }
            if (D_00E62714->f1C) {
                func_0065F610((int)D_00E62714->f1C, "C:\\FF7\\chocobo\\ch_app.cpp", 392);
                D_00E62714->f1C = 0;
            }
            if (D_00E62714->f20) {
                func_0065F610((int)D_00E62714->f20, "C:\\FF7\\chocobo\\ch_app.cpp", 397);
                D_00E62714->f20 = 0;
            }
            if (D_00E62714->f28) {
                func_0065F610((int)D_00E62714->f28, "C:\\FF7\\chocobo\\ch_app.cpp", 402);
                D_00E62714->f28 = 0;
            }
            if (D_00E62714->f30) {
                func_0065F610((int)D_00E62714->f30, "C:\\FF7\\chocobo\\ch_app.cpp", 407);
                D_00E62714->f30 = 0;
            }
            if (D_00E62714->f34) {
                func_0065F610((int)D_00E62714->f34, "C:\\FF7\\chocobo\\ch_app.cpp", 412);
                D_00E62714->f34 = 0;
            }
        } else if (D_00E2D010) {
            func_0065F610((int)D_00E2D010, "C:\\FF7\\chocobo\\ch_app.cpp", 419);
            D_00E2D010 = 0;
        }
        if (D_00E62714->f50) {
            func_0065F610((int)D_00E62714->f50, "C:\\FF7\\chocobo\\ch_app.cpp", 425);
            D_00E62714->f50 = 0;
        }
        if (D_00E62714->f4C) {
            func_0065F610((int)D_00E62714->f4C, "C:\\FF7\\chocobo\\ch_app.cpp", 430);
            D_00E62714->f4C = 0;
        }
        if (D_00E62714->f48) {
            func_0065F610((int)D_00E62714->f48, "C:\\FF7\\chocobo\\ch_app.cpp", 435);
            D_00E62714->f48 = 0;
        }
        func_0065F610((int)D_00E62714, "C:\\FF7\\chocobo\\ch_app.cpp", 439);
        D_00E62714 = 0;
    }
    func_0076441C();
}

/* @draft 0x00763C38 ff7 func_00763C38 */
void func_00763C38(void)
{
    func_007651A0();
    func_00767699();
    func_00763988();
    if (D_00E2CD3C) {
        func_0065F610(D_00E2CD3C, "C:\\FF7\\chocobo\\ch_app.cpp", 458);
        D_00E2CD3C = 0;
    }
    func_00765F18();
    func_00766289();
    D_00E65208 = 0;
    D_00E6520C = 0;
    D_00E2D0B8 = 1;
}

/* @draft 0x00763C9F ff7 func_00763C9F */
void func_00763C9F(int arg0, int arg1, int arg2, int arg3)
{
    SetBkColor(arg3, 0xff0000);
    SetTextColor(arg3, 0xffff);
    TextOutA(arg3, arg0, arg1, arg2, lstrlenA(arg2));
}

/* @draft 0x00763CE3 ff7 func_00763CE3 */
void func_00763CE3(S_0040AA70_m8 *arg0)
{
    int local_2C[2];
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    if (D_00E2D0B8) {
        local_8h = 0;
        local_Ci = 0;
        local_10a = 0;
        local_4i = 0x3f800000;
        func_0066022C((int)&local_10a, arg0);
        func_006600F6(arg0);
        D_00CB2434 = 7;
        D_00CB108C = 1;
        local_1Cg = (int)func_00409026;
        local_18e = (int)func_00409D31;
        local_14c = (int)func_00409D79;
        local_24i = (int)func_00408EE6;
        local_20f = (int)func_00409007;
        func_006667B2((int)local_2C, arg0);
        D_00E2D0B8 = 0;
    }
}

/* @draft 0x00763D81 ff7 func_00763D81 */
void func_00763D81(S_0040AA70_m8 *arg0)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_14g = 0;
    local_18 = 1;
    func_0065FE40((int)&D_00E2D020);
    local_8g = 0;
    local_Cg = 0;
    local_10e = 0;
    local_4i = 0x3f800000;
    func_0066022C((int)&local_10e, arg0);
    func_006600F6(arg0);
    func_0076413C();
    func_00772612();
    if (!D_00E2D0B8) {
        func_0076FFC4(arg0);
    } else {
        func_00763CE3(arg0);
    }
}

/* @draft 0x00763E0B ff7 func_00763E0B */
void func_00763E0B(S_0040AA70_m8 *arg0)
{
    int local_18g;
    int local_14p;
    int unused_10g[4];

    local_14p = 0;
    local_18g = 1;
    func_0065FE40((int)&D_00E2D020);
    func_0076413C();
    func_00772612();
    if (!D_00E2D0B8) {
        func_0076FFC4(arg0);
    }
    func_00763CE3(arg0);
}

/* @draft 0x00763E5B ff7 func_00763E5B */
void func_00763E5B(void)
{
    int unused_Cp[3];
}

/* @draft 0x00763E65 ff7 func_00763E65 */
void func_00763E65(void)
{
    int unused_Cp[3];
}

/* @draft 0x00763E6F ff7 func_00763E6F */
void func_00763E6F(int arg0, int arg1)
{
    S_00428FFC_mC *local_Cb;
    int local_8;
    S_0040AA70_m8 *local_4i;

    func_0065FD91(0);
    local_4i = func_00676571();
    if (local_4i) {
        local_4i->f95C = 16;
        local_4i->f964 = 1;
        local_4i->f968 = 1;
        local_4i->f96C = 0;
        local_4i->f988 = 1;
        if (local_4i->f988) {
            local_4i->f994 = 1;
        }
        local_4i->f948 = 0;
        local_4i->f974 = 1;
        local_4i->f9A0 = 0x42c80000;
        local_4i->f9A4 = 80000.0f;
        local_4i->f984 = 1;
        ((int (*)(double))func_0066146A)(D_00E2D080);
        func_00682A60((int *)(int)&local_8);
        local_8 = 0x8051;
        func_00682A6E((int *)(int)&local_8);
        local_Cb = (S_00428FFC_mC *)"APP.CFG";
        func_00699D60(local_Cb, local_4i);
        func_00675C7E(local_4i);
    }
}

/* @draft 0x00763F86 ff7 func_00763F86 */
void func_00763F86(int arg0)
{
    int unused_D4n[53];
}
