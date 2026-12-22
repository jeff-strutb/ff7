#include "game.h"

/* @draft 0x00415000 ff7 func_00415000 */
void func_00415000(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    D_00992550 = 0;
    D_00992554 = 0;
    D_00992558 = 0;
    D_009926BC = 0;
    D_009926C0 = 0;
    D_009926C4 = 0;
    D_009926C8 = 0;
    if (!local_4i->f968) {
        if (local_4i->fA60 != 1) {
            D_009925A4 = 1;
        }
    } else {
        D_009925A4 = 0;
    }
}

/* @draft 0x00415084 ff7 func_00415084 */
void func_00415084(int arg0, int arg1)
{
    int local_4i;

    D_009926B4 = func_00404D80();
    if (D_009926B4 == 2) {
        if (arg1 == 224) {
            for (local_4i = 0; local_4i < 4; local_4i++) {
                *(Block32 *)((char *)D_00992630 + local_4i * 32) = *(Block32 *)((char *)D_007B56C0 + local_4i * 32);
                *(Block32 *)((char *)D_009925B0 + local_4i * 32) = *(Block32 *)((char *)D_007B5740 + local_4i * 32);
            }
        } else if (arg1 == 240) {
            for (local_4i = 0; local_4i < 4; local_4i++) {
                *(Block32 *)((char *)D_00992630 + local_4i * 32) = *(Block32 *)((char *)D_007B57C0 + local_4i * 32);
                *(Block32 *)((char *)D_009925B0 + local_4i * 32) = *(Block32 *)((char *)D_007B5840 + local_4i * 32);
            }
        }
    } else if (!D_009926B4) {
        if (arg1 == 224) {
            for (local_4i = 0; local_4i < 4; local_4i++) {
                *(Block32 *)((char *)D_00992630 + local_4i * 32) = *(Block32 *)((char *)D_007B5AC0 + local_4i * 32);
                *(Block32 *)((char *)D_009925B0 + local_4i * 32) = *(Block32 *)((char *)D_007B5B40 + local_4i * 32);
            }
        } else if (arg1 == 240) {
            for (local_4i = 0; local_4i < 4; local_4i++) {
                *(Block32 *)((char *)D_00992630 + local_4i * 32) = *(Block32 *)((char *)D_007B5BC0 + local_4i * 32);
                *(Block32 *)((char *)D_009925B0 + local_4i * 32) = *(Block32 *)((char *)D_007B5C40 + local_4i * 32);
            }
        }
    } else if (arg1 == 224) {
        for (local_4i = 0; local_4i < 4; local_4i++) {
            *(Block32 *)((char *)D_00992630 + local_4i * 32) = *(Block32 *)((char *)D_007B58C0 + local_4i * 32);
            *(Block32 *)((char *)D_009925B0 + local_4i * 32) = *(Block32 *)((char *)D_007B5940 + local_4i * 32);
        }
    } else if (arg1 == 240) {
        for (local_4i = 0; local_4i < 4; local_4i++) {
            *(Block32 *)((char *)D_00992630 + local_4i * 32) = *(Block32 *)((char *)D_007B59C0 + local_4i * 32);
            *(Block32 *)((char *)D_009925B0 + local_4i * 32) = *(Block32 *)((char *)D_007B5A40 + local_4i * 32);
        }
    }
    if (D_009926B4 == 2 || D_009926B4 == 1) {
        D_009925A8 = arg0 * 2;
        D_00992548 = arg1 * 2;
    }
}

/* WHAT IT DOES: Tells whether a movie is one of 24 that are listed by name.
 * HOW: Builds the full path of each listed movie from the movie directory and compares it with
 * the one given, until one is the same.
 * Entry: the path of the movie.
 * Exit: the flag that the frame update looks at is 1 if the movie is in the list, else 0. */
