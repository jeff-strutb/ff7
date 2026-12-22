#include "game.h"

/* @draft 0x0072B3E0 ff7 func_0072B3E0 */
int func_0072B3E0(int arg0, int arg1, int arg2)
{
    S_0072B3E0_mC *local_Cb;
    int local_8;
    S_0072B3E0_m4 *local_4i;

    local_4i = (S_0072B3E0_m4 *)func_00660AC0(0);
    func_00662E1F(255, 255, 255);
    local_4i->f00 = arg0;
    local_8 = D_00DCC2F0;
    for (local_Cb = (S_0072B3E0_mC *)D_00DC9CF0; local_8--; local_Cb++) {
        local_4i->f04 = local_Cb->f42;
        local_4i->f08 = local_Cb->f44;
        local_4i->f0C = local_Cb->f48;
        if (!local_Cb->f40) {
            *(Block64 *)((char *)local_4i + 0x550) = *(Block64 *)local_Cb;
        } else if (local_Cb->f40 == 1) {
            local_4i->f580 = local_Cb->f30;
            local_4i->f584 = local_Cb->f34;
            local_4i->f588 = local_Cb->f38;
        }
        func_0072B4F2(local_4i);
    }
    ((Object *)D_00917950->f00)->func_00728F7B();
    D_00DCC2F0 = 0;
    return arg2;
}

/* @draft 0x0072B4F2 ff7 func_0072B4F2 */
void func_0072B4F2(S_0072B3E0_m4 *arg0)
{
    ((Object *)D_00917950->f00)->func_00728319((int)arg0 + 0x550, arg0->f04, arg0->f08, arg0->f0C);
}
