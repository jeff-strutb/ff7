#include "game.h"

/* @draft 0x0067D1D0 ff7 func_0067D1D0 */
int __stdcall func_0067D1D0(int arg0, int arg1, int arg2, int arg3)
{
    int local_AC74i[2];
    int local_AC6Cn[2];
    int local_AC64j;
    int local_AC60h;
    int local_AC5Cj;
    int local_AC58e;
    int local_AC54c;
    int local_AC50c[7];
    S_0040AA70_m8 *local_AC34a;
    int local_AC30p[11020];

    local_AC58e = 0;
    local_AC5Cj = 0;
    func_00409FD1(local_AC58e, local_AC5Cj);
    local_AC54c = 0;
    local_AC34a = func_00675C8B();
    if (!local_AC34a) {
        local_AC34a = func_00676571();
    }
    func_00675C7E(local_AC34a);
    func_006823D1((int)local_AC30p, local_AC34a);
    if (local_AC34a->f9B0) {
        srand(local_AC34a->f9B0);
    } else {
        time((int)&local_AC60h);
        srand(local_AC60h);
    }
    if (local_AC34a) {
        local_AC34a->f58 = arg0;
    }
    if (local_AC34a && func_00676034(arg0, local_AC34a)) {
        SystemParametersInfoA(97, 1, (int)&local_AC64j, 0);
        while (!local_AC34a->f00) {
            if (PeekMessageA((int)local_AC50c, 0, 0, 0, 1)) {
                TranslateMessage((int)local_AC50c);
                DispatchMessageA((int)local_AC50c);
            } else if (local_AC34a->fA54) {
                if (!local_AC34a->f20 && func_0067661D(local_AC34a)) {
                    if (local_AC34a->fA58) {
                        ((int (*)(int))local_AC34a->fA58)((int)local_AC34a);
                    }
                    local_AC34a->fA54 = 0;
                }
                if (local_AC34a->f950 || local_AC34a->f20) {
                    WaitMessage();
                }
            } else {
                func_0065FE40((int)local_AC74i);
                local_AC34a->f28 += 1.0;
                func_00666738(local_AC34a);
                if (!local_AC34a->f20 && (func_0067661D(local_AC34a) && local_AC34a->fA00)) {
                    ((int (*)(int))local_AC34a->fA00)((int)local_AC34a);
                    local_AC34a->f40 += 1.0;
                }
                if (!local_AC34a->f20) {
                    func_0066006C(local_AC34a);
                }
                if (local_AC34a->f950 || local_AC34a->f20) {
                    WaitMessage();
                }
                func_0065FE40((int)local_AC6Cn);
                if (local_AC34a->f794) {
                    func_0065FE70((int)local_AC6Cn, (int)local_AC74i, (int)local_AC34a->f794 + 152);
                }
            }
        }
        if (local_AC34a->f9FC) {
            ((int (*)(int))local_AC34a->f9FC)((int)local_AC34a);
        }
        if (local_AC34a->f9F4) {
            ((int (*)(int))local_AC34a->f9F4)((int)local_AC34a);
        }
        SystemParametersInfoA(97, 0, (int)&local_AC64j, 0);
        DestroyWindow(local_AC34a->f5C);
        local_AC54c = local_AC34a->f60;
    }
    func_00675CD0();
    return local_AC54c;
}

/* @draft 0x0067D560 ff7 func_0067D560 */
int func_0067D560(void)
{
    return D_00DA4238;
}

/* @draft 0x0067D56A ff7 func_0067D56A */
void func_0067D56A(int arg0)
{
    D_00DA4238 = arg0;
}

/* @draft 0x0067D577 ff7 func_0067D577 */
void func_0067D577(S_00428FFC_mC *arg0)
{
    if (arg0) {
        _unlink((int)arg0);
        D_00DA4238 = 1;
        D_00DA4240 = func_00664840(arg0);
        if (D_00DA4240) {
            D_00DA4240->f04 = 0.0f;
        }
    }
}

/* @draft 0x0067D5BF ff7 func_0067D5BF */
void func_0067D5BF(void)
{
    func_0066474B(D_00DA4240);
    D_00DA4238 = 0;
    D_00DA4240 = 0;
}

