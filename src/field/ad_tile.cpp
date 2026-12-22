#include "game.h"

/* @draft 0x0063F050 ff7 func_0063F050 */
int func_0063F050(u16 arg0)
{
    return (arg0 & 0xf800) >> 1 | (arg0 & 0x7e0) >> 1 | arg0 & 0x1f;
}

/* @draft 0x0063F085 ff7 func_0063F085 */
void func_0063F085(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    u16 *local_8f;
    s16 local_4i;

    if (D_00CF1468) {
    } else {
        local_Cf = -0x1000000;
        local_4i = func_006859E1(local_Cf, func_00675C8B());
        for (local_10d = 0; local_10d < 42; local_10d++) {
            if (*(int *)((char *)D_00CF1320[local_10d] + 12) && *(u16 *)((char *)D_00CF1320[local_10d] + 26) == 2) {
                local_8f = (u16 *)*(int *)((char *)D_00CF1320[local_10d] + 4);
                for (local_14i = 0; local_14i < 0x10000; local_14i++) {
                    if (!local_8f[local_14i]) {
                        local_8f[local_14i] = local_4i;
                        continue;
                    }
                    if (local_8f[local_14i] == 0x821) {
                        local_8f[local_14i] = 0x403;
                    } else {
                        local_8f[local_14i] = func_0063F050(local_8f[local_14i]);
                    }
                }
            }
        }
    }
}

/* @draft 0x0063F194 ff7 func_0063F194 */
int func_0063F194(void)
{
    u16 local_4i;

    D_00CF0940 = 0;
    for (local_4i = 0; local_4i < 42; local_4i++) {
        D_00CF1320[local_4i] = (int)func_0065FA29(1, 28, D_008FDC14, 89);
        if (!D_00CF1320[local_4i]) {
            return 0;
        }
        *(int *)((char *)D_00CF1320[local_4i] + 4) = 0;
        if (!D_00CF1474) {
            if (local_4i < 26) {
                *(int *)((char *)D_00CF1320[local_4i] + 4) = (int)func_0065FA29(0x10000, 1, "C:\\FF7\\field\\src\\ad_tile.cpp", 97);
                *(s16 *)((char *)D_00CF1320[local_4i] + 26) = 1;
            } else {
                *(int *)((char *)D_00CF1320[local_4i] + 4) = (int)func_0065FA29(0x10000, 2, "C:\\FF7\\field\\src\\ad_tile.cpp", 102);
                *(s16 *)((char *)D_00CF1320[local_4i] + 26) = 2;
            }
            if (!*(int *)((char *)D_00CF1320[local_4i] + 4)) {
                return 0;
            }
        }
        *(int *)((char *)D_00CF1320[local_4i] + 12) = 0;
        *(int *)((char *)D_00CF1320[local_4i] + 16) = 0;
        *(int *)((char *)D_00CF1320[local_4i] + 20) = 0;
        *(s16 *)((char *)D_00CF1320[local_4i] + 24) = 0;
    }
    return 1;
}

/* @draft 0x0063F335 ff7 func_0063F335 */
void func_0063F335(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 42; local_4i++) {
        if (D_00CF1320[local_4i]) {
            if (*(int *)((char *)D_00CF1320[local_4i] + 4)) {
                func_0065F610(*(int *)((char *)D_00CF1320[local_4i] + 4), "C:\\FF7\\field\\src\\ad_tile.cpp", 128);
                *(int *)((char *)D_00CF1320[local_4i] + 4) = 0;
            }
            func_0065F610(D_00CF1320[local_4i], "C:\\FF7\\field\\src\\ad_tile.cpp", 131);
            D_00CF1320[local_4i] = 0;
        }
    }
}

