#include "game.h"

/* @draft 0x00757160 ff7 func_00757160 */
void func_00757160(S_0075C31A_m4 *arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 15; local_4i++) {
        D_00E2B1B0[local_4i].f00 = (local_4i + 1) * 192 + (int)&D_00E2B1B0[0].f00;
    }
    D_00E2B1B0[local_4i].f00 = 0;
    D_00E2BDBC = (S_007575DD_m4 *)&D_00E2B1B0[0].f00;
    D_00E2BDB8 = 0;
    D_00E2B0C0 = D_00E2BDB8;
    D_00E2AFE8 = D_00E2B0C0;
    func_007572E4((S_007575DD_m4 *)&D_00E2B000);
    func_007572E4((S_007575DD_m4 *)&D_00E2B0C8);
    D_00E2B118 = 9;
    D_00E2B000 = 0;
    D_00E2B0C8 = 0;
    func_00759125(0, 0, 0);
    D_00E2BDC0 = arg0;
    D_00E2BE34 = 0;
    D_00E2BE30 = D_00E2BE34;
    D_00E2B198 = 0;
    D_00E2BE3C = D_00E2B198;
    D_00E2BE38 = D_00E2BE3C;
}

/* @draft 0x00757263 ff7 func_00757263 */
S_007575DD_m4 *func_00757263(void)
{
    S_007575DD_m4 *local_4i;

    local_4i = D_00E2BDBC;
    if (!local_4i) {
        func_00742B60(50);
    }
    D_00E2BDBC = local_4i->f00;
    local_4i->f00 = D_00E2AFE8;
    D_00E2B0C0 = local_4i;
    D_00E2AFE8 = D_00E2B0C0;
    func_007572E4(local_4i);
    return local_4i;
}

/* @draft 0x007572BB ff7 func_007572BB */
void func_007572BB(void)
{
    S_007575DD_m4 *local_4i;

    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
        local_4i->f5E = 0;
    }
}

/* @draft 0x007572E4 ff7 func_007572E4 */
void func_007572E4(S_007575DD_m4 *arg0)
{
    u32 local_8a;
    int *local_4i;

    arg0->f5E = 0;
    local_8a = (int)arg0 + 192;
    local_4i = (int *)((int)arg0 + 4);
    while ((int)local_4i < local_8a) {
        *local_4i = 0;
        local_4i++;
    }
}

/* @draft 0x00757326 ff7 func_00757326 */
int func_00757326(void)
{
    S_007575DD_m4 *local_4i;

    for (local_4i = D_00E2AFE8; local_4i && local_4i->f50 < 32; local_4i = local_4i->f00) {
    }
    return (int)local_4i != 0;
}

/* @draft 0x0075735E ff7 func_0075735E */
void func_0075735E(void)
{
    S_007575DD_m4 *local_4i;

    if (D_00E2BDB8 && (D_00E2B0C0 && !D_00E2B0C0->f08)) {
        local_4i = D_00E2BDB8;
        func_007573AF(local_4i);
        D_00E2B0C0->f08 = local_4i;
        D_00E2BDB8 = D_00E2B0C0;
    }
}

/* @draft 0x007573AF ff7 func_007573AF */
void func_007573AF(S_007575DD_m4 *arg0)
{
    S_0075426A_8 *local_Cb;
    S_007575DD_m4 *local_8;
    S_007575DD_m4 *local_4i;

    if ((int)arg0 == (int)D_00E2B0C0) {
        D_00E2B0C0 = 0;
    }
    if ((int)arg0 == (int)D_00E2BDB8) {
        D_00E2BDB8 = 0;
    }
    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
        if ((int)local_4i->f04 == (int)arg0) {
            local_4i->f04 = 0;
        }
        if ((int)local_4i->f08 == (int)arg0) {
            local_4i->f08 = 0;
        }
    }
    local_8 = 0;
    for (local_4i = D_00E2AFE8; local_4i && (int)local_4i != (int)arg0; local_8 = local_4i, local_4i = local_4i->f00) {
    }
    if (local_4i) {
        if (local_8) {
            local_8->f00 = local_4i->f00;
        } else {
            D_00E2AFE8 = local_4i->f00;
        }
    }
    if (local_4i) {
        local_4i->f00 = 0;
    }
    local_Cb = func_0075EBE7(arg0->f50);
    if (local_Cb && local_Cb->f01 == 14) {
        func_007541D4((int)local_Cb);
        arg0->f5E = 0;
    }
}

/* @draft 0x007574C3 ff7 func_007574C3 */
void func_007574C3(void)
{
    S_007575DD_m4 *local_4i;

    if (D_00E2BDB8 && D_00E2BDB8->f08) {
        local_4i = D_00E2BDB8->f08;
        func_007575B7(local_4i);
        local_4i->f04 = D_00E2BDB8;
        *(Block16 *)((char *)local_4i + 12) = *(Block16 *)((char *)D_00E2BDB8 + 12);
        *(Block16 *)((char *)local_4i + 28) = *(Block16 *)((char *)D_00E2BDB8 + 28);
        local_4i->f40 = D_00E2BDB8->f40;
        local_4i->f4C = D_00E2BDB8->f4C;
        local_4i->f3C = D_00E2BDB8->f3C;
        local_4i->f3E = D_00E2BDB8->f3E;
        local_4i->f51 |= 2;
        D_00E2BDB8->f08 = 0;
        D_00E2BDB8 = local_4i;
    }
}

/* @draft 0x007575B7 ff7 func_007575B7 */
void func_007575B7(S_007575DD_m4 *arg0)
{
    if (arg0 && !arg0->f00) {
        arg0->f00 = D_00E2AFE8;
        D_00E2AFE8 = arg0;
    }
}

/* @draft 0x007575DD ff7 func_007575DD */
void func_007575DD(void)
{
    S_007575DD_m4 *local_4i;

    if (D_00E2B0C0 && D_00E2B0C0->f08) {
        local_4i = D_00E2B0C0->f08;
        func_007575B7(local_4i);
        local_4i->f04 = D_00E2B0C0;
        *(Block16 *)((char *)local_4i + 12) = *(Block16 *)((char *)D_00E2B0C0 + 12);
        *(Block16 *)((char *)local_4i + 28) = *(Block16 *)((char *)D_00E2B0C0 + 28);
        local_4i->f40 = D_00E2B0C0->f40;
        local_4i->f4C = D_00E2B0C0->f4C;
        local_4i->f3C = D_00E2B0C0->f3C;
        local_4i->f3E = D_00E2B0C0->f3E;
        local_4i->f51 |= 2;
        D_00E2B0C0->f08 = 0;
        D_00E2B0C0 = local_4i;
    }
}

/* @draft 0x007576D1 ff7 func_007576D1 */
int func_007576D1(void)
{
    return D_00E2B0C0 ? (int)D_00E2B0C0->f08 != 0 : 0;
}

/* @draft 0x007576FF ff7 func_007576FF */
void func_007576FF(void)
{
    if (D_00E2BDB8) {
        func_0075771B(D_00E2BDB8);
    }
}

/* @draft 0x0075771B ff7 func_0075771B */
void func_0075771B(S_007575DD_m4 *arg0)
{
    func_007573AF(arg0);
    arg0->f00 = D_00E2BDBC;
    D_00E2BDBC = arg0;
    D_00E2BDB0 = func_0075EBE7(arg0->f50);
    if (D_00E2BDB0) {
        D_00E2BDB0->f24 = 0;
    }
}

/* @draft 0x0075776A ff7 func_0075776A */
void func_0075776A(void)
{
    if (D_00E2B0C0) {
        func_0075771B(D_00E2B0C0);
    }
}

/* @draft 0x00757786 ff7 func_00757786 */
void func_00757786(void)
{
    if (D_00E2BDB8 && D_00E2BDB8->f08) {
        func_0075771B(D_00E2BDB8->f08);
        D_00E2BDB8->f08 = 0;
    }
}

/* @draft 0x007577BD ff7 func_007577BD */
void func_007577BD(void)
{
    if (D_00E2B0C0 && D_00E2B0C0->f08) {
        func_0075771B(D_00E2B0C0->f08);
        D_00E2B0C0->f08 = 0;
    }
}

/* @draft 0x007577F4 ff7 func_007577F4 */
void func_007577F4(s16 arg0, s16 arg1)
{
    S_007577F4_m8 *local_8a;
    S_007575DD_m4 *local_4i;

    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
        for (local_8a = (S_007577F4_m8 *)((int)local_4i + 96); (u32)(int)local_8a < (int)local_4i + 144; local_8a++) {
            if (local_8a->f04 == arg0 && local_8a->f06 == arg1) {
                local_8a->f00 = 0;
            }
        }
    }
}

/* @draft 0x00757863 ff7 func_00757863 */
void func_00757863(void)
{
    if (D_00E2BDB8) {
        D_00E2B0C0 = D_00E2BDB8;
    }
}

/* @draft 0x0075787B ff7 func_0075787B */
void func_0075787B(void)
{
    if (D_00E2B0C0) {
        D_00E2BDB8 = D_00E2B0C0;
    }
}

/* @draft 0x00757893 ff7 func_00757893 */
S_00742DC7_m14 *func_00757893(void)
{
    return (S_00742DC7_m14 *)(D_00E2BDB8 ? (int)D_00E2BDB8 + 96 : 0);
}

/* @draft 0x007578BB ff7 func_007578BB */
int func_007578BB(void)
{
    return D_00E2B0C0 ? D_00E2B0C0->f50 : 0;
}

/* @draft 0x007578E5 ff7 func_007578E5 */
int func_007578E5(void)
{
    return D_00E2BDB8 ? D_00E2BDB8->f50 : 0;
}

/* @draft 0x0075790F ff7 func_0075790F */
S_007575DD_m4 *func_0075790F(void)
{
    return D_00E2B0C0;
}

/* @draft 0x00757919 ff7 func_00757919 */
int func_00757919(int arg0)
{
    return D_00E2BDB8 && D_00E2BDB8->f50 < 32 ? arg0 & 1 << D_00E2BDB8->f50 ? 1 : 0 : 0;
}

/* @draft 0x00757967 ff7 func_00757967 */
int func_00757967(int arg0)
{
    return D_00E2B0C0 && D_00E2B0C0->f50 < 32 ? arg0 & 1 << D_00E2B0C0->f50 ? 1 : 0 : 0;
}

