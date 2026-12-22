#include "game.h"

/* @draft 0x00673C50 ff7 func_00673C50 */
int func_00673C50(void)
{
    return D_00902EE0;
}

/* @draft 0x00673C5A ff7 func_00673C5A */
void func_00673C5A(int arg0)
{
    D_00902EE0 = arg0;
}

/* @draft 0x00673C67 ff7 func_00673C67 */
int func_00673C67(void)
{
    return D_00902EE4;
}

/* @draft 0x00673C71 ff7 func_00673C71 */
void func_00673C71(int arg0)
{
    D_00902EE4 = arg0;
}

/* @draft 0x00673C7E ff7 func_00673C7E */
void func_00673C7E(S_00673C7E_8 *arg0)
{
    if (arg0) {
        func_0065FBC2(116, (int)arg0);
        arg0->f00 = func_00673C67();
        arg0->f04 = 1;
        arg0->f08 = func_00673C50();
        arg0->f0C = 1;
        arg0->f10 = (S_00428FFC_mC *)2;
        arg0->f14 = 0;
        arg0->f20 = (S_00428FFC_mC *)4;
        arg0->f34 = 0;
        arg0->f38 = 1.0f;
        arg0->f40 = 0;
        arg0->f3C = 1;
    }
}

/* @draft 0x00673D06 ff7 func_00673D06 */
void func_00673D06(int arg0, S_00673C7E_8 *arg1)
{
    if (arg1) {
        func_0065FBC2(116, (int)arg1);
        arg1->f04 = 1;
        arg1->f08 = func_00673C50();
        arg1->f0C = 1;
        arg1->f14 = (S_00428FFC_mC *)1;
        arg1->f20 = (S_00428FFC_mC *)arg0;
        arg1->f1C = 1;
        arg1->f34 = 0;
        arg1->f38 = 1.0f;
        arg1->f3C = 1;
    }
}

/* @draft 0x00673D79 ff7 func_00673D79 */
void func_00673D79(int arg0, S_00673C7E_8 *arg1)
{
    if (arg1) {
        arg1->f20 = (S_00428FFC_mC *)arg0;
    }
}

/* @draft 0x00673D8D ff7 func_00673D8D */
void func_00673D8D(int *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        func_0067BD46((S_0067BD46_8 *)*arg0);
        if (arg0[1]) {
            func_0069DB1F((S_0065F610_mD8 *)arg0[1], arg1);
            func_0069B617((S_00428FFC_mC *)arg0[1]);
        }
        func_006926B5((S_006926B5_8 *)arg0[2]);
        func_0065F610((int)arg0, "C:\\lib\\src\\polygon\\rsd.cpp", 113);
    }
}

/* @draft 0x00673DF3 ff7 func_00673DF3 */
void func_00673DF3(int *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0 && *arg0) {
        func_00673D8D((int *)*arg0, arg1);
        *arg0 = 0;
    }
}

