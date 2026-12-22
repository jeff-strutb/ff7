#include "game.h"

/* @draft 0x00695400 ff7 func_00695400 */
void func_00695400(S_00695761_mD0 *arg0)
{
    int local_14i;
    int local_10d;
    S_00695400_mC *local_Cf;
    int local_8f;
    int local_4i;

    if (arg0) {
        local_Cf = (S_00695400_mC *)((int)arg0->f0C + 4);
        local_8f = local_Cf->f04;
        local_14i = local_Cf->f06;
        arg0->f24 = 0;
        arg0->f28 = 0;
        arg0->f2C = 0;
        switch (arg0->f10) {
        case 4:
            local_8f *= 4;
            arg0->f24 = local_Cf->f00 % 64;
            arg0->f24 *= 4;
            arg0->f28 = local_Cf->f02 % 256;
            arg0->f2C = local_Cf->f00 / 64;
            arg0->f2C += local_Cf->f02 / 256 * 16;
            break;
        case 8:
            local_8f *= 2;
            arg0->f24 = local_Cf->f00 % 128;
            arg0->f24 *= 2;
            arg0->f28 = local_Cf->f02 % 256;
            arg0->f2C = local_Cf->f00 / 128;
            arg0->f2C += local_Cf->f02 / 256 * 8;
            break;
        case 16:
            local_8f = local_8f;
            arg0->f24 = local_Cf->f00 % 256;
            arg0->f24 = arg0->f24;
            arg0->f28 = local_Cf->f02 % 256;
            arg0->f2C = local_Cf->f00 / 256;
            arg0->f2C += local_Cf->f02 / 256 * 4;
            break;
        case 24:
            local_8f = local_8f * 2 / 3;
        }
        arg0->f24 = 0;
        arg0->f28 = 0;
        local_10d = local_8f;
        if (!func_0068E940(local_8f)) {
            local_10d = func_0068E970(local_8f);
        }
        local_4i = local_14i;
        if (!func_0068E940(local_14i)) {
            local_4i = func_0068E970(local_14i);
        }
        arg0->f1C = local_10d;
        arg0->f20 = local_4i;
    }
}

/* @draft 0x006956BA ff7 func_006956BA */
void func_006956BA(S_00695761_mD0 *arg0)
{
    if (arg0) {
        if (arg0->f0C) {
            func_0065F610((int)arg0->f0C->f0C, "C:\\lib\\src\\polygon\\tim.cpp", 94);
            func_0065F610((int)arg0->f0C, "C:\\lib\\src\\polygon\\tim.cpp", 95);
        }
        if (arg0->f08) {
            func_0065F610((int)arg0->f08->f0C, "C:\\lib\\src\\polygon\\tim.cpp", 100);
            func_0065F610((int)arg0->f08, "C:\\lib\\src\\polygon\\tim.cpp", 101);
        }
        func_0065F610((int)arg0->f00, "C:\\lib\\src\\polygon\\tim.cpp", 104);
        func_0065F610((int)arg0, "C:\\lib\\src\\polygon\\tim.cpp", 105);
    }
}

