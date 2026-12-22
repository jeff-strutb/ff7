#include "game.h"

/* @draft 0x004067A0 ff7 func_004067A0 */
int func_004067A0(void)
{
    int local_110m[64];
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = 0;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC390, 0, 1, (int)&local_4i)) {
        local_8f = 16;
        if (!RegQueryValueExA(local_4i, (int)D_007AC430, 0, (int)&local_10d, (int)local_110m, (int)&local_8f) && (local_8f == 16 && !_strcmpi((int)"SHOWMETHEAPPLOG", (int)local_110m))) {
            local_Cf = 1;
        }
        RegCloseKey(local_4i);
    }
    return local_Cf;
}

/* @draft 0x0040682D ff7 func_0040682D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0040682D(S_0040682D_8 *arg0)
{
    int local_124n;
    int local_120m;
    int local_11C;
    int local_118h;
    int local_114f[65];
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_10 = 1;
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC3C0, 0, 0xf003f, (int)&local_8h)) {
        local_4i = 16;
        if (!RegQueryValueExA(local_8h, (int)D_007AC400, 0, (int)&local_Ci, (int)arg0, (int)&local_4i)) {
            memset((char *)(int)&local_124n, 0, 16);
            if (memcmp((char *)arg0, (char *)(int)&local_124n, 16)) {
                arg0->f10 = 1;
            } else {
                arg0->f10 = 0;
            }
        } else {
            local_10 = 0;
        }
        local_4i = 4;
        if (RegQueryValueExA(local_8h, (int)D_007AC408, 0, (int)&local_Ci, (int)arg0 + 20, (int)&local_4i)) {
            local_10 = 0;
        }
        if (arg0->f14 >= 2) {
            local_4i = 260;
            if (RegQueryValueExA(local_8h, (int)D_007AC410, 0, (int)&local_Ci, (int)local_114f, (int)&local_4i)) {
                local_10 = 0;
                arg0->f18 = 0;
            } else {
                strcpy((char *)((int)arg0 + 24), (char *)(int)local_114f);
            }
        }
        local_4i = 4;
        if (RegQueryValueExA(local_8h, (int)D_007AC420, 0, (int)&local_Ci, (int)arg0 + 284, (int)&local_4i)) {
            local_10 = 0;
        }
        local_4i = 4;
        if (RegQueryValueExA(local_8h, (int)D_007AC428, 0, (int)&local_Ci, (int)arg0 + 288, (int)&local_4i)) {
            local_10 = 0;
        }
        RegCloseKey(local_8h);
    } else {
        local_10 = 0;
    }
    return local_10;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004069FD ff7 func_004069FD */
int func_004069FD(S_0040AA70_m8 *arg0)
{
    int local_2D0e;
    S_00428FFC_mC *local_2CCe;
    int unused_2C8c[7];
    int local_2ACe;
    int local_2A8n;
    int local_2A4p[4];
    int local_294d;
    int local_290a;
    int local_28Ce[65];
    int local_188a;
    int local_184n;
    int unused_180g[96];

    local_2A8n = func_0040682D((S_0040682D_8 *)(int)local_2A4p);
    if (local_2A8n) {
        switch (local_188a) {
        case 0:
            arg0->f954 = (S_00428FFC_mC *)320;
            arg0->f958 = (S_00428FFC_mC *)240;
            break;
        case 1:
            arg0->f954 = (S_00428FFC_mC *)640;
            arg0->f958 = (S_00428FFC_mC *)480;
            break;
        case 2:
            arg0->f954 = (S_00428FFC_mC *)640;
            arg0->f958 = (S_00428FFC_mC *)480;
        }
        switch (local_294d) {
        case 0:
            arg0->f968 = 1;
            break;
        case 1:
            arg0->f968 = 0;
        }
        arg0->f988 = 0;
        if (local_184n & 1) {
            arg0->f96C = 1;
        } else {
            arg0->f96C = 0;
        }
        arg0->f964 = 1;
        arg0->f948 = 0;
        arg0->f94C = 1;
        arg0->f984 = 1;
        switch (local_290a) {
        case 0:
            arg0->fA60 = 1;
            break;
        case 1:
            arg0->fA60 = 0;
            break;
        case 2:
            arg0->fA60 = 2;
            arg0->fA64 = func_0065FE14((s8 *)(int)local_28Ce);
            func_00666570(2, (S_00666570_C *)(int)&local_2D0e);
            local_2CCe = arg0->fA64;
            if (func_00666595((S_00666595_8 *)(int)&local_2D0e, arg0)) {
            } else {
                arg0->fA60 = 1;
            }
            break;
        default:
            arg0->fA60 = 1;
        }
        local_2ACe = func_004067A0();
        arg0->f838 = local_2ACe;
        arg0->f834 = local_2ACe;
        arg0->fA30 = 1;
    }
    return local_2A8n;
}

