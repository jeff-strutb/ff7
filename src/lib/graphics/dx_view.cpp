#include "game.h"

/* @draft 0x006A2340 ff7 func_006A2340 */
void func_006A2340(S_0040AA70_m8 *arg0)
{
    if (arg0 && arg0->f2D0) {
        if (arg0->f2C4) {
            func_006646C9(((Com10_1 *)arg0->f2C4)->m10((int)arg0->f2D0), "C:\\lib\\src\\graphics\\dx_view.cpp", 18);
        }
        arg0->f2D0 = 0;
    }
}

/* @draft 0x006A23A2 ff7 func_006A23A2 */
void func_006A23A2(S_0040AA70_m8 *arg0)
{
    int *local_4i;

    if (arg0 && (arg0->f2C0 && arg0->f2C4)) {
        local_4i = 0;
        func_006A2340(arg0);
        if (func_006646C9(((Com7_2 *)arg0->f2C0)->m7((int)&local_4i, 0), "C:\\lib\\src\\graphics\\dx_view.cpp", 37) && func_006646C9(((Com9_1 *)arg0->f2C4)->m9((int)local_4i), "C:\\lib\\src\\graphics\\dx_view.cpp", 39)) {
            arg0->f2D0 = local_4i;
        }
    }
}

/* @draft 0x006A2455 ff7 func_006A2455 */
void func_006A2455(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, int arg2, int arg3, S_006A2455_18 *arg4)
{
    float local_4i;

    func_0065FBC2(44, (int)arg4);
    arg4->f00 = 44;
    arg4->f04 = arg0;
    arg4->f08 = arg1;
    arg4->f0C = arg2;
    arg4->f10 = arg3;
    arg4->f14 = (float)(u32)arg4->f0C / 2.0f;
    if (func_00675C8B()->f860) {
        arg4->f18 = (float)func_00675C8B()->f860 / 2.0f;
    } else {
        arg4->f18 = (float)(u32)arg4->f10 / 2.0f;
    }
    arg4->f1C = 0x3f800000;
    arg4->f20 = 1.0f;
    if (func_00675C8B()->f860) {
        local_4i = (float)arg3 / (float)arg2;
        arg4->f20 = local_4i / 0.75f;
    }
    arg4->f24 = 0;
    arg4->f28 = 0x3f800000;
}

/* @draft 0x006A254A ff7 func_006A254A */
void func_006A254A(S_006A2455_18 *arg0, S_0040AA70_m8 *arg1)
{
    func_006A2455(0, 0, (int)arg1->f954, (int)arg1->f958, arg0);
}

/* @draft 0x006A2573 ff7 func_006A2573 */
void func_006A2573(int arg0, S_0040AA70_m8 *arg1)
{
    if (arg1 && arg1->f2D0) {
        func_006646C9(((Com5_1 *)arg1->f2D0)->m5(arg0), "C:\\lib\\src\\graphics\\dx_view.cpp", 108);
    }
}

/* @draft 0x006A25B6 ff7 func_006A25B6 */
void func_006A25B6(S_0040AA70_m8 *arg0)
{
    if (arg0 && arg0->f2D0) {
        func_0066014A(0, 0, (int)arg0->f954, (int)arg0->f958, arg0);
    }
}

/* @draft 0x006A25F1 ff7 func_006A25F1 */
void func_006A25F1(S_0040AA70_m8 *arg0)
{
    if (arg0 && arg0->f2E4) {
        if (arg0->f2E0) {
            func_006646C9(((Com7_1 *)arg0->f2E0)->m7((int)arg0->f2E4), "C:\\lib\\src\\graphics\\dx_view.cpp", 130);
        }
        arg0->f2E4 = 0;
    }
}

/* @draft 0x006A2656 ff7 func_006A2656 */
void func_006A2656(S_0040AA70_m8 *arg0)
{
    int *local_4i;

    if (arg0 && (arg0->f2DC && arg0->f2E0)) {
        local_4i = 0;
        func_006A25F1(arg0);
        if (func_006646C9(((Com6_2 *)arg0->f2DC)->m6((int)&local_4i, 0), "C:\\lib\\src\\graphics\\dx_view.cpp", 149) && func_006646C9(((Com6_1 *)arg0->f2E0)->m6((int)local_4i), "C:\\lib\\src\\graphics\\dx_view.cpp", 151)) {
            arg0->f2E4 = local_4i;
        }
    }
}

/* @draft 0x006A270F ff7 func_006A270F */
void func_006A270F(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, int arg2, int arg3, S_006A270F_18 *arg4)
{
    float local_4i;

    func_0065FBC2(44, (int)arg4);
    arg4->f00 = 44;
    arg4->f04 = arg0;
    arg4->f08 = arg1;
    arg4->f0C = arg2;
    arg4->f10 = arg3;
    arg4->f14 = -0x40800000;
    arg4->f1C = 0x40000000;
    if (func_00675C8B()->f860) {
        local_4i = (float)arg3 / (float)arg2;
        arg4->f20 = local_4i / 0.75f * 2.0f;
        arg4->f18 = arg4->f20 / 2.0f;
    } else {
        arg4->f20 = 2.0f;
        arg4->f18 = arg4->f20 / 2.0f;
    }
    arg4->f24 = 0;
    arg4->f28 = 0x3f800000;
}

