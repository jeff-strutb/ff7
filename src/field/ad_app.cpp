#include "game.h"

/* @draft 0x0060D780 ff7 func_0060D780 */
void func_0060D780(int arg0, int arg1, int arg2, int arg3)
{
    D_00CF0890 = arg0;
    D_00CF0898 = arg2;
    D_00CF0894 = arg1;
    D_00CF089C = arg3;
}

/* @draft 0x0060D7A7 ff7 func_0060D7A7 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0060D7A7(int arg0, int arg1)
{
    D_00CF0888 = arg0;
    D_008FBAD0 = 1;
    D_00CF088C = arg1;
    if (arg1 == 2) {
        func_0060D780(0, 0, 640, 448);
        D_00CF08A0 = 2;
        D_00CF08A4 = 320;
        D_00CF08A8 = 240;
        D_00CF08AC = 320;
        D_00CF08B0 = 224;
        D_00CF08C8 = 224.0f;
        D_00CF08CC = 32.0f;
        D_00CF08C4 = 31.0f;
        D_00CF08D0 = 0.125f;
        D_00CF08D4 = 0.969f;
        D_00CF08B4 = 0;
        D_00CF08B8 = 0;
        D_00CF08BC = 580;
        D_00CF08C0 = 34;
        strcpy(D_00CF08D8, "hand_1.tim");
    } else {
        D_00CF08A0 = 1;
        D_00CF08CC = 16.0f;
        strcpy(D_00CF08D8, "hand.tim");
        D_00CF08A4 = 160;
        D_00CF08A8 = 120;
        D_00CF08AC = 160;
        D_00CF08B0 = 112;
        D_00CF08C8 = 224.0f;
        D_00CF08C4 = 15.0f;
        D_00CF08D0 = 0.125f;
        D_00CF08D4 = 0.934f;
        if (!arg1) {
            func_0060D780(0, 0, 320, 224);
            D_00CF08B4 = 0;
            D_00CF08B8 = 0;
            D_00CF08BC = 290;
            D_00CF08C0 = 17;
        } else {
            D_00CF08A4 = 320;
            D_00CF08A8 = 240;
            func_0060D780(160, 120, 320, 224);
            D_00CF08B4 = 160;
            D_00CF08B8 = 120;
            D_00CF08BC = 450;
            D_00CF08C0 = 137;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0060D9C9 ff7 func_0060D9C9 */
void func_0060D9C9(S_0060D9C9_8 *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        func_00673D8D(arg0->f0C, arg1);
        func_0065F610((int)arg0, "C:\\FF7\\field\\src\\ad_app.cpp", 241);
    }
}

/* @draft 0x0060D9FD ff7 func_0060D9FD */
S_00428FFC_mC *func_0060D9FD(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 16, "C:\\FF7\\field\\src\\ad_app.cpp", 249);
    if (local_4i) {
        local_4i->f00 = 1e-45f;
        local_4i->f04 = 1e-45f;
        local_4i->f08 = 6e-45f;
    }
    return local_4i;
}

