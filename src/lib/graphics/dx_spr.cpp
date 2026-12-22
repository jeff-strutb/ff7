#include "game.h"

/* A place in a list of vertices, copied as a record. */
struct ListPlace {
    int address;
};

/* @draft 0x0066CAD0 ff7 func_0066CAD0 */
void func_0066CAD0(S_0066CAD0_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_0066079E(local_4i, arg2);
    }
}

/* @draft 0x0066CAFA ff7 func_0066CAFA */
void func_0066CAFA(S_0066CAFA_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
    }
}

/* @draft 0x0066CB24 ff7 func_0066CB24 */
void func_0066CB24(S_0066CB24_8 *arg0, S_0066CB24_C *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
        if ((int)arg1->f30->f7C != -1) {
            func_00689A29(arg1->f30->f7C, local_4i);
        }
    }
}

/* @draft 0x0066CB70 ff7 func_0066CB70 */
void func_0066CB70(S_0066CB70_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
    }
}

/* @draft 0x0066CB9A ff7 func_0066CB9A */
void func_0066CB9A(S_0066CB9A_8 *arg0, S_0066CB9A_C *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_0066079E(local_4i, arg2);
        if (arg1->f30->f98) {
            ((Com26_2 *)arg2->f2E0)->m26(1, arg1->f30->f9C);
        } else {
            ((Com26_2 *)arg2->f2E0)->m26(1, (int)arg1->f30 + 160);
        }
    }
}

/* @draft 0x0066CC23 ff7 func_0066CC23 */
void func_0066CC23(S_0066CC23_8 *arg0, S_0066CC23_C *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
        if (arg1->f30->f98) {
            ((Com26_2 *)arg2->f2E0)->m26(1, arg1->f30->f9C);
        } else {
            ((Com26_2 *)arg2->f2E0)->m26(1, (int)arg1->f30 + 160);
        }
    }
}

/* @draft 0x0066CCAC ff7 func_0066CCAC */
void func_0066CCAC(S_0066CCAC_8 *arg0, S_0066CCAC_C *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
        if ((int)arg1->f30->f7C != -1) {
            func_00689A29(arg1->f30->f7C, local_4i);
        }
        if (arg1->f30->f98) {
            ((Com26_2 *)arg2->f2E0)->m26(1, arg1->f30->f9C);
        } else {
            ((Com26_2 *)arg2->f2E0)->m26(1, (int)arg1->f30 + 160);
        }
    }
}

/* @draft 0x0066CD5B ff7 func_0066CD5B */
void func_0066CD5B(S_0066CD5B_8 *arg0, S_0066CD5B_C *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
        if (arg1->f30->f98) {
            ((Com26_2 *)arg2->f2E0)->m26(1, arg1->f30->f9C);
        } else {
            ((Com26_2 *)arg2->f2E0)->m26(1, (int)arg1->f30 + 160);
        }
    }
}

/* @draft 0x0066CDE4 ff7 func_0066CDE4 */
void func_0066CDE4(S_0066CDE4_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_0066079E(local_4i, arg2);
    }
}

/* @draft 0x0066CE0E ff7 func_0066CE0E */
void func_0066CE0E(S_0066CE0E_8 *arg0, S_0066CE0E_C *arg1, S_0066CE0E_10 *arg2)
{
    int local_Cb;
    int *local_8;
    int local_4i;

    if (arg0->f04) {
        local_4i = 8;
    } else {
        local_4i = 12;
    }
    local_8 = arg2->f2E0;
    do {
        local_Cb = ((Com30_7 *)local_8)->m30(4, 3, arg1->f14, arg1->f0C, arg1->f20, arg1->f18, local_4i);
        if (!local_Cb) {
            break;
        }
        if (local_Cb == -0x7789fde4) {
            func_006A00DC(1, (int)arg2);
        } else {
            func_006646C9(local_Cb, "C:\\lib\\src\\graphics\\dx_spr.cpp", 238);
            local_Cb = 0;
        }
    } while (local_Cb);
}

/* @draft 0x0066CEB4 ff7 func_0066CEB4 */
void func_0066CEB4(S_0066CEB4_8 *arg0, S_0066CEB4_C *arg1, S_0066CEB4_10 *arg2)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    S_0066CEB4_m24 *local_24d;
    S_00428FFC_mC *local_20e;
    int local_1Ce;
    S_00428FFC_mC *local_18c;
    int local_14a;
    u8 *local_10n;
    int local_Cj;
    int *local_8h;
    int local_4i;

    if (arg0->f04) {
        local_4i = 8;
    } else {
        local_4i = 12;
    }
    local_8h = arg2->f2E0;
    local_24d = arg1->f30;
    if (arg0->f2C) {
        local_18c = arg0->f34;
        local_10n = arg1->f28;
        local_14a = arg1->f14;
        local_Cj = arg1->f08;
        while (local_Cj > 0) {
            local_28f = 0;
            local_30 = local_14a;
            local_2Cl = local_24d->f38;
            local_1Ce = local_24d->f3C;
            local_20e = (S_00428FFC_mC *)*local_10n;
            func_00689A29(local_20e, local_18c);
            local_10n++;
            local_28f++;
            while (local_28f < local_Cj) {
                if ((int)local_20e == *local_10n) {
                    local_2Cl += local_24d->f38;
                    local_1Ce += local_24d->f3C;
                    local_10n++;
                    local_28f++;
                } else {
                    break;
                }
            }
            local_14a += local_24d->f38 * local_28f * 32;
            local_Cj -= local_28f;
            do {
                local_34k = ((Com30_7 *)local_8h)->m30(4, 3, local_30, local_2Cl, arg1->f20, local_1Ce, local_4i);
                if (!local_34k) {
                    break;
                }
                if (local_34k == -0x7789fde4) {
                    func_006A00DC(1, (int)arg2);
                } else {
                    func_006646C9(local_34k, "C:\\lib\\src\\graphics\\dx_spr.cpp", 354);
                    local_34k = 0;
                }
            } while (local_34k);
        }
    }
}

/* @draft 0x0066D047 ff7 func_0066D047 */
void func_0066D047(S_0066D047_8 *arg0, S_0066D047_C *arg1, S_0066D047_10 *arg2)
{
    int local_Cb;
    int *local_8;
    int local_4i;

    if (arg0->f04) {
        local_4i = 8;
    } else {
        local_4i = 12;
    }
    local_8 = arg2->f2E0;
    do {
        local_Cb = ((Com30_7 *)local_8)->m30(2, 3, arg1->f14, arg1->f0C, arg1->f20, arg1->f18, local_4i);
        if (!local_Cb) {
            break;
        }
        if (local_Cb == -0x7789fde4) {
            func_006A00DC(1, (int)arg2);
        } else {
            func_006646C9(local_Cb, "C:\\lib\\src\\graphics\\dx_spr.cpp", 415);
            local_Cb = 0;
        }
    } while (local_Cb);
}

/* @draft 0x0066D0ED ff7 func_0066D0ED */
void func_0066D0ED(S_0066D0ED_8 *arg0, S_0066D0ED_C *arg1, S_0066D0ED_10 *arg2)
{
    int local_Cb;
    int *local_8;
    int local_4i;

    if (arg0->f04) {
        local_4i = 8;
    } else {
        local_4i = 12;
    }
    local_8 = arg2->f2E0;
    do {
        local_Cb = ((Com30_7 *)local_8)->m30(4, 2, arg1->f14, arg1->f0C, arg1->f20, arg1->f18, local_4i);
        if (!local_Cb) {
            break;
        }
        if (local_Cb == -0x7789fde4) {
            func_006A00DC(1, (int)arg2);
        } else {
            func_006646C9(local_Cb, "C:\\lib\\src\\graphics\\dx_spr.cpp", 477);
            local_Cb = 0;
        }
    } while (local_Cb);
}

