#include "game.h"

/* A colour that is copied as a record. */
struct ColorWord {
    int word;
};

/* @draft 0x00688010 ff7 func_00688010 */
S_00428FFC_mC *func_00688010(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = D_00DA426C;
    D_00DA426C = 0;
    return local_4i;
}

/* @draft 0x0068802D ff7 func_0068802D */
void func_0068802D(S_006889C5_10 *arg0)
{
    int local_10i;
    u16 *local_Cd;
    S_006889C5_m4 *local_8e;
    S_0040AA70_m8 *local_4i;

    if (arg0) {
        if (arg0->f0C) {
            local_4i = func_00675C8B();
            local_Cd = arg0->f08;
            local_8e = arg0->f0C;
            for (local_10i = 0; local_10i < arg0->f00; local_10i++) {
                if (*local_Cd & 0x800) {
                    func_00670A45((int *)((int)local_8e + 4));
                    func_0069E774((int *)((int)local_8e + 8));
                } else {
                    if (*local_Cd & 0x100) {
                        func_0066FE43(local_8e->f08);
                    }
                    func_00673DF3((int *)((int)local_8e + 4), local_4i);
                }
                local_Cd += 10;
                local_8e++;
            }
            func_0065F610((int)arg0->f0C, "C:\\lib\\src\\graphics\\render.cpp", 58);
            if (arg0->f20) {
                *arg0->f20 = 0;
            }
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\render.cpp", 66);
    }
}

/* @draft 0x0068813E ff7 func_0068813E */
void func_0068813E(int *arg0)
{
    if (arg0 && *arg0) {
        func_0068802D((S_006889C5_10 *)*arg0);
        *arg0 = 0;
    }
}

/* WHAT IT DOES: makes the textures for the records of a list.
 * HOW: A record for the whole list and an entry of 12 bytes for each texture are made. For every
 *      record of 20 bytes the options are translated from its flags and from arg6. Flag 0x800
 *      loads the name in f04 through func_00670A6F with the kind that the flags 0x1000, 0x400 and
 *      0x40 choose, and flag 0x200 the name in f08 through func_0069E796. Without it the name in
 *      f04 is loaded by func_0067412A, and flag 0x100 loads the second name and ties it to the
 *      first texture. The kind of the entry is raised by 4 when the low three bits of the flags
 *      are 0 to 3.
 * Entry: arg0, arg1 and arg5 are kept in the list. arg2 the path the names belong to. arg3 the
 *      number of records. arg4 the records. arg6 the options for all of them.
 * Exit: the list, also in D_00DA426C, or 0 when there was no memory. */
/* @implements 0x00688168 ff7 func_00688168 */
S_00428FFC_mC *func_00688168(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5, S_00688168_20 *arg6)
{
    int local_168m[50];
    S_00428FFC_mC *local_A0p;
    int local_9Cj;
    int local_98d;
    S_00428FFC_mC *local_94b;
    int local_90c;
    S_00673C7E_8 *local_8Cc;
    S_00688168_m88 *local_88a;
    S_00428FFC_mC *local_84o;
    int local_80m[29];
    S_0040AA70_m8 *local_Cj;
    int local_8h;
    S_00428FFC_mC *local_4i;

    local_8h = 1;
    local_4i = func_0065FA29(1, 36, "C:\\lib\\src\\graphics\\render.cpp", 85);
    if (local_4i) {
        *(int *)((char *)local_4i + 4) = (int)arg2;
        *(int *)local_4i = (int)arg3;
        *(int *)((char *)local_4i + 8) = (int)arg4;
        *(int *)((char *)local_4i + 16) = (int)arg0;
        *(int *)((char *)local_4i + 20) = (int)arg1;
        local_4i->f20 = arg5;
        *(int *)((char *)local_4i + 12) = (int)func_0065FA29(*(int *)local_4i, 12, "C:\\lib\\src\\graphics\\render.cpp", 97);
        if (*(int *)((char *)local_4i + 12)) {
            local_Cj = func_00675C8B();
            local_8Cc = (S_00673C7E_8 *)(int)local_80m;
            local_88a = (S_00688168_m88 *)arg4;
            local_84o = (S_00428FFC_mC *)*(int *)((char *)local_4i + 12);
            for (local_90c = 0; local_90c < *(int *)local_4i; local_90c++) {
                func_00673C7E(local_8Cc);
                local_8Cc->f24 = arg2;
                *(Block16 *)((char *)local_8Cc + 64) = *(Block16 *)((char *)arg6 + 12);
                local_8Cc->f14 = 0;
                if (local_88a->f00 & 0x10) {
                    local_8Cc->f14 = (S_00428FFC_mC *)1;
                }
                if (local_88a->f00 & 0x20) {
                    local_8Cc->f10 = (S_00428FFC_mC *)1;
                }
                if (local_88a->f00 & 0x8000) {
                    local_8Cc->f50 |= 1;
                    if (local_88a->f0C) {
                        local_8Cc->f54 = local_88a->f0C;
                    } else {
                        *(ColorWord *)&local_8Cc->f54 = *(ColorWord *)&arg6->f08;
                    }
                }
                local_94b = local_Cj->f910;
                if (arg6) {
                    if (arg6->f04) {
                        local_8Cc->f18 = arg6->f04;
                    }
                    if (arg6->f00) {
                        local_94b = arg6->f00;
                    }
                }
                if (local_Cj->fA60 == 1) {
                    *(int *)((char *)local_8Cc + 88) |= 1;
                    *(int *)((char *)local_8Cc + 88) |= 2;
                }
                local_8Cc->f38 = (float)local_88a->f02;
                func_00673D79(local_88a->f00 & 7, local_8Cc);
                if (local_88a->f00 & 8) {
                    local_8Cc->f1C |= 1;
                }
                if (local_88a->f00 & 0x80) {
                    local_8Cc->f00 |= 0x2000000;
                }
                if (local_88a->f00 & 0x800) {
                    if (local_88a->f00 & 0x2000) {
                        local_98d = 1;
                    } else {
                        local_98d = 0;
                    }
                    if (local_88a->f00 & 0x1000) {
                        local_84o->f00 = 3e-45f;
                        if (local_88a->f04) {
                            local_8Cc->f2C |= 2;
                            if (local_88a->f00 & 0x400) {
                                if (local_88a->f00 & 0x40) {
                                    *(int *)((char *)local_84o + 4) = (int)func_00670A6F(local_98d, 6, local_8Cc, (char *)local_88a->f04, local_94b);
                                } else {
                                    *(int *)((char *)local_84o + 4) = (int)func_00670A6F(local_98d, 4, local_8Cc, (char *)local_88a->f04, local_94b);
                                }
                            } else if (local_88a->f00 & 0x40) {
                                *(int *)((char *)local_84o + 4) = (int)func_00670A6F(local_98d, 14, local_8Cc, (char *)local_88a->f04, local_94b);
                            } else {
                                *(int *)((char *)local_84o + 4) = (int)func_00670A6F(local_98d, 12, local_8Cc, (char *)local_88a->f04, local_94b);
                            }
                        }
                    } else {
                        local_84o->f00 = 1e-45f;
                        if (local_88a->f04) {
                            if (local_88a->f00 & 0x400) {
                                if (local_88a->f00 & 0x40) {
                                    *(int *)((char *)local_84o + 4) = (int)func_00670A6F(local_98d, 7, local_8Cc, (char *)local_88a->f04, local_94b);
                                } else {
                                    *(int *)((char *)local_84o + 4) = (int)func_00670A6F(local_98d, 5, local_8Cc, (char *)local_88a->f04, local_94b);
                                }
                            } else if (local_88a->f00 & 0x40) {
                                *(int *)((char *)local_84o + 4) = (int)func_00670A6F(local_98d, 15, local_8Cc, (char *)local_88a->f04, local_94b);
                            } else {
                                *(int *)((char *)local_84o + 4) = (int)func_00670A6F(local_98d, 13, local_8Cc, (char *)local_88a->f04, local_94b);
                            }
                        }
                    }
                    if (local_88a->f00 & 0x200 && local_88a->f08) {
                        *(int *)((char *)local_84o + 8) = (int)func_0069E796(local_88a->f08, local_8Cc);
                    }
                } else {
                    local_84o->f00 = 0.0f;
                    if (local_88a->f04) {
                        *(int *)((char *)local_84o + 4) = (int)func_0067412A(local_8Cc, local_88a->f04, local_Cj);
                    }
                    if (local_88a->f08 && local_88a->f00 & 0x100) {
                        local_9Cj = 0;
                        if (local_8Cc && local_8Cc->f24) {
                            func_0068E8DD((S_0067D642_8 *)((int)local_8Cc + 64), (s8 *)local_8Cc->f24, (u8 *)(int)local_168m);
                        }
                        *(int *)((char *)local_84o + 8) = (int)func_0066FE56(1, local_9Cj, local_88a->f08, local_8Cc, local_Cj);
                        if (local_8Cc && local_8Cc->f24) {
                            func_0068E8DD((S_0067D642_8 *)((int)local_8Cc + 64), (s8 *)(int)local_168m, 0);
                        }
                        local_A0p = (S_00428FFC_mC *)*(int *)((char *)local_84o + 4);
                        if (local_A0p && *(int *)((char *)local_A0p + 4)) {
                            *(int *)((char *)*(int *)((char *)local_A0p + 4) + 160) = *(int *)((char *)local_84o + 8);
                        }
                    }
                }
                switch (local_88a->f00 & 7) {
                case 0:
                case 1:
                case 2:
                case 3:
                    *(int *)local_84o += 4;
                }
                *(int *)&local_88a += 20;
                *(int *)&local_84o += 12;
            }
            local_8h = 0;
        }
    }
    if (local_8h) {
        func_0068802D((S_006889C5_10 *)local_4i);
        local_4i = 0;
    }
    D_00DA426C = local_4i;
    return local_4i;
}

/* @draft 0x00688905 ff7 func_00688905 */
P_00824EA0 *func_00688905(int arg0, S_00688945_C *arg1)
{
    P_00824EA0 *local_4i;

    local_4i = 0;
    if (arg1 && arg1->f0C) {
        local_4i = arg1->f0C[arg0].f04;
        arg1->f18 = arg1->f1C;
    }
    return local_4i;
}

/* @draft 0x00688945 ff7 func_00688945 */
P_00824EA0 *func_00688945(int arg0, S_00688945_C *arg1)
{
    P_00824EA0 *local_4i;

    local_4i = 0;
    if (arg1 && arg1->f0C) {
        local_4i = arg1->f0C[arg0].f04;
        arg1->f18 = arg1->f1C;
    }
    return local_4i;
}

/* @draft 0x00688985 ff7 func_00688985 */
P_00824EA0 *func_00688985(int arg0, S_00688945_C *arg1)
{
    P_00824EA0 *local_4i;

    local_4i = 0;
    if (arg1 && arg1->f0C) {
        local_4i = arg1->f0C[arg0].f08;
        arg1->f18 = arg1->f1C;
    }
    return local_4i;
}

/* @draft 0x006889C5 ff7 func_006889C5 */
int func_006889C5(int arg0, int arg1, S_006889C5_10 *arg2)
{
    S_0040AA70_m8 *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    u16 *local_Ci;
    int local_8h;
    S_006889C5_m4 *local_4i;

    local_8h = 0;
    if (arg2) {
        local_1Cj = 0;
        local_14b = 0;
        local_18e = arg2->f1C - arg2->f18;
        if (local_18e > 5) {
            local_14b = 1;
            local_8h = 2;
        }
        if (local_14b) {
            switch (arg2->f10) {
            case 0:
                if (local_18e > arg2->f14 + 5) {
                    local_8h = 1;
                }
            }
        } else {
            local_1Cj = 1;
            local_8h = 3;
        }
        if (local_1Cj) {
            local_24k = func_00675C8B();
            local_Ci = arg2->f08;
            local_4i = arg2->f0C;
            for (local_10 = 0; local_10 < arg2->f00; local_10++) {
                local_20i = *local_Ci;
                switch (arg1) {
                case 0:
                    switch (local_4i->f00) {
                    case 0:
                        if (local_20i & 0x4000) {
                            func_0066070A(14, 1, local_24k);
                            func_0068B135(local_4i->f04, local_24k);
                            func_0066070A(14, 0, local_24k);
                        } else {
                            func_0068B135(local_4i->f04, local_24k);
                        }
                        break;
                    case 1:
                        if (local_20i & 0x4000) {
                            func_0066070A(14, 1, local_24k);
                            func_0066093A((int)local_4i->f04, local_24k);
                            func_0066070A(14, 0, local_24k);
                        } else {
                            func_0066093A((int)local_4i->f04, local_24k);
                        }
                        break;
                    case 2:
                        if (local_20i & 0x4000) {
                            func_0066070A(14, 1, local_24k);
                            func_0066E00A(local_4i->f04, local_24k);
                            func_0066070A(14, 0, local_24k);
                        } else {
                            func_0066E00A(local_4i->f04, local_24k);
                        }
                    }
                    break;
                case 1:
                    switch (local_4i->f00) {
                    case 0:
                        break;
                    case 4:
                        if (local_20i & 0x4000) {
                            func_0066070A(14, 1, local_24k);
                            func_0068B135(local_4i->f04, local_24k);
                            func_0066070A(14, 0, local_24k);
                        } else {
                            func_0068B135(local_4i->f04, local_24k);
                        }
                        break;
                    case 5:
                        if (local_20i & 0x4000) {
                            func_0066070A(14, 1, local_24k);
                            func_0066093A((int)local_4i->f04, local_24k);
                            func_0066070A(14, 0, local_24k);
                        } else {
                            func_0066093A((int)local_4i->f04, local_24k);
                        }
                        break;
                    case 6:
                        if (local_20i & 0x4000) {
                            func_0066070A(14, 1, local_24k);
                            func_0066E00A(local_4i->f04, local_24k);
                            func_0066070A(14, 0, local_24k);
                        } else {
                            func_0066E00A(local_4i->f04, local_24k);
                        }
                    }
                }
                local_4i++;
                local_Ci += 10;
            }
        }
        if (arg0) {
            arg2->f1C++;
        }
    }
    return local_8h;
}

/* @draft 0x00688D57 ff7 func_00688D57 */
void func_00688D57(S_00428FFC_mC *arg0)
{
    int local_8a;
    S_006889C5_10 *local_4i;

    if (arg0) {
        for (local_8a = 0; local_8a < *(int *)((char *)arg0 + 4); local_8a++) {
            local_4i = (S_006889C5_10 *)*(int *)((char *)*(int *)((char *)arg0 + 8) + local_8a * 4);
            func_0068802D(local_4i);
            local_4i++;
        }
        func_0067065A((int *)*(int *)((char *)arg0 + 20));
        arg0->f14 = 0.0f;
        func_0068DEBD((S_00428FFC_mC *)*(int *)((char *)arg0 + 24));
        arg0->f18 = 0.0f;
        func_0065F610(*(int *)((char *)arg0 + 16), "C:\\lib\\src\\graphics\\render.cpp", 612);
        func_0065F610(*(int *)((char *)arg0 + 8), "C:\\lib\\src\\graphics\\render.cpp", 613);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\render.cpp", 615);
    }
}

/* @draft 0x00688E28 ff7 func_00688E28 */
S_00428FFC_mC *func_00688E28(S_00428FFC_mC *arg0, S_00428A82_m8 *arg1)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 44, "C:\\lib\\src\\graphics\\render.cpp", 624);
    if (local_4i) {
        local_8a = 0;
        *(int *)((char *)local_4i + 4) = (int)arg0;
        *(int *)((char *)local_4i + 16) = (int)func_0065FA29((int)arg0, 4, "C:\\lib\\src\\graphics\\render.cpp", 630);
        *(int *)((char *)local_4i + 8) = (int)func_0065FA29((int)arg0, 4, "C:\\lib\\src\\graphics\\render.cpp", 631);
        local_4i->f1C = 0.0f;
        if (!*(int *)((char *)local_4i + 16)) {
            local_8a = 1;
        }
        if (!*(int *)((char *)local_4i + 8)) {
            local_8a = 1;
        }
        if (arg1) {
            if (arg1->f00) {
                *(int *)((char *)local_4i + 20) = (int)func_00670767(arg1->f04, arg1->f08, arg1->f0C, arg1->f10, (S_00428FFC_mC *)func_00675C8B());
            } else {
                local_8a = 1;
            }
            if (arg1->f14) {
                *(int *)((char *)local_4i + 24) = (int)func_0068DEEA(arg1->f18);
            } else {
                local_8a = 1;
            }
            *(Block16 *)((char *)local_4i + 28) = *(Block16 *)((char *)arg1 + 28);
        }
        if (local_8a) {
            func_00688D57(local_4i);
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x00688F7B ff7 func_00688F7B */
S_006889C5_10 *func_00688F7B(S_006889C5_10 *arg0, S_00688F7B_C *arg1)
{
    S_006889C5_10 *local_4i;

    local_4i = arg0;
    if (arg0 && arg1) {
        if (arg1->f00 < arg1->f04) {
            arg1->f08[(arg1->f0C > 0 ? (arg1->f0C--, arg1->f10[arg1->f0C]) : arg1->f00)] = (int)arg0;
            arg1->f00++;
        } else {
            func_0068802D(arg0);
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x0068900C ff7 func_0068900C */
void func_0068900C(int arg0, S_006889C5_10 *arg1, S_0068900C_10 *arg2)
{
    if (arg2) {
        func_0068802D(arg1);
        arg2->f08[arg0] = 0;
        arg2->f10[arg2->f0C] = arg0;
        arg2->f0C++;
        arg2->f00--;
    }
}

/* @draft 0x00689061 ff7 func_00689061 */
void func_00689061(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_00670912((S_00428FFC_mC *)*(int *)((char *)arg0 + 20));
        func_0068DF39((S_0068DF39_8 *)*(int *)((char *)arg0 + 24));
    }
}

/* @draft 0x0068908A ff7 func_0068908A */
void func_0068908A(int arg0, int arg1, S_0068900C_10 *arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    S_006889C5_10 *local_8f;
    int local_4i;

    if (arg2) {
        local_10d = 0;
        local_Cf = arg2->f00;
        for (local_14i = 0; local_14i < arg2->f04; local_14i++) {
            local_8f = (S_006889C5_10 *)arg2->f08[local_14i];
            if (local_8f) {
                local_4i = func_006889C5(arg0, arg1, local_8f);
                switch (local_4i) {
                case 0:
                    break;
                case 1:
                    func_0068900C(local_14i, local_8f, arg2);
                }
                local_10d++;
            }
            if (local_10d >= local_Cf) {
                break;
            }
            local_8f++;
        }
    }
}

/* @draft 0x00689141 ff7 func_00689141 */
void func_00689141(int arg0, S_00428FFC_mC *arg1)
{
    int local_8a;
    S_006889C5_10 *local_4i;

    if (arg1) {
        for (local_8a = 0; local_8a < *(int *)((char *)arg1 + 4); local_8a++) {
            local_4i = (S_006889C5_10 *)*(int *)((char *)*(int *)((char *)arg1 + 8) + local_8a * 4);
            if (local_4i && local_4i->f10 == arg0) {
                func_0068900C(local_8a, local_4i, (S_0068900C_10 *)arg1);
            }
            local_4i++;
        }
    }
}

/* @draft 0x006891AD ff7 func_006891AD */
void func_006891AD(S_00688168_20 *arg0)
{
    if (arg0) {
        func_0065FBC2(28, (int)arg0);
        arg0->f08 = -0xdbdbdc;
    }
}

/* @draft 0x006891D0 ff7 func_006891D0 */
void func_006891D0(S_006891F6_10 *arg0)
{
    func_0065FBC2(12, (int)arg0);
    arg0->f00 = 0;
    arg0->f04 = (S_00428FFC_mC *)0x5dc;
}

/* @draft 0x006891F6 ff7 func_006891F6 */
void func_006891F6(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_006891F6_10 *arg2, int *arg3, S_00428FFC_mC *arg4)
{
    int local_24g[7];
    S_00428FFC_mC *local_8;
    S_00688168_20 *local_4i;

    if (!*arg3 && arg4) {
        local_4i = (S_00688168_20 *)(int)local_24g;
        func_006891AD(local_4i);
        local_4i->f00 = (S_00428FFC_mC *)*(int *)((char *)arg4 + 20);
        local_4i->f04 = (S_00428FFC_mC *)*(int *)((char *)arg4 + 24);
        *(Block16 *)((char *)local_4i + 12) = *(Block16 *)((char *)arg4 + 28);
        local_8 = func_00688168(arg2->f00, arg2->f04, arg2->f08, arg0, arg1, (S_00428FFC_mC *)arg3, local_4i);
        *arg3 = (int)func_00688F7B((S_006889C5_10 *)local_8, (S_00688F7B_C *)arg4);
    }
}
