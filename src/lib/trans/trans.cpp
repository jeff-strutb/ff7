#include "game.h"

/* WHAT IT DOES: Makes a darker copy of a palette.
 * HOW: Takes every colour apart, multiplies its parts by the factor and packs it again.
 * Without alpha bits in the format, alpha is 255.
 * Entry: the factor, 0 up to but not including 1; bits per pixel; the pixel format.
 * Exit: returns the new palette, or 0 if the factor is out of range or there is no memory. */
/* @implements 0x0069B250 ff7 func_0069B250 */
u16 *func_0069B250(double arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_14i;
    int *local_10e;
    u8 local_Ch[8];
    u32 local_4i;

    local_4i = 1 << arg1;
    if (arg0 >= 0.0 && (arg0 < 1.0 && (local_10e = (int *)func_0065FA29(local_4i, 4, "C:\\lib\\src\\trans\\trans.cpp", 40)) != 0)) {
        for (*(int *)((char *)local_Ch + 4) = 0; *(int *)((char *)local_Ch + 4) < local_4i; (*(int *)((char *)local_Ch + 4))++) {
            local_14i = func_00685BA4(*(int *)((char *)local_Ch + 4), (S_006854F2_1C *)arg2);
            *(int *)local_Ch = local_14i;
            local_Ch[0] = (int)((float)local_Ch[0] * arg0);
            local_Ch[1] = (int)((float)local_Ch[1] * arg0);
            local_Ch[2] = (int)((float)local_Ch[2] * arg0);
            if ((int)arg2->f3C > 0) {
                local_Ch[3] = (int)((float)local_Ch[3] * arg0);
            } else {
                local_Ch[3] = 255;
            }
            local_10e[*(int *)((char *)local_Ch + 4)] = func_0068587C(*(int *)local_Ch, arg2);
        }
        return (u16 *)local_10e;
    }
    return 0;
}

/* @draft 0x0069B383 ff7 func_0069B383 */
u16 *func_0069B383(int arg0, S_00428FFC_mC *arg1)
{
    int local_14i;
    u8 local_10e[8];
    int *local_8e;
    u32 local_4i;

    local_4i = 1 << arg0;
    local_8e = (int *)func_0065FA29(local_4i, 4, "C:\\lib\\src\\trans\\trans.cpp", 91);
    if (local_8e) {
        for (*(int *)((char *)local_10e + 4) = 0; *(int *)((char *)local_10e + 4) < local_4i; (*(int *)((char *)local_10e + 4))++) {
            local_14i = func_00685BA4(*(int *)((char *)local_10e + 4), (S_006854F2_1C *)arg1);
            *(int *)local_10e = local_14i;
            if (local_10e[0] & 0x80) {
                local_10e[0] = 255;
            } else {
                local_10e[0] <<= 1;
            }
            if (local_10e[1] & 0x80) {
                local_10e[1] = 255;
            } else {
                local_10e[1] <<= 1;
            }
            if (local_10e[2] & 0x80) {
                local_10e[2] = 255;
            } else {
                local_10e[2] <<= 1;
            }
            if ((int)arg1->f3C > 0 && local_10e[3] & 0x80) {
                local_10e[3] = 255;
            } else if ((int)arg1->f3C > 0) {
                local_10e[3] <<= 1;
            }
            local_8e[*(int *)((char *)local_10e + 4)] = func_0068587C(*(int *)local_10e, arg1);
        }
        return (u16 *)local_8e;
    }
    return 0;
}

/* @draft 0x0069B4AC ff7 func_0069B4AC */
s16 *func_0069B4AC(int arg0, S_00428FFC_mC *arg1)
{
    int local_14i;
    u8 local_10e[8];
    int *local_8e;
    u32 local_4i;

    local_4i = 1 << arg0;
    local_8e = (int *)func_0065FA29(local_4i, 4, "C:\\lib\\src\\trans\\trans.cpp", 166);
    if (local_8e) {
        for (*(int *)((char *)local_10e + 4) = 0; *(int *)((char *)local_10e + 4) < local_4i; (*(int *)((char *)local_10e + 4))++) {
            local_14i = func_00685BA4(*(int *)((char *)local_10e + 4), (S_006854F2_1C *)arg1);
            *(int *)local_10e = local_14i;
            if (local_10e[0] & 0x80) {
                local_10e[0] = 0;
            } else {
                local_10e[0] <<= 1;
            }
            if (local_10e[1] & 0x80) {
                local_10e[1] = 0;
            } else {
                local_10e[1] <<= 1;
            }
            if (local_10e[2] & 0x80) {
                local_10e[2] = 0;
            } else {
                local_10e[2] <<= 1;
            }
            if ((int)arg1->f3C > 0 && local_10e[3] & 0x80) {
                local_10e[3] = 255;
            } else if ((int)arg1->f3C > 0) {
                local_10e[3] <<= 1;
            }
            local_8e[*(int *)((char *)local_10e + 4)] = func_0068587C(*(int *)local_10e, arg1);
        }
        return (s16 *)local_8e;
    }
    return 0;
}