/* @draft 0x0060DA44 ff7 func_0060DA44 */
void func_0060DA44(S_0040AA70_m8 *arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 18; local_4i++) {
        D_00CF0830[local_4i] = 1;
    }
    arg0->f9A0 = D_00CB3930[D_00CF0B18].f04;
    *(int *)&D_00CB3928 = arg0->f9A0;
    D_008FBACC = 1;
    D_00CF090C = D_00CB3930[D_00CF0B18].f00;
    D_00CF08F8 = D_00CB3930[D_00CF0B18].f98;
    D_00CF08FC = D_00CB3930[D_00CF0B18].fA4;
    D_008FBADC = D_00CB3930[D_00CF0B18].f9C;
    D_00CF093C = D_00CB3930[D_00CF0B18].fA0;
    D_00CF1168 = 0;
    D_00CF116C = D_00CF1168;
    D_00CF1164 = D_00CF116C;
    for (local_4i = 0; local_4i < 18; local_4i++) {
        D_00CF0FE0[local_4i] = *(int *)((char *)D_00CB3930 + D_00CF0B18 * 208 + local_4i * 4 + 8);
        D_00CF0F98[local_4i] = *(int *)((char *)D_00CB3930 + D_00CF0B18 * 208 + local_4i * 4 + 80);
        D_00CF10F8[local_4i] = *(s8 *)((char *)D_00CB3930 + D_00CF0B18 * 208 + local_4i + 168);
    }
    D_00CF0910 = D_00CB3930[D_00CF0B18].fBA;
    D_00CF0C48 = D_00CB3930[D_00CF0B18].fBC;
    *(Block16 *)&D_00CF0878 = *(Block16 *)((char *)D_00CB3930 + D_00CF0B18 * 208 + 192);
    func_0063A820(D_00CF0B18);
    if (D_00CF0B18 == 389) {
        func_0073BD24();
    }
}

/* @draft 0x0060DC5D ff7 func_0060DC5D */
int func_0060DC5D(S_0040AA70_m8 *arg0)
{
    S_00673C7E_8 *local_7C;
    int unused_78f;
    int local_74l[29];

    local_7C = (S_00673C7E_8 *)(int)local_74l;
    func_00644730(arg0, local_7C);
    D_00CF0C10 = 0;
    D_00CF0C14 = 0;
    D_00CF0C18 = 0;
    D_00CF0C1C = 0;
    D_00CF157C = 1;
    D_008FCA60 = -0x7f000001;
    D_00CF0938 = 0;
    if (!D_008FBAD8) {
        func_0062FA53((int *)D_00CF0AF8);
    } else {
        func_0062F942((int *)D_00CF0AF8);
    }
    func_0063F194();
    func_0062B661();
    func_00661628(0, 0);
    D_00991DC8 = 0;
    D_00CB1AC4 = 0x7fff;
    D_00CB1AC0 = 0x7fff;
    func_00675C7E(arg0);
    if (1) {
        func_0062088B();
        func_00673D06(4, local_7C);
        if (D_00CF1470 == 2) {
            local_7C->f00 |= 0x24;
        }
        func_0063FF3D(arg0, local_7C);
        func_00673C7E(local_7C);
        local_7C->f00 |= 0x2000000;
        func_00673D79(6, local_7C);
        if (D_008FBAD8) {
            local_7C->f44 = 1;
            local_7C->f48 = 0;
            local_7C->f4C = 0;
        }
        if (!func_0063E1EB(local_7C, arg0)) {
            return 0;
        }
        func_0063BB98();
    } else {
        return 0;
    }
    return 1;
}

/* @draft 0x0060DDE9 ff7 func_0060DDE9 */
void func_0060DDE9(S_0040AA70_m8 *arg0)
{
    int local_74g[9];
    int local_50e;
    int unused_4Cb[7];
    int local_30c;
    int local_2Cd;
    int local_28o;
    int unused_24g[9];

    func_00673D06(0, (S_00673C7E_8 *)(int)local_74g);
    if (D_008FBAD8) {
        local_30c = 1;
        local_2Cd = 1;
        local_28o = 0;
    }
    local_50e = (int)D_008FBCAC;
    D_00CF15B0[0] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_74g, "sibuki1.tim", arg0->f910);
    D_00CF15B4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_74g, "sibuki2.tim", arg0->f910);
    D_00CF15B8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_74g, "sibuki3.tim", arg0->f910);
    D_00CF15BC = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_74g, "sibuki4.tim", arg0->f910);
}

/* @draft 0x0060DEB6 ff7 func_0060DEB6 */
void func_0060DEB6(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        if (D_00CF15B0[local_4i]) {
            func_00670996((S_00428FFC_mC *)D_00CF15B0[local_4i]);
            D_00CF15B0[local_4i] = 0;
        }
    }
}

