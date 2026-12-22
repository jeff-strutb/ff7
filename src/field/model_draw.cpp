#include "game.h"

/* @draft 0x00638420 ff7 func_00638420 */
void func_00638420(S_0040AA70_m8 *arg0)
{
    func_00675C7E(arg0);
}

/* @draft 0x00638431 ff7 func_00638431 */
void func_00638431(void)
{
    func_00675C8B();
}

/* @draft 0x0063843B ff7 func_0063843B */
void func_0063843B(S_0040AA70_m8 *arg0)
{
    func_00675D18(arg0);
}

/* @draft 0x0063844C ff7 func_0063844C */
void func_0063844C(void)
{
    func_00675CD0();
}

/* @draft 0x00638456 ff7 func_00638456 */
void func_00638456(int arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    if (!func_00418776() && !D_00991DC8) {
        D_00CF1148 = 0;
    } else {
        func_0065FE40((int)D_00CF0F90);
        func_0065FE70((int)D_00CF0F90, (int)D_00CF0F88, (int)local_10e);
        local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        if (!D_00CF1148) {
            if (local_8i[0] <= D_00CF0F40) {
                while (local_8i[0] < D_00CF0F40) {
                    func_0065FE40((int)D_00CF0F90);
                    func_0065FE70((int)D_00CF0F90, (int)D_00CF0F88, (int)local_10e);
                    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
                }
                D_00CF1148 = 0;
                *(int *)&D_00CF1150 = 0;
                D_00CF1154 = 0;
            } else {
                D_00CF1150 = local_8i[0] - D_00CF0F40;
                D_00CF1148 = 1;
            }
        } else {
            while (D_00CF0F40 - D_00CF1150 > local_8i[0]) {
                func_0065FE40((int)D_00CF0F90);
                func_0065FE70((int)D_00CF0F90, (int)D_00CF0F88, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_00CF1148 = 0;
            *(int *)&D_00CF1150 = 0;
            D_00CF1154 = 0;
        }
    }
}

/* @draft 0x006385C5 ff7 func_006385C5 */
void func_006385C5(int arg0)
{
    int local_10e[2];
    double local_8i[1];

    *(int *)local_8i = 0;
    *(int *)((char *)local_8i + 4) = 0;
    if (!func_00418776() && !D_00991DC8) {
        D_00CF1148 = 0;
    } else {
        func_0065FE40((int)D_00CF0F90);
        func_0065FE70((int)D_00CF0F90, (int)D_00CF0F88, (int)local_10e);
        local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
        if (!D_00CF1148) {
            if (local_8i[0] <= D_00CF0F40) {
                while (local_8i[0] < D_00CF0F40) {
                    func_0065FE40((int)D_00CF0F90);
                    func_0065FE70((int)D_00CF0F90, (int)D_00CF0F88, (int)local_10e);
                    local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
                }
                D_00CF1148 = 0;
                *(int *)&D_00CF1150 = 0;
                D_00CF1154 = 0;
            } else {
                D_00CF1150 = local_8i[0] - D_00CF0F40;
                D_00CF1148 = 1;
            }
        } else if (D_00CF1150 - 2000000.0 <= D_00CF0F40) {
            while (D_00CF0F40 - D_00CF1150 > local_8i[0]) {
                func_0065FE40((int)D_00CF0F90);
                func_0065FE70((int)D_00CF0F90, (int)D_00CF0F88, (int)local_10e);
                local_8i[0] = func_0065FEFD((S_0065FEFD_8 *)(int)local_10e);
            }
            D_00CF1148 = 0;
            *(int *)&D_00CF1150 = 0;
            D_00CF1154 = 0;
        } else {
            D_00CF1150 = D_00CF1150 + local_8i[0] - D_00CF0F40;
            D_00CF1148 = 1;
        }
    }
}

/* @draft 0x00638771 ff7 func_00638771 */
void func_00638771(S_0040AA70_m8 *arg0)
{
    D_00CF1148 = 0;
    func_0063A3F9(arg0);
    func_00649240();
    func_00638B73(arg0);
    func_00646120();
}

/* @draft 0x006387A2 ff7 func_006387A2 */
void func_006387A2(S_0040AA70_m8 *arg0)
{
    int unused_8d;
    int local_4i;

    local_4i = 0;
    func_0063A3F9(arg0);
    if (!D_00CF1148) {
        D_00CF1148 = 0;
    } else {
        while (D_00CF1148) {
            func_006385C5((int)arg0);
            func_00649240();
            func_00638B73(arg0);
            func_00646120();
            arg0->f40 += 1.0;
            if (!func_0060E8DC(arg0)) {
                return;
            }
            if (D_00CF092C) {
                return;
            }
            func_0063A3F9(arg0);
        }
    }
    func_006385C5((int)arg0);
    func_00649240();
    func_00638B73(arg0);
    func_00646120();
}

/* @draft 0x0063885E ff7 func_0063885E */
void func_0063885E(S_0040AA70_m8 *arg0)
{
    int unused_8d;
    int local_4i;

    local_4i = 0;
    func_0063A3F9(arg0);
    if (!D_008FBAD4) {
        func_0060EE11((int)arg0);
    } else {
        if (!D_00CF1148) {
            func_0060EE11((int)arg0);
            D_00CF1148 = 0;
        } else {
            func_00638456((int)arg0);
            D_00CF1148 = 0;
            func_00649240();
            func_00638B73(arg0);
            func_00646120();
            arg0->f40 += 1.0;
            if (!func_0060E8DC(arg0)) {
                return;
            }
            if (D_00CF092C) {
                return;
            }
            func_0063A3F9(arg0);
            func_0060EE11((int)arg0);
        }
        func_00638456((int)arg0);
    }
    func_00649240();
    func_00638B73(arg0);
    func_00646120();
}

/* @draft 0x0063894B ff7 func_0063894B */
void func_0063894B(S_0063894B_8 *arg0)
{
    int local_4i;

    if (arg0->f9B0) {
        srand(arg0->f9B0);
    } else {
        time((int)&local_4i);
        srand(local_4i);
    }
}

/* @draft 0x0063898B ff7 func_0063898B */
void func_0063898B(void)
{
    func_00676571();
}

/* @draft 0x00638995 ff7 func_00638995 */
void func_00638995(int arg0, int arg1)
{
    func_0060ECFA(arg0, arg1);
}

/* @draft 0x006389AA ff7 func_006389AA */
int func_006389AA(S_0067C2BF_C *arg0, S_006389AA_C *arg1, int arg2, int arg3, int arg4, int arg5, float arg6)
{
    int local_4Ck[16];
    float local_Cd;
    float local_8e;
    float local_4i;

    local_Cd = (float)arg2 * arg6;
    local_8e = (float)arg3 * arg6;
    local_4i = (float)arg4 * arg6;
    func_0067B421((S_0067B3D1_8 *)(int)&local_Cd, (S_005EF440_m4 *)(int)local_4Ck);
    if (arg5) {
        func_0067C2BF((int)local_4Ck, arg0);
    } else if (arg1) {
        arg1->f3C += local_Cd;
        arg1->f40 += local_8e;
        arg1->f44 += local_4i;
    }
    return 1;
}

/* @draft 0x00638A2F ff7 func_00638A2F */
int func_00638A2F(S_006949A7_C *arg0, int arg1)
{
    func_006949A7(arg1, arg0);
    return 1;
}

/* @draft 0x00638A49 ff7 func_00638A49 */
int func_00638A49(S_006949A7_C *arg0, int arg1)
{
    float local_4i;

    local_4i = 0.0f;
    *(int *)&local_4i = arg1;
    if (local_4i >= 360.0f) {
        local_4i -= 360.0f;
    }
    func_00694917(*(int *)&local_4i, arg0);
    return 1;
}

/* @draft 0x00638A8F ff7 func_00638A8F */
int func_00638A8F(S_00638A8F_8 *arg0, int arg1)
{
    if (arg0) {
        arg0->f24 = arg1;
    }
    return 1;
}

/* @draft 0x00638AA8 ff7 func_00638AA8 */
int func_00638AA8(S_00638AA8_8 *arg0, u16 arg1)
{
    if (arg0 && arg1 < arg0->f08) {
        arg0->f20 = arg1;
    }
    return 1;
}

/* @draft 0x00638AD7 ff7 func_00638AD7 */
int func_00638AD7(S_0040AA70_m8 *arg0, int arg1)
{
    func_0067C291((int)&arg1, arg0);
    return 1;
}

/* @draft 0x00638AF1 ff7 func_00638AF1 */
int func_00638AF1(S_0069412E_m4 *arg0, int arg1, int arg2)
{
    if (!arg0) {
        return 0;
    }
    func_006945BB(arg2, 0, arg1, arg0);
    return 1;
}

/* @draft 0x00638B1B ff7 func_00638B1B */
int func_00638B1B(S_0063E1EB_m184 *arg0, int arg1)
{
    if (!arg0) {
        return 0;
    }
    if (arg1 >= arg0->f22) {
        return 0;
    }
    func_00638E9F(0, (S_006908CE_m8 *)arg0->f17C[arg1], arg0->f178);
    arg0->f174 = arg1;
    return 1;
}

/* @draft 0x00638B73 ff7 func_00638B73 */
void func_00638B73(S_0040AA70_m8 *arg0)
{
    func_0063FE0B();
    if (D_00CF0B44) {
        func_0066DFF5((S_0066EFC8_8 *)D_00CF0B40);
        func_006710B8(D_00CF0B40);
        D_00CF0B44 = 0;
    }
    func_00666863(arg0);
    func_00666880(arg0);
}

/* @draft 0x00638BC5 ff7 func_00638BC5 */
int func_00638BC5(S_0040AA70_m8 *arg0, S_006945BB_m4 *arg1, int arg2)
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

/* @draft 0x00638C5F ff7 func_00638C5F */
S_00428FFC_mC *func_00638C5F(int arg0, int arg1, int arg2, S_0040AA70_m8 *arg3)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_8a = 0;
    if (!D_008FBAD8) {
        local_4i = func_00691BF5(local_8a, arg0);
    } else {
        local_4i = (S_00428FFC_mC *)func_006915E1(arg2 + 64, local_8a, arg0);
    }
    if (local_4i) {
        func_00692002(arg1, (int)local_4i, arg2, (int)arg3);
        func_0069250D(1, local_4i);
    }
    return local_4i;
}

/* @draft 0x00638CD7 ff7 func_00638CD7 */
S_0069412E_m4 *func_00638CD7(int arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2, S_006908CE_m8 *arg3)
{
    S_0069412E_m4 *local_4i;

    local_4i = func_0069412E(arg0, 0, arg1, arg2);
    if (local_4i) {
        func_00638E9F(0, arg3, local_4i);
        local_4i->f28 = 0;
    }
    return local_4i;
}

/* @draft 0x00638D1D ff7 func_00638D1D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_006908CE_m8 *func_00638D1D(S_00673C7E_8 *arg0, S_00428FFC_mC *arg1)
{
    int local_408;
    int local_404h[64];
    int local_304g[64];
    int local_204c[64];
    int local_104c[64];
    S_006908CE_m8 *local_4i;

    local_4i = 0;
    _splitpath((int)arg1, (int)&local_408, (int)local_304g, (int)local_404h, (int)local_204c);
    strcpy((char *)(int)local_204c, D_008FC9B8);
    strcpy((char *)(int)local_104c, (char *)(int)&local_408);
    strcat((char *)(int)local_104c, (char *)(int)local_304g);
    strcat((char *)(int)local_104c, (char *)(int)local_404h);
    strcat((char *)(int)local_104c, (char *)(int)local_204c);
    if (func_00690C4C(arg1, (S_00428FFC_mC *)(int)local_104c)) {
        if (!D_008FBAD8) {
            local_4i = func_00690A46((S_00428FFC_mC *)(int)local_104c);
        } else {
            local_4i = func_006908CE((S_0067D642_8 *)((int)arg0 + 64), (S_00428FFC_mC *)(int)local_104c);
        }
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00638E9F ff7 func_00638E9F */
void func_00638E9F(int arg0, S_006908CE_m8 *arg1, S_0069412E_m4 *arg2)
{
    func_0069456D(arg0, arg1, arg2);
}

/* @draft 0x00638EB8 ff7 func_00638EB8 */
S_0069412E_m4 *func_00638EB8(int arg0, S_006908CE_m8 *arg1, S_00673C7E_8 *arg2, S_0040AA70_m8 *arg3, int arg4, int arg5)
{
    S_00428FFC_mC *local_8a;
    S_0069412E_m4 *local_4i;

    local_4i = 0;
    local_8a = func_00638C5F(arg4, arg5, (int)arg2, arg3);
    if (local_8a) {
        local_4i = func_00638CD7(arg0, local_8a, arg3, arg1);
    }
    return local_4i;
}

/* @draft 0x00638F08 ff7 func_00638F08 */
void func_00638F08(S_00638F08_8 *arg0)
{
    int local_4i;

    local_4i = arg0->f10;
    arg0->f10 = arg0->f20;
    arg0->f20 = local_4i;
    local_4i = arg0->f14;
    arg0->f14 = arg0->f24;
    arg0->f24 = local_4i;
    local_4i = arg0->f18;
    arg0->f18 = arg0->f28;
    arg0->f28 = local_4i;
    local_4i = arg0->f1C;
    arg0->f1C = arg0->f2C;
    arg0->f2C = local_4i;
    local_4i = arg0->f04;
    arg0->f04 = arg0->f08;
    arg0->f08 = local_4i;
    local_4i = arg0->f14;
    arg0->f14 = arg0->f18;
    arg0->f18 = local_4i;
    local_4i = arg0->f24;
    arg0->f24 = arg0->f28;
    arg0->f28 = local_4i;
    local_4i = arg0->f34;
    arg0->f34 = arg0->f38;
    arg0->f38 = local_4i;
}

/* @draft 0x00639000 ff7 func_00639000 */
void func_00639000(S_00663133_8 *arg0, S_00660F25_C *arg1)
{
    func_00660F25(arg0, arg1);
}

/* @draft 0x00639015 ff7 func_00639015 */
void func_00639015(S_0067ADA6_8 *arg0, float arg1, float arg2, float arg3, S_0067ADA6_10 *arg4)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = *(int *)&arg1;
    local_8 = *(int *)&arg2;
    local_4i = *(int *)&arg3;
    func_0067ADA6(arg0, (S_0067ADA6_C *)(int)&local_Cb, arg4);
}

