#include "game.h"

/* @draft 0x00429A30 ff7 func_00429A30 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00429A30(void)
{
    int local_4i;

    switch ((u32)D_0099F7B8) {
    case 0:
        memcpy((char *)&D_007B8298[0].f00, D_007B81F0, 162);
        memcpy((char *)&D_007B83B0[0].f00, D_007B8340, 108);
        memcpy((char *)&D_007B8458[0].f00, D_007B8420, 54);
        memcpy((char *)&D_007B84B8[0].f00, D_007B8490, 36);
        FUN_0041f9e0();
        D_0099F688 = func_00428A82();
        D_00BD27D8 = (int)D_00BE4660;
        D_00BE37D0 = 0;
        D_00BE3EF8 = D_00BE37D0;
        D_00BF762C = 512;
        func_0042A057();
        func_0042AB01();
        D_00BE40D8 = 0;
        D_00BE3F00 = D_00BE40D8;
        D_00BE3EFC = D_00BE3F00;
        func_00429FDA();
        func_0042A69D();
        func_00430A17();
        func_005BED02((int)func_005BCF0D);
        func_0042D778();
        D_0099F7B8 = 1;
        break;
    case 1:
        func_0042D778();
        D_0099F7B8 = 2;
        break;
    case 2:
        if (D_00CB1ED8) {
            return;
        }
        func_0042A021();
        D_0099F7B8 = 3;
    case 3:
        switch ((u32)D_00BEE4AC) {
        case 0:
            D_00BEE7A4 = 61;
            func_0042A0ED();
            func_0042D778();
            D_00BEE4AC = 1;
            break;
        case 1:
            func_0042D778();
            if (D_00BE36F0 == D_00BE449C && !D_00BE40E0) {
                func_0042A3CC();
                func_0042B842();
                D_00BEE4AC = 6;
            }
            break;
        case 6:
            func_0042D778();
            func_0042A540();
            for (local_4i = 4; local_4i < D_00BE3700 + 4; local_4i++) {
                D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 4;
            }
            D_00BEE4AC = 2;
            break;
        case 2:
            func_0042D778();
            if (D_00BE449C == 3 && !D_00BE40E0) {
                func_0042A62F();
                D_00BD2828[0].f3E = D_00BD2828[0].f3E | 4;
                D_00BD4352 = D_00BD4352 | 4;
                D_00BD5E3E = D_00BD5E3E | 4;
                D_00BEE4AC = 3;
            }
            break;
        case 3:
            func_0042D778();
            if (!D_00BEE7A4) {
                D_00BEE4AC = 4;
                D_0099E208 = 1;
                D_0099F7B8 = 0;
            }
            break;
        default:
            D_0099E208 = 1;
            D_0099F7B8 = 0;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00429CFA ff7 func_00429CFA */
void func_00429CFA(void)
{
    int local_4i;

    switch ((u32)D_0099F7BC) {
    case 0:
        D_00BEE4AC = 5;
        for (local_4i = 4; local_4i < 10; local_4i++) {
            D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 | 0x40;
            D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 & ~0x80;
        }
        func_006C4A1E();
        func_0042A7D9();
        D_0099C420[D_00BE40E8].f08 = 0xfffe;
        D_00BE37CC = 84;
        func_00430A17();
        D_00BE44B4 = 0;
        D_00BEE4A8 = D_00BE44B4;
        D_00BE3814 = D_00BEE4A8;
        D_0099F7C0 = 1;
        D_0099F7BC = 1;
    case 1:
        if (D_0099F7C0) {
            D_0099F7C0 = 1;
            if (!(D_00BE3C4C & 0x20) && (!(D_00BE3CC0 & 0x20) && (!(D_00BE3D34 & 0x20) && (!(D_00BE3DA8 & 0x20) && (!(D_00BE3E1C & 0x20) && !(D_00BE3E90 & 0x20)))))) {
                D_0099F7C0 = 0;
            }
            func_0042D778();
            break;
        }
        D_0099F7BC = 2;
    case 2:
        for (local_4i = 4; local_4i < 10; local_4i++) {
            func_0042C017(local_4i);
        }
        D_00BEE4AC = 7;
        D_0099F7BC = 3;
    case 3:
        switch ((u32)D_00BEE4AC) {
        case 7:
            D_00BEE7A4 = 30;
            func_0042A0ED();
            func_0042D778();
            D_00BEE4AC = 8;
            break;
        case 8:
            func_0042D778();
            if (D_00BE36F0 == D_00BE449C && !D_00BE40E0) {
                func_0042B842();
                D_00BEE4AC = 9;
            }
            break;
        case 9:
            func_0042D778();
            func_0042A540();
            for (local_4i = 4; local_4i < D_00BE3700 + 4; local_4i++) {
                D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 4;
            }
            D_00BEE4AC = 10;
            break;
        case 10:
            func_0042D778();
            if (!D_00BEE7A4) {
                D_00BEE4AC = 4;
                D_0099F7BC = 0;
                D_0099E208 = 1;
            }
            break;
        default:
            D_0099F7BC = 0;
            D_0099E208 = 1;
        }
    }
}

/* @draft 0x00429FDA ff7 func_00429FDA */
void func_00429FDA(void)
{
    S_0042E49E_m4 *local_4i;

    local_4i = func_00428D3E((int *)D_0099F688);
    func_006C4BC8(320, 240, D_00BF762C, D_00BE3EFC, D_00BE3F00, D_00BE40D8);
}

/* @draft 0x0042A021 ff7 func_0042A021 */
void func_0042A021(void)
{
    D_00BF761C = 4;
    func_006C49D1(D_00BF761C);
    func_006D18D6();
    func_006C6CB9(-1, -1, 0);
    D_00CB1ED8 = 2;
}

/* @draft 0x0042A057 ff7 func_0042A057 */
void func_0042A057(void)
{
    S_00428FFC_mC *local_D4n;
    int local_D0h[51];
    int local_4i;

    local_4i = D_00DAAB70;
    func_0042A7D9();
    func_005DFD78((int *)(int)local_D0h);
    func_00414E90((S_00428FFC_mC *)D_007B8528[D_00BEE790], 0, 0, (int *)&D_00992A6C, 0);
    func_005DFDC1((int *)(int)local_D0h);
    local_D4n = (S_00428FFC_mC *)D_00999E00;
    func_00428D67(0, local_D4n, (int *)D_0099F688);
}

/* @draft 0x0042A0DB ff7 func_0042A0DB */
int func_0042A0DB(int arg0)
{
    return D_00BE36F4[arg0] - 20;
}

/* @draft 0x0042A0ED ff7 func_0042A0ED */
void func_0042A0ED(void)
{
    int local_CCc;
    S_00673C7E_8 *local_C8m;
    int local_C4l;
    int local_C0k[17];
    S_00428FFC_mC *local_7Cc;
    S_005DFD30_8 *local_78m;
    int local_74l[29];

    local_78m = (S_005DFD30_8 *)(int)local_C0k;
    local_C8m = (S_00673C7E_8 *)(int)local_74l;
    func_005DFD30(local_78m);
    func_00673C7E(local_C8m);
    for (local_C4l = 0; local_C4l < D_00BE36F0; local_C4l++) {
        for (local_CCc = 4; local_CCc < 10; local_CCc++) {
            if (D_00BEC974[local_C4l] == D_00BD2828[local_CCc].fBA8) {
                D_00BD2828[local_CCc].fBA8 = 0;
            }
        }
        local_7Cc = (S_00428FFC_mC *)D_00BEC974[local_C4l];
        if (local_7Cc) {
            func_005E0170((int *)local_7Cc);
            D_00BEC974[local_C4l] = 0;
        }
        local_7Cc = func_005E17D8(0, func_0042A0DB(local_C4l), local_78m, local_C8m);
        if (local_7Cc) {
            D_00BEC974[local_C4l] = (int)local_7Cc;
        }
    }
    FUN_0042798E();
    func_0042A232();
}

/* @draft 0x0042A232 ff7 func_0042A232 */
void func_0042A232(void)
{
    func_0042C156(0);
    D_00BE449C = 1;
    if (D_00BE36F0 > 1) {
        FUN_0042798E();
        func_0042A25E();
    }
}

/* @draft 0x0042A25E ff7 func_0042A25E */
void func_0042A25E(void)
{
    func_0042C156(1);
    D_00BE449C = 2;
    if (D_00BE36F0 > 2) {
        FUN_0042798E();
        func_0042A28A();
    }
}

/* @draft 0x0042A28A ff7 func_0042A28A */
void func_0042A28A(void)
{
    func_0042C156(2);
    D_00BE449C = 3;
}

/* @draft 0x0042A2A0 ff7 func_0042A2A0 */
S_00428FFC_mC *func_0042A2A0(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3)
{
    int local_C8o;
    S_00673C7E_8 *local_C4o;
    int local_C0m[17];
    S_00428FFC_mC *local_7Cb;
    S_005DFD30_8 *local_78m;
    int local_74l[29];

    local_7Cb = 0;
    local_78m = (S_005DFD30_8 *)(int)local_C0m;
    local_C4o = (S_00673C7E_8 *)(int)local_74l;
    func_005DFD30(local_78m);
    func_00673C7E(local_C4o);
    local_78m->f10 = arg0;
    local_78m->f14 = arg1;
    if (D_00BEC968[arg2]) {
        func_005E0170((int *)D_00BEC968[arg2]);
        D_00BEC968[arg2] = 0;
        for (local_C8o = 0; local_C8o < 3; local_C8o++) {
            if (D_00BEC968[arg2] == D_00BD2828[local_C8o].fBA8) {
                D_00BD2828[local_C8o].fBA8 = 0;
            }
        }
    }
    local_7Cb = func_005E1A42(0, arg2, local_78m, local_C4o, arg3);
    if (local_7Cb) {
        D_00BEC968[arg2] = (int)local_7Cb;
    }
    return local_7Cb;
}

/* @draft 0x0042A3B1 ff7 func_0042A3B1 */
void func_0042A3B1(int arg0, int arg1, char *arg2)
{
    func_0042A2A0(arg0, 0, arg1, (S_00428FFC_mC *)arg2);
}

/* @draft 0x0042A3CC ff7 func_0042A3CC */
void func_0042A3CC(void)
{
    func_005BE17B();
    D_00BEC980 = 0;
    func_0042A3B1(1, 6, "FROG.DAT");
    FUN_0042798E();
    func_0042A3FB();
}

/* @draft 0x0042A3FB ff7 func_0042A3FB */
void func_0042A3FB(void)
{
    FUN_0042798E();
    func_0042A40A();
}

/* @draft 0x0042A40A ff7 func_0042A40A */
void func_0042A40A(void)
{
    int local_10i;
    S_00428FFC_mC *local_Cd;
    int local_8e;
    S_00428FFC_mC *local_4i;

    local_8e = 0;
    local_4i = (S_00428FFC_mC *)D_007B87B8[D_00BE44C0[local_8e].f00];
    func_0042A3B1(0, D_00BE44C0[local_8e].f02, (char *)local_4i);
    func_0042C18B(D_00BE44C0[0].f02);
    if (D_00BE44C4[0].f00 != 200) {
        FUN_0042798E();
        local_10i = 1;
        local_Cd = (S_00428FFC_mC *)D_007B87B8[D_00BE44C0[local_10i].f00];
        func_0042A3B1(0, D_00BE44C0[local_10i].f02, (char *)local_Cd);
        func_0042A4B2();
    } else {
        D_00BE449C = 3;
    }
}

/* @draft 0x0042A4B2 ff7 func_0042A4B2 */
void func_0042A4B2(void)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    func_0042C18B(D_00BE44C4[0].f02);
    if (D_00BE44C8 != 200) {
        FUN_0042798E();
        local_8a = 2;
        local_4i = (S_00428FFC_mC *)D_007B87B8[D_00BE44C0[local_8a].f00];
        func_0042A3B1(0, D_00BE44C0[local_8a].f02, (char *)local_4i);
        func_0042A524();
    } else {
        D_00BE449C = 3;
    }
}

/* @draft 0x0042A524 ff7 func_0042A524 */
void func_0042A524(void)
{
    func_0042C18B(D_00BE44CA);
    D_00BE449C = 3;
}

/* @draft 0x0042A540 ff7 func_0042A540 */
void func_0042A540(void)
{
    func_0042BE83();
    func_0042C9A4(4, 10);
    func_0042A55B();
}

/* @draft 0x0042A55B ff7 func_0042A55B */
void func_0042A55B(void)
{
    int local_14i;
    S_0042B5DA_m4 *local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    if (D_00999E10 & 2) {
    } else {
        local_4i = 4;
        for (local_8f = 5; local_8f < D_00BE3700 + 4; local_8f++) {
            for (local_Cf = 0; local_Cf < local_4i; local_Cf++) {
                local_14i = D_00BE3704[local_8f - 4].f00;
                if (D_00BEC968[local_14i]) {
                    local_10d = (S_0042B5DA_m4 *)*(int *)D_00BEC968[local_14i];
                    D_00BD2828[local_8f].fBA8 = D_00BEC968[local_14i];
                    RunActorScript(local_8f, (int)local_10d + 104, 0, 0);
                }
            }
            local_4i += 4;
        }
    }
}

/* @draft 0x0042A62F ff7 func_0042A62F */
void func_0042A62F(void)
{
    int local_4i;

    func_0042ADE3();
    func_0042C9A4(0, 3);
    func_0042C9A4(3, 3);
    if (D_00999E00 == 57) {
        for (local_4i = 0; local_4i < 10; local_4i++) {
            D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 | 0x10;
        }
    }
}

