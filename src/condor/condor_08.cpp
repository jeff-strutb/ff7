#include "game.h"

/* @draft 0x006031A0 ff7 func_006031A0 */
void func_006031A0(void)
{
    u8 local_8a;
    S_006031A0_m4 *local_4i;

    if (!D_00C66984) {
        D_00C66358 = 7;
    }
    local_8a = D_00C66358;
    if (D_00CADFE0 == 1) {
        local_8a = D_00C66360;
    }
    if (D_00CADFE0 == 2) {
        local_8a = D_00C66368;
    }
    local_4i = (S_006031A0_m4 *)(D_00C5202C * 120 + (int)&D_00CAE388[0].f00);
    switch (local_8a) {
    case 0:
        if (!(local_4i->f24 & 0x80)) {
            local_4i->f02 = 10;
            local_4i->f34 = 0;
            local_4i->f28 = 0;
            local_4i->f26 = 0;
            local_4i->f5A = 0;
            local_4i->f58 = 0;
            func_005FD837();
        } else {
            func_005FB3C6(3, 4);
        }
        break;
    case 1:
        func_005FD837();
        break;
    case 2:
        func_00604876();
        func_005FD837();
        break;
    case 3:
        D_00C66300 = 3;
        D_00C66918 = D_00CAE370;
        D_00C6691A = D_00CAE372;
        D_00C66960 = 3;
        break;
    case 4:
        func_005FD837();
        break;
    case 5:
        D_00C66934 = D_00CAE388[D_00C5202C].f36;
        D_00CAE350 = 0;
        D_00C53C80 = D_00C66934 + 512 & 0xfff;
        D_00CADEB8 = local_4i->f14;
        D_00C53C90 = 16;
        break;
    default:
        func_005FD837();
    }
}

/* @draft 0x0060333D ff7 func_0060333D */
void func_0060333D(void)
{
    u8 local_4i;

    if (!D_00C66984) {
        D_00C66358 = 7;
    }
    local_4i = D_00C66358;
    if (D_00CADFE0 == 1) {
        local_4i = D_00C66360;
    }
    if (D_00CADFE0 == 2) {
        local_4i = D_00C66368;
    }
    switch (local_4i) {
    case 0:
        break;
    case 3:
        func_00603452(D_00C5202C);
    }
}

/* @draft 0x006033B1 ff7 func_006033B1 */
void func_006033B1(S_00607093_8 *arg0)
{
    arg0->f58 = 0;
    arg0->f5A = 0;
    arg0->f5C = 0;
    arg0->f26 = D_00C66918;
    arg0->f28 = D_00C6691A;
    func_005FC49B(arg0->f48, arg0->f4A, arg0->f26, arg0->f28);
    arg0->f58 = D_00C6697C;
    arg0->f5A = D_00C66980;
    arg0->f34 = func_005FC5F4((S_005FC5F4_8 *)((int)arg0 + 88));
    arg0->f38 = 0;
}

/* @draft 0x00603452 ff7 func_00603452 */
void func_00603452(int arg0)
{
    S_00607093_8 *local_4i;

    local_4i = (S_00607093_8 *)(arg0 * 120 + (int)&D_00CAE388[0].f00);
    local_4i->f03 = D_00C66960;
    D_00C66908 = 0;
    switch ((u32)D_00C66960) {
    case 0:
    case 1:
        func_0060296D((S_0060296D_8 *)&D_00C66918);
        if (D_00CAE348 >= 2) {
            func_005FD310();
        }
        if (D_00C66908 != 2) {
            local_4i->f02 = 3;
            local_4i->f04 = 3;
            local_4i->f40 = D_00CAE384;
            func_006033B1(local_4i);
        }
        break;
    case 2:
        func_0060296D((S_0060296D_8 *)&D_00C66918);
        if (D_00CAE348 >= 2) {
            func_005FD310();
        }
        if (D_00C66908 != 2) {
            local_4i->f02 = 5;
            local_4i->f04 = 5;
            local_4i->f40 = D_00CAE384;
            func_006033B1(local_4i);
        }
        break;
    case 3:
        local_4i->f02 = 1;
        local_4i->f04 = 1;
        local_4i->f40 = D_00CAE384;
        func_006033B1(local_4i);
        local_4i->f00 = local_4i->f00 & 0xd3;
        local_4i->f41 = 255;
        local_4i->f2D = 0;
        local_4i->f2E = 0;
        local_4i->f2F = 0;
        local_4i->f40 = 255;
        break;
    case 4:
        local_4i->f02 = 0;
        local_4i->f04 = 0;
        local_4i->f26 = 0;
        local_4i->f28 = 0;
        local_4i->f40 = 255;
        break;
    case 5:
        local_4i->f02 = 6;
        local_4i->f04 = 9;
        func_006033B1(local_4i);
        local_4i->f40 = 255;
        break;
    case 6:
        local_4i->f02 = 7;
        local_4i->f04 = 17;
        func_006033B1(local_4i);
        local_4i->f40 = 255;
    }
}