/* @draft 0x007579B5 ff7 func_007579B5 */
int func_007579B5(int arg0, u8 arg1)
{
    return arg1 < 32 ? arg0 & 1 << arg1 ? 1 : 0 : 0;
}

/* @draft 0x007579F4 ff7 func_007579F4 */
int func_007579F4(void)
{
    int local_8a;
    int local_4i;

    if (D_00E2BDB8) {
        if (D_00E2BDB8->f50 != 4 && (D_00E2BDB8->f50 != 19 && (D_00E2BDB8->f50 != 41 && D_00E2BDB8->f50 != 42))) {
            local_4i = 0;
        } else {
            local_4i = 1;
        }
        local_8a = local_4i;
    } else {
        local_8a = 0;
    }
    return local_8a;
}

/* @draft 0x00757A67 ff7 func_00757A67 */
int func_00757A67(void)
{
    int local_8a;
    int local_4i;

    if (D_00E2B0C0) {
        if (D_00E2B0C0->f50 != 4 && (D_00E2B0C0->f50 != 19 && (D_00E2B0C0->f50 != 41 && D_00E2B0C0->f50 != 42))) {
            local_4i = 0;
        } else {
            local_4i = 1;
        }
        local_8a = local_4i;
    } else {
        local_8a = 0;
    }
    return local_8a;
}

/* @draft 0x00757ADA ff7 func_00757ADA */
int func_00757ADA(u8 arg0)
{
    return arg0 == 4 || (arg0 == 19 || (arg0 == 41 || arg0 == 42));
}

/* @draft 0x00757B2B ff7 func_00757B2B */
void func_00757B2B(int arg0)
{
    s16 local_8a[2];
    s16 local_4i[2];

    if (D_00E2B0C0) {
        D_00E2B0C0->f50 = arg0;
        switch (arg0) {
        case 3:
            if (!func_0075EE09()) {
                D_00E2B0C0->f08 = (S_007575DD_m4 *)&D_00E2B0C8;
            }
            local_8a[0] = 24;
            local_8a[1] = 16;
            local_4i[0] = 14;
            local_4i[1] = 31;
            D_00E2B0C0->fB8 = D_00E1D9E8;
            break;
        case 10:
            local_8a[0] = 16;
            local_8a[1] = 0;
            local_4i[0] = 15;
            local_4i[1] = 15;
            D_00E2B0C0->f58 = 128;
            D_00E2B0C0->fB8 = D_00E1D9CC;
            break;
        case 28:
            break;
        case 11:
            local_8a[0] = 0;
            local_8a[1] = 0;
            local_4i[0] = 23;
            local_4i[1] = 47;
            D_00E2B0C0->f58 = 32;
            D_00E2B0C0->fB8 = D_00E1D9E8;
            break;
        case 4:
            func_00754686(4, 0);
        default:
            local_8a[0] = 24;
            local_8a[1] = 0;
            local_4i[0] = 15;
            local_4i[1] = 15;
            D_00E2B0C0->f58 = 32;
            D_00E2B0C0->fB8 = D_00E1D9E8;
        case 5:
        case 13:
            break;
        }
        func_00753632((S_00753632_8 *)((int)D_00E2B0C0 + 144), (S_00753632_C *)(int)local_8a);
        func_0075C31A(D_00E2B0C0);
    }
}

/* @draft 0x00757CC9 ff7 func_00757CC9 */
void func_00757CC9(s16 arg0)
{
    if (D_00E2B0C0) {
        D_00E2B0C0->f40 = arg0;
        D_00E2B0C0->f4C = arg0;
        D_00E2B0C0->f3E = 0;
    }
}

/* @draft 0x00757CFE ff7 func_00757CFE */
void func_00757CFE(s16 arg0)
{
    if (D_00E2BDB8) {
        D_00E2BDB8->f40 = arg0;
        D_00E2BDB8->f4C = arg0;
        D_00E2BDB8->f3E = 0;
    }
}

/* @draft 0x00757D33 ff7 func_00757D33 */
void func_00757D33(s16 arg0)
{
    if (D_00E2B0C0) {
        D_00E2B0C0->f40 = arg0;
        D_00E2B0C0->f4C = arg0;
    }
}

/* @draft 0x00757D5C ff7 func_00757D5C */
void func_00757D5C(s16 arg0)
{
    if (D_00E2B0C0) {
        D_00E2B0C0->f40 = arg0;
        D_00E2B0C0->f3C = arg0;
        D_00E2B0C0->f4C = arg0;
        D_00E2B0C0->f3E = 0;
    }
}

/* @draft 0x00757D9E ff7 func_00757D9E */
void func_00757D9E(s16 arg0)
{
    func_00757DB7(D_00E2B0C0, arg0);
}

/* @draft 0x00757DB7 ff7 func_00757DB7 */
void func_00757DB7(S_007575DD_m4 *arg0, s16 arg1)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    if (arg0) {
        if (arg1 < 0) {
            arg1 += 0x1000;
        }
        local_4i = arg0->f3C - arg1 > 0 ? arg0->f3C - arg1 : -(arg0->f3C - arg1);
        local_8 = arg0->f3C - arg1 + 0x1000 > 0 ? arg0->f3C - arg1 + 0x1000 : -(arg0->f3C - arg1 + 0x1000);
        local_Cb = arg0->f3C - arg1 - 0x1000 > 0 ? arg0->f3C - arg1 - 0x1000 : -(arg0->f3C - arg1 - 0x1000);
        if (local_4i > local_8) {
            if (local_8 > local_Cb) {
                arg1 += 0x1000;
            } else {
                arg1 -= 0x1000;
            }
        } else if (local_4i > local_Cb) {
            arg1 += 0x1000;
        }
        arg0->f3C = D_00DEDA68 == 1 ? arg0->f3C * 7 + arg1 >> 3 : arg0->f3C * 3 + arg1 >> 2;
        if (arg0->f3C < 0) {
            arg0->f3C += 0x1000;
        } else if (arg0->f3C >= 0x1000) {
            arg0->f3C -= 0x1000;
        }
    }
}

/* @draft 0x00757F8C ff7 func_00757F8C */
void func_00757F8C(s16 arg0)
{
    func_00757DB7(D_00E2BDB8, arg0);
}

/* @draft 0x00757FA5 ff7 func_00757FA5 */
void func_00757FA5(s16 arg0)
{
    if (D_00E2B0C0) {
        D_00E2B0C0->f3E = D_00DEDA68 == 1 ? D_00E2B0C0->f51 & 1 ? D_00E2B0C0->f3E * 15 + arg0 >> 4 : D_00E2B0C0->f3E * 3 + arg0 >> 2 : D_00E2B0C0->f51 & 1 ? D_00E2B0C0->f3E * 7 + arg0 >> 3 : D_00E2B0C0->f3E + arg0 >> 1;
    }
}

/* @draft 0x00758066 ff7 func_00758066 */
s16 func_00758066(void)
{
    return D_00E2B0C0 ? D_00E2B0C0->f3C + D_00E2B0C0->f3E : 0;
}

/* @draft 0x0075809C ff7 func_0075809C */
s16 func_0075809C(void)
{
    return D_00E2BDB8 ? D_00E2BDB8->f3C + D_00E2BDB8->f3E : 0;
}

/* @draft 0x007580D2 ff7 func_007580D2 */
void func_007580D2(int arg0)
{
    if (D_00E2B0C0) {
        D_00E2B0C0->f10 += arg0;
    }
}

/* @draft 0x007580F4 ff7 func_007580F4 */
int func_007580F4(void)
{
    return D_00E2B0C0 ? D_00E2B0C0->f51 & 1 ? 1 : 0 : 0;
}

/* @draft 0x00758127 ff7 func_00758127 */
int func_00758127(void)
{
    return D_00E2BDB8 ? D_00E2BDB8->f51 & 1 ? 1 : 0 : 0;
}

/* @draft 0x0075815A ff7 func_0075815A */
void func_0075815A(int arg0)
{
    if (D_00E2BDB8) {
        if (arg0) {
            D_00E2BDB8->f51 |= 0x80;
        } else {
            D_00E2BDB8->f51 &= 0x7f;
        }
    }
}

/* @draft 0x00758198 ff7 func_00758198 */
int func_00758198(void)
{
    return D_00E2BDB8 ? D_00E2BDB8->f51 & 0x80 ? 1 : 0 : 0;
}

/* @draft 0x007581CE ff7 func_007581CE */
int func_007581CE(void)
{
    return D_00E2BDB8 ? D_00E2BDB8->f42 : 0;
}

/* @draft 0x007581F7 ff7 func_007581F7 */
int func_007581F7(int arg0)
{
    S_007575DD_m4 *local_4i;

    for (local_4i = D_00E2AFE8; local_4i && local_4i->f50 != arg0; local_4i = local_4i->f00) {
    }
    if (local_4i) {
        D_00E2B0C0 = local_4i;
    }
    return (int)local_4i != 0;
}

/* @draft 0x0075823E ff7 func_0075823E */
void func_0075823E(void)
{
    if (D_00E2BDB8 && D_00E2BDB8->f04) {
        D_00E2B0C0 = D_00E2BDB8->f04;
    }
}

/* @draft 0x00758266 ff7 func_00758266 */
int func_00758266(void)
{
    return D_00E2BDB8 && (D_00E2B0C0 && ((int)D_00E2BDB8 != (int)D_00E2B0C0 && !(D_00E2B0C0->f51 & 0x10)));
}

/* @draft 0x007582B2 ff7 func_007582B2 */
void func_007582B2(u8 arg0)
{
    if (D_00E2BDB8) {
        D_00E2BDB8->f50 = arg0;
    }
}

/* @draft 0x007582CB ff7 func_007582CB */
void func_007582CB(int arg0)
{
    if (D_00E2BDB8) {
        D_00E2BDB8->f4A = arg0;
    }
}

/* @draft 0x007582E6 ff7 func_007582E6 */
int func_007582E6(void)
{
    return D_00E2BDB8 ? D_00E2BDB8->f4A & 0x1f : 0;
}

/* @draft 0x00758312 ff7 func_00758312 */
int func_00758312(void)
{
    return D_00E2BDB8 ? D_00E2BDB8->f4A >> 9 & 0x1f : 0;
}

/* @draft 0x00758341 ff7 func_00758341 */
int func_00758341(void)
{
    return D_00E2BDB8 ? D_00E2BDB8->f4A >> 15 & 1 : 0;
}