/* @draft 0x0042A69D ff7 func_0042A69D */
void func_0042A69D(void)
{
    int local_4i;

    D_00BEE4AC = 0;
    D_00BD279C = 0;
    D_00BE4498 = 0;
    D_00BE37D8 = 1;
    D_00BF7628 = 0;
    D_00BEC98C = 1;
    D_00BE40E8 = 0;
    D_00BEC994 = 0;
    D_00BEE494 = D_00BEC994;
    D_00BD2820 = 0;
    D_00BEE490 = 0;
    D_00BECDC0 = 0;
    D_00BE3800 = D_00BECDC0;
    D_00BEC99C = 0;
    D_00BE44B4 = 0;
    D_00BEE4A8 = D_00BE44B4;
    D_00BE3814 = D_00BEE4A8;
    D_00BD2818 = D_00BE3814;
    D_00BD2764 = 0;
    D_00BF7624 = 0;
    D_00BEE214 = 0;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_00BD2828[local_4i].f26 = 1;
    }
    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00BEC958[local_4i] = 0;
    }
    D_00BD2828[D_00BD2820].f22 = 0;
    D_00BEE7A0 = 14;
    D_0099C420[D_00BE40E8].f08 = 0xfffe;
    func_005BEE36();
    func_005BDEF5();
}

/* @draft 0x0042A7D9 ff7 func_0042A7D9 */
void func_0042A7D9(void)
{
    int local_4i;

    D_00BEE790 = D_00999E12;
    D_00BE37CC = D_00999E13;
    D_00BEE1D8 = 0;
    D_00BE36F0 = 0;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (func_0042AABA(local_4i) == -1) {
            D_00BE36F4[local_4i] = -1;
        } else {
            D_00BE36F4[local_4i] = D_00999DF8[local_4i] + 20;
        }
    }
    D_00BE3700 = 0;
    for (local_4i = 0; local_4i < 6; local_4i++) {
        if (D_00999E44[local_4i].f00 != -1) {
            D_00BE3700++;
        }
    }
    for (local_4i = 0; local_4i < 6; local_4i++) {
        D_00BE3704[local_4i].f00 = D_00999E44[local_4i].f00;
        D_00BE3704[local_4i].f02 = D_00999E44[local_4i].f02;
        D_00BE3704[local_4i].f04 = D_00999E44[local_4i].f04;
        D_00BE3704[local_4i].f06 = D_00999E44[local_4i].f06;
        D_00BE3704[local_4i].f08 = D_00999E44[local_4i].f0C;
    }
    if (D_00BE36F4[0] == -1) {
        for (local_4i = 0; local_4i < 6; local_4i++) {
            if (D_00BE3704[local_4i].f00 != -1) {
                D_00BE3704[local_4i].f00--;
            }
        }
    }
    if (D_00BE36F8 == -1) {
        for (local_4i = 0; local_4i < 6; local_4i++) {
            if (D_00BE3704[local_4i].f00 != -1 && D_00BE3704[local_4i].f00) {
                D_00BE3704[local_4i].f00--;
            }
        }
    }
    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00BE36F4[0] == -1) {
            D_00BE36F4[0] = D_00BE36F8;
            D_00BE36F8 = D_00BE36FC;
            D_00BE36FC = -1;
        }
    }
    for (local_4i = 0; local_4i < 2; local_4i++) {
        if (D_00BE36F8 == -1) {
            D_00BE36F8 = D_00BE36FC;
            D_00BE36FC = -1;
        }
    }
    for (local_4i = 0; local_4i < 6; local_4i++) {
        if (D_00BE3704[local_4i].f00 != -1) {
            D_00BE3704[local_4i].f00 += 3;
        }
    }
}

/* @draft 0x0042AABA ff7 func_0042AABA */
int func_0042AABA(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 6; local_4i++) {
        if (D_00999E44[local_4i].f00 == arg0) {
            D_00BE36F0++;
            return 0;
        }
    }
    return -1;
}

/* @draft 0x0042AB01 ff7 func_0042AB01 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0042AB01(void)
{
    int local_8a;
    S_0042E49E_m4 *local_4i;

    D_00BEE49C[0] = 0;
    D_00BEE49E = 16;
    memset(D_00BEE1E0, 0, 52);
    memset(D_00BE37E0, 0, 30);
    for (local_8a = 0; local_8a < 10; local_8a++) {
        D_00BE3836[local_8a].f04 = 0;
        D_00BE3836[local_8a].f02 = 0;
        D_00BE3836[local_8a].f00 = 0;
        D_00BE3836[local_8a].f0C = 0;
        D_00BE3836[local_8a].f0A = 0;
        D_00BE3836[local_8a].f08 = 0;
    }
    func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE3818);
    local_4i = func_00428D3E((int *)D_0099F688);
    switch (local_4i->f00) {
    case 2:
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE384C);
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE3880);
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE38B4);
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE38E8);
        D_00BE3910 = 0x30d4;
        break;
    case 0:
        for (local_8a = 0; local_8a < 10; local_8a++) {
            func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)(local_8a * 52 + (int)D_00BE3818));
        }
        D_00BE38AA = 0x7530;
        D_00BE38DE = 0x4e20;
        D_00BE3912 = 0x2710;
        D_00BE3946 = 0;
        D_00BE397A = 0xd8f0;
        D_00BE39AE = 0xb1e0;
        D_00BE39E2 = 0x8ad0;
        D_00BE39E2 = 0x63c0;
        break;
    case 4:
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE3950);
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE391C);
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE38E8);
    case 3:
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE384C);
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE3880);
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)D_00BE38B4);
    }
    for (local_8a = 0; local_8a < 10; local_8a++) {
        D_00BD2828[local_8a].f16A = 0;
        D_00BD2828[local_8a].f168 = 0;
        D_00BD2828[local_8a].f166 = 0;
        D_00BE3A70[local_8a].f34 = 0;
    }
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    D_00BF757C = 0;
    D_00BF757B = 31;
    if (D_00999E00 == 58) {
        func_005BDA3F();
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0042ADE3 ff7 func_0042ADE3 */
void func_0042ADE3(void)
{
    int local_Cb;
    int local_8;
    S_0042B5DA_m4 *local_4i;

    for (local_8 = 0; local_8 < 3; local_8++) {
        D_00BE3A70[local_8].f32 = local_8;
    }
    local_4i = (S_0042B5DA_m4 *)*D_00BEC980;
    for (local_Cb = 0; local_Cb < 74; local_Cb++) {
        *(int *)((char *)local_4i + local_Cb * 4 + 104) += *D_00BEC980;
    }
    for (local_Cb = 0; local_Cb < 8; local_Cb++) {
        *(int *)((char *)local_4i + local_Cb * 4 + 36) += *D_00BEC980;
    }
    D_00BE44BC = 0;
    for (local_8 = 0; local_8 < 3; local_8++) {
        if (D_00999EA4[local_8].f00 != -1) {
            D_00BE44BC++;
        }
    }
    for (local_8 = 0; local_8 < 3; local_8++) {
        if (D_00999EA4[local_8].f00 != -1) {
            local_4i = (S_0042B5DA_m4 *)*(int *)D_00BEC968[local_8];
            for (local_Cb = 0; local_Cb < 74; local_Cb++) {
                *(int *)((char *)local_4i + local_Cb * 4 + 104) += *(int *)D_00BEC968[local_8];
            }
            for (local_Cb = 0; local_Cb < 8; local_Cb++) {
                *(int *)((char *)local_4i + local_Cb * 4 + 36) += *(int *)D_00BEC968[local_8];
            }
            FUN_00427998(local_8);
        }
    }
    func_0042B5DA(0);
    func_0042B5DA(1);
    func_0042B5DA(2);
    func_004308EC(0, 0);
    func_004308EC(1, 16);
    func_004308EC(2, 17);
    switch (D_00BE44BC) {
    case 1:
        func_0042B41F();
        for (local_8 = 0; local_8 < 3; local_8++) {
            D_00BEE750[local_8].f00 = 0;
            D_00BEE750[local_8].f02 = *(s16 *)((char *)D_007B8298 + D_00BEE790 * 18 + local_8 * 6 + 2);
            D_00BEE750[local_8].f04 = *(s16 *)((char *)D_007B8298 + D_00BEE790 * 18 + local_8 * 6 + 4);
        }
        func_0042B4E9();
        break;
    case 2:
        local_Cb = 0;
        for (local_8 = 0; local_8 < 3; local_8++) {
            if (D_00999EA4[local_8].f00 != -1) {
                if (D_00999EA4[local_8].f06 & 1) {
                    if (!*(s16 *)((char *)D_007B84B8 + D_00BEE790 * 4 + local_Cb * 2)) {
                        *(s16 *)((char *)D_007B83B0 + D_00BEE790 * 12 + local_Cb * 6 + 4) += 516;
                    } else {
                        *(s16 *)((char *)D_007B83B0 + D_00BEE790 * 12 + local_Cb * 6 + 4) -= 516;
                    }
                }
                local_Cb++;
            }
        }
        local_Cb = 0;
        for (local_8 = 0; local_8 < 3; local_8++) {
            if (D_00999EA4[local_8].f00 != -1) {
                D_00BEE750[local_8].f00 = *(s16 *)((char *)D_007B83B0 + D_00BEE790 * 12 + local_Cb * 6);
                D_00BEE750[local_8].f02 = *(s16 *)((char *)D_007B83B0 + D_00BEE790 * 12 + local_Cb * 6 + 2);
                D_00BEE750[local_8].f04 = *(s16 *)((char *)D_007B83B0 + D_00BEE790 * 12 + local_Cb * 6 + 4);
                local_Cb++;
            }
        }
        local_Cb = 0;
        for (local_8 = 0; local_8 < 3; local_8++) {
            if (D_00999EA4[local_8].f00 != -1) {
                D_00BD2828[local_8].f18 = *(s16 *)((char *)D_007B84B8 + D_00BEE790 * 4 + local_Cb * 2);
                if (D_00BEE790 == 2) {
                    D_00BD2828[local_8].f160 = 0;
                } else {
                    D_00BD2828[local_8].f160 = *(s16 *)((char *)D_007B84B8 + D_00BEE790 * 4 + local_Cb * 2);
                }
                D_00BD2828[local_8].f162 = 0;
                D_00BD2828[local_8].f15E = 0;
                local_Cb++;
            }
        }
        break;
    default:
        func_0042B41F();
        for (local_8 = 0; local_8 < 3; local_8++) {
            D_00BEE750[local_8].f00 = *(s16 *)((char *)D_007B8298 + D_00BEE790 * 18 + local_8 * 6);
            D_00BEE750[local_8].f02 = *(s16 *)((char *)D_007B8298 + D_00BEE790 * 18 + local_8 * 6 + 2);
            D_00BEE750[local_8].f04 = *(s16 *)((char *)D_007B8298 + D_00BEE790 * 18 + local_8 * 6 + 4);
        }
        func_0042B4E9();
    }
    for (local_8 = 0; local_8 < 3; local_8++) {
        D_00BE44A8[local_8] = D_00999EA4[local_8].f01;
    }
    for (local_8 = 0; local_8 < 3; local_8++) {
        D_00BD2828[local_8].f166 = D_00BEE750[local_8].f00;
        D_00BD2828[local_8].f168 = D_00BEE750[local_8].f02;
        D_00BD2828[local_8].f16A = D_00BEE750[local_8].f04;
    }
}

/* @draft 0x0042B41F ff7 func_0042B41F */
void func_0042B41F(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00999EA4[local_4i].f06 & 1) {
            if (!*(s16 *)((char *)D_007B8458 + D_00BEE790 * 6 + local_4i * 2)) {
                *(s16 *)((char *)D_007B8298 + D_00BEE790 * 18 + local_4i * 6 + 4) += 516;
            } else {
                *(s16 *)((char *)D_007B8298 + D_00BEE790 * 18 + local_4i * 6 + 4) -= 516;
            }
        }
    }
}

/* @draft 0x0042B4E9 ff7 func_0042B4E9 */
void func_0042B4E9(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00BD2828[local_4i].f18 = *(s16 *)((char *)D_007B8458 + D_00BEE790 * 6 + local_4i * 2);
        if (D_00BEE790 == 2) {
            D_00BD2828[local_4i].f160 = 0;
        } else if (D_00DAAB70 == 982) {
            D_00BD2828[local_4i].f160 = 0;
            D_00BD2828[local_4i].f18 = 0;
        } else {
            D_00BD2828[local_4i].f160 = *(s16 *)((char *)D_007B8458 + D_00BEE790 * 6 + local_4i * 2);
        }
        D_00BD2828[local_4i].f162 = 0;
        D_00BD2828[local_4i].f15E = 0;
    }
}

/* @draft 0x0042B5DA ff7 func_0042B5DA */
void func_0042B5DA(s8 arg0)
{
    int local_Cb;
    int local_8;
    S_0042B5DA_m4 *local_4i;

    if (D_00999EA4[arg0].f00 != -1) {
        local_8 = D_00BE3A70[arg0].f32;
        func_004308F1(arg0, 0, 0);
        local_4i = (S_0042B5DA_m4 *)*(int *)D_00BEC968[local_8];
        D_00BD2828[arg0].f27 = local_4i->f02;
        D_00BD2828[arg0].f12 = local_4i->f04;
        D_00BD2828[arg0].f08 = local_4i->f06;
        D_00BD2828[arg0].f0A = local_4i->f08;
        D_00BD2828[arg0].f0C = local_4i->f0A;
        D_00BD2828[arg0].f00 = local_4i->f00;
        D_00BE3A70[arg0].f26 = local_4i->f0C;
        D_00BE3A70[arg0].f28 = local_4i->f0E;
        D_00BE3A70[arg0].f2A = local_4i->f10;
        D_00BE3A70[arg0].f2E = 0;
        D_00BE3A70[arg0].f30 = local_4i->f64;
        for (local_Cb = 0; local_Cb < 4; local_Cb++) {
            *(s16 *)((char *)D_00BE3A70 + arg0 * 116 + local_Cb * 2 + 4) = *(s16 *)((char *)local_4i + local_Cb * 2 + 68);
        }
        for (local_Cb = 0; local_Cb < 6; local_Cb++) {
            *(s16 *)((char *)D_00BE3A70 + arg0 * 116 + local_Cb * 2 + 14) = *(s16 *)((char *)local_4i + local_Cb * 2 + 76);
            *(s16 *)((char *)D_00BE3A70 + arg0 * 116 + local_Cb * 2 + 26) = *(s16 *)((char *)local_4i + local_Cb * 2 + 88);
        }
        if (D_00BD2828[arg0].f27 & 0x80) {
            func_00430A09(arg0 * 0x1aec + (int)D_00BD2968, (S_00430A09_C *)(arg0 * 64 + (int)D_00BD24E0));
            FUN_0041fa50(arg0 * 64 + (int)D_00BD2514, 0, arg0);
        }
        for (local_8 = 0; local_8 < 16; local_8++) {
            *(u8 *)((char *)D_00BD2828 + arg0 * 6892 + local_8 + 43) = *(u8 *)((char *)local_4i + local_8 + 18);
        }
    }
}

