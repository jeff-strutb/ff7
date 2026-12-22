#include "game.h"

/* @draft 0x006AAC20 ff7 func_006AAC20 */
void func_006AAC20(int arg0, int arg1, u16 *arg2, int arg3, S_006B3A81_m1498 *arg4, S_0040AA70_m8 *arg5)
{
    S_006AEDD1_10 *local_3Cn;
    S_006AEDD1_10 *local_38g;
    int local_34i;
    S_006AAC20_m30 *local_30f;
    S_006AEDD1_10 *local_2Cj;
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    S_006A5251_mC *local_18p;
    S_006A6364_8 *local_14a;
    S_006A5251_10 *local_10n;
    S_00680F57_m8 *local_Cj;
    S_00428FFC_mC *local_8h;
    int *local_4i;

    local_8h = arg5->f930;
    local_4i = (int *)((int)local_8h + 56);
    local_10n = (S_006A5251_10 *)local_8h->f548FC;
    local_14a = local_8h->f54A60;
    local_14a->f144 = local_10n->f4C;
    if (arg0) {
        func_006A50EB(arg1, (int)arg4, (int)local_10n, (int)local_4i);
    } else {
        func_006A5251(arg1, arg4, local_10n, (int)local_4i);
    }
    if (local_10n->f04) {
    } else {
        local_30f = (S_006AAC20_m30 *)((int)local_4i + 340);
        local_18p = local_10n->f0C;
        local_Cj = arg5->f944;
        local_24e = local_Cj->f0E;
        if (local_10n->f00) {
            for (local_34i = arg3; local_34i > 0; local_34i--) {
                local_1Cf = *arg2;
                arg2++;
                local_38g = (S_006AEDD1_10 *)((int)local_18p + local_1Cf * 96);
                local_28 = *arg2;
                arg2++;
                local_3Cn = (S_006AEDD1_10 *)((int)local_18p + local_28 * 96);
                local_20b = *arg2;
                arg2++;
                local_2Cj = (S_006AEDD1_10 *)((int)local_18p + local_20b * 96);
                if (local_38g->f20 && (local_3Cn->f20 && local_2Cj->f20)) {
                    if ((local_38g->f00 - local_3Cn->f00) * (local_2Cj->f04 - local_3Cn->f04) < (local_38g->f04 - local_3Cn->f04) * (local_2Cj->f00 - local_3Cn->f00)) {
                        ((int (*)(int, int, int, int, int))local_30f->f2C)((int)local_38g, (int)local_3Cn, (int)local_2Cj, (int)local_30f, (int)local_4i);
                    } else if (local_24e) {
                        ((int (*)(int, int, int, int, int))local_30f->f2C)((int)local_2Cj, (int)local_3Cn, (int)local_38g, (int)local_30f, (int)local_4i);
                    }
                } else {
                    func_006AEDD1(arg0, local_24e, local_38g, local_3Cn, local_2Cj, (int)local_30f, local_4i);
                }
            }
        } else {
            for (local_34i = arg3; local_34i > 0; local_34i--) {
                local_1Cf = *arg2;
                arg2++;
                local_38g = (S_006AEDD1_10 *)((int)local_18p + local_1Cf * 96);
                local_28 = *arg2;
                arg2++;
                local_3Cn = (S_006AEDD1_10 *)((int)local_18p + local_28 * 96);
                local_20b = *arg2;
                arg2++;
                local_2Cj = (S_006AEDD1_10 *)((int)local_18p + local_20b * 96);
                if ((local_38g->f00 - local_3Cn->f00) * (local_2Cj->f04 - local_3Cn->f04) < (local_38g->f04 - local_3Cn->f04) * (local_2Cj->f00 - local_3Cn->f00)) {
                    ((int (*)(int, int, int, int, int))local_30f->f2C)((int)local_38g, (int)local_3Cn, (int)local_2Cj, (int)local_30f, (int)local_4i);
                } else if (local_24e) {
                    ((int (*)(int, int, int, int, int))local_30f->f2C)((int)local_38g, (int)local_2Cj, (int)local_3Cn, (int)local_30f, (int)local_4i);
                }
            }
        }
    }
}

