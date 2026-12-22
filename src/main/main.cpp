#include "game.h"

/* @draft 0x00407F50 ff7 func_00407F50 */
void func_00407F50(void)
{
    D_00CB2C8C = 0;
    D_00CB2C88 = 0;
}

/* @draft 0x00407F67 ff7 func_00407F67 */
void func_00407F67(u16 arg0)
{
    if (!(D_00DB2225 & 0x30)) {
        func_00736F40(241, 0, 0, 0, 0, 0, 0, 0, 0);
        func_0073EF29(arg0, 64, 127, 0);
    }
}

/* @draft 0x00407FAF ff7 func_00407FAF */
void func_00407FAF(void)
{
}

/* @draft 0x00407FB4 ff7 func_00407FB4 */
void func_00407FB4(void)
{
    D_00991D7C = 1;
    D_00CB2CF4 = D_00DB1EB0;
    D_00CB108C = D_00DB1EB4;
    if (!D_00CB108C) {
        D_00CB108C = 1;
    }
    D_00CB2C80 = D_00DB1EB6;
    D_00CB249C = D_00DB1EB6;
    D_00CB243C = D_00DB1EBA;
    D_00CB243E = D_00DB1EBC;
    D_00CB245A = D_00DB1EBE;
    D_00CB245C = D_00DB1EC0;
    D_00CB2D0C = D_00DB1EC1;
    D_00CB2D10 = D_00DB1EC2;
}

/* @draft 0x00408056 ff7 func_00408056 */
void func_00408056(void)
{
    if (D_00CB108C == 3) {
        D_00DB1EB0 = 2;
        D_00DB1EB4 = 3;
    } else {
        D_00DB1EB0 = 0;
        D_00DB1EB4 = 1;
    }
    D_00DB1EB6 = D_00CB2C80;
    D_00DB1EBA = D_00CB2D20[D_00CB2CDC].f0C >> 12;
    D_00DB1EBC = D_00CB2D20[D_00CB2CDC].f10 >> 12;
    D_00DB1EBE = D_00CB2D20[D_00CB2CDC].f78;
    D_00DB1EC0 = D_00CB2D20[D_00CB2CDC].f36;
    D_00DB1EC1 = D_00CB2D0C;
    D_00DB1EC2 = D_00CB2D10;
}

/* @draft 0x00408121 ff7 func_00408121 */
void func_00408121(void)
{
    D_00991D7C = 0;
    D_00DB21C4 = 1;
    D_00DB1EB0 = 0;
    D_00DB1EB4 = 1;
    D_00DB1EB6 = 116;
    D_00DB1EBA = 0;
    D_00DB1EBC = 0;
    D_00DB1EBE = 0;
    D_00DB1EC0 = 0;
    D_00DB1EC1 = 0;
    D_00DB1EC2 = 0;
}

