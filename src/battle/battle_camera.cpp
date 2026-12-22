#include "game.h"

/* @draft 0x005C0C10 ff7 func_005C0C10 */
S_00428FFC_mC *func_005C0C10(int arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_D0c;
    int local_CCd;
    S_00673C7E_8 *local_C8n;
    int local_C4;
    int local_C0k[17];
    S_00428FFC_mC *local_7Cc;
    S_005DFD30_8 *local_78m;
    int local_74l[29];

    local_C4 = 0;
    local_7Cc = 0;
    if (arg1) {
        local_78m = (S_005DFD30_8 *)(int)local_C0k;
        local_C8n = (S_00673C7E_8 *)(int)local_74l;
        func_005DFD30(local_78m);
        func_00673C7E(local_C8n);
        func_00673D79(arg0, local_C8n);
        func_00429982(local_C4, 5, local_78m, local_C8n);
        local_C8n->f00 |= 0x100000;
        local_C8n->f00 |= 0x2000;
        local_C8n->f00 |= 0x4000;
        local_C8n->f00 |= 0x800;
        local_C8n->f00 |= 0x2000000;
        if (local_78m->f28 || !local_78m->f2C) {
            local_7Cc = func_005E3870(local_78m, local_C8n, arg1);
        }
        if (local_78m->f2C) {
            local_CCd = 0;
            local_D0c = func_005E0F30(1, (S_0067D642_8 *)((int)local_C8n + 64), arg1);
            if (local_D0c) {
                func_005E0170((int *)local_7Cc);
                local_7Cc = func_005E140A(1, local_CCd, local_D0c, local_78m, local_C8n, arg1);
                func_005E0E5D(0, local_D0c);
            }
        }
    }
    return local_7Cc;
}

/* @draft 0x005C0DA9 ff7 func_005C0DA9 */
void func_005C0DA9(void)
{
    func_005BEBC0((int)func_005C0DBB);
}

/* @draft 0x005C0DBB ff7 func_005C0DBB */
void func_005C0DBB(void)
{
    int local_14i;
    int local_10d;
    S_00428FFC_mC *local_Cf;
    S_00428FFC_mC *local_8f;
    int local_4i;

    D_00BE3560 = 0;
    switch (D_00BECDC8[D_00BE3A68].f02) {
    case 0:
        D_00BECDC8[D_00BE3A68].f02++;
        D_00BECDC8[D_00BE3A68].f04 = 14;
        D_00BEE7A0 = 14;
        func_0073F14F(41);
        for (local_4i = 0; local_4i < 3; local_4i++) {
            D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 2;
        }
        if (D_00BEE790 == 4) {
            func_005C12AF();
        }
        break;
    case 1:
        if (!D_00BECDC8[D_00BE3A68].f04) {
            D_00BEC99C = 1;
            D_00BD2828[0].f25 = D_00BD2828[0].f25 | 2;
            D_00BD4339 = D_00BD4339 | 2;
            D_00BD5E25 = D_00BD5E25 | 2;
            D_00BECDC8[D_00BE3A68].f02++;
            D_00BECDC8[D_00BE3A68].f04 = 45;
            if (D_007B70D8) {
            } else {
                func_00429292();
            }
            local_14i = D_00BD2828[D_00BD2820].f22;
            local_8f = (S_00428FFC_mC *)D_008F4BA0[local_14i].f00;
            local_10d = D_008F4BA0[local_14i].f04;
            local_Cf = func_005C0C10(local_10d, local_8f);
            func_00429308((int *)local_Cf, D_0099F688);
            switch ((u32)D_00BD2828[D_00BD2820].f22) {
            case 7:
                D_00BEE79C = func_00497829(D_00BEE7A8, D_00BD2820);
                break;
            case 0:
                D_00BEE79C = func_00509946(D_00BEE7A8, D_00BD2820);
                break;
            case 16:
                D_00BEE79C = func_00507B01(D_00BEE7A8, D_00BD2820);
                break;
            case 1:
                D_00BEE79C = func_0058E381(D_00BEE7A8, D_00BD2820);
                break;
            case 12:
                D_00BEE79C = func_004B62C1(D_00BEE7A8, D_00BD2820);
                break;
            case 10:
                D_00BEE79C = func_00515071(D_00BEE7A8, D_00BD2820);
                break;
            case 9:
                D_00BEE79C = func_00501401(D_00BEE7A8, D_00BD2820);
                break;
            case 8:
                D_00BEE79C = func_004F9801(D_00BEE7A8, D_00BD2820);
                break;
            case 3:
                D_00BEE79C = func_00596F61(D_00BEE7A8, D_00BD2820);
                break;
            case 6:
                D_00BEE79C = func_005B03FB(D_00BEE7A8, D_00BD2820);
                break;
            case 4:
                D_00BEE79C = func_0059B14A(D_00BEE7A8, D_00BD2820);
                break;
            case 11:
                D_00BEE79C = func_0048C211(D_00BEE7A8, D_00BD2820);
                break;
            case 14:
                D_00BEE79C = func_00483531(D_00BEE7A8, D_00BD2820);
                break;
            case 5:
                D_00BEE79C = func_004A5AD1(D_00BEE7A8, D_00BD2820);
                break;
            case 17:
                D_00BEE79C = func_004A0A51(D_00BEE7A8, D_00BD2820);
                break;
            case 2:
                D_00BEE79C = func_00592731(D_00BEE7A8, D_00BD2820);
                break;
            case 13:
                D_00BEE79C = func_004D56C1(D_00BEE7A8, D_00BD2820);
                break;
            case 15:
                func_004767B2(D_00BEE7A8, D_00BD2820);
                D_00BECDC8[D_00BE3A68].f00 = 0xffff;
                return;
            }
            func_005C1D60();
            D_00BD7911 = D_00BD7911 | 0x10;
            D_00BECDC8[D_00BE3A68].f00 = 0xffff;
        } else {
            D_00BECDC8[D_00BE3A68].f04--;
        }
    }
}

/* @draft 0x005C12AF ff7 func_005C12AF */
void func_005C12AF(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 4; local_4i < 10; local_4i++) {
        D_00BD2758[local_4i] = D_00BD2828[local_4i].f25;
        D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 2;
    }
    for (local_4i = 4; local_4i < 10; local_4i++) {
        if (D_00BD2758[local_4i] & 4) {
            D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E & ~0x2;
        }
        if (D_00BEE7A8 & 1 << local_4i) {
            for (local_8a = 4; local_8a < 10; local_8a++) {
                if (D_00BEE750[local_4i].f00 == D_00BEE750[local_8a].f00 && D_00BEE750[local_4i].f04 == D_00BEE750[local_8a].f04) {
                    D_00BD2828[local_8a].f3E = D_00BD2828[local_8a].f3E & ~0x2;
                }
            }
        }
    }
}

/* @draft 0x005C13F4 ff7 func_005C13F4 */
void func_005C13F4(int arg0, int arg1)
{
    int local_10i;
    S_00428FFC_mC *local_Cd;
    S_00428FFC_mC *local_8e;
    int local_4i;

    local_4i = -1;
    if (D_007B70D8) {
    } else {
        func_00429292();
    }
    D_00BE3560 = 1;
    switch (D_00BD2828[D_00BD2820].f23) {
    case 20:
        switch (D_00BD2828[D_00BD2820].f22) {
        case 61:
            D_00BEE79C = func_00561B90(arg0, D_00BD2820);
            local_4i = 0;
            break;
        case 58:
            D_00BEE79C = func_005D7690(arg0, D_00BD2820);
            local_4i = 1;
            break;
        case 57:
            D_00BEE79C = func_005D70F0(arg0, D_00BD2820);
            local_4i = 2;
        }
        break;
    case 13:
        switch (D_00BD2828[D_00BD2820].f22) {
        case 18:
            D_00BEE79C = func_0055FDEE(arg0, D_00BD2820);
            local_4i = 5;
            break;
        case 20:
            D_00BEE79C = func_00565EC0(arg0, D_00BD2820);
            local_4i = 3;
            break;
        case 21:
            D_00BEE79C = func_00565EE6(arg0, D_00BD2820);
            local_4i = 3;
            break;
        case 5:
            D_00BEE79C = func_005643DC(arg0, D_00BD2820);
            local_4i = 4;
        }
        break;
    case 32:
        switch (D_00BD2828[D_00BD2820].f22) {
        case 50:
            D_00BEE79C = func_004EE870(arg0, D_00BD2820);
            local_4i = 3;
            break;
        case 144:
            D_00BEE79C = func_00564402(arg0, D_00BD2820);
            local_4i = 4;
        }
        break;
    case 2:
        switch (D_00BD2828[D_00BD2820].f22) {
        case 7:
            D_00BEE79C = func_00564390(arg0, D_00BD2820);
            local_4i = 4;
            break;
        case 8:
            D_00BEE79C = func_005643B6(arg0, D_00BD2820);
            local_4i = 4;
            break;
        case 24:
            D_00BEE79C = func_00561B90(arg0, D_00BD2820);
            local_4i = 0;
            break;
        case 12:
            D_00BEE79C = func_0055FDD0(arg0, D_00BD2820);
            local_4i = 5;
        }
        break;
    case 4:
        switch (D_00BD2828[D_00BD2820].f22) {
        case 24:
            D_00BEE79C = func_00561B90(arg0, D_00BD2820);
            local_4i = 0;
            break;
        case 29:
            D_00BEE79C = func_0055FDD0(arg0, D_00BD2820);
            local_4i = 5;
        }
    }
    if (local_4i >= 0 && local_4i < 6) {
        local_8e = (S_00428FFC_mC *)D_008F4C30[local_4i];
        local_10i = 6;
        local_Cd = func_005C0C10(local_10i, local_8e);
        func_00429308((int *)local_Cd, D_0099F688);
    }
    D_00BD7912 = 0;
    func_005C1D60();
    D_00BD7911 = D_00BD7911 | 0x10;
}