/* @draft 0x00695761 ff7 func_00695761 */
S_00695761_mD0 *func_00695761(S_0067D642_8 *arg0, S_00428FFC_mC *arg1)
{
    int local_E0o;
    int local_DCp;
    S_00428FFC_mC *local_D8k;
    int local_D4j;
    S_00695761_mD0 *local_D0i;
    int local_CCj[50];
    S_00695761_m4 *local_4i;

    local_D4j = 1;
    local_D0i = (S_00695761_mD0 *)func_0065FA29(1, 68, "C:\\lib\\src\\polygon\\tim.cpp", 119);
    if (local_D0i) {
        local_D0i->f00 = func_0065FA29(1, 8, "C:\\lib\\src\\polygon\\tim.cpp", 122);
        local_4i = (S_00695761_m4 *)local_D0i->f00;
        if (local_4i) {
            local_D8k = func_0067D642(arg0, arg1);
            if (local_D8k) {
                if (func_0067DB71(8, (int)local_D0i->f00, (S_0067DB71_10 *)local_D8k)) {
                    if ((local_4i->f00 & 0xff) == 16) {
                        if (!(local_4i->f00 & 0xff00)) {
                            if (local_4i->f04 & 8) {
                                local_D0i->f08 = (S_00695761_mD0_8 *)func_0065FA29(1, 16, "C:\\lib\\src\\polygon\\tim.cpp", 141);
                                if (local_D0i->f08 && (func_0067DB71(4, (int)local_D0i->f08, (S_0067DB71_10 *)local_D8k) && func_0067DB71(8, (int)local_D0i->f08 + 4, (S_0067DB71_10 *)local_D8k))) {
                                    local_DCp = local_D0i->f08->f00 - 12;
                                    if (local_DCp > 0) {
                                        local_D0i->f08->f0C = func_0067DD90(local_DCp, 1, (S_0067DB71_10 *)local_D8k);
                                        if (local_D0i->f08->f0C) {
                                            switch (*(int *)((char *)local_D0i->f00 + 4) & 7) {
                                            case 0:
                                                local_D0i->f04 = local_DCp / 32;
                                                break;
                                            case 1:
                                                local_D0i->f04 = local_DCp / 512;
                                            }
                                            local_D4j = 0;
                                        }
                                    }
                                }
                            } else {
                                local_D4j = 0;
                            }
                            if (!local_D4j) {
                                local_D4j = 1;
                                local_D0i->f0C = (S_00695761_mD0_C *)func_0065FA29(1, 16, "C:\\lib\\src\\polygon\\tim.cpp", 183);
                                if (local_D0i->f0C && (func_0067DB71(4, (int)local_D0i->f0C, (S_0067DB71_10 *)local_D8k) && func_0067DB71(8, (int)local_D0i->f0C + 4, (S_0067DB71_10 *)local_D8k))) {
                                    local_E0o = local_D0i->f0C->f00 - 12;
                                    if (local_E0o > 0) {
                                        local_D0i->f0C->f0C = func_0067DD90(local_E0o, 1, (S_0067DB71_10 *)local_D8k);
                                        if (local_D0i->f0C->f0C) {
                                            switch (*(int *)((char *)local_D0i->f00 + 4) & 7) {
                                            case 0:
                                                local_D0i->f10 = 4;
                                                local_D0i->f14 = local_D0i->f0C->f08 * 4;
                                                local_D0i->f18 = local_D0i->f0C->f0A;
                                                break;
                                            case 1:
                                                local_D0i->f10 = 8;
                                                local_D0i->f14 = local_D0i->f0C->f08 * 2;
                                                local_D0i->f18 = local_D0i->f0C->f0A;
                                                break;
                                            case 2:
                                                local_D0i->f10 = 16;
                                                local_D0i->f14 = local_D0i->f0C->f08;
                                                local_D0i->f18 = local_D0i->f0C->f0A;
                                                break;
                                            case 3:
                                                local_D0i->f10 = 24;
                                                local_D0i->f14 = local_D0i->f0C->f08 * 2 / 3;
                                                local_D0i->f18 = local_D0i->f0C->f0A;
                                            }
                                            func_00695400(local_D0i);
                                            local_D4j = 0;
                                        }
                                    } else {
                                        local_D4j = 0;
                                    }
                                }
                            }
                        } else {
                            sprintf((int)local_CCj, (int)"ERROR: INCORRECT TIM VERSION FOR FILE %s \n", (int)arg1);
                            func_006648F0((char *)(int)local_CCj);
                        }
                    } else {
                        sprintf((int)local_CCj, (int)"ERROR: FILE %s IS NOT A TIM FILE \n", (int)arg1);
                        func_006648F0((char *)(int)local_CCj);
                    }
                }
                func_0067D601(local_D8k);
            }
        }
    }
    if (local_D4j) {
        func_006956BA(local_D0i);
        local_D0i = 0;
    }
    return local_D0i;
}

/* @draft 0x00695C58 ff7 func_00695C58 */
S_00695761_mD0 *func_00695C58(S_00428FFC_mC *arg0)
{
    int local_10m[4];

    func_0067D5E6(0, (int *)(int)local_10m);
    return func_00695761((S_0067D642_8 *)(int)local_10m, arg0);
}

/* @draft 0x00695C80 ff7 func_00695C80 */
int func_00695C80(int arg0, int arg1)
{
    int local_4i;

    local_4i = 0;
    switch (arg0) {
    case 0:
        local_4i = arg1 * 4;
        break;
    case 1:
        local_4i = arg1 * 2;
        break;
    case 2:
        local_4i = arg1;
        break;
    case 3:
        local_4i = arg1 * 2 / 3;
    }
    return local_4i;
}

/* @draft 0x00695CE7 ff7 func_00695CE7 */
int func_00695CE7(int arg0)
{
    int local_4i;

    local_4i = arg0 & 0xf | (arg0 & 0xf0) * 16 | (arg0 & 0xf00) * 256 | (arg0 & 0xf000) << 12;
    return local_4i;
}

/* @draft 0x00695D25 ff7 func_00695D25 */
u8 func_00695D25(u16 arg0)
{
    u8 local_4i;

    local_4i = arg0 & 0xf | (arg0 & 0xf00) >> 4;
    return local_4i;
}