/* @draft 0x006AAF34 ff7 func_006AAF34 */
void func_006AAF34(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_0068173D_8 *arg2, int arg3, S_00428FFC_mC *arg4, S_0040AA70_m8 *arg5)
{
    S_00428FFC_mC *local_34k;
    S_006A6364_8 *local_30;
    S_00428FFC_mC *local_2Cl;
    S_00428FFC_mC *local_28f;
    S_00428FFC_mC *local_24d;
    S_00428FFC_mC *local_20e;
    S_00428FFC_mC *local_1Ce;
    S_00428FFC_mC *local_18c;
    S_00428FFC_mC *local_14a;
    S_00680F57_m8 *local_10n;
    S_006AB669_m4 *local_Cj;
    S_00428FFC_mC *local_8h;
    int *local_4i;

    local_8h = arg5->f930;
    local_4i = (int *)((int)local_8h + 56);
    local_18c = local_8h->f548FC;
    local_10n = arg5->f944;
    local_28f = local_10n->f28;
    if (local_28f) {
        local_30 = local_8h->f54A60;
        local_2Cl = local_28f->f84;
        local_20e = (S_00428FFC_mC *)local_4i[(int)local_2Cl->f3C + 2542];
        local_24d = (S_00428FFC_mC *)local_4i[(int)local_2Cl->f40 + 2542];
        if (*(int *)((char *)local_28f->f80 + 16)) {
            func_006A7F5E(local_28f, local_30);
        } else {
            func_006A7EDC(local_28f, local_30);
        }
        func_006A4C96(local_20e, (S_005F42BB_m4 *)local_24d, local_18c);
    }
    func_006A4090(arg2->fA8, local_10n, (S_006A4090_10 *)((int)local_4i + 340));
    if (arg4) {
        local_14a = (S_00428FFC_mC *)*(int *)((char *)arg4 + 8);
        local_1Ce = (S_00428FFC_mC *)*(int *)((char *)arg4 + 16);
    } else {
        local_Cj = arg2->f30;
        local_14a = local_Cj->f24;
        local_1Ce = local_Cj->f0C;
    }
    local_34k = (S_00428FFC_mC *)*(int *)((char *)arg1 + 16);
    func_0066C13D((int)arg0, (int)arg5 + 0x8d0, (int)local_8h + 0x27b0);
    func_006A4C5A(arg0, (S_00428FFC_mC *)((int)local_8h + 0x27b0), local_18c);
    func_006AAC20(1, (int)local_1Ce, (u16 *)*(int *)((char *)arg1 + 24), (int)local_14a, (S_006B3A81_m1498 *)local_34k, arg5);
}

/* @draft 0x006AB0B9 ff7 func_006AB0B9 */
void func_006AB0B9(S_00428FFC_mC *arg0, S_0068173D_8 *arg1, int arg2, S_00428FFC_mC *arg3, S_0040AA70_m8 *arg4)
{
    S_00428FFC_mC *local_34k;
    S_006A6364_8 *local_30;
    S_00428FFC_mC *local_2Cl;
    S_00428FFC_mC *local_28f;
    S_00428FFC_mC *local_24d;
    S_00428FFC_mC *local_20e;
    S_00428FFC_mC *local_1Ce;
    S_00428FFC_mC *local_18c;
    S_00428FFC_mC *local_14a;
    S_00680F57_m8 *local_10n;
    S_006AB669_m4 *local_Cj;
    S_00428FFC_mC *local_8h;
    int *local_4i;

    local_8h = arg4->f930;
    local_4i = (int *)((int)local_8h + 56);
    local_18c = local_8h->f548FC;
    local_10n = arg4->f944;
    local_28f = local_10n->f28;
    if (local_28f) {
        local_30 = local_8h->f54A60;
        local_2Cl = local_28f->f84;
        local_20e = (S_00428FFC_mC *)local_4i[(int)local_2Cl->f3C + 2542];
        local_24d = (S_00428FFC_mC *)local_4i[(int)local_2Cl->f40 + 2542];
        if (*(int *)((char *)local_28f->f80 + 16)) {
            func_006A7F5E(local_28f, local_30);
        } else {
            func_006A7EDC(local_28f, local_30);
        }
        func_006A4C96(local_20e, (S_005F42BB_m4 *)local_24d, local_18c);
    }
    func_006A4090(arg1->fA8, local_10n, (S_006A4090_10 *)((int)local_4i + 340));
    if (arg3) {
        local_14a = (S_00428FFC_mC *)*(int *)((char *)arg3 + 8);
        local_1Ce = (S_00428FFC_mC *)*(int *)((char *)arg3 + 16);
    } else {
        local_Cj = arg1->f30;
        local_14a = local_Cj->f24;
        local_1Ce = local_Cj->f0C;
    }
    local_34k = (S_00428FFC_mC *)*(int *)((char *)arg0 + 16);
    func_006AAC20(0, (int)local_1Ce, (u16 *)*(int *)((char *)arg0 + 24), (int)local_14a, (S_006B3A81_m1498 *)local_34k, arg4);
}

