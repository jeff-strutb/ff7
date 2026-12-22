#include "game.h"

/* @draft 0x00755000 ff7 func_00755000 */
void func_00755000(P_00CB0C98 *arg0)
{
    D_00CB2010[0] = 255;
    D_00CB2014 = 255;
    D_00CB0C98 = arg0;
    *(s16 *)((char *)D_00CB0C98 + 4) = 8;
    func_0075EE2A();
    D_00CB1088 = (P_00CB1088 *)&D_00CB2438;
}

/* @draft 0x00755036 ff7 func_00755036 */
void func_00755036(u8 arg0)
{
    if (!D_00CF0C68[0].f2C) {
        D_00E276E8 = 0;
        D_00E276F0 = D_00E276E8;
        func_0075F200(0, arg0);
    }
}

/* @draft 0x0075506B ff7 func_0075506B */
void func_0075506B(s16 arg0, s16 arg1, s16 arg2)
{
    if (!D_00CF0C68[0].f2C) {
        D_00E276F0 = arg1;
        D_00E276E8 = arg2;
        func_0075F551(0, arg0, D_00E276F0, D_00E276E8, &D_00E276EC);
    }
}

/* @draft 0x007550B1 ff7 func_007550B1 */
int func_007550B1(void)
{
    return D_00CF0C68[0].f2C ? 1 : 0;
}

/* @draft 0x007550C3 ff7 func_007550C3 */
int func_007550C3(void)
{
    if (D_00CF0C68[0].f2C && D_00CF0C68[0].f2C != 7) {
        func_0075EFED(0);
    }
    return D_00CF0C68[0].f2C ? 1 : 0;
}

/* @draft 0x007550F6 ff7 func_007550F6 */
void func_007550F6(void)
{
    int local_8a;
    int local_4i;

    if (D_00CF0C68[0].f2C) {
        local_4i = func_0070E879();
        D_00CB1088->f70 = local_4i & ~D_00CB1088->f68;
        D_00CB1088->f68 = local_4i;
        local_4i = func_0070E879();
        D_00CB1088->f80 = local_4i & ~D_00CB1088->f78;
        D_00CB1088->f78 = local_4i;
        if (!D_00E276F0 && !D_00E276E8) {
            local_8a = func_0075F200(0, 0);
        } else {
            local_8a = func_0075F551(0, 0, D_00E276F0, D_00E276E8, &D_00E276EC);
        }
        D_00E276F4 = 1;
    }
}

/* @draft 0x007551BE ff7 func_007551BE */
s16 func_007551BE(void)
{
    return !D_00CF0C68[0].f2C ? D_00E276EC : -1;
}

/* @draft 0x007551E8 ff7 func_007551E8 */
void func_007551E8(S_007551E8_8 *arg0)
{
    if (arg0) {
        func_0075F0F8(0, arg0->f00, arg0->f02, arg0->f04, arg0->f06);
    }
}

/* @draft 0x0075521C ff7 func_0075521C */
void func_0075521C(int arg0, int arg1)
{
    func_0075F073(0, arg0, arg1);
}