/* @draft 0x0063F407 ff7 func_0063F407 */
void func_0063F407(void)
{
    u16 local_4i;

    if (!D_00CF146C) {
    } else {
        for (local_4i = 0; local_4i < 42; local_4i++) {
            if (D_00CF1320[local_4i]) {
                if (*(int *)((char *)D_00CF1320[local_4i] + 12)) {
                    if (*(int *)((char *)D_00CF1320[local_4i] + 8)) {
                        func_00670996((S_00428FFC_mC *)*(int *)((char *)D_00CF1320[local_4i] + 8));
                        *(int *)((char *)D_00CF1320[local_4i] + 8) = 0;
                    }
                    func_00687398((S_00428FFC_mC *)*(int *)D_00CF1320[local_4i]);
                    *(int *)((char *)D_00CF1320[local_4i] + 4) = 0;
                    *(int *)((char *)D_00CF1320[local_4i] + 12) = 0;
                } else if (*(int *)((char *)D_00CF1320[local_4i] + 4)) {
                    func_0065F610(*(int *)((char *)D_00CF1320[local_4i] + 4), "C:\\FF7\\field\\src\\ad_tile.cpp", 163);
                    *(int *)((char *)D_00CF1320[local_4i] + 4) = 0;
                }
                func_0065F610(D_00CF1320[local_4i], "C:\\FF7\\field\\src\\ad_tile.cpp", 168);
                D_00CF1320[local_4i] = 0;
            }
        }
    }
}

/* @draft 0x0063F592 ff7 func_0063F592 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0063F592(int arg0)
{
    u16 local_1F0;
    u16 local_1ECb;
    S_00428FFC_mC *local_1E8m;
    int local_1E4i;
    int local_1E0h[120];

    local_1E4i = 1;
    local_1E8m = func_00620480("pal.tst", D_008FDCF4);
    if (!local_1E8m) {
        return 0;
    }
    func_00620623(local_1E8m, "Palette Data\n", 16);
    for (local_1ECb = 0; local_1ECb < arg0; local_1ECb++) {
        sprintf((int)local_1E0h, (int)D_008FDD10, local_1ECb);
        func_00620623(local_1E8m, (char *)(int)local_1E0h, strlen((char *)(int)local_1E0h));
        for (local_1F0 = 0; local_1F0 < 256; local_1F0++) {
            sprintf((int)local_1E0h, (int)D_008FDD1C, D_00CF16F4[local_1ECb * 256 + local_1F0].f02, D_00CF16F4[local_1ECb * 256 + local_1F0].f03, D_00CF16F4[local_1ECb * 256 + local_1F0].f04);
            func_00620623(local_1E8m, (char *)(int)local_1E0h, strlen((char *)(int)local_1E0h));
        }
    }
    func_0062049E(local_1E8m);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0063F778 ff7 func_0063F778 */
void func_0063F778(S_00428FFC_mC *arg0)
{
    int local_18;
    int local_14g;
    S_006854F2_1C *local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_10e = (S_006854F2_1C *)((int)arg0 + 60);
    local_4i = 16;
    local_Cg = D_00CF1450;
    local_14g = D_00CF1454;
    local_18 = D_00CF1458;
    if (D_00CF1468) {
        local_8g = 0;
    } else {
        local_8g = 0x8000;
    }
    func_006854F2(local_4i, local_Cg, local_14g, local_18, local_8g, local_10e);
    arg0->f04 = 0.0f;
    arg0->f08 = 1e-45f;
    arg0->f0C = 0.0f;
    arg0->f14 = 6e-45f;
    arg0->f18 = 1.1e-44f;
    arg0->f1C = 0.0f;
    arg0->f20 = (S_00428FFC_mC *)8;
    arg0->f24 = 2.2e-44f;
    arg0->f28 = 4.5e-44f;
    arg0->fCC = 1;
    local_10e->f00 = 256;
    local_10e->f04 = 256;
    local_10e->f08 = 512;
    local_10e->f10 = 0;
}