/* @draft 0x00758370 ff7 func_00758370 */
int func_00758370(void)
{
    return D_00E2BDB8 ? D_00E2BDB8->f4A >> 5 & 7 : 0;
}

/* @draft 0x0075839F ff7 func_0075839F */
void func_0075839F(S_007583B7_C *arg0)
{
    func_007583B7(D_00E2B0C0, arg0);
}

/* @draft 0x007583B7 ff7 func_007583B7 */
void func_007583B7(S_007575DD_m4 *arg0, S_007583B7_C *arg1)
{
    if (arg1 && arg0) {
        func_007463C2(arg1);
        if (arg0->f51 & 0x80) {
            arg0->f0C = arg1->f00;
            arg0->f14 = arg1->f08;
        } else {
            *(Block16 *)((char *)arg0 + 12) = *(Block16 *)arg1;
            arg0->f10 += func_00758495(arg0->f4A, arg0->f50);
        }
        arg0->f42 = arg1->f04;
        if (arg0->f0C != arg0->f1C || arg0->f14 != arg0->f24) {
            arg0->f51 |= 1;
        } else {
            arg0->f51 &= 0xfe;
        }
    }
}

/* @draft 0x00758495 ff7 func_00758495 */
int func_00758495(int arg0, u8 arg1)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int unused_8n;
    int local_4i;

    arg0 &= 0x1f;
    switch ((u32)arg1) {
    case 8:
        return -15;
        break;
    case 13:
        return -240;
        break;
    case 25:
        return 0;
        break;
    case 19:
        if ((arg0 >= 3 && arg0 <= 6) || arg0 == 26) {
            if (D_00E2BDB8->f51 & 1) {
                if (D_00E2B198 < 0) {
                    if (D_00E2B198 + 20 > 0) {
                        local_Cg = 0;
                    } else {
                        local_Cg = D_00E2B198 + 20;
                    }
                    D_00E2B198 = local_Cg;
                }
            } else {
                if (arg0 != 4 && arg0 != 6) {
                    local_10e = -250;
                } else {
                    local_10e = -50;
                }
                local_4i = local_10e;
                if (D_00E2B198 > local_4i) {
                    D_00E2B198 -= 10;
                } else if (D_00E2B198 < local_4i - 20) {
                    D_00E2B198 = local_4i;
                }
            }
            return D_00E2B198;
            break;
        }
        D_00E2B198 = 0;
    default:
        if (arg0 != 1 && arg0 != 25) {
            if (arg0 != 4 && arg0 != 7) {
                local_14g = 0;
            } else {
                local_14g = -64;
            }
            local_18 = local_14g;
        } else {
            local_18 = -192;
        }
        return local_18;
    }
}

/* @draft 0x00758615 ff7 func_00758615 */
void func_00758615(S_007583B7_C *arg0)
{
    func_007583B7(D_00E2BDB8, arg0);
}

/* @draft 0x0075862D ff7 func_0075862D */
void func_0075862D(S_007583B7_C *arg0)
{
    func_007583B7(D_00E2BDB8, arg0);
    if (D_00E2BDB8) {
        *(Block16 *)((char *)D_00E2BDB8 + 28) = *(Block16 *)((char *)D_00E2BDB8 + 12);
    }
}

/* @draft 0x00758675 ff7 func_00758675 */
void func_00758675(S_007583B7_C *arg0)
{
    int local_4i;

    local_4i = func_007582E6();
    func_007583B7(D_00E2BDB8, arg0);
    if (local_4i == 1 || local_4i == 25) {
        D_00E2BE3C = 30;
    } else if (local_4i == 2 || local_4i == 12) {
        D_00E2BE3C = 0;
    }
    if (!(D_00E2BDB8->f51 & 0x80) && D_00E2BE3C) {
        D_00E2BE3C -= D_00E2BDB8->f51 & 1 ? 1 : 0;
        if (D_00E2BE38) {
            if (D_00E2BDB8->f10 > D_00E2BDB8->f20 ^ D_00E2BE38 > 0) {
                D_00E2BE38 = 0;
                D_00E2BDB8->f10 = D_00E2BDB8->f20;
            } else if (D_00E2BDB8->f51 & 1) {
                if (D_00E2BDB8->f10 > D_00E2BDB8->f20) {
                    if (D_00E2BDB8->f10 - D_00E2BDB8->f20 > D_00E2BE38) {
                        D_00E2BDB8->f10 = D_00E2BDB8->f20 + D_00E2BE38;
                        D_00E2BE38 *= 2;
                    } else {
                        D_00E2BE38 = 0;
                    }
                } else if (D_00E2BDB8->f10 - D_00E2BDB8->f20 < D_00E2BE38) {
                    D_00E2BDB8->f10 = D_00E2BDB8->f20 + D_00E2BE38;
                    D_00E2BE38 *= 2;
                } else {
                    D_00E2BE38 = 0;
                }
            } else {
                D_00E2BDB8->f10 = D_00E2BDB8->f20;
            }
        } else if (D_00E2BDB8->f10 - D_00E2BDB8->f20 < -50) {
            D_00E2BDB8->f10 = D_00E2BDB8->f20;
            D_00E2BE38 = -1;
        } else if (D_00E2BDB8->f10 - D_00E2BDB8->f20 > 50) {
            D_00E2BDB8->f10 = D_00E2BDB8->f20;
            D_00E2BE38 = 1;
        }
    } else {
        D_00E2BE38 = 0;
        D_00E2BE3C = 0;
    }
}

/* @draft 0x007588B2 ff7 func_007588B2 */
void func_007588B2(int arg0)
{
    if (D_00E2BDB8) {
        D_00E2BDB8->f10 = arg0;
    }
}

/* @draft 0x007588CB ff7 func_007588CB */
void func_007588CB(int arg0)
{
    if (D_00E2BDB8) {
        D_00E2BDB8->f10 = arg0;
        D_00E2BDB8->f51 |= 4;
    }
}

/* @draft 0x007588F8 ff7 func_007588F8 */
void func_007588F8(s16 arg0)
{
    if (D_00E2BDB8) {
        D_00E2BDB8->f4E = arg0;
    }
}

/* @draft 0x00758913 ff7 func_00758913 */
void func_00758913(int arg0)
{
    if (arg0 && D_00E2B0C0) {
        *(Block16 *)arg0 = *(Block16 *)((char *)D_00E2B0C0 + 12);
    }
}

/* @draft 0x00758948 ff7 func_00758948 */
void func_00758948(int arg0)
{
    if (arg0 && D_00E2BDB8) {
        *(Block16 *)arg0 = *(Block16 *)((char *)D_00E2BDB8 + 12);
    }
}

/* @draft 0x0075897D ff7 func_0075897D */
void func_0075897D(int arg0)
{
    if (arg0 && D_00E2B0C0) {
        *(Block16 *)arg0 = *(Block16 *)((char *)D_00E2B0C0 + 28);
    }
}

/* @draft 0x007589B2 ff7 func_007589B2 */
void func_007589B2(int arg0)
{
    if (arg0 && D_00E2BDB8) {
        *(Block16 *)arg0 = *(Block16 *)((char *)D_00E2BDB8 + 28);
    }
}

/* @draft 0x007589E7 ff7 func_007589E7 */
void func_007589E7(void)
{
    if (D_00E2B0C0) {
        if (D_00E2B0C0->f51 & 4) {
            D_00E2B0C0->f0C = D_00E2B0C0->f1C;
            D_00E2B0C0->f14 = D_00E2B0C0->f24;
        } else {
            *(Block16 *)((char *)D_00E2B0C0 + 12) = *(Block16 *)((char *)D_00E2B0C0 + 28);
        }
        D_00E2B0C0->f51 &= 0xfe;
    }
}

/* @draft 0x00758A65 ff7 func_00758A65 */
void func_00758A65(void)
{
    if (D_00E2BDB8) {
        if (D_00E2BDB8->f51 & 4) {
            D_00E2BDB8->f0C = D_00E2BDB8->f1C;
            D_00E2BDB8->f14 = D_00E2BDB8->f24;
        } else {
            *(Block16 *)((char *)D_00E2BDB8 + 12) = *(Block16 *)((char *)D_00E2BDB8 + 28);
        }
        D_00E2BDB8->f51 &= 0xfe;
    }
}

/* @draft 0x00758AE3 ff7 func_00758AE3 */
void func_00758AE3(void)
{
    if (D_00E2BDB8) {
        D_00E2BDB8->f51 &= 0xfd;
    }
}

/* @draft 0x00758B05 ff7 func_00758B05 */
void func_00758B05(u8 arg0)
{
    if (D_00E2B0C0) {
        D_00E2B0C0->f5D = arg0;
    }
}

/* @draft 0x00758B1E ff7 func_00758B1E */
int func_00758B1E(void)
{
    int local_4i;

    local_4i = 0;
    local_4i = func_00758B43();
    if (local_4i) {
        func_007589E7();
    }
    return local_4i;
}

/* @draft 0x00758B43 ff7 func_00758B43 */
int func_00758B43(void)
{
    int local_8a;
    S_007575DD_m4 *local_4i;

    local_8a = 0;
    local_4i = 0;
    if (D_00E2B0C0 && (D_00E2B0C0->f50 != 13 || func_007434F0())) {
        for (local_4i = D_00E2AFE8; local_4i && (local_8a = func_00758BD1(D_00E2B0C0, local_4i)) == 0; local_4i = local_4i->f00) {
        }
        if (local_4i) {
            D_00E2B0C0->f04 = local_4i;
        }
    }
    return (int)(local_8a < 2 ? local_4i : 0);
}