/* @draft 0x0060DF06 ff7 func_0060DF06 */
void func_0060DF06(S_0040AA70_m8 *arg0, int arg1, int arg2)
{
    int local_74h[17];
    int local_30d;
    int local_2Cf;
    int local_28n;
    int unused_24g[9];

    D_00CF0918 = 0;
    D_00CF0C44 = 0;
    func_0064141A(arg0);
    func_0060EE22();
    func_006460A0();
    func_00620B4D(arg1);
    func_0063CCA2(arg2);
    func_00620D26();
    func_00633930();
    func_00645FCF();
    D_00CF146C = 1;
    func_00673C7E((S_00673C7E_8 *)(int)local_74h);
    func_00673D79(4, (S_00673C7E_8 *)(int)local_74h);
    local_30d = 1;
    local_2Cf = 1;
    local_28n = 0;
    func_0060D435(arg0, (S_00673C7E_8 *)(int)local_74h);
    func_0060DDE9(arg0);
    func_0063AA56(arg0);
    D_00CB2484 = 0;
    D_00CF0904 = 0;
    D_00CB0C98 = 0;
}

/* @draft 0x0060DFDF ff7 func_0060DFDF */
void func_0060DFDF(void)
{
    func_00620E94();
    func_006460F3();
    func_00648707();
    func_00633999();
    if (D_00CF0B40) {
        func_00670996(D_00CF0B40);
        D_00CF0B40 = 0;
    }
    func_0063AB37();
    func_0060DEB6();
    D_00CF0918 = 0;
}

/* WHAT IT DOES: Starts the field module when the game enters it.
 * HOW: Coming back from another module (D_00CB2434 is 5 or 13) it only sets the renderer up again and, for 5, the
 *      fade's values. Otherwise it builds the path NAME\NAME.ate of the field D_00CB2C80, loads it and sets up what the
 *      field needs. The condition around the last part is always true.
 * Entry: the renderer. Exit: nothing; the field globals and the renderer are set. */
/* @implements 0x0060E02D ff7 func_0060E02D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0060E02D(S_0040AA70_m8 *arg0)
{
    int local_384d;
    int local_380c[32];
    int local_300g[32];
    int local_280[95];
    int local_104c;
    int local_100a[64];

    D_00CF122C = 0;
    D_00CF1144 = 0;
    func_006648F0("Field Start\n");
    func_006491B0();
    if (D_00CB2434 == 2 && D_00CF0C44) {
        D_00CF0918 = 1;
    } else {
        D_00CF0918 = 0;
    }
    D_008FBAC8 = 1;
    if (D_00CB2434 == 5 || D_00CB2434 == 13) {
        arg0->f9A0 = 0x42480000;
        arg0->f9A4 = 32000.0f;
        ((int (*)(double))func_0066146A)(D_00CF08C8);
        func_0060DA44(arg0);
        func_00682A60((int *)(int)local_280);
        local_280[0] = 0x4051;
        func_00682A6E((int *)(int)local_280);
        func_0066014A(D_00CF0890, D_00CF0894, D_00CF0898, D_00CF089C, arg0);
        if (D_00CB2434 != 13) {
            D_00CF11A0 = 0;
            D_00CB2484 = 1;
            D_00CB2488 = 16;
            D_00CB2486 = 256;
            D_00CB248A = 0;
            D_00CB248C = 0;
            D_00CB248E = 0;
        }
    } else {
        func_00620EC4(D_00CB2C80, (S_00620EC4_C *)(int)local_300g);
        strcpy((char *)(int)local_380c, (char *)(int)local_300g);
        strcat((char *)(int)local_380c, "\\");
        strcat((char *)(int)local_380c, (char *)(int)local_300g);
        strcat((char *)(int)local_380c, ".ate");
        D_00CF0B18 = D_00CB2C80;
        if (func_0060B940((int)local_380c)) {
            func_0062117E();
            if (!D_00CF0ADC) {
                func_0060E491(arg0, 1);
            }
            D_00CF0908 = 1;
        }
        D_008FBAD8 = 1;
        local_104c = 0;
        if (1) {
            arg0->f9A0 = 0x42480000;
            arg0->f9A4 = 32000.0f;
            ((int (*)(double))func_0066146A)(D_00CF08C8);
            func_00682A60((int *)(int)&local_384d);
            local_384d = 0x4051;
            func_00682A6E((int *)(int)&local_384d);
            func_0060DA44(arg0);
            func_00673C71(0x100000);
            func_00660965(0, arg0);
            func_006390C7(arg0);
            local_104c = 1;
            func_0064160B(arg0);
            GetCurrentDirectoryA(256, (int)local_100a);
            if (D_008FBAD8) {
                func_00673C5A(0);
            }
            func_00645FC0();
            func_00642A80();
            func_0066014A(D_00CF0890, D_00CF0894, D_00CF0898, D_00CF089C, arg0);
            D_00CF0F40 = arg0->f30 / 30.0 - 10000.0;
            local_104c = func_0060DC5D(arg0);
            D_00CF0904 = 1;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0060E3CD ff7 func_0060E3CD */
