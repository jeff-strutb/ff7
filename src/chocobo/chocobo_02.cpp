#include "game.h"

/* @draft 0x00766110 ff7 func_00766110 */
void func_00766110(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1)
{
    func_00673D06(4, arg1);
    arg1->f2C |= 2;
    D_00E631BC = func_00670A6F(1, 2, arg1, 0, arg0->f910);
    D_00E631CC = 1;
    D_00E631D0 = 0;
    D_00E631D4 = 0;
    D_00E63210 = func_00670A6F(1, 2, arg1, 0, arg0->f910);
    D_00E63220 = 1;
    D_00E63224 = 0;
    D_00E63228 = 0;
    D_00E631D8 = func_00670A6F(1, 10, arg1, 0, arg0->f910);
    D_00E631E8 = 1;
    D_00E631EC = 0;
    D_00E631F0 = 0;
    func_00673D06(1, arg1);
    arg1->f2C |= 2;
    D_00E6322C = func_00670A6F(1, 2, arg1, 0, arg0->f910);
    D_00E6323C = 1;
    D_00E63240 = 0;
    D_00E63244 = 1;
    D_00E631F4 = func_00670A6F(1, 10, arg1, 0, arg0->f910);
    D_00E63204 = 1;
    D_00E63208 = 0;
    D_00E6320C = 1;
}

/* @draft 0x00766289 ff7 func_00766289 */
void func_00766289(void)
{
    func_00670996(D_00E631BC);
    D_00E631BC = 0;
    func_00670996(D_00E63210);
    D_00E63210 = 0;
    func_00670996(D_00E631D8);
    D_00E631D8 = 0;
    func_00670996(D_00E6322C);
    D_00E6322C = 0;
    func_00670996(D_00E631F4);
    D_00E631F4 = 0;
}

/* @draft 0x00766309 ff7 func_00766309 */
void func_00766309(void)
{
    if (D_00E631D0) {
        func_006710B8(D_00E631BC);
        D_00E631D0 = 0;
    }
    if (D_00E63224) {
        func_006710B8(D_00E63210);
        D_00E63224 = 0;
    }
    if (D_00E631EC) {
        func_006710B8(D_00E631D8);
        D_00E631EC = 0;
    }
    if (D_00E63240) {
        func_006710B8(D_00E6322C);
        D_00E63240 = 0;
    }
    if (D_00E63208) {
        func_006710B8(D_00E631F4);
        D_00E63208 = 0;
    }
}

/* @draft 0x007663B6 ff7 func_007663B6 */
void func_007663B6(void)
{
    S_00771D00_10 *local_Cb;
    int local_8;
    int local_4i;

    D_00E63F70 = 1;
    for (local_4i = 0; local_4i < D_00E62714->f24; local_4i++) {
        local_8 = (int)D_00E62714->f28 + local_4i * 36;
        local_Cb = (S_00771D00_10 *)((int)D_00E62714->f48 + local_4i * 48);
        func_00771D00((int)D_00E64448, D_00E631BC, local_Cb);
    }
    D_00E631D0 = 1;
    D_00E63F70 = 0;
}

/* @draft 0x00766441 ff7 func_00766441 */
void func_00766441(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    D_00E626F0 = 0;
    local_4i = D_00E62714->f00;
    local_Cb = (D_00E6270C + local_4i) % local_4i;
    local_8 = (D_00E625D0 + local_4i) % local_4i;
    if (local_Cb > local_8) {
        func_007664B5(0, local_8);
        func_007664B5(local_Cb, local_4i);
    } else {
        func_007664B5(local_Cb, local_8);
    }
}

/* @draft 0x007664B5 ff7 func_007664B5 */
void func_007664B5(int arg0, int arg1)
{
    int local_1Ck[1];
    int local_18f;
    int local_14d;
    int *local_10c;
    int local_Ch;
    s16 local_8g;
    int local_4i;

    local_14d = arg0;
    local_Ch = arg1 - arg0;
    local_18f = D_00E626F0;
    local_8g = *(s16 *)((char *)D_00E62714->f1C + arg0 * 2);
    local_10c = (int *)((int)D_00E62714->f20 + local_8g * 4);
    for (;;) {
        local_1Ck[0] = *local_10c;
        if (local_1Ck[0] == -1) {
            break;
        }
        if (local_1Ck[0] < 0) {
            local_Ch--;
            if (local_Ch < 0) {
                break;
            }
            local_14d++;
            local_4i = D_00E62BE4[local_14d].f13 & 0x80;
        }
        switch (*(u8 *)((char *)local_1Ck + 2)) {
        case 0:
            local_18f += func_00766917((int)D_00E64448, *(s16 *)local_1Ck, local_18f, local_4i);
            break;
        case 1:
            local_18f += func_00766887((int)D_00E64448, *(s16 *)local_1Ck, local_18f, local_4i);
            break;
        case 33:
            local_18f += func_007665E4((int)D_00E64448, local_1Ck[0], local_18f);
        }
        local_10c++;
    }
    D_00E626F0 = local_18f;
}

