#include "game.h"

/* @draft 0x006B7120 ff7 func_006B7120 */
void func_006B7120(void)
{
    int local_78e[28];
    int local_8;
    S_0040AA70_m8 *local_4i;

    func_006B7628(0);
    local_4i = func_00675C8B();
    func_00673D06(4, (S_00673C7E_8 *)(int)local_78e);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_78e);
    D_00DB25D8 = func_00670A6F(1, 10, (S_00673C7E_8 *)(int)local_78e, 0, local_4i->f910);
    func_00673D06(0, (S_00673C7E_8 *)(int)local_78e);
    D_00DB25DC = func_00670A6F(1, 10, (S_00673C7E_8 *)(int)local_78e, 0, local_4i->f910);
    func_00673D06(1, (S_00673C7E_8 *)(int)local_78e);
    D_00DB25E0 = func_00670A6F(1, 10, (S_00673C7E_8 *)(int)local_78e, 0, local_4i->f910);
    func_00673D06(1, (S_00673C7E_8 *)(int)local_78e);
    D_00DB25E4 = func_00670A6F(1, 8, (S_00673C7E_8 *)(int)local_78e, 0, local_4i->f910);
    func_00673D06(0, (S_00673C7E_8 *)(int)local_78e);
    local_8 |= 0x4000;
    D_00DB25E8 = func_00670A6F(1, 8, (S_00673C7E_8 *)(int)local_78e, 0, local_4i->f910);
    local_8 &= ~0x4000;
    func_00673D06(1, (S_00673C7E_8 *)(int)local_78e);
    D_00DB25EC = func_00670A6F(1, 8, (S_00673C7E_8 *)(int)local_78e, 0, local_4i->f910);
    func_00673D06(0, (S_00673C7E_8 *)(int)local_78e);
    local_8 |= 0x4000;
    D_00DB25F0 = func_00670A6F(0, 8, (S_00673C7E_8 *)(int)local_78e, 0, local_4i->f910);
}

/* @draft 0x006B72AE ff7 func_006B72AE */
void func_006B72AE(void)
{
    int local_4i;

    if (func_00404D80() == 2) {
        func_00670996(D_00DB25F4);
        func_00670996(D_00DB25F8);
        func_00670996(D_00DB25B0);
        func_00670996(D_00DB25B4);
        func_00670996(D_00DB25B8);
        func_00670996(D_00DB25BC);
        func_00670996(D_00DB25C4);
        func_00670996(D_00DB25C8);
        func_00670996(D_00DB25CC);
        func_00670996(D_00DB25D0);
        func_00670996(D_00DB25D4);
    } else {
        func_00670996(D_00DB2630);
        func_00670996(D_00DB2634);
        func_00670996(D_00DB2638);
        func_00670996(D_00DB263C);
    }
    for (local_4i = 0; local_4i < 3; local_4i++) {
        func_00670996((S_00428FFC_mC *)D_00DB25FC[local_4i]);
    }
    for (local_4i = 0; local_4i < 9; local_4i++) {
        func_00670996((S_00428FFC_mC *)D_00DB2608[local_4i]);
    }
    func_00670996(D_00DB25C0);
    func_00670996(D_00DB25D8);
    func_00670996(D_00DB25DC);
    func_00670996(D_00DB25E0);
    func_00670996(D_00DB25E4);
    func_00670996(D_00DB25E8);
    func_00670996(D_00DB25EC);
    func_00670996(D_00DB25F0);
}

/* @draft 0x006B7471 ff7 func_006B7471 */
void func_006B7471(void)
{
    int local_4i;

    if (func_00404D80() == 2) {
        func_00670A45((int *)&D_00DB25F4);
        func_00670A45((int *)&D_00DB25F8);
        func_00670A45((int *)&D_00DB25B0);
        func_00670A45((int *)&D_00DB25B4);
        func_00670A45((int *)&D_00DB25B8);
        func_00670A45((int *)&D_00DB25BC);
        func_00670A45((int *)&D_00DB25C4);
        func_00670A45((int *)&D_00DB25C8);
        func_00670A45((int *)&D_00DB25CC);
        func_00670A45((int *)&D_00DB25D0);
        func_00670A45((int *)&D_00DB25D4);
    } else {
        func_00670A45((int *)&D_00DB2630);
        func_00670A45((int *)&D_00DB2634);
        func_00670A45((int *)&D_00DB2638);
        func_00670A45((int *)&D_00DB263C);
    }
    func_00670A45((int *)&D_00DB25C0);
    func_00670A45((int *)&D_00DB25D8);
    func_00670A45((int *)&D_00DB25DC);
    func_00670A45((int *)&D_00DB25E0);
    func_00670A45((int *)&D_00DB25E4);
    func_00670A45((int *)&D_00DB25E8);
    func_00670A45((int *)&D_00DB25EC);
    func_00670A45((int *)&D_00DB25F0);
    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00DB25FC[local_4i]) {
            func_00670A45((int *)((int)&D_00DB25FC[0] + local_4i * 4));
        }
    }
    for (local_4i = 0; local_4i < 9; local_4i++) {
        if (D_00DB2608[local_4i]) {
            func_00670A45((int *)((int)&D_00DB2608[0] + local_4i * 4));
        }
    }
}