/* @draft 0x0060362F ff7 func_0060362F */
s16 func_0060362F(s16 arg0)
{
    u16 *local_8a;
    u16 *local_4i;

    local_8a = (u16 *)D_00C51DA0;
    local_4i = (u16 *)((int)D_00C51DA0 + (*local_8a & 0xffff));
    *(int *)&local_4i += arg0 * 32;
    if (*local_4i > D_00CADE90) {
        return 1;
    }
    return 0;
}

/* @draft 0x00603681 ff7 func_00603681 */
s16 func_00603681(void)
{
    if (D_00C52194) {
        D_00C52194 = 0;
        if (D_00C53C90) {
            return 1;
        }
        if (D_00C6449C) {
            return 1;
        }
        if (D_00C52180 <= 20) {
            func_005FB3C6(0, 2);
            if (func_006036FB() == 1) {
                func_00609CF9();
                D_00CAE354 = 0;
            }
        } else {
            func_005FB3C6(3, 4);
        }
    }
    return 0;
}

/* @draft 0x006036FB ff7 func_006036FB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
s16 func_006036FB(void)
{
    s16 local_50i[2];
    s16 local_4Cm;
    s16 local_48g;
    u16 local_44h;
    s16 local_40i;
    s16 local_3Ci;
    u8 local_38f[4];
    u8 local_34[4];
    u8 local_30e[4];
    u8 *local_2Ch;
    u8 local_28b[4];
    u8 local_24c[4];
    u8 local_20p[4];
    u8 local_1Cd[4];
    u8 local_18a[4];
    u8 local_14n[4];
    u8 local_10o[4];
    u8 local_Ck[4];
    int local_8i[1];
    S_00607093_8 *local_4i;

    local_10o[0] = 1;
    local_10o[1] = 2;
    local_10o[2] = 3;
    local_10o[3] = 4;
    local_Ck[0] = 12;
    local_Ck[1] = 13;
    local_Ck[2] = 5;
    local_Ck[3] = 7;
    memset((char *)(int)local_8i, 0, 3);
    local_1Cd[0] = 1;
    local_1Cd[1] = 2;
    local_1Cd[2] = 3;
    local_1Cd[3] = 4;
    local_18a[0] = 12;
    local_18a[1] = 13;
    local_18a[2] = 5;
    local_18a[3] = 7;
    local_14n[0] = 8;
    memset((char *)(int)(char *)((char *)local_14n + 1), 0, 2);
    local_28b[0] = 1;
    local_28b[1] = 2;
    local_28b[2] = 3;
    local_28b[3] = 4;
    local_24c[0] = 12;
    local_24c[1] = 13;
    local_24c[2] = 5;
    local_24c[3] = 6;
    local_20p[0] = 7;
    memset((char *)(int)(char *)((char *)local_20p + 1), 0, 2);
    local_38f[0] = 1;
    local_38f[1] = 2;
    local_38f[2] = 3;
    local_38f[3] = 4;
    local_34[0] = 12;
    local_34[1] = 13;
    local_34[2] = 5;
    local_34[3] = 6;
    local_30e[0] = 7;
    local_30e[1] = 8;
    memset((char *)(int)(char *)((char *)local_30e + 2), 0, 1);
    switch (D_00C6452C & 3) {
    case 0:
        local_2Ch = (u8 *)(int)local_10o;
        D_00C66914 = 8;
        D_00C66378 = 512;
        break;
    case 1:
        local_2Ch = (u8 *)(int)local_1Cd;
        D_00C66914 = 9;
        D_00C66378 = 455;
        break;
    case 2:
        local_2Ch = (u8 *)(int)local_28b;
        D_00C66914 = 9;
        D_00C66378 = 455;
        break;
    default:
        local_2Ch = (u8 *)(int)local_38f;
        D_00C66914 = 10;
        D_00C66378 = 409;
    }
    for (local_3Ci = 0; local_3Ci < 11; local_3Ci++) {
        D_00C66928[local_3Ci] = *local_2Ch;
        local_2Ch++;
    }
    D_00CAE354 = 1;
    func_00609D1C();
    D_00CAE350 = 0;
    D_00C53C80 = 0;
    D_00CB0484 = 0;
    D_00C53298 = 0;
    D_00C52A78 = D_00C53298;
    D_00C52168 = 0;
    D_00CADE60 = 0;
    D_00CADE62 = 0;
    D_00CADE64 = 0;
    D_00CAE360 = 0;
    D_00CAE364 = 0;
    D_00CAE368 = D_00C66958 * 2;
    D_00CADFD8 = 184;
    D_00CADFDA = 0;
    D_00CADFDC = 0;
    D_00C644D8 = D_00C66958;
    D_00C644DC = D_00C66958;
    D_00C644E0 = D_00C66958;
    local_40i = 0;
    local_44h = 52;
    local_4i = (S_00607093_8 *)(local_44h * 120 + (int)&D_00CAE388[0].f00);
    D_00CADD48->f00 = D_00C66928[D_00C66904];
    D_00CADD48->f03 = 0;
    D_00CADD48->f04 = 0;
    local_50i[0] = D_00CAE370;
    local_50i[1] = 0x400 - D_00CAE372;
    local_4Cm = 0xffd8;
    local_3Ci = func_00607093(local_4i, D_00CADD48, local_44h | 0x80, (S_00607093_14 *)(int)local_50i);
    if (local_3Ci == 1) {
        func_005FB3C6(3, 4);
        local_4i->f00 = 0;
        return 1;
    }
    func_005FB3C6(1, 4);
    local_4i->f5A = 0;
    local_4i->f58 = 0;
    local_4i->f64 = 0;
    local_4i->f60 = 0;
    local_4i->f2B = 0;
    D_00CADE58 = func_0060362F(D_00CADD48->f00);
    func_00606A14((int)local_4i);
    D_00CADE58 = 0;
    D_00C66348 = local_4i->f50;
    D_00C6634A = local_4i->f52;
    D_00C6634C = local_4i->f54 - 280;
    func_00603ED7(local_4i, local_40i);
    local_40i++;
    *(int *)&local_4i += 120;
    local_44h++;
    D_00C53C90 = 7;
    func_00609232(D_00CADD48->f00, D_00C66978 + 1);
    func_00609390(D_00CADD48->f00);
    for (local_3Ci = 1; local_3Ci < D_00C66914; local_3Ci++) {
        local_48g = local_3Ci + D_00C66904;
        if (local_48g >= D_00C66914) {
            local_48g -= D_00C66914;
        }
        D_00CADD48->f00 = D_00C66928[local_48g];
        func_00607093(local_4i, D_00CADD48, local_44h, (S_00607093_14 *)(int)local_50i);
        local_4i->f5A = 0;
        local_4i->f58 = 0;
        local_4i->f64 = 0;
        local_4i->f60 = 0;
        local_4i->f2B = 0;
        D_00CADE58 = func_0060362F(D_00CADD48->f00);
        func_00606A14((int)local_4i);
        D_00CADE58 = 0;
        func_00603ED7(local_4i, local_40i);
        local_40i++;
        *(int *)&local_4i += 120;
        local_44h++;
    }
    local_44h = 66;
    local_4i = (S_00607093_8 *)(local_44h * 120 + (int)&D_00CAE388[0].f00);
    D_00CADD48->f00 = 17;
    func_00607093(local_4i, D_00CADD48, local_44h, (S_00607093_14 *)(int)local_50i);
    local_4i->f50 = 12;
    local_4i->f52 = 24;
    local_4i->f54 = 0xffc0;
    local_4i->f70 = D_00C66958 / D_00C644E8 / 2;
    local_4i->f6C = local_4i->f70;
    local_4i->f68 = local_4i->f6C;
    local_4i->f70 = D_00C66958 / D_00C644E8;
    local_4i->f6C = local_4i->f70;
    local_4i->f68 = local_4i->f6C;
    local_4i->f5A = 0;
    local_4i->f58 = 0;
    local_4i->f64 = 0;
    local_4i->f60 = 0;
    local_4i->f2B = 0;
    local_44h = 65;
    local_4i = (S_00607093_8 *)(local_44h * 120 + (int)&D_00CAE388[0].f00);
    D_00CADD48->f00 = 18;
    func_00607093(local_4i, D_00CADD48, local_44h, (S_00607093_14 *)(int)local_50i);
    local_4i->f50 = 34;
    local_4i->f52 = 24;
    local_4i->f54 = 0xffc0;
    local_4i->f70 = D_00C66958 / D_00C644E8 / 2;
    local_4i->f6C = local_4i->f70;
    local_4i->f68 = local_4i->f6C;
    local_4i->f70 = D_00C66958 / D_00C644E8;
    local_4i->f6C = local_4i->f70;
    local_4i->f68 = local_4i->f6C;
    local_4i->f5A = 0;
    local_4i->f58 = 0;
    local_4i->f64 = 0;
    local_4i->f60 = 0;
    local_4i->f2B = 0;
    local_44h = 64;
    local_4i = (S_00607093_8 *)(local_44h * 120 + (int)&D_00CAE388[0].f00);
    D_00CADD48->f00 = 19;
    func_00607093(local_4i, D_00CADD48, local_44h, (S_00607093_14 *)(int)local_50i);
    local_4i->f50 = 56;
    local_4i->f52 = 24;
    local_4i->f54 = 0xffc0;
    local_4i->f70 = D_00C66958 / D_00C644E8 / 2;
    local_4i->f6C = local_4i->f70;
    local_4i->f68 = local_4i->f6C;
    local_4i->f70 = D_00C66958 / D_00C644E8;
    local_4i->f6C = local_4i->f70;
    local_4i->f68 = local_4i->f6C;
    local_4i->f5A = 0;
    local_4i->f58 = 0;
    local_4i->f64 = 0;
    local_4i->f60 = 0;
    local_4i->f2B = 0;
    D_00C53C90 = 7;
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00603ED7 ff7 func_00603ED7 */
void func_00603ED7(S_00607093_8 *arg0, s16 arg1)
{
    func_00605CC9(-(D_00C66378 * arg1) & 0xfff, 140);
    arg0->f50 = D_00C6697C;
    arg0->f52 = 0;
    arg0->f54 = -D_00C66980;
}