/* @draft 0x00408183 ff7 func_00408183 */
void func_00408183(void)
{
    func_00736F40(244, 0, 0, 0, 0, 0, 0, 0, 0);
    func_0073F96C();
    D_00DAAB70 = D_00CB243A;
    D_00DAAB72 = D_00CB2476;
    D_00DAAB72 |= D_00CB2CFC;
    D_00CB2CFC = 0;
    func_00736F40(245, 0, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x004081FF ff7 func_004081FF */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_004081FF(void)
{
    int unused_304k[64];
    int local_204h;
    int local_200d[64];
    int local_100a[64];

    local_204h = 0;
    strcpy((char *)(int)local_100a, (char *)D_00991D64);
    strcat((char *)(int)local_100a, "field/char.lgp");
    if (!func_00674C31((char *)(int)local_100a, 0)) {
        sprintf((int)local_200d, (int)"Failed to load: %s\n", (int)local_100a);
        func_006648F0((char *)(int)local_200d);
        D_00CB108C = 19;
        return local_204h;
    }
    strcpy((char *)(int)local_100a, (char *)D_00991D64);
    strcat((char *)(int)local_100a, "field/flevel.lgp");
    if (!func_00674C31((char *)(int)local_100a, 1)) {
        sprintf((int)local_200d, (int)"Failed to load: %s\n", (int)local_100a);
        func_006648F0((char *)(int)local_200d);
        D_00CB108C = 19;
        return local_204h;
    }
    strcpy((char *)(int)local_100a, (char *)func_0040763E());
    strcat((char *)(int)local_100a, "chocobo.lgp");
    if (!func_00674C31((char *)(int)local_100a, 7)) {
        sprintf((int)local_200d, (int)"Failed to load: %s\n", (int)local_100a);
        func_006648F0((char *)(int)local_200d);
        D_00CB108C = 19;
        return local_204h;
    }
    strcpy((char *)(int)local_100a, (char *)func_004076AF());
    strcat((char *)(int)local_100a, "condor.lgp");
    if (!func_00674C31((char *)(int)local_100a, 6)) {
        sprintf((int)local_200d, (int)"Failed to load: %s\n", (int)local_100a);
        func_006648F0((char *)(int)local_200d);
        D_00CB108C = 19;
        return local_204h;
    }
    strcpy((char *)(int)local_100a, (char *)D_00991D64);
    strcat((char *)(int)local_100a, "wm/world_us.lgp");
    if (!func_00674C31((char *)(int)local_100a, 5)) {
        sprintf((int)local_200d, (int)"Failed to load: %s\n", (int)local_100a);
        func_006648F0((char *)(int)local_200d);
        D_00CB108C = 19;
        return local_204h;
    }
    strcpy((char *)(int)local_100a, (char *)D_00991D68);
    strcat((char *)(int)local_100a, "cd/moviecam.lgp");
    if (!func_00674C31((char *)(int)local_100a, 14)) {
        sprintf((int)local_200d, (int)"Failed to load: %s\n", (int)local_100a);
        func_006648F0((char *)(int)local_200d);
        D_00CB108C = 19;
        return 0;
    }
    local_204h = 1;
    return local_204h;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00408646 ff7 func_00408646 */
void func_00408646(void)
{
    func_0067563D(0);
    func_0067563D(1);
    func_0067563D(7);
    func_0067563D(6);
    func_0067563D(5);
    func_0067563D(14);
}

/* @draft 0x00408687 ff7 func_00408687 */
void func_00408687(int arg0, int arg1, int arg2, int arg3)
{
    SetBkColor(arg3, 0xff0000);
    SetTextColor(arg3, 0xffff);
    TextOutA(arg3, arg0, arg1, arg2, lstrlenA(arg2));
}

/* @draft 0x004086CB ff7 func_004086CB */
void func_004086CB(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        func_00673D8D((int *)arg0->f8C, arg1);
        func_0065F610((int)arg0, "C:\\FF7\\Src\\main\\main.cpp", 521);
    }
}

/* @draft 0x00408702 ff7 func_00408702 */
void func_00408702(S_00428FFC_mC *arg0)
{
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < 22; local_4i++) {
            *(int *)((char *)arg0 + local_4i * 4 + 52) = 0;
        }
        arg0->f3C = (S_00428FFC_mC *)1;
        arg0->f40 = (S_005F42BB_m4 *)1;
        arg0->f58 = (S_00428FFC_mC *)1;
        arg0->f70 = (S_00428FFC_mC *)1;
        arg0->f74 = (S_00428FFC_mC *)1;
    }
}

/* @draft 0x0040876A ff7 func_0040876A */
S_00428FFC_mC *func_0040876A(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 144, "C:\\FF7\\Src\\main\\main.cpp", 556);
    if (local_4i) {
        local_4i->f00 = 1e-45f;
        local_4i->f04 = 1e-45f;
        local_4i->f0C = 6e-45f;
        local_4i->f18 = 1e-45f;
        func_00408702(local_4i);
    }
    return local_4i;
}

/* @draft 0x004087CA ff7 func_004087CA */
void func_004087CA(S_0040AA70_m8 *arg0)
{
    int local_4Ck[16];
    int local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = 0;
    local_8e = 0x449c4000;
    local_4i = 0x451c4000;
    func_0067B421((S_0067B3D1_8 *)(int)&local_Cd, (S_005EF440_m4 *)(int)local_4Ck);
    func_0067C291((int)local_4Ck, arg0);
}