/* @draft 0x00406C50 ff7 func_00406C50 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00406C50(void)
{
    int local_220n;
    int local_21Co;
    s16 local_218h;
    int local_214g;
    int local_210h;
    u8 local_20C;
    int local_208d;
    int local_204a[64];
    int local_104p[64];
    int local_4i;

    local_21Co = D_007B0748;
    local_218h = D_007B074C;
    local_210h = D_007B0750;
    local_20C = D_007B0754;
    D_00991D48 = func_0065FA29(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 55);
    D_00991D4C = func_0065FA29(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 56);
    D_00991D70 = func_0065FA29(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 57);
    D_00991D68 = func_0065FA29(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 58);
    D_00991D58 = func_0065FA29(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 59);
    D_00991D54 = func_0065FA29(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 60);
    D_00991D5C = func_0065FA29(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 61);
    D_00991D74 = func_0065FA29(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 62);
    D_00991D64 = func_0065FA29(256, 1, "C:\\FF7\\Src\\main\\initpath.cpp", 63);
    local_214g = RegOpenKeyExA(-0x7ffffffe, (int)D_007AC440, 0, 0x20019, (int)&local_220n);
    FormatMessageA(0x1000, 0, GetLastError(), 0, (int)local_204a, 256, 0);
    if (!local_214g) {
        local_4i = 256;
        local_214g = RegQueryValueExA(local_220n, (int)D_007AC488, 0, (int)&local_208d, (int)local_104p, (int)&local_4i);
        strcpy((char *)D_00991D70, (char *)(int)local_104p);
        local_4i = 256;
        local_214g = RegQueryValueExA(local_220n, (int)&local_21Co, 0, (int)&local_208d, (int)local_104p, (int)&local_4i);
        if (!local_214g) {
            if (!strcmp((char *)(int)local_104p, "ON")) {
                D_00991D50 = 1;
            } else {
                D_00991D50 = 0;
            }
        } else {
            D_00991D50 = 1;
        }
        local_4i = 256;
        local_214g = RegQueryValueExA(local_220n, (int)&local_210h, 0, (int)&local_208d, (int)local_104p, (int)&local_4i);
        if (!local_214g) {
            if (!strcmp((char *)(int)local_104p, "ON")) {
                D_00991D60 = 1;
            } else {
                D_00991D60 = 0;
            }
        } else {
            D_00991D60 = 1;
        }
        local_4i = 256;
        local_214g = RegQueryValueExA(local_220n, (int)D_007AC470, 0, (int)&local_208d, (int)local_104p, (int)&local_4i);
        FormatMessageA(0x1000, 0, GetLastError(), 0, (int)local_204a, 256, 0);
        if (!local_214g) {
            strcpy((char *)D_00991D48, (char *)(int)local_104p);
        } else {
            strcpy((char *)D_00991D48, "/ff7/");
        }
        local_4i = 256;
        local_214g = RegQueryValueExA(local_220n, (int)D_007AC498, 0, (int)&local_208d, (int)local_104p, (int)&local_4i);
        FormatMessageA(0x1000, 0, GetLastError(), 0, (int)local_204a, 256, 0);
        if (!local_214g) {
            strcpy((char *)D_00991D68, (char *)(int)local_104p);
        } else {
            strcpy((char *)D_00991D68, "/ff7/data/");
        }
        local_4i = 256;
        local_214g = RegQueryValueExA(local_220n, (int)D_007AC478, 0, (int)&local_208d, (int)local_104p, (int)&local_4i);
        FormatMessageA(0x1000, 0, GetLastError(), 0, (int)local_204a, 256, 0);
        if (!local_214g) {
            strcpy((char *)D_00991D4C, (char *)(int)local_104p);
        } else {
            strcpy((char *)D_00991D4C, "/ff7/data/movies/");
        }
        local_4i = 4;
        local_214g = RegQueryValueExA(local_220n, (int)D_007AC4C8, 0, (int)&local_208d, (int)&D_00991D6C, (int)&local_4i);
        if (!local_214g) {
            if (D_00991D6C) {
                strcpy((char *)D_00991D64, (char *)D_00991D68);
            } else {
                strcpy((char *)D_00991D64, (char *)D_00991D70);
                strcat((char *)D_00991D64, "ff7/");
            }
        } else {
            strcpy((char *)D_00991D64, (char *)D_00991D70);
            strcat((char *)D_00991D64, "ff7/");
        }
        strcpy((char *)D_00991D58, (char *)D_00991D68);
        strcat((char *)D_00991D58, "sound");
        strcpy((char *)D_00991D54, (char *)D_00991D68);
        strcat((char *)D_00991D54, "music");
        strcpy((char *)D_00991D5C, (char *)D_00991D68);
        strcat((char *)D_00991D5C, "midi");
        local_214g = RegCloseKey(local_220n);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00407337 ff7 func_00407337 */
