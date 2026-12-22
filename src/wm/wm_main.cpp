/* @flags /Od /Ob1 */
#include "game.h"

/* @draft 0x00742B60 ff7 func_00742B60 */
void func_00742B60(int arg0)
{
}

/* @draft 0x00742B65 ff7 func_00742B65 */
int func_00742B65(void)
{
    return D_00DD8004;
}

/* @draft 0x00742B6F ff7 func_00742B6F */
int func_00742B6F(int arg0)
{
    int local_4i;

    if ((u32)(D_00DD7FF8 + arg0 * 40) < D_00DE6A2C + 0x20800) {
        local_4i = D_00DD7FF8;
        D_00DD7FF8 += arg0 * 40;
    } else {
        func_00742B60(1);
    }
    return local_4i;
}

/* @draft 0x00742BC0 ff7 func_00742BC0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_00742BC0(int arg0, int arg1)
{
    u8 local_4i[4];

    strcpy(D_00DD8030, (char *)D_00991D68);
    strcat(D_00DD8030, "wm/WM");
    local_4i[0] = arg1 < 10 ? arg1 + 48 : arg1 + 55;
    local_4i[1] = 0;
    strcat(D_00DD8030, (char *)(int)local_4i);
    strcat(D_00DD8030, (char *)D_0095B0D0[arg0]);
    return (S_00428FFC_mC *)D_00DD8030;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00742CAC ff7 func_00742CAC */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00742CAC(int arg0, int arg1)
{
    u8 local_4i[4];

    strcpy(D_00DEDAA8, "WM");
    local_4i[0] = arg1 < 10 ? arg1 + 48 : arg1 + 55;
    local_4i[1] = 0;
    strcat(D_00DEDAA8, (char *)(int)local_4i);
    strcat(D_00DEDAA8, (char *)D_0095B0E8[arg0]);
    return (int)D_00DEDAA8;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00742D75 ff7 func_00742D75 */
void func_00742D75(int arg0)
{
    D_00DEDA88 = arg0;
}

/* @draft 0x00742D82 ff7 func_00742D82 */
int func_00742D82(void)
{
    int local_4i;

    local_4i = 0x9c4;
    if (local_4i > 0xfff) {
        local_4i = 0xfff;
    }
    return D_00DEDA94 ? D_00E276FC + local_4i * 4 : 0;
}

/* @draft 0x00742DC7 ff7 func_00742DC7 */
int func_00742DC7(S_007480BC_m4 *arg0, int arg1, S_00742DC7_m14 *arg2, s16 *arg3, int *arg4, s16 *arg5, u8 arg6)
{
    int local_38j;
    int local_34h;
    int local_30i;
    int local_2Ci;
    S_00756FCD_m4 *local_28g;
    int local_24d;
    S_00756FCD_m4 *local_20e;
    int local_1Cf;
    S_00756A0F_C *local_18p;
    S_00742DC7_m14 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_18p = (S_00756A0F_C *)D_00E1EBC0;
    *(Block8 *)local_18p = *(Block8 *)arg1;
    local_8h = *arg3;
    local_24d = 0x7fffffff;
    local_Cj = 0;
    local_28g = 0;
    if (arg2) {
        for (local_14a = arg2; (u32)(int)local_14a < (int)arg2 + 48 && local_Cj <= 0; local_14a++) {
            if (local_14a->f00 && (local_14a->f04 == arg0->f10 && (local_14a->f06 == arg0->f12 && func_00756A0F(local_14a->f00, local_18p, (int *)(int)&local_4i)))) {
                local_30i = local_14a->f00->f03 | local_14a->f00->f0B * 256;
                local_2Ci = local_4i;
                local_Cj = -1;
                if (func_0074308A(local_30i, arg6)) {
                    local_28g = local_14a->f00;
                    local_Cj = 1;
                }
            }
        }
    }
    if (!local_Cj) {
        for (local_20e = arg0->f04; (u32)(int)local_20e < (int)arg0->f04 + arg0->f14 * 12; local_20e++) {
            if (func_00756A0F(local_20e, local_18p, (int *)(int)&local_4i)) {
                local_1Cf = local_20e->f03 | local_20e->f0B * 256;
                if (arg6 != 3 && (arg6 != 5 && D_00DF5BD0 != 2)) {
                    if (local_4i - local_8h > 0) {
                        local_34h = local_4i - local_8h;
                    } else {
                        local_34h = -(local_4i - local_8h);
                    }
                    local_38j = local_34h;
                } else {
                    local_38j = local_4i;
                }
                local_10n = local_38j;
                if (local_24d > local_10n) {
                    local_Cj++;
                    local_24d = local_10n;
                    local_28g = local_20e;
                    local_30i = local_1Cf;
                    local_2Ci = local_4i;
                }
            }
        }
        if (local_Cj) {
            if (arg2 && local_28g) {
                for (local_14a = (S_00742DC7_m14 *)((int)arg2 + 32); (u32)(int)local_14a >= (int)arg2; local_14a--) {
                    *(Block8 *)((char *)local_14a + 8) = *(Block8 *)local_14a;
                }
                arg2->f00 = local_28g;
                arg2->f04 = arg0->f10;
                arg2->f06 = arg0->f12;
            }
            if (!func_0074308A(local_30i, arg6)) {
                local_28g = 0;
                local_Cj = 0;
            }
        }
    }
    if (arg5) {
        *arg5 = local_30i;
    }
    if (arg3) {
        *arg3 = local_2Ci;
    }
    if (arg4) {
        *arg4 = (int)local_28g;
    }
    return local_Cj > 0;
}

/* @draft 0x0074308A ff7 func_0074308A */
int func_0074308A(int arg0, u8 arg1)
{
    int local_8a;
    int local_4i;

    local_8a = (arg0 & 0xe0) != 224;
    local_4i = (func_007582E6() == 13 || func_007582E6() == 14) && func_007578E5() == arg1;
    switch (arg1) {
    case 0:
    case 1:
    case 2:
        return (local_4i ? 0x20006000 : 0x721b6f83) >> (arg0 & 0x1f) & 1;
        break;
    case 4:
        if (func_0075CD03() == 2) {
            return (local_4i ? 0x20006000 : 0x321b6f83) >> (arg0 & 0x1f) & 1 && local_8a;
            break;
        }
        return (local_4i ? 0x20006000 : 0x321b6f83) >> (arg0 & 0x1f) & 1;
        break;
    case 19:
        if (func_0075CD03() == 2) {
            return (local_4i ? 0x20006000 : 0x321b6f83) >> (arg0 & 0x1f) & 1 && local_8a;
            break;
        }
        return (local_4i ? 0x20006000 : D_0095B100[func_00743D12()]) >> (arg0 & 0x1f) & 1;
        break;
    case 3:
        if (func_0075CD03() == 2) {
            return 0x21b6f83 >> (arg0 & 0x1f) & 1 && local_8a;
            break;
        }
        return D_00DD7FF0 >= 0 ? 1 : !(arg0 & 0x1f);
        break;
    case 5:
        if (func_00758198()) {
            if (func_0075CD03() == 2) {
                return 112 >> (arg0 & 0x1f) & 1;
                break;
            }
            return D_00DD7FF0 >= 0 ? 1 : 112 >> (arg0 & 0x1f) & 1;
            break;
        }
        if (func_0075CD03() == 2) {
            return 0x20800 >> (arg0 & 0x1f) & 1;
            break;
        }
        return 112 >> (arg0 & 0x1f) & 1;
        break;
    case 6:
        if (func_0075CD03() == 2) {
            return 0x21b6f83 >> (arg0 & 0x1f) & 1 && local_8a;
            break;
        }
        return 0x331b6f13 >> (arg0 & 0x1f) & 1;
        break;
    case 13:
        if (func_0075CD03() == 2) {
            return 0x21b6f83 >> (arg0 & 0x1f) & 1 && local_8a;
            break;
        }
        return 0x4048008 >> (arg0 & 0x1f) & 1;
        break;
    case 8:
        return 0x4040008 >> (arg0 & 0x1f) & 1;
        break;
    case 100:
        return (arg0 & 0x1f) == 7;
        break;
    default:
        return 1;
    }
}

/* @draft 0x0074344E ff7 func_0074344E */
int func_0074344E(void)
{
    return D_00DEDA9C;
}

/* @draft 0x00743458 ff7 func_00743458 */
int func_00743458(void)
{
    return D_00DEDA5C & 0xfff;
}

/* @draft 0x00743467 ff7 func_00743467 */
void func_00743467(int arg0)
{
    D_00DEDA6C = arg0 & 0xfff;
}

/* @draft 0x00743479 ff7 func_00743479 */
void func_00743479(int arg0)
{
    D_00DEDA6C = arg0 & 0xfff;
    D_00DEDA5C = D_00DEDA6C;
}

/* @draft 0x00743497 ff7 func_00743497 */
void func_00743497(int arg0)
{
    D_00DEDA74 = arg0;
    if (arg0 == 1) {
        D_00DEDA64 = D_0095B128[D_00DEDA9C];
        D_00DD7FF4 = D_0095B118[D_00DEDA9C];
    }
}

/* @draft 0x007434CF ff7 func_007434CF */
int func_007434CF(void)
{
    return D_00DEDA74;
}

/* @draft 0x007434D9 ff7 func_007434D9 */
int func_007434D9(void)
{
    return D_00DD8158;
}

/* @draft 0x007434E3 ff7 func_007434E3 */
void func_007434E3(int arg0)
{
    D_00DD8158 = arg0;
}

/* @draft 0x007434F0 ff7 func_007434F0 */
int func_007434F0(void)
{
    return D_00DF5BD0;
}

/* @draft 0x007434FA ff7 func_007434FA */
void func_007434FA(int arg0)
{
    int local_3Cl[8];
    int local_1Cg[4];
    int local_Cf;
    s16 local_8f[2];
    int local_4i;

    *(Block8 *)local_8f = *(Block8 *)arg0;
    local_8f[1] = -D_00DD7FEC;
    func_00663133((S_00663133_8 *)D_00DEDA30);
    func_006631C7((S_00660E0B_8 *)D_00DD8008);
    func_0066298C((P_009E5084 *)(int)local_8f, (P_00A21A58 *)(int)local_1Cg, (int *)(int)&local_Cf);
    func_00663226((S_00660E0B_8 *)(int)local_3Cl, (S_00663226_C *)(int)local_1Cg);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cl);
}

