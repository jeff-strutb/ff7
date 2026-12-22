#include "game.h"

/* @draft 0x005D35C0 ff7 func_005D35C0 */
S_00428FFC_mC *func_005D35C0(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_C8o;
    S_00673C7E_8 *local_C4o;
    int local_C0m[17];
    S_00428FFC_mC *local_7Cb;
    S_005DFD30_8 *local_78m;
    int local_74l[29];

    local_7Cb = 0;
    if (arg2) {
        local_78m = (S_005DFD30_8 *)(int)local_C0m;
        local_C4o = (S_00673C7E_8 *)(int)local_74l;
        func_005DFD30(local_78m);
        func_00673C7E(local_C4o);
        func_00429982(arg0, 4, local_78m, local_C4o);
        local_78m->f24 = 1;
        func_00673D79(arg1, local_C4o);
        local_C4o->f00 |= 0x100000;
        local_C4o->f00 |= 0x2000;
        local_C4o->f00 |= 0x4000;
        local_C4o->f00 |= 0x800;
        local_C4o->f00 |= 0x2000000;
        if (local_78m->f28 || !local_78m->f2C) {
            local_7Cb = func_005E3870(local_78m, local_C4o, arg2);
        }
        if (local_78m->f2C) {
            local_C8o = func_005E0F30(1, (S_0067D642_8 *)((int)local_C4o + 64), arg2);
            if (local_C8o) {
                func_005E0170((int *)local_7Cb);
                local_7Cb = func_005E140A(1, 0, local_C8o, local_78m, local_C4o, arg2);
                func_005E0E5D(0, local_C8o);
            }
        }
    }
    return local_7Cb;
}

/* @draft 0x005D3747 ff7 func_005D3747 */
void func_005D3747(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3)
{
    int local_64j;
    int local_60h[17];
    S_005D3747_m1C *local_1Cj;
    int local_18e;
    S_00428FFC_mC *local_14b;
    S_005D3747_m10 *local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = 3;
    local_8h = 0;
    local_4i = 0;
    if (arg3) {
        local_14b = (S_00428FFC_mC *)*(int *)((char *)arg3 + 4);
        if (local_14b) {
            local_1Cj = (S_005D3747_m1C *)(int)local_60h;
            func_0068B6D5(0, (S_0043033C_m14 *)local_1Cj);
            local_64j = func_00660ADA();
            local_1Cj->f08 = local_64j;
            local_18e = func_004292B3(arg0);
            *(u8 *)((char *)local_1Cj + 11) = local_18e;
            local_1Cj->f00 = 9;
            func_00684603((S_0042F358_m48 *)local_1Cj, local_14b);
            local_10 = (S_005D3747_m10 *)((int)arg3 + 32);
            local_10->f6C = local_Ci * 0x1aec + (int)&D_00BD2828[0].fBAC;
            local_10->f70 = local_Ci * 0x1aec + (int)D_00BD366C;
            func_0067C291(arg1, func_00675C8B());
            if (func_0066BE2F()) {
                func_005E0CAC(local_8h, local_4i, arg2, arg3);
            }
        }
    }
}