void func_00407337(void)
{
    func_0065F610((int)D_00991D48, "C:\\FF7\\Src\\main\\initpath.cpp", 222);
    func_0065F610((int)D_00991D4C, "C:\\FF7\\Src\\main\\initpath.cpp", 223);
    func_0065F610((int)D_00991D70, "C:\\FF7\\Src\\main\\initpath.cpp", 224);
    func_0065F610((int)D_00991D68, "C:\\FF7\\Src\\main\\initpath.cpp", 225);
    func_0065F610((int)D_00991D58, "C:\\FF7\\Src\\main\\initpath.cpp", 226);
    func_0065F610((int)D_00991D54, "C:\\FF7\\Src\\main\\initpath.cpp", 227);
    func_0065F610((int)D_00991D5C, "C:\\FF7\\Src\\main\\initpath.cpp", 228);
    func_0065F610((int)D_00991D74, "C:\\FF7\\Src\\main\\initpath.cpp", 229);
    func_0065F610((int)D_00991D64, "C:\\FF7\\Src\\main\\initpath.cpp", 230);
}

/* @draft 0x0040741A ff7 func_0040741A */
int func_0040741A(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = 1;
    local_4i = RegOpenKeyExA(-0x7ffffffe, (int)D_007AC510, 0, 0x20006, (int)&local_Cb);
    if (!local_4i) {
        local_8 = 1;
        local_4i = RegSetValueExA(local_Cb, (int)D_007AC4A8, 0, 4, (int)&arg0, 4);
        if (!local_4i) {
            local_8 = 0;
        }
        local_4i = RegCloseKey(local_Cb);
    }
    local_4i = RegOpenKeyExA(-0x7ffffffe, (int)D_007AC4D8, 0, 0x20006, (int)&local_Cb);
    if (!local_4i) {
        local_8 = 1;
        local_4i = RegSetValueExA(local_Cb, (int)D_007AC4B8, 0, 4, (int)&arg1, 4);
        if (!local_4i) {
            local_8 = 0;
        }
        local_4i = RegCloseKey(local_Cb);
    }
    return local_8;
}

/* @draft 0x004074F0 ff7 func_004074F0 */
int func_004074F0(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_18f = 1;
    local_10c = RegOpenKeyExA(-0x7ffffffe, (int)D_007AC510, 0, 1, (int)&local_1Ck);
    if (!local_10c) {
        local_4i = 4;
        local_10c = RegQueryValueExA(local_1Ck, (int)D_007AC4A8, 0, (int)&local_Ch, (int)&local_8g, (int)&local_4i);
        if (!local_10c) {
            if (local_8g < 0) {
                local_8g = 0;
            }
            if (local_8g > 100) {
                local_8g = 100;
            }
            local_10c = RegCloseKey(local_1Ck);
        } else {
            local_18f = 0;
        }
        RegCloseKey(local_1Ck);
    }
    local_10c = RegOpenKeyExA(-0x7ffffffe, (int)D_007AC4D8, 0, 1, (int)&local_1Ck);
    if (!local_10c) {
        local_4i = 4;
        local_10c = RegQueryValueExA(local_1Ck, (int)D_007AC4B8, 0, (int)&local_Ch, (int)&local_14d, (int)&local_4i);
        if (!local_10c) {
            if (local_14d < 0) {
                local_14d = 0;
            }
            if (local_14d > 100) {
                local_14d = 100;
            }
            local_10c = RegCloseKey(local_1Ck);
        } else {
            local_18f = 0;
        }
        RegCloseKey(local_1Ck);
    }
    if (local_18f) {
        func_006BAB06(local_8g, local_14d);
    }
    return local_18f;
}

/* @draft 0x0040762A ff7 func_0040762A */
S_00428FFC_mC *func_0040762A(void)
{
    return D_00991D68;
}