/* WHAT IT DOES: Makes a texture from a TIM image or from one part of it.
 * HOW: A paletted image gets its colours turned into 32 bits, with alpha set by the colour
 * word: 0 is clear, a set top bit gives 254. If a clear colour is not the first of its palette
 * it is swapped to the front and the pixels follow. The pixels are copied by their depth of 4,
 * 8, 16 or 24 bits. A size that is not a power of two is padded, and the edge pixels are
 * repeated if the image asks for it. The debug messages are switched off.
 * Entry: left, top, width and height of the part, or sizes of 0 for the whole image; the TIM
 * image; its name for messages.
 * Exit: returns the texture, or 0. */
/* @implements 0x00695D52 ff7 func_00695D52 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_00428FFC_mC *func_00695D52(int arg0, int arg1, int arg2, int arg3, S_00695D52_18 *arg4, S_00428FFC_mC *arg5)
{
    int local_47Ch;
    int local_478e;
    int local_474e;
    S_00428FFC_mC *local_470f;
    S_00428FFC_mC *local_46Ci;
    S_00428FFC_mC *local_468f;
    int local_464f;
    int local_460d[50];
    int local_398c;
    int local_394d;
    int local_390d;
    u16 local_38Ch;
    int local_388;
    u8 *local_384e;
    int local_380e;
    s16 *local_37Ce;
    u8 *local_378b;
    int local_374b;
    int local_370c;
    int local_36Cf;
    int local_368c[50];
    S_00695D52_m2A0 *local_2A0b;
    int local_29Ch;
    int local_298d;
    S_00428FFC_mC *local_294e;
    int local_290;
    S_00695D52_m28C *local_28Ci;
    int local_288f;
    int *local_284f;
    int local_280f;
    int local_27Cf[50];
    u16 local_1B4m;
    int local_1B0n[50];
    int local_E8j;
    int *local_E4j;
    int local_E0j;
    S_00428FFC_mC *local_DCm;
    int local_D8g;
    S_006854F2_1C *local_D4g;
    int local_D0h;
    int local_CCk;
    int local_C8;
    int local_C4i;
    S_00695D52_mC0 *local_C0i;
    S_00428FFC_mC *local_BCl;
    int local_B8f;
    int local_B4f;
    int local_B0f;
    int local_ACj;
    int local_A8g;
    int local_A4g;
    S_006854F2_1C *local_A0g;
    int local_9Cm;
    int local_98j;
    int *local_94;
    int local_90j;
    int local_8Cn;
    int local_88k;
    int local_84k;
    int local_80l[32];

    local_D4g = (S_006854F2_1C *)(int)local_80l;
    memset((char *)local_D4g, 0, 128);
    if (arg2 > 0 && arg3 > 0) {
        local_CCk = 0;
    } else {
        local_CCk = 1;
    }
    local_D0h = 1;
    local_BCl = 0;
    if (arg4) {
        local_BCl = func_0068743A();
        if (local_BCl) {
            local_E4j = 0;
            local_A0g = (S_006854F2_1C *)((int)local_BCl + 60);
            local_C0i = arg4->f0C;
            local_84k = 16;
            local_90j = 31;
            local_A8g = 992;
            local_D8g = 0x7c00;
            local_8Cn = 0x8000;
            func_006854F2(local_84k, local_90j, local_A8g, local_D8g, local_8Cn, local_D4g);
            local_C4i = 0;
            local_98j = 0;
            local_BCl->f04 = 0.0f;
            local_BCl->f08 = 0.0f;
            local_BCl->f0C = 0.0f;
            local_BCl->f14 = 6e-45f;
            local_BCl->f18 = 1.1e-44f;
            local_BCl->f1C = 0.0f;
            local_BCl->f20 = (S_00428FFC_mC *)8;
            local_BCl->f24 = 1.1e-44f;
            local_BCl->f28 = 4.5e-44f;
            local_BCl->fE4 = arg4->f0C->f04;
            local_BCl->fE8 = arg4->f0C->f06;
            switch (arg4->f00->f04 & 7) {
            case 0:
            case 1:
                local_A0g->f28 = 8;
                local_A0g->f2C = 1;
                switch (arg4->f00->f04 & 7) {
                case 0:
                    local_BCl->f34 = (S_00428FFC_mC *)16;
                    local_BCl->f38 = (S_00428FFC_mC *)4;
                    break;
                case 1:
                    local_BCl->f34 = (S_00428FFC_mC *)256;
                    local_BCl->f38 = (S_00428FFC_mC *)8;
                }
                if ((int)local_BCl->f34 > 0) {
                    local_BCl->f30 = arg4->f04;
                }
                local_A0g->f10 = 1;
                local_A0g->f14 = 8;
                local_A0g->f18 = 0;
                if (arg4->f38) {
                    local_A0g->f1C = local_BCl->f34;
                } else {
                    local_A0g->f1C = (S_00428FFC_mC *)((int)local_BCl->f34 * (int)local_BCl->f30);
                }
                local_A0g->f20 = local_BCl->f34;
                local_A0g->f24 = (S_0063F873_m10_24 *)func_0065FA29((int)local_A0g->f1C, 4, "C:\\lib\\src\\polygon\\tim.cpp", 468);
                if (0) {
                    sprintf((int)local_1B0n, (int)"%s TOTAL PALETTES %d ENTRIES PER PALETTE %d \n", (int)arg5, (int)local_BCl->f30, (int)local_BCl->f34);
                    func_006648F0((char *)(int)local_1B0n);
                }
                local_BCl->fDC = (S_00428FFC_mC *)arg4->f08->f04;
                local_BCl->fE0 = (S_00428FFC_mC *)arg4->f08->f06;
                if (arg4->f38) {
                    local_E8j = arg4->f3C * (int)local_A0g->f20;
                    local_DCm = (S_00428FFC_mC *)(local_E8j + (int)local_A0g->f20);
                } else {
                    local_E8j = 0;
                    local_DCm = local_A0g->f1C;
                }
                local_C8 = 0;
                for (local_E0j = local_E8j; local_E0j < (int)local_DCm; local_E0j++) {
                    local_1B4m = arg4->f08->f0C[local_E0j];
                    if (!local_1B4m) {
                        *(int *)((char *)local_A0g->f24 + local_C8 * 4) = 0;
                        local_C4i = 1;
                    } else if (local_1B4m & 0x8000) {
                        if (local_1B4m & ~0x8000) {
                            local_478e = func_00685BA4(local_1B4m, local_D4g);
                            *(int *)((char *)local_A0g->f24 + local_C8 * 4) = local_478e;
                            local_A0g->f24[local_C8].f03 = 254;
                            if (local_A0g->f24[local_C8].f02 < 1 && (local_A0g->f24[local_C8].f01 < 1 && local_A0g->f24[local_C8].f00 < 1)) {
                                if (0) {
                                    local_A0g->f24[local_C8].f02 = 255;
                                    local_A0g->f24[local_C8].f01 = 0;
                                    local_A0g->f24[local_C8].f00 = 0;
                                    local_A0g->f24[local_C8].f03 = 255;
                                }
                            } else {
                                local_98j = 1;
                            }
                        } else {
                            local_A0g->f24[local_C8].f02 = 1;
                            local_A0g->f24[local_C8].f01 = 1;
                            local_A0g->f24[local_C8].f00 = 1;
                            local_A0g->f24[local_C8].f03 = 255;
                            if (0) {
                                local_A0g->f24[local_C8].f02 = 255;
                                local_A0g->f24[local_C8].f01 = 0;
                                local_A0g->f24[local_C8].f00 = 0;
                                local_A0g->f24[local_C8].f03 = 255;
                            }
                        }
                    } else {
                        local_47Ch = func_00685BA4(local_1B4m, local_D4g);
                        *(int *)((char *)local_A0g->f24 + local_C8 * 4) = local_47Ch;
                        local_A0g->f24[local_C8].f03 = 255;
                        if (0) {
                            if (local_A0g->f24[local_C8].f02 < 1 && (local_A0g->f24[local_C8].f01 < 1 && local_A0g->f24[local_C8].f00 < 1)) {
                                *(int *)((char *)local_A0g->f24 + local_C8 * 4) = 0;
                            }
                        }
                    }
                    if (0) {
                        local_A0g->f24[local_C8].f02 = 255;
                        local_A0g->f24[local_C8].f01 = 0;
                        local_A0g->f24[local_C8].f00 = 0;
                        local_A0g->f24[local_C8].f03 = 255;
                    }
                    if (0) {
                        if (!local_C8) {
                            sprintf((int)local_27Cf, (int)"TIM FILE %s \n", (int)arg5);
                            func_006648F0((char *)(int)local_27Cf);
                        }
                        sprintf((int)local_27Cf, (int)"PALETTE INDEX %d RGBA %2X %2X %2X %2X \n", local_C8, local_A0g->f24[local_C8].f02, local_A0g->f24[local_C8].f01, local_A0g->f24[local_C8].f00, local_A0g->f24[local_C8].f03);
                        func_006648F0((char *)(int)local_27Cf);
                    }
                    local_C8++;
                }
            }
            if (local_C4i && (int)local_A0g->f1C > 0) {
                local_E4j = (int *)func_0065FA29((int)local_A0g->f1C, 4, "C:\\lib\\src\\polygon\\tim.cpp", 612);
                for (local_C8 = 0; local_C8 < (int)local_BCl->f34; local_C8++) {
                    local_E4j[local_C8] = local_C8;
                }
                if (arg4->f34) {
                    if (arg4->f38) {
                        local_290 = arg4->f3C;
                        local_294e = (S_00428FFC_mC *)(local_290 + 1);
                    } else {
                        local_290 = 0;
                        local_294e = local_BCl->f30;
                    }
                    local_28Ci = (S_00695D52_m28C *)local_A0g->f24;
                    for (local_280f = local_290; local_280f < (int)local_294e; local_280f++) {
                        local_298d = 0;
                        local_29Ch = 0;
                        local_284f = (int *)local_28Ci;
                        local_288f = *local_284f;
                        for (local_C8 = 0; local_C8 < (int)local_BCl->f34; local_C8++) {
                            local_E4j[local_C8] = local_C8;
                            if (!local_28Ci->f00) {
                                if (!local_C8) {
                                    if (0) {
                                        *(u8 *)((char *)local_28Ci + 2) = 255;
                                        *(u8 *)((char *)local_28Ci + 1) = 0;
                                        *(u8 *)local_28Ci = 0;
                                        *(u8 *)((char *)local_28Ci + 3) = 255;
                                    }
                                    local_298d = 1;
                                } else {
                                    if (local_298d) {
                                        local_298d = 1;
                                    } else {
                                        *local_284f = 0;
                                        local_28Ci->f00 = local_288f;
                                        *local_E4j = local_C8;
                                        if (0) {
                                            func_006648F0("COLOR SWAP \n");
                                        }
                                        local_298d = 1;
                                    }
                                    local_E4j[local_C8] = 0;
                                    local_29Ch = 1;
                                }
                            }
                            local_28Ci++;
                        }
                    }
                }
            }
            if ((int)local_A0g->f1C > 0) {
                local_2A0b = (S_00695D52_m2A0 *)local_A0g->f24;
                for (local_C8 = 0; local_C8 < (int)local_A0g->f1C; local_C8++) {
                    if (arg4->f30 & 0x10000) {
                        if (!local_C8) {
                            sprintf((int)local_368c, (int)"TIM FILE %s \n", (int)arg5);
                            func_006648F0((char *)(int)local_368c);
                        }
                        sprintf((int)local_368c, (int)"P %03d RGBA %2X %2X %2X %2X \n", local_C8, *(u8 *)((char *)local_2A0b + 2), *(u8 *)((char *)local_2A0b + 1), *(u8 *)local_2A0b, *(u8 *)((char *)local_2A0b + 3));
                        func_006648F0((char *)(int)local_368c);
                    }
                    if (arg4->f30 & 1 && (*(u8 *)((char *)local_2A0b + 2) <= arg4->f42 && (*(u8 *)((char *)local_2A0b + 1) <= arg4->f41 && *(u8 *)local_2A0b <= arg4->f40))) {
                        local_2A0b->f00 &= ~0xffffff;
                    }
                    local_2A0b++;
                }
            }
            local_A4g = func_00695C80(arg4->f00->f04 & 7, local_C0i->f08);
            local_9Cm = local_C0i->f0A;
            if (local_CCk) {
                local_A0g->f00 = local_A4g;
                local_A0g->f04 = local_9Cm;
            } else {
                local_A0g->f00 = arg2;
                local_A0g->f04 = arg3;
                local_36Cf = local_A4g - arg0;
                local_370c = local_9Cm - arg1;
                if (arg2 > local_36Cf) {
                    local_A0g->f00 = local_36Cf;
                }
                if (arg3 > local_370c) {
                    local_A0g->f04 = local_370c;
                }
            }
            switch ((u32)(arg4->f00->f04 & 7)) {
            case 0:
                local_BCl->fD4 = func_0065FA29(local_A0g->f00 * local_A0g->f04, 1, "C:\\lib\\src\\polygon\\tim.cpp", 780);
                local_94 = (int *)local_BCl->fD4;
                if (local_94) {
                    local_B4f = local_A4g / 4;
                    local_88k = arg1 * local_B4f + arg0 / 4;
                    local_C8 = 0;
                    for (local_B8f = 0; local_B8f < local_A0g->f04; local_B8f++) {
                        local_ACj = local_88k;
                        for (local_B0f = 0; local_B0f < local_A0g->f00; local_B0f += 4) {
                            local_94[local_C8] = func_00695CE7(local_C0i->f0C[local_ACj]);
                            if (local_E4j) {
                                local_378b = (u8 *)(local_C8 * 4 + (int)local_94);
                                for (local_374b = 0; local_374b < 4; local_374b++) {
                                    D_00DA4340 = local_378b[local_374b];
                                    local_378b[local_374b] = local_E4j[D_00DA4340];
                                }
                            }
                            local_ACj++;
                            local_C8++;
                        }
                        local_88k += local_B4f;
                    }
                }
                break;
            case 1:
                local_BCl->fD4 = func_0065FA29(local_A0g->f00 * local_A0g->f04, 1, "C:\\lib\\src\\polygon\\tim.cpp", 836);
                local_37Ce = (s16 *)local_BCl->fD4;
                if (local_37Ce) {
                    local_B4f = local_A4g / 2;
                    local_88k = arg1 * local_B4f + arg0 / 2;
                    local_C8 = 0;
                    for (local_B8f = 0; local_B8f < local_A0g->f04; local_B8f++) {
                        local_ACj = local_88k;
                        for (local_B0f = 0; local_B0f < local_A0g->f00; local_B0f += 2) {
                            local_37Ce[local_C8] = local_C0i->f0C[local_ACj];
                            local_ACj++;
                            local_C8++;
                        }
                        local_88k += local_B4f;
                    }
                }
                if (local_E4j) {
                    local_384e = (u8 *)local_BCl->fD4;
                    local_388 = local_A0g->f00 * local_A0g->f04;
                    for (local_380e = 0; local_380e < local_388; local_380e++) {
                        D_00DA4344 = local_384e[local_380e];
                        local_384e[local_380e] = local_E4j[D_00DA4344];
                    }
                }
                break;
            case 2:
                local_BCl->f38 = (S_00428FFC_mC *)16;
                local_84k = 16;
                local_90j = 31;
                local_A8g = 992;
                local_D8g = 0x7c00;
                local_8Cn = 0x8000;
                func_006854F2(local_84k, local_90j, local_A8g, local_D8g, local_8Cn, local_A0g);
                local_C8 = 0;
                for (local_B8f = 0; local_B8f < local_C0i->f0A; local_B8f++) {
                    local_38Ch = local_C0i->f0C[local_C8];
                    for (local_B0f = 0; local_B0f < local_C0i->f08; local_B0f++) {
                        if (!local_38Ch) {
                            local_C4i = 1;
                        } else if (local_38Ch & 0x8000) {
                            local_98j = 1;
                        }
                        local_C8++;
                    }
                }
                local_BCl->fD4 = func_0065FDCF(local_A0g->f00 * local_A0g->f04 * local_A0g->f2C, (int)local_C0i->f0C);
                break;
            case 3:
                local_BCl->f38 = (S_00428FFC_mC *)24;
                local_84k = 24;
                local_90j = 255;
                local_A8g = 0xff00;
                local_D8g = 0xff0000;
                local_8Cn = 0;
                func_006854F2(local_84k, local_90j, local_A8g, local_D8g, local_8Cn, local_A0g);
                local_BCl->fD4 = func_0065FDCF(local_A0g->f00 * local_A0g->f04 * local_A0g->f2C, (int)local_C0i->f0C);
            }
            if (local_BCl->fD4) {
                if (func_0068E940(local_A0g->f00) && func_0068E940(local_A0g->f04)) {
                    local_D0h = 0;
                } else {
                    local_464f = local_A0g->f00;
                    if (!func_0068E940(local_A0g->f00)) {
                        local_464f = func_0068E970(local_A0g->f00);
                        if (0) {
                            sprintf((int)local_460d, (int)"TIM FILE %s: WIDTH %d IS NOT A POWER OF TWO \n", (int)arg5, local_A0g->f00);
                            func_006648F0((char *)(int)local_460d);
                        }
                    }
                    local_398c = local_A0g->f04;
                    if (!func_0068E940(local_A0g->f04)) {
                        local_398c = func_0068E970(local_A0g->f04);
                        if (0) {
                            sprintf((int)local_460d, (int)"TIM FILE %s: HEIGHT %d IS NOT A POWER OF TWO \n", (int)arg5, local_A0g->f04);
                            func_006648F0((char *)(int)local_460d);
                        }
                    }
                    local_390d = local_464f - local_A0g->f00;
                    local_394d = local_398c - local_A0g->f04;
                    local_470f = func_0065FA29(1, local_464f * local_398c * local_A0g->f2C, "C:\\lib\\src\\polygon\\tim.cpp", 994);
                    if (local_470f) {
                        local_468f = local_470f;
                        local_46Ci = local_BCl->fD4;
                        for (local_B8f = 0; local_B8f < local_A0g->f04; local_B8f++) {
                            memcpy((char *)local_468f, (char *)local_46Ci, local_A0g->f00 * local_A0g->f2C);
                            *(int *)&local_46Ci += local_A0g->f00 * local_A0g->f2C;
                            *(int *)&local_468f += local_464f * local_A0g->f2C;
                        }
                        func_0065F610((int)local_BCl->fD4, "C:\\lib\\src\\polygon\\tim.cpp", 0x3f1);
                        if (local_A0g->f2C == 1) {
                            if (arg4->f30 & 2 && local_390d > 0) {
                                local_468f = local_470f;
                                for (local_B8f = 0; local_B8f < local_A0g->f04; local_B8f++) {
                                    func_0069A290(*(u8 *)((char *)local_468f + local_A0g->f00 - 1), local_390d * local_A0g->f2C, (int)local_468f + local_A0g->f00);
                                    *(int *)&local_468f += local_464f * local_A0g->f2C;
                                }
                            }
                            if (arg4->f30 & 4) {
                                local_468f = (S_00428FFC_mC *)((int)local_470f + local_A0g->f04 * local_464f * local_A0g->f2C);
                                for (local_B8f = local_A0g->f04; local_B8f < local_398c; local_B8f++) {
                                    func_0069A39A(local_A0g->f00 * local_A0g->f2C, (int)local_468f, (int)local_470f + (local_A0g->f04 - 1) * local_464f * local_A0g->f2C);
                                    *(int *)&local_468f += local_464f * local_A0g->f2C;
                                }
                            }
                        }
                        local_A0g->f00 = local_464f;
                        local_A0g->f04 = local_398c;
                        local_BCl->fD4 = local_470f;
                        local_D0h = 0;
                    }
                }
                if (local_98j) {
                    local_BCl->f1C = 6e-45f;
                }
                *(int *)((char *)local_BCl + 8) = local_C4i;
                *(int *)((char *)local_BCl + 12) = local_98j;
                *(int *)((char *)local_BCl + 16) = (int)arg4->f2C;
                if (0) {
                    if ((int)local_BCl->f30 > 0) {
                        local_BCl->fBC = (S_00428FFC_mC *)1;
                        local_BCl->fC0 = (S_005F42BB_m4 *)func_0065FA29((int)local_BCl->f30, 1, "C:\\lib\\src\\polygon\\tim.cpp", 0x433);
                        for (local_474e = 0; local_474e < (int)local_BCl->f30; local_474e++) {
                            if (local_474e & 1) {
                                *(u8 *)((char *)local_BCl->fC0 + local_474e) = 1;
                            }
                        }
                    }
                }
            }
            func_0065F610((int)local_E4j, "C:\\lib\\src\\polygon\\tim.cpp", 0x443);
        }
    }
    if (local_D0h) {
        func_00687398(local_BCl);
        local_BCl = 0;
    }
    return local_BCl;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a texture from a whole TIM image.
 * HOW: A test that would take only a part of an image wider than 256 pixels is switched off,
 * so the whole image is always taken.
 * Entry: the TIM image, its name for messages.
 * Exit: returns the texture, or 0. */