/* @draft 0x0066D193 ff7 func_0066D193 */
void func_0066D193(S_0066D193_8 *arg0, S_0066D193_C *arg1, S_0066D193_10 *arg2)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    S_0066D193_m24 *local_24d;
    S_00428FFC_mC *local_20e;
    int local_1Ce;
    S_00428FFC_mC *local_18c;
    int local_14a;
    u8 *local_10n;
    int local_Cj;
    int *local_8h;
    int local_4i;

    if (arg0->f04) {
        local_4i = 8;
    } else {
        local_4i = 12;
    }
    local_8h = arg2->f2E0;
    local_24d = arg1->f30;
    if (arg0->f2C) {
        local_18c = arg0->f34;
        local_10n = arg1->f28;
        local_14a = arg1->f14;
        local_Cj = arg1->f08;
        while (local_Cj > 0) {
            local_28f = 0;
            local_30 = local_14a;
            local_2Cl = local_24d->f38;
            local_1Ce = local_24d->f3C;
            local_20e = (S_00428FFC_mC *)*local_10n;
            func_00689A29(local_20e, local_18c);
            local_10n++;
            local_28f++;
            while (local_28f < local_Cj) {
                if ((int)local_20e == *local_10n) {
                    local_2Cl += local_24d->f38;
                    local_1Ce += local_24d->f3C;
                    local_10n++;
                    local_28f++;
                } else {
                    break;
                }
            }
            local_14a += local_24d->f38 * local_28f * 32;
            local_Cj -= local_28f;
            do {
                local_34k = ((Com30_7 *)local_8h)->m30(4, 2, local_30, local_2Cl, arg1->f20, local_1Ce, local_4i);
                if (!local_34k) {
                    break;
                }
                if (local_34k == -0x7789fde4) {
                    func_006A00DC(1, (int)arg2);
                } else {
                    func_006646C9(local_34k, "C:\\lib\\src\\graphics\\dx_spr.cpp", 593);
                    local_34k = 0;
                }
            } while (local_34k);
        }
    }
}

/* @draft 0x0066D326 ff7 func_0066D326 */
void func_0066D326(int arg0, S_0066D326_C *arg1)
{
    S_0066D326_m28 *local_28k;
    S_0066D326_m24 *local_24i;
    S_0066D326_m20 *local_20f;
    S_0066D326_m28 *local_1Cg;
    S_0066D326_m24 *local_18e;
    S_0066D326_m20 *local_14c;
    int local_10a;
    S_0066D326_mC *local_Ci;
    S_0066003E_m8 *local_8h;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8h = func_0066667E(local_4i);
    if (arg1) {
        arg1->f34 = arg0;
        arg1->f90 = 0;
        arg1->f94 = 0;
        if (arg1->f00 >= 18 && arg1->f00 < 20) {
            arg1->f5C = 2;
            arg1->f60 = 2;
            arg1->f64 = 64;
            arg1->f68 = 4;
            arg1->f6C = arg1->f2C->f68;
        } else {
            if (arg1->f00 <= 7) {
                if (arg1->f34 & 2) {
                    local_10a = arg1->f2C->f58;
                } else {
                    local_10a = arg1->f2C->f60;
                }
            } else if (arg1->f34 & 2) {
                local_10a = arg1->f2C->f5C;
            } else {
                local_10a = arg1->f2C->f64;
            }
            arg1->f58 = local_10a;
            if (arg1->f00 <= 7) {
                arg1->f38 = 3;
                arg1->f3C = 3;
            } else {
                arg1->f38 = 4;
                arg1->f3C = 6;
            }
            arg1->f40 = arg1->f38 * 32;
            arg1->f44 = arg1->f3C * 2;
        }
        arg1->f48 = 0;
        switch (arg1->f00) {
        case 8:
            arg1->f90 = local_8h->f94;
            arg1->f94 = local_8h->fA8;
            break;
        case 10:
            arg1->f90 = local_8h->f98;
            arg1->f94 = local_8h->fAC;
            break;
        case 0:
            arg1->f90 = local_8h->f94;
            arg1->f94 = local_8h->fA8;
            break;
        case 2:
            arg1->f90 = local_8h->f98;
            arg1->f94 = local_8h->fAC;
            break;
        case 4:
        case 6:
        case 12:
        case 14:
        case 17:
            local_Ci = arg1->f14;
            if (local_Ci && local_Ci->f34) {
                local_18e = local_Ci->f34;
                local_1Cg = local_18e->f14;
                if (local_1Cg) {
                    local_14c = local_1Cg->f8C;
                    if (local_14c) {
                        if ((local_14c->f0C == 1 || arg1->f34 & 0x8000) && !(arg1->f34 & 0x10000)) {
                            arg1->f90 = local_8h->fA0;
                            arg1->f94 = local_8h->fB4;
                            arg1->f48 = 1;
                        } else {
                            arg1->f90 = local_8h->fA4;
                            arg1->f94 = local_8h->fB4;
                            arg1->f48 = 2;
                        }
                    } else {
                        arg1->f90 = local_8h->f9C;
                        arg1->f94 = local_8h->fB0;
                    }
                }
            }
            break;
        case 9:
            arg1->f90 = local_8h->fB8;
            arg1->f94 = local_8h->fCC;
            break;
        case 11:
            arg1->f90 = local_8h->fBC;
            arg1->f94 = local_8h->fD0;
            break;
        case 1:
            arg1->f90 = local_8h->fB8;
            arg1->f94 = local_8h->fCC;
            break;
        case 3:
            arg1->f90 = local_8h->fBC;
            arg1->f94 = local_8h->fD0;
            break;
        case 5:
        case 7:
        case 13:
        case 15:
            local_Ci = arg1->f14;
            if (local_Ci && local_Ci->f34) {
                local_24i = local_Ci->f34;
                local_28k = local_24i->f14;
                if (local_28k) {
                    local_20f = local_28k->f8C;
                    if (local_20f) {
                        if ((local_20f->f0C == 1 || arg1->f34 & 0x8000) && !(arg1->f34 & 0x10000)) {
                            arg1->f90 = local_8h->fC4;
                            arg1->f94 = local_8h->fD8;
                            arg1->f48 = 1;
                        } else {
                            arg1->f90 = local_8h->fC8;
                            arg1->f94 = local_8h->fD8;
                            arg1->f48 = 2;
                        }
                    } else {
                        arg1->f90 = local_8h->fC0;
                        arg1->f94 = local_8h->fD4;
                    }
                }
            }
            break;
        case 18:
            arg1->f90 = local_8h->fDC;
            arg1->f94 = local_8h->fE4;
            break;
        case 19:
            arg1->f90 = local_8h->fE0;
            arg1->f94 = local_8h->fE8;
        }
    }
}

/* @draft 0x0066D87B ff7 func_0066D87B */
void func_0066D87B(int arg0, int arg1, int arg2, int arg3, int arg4, S_0066D87B_1C *arg5)
{
    int local_4i;

    if (arg1 == 3) {
        if (arg0) {
            for (local_4i = arg3; local_4i > 0; local_4i--) {
                arg5->f00 = arg4;
                arg5->f02 = arg4 + 1;
                arg5->f04 = arg4 + 2;
                *(int *)&arg5 += arg2 * 2;
                arg4 += arg1;
            }
        } else {
            for (local_4i = arg3; local_4i > 0; local_4i--) {
                arg5->f00 = arg4 + 2;
                arg5->f02 = arg4 + 1;
                arg5->f04 = arg4;
                *(int *)&arg5 += arg2 * 2;
                arg4 += arg1;
            }
        }
    } else if (arg0) {
        for (local_4i = arg3; local_4i > 0; local_4i--) {
            arg5->f00 = arg4;
            arg5->f02 = arg4 + 1;
            arg5->f04 = arg4 + 2;
            arg5->f06 = arg4 + 3;
            arg5->f08 = arg4 + 2;
            arg5->f0A = arg4 + 1;
            *(int *)&arg5 += arg2 * 2;
            arg4 += arg1;
        }
    } else {
        for (local_4i = arg3; local_4i > 0; local_4i--) {
            arg5->f00 = arg4 + 2;
            arg5->f02 = arg4 + 1;
            arg5->f04 = arg4;
            arg5->f06 = arg4 + 3;
            arg5->f08 = arg4 + 1;
            arg5->f0A = arg4 + 2;
            *(int *)&arg5 += arg2 * 2;
            arg4 += arg1;
        }
    }
}

