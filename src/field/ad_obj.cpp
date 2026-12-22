#include "game.h"

/* @draft 0x0063CA40 ff7 func_0063CA40 */
int func_0063CA40(u16 arg0)
{
    u16 local_4i;

    if (D_00CF1310) {
        func_0065F610((int)D_00CF1310, "C:\\FF7\\field\\src\\ad_obj.cpp", 856);
        D_00CF1310 = 0;
    }
    D_00CF1310 = func_0065F871(arg0 * 0x288c, "C:\\FF7\\field\\src\\ad_obj.cpp", 860);
    if (!D_00CF1310) {
        return 0;
    }
    for (local_4i = 0; local_4i < arg0; local_4i++) {
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380) = 0;
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380 + 256) = 0;
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380 + 512) = 0;
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380 + 768) = 0;
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380 + 801) = 0;
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380 + 804) = 0;
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380 + 807) = 0;
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380 + 810) = 0;
        *(s16 *)((char *)D_00CF1310 + local_4i * 10380 + 820) = 0;
        *(s16 *)((char *)D_00CF1310 + local_4i * 10380 + 838) = 0;
        *(s16 *)((char *)D_00CF1310 + local_4i * 10380 + 840) = 0;
        *(s16 *)((char *)D_00CF1310 + local_4i * 10380 + 842) = 0;
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380 + 844) = 0;
        *(u8 *)((char *)D_00CF1310 + local_4i * 10380 + 0x284c) = 0;
    }
    return 1;
}

/* @draft 0x0063CC72 ff7 func_0063CC72 */
void func_0063CC72(void)
{
    if (D_00CF1310) {
        func_0065F610((int)D_00CF1310, "C:\\FF7\\field\\src\\ad_obj.cpp", 893);
        D_00CF1310 = 0;
    }
}

/* @draft 0x0063CCA2 ff7 func_0063CCA2 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0063CCA2(int arg0)
{
    strcpy(D_00CF1290, (char *)arg0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0063CCD0 ff7 func_0063CCD0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0063CCD0(void)
{
    int local_31Cp[1];
    int local_318j[64];
    int local_218h;
    int local_214g[64];
    int local_114i;
    S_00428FFC_mC *local_110g;
    int local_10Ch;
    S_00428FFC_mC *local_108b;
    s8 local_104p[4];
    s8 local_100a[256];

    *(int *)local_104p = (int)func_00620480("short.txt", D_008FDA7C);
    local_108b = func_00620480("long.txt", D_008FDA8C);
    local_110g = func_00620480("rename.txt", D_008FDA9C);
    for (local_10Ch = 0; local_10Ch < 0x494b; local_10Ch++) {
        strcpy((char *)(int)local_214g, "ren ");
        local_100a[0] = 0;
        fgets((int)local_100a, 127, *(int *)local_104p);
        if (strlen((char *)(int)local_100a) && local_104p[strlen((char *)(int)local_100a) + 3] == 10) {
            local_104p[strlen((char *)(int)local_100a) + 3] = 0;
        }
        strcat((char *)(int)local_214g, (char *)(int)local_100a);
        strcat((char *)(int)local_214g, D_008FDAB4);
        local_100a[0] = 0;
        fgets((int)local_100a, 127, (int)local_108b);
        local_104p[strlen((char *)(int)local_100a) + 3] = 0;
        if (strlen((char *)(int)local_100a) && local_104p[strlen((char *)(int)local_100a) + 3] == 10) {
            local_104p[strlen((char *)(int)local_100a) + 3] = 0;
        }
        local_31Cp[0] = strlen((char *)(int)local_100a);
        local_218h = local_31Cp[0];
        local_31Cp[0]--;
        while (local_100a[local_31Cp[0]] != 92) {
            local_31Cp[0]--;
        }
        for (local_114i = local_31Cp[0] + 1; local_114i < local_218h; local_114i++) {
            *(u8 *)((char *)local_31Cp + (local_114i - local_31Cp[0]) + 3) = local_100a[local_114i];
        }
        *(u8 *)((char *)local_31Cp + (local_114i - local_31Cp[0]) + 3) = 0;
        strcat((char *)(int)local_214g, (char *)(int)local_318j);
        strcat((char *)(int)local_214g, D_008FDAB8);
        func_00620623(local_110g, (char *)(int)local_214g, strlen((char *)(int)local_214g));
    }
    func_0062049E(local_110g);
    func_0062049E((S_00428FFC_mC *)*(int *)local_104p);
    func_0062049E(local_108b);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0063D022 ff7 func_0063D022 */
