#include "game.h"

/* @draft 0x006A5720 ff7 func_006A5720 */
void func_006A5720(int arg0)
{
    func_0065FBC2(0x12f4, arg0);
}

/* @draft 0x006A5736 ff7 func_006A5736 */
void func_006A5736(S_006A5736_8 *arg0, S_0040AA70_m8 *arg1)
{
    arg0->f04 = (float)(int)arg1->f848;
    arg0->f08 = (float)(int)arg1->f858 + 1.0f;
    arg0->f0C = (float)(int)arg1->f84C;
    arg0->f10 = (float)(int)arg1->f85C + 1.0f;
    arg0->f14 = arg1->f9A0;
    arg0->f18 = arg1->f9A4 - 5.0f;
}

/* @draft 0x006A57A7 ff7 func_006A57A7 */
int func_006A57A7(int arg0, S_006AEDD1_10 *arg1, S_006A5CE6_1C *arg2)
{
    int local_4i;

    local_4i = arg1->f20;
    if (local_4i) {
    } else {
        switch (arg0) {
        case 0:
            if (arg1->f00 >= *(float *)((char *)arg2 + arg0 * 4 + 4)) {
                local_4i = 1;
            }
            break;
        case 1:
            if (arg1->f00 <= *(float *)((char *)arg2 + arg0 * 4 + 4)) {
                local_4i = 1;
            }
            break;
        case 2:
            if (arg1->f04 >= *(float *)((char *)arg2 + arg0 * 4 + 4)) {
                local_4i = 1;
            }
            break;
        case 3:
            if (arg1->f04 <= *(float *)((char *)arg2 + arg0 * 4 + 4)) {
                local_4i = 1;
            }
            break;
        case 4:
            if (arg1->f1C >= *(float *)((char *)arg2 + arg0 * 4 + 4)) {
                local_4i = 1;
            }
            break;
        case 5:
            if (arg1->f1C <= *(float *)((char *)arg2 + arg0 * 4 + 4)) {
                local_4i = 1;
            }
        }
    }
    return local_4i;
}

/* @draft 0x006A58B9 ff7 func_006A58B9 */
void func_006A58B9(int arg0, S_006AEDD1_10 *arg1, S_006AEDD1_10 *arg2, S_006AEDD1_10 *arg3, S_006A5CE6_1C *arg4)
{
    float local_2C;
    float local_28h;
    float local_24f;
    S_006AEDD1_10_38 *local_20g;
    float local_1Ch;
    S_006AEDD1_10_38 *local_18b;
    float local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    float local_4i;

    switch (arg0) {
    case 0:
    case 1:
        local_8h = arg2->f00 - arg1->f00;
        local_4i = arg2->f04 - arg1->f04;
        *(int *)arg3 = *(int *)((char *)arg4 + arg0 * 4 + 4);
        if (local_8h == 0.0f) {
            arg3->f04 = arg1->f04;
        } else {
            arg3->f04 = (arg3->f00 - arg1->f00) * local_4i / local_8h + arg1->f04;
        }
        break;
    case 2:
    case 3:
        local_8h = arg2->f00 - arg1->f00;
        local_4i = arg2->f04 - arg1->f04;
        *(int *)((char *)arg3 + 4) = *(int *)((char *)arg4 + arg0 * 4 + 4);
        if (local_4i == 0.0f) {
            arg3->f00 = arg1->f00;
        } else {
            arg3->f00 = (arg3->f04 - arg1->f04) * local_8h / local_4i + arg1->f00;
        }
        break;
    case 4:
    case 5:
        local_18b = arg1->f38;
        if (local_18b) {
            *(int *)&local_1Ch = local_18b->f18;
            *(int *)&local_Cj = local_18b->f1C;
        } else {
            local_1Ch = arg1->f40;
            local_Cj = arg1->f44;
        }
        local_20g = arg2->f38;
        if (local_20g) {
            *(int *)&local_24f = local_20g->f18;
            *(int *)&local_10a = local_20g->f1C;
        } else {
            local_24f = arg2->f40;
            local_10a = arg2->f44;
        }
        local_14p = arg2->f1C - arg1->f1C;
        *(int *)((char *)arg3 + 28) = *(int *)((char *)arg4 + arg0 * 4 + 4);
        if (local_14p == 0.0f) {
            arg3->f14 = arg1->f14;
            arg3->f18 = arg1->f18;
            arg3->f40 = local_1Ch;
            arg3->f44 = local_Cj;
            arg3->f48 = arg1->f48;
            arg3->f4C = arg1->f4C;
            arg3->f50 = arg1->f50;
            arg3->f54 = arg1->f54;
        } else {
            local_8h = arg2->f14 - arg1->f14;
            local_4i = arg2->f18 - arg1->f18;
            local_28h = arg3->f1C - arg1->f1C;
            local_2C = local_28h / local_14p;
            arg3->f14 = local_8h * local_2C + arg1->f14;
            arg3->f18 = local_4i * local_2C + arg1->f18;
            arg3->f40 = (local_24f - local_1Ch) * local_2C + local_1Ch;
            arg3->f44 = (local_10a - local_Cj) * local_2C + local_Cj;
            arg3->f48 = (arg2->f48 - arg1->f48) * local_2C + arg1->f48;
            arg3->f4C = (arg2->f4C - arg1->f4C) * local_2C + arg1->f4C;
            arg3->f50 = (arg2->f50 - arg1->f50) * local_2C + arg1->f50;
            arg3->f54 = arg1->f54;
        }
    }
}