/* @draft 0x0063F873 ff7 func_0063F873 */
void func_0063F873(S_00428FFC_mC *arg0)
{
    int local_20k;
    u16 local_1Cl;
    u16 local_18g;
    int local_14e;
    S_006854F2_1C *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_10c = (S_006854F2_1C *)((int)arg0 + 60);
    local_4i = 8;
    local_Ch = D_00CF1450;
    local_14e = D_00CF1454;
    local_20k = D_00CF1458;
    if (D_00CF1468) {
        local_8g = 0;
    } else {
        local_8g = 0x8000;
    }
    func_006854F2(local_4i, local_Ch, local_14e, local_20k, local_8g, local_10c);
    arg0->f04 = 1e-45f;
    arg0->fBC = (S_00428FFC_mC *)1;
    arg0->f08 = 1e-45f;
    arg0->f0C = 0.0f;
    arg0->f14 = 6e-45f;
    arg0->f18 = 1.1e-44f;
    arg0->f1C = 0.0f;
    arg0->f20 = (S_00428FFC_mC *)8;
    arg0->f24 = 1.1e-44f;
    arg0->f30 = (S_00428FFC_mC *)(D_00CF16F8 + 2);
    arg0->f34 = (S_00428FFC_mC *)256;
    arg0->f38 = (S_00428FFC_mC *)8;
    arg0->f28 = 4.5e-44f;
    local_10c->f00 = 256;
    local_10c->f04 = 256;
    local_10c->f08 = 512;
    local_10c->f10 = 1;
    local_10c->f14 = 8;
    local_10c->f18 = 0;
    local_10c->f1C = (S_00428FFC_mC *)((D_00CF16F8 + 2) * 256);
    local_10c->f24 = (S_0063F873_m10_24 *)func_0065F871((int)local_10c->f1C * 4, "C:\\FF7\\field\\src\\ad_tile.cpp", 300);
    arg0->fC0 = func_0065F871(D_00CF16F8 + 2, "C:\\FF7\\field\\src\\ad_tile.cpp", 302);
    for (local_18g = 0; local_18g < D_00CF16F8; local_18g++) {
        *(u8 *)((char *)arg0->fC0 + local_18g) = D_00CF1700[local_18g];
    }
    *(u8 *)((char *)arg0->fC0 + D_00CF16F8) = 1;
    *(u8 *)((char *)arg0->fC0 + D_00CF16F8 + 1) = 1;
    for (local_18g = 0; local_18g < D_00CF16F8; local_18g++) {
        for (local_1Cl = 0; local_1Cl < 256; local_1Cl++) {
            local_10c->f24[local_18g * 256 + local_1Cl].f02 = D_00CF16F4[local_18g * D_00CF16FA + local_1Cl].f02;
            local_10c->f24[local_18g * 256 + local_1Cl].f01 = D_00CF16F4[local_18g * D_00CF16FA + local_1Cl].f03;
            local_10c->f24[local_18g * 256 + local_1Cl].f00 = D_00CF16F4[local_18g * D_00CF16FA + local_1Cl].f04;
            local_10c->f24[local_18g * 256 + local_1Cl].f03 = D_00CF16F4[local_18g * D_00CF16FA + local_1Cl].f05;
        }
    }
    for (local_18g = 0; local_18g < 2; local_18g++) {
        if (!local_18g) {
            for (local_1Cl = 0; local_1Cl < 256; local_1Cl++) {
                local_10c->f24[(D_00CF16F8 + local_18g) * 256 + local_1Cl].f02 = 0;
                local_10c->f24[(D_00CF16F8 + local_18g) * 256 + local_1Cl].f01 = 0;
                local_10c->f24[(D_00CF16F8 + local_18g) * 256 + local_1Cl].f00 = 0;
                local_10c->f24[(D_00CF16F8 + local_18g) * 256 + local_1Cl].f03 = 255;
            }
        } else {
            for (local_1Cl = 0; local_1Cl < 256; local_1Cl++) {
                local_10c->f24[(D_00CF16F8 + local_18g) * 256 + local_1Cl].f02 = 255;
                local_10c->f24[(D_00CF16F8 + local_18g) * 256 + local_1Cl].f01 = 255;
                local_10c->f24[(D_00CF16F8 + local_18g) * 256 + local_1Cl].f00 = 255;
                local_10c->f24[(D_00CF16F8 + local_18g) * 256 + local_1Cl].f03 = 128;
            }
        }
    }
}

