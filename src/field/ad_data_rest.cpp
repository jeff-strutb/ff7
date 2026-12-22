#include "game.h"

/* @draft 0x00620700 ff7 func_00620700 */
int func_00620700(void)
{
    if (!D_00CF0ABC) {
        D_00CF0ABC = func_0065F871(0xbb80, "C:\\FF7\\field\\src\\ad_data.cpp", 96);
    }
    if (!D_00CF0ABC) {
        return 0;
    }
    if (!D_00CF0AC0) {
        D_00CF0AC0 = func_0065F871(0xea60, "C:\\FF7\\field\\src\\ad_data.cpp", 100);
    }
    if (!D_00CF0AC0) {
        return 0;
    }
    if (!D_00CF0AC4) {
        D_00CF0AC4 = func_0065F871(0x1770, "C:\\FF7\\field\\src\\ad_data.cpp", 104);
    }
    if (!D_00CF0AC4) {
        return 0;
    }
    if (!D_00CF0AC8) {
        D_00CF0AC8 = func_0065F871(0xea60, "C:\\FF7\\field\\src\\ad_data.cpp", 108);
    }
    if (!D_00CF0AC8) {
        return 0;
    }
    D_00CF0ACC = 0;
    D_00CF0AD0 = 0;
    return 1;
}

/* @draft 0x006207DB ff7 func_006207DB */
void func_006207DB(void)
{
    if (D_00CF0ABC) {
        func_0065F610((int)D_00CF0ABC, "C:\\FF7\\field\\src\\ad_data.cpp", 123);
        D_00CF0ABC = 0;
    }
    if (D_00CF0AC0) {
        func_0065F610((int)D_00CF0AC0, "C:\\FF7\\field\\src\\ad_data.cpp", 128);
        D_00CF0AC0 = 0;
    }
    if (D_00CF0AC4) {
        func_0065F610((int)D_00CF0AC4, "C:\\FF7\\field\\src\\ad_data.cpp", 133);
        D_00CF0AC4 = 0;
    }
    if (D_00CF0AC8) {
        func_0065F610((int)D_00CF0AC8, "C:\\FF7\\field\\src\\ad_data.cpp", 139);
        D_00CF0AC8 = 0;
    }
}

/* @draft 0x0062088B ff7 func_0062088B */
void func_0062088B(void)
{
    int local_4i;

    D_00CF0B2C = 255;
    D_00CF0B30 = 0;
    if (D_00CF14EC) {
        for (local_4i = 0; local_4i < D_00CF14D8; local_4i++) {
            if (D_00CF14DC[local_4i].f1058 >= 15) {
                if (D_00CF0B2C > D_00CF14DC[local_4i].f1058) {
                    D_00CF0B2C = D_00CF14DC[local_4i].f1058;
                }
                if (D_00CF0B30 < D_00CF14DC[local_4i].f1058) {
                    D_00CF0B30 = D_00CF14DC[local_4i].f1058;
                }
            }
        }
    }
}

/* @draft 0x00620976 ff7 func_00620976 */
void func_00620976(void)
{
    int local_4i;

    if (!D_00CF0888) {
    } else {
        D_00CF0B34 = 255;
        D_00CF0B38 = 0;
        if (!D_00CF14EC && D_00CF1524) {
            for (local_4i = 1; local_4i < D_00CF150C; local_4i++) {
                if (D_00CF0B34 > *(u16 *)((char *)D_00CF1504 + local_4i * 4188 + 0x1056)) {
                    D_00CF0B34 = *(u16 *)((char *)D_00CF1504 + local_4i * 4188 + 0x1056);
                }
                if (D_00CF0B38 < *(u16 *)((char *)D_00CF1504 + local_4i * 4188 + 0x1056)) {
                    D_00CF0B38 = *(u16 *)((char *)D_00CF1504 + local_4i * 4188 + 0x1056);
                }
            }
        }
    }
}

/* @draft 0x00620A5F ff7 func_00620A5F */
int func_00620A5F(int arg0)
{
    if (!D_00CF0888) {
        return 0;
    }
    if (arg0 >= D_00CF0B34 && arg0 <= D_00CF0B38) {
        return 1;
    }
    return 0;
}

/* @draft 0x00620A90 ff7 func_00620A90 */
void func_00620A90(void)
{
    if (D_00CF0AA8) {
        func_0065F610((int)D_00CF0AA8, "C:\\FF7\\field\\src\\ad_data.cpp", 194);
        D_00CF0AA8 = 0;
    }
    if (D_00CF0AAC) {
        func_0065F610((int)D_00CF0AAC, "C:\\FF7\\field\\src\\ad_data.cpp", 199);
        D_00CF0AAC = 0;
    }
    if (D_00CF0AB0) {
        func_0065F610((int)D_00CF0AB0, "C:\\FF7\\field\\src\\ad_data.cpp", 204);
        D_00CF0AB0 = 0;
    }
    if (D_00CF0AB4) {
        func_0065F610((int)D_00CF0AB4, "C:\\FF7\\field\\src\\ad_data.cpp", 209);
        D_00CF0AB4 = 0;
    }
}

/* @draft 0x00620B43 ff7 func_00620B43 */
void func_00620B43(void)
{
    BuildFieldTiles();
}