/* @draft 0x006B7628 ff7 func_006B7628 */
void func_006B7628(int arg0)
{
    int local_84i;
    int local_80g[9];
    int local_5Ck;
    int unused_58a[7];
    int local_3Cg;
    int local_38d;
    int local_34b;
    int local_30c;
    int unused_2Cn[7];
    int local_10n;
    int local_Cj;
    S_0040AA70_m8 *local_8h;
    int local_4i;

    local_Cj = func_00404D80();
    local_8h = func_00675C8B();
    if (local_Cj == 2) {
        func_00670A45((int *)&D_00DB25F4);
        func_00670A45((int *)&D_00DB25F8);
        func_00670A45((int *)&D_00DB25B0);
        func_00670A45((int *)&D_00DB25B4);
        func_00670A45((int *)&D_00DB25B8);
        func_00670A45((int *)&D_00DB25BC);
        func_00670A45((int *)&D_00DB25C4);
        func_00670A45((int *)&D_00DB25C8);
        func_00670A45((int *)&D_00DB25CC);
        func_00670A45((int *)&D_00DB25D0);
        func_00670A45((int *)&D_00DB25D4);
    } else {
        func_00670A45((int *)&D_00DB2630);
        func_00670A45((int *)&D_00DB2634);
        func_00670A45((int *)&D_00DB2638);
        func_00670A45((int *)&D_00DB263C);
    }
    func_00670A45((int *)&D_00DB25C0);
    local_4i = func_00673C50();
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_80g);
    local_3Cg = 1;
    local_38d = 4;
    local_34b = 0;
    local_5Ck = (int)D_00DB265C;
    local_80g[0] |= 0x10;
    local_30c |= 1;
    local_10n |= 0x20;
    if (local_Cj == 2) {
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        local_84i = (int)(arg0 ? "usfont_a_h.tim" : "usfont_a_l.tim");
        D_00DB25F4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        local_84i = (int)(arg0 ? "usfont_b_h.tim" : "usfont_b_l.tim");
        D_00DB25F8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        local_84i = (int)(arg0 ? "btl_win_a_h.tim" : "btl_win_a_l.tim");
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25B0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(0, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25C4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(1, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25C8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        local_84i = (int)(arg0 ? "btl_win_b_h.tim" : "btl_win_b_l.tim");
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25B4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(1, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25CC = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        local_84i = (int)(arg0 ? "btl_win_c_h.tim" : "btl_win_c_l.tim");
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25B8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(1, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25D0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        local_10n &= ~0x20;
        local_10n |= 0x80;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25C0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        local_10n &= ~0x80;
        local_10n |= 0x20;
        local_84i = (int)(arg0 ? "btl_win_d_h.tim" : "btl_win_d_l.tim");
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25BC = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(1, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25D4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
    } else {
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        local_84i = (int)(arg0 ? "usfont_h.tim" : "usfont_l.tim");
        D_00DB2630 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        local_84i = (int)(arg0 ? "btl_win_h.tim" : "btl_win_l.tim");
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        D_00DB2634 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(0, (S_00673C7E_8 *)(int)local_80g);
        D_00DB2638 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        func_00673D79(1, (S_00673C7E_8 *)(int)local_80g);
        D_00DB263C = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
        local_10n &= ~0x20;
        local_10n |= 0x80;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_80g);
        D_00DB25C0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_80g, (char *)local_84i, local_8h->f910);
    }
    func_00673C5A(local_4i);
}

/* @draft 0x006B7C7A ff7 func_006B7C7A */
void func_006B7C7A(int arg0, int arg1)
{
    int local_7Cm[9];
    int local_58h;
    int unused_54p[7];
    int local_38d;
    int local_34b;
    int local_30p;
    int unused_2Cm[9];
    S_0040AA70_m8 *local_8h;
    int local_4i;

    local_8h = func_00675C8B();
    if (D_00DB25FC[arg1]) {
        func_00670A45((int *)((int)&D_00DB25FC[0] + arg1 * 4));
    }
    local_4i = func_00673C50();
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_7Cm);
    local_38d = 1;
    local_34b = 4;
    local_30p = 0;
    local_58h = (int)D_00DB2660;
    func_00673D79(4, (S_00673C7E_8 *)(int)local_7Cm);
    D_00DB25FC[arg1] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cm, (char *)(func_00404D80() == 2 ? D_0090B2D8[arg0] : D_0090B308[arg0]), local_8h->f910);
    func_00673C5A(local_4i);
}