/* @draft 0x0063FE0B ff7 func_0063FE0B */
void func_0063FE0B(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 42; local_4i++) {
        if (*(int *)((char *)D_00CF1320[local_4i] + 12)) {
            func_0066DFF5((S_0066EFC8_8 *)*(int *)((char *)D_00CF1320[local_4i] + 8));
            func_006710B8((S_00428FFC_mC *)*(int *)((char *)D_00CF1320[local_4i] + 8));
            *(int *)((char *)D_00CF1320[local_4i] + 16) = 0;
            *(int *)((char *)D_00CF1320[local_4i] + 20) = 0;
        }
    }
    func_00644B62();
}

/* @draft 0x0063FEBE ff7 func_0063FEBE */
void func_0063FEBE(S_0040AA70_m8 *arg0, s16 arg1, u16 arg2)
{
    u16 local_4i;

    for (local_4i = arg1; local_4i < arg2; local_4i++) {
        if (*(int *)((char *)D_00CF1320[local_4i] + 12) && *(int *)((char *)D_00CF1320[local_4i] + 20)) {
            func_0066E00A((S_00428FFC_mC *)*(int *)((char *)D_00CF1320[local_4i] + 8), arg0);
        }
    }
}

/* @draft 0x0063FF3D ff7 func_0063FF3D */
int func_0063FF3D(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1)
{
    u16 local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    func_0063F085();
    for (local_Cb = 0; local_Cb < 42; local_Cb++) {
        if (*(int *)((char *)D_00CF1320[local_Cb] + 12)) {
            local_4i = 0;
            if (*(u16 *)((char *)D_00CF1320[local_Cb] + 26) == 1) {
                if (local_Cb >= 15) {
                    if (local_Cb >= 24) {
                        local_8 = 0;
                    } else {
                        local_8 = 1;
                    }
                    func_00673D06(local_8, arg1);
                    if (D_00CF088C == 2) {
                        arg1->f70 |= 0x40;
                    } else {
                        arg1->f70 |= 0x20;
                    }
                } else {
                    func_00673D06(4, arg1);
                    arg1->f00 |= 0x20;
                    if (D_00CF088C == 2) {
                        arg1->f70 |= 0x40;
                    } else {
                        arg1->f70 |= 0x20;
                    }
                }
            } else if (local_Cb >= 33) {
                if (local_Cb >= 40) {
                    local_8 = 0;
                } else {
                    local_8 = 1;
                }
                func_00673D06(local_8, arg1);
                arg1->f00 |= 0x24;
                if (D_00CF088C == 2) {
                    arg1->f70 |= 0x40;
                } else {
                    arg1->f70 |= 0x20;
                }
            } else {
                func_00673D06(4, arg1);
                arg1->f00 |= 0x24;
                if (D_00CF088C == 2) {
                    arg1->f70 |= 0x40;
                } else {
                    arg1->f70 |= 0x20;
                }
            }
            *(int *)D_00CF1320[local_Cb] = (int)func_0068743A();
            if (*(u16 *)((char *)D_00CF1320[local_Cb] + 26) == 1) {
                func_0063F873((S_00428FFC_mC *)*(int *)D_00CF1320[local_Cb]);
            } else {
                func_0063F778((S_00428FFC_mC *)*(int *)D_00CF1320[local_Cb]);
            }
            *(int *)((char *)*(int *)D_00CF1320[local_Cb] + 212) = *(int *)((char *)D_00CF1320[local_Cb] + 4);
            arg1->f28 = (S_00428FFC_mC *)*(int *)D_00CF1320[local_Cb];
            if ((local_Cb >= 15 && *(u16 *)((char *)D_00CF1320[local_Cb] + 26) == 1) || (local_Cb >= 33 && *(u16 *)((char *)D_00CF1320[local_Cb] + 26) == 2)) {
                arg1->f28->f0C = 1e-45f;
            }
            *(int *)((char *)D_00CF1320[local_Cb] + 8) = (int)func_00670A6F(1, 12, arg1, 0, arg0->f910);
            if (!*(int *)((char *)D_00CF1320[local_Cb] + 8)) {
                *(int *)((char *)D_00CF1320[local_Cb] + 8) = 0;
                return 0;
            }
            if (D_00CF088C == 2) {
                arg1->f70 &= ~0x40;
            } else {
                arg1->f70 &= ~0x20;
            }
        }
    }
    return 1;
}