/* @implements 0x00697580 ff7 func_00697580 */
S_00428FFC_mC *func_00697580(S_00695D52_18 *arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_4i;

    if (0) {
        if ((arg0->f00->f04 & 8 && (!(arg0->f00->f04 & 7) && arg0->f0C->f08 * 4 > 256)) || ((arg0->f00->f04 & 7) == 1 && arg0->f0C->f08 * 2 > 256)) {
            local_4i = func_00695D52(256, 0, 64, 64, arg0, arg1);
            return local_4i;
        }
    }
    local_4i = func_00695D52(0, 0, 0, 0, arg0, arg1);
    return local_4i;
}

/* @draft 0x00697624 ff7 func_00697624 */
void func_00697624(int arg0, S_00697624_C *arg1)
{
    int local_4i;

    if (arg1) {
        if (arg1->f04) {
            if (arg0) {
                for (local_4i = 0; local_4i < arg1->f00; local_4i++) {
                    func_00687398((S_00428FFC_mC *)arg1->f04[local_4i]);
                }
            }
            func_0065F610((int)arg1->f04, "C:\\lib\\src\\polygon\\tim.cpp", 0x477);
        }
        func_0065F610((int)arg1, "C:\\lib\\src\\polygon\\tim.cpp", 0x47a);
    }
}

