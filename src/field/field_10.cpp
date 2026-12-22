#include "game.h"

/* @draft 0x0064E9B0 ff7 func_0064E9B0 */
int func_0064E9B0(S_00428FFC_mC *arg0, S_0064EA90_C *arg1)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    local_4i = arg1->f01 * 256 & 0xff00 | arg1->f00 & 0xff;
    local_8 = arg1->f03 * 256 & 0xff00 | arg1->f02 & 0xff;
    local_Cb = arg1->f05 * 256 & 0xff00 | arg1->f04 & 0xff;
    if (local_4i > 255 || (local_8 > 255 || (local_Cb > 255 || (local_4i < -255 || (local_8 < -255 || local_Cb < -255))))) {
        return 0;
    }
    func_0064F330(arg0, local_4i, local_8, local_Cb);
    return 1;
}

/* @draft 0x0064EA90 ff7 func_0064EA90 */
int func_0064EA90(S_00428FFC_mC *arg0, S_0064EA90_C *arg1)
{
    S_0064EA90_C *local_10i;
    int local_Cd;
    int local_8e;
    S_0064EA90_m4 *local_4i;

    local_Cd = arg1->f00;
    local_8e = arg1->f01;
    local_4i = (S_0064EA90_m4 *)(local_8e * 60 + (int)D_00CF2458);
    switch (local_Cd) {
    case 0:
        local_4i->f00 = arg1->f02;
        local_4i->f01 = arg1->f03;
        local_4i->f02 = arg1->f04;
        local_4i->f03 = arg1->f05;
        local_4i->f04 = arg1->f06;
        local_4i->f05 = arg1->f07;
        local_4i->f06 = arg1->f08;
        local_4i->f07 = arg1->f09;
        local_4i->f08 = arg1->f0A;
        local_4i->f09 = arg1->f0B;
        local_4i->f0A = arg1->f0C;
        local_4i->f0B = arg1->f0D;
        local_4i->f0C = arg1->f0F * 256 & 0xff00 | arg1->f0E & 0xff;
        local_4i->f0E = arg1->f11 * 256 & 0xff00 | arg1->f10 & 0xff;
        local_4i->f10 = arg1->f13 * 256 & 0xff00 | arg1->f12 & 0xff;
        local_4i->f12 = arg1->f15 * 256 & 0xff00 | arg1->f14 & 0xff;
        local_4i->f14 = arg1->f17 * 256 & 0xff00 | arg1->f16 & 0xff;
        local_4i->f16 = arg1->f19 * 256 & 0xff00 | arg1->f18 & 0xff;
        local_4i->f18 = arg1->f1B * 256 & 0xff00 | arg1->f1A & 0xff;
        local_4i->f1A = arg1->f1D * 256 & 0xff00 | arg1->f1C & 0xff;
        local_4i->f1C = arg1->f1F * 256 & 0xff00 | arg1->f1E & 0xff;
        return 1;
        break;
    case 1:
        local_10i = (S_0064EA90_C *)D_00CF2438;
        local_10i->f00 = local_4i->f00;
        local_10i->f01 = local_4i->f01;
        local_10i->f02 = local_4i->f02;
        local_10i->f03 = local_4i->f03;
        local_10i->f04 = local_4i->f04;
        local_10i->f05 = local_4i->f05;
        local_10i->f06 = local_4i->f06;
        local_10i->f07 = local_4i->f07;
        local_10i->f08 = local_4i->f08;
        local_10i->f09 = local_4i->f09;
        local_10i->f0A = local_4i->f0A;
        local_10i->f0B = local_4i->f0B;
        local_10i->f0C = local_4i->f0C & 0xff;
        local_10i->f0D = local_4i->f0C >> 8 & 0xff;
        local_10i->f0E = local_4i->f0E & 0xff;
        local_10i->f0F = local_4i->f0E >> 8 & 0xff;
        local_10i->f10 = local_4i->f10 & 0xff;
        local_10i->f11 = local_4i->f10 >> 8 & 0xff;
        local_10i->f12 = local_4i->f12 & 0xff;
        local_10i->f13 = local_4i->f12 >> 8 & 0xff;
        local_10i->f14 = local_4i->f14 & 0xff;
        local_10i->f15 = local_4i->f14 >> 8 & 0xff;
        local_10i->f16 = local_4i->f16 & 0xff;
        local_10i->f17 = local_4i->f16 >> 8 & 0xff;
        local_10i->f18 = local_4i->f18 & 0xff;
        local_10i->f19 = local_4i->f18 >> 8 & 0xff;
        local_10i->f1A = local_4i->f1A & 0xff;
        local_10i->f1B = local_4i->f1A >> 8 & 0xff;
        local_10i->f1C = local_4i->f1C & 0xff;
        local_10i->f1D = local_4i->f1C >> 8 & 0xff;
        func_0064E730(arg0, local_10i);
    default:
        return 0;
    }
}