/* @draft 0x006402B8 ff7 func_006402B8 */
int func_006402B8(s16 arg0, s16 arg1)
{
    s16 local_18;
    u16 local_14g;
    int local_10e;
    int local_Cg;
    S_0040AA70_m8 *local_8g;
    s16 local_4i;

    local_8g = func_00675C8B();
    local_Cg = 0x3d800000;
    local_10e = 0x3d800000;
    for (local_14g = 0; local_14g < D_00CF14AC; local_14g++) {
        if (*(int *)((char *)D_00CF14B0 + local_14g * 4188 + 0x103c) && !*(int *)((char *)D_00CF14B0 + local_14g * 4188 + 0x1048)) {
            *(int *)((char *)D_00CF14B0 + local_14g * 4188 + 0x1040) = 1;
            *(int *)((char *)D_00CF14B0 + local_14g * 4188 + 0x1048) = 1;
            local_4i = (*(s16 *)((char *)D_00CF14B0 + local_14g * 4188) + 160 - arg0) * 2;
            local_18 = (*(s16 *)((char *)D_00CF14B0 + local_14g * 4188 + 2) + 120 - arg1) * 2 + 16;
            ((int (*)(int, float, float, int, int, int, int, int, int, int, int, int))func_00639C1B)(*(int *)((char *)D_00CF1320[*(u16 *)((char *)D_00CF14B0 + local_14g * 4188 + 0x1058)] + 8), (float)local_4i, (float)local_18, *(int *)((char *)D_00CF14B0 + local_14g * 4188 + 4), *(int *)((char *)D_00CF14B0 + local_14g * 4188 + 16), *(int *)((char *)D_00CF14B0 + local_14g * 4188 + 20), local_Cg, local_10e, *(u16 *)((char *)D_00CF14B0 + local_14g * 4188 + 48), 0x42000000, 0x42000000, *(u16 *)((char *)D_00CF1320[*(u16 *)((char *)D_00CF14B0 + local_14g * 4188 + 0x1058)] + 26));
            *(int *)((char *)D_00CF1320[*(u16 *)((char *)D_00CF14B0 + local_14g * 4188 + 0x1058)] + 20) = 1;
        }
    }
    return 1;
}