/* @draft 0x00673E21 ff7 func_00673E21 */
S_00428FFC_mC *func_00673E21(S_00428FFC_mC *arg0, S_00673C7E_8 *arg1, S_00428FFC_mC *arg2, S_0040AA70_m8 *arg3)
{
    S_00428FFC_mC *local_1C4f;
    S_00428FFC_mC *local_1C0c;
    S_00428FFC_mC *local_1BCg;
    s8 *local_1B8a;
    int local_1B4b;
    int local_1B0p[50];
    int local_E8l[50];
    S_00428FFC_mC *local_20b;
    S_00691ECD_8 *local_1Cf;
    int local_18p;
    int local_14a;
    S_00428FFC_mC *local_10n;
    int local_Cj;
    int local_8h;
    S_00428FFC_mC *local_4i;

    local_18p = 1;
    local_14a = func_00673C50();
    local_8h = 0x3f800000;
    local_Cj = 1;
    local_1Cf = 0;
    if (arg1) {
        local_18p = arg1->f04;
        local_14a = arg1->f08;
        local_8h = *(int *)((char *)arg1 + 56);
        local_Cj = (int)arg1->f14;
        local_1Cf = (S_00691ECD_8 *)((int)arg1 + 28);
        if (arg1->f24) {
            func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), (s8 *)arg1->f24, (u8 *)(int)local_E8l);
        }
    }
    local_4i = 0;
    local_20b = func_0065FA29(1, 12, "C:\\lib\\src\\polygon\\rsd.cpp", 162);
    if (local_20b) {
        if (arg0) {
            local_10n = arg0;
        } else {
            local_10n = func_00692856((S_0067D642_8 *)((int)arg1 + 64), arg2);
            if (local_10n) {
                if (func_00693045(arg1, local_8h, (S_006926B5_8 *)local_10n)) {
                } else {
                    func_006926B5((S_006926B5_8 *)local_10n);
                    local_10n = 0;
                    local_1B4b = (int)D_00D80CE0;
                    local_1B8a = (s8 *)D_00D80CE4;
                    if (arg1->f24) {
                        local_1B4b = (int)D_00902F20;
                        local_1B8a = (s8 *)arg1->f24;
                    }
                    sprintf((int)local_1B0p, (int)"ERROR: COULD NOT LOAD RSD DATA %s%s%s\n", (int)local_1B8a, local_1B4b, (int)arg2);
                    func_006648F0((char *)(int)local_1B0p);
                    func_00673DF3((int *)(int)&local_20b, arg3);
                }
            }
        }
        if (local_10n) {
            *(int *)((char *)local_20b + 8) = (int)local_10n;
            if (local_10n) {
                local_1C0c = 0;
                local_1BCg = 0;
                if (arg1->f0C) {
                    local_1C0c = func_0067BE1C((S_00428FFC_mC *)local_Cj);
                    if (local_1C0c) {
                        local_1C4f = func_00679A70();
                        if (local_1C4f) {
                            func_006606B3(0, (int)local_1C4f, (int)local_1C0c, arg3);
                        }
                    }
                }
                *(int *)local_20b = (int)local_1C0c;
                if (*(int *)((char *)local_10n + 28) > 0) {
                    func_00695399((S_00428FFC_mC *)*(int *)local_10n->f20);
                    func_00691ECD(local_1Cf, (S_00428FFC_mC *)*(int *)local_10n->f20, (int)arg3);
                    func_00691F5D(arg1, (S_00428FFC_mC *)*(int *)((char *)local_10n + 12), (int *)*(int *)((char *)local_10n + 24), (S_00428FFC_mC *)*(int *)local_10n->f20, arg3);
                    local_4i = func_00660273((S_005F42BB_m4 *)local_1C0c, local_1BCg, (S_00428FFC_mC *)*(int *)local_10n->f20, arg1, arg3);
                    if (local_4i) {
                        *(int *)((char *)local_20b + 4) = (int)local_4i;
                        func_0069DAF5((S_00428FFC_mC *)*(int *)((char *)local_20b + 4), arg3);
                        *(int *)local_4i = local_18p;
                        if (local_Cj > 0) {
                            local_4i->f14 = 1e-45f;
                        }
                    }
                }
            }
        }
    }
    if (arg1 && arg1->f24) {
        func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), (s8 *)(int)local_E8l, 0);
    }
    return local_20b;
}

/* @draft 0x0067412A ff7 func_0067412A */
S_00428FFC_mC *func_0067412A(S_00673C7E_8 *arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2)
{
    return func_00673E21(0, arg0, arg1, arg2);
}

/* @draft 0x00674145 ff7 func_00674145 */
void func_00674145(int arg0, S_00674145_C *arg1)
{
    if (arg1 && arg1->f04) {
        *arg1->f04 = arg0;
    }
}

/* @draft 0x00674164 ff7 func_00674164 */
void func_00674164(int *arg0, S_0040AA70_m8 *arg1)
{
    int *local_4i;

    if (arg0) {
        local_4i = (int *)*arg0;
        if (local_4i) {
            if (*local_4i) {
            } else {
                func_006606B3(0, (int)arg1->f2FC, (int)local_4i, arg1);
            }
        }
    }
}

