#include "game.h"

/* @draft 0x006A0D80 ff7 func_006A0D80 */
void func_006A0D80(S_006A118A_C *arg0)
{
    if (arg0) {
        func_006A0D80(arg0->f00);
        func_0065F610((int)arg0->f30, "C:\\lib\\src\\mem\\heap.cpp", 17);
        func_0065F610(arg0->f14, "C:\\lib\\src\\mem\\heap.cpp", 18);
        func_0065F610((int)arg0, "C:\\lib\\src\\mem\\heap.cpp", 19);
    }
}

/* @draft 0x006A0DD8 ff7 func_006A0DD8 */
S_00428FFC_mC *func_006A0DD8(int arg0, int arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3, S_00428FFC_mC *arg4)
{
    S_00428FFC_mC *local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0 > 0 && arg1 > 0) {
        local_4i = func_0065FA29(1, 60, "C:\\lib\\src\\mem\\heap.cpp", 30);
        if (local_4i) {
            *(int *)((char *)local_4i + 4) = (int)arg2;
            local_4i->f34 = arg3;
            local_4i->f38 = arg4;
            local_4i->f08 = 0.0f;
            *(int *)((char *)local_4i + 12) = arg1;
            *(int *)((char *)local_4i + 20) = (int)func_0065FA29(arg1 + 32, 1, "C:\\lib\\src\\mem\\heap.cpp", 40);
            if (*(int *)((char *)local_4i + 20)) {
                local_8a = (S_00428FFC_mC *)*(int *)((char *)local_4i + 20);
                *(int *)((char *)local_4i + 16) = (int)local_8a + 31 & ~0x1f;
                *(int *)((char *)local_4i + 24) = arg0;
                local_4i->f20 = (S_00428FFC_mC *)(arg1 / arg0);
                local_4i->f24 = local_4i->f10;
                if ((int)local_4i->f20 <= 256) {
                    local_4i->f28 = 0.0f;
                    local_4i->f30 = func_0065FA29((int)local_4i->f20, 1, "C:\\lib\\src\\mem\\heap.cpp", 59);
                } else if ((int)local_4i->f20 <= 0x10000) {
                    local_4i->f28 = 1e-45f;
                    local_4i->f30 = func_0065FA29((int)local_4i->f20, 2, "C:\\lib\\src\\mem\\heap.cpp", 66);
                } else {
                    local_4i->f28 = 3e-45f;
                    local_4i->f30 = func_0065FA29((int)local_4i->f20, 4, "C:\\lib\\src\\mem\\heap.cpp", 71);
                }
                if (arg4) {
                    ((int (*)(int, int))(int)arg4)((int)arg3, (int)local_4i);
                }
            } else {
                func_006A0D80((S_006A118A_C *)local_4i);
                local_4i = 0;
            }
        }
    }
    return local_4i;
}

/* @draft 0x006A0F70 ff7 func_006A0F70 */
S_00428FFC_mC *func_006A0F70(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    return func_006A0DD8(arg0, arg1, arg2, local_4i, 0);
}

/* @draft 0x006A0F99 ff7 func_006A0F99 */
S_00428FFC_mC *func_006A0F99(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    return func_006A0DD8(arg1, arg0 * arg1, arg2, local_4i, 0);
}

/* @draft 0x006A0FC6 ff7 func_006A0FC6 */
void func_006A0FC6(S_006A118A_C *arg0)
{
    if (arg0) {
        arg0->f1C = 0;
        arg0->f24 = arg0->f10;
        arg0->f2C = 0;
        if (arg0->f00) {
            func_006A0FC6(arg0->f00);
        }
    }
}

/* @draft 0x006A1007 ff7 func_006A1007 */
void func_006A1007(S_006A118A_C *arg0)
{
    if (arg0) {
        func_006A0D80(arg0->f00);
        arg0->f00 = 0;
        func_006A0FC6(arg0);
    }
}

/* @draft 0x006A1035 ff7 func_006A1035 */
S_00428FFC_mC *func_006A1035(S_006A118A_C *arg0)
{
    S_00428FFC_mC *local_10i;
    S_00428FFC_mC *local_Cd;
    int local_8e;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0) {
        if (arg0->f2C > 0) {
            arg0->f2C--;
            switch (arg0->f28) {
            case 0:
                local_8e = *(u8 *)((char *)arg0->f30 + arg0->f2C);
                break;
            case 1:
                local_8e = *(u16 *)((char *)arg0->f30 + arg0->f2C * 2);
                break;
            case 2:
                local_8e = arg0->f30[arg0->f2C];
            }
            local_4i = (S_00428FFC_mC *)((int)arg0->f10 + arg0->f18 * local_8e);
        } else if (arg0->f1C < arg0->f20) {
            local_4i = arg0->f24;
            *(int *)((char *)arg0 + 36) += arg0->f18;
            arg0->f1C++;
        } else if (arg0->f00) {
            local_Cd = func_006A1035(arg0->f00);
            local_4i = local_Cd;
        } else {
            arg0->f00 = (S_006A118A_C *)func_006A0DD8(arg0->f18, arg0->f0C, (S_00428FFC_mC *)(arg0->f04 + 1), arg0->f34, arg0->f38);
            local_10i = func_006A1035(arg0->f00);
            local_4i = local_10i;
        }
    }
    return local_4i;
}

/* @draft 0x006A118A ff7 func_006A118A */
int func_006A118A(S_00428FFC_mC *arg0, S_006A118A_C *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = 0;
    if (arg1) {
        local_8e = (int)arg0 - (int)arg1->f10;
        if (local_8e >= 0 && local_8e < arg1->f0C) {
            local_Cd = (int)arg0 - (int)arg1->f24;
            if (local_8e + arg1->f18 == local_Cd) {
                *(int *)((char *)arg1 + 36) -= arg1->f18;
            } else {
                local_10i = local_8e / arg1->f18;
                switch (arg1->f28) {
                case 0:
                    *(u8 *)((char *)arg1->f30 + arg1->f2C) = local_10i;
                    break;
                case 1:
                    *(s16 *)((char *)arg1->f30 + arg1->f2C * 2) = local_10i;
                    break;
                case 2:
                    arg1->f30[arg1->f2C] = local_10i;
                }
                arg1->f2C++;
            }
            local_4i = 1;
        } else {
            return func_006A118A(arg0, arg1->f00);
        }
    }
    return local_4i;
}

/* @draft 0x006A128D ff7 func_006A128D */
S_00428FFC_mC *func_006A128D(int arg0, S_006A118A_C *arg1)
{
    S_00428FFC_mC *local_Cb;
    S_00428FFC_mC *local_8;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg1) {
        if (arg1->f1C + arg0 <= arg1->f20) {
            local_4i = arg1->f24;
            *(int *)((char *)arg1 + 36) += arg0 * arg1->f18;
            arg1->f1C += arg0;
        } else if (arg1->f00) {
            local_8 = func_006A128D(arg0, arg1->f00);
            local_4i = local_8;
        } else {
            if (arg0 > arg1->f20) {
                arg1->f00 = (S_006A118A_C *)func_006A0DD8(arg1->f18, arg0 * arg1->f18, (S_00428FFC_mC *)(arg1->f04 + 1), arg1->f34, arg1->f38);
            } else {
                arg1->f00 = (S_006A118A_C *)func_006A0DD8(arg1->f18, arg1->f0C, (S_00428FFC_mC *)(arg1->f04 + 1), arg1->f34, arg1->f38);
            }
            local_Cb = func_006A128D(arg0, arg1->f00);
            local_4i = local_Cb;
        }
    }
    return local_4i;
}
