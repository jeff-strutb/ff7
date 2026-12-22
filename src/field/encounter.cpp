#include "game.h"

/* @draft 0x0060B1D0 ff7 func_0060B1D0 */
int func_0060B1D0(void)
{
    D_00CB2D0C++;
    if (!D_00CB2D0C) {
        D_00CB2D10 += 13;
    }
    return D_008FB9A0[D_00CB2D0C] - D_00CB2D10;
}

/* @draft 0x0060B217 ff7 func_0060B217 */
u8 func_0060B217(void)
{
    D_00CB2D00++;
    return D_008FB9A0[D_00CB2D00];
}

/* @draft 0x0060B236 ff7 func_0060B236 */
void func_0060B236(void)
{
    u8 local_10i;
    int local_Cd;
    u8 local_8e;
    s16 *local_4i;

    if (!D_00CB2474) {
        local_4i = D_00CF0B0C;
    } else {
        local_4i = (s16 *)((int)D_00CF0B0C + 24);
    }
    D_00CB2D14 += 32;
    if (!D_00CB2D14) {
        func_006C2668();
        D_00DB21CA++;
        if (!D_00DB21CA && D_00DB21CB != 255) {
            D_00DB21CB++;
        }
        if (*local_4i & 1 && (!D_00CB2CE8 && !D_00CB2473)) {
            D_00CB2D18 += D_00CB2D20[D_00CB2CDC].f76 / ((*local_4i & 0xff00) >> 8);
            local_10i = func_0060B1D0();
            if (local_10i < (D_00DAE0C3 & 0x7f)) {
                D_00CB2CFC = 4;
            } else {
                D_00CB2CFC = 0;
            }
            local_10i = func_0060B1D0();
            if (local_10i < (u32)(D_00CB2D18 * D_00DAE0C1) >> 12) {
                D_00CB2439 = 2;
                D_00CB2D08 = 1;
                local_8e = 0;
                local_10i = func_0060B217() >> 2;
                if (!(D_00DAE0C3 & 0x80)) {
                    local_8e += local_4i[7] >> 10;
                } else {
                    local_8e += local_4i[7] >> 11;
                }
                if (local_10i < local_8e) {
                    D_00CB243A = local_4i[7] & 0x3ff;
                    D_00CB2CFC = 0;
                } else {
                    if (!(D_00DAE0C3 & 0x80)) {
                        local_8e += local_4i[8] >> 10;
                    } else {
                        local_8e += local_4i[8] >> 11;
                    }
                    if (local_10i < local_8e) {
                        D_00CB243A = local_4i[8] & 0x3ff;
                        D_00CB2CFC = 0;
                    } else {
                        local_8e += local_4i[9] >> 10;
                        if (local_10i < local_8e) {
                            D_00CB243A = local_4i[9] & 0x3ff;
                        } else {
                            if (!(D_00DAE0C3 & 0x80)) {
                                local_8e += local_4i[10] >> 10;
                            } else {
                                local_8e += local_4i[10] >> 11;
                            }
                            if (local_10i < local_8e) {
                                D_00CB243A = local_4i[10] & 0x3ff;
                            } else {
                                local_8e = 0;
                                local_10i = func_0060B217() >> 2;
                                D_00CB243A = local_4i[6] & 0x3ff;
                                for (local_Cd = 0; local_Cd < 5; local_Cd++) {
                                    local_8e += local_4i[local_Cd + 1] >> 10;
                                    if (local_10i < local_8e) {
                                        D_00CB243A = local_4i[local_Cd + 1] & 0x3ff;
                                        break;
                                    }
                                }
                                if (D_00CB243A != D_00CB2D04) {
                                    D_00CB2D04 = D_00CB243A;
                                } else {
                                    local_8e = 0;
                                    local_10i = func_0060B217() >> 2;
                                    D_00CB243A = local_4i[6] & 0x3ff;
                                    for (local_Cd = 0; local_Cd < 5; local_Cd++) {
                                        local_8e += local_4i[local_Cd + 1] >> 10;
                                        if (local_10i < local_8e) {
                                            D_00CB243A = local_4i[local_Cd + 1] & 0x3ff;
                                            D_00CB2D04 = D_00CB243A;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/* @draft 0x0060B663 ff7 func_0060B663 */
void func_0060B663(void)
{
    s16 local_18[2];
    s16 local_14g[2];
    u8 local_10e;
    int local_Cg;
    u8 local_8g;
    s16 *local_4i;

    local_18[0] = 40;
    local_18[1] = 20;
    local_14g[0] = 12;
    local_14g[1] = 8;
    if (!D_00CB2474) {
        local_4i = D_00CF0B0C;
    } else {
        local_4i = (s16 *)((int)D_00CF0B0C + 24);
    }
    if (*local_4i & 1 && !D_00CB2473) {
        D_00CB2D14 += 16;
        if (!D_00CB2D14) {
            D_00CB2D18 += D_00CB2D20[D_00CB2CDC].f76 / local_18[((*local_4i & 0xc000) >> 14)];
            D_00CB2D0C++;
            if (!D_00CB2D0C) {
                D_00CB2D10 += 13;
            }
            local_10e = D_008FB9A0[D_00CB2D0C] - D_00CB2D10;
            if (local_10e < (u8)(D_00CB2D18 >> 8)) {
                func_0062D31E();
                D_00CB2439 = 2;
                D_00CB2D08 = 1;
                local_10e = D_008FB9A0[D_00CB2D0C] >> 2;
                D_00CB2D0C++;
                if (local_10e < local_4i[7] >> 10) {
                    D_00CB243A = local_4i[7] & 0x3ff;
                }
                if (local_10e < (local_4i[7] >> 10) + (local_4i[8] >> 10)) {
                    D_00CB243A = local_4i[7] & 0x3ff;
                }
                local_10e = D_008FB9A0[D_00CB2D0C] >> 2;
                D_00CB2D0C++;
                if (local_10e < local_4i[9] >> 10) {
                    D_00CB243A = local_4i[9] & 0x3ff;
                }
                local_10e = D_008FB9A0[D_00CB2D0C] >> 2;
                D_00CB2D0C++;
                if (local_10e < local_4i[10] >> 10) {
                    D_00CB243A = local_4i[10] & 0x3ff;
                }
                local_8g = 0;
                for (local_Cg = 0; local_Cg < 6; local_Cg++) {
                    local_10e = D_008FB9A0[D_00CB2D0C] >> 2;
                    D_00CB2D0C++;
                    local_8g += local_4i[local_Cg + 1] >> 10;
                    if (local_10e < local_8g) {
                        D_00CB243A = local_4i[local_Cg + 1] & 0x3ff;
                        break;
                    }
                }
            }
        }
    }
}