/* @draft 0x006741A6 ff7 func_006741A6 */
void func_006741A6(int arg0, int *arg1, S_0040AA70_m8 *arg2)
{
    int local_4i;

    if (arg1) {
        local_4i = *arg1;
        if (local_4i) {
            func_006606B3(0, arg0, local_4i, arg2);
        }
    }
}

/* @draft 0x006741D8 ff7 func_006741D8 */
void func_006741D8(int arg0, int arg1, int arg2, int *arg3)
{
    if (arg3) {
        func_0067C0DE(arg0, arg1, arg2, (S_0067C0B1_10 *)*arg3);
    }
}

/* @draft 0x006741FD ff7 func_006741FD */
void func_006741FD(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    func_0068CC07(arg0, (S_00428FFC_mC *)*(int *)((char *)arg1 + 4));
}

/* @draft 0x00674215 ff7 func_00674215 */
void func_00674215(S_00428FFC_mC *arg0)
{
    func_0068CE59((S_00428FFC_mC *)*(int *)((char *)arg0 + 4));
}

/* @draft 0x00674229 ff7 func_00674229 */
S_00428FFC_mC *func_00674229(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_0065FBC2(16, (int)arg0);
    } else {
        arg0 = func_0065FA29(1, 16, "C:\\lib\\src\\polygon\\rsd.cpp", 377);
    }
    if (arg0) {
        arg0->f00 = 1e-45f;
    }
    return arg0;
}

/* @draft 0x0067426F ff7 func_0067426F */
void func_0067426F(S_0067426F_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_4i;

    if (arg0) {
        if (arg0->f04) {
            for (local_4i = 0; local_4i < arg0->f00; local_4i++) {
                func_00673D8D((int *)arg0->f04[local_4i], arg1);
            }
            func_0065F610((int)arg0->f04, "C:\\lib\\src\\polygon\\rsd.cpp", 402);
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\polygon\\rsd.cpp", 405);
    }
}

/* @draft 0x006742EC ff7 func_006742EC */
S_00428FFC_mC *func_006742EC(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 8, "C:\\lib\\src\\polygon\\rsd.cpp", 413);
    if (local_4i) {
        *(int *)((char *)local_4i + 4) = (int)func_0065FA29((int)arg0, 4, "C:\\lib\\src\\polygon\\rsd.cpp", 416);
        if (*(int *)((char *)local_4i + 4)) {
            *(int *)local_4i = (int)arg0;
        } else {
            func_0067426F((S_0067426F_8 *)local_4i, arg1);
            local_4i = 0;
        }
    }
    return local_4i;
}

