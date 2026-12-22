#include "game.h"

/* @draft 0x00652810 ff7 func_00652810 */
void func_00652810(void)
{
    func_0065281A();
}

/* @draft 0x0065281A ff7 func_0065281A */
void func_0065281A(void)
{
}

/* @draft 0x0065281F ff7 func_0065281F */
void func_0065281F(S_0040AA70_m8 *arg0)
{
    D_00D7C97C = arg0;
    D_00D7C7E0 = 0;
    D_00D7C978 = 120;
    D_00D7C7E8 = 142;
    D_00D7C7EC = 149;
    D_00D7C7F0 = 148;
    D_00D7C7F4 = 177;
    func_006528E8(0);
    func_006528E8(1);
    func_006528E8(2);
    func_006528E8(3);
    func_006528E8(4);
    func_006528E8(5);
    func_00652B46(arg0);
}

/* @draft 0x006528AA ff7 func_006528AA */
void func_006528AA(int arg0, S_0040AA70_m8 *arg1)
{
    D_00D7C7E4 = arg0;
    func_00653630();
    func_00653926();
    func_006544F6();
    func_0065341D();
    func_00655137();
    func_0065566E();
    ((Object *)&D_00D7C980)->func_0065C370(arg1);
    func_00655A0E();
}

/* @draft 0x006528E8 ff7 func_006528E8 */
void func_006528E8(int arg0)
{
    int *local_8a;
    int local_4i;

    local_8a = (int *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    D_00D7C9B8[arg0].f00 = 0;
    D_00D7C9B8[arg0].f04 = 0;
    D_00D7C9B8[arg0].f08 = 0;
    D_00D7C9B8[arg0].f10 = 0;
    D_00D7C9B8[arg0].f12 = 0;
    D_00D7C9B8[arg0].f14 = 0;
    for (local_4i = 0; local_4i < 80; local_4i++) {
        local_8a[local_4i] = 0;
    }
    *local_8a = 5;
}

/* @draft 0x006529A2 ff7 func_006529A2 */
int func_006529A2(S_0040AA70_m8 *arg0)
{
    S_006949A7_C *local_90i;
    int local_8Cj;
    int local_88e;
    S_006529A2_m84 *local_84c;
    int local_80b;
    S_00673C7E_8 *local_7Cc;
    int local_78m;
    int local_74l[29];

    local_7Cc = (S_00673C7E_8 *)(int)local_74l;
    func_00673C7E(local_7Cc);
    local_7Cc->f00 |= 0x100000;
    local_7Cc->f00 |= 0x800;
    local_7Cc->f00 |= 0x2000000;
    func_00673D79(4, local_7Cc);
    local_7Cc->f38 = 1.0f;
    if (D_008FF2B8) {
        local_7Cc->f44 = 1;
        local_7Cc->f48 = 8;
        local_7Cc->f4C = 0;
    }
    if (!((Object *)&D_00D7C980)->func_0065BF4B(local_7Cc, arg0)) {
        func_006648F0("ERROR: Couldn't initialize animations!!!\n");
        return 0;
    }
    for (local_78m = 0; local_78m < D_00D7C980; local_78m++) {
        local_80b = local_78m;
        if (local_80b < 0 || local_80b >= D_00D7C980) {
            local_80b = 0;
        }
        local_84c = (S_006529A2_m84 *)((int)D_00D7C988 + local_80b * 24);
        local_88e = D_008FF4C8[local_78m];
        local_84c->f04 = local_88e;
        ((Object *)local_84c)->func_0065BCEC(0);
        local_8Cj = local_78m;
        if (local_8Cj < 0 || local_8Cj >= D_00D7C980) {
            local_8Cj = 0;
        }
        local_90i = D_00D7C988[local_8Cj].f14;
        func_006949A7(0x40133333, local_90i);
    }
    return 1;
}

/* @draft 0x00652B37 ff7 func_00652B37 */
void func_00652B37(void)
{
    ((Object *)&D_00D7C980)->func_0065C054();
}

/* @draft 0x00652B46 ff7 func_00652B46 */
int func_00652B46(S_0040AA70_m8 *arg0)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    S_00652B46_mC *local_Ch;
    int local_8g;
    S_00652B46_m4 *local_4i;

    if (!func_006529A2(arg0)) {
        return 0;
    }
    local_8g = 0x407b;
    func_00682A6E((int *)(int)&local_8g);
    func_006528E8(0);
    local_4i = (S_00652B46_m4 *)D_00D7C990;
    local_Ch = (S_00652B46_mC *)&D_00D7C9B8[0].f40;
    local_Ch->f00 = 0;
    local_Ch->f04 = 0;
    local_Ch->f14 = 4;
    local_Ch->f10 = 2;
    local_Ch->f08 = 1;
    local_Ch->f0C = 0;
    local_Ch->f18 = 0;
    local_Ch->f20 = 0x3e800;
    local_Ch->f2C = 0xdac00;
    local_Ch->f38 = 0x1f400;
    local_Ch->f48 = 0;
    local_Ch->fA0 = 1;
    local_Ch->f60 = 20;
    local_Ch->f64 = 100;
    local_Ch->f68 = 36;
    local_Ch->f6C = 36;
    local_Ch->f7C = 48;
    local_Ch->f80 = 48;
    local_4i->f40 = ((Object *)D_00D7EABC)->func_006598CE(97, D_00D7EABC, 0, 0, 0, 0, 0, 0);
    local_4i->f44 = ((Object *)D_00D7EABC)->func_006598CE(155, local_4i->f40, 0, -10, 85, 0, 0, 0);
    local_4i->f48 = ((Object *)D_00D7EABC)->func_006598CE(149, local_4i->f40, -80, 0, -40, 0, 0, 0);
    local_4i->f4C = ((Object *)D_00D7EABC)->func_006598CE(97, local_4i->f40, 0, 0, 0, 0, 0, 0);
    local_4i->f1C = 0;
    local_4i->f18 = 0;
    local_4i->f24 = 0;
    local_4i->f20 = 0;
    local_4i->f10 = -1;
    local_4i->f14 = -1;
    local_4i->f00 = 0;
    local_4i->f04 = 1;
    local_10c = local_4i->f00;
    if (local_10c < 0 || local_10c >= D_00D7C980) {
        local_10c = 0;
    }
    local_4i->f08 = (int)D_00D7C988 + local_10c * 24;
    local_14e = local_4i->f04;
    if (local_14e < 0 || local_14e >= D_00D7C980) {
        local_14e = 0;
    }
    local_4i->f0C = (int)D_00D7C988 + local_14e * 24;
    ((Object *)local_4i->f08)->func_0065BCEC(1);
    ((Object *)local_4i->f0C)->func_0065BCEC(1);
    func_006528E8(1);
    local_4i = (S_00652B46_m4 *)D_00D7CB38;
    local_Ch = (S_00652B46_mC *)&D_00D7CBA0;
    local_Ch->f00 = 0;
    local_Ch->f04 = 1;
    local_Ch->f14 = 3;
    local_Ch->f10 = 3;
    if (!D_00D76FDC) {
        local_Ch->f08 = 2;
        local_Ch->f0C = 13;
        local_4i->f04 = 2;
        local_4i->f00 = 17;
    } else {
        local_Ch->f08 = 17;
        local_Ch->f0C = 19;
        local_4i->f04 = 3;
        local_4i->f00 = -1;
    }
    local_Ch->f18 = 0;
    local_Ch->f20 = 0x9c400;
    local_Ch->f2C = 0x9c400;
    local_Ch->f38 = 0x5dc00;
    local_Ch->fA0 = 1;
    local_Ch->f78 = 0x800;
    local_Ch->f7C = 500;
    local_Ch->f60 = -30;
    local_Ch->f64 = 100;
    local_Ch->f68 = 75;
    local_Ch->f6C = 75;
    local_4i->f40 = ((Object *)D_00D7EABC)->func_006598CE(97, D_00D7EABC, 0, 0, 0, 0, 0, 0);
    local_4i->f44 = ((Object *)D_00D7EABC)->func_006598CE(153, local_4i->f40, 0, 0, 0, 0, 0, 0);
    local_4i->f48 = ((Object *)D_00D7EABC)->func_006598CE(154, local_4i->f40, 0, 3, -6, 0, 0, 0);
    local_4i->f1C = 0;
    local_4i->f18 = 0;
    local_4i->f24 = 0;
    local_4i->f20 = 0;
    local_4i->f10 = -1;
    local_4i->f14 = -1;
    local_18g = local_4i->f04;
    if (local_18g < 0 || local_18g >= D_00D7C980) {
        local_18g = 0;
    }
    local_4i->f0C = (int)D_00D7C988 + local_18g * 24;
    if (local_4i->f00 != -1) {
        local_1Cl = local_4i->f00;
        if (local_1Cl < 0 || local_1Cl >= D_00D7C980) {
            local_1Cl = 0;
        }
        local_4i->f08 = (int)D_00D7C988 + local_1Cl * 24;
    } else {
        local_4i->f08 = 0;
    }
    ((Object *)local_4i->f0C)->func_0065BCEC(1);
    if (local_4i->f00 != -1) {
        ((Object *)local_4i->f08)->func_0065BCEC(1);
    }
    func_006528E8(5);
    local_4i = (S_00652B46_m4 *)D_00D7D1D8;
    local_Ch = (S_00652B46_mC *)&D_00D7D240;
    local_Ch->f00 = 0;
    local_Ch->f00 = 5;
    local_Ch->f04 = 10;
    local_Ch->f14 = 2;
    local_Ch->f10 = 1;
    local_Ch->f08 = 12;
    local_Ch->f0C = 19;
    local_Ch->f18 = 0x3e800;
    local_Ch->f20 = -0x1b58;
    local_Ch->f2C = 0x5dc00;
    local_Ch->f38 = 0x1f400;
    local_Ch->fA0 = 1;
    local_Ch->f60 = -80;
    local_Ch->f64 = 75;
    local_Ch->f68 = 132;
    local_Ch->f6C = 240;
    local_Ch->f78 = 256;
    local_Ch->f80 = 0x1000;
    local_Ch->f7C = 250;
    local_Ch->f84 = 30;
    local_Ch->f88 = 0x270f;
    local_Ch->f8C = local_Ch->f88;
    local_4i->f40 = ((Object *)D_00D7EABC)->func_006598CE(97, D_00D7EABC, 0, 0, 0, 0, 0, 0);
    local_4i->f44 = ((Object *)D_00D7EABC)->func_006598CE(97, local_4i->f40, 0, 0, 0, 0, 0, 0);
    local_4i->f04 = 4;
    local_4i->f00 = -1;
    local_4i->f1C = 0;
    local_4i->f18 = 0;
    local_4i->f24 = 0;
    local_4i->f20 = 0;
    local_4i->f10 = -1;
    local_4i->f14 = -1;
    local_20k = local_4i->f04;
    if (local_20k < 0 || local_20k >= D_00D7C980) {
        local_20k = 0;
    }
    local_4i->f0C = (int)D_00D7C988 + local_20k * 24;
    local_4i->f08 = 0;
    return 1;
}

