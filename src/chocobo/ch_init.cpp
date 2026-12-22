#include "game.h"

#pragma pack(push, 1)
/* a colour, copied as one */
typedef struct RaceColour {
    u8 part[4];
} RaceColour;
#pragma pack(pop)

/* @draft 0x00761A00 ff7 func_00761A00 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00761A00(S_00428FFC_mC *arg0)
{
    strcpy(D_00E2CC28, (char *)arg0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00761A2E ff7 func_00761A2E */
void func_00761A2E(void)
{
    int local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (D_00DB20CC) {
        D_00DB20CD = 255;
    }
    if (D_00DB20CD) {
        D_00E62710 = -1;
    } else {
        D_00E62710 = 0;
    }
    D_00E2CD2C = D_00E62710;
    if (D_00DB20CB) {
        D_00E2CD34 = 1;
    } else {
        D_00E2CD34 = 0;
    }
    D_00E2CD30 = D_00DB20DB;
    D_00E2CD28 = 0;
    D_00E62718 = D_00DB20DB;
    if (!D_00E2CD34) {
        D_00E626CC = 0x49d;
    } else {
        D_00E626CC = 945;
    }
    D_00E62620 = 0;
    D_00E626D4 = 255;
    D_00E62BBC = -16;
    D_00E62BE8 = D_00DB1EC4[0] + D_00DB1EC5[0] * 256 >= 1000 ? -1 : 0;
    D_00E6263C = 1;
    func_0076413C();
    func_007642F9();
    local_8a = D_00E62C08 >> 16;
    if ((local_8a & 0xf0) == 240) {
        if (local_8a & 8) {
            D_00DB20CA = 1;
        }
        if (local_8a & 2) {
            D_00DB20CA = 2;
        }
    }
    D_00E62604 = D_00E62718 * 2 + 6;
    D_00E62600 = 0;
    D_00E625D4 = 0;
    D_00E62C0C = 0;
    D_00E626E4 = -1;
    D_00E62624 = -1;
    D_00E62BC0 = 0;
    D_00E626C8 = 0;
    D_00E626E0 = 0;
    D_00E62634 = 1;
    D_00E62BC4 = -1;
    D_00E626D0 = 0;
    D_00E6271C = -1;
    D_00E62740[0].f94 = 30;
    D_00E62C0C = 0;
}

/* @draft 0x00761C16 ff7 func_00761C16 */
void func_00761C16(void)
{
    D_00E62C4C->f00 = 35;
    D_00E62C4C->f04 = 64;
    D_00E62C4C->f14 = 0;
    D_00E62C4C->f10 = 0;
    D_00E62C4C->f0C = 0;
    D_00E62C4C->f08 = 0;
    func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, D_00E62C4C->f08, D_00E62C4C->f0C, D_00E62C4C->f10, D_00E62C4C->f14, 0, 0, 0);
}