/* @implements 0x00415331 ff7 func_00415331 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00415331(int arg0)
{
    char path[256];

    D_009924C8 = 0;
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "junon.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "biskdead.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "boogdown.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "boogstar.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "boogup.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "fallpl.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "jairofly.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "mkup.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "northmk.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "opening.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "plrexp.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "smk.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "white2.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "lastmap.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "lastflor.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "last4_4.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "last4_3.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "last4_2.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "zmind03.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "zmind02.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "zmind01.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "parashot.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "meteosky.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
        return;
    }
    strcpy(path, (char *)D_00991D4C);
    strcat(path, "greatpit.avi");
    if (!strcmp((char *)arg0, path)) {
        D_009924C8 = 1;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00416A95 ff7 func_00416A95 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00416A95(int arg0, int arg1, int *arg2, int *arg3)
{
    int local_4ECb;
    int local_4E8l;
    int unused_4E4n[89];
    int local_380a[130];
    int local_178e;
    S_0040AA70_m8 *local_174c;
    int local_170a[91];
    int *local_4i;

    local_174c = func_00675C8B();
    local_178e = 0;
    local_4i = 0;
    D_009924D0 = arg1;
    func_00415331(arg0);
    func_00415000();
    local_178e = CoCreateInstance((int)D_007AE020, 0, 1, (int)D_007ADFA0, (int)&D_00992550);
    if (local_178e < 0) {
        func_00414FE0("Failed to create AMMultiMediaStream object (0x%8.8X)\n", local_178e);
        return 0;
    }
    local_178e = ((Com12_3 *)D_00992550)->m12(0, 1, 0);
    if (local_178e < 0) {
        if (D_00992550) {
            ((Com2_0 *)D_00992550)->m2();
            D_00992550 = 0;
        }
        func_00414FE0("Failed to initialize amstream object (0x%8.8X)\n", local_178e);
        return 0;
    }
    local_178e = ((Com15_4 *)D_00992550)->m15((int)arg2, (int)D_007AE0C0, 0, (int)&D_009924CC);
    if (local_178e < 0) {
        if (D_00992550) {
            ((Com2_0 *)D_00992550)->m2();
            D_00992550 = 0;
        }
        func_00414FE0("Failed to add video stream (0x%8.8X)\n", local_178e);
        return 0;
    }
    local_178e = ((Com15_4 *)D_00992550)->m15(0, (int)D_007AE0D0, 1, 0);
    if (local_178e < 0) {
        func_00414FE0("Failed to add audio stream, so no sound (0x%8.8X)\n", local_178e);
    }
    if (!MultiByteToWideChar(0, 0, arg0, -1, (int)local_380a, 260)) {
        if (D_009924CC) {
            ((Com2_0 *)D_009924CC)->m2();
            D_009924CC = 0;
        }
        if (D_00992550) {
            ((Com2_0 *)D_00992550)->m2();
            D_00992550 = 0;
        }
        func_00414FE0("Failed to convert movie filename (0x%8.8X)\n", local_178e);
        return 0;
    }
    local_178e = ((Com16_2 *)D_00992550)->m16((int)local_380a, 0);
    if (local_178e < 0) {
        if (D_009924CC) {
            ((Com2_0 *)D_009924CC)->m2();
            D_009924CC = 0;
        }
        if (D_00992550) {
            ((Com2_0 *)D_00992550)->m2();
            D_00992550 = 0;
        }
        func_00414FE0("Failed to open movie file (0x%8.8X)\n", local_178e);
        return 0;
    }
    func_0041866F(arg0, D_00992550);
    local_178e = ((Com0_2 *)D_009924CC)->m0((int)D_007AE060, (int)&D_009924C4);
    if (local_178e < 0) {
        if (D_009924CC) {
            ((Com2_0 *)D_009924CC)->m2();
            D_009924CC = 0;
        }
        if (D_00992550) {
            ((Com2_0 *)D_00992550)->m2();
            D_00992550 = 0;
        }
        func_00414FE0("Failed to get IDirectDrawMediaStream (0x%8.8X)\n", local_178e);
        return 0;
    }
    memset((char *)&D_009924D8, 0, 108);
    D_009924D8 = 108;
    local_178e = ((Com9_4 *)D_009924C4)->m9((int)&D_009924D8, 0, 0, 0);
    if (local_178e < 0) {
        if (D_009924C4) {
            ((Com2_0 *)D_009924C4)->m2();
            D_009924C4 = 0;
        }
        if (D_009924CC) {
            ((Com2_0 *)D_009924CC)->m2();
            D_009924CC = 0;
        }
        if (D_00992550) {
            ((Com2_0 *)D_00992550)->m2();
            D_00992550 = 0;
        }
        func_00414FE0("Failed to get movie surface format (0x%8.8X)\n", local_178e);
        return 0;
    }
    func_00414FE0("Movie dimensions: %ux%u\n", D_009924E4, D_009924E0);
    memset((char *)(int)&local_4ECb, 0, 364);
    memset((char *)(int)local_170a, 0, 364);
    local_4ECb = 364;
    local_170a[0] = 364;
    if (func_006646C9(((Com11_2 *)local_174c->f74)->m11((int)&local_4ECb, (int)local_170a), "C:\\lib\\src\\movie\\movie.cpp", 936) && 0) {
        func_006648F0("HAL \n");
        func_0067E52F((S_0067E52F_8 *)(int)&local_4ECb);
        func_006648F0("HEL \n");
        func_0067E52F((S_0067E52F_8 *)(int)local_170a);
    }
    D_009925A8 = D_009924E4;
    D_00992548 = D_009924E0;
    func_00415084(D_009925A8, D_00992548);
    D_0099255C = 0;
    D_00992560 = 0;
    D_00992564 = D_009924E4;
    D_00992568 = D_009924E0;
    D_0099256C = D_0099255C;
    D_00992570 = D_00992560;
    D_00992574 = D_00992564;
    D_00992578 = D_00992568;
    if (local_4E8l & 0x200) {
        D_009926BC = 1;
    }
    if (local_174c->fA60 != 1) {
        D_009925A4 = 1;
    }
    if (D_009926B4 == 1 || !D_009926B4) {
        D_009926BC = 0;
    }
    if (D_009926BC && D_009926B4 == 2) {
        while (D_00992574 < D_009925A8 && D_00992578 < D_00992548) {
            D_00992574 *= 2;
            D_00992578 *= 2;
        }
        if (D_00992574 > D_009925A8 || D_00992578 > D_00992548) {
            D_00992574 >>= 1;
            D_00992578 >>= 1;
        }
    }
    if (D_009926BC) {
        D_0099256C = D_009925A8 - D_00992574 >> 1;
        D_00992574 += D_0099256C;
        D_00992570 = (int *)(D_00992548 - D_00992578 >> 1);
        D_00992578 += (int)D_00992570;
    } else {
        D_0099256C = D_009925A8 - D_00992574 >> 1;
        D_00992574 += D_0099256C;
        D_00992570 = (int *)(D_00992548 - D_00992578 >> 1);
        D_00992578 += (int)D_00992570;
    }
    func_00414FE0(D_007B5FBC, D_0099255C, (int)D_00992560, D_00992564, D_00992568);
    func_00414FE0(D_007B5FDC, D_0099256C, (int)D_00992570, D_00992574, D_00992578);
    if (D_009926BC) {
        if (D_009926B4 == 2) {
            D_00992540 &= ~0x800;
            D_00992540 |= 0x4000;
        }
    } else {
        D_00992540 &= ~0x4000;
        D_00992540 |= 0x800;
    }
    do {
        local_178e = ((Com6_3 *)arg2)->m6((int)&D_009924D8, (int)&D_00992554, 0);
        if (local_178e == -0x7789fe84) {
            D_00992540 &= ~0x4000;
            D_00992540 |= 0x800;
            func_00414FE0(("Out of video memory for movie, trying system\n"));
        } else {
            if (local_178e < 0) {
                if (D_009924C4) {
                    ((Com2_0 *)D_009924C4)->m2();
                    D_009924C4 = 0;
                }
                if (D_009924CC) {
                    ((Com2_0 *)D_009924CC)->m2();
                    D_009924CC = 0;
                }
                if (D_00992550) {
                    ((Com2_0 *)D_00992550)->m2();
                    D_00992550 = 0;
                }
                func_00414FE0("Failed to create movie surface (0x%8.8X)\n", local_178e);
                return 0;
            }
            func_004187A0("Movie", D_00992554);
        }
    } while (local_178e == -0x7789fe84);
    local_178e = ((Com13_4 *)D_009924C4)->m13((int)D_00992554, 0, 1, (int)&D_00992558);
    if (local_178e < 0) {
        if (D_00992554) {
            ((Com2_0 *)D_00992554)->m2();
            D_00992554 = 0;
        }
        if (D_009924C4) {
            ((Com2_0 *)D_009924C4)->m2();
            D_009924C4 = 0;
        }
        if (D_009924CC) {
            ((Com2_0 *)D_009924CC)->m2();
            D_009924CC = 0;
        }
        if (D_00992550) {
            ((Com2_0 *)D_00992550)->m2();
            D_00992550 = 0;
        }
        func_00414FE0("Failed to create movie sample (0x%8.8X)\n", local_178e);
        return 0;
    }
    if (D_009925A4) {
        D_009924DC = 7;
        D_009924E4 = 256;
        D_009924E0 = 256;
        D_00992540 = 0x1800;
        local_178e = ((Com6_3 *)arg3)->m6((int)&D_009924D8, (int)&D_0099257C, 0);
        if (local_178e < 0) {
            func_00414FE0("Failed to create sts1 (0x%8.8X)\n", local_178e);
            return 0;
        }
        D_009924E4 = 64;
        local_178e = ((Com6_3 *)arg3)->m6((int)&D_009924D8, (int)&D_00992584, 0);
        if (local_178e < 0) {
            func_00414FE0("Failed to create sts2 (0x%8.8X)\n", local_178e);
            return 0;
        }
        D_00992540 = 0x4005000;
        local_178e = ((Com6_3 *)arg3)->m6((int)&D_009924D8, (int)&D_00992588, 0);
        if (local_178e < 0) {
            func_00414FE0("Failed to create vts2 (0x%8.8X)\n", local_178e);
            return 0;
        }
        D_009924E4 = 256;
        local_178e = ((Com6_3 *)arg3)->m6((int)&D_009924D8, (int)&D_00992580, 0);
        if (local_178e < 0) {
            func_00414FE0("Failed to create vts1 (0x%8.8X)\n", local_178e);
            return 0;
        }
        local_178e = ((Com0_2 *)D_0099257C)->m0((int)D_007AE120, (int)&D_0099258C);
        if (local_178e < 0) {
            func_00414FE0("Failed to create st1 (0x%8.8X)\n", local_178e);
            return 0;
        }
        local_178e = ((Com0_2 *)D_00992584)->m0((int)D_007AE120, (int)&D_00992594);
        if (local_178e < 0) {
            func_00414FE0("Failed to create st2 (0x%8.8X)\n", local_178e);
            return 0;
        }
        local_178e = ((Com0_2 *)D_00992580)->m0((int)D_007AE120, (int)&D_00992590);
        if (local_178e < 0) {
            func_00414FE0("Failed to create vt1 (0x%8.8X)\n", local_178e);
            return 0;
        }
        local_178e = ((Com0_2 *)D_00992588)->m0((int)D_007AE120, (int)&D_00992598);
        if (local_178e < 0) {
            func_00414FE0("Failed to create vt2 (0x%8.8X)\n", local_178e);
            return 0;
        }
        local_4i = local_174c->f2E0;
        local_178e = ((Com3_2 *)D_00992590)->m3((int)local_4i, (int)&D_0099259C);
        if (local_178e < 0) {
            func_00414FE0("Failed to get th1 (0x%8.8X)\n", local_178e);
            return 0;
        }
        local_178e = ((Com3_2 *)D_00992598)->m3((int)local_4i, (int)&D_009925A0);
        if (local_178e < 0) {
            func_00414FE0("Failed to get th2 (0x%8.8X)\n", local_178e);
            return 0;
        }
    }
    local_178e = ((Com13_1 *)D_00992550)->m13((int)&D_00992544);
    if (local_178e < 0) {
        func_00414FE0("Failed to get FilterGraph (0x%8.8X)\n", local_178e);
        return 0;
    }
    local_178e = ((Com0_2 *)D_00992544)->m0((int)D_007ADF50, (int)&D_009926B0);
    if (local_178e < 0) {
        func_00414FE0("Failed to get MediaSeeking(0x%8.8X)\n", local_178e);
        if (D_00992544) {
            ((Com2_0 *)D_00992544)->m2();
            D_00992544 = 0;
        }
        return 0;
    }
    local_178e = ((Com9_1 *)D_009926B0)->m9((int)D_007ADF40);
    if (local_178e < 0) {
        func_00414FE0("Failed to set time format (0x%8.8X)\n", local_178e);
        if (D_009926B0) {
            ((Com2_0 *)D_009926B0)->m2();
            D_009926B0 = 0;
        }
        if (D_00992544) {
            ((Com2_0 *)D_00992544)->m2();
            D_00992544 = 0;
        }
        return 0;
    }
    D_009926C8 = 1;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00417841 ff7 func_00417841 */