/* @draft 0x0042B842 ff7 func_0042B842 */
void func_0042B842(void)
{
    S_0042B5DA_m4 *local_Cb;
    int local_8;
    int local_4i;

    for (local_4i = 4; local_4i < D_00BE3700 + 4; local_4i++) {
        D_00BE3A70[local_4i].f32 = 0;
    }
    for (local_4i = 3; local_4i < D_00BE36F0 + 3; local_4i++) {
    }
    for (local_4i = 3; local_4i < D_00BE36F0 + 3; local_4i++) {
        local_Cb = (S_0042B5DA_m4 *)*(int *)D_00BEC968[local_4i];
        for (local_8 = 0; local_8 < 8; local_8++) {
            *(int *)((char *)local_Cb + local_8 * 4 + 36) += *(int *)D_00BEC968[local_4i];
        }
    }
    for (local_4i = 3; local_4i < D_00BE36F0 + 3; local_4i++) {
        local_Cb = (S_0042B5DA_m4 *)*(int *)D_00BEC968[local_4i];
        for (local_8 = 0; local_8 < 32; local_8++) {
            *(int *)((char *)local_Cb + local_8 * 4 + 104) += *(int *)D_00BEC968[local_4i];
        }
    }
    for (local_4i = 4; local_4i < D_00BE3700 + 4; local_4i++) {
        func_0042BB85(local_4i);
    }
    for (local_4i = 4; local_4i < D_00BE3700 + 4; local_4i++) {
        D_00BE44A8[local_4i] = D_00999EA4[local_4i].f01;
        D_00BEE750[local_4i].f00 = D_00BE3704[local_4i - 4].f02;
        D_00BEE750[local_4i].f02 = D_00BE3704[local_4i - 4].f04;
        D_00BEE750[local_4i].f04 = D_00BE3704[local_4i - 4].f06;
        D_00BD2828[local_4i].f162 = 0;
        D_00BD2828[local_4i].f15E = 0;
        switch (D_00BEE790) {
        case 1:
            D_00BD2828[local_4i].f18 = 0x800;
            D_00BD2828[local_4i].f160 = 0;
            break;
        case 3:
        case 5:
        case 6:
        case 7:
            if (D_00BEE750[local_4i].f04 < 0) {
                D_00BD2828[local_4i].f160 = 0;
                D_00BD2828[local_4i].f18 = 0;
            } else {
                D_00BD2828[local_4i].f160 = 0x800;
                D_00BD2828[local_4i].f18 = 0x800;
            }
            break;
        default:
            if (D_00BEE750[local_4i].f04 < 0) {
                D_00BD2828[local_4i].f160 = 0x800;
                D_00BD2828[local_4i].f18 = 0x800;
            } else {
                D_00BD2828[local_4i].f160 = 0;
                D_00BD2828[local_4i].f18 = 0;
            }
        }
    }
}

/* @draft 0x0042BB85 ff7 func_0042BB85 */
void func_0042BB85(s8 arg0)
{
    S_0042B5DA_m4 *local_Cb;
    int local_8;
    int local_4i;

    if (D_00BE3A70[arg0].f32 == 6) {
        local_4i = 6;
    } else {
        local_4i = D_00BE3704[arg0 - 4].f00;
    }
    func_004308F1(arg0, 0, 1);
    local_Cb = (S_0042B5DA_m4 *)*(int *)D_00BEC968[local_4i];
    D_00BD2828[arg0].f27 = local_Cb->f02;
    D_00BD2828[arg0].f12 = local_Cb->f04;
    D_00BD2828[arg0].f08 = local_Cb->f06;
    D_00BD2828[arg0].f0A = local_Cb->f08;
    D_00BD2828[arg0].f0C = local_Cb->f0A;
    D_00BD2828[arg0].f2A = 0;
    D_00BD2828[arg0].f29 = 0;
    D_00BD2828[arg0].f28 = 0;
    D_00BD2828[arg0].f00 = D_00BE36E8[local_4i].f00;
    if (local_Cb->f00) {
        D_00BD2828[arg0].f27 = D_00BD2828[arg0].f27 | 0x40;
    }
    D_00BE3A70[arg0].f26 = local_Cb->f0C;
    D_00BE3A70[arg0].f28 = local_Cb->f0E;
    D_00BE3A70[arg0].f2A = local_Cb->f0C - 900;
    D_00BE3A70[arg0].f2E = 0;
    D_00BE3A70[arg0].f30 = local_Cb->f64;
    for (local_8 = 0; local_8 < 4; local_8++) {
        *(s16 *)((char *)D_00BE3A70 + arg0 * 116 + local_8 * 2 + 4) = *(s16 *)((char *)local_Cb + local_8 * 2 + 68);
    }
    for (local_8 = 0; local_8 < 6; local_8++) {
        *(s16 *)((char *)D_00BE3A70 + arg0 * 116 + local_8 * 2 + 14) = *(s16 *)((char *)local_Cb + local_8 * 2 + 76);
        *(s16 *)((char *)D_00BE3A70 + arg0 * 116 + local_8 * 2 + 26) = *(s16 *)((char *)local_Cb + local_8 * 2 + 88);
    }
    D_00999EA4[arg0].f04 = D_00BD2828[arg0].f27 & 0x3f;
    if (D_00BD2828[arg0].f27 & 0x80) {
        func_00430A09(arg0 * 0x1aec + (int)D_00BD2968, (S_00430A09_C *)(arg0 * 64 + (int)D_00BD24E0));
        FUN_0041fa50(arg0 * 64 + (int)D_00BD2514, 0, arg0);
    }
    for (local_4i = 0; local_4i < 16; local_4i++) {
        *(u8 *)((char *)D_00BD2828 + arg0 * 6892 + local_4i + 43) = *(u8 *)((char *)local_Cb + local_4i + 18);
    }
}

/* @draft 0x0042BE83 ff7 func_0042BE83 */
void func_0042BE83(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < D_00BE36F0; local_4i++) {
        for (local_8a = 4; local_8a < 10; local_8a++) {
            if (D_00BD2828[local_8a].f00 == D_00BE36F4[local_4i]) {
                if (D_00999E00 == 78) {
                    func_004308EC(local_8a, local_4i + 19);
                } else {
                    func_004308EC(local_8a, local_4i + 18);
                }
                break;
            }
        }
    }
    D_00BD7902 = 576;
    if (D_00999E00 == 78) {
        D_00BD93EE = 0;
    } else {
        D_00BD93EE = 768;
    }
    D_00BDAEDA = 960;
    D_00BDC9C6 = 0x480;
    D_00BDE4B2 = 0x540;
    D_00BDFF9E = 0x600;
    D_00BE1A8A = 0x6c0;
    for (local_4i = 4; local_4i < 10; local_4i++) {
        func_00430A09(local_4i * 0x1aec + (int)D_00BD2968, (S_00430A09_C *)(local_4i * 0x1aec + (int)D_00BD3390));
        D_00BD2828[local_4i].f166 = D_00BEE750[local_4i].f00;
        D_00BD2828[local_4i].f168 = D_00BEE750[local_4i].f02;
        D_00BD2828[local_4i].f16A = D_00BEE750[local_4i].f04;
    }
}

/* @draft 0x0042C017 ff7 func_0042C017 */
void func_0042C017(s8 arg0)
{
    int local_4i;

    D_00BD2828[arg0].f166 = D_00BEE750[arg0].f00;
    D_00BD2828[arg0].f168 = D_00BEE750[arg0].f02;
    D_00BD2828[arg0].f16A = D_00BEE750[arg0].f04;
    D_00BD2828[arg0].f06 = 0x1000;
    D_00BE3A70[arg0].f3C = 0x1000;
    D_00BE3A70[arg0].f3A = 0x1000;
    D_00BE3A70[arg0].f38 = 0x1000;
    D_00BE3A70[arg0].f0C = 0;
    D_00BE3A70[arg0].f00 = 0;
    for (local_4i = 0; local_4i < D_00BD2828[arg0].f10; local_4i++) {
        *(s16 *)((char *)D_00BD2828 + arg0 * 6892 + local_4i * 52 + 412) = 0;
    }
}

/* @draft 0x0042C124 ff7 func_0042C124 */
void func_0042C124(int arg0)
{
    int local_Cb;
    P_00BF7F60 *local_8;
    int local_4i;

    local_4i = D_00992A68;
    local_8 = func_006C1B4E(arg0);
    local_Cb = local_8->f411 & 0xf;
}

/* WHAT IT DOES: Does nothing that can be seen.
 * HOW: Reads one global into a local that is not used and runs an empty loop. Each empty if (0) is a test
 *      the compiler left out: no code of it is left, only a gap in the order the registers are used.
 * Entry: a value that is not read. Exit: nothing. */
/* @implements 0x0042C156 ff7 func_0042C156 */
void func_0042C156(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = D_00992A64;
    if (0) {
        /* left out by the compiler */
    }
    for (local_8a = 4; local_8a < D_00BE3700 + 4; local_8a++) {
    }
}

/* @draft 0x0042C18B ff7 func_0042C18B */
void func_0042C18B(int arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    switch (arg0) {
    case 0:
        local_8e = 0;
        local_Cd = 0;
        local_10i = 0;
        break;
    case 1:
        local_8e = 16;
        local_Cd = 1;
        local_10i = 192;
        break;
    case 2:
        local_8e = 17;
        local_Cd = 2;
        local_10i = 384;
    }
    if (D_00999EA4[arg0].f00 != -1) {
        local_4i = D_00992A64;
        D_00BD2828[arg0].f16 = local_10i;
        func_00430A09(arg0 * 0x1aec + (int)D_00BD2968, (S_00430A09_C *)(arg0 * 0x1aec + (int)D_00BD3390));
    }
}

/* @draft 0x0042C247 ff7 func_0042C247 */
void func_0042C247(s16 arg0)
{
    D_00BD2828[arg0].f3F |= 8;
    D_00BD2506[arg0].f10 |= 8;
}

/* @draft 0x0042C28C ff7 func_0042C28C */
void func_0042C28C(s16 arg0)
{
    if (D_00BD2828[arg0].f3E & 2) {
        D_00BD2828[arg0].f3E = D_00BD2828[arg0].f3E & ~0x2;
        *D_00BF7698 = func_005BEC61((int)func_0042C5DD);
        D_00BE4520[*D_00BF7698].f04 = D_00BEE7A0;
        D_00BE4520[*D_00BF7698].f06 = arg0;
        D_00BD2828[arg0].f14 = 0;
        D_00BE4520[*D_00BF7698].f08 = D_00BD2828[arg0].f28 / D_00BEE7A0;
        D_00BE4520[*D_00BF7698].f0A = D_00BD2828[arg0].f29 / D_00BEE7A0;
        D_00BE4520[*D_00BF7698].f0C = D_00BD2828[arg0].f2A / D_00BEE7A0;
        D_00BE4520[*D_00BF7698].f0E = 0x1000 / D_00BEE7A0;
        func_0042C247(arg0);
    }
    if (D_00BD2828[arg0].f3E & 4) {
        D_00BD2828[arg0].f3E = D_00BD2828[arg0].f3E & ~0x4;
        *D_00BF7698 = func_005BEC61((int)func_0042C793);
        D_00BE4520[*D_00BF7698].f04 = D_00BEE7A0;
        D_00BE4520[*D_00BF7698].f06 = arg0;
        D_00BD2828[arg0].f14 = 0x1000;
        D_00BE4520[*D_00BF7698].f08 = D_00BD2828[arg0].f28 / D_00BEE7A0;
        D_00BE4520[*D_00BF7698].f0A = D_00BD2828[arg0].f29 / D_00BEE7A0;
        D_00BE4520[*D_00BF7698].f0C = D_00BD2828[arg0].f2A / D_00BEE7A0;
        D_00BE4520[*D_00BF7698].f0E = 0x1000 / D_00BEE7A0;
        if (arg0 == 3) {
            D_00BD2828[arg0].f25 = D_00BD2828[arg0].f25 & ~0x4;
            func_0042C247(arg0);
        }
        if (arg0 < 4) {
            D_00BD2828[arg0].f25 = D_00BD2828[arg0].f25 & ~0x4;
        } else if (D_00BE3704[arg0 - 4].f08 & 1) {
            D_00BD2828[arg0].f25 = D_00BD2828[arg0].f25 & ~0x4;
        }
        func_0042C247(arg0);
    }
}

/* @draft 0x0042C5DD ff7 func_0042C5DD */
void func_0042C5DD(void)
{
    *D_00BF76A0 = D_00BE4520[D_00BF7570].f06;
    if (!D_00BE4520[D_00BF7570].f04) {
        D_00BD2828[*D_00BF76A0].f14 = 0;
        D_00BD2828[*D_00BF76A0].f25 = D_00BD2828[*D_00BF76A0].f25 | 4;
        D_00BE4520[D_00BF7570].f00 = 0xffff;
        D_00BE3A70[*D_00BF76A0].f35 = 0;
    } else {
        D_00BD2828[*D_00BF76A0].f14 += D_00BE4520[D_00BF7570].f0E;
        D_00BD2828[*D_00BF76A0].f28 -= D_00BE4520[D_00BF7570].f08;
        D_00BD2828[*D_00BF76A0].f29 -= D_00BE4520[D_00BF7570].f0A;
        D_00BD2828[*D_00BF76A0].f2A -= D_00BE4520[D_00BF7570].f0C;
        D_00BE3A70[*D_00BF76A0].f35 = 1;
        D_00BE4520[D_00BF7570].f04--;
    }
}

