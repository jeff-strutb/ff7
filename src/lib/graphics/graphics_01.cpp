#include "game.h"

/* @draft 0x00682410 ff7 func_00682410 */
void func_00682410(S_004A9F41_m10 *arg0)
{
    func_0065FBC2(280, (int)arg0);
    func_00694048((S_00694048_8 *)((int)arg0 + 20));
    arg0->f108 = 1;
}

/* @draft 0x00682442 ff7 func_00682442 */
S_00428FFC_mC *func_00682442(S_00682442_8 *arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_118m;
    int local_114o[17];
    S_0043033C_m14 *local_D0p;
    S_00428FFC_mC *local_CCd;
    int local_C8m;
    int local_C4o;
    int local_C0l;
    int local_BCp;
    int local_B8j;
    int local_B4k;
    int local_B0h;
    int local_ACl;
    int unused_A8b[38];
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_CCd = 0;
    if (arg0) {
        if (arg0->f00) {
            func_0066014A(0, 0, (int)arg1->f954, (int)arg1->f958, arg1);
            local_8i = 0;
            local_Ck = 0;
            local_10o = 0;
            local_4i = 0x3f800000;
            func_0066022C((int)&local_10o, arg1);
            func_0066011A(1, 1, 1, arg1);
            func_006615E3(arg0->fEC, arg0->fF0);
            arg1->f860 = arg0->f104;
            if (!arg0->fF4 && (!arg0->fF8 && (!arg0->fFC && !arg0->f100))) {
                func_0066014A(arg0->fDC, arg0->fE0, arg0->fE4, arg0->fE8, arg1);
            } else {
                func_0066014A(arg0->fF4, arg0->fF8, arg0->fFC, arg0->f100, arg1);
            }
            func_00665164(arg1);
            func_0066689D(arg1);
            if (func_00660990(0, arg1)) {
                switch (arg0->f00) {
                case 0:
                    break;
                case 1:
                    func_006741A6((int)arg0 + 136, (int *)arg0->f04, arg1);
                    func_0068B135(arg0->f04, arg1);
                    break;
                case 2:
                    local_D0p = (S_0043033C_m14 *)(int)local_114o;
                    func_0068B6D5(15, local_D0p);
                    func_00684603((S_0042F358_m48 *)local_D0p, arg0->f10);
                    func_0067C291((int)arg0 + 136, arg1);
                    local_118m = (S_00428FFC_mC *)*(int *)((char *)arg0->f10 + 4);
                    arg0->f10->f04 = 1e-45f;
                    func_0068376A(arg0->f08, arg0->f0C, (S_0068376A_10 *)((int)arg0 + 20), arg0->f10, arg1);
                    *(int *)((char *)arg0->f10 + 4) = (int)local_118m;
                }
                func_00660965(1, arg1);
                func_006668B4(arg1);
                func_006609BB(arg1);
            }
        }
        func_00673B65((int)&local_C8m);
        local_C8m = arg0->f108;
        local_C4o = arg0->fDC;
        local_C0l = arg0->fE0;
        local_BCp = arg0->fE4;
        if (func_0068E940(local_BCp)) {
        } else {
            local_BCp = func_0068E970(local_BCp);
        }
        local_B8j = arg0->fE8;
        if (func_0068E940(local_B8j)) {
        } else {
            local_B8j = func_0068E970(local_B8j);
        }
        local_B4k = arg0->f10C;
        local_B0h = arg0->f110;
        local_ACl = arg0->fC8;
        local_CCd = func_00673B7B(arg0->fCC, arg0->fD0, 1, (S_006736A0_8 *)(int)&local_C8m, arg0->fD4, arg0->fD8);
    }
    return local_CCd;
}

/* @draft 0x0068280E ff7 func_0068280E */
void func_0068280E(S_0068280E_8 *arg0)
{
    if (arg0) {
        arg0->f00 = 0;
        func_00670996(arg0->f08);
        arg0->f08 = 0;
    }
}

/* @draft 0x0068283B ff7 func_0068283B */
void func_0068283B(int arg0, S_0068280E_8 *arg1)
{
    int local_8a;
    S_0068280E_8 *local_4i;

    local_4i = arg1;
    for (local_8a = 0; local_8a < arg0; local_8a++) {
        func_0068280E(local_4i);
        *(int *)&local_4i += 292;
    }
}

/* @draft 0x0068287F ff7 func_0068287F */
S_0068287F_m8 *func_0068287F(int arg0, S_0068287F_m8 *arg1)
{
    int local_Cb;
    S_0068287F_m8 *local_8;
    S_0068287F_m8 *local_4i;

    local_8 = 0;
    local_4i = arg1;
    for (local_Cb = 0; local_Cb < arg0; local_Cb++) {
        if (!local_4i->f00) {
            local_8 = local_4i;
            func_0065FBC2(292, (int)local_8);
            local_8->f00 = 1;
            local_8->f04 = local_Cb;
            break;
        }
        *(int *)&local_4i += 292;
    }
    return local_8;
}

/* @draft 0x006828F3 ff7 func_006828F3 */
void func_006828F3(int arg0, S_0068280E_8 *arg1)
{
    int local_10i;
    S_00682442_8 *local_Cd;
    S_0068280E_8 *local_8e;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8e = arg1;
    for (local_10i = 0; local_10i < arg0; local_10i++) {
        switch (local_8e->f00) {
        case 0:
            break;
        case 1:
            local_Cd = (S_00682442_8 *)((int)local_8e + 12);
            local_8e->f08 = func_00682442(local_Cd, local_4i);
            if (local_8e->f08) {
                local_8e->f00 = 2;
            } else {
                func_0068280E(local_8e);
            }
            break;
        case 3:
            func_0068280E(local_8e);
        }
        *(int *)&local_8e += 292;
    }
}

/* @draft 0x006829A1 ff7 func_006829A1 */
void func_006829A1(int arg0, int arg1, S_006829A1_m8 *arg2)
{
    int local_10i;
    int local_Cd;
    S_006829A1_m8 *local_8e;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8e = arg2;
    for (local_10i = 0; local_10i < arg1; local_10i++) {
        switch (local_8e->f00) {
        case 0:
            break;
        case 2:
        case 3:
            if (local_8e->fDC == 4) {
                if (arg0) {
                    local_Cd = 0;
                } else {
                    local_Cd = 1;
                }
            } else if (arg0) {
                local_Cd = 1;
            } else {
                local_Cd = 0;
            }
            if (local_Cd) {
                func_0066E00A(local_8e->f08, local_4i);
            }
        }
        *(int *)&local_8e += 292;
    }
}