void func_00417841(void)
{
    if (D_00992558) {
        D_009926C8 = 0;
        func_00417C87();
        if (D_009925A4) {
            if (D_0099258C) {
                ((Com2_0 *)D_0099258C)->m2();
                D_0099258C = 0;
            }
            if (D_00992594) {
                ((Com2_0 *)D_00992594)->m2();
                D_00992594 = 0;
            }
            if (D_00992590) {
                ((Com2_0 *)D_00992590)->m2();
                D_00992590 = 0;
            }
            if (D_00992598) {
                ((Com2_0 *)D_00992598)->m2();
                D_00992598 = 0;
            }
            if (D_0099257C) {
                ((Com2_0 *)D_0099257C)->m2();
                D_0099257C = 0;
            }
            if (D_00992584) {
                ((Com2_0 *)D_00992584)->m2();
                D_00992584 = 0;
            }
            if (D_00992580) {
                ((Com2_0 *)D_00992580)->m2();
                D_00992580 = 0;
            }
            if (D_00992588) {
                ((Com2_0 *)D_00992588)->m2();
                D_00992588 = 0;
            }
            D_0099258C = 0;
            D_00992594 = 0;
            D_00992590 = 0;
            D_00992598 = 0;
            D_0099257C = 0;
            D_00992584 = 0;
            D_00992580 = 0;
            D_00992580 = 0;
        }
        if (D_00992544) {
            ((Com2_0 *)D_00992544)->m2();
            D_00992544 = 0;
        }
        if (D_009926B0) {
            ((Com2_0 *)D_009926B0)->m2();
            D_009926B0 = 0;
        }
        D_00992544 = 0;
        D_009926B0 = 0;
        if (D_00992558) {
            ((Com2_0 *)D_00992558)->m2();
            D_00992558 = 0;
        }
        if (D_00992554) {
            ((Com2_0 *)D_00992554)->m2();
            D_00992554 = 0;
        }
        if (D_00992550) {
            ((Com2_0 *)D_00992550)->m2();
            D_00992550 = 0;
        }
        D_00992558 = 0;
        D_00992554 = 0;
        D_00992550 = 0;
        if (D_009924CC) {
            ((Com2_0 *)D_009924CC)->m2();
            D_009924CC = 0;
        }
        if (D_009924C4) {
            ((Com2_0 *)D_009924C4)->m2();
            D_009924C4 = 0;
        }
        D_009924CC = 0;
        D_009924C4 = 0;
    }
}