/* @draft 0x005C182C ff7 func_005C182C */
void func_005C182C(void)
{
    int local_4i;

    switch (D_00BEDA50[D_00BE44A4].f02) {
    case 0:
        if (!D_00BF756C) {
            for (local_4i = 0; local_4i < 3; local_4i++) {
                D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 4;
                if (D_00DB1818[local_4i] != 255) {
                    D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 & ~0x2;
                }
            }
            if (D_00BEE790 == 4) {
                func_005C1975();
            }
            D_00BEDA50[D_00BE44A4].f02 = 1;
            D_00BEDA50[D_00BE44A4].f04 = 14;
            D_00BEE7A0 = 14;
        }
        break;
    default:
        if (!D_00BEDA50[D_00BE44A4].f04) {
            D_00BEDA50[D_00BE44A4].f00 = 0xffff;
            D_00BEC99C = 0;
            D_00BD7912 = 1;
        } else {
            D_00BEDA50[D_00BE44A4].f04--;
        }
    }
}

/* @draft 0x005C1975 ff7 func_005C1975 */
void func_005C1975(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 4; local_4i < 10; local_4i++) {
        if (!(D_00BEE7A8 & 1 << local_4i) && !(D_00BD2758[local_4i] & 4)) {
            D_00BD2828[local_4i].f3E = D_00BD2828[local_4i].f3E | 4;
            D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 & ~0x4;
        }
    }
    for (local_4i = 4; local_4i < 10; local_4i++) {
        if (D_00BEE7A8 & 1 << local_4i) {
            for (local_8a = 4; local_8a < 10; local_8a++) {
                if (local_4i != local_8a && (D_00BEE750[local_4i].f00 == D_00BEE750[local_8a].f00 && D_00BEE750[local_4i].f04 == D_00BEE750[local_8a].f04)) {
                    D_00BD2828[local_8a].f3E = D_00BD2828[local_8a].f3E & ~0x4;
                    D_00BD2828[local_8a].f25 = D_00BD2828[local_8a].f25 & ~0x4;
                }
            }
        }
    }
}

/* WHAT IT DOES: Runs the camera of an effect for one frame.
 * HOW: At the end marker the task stops itself and starts the one that follows. On the first frame it keeps
 *      the camera position. Then it moves the camera and chooses how the view is set. Each empty if (0) is
 *      a test the compiler left out: no code of it is left, only a gap in the order the registers are used.
 * Entry: nothing. Exit: nothing; the camera state is changed. */
/* @implements 0x005C1AF1 ff7 func_005C1AF1 */
void func_005C1AF1(void)
{
    if (D_00BEE498 == 255) {
        D_00BECDC8[D_00BE3A68].f00 = 0xffff;
        if (!D_00BE3560) {
            func_005BED02((int)func_005C182C);
        } else {
            func_005BED02((int)func_005C1BFF);
        }
    }
    if (!*(s8 *)&D_00BEE498) {
        D_00BD7A52 = D_00BEE4B0;
        D_00BD7A54 = D_00BEE4B2;
        D_00BD7A56 = D_00BEE4B4;
        D_00BD7A4C = D_00BEE1DC;
        D_00BEE498 = 1;
        D_00BEC98C = 1;
    }
    func_0042C28C(3);
    func_005C1D0A();
    if (D_00BE3560 && !D_00BECDC8[D_00BE3A68].f02) {
        D_00BECDC8[D_00BE3A68].f02 = 1;
        if (0) {
            /* left out by the compiler */
        }
    } else if (D_00BEE498 == 255) {
        func_0042976D(0, 0, 3);
    } else {
        func_0042976D(1, 0, 3);
    }
}

/* @draft 0x005C1BFF ff7 func_005C1BFF */
void func_005C1BFF(void)
{
    switch (D_00BEDA50[D_00BE44A4].f02) {
    case 0:
        D_00BD792A = D_00BD792A | 2;
        D_00BEDA50[D_00BE44A4].f02 = 1;
        D_00BEDA50[D_00BE44A4].f04 = 14;
        D_00BEE7A0 = 14;
        break;
    default:
        if (!D_00BEDA50[D_00BE44A4].f04) {
            D_00BD7911 = D_00BD7911 | 2;
            D_00BD7911 = D_00BD7911 & ~0x10;
            D_00BEDA50[D_00BE44A4].f00 = 0xffff;
            D_00BD7912 = 1;
            func_0042976D(0, 0, 3);
            return;
        }
        D_00BEDA50[D_00BE44A4].f04--;
    }
    func_0042C28C(3);
    func_005C1D0A();
    func_0042976D(1, 0, 3);
}

/* @draft 0x005C1D0A ff7 func_005C1D0A */
void func_005C1D0A(void)
{
    int *local_8a;
    int *local_4i;

    if (!(D_00BD7911 & 2) && D_0099F688) {
        local_8a = D_0099F688->f50;
        if (local_8a) {
            local_4i = (int *)*local_8a;
            D_00BD8494 = local_8a;
            RunActorScript(3, (int)local_4i, 0, 0);
        }
    }
}

/* @draft 0x005C1D60 ff7 func_005C1D60 */
void func_005C1D60(void)
{
    int *local_10i;
    int local_Cd;
    int *local_8e;
    int local_4i;

    local_4i = D_00BEE79C;
    if (D_0099F688) {
        local_10i = D_0099F688->f50;
        if (local_10i) {
            local_8e = (int *)*local_10i;
            for (local_Cd = 0; local_Cd < 8; local_Cd++) {
                local_8e[local_Cd] += *local_10i;
            }
        }
        func_004308F1(3, 0, 0);
    }
    D_00BD78F4 = 0;
    D_00BD78F6 = 0;
    D_00BD7913 = 0;
    D_00BD78F2 = 0x1000;
    D_00BE3BFF = 0;
    D_00BE3BFC = 0;
    D_00BE3BD0 = 448;
    D_00BE3BD2 = 512;
    D_00BE3BD4 = 448;
    D_00BE3BD6 = 0;
    for (local_Cd = 0; local_Cd < 6; local_Cd++) {
        D_00BE3BDA[local_Cd] = D_008F4C48[local_Cd];
        D_00BE3BE6[local_Cd] = D_008F4C54[local_Cd];
    }
    D_00BD7902 = 0;
    D_00BD7900 = D_00BD7902;
    D_00BE3BFA = D_00BD7900;
    D_00BD7A56 = 0;
    D_00BD7A54 = D_00BD7A56;
    D_00BD7A52 = D_00BD7A54;
    D_00BD7A4E = 0;
    D_00BD7A4A = D_00BD7A4E;
    D_00BD7A4C = 0;
    for (local_Cd = 0; local_Cd < 16; local_Cd++) {
        D_00BD7917[local_Cd] = 0;
    }
    D_00BD7911 = 128;
    D_00BD792A = 0;
    D_00BD792A = D_00BD792A | 1;
    D_00BE44AB = 0;
    D_00BD78EE = D_00BE44AB;
}

/* @draft 0x005C1F2C ff7 func_005C1F2C */
void func_005C1F2C(void)
{
    int local_10i;
    int local_Cd;
    S_00428FFC_mC *local_8e;
    S_00428FFC_mC *local_4i;

    for (local_10i = 0; local_10i < 18; local_10i++) {
        local_4i = (S_00428FFC_mC *)D_008F4BA0[local_10i].f00;
        local_Cd = D_008F4BA0[local_10i].f04;
        local_8e = func_005C0C10(local_Cd, local_4i);
        func_005E0170((int *)local_8e);
    }
}