/* @draft 0x00408809 ff7 func_00408809 */
void func_00408809(S_0040AA70_m8 *arg0)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_4i = func_00404D80();
    arg0->fA48 = 1;
    if (D_007B0B24) {
        local_Cf = 0;
        local_10d = 0;
        local_14i = 0;
        local_8f = 0x3f800000;
        if (local_4i == 2) {
            func_0066014A(0, 0, 640, 480, arg0);
        } else if (local_4i == 1) {
            func_0066014A(160, 120, 320, 240, arg0);
        } else if (!local_4i) {
            func_0066014A(0, 0, 320, 240, arg0);
        }
        func_0066022C((int)&local_14i, arg0);
        func_006600F6(arg0);
        func_0066006C(arg0);
        func_006600F6(arg0);
        func_0066006C(arg0);
    }
    arg0->fA48 = 0;
}

/* @draft 0x00408905 ff7 func_00408905 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00408905(S_0040AA70_m8 *arg0)
{
    int local_210k;
    int local_20Cm;
    int local_208h;
    int local_204c[64];
    int local_104c;
    int local_100a[64];

    local_104c = 0;
    D_0099E868 = 0;
    D_00991D78 = 0;
    if (D_00CB108C == 19) {
        return 0;
    }
    if (D_00991D80) {
        func_0065FDBC();
    }
    D_00991D90 = func_0040876A();
    D_00CB108C = 27;
    local_208h = 0;
    if (func_00677761(arg0)) {
        local_210k = 0;
        func_006B7F4D();
        func_0041A120(arg0);
        func_006C48AC();
        func_0041B048(200, 50);
        func_00408121();
        if (D_00991D50) {
            if (!func_0073A5C0(D_00991D58, D_00991D54, arg0->f5C)) {
                D_00CB108C = 19;
                return 0;
            }
            func_0073BEB3(43, 0);
        }
        if (D_00991D60) {
            func_00737940(D_00991D5C, arg0->f5C);
        }
        strcpy((char *)(int)local_100a, (char *)D_00991D68);
        strcat((char *)(int)local_100a, "menu/menu_us.lgp");
        if (!func_00674C31((char *)(int)local_100a, 4)) {
            sprintf((int)local_204c, (int)"Failed to load: %s\n", (int)local_100a);
            func_006648F0((char *)(int)local_204c);
            D_00CB108C = 19;
            return local_208h;
        }
        strcpy((char *)(int)local_100a, (char *)D_00991D68);
        strcat((char *)(int)local_100a, "battle/battle.lgp");
        if (!func_00674C31((char *)(int)local_100a, 2)) {
            sprintf((int)local_204c, (int)"Failed to load: %s\n", (int)local_100a);
            func_006648F0((char *)(int)local_204c);
            D_00CB108C = 19;
            return 0;
        }
        strcpy((char *)(int)local_100a, (char *)D_00991D68);
        strcat((char *)(int)local_100a, "battle/magic.lgp");
        if (!func_00674C31((char *)(int)local_100a, 3)) {
            sprintf((int)local_204c, (int)"Failed to load: %s\n", (int)local_100a);
            func_006648F0((char *)(int)local_204c);
            D_00CB108C = 19;
            return 0;
        }
        if (!func_004081FF()) {
            return local_208h;
        }
        local_20Cm = func_00404D80();
        if (arg0->fA60 == 1) {
            local_104c = 1;
        }
        func_00673C5A(0);
        func_0060D7A7(local_104c, local_20Cm);
        func_007634D0(local_104c, local_20Cm);
        func_005F45A0(local_104c, local_20Cm);
        func_00761A00(func_0040763E());
        func_005F2E88(func_004076AF());
        strcpy((char *)(int)local_100a, (char *)D_00991D64);
        strcat((char *)(int)local_100a, "field/");
        func_0060DF06(arg0, (int)local_100a, (int)local_100a);
        func_00673C71(0x100000);
        func_00414FE7();
        local_210k = CoInitialize(0);
        if (local_210k < 0) {
            func_00414FE0("Failed to initialize COM (0x%8.8X)\n", local_210k);
        }
        while (ShowCursor(0) >= 0) {
        }
        if (D_00991D80) {
            func_0065FDBC();
        }
        func_004087CA(arg0);
        local_208h = 1;
        D_00CB1ED8 = 0;
        func_00401018();
        func_006C2606();
        func_00407F50();
        D_00CB2476 = 0;
        D_00CB2473 = 0;
        func_00401000();
        func_00736F40(192, 127, 0, 0, 0, 0, 0, 0, 0);
    }
    D_00CB2434 = 0;
    func_004074F0();
    ShowCursor(0);
    return local_208h;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00408E1C ff7 func_00408E1C */