/* @draft 0x00417B21 ff7 func_00417B21 */
int func_00417B21(void)
{
    int local_4i;

    local_4i = 0;
    if (D_00992554 && (((Com24_0 *)D_00992554)->m24() == -0x7789fe3e && (local_4i = ((Com27_0 *)D_00992554)->m27()) < 0)) {
        func_00414FE0("Failed to restore movie surface (0x%8.8X)\n", local_4i);
        return 0;
    }
    return 1;
}

/* @draft 0x00417B85 ff7 func_00417B85 */
int func_00417B85(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    S_0040AA70_m8 *local_8f;
    int *local_4i;

    local_14i = 0;
    local_10d = 0;
    local_Cf = 0;
    local_4i = 0;
    local_8f = func_00675C8B();
    local_4i = local_8f->f2E0;
    if (!D_009926C0 && D_00992558) {
        local_Cf = ((Com7_1 *)D_00992550)->m7(1);
        if (local_Cf < 0) {
            func_00414FE0("Failed to start movie (0x%8.8X)\n", local_Cf);
            return 0;
        }
        D_009926C0 = 1;
        local_Cf = ((Com6_4 *)D_00992558)->m6(0, 0, 0, 0);
        if (local_Cf < 0) {
            func_00414FE0("AMStart: Failed to update movie sample (0x%8.8X)\n", local_Cf);
            return 0;
        }
        local_Cf = ((Com7_2 *)D_00992558)->m7(2, 0x7d0);
        if (local_Cf < 0) {
            func_00414FE0("AMStart: Failed to update first sample (0x%8.8X)\n", local_Cf);
            return 0;
        }
    }
    return 1;
}