/* @draft 0x0067D5E6 ff7 func_0067D5E6 */
void func_0067D5E6(int arg0, int *arg1)
{
    func_0065FBC2(16, (int)arg1);
    *arg1 = arg0;
}

/* @draft 0x0067D601 ff7 func_0067D601 */
void func_0067D601(S_00428FFC_mC *arg0)
{
    if (arg0) {
        if (*(int *)((char *)arg0 + 12)) {
        } else if (*(int *)((char *)arg0 + 4) != -1) {
            _close(*(int *)((char *)arg0 + 4));
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\file\\file.cpp", 94);
    }
}

/* @draft 0x0067D642 ff7 func_0067D642 */
S_00428FFC_mC *func_0067D642(S_0067D642_8 *arg0, S_00428FFC_mC *arg1)
{
    int local_1A4d;
    int local_1A0b;
    int local_19Ci;
    S_00428FFC_mC *local_198d;
    S_00428FFC_mC *local_194c;
    int local_190a[50];
    int local_C8d[50];

    if (D_00DA4238) {
        switch (arg0->f00) {
        case 0:
            sprintf((int)local_C8d, (int)"READ \n");
            break;
        case 1:
            sprintf((int)local_C8d, (int)"READ TEXT \n");
            break;
        case 2:
            sprintf((int)local_C8d, (int)"WRITE \n");
            break;
        case 3:
            sprintf((int)local_C8d, (int)"CREATE \n");
            break;
        default:
            sprintf((int)local_C8d, (int)D_00DA4244);
        }
        func_00664853((int)local_C8d, (S_00664853_C *)D_00DA4240);
        if (func_0068E7FC((s8 *)D_00904058, (u8 *)(int)local_190a)) {
            sprintf((int)local_C8d, (int)D_0090405C, (int)local_190a);
            func_00664853((int)local_C8d, (S_00664853_C *)D_00DA4240);
        }
        sprintf((int)local_C8d, (int)D_00904064, (int)arg1);
        func_00664853((int)local_C8d, (S_00664853_C *)D_00DA4240);
    }
    if (arg0->f0C) {
        ((int (*)(int, int))arg0->f0C)((int)arg1, (int)local_190a);
    }
    local_194c = 0;
    if (arg0->f04) {
        local_194c = func_0065FA29(1, 24, "C:\\lib\\src\\file\\file.cpp", 147);
        if (local_194c) {
            *(int *)local_194c = (int)arg1;
            *(Block16 *)((char *)local_194c + 8) = *(Block16 *)arg0;
            switch (arg0->f00) {
            case 0:
                if (arg0->f0C) {
                    local_198d = (S_00428FFC_mC *)(int)local_190a;
                } else {
                    local_198d = arg1;
                }
                local_19Ci = 1;
                func_00674800(arg0->f08);
                *(int *)((char *)local_194c + 4) = (int)func_006750F2((char *)local_198d, arg0->f08);
                if (*(int *)((char *)local_194c + 4)) {
                    if (func_00675948((S_00428FFC_mC *)(*(int *)((char *)local_194c + 4) + 24), arg0->f08)) {
                        local_19Ci = 0;
                    } else {
                        sprintf((int)local_C8d, (int)"SEEK ERROR: %s \n", (int)arg1);
                        func_006648F0((char *)(int)local_C8d);
                    }
                } else {
                    if (arg0->f0C) {
                        sprintf((int)local_C8d, (int)"OFFSET ERROR: %s %s \n", (int)arg1, (int)local_198d);
                    } else {
                        sprintf((int)local_C8d, (int)"OFFSET ERROR: %s \n", (int)arg1);
                    }
                    func_006648F0((char *)(int)local_C8d);
                }
                if (local_19Ci) {
                    sprintf((int)local_C8d, (int)"ERROR: COULD NOT OPEN FILE %s\n", (int)arg1);
                    func_006648F0((char *)(int)local_C8d);
                    func_0067D601(local_194c);
                    local_194c = 0;
                }
                break;
            case 2:
            case 3:
                sprintf((int)local_C8d, (int)"ERROR: CANT CREATE/WRITE TO FILE %s; FILE SYSTEM IS READ ONLY \n", (int)arg1);
                func_006648F0((char *)(int)local_C8d);
            }
        }
    } else {
        switch (arg0->f00) {
        case 0:
            local_1A0b = 0x8000;
            local_1A4d = 256;
            break;
        case 1:
            local_1A0b = 0x4000;
            local_1A4d = 256;
            break;
        case 2:
            local_1A0b = 0x8102;
            local_1A4d = 384;
            break;
        case 3:
            local_1A0b = 0x8302;
            local_1A4d = 384;
        }
        local_194c = func_0065FA29(1, 24, "C:\\lib\\src\\file\\file.cpp", 256);
        if (local_194c) {
            *(int *)local_194c = (int)arg1;
            if (arg0->f0C) {
                *(int *)((char *)local_194c + 4) = _open((int)local_190a, local_1A0b, local_1A4d);
            } else {
                *(int *)((char *)local_194c + 4) = _open((int)arg1, local_1A0b, local_1A4d);
            }
            *(Block16 *)((char *)local_194c + 8) = *(Block16 *)arg0;
            if (*(int *)((char *)local_194c + 4) == -1) {
                sprintf((int)local_C8d, (int)"ERROR: COULD NOT OPEN FILE %s\n", (int)arg1);
                func_006648F0((char *)(int)local_C8d);
                func_0067D601(local_194c);
                local_194c = 0;
            }
        }
    }
    return local_194c;
}

/* @draft 0x0067DB47 ff7 func_0067DB47 */
S_00428FFC_mC *func_0067DB47(int arg0, S_00428FFC_mC *arg1)
{
    int local_10m[4];

    func_0067D5E6(arg0, (int *)(int)local_10m);
    return func_0067D642((S_0067D642_8 *)(int)local_10m, arg1);
}

/* @draft 0x0067DB71 ff7 func_0067DB71 */
int func_0067DB71(int arg0, int arg1, S_0067DB71_10 *arg2)
{
    int local_D0o[50];
    int local_8;
    int local_4i;

    local_8 = 0;
    if (arg2) {
        if (arg2->f0C) {
            local_8 = func_00675AC5(arg2->f10, arg1, arg0);
        } else {
            local_4i = _read(arg2->f04, arg1, arg0);
            if (local_4i == arg0) {
                local_8 = 1;
            } else {
                sprintf((int)local_D0o, (int)"ERROR: COULD NOT READ FROM FILE %s\n", arg2->f00);
                func_006648F0((char *)(int)local_D0o);
            }
        }
    }
    return local_8;
}

/* @draft 0x0067DC07 ff7 func_0067DC07 */
int func_0067DC07(int arg0, int arg1, S_0067DC07_10 *arg2)
{
    int local_CCp[50];
    int local_4i;

    local_4i = -1;
    if (arg2) {
        if (arg2->f0C) {
            func_00675AC5(arg2->f10, arg1, arg0);
            local_4i = arg0;
        } else {
            local_4i = _read(arg2->f04, arg1, arg0);
            if (local_4i == -1) {
                sprintf((int)local_CCp, (int)"ERROR: COULD NOT READ FROM FILE %s\n", arg2->f00);
                func_006648F0((char *)(int)local_CCp);
            }
        }
    }
    return local_4i;
}

/* @draft 0x0067DC95 ff7 func_0067DC95 */
int func_0067DC95(int arg0, int arg1, S_0067DC95_10 *arg2)
{
    int local_D0o[50];
    int local_8;
    int local_4i;

    local_8 = 0;
    if (arg2 && arg0 > 0) {
        if (arg2->f0C) {
        } else {
            local_4i = _write(arg2->f04, arg1, arg0);
            if (local_4i == arg0) {
                local_8 = 1;
            } else {
                sprintf((int)local_D0o, (int)"ERROR: COULD NOT WRITE TO FILE %s\n", arg2->f00);
                func_006648F0((char *)(int)local_D0o);
            }
        }
    }
    return local_8;
}

/* @draft 0x0067DD17 ff7 func_0067DD17 */
S_005F42BB_m4 *func_0067DD17(int arg0, int arg1, int arg2, S_0067DB71_10 *arg3)
{
    S_005F42BB_m4 *local_4i;

    local_4i = 0;
    if (arg2 > 0) {
        local_4i = func_0065F871(arg1 * arg2 + arg0, "C:\\lib\\src\\file\\file.cpp", 406);
        if (local_4i) {
            if (func_0067DB71(arg1 * arg2, (int)local_4i, arg3)) {
            } else {
                func_0065F610((int)local_4i, "C:\\lib\\src\\file\\file.cpp", 415);
                local_4i = 0;
            }
        }
    }
    return local_4i;
}

/* @draft 0x0067DD90 ff7 func_0067DD90 */
S_005F42BB_m4 *func_0067DD90(int arg0, int arg1, S_0067DB71_10 *arg2)
{
    return func_0067DD17(0, arg0, arg1, arg2);
}

/* @draft 0x0067DDAB ff7 func_0067DDAB */
int func_0067DDAB(S_00428FFC_mC *arg0)
{
    S_00428FFC_mC *local_8a;
    int local_4i;

    local_4i = 0;
    if (arg0) {
        if (*(int *)((char *)arg0 + 12)) {
            local_8a = (S_00428FFC_mC *)*(int *)((char *)arg0 + 4);
            local_4i = func_00675A0A(local_8a, *(int *)((char *)arg0 + 16));
        } else {
            local_4i = _filelength(*(int *)((char *)arg0 + 4));
        }
    }
    return local_4i;
}

/* @draft 0x0067DE01 ff7 func_0067DE01 */
int func_0067DE01(S_0067DC07_10 *arg0)
{
    int local_CCp[50];
    int local_4i;

    local_4i = 0;
    if (arg0) {
        if (arg0->f0C) {
        } else {
            local_4i = _tell(arg0->f04);
            if (local_4i == -1) {
                sprintf((int)local_CCp, (int)"ERROR: COULD NOT GET FILE POINTER%s\n", arg0->f00);
                func_006648F0((char *)(int)local_CCp);
            }
        }
    }
    return local_4i;
}

/* @draft 0x0067DE6A ff7 func_0067DE6A */
void func_0067DE6A(S_0067DC07_10 *arg0, int arg1)
{
    int local_CCp[50];
    int local_4i;

    if (arg0) {
        if (arg0->f0C) {
        } else {
            local_4i = _lseek(arg0->f04, arg1, 0);
            if (local_4i == -1) {
                sprintf((int)local_CCp, (int)"ERROR: COULD NOT SEEK FILE %s\n", arg0->f00);
                func_006648F0((char *)(int)local_CCp);
            }
        }
    }
}

/* @draft 0x0067DECF ff7 func_0067DECF */
S_005F42BB_m4 *func_0067DECF(S_0067D642_8 *arg0, int arg1, int *arg2, S_00428FFC_mC *arg3)
{
    S_00428FFC_mC *local_Cb;
    S_005F42BB_m4 *local_8;
    int local_4i;

    local_8 = 0;
    local_Cb = func_0067D642(arg0, arg3);
    if (local_Cb) {
        local_4i = func_0067DDAB(local_Cb);
        if (local_4i) {
            local_8 = func_0067DD17(arg1, local_4i, 1, (S_0067DB71_10 *)local_Cb);
        }
        *arg2 = local_4i;
        func_0067D601(local_Cb);
    }
    return local_8;
}

/* @draft 0x0067DF3E ff7 func_0067DF3E */
S_005F42BB_m4 *func_0067DF3E(int arg0, int *arg1, S_00428FFC_mC *arg2)
{
    int local_10m[4];

    func_0067D5E6(0, (int *)(int)local_10m);
    return func_0067DECF((S_0067D642_8 *)(int)local_10m, arg0, arg1, arg2);
}

/* @draft 0x0067DF6E ff7 func_0067DF6E */
S_00428FFC_mC *func_0067DF6E(S_0067D642_8 *arg0, int *arg1, S_00428FFC_mC *arg2)
{
    return (S_00428FFC_mC *)func_0067DECF(arg0, 0, arg1, arg2);
}

/* @draft 0x0067DF89 ff7 func_0067DF89 */
S_005F42BB_m4 *func_0067DF89(int *arg0, char *arg1)
{
    return func_0067DF3E(0, arg0, (S_00428FFC_mC *)arg1);
}

/* @draft 0x0067DFA0 ff7 func_0067DFA0 */
int func_0067DFA0(int arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_8a;
    int local_4i;

    local_4i = 0;
    local_8a = func_0067DB47(3, arg1);
    if (local_8a) {
        if (func_0067DC95(arg0, (int)arg2, (S_0067DC95_10 *)local_8a)) {
            local_4i = 1;
        }
        func_0067D601(local_8a);
    }
    return local_4i;
}

/* @draft 0x0067DFF6 ff7 func_0067DFF6 */
void func_0067DFF6(S_00428FFC_mC *arg0)
{
    int local_C8d[50];

    if (arg0) {
        if (0) {
            sprintf((int)local_C8d, (int)"FREEING FILE %s %s\n", *(int *)((char *)arg0 + 8), *(int *)((char *)arg0 + 4));
            func_006648F0((char *)(int)local_C8d);
        }
        func_0065F610(*(int *)((char *)arg0 + 8), "C:\\lib\\src\\file\\file.cpp", 590);
        func_0065F610(*(int *)((char *)arg0 + 4), "C:\\lib\\src\\file\\file.cpp", 591);
        func_0065F610((int)arg0, "C:\\lib\\src\\file\\file.cpp", 592);
    }
}

/* @draft 0x0067E088 ff7 func_0067E088 */
void func_0067E088(S_00428FFC_mC *arg0)
{
    func_0067DFF6(arg0);
}

/* @draft 0x0067E099 ff7 func_0067E099 */
S_00428FFC_mC *func_0067E099(S_00428FFC_mC *arg0, s8 *arg1, s8 *arg2)
{
    int local_CCp[50];
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 32, "C:\\lib\\src\\file\\file.cpp", 606);
    if (local_4i) {
        *(int *)local_4i = (int)arg0;
        *(int *)((char *)local_4i + 4) = (int)func_0065FE14(arg1);
        if (arg2) {
            *(int *)((char *)local_4i + 8) = (int)func_0065FE14(arg2);
        } else {
            if (_getcwd((int)local_CCp, 200)) {
                *(int *)((char *)local_4i + 8) = (int)func_0065FE14((s8 *)(int)local_CCp);
            } else {
                local_4i->f08 = 0.0f;
            }
        }
    }
    return local_4i;
}

