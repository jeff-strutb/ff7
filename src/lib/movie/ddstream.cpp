#include "game.h"

/* @draft 0x004187A0 ff7 func_004187A0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_004187A0(char *arg0, int *arg1)
{
    int local_4i;

    local_4i = 0;
    memset((char *)&D_00992840, 0, 108);
    D_00992840 = 108;
    local_4i = ((Com22_1 *)arg1)->m22((int)&D_00992840);
    if (local_4i < 0) {
        func_00414FE0("Failed to get surface description\n");
    }
    func_00414FE0("Surface (%s: 0x%8.8X) format: \n", (int)arg0, (int)arg1);
    if (D_009928A8 & 0x800) {
        func_00414FE0("    Surface in system memory\n");
    } else if (D_009928A8 & 0x4000) {
        func_00414FE0("    Surface in video memory\n");
    }
    func_00414FE0("    dwFlags: %u\n", D_00992844);
    if (D_00992844 & 4) {
        func_00414FE0("    dwWidth: %u\n", D_0099284C);
    }
    if (D_00992844 & 2) {
        func_00414FE0("    dwHeight: %u\n", D_00992848);
    }
    if (D_00992844 & 8) {
        func_00414FE0(D_007B6714, D_00992850);
    }
    if (D_00992844 & 0x20) {
        func_00414FE0("    dwBackBufferCount: %u\n", D_00992854);
    }
    if (D_00992844 & 0x1000 && D_0099288C & 0x40) {
        func_00414FE0("    dwRGBBitCount: %u\n", D_00992894);
        func_00414FE0("    dwRBitMask: %u\n", D_00992898);
        func_00414FE0("    dwGBitMask: %u\n", D_0099289C);
        func_00414FE0("    dwBBitMask: %u\n", D_009928A0);
    }
    func_00414FE0(D_007B6794, D_009928A8);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00418953 ff7 func_00418953 */
int func_00418953(void)
{
    int local_4i;

    local_4i = 0;
    local_4i = CoCreateInstance((int)D_007ADF70, 0, 7, (int)D_007ADF80, (int)&D_00992A28);
    if (local_4i < 0) {
        func_00414FE0("Failed to create DirectDraw object (0x%8.8X)\n", local_4i);
        return 0;
    }
    if (((Com18_1 *)D_00992A28)->m18((int)D_007B6638) < 0) {
        local_4i = ((Com18_1 *)D_00992A28)->m18(0);
    } else {
        D_009928B0 = 1;
        func_00414FE0("Using 3Dfx...\n");
    }
    if (local_4i < 0) {
        func_00414FE0("Failed to initialize DirectDraw object (0x%8.8X)\n", local_4i);
        if (D_00992A28) {
            ((Com2_0 *)D_00992A28)->m2();
            D_00992A28 = 0;
        }
        return 0;
    }
    local_4i = ((Com0_2 *)D_00992A28)->m0((int)D_007ADF60, (int)&D_00992A24);
    if (local_4i < 0) {
        func_00414FE0("Failed to get IDirectDraw (0x%8.8X)\n", local_4i);
        if (D_00992A28) {
            ((Com2_0 *)D_00992A28)->m2();
            D_00992A28 = 0;
        }
        return 0;
    }
    return 1;
}