/* @draft 0x00639045 ff7 func_00639045 */
void func_00639045(S_005EF440_m4 *arg0)
{
    func_0066BF60(arg0);
    arg0->f14 = 0.0f;
    arg0->f18 = 1.0f;
    arg0->f24 = -1.0f;
    arg0->f28 = 0.0f;
}

/* @draft 0x0063907E ff7 func_0063907E */
void func_0063907E(S_00663133_8 *arg0, S_005EF440_m4 *arg1)
{
    int local_80d[16];
    int local_40m[16];

    func_00639000(arg0, (S_00660F25_C *)(int)local_40m);
    func_00639045((S_005EF440_m4 *)(int)local_80d);
    func_0066C3F4((int)local_40m, (int)local_80d, (int)arg1);
    func_0066BFAC(arg1);
}

/* @draft 0x006390C7 ff7 func_006390C7 */
void func_006390C7(S_0040AA70_m8 *arg0)
{
    int local_40m[16];

    func_0066BF60((S_005EF440_m4 *)(int)local_40m);
    func_0067C291((int)local_40m, arg0);
    func_00639000((S_00663133_8 *)&D_00CF0A88[0].f00, (S_00660F25_C *)D_00CF1030);
    func_0067CEAA((float *)D_00CF1030, (S_0067CD44_C *)(int)local_40m);
    func_0067B960((S_0067B960_8 *)(int)local_40m, (S_0067CD44_C *)D_00CF1070);
    func_0066BFAC((S_005EF440_m4 *)D_00CF1070);
    func_00639045((S_005EF440_m4 *)D_00CF0F48);
}