/* @draft 0x00417C87 ff7 func_00417C87 */
int func_00417C87(void)
{
    int local_Cb;
    S_0040AA70_m8 *local_8;
    int *local_4i;

    local_Cb = 0;
    if (D_009926C0) {
        local_8 = func_00675C8B();
        local_Cb = ((Com7_2 *)D_00992558)->m7(2, 100);
        local_Cb = ((Com7_1 *)D_00992550)->m7(0);
        if (local_Cb < 0) {
            func_00414FE0("Failed to stop movie (0x%8.8X)\n", local_Cb);
            return 0;
        }
        D_009926C0 = 0;
        D_009926C4 = 0;
        local_4i = local_8->f2E0;
    }
    return 1;
}

/* WHAT IT DOES: Draws the current frame of the movie on the back buffer and asks for the next
 * one.
 * HOW: Waits for the frame, reads the size of the picture and copies it in one of three ways,
 *      by the drawing mode. The next frame is asked for with other flags if the movie is one of
 *      the listed ones and the game is running slowly. Each empty if (0) is a test the compiler
 *      left out: no code of it is left, only a gap in the order the registers are used.
 * Entry: one value that is not used.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x00417D17 ff7 func_00417D17 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00417D17(int arg0)
{
    int local_98h[2];
    int local_90i;
    int local_8Ci[2];
    int local_84g;
    int local_80e;
    int local_7C;
    int unused_78k[4];
    int local_68;
    int unused_64n[8];
    int local_44a;
    int unused_40l[8];
    int local_20p;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    S_0040AA70_m8 *local_8i;
    int local_4i;

    local_4i = 1;
    local_Ck = 0;
    local_8i = func_00675C8B();
    func_0068238D((S_0068238D_8 *)(int)&local_18a, local_8i);
    local_Ck = ((Com7_2 *)D_00992558)->m7(3, 10);
    if (local_Ck == 0x40003) {
        if (D_009924D0) {
            ((Com10_2 *)D_00992550)->m10(0, 0);
        } else {
            D_009926C4 = 1;
        }
    }
    if (local_Ck == 0x40001) {
        func_00414FE0("Waiting for frame to update...\n");
        local_4i = 0;
    }
    if (local_Ck < 0) {
        func_00414FE0("Error waiting for sample update (0x%8.8X)\n", local_Ck);
        return 0;
    }
    if (local_Ck >= 0) {
        local_20p = D_009924E0;
        local_1Cc = D_009924E4;
        memset((char *)(int)local_8Ci, 0, 108);
        local_8Ci[0] = 108;
        local_8Ci[0] = 108;
        local_44a = 32;
        do {
            local_Ck = ((Com25_4 *)D_00992554)->m25(0, (int)local_8Ci, 1, 0);
            if (local_Ck < 0) {
                func_00414FE0("amsurf is busy\n", local_Ck);
            }
        } while (local_Ck == -0x7789fe52);
        local_20p = local_84g;
        local_1Cc = local_80e;
        if (D_009926B4 == 2) {
            func_0067FE29(local_1Cc, local_20p, 0, 0, local_7C, local_68, 0, 0, local_18a, local_14n);
        } else if (D_009926B4 == 1) {
            local_90i = (480 - local_20p) / 2;
            func_0067FDC3(local_1Cc, local_20p, 0, 0, local_7C, local_68, 160, 120, local_18a, local_14n);
        } else if (!D_009926B4) {
            func_0067FDC3(local_1Cc, local_20p, 0, 0, local_7C, local_68, 0, 0, local_18a, local_14n);
        }
        local_Ck = ((Com32_1 *)D_00992554)->m32(local_68);
    }
    if (local_4i) {
        if (0) {
            local_Ck = ((Com12_1 *)D_009926B0)->m12((int)local_98h);
            local_Ck = ((Com14_4 *)D_009926B0)->m14((int)local_98h, 1, 0, 0);
        }
        local_10o = 0;
        if (local_10o < 10) {
            if (0) {
                /* left out by the compiler */
            }
            if (local_8i->f48 < 15.0 && (func_004186D3() > 50 && D_009924C8)) {
                local_Ck = ((Com6_4 *)D_00992558)->m6(3, 0, 0, 0);
            } else {
                local_Ck = ((Com6_4 *)D_00992558)->m6(0, 0, 0, 0);
            }
            if (local_Ck < 0) {
                func_00414FE0("AMBlt: Failed to update movie sample (0x%8.8X): %d\n", local_Ck, local_10o);
                return 0;
            }
        }
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Draws the current frame of the movie on a surface and asks for the next one.
 * HOW: Waits for the frame. It is copied straight to the surface, or cut into two textures and
 *      drawn as two strips. The next frame is asked for with other flags if the movie is one of
 *      the listed ones and the game is running slowly. Each empty if (0) is a test the compiler
 *      left out: no code of it is left, only a gap in the order the registers are used.
 * Entry: the surface.
 * Exit: returns 1, or 0 on an error. */