/* @draft 0x00407634 ff7 func_00407634 */
S_00428FFC_mC *func_00407634(void)
{
    return D_00991D64;
}

/* @draft 0x0040763E ff7 func_0040763E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_0040763E(void)
{
    memset((char *)D_00991D74, 0, 256);
    strcpy((char *)D_00991D74, (char *)D_00991D64);
    strcat((char *)D_00991D74, "minigame/");
    return D_00991D74;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004076AF ff7 func_004076AF */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_004076AF(void)
{
    memset((char *)D_00991D74, 0, 256);
    strcpy((char *)D_00991D74, (char *)D_00991D64);
    strcat((char *)D_00991D74, "minigame/");
    return D_00991D74;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00407720 ff7 func_00407720 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_00407720(void)
{
    memset((char *)D_00991D74, 0, 256);
    strcpy((char *)D_00991D74, (char *)D_00991D64);
    strcat((char *)D_00991D74, "minigame/");
    return D_00991D74;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00407791 ff7 func_00407791 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_00407791(void)
{
    memset((char *)D_00991D74, 0, 256);
    strcpy((char *)D_00991D74, (char *)D_00991D64);
    strcat((char *)D_00991D74, "minigame/");
    return D_00991D74;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00407802 ff7 func_00407802 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_00407802(void)
{
    memset((char *)D_00991D74, 0, 256);
    strcpy((char *)D_00991D74, (char *)D_00991D64);
    strcat((char *)D_00991D74, "minigame/");
    return D_00991D74;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00407873 ff7 func_00407873 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_00407873(void)
{
    memset((char *)D_00991D74, 0, 256);
    strcpy((char *)D_00991D74, (char *)D_00991D64);
    strcat((char *)D_00991D74, "minigame/");
    return D_00991D74;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004078E4 ff7 func_004078E4 */
S_00428FFC_mC *func_004078E4(void)
{
    return D_00991D5C;
}

/* @draft 0x004078EE ff7 func_004078EE */
S_00428FFC_mC *func_004078EE(void)
{
    return D_00991D58;
}

/* @draft 0x004078F8 ff7 func_004078F8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_004078F8(int arg0)
{
    int local_4i;

    switch (arg0) {
    case 0:
        strcpy(D_00991C48, (char *)D_00991D64);
        strcat(D_00991C48, "field/char.lgp");
        break;
    case 1:
        strcpy(D_00991C48, (char *)D_00991D64);
        strcat(D_00991C48, "field/flevel.lgp");
        break;
    case 2:
        strcpy(D_00991C48, (char *)D_00991D68);
        strcat(D_00991C48, "battle/battle.lgp");
        break;
    case 3:
        strcpy(D_00991C48, (char *)D_00991D68);
        strcat(D_00991C48, "battle/magic.lgp");
        break;
    case 4:
        strcpy(D_00991C48, (char *)D_00991D68);
        strcat(D_00991C48, "menu/menu_us.lgp");
        break;
    case 5:
        strcpy(D_00991C48, (char *)D_00991D64);
        strcat(D_00991C48, "wm/world_us.lgp");
        break;
    case 6:
        strcpy(D_00991C48, (char *)func_004076AF());
        strcat(D_00991C48, "condor.lgp");
        break;
    case 7:
        strcpy(D_00991C48, (char *)func_0040763E());
        strcat(D_00991C48, "chocobo.lgp");
        break;
    case 8:
        strcpy(D_00991C48, (char *)func_00407720());
        strcat(D_00991C48, "high-us.lgp");
        break;
    case 9:
        strcpy(D_00991C48, (char *)func_00407791());
        strcat(D_00991C48, "coaster.lgp");
        break;
    case 10:
        strcpy(D_00991C48, (char *)func_00407802());
        strcat(D_00991C48, "snowboard-us.lgp");
        break;
    case 11:
        local_4i = func_0073A5A7();
        if (local_4i) {
            strcpy(D_00991C48, (char *)local_4i);
        }
        break;
    case 14:
        strcpy(D_00991C48, (char *)D_00991D68);
        strcat(D_00991C48, "cd/moviecam.lgp");
        break;
    case 15:
        strcpy(D_00991C48, (char *)D_00991D68);
        strcat(D_00991C48, "cd/cr_us.lgp");
        break;
    case 16:
        strcpy(D_00991C48, (char *)func_0040762A());
        strcat(D_00991C48, "cd/disc_us.lgp");
        break;
    case 17:
        strcpy(D_00991C48, (char *)func_00407873());
        strcat(D_00991C48, "sub.lgp");
    }
    return (int)D_00991C48;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