int func_0063D022(int arg0)
{
    int unused_18d;
    u16 local_14g;
    u16 local_10e;
    u16 local_Cg;
    S_00428FFC_mC *local_8g;
    u16 local_4i;

    if (!arg0) {
        return 0;
    }
    local_8g = func_00620480((char *)arg0, "rb");
    if (!local_8g) {
        return 0;
    }
    func_00620572(local_8g, (int)&local_4i);
    if (local_4i) {
        return 0;
    }
    D_00CF1314 = 0;
    D_00CF1318 = 0;
    func_00620572(local_8g, (int)&D_00CF1314);
    if (D_00CF1314 > 20) {
        D_00CF1314 = 20;
    }
    func_00620572(local_8g, (int)&D_00CF1318);
    func_0063CA40(D_00CF1314);
    for (local_Cg = 0; local_Cg < D_00CF1314; local_Cg++) {
        func_00620572(local_8g, (int)&local_14g);
        func_006205DE(local_8g, (int)D_00CF1310 + local_Cg * 0x288c, local_14g);
        *(u8 *)((char *)D_00CF1310 + local_Cg * 10380 + local_14g) = 0;
        func_00620572(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + 838);
        func_00620572(local_8g, (int)&local_14g);
        func_006205DE(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + 512, local_14g);
        *(u8 *)((char *)D_00CF1310 + local_Cg * 10380 + local_14g + 512) = 0;
        func_0063DB51((S_0063DB51_8 *)((int)D_00CF1310 + local_Cg * 0x288c + 512));
        func_006205DE(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + 768, 4);
        func_00620572(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + 842);
        for (local_10e = 0; local_10e < 3; local_10e++) {
            func_0062053C(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + local_10e * 3 + 810);
            func_0062053C(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + local_10e * 3 + 811);
            func_0062053C(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + local_10e * 3 + 812);
            func_00620572(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + local_10e * 6 + 820);
            func_00620572(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + local_10e * 6 + 822);
            func_00620572(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + local_10e * 6 + 824);
        }
        func_0062053C(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + 807);
        func_0062053C(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + 808);
        func_0062053C(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + 809);
        for (local_10e = 0; local_10e < *(s16 *)((char *)D_00CF1310 + local_Cg * 10380 + 842); local_10e++) {
            func_00620572(local_8g, (int)&local_14g);
            func_006205DE(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + local_10e * 148 + 844, local_14g);
            *(u8 *)((char *)D_00CF1310 + local_Cg * 10380 + local_10e * 148 + local_14g + 844) = 0;
            func_0063DB51((S_0063DB51_8 *)((int)D_00CF1310 + local_Cg * 0x288c + local_10e * 148 + 844));
            func_00620572(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + local_10e + 0x284c);
        }
    }
    func_0062049E(local_8g);
    return 1;
}

/* @draft 0x0063D5A6 ff7 func_0063D5A6 */
int func_0063D5A6(int arg0, s16 *arg1)
{
    func_0063D5BC(arg1);
    return 1;
}

/* @draft 0x0063D5BC ff7 func_0063D5BC */
void func_0063D5BC(s16 *arg0)
{
    *arg0 = *D_00CF131C;
    *(int *)&D_00CF131C += 2;
}

/* @draft 0x0063D5DD ff7 func_0063D5DD */
int func_0063D5DD(int arg0, u8 *arg1)
{
    func_0063D5F3(arg1);
    return 1;
}

/* @draft 0x0063D5F3 ff7 func_0063D5F3 */
void func_0063D5F3(u8 *arg0)
{
    *arg0 = *D_00CF131C;
    (*(int *)&D_00CF131C)++;
}

/* @draft 0x0063D612 ff7 func_0063D612 */
int func_0063D612(int arg0, int *arg1)
{
    func_0063D628(arg1);
    return 1;
}

/* @draft 0x0063D628 ff7 func_0063D628 */
void func_0063D628(int *arg0)
{
    *arg0 = *D_00CF131C;
    D_00CF131C++;
}

/* @draft 0x0063D647 ff7 func_0063D647 */
int func_0063D647(int arg0, int arg1, int arg2)
{
    func_0063D661(arg1, arg2);
    return 1;
}

