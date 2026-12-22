#include "game.h"

/* @draft 0x006EAEF0 ff7 func_006EAEF0 */
void func_006EAEF0(S_006EAEF0_8 *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11, int arg12, int arg13, int arg14)
{
    arg0->f00 = arg1;
    arg0->f04 = arg2;
    arg0->f08 = arg3;
    arg0->f0C = arg4;
    arg0->f10 = arg5;
    arg0->f14 = arg6;
    arg0->f18 = arg7;
    arg0->f1C = arg8;
    arg0->f20 = arg9;
    arg0->f24 = arg10;
    arg0->f28 = arg11;
    arg0->f2C = arg12;
    arg0->f30 = arg13;
    arg0->f34 = arg14;
}

/* @draft 0x006EAF72 ff7 func_006EAF72 */
void func_006EAF72(S_006EAF72_8 *arg0)
{
    if (!arg0->f30) {
        if (func_006EB572(0x1000, 1)) {
            arg0->f04--;
            switch (arg0->f2C) {
            case 0:
                if (arg0->f04 < 0) {
                    arg0->f04 = 0;
                    if (arg0->f14 > 0) {
                        arg0->f14--;
                        arg0->f24 = -3;
                        arg0->f30 = 1;
                        func_0073B9CA(1);
                    }
                } else {
                    func_0073B9CA(1);
                }
                break;
            case 1:
                if (arg0->f04 < 0) {
                    arg0->f04 = arg0->f0C - 1;
                }
                func_0073B9CA(1);
            }
        } else {
            if (func_006EB572(0x4000, 2)) {
                arg0->f04++;
                switch (arg0->f2C) {
                case 0:
                    if (arg0->f04 >= arg0->f0C) {
                        arg0->f04 = arg0->f0C - 1;
                        if (arg0->f14 < arg0->f1C - arg0->f0C) {
                            arg0->f24 = -1;
                            arg0->f30 = 2;
                            func_0073B9CA(1);
                        }
                    } else {
                        func_0073B9CA(1);
                    }
                    break;
                case 1:
                    if (arg0->f04 >= arg0->f0C) {
                        arg0->f04 = 0;
                    }
                    func_0073B9CA(1);
                }
            } else {
                if (func_006EB572(0x8000, 8)) {
                    switch (arg0->f28) {
                    case 0:
                        arg0->f00--;
                        if (arg0->f00 < 0) {
                            arg0->f00 = 0;
                        } else {
                            func_0073B9CA(1);
                        }
                        break;
                    case 1:
                        arg0->f00--;
                        if (arg0->f00 < 0) {
                            arg0->f00 = arg0->f08 - 1;
                        }
                        func_0073B9CA(1);
                        break;
                    case 2:
                        if (!arg0->f00 && (!arg0->f04 && !arg0->f14)) {
                        } else {
                            arg0->f00--;
                            if (arg0->f00 < 0) {
                                arg0->f00 = arg0->f08 - 1;
                                arg0->f04--;
                                if (arg0->f04 < 0) {
                                    arg0->f04 = 0;
                                    if (arg0->f14 > 0) {
                                        arg0->f14--;
                                        arg0->f24 = -3;
                                        arg0->f30 = 1;
                                    }
                                }
                            }
                            func_0073B9CA(1);
                        }
                    }
                } else {
                    if (func_006EB572(0x2000, 4)) {
                        switch (arg0->f28) {
                        case 0:
                            arg0->f00++;
                            if (arg0->f00 >= arg0->f08) {
                                arg0->f00 = arg0->f08 - 1;
                            } else {
                                func_0073B9CA(1);
                            }
                            break;
                        case 1:
                            arg0->f00++;
                            if (arg0->f00 >= arg0->f08) {
                                arg0->f00 = 0;
                            }
                            func_0073B9CA(1);
                            break;
                        case 2:
                            if (arg0->f00 == arg0->f08 - 1 && (arg0->f04 == arg0->f0C - 1 && arg0->f14 == arg0->f1C - arg0->f0C)) {
                            } else {
                                arg0->f00++;
                                if (arg0->f00 >= arg0->f08) {
                                    arg0->f00 = 0;
                                    if (arg0->f04 >= arg0->f0C) {
                                        arg0->f00 = 0;
                                    }
                                    arg0->f04++;
                                    if (arg0->f04 >= arg0->f0C) {
                                        arg0->f04 = arg0->f0C - 1;
                                        if (arg0->f14 < arg0->f1C - arg0->f0C) {
                                            arg0->f24 = -1;
                                            arg0->f30 = 2;
                                        }
                                    }
                                }
                                func_0073B9CA(1);
                            }
                        }
                    } else if (arg0->f34) {
                        if (func_006EB5B1(8)) {
                            arg0->f14 += arg0->f0C;
                            if (arg0->f14 > arg0->f1C - arg0->f0C) {
                                arg0->f14 = arg0->f1C - arg0->f0C;
                            } else {
                                func_0073B9CA(1);
                            }
                        } else {
                            if (func_006EB5B1(4)) {
                                arg0->f14 -= arg0->f0C;
                                if (arg0->f14 < 0) {
                                    arg0->f14 = 0;
                                } else {
                                    func_0073B9CA(1);
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        switch (arg0->f30) {
        case 1:
            arg0->f24++;
            if (!arg0->f24) {
                arg0->f30 = 0;
                arg0->f24 = 0;
            }
            break;
        case 2:
            arg0->f24--;
            if (arg0->f24 == -4) {
                arg0->f14++;
                arg0->f30 = 0;
                arg0->f24 = 0;
            }
        }
    }
}

/* @draft 0x006EB4D7 ff7 func_006EB4D7 */
int func_006EB4D7(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = func_0041AFFF();
    local_8a = func_0041AAD7(arg0) || local_4i & arg1;
    return local_8a;
}

/* @draft 0x006EB51C ff7 func_006EB51C */
int func_006EB51C(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = func_0041AFFF();
    local_8a = func_0041AAE4(arg0) || local_4i & arg1;
    return local_8a;
}

/* @draft 0x006EB561 ff7 func_006EB561 */
int func_006EB561(int arg0)
{
    return func_0041AAE4(arg0);
}

/* @draft 0x006EB572 ff7 func_006EB572 */
int func_006EB572(int arg0, int arg1)
{
    int local_4i;

    local_4i = func_0041B03E();
    return func_0041B009(arg0) || local_4i & arg1;
}

/* @draft 0x006EB5B1 ff7 func_006EB5B1 */
int func_006EB5B1(int arg0)
{
    return func_0041B009(arg0);
}

/* @draft 0x006EB5C2 ff7 func_006EB5C2 */
int func_006EB5C2(int arg0, int arg1, int arg2)
{
    int local_8a;
    int local_4i;

    if (!arg2) {
        local_4i = func_0041AFFF();
        local_8a = func_0041AAE4(arg0) || local_4i & arg1;
    } else {
        local_4i = func_0041B03E();
        local_8a = func_0041B009(arg0) || local_4i & arg1;
    }
    return local_8a;
}