/* @draft 0x00418A87 ff7 func_00418A87 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00418A87(void)
{
    int local_70;
    int local_6Ch;
    int local_68;
    int unused_64l[3];
    int local_58p;
    int unused_54h[20];
    int local_4i;

    local_70 = 0;
    local_70 = ((Com20_2 *)D_00992A28)->m20(D_00992A4C, 17);
    if (local_70 < 0) {
        func_00414FE0("Failed to set cooperative level for fullscreen (0x%8.8X)\n", local_70);
        return 0;
    }
    local_70 = ((Com21_5 *)D_00992A28)->m21(D_007B6648, D_007B664C, D_007B6650, 0, 0);
    if (local_70 < 0) {
        ((Com20_2 *)D_00992A28)->m20(D_00992A4C, 8);
        func_00414FE0("Failed to set display mode (0x%8.8X)\n", local_70);
        return 0;
    }
    func_00414FE0("Set display mode to %ux%ux%u\n", D_007B6648, D_007B664C, D_007B6650);
    memset((char *)(int)&local_6Ch, 0, 108);
    local_6Ch = 108;
    local_68 = 33;
    local_4i = 0x4218;
    local_4i |= 0x2000;
    local_58p = 1;
    local_70 = ((Com6_3 *)D_00992A28)->m6((int)&local_6Ch, (int)&D_00992A2C, 0);
    if (local_70 < 0) {
        ((Com20_2 *)D_00992A28)->m20(D_00992A4C, 8);
        func_00414FE0("Failed to create primary surface (0x%8.8X)\n", local_70);
        return 0;
    }
    func_004187A0("Primary", D_00992A2C);
    D_009928AC = 4;
    local_70 = ((Com12_2 *)D_00992A2C)->m12((int)&D_009928AC, (int)&D_00992A30);
    if (local_70 < 0) {
        ((Com20_2 *)D_00992A28)->m20(D_00992A4C, 8);
        func_00414FE0("Failed to get back buffer (0x%8.8X)\n", local_70);
        return 0;
    }
    func_004187A0("Back", D_00992A30);
    func_00418E37(D_00992A2C);
    func_00418E37(D_00992A30);
    memset((char *)&D_009926D0, 0, 364);
    D_009926D0 = 364;
    *(Block364 *)D_009928B8 = *(Block364 *)&D_009926D0;
    local_70 = ((Com11_2 *)D_00992A28)->m11((int)&D_009926D0, (int)D_009928B8);
    if (local_70 < 0) {
        func_00414FE0("Failed to get DirectDraw caps (0x%8.8X)\n", local_70);
        func_00418D3F();
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00418CF4 ff7 func_00418CF4 */
void func_00418CF4(void)
{
    if (D_00992A28) {
        ((Com20_2 *)D_00992A28)->m20(D_00992A4C, 8);
        if (D_00992A2C) {
            ((Com2_0 *)D_00992A2C)->m2();
            D_00992A2C = 0;
        }
    }
}

/* @draft 0x00418D3F ff7 func_00418D3F */
void func_00418D3F(void)
{
    if (D_00992A24) {
        ((Com2_0 *)D_00992A24)->m2();
        D_00992A24 = 0;
    }
    if (D_00992A28) {
        ((Com2_0 *)D_00992A28)->m2();
        D_00992A28 = 0;
    }
}

/* @draft 0x00418D8C ff7 func_00418D8C */
int func_00418D8C(void)
{
    int local_4i;

    local_4i = 0;
    if (D_00992A2C && (((Com24_0 *)D_00992A2C)->m24() == -0x7789fe3e && (local_4i = ((Com27_0 *)D_00992A2C)->m27()) < 0)) {
        func_00414FE0("Failed to restore primary surface (0x%8.8X)\n", local_4i);
        return 0;
    }
    return 1;
}

/* @draft 0x00418DF0 ff7 func_00418DF0 */
int func_00418DF0(void)
{
    int local_4i;

    local_4i = 0;
    local_4i = ((Com11_2 *)D_00992A2C)->m11(0, 1);
    if (local_4i < 0) {
        func_00414FE0("Failed to flip screen buffers (0x%8.8X)\n", local_4i);
        return 0;
    }
    return 1;
}

/* @draft 0x00418E37 ff7 func_00418E37 */
int func_00418E37(int *arg0)
{
    int local_68h;
    int local_64d[20];
    int local_14a;
    int unused_10g[4];

    local_68h = 0;
    local_64d[0] = 100;
    local_14a = 0;
    local_68h = ((Com5_5 *)arg0)->m5(0, 0, 0, 0x1000400, (int)local_64d);
    if (local_68h < 0) {
        func_00414FE0("Failed to clear screen (0x%8.8X)\n", local_68h);
        return 0;
    }
    return 1;
}

