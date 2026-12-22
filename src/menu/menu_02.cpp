#include "game.h"

/* @draft 0x006F4470 ff7 func_006F4470 */
void func_006F4470(void)
{
    int unused_20g[8];

    func_006EAEF0((S_006EAEF0_8 *)D_00DB5800, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    func_006EAEF0((S_006EAEF0_8 *)D_00DB5838, 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, 0, 0, 0, 0);
    D_009106F8 = 0;
}

/* @draft 0x006F44D6 ff7 func_006F44D6 */
void func_006F44D6(void)
{
    int unused_30a[4];
    int local_20p;
    int unused_1Cj[7];

    func_006BFA66(D_00DB27F8);
    switch (D_009106F8) {
    case 0:
        func_006E1578(0, D_0091070A + D_00DB5804 * 64 + 32, 0);
    }
    func_006EBCC3(16, 11, D_00910710, 7, 0);
    for (local_20p = 0; local_20p < 2; local_20p++) {
        func_006DDEE0((P_00DC5CF8 *)((int)D_00910700 + local_20p * 8), 0.0f);
    }
    func_006EAF72((S_006EAF72_8 *)(D_009106F8 * 56 + (int)D_00DB5800));
    switch (D_009106F8) {
    case 0:
        func_0041AAE4(32);
    }
    if (func_006EB5B1(64)) {
        func_006BF9D2(5, 0);
        func_006BCCAE(0);
    }
}

/* @draft 0x006F45B9 ff7 func_006F45B9 */
void func_006F45B9(void)
{
}

/* @draft 0x006F45BE ff7 func_006F45BE */
int func_006F45BE(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    for (local_8a = local_4i; local_4i < 8; local_4i++) {
        if (*(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 64) != -1) {
            local_8a++;
        }
    }
    for (local_4i = 0; local_4i < 8; local_4i++) {
        if (*(int *)((char *)D_00DB1374 + arg0 * 132 + local_4i * 4 + 96) != -1) {
            local_8a++;
        }
    }
    return local_8a;
}

/* @draft 0x006F4643 ff7 func_006F4643 */
int func_006F4643(S_006F4643_8 *arg0)
{
    return arg0->f00 | arg0->f01 * 256;
}

/* @draft 0x006F465E ff7 func_006F465E */
void func_006F465E(S_006F465E_8 *arg0, s16 arg1)
{
    arg0->f00 = arg1 & 0xff;
    arg0->f01 = arg1 >> 8;
}

/* WHAT IT DOES: Scales a value of the first five characters' records (f2C, the current HP) by a table.
 * HOW: The value times the word of D_00DB2038, divided by 0xFFFF. It never goes below 1.
 * Entry: nothing. Exit: nothing. */
/* @implements 0x006F467E ff7 func_006F467E */
void func_006F467E(void)
{
    int unused_10c;
    int local_Cd;
    int local_8e;
    int unused_4m;

    for (local_Cd = 0; local_Cd < 5; local_Cd++) {
        local_8e = D_00DB1374[local_Cd].f2C * func_006F4643((S_006F4643_8 *)((int)D_00DB2038 + local_Cd * 2)) / 0xffff;
        if (local_8e < 1) {
            local_8e = 1;
        }
        D_00DB1374[local_Cd].f2C = local_8e;
    }
}

/* @draft 0x006F46FA ff7 func_006F46FA */
void func_006F46FA(int arg0)
{
    int local_4i;

    D_00DB2333 = 0;
    switch (arg0) {
    case 0:
        for (local_4i = 0; local_4i < 21; local_4i++) {
            if (!func_006F4814(D_00910738[local_4i])) {
                return;
            }
        }
        break;
    case 1:
        for (local_4i = 0; local_4i < 16; local_4i++) {
            if (!func_006F4814(D_00910750[local_4i])) {
                return;
            }
        }
        break;
    case 2:
        for (local_4i = 0; local_4i < 7; local_4i++) {
            if (!func_006F4814(D_00910760[local_4i])) {
                return;
            }
        }
        break;
    case 3:
        for (local_4i = 0; local_4i < 2; local_4i++) {
            if (!func_006F4985(D_00910768[local_4i])) {
                return;
            }
        }
    }
    D_00DB2333 = 1;
}

/* @draft 0x006F4814 ff7 func_006F4814 */
int func_006F4814(int arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    for (local_8e = 0; local_8e < 9; local_8e++) {
        if (!(D_00DB23C6 & 1 << local_8e)) {
            continue;
        }
        for (local_Cd = 0; local_Cd < 8; local_Cd++) {
            local_4i = (u32)*(int *)((char *)D_00DB1374 + local_8e * 132 + local_Cd * 4 + 64) >> 8;
            local_10i = *(int *)((char *)D_00DB1374 + local_8e * 132 + local_Cd * 4 + 64) & 0xff;
            if (local_4i == 0xffffff && local_10i == arg0) {
                return 1;
            }
        }
        for (local_Cd = 0; local_Cd < 8; local_Cd++) {
            local_4i = (u32)*(int *)((char *)D_00DB1374 + local_8e * 132 + local_Cd * 4 + 96) >> 8;
            local_10i = *(int *)((char *)D_00DB1374 + local_8e * 132 + local_Cd * 4 + 96) & 0xff;
            if (local_4i == 0xffffff && local_10i == arg0) {
                return 1;
            }
        }
    }
    for (local_Cd = 0; local_Cd < 200; local_Cd++) {
        local_4i = D_00DB1A9C[local_Cd] >> 8;
        local_10i = D_00DB1A9C[local_Cd] & 0xff;
        if (local_4i == 0xffffff && local_10i == arg0) {
            return 1;
        }
    }
    return 0;
}

/* @draft 0x006F4985 ff7 func_006F4985 */
int func_006F4985(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    for (local_4i = 0; local_4i < 9; local_4i++) {
        if (!(D_00DB23C6 & 1 << local_4i)) {
            continue;
        }
        for (local_8 = 0; local_8 < 8; local_8++) {
            local_Cb = *(int *)((char *)D_00DB1374 + local_4i * 132 + local_8 * 4 + 64) & 0xff;
            if (local_Cb == arg0) {
                return 1;
            }
        }
        for (local_8 = 0; local_8 < 8; local_8++) {
            local_Cb = *(int *)((char *)D_00DB1374 + local_4i * 132 + local_8 * 4 + 96) & 0xff;
            if (local_Cb == arg0) {
                return 1;
            }
        }
    }
    for (local_8 = 0; local_8 < 200; local_8++) {
        local_Cb = D_00DB1A9C[local_8] & 0xff;
        if (local_Cb == arg0) {
            return 1;
        }
    }
    return 0;
}

/* @draft 0x006F4A9A ff7 func_006F4A9A */
void func_006F4A9A(int arg0)
{
    int local_4i;

    switch (arg0) {
    case 0:
        for (local_4i = 0; local_4i < 21; local_4i++) {
            func_006F4B83(D_00910738[local_4i]);
        }
        func_006C22AA(73);
        break;
    case 1:
        for (local_4i = 0; local_4i < 16; local_4i++) {
            func_006F4B83(D_00910750[local_4i]);
        }
        func_006C22AA(90);
        break;
    case 2:
        for (local_4i = 0; local_4i < 7; local_4i++) {
            func_006F4B83(D_00910760[local_4i]);
        }
        func_006C22AA(48);
        break;
    case 3:
        func_006C22AA(88);
    }
}

/* @draft 0x006F4B83 ff7 func_006F4B83 */
int func_006F4B83(int arg0)
{
    int local_8a;
    int local_4i;

    arg0 |= ~0xff;
    for (local_4i = 0; local_4i < 9; local_4i++) {
        if (!(D_00DB23C6 & 1 << local_4i)) {
            continue;
        }
        for (local_8a = 0; local_8a < 8; local_8a++) {
            if (*(int *)((char *)D_00DB1374 + local_4i * 132 + local_8a * 4 + 64) == arg0) {
                *(int *)((char *)D_00DB1374 + local_4i * 132 + local_8a * 4 + 64) = -1;
                return 0;
            }
        }
        for (local_8a = 0; local_8a < 8; local_8a++) {
            if (*(int *)((char *)D_00DB1374 + local_4i * 132 + local_8a * 4 + 96) == arg0) {
                *(int *)((char *)D_00DB1374 + local_4i * 132 + local_8a * 4 + 96) = -1;
                return 0;
            }
        }
    }
    for (local_8a = 0; local_8a < 200; local_8a++) {
        if (D_00DB1A9C[local_8a] == arg0) {
            D_00DB1A9C[local_8a] = -1;
            return 0;
        }
    }
    return 0;
}