void func_00408E1C(S_0040AA70_m8 *arg0)
{
    int local_4i;

    D_00CB108C = 19;
    func_0040B180();
    SystemParametersInfoA(97, 0, (int)&local_4i, 0);
    func_0040AB12();
    func_0060E3CD((int)arg0);
    func_004086CB(D_00991D90, arg0);
    func_00407337();
    func_00675784();
    if (D_00991D50) {
        func_0073BF7B(43, 15);
        func_0073A897();
    }
    if (D_00991D60) {
        func_0073811F();
    }
    func_0041A184();
    if (D_00CB2434 != 26) {
        func_006B7471();
    }
    func_0060DFDF();
    func_00741F10();
    func_00678F0B(arg0);
    func_00417841();
    CoUninitialize();
    func_00414FEC();
    if (D_00991D80) {
        func_0065FDBC();
        func_0065FDA9();
    }
}

/* @draft 0x00408EE6 ff7 func_00408EE6 */
void func_00408EE6(S_00408EE6_8 *arg0)
{
    func_006648F0("Entering MAIN\n");
    if ((D_00CB2434 == 1 || (D_00CB2434 == 21 || (D_00CB2434 == 22 || D_00CB2434 == 20))) && D_00DB21C4 != func_00404A7D()) {
        D_00CB2434 = D_00CB108C;
        D_00CB108C = 12;
    }
    arg0->fA48 = 0;
    if (D_00CB2439 == 5 || (D_00CB2439 == 26 || D_00CB2439 == 10)) {
        D_00CB2D08 = 0;
        D_00CB2D14 = 0;
        D_00CB2D18 = 0;
    }
    if (D_00CB2439 == 26) {
        D_00CB2439 = 0;
        D_00CB108C = 26;
        func_00736F40(192, 127, 0, 0, 0, 0, 0, 0, 0);
        func_00408121();
        func_00401018();
        func_006C2606();
        func_00407F50();
    } else if (D_00CB2439 == 10) {
        D_00CB2439 = 0;
        D_00CB108C = 25;
    }
}

/* @draft 0x00409007 ff7 func_00409007 */
void func_00409007(S_00409007_8 *arg0)
{
    func_006648F0("Exiting MAIN\n");
    arg0->fA48 = 1;
}

