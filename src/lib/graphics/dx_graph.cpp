#include "game.h"

/* @draft 0x00685430 ff7 func_00685430 */
int func_00685430(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 1;
    local_4i = 0;
    for (local_8 = 0; local_8 < 32; local_8++) {
        if (arg0 & local_Cb) {
            local_4i++;
        }
        local_Cb *= 2;
    }
    return local_4i;
}

/* @draft 0x00685480 ff7 func_00685480 */
int func_00685480(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 1;
    local_4i = 0;
    for (local_8 = 0; local_8 < 32; local_8++) {
        if (arg0 & local_Cb) {
            local_4i = local_8;
            break;
        }
        local_Cb *= 2;
    }
    return local_4i;
}

/* @draft 0x006854CF ff7 func_006854CF */
int func_006854CF(int arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0 > 0) {
        local_4i = 8 - arg0;
    }
    return local_4i;
}

/* @draft 0x006854F2 ff7 func_006854F2 */
void func_006854F2(int arg0, int arg1, int arg2, int arg3, int arg4, S_006854F2_1C *arg5)
{
    arg5->f28 = arg0;
    arg5->f2C = arg5->f28 / 8 + (arg5->f28 & 1);
    arg5->f30 = func_00685430(arg1);
    arg5->f34 = func_00685430(arg2);
    arg5->f38 = func_00685430(arg3);
    arg5->f3C = func_00685430(arg4);
    arg5->f40 = arg1;
    arg5->f44 = arg2;
    arg5->f48 = arg3;
    arg5->f4C = arg4;
    arg5->f50 = func_00685480(arg1);
    arg5->f54 = func_00685480(arg2);
    arg5->f58 = func_00685480(arg3);
    arg5->f5C = func_00685480(arg4);
    arg5->f60 = func_006854CF(arg5->f30);
    arg5->f64 = func_006854CF(arg5->f34);
    arg5->f68 = func_006854CF(arg5->f38);
    arg5->f6C = func_006854CF(arg5->f3C);
    arg5->f70 = (1 << arg5->f30) - 1;
    arg5->f74 = (1 << arg5->f34) - 1;
    arg5->f78 = (1 << arg5->f38) - 1;
    arg5->f7C = (1 << arg5->f3C) - 1;
}

/* @draft 0x00685680 ff7 func_00685680 */
void func_00685680(S_00685680_8 *arg0, S_006854F2_1C *arg1)
{
    arg1->f10 = 0;
    arg1->f14 = 0;
    if (arg0->f04 & 0x800) {
        arg1->f10 = 1;
        arg1->f14 = 1;
    }
    if (arg0->f04 & 0x1000) {
        arg1->f10 = 1;
        arg1->f14 = 2;
    }
    if (arg0->f04 & 8) {
        arg1->f10 = 1;
        arg1->f14 = 4;
    }
    if (arg0->f04 & 0x20) {
        arg1->f10 = 1;
        arg1->f14 = 8;
    }
    arg1->f18 = 0;
    if (arg0->f04 & 0x10) {
        arg1->f18 = 1;
    }
    if (arg0->f04 & 0x40) {
        func_006854F2(arg0->f0C, arg0->f10, arg0->f14, arg0->f18, arg0->f1C, arg1);
    }
}

/* @draft 0x0068577F ff7 func_0068577F */
void func_0068577F(S_0068577F_8 *arg0, S_006854F2_1C *arg1)
{
    arg1->f10 = arg0->f00;
    if (arg1->f10) {
        arg1->f14 = arg0->f04;
    }
    func_006854F2(arg0->f04, arg0->f08, arg0->f0C, arg0->f10, arg0->f14, arg1);
}

/* @draft 0x006857D3 ff7 func_006857D3 */
int func_006857D3(u32 arg0, u32 arg1, u32 arg2)
{
    u32 local_10i;
    S_006857D3_mC *local_Cd;
    int local_8e;
    S_0040AA70_m8 *local_4i;

    local_8e = 0;
    local_4i = func_00675C8B();
    if (local_4i) {
        local_Cd = (S_006857D3_mC *)((int)local_4i + 0x79c);
        if (local_Cd->f10) {
        } else {
            local_8e = arg0 >> local_Cd->f60 << local_Cd->f50 | arg1 >> local_Cd->f64 << local_Cd->f54 | arg2 >> local_Cd->f68 << local_Cd->f58;
            if (local_Cd->f3C > 0) {
                local_10i = 255;
                local_8e |= local_10i >> local_Cd->f6C << local_Cd->f5C;
            }
        }
    }
    return local_8e;
}

/* @draft 0x0068587C ff7 func_0068587C */
int func_0068587C(int arg0, S_00428FFC_mC *arg1)
{
    u32 local_1Ck;
    u32 local_18f;
    int local_14d;
    u32 local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    if (*(int *)((char *)arg1 + 16)) {
        arg0 = -1;
    } else {
        local_10c = (*(int *)((char *)&arg0 + 2) & 0xff) * (int)arg1->f70;
        local_8g = local_10c / 255 + (127 < local_10c % 255);
        local_18f = (*(int *)((char *)&arg0 + 1) & 0xff) * (int)arg1->f74;
        local_14d = local_18f / 255 + (127 < local_18f % 255);
        local_1Ck = (arg0 & 0xff) * (int)arg1->f78;
        local_Ch = local_1Ck / 255 + (127 < local_1Ck % 255);
        local_4i = local_8g << (int)arg1->f50 | local_14d << (int)arg1->f54 | local_Ch << (int)arg1->f58;
        if ((int)arg1->f3C > 0) {
            local_4i |= (u32)((*(int *)((char *)&arg0 + 3) & 0xff) * (int)arg1->f7C) / 255 << (int)arg1->f5C;
        }
    }
    return local_4i;
}

