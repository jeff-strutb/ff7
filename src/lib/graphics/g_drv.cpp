#include "game.h"

/* @draft 0x00660010 ff7 func_00660010 */
int func_00660010(int arg0)
{
    S_0066003E_m8 *local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8a = func_0066667E(local_4i);
    return ((int (*)(int))local_8a->f08)(arg0);
}

/* @draft 0x0066003E ff7 func_0066003E */
void func_0066003E(int arg0)
{
    S_0066003E_m8 *local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8a = func_0066667E(local_4i);
    ((int (*)(int))local_8a->f0C)(arg0);
}

/* @draft 0x0066006C ff7 func_0066006C */
void func_0066006C(S_0040AA70_m8 *arg0)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg0);
    if (arg0->fA48) {
        ((int (*)(int))local_4i->f10)((int)arg0);
    }
}

/* WHAT IT DOES: gives the ratio of height to width of the view.
 * HOW: The viewport in f850 and f854 is used when its width is above 0, otherwise the screen size
 *      in f954 and f958.
 * Entry: arg0 the graphics record.
 * Exit: height divided by width, or 1 when neither width is known. */
/* @implements 0x0066009C ff7 func_0066009C */
float func_0066009C(S_0040AA70_m8 *arg0)
{
    float local_4i;

    local_4i = 1.0f;
    if ((int)arg0->f850 > 0) {
        local_4i = (float)(int)arg0->f854 / ((float)(int)arg0->f850);
    } else if ((int)arg0->f954 > 0) {
        local_4i = (float)(int)arg0->f958 / ((float)(int)arg0->f954);
    }
    return local_4i;
}

/* @draft 0x006600F6 ff7 func_006600F6 */
void func_006600F6(S_0040AA70_m8 *arg0)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg0);
    ((int (*)(int))local_4i->f18)((int)arg0);
}

/* @draft 0x0066011A ff7 func_0066011A */
void func_0066011A(int arg0, int arg1, int arg2, S_0040AA70_m8 *arg3)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg3);
    ((int (*)(int, int, int, int))local_4i->f14)(arg0, arg1, arg2, (int)arg3);
}

/* @draft 0x0066014A ff7 func_0066014A */
void func_0066014A(int arg0, int arg1, int arg2, int arg3, S_0040AA70_m8 *arg4)
{
    S_0066003E_m8 *local_4i;

    arg4->f848 = (S_00428FFC_mC *)arg0;
    arg4->f84C = (S_00428FFC_mC *)arg1;
    arg4->f850 = (S_00428FFC_mC *)arg2;
    arg4->f854 = (S_00428FFC_mC *)arg3;
    arg4->f858 = (S_00428FFC_mC *)(arg0 + arg2 + (-1));
    arg4->f85C = (S_00428FFC_mC *)(arg1 + arg3 + (-1));
    local_4i = func_0066667E(arg4);
    ((int (*)(int, int, int, int, int))local_4i->f1C)(arg0, arg1, arg2, arg3, (int)arg4);
    func_0067C37E(*(int *)((char *)arg4 + 0x99c), arg4->f9A0, *(int *)((char *)arg4 + 0x9a4), *(int *)((char *)arg4 + 0x9a8), *(int *)((char *)arg4 + 0x9ac), (float)(int)arg4->f850, (float)(int)arg4->f854, arg4);
}

/* @draft 0x0066022C ff7 func_0066022C */
void func_0066022C(int arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    *(Block16 *)((char *)local_4i + 40) = *(Block16 *)arg0;
    ((int (*)(int, int))local_4i->f20)(arg0, (int)arg1);
}

