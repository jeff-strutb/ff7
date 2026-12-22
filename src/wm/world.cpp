#include "game.h"

/* @draft 0x00741C40 ff7 func_00741C40 */
void func_00741C40(void)
{
}

/* @draft 0x00741C45 ff7 func_00741C45 */
void func_00741C45(void)
{
}

/* @draft 0x00741C4A ff7 func_00741C4A */
void func_00741C4A(int arg0, int arg1, int arg2, int arg3)
{
    SetBkColor(arg3, 0xff0000);
    SetTextColor(arg3, 0xffff);
    TextOutA(arg3, arg0, arg1, arg2, lstrlenA(arg2));
    TextOutA(arg3, 0, D_00DD7DD0 - 32, (int)D_00E1A230, lstrlenA((int)D_00E1A230));
}

/* @draft 0x00741CB5 ff7 func_00741CB5 */
void func_00741CB5(S_0040AA70_m8 *arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    func_006648F0(D_0095B028);
    if (!D_00DF5BD4) {
        local_Cb = func_00404D80();
        local_4i = 0x4051;
        func_00682A6E((int *)(int)&local_4i);
        func_0075486D();
        D_00E1DA08 = 0;
        D_00E1DA04 = D_00E1DA08;
        if (local_Cb == 2) {
            D_00E1DA0C = 0;
            D_00E1DA10 = 0;
            D_00DD7FC0 = 2;
            D_00DD7EE8 = 2.0f;
            D_00DD7EE0 = 640;
            D_00DD7DD0 = 480;
            func_006E7AFE(2);
        } else {
            if (local_Cb == 1) {
                D_00E1DA0C = 160;
                D_00E1DA10 = 120;
                func_006E7AFE(1);
            } else {
                D_00E1DA0C = 0;
                D_00E1DA10 = 0;
                func_006E7AFE(0);
            }
            D_00DD7FC0 = 1;
            D_00DD7EE8 = 1.0f;
            D_00DD7EE0 = 320;
            D_00DD7DD0 = 240;
        }
        func_00661426(1);
        func_0066146A(0, 0x406e0000);
        func_0041B048(200, 50);
        func_00750D00();
        D_00DD7FC8 = 0;
        D_00DD7FC4 = D_00DD7FC8;
        D_00DD7FCC = D_00DD7FC4;
        for (local_8 = 0; local_8 < 3; local_8++) {
            D_00E1DA1C[local_8].f20 = 0;
        }
        for (local_8 = 0; local_8 < 13; local_8++) {
            D_00E1DDF4[local_8].f20 = 0;
        }
        func_0066014A(D_00E1DA0C, D_00E1DA10, D_00DD7EE0, D_00DD7DD0, arg0);
        D_0095EA70 = -1;
        arg0->f9A0 = 0x43fa0000;
        arg0->f9A4 = 40000.0f;
    }
    D_00DD7F20 = arg0->f30 / D_0095B018;
    D_00DD7FD4 = 0;
    D_00DD7FE0 = 0;
    func_00742B33(1);
    func_00742B40(1);
    func_00749A39();
    func_00749A5C();
    D_00DD7EF0 = arg0->f30 / D_0095B020;
}

/* @draft 0x00741F10 ff7 func_00741F10 */
void func_00741F10(void)
{
    if (D_00DF5BD4) {
        func_00750AD1();
        func_0075009A();
        func_007501CD();
        func_00750DA3();
        func_00754CCE();
    }
}

/* @draft 0x00741F37 ff7 func_00741F37 */
void func_00741F37(void)
{
    if (!D_00DF5BD4) {
        func_00750AD1();
        func_0075009A();
        func_007501CD();
        func_00750DA3();
        func_00754CCE();
        if (D_00CB2C80 != D_00CB2C88 || !D_00CB2C88) {
        } else {
            D_00CB2C88 = 0;
            D_00CB2C8C = 0;
        }
        D_00CB2024 = D_00DD7F28;
        D_00CB2C80 = D_00CB243A;
        switch (D_00CB2CF4) {
        case 0:
            D_00CB2434 = 3;
            D_00CB108C = 1;
            break;
        case 1:
            D_00CB2434 = 3;
            D_00CB108C = 23;
            break;
        case 2:
            D_00CB2439 = 10;
        }
    }
    func_006648F0(D_0095B04C);
}