/* @draft 0x0042C793 ff7 func_0042C793 */
void func_0042C793(void)
{
    int unused_4m;

    *D_00BF76A0 = D_00BE4520[D_00BF7570].f06;
    if (!D_00BE4520[D_00BF7570].f04) {
        D_00BD2828[*D_00BF76A0].f14 = 0;
        D_00BD2828[*D_00BF76A0].f3F = D_00BD2828[*D_00BF76A0].f3F & ~0x8;
        D_00BD2506[*D_00BF76A0].f10 = D_00BD2506[*D_00BF76A0].f10 & ~0x8;
        D_00BE4520[D_00BF7570].f00 = 0xffff;
        D_00BE3A70[*D_00BF76A0].f35 = 0;
        D_00BD2828[*D_00BF76A0].f3E = D_00BD2828[*D_00BF76A0].f3E | 0x20;
    } else {
        D_00BD2828[*D_00BF76A0].f14 -= D_00BE4520[D_00BF7570].f0E;
        D_00BD2828[*D_00BF76A0].f28 += D_00BE4520[D_00BF7570].f08;
        D_00BD2828[*D_00BF76A0].f29 += D_00BE4520[D_00BF7570].f0A;
        D_00BD2828[*D_00BF76A0].f2A += D_00BE4520[D_00BF7570].f0C;
        D_00BE3A70[*D_00BF76A0].f35 = 1;
        D_00BE4520[D_00BF7570].f04--;
    }
}

/* @draft 0x0042C9A4 ff7 func_0042C9A4 */
void func_0042C9A4(int arg0, int arg1)
{
    int local_4i;

    for (local_4i = arg0; local_4i < arg1; local_4i++) {
        D_00BD2828[local_4i].f24 = 31;
        D_00BD2828[local_4i].f14 = 0;
        D_00BD2828[local_4i].f28 = 0;
        D_00BD2828[local_4i].f29 = 0;
        D_00BD2828[local_4i].f2A = 0;
        D_00BD2828[local_4i].f25 = 128;
        if (local_4i >= 4) {
            if (!(D_00BE3704[local_4i - 4].f08 & 4)) {
                D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 & ~0x80;
            }
            if (!(D_00BE3704[local_4i - 4].f08 & 1)) {
                D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 | 4;
            }
        }
        D_00BD2828[local_4i].f3E = 0;
        D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 1;
        D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E & ~0x8;
        D_00BD2828[local_4i].f02 = 0;
        D_00BD2828[local_4i].f06 = 0x1000;
        D_00BE3A70[local_4i].f3C = 0x1000;
        D_00BE3A70[local_4i].f3A = 0x1000;
        D_00BE3A70[local_4i].f38 = 0x1000;
        D_00BD2828[local_4i].f26 = 1;
        D_00BE3A70[local_4i].f33 = 0;
    }
}

/* @draft 0x0042CB69 ff7 func_0042CB69 */
void func_0042CB69(void)
{
    int local_4i;

    if (D_0099F7AC) {
        func_00430CF3();
    }
    if (D_0099C420[D_00BE40E8].f00 != -1) {
        switch (D_0099C420[D_00BE40E8].f01) {
        case 5:
            D_00BD2828[D_0099C420[D_00BE40E8].f00].f3E = D_00BD2828[D_0099C420[D_00BE40E8].f00].f3E | 0x20;
            D_00BE3A70[D_0099C420[D_00BE40E8].f00].f00 = D_00999EA4[D_0099C420[D_00BE40E8].f00].f08;
            if (D_00BE3A70[D_0099C420[D_00BE40E8].f00].f00 != 16 && D_00BE3A70[D_0099C420[D_00BE40E8].f00].f00 != 32) {
                D_00BD2828[D_0099C420[D_00BE40E8].f00].f160 = D_00BD2828[D_0099C420[D_00BE40E8].f00].f18;
            }
            func_0042D778();
            D_00BE40E8++;
            break;
        case 0:
            func_005BED02((int)func_005BCCB2);
            func_0042D778();
            D_00BE40E8++;
            break;
        case 2:
            func_005BDF26(D_0099C420[D_00BE40E8].f06, D_0099C420[D_00BE40E8].f05, D_0099C420[D_00BE40E8].f03, D_0099C420[D_00BE40E8].f02);
            func_0042D778();
            D_00BE40E8++;
            break;
        case 4:
            if (D_00BE37D8) {
                D_00BE37D8 = 0;
                *D_00BF769C = D_0099C420[D_00BE40E8].f05 * 256;
                *D_00BF76A0 = D_00BD2828[D_0099C420[D_00BE40E8].f00].f06;
                local_4i = func_005BEBC0((int)func_005BD97F);
                if (*D_00BF769C < *D_00BF76A0) {
                    D_00BECDC8[local_4i].f02 = (*D_00BF76A0 - *D_00BF769C) / D_0099C420[D_00BE40E8].f06;
                } else {
                    D_00BECDC8[local_4i].f02 = (*D_00BF769C - *D_00BF76A0) / D_0099C420[D_00BE40E8].f06;
                }
                D_00BD2828[D_0099C420[D_00BE40E8].f00].f26 = 0;
                D_00BECDC8[local_4i].f06 = D_0099C420[D_00BE40E8].f00;
                D_00BECDC8[local_4i].f04 = D_0099C420[D_00BE40E8].f06;
                D_0099C420[D_00BE40E8].f08 = 0xffff;
            }
            func_0042D778();
            if (D_00BE37D8) {
                D_00BE40E8++;
            }
            break;
        case 3:
            if (D_00BE37D8) {
                D_00BE37D8 = 0;
                func_00430A17();
                D_00BD2820 = D_0099E248[D_0099C420[D_00BE40E8].f0A].f01;
                D_00BD2828[D_00BD2820].f26 = 1;
                func_0042D197();
                D_00BEE738 = 0;
                while (D_0099E248[D_0099C420[D_00BE40E8].f0A].f00 != -1) {
                    func_0042D33B();
                    D_0099C420[D_00BE40E8].f0A++;
                }
                D_00BEE744 = 1;
                func_0042D58B();
            }
            func_0042D778();
            if (D_00BE37D8) {
                D_00BE40E8++;
            }
            break;
        case 1:
            if (D_00BE37D8) {
                D_00BE37D8 = 0;
                func_00430A17();
                D_00BD2820 = D_0099C420[D_00BE40E8].f00;
                D_00BD2828[D_00BD2820].f3E = D_00BD2828[D_00BD2820].f3E | 1;
                D_00BD2828[D_00BD2820].f26 = 0;
                func_0042D197();
                D_00BEE738 = 0;
                while (D_0099E248[D_0099C420[D_00BE40E8].f0A].f00 != -1) {
                    D_00BEE218 = D_0099E248[D_0099C420[D_00BE40E8].f0A].f01;
                    func_0042D33B();
                    if (D_00BEE738 == 1) {
                        D_00BEE490 = D_0099E248[D_0099C420[D_00BE40E8].f0A].f00;
                        D_00BEC848 = D_00BEE490;
                        D_00BE40E4 = D_00BEC848;
                        if (D_0099E248[D_0099C420[D_00BE40E8].f0A].f02 == 9) {
                            D_00BEC848 = D_0099E248[D_0099C420[D_00BE40E8].f0A].f01;
                        }
                        D_00BE44CC = 0;
                    } else {
                        D_00BEE490 = 15;
                        D_00BE40E4 = D_00BEE490;
                        D_00BEC848 = 15;
                        D_00BE44CC = 1;
                    }
                    D_0099C420[D_00BE40E8].f0A++;
                }
                func_0042D58B();
            }
            D_00BEE744 = 0;
            func_0042D778();
            if (D_00BE37D8) {
                D_00BE40E8++;
            }
        }
    } else {
        func_0042D778();
        if (D_0099E85C) {
            D_00BE40E8 = 0;
            D_0099A1B0 = 1;
        }
    }
}

/* @draft 0x0042D197 ff7 func_0042D197 */
void func_0042D197(void)
{
    if (D_00BEE790 == 2 && D_00BD2820 < 4) {
        D_00BD2828[D_00BD2820].f18 = 0x800;
        D_00BD2828[D_00BD2820].f160 = D_00BD2828[D_00BD2820].f18;
    }
    if (D_00BEE790 == 1 && D_00BD2820 >= 4) {
        D_00BD2828[D_00BD2820].f18 = 0x800;
        D_00BD2828[D_00BD2820].f160 = D_00BD2828[D_00BD2820].f18;
    }
    D_00BD2828[D_00BD2820].f02 = D_0099C420[D_00BE40E8].f05;
    D_00BD2828[D_00BD2820].f22 = D_0099C420[D_00BE40E8].f02;
    D_00BD2828[D_00BD2820].f23 = D_0099C420[D_00BE40E8].f03;
    D_00BE3A70[D_00BD2820].f3E = D_0099C420[D_00BE40E8].f06;
    D_00BEE494 = 0;
    D_00BE3A20 = 0;
    func_0042D2E9();
}

/* @draft 0x0042D2E9 ff7 func_0042D2E9 */
void func_0042D2E9(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 78; local_4i++) {
        D_00BF7518[local_4i] = 255;
        D_00BEE220[local_4i].f00 = 0;
        D_00BEE220[local_4i].f02 = 0;
        D_00BEE220[local_4i].f04 = 0;
    }
}

/* @draft 0x0042D33B ff7 func_0042D33B */
void func_0042D33B(void)
{
    D_00BEE220[D_00BEE738].f00 = D_0099E248[D_0099C420[D_00BE40E8].f0A].f00;
    D_00BF7518[D_00BEE738] = D_00BEE220[D_00BEE738].f00;
    D_00BEE220[D_00BEE738].f02 = D_0099E248[D_0099C420[D_00BE40E8].f0A].f04;
    D_00BEE220[D_00BEE738].f04 = D_0099E248[D_0099C420[D_00BE40E8].f0A].f08;
    D_00BD2828[D_00BEE220[D_00BEE738].f00].f04 = D_0099E248[D_0099C420[D_00BE40E8].f0A].f02;
    D_00BE40F0[D_00BEE738].f00 = D_0099D0B8[D_0099E248[D_0099C420[D_00BE40E8].f0A].f03].f02;
    D_00BE40F0[D_00BEE738].f02 = D_0099D0B8[D_0099E248[D_0099C420[D_00BE40E8].f0A].f03].f04;
    D_00BE40F0[D_00BEE738].f08 = D_0099E248[D_0099C420[D_00BE40E8].f0A].f03;
    D_00BE40F0[D_00BEE738].f0A = D_0099C420[D_00BE40E8].f0A;
    if (D_0099E248[D_0099C420[D_00BE40E8].f0A].f03 == -1) {
        D_00BE40F0[D_00BEE738].f04 = 0xffff;
        D_00BE40F0[D_00BEE738].f06 = 0xffff;
    } else {
        D_00BE40F0[D_00BEE738].f04 = D_0099D0B8[D_0099E248[D_0099C420[D_00BE40E8].f0A].f03].f0A;
        D_00BE40F0[D_00BEE738].f06 = D_0099D0B8[D_0099E248[D_0099C420[D_00BE40E8].f0A].f03].f0C;
    }
    D_00BEE738++;
}

/* @draft 0x0042D58B ff7 func_0042D58B */
void func_0042D58B(void)
{
    int local_4i;

    D_00BE44A0 = 0;
    D_00BEE740 = D_00BE44A0;
    D_00BEC858 = D_00BEE740;
    D_00BEE1D0 = D_00BEC858;
    D_00BF7620 = D_00BEE1D0;
    D_00BEE73C = D_00BF7620;
    D_00BEE7A8 = D_00BEE73C;
    for (local_4i = 0; local_4i < D_00BEE738; local_4i++) {
        D_00BEE7A8 = 1 << D_00BEE220[local_4i].f00 | D_00BEE7A8;
        if (D_00BEE220[local_4i].f02 & 1) {
            D_00BEE73C = 1 << D_00BEE220[local_4i].f00 | D_00BEE73C;
        }
        if (D_00BEE220[local_4i].f02 & 2) {
            D_00BF7620 = 1 << D_00BEE220[local_4i].f00 | D_00BF7620;
        }
        if (D_00BEE220[local_4i].f02 & 4) {
            D_00BEE1D0 = 1 << D_00BEE220[local_4i].f00 | D_00BEE1D0;
        }
        if (D_00BEE220[local_4i].f02 & 8) {
            D_00BEC858 = 1 << D_00BEE220[local_4i].f00 | D_00BEC858;
        }
        if (D_00BEE220[local_4i].f02 & 0x10) {
            D_00BEE740 = 1 << D_00BEE220[local_4i].f00 | D_00BEE740;
        }
        if (D_00BEE220[local_4i].f02 & 0x20) {
            D_00BE44A0 = 1 << D_00BEE220[local_4i].f00 | D_00BE44A0;
        }
    }
}