/* @draft 0x00640507 ff7 func_00640507 */
int func_00640507(s16 arg0, s16 arg1)
{
    u16 local_20k;
    s16 local_1Cl;
    u16 local_18g;
    int local_14e;
    int local_10c;
    s16 local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_10c = 0x3d800000;
    local_14e = 0x3d800000;
    local_Ch = (320 - arg0) * D_00CF08A0;
    local_8g = (224 - arg1) * D_00CF08A0;
    if (D_00CF08FC > 0 && arg1 <= 8) {
        local_8g -= D_00CF08FC * D_00CF08A0;
    }
    for (local_20k = 0; local_20k < D_00CF14AC; local_20k++) {
        local_18g = *(s16 *)((char *)D_00CF0AAC + local_20k * 4);
        if (*(s16 *)((char *)D_00CF14B0 + local_18g * 4188 + 2) > arg1 - 256 && (*(s16 *)((char *)D_00CF14B0 + local_18g * 4188 + 2) < arg1 && (*(s16 *)((char *)D_00CF14B0 + local_18g * 4188) > arg0 - 336 && (*(s16 *)((char *)D_00CF14B0 + local_18g * 4188) < arg0 && (!*(u8 *)((char *)D_00CF14B0 + local_18g * 4188 + 52) || *(u8 *)((char *)D_00CF14B0 + local_18g * 4188 + 53) & D_00CB252A[*(u8 *)((char *)D_00CF14B0 + local_18g * 4188 + 52)]))))) {
            *(int *)((char *)D_00CF14B0 + local_18g * 4188 + 0x1040) = 1;
            local_4i = *(s16 *)((char *)D_00CF14B0 + local_18g * 4188) * D_00CF08A0 + local_Ch;
            local_1Cl = *(s16 *)((char *)D_00CF14B0 + local_18g * 4188 + 2) * D_00CF08A0 + local_8g;
            if (D_00CF0888 && *(u16 *)((char *)D_00CF14B0 + local_18g * 4188 + 48) == D_00CF16F8 + 1) {
                continue;
            }
            if (!*(int *)((char *)D_00CF14B0 + local_18g * 4188 + 0x103c)) {
                func_00646161((float)local_4i, (float)local_1Cl, *(int *)((char *)D_00CF14B0 + local_18g * 4188 + 4), (S_00428FFC_mC *)*(int *)((char *)D_00CF14B0 + local_18g * 4188 + 16), (S_00428FFC_mC *)*(int *)((char *)D_00CF14B0 + local_18g * 4188 + 20), (S_00428FFC_mC *)*(u16 *)((char *)D_00CF14B0 + local_18g * 4188 + 48), *(u16 *)((char *)D_00CF14B0 + local_18g * 4188 + 0x1056));
            } else {
                func_00646161((float)local_4i, (float)local_1Cl, *(int *)((char *)D_00CF14B0 + local_18g * 4188 + 4), (S_00428FFC_mC *)*(int *)((char *)D_00CF14B0 + local_18g * 4188 + 16), (S_00428FFC_mC *)*(int *)((char *)D_00CF14B0 + local_18g * 4188 + 20), (S_00428FFC_mC *)*(u16 *)((char *)D_00CF14B0 + local_18g * 4188 + 48), *(u16 *)((char *)D_00CF14B0 + local_18g * 4188 + 0x1058));
            }
        }
    }
    return 1;
}

/* @draft 0x006408F4 ff7 func_006408F4 */
int func_006408F4(s16 arg0, s16 arg1)
{
    u16 local_20k;
    s16 local_1Cl;
    u16 local_18g;
    int local_14e;
    int local_10c;
    s16 local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_10c = 0x3d800000;
    local_14e = 0x3d800000;
    local_Ch = (320 - arg0) * D_00CF08A0;
    local_8g = (224 - arg1) * D_00CF08A0;
    if (D_00CF08FC > 0 && arg1 <= 6) {
        local_8g -= D_00CF08FC * D_00CF08A0;
    }
    for (local_20k = 0; local_20k < D_00CF150C; local_20k++) {
        local_18g = *(s16 *)((char *)D_00CF0AA8 + local_20k * 4);
        *(int *)((char *)D_00CF1504 + local_18g * 4188 + 0x1044) = 1;
        if (*(s16 *)((char *)D_00CF1504 + local_18g * 4188 + 2) > arg1 - 256 && (*(s16 *)((char *)D_00CF1504 + local_18g * 4188 + 2) < arg1 && (*(s16 *)((char *)D_00CF1504 + local_18g * 4188) > arg0 - 336 && *(s16 *)((char *)D_00CF1504 + local_18g * 4188) < arg0))) {
            local_4i = *(s16 *)((char *)D_00CF1504 + local_18g * 4188) * D_00CF08A0 + local_Ch;
            local_1Cl = *(s16 *)((char *)D_00CF1504 + local_18g * 4188 + 2) * D_00CF08A0 + local_8g;
            func_00646161((float)local_4i, (float)local_1Cl, 0x3f7fec57, (S_00428FFC_mC *)*(int *)((char *)D_00CF1504 + local_18g * 4188 + 16), (S_00428FFC_mC *)*(int *)((char *)D_00CF1504 + local_18g * 4188 + 20), (S_00428FFC_mC *)*(u16 *)((char *)D_00CF1504 + local_18g * 4188 + 48), *(u16 *)((char *)D_00CF1504 + local_18g * 4188 + 0x1056));
        }
    }
    return 1;
}