/* @draft 0x005C1F89 ff7 func_005C1F89 */
void func_005C1F89(void)
{
    int local_10i;
    int local_Cd;
    S_00428FFC_mC *local_8e;
    S_00428FFC_mC *local_4i;

    for (local_10i = 0; local_10i < 6; local_10i++) {
        local_4i = (S_00428FFC_mC *)D_008F4C30[local_10i];
        local_Cd = 6;
        local_8e = func_005C0C10(local_Cd, local_4i);
        func_005E0170((int *)local_8e);
    }
}

/* @draft 0x005C1FE0 ff7 func_005C1FE0 */
void func_005C1FE0(s16 arg0, s16 arg1)
{
    int local_4i;

    if (!D_00BE40DC) {
        for (local_4i = 0; local_4i < 3; local_4i++) {
            func_005C3F45(local_4i, arg1, arg0);
            func_005C2341(local_4i, arg1, arg0);
        }
        func_005BF1ED();
    }
}

/* WHAT IT DOES: Chooses where the camera starts from for an action.
 * HOW: The setting for camera movement, battle 78 and the number of the camera decide between the camera of
 *      the battle, the entry of the camera table in use, and entry 3 of that table. Seven camera numbers do
 *      not take the camera of the battle even when the movement is turned off.
 * Entry: the camera number, or -1 or -2 for a fixed choice. Exit: nothing; the camera state is changed. */
/* @implements 0x005C203E ff7 func_005C203E */
void func_005C203E(s16 arg0)
{
    if (D_00999E00 == 78) {
        D_00DB23FA = D_00DB23FA & ~0x100;
        D_00DB23FA = D_00DB23FA & ~0x200;
    }
    if (D_00BE44B4 == 100) {
        if ((D_00DB23FA & 0x300) == 256) {
            func_005C222D();
            return;
        }
        D_00BEC98C = 1;
        func_005C22C0(D_00BF7628);
    } else if (!D_0091065C && !D_00BEC99C) {
        func_005C2219();
    } else {
        switch (arg0) {
        case -1:
            if ((D_00DB23FA & 0x300) == 256) {
                func_005C222D();
            } else {
                func_005C2219();
            }
            break;
        case -2:
            D_00BEC98C = 1;
            func_005C22C0(D_00BF7628);
            break;
        default:
            if ((D_00DB23FA & 0x300) == 256) {
                if (arg0 == 59 || (arg0 == 60 || (arg0 == 69 || (arg0 == 89 || (arg0 == 109 || (arg0 == 119 || arg0 == 203)))))) {
                    if (D_00BE37D8 == 1) {
                        func_005C2219();
                    } else {
                        D_00BEC98C = 1;
                        func_005C22C0(D_00BF7628);
                    }
                } else {
                    func_005C222D();
                }
            } else if (D_00BE37D8 == 1) {
                if (D_00999E00 == 78) {
                    D_00BEC98C = 1;
                    func_005C22C0(D_00BF7628);
                } else {
                    func_005C2219();
                }
            } else {
                D_00BEC98C = 1;
                func_005C22C0(D_00BF7628);
            }
        }
    }
}

/* @draft 0x005C2219 ff7 func_005C2219 */
void func_005C2219(void)
{
    func_005C64CC();
    func_005C22C0(3);
}

/* @draft 0x005C222D ff7 func_005C222D */
void func_005C222D(void)
{
    D_00BE3808 = D_00999E14[D_00BEE1D8].f00;
    D_00BE380A = D_00999E14[D_00BEE1D8].f02;
    D_00BE380C = D_00999E14[D_00BEE1D8].f04;
    D_00BEC850 = D_00999E14[D_00BEE1D8].f06;
    D_00BEC852 = D_00999E14[D_00BEE1D8].f08;
    D_00BEC854 = D_00999E14[D_00BEE1D8].f0A;
}

/* @draft 0x005C22C0 ff7 func_005C22C0 */
void func_005C22C0(s16 arg0)
{
    D_00BE3808 = D_00BD27A0[arg0].f00;
    D_00BE380A = D_00BD27A0[arg0].f02;
    D_00BE380C = D_00BD27A0[arg0].f04;
    D_00BEC850 = D_00BD27E0[arg0].f00;
    D_00BEC852 = D_00BD27E0[arg0].f02;
    D_00BEC854 = D_00BD27E0[arg0].f04;
}