/* @draft 0x0066DA38 ff7 func_0066DA38 */
void func_0066DA38(int arg0, S_0066D87B_1C *arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg2) {
        local_4i = (S_00428FFC_mC *)*(int *)((char *)arg2->f8C + 24);
        func_0066D87B((int)arg2->f34 & 2 ? 1 : 0, (int)arg2->f38, (int)arg2->f3C, arg0, (int)local_4i, arg1);
    }
}

/* @draft 0x0066DA87 ff7 func_0066DA87 */
void func_0066DA87(int arg0, S_0066DA87_C *arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < arg0; local_4i++) {
        arg1->f00 = local_4i * 2;
        arg1->f02 = local_4i * 2 + 1;
        arg1++;
    }
}

/* @draft 0x0066DACD ff7 func_0066DACD */
void func_0066DACD(int arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_8a;
    int local_4i;

    if (arg1) {
        local_4i = 3;
        local_8a = func_0065FA29(arg0 * local_4i, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 933);
        arg1->f58 = local_8a;
        func_0066D87B(1, 3, local_4i, arg0, 0, (S_0066D87B_1C *)local_8a);
        local_4i = 6;
        local_8a = func_0065FA29(arg0 * local_4i, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 938);
        arg1->f5C = local_8a;
        func_0066D87B(1, 4, local_4i, arg0, 0, (S_0066D87B_1C *)local_8a);
        local_4i = 3;
        local_8a = func_0065FA29(arg0 * local_4i, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 943);
        arg1->f60 = (S_005F42BB_m4 *)local_8a;
        func_0066D87B(0, 3, local_4i, arg0, 0, (S_0066D87B_1C *)local_8a);
        local_4i = 6;
        local_8a = func_0065FA29(arg0 * local_4i, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 948);
        arg1->f64 = (S_0066641C_8 *)local_8a;
        func_0066D87B(0, 4, local_4i, arg0, 0, (S_0066D87B_1C *)local_8a);
        local_8a = func_0065FA29(arg0 * 2, 2, "C:\\lib\\src\\graphics\\dx_spr.cpp", 952);
        arg1->f68 = local_8a;
        func_0066DA87(arg0, (S_0066DA87_C *)local_8a);
    }
}

/* WHAT IT DOES: makes room for arg0 primitives in a drawing list that shares its index table.
 * HOW: When the frame of the list is not the present one the list starts anew. When fewer than
 *      arg0 places are left, a block for at least 32 is taken from the pools and put in front of
 *      the chain in f8C. Its indices are the common table in f58 up to 512 primitives and are
 *      written by func_0066DA38 above that. The write positions for vertices, indices and palette
 *      numbers are then handed out and moved on by the sizes for one primitive.
 * Entry: arg0 the number of primitives. arg1 the list, it may be 0.
 * Exit: 1 with f70, f74 and f78 of the list at the places to write to, 0 when there is no list. */
