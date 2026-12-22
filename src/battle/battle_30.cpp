#include "game.h"

/* @draft 0x005D1490 ff7 func_005D1490 */
void func_005D1490(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_005D1490_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = 0;
    for (local_8g = 0; local_8g < 320; local_8g++) {
        local_10c = (S_005D1490_m10 *)(local_8g * 6 + (int)&D_0099DA04[0].f00);
        local_20k = D_00DB181C[local_8g];
        local_18g = 0;
        local_1Cl = 0;
        local_14e = 11;
        if (local_20k != 0xffff) {
            local_18g = local_20k >> 9 & 0x7f;
            local_20k &= 0x1ff;
            if (local_20k < 128) {
                local_14e = D_00DAE752[local_20k].f00 & 0xb;
                local_1Cl = D_00DAE752[local_20k].f02;
            } else if (local_20k < 256) {
                local_14e = D_00DAFD18[local_20k - 128].f2A & 0xb;
                local_1Cl = D_00DAFD18[local_20k - 128].f00;
            } else if (local_20k < 288) {
                local_14e = D_00DAE2CA[local_20k - 256].f1E & 0xb;
                local_1Cl = 3;
            } else if (local_20k < 320) {
                local_14e = D_00DAE0D4[local_20k - 288].f02 & 0xb;
                local_1Cl = 3;
            }
            local_4i = local_8g + 1;
        }
        local_10c->f00 = local_20k;
        local_10c->f02 = local_18g;
        local_10c->f03 = local_1Cl;
        local_10c->f04 = local_14e;
    }
    local_Ch = (local_4i + 1) / 2;
    if (local_Ch < 3) {
        local_Ch = 3;
    }
    D_0099D7C0 = local_Ch;
}