/* @draft 0x006976A3 ff7 func_006976A3 */
S_006976A3_m4 *func_006976A3(int arg0)
{
    S_006976A3_m4 *local_4i;

    local_4i = 0;
    if (arg0 > 0) {
        local_4i = (S_006976A3_m4 *)func_0065FA29(1, 8, "C:\\lib\\src\\polygon\\tim.cpp", 0x485);
        if (local_4i) {
            local_4i->f00 = arg0;
            local_4i->f04 = func_0065FA29(arg0, 4, "C:\\lib\\src\\polygon\\tim.cpp", 0x489);
        }
    }
    return local_4i;
}

/* @draft 0x00697700 ff7 func_00697700 */
S_006976A3_m4 *func_00697700(int arg0, int arg1, S_00695D52_18 *arg2, S_00428FFC_mC *arg3)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    S_00695D52_mC0 *local_18e;
    S_00428FFC_mC *local_14b;
    S_006976A3_m4 *local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_18e = arg2->f0C;
    local_4i = func_00695C80(arg2->f00->f04 & 7, local_18e->f08);
    local_20i = local_18e->f0A;
    local_1Cj = 0;
    for (local_Ci = 0; local_Ci < local_20i + arg1 + (-1); local_Ci += arg1) {
        for (local_8h = 0; local_8h < local_4i + arg0 + (-1); local_8h += arg0) {
            local_1Cj++;
        }
    }
    local_10 = func_006976A3(local_1Cj);
    if (local_10) {
        local_24k = 0;
        for (local_Ci = 0; local_Ci < local_20i + arg1 + (-1); local_Ci += arg1) {
            for (local_8h = 0; local_8h < local_4i + arg0 + (-1); local_8h += arg0) {
                local_14b = func_00695D52(local_8h, local_Ci, arg0, arg1, arg2, arg3);
                if (local_14b) {
                    *(int *)((char *)local_10->f04 + local_24k * 4) = (int)local_14b;
                    local_24k++;
                }
            }
        }
    }
    return local_10;
}

