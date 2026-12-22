#include "game.h"

/* @draft 0x00763FA0 ff7 func_00763FA0 */
void func_00763FA0(void)
{
    D_00E62C10 = 0;
    D_00E62C14 = 0;
    D_00E62C18 = 0;
    D_00E62C1C = 0;
    D_00E62C24 = 0;
    D_00E62C28 = 0;
    D_00E62C2C = 0;
    D_00E62C30 = 0;
    D_00E62C34 = 0;
    D_00E62C38 = 0;
    D_00E62C3C = 0;
    D_00E62C40 = 0;
    D_00E62C44 = 0;
    D_00E62C48 = 0;
}

/* @draft 0x00764031 ff7 func_00764031 */
void func_00764031(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 14; local_4i++) {
        local_8a = func_0076407F(local_4i);
        func_0041A75F(0, local_8a, D_0095FBD8[local_4i].f00);
    }
}

/* @draft 0x0076407F ff7 func_0076407F */
int func_0076407F(int arg0)
{
    switch (arg0) {
    case 0:
        return 0x8000;
        break;
    case 1:
        return 0x4000;
        break;
    case 2:
        return 0x2000;
        break;
    case 3:
        return 0x1000;
        break;
    case 4:
        return 0x800;
        break;
    case 5:
        return 256;
        break;
    case 6:
        return 128;
        break;
    case 7:
        return 64;
        break;
    case 8:
        return 32;
        break;
    case 9:
        return 16;
        break;
    case 10:
        return 8;
        break;
    case 11:
        return 2;
        break;
    case 12:
        return 4;
        break;
    case 13:
        return 1;
        break;
    default:
        return 200;
    }
}

/* @draft 0x0076413C ff7 func_0076413C */
void func_0076413C(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0041A18E(local_4i);
    if (func_007642DB(0x1000)) {
        D_00E62C14 = 1;
    }
    if (func_007642DB(0x4000)) {
        D_00E62C18 = 1;
    }
    if (func_007642DB(0x8000)) {
        D_00E62C10 = 1;
    }
    if (func_007642DB(0x2000)) {
        D_00E62C1C = 1;
    }
    if (func_007642DB(128)) {
        D_00E62C24 = 1;
    }
    if (func_007642DB(32)) {
        D_00E62C28 = 1;
    }
    if (func_007642BD(16)) {
        D_00E62C2C = 1;
    }
    if (func_007642BD(256)) {
        D_00E62C48 = 1;
    }
    if (func_007642DB(8)) {
        D_00E62C34 = 1;
    }
    if (func_007642DB(2)) {
        D_00E62C38 = 1;
    }
    if (func_007642DB(4)) {
        D_00E62C3C = 1;
    }
    if (func_007642BD(1)) {
        D_00E62C40 = 1;
    }
    if (func_007642DB(64)) {
        D_00E62C30 = 1;
    }
    if (func_007642BD(0x800)) {
        D_00E62C44 = 1;
    }
}

/* @draft 0x007642BD ff7 func_007642BD */
int func_007642BD(int arg0)
{
    if (func_0041AAE4(arg0)) {
        return 1;
    }
    return 0;
}

/* @draft 0x007642DB ff7 func_007642DB */
int func_007642DB(int arg0)
{
    if (func_0041AAD7(arg0)) {
        return 1;
    }
    return 0;
}

/* @draft 0x007642F9 ff7 func_007642F9 */
void func_007642F9(void)
{
    D_00E62C08 = D_00E62C10 << 15 | D_00E62C18 << 14 | D_00E62C1C << 13 | D_00E62C14 << 12 | D_00E62C44 * 0x800 | D_00E62C48 * 256 | D_00E62C24 * 128 | D_00E62C30 * 64 | D_00E62C28 * 32 | D_00E62C2C * 16 | D_00E62C34 * 8 | D_00E62C38 * 2 | D_00E62C3C * 4 | D_00E62C40;
}