/* @draft 0x0063D661 ff7 func_0063D661 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0063D661(int arg0, int arg1)
{
    memcpy((char *)arg0, (char *)D_00CF131C, arg1);
    *(int *)&D_00CF131C += arg1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0063D693 ff7 func_0063D693 */
int func_0063D693(int arg0)
{
    int unused_18d;
    u16 local_14g;
    u16 local_10e;
    u16 local_Cg;
    int local_8g;
    int local_4i;

    if (!arg0) {
        return 0;
    }
    D_00CF1314 = 0;
    D_00CF1318 = 0;
    D_00CF131C = (int *)func_0063083A(2);
    func_0063D5A6(local_8g, (s16 *)(int)&local_4i);
    func_0063D5A6(local_8g, (s16 *)&D_00CF1314);
    func_0063D5A6(local_8g, &D_00CF1318);
    func_0063CA40(D_00CF1314);
    for (local_Cg = 0; local_Cg < D_00CF1314; local_Cg++) {
        func_0063D5A6(local_8g, (s16 *)(int)&local_14g);
        func_0063D647(local_8g, (int)D_00CF1310 + local_Cg * 0x288c, local_14g);
        *(u8 *)((char *)D_00CF1310 + local_Cg * 10380 + local_14g) = 0;
        func_0063D5A6(local_8g, (s16 *)((int)D_00CF1310 + local_Cg * 0x288c + 838));
        func_0063D647(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + 512, 8);
        *(u8 *)((char *)D_00CF1310 + local_Cg * 10380 + 520) = 0;
        func_0063D647(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + 768, 4);
        func_0063D5A6(local_8g, (s16 *)((int)D_00CF1310 + local_Cg * 0x288c + 842));
        for (local_10e = 0; local_10e < 3; local_10e++) {
            func_0063D5DD(local_8g, (u8 *)((int)D_00CF1310 + local_Cg * 0x288c + local_10e * 3 + 810));
            func_0063D5DD(local_8g, (u8 *)((int)D_00CF1310 + local_Cg * 0x288c + local_10e * 3 + 811));
            func_0063D5DD(local_8g, (u8 *)((int)D_00CF1310 + local_Cg * 0x288c + local_10e * 3 + 812));
            func_0063D5A6(local_8g, (s16 *)((int)D_00CF1310 + local_Cg * 0x288c + local_10e * 6 + 820));
            func_0063D5A6(local_8g, (s16 *)((int)D_00CF1310 + local_Cg * 0x288c + local_10e * 6 + 822));
            func_0063D5A6(local_8g, (s16 *)((int)D_00CF1310 + local_Cg * 0x288c + local_10e * 6 + 824));
        }
        func_0063D5DD(local_8g, (u8 *)((int)D_00CF1310 + local_Cg * 0x288c + 807));
        func_0063D5DD(local_8g, (u8 *)((int)D_00CF1310 + local_Cg * 0x288c + 808));
        func_0063D5DD(local_8g, (u8 *)((int)D_00CF1310 + local_Cg * 0x288c + 809));
        for (local_10e = 0; local_10e < *(s16 *)((char *)D_00CF1310 + local_Cg * 10380 + 842); local_10e++) {
            func_0063D5A6(local_8g, (s16 *)(int)&local_14g);
            func_0063D647(local_8g, (int)D_00CF1310 + local_Cg * 0x288c + local_10e * 148 + 844, local_14g);
            *(u8 *)((char *)D_00CF1310 + local_Cg * 10380 + local_10e * 148 + local_14g + 844) = 0;
            func_0063D5A6(local_8g, (s16 *)((int)D_00CF1310 + local_Cg * 0x288c + local_10e + 0x284c));
        }
    }
    return 1;
}