/* @implements 0x0041800E ff7 func_0041800E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0041800E(int *arg0)
{
    int local_104n[2];
    int local_FCe[4];
    int local_ECb;
    int unused_E8k[4];
    int local_D8p;
    int unused_D4i[17];
    int local_90e;
    int local_8Ch[2];
    int local_84b;
    int unused_80i;
    int local_7Cg;
    int unused_78h[4];
    int local_68b;
    int unused_64k[17];
    int local_20p;
    int local_1Cd;
    int local_18n;
    int local_14o;
    int local_10o;
    S_0040AA70_m8 *local_Ck;
    int *local_8i;
    int local_4i;

    local_4i = 1;
    local_10o = 0;
    D_009926C4 = 0;
    if (!D_009926C0 || !D_00992558) {
        return 0;
    }
    local_Ck = func_00675C8B();
    if (local_Ck->fA60 == 1) {
        func_00417D17((int)arg0);
        return 0;
    }
    local_10o = ((Com7_2 *)D_00992558)->m7(3, 10);
    if (local_10o == 0x40003) {
        if (D_009924D0) {
            ((Com10_2 *)D_00992550)->m10(0, 0);
        } else {
            D_009926C4 = 1;
        }
    }
    if (local_10o == 0x40001) {
        func_00414FE0("Waiting for frame to update...\n");
        local_4i = 0;
    }
    if (local_10o < 0) {
        func_00414FE0("Error waiting for sample update (0x%8.8X)\n", local_10o);
        return 0;
    }
    if (local_10o >= 0) {
        if (!D_009925A4 && D_009926BC) {
            ((Com5_5 *)arg0)->m5((int)&D_0099256C, (int)D_00992554, 0, 0x1000000, 0);
        } else if (D_009925A4) {
            if (local_4i) {
                local_8Ch[0] = 108;
                local_FCe[0] = 108;
                do {
                    local_10o = ((Com25_4 *)D_00992554)->m25(0, (int)local_8Ch, 1, 0);
                    if (local_10o < 0) {
                        func_00414FE0("amsurf is busy\n", local_10o);
                    }
                } while (local_10o == -0x7789fe52);
                if (local_10o < 0) {
                    func_00414FE0("Failed to lock amsurf (0x%8.8X)\n", local_10o);
                    return 0;
                }
                local_10o = ((Com25_4 *)D_0099257C)->m25(0, (int)local_FCe, 1, 0);
                if (local_10o < 0) {
                    func_00414FE0("Failed to lock sts1 (0x%8.8X)\n", local_10o);
                    return 0;
                }
                local_18n = local_84b;
                local_20p = local_68b;
                local_90e = local_D8p;
                for (local_1Cd = 0; local_1Cd < local_18n; local_1Cd++) {
                    memcpy((char *)local_90e, (char *)local_20p, 512);
                    local_20p += local_7Cg;
                    local_90e += local_ECb;
                }
                local_10o = ((Com32_1 *)D_0099257C)->m32(local_D8p);
                if (local_10o < 0) {
                    func_00414FE0("Failed to unlock sts1 (0x%8.8X)\n", local_10o);
                    return 0;
                }
                local_10o = ((Com25_4 *)D_00992584)->m25(0, (int)local_FCe, 1, 0);
                if (local_10o < 0) {
                    func_00414FE0("Failed to lock sts2 (0x%8.8X)\n", local_10o);
                    return 0;
                }
                local_20p = local_68b + 512;
                local_90e = local_D8p;
                for (local_1Cd = 0; local_1Cd < local_18n; local_1Cd++) {
                    memcpy((char *)local_90e, (char *)local_20p, 128);
                    local_20p += local_7Cg;
                    local_90e += local_ECb;
                }
                local_10o = ((Com32_1 *)D_00992584)->m32(local_D8p);
                if (local_10o < 0) {
                    func_00414FE0("Failed to unlock sts2 (0x%8.8X)\n", local_10o);
                    return 0;
                }
                local_10o = ((Com32_1 *)D_00992554)->m32(local_68b);
                if (local_10o < 0) {
                    func_00414FE0("Failed to unlock amsurf (0x%8.8X)\n", local_10o);
                    return 0;
                }
            }
            if (local_4i) {
                local_10o = ((Com5_1 *)D_00992590)->m5((int)D_0099258C);
                if (local_10o < 0) {
                    func_00414FE0("Failed to load vt1 (0x%8.8X)\n", local_10o);
                    return 0;
                }
                local_10o = ((Com5_1 *)D_00992598)->m5((int)D_00992594);
                if (local_10o < 0) {
                    func_00414FE0("Failed to load vt2 (0x%8.8X)\n", local_10o);
                    return 0;
                }
            }
            local_8i = local_Ck->f2E0;
            func_0066070A(21, 0, local_Ck);
            func_0066070A(2, 0, local_Ck);
            ((Com23_2 *)local_8i)->m23(1, D_0099259C);
            local_10o = func_006646C9(((Com29_5 *)local_8i)->m29(6, 3, (int)D_00992630, 4, 0), "C:\\lib\\src\\movie\\movie.cpp", 0x7bf);
            if (local_10o == -0x7789fd1d) {
                func_00414FE0("AMBlt: Invalid ramp texture.\n");
            }
            if (local_10o == -0x7ff8ffa9) {
                func_00414FE0("AMBlt: Invalid params.\n");
            }
            if (local_10o < 0) {
                func_00414FE0("AMBlt: DrawPrimitive failed (0x%8.8X)\n", local_10o);
            }
            ((Com23_2 *)local_8i)->m23(1, D_009925A0);
            local_10o = ((Com29_5 *)local_8i)->m29(6, 3, (int)D_009925B0, 4, 0);
            if (local_10o == -0x7789fd1d) {
                func_00414FE0("AMBlt: Invalid ramp texture.\n");
            }
            if (local_10o == -0x7ff8ffa9) {
                func_00414FE0("AMBlt: Invalid params.\n");
            }
            if (local_10o < 0) {
                func_00414FE0("AMBlt: DrawPrimitive failed (0x%8.8X)\n", local_10o);
            }
            func_0066070A(21, 1, local_Ck);
        } else {
            ((Com7_5 *)arg0)->m7(D_0099256C, (int)D_00992570, (int)D_00992554, 0, 16);
        }
    }
    if (local_4i) {
        if (0) {
            local_10o = ((Com12_1 *)D_009926B0)->m12((int)local_104n);
            local_10o = ((Com14_4 *)D_009926B0)->m14((int)local_104n, 1, 0, 0);
        }
        local_14o = 0;
        if (local_14o < 10) {
            if (0) {
                /* left out by the compiler */
            }
            if (local_Ck->f48 < 15.0 && (func_004186D3() > 25 && D_009924C8)) {
                local_10o = ((Com6_4 *)D_00992558)->m6(3, 0, 0, 0);
            } else {
                local_10o = ((Com6_4 *)D_00992558)->m6(0, 0, 0, 0);
            }
            if (local_10o < 0) {
                func_00414FE0("AMBlt: Failed to update movie sample (0x%8.8X): %d\n", local_10o, local_14o);
                return 0;
            }
        }
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0041866F ff7 func_0041866F */
int func_0041866F(int arg0, int *arg1)
{
    int local_10i;
    int local_Cd;
    int *local_8e;
    int local_4i;

    local_10i = 0;
    local_10i = ((Com0_2 *)arg1)->m0((int)D_007AE030, (int)&local_8e);
    if (local_10i < 0) {
        return 0;
    }
    ((Com3_2 *)local_8e)->m3((int)&local_4i, (int)&local_Cd);
    if (local_8e) {
        ((Com2_0 *)local_8e)->m2();
        local_8e = 0;
    }
    return 1;
}

/* @draft 0x004186D3 ff7 func_004186D3 */
int func_004186D3(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = 0;
    local_4i = 0;
    local_Cb = 0;
    if (!D_009926C0 || !D_00992558) {
        return local_8;
    }
    local_Cb = ((Com12_1 *)D_009926B0)->m12((int)&local_8);
    if (local_Cb < 0) {
        if (D_009926B0) {
            ((Com2_0 *)D_009926B0)->m2();
            D_009926B0 = 0;
        }
        if (D_00992544) {
            ((Com2_0 *)D_00992544)->m2();
            D_00992544 = 0;
        }
        return 0;
    }
    return local_8;
}

/* @draft 0x00418776 ff7 func_00418776 */
int func_00418776(void)
{
    return !D_009926C0;
}

/* @draft 0x00418787 ff7 func_00418787 */
int func_00418787(void)
{
    return D_009926C4;
}

/* @draft 0x00418791 ff7 func_00418791 */
int func_00418791(void)
{
    return D_009926C8;
}
