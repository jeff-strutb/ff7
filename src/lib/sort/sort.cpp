#include "game.h"

/* @draft 0x006A0850 ff7 func_006A0850 */
S_00428FFC_mC *func_006A0850(int arg0, int arg1)
{
    int local_8a;
    S_006A0850_m4 *local_4i;

    local_4i = (S_006A0850_m4 *)func_0065FA29(1, 32, "C:\\lib\\src\\sort\\sort.cpp", 25);
    if (!local_4i) {
        return 0;
    }
    local_8a = arg0 >> 5;
    if (arg0 % 32) {
        local_8a++;
    }
    local_4i->f04 = func_0065FA29(local_8a, 4, "C:\\lib\\src\\sort\\sort.cpp", 46);
    if (!local_4i->f04) {
        return 0;
    }
    local_4i->f10 = func_0065FA29(arg0, 4, "C:\\lib\\src\\sort\\sort.cpp", 54);
    if (!local_4i->f10) {
        return 0;
    }
    local_4i->f14 = (int *)func_0065FA29(arg0, 4, "C:\\lib\\src\\sort\\sort.cpp", 62);
    if (!local_4i->f14) {
        return 0;
    }
    for (local_8a = 0; local_8a < arg0; local_8a++) {
        local_4i->f14[local_8a] = 0;
    }
    local_4i->f18 = func_0065FA29(arg1, 12, "C:\\lib\\src\\sort\\sort.cpp", 76);
    if (!local_4i->f18) {
        return 0;
    }
    local_4i->f1C = local_4i->f18;
    local_4i->f00 = arg0;
    local_4i->f0C = arg1;
    local_4i->f08 = 0;
    return (S_00428FFC_mC *)local_4i;
}

/* @draft 0x006A099E ff7 func_006A099E */
int func_006A099E(S_00428FFC_mC *arg0)
{
    if (arg0) {
        if (*(int *)((char *)arg0 + 24)) {
            func_0065F610(*(int *)((char *)arg0 + 24), "C:\\lib\\src\\sort\\sort.cpp", 115);
        }
        if (*(int *)((char *)arg0 + 20)) {
            func_0065F610(*(int *)((char *)arg0 + 20), "C:\\lib\\src\\sort\\sort.cpp", 120);
        }
        if (*(int *)((char *)arg0 + 16)) {
            func_0065F610(*(int *)((char *)arg0 + 16), "C:\\lib\\src\\sort\\sort.cpp", 125);
        }
        if (*(int *)((char *)arg0 + 4)) {
            func_0065F610(*(int *)((char *)arg0 + 4), "C:\\lib\\src\\sort\\sort.cpp", 130);
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\sort\\sort.cpp", 133);
        return 0;
    }
    return 1;
}

/* @draft 0x006A0A4B ff7 func_006A0A4B */
int func_006A0A4B(S_006A0A4B_8 *arg0)
{
    int local_8a;
    int local_4i;

    if (arg0) {
        arg0->f1C = arg0->f18;
        for (local_8a = 0; local_8a < arg0->f00; local_8a++) {
            arg0->f14[local_8a] = 0;
        }
        local_4i = arg0->f00 >> 5;
        if (arg0->f00 % 32) {
            local_4i++;
        }
        for (local_8a = 0; local_8a < local_4i; local_8a++) {
            arg0->f04[local_8a] = 0;
        }
        arg0->f08 = 0;
        return 0;
    }
    return 1;
}

/* @draft 0x006A0B01 ff7 func_006A0B01 */
int func_006A0B01(S_006A0B01_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    S_006A0B01_8_1C *local_8f;
    S_006A0B01_8_1C *local_4i;

    if (arg0->f08 < arg0->f0C) {
        arg0->f1C->f04 = arg1;
        arg0->f1C->f08 = arg3;
        arg0->f1C->f00 = 0;
        local_10d = arg2 >> 5;
        local_14i = arg2 - local_10d * 32;
        local_Cf = arg0->f04[local_10d];
        if (!(local_Cf >> local_14i & 1)) {
            arg0->f04[local_10d] = local_Cf | 1 << local_14i;
            arg0->f10[arg2] = (int)arg0->f1C;
            arg0->f14[arg2] = (int)arg0->f1C;
            *(int *)arg0->f14[arg2] = 0;
        } else {
            local_4i = (S_006A0B01_8_1C *)arg0->f10[arg2];
            local_8f = (S_006A0B01_8_1C *)arg0->f10[arg2];
            while (local_8f && (local_8f->f04 < arg1 && (int)local_4i != arg0->f14[arg2])) {
                local_4i = local_8f;
                local_8f = local_8f->f00;
            }
            if ((int)local_8f == (int)local_4i) {
                arg0->f1C->f00 = (S_006A0B01_8_1C *)arg0->f10[arg2];
                arg0->f10[arg2] = (int)arg0->f1C;
            } else if ((int)local_4i == arg0->f14[arg2]) {
                *(int *)arg0->f14[arg2] = (int)arg0->f1C;
                arg0->f14[arg2] = (int)arg0->f1C;
            } else {
                local_4i->f00 = arg0->f1C;
                arg0->f1C->f00 = local_8f;
            }
        }
        arg0->f1C++;
        arg0->f08++;
        return 0;
    }
    return 1;
}

/* @draft 0x006A0CC2 ff7 func_006A0CC2 */
void func_006A0CC2(void)
{
}

/* @draft 0x006A0CC7 ff7 func_006A0CC7 */
void func_006A0CC7(S_006A0A4B_8 *arg0, int arg1)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    S_006A0CC7_m8 *local_8g;
    S_006A0CC7_m8 *local_4i;

    local_18g = 0;
    for (local_Ch = 0; local_Ch < arg0->f00; local_Ch++) {
        local_18g = 0;
        local_1Cl = local_Ch >> 5;
        local_20k = local_Ch - local_1Cl * 32;
        local_14e = arg0->f04[local_1Cl];
        if (local_14e >> local_20k & 1) {
            local_8g = (S_006A0CC7_m8 *)arg0->f10[local_Ch];
            do {
                ((int (*)(int, int))arg1)(local_8g->f08, local_10c);
                local_4i = local_8g;
                local_8g = local_8g->f00;
            } while ((int)local_4i != arg0->f14[local_Ch]);
        }
    }
}
