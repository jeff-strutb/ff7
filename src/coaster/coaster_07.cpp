#include "game.h"

/* @draft 0x005EF130 ff7 func_005EF130 */
void func_005EF130(void)
{
    int local_4i;

    func_005EF1F1((S_005EF1F1_8 *)D_00C51800, 0);
    D_00C5182C = 0;
    D_00C51838 = 0;
    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00C51840[local_4i] = local_4i + 1;
    }
    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_00C51A00[local_4i].f00 = 0;
        D_00C51A00[local_4i].f04 = local_4i * 56 + (int)D_00C4EA10;
        D_00C4EA40[local_4i].f00 = local_4i * 56 + (int)D_00C519D0;
        D_00C4EA40[local_4i].f04 = 0;
    }
}

/* @draft 0x005EF1F1 ff7 func_005EF1F1 */
void func_005EF1F1(S_005EF1F1_8 *arg0, s16 arg1)
{
    arg0->f16 = 0;
    arg0->f1A = 0;
    arg0->f1E = 0;
    arg0->f04 = 0x1000;
    arg0->f06 = 0;
    arg0->f08 = 0;
    arg0->f0A = 0;
    arg0->f0C = 0x1000;
    arg0->f0E = 0;
    arg0->f10 = 0;
    arg0->f12 = 0;
    arg0->f14 = 0x1000;
    arg0->f24 = (int)D_00C51800;
    arg0->f2A = arg1;
    arg0->f30 = 0;
    arg0->f34 = 0;
}

/* @draft 0x005EF28E ff7 func_005EF28E */
S_005EF28E_m8 *func_005EF28E(s16 arg0, S_005EF28E_m8 *arg1, int arg2, int arg3, int arg4, s16 arg5, s16 arg6, s16 arg7)
{
    s16 local_10i[2];
    s16 local_Cd;
    S_005EF28E_m8 *local_8e;
    s16 local_4i;

    local_4i = func_005EF350();
    local_8e = (S_005EF28E_m8 *)(local_4i * 56 + (int)D_00C4EC40);
    func_005EF39F(local_8e, arg1);
    local_8e->f00 = (S_005EE83F_mC *)D_00C4E7A0[arg0];
    local_8e->f28 = arg0;
    local_8e->f2A = local_4i;
    local_10i[0] = arg5;
    local_10i[1] = arg6;
    local_Cd = arg7;
    func_00662792((S_00662792_8 *)(int)local_10i, (S_00660E0B_8 *)((int)local_8e + 4));
    local_8e->f16 = arg2;
    local_8e->f1A = arg3;
    local_8e->f1E = arg4;
    return local_8e;
}

/* @draft 0x005EF32F ff7 func_005EF32F */
void func_005EF32F(S_005EB53F_m68_D4 *arg0)
{
    func_005EF40E(arg0);
    func_005EF37C(arg0->f2A);
}

/* @draft 0x005EF350 ff7 func_005EF350 */
s16 func_005EF350(void)
{
    s16 local_4i;

    local_4i = D_00C51838;
    D_00C51838 = D_00C51840[D_00C51838];
    return local_4i;
}

/* @draft 0x005EF37C ff7 func_005EF37C */
void func_005EF37C(s16 arg0)
{
    D_00C51840[arg0] = D_00C51838;
    D_00C51838 = arg0;
}

/* @draft 0x005EF39F ff7 func_005EF39F */
void func_005EF39F(S_005EF28E_m8 *arg0, S_005EF28E_m8 *arg1)
{
    s16 local_4i;

    arg0->f24 = arg1;
    local_4i = arg1->f2C + 1;
    arg0->f2C = local_4i;
    arg0->f30 = (S_005EF28E_m8 *)D_00C4EA40[local_4i].f00;
    arg0->f34 = arg0->f30->f34;
    *(int *)((char *)D_00C4EA40[local_4i].f00 + 52) = (int)arg0;
    D_00C4EA40[local_4i].f00 = (int)arg0;
}

/* @draft 0x005EF40E ff7 func_005EF40E */
void func_005EF40E(S_005EB53F_m68_D4 *arg0)
{
    arg0->f30->f34 = arg0->f34;
    arg0->f34->f30 = arg0->f30;
}
