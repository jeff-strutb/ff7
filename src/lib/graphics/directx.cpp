#include "game.h"

/* @draft 0x00675B10 ff7 func_00675B10 */
void func_00675B10(S_00675B10_8 *arg0)
{
    func_0065FBC2(8, (int)arg0);
    arg0->f00 = 1;
    arg0->f04 = (int)"APP.LOG";
}

/* @draft 0x00675B36 ff7 func_00675B36 */
S_0040AA70_m8 *func_00675B36(S_00675B36_8 *arg0)
{
    int local_CCp[50];
    S_0040AA70_m8 *local_4i;

    local_4i = (S_0040AA70_m8 *)func_0065FA29(1, 0xa90, "C:\\lib\\src\\graphics\\directx.cpp", 55);
    if (local_4i) {
        local_4i->f834 = 1;
        local_4i->f838 = 1;
        sprintf((int)D_00DA4160, (int)"%s", arg0->f04);
        if (_getcwd((int)local_CCp, 200)) {
            sprintf((int)D_00DA4160, (int)D_0090325C, (int)local_CCp, arg0->f04);
        }
        if (arg0) {
            local_4i->f838 = arg0->f00;
            if (arg0->f00) {
                local_4i->f83C = func_00664840((S_00428FFC_mC *)D_00DA4160);
            }
        }
        local_4i->f30 = func_0065FF59((S_0065FEFD_8 *)((int)local_4i + 56));
        local_4i->f99C = 90.0f;
        local_4i->f9A0 = 0x40a00000;
        local_4i->f9A4 = 2000.0f;
        local_4i->fA48 = 1;
        local_4i->fA8C = (int)D_00902910;
    }
    return local_4i;
}

/* @draft 0x00675C5C ff7 func_00675C5C */
void func_00675C5C(void)
{
    int local_8i[2];

    func_00675B10((S_00675B10_8 *)(int)local_8i);
    func_00675B36((S_00675B36_8 *)(int)local_8i);
}

/* @draft 0x00675C7E ff7 func_00675C7E */
void func_00675C7E(S_0040AA70_m8 *arg0)
{
    D_00DA4228 = arg0;
}

/* @draft 0x00675C8B ff7 func_00675C8B */
S_0040AA70_m8 *func_00675C8B(void)
{
    return D_00DA4228;
}

/* @draft 0x00675C95 ff7 func_00675C95 */
S_0040AA70_m8 *func_00675C95(S_0040AA70_m8 *arg0)
{
    return arg0;
}

/* @draft 0x00675C9D ff7 func_00675C9D */
S_0040AA70_m8 *func_00675C9D(S_0040AA70_m8 *arg0)
{
    return arg0;
}

/* @draft 0x00675CA5 ff7 func_00675CA5 */
int func_00675CA5(void)
{
    int local_8a;
    S_0040AA70_m8 *local_4i;

    local_8a = 0;
    local_4i = func_00675C8B();
    if (local_4i) {
        local_8a = local_4i->f5C;
    }
    return local_8a;
}

/* @draft 0x00675CD0 ff7 func_00675CD0 */
void func_00675CD0(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i) {
        func_0066474B(local_4i->f83C);
        func_0065F610((int)local_4i, "C:\\lib\\src\\graphics\\directx.cpp", 143);
        func_00675C7E(0);
    }
}

/* @draft 0x00675D18 ff7 func_00675D18 */
void func_00675D18(S_0040AA70_m8 *arg0)
{
    if (arg0) {
        arg0->f00 = 1;
    }
}

/* WHAT IT DOES: is the window procedure of the game.
 * HOW: The window is noted in f5C of the graphics record, then the message is sorted. Keyboard,
 *      mouse, activation (28) and message 537 go to the callbacks in fA08, fA04, fA28 and fA2C
 *      when they are set. Moving and sizing store the new place and size, painting only validates
 *      the window, and closing posts the end of the program. Ctrl+Q sets fA54, after asking the
 *      callback in fA5C when there is one. What is not known goes to DefWindowProcA.
 * Entry: arg0 the window, arg1 the message, arg2 and arg3 its two parameters.
 * Exit: what DefWindowProcA answers for a message that is not handled here, 0 otherwise. */
/* @implements 0x00675D2C ff7 func_00675D2C */
int __stdcall func_00675D2C(int arg0, int arg1, int arg2, int arg3)
{
    int local_4Ck;
    int local_48d[16];
    int local_8e;
    S_0040AA70_m8 *local_4i;

    local_8e = 0;
    local_4i = func_00675C8B();
    if (local_4i) {
        local_4i->f5C = arg0;
        switch ((u32)arg1) {
        case 6:
            break;
        case 28:
            if (local_4i->fA28) {
                ((int (*)(int, int))local_4i->fA28)(arg2, (int)local_4i);
            }
            break;
        case 537:
            if (local_4i->fA2C) {
                ((int (*)(int, int, int))local_4i->fA2C)(arg2, arg3, (int)local_4i);
            }
            break;
        case 275:
            break;
        case 3:
            local_4i->f10 = *(s16 *)&arg3;
            local_4i->f14 = (s16)(arg3 >> 16 & 0xffff);
            break;
        case 15:
            BeginPaint(arg0, (int)local_48d);
            EndPaint(arg0, (int)local_48d);
            break;
        case 512:
        case 513:
        case 514:
        case 515:
        case 516:
        case 517:
        case 518:
        case 519:
        case 520:
        case 521:
            if (local_4i->fA04) {
                ((int (*)(int, int, int, int))local_4i->fA04)(arg1, arg2, arg3, (int)local_4i);
            }
            break;
        case 256:
        case 257:
        case 258:
            if (local_4i->fA08) {
                ((int (*)(int, int, int, int))local_4i->fA08)(arg1, arg2, arg3, (int)local_4i);
            }
            if (arg1 == 257) {
                local_4Ck = arg2;
                if (local_4Ck == 81 && ((s16)GetAsyncKeyState(17) & 1) == 1) {
                    if (local_4i->fA5C) {
                        if (((int (*)(int))local_4i->fA5C)((int)local_4i)) {
                            local_4i->fA54 = 1;
                        }
                    } else {
                        local_4i->fA54 = 1;
                    }
                }
            }
            break;
        case 5:
            local_4i->f18 = arg3 & 0xffff;
            local_4i->f1C = (u16)((u32)arg3 >> 16 & 0xffff);
            local_4i->f20 = 0;
            switch (arg2) {
            case 1:
                local_4i->f20 = 1;
            case 0:
                ;
            }
            break;
        case 16:
            func_006648F0("WM_CLOSE \n");
            func_00675D18(local_4i);
            PostQuitMessage(0);
            break;
        case 18:
            func_006648F0("WM_QUIT \n");
            local_4i->f60 = arg2;
            break;
        case 2:
            break;
        default:
            local_8e = 1;
        }
    }
    if (local_8e) {
        local_8e = DefWindowProcA(arg0, arg1, arg2, arg3);
    }
    return local_8e;
}

