#include "game.h"

/* @draft 0x0074F490 ff7 func_0074F490 */
int func_0074F490(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 22; local_4i++) {
        if (D_0095EA78[local_4i] == arg0) {
            return 1;
        }
    }
    return 0;
}

/* @draft 0x0074F4CB ff7 func_0074F4CB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0074F4CB(char *arg0, int arg1, int arg2, int arg3)
{
    int local_308k;
    int local_304[64];
    int local_204f[64];
    S_00428FFC_mC *local_104b;
    int local_100a[64];

    _splitpath((int)arg0, (int)&local_308k, (int)local_304, (int)local_100a, (int)local_204f);
    strcat((char *)(int)local_100a, (char *)(int)local_204f);
    local_104b = func_006750F2((char *)(int)local_100a, 5);
    if (local_104b) {
        func_00675A5E(local_104b, 5, arg2, arg1);
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0074F57D ff7 func_0074F57D */
int func_0074F57D(S_00428FFC_mC *arg0, int arg1, int arg2, S_005F42BB_m4 *arg3, int arg4)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    local_4i = func_0067DB47(0, arg0);
    if (local_4i) {
        func_0067DE6A((S_0067DC07_10 *)local_4i, arg1);
        func_0067DB71(arg2, (int)arg3, (S_0067DB71_10 *)local_4i);
        func_0067D601(local_4i);
        return 0;
    }
    return 1;
}

