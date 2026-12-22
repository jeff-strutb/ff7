#include "game.h"

/* @draft 0x006ACBD0 ff7 func_006ACBD0 */
void func_006ACBD0(S_006ACD02_8 *arg0, S_0040AA70_m8 *arg1)
{
    S_006A6364_8 *local_24k;
    S_00428FFC_mC *local_20i;
    S_00428FFC_mC *local_1Cj;
    S_00428FFC_mC *local_18e;
    S_00428FFC_mC *local_14b;
    S_00428FFC_mC *local_10;
    S_00680F57_m8 *local_Ci;
    S_00428FFC_mC *local_8h;
    int *local_4i;

    local_Ci = arg1->f944;
    local_8h = arg1->f930;
    local_4i = (int *)((int)local_8h + 56);
    local_10 = local_Ci->f28;
    if (local_10) {
        local_1Cj = local_10->f84;
        local_18e = local_8h->f548FC;
        local_24k = local_8h->f54A60;
        local_14b = (S_00428FFC_mC *)local_4i[(int)local_1Cj->f3C + 2542];
        local_20i = (S_00428FFC_mC *)local_4i[(int)local_1Cj->f40 + 2542];
        if (*(int *)((char *)local_10->f80 + 16)) {
            func_006A7F5E(local_10, local_24k);
        } else {
            func_006A7EDC(local_10, local_24k);
        }
        func_006A4C96(local_14b, (S_005F42BB_m4 *)local_20i, local_18e);
        local_18e->f44 = local_1Cj->f3C;
    }
    func_006A4090(arg0->fA8, local_Ci, (S_006A4090_10 *)((int)local_4i + 340));
}

/* @draft 0x006ACCC8 ff7 func_006ACCC8 */
void func_006ACCC8(S_006ACD02_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_0066079E(local_4i, arg2);
    }
    func_006ACBD0(arg0, arg2);
}

/* @draft 0x006ACD02 ff7 func_006ACD02 */
void func_006ACD02(S_006ACD02_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
    }
    func_006ACBD0(arg0, arg2);
}

/* @draft 0x006ACD3C ff7 func_006ACD3C */
void func_006ACD3C(S_006ACD02_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
    }
    func_006ACBD0(arg0, arg2);
}

/* @draft 0x006ACD76 ff7 func_006ACD76 */
void func_006ACD76(S_006ACD02_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
    }
    func_006ACBD0(arg0, arg2);
}

/* @draft 0x006ACDB0 ff7 func_006ACDB0 */
void func_006ACDB0(int arg0, S_006ACDB0_C *arg1, S_0040AA70_m8 *arg2)
{
    func_006AAC20(0, arg1->f0C, arg1->f20, *arg1->f30 <= 7 ? arg1->f08 : arg1->f08 * 2, arg1->f14, arg2);
}

/* @draft 0x006ACE00 ff7 func_006ACE00 */
void func_006ACE00(S_006ACE00_8 *arg0, S_006ACE00_C *arg1, S_0040AA70_m8 *arg2)
{
    S_006A6364_8 *local_Cb;
    S_00428FFC_mC *local_8;
    int local_4i;

    if (arg0->fA8 & 0x100000) {
        local_8 = arg2->f930;
        local_Cb = local_8->f54A60;
        local_Cb->f13C = local_8->f54A6C;
        local_Cb->f140 = local_8->f54A70;
        if (*arg1->f30 <= 7) {
            local_4i = arg1->f08;
        } else {
            local_4i = arg1->f08 * 2;
        }
        func_006AAC20(0, arg1->f0C, arg1->f20, local_4i, arg1->f14, arg2);
        local_Cb->f13C = local_8->f54A64;
        local_Cb->f140 = local_8->f54A68;
    } else {
        if (*arg1->f30 <= 7) {
            local_4i = arg1->f08;
        } else {
            local_4i = arg1->f08 * 2;
        }
        func_006AAC20(0, arg1->f0C, arg1->f20, local_4i, arg1->f14, arg2);
    }
}