/* @draft 0x00761CAD ff7 func_00761CAD */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00761CAD(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_10d = 0;
    local_Cf = 0;
    local_8f = 320;
    local_4i = 480;
    func_007669B0(arg0, arg1, D_00E2CD2C, D_00E2CD30);
    func_00765360(arg1, arg0, D_00E2CD34);
    func_00673C7E(arg1);
    arg1->f00 |= 0x2000000;
    func_00673D79(4, arg1);
    func_00766110(arg0, arg1);
    func_00765AD0(arg1, arg0, D_00E2CD34);
    func_00661436(160, 120);
    func_006614DC(270);
    D_00E62628 = 0;
    D_00E6262A = 0;
    D_00E6262C = 0;
    func_007634C6();
    func_0076272E(D_00DB20CB, D_00DB20DB);
    func_007643DF();
    memcpy((char *)&D_00E626F8, (char *)D_00E62714->f38, 20);
    if (D_00E62710) {
        D_00E626F8 = 255;
    }
    D_00E2CD38 = D_00E62714->f3C;
    D_00E626F8 = 255;
    for (local_14i = 0; local_14i < 6; local_14i++) {
        D_00E2CD40[local_14i].f00 = 25;
        D_00E2CD40[local_14i].f04 = (local_14i & 2 ? -1 : 0) & 0xff;
        D_00E2CD40[local_14i].f05 = (local_14i & 4 ? -1 : 0) & 0xff;
        D_00E2CD40[local_14i].f06 = (local_14i & 1 ? -1 : 0) & 0xff;
        D_00E2CD40[local_14i].f0A = 0;
        D_00E2CD40[local_14i].f08 = 0;
        D_00E2CD40[local_14i].f24 = 0x3e6353f8;
    }
    D_00E2CF0A = 0;
    D_00E2CF06 = D_00E2CF0A;
    D_00E2CF0C = D_00E2CF06;
    D_00E2CF04 = D_00E2CF0C;
    D_00E2CF10 = 320;
    D_00E2CF08 = D_00E2CF10;
    D_00E2CF12 = 232;
    D_00E2CF0E = D_00E2CF12;
    D_00E2CF18 = 320;
    D_00E2CF1C = 232;
    D_00E2CF14 = 0x3a83126f;
    D_00E2CEFA = 0;
    D_00E2CEF8 = D_00E2CEFA;
    D_00E2CF34 = 1;
    D_00E2CEF0 = 25;
    D_00E2CF3C = D_0095F7FC;
    D_00E2CF3D = D_0095F7FD;
    D_00E2CF3E = D_0095F7FE;
    D_00E2CF4C = D_0095F800;
    D_00E2CF4E = D_0095F802;
    D_00E2CF50 = D_0095F808;
    D_00E2CF52 = D_0095F80A;
    D_00E2CF54 = D_0095F810;
    D_00E2CF56 = D_0095F812;
    D_00E2CF58 = D_0095F818;
    D_00E2CF5A = D_0095F81A;
    D_00E2CF40 = D_0095F804;
    D_00E2CF42 = D_0095F805;
    D_00E2CF60 = 64;
    D_00E2CF64 = 32;
    D_00E2CF6C = 0x3f7ae148;
    D_00E2CF70 = 0x3f7851ec;
    D_00E2CF5C = 0x3ee353f8;
    D_00E2CF38 = 19;
    D_00E2CF68 = 0;
    D_00E2CF7C = 1;
    D_00E2CFCC = D_0095F824;
    D_00E2CFCD = D_0095F825;
    D_00E2CFCE = D_0095F826;
    D_00E2CFDC = D_0095F828;
    D_00E2CFDE = D_0095F82A;
    D_00E2CFE0 = D_0095F830;
    D_00E2CFE2 = D_0095F832;
    D_00E2CFE4 = D_0095F838;
    D_00E2CFE6 = D_0095F83A;
    D_00E2CFE8 = D_0095F840;
    D_00E2CFEA = D_0095F842;
    D_00E2CFD0 = 0;
    D_00E2CFD2 = 0;
    D_00E2CFD4 = 0;
    D_00E2CFD8 = 0;
    D_00E2CFF0 = 16;
    D_00E2CFF4 = 96;
    D_00E2D004 = 0x41800000;
    D_00E2D008 = 0x42c00000;
    D_00E2CFFC = 0x3f70a3d7;
    D_00E2D000 = 0x3f400000;
    D_00E2CFC8 = 22;
    D_00E2CFF8 = 0;
    D_00E2D00C = 0;
    D_00E2CF9C = 25;
    D_00E2CF94 = D_00E2CF9C;
    D_00E2CFA0 = 30;
    D_00E2CF98 = D_00E2CFA0;
    D_00E2CFA2 = 209;
    D_00E2CF9E = D_00E2CFA2;
    D_00E2CFA8 = 5;
    D_00E2CF84 = 255;
    D_00E2CF85 = 20;
    D_00E2CF86 = 20;
    D_00E2CF80 = 24;
    func_007621CF(D_00DB20CB);
    func_00765069();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Sets up the models and the colours of the six racers of a chocobo race.
 * HOW: Gives each racer its number and its colour. Racer 1 gets a fixed grey when D_00DB20DA is set, racer 0 gets the
 *      colour D_00DB20D5 selects when D_00E62710 is set, and all others take theirs from D_0095F7B0. Then the second
 *      model of each racer is chosen, and all models of the table get their default values.
 * Entry: one value that is not used. Exit: nothing; D_00E62740, D_00E2CC10 and the model table are filled. */
/* @implements 0x007621CF ff7 func_007621CF */
void func_007621CF(int arg0)
{
    int local_24k;
    S_007621CF_m20 *local_20i;
    u32 local_1Cj;
    int local_18e;
    S_0040AA70_m8 *local_14b;
    float local_10;
    float local_Ci;
    float local_8h;
    int local_4i;

    local_14b = func_00675C8B();
    for (local_1Cj = 0; local_1Cj < 6; local_1Cj++) {
        D_00E62740[local_1Cj].f92 = local_1Cj;
        local_20i = (S_007621CF_m20 *)((int)D_00E62FD0 + local_1Cj * 60);
        local_20i->f0C = 640;
        if (D_00DB20DA && local_1Cj == 1) {
            local_8h = -0.390625f;
            local_Ci = -0.390625f;
            local_10 = -0.390625f;
            local_4i = 0x3f800000;
            func_006844B0((int)&local_10, local_20i->f34->fB4, (int)local_14b);
            *(u8 *)((char *)D_00E2CC10 + local_1Cj * 4 + 2) = 64;
            *(u8 *)((char *)D_00E2CC10 + local_1Cj * 4 + 1) = 64;
            *(u8 *)((char *)D_00E2CC10 + local_1Cj * 4) = 64;
        } else if (D_00E62710 && !local_1Cj) {
            local_24k = D_00DB20D5;
            ((RaceColour *)D_00E2CC10)[local_1Cj] = ((RaceColour *)D_0095F7C8)[local_24k];
            local_8h = (float)*(s8 *)((char *)D_0095F7C8 + local_24k * 4) / 256.0f;
            local_Ci = (float)*(s8 *)((char *)D_0095F7C8 + local_24k * 4 + 1) / 256.0f;
            local_10 = (float)*(s8 *)((char *)D_0095F7C8 + local_24k * 4 + 2) / 256.0f;
            local_4i = 0x3f800000;
            func_006844B0((int)&local_10, local_20i->f34->fB4, (int)local_14b);
        } else {
            ((RaceColour *)D_00E2CC10)[local_1Cj] = ((RaceColour *)D_0095F7B0)[local_1Cj];
            local_20i->f06 = D_0095F7B0[local_1Cj].f00;
            local_20i->f07 = D_0095F7B0[local_1Cj].f01;
            local_20i->f08 = D_0095F7B0[local_1Cj].f02;
            local_8h = (float)D_0095F7B0[local_1Cj].f00 / 256.0f;
            local_Ci = (float)D_0095F7B0[local_1Cj].f01 / 256.0f;
            local_10 = (float)D_0095F7B0[local_1Cj].f02 / 256.0f;
            local_4i = 0x3f800000;
            func_006844B0((int)&local_10, local_20i->f34->fB4, (int)local_14b);
        }
    }
    local_18e = 6;
    if (D_00E62710) {
        D_00E62740[0].f90 = D_00DB20CA + 6;
        local_20i = (S_007621CF_m20 *)((int)D_00E62FD0 + (D_00DB20CA + 6) * 60);
    } else {
        D_00E62740[0].f90 = 10;
        local_20i = (S_007621CF_m20 *)((int)D_00E62FD0 + 600);
    }
    local_20i->f0C = 640;
    if (D_00DB20DA) {
        D_00E62874 = 9;
        local_20i = (S_007621CF_m20 *)((int)D_00E62FD0 + 540);
    } else {
        D_00E62874 = 11;
        local_20i = (S_007621CF_m20 *)((int)D_00E62FD0 + 660);
    }
    local_20i->f0C = 640;
    for (local_1Cj = 12; local_1Cj < 16; local_1Cj++) {
        D_00E62740[local_1Cj - 10].f90 = local_1Cj;
        local_20i = (S_007621CF_m20 *)((int)D_00E62FD0 + local_1Cj * 60);
        local_20i->f0C = 640;
    }
    for (local_1Cj = 16; local_1Cj < D_00E62FD4; local_1Cj++) {
        local_20i = (S_007621CF_m20 *)((int)D_00E62FD0 + local_1Cj * 60);
        local_20i->f0C = 640;
    }
    for (local_1Cj = 0; local_1Cj < D_00E62FD4; local_1Cj++) {
        local_20i = (S_007621CF_m20 *)((int)D_00E62FD0 + local_1Cj * 60);
        local_20i->f09 = 192;
        local_20i->f0A = 0;
        local_20i->f0B = 128;
    }
}

/* @draft 0x00762571 ff7 func_00762571 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
u8 *func_00762571(int arg0)
{
    int local_314m;
    int local_310k[64];
    int local_210j[64];
    S_00428FFC_mC *local_110i;
    S_00428FFC_mC *local_10C;
    u8 *local_108e;
    int local_104c[64];
    int local_4i;

    local_108e = 0;
    if (!D_00963834) {
        local_110i = func_00620480((char *)arg0, "rb");
        if (!local_110i) {
            return 0;
        }
        local_4i = func_006204EF(local_110i);
        local_108e = (u8 *)func_0065F871(local_4i + 2, "C:\\FF7\\chocobo\\ch_init.cpp", 515);
        if (!local_108e) {
            return 0;
        }
        func_006205DE(local_110i, (int)local_108e, local_4i);
        local_108e[local_4i] = 0;
        func_0062049E(local_110i);
    } else {
        _splitpath(arg0, (int)&local_314m, (int)local_310k, (int)local_104c, (int)local_210j);
        strcat((char *)(int)local_104c, (char *)(int)local_210j);
        local_10C = func_006750F2((char *)(int)local_104c, 7);
        if (local_10C) {
            local_4i = func_00675A0A(local_10C, 7);
            local_108e = (u8 *)func_0065F871(local_4i + 2, "C:\\FF7\\chocobo\\ch_init.cpp", 533);
            if (!local_108e) {
                return 0;
            }
            func_00675A5E(local_10C, 7, (int)local_108e, local_4i);
            local_108e[local_4i] = 0;
        } else {
            return 0;
        }
    }
    return local_108e;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0076272E ff7 func_0076272E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0076272E(int arg0, int arg1)
{
    int local_120o;
    int unused_11Co;
    S_00428FFC_mC *local_118j;
    S_00428FFC_mC *local_114i;
    int local_110f;
    S_0076272E_m10C *local_10Cg;
    int local_108b[64];
    int local_8h;
    int local_4i;

    D_00E62714 = (P_00E62714 *)func_0065F871(85, "C:\\FF7\\chocobo\\ch_init.cpp", 749);
    if (!D_00E62714) {
    } else {
        D_00E62714->f04 = func_007684F0(arg0);
        D_00E62714->f38 = func_00767830(arg0);
        D_00E62714->f40 = func_00767810(arg0);
        D_00E62714->f44 = func_007643A0(arg0);
        if (!D_00E2CD34) {
            D_00E62714->f00 = 0x49d;
            D_00E62714->f3C = 15;
            D_00E62714->f0C = 0x1269;
            D_00E62714->f14 = 0x2e49;
            D_00E62714->f24 = 414;
            D_00E62714->f2C = 255;
            local_4i = 0;
            local_120o = 0x4a1;
            local_110f = 0x3c38;
        } else {
            D_00E62714->f00 = 945;
            D_00E62714->f3C = 19;
            D_00E62714->f0C = 0x103d;
            D_00E62714->f14 = 0x27a2;
            D_00E62714->f24 = 414;
            D_00E62714->f2C = 90;
            local_4i = 0x9e078;
            local_120o = 949;
            local_110f = 0x2f8a;
        }
        strcpy((char *)(int)local_108b, D_00E2CC28);
        strcat((char *)(int)local_108b, "chocobo.wat");
        if (!D_00963834) {
            local_118j = func_00620480((char *)(int)local_108b, "rb");
            func_006204C0(local_118j, local_4i, 0);
            func_006204C0(local_118j, 2, 1);
            local_10Cg = (S_0076272E_m10C *)func_0065F871(D_00E62714->f00 * 24, "C:\\FF7\\chocobo\\ch_init.cpp", 795);
            func_006205DE(local_118j, (int)local_10Cg, D_00E62714->f00 * 24);
            D_00E62714->f08 = local_10Cg;
            func_006204C0(local_118j, 6, 1);
            local_10Cg = (S_0076272E_m10C *)func_0065F871(D_00E62714->f00 * 8, "C:\\FF7\\chocobo\\ch_init.cpp", 801);
            func_006205DE(local_118j, (int)local_10Cg, D_00E62714->f00 * 8);
            D_00E62714->f34 = local_10Cg;
            local_10Cg = (S_0076272E_m10C *)func_0065F871(local_120o * 2, "C:\\FF7\\chocobo\\ch_init.cpp", 805);
            func_006204C0(local_118j, 12, 1);
            func_006205DE(local_118j, (int)local_10Cg, local_120o * 2);
            D_00E62714->f1C = local_10Cg;
            local_10Cg = (S_0076272E_m10C *)func_0065F871(local_110f * 4, "C:\\FF7\\chocobo\\ch_init.cpp", 810);
            func_006204C0(local_118j, 11, 1);
            func_006205DE(local_118j, (int)local_10Cg, local_110f * 4);
            D_00E62714->f20 = local_10Cg;
            local_10Cg = (S_0076272E_m10C *)func_0065F871(D_00E62714->f24 * 36, "C:\\FF7\\chocobo\\ch_init.cpp", 815);
            func_006204C0(local_118j, 9, 1);
            func_006205DE(local_118j, (int)local_10Cg, D_00E62714->f24 * 36);
            D_00E62714->f28 = local_10Cg;
            local_10Cg = (S_0076272E_m10C *)func_0065F871(D_00E62714->f14 * 28, "C:\\FF7\\chocobo\\ch_init.cpp", 820);
            func_006204C0(local_118j, 6, 1);
            func_006205DE(local_118j, (int)local_10Cg, D_00E62714->f14 * 28);
            D_00E62714->f18 = local_10Cg;
            local_10Cg = (S_0076272E_m10C *)func_0065F871(D_00E62714->f0C * 40, "C:\\FF7\\chocobo\\ch_init.cpp", 825);
            func_006204C0(local_118j, 6, 1);
            func_006205DE(local_118j, (int)local_10Cg, D_00E62714->f0C * 40);
            D_00E62714->f10 = local_10Cg;
            local_10Cg = (S_0076272E_m10C *)func_0065F871(D_00E62714->f2C * 40, "C:\\FF7\\chocobo\\ch_init.cpp", 830);
            func_006204C0(local_118j, 9, 1);
            func_006205DE(local_118j, (int)local_10Cg, D_00E62714->f2C * 40);
            D_00E62714->f30 = local_10Cg;
            func_0062049E(local_118j);
        } else {
            local_114i = func_006750F2("chocobo.wat", 7);
            if (local_114i) {
                local_8h = func_00675A0A(local_114i, 7);
                local_10Cg = (S_0076272E_m10C *)func_0065F871(local_8h + 2, "C:\\FF7\\chocobo\\ch_init.cpp", 841);
                func_00675A5E(local_114i, 7, (int)local_10Cg, local_8h);
                D_00E2D010 = local_10Cg;
                *(u8 *)((char *)local_10Cg + local_8h) = 0;
                local_10Cg = (S_0076272E_m10C *)((int)local_10Cg + local_4i + 2);
                D_00E62714->f08 = local_10Cg;
                local_10Cg = (S_0076272E_m10C *)((int)local_10Cg + D_00E62714->f00 * 24 + 6);
                D_00E62714->f34 = local_10Cg;
                local_10Cg = (S_0076272E_m10C *)((int)local_10Cg + D_00E62714->f00 * 8 + 12);
                D_00E62714->f1C = local_10Cg;
                local_10Cg = (S_0076272E_m10C *)((int)local_10Cg + local_120o * 2 + 11);
                D_00E62714->f20 = local_10Cg;
                local_10Cg = (S_0076272E_m10C *)((int)local_10Cg + local_110f * 4 + 9);
                D_00E62714->f28 = local_10Cg;
                local_10Cg = (S_0076272E_m10C *)((int)local_10Cg + D_00E62714->f24 * 36 + 6);
                D_00E62714->f18 = local_10Cg;
                local_10Cg = (S_0076272E_m10C *)((int)local_10Cg + D_00E62714->f14 * 28 + 6);
                D_00E62714->f10 = local_10Cg;
                local_10Cg = (S_0076272E_m10C *)((int)local_10Cg + D_00E62714->f0C * 40 + 9);
                D_00E62714->f30 = local_10Cg;
            }
        }
        func_00762E51();
        func_00763026();
        func_0076324F();
        D_00E62BE4 = D_00E62714->f08;
        D_00E2CD3C = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00762E51 ff7 func_00762E51 */
void func_00762E51(void)
{
    S_00762E51_m10 *local_10i;
    S_00762E51_mC *local_Cd;
    u16 local_8e;
    u8 local_4i;

    D_00E62714->f48 = func_0065F871(D_00E62714->f24 * 48 + 1, "C:\\FF7\\chocobo\\ch_init.cpp", 558);
    for (local_8e = 0; local_8e < D_00E62714->f24; local_8e++) {
        local_10i = (S_00762E51_m10 *)((int)D_00E62714->f48 + local_8e * 48);
        local_Cd = (S_00762E51_mC *)((int)D_00E62714->f28 + local_8e * 36);
        *(int *)((char *)local_10i + 36) = local_Cd->f18 | ~0xffffff;
        local_4i = local_10i->f24;
        local_10i->f24 = local_10i->f26;
        local_10i->f26 = local_4i;
        *(int *)((char *)local_10i + 40) = local_Cd->f1C | ~0xffffff;
        local_4i = local_10i->f28;
        local_10i->f28 = local_10i->f2A;
        local_10i->f2A = local_4i;
        *(int *)((char *)local_10i + 44) = local_Cd->f20 | ~0xffffff;
        local_4i = local_10i->f2C;
        local_10i->f2C = local_10i->f2E;
        local_10i->f2E = local_4i;
        local_10i->f00 = (float)local_Cd->f00;
        local_10i->f04 = (float)local_Cd->f02;
        local_10i->f08 = (float)local_Cd->f04;
        local_10i->f0C = (float)local_Cd->f08;
        local_10i->f10 = (float)local_Cd->f0A;
        local_10i->f14 = (float)local_Cd->f0C;
        local_10i->f18 = (float)local_Cd->f10;
        local_10i->f1C = (float)local_Cd->f12;
        local_10i->f20 = (float)local_Cd->f14;
    }
}

/* @draft 0x00763026 ff7 func_00763026 */
void func_00763026(void)
{
    int local_20k;
    S_00763026_m1C *local_1Cl;
    S_00763026_m18 *local_18g;
    u16 local_14e;
    u8 local_10c;
    int local_Ch;
    s16 local_8g[2];
    int local_4i;

    D_00E62714->f4C = func_0065F871(D_00E62714->f14 * 48 + 1, "C:\\FF7\\chocobo\\ch_init.cpp", 610);
    for (local_14e = 0; local_14e < D_00E62714->f14; local_14e++) {
        local_1Cl = (S_00763026_m1C *)((int)D_00E62714->f4C + local_14e * 48);
        local_18g = (S_00763026_m18 *)((int)D_00E62714->f18 + local_14e * 28);
        local_8g[0] = local_18g->f06;
        *(u8 *)((char *)local_8g + 2) = local_18g->f0E & 0xff;
        local_4i = *(int *)local_8g;
        local_20k = local_18g->f18;
        local_8g[0] = local_18g->f06;
        *(u8 *)((char *)local_8g + 2) = local_18g->f0E & 0xff;
        local_8g[0] = local_18g->f16;
        *(u8 *)((char *)local_8g + 2) = local_18g->f0E >> 8;
        local_Ch = *(int *)local_8g;
        *(int *)((char *)local_1Cl + 36) = local_20k | ~0xffffff;
        local_10c = local_1Cl->f24;
        local_1Cl->f24 = local_1Cl->f26;
        local_1Cl->f26 = local_10c;
        *(int *)((char *)local_1Cl + 40) = local_4i | ~0xffffff;
        local_10c = local_1Cl->f28;
        local_1Cl->f28 = local_1Cl->f2A;
        local_1Cl->f2A = local_10c;
        *(int *)((char *)local_1Cl + 44) = local_Ch | ~0xffffff;
        local_10c = local_1Cl->f2C;
        local_1Cl->f2C = local_1Cl->f2E;
        local_1Cl->f2E = local_10c;
        local_1Cl->f00 = (float)local_18g->f00;
        local_1Cl->f04 = (float)local_18g->f02;
        local_1Cl->f08 = (float)local_18g->f04;
        local_1Cl->f0C = (float)local_18g->f08;
        local_1Cl->f10 = (float)local_18g->f0A;
        local_1Cl->f14 = (float)local_18g->f0C;
        local_1Cl->f18 = (float)local_18g->f10;
        local_1Cl->f1C = (float)local_18g->f12;
        local_1Cl->f20 = (float)local_18g->f14;
    }
}

/* @draft 0x0076324F ff7 func_0076324F */
void func_0076324F(void)
{
    int local_24k;
    S_0076324F_m20 *local_20i;
    S_0076324F_m1C *local_1Cj;
    u16 local_18e;
    u8 local_14b;
    int local_10;
    int local_Ci;
    int local_8h[1];
    int local_4i;

    D_00E62714->f50 = func_0065F871(D_00E62714->f0C * 64 + 1, "C:\\FF7\\chocobo\\ch_init.cpp", 675);
    for (local_18e = 0; local_18e < D_00E62714->f0C; local_18e++) {
        local_20i = (S_0076324F_m20 *)((int)D_00E62714->f50 + local_18e * 64);
        local_1Cj = (S_0076324F_m1C *)((int)D_00E62714->f10 + local_18e * 40);
        local_24k = local_1Cj->f24;
        local_10 = local_1Cj->f20;
        *(u8 *)((char *)local_8h + 2) = local_1Cj->f0E >> 8;
        *(s16 *)local_8h = local_1Cj->f16;
        local_4i = local_8h[0];
        *(s16 *)local_8h = local_1Cj->f1E;
        *(u8 *)((char *)local_8h + 2) = *(u8 *)((char *)local_1Cj + 35);
        local_Ci = local_8h[0];
        *(int *)((char *)local_20i + 48) = local_24k | ~0xffffff;
        local_14b = local_20i->f30;
        local_20i->f30 = local_20i->f32;
        local_20i->f32 = local_14b;
        *(int *)((char *)local_20i + 52) = local_4i | ~0xffffff;
        local_14b = local_20i->f34;
        local_20i->f34 = local_20i->f36;
        local_20i->f36 = local_14b;
        *(int *)((char *)local_20i + 56) = local_Ci | ~0xffffff;
        local_14b = local_20i->f38;
        local_20i->f38 = local_20i->f3A;
        local_20i->f3A = local_14b;
        *(int *)((char *)local_20i + 60) = local_10 | ~0xffffff;
        local_14b = local_20i->f3C;
        local_20i->f3C = local_20i->f3E;
        local_20i->f3E = local_14b;
        local_20i->f00 = (float)local_1Cj->f00;
        local_20i->f04 = (float)local_1Cj->f02;
        local_20i->f08 = (float)local_1Cj->f04;
        local_20i->f0C = (float)local_1Cj->f08;
        local_20i->f10 = (float)local_1Cj->f0A;
        local_20i->f14 = (float)local_1Cj->f0C;
        local_20i->f18 = (float)local_1Cj->f10;
        local_20i->f1C = (float)local_1Cj->f12;
        local_20i->f20 = (float)local_1Cj->f14;
        local_20i->f24 = (float)local_1Cj->f18;
        local_20i->f28 = (float)local_1Cj->f1A;
        local_20i->f2C = (float)local_1Cj->f1C;
    }
}

/* @draft 0x007634C6 ff7 func_007634C6 */
void func_007634C6(void)
{
}