/* @draft 0x00676034 ff7 func_00676034 */
int func_00676034(int arg0, S_0040AA70_m8 *arg1)
{
    int local_120n[50];
    int local_58j;
    int local_54g;
    int local_50g;
    S_00428FFC_mC *local_4Ck;
    S_00428FFC_mC *local_48e;
    int local_44e;
    int local_40g;
    S_00428FFC_mC *local_3Cg;
    int local_38c;
    S_00428FFC_mC *local_34e;
    int local_30b;
    int local_2Cf;
    int local_28c;
    int local_24p;
    int local_20a;
    int local_1Cd;
    int local_18n;
    int local_14o;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_4i = 0;
    if (arg1->f9BC) {
        *(Block40 *)&local_2Cf = *(Block40 *)((char *)arg1 + 0x9c0);
        local_28c = (int)func_00675D2C;
    } else {
        local_2Cf = 11;
        local_28c = (int)func_00675D2C;
        local_24p = 0;
        local_20a = 0;
        local_1Cd = arg0;
        local_18n = 0;
        local_14o = LoadCursorA(0, 0x7f00);
        local_10o = GetStockObject(4);
        local_Ck = 0;
        local_8i = arg1->f9B8;
    }
    if ((u16)RegisterClassA((int)&local_2Cf)) {
        if (arg1->f964) {
            local_30b = -0x80000000;
        } else {
            local_30b = -0x7f360000;
        }
        if (arg1->f9E8) {
            local_30b = arg1->f9EC;
        }
        local_34e = arg1->f954;
        local_3Cg = arg1->f958;
        if (!arg1->f964) {
            local_54g = 0;
            local_50g = 0;
            local_4Ck = local_34e;
            local_48e = local_3Cg;
            AdjustWindowRect((int)&local_54g, local_30b, local_30b & 0x80000 ? 1 : 0);
            local_40g = (int)local_4Ck - local_54g + 1;
            local_44e = (int)local_48e - local_50g + 1;
        }
        local_38c = CreateWindowExA(0x40000, arg1->f9B8, arg1->f9B4, local_30b, -0x80000000, -0x80000000, (int)local_34e, (int)local_3Cg, 0, 0, arg0, 0);
        if (!arg1->f974) {
            ShowCursor(0);
        }
        arg1->f5C = local_38c;
        if (local_38c) {
            local_4i = 1;
            ShowWindow(local_38c, 1);
            UpdateWindow(local_38c);
            local_58j = GetDC(arg1->f5C);
            if (local_58j) {
                arg1->f04 = GetDeviceCaps(local_58j, 8);
                arg1->f08 = GetDeviceCaps(local_58j, 10);
                arg1->f0C = GetDeviceCaps(local_58j, 12);
                if (!arg1->f964 && (arg1->f95C > 0 && arg1->f95C != arg1->f0C)) {
                    sprintf((int)local_120n, (int)"Requested bits per pixel (%d) doesn't match desktop bits per pixel (%d)", arg1->f95C, arg1->f0C);
                    func_00676349(arg1, (char *)(int)local_120n, "ERROR", 0);
                    local_4i = 0;
                }
                if (!arg1->f95C) {
                    arg1->f95C = arg1->f0C;
                }
                ReleaseDC(arg1->f5C, local_58j);
            }
            if (local_4i && arg1->f9F0) {
                if (!((int (*)(int))arg1->f9F0)((int)arg1)) {
                    local_4i = 0;
                } else if (arg1->f9F8) {
                    ((int (*)(int))arg1->f9F8)((int)arg1);
                }
            }
        }
    }
    return local_4i;
}

/* @draft 0x00676349 ff7 func_00676349 */
int func_00676349(S_0040AA70_m8 *arg0, char *arg1, char *arg2, int arg3)
{
    int local_CCp[50];
    int local_4i;

    local_4i = 2;
    if (arg0) {
        sprintf((int)local_CCp, (int)D_009032EC, (int)arg2);
        func_006648F0((char *)(int)local_CCp);
        sprintf((int)local_CCp, (int)D_009032F0, (int)arg1);
        func_006648F0((char *)(int)local_CCp);
        if (arg0->f964) {
            local_4i = 1;
        } else if (arg0->f838) {
            local_4i = MessageBoxA(arg0->f5C, (int)arg1, (int)arg2, arg3);
        } else {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x006763FE ff7 func_006763FE */
S_0040AA70_m8 *func_006763FE(S_00675B36_8 *arg0)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675B36(arg0);
    if (local_4i) {
        local_4i->f954 = (S_00428FFC_mC *)640;
        local_4i->f958 = (S_00428FFC_mC *)480;
        local_4i->f848 = 0;
        local_4i->f84C = 0;
        local_4i->f850 = (S_00428FFC_mC *)640;
        local_4i->f854 = (S_00428FFC_mC *)480;
        local_4i->f858 = (S_00428FFC_mC *)((int)local_4i->f848 + (int)local_4i->f850 + (-1));
        local_4i->f85C = (S_00428FFC_mC *)((int)local_4i->f84C + (int)local_4i->f854 + (-1));
        local_4i->f95C = 16;
        local_4i->f964 = 1;
        local_4i->f968 = 1;
        local_4i->f96C = 0;
        local_4i->f960 = 2;
        local_4i->fA60 = 0;
        local_4i->f97C = 1;
        local_4i->f988 = 1;
        local_4i->f98C = 1;
        local_4i->f994 = 1;
        local_4i->f998 = 32;
        local_4i->f9B4 = (int)"DEFAULT";
        local_4i->f9B8 = (int)"DEFAULT CLASS";
        local_4i->f9F4 = (int)func_00675D18;
        local_4i->fA48 = 1;
    }
    return local_4i;
}

/* @draft 0x00676571 ff7 func_00676571 */
S_0040AA70_m8 *func_00676571(void)
{
    int local_8i[2];

    func_00675B10((S_00675B10_8 *)(int)local_8i);
    return func_006763FE((S_00675B36_8 *)(int)local_8i);
}

/* WHAT IT DOES: closes a counting period once the time in f30 has passed.
 * HOW: The clock is read, the difference to the reading kept at +80 is turned into a number, and
 *      when it reaches f30 the counter at +64 moves to +72, starts again at 0 and the reading is
 *      taken anew. The time over the limit is worked out and not used.
 * Entry: arg0 the graphics record.
 * Exit: the counters at +64 and +72 and the reading at +80 are renewed when the time has passed. */
/* @implements 0x00676593 ff7 func_00676593 */
void func_00676593(S_0067675A_8 *arg0)
{
    int local_20i[2];
    double local_18e;
    int local_10a[2];
    double local_8i;

    func_0065FE40((int)local_20i);
    func_0065FE70((int)local_20i, (int)arg0 + 80, (int)local_10a);
    local_8i = func_0065FEFD((S_0065FEFD_8 *)(int)local_10a);
    if (local_8i >= arg0->f30) {
        local_18e = local_8i - arg0->f30;
        *(double *)((char *)arg0 + 72) = *(double *)((char *)arg0 + 64);
        *(double *)((char *)arg0 + 64) = 0.0;
        func_0065FE40((int)arg0 + 80);
    }
}

/* @draft 0x0067661D ff7 func_0067661D */
int func_0067661D(S_0040AA70_m8 *arg0)
{
    int local_4i;

    local_4i = 0;
    if (!arg0->fA60) {
        if (arg0->f7C && ((Com24_0 *)arg0->f7C)->m24() == -0x7789fe3e) {
            local_4i |= !func_006646C9(((Com27_0 *)arg0->f7C)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 618);
        }
        if (arg0->f80 && ((Com24_0 *)arg0->f80)->m24() == -0x7789fe3e) {
            local_4i |= !func_006646C9(((Com27_0 *)arg0->f80)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 626);
        }
        if (arg0->f1CC && ((Com24_0 *)arg0->f1CC)->m24() == -0x7789fe3e) {
            local_4i |= func_006646C9(((Com27_0 *)arg0->f1CC)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 635);
        }
    }
    return !local_4i;
}

/* @draft 0x0067675A ff7 func_0067675A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067675A(S_0067675A_8 *arg0)
{
    int local_8Cl;
    int local_88f;
    int unused_84m[23];
    int local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    if (arg0->f964) {
        while (1) {
            local_4i = ((Com11_2 *)arg0->f7C)->m11(0, 1);
            if (!local_4i) {
                break;
            }
            if (local_4i == -0x7789fe3e && (local_4i = ((Com27_0 *)arg0->f7C)->m27()) != 0) {
                break;
            }
            if (local_4i != -0x7789fde4) {
                break;
            }
        }
    } else if (arg0->f7C && arg0->f80) {
        local_24d = 0;
        local_20e = 0;
        local_1Ce = arg0->f18;
        local_18c = arg0->f1C;
        local_14a = arg0->f10;
        local_10n = arg0->f14;
        local_Cj = arg0->f10 + arg0->f18;
        local_8h = arg0->f14 + arg0->f1C;
        local_28f = 0;
        if (((Com24_0 *)arg0->f7C)->m24() == -0x7789fe3e) {
            local_28f |= !func_006646C9(((Com27_0 *)arg0->f7C)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 700);
        }
        if (((Com24_0 *)arg0->f80)->m24() == -0x7789fe3e) {
            local_28f |= !func_006646C9(((Com27_0 *)arg0->f80)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 704);
        }
        if (!local_28f) {
            memset((char *)(int)&local_8Cl, 0, 100);
            local_8Cl = 100;
            local_88f = 8;
            func_006646C9(((Com5_5 *)arg0->f7C)->m5((int)&local_14a, (int)arg0->f80, (int)&local_24d, 0x1000000, (int)&local_8Cl), "C:\\lib\\src\\graphics\\directx.cpp", 724);
        }
    }
    func_00676593(arg0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00676965 ff7 func_00676965 */
void func_00676965(int arg0, s8 *arg1, int arg2)
{
    sprintf(arg2, (int)D_009033D0, arg0, (int)arg1);
}

/* @draft 0x00676983 ff7 func_00676983 */
S_00428FFC_mC *func_00676983(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 32, "C:\\lib\\src\\graphics\\directx.cpp", 752);
    return local_4i;
}

/* @draft 0x006769A7 ff7 func_006769A7 */
void func_006769A7(S_006769A7_8 *arg0)
{
    if (arg0) {
        func_0065F610(arg0->f14, "C:\\lib\\src\\graphics\\directx.cpp", 761);
        func_0065F610(arg0->f10, "C:\\lib\\src\\graphics\\directx.cpp", 762);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\directx.cpp", 763);
    }
}

/* @draft 0x006769FA ff7 func_006769FA */
void func_006769FA(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        if (!arg1->f68) {
            arg1->f68 = func_006997B0((S_00428FFC_mC *)(int)func_006769A7);
        }
        func_0069986E((int)arg0, arg1->f68);
    }
}

