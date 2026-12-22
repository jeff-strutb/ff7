#include "game.h"

/* WHAT IT DOES: Draws a line that is less than half as steep as it is long, from both ends to the
 *      middle.
 * HOW: Hand-written assembly in the original. Every turn sets two pixels at each end. The error
 *      chooses one of three patterns for the two steps: none to the side, the second one, or the
 *      first one. Up to three pixels are left over and drawn at the end.
 * Entry: the start error, bytes to the side, bytes along the line, the colour, the addresses of
 *      the first and of the last pixel. Two increments, a limit, the number of double steps and
 *      the number of pixels left over stand in globals.
 * Exit: nothing; the pixels are written. */
/* @draft 0x006A39A0 ff7 func_006A39A0 */
void func_006A39A0(int error, int sideStep, int step, int color, int first, int last)
{
    int count;

    count = D_00DA4360;
    *(u16 *)first = (u16)color;
    *(u16 *)last = (u16)color;
    while (count) {
        if (error < 0) {
            first += step;
            *(u16 *)first = (u16)color;
            first += step;
            *(u16 *)first = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            error += D_00DA4350;
        } else if (error < D_00DA4358) {
            first += step;
            *(u16 *)first = (u16)color;
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            error += D_00DA4354;
        } else {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            first += step;
            *(u16 *)first = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            error += D_00DA4354;
        }
        count--;
    }
    count = D_00DA435C;
    if (count) {
        if (error < 0) {
            first += step;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step;
                    *(u16 *)last = (u16)color;
                }
            }
        } else if (error < D_00DA4358) {
            first += step;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step + sideStep;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step;
                    *(u16 *)last = (u16)color;
                }
            }
        } else {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step + sideStep;
                    *(u16 *)last = (u16)color;
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws a line that is at least half as steep as it is long, from both ends to the
 *      middle.
 * HOW: Hand-written assembly in the original. Every turn sets two pixels at each end. The error
 *      chooses one of three patterns for the two steps: both to the side, the second one, or the
 *      first one. Up to three pixels are left over and drawn at the end.
 * Entry: the start error, bytes to the side, bytes along the line, the colour, the addresses of
 *      the first and of the last pixel. Two increments, a limit, the number of double steps and
 *      the number of pixels left over stand in globals.
 * Exit: nothing; the pixels are written. */
/* @draft 0x006A3AA1 ff7 func_006A3AA1 */
void func_006A3AA1(int error, int sideStep, int step, int color, int first, int last)
{
    int count;

    count = D_00DA4360;
    *(u16 *)first = (u16)color;
    *(u16 *)last = (u16)color;
    while (count) {
        if (error > 0) {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            error += D_00DA4350;
        } else if (error < D_00DA4358) {
            first += step;
            *(u16 *)first = (u16)color;
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            error += D_00DA4354;
        } else {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            first += step;
            *(u16 *)first = (u16)color;
            last -= step + sideStep;
            *(u16 *)last = (u16)color;
            last -= step;
            *(u16 *)last = (u16)color;
            error += D_00DA4354;
        }
        count--;
    }
    count = D_00DA435C;
    if (count) {
        if (error > 0) {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step + sideStep;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step + sideStep;
                    *(u16 *)last = (u16)color;
                }
            }
        } else if (error < D_00DA4358) {
            first += step;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step + sideStep;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step;
                    *(u16 *)last = (u16)color;
                }
            }
        } else {
            first += step + sideStep;
            *(u16 *)first = (u16)color;
            if (count > 1) {
                first += step;
                *(u16 *)first = (u16)color;
                if (count > 2) {
                    last -= step;
                    if (error > D_00DA4358) {
                        last -= sideStep;
                    }
                    *(u16 *)last = (u16)color;
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets a row or a column of 16 bit pixels.
 * HOW: Hand-written assembly in the original. At least one pixel is set.
 * Entry: number of pixels, bytes from one to the next, the colour, the address of the first.
 * Exit: nothing; the pixels are written. */
/* @draft 0x006A3BB8 ff7 func_006A3BB8 */
void func_006A3BB8(int count, int step, int color, int address)
{
    do {
        *(u16 *)address = (u16)color;
        address += step;
        count--;
    } while (count > 0);
}

/* @draft 0x006A3BD7 ff7 func_006A3BD7 */
void func_006A3BD7(int arg0, int arg1, int arg2, int arg3, int arg4, S_0040AA70_m8 *arg5)
{
    int local_68i;
    int local_64j;
    int local_60j;
    int local_5Cj;
    int local_58h;
    int local_54h;
    int local_50e;
    int local_4Ch;
    int local_48f;
    int local_44c;
    int local_40;
    int local_3Ch;
    int local_38d;
    int local_34b;
    int local_30c;
    int local_2Cf;
    int local_28p;
    int local_24a;
    int local_20a;
    int local_1Ca;
    int local_18n;
    int local_14o;
    int local_10l;
    int local_Ck;
    int local_8i;
    int local_4i;

    if (*(int *)((char *)arg5->f930 + 16)) {
        local_40 = 0x1000;
    } else {
        local_40 = (int)arg5->f7A4;
    }
    local_Ck = arg2 - arg0;
    if (local_Ck < 0) {
        local_1Ca = -1;
        local_48f = -local_Ck;
    } else {
        if (!local_Ck) {
            local_8i = arg3 - arg1;
            if (local_8i < 0) {
                func_006A3BB8(-local_8i, local_40, arg4, func_0067FA10(arg0, arg3, (int)arg5));
            } else {
                func_006A3BB8(local_8i, local_40, arg4, func_0067FA10(arg0, arg1, (int)arg5));
            }
            return;
        }
        local_1Ca = 1;
        local_48f = local_Ck;
    }
    local_8i = arg3 - arg1;
    if (local_8i < 0) {
        local_20a = -1;
        local_4Ch = -local_8i;
    } else {
        local_20a = 1;
        local_4Ch = local_8i;
    }
    if (local_1Ca == local_20a) {
        local_44c = 1;
    } else {
        local_44c = -1;
    }
    if (local_4Ch > local_48f) {
        arg0 ^= arg1;
        arg1 ^= arg0;
        arg0 ^= arg1;
        arg2 ^= arg3;
        arg3 ^= arg2;
        arg2 ^= arg3;
        local_48f ^= local_4Ch;
        local_4Ch ^= local_48f;
        local_48f ^= local_4Ch;
        local_18n = 1;
    } else {
        local_18n = 0;
    }
    if (arg0 > arg2) {
        local_2Cf = arg2;
        local_30c = arg3;
        local_24a = arg0;
        local_3Ch = arg1;
    } else {
        local_2Cf = arg0;
        local_30c = arg1;
        local_24a = arg2;
        local_3Ch = arg3;
    }
    local_28p = local_48f - 1 >> 2;
    local_4i = local_48f - 1 & 3;
    if (!local_18n) {
        local_38d = local_4Ch * 4 - local_48f * 2;
        if (local_38d < 0) {
            local_10l = local_4Ch * 2;
            local_34b = local_10l * 2;
            local_14o = local_34b - local_48f;
            D_00DA4350 = local_34b;
            D_00DA4354 = local_38d;
            D_00DA4358 = local_10l;
            D_00DA435C = local_4i;
            D_00DA4360 = local_28p;
            local_50e = local_40;
            if (local_44c < 0) {
                local_50e = -local_50e;
            }
            func_006A39A0(local_14o, local_50e, 2, arg4, func_0067FA10(local_2Cf, local_30c, (int)arg5), func_0067FA10(local_24a, local_3Ch, (int)arg5));
        } else {
            local_10l = (local_4Ch - local_48f) * 2;
            local_34b = local_10l * 2;
            local_14o = local_34b + local_48f;
            D_00DA4350 = local_34b;
            D_00DA4354 = local_38d;
            D_00DA4358 = local_10l;
            D_00DA435C = local_4i;
            D_00DA4360 = local_28p;
            local_54h = local_40;
            if (local_44c < 0) {
                local_54h = -local_54h;
            }
            func_006A3AA1(local_14o, local_54h, 2, arg4, func_0067FA10(local_2Cf, local_30c, (int)arg5), func_0067FA10(local_24a, local_3Ch, (int)arg5));
        }
    } else {
        local_58h = local_2Cf;
        local_2Cf = local_30c;
        local_30c = local_58h;
        local_58h = local_24a;
        local_24a = local_3Ch;
        local_3Ch = local_58h;
        local_38d = local_4Ch * 4 - local_48f * 2;
        if (local_38d < 0) {
            local_10l = local_4Ch * 2;
            local_34b = local_10l * 2;
            local_14o = local_34b - local_48f;
            D_00DA4350 = local_34b;
            D_00DA4354 = local_38d;
            D_00DA4358 = local_10l;
            D_00DA435C = local_4i;
            D_00DA4360 = local_28p;
            local_60j = 2;
            if (local_44c < 0) {
                local_60j = -local_60j;
            }
            local_5Cj = local_40;
            func_006A39A0(local_14o, local_60j, local_5Cj, arg4, func_0067FA10(local_2Cf, local_30c, (int)arg5), func_0067FA10(local_24a, local_3Ch, (int)arg5));
        } else {
            local_10l = (local_4Ch - local_48f) * 2;
            local_34b = local_10l * 2;
            local_14o = local_34b + local_48f;
            D_00DA4350 = local_34b;
            D_00DA4354 = local_38d;
            D_00DA4358 = local_10l;
            D_00DA435C = local_4i;
            D_00DA4360 = local_28p;
            local_68i = 2;
            if (local_44c < 0) {
                local_68i = -local_68i;
            }
            local_64j = local_40;
            func_006A3AA1(local_14o, local_68i, local_64j, arg4, func_0067FA10(local_2Cf, local_30c, (int)arg5), func_0067FA10(local_24a, local_3Ch, (int)arg5));
        }
    }
}
