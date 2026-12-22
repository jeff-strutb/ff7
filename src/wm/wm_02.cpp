#include "game.h"

/* @draft 0x0075C590 ff7 func_0075C590 */
void func_0075C590(void)
{
    D_00E2BE54 = 0;
    D_00E2BE5C = 0;
    D_00E2BE50 = (P_00E2BE50 *)&D_00E2BE48;
    D_00E2BE60 = 0;
    D_00E2BE58 = 0;
}

/* @draft 0x0075C5C7 ff7 func_0075C5C7 */
void func_0075C5C7(int arg0)
{
    s16 local_8a[2];
    s16 local_4i;

    func_00758A65();
    func_00757863();
    local_8a[1] = 0;
    local_8a[0] = local_8a[1];
    switch (func_007578E5()) {
    case 5:
    case 13:
        local_4i = arg0 ? arg0 : func_00758198() ? 100 : 800;
        func_00749EC0((P_009E5084 *)(int)local_8a, ((int (*)())func_0075809C)());
        break;
    default:
        local_4i = 300;
        func_00749EC0((P_009E5084 *)(int)local_8a, func_0075809C() + 0x400);
    }
    func_00759037(local_8a[0], local_4i);
}

/* @draft 0x0075C672 ff7 func_0075C672 */
void func_0075C672(u8 arg0)
{
    if ((u32)(int)D_00E2BE50 < (int)&D_00E2BE50) {
        D_00E2BE50->f00 = arg0;
        (*(int *)&D_00E2BE50)++;
    }
}

/* @draft 0x0075C69C ff7 func_0075C69C */
u8 func_0075C69C(void)
{
    return (u32)(int)D_00E2BE50 > (int)&D_00E2BE48 ? ((*(int *)&D_00E2BE50)--, D_00E2BE50->f00) : 0;
}

/* @draft 0x0075C6D6 ff7 func_0075C6D6 */
u8 func_0075C6D6(void)
{
    return (u32)(int)D_00E2BE50 > (int)&D_00E2BE48 ? *(u8 *)((char *)D_00E2BE50 - 1) : 0;
}

/* @draft 0x0075C703 ff7 func_0075C703 */
void func_0075C703(u8 arg0)
{
    D_00E2BE48 = arg0;
}

/* @draft 0x0075C710 ff7 func_0075C710 */
int func_0075C710(void)
{
    return (u32)(int)&D_00E2BE48 < (int)D_00E2BE50;
}

/* @draft 0x0075C724 ff7 func_0075C724 */
void func_0075C724(void)
{
    int local_14e[4];
    int local_4i;

    local_4i = func_007578E5();
    if (local_4i == 5 && D_00E2BE60) {
        func_0075815A(1);
        func_007436B7(1);
    } else {
        if (func_00758266()) {
            func_00758913((int)local_14e);
            func_0074643C((S_007480BC_mEC *)(int)local_14e, func_007578BB() - 3 ? 1 : -1);
            func_0075C672(func_007578E5());
            if (func_00757A67()) {
                func_0075735E();
                func_00754770(2);
            } else {
                func_00757786();
                func_007576FF();
                func_0075787B();
                switch (func_007578E5()) {
                case 3:
                    func_0075815A(1);
                    func_007436B7(1);
                    func_00751CD5();
                    if (func_007547FD() < 6) {
                        func_00754770(func_0075CDE3() ? 1 : 3);
                    }
                    break;
                case 6:
                    func_0075487C(492);
                }
            }
        }
    }
}

/* @draft 0x0075C82C ff7 func_0075C82C */
void func_0075C82C(void)
{
    int local_4i;

    local_4i = func_007578E5();
    if (!D_00E2BE54) {
        if (func_0075C8AF()) {
            if (local_4i == 3 || (local_4i == 5 && func_00758198())) {
                func_007436B7(-1);
            } else {
                func_007435F8(0, 2);
            }
            D_00E2BE54 = 1;
            if (local_4i == 3 || local_4i == 4) {
                func_00759F1C(1);
            }
        }
        if (func_007582E6() == 27) {
            func_0075A26C(9);
        }
    }
}

/* @draft 0x0075C8AF ff7 func_0075C8AF */
int func_0075C8AF(void)
{
    int local_4i;

    local_4i = func_007582E6();
    if (func_007579F4()) {
        return 0x221b0f03 >> local_4i & 1;
    }
    switch (func_007578E5()) {
    case 3:
        return !local_4i;
        break;
    case 6:
        return 0x221b0f83 >> local_4i & 1;
        break;
    case 5:
        return 112 >> local_4i & 1;
        break;
    case 13:
        return 1;
        break;
    default:
        return 0;
    }
}

