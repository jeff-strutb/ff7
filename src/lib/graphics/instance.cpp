#include "game.h"

/* @draft 0x0068DEA0 ff7 func_0068DEA0 */
void func_0068DEA0(S_0068DEA0_8 *arg0)
{
    func_0065FBC2(24, (int)arg0);
    arg0->f08 = 2;
}

/* @draft 0x0068DEBD ff7 func_0068DEBD */
void func_0068DEBD(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_006A0D80((S_006A118A_C *)*(int *)((char *)arg0 + 4));
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\instance.cpp", 21);
    }
}

/* @draft 0x0068DEEA ff7 func_0068DEEA */
S_00428FFC_mC *func_0068DEEA(int arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 8, "C:\\lib\\src\\graphics\\instance.cpp", 29);
    if (local_4i) {
        local_4i->f00 = 1e-45f;
        *(int *)((char *)local_4i + 4) = (int)func_006A0F70(144, arg0 * 144, 0);
    }
    return local_4i;
}

/* @draft 0x0068DF39 ff7 func_0068DF39 */
void func_0068DF39(S_0068DF39_8 *arg0)
{
    if (arg0) {
        arg0->f00++;
        func_006A0FC6(arg0->f04);
    }
}

/* @draft 0x0068DF60 ff7 func_0068DF60 */
S_00428FFC_mC *func_0068DF60(S_0068DF60_8 *arg0, S_0068DF60_C *arg1)
{
    S_00428FFC_mC *local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0) {
        if (arg0->f0C < arg1->f00) {
            arg0->f00 = 1;
            arg0->f10 = 0;
            arg0->f04 = 0;
            arg0->f0C = arg1->f00;
        }
        local_8a = func_006A1035(arg1->f04);
        local_4i = local_8a;
        if (local_4i) {
            local_4i->f08 = 0.0f;
            if (arg0->f10) {
                *(int *)local_4i = (int)arg0->f10;
                arg0->f10 = local_4i;
            } else {
                local_4i->f00 = 0.0f;
                arg0->f10 = local_4i;
            }
            arg0->f04++;
        }
    }
    return local_4i;
}

/* @draft 0x0068E01B ff7 func_0068E01B */
void func_0068E01B(S_0068E01B_8 *arg0, S_0068E01B_C *arg1)
{
    S_00428FFC_mC *local_4i;

    if (arg0 && arg1) {
        arg0->f00 = 0;
        arg0->f0C = 0;
        local_4i = arg0->f10;
        func_006A118A(local_4i, arg1->f04);
    }
}