/* @draft 0x0042D778 ff7 func_0042D778 */
void func_0042D778(void)
{
    int local_4i;

    FUN_0042798E();
    D_00BEC990 = (S_0044246C_m50 *)(D_00BE3EF8 ? -0x7fe7c000 : -0x7fe98000);
    func_0042D8DC(1);
    func_005BDFC2();
    func_0042D902();
    for (local_4i = 0; local_4i < 10; local_4i++) {
        if (!D_00BD2828[local_4i].f26) {
            D_00BE37D8 = 0;
            break;
        }
        if (!D_00BF756C) {
            D_00BE37D8 = 1;
        } else {
            D_00BE37D8 = 0;
        }
    }
    func_0043262F();
    func_0042D8DC(2);
    if (func_0066BE2F()) {
        func_006CD405(D_00BD27D8 + 0x40e4);
    }
    if (!D_00BD279C) {
        func_006636DB(1);
        D_00BD279C = 1;
    }
    if (D_00999F56 & 2) {
        func_006D196B(D_00BD27D8 + 0x40e4, 16, 16, D_00DB1EA4);
    }
    D_0099F798 = 0;
    FUN_0042798E();
    if (func_0066BE2F()) {
        D_0099F690 = func_006C49DE();
    }
    func_006614DC(D_00BF762C);
    D_00BEE794++;
    func_0042D8D2();
    func_0042E450();
    D_00BF7624 = D_00DB3524;
}

/* @draft 0x0042D8D2 ff7 func_0042D8D2 */
void func_0042D8D2(void)
{
    FUN_0042798E();
}

/* @draft 0x0042D8DC ff7 func_0042D8DC */
void func_0042D8DC(int arg0)
{
}

/* @draft 0x0042D8E1 ff7 func_0042D8E1 */
void func_0042D8E1(void)
{
    func_00430AEB((S_00660E0B_8 *)D_00BEE1E0, (S_00663133_8 *)D_00BE37E0, (P_009E5084 *)&D_00BE3808, (S_005C6827_10 *)&D_00BEC850);
}

/* @draft 0x0042D902 ff7 func_0042D902 */
void func_0042D902(void)
{
    func_0042E49E();
    if (D_00BEE7A4) {
        D_00BEE7A4--;
    }
    switch (D_00BEE4AC) {
    case 0:
    case 1:
    case 6:
        break;
    case 2:
        if (D_0099E85C) {
            func_0042E33A();
            func_005BF077();
        }
        func_0042F1F7();
        func_00429729(0);
        break;
    default:
        if (D_0099E85C) {
            func_0042E1E5();
            func_0042E33A();
            func_0042DA55(D_00BEE744);
            func_005BF077();
        }
        FUN_0042798E();
        func_0042DB42();
        func_00429729(0);
        func_0042DDD1();
    }
    FUN_0042798E();
    D_00BE3804 = D_00999F46;
    func_0042DB90();
    if (D_0099E85C) {
        func_005C1FE0(D_00BF7568, D_00BD2828[D_00BD2820].f22);
        if (func_0066BE2F()) {
            func_005C203E(D_00BF7568);
        }
    }
    func_0042DA75();
    func_00429743(0);
    func_00662E1F(0, 0, 0);
    if (D_0099E85C) {
        func_005BF132();
    }
    func_005BEF8F();
}

/* @draft 0x0042DA55 ff7 func_0042DA55 */
void func_0042DA55(int arg0)
{
    if (arg0) {
        func_00427B92(D_00BD2820);
        D_00BEE744 = 0;
    }
}

/* @draft 0x0042DA75 ff7 func_0042DA75 */
void func_0042DA75(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_00BE44A8[local_4i] = D_00999EA4[local_4i].f01;
        if (!(D_00BE3A70[local_4i].f0C & 8) && (D_00BD2828[local_4i].f02 != D_00BE44A8[local_4i] && D_00BD2828[local_4i].f26 == 1)) {
            D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 1;
            D_00BD2828[local_4i].f02 = D_00BE44A8[local_4i];
        }
    }
    D_00BE44AB = 0;
}

/* @draft 0x0042DB42 ff7 func_0042DB42 */
void func_0042DB42(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00BE3A70[local_4i].f0C & 1) {
            func_0042F1F7();
            func_0042F18F();
            return;
        }
    }
    func_0042F18F();
    func_0042F1F7();
}

/* @draft 0x0042DB90 ff7 func_0042DB90 */
void func_0042DB90(void)
{
    int local_4i;

    if (D_00BE44B4 != 100 && D_0099A070) {
        func_00430B85();
        D_00BEE4AC = 5;
        func_006C4A1E();
        D_00BE44B4 = 100;
        D_0099C420[D_00BE40E8].f08 = 0xfffd;
        func_00430A17();
        for (local_4i = 0; local_4i < 3; local_4i++) {
            D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 0x20;
            D_00BE3A70[local_4i].f00 = D_00999EA4[local_4i].f08;
        }
    }
    if (D_00BE3814 != 100 && D_00DAAB72 & 1) {
        D_00BEE4AC = 5;
        func_006C4A1E();
        D_00BE3814 = 100;
        D_0099C420[D_00BE40E8].f08 = 0xffff;
        func_00430A17();
    }
    if (!D_00BD2818 && D_0099A1B4) {
        func_00430BC1();
        D_00BD2818 = 1;
    }
    if (D_00BEE4A8 != 100 && D_00DAAB72 & 8) {
        for (local_4i = 0; local_4i < 3; local_4i++) {
            D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 1;
            D_00BD2828[local_4i].f02 = D_00999EA4[local_4i].f01;
            D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 0x20;
            D_00BE3A70[local_4i].f00 = D_00999EA4[local_4i].f08;
        }
        D_00BEE4A8 = 100;
        D_00BEE4AC = 5;
        func_006C4A1E();
        D_0099C420[D_00BE40E8].f08 = 0xffff;
        func_00430A17();
    }
}

/* @draft 0x0042DD95 ff7 func_0042DD95 */
s16 func_0042DD95(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 78; local_4i++) {
        if (arg0 == D_00BF7518[local_4i]) {
            return local_4i;
        }
    }
    return -1;
}

/* @draft 0x0042DDD1 ff7 func_0042DDD1 */
void func_0042DDD1(void)
{
    int local_Cb;
    int local_8;
    S_0042DDD1_m4 *local_4i;

    while ((local_8 = func_005BFA4C((int *)(int)&local_4i)) != 0) {
        switch (local_8) {
        case 4:
        case 5:
            D_00BEDA48 = 0;
            local_Cb = local_4i->f00;
            func_0042DFCA(local_Cb);
            D_00BD2828[local_Cb].f3E = D_00BD2828[local_Cb].f3E | 0x20;
            D_00BE3A70[local_Cb].f00 = D_00BEE220[func_0042DD95(local_Cb)].f04;
            break;
        case 9:
            D_00BEDA48 = 0;
            local_Cb = local_4i->f00;
            func_0042DFCA(local_Cb);
            break;
        case 10:
            D_00BEDA48 = 1;
            local_Cb = local_4i->f00;
            func_0042E029(local_Cb, local_4i->f10);
            D_00BD2828[local_Cb].f3E = D_00BD2828[local_Cb].f3E | 0x20;
            D_00BE3A70[local_Cb].f00 = D_00BEE220[func_0042DD95(local_Cb)].f04;
            D_00BEE494++;
            break;
        case 1:
            D_00BEE4B0 = local_4i->f04;
            D_00BEE4B2 = local_4i->f06;
            D_00BEE4B4 = local_4i->f08;
            D_00BEE1DC = local_4i->f10;
            func_005BEBC0((int)func_005C1AF1);
            D_00BEE498 = 0;
            break;
        case 2:
            D_00BEE498 = 255;
            break;
        case 6:
            local_Cb = local_4i->f00;
            func_00439032(local_Cb);
            D_00BD2828[local_Cb].f26 = 1;
            break;
        case 7:
            FUN_0042798E();
        }
    }
}

/* @draft 0x0042DFCA ff7 func_0042DFCA */
void func_0042DFCA(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = func_005BEBC0((int)func_00425F34);
    D_00BECDC8[local_4i].f04 = 0;
    D_00BECDC8[local_4i].f08 = arg0;
    local_8a = func_0042DD95(arg0);
    func_0042E0C6(local_8a, local_4i);
}

/* @draft 0x0042E029 ff7 func_0042E029 */
void func_0042E029(int arg0, int arg1)
{
    int local_4i;

    local_4i = func_005BEBC0((int)func_00425F34);
    D_00BECDC8[local_4i].f04 = 0;
    D_00BECDC8[local_4i].f08 = arg0;
    func_0042E0C6(arg1, local_4i);
    if (D_00BEE220[arg1].f02 & 4) {
        D_00BE3A70[arg0].f0C = D_00BE3A70[arg0].f0C | 0x10;
    } else {
        D_00BE3A70[arg0].f0C = D_00BE3A70[arg0].f0C & ~0x10;
    }
}

/* @draft 0x0042E0C6 ff7 func_0042E0C6 */
void func_0042E0C6(int arg0, int arg1)
{
    D_00BECDC8[arg1].f0A = D_00BE40F0[arg0].f00;
    D_00BECDC8[arg1].f0E = D_00BE40F0[arg0].f02;
    D_00BECDC8[arg1].f0C = D_00BD2820;
    D_00BECDC8[arg1].f10 = D_00BE40F0[arg0].f04;
    D_00BECDC8[arg1].f14 = D_00BE40F0[arg0].f06;
    D_00BECDC8[arg1].f06 = D_00BE40F0[arg0].f08;
    D_00BECDC8[arg1].f18 = D_00BE3A6C;
    D_00BECDC8[arg1].f19 = D_00BE40F0[arg0].f0A;
}

/* @draft 0x0042E189 ff7 func_0042E189 */
void func_0042E189(s8 arg0)
{
    D_00BD2828[arg0].f26 = 1;
    D_00BD2828[arg0].f25 = D_00BD2828[arg0].f25 & ~0x80;
    D_00BE3A70[arg0].f0C = D_00BE3A70[arg0].f0C & ~0x20;
}

/* @draft 0x0042E1E5 ff7 func_0042E1E5 */
void func_0042E1E5(void)
{
    int local_Cb;
    int local_8;
    S_0042B5DA_m4 *local_4i;

    for (local_8 = 0; local_8 < 3; local_8++) {
        if (D_00999EA4[local_8].f00 != -1) {
            func_0042E2A8(local_8);
            if (!(D_00BD2828[local_8].f25 & 2)) {
                local_Cb = D_00BE3A70[local_8].f32;
                if (D_00BEC968[local_Cb]) {
                    local_4i = (S_0042B5DA_m4 *)*(int *)D_00BEC968[local_Cb];
                    D_00BD2828[local_8].fBA8 = D_00BEC968[local_Cb];
                    RunActorScript(local_8, (int)local_4i + 104, 0, 0);
                }
            }
        }
    }
}

/* @draft 0x0042E2A8 ff7 func_0042E2A8 */
void func_0042E2A8(s16 arg0)
{
    func_0042C28C(arg0);
}

/* @draft 0x0042E2BA ff7 func_0042E2BA */
void func_0042E2BA(int arg0, int arg1, S_0042B5DA_m4 *arg2)
{
    if (D_00BE3A70[arg0].f32 == 6) {
        arg1 = 6;
    } else {
        arg1 = D_00BE3704[arg0 - 4].f00;
    }
    if (D_00BEC968[arg1]) {
        arg2 = (S_0042B5DA_m4 *)*(int *)D_00BEC968[arg1];
        D_00BD2828[arg0].fBA8 = D_00BEC968[arg1];
        RunActorScript(arg0, (int)arg2 + 104, 0, 0);
    }
}

/* @draft 0x0042E33A ff7 func_0042E33A */
void func_0042E33A(void)
{
    S_0042B5DA_m4 *local_Cb;
    int local_8;
    int local_4i;

    for (local_4i = 4; local_4i < D_00BE3700 + 4; local_4i++) {
        func_0042E2A8(local_4i);
        if (!(D_00BD2828[local_4i].f25 & 0x40) && !(D_00BD2828[local_4i].f25 & 2)) {
            func_0042E2BA(local_4i, local_8, local_Cb);
        }
    }
    for (local_4i = 4; local_4i < D_00BE3700 + 4; local_4i++) {
        if (!(D_00BD2828[local_4i].f25 & 0x40) && (!(D_00BD2828[local_4i].f25 & 2) && (D_00BD2828[local_4i].f3E & 1 && D_00BE3A70[local_4i].f0C & 4))) {
            func_0042E2BA(local_4i, local_8, local_Cb);
        }
    }
}

/* @draft 0x0042E450 ff7 func_0042E450 */
void func_0042E450(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_00BE44D0[local_4i].f00 = D_00BE44D0[local_4i].f04;
        D_00BE44D0[local_4i].f02 = D_00BE44D0[local_4i].f06;
    }
}

/* WHAT IT DOES: Draws the background model of the battle for one frame.
 * HOW: The kind of the background selects which parts are drawn and which of them move: some turn, some
 *      scroll and start again when they reach a limit. Flags leave groups of parts out.
 * Entry: nothing. Exit: nothing; the positions and angles of the moving parts are advanced unless the
 *      battle is paused. */