/* @draft 0x0069783C ff7 func_0069783C */
int func_0069783C(int arg0, int arg1, int arg2, int arg3, int arg4, S_0069783C_1C *arg5, S_00428FFC_mC *arg6)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    int local_24d;
    s16 local_20e[2];
    int local_1Ce;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    S_00428FFC_mC *local_8h;
    int local_4i;

    local_4i = 1;
    if (arg5) {
        local_8h = func_0067DB47(3, arg6);
        if (local_8h) {
            if (func_0067DC95(8, (int)arg5->f00, (S_0067DC95_10 *)local_8h)) {
                if (arg5->f00->f04 & 8) {
                    if (arg5->f08 && (func_0067DC95(4, (int)arg5->f08, (S_0067DC95_10 *)local_8h) && func_0067DC95(8, (int)arg5->f08 + 4, (S_0067DC95_10 *)local_8h))) {
                        local_Cj = arg5->f08->f00 - 12;
                        if (local_Cj > 0 && func_0067DC95(local_Cj, arg5->f08->f0C, (S_0067DC95_10 *)local_8h)) {
                            local_4i = 0;
                        }
                    }
                } else {
                    local_4i = 0;
                }
                if (!local_4i && (local_4i = 1, arg5->f0C)) {
                    *(Block8 *)&local_24d = *(Block8 *)((char *)arg5->f0C + 4);
                    local_18c = local_20e[0];
                    if (arg0) {
                        arg3 = arg3;
                        arg4 = arg4;
                    } else {
                        arg1 = 0;
                        arg2 = 0;
                        arg3 = arg5->f14;
                        arg4 = arg5->f18;
                    }
                    switch (arg5->f00->f04 & 7) {
                    case 0:
                        local_20e[0] = arg3 / 4;
                        local_20e[1] = arg4;
                        local_1Ce = local_20e[0] * local_20e[1] * 2;
                        local_2Cl = arg1 / 4;
                        break;
                    case 1:
                        local_20e[0] = arg3 / 2;
                        local_20e[1] = arg4;
                        local_1Ce = local_20e[0] * local_20e[1] * 2;
                        local_2Cl = arg1 / 2;
                        break;
                    case 2:
                        local_20e[0] = arg3;
                        local_20e[1] = arg4;
                        local_1Ce = local_20e[0] * local_20e[1] * 2;
                        local_2Cl = arg1;
                        break;
                    case 3:
                        local_20e[0] = arg3 * 3 / 2;
                        local_20e[1] = arg4;
                        local_1Ce = local_20e[0] * local_20e[1] * 2;
                        local_2Cl = arg1 * 3 / 2;
                    }
                    local_14a = local_20e[0];
                    local_28f = local_14a * 2;
                    local_10n = local_1Ce + 12;
                    if (func_0067DC95(4, (int)&local_10n, (S_0067DC95_10 *)local_8h) && (func_0067DC95(8, (int)&local_24d, (S_0067DC95_10 *)local_8h) && arg5->f0C->f0C)) {
                        local_4i = 0;
                        local_30 = arg5->f0C->f0C;
                        local_30 += arg2 * local_18c * 2;
                        local_30 += local_2Cl * 2;
                        for (local_34k = 0; local_34k < arg4; local_34k++) {
                            if (func_0067DC95(local_28f, local_30, (S_0067DC95_10 *)local_8h)) {
                            } else {
                                local_4i = 1;
                                break;
                            }
                            local_30 += local_18c * 2;
                        }
                    }
                }
            }
            func_0067D601(local_8h);
        }
    }
    return !local_4i;
}