/* @draft 0x006859AE ff7 func_006859AE */
int func_006859AE(int *arg0, int *arg1, int *arg2, u8 arg3)
{
    return arg0[(*(int *)((char *)&arg3 + 2) & 0xff)] | arg1[(*(int *)((char *)&arg3 + 1) & 0xff)] | arg2[arg3];
}

/* @draft 0x006859E1 ff7 func_006859E1 */
int func_006859E1(int arg0, S_0040AA70_m8 *arg1)
{
    return arg1->fA34[(*(int *)((char *)&arg0 + 2) & 0xff)] | arg1->fA38[(*(int *)((char *)&arg0 + 1) & 0xff)] | arg1->fA3C[(arg0 & 0xff)];
}

/* @draft 0x00685A26 ff7 func_00685A26 */
void func_00685A26(int *arg0, int *arg1, int *arg2, S_00428FFC_mC *arg3)
{
    int local_10i;
    int local_Cd;
    int local_8e[1];
    int local_4i[1];

    local_4i[0] = -0x1000000;
    local_8e[0] = -0x1000000;
    local_Cd = -0x1000000;
    for (local_10i = 0; local_10i < 2; local_10i++) {
        arg0[local_10i] = func_0068587C(local_4i[0], arg3);
        arg1[local_10i] = func_0068587C(local_8e[0], arg3);
        arg2[local_10i] = func_0068587C(local_Cd, arg3);
    }
    for (local_10i = 0; local_10i < 256; local_10i++) {
        *(u8 *)((char *)local_4i + 2) = local_10i;
        *(u8 *)((char *)local_8e + 1) = local_10i;
        *(u8 *)&local_Cd = local_10i;
        arg0[local_10i + 2] = func_0068587C(local_4i[0], arg3);
        arg1[local_10i + 2] = func_0068587C(local_8e[0], arg3);
        arg2[local_10i + 2] = func_0068587C(local_Cd, arg3);
    }
    for (local_10i = 0; local_10i < 2; local_10i++) {
        *(u8 *)((char *)local_4i + 2) = 255;
        *(u8 *)((char *)local_8e + 1) = 255;
        *(u8 *)&local_Cd = 255;
        arg0[local_10i + 258] = func_0068587C(local_4i[0], arg3);
        arg1[local_10i + 258] = func_0068587C(local_8e[0], arg3);
        arg2[local_10i + 258] = func_0068587C(local_Cd, arg3);
    }
}

/* @draft 0x00685BA4 ff7 func_00685BA4 */
int func_00685BA4(u32 arg0, S_006854F2_1C *arg1)
{
    int local_4i[1];

    if (arg1->f10) {
        local_4i[0] = -0x10000;
        if (arg0 < (int)arg1->f1C && arg1->f24) {
            local_4i[0] = *(int *)((char *)arg1->f24 + arg0 * 4);
        }
    } else {
        *(u8 *)((char *)local_4i + 2) = ((arg0 & arg1->f40) >> arg1->f50) * 255 / arg1->f70;
        *(u8 *)((char *)local_4i + 1) = ((arg0 & arg1->f44) >> arg1->f54) * 255 / arg1->f74;
        *(u8 *)local_4i = ((arg0 & arg1->f48) >> arg1->f58) * 255 / arg1->f78;
        if (arg1->f3C > 0) {
            *(u8 *)((char *)local_4i + 3) = ((arg0 & arg1->f4C) >> arg1->f5C) * 255 / arg1->f7C;
        } else {
            *(u8 *)((char *)local_4i + 3) = 255;
        }
    }
    return local_4i[0];
}

/* @draft 0x00685C80 ff7 func_00685C80 */
int func_00685C80(u32 arg0, int arg1, S_00685C80_10 *arg2)
{
    int local_4i[1];

    if (arg2->f10) {
        local_4i[0] = -0x10000;
        if (arg2->f24) {
            arg0 += arg1 * arg2->f20;
            if (arg0 < arg2->f1C) {
                local_4i[0] = arg2->f24[arg0];
            }
        }
    } else {
        *(u8 *)((char *)local_4i + 2) = ((arg0 & arg2->f40) >> arg2->f50) * 255 / arg2->f70;
        *(u8 *)((char *)local_4i + 1) = ((arg0 & arg2->f44) >> arg2->f54) * 255 / arg2->f74;
        *(u8 *)local_4i = ((arg0 & arg2->f48) >> arg2->f58) * 255 / arg2->f78;
        if (arg2->f3C > 0) {
            *(u8 *)((char *)local_4i + 3) = ((arg0 & arg2->f4C) >> arg2->f5C) * 255 / arg2->f7C;
        } else {
            *(u8 *)((char *)local_4i + 3) = 255;
        }
    }
    return local_4i[0];
}

/* WHAT IT DOES: chooses the texture format that suits an image.
 * HOW: The list of formats of the device is walked with three callbacks: func_006862CC for formats
 *      with a palette, func_00685F72 and func_0068613A for formats without. The bits 0, 1 and 2 of
 *      the flags ask for one of them each. When none was asked for or found, all three are tried
 *      in that order, and the near match of the second is kept as a way out.
 * Entry: arg0 the texture record whose f00 holds the flags, or 0. arg1 the description of the
 *      image. arg2 the graphics record; f2C8 is its list of formats.
 * Exit: the format found, or 0. */