/* @draft 0x00660273 ff7 func_00660273 */
S_00428FFC_mC *func_00660273(S_005F42BB_m4 *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00673C7E_8 *arg3, S_0040AA70_m8 *arg4)
{
    S_00660273_m24 *local_24k;
    S_00428FFC_mC *local_20i;
    S_00660273_m1C *local_1Cj;
    S_00428FFC_mC *local_18e;
    S_0066003E_m8 *local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    S_00428FFC_mC *local_4i;

    local_Ci = 0;
    local_8h = 0;
    local_4i = func_0069B7F5();
    if (local_4i) {
        local_14b = func_0066667E(arg4);
        local_4i->f30 = arg2;
        local_4i->fA8 = arg3->f70;
        func_0068DEA0((S_0068DEA0_8 *)((int)local_4i + 20));
        *(int *)((char *)local_4i + 40) = (int)arg4->f300;
        if (arg3->f18) {
            *(int *)((char *)local_4i + 40) = (int)arg3->f18;
        }
        *(int *)((char *)local_4i + 28) = (int)arg3->f10;
        if (!arg1 && (arg2 && (int)arg2->f34 > 0)) {
            *(int *)((char *)local_4i + 16) = (int)arg2->f34;
            local_18e = arg2->f6C;
        } else {
            local_4i->f10 = 1e-45f;
            local_18e = 0;
        }
        if (!arg1 && (arg2 && (int)arg2->f30 > 0)) {
            local_4i->f34 = arg2->f68;
        } else {
            local_4i->f34 = arg1;
        }
        local_4i->f40 = arg0;
        if (arg3->f1C & 1 || arg3->f00 & 0x2000000) {
            local_4i->f5C = func_0065FA29(*(int *)((char *)local_4i + 16), 36, "C:\\lib\\src\\graphics\\g_drv.cpp", 178);
            if (local_4i->f5C) {
                local_4i->f44 = (S_00428FFC_mC *)arg3->f30;
            }
        }
        local_4i->f3C = func_0065FA29(*(int *)((char *)local_4i + 16), 4, "C:\\lib\\src\\graphics\\g_drv.cpp", 186);
        if (((int (*)(int))local_14b->f40)((int)local_4i)) {
            local_Ci = 0;
            arg1 = local_4i->f34;
            for (local_10 = 0; local_10 < *(int *)((char *)local_4i + 16); local_10++) {
                if (arg1) {
                    if ((int)arg3->f20 == 4) {
                    } else {
                        func_00693383(1, arg3->f20, arg1);
                    }
                    if (*(int *)((char *)arg1 + 8) & 0x8000) {
                        if (arg4->f98C) {
                        } else {
                            *(int *)((char *)arg1 + 8) &= ~0x8000;
                        }
                    }
                    if (arg3->f00 & 0x10000000) {
                        arg1->f48 = (S_00428FFC_mC *)1;
                    }
                    if (arg3->f00 & 0x20000000) {
                        arg1->f4C = (S_00428FFC_mC *)1;
                        local_Ci = 1;
                    }
                }
                if (local_4i->f5C) {
                    local_1Cj = (S_00660273_m1C *)((int)local_4i->f5C + local_10 * 36);
                    local_20i = local_4i->f30;
                    if (local_20i) {
                        if ((int)local_20i->f34 > 1) {
                            local_24k = (S_00660273_m24 *)((int)local_20i->f6C + local_10 * 56);
                            local_1Cj->f14 = (S_005F42BB_m4 *)((int)local_20i->f40 + local_24k->f0C * 12);
                            if (local_20i->f74) {
                                local_1Cj->f10 = (S_00428FFC_mC *)((int)local_20i->f74 + local_24k->f0C * 4);
                            }
                        } else {
                            local_1Cj->f14 = local_20i->f40;
                            local_1Cj->f10 = local_20i->f74;
                        }
                    }
                    if (local_18e) {
                        local_1Cj->f04 = (S_00428FFC_mC *)*(int *)((char *)local_18e + 16);
                    } else if (arg2) {
                        local_1Cj->f04 = (S_00428FFC_mC *)*(int *)((char *)arg2 + 12);
                    }
                    if (local_18e && (arg2 && local_18e->f30)) {
                        local_1Cj->f20 = (S_00428FFC_mC *)*(int *)((char *)arg1 + 20);
                        local_1Cj->f1C = (int)arg2->f4C + *(int *)((char *)local_18e + 44) * 8;
                    }
                    if (arg3->f00 & 0x2000000 && local_4i->f5C) {
                        local_1Cj->f18 = func_0069AA9F(local_18e, arg2);
                    }
                }
                if (arg3->f00 & 0x8000000 && arg1) {
                    arg1->f24 = 3e-45f;
                }
                if (arg2) {
                    if (((int (*)(int, int, int, int, int, int, int))local_14b->f44)(local_10, (int)arg0, (int)arg1, (int)local_18e, (int)arg2, (int)local_4i, (int)arg4)) {
                        local_8h = 1;
                    } else {
                        local_8h = 0;
                        break;
                    }
                } else {
                    local_8h = 1;
                }
                if (local_18e) {
                    *(int *)&local_18e += 56;
                }
                if (arg1) {
                    *(int *)&arg1 += 100;
                }
            }
            if (local_Ci && arg2) {
                local_4i->f58 = func_0065FA29(*(int *)((char *)arg2 + 12), 20, "C:\\lib\\src\\graphics\\g_drv.cpp", 346);
            }
        }
    }
    if (!local_8h) {
        func_0069B617(local_4i);
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x006606B3 ff7 func_006606B3 */
void func_006606B3(int arg0, int arg1, int arg2, S_0040AA70_m8 *arg3)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg3);
    ((int (*)(int, int, int, int))local_4i->f48)(arg0, arg1, arg2, (int)arg3);
}

/* @draft 0x006606E3 ff7 func_006606E3 */
void func_006606E3(S_0040AA70_m8 *arg0)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg0);
    ((int (*)(int))local_4i->fEC)((int)arg0);
}

/* @draft 0x0066070A ff7 func_0066070A */
void func_0066070A(int arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg2);
    ((int (*)(int, int, int))local_4i->f64)(arg0, arg1, (int)arg2);
}