/* @draft 0x00418E94 ff7 func_00418E94 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00418E94(void)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    float local_14p;
    float local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = 0;
    local_4i = ((Com0_2 *)D_00992A28)->m0((int)D_007AE150, (int)&D_00992A34);
    if (local_4i < 0) {
        func_00414FE0("Failed to get IDirect3D (0x%8.8X)\n", local_4i);
        return 0;
    }
    local_4i = ((Com8_3 *)D_00992A34)->m8((int)D_007AE140, (int)D_00992A30, (int)&D_00992A38);
    if (local_4i < 0 && (local_4i = ((Com8_3 *)D_00992A34)->m8((int)D_007AE130, (int)D_00992A30, (int)&D_00992A38)) < 0) {
        if (D_00992A34) {
            ((Com2_0 *)D_00992A34)->m2();
            D_00992A34 = 0;
        }
        func_00414FE0("Failed to create Direct3D device (0x%8.8X)\n", local_4i);
        return 0;
    }
    local_4i = ((Com6_2 *)D_00992A34)->m6((int)&D_00992A3C, 0);
    if (local_4i < 0) {
        if (D_00992A38) {
            ((Com2_0 *)D_00992A38)->m2();
            D_00992A38 = 0;
        }
        if (D_00992A34) {
            ((Com2_0 *)D_00992A34)->m2();
            D_00992A34 = 0;
        }
        func_00414FE0("Failed to create Direct3D viewport (0x%8.8X)\n", local_4i);
        return 0;
    }
    local_4i = ((Com6_1 *)D_00992A38)->m6((int)D_00992A3C);
    if (local_4i < 0) {
        if (D_00992A3C) {
            ((Com2_0 *)D_00992A3C)->m2();
            D_00992A3C = 0;
        }
        if (D_00992A38) {
            ((Com2_0 *)D_00992A38)->m2();
            D_00992A38 = 0;
        }
        if (D_00992A34) {
            ((Com2_0 *)D_00992A34)->m2();
            D_00992A34 = 0;
        }
        func_00414FE0("Failed to add Direct3D viewport to device (0x%8.8X)\n", local_4i);
        return 0;
    }
    memset((char *)(int)&local_30k, 0, 44);
    local_30k = 44;
    local_30k = 44;
    local_2Ck = 0;
    local_28i = 0;
    local_24g = D_007B6648;
    local_20d = D_007B664C;
    local_1Ch = 0;
    local_18c = 0;
    local_14p = (float)D_007B6648;
    local_10a = (float)D_007B664C;
    local_Cj = 0;
    local_8h = 0x3f800000;
    ((Com17_1 *)D_00992A3C)->m17((int)&local_30k);
    if (local_4i < 0) {
        if (D_00992A3C) {
            ((Com2_0 *)D_00992A3C)->m2();
            D_00992A3C = 0;
        }
        if (D_00992A38) {
            ((Com2_0 *)D_00992A38)->m2();
            D_00992A38 = 0;
        }
        if (D_00992A34) {
            ((Com2_0 *)D_00992A34)->m2();
            D_00992A34 = 0;
        }
        func_00414FE0("Failed to set viewport data (0x%8.8X)\n", local_4i);
        return 0;
    }
    local_4i = ((Com13_1 *)D_00992A38)->m13((int)D_00992A3C);
    if (local_4i < 0) {
        if (D_00992A3C) {
            ((Com2_0 *)D_00992A3C)->m2();
            D_00992A3C = 0;
        }
        if (D_00992A38) {
            ((Com2_0 *)D_00992A38)->m2();
            D_00992A38 = 0;
        }
        if (D_00992A34) {
            ((Com2_0 *)D_00992A34)->m2();
            D_00992A34 = 0;
        }
        func_00414FE0("Failed to set device current viewport (0x%8.8X)\n", local_4i);
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00419255 ff7 func_00419255 */
void func_00419255(void)
{
    if (D_00992A3C) {
        ((Com2_0 *)D_00992A3C)->m2();
        D_00992A3C = 0;
    }
    if (D_00992A38) {
        ((Com2_0 *)D_00992A38)->m2();
        D_00992A38 = 0;
    }
    if (D_00992A34) {
        ((Com2_0 *)D_00992A34)->m2();
        D_00992A34 = 0;
    }
}
