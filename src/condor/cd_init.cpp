#include "game.h"

/* @draft 0x005F2B60 ff7 func_005F2B60 */
void func_005F2B60(void)
{
    int local_10i;
    int local_Cd;
    S_005F2B60_m8 *local_8e;
    s16 *local_4i;

    D_00C521B0 = 96;
    D_00C521B4 = 0;
    D_00CAE37C = 0;
    local_4i = (s16 *)&D_00CAE388[0].f00;
    for (local_10i = 0; local_10i < 70; local_10i++) {
        *local_4i = 0;
        local_4i += 60;
    }
    local_8e = (S_005F2B60_m8 *)&D_00C529E0[0].f00;
    for (local_Cd = 0; local_Cd < 8; local_Cd++) {
        local_8e->f08 = 255;
        local_8e->f09 = 0;
        *(int *)&local_8e += 16;
    }
    for (local_Cd = 0; local_Cd < 16; local_Cd++) {
        D_00C53350[local_Cd].f00 = 0;
    }
    D_00C51FC0 = 0;
    D_00C51FC1 = 0;
    D_00C51FC2 = 0;
    D_00C51FC4 = 0;
    D_00C51FC8 = 512;
    D_00C51FCA = 512;
    D_00C51FC6 = D_00C51FCA;
}

/* @draft 0x005F2C54 ff7 func_005F2C54 */
void func_005F2C54(void)
{
    int local_4i;

    D_00C51C00[0].f00 = (int)D_00C51DC0;
    D_00C51C00[0].f08 = 0;
    D_00C51C0C = D_00C51DC4;
    D_00C51C14 = 0;
    D_00C51C18 = D_00C51DC8;
    D_00C51C20 = 0;
    D_00C51C24 = D_00C51DCC;
    D_00C51C30 = D_00C51DD0;
    D_00C51C2C = 1;
    D_00C51C38 = 1;
    D_00C51C3C = D_00C51DD4;
    D_00C51C48 = D_00C51DD8;
    D_00C51C54 = D_00C51DDC;
    D_00C51C60 = D_00C51DE0;
    D_00C51C44 = 0;
    D_00C51C50 = 0;
    D_00C51C5C = 0;
    D_00C51C68 = 0;
    D_00C51C6C = D_00C51DE4;
    D_00C51C74 = 1;
    D_00C51C78 = D_00C51DE8;
    D_00C51C84 = D_00C51DB8;
    D_00C51C90 = D_00C51DBC;
    D_00C51C80 = 1;
    D_00C51C8C = 1;
    D_00C51C98 = 1;
    for (local_4i = 6; local_4i < 7; local_4i++) {
        D_00C51E30[local_4i].f30 = 0;
    }
    func_005F2D78();
}

/* @draft 0x005F2D78 ff7 func_005F2D78 */
void func_005F2D78(void)
{
    u16 local_8a;
    u16 local_4i;

    for (local_4i = 0; local_4i < 13; local_4i++) {
        D_00C51C00[local_4i].f04 = 0;
    }
    for (local_4i = 0; local_4i < 7; local_4i++) {
        if (D_00C51E30[local_4i].f30) {
            if (local_4i != 2 && local_4i != 3) {
                D_00C51E30[local_4i].f34 = 0;
            } else {
                D_00C51E30[local_4i].f34 = 1;
            }
            for (local_8a = 0; local_8a < 4; local_8a++) {
                *(int *)((char *)D_00C51E30 + local_4i * 56 + local_8a * 12 + 4) = 0;
            }
        }
    }
}