/* @draft 0x00743567 ff7 func_00743567 */
void func_00743567(void)
{
    func_00663133((S_00663133_8 *)D_00DEDA30);
    func_006631C7((S_00660E0B_8 *)D_00DD8008);
}

/* @draft 0x00743586 ff7 func_00743586 */
s16 func_00743586(void)
{
    return D_00DD8A00;
}

/* @draft 0x00743591 ff7 func_00743591 */
void func_00743591(int arg0)
{
    D_00DF5BC4 = D_00DEDA9C;
    D_00DEDA9C = arg0;
    if ((!D_00DEDA9C || D_00DEDA9C == 1) && D_00DF5BD0 != 3) {
        D_00DEDA6C = 0;
    }
    D_00DE6A14 = D_00DEDA9C ? 160 : 120;
    D_00DD8A04 = (D_00DEDA9C != 3) * 120;
}

/* @draft 0x007435F8 ff7 func_007435F8 */
void func_007435F8(int arg0, int arg1)
{
    int local_10m[4];

    if (arg0) {
        if (arg1 == D_00DEDA90 || D_00DEDA90 == 6) {
            D_00DD8144 = 1;
            func_00758948((int)local_10m);
            func_0074643C((S_007480BC_mEC *)(int)local_10m, arg1 != 3 || D_00DEDA90 == 6);
        }
    } else {
        D_00DD8144 = 0;
        D_00DEDA90 = arg1;
    }
}

/* @draft 0x00743676 ff7 func_00743676 */
int func_00743676(void)
{
    return D_00DD8144;
}

/* @draft 0x00743680 ff7 func_00743680 */
void func_00743680(s16 arg0)
{
    D_00DE6A1C = arg0 + D_00DEDA6C + (-0x800);
}

/* @draft 0x0074369C ff7 func_0074369C */
int func_0074369C(void)
{
    return !D_00DEDAA0;
}

/* @draft 0x007436AD ff7 func_007436AD */
int func_007436AD(void)
{
    return D_00DF5BC0;
}

/* @draft 0x007436B7 ff7 func_007436B7 */
void func_007436B7(int arg0)
{
    D_00DD7FF0 = arg0;
}

/* @draft 0x007436C4 ff7 func_007436C4 */
int func_007436C4(void)
{
    return D_00DD7FF0;
}

/* @draft 0x007436CE ff7 func_007436CE */
void func_007436CE(S_0075426A_8 *arg0, S_007436CE_C *arg1, S_00660E0B_8 *arg2, int arg3)
{
    s16 local_3Cn[2];
    s16 local_38g[2];
    s16 local_34i[2];
    s16 local_30f[2];
    s16 local_2Cg;
    int unused_28n[3];
    int local_1Ce;
    int local_18c;
    int local_14a;
    int local_10n;
    int unused_Cb;
    s16 local_8h[2];
    s16 local_4i;

    local_2Cg = 0x1000;
    local_34i[0] = local_2Cg;
    local_3Cn[0] = local_34i[0];
    local_30f[1] = 0;
    local_30f[0] = local_30f[1];
    local_34i[1] = local_30f[0];
    local_38g[1] = local_34i[1];
    local_38g[0] = local_38g[1];
    local_3Cn[1] = local_38g[0];
    func_0066206B(arg1->f00, (S_005D2B8F_C *)(int)local_3Cn);
    func_0066228D(arg1->f04, (S_005D2B8F_C *)(int)local_3Cn);
    func_0066217C(arg1->f02, (S_005D2B8F_C *)(int)local_3Cn);
    func_00661AF5((S_005D2B8F_C *)D_00DEDA30, (S_005D2B8F_C *)(int)local_3Cn, (S_00663133_8 *)arg2);
    func_00663133((S_00663133_8 *)D_00DEDA30);
    if (D_00DEDA54 > 0 && arg3) {
        local_18c = D_00DD801A / 2;
        local_14a = D_00DD801E / 2;
        local_10n = D_00DD8022 / 2;
        D_00DEDA54--;
        if (!D_00DEDA54) {
            func_00754770(D_00E26C34);
        }
    } else {
        local_18c = D_00DD801A;
        local_14a = D_00DD801E;
        local_10n = D_00DD8022;
    }
    func_00663226(arg2, (S_00663226_C *)(int)&local_18c);
    func_006631C7(arg2);
    local_8h[0] = (int)arg0->f48;
    local_8h[1] = (int)arg0->f4C;
    local_4i = (int)arg0->f50;
    func_0066298C((P_009E5084 *)(int)local_8h, (P_00A21A58 *)(int)&local_18c, (int *)(int)&local_1Ce);
    arg0->f50 = 0.0f;
    arg0->f4C = 0.0f;
    arg0->f48 = 0.0f;
    func_00663226(arg2, (S_00663226_C *)(int)&local_18c);
}