/* @draft 0x00758BD1 ff7 func_00758BD1 */
int func_00758BD1(S_007575DD_m4 *arg0, S_007575DD_m4 *arg1)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_4i = 0;
    if (arg0 && (arg1 && ((int)arg0 != (int)arg1 && (!(arg0->f51 & 0x80) && (!(arg1->f51 & 0x80) && (arg0->f50 < 26 && (arg1->f50 < 26 && (arg1->f50 != 21 && (arg1->f50 != 22 && arg1->f50 != 23))))))))) {
        local_Ci = arg1->f0C - arg0->f0C;
        if (local_Ci > 0x24000) {
            local_Ci -= 0x48000;
        } else if (local_Ci < -0x24000) {
            local_Ci += 0x48000;
        }
        local_10a = arg1->f14 - arg0->f14;
        if (local_10a > 0x1c000) {
            local_10a -= 0x38000;
        } else if (local_10a < -0x1c000) {
            local_10a += 0x38000;
        }
        if (local_Ci > 0) {
            local_14c = local_Ci;
        } else {
            local_14c = -local_Ci;
        }
        if (local_14c < 0x400) {
            if (local_10a > 0) {
                local_18e = local_10a;
            } else {
                local_18e = -local_10a;
            }
            if (local_18e < 0x400) {
                if (local_Ci > 0) {
                    local_1Cg = local_Ci;
                } else {
                    local_1Cg = -local_Ci;
                }
                if (local_10a > 0) {
                    local_20f = local_10a;
                } else {
                    local_20f = -local_10a;
                }
                local_8h = local_1Cg + local_20f;
                local_Ci = local_Ci + 0x400 >> 8;
                local_10a = local_10a + 0x400 >> 8;
                if (local_Ci >= 0 && (local_Ci < 8 && (local_10a >= 0 && local_10a < 8))) {
                    if (!(*(u8 *)((char *)D_0095F470 + arg0->f50 * 8 + local_10a) >> local_Ci & 1) && !(*(u8 *)((char *)D_0095F470 + arg1->f50 * 8 + (7 - local_10a)) >> 7 - local_Ci & 1)) {
                        local_24i = 0;
                    } else {
                        local_24i = 1;
                    }
                    local_4i = local_24i;
                    if (local_4i) {
                        local_Ci = arg1->f0C - arg0->f1C;
                        if (local_Ci > 0x24000) {
                            local_Ci -= 0x48000;
                        } else if (local_Ci < -0x24000) {
                            local_Ci += 0x48000;
                        }
                        local_10a = arg1->f14 - arg0->f24;
                        if (local_10a > 0x1c000) {
                            local_10a -= 0x38000;
                        } else if (local_10a < -0x1c000) {
                            local_10a += 0x38000;
                        }
                        if (local_Ci > 0) {
                            local_28k = local_Ci;
                        } else {
                            local_28k = -local_Ci;
                        }
                        if (local_28k + (local_10a > 0 ? local_10a : -local_10a) <= local_8h) {
                            local_4i = 2;
                        }
                    }
                }
            }
        }
    }
    return local_4i;
}

/* @draft 0x00758EDA ff7 func_00758EDA */
S_007575DD_m4 *func_00758EDA(void)
{
    return D_00E2B0C0 ? D_00E2B0C0->f04 : 0;
}

/* @draft 0x00758F02 ff7 func_00758F02 */
void func_00758F02(void)
{
    if (D_00E2BDB8) {
        D_00E2BDB8->f51 |= 2;
    }
}

/* @draft 0x00758F24 ff7 func_00758F24 */
void func_00758F24(S_007480BC_m4 *arg0)
{
    s16 local_18i;
    S_007575DD_m4 *local_14d;
    s16 local_10c;
    int local_Ci[2];
    S_007575DD_m4 *local_4i;

    local_14d = 0;
    for (local_4i = D_00E2AFE8; local_4i; local_14d = local_4i, local_4i = local_4i->f00) {
        if ((int)local_4i != (int)D_00E2BDB8) {
            func_007462F4((S_007480BC_mEC *)((int)local_4i + 12), (S_007462F4_C *)(int)local_Ci, (s16 *)(int)&local_10c, (s16 *)(int)&local_18i);
            if (local_10c == arg0->f10 && local_18i == arg0->f12) {
                func_00742DC7(arg0, (int)local_Ci, (S_00742DC7_m14 *)((int)local_4i + 96), (s16 *)((int)local_4i + 66), 0, (s16 *)((int)local_4i + 74), local_4i->f50);
                if (!(local_4i->f51 & 0x80)) {
                    local_4i->f10 = local_4i->f42 + func_00758495(local_4i->f4A, local_4i->f50);
                }
                local_4i->f51 |= 2;
            }
        }
    }
    func_0074C3A8(arg0);
    func_0074CCBE(arg0);
}

/* @draft 0x00759037 ff7 func_00759037 */
void func_00759037(int arg0, int arg1)
{
    if (D_00E2B0C0 && (arg0 || arg1)) {
        D_00E2B0C0->f0C += arg0;
        D_00E2B0C0->f14 += arg1;
        if (D_00E2B0C0->f0C < 0) {
            D_00E2B0C0->f0C += 0x48000;
        }
        if (D_00E2B0C0->f0C >= 0x48000) {
            D_00E2B0C0->f0C -= 0x48000;
        }
        if (D_00E2B0C0->f14 < 0) {
            D_00E2B0C0->f14 += 0x38000;
        }
        if (D_00E2B0C0->f14 >= 0x38000) {
            D_00E2B0C0->f14 -= 0x38000;
        }
        D_00E2B0C0->f51 |= 1;
    }
}

/* @draft 0x00759125 ff7 func_00759125 */
void func_00759125(s16 arg0, s16 arg1, s16 arg2)
{
    D_00E2B19C = arg0;
    D_00E2B1A0 = arg1;
    D_00E2B1A4 = arg2;
}

/* @draft 0x0075914A ff7 func_0075914A */
int func_0075914A(int arg0, int arg1)
{
    float local_C0c[3];
    float local_B4p;
    int local_B0a;
    int local_ACa[2];
    float local_A4o;
    float local_A0l;
    int local_9Cf;
    float local_98a;
    int local_94n;
    s16 local_90o[2];
    s16 local_8Co[2];
    int local_88m[16];
    s16 local_48;
    int local_44l[17];

    local_90o[0] = 0;
    local_90o[1] = 0;
    local_8Co[0] = 0;
    local_8Co[1] = 0;
    func_007434FA((int)local_90o);
    local_94n = (D_00DD7EE0 >> 1) + D_00E1DA0C;
    local_A0l = (float)arg0;
    local_9Cf = 0;
    local_98a = (float)arg1;
    func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_44l);
    func_0067C95F((int)local_44l, (int)local_88m);
    func_0066C8B0((int)local_88m, (int)&local_A0l, (int)local_C0c);
    func_0066C9BD((int)local_44l, (int)&local_A0l, (int)local_ACa);
    local_B0a = (int)local_A4o >> 2;
    local_48 = (int)(local_C0c[0] / local_B4p);
    local_48 = local_48 >= local_94n ? local_48 - local_94n : local_94n - local_48;
    local_B0a -= func_007436AD();
    local_B0a = local_B0a > 0 ? (local_B0a * local_B0a >> 12) + (local_48 * local_48 >> 10) : 0;
    return local_B0a >> 2;
}

/* @draft 0x007592DD ff7 func_007592DD */
void func_007592DD(S_007592DD_8 *arg0)
{
    if (arg0) {
        arg0->f00 = D_00E2BE30;
        arg0->f02 = 0;
        arg0->f04 = D_00E2BE34;
    }
}

/* @draft 0x0075930C ff7 func_0075930C */
void func_0075930C(void)
{
    S_007575DD_m4 *local_4i;

    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
        func_0075938F(local_4i);
    }
    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
        local_4i->f51 &= 0xf8;
        D_00E2BDB0 = func_0075EBE7(local_4i->f50);
        if (D_00E2BDB0) {
            D_00E2BDB0->f24 = 0;
        }
    }
}

/* @draft 0x0075938F ff7 func_0075938F */
void func_0075938F(S_007575DD_m4 *arg0)
{
    if (arg0->f04 && (arg0->f51 & 1 || arg0->f04->f51 & 1)) {
        arg0->f04 = 0;
    }
    *(Block16 *)((char *)arg0 + 28) = *(Block16 *)((char *)arg0 + 12);
}

/* @draft 0x007593EA ff7 func_007593EA */
void func_007593EA(void)
{
    S_007575DD_m4 *local_4i;

    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
        func_0075943F(local_4i);
    }
    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
        func_00759D24(local_4i);
    }
}