/* @draft 0x005C2341 ff7 func_005C2341 */
void func_005C2341(s8 arg0, s16 arg1, s16 arg2)
{
    S_005C2341_m18 *local_18;
    int local_14g;
    S_005C3F45_mC *local_10e;
    int local_Cg;
    int *local_8g;
    S_005C2341_m4 *local_4i;

    local_18 = (S_005C2341_m18 *)D_008F42AC;
    local_18->f00 = 1;
    local_10e = D_00992A6C;
    local_14g = local_10e->f00 - D_007AD360;
    local_8g = (int *)((int)D_00992A6C + local_14g);
    local_14g = local_8g[(arg2 * 3 + arg0)] - D_007AD360;
    local_18->f04 = (s8 *)((int)D_00992A6C + local_14g);
    if (arg2 == -3) {
        local_10e = D_00992A6C;
        local_14g = local_10e->f08 - D_007AD360;
        local_8g = (int *)((int)D_00992A6C + local_14g);
        local_14g = local_8g[arg0] - D_007AD360;
        local_18->f04 = (s8 *)((int)D_00992A6C + local_14g);
    }
    if (arg2 == -1) {
        local_18->f04 = (s8 *)D_008F4E2C;
    }
    if (arg2 == -2) {
        local_18->f04 = (s8 *)D_008F70D0[D_00BE37CC];
    }
    if (D_00BD27A0[arg0].f08 == 255) {
        D_00BD27A0[arg0].f0C = 0;
        D_00BD27A0[arg0].f08 = 0;
        D_00BD27A0[arg0].f0A = 0;
        D_00BD27A0[arg0].f0D = 0;
    }
    while (local_18->f00) {
        local_18->f01 = local_18->f04[D_00BD27A0[arg0].f08];
        D_00BD27A0[arg0].f08++;
        switch (*(u8 *)((char *)local_18 + 1)) {
        case 254:
            if (!D_00BD27A0[arg0].f0A) {
                local_18->f01 = local_18->f04[D_00BD27A0[arg0].f08];
                if (local_18->f01 == 192) {
                    D_00BD27A0[arg0].f08 = 0;
                    D_00BD27A0[arg0].f0A = 0;
                }
            }
            break;
        case 215:
            *D_00BF7698 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            *D_00BF769C = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            D_00BEE4A0[*D_00BF7698] = *D_00BF769C;
            FUN_00425458();
            break;
        case 213:
            *D_00BF7698 = func_005C53DB(local_18->f04, arg0);
            func_00430CA2(*D_00BF7698, -1, 64);
            break;
        case 214:
            func_00430CA2(268, -1, 64);
            D_00BEC990 = func_005BD3A6(250, 250, 250);
            break;
        case 217:
            D_00BD27A0[arg0].f00 = D_00BE3808;
            D_00BD27A0[arg0].f02 = D_00BE380A;
            D_00BD27A0[arg0].f04 = D_00BE380C;
            break;
        case 225:
            D_00BD27A0[arg0].f00 = D_00999E14[D_00BEE1D8].f00;
            D_00BD27A0[arg0].f02 = D_00999E14[D_00BEE1D8].f02;
            D_00BD27A0[arg0].f04 = D_00999E14[D_00BEE1D8].f04;
            break;
        case 221:
            D_00BEE1D8 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            break;
        case 226:
            local_Cg = func_005BEDA3((int)func_005C5B0C);
            local_4i = (S_005C2341_m4 *)(local_Cg * 40 + (int)&D_00BEE4B8[0].f00);
            local_4i->f06 = D_00999E14[D_00BEE1D8].f00;
            local_4i->f08 = D_00999E14[D_00BEE1D8].f02;
            local_4i->f0A = D_00999E14[D_00BEE1D8].f04;
            local_4i->f04 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            local_4i->f0C = D_00BD27A0[arg0].f00;
            local_4i->f0E = D_00BD27A0[arg0].f02;
            local_4i->f10 = D_00BD27A0[arg0].f04;
            local_4i->f12 = arg0;
            break;
        case 218:
            D_00BD27A0[arg0].f0D = 0;
            break;
        case 219:
            D_00BD27A0[arg0].f0D = 1;
            break;
        case 222:
            if (local_18->f04[D_00BD27A0[arg0].f08++]) {
                D_00BE40E4 = 3;
            }
            break;
        case 249:
            D_00BD27A0[arg0].f00 = func_005C53DB(local_18->f04, arg0);
            D_00BD27A0[arg0].f02 = func_005C53DB(local_18->f04, arg0);
            D_00BD27A0[arg0].f04 = func_005C53DB(local_18->f04, arg0);
            break;
        case 248:
            local_Cg = func_005BEDA3((int)func_005C3C7D);
            D_00BEE4B8[local_Cg].f08 = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_Cg].f0A = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_Cg].f0C = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_Cg].f0E = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_Cg].f06 = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_Cg].f04 = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_Cg].f18 = arg0;
            break;
        case 245:
            D_00BD27A0[arg0].f0A = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            break;
        case 244:
            if (D_00BD27A0[arg0].f0A) {
                D_00BD27A0[arg0].f0A--;
                D_00BD27A0[arg0].f08--;
                local_18->f00 = 0;
            }
            break;
        case 220:
            D_00BD27A0[arg0].f0C = 1;
            break;
        case 241:
            D_00BD27A0[arg0].f0C = 0;
            break;
        case 223:
            D_00BE40E4 = 15;
            break;
        case 243:
            *D_00BF76A4 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            *D_00BF76A0 = func_005C53DB(local_18->f04, arg0);
            local_18->f0A = 0x1000 - (D_00BD2828[D_00BE40E4].f160 + 0x800) + *D_00BF76A0;
            local_18->f08 = (D_00BD2828[D_00BD2820].f12 * D_00BD2828[D_00BD2820].f06 >> 12) + (D_00BD2828[D_00BE40E4].f12 * D_00BD2828[D_00BE40E4].f06 >> 12);
            D_00BD27A0[arg0].f00 = D_00BD2828[D_00BE40E4].f166 - (func_00661FF8(local_18->f0A) * local_18->f08 / 0x1000 << *D_00BF76A4);
            D_00BD27A0[arg0].f04 = D_00BD2828[D_00BE40E4].f16A + (func_00661FBD(local_18->f0A) * local_18->f08 / 0x1000 << *D_00BF76A4);
            D_00BD27A0[arg0].f02 = D_00BD27E0[arg0].f02 - func_005C53DB(local_18->f04, arg0);
            break;
        case 242:
            *D_00BF76A4 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            *D_00BF76A0 = func_005C53DB(local_18->f04, arg0);
            local_18->f0A = 0x1000 - (D_00BD2828[D_00BD2820].f160 + 0x800) + *D_00BF76A0;
            local_18->f08 = (D_00BD2828[D_00BD2820].f12 * D_00BD2828[D_00BD2820].f06 >> 12) + (D_00BD2828[D_00BE40E4].f12 * D_00BD2828[D_00BE40E4].f06 >> 12);
            D_00BD27A0[arg0].f00 = D_00BD2828[D_00BD2820].f166 - (func_00661FF8(local_18->f0A) * local_18->f08 / 0x1000 << *D_00BF76A4);
            D_00BD27A0[arg0].f04 = D_00BD2828[D_00BD2820].f16A + (func_00661FBD(local_18->f0A) * local_18->f08 / 0x1000 << *D_00BF76A4);
            D_00BD27A0[arg0].f02 = D_00BD27E0[arg0].f02 - func_005C53DB(local_18->f04, arg0);
            break;
        case 239:
            *D_00BF76A4 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + *D_00BF76A4 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            *D_00BF7698 = func_005C53DB(local_18->f04, arg0);
            *D_00BF769C = func_005C53DB(local_18->f04, arg0);
            *D_00BF76A0 = func_005C53DB(local_18->f04, arg0);
            func_005C580A(*D_00BF76A4, *D_00BF76AC, arg0, 0);
            local_18->f00 = 0;
            break;
        case 247:
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + D_00BE40E4 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            *D_00BF7698 = func_005C53DB(local_18->f04, arg0);
            *D_00BF769C = func_005C53DB(local_18->f04, arg0);
            *D_00BF76A0 = func_005C53DB(local_18->f04, arg0);
            func_005C580A(D_00BE40E4, *D_00BF76AC, arg0, 1);
            local_18->f00 = 0;
            break;
        case 240:
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + D_00BD2820 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            *D_00BF7698 = func_005C53DB(local_18->f04, arg0);
            *D_00BF769C = func_005C53DB(local_18->f04, arg0);
            *D_00BF76A0 = func_005C53DB(local_18->f04, arg0);
            func_005C580A(D_00BD2820, *D_00BF76AC, arg0, 0);
            local_18->f00 = 0;
            break;
        case 235:
            local_18->f08 = func_005BEDA3((int)func_005C54ED);
            D_00BEE4B8[local_18->f08].f08 = local_18->f04[D_00BD27A0[arg0].f08];
            *D_00BF76A4 = D_00BEE4B8[local_18->f08].f08;
            D_00BD27A0[arg0].f08++;
            D_00BEE4B8[local_18->f08].f0A = *(s8 *)((char *)D_00BD2828 + *D_00BF76A4 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            D_00BEE4B8[local_18->f08].f0E = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_18->f08].f10 = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_18->f08].f06 = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_18->f08].f04 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            D_00BEE4B8[local_18->f08].f0C = arg0;
            D_00BEE4B8[local_18->f08].f18 = 0;
            break;
        case 233:
            local_18->f08 = func_005BEDA3((int)func_005C54ED);
            D_00BEE4B8[local_18->f08].f08 = D_00BE40E4;
            D_00BEE4B8[local_18->f08].f0A = *(s8 *)((char *)D_00BD2828 + D_00BE40E4 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            D_00BEE4B8[local_18->f08].f0E = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_18->f08].f10 = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_18->f08].f06 = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_18->f08].f04 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            D_00BEE4B8[local_18->f08].f0C = arg0;
            D_00BEE4B8[local_18->f08].f18 = 1;
            break;
        case 231:
            local_18->f08 = func_005BEDA3((int)func_005C54ED);
            D_00BEE4B8[local_18->f08].f08 = D_00BD2820;
            D_00BEE4B8[local_18->f08].f0A = *(s8 *)((char *)D_00BD2828 + D_00BD2820 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            D_00BEE4B8[local_18->f08].f0E = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_18->f08].f10 = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_18->f08].f06 = func_005C53DB(local_18->f04, arg0);
            D_00BEE4B8[local_18->f08].f04 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            D_00BEE4B8[local_18->f08].f0C = arg0;
            D_00BEE4B8[local_18->f08].f18 = 0;
            break;
        case 230:
            local_Cg = func_005BEDA3((int)func_005C5B0C);
            local_4i = (S_005C2341_m4 *)(local_Cg * 40 + (int)&D_00BEE4B8[0].f00);
            local_4i->f06 = func_005C53DB(local_18->f04, arg0);
            local_4i->f08 = func_005C53DB(local_18->f04, arg0);
            local_4i->f0A = func_005C53DB(local_18->f04, arg0);
            local_4i->f04 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            local_4i->f0C = D_00BD27A0[arg0].f00;
            local_4i->f0E = D_00BD27A0[arg0].f02;
            local_4i->f10 = D_00BD27A0[arg0].f04;
            local_4i->f12 = arg0;
            break;
        case 224:
            *D_00BF76AC = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            *D_00BF76A4 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            *D_00BF7698 = *(s16 *)((char *)D_00BE3A70 + D_00BE40E4 * 116 + *D_00BF76AC * 12 + 14) + D_00BD2828[D_00BE40E4].f166;
            *D_00BF76A0 = *(s16 *)((char *)D_00BE3A70 + D_00BE40E4 * 116 + *D_00BF76AC * 12 + 18) + D_00BD2828[D_00BE40E4].f16A;
            if (!*D_00BF76AC) {
                *D_00BF769C = *(s16 *)((char *)D_00BE3A70 + D_00BE40E4 * 116 + *D_00BF76AC * 12 + 16);
            } else {
                *D_00BF769C = *(s16 *)((char *)D_00BE3A70 + D_00BE40E4 * 116 + *D_00BF76AC * 12 + 16) + D_00BD2828[D_00BE40E4].f168;
            }
            local_Cg = func_005BEDA3((int)func_005C5B0C);
            local_4i = (S_005C2341_m4 *)(local_Cg * 40 + (int)&D_00BEE4B8[0].f00);
            local_4i->f06 = *D_00BF7698;
            local_4i->f08 = *D_00BF769C;
            local_4i->f0A = *D_00BF76A0;
            local_4i->f04 = *D_00BF76A4;
            local_4i->f0C = D_00BD27A0[arg0].f00;
            local_4i->f0E = D_00BD27A0[arg0].f02;
            local_4i->f10 = D_00BD27A0[arg0].f04;
            local_4i->f12 = arg0;
            break;
        case 216:
            *D_00BF76B4 = D_00BF7518[local_18->f04[D_00BD27A0[arg0].f08]];
            D_00BD27A0[arg0].f08++;
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + *D_00BF76B4 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            func_005C3DDF(*D_00BF76B4, arg0, local_18->f04, 1);
            break;
        case 229:
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + D_00BE40E4 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            func_005C3DDF(D_00BE40E4, arg0, local_18->f04, 1);
            break;
        case 228:
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + D_00BD2820 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            func_005C3DDF(D_00BD2820, arg0, local_18->f04, 0);
            break;
        case 227:
            *D_00BF76A8 = local_18->f04[D_00BD27A0[arg0].f08];
            D_00BD27A0[arg0].f08++;
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + *D_00BF76A8 * 6892 + local_18->f04[D_00BD27A0[arg0].f08] + 43);
            D_00BD27A0[arg0].f08++;
            func_005C3DDF(*D_00BF76A8, arg0, local_18->f04, 0);
            break;
        case 255:
            D_00BD27A0[arg0].f08--;
            local_18->f00 = 0;
            break;
        default:
            local_18->f00 = 0;
        }
    }
}