/* @draft 0x006B7D53 ff7 func_006B7D53 */
void func_006B7D53(int arg0)
{
    int local_80j;
    int local_7Ck[9];
    int local_58e;
    int unused_54o[7];
    int local_38d;
    int local_34c;
    int local_30a;
    int unused_2Cm[9];
    int local_8h;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_7Ck);
    local_38d = 1;
    local_34c = 4;
    local_30a = 0;
    local_58e = (int)D_00DB2664;
    func_00673D79(4, (S_00673C7E_8 *)(int)local_7Ck);
    if (arg0 == 2) {
        for (local_8h = 0; local_8h < 3; local_8h++) {
            if (D_00DB25FC[local_8h]) {
                func_00670A45((int *)((int)&D_00DB25FC[0] + local_8h * 4));
            }
        }
    }
    for (local_8h = 0; local_8h < 9; local_8h++) {
        if (D_00DB2608[local_8h]) {
            func_00670A45((int *)((int)&D_00DB2608[0] + local_8h * 4));
        }
        if (func_00404D80() == 2) {
            if (arg0 == 1 && local_8h == 8) {
                local_80j = D_0090B304;
            } else {
                local_80j = D_0090B2D8[local_8h];
            }
        } else if (arg0 == 1 && local_8h == 8) {
            local_80j = D_0090B334;
        } else {
            local_80j = D_0090B308[local_8h];
        }
        D_00DB2608[local_8h] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Ck, (char *)local_80j, local_4i->f910);
    }
}

/* @draft 0x006B7EA7 ff7 func_006B7EA7 */
void func_006B7EA7(void)
{
    int local_80j;
    int local_7Cj[9];
    int local_58e;
    int unused_54p[7];
    int local_38d;
    int local_34b;
    int local_30p;
    int local_2Cd;
    int unused_28h[8];
    S_0040AA70_m8 *local_8h;
    int local_4i;

    local_8h = func_00675C8B();
    local_4i = func_00673C50();
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_7Cj);
    local_38d = 1;
    local_34b = 4;
    local_30p = 0;
    local_58e = (int)D_00DB2668;
    local_2Cd |= 1;
    if (D_00DB262C) {
        func_00670A45((int *)&D_00DB262C);
    }
    local_80j = (int)"buster.tim";
    D_00DB262C = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_7Cj, (char *)local_80j, local_8h->f910);
    func_00673C5A(local_4i);
}

/* @draft 0x006B7F4D ff7 func_006B7F4D */
void func_006B7F4D(void)
{
    int local_4i;

    D_00DB25B0 = 0;
    D_00DB25B4 = 0;
    D_00DB25B8 = 0;
    D_00DB25BC = 0;
    D_00DB25C4 = 0;
    D_00DB25C8 = 0;
    D_00DB25CC = 0;
    D_00DB25D0 = 0;
    D_00DB25D4 = 0;
    D_00DB25C0 = 0;
    D_00DB25D8 = 0;
    D_00DB25DC = 0;
    D_00DB25E0 = 0;
    D_00DB25E4 = 0;
    D_00DB25E8 = 0;
    D_00DB25EC = 0;
    D_00DB25F0 = 0;
    D_00DB25F4 = 0;
    D_00DB25F8 = 0;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00DB25FC[local_4i] = 0;
    }
    for (local_4i = 0; local_4i < 9; local_4i++) {
        D_00DB2608[local_4i] = 0;
    }
    D_00DB262C = 0;
    D_00DB2630 = 0;
    D_00DB2634 = 0;
    D_00DB2638 = 0;
    D_00DB263C = 0;
    D_00DB2640 = 0;
    D_00DB2644 = 0;
    D_00DB2648 = 0;
    D_00DB264C = 0;
    D_00DB2650 = 0;
    D_00DB2654 = 1;
    D_00DB2658 = 0;
}

/* @draft 0x006B80DB ff7 func_006B80DB */
void func_006B80DB(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 9; local_4i++) {
        if (D_00DB2608[local_4i]) {
            func_00670A45((int *)((int)&D_00DB2608[0] + local_4i * 4));
        }
    }
}