/* @draft 0x0074387B ff7 func_0074387B */
void func_0074387B(void)
{
    D_00DF5BCC = 5;
    D_00DEDA78 = 20;
    func_0075D2A9(0);
    func_007435F8(0, 0);
    func_0074BD49(16, 1);
}

/* @draft 0x007438B6 ff7 func_007438B6 */
void func_007438B6(void)
{
    D_00DF5BCC = 4;
    D_00DEDA78 = -20;
    func_0075D2A9(0);
    func_007435F8(0, 0);
    func_0074BD49(16, 1);
}

/* @draft 0x007438F1 ff7 func_007438F1 */
void func_007438F1(int arg0)
{
    func_0075D2A9(arg0);
    D_00DF5BCC = 8;
}

/* @draft 0x0074390C ff7 func_0074390C */
void func_0074390C(int arg0)
{
    if (D_00DF5BCC < 1) {
        D_00DD7FF4 = 0;
        D_00DEDA64 = D_00DD7FF4;
        D_00DEDA94 = 1;
        D_00DF5BCC = 1;
    }
    if (D_00DF5BCC == 1) {
        D_00DF5BCC = 2;
        func_007435F8(0, 0);
        func_0075D2A9(arg0);
        func_0074BD49(16, 1);
        D_00DF5BD8 = 1;
        func_00742B40(0);
    }
}

/* @draft 0x0074398D ff7 func_0074398D */
void func_0074398D(int arg0)
{
    if (D_00DF5BCC < 1) {
        D_00DD7FF4 = 0;
        D_00DEDA64 = D_00DD7FF4;
        D_00DEDA94 = 1;
        D_00DF5BCC = 1;
    }
    if (D_00DF5BCC == 1 || D_00DF5BCC == 2) {
        if (!D_00CB121C) {
            D_00DF5BCC = 3;
            func_007435F8(0, 0);
            func_0075D32C(arg0);
            if (func_00749A70()) {
                func_00749A5C();
            }
            func_00742B33(1);
            func_00742B40(0);
        } else {
            D_00DEDA54 = 30;
            func_0075D6C5();
        }
    }
}

/* @draft 0x00743A35 ff7 func_00743A35 */
void func_00743A35(void)
{
    if (D_00DF5BCC < 1) {
        D_00DD7FF4 = 0;
        D_00DEDA64 = D_00DD7FF4;
        D_00DEDA94 = 1;
        D_00DF5BCC = 1;
    }
    if (D_00DF5BCC == 1) {
        D_00DF5BCC = 3;
        func_007435F8(0, 0);
        func_0075D391();
    }
}

/* WHAT IT DOES: Packs the view mode and one more setting into four bits.
 * HOW: Bits 0 and 1 are D_00DEDA9C, bits 2 and 3 come from func_0075E4F3.
 * Entry: none.
 * Exit: the packed value. */
/* @implements 0x00743A8F ff7 func_00743A8F */
int func_00743A8F(void)
{
    return D_00DEDA9C & 3 | func_0075E4F3() * 4 & 0xc;
}

/* @draft 0x00743AAF ff7 func_00743AAF */
void func_00743AAF(int arg0)
{
    func_00743591(arg0 & 3);
    func_0075E4CF(arg0 >> 2 & 3);
}

/* @draft 0x00743AD5 ff7 func_00743AD5 */
u8 *func_00743AD5(s16 arg0)
{
    if (arg0 >= 0 && arg0 < D_00E27708) {
        return (u8 *)(D_00E2770A[arg0] + (int)&D_00E27708);
    }
    return 0;
}

/* @draft 0x00743B06 ff7 func_00743B06 */
void func_00743B06(void)
{
    D_00DEDA7C = 0;
}

/* @draft 0x00743B15 ff7 func_00743B15 */
void func_00743B15(int arg0)
{
    switch (arg0) {
    case 1:
        func_007435F8(0, 4);
        func_0074BD49(4, 1);
        break;
    case 4:
        func_007435F8(1, 4);
        func_0074BD22(16, 1);
        arg0 = 0;
    }
    D_00DEDA7C = arg0;
}

/* @draft 0x00743B73 ff7 func_00743B73 */
void func_00743B73(void)
{
    int local_8a;
    int local_4i;

    local_4i = func_00742B65();
    switch (D_00DEDA7C) {
    case 1:
        if (func_0074BDE1()) {
            D_00DEDA7C = 2;
        }
        break;
    case 2:
        local_8a = func_0040AC44();
        if (local_8a - D_00DE6A10 > 3 && local_8a - D_00DE6A10 < 6) {
            D_00DEDA7C = 3;
        }
        D_00DE6A10 = local_8a;
    }
}

/* @draft 0x00743BE6 ff7 func_00743BE6 */
void func_00743BE6(int arg0)
{
    D_00DE6A0C = arg0;
}

/* @draft 0x00743BF3 ff7 func_00743BF3 */
void func_00743BF3(int arg0)
{
    D_00DD8148 = arg0;
}

/* @draft 0x00743C00 ff7 func_00743C00 */
void func_00743C00(int arg0)
{
    D_00DEDA80 = arg0;
}

/* @draft 0x00743C0D ff7 func_00743C0D */
void func_00743C0D(void)
{
    switch (D_00DEDA74) {
    case 0:
        D_00DEDA6C += D_00DE6A0C;
        D_00DD7FF4 = 0;
        D_00DEDA64 = D_00DD7FF4;
        break;
    case 1:
        D_00DEDA6C += D_00DE6A0C;
        D_00DEDA64 += D_00DEDA80;
        if (D_00DEDA64 > 0x3a98) {
            D_00DEDA64 = 0x3a98;
        } else if (D_00DEDA64 < 1000) {
            D_00DEDA64 = 1000;
        }
        D_00DD7FF4 += D_00DD8148;
        if (D_00DD7FF4 > 0x780) {
            D_00DD7FF4 = 0x780;
        } else if (D_00DD7FF4 < 0x480) {
            D_00DD7FF4 = 0x480;
        }
    }
}

/* @draft 0x00743CEB ff7 func_00743CEB */
void func_00743CEB(int arg0)
{
    D_00DEDA64 = arg0;
}

/* @draft 0x00743CF8 ff7 func_00743CF8 */
void func_00743CF8(int arg0)
{
    D_00DD7FF4 = arg0;
}

/* @draft 0x00743D05 ff7 func_00743D05 */
void func_00743D05(int arg0)
{
    D_00DD813C = arg0;
}

/* @draft 0x00743D12 ff7 func_00743D12 */
int func_00743D12(void)
{
    return D_00DD813C;
}

/* @draft 0x00743D1C ff7 func_00743D1C */
void func_00743D1C(void)
{
}

/* @draft 0x00743D21 ff7 func_00743D21 */
void func_00743D21(void)
{
    if (!D_00DD7FC8 && !D_00DD7FCC) {
        D_00DF5BCC = 0;
        D_00DD7FCC = 1;
    }
}