/* @draft 0x0075943F ff7 func_0075943F */
void func_0075943F(S_007575DD_m4 *arg0)
{
    int local_50i;
    int local_4Cm;
    int local_48g;
    int unused_44b;
    int local_40f;
    S_0075426A_8 *local_3C;
    S_0075943F_m38 *local_38f;
    int local_34;
    int local_30e;
    int local_2Ce;
    int local_28c;
    S_0075426A_8 *local_24p;
    s16 local_20p[2];
    s16 local_1Cd;
    int local_18n;
    s16 local_14o;
    int local_10l[2];
    int local_8i;
    int unused_4m;

    if (arg0->f51 & 8) {
        arg0->f51 &= 0xfd;
    }
    if (arg0 && (D_00E2BDB8 && arg0->f51 & 2)) {
        local_24p = func_0075EBE7(arg0->f50);
        if (!local_24p) {
            arg0->f51 &= 0xfd;
        } else {
            local_3C = 0;
            if (arg0->f08 && (local_3C = func_0075EBE7(arg0->f08->f50)) == 0) {
                arg0->f08->f51 &= 0xfd;
            } else {
                local_30e = 0;
                if (arg0->f5D) {
                    local_14o = arg0->f5D > 0 ? arg0->f5D : 0;
                } else {
                    local_18n = arg0->f0C - arg0->f1C > 0 ? arg0->f0C - arg0->f1C : -(arg0->f0C - arg0->f1C);
                    if (local_18n >= 0x24000) {
                        local_18n = 0x48000 - local_18n;
                    }
                    local_28c = arg0->f14 - arg0->f24 > 0 ? arg0->f14 - arg0->f24 : -(arg0->f14 - arg0->f24);
                    if (local_28c >= 0x1c000) {
                        local_28c = 0x38000 - local_28c;
                    }
                    local_30e = local_18n * local_18n + local_28c * local_28c;
                    local_14o = local_30e >= 100;
                    if (arg0->f50 == 6) {
                        arg0->f58 = ((int)arg0 == (int)D_00E2BDB8) * 32;
                        local_14o = local_30e ? func_00759C5E((u8 *)((int)arg0 + 83)) : 0;
                    } else {
                        if (func_007579B5(0x2000, arg0->f50)) {
                            arg0->f58 = (local_30e > 0) * 32;
                        }
                    }
                }
                local_24p->f01 = 0;
                if (local_14o >= local_24p->f04) {
                    local_14o = local_24p->f04 - 1;
                }
                if (arg0->f53 >= *(int *)((char *)local_24p->f3C[local_14o] + 4)) {
                    arg0->f53 = arg0->f51 & 0x20 ? *(int *)((char *)local_24p->f3C[local_14o] + 4) - 1 : 0;
                }
                local_34 = 0;
                local_18n = local_34;
                local_2Ce = 0;
                local_1Cd = 0;
                local_20p[1] = local_1Cd;
                local_20p[0] = local_20p[1];
                if (arg0->f51 & 0x80 && (int)arg0 == (int)D_00E2BDB8) {
                    local_24p->f54 = (float)(D_00E2B19C - 64);
                    local_24p->f58 = 0.0f;
                    local_24p->f5C = 0.0f;
                    local_24p->f48 = 0.0f;
                    local_24p->f4C = (float)(arg0->f10 - D_00DD7FEC);
                    local_24p->f50 = 0.0f;
                    local_20p[1] = D_00E2B1A0 + arg0->f3C + arg0->f3E;
                    local_1Cd = D_00E2B1A4;
                } else {
                    func_007465EB((int)local_10l);
                    local_18n = arg0->f0C - local_10l[0];
                    if (local_18n < -0x24000) {
                        local_18n += 0x48000;
                    } else if (local_18n >= 0x24000) {
                        local_18n -= 0x48000;
                    }
                    local_24p->f48 = (float)local_18n;
                    local_34 = arg0->f14 - local_8i;
                    if (local_34 < -0x1c000) {
                        local_34 += 0x38000;
                    } else if (local_34 >= 0x1c000) {
                        local_34 -= 0x38000;
                    }
                    local_24p->f50 = (float)local_34;
                    if ((int)arg0 != (int)D_00E2BDB8) {
                        local_2Ce = func_0075914A(local_18n, local_34);
                    }
                    local_28c = arg0->f10 - D_00DD7FEC + arg0->f44;
                    local_24p->f4C = (float)(local_28c - local_2Ce);
                    local_24p->f54 = -64.0f;
                    local_24p->f58 = (float)(arg0->f3C + arg0->f3E >> 4);
                    local_24p->f5C = 0.0f;
                }
                if (local_3C) {
                    local_3C->f48 = local_24p->f48;
                    local_3C->f4C = local_24p->f4C;
                    local_3C->f50 = local_24p->f50;
                    local_3C->f54 = local_24p->f54;
                    local_3C->f58 = local_24p->f58;
                    local_3C->f5C = local_24p->f5C;
                }
                if (arg0->f50 == 6) {
                    local_40f = arg0->f53;
                    if (D_00E2BDB8->f50 == 6 && D_00E2BDB8->f51 & 1) {
                        func_0074996E((S_0074996E_8 *)(int)&local_50i);
                        D_00E2BE30 = D_00E2BE30 * 3 - func_00749F69(local_48g, -local_4Cm) >> 2;
                        D_00E2BE34 = D_00E2BE34 * 3 - func_00749F69(local_50i, -local_4Cm) >> 2;
                    }
                    local_20p[0] = D_00E2BE30;
                    local_1Cd = D_00E2BE34;
                    func_0075426A(local_24p, arg0, local_14o, local_40f, (S_007436CE_C *)(int)local_20p);
                } else {
                    func_0075426A(local_24p, arg0, local_14o, arg0->f53, (S_007436CE_C *)(int)local_20p);
                }
                if (local_3C) {
                    if (arg0->f50 == 3) {
                        if (arg0->f08) {
                            func_0075426A(local_3C, 0, 0, arg0->f08->f53, (S_007436CE_C *)(int)local_20p);
                        }
                    } else {
                        func_0075426A(local_3C, 0, local_14o ? 3 : 2, arg0->f53, (S_007436CE_C *)(int)local_20p);
                    }
                }
                func_00750ED8(arg0, arg0->f51 & 1 ? 1 : 0);
                if (arg0->f58 >> 4) {
                    arg0->f59 += D_00DEDA68;
                    arg0->f53 += arg0->f59 / (arg0->f58 >> 4);
                    arg0->f59 = arg0->f59 % (arg0->f58 >> 4);
                }
                if (arg0->f50 == 3) {
                    if (arg0->f51 & 0x80) {
                        arg0->f58 = 32;
                    } else if (arg0->f58) {
                        arg0->f58++;
                    }
                    if (local_30e >= 200 && arg0->f08) {
                        arg0->f08->f53++;
                        if (arg0->f08->f53 >= *(int *)((char *)local_24p->f3C[local_14o] + 4)) {
                            arg0->f08->f53 = 0;
                        }
                    }
                } else if (arg0->f50 == 5) {
                    if ((int)arg0 == (int)D_00E2BDB8) {
                        arg0->f58 = 32;
                    } else if (arg0->f58) {
                        arg0->f58++;
                    }
                }
                local_38f = (S_0075943F_m38 *)((int)arg0 + 144);
                local_1Cd = 0;
                local_20p[0] = local_1Cd;
                if (arg0->f50 == 3) {
                    local_20p[0] = 0xfff6;
                    local_1Cd = 80;
                } else if (arg0->f50 == 11) {
                    local_1Cd = 0xfe98;
                }
                func_00749EC0((P_009E5084 *)(int)local_20p, arg0->f3C + arg0->f3E + func_007434D9() * 4);
                local_38f->f1E = local_18n + local_20p[0];
                arg0->f48 = arg0->f42 - local_2Ce;
                local_38f->f26 = local_34 + local_1Cd;
            }
        }
    }
}

/* @draft 0x00759C5E ff7 func_00759C5E */
int func_00759C5E(u8 *arg0)
{
    int local_8a;
    int local_4i;

    local_4i = D_00E2BE40;
    local_8a = func_007582E6();
    switch (D_00E2BE40) {
    case 1:
        if (local_8a == 11) {
            D_00E2BE40 = 2;
        }
        break;
    case 2:
        if (*arg0 > 5) {
            D_00E2BE40 = 3;
        }
        break;
    case 3:
        if (local_8a != 4 && local_8a != 11) {
            D_00E2BE40 = 4;
        }
        break;
    case 4:
        if (*arg0 > 5) {
            D_00E2BE40 = 1;
        }
        break;
    default:
        D_00E2BE40 = 1;
    }
    if (D_00E2BE40 != local_4i) {
        *arg0 = 0;
    }
    return D_00E2BE40;
}

/* @draft 0x00759D24 ff7 func_00759D24 */
void func_00759D24(S_007575DD_m4 *arg0)
{
    if (arg0 && (D_00E2BDB8 && (arg0->f51 & 2 && ((((func_007579B5(7, arg0->f50) && (arg0->f5D < 2 || arg0->f5D > 5)) || func_00757ADA(arg0->f50)) && (((int)arg0 != (int)D_00E2BDB8 || !D_00E2BE38) && 0x311b6f05 >> (arg0->f4A & 0x1f) & 1)) || (arg0->f50 == 3 || arg0->f50 == 11))))) {
        func_0075405A(arg0);
    }
}

/* @draft 0x00759DE5 ff7 func_00759DE5 */
void func_00759DE5(int arg0)
{
    int local_4i;

    D_00E2AFA0 = arg0;
    D_00E2BDF8 = (u16 *)(arg0 + 0x400);
    D_00E2B0C4 = (P_00E2B0C4 *)D_00E2BDD8;
    D_00E2BDC8[0] = (int)&D_00DB1EC4[0];
    D_00E2BDD4 = (int)&D_00E2AFA8[0];
    D_00E2BDD0 = D_00E2BDD4;
    D_00E2BDCC = D_00E2BDD0;
    D_00E2BDB4 = 0;
    D_00E2BE44 = 0;
    D_00E2BDC4 = D_00E2BE44;
    D_00E2B1A8 = D_00E2BDC4;
    for (local_4i = 0; local_4i < 64; local_4i++) {
        D_00E2AFA8[local_4i] = 0;
    }
    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00E2BE00[local_4i].f08 = 0;
        D_00E2BE00[local_4i].f04 = 0;
        D_00E2BE00[local_4i].f00 = 0;
    }
    D_00E2B194 = 0;
    D_00E2B190[0] = D_00E2B194;
    D_00E2B18C = 0;
    D_00E2B188[0] = D_00E2B18C;
    D_00E2AFF8 = 0;
    D_00E2AFF4 = D_00E2AFF8;
    D_00E2AFF0 = D_00E2AFF4;
}

/* @draft 0x00759F1C ff7 func_00759F1C */
void func_00759F1C(int arg0)
{
    if (D_00E2BDB8) {
        if (arg0) {
            D_00E2BDB8->f51 |= 0x10;
        } else {
            D_00E2BDB8->f51 &= 0xef;
        }
    }
}

/* @draft 0x00759F5A ff7 func_00759F5A */
void func_00759F5A(int arg0)
{
    if (D_00E2B0C0 && !(D_00E2B0C0->f51 & 0x10)) {
        func_00759FE1(arg0 & 0xff, (arg0 - 2 < 0 ? 0 : arg0 - 2) > 3 ? 3 : arg0 - 2 < 0 ? 0 : arg0 - 2);
    }
}

/* @draft 0x00759FE1 ff7 func_00759FE1 */
void func_00759FE1(int arg0, int arg1)
{
    int local_10i;
    int local_Cd;
    S_00759FE1_m8 *local_8e;
    S_00759FE1_m4 *local_4i;

    local_Cd = 0;
    if (D_00E2B0C0 && (D_00E2B0C0->f57 < arg1 || ((D_00E2B0C0->f57 == arg1 && arg1 == 3) || !D_00E2B0C0->f46))) {
        if (D_00E2B0C0->f54 >= 4) {
            func_00742B60(65);
        }
        if (D_00E2B0C0->f46) {
            local_8e = (S_00759FE1_m8 *)((int)D_00E2B0C0 + D_00E2B0C0->f54 * 4 + 44);
            D_00E2B0C0->f54++;
            local_8e->f00 = D_00E2B0C0->f46;
            local_8e->f02 = D_00E2B0C0->f56;
            local_8e->f03 = D_00E2B0C0->f57;
            local_Cd = 1;
        }
        local_4i = (S_00759FE1_m4 *)(D_00E2AFA0 + 512);
        for (local_10i = 64; local_10i && local_4i->f00 != arg0; local_10i >>= 1) {
            if (local_4i->f00 < arg0) {
                *(int *)&local_4i += local_10i * 4;
            } else {
                *(int *)&local_4i -= local_10i * 4;
            }
        }
        if (local_4i->f00 == arg0) {
            D_00E2B0C0->f46 = local_4i->f02;
            D_00E2B0C0->f57 = arg1;
        } else {
            D_00E2B0C0->f46 = 0;
            D_00E2B0C0->f57 = 0;
        }
        if (local_Cd && !D_00E2B0C0->f46) {
            D_00E2B0C0->f54--;
            local_8e = (S_00759FE1_m8 *)((int)D_00E2B0C0 + D_00E2B0C0->f54 * 4 + 44);
            D_00E2B0C0->f46 = local_8e->f00;
            D_00E2B0C0->f56 = local_8e->f02;
            D_00E2B0C0->f57 = local_8e->f03;
        }
    }
}