/* @implements 0x00685D6E ff7 func_00685D6E */
int func_00685D6E(S_00673C7E_8 *arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2)
{
    int local_2Ck;
    int local_28f;
    int local_24d;
    S_00685D6E_m1C *local_20c;
    S_00685D6E_m1C *local_1Cd;
    S_00428FFC_mC *local_18o;
    int local_14m[5];

    local_24d = 0;
    if (arg0) {
        local_24d = arg0->f00;
    }
    local_28f = 0;
    local_1Cd = (S_00685D6E_m1C *)(int)local_14m;
    if (0) {
        func_006648F0("FIND TEXTURE FORMAT\n");
    }
    if (arg2) {
        local_18o = (S_00428FFC_mC *)arg2->f2C8;
        if (local_18o) {
            func_0065FBC2(20, (int)local_1Cd);
            local_1Cd->f10 = arg1;
            local_20c = local_1Cd;
            if (local_24d & 1) {
                func_006999F7((S_00428FFC_mC *)(int)func_006862CC, (int)&local_20c, local_18o);
            }
            if (!local_1Cd->f00 && local_24d & 2) {
                func_0065FBC2(20, (int)local_1Cd);
                local_1Cd->f10 = arg1;
                func_006999F7((S_00428FFC_mC *)(int)func_00685F72, (int)&local_20c, local_18o);
            }
            if (!local_1Cd->f00 && local_24d & 4) {
                func_0065FBC2(20, (int)local_1Cd);
                local_1Cd->f10 = arg1;
                func_006999F7((S_00428FFC_mC *)(int)func_0068613A, (int)&local_20c, local_18o);
            }
            if (!local_1Cd->f00) {
                local_2Ck = 0;
                if ((int)arg1->f30 > 1) {
                    local_2Ck = 1;
                }
                local_2Ck = 1;
                if (local_2Ck) {
                    func_006999F7((S_00428FFC_mC *)(int)func_006862CC, (int)&local_20c, local_18o);
                }
                if (0) {
                    /* left out by the compiler */
                }
                if (local_2Ck && local_1Cd->f00) {
                    local_28f = local_1Cd->f0C;
                } else {
                    func_0065FBC2(20, (int)local_1Cd);
                    local_1Cd->f10 = arg1;
                    func_006999F7((S_00428FFC_mC *)(int)func_00685F72, (int)&local_20c, local_18o);
                    if (local_1Cd->f00) {
                        local_28f = local_1Cd->f0C;
                    } else {
                        local_28f = local_1Cd->f08;
                        func_006999F7((S_00428FFC_mC *)(int)func_0068613A, (int)&local_20c, local_18o);
                        if (local_1Cd->f00) {
                            local_28f = local_1Cd->f0C;
                        }
                    }
                }
            } else {
                local_28f = local_1Cd->f0C;
            }
        }
    }
    if (0) {
        func_006648F0("AFTER FIND TEXTURE FORMAT\n");
    }
    return local_28f;
}

/* @draft 0x00685F72 ff7 func_00685F72 */
int func_00685F72(S_00685F72_8 *arg0, int *arg1)
{
    int local_D4p[50];
    S_00685F72_mC *local_Cd;
    S_00685F72_m8 *local_8e;
    int local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = 1;
        local_8e = (S_00685F72_m8 *)*arg1;
        local_8e->f04++;
        local_Cd = local_8e->f10;
        if (local_Cd) {
            if (0) {
                func_006648F0("TEXTURE FORMAT CALLBACK\n");
                sprintf((int)local_D4p, (int)"PALETTE %d BITS %d RGBA %d:%d:%d:%d \n", arg0->f10, arg0->f28, arg0->f30, arg0->f34, arg0->f38, arg0->f3C);
                func_006648F0((char *)(int)local_D4p);
            }
            if (local_Cd->f04) {
            } else {
                if (!arg0->f10) {
                    local_8e->f08 = arg0;
                }
                if (arg0->f28 >= local_Cd->f24 && (arg0->f28 <= local_Cd->f28 && (arg0->f34 >= local_Cd->f14 && (arg0->f34 <= local_Cd->f18 && (arg0->f3C >= local_Cd->f1C && arg0->f3C <= local_Cd->f20))))) {
                    local_8e->f00 = 1;
                    local_8e->f0C = arg0;
                    local_4i = 0;
                    if (0) {
                        func_006648F0("FOUND TEXTURE FORMAT\n");
                    }
                    if (0) {
                        sprintf((int)local_D4p, (int)"PALETTE %d BITS %d RGBA %d:%d:%d:%d\n", arg0->f10, arg0->f28, arg0->f30, arg0->f34, arg0->f38, arg0->f3C);
                        func_006648F0((char *)(int)local_D4p);
                    }
                }
            }
        } else {
            func_006648F0("INVALID TEXTURE DATA POINTER\n");
        }
    }
    return local_4i;
}

/* WHAT IT DOES: is the callback that looks for the texture format of the depth of the screen.
 * HOW: Only an image without a palette is looked at. A format with enough bits per pixel and the
 *      depth of the screen is noted as a near match in f08. It is the answer when its number of
 *      green bits lies between f14 and f18 of the image and its red, green and blue bits are those
 *      of the screen. The log lines for it are switched off.
 * Entry: arg0 the format. arg1 the search record.
 * Exit: 0 to stop the listing, when the format was found or there is nothing to look with, 1 to go
 *      on. The search record holds the count, the near match and the answer. */
/* @implements 0x0068613A ff7 func_0068613A */
int func_0068613A(S_0068613A_8 *arg0, int *arg1)
{
    int local_D8p[50];
    S_0068613A_m10 *local_10d;
    S_0068613A_mC *local_Cf;
    int local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = 0;
    if (local_4i && arg0) {
        local_8f = 1;
        local_Cf = (S_0068613A_mC *)*arg1;
        if (0) {
            func_006648F0("TEXTURE FORMAT CALLBACK 2\n");
        }
        local_Cf->f04++;
        local_10d = local_Cf->f10;
        if (local_10d) {
            if (0) {
                sprintf((int)local_D8p, (int)"2 PALETTE %d BITS %d RGBA %d:%d:%d:%d \n", arg0->f10, arg0->f28, arg0->f30, arg0->f34, arg0->f38, arg0->f3C);
                func_006648F0((char *)(int)local_D8p);
            }
            if (local_10d->f04) {
                if (0) {
                    /* left out by the compiler */
                }
            } else if (arg0->f28 >= local_10d->f24 && arg0->f28 == local_4i->f95C) {
                local_Cf->f08 = arg0;
                if (arg0->f34 >= local_10d->f14 && (arg0->f34 <= local_10d->f18 && (local_4i->f7CC == arg0->f30 && (local_4i->f7D0 == arg0->f34 && local_4i->f7D4 == arg0->f38)))) {
                    local_Cf->f00 = 1;
                    local_Cf->f0C = arg0;
                    local_8f = 0;
                    if (0) {
                        func_006648F0("FOUND TEXTURE FORMAT\n");
                    }
                }
            }
        } else {
            func_006648F0("INVALID TEXTURE DATA POINTER\n");
        }
    }
    return local_8f;
}