/* @draft 0x00743D4C ff7 func_00743D4C */
int func_00743D4C(int *arg0, int *arg1, int *arg2, int arg3)
{
    int local_28k;
    int local_24i;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int unused_10j[2];
    int local_8h;
    int local_4i;

    func_00743D21();
    D_00DEDA70 = 0;
    D_00DEDA70 = arg3;
    if (D_00DF5BCC < 9) {
        if (!D_00DD7FC8) {
            if (*arg0) {
                local_20g = func_0075CE1E();
            } else {
                if (D_00DF5BCC != 6 && (*arg1 != 30 && (*arg1 != 31 && (*arg1 != 42 && *arg1 != 56)))) {
                    if (D_00DF5BCC != 7 && *arg1 >= 60) {
                        local_24i = 3;
                    } else {
                        local_24i = 0;
                    }
                    local_28k = local_24i;
                } else {
                    local_28k = 2;
                }
                local_20g = local_28k;
            }
            D_00DF5BD0 = local_20g;
            local_8h = func_0075CD4F();
            func_007443A9(!*arg0 && (*arg1 >= 36 && *arg1 <= 39) ? (local_8h > 0) + 9 : !D_00DF5BD0 ? local_8h : D_00DF5BD0 + 9);
            func_00754833();
            func_0075EDFC(local_8h == 3 || (local_8h == 4 || (local_8h == 6 || local_8h == 8)));
            D_00DEDA9C = 0;
            func_0075DEF0();
            func_00746633();
            func_0075CE2A(arg0, arg1, D_00DF5BD0 != 3);
            if (D_00DF5BD0 == 2) {
                func_00743591(2);
            }
            D_00DD8A04 = 0;
            func_00745A3D();
            func_0074464A();
            func_00749A7A();
            func_0074AFCF();
            func_0074B647();
            func_0074CC47();
            func_0075D6B1();
            func_0075D6E3(1);
            func_00743B06();
            func_00755000((P_00CB0C98 *)D_00E27700);
            func_0074C147();
            func_0074A593();
            func_00750E30();
            func_007572BB();
            func_0075C590();
            func_00754847(127);
            func_00759DE5((int)D_00DE6A30);
            func_0075A26C(0);
            func_0075A357();
            D_00DE6A08 = func_007578E5() - 3 ? 0x7d0 : 0xfa0;
            if (*arg0 == 1 || (*arg0 == 2 || (D_00DF5BCC == 7 || D_00DF5BCC == 6))) {
                func_0075D247();
            }
            if (D_00DF5BCC == 7 || D_00DF5BCC == 6) {
                func_0074994A(0xbb8);
            }
            if (D_00DF5BD0 == 2) {
                func_0075815A(1);
                func_007588B2(-0xbb8);
            }
            func_0074956F();
            func_0075EBE7(func_0075D51E());
            if (func_007547FD() < 6) {
                func_00754763(1);
            }
            if (func_007547FD()) {
                func_007547EA();
            } else {
                func_00754770(1);
            }
            func_00744C08();
            D_00DF5BCC = -15;
            D_00DD7FC8 = 1;
        }
        if (D_00DF5BCC < 6) {
            if (!D_00DF5BD4) {
                func_007446C5();
                func_007449C2(D_00DEDA68 - (D_00DEDA68 == 1));
                D_00E28B08 = 0;
                func_0075930C();
                func_00758948((int)&local_18b);
                local_4i = local_14p - D_00DD7FEC > 0 ? local_14p - D_00DD7FEC : -(local_14p - D_00DD7FEC);
                if (D_00DEDA74 != 2) {
                    D_00DD7FEC = !func_00758127() && local_4i <= 200 ? local_4i > 50 ? D_00DD7FEC + (local_14p > D_00DD7FEC ? 50 : -50) : local_14p : D_00DD7FEC * 7 + local_14p >> 3;
                }
                func_00744C08();
                func_00743C0D();
                func_00758948((int)&local_18b);
                func_0074B259((S_00749DE3_8 *)(int)&local_18b);
                func_0075A357();
                func_00744A8E(D_00DEDA5C);
                func_0074695D(D_00DEDA5C, 1);
                func_0075C111();
                func_00746049();
            }
            func_00745DAC();
            if (!D_00DF5BD4) {
                if (D_00DF5BCC < 9) {
                    func_007550F6();
                }
                func_0074F3A5();
                if ((D_00DEDA9C == 3 && !D_00DD7FF0) || (D_00DF5BD0 == 2 && func_0074951C())) {
                    func_00758948((int)&local_18b);
                    local_1Ch = func_007581CE();
                    D_00DD7FFC = local_14p > local_1Ch + 200;
                    if (!D_00DD7FFC && !D_00DD7FF0) {
                        if (func_00757919(0x2000)) {
                            func_007588B2(local_1Ch + 200 > -0xbb8 ? -0xbb8 : local_1Ch + 200);
                        } else {
                            if (func_007578E5() == 3 || local_1Ch < 0x7d0) {
                                func_007588B2(local_1Ch + 200);
                            } else {
                                func_00758A65();
                            }
                        }
                    }
                }
                func_0074A2C0(D_00DEDA5C);
                func_0074A958(D_00DEDA5C);
                func_00743B73();
                func_0074B6CC();
                if (D_00DF5BCC < 9 && D_00DF5BD0 != 3) {
                    func_0075DF18(D_00DEDA5C);
                }
                func_0075C962(0);
                func_0074D58B();
                func_006614DC(D_0095B0A0);
                if (D_00DF5BCC >= 0) {
                    func_007593EA();
                }
                func_007521DB();
                func_0074C4B1();
                func_0075EBA7();
                if (D_00DF5BCC == 1) {
                    func_0075D6F0();
                }
                func_007447F3(D_00DEDA68 - (D_00DEDA68 == 1));
            }
        }
        if (D_00DF5BCC >= 6) {
            func_0075A26C(1);
            while (func_0075C1EF()) {
                func_0075A357();
            }
            func_00746876();
            func_0075D1E9(arg0, arg1, arg2);
            if (*arg0 == 1) {
                func_00749A89(3);
                func_00745D8A();
            }
            func_00754833();
            if (D_00DF5BCC == 9) {
                D_00DD7FC4 = 1;
            }
            D_00DD7FC8 = 0;
        }
    }
    return func_00742B65();
}