/* @draft 0x0075A1C4 ff7 func_0075A1C4 */
void func_0075A1C4(int arg0, int arg1)
{
    func_007581F7(arg0);
    if (D_00E2B0C0 && !(D_00E2B0C0->f51 & 0x10)) {
        func_00759FE1(arg0 * 256 & 0x3f00 | 0x4000 | arg1 & 0xff, (arg1 - 2 < 0 ? 0 : arg1 - 2) > 3 ? 3 : arg1 - 2 < 0 ? 0 : arg1 - 2);
    }
}

/* @draft 0x0075A26C ff7 func_0075A26C */
void func_0075A26C(int arg0)
{
    D_00E2B0C0 = (S_007575DD_m4 *)&D_00E2B000;
    if (arg0 == 1) {
        D_00E2BDC4 = 1;
    }
    func_00759FE1(arg0 & 0xff, (arg0 - 2 < 0 ? 0 : arg0 - 2) > 3 ? 3 : arg0 - 2 < 0 ? 0 : arg0 - 2);
}

/* @draft 0x0075A2F2 ff7 func_0075A2F2 */
void func_0075A2F2(s16 arg0, s16 arg1)
{
    s16 local_8a;
    s16 local_4i;

    D_00E2B0C0 = (S_007575DD_m4 *)&D_00E2B000;
    func_007462F4((S_007480BC_mEC *)((int)D_00E2BDB8 + 12), 0, (s16 *)(int)&local_4i, (s16 *)(int)&local_8a);
    func_00759FE1((local_8a * 36 + local_4i) * 16 & 0x3ff0 | 0x8000 | arg0 + arg1 * 5 & 0xf, 3);
}

/* @draft 0x0075A357 ff7 func_0075A357 */
void func_0075A357(void)
{
    S_007575DD_m4 *local_4i;

    D_00E2BDB4 = (S_007575DD_m4 *)&D_00E2B000;
    D_00E2B0C0 = (S_007575DD_m4 *)&D_00E2B000;
    func_0075A3BA((S_007575DD_m4 *)&D_00E2B000);
    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
        D_00E2B0C0 = local_4i;
        D_00E2BDB4 = D_00E2B0C0;
        func_0075A3BA(local_4i);
    }
}

/* @draft 0x0075A3BA ff7 func_0075A3BA */
void func_0075A3BA(S_007575DD_m4 *arg0)
{
    u16 local_8a;
    int local_4i;

    D_00E2B1A8 = 0;
    if (D_00E2BDB4->f46) {
        local_4i = 0;
        while (!local_4i) {
            local_8a = D_00E2BDF8[D_00E2BDB4->f46];
            D_00E2BDB4->f46++;
            if (local_8a < 256) {
                func_0075A4E6(local_8a);
            } else if (local_8a < 512) {
                func_0075AE7B(local_8a);
            } else if (local_8a < 768) {
                local_4i = func_0075AF09(local_8a);
            } else {
                local_4i = func_0075B14C(local_8a);
            }
        }
    }
    func_00757D9E(arg0->f40);
    if (arg0->f04 && (!D_00E2BDC4 && func_00743676())) {
        func_0075A1C4(arg0->f04->f50, func_0070E879() & 0x20 ? 4 : 3);
    }
}

/* @draft 0x0075A4E6 ff7 func_0075A4E6 */
void func_0075A4E6(u16 arg0)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    S_007575DD_m4 *local_Ch;
    int local_8g;
    int local_4i;

    switch (arg0) {
    case 21:
        D_00E2B0C4->f00 = -func_0075AA3C();
        break;
    case 23:
        D_00E2B0C4->f00 = !func_0075AA3C();
        break;
    case 48:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i * local_8g;
        break;
    case 64:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i + local_8g;
        break;
    case 65:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i - local_8g;
        break;
    case 96:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i < local_8g;
        break;
    case 97:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i > local_8g;
        break;
    case 98:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i <= local_8g;
        break;
    case 99:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i >= local_8g;
        break;
    case 112:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i == local_8g;
        break;
    case 113:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i != local_8g;
        break;
    case 80:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i << local_8g;
        break;
    case 81:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i >> local_8g;
        break;
    case 128:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i & local_8g;
        break;
    case 160:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i | local_8g;
        break;
    case 176:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i && local_8g;
        break;
    case 192:
        local_8g = func_0075AA3C();
        local_4i = func_0075AA3C();
        D_00E2B0C4->f00 = local_4i || local_8g;
        break;
    case 224:
        local_8g = func_0075AA3C();
        func_0075AD3C(local_8g);
        break;
    case 24:
        func_0074B06E(func_0075AA3C(), -1);
        func_00758913((int)&local_1Ck);
        D_00E2B0C4->f00 = func_0074B5DF((S_00749DE3_8 *)(int)&local_1Ck) >> 5;
        break;
    case 25:
        local_Ch = D_00E2B0C0;
        D_00E2B0C4->f00 = 0;
        if (func_007581F7(func_0075AA3C())) {
            D_00E2B0C4->f00 = func_00749DE3((S_00749DE3_8 *)((int)D_00E2B0C0 + 12), (S_0074B259_m4 *)((int)local_Ch + 12)) >> 4;
        }
        D_00E2B0C0 = local_Ch;
        break;
    case 26:
        local_4i = func_0075AA3C();
        *(Block16 *)&local_1Ck = *(Block16 *)((char *)D_00E2B0C0 + 12);
        local_18f = 0;
        D_00E2B0C4->f00 = local_4i >= 0 && local_4i < 3 ? func_00749DE3((S_00749DE3_8 *)(int)&local_1Ck, (S_0074B259_m4 *)(local_4i * 16 + (int)&D_00E2BE00[0].f00)) >> 4 : 0;
        break;
    case 27:
        func_0074B06E(func_0075AA3C(), -1);
        func_00758913((int)&local_1Ck);
        D_00E2B0C4->f00 = func_0074B611((S_0074A0EE_8 *)(int)&local_1Ck) >> 4;
    }
    D_00E2B0C4->f04 = 272;
    D_00E2B0C4++;
}

/* @draft 0x0075AA3C ff7 func_0075AA3C */
int func_0075AA3C(void)
{
    int local_8a;
    s16 *local_4i;

    local_8a = 0;
    if ((u32)(int)D_00E2B0C4-- <= (int)D_00E2BDD8) {
        func_00742B60(62);
    }
    if ((D_00E2B0C4->f04 & 3) < 3) {
        switch (D_00E2B0C4->f04 & ~0x3) {
        case 272:
            local_8a = D_00E2B0C4->f00;
            break;
        case 276:
            local_8a = *(u8 *)((char *)D_00E2BDC8[D_00E2B0C4->f04 & 3] + (D_00E2B0C4->f00 >> 3)) >> (D_00E2B0C4->f00 & 7) & 1;
            break;
        case 280:
            local_8a = *(u8 *)((char *)D_00E2BDC8[D_00E2B0C4->f04 & 3] + D_00E2B0C4->f00);
            break;
        case 284:
            local_4i = (s16 *)(D_00E2BDC8[D_00E2B0C4->f04 & 3] + D_00E2B0C4->f00);
            if ((int)local_4i & 1) {
                func_00742B60(63);
            }
            local_8a = *local_4i;
        }
    } else {
        switch (D_00E2B0C4->f00) {
        case 0:
            local_8a = D_00E2B0C0->f0C >> 13;
            break;
        case 1:
            local_8a = D_00E2B0C0->f14 >> 13;
            break;
        case 2:
            local_8a = D_00E2B0C0->f0C & 0x1fff;
            break;
        case 3:
            local_8a = D_00E2B0C0->f14 & 0x1fff;
            break;
        case 4:
            local_8a = (u8)(D_00E2B0C0->f40 >> 4);
            break;
        case 5:
            local_8a = func_0075D3B4();
            break;
        case 6:
            local_8a = func_0075D3BE();
            break;
        case 7:
            local_8a = func_00743A8F();
            break;
        case 8:
            local_8a = func_007578E5();
            break;
        case 15:
            local_8a = D_00E2B0C0->f50;
            break;
        case 9:
            local_8a = func_0075D68F();
            break;
        case 10:
            local_8a = func_0075D69B();
            break;
        case 11:
            local_8a = func_0074C39E();
            break;
        case 12:
            local_8a = func_007551BE();
            break;
        case 13:
            local_8a = D_00E2B0C0->f4A >> 5 & 7;
            break;
        case 14:
            local_8a = func_0075D51E();
            break;
        case 16:
            local_8a = func_00749DA8();
            break;
        case 17:
            local_8a = D_00E2B190[0];
            break;
        case 18:
            local_8a = D_00E2B194;
            break;
        case 19:
            local_8a = D_00E2B188[0];
            break;
        case 20:
            local_8a = D_00E2B18C;
        }
    }
    return local_8a;
}

/* @draft 0x0075AD3C ff7 func_0075AD3C */
void func_0075AD3C(int arg0)
{
    int local_8a;
    u8 *local_4i;

    if ((u32)(int)D_00E2B0C4-- <= (int)D_00E2BDD8) {
        func_00742B60(62);
    }
    local_4i = (u8 *)D_00E2BDC8[D_00E2B0C4->f04 & 3];
    switch (D_00E2B0C4->f04 & ~0x3) {
    case 276:
        *(int *)&local_4i += D_00E2B0C4->f00 >> 3;
        local_8a = D_00E2B0C4->f00 & 7;
        *local_4i &= ~(1 << local_8a);
        *local_4i |= (arg0 != 0) << local_8a;
        break;
    case 280:
        local_4i[D_00E2B0C4->f00] = arg0;
        break;
    case 284:
        *(int *)&local_4i += D_00E2B0C4->f00;
        if ((int)local_4i & 1) {
            func_00742B60(63);
        }
        *(s16 *)local_4i = arg0;
        break;
    default:
        func_00742B60(64);
    }
    D_00E2B0C4->f00 = arg0;
    D_00E2B0C4->f04 = 272;
    D_00E2B0C4++;
}