/* @draft 0x0063DB51 ff7 func_0063DB51 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0063DB51(S_0063DB51_8 *arg0)
{
    u16 local_10Cp;
    u16 local_108i;
    u16 local_104e;
    int local_100a[64];

    local_108i = strlen((char *)arg0);
    if (local_108i > 0) {
        strcpy((char *)(int)local_100a, D_00CF1290);
        strcat((char *)(int)local_100a, (char *)D_008FD894);
        local_10Cp = strlen((char *)(int)local_100a);
        if (arg0->f01 == 49 && arg0->f02 == 100) {
            if (arg0->f11 == 116 && (arg0->f12 == 111 && (arg0->f13 == 114 && (arg0->f20 == 92 && arg0->f21 == 92)))) {
                for (local_104e = 33; local_104e < local_108i - 1; local_104e++) {
                    *(u8 *)((char *)arg0 + local_104e) = *(u8 *)((char *)arg0 + local_104e + 1);
                }
                *(u8 *)((char *)arg0 + local_108i - 1) = 0;
            }
            if (arg0->f10 == 92) {
                for (local_104e = 16; local_104e < local_108i; local_104e++) {
                    *(u8 *)((char *)&local_10Cp + local_104e + local_10Cp - 4) = *(u8 *)((char *)arg0 + local_104e);
                }
                *(u8 *)((char *)&local_10Cp + local_104e + local_10Cp - 4) = 0;
            } else {
                for (local_104e = 13; local_104e < local_108i; local_104e++) {
                    *(u8 *)((char *)&local_10Cp + local_104e + local_10Cp - 1) = *(u8 *)((char *)arg0 + local_104e);
                }
                *(u8 *)((char *)&local_10Cp + local_104e + local_10Cp - 1) = 0;
            }
        } else {
            for (local_104e = 11; local_104e < local_108i; local_104e++) {
                *(u8 *)((char *)&local_10Cp + local_104e + local_10Cp + 1) = *(u8 *)((char *)arg0 + local_104e);
            }
            *(u8 *)((char *)&local_10Cp + local_104e + local_10Cp + 1) = 0;
        }
        strcpy((char *)arg0, (char *)(int)local_100a);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0063DED8 ff7 func_0063DED8 */
void func_0063DED8(void)
{
    u16 local_8a;
    u16 local_4i;

    for (local_4i = 0; local_4i < 20; local_4i++) {
        if (D_00CF1240[local_4i]) {
            func_0069AD4F(1, (S_0069AF9A_18 *)D_00CF1240[local_4i]);
            D_00CF1240[local_4i] = 0;
        }
    }
    for (local_4i = 0; local_4i < D_00CF0DEE; local_4i++) {
        if (D_00CF0DE8) {
            func_0064CFC6((S_0064CFC6_8 *)((int)D_00CF0DE8 + local_4i * 400));
            if (D_00CF0DE8[local_4i].f178) {
                if (D_00CF0DE8[local_4i].f178->fB4) {
                    func_006913EE(D_00CF0DE8[local_4i].f178->fB4);
                }
                func_0065F610((int)D_00CF0DE8[local_4i].f178, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x53c);
                D_00CF0DE8[local_4i].f178 = 0;
            }
            for (local_8a = 0; local_8a < D_00CF0DE8[local_4i].f22; local_8a++) {
                if (D_00CF0DE8[local_4i].f17C && D_00CF0DE8[local_4i].f17C[local_8a]) {
                    func_0069058E((S_00428FFC_mC *)D_00CF0DE8[local_4i].f17C[local_8a]);
                    D_00CF0DE8[local_4i].f17C[local_8a] = 0;
                }
            }
            if (D_00CF0DE8[local_4i].f17C) {
                func_0065F610((int)D_00CF0DE8[local_4i].f17C, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x54a);
                D_00CF0DE8[local_4i].f17C = 0;
            }
        }
    }
    if (D_00CF0DE8) {
        func_0065F610((int)D_00CF0DE8, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x551);
        D_00CF0DE8 = 0;
    }
}