/* @draft 0x006ACF13 ff7 func_006ACF13 */
void func_006ACF13(S_006ACD02_8 *arg0, S_006ACF13_C *arg1, S_0040AA70_m8 *arg2)
{
    int local_4Cl;
    int local_48j[4];
    int local_38g;
    S_00428FFC_mC *local_34i;
    S_006B3A81_m1498 *local_30f;
    int local_2Cj;
    int local_28;
    S_006ACF13_m24 *local_24e;
    int local_20b;
    int local_1Cf;
    S_00428FFC_mC *local_18p;
    S_006B3A81_m1498 *local_14a;
    int local_10n;
    int local_Cj;
    u8 *local_8h;
    int local_4i;

    local_10n = arg0->fA8;
    local_24e = arg1->f30;
    if (arg0->f2C) {
        local_18p = arg0->f34;
        local_8h = arg1->f28;
        local_14a = arg1->f14;
        local_4i = arg1->f08;
        if (arg0->fA8 & 0x1000000) {
            while (local_4i > 0) {
                local_28 = 0;
                local_30f = local_14a;
                local_2Cj = local_24e->f38;
                local_1Cf = local_24e->f3C;
                local_20b = *local_8h;
                local_34i = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_18p + 20) + 140);
                if (local_20b >= 0 && local_20b < *(int *)((char *)local_34i + 12)) {
                } else {
                    local_20b = 0;
                }
                local_38g = local_20b * *(int *)((char *)local_34i + 16);
                local_4Cl = local_30f->f10;
                func_0069A610(local_4Cl, (S_0069A610_C *)(int)local_48j);
                func_006A1622((int)local_48j, local_20b, local_34i);
                func_00687A3F(local_38g, (S_00428FFC_mC *)*(int *)((char *)local_34i + 16), (S_00428FFC_mC *)*(int *)((char *)local_34i + 24), local_38g, (S_00428FFC_mC *)*(int *)((char *)local_18p + 20));
                func_00689A29((S_00428FFC_mC *)local_20b, local_18p);
                func_006ACBD0(arg0, arg2);
                local_8h++;
                local_28++;
                *(int *)&local_14a += local_24e->f38 * local_28 * 32;
                local_4i -= local_28;
                if (local_24e->f00 <= 7) {
                    local_Cj = local_28;
                    func_006AAC20(0, local_2Cj, arg1->f20, local_Cj, local_30f, arg2);
                } else {
                    local_Cj = local_28 * 2;
                    if (local_10n & 0xe0) {
                        if (func_006B3A81(local_10n, local_28, (int)arg1->f20, local_30f, arg2)) {
                        } else {
                            func_006AAC20(0, local_2Cj, arg1->f20, local_Cj, local_30f, arg2);
                        }
                    } else {
                        func_006AAC20(0, local_2Cj, arg1->f20, local_Cj, local_30f, arg2);
                    }
                }
            }
        } else {
            while (local_4i > 0) {
                local_28 = 0;
                local_30f = local_14a;
                local_2Cj = local_24e->f38;
                local_1Cf = local_24e->f3C;
                local_20b = *local_8h;
                func_00689A29((S_00428FFC_mC *)local_20b, local_18p);
                func_006ACBD0(arg0, arg2);
                local_8h++;
                local_28++;
                while (local_28 < local_4i) {
                    if (local_20b == *local_8h) {
                        local_2Cj += local_24e->f38;
                        local_1Cf += local_24e->f3C;
                        local_8h++;
                        local_28++;
                    } else {
                        break;
                    }
                }
                *(int *)&local_14a += local_24e->f38 * local_28 * 32;
                local_4i -= local_28;
                if (local_24e->f00 <= 7) {
                    local_Cj = local_28;
                    func_006AAC20(0, local_2Cj, arg1->f20, local_Cj, local_30f, arg2);
                } else {
                    local_Cj = local_28 * 2;
                    if (local_10n & 0xe0) {
                        if (func_006B3A81(local_10n, local_28, (int)arg1->f20, local_30f, arg2)) {
                        } else {
                            func_006AAC20(0, local_2Cj, arg1->f20, local_Cj, local_30f, arg2);
                        }
                    } else {
                        func_006AAC20(0, local_2Cj, arg1->f20, local_Cj, local_30f, arg2);
                    }
                }
            }
        }
    }
}