/* @implements 0x0042E49E ff7 func_0042E49E */
void func_0042E49E(void)
{
    int local_Cb;
    int local_8;
    S_0042E49E_m4 *local_4i;

    local_8 = func_00428D06((int *)D_0099F688);
    local_8++;
    if (!(D_00BEE214 & 8) && D_00999E00 == 58) {
        func_005BDBBF();
    }
    func_00662E1F(D_00BF7578, D_00BF7579, D_00BF757A);
    func_00662598((P_009E5084 *)&D_00BE3836[0].f00, (S_005D2B8F_C *)D_00BE3818);
    func_00430258((S_00660E0B_8 *)D_00BE3818);
    local_4i = func_00428D3E((int *)D_0099F688);
    switch ((u32)local_4i->f00) {
    case 0:
        if (!(D_00BEE214 & 2)) {
            func_0042EFF8();
            func_0042F11D(1, D_00BD27D8 + 112, 12, 0);
            func_0042F11D(5, D_00BD27D8 + 112, 12, 0);
            func_0042F11D(6, D_00BD27D8 + 112, 12, 0);
            func_0042F11D(7, D_00BD27D8 + 112, 12, 0);
            func_0042F11D(11, D_00BD27D8 + 112, 12, 0);
        }
        if (!(D_00BEE214 & 1)) {
            if (!(D_00BEE214 & 4)) {
                func_00662598((P_009E5084 *)D_00BE386A, (S_005D2B8F_C *)D_00BE384C);
                func_00430258((S_00660E0B_8 *)D_00BE384C);
                func_0042F11D(4, D_00BD27D8 + 0x40a4, 4, 0);
                func_0042F11D(3, D_00BD27D8 + 0x40a4, 4, 0);
                func_0042F11D(2, D_00BD27D8 + 0x40a4, 4, 0);
            }
            func_0042EF22(2, 1000, 0x7530, 0x9c40);
            func_0042EF22(3, 1000, 0x4e20, 0x7530);
            func_0042EF22(4, 1000, 0x2710, 0x4e20);
            func_0042EF22(5, 1000, 0, 0x2710);
            func_0042EF22(6, 1000, -0x2710, 0);
            func_0042EF22(7, 1000, -0x4e20, -0x2710);
            func_0042EF22(8, 1000, -0x7530, -0x4e20);
            func_0042EF22(9, 1000, -0x9c40, -0x7530);
        }
        break;
    case 3:
        if (!(D_00BEE214 & 2)) {
            func_0042F11D(1, D_00BD27D8 + 0x4070, 0, 0);
        }
        if (!(D_00BEE214 & 1)) {
            if (!(D_00BEE214 & 4)) {
                func_0042F11D(2, D_00BD27D8 + 0x40a4, 4, 0);
                func_0042F11D(3, D_00BD27D8 + 0x40a4, 4, 0);
                func_0042F11D(4, D_00BD27D8 + 0x40a4, 4, 0);
            }
            if (!D_00DB2454) {
                D_00BE386C++;
            }
            func_00662598((P_009E5084 *)D_00BE386A, (S_005D2B8F_C *)D_00BE384C);
            func_00430258((S_00660E0B_8 *)D_00BE384C);
            func_0042F11D(5, D_00BD27D8 + 112, 12, 0);
            if (!D_00DB2454) {
                D_00BE38A0 += 2;
            }
            func_00662598((P_009E5084 *)D_00BE389E, (S_005D2B8F_C *)D_00BE3880);
            func_00430258((S_00660E0B_8 *)D_00BE3880);
            func_0042F11D(6, D_00BD27D8 + 112, 12, 0);
            if (!D_00DB2454) {
                D_00BE38D4 += 4;
            }
            func_00662598((P_009E5084 *)D_00BE38D2, (S_005D2B8F_C *)D_00BE38B4);
            func_00430258((S_00660E0B_8 *)D_00BE38B4);
            func_0042F11D(7, D_00BD27D8 + 112, 12, 0);
        }
        break;
    case 1:
        if (!(D_00BEE214 & 2)) {
            func_0042F11D(1, D_00BD27D8 + 0x4070, 0, 0);
            for (local_Cb = 5; local_Cb < local_4i->f01; local_Cb++) {
                func_0042F11D(local_Cb, D_00BD27D8 + 0x4070, 0, 0);
            }
        }
        if (!(D_00BEE214 & 1)) {
            if (!(D_00BEE214 & 4)) {
                func_0042F11D(2, D_00BD27D8 + 0x40a4, 4, 0);
                func_0042F11D(3, D_00BD27D8 + 0x40a4, 4, 0);
                func_0042F11D(4, D_00BD27D8 + 0x40a4, 4, 0);
            }
            for (local_Cb = local_4i->f01; local_Cb < local_8; local_Cb++) {
                func_0042F11D(local_Cb, D_00BD27D8 + 112, 12, 0);
            }
        }
        break;
    case 2:
        if (!(D_00BEE214 & 1)) {
            func_0042F11D(1, D_00BD27D8 + 112, 12, 0);
            func_0042F11D(7, D_00BD27D8 + 112, 12, 0);
            func_00662598((P_009E5084 *)D_00BE386A, (S_005D2B8F_C *)D_00BE384C);
            func_00430258((S_00660E0B_8 *)D_00BE384C);
            func_0042F11D(2, D_00BD27D8 + 112, 12, 0);
            func_0042F11D(8, D_00BD27D8 + 112, 12, 0);
            func_00662598((P_009E5084 *)D_00BE389E, (S_005D2B8F_C *)D_00BE3880);
            func_00430258((S_00660E0B_8 *)D_00BE3880);
            if (D_00BE38A8 == -0x30d4) {
                D_00BE38A8 = 0;
            }
            if (!D_00DB2454) {
                D_00BE38A8 -= 100;
            }
            for (local_Cb = 3; local_Cb < 6; local_Cb++) {
                func_0042F11D(local_Cb, D_00BD27D8 + 112, 12, 0);
            }
            for (local_Cb = 9; local_Cb < 11; local_Cb++) {
                func_0042F11D(local_Cb, D_00BD27D8 + 112, 12, 0);
            }
            func_00662598((P_009E5084 *)D_00BE3906, (S_005D2B8F_C *)D_00BE38E8);
            func_00430258((S_00660E0B_8 *)D_00BE38E8);
            if (!D_00BE3910) {
                D_00BE3910 = 0x30d4;
            }
            if (!D_00DB2454) {
                D_00BE3910 -= 100;
            }
            for (local_Cb = 3; local_Cb < 6; local_Cb++) {
                func_0042F11D(local_Cb, D_00BD27D8 + 112, 12, 0);
            }
            for (local_Cb = 9; local_Cb < 11; local_Cb++) {
                func_0042F11D(local_Cb, D_00BD27D8 + 112, 12, 0);
            }
            func_00662598((P_009E5084 *)D_00BE38D2, (S_005D2B8F_C *)D_00BE38B4);
            func_00430258((S_00660E0B_8 *)D_00BE38B4);
            func_0042F11D(6, D_00BD27D8 + 112, 12, 0);
            if (!D_00DB2454) {
                func_0042F096(0);
                func_0042F096(1);
            }
        }
        break;
    case 4:
        if (!(D_00BEE214 & 2)) {
            func_0042F11D(1, D_00BD27D8 + 0x40a4, 3, 0);
            func_0042F11D(5, D_00BD27D8 + 0x40a4, 3, 0);
        }
        if (!(D_00BEE214 & 1)) {
            if (!(D_00BEE214 & 4)) {
                func_0042F11D(2, D_00BD27D8 + 0x40a4, 4, 0);
                func_00662598((P_009E5084 *)D_00BE3906, (S_005D2B8F_C *)D_00BE38E8);
                func_00430258((S_00660E0B_8 *)D_00BE38E8);
                func_0042F11D(3, D_00BD27D8 + 0x40a4, 4, 0);
                func_0042F11D(4, D_00BD27D8 + 0x40a4, 4, 0);
            }
            if (!D_00DB2454) {
                D_00BE386E += 8;
                D_00BE3874 = 0xf63c;
            }
            func_00662598((P_009E5084 *)D_00BE386A, (S_005D2B8F_C *)D_00BE384C);
            func_00430258((S_00660E0B_8 *)D_00BE384C);
            if (!D_00DB2454) {
                D_00BE38A2 += 6;
                D_00BE38A8 = 0xf63c;
            }
            func_00662598((P_009E5084 *)D_00BE389E, (S_005D2B8F_C *)D_00BE3880);
            func_00430258((S_00660E0B_8 *)D_00BE3880);
            if (!D_00DB2454) {
                D_00BE38D6 += 4;
                D_00BE38DC = 0xf63c;
            }
            func_00662598((P_009E5084 *)D_00BE38D2, (S_005D2B8F_C *)D_00BE38B4);
            func_00430258((S_00660E0B_8 *)D_00BE38B4);
            func_0042F11D(8, D_00BD27D8 + 0x4070, 0, 0);
        }
        break;
    case 5:
        if (!(D_00BEE214 & 2)) {
            func_0042F11D(1, D_00BD27D8 + 112, 12, 0);
            for (local_Cb = 5; local_Cb < local_4i->f01; local_Cb++) {
                func_0042F11D(local_Cb, D_00BD27D8 + 112, 12, 0);
            }
        }
        if (!(D_00BEE214 & 1)) {
            if (!(D_00BEE214 & 4)) {
                func_0042F11D(2, D_00BD27D8 + 0x40a4, 4, 0);
                func_0042F11D(3, D_00BD27D8 + 0x40a4, 4, 0);
                func_0042F11D(4, D_00BD27D8 + 0x40a4, 4, 0);
            }
            for (local_Cb = local_4i->f01; local_Cb < local_8; local_Cb++) {
                func_0042F11D(local_Cb, D_00BD27D8 + 112, 12, 0);
            }
        }
    }
}

/* @draft 0x0042EF22 ff7 func_0042EF22 */
void func_0042EF22(s8 arg0, s16 arg1, int arg2, int arg3)
{
    func_00662598((P_009E5084 *)(arg0 * 52 + (int)&D_00BE3836[0].f00), (S_005D2B8F_C *)(arg0 * 52 + (int)D_00BE3818));
    func_00430258((S_00660E0B_8 *)(arg0 * 52 + (int)D_00BE3818));
    if (D_00BE3836[arg0].f0C == arg3) {
        D_00BE3836[arg0].f0C = arg2;
    }
    if (!D_00DB2454) {
        D_00BE3836[arg0].f0C += arg1;
    }
    func_0042F11D(8, D_00BD27D8 + 112, 12, 0);
    func_0042F11D(9, D_00BD27D8 + 112, 12, 0);
    func_0042F11D(10, D_00BD27D8 + 112, 12, 0);
}

/* @draft 0x0042EFF8 ff7 func_0042EFF8 */
void func_0042EFF8(void)
{
    if (D_00DB2454) {
    } else {
        D_00BE3836[0].f0A = 0;
        if (!D_00BEE49C[0]) {
            D_00BE3836[0].f0A -= 40;
        }
        if (!D_00BEE49E) {
            D_00BE3836[0].f0A -= 80;
        }
        D_00BEE49C[0]--;
        D_00BEE49C[0] &= 3;
        D_00BEE49E--;
        D_00BEE49E &= 0x1f;
    }
}

/* @draft 0x0042F096 ff7 func_0042F096 */
void func_0042F096(int arg0)
{
    if (D_00BEE49C[arg0] < 16) {
        D_00BE3836[arg0].f0A -= 25;
    } else {
        D_00BE3836[arg0].f0A += 25;
    }
    D_00BEE49C[arg0]--;
    D_00BEE49C[arg0] &= 0x1f;
}

/* @draft 0x0042F11D ff7 func_0042F11D */
void func_0042F11D(int arg0, int arg1, int arg2, int arg3)
{
    int local_10i;
    S_00428FFC_mC *local_Cd;
    int local_8e[1];
    int local_4i;

    if (!D_007B81EC || !func_0066BE2F()) {
    } else if (D_0099F688) {
        local_Cd = (S_00428FFC_mC *)*(int *)D_0099F688;
        if (local_Cd) {
            local_4i = func_004292B3(D_00BF757C);
            local_10i = func_00660ADA();
            local_8e[0] = local_10i;
            *(u8 *)((char *)local_8e + 3) = local_4i;
            func_005E351B(local_8e[0], arg0, (S_005E351B_10 *)local_Cd);
        }
    }
}

/* @draft 0x0042F18F ff7 func_0042F18F */
void func_0042F18F(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (!(D_00BD2828[local_4i].f25 & 2)) {
            func_005B9E32(local_4i);
            func_0042976D(1, 0, local_4i);
        } else {
            func_0042976D(0, 0, local_4i);
        }
    }
}

/* @draft 0x0042F1F7 ff7 func_0042F1F7 */
void func_0042F1F7(void)
{
    int local_4i;

    for (local_4i = 4; local_4i < D_00BE3700 + 4; local_4i++) {
        if (D_00BD2828[local_4i].f25 & 0x80) {
            if (!(D_00BD2828[local_4i].f25 & 2)) {
                func_005B9E32(local_4i);
                func_0042976D(1, 1, local_4i);
            } else {
                func_0042976D(0, 1, local_4i);
            }
        } else {
            func_0042976D(0, 1, local_4i);
        }
    }
}

/* @draft 0x0042F297 ff7 func_0042F297 */
void func_0042F297(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i->fA78 & 1) {
        D_0099F7C4 = 1;
    } else {
        D_0099F7C4 = 0;
    }
    D_0099F7C8 = 0;
}

/* @draft 0x0042F2D7 ff7 func_0042F2D7 */
void func_0042F2D7(S_0042F2D7_8 *arg0, S_0042F2D7_C *arg1)
{
    if (arg1->f0B == 255) {
        if (D_0099F7C4 && D_0099F7C8 == 2) {
            arg0->f03 = 255;
        } else {
            arg0->f03 = 96;
        }
    } else if (D_0099F7C4 && D_0099F7C8 == 2) {
        arg0->f03 = arg1->f0B;
    } else {
        arg0->f03 = arg1->f0B * 96 / 255;
    }
    D_0099F7C8++;
}