/* @draft 0x0063913B ff7 func_0063913B */
void func_0063913B(void)
{
    qsort((int)&D_00CF0E18[0].f00, D_00CF0F38, 16, (int)func_0063915D);
}

/* @draft 0x0063915D ff7 func_0063915D */
int func_0063915D(S_0063915D_8 *arg0, S_0063915D_C *arg1)
{
    if (arg0->f04 > arg1->f04) {
        return -1;
    }
    if (arg0->f04 == arg1->f04) {
        return 0;
    }
    return 1;
}

/* @draft 0x0063919C ff7 func_0063919C */
void func_0063919C(S_0063922B_m4 *arg0, int arg1, int arg2, int arg3)
{
    if (arg0) {
        arg0->f3C = arg1;
        arg0->f40 = arg2;
        arg0->f44 = arg3;
    }
}

/* @draft 0x006391C2 ff7 func_006391C2 */
int func_006391C2(s16 arg0, s16 arg1)
{
    if (D_00CB2C94) {
        return 1;
    }
    if (arg1 > D_00CF08B8 - 120 && (arg1 < D_00CF08B8 + 460 && (arg0 > D_00CF08B4 - 40 && arg0 < D_00CF08B4 + 400))) {
        return 1;
    }
    return 0;
}

/* @draft 0x0063922B ff7 func_0063922B */
void func_0063922B(void)
{
    int local_10Ca[2];
    s16 local_104o[2];
    s16 local_100l;
    int local_FCc;
    int local_F8m;
    int local_F4n[16];
    int local_B4o;
    int local_B0l[16];
    u8 local_70d[8];
    int local_68a[16];
    s16 local_28c[4];
    int local_20p;
    int local_1Cc;
    int local_18a;
    int unused_14j;
    float local_10o;
    S_006908CE_m8 *local_Ck;
    int local_8i;
    S_0063922B_m4 *local_4i;

    local_8i = 0;
    local_FCc = 0;
    if (D_00CF0DE8) {
        func_0065FE40((int)local_10Ca);
        for (local_F8m = 0; local_F8m < D_00CF0DEE; local_F8m++) {
            local_104o[0] = (D_00CB2D20[local_F8m].f0C >> 12) + D_00CB2D20[local_F8m].f40;
            local_104o[1] = (D_00CB2D20[local_F8m].f10 >> 12) + D_00CB2D20[local_F8m].f48 + D_00CF0FE0[local_F8m];
            local_100l = (D_00CB2D20[local_F8m].f14 >> 12) + D_00CB2D20[local_F8m].f50 + D_00CF0F98[local_F8m] + (-10);
            D_00CF0DE8[local_F8m].f04 = local_104o[0];
            D_00CF0DE8[local_F8m].f08 = local_104o[1];
            D_00CF0DE8[local_F8m].f0C = local_100l;
            local_4i = D_00CF0DE8[local_F8m].f178;
            local_Ck = local_4i->f34;
            if (D_00CF0DE8[local_F8m].f16C && D_00CF10F8[local_F8m]) {
                local_8i = func_00642DFF((P_009E5084 *)(int)local_104o, (S_00662B3D_C *)(int)local_28c);
                if (local_8i < 0xf00 && func_006391C2(local_28c[0] + D_00CF0C18 + 160, local_28c[1] + D_00CF0C1C + 112)) {
                    D_00CF0E18[local_FCc].f00 = local_F8m;
                    D_00CF0E18[local_FCc].f04 = local_8i;
                    if (!local_4i->f00) {
                        func_0069250D(1, local_4i->fB4);
                    }
                    local_4i->f00 = 1;
                    if (D_008FCA60 != -0x7f000001 && D_008FCA60 != -1) {
                        *(int *)D_00CF1240[local_F8m] |= 4;
                        *(int *)((char *)D_00CF1240[local_F8m] + 0x5a8) = D_008FCA60;
                    } else {
                        *(int *)D_00CF1240[local_F8m] &= ~0x4;
                    }
                    if (D_00CF0DE8[local_F8m].f21 == 1) {
                        *(int *)D_00CF1240[local_F8m] &= ~0x1;
                    }
                    if (local_4i && local_4i->f00) {
                        local_4i->f24 = 1;
                        local_4i->f20 = D_00CB2D20[local_F8m].f68 >> 4;
                        D_00CF0DE8[local_F8m].f168 = 1;
                        local_4i->f18 = 1;
                    }
                    local_FCc++;
                    D_00CF0DE8[local_F8m].f1A = local_8i;
                    D_00CF0DE8[local_F8m].f1C = D_00CB2D20[local_F8m].f38;
                    func_00639015((S_0067ADA6_8 *)D_00CF1030, (float)local_104o[0], (float)local_104o[1], (float)local_100l, (S_0067ADA6_10 *)(int)&local_20p);
                    func_0063919C(local_4i, local_20p, local_1Cc, local_18a);
                    local_10o = (float)D_00CF0DE8[local_F8m].f1C * D_008FC9B4;
                    ((int (*)(int, int))func_0067B686)(*(int *)&local_10o, (int)local_F4n);
                    func_0066BFDE((int)D_00CF1030, (int)local_F4n, (int)local_B0l);
                    func_0066BFDE((int)local_B0l, (int)D_00CF0F48, (int)local_68a);
                    func_0066BFAC((S_005EF440_m4 *)((int)local_4i + 100));
                    func_0067B8F1((S_0067B8F1_8 *)(int)local_68a, (S_0067B8F1_C *)((int)local_4i + 100));
                } else {
                    if (local_4i->f00 == 1) {
                        func_0069250D(0, local_4i->fB4);
                    }
                    local_4i->f00 = 0;
                    D_00CF0DE8[local_F8m].f168 = 0;
                }
            } else {
                if (local_4i->f00 == 1) {
                    func_0069250D(0, local_4i->fB4);
                }
                local_4i->f00 = 0;
                D_00CF0DE8[local_F8m].f168 = 0;
            }
        }
        for (local_B4o = 0; local_B4o < D_00CF0DEE; local_B4o++) {
            if (D_00CB2D20[local_B4o].f00 != 1) {
                continue;
            }
            local_104o[0] = D_00CB2D20[local_B4o].f0C >> 12;
            local_104o[1] = D_00CB2D20[local_B4o].f10 >> 12;
            local_100l = (D_00CB2D20[local_B4o].f14 >> 12) - 10;
            local_8i = func_00642DFF((P_009E5084 *)(int)local_104o, (S_00662B3D_C *)(int)local_28c);
            if (local_8i < 0xf00) {
                if (D_00CF0DE8[local_B4o].f21 == 2 || D_00CF0DE8[local_B4o].f21 == 6) {
                    *(int *)D_00CF1240[local_B4o] &= ~0x1;
                }
                func_00639AF5(D_00CF0DE8[local_B4o].f21, (S_00639AF5_C *)(int)local_28c);
                if (D_00CF0DE8[local_B4o].f21 == 1) {
                    D_00CF10B0[local_B4o] = *(u8 *)D_00CB2D20[local_B4o].f04;
                }
                if (func_00649B40(D_00CF0DE8[local_B4o].f21, D_00CF0DE8[local_B4o].f178, (S_0064EA90_C *)D_00CB2D20[local_B4o].f04, *(int *)local_104o, *(int *)&local_100l, local_B4o, (int *)(int)local_70d) == 1) {
                    D_00CB2D20[local_B4o].f00 = 2;
                }
                D_00CF0DE8[local_B4o].f21 = local_70d[0];
            }
        }
        for (local_B4o = 0; local_B4o < D_00CF0DEE; local_B4o++) {
            if (D_00CB2D20[local_B4o].f08 == 1) {
                continue;
            }
            if (!D_00CF0DE8[local_B4o].f168) {
                continue;
            }
            if (!D_00CB2D20[local_B4o].f0A) {
                D_00CF1738 = 2;
                D_00CF1739 = 2;
                D_00CF173A = 0;
                D_00CF173B = local_B4o;
                D_00CB2D20[local_B4o].f0A = (u8)((D_008FB9A0[D_00CB2040] & 0x1f) + 64);
                D_00CB2040++;
            } else {
                D_00CF1738 = 1;
                D_00CF1739 = 1;
                D_00CF173A = 0;
                D_00CF173B = local_B4o;
                D_00CB2D20[local_B4o].f0A--;
            }
            func_00649620((S_00649620_8 *)((int)D_00CF0DE8 + local_B4o * 400), (S_00649620_C *)&D_00CF1738);
        }
        D_00CF0F38 = local_FCc;
        func_0063913B();
    }
}

