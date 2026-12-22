#include "game.h"

/* @draft 0x0041B270 ff7 func_0041B270 */
void func_0041B270(S_0040AA70_m8 *arg0)
{
    int local_4i;

    func_006648F0("[BATTLE] Entering FRAME_INITIALIZE\n");
    func_0041B4E7(arg0);
    if (D_007B70DC) {
        func_00673C5A(0);
    } else {
        func_00673C5A(1);
    }
    func_00661426(1);
    func_0066146A(0, 0x406e0000);
    local_4i = 0x8051;
    func_00682A6E((int *)(int)&local_4i);
    arg0->f9A8 = 0.0f;
    arg0->f9AC = 0.0f;
    arg0->f99C = 90.0f;
    arg0->f9A0 = 0x437a0000;
    arg0->f9A4 = 64000.0f;
    func_0067C37E(*(int *)((char *)arg0 + 0x99c), arg0->f9A0, *(int *)((char *)arg0 + 0x9a4), *(int *)((char *)arg0 + 0x9a8), *(int *)((char *)arg0 + 0x9ac), (float)(int)arg0->f850, (float)(int)arg0->f854, arg0);
    D_0099E20C = func_00404D80();
    switch (D_0099E20C) {
    case 0:
        D_0099A090 = 0;
        D_0099A094 = 37;
        *(int *)&D_0099C3FC = 0;
        *(int *)&D_0099C400 = 0;
        D_0099C40C = 320;
        D_0099E238 = 240;
        *(int *)&D_0099C418 = 166;
        D_0099E858 = 1;
        break;
    case 1:
        D_0099A090 = 0;
        D_0099A094 = 37;
        *(int *)&D_0099C3FC = 160;
        *(int *)&D_0099C400 = 120;
        D_0099C40C = 320;
        D_0099E238 = 240;
        *(int *)&D_0099C418 = 166;
        D_0099E858 = 1;
        break;
    case 2:
        D_0099A090 = 0;
        D_0099A094 = 74;
        *(int *)&D_0099C3FC = 0;
        *(int *)&D_0099C400 = 0;
        D_0099C40C = 640;
        D_0099E238 = 480;
        *(int *)&D_0099C418 = 332;
        D_0099E858 = 2;
    }
    D_0099D7B8 = *(int *)&D_0099C3FC + D_0099C40C + (-1);
    D_0099E848 = *(int *)&D_0099C400 + *(int *)&D_0099C418 + (-1);
    D_0099E240 = arg0->f96C;
    func_006C4BD7();
    func_006648F0("[BATTLE] Exitting FRAME_INITIALIZE\n");
}

/* @draft 0x0041B4E7 ff7 func_0041B4E7 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0041B4E7(S_0040AA70_m8 *arg0)
{
    int local_104i[64];
    int local_4i;

    func_0041CC22();
    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_0099E860[local_4i] = D_00DB1818[local_4i];
    }
    D_0099A1A8 = 0;
    D_0099C3EC = D_00DAAB70;
    D_00999F56 = D_00DAAB72;
    D_0099E864 = 0;
    sprintf((int)local_104i, (int)"[BATTLE] Scene# %d\n", D_0099C3EC);
    func_006648F0((char *)(int)local_104i);
    D_0099E208 = 0;
    D_0099A1B0 = 0;
    D_0099E214 = 0;
    D_0099E218 = 0;
    D_0099D0A8 = 0;
    D_0099A1AC = 0;
    D_0099A080 = 0;
    D_0099D09C = 0;
    D_0099C410 = 0;
    D_0099C408 = 0;
    D_0099C748 = 0;
    D_0099E230 = 0;
    D_0099C3F4 = 0;
    D_0099C724 = 0;
    D_0099C414 = 0;
    D_0099D0A0 = 0;
    ((int (*)(double, int))func_0065FF27)(arg0->f30 / D_007B6B00, (int)D_0099A098);
    D_0099C740 = arg0->f30 / D_007B6B00;
    func_0065FE40((int)D_0099A088);
    func_0065FE55((int)D_0099A098, (int)D_0099A088);
    ((int (*)(double, int))func_0065FF27)(func_0065FEFD((S_0065FEFD_8 *)D_0099A098) * D_007B6B18, (int)D_0099E228);
    D_0099C3F8 = 0;
    func_0065FE40((int)D_0099C738);
    ((int (*)(double, int))func_0065FF27)(arg0->f30 / D_007B6AF0, (int)D_0099E850);
    func_0065FE40((int)D_0099A078);
    func_0065FE55((int)D_0099E850, (int)D_0099A078);
    if (!D_007B6AF8) {
        D_0099E85C = 1;
    }
    strcpy(D_0099A0A8, (char *)D_00991D68);
    strcat(D_0099A0A8, "BATTLE");
    func_005DFD6B((s8 *)D_0099A0A8);
    if (D_007B70DC) {
        func_005DFE2B("/FF7/DATA/BATTLE");
    } else {
        func_005DFE2B(D_0099A0A8);
    }
    strcpy(D_00999F70, (char *)D_00991D68);
    strcat(D_00999F70, "GRAPHICS/MENU");
    func_005DFEF3((int)D_00999F70);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0041B7ED ff7 func_0041B7ED */