/* WHAT IT DOES: Draws one frame of the world map.
 * HOW: Clears the screen, begins the scene, runs the routine in D_00DD7EE4 and ends the scene.
 *      When D_00DD7FD4 is set it does so a second time. Then, when D_00DD7FC4 or D_00DF5BD4
 *      asks for it, hands over the routines of the next part of the game. Each empty if (0) is
 *      a test the compiler left out: no code of it is left, only a gap in the order the
 *      registers are used.
 * Entry: the game's main record.
 * Exit: nothing. */
/* @implements 0x00742009 ff7 func_00742009 */
void func_00742009(S_0040AA70_m8 *arg0)
{
    int unused_E4k[52];
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_14g = 1;
    if (D_00DD7FE0) {
        func_007429A4((int)arg0);
    }
    if (D_00DD7FD4) {
        D_00DD7FE0 = 0;
    } else {
        D_00DD7FE0 = 1;
    }
    func_0065FE40((int)D_00DD7DD8);
    func_0041A18E(0);
    func_0073ACD3();
    func_0066689D(arg0);
    func_00665164(arg0);
    func_00666863(arg0);
    func_00666880(arg0);
    local_8g = 0;
    local_Cg = 0;
    local_10e = 0;
    local_4i = 0x3f800000;
    func_0066022C((int)&local_10e, arg0);
    func_0066011A(1, 1, 1, arg0);
    if (func_00660990(0, arg0)) {
        if (D_00DD7FD4) {
            func_00742B33(0);
        } else {
            func_00742B33(1);
        }
        D_00DD7F28 = func_00743D4C(&D_00CB2CF4, &D_00CB2CF8, &D_00CB2430, 0);
        ((int (*)())D_00DD7EE4)();
        func_006668B4(arg0);
        func_00665191(arg0);
        func_00660965(1, arg0);
        func_0066E00A((S_00428FFC_mC *)D_00E1D9DC[0], arg0);
        if (1 && D_00DD7FD4) {
            D_00DD7FE0 = 1;
            D_00DD7FD4 = 0;
            func_00742B33(1);
            arg0->f40 += 1.0;
            func_0066689D(arg0);
            func_00665164(arg0);
            func_00666863(arg0);
            func_00666880(arg0);
            func_0065FE40((int)D_00DD7DD8);
            func_0041A18E(0);
            D_00DD7F28 = func_00743D4C(&D_00CB2CF4, &D_00CB2CF8, &D_00CB2430, 0);
            ((int (*)())D_00DD7EE4)();
            func_006668B4(arg0);
            func_00665191(arg0);
            func_00660965(1, arg0);
            func_0066E00A((S_00428FFC_mC *)D_00E1D9DC[0], arg0);
        }
        func_006609BB(arg0);
        if (0) {
            /* left out by the compiler */
        }
        if (0) {
            /* left out by the compiler */
        }
    }
    if (D_00DD7FC4) {
        D_00DD7FC8 = 0;
        D_00DD7FC4 = D_00DD7FC8;
        func_00666807((S_00666807_8 *)D_00DD7F00, arg0);
        D_00DD7F14 = (int)func_00409D31;
        D_00DD7F18 = (int)func_00409D79;
        D_00DD7F10 = (int)func_00409026;
        D_00DD7F08 = (int)func_00408EE6;
        D_00DD7F0C = (int)func_00409007;
        func_006667B2((int)D_00DD7F00, arg0);
    } else if (D_00DF5BD4) {
        func_00666807((S_00666807_8 *)D_00DD7F00, arg0);
        D_00DD7F14 = (int)func_006C27D9;
        D_00DD7F18 = (int)func_006C27DE;
        D_00DD7F10 = (int)func_006C27E3;
        D_00DD7F08 = (int)func_006C3570;
        D_00DD7F0C = (int)func_006C3773;
        func_006667B2((int)D_00DD7F00, arg0);
    }
}

