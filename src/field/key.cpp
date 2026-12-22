#include "game.h"

/* @draft 0x00649240 ff7 func_00649240 */
void func_00649240(void)
{
    D_00CF2818 = 0;
    D_00CF281C = 0;
    D_00CF2820 = 0;
    D_00CF2824 = 0;
    D_00CF282C = 0;
    D_00CF2830 = 0;
    D_00CF2834 = 0;
    D_00CF2838 = 0;
    D_00CF283C = 0;
    D_00CF2840 = 0;
    D_00CF2844 = 0;
    D_00CF2848 = 0;
    D_00CF284C = 0;
    D_00CF2850 = 0;
}

/* @draft 0x006492D1 ff7 func_006492D1 */
int func_006492D1(int arg0)
{
    if (func_0041AAD7(arg0)) {
        return 1;
    }
    return 0;
}

/* @draft 0x006492EF ff7 func_006492EF */
int func_006492EF(int arg0)
{
    if (func_0041AAE4(arg0)) {
        return 1;
    }
    return 0;
}

/* @draft 0x0064930D ff7 func_0064930D */
int func_0064930D(void)
{
    s16 local_4i;

    local_4i = GetAsyncKeyState(17);
    if (local_4i < 0 && (local_4i = GetKeyState(113)) < 0) {
        return 1;
    }
    return 0;
}

/* @draft 0x00649346 ff7 func_00649346 */
void func_00649346(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_0041A18E(local_4i);
    if (func_006492D1(0x1000)) {
        D_00CF281C = 1;
    }
    if (func_006492D1(0x4000)) {
        D_00CF2820 = 1;
    }
    if (func_006492D1(0x8000)) {
        D_00CF2818 = 1;
    }
    if (func_006492D1(0x2000)) {
        D_00CF2824 = 1;
    }
    if (func_006492D1(128)) {
        D_00CF282C = 1;
    }
    if (func_006492D1(32)) {
        D_00CF2830 = 1;
    }
    if (func_006492D1(16)) {
        D_00CF2834 = 1;
    }
    if (func_006492D1(0x800)) {
        D_00CF284C = 1;
    }
    if (func_006492EF(256)) {
        D_00CF2850 = 1;
    }
    if (func_006492D1(8)) {
        D_00CF283C = 1;
    }
    if (func_006492EF(2)) {
        D_00CF2840 = 1;
    }
    if (func_006492D1(4)) {
        D_00CF2844 = 1;
    }
    if (func_006492EF(1)) {
        D_00CF2848 = 1;
    }
    if (func_006492D1(64)) {
        D_00CF2838 = 1;
    }
}

/* @draft 0x006494C7 ff7 func_006494C7 */
int func_006494C7(int arg0, int arg1)
{
    int local_4i;

    func_00649346();
    local_4i = D_00CF2818 << 15 | D_00CF2820 << 14 | D_00CF2824 << 13 | D_00CF281C << 12 | D_00CF284C * 0x800 | D_00CF2850 * 256 | D_00CF282C * 128 | D_00CF2838 * 64 | D_00CF2830 * 32 | D_00CF2834 * 16 | D_00CF283C * 8 | D_00CF2840 * 2 | D_00CF2844 * 4 | D_00CF2848;
    D_00CB24A4 = D_00CB24A0;
    D_00CB24A0 = local_4i;
    D_00CB24A8 = (D_00CB24A0 ^ D_00CB24A4) & D_00CB24A0;
    D_00CB24AC = (D_00CB24A0 ^ D_00CB24A4) & ~D_00CB24A0;
    D_00CB24B4 = D_00CB24B0;
    D_00CB24B0 = local_4i;
    D_00CB24B8 = (D_00CB24B0 ^ D_00CB24B4) & D_00CB24B0;
    D_00CB24BC = (D_00CB24B0 ^ D_00CB24B4) & ~D_00CB24B0;
    return D_00CB24B0;
}