/* @draft 0x006862CC ff7 func_006862CC */
int func_006862CC(S_006862CC_8 *arg0, int *arg1)
{
    int local_D4p[50];
    S_006862CC_mC *local_Cd;
    S_006862CC_m8 *local_8e;
    int local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = 1;
        local_8e = (S_006862CC_m8 *)*arg1;
        local_8e->f04++;
        local_Cd = local_8e->f10;
        if (local_Cd) {
            if (0) {
                func_006648F0("TEXTURE FORMAT CALLBACK\n");
                sprintf((int)local_D4p, (int)"PALETTE %d BITS %d RGBA %d:%d:%d:%d \n", arg0->f10, arg0->f28, arg0->f30, arg0->f34, arg0->f38, arg0->f3C);
                func_006648F0((char *)(int)local_D4p);
            }
            if (arg0->f10 && local_Cd->f38 <= arg0->f28) {
                local_8e->f00 = 1;
                local_8e->f0C = arg0;
                local_4i = 0;
                if (0) {
                    func_006648F0("FOUND TEXTURE FORMAT\n");
                }
                if (0) {
                    sprintf((int)local_D4p, (int)"PALETTE %d BITS %d RGBA %d:%d:%d:%d\n", arg0->f10, arg0->f28, arg0->f30, arg0->f34, arg0->f38, arg0->f3C);
                    func_006648F0((char *)(int)local_D4p);
                }
            }
        } else {
            func_006648F0("INVALID TEXTURE DATA POINTER\n");
        }
    }
    return local_4i;
}

/* @draft 0x00686427 ff7 func_00686427 */
void func_00686427(S_00686ACD_8 *arg0)
{
    if (arg0) {
        func_006A19DA(arg0->f8C);
        arg0->f8C = 0;
    }
}

/* @draft 0x00686451 ff7 func_00686451 */
S_00428FFC_mC *func_00686451(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if ((int)arg1->f58 > 0) {
        local_4i = func_006A1AEE((S_00428FFC_mC *)*(int *)((char *)arg1 + 44), (int)arg0, (int)arg1->f34, (int)arg1->f58, (int *)arg1->f60);
        if (local_4i) {
            *(int *)((char *)local_4i + 28) = (int)arg1->fBC;
            local_4i->f20 = (S_00428FFC_mC *)arg1->fC0;
            arg2->f8C = local_4i;
        }
    }
    return local_4i;
}

/* WHAT IT DOES: copies an image into a texture of another pixel format.
 * HOW: Every pixel is first made a 32-bit color: through the palette for one byte, through the
 *      masks of the source for two, three and four bytes. An alpha of 254 is replaced by fC4 when
 *      that is not negative. A visible black pixel becomes 1,1,1 when fCC is 0, so that it stays
 *      apart from the color that stands for transparent. func_0068587C then packs the color for
 *      the target, which is written with its own pixel size and line length.
 * Entry: arg0 the source image: f3C by f40 pixels, f68 bytes each, fD4 the pixels, fD0 the
 *      palette. arg1 the description of the target. arg2 its first line.
 * Exit: the target holds the image. */
/* @implements 0x006864C7 ff7 func_006864C7 */
void func_006864C7(S_006864C7_8 *arg0, S_00428FFC_mC *arg1, S_006864C7_m20 *arg2)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28g;
    int local_24d;
    S_006864C7_m20 *local_20e;
    u8 local_1Cf[4];
    int local_18p;
    int local_14a;
    int local_10o;
    S_006864C7_mC *local_Ck;
    int local_8i[2];

    if (arg0) {
        local_Ck = arg0->fD4;
        local_8i[1] = (int)arg2;
        for (local_14a = 0; local_14a < arg0->f40; local_14a++) {
            local_20e = (S_006864C7_m20 *)local_8i[1];
            for (local_10o = 0; local_10o < arg0->f3C; local_10o++) {
                switch ((u32)arg0->f68) {
                case 1:
                    local_28g = func_00685C80(local_Ck->f00, arg0->fD0, (S_00685C80_10 *)((int)arg0 + 60));
                    local_8i[0] = local_28g;
                    break;
                case 2:
                    local_2Cl = func_00685BA4(*(u16 *)local_Ck, (S_006854F2_1C *)((int)arg0 + 60));
                    local_8i[0] = local_2Cl;
                    break;
                case 3:
                    local_1Cf[0] = local_Ck->f00;
                    local_1Cf[1] = local_Ck->f01;
                    local_1Cf[2] = local_Ck->f02;
                    local_1Cf[3] = 0;
                    local_30 = func_00685BA4(*(int *)local_1Cf, (S_006854F2_1C *)((int)arg0 + 60));
                    local_8i[0] = local_30;
                    break;
                case 4:
                    local_34k = func_00685BA4(*(int *)local_Ck, (S_006854F2_1C *)((int)arg0 + 60));
                    local_8i[0] = local_34k;
                }
                if (*(int *)((char *)local_8i + 3) & 0xff) {
                    local_24d = !arg0->fCC;
                    if ((*(int *)((char *)local_8i + 3) & 0xff) == 254 && arg0->fC4 >= 0) {
                        *(u8 *)((char *)local_8i + 3) = arg0->fC4;
                    }
                    if (0) {
                        /* left out by the compiler */
                    }
                    if (local_24d && ((*(int *)((char *)local_8i + 2) & 0xff) < 1 && ((*(int *)((char *)local_8i + 1) & 0xff) < 1 && (local_8i[0] & 0xff) < 1))) {
                        *(u8 *)((char *)local_8i + 2) = 1;
                        *(u8 *)((char *)local_8i + 1) = 1;
                        *(u8 *)local_8i = 1;
                    }
                }
                local_18p = func_0068587C(local_8i[0], arg1);
                switch ((u32)*(int *)((char *)arg1 + 44)) {
                case 1:
                    local_20e->f00 = local_18p;
                    break;
                case 2:
                    *(s16 *)local_20e = local_18p;
                    break;
                case 3:
                    local_20e->f00 = local_8i[0];
                    local_20e->f01 = *(u8 *)((char *)local_8i + 1);
                    local_20e->f02 = *(u8 *)((char *)local_8i + 2);
                    break;
                case 4:
                    *(int *)local_20e = local_18p;
                }
                *(int *)&local_Ck += arg0->f68;
                *(int *)&local_20e += *(int *)((char *)arg1 + 44);
            }
            local_8i[1] += *(int *)((char *)arg1 + 8);
        }
    }
}