/* @draft 0x007443A9 ff7 func_007443A9 */
void func_007443A9(s16 arg0)
{
    int unused_28b;
    int local_24d;
    int unused_20m[2];
    int local_18n;
    int unused_14g[5];

    D_00DF1B48[0].f00 = D_00E1EBE4;
    D_00DF5BBC = D_00E1EBE4 + 0x20800;
    if (arg0 > 10) {
        D_00DEDA70 = 0;
    }
    func_00750376(arg0);
    func_0075474A(local_18n);
    func_007548D0(arg0);
    func_0075EA90();
    func_0075ED92(arg0);
    func_0074F4CB("wm.ta", 0xe000, (int)&D_00DD8A08, 0);
    if (D_00DF5BD0 > 1) {
        D_00DD8A08 = 0;
    }
    func_0074F4CB((char *)func_00742CAC(3, D_00DF5BD0), 0x7000, (int)D_00DE6A30, 0);
    func_0074F4CB("mes", 0x1000, (int)&D_00E27708, 0);
    func_0074F4CB("field.tbl", 0x600, (int)D_00E29318, 0);
    func_0074F4CB("atn.tbl", 0x400, (int)&D_00E28708[0], 0);
    func_0074F4CB("enc_w.bin", 0x8a0, (int)&D_00DD8160[0].f00, 0);
    if (D_00DF5BD0 == 2) {
        func_0074BDF2();
        for (local_24d = 1; local_24d < 2; local_24d++) {
            func_0074BEB1(local_24d);
        }
    }
    D_00DEDA68 = 2;
    D_00DD8144 = 1;
    D_00DEDA90 = 0;
    D_00DEDA94 = 0;
    D_00DD7FFC = 0;
    D_00DEDAA0 = 0;
    D_00DD7FF4 = 0;
    D_00DE6A14 = 160;
    D_00DD8134 = D_00DE6A14;
    D_00DD7FF0 = 0;
    D_00DEDA84 = 0;
    D_00DD8028 = 0;
    D_00DD8158 = 0;
    D_00DD8A04 = 0;
    D_00DEDA5C = 0;
    D_00DEDA6C = D_00DEDA5C;
    D_00DD7FEC = 0;
    D_00DE6A20 = 0;
    D_00E276F8 = 0;
    D_00DEDA50 = 0x5dc;
    D_00DEDA60 = 0x2710;
    D_00DEDA80 = 0;
    D_00DD8148 = D_00DEDA80;
    D_00DE6A0C = D_00DD8148;
    D_00DE6A1C = 0;
    D_00DEDA54 = 0;
    D_00DD813C = 0;
    D_00DF5BC0 = 0x1388;
    D_00DEDA88 = 0;
    D_00DD8004 = 0;
    D_00DEDA74 = 0;
    D_00DF5BD8 = 0;
}

/* @draft 0x0074464A ff7 func_0074464A */
void func_0074464A(void)
{
    int local_Cb;
    int local_8;
    S_0074464A_m4 *local_4i;

    for (local_8 = 0; local_8 < 2; local_8++) {
        for (local_Cb = 0; local_Cb < 0xd00; local_Cb++) {
            local_4i = (S_0074464A_m4 *)(D_00DF1B48[local_8].f00 + local_Cb * 40);
            local_4i->f00 = local_4i->f00 & 0xffffff | 0x9000000;
            local_4i->f07 = 52;
        }
    }
    func_0074A113();
}

/* WHAT IT DOES: Sets the offset of the world map's picture on the screen.
 * HOW: Takes the height from D_00DD8134 and doubles it unless D_00DD7FC0 is 1. While D_00DEDA88 is set, two
 *      random values from func_00749DA8 are added, so that the picture shakes.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x007446C5 ff7 func_007446C5 */
void func_007446C5(void)
{
    int local_8a;
    int local_4i;

    func_0074478B();
    func_006614DC(D_0095B0A0);
    if (D_00DEDA88) {
        if (D_00DD7FC0 == 1) {
            local_4i = (func_00749DA8() >> 6) - 2;
            local_8a = D_00DD8134 + (func_00749DA8() >> 6) + (-122);
        } else {
            local_4i = (func_00749DA8() >> 6) * 2 + (-4);
            local_8a = (D_00DD8134 - 122 + (func_00749DA8() >> 6)) * 2;
        }
        func_00661628(local_4i, local_8a);
    } else {
        local_8a = D_00DD7FC0 == 1 ? D_00DD8134 - 120 : D_00DD8134 * 2 + (-240);
        func_00661628(0, local_8a);
    }
}

/* @draft 0x0074478B ff7 func_0074478B */
void func_0074478B(void)
{
    D_00DD8004 = !D_00DD8004;
    D_00DE6A2C = D_00DF1B48[D_00DD8004].f00;
    D_00DD7FF8 = D_00DE6A2C;
    D_00E276FC = D_00DD8004 * 0x4074 + (int)D_00DEDB48;
    D_00DE6A24 = D_00DD8004 * 0x4074 + (int)D_00DEDAD8;
}

/* @draft 0x007447F3 ff7 func_007447F3 */
void func_007447F3(int arg0)
{
    S_007447F3_m18 *local_18;
    S_007447F3_m14 *local_14g;
    S_007447F3_m10 *local_10e;
    S_007447F3_mC *local_Cg;
    S_007447F3_m8 *local_8g;
    int local_4i;

    local_4i = 0x9c4;
    if (local_4i > 0xfff) {
        local_4i = 0xfff;
    }
    if (D_00DEDA94 && (func_0066DC3B(1, D_00E1D9D0) && func_00742B29())) {
        local_8g = func_0074A2A5();
        local_Cg = (S_007447F3_mC *)D_00E1D9D0->f70;
        local_Cg->f00 = (float)local_8g->f08;
        local_Cg->f04 = (float)local_8g->f0A;
        local_Cg->f08 = 0x3f7ff972;
        local_Cg->f0C = 0x3f800000;
        local_Cg->f10 = local_8g->f24;
        local_Cg->f14 = -0x1000000;
        local_10e = (S_007447F3_m10 *)((int)D_00E1D9D0->f70 + 32);
        local_10e->f00 = (float)local_8g->f10;
        local_10e->f04 = (float)local_8g->f12;
        local_10e->f08 = 0x3f7ff972;
        local_10e->f0C = 0x3f800000;
        local_10e->f10 = local_8g->f28;
        local_10e->f14 = -0x1000000;
        local_14g = (S_007447F3_m14 *)((int)D_00E1D9D0->f70 + 64);
        local_14g->f00 = (float)local_8g->f18;
        local_14g->f04 = (float)local_8g->f1A;
        local_14g->f08 = 0x3f7ff972;
        local_14g->f0C = 0x3f800000;
        local_14g->f10 = local_8g->f2C;
        local_14g->f14 = -0x1000000;
        local_18 = (S_007447F3_m18 *)((int)D_00E1D9D0->f70 + 96);
        local_18->f00 = (float)local_8g->f20;
        local_18->f04 = (float)local_8g->f22;
        local_18->f08 = 0x3f7ff972;
        local_18->f0C = 0x3f800000;
        local_18->f10 = local_8g->f30;
        local_18->f14 = -0x1000000;
    }
}

/* @draft 0x007449C2 ff7 func_007449C2 */
void func_007449C2(int arg0)
{
    int unused_14c;
    u32 local_10d;
    int unused_C;
    int local_8f;
    S_007449C2_m4 *local_4i;

    local_4i = (S_007449C2_m4 *)D_00DD8A0C;
    for (local_10d = 0; local_10d < D_00DD8A08; local_10d++) {
        local_8f = (int)&D_00DD8A08 + (local_4i->f00 >> 2) * 4 + (local_4i->f04 >> 2) * ((u32)func_0040AC44() / local_4i->f07 % local_4i->f06) * 4;
        D_00E1D1C0[D_0095EAA8[local_10d]] = D_00E1DC40[D_0095B070[local_10d] + (u32)func_0040AC44() / local_4i->f07 % local_4i->f06];
        local_4i++;
    }
}

