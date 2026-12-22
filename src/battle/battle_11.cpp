#include "game.h"

/* @draft 0x004372E0 ff7 func_004372E0 */
void func_004372E0(int arg0)
{
    *(Block6 *)((char *)D_009A0180 + arg0 * 6) = *(Block6 *)((char *)D_00DABACC + arg0 * 1088);
    *(Block6 *)((char *)D_009A0168 + arg0 * 6) = *(Block6 *)((char *)D_009A0180 + arg0 * 6);
    D_009A0168[arg0].f00 = 1;
    D_009A0168[arg0].f01 = D_0099A1C0[arg0].f29 & 2 ? 0 : 7;
    D_009A0168[arg0].f02 = D_0099A504[arg0].f00;
}

/* @draft 0x0043737B ff7 func_0043737B */
int func_0043737B(int arg0)
{
    return D_009A0180[arg0].f00;
}

/* @draft 0x00437390 ff7 func_00437390 */
void func_00437390(int arg0)
{
    u32 local_4i;

    if (!D_0099C772) {
        for (local_4i = 0; local_4i < 16; local_4i++) {
            if (D_007B8AD0[local_4i] == arg0) {
                break;
            }
            if (D_007B8AD0[local_4i] == 255) {
                D_007B8AD0[local_4i] = arg0;
                break;
            }
        }
    }
}

/* @draft 0x004373F1 ff7 func_004373F1 */
int func_004373F1(int arg0)
{
    u32 local_Cb;
    u32 local_8;
    int local_4i;

    local_4i = -1;
    for (local_8 = 0; local_8 < 16; local_8++) {
        if (D_007B8AD0[local_8] == arg0) {
            for (local_Cb = local_8; local_Cb < 15; local_Cb++) {
                D_007B8AD0[local_Cb] = D_007B8AD1[local_Cb];
                if (D_007B8AD0[local_Cb] == 255) {
                    break;
                }
            }
            local_4i = arg0;
            break;
        }
    }
    return local_4i;
}

/* @draft 0x00437476 ff7 func_00437476 */
s16 func_00437476(void)
{
    s16 local_4i;

    local_4i = 0xffff;
    if (D_007B8AD0[0] != 255) {
        local_4i = D_007B8AD0[0];
        local_4i = func_004374B3(local_4i);
    }
    return local_4i;
}

/* @draft 0x004374B3 ff7 func_004374B3 */
int func_004374B3(int arg0)
{
    int local_4i;

    if (arg0 < 3) {
        local_4i = D_0099A468[arg0].f06;
        if (local_4i >= 4 && D_0099C3D2 & 1 << local_4i) {
            arg0 = local_4i;
        }
    }
    return arg0;
}

/* @draft 0x004374FA ff7 func_004374FA */
void func_004374FA(void)
{
    u8 local_4i;

    local_4i = D_007B8AD0[0];
    if (local_4i != 255) {
        func_004373F1(local_4i);
        func_00437390(local_4i);
    }
}

/* @draft 0x0043753E ff7 func_0043753E */
void func_0043753E(int arg0)
{
    if (D_0099A468[arg0].f05 != 255) {
        D_00999F4E |= 1 << arg0;
        D_0099A1C0[arg0].f08 |= 1;
        D_0099A1C0[arg0].f0E |= 1;
    }
}

/* @draft 0x004375AA ff7 func_004375AA */
void func_004375AA(int arg0)
{
    *(u16 *)((char *)D_0099A1C0 + arg0 * 68 + 8) &= 0xfffe;
    D_0099A1C0[arg0].f0E |= 1;
}

/* @draft 0x004375E9 ff7 func_004375E9 */
void func_004375E9(int arg0, int arg1)
{
    int local_4i;

    if (arg0 < 3 && D_0099A1C0[arg0].f0E & 1 << arg1) {
        local_4i = D_00999EA4[arg0].f08;
        D_0099A1C0[arg0].f0E &= ~(1 << arg1);
        switch (arg1) {
        case 0:
            func_0043792E(arg0, local_4i);
            break;
        case 1:
            D_0099A1C0[arg0].f0E &= 0xdf;
            if (func_00437784(arg0, local_4i, 0, 56)) {
                D_0099A1C0[arg0].f0E |= 0x20;
            }
            break;
        case 2:
            D_0099A1C0[arg0].f0E &= 0xbf;
            if (func_00437784(arg0, local_4i, 56, 16)) {
                D_0099A1C0[arg0].f0E |= 0x40;
            }
            break;
        case 3:
            D_0099A1C0[arg0].f0E &= 0x7f;
            if (func_00437784(arg0, local_4i, 72, 24)) {
                D_0099A1C0[arg0].f0E |= 0x80;
            }
        }
    }
}