void func_0060E3CD(int arg0)
{
    if (D_00CB108C == 23 || D_00CB108C == 2) {
        D_00CF0918 = 1;
    } else {
        D_00CF0918 = 0;
    }
    func_0063A9B8();
    func_00642A80();
    func_00646FD0();
    func_00648707();
    func_0063DED8();
    func_006207DB();
    func_006447F3();
    if (!D_00CF0918) {
        func_0062116F();
    }
    D_00CF0918 = 0;
    func_00641486();
    func_006648F0("Field Quit\n");
}

/* @draft 0x0060E44D ff7 func_0060E44D */
void func_0060E44D(int arg0, int arg1, int arg2, int arg3)
{
    SetBkColor(arg3, 0xff0000);
    SetTextColor(arg3, 0xffff);
    TextOutA(arg3, arg0, arg1, arg2, lstrlenA(arg2));
}

/* @draft 0x0060E491 ff7 func_0060E491 */
void func_0060E491(S_0040AA70_m8 *arg0, int arg1)
{
    int local_1Ck[2];
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    if (arg1 && (int)func_0060E3CD) {
        func_0060E3CD((int)arg0);
    }
    D_00CB2434 = 1;
    func_00642D4C();
    func_00649240();
    local_Cg = (int)func_00409026;
    local_8g = (int)func_00409D31;
    local_4i = (int)func_00409D79;
    local_14g = (int)func_00408EE6;
    local_10e = (int)func_00409007;
    func_006667B2((int)local_1Ck, arg0);
}

/* @draft 0x0060E4FC ff7 func_0060E4FC */
void func_0060E4FC(S_0040AA70_m8 *arg0, int arg1)
{
    D_00CB108C = 19;
    func_0060E491(arg0, 1);
}

/* @draft 0x0060E518 ff7 func_0060E518 */
void func_0060E518(void)
{
    D_00CF1144 = 0;
}

/* WHAT IT DOES: Runs one frame of the field: either draws it or changes to the next field.
 * HOW: While func_0063BF6F says no it runs the field, and leaves when func_0063BA8D says so. Otherwise it clears the
 *      screen, to a colour when D_00CF1164 to D_00CF116C are all 200 or more, frees the old field, builds the path of
 *      the new one from its number D_00CB243A, loads it and starts it. When loading fails the module is left.
 * Entry: the renderer. Exit: nothing; the field globals are changed. */