/* @draft 0x006531FA ff7 func_006531FA */
void func_006531FA(int arg0)
{
    int local_Cb;
    S_006531FA_m8 *local_8;
    S_006531FA_m4 *local_4i;

    D_00D7C7E0++;
    local_4i = (S_006531FA_m4 *)(arg0 * 424 + (int)D_00D7C990);
    local_8 = (S_006531FA_m8 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_8->f00 = 5;
    local_8->f04 = 2;
    local_8->f14 = 3;
    local_8->f10 = 2;
    local_8->f2C = 0xbb800;
    local_8->f38 = 0x1f400;
    local_8->fA0 = 1;
    local_8->f60 = 20;
    local_8->f64 = 100;
    local_8->f68 = 36;
    local_8->f6C = 36;
    local_8->f78 = 0x400;
    local_8->f80 = 0x400;
    local_8->f7C = 450;
    local_8->f84 = 20;
    local_4i->f40 = ((Object *)D_00D7EABC)->func_006598CE(97, D_00D7EABC, 0, 0, 0, 0, 0, 0);
    local_4i->f44 = ((Object *)D_00D7EABC)->func_006598CE(155, local_4i->f40, 0, 0, 120, 0, 0, 0);
    local_4i->f48 = ((Object *)D_00D7EABC)->func_006598CE(148, local_4i->f40, 0, 0, 0, 0, 0, 0);
    switch (arg0) {
    case 2:
        local_8->f18 = -0xc800;
        local_8->f20 = -0xbb800;
        break;
    case 3:
        local_8->f18 = 0;
        local_8->f20 = -0xbb800;
        break;
    case 4:
        local_8->f18 = 0xc800;
        local_8->f20 = -0xbb800;
    }
    local_4i->f00 = arg0 + 3;
    local_4i->f1C = 0;
    local_4i->f18 = 0;
    local_4i->f24 = 0;
    local_4i->f20 = 0;
    local_4i->f10 = -1;
    local_4i->f14 = -1;
    local_Cb = local_4i->f00;
    if (local_Cb < 0 || local_Cb >= D_00D7C980) {
        local_Cb = 0;
    }
    local_4i->f08 = (int)D_00D7C988 + local_Cb * 24;
}

/* @draft 0x0065341D ff7 func_0065341D */
void func_0065341D(void)
{
    func_00653482(0);
    func_00653482(1);
    if (D_00D7CD48 != 5) {
        func_00653482(2);
    }
    if (D_00D7CEF0 != 5) {
        func_00653482(3);
    }
    if (D_00D7D098 != 5) {
        func_00653482(4);
    }
    if (D_00D7D240 != 5) {
        func_00653482(5);
    }
}

/* @draft 0x00653482 ff7 func_00653482 */
void func_00653482(int arg0)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    S_00653482_m8 *local_8f;
    int local_4i;

    local_8f = (S_00653482_m8 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_Cf = (D_00D76FE8 + (local_8f->f20 >> 8) >> 8) % 80;
    local_4i = ((*(s16 *)((char *)D_00D7EAB0->f0C + local_Cf * 176 + 68) >> 1) - 96) * 256;
    if (arg0 == 5) {
        if (local_8f->f18 > local_4i - 0x7800) {
            local_8f->f18 = local_4i - 0x7800;
        }
        if (local_8f->f18 < -local_4i + 0x7800) {
            local_8f->f18 = -local_4i + 0x7800;
        }
    } else {
        if (local_8f->f18 > local_4i) {
            local_8f->f18 = local_4i;
        }
        if (local_8f->f18 < -local_4i) {
            local_8f->f18 = -local_4i;
        }
    }
    if (!arg0) {
        if (local_8f->f20 > local_8f->f2C) {
            local_8f->f20 = local_8f->f2C;
        }
        if (local_8f->f20 < local_8f->f38) {
            local_8f->f20 = local_8f->f38;
        }
        D_008FF510 = 1;
        D_008FF514 = 36;
        if (local_4i - local_8f->f18 < 0x8000) {
            local_10d = local_4i - local_8f->f18;
            D_008FF518 = (local_10d * 312 / 128 >> 8) + 200;
        } else if (local_8f->f18 - -local_4i < 0x8000) {
            local_14i = local_8f->f18 - -local_4i;
            D_008FF518 = (local_14i * 472 / 128 >> 8) + 40;
        } else {
            D_008FF518 = 512;
        }
    }
}

/* @draft 0x00653630 ff7 func_00653630 */
void func_00653630(void)
{
    if (!D_00D77018 && !D_00D7C978) {
        if (!(rand() % 60) && D_00D7CD48 == 5) {
            func_006536CE(2);
        }
        if (!(rand() % 60) && D_00D7CEF0 == 5) {
            func_006536CE(3);
        }
        if (!(rand() % 60) && D_00D7D098 == 5) {
            func_006536CE(4);
        }
    }
    if (D_00D7C978 > 0) {
        D_00D7C978--;
    }
}

/* @draft 0x006536CE ff7 func_006536CE */
void func_006536CE(int arg0)
{
    int local_18;
    int local_14g;
    S_006536CE_m10 *local_10e;
    int local_Cg;
    int local_8g;
    S_006536CE_m4 *local_4i;

    func_006528E8(arg0);
    func_006531FA(arg0);
    local_10e = (S_006536CE_m10 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_4i = (S_006536CE_m4 *)(arg0 * 424 + (int)D_00D7C990);
    local_8g = rand() % 3;
    switch (local_8g) {
    case 0:
        local_Cg = arg0 + 1;
        local_10e->f88 = 5;
        local_10e->f8C = local_10e->f88;
        local_4i->f04 = arg0 + 6;
        break;
    case 1:
        local_Cg = arg0 + 7;
        local_10e->f88 = 60;
        local_10e->f8C = local_10e->f88;
        local_4i->f04 = arg0 + 9;
        break;
    case 2:
        local_Cg = arg0 + 12;
        local_10e->f88 = 30;
        local_10e->f8C = local_10e->f88;
        local_4i->f04 = arg0 + 12;
        break;
    default:
        local_Cg = arg0 + 1;
        local_10e->f88 = 40;
        local_10e->f8C = local_10e->f88;
    }
    local_14g = arg0 + 4;
    local_10e = (S_006536CE_m10 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_10e->f00 = 0;
    local_10e->f08 = local_Cg;
    local_10e->f0C = local_14g;
    local_10e->f90 = local_8g + 10;
    local_18 = local_4i->f04;
    if (local_18 < 0 || local_18 >= D_00D7C980) {
        local_18 = 0;
    }
    local_4i->f0C = (int)D_00D7C988 + local_18 * 24;
    ((Object *)local_4i->f08)->func_0065BCEC(1);
    ((Object *)local_4i->f0C)->func_0065BCEC(1);
}

/* @draft 0x0065389F ff7 func_0065389F */
void func_0065389F(int arg0)
{
    S_0065389F_mC *local_Cb;
    int *local_8;
    int local_4i;

    local_Cb = (S_0065389F_mC *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_8 = (int *)(arg0 * 424 + (int)D_00D7C990);
    if (local_8[2]) {
        ((Object *)local_8[2])->func_0065BCEC(0);
    }
    ((Object *)local_8[3])->func_0065BCEC(0);
    local_Cb->f00 = 5;
    for (local_4i = 0; local_4i < local_Cb->f14; local_4i++) {
        ((Object *)local_8[local_4i + 16])->func_0065933B();
    }
}

/* @draft 0x00653926 ff7 func_00653926 */
void func_00653926(void)
{
    if (D_00D7C9B8[0].f40 != 5) {
        func_0065399D(0);
    }
    if (D_00D7CBA0 != 5) {
        func_0065399D(1);
    }
    if (D_00D7D240 != 5) {
        func_0065399D(5);
    }
    if (D_00D7CD48 != 5) {
        func_006544A2(2);
    }
    if (D_00D7CEF0 != 5) {
        func_006544A2(3);
    }
    if (D_00D7D098 != 5) {
        func_006544A2(4);
    }
}

/* @draft 0x0065399D ff7 func_0065399D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0065399D(int arg0)
{
    S_0065B556_C *local_50i;
    int local_4Cm;
    S_0065B556_C *local_48g;
    int local_44h;
    S_0065B556_C *local_40f;
    int local_3C;
    S_0065B556_C *local_38c;
    int local_34e;
    int local_30b;
    S_0065399D_m2C *local_2Cf;
    int local_28p;
    int local_24a[4];
    S_0065399D_m14 *local_14n;
    int local_10o[2];
    int local_8h;
    int unused_4m;

    local_2Cf = (S_0065399D_m2C *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_14n = (S_0065399D_m14 *)(arg0 * 424 + (int)D_00D7C990);
    switch (local_2Cf->f04) {
    case 0:
        if (!local_2Cf->fCC) {
            local_28p = local_14n->f08->f14;
            if (!local_2Cf->f104) {
                if (D_00D77030 == 1) {
                    local_2Cf->f104 = 29;
                }
                if (D_00D77030 == 2) {
                    local_2Cf->f104 = -29;
                }
            }
            if (D_00D77034 == 1) {
                local_30b = 0xa00;
            }
            if (D_00D77034 == 2) {
                local_30b = 0xc00;
            }
            if (D_00D77034 == 3) {
                local_30b = 0xe00;
            }
            if (D_00D77034 == 4) {
                local_30b = 0x800;
            }
            if (D_00D77034 == 6) {
                local_30b = 0;
            }
            if (D_00D77034 == 7) {
                local_30b = 0x600;
            }
            if (D_00D77034 == 8) {
                local_30b = 0x400;
            }
            if (D_00D77034 == 9) {
                local_30b = 512;
            }
            if (local_2Cf->f00 == 6) {
                D_00D7703C = 1;
                if (local_2Cf->f18 > 0xb400) {
                    D_00D77034 = 4;
                    local_30b = 0x800;
                }
                if (local_2Cf->f18 < 0xa500) {
                    D_00D77034 = 6;
                    local_30b = 0;
                }
            }
            if (!D_00D76FDC && local_2Cf->f108 > 1) {
                local_2Cf->f18 -= 0x600;
                local_2Cf->f20 += 0x800;
            }
            if (D_00D77034) {
                local_2Cf->fA4 += func_00661FBD(local_30b) * 0x658 >> 12;
                local_2Cf->fAC += func_00661FF8(local_30b) * 0x658 >> 11;
            }
            local_2Cf->fA4 = local_2Cf->fA4 * 8 / 10;
            local_2Cf->fAC = local_2Cf->fAC * 8 / 10;
            local_2Cf->f18 += local_2Cf->fA4;
            local_2Cf->f20 += local_2Cf->fAC;
            if (!D_00D77034) {
                if (local_2Cf->f10C > 0x3ff) {
                    local_2Cf->f10C -= 0xc00;
                }
                if (local_2Cf->f10C < -0x3ff) {
                    local_2Cf->f10C += 0xc00;
                }
                if (local_2Cf->f10C > -0x400 && local_2Cf->f10C < 0x400) {
                    local_2Cf->f10C = 0;
                }
            } else {
                local_2Cf->f10C += func_00661FBD(local_30b) >> 1;
                if (local_2Cf->f10C > 0x4400) {
                    local_2Cf->f10C = 0x4400;
                }
                if (local_2Cf->f10C < -0x4400) {
                    local_2Cf->f10C = -0x4400;
                }
                local_2Cf->fC8 = abs(local_2Cf->f10C >> 9);
            }
        } else {
            local_38c = local_2Cf->fD0;
            local_34e = local_2Cf->fD8;
            ((Object *)D_00D7EAC8)->func_0065B556(local_34e, local_38c, (S_0065B556_10 *)(int)local_10o, 1);
            local_40f = local_2Cf->fD0;
            local_3C = local_2Cf->fD8 + 0x80000;
            ((Object *)D_00D7EAC8)->func_0065B556(local_3C, local_40f, (S_0065B556_10 *)(int)local_24a, 1);
            local_2Cf->f110 += local_24a[0] - local_10o[0] >> 1;
            local_2Cf->f110 -= (local_2Cf->f44 - local_10o[0]) * 4;
            if (local_2Cf->f44 < local_10o[0]) {
                local_2Cf->f110 += local_2Cf->f7C * 2;
            }
            if (local_2Cf->f44 > local_10o[0]) {
                local_2Cf->f110 -= local_2Cf->f7C * 2;
            }
            if (local_2Cf->f110 > D_008FF518) {
                local_2Cf->f110 = D_008FF518;
            }
            if (local_2Cf->f110 < -D_008FF518) {
                local_2Cf->f110 = -D_008FF518;
            }
            local_2Cf->f18 = local_10o[0] * 128 + local_2Cf->f3C;
            local_2Cf->f20 = local_8h * 128 + local_2Cf->f40;
            local_2Cf->f44 = local_10o[0];
            local_2Cf->fD8 += 0x10000;
            if (local_2Cf->fD8 > local_2Cf->fD4) {
                local_2Cf->fCC = 0;
                local_2Cf->f00 = 0;
                D_00D7C9B8[0].f50--;
                D_00D7C9B8[0].f148 = 73;
                D_00D7CC9C = 49;
            }
        }
        break;
    case 1:
        if (!local_2Cf->fCC) {
            if (local_2Cf->fFC) {
                local_2Cf->f7C = 0;
            }
            if (local_2Cf->f20 > local_2Cf->f2C) {
                local_2Cf->fF4 = 1;
                local_2Cf->fF8 = 0xc00;
            }
            if (local_2Cf->f20 < local_2Cf->f38) {
                local_2Cf->fF4 = 1;
                local_2Cf->fF8 = 0x400;
            }
            if (!local_2Cf->fF4) {
                if (rand() % 0x1000 < local_2Cf->f78) {
                    local_2Cf->fF4 = 10;
                    local_2Cf->fF8 = rand() % 0x1000;
                    local_2Cf->fA4 = local_2Cf->fA4 * 8 / 10;
                    local_2Cf->fAC = local_2Cf->fAC * 8 / 10;
                }
            } else {
                local_2Cf->fF4--;
                local_2Cf->fA4 += func_00661FBD(local_2Cf->fF8) * local_2Cf->f7C >> 12;
                local_2Cf->fAC += func_00661FF8(local_2Cf->fF8) * local_2Cf->f7C >> 11;
                local_2Cf->f18 += local_2Cf->fA4;
                local_2Cf->f20 += local_2Cf->fAC;
                local_2Cf->fA4 = local_2Cf->fA4 * 8 / 10;
                local_2Cf->fAC = local_2Cf->fAC * 8 / 10;
                local_2Cf->f3C = local_2Cf->f18;
                local_2Cf->f40 = local_2Cf->f20;
            }
        } else if (local_2Cf->fCC == 1) {
            local_48g = local_2Cf->fD0;
            local_44h = local_2Cf->fD8;
            ((Object *)D_00D7EAC8)->func_0065B556(local_44h, local_48g, (S_0065B556_10 *)(int)local_10o, 1);
            local_2Cf->f18 = local_10o[0] * 128 + local_2Cf->f3C;
            local_2Cf->f20 = local_8h * 128 + local_2Cf->f40;
            local_2Cf->fD8 += 0x10000;
            if (local_2Cf->fD8 > local_2Cf->fD4) {
                local_2Cf->fCC = 2;
            }
        }
        break;
    case 10:
        if (!local_2Cf->fCC) {
            if (!(rand() % 30)) {
                if (!local_2Cf->f10C) {
                    func_006516CC(301, 2, 0);
                }
                local_2Cf->f10C = 3;
            }
            if (local_2Cf->f20 > local_2Cf->f2C) {
                local_2Cf->fF8 = 1;
                local_2Cf->fFC = 0xc00;
            }
            if (local_2Cf->f20 < local_2Cf->f38) {
                local_2Cf->fF8 = 1;
                local_2Cf->fFC = 0x400;
            }
            if (!local_2Cf->fF8) {
                if (rand() % 0x1000 < local_2Cf->f78) {
                    if (rand() % 0x1000 < local_2Cf->f80) {
                        local_2Cf->fFC = func_00655833((S_00655833_8 *)(arg0 * 424 + (int)D_00D7C990), (S_00655833_C *)D_00D7CB38);
                    } else {
                        local_2Cf->fFC = rand() % 0x1000;
                    }
                    local_2Cf->fF8 = rand() % (local_2Cf->f84 + 1);
                }
            } else {
                local_2Cf->fF8--;
                local_2Cf->fA4 += func_00661FBD(local_2Cf->fFC) * local_2Cf->f7C >> 12;
                local_2Cf->fAC += func_00661FF8(local_2Cf->fFC) * local_2Cf->f7C >> 11;
            }
            local_2Cf->fA4 = local_2Cf->fA4 * 8 / 10;
            local_2Cf->fAC = local_2Cf->fAC * 8 / 10;
            local_2Cf->f18 += local_2Cf->fA4;
            local_2Cf->f20 += local_2Cf->fAC;
            local_2Cf->f3C = local_2Cf->f18;
            local_2Cf->f40 = local_2Cf->f20;
        } else {
            if (local_2Cf->fCC == 1) {
                local_50i = local_2Cf->fD0;
                local_4Cm = local_2Cf->fD8;
                ((Object *)D_00D7EAC8)->func_0065B556(local_4Cm, local_50i, (S_0065B556_10 *)(int)local_10o, 1);
                local_2Cf->f18 = local_10o[0] * 128 + local_2Cf->f3C;
                local_2Cf->f20 = local_8h * 128 + local_2Cf->f40;
                local_2Cf->fD8 += 0x10000;
                if (local_2Cf->fD8 > local_2Cf->fD4) {
                    local_2Cf->fCC = 2;
                }
            }
            if (local_2Cf->f12C) {
                local_2Cf->fBC = 1;
                local_2Cf->fC0 = 0;
                local_2Cf->fC4 = local_2Cf->f12C >> 2;
                local_2Cf->fC4 %= 11;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006544A2 ff7 func_006544A2 */
void func_006544A2(int arg0)
{
    S_006544A2_m8 *local_8a;
    int local_4i;

    local_4i = 0;
    local_8a = (S_006544A2_m8 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    if (local_8a->f00 != 5) {
        func_00656350(arg0, local_4i);
        if (local_8a->f20 > local_8a->f2C) {
            local_8a->f20 = local_8a->f2C;
        }
    }
}

/* @draft 0x006544F6 ff7 func_006544F6 */
void func_006544F6(void)
{
    if (D_00D7C9B8[0].f40 != 5) {
        func_0065456D(0);
    }
    if (D_00D7CBA0 != 5) {
        func_0065456D(1);
    }
    if (D_00D7CD48 != 5) {
        func_0065456D(2);
    }
    if (D_00D7CEF0 != 5) {
        func_0065456D(3);
    }
    if (D_00D7D098 != 5) {
        func_0065456D(4);
    }
    if (D_00D7D240 != 5) {
        func_0065456D(5);
    }
}

/* @draft 0x0065456D ff7 func_0065456D */
void func_0065456D(int arg0)
{
    int local_74i;
    S_0065456D_m70 *local_70j;
    int local_6Cj[4];
    int local_5Cj;
    S_0065456D_m58 *local_58h;
    int local_54e;
    S_005D2B8F_C *local_50e;
    s8 local_4Ci;
    s8 local_48c;
    s8 local_44c;
    s16 local_40e;
    int local_3Ce;
    int local_38b;
    int local_34c;
    int unused_30l;
    int local_2Cd;
    int local_28a;
    s16 local_24n[4];
    s16 local_1C[2];
    s16 local_18o;
    u8 local_14[4];
    u8 local_10m;
    int unused_Cp[3];

    local_58h = (S_0065456D_m58 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_50e = (S_005D2B8F_C *)D_00D7C9B8[arg0].f18;
    local_2Cd = arg0 * 424 + (int)D_00D7C990;
    switch (local_58h->f04) {
    case 0:
        local_58h->fB0 = 0;
        ((Object *)D_00D7EAB0)->func_00657ABB(D_00D7C7E4 + (local_58h->f20 >> 8), local_58h->f18 >> 8, (S_006523B4_m20 *)(int)&local_3Ce, (S_00657ABB_14 *)(int)local_1C);
        if (D_00D77038 & 0x20 && local_58h->f110 < D_008FF518) {
            local_58h->f110 += local_58h->f7C;
        }
        if (D_00D77038 & 0x10 && local_58h->f110 > -D_008FF518) {
            local_58h->f110 -= local_58h->f7C;
        }
        if (!D_00D77034) {
            if (local_58h->f110 > local_58h->f80) {
                local_58h->f110 -= local_58h->f80;
            }
            if (local_58h->f110 < -local_58h->f80) {
                local_58h->f110 += local_58h->f80;
            }
            if (local_58h->f110 > -local_58h->f80 && local_58h->f110 < local_58h->f80) {
                local_58h->f110 = 0;
            }
        }
        if (local_58h->f104) {
            local_58h->fB0 = 1;
            if (local_58h->f104 > 0) {
                local_58h->f104--;
                local_58h->fB4 = 2;
                local_58h->fB8 = 29 - local_58h->f104;
            }
            if (local_58h->f104 < 0) {
                local_58h->f104++;
                local_58h->fB4 = 3;
                local_58h->fB8 = local_58h->f104 + 29;
            }
            local_48c = 0;
            if (local_58h->f104 < -10 && local_58h->f104 > -23) {
                local_48c = 1;
            }
            if (local_58h->f104 > 10 && local_58h->f104 < 20) {
                local_48c = 1;
            }
            if (local_48c) {
                local_48c = 0;
                local_44c = 0;
                local_14[2] = 0;
                local_14[3] = 0;
                local_10m = 0;
                func_0065193D(D_00D76F80, 2);
                func_006516CC(5, 2, 14);
                func_006518C1(0, 2);
                for (local_28a = 2; local_28a <= 5; local_28a++) {
                    if (!D_00D7C9B8[local_28a].f40 || D_00D7C9B8[local_28a].f40 == 1) {
                        local_74i = func_00655877((S_00655877_8 *)D_00D7C990, (S_00655877_C *)(local_28a * 424 + (int)D_00D7C990));
                        if (local_74i < 160) {
                            local_5Cj = func_00655833((S_00655833_8 *)D_00D7C990, (S_00655833_C *)(local_28a * 424 + (int)D_00D7C990));
                            if (local_5Cj < 0) {
                                local_5Cj += 0x1000;
                            }
                            local_4Ci = 0;
                            if (local_58h->f104 < 0) {
                                if (local_5Cj > 0 && local_5Cj < 900) {
                                    local_4Ci = 1;
                                }
                                if (local_5Cj > 0xe70 && local_5Cj < 0x1000) {
                                    local_4Ci = 1;
                                }
                            }
                            if (local_58h->f104 > 0 && (local_5Cj > 0x47c && local_5Cj < 0x990)) {
                                local_4Ci = 1;
                            }
                            if (local_4Ci == 1) {
                                local_14[local_28a] = 1;
                                local_44c = 1;
                            }
                        }
                    }
                }
                if (local_44c == 1) {
                    func_0065193D(D_00D76F80, 2);
                    func_006516CC(18, 2, -30);
                    func_006518C1(0, 2);
                    for (local_28a = 2; local_28a <= 4; local_28a++) {
                        if (*(s8 *)((char *)local_14 + local_28a) == 1) {
                            func_006560F0(local_28a, 50);
                        }
                    }
                }
            }
        }
        if (!local_58h->f108) {
            if (local_58h->f110 > D_008FF518) {
                local_58h->f110 = D_008FF518;
            }
            if (local_58h->f110 < -D_008FF518) {
                local_58h->f110 = -D_008FF518;
            }
            local_40e = local_58h->f110;
            if (!(rand() % 10)) {
                local_58h->fF4 = 1;
            }
            if (!(rand() % 30)) {
                if (!local_58h->fF0) {
                    func_006516CC(301, 2, 0);
                }
                local_58h->fF0 = 3;
            }
        } else {
            local_40e = 0;
            if (local_58h->f108 > 1) {
                local_58h->f108--;
            }
            local_58h->fB0 = 1;
            local_58h->fBC = 1;
            local_58h->fB4 = 6;
            local_58h->fB8 = 73 - local_58h->f108;
            local_58h->fC0 = 1;
            local_58h->fC4 = 73 - local_58h->f108;
        }
        local_18o += local_40e;
        if (local_40e > -50 && local_40e < 50) {
            local_40e = 0;
        }
        local_54e = (local_40e >> 4) + (local_58h->f10C >> 10) + 18;
        if (local_54e < D_008FF510) {
            local_54e = D_008FF510;
        } else if (local_54e > D_008FF514) {
            local_54e = D_008FF514;
        }
        if (local_40e && (!local_58h->fBC && !local_58h->f104)) {
            local_58h->fB0 = 1;
            local_58h->fB4 = 1;
            local_58h->fB8 = local_54e;
        }
        func_00662598((P_009E5084 *)(int)local_1C, local_50e);
        local_50e->f12 = local_3Ce;
        local_50e->f16 = local_38b;
        local_50e->f1A = local_34c;
        break;
    case 1:
        ((Object *)D_00D7EAB0)->func_00657ABB(D_00D7C7E4 + (local_58h->f20 >> 8), local_58h->f18 >> 8, (S_006523B4_m20 *)(int)&local_3Ce, (S_00657ABB_14 *)(int)local_1C);
        ((Object *)D_00D7EAB0)->func_00657ABB(D_00D7C7E4 + (local_58h->f20 >> 8) + 0xfa0, local_58h->f18 >> 8, (S_006523B4_m20 *)(int)local_6Cj, (S_00657ABB_14 *)(int)local_24n);
        if (local_58h->f00 == 1) {
            if (!local_58h->f100--) {
                local_58h->f00 = 0;
            }
            local_58h->fBC = 1;
            local_58h->fC0 = 3;
            local_58h->fC4 = 18 - local_58h->f100;
        }
        if (local_58h->fFC > 1) {
            if (local_58h->fFC > 2) {
                local_58h->fFC--;
            }
            local_58h->fBC = 1;
            local_58h->fB0 = 1;
            local_58h->fC0 = 2;
            local_58h->fB4 = 1;
            local_58h->fC4 = 49 - local_58h->fFC;
            local_58h->fB8 = 49 - local_58h->fFC;
        }
        local_40e = local_24n[1] - local_1C[1];
        if (local_40e > 0x800) {
            local_40e -= 0x1000;
        }
        if (local_40e < -0x800) {
            local_40e += 0x1000;
        }
        local_18o += -local_40e >> 1;
        func_00662598((P_009E5084 *)(int)local_1C, local_50e);
        local_50e->f12 = local_3Ce;
        local_50e->f16 = local_38b;
        local_50e->f1A = local_34c;
        break;
    case 10:
        ((Object *)D_00D7EAB0)->func_00657ABB(D_00D7C7E4 + (local_58h->f20 >> 8), local_58h->f18 >> 8, (S_006523B4_m20 *)(int)&local_3Ce, (S_00657ABB_14 *)(int)local_1C);
        func_00662598((P_009E5084 *)(int)local_1C, local_50e);
        local_50e->f12 = local_3Ce;
        local_50e->f16 = local_38b;
        local_50e->f1A = local_34c;
        break;
    case 2:
        ((Object *)D_00D7EAB0)->func_00657ABB(D_00D7C7E4 + (local_58h->f20 >> 8), local_58h->f18 >> 8, (S_006523B4_m20 *)(int)&local_3Ce, (S_00657ABB_14 *)(int)local_1C);
        ((Object *)D_00D7EAB0)->func_00657ABB(D_00D7C7E4 + (local_58h->f20 >> 8) + 0xfa0, local_58h->f18 >> 8, (S_006523B4_m20 *)(int)local_6Cj, (S_00657ABB_14 *)(int)local_24n);
        local_40e = local_24n[1] - local_1C[1] >> 1;
        if (local_40e > 0x800) {
            local_40e -= 0x1000;
        }
        if (local_40e < -0x800) {
            local_40e += 0x1000;
        }
        local_18o += local_40e * 2;
        local_54e = (local_40e >> 4) + 9;
        if (local_54e < 1) {
            local_54e = 1;
        }
        if (local_54e > 17) {
            local_54e = 17;
        }
        if (local_40e && !local_58h->fB0) {
            local_58h->fB0 = 1;
            local_58h->fB4 = 1;
            local_58h->fB8 = local_54e;
        }
        if (local_58h->f00 == 1) {
            if (!local_58h->f104--) {
                local_58h->f00 = 0;
            }
            local_58h->fB0 = 1;
            local_58h->fB4 = 2;
            local_58h->fB8 = 28 - local_58h->f104;
            local_58h->fBC = 1;
            local_58h->fC0 = 1;
            local_58h->fC4 = 28 - local_58h->f104;
        }
        if (local_58h->f00 == 2) {
            if (!local_58h->f108--) {
                func_0065389F(arg0);
            }
            local_58h->fB0 = 1;
            local_58h->fB4 = local_58h->f118 + 3;
            local_58h->fB8 = 59 - local_58h->f108;
            local_58h->fBC = 1;
            local_58h->fC0 = local_58h->f118 + 2;
            local_58h->fC4 = 59 - local_58h->f108;
            local_58h->f110 += 512;
            local_58h->f20 -= local_58h->f110;
            local_70j = func_00652794(local_3Ce, local_38b, local_34c, 2, 170);
            local_70j->f18 = local_1C[0];
            local_70j->f1A = local_1C[1];
            local_70j->f1C = local_18o;
        }
        func_00662598((P_009E5084 *)(int)local_1C, local_50e);
        local_50e->f12 = local_3Ce;
        local_50e->f16 = local_38b;
        local_50e->f1A = local_34c;
    }
}

/* @draft 0x00655137 ff7 func_00655137 */
void func_00655137(void)
{
    if (D_00D7C9B8[0].f40 != 5) {
        func_006551AE(0);
    }
    if (D_00D7CBA0 != 5) {
        func_006551AE(1);
    }
    if (D_00D7CD48 != 5) {
        func_006551AE(2);
    }
    if (D_00D7CEF0 != 5) {
        func_006551AE(3);
    }
    if (D_00D7D098 != 5) {
        func_006551AE(4);
    }
    if (D_00D7D240 != 5) {
        func_006551AE(5);
    }
}

/* @draft 0x006551AE ff7 func_006551AE */
void func_006551AE(int arg0)
{
    int local_16Cp;
    int local_168l;
    S_006551AE_m158 *local_164m;
    int local_160n;
    S_006551AE_m158 *local_15Cn;
    S_006551AE_m158 *local_158j;
    int local_154;
    S_006551AE_m158 *local_150l;
    S_00428FFC_mC *local_14Co;
    S_00428FFC_mC *local_148i;
    int local_144i;
    int local_140i;
    S_006551AE_m130 *local_13Cm;
    int local_138j;
    S_006551AE_m130 *local_134g;
    S_006551AE_m130 *local_130g;
    int local_12Ck;
    int local_128h;
    S_006551AE_m130 *local_124h;
    S_00428FFC_mC *local_120f;
    S_00428FFC_mC *local_11Ci;
    int local_118f;
    int local_114g;
    int local_110g;
    int local_10Cg;
    int local_108d;
    int local_104e;
    int local_100e;
    int local_FCk;
    int local_F8e[16];
    S_006551AE_mB8 *local_B8f;
    int local_B4g[8];
    int local_94m;
    int local_90m[16];
    S_00663133_8 *local_50k;
    int *local_4Cn;
    int local_48l;
    int local_44l[16];
    int local_4i;

    local_50k = (S_00663133_8 *)(int)local_B4g;
    local_B8f = (S_006551AE_mB8 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_4Cn = (int *)(arg0 * 424 + (int)D_00D7C990);
    local_4i = local_B8f->f08;
    local_94m = local_B8f->f0C;
    ((Object *)D_00D7C9B8[arg0].f18)->func_006593C8((S_005D2B8F_C *)(int)local_B4g);
    local_50k = (S_00663133_8 *)(int)local_B4g;
    for (local_48l = 1; local_48l < local_B8f->f10; local_48l++) {
        ((Object *)local_4Cn[local_48l + 16])->func_006594E3(0);
    }
    func_006612A9(local_50k, (S_006612A9_C *)(int)local_90m);
    func_0067B511(180.0f, (S_005EF440_m4 *)(int)local_44l);
    func_0066C3F4((int)local_44l, (int)local_90m, (int)local_F8e);
    if (local_4i != 19) {
        if (local_4Cn[6]) {
            local_11Ci = (S_00428FFC_mC *)*(int *)local_4Cn[3];
            func_0068455D(local_11Ci, (int)D_00D7C97C);
            local_4Cn[6] = 0;
        } else if (local_4Cn[7]) {
            local_108d = 0x3e99999a;
            local_104e = 0x3e99999a;
            local_100e = 0x3e99999a;
            local_FCk = 0x3f800000;
            local_120f = (S_00428FFC_mC *)*(int *)local_4Cn[3];
            func_006844B0((int)&local_108d, local_120f, (int)D_00D7C97C);
            local_4Cn[6] = 1;
            local_4Cn[7] = 0;
        }
        if (!local_B8f->fBC) {
            local_128h = D_008FF378[arg0].f1C;
            local_124h = (S_006551AE_m130 *)local_4Cn[3];
            local_124h->f04 = local_128h;
            local_130g = (S_006551AE_m130 *)local_4Cn[3];
            local_130g->f08++;
            local_12Ck = *(int *)((char *)local_130g->f10[local_130g->f04] + 4);
            local_130g->f08 %= local_12Ck;
        } else {
            local_138j = *(int *)((char *)D_008FF378 + arg0 * 56 + local_B8f->fC0 * 4 + 28);
            local_134g = (S_006551AE_m130 *)local_4Cn[3];
            local_134g->f04 = local_138j;
            local_140i = local_B8f->fC4;
            local_13Cm = (S_006551AE_m130 *)local_4Cn[3];
            local_13Cm->f08 = local_140i;
            local_B8f->fBC = 0;
        }
        local_144i = *(int *)((char *)local_4Cn[3] + 20);
        func_0066C3F4((int)local_F8e, (int)D_00D76F50->f00, local_144i + 100);
    }
    if (local_94m != 19) {
        if (local_4Cn[8]) {
            local_148i = (S_00428FFC_mC *)*(int *)local_4Cn[2];
            func_0068455D(local_148i, (int)D_00D7C97C);
            local_4Cn[8] = 0;
        } else if (local_4Cn[9]) {
            local_118f = 0x3e99999a;
            local_114g = 0x3e99999a;
            local_110g = 0x3e99999a;
            local_10Cg = 0x3f800000;
            local_14Co = (S_00428FFC_mC *)*(int *)local_4Cn[2];
            func_006844B0((int)&local_118f, local_14Co, (int)D_00D7C97C);
            local_4Cn[8] = 1;
            local_4Cn[9] = 0;
        }
        if (!local_B8f->fB0) {
            local_150l = (S_006551AE_m158 *)local_4Cn[2];
            local_150l->f04 = 0;
            local_158j = (S_006551AE_m158 *)local_4Cn[2];
            local_158j->f08++;
            local_154 = *(int *)((char *)local_158j->f10[local_158j->f04] + 4);
            local_158j->f08 %= local_154;
        } else {
            local_160n = *(int *)((char *)D_008FF378 + arg0 * 56 + local_B8f->fB4 * 4);
            local_15Cn = (S_006551AE_m158 *)local_4Cn[2];
            local_15Cn->f04 = local_160n;
            local_168l = local_B8f->fB8;
            local_164m = (S_006551AE_m158 *)local_4Cn[2];
            local_164m->f08 = local_168l;
            local_B8f->fB0 = 0;
        }
        local_16Cp = *(int *)((char *)local_4Cn[2] + 20);
        func_0066C3F4((int)local_F8e, (int)D_00D76F50->f00, local_16Cp + 100);
    }
}

/* @draft 0x0065566E ff7 func_0065566E */
void func_0065566E(void)
{
    if (D_00D7C9B8[0].f40 != 5) {
        func_006556E5(0);
    }
    if (D_00D7CBA0 != 5) {
        func_006556E5(1);
    }
    if (D_00D7CD48 != 5) {
        func_006556E5(2);
    }
    if (D_00D7CEF0 != 5) {
        func_006556E5(3);
    }
    if (D_00D7D098 != 5) {
        func_006556E5(4);
    }
    if (D_00D7D240 != 5) {
        func_006556E5(5);
    }
}

/* @draft 0x006556E5 ff7 func_006556E5 */
void func_006556E5(int arg0)
{
    S_006556E5_m8 *local_8a;
    S_006556E5_m4 *local_4i;

    local_8a = (S_006556E5_m8 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_4i = (S_006556E5_m4 *)(arg0 * 424 + (int)D_00D7C990);
    switch (local_8a->f04) {
    case 0:
        if (local_8a->fF0) {
            local_8a->fF0--;
            ((Object *)local_4i->f4C)->func_0065939A(D_00D7C7E8 - local_8a->fF0);
            ((Object *)local_4i->f4C)->func_006594E3(0);
        }
        if (local_8a->fF4) {
            local_8a->fF4 = 0;
            local_8a->fF8++;
            local_8a->fF8 %= 3;
            ((Object *)local_4i->f48)->func_0065939A(D_00D7C7EC + local_8a->fF8);
            ((Object *)local_4i->f48)->func_006594E3(0);
        }
        break;
    case 10:
        if (local_8a->f10C) {
            local_8a->f10C--;
            ((Object *)local_4i->f44)->func_0065939A(D_00D7C7F4 - local_8a->f10C);
            ((Object *)local_4i->f44)->func_006594E3(0);
        }
    }
}

/* @draft 0x00655833 ff7 func_00655833 */
int func_00655833(S_00655833_8 *arg0, S_00655833_C *arg1)
{
    int local_8a;
    int local_4i;

    local_8a = arg1->f80 - arg0->f80;
    local_4i = arg1->f88 - arg0->f88;
    return func_00662033(local_4i, local_8a);
}

/* @draft 0x00655877 ff7 func_00655877 */
int func_00655877(S_00655877_8 *arg0, S_00655877_C *arg1)
{
    S_00655877_mC *local_Cb;
    int local_8;
    S_00655877_m4 *local_4i;

    local_4i = arg0->f40;
    local_Cb = arg1->f40;
    local_8 = func_006631F6((local_Cb->f12 - local_4i->f12) * (local_Cb->f12 - local_4i->f12) + (local_Cb->f16 - local_4i->f16) * (local_Cb->f16 - local_4i->f16) + (local_Cb->f1A - local_4i->f1A) * (local_Cb->f1A - local_4i->f1A));
    return local_8;
}

/* @draft 0x006558F9 ff7 func_006558F9 */
void func_006558F9(s16 arg0, P_00BADF18 *arg1, P_00BADF18 *arg2, s16 *arg3)
{
    s16 local_1Ck[2];
    s16 local_18f;
    s16 local_14d[2];
    s16 local_10c;
    int local_Ch;
    S_006558F9_m8 *local_8g;
    int local_4i;

    local_Ch = D_00D7C9B8[arg0].fA0;
    local_4i = D_00D7C9B8[arg0].fA4;
    local_14d[0] = 0;
    local_14d[1] = 0;
    local_10c = local_Ch;
    local_1Ck[0] = 0;
    local_1Ck[1] = 0;
    local_18f = local_4i;
    *arg3 = 0;
    local_8g = (S_006558F9_m8 *)D_00D7C9B8[arg0].f18;
    func_006617FF((S_005D2B8F_C *)local_8g, (P_009E5084 *)(int)local_14d, arg1);
    func_006617FF((S_005D2B8F_C *)local_8g, (P_009E5084 *)(int)local_1Ck, arg2);
    arg1->f00 += local_8g->f12;
    arg1->f02 += local_8g->f16;
    arg1->f04 += local_8g->f1A;
    arg2->f00 += local_8g->f12;
    arg2->f02 += local_8g->f16;
    arg2->f04 += local_8g->f1A;
}

/* @draft 0x00655A0E ff7 func_00655A0E */
void func_00655A0E(void)
{
    s16 local_64i;
    int local_60j;
    int local_5Cj;
    int local_58h;
    s16 local_54h;
    s16 local_50e[4];
    s16 local_48f;
    int local_44c;
    int local_40[4];
    S_00655A0E_m30 *local_30e;
    S_00655A0E_m2C *local_2Ce;
    s16 local_28c[2];
    s16 local_24c;
    int local_20p;
    int local_1Cd;
    s16 local_18n[2];
    s16 local_14n;
    s16 local_10o[2];
    s16 local_Ck;
    s16 local_8i[2];
    s16 local_4i;

    local_48f = 6;
    for (local_54h = 0; local_54h < local_48f; local_54h++) {
        local_2Ce = (S_00655A0E_m2C *)(local_54h * 424 + (int)&D_00D7C9B8[0].f40);
        if (local_2Ce->f00 != 5) {
            func_006558F9(local_54h, (P_00BADF18 *)(int)local_8i, (P_00BADF18 *)(int)local_18n, (s16 *)(int)&local_60j);
            for (local_64i = local_54h + 1; local_64i < local_48f; local_64i++) {
                local_30e = (S_00655A0E_m30 *)(local_64i * 424 + (int)&D_00D7C9B8[0].f40);
                if (local_30e->f00 != 5) {
                    func_006558F9(local_64i, (P_00BADF18 *)(int)local_10o, (P_00BADF18 *)(int)local_28c, (s16 *)(int)&local_5Cj);
                    ((Object *)D_00D7EAB0)->func_00657ABB(D_00D7C7E4 + local_30e->f20, local_30e->f18, (S_006523B4_m20 *)(int)local_40, (S_00657ABB_14 *)(int)local_50e);
                    local_20p = 0xffff;
                    local_1Cd = local_2Ce->f68 + local_30e->f68 + local_2Ce->fC8 + local_30e->fC8;
                    local_44c = (local_10o[0] - local_8i[0]) * (local_10o[0] - local_8i[0]) + (local_10o[1] - local_8i[1]) * (local_10o[1] - local_8i[1]) + (local_Ck - local_4i) * (local_Ck - local_4i);
                    if (local_44c >= 0) {
                        local_58h = func_006631F6(local_44c);
                        if (local_58h < local_1Cd) {
                            local_20p = func_00662033(local_Ck - local_4i, local_10o[0] - local_8i[0]) + local_50e[1] + (-0x800);
                        }
                    }
                    if (local_20p == 0xffff) {
                        local_1Cd = local_2Ce->f6C + local_30e->f68 + local_2Ce->fC8 + local_30e->fC8;
                        local_44c = (local_10o[0] - local_18n[0]) * (local_10o[0] - local_18n[0]) + (local_10o[1] - local_18n[1]) * (local_10o[1] - local_18n[1]) + (local_Ck - local_14n) * (local_Ck - local_14n);
                        if (local_44c >= 0) {
                            local_58h = func_006631F6(local_44c);
                            if (local_58h < local_1Cd) {
                                local_20p = func_00662033(local_Ck - local_14n, local_10o[0] - local_18n[0]) + local_50e[1] + (-0x800);
                            }
                        }
                    }
                    if (local_20p == 0xffff) {
                        local_1Cd = local_2Ce->f68 + local_30e->f6C + local_2Ce->fC8 + local_30e->fC8;
                        local_44c = (local_28c[0] - local_8i[0]) * (local_28c[0] - local_8i[0]) + (local_28c[1] - local_8i[1]) * (local_28c[1] - local_8i[1]) + (local_24c - local_4i) * (local_24c - local_4i);
                        if (local_44c >= 0) {
                            local_58h = func_006631F6(local_44c);
                            if (local_58h < local_1Cd) {
                                local_20p = func_00662033(local_24c - local_4i, local_28c[0] - local_8i[0]) + local_50e[1] + (-0x800);
                            }
                        }
                    }
                    if (local_20p == 0xffff) {
                        local_1Cd = local_2Ce->f6C + local_30e->f6C + local_2Ce->fC8 + local_30e->fC8;
                        local_44c = (local_28c[0] - local_18n[0]) * (local_28c[0] - local_18n[0]) + (local_28c[1] - local_18n[1]) * (local_28c[1] - local_18n[1]) + (local_24c - local_14n) * (local_24c - local_14n);
                        if (local_44c >= 0) {
                            local_58h = func_006631F6(local_44c);
                            if (local_58h < local_1Cd) {
                                local_20p = func_00662033(local_24c - local_14n, local_28c[0] - local_18n[0]) + local_50e[1] + (-0x800);
                            }
                        }
                    }
                    if (local_20p != 0xffff) {
                        func_00655E31(local_54h, local_64i, local_20p);
                    }
                }
            }
        }
    }
}

/* @draft 0x00655E31 ff7 func_00655E31 */
void func_00655E31(s16 arg0, s16 arg1, int arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    if (!arg0 && arg1 != 1) {
        local_4i = 1;
    }
    if (arg0 == 1 && arg1 != 1) {
        local_4i = 1;
    }
    if (local_4i == 1) {
        func_006516CC(145, 2, 5);
        func_0065193D(111, 2);
        func_006518C1(0, 2);
    }
    arg2 %= 0x1000;
    if (arg2 < 0) {
        arg2 += 0x1000;
    }
    local_8 = func_00661FF8(arg2) * 0x1388 >> 11;
    local_Cb = func_00661FBD(arg2) * 0x1388 >> 12;
    if (arg0) {
        D_00D7C9B8[arg0].fE4 = local_Cb;
        D_00D7C9B8[arg0].fEC = local_8;
    } else {
        D_00D7C9B8[arg0].fE4 = local_Cb >> 1;
        D_00D7C9B8[arg0].fEC = local_8 >> 1;
    }
    D_00D7C9B8[arg1].fE4 = -local_Cb;
    D_00D7C9B8[arg1].fEC = -local_8;
    if (arg0 > 1 && arg1 == 5) {
        D_00D7C9B8[arg0].fE4 = local_Cb * 2;
        D_00D7C9B8[arg0].fEC = local_8 * 2;
        D_00D7C9B8[arg1].fE4 = 0;
        D_00D7C9B8[arg1].fEC = 0;
    }
    if (D_00D7C9B8[arg1].f40 == 2 && (D_00D7C9B8[arg0].f40 != 2 && (arg0 > 1 && arg1 > 1))) {
        func_006560F0(arg0, 15);
    }
    if (D_00D7C9B8[arg0].f40 == 2 && (D_00D7C9B8[arg1].f40 != 2 && (arg0 > 1 && arg1 > 1))) {
        func_006560F0(arg1, 15);
    }
    if (arg0 == 1 && arg1) {
        func_00656280(arg1, arg2);
    }
    if (!arg0) {
        if (arg1 != 1) {
            func_00651314(0, 64);
        }
        if (D_00D7C9B8[arg1].f40 != 2 && arg1 != 1) {
            func_006560F0(arg1, 1);
        }
    }
    if (arg1 == 5) {
        func_006560F0(arg0, 20);
    }
}

/* @draft 0x006560F0 ff7 func_006560F0 */
void func_006560F0(int arg0, int arg1)
{
    int local_10i;
    int local_Cd;
    S_006560F0_m8 *local_8e;
    S_006560F0_m4 *local_4i;

    local_8e = (S_006560F0_m8 *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    local_4i = (S_006560F0_m4 *)(arg0 * 424 + (int)D_00D7C990);
    switch (local_8e->f04) {
    case 0:
        break;
    case 1:
        local_Cd = func_00655833((S_00655833_8 *)(arg0 * 424 + (int)D_00D7C990), (S_00655833_C *)D_00D7CB38);
        local_8e->f00 = 1;
        local_8e->f100 = 18;
        break;
    case 2:
        if (local_8e->f88 < 1) {
            D_00D77000 += 500;
            func_006516CC(312, 1, 10);
            local_8e->f00 = 2;
            local_8e->f118 = rand() % 3;
            local_8e->f108 = 59;
            local_8e->f110 = 0;
            local_8e->f10--;
            if (D_00D7C7E0 != 1) {
                local_10i = D_00D7EAC8->f04;
                if (local_10i == 1) {
                    ((Object *)D_00D7EAC8)->func_0065B42D(rand() % 2 + 3, 4, 0x9c40);
                }
            }
            D_00D7C7E0--;
        } else {
            local_8e->f88 -= arg1;
            local_8e->f00 = 1;
            local_8e->f104 = 28;
            local_4i->f24 = 1;
        }
    }
}

/* @draft 0x00656280 ff7 func_00656280 */
void func_00656280(int arg0, int arg1)
{
    S_00656280_m4 *local_4i;

    local_4i = (S_00656280_m4 *)D_00D7CB38;
    if (D_00D77000 > 0) {
        D_00D77000 -= 50;
    }
    arg1 += 0x800;
    arg1 %= 0x1000;
    if (arg1 >= 0 && arg1 < 0x400) {
        func_00651314(2, 400);
    }
    if (arg1 >= 0x400 && arg1 < 0x800) {
        func_00651314(3, 400);
    }
    if (arg1 >= 0x800 && arg1 < 0xc00) {
        func_00651314(1, 400);
    }
    if (arg1 >= 0xc00 && arg1 < 0x1000) {
        func_00651314(4, 400);
    }
    local_4i->f1C = 1;
}

/* @draft 0x00656350 ff7 func_00656350 */
void func_00656350(int arg0, int arg1)
{
    S_00656350_m1C *local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = 0;
    local_1Ck = (S_00656350_m1C *)(arg0 * 424 + (int)&D_00D7C9B8[0].f40);
    if (local_1Ck->f114) {
        local_8g = 0xfa0;
        local_1Ck->fFC = 0xc00;
        local_1Ck->fA4 += func_00661FBD(local_1Ck->fFC) * local_8g >> 12;
        local_1Ck->fAC += func_00661FF8(local_1Ck->fFC) * local_8g >> 11;
        local_1Ck->fA4 = local_1Ck->fA4 * 8 / 10;
        local_1Ck->fAC = local_1Ck->fAC * 8 / 10;
        local_1Ck->f18 += local_1Ck->fA4;
        local_1Ck->f20 += local_1Ck->fAC;
        if (local_1Ck->f20 < -0x1388) {
            func_0065389F(arg0);
        }
    } else {
        switch (local_1Ck->f90) {
        case 10:
            local_8g = 1000;
            if (local_1Ck->f00 == 1) {
                local_8g = 0;
            }
            local_4i = func_00655833((S_00655833_8 *)(arg0 * 424 + (int)D_00D7C990), (S_00655833_C *)D_00D7CB38);
            local_18f = func_00655833((S_00655833_8 *)(arg0 * 424 + (int)D_00D7C990), (S_00655833_C *)D_00D7C990);
            local_10c = func_00655877((S_00655877_8 *)(arg0 * 424 + (int)D_00D7C990), (S_00655877_C *)D_00D7CB38);
            local_14d = func_00655877((S_00655877_8 *)(arg0 * 424 + (int)D_00D7C990), (S_00655877_C *)D_00D7C990);
            switch (D_00D7C7E0) {
            case 1:
                local_8g = 1000;
                local_1Ck->fFC = local_4i;
            case 2:
                local_8g = 1000;
                local_1Ck->fFC = local_4i;
            case 3:
                local_8g = 1000;
                local_1Ck->fFC = local_4i;
            }
            if (local_14d < 500 && D_00D7C9B8[0].f144) {
                local_8g = 0x514;
                local_1Ck->fFC = local_18f + 0x800;
            }
            if (local_1Ck->f38 > local_1Ck->f20) {
                local_8g = 0x7d0;
                local_1Ck->fFC = 0x400;
            }
            local_1Ck->fA4 += func_00661FBD(local_1Ck->fFC) * local_8g >> 12;
            local_1Ck->fAC += func_00661FF8(local_1Ck->fFC) * local_8g >> 11;
            local_1Ck->fA4 = local_1Ck->fA4 * 8 / 10;
            local_1Ck->fAC = local_1Ck->fAC * 8 / 10;
            local_1Ck->f18 += local_1Ck->fA4;
            local_1Ck->f20 += local_1Ck->fAC;
            break;
        case 11:
            local_8g = 800;
            if (local_1Ck->f00 == 1) {
                local_8g = 0;
            }
            local_1Ck->fFC = func_00655833((S_00655833_8 *)(arg0 * 424 + (int)D_00D7C990), (S_00655833_C *)D_00D7CB38);
            if (local_1Ck->f38 > local_1Ck->f20) {
                local_8g = 0x7d0;
                local_1Ck->fFC = 0x400;
            }
            local_1Ck->fA4 += func_00661FBD(local_1Ck->fFC) * local_8g >> 12;
            local_1Ck->fAC += func_00661FF8(local_1Ck->fFC) * local_8g >> 11;
            local_1Ck->fA4 = local_1Ck->fA4 * 8 / 10;
            local_1Ck->fAC = local_1Ck->fAC * 8 / 10;
            local_1Ck->f18 += local_1Ck->fA4;
            local_1Ck->f20 += local_1Ck->fAC;
            break;
        case 12:
            local_8g = 800;
            if (local_1Ck->f00 == 1) {
                local_8g = 0;
            }
            local_4i = func_00655833((S_00655833_8 *)(arg0 * 424 + (int)D_00D7C990), (S_00655833_C *)D_00D7CB38);
            local_18f = func_00655833((S_00655833_8 *)(arg0 * 424 + (int)D_00D7C990), (S_00655833_C *)D_00D7C990);
            if (!local_1Ck->f11C && !(rand() % 100)) {
                local_1Ck->f11C = rand() % 90;
            }
            if (!local_1Ck->f11C) {
                local_1Ck->fFC = local_4i;
            } else {
                local_1Ck->fFC = local_18f + 512;
                local_1Ck->f11C--;
            }
            if (local_1Ck->f38 > local_1Ck->f20) {
                local_8g = 0x7d0;
                local_1Ck->fFC = 0x400;
            }
            local_1Ck->fA4 += func_00661FBD(local_1Ck->fFC) * local_8g >> 12;
            local_1Ck->fAC += func_00661FF8(local_1Ck->fFC) * local_8g >> 11;
            local_1Ck->fA4 = local_1Ck->fA4 * 8 / 10;
            local_1Ck->fAC = local_1Ck->fAC * 8 / 10;
            local_1Ck->f18 += local_1Ck->fA4;
            local_1Ck->f20 += local_1Ck->fAC;
        }
        if (local_1Ck->f20 > local_1Ck->f2C) {
            local_1Ck->f20 = local_1Ck->f2C;
        }
    }
}