/* @draft 0x0063E1EB ff7 func_0063E1EB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0063E1EB(S_00673C7E_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_590d[64];
    int local_490f;
    int local_48Ci[64];
    int local_38Cg[64];
    int local_28Cm[64];
    u16 local_18Cn;
    u16 local_188h;
    S_0063E1EB_m184 *local_184h;
    int local_180i;
    int local_17Ci;
    int local_178;
    float local_174g;
    float local_170g;
    float local_16Ch;
    u8 local_168e[4];
    u8 local_164e[4];
    int local_160c[16];
    int local_120e[64];
    float local_20a;
    float local_1Ca;
    float local_18n;
    u8 local_14o[4];
    float local_10l;
    float local_Ck;
    float local_8i;
    u8 local_4i[4];

    if (!D_00CF1310) {
        return 0;
    }
    func_0063DED8();
    for (local_188h = 0; local_188h < 20; local_188h++) {
        D_00CF1240[local_188h] = 0;
    }
    if (D_00CF0B18 == 343) {
        D_00CF1310->f7CCB = 128;
        D_00CF1310->f7CCC = 100;
        D_00CF1310->f7CCD = 0;
        D_00CF1310->fA557 = 128;
        D_00CF1310->fA558 = 100;
        D_00CF1310->fA559 = 0;
        D_00CF1310->fCDE3 = 128;
        D_00CF1310->fCDE4 = 100;
        D_00CF1310->fCDE5 = 0;
        D_00CF1310->f11EFB = 128;
        D_00CF1310->f11EFC = 100;
        D_00CF1310->f11EFD = 0;
    }
    D_00CF0DEE = D_00CF1314;
    D_00CF0DF0 = 0;
    D_00CF0DE8 = (P_00CF0DE8 *)func_0065F871(D_00CF0DEE * 400, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x5a7);
    if (!D_00CF0DE8) {
        return 0;
    }
    func_00639045((S_005EF440_m4 *)(int)local_160c);
    for (local_188h = 0; local_188h < D_00CF0DEE; local_188h++) {
        D_00CF10B0[local_188h] = 0;
        local_184h = (S_0063E1EB_m184 *)((int)D_00CF0DE8 + local_188h * 400);
        local_184h->f00 = 0;
        local_184h->f04 = 0;
        local_184h->f08 = 0;
        local_184h->f0C = 0;
        local_184h->f10 = 0;
        local_184h->f14 = 0;
        local_184h->f21 = 0;
        local_184h->f16C = 0;
        local_184h->f18 = atoi((int)D_00CF1310 + local_188h * 0x288c + 768);
        if (local_184h->f18 > 0x1000) {
            local_184h->f18 = D_008FCC48[D_00CF0B18].f00;
        }
        arg0->f38 = (float)local_184h->f18 / 4096.0f * 30.4309f;
        local_20a = -(float)*(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 820) / 4096.0f;
        local_1Ca = -(float)*(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 822) / 4096.0f;
        local_18n = -(float)*(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 824) / 4096.0f;
        local_10l = -(float)*(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 826) / 4096.0f;
        local_Ck = -(float)*(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 828) / 4096.0f;
        local_8i = -(float)*(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 830) / 4096.0f;
        local_174g = -(float)*(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 832) / 4096.0f;
        local_170g = -(float)*(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 834) / 4096.0f;
        local_16Ch = -(float)*(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 836) / 4096.0f;
        local_180i = *(int *)&local_20a;
        local_17Ci = *(int *)&local_1Ca;
        local_178 = *(int *)&local_18n;
        func_0066C9EE((int)local_160c, (int)&local_180i, (int)&local_20a);
        local_180i = *(int *)&local_10l;
        local_17Ci = *(int *)&local_Ck;
        local_178 = *(int *)&local_8i;
        func_0066C9EE((int)local_160c, (int)&local_180i, (int)&local_10l);
        local_180i = *(int *)&local_174g;
        local_17Ci = *(int *)&local_170g;
        local_178 = *(int *)&local_16Ch;
        func_0066C9EE((int)local_160c, (int)&local_180i, (int)&local_174g);
        local_168e[2] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 810);
        local_168e[1] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 811);
        local_168e[0] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 812);
        local_168e[3] = 255;
        local_4i[2] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 813);
        local_4i[1] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 814);
        local_4i[0] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 815);
        local_4i[3] = 255;
        local_14o[2] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 816);
        local_14o[1] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 817);
        local_14o[0] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 818);
        local_14o[3] = 255;
        local_164e[2] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 807);
        local_164e[1] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 808);
        local_164e[0] = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + 809);
        local_164e[3] = 255;
        arg0->f30 = func_0069B0D3((int)&local_20a, (int)&local_10l, (int)&local_174g, *(int *)local_168e, *(int *)local_4i, *(int *)local_14o, *(int *)local_164e);
        D_00CF1240[local_188h] = (int)arg0->f30;
        if (D_00CF090C) {
            *(int *)D_00CF1240[local_188h] &= ~0x8;
        }
        local_184h->f22 = *(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 842);
        local_184h->f164 = *(s16 *)((char *)D_00CF1310 + local_188h * 10380 + 838);
        local_184h->f168 = 0;
        local_184h->f16C = 0;
        local_184h->f170 = 1;
        local_184h->f174 = 0;
        local_184h->f17C = (int *)func_0065F871(local_184h->f22 * 4, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x602);
        for (local_18Cn = 0; local_18Cn < local_184h->f22; local_18Cn++) {
            local_184h->f17C[local_18Cn] = (int)func_00638D1D(arg0, (S_00428FFC_mC *)((int)D_00CF1310 + local_188h * 0x288c + local_18Cn * 148 + 844));
            if (!local_184h->f17C[local_18Cn]) {
                sprintf((int)local_590d, (int)"Fail to load %s", (int)D_00CF1310 + local_188h * 0x288c + local_18Cn * 148 + 844);
                MessageBoxA(GetActiveWindow(), (int)local_590d, (int)"Error", 16);
                return 0;
            }
            *(int *)((char *)local_184h + local_18Cn * 4 + 36) = *(u8 *)((char *)D_00CF1310 + local_188h * 10380 + local_18Cn + 0x284c);
            func_00690B12((float)local_184h->f18 / 4096.0f * 30.4309f, (S_00428FFC_mC *)local_184h->f17C[local_18Cn]);
        }
        if (local_184h->f22 > 0) {
            _splitpath((int)D_00CF1310 + local_188h * 0x288c + 512, (int)&local_490f, (int)local_38Cg, (int)local_48Ci, (int)local_28Cm);
            local_184h->f20 = func_0063EDDA((int)local_48Ci);
            strcpy((char *)(int)local_120e, (char *)(int)&local_490f);
            strcat((char *)(int)local_120e, (char *)(int)local_38Cg);
            local_184h->f178 = func_00638EB8(30, (S_006908CE_m8 *)*local_184h->f17C, arg0, arg1, (int)D_00CF1310 + local_188h * 0x288c + 512, (int)local_120e);
            func_00638B1B(local_184h, 0);
            if (!local_184h->f178) {
                return 0;
            }
            local_184h->f178->f00 = 1;
            if (local_184h->f20 == 9) {
                func_0064CDB6((S_0064CDB6_8 *)D_008FD898, local_184h);
            } else {
                func_0064CDB6((S_0064CDB6_8 *)(local_184h->f20 * 20 + (int)D_008FD898), local_184h);
            }
        }
    }
    if (D_00CF0B18 == 428) {
        *D_00CF1278 &= ~0x1;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0063EDDA ff7 func_0063EDDA */
