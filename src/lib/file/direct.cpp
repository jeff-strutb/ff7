#include "game.h"

/* @draft 0x0068E060 ff7 func_0068E060 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0068E060(int arg0)
{
    int local_4i;

    local_4i = 1;
    if (!strcmp((char *)arg0, ".")) {
        local_4i = 0;
    }
    if (!strcmp((char *)arg0, "..")) {
        local_4i = 0;
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0068E0AA ff7 func_0068E0AA */
void func_0068E0AA(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_0065F610(*(int *)((char *)arg0 + 4), "C:\\lib\\src\\file\\direct.cpp", 38);
        func_0065F610((int)arg0, "C:\\lib\\src\\file\\direct.cpp", 39);
    }
}

/* @draft 0x0068E0DE ff7 func_0068E0DE */
S_00428FFC_mC *func_0068E0DE(S_00428FFC_mC *arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 8, "C:\\lib\\src\\file\\direct.cpp", 47);
    if (local_4i) {
        *(int *)local_4i = (int)arg0;
        if ((int)arg0 > 0) {
            *(int *)((char *)local_4i + 4) = (int)func_0065FA29((int)arg0, 32, "C:\\lib\\src\\file\\direct.cpp", 53);
        } else {
            local_4i->f04 = 0.0f;
        }
    }
    return local_4i;
}

/* @draft 0x0068E13A ff7 func_0068E13A */
S_00428FFC_mC *func_0068E13A(int arg0, int arg1)
{
    S_00428FFC_mC *local_12Co;
    int local_128i;
    int local_124g;
    int local_120g;
    int local_11Ch;
    int local_118b[5];
    int local_104a[65];

    local_12Co = 0;
    local_11Ch = 1;
    switch (arg0) {
    case 0:
        local_124g = 0;
        break;
    case 1:
        local_124g = 16;
        break;
    case 2:
        local_124g = 16;
        break;
    default:
        local_11Ch = 0;
    }
    if (local_11Ch) {
        local_128i = 0;
        local_120g = _findfirst(arg1, (int)local_118b);
        if (local_120g != -1) {
            while (!local_128i) {
                switch (arg0) {
                case 0:
                    if (!(local_118b[0] & 0x10) && func_0068E060((int)local_104a)) {
                        (*(int *)&local_12Co)++;
                    }
                    break;
                case 1:
                    if (local_118b[0] & 0x10 && func_0068E060((int)local_104a)) {
                        (*(int *)&local_12Co)++;
                    }
                    break;
                case 2:
                    if (func_0068E060((int)local_104a)) {
                        (*(int *)&local_12Co)++;
                    }
                }
                local_128i = _findnext(local_120g, (int)local_118b);
            }
            _findclose(local_120g);
        }
    }
    return local_12Co;
}

/* @draft 0x0068E2DC ff7 func_0068E2DC */
S_00428FFC_mC *func_0068E2DC(int arg0, char *arg1)
{
    S_00428FFC_mC *local_134n;
    S_00428FFC_mC *local_130l;
    int local_12Cn;
    int local_128h;
    int local_124e;
    int local_120d;
    int local_11Ce;
    int local_118[5];
    int local_104a[65];

    local_130l = func_0068E13A(arg0, (int)arg1);
    local_134n = func_0068E0DE(local_130l);
    if (local_134n) {
        local_11Ce = 1;
        switch (arg0) {
        case 0:
            local_124e = 0;
            break;
        case 1:
            local_124e = 16;
            break;
        case 2:
            local_124e = 16;
            break;
        default:
            local_11Ce = 0;
        }
        if (local_11Ce) {
            local_12Cn = 0;
            local_128h = 0;
            local_120d = _findfirst((int)arg1, (int)local_118);
            if (local_120d != -1) {
                while (!local_128h) {
                    if (local_12Cn < (int)local_130l) {
                        switch (arg0) {
                        case 0:
                            if (!(local_118[0] & 0x10) && func_0068E060((int)local_104a)) {
                                sprintf(*(int *)((char *)local_134n + 4) + local_12Cn * 32, (int)"%s", (int)local_104a);
                                local_12Cn++;
                            }
                            break;
                        case 1:
                            if (local_118[0] & 0x10 && func_0068E060((int)local_104a)) {
                                sprintf(*(int *)((char *)local_134n + 4) + local_12Cn * 32, (int)"%s", (int)local_104a);
                                local_12Cn++;
                            }
                            break;
                        case 2:
                            if (func_0068E060((int)local_104a)) {
                                sprintf(*(int *)((char *)local_134n + 4) + local_12Cn * 32, (int)"%s", (int)local_104a);
                                local_12Cn++;
                            }
                        }
                    } else {
                        break;
                    }
                    local_128h = _findnext(local_120d, (int)local_118);
                }
                _findclose(local_120d);
            }
        }
    }
    return local_134n;
}