/* @draft 0x00620B4D ff7 func_00620B4D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00620B4D(int arg0)
{
    strcpy(D_00CF0960, (char *)arg0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00620B7B ff7 func_00620B7B */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00620B7B(void)
{
    int local_84c[1];
    u8 local_80l[128];

    if (D_00CF0AE0) {
        func_0065F610((int)D_00CF0AE0, "C:\\FF7\\field\\src\\ad_data.cpp", 234);
        D_00CF0AE0 = 0;
    }
    strcpy((char *)(int)local_80l, D_00CF0960);
    strcat((char *)(int)local_80l, "maplist.dir");
    local_84c[0] = (int)func_00620480((char *)(int)local_80l, "rb");
    if (!local_84c[0]) {
        return 0;
    }
    D_00CF0AE0 = func_0065F871(0x9600, "C:\\FF7\\field\\src\\ad_data.cpp", 245);
    if (!D_00CF0AE0) {
        return 0;
    }
    D_00CF0B14 = 0;
    while (!(*(int *)((char *)local_84c[0] + 12) & 0x10)) {
        local_80l[0] = 0;
        fgets((int)local_80l, 127, local_84c[0]);
        if (strlen((char *)(int)local_80l) && *(s8 *)((char *)local_84c + strlen((char *)(int)local_80l) + 3) == 10) {
            *(u8 *)((char *)local_84c + strlen((char *)(int)local_80l) + 3) = 0;
        }
        strncpy((int)D_00CF0AE0 + D_00CF0B14 * 32, (int)local_80l, 32);
        D_00CF0B14++;
    }
    func_0062049E((S_00428FFC_mC *)local_84c[0]);
    if (!D_00CF0B14) {
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00620D26 ff7 func_00620D26 */
int func_00620D26(void)
{
    u16 *local_18;
    u32 local_14g;
    int unused_10o;
    S_00428FFC_mC *local_Cg;
    u16 *local_8g;
    int local_4i;

    if (D_00CF0AE0) {
        func_0065F610((int)D_00CF0AE0, "C:\\FF7\\field\\src\\ad_data.cpp", 300);
        D_00CF0AE0 = 0;
    }
    local_Cg = func_006750F2("MAPLIST", 1);
    if (local_Cg) {
        local_4i = func_00675A0A(local_Cg, 1);
        local_8g = (u16 *)func_0065F871(local_4i, "C:\\FF7\\field\\src\\ad_data.cpp", 308);
        local_18 = local_8g;
        if (!local_8g) {
            return 0;
        }
        func_00675A5E(local_Cg, 1, (int)local_8g, local_4i);
    } else {
        return 0;
    }
    D_00CF0AE0 = func_0065F871(0x9600, "C:\\FF7\\field\\src\\ad_data.cpp", 334);
    if (!D_00CF0AE0) {
        return 0;
    }
    D_00CF0B14 = *local_8g;
    if (!D_00CF0B14) {
        func_0065F610((int)local_8g, "C:\\FF7\\field\\src\\ad_data.cpp", 341);
        return 0;
    }
    local_8g++;
    for (local_14g = 0; local_14g < D_00CF0B14; local_14g++) {
        strncpy((int)D_00CF0AE0 + local_14g * 32, (int)local_8g, 32);
        local_8g += 16;
    }
    func_0065F610((int)local_18, "C:\\FF7\\field\\src\\ad_data.cpp", 355);
    return 1;
}

/* @draft 0x00620E94 ff7 func_00620E94 */
void func_00620E94(void)
{
    if (D_00CF0AE0) {
        func_0065F610((int)D_00CF0AE0, "C:\\FF7\\field\\src\\ad_data.cpp", 365);
        D_00CF0AE0 = 0;
    }
}

/* @draft 0x00620EC4 ff7 func_00620EC4 */
int func_00620EC4(u16 arg0, S_00620EC4_C *arg1)
{
    if (!D_00CF0AE0 || arg0 >= D_00CF0B14) {
        return 0;
    }
    strncpy((int)arg1, (int)D_00CF0AE0 + arg0 * 32, 32);
    arg1->f20 = 0;
    return 1;
}

/* @draft 0x00620F15 ff7 func_00620F15 */
int func_00620F15(int arg0)
{
    D_00CF0AF8 = func_0063083A(3);
    return 1;
}

/* @draft 0x00620F2E ff7 func_00620F2E */
int func_00620F2E(int arg0)
{
    S_00428FFC_mC *local_8a;
    int local_4i;

    local_8a = func_00620480((char *)arg0, "rb");
    if (!local_8a) {
        return 0;
    }
    if (D_00CF0B00) {
        func_0065F610((int)D_00CF0B00, "C:\\FF7\\field\\src\\ad_data.cpp", 433);
        D_00CF0B00 = 0;
    }
    local_4i = func_006204EF(local_8a);
    D_00CF0B00 = func_0065F871(local_4i + 2, "C:\\FF7\\field\\src\\ad_data.cpp", 439);
    if (!D_00CF0B00) {
        return 0;
    }
    func_006205DE(local_8a, (int)D_00CF0B00, local_4i);
    *(u8 *)((char *)D_00CF0B00 + local_4i) = 0;
    func_0062049E(local_8a);
    return 1;
}

/* @draft 0x00620FF3 ff7 func_00620FF3 */
int func_00620FF3(int arg0)
{
    u16 local_8a;
    u16 local_4i;

    D_00CF0AEC = (P_00CF0B08 *)func_0063083A(1);
    D_00CF0B08 = D_00CF0AEC;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00CF0A9A[local_4i] = *(int *)((char *)D_00CF0B08 + local_4i * 4 + 20);
        for (local_8a = 0; local_8a < 3; local_8a++) {
            *(s16 *)((char *)D_00CF0A88 + local_4i * 6 + local_8a * 2) = *(s16 *)((char *)D_00CF0B08 + local_4i * 6 + local_8a * 2);
        }
    }
    *(Block30 *)D_00CF0A60 = *(Block30 *)D_00CF0A88;
    func_006614DC(D_00CF0B08->f24);
    return 1;
}

/* @draft 0x006210F2 ff7 func_006210F2 */
int func_006210F2(int arg0)
{
    D_00CF0AF4 = func_0063083A(6);
    D_00CF0B0C = (s16 *)D_00CF0AF4;
    return 1;
}

/* @draft 0x00621115 ff7 func_00621115 */
int func_00621115(int arg0)
{
    D_00CF0AE8 = func_0063083A(5);
    func_006207DB();
    return 1;
}

/* @draft 0x00621133 ff7 func_00621133 */
int func_00621133(int arg0)
{
    D_00CF0AF0 = func_0063083A(7);
    D_00CF0B04 = (P_00CF0B04 *)D_00CF0AF0;
    return 1;
}

/* @draft 0x00621156 ff7 func_00621156 */
int func_00621156(int arg0)
{
    D_00CF0AE4 = (u16 *)func_0063083A(4);
    return 1;
}

/* @draft 0x0062116F ff7 func_0062116F */
void func_0062116F(void)
{
    func_00630860();
    func_0063CC72();
}

/* @draft 0x0062117E ff7 func_0062117E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0062117E(void)
{
    int local_2BCg[64];
    int local_1BCi;
    int local_1B8c;
    int local_1B4d;
    int local_1B0b;
    int local_1ACf;
    int local_1A8o;
    int local_1A4a[32];
    int local_124e[65];
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_1ACf = (int)".mim";
    local_1B8c = (int)".map";
    local_1BCi = (int)".id";
    local_10o = (int)".ca";
    local_1B4d = (int)".ate";
    local_1B0b = (int)".bsx";
    local_4i = (int)".sta";
    local_20c = (int)".inf";
    local_Ck = (int)".enc";
    local_18a = (int)".fcr";
    local_1A8o = (int)".fda";
    local_8i = (int)D_008FC198;
    local_14n = (int)".fpl";
    local_1Cc = (int)".fcc";
    if (!func_00620EC4(D_00CF0B18, (S_00620EC4_C *)(int)local_1A4a)) {
        return 0;
    }
    D_00CF0ADC = 0;
    strcpy((char *)(int)local_124e, D_00CF0960);
    strcat((char *)(int)local_124e, (char *)(int)local_1A4a);
    strcat((char *)(int)local_124e, (char *)local_8i);
    strcat((char *)(int)local_124e, (char *)(int)local_1A4a);
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_1A8o);
    D_00CF1474 = 1;
    if (!D_008FBAD8) {
        strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
        strcat((char *)(int)local_2BCg, (char *)local_1ACf);
        if (!func_00620F15((int)local_2BCg)) {
            return 0;
        }
    } else {
        strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
        strcat((char *)(int)local_2BCg, (char *)local_14n);
        if (!func_00620F15((int)local_2BCg)) {
            return 0;
        }
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_1B8c);
    if (!func_00621115((int)local_2BCg)) {
        return 0;
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_20c);
    if (!func_00621133((int)local_2BCg)) {
        return 0;
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_10o);
    if (!func_00620FF3((int)local_2BCg)) {
        return 0;
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_Ck);
    if (!func_006210F2((int)local_2BCg)) {
        return 0;
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_1BCi);
    if (!func_00621156((int)local_2BCg)) {
        return 0;
    }
    if (!D_008FBAD8) {
        strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
        strcat((char *)(int)local_2BCg, (char *)local_18a);
        if (!func_0063D022((int)local_2BCg)) {
            return 0;
        }
    } else {
        strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
        strcat((char *)(int)local_2BCg, (char *)local_1Cc);
        if (!func_0063D693((int)local_2BCg)) {
            return 0;
        }
    }
    D_00CF0ADC = 1;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006217A5 ff7 func_006217A5 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_006217A5(void)
{
    int local_2BCg[64];
    int local_1BCi;
    int local_1B8c;
    int local_1B4d;
    int local_1B0b;
    int local_1ACf;
    int local_1A8o;
    int local_1A4a[32];
    int local_124e[65];
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_1ACf = (int)".mim";
    local_1B8c = (int)".map";
    local_1BCi = (int)".id";
    local_10o = (int)".ca";
    local_1B4d = (int)".ate";
    local_1B0b = (int)".bsx";
    local_4i = (int)".sta";
    local_20c = (int)".inf";
    local_Ck = (int)".enc";
    local_18a = (int)".fcr";
    local_1A8o = (int)".fda";
    local_8i = (int)D_008FC1FC;
    local_14n = (int)".fpl";
    local_1Cc = (int)".fcc";
    if (!func_00620EC4(D_00CF0B18, (S_00620EC4_C *)(int)local_1A4a)) {
        return 0;
    }
    D_00CF0ADC = 0;
    strcpy((char *)(int)local_124e, D_00CF0960);
    strcat((char *)(int)local_124e, (char *)(int)local_1A4a);
    strcat((char *)(int)local_124e, (char *)local_8i);
    strcat((char *)(int)local_124e, (char *)(int)local_1A4a);
    D_00CF1474 = 0;
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_1ACf);
    if (!func_00620F15((int)local_2BCg)) {
        return 0;
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_1B8c);
    if (!func_00621115((int)local_2BCg)) {
        return 0;
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_20c);
    if (!func_00621133((int)local_2BCg)) {
        return 0;
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_10o);
    if (!func_00620FF3((int)local_2BCg)) {
        return 0;
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_Ck);
    if (!func_006210F2((int)local_2BCg)) {
        return 0;
    }
    strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
    strcat((char *)(int)local_2BCg, (char *)local_1BCi);
    if (!func_00621156((int)local_2BCg)) {
        return 0;
    }
    if (!D_008FBAD8) {
        strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
        strcat((char *)(int)local_2BCg, (char *)local_18a);
        if (!func_0063D022((int)local_2BCg)) {
            return 0;
        }
    } else {
        strcpy((char *)(int)local_2BCg, (char *)(int)local_124e);
        strcat((char *)(int)local_2BCg, (char *)local_1Cc);
        if (!func_0063D693((int)local_2BCg)) {
            return 0;
        }
    }
    D_00CF0ADC = 1;
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00621CEE ff7 func_00621CEE */
void func_00621CEE(int arg0)
{
    u16 local_8a;
    int local_4i;

    local_4i = 0;
    if (!D_00CF0AE0 || !arg0) {
        D_00CF0B18 = 0;
    } else {
        for (local_8a = 0; local_8a < D_00CF0B14 && !local_4i; local_8a++) {
            if (!strncmp((int)D_00CF0AE0 + local_8a * 32, arg0, 32)) {
                local_4i = 1;
                D_00CF0B18 = local_8a;
            }
        }
    }
}

/* @draft 0x00621D7E ff7 func_00621D7E */
void func_00621D7E(S_00621D7E_8 *arg0, S_00621D7E_C *arg1, S_00621D7E_10 *arg2, S_0062338D_8 *arg3)
{
    u16 local_30k;
    S_00621D7E_m2C *local_2Ck;
    u16 local_28i;
    S_00621D7E_m24 *local_24g;
    s16 local_20d;
    S_00621D7E_m1C *local_1Ch;
    S_00621D7E_m18 *local_18c;
    s16 local_14p;
    u16 local_10a;
    int *local_Cj;
    s16 local_8h;
    s16 *local_4i;

    local_10a = 0;
    local_28i = 0;
    local_14p = 0;
    local_30k = 0;
    local_8h = 0;
    local_20d = 0;
    D_00CF0ACC = 0;
    D_00CF0A84 = 0;
    D_00CF0AD0 = 0;
    D_00CF0A80 = 0;
    D_00CF0AB8 = 0;
    local_Cj = (int *)D_00CF0AE8;
    local_1Ch = (S_00621D7E_m1C *)((int)D_00CF0AE8 + *local_Cj);
    local_Cj = (int *)((int)D_00CF0AE8 + 4);
    local_4i = (s16 *)((int)D_00CF0AE8 + *local_Cj);
    local_Cj = (int *)((int)D_00CF0AE8 + 8);
    local_18c = (S_00621D7E_m18 *)((int)D_00CF0AE8 + *local_Cj);
    local_Cj = (int *)((int)D_00CF0AE8 + 12);
    local_2Ck = (S_00621D7E_m2C *)((int)D_00CF0AE8 + *local_Cj);
    local_24g = (S_00621D7E_m24 *)((int)D_00CF0AE8 + 16);
    while (1) {
        if (local_24g->f00 == 0x7fff) {
            *(int *)&local_24g += 2;
            break;
        }
        if (local_24g->f00 == 0x7ffe) {
            func_0062338D(arg3, D_00CF0AB8, local_20d, D_00CF0ACC - local_20d, 0, 1, *local_4i, 0);
            local_4i++;
            D_00CF0AB8++;
            local_20d = 0;
        } else {
            local_8h = local_24g->f04;
            if (local_8h) {
                local_20d += local_8h;
            }
            while (local_8h) {
                arg0[local_10a].f04 = 128;
                arg0[local_10a].f05 = 128;
                arg0[local_10a].f06 = 128;
                arg0[local_10a].f08 = local_1Ch->f00;
                arg0[local_10a].f0A = local_1Ch->f02;
                arg0[local_10a].f0C = local_1Ch->f04;
                arg0[local_10a].f0D = local_1Ch->f05;
                arg0[local_10a].f0E = local_1Ch->f06;
                local_1Ch++;
                local_10a++;
                local_28i++;
                local_8h--;
                D_00CF0ACC++;
            }
        }
        *(int *)&local_24g += 6;
    }
    D_00CF0A84 = D_00CF0ACC;
    D_00CF0A80 = D_00CF0A84;
    while (1) {
        if (local_24g->f00 == 0x7fff) {
            *(int *)&local_24g += 2;
            break;
        }
        local_8h = local_24g->f04;
        while (local_8h) {
            func_0062338D(arg3, D_00CF0AB8, 1, local_10a, 0, 1, local_18c->f08, 0);
            D_00CF0AB8++;
            D_00CF0A80++;
            arg0[local_10a].f04 = local_18c->f0A & 0xff;
            arg0[local_10a].f05 = (local_18c->f0A & 0xff00) >> 8;
            arg0[local_10a].f06 = 128;
            arg0[local_10a].f08 = local_18c->f00;
            arg0[local_10a].f0A = local_18c->f02;
            arg0[local_10a].f0C = local_18c->f04;
            arg0[local_10a].f0D = local_18c->f05;
            arg0[local_10a].f0E = local_18c->f06;
            arg1[local_28i].f00 = local_18c->f0C;
            arg1[local_28i].f01 = local_18c->f0D;
            *(int *)&local_18c += 14;
            local_10a++;
            local_28i++;
            local_8h--;
            D_00CF0ACC++;
        }
        *(int *)&local_24g += 6;
    }
    local_20d = 0;
    D_00CF0B20 = D_00CF0AB8;
    while (1) {
        if (local_24g->f00 == 0x7fff) {
            *(int *)&local_24g += 2;
            break;
        }
        if (local_24g->f00 == 0x7ffe) {
            func_0062338D(arg3, D_00CF0AB8, local_20d, D_00CF0AD0 - local_20d, 0, 1, *local_4i, 0);
            local_4i++;
            D_00CF0AB8++;
            local_20d = 0;
        } else {
            local_24g->f02 = D_00CF0AD0;
            local_8h = local_24g->f04;
            if (local_8h) {
                local_20d += local_8h;
            }
            while (local_8h) {
                arg2[local_30k].f04 = 128;
                arg2[local_30k].f05 = 128;
                arg2[local_30k].f06 = 128;
                arg2[local_30k].f08 = local_2Ck->f00;
                arg2[local_30k].f0A = local_2Ck->f02;
                arg2[local_30k].f0C = local_2Ck->f04;
                arg2[local_30k].f0D = local_2Ck->f05;
                arg2[local_30k].f10 = 32;
                arg2[local_30k].f12 = 32;
                arg2[local_30k].f0E = local_2Ck->f06;
                arg1[local_28i].f00 = local_2Ck->f08;
                arg1[local_28i].f01 = local_2Ck->f09;
                *(int *)&local_2Ck += 10;
                local_30k++;
                local_28i++;
                local_8h--;
                D_00CF0AD0++;
            }
        }
        *(int *)&local_24g += 6;
    }
    D_00CF0AD4 = D_00CF0AD0;
    while (1) {
        if (local_24g->f00 == 0x7fff) {
            *(int *)&local_24g += 2;
            break;
        }
        if (local_24g->f00 == 0x7ffe) {
            func_0062338D(arg3, D_00CF0AB8, local_20d, D_00CF0AD0 - local_20d, 0, 1, *local_4i, 0);
            local_4i++;
            D_00CF0AB8++;
            local_20d = 0;
        } else {
            local_24g->f02 = D_00CF0AD0;
            local_8h = local_24g->f04;
            if (local_8h) {
                local_20d += local_8h;
            }
            while (local_8h) {
                arg2[local_30k].f04 = 128;
                arg2[local_30k].f05 = 128;
                arg2[local_30k].f06 = 128;
                arg2[local_30k].f08 = local_2Ck->f00;
                arg2[local_30k].f0A = local_2Ck->f02;
                arg2[local_30k].f0C = local_2Ck->f04;
                arg2[local_30k].f0D = local_2Ck->f05;
                arg2[local_30k].f10 = 32;
                arg2[local_30k].f12 = 32;
                arg2[local_30k].f0E = local_2Ck->f06;
                arg1[local_28i].f00 = local_2Ck->f08;
                arg1[local_28i].f01 = local_2Ck->f09;
                *(int *)&local_2Ck += 10;
                local_30k++;
                local_28i++;
                local_8h--;
                D_00CF0AD0++;
            }
        }
        *(int *)&local_24g += 6;
    }
}

/* @draft 0x0062267B ff7 func_0062267B */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0062267B(void)
{
    u16 local_8Cj;
    S_00428FFC_mC *local_88c;
    int local_84o;
    int local_80l[32];

    local_84o = 1;
    local_88c = func_00620480("sprite.tst", D_008FC210);
    if (!local_88c) {
        return 0;
    }
    func_00620623(local_88c, "BG Sprites\n", 11);
    for (local_8Cj = 0; local_8Cj < D_00CF0ACC; local_8Cj++) {
        if ((*(u8 *)((char *)D_00CF0ABC + local_8Cj * 16 + 4) != 128 || *(u8 *)((char *)D_00CF0ABC + local_8Cj * 16 + 5) != 128) && local_84o) {
            func_00620623(local_88c, "Cover data\n", 11);
            local_84o = 0;
        }
        sprintf((int)local_80l, (int)D_008FC238, local_8Cj, *(s16 *)((char *)D_00CF0ABC + local_8Cj * 16 + 8), *(s16 *)((char *)D_00CF0ABC + local_8Cj * 16 + 10), *(u8 *)((char *)D_00CF0ABC + local_8Cj * 16 + 12), *(u8 *)((char *)D_00CF0ABC + local_8Cj * 16 + 13), *(u16 *)((char *)D_00CF0ABC + local_8Cj * 16 + 14), *(u8 *)((char *)D_00CF0ABC + local_8Cj * 16 + 4) + *(u8 *)((char *)D_00CF0ABC + local_8Cj * 16 + 5) * 256);
        func_00620623(local_88c, (char *)(int)local_80l, strlen((char *)(int)local_80l));
    }
    for (local_8Cj = 0; local_8Cj < D_00CF0AD0; local_8Cj++) {
        sprintf((int)local_80l, (int)D_008FC264, local_8Cj, *(s16 *)((char *)D_00CF0AC0 + local_8Cj * 20 + 8), *(s16 *)((char *)D_00CF0AC0 + local_8Cj * 20 + 10), *(u8 *)((char *)D_00CF0AC0 + local_8Cj * 20 + 12), *(u8 *)((char *)D_00CF0AC0 + local_8Cj * 20 + 13), *(u16 *)((char *)D_00CF0AC0 + local_8Cj * 20 + 14), *(u8 *)((char *)D_00CF0AC0 + local_8Cj * 20 + 4) + *(u8 *)((char *)D_00CF0AC0 + local_8Cj * 20 + 5) * 256);
        func_00620623(local_88c, (char *)(int)local_80l, strlen((char *)(int)local_80l));
    }
    func_0062049E(local_88c);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006229DA ff7 func_006229DA */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_006229DA(void)
{
    u16 local_1ECg;
    S_00428FFC_mC *local_1E8o;
    int local_1E4l;
    int local_1E0h[120];

    local_1E4l = 1;
    local_1E8o = func_00620480("bk.tst", D_008FC290);
    if (!local_1E8o) {
        return 0;
    }
    func_00620623(local_1E8o, "Background Data\n", 11);
    for (local_1ECg = 0; local_1ECg < D_00CF150C; local_1ECg++) {
        sprintf((int)local_1E0h, (int)"# %d: page %d ,u %5f, v%5f, pal%d, x%d, y%d Depth%d texture%d z%5f\n", local_1ECg, *(u16 *)((char *)D_00CF1504 + local_1ECg * 4188 + 0x105a), *(float *)((char *)D_00CF1504 + local_1ECg * 4188 + 16), *(float *)((char *)D_00CF1504 + local_1ECg * 4188 + 20), *(u16 *)((char *)D_00CF1504 + local_1ECg * 4188 + 48), *(s16 *)((char *)D_00CF1504 + local_1ECg * 4188), *(s16 *)((char *)D_00CF1504 + local_1ECg * 4188 + 2), *(u16 *)((char *)D_00CF1504 + local_1ECg * 4188 + 50), *(u16 *)((char *)D_00CF1504 + local_1ECg * 4188 + 0x1056), *(float *)((char *)D_00CF1504 + local_1ECg * 4188 + 4));
        func_00620623(local_1E8o, (char *)(int)local_1E0h, strlen((char *)(int)local_1E0h));
    }
    func_0062049E(local_1E8o);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00622BED ff7 func_00622BED */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00622BED(void)
{
    u16 local_1F0;
    u16 local_1ECb;
    S_00428FFC_mC *local_1E8m;
    int local_1E4i;
    int local_1E0h[120];

    local_1E4i = 1;
    local_1E8m = func_00620480("cover.tst", D_008FC2F4);
    if (!local_1E8m) {
        return 0;
    }
    func_00620623(local_1E8m, "Cover Data\n", 11);
    for (local_1ECb = 0; local_1ECb < D_00CF14AC; local_1ECb++) {
        if (*(int *)((char *)D_00CF14B0 + local_1ECb * 4188 + 0x103c)) {
            local_1F0 = *(s16 *)((char *)D_00CF14B0 + local_1ECb * 4188 + 0x1058);
        } else {
            local_1F0 = *(s16 *)((char *)D_00CF14B0 + local_1ECb * 4188 + 0x1056);
        }
        sprintf((int)local_1E0h, (int)"# %d: page %d ,mode %d,u %5f, v%5f, pal%d, x%d, y%d Depth%d texture%d z%5f\n", local_1ECb, *(u16 *)((char *)D_00CF14B0 + local_1ECb * 4188 + 0x105a), *(u16 *)((char *)D_00CF14B0 + local_1ECb * 4188 + 0x1054), *(float *)((char *)D_00CF14B0 + local_1ECb * 4188 + 16), *(float *)((char *)D_00CF14B0 + local_1ECb * 4188 + 20), *(u16 *)((char *)D_00CF14B0 + local_1ECb * 4188 + 48), *(s16 *)((char *)D_00CF14B0 + local_1ECb * 4188), *(s16 *)((char *)D_00CF14B0 + local_1ECb * 4188 + 2), *(u16 *)((char *)D_00CF14B0 + local_1ECb * 4188 + 50), local_1F0, *(float *)((char *)D_00CF14B0 + local_1ECb * 4188 + 4));
        func_00620623(local_1E8m, (char *)(int)local_1E0h, strlen((char *)(int)local_1E0h));
    }
    func_0062049E(local_1E8m);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00622E7D ff7 func_00622E7D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00622E7D(void)
{
    u16 local_1F0;
    u16 local_1ECb;
    S_00428FFC_mC *local_1E8m;
    int local_1E4i;
    int local_1E0h[120];

    local_1E4i = 1;
    if (!D_00CF14EC) {
        return 0;
    }
    local_1E8m = func_00620480("lower.tst", D_008FC35C);
    if (!local_1E8m) {
        return 0;
    }
    func_00620623(local_1E8m, "Lower Plain Data\n", 11);
    for (local_1ECb = 0; local_1ECb < D_00CF14D8; local_1ECb++) {
        if (D_00CF14DC[local_1ECb].f103C) {
            local_1F0 = D_00CF14DC[local_1ECb].f1058;
        } else {
            local_1F0 = D_00CF14DC[local_1ECb].f1056;
        }
        sprintf((int)local_1E0h, (int)"# %d: page %d,mode %d,u %d, v %d, pal%d, x%d, y%d Depth%d texture%d z%5f\n", local_1ECb, D_00CF14DC[local_1ECb].f105A, D_00CF14DC[local_1ECb].f1054, D_00CF14DC[local_1ECb].f18, D_00CF14DC[local_1ECb].f1A, D_00CF14DC[local_1ECb].f30, D_00CF14DC[local_1ECb].f00, D_00CF14DC[local_1ECb].f02, D_00CF14DC[local_1ECb].f32, local_1F0, D_00CF14DC[local_1ECb].f04);
        func_00620623(local_1E8m, (char *)(int)local_1E0h, strlen((char *)(int)local_1E0h));
    }
    func_0062049E(local_1E8m);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00623116 ff7 func_00623116 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00623116(void)
{
    u16 local_1F0;
    u16 local_1ECb;
    S_00428FFC_mC *local_1E8m;
    int local_1E4i;
    int local_1E0h[120];

    local_1E4i = 1;
    if (!D_00CF1554) {
        return 0;
    }
    local_1E8m = func_00620480("upper.tst", D_008FC3CC);
    if (!local_1E8m) {
        return 0;
    }
    func_00620623(local_1E8m, "Upper Plain Data\n", 11);
    for (local_1ECb = 0; local_1ECb < D_00CF1540; local_1ECb++) {
        if (D_00CF1544[local_1ECb].f103C) {
            local_1F0 = D_00CF1544[local_1ECb].f1058;
        } else {
            local_1F0 = D_00CF1544[local_1ECb].f1056;
        }
        sprintf((int)local_1E0h, (int)"# %d: page %d,u %d, v%d, pal%d, x%d, y%d Depth%d texture%d z%5f\n", local_1ECb, D_00CF1544[local_1ECb].f105A, D_00CF1544[local_1ECb].f18, D_00CF1544[local_1ECb].f1A, D_00CF1544[local_1ECb].f30, D_00CF1544[local_1ECb].f00, D_00CF1544[local_1ECb].f02, D_00CF1544[local_1ECb].f32, local_1F0, D_00CF1544[local_1ECb].f04);
        func_00620623(local_1E8m, (char *)(int)local_1E0h, strlen((char *)(int)local_1E0h));
    }
    func_0062049E(local_1E8m);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0062338D ff7 func_0062338D */
int func_0062338D(S_0062338D_8 *arg0, u16 arg1, s16 arg2, s16 arg3, int arg4, int arg5, s16 arg6, int arg7)
{
    if (arg1 >= 0x9c4) {
        return 0;
    }
    if (!arg0) {
        return 0;
    }
    arg0[arg1].f08 = arg4;
    arg0[arg1].f0C = arg5;
    arg0[arg1].f02 = arg2;
    arg0[arg1].f04 = arg3;
    arg0[arg1].f00 = arg6;
    arg0[arg1].f10 = arg7;
    return 1;
}

/* WHAT IT DOES: Paints the first tile layer of a field into one picture at double size.
 * HOW: Takes each small tile's place, palette and texture, finds its square in one of the two source sheets, and
 *      writes every pixel's palette colour as a block of two by two into the surface D_00CF14FC. Nothing is known to call it.
 * Entry: where the number of the last texture group goes, the two source sheets. Exit: 1, or 0 when there is no surface or no
 *      palette; D_00CF1500 to D_00CF1524 describe the picture. */
/* @implements 0x00623443 ff7 func_00623443 */
int func_00623443(s16 *arg0, u8 *arg1, u8 *arg2)
{
    int local_74i;
    u16 local_70j;
    u32 local_6C;
    u16 local_68g;
    int unused_64b;
    s16 local_60h;
    u16 local_5Ch;
    u16 local_58e;
    int unused_54p[4];
    u16 local_44c;
    s16 local_40;
    s16 local_3Ch;
    s16 local_38d;
    s16 local_34b;
    int local_30c;
    s16 local_2Cf;
    S_005F42BB_m4 *local_28p;
    s16 local_24a;
    int local_20a;
    int local_1Ca;
    int unused_18j;
    int local_14o;
    u16 local_10l;
    int *local_Ck;
    u16 local_8i;
    u16 local_4i;

    local_28p = 0;
    local_Ck = 0;
    local_4i = 0;
    local_30c = 0;
    local_8i = D_00CF0B04->f10 - D_00CF0B04->f0C;
    local_70j = D_00CF0B04->f12 - D_00CF0B04->f0E;
    D_00CF14FC = func_00642466(local_8i * 2, local_70j * 2);
    if (!D_00CF14FC) {
        return 0;
    }
    D_00CF1508 = local_8i * 2;
    D_00CF150A = local_70j * 2;
    D_00CF1500 = D_00CF0B04->f0C;
    D_00CF1502 = D_00CF0B04->f0E;
    D_00CF1520 = local_2Cf;
    D_00CF1522 = D_00CF16FC;
    local_28p = D_00CF14FC;
    local_6C = D_00CF1508 * 2;
    local_Ck = (int *)D_00CF14FC;
    local_4i = 0;
    for (local_68g = 0; local_68g < D_00CF0A84; local_68g++) {
        local_38d = *(s16 *)((char *)D_00CF0ABC + local_68g * 16 + 8) - D_00CF1500;
        local_40 = *(s16 *)((char *)D_00CF0ABC + local_68g * 16 + 10) - D_00CF1502;
        func_006499DA(*(s16 *)((char *)D_00CF0ABC + local_68g * 16 + 14), (s16 *)&D_00CF16FC);
        D_00CF1522 = D_00CF16FC;
        if (local_68g >= *(u16 *)((char *)D_00CF0AC8 + local_4i * 24 + 4) + *(u16 *)((char *)D_00CF0AC8 + local_4i * 24 + 2)) {
            local_4i++;
        }
        func_0064996A(*(s16 *)((char *)D_00CF0AC8 + local_4i * 24), (int *)(int)&local_14o, (s16 *)(int)&local_34b, (s16 *)(int)&local_3Ch, (int *)(int)&local_74i);
        if (local_3Ch == 256) {
            local_34b = (local_34b - D_00CF0BFC) * 2 + (-0x800);
            local_30c = 1;
            local_60h = local_3Ch - D_00CF0BFE;
        } else {
            local_30c = 0;
            local_34b = (local_34b - D_00CF0BCC) * 2;
            local_60h = local_3Ch - D_00CF0BCE;
        }
        SetRect((int)&local_24a, local_34b + *(u8 *)((char *)D_00CF0ABC + local_68g * 16 + 12), local_60h + *(u8 *)((char *)D_00CF0ABC + local_68g * 16 + 13), local_34b + *(u8 *)((char *)D_00CF0ABC + local_68g * 16 + 12) + 16, local_60h + *(u8 *)((char *)D_00CF0ABC + local_68g * 16 + 13) + 16);
        if (!D_00CF16F4) {
            return 0;
        }
        for (local_44c = local_40; local_44c < local_40 + 16; local_44c++) {
            if (!local_30c) {
                local_5Ch = local_38d;
                for (local_58e = local_24a; local_5Ch < local_38d + 16 && local_58e < local_1Ca; local_5Ch++, local_58e++) {
                    local_10l = D_00CF16F4[D_00CF16FC * D_00CF16FA + arg1[(local_20a + local_44c - local_40) * D_00CF0BD0 + local_58e]].f00;
                    local_Ck[(local_44c * (local_6C >> 2) * 2 + local_5Ch)] = local_10l << 16 | local_10l;
                    local_Ck[(local_44c * (local_6C >> 2) * 2 + (local_6C >> 2) + local_5Ch)] = local_10l << 16 | local_10l;
                }
            } else {
                local_5Ch = local_38d;
                for (local_58e = local_24a; local_5Ch < local_38d + 16 && local_58e < local_1Ca; local_5Ch++, local_58e++) {
                    local_10l = D_00CF16F4[D_00CF16FC * D_00CF16FA + arg2[(local_20a + local_44c - local_40) * D_00CF0C00 + local_58e]].f00;
                    local_Ck[(local_44c * (local_6C >> 2) * 2 + local_5Ch)] = local_10l << 16 | local_10l;
                    local_Ck[(local_44c * (local_6C >> 2) * 2 + (local_6C >> 2) + local_5Ch)] = local_10l << 16 | local_10l;
                }
            }
        }
    }
    D_00CF1524 = 1;
    *arg0 = local_4i;
    return 1;
}

/* @draft 0x00623A2A ff7 func_00623A2A */
void func_00623A2A(int *arg0, int arg1, P_00CF14DC *arg2, int arg3)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    if (D_00CF1470 == 1) {
        for (local_8 = 0; local_8 < arg3 + 2; local_8++) {
            for (local_Cb = 0; local_Cb < arg1; local_Cb++) {
                if (arg2[local_Cb].f30 == local_8) {
                    arg0[local_4i] = local_Cb;
                    local_4i++;
                }
            }
        }
    } else {
        for (local_Cb = 0; local_Cb < arg1; local_Cb++) {
            arg0[local_Cb] = local_Cb;
        }
    }
}

/* @draft 0x00623ADA ff7 func_00623ADA */
u8 func_00623ADA(u8 arg0, int arg1)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < D_00CF1730[arg1].f404; local_4i++) {
        if (arg0 == *(int *)((char *)D_00CF1730 + arg1 * 1036 + local_4i * 4 + 4)) {
            return 0;
        }
    }
    if (!arg0 && D_00CF1730[arg1].f00 != 256) {
        return D_00CF1730[arg1].f00;
    }
    return arg0;
}

/* @draft 0x00623B7F ff7 func_00623B7F */
float func_00623B7F(S_00663133_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_B4c[2];
    float local_ACc;
    int unused_A8k;
    int local_A4o[2];
    int local_9Ce[16];
    int local_5Cg[3];
    int local_50b[12];
    float local_20p;
    float local_1Cd;
    float local_18o;
    int local_14;
    int local_10m[4];

    if (arg1 < 1) {
        return 0.0001f;
    }
    if ((float)arg1 <= D_00CB3928 / 4.0f) {
        return (float)arg1 / 1000.0f;
    }
    if (arg1 >= 0xfff) {
        return 0.9999f;
    }
    func_00662C2F(arg2, arg3, arg1, arg0, (S_00662C2F_18 *)(int)local_5Cg, (S_00662C2F_1C *)(int)local_A4o);
    func_00660F25(arg0, (S_00660F25_C *)(int)local_50b);
    local_20p = (float)arg0->f12;
    local_1Cd = (float)arg0->f16;
    local_18o = (float)arg0->f1A;
    local_14 = 0x3f800000;
    func_0067B960((S_0067B960_8 *)(int)local_50b, (S_0067CD44_C *)(int)local_9Ce);
    func_0067C690((S_0067B8F1_C *)(int)local_9Ce, (int)local_5Cg, (S_0067B097_8 *)(int)local_10m, (S_0067B097_C *)(int)local_B4c);
    if (local_ACc < 0.0f || local_ACc > 1.0f) {
        local_ACc = (float)arg1 / 4096.0f;
    }
    return local_ACc;
}

/* @draft 0x00629FE0 ff7 func_00629FE0 */
void func_00629FE0(void)
{
    int unused_Cj;
    u16 local_8;
    S_00428FFC_mC *local_4i;

    local_4i = func_00620480("tst.tst", "wb");
    for (local_8 = 176; local_8 < 192; local_8++) {
        func_00620623(local_4i, (char *)(D_00CF135C->f04 + local_8 * 256), 16);
    }
    func_0062049E(local_4i);
}

/* WHAT IT DOES: Writes the built background of the current field to the file NAME\NAME.fda.
 * HOW: Writes the palette marks, then for each of the four layers a head and every tile's record, with depths and
 *      texture corners as whole numbers (times ten million), and last the texture pages that are in use. Nothing is
 *      known to call it.
 * Entry: nothing. Exit: 1, or 0 when D_00CF1474 is set, the field has no name or the file cannot be opened. */
/* @implements 0x0062A057 ff7 func_0062A057 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0062A057(void)
{
    int local_B8p[32];
    int local_38e;
    int unused_34o;
    int local_30c;
    S_00428FFC_mC *local_2Cd;
    int local_28o[9];
    s16 local_4i;

    local_4i = 0;
    if (D_00CF1474) {
        return 0;
    }
    if (!func_00620EC4(D_00CF0B18, (S_00620EC4_C *)(int)local_28o)) {
        return 0;
    }
    strcpy((char *)(int)local_B8p, D_00CF0960);
    strcat((char *)(int)local_B8p, (char *)(int)local_28o);
    strcat((char *)(int)local_B8p, "\\");
    strcat((char *)(int)local_B8p, (char *)(int)local_28o);
    strcat((char *)(int)local_B8p, ".fda");
    local_2Cd = func_00620480((char *)(int)local_B8p, "wb");
    if (!local_2Cd) {
        return 0;
    }
    func_00620693(local_2Cd, 0);
    func_00620693(local_2Cd, D_00CF1470);
    func_0062065D(local_2Cd, D_00CF1524);
    func_00620623(local_2Cd, "PALETTE", 7);
    for (local_30c = 0; local_30c < 20; local_30c++) {
        func_0062065D(local_2Cd, D_00CF1700[local_30c]);
    }
    func_00620693(local_2Cd, local_4i);
    func_00620693(local_2Cd, local_4i);
    func_00620623(local_2Cd, "BACK", 4);
    if (D_00CF1524) {
        func_00620693(local_2Cd, D_00CF1508);
        func_00620693(local_2Cd, D_00CF150A);
        func_00620693(local_2Cd, D_00CF150C);
        func_00620693(local_2Cd, D_00CF1520);
        func_00620693(local_2Cd, local_4i);
        func_00620693(local_2Cd, local_4i);
        for (local_30c = 0; local_30c < D_00CF150C; local_30c++) {
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 2));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 8));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 10));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 12));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 14));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 24));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 26));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 44));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 46));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 48));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 50));
            func_0062065D(local_2Cd, *(u8 *)((char *)D_00CF1504 + local_30c * 4188 + 52));
            func_0062065D(local_2Cd, *(u8 *)((char *)D_00CF1504 + local_30c * 4188 + 53));
            if (*(int *)((char *)D_00CF1504 + local_30c * 4188 + 0x103c)) {
                func_0062065D(local_2Cd, 1);
            } else {
                func_0062065D(local_2Cd, 0);
            }
            if (*(int *)((char *)D_00CF1504 + local_30c * 4188 + 0x1050)) {
                func_0062065D(local_2Cd, 1);
            } else {
                func_0062065D(local_2Cd, 0);
            }
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 0x1054));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 0x1056));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 0x1058));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1504 + local_30c * 4188 + 0x105a));
            local_38e = (int)(*(float *)((char *)D_00CF1504 + local_30c * 4188 + 4) * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            local_38e = (int)(*(float *)((char *)D_00CF1504 + local_30c * 4188 + 16) * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            local_38e = (int)(*(float *)((char *)D_00CF1504 + local_30c * 4188 + 20) * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            func_00620693(local_2Cd, local_4i);
            func_00620693(local_2Cd, local_4i);
        }
    }
    if (D_00CF14B4) {
        func_0062065D(local_2Cd, 1);
    } else {
        func_0062065D(local_2Cd, 0);
    }
    if (D_00CF14B4) {
        func_00620693(local_2Cd, D_00CF14A8);
        func_00620693(local_2Cd, D_00CF14AA);
        func_00620693(local_2Cd, D_00CF14AC);
        func_00620693(local_2Cd, D_00CF14B8);
        func_00620693(local_2Cd, D_00CF14BA);
        func_00620693(local_2Cd, D_00CF14BC);
        func_00620693(local_2Cd, D_00CF14BE);
        func_00620693(local_2Cd, D_00CF14C0);
        func_00620693(local_2Cd, D_00CF14C2);
        func_00620693(local_2Cd, D_00CF14C4);
        func_00620693(local_2Cd, D_00CF14C6);
        func_00620693(local_2Cd, local_4i);
        func_00620693(local_2Cd, local_4i);
        for (local_30c = 0; local_30c < D_00CF14AC; local_30c++) {
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 2));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 8));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 10));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 12));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 14));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 24));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 26));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 44));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 46));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 48));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 50));
            func_0062065D(local_2Cd, *(u8 *)((char *)D_00CF14B0 + local_30c * 4188 + 52));
            func_0062065D(local_2Cd, *(u8 *)((char *)D_00CF14B0 + local_30c * 4188 + 53));
            if (*(int *)((char *)D_00CF14B0 + local_30c * 4188 + 0x103c)) {
                func_0062065D(local_2Cd, 1);
            } else {
                func_0062065D(local_2Cd, 0);
            }
            if (*(int *)((char *)D_00CF14B0 + local_30c * 4188 + 0x1050)) {
                func_0062065D(local_2Cd, 1);
            } else {
                func_0062065D(local_2Cd, 0);
            }
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 0x1054));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 0x1056));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 0x1058));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF14B0 + local_30c * 4188 + 0x105a));
            local_38e = (int)(*(float *)((char *)D_00CF14B0 + local_30c * 4188 + 4) * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            local_38e = (int)(*(float *)((char *)D_00CF14B0 + local_30c * 4188 + 16) * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            local_38e = (int)(*(float *)((char *)D_00CF14B0 + local_30c * 4188 + 20) * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            func_00620693(local_2Cd, local_4i);
            func_00620693(local_2Cd, local_4i);
        }
    }
    if (D_00CF14EC) {
        func_0062065D(local_2Cd, 1);
    } else {
        func_0062065D(local_2Cd, 0);
    }
    if (D_00CF14EC) {
        func_00620693(local_2Cd, D_00CF14D4);
        func_00620693(local_2Cd, D_00CF14D6);
        func_00620693(local_2Cd, D_00CF14D8);
        func_00620693(local_2Cd, D_00CF14E0);
        func_00620693(local_2Cd, D_00CF14E2);
        func_00620693(local_2Cd, D_00CF14E4);
        func_00620693(local_2Cd, D_00CF14E6);
        func_00620693(local_2Cd, D_00CF14E8);
        func_00620693(local_2Cd, local_4i);
        func_00620693(local_2Cd, local_4i);
        for (local_30c = 0; local_30c < D_00CF14D8; local_30c++) {
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f00);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f02);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f08);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f0A);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f0C);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f0E);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f18);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f1A);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f2C);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f2E);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f30);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f32);
            func_0062065D(local_2Cd, D_00CF14DC[local_30c].f34);
            func_0062065D(local_2Cd, D_00CF14DC[local_30c].f35);
            if (D_00CF14DC[local_30c].f103C) {
                func_0062065D(local_2Cd, 1);
            } else {
                func_0062065D(local_2Cd, 0);
            }
            if (D_00CF14DC[local_30c].f1050) {
                func_0062065D(local_2Cd, 1);
            } else {
                func_0062065D(local_2Cd, 0);
            }
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f1054);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f1056);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f1058);
            func_00620693(local_2Cd, D_00CF14DC[local_30c].f105A);
            local_38e = (int)(D_00CF14DC[local_30c].f04 * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            local_38e = (int)(D_00CF14DC[local_30c].f10 * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            local_38e = (int)(D_00CF14DC[local_30c].f14 * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            func_00620693(local_2Cd, local_4i);
            func_00620693(local_2Cd, local_4i);
        }
    }
    if (D_00CF1554) {
        func_0062065D(local_2Cd, 1);
    } else {
        func_0062065D(local_2Cd, 0);
    }
    if (D_00CF1554) {
        func_00620693(local_2Cd, D_00CF153C);
        func_00620693(local_2Cd, D_00CF153E);
        func_00620693(local_2Cd, D_00CF1540);
        func_00620693(local_2Cd, D_00CF1548);
        func_00620693(local_2Cd, D_00CF154A);
        func_00620693(local_2Cd, D_00CF154C);
        func_00620693(local_2Cd, D_00CF154E);
        func_00620693(local_2Cd, D_00CF1550);
        func_00620693(local_2Cd, local_4i);
        func_00620693(local_2Cd, local_4i);
        for (local_30c = 0; local_30c < D_00CF1540; local_30c++) {
            func_00620693(local_2Cd, D_00CF1544[local_30c].f00);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f02);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f08);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f0A);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f0C);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f0E);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f18);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f1A);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f2C);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f2E);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f30);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f32);
            func_0062065D(local_2Cd, D_00CF1544[local_30c].f34);
            func_0062065D(local_2Cd, D_00CF1544[local_30c].f35);
            if (D_00CF1544[local_30c].f103C) {
                func_0062065D(local_2Cd, 1);
            } else {
                func_0062065D(local_2Cd, 0);
            }
            if (D_00CF1544[local_30c].f1050) {
                func_0062065D(local_2Cd, 1);
            } else {
                func_0062065D(local_2Cd, 0);
            }
            func_00620693(local_2Cd, D_00CF1544[local_30c].f1054);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f1056);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f1058);
            func_00620693(local_2Cd, D_00CF1544[local_30c].f105A);
            local_38e = (int)(D_00CF1544[local_30c].f04 * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            local_38e = (int)(D_00CF1544[local_30c].f10 * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            local_38e = (int)(D_00CF1544[local_30c].f14 * 10000000.0f);
            func_006206C9(local_2Cd, local_38e);
            func_00620693(local_2Cd, local_4i);
            func_00620693(local_2Cd, local_4i);
        }
    }
    func_00620623(local_2Cd, "TEXTURE", 7);
    for (local_30c = 0; local_30c < 42; local_30c++) {
        func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1320[local_30c] + 12));
        if (*(int *)((char *)D_00CF1320[local_30c] + 12)) {
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1320[local_30c] + 24));
            func_00620693(local_2Cd, *(s16 *)((char *)D_00CF1320[local_30c] + 26));
            if (*(u16 *)((char *)D_00CF1320[local_30c] + 26) == 1) {
                func_00620623(local_2Cd, (char *)*(int *)((char *)D_00CF1320[local_30c] + 4), 0x10000);
            } else {
                func_00620623(local_2Cd, (char *)*(int *)((char *)D_00CF1320[local_30c] + 4), 0x20000);
            }
        }
    }
    func_00620623(local_2Cd, "END", 3);
    func_0062049E(local_2Cd);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0062B551 ff7 func_0062B551 */
int func_0062B551(int arg0, s16 *arg1)
{
    func_0062B567(arg1);
    return 1;
}

/* @draft 0x0062B567 ff7 func_0062B567 */
void func_0062B567(s16 *arg0)
{
    *arg0 = *(s16 *)D_00CF0B3C;
    *(int *)&D_00CF0B3C += 2;
}

/* @draft 0x0062B588 ff7 func_0062B588 */
int func_0062B588(int arg0, u8 *arg1)
{
    func_0062B59E(arg1);
    return 1;
}

/* @draft 0x0062B59E ff7 func_0062B59E */
void func_0062B59E(u8 *arg0)
{
    *arg0 = D_00CF0B3C->f00;
    (*(int *)&D_00CF0B3C)++;
}

/* @draft 0x0062B5BD ff7 func_0062B5BD */
int func_0062B5BD(int arg0, int *arg1)
{
    func_0062B5D3(arg1);
    return 1;
}

/* @draft 0x0062B5D3 ff7 func_0062B5D3 */
void func_0062B5D3(int *arg0)
{
    *arg0 = *(int *)D_00CF0B3C;
    *(int *)&D_00CF0B3C += 4;
}

/* @draft 0x0062B5F2 ff7 func_0062B5F2 */
int func_0062B5F2(int arg0, S_00428FFC_mC *arg1, int arg2)
{
    func_0062B60C(arg1, arg2);
    return 1;
}

/* @draft 0x0062B60C ff7 func_0062B60C */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0062B60C(S_00428FFC_mC *arg0, int arg1)
{
    memcpy((char *)arg0, (char *)D_00CF0B3C, arg1);
    *(int *)&D_00CF0B3C += arg1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0062B63E ff7 func_0062B63E */
void func_0062B63E(int arg0, int arg1)
{
    func_0062B64F(arg1);
}

/* @draft 0x0062B64F ff7 func_0062B64F */
void func_0062B64F(int arg0)
{
    *(int *)&D_00CF0B3C += arg0;
}

/* @draft 0x0062B661 ff7 func_0062B661 */
int func_0062B661(void)
{
    int unused_13Cm[32];
    int local_BCd[2];
    int local_B4o;
    int local_B0m;
    int local_ACn[9];
    u16 local_88o;
    int local_84m;
    int local_80l[32];

    local_88o = 0;
    if (!func_00620EC4(D_00CF0B18, (S_00620EC4_C *)(int)local_ACn)) {
        return 0;
    }
    D_00CF0B3C = func_0063083A(8);
    if (!D_00CF0B3C) {
        return 0;
    }
    D_00CF1474 = 1;
    func_0062B551(local_B0m, (s16 *)(int)&local_84m);
    func_0062B551(local_B0m, (s16 *)&D_00CF1470);
    func_0062B588(local_B0m, (u8 *)&D_00CF1524);
    func_0062B5F2(local_B0m, (S_00428FFC_mC *)(int)local_80l, 7);
    for (local_B4o = 0; local_B4o < 20; local_B4o++) {
        func_0062B588(local_B0m, (u8 *)(local_B4o + (int)&D_00CF1700[0]));
    }
    func_0062B551(local_B0m, (s16 *)(int)&local_88o);
    func_0062B551(local_B0m, (s16 *)(int)&local_88o);
    func_0062B5F2(local_B0m, (S_00428FFC_mC *)(int)local_80l, 4);
    if (D_00CF1524) {
        func_0062B551(local_B0m, (s16 *)&D_00CF1508);
        func_0062B551(local_B0m, &D_00CF150A);
        func_0062B551(local_B0m, (s16 *)&D_00CF150C);
        func_0062B551(local_B0m, &D_00CF1520);
        func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        D_00CF1504 = func_0065F871(D_00CF150C * 0x105c, "C:\\FF7\\field\\src\\ad_data.cpp", 0xcc7);
        D_00CF0AA8 = func_0065F871(D_00CF150C * 4, "C:\\FF7\\field\\src\\ad_data.cpp", 0xcc9);
        for (local_B4o = 0; local_B4o < D_00CF150C; local_B4o++) {
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 2));
            if (D_00CF0AD8 > *(s16 *)((char *)D_00CF1504 + local_B4o * 4188 + 2)) {
                D_00CF0AD8 = *(s16 *)((char *)D_00CF1504 + local_B4o * 4188 + 2);
            }
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 8));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 10));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 12));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 14));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 24));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 26));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 44));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 46));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 48));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 50));
            func_0062B588(local_B0m, (u8 *)((int)D_00CF1504 + local_B4o * 0x105c + 52));
            func_0062B588(local_B0m, (u8 *)((int)D_00CF1504 + local_B4o * 0x105c + 53));
            func_0062B588(local_B0m, (u8 *)(int)&local_88o);
            if (local_88o == 1) {
                *(int *)((char *)D_00CF1504 + local_B4o * 4188 + 0x103c) = 1;
            } else {
                *(int *)((char *)D_00CF1504 + local_B4o * 4188 + 0x103c) = 0;
            }
            func_0062B588(local_B0m, (u8 *)((int)D_00CF1504 + local_B4o * 0x105c + 0x1050));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 0x1054));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 0x1056));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 0x1058));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1504 + local_B4o * 0x105c + 0x105a));
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            *(float *)((char *)D_00CF1504 + local_B4o * 4188 + 4) = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            *(float *)((char *)D_00CF1504 + local_B4o * 4188 + 16) = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            *(float *)((char *)D_00CF1504 + local_B4o * 4188 + 20) = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B551(local_B0m, (s16 *)(int)&local_88o);
            func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        }
        func_00623A2A((int *)D_00CF0AA8, D_00CF150C, (P_00CF14DC *)D_00CF1504, D_00CF16F8);
    }
    func_0062B588(local_B0m, (u8 *)&D_00CF14B4);
    if (D_00CF14B4) {
        func_0062B551(local_B0m, &D_00CF14A8);
        func_0062B551(local_B0m, &D_00CF14AA);
        func_0062B551(local_B0m, (s16 *)&D_00CF14AC);
        func_0062B551(local_B0m, &D_00CF14B8);
        func_0062B551(local_B0m, &D_00CF14BA);
        func_0062B551(local_B0m, &D_00CF14BC);
        func_0062B551(local_B0m, (s16 *)&D_00CF14BE);
        func_0062B551(local_B0m, &D_00CF14C0);
        func_0062B551(local_B0m, &D_00CF14C2);
        func_0062B551(local_B0m, &D_00CF14C4);
        func_0062B551(local_B0m, &D_00CF14C6);
        func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        D_00CF14B0 = func_0065F871(D_00CF14AC * 0x105c, "C:\\FF7\\field\\src\\ad_data.cpp", 0xd12);
        D_00CF0AAC = func_0065F871(D_00CF14AC * 4, "C:\\FF7\\field\\src\\ad_data.cpp", 0xd14);
        for (local_B4o = 0; local_B4o < D_00CF14AC; local_B4o++) {
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 2));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 8));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 10));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 12));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 14));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 24));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 26));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 44));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 46));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 48));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 50));
            func_0062B588(local_B0m, (u8 *)((int)D_00CF14B0 + local_B4o * 0x105c + 52));
            func_0062B588(local_B0m, (u8 *)((int)D_00CF14B0 + local_B4o * 0x105c + 53));
            func_0062B588(local_B0m, (u8 *)(int)&local_88o);
            if (local_88o == 1) {
                *(int *)((char *)D_00CF14B0 + local_B4o * 4188 + 0x103c) = 1;
            } else {
                *(int *)((char *)D_00CF14B0 + local_B4o * 4188 + 0x103c) = 0;
            }
            func_0062B588(local_B0m, (u8 *)((int)D_00CF14B0 + local_B4o * 0x105c + 0x1050));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 0x1054));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 0x1056));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 0x1058));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14B0 + local_B4o * 0x105c + 0x105a));
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            *(float *)((char *)D_00CF14B0 + local_B4o * 4188 + 4) = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            *(float *)((char *)D_00CF14B0 + local_B4o * 4188 + 16) = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            *(float *)((char *)D_00CF14B0 + local_B4o * 4188 + 20) = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B551(local_B0m, (s16 *)(int)&local_88o);
            func_0062B551(local_B0m, (s16 *)(int)&local_88o);
            if (D_00CF0B18 == 67 && *(u16 *)((char *)D_00CF14B0 + local_B4o * 4188 + 50) == 251) {
                *(int *)((char *)D_00CF14B0 + local_B4o * 4188 + 4) = 0x3f71a9fc;
            }
        }
        func_00623A2A((int *)D_00CF0AAC, D_00CF14AC, (P_00CF14DC *)D_00CF14B0, D_00CF16F8);
    }
    if (D_00CF0B18 == 204) {
        for (local_B4o = 0; local_B4o < 9; local_B4o++) {
            *(int *)((char *)D_00CF14B0 + D_008FBE48[local_B4o] * 4188 + 4) = 0x3f7ecb53;
        }
    }
    if (D_00CF0B18 == 117) {
        D_00CF14B0->f4FC0C = 0x3f7851ec;
    }
    func_0062B588(local_B0m, (u8 *)&D_00CF14EC);
    if (D_00CF14EC) {
        func_0062B551(local_B0m, &D_00CF14D4);
        func_0062B551(local_B0m, &D_00CF14D6);
        func_0062B551(local_B0m, (s16 *)&D_00CF14D8);
        func_0062B551(local_B0m, &D_00CF14E0);
        func_0062B551(local_B0m, &D_00CF14E2);
        func_0062B551(local_B0m, &D_00CF14E4);
        func_0062B551(local_B0m, &D_00CF14E6);
        func_0062B551(local_B0m, &D_00CF14E8);
        func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        D_00CF14DC = (P_00CF14DC *)func_0065F871(D_00CF14D8 * 0x105c, "C:\\FF7\\field\\src\\ad_data.cpp", 0xd6a);
        D_00CF0AB4 = (s16 *)func_0065F871(D_00CF14D8 * 4, "C:\\FF7\\field\\src\\ad_data.cpp", 0xd6c);
        for (local_B4o = 0; local_B4o < D_00CF14D8; local_B4o++) {
            D_00CF14DC[local_B4o].f1058 = 0;
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 2));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 8));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 10));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 12));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 14));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 24));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 26));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 44));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 46));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 48));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 50));
            func_0062B588(local_B0m, (u8 *)((int)D_00CF14DC + local_B4o * 0x105c + 52));
            func_0062B588(local_B0m, (u8 *)((int)D_00CF14DC + local_B4o * 0x105c + 53));
            func_0062B588(local_B0m, (u8 *)(int)&local_88o);
            if (local_88o == 1) {
                D_00CF14DC[local_B4o].f103C = 1;
            } else {
                D_00CF14DC[local_B4o].f103C = 0;
            }
            func_0062B588(local_B0m, (u8 *)((int)D_00CF14DC + local_B4o * 0x105c + 0x1050));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 0x1054));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 0x1056));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 0x1058));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF14DC + local_B4o * 0x105c + 0x105a));
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            D_00CF14DC[local_B4o].f04 = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            D_00CF14DC[local_B4o].f10 = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            D_00CF14DC[local_B4o].f14 = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B551(local_B0m, (s16 *)(int)&local_88o);
            func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        }
        func_00623A2A((int *)D_00CF0AB4, D_00CF14D8, D_00CF14DC, D_00CF16F8);
    }
    func_0062B588(local_B0m, (u8 *)&D_00CF1554);
    if (D_00CF1554) {
        func_0062B551(local_B0m, &D_00CF153C);
        func_0062B551(local_B0m, &D_00CF153E);
        func_0062B551(local_B0m, (s16 *)&D_00CF1540);
        func_0062B551(local_B0m, &D_00CF1548);
        func_0062B551(local_B0m, &D_00CF154A);
        func_0062B551(local_B0m, (s16 *)&D_00CF154C);
        func_0062B551(local_B0m, &D_00CF154E);
        func_0062B551(local_B0m, &D_00CF1550);
        func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        D_00CF1544 = (P_00CF14DC *)func_0065F871(D_00CF1540 * 0x105c, "C:\\FF7\\field\\src\\ad_data.cpp", 0xdb2);
        D_00CF0AB0 = (s16 *)func_0065F871(D_00CF1540 * 4, "C:\\FF7\\field\\src\\ad_data.cpp", 0xdb4);
        for (local_B4o = 0; local_B4o < D_00CF1540; local_B4o++) {
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 2));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 8));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 10));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 12));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 14));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 24));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 26));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 44));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 46));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 48));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 50));
            func_0062B588(local_B0m, (u8 *)((int)D_00CF1544 + local_B4o * 0x105c + 52));
            func_0062B588(local_B0m, (u8 *)((int)D_00CF1544 + local_B4o * 0x105c + 53));
            func_0062B588(local_B0m, (u8 *)(int)&local_88o);
            if (local_88o == 1) {
                D_00CF1544[local_B4o].f103C = 1;
            } else {
                D_00CF1544[local_B4o].f103C = 0;
            }
            func_0062B588(local_B0m, (u8 *)((int)D_00CF1544 + local_B4o * 0x105c + 0x1050));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 0x1054));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 0x1056));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 0x1058));
            func_0062B551(local_B0m, (s16 *)((int)D_00CF1544 + local_B4o * 0x105c + 0x105a));
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            D_00CF1544[local_B4o].f04 = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            D_00CF1544[local_B4o].f10 = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B5BD(local_B0m, (int *)(int)local_BCd);
            D_00CF1544[local_B4o].f14 = (float)(u32)local_BCd[0] / 10000000.0f;
            func_0062B551(local_B0m, (s16 *)(int)&local_88o);
            func_0062B551(local_B0m, (s16 *)(int)&local_88o);
        }
        func_00623A2A((int *)D_00CF0AB0, D_00CF1540, D_00CF1544, D_00CF16F8);
    }
    func_0062B63E(local_B0m, 7);
    for (local_B4o = 0; local_B4o < 42; local_B4o++) {
        func_0062B551(local_B0m, (s16 *)(D_00CF1320[local_B4o] + 12));
        if (*(int *)((char *)D_00CF1320[local_B4o] + 12)) {
            func_0062B551(local_B0m, (s16 *)(D_00CF1320[local_B4o] + 24));
            func_0062B551(local_B0m, (s16 *)(D_00CF1320[local_B4o] + 26));
            if (*(u16 *)((char *)D_00CF1320[local_B4o] + 26) == 1) {
                *(int *)((char *)D_00CF1320[local_B4o] + 4) = (int)func_0065FA29(0x10000, 1, "C:\\FF7\\field\\src\\ad_data.cpp", 0xdf2);
                func_0062B5F2(local_B0m, (S_00428FFC_mC *)*(int *)((char *)D_00CF1320[local_B4o] + 4), 0x10000);
            } else {
                *(int *)((char *)D_00CF1320[local_B4o] + 4) = (int)func_0065FA29(0x10000, 2, "C:\\FF7\\field\\src\\ad_data.cpp", 0xdff);
                func_0062B5F2(local_B0m, (S_00428FFC_mC *)*(int *)((char *)D_00CF1320[local_B4o] + 4), 0x20000);
            }
            *(int *)((char *)D_00CF1320[local_B4o] + 20) = 0;
            *(int *)((char *)D_00CF1320[local_B4o] + 16) = 0;
        }
    }
    return 1;
}
