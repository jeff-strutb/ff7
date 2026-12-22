#include "game.h"

/* @draft 0x004356E0 ff7 func_004356E0 */
void func_004356E0(int arg0)
{
    if (D_007B8ACC == arg0) {
        D_007B8ACC = -1;
    }
}

/* WHAT IT DOES: Runs the queue of battle actions up to one priority.
 * HOW: A state machine over three records: the priority level that is searched, the step of the action
 *      found and the step of its execution. It takes the oldest entry of a level, checks that its actor can
 *      act, runs it, and goes back to the first level. From level 5 on, an actor that is not ready has the
 *      entry put aside in a table of its own. It stops when nothing is left below the limit or when an
 *      action has to wait.
 * Entry: the priority level to stop at. Exit: 1 when that level was reached, 0 otherwise. */
/* @implements 0x004356F9 ff7 func_004356F9 */
int func_004356F9(int arg0)
{
    int local_10i;
    S_004356F9_mC *local_Cd;
    int local_8e;
    int local_4i;

    while (!D_009A0118 && !D_009A013C) {
        switch ((u32)D_009A0138) {
        case 0:
            D_009A0124 = 0;
            D_009A012C = 0;
            D_009A0120 = 0;
            D_009A0138 = 1;
        case 1:
            if (D_009A0124 == arg0) {
                D_009A0138 = 5;
                break;
            }
            D_0099C3C2 = D_009A0124;
            if (D_0099B19C[D_009A0124] != D_0099B1A3[D_009A0124]) {
                D_009A0138 = 2;
            } else {
                D_009A0138 = 4;
                break;
            }
        case 2:
            for (D_009A012C = 0; D_009A012C < 64; D_009A012C++) {
                if (D_0099AF3C[D_009A012C].f00 == D_009A0124 && D_0099AF3C[D_009A012C].f01 == D_0099B19C[D_009A0124]) {
                    *(Block8 *)&D_0099AF34 = *(Block8 *)((char *)D_0099AF3C + D_009A012C * 8);
                    D_0099AF3C[D_009A012C].f00 = 255;
                    break;
                }
            }
            D_0099B19C[D_009A0124]++;
            if (D_009A012C != 64) {
                D_009A0138 = 3;
            } else {
                D_009A0138 = 4;
                break;
            }
        case 3:
            switch ((u32)D_009A0140) {
            case 0:
                D_009A0130 = D_0099AF36;
                if (D_009A0130 == -1) {
                    D_009A0138 = 5;
                    break;
                }
                if (D_009A0130 != 3) {
                    D_009A0140 = 1;
                } else {
                    D_009A0140 = 2;
                    break;
                }
            case 1:
                if (D_0099C78C[D_009A0130].f08 == -1) {
                    D_009A0140 = 0;
                    D_009A0138 = 5;
                    break;
                }
                if (D_009A0124 > 0 && D_0099C78C[D_009A0130].f00 & 1) {
                    D_009A0140 = 0;
                    D_009A0138 = 5;
                    break;
                }
                if (D_009A0124 >= 5) {
                    if (!D_0099A1C0[D_009A0130].f02) {
                        ((Block8 *)D_0099B13C)[D_009A0130] = *(Block8 *)&D_0099AF34;
                        D_009A0140 = 0;
                        D_009A0138 = 5;
                        break;
                    }
                    func_004369CB(D_009A0130);
                }
                D_009A0140 = 2;
            case 2:
                if (D_0099AF37 == -1) {
                    local_4i = 0;
                    local_8e = 0;
                    if (D_009A0130 >= 4) {
                        local_Cd = (S_004356F9_mC *)D_0099A1C0[D_009A0130].f38;
                        if (D_0099C78C[D_009A0130].f00 & 0x80 && !(local_Cd->f9A & 1)) {
                            local_4i = 1;
                        }
                        if (D_0099C78C[D_009A0130].f00 & (int)D_00800000) {
                            local_4i = 1;
                        }
                        if (local_4i) {
                            local_8e = local_Cd->f94;
                        }
                    }
                    if (D_0099C78C[D_009A0130].f00 & 0x400000) {
                        D_009A0140 = 0;
                        D_009A0138 = 5;
                        break;
                    }
                    if (local_4i) {
                        func_004325F7(D_009A0130, 2, 32, func_005C7DEA(local_8e), 0);
                    } else if (D_0099C78C[D_009A0130].f04 & 0x10) {
                        func_00436E5F(1);
                        func_005C8650(D_009A0130, 1, 2);
                        if (D_0099B19E == D_0099B1A5) {
                            func_004369CB(D_009A0130);
                        }
                        D_009A0120 = 1;
                    }
                    D_009A0140 = 4;
                    break;
                }
                D_009A0140 = 3;
            case 3:
                switch (D_009A0144) {
                case 0:
                    if (D_0099C77C & 8) {
                        for (local_10i = 0; local_10i < 3; local_10i++) {
                            func_004350A9(0, local_10i, 4, 0);
                        }
                    }
                    if (D_009A0130 < 3 && (D_0099AF34 >= 5 && D_0099C78C[D_009A0130].f00 & (int)D_00800000)) {
                        D_0099AF37 = func_0043737B(D_009A0130);
                        *(s16 *)&D_0099AF38 = 0;
                        D_0099AF3A = 0;
                        func_005C7F04(D_009A0130, 6);
                    }
                    D_009A0144 = 1;
                case 1:
                    func_00435CF1((S_00435CF1_8 *)&D_0099AF34);
                    if (D_009A011C) {
                        D_009A0144 = 0;
                        D_009A0140 = 4;
                    } else {
                        D_009A013C = 1;
                    }
                }
                break;
            case 4:
                func_005C88A1();
                D_009A0140 = 0;
                D_009A0138 = 5;
            }
            break;
        case 4:
            D_009A0124++;
            D_009A0138 = 1;
            break;
        case 5:
            if (D_009A0120) {
                D_009A0138 = 0;
            } else {
                D_009A0138 = 0;
                D_009A0118 = 1;
                if (D_009A0124 == arg0) {
                    func_004369CB(-1);
                }
            }
        }
    }
    D_009A013C = 0;
    return D_009A0124 == arg0;
}