/* @draft 0x005C3C7D ff7 func_005C3C7D */
void func_005C3C7D(void)
{
    int local_8a;
    int local_4i;

    local_8a = D_00BD2768;
    local_4i = D_00BEE4B8[local_8a].f18;
    if (D_00BEE4B8[local_8a].f04 == 1) {
        D_00BEE4B8[local_8a].f00 = 0xffff;
    }
    D_00BEE4B8[local_8a].f0C += D_00BEE4B8[local_8a].f08;
    D_00BD27A0[local_4i].f00 = (func_00661FF8(D_00BEE4B8[local_8a].f0C) * D_00BEE4B8[local_8a].f0A >> 9) + D_00BD27E0[local_4i].f00;
    D_00BD27A0[local_4i].f04 = (func_00661FBD(D_00BEE4B8[local_8a].f0C) * D_00BEE4B8[local_8a].f0A >> 9) + D_00BD27E0[local_4i].f04;
    D_00BD27A0[local_4i].f02 += D_00BEE4B8[local_8a].f06;
    D_00BEE4B8[local_8a].f0A += D_00BEE4B8[local_8a].f0E;
    D_00BEE4B8[local_8a].f04--;
}

/* @draft 0x005C3DDF ff7 func_005C3DDF */
void func_005C3DDF(s16 arg0, s8 arg1, s8 *arg2, u8 arg3)
{
    int local_8a;
    S_005C3DDF_m4 *local_4i;

    *D_00BF7698 = func_005C53DB(arg2, arg1);
    *D_00BF769C = func_005C53DB(arg2, arg1);
    *D_00BF76A0 = func_005C53DB(arg2, arg1);
    *D_00BF76A4 = *(u8 *)((char *)arg2 + D_00BD27A0[arg1].f08);
    D_00BD27A0[arg1].f08++;
    func_005C5953(arg0, *D_00BF76AC, arg1, arg3);
    local_8a = func_005BEDA3((int)func_005C5B0C);
    local_4i = (S_005C3DDF_m4 *)(local_8a * 40 + (int)&D_00BEE4B8[0].f00);
    local_4i->f06 = *D_00BF7698;
    local_4i->f08 = *D_00BF769C;
    local_4i->f0A = *D_00BF76A0;
    local_4i->f04 = *D_00BF76A4;
    local_4i->f0C = D_00BD27A0[arg1].f00;
    local_4i->f0E = D_00BD27A0[arg1].f02;
    local_4i->f10 = D_00BD27A0[arg1].f04;
    local_4i->f12 = arg1;
}