/* @draft 0x00409026 ff7 func_00409026 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00409026(S_0040AA70_m8 *arg0)
{
    int local_62Cg[64];
    int local_52Ci[64];
    int local_42Cg[64];
    int local_32Cn[64];
    int *local_22Cl;
    int *local_228i;
    int local_224f[64];
    int local_124h[64];
    int local_24b;
    int local_20c[2];
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    func_00666807((S_00666807_8 *)(int)local_20c, arg0);
    local_4i = 1;
    if (!arg0->f20) {
        if (!func_00418776()) {
            local_24b = 0;
            func_00660990(local_24b, arg0);
            arg0->fA48 = 1;
            func_0041800E(func_00676FBB(1));
            func_006609BB(arg0);
        }
        if (func_00418787()) {
            func_00417C87();
        }
        switch ((u32)D_00CB108C) {
        case 25:
            local_22Cl = 0;
            local_228i = 0;
            if (!D_00991D78) {
                func_00408809(arg0);
                D_00991D78 = 1;
                func_0073BD24();
                D_00CB108C = 25;
                strcpy((char *)(int)local_124h, (char *)D_00991D4C);
                strcat((char *)(int)local_124h, "ending2.avi");
                sprintf((int)local_224f, (int)"Opening movie: %s\n", (int)local_124h);
                func_006648F0((char *)(int)local_224f);
                local_22Cl = arg0->f74;
                local_228i = arg0->f78;
                func_00416A95((int)local_124h, 0, local_22Cl, local_228i);
                func_00417B85();
            } else {
                if (func_00418776()) {
                    func_00417841();
                    D_00CB108C = 28;
                }
            }
            D_00CB2434 = 25;
            break;
        case 26:
            func_00408809(arg0);
            func_0040AB12();
            local_18p = (int)func_00406367;
            local_10n = (int)func_004064D7;
            local_Cj = (int)func_00406797;
            local_8h = (int)func_00406770;
            local_14a = (int)func_00406436;
            func_006667B2((int)local_20c, arg0);
            break;
        case 16:
            func_00407FAF();
            D_00CB245E = 2;
            D_00CB2434 = 16;
            D_00CB108C = 1;
            break;
        case 23:
            local_18p = (int)func_0040164E;
            local_10n = (int)func_004021E9;
            local_14a = (int)func_0040213B;
            local_Cj = (int)func_00402EE2;
            local_8h = (int)func_00402EDD;
            func_006667B2((int)local_20c, arg0);
            D_00DB1EDC++;
            if (!D_00DB1EDC) {
                D_00DB1EDD++;
            }
            if (D_00CB1F38 == 1) {
                func_006C25A8();
                func_006C1EDE();
                D_00CB1F38 = 0;
            }
            if (D_00CB2434 == 1) {
                if (!D_00CB121C) {
                    if (D_00CB247C) {
                        func_00736F40(20, D_00CB247C, 0, 0, 0, 0, 0, 0, 0);
                    }
                    func_00408183();
                }
            } else {
                if (D_00CB2430 & ~0x7fffffff) {
                    D_00CB2CFC = 4;
                } else {
                    D_00CB2CFC = 0;
                }
                if (D_00CB2430 & 0x20000000) {
                    D_00CB2CFC |= 2;
                }
                D_00CB243A = D_00CB2430 & 0x3fffffff;
                func_00408183();
            }
            break;
        case 12:
            func_00408809(arg0);
            if (D_00DB21C4 != func_00404A7D()) {
                func_00408646();
                local_18p = (int)func_00404688;
                local_10n = (int)func_004047F6;
                local_Cj = (int)func_00404A78;
                local_8h = (int)func_00404A73;
                local_14a = (int)func_0040476C;
                func_006667B2((int)local_20c, arg0);
            } else {
                D_00CB245E = 2;
                D_00CB2434 = 12;
                D_00CB108C = 1;
            }
            break;
        case 27:
            func_00673C5A(0);
            strcpy((char *)(int)local_32Cn, (char *)D_00991D68);
            strcat((char *)(int)local_32Cn, "cd/cr_us.lgp");
            if (!func_00674C31((char *)(int)local_32Cn, 15)) {
                sprintf((int)local_42Cg, (int)"Failed to load: %s\n", (int)local_32Cn);
                func_006648F0((char *)(int)local_42Cg);
                D_00CB108C = 19;
                break;
            }
            if (D_00CB2434 == 26) {
                func_0079E2B7(0);
            } else {
                func_0079E2B7(7);
            }
            func_0079E2AA(0);
            local_18p = (int)func_0079D91F;
            local_10n = (int)func_0079DBE3;
            local_Cj = (int)func_0079DBD9;
            local_8h = (int)func_0079DBDE;
            local_14a = (int)func_0079DB6E;
            func_006667B2((int)local_20c, arg0);
            break;
        case 28:
            func_00673C5A(0);
            strcpy((char *)(int)local_52Ci, (char *)D_00991D68);
            strcat((char *)(int)local_52Ci, "cd/cr_us.lgp");
            if (!func_00674C31((char *)(int)local_52Ci, 15)) {
                sprintf((int)local_62Cg, (int)"Failed to load: %s\n", (int)local_52Ci);
                func_006648F0((char *)(int)local_62Cg);
                D_00CB108C = 19;
                break;
            }
            func_00408809(arg0);
            func_0079E2AA(1);
            local_18p = (int)func_0079D91F;
            local_10n = (int)func_0079DBE3;
            local_Cj = (int)func_0079DBD9;
            local_8h = (int)func_0079DBDE;
            local_14a = (int)func_0079DB6E;
            func_006667B2((int)local_20c, arg0);
            break;
        case 20:
            func_00673C5A(0);
            func_00736F40(192, 127, 0, 0, 0, 0, 0, 0, 0);
            func_006B7120();
            local_18p = (int)func_006C3570;
            local_10n = (int)func_006C27E3;
            local_Cj = (int)func_006C27D9;
            local_8h = (int)func_006C27DE;
            local_14a = (int)func_006C3773;
            func_006667B2((int)local_20c, arg0);
            break;
        case 22:
            func_00408809(arg0);
            func_00673C5A(0);
            func_006C2606();
            func_0060BB0B();
            func_00408121();
            func_00407FB4();
            func_006C1EDE();
            D_00CB2434 = 0;
            if (!func_0040AA70()) {
                D_00CB108C = 19;
            }
            break;
        case 21:
            func_00408809(arg0);
            func_00673C5A(0);
            if (func_00418791()) {
                func_00417841();
            }
            func_00407FB4();
            func_006C1EDE();
            D_00CB2434 = 0;
            if (!func_0040AA70()) {
                D_00CB108C = 19;
            }
            break;
        case 19:
            SendMessageA(arg0->f5C, 16, arg0->f60, 0);
            break;
        case 13:
            func_00408056();
            switch ((u32)D_00CB2439) {
            case 15:
                func_006C1F42();
                break;
            case 16:
                func_006C1F4C();
                break;
            case 17:
                func_006C1F56(D_00CB243A);
                break;
            case 21:
                func_006C1FF3();
                break;
            case 22:
                func_006C1FFD(D_00CB243A);
                break;
            case 23:
                func_006C200E(D_00CB243A);
                break;
            case 24:
                func_006C1F8E();
            }
            if (D_00CB2439 != 25) {
                func_0061C4E7();
            }
            D_00CB245E = 2;
            D_00CB2434 = 13;
            D_00CB108C = 1;
            break;
        case 5:
            func_00408809(arg0);
            func_00673C5A(0);
            func_00408056();
            if (D_00CB1F38 == 1) {
                func_006C25A8();
                func_006C1EDE();
                D_00CB1F38 = 0;
            }
            local_18p = (int)func_006C3570;
            local_10n = (int)func_006C27E3;
            local_Cj = (int)func_006C27D9;
            local_8h = (int)func_006C27DE;
            local_14a = (int)func_006C3773;
            func_006667B2((int)local_20c, arg0);
            break;
        case 17:
            func_00673C5A(0);
            local_18p = (int)func_006C3570;
            local_10n = (int)func_006C27E3;
            local_Cj = (int)func_006C27D9;
            local_8h = (int)func_006C27DE;
            local_14a = (int)func_006C3773;
            func_006667B2((int)local_20c, arg0);
            break;
        case 2:
            func_00408809(arg0);
            func_00673C5A(0);
            local_10n = (int)func_0041BA23;
            local_18p = (int)func_0041B270;
            local_14a = (int)func_0041B7ED;
            local_8h = 0;
            local_Cj = 0;
            func_006667B2((int)local_20c, arg0);
            break;
        case 1:
            func_00408809(arg0);
            func_00673C5A(0);
            func_0066070A(21, 1, arg0);
            local_10n = (int)func_0060E527;
            local_Cj = (int)func_0060ECA1;
            local_8h = (int)func_0060ECE9;
            local_18p = (int)func_0060E02D;
            local_14a = 0;
            func_006667B2((int)local_20c, arg0);
            break;
        case 3:
            func_00673C5A(0);
            func_00408056();
            if (D_00CB2CF4 != 2) {
                if (D_00CB2434 == 2) {
                    D_00CB2CF4 = 1;
                } else {
                    D_00CB2CF4 = 0;
                }
                D_00CB2CF8 = D_00CB2C80;
            }
            local_10n = (int)func_00742009;
            local_Cj = (int)func_00741C40;
            local_8h = (int)func_00741C45;
            local_18p = (int)func_00741CB5;
            local_14a = (int)func_00741F37;
            func_006667B2((int)local_20c, arg0);
            break;
        case 7:
            func_00673C5A(0);
            func_00408809(arg0);
            local_10n = (int)func_00763D81;
            local_Cj = (int)func_00763E5B;
            local_8h = (int)func_00763E65;
            local_18p = (int)func_00763747;
            local_14a = (int)func_00763C38;
            func_006667B2((int)local_20c, arg0);
            break;
        case 9:
            func_00673C5A(0);
            func_00408809(arg0);
            local_10n = (int)func_005F49B7;
            local_Cj = (int)func_005F4A2C;
            local_8h = (int)func_005F4A31;
            local_18p = (int)func_005F4725;
            local_14a = (int)func_005F4930;
            func_006667B2((int)local_20c, arg0);
            break;
        case 6:
            func_00673C5A(0);
            func_00408809(arg0);
            local_10n = (int)func_0064FEE2;
            local_Cj = (int)func_0064FF77;
            local_8h = (int)func_0064FF7C;
            local_18p = (int)func_0064FDE0;
            local_14a = (int)func_0064FE10;
            func_006667B2((int)local_20c, arg0);
            break;
        case 11:
            func_00673C5A(0);
            func_00408809(arg0);
            local_10n = (int)func_005E8DEE;
            local_Cj = (int)func_005E9078;
            local_8h = (int)func_005E907D;
            local_18p = (int)func_005E8CB9;
            local_14a = (int)func_005E8D48;
            func_006667B2((int)local_20c, arg0);
            break;
        case 10:
            func_00673C5A(1);
            func_00408809(arg0);
            local_10n = (int)func_00774122;
            local_Cj = 0;
            local_8h = 0;
            local_18p = (int)func_007731E0;
            local_14a = (int)func_00773C9D;
            func_006667B2((int)local_20c, arg0);
            break;
        case 8:
        case 14:
            func_00408809(arg0);
            local_10n = (int)func_00718E8F;
            local_Cj = (int)func_00719015;
            local_8h = (int)func_0071901A;
            local_18p = (int)func_00718DD0;
            local_14a = (int)func_00718E12;
            func_006667B2((int)local_20c, arg0);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00409C32 ff7 func_00409C32 */