/* @implements 0x0066DC3B ff7 func_0066DC3B */
int func_0066DC3B(int arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_24k;
    S_00428FFC_mC *local_20i;
    S_00428FFC_mC *local_1Cj;
    S_00428FFC_mC *local_18e;
    S_00428FFC_mC *local_14b;
    int local_10;
    S_00428FFC_mC *local_Ci;
    S_00428FFC_mC *local_8h;
    int local_4i;

    local_4i = 0;
    if (arg1) {
        local_Ci = arg1->f30;
        if ((u32)(int)arg1->f54 < *(int *)local_Ci) {
            arg1->f4C = 0;
            arg1->f50 = 0;
            arg1->f8C = 0;
            arg1->f7C = (S_00428FFC_mC *)-1;
            arg1->f54 = (S_00428FFC_mC *)*(int *)local_Ci;
        }
        if (arg0 > (int)arg1->f50) {
            local_1Cj = func_006A1035((S_006A118A_C *)*(int *)((char *)*(int *)((char *)arg1 + 44) + 8));
            local_8h = local_1Cj;
            local_8h->f30 = arg1;
            *(int *)local_8h = (int)arg1->f8C;
            arg1->f8C = local_8h;
            local_8h->f08 = 0.0f;
            local_8h->f0C = 0.0f;
            local_8h->f18 = 0.0f;
            if (arg0 > 32) {
                local_10 = arg0;
                local_20i = func_006A128D(local_10, (S_006A118A_C *)*(int *)((char *)*(int *)((char *)arg1 + 44) + 12));
                local_14b = local_20i;
                *(int *)((char *)local_8h + 20) = (int)local_14b;
                local_8h->f20 = (S_00428FFC_mC *)((int)local_14b + local_10 * 128);
                *(int *)((char *)local_8h + 40) = (int)local_8h->f20 + local_10 * 16;
            } else {
                local_10 = 32;
                local_24k = func_006A128D(local_10, (S_006A118A_C *)*(int *)((char *)*(int *)((char *)arg1 + 44) + 12));
                local_14b = local_24k;
                *(int *)((char *)local_8h + 20) = (int)local_14b;
                local_8h->f20 = (S_00428FFC_mC *)((int)local_14b + 0x1000);
                *(int *)((char *)local_8h + 40) = (int)local_8h->f20 + 512;
            }
            if (arg0 > 512) {
                local_18e = local_8h->f20;
                func_0066DA38(local_10, (S_0066D87B_1C *)local_18e, arg1);
            } else {
                local_8h->f20 = arg1->f58;
            }
            *(ListPlace *)((char *)local_8h + 16) = *(ListPlace *)((char *)local_8h + 20);
            *(ListPlace *)((char *)local_8h + 28) = *(ListPlace *)((char *)local_8h + 32);
            local_8h->f24 = local_8h->f28;
            *(ListPlace *)((char *)arg1 + 128) = *(ListPlace *)((char *)local_8h + 16);
            *(ListPlace *)((char *)arg1 + 132) = *(ListPlace *)((char *)local_8h + 28);
            arg1->f88 = (S_00428FFC_mC *)*(int *)((char *)local_8h + 36);
            arg1->f50 = (int *)local_10;
        }
        local_8h = arg1->f8C;
        *(int *)((char *)local_8h + 8) += arg0;
        *(int *)((char *)arg1 + 76) += arg0;
        *(int *)((char *)arg1 + 80) -= arg0;
        *(ListPlace *)((char *)arg1 + 112) = *(ListPlace *)((char *)arg1 + 128);
        *(ListPlace *)((char *)arg1 + 116) = *(ListPlace *)((char *)arg1 + 132);
        arg1->f78 = (u8 *)arg1->f88;
        if (arg0 > 1) {
            *(int *)((char *)arg1 + 128) += (int)arg1->f40 * arg0;
            *(int *)((char *)arg1 + 132) += (int)arg1->f44 * arg0;
            *(int *)((char *)arg1 + 136) += arg0;
            *(int *)((char *)local_8h + 12) += (int)arg1->f38 * arg0;
            *(int *)((char *)local_8h + 24) += (int)arg1->f3C * arg0;
        } else {
            *(int *)((char *)arg1 + 128) += (int)arg1->f40;
            *(int *)((char *)arg1 + 132) += (int)arg1->f44;
            (*(int *)((char *)arg1 + 136))++;
            *(int *)((char *)local_8h + 12) += (int)arg1->f38;
            *(int *)((char *)local_8h + 24) += (int)arg1->f3C;
        }
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0066DFAC ff7 func_0066DFAC */
void func_0066DFAC(S_0066DFAC_8 *arg0)
{
    if (arg0) {
        arg0->f70 += arg0->f40;
    }
}

/* @draft 0x0066DFC9 ff7 func_0066DFC9 */
void func_0066DFC9(S_0066DFC9_8 *arg0)
{
    if (arg0) {
        arg0->f70 += arg0->f40;
        arg0->f78++;
    }
}

/* @draft 0x0066DFF5 ff7 func_0066DFF5 */
void func_0066DFF5(S_0066EFC8_8 *arg0)
{
    if (arg0) {
        arg0->f54 = 0;
    }
}

/* @draft 0x0066E00A ff7 func_0066E00A */
void func_0066E00A(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_10i;
    int *local_Cd;
    int *local_8e;
    S_00428FFC_mC *local_4i;

    if (arg0) {
        local_Cd = (int *)arg0->f30;
        if ((int)arg0->f54 == *local_Cd) {
            local_4i = (S_00428FFC_mC *)*(int *)((char *)arg0 + 20);
            local_10i = local_4i->f34;
            if (arg1->f91C && (local_10i && local_10i->f48)) {
                func_0066641C((S_0066641C_8 *)arg0, arg1);
            } else {
                local_8e = (int *)arg0->f8C;
                if (local_8e && arg0->f90) {
                    ((int (*)(int, int, int))arg0->f90)((int)local_4i, (int)local_8e, (int)arg1);
                    do {
                        ((int (*)(int, int, int))arg0->f94)((int)local_4i, (int)local_8e, (int)arg1);
                        local_8e = (int *)*local_8e;
                    } while (local_8e);
                }
            }
        }
    }
}

/* @draft 0x0066E0D3 ff7 func_0066E0D3 */
void func_0066E0D3(int *arg0, S_0042F358_m48 *arg1, S_00428FFC_mC *arg2)
{
    if (arg2) {
        arg2->f98 = arg0;
        if (arg0) {
            arg2->f9C = arg1;
        } else {
            *(Block64 *)((char *)arg2 + 160) = *(Block64 *)arg1;
        }
    }
}

/* WHAT IT DOES: makes room for arg0 elements in a drawing list without palette numbers.
 * HOW: It is func_0066DC3B with the sizes in f5C to f68 and the index table in f6C, and without
 *      palette numbers in the block. Above 512 the indices are written by func_0066DA87, two for
 *      each element.
 * Entry: arg0 the number of elements. arg1 the list, it may be 0.
 * Exit: 1 with f70 and f74 of the list at the places to write to, 0 when there is no list. */
/* @implements 0x0066E115 ff7 func_0066E115 */
int func_0066E115(int arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_24k;
    S_00428FFC_mC *local_20i;
    S_00428FFC_mC *local_1Cj;
    S_00428FFC_mC *local_18e;
    S_00428FFC_mC *local_14b;
    int local_10;
    S_00428FFC_mC *local_Ci;
    S_00428FFC_mC *local_8h;
    int local_4i;

    local_4i = 0;
    if (arg1) {
        local_Ci = arg1->f30;
        if ((u32)(int)arg1->f54 < *(int *)local_Ci) {
            arg1->f4C = 0;
            arg1->f50 = 0;
            arg1->f8C = 0;
            arg1->f54 = (S_00428FFC_mC *)*(int *)local_Ci;
        }
        if (arg0 > (int)arg1->f50) {
            local_1Cj = func_006A1035((S_006A118A_C *)*(int *)((char *)*(int *)((char *)arg1 + 44) + 8));
            local_8h = local_1Cj;
            local_8h->f30 = arg1;
            *(int *)local_8h = (int)arg1->f8C;
            arg1->f8C = local_8h;
            local_8h->f08 = 0.0f;
            local_8h->f0C = 0.0f;
            local_8h->f18 = 0.0f;
            if (arg0 > 32) {
                local_10 = arg0;
                local_20i = func_006A128D(local_10, (S_006A118A_C *)*(int *)((char *)*(int *)((char *)arg1 + 44) + 12));
                local_14b = local_20i;
                *(int *)((char *)local_8h + 20) = (int)local_14b;
                local_8h->f20 = (S_00428FFC_mC *)((int)local_14b + local_10 * 128);
            } else {
                local_10 = 32;
                local_24k = func_006A128D(local_10, (S_006A118A_C *)*(int *)((char *)*(int *)((char *)arg1 + 44) + 12));
                local_14b = local_24k;
                *(int *)((char *)local_8h + 20) = (int)local_14b;
                local_8h->f20 = (S_00428FFC_mC *)((int)local_14b + 0x1000);
            }
            if (arg0 > 512) {
                local_18e = local_8h->f20;
                func_0066DA87(local_10, (S_0066DA87_C *)local_18e);
            } else {
                local_8h->f20 = arg1->f6C;
            }
            *(ListPlace *)((char *)local_8h + 16) = *(ListPlace *)((char *)local_8h + 20);
            *(ListPlace *)((char *)local_8h + 28) = *(ListPlace *)((char *)local_8h + 32);
            *(ListPlace *)((char *)arg1 + 128) = *(ListPlace *)((char *)local_8h + 16);
            *(ListPlace *)((char *)arg1 + 132) = *(ListPlace *)((char *)local_8h + 28);
            arg1->f50 = (int *)local_10;
        }
        local_8h = arg1->f8C;
        *(int *)((char *)local_8h + 8) += arg0;
        *(int *)((char *)arg1 + 76) += arg0;
        *(int *)((char *)arg1 + 80) -= arg0;
        *(ListPlace *)((char *)arg1 + 112) = *(ListPlace *)((char *)arg1 + 128);
        *(ListPlace *)((char *)arg1 + 116) = *(ListPlace *)((char *)arg1 + 132);
        arg1->f78 = (u8 *)arg1->f88;
        if (arg0 > 1) {
            *(int *)((char *)arg1 + 128) += (int)arg1->f64 * arg0;
            *(int *)((char *)arg1 + 132) += (int)arg1->f68 * arg0;
            *(int *)((char *)local_8h + 12) += (int)arg1->f5C * arg0;
            *(int *)((char *)local_8h + 24) += (int)arg1->f60 * arg0;
        } else {
            *(int *)((char *)arg1 + 128) += (int)arg1->f64;
            *(int *)((char *)arg1 + 132) += (int)arg1->f68;
            *(int *)((char *)local_8h + 12) += (int)arg1->f5C;
            *(int *)((char *)local_8h + 24) += (int)arg1->f60;
        }
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0066E408 ff7 func_0066E408 */
void func_0066E408(S_0066E408_8 *arg0)
{
    if (arg0) {
        arg0->f70 += arg0->f64;
    }
}

/* @draft 0x0066E425 ff7 func_0066E425 */
void func_0066E425(S_00428FFC_mC *arg0)
{
    S_0066E425_m3C *local_3Cn;
    S_0066E425_m38 *local_38g;
    S_0066E425_m34 *local_34i;
    S_0066E425_m30 *local_30f;
    S_0066E425_m2C *local_2Cj;
    S_0066E425_m28 *local_28;
    S_0066E425_m24 *local_24e;
    S_0066E425_m30 *local_20b;
    int local_1Cf;
    float local_18p;
    float local_14a;
    float local_10n;
    float local_Cj;
    int local_8h;
    int local_4i;

    local_4i = 2;
    if (func_0066DC3B(local_4i, arg0)) {
        local_14a = 300.0f;
        local_18p = 300.0f;
        local_1Cf = 0x3e4ccccd;
        local_Cj = 100.0f;
        local_10n = 100.0f;
        local_8h = -0xffff80;
        local_20b = (S_0066E425_m30 *)arg0->f70;
        local_20b->f00 = *(int *)&local_14a;
        local_20b->f04 = *(int *)&local_18p;
        local_20b->f08 = local_1Cf;
        local_20b->f0C = 0x3f800000;
        local_20b->f10 = local_8h;
        local_20b->f14 = -0x1000000;
        local_8h = -0xff8000;
        local_24e = (S_0066E425_m24 *)((int)arg0->f70 + 32);
        local_24e->f00 = *(int *)&local_14a;
        local_24e->f04 = local_18p + local_10n;
        local_24e->f08 = local_1Cf;
        local_24e->f0C = 0x3f800000;
        local_24e->f10 = local_8h;
        local_24e->f14 = -0x1000000;
        local_8h = -0x800000;
        local_28 = (S_0066E425_m28 *)((int)arg0->f70 + 64);
        local_28->f00 = local_14a + local_Cj;
        local_28->f04 = *(int *)&local_18p;
        local_28->f08 = local_1Cf;
        local_28->f0C = 0x3f800000;
        local_28->f10 = local_8h;
        local_28->f14 = -0x1000000;
        local_8h = -0x7f7f80;
        local_2Cj = (S_0066E425_m2C *)((int)arg0->f70 + 96);
        local_2Cj->f00 = local_14a + local_Cj;
        local_2Cj->f04 = local_18p + local_10n;
        local_2Cj->f08 = local_1Cf;
        local_2Cj->f0C = 0x3f800000;
        local_2Cj->f10 = local_8h;
        local_2Cj->f14 = -0x1000000;
        *(int *)((char *)arg0 + 112) += (int)arg0->f40;
        local_14a += 50.0f;
        local_18p += 50.0f;
        local_8h = -0xff0100;
        local_30f = (S_0066E425_m30 *)arg0->f70;
        local_30f->f00 = *(int *)&local_14a;
        local_30f->f04 = *(int *)&local_18p;
        local_30f->f08 = local_1Cf;
        local_30f->f0C = 0x3f800000;
        local_30f->f10 = local_8h;
        local_30f->f14 = -0x1000000;
        local_34i = (S_0066E425_m34 *)((int)arg0->f70 + 32);
        local_34i->f00 = *(int *)&local_14a;
        local_34i->f04 = local_18p + local_10n;
        local_34i->f08 = local_1Cf;
        local_34i->f0C = 0x3f800000;
        local_34i->f10 = local_8h;
        local_34i->f14 = -0x1000000;
        local_38g = (S_0066E425_m38 *)((int)arg0->f70 + 64);
        local_38g->f00 = local_14a + local_Cj;
        local_38g->f04 = *(int *)&local_18p;
        local_38g->f08 = local_1Cf;
        local_38g->f0C = 0x3f800000;
        local_38g->f10 = local_8h;
        local_38g->f14 = -0x1000000;
        local_3Cn = (S_0066E425_m3C *)((int)arg0->f70 + 96);
        local_3Cn->f00 = local_14a + local_Cj;
        local_3Cn->f04 = local_18p + local_10n;
        local_3Cn->f08 = local_1Cf;
        local_3Cn->f0C = 0x3f800000;
        local_3Cn->f10 = local_8h;
        local_3Cn->f14 = -0x1000000;
        func_0066E00A(arg0, func_00675C8B());
        func_0066DFF5((S_0066EFC8_8 *)arg0);
    }
}

/* @draft 0x0066E706 ff7 func_0066E706 */
void func_0066E706(S_00428FFC_mC *arg0)
{
    S_0066E706_m7C *local_7Cl;
    S_0066E706_m78 *local_78i;
    S_0066E706_m74 *local_74j;
    S_0066E706_m70 *local_70;
    S_0066E706_m6C *local_6Cj;
    S_0066E706_m68 *local_68h;
    S_0066E706_m64 *local_64h;
    S_0066E706_m70 *local_60e;
    S_0066E706_m5C *local_5Ch;
    S_0066E706_m58 *local_58f;
    S_0066E706_m54 *local_54f;
    S_0066E706_m70 *local_50c;
    S_0066E706_m4C *local_4Cf;
    S_0066E706_m48 *local_48d;
    S_0066E706_m44 *local_44d;
    S_0066E706_m70 *local_40b;
    float local_3Ce;
    int local_38b;
    float local_34c;
    int local_30p;
    float local_2Cc;
    float local_28a;
    float local_24a;
    float local_20n;
    u8 local_1Ca;
    float local_18o;
    float local_14o;
    int local_10l;
    u8 local_Ck;
    u8 local_8i;
    int local_4i;

    local_4i = 4;
    if (func_0066DC3B(local_4i, arg0)) {
        local_28a = 100.0f;
        local_2Cc = 200.0f;
        local_30p = 0x3e4ccccd;
        local_38b = 0x3f800000;
        local_20n = 100.0f;
        local_24a = 100.0f;
        local_14o = 0.0f;
        local_18o = 0.0f;
        local_34c = 1.0f;
        local_3Ce = 1.0f;
        local_10l = -0xffff01;
        local_40b = (S_0066E706_m70 *)arg0->f70;
        local_40b->f00 = *(int *)&local_28a;
        local_40b->f04 = *(int *)&local_2Cc;
        local_40b->f08 = local_30p;
        local_40b->f0C = 0x3f800000;
        local_40b->f10 = local_10l;
        local_40b->f14 = -0x1000000;
        local_40b->f18 = *(int *)&local_14o;
        local_40b->f1C = *(int *)&local_18o;
        local_10l = -0xff0100;
        local_44d = (S_0066E706_m44 *)((int)arg0->f70 + 32);
        local_44d->f00 = *(int *)&local_28a;
        local_44d->f04 = local_2Cc + local_24a;
        local_44d->f08 = local_30p;
        local_44d->f0C = 0x3f800000;
        local_44d->f10 = local_10l;
        local_44d->f14 = -0x1000000;
        local_44d->f18 = *(int *)&local_14o;
        local_44d->f1C = local_18o + local_3Ce;
        local_10l = -0x10000;
        local_48d = (S_0066E706_m48 *)((int)arg0->f70 + 64);
        local_48d->f00 = local_28a + local_20n;
        local_48d->f04 = *(int *)&local_2Cc;
        local_48d->f08 = local_30p;
        local_48d->f0C = 0x3f800000;
        local_48d->f10 = local_10l;
        local_48d->f14 = -0x1000000;
        local_48d->f18 = local_14o + local_34c;
        local_48d->f1C = *(int *)&local_18o;
        local_10l = -1;
        local_4Cf = (S_0066E706_m4C *)((int)arg0->f70 + 96);
        local_4Cf->f00 = local_28a + local_20n;
        local_4Cf->f04 = local_2Cc + local_24a;
        local_4Cf->f08 = local_30p;
        local_4Cf->f0C = 0x3f800000;
        local_4Cf->f10 = local_10l;
        local_4Cf->f14 = -0x1000000;
        local_4Cf->f18 = local_14o + local_34c;
        local_4Cf->f1C = local_18o + local_3Ce;
        *(int *)((char *)arg0 + 112) += (int)arg0->f40;
        local_28a += 50.0f;
        local_2Cc += 50.0f;
        local_10l = -0xff0100;
        local_50c = (S_0066E706_m70 *)arg0->f70;
        local_50c->f00 = *(int *)&local_28a;
        local_50c->f04 = *(int *)&local_2Cc;
        local_50c->f08 = local_30p;
        local_50c->f0C = 0x3f800000;
        local_50c->f10 = local_10l;
        local_50c->f14 = -0x1000000;
        local_50c->f18 = *(int *)&local_14o;
        local_50c->f1C = *(int *)&local_18o;
        local_54f = (S_0066E706_m54 *)((int)arg0->f70 + 32);
        local_54f->f00 = *(int *)&local_28a;
        local_54f->f04 = local_2Cc + local_24a;
        local_54f->f08 = local_30p;
        local_54f->f0C = 0x3f800000;
        local_54f->f10 = local_10l;
        local_54f->f14 = -0x1000000;
        local_54f->f18 = *(int *)&local_14o;
        local_54f->f1C = local_18o + local_3Ce;
        local_58f = (S_0066E706_m58 *)((int)arg0->f70 + 64);
        local_58f->f00 = local_28a + local_20n;
        local_58f->f04 = *(int *)&local_2Cc;
        local_58f->f08 = local_30p;
        local_58f->f0C = 0x3f800000;
        local_58f->f10 = -0xffff01;
        local_58f->f14 = -0x1000000;
        local_58f->f18 = local_14o + local_34c;
        local_58f->f1C = *(int *)&local_18o;
        local_5Ch = (S_0066E706_m5C *)((int)arg0->f70 + 96);
        local_5Ch->f00 = local_28a + local_20n;
        local_5Ch->f04 = local_2Cc + local_24a;
        local_5Ch->f08 = local_30p;
        local_5Ch->f0C = 0x3f800000;
        local_5Ch->f10 = -0xffff01;
        local_5Ch->f14 = -0x1000000;
        local_5Ch->f18 = local_14o + local_34c;
        local_5Ch->f1C = local_18o + local_3Ce;
        *(int *)((char *)arg0 + 112) += (int)arg0->f40;
        local_28a += 50.0f;
        local_2Cc += 50.0f;
        local_Ck = 128;
        local_1Ca = 0;
        local_8i = 0;
        local_10l = -0xffff01;
        local_60e = (S_0066E706_m70 *)arg0->f70;
        local_60e->f00 = *(int *)&local_28a;
        local_60e->f04 = *(int *)&local_2Cc;
        local_60e->f08 = local_30p;
        local_60e->f0C = 0x3f800000;
        local_60e->f10 = local_10l;
        local_60e->f14 = -0x1000000;
        local_60e->f18 = *(int *)&local_14o;
        local_60e->f1C = *(int *)&local_18o;
        local_10l = -0xff0100;
        local_64h = (S_0066E706_m64 *)((int)arg0->f70 + 32);
        local_64h->f00 = *(int *)&local_28a;
        local_64h->f04 = local_2Cc + local_24a;
        local_64h->f08 = local_30p;
        local_64h->f0C = 0x3f800000;
        local_64h->f10 = local_10l;
        local_64h->f14 = -0x1000000;
        local_64h->f18 = *(int *)&local_14o;
        local_64h->f1C = local_18o + local_3Ce;
        local_10l = -0x10000;
        local_68h = (S_0066E706_m68 *)((int)arg0->f70 + 64);
        local_68h->f00 = local_28a + local_20n;
        local_68h->f04 = *(int *)&local_2Cc;
        local_68h->f08 = local_30p;
        local_68h->f0C = 0x3f800000;
        local_68h->f10 = local_10l;
        local_68h->f14 = -0x1000000;
        local_68h->f18 = local_14o + local_34c;
        local_68h->f1C = *(int *)&local_18o;
        local_10l = -1;
        local_6Cj = (S_0066E706_m6C *)((int)arg0->f70 + 96);
        local_6Cj->f00 = local_28a + local_20n;
        local_6Cj->f04 = local_2Cc + local_24a;
        local_6Cj->f08 = local_30p;
        local_6Cj->f0C = 0x3f800000;
        local_6Cj->f10 = local_10l;
        local_6Cj->f14 = -0x1000000;
        local_6Cj->f18 = local_14o + local_34c;
        local_6Cj->f1C = local_18o + local_3Ce;
        *(int *)((char *)arg0 + 112) += (int)arg0->f40;
        local_28a += 50.0f;
        local_2Cc += 50.0f;
        local_10l = -0xffff01;
        local_70 = (S_0066E706_m70 *)arg0->f70;
        local_70->f00 = *(int *)&local_28a;
        local_70->f04 = *(int *)&local_2Cc;
        local_70->f08 = local_30p;
        local_70->f0C = 0x3f800000;
        local_70->f10 = local_10l;
        local_70->f14 = -0x1000000;
        local_70->f18 = *(int *)&local_14o;
        local_70->f1C = *(int *)&local_18o;
        local_10l = -0xff0100;
        local_74j = (S_0066E706_m74 *)((int)arg0->f70 + 32);
        local_74j->f00 = *(int *)&local_28a;
        local_74j->f04 = local_2Cc + local_24a;
        local_74j->f08 = local_30p;
        local_74j->f0C = 0x3f800000;
        local_74j->f10 = local_10l;
        local_74j->f14 = -0x1000000;
        local_74j->f18 = *(int *)&local_14o;
        local_74j->f1C = local_18o + local_3Ce;
        local_10l = -0x10000;
        local_78i = (S_0066E706_m78 *)((int)arg0->f70 + 64);
        local_78i->f00 = local_28a + local_20n;
        local_78i->f04 = *(int *)&local_2Cc;
        local_78i->f08 = local_30p;
        local_78i->f0C = 0x3f800000;
        local_78i->f10 = local_10l;
        local_78i->f14 = -0x1000000;
        local_78i->f18 = local_14o + local_34c;
        local_78i->f1C = *(int *)&local_18o;
        local_10l = -1;
        local_7Cl = (S_0066E706_m7C *)((int)arg0->f70 + 96);
        local_7Cl->f00 = local_28a + local_20n;
        local_7Cl->f04 = local_2Cc + local_24a;
        local_7Cl->f08 = local_30p;
        local_7Cl->f0C = 0x3f800000;
        local_7Cl->f10 = local_10l;
        local_7Cl->f14 = -0x1000000;
        local_7Cl->f18 = local_14o + local_34c;
        local_7Cl->f1C = local_18o + local_3Ce;
        func_0066E00A(arg0, func_00675C8B());
        func_0066DFF5((S_0066EFC8_8 *)arg0);
    }
}

/* @draft 0x0066EE1E ff7 func_0066EE1E */
void func_0066EE1E(S_00428FFC_mC *arg0)
{
    S_0066EE1E_m3C *local_3Cn;
    S_0066EE1E_m38 *local_38g;
    S_0066EE1E_m34 *local_34i;
    float local_30f;
    int local_2Cj;
    float local_28;
    int local_24e;
    float local_20b;
    float local_1Cf;
    float local_18p;
    float local_14a;
    float local_10n;
    float local_Cj;
    int local_8h;
    int local_4i;

    local_4i = 1;
    if (func_0066DC3B(local_4i, arg0)) {
        local_1Cf = 200.0f;
        local_20b = 100.0f;
        local_24e = 0x3e4ccccd;
        local_2Cj = 0x3f800000;
        local_14a = 100.0f;
        local_18p = 100.0f;
        local_Cj = 0.0f;
        local_10n = 0.0f;
        local_28 = 1.0f;
        local_30f = 1.0f;
        local_8h = -0xffff01;
        local_34i = (S_0066EE1E_m34 *)arg0->f70;
        local_34i->f00 = *(int *)&local_1Cf;
        local_34i->f04 = *(int *)&local_20b;
        local_34i->f08 = local_24e;
        local_34i->f0C = 0x3f800000;
        local_34i->f10 = local_8h;
        local_34i->f14 = -0x1000000;
        local_34i->f18 = *(int *)&local_Cj;
        local_34i->f1C = *(int *)&local_10n;
        local_8h = -0xff0100;
        local_38g = (S_0066EE1E_m38 *)((int)arg0->f70 + 32);
        local_38g->f00 = *(int *)&local_1Cf;
        local_38g->f04 = local_20b + local_18p;
        local_38g->f08 = local_24e;
        local_38g->f0C = 0x3f800000;
        local_38g->f10 = local_8h;
        local_38g->f14 = -0x1000000;
        local_38g->f18 = *(int *)&local_Cj;
        local_38g->f1C = local_10n + local_30f;
        local_8h = -0x10000;
        local_3Cn = (S_0066EE1E_m3C *)((int)arg0->f70 + 64);
        local_3Cn->f00 = local_1Cf + local_14a;
        local_3Cn->f04 = *(int *)&local_20b;
        local_3Cn->f08 = local_24e;
        local_3Cn->f0C = 0x3f800000;
        local_3Cn->f10 = local_8h;
        local_3Cn->f14 = -0x1000000;
        local_3Cn->f18 = local_Cj + local_28;
        local_3Cn->f1C = *(int *)&local_10n;
        func_0066E00A(arg0, func_00675C8B());
        func_0066DFF5((S_0066EFC8_8 *)arg0);
    }
}

/* @draft 0x0066EFC8 ff7 func_0066EFC8 */
void func_0066EFC8(S_0066EFC8_8 *arg0)
{
    int local_88h;
    int local_84h;
    int local_80j;
    int local_7Cm;
    S_0066EFC8_m78 *local_78f;
    S_0066EFC8_m74 *local_74g;
    S_0066EFC8_m70 *local_70h;
    S_0066EFC8_m6C *local_6Ck;
    S_0066EFC8_m68 *local_68e;
    S_0066EFC8_m64 *local_64e;
    S_0066EFC8_m60 *local_60f;
    S_0066EFC8_m6C *local_5Ci;
    S_0066EFC8_m58 *local_58c;
    S_0066EFC8_m54 *local_54c;
    S_0066EFC8_m50 *local_50d;
    S_0066EFC8_m6C *local_4Cg;
    S_0066EFC8_m48 *local_48d;
    S_0066EFC8_m44 *local_44a;
    S_0066EFC8_m40 *local_40b;
    S_0066EFC8_m6C *local_3Cf;
    int local_38b;
    float local_34p;
    int local_30p;
    float local_2Cd;
    int local_28a;
    int local_24n;
    float local_20n;
    float local_1C;
    float local_18o;
    float local_14;
    float local_10l;
    float local_Cl;
    int local_8i;
    int local_4i;

    if (arg0->f00 != 17) {
        if (0) {
            local_28a = 280;
            local_24n = 0x3f666666;
            local_30p = 0x3f800000;
            local_14 = 32.0f;
            local_18o = 32.0f;
            local_Cl = 0.0f;
            local_10l = 0.0f;
            local_2Cd = 0.25f;
            local_34p = 0.5f;
            local_20n = 0.0f;
            for (local_4i = 0; local_4i < 14; local_4i++) {
                local_1C = 0.0f;
                for (local_38b = 0; local_38b < 20; local_38b++) {
                    if (func_0066DC3B(1, (S_00428FFC_mC *)arg0)) {
                        local_8i = -0xffff01;
                        local_3Cf = arg0->f70;
                        local_3Cf->f00 = *(int *)&local_1C;
                        local_3Cf->f04 = *(int *)&local_20n;
                        local_3Cf->f08 = local_24n;
                        local_3Cf->f0C = 0x3f800000;
                        local_3Cf->f10 = local_8i;
                        local_3Cf->f14 = -0x1000000;
                        local_3Cf->f18 = *(int *)&local_Cl;
                        local_3Cf->f1C = *(int *)&local_10l;
                        local_8i = -0xff0100;
                        local_40b = (S_0066EFC8_m40 *)((int)arg0->f70 + 32);
                        local_40b->f00 = *(int *)&local_1C;
                        local_40b->f04 = local_20n + local_18o;
                        local_40b->f08 = local_24n;
                        local_40b->f0C = 0x3f800000;
                        local_40b->f10 = local_8i;
                        local_40b->f14 = -0x1000000;
                        local_40b->f18 = *(int *)&local_Cl;
                        local_40b->f1C = local_10l + local_34p;
                        local_8i = -0x10000;
                        local_44a = (S_0066EFC8_m44 *)((int)arg0->f70 + 64);
                        local_44a->f00 = local_1C + local_14;
                        local_44a->f04 = *(int *)&local_20n;
                        local_44a->f08 = local_24n;
                        local_44a->f0C = 0x3f800000;
                        local_44a->f10 = local_8i;
                        local_44a->f14 = -0x1000000;
                        local_44a->f18 = local_Cl + local_2Cd;
                        local_44a->f1C = *(int *)&local_10l;
                        local_8i = -1;
                        local_48d = (S_0066EFC8_m48 *)((int)arg0->f70 + 96);
                        local_48d->f00 = local_1C + local_14;
                        local_48d->f04 = local_20n + local_18o;
                        local_48d->f08 = local_24n;
                        local_48d->f0C = 0x3f800000;
                        local_48d->f10 = local_8i;
                        local_48d->f14 = -0x1000000;
                        local_48d->f18 = local_Cl + local_2Cd;
                        local_48d->f1C = local_10l + local_34p;
                    }
                    local_1C += 32.0f;
                }
                local_20n += 32.0f;
            }
            func_0066E00A((S_00428FFC_mC *)arg0, func_00675C8B());
            func_0066DFF5(arg0);
            local_28a = 280;
            local_20n = 0.0f;
            for (local_4i = 0; local_4i < 14; local_4i++) {
                local_1C = 0.0f;
                for (local_38b = 0; local_38b < 20; local_38b++) {
                    if (func_0066DC3B(1, (S_00428FFC_mC *)arg0)) {
                        local_8i = -0xffff01;
                        local_4Cg = arg0->f70;
                        local_4Cg->f00 = *(int *)&local_1C;
                        local_4Cg->f04 = *(int *)&local_20n;
                        local_4Cg->f08 = local_24n;
                        local_4Cg->f0C = 0x3f800000;
                        local_4Cg->f10 = local_8i;
                        local_4Cg->f14 = -0x1000000;
                        local_4Cg->f18 = *(int *)&local_Cl;
                        local_4Cg->f1C = *(int *)&local_10l;
                        local_8i = -0xff0100;
                        local_50d = (S_0066EFC8_m50 *)((int)arg0->f70 + 32);
                        local_50d->f00 = *(int *)&local_1C;
                        local_50d->f04 = local_20n + local_18o;
                        local_50d->f08 = local_24n;
                        local_50d->f0C = 0x3f800000;
                        local_50d->f10 = local_8i;
                        local_50d->f14 = -0x1000000;
                        local_50d->f18 = *(int *)&local_Cl;
                        local_50d->f1C = local_10l + local_34p;
                        local_8i = -0x10000;
                        local_54c = (S_0066EFC8_m54 *)((int)arg0->f70 + 64);
                        local_54c->f00 = local_1C + local_14;
                        local_54c->f04 = *(int *)&local_20n;
                        local_54c->f08 = local_24n;
                        local_54c->f0C = 0x3f800000;
                        local_54c->f10 = local_8i;
                        local_54c->f14 = -0x1000000;
                        local_54c->f18 = local_Cl + local_2Cd;
                        local_54c->f1C = *(int *)&local_10l;
                        local_8i = -1;
                        local_58c = (S_0066EFC8_m58 *)((int)arg0->f70 + 96);
                        local_58c->f00 = local_1C + local_14;
                        local_58c->f04 = local_20n + local_18o;
                        local_58c->f08 = local_24n;
                        local_58c->f0C = 0x3f800000;
                        local_58c->f10 = local_8i;
                        local_58c->f14 = -0x1000000;
                        local_58c->f18 = local_Cl + local_2Cd;
                        local_58c->f1C = local_10l + local_34p;
                    }
                    local_1C += 32.0f;
                }
                local_20n += 32.0f;
            }
            func_0066E00A((S_00428FFC_mC *)arg0, func_00675C8B());
            func_0066DFF5(arg0);
        } else {
            local_28a = 280;
            if (func_0066DC3B(local_28a, (S_00428FFC_mC *)arg0)) {
                *arg0->f78 = 0;
                arg0->f7C = 0;
                local_24n = 0x3f666666;
                local_30p = 0x3f800000;
                local_14 = 32.0f;
                local_18o = 32.0f;
                local_Cl = 0.0f;
                local_10l = 0.0f;
                local_2Cd = 0.25f;
                local_34p = 0.5f;
                local_20n = 0.0f;
                for (local_4i = 0; local_4i < 14; local_4i++) {
                    local_1C = 0.0f;
                    for (local_38b = 0; local_38b < 20; local_38b++) {
                        local_8i = -0x10000;
                        local_8i = -0xff0100;
                        local_8i = -0xffff01;
                        local_8i = -1;
                        local_5Ci = arg0->f70;
                        local_5Ci->f00 = *(int *)&local_1C;
                        local_5Ci->f04 = *(int *)&local_20n;
                        local_5Ci->f08 = local_24n;
                        local_5Ci->f0C = 0x3f800000;
                        local_5Ci->f10 = local_8i;
                        local_5Ci->f14 = -0x1000000;
                        local_5Ci->f18 = *(int *)&local_Cl;
                        local_5Ci->f1C = *(int *)&local_10l;
                        local_60f = (S_0066EFC8_m60 *)((int)arg0->f70 + 32);
                        local_60f->f00 = *(int *)&local_1C;
                        local_60f->f04 = local_20n + local_18o;
                        local_60f->f08 = local_24n;
                        local_60f->f0C = 0x3f800000;
                        local_60f->f10 = local_8i;
                        local_60f->f14 = -0x1000000;
                        local_60f->f18 = *(int *)&local_Cl;
                        local_60f->f1C = local_10l + local_34p;
                        local_64e = (S_0066EFC8_m64 *)((int)arg0->f70 + 64);
                        local_64e->f00 = local_1C + local_14;
                        local_64e->f04 = *(int *)&local_20n;
                        local_64e->f08 = local_24n;
                        local_64e->f0C = 0x3f800000;
                        local_64e->f10 = local_8i;
                        local_64e->f14 = -0x1000000;
                        local_64e->f18 = local_Cl + local_2Cd;
                        local_64e->f1C = *(int *)&local_10l;
                        local_68e = (S_0066EFC8_m68 *)((int)arg0->f70 + 96);
                        local_68e->f00 = local_1C + local_14;
                        local_68e->f04 = local_20n + local_18o;
                        local_68e->f08 = local_24n;
                        local_68e->f0C = 0x3f800000;
                        local_68e->f10 = local_8i;
                        local_68e->f14 = -0x1000000;
                        local_68e->f18 = local_Cl + local_2Cd;
                        local_68e->f1C = local_10l + local_34p;
                        *(int *)((char *)arg0 + 112) += arg0->f40;
                        local_1C += 32.0f;
                    }
                    local_20n += 32.0f;
                }
                func_0066E00A((S_00428FFC_mC *)arg0, func_00675C8B());
                func_0066DFF5(arg0);
            }
            local_28a = 280;
            if (func_0066DC3B(local_28a, (S_00428FFC_mC *)arg0)) {
                local_20n = 0.0f;
                for (local_4i = 0; local_4i < 14; local_4i++) {
                    local_1C = 0.0f;
                    for (local_38b = 0; local_38b < 20; local_38b++) {
                        local_8i = -0x10000;
                        local_8i = -0xff0100;
                        local_8i = -0xffff01;
                        local_8i = -1;
                        local_6Ck = arg0->f70;
                        local_6Ck->f00 = *(int *)&local_1C;
                        local_6Ck->f04 = *(int *)&local_20n;
                        local_6Ck->f08 = local_24n;
                        local_6Ck->f0C = 0x3f800000;
                        local_6Ck->f10 = local_8i;
                        local_6Ck->f14 = -0x1000000;
                        local_6Ck->f18 = *(int *)&local_Cl;
                        local_6Ck->f1C = *(int *)&local_10l;
                        local_70h = (S_0066EFC8_m70 *)((int)arg0->f70 + 32);
                        local_70h->f00 = *(int *)&local_1C;
                        local_70h->f04 = local_20n + local_18o;
                        local_70h->f08 = local_24n;
                        local_70h->f0C = 0x3f800000;
                        local_70h->f10 = local_8i;
                        local_70h->f14 = -0x1000000;
                        local_70h->f18 = *(int *)&local_Cl;
                        local_70h->f1C = local_10l + local_34p;
                        local_74g = (S_0066EFC8_m74 *)((int)arg0->f70 + 64);
                        local_74g->f00 = local_1C + local_14;
                        local_74g->f04 = *(int *)&local_20n;
                        local_74g->f08 = local_24n;
                        local_74g->f0C = 0x3f800000;
                        local_74g->f10 = local_8i;
                        local_74g->f14 = -0x1000000;
                        local_74g->f18 = local_Cl + local_2Cd;
                        local_74g->f1C = *(int *)&local_10l;
                        local_78f = (S_0066EFC8_m78 *)((int)arg0->f70 + 96);
                        local_78f->f00 = local_1C + local_14;
                        local_78f->f04 = local_20n + local_18o;
                        local_78f->f08 = local_24n;
                        local_78f->f0C = 0x3f800000;
                        local_78f->f10 = local_8i;
                        local_78f->f14 = -0x1000000;
                        local_78f->f18 = local_Cl + local_2Cd;
                        local_78f->f1C = local_10l + local_34p;
                        *(int *)((char *)arg0 + 112) += arg0->f40;
                        local_1C += 32.0f;
                    }
                    local_20n += 32.0f;
                }
                func_0066E00A((S_00428FFC_mC *)arg0, func_00675C8B());
                func_0066DFF5(arg0);
            }
        }
    } else {
        local_84h = 0;
        for (local_7Cm = 0; local_7Cm < 14; local_7Cm++) {
            local_80j = 0;
            for (local_88h = 0; local_88h < 20; local_88h++) {
                func_00672936(local_80j, local_84h, 0, 0, (S_00428FFC_mC *)arg0);
                local_80j += 32;
            }
            local_84h += 32;
        }
        func_0066093A((int)arg0, func_00675C8B());
        func_00671090(arg0);
        func_006710B8((S_00428FFC_mC *)arg0);
        local_84h = 0;
        for (local_7Cm = 0; local_7Cm < 14; local_7Cm++) {
            local_80j = 0;
            for (local_88h = 0; local_88h < 20; local_88h++) {
                func_00672936(local_80j, local_84h, 0, 0, (S_00428FFC_mC *)arg0);
                local_80j += 32;
            }
            local_84h += 32;
        }
        func_0066093A((int)arg0, func_00675C8B());
        func_00671090(arg0);
        func_006710B8((S_00428FFC_mC *)arg0);
    }
}