int func_0063EDDA(int arg0)
{
    if (D_008FBAD8) {
        if (!_strcmpi(arg0, (int)"AAAA")) {
            return 0;
        }
        if (!_strcmpi(arg0, (int)"ACGD")) {
            return 3;
        }
        if (!_strcmpi(arg0, (int)"AAGB")) {
            return 1;
        }
        if (!_strcmpi(arg0, (int)"ADDA")) {
            return 4;
        }
        if (!_strcmpi(arg0, (int)"ABDA")) {
            return 5;
        }
        if (!_strcmpi(arg0, (int)"ABJB")) {
            return 7;
        }
        if (!_strcmpi(arg0, (int)"AEBC")) {
            return 8;
        }
        if (!_strcmpi(arg0, (int)"AEHD")) {
            return 6;
        }
        if (!_strcmpi(arg0, (int)"AUFF")) {
            return 2;
        }
        if (!_strcmpi(arg0, (int)"CAHC")) {
            return 2;
        }
    } else {
        if (!_strcmpi(arg0, (int)"n_cloud")) {
            return 0;
        }
        if (!_strcmpi(arg0, (int)"ballet")) {
            return 3;
        }
        if (!_strcmpi(arg0, (int)"n_tifa")) {
            return 1;
        }
        if (!_strcmpi(arg0, (int)"red")) {
            return 4;
        }
        if (!_strcmpi(arg0, (int)"cid")) {
            return 5;
        }
        if (!_strcmpi(arg0, (int)"yufi")) {
            return 7;
        }
        if (!_strcmpi(arg0, (int)"ketcy")) {
            return 8;
        }
        if (!_strcmpi(arg0, (int)"vincent")) {
            return 6;
        }
        if (!_strcmpi(arg0, (int)"n_erith")) {
            return 2;
        }
        if (!_strcmpi(arg0, (int)"earithf")) {
            return 2;
        }
    }
    return 9;
}