/* @draft 0x0067435E ff7 func_0067435E */
S_00428FFC_mC *func_0067435E(S_0067435E_8 *arg0, S_00673C7E_8 *arg1, S_0040AA70_m8 *arg2)
{
    S_005F42BB_m4 *local_F8b;
    S_005F42BB_m4 *local_F4o;
    S_005F42BB_m4 *local_F0p;
    S_005F42BB_m4 *local_ECp;
    S_00428FFC_mC *local_E8k;
    S_005F42BB_m4 *local_E4l;
    S_00428FFC_mC *local_E0i;
    S_00428FFC_mC *local_DCm;
    S_00428FFC_mC *local_D8h;
    int local_D4e[50];
    int local_Cj;
    S_00428FFC_mC *local_8h;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0) {
        if (arg1 && arg1->f24) {
            func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), (s8 *)arg1->f24, (u8 *)(int)local_D4e);
        }
        local_DCm = 0;
        local_8h = 0;
        if (arg0->f00) {
            local_D8h = func_0068E2DC(0, "*.RSD");
            if (local_D8h) {
                local_DCm = (S_00428FFC_mC *)*(int *)local_D8h;
                local_8h = func_0068E597((S_0068E597_8 *)local_D8h);
            }
        } else {
            local_DCm = arg0->f08;
            local_8h = arg0->f0C;
        }
        if (arg1 && arg1->f24) {
            func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), (s8 *)(int)local_D4e, 0);
        }
        if ((int)local_DCm > 0 && (local_4i = func_006742EC(local_DCm, arg2)) != 0) {
            for (local_Cj = 0; local_Cj < (int)local_DCm; local_Cj++) {
                if (arg0->f04) {
                    local_F0p = func_0065F871(260, "C:\\lib\\src\\polygon\\rsd.cpp", 490);
                    local_F8b = func_0065F871(3, "C:\\lib\\src\\polygon\\rsd.cpp", 491);
                    local_F4o = func_0065F871(256, "C:\\lib\\src\\polygon\\rsd.cpp", 492);
                    local_E4l = func_0065F871(256, "C:\\lib\\src\\polygon\\rsd.cpp", 493);
                    local_ECp = func_0065F871(256, "C:\\lib\\src\\polygon\\rsd.cpp", 494);
                    local_E8k = (S_00428FFC_mC *)*(int *)((char *)local_8h + local_Cj * 4);
                    _splitpath((int)local_E8k, (int)local_F8b, (int)local_F4o, (int)local_E4l, (int)local_ECp);
                    _makepath((int)local_F0p, 0, 0, (int)local_E4l, (int)local_ECp);
                    func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), (s8 *)local_F4o, (u8 *)(int)local_D4e);
                    local_E0i = func_0067412A(arg1, (S_00428FFC_mC *)local_F0p, arg2);
                    if (local_E0i) {
                        *(int *)((char *)*(int *)((char *)local_4i + 4) + local_Cj * 4) = (int)local_E0i;
                    }
                    func_0068E8DD((S_0067D642_8 *)((int)arg1 + 64), (s8 *)(int)local_D4e, 0);
                    func_0065F610((int)local_F0p, "C:\\lib\\src\\polygon\\rsd.cpp", 519);
                    func_0065F610((int)local_F8b, "C:\\lib\\src\\polygon\\rsd.cpp", 520);
                    func_0065F610((int)local_F4o, "C:\\lib\\src\\polygon\\rsd.cpp", 521);
                    func_0065F610((int)local_E4l, "C:\\lib\\src\\polygon\\rsd.cpp", 522);
                    func_0065F610((int)local_ECp, "C:\\lib\\src\\polygon\\rsd.cpp", 523);
                } else {
                    local_E0i = func_0067412A(arg1, (S_00428FFC_mC *)*(int *)((char *)local_8h + local_Cj * 4), arg2);
                    if (local_E0i) {
                        *(int *)((char *)*(int *)((char *)local_4i + 4) + local_Cj * 4) = (int)local_E0i;
                    }
                }
            }
        }
        if (arg0->f00) {
            func_0068E0AA(local_D8h);
            func_0065F610((int)local_8h, "C:\\lib\\src\\polygon\\rsd.cpp", 541);
        }
    }
    return local_4i;
}

/* @draft 0x006746DD ff7 func_006746DD */
void func_006746DD(int arg0, S_006746DD_C *arg1)
{
    int local_8a;
    S_00674145_C *local_4i;

    if (arg1) {
        for (local_8a = 0; local_8a < arg1->f00; local_8a++) {
            local_4i = (S_00674145_C *)arg1->f04[local_8a];
            func_00674145(arg0, local_4i);
        }
    }
}

/* @draft 0x0067472A ff7 func_0067472A */
void func_0067472A(S_0067472A_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < arg0->f00; local_4i++) {
            func_00674164((int *)arg0->f04[local_4i], arg1);
        }
    }
}

/* @draft 0x0067476F ff7 func_0067476F */
void func_0067476F(int arg0, S_0067476F_C *arg1, S_0040AA70_m8 *arg2)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < arg1->f00; local_4i++) {
            func_006741A6(arg0, (int *)arg1->f04[local_4i], arg2);
        }
    }
}

/* @draft 0x006747B8 ff7 func_006747B8 */
void func_006747B8(int arg0, int arg1, S_006747B8_10 *arg2)
{
    int local_4i;

    if (arg2) {
        for (local_4i = 0; local_4i < arg2->f00; local_4i++) {
            ((int (*)(int, int))arg1)(arg0, *(int *)((char *)arg2->f04[local_4i] + 4));
        }
    }
}