/* @draft 0x005F2E88 ff7 func_005F2E88 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005F2E88(S_00428FFC_mC *arg0)
{
    strcpy(D_00C51CA0, (char *)arg0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005F2EB6 ff7 func_005F2EB6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_005F42BB_m4 *func_005F2EB6(int arg0)
{
    int local_414l;
    int local_410j[64];
    int local_310i[64];
    S_00428FFC_mC *local_210h;
    S_00428FFC_mC *local_20Ch;
    S_005F42BB_m4 *local_208c;
    int local_204a[64];
    int local_104p[64];
    int local_4i;

    local_208c = 0;
    if (!D_008F7A40) {
        strcpy((char *)(int)local_104p, D_00C51CA0);
        strcat((char *)(int)local_104p, (char *)arg0);
        local_210h = func_00620480((char *)(int)local_104p, "rb");
        if (!local_210h) {
            return 0;
        }
        local_4i = func_006204EF(local_210h);
        local_208c = func_0065F871(local_4i + 2, "C:\\FF7\\condor\\cd_init.cpp", 204);
        if (!local_208c) {
            return 0;
        }
        func_006205DE(local_210h, (int)local_208c, local_4i);
        *(u8 *)((char *)local_208c + local_4i) = 0;
        func_0062049E(local_210h);
    } else {
        _splitpath(arg0, (int)&local_414l, (int)local_410j, (int)local_204a, (int)local_310i);
        strcat((char *)(int)local_204a, (char *)(int)local_310i);
        local_20Ch = func_006750F2((char *)(int)local_204a, 6);
        if (local_20Ch) {
            local_4i = func_00675A0A(local_20Ch, 6);
            local_208c = func_0065F871(local_4i + 2, "C:\\FF7\\condor\\cd_init.cpp", 221);
            if (!local_208c) {
                return 0;
            }
            func_00675A5E(local_20Ch, 6, (int)local_208c, local_4i);
            *(u8 *)((char *)local_208c + local_4i) = 0;
        } else {
            return 0;
        }
    }
    return local_208c;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005F30D0 ff7 func_005F30D0 */
void func_005F30D0(S_005F30D0_m24 *arg0, S_005F42BB_C *arg1)
{
    int unused_2Ch;
    int local_28i;
    S_005F30D0_m24 *local_24g;
    int local_20e;
    int unused_1Cp[4];
    S_005F42BB_C *local_Ch;
    S_005F30D0_m24 *local_8g;
    int unused_4m;

    D_00C521B0 = 96;
    D_00C521B4 = 408;
    local_Ch = arg1;
    local_20e = (int)arg1 + 0x9800;
    local_28i = (int)arg1 + 0xd000;
    local_24g = arg0;
    D_00C52154 = local_24g->f00 + local_24g->f01 * 256;
    local_24g += 4;
    local_8g = local_24g;
    func_005F42BB("data\\vert.bin", arg1);
}

/* @draft 0x005F314A ff7 func_005F314A */
int func_005F314A(int arg0)
{
    u16 local_8a;
    S_005F314A_m4 *local_4i;

    D_00C51DA8 = func_005F2EB6(arg0);
    if (!D_00C51DA8) {
        return 0;
    }
    local_4i = (S_005F314A_m4 *)D_00C51DA8;
    for (local_8a = 0; local_8a < 9; local_8a++) {
        *(s16 *)((char *)D_00C53C60 + (local_8a / 3) * 6 + (local_8a % 3) * 2) = *(s16 *)((char *)local_4i + local_8a * 2);
    }
    for (local_8a = 0; local_8a < 3; local_8a++) {
        D_00C53C72[local_8a] = *(int *)((char *)local_4i + local_8a * 4 + 20);
    }
    D_00C66958 = local_4i->f24;
    func_006614DC(D_00C66958);
    func_00663133((S_00663133_8 *)&D_00C53C60[0].f00);
    func_006631C7((S_00660E0B_8 *)&D_00C53C60[0].f00);
    D_00C521A8 = 70;
    D_00C521AA = 0;
    D_00C521AC = 0;
    D_00C662E8 = 0;
    D_00C662EC = 0;
    D_00C662F0 = 0;
    func_0066239E((P_00B3F1F0 *)&D_00C521A8, (S_00663133_8 *)D_00C52130);
    func_00663226((S_00660E0B_8 *)D_00C52130, (S_00663226_C *)&D_00C662E8);
    func_00661BF4((S_005D2B8F_C *)D_00C52130, (S_00660E0B_8 *)&D_00C53C60[0].f00);
    func_00663133((S_00663133_8 *)&D_00C53C60[0].f00);
    func_006631C7((S_00660E0B_8 *)&D_00C53C60[0].f00);
    return 1;
}

/* @draft 0x005F32E8 ff7 func_005F32E8 */
int func_005F32E8(int arg0)
{
    D_00C51DB4 = func_005F2EB6(arg0);
    if (!D_00C51DB4) {
        return 0;
    }
    func_005F30D0((S_005F30D0_m24 *)D_00C51DB4, (S_005F42BB_C *)D_00C53C98);
    return 1;
}

/* @draft 0x005F3324 ff7 func_005F3324 */
int func_005F3324(int arg0)
{
    D_00C51DA0 = func_005F2EB6(arg0);
    if (D_00C51DA0) {
        return 1;
    }
    return 0;
}