/* @draft 0x00435CF1 ff7 func_00435CF1 */
void func_00435CF1(S_00435CF1_8 *arg0)
{
    int local_30k;
    int local_2Ck;
    s16 local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    S_00435CF1_m18 *local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    switch (D_009A0134) {
    case 0:
        D_009A011C = 0;
        D_009A0110 = 0;
        D_0099C3C0 = 0;
        func_005C8AF0();
        if (arg0->f00 >= 2) {
            D_0099C3E0 = 1 << arg0->f02;
        }
        D_0099C750 = arg0->f03 & 0x3f;
        D_0099C751 = arg0->f04 & 0xffff;
        if (arg0->f00 > 0) {
            for (local_14p = 0; local_14p < 10; local_14p++) {
                func_005C8650(local_14p, 7, 0);
            }
        }
        for (local_14p = 0; local_14p < 256; local_14p++) {
            *(int *)((char *)D_0098E4BC + local_14p * 4) = 0;
        }
        D_009A0114 = arg0->f02;
        local_1Ch = -1;
        if (arg0->f03 & 0x40) {
            for (local_14p = 0; local_14p < 2; local_14p++) {
                if (*(u16 *)((char *)D_0099A468 + D_009A0114 * 52 + local_14p * 2 + 24) != 0xffff) {
                    local_1Ch = *(u16 *)((char *)D_0099A468 + D_009A0114 * 52 + local_14p * 2 + 24);
                    *(s16 *)((char *)D_0099A468 + D_009A0114 * 52 + local_14p * 2 + 24) = 0xffff;
                    break;
                }
            }
        }
        arg0->f03 &= 0x3f;
        if (D_009A0114 < 3 && (D_0099C78C[D_009A0114].f00 & 0x800 && arg0->f03 == func_0043737B(D_009A0114))) {
            arg0->f03 = 1;
            arg0->f06 = func_005C8025(arg0->f06);
        }
        D_0098E4BC->f00 = D_009A0114;
        D_0098E4BC->f0C = arg0->f03;
        D_0098E4BC->f10 = arg0->f04 & 0xffff;
        D_0098E4BC->f18 = arg0->f06;
        D_0098E4BC->f04 = D_0099C78C[D_009A0114].f09;
        D_0098E4BC->fC8 = D_0099C78C[D_009A0114].f00;
        D_0098E4BC->f1C = 1;
        D_0098E4BC->f20 = D_007AD400[D_0098E4BC->f0C].f00;
        D_0098E4BC->f40 = D_007AD400[D_0098E4BC->f0C].f01;
        D_0098E4BC->f90 = D_007AD400[D_0098E4BC->f0C].f02;
        D_0098E4BC->f14 = -1;
        D_0098E4BC->f54 = -1;
        D_0098E4BC->f58 = -1;
        D_0098E4BC->f5C = -1;
        D_0098E4BC->f68 = -1;
        D_0098E4BC->f08 = -1;
        D_0098E4BC->f6C = -1;
        D_0098E4BC->f60 = -1;
        D_0098E4BC->f64 = -1;
        D_0098E4BC->fBC = -1;
        D_0098E4BC->fDC = -1;
        D_0098E4BC->fE4 = -1;
        D_0098E4BC->f30 = 1 << D_009A0114;
        D_0098E4BC->f94 = D_0098E4BC->f18;
        D_0098E4BC->f98 = D_0098E4BC->f10;
        D_0098E4BC->fB4 = 1;
        D_0098E4BC->f8C = 255;
        for (local_14p = 0; local_14p < 8; local_14p++) {
            *(u8 *)((char *)D_0098E4BC + local_14p + 208) = 255;
        }
        if (!D_0098E4BC->f94) {
            if (D_009A0114 < 3) {
                D_0098E4BC->f90 |= 0x200;
            }
        } else {
            if (func_005C7FF0(D_0098E4BC->f94) > 1) {
                D_0098E4BC->f90 |= 0x200;
            }
        }
        D_0098E4BC->f50 = 255;
        if (D_0098E4BC->f0C < 32) {
            D_0098E4BC->f50 = D_00DAAB78[D_0098E4BC->f0C].f01;
        }
        if (local_1Ch != -1) {
            if (local_1Ch >> 8) {
                func_005CA781(local_1Ch >> 8);
            }
            D_0098E4BC->fF0 = local_1Ch & 0xff;
            D_0098E4BC->f90 |= 0x400000;
        }
        if (D_009A0114 < 3 && (func_005CA9F6(D_009A0114), local_18c = (S_00435CF1_m18 *)(D_009A0114 * 0x440 + (int)D_00DABACC), !(D_0098E4BC->f90 & 0x400000))) {
            for (local_14p = 0; local_14p < 16; local_14p++) {
                if (local_18c[local_14p].f00 == D_0098E4BC->f0C) {
                    if (D_0099AF34 >= 5) {
                        D_0098E4BC->fF0 = local_18c[local_14p].f05;
                    }
                    switch ((u32)D_0098E4BC->f0C) {
                    case 5:
                    case 6:
                    case 9:
                    case 10:
                    case 11:
                    case 17:
                        if (D_0098E4BC->f90 & 0x200) {
                            if (local_18c[local_14p].f04) {
                                local_18c[local_14p].f04--;
                                func_004350A9(2, D_009A0114, 21, 1);
                            } else {
                                D_0098E4BC->f90 |= 0x100000;
                            }
                        }
                        D_0098E4BC->f50 = local_18c[local_14p].f02;
                    }
                    break;
                }
            }
        }
        if (D_0099A1C0[D_009A0114].f29 & 0x80) {
            D_0099A1C0[D_009A0114].f29 &= 0x7f;
            if (D_0099A1C0[D_009A0114].f3C == 0x1e61) {
                D_0099C3C6 = 81;
                D_0099C3C8 = 47;
            }
        }
        D_0098E4BC->f28 = D_0098E4BC->f0C;
        for (local_14p = 0; local_14p < 3; local_14p++) {
            if (D_0098E4BC->f28 == D_007AD508[local_14p].f00) {
                D_0098E4BC->f28 = D_007AD508[local_14p].f04;
            }
        }
        if (D_0098E4BC->f0C < 32) {
            D_0098E4BC->f60 = D_00DAAB78[D_0098E4BC->f0C].f04;
            D_0098E4BC->f64 = D_00DAAB78[D_0098E4BC->f0C].f06;
        }
        if (D_009A0114 >= 4) {
            D_0098E4BC->f08 = D_00999E44[D_009A0114 - 4].f00;
        }
        if (D_0099A1C0[D_009A0114].f29 & 4) {
            local_28i = D_009A0114;
            func_005C7CC9(D_009A0114, 122, 1, (u16 *)(int)&local_28i);
            D_0099A1C0[D_009A0114].f29 &= 0xfb;
        }
        D_009A0134 = 1;
    case 1:
        if (1) {
            local_20d = D_009A0078[D_0098E4BC->f0C];
            while ((local_24g = D_007AD498[local_20d++]) != 31) {
                if (local_24g != 20) {
                    ((int (*)())D_008F4E48[local_24g])();
                    D_009A0134 = 2;
                } else {
                    D_009A0128 = 0;
                    ((int (*)())D_008F4E48[local_24g])();
                    if (D_009A0128) {
                        D_009A0110 = 0;
                        D_009A0134 = 2;
                    } else {
                        D_009A0110 = 1;
                        break;
                    }
                }
            }
        }
        if (D_009A0110) {
            return;
        }
    case 2:
        func_00436C62();
        if (D_009A0114 < 3 && (D_0098E4BC->f0C != 12 && D_0098E4BC->f0C < 32)) {
            local_30k = D_0099A1C0[D_009A0114].f2A;
            for (local_2Ck = 0; local_2Ck < 2; local_2Ck++) {
                if (arg0->f00 != 3 && (D_0099B18D[local_2Ck].f01 != D_009A0114 || (D_0099B18D[local_2Ck].f00 != local_30k || D_0098E4BC->f0C < 21))) {
                    D_0099B18D[local_2Ck].f01 = D_009A0114;
                    D_0099B18D[local_2Ck].f00 = local_30k;
                    D_0099B18D[local_2Ck].f02 = D_0098E4BC->f0C;
                    D_0099B18D[local_2Ck].f03 = D_0098E4BC->f10;
                    D_0099B18D[local_2Ck].f05 = D_0098E4BC->f94;
                    D_0099C3E2[local_2Ck] = D_0098E4BC->fF0;
                    if (D_0098E4BC->fF8) {
                        D_0099C3E2[local_2Ck] |= D_0098E4BC->fF8 * 256;
                    }
                    if (local_2Ck + 1 < 2) {
                        D_0099B196[local_2Ck].f00 = 255;
                    }
                    break;
                }
            }
        }
        if (D_0098E4BC->f90 & 0x800) {
            func_004325F7(D_009A0114, 3, 1, 0, D_0098E4BC->f94);
        }
        if (D_0098E4BC->f28 == 6) {
            D_0098E4BC->f78 = 0;
            D_0098E4BC->fA8 = 0;
        }
        D_0099C77E = D_0098E4BC->f6C;
        D_0099C750 = D_0098E4BC->f0C;
        D_0099C751 = D_0098E4BC->f10;
        D_0099C77A = D_0098E4BC->f2C;
        D_0099C774 = D_0098E4BC->f44;
        local_8h = ~(D_0099C3D4 | D_0099C3E8);
        local_Cj = D_0098E4BC->f78 & local_8h;
        local_10a = D_0098E4BC->fA8 & local_8h;
        local_4i = D_0098E4BC->f7C & local_8h;
        for (local_14p = 0; local_14p < 10; local_14p++) {
            if (local_4i & 1 << local_14p) {
                D_0099C78C[local_14p].f1A = 1 << D_009A0114;
                func_005C8952(D_009A0114, local_14p, 0);
            } else if (local_Cj & 1 << local_14p && (!(D_0099C3E0 & 1 << local_14p) && !(D_0099C78C[local_14p].f00 & 0x2404404))) {
                D_0099C3E0 |= 1 << local_14p;
                D_0099C78C[local_14p].f1A = 1 << D_009A0114;
                func_005C8650(local_14p, 2, 0);
                if (local_10a & 1 << local_14p) {
                    if (D_009A0114 >= 4) {
                        func_005C8C6A(local_14p, 2);
                    }
                    if (D_0099C77E & 4) {
                        D_0099C78C[local_14p].f1E = 1 << D_009A0114;
                        func_005C8650(local_14p, 5, 0);
                    } else {
                        D_0099C78C[local_14p].f1C = 1 << D_009A0114;
                        func_005C8650(local_14p, 4, 0);
                    }
                }
            }
        }
        func_00436AF4();
        if (D_0099E864) {
            D_0099E864--;
        } else if (arg0->f00 <= 2) {
            D_0099A1C0[D_009A0114].f2A++;
        }
        D_009A0134 = 0;
        D_009A011C = 1;
    }
}