/* @draft 0x0075C953 ff7 func_0075C953 */
void func_0075C953(void)
{
    D_00E2BE54 = 1;
}

/* @draft 0x0075C962 ff7 func_0075C962 */
void func_0075C962(int arg0)
{
    int local_38j;
    int local_34h;
    s16 local_30i;
    int local_2Cj;
    int local_28[2];
    int local_20e;
    int unused_1Cp;
    int local_18p;
    int local_14a;
    int local_10o[2];
    int local_8h;
    int unused_4m;

    local_18p = func_007578E5() == 3;
    if (D_00E2BE5C) {
        D_00E2BE5C--;
    } else {
        if (!func_007436C4() && func_007434F0() != 3) {
            local_14a = func_0070E879();
            if (!D_00E2BE54 && arg0 == 1) {
                func_0075C724();
            } else {
                if (func_00743676() && (!(local_14a & (func_007579F4() ? 0xf040 : 64)) && (D_00E2BE58 > 0 && (D_00E2BE58 < 15 && (!func_00757919(0x2000) || func_007582E6() == 18))))) {
                    func_0075C82C();
                } else if (D_00E2BE54 == 1) {
                    D_00E2BE54 = 2;
                } else if (D_00E2BE54 == 2) {
                    D_00E2BE54 = 0;
                    func_00757863();
                    local_2Cj = func_007578BB();
                    func_00758913((int)local_10o);
                    func_0075897D((int)local_28);
                    func_007435F8(1, 2);
                    if (local_10o[0] != local_28[0] || local_8h != local_20e) {
                        func_0075D6D4();
                        if (local_18p) {
                            func_0075815A(0);
                            func_00759F1C(0);
                        }
                        func_007589E7();
                        func_007434E3(0);
                        if (local_2Cj == 5 && func_00758198()) {
                            func_0075815A(0);
                        } else {
                            if (local_2Cj == 4) {
                                func_00759F1C(0);
                            }
                            func_0075A1C4(local_2Cj, 5);
                            if (local_2Cj == 4) {
                                func_00759F1C(1);
                            }
                            if (func_00757A67()) {
                                local_30i = func_0074A0EE((S_0074A0EE_8 *)(int)local_28, (S_0074B259_m4 *)(int)local_10o) - 0x400;
                                func_00757CC9(local_30i);
                                func_0075C69C();
                                func_007575DD();
                                if (local_2Cj < 41) {
                                    func_0075787B();
                                }
                                func_00758B05(2);
                                func_00757CC9(local_30i);
                                func_00754770(1);
                                func_007435F8(0, 6);
                                if (local_2Cj == 4) {
                                    func_0074950D();
                                } else if (local_2Cj >= 41) {
                                    func_007581F7(func_0075D51E());
                                    func_0075787B();
                                }
                                func_0075C558((int)local_10o);
                            } else {
                                func_00757263();
                                local_34h = func_0075C69C();
                                if (func_00757ADA(local_34h)) {
                                    local_38j = func_0075C6D6();
                                    func_00757B2B(local_38j);
                                    func_0075787B();
                                    func_00757263();
                                    func_00757B2B(local_34h);
                                    func_0075735E();
                                } else {
                                    func_00757B2B(local_34h);
                                    func_0075787B();
                                    if (local_18p) {
                                        func_0075E4FE();
                                    }
                                }
                                func_0075862D((S_007583B7_C *)(int)local_10o);
                                func_00754770(func_007579F4() ? 2 : 1);
                                if (local_2Cj == 6) {
                                    func_0075487C(-492);
                                } else if (local_2Cj == 5) {
                                    func_0075487C(-493);
                                }
                                func_0074643C((S_007480BC_mEC *)(int)local_10o, 1);
                            }
                        }
                    } else {
                        if (func_007578E5() == 3 || func_007578E5() == 4) {
                            func_00759F1C(0);
                        }
                        if (local_18p || (func_007578E5() == 5 && func_00758198())) {
                            func_007436B7(1);
                        }
                    }
                }
            }
            D_00E2BE58 = local_14a & 0x40 ? D_00E2BE58 + 1 : 0;
        }
    }
}

/* @draft 0x0075CD03 ff7 func_0075CD03 */
int func_0075CD03(void)
{
    return D_00E2BE54;
}

/* @draft 0x0075CD0D ff7 func_0075CD0D */
void func_0075CD0D(int arg0)
{
    D_00E2BE60 = arg0;
}