/* @draft 0x00603F24 ff7 func_00603F24 */
void func_00603F24(void)
{
    int local_8a;
    s16 *local_4i;

    local_4i = (s16 *)D_00CAFBE8;
    for (local_8a = 0; local_8a < D_00C66914; local_8a++) {
        *local_4i = 0;
        local_4i += 60;
    }
    if (D_00C53C84 == 1) {
        func_00602723(12);
    }
}

/* @draft 0x00603F79 ff7 func_00603F79 */
s16 func_00603F79(s16 arg0)
{
    s16 local_14i[2];
    s16 local_10d;
    u16 local_Cf;
    s16 local_8f;
    S_00607093_8 *local_4i;

    local_Cf = func_00607487(0, 20);
    if (local_Cf != 0xffff) {
        D_00C53C90 = 8;
        D_00C66978 = local_Cf;
        local_4i = (S_00607093_8 *)(local_Cf * 120 + (int)&D_00CAE388[0].f00);
        D_00CADD48->f00 = arg0;
        D_00CADD48->f03 = 0;
        D_00CADD48->f04 = 0;
        local_14i[0] = D_00CAE370;
        local_14i[1] = 0x400 - D_00CAE372;
        local_10d = 40;
        local_8f = func_00607093(local_4i, D_00CADD48, local_Cf, (S_00607093_14 *)(int)local_14i);
        if (local_8f == 1) {
            func_005FB3C6(3, 4);
            local_4i->f00 = 0;
            D_00C53C90 = 0;
            return 1;
        }
        func_005FB3C6(1, 4);
        D_00CADE90 -= D_00CADE94;
        local_4i->f5A = 0;
        local_4i->f58 = 0;
        D_00C52180++;
        func_006069C0(local_4i);
        D_00C5202C = local_Cf;
        func_0060983D();
    }
    if (local_4i->f13 == 3 || local_4i->f13 == 4) {
        D_00C53C90 = 8;
        D_00CADEB8 = local_4i->f14;
        D_00C53C80 = 512;
        D_00CAE350 = 0;
    } else {
        func_00609CF9();
        D_00CAE354 = 0;
        func_00603F24();
        D_00C53C90 = 0;
    }
    return 0;
}