/* @draft 0x00639AF5 ff7 func_00639AF5 */
int func_00639AF5(int arg0, S_00639AF5_C *arg1)
{
    if (arg0 != 8 && arg0 != 9) {
        return 1;
    }
    D_00CF1158 = 0;
    if (D_00CF0B18 == 88) {
        if (arg1->f00 < 30) {
            return 0;
        }
        D_00CF1158 = 2;
        return 1;
    }
    if (D_00CF0B18 == 429) {
        if (arg1->f02 < -65) {
            return 0;
        }
        D_00CF1158 = 3;
        return 1;
    }
    if (D_00CF0B18 == 430) {
        D_00CF1158 = 4;
        return 1;
    }
    if (D_00CF0B18 == 435) {
        D_00CF1158 = 5;
        return 1;
    }
    if (D_00CF0B18 == 449) {
        if (arg1->f02 < 16) {
            return 0;
        }
        D_00CF1158 = 1;
        return 1;
    }
    if (D_00CF0B18 == 641) {
        D_00CF1158 = 6;
        return 1;
    }
    return 0;
}

/* @draft 0x00639C1B ff7 func_00639C1B */
void func_00639C1B(S_00428FFC_mC *arg0, float arg1, float arg2, int arg3, float arg4, float arg5, float arg6, float arg7, int arg8, float arg9, float arg10, int arg11)
{
    S_00639C1B_m10 *local_10i;
    S_00639C1B_mC *local_Cd;
    S_00639C1B_m8 *local_8e;
    S_00639C1B_m4 *local_4i;

    if (func_0066DC3B(1, arg0)) {
        if (arg11 != 2) {
            *arg0->f78 = arg8;
            arg0->f7C = (S_00428FFC_mC *)arg8;
        }
        local_4i = (S_00639C1B_m4 *)arg0->f70;
        local_4i->f00 = *(int *)&arg1;
        local_4i->f04 = *(int *)&arg2;
        local_4i->f08 = arg3;
        local_4i->f0C = 0x3f800000;
        local_4i->f10 = -0x7f000001;
        local_4i->f14 = -0x1000000;
        local_4i->f18 = (S_00428FFC_mC *)*(int *)&arg4;
        local_4i->f1C = (S_00428FFC_mC *)*(int *)&arg5;
        local_8e = (S_00639C1B_m8 *)((int)arg0->f70 + 32);
        local_8e->f00 = *(int *)&arg1;
        local_8e->f04 = arg2 + arg10;
        local_8e->f08 = arg3;
        local_8e->f0C = 0x3f800000;
        local_8e->f10 = -0x7f000001;
        local_8e->f14 = -0x1000000;
        local_8e->f18 = (S_00428FFC_mC *)*(int *)&arg4;
        local_8e->f1C = arg5 + arg7;
        local_Cd = (S_00639C1B_mC *)((int)arg0->f70 + 64);
        local_Cd->f00 = arg1 + arg9;
        local_Cd->f04 = *(int *)&arg2;
        local_Cd->f08 = arg3;
        local_Cd->f0C = 0x3f800000;
        local_Cd->f10 = -0x7f000001;
        local_Cd->f14 = -0x1000000;
        local_Cd->f18 = arg4 + arg6;
        local_Cd->f1C = (S_00428FFC_mC *)*(int *)&arg5;
        local_10i = (S_00639C1B_m10 *)((int)arg0->f70 + 96);
        local_10i->f00 = arg1 + arg9;
        local_10i->f04 = arg2 + arg10;
        local_10i->f08 = arg3;
        local_10i->f0C = 0x3f800000;
        local_10i->f10 = -0x7f000001;
        local_10i->f14 = -0x1000000;
        local_10i->f18 = arg4 + arg6;
        local_10i->f1C = arg5 + arg7;
    }
}

