#include "game.h"

/* @draft 0x0040AC50 ff7 func_0040AC50 */
int func_0040AC50(void)
{
    return D_00991DCC;
}

/* @draft 0x0040AC5A ff7 func_0040AC5A */
P_00CF0B08 *func_0040AC5A(void)
{
    u32 local_10i;
    int local_Cd;
    int *local_8e;
    int local_4i;

    for (local_10i = 0; local_10i < 10; local_10i++) {
        D_00991DE0[local_10i] = 0;
    }
    if (D_00991DDC) {
        return (P_00CF0B08 *)&D_00991DE0[0];
    }
    if (D_00CB2471 == 1) {
        return (P_00CF0B08 *)&D_00991DE0[0];
    }
    local_Cd = func_00418776();
    if (local_Cd) {
        return (P_00CF0B08 *)&D_00991DE0[0];
    }
    if (D_00CB2471 != 1) {
        if (D_00991DCC > D_00991DD0) {
            return (P_00CF0B08 *)&D_00991DE0[0];
        }
        if (!D_00991DC0) {
            return (P_00CF0B08 *)&D_00991DE0[0];
        }
        local_4i = func_004186D3();
        local_8e = (int *)((int)D_00991DC0 + ((u32)(local_4i * 40) >> 2) * 4);
        if (!local_Cd && local_8e) {
            for (local_10i = 0; local_10i < 10; local_10i++) {
                D_00991DE0[local_10i] = *local_8e;
                local_8e++;
            }
            D_00991DCC += local_10i;
        }
    }
    return (P_00CF0B08 *)&D_00991DE0[0];
}

/* @draft 0x0040AD70 ff7 func_0040AD70 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0040AD70(int arg0, int arg1)
{
    int local_228m;
    int local_224j;
    int local_220l;
    int *local_21C;
    int *local_218f;
    S_00428FFC_mC *local_214h;
    S_0040AA70_m8 *local_210f;
    int local_20Cf;
    int local_208d;
    int local_204b;
    int unused_200g[64];
    int local_100a[64];

    local_21C = 0;
    local_218f = 0;
    local_208d = 0;
    D_00991DCC = 0;
    D_00991DDC = 0;
    local_20Cf = D_00DB21C4;
    local_20Cf--;
    if (!local_20Cf && arg1 == 36) {
        D_00991DDC = 1;
    }
    if (local_20Cf == 1 && arg1 == 42) {
        D_00991DDC = 1;
    }
    if (local_20Cf == 2 && (arg1 == 20 || (arg1 == 21 || (arg1 == 23 || arg1 == 28)))) {
        D_00991DDC = 1;
    }
    if (!D_00991DDC) {
        if (arg1 >= 0 && arg1 <= 19) {
            local_220l = D_007B1028[arg1];
        } else {
            local_228m = arg1;
            local_228m -= 20;
            if (!local_20Cf) {
                local_220l = D_007B1078[local_228m];
            } else if (local_20Cf == 1) {
                local_220l = D_007B1100[local_228m];
            } else if (local_20Cf == 2) {
                local_220l = D_007B11A8[local_228m];
            }
        }
        strcpy((char *)(int)local_100a, (char *)local_220l);
        local_214h = func_006750F2((char *)(int)local_100a, 14);
        if (local_214h) {
            local_224j = func_00675A0A(local_214h, 14);
            D_00991DD4 = func_0065F871(local_224j + 2, "C:\\FF7\\Src\\movie\\sm_movie.cpp", 229);
            func_00675A5E(local_214h, 14, (int)D_00991DD4, local_224j);
            *(u8 *)((char *)D_00991DD4 + local_224j) = 0;
        }
        D_00991DC0 = D_00991DD4;
        D_00991DD0 = local_224j / 4;
        D_00991DD0 -= 2;
    }
    arg0 = 1;
    if (local_20Cf == 1) {
        if (arg1 == 42) {
            local_208d = 1;
            D_00991DC8 = 1;
        } else {
            D_00991DC8 = 0;
        }
    }
    if (local_20Cf == 2) {
        if (arg1 == 20 || (arg1 == 21 || (arg1 == 23 || arg1 == 28))) {
            local_208d = 1;
            D_00991DC8 = 1;
        } else {
            D_00991DC8 = 0;
        }
    }
    if (arg1 >= 0 && arg1 <= 19) {
        local_204b = D_007B0E80[arg1];
    } else {
        arg1 -= 20;
        if (!local_20Cf) {
            local_204b = D_007B0ED0[arg1];
        } else if (local_20Cf == 1) {
            local_204b = D_007B0F58[arg1];
        } else if (local_20Cf == 2) {
            local_204b = D_007B1000[arg1];
        }
    }
    strcpy((char *)(int)local_100a, (char *)D_00991D4C);
    strcat((char *)(int)local_100a, (char *)local_204b);
    func_00414FE0("Opening movie: %s\n", (int)local_100a);
    local_210f = func_00675C8B();
    local_21C = local_210f->f74;
    local_218f = local_210f->f78;
    if (!func_00416A95((int)local_100a, local_208d, local_21C, local_218f)) {
        func_0040B1BA();
    }
    return arg0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0040B15D ff7 func_0040B15D */