/* @draft 0x00604126 ff7 func_00604126 */
s16 func_00604126(s16 arg0)
{
    s16 local_8a;
    s16 local_4i;

    local_4i = arg0 & 0xfff;
    if (!local_4i) {
        local_8a = 0;
    } else {
        local_8a = local_4i / D_00C66378;
    }
    if (local_4i == D_00C66914) {
        local_8a = 0;
    }
    return local_8a;
}

/* @draft 0x00604178 ff7 func_00604178 */
void func_00604178(void)
{
    s16 local_14i;
    s16 local_10d;
    s16 local_Cf;
    s16 local_8f;
    S_00604178_m4 *local_4i;

    local_14i = 52;
    local_4i = (S_00604178_m4 *)(local_14i * 120 + (int)&D_00CAE388[0].f00);
    D_00C52A78 += 32;
    D_00C53298 += 16;
    for (local_8f = 0; local_8f < D_00C66914; local_8f++) {
        local_4i->f62 = D_00C52A78;
        *(int *)&local_4i += 120;
    }
    D_00CB02DA = -D_00C53298;
    D_00CB0262 = -D_00C53298;
    D_00CB01EA = -D_00C53298;
    if (D_00C64530 & 0x8000) {
        D_00CB0484 = 0xffd0;
    }
    if (D_00C64530 & 0x2000) {
        D_00CB0484 = 48;
    }
    if (D_00CB0484) {
        if (!(D_00C64530 & 0xa000)) {
            if (D_00CB0484 > 0) {
                local_8f = D_00C53C80 & 0xfff;
                local_Cf = func_00604126(local_8f);
                if (local_Cf == func_00604126(local_8f + D_00CB0484)) {
                    D_00C53C80 += D_00CB0484;
                    D_00CADFDA += D_00CB0484;
                } else {
                    D_00CB0484 = (local_Cf + 1) * D_00C66378 - local_8f;
                    D_00C53C80 += D_00CB0484;
                    D_00CADFDA += D_00CB0484;
                    D_00CB0484 = 0;
                }
            } else {
                local_8f = D_00C53C80 & 0xfff;
                local_Cf = func_00604126(local_8f);
                if (local_Cf == func_00604126(local_8f + D_00CB0484)) {
                    D_00C53C80 += D_00CB0484;
                    D_00CADFDA += D_00CB0484;
                } else {
                    if (local_Cf) {
                        local_8f = -(local_8f % D_00C66378);
                        D_00CB0484 = local_8f;
                        D_00C53C80 += D_00CB0484;
                        D_00CADFDA += D_00CB0484;
                    } else {
                        local_8f = -local_8f;
                        D_00C53C80 = 0;
                        D_00CADFDA = 0;
                    }
                    D_00CB0484 = 0;
                }
            }
        } else {
            D_00C53C80 += D_00CB0484;
            D_00CADFDA += D_00CB0484;
        }
    }
    local_10d = (D_00C53C80 & 0xfff) / D_00C66378;
    if (local_10d == D_00C66914) {
        local_10d = 0;
    }
    if (local_10d != D_00CAE350) {
        D_00CAE350 = local_10d;
        func_005FB3C6(1, 1);
        local_10d += D_00C66904;
        if (local_10d >= D_00C66914) {
            local_10d -= D_00C66914;
        }
        func_00609232(D_00C66928[local_10d], D_00C66978 + 1);
        func_00609390(D_00C66928[local_10d]);
    }
    if (!(D_00C64530 & 0xa000)) {
        D_00CAE388[local_10d + local_14i].f62 = 0;
        switch (D_00C66928[local_10d]) {
        case 2:
        case 3:
        case 4:
            D_00C52168 = D_00C66928[local_10d] - 1;
            break;
        default:
            D_00C52168 = 0;
        }
    } else {
        D_00C52168 = 0;
    }
    if (D_00C66304 & 0x20) {
        if (D_00C66928[local_10d] != 9) {
            if (D_00CADE90 >= D_00CADE94) {
                func_00603F24();
                func_00603F79(D_00C66928[local_10d]);
                func_0060916C();
            } else {
                func_005FB3C6(3, 4);
            }
        } else {
            func_005FB3C6(3, 4);
        }
    }
    if (D_00C66304 & 0x40) {
        func_005FB3C6(4, 4);
        func_00603F24();
        func_00609CF9();
        D_00CAE354 = 0;
        D_00C53C90 = 0;
    }
}