/* @draft 0x0042F358 ff7 func_0042F358 */
void func_0042F358(int arg0)
{
    int local_24Co;
    int local_248l;
    int local_244l[16];
    float local_204m[2];
    float local_1FCh;
    int local_1F8e;
    int local_1F4e;
    int local_1F0f;
    int unused_1ECe;
    int local_1E8b;
    int local_1E4c;
    int local_1E0c;
    int unused_1DC;
    int local_1D8;
    int local_1D4d;
    int local_1D0d;
    int unused_1CCg;
    float local_1C8a;
    int local_1C4a;
    float local_1C0a;
    int unused_1BCh;
    float local_1B8b;
    int local_1B4b;
    float local_1B0c;
    S_00428FFC_mC *local_1ACf;
    S_00428FFC_mC *local_1A8b;
    int local_1A4p[16];
    int local_164f;
    int local_160g;
    int local_15Cj;
    int unused_158o;
    int local_154h;
    int local_150h;
    int local_14Ck;
    int unused_148o;
    int local_144e;
    int local_140e;
    int local_13Ch;
    int unused_138a[5];
    int local_124f;
    int local_120g[16];
    S_00428FFC_mC *local_E0j;
    int local_DCm;
    float local_D8g;
    float local_D4g;
    int unused_D0c[2];
    int local_C8g[4];
    int local_B8h;
    int local_B4i;
    S_0042E49E_m4 *local_B0i;
    float local_ACl;
    float local_A8i;
    S_0042F358_mA4 *local_A4f;
    int local_A0f;
    S_00442369_m2C *local_9Co;
    S_00663133_8 *local_98l;
    S_0042F358_m94 *local_94m;
    int local_90m[17];
    int local_4Ca;
    S_0042F358_m48 *local_48n;
    int local_44n;
    int local_40l;
    int local_3Co;
    int local_38k;
    int local_34l;
    S_00428FFC_mC *local_30m;
    S_0040AA70_m8 *local_2Cp;
    int local_28m[8];
    int local_8i;
    int local_4i;

    local_A0f = D_008F42B0;
    local_9Co = D_008F42B4;
    if (!func_0066BE2F()) {
    } else {
        *D_00BF76A4 = 0;
        if (D_00BE3A70[arg0].f0C & 0x20) {
            *D_00BF7698 = D_00BE3A70[arg0].f38 * D_00BD2828[arg0].f06 >> 12;
            *D_00BF769C = D_00BE3A70[arg0].f3A * D_00BD2828[arg0].f06 >> 12;
            *D_00BF76A0 = D_00BE3A70[arg0].f3C * D_00BD2828[arg0].f06 >> 12;
        } else {
            *D_00BF76A0 = D_00BD2828[arg0].f06;
            *D_00BF769C = *D_00BF76A0;
            *D_00BF7698 = *D_00BF769C;
        }
        local_40l = *D_00BF7698;
        local_44n = *D_00BF769C;
        local_4Ca = *D_00BF76A0;
        func_00662E1F(D_00BD2828[arg0].f28, D_00BD2828[arg0].f29, D_00BD2828[arg0].f2A);
        local_48n = (S_0042F358_m48 *)(int)local_90m;
        local_34l = 0;
        local_94m = 0;
        local_30m = 0;
        local_2Cp = func_00675C8B();
        if (D_00BD2828[arg0].f00 == 33) {
            local_38k = 1;
        } else {
            local_38k = 0;
        }
        if (D_00BD2828[arg0].f00 == 158) {
            local_8i = 1;
        } else {
            local_8i = 0;
        }
        if (D_00BD2828[arg0].f00 == 101) {
            local_3Co = 1;
        } else {
            local_3Co = 0;
        }
        local_30m = (S_00428FFC_mC *)D_00BD2828[arg0].fBA8;
        if (local_30m) {
            func_0068B6D5(0, (S_0043033C_m14 *)local_48n);
            local_248l = func_00660ADA();
            local_48n->f08 = local_248l;
            local_4i = func_004292B3(D_00BD2828[arg0].f14);
            *(u8 *)((char *)local_48n + 11) = local_4i;
            if (local_8i) {
                D_00BD2828[arg0].f3F |= 8;
            }
            if (D_00BD2828[arg0].f3F & 8) {
                if (local_48n->f08 & 0xffffff) {
                    if (arg0 == 3) {
                        local_48n->f00 = 9;
                    } else {
                        local_48n->f00 = 11;
                    }
                } else if (arg0 == 3) {
                    local_48n->f00 = 10;
                } else {
                    local_48n->f00 = 12;
                }
                local_34l = 1;
            } else if (local_48n->f08 & 0xffffff) {
                if (arg0 == 3) {
                    local_48n->f00 = 9;
                } else if (local_38k) {
                    local_48n->f00 = 9;
                } else {
                    local_48n->f00 = 11;
                }
            } else if (arg0 == 3) {
                local_48n->f00 = 10;
            } else if (local_38k) {
                local_48n->f00 = 10;
            } else {
                local_48n->f00 = 12;
            }
            if (D_00BE3A70[arg0].f37) {
                if (*(s16 *)((char *)D_00BE3A70 + arg0 * 116 + 46)) {
                    local_48n->f02 = 2;
                    local_A8i = (float)(D_00BE3A70[arg0].f2E & 0xff);
                    local_ACl = (float)(D_00BE3A70[arg0].f2E >> 8);
                    local_48n->f24 = local_A8i * 0.00390625f;
                    local_48n->f28 = local_ACl * 0.00390625f;
                } else {
                    local_48n->f02 = 1;
                }
            }
            local_94m = (S_0042F358_m94 *)*(int *)((char *)local_30m + 4);
            local_94m->f04 = 0;
            func_00684603(local_48n, (S_00428FFC_mC *)local_94m);
            local_A4f = (S_0042F358_mA4 *)((int)local_30m + 32);
            local_A4f->f1C = (float)local_40l / 4096.0f;
            local_A4f->f20 = (float)local_44n / 4096.0f;
            local_A4f->f24 = (float)local_4Ca / 4096.0f;
            local_A4f->f10 = (float)D_00BD2828[arg0].f15E * 0.087890625f;
            local_A4f->f14 = (float)D_00BD2828[arg0].f160 * 0.087890625f;
            local_A4f->f18 = (float)D_00BD2828[arg0].f162 * 0.087890625f;
            local_A4f->f04 = (float)D_00BD2828[arg0].f166;
            local_A4f->f08 = (float)D_00BD2828[arg0].f168;
            local_A4f->f0C = (float)D_00BD2828[arg0].f16A;
            local_A4f->f6C = arg0 * 0x1aec + (int)&D_00BD2828[0].fBAC;
            local_A4f->f70 = arg0 * 0x1aec + (int)D_00BD366C;
            if (D_00BD2828[arg0].f1AC8) {
                local_94m->fA4 = arg0 * 0x1aec + (int)&D_00BD2828[0].f1AC8;
            } else {
                local_94m->fA4 = 0;
            }
            local_B0i = func_00428D3E((int *)D_0099F688);
            if (local_B0i->f00 == 2) {
                if (arg0 < 3) {
                    local_98l = (S_00663133_8 *)D_00BE3818;
                } else {
                    local_98l = (S_00663133_8 *)D_00BE384C;
                }
            } else if (arg0 == 3) {
                local_98l = (S_00663133_8 *)D_00BEE1E0;
            } else {
                local_98l = (S_00663133_8 *)D_00BE3818;
            }
            if (D_00BE3A70[arg0].f0C & 1) {
                func_00429328(D_00BD2828[arg0].f1AE4, D_00BD2828[arg0].f1AE8, (S_00663133_8 *)(int)local_28m);
                local_98l = (S_00663133_8 *)(int)local_28m;
            }
            func_006612A9(local_98l, (S_006612A9_C *)(arg0 * 0x1aec + (int)D_00BD362C));
            func_0067C291(arg0 * 0x1aec + (int)D_00BD362C, local_2Cp);
            func_005E0CAC(D_00BD2828[arg0].f1AC4, D_00BD2828[arg0].fBA4, D_00BD2828[arg0].fBA0, local_30m);
            *(Block116 *)((char *)D_00ADEC70 + arg0 * 116) = *(Block116 *)((char *)local_30m + 32);
            func_0067B2FB((S_0067B2FB_8 *)(arg0 * 0x1aec + (int)D_00BD366C));
            func_0066C6AB((int)local_94m + 100, arg0 * 0x1aec + (int)D_00BD362C, arg0 * 0x1aec + (int)D_00BD366C);
            func_00663133(local_98l);
            func_006631C7((S_00660E0B_8 *)local_98l);
            func_005B9AA0(arg0);
            if ((D_00DB23FA & 0x300) == 256) {
                local_B4i = arg0;
                if (local_B4i < 3) {
                    D_00BF759E[local_B4i].f12 = D_00BD2828[local_B4i].f170;
                    D_00BF759E[local_B4i].f08 = D_00BD2828[local_B4i].f166;
                    D_00BF759E[local_B4i].f0A = 0xfe0c;
                    D_00BF759E[local_B4i].f0C = D_00BD2828[local_B4i].f16A;
                    D_00BF759E[local_B4i].f00 = D_00BD2828[local_B4i].f15E;
                    D_00BF759E[local_B4i].f02 = D_00BD2828[local_B4i].f160;
                    D_00BF759E[local_B4i].f04 = D_00BD2828[local_B4i].f162;
                    func_00662598((P_009E5084 *)(local_B4i * 52 + (int)&D_00BF759E[0].f00), (S_005D2B8F_C *)(local_B4i * 52 + (int)D_00BF7580));
                    func_00430258((S_00660E0B_8 *)(local_B4i * 52 + (int)D_00BF7580));
                }
            }
            local_B8h = D_00BD2828[arg0].f2B;
            local_DCm = (int)&D_00BD2828[0].fBAC + arg0 * 0x1aec + local_B8h * 12;
            if (func_0067C53D((S_00428FFC_mC *)(arg0 * 0x1aec + (int)D_00BD362C), local_DCm, (S_0067B097_8 *)(int)local_C8g, (S_0067B097_C *)(int)&local_D8g)) {
                D_00BE44D0[arg0].f04 = (int)local_D8g;
                D_00BE44D0[arg0].f06 = (int)local_D4g;
            } else {
                D_00BE44D0[arg0].f04 = 0xffff;
                D_00BE44D0[arg0].f06 = 0xffff;
            }
        }
        if (!(D_00BD2828[arg0].f25 & 4) && (!(D_00BD2828[arg0].f25 & 0x10) && (local_30m && !local_3Co))) {
            if (!(D_00999F46 & 1 << arg0)) {
                func_00662E1F(D_00BD2828[arg0].f28 / 4, D_00BD2828[arg0].f28 / 4, D_00BD2828[arg0].f28 / 4);
            } else {
                func_00662E1F(0, 0, 0);
            }
            if (local_94m) {
                *(Block64 *)&local_1F8e = *(Block64 *)((char *)local_94m + 100);
                func_0067B511((float)D_00BD2828[arg0].f160 * 0.087890625f, (S_005EF440_m4 *)(int)&local_164f);
                local_1F8e = local_164f;
                local_1F4e = local_160g;
                local_1F0f = local_15Cj;
                local_1E8b = local_154h;
                local_1E4c = local_150h;
                local_1E0c = local_14Ck;
                local_1D8 = local_144e;
                local_1D4d = local_140e;
                local_1D0d = local_13Ch;
                local_1A8b = (S_00428FFC_mC *)*(int *)D_0099F688;
                if (func_005E3502((S_00428FFC_mC *)*(int *)local_1A8b)) {
                    local_124f = -0x3ee00000;
                } else {
                    local_124f = -0x3f800000;
                }
                if (D_00BD2828[arg0].f0C == -1) {
                    local_1C8a = 0.0f;
                    local_1C4a = local_124f;
                    local_1C0a = 0.0f;
                } else {
                    local_1B8b = 0.0f;
                    local_1B4b = 0;
                    local_1B0c = (float)D_00BD2828[arg0].f0C;
                    func_0066C948((int)&local_164f, (int)&local_1B8b, (int)local_204m);
                    local_1C8a += local_204m[0];
                    local_1C4a = local_124f;
                    local_1C0a += local_1FCh;
                }
                local_1B8b = (float)D_00BD2828[arg0].f08 / 4096.0f;
                local_1B4b = 0x3f800000;
                local_1B0c = (float)D_00BD2828[arg0].f0A / 4096.0f;
                local_1B8b = (float)local_40l / 4096.0f * local_1B8b;
                local_1B0c = (float)local_4Ca / 4096.0f * local_1B0c;
                *(Block64 *)local_244l = *(Block64 *)&local_1F8e;
                func_0067B39E((S_0067B39E_8 *)(int)&local_1B8b, (S_005EF440_m4 *)(int)local_1A4p);
                func_0066C6AB((int)local_1A4p, (int)local_244l, (int)&local_1F8e);
                func_0066C3F4((int)&local_1F8e, arg0 * 0x1aec + (int)D_00BD362C, (int)local_120g);
                local_1ACf = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 4);
                local_E0j = (S_00428FFC_mC *)*(int *)((char *)local_1ACf + 4);
                func_0068B6D5(16, (S_0043033C_m14 *)local_48n);
                local_48n->f01 = 1;
                local_24Co = func_00660ADA();
                local_48n->f08 = local_24Co;
                local_4i = func_004292B3(D_00BD2828[arg0].f14);
                *(u8 *)((char *)local_48n + 11) = local_4i;
                local_48n->f0C = (int)func_0042F297;
                local_48n->f10 = (int)func_0042F2D7;
                local_E0j->f94 = 1;
                local_E0j->f9C = local_48n;
                func_006741A6((int)local_120g, (int *)local_1ACf, local_2Cp);
                if (!local_2Cp->f928) {
                } else {
                    func_0068BDEF(local_48n, local_E0j);
                }
                func_0068B135(local_1ACf, local_2Cp);
            }
        }
        if (!(D_00BD2828[arg0].f25 & 4)) {
            if (local_34l) {
                func_006607EE(1, local_2Cp);
                func_006668CF(1, local_2Cp);
                if (local_8i) {
                    func_0066070A(14, 1, local_2Cp);
                    func_00684356((S_00684356_8 *)local_94m, local_2Cp);
                    func_0066070A(14, 0, local_2Cp);
                } else {
                    func_00684356((S_00684356_8 *)local_94m, local_2Cp);
                }
                func_00666903(local_2Cp);
            } else {
                func_00684356((S_00684356_8 *)local_94m, local_2Cp);
            }
        }
    }
}