/* @draft 0x00437784 ff7 func_00437784 */
int func_00437784(int arg0, int arg1, int arg2, int arg3)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    S_00437784_m18 *local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_8h = 1;
    local_10a = D_0099A1C0[arg0].f3E;
    local_14p = !(arg1 & 0x80);
    local_4i = !(arg1 & 0x800);
    local_18b = (S_00437784_m18 *)((int)D_00DABB88 + arg0 * 0x440 + arg2 * 8);
    for (local_Cj = 0; local_Cj < arg3; local_Cj++) {
        local_1Ch = local_18b[local_Cj].f00;
        local_20g = 2;
        if (local_1Ch != 255) {
            local_24f = local_1Ch + arg2;
            local_28h = D_00DAAC7C[local_24f].f08;
            local_2C = 0;
            if (local_24f < 56) {
                if (local_28h & 8 && (!local_18b[local_Cj].f02 && !local_18b[local_Cj].f04)) {
                    local_28h &= ~0xc;
                }
                if (local_28h & 8) {
                    local_20g |= 0x10;
                }
                if (local_18b[local_Cj].f04) {
                    local_20g |= 0x10;
                    local_28h &= ~0x8;
                    local_28h |= 4;
                }
            } else if (local_24f < 72 && !local_18b[local_Cj].f02) {
                local_2C = 1;
            }
            local_18b[local_Cj].f05 = local_28h;
            if (local_10a >= local_18b[local_Cj].f01 && (!local_2C && (local_14p && (local_4i || local_24f == 10)))) {
                local_20g &= ~0x2;
                local_8h = 0;
            }
        }
        local_18b[local_Cj].f06 = local_20g;
    }
    return local_8h;
}

/* @draft 0x0043792E ff7 func_0043792E */
void func_0043792E(int arg0, int arg1)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    S_0043792E_m4 *local_4i;

    local_4i = (S_0043792E_m4 *)(arg0 * 0x440 + (int)D_00DABACC);
    local_8f = arg1 & 0x800 ? 1 : 0;
    local_4i->f03 = 0;
    if ((D_00999F4E & 1 << arg0 && !local_8f) || D_0099C77C & 8) {
        local_4i->f00 = 20;
        local_4i->f01 = D_00DAAC18;
        local_4i->f02 = D_00DAAC19;
        local_4i->f05 = 0;
    } else if (local_4i->f04 && !local_8f) {
        local_4i->f00 = D_009A0180[arg0].f00;
        local_4i->f01 = D_009A0180[arg0].f01;
        local_4i->f02 = D_009A0180[arg0].f02;
        local_4i->f05 = D_009A0180[arg0].f05;
    } else {
        local_4i->f00 = D_009A0168[arg0].f00;
        local_4i->f01 = D_009A0168[arg0].f01;
        local_4i->f02 = D_009A0168[arg0].f02;
        local_4i->f05 = D_009A0168[arg0].f05;
    }
    for (local_Cf = 1; local_Cf < 16; local_Cf++) {
        local_10d = local_4i[local_Cf].f00;
        if (local_10d != 255) {
            local_14i = local_4i[local_Cf].f03;
            local_14i &= ~0x12;
            switch (local_10d) {
            case 2:
            case 21:
                func_004375E9(arg0, 1);
                if (D_0099A1C0[arg0].f0E & 0x20) {
                    local_14i |= 2;
                }
                break;
            case 3:
            case 22:
                func_004375E9(arg0, 2);
                if (D_0099A1C0[arg0].f0E & 0x40) {
                    local_14i |= 2;
                }
                break;
            case 13:
                func_004375E9(arg0, 3);
                if (D_0099A1C0[arg0].f0E & 0x80) {
                    local_14i |= 2;
                }
                break;
            case 4:
            case 23:
                if (D_00DB5188 & 0x20) {
                    local_14i |= 2;
                }
                break;
            case 5:
            case 17:
                if (!local_4i[local_Cf].f04) {
                    local_4i[local_Cf].f01 = 7;
                }
            }
            if (local_8f) {
                switch (local_10d) {
                case 2:
                case 4:
                case 21:
                case 23:
                    break;
                default:
                    local_14i |= 2;
                }
            }
            if (local_4i[local_Cf].f02 & 8 && !local_4i[local_Cf].f04) {
                local_4i[local_Cf].f02 &= 0xf3;
            }
            if ((local_4i[local_Cf].f02 & 0xc) == 12) {
                local_14i |= 0x10;
            }
            local_4i[local_Cf].f03 = local_14i;
        }
    }
}

/* @draft 0x00437CBE ff7 func_00437CBE */
void func_00437CBE(int arg0, int arg1)
{
    S_00437CBE_m4 *local_4i;

    local_4i = (S_00437CBE_m4 *)((int)D_00DABB88 + arg0 * 0x440 + arg1 * 8);
    local_4i->f06 = 2;
    local_4i->f05 = D_00DAAC7C[arg1].f08;
    local_4i->f01 = D_00DAAC7C[arg1].f00;
    local_4i->f00 = arg1 - 72;
}