int func_0040B15D(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (func_00418776()) {
        func_00417B85();
    }
    return 1;
}

/* @draft 0x0040B180 ff7 func_0040B180 */
void func_0040B180(void)
{
    if (D_00991DC0) {
        func_0065F610((int)D_00991DD4, "C:\\FF7\\Src\\movie\\sm_movie.cpp", 361);
        D_00991DD4 = 0;
        D_00991DC0 = 0;
    }
}

/* @draft 0x0040B1BA ff7 func_0040B1BA */
void func_0040B1BA(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    S_0040AA70_m8 *local_4i;

    func_0040B180();
    func_00417841();
    if (0) {
        local_4i = func_00675C8B();
        local_18 = func_00404D80();
        local_Cg = 0;
        local_10e = 0;
        local_14g = 0;
        local_8g = 0x3f800000;
        func_0066022C((int)&local_14g, local_4i);
        func_0066006C(local_4i);
        func_006600F6(local_4i);
    }
    D_00CB2434 = 13;
    func_0060E518();
}

/* @draft 0x0040B236 ff7 func_0040B236 */
void func_0040B236(void)
{
}

/* @draft 0x0040B23B ff7 func_0040B23B */
void func_0040B23B(void)
{
    int local_4i;

    local_4i = 0;
    if (func_00418787() && !func_00418776()) {
        func_0040B1BA();
        D_00CB2CE8 = 0;
        D_00CB245E = 2;
    } else if (D_00CB2439 == 20) {
        func_0040B1BA();
        D_00CB2CE8 = 0;
        D_00CB245E = 2;
    } else {
        if (D_00CB2439 == 3 && !D_00CB245E) {
            if (!func_00418791()) {
                func_0040AD70(local_4i, D_00CB243A);
            }
            D_00CB245E = 1;
        }
        if (D_00CB2CE8 == 1) {
            D_00CB2CE8 = 0;
            D_00CB245E = 2;
        }
        if (D_00CB2439 == 3) {
            D_00CB245E = 2;
        }
        if (D_00CB2439 == 4) {
            D_00CB245E = 1;
            func_0040B15D();
            D_00CB2CE8 = 1;
        }
    }
}

/* @draft 0x0040B333 ff7 func_0040B333 */
int func_0040B333(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    arg0 -= 20;
    local_8a = 0;
    if (D_009926C0) {
        if (arg0 >= 0 && arg0 <= 19) {
            local_4i = D_007B11D0[arg0];
        } else if (!local_8a) {
            local_4i = D_007B1220[arg0];
        } else if (local_8a == 1) {
            local_4i = D_007B12A8[arg0];
        } else if (local_8a == 2) {
            local_4i = D_007B1350[arg0];
        }
    }
    return local_4i;
}