/* @draft 0x00686744 ff7 func_00686744 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00686744(S_006864C7_8 *arg0, S_00686D2E_m4 *arg1, int *arg2)
{
    u8 local_1F4d;
    s16 local_1F0f;
    int local_1ECi;
    S_006864C7_m20 *local_1E8b;
    s16 *local_1E4c;
    S_006864C7_m20 *local_1E0d;
    int local_1DCd;
    int local_1D8a[27];
    int local_16Cm;
    int local_168i;
    int local_164f;
    int local_160h;
    int local_15Ck;
    int local_158d;
    int local_154e;
    int local_150f;
    int local_14Cf;
    int local_148c;
    int unused_144d;
    int local_140d;
    int unused_13Ch[5];
    int local_128b;
    int local_124b;
    int unused_120[20];
    S_0040AA70_m8 *local_D0d;
    int local_CCh[50];
    S_00686744_m4 *local_4i;

    local_1DCd = 0;
    local_16Cm = 0;
    local_168i = 0;
    local_164f = arg0->f3C;
    local_160h = arg0->f40;
    local_15Ck = 0;
    local_4i = (S_00686744_m4 *)(int)local_1D8a;
    memset((char *)local_4i, 0, 108);
    local_4i->f00 = 108;
    if (func_006646C9(((Com25_4 *)arg2)->m25((int)&local_16Cm, (int)local_4i, 1, local_15Ck), "C:\\lib\\src\\graphics\\dx_graph.cpp", 917)) {
        func_0065FBC2(128, (int)&local_150f);
        local_150f = arg0->f3C;
        local_14Cf = arg0->f40;
        local_148c = local_4i->f10;
        func_00685680((S_00685680_8 *)((int)arg1 + 72), (S_006854F2_1C *)(int)&local_150f);
        local_1E4c = (s16 *)arg0->fD4;
        local_1E0d = local_4i->f24;
        if (local_1DCd) {
            sprintf((int)local_CCh, (int)"TEXTURE WIDTH %d HEIGHT %d\n", local_150f, local_14Cf);
            func_006648F0((char *)(int)local_CCh);
        }
        local_D0d = func_00675C8B();
        local_1ECi = local_140d;
        if (local_1ECi) {
            switch (local_128b) {
            case 4:
                for (local_158d = 0; local_158d < local_14Cf; local_158d++) {
                    local_1E8b = local_1E0d;
                    for (local_154e = 0; local_154e < local_150f; local_154e += 2) {
                        local_1F0f = *local_1E4c;
                        local_1F4d = func_00686AA0(local_1F0f);
                        local_1E8b->f00 = local_1F4d;
                        local_1E4c++;
                        (*(int *)&local_1E8b)++;
                    }
                    *(int *)&local_1E0d += local_148c;
                }
                break;
            case 8:
                for (local_158d = 0; local_158d < local_14Cf; local_158d++) {
                    local_1E8b = local_1E0d;
                    for (local_154e = 0; local_154e < local_150f; local_154e++) {
                        local_1E8b->f00 = *local_1E4c;
                        *(int *)&local_1E4c += arg0->f68;
                        *(int *)&local_1E8b += local_124b;
                    }
                    *(int *)&local_1E0d += local_148c;
                }
            }
        } else {
            func_006864C7(arg0, (S_00428FFC_mC *)(int)&local_150f, local_1E0d);
        }
        func_006646C9(((Com32_1 *)arg2)->m32((int)local_4i->f24), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x458);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00686AA0 ff7 func_00686AA0 */
u8 func_00686AA0(u16 arg0)
{
    u8 local_4i;

    local_4i = arg0 & 0xf | (arg0 & 0xf00) >> 4;
    return local_4i;
}

/* @draft 0x00686ACD ff7 func_00686ACD */
void func_00686ACD(S_00686ACD_8 *arg0)
{
    if (arg0) {
        if (arg0->f08) {
            ((Com2_0 *)arg0->f08)->m2();
            arg0->f08 = 0;
        }
        if (arg0->f0C) {
            ((Com2_0 *)arg0->f0C)->m2();
        }
        arg0->f0C = 0;
        if (arg0->f00) {
            ((Com2_0 *)arg0->f00)->m2();
            arg0->f00 = 0;
        }
        if (arg0->f04) {
            ((Com2_0 *)arg0->f04)->m2();
            arg0->f04 = 0;
        }
        func_00686427(arg0);
    }
}