/* @draft 0x00639DC2 ff7 func_00639DC2 */
void func_00639DC2(S_00428FFC_mC *arg0, float arg1, float arg2, int arg3, float arg4, float arg5, float arg6, float arg7, int arg8, float arg9, float arg10, int arg11)
{
    S_00639DC2_m10 *local_10i;
    S_00639DC2_mC *local_Cd;
    S_00639DC2_m8 *local_8e;
    S_00639DC2_m4 *local_4i;

    if (func_0066DC3B(1, arg0)) {
        *arg0->f78 = arg8;
        arg0->f7C = (S_00428FFC_mC *)arg8;
        local_4i = (S_00639DC2_m4 *)arg0->f70;
        local_4i->f00 = *(int *)&arg1;
        local_4i->f04 = *(int *)&arg2;
        local_4i->f08 = arg3;
        local_4i->f0C = 0x3f800000;
        local_4i->f10 = arg11;
        local_4i->f14 = -0x1000000;
        local_4i->f18 = *(int *)&arg4;
        local_4i->f1C = *(int *)&arg5;
        local_8e = (S_00639DC2_m8 *)((int)arg0->f70 + 32);
        local_8e->f00 = *(int *)&arg1;
        local_8e->f04 = arg2 + arg10;
        local_8e->f08 = arg3;
        local_8e->f0C = 0x3f800000;
        local_8e->f10 = arg11;
        local_8e->f14 = -0x1000000;
        local_8e->f18 = *(int *)&arg4;
        local_8e->f1C = arg5 + arg7;
        local_Cd = (S_00639DC2_mC *)((int)arg0->f70 + 64);
        local_Cd->f00 = arg1 + arg9;
        local_Cd->f04 = *(int *)&arg2;
        local_Cd->f08 = arg3;
        local_Cd->f0C = 0x3f800000;
        local_Cd->f10 = arg11;
        local_Cd->f14 = -0x1000000;
        local_Cd->f18 = arg4 + arg6;
        local_Cd->f1C = *(int *)&arg5;
        local_10i = (S_00639DC2_m10 *)((int)arg0->f70 + 96);
        local_10i->f00 = arg1 + arg9;
        local_10i->f04 = arg2 + arg10;
        local_10i->f08 = arg3;
        local_10i->f0C = 0x3f800000;
        local_10i->f10 = arg11;
        local_10i->f14 = -0x1000000;
        local_10i->f18 = arg4 + arg6;
        local_10i->f1C = arg5 + arg7;
    }
}