/* @implements 0x0060E527 ff7 func_0060E527 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0060E527(S_0040AA70_m8 *arg0)
{
    int local_194m[32];
    int local_114m[32];
    int local_94e[32];
    int local_14e;
    float local_10c;
    float local_Ch;
    float local_8g;
    int local_4i;

    local_14e = 0;
    func_0065FE40((int)D_00CF0F88);
    if (!D_008FBACC) {
        arg0->fA48 = 1;
    } else {
        D_008FBACC = 0;
    }
    if (D_00CF1144 < 10) {
        D_00CF1144++;
    }
    if (!func_0063BF6F()) {
        local_14e = func_0063BA8D();
        if (local_14e) {
            if (local_14e == 1) {
                func_0060E491(arg0, 0);
            } else {
                func_0060E491(arg0, 1);
            }
            return;
        }
        D_00CF092C = 0;
        func_0066689D(arg0);
        *(int *)&local_10c = D_00CF0878;
        *(int *)&local_Ch = D_00CF087C;
        *(int *)&local_8g = D_00CF0880;
        local_4i = D_00CF0884;
        func_0066022C((int)&local_10c, arg0);
        func_006600F6(arg0);
        func_00649167();
        func_0063922B();
        func_0063885E(arg0);
    } else {
        D_00CF0914 = 1;
        D_00CF0918 = 0;
        if (D_00CF1164 >= 200 && (D_00CF116C >= 200 && D_00CF1168 >= 200)) {
            local_8g = (float)(D_00CF1164 / 255);
            local_Ch = (float)(D_00CF116C / 255);
            local_10c = (float)(D_00CF1168 / 255);
            local_4i = 0x3f800000;
        } else {
            local_8g = 0.0f;
            local_Ch = 0.0f;
            local_10c = 0.0f;
            local_4i = 0x3f800000;
        }
        D_00CF1164 = 0;
        D_00CF116C = 0;
        D_00CF1168 = 0;
        func_0066022C((int)&local_10c, arg0);
        func_006600F6(arg0);
        func_00641677();
        func_006600F6(arg0);
        func_0063A9B8();
        func_00648707();
        func_00646FD0();
        func_00642A80();
        func_0063DED8();
        func_0062116F();
        func_006207DB();
        func_006447F3();
        if (!D_008FBAC8) {
            func_0060E4FC(arg0, (int)&D_00CF11A8);
        } else {
            D_00CF1148 = 0;
            func_0066689D(arg0);
            func_00620EC4(D_00CB243A, (S_00620EC4_C *)(int)local_94e);
            strcpy((char *)(int)local_194m, (char *)(int)local_94e);
            strcat((char *)(int)local_194m, "\\");
            strcat((char *)(int)local_194m, (char *)(int)local_94e);
            strcat((char *)(int)local_194m, ".ate");
            D_00CF0B18 = D_00CB243A;
            if (func_0060B940((int)local_194m)) {
                func_0062117E();
                if (!D_00CF0ADC) {
                    func_0060E4FC(arg0, (int)local_114m);
                } else {
                    D_00CF0904 = 1;
                    func_006390C7(arg0);
                    func_0060DC5D(arg0);
                    D_00CF092C = 1;
                    arg0->fA48 = 0;
                }
            } else {
                func_0060E4FC(arg0, (int)local_114m);
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Runs one frame of the field , or changes to the next field, and tells whether the field goes on.
 * HOW: The same steps as func_0060E527, but the screen is cleared before func_0063BA8D is asked.
 * Entry: the renderer. Exit: 1 when the field goes on, 0 when the field module is left. */