/* @draft 0x00676A34 ff7 func_00676A34 */
int __stdcall func_00676A34(int arg0, s8 *arg1, s8 *arg2, S_0040AA70_m8 *arg3)
{
    S_00428FFC_mC *local_D4p;
    S_0040AA70_m8 *local_D0;
    int local_CCl;
    int local_C8d[50];

    local_CCl = 1;
    if (arg0) {
        func_00676965((int)D_00DA422C, arg2, (int)local_C8d);
        func_006648F0((char *)(int)local_C8d);
        func_00676965((int)D_00903458, arg1, (int)local_C8d);
        func_006648F0((char *)(int)local_C8d);
        local_D0 = func_00675C9D(arg3);
        if (local_D0) {
            local_D4p = func_00676983();
            if (local_D4p) {
                *(Block16 *)local_D4p = *(Block16 *)arg0;
                *(int *)((char *)local_D4p + 16) = (int)func_0065FE14(arg2);
                *(int *)((char *)local_D4p + 20) = (int)func_0065FE14(arg1);
                func_006769FA(local_D4p, local_D0);
            }
        }
    }
    return local_CCl;
}

/* @draft 0x00676B39 ff7 func_00676B39 */
int __stdcall func_00676B39(S_00676B39_8 *arg0, S_0040AA70_m8 *arg1)
{
    S_0040AA70_m8 *local_D4p;
    int local_D0[50];
    int local_8e;
    int local_4i;

    local_4i = 1;
    local_8e = 0x100e;
    if (((arg0->f04 | 1) & local_8e) == local_8e) {
        sprintf((int)local_D0, (int)"DD MODE: W %d H %d P %d RGB %d BPP %d \n", arg0->f0C, arg0->f08, arg0->f10, arg0->f4C & 0x40 ? 1 : 0, arg0->f54);
        func_006648F0((char *)(int)local_D0);
        local_D4p = func_00675C9D(arg1);
        if (local_D4p) {
            local_D4p->f6C++;
            if (arg0->f0C == (int)local_D4p->f954 && (arg0->f08 == (int)local_D4p->f958 && (arg0->f4C & 0x40 && arg0->f54 == local_D4p->f95C))) {
                local_D4p->f70++;
                func_006648F0("DISPLAY MODE MATCH \n");
            }
        }
    }
    return local_4i;
}

/* @draft 0x00676C5C ff7 func_00676C5C */
S_00428FFC_mC *func_00676C5C(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 32, "C:\\lib\\src\\graphics\\directx.cpp", 872);
    return local_4i;
}

/* @draft 0x00676C80 ff7 func_00676C80 */
void func_00676C80(S_00676C80_8 *arg0)
{
    if (arg0) {
        func_0065F610(arg0->f10, "C:\\lib\\src\\graphics\\directx.cpp", 881);
        func_0065F610(arg0->f14, "C:\\lib\\src\\graphics\\directx.cpp", 882);
        func_0065F610(arg0->f18, "C:\\lib\\src\\graphics\\directx.cpp", 883);
        func_0065F610(arg0->f1C, "C:\\lib\\src\\graphics\\directx.cpp", 884);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\directx.cpp", 886);
    }
}

/* @draft 0x00676D05 ff7 func_00676D05 */
void func_00676D05(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        if (!arg1->f2BC) {
            arg1->f2BC = func_006997B0((S_00428FFC_mC *)(int)func_00676C80);
        }
        func_0069986E((int)arg0, arg1->f2BC);
    }
}

/* @draft 0x00676D48 ff7 func_00676D48 */
int __stdcall func_00676D48(int arg0, s8 *arg1, s8 *arg2, int *arg3, int *arg4, S_0040AA70_m8 *arg5)
{
    S_00428FFC_mC *local_D4p;
    S_0040AA70_m8 *local_D0;
    int local_CCl;
    int local_C8d[50];

    local_CCl = 0;
    local_CCl = 1;
    if (arg0) {
        func_00676965((int)D_00DA4230, arg2, (int)local_C8d);
        func_006648F0((char *)(int)local_C8d);
        func_00676965((int)D_0090355C, arg1, (int)local_C8d);
        func_006648F0((char *)(int)local_C8d);
        local_D0 = func_00675C9D(arg5);
        if (local_D0) {
            local_D4p = func_00676C5C();
            if (local_D4p) {
                *(Block16 *)local_D4p = *(Block16 *)arg0;
                *(int *)((char *)local_D4p + 16) = (int)func_0065FE14(arg2);
                *(int *)((char *)local_D4p + 20) = (int)func_0065FE14(arg1);
                *(int *)((char *)local_D4p + 24) = (int)func_0065FDCF(*arg3, (int)arg3);
                *(int *)((char *)local_D4p + 28) = (int)func_0065FDCF(*arg4, (int)arg4);
                func_00676D05(local_D4p, local_D0);
            }
        }
    }
    return local_CCl;
}

/* @draft 0x00676E95 ff7 func_00676E95 */
int func_00676E95(int arg0, S_00676E95_C *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg1->f04 && arg1->f04 & arg0) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x00676EC4 ff7 func_00676EC4 */
int func_00676EC4(S_00676E95_C *arg0, S_0040AA70_m8 *arg1)
{
    int local_4i;

    local_4i = 0;
    if (func_00676E95(1, arg0)) {
        switch (arg0->f08) {
        case 1:
            if (!arg1->f994) {
                local_4i = 1;
            }
            break;
        case 2:
            if (arg1->f994) {
                local_4i = 1;
            }
        }
    }
    return local_4i;
}

/* @draft 0x00676F29 ff7 func_00676F29 */
int func_00676F29(S_00676F29_8 *arg0, int *arg1)
{
    S_00676F29_m14 *local_14i;
    S_00676E95_C *local_10d;
    int local_Cf;
    int local_8f;
    S_0040AA70_m8 *local_4i;

    local_8f = 1;
    local_Cf = 0;
    local_4i = func_00675C8B();
    if (local_4i) {
        local_14i = arg0->f18;
        local_10d = arg0->f1C;
        if (local_4i->f988) {
            if (!local_14i->f04 && func_00676EC4(local_10d, local_4i)) {
                local_Cf = 1;
            }
        } else if (local_14i->f04) {
            local_Cf = 1;
        }
        if (local_Cf) {
            *arg1 = (int)arg0;
            local_8f = 0;
        }
    }
    return local_8f;
}