/* @draft 0x006AD2B7 ff7 func_006AD2B7 */
void func_006AD2B7(S_006ACD02_8 *arg0, S_006AD2B7_C *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_14i;
    S_00428FFC_mC *local_10d;
    S_006AD2B7_mC *local_Cf;
    S_00428FFC_mC *local_8f;
    S_00428FFC_mC *local_4i;

    local_4i = arg2->f930;
    local_Cf = arg1->f30;
    if (local_Cf->f98) {
        local_8f = local_Cf->f9C;
    } else {
        local_8f = (S_00428FFC_mC *)((int)local_Cf + 160);
    }
    local_10d = (S_00428FFC_mC *)((int)local_4i + 0x27b0);
    func_0066C13D((int)local_8f, (int)arg2 + 0x8d0, (int)local_10d);
    func_006A4C5A(local_8f, local_10d, local_4i->f548FC);
    if (arg0->f2C) {
        local_14i = arg0->f34;
        func_0066079E(local_14i, arg2);
    }
    func_006ACBD0(arg0, arg2);
}

/* @draft 0x006AD36E ff7 func_006AD36E */
void func_006AD36E(int arg0, S_006AD36E_C *arg1, S_0040AA70_m8 *arg2)
{
    func_006AAC20(1, arg1->f0C, arg1->f20, *arg1->f30 <= 7 ? arg1->f08 : arg1->f08 * 2, arg1->f14, arg2);
}

/* @draft 0x006AD3BE ff7 func_006AD3BE */
void func_006AD3BE(S_006ACD02_8 *arg0, S_006AD3BE_C *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_14i;
    S_00428FFC_mC *local_10d;
    S_006AD3BE_mC *local_Cf;
    S_00428FFC_mC *local_8f;
    S_00428FFC_mC *local_4i;

    local_4i = arg2->f930;
    local_Cf = arg1->f30;
    if (local_Cf->f98) {
        local_8f = local_Cf->f9C;
    } else {
        local_8f = (S_00428FFC_mC *)((int)local_Cf + 160);
    }
    local_10d = (S_00428FFC_mC *)((int)local_4i + 0x27b0);
    func_0066C13D((int)local_8f, (int)arg2 + 0x8d0, (int)local_10d);
    func_006A4C5A(local_8f, local_10d, local_4i->f548FC);
    if (arg0->f2C) {
        local_14i = arg0->f34;
        func_006607C6(local_14i, arg2);
    }
    func_006ACBD0(arg0, arg2);
}

/* @draft 0x006AD475 ff7 func_006AD475 */
void func_006AD475(S_006ACD02_8 *arg0, S_006AD475_C *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_14i;
    S_00428FFC_mC *local_10d;
    S_006AD475_mC *local_Cf;
    S_00428FFC_mC *local_8f;
    S_00428FFC_mC *local_4i;

    local_4i = arg2->f930;
    local_Cf = arg1->f30;
    if (local_Cf->f98) {
        local_8f = local_Cf->f9C;
    } else {
        local_8f = (S_00428FFC_mC *)((int)local_Cf + 160);
    }
    local_10d = (S_00428FFC_mC *)((int)local_4i + 0x27b0);
    func_0066C13D((int)local_8f, (int)arg2 + 0x8d0, (int)local_10d);
    func_006A4C5A(local_8f, local_10d, local_4i->f548FC);
    if (arg0->f2C) {
        local_14i = arg0->f34;
        func_006607C6(local_14i, arg2);
    }
    func_006ACBD0(arg0, arg2);
}

/* @draft 0x006AD52C ff7 func_006AD52C */
void func_006AD52C(S_006ACD02_8 *arg0, S_006AD52C_C *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_14i;
    S_00428FFC_mC *local_10d;
    S_006AD52C_mC *local_Cf;
    S_00428FFC_mC *local_8f;
    S_00428FFC_mC *local_4i;

    local_4i = arg2->f930;
    local_Cf = arg1->f30;
    if (local_Cf->f98) {
        local_8f = local_Cf->f9C;
    } else {
        local_8f = (S_00428FFC_mC *)((int)local_Cf + 160);
    }
    local_10d = (S_00428FFC_mC *)((int)local_4i + 0x27b0);
    func_0066C13D((int)local_8f, (int)arg2 + 0x8d0, (int)local_10d);
    func_006A4C5A(local_8f, local_10d, local_4i->f548FC);
    if (arg0->f2C) {
        local_14i = arg0->f34;
        func_006607C6(local_14i, arg2);
    }
    func_006ACBD0(arg0, arg2);
}