void func_00409C32(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    local_8a = 0;
    OutputDebugStringA((int)"WM_ACTIVATEAPP \n");
    local_4i = arg0;
    if (local_4i) {
        func_00414FE0("Activating...\n");
        if (!func_00417B21()) {
            OutputDebugStringA((int)"Could not restore movie surface \n");
        }
    } else {
        func_00414FE0("Deactivating...\n");
        if (D_009926C0) {
            local_8a = 1;
            func_00417C87();
        }
    }
}

/* @draft 0x00409CA6 ff7 func_00409CA6 */
void func_00409CA6(int arg0, int arg1, int arg2)
{
    func_00404B4A(arg0, arg2);
}

/* @draft 0x00409CBB ff7 func_00409CBB */
int func_00409CBB(void)
{
    if (D_00CB108C == 23 || (D_00CB108C == 24 || (D_00CB108C == 25 || (D_00CB108C == 27 || (D_00CB108C == 28 || D_00CB108C == 10))))) {
        return 0;
    }
    if (D_00CB108C == 1) {
        if (!func_00418776()) {
            return 0;
        }
        return 1;
    }
    return 1;
}

/* @draft 0x00409D31 ff7 func_00409D31 */
void func_00409D31(int arg0, int arg1, u16 arg2, S_00409D31_14 *arg3)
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