/* @draft 0x005F334C ff7 func_005F334C */
int func_005F334C(int arg0)
{
    D_00C51DB0 = func_005F2EB6(arg0);
    if (D_00C51DB0) {
        return 1;
    }
    return 0;
}

/* @draft 0x005F3374 ff7 func_005F3374 */
int func_005F3374(int arg0)
{
    D_00C51DAC = func_005F2EB6(arg0);
    if (D_00C51DAC) {
        return 1;
    }
    return 0;
}

/* @draft 0x005F339C ff7 func_005F339C */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_005F339C(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1)
{
    int local_CCd;
    u16 local_C8k;
    int local_C4k;
    int local_C0f[16];
    int local_80l[32];

    strcpy((char *)(int)local_80l, D_00C51CA0);
    strcat((char *)(int)local_80l, (char *)D_008F7644);
    arg1->f24 = (S_00428FFC_mC *)(int)local_80l;
    arg1->f00 |= 0x10;
    if (D_008F7A40) {
        arg1->f44 = 1;
        arg1->f48 = 6;
        arg1->f4C = 0;
    }
    arg1->f70 |= 0x400;
    if (D_00C51FE4 == 2) {
        arg1->f70 |= 0x40;
    } else {
        arg1->f70 |= 0x20;
    }
    for (local_C8k = 0; local_C8k < 8; local_C8k++) {
        sprintf((int)local_C0f, (int)"map%d.tim", local_C8k);
        D_00C51DEC[local_C8k].f00 = (int)func_00670A6F(1, 12, arg1, (char *)(int)local_C0f, arg0->f910);
        D_00C51DEC[local_C8k].f04 = 0;
    }
    if (D_00C51FE4 == 2) {
        arg1->f70 &= ~0x40;
    } else {
        arg1->f70 &= ~0x20;
    }
    arg1->f70 &= ~0x400;
    local_CCd = (int)"eft00.tim";
    D_00C51DC0 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
    if (!D_00C51DC0) {
        return 0;
    }
    if (D_00C51FE4 != 2) {
        local_CCd = (int)"emes00.tim";
        D_00C51DD4 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        if (!D_00C51DD4) {
            return 0;
        }
        local_CCd = (int)"emes01.tim";
        D_00C51DD8 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        if (!D_00C51DD8) {
            return 0;
        }
        local_CCd = (int)"eunit00.tim";
        D_00C51DC4 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        if (!D_00C51DC4) {
            return 0;
        }
        local_CCd = (int)"eunit01.tim";
        D_00C51DC8 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        if (!D_00C51DC8) {
            return 0;
        }
    } else {
        local_CCd = (int)"eunit00a.tim";
        D_00C51E30[0].f00 = (int)func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit00b.tim";
        D_00C51E30[0].f0C = (int)func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit00c.tim";
        D_00C51E30[0].f18 = (int)func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit00d.tim";
        D_00C51E30[0].f24 = (int)func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit01a.tim";
        D_00C51E68 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit01b.tim";
        D_00C51E74 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit01c.tim";
        D_00C51E80 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit01d.tim";
        D_00C51E8C = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"emes00a.tim";
        D_00C51F10 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"emes00b.tim";
        D_00C51F1C = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"emes00c.tim";
        D_00C51F28 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"emes00d.tim";
        D_00C51F34 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"emes01a.tim";
        D_00C51F48 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"emes01b.tim";
        D_00C51F54 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        D_00C51F60 = 0;
        D_00C51F6C = 0;
        D_00C51E30[0].f30 = 1;
        D_00C51E98 = 1;
        D_00C51F40 = 1;
        D_00C51F78 = 1;
    }
    local_CCd = (int)"mes02.tim";
    D_00C51DDC = func_00670A6F(0, 12, arg1, (char *)local_CCd, arg0->f910);
    if (!D_00C51DDC) {
        return 0;
    }
    local_CCd = (int)"emes08.tim";
    D_00C51DE0 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
    if (!D_00C51DE0) {
        return 0;
    }
    local_C4k = 0;
    func_00673D06(local_C4k, arg1);
    arg1->f24 = (S_00428FFC_mC *)(int)local_80l;
    arg1->f00 |= 0x10;
    if (D_00C51FE4 != 2) {
        local_CCd = (int)"eunit00.tim";
        D_00C51DCC = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        if (!D_00C51DCC) {
            return 0;
        }
    } else {
        local_CCd = (int)"eunit00a.tim";
        D_00C51EA0 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit00b.tim";
        D_00C51EAC = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit00c.tim";
        D_00C51EB8 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit00d.tim";
        D_00C51EC4 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        D_00C51ED0 = 1;
    }
    local_C4k = 0;
    func_00673D06(local_C4k, arg1);
    arg1->f24 = (S_00428FFC_mC *)(int)local_80l;
    arg1->f00 |= 0x10;
    if (D_00C51FE4 != 2) {
        local_CCd = (int)"eunit01.tim";
        D_00C51DD0 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        if (!D_00C51DD0) {
            return 0;
        }
    } else {
        local_CCd = (int)"eunit01a.tim";
        D_00C51ED8 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit01b.tim";
        D_00C51EE4 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit01c.tim";
        D_00C51EF0 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        local_CCd = (int)"eunit01d.tim";
        D_00C51EFC = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
        D_00C51F08 = 1;
    }
    local_C4k = 0;
    func_00673D06(local_C4k, arg1);
    arg1->f24 = (S_00428FFC_mC *)(int)local_80l;
    arg1->f00 |= 0x10;
    local_CCd = (int)"eft00.tim";
    D_00C51DE4 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
    if (!D_00C51DE4) {
        return 0;
    }
    local_C4k = 3;
    func_00673D06(local_C4k, arg1);
    arg1->f24 = (S_00428FFC_mC *)(int)local_80l;
    arg1->f00 |= 0x10;
    local_CCd = (int)"eft00.tim";
    D_00C51DE8 = func_00670A6F(1, 12, arg1, (char *)local_CCd, arg0->f910);
    if (!D_00C51DE8) {
        return 0;
    }
    local_C4k = 0;
    func_00673D06(local_C4k, arg1);
    D_00C51DB8 = func_00670A6F(1, 8, arg1, 0, arg0->f910);
    if (!D_00C51DB8) {
        return 0;
    }
    local_C4k = 1;
    func_00673D06(local_C4k, arg1);
    D_00C51DBC = func_00670A6F(1, 8, arg1, 0, arg0->f910);
    if (!D_00C51DBC) {
        return 0;
    }
    func_005F2C54();
    func_005F55E8(arg0);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005F3E24 ff7 func_005F3E24 */
void func_005F3E24(void)
{
    u16 local_8a;
    u16 local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        func_00670996((S_00428FFC_mC *)D_00C51DEC[local_4i].f00);
        D_00C51DEC[local_4i].f00 = 0;
    }
    if (D_00C51DA0) {
        func_0065F610((int)D_00C51DA0, "C:\\FF7\\condor\\cd_init.cpp", 0x450);
        D_00C51DA0 = 0;
    }
    if (D_00C51DB0) {
        func_0065F610((int)D_00C51DB0, "C:\\FF7\\condor\\cd_init.cpp", 0x455);
        D_00C51DB0 = 0;
    }
    if (D_00C51DAC) {
        func_0065F610((int)D_00C51DAC, "C:\\FF7\\condor\\cd_init.cpp", 0x45a);
        D_00C51DAC = 0;
    }
    if (D_00C51DB4) {
        func_0065F610((int)D_00C51DB4, "C:\\FF7\\condor\\cd_init.cpp", 0x45f);
        D_00C51DB4 = 0;
    }
    if (D_00C51DA8) {
        func_0065F610((int)D_00C51DA8, "C:\\FF7\\condor\\cd_init.cpp", 0x464);
        D_00C51DA8 = 0;
    }
    if (D_00C51DC0) {
        func_00670996(D_00C51DC0);
        D_00C51DC0 = 0;
    }
    if (D_00C51DC4) {
        func_00670996(D_00C51DC4);
        D_00C51DC4 = 0;
    }
    if (D_00C51DC8) {
        func_00670996(D_00C51DC8);
        D_00C51DC8 = 0;
    }
    if (D_00C51DCC) {
        func_00670996(D_00C51DCC);
        D_00C51DCC = 0;
    }
    if (D_00C51DD0) {
        func_00670996(D_00C51DD0);
        D_00C51DD0 = 0;
    }
    if (D_00C51DD4) {
        func_00670996(D_00C51DD4);
        D_00C51DD4 = 0;
    }
    if (D_00C51DD8) {
        func_00670996(D_00C51DD8);
        D_00C51DD8 = 0;
    }
    if (D_00C51DDC) {
        func_00670996(D_00C51DDC);
        D_00C51DDC = 0;
    }
    if (D_00C51DE0) {
        func_00670996(D_00C51DE0);
        D_00C51DE0 = 0;
    }
    if (D_00C51DE4) {
        func_00670996(D_00C51DE4);
        D_00C51DE4 = 0;
    }
    if (D_00C51DB8) {
        func_00670996(D_00C51DB8);
        D_00C51DB8 = 0;
    }
    if (D_00C51DBC) {
        func_00670996(D_00C51DBC);
        D_00C51DBC = 0;
    }
    if (D_00C51DE8) {
        func_00670996(D_00C51DE8);
        D_00C51DE8 = 0;
    }
    for (local_4i = 0; local_4i < 7; local_4i++) {
        if (D_00C51E30[local_4i].f30) {
            for (local_8a = 0; local_8a < 4; local_8a++) {
                if (*(int *)((char *)D_00C51E30 + local_4i * 56 + local_8a * 12)) {
                    func_00670996((S_00428FFC_mC *)*(int *)((char *)D_00C51E30 + local_4i * 56 + local_8a * 12));
                    *(int *)((char *)D_00C51E30 + local_4i * 56 + local_8a * 12) = 0;
                }
            }
        }
    }
}