/* @draft 0x006A27D3 ff7 func_006A27D3 */
void func_006A27D3(S_006A270F_18 *arg0, S_0040AA70_m8 *arg1)
{
    func_006A270F(0, 0, (int)arg1->f954, (int)arg1->f958, arg0);
}

/* @draft 0x006A27FC ff7 func_006A27FC */
void func_006A27FC(int arg0, S_0040AA70_m8 *arg1)
{
    if (arg1 && arg1->f2E4) {
        func_006646C9(((Com17_1 *)arg1->f2E4)->m17(arg0), "C:\\lib\\src\\graphics\\dx_view.cpp", 210);
    }
}

/* @draft 0x006A2842 ff7 func_006A2842 */
void func_006A2842(int arg0, int arg1, int arg2, S_006A2842_14 *arg3)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    if (arg0 || arg1) {
        if (arg3->f984) {
            if (arg3 && (arg3->f2E4 && arg3->f2D4)) {
                local_4i = 0;
                if (arg0) {
                    local_4i = 1;
                }
                if (arg3->f98C && (arg3->f1CC && arg1)) {
                    local_4i |= 2;
                }
                if (local_4i) {
                    local_18 = 1;
                    local_14g = 0;
                    local_10e = 0;
                    local_Cg = arg3->f954;
                    local_8g = arg3->f958;
                    func_006646C9(((Com12_3 *)arg3->f2E4)->m12(local_18, (int)&local_14g, local_4i), "C:\\lib\\src\\graphics\\dx_view.cpp", 262);
                }
            }
        } else if (arg3 && (arg3->f2D0 && arg3->f2D4)) {
            local_4i = 0;
            if (arg0) {
                local_4i = 1;
            }
            if (arg3->f98C && (arg3->f1CC && arg1)) {
                local_4i |= 2;
            }
            if (local_4i) {
                local_18 = 1;
                local_14g = 0;
                local_10e = 0;
                local_Cg = arg3->f954;
                local_8g = arg3->f958;
                func_006646C9(((Com12_3 *)arg3->f2D0)->m12(local_18, (int)&local_14g, local_4i), "C:\\lib\\src\\graphics\\dx_view.cpp", 317);
            }
        }
    }
}

/* @draft 0x006A2A0F ff7 func_006A2A0F */
void func_006A2A0F(S_0040AA70_m8 *arg0)
{
    func_0066011A(1, 1, 1, arg0);
}

/* @draft 0x006A2A26 ff7 func_006A2A26 */
void func_006A2A26(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3, S_0040AA70_m8 *arg4)
{
    int local_58d[11];
    int local_2Cp[11];

    if (arg4->f984) {
        func_006A270F(arg0, arg1, (int)arg2, (int)arg3, (S_006A270F_18 *)(int)local_2Cp);
        if (!arg4->f2E4) {
            func_006A2656(arg4);
        }
        func_006A27FC((int)local_2Cp, arg4);
        func_0069ECFA(0, 1, func_00676FBB(1), arg4->f2E4, arg4);
    } else {
        func_006A2455(arg0, arg1, (int)arg2, (int)arg3, (S_006A2455_18 *)(int)local_58d);
        func_006A23A2(arg4);
        func_006A2573((int)local_58d, arg4);
    }
    arg4->f848 = arg0;
    arg4->f84C = arg1;
    arg4->f850 = arg2;
    arg4->f854 = arg3;
    func_0067C37E(*(int *)((char *)arg4 + 0x99c), arg4->f9A0, *(int *)((char *)arg4 + 0x9a4), *(int *)((char *)arg4 + 0x9a8), *(int *)((char *)arg4 + 0x9ac), (float)(int)arg4->f850, (float)(int)arg4->f854, arg4);
}

/* @draft 0x006A2B67 ff7 func_006A2B67 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_006A2B67(S_006797BB_C *arg0, S_006A2B67_C *arg1)
{
    int local_58f;
    S_006A2B67_m54 *local_54o;
    int local_50l[20];

    if (arg1 && arg1->f2D0) {
        local_54o = (S_006A2B67_m54 *)(int)local_50l;
        memset((char *)local_54o, 0, 80);
        local_54o->f00 = 80;
        local_54o->f4C = 1;
        if (local_54o) {
            func_006797BB(1, arg0, local_54o);
            if (func_006646C9(((Com4_1 *)arg1->f2D4)->m4((int)local_54o), "C:\\lib\\src\\graphics\\dx_view.cpp", 407) && func_006646C9(((Com6_2 *)arg1->f2D4)->m6(arg1->f2C4, (int)&local_58f), "C:\\lib\\src\\graphics\\dx_view.cpp", 409)) {
                if (arg1->f984) {
                    func_006646C9(((Com8_1 *)arg1->f2E4)->m8(local_58f), "C:\\lib\\src\\graphics\\dx_view.cpp", 413);
                } else {
                    func_006646C9(((Com8_1 *)arg1->f2D0)->m8(local_58f), "C:\\lib\\src\\graphics\\dx_view.cpp", 420);
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