/* WHAT IT DOES: clips one edge of a polygon against one side of the view volume.
 * HOW: func_006A57A7 tells for both ends whether they are inside. An end that is inside is taken
 *      as it is. Where the edge crosses the side, func_006A58B9 makes a new corner in the buffer
 *      at +236, which has 8 places of 96 bytes for each side.
 * Entry: arg0 the side, arg1 the number of corners so far, arg2 their list, arg3 and arg4 the ends
 *      of the edge, arg5 the record of the clipper.
 * Exit: the new number of corners. */
/* @implements 0x006A5B98 ff7 func_006A5B98 */
int func_006A5B98(int arg0, int arg1, int *arg2, S_006AEDD1_10 *arg3, S_006AEDD1_10 *arg4, S_006A5CE6_1C *arg5)
{
    S_006AEDD1_10 *local_4i;

    if (func_006A57A7(arg0, arg3, arg5)) {
        if (func_006A57A7(arg0, arg4, arg5)) {
            arg2[arg1] = (int)arg4;
            arg1++;
        } else {
            local_4i = (S_006AEDD1_10 *)&((char (*)[8][96])((char *)arg5 + 236))[arg0][arg1];
            arg2[arg1] = (int)local_4i;
            local_4i->f20 = 0;
            local_4i->f3C = 0;
            func_006A58B9(arg0, arg3, arg4, local_4i, arg5);
            arg1++;
        }
    } else {
        if (func_006A57A7(arg0, arg4, arg5)) {
            local_4i = (S_006AEDD1_10 *)&((char (*)[8][96])((char *)arg5 + 236))[arg0][arg1];
            arg2[arg1] = (int)local_4i;
            local_4i->f20 = 0;
            local_4i->f3C = 0;
            func_006A58B9(arg0, arg3, arg4, local_4i, arg5);
            arg1++;
            arg2[arg1] = (int)arg4;
            arg1++;
        }
    }
    return arg1;
}

/* @draft 0x006A5CE6 ff7 func_006A5CE6 */
void func_006A5CE6(int arg0, S_006AEDD1_10 *arg1, S_006AEDD1_10 *arg2, S_006AEDD1_10 *arg3, int arg4, S_006A5CE6_1C *arg5)
{
    int local_1Ck;
    int local_18f;
    int *local_14d;
    int *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    arg5->f00 = arg4;
    arg5->f1C = arg1;
    arg5->f20 = arg2;
    arg5->f24 = arg3;
    arg5->f12EC = 0;
    local_18f = 3;
    local_14d = (int *)((int)arg5 + 28);
    local_10c = local_14d;
    local_1Ck = 1;
    for (local_8g = 0; local_8g <= arg4; local_8g++) {
        if (arg0 & local_1Ck) {
            local_4i = local_18f;
            local_18f = 0;
            local_10c = (int *)((int)arg5 + local_8g * 32 + 44);
            for (local_Ch = 0; local_Ch < local_4i - 1; local_Ch++) {
                local_18f = func_006A5B98(local_8g, local_18f, local_10c, (S_006AEDD1_10 *)local_14d[local_Ch], (S_006AEDD1_10 *)local_14d[local_Ch + 1], arg5);
            }
            local_18f = func_006A5B98(local_8g, local_18f, local_10c, (S_006AEDD1_10 *)local_14d[local_4i - 1], (S_006AEDD1_10 *)*local_14d, arg5);
            local_14d = local_10c;
            if (local_18f <= 0) {
                break;
            }
        }
        local_1Ck *= 2;
    }
    arg5->f12EC = local_18f;
    arg5->f12F0 = local_10c;
}

/* @draft 0x006A5E34 ff7 func_006A5E34 */
void func_006A5E34(S_006AEDD1_10 *arg0, S_006AEDD1_10 *arg1, S_006AEDD1_10 *arg2, int arg3, S_006A5CE6_1C *arg4, int *arg5)
{
    int local_1Ck;
    int *local_18f;
    S_006AEC3D_C *local_14d;
    int *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_14d = (S_006AEC3D_C *)arg5[99];
    arg4->f00 = arg3;
    arg4->f1C = arg0;
    arg4->f20 = arg1;
    arg4->f24 = arg2;
    arg4->f12EC = 0;
    func_0066C948(local_14d->f2C, (int)arg0->f38, (int)arg0 + 20);
    func_0066C948(local_14d->f2C, (int)arg1->f38, (int)arg1 + 20);
    func_0066C948(local_14d->f2C, (int)arg2->f38, (int)arg2 + 20);
    local_1Ck = 3;
    local_18f = (int *)((int)arg4 + 28);
    local_10c = local_18f;
    for (local_8g = 4; local_8g <= arg3; local_8g++) {
        local_4i = local_1Ck;
        local_1Ck = 0;
        local_10c = (int *)((int)arg4 + local_8g * 32 + 44);
        for (local_Ch = 0; local_Ch < local_4i - 1; local_Ch++) {
            local_1Ck = func_006A5B98(local_8g, local_1Ck, local_10c, (S_006AEDD1_10 *)local_18f[local_Ch], (S_006AEDD1_10 *)local_18f[local_Ch + 1], arg4);
        }
        local_1Ck = func_006A5B98(local_8g, local_1Ck, local_10c, (S_006AEDD1_10 *)local_18f[local_4i - 1], (S_006AEDD1_10 *)*local_18f, arg4);
        local_18f = local_10c;
        if (local_1Ck <= 0) {
            break;
        }
    }
    arg4->f12EC = local_1Ck;
    arg4->f12F0 = local_10c;
}
