#include "game.h"

/* @draft 0x0064EEF0 ff7 func_0064EEF0 */
int func_0064EEF0(S_00428FFC_mC *arg0, S_0064EA90_C *arg1)
{
    S_0064EA90_C *local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    S_0064EEF0_m4 *local_4i;

    local_Cf = arg1->f00;
    local_8f = arg1->f01;
    local_4i = (S_0064EEF0_m4 *)(local_8f * 60 + (int)D_00CF2458);
    switch (local_Cf) {
    case 0:
        local_4i->f00 = arg1->f03 * 256 & 0xff00 | arg1->f02 & 0xff;
        local_4i->f02 = arg1->f05 * 256 & 0xff00 | arg1->f04 & 0xff;
        local_4i->f04 = arg1->f07 * 256 & 0xff00 | arg1->f06 & 0xff;
        local_4i->f06 = arg1->f09 * 256 & 0xff00 | arg1->f08 & 0xff;
        local_4i->f08 = arg1->f0B * 256 & 0xff00 | arg1->f0A & 0xff;
        local_4i->f0A = arg1->f0D * 256 & 0xff00 | arg1->f0C & 0xff;
        local_4i->f0C = arg1->f0F * 256 & 0xff00 | arg1->f0E & 0xff;
        local_4i->f0E = arg1->f11 * 256 & 0xff00 | arg1->f10 & 0xff;
        local_4i->f10 = arg1->f13 * 256 & 0xff00 | arg1->f12 & 0xff;
        if (local_4i->f06 < 0 && local_4i->f0C > 0) {
            local_4i->f0C *= -1;
        }
        if (local_4i->f08 < 0 && local_4i->f0E > 0) {
            local_4i->f0E *= -1;
        }
        if (local_4i->f0A < 0 && local_4i->f10 > 0) {
            local_4i->f10 *= -1;
        }
        local_4i->f12 = arg1->f14;
        local_4i->f13 = 0;
        return 1;
        break;
    case 1:
        local_10d = 0;
        local_14i = (S_0064EA90_C *)D_00CF2438;
        local_14i->f00 = local_4i->f00 & 0xff;
        local_14i->f01 = local_4i->f00 >> 8 & 0xff;
        local_14i->f02 = local_4i->f02 & 0xff;
        local_14i->f03 = local_4i->f02 >> 8 & 0xff;
        local_14i->f04 = local_4i->f04 & 0xff;
        local_14i->f05 = local_4i->f04 >> 8 & 0xff;
        local_14i->f06 = local_4i->f12;
        func_0064E9B0(arg0, local_14i);
        if (!local_4i->f13) {
            local_4i->f00 += local_4i->f0C;
            if ((local_4i->f0C >= 0 && local_4i->f00 >= local_4i->f06) || (local_4i->f0C < 0 && local_4i->f00 <= local_4i->f06)) {
                local_4i->f00 = local_4i->f06;
                local_10d |= 1;
            }
            local_4i->f02 += local_4i->f0E;
            if ((local_4i->f0E >= 0 && local_4i->f02 >= local_4i->f08) || (local_4i->f0E < 0 && local_4i->f02 <= local_4i->f08)) {
                local_4i->f02 = local_4i->f08;
                local_10d |= 2;
            }
            local_4i->f04 += local_4i->f10;
            if ((local_4i->f10 >= 0 && local_4i->f04 >= local_4i->f0A) || (local_4i->f10 < 0 && local_4i->f04 <= local_4i->f0A)) {
                local_4i->f04 = local_4i->f0A;
                local_10d |= 4;
            }
            if (local_10d == 7) {
                local_4i->f13++;
            }
            return 0;
            break;
        }
        return 1;
        break;
    default:
        return 1;
    }
}