/* @draft 0x00744A8E ff7 func_00744A8E */
void func_00744A8E(s16 arg0)
{
    int local_6C[8];
    int local_4Cj[8];
    int local_2Cl;
    int local_28f;
    int local_24d;
    int unused_20o;
    int local_1Ce;
    int local_18c;
    int local_14a;
    int unused_10j;
    s16 local_Cj[2];
    s16 local_8h;
    int local_4i;

    local_Cj[0] = func_00745AD6();
    local_8h = 0;
    local_Cj[1] = local_8h;
    func_0066239E((P_00B3F1F0 *)(int)local_Cj, (S_00663133_8 *)(int)local_6C);
    local_24d = 0;
    local_28f = local_24d;
    local_2Cl = local_28f;
    func_00663226((S_00660E0B_8 *)(int)local_6C, (S_00663226_C *)(int)&local_2Cl);
    func_00663133((S_00663133_8 *)(int)local_6C);
    func_006631C7((S_00660E0B_8 *)(int)local_6C);
    local_Cj[1] = 0;
    local_Cj[0] = local_Cj[1];
    local_8h = D_00DEDA60;
    func_0066298C((P_009E5084 *)(int)local_Cj, (P_00A21A58 *)(int)&local_1Ce, (int *)(int)&local_4i);
    local_2Cl = 0;
    local_28f = 0;
    local_4i = local_18c * 16 - D_00DD7FEC;
    local_24d = D_00DEDA60;
    func_00663226((S_00660E0B_8 *)D_00DD8008, (S_00663226_C *)(int)&local_2Cl);
    local_4i = local_4i * 256 / (local_14a * 16);
    if (local_4i < 0) {
        local_4i = 0;
    } else if (local_4i >= 512) {
        local_4i = 511;
    }
    local_Cj[0] = D_00E28708[local_4i] + 0x800;
    D_00DD8A00 = local_Cj[0];
    local_Cj[1] = arg0;
    local_8h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_Cj, (S_00663133_8 *)(int)local_6C);
    local_Cj[1] = 0;
    local_Cj[0] = local_Cj[1];
    local_8h = D_00DD8158;
    func_0066239E((P_00B3F1F0 *)(int)local_Cj, (S_00663133_8 *)(int)local_4Cj);
    func_00661AF5((S_005D2B8F_C *)(int)local_4Cj, (S_005D2B8F_C *)(int)local_6C, (S_00663133_8 *)D_00DEDA30);
}

/* The angle D_00DEDA5C one step nearer to D_00DEDA6C: a small step, or a large one when arg0 is 0.
 * The steps are halved when D_00DEDA68 is 1. */
inline int FollowAngle(int arg0)
{
    return arg0 ? (D_00DEDA68 == 1 ? D_00DEDA5C * 31 + D_00DEDA6C >> 5 : D_00DEDA5C * 15 + D_00DEDA6C >> 4)
                : (D_00DEDA68 == 1 ? D_00DEDA5C * 7 + D_00DEDA6C >> 3 : D_00DEDA5C * 3 + D_00DEDA6C >> 2);
}

/* WHAT IT DOES: Moves the player on the world map from the buttons, and turns the view.
 * HOW: Reads the buttons unless movement is off. The player's model gives the speed, the direction buttons
 *      the movement and the heading, and two other buttons turn the view. The movement is turned by the
 *      angle of the view before use. In view mode 3 and in state 2 the player also rises and sinks. The
 *      other buttons count when they are newly pressed. In the end the shown angle follows the wanted
 *      one by the shorter way.
 * Entry: none.
 * Exit: nothing. */