/* @draft 0x00409D79 ff7 func_00409D79 */
void func_00409D79(int arg0, int arg1, int arg2, S_0040AA70_m8 *arg3)
{
    u8 local_Cb;
    int local_8;
    int local_4i;

    switch (arg0) {
    case 256:
        local_4i = arg1;
        if (*(int *)((char *)D_00991D90 + 44)) {
            switch (local_4i) {
            case 17:
                D_00991D90->f28 = 1e-45f;
                break;
            case 16:
                D_00991D90->f2C = 1e-45f;
                break;
            case 13:
                break;
            case 112:
                *(int *)((char *)D_00991D90 + 52) ^= 1;
            }
        } else {
            switch (local_4i) {
            case 17:
                D_00991D90->f28 = 1e-45f;
                break;
            case 16:
                D_00991D90->f2C = 1e-45f;
                break;
            case 13:
                break;
            case 112:
                func_00676349(arg3, "F1", "KEYPRESS", 0);
            }
        }
        break;
    case 257:
        local_8 = arg1;
        switch (local_8) {
        case 17:
            D_00991D90->f28 = 0.0f;
            break;
        case 16:
            D_00991D90->f2C = 0.0f;
        }
        break;
    case 258:
        local_Cb = arg1;
        switch (local_Cb) {
        case 113:
            if (*(int *)((char *)D_00991D90 + 40)) {
                D_00CB108C = 19;
            }
        }
    }
}