void func_0041B7ED(S_0041B7ED_8 *arg0)
{
    func_006648F0("[BATTLE] Entering FRAME_QUIT\n");
    FUN_00427971();
    func_0073FDCD(15);
    func_0041B843();
    func_006C4F6D();
    func_00428EC9();
    func_006615E3(0, 0);
    arg0->f860 = 0;
    func_006648F0("[BATTLE] Exitting FRAME_QUIT\n");
}

/* @draft 0x0041B843 ff7 func_0041B843 */
void func_0041B843(void)
{
    int local_104i[64];
    int local_4i;

    D_0099C414 = 0;
    D_0099A1A8 = 0;
    func_0065F610((int)D_00992A6C, "C:\\FF7\\src\\Battle\\Battle.cpp", 323);
    D_00992A6C = 0;
    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00DB1818[local_4i] = D_0099E860[local_4i];
    }
    sprintf((int)local_104i, (int)"[BATTLE] endof battle.\n");
    func_006648F0((char *)(int)local_104i);
}

/* @draft 0x0041B8D5 ff7 func_0041B8D5 */
void func_0041B8D5(int arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    func_0065FE40((int)D_0099C730);
    func_0065FE70((int)D_0099C730, (int)D_0099E220, (int)local_10e);
    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
    if (!D_0099E884) {
        if (local_8i[0] <= D_0099C740) {
            while (local_8i[0] < D_0099C740) {
                func_0065FE40((int)D_0099C730);
                func_0065FE70((int)D_0099C730, (int)D_0099E220, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_0099E884 = 0;
            *(int *)&D_0099E888 = 0;
            D_0099E88C = 0;
        } else {
            D_0099E888 = local_8i[0] - D_0099C740;
            D_0099E884 = 1;
        }
    } else {
        while (D_0099C740 - D_0099E888 > local_8i[0]) {
            func_0065FE40((int)D_0099C730);
            func_0065FE70((int)D_0099C730, (int)D_0099E220, (int)local_10e);
            local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        }
        D_0099E884 = 0;
        *(int *)&D_0099E888 = 0;
        D_0099E88C = 0;
    }
}

/* WHAT IT DOES: Runs and draws one frame of the battle.
 * HOW: Checks the frame rate against its limits, clears the screen and draws the scene. When the rate is
 *      outside the limits and a flag asks for it, the scene is drawn a second time. With the debug flag set
 *      it writes the scene number, the frame rate and its limits on the screen.
 * Entry: the graphics state. Exit: nothing. */
/* @implements 0x0041BA23 ff7 func_0041BA23 */
void func_0041BA23(S_0040AA70_m8 *arg0)
{
    int local_100o;
    int local_FC[50];
    int local_34i;
    int unused_30b[2];
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18a;
    int local_14n;
    int local_10o;
    int unused_Co[2];
    int local_4i;

    func_0065FE40((int)D_0099E220);
    if (D_007B6AF8) {
        if (arg0->f48 < D_007B6B08 || arg0->f48 > D_007B6B10) {
            local_10o = 1;
        } else {
            local_10o = 0;
        }
    } else {
        local_10o = 0;
    }
    func_00429961();
    func_00666863(arg0);
    func_00666880(arg0);
    func_00665164(arg0);
    func_0066689D(arg0);
    if (!D_00DB2454) {
        func_00428FD4();
    }
    local_20b = 0;
    local_24e = 0;
    local_28 = 0;
    local_1Cf = 0x3f800000;
    func_0066014A(*(int *)&D_0099C3FC, *(int *)&D_0099C400, D_0099C40C, D_0099E238, arg0);
    func_0066022C((int)&local_28, arg0);
    func_0066011A(1, 1, 1, arg0);
    local_14n = 0;
    if (func_00660990(local_14n, arg0)) {
        func_006615E3(D_0099A090, D_0099A094);
        arg0->f860 = D_0099E238;
        func_0066014A(*(int *)&D_0099C3FC, *(int *)&D_0099C400, D_0099C40C, *(int *)&D_0099C418, arg0);
        if (local_10o) {
            local_4i = 0;
            if (D_00DB2454) {
                D_0099E85C = 0;
            } else {
                D_0099E85C = 1;
            }
            if (D_0099E884) {
                func_0066BE22(0);
            } else {
                func_0066BE22(1);
            }
            func_0041C02B(arg0);
            if (D_0099E884) {
                func_0041B8D5((int)arg0);
                D_0099E884 = 0;
                func_0066BE22(1);
                arg0->f40 += 1.0;
                func_0065FE40((int)D_0099E220);
                func_0041C02B(arg0);
                local_4i = 1;
            }
        } else {
            if (D_00DB2454) {
                D_0099E85C = 0;
            } else {
                D_0099E85C = 1;
            }
            D_0099D0B0 = 0;
            D_0099D0B4 = 0;
            func_0066BE22(1);
            func_0041C02B(arg0);
        }
        func_00428FFC(0, 3);
        func_00428FFC(0, 0);
        func_00660965(1, arg0);
        func_006668B4(arg0);
        func_00429729(1);
        func_00429743(1);
        func_00665191(arg0);
        func_00428FFC(0, 1);
        func_00428FFC(D_0099E85C, 2);
        if (D_0099E85C) {
            func_0042D8E1();
        }
        func_0066014A(*(int *)&D_0099C3FC, *(int *)&D_0099C400, D_0099C40C, D_0099E238, arg0);
        if (D_00CB1ED8 == 2) {
            func_006C3DBC(0);
            local_18a = 4;
            for (local_34i = 0; local_34i < local_18a; local_34i++) {
                if (local_34i == local_18a - 1) {
                    func_006C3DBC(1);
                }
                func_006C4A73();
                if (local_34i == local_18a - 1) {
                    func_006C5044();
                }
            }
        }
        if (D_007B6AF8) {
            func_0041B8D5((int)arg0);
        }
        func_006609BB(arg0);
    }
    if (D_0099E868 && !((Com17_1 *)arg0->f80)->m17((int)&local_100o)) {
        SetBkColor(local_100o, 0xff0000);
        SetTextColor(local_100o, 0xffff);
        sprintf((int)local_FC, (int)"Scene: %d", D_0099C3EC);
        TextOutA(local_100o, 100, 110, (int)local_FC, lstrlenA((int)local_FC));
        sprintf((int)local_FC, (int)"FPS: %.2f", arg0->f48);
        TextOutA(local_100o, 0, 110, (int)local_FC, lstrlenA((int)local_FC));
        if (D_007B6AF8) {
            sprintf((int)local_FC, (int)"LOCKED");
            TextOutA(local_100o, 0, 130, (int)local_FC, lstrlenA((int)local_FC));
            sprintf((int)local_FC, (int)"Min: %.2f", D_007B6B08);
            TextOutA(local_100o, 0, 150, (int)local_FC, lstrlenA((int)local_FC));
            sprintf((int)local_FC, (int)"Max: %.2f", D_007B6B10);
            TextOutA(local_100o, 0, 170, (int)local_FC, lstrlenA((int)local_FC));
        }
        if (local_4i) {
            sprintf((int)local_FC, (int)"Skip");
            TextOutA(local_100o, 100, 130, (int)local_FC, lstrlenA((int)local_FC));
        }
        if (D_0099E868 & 2) {
            func_00684817(0, 0, local_100o, (int)func_00408687, arg0->f794);
        }
        func_006847EB(arg0->f794);
        ((Com26_1 *)arg0->f80)->m26(local_100o);
    }
    func_0073ACD3();
}

/* @draft 0x0041C02B ff7 func_0041C02B */
void func_0041C02B(S_0040AA70_m8 *arg0)
{
    int local_30k[2];
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = 0;
    while (!local_4i) {
        switch (D_0099C414) {
        case 0:
            D_00DAAB72 = 0;
            if (D_0099A1A8++) {
                D_0099E870 = (int)func_00429CFA;
                D_0099E874 = (int)func_00436EDA;
                D_0099E86C = (int)func_00438145;
            } else {
                D_0099E870 = (int)func_00429A30;
                D_0099E874 = 0;
                D_0099E86C = (int)func_00437D20;
            }
            D_0099C414 = 1;
        case 1:
            if (D_0099E874) {
                ((int (*)())D_0099E874)();
                if (D_0099E218) {
                    D_0099E218 = 0;
                    D_0099C414 = 2;
                }
                local_4i = 1;
                break;
            }
            D_0099C414 = 2;
        case 2:
            ((int (*)(int))D_0099E86C)(D_0099C3EC);
            if (D_0099E214) {
                D_0099E214 = 0;
                D_0099C414 = 3;
                if (D_0099C77C & 8) {
                    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
                        D_0099A468[local_Cj].f0A = 0;
                        D_0099A468[local_Cj].f08 = 0;
                        func_004375AA(local_Cj);
                        D_00DABA81[local_Cj].f19 = 0;
                        D_00999F4E &= ~(1 << local_Cj);
                    }
                }
            } else {
                local_4i = 1;
                break;
            }
        case 3:
            D_0099C77C &= 0xfffd;
            for (local_8h = 0; local_8h < 10; local_8h++) {
                D_00999EA4[local_8h].f08 = D_0099C78C[local_8h].f00 & 0xfffffff;
                D_00999EA4[local_8h].f0C = D_00999EA4[local_8h].f08;
                D_0099A1C0[local_8h].f0E |= 0xf;
            }
            D_0099C414 = 4;
        case 4:
            ((int (*)())D_0099E870)();
            if (D_0099E208) {
                D_0099E208 = 0;
                D_0099C414 = 5;
            }
            local_4i = 1;
            break;
        case 5:
            for (local_8h = 4; local_8h < 10; local_8h++) {
                if (D_0099C78C[local_8h].f4F != 255) {
                    func_004372A1(local_8h, D_0099C78C[local_8h].f4F);
                }
                D_0099A1C0[local_8h].f2B = D_00999EA4[local_8h].f04;
            }
            for (local_8h = 0; local_8h < 3; local_8h++) {
                if (D_0099A1C0[local_8h].f02) {
                    func_004350A9(0, local_8h, 6, 0);
                }
            }
            D_0099E23C = 0;
            D_0099C772 = 0;
            D_0099C728 = D_00999F46;
            D_0099C414 = 6;
        case 6:
            func_00437002();
            if (D_0099D0A8) {
                D_0099D0A8 = 0;
                D_0099C414 = 7;
                func_006648F0("[BATTLE] Begin main battle loop\n");
                if (D_0099A1AC) {
                    D_0099A1AC = 0;
                    local_4i = 1;
                    break;
                }
            } else {
                local_4i = 1;
                break;
            }
        case 7:
            if (!D_0099C772 || !D_0099E23C) {
                D_0099C3F0 = D_0099C772 & 0x25 ? 1 : 7;
                D_0099E23C = func_004356F9(D_0099C3F0);
                if (D_009A0118) {
                    D_009A0118 = 0;
                    D_0099C3E6 = 0xffff;
                    for (local_8h = 0; local_8h < 10; local_8h++) {
                        D_00999EA4[local_8h].f08 = D_0099C78C[local_8h].f00 & 0xfffffff;
                    }
                    D_0099C414 = 8;
                } else {
                    func_0042CB69();
                    local_4i = 1;
                    break;
                }
            } else {
                D_0099C414 = 14;
                break;
            }
        case 8:
            func_00436EDA();
            if (D_0099E218) {
                D_0099E218 = 0;
                D_0099C414 = 9;
            }
            local_4i = 1;
            break;
        case 9:
            func_004351DA();
            func_0043512D(2);
            while (func_004342B7()) {
                func_006648F0("[BATTLE] in while-loop!\n");
            }
            func_00433082(10);
            for (local_8h = 0; local_8h < 3; local_8h++) {
                D_0099A468[local_8h].f0A = D_0099A468[local_8h].f08;
            }
            for (local_8h = 0; local_8h < 10; local_8h++) {
                D_00999EA4[local_8h].f08 = D_0099C78C[local_8h].f00 & 0xfffffff;
                D_00999EA4[local_8h].f0C = D_00999EA4[local_8h].f08;
            }
            D_0099C414 = 10;
        case 10:
            func_00437002();
            if (D_0099D0A8) {
                D_0099D0A8 = 0;
                D_0099C414 = 11;
                if (D_0099A1AC) {
                    D_0099A1AC = 0;
                    local_4i = 1;
                    break;
                }
            } else {
                local_4i = 1;
                break;
            }
        case 11:
            func_0043512D(2);
            func_00432BD0();
            func_00432B10();
            if (D_0099C3E6 != -1) {
                D_0099E23C = 0;
            }
            for (local_8h = 0; local_8h < 3; local_8h++) {
                if (D_0099A468[local_8h].f0C != D_0099C78C[local_8h].f28) {
                    func_004350A9(0, local_8h, 12, 15);
                }
                D_0099A468[local_8h].f0C = D_0099C78C[local_8h].f28;
            }
            D_0099C772 &= 0xffdd;
            if (!(D_00999F46 & ~D_0099C3D6 & 0xf)) {
                D_0099C772 |= 0x22;
            } else if (!(D_00999F46 & ~D_0099C3D6 & 0x3f0)) {
                D_0099C772 |= 0x20;
            }
            if (D_00999F56 & 2 && !D_00DB1EA4) {
                D_0099C772 |= 0x30;
                D_00DAAB72 |= 2;
                D_00999E10 &= 0xfff7;
            }
            D_0099C414 = 12;
        case 12:
            switch (D_0099E878) {
            case 0:
                if (D_0099C77C & 4 && D_0099B1A3[0] == D_0099B19C[0]) {
                    local_14p = D_00999F46 & D_0099C728 & 0x3f0;
                    if ((D_0099C728 & 0x3f0) != local_14p && local_14p) {
                        D_0099E878 = 1;
                        break;
                    }
                    D_0099C728 = D_00999F46;
                }
                D_0099C414 = 13;
                break;
            case 1:
                local_10a = func_00431DB9();
                if (D_0099D09C) {
                    D_0099D09C = 0;
                    D_0099E878 = 0;
                    if (local_10a) {
                        D_0099C414 = 14;
                        break;
                    }
                    D_0099C728 = D_00999F46;
                    D_0099C414 = 13;
                }
                local_4i = 1;
            }
            break;
        case 13:
            if (D_0099C772 & 8) {
                D_0099C414 = 14;
            } else {
                D_0099C414 = 7;
                break;
            }
        case 14:
            func_006648F0("[BATTLE] End of current battle\n");
            if (D_00999F56 & 0x40 && D_0099C772 & 4) {
                D_0099C772 &= 0xfffb;
                D_0099C772 |= 2;
            }
            D_0099C414 = 15;
        case 15:
            switch (D_0099E87C) {
            case 0:
                D_0099C3EC = 0xffff;
                if (D_0099C772 & 0x1e) {
                    D_0099C414 = 16;
                    break;
                }
                D_0099E87C = 1;
            case 1:
                D_0099C3EC = D_00999E02;
                if (D_00999F56 & 0x40) {
                    D_0099E87C = 2;
                } else {
                    D_0099E87C = 3;
                    break;
                }
            case 2:
                D_0099C3EC = func_00431800();
                if (D_0099C410) {
                    D_0099C410 = 0;
                    D_0099E87C = 3;
                }
                if (D_0099C408) {
                    D_0099C408 = 0;
                    local_4i = 1;
                }
                break;
            case 3:
                if (D_0099C3EC == 0xffff) {
                    D_0099C414 = 16;
                } else {
                    D_0099C414 = 0;
                    func_006648F0("[BATTLE] next battle\n");
                }
                D_0099E87C = 0;
            }
            break;
        case 16:
            switch (D_0099E880) {
            case 0:
                func_006648F0("[BATTLE] Begin end battle stuff\n");
                func_00436EDA();
                if (D_0099E218) {
                    D_0099E218 = 0;
                    D_0099E880 = 1;
                }
                local_4i = 1;
                break;
            case 1:
                func_00430D40();
                if (D_0099C3F4) {
                    D_0099C3F4 = 0;
                    D_0099E880 = 0;
                    local_4i = 1;
                    if (D_00CB2434 == 1) {
                        if (D_00DAAB72 & 8) {
                            D_00DB1EDE++;
                            if (!D_00DB1EDE) {
                                D_00DB1EDF++;
                            }
                        }
                        if ((D_00DAAB72 & 1) == 1 && !D_00CB2475) {
                            D_00CB2439 = 26;
                            D_00DAAB72 = 0;
                        }
                        if (D_00CB1ED8 == 4) {
                            D_00CB108C = 17;
                            D_0099C41C = 1;
                        } else {
                            D_00CB108C = 1;
                        }
                        D_00CB2434 = 2;
                    } else {
                        if (D_00DAAB72 & 8) {
                            D_00DB1EDE++;
                            if (!D_00DB1EDE) {
                                D_00DB1EDF++;
                            }
                            D_00CB108C = 3;
                        } else if ((D_00DAAB72 & 1) == 1 || (!D_00DB1EA4 && D_00CB2430 & 0x20000000)) {
                            D_00DAAB72 = 0;
                            D_00CB2439 = 26;
                            D_00CB108C = 1;
                        } else {
                            if (D_00CB2430 & 0x40000000) {
                                D_0099C41C = 1;
                            } else {
                                D_0099C41C = 3;
                            }
                            if (D_00CB1ED8 == 4) {
                                D_00CB108C = 17;
                            } else {
                                D_00CB108C = 1;
                            }
                        }
                        D_00CB2434 = 2;
                    }
                    local_28h = (int)func_00408EE6;
                    local_24f = (int)func_00409007;
                    local_20g = (int)func_00409026;
                    local_1Ch = (int)func_00409D31;
                    local_18b = (int)func_00409D79;
                    func_006667B2((int)local_30k, arg0);
                }
                if (D_0099C724) {
                    D_0099C724 = 0;
                    local_4i = 1;
                }
            }
        }
    }
}

/* @draft 0x0041CC22 ff7 func_0041CC22 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0041CC22(void)
{
    memset((char *)&D_00999DF8[0], 0, 376);
    memset((char *)&D_0099C420[0].f00, 0, 768);
    memset((char *)&D_0099E248[0].f00, 0, 0x600);
    memset((char *)&D_0099D0B8[0].f00, 0, 0x700);
    D_0099A1B8 = 0;
    D_0099A070 = 0;
    D_0099A1B4 = 0;
    memset((char *)&D_0099C750, 0, 0x94c);
    memset((char *)&D_0099A1C0[0].f00, 0, 0x222c);
    func_00431FB0();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0041CC9D ff7 func_0041CC9D */
void func_0041CC9D(int arg0, int arg1)
{
    u8 local_8a;
    int local_4i;

    switch (arg0) {
    case 256:
        local_4i = arg1;
        switch (local_4i) {
        case 122:
            D_0099E868++;
            if (D_0099E868 >= 3) {
                D_0099E868 = 0;
            }
        }
        break;
    case 258:
        local_8a = arg1;
        switch (local_8a) {
        case 91:
            D_007B6B08 -= 1.0;
            if (D_007B6B08 <= 0.0) {
                *(int *)&D_007B6B08 = 0;
                D_007B6B0C = 0;
            }
            break;
        case 93:
            D_007B6B08 += 1.0;
            if (D_007B6B08 >= D_007B6B10) {
                *(int *)&D_007B6B08 = *(int *)&D_007B6B10;
                D_007B6B0C = D_007B6B14;
            }
            break;
        case 123:
            D_007B6B10 -= 1.0;
            if (D_007B6B10 <= D_007B6B08) {
                *(int *)&D_007B6B10 = *(int *)&D_007B6B08;
                D_007B6B14 = D_007B6B0C;
            }
            break;
        case 125:
            D_007B6B10 += 1.0;
            if (D_007B6B10 >= 60.0) {
                *(int *)&D_007B6B10 = 0;
                D_007B6B14 = 0x404e0000;
            }
            break;
        case 108:
            D_007B6AF8 ^= 1;
        }
    }
}

/* @draft 0x0041CE74 ff7 func_0041CE74 */
void func_0041CE74(void)
{
}