/* @draft 0x0067E135 ff7 func_0067E135 */
int func_0067E135(S_0067E135_8 *arg0, S_0067E135_C *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg0 && (arg1 && (arg0->f00 == arg1->f00 && (arg0->f04 && (arg1->f04 && (arg0->f08 && (arg1->f08 && (!_strcmpi(arg0->f04, arg1->f04) && !_strcmpi(arg0->f08, arg1->f08))))))))) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0067E1BE ff7 func_0067E1BE */
void func_0067E1BE(S_0067E135_8 *arg0, S_0067E135_C *arg1)
{
    func_0067E135(arg0, arg1);
}

/* @draft 0x0067E1D3 ff7 func_0067E1D3 */
int func_0067E1D3(int arg0, int arg1, S_0067E1D3_10 *arg2)
{
    int local_4i;

    local_4i = 0;
    if (arg2 && *(int *)((char *)arg2 + arg0 * 8 + 20) == arg1) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0067E201 ff7 func_0067E201 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067E201(S_00428FFC_mC *arg0, s8 *arg1)
{
    int local_8a;
    int local_4i;

    sprintf((int)arg1, (int)arg0);
    local_4i = strlen((char *)arg0);
    if (local_4i > 0) {
        for (local_8a = local_4i - 1; local_8a >= 0; local_8a--) {
            if (arg1[local_8a] == 46) {
                arg1[local_8a] = 0;
                break;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067E26A ff7 func_0067E26A */
void func_0067E26A(s8 arg0, int arg1, S_00428FFC_mC *arg2, int arg3)
{
    int local_C8d[50];

    func_0067E201(arg2, (s8 *)(int)local_C8d);
    sprintf(arg3, (int)"%s.%c%02d", (int)local_C8d, arg0, arg1);
}

/* @draft 0x0067E2AB ff7 func_0067E2AB */
void func_0067E2AB(int arg0, S_00428FFC_mC *arg1, int arg2)
{
    int local_C8d[50];

    func_0067E201(arg1, (s8 *)(int)local_C8d);
    sprintf(arg2, (int)D_009042E0, (int)local_C8d, arg0);
}