/* @draft 0x00639F5F ff7 func_00639F5F */
void func_00639F5F(S_00639F5F_8 *arg0)
{
    S_00639F5F_m10 *local_10i;
    S_00639F5F_mC *local_Cd;
    S_00639F5F_m8 *local_8e;
    S_00639F5F_m4 *local_4i;

    if (func_0066DC3B(1, arg0->f00)) {
        *arg0->f00->f78 = arg0->f48;
        arg0->f00->f7C = (S_00428FFC_mC *)arg0->f48;
        local_4i = (S_00639F5F_m4 *)arg0->f00->f70;
        local_4i->f00 = arg0->f04;
        local_4i->f04 = arg0->f08;
        local_4i->f08 = arg0->f44;
        local_4i->f0C = 0x3f800000;
        local_4i->f10 = -1;
        local_4i->f14 = -0x1000000;
        local_4i->f18 = arg0->f24;
        local_4i->f1C = arg0->f28;
        local_8e = (S_00639F5F_m8 *)((int)arg0->f00->f70 + 32);
        local_8e->f00 = arg0->f0C;
        local_8e->f04 = arg0->f10;
        local_8e->f08 = arg0->f44;
        local_8e->f0C = 0x3f800000;
        local_8e->f10 = -1;
        local_8e->f14 = -0x1000000;
        local_8e->f18 = arg0->f2C;
        local_8e->f1C = arg0->f30;
        local_Cd = (S_00639F5F_mC *)((int)arg0->f00->f70 + 64);
        local_Cd->f00 = arg0->f14;
        local_Cd->f04 = arg0->f18;
        local_Cd->f08 = arg0->f44;
        local_Cd->f0C = 0x3f800000;
        local_Cd->f10 = -1;
        local_Cd->f14 = -0x1000000;
        local_Cd->f18 = arg0->f34;
        local_Cd->f1C = arg0->f38;
        local_10i = (S_00639F5F_m10 *)((int)arg0->f00->f70 + 96);
        local_10i->f00 = arg0->f1C;
        local_10i->f04 = arg0->f20;
        local_10i->f08 = arg0->f44;
        local_10i->f0C = 0x3f800000;
        local_10i->f10 = -1;
        local_10i->f14 = -0x1000000;
        local_10i->f18 = arg0->f3C;
        local_10i->f1C = arg0->f40;
    }
}