/* @draft 0x005F41E3 ff7 func_005F41E3 */
int func_005F41E3(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1, int arg2, int arg3)
{
    int local_4i;

    D_00C64530 = 0;
    func_00661436(arg2, arg3);
    local_4i = (int)"data\\data.bin";
    if (!func_005F3324(local_4i)) {
        return 0;
    }
    local_4i = (int)"data\\camera.bin";
    if (!func_005F314A(local_4i)) {
        return 0;
    }
    local_4i = (int)"data\\id.bin";
    if (!func_005F32E8(local_4i)) {
        return 0;
    }
    func_00661426(1);
    if (D_00C51FE4 == 2) {
        local_4i = (int)"data\\ehelp1.tim";
    } else {
        local_4i = (int)"data\\ehelp.tim";
    }
    if (!func_005F334C(local_4i)) {
        return 0;
    }
    func_005F6FBC((int *)D_00C51DB0);
    if (!func_005F339C(arg0, arg1)) {
        return 0;
    }
    return 1;
}

/* @draft 0x005F42BB ff7 func_005F42BB */
int func_005F42BB(char *arg0, S_005F42BB_C *arg1)
{
    u16 local_8a;
    S_005F42BB_m4 *local_4i;

    D_00C51E2C = func_005F2EB6((int)arg0);
    if (D_00C51E2C) {
        local_4i = D_00C51E2C;
    }
    for (local_8a = 0; local_8a < D_00C52154; local_8a++) {
        *(Block8 *)((char *)arg1 + local_8a * 76) = *(Block8 *)((char *)local_4i + local_8a * 76);
        *(Block8 *)((char *)arg1 + local_8a * 76 + 8) = *(Block8 *)((char *)local_4i + local_8a * 76 + 8);
        *(Block8 *)((char *)arg1 + local_8a * 76 + 16) = *(Block8 *)((char *)local_4i + local_8a * 76 + 16);
        *(Block8 *)((char *)arg1 + local_8a * 76 + 24) = *(Block8 *)((char *)local_4i + local_8a * 76 + 24);
        *(Block8 *)((char *)arg1 + local_8a * 76 + 32) = *(Block8 *)((char *)local_4i + local_8a * 76 + 32);
        *(Block8 *)((char *)arg1 + local_8a * 76 + 40) = *(Block8 *)((char *)local_4i + local_8a * 76 + 40);
        *(Block8 *)((char *)arg1 + local_8a * 76 + 48) = *(Block8 *)((char *)local_4i + local_8a * 76 + 48);
        *(Block8 *)((char *)arg1 + local_8a * 76 + 56) = *(Block8 *)((char *)local_4i + local_8a * 76 + 56);
        arg1[local_8a].f40 = *(s16 *)((char *)local_4i + local_8a * 76 + 64);
        arg1[local_8a].f42 = *(s16 *)((char *)local_4i + local_8a * 76 + 66);
        arg1[local_8a].f44 = *(s16 *)((char *)local_4i + local_8a * 76 + 68);
        arg1[local_8a].f46 = *(s16 *)((char *)local_4i + local_8a * 76 + 70);
        arg1[local_8a].f48 = *(s16 *)((char *)local_4i + local_8a * 76 + 72);
        arg1[local_8a].f4A = *(s16 *)((char *)local_4i + local_8a * 76 + 74);
    }
    func_0065F610((int)D_00C51E2C, "C:\\FF7\\condor\\cd_init.cpp", 0x565);
    D_00C51E2C = 0;
    return 1;
}