/* @draft 0x00676FBB ff7 func_00676FBB */
int *func_00676FBB(int arg0)
{
    int *local_8a;
    S_0040AA70_m8 *local_4i;

    local_8a = 0;
    local_4i = func_00675C8B();
    if (local_4i) {
        local_8a = (int *)*(int *)((char *)local_4i + arg0 * 4 + 124);
    }
    return local_8a;
}

/* WHAT IT DOES: gives the surface that is drawn into.
 * HOW: The surfaces stand in a row from +124. With more than one of them the second is taken, the
 *      first back surface, otherwise the first.
 * Entry: arg0 the graphics record; f960 is the number of surfaces.
 * Exit: the surface. */
/* @implements 0x00676FEA ff7 func_00676FEA */
int *func_00676FEA(S_0040AA70_m8 *arg0)
{
    int local_8a;
    int *local_4i;

    if (arg0->f960 > 1) {
        local_8a = 1;
    } else {
        local_8a = 0;
    }
    local_4i = (int *)*(int *)((char *)arg0 + local_8a * 4 + 124);
    return local_4i;
}

/* @draft 0x00677020 ff7 func_00677020 */
int *func_00677020(int *arg0, int arg1)
{
    int *local_4i;

    local_4i = 0;
    if (func_006646C9(((Com0_2 *)arg0)->m0(arg1, (int)&local_4i), "C:\\lib\\src\\graphics\\directx.cpp", 0x433)) {
    } else {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x00677065 ff7 func_00677065 */
int func_00677065(S_00677761_m4B8 *arg0, S_0040AA70_m8 *arg1)
{
    arg1->f2C4 = func_00677020(func_00676FEA(arg1), (int)arg0);
    return (int)arg1->f2C4 != 0;
}

/* @draft 0x0067709D ff7 func_0067709D */
int *func_0067709D(int arg0, S_0040AA70_m8 *arg1)
{
    int *local_4i;

    local_4i = 0;
    if (func_006646C9(((Com8_3 *)arg1->f2DC)->m8(arg0, (int)func_00676FEA(arg1), (int)&local_4i), "C:\\lib\\src\\graphics\\directx.cpp", 0x44b)) {
    } else {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x006770FC ff7 func_006770FC */
int func_006770FC(S_00677761_m4B8 *arg0, S_0040AA70_m8 *arg1)
{
    arg1->f2E0 = func_0067709D((int)arg0, arg1);
    return (int)arg1->f2E0 != 0;
}

/* @draft 0x0067712B ff7 func_0067712B */
S_00428FFC_mC *func_0067712B(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 132, "C:\\lib\\src\\graphics\\directx.cpp", 0x462);
    return local_4i;
}

/* @draft 0x00677152 ff7 func_00677152 */
void func_00677152(S_00677152_8 *arg0)
{
    if (arg0) {
        func_0065F610(arg0->f80, "C:\\lib\\src\\graphics\\directx.cpp", 0x46b);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\directx.cpp", 0x46c);
    }
}

/* @draft 0x0067718F ff7 func_0067718F */
int func_0067718F(S_0067718F_8 *arg0, S_0067718F_C *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg0->f28 == arg1->f28) {
        if (arg0->f3C == arg1->f3C) {
            local_4i = 0;
        } else if (arg0->f3C < arg1->f3C) {
            local_4i = -1;
        } else {
            local_4i = 1;
        }
    } else if (arg0->f28 < arg1->f28) {
        local_4i = -1;
    } else {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x00677204 ff7 func_00677204 */
void func_00677204(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    if (!arg1->f2C8) {
        arg1->f2C8 = (S_00699940_C *)func_006997B0((S_00428FFC_mC *)(int)func_00677152);
    }
    func_00699C6D((int)func_0067718F, (int)arg0, (S_00428FFC_mC *)arg1->f2C8);
}

/* @draft 0x00677246 ff7 func_00677246 */
int __stdcall func_00677246(int *arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_Cb;
    S_00428FFC_mC *local_8;
    S_0040AA70_m8 *local_4i;

    if (arg1) {
        local_4i = func_00675C9D(arg1);
        if (local_4i) {
            local_Cb = func_0067712B();
            local_8 = local_Cb;
            if (local_8) {
                local_8->f80 = func_0065FDCF(*arg0, (int)arg0);
                func_00685680((S_00685680_8 *)((int)arg0 + 72), (S_006854F2_1C *)local_8);
                func_00677204(local_8, local_4i);
            }
            local_8 = 0;
        }
    }
    return 1;
}

/* @draft 0x006772CB ff7 func_006772CB */
int func_006772CB(S_006772CB_8 *arg0)
{
    int local_CCp[50];
    int local_4i;

    local_4i = 1;
    if (arg0) {
        sprintf((int)local_CCp, (int)"  PALETTE %d BITS %d RGBA %d:%d:%d:%d \n", arg0->f10, arg0->f28, arg0->f30, arg0->f34, arg0->f38, arg0->f3C);
        func_006648F0((char *)(int)local_CCp);
    }
    return local_4i;
}

/* @draft 0x00677335 ff7 func_00677335 */
int func_00677335(int arg0, int arg1)
{
    int local_4i;

    local_4i = 0;
    switch (arg0) {
    case 8:
        if (arg1 & 0x800) {
            local_4i = 1;
        }
        break;
    case 16:
        if (arg1 & 0x400) {
            local_4i = 1;
        }
        break;
    case 24:
        if (arg1 & 0x200) {
            local_4i = 1;
        }
        break;
    case 32:
        if (arg1 & 0x100) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* WHAT IT DOES: picks the depth for a Z buffer from the depths a device supports.
 * HOW: The depths of D_00903210 are tried in their order, 16, 32, 8 and 24, and func_00677335
 *      tells whether the mask has the bit of the depth. The 0 at the end of the table stops the
 *      search.
 * Entry: arg0 the mask of the supported depths.
 * Exit: the first depth that fits, or 0 when none does. */
/* @implements 0x006773F2 ff7 func_006773F2 */
int func_006773F2(int arg0)
{
    int local_8a;
    u32 local_4i;

    local_8a = 0;
    do {
        local_4i = D_00903210[local_8a];
        if (func_00677335(local_4i, arg0)) {
            break;
        }
        local_8a++;
    } while (local_4i > 0);
    return local_4i;
}

/* @draft 0x00677438 ff7 func_00677438 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00677438(S_00677438_8 *arg0)
{
    memset((char *)arg0, 0, 204);
    arg0->f00 = 204;
    arg0->f64 = 56;
    arg0->f2C = 56;
    arg0->f10 = 8;
    arg0->f1C = 16;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0067747C ff7 func_0067747C */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0067747C(S_0067747C_8 *arg0)
{
    memset((char *)arg0, 0, 108);
    arg0->f00 = 108;
    arg0->f48 = 32;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006774A2 ff7 func_006774A2 */
int func_006774A2(void)
{
    return 1;
}

/* @draft 0x006774AC ff7 func_006774AC */
void func_006774AC(void)
{
}

/* @draft 0x006774B1 ff7 func_006774B1 */
int func_006774B1(S_00428FFC_mC *arg0)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_0069E324_8 *local_8g;
    int local_4i;

    local_4i = 0;
    if (arg0) {
        arg0->f2E8 = func_006997B0((S_00428FFC_mC *)(int)func_0069DAF0);
        arg0->f944 = func_00689374((S_0040AA70_m8 *)arg0);
        func_00689C7E(arg0);
        func_0069DCDF((S_0040AA70_m8 *)arg0);
        arg0->f794 = func_006847B8();
        arg0->f798 = func_006847B8();
        func_0065FBC2(252, (int)arg0->f798);
        arg0->f914 = func_006A21DC((S_00428FFC_mC *)(int)func_0067E088);
        func_006648F0("MATRIX INITIALIZE \n");
        if (arg0->f998 > 0) {
            local_8g = func_0069E264(arg0->f998);
            if (local_8g) {
                arg0->f2F4 = local_8g;
                for (local_Ch = 0; local_Ch < local_8g->f00; local_Ch++) {
                    local_8g->f08[local_Ch] = (int)func_00679A70();
                }
            }
            local_8g = func_0069E264(arg0->f998);
            if (local_8g) {
                arg0->f2F8 = local_8g;
                for (local_Ch = 0; local_Ch < local_8g->f00; local_Ch++) {
                    local_8g->f08[local_Ch] = (int)func_00679A70();
                }
            }
        }
        arg0->f2FC = func_00679A70();
        local_10c = 0x800;
        local_18f = 0x10000;
        local_14d = 512;
        arg0->f920 = func_00664FBB(local_10c, local_18f, local_14d);
        arg0->f300 = func_0068DEEA(512);
        arg0->f910 = func_00670767(50, 256, 50, 256, arg0);
        arg0->f918 = func_0069E264(20);
        if (arg0->f918) {
            for (local_1Ck = 0; local_1Ck < arg0->f918->f00; local_1Ck++) {
                arg0->f918->f08[local_1Ck] = (int)func_0065FA29(1, 30, "C:\\lib\\src\\graphics\\directx.cpp", 0x590);
                if (arg0->f918->f08[local_1Ck]) {
                    func_006613F9((S_006613F9_8 *)arg0->f918->f08[local_1Ck]);
                }
            }
        }
        func_0065FE40((int)arg0 + 80);
        arg0->f938 = func_0069E163(100);
        local_4i = 1;
    }
    return local_4i;
}

/* WHAT IT DOES: sets up DirectDraw and Direct3D for the renderer described by arg0: the driver
 *      table, the surfaces, the Z buffer, the texture formats, the viewports and the state blocks.
 *      The steps are written to the log.
 * HOW: fA60 picks the driver table (0 and 1 are built in, 2 is made by the function in fA88) and
 *      fA74 says which parts follow. Bit 0: the devices are listed and created, the caps of the
 *      hardware and of the emulation are copied into the record, the display mode is set when f964
 *      asks for the full screen, and the front surface with f960 - 1 back surfaces is created. In
 *      a window the back surfaces are made one by one with a clipper. Bit 1: a Direct3D device is
 *      chosen from the list in f2BC, a Z buffer is made when f97C and f98C ask for it, the texture
 *      formats are listed and the two viewports are set up. At the end the surface is locked and
 *      unlocked once as a test, the color tables of fA44 are filled and the screen is cleared.
 * Entry: arg0 the graphics record with the window, the size, the depth and the options filled in;
 *      it may be 0.
 * Exit: what func_006774B1 answers, which makes the rest of the state; 0 when an earlier step
 *      failed that cannot be passed over. f64 says whether the devices were set up. */
/* @implements 0x00677761 ff7 func_00677761 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00677761(S_0040AA70_m8 *arg0)
{
    int local_870m;
    int local_86Cp;
    int local_868m;
    int local_864n;
    S_0066003E_m8 *local_860o;
    int local_85Cb[11];
    int local_830o[11];
    int local_804a[51];
    int local_738a[51];
    int local_66Cd[6];
    int local_654b;
    int unused_650c[20];
    int local_600d[50];
    int local_538d;
    int local_534d;
    S_00428FFC_mC *local_530a;
    S_00428FFC_mC *local_52Cd;
    int unused_528e[2];
    int local_520b;
    int unused_51Ci[19];
    int local_4D0k;
    int local_4CCn;
    int local_4C8h;
    int local_4C4h;
    int *local_4C0h;
    int local_4BCk;
    S_00677761_m4B8 *local_4B8i;
    S_00677761_m4B8 *local_4B4i;
    int local_4B0j;
    int local_4ACa;
    S_00428FFC_mC *local_4A8j;
    S_00428FFC_mC *local_4A4k;
    int unused_4A0c[22];
    int local_448n;
    int local_444o;
    int local_440o;
    int local_43Cb;
    int local_438o;
    int local_434l;
    int local_430l;
    S_00428FFC_mC *local_42Co;
    S_00428FFC_mC *local_428;
    int unused_424m;
    int local_420n;
    int unused_41Cp[20];
    int local_3CCj;
    int local_3C8g;
    int local_3C4g;
    int local_3C0g;
    int local_3BCk;
    int local_3B8h;
    int local_3B4h;
    int unused_3B0[89];
    int *local_24Ca;
    int local_248n[91];
    int *local_DCf;
    int *local_D8c;
    int local_D4d;
    int local_D0e;
    int local_CCh;
    int local_C8d[50];

    func_006648F0("INITIALIZE DD/D3D START \n");
    local_CCh = 0;
    if (arg0) {
        switch (arg0->fA60) {
        case 0:
            arg0->f934 = func_006A2F40(arg0);
            arg0->fA74 = 3;
            break;
        case 1:
            arg0->f934 = func_006A2CB0((int)arg0);
            arg0->fA74 = 1;
            arg0->f97C = 0;
            break;
        case 2:
            local_D4d = arg0->fA88;
            if (local_D4d) {
                arg0->f934 = (S_0066003E_m8 *)((int (*)(int))local_D4d)((int)arg0);
                local_CCh = 1;
            }
            break;
        default:
            return 0;
        }
        if (arg0->f934) {
        } else {
            return 0;
        }
        if (!arg0->f968) {
            arg0->f964 = 1;
        }
        if (arg0->fA74 & 1) {
            local_D0e = 0;
            if (func_006646C9(DirectDrawEnumerateA((int)func_00676A34, (int)func_00675C95(arg0)), "C:\\lib\\src\\graphics\\directx.cpp", 0x5ec) && !arg0->f968) {
                if (arg0->f68 && *(int *)((char *)arg0->f68 + 8) > 0) {
                    local_D0e = *(int *)(*(int *)((char *)arg0->f68 + 12) + 4);
                } else {
                    arg0->f968 = 1;
                }
            }
            if (!arg0->f968 && (arg0->f964 && func_006646C9(DirectDrawCreate(0, (int)arg0 + 584, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x605))) {
                local_D8c = arg0->f248;
                func_0067747C((S_0067747C_8 *)((int)arg0 + 592));
                if (func_006646C9(((Com12_1 *)local_D8c)->m12((int)arg0 + 592), "C:\\lib\\src\\graphics\\directx.cpp", 0x60d)) {
                    arg0->f24C = 1;
                }
                if (func_006646C9(((Com20_2 *)local_D8c)->m20(arg0->f5C, 8), "C:\\lib\\src\\graphics\\directx.cpp", 0x612)) {
                    func_006646C9(((Com21_3 *)local_D8c)->m21((int)arg0->f954, (int)arg0->f958, arg0->f95C), "C:\\lib\\src\\graphics\\directx.cpp", 0x614);
                }
            }
            if (func_006646C9(DirectDrawCreate(local_D0e, (int)arg0 + 116, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x61d)) {
                local_DCf = arg0->f74;
                if (arg0->f964) {
                    func_0067747C((S_0067747C_8 *)((int)arg0 + 476));
                    if (func_006646C9(((Com12_1 *)local_DCf)->m12((int)arg0 + 476), "C:\\lib\\src\\graphics\\directx.cpp", 0x62a)) {
                        arg0->f1D8 = 1;
                    }
                }
                memset((char *)(int)&local_3B8h, 0, 364);
                memset((char *)(int)local_248n, 0, 364);
                local_3B8h = 364;
                local_248n[0] = 364;
                if (func_006646C9(((Com11_2 *)arg0->f74)->m11((int)&local_3B8h, (int)local_248n), "C:\\lib\\src\\graphics\\directx.cpp", 0x637)) {
                    *(Block364 *)((char *)arg0 + 0x4bc) = *(Block364 *)&local_3B8h;
                    *(Block364 *)((char *)arg0 + 0x628) = *(Block364 *)local_248n;
                    if (arg0->f948) {
                        func_006648F0("HAL \n");
                        func_0067E52F((S_0067E52F_8 *)(int)&local_3B8h);
                        func_006648F0("HEL \n");
                        func_0067E52F((S_0067E52F_8 *)(int)local_248n);
                    }
                }
                local_24Ca = 0;
                if (func_006646C9(((Com0_2 *)local_DCf)->m0((int)D_007ADF80, (int)arg0 + 120), "C:\\lib\\src\\graphics\\directx.cpp", 0x648)) {
                    local_24Ca = arg0->f78;
                    func_006648F0("DIRECT DRAW 2 \n");
                }
                if (local_24Ca && !(local_3B4h & 0x2000000)) {
                    local_3BCk = 64;
                    if (func_006646C9(((Com23_3 *)local_24Ca)->m23((int)&local_3BCk, (int)&local_3C0g, (int)&local_3C4g), "C:\\lib\\src\\graphics\\directx.cpp", 0x656)) {
                        sprintf((int)local_C8d, (int)"TOTAL %d FREE %d \n", local_3C0g, local_3C4g);
                        func_006648F0((char *)(int)local_C8d);
                    }
                }
                func_006646C9(((Com8_4 *)local_DCf)->m8(0, 0, (int)func_00675C95(arg0), (int)func_00676B39), "C:\\lib\\src\\graphics\\directx.cpp", 0x664);
                if (func_006646C9(((Com0_2 *)local_DCf)->m0((int)D_007AE180, (int)arg0 + 704), "C:\\lib\\src\\graphics\\directx.cpp", 0x670)) {
                    func_006646C9(((Com4_2 *)arg0->f2C0)->m4((int)func_00676D48, (int)func_00675C95(arg0)), "C:\\lib\\src\\graphics\\directx.cpp", 0x672);
                }
                if (0) {
                    /* left out by the compiler */
                }
                if (0) {
                    /* left out by the compiler */
                }
                if (arg0->f964) {
                    if (arg0->f70 <= 0) {
                        func_006648F0("NO REQUESTED DISPLAY MODES SUPPORTED \n");
                    }
                    if (func_006646C9(((Com20_2 *)local_DCf)->m20(arg0->f5C, 17), "C:\\lib\\src\\graphics\\directx.cpp", 0x68b)) {
                        func_006648F0("EXCLUSIVE MODE \n");
                        if (func_006646C9(((Com21_3 *)local_DCf)->m21((int)arg0->f954, (int)arg0->f958, arg0->f95C), "C:\\lib\\src\\graphics\\directx.cpp", 0x69a)) {
                        } else {
                            return 0;
                        }
                    }
                } else {
                    func_006646C9(((Com20_2 *)local_DCf)->m20(arg0->f5C, 8), "C:\\lib\\src\\graphics\\directx.cpp", 0x6a9);
                }
                if (local_3B4h & 0x2000000) {
                    func_006648F0("DIRECT DRAW: NO HARDWARE \n");
                    arg0->f96C = 1;
                }
                memset((char *)(int)&local_3C8g, 0, 4);
                func_0067747C((S_0067747C_8 *)(int)&local_434l);
                local_430l = 1;
                if (arg0->f960 <= 0) {
                    arg0->f960 = 1;
                }
                if (arg0->f960 > 3) {
                    arg0->f960 = 3;
                }
                local_428 = arg0->f954;
                local_42Co = arg0->f958;
                if (arg0->f964) {
                    if (arg0->f960 > 1) {
                        local_430l |= 0x20;
                        local_3CCj |= 0x18;
                    }
                } else {
                    local_3CCj |= 0x20;
                }
                local_3CCj |= 0x200;
                if (0) {
                    local_438o = 0;
                    if (arg0->f540 & 0x4000) {
                        local_438o = 1;
                    }
                    if (arg0->f96C) {
                        local_3CCj |= 0x800;
                    } else if (local_438o) {
                        local_3CCj |= 0x4000;
                    } else {
                        local_3CCj |= 0x800;
                    }
                } else if (arg0->f96C) {
                    local_3CCj |= 0x800;
                } else {
                    local_3CCj |= 0x4000;
                }
                if (arg0->f97C) {
                    local_3CCj |= 0x2000;
                }
                local_420n = arg0->f960 - 1;
                if (func_006646C9(((Com6_3 *)local_DCf)->m6((int)&local_434l, (int)arg0 + 124, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x70b)) {
                    if (arg0->f948) {
                        func_006648F0("DD FRONT SURFACE \n");
                        ((Com14_1 *)arg0->f7C)->m14((int)&local_43Cb);
                        func_0067E3A4((int *)(int)&local_43Cb);
                    }
                    func_0067747C((S_0067747C_8 *)((int)arg0 + 136));
                    func_006646C9(((Com22_1 *)arg0->f7C)->m22((int)arg0 + 136), "C:\\lib\\src\\graphics\\directx.cpp", 0x71c);
                    if (arg0->f964) {
                        for (local_444o = 1; local_444o < arg0->f960; local_444o++) {
                            local_3C8g = 4;
                            if (func_006646C9(((Com12_2 *)arg0->f7C)->m12((int)&local_3C8g, local_444o * 4 + (int)arg0 + 124), "C:\\lib\\src\\graphics\\directx.cpp", 0x728)) {
                                if (arg0->f948) {
                                    func_006648F0("DD BACK SURFACE \n");
                                    ((Com14_1 *)*(int *)((char *)arg0 + local_444o * 4 + 124))->m14((int)&local_440o);
                                    func_0067E3A4((int *)(int)&local_440o);
                                }
                                func_0067967E(arg0->f978, (int *)*(int *)((char *)arg0 + local_444o * 4 + 124));
                                func_0067747C((S_0067747C_8 *)((int)arg0 + local_444o * 108 + 136));
                                func_006646C9(((Com22_1 *)*(int *)((char *)arg0 + local_444o * 4 + 124))->m22((int)arg0 + local_444o * 108 + 136), "C:\\lib\\src\\graphics\\directx.cpp", 0x73a);
                                local_CCh = 1;
                            } else {
                                local_CCh = 0;
                                break;
                            }
                        }
                    } else {
                        if (func_006646C9(((Com4_3 *)local_DCf)->m4(0, (int)arg0 + 468, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x74c) && func_006646C9(((Com8_2 *)arg0->f1D4)->m8(0, arg0->f5C), "C:\\lib\\src\\graphics\\directx.cpp", 0x74e)) {
                            func_006646C9(((Com28_1 *)arg0->f7C)->m28((int)arg0->f1D4), "C:\\lib\\src\\graphics\\directx.cpp", 0x751);
                        }
                        memset((char *)(int)&local_3C8g, 0, 4);
                        func_0067747C((S_0067747C_8 *)(int)&local_4B0j);
                        local_4ACa = 7;
                        local_4A4k = arg0->f954;
                        local_4A8j = arg0->f958;
                        local_448n |= 0x40;
                        if (arg0->f97C) {
                            local_448n |= 0x2000;
                        }
                        if (arg0->f970) {
                            local_448n |= 0x800;
                        } else {
                            local_448n |= 0x4000;
                        }
                        for (local_444o = 1; local_444o < arg0->f960; local_444o++) {
                            if (func_006646C9(((Com6_3 *)local_DCf)->m6((int)&local_4B0j, local_444o * 4 + (int)arg0 + 124, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x775)) {
                                if (func_006646C9(((Com28_1 *)arg0->f7C)->m28((int)arg0->f1D4), "C:\\lib\\src\\graphics\\directx.cpp", 0x778)) {
                                    func_0067747C((S_0067747C_8 *)((int)arg0 + local_444o * 108 + 136));
                                    func_006646C9(((Com22_1 *)*(int *)((char *)arg0 + local_444o * 4 + 124))->m22((int)arg0 + local_444o * 108 + 136), "C:\\lib\\src\\graphics\\directx.cpp", 0x77b);
                                    func_0067967E(arg0->f978, (int *)*(int *)((char *)arg0 + local_444o * 4 + 124));
                                    local_CCh = 1;
                                } else {
                                    local_CCh = 0;
                                    break;
                                }
                            } else {
                                local_CCh = 0;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (arg0->fA74 & 2) {
            if (local_CCh && arg0->f97C) {
                local_CCh = 0;
                local_4B4i = 0;
                func_006999F7((S_00428FFC_mC *)(int)func_00676F29, (int)&local_4B4i, arg0->f2BC);
                if (local_4B4i) {
                    local_CCh = 1;
                    local_4B8i = local_4B4i;
                    if (!arg0->f988) {
                        local_4BCk = local_4B8i->f18->fA0;
                        if (!local_4BCk) {
                            arg0->f98C = 0;
                        }
                    }
                    if (arg0->f97C && arg0->f98C) {
                        local_CCh = 0;
                        if (arg0->f960 > 1) {
                            local_4C4h = 1;
                        } else {
                            local_4C4h = 0;
                        }
                        local_4C0h = func_00676FBB(local_4C4h);
                        if (local_4C0h) {
                            func_0067747C((S_0067747C_8 *)(int)&local_538d);
                            local_534d = 71;
                            local_52Cd = arg0->f954;
                            local_530a = arg0->f958;
                            local_4D0k |= 0x20000;
                            if (arg0->f988) {
                                local_4BCk = local_4B8i->f1C->fA0;
                                local_4CCn = 1;
                            } else {
                                local_4BCk = local_4B8i->f18->fA0;
                                local_4CCn = 0;
                            }
                            local_4C8h = 0;
                            if (func_00677335(arg0->f990, local_4BCk)) {
                                local_4C8h = 1;
                            }
                            if (local_4C8h) {
                                local_520b = arg0->f990;
                            } else {
                                local_520b = func_006773F2(local_4BCk);
                            }
                            if (local_4CCn) {
                                local_4D0k |= 0x800;
                            } else {
                                local_4D0k |= 0x4000;
                            }
                            if (func_006646C9(((Com6_3 *)arg0->f74)->m6((int)&local_538d, (int)arg0 + 460, 0), "C:\\lib\\src\\graphics\\directx.cpp", 0x7ff) && func_006646C9(((Com3_1 *)local_4C0h)->m3((int)arg0->f1CC), "C:\\lib\\src\\graphics\\directx.cpp", 0x801)) {
                                func_0067747C((S_0067747C_8 *)(int)local_66Cd);
                                func_006646C9(((Com22_1 *)arg0->f1CC)->m22((int)local_66Cd), "C:\\lib\\src\\graphics\\directx.cpp", 0x80f);
                                sprintf((int)local_600d, (int)"%d-BIT Z BUFFER CREATED IN %s \n", local_654b, D_00903228[local_4CCn]);
                                func_006648F0((char *)(int)local_600d);
                                local_CCh = 1;
                            }
                        }
                    }
                    if (local_CCh && func_00677065(local_4B8i, arg0)) {
                        func_00677438((S_00677438_8 *)(int)local_804a);
                        func_00677438((S_00677438_8 *)(int)local_738a);
                        if (func_006646C9(((Com4_2 *)arg0->f2C4)->m4((int)local_804a, (int)local_738a), "C:\\lib\\src\\graphics\\directx.cpp", 0x827)) {
                            *(Block204 *)((char *)arg0 + 804) = *(Block204 *)local_804a;
                            *(Block204 *)((char *)arg0 + 0x3f0) = *(Block204 *)local_738a;
                            func_006648F0("HAL \n");
                            func_0067F569(arg0->f948, (S_0067F569_C *)(int)local_804a, (S_0067EAE2_C *)((int)arg0 + 772), (S_0067EAE2_C *)((int)arg0 + 780));
                            func_006648F0("HEL \n");
                            func_0067F569(arg0->f948, (S_0067F569_C *)(int)local_738a, (S_0067EAE2_C *)((int)arg0 + 788), (S_0067EAE2_C *)((int)arg0 + 796));
                        }
                        local_CCh = 0;
                        if (func_006646C9(((Com14_2 *)arg0->f2C4)->m14((int)func_00677246, (int)func_00675C95(arg0)), "C:\\lib\\src\\graphics\\directx.cpp", 0x835)) {
                            func_006648F0("TEXTURE FORMATS: \n");
                            func_00699A61((int)func_006772CB, 0, arg0->f2C8);
                            arg0->f2CC = local_4B8i;
                            local_CCh = 1;
                        }
                    }
                    if (arg0->f984) {
                        if (local_CCh) {
                            func_006648F0("INITIALIZE D3D 2 \n");
                            if (func_0069EC72(arg0)) {
                                local_CCh = 1;
                            } else {
                                local_CCh = 0;
                            }
                        }
                        if (local_CCh) {
                            local_CCh = func_006770FC(local_4B8i, arg0);
                        }
                    }
                }
                if (!local_CCh) {
                    return local_CCh;
                }
                func_006648F0("VIEWPORT INITIALIZE \n");
                func_006A23A2(arg0);
                func_006A254A((S_006A2455_18 *)(int)local_830o, arg0);
                func_006A2573((int)local_830o, arg0);
                arg0->f2D4 = func_00679723(arg0);
                func_006648F0("VIEWPORT 2 INITIALIZE \n");
                func_006A2656(arg0);
                func_006A27D3((S_006A270F_18 *)(int)local_85Cb, arg0);
                func_006A27FC((int)local_85Cb, arg0);
                if (arg0->f984 && local_CCh) {
                    if (func_0069ECFA(1, 1, func_00676FBB(1), arg0->f2E4, arg0)) {
                        local_CCh = 1;
                    } else {
                        local_CCh = 0;
                    }
                }
            }
            if (local_CCh && arg0->f308 & 2) {
                arg0->fA78 |= 1;
            }
        }
        arg0->f64 = local_CCh;
        if (local_CCh) {
            func_006648F0("LOCK UNLOCK TEST \n");
            if (func_00660010(4)) {
                func_0066003E(1);
            }
        }
        if (local_CCh) {
            func_00685A26((int *)(arg0->fA44 + 0x9000), (int *)(arg0->fA44 + 0x9410), (int *)(arg0->fA44 + 0x9820), (S_00428FFC_mC *)((int)arg0 + 0x79c));
            arg0->fA34 = (int *)(arg0->fA44 + 0x9008);
            arg0->fA38 = (int *)(arg0->fA44 + 0x9418);
            arg0->fA3C = (int *)(arg0->fA44 + 0x9828);
            local_860o = func_0066667E(arg0);
            ((int (*)(int))local_860o->f00)((int)arg0);
        }
        if (local_CCh) {
            local_868m = 0;
            local_86Cp = 0;
            local_870m = 0;
            local_864n = 0x3f800000;
            func_0066014A(0, 0, (int)arg0->f954, (int)arg0->f958, arg0);
            func_0066022C((int)&local_870m, arg0);
            func_006600F6(arg0);
            func_0066006C(arg0);
            func_006600F6(arg0);
        }
        local_CCh = func_006774B1((S_00428FFC_mC *)arg0);
        func_006648F0("INITIALIZE DD/D3D END \n");
    }
    return local_CCh;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00678CDA ff7 func_00678CDA */
void func_00678CDA(S_0040AA70_m8 *arg0)
{
    int local_Cb;
    S_0069E324_8 *local_8;
    int local_4i;

    func_0069E134(arg0->f938);
    func_00664F7C((S_00428FFC_mC *)arg0->f920);
    func_00689C2D(arg0);
    func_006892B0(arg0->f944, (int)arg0);
    arg0->f944 = 0;
    func_0069DF71(arg0);
    func_006847A0(arg0->f798);
    arg0->f798 = 0;
    func_006847A0(arg0->f794);
    arg0->f794 = 0;
    if (arg0->f918) {
        for (local_4i = 0; local_4i < arg0->f918->f00; local_4i++) {
            func_0065F610(arg0->f918->f08[local_4i], "C:\\lib\\src\\graphics\\directx.cpp", 0x902);
        }
        func_0069E230(arg0->f918);
    }
    local_8 = arg0->f2F8;
    if (local_8) {
        for (local_Cb = 0; local_Cb < local_8->f00; local_Cb++) {
            func_00679A4F(local_8->f08[local_Cb]);
        }
        func_0069E230(local_8);
    }
    local_8 = arg0->f2F4;
    if (local_8) {
        for (local_Cb = 0; local_Cb < local_8->f00; local_Cb++) {
            func_00679A4F(local_8->f08[local_Cb]);
        }
        func_0069E230(local_8);
    }
    func_00679A4F((int)arg0->f2FC);
    func_0068DEBD(arg0->f300);
    arg0->f300 = 0;
    func_0067065A((int *)arg0->f910);
    arg0->f910 = 0;
    func_006A21B0(arg0->f914);
    arg0->f914 = 0;
    func_00699831((S_00698356_m4 *)((int)arg0 + 744));
}

/* @draft 0x00678F0B ff7 func_00678F0B */
void func_00678F0B(S_0040AA70_m8 *arg0)
{
    int local_18;
    S_0066003E_m8 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    func_006648F0("UNINITIALIZE DD \n");
    if (arg0) {
        local_8g = 0;
        local_Cg = 0;
        local_10e = 0;
        local_4i = 0x3f800000;
        func_0066022C((int)&local_10e, arg0);
        func_006600F6(arg0);
        func_0066006C(arg0);
        func_006600F6(arg0);
        func_00678CDA(arg0);
        local_14g = func_0066667E(arg0);
        ((int (*)(int))local_14g->f04)((int)arg0);
        if (arg0->f968 && arg0->f964) {
            ((Com10_0 *)arg0->f74)->m10();
        }
        func_0069EBC0(arg0);
        func_00679707((int *)((int)arg0 + 724));
        func_006A2340(arg0);
        if (arg0->f2C4) {
            ((Com2_0 *)arg0->f2C4)->m2();
            arg0->f2C4 = 0;
        }
        if (arg0->f2C0) {
            ((Com2_0 *)arg0->f2C0)->m2();
            arg0->f2C0 = 0;
        }
        if (arg0->f1CC) {
            ((Com2_0 *)arg0->f1CC)->m2();
            arg0->f1CC = 0;
        }
        if (arg0->f1D0) {
            func_006646C9(((Com2_0 *)arg0->f1D0)->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0x990);
            arg0->f1D0 = 0;
        }
        if (arg0->f964) {
            if (arg0->f7C) {
                func_006646C9(((Com2_0 *)arg0->f7C)->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9a0);
                arg0->f7C = 0;
            }
        } else {
            for (local_18 = arg0->f960 - 1; local_18 >= 0; local_18--) {
                if (*(int *)((char *)arg0 + local_18 * 4 + 124)) {
                    func_006646C9(((Com2_0 *)*(int *)((char *)arg0 + local_18 * 4 + 124))->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9af);
                    *(int *)((char *)arg0 + local_18 * 4 + 124) = 0;
                }
            }
        }
        if (arg0->f78) {
            func_006646C9(((Com2_0 *)arg0->f78)->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9be);
            arg0->f78 = 0;
        }
        if (arg0->f1D8) {
            func_006646C9(((Com20_2 *)arg0->f74)->m20(arg0->f5C, 8), "C:\\lib\\src\\graphics\\directx.cpp", 0x9cb);
            func_006646C9(((Com19_0 *)arg0->f74)->m19(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9d4);
            arg0->f1D8 = 0;
        }
        if (arg0->f74) {
            ((Com2_0 *)arg0->f74)->m2();
            arg0->f74 = 0;
        }
        if (arg0->f248) {
            if (arg0->f24C) {
                func_006646C9(((Com20_2 *)arg0->f248)->m20(arg0->f5C, 8), "C:\\lib\\src\\graphics\\directx.cpp", 0x9ea);
                func_006646C9(((Com19_0 *)arg0->f248)->m19(), "C:\\lib\\src\\graphics\\directx.cpp", 0x9f3);
                arg0->f24C = 0;
            }
            func_006646C9(((Com2_0 *)arg0->f248)->m2(), "C:\\lib\\src\\graphics\\directx.cpp", 0xa00);
            arg0->f248 = 0;
        }
        func_00699831((S_00698356_m4 *)((int)arg0 + 104));
        func_00699831((S_00698356_m4 *)((int)arg0 + 712));
        func_00699831((S_00698356_m4 *)((int)arg0 + 700));
        if (arg0->fA80 && arg0->fA84) {
            FreeLibrary(arg0->fA84);
        }
        func_0065F610((int)arg0->fA64, "C:\\lib\\src\\graphics\\directx.cpp", 0xa1b);
        func_006A2000(arg0->f934);
        arg0->f64 = 0;
        func_006648F0("END UNINITIALIZE DD \n");
    }
}

/* @draft 0x006793A7 ff7 func_006793A7 */
S_006793A7_mC *func_006793A7(int arg0)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    S_006793A7_mC *local_Ci;
    S_0040AA70_m8 *local_8h;
    int local_4i;

    local_4i = 0;
    if (arg0 == 4) {
        arg0 = 1;
        local_4i = 1;
    }
    local_Ci = 0;
    local_8h = func_00675C8B();
    if (local_8h && *(int *)((char *)local_8h + arg0 * 4 + 124)) {
        local_24k = 1;
        local_10 = 0;
        if (local_8h->f964) {
            local_20i = 0;
            local_1Cj = 0;
            local_18e = (int)local_8h->f954 - 1;
            local_14b = (int)local_8h->f958 - 1;
        } else {
            local_20i = 0;
            local_1Cj = 0;
            local_18e = local_8h->f18 - 1;
            local_14b = local_8h->f1C - 1;
        }
        *(int *)((char *)local_8h + arg0 * 108 + 136) = 108;
        *(int *)((char *)local_8h + arg0 * 108 + 208) = 32;
        local_24k = 0;
        if (local_8h->f964) {
            if (((Com24_0 *)local_8h->f7C)->m24() == -0x7789fe3e) {
                local_24k |= func_006646C9(((Com27_0 *)local_8h->f7C)->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 0xa59);
            }
        } else {
            if (((Com24_0 *)*(int *)((char *)local_8h + arg0 * 4 + 124))->m24() == -0x7789fe3e) {
                local_24k |= func_006646C9(((Com27_0 *)*(int *)((char *)local_8h + arg0 * 4 + 124))->m27(), "C:\\lib\\src\\graphics\\directx.cpp", 0xa60);
            }
        }
        if (!local_24k && func_006646C9(((Com25_4 *)*(int *)((char *)local_8h + arg0 * 4 + 124))->m25((int)&local_20i, (int)local_8h + arg0 * 108 + 136, 1, local_10), "C:\\lib\\src\\graphics\\directx.cpp", 0xa6d)) {
            local_Ci = (S_006793A7_mC *)((int)local_8h + arg0 * 108 + 136);
            local_8h->f79C = local_Ci->f0C;
            local_8h->f7A0 = local_Ci->f08;
            local_8h->f7A4 = local_Ci->f10;
            local_8h->f7A8 = local_Ci->f24;
            if (local_4i) {
                func_00685680((S_00685680_8 *)((int)local_Ci + 72), (S_006854F2_1C *)((int)local_8h + 0x79c));
            }
        }
    }
    return local_Ci;
}

/* @draft 0x00679603 ff7 func_00679603 */
int func_00679603(int arg0)
{
    S_0040AA70_m8 *local_8a;
    int local_4i;

    local_4i = 0;
    local_8a = func_00675C8B();
    if (local_8a && (*(int *)((char *)local_8a + arg0 * 4 + 124) && func_006646C9(((Com32_1 *)*(int *)((char *)local_8a + arg0 * 4 + 124))->m32(*(int *)((char *)local_8a + arg0 * 108 + 172)), "C:\\lib\\src\\graphics\\directx.cpp", 0xa8e))) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0067967E ff7 func_0067967E */
int func_0067967E(int arg0, int *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_8e = 0;
    if (arg1) {
        local_4i = 0;
        local_4i |= 8;
        local_10i = arg0;
        local_Cd = arg0;
        if (func_006646C9(((Com29_2 *)arg1)->m29(local_4i, (int)&local_10i), "C:\\lib\\src\\graphics\\directx.cpp", 0xaac)) {
            local_8e = 1;
        }
    }
    return local_8e;
}
