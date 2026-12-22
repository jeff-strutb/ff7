#include "game.h"

/* WHAT IT DOES: Sets up or runs one of the drawing effects of a field model.
 * HOW: Mode 0 sets the effect's times and sizes, with special values for certain models, known by the sizes of their
 *      parts. Mode 1 draws the model with func_0064E410 and goes through four phases: a long wait, a run up to 288, a
 *      wait of 10, a second run. Three of the values it hands to the drawing are never set.
 * Entry: the renderer's part, the model's parts, two values that are not used, the mode with the model's number.
 * Exit: 1 after mode 0, else 0; the model's record in D_00CF2458 is changed. */
/* @implements 0x0064DC80 ff7 func_0064DC80 */
int func_0064DC80(S_0063922B_m4 *arg0, S_0064DC80_C *arg1, int arg2, int arg3, S_0064DC80_18 *arg4)
{
    S_0064E410_10 *local_48i;
    s16 local_44j;
    int local_40h;
    int local_3Cl;
    S_0064DC80_C *local_38e;
    P_00A21A58 *local_34g;
    int local_30d;
    int local_2Ch;
    int local_28e;
    int unused_24n;
    int local_20c;
    int local_1Cc;
    int local_18a;
    S_0064DC80_m14 *local_14n;
    s16 local_10o[2];
    s16 local_Ck[2];
    s16 local_8i[2];
    s16 local_4i;

    local_1Cc = arg4->f00;
    local_18a = arg4->f01;
    local_14n = (S_0064DC80_m14 *)(local_18a * 60 + (int)D_00CF2458);
    if (D_00CF0830[local_18a]) {
        local_1Cc = 0;
    }
    switch (local_1Cc) {
    case 0:
        for (local_20c = 0; local_20c < arg1->f00; local_20c++) {
            *(int *)((char *)arg1 + local_20c * 12 + 8) = 0;
        }
        local_14n->f00 = 0;
        local_14n->f02 = 0;
        local_14n->f04 = 0;
        local_14n->f08 = 0;
        local_14n->f0A = 0;
        local_14n->f0C = 0;
        local_14n->f06 = 16;
        local_14n->f0E = 100;
        local_14n->f10 = 0x800;
        local_14n->f12 = 4;
        local_14n->f14 = 4;
        local_14n->f16 = 5;
        local_14n->f18 = 0;
        local_14n->f1A = 0;
        if (arg1->f00 == 1) {
            if (arg1->f0C == 54) {
                local_14n->f06 = 32;
                local_14n->f0E = 16;
                local_14n->f10 = 0x400;
                local_14n->f16 = 9;
            } else if (arg1->f0C == 35) {
                local_14n->f10 = 512;
                local_14n->f12 = 7;
                local_14n->f14 = 7;
                local_14n->f16 = 6;
                local_14n->f1A = 16;
            } else if ((arg1->f0C == 112 && arg1->f10 == 64) || ((arg1->f0C == 109 && arg1->f10 == 64) || ((arg1->f0C == 94 && arg1->f10 == 64) || (arg1->f0C == 95 && arg1->f10 == 62)))) {
                local_14n->f10 = 224;
                local_14n->f12 = 6;
                local_14n->f14 = 6;
                local_14n->f16 = 7;
            } else if (arg1->f0C == 72 && arg1->f10 == 140) {
                local_14n->f06 = 32;
            } else if (arg1->f0C == 80 && arg1->f10 == 76) {
                local_14n->f06 = 12;
                local_14n->f10 = 0x400;
                local_14n->f12 = 7;
                local_14n->f14 = 7;
                local_14n->f16 = 7;
            }
        } else if (arg1->f00 == 4) {
            if (arg1->f0C == 35 && arg1->f18 == 36) {
                local_14n->f06 = 24;
                local_14n->f10 = 0x400;
                local_14n->f12 = 5;
                local_14n->f14 = 5;
                local_14n->f16 = 6;
                local_14n->f1A = 40;
            } else if (arg1->f0C == 16 && arg1->f18 == 42) {
                local_14n->f06 = 16;
                local_14n->f10 = 0x400;
                local_14n->f12 = 6;
                local_14n->f14 = 6;
                local_14n->f16 = 5;
                local_14n->f1A = 16;
            } else if (arg1->f0C == 36 && arg1->f18 == 36) {
                D_00CF0830[local_18a] = 0;
                return 0;
            }
        } else if (arg1->f00 == 2 || arg1->f00 == 3) {
            local_14n->f06 = 24;
            local_14n->f10 = 0x400;
            local_14n->f12 = 5;
            local_14n->f14 = 5;
            local_14n->f16 = 5;
            local_14n->f1A = 16;
        }
        D_00CF0830[local_18a] = 0;
        return 1;
    case 1:
        local_48i = (S_0064E410_10 *)D_00CF2438;
        local_34g = func_00660AC0(0);
        local_44j = D_00CF0DE8[local_18a].f18 > 512 ? D_00CF0DE8[local_18a].f18 / 512 : 1;
        local_40h = local_14n->f10 * local_44j;
        local_48i->f00 = local_30d & 0xff;
        local_48i->f01 = local_30d >> 8 & 0xff;
        local_48i->f02 = local_2Ch & 0xff;
        local_48i->f03 = local_2Ch >> 8 & 0xff;
        local_48i->f04 = local_28e & 0xff;
        local_48i->f05 = local_28e >> 8 & 0xff;
        local_48i->f06 = local_40h & 0xff;
        local_48i->f07 = local_40h >> 8 & 0xff;
        local_48i->f0E = 192;
        local_48i->f0F = 0;
        local_48i->f10 = 192;
        local_48i->f11 = 0;
        local_48i->f12 = 192;
        local_48i->f13 = 0;
        local_48i->f08 = 255;
        local_48i->f09 = 0;
        local_48i->f0A = 255;
        local_48i->f0B = 0;
        local_48i->f0C = 255;
        local_48i->f0D = 0;
        arg1->f04 = 1;
        local_38e = arg1;
        func_006846B8((int)local_38e, (int)func_0064ABBE, arg0->fB4);
        if (arg1->f00 == 4) {
            if (arg1->f0C == 35 && arg1->f18 == 36) {
                arg1->f2C = 0;
                arg1->f08 = 0;
            } else if (arg1->f0C == 16 && arg1->f18 == 42) {
                arg1->f20 = 0;
                arg1->f08 = 0;
            } else if (arg1->f0C == 36 && arg1->f18 == 36) {
                arg1->f14 = 0;
                arg1->f08 = 0;
            }
        }
        if (local_14n->f06 <= 0) {
            local_14n->f06 = 16;
        }
        local_10o[0] = local_44j;
        local_10o[1] = local_14n->f12;
        local_Ck[0] = local_14n->f14;
        local_Ck[1] = local_14n->f16;
        local_8i[0] = local_14n->f18;
        local_8i[1] = local_14n->f1A;
        local_4i = local_14n->f06;
        func_0064E410(arg0, arg1, local_48i, local_18a, local_14n->f00 / local_14n->f06, (S_0064FC6E_18 *)(int)local_10o);
        func_006846B8(local_3Cl, (int)func_0064AC1E, arg0->fB4);
        switch ((u32)local_14n->f04) {
        case 0:
            local_14n->f02++;
            if (local_14n->f02 >= local_14n->f0E) {
                local_14n->f00 = 0;
                local_14n->f08 = 256;
                local_14n->f0A = 256;
                local_14n->f0C = 256;
                local_14n->f04 = 1;
            }
            break;
        case 1:
            local_14n->f00 += local_14n->f06;
            if (local_14n->f00 >= 288) {
                local_14n->f02 = 0;
                local_14n->f08 = 0;
                local_14n->f0A = 0;
                local_14n->f0C = 0;
                local_14n->f04 = 2;
            }
            break;
        case 2:
            local_14n->f02++;
            if (local_14n->f02 >= 10) {
                local_14n->f00 = 0;
                local_14n->f08 = 256;
                local_14n->f0A = 256;
                local_14n->f0C = 256;
                local_14n->f04 = 3;
            }
            break;
        case 3:
            local_14n->f00 += local_14n->f06;
            if (local_14n->f00 >= 288) {
                local_14n->f02 = 0;
                local_14n->f08 = 0;
                local_14n->f0A = 0;
                local_14n->f0C = 0;
                local_14n->f04 = 0;
            }
        }
    }
    return 0;
}
