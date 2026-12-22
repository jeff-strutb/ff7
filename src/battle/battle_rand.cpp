#include "game.h"

/* @draft 0x005C8AF0 ff7 func_005C8AF0 */
void func_005C8AF0(void)
{
    D_00BF7DE8++;
    D_00BF7DE8 &= 7;
}

/* @draft 0x005C8B11 ff7 func_005C8B11 */
u8 func_005C8B11(void)
{
    u8 local_4i;

    local_4i = D_0098F2DC[D_00BF7DF0[D_00BF7DE8]];
    D_00BF7DF0[D_00BF7DE8]++;
    return local_4i;
}

/* @draft 0x005C8B4C ff7 func_005C8B4C */
u8 func_005C8B4C(int arg0)
{
    return func_005C8B11() * arg0 >> 8;
}

/* @draft 0x005C8B62 ff7 func_005C8B62 */
int func_005C8B62(void)
{
    u8 local_8a;
    u8 local_4i;

    local_8a = func_005C8B11();
    if (D_00BF7DF8++ & 7) {
        func_005C8AF0();
    }
    local_4i = func_005C8B11();
    return local_4i * 256 | local_8a;
}

/* @draft 0x005C8BB2 ff7 func_005C8BB2 */
void func_005C8BB2(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        D_00BF7DF0[local_4i] = arg0;
        arg0 >>= 1;
    }
    D_00BF7DE8 = 0;
}