/* @implements 0x00744C08 ff7 func_00744C08 */
void func_00744C08(void)
{
    int local_80e;
    int local_7Ch;
    int local_78e[2];
    int local_70f;
    int unused_6Cb;
    int local_68;
    int local_64d;
    int local_60d;
    int local_5Cd[8];
    int local_3Ce;
    int local_38b;
    s16 local_34c[2];
    s16 local_30p;
    int local_2Cc;
    int local_28a;
    int local_24a;
    int local_20n;
    int local_1Ca;
    int unused_18i;
    s16 local_14o[2];
    s16 local_10l;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_4i = 0;
    local_68 = local_4i;
    func_00757863();
    local_28a = func_007578E5();
    if (D_00DD8144 && (D_00DEDAA0 <= 0 && func_0074951C())) {
        local_38b = func_0070E879();
        if (D_00DEDA9C != 2 && (D_00DEDA9C != 3 && (D_00DF5BD0 != 3 && local_38b & 0xc))) {
            func_00743591(2);
        }
        if (local_28a == 5 && local_38b & 0x40) {
            local_38b &= ~0xf000;
        }
        if (func_00757919(0x2000) && (D_00DEDA9C == 2 && (D_00DF5BD0 != 2 && local_38b & 0x20))) {
            local_38b &= ~0x4000;
        }
        if (func_007579F4()) {
            local_Ck = D_00DEDA68 * 60;
        } else {
            switch (local_28a) {
            case 3:
                local_Ck = D_00DEDA68 * 120;
                break;
            case 5:
                local_Ck = D_00DEDA68 * 60;
                break;
            case 6:
                local_Ck = D_00DEDA68 * 45;
                break;
            default:
                local_Ck = D_00DEDA68 * 30;
            }
        }
        if (((local_38b & 1 && !(D_00DEDA58 & 1)) || (local_38b & 2 && !(D_00DEDA58 & 2))) && (D_00DEDA9C != 3 && (!D_00DD7FF4 && (D_00DF5BD0 != 2 && D_00DF5BD0 != 3)))) {
            func_00743591(D_00DEDA9C ? 0 : 2);
            D_00DE6A14 = D_00DEDA9C ? 160 : 120;
        }
        if (func_00757919(0x2000) && (D_00DEDA9C == 2 && (D_00DF5BD0 != 2 && local_38b & 0x20))) {
            local_38b |= 0x1000;
        }
        D_00DE6A18 = 0xffff;
        if (local_38b & 0x8000) {
            local_68 = -local_Ck;
            D_00DE6A18 = 0xfc00;
        }
        if (local_38b & 0x2000) {
            local_68 = local_Ck;
            D_00DE6A18 = 0x400;
        }
        if (local_38b & 0x1000) {
            if (D_00DE6A18 == -1) {
                local_4i = -local_Ck;
                D_00DE6A18 = 0x800;
            } else {
                local_68 = local_68 * 3 >> 2;
                local_4i = local_Ck * -3 >> 2;
                D_00DE6A18 += D_00DE6A18 >> 1;
            }
        }
        if (local_38b & 0x4000) {
            if (D_00DE6A18 == -1) {
                local_4i = local_Ck;
                D_00DE6A18 = 0;
            } else {
                local_68 = local_68 * 3 >> 2;
                local_4i = local_Ck * 3 >> 2;
                D_00DE6A18 -= D_00DE6A18 >> 1;
            }
        }
        if (D_00DEDA9C == 2 || (D_00DEDA9C == 3 || D_00DF5BD0 == 3)) {
            local_3Ce = D_00DEDA9C == 3 && local_38b & 0x80;
            if (D_00DF5BD0 == 3) {
                D_00DEDA6C += func_0074ECC4(local_38b & 0xf000, local_38b & 0x20 && !(D_00DEDA58 & 0x20));
            } else if (!local_3Ce) {
                local_7Ch = (local_38b & 4 ? 1 : 0) + (local_38b & (D_00DEDA9C == 2 && (D_00DF5BD0 != 2 && local_38b & 0x4000) ? 0x2000 : 0x8000) ? 1 : 0);
                if (local_7Ch) {
                    D_00DEDA6C -= D_00DEDA68 * 8 * local_7Ch * (local_38b & 0x5000 ? 1 : 2) >> (D_00DF5BD0 == 2 && !(local_38b & 4));
                }
                local_7Ch = (local_38b & 8 ? 1 : 0) + (local_38b & (D_00DEDA9C == 2 && (D_00DF5BD0 != 2 && local_38b & 0x4000) ? 0x8000 : 0x2000) ? 1 : 0);
                if (local_7Ch) {
                    D_00DEDA6C += D_00DEDA68 * 8 * local_7Ch * (local_38b & 0x5000 ? 1 : 2) >> (D_00DF5BD0 == 2 && !(local_38b & 8));
                }
            }
            if (D_00DEDA6C < 0) {
                D_00DEDA6C += 0x1000;
            } else if (D_00DEDA6C >= 0x1000) {
                D_00DEDA6C -= 0x1000;
            }
            local_8i = 0;
            if (local_38b & 0x8000) {
                local_8i = 128;
            } else if (local_38b & 0x2000) {
                local_8i = -128;
            }
            if (D_00DEDA9C == 3 || D_00DF5BD0 == 2) {
                local_80e = local_38b & (local_3Ce ? 0xf000 : 32) ? local_Ck : 0;
                D_00DD8000 = D_00DF5BD0 == 2 ? local_80e : D_00DD8000 * 3 + local_80e >> 2;
                if (local_3Ce) {
                    local_68 = local_38b & 0x8000 ? -D_00DD8000 : local_38b & 0x2000 ? D_00DD8000 : 0;
                    local_4i = local_38b & 0x1000 ? -D_00DD8000 : local_38b & 0x4000 ? D_00DD8000 : 0;
                } else {
                    local_68 = 0;
                    local_4i = -D_00DD8000;
                }
                if (!(local_38b & 0x20)) {
                    local_8i = 0;
                }
            } else if (D_00DE6A18 != -1) {
                func_00757D33(D_00DE6A18 - D_00DEDA6C);
            }
            local_34c[0] = local_68;
            local_34c[1] = 0;
            local_30p = local_4i;
            local_10l = 0;
            local_14o[0] = local_10l;
            local_14o[1] = -D_00DEDA6C;
            func_0066239E((P_00B3F1F0 *)(int)local_14o, (S_00663133_8 *)(int)local_5Cd);
            local_1Ca = 0;
            local_20n = local_1Ca;
            local_24a = local_20n;
            func_00663226((S_00660E0B_8 *)(int)local_5Cd, (S_00663226_C *)(int)&local_24a);
            func_00663133((S_00663133_8 *)(int)local_5Cd);
            func_006631C7((S_00660E0B_8 *)(int)local_5Cd);
            func_0066298C((P_009E5084 *)(int)local_34c, (P_00A21A58 *)(int)local_78e, (int *)(int)&local_2Cc);
            local_68 = local_78e[0];
            local_4i = local_70f;
            local_60d = 0;
            if (D_00DEDA9C == 3 && !local_3Ce) {
                func_00758948((int)&local_24a);
                if ((local_38b & 0x1000 && (local_20n > 500 && (D_00DD7FFC && func_007582E6() != 27))) || local_20n > D_00DE6A08) {
                    func_007580D2(D_00DEDA68 * -50);
                    local_60d = 10;
                } else if (local_38b & 0x4000 && local_20n < D_00DE6A08 - D_00DEDA68 * 50) {
                    func_007580D2(D_00DEDA68 * 50);
                    local_60d = -10;
                }
            }
            if (D_00DF5BD0 == 2) {
                func_00758948((int)&local_24a);
                if (local_38b & 0x1000 && (local_20n > -0x1388 && D_00DD7FFC)) {
                    func_007580D2(D_00DEDA68 * -30);
                    local_60d = 10;
                }
                if (local_38b & 0x4000 && local_20n < -0xbb8) {
                    func_007580D2(D_00DEDA68 * 30);
                    local_60d = -10;
                }
            }
            if (D_00DEDA9C == 3) {
                local_64d = (((func_007580F4() && (D_00DD8158 > 0 ? D_00DD8158 : -D_00DD8158) >= 16) || local_8i) * 2 | D_00DEDA68 == 1) + 3;
                D_00DD8158 = ((1 << local_64d) - 1) * D_00DD8158 + local_8i + (1 << local_64d - 1) >> local_64d;
                D_00DF5BC8 = D_00DF5BC8 * 3 + local_60d >> 2;
                func_00759125(D_00DF5BC8 + 4, D_00DD8158 * 4, -D_00DD8158 * 2);
            }
            if (!local_8i && (D_00DD8158 > 0 ? D_00DD8158 : -D_00DD8158) <= 4) {
                D_00DD8158 = 0;
            }
            if (D_00DF5BD0 == 3) {
            } else {
                if (D_00DE6A18 != -1) {
                    D_00DE6A18 += 0x800;
                    if (D_00DE6A18 > 0x800) {
                        D_00DE6A18 -= 0x1000;
                    }
                    if (!(local_38b & 0x4000)) {
                        D_00DE6A18 >>= 1;
                    }
                    D_00DE6A1C = D_00DE6A18;
                } else {
                    D_00DE6A18 = D_00DE6A1C;
                }
                func_00757D33(0x800 - D_00DEDA6C + (D_00DEDA9C == 2 && D_00DF5BD0 != 2 ? D_00DE6A18 : 0));
            }
        } else {
            D_00DD8158 >>= 1;
            if (D_00DE6A18 != -1) {
                func_00757D33(D_00DE6A18);
            }
        }
        if (local_28a == 6) {
            if (local_38b & 0xf000 && !(D_00DEDA58 & 0xf000)) {
                func_00754858(8, 32);
            }
            if (!(local_38b & 0xf000) && D_00DEDA58 & 0xf000) {
                func_00754858(8, 0);
            }
        }
        if (func_00757919(0x2000) && (local_38b & 0x40 && !(D_00DEDA58 & 0x40))) {
            if (D_00DF5BD0 == 2 && func_007582E6() == 3) {
                func_0074387B();
            } else {
                if (func_007582E6() == 3) {
                    func_007438B6();
                }
            }
        }
        if ((local_38b & 0x800 && !(D_00DEDA58 & 0x800)) || (local_38b & 0x100 && !(D_00DEDA58 & 0x100))) {
            func_0075E4CF(!D_00DF5BD0 ? (func_0075E4F3() + 1) % 3 : !func_0075E4F3() * 2);
        }
        if (local_38b & 0x10 && (!(D_00DEDA58 & 0x10) && D_00DF5BCC == 1)) {
            if (local_28a == 3) {
                func_0075A26C(6);
            } else {
                if (func_00757919(71) && func_007582E6() != 14) {
                    func_0074BD49(16, 1);
                    func_007435F8(0, 1);
                    D_00DF5BCC = 2;
                    func_00742B40(0);
                }
            }
        }
        if (local_38b & 0xa00c) {
            func_00749DA8();
        }
        D_00DEDA58 = local_38b;
        if (func_007582E6() == 14) {
            func_0074F374((int *)(int)&local_68, (int *)(int)&local_4i);
        }
        if (local_28a == 5) {
            func_0075487C(local_68 | local_4i ? 493 : -493);
        }
        func_00759037(local_68, local_4i);
        func_00758B1E();
    }
    if (!D_00DD8144 && func_007582E6() == 14) {
        func_0074F374((int *)(int)&local_68, (int *)(int)&local_4i);
        func_00759037(local_68, local_4i);
        func_00758B1E();
    }
    if (D_00DEDA9C != 3) {
        D_00DD8134 = D_00DD8134 * 3 + D_00DE6A14 >> 2;
    }
    if (D_00DEDA5C < D_00DEDA6C - 0x800) {
        D_00DEDA5C += 0x1000;
    } else if (D_00DEDA5C > D_00DEDA6C + 0x800) {
        D_00DEDA5C -= 0x1000;
    }
    D_00DEDA5C = FollowAngle(3);
}

