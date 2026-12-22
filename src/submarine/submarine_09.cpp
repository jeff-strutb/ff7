#include "game.h"

/* @draft 0x00798E50 ff7 func_00798E50 */
void func_00798E50(void)
{
    int local_4i;

    D_00E65508[0] = 8;
    D_00E6550C = 7;
    D_00E65514 = 6;
    D_00E65510 = D_00E65514;
    for (local_4i = 4; local_4i < 8; local_4i++) {
        D_00E65508[local_4i] = 5;
    }
    for (local_4i = 8; local_4i < 16; local_4i++) {
        D_00E65508[local_4i] = 4;
    }
    for (local_4i = 16; local_4i < 32; local_4i++) {
        D_00E65508[local_4i] = 3;
    }
    for (local_4i = 32; local_4i < 64; local_4i++) {
        D_00E65508[local_4i] = 2;
    }
    for (local_4i = 64; local_4i < 128; local_4i++) {
        D_00E65508[local_4i] = 1;
    }
    for (local_4i = 128; local_4i < 256; local_4i++) {
        D_00E65508[local_4i] = 0;
    }
}

/* @draft 0x00798F76 ff7 func_00798F76 */
void func_00798F76(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 128; local_4i++) {
        D_00E65940[local_4i] = 0;
    }
    for (local_4i = 128; local_4i < 192; local_4i++) {
        D_00E65940[local_4i] = 1;
    }
    for (local_4i = 192; local_4i < 224; local_4i++) {
        D_00E65940[local_4i] = 2;
    }
    for (local_4i = 224; local_4i < 240; local_4i++) {
        D_00E65940[local_4i] = 3;
    }
    for (local_4i = 240; local_4i < 248; local_4i++) {
        D_00E65940[local_4i] = 4;
    }
    for (local_4i = 248; local_4i < 252; local_4i++) {
        D_00E65940[local_4i] = 5;
    }
    D_00E65D34 = 6;
    D_00E65D30 = D_00E65D34;
    D_00E65D38 = 7;
    D_00E65D3C = 8;
}

/* @draft 0x007990A8 ff7 func_007990A8 */
int func_007990A8(int arg0)
{
    u8 local_Cb;
    int local_8;
    u8 local_4i;

    local_8 = 0;
    if (arg0 > 0) {
        local_4i = arg0 >> 24;
        local_Cb = D_00E65508[local_4i];
        local_8 += local_Cb;
        if (local_Cb != 8) {
            return local_8;
        }
        local_4i = arg0 * 256 >> 24;
        local_Cb = D_00E65508[local_4i];
        local_8 += local_Cb;
        if (local_Cb != 8) {
            return local_8;
        }
        local_4i = arg0 << 16 >> 24;
        local_Cb = D_00E65508[local_4i];
        local_8 += local_Cb;
        if (local_Cb != 8) {
            return local_8;
        }
        local_4i = arg0 << 24 >> 24;
        local_Cb = D_00E65508[local_4i];
        local_8 += local_Cb;
        return local_8;
    }
    local_4i = arg0 >> 24;
    local_Cb = D_00E65940[local_4i];
    local_8 += local_Cb;
    if (local_Cb != 8) {
        return local_8;
    }
    local_4i = arg0 * 256 >> 24;
    local_Cb = D_00E65940[local_4i];
    local_8 += local_Cb;
    if (local_Cb != 8) {
        return local_8;
    }
    local_4i = arg0 << 16 >> 24;
    local_Cb = D_00E65940[local_4i];
    local_8 += local_Cb;
    if (local_Cb != 8) {
        return local_8;
    }
    local_4i = arg0 << 24 >> 24;
    local_Cb = D_00E65940[local_4i];
    local_8 += local_Cb;
    return local_8;
}