/* @draft 0x00604617 ff7 func_00604617 */
void func_00604617(void)
{
    s16 local_8a;
    S_006047BB_m4 *local_4i;

    local_4i = (S_006047BB_m4 *)(D_00C5202C * 120 + (int)&D_00CAE388[0].f00);
    func_0060471C(local_4i);
    if (D_00C66304 & 0x20) {
        func_005FB3C6(1, 4);
        func_00609CF9();
        D_00C53C90 = 0;
        D_00CAE354 = 0;
    }
    if (D_00C66304 & 0x40) {
        func_005FB3C6(4, 4);
        func_00609CF9();
        D_00C53C90 = 0;
        D_00CAE354 = 0;
        D_00CADE90 += D_00CADE94;
        D_00CAE388[D_00C5202C].f00 = 0;
        D_00C52180--;
        local_8a = D_00CADE98[local_4i->f06];
        local_8a--;
        if (!local_8a) {
            local_8a = 99;
        }
        D_00CADE98[local_4i->f06] = local_8a;
        func_0060916C();
    }
}

/* @draft 0x0060471C ff7 func_0060471C */
void func_0060471C(S_006047BB_m4 *arg0)
{
    if (D_00C64530 & 0x8000) {
        D_00C53C80 += 32;
        if (D_00C53C80 > 0x400) {
            D_00C53C80 = 0x400;
        }
    }
    if (D_00C64530 & 0x2000) {
        D_00C53C80 -= 32;
        if (D_00C53C80 < 0) {
            D_00C53C80 = 0;
        }
    }
    arg0->f34 = D_00C53C80 - 512;
    arg0->f36 = arg0->f34;
    D_00CB045A = arg0->f36;
}