/* @draft 0x00640B58 ff7 func_00640B58 */
int func_00640B58(void)
{
    return 1;
}

/* @draft 0x00640B62 ff7 func_00640B62 */
void func_00640B62(void)
{
    if (D_00CF0C10 != D_00CF0C18 || D_00CF0C14 != D_00CF0C1C) {
        D_00CF0C10 = D_00CF0C18;
        D_00CF0C14 = D_00CF0C1C;
        func_00661628(D_00CF0C18 * D_00CF08A0, D_00CF0C1C * D_00CF08A0);
    }
}

/* @draft 0x00640BCD ff7 func_00640BCD */
int func_00640BCD(s16 arg0, s16 arg1)
{
    func_00640C40(D_00CB2CC8, D_00CB2CCC);
    if (D_00CF1524) {
        func_006408F4(arg0, arg1);
    }
    if (D_00CF14B4) {
        func_00640507(arg0, arg1);
    }
    func_00641003(D_00CB2CD0, D_00CB2CD4);
    func_006462A2();
    return 1;
}

/* @draft 0x00640C40 ff7 func_00640C40 */
int func_00640C40(s16 arg0, s16 arg1)
{
    u16 local_24k;
    s16 local_20i;
    float local_1Cj;
    u16 local_18e;
    int local_14b;
    int local_10;
    s16 local_Ci;
    s16 local_8h;
    s16 local_4i;

    if (!D_00CF14EC) {
        return 0;
    }
    local_10 = 0x3e000000;
    local_14b = 0x3e000000;
    local_Ci = (320 - arg0) * D_00CF08A0;
    local_8h = (224 - arg1) * D_00CF08A0;
    if (D_00CB24E8 >= 0xfff) {
        local_1Cj = 0.9998f;
    } else {
        local_1Cj = func_00623B7F((S_00663133_8 *)&D_00CF0A88[0].f00, D_00CB24E8, 0, 0);
    }
    for (local_24k = 0; local_24k < D_00CF14D8; local_24k++) {
        local_18e = *(s16 *)((char *)D_00CF0AB4 + local_24k * 4);
        local_4i = D_00CF14DC[local_18e].f00;
        local_20i = D_00CF14DC[local_18e].f02;
        if (local_20i <= arg1 - 256 || local_20i >= arg1) {
            if (local_20i < arg1 - 112) {
                local_20i += D_00CF0B04->f1A;
            } else {
                local_20i -= D_00CF0B04->f1A;
            }
        }
        if (local_4i <= arg0 - 352 || local_4i >= arg0) {
            if (local_4i < arg0 - 160) {
                local_4i += D_00CF0B04->f18;
            } else {
                local_4i -= D_00CF0B04->f18;
            }
        }
        if (!D_00CF14DC[local_18e].f34 || D_00CF14DC[local_18e].f35 & D_00CB252A[D_00CF14DC[local_18e].f34]) {
            D_00CF14DC[local_18e].f1040 = 1;
            local_4i = local_4i * D_00CF08A0 + local_Ci;
            local_20i = local_20i * D_00CF08A0 + local_8h;
            if (!D_00CF14DC[local_18e].f103C) {
                func_00646161((float)local_4i, (float)local_20i, *(int *)&local_1Cj, (S_00428FFC_mC *)*(int *)((char *)D_00CF14DC + local_18e * 4188 + 16), (S_00428FFC_mC *)*(int *)((char *)D_00CF14DC + local_18e * 4188 + 20), (S_00428FFC_mC *)D_00CF14DC[local_18e].f30, D_00CF14DC[local_18e].f1056);
            } else {
                func_00646161((float)local_4i, (float)local_20i, *(int *)&local_1Cj, (S_00428FFC_mC *)*(int *)((char *)D_00CF14DC + local_18e * 4188 + 16), (S_00428FFC_mC *)*(int *)((char *)D_00CF14DC + local_18e * 4188 + 20), (S_00428FFC_mC *)D_00CF14DC[local_18e].f30, D_00CF14DC[local_18e].f1058);
            }
        }
    }
    D_00CF14F0 = 1;
    return 1;
}