/* @draft 0x004369CB ff7 func_004369CB */
void func_004369CB(int arg0)
{
    int local_4i;

    if (D_007B8ACC != -1) {
        if (D_007B8ACC != arg0) {
            for (local_4i = 0; local_4i < 64; local_4i++) {
                if (D_0099AF3C[local_4i].f00 == 6 && D_0099AF3C[local_4i].f02 == D_007B8ACC) {
                    break;
                }
            }
            if (local_4i == 64) {
                D_0099A1C0[D_007B8ACC].f2A++;
                func_00433082(D_007B8ACC);
                func_004350A9(0, D_007B8ACC, 0, 0);
            }
            D_007B8ACC = arg0;
        }
    } else {
        D_007B8ACC = arg0;
    }
}

/* @draft 0x00436A8B ff7 func_00436A8B */
void func_00436A8B(void)
{
    int local_Cb;
    int local_8;
    u32 local_4i;

    local_Cb = 0;
    local_4i = 0;
    for (local_8 = 0; local_4i < 109; local_4i++) {
        if (local_4i == local_8) {
            D_009A0078[local_Cb] = local_4i;
            local_Cb++;
        }
        if (D_007AD498[local_4i] == 31) {
            local_8 = local_4i + 1;
        }
    }
}

/* @draft 0x00436AF4 ff7 func_00436AF4 */
void func_00436AF4(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_0099C78C[local_4i].f2C == 0x1e61 && (!(D_0099A1C0[local_4i].f29 & 0x80) && D_0099C3EA++ < 64)) {
            D_0099A1C0[local_4i].f29 |= 0x80;
            func_004325F7(local_4i, 1, 1, 0, 0);
        }
    }
}