/* @draft 0x00409FD1 ff7 func_00409FD1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00409FD1(int arg0, int arg1)
{
    int local_2A0e;
    int local_29Co;
    int local_298k;
    int unused_294d[8];
    int local_274j;
    s16 local_270j[2];
    int local_26Ck;
    int unused_268l[3];
    int local_25C;
    int local_258e;
    int local_254g;
    int local_250g;
    int local_24Cg;
    int local_248d[64];
    int local_148f;
    int local_144c;
    int local_140[5];
    u32 local_12Ch;
    int unused_128e[2];
    int local_120b;
    int local_11Cf;
    S_0040AA70_m8 *local_118;
    int unused_114[64];
    int local_14m;
    int local_10m[4];

    local_11Cf = 1;
    func_0065FD91(D_00991D80);
    func_00406C50();
    GlobalMemoryStatus((int)local_140);
    if (local_12Ch < 0x2faf080) {
        MessageBoxA(0, (int)"There is insufficient swap space to play FF7.", (int)"No Swap Space", 16);
        func_00407337();
        D_00CB108C = 19;
    }
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC548, 0, 1, (int)&local_148f)) {
        local_14m = 16;
        if (!RegQueryValueExA(local_148f, (int)D_007AC5F8, 0, (int)&local_120b, (int)local_10m, (int)&local_14m) && !local_14m) {
            local_11Cf = 0;
        }
        RegCloseKey(local_148f);
    } else {
        local_11Cf = 0;
    }
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC5C0, 0, 1, (int)&local_148f)) {
        local_14m = 4;
        if (!RegQueryValueExA(local_148f, (int)D_007AC600, 0, (int)&local_120b, (int)&local_144c, (int)&local_14m) && local_144c == -1) {
            local_11Cf = 0;
        }
        RegCloseKey(local_148f);
    } else {
        local_11Cf = 0;
    }
    if (!RegOpenKeyExA(-0x7ffffffe, (int)D_007AC588, 0, 1, (int)&local_148f)) {
        local_14m = 16;
        if (!RegQueryValueExA(local_148f, (int)D_007AC610, 0, (int)&local_120b, (int)local_10m, (int)&local_14m) && !local_14m) {
            local_11Cf = 0;
        }
        RegCloseKey(local_148f);
    } else {
        local_11Cf = 0;
    }
    if (!local_11Cf) {
        local_2A0e = 0;
        memset((char *)(int)&local_29Co, 0, 64);
        local_258e = 0;
        memset((char *)(int)&local_254g, 0, 12);
        local_2A0e = 68;
        local_29Co = 0;
        local_26Ck = 0;
        local_270j[1] = 0;
        local_298k = 0;
        local_274j = 0;
        strcpy((char *)(int)local_248d, (char *)D_00991D48);
        strcat((char *)(int)local_248d, "ff7config.exe");
        CreateProcessA(0, (int)local_248d, 0, 0, 1, 32, 0, 0, (int)&local_2A0e, (int)&local_258e);
        WaitForSingleObject(local_258e, -1);
        GetExitCodeProcess(local_258e, (int)&local_25C);
        if (local_25C) {
            D_00CB108C = 19;
        }
    }
    if (!func_00404A7D()) {
        MessageBoxA(0, (int)"Please insert FF7 Game Disc 1, 2, or 3 and try again.", (int)"Insert Game Disc", 16);
        func_00407337();
        D_00CB108C = 19;
    }
    local_118 = func_00676571();
    if (local_118) {
        local_118->f99C = 90.0f;
        local_118->f9A0 = 0x42fa0000;
        local_118->f9A4 = 50000.0f;
        func_004069FD(local_118);
        local_118->f9F0 = (int)func_00408905;
        local_118->fA00 = (int)func_00409026;
        local_118->f9F4 = (int)func_00408E1C;
        local_118->f9F8 = (int)func_00408EE6;
        local_118->f9FC = (int)func_00409007;
        local_118->fA28 = (int)func_00409C32;
        local_118->fA2C = (int)func_00409CA6;
        local_118->fA58 = (int)func_006B6FED;
        local_118->fA5C = (int)func_00409CBB;
        local_118->fA04 = (int)func_00409D31;
        local_118->fA08 = (int)func_00409D79;
        func_00675C7E(local_118);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
