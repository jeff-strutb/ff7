#include "game.h"

/* @draft 0x00651B90 ff7 func_00651B90 */
void func_00651B90(void)
{
    D_00D7702C = 0;
    D_00D77030 = 0;
    D_00D77034 = 0;
    D_00D77038 = 0;
    D_00D7703C = 0;
}

/* @draft 0x00651BC7 ff7 func_00651BC7 */
void func_00651BC7(void)
{
    D_00D77034 = 0;
    D_00D77030 = D_00D77034;
    D_00D77038 = D_00D7702C;
    if (!D_00D7703C) {
        if (D_00D7702C & 2) {
            D_00D77030 = 2;
        }
        if (D_00D7702C & 1) {
            D_00D77030 = 1;
        }
        if (D_00D7702C & 4) {
            D_00D77034 = 8;
        }
        if (D_00D7702C & 8) {
            D_00D77034 = 2;
        }
        if (D_00D7702C & 0x20) {
            if (D_00D7702C & 4) {
                D_00D77034 = 9;
            } else if (D_00D7702C & 8) {
                D_00D77034 = 3;
            } else {
                D_00D77034 = 6;
            }
        }
        if (D_00D7702C & 0x10) {
            if (D_00D7702C & 4) {
                D_00D77034 = 7;
            } else if (D_00D7702C & 8) {
                D_00D77034 = 1;
            } else {
                D_00D77034 = 4;
            }
        }
    }
}

/* @draft 0x00651CE4 ff7 func_00651CE4 */
void func_00651CE4(void)
{
    D_00D77038 = 0;
    D_00D77034 = D_00D77038;
    D_00D77030 = D_00D77034;
    if (!D_00D7703C) {
        if (func_0041AAE4(32)) {
            D_00D77038 |= 1;
            D_00D77030 = 2;
        }
        if (func_0041AAE4(128)) {
            D_00D77030 = 1;
            D_00D77038 |= 2;
        }
        if (func_0041AAD7(0x1000)) {
            D_00D77034 = 8;
            D_00D77038 |= 4;
        }
        if (func_0041AAD7(0x4000)) {
            D_00D77034 = 2;
            D_00D77038 |= 8;
        }
        if (func_0041AAD7(0x2000)) {
            D_00D77038 |= 0x20;
            if (func_0041AAD7(0x1000)) {
                D_00D77034 = 9;
            } else {
                if (func_0041AAD7(0x4000)) {
                    D_00D77034 = 3;
                } else {
                    D_00D77034 = 6;
                }
            }
        }
        if (func_0041AAD7(0x8000)) {
            D_00D77038 |= 0x10;
            if (func_0041AAD7(0x1000)) {
                D_00D77034 = 7;
            } else {
                if (func_0041AAD7(0x4000)) {
                    D_00D77034 = 1;
                } else {
                    D_00D77034 = 4;
                }
            }
        }
    }
}