/* @draft 0x006AD5E3 ff7 func_006AD5E3 */
void func_006AD5E3(int arg0, S_006AD5E3_C *arg1, S_0040AA70_m8 *arg2)
{
    func_006AAC20(1, arg1->f0C, arg1->f20, *arg1->f30 <= 7 ? arg1->f08 : arg1->f08 * 2, arg1->f14, arg2);
}

/* @draft 0x006AD633 ff7 func_006AD633 */
void func_006AD633(S_006ACD02_8 *arg0, S_006AD633_C *arg1, S_0040AA70_m8 *arg2)
{
    S_006B3A81_m1498 *local_2C;
    int local_28h;
    int local_24f;
    S_006AD633_m20 *local_20g;
    S_00428FFC_mC *local_1Ch;
    int local_18b;
    S_00428FFC_mC *local_14p;
    S_006B3A81_m1498 *local_10a;
    int local_Cj;
    u8 *local_8h;
    int local_4i;

    local_20g = arg1->f30;
    if (arg0->f2C) {
        local_14p = arg0->f34;
        local_8h = arg1->f28;
        local_10a = arg1->f14;
        local_4i = arg1->f08;
        while (local_4i > 0) {
            local_24f = 0;
            local_2C = local_10a;
            local_28h = local_20g->f38;
            local_18b = local_20g->f3C;
            local_1Ch = (S_00428FFC_mC *)*local_8h;
            func_00689A29(local_1Ch, local_14p);
            func_006ACBD0(arg0, arg2);
            local_8h++;
            local_24f++;
            while (local_24f < local_4i) {
                if ((int)local_1Ch == *local_8h) {
                    local_28h += local_20g->f38;
                    local_18b += local_20g->f3C;
                    local_8h++;
                    local_24f++;
                } else {
                    break;
                }
            }
            *(int *)&local_10a += local_20g->f38 * local_24f * 32;
            local_4i -= local_24f;
            if (local_20g->f00 <= 7) {
                local_Cj = local_24f;
            } else {
                local_Cj = local_24f * 2;
            }
            func_006AAC20(1, local_28h, arg1->f20, local_Cj, local_2C, arg2);
        }
    }
}

/* @draft 0x006AD77C ff7 func_006AD77C */
void func_006AD77C(S_006ACD02_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_006B44C5_C *local_Cb;
    S_00680F57_m8 *local_8;
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
    }
    func_006ACBD0(arg0, arg2);
    local_Cb = (S_006B44C5_C *)((int)arg2->f930 + 396);
    local_8 = arg2->f944;
    func_006B44C5(local_8, local_Cb);
}

/* @draft 0x006AD7E6 ff7 func_006AD7E6 */
void func_006AD7E6(S_006ACD02_8 *arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_006B44C5_C *local_Cb;
    S_00680F57_m8 *local_8;
    S_00428FFC_mC *local_4i;

    if (arg0->f2C) {
        local_4i = arg0->f34;
        func_006607C6(local_4i, arg2);
    }
    func_006ACBD0(arg0, arg2);
    local_Cb = (S_006B44C5_C *)((int)arg2->f930 + 396);
    local_8 = arg2->f944;
    func_006B44C5(local_8, local_Cb);
}

/* @draft 0x006AD850 ff7 func_006AD850 */
void func_006AD850(int arg0, S_006AD850_C *arg1, S_006B52DA_18 *arg2)
{
    func_006B52DA(arg1->f0C, arg1->f20, arg1->f08, arg1->f14, arg2);
}

/* @draft 0x006AD87D ff7 func_006AD87D */
void func_006AD87D(int arg0, S_006AD87D_C *arg1, S_006B52DA_18 *arg2)
{
    func_006B52DA(arg1->f0C, arg1->f20, arg1->f08, arg1->f14, arg2);
}