/* @draft 0x004301D6 ff7 func_004301D6 */
void func_004301D6(int arg0)
{
    int local_8a;
    S_004301D6_m4 *local_4i;

    D_0099F7A8 = D_008F42AC;
    for (local_8a = 0; local_8a < D_00BD2828[arg0].f10; local_8a++) {
        local_4i = (S_004301D6_m4 *)((int)D_00BD299C + arg0 * 0x1aec + local_8a * 52);
        *D_0099F7A8 = (int)local_4i->f30;
        *(Block30 *)((char *)D_0099F7A8 + 4) = *(Block30 *)*D_0099F7A8;
    }
}

/* @draft 0x00430258 ff7 func_00430258 */
void func_00430258(S_00660E0B_8 *arg0)
{
    int local_4i;

    D_0099F7A8 = D_008F42AC;
    *D_0099F7A8 = (int)arg0->f30;
    *(Block30 *)((char *)D_0099F7A8 + 4) = *(Block30 *)*D_0099F7A8;
    func_00661BF4((S_005D2B8F_C *)((int)D_0099F7A8 + 4), arg0);
    func_00663133((S_00663133_8 *)((int)D_0099F7A8 + 4));
    func_006631C7((S_00660E0B_8 *)((int)D_0099F7A8 + 4));
    func_0066298C((P_009E5084 *)((int)arg0 + 38), (P_00A21A58 *)((int)arg0 + 18), (int *)(int)&local_4i);
    func_00663133((S_00663133_8 *)arg0);
    func_006631C7(arg0);
}

/* @draft 0x00430301 ff7 func_00430301 */
void func_00430301(S_00663133_8 *arg0, P_00A97BB4 *arg1)
{
    func_00662E50((S_005D2B8F_C *)arg0, arg1);
    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)arg0);
}

/* @draft 0x0043032E ff7 func_0043032E */
void func_0043032E(int arg0, S_0043032E_C *arg1)
{
    arg1->f2C = arg0;
}

/* @draft 0x0043033C ff7 func_0043033C */
void func_0043033C(int arg0)
{
    int local_80i;
    S_0066118F_C *local_7Cm;
    S_00428FFC_mC *local_78f;
    S_0043033C_m74 *local_74h;
    int local_70e;
    int local_6Ci;
    int local_68;
    int local_64d;
    S_00428FFC_mC *local_60a;
    int local_5Ce[17];
    int local_18p;
    S_0043033C_m14 *local_14a;
    S_00428FFC_mC *local_10n;
    int local_Cj;
    int local_8h;
    P_00BF7F60 *local_4i;

    if (!func_0066BE2F()) {
    } else if (!(D_00BD2828[arg0].f25 & 4)) {
        func_00662E1F(D_00BD2828[arg0].f28, D_00BD2828[arg0].f29, D_00BD2828[arg0].f2A);
        local_4i = func_006C1B4E(arg0);
        if (local_4i) {
            local_64d = local_4i->f411 & 0xf;
            if (!D_00BD2828[arg0].f00 && local_64d == 15) {
                local_18p = 1;
            } else {
                local_18p = 0;
            }
            local_10n = (S_00428FFC_mC *)D_00BD2828[arg0].fBA8;
            if (local_10n && *(int *)((char *)local_10n + 28)) {
                local_60a = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_10n + 28) + local_64d * 4);
                if (local_60a) {
                    local_14a = (S_0043033C_m14 *)(int)local_5Ce;
                    func_0068B6D5(0, local_14a);
                    local_80i = func_00660ADA();
                    local_14a->f08 = local_80i;
                    local_8h = func_004292B3(D_00BD2828[arg0].f14);
                    *(u8 *)((char *)local_14a + 11) = local_8h;
                    if (D_00BD2828[arg0].f3F & 8) {
                        if (D_00BD2828[arg0].f28 || (D_00BD2828[arg0].f29 || D_00BD2828[arg0].f2A)) {
                            local_14a->f00 = 9;
                        } else {
                            local_14a->f00 = 10;
                        }
                    } else if (D_00BD2828[arg0].f28 || (D_00BD2828[arg0].f29 || D_00BD2828[arg0].f2A)) {
                        local_14a->f00 = 9;
                    } else {
                        local_14a->f00 = 10;
                    }
                    if (local_18p) {
                        if (D_00BD2828[arg0].f3F & 8) {
                            local_6Ci = 0;
                            func_0066076A(func_00675C8B());
                        } else {
                            local_6Ci = 1;
                        }
                        func_006846B8(local_6Ci, (int)func_0043032E, local_60a);
                        local_68 = -4;
                        func_0066BF2C(local_68, local_60a);
                        local_70e = func_006D2AD0();
                        func_006846B8(local_70e, (int)func_0068DE5F, local_60a);
                    }
                    func_00684603((S_0042F358_m48 *)local_14a, local_60a);
                    local_74h = (S_0043033C_m74 *)((int)local_10n + 32);
                    local_74h->f6C = 0;
                    local_74h->f70 = 0;
                    if (D_00BD2828[arg0].f1AC4) {
                        local_Cj = 8;
                        func_005E0D4E(D_00BD2828[arg0].f1AC4, D_00BD2828[arg0].fBA4 + local_Cj, D_00BD2828[arg0].fBA0, local_64d, local_10n);
                    } else {
                        local_Cj = 52;
                        func_005E0D4E(D_00BD2828[arg0].f1AC4, D_00BD2828[arg0].fBA4 + local_Cj, D_00BD2828[arg0].fBA0, local_64d, local_10n);
                    }
                    local_78f = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)*(int *)((char *)*(int *)((char *)local_60a + 20) + 24) + 4) + 4);
                    local_7Cm = func_0067C05E(0, (S_0068A349_m10 *)local_78f->f40);
                    func_0066118F((S_00663133_8 *)(arg0 * 64 + (int)D_00BD24E0), local_7Cm);
                }
            }
        }
    }
}

/* @draft 0x004306DB ff7 func_004306DB */
void func_004306DB(int arg0)
{
    int local_60j;
    S_004306DB_m5C *local_5Ck;
    int local_58f;
    S_00428FFC_mC *local_54d;
    int local_50b[17];
    S_004306DB_mC *local_Ch;
    S_00428FFC_mC *local_8g;
    int local_4i;

    if (!func_0066BE2F()) {
    } else if (!(D_00BD2828[arg0].f25 & 4)) {
        func_00662E1F(D_00BD2828[arg0].f28, D_00BD2828[arg0].f29, D_00BD2828[arg0].f2A);
        local_58f = 0;
        local_8g = (S_00428FFC_mC *)D_00BD2828[arg0].fBA8;
        if (local_8g) {
            local_54d = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_8g + 28) + local_58f * 4);
            if (local_54d) {
                local_Ch = (S_004306DB_mC *)(int)local_50b;
                func_0068B6D5(0, (S_0043033C_m14 *)local_Ch);
                local_60j = func_00660ADA();
                local_Ch->f08 = local_60j;
                local_4i = func_004292B3(D_00BD2828[arg0].f14);
                *(u8 *)((char *)local_Ch + 11) = local_4i;
                if (D_00BD2828[arg0].f3F & 8) {
                    if (D_00BD2828[arg0].f28 || (D_00BD2828[arg0].f29 || D_00BD2828[arg0].f2A)) {
                        local_Ch->f00 = 9;
                    } else {
                        local_Ch->f00 = 10;
                    }
                } else if (D_00BD2828[arg0].f28 || (D_00BD2828[arg0].f29 || D_00BD2828[arg0].f2A)) {
                    local_Ch->f00 = 9;
                } else {
                    local_Ch->f00 = 10;
                }
                func_00684603((S_0042F358_m48 *)local_Ch, local_54d);
                local_5Ck = (S_004306DB_m5C *)((int)local_8g + 32);
                local_5Ck->f6C = 0;
                func_005E0D4E(D_00BD2828[arg0].f1AC4, D_00BD2828[arg0].fBA4 + 16, D_00BD2828[arg0].fBA0, local_58f, local_8g);
            }
        }
    }
}

/* @draft 0x004308EC ff7 func_004308EC */
void func_004308EC(s16 arg0, int arg1)
{
}

/* @draft 0x004308F1 ff7 func_004308F1 */
void func_004308F1(s16 arg0, int arg1, int arg2)
{
    S_0042E49E_m4 *local_4i;

    local_4i = func_00428D3E((int *)D_0099F688);
    func_0065FBC2(28, arg0 * 0x1aec + (int)&D_00BD2828[0].f1AC8);
    if (local_4i->f00 == 2) {
        if (!arg2) {
            func_00430A09((int)D_00BE3818, (S_00430A09_C *)(arg0 * 0x1aec + (int)D_00BD2968));
        } else {
            func_00430A09((int)D_00BE384C, (S_00430A09_C *)(arg0 * 0x1aec + (int)D_00BD2968));
        }
    } else if (arg0 == 3) {
        func_00430A09((int)D_00BEE1E0, (S_00430A09_C *)(arg0 * 0x1aec + (int)D_00BD2968));
    } else {
        func_00430A09((int)D_00BE3818, (S_00430A09_C *)(arg0 * 0x1aec + (int)D_00BD2968));
    }
    func_00430A09(arg0 * 0x1aec + (int)D_00BD2968, (S_00430A09_C *)(arg0 * 0x1aec + (int)D_00BD299C));
    func_0041FA01(arg0 * 0x1aec + (int)&D_00BD2828[0].f10, arg1, arg0);
}

/* @draft 0x00430A09 ff7 func_00430A09 */
void func_00430A09(int arg0, S_00430A09_C *arg1)
{
    arg1->f30 = arg0;
}

/* @draft 0x00430A17 ff7 func_00430A17 */
void func_00430A17(void)
{
    int local_4i;

    if (D_0099C420[D_00BE40E8].f08 != -4) {
        D_00BF7568 = D_0099C420[D_00BE40E8].f08;
        D_00BE40DC = 0;
        D_00BD2812 = 255;
        D_00BD2804 = D_00BD2812;
        D_00BD27F6 = D_00BD2804;
        D_00BD27E0[0].f08 = D_00BD27F6;
        D_00BD27D2 = D_00BD27E0[0].f08;
        D_00BD27C4 = D_00BD27D2;
        D_00BD27B6 = D_00BD27C4;
        D_00BD27A0[0].f08 = D_00BD27B6;
        func_005BEF38();
        if (D_00BF7628 != 3) {
            local_4i = D_00BEE794 & 3;
            if (local_4i != 3) {
                D_00BF7628 = local_4i;
            }
        }
    }
}

/* @draft 0x00430AEB ff7 func_00430AEB */
void func_00430AEB(S_00660E0B_8 *arg0, S_00663133_8 *arg1, P_009E5084 *arg2, S_005C6827_10 *arg3)
{
    int local_4i;

    func_005C6827(arg1, arg2, arg3, (P_00A97BB4 *)D_008F4110);
    func_00662598((P_009E5084 *)((int)arg0 + 30), (S_005D2B8F_C *)arg0);
    func_00663226(arg0, (S_00663226_C *)((int)arg0 + 38));
    func_00661BF4((S_005D2B8F_C *)arg1, arg0);
    func_00663133(arg1);
    func_006631C7((S_00660E0B_8 *)arg1);
    func_0066298C((P_009E5084 *)((int)arg0 + 38), (P_00A21A58 *)((int)arg0 + 18), (int *)(int)&local_4i);
    func_00430301((S_00663133_8 *)arg0, (P_00A97BB4 *)D_008F4120);
}

/* @draft 0x00430B85 ff7 func_00430B85 */
void func_00430B85(void)
{
    if (!(D_00999F56 & 0x20)) {
        FUN_0042798E();
        D_0099F7A4 = 46;
        func_00430BDA();
    } else {
        D_0099A1B4 = 0;
        D_0099A070 = 0;
    }
}

/* @draft 0x00430BC1 ff7 func_00430BC1 */
void func_00430BC1(void)
{
    FUN_0042798E();
    D_0099F7A4 = 58;
    func_00430BDA();
}

/* @draft 0x00430BDA ff7 func_00430BDA */
void func_00430BDA(void)
{
    D_0099A1B4 = 0;
    D_0099A070 = 0;
    func_00736F40(16, D_0099F7A4, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x00430C0F ff7 func_00430C0F */
void func_00430C0F(void)
{
    func_0073DE0B(127, 1);
}

/* @draft 0x00430C20 ff7 func_00430C20 */
void func_00430C20(void)
{
    func_00430C0F();
    func_0073BD24();
}

/* @draft 0x00430C2F ff7 func_00430C2F */
void func_00430C2F(void)
{
    func_00736F40(193, 300, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x00430C54 ff7 func_00430C54 */
void func_00430C54(u16 arg0)
{
    func_0073B9CA(arg0);
}

/* @draft 0x00430C6A ff7 func_00430C6A */
void func_00430C6A(u16 arg0)
{
    func_0073B320(64, arg0, 4);
}

/* @draft 0x00430C84 ff7 func_00430C84 */
void func_00430C84(u16 arg0)
{
    func_0073B7C6(64, arg0, 0, 0, 0);
}

/* WHAT IT DOES: Plays a sound at the place of a unit or at a given place.
 * HOW: The place is the horizontal position of the unit scaled to 0 to 127, or the last parameter when the
 *      unit is -1.
 * Entry: the sound, the unit or -1, the place. Exit: nothing. */
/* @implements 0x00430CA2 ff7 func_00430CA2 */
void func_00430CA2(u16 arg0, s16 arg1, u8 arg2)
{
    s8 pan;

    if (arg1 == -1) {
        pan = arg2;
    } else {
        pan = D_00BE44D0[arg1].f00 / 5 * 2 & 0x7f;
    }
    func_0073B7C6(pan, arg0, 0, 0, 0);
}

/* @draft 0x00430CF3 ff7 func_00430CF3 */
void func_00430CF3(void)
{
    D_0099C420[0].f01 = 1;
    if (!D_0099C420[0].f00) {
        D_0099C420[0].f05 = 29;
        D_0099C420[0].f03 = D_007B81E8;
        D_0099C420[0].f02 = D_0099F7B4;
        D_0099C420[0].f08 = 0xffff;
    }
}
