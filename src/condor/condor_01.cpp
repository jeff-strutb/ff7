#include "game.h"

/* @draft 0x005F4BE0 ff7 func_005F4BE0 */
void func_005F4BE0(S_0040AA70_m8 *arg0)
{
    func_00675C7E(arg0);
}

/* @draft 0x005F4BF1 ff7 func_005F4BF1 */
void func_005F4BF1(void)
{
    func_00675C8B();
}

/* @draft 0x005F4BFB ff7 func_005F4BFB */
void func_005F4BFB(S_0040AA70_m8 *arg0)
{
    func_00675D18(arg0);
}

/* @draft 0x005F4C0C ff7 func_005F4C0C */
void func_005F4C0C(void)
{
    func_00675CD0();
}

/* @draft 0x005F4C16 ff7 func_005F4C16 */
void func_005F4C16(int arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    func_0065FE40((int)D_00CB0498);
    func_0065FE70((int)D_00CB0498, (int)D_00CB04E0, (int)local_10e);
    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
    if (!D_00CB04E8) {
        if (local_8i[0] <= D_00CB0490) {
            while (local_8i[0] < D_00CB0490) {
                func_0065FE40((int)D_00CB0498);
                func_0065FE70((int)D_00CB0498, (int)D_00CB04E0, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_00CB04E8 = 0;
            *(int *)&D_00CB04F0 = 0;
            D_00CB04F4 = 0;
        } else {
            D_00CB04F0 = local_8i[0] - D_00CB0490;
            D_00CB04E8 = 1;
        }
    } else {
        while (D_00CB0490 - D_00CB04F0 > local_8i[0]) {
            func_0065FE40((int)D_00CB0498);
            func_0065FE70((int)D_00CB0498, (int)D_00CB04E0, (int)local_10e);
            local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        }
        D_00CB04E8 = 0;
        *(int *)&D_00CB04F0 = 0;
        D_00CB04F4 = 0;
    }
}

/* @draft 0x005F4D64 ff7 func_005F4D64 */
void func_005F4D64(S_0040AA70_m8 *arg0)
{
    int local_4i;

    if (D_00CADEBC < 4) {
        func_005F5798(arg0);
        if (!D_008F7A48) {
            func_005F4BCA((int)arg0);
        } else {
            if (!D_00CB04E8) {
                func_005F4BCA((int)arg0);
                D_00CB04E8 = 0;
            } else {
                func_005F4C16((int)arg0);
                D_00CB04E8 = 0;
                func_005F55E8(arg0);
                func_005F76BE();
                func_005FAAE0();
                arg0->f40 += 1.0;
                func_0065FE40((int)D_00CB04E0);
                local_4i = func_005FD8C8((S_00663133_8 *)&D_00C53C60[0].f00, (int)D_00C52130);
                func_005F7803(local_4i);
                if (D_00CADEBC >= 4) {
                    return;
                }
                func_005F5798(arg0);
                func_005F4BCA((int)arg0);
            }
            func_005F4C16((int)arg0);
        }
        func_0066006C(arg0);
        func_005F55E8(arg0);
        func_005F76BE();
        func_005FAAE0();
    }
}

/* @draft 0x005F4E81 ff7 func_005F4E81 */
void func_005F4E81(S_0040AA70_m8 *arg0)
{
    if (D_00CADEBC < 4) {
        func_005F5798(arg0);
        if (!D_008F7A48) {
            func_005F4BCA((int)arg0);
        } else {
            if (!D_00CB04E8) {
                func_005F4BCA((int)arg0);
                D_00CB04E8 = 0;
            } else {
                func_005F4C16((int)arg0);
                D_00CB04E8 = 0;
                func_005F55E8(arg0);
                func_005F76BE();
                func_005FAAE0();
                arg0->f40 += 1.0;
                func_0065FE40((int)D_00CB04E0);
                func_006600F6(arg0);
                func_005FD8C8((S_00663133_8 *)&D_00C53C60[0].f00, (int)D_00C52130);
                func_005F7D0B();
                func_005FB6C4();
                func_005FF2AE();
                func_005F81BA();
                arg0->f28 += 1.0;
                func_005F5798(arg0);
                func_005F4BCA((int)arg0);
            }
            func_005F4C16((int)arg0);
        }
        func_0066006C(arg0);
        func_005F55E8(arg0);
        func_005F76BE();
        func_005FAAE0();
    }
}

/* @draft 0x005F4FB2 ff7 func_005F4FB2 */
void func_005F4FB2(S_0040AA70_m8 *arg0)
{
    int local_4i;

    if (D_00CADEBC < 4) {
        func_005F5798(arg0);
        if (!D_008F7A48) {
            func_005F4BCA((int)arg0);
        } else {
            if (!D_00CB04E8) {
                func_005F4BCA((int)arg0);
                D_00CB04E8 = 0;
            } else {
                func_005F4C16((int)arg0);
                D_00CB04E8 = 0;
                func_005F55E8(arg0);
                func_005F76BE();
                func_005FAAE0();
                func_0065FE40((int)D_00CB04E0);
                arg0->f40 += 1.0;
                local_4i = func_005FD8C8((S_00663133_8 *)&D_00C53C60[0].f00, (int)D_00C52130);
                func_005F7803(local_4i);
                if (D_00CADEBC >= 4) {
                    return;
                }
                func_005F5798(arg0);
                func_005F4BCA((int)arg0);
            }
            func_005F4C16((int)arg0);
        }
        func_005F55E8(arg0);
        func_005F76BE();
        func_005FAAE0();
    }
}

/* @draft 0x005F50C3 ff7 func_005F50C3 */
void func_005F50C3(S_005F50C3_8 *arg0)
{
    int local_4i;

    if (arg0->f9B0) {
        srand(arg0->f9B0);
    } else {
        time((int)&local_4i);
        srand(local_4i);
    }
}

/* @draft 0x005F5103 ff7 func_005F5103 */
void func_005F5103(void)
{
    func_00676571();
}

/* @draft 0x005F510D ff7 func_005F510D */
void func_005F510D(int arg0, int arg1)
{
    func_005F4AB3(arg0, arg1);
}

/* @draft 0x005F5122 ff7 func_005F5122 */
void func_005F5122(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11, S_00428FFC_mC *arg12)
{
    S_005F5122_m10 *local_10i;
    S_005F5122_mC *local_Cd;
    S_005F5122_m8 *local_8e;
    S_005F5122_m4 *local_4i;

    if (func_0066DC3B(1, arg12)) {
        *arg12->f78 = arg9;
        arg12->f7C = (S_00428FFC_mC *)arg9;
        local_4i = (S_005F5122_m4 *)arg12->f70;
        local_4i->f00 = (float)arg0;
        local_4i->f04 = (float)arg1;
        local_4i->f08 = arg10;
        local_4i->f0C = 0x3f800000;
        local_4i->f10 = arg8;
        local_4i->f14 = -0x1000000;
        local_4i->f18 = (float)arg4;
        local_4i->f1C = (float)arg5;
        local_8e = (S_005F5122_m8 *)((int)arg12->f70 + 32);
        local_8e->f00 = (float)arg0;
        local_8e->f04 = (float)arg1 + (float)arg3;
        local_8e->f08 = arg10;
        local_8e->f0C = 0x3f800000;
        local_8e->f10 = arg8;
        local_8e->f14 = -0x1000000;
        local_8e->f18 = (float)arg4;
        local_8e->f1C = (float)arg5 + (float)arg7;
        local_Cd = (S_005F5122_mC *)((int)arg12->f70 + 64);
        local_Cd->f00 = (float)arg0 + (float)arg2;
        local_Cd->f04 = (float)arg1;
        local_Cd->f08 = arg10;
        local_Cd->f0C = 0x3f800000;
        local_Cd->f10 = arg8;
        local_Cd->f14 = -0x1000000;
        local_Cd->f18 = (float)arg4 + (float)arg6;
        local_Cd->f1C = (float)arg5;
        local_10i = (S_005F5122_m10 *)((int)arg12->f70 + 96);
        local_10i->f00 = (float)arg0 + (float)arg2;
        local_10i->f04 = (float)arg1 + (float)arg3;
        local_10i->f08 = arg10;
        local_10i->f0C = 0x3f800000;
        local_10i->f10 = arg8;
        local_10i->f14 = -0x1000000;
        local_10i->f18 = (float)arg4 + (float)arg6;
        local_10i->f1C = (float)arg5 + (float)arg7;
    }
}

/* @draft 0x005F52BF ff7 func_005F52BF */
int func_005F52BF(S_0040AA70_m8 *arg0, int arg1)
{
    func_0067C291((int)&arg1, arg0);
    return 1;
}

/* @draft 0x005F52D9 ff7 func_005F52D9 */
int func_005F52D9(S_0040AA70_m8 *arg0, S_006945BB_m4 *arg1, int arg2)
{
    S_00673C7E_8 *local_84g;
    int local_80;
    int local_7Ce;
    S_0069412E_m4 *local_78l;
    int local_74l[29];

    if (!arg1) {
        return 0;
    }
    local_78l = arg1->f20;
    if (!local_78l) {
        local_84g = (S_00673C7E_8 *)(int)local_74l;
        func_00673C7E(local_84g);
        func_00673D79(arg2, local_84g);
        local_7Ce = 0;
        local_80 = arg1->f10;
        local_78l = func_00694FC7(local_80, local_7Ce, arg1, local_84g, arg0);
        if (local_78l) {
            arg1->f20 = local_78l;
        }
    }
    return 1;
}

/* @draft 0x005F5373 ff7 func_005F5373 */
S_00428FFC_mC *func_005F5373(int arg0, int arg1, int arg2, S_0040AA70_m8 *arg3)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_8a = 0;
    local_4i = func_00691BF5(local_8a, arg0);
    if (local_4i) {
        func_00692002(arg1, (int)local_4i, arg2, (int)arg3);
        func_0069250D(1, local_4i);
    }
    return local_4i;
}

/* @draft 0x005F53C6 ff7 func_005F53C6 */
S_0069412E_m4 *func_005F53C6(int arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2, S_006908CE_m8 *arg3)
{
    S_0069412E_m4 *local_4i;

    local_4i = func_0069412E(arg0, 0, arg1, arg2);
    if (local_4i) {
        func_005F556A(0, arg3, local_4i);
        local_4i->f28 = 0;
    }
    return local_4i;
}

/* @draft 0x005F540C ff7 func_005F540C */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_006908CE_m8 *func_005F540C(S_00428FFC_mC *arg0)
{
    int local_408;
    int local_404h[64];
    int local_304g[64];
    int local_204c[64];
    int local_104c[64];
    S_006908CE_m8 *local_4i;

    local_4i = 0;
    _splitpath((int)arg0, (int)&local_408, (int)local_304g, (int)local_404h, (int)local_204c);
    strcpy((char *)(int)local_204c, D_008F7AB0);
    strcpy((char *)(int)local_104c, (char *)(int)&local_408);
    strcat((char *)(int)local_104c, (char *)(int)local_304g);
    strcat((char *)(int)local_104c, (char *)(int)local_404h);
    strcat((char *)(int)local_104c, (char *)(int)local_204c);
    if (func_00690C4C(arg0, (S_00428FFC_mC *)(int)local_104c)) {
        local_4i = func_00690A46((S_00428FFC_mC *)(int)local_104c);
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Passes its three arguments on to func_0069456D.
 * HOW: A plain call. Each empty if (0) is a test the compiler left out: no code of it is left,
 *      only a gap in the order the registers are used.
 * Entry: the three arguments of func_0069456D.
 * Exit: nothing. */
/* @implements 0x005F556A ff7 func_005F556A */
void func_005F556A(int arg0, S_006908CE_m8 *arg1, S_0069412E_m4 *arg2)
{
    if (0) {
        /* left out by the compiler */
    }
    func_0069456D(arg0, arg1, arg2);
}

/* @draft 0x005F5583 ff7 func_005F5583 */
S_0069412E_m4 *func_005F5583(int arg0, S_006908CE_m8 *arg1, int arg2, S_0040AA70_m8 *arg3, int arg4, int arg5)
{
    S_00428FFC_mC *local_8a;
    S_0069412E_m4 *local_4i;

    local_4i = 0;
    local_8a = func_005F5373(arg4, arg5, arg2, arg3);
    if (local_8a) {
        local_4i = func_005F53C6(arg0, local_8a, arg3, arg1);
    }
    return local_4i;
}

/* @draft 0x005F55D3 ff7 func_005F55D3 */
void func_005F55D3(S_00663133_8 *arg0, S_00660F25_C *arg1)
{
    func_00660F25(arg0, arg1);
}

/* @draft 0x005F55E8 ff7 func_005F55E8 */
void func_005F55E8(S_0040AA70_m8 *arg0)
{
    u16 local_8a;
    u16 local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        func_006710B8((S_00428FFC_mC *)D_00C51DEC[local_4i].f00);
        D_00C51DEC[local_4i].f04 = 0;
    }
    for (local_4i = 0; local_4i < 13; local_4i++) {
        if (D_00C51C00[local_4i].f04) {
            func_006710B8((S_00428FFC_mC *)D_00C51C00[local_4i].f00);
            D_00C51C00[local_4i].f04 = 0;
        }
    }
    for (local_4i = 0; local_4i < 7; local_4i++) {
        if (D_00C51E30[local_4i].f30) {
            for (local_8a = 0; local_8a < 4; local_8a++) {
                if (*(int *)((char *)D_00C51E30 + local_4i * 56 + local_8a * 12 + 4)) {
                    func_006710B8((S_00428FFC_mC *)*(int *)((char *)D_00C51E30 + local_4i * 56 + local_8a * 12));
                    *(int *)((char *)D_00C51E30 + local_4i * 56 + local_8a * 12 + 4) = 0;
                }
            }
        }
    }
    func_00666863(arg0);
    func_00666880(arg0);
}

/* @draft 0x005F5798 ff7 func_005F5798 */
void func_005F5798(S_0040AA70_m8 *arg0)
{
    u16 local_18i;
    u16 local_14e;
    int local_10a[2];
    int local_8i[2];

    if (D_00CB04E8) {
    } else {
        func_0065FE40((int)local_10a);
        if (D_00C53C90 == 14) {
        } else {
            func_00660990(0, arg0);
            func_0066070A(2, 0, arg0);
            func_0066070A(16, 0, arg0);
            for (local_14e = 0; local_14e < 8; local_14e++) {
                if (D_00C51DEC[local_14e].f04) {
                    func_0066E00A((S_00428FFC_mC *)D_00C51DEC[local_14e].f00, arg0);
                }
            }
            func_0066070A(16, 1, arg0);
            func_0066070A(2, 1, arg0);
            func_00601957(arg0, D_00C6695C);
            D_00CAE338 = 0;
            func_006020FE(arg0, D_00C6695C);
            func_0066070A(2, 0, arg0);
            for (local_14e = 0; local_14e < 13; local_14e++) {
                if (!D_00C51C00[local_14e].f08 && (D_00C51C00[local_14e].f04 && D_00C51C00[local_14e].f00)) {
                    func_0066093A(D_00C51C00[local_14e].f00, arg0);
                }
            }
            for (local_14e = 0; local_14e < 7; local_14e++) {
                if (D_00C51E30[local_14e].f30 && !D_00C51E30[local_14e].f34) {
                    for (local_18i = 0; local_18i < 4; local_18i++) {
                        if (*(int *)((char *)D_00C51E30 + local_14e * 56 + local_18i * 12 + 4)) {
                            func_0066093A(*(int *)((char *)D_00C51E30 + local_14e * 56 + local_18i * 12), arg0);
                        }
                    }
                }
            }
            func_00660965(1, arg0);
            func_0066070A(2, 0, arg0);
            for (local_14e = 0; local_14e < 13; local_14e++) {
                if (D_00C51C00[local_14e].f08 == 1 && (D_00C51C00[local_14e].f04 && D_00C51C00[local_14e].f00)) {
                    func_0066093A(D_00C51C00[local_14e].f00, arg0);
                }
            }
            for (local_14e = 0; local_14e < 7; local_14e++) {
                if (D_00C51E30[local_14e].f30 && D_00C51E30[local_14e].f34 == 1) {
                    for (local_18i = 0; local_18i < 4; local_18i++) {
                        if (*(int *)((char *)D_00C51E30 + local_14e * 56 + local_18i * 12 + 4)) {
                            func_0066093A(*(int *)((char *)D_00C51E30 + local_14e * 56 + local_18i * 12), arg0);
                        }
                    }
                }
            }
            func_006609BB(arg0);
            func_0065FE40((int)local_8i);
            if (arg0->f794) {
                func_0065FE70((int)local_8i, (int)local_10a, (int)arg0->f794 + 160);
            }
        }
    }
}