/* @implements 0x0060E8DC ff7 func_0060E8DC */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0060E8DC(S_0040AA70_m8 *arg0)
{
    int local_194m[32];
    int local_114m[32];
    int local_94e[32];
    int local_14e;
    float local_10c;
    float local_Ch;
    float local_8g;
    int local_4i;

    local_14e = 0;
    func_0065FE40((int)D_00CF0F88);
    if (!D_008FBACC) {
        arg0->fA48 = 1;
    } else {
        D_008FBACC = 0;
    }
    if (D_00CF1144 < 10) {
        D_00CF1144++;
    }
    if (!func_0063BF6F()) {
        D_00CF092C = 0;
        func_0066689D(arg0);
        *(int *)&local_10c = D_00CF0878;
        *(int *)&local_Ch = D_00CF087C;
        *(int *)&local_8g = D_00CF0880;
        local_4i = D_00CF0884;
        func_0066022C((int)&local_10c, arg0);
        func_006600F6(arg0);
        func_00649167();
        func_0063922B();
        local_14e = func_0063BA8D();
        if (local_14e) {
            if (local_14e == 1) {
                func_0060E491(arg0, 0);
            } else {
                func_00638771(arg0);
                func_0060E491(arg0, 1);
            }
            return 0;
        }
    } else {
        D_00CF0914 = 2;
        D_00CF0918 = 0;
        if (D_00CF1164 >= 200 && (D_00CF116C >= 200 && D_00CF1168 >= 200)) {
            local_8g = (float)(D_00CF1164 / 255);
            local_Ch = (float)(D_00CF116C / 255);
            local_10c = (float)(D_00CF1168 / 255);
            local_4i = 0x3f800000;
        } else {
            local_8g = 0.0f;
            local_Ch = 0.0f;
            local_10c = 0.0f;
            local_4i = 0x3f800000;
        }
        D_00CF1164 = 0;
        D_00CF116C = 0;
        D_00CF1168 = 0;
        func_0066022C((int)&local_10c, arg0);
        func_006600F6(arg0);
        func_00641677();
        func_006600F6(arg0);
        func_0063A9B8();
        func_00648707();
        func_00646FD0();
        func_00642A80();
        func_0063DED8();
        func_0062116F();
        func_006207DB();
        func_006447F3();
        if (!D_008FBAC8) {
            func_0060E4FC(arg0, (int)&D_00CF11A8);
            return 0;
        }
        D_00CF1148 = 0;
        func_0066689D(arg0);
        func_00620EC4(D_00CB243A, (S_00620EC4_C *)(int)local_94e);
        strcpy((char *)(int)local_194m, (char *)(int)local_94e);
        strcat((char *)(int)local_194m, "\\");
        strcat((char *)(int)local_194m, (char *)(int)local_94e);
        strcat((char *)(int)local_194m, ".ate");
        D_00CF0B18 = D_00CB243A;
        if (func_0060B940((int)local_194m)) {
            func_0062117E();
            if (!D_00CF0ADC) {
                func_0060E4FC(arg0, (int)local_114m);
                return 0;
            }
            D_00CF0904 = 1;
            func_006390C7(arg0);
            func_0060DC5D(arg0);
            D_00CF092C = 1;
            arg0->fA48 = 0;
        } else {
            func_0060E4FC(arg0, (int)local_114m);
            return 0;
        }
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0060ECA1 ff7 func_0060ECA1 */
void func_0060ECA1(int arg0, int arg1, u16 arg2, S_0060ECA1_14 *arg3)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = arg2;
    local_8 = (u16)((u32)*(int *)&arg2 >> 16 & 0xffff);
    arg3->f840 = local_4i;
    arg3->f844 = local_8;
    local_Cb = arg0;
}

/* @draft 0x0060ECE9 ff7 func_0060ECE9 */
void func_0060ECE9(void)
{
    int unused_18o[5];
    int local_4i;

    local_4i = (int)"TEST.A";
}

/* @draft 0x0060ECFA ff7 func_0060ECFA */
void func_0060ECFA(int arg0, int arg1)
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
        local_4i->f9A0 = 0x42480000;
        local_4i->f9A4 = 32000.0f;
        local_4i->f984 = 1;
        ((int (*)(double))func_0066146A)(D_00CF08C8);
        func_00682A60((int *)(int)&local_8);
        local_8 = 0x4051;
        func_00682A6E((int *)(int)&local_8);
        local_Cb = (S_00428FFC_mC *)"APP.CFG";
        func_00699D60(local_Cb, local_4i);
        func_00675C7E(local_4i);
    }
}