/* @draft 0x0075AE7B ff7 func_0075AE7B */
void func_0075AE7B(u16 arg0)
{
    if (arg0 == 256) {
        D_00E2B0C4 = (P_00E2B0C4 *)D_00E2BDD8;
    } else {
        if (!D_00E2B0C4 || !D_00E2BDB4) {
            func_00742B60(61);
        }
        D_00E2B0C4->f04 = arg0;
        D_00E2B0C4->f00 = D_00E2BDF8[D_00E2BDB4->f46];
        D_00E2BDB4->f46++;
        D_00E2B0C4++;
    }
}

/* @draft 0x0075AF09 ff7 func_0075AF09 */
int func_0075AF09(u16 arg0)
{
    S_0075AF09_mC *local_Cb;
    int local_8;
    S_007575DD_m4 *local_4i;

    local_8 = 0;
    switch (arg0) {
    case 512:
        arg0 = D_00E2BDF8[D_00E2BDB4->f46];
        D_00E2BDB4->f46++;
        D_00E2BDB4->f46 = arg0;
        break;
    case 513:
        arg0 = D_00E2BDF8[D_00E2BDB4->f46];
        D_00E2BDB4->f46++;
        if (!func_0075AA3C()) {
            D_00E2BDB4->f46 = arg0;
        }
        break;
    case 515:
        if (D_00E2BDB4->f54 > 0) {
            D_00E2BDB4->f54--;
            local_Cb = (S_0075AF09_mC *)((int)D_00E2BDB4 + D_00E2BDB4->f54 * 4 + 44);
            D_00E2BDB4->f46 = local_Cb->f00;
            D_00E2BDB4->f56 = local_Cb->f02;
            D_00E2BDB4->f57 = local_Cb->f03;
        } else {
            D_00E2BDB4->f46 = 0;
            D_00E2BDB4->f57 = 0;
            if (D_00E2BDC4) {
                if ((int)D_00E2BDB4 == (int)&D_00E2B000) {
                    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
                        func_0075A1C4(local_4i->f50, 1);
                    }
                }
            } else if ((int)D_00E2BDB4 == (int)&D_00E2B000) {
                func_0075A26C(2);
            } else {
                func_0075A1C4(D_00E2BDB4->f50, 2);
            }
            local_8 = 1;
        }
        break;
    default:
        D_00E2BDB4->f52 = func_0075AA3C();
        if (D_00E2BDB4->f52 < 64) {
            func_0075A1C4(D_00E2BDB4->f52, arg0 - 516);
        } else {
            D_00E2BDB4->f52 = D_00E2B0C0->f50;
            func_00759F5A(arg0 - 516);
        }
        local_8 = 1;
    }
    return local_8;
}

/* @draft 0x0075B14C ff7 func_0075B14C */
int func_0075B14C(u16 arg0)
{
    int local_34k[4];
    s16 local_24i[2];
    s16 local_20f;
    int local_1Cg;
    int local_18e;
    S_007575DD_m4 *local_14c;
    int local_10a;
    int local_Ci;
    s16 local_8h[2];
    s16 local_4i[2];

    if (!D_00E2B0C0) {
        func_00742B60(67);
    }
    switch (arg0) {
    case 768:
        local_1Cg = func_0075AA3C();
        if (!func_007581F7(local_1Cg)) {
            func_00757263();
            func_00757B2B(local_1Cg);
            func_0075A1C4(local_1Cg, 0);
        }
        break;
    case 835:
        func_0075C672(D_00E2B0C0->f50);
        local_14c = D_00E2B0C0;
        func_007573AF(local_14c);
        local_1Cg = func_0075AA3C();
        if (!func_007581F7(local_1Cg)) {
            func_00757263();
            func_00757B2B(local_1Cg);
        }
        D_00E2B0C0->f08 = local_14c;
        D_00E2B0C0->f51 |= 2;
        break;
    case 770:
        func_0075787B();
        func_00743680(D_00E2BDB8->f40);
        break;
    case 816:
        func_007581F7(func_0075AA3C());
        break;
    case 838:
        D_00E2B0C0->f50 = func_0075AA3C();
        break;
    case 775:
        func_007435F8(func_0075AA3C(), 3);
        break;
    case 822:
        D_00E2B0C0->f55 = func_0075AA3C();
        D_00E2B0C0->f51 |= 0x40;
        break;
    case 771:
        D_00E2B0C0->f55 = func_0075AA3C();
        D_00E2B0C0->f51 &= 0xbf;
        break;
    case 772:
        D_00E2B0C0->f40 = func_0075AA3C() * 16 & 0xfff;
        D_00E2B0C0->f4C = D_00E2B0C0->f40;
        if ((int)D_00E2B0C0 == (int)D_00E2BDB8) {
            func_00743680(D_00E2B0C0->f40);
        }
        break;
    case 808:
        D_00E2B0C0->f4C = func_0075AA3C() * 16 & 0xfff;
        break;
    case 819:
        local_14c = D_00E2B0C0;
        local_Ci = func_0075AA3C() * 16;
        if (D_00E2B0C0 && func_007581F7(func_0075AA3C())) {
            local_14c->f40 = func_0074A0EE((S_0074A0EE_8 *)((int)local_14c + 12), (S_0074B259_m4 *)((int)D_00E2B0C0 + 12)) + local_Ci;
        }
        D_00E2B0C0 = local_14c;
        break;
    case 836:
        local_Ci = func_0075AA3C();
        if (local_Ci >= 0 && local_Ci < 3) {
            *(Block16 *)((char *)D_00E2BE00 + local_Ci * 16) = *(Block16 *)((char *)D_00E2B0C0 + 12);
            D_00E2BE00[local_Ci].f04 = 0;
        }
        break;
    case 837:
        local_Ci = func_0075AA3C();
        if (local_Ci >= 0 && local_Ci < 3) {
            D_00E2B0C0->f40 = func_0074A0EE((S_0074A0EE_8 *)((int)D_00E2B0C0 + 12), (S_0074B259_m4 *)(local_Ci * 16 + (int)&D_00E2BE00[0].f00));
            D_00E2B0C0->f4C = D_00E2B0C0->f40;
        }
        break;
    case 776:
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        D_00E2B0C0->f0C &= 0x1fff;
        D_00E2B0C0->f0C |= local_Ci << 13;
        D_00E2B0C0->f14 &= 0x1fff;
        D_00E2B0C0->f14 |= local_10a << 13;
        if (D_00E2B0C0->f0C != D_00E2B0C0->f1C || D_00E2B0C0->f14 != D_00E2B0C0->f24) {
            D_00E2B0C0->f51 |= 1;
        }
        break;
    case 777:
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        D_00E2B0C0->f0C &= ~0x1fff;
        D_00E2B0C0->f0C |= local_Ci & 0x1fff;
        D_00E2B0C0->f14 &= ~0x1fff;
        D_00E2B0C0->f14 |= local_10a & 0x1fff;
        if (D_00E2B0C0->f0C != D_00E2B0C0->f1C || D_00E2B0C0->f14 != D_00E2B0C0->f24) {
            D_00E2B0C0->f51 |= 1;
        }
        break;
    case 839:
        local_14c = D_00E2B0C0;
        if (local_14c && func_007581F7(func_0075AA3C())) {
            *(Block16 *)((char *)local_14c + 12) = *(Block16 *)((char *)D_00E2B0C0 + 12);
            *(Block16 *)((char *)local_14c + 28) = *(Block16 *)((char *)D_00E2B0C0 + 28);
            local_14c->f51 |= 1;
        }
        D_00E2B0C0 = local_14c;
        break;
    case 782:
        if (func_0075AA3C()) {
            D_00E2B0C0->f51 &= 0xdf;
        } else {
            D_00E2B0C0->f51 |= 0x20;
        }
        D_00E2B0C0->f5D = func_0075AA3C();
        D_00E2B0C0->f53 = 0;
        break;
    case 851:
        func_0075862D((S_007583B7_C *)&D_00E2AFF0);
        break;
    case 778:
        D_00E2B0C0->f5C = func_0075AA3C();
        break;
    case 779:
        D_00E2B0C0->f44 = func_0075AA3C();
        break;
    case 826:
        D_00E2B0C0->f5F = func_0075AA3C();
        D_00E2B0C0->f51 |= 0x80;
        break;
    case 847:
        D_00E2B0C0->f10 = func_0075AA3C();
        D_00E2B0C0->f51 |= 0x80;
        break;
    case 781:
        func_007589E7();
        break;
    case 780:
        if (func_00758266()) {
            func_0075C962(1);
        }
        break;
    case 794:
        func_0075776A();
        break;
    case 824:
        D_00E2B0C0->f51 &= 0xf7;
        break;
    case 825:
        D_00E2B0C0->f51 |= 8;
        break;
    case 840:
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0074BD22(local_Ci, local_10a);
        break;
    case 827:
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0074BD49(local_Ci, local_10a);
        break;
    case 784:
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0074B06E(local_Ci, local_10a);
        break;
    case 785:
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0074B0A1(local_Ci, local_10a);
        break;
    case 786:
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0074B124(local_Ci, local_10a);
        break;
    case 787:
        local_18e = func_0075AA3C();
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0074B194(local_Ci, local_10a, local_18e);
        break;
    case 788:
        func_0074B1DE(func_0075AA3C());
        func_0074B1C5(func_0075AA3C());
        break;
    case 789:
        local_18e = func_0075AA3C();
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0074B1F7(local_Ci, local_10a, local_18e);
        break;
    case 790:
        local_18e = func_0075AA3C();
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0074B228(local_Ci, local_10a, local_18e);
        break;
    case 796:
        func_00743497(func_0075AA3C());
        break;
    case 798:
        func_00743467(func_0075AA3C() * 16);
        break;
    case 815:
        func_00743479(func_0075AA3C() * 16);
        break;
    case 799:
        func_00743BE6(func_0075AA3C());
        break;
    case 809:
        func_00743BF3(func_0075AA3C());
        break;
    case 810:
        func_00743C00(func_0075AA3C());
        break;
    case 850:
        func_00742D75(func_0075AA3C());
        break;
    case 797:
        func_00754807(func_0075AA3C());
        break;
    case 800:
        func_0074C2CD();
        break;
    case 791:
        func_00754763(1);
        func_00754770(4);
        func_0074398D(func_0075AA3C());
        break;
    case 853:
        func_0075D35D(func_0075AA3C());
        break;
    case 811:
        func_0075D6E3(func_0075AA3C());
        break;
    case 792:
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0074390C(local_Ci * 256 | local_10a);
        break;
    case 829:
        func_007438F1(func_0075AA3C());
        break;
    case 793:
        func_00743AAF(func_0075AA3C());
        break;
    case 773:
        D_00E2BDB4->f56 = func_0075AA3C();
        break;
    case 817:
        func_0075C82C();
        break;
    case 828:
        func_0074387B();
        break;
    case 821:
        func_007574C3();
        break;
    case 852:
        if (func_0075AA3C()) {
            D_00E2B0C0->f51 &= 0xef;
        } else {
            D_00E2B0C0->f51 |= 0x10;
        }
        break;
    case 818:
        D_00E2B0C0->f51 |= 0x10;
        func_0074EBE4(3);
        break;
    case 823:
        func_0075CD0D(func_0075AA3C());
        break;
    case 843:
        local_Ci = func_0075AA3C();
        func_00743D05(local_Ci);
        func_00754686(19, local_Ci);
        break;
    case 844:
        func_00754686(13, func_0075AA3C() + 5);
        break;
    case 801:
        if (D_00E2B0C0) {
            func_0074B06E(func_0075AA3C(), -1);
            func_00758913((int)local_34k);
            D_00E2B0C0->f3C = func_0074B611((S_0074A0EE_8 *)(int)local_34k);
            D_00E2B0C0->f40 = D_00E2B0C0->f3C;
            D_00E2B0C0->f4C = D_00E2B0C0->f40;
            D_00E2B0C0->f3E = 0;
        }
        break;
    case 841:
        func_00749961(func_0075AA3C());
        break;
    case 842:
        func_00751D63(D_00E2B0C0, func_0075AA3C());
        break;
    case 845:
        local_18e = func_0075AA3C();
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        if (D_00E2B0C0) {
            func_00752195(local_Ci, D_00E2B0C0->f50, local_10a, local_18e);
        }
        break;
    case 846:
        func_007521CB(func_0075AA3C());
        break;
    case 848:
        func_0074AFC2(func_0075AA3C());
        break;
    case 830:
        func_00754763(1);
        local_Ci = func_0075AA3C();
        func_00754770(local_Ci);
        if (local_Ci) {
            func_00754763(0);
        }
        break;
    case 849:
        func_00754847(func_0075AA3C());
        break;
    case 804:
        local_4i[1] = func_0075AA3C();
        local_4i[0] = func_0075AA3C();
        local_8h[1] = func_0075AA3C();
        local_8h[0] = func_0075AA3C();
        func_007551E8((S_007551E8_8 *)(int)local_8h);
        break;
    case 812:
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0075521C(local_Ci, local_10a);
        break;
    case 805:
        func_00755036(func_0075AA3C());
        break;
    case 806:
        local_18e = func_0075AA3C();
        local_10a = func_0075AA3C();
        local_Ci = func_0075AA3C();
        func_0075506B(local_Ci, local_10a, local_18e);
        break;
    case 807:
        if (func_007551BE() < 0 && !D_00E2BDC4) {
            D_00E2B0C0->f46--;
            return 1;
        }
        break;
    case 813:
        if (!D_00E2BDC4) {
            local_Ci = func_007550C3();
            D_00E2B0C0->f46 -= local_Ci;
            return local_Ci;
        }
        break;
    case 814:
        if (!D_00E2BDC4) {
            local_Ci = func_007550B1();
            D_00E2B0C0->f46 -= local_Ci;
            return local_Ci;
        }
        break;
    case 820:
        if (!D_00E2BDC4) {
            local_14c = D_00E2B0C0;
            func_007581F7(D_00E2BDB4->f52);
            local_Ci = D_00E2B0C0->f57 > 0;
            local_14c->f46 -= local_Ci;
            D_00E2B0C0 = local_14c;
            return local_Ci;
        }
        break;
    case 831:
        func_0074950D();
        break;
    case 833:
        if (!D_00E2BDC4) {
            local_Ci = !func_0074EBF1();
            D_00E2BDB4->f46 -= local_Ci;
            return local_Ci;
        }
        break;
    case 832:
        func_0074D29A(func_0075AA3C());
        break;
    case 834:
        if (!D_00E2BDC4) {
            local_Ci = func_0074EC1E();
            D_00E2BDB4->f46 -= local_Ci;
            return local_Ci;
        }
        break;
    case 774:
        if (D_00E2B1A8) {
            D_00E2BDB4->f46--;
            return 1;
        }
        D_00E2BDB4->f56--;
        if (D_00E2BDB4->f56) {
            D_00E2BDB4->f46--;
        } else {
            D_00E2B1A8 = 1;
        }
        local_24i[1] = 0;
        local_24i[0] = local_24i[1];
        local_20f = D_00E2B0C0->f55 << (D_00E2B0C0->f51 & 0x40 ? 1 : 0) * 4;
        func_00749EC0((P_009E5084 *)(int)local_24i, D_00E2B0C0->f4C);
        func_00759037(local_24i[0], local_20f);
        D_00E2B0C0->f44 -= D_00E2B0C0->f5C;
        D_00E2B0C0->f10 += D_00E2B0C0->f5F;
        return D_00E2BDB4->f56 > 0;
    }
    return 0;
}