/* @draft 0x0063A138 ff7 func_0063A138 */
void func_0063A138(int arg0, int arg1, int arg2, int arg3)
{
    u16 local_4i;

    if (D_00CF1470 == 2) {
    } else {
        for (local_4i = D_00CF14BC; local_4i < D_00CF14BE; local_4i++) {
            if (*(int *)((char *)D_00CF1320[local_4i] + 12)) {
                func_0067334D(arg0, arg1, (S_00428FFC_mC *)arg2, arg3, (S_00428FFC_mC *)*(int *)((char *)D_00CF1320[local_4i] + 8));
            }
        }
        if (D_00CF14EC) {
            for (local_4i = D_00CF0B2C; local_4i <= D_00CF0B30; local_4i++) {
                if (*(int *)((char *)D_00CF1320[local_4i] + 12)) {
                    func_0067334D(arg0, arg1, (S_00428FFC_mC *)arg2, arg3, (S_00428FFC_mC *)*(int *)((char *)D_00CF1320[local_4i] + 8));
                }
            }
        }
        if (D_00CF1554) {
            for (local_4i = D_00CF154A; local_4i < D_00CF154C; local_4i++) {
                if (*(int *)((char *)D_00CF1320[local_4i] + 12)) {
                    func_0067334D(arg0, arg1, (S_00428FFC_mC *)arg2, arg3, (S_00428FFC_mC *)*(int *)((char *)D_00CF1320[local_4i] + 8));
                }
            }
        }
    }
}