/* @draft 0x00742339 ff7 func_00742339 */
void func_00742339(void)
{
    u32 local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (!func_00742B29()) {
    } else {
        func_00660965(0, local_4i);
        for (local_8a = 0; local_8a < 22; local_8a++) {
            func_0066E00A((S_00428FFC_mC *)D_00E1D1C0[D_0095EA78[local_8a]], local_4i);
        }
        for (local_8a = 0; local_8a < D_00E1DA08; local_8a++) {
            if (!func_0074F490(local_8a)) {
                func_0066E00A((S_00428FFC_mC *)D_00E1D1C0[local_8a], local_4i);
            }
        }
        func_0066E00A(D_00E1D9D0, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066E00A(D_00E1D9FC, local_4i);
        func_00660965(1, local_4i);
        func_0066E00A(D_00E1D9D4, local_4i);
        func_0066E00A(D_00E1D9D8, local_4i);
        func_00660965(1, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066E00A(D_00E1D9E8, local_4i);
        func_00660965(0, local_4i);
        func_00742870(local_4i);
        func_00660965(1, local_4i);
        func_0066E00A(D_00E1D9C8, local_4i);
        func_0066E00A(D_00E1D9C4, local_4i);
        func_0066E00A(D_00E1D9C0, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066E00A(D_00E1D9EC, local_4i);
        func_0066E00A(D_00E1D9F0, local_4i);
        func_0066E00A(D_00E1D9F4, local_4i);
        func_0066E00A(D_00E1D9F8, local_4i);
        func_0066E00A(D_00E1D9CC, local_4i);
        if (D_00E276F4) {
            func_006E7BB3(0);
            func_006E20EC((S_006E20EC_8 *)&D_00CF0C68[0].f00, 1, !func_00742B65());
            func_006E2C28();
            D_00E276F4 = 0;
            func_0066014A(D_00E1DA0C, D_00E1DA10, D_00DD7EE0, D_00DD7DD0, local_4i);
        }
    }
}

/* @draft 0x007425B0 ff7 func_007425B0 */
void func_007425B0(void)
{
    u32 local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (!func_00742B29()) {
    } else {
        func_00660965(0, local_4i);
        for (local_8a = 0; local_8a < D_00E1DA08; local_8a++) {
            func_0066E00A((S_00428FFC_mC *)D_00E1D1C0[local_8a], local_4i);
        }
        func_00742870(local_4i);
        func_00660965(1, local_4i);
        func_0066E00A(D_00E1D9C8, local_4i);
        func_0066E00A(D_00E1D9C4, local_4i);
        func_0066E00A(D_00E1D9C0, local_4i);
        func_0066070A(2, 0, local_4i);
        func_0066E00A(D_00E1D9EC, local_4i);
        func_0066E00A(D_00E1D9F0, local_4i);
        func_0066E00A(D_00E1D9F4, local_4i);
        func_0066E00A(D_00E1D9F8, local_4i);
        func_0066E00A(D_00E1D9E8, local_4i);
        func_0066E00A(D_00E1D9CC, local_4i);
        if (D_00E276F4) {
            func_006E7BB3(0);
            func_006E20EC((S_006E20EC_8 *)&D_00CF0C68[0].f00, 1, !func_00742B65());
            func_006E2C28();
            D_00E276F4 = 0;
            func_0066014A(D_00E1DA0C, D_00E1DA10, D_00DD7EE0, D_00DD7DD0, local_4i);
        }
    }
}

/* @draft 0x00742749 ff7 func_00742749 */
void func_00742749(void)
{
    u32 local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (!func_00742B29()) {
    } else {
        func_00660965(0, local_4i);
        for (local_8a = 0; local_8a < D_00E1DA08; local_8a++) {
            func_0066E00A((S_00428FFC_mC *)D_00E1D1C0[local_8a], local_4i);
        }
        func_00660965(0, local_4i);
        func_00742870(local_4i);
        func_00660965(1, local_4i);
        func_0066E00A((S_00428FFC_mC *)D_00E1D9E0[0], local_4i);
        func_0066E00A(D_00E1D9E4, local_4i);
        func_0066E00A(D_00E1D9E8, local_4i);
        if (D_00E276F4) {
            func_006E7BB3(0);
            func_006E20EC((S_006E20EC_8 *)&D_00CF0C68[0].f00, 1, !func_00742B65());
            func_006E2C28();
            D_00E276F4 = 0;
            func_0066014A(D_00E1DA0C, D_00E1DA10, D_00DD7EE0, D_00DD7DD0, local_4i);
        }
    }
}

/* @draft 0x00742870 ff7 func_00742870 */
void func_00742870(S_0040AA70_m8 *arg0)
{
    int local_8a;
    int local_4i;

    if (!func_00742B29()) {
    } else {
        if (D_00E1DA1C[0].f20) {
            func_0068376A(D_00E1DA1C[0].f2C, (S_006908CE_m8 *)*(int *)((char *)D_00E1DA1C[0].f38 + D_00E1DA1C[0].f1C * 4), (S_0068376A_10 *)D_00E1DA5C, (S_00428FFC_mC *)D_00E1DA1C[0].f3C, arg0);
        }
        local_4i = func_00750090();
        for (local_8a = 0; local_8a < local_4i; local_8a++) {
            if (D_00E1DDF4[local_8a].f20) {
                if (D_00E1DDF4[local_8a].f30) {
                    func_00660965(1, arg0);
                }
                func_0068376A(D_00E1DDF4[local_8a].f2C, (S_006908CE_m8 *)*(int *)((char *)D_00E1DDF4[local_8a].f38 + D_00E1DDF4[local_8a].f1C * 4), (S_0068376A_10 *)(local_8a * 184 + (int)D_00E1DE34), (S_00428FFC_mC *)D_00E1DDF4[local_8a].f3C, arg0);
                if (D_00E1DDF4[local_8a].f30) {
                    func_00660965(0, arg0);
                }
            }
        }
    }
}

/* @draft 0x007429A4 ff7 func_007429A4 */
void func_007429A4(int arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    func_0065FE40((int)D_00DD7EF8);
    func_0065FE70((int)D_00DD7EF8, (int)D_00DD7DD8, (int)local_10e);
    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e) - 358484.5;
    if (!D_00DD7FD4) {
        if (local_8i[0] <= D_00DD7F20) {
            while (local_8i[0] < D_00DD7F20) {
                func_0065FE40((int)D_00DD7EF8);
                func_0065FE70((int)D_00DD7EF8, (int)D_00DD7DD8, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_00DD7FD4 = 0;
            *(int *)&D_00DD7FD8 = 0;
            D_00DD7FDC = 0;
        } else if (local_8i[0] <= D_00DD7EF0) {
            D_00DD7FD4 = 0;
        } else {
            D_00DD7FD8 = local_8i[0] - D_00DD7EF0;
            if (func_00742B4D()) {
                D_00DD7FD4 = 1;
            } else {
                D_00DD7FD4 = 0;
            }
        }
    } else {
        while (D_00DD7EF0 - D_00DD7FD8 > local_8i[0]) {
            func_0065FE40((int)D_00DD7EF8);
            func_0065FE70((int)D_00DD7EF8, (int)D_00DD7DD8, (int)local_10e);
            local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        }
        D_00DD7FD4 = 0;
        *(int *)&D_00DD7FD8 = 0;
        D_00DD7FDC = 0;
    }
}

/* @draft 0x00742B29 ff7 func_00742B29 */
int func_00742B29(void)
{
    return D_0095B00C;
}

/* @draft 0x00742B33 ff7 func_00742B33 */
void func_00742B33(int arg0)
{
    D_0095B00C = arg0;
}

/* @draft 0x00742B40 ff7 func_00742B40 */
void func_00742B40(int arg0)
{
    D_0095B010 = arg0;
}

/* @draft 0x00742B4D ff7 func_00742B4D */
int func_00742B4D(void)
{
    return D_0095B010;
}