/* @draft 0x006047BB ff7 func_006047BB */
void func_006047BB(void)
{
    int unused_8d;
    S_006047BB_m4 *local_4i;

    local_4i = (S_006047BB_m4 *)(D_00C5202C * 120 + (int)&D_00CAE388[0].f00);
    func_0060471C(local_4i);
    if (D_00C66304 & 0x20) {
        func_005FB3C6(1, 4);
        func_00609CF9();
        D_00C53C90 = 0;
        D_00CAE354 = 0;
        local_4i->f14 = D_00CADEB8;
        func_005FD837();
    }
    if (D_00C66304 & 0x40) {
        func_005FB3C6(4, 4);
        func_00609CF9();
        D_00C53C90 = 0;
        D_00CAE354 = 0;
        local_4i->f34 = D_00C66934;
        local_4i->f36 = D_00C66934;
        func_005FD837();
    }
}

/* @draft 0x00604876 ff7 func_00604876 */
void func_00604876(void)
{
    D_00CAE388[D_00C5202C].f05 = 255;
    D_00C52180--;
    func_0060916C();
}

/* @draft 0x006048A0 ff7 func_006048A0 */
void func_006048A0(void)
{
    s16 local_Cb;
    S_006048A0_m8 *local_8;
    S_006048A0_m4 *local_4i;

    local_4i = (S_006048A0_m4 *)&D_00CAE388[0].f00;
    local_8 = (S_006048A0_m8 *)D_00C532A8;
    for (local_Cb = 0; local_Cb < 20; local_Cb++) {
        if (local_4i->f00) {
            local_8->f00 = local_4i->f48;
            local_8->f02 = 0x400 - local_4i->f4A;
            local_8->f04 = local_4i->f06;
            local_8->f06 = local_4i->f34;
            local_8++;
        }
        *(int *)&local_4i += 120;
    }
    local_8->f00 = 0xffff;
}