/* @draft 0x0063A2B6 ff7 func_0063A2B6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0063A2B6(void)
{
    int local_Cb;
    P_00CF0B08 *local_8;
    int local_4i;

    if (!D_00CB2CE8 || D_00CB2471 == 1) {
        if (D_00CF1234) {
            D_00CF1234 = 0;
            memcpy((char *)&D_00CF0A88[0].f00, D_00CF0A60, 30);
            func_006390C7(func_00675C8B());
            D_00CF0B08 = D_00CF0AEC;
        }
        D_00CF1140 = 0;
    } else {
        D_00CF1234 = 1;
        local_8 = func_0040AC5A();
        D_00CF0B08 = local_8;
        for (local_4i = 0; local_4i < 3; local_4i++) {
            D_00CF0A9A[local_4i] = *(int *)((char *)D_00CF0B08 + local_4i * 4 + 20);
            for (local_Cb = 0; local_Cb < 3; local_Cb++) {
                *(s16 *)((char *)D_00CF0A88 + local_4i * 6 + local_Cb * 2) = *(s16 *)((char *)D_00CF0B08 + local_4i * 6 + local_Cb * 2);
            }
        }
        func_006390C7(func_00675C8B());
        D_00CF1140 = 1;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0063A3CC ff7 func_0063A3CC */
void func_0063A3CC(s16 arg0)
{
    func_0062EBA8(0, D_00CF14AC, D_00CB2CC0, D_00CB2CC4, 0, arg0);
}

/* @draft 0x0063A3F9 ff7 func_0063A3F9 */
int func_0063A3F9(S_0040AA70_m8 *arg0)
{
    int local_2C;
    int local_28i;
    int local_24g;
    int local_20e;
    int local_1Ce;
    int local_18p;
    int local_14n[2];
    int local_Ck[2];
    S_0063922B_m4 *local_4i;

    local_1Ce = 0;
    local_18p = 0;
    local_24g = 0;
    if (D_00CF0DE8) {
        func_0065FE40((int)local_14n);
        func_00640B62();
        if (D_00CF1148) {
            func_0060D4B9();
            return 1;
        }
        func_00660990(0, arg0);
        if (!func_00418776()) {
            func_0041800E(func_00676FBB(1));
        }
        if (!D_00CB2470) {
            if (!D_00CB2CE8 || (D_00CB2218 == 1 || D_00991DC8 == 1)) {
                func_0066070A(2, 0, arg0);
                func_00640BCD(D_00CB2CC0, D_00CB2CC4);
                func_0063FEBE(arg0, 0, 15);
                func_0063FEBE(arg0, 26, 33);
            }
            func_0066070A(2, 1, arg0);
            for (local_20e = 0; local_20e < D_00CF0DEE; local_20e++) {
                if (D_00CF10B0[local_20e]) {
                    continue;
                }
                local_28i = local_20e;
                local_4i = D_00CF0DE8[local_28i].f178;
                if (local_4i->f00) {
                    func_0068376A(local_4i->f20, local_4i->f34, (S_0068376A_10 *)((int)local_4i + 56), local_4i->fB4, local_4i->fB8);
                }
            }
            if (!D_00CB2CE8 || (D_00CB2218 == 1 || D_00991DC8 == 1)) {
                func_0060D463();
                if (D_00CF0B44) {
                    func_0066070A(2, 0, arg0);
                    func_0066E00A(D_00CF0B40, arg0);
                }
            }
            func_00660965(1, arg0);
            func_0066070A(2, 0, arg0);
            for (local_2C = 0; local_2C < 4; local_2C++) {
                func_0066E00A((S_00428FFC_mC *)D_00CF15B0[local_2C], arg0);
            }
            func_006668B4(arg0);
            func_006607EE(0, arg0);
            func_006668CF(0, arg0);
            for (local_20e = 0; local_20e < D_00CF0DEE; local_20e++) {
                if (D_00CF10B0[local_20e]) {
                    local_28i = local_20e;
                    local_4i = D_00CF0DE8[local_28i].f178;
                    func_0064B42C(local_4i->fB4, (int)arg0);
                    if (local_4i->f00) {
                        func_0068376A(local_4i->f20, local_4i->f34, (S_0068376A_10 *)((int)local_4i + 56), local_4i->fB4, local_4i->fB8);
                    }
                    *(int *)D_00CF1240[local_20e] |= 1;
                }
            }
            func_00666903(arg0);
            if (!D_00CB2CE8 || (D_00CB2218 == 1 || D_00991DC8 == 1)) {
                func_0063FEBE(arg0, 15, 26);
                func_0063FEBE(arg0, 33, 42);
            }
            func_00644B40();
            func_0063AB87(arg0);
        }
        if (D_00CB2214) {
            func_006E7BB3(0);
            func_006E20EC((S_006E20EC_8 *)&D_00CF0C68[0].f00, 4, D_00CB1088->f00 ^ 1);
            func_006E2C28();
            func_0066014A(D_00CF0890, D_00CF0894, D_00CF0898, D_00CF089C, arg0);
        }
        func_006609BB(arg0);
        func_0065FE40((int)local_Ck);
        if (arg0->f794) {
            func_0065FE70((int)local_Ck, (int)local_14n, (int)arg0->f794 + 160);
        }
    }
    return 1;
}