/* @draft 0x0068E54E ff7 func_0068E54E */
void func_0068E54E(int *arg0, S_0068E54E_C *arg1)
{
    int local_4i;

    if (arg0 && arg1) {
        for (local_4i = 0; local_4i < arg1->f00; local_4i++) {
            arg0[local_4i] = arg1->f04 + local_4i * 32;
        }
    }
}

/* @draft 0x0068E597 ff7 func_0068E597 */
S_00428FFC_mC *func_0068E597(S_0068E597_8 *arg0)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = func_0065FA29(arg0->f00, 4, "C:\\lib\\src\\file\\direct.cpp", 254);
        for (local_8a = 0; local_8a < arg0->f00; local_8a++) {
            *(int *)((char *)local_4i + local_8a * 4) = arg0->f04 + local_8a * 32;
        }
    }
    return local_4i;
}

/* @draft 0x0068E603 ff7 func_0068E603 */
void func_0068E603(int *arg0, int *arg1)
{
    int *local_8a;
    int *local_4i;

    local_8a = arg0;
    local_4i = arg1;
    _strcmpi(*local_8a, *local_4i);
}

/* @draft 0x0068E62D ff7 func_0068E62D */
void func_0068E62D(int arg0, int arg1)
{
    if (arg0 > 1 && arg1) {
        qsort(arg1, arg0, 4, (int)func_0068E603);
    }
}

/* @draft 0x0068E655 ff7 func_0068E655 */
void func_0068E655(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = arg0;
    local_8a = arg1;
    _strcmpi(local_4i, local_8a);
}

/* @draft 0x0068E67B ff7 func_0068E67B */
void func_0068E67B(S_0068E54E_C *arg0)
{
    if (arg0->f00 > 1) {
        qsort(arg0->f04, arg0->f00, 32, (int)func_0068E655);
    }
}

/* @draft 0x0068E6A4 ff7 func_0068E6A4 */
void func_0068E6A4(int arg0)
{
    int local_D0o[50];
    S_00428FFC_mC *local_8;
    int local_4i;

    local_8 = 0;
    switch (arg0) {
    case 0:
        break;
    case 1:
        local_8 = func_0068E2DC(0, D_009067BC);
        break;
    case 2:
        local_8 = func_0068E2DC(0, D_009067C0);
        break;
    case 3:
        local_8 = func_0068E2DC(0, D_009067C4);
        break;
    case 4:
        local_8 = func_0068E2DC(1, D_009067C8);
        break;
    case 5:
        local_8 = func_0068E2DC(1, D_009067CC);
        break;
    case 6:
        local_8 = func_0068E2DC(2, D_009067D0);
    }
    if (local_8) {
        func_0068E67B((S_0068E54E_C *)local_8);
        sprintf((int)local_D0o, (int)"DIRECTORY START \n");
        OutputDebugStringA((int)local_D0o);
        for (local_4i = 0; local_4i < *(int *)local_8; local_4i++) {
            sprintf((int)local_D0o, (int)D_009067E8, *(int *)((char *)local_8 + 4) + local_4i * 32);
            OutputDebugStringA((int)local_D0o);
        }
    }
    func_0068E0AA(local_8);
}

/* @draft 0x0068E7FC ff7 func_0068E7FC */
int func_0068E7FC(s8 *arg0, u8 *arg1)
{
    int local_D0o;
    int local_CCk;
    int local_C8d[50];

    local_CCk = 0;
    if (arg1) {
        *arg1 = 0;
    }
    if (arg0 && *arg0) {
        local_D0o = 1;
        if (arg1) {
            if (_getcwd((int)arg1, 200)) {
            } else {
                sprintf((int)local_C8d, (int)"ERROR: COULD NOT GET CURRENT DIRECTORY \n");
                func_006648F0((char *)(int)local_C8d);
                local_D0o = 0;
            }
        }
        if (local_D0o) {
            if (!_chdir((int)arg0)) {
                local_CCk = 1;
            } else {
                sprintf((int)local_C8d, (int)"ERROR: COULD NOT CHANGE TO DIRECTORY %s \n", (int)arg0);
                func_006648F0((char *)(int)local_C8d);
            }
        }
    }
    return local_CCk;
}

/* @draft 0x0068E8DD ff7 func_0068E8DD */
int func_0068E8DD(S_0067D642_8 *arg0, s8 *arg1, u8 *arg2)
{
    int local_4i;

    local_4i = 0;
    if (arg0->f04) {
        if (arg2) {
            *arg2 = 0;
            if (arg1) {
                func_00674FE3(arg1);
            }
        } else {
            func_00675069();
        }
    } else {
        local_4i = func_0068E7FC(arg1, arg2);
    }
    return local_4i;
}