/* @draft 0x006AB204 ff7 func_006AB204 */
void func_006AB204(S_006AB204_m10 *arg0, int arg1, int arg2, S_006AB204_14 *arg3, S_0040AA70_m8 *arg4)
{
    int local_7Cm[24];
    S_006B3A81_m1498 *local_1Cl;
    int local_18g;
    S_006AB204_m14 *local_14e;
    S_006AB204_m10 *local_10c;
    S_006AB204_m10 *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = arg0;
    local_8g = arg1;
    local_4i = arg2;
    local_14e = (S_006AB204_m14 *)(int)local_7Cm;
    local_1Cl = (S_006B3A81_m1498 *)(int)local_7Cm;
    switch (arg3->f07) {
    case 0:
    case 1:
    case 2:
        for (local_18g = 0; local_18g < 3; local_18g++) {
            local_10c = (S_006AB204_m10 *)*(int *)((char *)&local_Ch + local_18g * 4);
            if (arg3->f06) {
                local_14e->f00 = local_10c->f00 + arg3->f14;
                local_14e->f04 = local_10c->f04 + arg3->f18;
                local_14e->f08 = local_10c->f08 + arg3->f1C;
            } else {
                local_14e->f00 = local_10c->f00;
                local_14e->f04 = local_10c->f04;
                local_14e->f08 = local_10c->f08;
            }
            local_14e->f10 = local_10c->f10;
            local_14e->f18 = local_10c->f18;
            local_14e->f1C = local_10c->f1C;
            local_14e++;
        }
        func_006AAC20(1, 3, (u16 *)D_0090AC94, 1, local_1Cl, arg4);
    }
}

/* @draft 0x006AB324 ff7 func_006AB324 */
void func_006AB324(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_0068173D_8 *arg2, int arg3, S_00428FFC_mC *arg4, S_006AB204_14 *arg5, S_0040AA70_m8 *arg6)
{
    S_00428FFC_mC *local_58i;
    int local_54j;
    S_00428FFC_mC *local_50g;
    S_006AB204_m10 *local_4Cj;
    u16 *local_48h;
    int local_44e;
    int local_40g;
    int local_3C;
    int local_38c;
    S_00428FFC_mC *local_34e;
    S_00428FFC_mC *local_30e;
    S_006A6364_8 *local_2Ce;
    S_00428FFC_mC *local_28c;
    S_00428FFC_mC *local_24p;
    S_00428FFC_mC *local_20p;
    S_00428FFC_mC *local_1Cd;
    S_00428FFC_mC *local_18n;
    S_00680F57_m8 *local_14o;
    int local_10o;
    S_006AB669_m4 *local_Ck;
    S_00428FFC_mC *local_8i;
    int *local_4i;

    local_8i = arg6->f930;
    local_4i = (int *)((int)local_8i + 56);
    local_20p = local_8i->f548FC;
    local_14o = arg6->f944;
    local_2Ce = local_8i->f54A60;
    local_2Ce->f144 = local_20p->f4C;
    local_30e = local_14o->f28;
    if (local_30e) {
        local_34e = local_30e->f84;
        local_18n = (S_00428FFC_mC *)local_4i[(int)local_34e->f3C + 2542];
        local_24p = (S_00428FFC_mC *)local_4i[(int)local_34e->f40 + 2542];
        if (*(int *)((char *)local_30e->f80 + 16)) {
            func_006A7F5E(local_30e, local_2Ce);
        } else {
            func_006A7EDC(local_30e, local_2Ce);
        }
        func_006A4C96(local_18n, (S_005F42BB_m4 *)local_24p, local_20p);
    }
    func_006A4090(arg2->fA8, local_14o, (S_006A4090_10 *)((int)local_4i + 340));
    if (arg4) {
        local_1Cd = (S_00428FFC_mC *)*(int *)((char *)arg4 + 8);
        local_28c = (S_00428FFC_mC *)*(int *)((char *)arg4 + 16);
    } else {
        local_Ck = arg2->f30;
        local_1Cd = local_Ck->f24;
        local_28c = local_Ck->f0C;
    }
    func_0066C13D((int)arg0, (int)arg6 + 0x8d0, (int)local_8i + 0x27b0);
    func_006A4C3E(arg0, local_20p);
    func_006A4C4C((S_00428FFC_mC *)((int)local_8i + 0x27b0), local_20p);
    local_10o = local_4i[96];
    local_4i[96] = (int)func_006A462F;
    local_4i[97] = (int)arg5;
    local_58i = (S_00428FFC_mC *)*(int *)((char *)arg1 + 16);
    local_48h = (u16 *)*(int *)((char *)arg1 + 24);
    for (local_50g = local_1Cd; (int)local_50g > 0; (*(int *)&local_50g)--) {
        local_3C = *local_48h;
        local_48h++;
        local_4Cj = (S_006AB204_m10 *)((int)local_58i + local_3C * 32);
        local_44e = *local_48h;
        local_48h++;
        local_54j = (int)local_58i + local_44e * 32;
        local_40g = *local_48h;
        local_48h++;
        local_38c = (int)local_58i + local_40g * 32;
        func_006AB204(local_4Cj, local_54j, local_38c, arg5, arg6);
    }
    local_4i[96] = local_10o;
}
