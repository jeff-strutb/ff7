#include "game.h"

/* @draft 0x005D1640 ff7 func_005D1640 */
void func_005D1640(void)
{
    int local_Cb;
    int local_8;
    u32 local_4i;

    local_Cb = 0;
    local_4i = 0;
    for (local_8 = 0; local_4i < 30; local_4i++) {
        if (local_Cb < 16) {
            if (local_4i == local_8) {
                D_00BF8070[local_Cb] = local_4i;
                local_Cb++;
            }
            if (D_007AD5F0[local_4i] == 8) {
                local_8 = local_4i + 1;
            }
        }
    }
}

/* @draft 0x005D16AF ff7 func_005D16AF */
void func_005D16AF(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = D_00BF8070[D_0098E4BC->fA0];
    local_4i = D_008F51F8[D_0098E4BC->fA4];
    while ((local_Cb = D_007AD5F0[local_8++]) != 8) {
        ((int (*)())D_007AD698[local_Cb])();
    }
    if (D_0098E4BC->f48 && local_4i) {
        func_005DC7F0(0);
        ((int (*)())local_4i)();
        func_005DC7F0(1);
    }
}

/* @draft 0x005D1737 ff7 func_005D1737 */
void func_005D1737(void)
{
    int local_8a;
    int local_4i;

    local_8a = D_0098E4BC->f40;
    D_0098E4BC->fA0 = (local_8a & 0xf0) >> 4;
    D_0098E4BC->fA4 = local_8a & 0xf;
    local_4i = D_008F5068[D_0098E4BC->fA0];
    if (local_4i & 1) {
        D_0098E4BC->f6C &= ~0x4;
    }
    if (local_4i & 2) {
        D_0098E4BC->fA4 |= 0x10;
    }
    if (local_4i & 4) {
        D_0098E4BC->fBC = D_007AD610[D_0098E4BC->fA4];
        D_0098E4BC->fA4 = 1;
    }
    if (D_0098E4BC->f6C & 4) {
        D_0098E4BC->f4C = func_005C7E23(D_0098E4BC->f00, D_0099C78C[D_0098E4BC->f00].f0E, 1);
    } else {
        D_0098E4BC->f4C = func_005C7E23(D_0098E4BC->f00, D_0099C78C[D_0098E4BC->f00].f0D, 0);
    }
}