/* @draft 0x00641003 ff7 func_00641003 */
int func_00641003(s16 arg0, s16 arg1)
{
    u16 local_24k;
    s16 local_20i;
    float local_1Cj;
    u16 local_18e;
    int local_14b;
    int local_10;
    s16 local_Ci;
    s16 local_8h;
    s16 local_4i;

    if (!D_00CF1554) {
        return 0;
    }
    local_10 = 0x3e000000;
    local_14b = 0x3e000000;
    local_Ci = (320 - arg0) * D_00CF08A0;
    local_8h = (224 - arg1) * D_00CF08A0;
    local_1Cj = func_00623B7F((S_00663133_8 *)&D_00CF0A88[0].f00, D_00CB24E6, 0, 0);
    for (local_24k = 0; local_24k < D_00CF1540; local_24k++) {
        local_18e = *(s16 *)((char *)D_00CF0AB0 + local_24k * 4);
        local_4i = D_00CF1544[local_18e].f00;
        local_20i = D_00CF1544[local_18e].f02;
        if (local_20i <= arg1 - 256 || local_20i >= arg1) {
            if (local_20i < arg1) {
                local_20i += D_00CF0B04->f1E;
            } else {
                local_20i -= D_00CF0B04->f1E;
            }
        }
        if (local_4i <= arg0 - 352 || local_4i >= arg0) {
            if (local_4i < arg0 - 160) {
                local_4i += D_00CF0B04->f1C;
            } else {
                local_4i -= D_00CF0B04->f1C;
            }
        }
        if (local_4i > arg0 - 352 && (local_4i < arg0 && (!D_00CF1544[local_18e].f34 || D_00CF1544[local_18e].f35 & D_00CB252A[D_00CF1544[local_18e].f34]))) {
            D_00CF1544[local_18e].f1040 = 1;
            local_4i = local_4i * D_00CF08A0 + local_Ci;
            local_20i = local_20i * D_00CF08A0 + local_8h;
            if (D_00CF0888 && D_00CF1544[local_18e].f30 == D_00CF16F8 + 1) {
                continue;
            }
            if (!D_00CF1544[local_18e].f103C) {
                func_00646161((float)local_4i, (float)local_20i, *(int *)&local_1Cj, (S_00428FFC_mC *)*(int *)((char *)D_00CF1544 + local_18e * 4188 + 16), (S_00428FFC_mC *)*(int *)((char *)D_00CF1544 + local_18e * 4188 + 20), (S_00428FFC_mC *)D_00CF1544[local_18e].f30, D_00CF1544[local_18e].f1056);
            } else {
                func_00646161((float)local_4i, (float)local_20i, *(int *)&local_1Cj, (S_00428FFC_mC *)*(int *)((char *)D_00CF1544 + local_18e * 4188 + 16), (S_00428FFC_mC *)*(int *)((char *)D_00CF1544 + local_18e * 4188 + 20), (S_00428FFC_mC *)D_00CF1544[local_18e].f30, D_00CF1544[local_18e].f1058);
            }
        }
    }
    D_00CF1558 = 1;
    return 1;
}