/* @draft 0x00686B78 ff7 func_00686B78 */
void func_00686B78(S_00686B78_8 *arg0)
{
    if (arg0) {
        if (arg0->f08) {
            ((Com2_0 *)arg0->f08)->m2();
            arg0->f08 = 0;
        }
        if (arg0->f0C) {
            ((Com2_0 *)arg0->f0C)->m2();
        }
        arg0->f0C = 0;
        if (arg0->f00) {
            ((Com2_0 *)arg0->f00)->m2();
            arg0->f00 = 0;
        }
        if (arg0->f04) {
            ((Com2_0 *)arg0->f04)->m2();
            arg0->f04 = 0;
        }
    }
}

/* @draft 0x00686C17 ff7 func_00686C17 */
void func_00686C17(S_00686ACD_8 *arg0)
{
    S_0066003E_m8 *local_4i;

    if (arg0) {
        local_4i = func_0066667E(func_00675C8B());
        ((int (*)(int))local_4i->f4C)((int)arg0);
        func_00686427(arg0);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x4bd);
    }
}

/* @draft 0x00686C65 ff7 func_00686C65 */
void func_00686C65(S_00686ACD_8 *arg0)
{
    S_0065F610_mD8 *local_10i;
    S_0065F610_mD8 *local_Cd;
    S_00686ACD_8 *local_8e;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (arg0) {
        local_8e = arg0;
        local_10i = func_006A2282(1, (int)local_8e, (int)func_0067E1D3, local_4i->f914);
        local_Cd = local_10i;
        if (local_Cd) {
            local_Cd->f18--;
            if (local_Cd->f18 <= 0) {
                func_00686C17((S_00686ACD_8 *)local_Cd->f1C);
                if (local_Cd->f10 <= 0) {
                    func_006A22F8(local_Cd, local_4i->f914);
                }
            }
        } else {
            func_00686C17(arg0);
        }
    }
}

/* @draft 0x00686D07 ff7 func_00686D07 */
S_00428FFC_mC *func_00686D07(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 160, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x4e6);
    return local_4i;
}

/* @draft 0x00686D2E ff7 func_00686D2E */
S_00428FFC_mC *func_00686D2E(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    int local_F4b;
    int local_F0p;
    int local_ECa[27];
    int local_80d[27];
    S_00686D2E_m14 *local_14b;
    int local_10;
    S_0040AA70_m8 *local_Ci;
    S_00428FFC_mC *local_8h;
    S_00686D2E_m4 *local_4i;

    local_10 = 0;
    local_14b = (S_00686D2E_m14 *)(int)local_ECa;
    local_4i = (S_00686D2E_m4 *)(int)local_80d;
    local_Ci = func_00675C8B();
    if (local_Ci && arg2) {
        if (!arg0) {
            arg0 = func_00686D07();
        }
        if (arg0) {
            arg0->f84 = arg1;
            arg0->f80 = arg2;
            *(Block108 *)local_4i = *(Block108 *)arg2->f80;
            local_4i->f48 = 32;
            local_4i->f04 = 0x1007;
            local_4i->f68 = 0x1800;
            local_4i->f0C = arg1->f3C;
            local_4i->f08 = arg1->f40;
            *(Block108 *)local_14b = *(Block108 *)arg2->f80;
            local_14b->f48 = 32;
            local_14b->f04 = 0x1007;
            local_14b->f68 = 0x4001000;
            local_14b->f0C = arg1->f3C;
            local_14b->f08 = arg1->f40;
            local_F0p = 0;
            if (func_006646C9(((Com6_3 *)local_Ci->f74)->m6((int)local_4i, (int)arg0, 0), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x52a)) {
                func_00686744((S_006864C7_8 *)arg1, local_4i, (int *)*(int *)arg0);
                if (*(int *)((char *)arg1 + 8)) {
                    func_0067967E(local_Ci->f978, (int *)*(int *)arg0);
                }
                local_8h = 0;
                if (*(int *)((char *)arg2 + 16)) {
                    local_8h = func_00686451((S_00428FFC_mC *)*(int *)((char *)arg2 + 40), arg1, arg0);
                    if (local_8h) {
                        arg0->f8C = local_8h;
                    } else {
                        local_F0p = 1;
                    }
                }
                if (!local_F0p && (*(int *)arg0 && (func_006646C9(((Com0_2 *)*(int *)arg0)->m0((int)D_007AE120, (int)arg0 + 4), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x549) && func_006646C9(((Com6_3 *)local_Ci->f74)->m6((int)local_14b, (int)arg0 + 8, 0), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x54c)))) {
                    if (*(int *)((char *)arg2 + 16) && local_8h) {
                        func_006A1780(local_8h, (int *)*(int *)((char *)arg0 + 8));
                    }
                    if (*(int *)((char *)arg1 + 8)) {
                        func_0067967E(local_Ci->f978, (int *)*(int *)((char *)arg0 + 8));
                    }
                    if (*(int *)((char *)arg0 + 8) && (func_006646C9(((Com0_2 *)*(int *)((char *)arg0 + 8))->m0((int)D_007AE120, (int)arg0 + 12), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x564) && func_006646C9(((Com5_1 *)*(int *)((char *)arg0 + 12))->m5(*(int *)((char *)arg0 + 4)), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x567))) {
                        local_F4b = 0;
                        if (local_Ci->f984) {
                            local_F4b = 0;
                            if (func_006646C9(((Com3_2 *)*(int *)((char *)arg0 + 12))->m3((int)local_Ci->f2E0, (int)arg0 + 124), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x577)) {
                                local_F4b = 1;
                            }
                        }
                        if (local_F4b) {
                            arg0->f10 = 1.51e-43f;
                            if (func_006646C9(((Com22_1 *)*(int *)((char *)arg0 + 8))->m22((int)arg0 + 16), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x580)) {
                                if (0) {
                                    if ((int)arg0->f78 & 0x4000) {
                                        func_006648F0("TEXTURE LOADED INTO VIDEO MEMORY\n");
                                    } else {
                                        func_006648F0("TEXTURE LOADED INTO SYSTEM MEMORY\n");
                                    }
                                }
                                local_10 = 1;
                            }
                        }
                    }
                }
                if (*(int *)arg0) {
                    ((Com2_0 *)*(int *)arg0)->m2();
                    arg0->f00 = 0.0f;
                }
            }
        }
    }
    if (!local_10) {
        func_00686C65((S_00686ACD_8 *)arg0);
        arg0 = 0;
    }
    return arg0;
}