/* @draft 0x0075C111 ff7 func_0075C111 */
void func_0075C111(void)
{
    int local_4i;

    if (!D_00E2BDC4 && (!(D_00E2BDB8->f51 & 8) && (func_00757919(0x2000) ? D_00E2BDB8->f10 - D_00E2BDB8->f42 < 500 : !(D_00E2BDB8->f51 & 0x80)))) {
        local_4i = func_00758370();
        if (local_4i >= 3) {
            if (D_00E2BE44 != local_4i) {
                D_00E2BE44 = local_4i;
                func_0075A2F2(local_4i - 3, 0);
            }
            if (local_4i == 7 && !func_00757919(0x2000)) {
                func_00758A65();
            }
        } else {
            D_00E2BE44 = 0;
        }
    }
}

/* @draft 0x0075C1EF ff7 func_0075C1EF */
int func_0075C1EF(void)
{
    int local_8a;
    S_007575DD_m4 *local_4i;

    local_8a = 0;
    local_8a |= D_00E2B046 ? 1 : 0;
    for (local_4i = D_00E2AFE8; local_4i && !local_8a; local_4i = local_4i->f00) {
        local_8a |= local_4i->f46 ? 1 : 0;
    }
    return local_8a;
}

/* @draft 0x0075C24E ff7 func_0075C24E */
void func_0075C24E(void)
{
    S_007575DD_m4 *local_4i;

    for (local_4i = D_00E2AFE8; local_4i; local_4i = local_4i->f00) {
        if (!(local_4i->f51 & 8)) {
            func_0075C28B(local_4i);
        }
    }
}

/* @draft 0x0075C28B ff7 func_0075C28B */
void func_0075C28B(S_007575DD_m4 *arg0)
{
    S_0075C28B_m4 *local_4i;

    if (D_0095F540[arg0->f50] < 6) {
        local_4i = (S_0075C28B_m4 *)((int)D_00E2BDC0 + D_0095F540[arg0->f50] * 8);
        local_4i->f00 = arg0->f1C & 0x7ffff | arg0->f50 << 19 & 0xf80000 | arg0->f40 << 20 & ~0xffffff;
        local_4i->f04 = arg0->f24 & 0x3ffff | arg0->f20 << 18 & ~0x3ffff;
    }
}

/* @draft 0x0075C31A ff7 func_0075C31A */
void func_0075C31A(S_007575DD_m4 *arg0)
{
    S_0075C31A_m4 *local_4i;

    for (local_4i = D_00E2BDC0; (u32)(int)local_4i < (int)D_00E2BDC0 + 48 && (local_4i->f00 >> 19 & 0x1f) != arg0->f50; local_4i++) {
    }
    if ((u32)(int)local_4i < (int)D_00E2BDC0 + 48 && arg0) {
        arg0->f1C = local_4i->f00 & 0x7ffff;
        arg0->f0C = arg0->f1C;
        arg0->f20 = local_4i->f04 >> 18;
        arg0->f10 = arg0->f20;
        arg0->f24 = local_4i->f04 & 0x3ffff;
        arg0->f14 = arg0->f24;
        arg0->f40 = local_4i->f00 >> 20 & 0xff0;
        arg0->f3C = arg0->f40;
        arg0->f4C = arg0->f3C;
        arg0->f3E = 0;
    }
}

/* @draft 0x0075C405 ff7 func_0075C405 */
void func_0075C405(int arg0, int arg1)
{
    u32 local_10i;
    int local_Cd;
    u32 local_8e;
    int local_4i;

    D_00E2B194 = 0;
    D_00E2B190[0] = D_00E2B194;
    D_00E2B18C = 0;
    D_00E2B188[0] = D_00E2B18C;
    local_4i = 64;
    local_8e = arg0 & ~arg1;
    local_10i = 0;
    if (local_8e & local_4i) {
        D_00E2B188[local_10i] = 38;
        local_10i++;
        local_8e &= ~local_4i;
    }
    for (local_Cd = 0; local_10i < 2 && local_8e; local_Cd++, local_8e >>= 1) {
        if (local_8e & 1) {
            D_00E2B188[local_10i] = local_Cd + 32;
            local_10i++;
        }
    }
    local_8e = ~arg0 & arg1;
    local_10i = 0;
    if (local_8e & local_4i) {
        D_00E2B190[local_10i] = 38;
        local_10i++;
        local_8e &= ~local_4i;
    }
    for (local_Cd = 0; local_10i < 2 && local_8e; local_Cd++, local_8e >>= 1) {
        if (local_8e & 1) {
            D_00E2B190[local_10i] = local_Cd + 32;
            local_10i++;
        }
    }
}

/* @draft 0x0075C558 ff7 func_0075C558 */
void func_0075C558(int arg0)
{
    *(Block16 *)&D_00E2AFF0 = *(Block16 *)arg0;
}
