#include "game.h"

/* @draft 0x005EE0C0 ff7 func_005EE0C0 */
void func_005EE0C0(void)
{
    if (!D_00C30E10) {
        D_00C4D5FC = 0;
        D_00C4D5F8 = 0;
        if (func_0041AAD7(0x8000)) {
            D_00C4D5FC = 4;
        }
        if (func_0041AAD7(0x2000)) {
            D_00C4D5FC = 6;
        }
        if (func_0041AAD7(0x1000)) {
            D_00C4D5FC = 8;
            if (func_0041AAD7(0x8000)) {
                D_00C4D5FC = 7;
            }
            if (func_0041AAD7(0x2000)) {
                D_00C4D5FC = 9;
            }
        }
        if (func_0041AAD7(0x4000)) {
            D_00C4D5FC = 2;
            if (func_0041AAD7(0x8000)) {
                D_00C4D5FC = 1;
            }
            if (func_0041AAD7(0x2000)) {
                D_00C4D5FC = 3;
            }
        }
        if (D_00C30F40 == 1) {
            if (func_0041AAD7(0x4000)) {
                D_00C3120C += 10;
            }
            if (func_0041AAD7(0x1000)) {
                D_00C3120C -= 10;
            }
            if (func_0041AAD7(0x8000)) {
                D_00C31208 -= 10;
            }
            if (func_0041AAD7(0x2000)) {
                D_00C31208 += 10;
            }
            D_00C31120 = 0;
            if (func_0041AAD7(32)) {
                func_005E964A(D_00C31200);
                D_00C4D604 = 1;
                if (D_00C31200 > 8) {
                    D_00C31200--;
                }
                if (!D_00C31124) {
                    D_00C31124 = 1;
                    D_00C31120 = 1;
                    D_00C38D8C++;
                    D_00C38D8C = D_00C38D8C % 3;
                } else {
                    D_00C31124--;
                }
            } else {
                if (D_00C4D604) {
                    func_005E964A(0);
                    D_00C4D604 = 0;
                }
                if (D_00C31200 < 128) {
                    D_00C31200++;
                }
            }
            if (D_00C31208 > 320) {
                D_00C31208 = 320;
            }
            if (D_00C31208 < 0) {
                D_00C31208 = 0;
            }
            if (D_00C3120C > 240) {
                D_00C3120C = 240;
            }
            if (D_00C3120C < 0) {
                D_00C3120C = 0;
            }
        }
        if (!D_00C30F40) {
            if (func_0041AAD7(0x4000)) {
                D_00C30E04 -= 10;
            }
            if (func_0041AAD7(0x1000)) {
                D_00C30E04 += 10;
            }
            if (func_0041AAD7(0x8000)) {
                D_00C30E00 -= 10;
            }
            if (func_0041AAD7(0x2000)) {
                D_00C30E00 += 10;
            }
            if (func_0041AAD7(64)) {
                D_00C30FC0 -= 100;
            }
            if (func_0041AAD7(16)) {
                D_00C30FC0 += 100;
            }
            if (func_0041AAD7(128)) {
                D_00C30FB8 -= 100;
            }
            if (func_0041AAD7(32)) {
                D_00C30FB8 += 100;
            }
            if (func_0041AAD7(8)) {
                D_00C30FBC -= 100;
            }
            if (func_0041AAD7(2)) {
                D_00C30FBC += 100;
            }
            if (func_0041AAD7(4)) {
                D_00C30E18 += 0x400;
            }
            if (func_0041AAD7(1) && D_00C30E18 > 0x3ff) {
                D_00C30E18 -= 0x400;
            }
            if (func_0041AAD7(0x800)) {
                D_00C30E18 = 0;
            }
        }
    }
    if (func_0041AAD7(0x800)) {
        D_00C4D600++;
    } else {
        D_00C4D600 = 0;
    }
    if (D_00C4D600 == 1) {
        if (D_00C30E10 == 1) {
            D_00C30E10 = 0;
        } else {
            D_00C30E10 = 1;
        }
        func_005E9455(59);
    }
}