/* @draft 0x005C3F45 ff7 func_005C3F45 */
void func_005C3F45(s8 arg0, s16 arg1, s16 arg2)
{
    int *local_18;
    S_005C3F45_m14 *local_14g;
    int local_10e;
    S_005C3F45_mC *local_Cg;
    int local_8g;
    S_005C3F45_m4 *local_4i;

    local_14g = (S_005C3F45_m14 *)D_008F42AC;
    local_14g->f00 = 1;
    local_Cg = D_00992A6C;
    local_10e = local_Cg->f04 - D_007AD360;
    local_18 = (int *)((int)D_00992A6C + local_10e);
    local_10e = local_18[(arg2 * 3 + arg0)] - D_007AD360;
    local_14g->f04 = (s8 *)((int)D_00992A6C + local_10e);
    if (arg2 == -3) {
        local_Cg = D_00992A6C;
        local_10e = local_Cg->f0C - D_007AD360;
        local_18 = (int *)((int)D_00992A6C + local_10e);
        local_10e = local_18[arg0] - D_007AD360;
        local_14g->f04 = (s8 *)((int)D_00992A6C + local_10e);
    }
    if (arg2 == -1) {
        local_14g->f04 = (s8 *)D_008F4E30;
    }
    if (arg2 == -2) {
        local_14g->f04 = (s8 *)D_008F7270[D_00BE37CC];
    }
    if (D_00BD27E0[arg0].f08 == 255) {
        D_00BD27E0[arg0].f08 = 0;
        D_00BD27E0[arg0].f0A = 0;
        D_00BD27E0[arg0].f0C = 0;
        D_00BF7CCC = 0;
    }
    while (local_14g->f00) {
        local_14g->f01 = local_14g->f04[D_00BD27E0[arg0].f08];
        D_00BD27E0[arg0].f08++;
        switch (*(u8 *)((char *)local_14g + 1)) {
        case 254:
            if (!D_00BD27E0[arg0].f0A) {
                local_14g->f01 = local_14g->f04[D_00BD27E0[arg0].f08];
                if (local_14g->f01 == 192) {
                    D_00BD27E0[arg0].f08 = 0;
                    D_00BD27E0[arg0].f0A = 0;
                }
            }
            break;
        case 250:
            D_00BD27E0[arg0].f00 = func_005C5464(local_14g->f04, arg0);
            D_00BD27E0[arg0].f02 = func_005C5464(local_14g->f04, arg0);
            D_00BD27E0[arg0].f04 = func_005C5464(local_14g->f04, arg0);
            break;
        case 245:
            D_00BD27E0[arg0].f0A = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            break;
        case 244:
            if (D_00BD27E0[arg0].f0A) {
                D_00BD27E0[arg0].f0A--;
                D_00BD27E0[arg0].f08--;
                local_14g->f00 = 0;
            }
            break;
        case 219:
            D_00BD27E0[arg0].f0C = 0;
            break;
        case 220:
            D_00BD27E0[arg0].f0C = 1;
            break;
        case 240:
            *D_00BF76A4 = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + *D_00BF76A4 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            *D_00BF7698 = func_005C5464(local_14g->f04, arg0);
            *D_00BF769C = func_005C5464(local_14g->f04, arg0);
            *D_00BF76A0 = func_005C5464(local_14g->f04, arg0);
            func_005C58AC(*D_00BF76A4, *D_00BF76AC, arg0);
            local_14g->f00 = 0;
            break;
        case 248:
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + D_00BE40E4 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            *D_00BF7698 = func_005C5464(local_14g->f04, arg0);
            *D_00BF769C = func_005C5464(local_14g->f04, arg0);
            *D_00BF76A0 = func_005C5464(local_14g->f04, arg0);
            func_005C58AC(D_00BE40E4, *D_00BF76AC, arg0);
            local_14g->f00 = 0;
            break;
        case 222:
            if (local_14g->f04[D_00BD27E0[arg0].f08++]) {
                D_00BE40E4 = 3;
            }
            break;
        case 223:
            D_00BE40E4 = 15;
            break;
        case 249:
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + D_00BD2820 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            *D_00BF7698 = func_005C5464(local_14g->f04, arg0);
            *D_00BF769C = func_005C5464(local_14g->f04, arg0);
            *D_00BF76A0 = func_005C5464(local_14g->f04, arg0);
            func_005C58AC(D_00BD2820, *D_00BF76AC, arg0);
            local_14g->f00 = 0;
            break;
        case 236:
            local_14g->f08 = func_005BEDA3((int)func_005C5684);
            D_00BEE4B8[local_14g->f08].f08 = local_14g->f04[D_00BD27E0[arg0].f08];
            *D_00BF76A4 = D_00BEE4B8[local_14g->f08].f08;
            D_00BD27E0[arg0].f08++;
            D_00BEE4B8[local_14g->f08].f0A = *(s8 *)((char *)D_00BD2828 + *D_00BF76A4 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            D_00BEE4B8[local_14g->f08].f0E = func_005C5464(local_14g->f04, arg0);
            D_00BEE4B8[local_14g->f08].f10 = func_005C5464(local_14g->f04, arg0);
            D_00BEE4B8[local_14g->f08].f06 = func_005C5464(local_14g->f04, arg0);
            D_00BEE4B8[local_14g->f08].f04 = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            D_00BEE4B8[local_14g->f08].f0C = arg0;
            break;
        case 234:
            local_14g->f08 = func_005BEDA3((int)func_005C5684);
            D_00BEE4B8[local_14g->f08].f08 = D_00BE40E4;
            D_00BEE4B8[local_14g->f08].f0A = *(s8 *)((char *)D_00BD2828 + D_00BE40E4 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            D_00BEE4B8[local_14g->f08].f0E = func_005C5464(local_14g->f04, arg0);
            D_00BEE4B8[local_14g->f08].f10 = func_005C5464(local_14g->f04, arg0);
            D_00BEE4B8[local_14g->f08].f06 = func_005C5464(local_14g->f04, arg0);
            D_00BEE4B8[local_14g->f08].f04 = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            D_00BEE4B8[local_14g->f08].f0C = arg0;
            break;
        case 232:
            local_14g->f08 = func_005BEDA3((int)func_005C5684);
            D_00BEE4B8[local_14g->f08].f08 = D_00BD2820;
            D_00BEE4B8[local_14g->f08].f0A = *(s8 *)((char *)D_00BD2828 + D_00BD2820 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            D_00BEE4B8[local_14g->f08].f0E = func_005C5464(local_14g->f04, arg0);
            D_00BEE4B8[local_14g->f08].f10 = func_005C5464(local_14g->f04, arg0);
            D_00BEE4B8[local_14g->f08].f06 = func_005C5464(local_14g->f04, arg0);
            D_00BEE4B8[local_14g->f08].f04 = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            D_00BEE4B8[local_14g->f08].f0C = arg0;
            break;
        case 217:
            D_00BD27E0[arg0].f00 = D_00BEC850;
            D_00BD27E0[arg0].f02 = D_00BEC852;
            D_00BD27E0[arg0].f04 = D_00BEC854;
            break;
        case 221:
            D_00BEE1D8 = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            break;
        case 225:
            D_00BD27E0[arg0].f00 = D_00999E14[D_00BEE1D8].f06;
            D_00BD27E0[arg0].f02 = D_00999E14[D_00BEE1D8].f08;
            D_00BD27E0[arg0].f04 = D_00999E14[D_00BEE1D8].f0A;
            break;
        case 226:
            local_8g = func_005BEDA3((int)func_005C5ECE);
            local_4i = (S_005C3F45_m4 *)(local_8g * 40 + (int)&D_00BEE4B8[0].f00);
            local_4i->f06 = D_00999E14[D_00BEE1D8].f06;
            local_4i->f08 = D_00999E14[D_00BEE1D8].f08;
            local_4i->f0A = D_00999E14[D_00BEE1D8].f0A;
            local_4i->f04 = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            local_4i->f0C = D_00BD27E0[arg0].f00;
            local_4i->f0E = D_00BD27E0[arg0].f02;
            local_4i->f10 = D_00BD27E0[arg0].f04;
            local_4i->f12 = arg0;
            break;
        case 230:
            local_8g = func_005BEDA3((int)func_005C5ECE);
            local_4i = (S_005C3F45_m4 *)(local_8g * 40 + (int)&D_00BEE4B8[0].f00);
            local_4i->f06 = func_005C5464(local_14g->f04, arg0);
            local_4i->f08 = func_005C5464(local_14g->f04, arg0);
            local_4i->f0A = func_005C5464(local_14g->f04, arg0);
            local_4i->f04 = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            local_4i->f0C = D_00BD27E0[arg0].f00;
            local_4i->f0E = D_00BD27E0[arg0].f02;
            local_4i->f10 = D_00BD27E0[arg0].f04;
            local_4i->f12 = arg0;
            break;
        case 224:
            *D_00BF76AC = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            *D_00BF76A4 = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            *D_00BF7698 = *(s16 *)((char *)D_00BE3A70 + D_00BE40E4 * 116 + *D_00BF76AC * 12 + 20) + D_00BD2828[D_00BE40E4].f166;
            *D_00BF76A0 = *(s16 *)((char *)D_00BE3A70 + D_00BE40E4 * 116 + *D_00BF76AC * 12 + 24) + D_00BD2828[D_00BE40E4].f16A;
            if (!*D_00BF76AC) {
                *D_00BF769C = *(s16 *)((char *)D_00BE3A70 + D_00BE40E4 * 116 + *D_00BF76AC * 12 + 22);
            } else {
                *D_00BF769C = *(s16 *)((char *)D_00BE3A70 + D_00BE40E4 * 116 + *D_00BF76AC * 12 + 22) + D_00BD2828[D_00BE40E4].f168;
            }
            local_8g = func_005BEDA3((int)func_005C5ECE);
            local_4i = (S_005C3F45_m4 *)(local_8g * 40 + (int)&D_00BEE4B8[0].f00);
            local_4i->f06 = *D_00BF7698;
            local_4i->f08 = *D_00BF769C;
            local_4i->f0A = *D_00BF76A0;
            local_4i->f04 = *D_00BF76A4;
            local_4i->f0C = D_00BD27E0[arg0].f00;
            local_4i->f0E = D_00BD27E0[arg0].f02;
            local_4i->f10 = D_00BD27E0[arg0].f04;
            local_4i->f12 = arg0;
            break;
        case 216:
            D_00BF7CCC = 1;
            *D_00BF76B4 = D_00BF7518[local_14g->f04[D_00BD27E0[arg0].f08]];
            D_00BD27E0[arg0].f08++;
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + *D_00BF76B4 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            func_005C5268(*D_00BF76B4, arg0, local_14g->f04);
            break;
        case 229:
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + D_00BE40E4 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            func_005C5268(D_00BE40E4, arg0, local_14g->f04);
            break;
        case 228:
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + D_00BD2820 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            func_005C5268(D_00BD2820, arg0, local_14g->f04);
            break;
        case 227:
            *D_00BF76A8 = local_14g->f04[D_00BD27E0[arg0].f08];
            D_00BD27E0[arg0].f08++;
            *D_00BF76AC = *(s8 *)((char *)D_00BD2828 + *D_00BF76A8 * 6892 + local_14g->f04[D_00BD27E0[arg0].f08] + 43);
            D_00BD27E0[arg0].f08++;
            func_005C5268(*D_00BF76A8, arg0, local_14g->f04);
            break;
        case 255:
            D_00BD27E0[arg0].f08--;
            local_14g->f00 = 0;
            break;
        default:
            local_14g->f00 = 0;
        }
    }
}

/* @draft 0x005C5268 ff7 func_005C5268 */
void func_005C5268(s16 arg0, s8 arg1, s8 *arg2)
{
    int local_8a;
    S_005C5268_m4 *local_4i;

    *D_00BF7698 = func_005C5464(arg2, arg1);
    *D_00BF769C = func_005C5464(arg2, arg1);
    *D_00BF76A0 = func_005C5464(arg2, arg1);
    *D_00BF76A4 = *(u8 *)((char *)arg2 + D_00BD27E0[arg1].f08);
    D_00BD27E0[arg1].f08++;
    func_005C59E3(arg0, *D_00BF76AC);
    local_8a = func_005BEDA3((int)func_005C5ECE);
    local_4i = (S_005C5268_m4 *)(local_8a * 40 + (int)&D_00BEE4B8[0].f00);
    local_4i->f06 = *D_00BF7698;
    if (D_00BF7CCC) {
        local_4i->f08 = 0;
    } else {
        local_4i->f08 = *D_00BF769C;
    }
    local_4i->f0A = *D_00BF76A0;
    local_4i->f04 = *D_00BF76A4;
    local_4i->f0C = D_00BD27E0[arg1].f00;
    local_4i->f0E = D_00BD27E0[arg1].f02;
    local_4i->f10 = D_00BD27E0[arg1].f04;
    local_4i->f12 = arg1;
}

/* @draft 0x005C53DB ff7 func_005C53DB */
s16 func_005C53DB(s8 *arg0, s8 arg1)
{
    int local_8a;
    int local_4i;

    local_4i = *(u8 *)((char *)arg0 + D_00BD27A0[arg1].f08);
    D_00BD27A0[arg1].f08++;
    local_8a = *(u8 *)((char *)arg0 + D_00BD27A0[arg1].f08);
    D_00BD27A0[arg1].f08++;
    return local_8a * 256 + local_4i;
}

/* @draft 0x005C5464 ff7 func_005C5464 */
s16 func_005C5464(s8 *arg0, s8 arg1)
{
    int local_8a;
    int local_4i;

    local_4i = *(u8 *)((char *)arg0 + D_00BD27E0[arg1].f08);
    D_00BD27E0[arg1].f08++;
    local_8a = *(u8 *)((char *)arg0 + D_00BD27E0[arg1].f08);
    D_00BD27E0[arg1].f08++;
    return local_8a * 256 + local_4i;
}

/* @draft 0x005C54ED ff7 func_005C54ED */
void func_005C54ED(void)
{
    s16 local_8a[2];
    s16 local_4i;

    if (D_00BEE4B8[D_00BD2768].f04 == 1) {
        D_00BEE4B8[D_00BD2768].f00 = 0xffff;
    }
    *D_00BF76A4 = D_00BEE4B8[D_00BD2768].f08;
    *D_00BF76AC = D_00BEE4B8[D_00BD2768].f0A;
    *D_00BF76B0 = D_00BEE4B8[D_00BD2768].f0C;
    func_005D2D70(*D_00BF76A4, *D_00BF76AC, (P_00BADF18 *)(int)local_8a);
    *D_00BF7698 = D_00BEE4B8[D_00BD2768].f0E;
    *D_00BF769C = *(s16 *)((char *)D_00BEE4B8 + D_00BD2768 * 40 + 16);
    *D_00BF76A0 = D_00BEE4B8[D_00BD2768].f06;
    func_005C6290(*D_00BF76A4, D_00BEE4B8[D_00BD2768].f0C, D_00BEE4B8[D_00BD2768].f18);
    D_00BD27A0[*D_00BF76B0].f00 = local_8a[0] + *D_00BF7698;
    D_00BD27A0[*D_00BF76B0].f02 = local_8a[1] + *D_00BF769C;
    D_00BD27A0[*D_00BF76B0].f04 = local_4i + *D_00BF76A0;
    D_00BEE4B8[D_00BD2768].f04--;
}

/* @draft 0x005C5684 ff7 func_005C5684 */
void func_005C5684(void)
{
    s16 local_8a[2];
    s16 local_4i;

    if (D_00BEE4B8[D_00BD2768].f04 == 1) {
        D_00BEE4B8[D_00BD2768].f00 = 0xffff;
    }
    *D_00BF76A4 = D_00BEE4B8[D_00BD2768].f08;
    *D_00BF76AC = D_00BEE4B8[D_00BD2768].f0A;
    *D_00BF76B0 = D_00BEE4B8[D_00BD2768].f0C;
    func_005D2D70(*D_00BF76A4, *D_00BF76AC, (P_00BADF18 *)(int)local_8a);
    *D_00BF769C = func_005C5A78(*D_00BF769C, *D_00BF76A4);
    *D_00BF7698 = D_00BEE4B8[D_00BD2768].f0E;
    *D_00BF769C = *(s16 *)((char *)D_00BEE4B8 + D_00BD2768 * 40 + 16);
    *D_00BF76A0 = D_00BEE4B8[D_00BD2768].f06;
    D_00BD27E0[*D_00BF76B0].f00 = local_8a[0] + *D_00BF7698;
    D_00BD27E0[*D_00BF76B0].f02 = local_8a[1] + *D_00BF769C;
    D_00BD27E0[*D_00BF76B0].f04 = local_4i + *D_00BF76A0;
    D_00BEE4B8[D_00BD2768].f04--;
}

/* @draft 0x005C580A ff7 func_005C580A */
void func_005C580A(s16 arg0, s16 arg1, s16 arg2, u8 arg3)
{
    s16 local_8a[2];
    s16 local_4i;

    if (arg0 == 15) {
        func_005BFE39(D_00BEE7A8, (S_005BFE39_C *)(int)local_8a);
    } else {
        func_005D2D70(arg0, arg1, (P_00BADF18 *)(int)local_8a);
        func_005C6290(arg0, arg2, arg3);
    }
    D_00BD27A0[arg2].f00 = local_8a[0] + *D_00BF7698;
    D_00BD27A0[arg2].f02 = local_8a[1] + *D_00BF769C;
    D_00BD27A0[arg2].f04 = local_4i + *D_00BF76A0;
}

/* @draft 0x005C58AC ff7 func_005C58AC */
void func_005C58AC(s16 arg0, s16 arg1, s16 arg2)
{
    s16 local_8a[2];
    s16 local_4i;

    if (arg0 == 15) {
        func_005BFE39(D_00BEE7A8, (S_005BFE39_C *)(int)local_8a);
    } else {
        func_005D2D70(arg0, arg1, (P_00BADF18 *)(int)local_8a);
        *D_00BF769C = func_005C5A78(*D_00BF769C, arg0);
    }
    D_00BD27E0[arg2].f00 = local_8a[0] + *D_00BF7698;
    D_00BD27E0[arg2].f02 = local_8a[1] + *D_00BF769C;
    D_00BD27E0[arg2].f04 = local_4i + *D_00BF76A0;
}

/* @draft 0x005C5953 ff7 func_005C5953 */
void func_005C5953(s16 arg0, s16 arg1, u8 arg2, u8 arg3)
{
    s16 local_8a[2];
    s16 local_4i;

    if (arg0 == 15) {
        func_005BFE39(D_00BEE7A8, (S_005BFE39_C *)(int)local_8a);
    } else {
        func_005D2D70(arg0, arg1, (P_00BADF18 *)(int)local_8a);
        func_005C6290(arg0, arg2, arg3);
    }
    *D_00BF7698 = local_8a[0] + *D_00BF7698;
    *D_00BF769C = local_8a[1] + *D_00BF769C;
    *D_00BF76A0 = local_4i + *D_00BF76A0;
}

/* @draft 0x005C59E3 ff7 func_005C59E3 */
void func_005C59E3(s16 arg0, s16 arg1)
{
    s16 local_8a[2];
    s16 local_4i;

    if (arg0 == 15) {
        func_005BFE39(D_00BEE7A8, (S_005BFE39_C *)(int)local_8a);
    } else {
        func_005D2D70(arg0, arg1, (P_00BADF18 *)(int)local_8a);
        *D_00BF769C = func_005C5A78(*D_00BF769C, arg0);
    }
    *D_00BF7698 = local_8a[0] + *D_00BF7698;
    *D_00BF769C = local_8a[1] + *D_00BF769C;
    *D_00BF76A0 = local_4i + *D_00BF76A0;
}

/* @draft 0x005C5A78 ff7 func_005C5A78 */
int func_005C5A78(int arg0, s8 arg1)
{
    if (D_00BD2828[arg1].f02 == 1 && D_00BE3A70[arg1].f30 > 0) {
        return arg0;
    }
    return arg0 + D_00BE3A70[arg1].f30;
}

/* @draft 0x005C5ABD ff7 func_005C5ABD */
s16 func_005C5ABD(s16 arg0, s16 arg1)
{
    int local_4i;

    local_4i = (arg0 - arg1) * (arg0 - arg1);
    return func_006631F6(local_4i);
}

/* @draft 0x005C5AEB ff7 func_005C5AEB */
int func_005C5AEB(int arg0, int arg1)
{
    return arg0 < 0 ? -arg1 : arg1;
}

/* @draft 0x005C5B0C ff7 func_005C5B0C */
void func_005C5B0C(void)
{
    switch (D_00BEE4B8[D_00BD2768].f02) {
    case 0:
        func_005C5B67(D_00BD2768);
        func_005C5CA6(D_00BD2768);
        break;
    case 1:
        func_005C5CA6(D_00BD2768);
    }
}

/* @draft 0x005C5B67 ff7 func_005C5B67 */
void func_005C5B67(s16 arg0)
{
    S_005C5B67_m4 *local_4i;

    local_4i = (S_005C5B67_m4 *)(arg0 * 40 + (int)&D_00BEE4B8[0].f00);
    local_4i->f02++;
    if (!D_00BD27A0[local_4i->f12].f0D) {
        local_4i->f1E = 0;
        local_4i->f1A = local_4i->f04;
    } else {
        local_4i->f14 = (func_005C5AEB(local_4i->f06 - local_4i->f0C, func_005C5ABD(local_4i->f06, local_4i->f0C)) + 1) * 16 / local_4i->f04;
        local_4i->f16 = (func_005C5AEB(local_4i->f08 - local_4i->f0E, func_005C5ABD(local_4i->f08, local_4i->f0E)) + 1) * 16 / local_4i->f04;
        local_4i->f18 = (func_005C5AEB(local_4i->f0A - local_4i->f10, func_005C5ABD(local_4i->f0A, local_4i->f10)) + 1) * 16 / local_4i->f04;
    }
}

/* @draft 0x005C5CA6 ff7 func_005C5CA6 */
void func_005C5CA6(s16 arg0)
{
    S_005C5CA6_m4 *local_4i;

    local_4i = (S_005C5CA6_m4 *)(arg0 * 40 + (int)&D_00BEE4B8[0].f00);
    if (local_4i->f04 == 1) {
        local_4i->f00 = 0xffff;
        D_00BD27A0[local_4i->f12].f00 = local_4i->f06;
        D_00BD27A0[local_4i->f12].f02 = local_4i->f08;
        D_00BD27A0[local_4i->f12].f04 = local_4i->f0A;
    } else {
        if (!D_00BD27A0[local_4i->f12].f0D) {
            D_00BD27A0[local_4i->f12].f00 = func_005C66B8(local_4i->f0C, local_4i->f06, local_4i->f1A, local_4i->f1E);
            D_00BD27A0[local_4i->f12].f02 = func_005C66B8(local_4i->f0E, local_4i->f08, local_4i->f1A, local_4i->f1E);
            D_00BD27A0[local_4i->f12].f04 = func_005C66B8(local_4i->f10, local_4i->f0A, local_4i->f1A, local_4i->f1E);
            local_4i->f1E++;
        } else {
            *D_00BF7698 = D_00BD27A0[local_4i->f12].f00 * 16;
            *D_00BF769C = D_00BD27A0[local_4i->f12].f02 * 16;
            *D_00BF76A0 = D_00BD27A0[local_4i->f12].f04 * 16;
            D_00BD27A0[local_4i->f12].f00 = *D_00BF7698 + local_4i->f14 >> 4;
            D_00BD27A0[local_4i->f12].f02 = *D_00BF769C + local_4i->f16 >> 4;
            D_00BD27A0[local_4i->f12].f04 = *D_00BF76A0 + local_4i->f18 >> 4;
        }
        local_4i->f04--;
    }
}

/* @draft 0x005C5ECE ff7 func_005C5ECE */
void func_005C5ECE(void)
{
    switch (D_00BEE4B8[D_00BD2768].f02) {
    case 0:
        func_005C5F29(D_00BD2768);
        func_005C6068(D_00BD2768);
        break;
    case 1:
        func_005C6068(D_00BD2768);
    }
}

/* @draft 0x005C5F29 ff7 func_005C5F29 */
void func_005C5F29(s16 arg0)
{
    S_005C5F29_m4 *local_4i;

    local_4i = (S_005C5F29_m4 *)(arg0 * 40 + (int)&D_00BEE4B8[0].f00);
    local_4i->f02++;
    if (!D_00BD27E0[local_4i->f12].f0C) {
        local_4i->f1E = 0;
        local_4i->f1A = local_4i->f04;
    } else {
        local_4i->f14 = (func_005C5AEB(local_4i->f06 - local_4i->f0C, func_005C5ABD(local_4i->f06, local_4i->f0C)) + 1) * 16 / local_4i->f04;
        local_4i->f16 = (func_005C5AEB(local_4i->f08 - local_4i->f0E, func_005C5ABD(local_4i->f08, local_4i->f0E)) + 1) * 16 / local_4i->f04;
        local_4i->f18 = (func_005C5AEB(local_4i->f0A - local_4i->f10, func_005C5ABD(local_4i->f0A, local_4i->f10)) + 1) * 16 / local_4i->f04;
    }
}

/* @draft 0x005C6068 ff7 func_005C6068 */
void func_005C6068(s16 arg0)
{
    S_005C6068_m4 *local_4i;

    local_4i = (S_005C6068_m4 *)(arg0 * 40 + (int)&D_00BEE4B8[0].f00);
    if (local_4i->f04 == 1) {
        local_4i->f00 = 0xffff;
        D_00BD27E0[local_4i->f12].f00 = local_4i->f06;
        D_00BD27E0[local_4i->f12].f02 = local_4i->f08;
        D_00BD27E0[local_4i->f12].f04 = local_4i->f0A;
    } else {
        if (!D_00BD27E0[local_4i->f12].f0C) {
            D_00BD27E0[local_4i->f12].f00 = func_005C66B8(local_4i->f0C, local_4i->f06, local_4i->f1A, local_4i->f1E);
            D_00BD27E0[local_4i->f12].f02 = func_005C66B8(local_4i->f0E, local_4i->f08, local_4i->f1A, local_4i->f1E);
            D_00BD27E0[local_4i->f12].f04 = func_005C66B8(local_4i->f10, local_4i->f0A, local_4i->f1A, local_4i->f1E);
        } else {
            *D_00BF7698 = D_00BD27E0[local_4i->f12].f00 * 16;
            *D_00BF769C = D_00BD27E0[local_4i->f12].f02 * 16;
            *D_00BF76A0 = D_00BD27E0[local_4i->f12].f04 * 16;
            D_00BD27E0[local_4i->f12].f00 = *D_00BF7698 + local_4i->f14 >> 4;
            D_00BD27E0[local_4i->f12].f02 = *D_00BF769C + local_4i->f16 >> 4;
            D_00BD27E0[local_4i->f12].f04 = *D_00BF76A0 + local_4i->f18 >> 4;
        }
        local_4i->f1E++;
        local_4i->f04--;
    }
}

/* @draft 0x005C6290 ff7 func_005C6290 */
void func_005C6290(s16 arg0, s8 arg1, s8 arg2)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = D_00BE3A70[arg0].f04;
    if (D_00BD2828[arg0].f06 < 0x1000) {
        local_Cd = D_00BE3A70[arg0].f04 / 2;
        if (local_Cd < 256) {
            local_Cd = 256;
        }
    }
    local_10i = *D_00BF7698 * local_Cd;
    *D_00BF7698 = local_10i >> 8;
    local_Cd = D_00BE3A70[arg0].f06;
    if (D_00BD2828[arg0].f06 < 0x1000) {
        local_Cd = D_00BE3A70[arg0].f06 / 2;
        if (local_Cd < 256) {
            local_Cd = 256;
        }
    }
    local_10i = *D_00BF769C * local_Cd;
    *D_00BF769C = local_10i >> 8;
    local_Cd = D_00BE3A70[arg0].f08;
    if (D_00BD2828[arg0].f06 < 0x1000) {
        local_Cd = D_00BE3A70[arg0].f08 / 2;
        if (local_Cd < 256) {
            local_Cd = 256;
        }
    }
    local_10i = *D_00BF76A0 * local_Cd;
    *D_00BF76A0 = local_10i >> 8;
    if (!D_00BD27A0[arg1].f0C) {
    } else {
        local_4i = func_006631F6(*D_00BF7698 * *D_00BF7698 + *D_00BF76A0 * *D_00BF76A0);
        if (arg2) {
            local_8e = func_00662033(*D_00BF7698, *D_00BF76A0) + D_00BE3A70[arg0].f2C;
        } else {
            local_8e = func_00662033(*D_00BF7698, *D_00BF76A0) + D_00BD2828[arg0].f160;
        }
        *D_00BF7698 = func_00661FF8(local_8e) * local_4i >> 12;
        *D_00BF76A0 = func_00661FBD(local_8e) * local_4i >> 12;
    }
}

/* @draft 0x005C64CC ff7 func_005C64CC */
void func_005C64CC(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    D_00BD27CA = D_00BE3808;
    D_00BD27CC = D_00BE380A;
    D_00BD27CE = D_00BE380C;
    D_00BD280A = D_00BEC850;
    D_00BD280C = D_00BEC852;
    D_00BD280E = D_00BEC854;
    if (D_00BEC98C) {
        local_8g = D_00999E14[D_00BEE1D8].f00 - D_00BD27CA;
        local_8g /= 2;
        D_00BD27CA += local_8g;
        local_Cg = D_00999E14[D_00BEE1D8].f02 - D_00BD27CC;
        local_Cg /= 2;
        D_00BD27CC += local_Cg;
        local_14g = D_00999E14[D_00BEE1D8].f04 - D_00BD27CE;
        local_14g /= 2;
        D_00BD27CE += local_14g;
        local_18 = D_00999E14[D_00BEE1D8].f06 - D_00BD280A;
        local_18 /= 2;
        D_00BD280A += local_18;
        local_4i = D_00999E14[D_00BEE1D8].f08 - D_00BD280C;
        local_4i /= 2;
        D_00BD280C += local_4i;
        local_10e = D_00999E14[D_00BEE1D8].f0A - D_00BD280E;
        local_10e /= 2;
        D_00BD280E += local_10e;
        if (!local_8g && (!local_Cg && (!local_14g && (!local_18 && (!local_4i && !local_10e))))) {
            D_00BEC98C = 0;
        }
    }
}

/* @draft 0x005C66B8 ff7 func_005C66B8 */
int func_005C66B8(int arg0, int arg1, int arg2, int arg3)
{
    s16 local_8a;
    int local_4i;

    local_8a = arg3 * 0x800 / arg2 + 0x800;
    local_4i = arg1 - arg0;
    arg0 += (func_00661FBD(local_8a) + 0x1000) * local_4i / 0x2000;
    return arg0;
}