/* @draft 0x00687155 ff7 func_00687155 */
S_00428FFC_mC *func_00687155(S_00428FFC_mC *arg0)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (arg0 && local_4i) {
        func_006646C9(((Com27_0 *)*(int *)((char *)arg0 + 8))->m27(), "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x5b2);
        func_00686ACD((S_00686ACD_8 *)arg0);
        arg0 = func_00686D2E(arg0, arg0->f84, arg0->f80);
        if (arg0) {
            arg0->f88 = 0;
        }
    }
    return arg0;
}

/* @draft 0x006871DB ff7 func_006871DB */
S_00428FFC_mC *func_006871DB(int arg0, S_00428FFC_mC *arg1, int arg2)
{
    S_0065F610_mD8 *local_18;
    S_00428FFC_mC *local_14g;
    S_0065F610_mD8 *local_10e;
    S_0066003E_m8 *local_Cg;
    S_00428FFC_mC *local_8g;
    S_0040AA70_m8 *local_4i;

    local_14g = 0;
    local_4i = func_00675C8B();
    if (arg1) {
        local_Cg = func_0066667E(local_4i);
        local_8g = arg1;
        local_18 = func_006A2282(0, (int)local_8g, (int)func_0067E1D3, local_4i->f914);
        local_10e = local_18;
        if (local_10e) {
            if (local_10e->f18 <= 0) {
                local_10e->f18 = 1;
                local_14g = (S_00428FFC_mC *)((int (*)(int, int, int))local_Cg->f50)(0, (int)arg1, arg2);
                if (local_14g) {
                    local_10e->f1C = local_14g;
                }
            } else {
                local_10e->f18++;
                local_14g = local_10e->f1C;
            }
        } else {
            local_14g = (S_00428FFC_mC *)((int (*)(int, int, int))local_Cg->f50)(0, (int)arg1, arg2);
        }
    }
    return local_14g;
}

/* @draft 0x006872AC ff7 func_006872AC */
S_00428FFC_mC *func_006872AC(S_00673C7E_8 *arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2)
{
    S_00428FFC_mC *local_8a;
    int local_4i;

    local_8a = 0;
    if (arg1 && arg2) {
        *(int *)((char *)arg1 + 44) = (int)arg0->f58;
        local_4i = func_00685D6E(arg0, arg1, arg2);
        local_8a = func_006871DB((int)arg0, arg1, local_4i);
    }
    return local_8a;
}

/* @draft 0x00687306 ff7 func_00687306 */
void func_00687306(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_0065F610((int)arg0->fD8, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x614);
        func_0065F610((int)arg0->fC0, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x615);
        func_0065F610((int)arg0->f60, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x616);
        func_0065F610((int)arg0->fD4, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x617);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x619);
    }
}

/* @draft 0x00687398 ff7 func_00687398 */
void func_00687398(S_00428FFC_mC *arg0)
{
    S_0065F610_mD8 *local_10i;
    S_0065F610_mD8 *local_Cd;
    S_00428FFC_mC *local_8e;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (arg0) {
        local_8e = arg0;
        local_10i = func_006A2282(0, (int)local_8e, (int)func_0067E1D3, local_4i->f914);
        local_Cd = local_10i;
        if (local_Cd) {
            local_Cd->f10--;
            if (local_Cd->f10 <= 0) {
                func_00687306((S_00428FFC_mC *)local_Cd->f14);
                if (local_Cd->f18 <= 0) {
                    func_006A22F8(local_Cd, local_4i->f914);
                }
            }
        } else {
            func_00687306(arg0);
        }
    }
}

/* @draft 0x0068743A ff7 func_0068743A */
S_00428FFC_mC *func_0068743A(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 236, "C:\\lib\\src\\graphics\\dx_graph.cpp", 0x643);
    if (local_4i) {
        local_4i->f00 = 1e-45f;
        local_4i->fC4 = (S_00428FFC_mC *)255;
        local_4i->fC8 = (S_00428FFC_mC *)4;
    }
    return local_4i;
}