/* WHAT IT DOES: Nothing.
 * HOW: The body is empty but for a 212 byte local that is never used. The original also saves and restores ESI and
 *      EDI, so its source had a statement that used both and made no code. What it said cannot be told from the
 *      program, so it is not written here.
 * Entry: one value that is not used. Exit: nothing. */
/* @draft 0x0060EE11 ff7 func_0060EE11 */
void func_0060EE11(int arg0)
{
    int unused_D4n[53];
}

/* @draft 0x0060EE22 ff7 func_0060EE22 */
void func_0060EE22(void)
{
    int local_8a;
    int local_4i;

    D_00CF093C = 0;
    for (local_4i = 0; local_4i < 0x4b0; local_4i++) {
        D_00CB3930[local_4i].f04 = 0x42480000;
        D_00CB3930[local_4i].f98 = 0;
        D_00CB3930[local_4i].fA4 = 0;
        D_00CB3930[local_4i].f9C = -1;
        D_00CB3930[local_4i].fA0 = 0;
        D_00CB3930[local_4i].fBA = 0;
        if (local_4i != 90) {
            D_00CB3930[local_4i].fC8 = 0;
            D_00CB3930[local_4i].fC4 = 0;
            D_00CB3930[local_4i].fC0 = 0;
            D_00CB3930[local_4i].fCC = 0x3f800000;
        } else {
            D_00CB3930[local_4i].fC8 = 0;
            D_00CB3930[local_4i].fC4 = 0x3d408312;
            D_00CB3930[local_4i].fC0 = 0x3dc00000;
            D_00CB3930[local_4i].fCC = 0x3f800000;
        }
        D_00CB3930[local_4i].f00 = 0;
        for (local_8a = 0; local_8a < 18; local_8a++) {
            *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 8) = 0;
            *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 80) = 0;
            *(u8 *)((char *)D_00CB3930 + local_4i * 208 + local_8a + 168) = 1;
        }
        if (local_4i == 466) {
            D_00CB3930[local_4i].f04 = 0x3f800000;
            for (local_8a = 0; local_8a < 18; local_8a++) {
                *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 8) = 31;
                *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 80) = -16;
            }
        }
        if (local_4i == 154) {
            D_00CB3930[local_4i].f50 = 9;
            D_00CB3930[local_4i].f54 = 7;
        }
        if (local_4i == 155) {
            D_00CB3930[local_4i].f50 = 9;
        }
        if (local_4i == 204) {
            D_00CB3930[local_4i].f20 = 11;
            D_00CB3930[local_4i].f24 = 11;
            D_00CB3930[local_4i].f6C = -34;
            D_00CB3930[local_4i].f68 = -34;
        }
        if (local_4i == 294) {
            D_00CB3930[local_4i].f50 = 4;
            D_00CB3930[local_4i].f08 = -10;
            D_00CB3930[local_4i].f54 = 4;
            D_00CB3930[local_4i].f0C = -10;
            D_00CB3930[local_4i].f58 = 4;
            D_00CB3930[local_4i].f10 = -10;
            D_00CB3930[local_4i].f5C = 0;
            D_00CB3930[local_4i].f14 = -10;
        }
        if (local_4i == 295) {
            D_00CB3930[local_4i].f50 = 8;
            D_00CB3930[local_4i].f08 = -10;
            D_00CB3930[local_4i].f54 = 2;
            D_00CB3930[local_4i].f0C = -12;
            D_00CB3930[local_4i].f58 = 4;
            D_00CB3930[local_4i].f10 = -10;
            D_00CB3930[local_4i].f5C = 0;
            D_00CB3930[local_4i].f14 = -10;
        }
        if (local_4i == 322) {
            D_00CB3930[local_4i].f60 = 25;
            D_00CB3930[local_4i].f64 = 25;
        }
        if (local_4i == 141) {
            for (local_8a = 0; local_8a < 18; local_8a++) {
                if (local_8a == 1) {
                    *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 8) = 22;
                } else {
                    *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 8) = 0;
                }
                *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 80) = 0;
            }
        }
        if (local_4i == 202) {
            for (local_8a = 0; local_8a < 18; local_8a++) {
                *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 80) = 11;
            }
        }
        if (local_4i == 704) {
            D_00CB3930[local_4i].fA9 = 0;
            D_00CB3930[local_4i].fAA = 0;
        }
        if (local_4i == 444) {
            for (local_8a = 0; local_8a < 18; local_8a++) {
                *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 80) = 10;
            }
        }
        if (local_4i == 323 || local_4i == 324) {
            for (local_8a = 0; local_8a < 18; local_8a++) {
                *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 80) = 12;
            }
        }
        if (local_4i == 258) {
            for (local_8a = 0; local_8a < 18; local_8a++) {
                *(int *)((char *)D_00CB3930 + local_4i * 208 + local_8a * 4 + 80) = 28;
            }
        }
        if (local_4i == 138) {
            D_00CB3930[local_4i].f04 = 0x41800000;
        }
        if (local_4i == 139) {
            D_00CB3930[local_4i].f04 = 0x41f00000;
        }
        if (local_4i == 253) {
            D_00CB3930[local_4i].fA0 = 1;
            D_00CB3930[local_4i].f04 = 0x42600000;
        }
        if (local_4i == 697) {
            D_00CB3930[local_4i].fA0 = 1;
        }
        if (local_4i == 414) {
            D_00CB3930[local_4i].fA0 = 1;
        }
    }
    for (local_4i = 0; local_4i < 55; local_4i++) {
        D_00CB3930[D_008FBB80[local_4i]].f04 = 0x44000000;
    }
    for (local_4i = 0; local_4i < 12; local_4i++) {
        D_00CB3930[D_008FBAE0[local_4i]].f00 = 1;
    }
    for (local_4i = 0; local_4i < 1; local_4i++) {
        D_00CB3930[D_008FBB10[local_4i]].f98 = D_008FBB18[local_4i];
    }
    for (local_4i = 1; local_4i < 2; local_4i++) {
        D_00CB3930[D_008FBB10[local_4i]].fA4 = D_008FBB18[local_4i];
    }
    for (local_4i = 0; local_4i < 9; local_4i++) {
        D_00CB3930[D_008FBB20[local_4i]].f9C = D_008FBB44[local_4i];
    }
    for (local_4i = 0; local_4i < 5; local_4i++) {
        D_00CB3930[D_008FBB68[local_4i]].fBA = 1;
    }
    func_0060F5CA();
}

/* @draft 0x0060F5CA ff7 func_0060F5CA */
int func_0060F5CA(void)
{
    int local_18;
    int unused_14a;
    S_00428FFC_mC *local_10e;
    int *local_Cg;
    S_005F42BB_m4 *local_8g;
    int local_4i;

    if (!D_008FBAD8) {
        return 1;
    }
    local_10e = func_006750F2("flevel.siz", 1);
    if (local_10e) {
        local_4i = func_00675A0A(local_10e, 1);
        local_8g = func_0065F871(local_4i, "C:\\FF7\\field\\src\\ad_app.cpp", 0x781);
        func_00675A5E(local_10e, 1, (int)local_8g, local_4i);
        local_Cg = (int *)local_8g;
        for (local_18 = 0; local_18 < 787; local_18++) {
            D_00CB3930[local_18].fBC = local_Cg[local_18] + 0x1e8480;
        }
        if (local_8g) {
            func_0065F610((int)local_8g, "C:\\FF7\\field\\src\\ad_app.cpp", 0x78e);
            local_8g = 0;
        }
    } else {
        return 0;
    }
    return 1;
}
