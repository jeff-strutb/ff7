#include "game.h"

/* @draft 0x005C8C00 ff7 func_005C8C00 */
int func_005C8C00(void)
{
    int local_8a;
    int local_4i;

    local_4i = func_005C8B4C(7);
    local_8a = D_007AD578[local_4i];
    return local_8a;
}

/* @draft 0x005C8C2D ff7 func_005C8C2D */
int func_005C8C2D(void)
{
    int local_4i;

    local_4i = func_005C8B4C(54);
    return local_4i;
}

/* @draft 0x005C8C4A ff7 func_005C8C4A */
int func_005C8C4A(void)
{
    int local_4i;

    local_4i = func_005C8B4C(16) + 56;
    return local_4i;
}

/* @draft 0x005C8C6A ff7 func_005C8C6A */
void func_005C8C6A(int arg0, int arg1)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    S_005C8C6A_m4 *local_4i;

    if (arg1 && D_0099C78C[arg0].f00 & ~0x7d7fb3bb) {
    } else if (arg0 < 3 && !(D_0099C78C[arg0].f04 & 0x10)) {
        local_4i = (S_005C8C6A_m4 *)(arg0 * 0x440 + (int)D_00DABAA4);
        for (local_8h = 0; local_8h < 8; local_8h++) {
            local_10a = arg1 * 3 + 1;
            for (local_Ci = 0; local_Ci < 3; local_Ci++) {
                if (local_4i[local_8h].f00 == local_10a + local_Ci) {
                    local_14c = local_4i[local_8h].f02;
                    if (local_14c) {
                        if (!arg1) {
                            local_14c = 100;
                            local_4i[local_8h].f02--;
                        }
                        if (func_005C8B4C(100) < local_14c) {
                            local_20f = func_005C8E5B(arg0, local_Ci, local_4i[local_8h].f01, (S_005C8E5B_14 *)(int)&local_1Cg);
                            if (local_20f & 2) {
                                local_28k = D_0099C78C[arg0].f1A;
                            } else {
                                local_28k = 1 << arg0;
                            }
                            switch (arg1) {
                            case 0:
                                local_24i = 0;
                                local_28k &= 0xf;
                                break;
                            case 1:
                                local_24i = 1;
                                local_28k = 0;
                                D_0099A1C0[arg0].f29 |= 4;
                                break;
                            case 2:
                                local_24i = 1;
                            }
                            func_004325F7(arg0, local_24i, local_1Cg, local_18e, local_28k);
                        }
                    }
                }
            }
        }
    }
}

/* @draft 0x005C8E5B ff7 func_005C8E5B */
int func_005C8E5B(int arg0, int arg1, int arg2, S_005C8E5B_14 *arg3)
{
    int local_4i;

    local_4i = 3;
    arg3->f00 = D_007AD58C[arg1];
    arg3->f04 = -1;
    if (arg3->f00 != 1) {
        arg3->f04 = arg2;
        if (arg3->f04 >= 253) {
            arg3->f04 = ((int (*)())D_007AD18C[arg2])();
        }
        if (arg3->f00 == 2) {
            local_4i = D_00DAAC7C[arg3->f04].f08;
            if (arg3->f04 >= 56) {
                arg3->f00 = 3;
                arg3->f04 -= 56;
            }
        } else {
            arg3->f00 = arg3->f04;
            arg3->f04 = -1;
            local_4i = D_00DAAB78[arg3->f00].f01;
        }
    }
    return local_4i;
}