/* @draft 0x0074F5DC ff7 func_0074F5DC */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0074F5DC(int arg0)
{
    int local_41Cn;
    int local_418k[12];
    S_0069AF9A_18 *local_3E8p;
    int unused_3E4l;
    int local_3E0b;
    int unused_3DCb;
    int local_3D8p;
    int local_3D4p;
    int local_3D0m;
    int local_3CCa;
    int unused_3C8f[2];
    int local_3C0k;
    int unused_3BCk[6];
    S_00428FFC_mC *local_3A4j;
    int local_3A0j;
    int local_39Cp;
    int local_398i[50];
    S_006908CE_m8 *local_2D0i;
    S_0040AA70_m8 *local_2CCl;
    u8 local_2C8f[256];
    int local_1C8h[64];
    int local_C8d[50];

    local_2CCl = func_00675C8B();
    local_39Cp = 0;
    local_3A0j = 0;
    if (D_00E1D1BC) {
        func_0075009A();
    }
    switch (arg0) {
    case 0:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095BFD0;
        D_00E1D1BC = 10;
        break;
    case 1:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C1B0;
        D_00E1D1BC = 13;
        break;
    case 2:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C2B8;
        D_00E1D1BC = 13;
        break;
    case 3:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C3C0;
        D_00E1D1BC = 13;
        break;
    case 4:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C4C8;
        D_00E1D1BC = 13;
        break;
    case 5:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C5D0;
        D_00E1D1BC = 13;
        break;
    case 6:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C6D8;
        D_00E1D1BC = 13;
        break;
    case 7:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C7E0;
        D_00E1D1BC = 12;
        break;
    case 8:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C8D0;
        D_00E1D1BC = 12;
        break;
    case 9:
    case 10:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C188;
        D_00E1D1BC = 2;
        break;
    case 11:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095C9C0;
        D_00E1D1BC = 7;
        break;
    case 12:
        D_00E1D1B8 = (P_00E1D1B8 *)D_0095CA50;
        D_00E1D1BC = 3;
    }
    for (local_39Cp = 0; local_39Cp < D_00E1D1BC; local_39Cp++) {
        func_00673C7E((S_00673C7E_8 *)(int)local_418k);
        local_3D4p = 1;
        local_3D0m = 5;
        local_3CCa = 0;
        local_2C8f[0] = 0;
        strcpy((char *)(int)local_1C8h, (char *)D_00E1D1B8[local_39Cp].f04);
        D_00E1DDF4[local_39Cp].f34 = (float)(u32)D_00E1D1B8[local_39Cp].f0C > 512.0f ? (float)(u32)D_00E1D1B8[local_39Cp].f0C / 512.0f : 1.0f;
        D_00E1DDF4[local_39Cp].f34 *= 15.2f;
        local_3E0b = *(int *)((char *)D_00E1DDF4 + local_39Cp * 184 + 52);
        local_418k[0] = 0x2100000;
        if (arg0 == 11 && (local_39Cp == 1 || (local_39Cp == 2 || local_39Cp == 4))) {
            local_3C0k |= 1;
            local_3C0k |= 2;
        }
        if (!strcmp((char *)D_00E1D1B8[local_39Cp].f00, "choko")) {
            local_3E8p = D_00E276E0;
        } else {
            local_3E8p = 0;
        }
        if (!strcmp((char *)D_00E1D1B8[local_39Cp].f00, "barrier")) {
            func_00673D79(0, (S_00673C7E_8 *)(int)local_418k);
            D_00E1DDF4[local_39Cp].f30 = 1;
        } else {
            D_00E1DDF4[local_39Cp].f30 = 0;
        }
        local_41Cn = 0;
        local_3A4j = (S_00428FFC_mC *)func_006915E1((int)&local_3D8p, local_41Cn, (int)local_1C8h);
        if (local_3A4j) {
            func_00692002((int)local_2C8f, (int)local_3A4j, (int)local_418k, (int)local_2CCl);
            func_0069250D(1, local_3A4j);
            D_00E1DDF4[local_39Cp].f3C = (int)local_3A4j;
            D_00E1DDF4[local_39Cp].f20 = 0;
            func_00694048((S_00694048_8 *)(local_39Cp * 184 + (int)D_00E1DE34));
            D_00E1DDF4[local_39Cp].f38 = (int)func_0065F871(D_00E1D1B8[local_39Cp].f08 * 4, "C:\\FF7\\src\\wm\\wmfile.cpp", 277);
            D_00E1DDF4[local_39Cp].f00 = D_00E1D1B8[local_39Cp].f08;
            for (local_3A0j = 0; local_3A0j < D_00E1D1B8[local_39Cp].f08; local_3A0j++) {
                func_0067E201((S_00428FFC_mC *)D_00E1D1B8[local_39Cp].f10[local_3A0j], (s8 *)(int)local_C8d);
                sprintf((int)local_398i, (int)D_0095EB04, (int)local_C8d, (int)D_0095EB00);
                if (func_00690C4C((S_00428FFC_mC *)D_00E1D1B8[local_39Cp].f10[local_3A0j], (S_00428FFC_mC *)(int)local_398i)) {
                    local_2D0i = func_006908CE((S_0067D642_8 *)(int)&local_3D8p, (S_00428FFC_mC *)(int)local_398i);
                    if (local_2D0i) {
                        *(int *)((char *)D_00E1DDF4[local_39Cp].f38 + local_3A0j * 4) = (int)local_2D0i;
                        ((int (*)(int, int))func_00690B12)(*(int *)((char *)D_00E1DDF4 + local_39Cp * 184 + 52), (int)local_2D0i);
                    }
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0074FC15 ff7 func_0074FC15 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0074FC15(int arg0)
{
    int local_41Cn;
    int local_418k[12];
    S_0069AF9A_18 *local_3E8p;
    int unused_3E4m;
    int local_3E0b;
    int unused_3DCb;
    int local_3D8p;
    int local_3D4m;
    int local_3D0n;
    int local_3CCa;
    int unused_3C8g[9];
    S_00428FFC_mC *local_3A4m;
    int local_3A0j;
    int local_39Cp;
    int local_398l[50];
    S_006908CE_m8 *local_2D0h;
    S_0040AA70_m8 *local_2CCl;
    u8 local_2C8f[256];
    int local_1C8h[64];
    int local_C8d[50];

    local_2CCl = func_00675C8B();
    local_39Cp = 0;
    local_3A0j = 0;
    if (D_00E1E74C) {
        func_007501CD();
    }
    switch (arg0) {
    case 0:
        D_00E1E748 = (P_00E1E748 *)D_0095CA90;
        D_00E1E74C = 1;
        break;
    case 1:
        D_00E1E748 = (P_00E1E748 *)D_0095CAA8;
        D_00E1E74C = 1;
        break;
    case 2:
        D_00E1E748 = (P_00E1E748 *)D_0095CAC0;
        D_00E1E74C = 1;
    }
    for (local_39Cp = 0; local_39Cp < D_00E1E74C; local_39Cp++) {
        func_00673C7E((S_00673C7E_8 *)(int)local_418k);
        local_3D4m = 1;
        local_3D0n = 5;
        local_3CCa = 0;
        local_2C8f[0] = 0;
        strcpy((char *)(int)local_1C8h, (char *)D_00E1E748[local_39Cp].f04);
        D_00E1DA1C[local_39Cp].f34 = (float)(u32)D_00E1E748[local_39Cp].f0C > 512.0f ? (float)(u32)D_00E1E748[local_39Cp].f0C / 512.0f : 1.0f;
        D_00E1DA1C[local_39Cp].f34 *= 15.2f;
        local_3E0b = *(int *)((char *)D_00E1DA1C + local_39Cp * 184 + 52);
        D_00E1DA1C[local_39Cp].f30 = 0;
        local_418k[0] = 0x2100000;
        local_3E8p = D_00E276E0;
        local_41Cn = 0;
        local_3A4m = (S_00428FFC_mC *)func_006915E1((int)&local_3D8p, local_41Cn, (int)local_1C8h);
        if (local_3A4m) {
            func_00692002((int)local_2C8f, (int)local_3A4m, (int)local_418k, (int)local_2CCl);
            func_0069250D(1, local_3A4m);
            D_00E1DA1C[local_39Cp].f3C = (int)local_3A4m;
            D_00E1DA1C[local_39Cp].f20 = 0;
            func_00694048((S_00694048_8 *)(local_39Cp * 184 + (int)D_00E1DA5C));
            D_00E1DA1C[local_39Cp].f38 = (int)func_0065F871(D_00E1E748[local_39Cp].f08 * 4, "C:\\FF7\\src\\wm\\wmfile.cpp", 410);
            D_00E1DA1C[local_39Cp].f00 = D_00E1E748[local_39Cp].f08;
            for (local_3A0j = 0; local_3A0j < D_00E1E748[local_39Cp].f08; local_3A0j++) {
                func_0067E201((S_00428FFC_mC *)D_00E1E748[local_39Cp].f10[local_3A0j], (s8 *)(int)local_C8d);
                sprintf((int)local_398l, (int)D_0095EB2C, (int)local_C8d, (int)D_0095EB28);
                if (func_00690C4C((S_00428FFC_mC *)D_00E1E748[local_39Cp].f10[local_3A0j], (S_00428FFC_mC *)(int)local_398l)) {
                    local_2D0h = func_006908CE((S_0067D642_8 *)(int)&local_3D8p, (S_00428FFC_mC *)(int)local_398l);
                    if (local_2D0h) {
                        *(int *)((char *)D_00E1DA1C[local_39Cp].f38 + local_3A0j * 4) = (int)local_2D0h;
                        ((int (*)(int, int))func_00690B12)(*(int *)((char *)D_00E1DA1C + local_39Cp * 184 + 52), (int)local_2D0h);
                    }
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00750090 ff7 func_00750090 */
int func_00750090(void)
{
    return D_00E1D1BC;
}

/* @draft 0x0075009A ff7 func_0075009A */
void func_0075009A(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < D_00E1D1BC; local_4i++) {
        if (D_00E1DDF4[local_4i].f3C) {
            func_006913EE((S_00428FFC_mC *)D_00E1DDF4[local_4i].f3C);
            D_00E1DDF4[local_4i].f3C = 0;
            for (local_8a = 0; local_8a < D_00E1D1B8[local_4i].f08; local_8a++) {
                if (*(int *)((char *)D_00E1DDF4[local_4i].f38 + local_8a * 4)) {
                    func_0069058E((S_00428FFC_mC *)*(int *)((char *)D_00E1DDF4[local_4i].f38 + local_8a * 4));
                    *(int *)((char *)D_00E1DDF4[local_4i].f38 + local_8a * 4) = 0;
                }
            }
        }
        func_0065F610(D_00E1DDF4[local_4i].f38, "C:\\FF7\\src\\wm\\wmfile.cpp", 466);
        D_00E1DDF4[local_4i].f38 = 0;
        D_00E1DDF4[local_4i].f20 = 0;
    }
}

/* @draft 0x007501CD ff7 func_007501CD */
void func_007501CD(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < D_00E1E74C; local_4i++) {
        if (D_00E1DA1C[local_4i].f3C) {
            func_006913EE((S_00428FFC_mC *)D_00E1DA1C[local_4i].f3C);
            D_00E1DA1C[local_4i].f3C = 0;
            for (local_8a = 0; local_8a < D_00E1E748[local_4i].f08; local_8a++) {
                if (*(int *)((char *)D_00E1DA1C[local_4i].f38 + local_8a * 4)) {
                    func_0069058E((S_00428FFC_mC *)*(int *)((char *)D_00E1DA1C[local_4i].f38 + local_8a * 4));
                    *(int *)((char *)D_00E1DA1C[local_4i].f38 + local_8a * 4) = 0;
                }
            }
        }
        func_0065F610(D_00E1DA1C[local_4i].f38, "C:\\FF7\\src\\wm\\wmfile.cpp", 490);
        D_00E1DA1C[local_4i].f38 = 0;
        D_00E1DA1C[local_4i].f20 = 0;
    }
}

/* @draft 0x00750300 ff7 func_00750300 */
int func_00750300(int arg0)
{
    int local_4i;

    switch (arg0) {
    case 0:
    case 9:
        local_4i = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        local_4i = 128;
        break;
    case 11:
        local_4i = 2;
        break;
    case 12:
        local_4i = 3;
    }
    return local_4i;
}

/* @draft 0x00750376 ff7 func_00750376 */
void func_00750376(int arg0)
{
    int local_10i;
    int local_Cd;
    S_0040AA70_m8 *local_8e;
    int local_4i;

    local_4i = 0;
    local_10i = 0;
    local_Cd = func_00750300(arg0);
    local_8e = func_00675C8B();
    func_00673C5A(0);
    if (D_0095EA70 != (local_Cd & 0xf)) {
        if (D_00E1DA08) {
            func_00750AD1();
        }
        D_0095EA70 = local_Cd & 0xf;
        func_00750785(local_Cd);
        if (D_00E276DC) {
            func_00754C7E();
        }
        D_00E276DC = func_00754B63(local_Cd & 0xf);
        if (D_00E276E0) {
            func_00754CA6();
        }
        D_00E276E0 = func_00754950(local_Cd & 0xf);
    }
    func_0074F5DC(arg0);
}

/* @draft 0x00750433 ff7 func_00750433 */
void func_00750433(int arg0)
{
    int local_88i[9];
    int local_64;
    int unused_60b;
    int local_5Ch;
    int unused_58p[5];
    int local_44c;
    int local_40e;
    int local_3Cf;
    int unused_38k[9];
    int local_14a;
    u32 local_10n;
    int local_Cj;
    int *local_8h;
    S_0040AA70_m8 *local_4i;

    local_8h = 0;
    local_4i = func_00675C8B();
    local_Cj = 0;
    local_14a = 0;
    func_00673D06(4, (S_00673C7E_8 *)(int)local_88i);
    local_44c = 1;
    local_40e = 5;
    local_3Cf = 0;
    switch (arg0) {
    case 0:
        D_00E1DA04 = 143;
        D_00E1DA08 = 282;
        local_8h = (int *)D_0095B3A8;
        D_00E1E7A8 = (P_00E1E7A8 *)D_0095B9F0;
        local_64 = (int)D_00E1E7AC;
        D_00DD7EE4 = (int)func_00742339;
        break;
    case 2:
        D_00E1DA04 = 7;
        D_00E1DA08 = 8;
        local_8h = (int *)D_0095B9C0;
        D_00E1E7A8 = (P_00E1E7A8 *)D_0095BE58;
        local_64 = (int)D_00E1E7B0;
        D_00DD7EE4 = (int)func_007425B0;
        break;
    case 3:
        D_00E1DA04 = 5;
        D_00E1DA08 = 4;
        local_8h = (int *)D_0095B9E0;
        D_00E1E7A8 = (P_00E1E7A8 *)D_0095BE78;
        local_64 = (int)D_00E1E7B4;
        D_00DD7EE4 = (int)func_00742749;
    }
    local_5Ch |= 2;
    func_00673D79(4, (S_00673C7E_8 *)(int)local_88i);
    for (local_10n = 0; local_10n < D_00E1DA08; local_10n++) {
        if (!func_0074F490(local_10n)) {
            D_00E1D1C0[local_10n] = (int)func_00670A6F(1, 6, (S_00673C7E_8 *)(int)local_88i, (char *)local_8h[local_10n], local_4i->f910);
        }
    }
    if (!arg0 && D_00E1DA08) {
        local_8h = (int *)D_0095B810;
        local_64 = (int)D_00E1E7B8;
        local_5Ch |= 2;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_88i);
        for (local_10n = 0; local_10n < 108; local_10n++) {
            local_Cj = 0;
            if (local_10n < 40 && local_10n % 8) {
                local_Cj = 0;
            } else if (local_10n >= 40 && local_10n % 4) {
                local_Cj = 0;
            } else {
                local_Cj = 1;
            }
            D_00E1DC40[local_10n] = (int)func_00670A6F(1, 6, (S_00673C7E_8 *)(int)local_88i, (char *)local_8h[local_10n], local_4i->f910);
            if (local_Cj) {
                D_00E1D1C0[D_0095EAA8[local_14a]] = D_00E1DC40[local_10n];
                local_14a++;
            }
        }
    } else if (arg0 == 3) {
        func_00673D06(4, (S_00673C7E_8 *)(int)local_88i);
        local_44c = 1;
        local_40e = 5;
        local_3Cf = 0;
        local_64 = (int)D_00E1E7BC;
        func_00673D79(1, (S_00673C7E_8 *)(int)local_88i);
        for (local_10n = 0; local_10n < 2; local_10n++) {
            D_00E1D9E0[local_10n] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_88i, !local_10n ? "snow4.tim" : "snow5.tim", local_4i->f910);
        }
    }
}

/* @draft 0x00750785 ff7 func_00750785 */
void func_00750785(int arg0)
{
    int local_80j;
    int local_7Cj[9];
    int local_58h;
    int unused_54a;
    int local_50c;
    int unused_4Ca[5];
    int local_38a;
    int local_34c;
    int local_30a;
    int unused_2Cm[8];
    int local_Cj;
    int local_8h;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00673D06(4, (S_00673C7E_8 *)(int)local_7Cj);
    local_38a = 1;
    local_34c = 5;
    local_30a = 0;
    local_58h = (int)D_00E1E7C0;
    local_8h = 0;
    func_00673D79(local_8h, (S_00673C7E_8 *)(int)local_7Cj);
    if (arg0 & 0x80) {
        local_80j = (int)"midlmap2.tim";
        arg0 &= 0xf;
    } else {
        local_80j = (int)"midlmap.tim";
    }
    D_00E1D9C4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
    local_80j = (int)"radar.tim";
    D_00E1D9C0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
    local_80j = (int)"map.tim";
    D_00E1D9CC = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
    local_Cj |= 0x4000;
    D_00E1D9DC[0] = (int)func_00670A6F(1, 8, (S_00673C7E_8 *)(int)local_7Cj, 0, local_4i->f910);
    local_Cj &= ~0x4000;
    local_50c |= 2;
    func_00673D79(1, (S_00673C7E_8 *)(int)local_7Cj);
    D_00E1D9C8 = func_00670A6F(1, 2, (S_00673C7E_8 *)(int)local_7Cj, 0, local_4i->f910);
    if (arg0 != 2) {
        local_80j = (int)"shadow.tim";
        func_00673D79(0, (S_00673C7E_8 *)(int)local_7Cj);
        D_00E1D9E8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
    }
    local_80j = (int)"dfx.tim";
    func_00673D79(0, (S_00673C7E_8 *)(int)local_7Cj);
    D_00E1D9EC = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
    local_80j = (int)"dfx.tim";
    func_00673D79(1, (S_00673C7E_8 *)(int)local_7Cj);
    D_00E1D9F0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
    local_80j = (int)"dfx.tim";
    func_00673D79(2, (S_00673C7E_8 *)(int)local_7Cj);
    D_00E1D9F4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
    local_80j = (int)"dfx.tim";
    func_00673D79(3, (S_00673C7E_8 *)(int)local_7Cj);
    D_00E1D9F8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
    if (!arg0) {
        local_80j = (int)"midg.tim";
        func_00673D79(4, (S_00673C7E_8 *)(int)local_7Cj);
        D_00E1D9FC = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
        D_00E1D9D0 = func_00670A6F(1, 10, (S_00673C7E_8 *)(int)local_7Cj, 0, local_4i->f910);
        local_80j = (int)"wm_kumo.tim";
        func_00673D79(1, (S_00673C7E_8 *)(int)local_7Cj);
        D_00E1D9D4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
        local_80j = (int)"meteo.tim";
        D_00E1D9D8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_4i->f910);
    }
    func_00750433(arg0);
}

/* @draft 0x00750AD1 ff7 func_00750AD1 */
void func_00750AD1(void)
{
    u32 local_4i;

    func_00670A45((int *)&D_00E1D9C4);
    func_00670A45((int *)&D_00E1D9C0);
    func_00670A45((int *)&D_00E1D9C8);
    func_00670A45((int *)&D_00E1D9E8);
    func_00670A45((int *)&D_00E1D9EC);
    func_00670A45((int *)&D_00E1D9F0);
    func_00670A45((int *)&D_00E1D9F4);
    func_00670A45((int *)&D_00E1D9F8);
    func_00670A45((int *)&D_00E1D9CC);
    func_00670A45(&D_00E1D9DC[0]);
    for (local_4i = 0; local_4i < D_00E1DA08; local_4i++) {
        if (!func_0074F490(local_4i)) {
            if (D_00E1D1C0[local_4i]) {
                func_00670A45((int *)((int)&D_00E1D1C0[0] + local_4i * 4));
            }
        } else {
            D_00E1D1C0[local_4i] = 0;
        }
    }
    if (D_00E1DA08 == 282) {
        for (local_4i = 0; local_4i < 108; local_4i++) {
            if (D_00E1DC40[local_4i]) {
                func_00670A45((int *)((int)&D_00E1DC40[0] + local_4i * 4));
            }
        }
        func_00670A45((int *)&D_00E1D9FC);
        func_00670A45((int *)&D_00E1D9D0);
        func_00670A45((int *)&D_00E1D9D4);
        func_00670A45((int *)&D_00E1D9D8);
    } else if (D_00E1DA08 == 4) {
        for (local_4i = 0; local_4i < 2; local_4i++) {
            if (D_00E1D9E0[local_4i]) {
                func_00670A45((int *)((int)&D_00E1D9E0[0] + local_4i * 4));
            }
        }
    }
    D_00E1DA08 = 0;
    D_00E1DA04 = D_00E1DA08;
}

/* @draft 0x00750C8D ff7 func_00750C8D */
int func_00750C8D(S_00428FFC_mC *arg0, int arg1, u8 *arg2, int arg3)
{
    S_005F42BB_m4 *local_8a;
    int local_4i;

    local_8a = func_0067DF89((int *)(int)&local_4i, (char *)arg0);
    if (local_8a) {
        func_0041CE80((u8 *)local_8a, arg2);
        if (arg3) {
            ((int (*)())arg3)();
        }
        func_0065F610((int)local_8a, "C:\\FF7\\src\\wm\\wmfile.cpp", 920);
    }
    return local_4i;
}

/* @draft 0x00750CE2 ff7 func_00750CE2 */
void func_00750CE2(void)
{
    D_00E1E74C = 0;
    D_00E1D1BC = D_00E1E74C;
}