/* @draft 0x00745A3D ff7 func_00745A3D */
void func_00745A3D(void)
{
    D_00DD8134 = !D_00DF5BC4 ? 120 - (D_00DD8028 * 30 >> 8) : 160 - (D_00DD8028 * 70 >> 8);
    D_0095B0A0 = 400 - (D_00DD8028 * 200 >> 8);
    D_00DEDA60 = 0x2710 - (D_00DD8028 * 0x1770 >> 8);
    D_00DF5BC0 = 0x1388 - (D_00DD8028 * 0x9c4 >> 8);
}

/* @draft 0x00745AD6 ff7 func_00745AD6 */
int func_00745AD6(void)
{
    int local_2Ck;
    int local_28f;
    int local_24d;
    int unused_20m[2];
    int local_18a;
    int local_14o[4];
    int local_4i;

    if (D_00DD7FF0) {
        if (!D_00DEDA84) {
            if (D_00DD7FF0 > 0) {
                func_00743591(3);
                D_00DE6A08 = func_007578E5() - 3 ? 0x7d0 : 0xfa0;
            }
            D_00DD8130 = D_00DEDA6C;
            if (D_00DD8130 >= 0x800) {
                D_00DD8130 -= 0x1000;
            }
        }
        D_00DEDA84 += D_00DEDA68 * ((D_00DD8028 < 128) * 2 + (-1));
        if (D_00DEDA84) {
            D_00DD8028 += D_00DEDA84;
            if (D_00DD8028 < 0) {
                D_00DD8028 = 0;
            } else if (D_00DD8028 > 256) {
                D_00DD8028 = 256;
            }
            func_00745A3D();
            func_00758948((int)local_14o);
            func_007589B2((int)&local_28f);
            local_18a = func_007581CE();
            func_007588CB(local_18a + (((D_00DD7FF0 > 0 ? D_00DE6A08 : local_24d) - local_18a) * D_00DD8028 >> 8));
            if (!D_00DF5BC4 || D_00DF5BC4 == 1) {
                D_00DEDA6C = D_00DD8028 * D_00DD8130 >> 8;
            }
        } else {
            if (D_00DD7FF0 < 0) {
                func_00743591(D_00DF5BC4);
                func_007435F8(0, 2);
            }
            D_00DD7FF0 = 0;
        }
    }
    local_2Ck = D_00DD7FF0 < 0 && !D_00DF5BC4 ? 0 : D_00DEDA9C;
    local_4i = D_00DD7FF4 ? D_00DD7FF4 : D_0095B118[local_2Ck] + D_00DE6A20;
    D_00DEDA50 = D_00DEDA68 == 1 ? D_00DEDA50 * 7 + local_4i >> 3 : D_00DEDA50 * 3 + local_4i >> 2;
    local_4i = D_00DEDA64 ? D_00DEDA64 : D_0095B128[local_2Ck];
    D_00DEDA60 = D_00DEDA68 == 1 ? D_00DEDA60 * 7 + local_4i >> 3 : D_00DEDA60 * 3 + local_4i >> 2;
    return D_00DD8028 * ((D_00DD7FEC >> 5) + 0x6d6) + (256 - D_00DD8028) * D_00DEDA50 >> 8;
}

/* @draft 0x00745D8A ff7 func_00745D8A */
void func_00745D8A(void)
{
    if (D_00CB1F38 == 1) {
        func_006C25A8();
        func_006C1EDE();
        D_00CB1F38 = 0;
    }
}

/* @draft 0x00745DAC ff7 func_00745DAC */
void func_00745DAC(void)
{
    int local_10g;
    int local_Cg;
    int unused_8l[2];

    switch (D_00DF5BCC) {
    case 0:
        if (D_00DEDA64) {
            D_00DEDA64 += 80;
            if (D_00DEDA64 >= D_0095B128[D_00DEDA9C] >> 1 && (D_00DF5BD0 != 2 && D_00DF5BD0 != 3)) {
                D_00DEDA94 = 1;
            }
            if (D_00DEDA64 >= D_0095B128[D_00DEDA9C]) {
                D_00DEDA64 = 0;
                if (!D_00DD7FF4) {
                    D_00DF5BCC = 1;
                }
            }
        }
        if (D_00DD7FF4) {
            D_00DD7FF4 += 3;
            if (D_00DD7FF4 >= D_0095B118[D_00DEDA9C]) {
                D_00DD7FF4 = 0;
                if (D_00DF5BD0 != 2 && D_00DF5BD0 != 3) {
                    D_00DEDA94 = 1;
                }
                if (!D_00DEDA64) {
                    D_00DF5BCC = 1;
                }
            }
        }
        break;
    case 2:
        if (func_0074BDE1()) {
            if (D_00DF5BD8) {
                D_00DF5BCC = 3;
                D_00DF5BD8 = 0;
            } else if (!D_00DF5BD4) {
                func_0075D623(func_00758312());
                func_0075D07B();
                func_00749A89(3);
                func_00745D8A();
                func_00746044();
                D_00DF5BD4 = 1;
                func_0074B6CC();
            } else {
                func_00749B1E(3);
                func_007435F8(1, 1);
                func_0075D5CC();
                func_0074464A();
                func_007446C5();
                func_0074BD22(16, 1);
                D_00DF5BCC = 1;
                D_00DF5BD4 = 0;
                func_00742B40(1);
            }
        }
        break;
    case 4:
    case 5:
        func_00758948((int)&local_10g);
        func_007588B2(local_Cg + D_00DEDA78);
        D_00DEDA78 += D_00DEDA78 >> 2;
        if (func_0074BDE1()) {
            D_00DF5BCC = (D_00DF5BCC != 4) + 6;
        }
        break;
    case 3:
        D_00DF5BCC = 9;
        break;
    default:
        if (D_00DF5BCC < 0) {
            D_00DF5BCC++;
            if (!D_00DF5BCC) {
                if (D_00DF5BD0 != 2 && D_00DF5BD0 != 3) {
                    D_00DEDA94 = 1;
                }
                D_00DF5BCC = 1;
                func_0074BD22(16, 1);
            }
        }
    }
}

/* @draft 0x00746044 ff7 func_00746044 */
void func_00746044(void)
{
}

/* @draft 0x00746049 ff7 func_00746049 */
void func_00746049(void)
{
    if (D_00DF5BCC == 1 && D_00DF5BD0 != 2) {
        D_00DD8154 = D_00DD8154 * 7 + D_00E28B08 * 256 >> 3;
        D_00DD8140 = D_00DD8154 > 128;
        D_00DD814C = D_00DD8140 ? D_00DD814C + 1 : 0;
        if (D_00DE6A28 != D_00DD8140) {
            D_00DEDAA4 = 0;
            D_00DEDA8C = 15;
        }
        if ((func_00758127() || D_00DD814C >= 15) && D_00DEDA8C-- < 0) {
            D_00DEDAA4 = 1;
        }
        if (D_00DEDAA4) {
            if (D_00DD8140) {
                if (D_00DE6A20 > -350) {
                    D_00DE6A20 -= 5;
                }
            } else if (D_00DE6A20 < 0) {
                D_00DE6A20 += 5;
            }
        }
        D_00DE6A28 = D_00DD8140;
    }
}

/* @draft 0x00746168 ff7 func_00746168 */
int func_00746168(void)
{
    return D_00DF5BCC;
}