/* @draft 0x007665E4 ff7 func_007665E4 */
int func_007665E4(int arg0, s16 arg1, int arg2)
{
    s16 local_68j[4];
    s16 local_60g[2];
    s16 local_5Ck;
    int unused_58a[2];
    s16 local_50c[24];
    S_00770F39_8 *local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    int unused_10j;
    s16 local_Cj;
    s16 local_8h[2];
    int local_4i;

    *(Block22 *)local_68j = *(Block22 *)((char *)D_00E62714->f30 + arg1 * 22);
    local_20e = (S_00770F39_8 *)(D_00E63F68[arg1] * 84 + (int)&D_00E63248[0].f00);
    local_1Ce = func_00662B3D((P_009E5084 *)(int)local_68j, (S_00662B3D_C *)(int)local_50c, (int *)(int)&local_4i, (int *)(int)&local_18c);
    if (local_1Ce > 0xfa0 || local_1Ce < 0) {
        return 0;
    }
    local_8h[0] = local_50c[0];
    local_8h[1] = local_50c[1];
    if (local_8h[0] < -40 || local_8h[1] < -40) {
        return 0;
    }
    if (local_8h[0] > 350 || local_8h[1] > 270) {
        return 0;
    }
    if (local_1Ce) {
        local_14a = local_60g[1] * 270 / local_1Ce;
    }
    local_8h[0] -= local_14a / 2;
    local_Cj = local_8h[0] + local_14a;
    local_20e->f04 = local_8h[0];
    local_20e->f06 = local_8h[1];
    local_20e->f08 = local_Cj;
    local_20e->f0A = local_8h[1];
    local_20e->f0C = local_8h[0];
    local_20e->f10 = local_Cj;
    local_68j[1] -= local_5Ck * 4;
    func_00662B3D((P_009E5084 *)(int)local_68j, (S_00662B3D_C *)(int)local_50c, (int *)(int)&local_4i, (int *)(int)&local_18c);
    local_20e->f12 = local_50c[1];
    local_20e->f0E = local_50c[1];
    local_20e->f34 = func_0077245C((S_0077245C_8 *)(int)local_68j, arg0);
    if (func_00766835(arg1 + 1)) {
        local_20e->f24 = 0x3cf5c28f;
        local_20e->f28 = 0x3cf5c28f;
        local_20e->f2C = 0x3f70a3d7;
        local_20e->f30 = 0x3cf5c28f;
        local_20e->f14 = 0x3cf5c28f;
        local_20e->f18 = 0x3f70a3d7;
        local_20e->f1C = 0x3f70a3d7;
        local_20e->f20 = 0x3f70a3d7;
    } else {
        local_20e->f14 = 0x3cf5c28f;
        local_20e->f18 = 0x3cf5c28f;
        local_20e->f1C = 0x3f70a3d7;
        local_20e->f20 = 0x3cf5c28f;
        local_20e->f24 = 0x3cf5c28f;
        local_20e->f28 = 0x3f70a3d7;
        local_20e->f2C = 0x3f70a3d7;
        local_20e->f30 = 0x3f70a3d7;
    }
    func_00770F39(local_20e);
    return 1;
}

/* @draft 0x00766835 ff7 func_00766835 */
int func_00766835(int arg0)
{
    int local_4i;

    if (!D_00E2CD34) {
        for (local_4i = 0; local_4i < 53; local_4i++) {
            if (D_009633C8[local_4i] == arg0) {
                return 2;
            }
        }
    } else if (arg0 != 73) {
        return 2;
    }
    return 0;
}

/* @draft 0x00766887 ff7 func_00766887 */
int func_00766887(int arg0, int arg1, int arg2, int arg3)
{
    S_00772045_10 *local_8a;
    S_00766887_m4 *local_4i;

    local_4i = (S_00766887_m4 *)((int)D_00E62714->f10 + arg1 * 40);
    local_8a = (S_00772045_10 *)((int)D_00E62714->f50 + arg1 * 64);
    if (arg3 < 0) {
        return 0;
    }
    if (local_4i->f27 == 56) {
        func_00772045(arg0, D_00E631D8, local_8a);
        D_00E631EC = 1;
    } else {
        func_00772045(arg0, D_00E631F4, local_8a);
        D_00E63208 = 1;
    }
    return 1;
}

/* @draft 0x00766917 ff7 func_00766917 */
int func_00766917(int arg0, int arg1, int arg2, int arg3)
{
    S_00771D00_10 *local_8a;
    S_00766917_m4 *local_4i;

    local_4i = (S_00766917_m4 *)((int)D_00E62714->f18 + arg1 * 28);
    local_8a = (S_00771D00_10 *)((int)D_00E62714->f4C + arg1 * 48);
    if (arg3 < 0) {
        return 0;
    }
    if (local_4i->f1B == 48) {
        func_00771D00(arg0, D_00E63210, local_8a);
        D_00E63224 = 1;
    } else {
        func_00771D00(arg0, D_00E6322C, local_8a);
        D_00E63240 = 1;
    }
    return 1;
}