/* @draft 0x00660736 ff7 func_00660736 */
void func_00660736(S_0040AA70_m8 *arg0)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg0);
    ((int (*)(int, int))local_4i->f6C)(arg0->f944->fDC, (int)arg0);
}

/* @draft 0x0066076A ff7 func_0066076A */
void func_0066076A(S_0040AA70_m8 *arg0)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg0);
    ((int (*)(int, int))local_4i->f6C)(arg0->f944->fE0, (int)arg0);
}

/* @draft 0x0066079E ff7 func_0066079E */
void func_0066079E(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    ((int (*)(int, int))local_4i->f6C)((int)arg0, (int)arg1);
}

/* @draft 0x006607C6 ff7 func_006607C6 */
void func_006607C6(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    ((int (*)(int, int))local_4i->f70)((int)arg0, (int)arg1);
}

/* @draft 0x006607EE ff7 func_006607EE */
void func_006607EE(int arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    ((int (*)(int, int))local_4i->f74)(arg0, (int)arg1);
}

/* @draft 0x00660816 ff7 func_00660816 */
void func_00660816(int arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    ((int (*)(int, int))local_4i->f68)(arg0, (int)arg1);
}

/* @draft 0x0066083E ff7 func_0066083E */
void func_0066083E(int arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    ((int (*)(int, int))local_4i->f78)(arg0, (int)arg1);
}

/* @draft 0x00660866 ff7 func_00660866 */
void func_00660866(S_0069E1A5_8 *arg0, S_0040AA70_m8 *arg1)
{
    S_0068BA18_10 *local_10i;
    S_0068A349_m50 *local_Cd;
    S_0068173D_8 *local_8e;
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    if (arg0) {
        local_Cd = arg0->f04;
        while (local_Cd) {
            local_8e = local_Cd->f08;
            if (local_8e->f94) {
                local_10i = (S_0068BA18_10 *)((int)local_Cd + 92);
                switch (local_10i->f01) {
                case 0:
                    break;
                case 1:
                    if (local_Cd->f10) {
                        ((int (*)(int))local_10i->f0C)((int)local_Cd + 20);
                    }
                    if (local_Cd->f54) {
                        ((int (*)(int))local_10i->f0C)(local_Cd->f58);
                    }
                }
                func_0068BA18(local_Cd->f04, (S_00428FFC_mC *)local_8e, local_10i);
            }
            ((int (*)(int, int))local_4i->f7C)((int)local_Cd, (int)arg1);
            local_Cd = local_Cd->f00;
        }
    }
}

/* @draft 0x0066093A ff7 func_0066093A */
void func_0066093A(int arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    ((int (*)(int, int))local_4i->f80)(arg0, (int)arg1);
}

/* @draft 0x00660965 ff7 func_00660965 */
void func_00660965(int arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    ((int (*)(int, int))local_4i->f84)(arg0, (int)arg1);
}

/* @draft 0x00660990 ff7 func_00660990 */
int func_00660990(int arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    return ((int (*)(int, int))local_4i->f88)(arg0, (int)arg1);
}

/* @draft 0x006609BB ff7 func_006609BB */
void func_006609BB(S_0040AA70_m8 *arg0)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg0);
    ((int (*)(int))local_4i->f8C)((int)arg0);
}

/* @draft 0x006609E2 ff7 func_006609E2 */
int func_006609E2(int arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, int arg3, S_00428FFC_mC *arg4)
{
    S_0066003E_m8 *local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8a = func_0066667E(local_4i);
    return ((int (*)(int, int, int, int, int))local_8a->f58)(arg0, (int)arg1, (int)arg2, arg3, (int)arg4);
}

/* @draft 0x00660A20 ff7 func_00660A20 */
int func_00660A20(int arg0, S_00660A20_C *arg1)
{
    S_0066003E_m8 *local_14i;
    int local_10d;
    S_0040AA70_m8 *local_Cf;
    S_00428FFC_mC *local_8f;
    int local_4i;

    local_Cf = func_00675C8B();
    local_14i = func_0066667E(local_Cf);
    local_10d = 0;
    local_8f = arg1->f8C;
    if (local_8f) {
        local_4i = arg0 * *(int *)((char *)local_8f + 16);
        local_10d = ((int (*)(int, int, int, int, int))local_14i->f54)(0, *(int *)((char *)local_8f + 16), local_4i, (int)local_8f, (int)arg1);
    }
    return local_10d;
}

/* @draft 0x00660A8B ff7 func_00660A8B */
void func_00660A8B(S_0068376A_m1D8 *arg0, S_0068376A_m1DC *arg1)
{
    S_0066003E_m8 *local_8a;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8a = func_0066667E(local_4i);
    ((int (*)(int, int))local_8a->f60)((int)arg0, (int)arg1);
}