/* @draft 0x0068748A ff7 func_0068748A */
S_00428FFC_mC *func_0068748A(S_0067D642_8 *arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_Cb;
    int local_8;
    S_00428FFC_mC *local_4i;

    local_8 = 1;
    local_4i = func_0068743A();
    if (local_4i) {
        local_Cb = func_0067D642(arg0, arg1);
        if (local_Cb) {
            if (func_0067DB71(236, (int)local_4i, (S_0067DB71_10 *)local_Cb)) {
                local_4i->fD4 = 0;
                local_4i->fD8 = 0;
                local_4i->fC0 = 0;
                local_4i->f60 = 0;
                if (*(int *)local_4i == 1) {
                    local_8 = 0;
                    if (local_4i->f4C) {
                        local_4i->f60 = func_0067DD90(4, (int)local_4i->f58, (S_0067DB71_10 *)local_Cb);
                        if (!local_4i->f60) {
                            local_8 = 1;
                        }
                    }
                    if (!local_8) {
                        local_4i->fD4 = (S_00428FFC_mC *)func_0067DD90((int)local_4i->f68, (int)local_4i->f3C * (int)local_4i->f40, (S_0067DB71_10 *)local_Cb);
                        if (!local_4i->fD4) {
                            local_8 = 1;
                        }
                    }
                    if (!local_8 && local_4i->fBC) {
                        local_4i->fC0 = func_0067DD90(1, (int)local_4i->f30, (S_0067DB71_10 *)local_Cb);
                        if (!local_4i->fC0) {
                            local_8 = 1;
                        }
                    }
                }
            }
            func_0067D601(local_Cb);
        }
    }
    if (local_8) {
        func_00687398(local_4i);
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x0068760D ff7 func_0068760D */
S_00428FFC_mC *func_0068760D(S_0067D642_8 *arg0, S_00428FFC_mC *arg1)
{
    S_0065F610_mD8 *local_1A4d;
    int local_1A0b[50];
    S_0065F610_mD8 *local_D8k;
    S_00428FFC_mC *local_D4j;
    S_00428FFC_mC *local_D0i;
    S_0040AA70_m8 *local_CCj;
    int local_C8d[50];

    local_D4j = 0;
    local_CCj = func_00675C8B();
    local_D0i = func_0067E099(0, (s8 *)arg1, 0);
    if (local_D0i) {
        local_1A4d = func_006A2245(local_D0i, (int)func_0067E1BE, local_CCj->f914);
        local_D8k = local_1A4d;
        if (local_D8k) {
            func_0067DFF6(local_D0i);
            local_D8k->f10++;
            local_D4j = (S_00428FFC_mC *)local_D8k->f14;
            if (0) {
                sprintf((int)local_1A0b, (int)"TEXTURE DATA %s USAGE %d\n", (int)arg1, local_D8k->f10);
                func_006648F0((char *)(int)local_1A0b);
            }
        } else {
            local_D4j = func_0068748A(arg0, arg1);
            if (local_D4j) {
                func_006A22DB(local_D0i, local_CCj->f914);
                local_D0i->f10 = 1e-45f;
                *(int *)((char *)local_D0i + 20) = (int)local_D4j;
            } else {
                func_0067DFF6(local_D0i);
            }
        }
    }
    if (!local_D4j) {
        sprintf((int)local_C8d, (int)"ERROR: COULD NOT LOAD TEXTURE DATA FILE %s\n", (int)arg1);
        func_006648F0((char *)(int)local_C8d);
    }
    return local_D4j;
}

/* @draft 0x00687798 ff7 func_00687798 */
int func_00687798(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_D4p;
    int local_D0;
    int local_CCl[50];
    int local_4i;

    local_D0 = 1;
    local_4i = (int)D_00DA4264;
    if (arg1 && arg1->fD4) {
        local_D4p = func_0067DB47(3, arg0);
        if (local_D4p) {
            if (func_0067DC95(236, (int)arg1, (S_0067DC95_10 *)local_D4p)) {
                local_D0 = 0;
                if (arg1->f4C && arg1->f60) {
                    if ((int)arg1->f58 <= 0) {
                        local_4i = (int)" NO PALETTE.";
                        local_D0 = 1;
                    } else {
                        if (func_0067DC95((int)arg1->f58 * 4, (int)arg1->f60, (S_0067DC95_10 *)local_D4p)) {
                        } else {
                            local_D0 = 1;
                        }
                    }
                }
                if (!local_D0) {
                    if (func_0067DC95((int)arg1->f68 * (int)arg1->f3C * (int)arg1->f40, (int)arg1->fD4, (S_0067DC95_10 *)local_D4p)) {
                    } else {
                        local_D0 = 1;
                    }
                }
                if (!local_D0 && arg1->fBC) {
                    if (func_0067DC95((int)arg1->f30, (int)arg1->fC0, (S_0067DC95_10 *)local_D4p)) {
                    } else {
                        local_D0 = 1;
                    }
                }
            }
            func_0067D601(local_D4p);
        }
    }
    if (local_D0) {
        sprintf((int)local_CCl, (int)"ERROR: COULD NOT SAVE TEXTURE DATA TO FILE %s%s\n", (int)arg0, local_4i);
        func_006648F0((char *)(int)local_CCl);
    }
    return !local_D0;
}

/* @draft 0x00687954 ff7 func_00687954 */
int func_00687954(S_00687954_8 *arg0, int *arg1)
{
    S_00687954_mCC *local_CCp;
    int local_C8d[50];

    local_CCp = arg0->f14;
    if (local_CCp) {
        sprintf((int)local_C8d, (int)"REGISTRY TEXTURE DATA FILE: %s  USAGE: %d %d W:%d H:%d \n", arg0->f04, arg0->f10, arg0->f18, local_CCp->f3C, local_CCp->f40);
        func_006648F0((char *)(int)local_C8d);
        *arg1 += local_CCp->f3C * local_CCp->f40;
    }
    return 1;
}

/* @draft 0x006879E6 ff7 func_006879E6 */
void func_006879E6(int *arg0)
{
    int local_CCp;
    int local_C8d[50];

    local_CCp = 0;
    func_006A2315((int)func_00687954, (int)&local_CCp, arg0);
    sprintf((int)local_C8d, (int)"REGISTRY TEXTURE DATA TOTAL PIXEL SIZE: %d\n", local_CCp);
    func_006648F0((char *)(int)local_C8d);
}

/* @draft 0x00687A3F ff7 func_00687A3F */
int func_00687A3F(int arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, int arg3, S_00428FFC_mC *arg4)
{
    int local_4i;

    local_4i = 0;
    if (arg4 && arg4->f8C) {
        local_4i = func_006609E2(arg0, arg1, arg2, arg3, arg4->f8C);
        arg4->f88 = (S_00428FFC_mC *)-1;
    }
    return local_4i;
}
