#include "game.h"

/* @draft 0x006892B0 ff7 func_006892B0 */
void func_006892B0(S_00680F57_m8 *arg0, int arg1)
{
    S_00428FFC_mC *local_8a;
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < 22; local_4i++) {
            local_8a = (S_00428FFC_mC *)*(int *)((char *)arg0 + local_4i * 4 + 44);
            if (local_8a) {
                func_00679856((int)local_8a->f34);
                func_0069B617(local_8a);
            }
            local_8a = (S_00428FFC_mC *)*(int *)((char *)arg0 + local_4i * 4 + 132);
            if (local_8a) {
                func_00679856((int)local_8a->f34);
                func_0069B617(local_8a);
            }
        }
        func_00679856(arg0->fDC);
        func_00679856(arg0->fE0);
        func_0065F610((int)arg0, D_00906490, 45);
    }
}

/* @draft 0x00689374 ff7 func_00689374 */
S_00428FFC_mC *func_00689374(S_0040AA70_m8 *arg0)
{
    S_00673C7E_8 *local_10Cb;
    int local_108[29];
    S_00428FFC_mC *local_94d;
    int local_90e[29];
    S_00428FFC_mC *local_1Ch;
    S_00428FFC_mC *local_18b;
    S_00428FFC_mC *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_00428FFC_mC *local_4i;

    local_Cj = 0x25f77d;
    local_4i = func_0065FA29(1, 228, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 58);
    if (local_4i) {
        func_00673C7E((S_00673C7E_8 *)(int)local_90e);
        local_14p = 0;
        local_1Ch = 0;
        local_8h = 1;
        for (local_10a = 0; local_10a < 22; local_10a++) {
            if (local_8h & local_Cj) {
                local_94d = func_00679874();
                local_18b = func_00679874();
                *(int *)((char *)local_94d + 8) = local_8h;
                *(int *)((char *)local_94d + 12) = local_8h;
                local_18b->f08 = 0.0f;
                *(int *)((char *)local_18b + 12) = local_8h;
                local_14p = func_00660273(0, local_94d, 0, (S_00673C7E_8 *)(int)local_90e, arg0);
                local_1Ch = func_00660273(0, local_18b, 0, (S_00673C7E_8 *)(int)local_90e, arg0);
                *(int *)((char *)local_4i + local_10a * 4 + 44) = (int)local_14p;
                *(int *)((char *)local_4i + local_10a * 4 + 132) = (int)local_1Ch;
            }
            local_8h *= 2;
        }
        local_10Cb = (S_00673C7E_8 *)(int)local_108;
        func_00673C7E(local_10Cb);
        local_4i->fDC = func_0066FD10(0, local_10Cb, (int)arg0);
        local_4i->fE0 = func_0066FD10(1, local_10Cb, (int)arg0);
    }
    return local_4i;
}

/* @draft 0x006894FA ff7 func_006894FA */
int func_006894FA(void)
{
    int local_4i;

    local_4i = 0;
    return local_4i;
}

/* @draft 0x0068950C ff7 func_0068950C */
void func_0068950C(int arg0, int arg1, S_0040AA70_m8 *arg2)
{
    S_00680F57_m8 *local_18;
    S_00428FFC_mC *local_14g;
    int local_10e;
    int *local_Cg;
    int local_8g;
    int local_4i;

    local_4i = 1 << arg0;
    if (local_4i & 1 | 4 | 8 | 0x10 | 0x20 | 0x40 | 0x100 | 0x200 | 0x400 | 0x1000 | 0x2000 | 0x4000 | 0x8000 | 0x10000 | 0x40000 | 0x200000) {
        local_Cg = arg2->f2E0;
        if (local_Cg) {
            switch (arg0) {
            case 0:
                if (arg1) {
                    local_10e = 2;
                } else {
                    local_10e = 3;
                }
                ((Com23_2 *)local_Cg)->m23(8, local_10e);
                break;
            case 2:
                if (arg1) {
                    if (arg2) {
                        if (arg2->f988) {
                            local_10e = 1;
                        } else {
                            local_10e = 2;
                        }
                    } else {
                        local_10e = 1;
                    }
                } else {
                    local_10e = 1;
                }
                ((Com23_2 *)local_Cg)->m23(17, local_10e);
                ((Com23_2 *)local_Cg)->m23(18, local_10e);
                break;
            case 3:
                if (arg1) {
                    local_8g = 1;
                } else {
                    local_8g = 0;
                }
                ((Com23_2 *)local_Cg)->m23(4, local_8g);
                break;
            case 5:
                if (arg1) {
                    ((Com23_2 *)local_Cg)->m23(5, 1);
                } else {
                    ((Com23_2 *)local_Cg)->m23(5, 0);
                }
                break;
            case 6:
                if (arg1) {
                    ((Com23_2 *)local_Cg)->m23(6, 1);
                } else {
                    ((Com23_2 *)local_Cg)->m23(6, 0);
                }
                break;
            case 8:
                if (arg1) {
                    local_8g = 1;
                } else {
                    local_8g = 0;
                }
                ((Com23_2 *)local_Cg)->m23(41, local_8g);
                break;
            case 9:
                if (arg1) {
                    local_8g = 1;
                } else {
                    local_8g = 0;
                }
                ((Com23_2 *)local_Cg)->m23(26, local_8g);
                break;
            case 10:
                if (arg1) {
                    local_8g = 1;
                } else {
                    local_8g = 0;
                    local_10e = 2;
                    ((Com23_2 *)local_Cg)->m23(19, local_10e);
                    local_10e = 1;
                    ((Com23_2 *)local_Cg)->m23(20, local_10e);
                }
                if (arg2->f94C) {
                    ((Com23_2 *)local_Cg)->m23(27, local_8g);
                } else {
                    ((Com23_2 *)local_Cg)->m23(27, local_8g);
                }
                break;
            case 12:
                if (arg1) {
                    local_8g = 1;
                } else {
                    local_8g = 0;
                }
                ((Com23_2 *)local_Cg)->m23(2, local_8g);
                break;
            case 13:
                if (arg1) {
                    local_10e = 2;
                } else {
                    local_10e = 3;
                }
                ((Com23_2 *)local_Cg)->m23(22, local_10e);
                break;
            case 14:
                if (arg1) {
                    local_10e = 1;
                    ((Com23_2 *)local_Cg)->m23(22, local_10e);
                } else {
                    local_10e = 3;
                    ((Com23_2 *)local_Cg)->m23(22, local_10e);
                }
                break;
            case 15:
                if (arg1) {
                    local_8g = 1;
                } else {
                    local_8g = 0;
                }
                ((Com23_2 *)local_Cg)->m23(7, local_8g);
                ((Com23_2 *)local_Cg)->m23(23, 4);
                break;
            case 16:
                if (arg1) {
                    local_8g = 1;
                } else {
                    local_8g = 0;
                }
                ((Com23_2 *)local_Cg)->m23(14, local_8g);
                break;
            case 18:
                if (arg1) {
                    local_8g = 1;
                } else {
                    local_8g = 0;
                }
                ((Com23_2 *)local_Cg)->m23(29, local_8g);
                break;
            case 21:
                if (arg1) {
                    ((Com23_2 *)local_Cg)->m23(3, 1);
                } else {
                    ((Com23_2 *)local_Cg)->m23(3, 3);
                }
            }
        } else {
            local_18 = arg2->f944;
            if (local_18) {
                if (arg1) {
                    local_14g = (S_00428FFC_mC *)*(int *)((char *)local_18 + arg0 * 4 + 44);
                } else {
                    local_14g = (S_00428FFC_mC *)*(int *)((char *)local_18 + arg0 * 4 + 132);
                }
                func_0068B0DE((S_0068173D_8 *)local_14g, arg2);
            }
        }
    }
}

/* @draft 0x00689977 ff7 func_00689977 */
void func_00689977(int arg0, S_0040AA70_m8 *arg1)
{
    if (arg1->f984) {
        func_00660816(arg0, arg1);
    }
}

/* @draft 0x00689998 ff7 func_00689998 */
void func_00689998(S_00689998_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    if (arg1->f984 && arg0) {
        local_4i = arg0->f14;
        if (local_4i && *(int *)((char *)local_4i + 8)) {
            local_8a = ((Com24_0 *)*(int *)((char *)local_4i + 8))->m24();
            if (local_8a == -0x7789fe3e) {
                arg0->f14 = func_00687155(local_4i);
                if (!arg0->f14) {
                } else {
                    func_00660816((int)arg0, arg1);
                }
            } else {
                func_00660816((int)arg0, arg1);
            }
        }
    }
}

/* @draft 0x00689A29 ff7 func_00689A29 */
void func_00689A29(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    int local_20k;
    int local_1Cl;
    S_0066003E_m8 *local_18g;
    int local_14e;
    int local_10c;
    S_00428FFC_mC *local_Ch;
    S_0040AA70_m8 *local_8g;
    S_00428FFC_mC *local_4i;

    if (arg1) {
        local_8g = func_00675C8B();
        local_Ch = (S_00428FFC_mC *)*(int *)((char *)arg1 + 20);
        if (local_Ch) {
            local_4i = local_Ch->f8C;
            if (local_4i) {
                if ((int)local_Ch->f88 != (int)arg0) {
                    local_Ch->f88 = arg0;
                    local_18g = func_0066667E(local_8g);
                    local_14e = (int)arg0;
                    if (local_14e >= *(int *)((char *)local_4i + 12)) {
                        local_14e = 0;
                        local_Ch->f88 = (S_00428FFC_mC *)local_14e;
                    }
                    local_10c = *(int *)((char *)local_4i + 16);
                    ((int (*)(int, int, int, int, int))local_18g->f54)(local_14e * local_10c, local_10c, 0, (int)local_4i, (int)local_Ch);
                }
                if ((int)local_Ch->f88 >= 0) {
                    if (*(int *)((char *)local_4i + 28)) {
                        if (*(u8 *)((char *)local_4i->f20 + (int)local_Ch->f88) & 1) {
                            func_0066070A(8, 1, local_8g);
                        } else {
                            func_0066070A(8, 0, local_8g);
                        }
                    } else if (*(int *)((char *)local_Ch->f84 + 8)) {
                        func_0066070A(8, 1, local_8g);
                    } else {
                        func_0066070A(8, 0, local_8g);
                    }
                }
            } else if (arg1->f50 && ((int)local_Ch->f88 != (int)arg0 || local_8g->f984)) {
                local_Ch->f88 = arg0;
                local_1Cl = (int)arg0;
                if (local_1Cl >= *(int *)((char *)local_4i + 12)) {
                    local_1Cl = 0;
                    local_Ch->f88 = (S_00428FFC_mC *)local_1Cl;
                }
                local_20k = 0;
                local_20k = local_Ch->f98[local_1Cl];
                if (local_8g->f984) {
                    if (local_8g->f2E0) {
                        ((Com23_2 *)local_8g->f2E0)->m23(1, local_20k);
                    }
                } else if (arg1->f58) {
                    *(int *)arg1->f58 = local_20k;
                }
            }
        }
    }
}

/* @draft 0x00689C2D ff7 func_00689C2D */
void func_00689C2D(S_0040AA70_m8 *arg0)
{
    int local_8a;
    S_00680F57_C_940 *local_4i;

    for (local_8a = 0; local_8a < 5; local_8a++) {
        local_4i = (S_00680F57_C_940 *)*(int *)((char *)arg0 + local_8a * 4 + 0x820);
        func_00679856((int)local_4i);
        *(int *)((char *)arg0 + local_8a * 4 + 0x820) = 0;
    }
}

/* @draft 0x00689C7E ff7 func_00689C7E */
void func_00689C7E(S_00428FFC_mC *arg0)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    for (local_8a = 0; local_8a < 5; local_8a++) {
        local_4i = func_00679874();
        if (local_4i) {
            local_4i->f0C = 0.0f;
            local_4i->f08 = 0.0f;
            func_00693383(1, (S_00428FFC_mC *)local_8a, local_4i);
            if (local_8a == 4) {
                *(int *)((char *)local_4i + 12) |= 0x400;
                *(int *)((char *)local_4i + 8) &= ~0x400;
            }
            *(int *)((char *)arg0 + local_8a * 4 + 0x820) = (int)local_4i;
        }
    }
}

/* @draft 0x00689D0A ff7 func_00689D0A */
void func_00689D0A(int arg0, S_0040AA70_m8 *arg1)
{
    S_00680F57_C_940 *local_4i;

    if (arg1->f984 && arg0 < 5) {
        local_4i = (S_00680F57_C_940 *)*(int *)((char *)arg1 + arg0 * 4 + 0x820);
        func_00660816((int)local_4i, arg1);
    }
}

/* WHAT IT DOES: draws one object through the execute buffers of the device.
 * HOW: For each part f928 of the graphics record decides what is drawn. With 0 the parts whose
 *      texture flags have one of the bits 0x410 are not drawn but noted, with their matrix, in the
 *      list of f938 for a later pass. A texture whose surface reports itself lost is restored
 *      through func_00687155 first. It returns at once when the restore fails. An object with a
 *      list of places is drawn or noted once for each of them, with the matrix of the place.
 * Entry: arg0 the object. arg1 the graphics record; f2C4 is its device, f2D0 its viewport.
 * Exit: the parts are drawn or noted. */
/* @implements 0x00689D44 ff7 func_00689D44 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00689D44(S_0068173D_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_60i;
    S_0066118F_C *local_5Cm;
    S_0068A349_m50 *local_58j;
    int local_54g;
    int local_50h;
    int local_4Ck;
    int local_48e;
    S_0068A349_m50 *local_44f;
    S_00689D44_m40 *local_40g;
    int local_3Cg;
    S_00428FFC_mC *local_38d;
    int local_34e;
    int local_30b;
    S_00428FFC_mC *local_2Cf;
    int local_28c;
    S_00689D44_m24 *local_24p;
    int local_20a;
    S_00428FFC_mC *local_1Cd;
    int local_18n;
    S_0068A349_m10 *local_14o;
    int *local_10o;
    int local_Ck;
    int *local_8i;
    int local_4i;

    local_4i = 0;
    local_8i = arg1->f2C4;
    local_10o = arg1->f2D0;
    if (local_8i && (local_10o && (arg0 && arg0->f00))) {
        local_14o = arg0->f40;
        local_24p = (S_00689D44_m24 *)((int)arg0 + 20);
        local_18n = 0;
        if (local_24p->f00) {
            local_18n = 1;
            if (*local_24p->f14 == local_24p->f0C) {
                local_20a = 1;
            } else {
                local_20a = 0;
            }
        }
        local_1Cd = arg0->f34;
        local_2Cf = 0;
        if (arg0->f30) {
            local_2Cf = arg0->f30->f6C;
        }
        for (local_28c = 0; local_28c < arg0->f10; local_28c++) {
            local_34e = 0;
            if (local_1Cd) {
                switch (arg1->f928) {
                case 0:
                    local_30b = !(*(int *)((char *)local_1Cd + 8) & 0x410);
                    local_34e = !local_30b;
                    local_30b = 1;
                    break;
                case 1:
                    local_30b = 1;
                    break;
                case 3:
                    local_30b = 1;
                    break;
                default:
                    local_30b = 0;
                }
            } else {
                local_30b = 1;
            }
            if (local_30b) {
                if (local_1Cd) {
                    local_38d = (S_00428FFC_mC *)*(int *)((char *)local_1Cd + 20);
                    if (local_38d && *(int *)((char *)local_38d + 8)) {
                        local_3Cg = ((Com24_0 *)*(int *)((char *)local_38d + 8))->m24();
                        if (local_3Cg == -0x7789fe3e) {
                            *(int *)((char *)local_1Cd + 20) = (int)func_00687155(local_38d);
                            if (!*(int *)((char *)local_1Cd + 20)) {
                                return;
                            }
                        }
                    }
                }
                if (local_18n) {
                    if (local_20a) {
                        local_40g = local_24p->f10;
                        if (local_40g) {
                            switch (local_40g->f04) {
                            case 0:
                                do {
                                    if (local_34e) {
                                        local_44f = func_0069E1A5(arg1->f938);
                                        if (local_44f) {
                                            local_44f->f04 = local_28c;
                                            local_44f->f08 = arg0;
                                            local_44f->f0C = local_1Cd;
                                            switch (local_24p->f08) {
                                            case 0:
                                                local_44f->f10 = 0;
                                                local_44f->f54 = 0;
                                                break;
                                            case 1:
                                                local_44f->f10 = 0;
                                                local_44f->f54 = 1;
                                                local_44f->f58 = (int)local_40g + 12;
                                                break;
                                            case 2:
                                                local_44f->f10 = 1;
                                                func_0066C6AB((int)local_40g + 12, (int)arg1->f2FC, (int)local_44f + 20);
                                                func_0067B2FB((S_0067B2FB_8 *)((int)local_44f + 20));
                                                local_44f->f54 = 0;
                                                break;
                                            default:
                                                local_44f->f10 = 0;
                                                local_44f->f54 = 0;
                                            }
                                        }
                                    } else {
                                        switch (local_24p->f08) {
                                        case 0:
                                            local_48e = 0;
                                            break;
                                        case 1:
                                            local_48e = (int)local_40g + 12;
                                            break;
                                        case 2:
                                            func_0066C6AB((int)local_40g + 12, (int)arg1->f2FC, (int)D_00906450);
                                            local_48e = (int)D_00906450;
                                            break;
                                        default:
                                            local_48e = 0;
                                        }
                                        if (local_48e && local_14o) {
                                            func_006606B3(0, local_48e, (int)local_14o, arg1);
                                        }
                                        local_Ck = arg0->f4C[local_28c];
                                        if (local_Ck) {
                                            if (arg0->f04) {
                                                local_4Ck = 1;
                                            } else {
                                                local_4Ck = 2;
                                            }
                                            func_006646C9(((Com8_3 *)local_8i)->m8(local_Ck, (int)local_10o, local_4Ck), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 934);
                                        }
                                    }
                                } while ((local_40g = local_40g->f00) != 0);
                                break;
                            case 2:
                                do {
                                    func_00671105(0, local_1Cd, local_40g->f08);
                                    switch (local_24p->f08) {
                                    case 0:
                                        local_50h = 0;
                                        break;
                                    case 1:
                                        local_50h = (int)local_40g + 12;
                                        break;
                                    case 2:
                                        func_0066C6AB((int)local_40g + 12, (int)arg1->f2FC, (int)D_00906450);
                                        local_50h = (int)D_00906450;
                                        break;
                                    default:
                                        local_50h = 0;
                                    }
                                    if (local_50h && local_14o) {
                                        func_006606B3(0, local_50h, (int)local_14o, arg1);
                                    }
                                    local_Ck = arg0->f4C[local_28c];
                                    if (local_Ck) {
                                        if (arg0->f04) {
                                            local_54g = 1;
                                        } else {
                                            local_54g = 2;
                                        }
                                        func_006646C9(((Com8_3 *)local_8i)->m8(local_Ck, (int)local_10o, local_54g), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x401);
                                    }
                                    local_40g = local_40g->f00;
                                } while (local_40g);
                            }
                        }
                    }
                } else if (local_34e) {
                    local_58j = func_0069E1A5(arg1->f938);
                    if (local_58j) {
                        local_58j->f04 = local_28c;
                        local_58j->f08 = arg0;
                        local_58j->f0C = local_1Cd;
                        local_5Cm = func_0067C05E(0, local_14o);
                        if (local_5Cm) {
                            local_58j->f10 = 1;
                            *(Block64 *)((char *)local_58j + 20) = *(Block64 *)local_5Cm;
                            local_58j->f54 = 0;
                        } else {
                            local_58j->f10 = 0;
                            local_58j->f54 = 0;
                        }
                    }
                } else {
                    local_Ck = arg0->f4C[local_28c];
                    if (local_Ck) {
                        if (arg0->f04) {
                            local_60i = 1;
                        } else {
                            local_60i = 2;
                        }
                        func_006646C9(((Com8_3 *)local_8i)->m8(local_Ck, (int)local_10o, local_60i), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x46e);
                    }
                }
            }
            if (local_1Cd) {
                *(int *)&local_1Cd += 100;
            }
            if (local_2Cf) {
                *(int *)&local_2Cf += 56;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: draws one object from its vertex and index buffers.
 * HOW: For each part f928 of the graphics record decides what is drawn. With 0 the parts whose
 *      texture flags have one of the bits 0x410 are noted with their matrix in the list of f938
 *      for a later pass, unless the texture record has f48 and sorting is on (f91C); then
 *      func_00665253 and func_0066585A put the triangles in the sorted list. A texture whose
 *      surface reports itself lost is restored through func_00687155 first. The view and
 *      projection matrices are set, then the part is drawn, once for each place in the list when
 *      the object has one. A place may bring colors of its own (kind 1) or vertices of its own or
 *      changes for func_00671105 (kind 2). A draw answered with 0x8876021C is counted by
 *      func_006A00DC and tried again; any other error is reported through func_006646C9 and ends
 *      the loop. The line that writes the count of the repeats is switched off.
 * Entry: arg0 the object. arg1 the graphics record; f2E0 is its device.
 * Exit: the parts are drawn, noted or put in the sorted list. */
/* @implements 0x0068A349 ff7 func_0068A349 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0068A349(S_0068173D_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_13Cp[50];
    int local_74j;
    S_0066118F_C *local_70j;
    S_0068A349_m50 *local_6Cj;
    int local_68g;
    S_0066585A_18 *local_64h;
    S_00428FFC_mC *local_60h;
    S_00428FFC_mC *local_5Ch;
    int local_58e;
    S_00428FFC_mC *local_54f;
    S_0068A349_m50 *local_50f;
    int local_4Cf;
    S_00428FFC_mC *local_48c;
    S_0068A349_m50 *local_44d;
    S_0068A349_m40 *local_40e;
    int local_3Ce;
    S_00428FFC_mC *local_38b;
    int local_34c;
    int local_30p;
    int local_2Cc;
    S_00428FFC_mC *local_28a;
    int local_24a;
    S_0068A349_m20 *local_20n;
    int local_1Ca;
    S_00428FFC_mC *local_18o;
    int local_14o;
    S_0068A349_m10 *local_10l;
    int *local_Ck;
    S_00428FFC_mC *local_8i;
    int local_4i;

    local_4i = 0;
    local_Ck = arg1->f2E0;
    if (local_Ck && (arg0 && arg0->f00)) {
        local_10l = arg0->f40;
        local_20n = (S_0068A349_m20 *)((int)arg0 + 20);
        local_14o = 0;
        if (local_20n->f00) {
            local_14o = 1;
            if (*local_20n->f14 == local_20n->f0C) {
                local_1Ca = 1;
            } else {
                local_1Ca = 0;
            }
        }
        local_18o = 0;
        if (arg0->f2C) {
            local_18o = arg0->f34;
        }
        local_28a = 0;
        if (arg0->f30) {
            local_28a = arg0->f30->f6C;
        }
        for (local_24a = 0; local_24a < arg0->f10; local_24a++) {
            local_30p = 0;
            if (arg0->f38) {
                local_18o = (S_00428FFC_mC *)arg0->f3C[local_24a];
            }
            if (arg1->f91C && (local_18o && local_18o->f48)) {
                local_34c = 1;
            } else {
                local_34c = 0;
            }
            if (local_18o) {
                switch (arg1->f928) {
                case 0:
                    local_2Cc = !(*(int *)((char *)local_18o + 8) & 0x410);
                    if (local_34c) {
                    } else {
                        local_30p = !local_2Cc;
                    }
                    local_2Cc = 1;
                    break;
                case 1:
                    local_2Cc = 1;
                    break;
                case 3:
                    local_2Cc = 1;
                    break;
                default:
                    local_2Cc = 0;
                }
            } else {
                local_2Cc = 1;
            }
            if (local_2Cc) {
                if (local_18o) {
                    local_38b = (S_00428FFC_mC *)*(int *)((char *)local_18o + 20);
                    if (local_38b && *(int *)((char *)local_38b + 8)) {
                        local_3Ce = ((Com24_0 *)*(int *)((char *)local_38b + 8))->m24();
                        if (local_3Ce == -0x7789fe3e) {
                            *(int *)((char *)local_18o + 20) = (int)func_00687155(local_38b);
                            if (!*(int *)((char *)local_18o + 20)) {
                                break;
                            }
                        }
                    }
                }
                if (local_30p) {
                } else {
                    func_00660816((int)local_18o, arg1);
                }
                if (local_10l) {
                    if (local_10l->f24) {
                        ((Com26_2 *)local_Ck)->m26(2, (int)local_10l->f18);
                    }
                    if (local_10l->f28) {
                        ((Com26_2 *)local_Ck)->m26(3, (int)local_10l->f1C);
                    }
                }
                if (local_14o) {
                    if (local_1Ca) {
                        local_40e = local_20n->f10;
                        if (local_40e) {
                            switch (local_40e->f04) {
                            case 0:
                                do {
                                    if (local_30p) {
                                        local_44d = func_0069E1A5(arg1->f938);
                                        if (local_44d) {
                                            local_44d->f04 = local_24a;
                                            local_44d->f08 = arg0;
                                            local_44d->f0C = local_18o;
                                            if (arg0->f94) {
                                                memcpy((char *)((int)local_44d + 92), (char *)arg0->f9C, 68);
                                            }
                                            switch (local_20n->f08) {
                                            case 0:
                                                local_44d->f10 = 0;
                                                local_44d->f54 = 0;
                                                break;
                                            case 1:
                                                local_44d->f10 = 0;
                                                local_44d->f54 = 1;
                                                local_44d->f58 = (int)local_40e + 12;
                                                break;
                                            case 2:
                                                local_44d->f10 = 1;
                                                func_0066C6AB((int)local_40e + 12, (int)arg1->f2FC, (int)local_44d + 20);
                                                func_0067B2FB((S_0067B2FB_8 *)((int)local_44d + 20));
                                                local_44d->f54 = 0;
                                                break;
                                            default:
                                                local_44d->f10 = 0;
                                                local_44d->f54 = 0;
                                            }
                                        }
                                    } else {
                                        switch (local_20n->f08) {
                                        case 0:
                                            local_48c = 0;
                                            break;
                                        case 1:
                                            local_48c = (S_00428FFC_mC *)((int)local_40e + 12);
                                            break;
                                        case 2:
                                            func_0066C6AB((int)local_40e + 12, (int)arg1->f2FC, (int)D_00906450);
                                            local_48c = (S_00428FFC_mC *)D_00906450;
                                            break;
                                        default:
                                            local_48c = 0;
                                        }
                                        if (arg0->f50) {
                                            local_8i = (S_00428FFC_mC *)arg0->f50[local_24a];
                                            if (local_8i) {
                                                if (local_34c) {
                                                    func_00665253(local_48c, 0, local_8i, (S_00428FFC_mC *)arg0, local_18o, local_28a, arg1);
                                                } else {
                                                    if (local_48c && (local_10l && local_10l->f20)) {
                                                        ((Com26_2 *)local_Ck)->m26(1, (int)local_48c);
                                                    }
                                                    if (!arg0->f04) {
                                                        *(int *)((char *)local_8i + 32) |= 4;
                                                    } else {
                                                        *(int *)((char *)local_8i + 32) &= ~0x4;
                                                    }
                                                    do {
                                                        local_4Cf = ((Com30_7 *)local_Ck)->m30(*(int *)((char *)local_8i + 8), *(int *)((char *)local_8i + 12), *(int *)((char *)local_8i + 16), *(int *)((char *)local_8i + 20), *(int *)((char *)local_8i + 24), *(int *)((char *)local_8i + 28), (int)local_8i->f20);
                                                        switch (local_4Cf) {
                                                        case 0:
                                                            break;
                                                        case -0x7789fde4:
                                                            func_006A00DC(1, (int)arg1);
                                                            break;
                                                        default:
                                                            func_006646C9(local_4Cf, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x5ff);
                                                            local_4Cf = 0;
                                                        }
                                                    } while (local_4Cf);
                                                }
                                            }
                                        }
                                    }
                                } while ((local_40e = local_40e->f00) != 0);
                                break;
                            case 1:
                                do {
                                    if (local_30p) {
                                        local_50f = func_0069E1A5(arg1->f938);
                                        if (local_50f) {
                                            local_50f->f04 = local_24a;
                                            local_50f->f08 = arg0;
                                            local_50f->f0C = local_18o;
                                            if (arg0->f94) {
                                                memcpy((char *)((int)local_50f + 92), (char *)arg0->f9C, 68);
                                            }
                                            switch (local_20n->f08) {
                                            case 0:
                                                local_50f->f10 = 0;
                                                local_50f->f54 = 0;
                                                break;
                                            case 1:
                                                local_50f->f10 = 0;
                                                local_50f->f54 = 1;
                                                local_50f->f58 = (int)local_40e + 12;
                                                break;
                                            case 2:
                                                local_50f->f10 = 1;
                                                func_0066C6AB((int)local_40e + 12, (int)arg1->f2FC, (int)local_50f + 20);
                                                func_0067B2FB((S_0067B2FB_8 *)((int)local_50f + 20));
                                                local_50f->f54 = 0;
                                                break;
                                            default:
                                                local_50f->f10 = 0;
                                                local_50f->f54 = 0;
                                            }
                                        }
                                    } else {
                                        switch (local_20n->f08) {
                                        case 0:
                                            local_54f = 0;
                                            break;
                                        case 1:
                                            local_54f = (S_00428FFC_mC *)((int)local_40e + 12);
                                            break;
                                        case 2:
                                            func_0066C6AB((int)local_40e + 12, (int)arg1->f2FC, (int)D_00906450);
                                            local_54f = (S_00428FFC_mC *)D_00906450;
                                            break;
                                        default:
                                            local_54f = 0;
                                        }
                                        if (arg0->f50) {
                                            local_8i = (S_00428FFC_mC *)arg0->f50[local_24a];
                                            if (local_8i) {
                                                if (local_40e->f52 || local_40e->f53) {
                                                    func_0068BA18(local_24a, (S_00428FFC_mC *)arg0, (S_0068BA18_10 *)((int)local_40e + 76));
                                                    func_006AB669(local_54f, local_8i, arg0, (int)local_18o, local_28a, (S_006AB669_1C *)((int)local_40e + 76), arg1);
                                                } else if (local_34c) {
                                                    func_00665253(local_54f, 0, local_8i, (S_00428FFC_mC *)arg0, local_18o, local_28a, arg1);
                                                } else {
                                                    func_0068BA18(local_24a, (S_00428FFC_mC *)arg0, (S_0068BA18_10 *)((int)local_40e + 76));
                                                    if (local_54f && (local_10l && local_10l->f20)) {
                                                        ((Com26_2 *)local_Ck)->m26(1, (int)local_54f);
                                                    }
                                                    if (!arg0->f04) {
                                                        *(int *)((char *)local_8i + 32) |= 4;
                                                    } else {
                                                        *(int *)((char *)local_8i + 32) &= ~0x4;
                                                    }
                                                    do {
                                                        local_58e = ((Com30_7 *)local_Ck)->m30(*(int *)((char *)local_8i + 8), *(int *)((char *)local_8i + 12), *(int *)((char *)local_8i + 16), *(int *)((char *)local_8i + 20), *(int *)((char *)local_8i + 24), *(int *)((char *)local_8i + 28), (int)local_8i->f20);
                                                        switch (local_58e) {
                                                        case 0:
                                                            break;
                                                        case -0x7789fde4:
                                                            func_006A00DC(1, (int)arg1);
                                                            break;
                                                        default:
                                                            func_006646C9(local_58e, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x6bd);
                                                            local_58e = 0;
                                                        }
                                                    } while (local_58e);
                                                }
                                            }
                                        }
                                    }
                                } while ((local_40e = local_40e->f00) != 0);
                                break;
                            case 2:
                                if (arg0->f50) {
                                    local_8i = (S_00428FFC_mC *)arg0->f50[local_24a];
                                    if (local_8i) {
                                        local_5Ch = (S_00428FFC_mC *)*(int *)((char *)local_8i + 16);
                                        if (!arg0->f04) {
                                            *(int *)((char *)local_8i + 32) |= 4;
                                        } else {
                                            *(int *)((char *)local_8i + 32) &= ~0x4;
                                        }
                                        do {
                                            switch (local_20n->f08) {
                                            case 0:
                                                local_60h = 0;
                                                break;
                                            case 1:
                                                local_60h = (S_00428FFC_mC *)((int)local_40e + 12);
                                                break;
                                            case 2:
                                                func_0066C6AB((int)local_40e + 12, (int)arg1->f2FC, (int)D_00906450);
                                                local_60h = (S_00428FFC_mC *)D_00906450;
                                                break;
                                            default:
                                                local_60h = 0;
                                            }
                                            if (local_60h && (local_10l && (local_10l->f20 && !local_34c))) {
                                                ((Com26_2 *)local_Ck)->m26(1, (int)local_60h);
                                            }
                                            local_64h = local_40e->f08;
                                            if (local_64h->f04 == 17) {
                                                local_5Ch = local_64h->f7C;
                                            } else {
                                                func_00671105(local_34c, local_18o, local_64h);
                                            }
                                            if (local_34c) {
                                                func_0066585A(local_60h, local_5Ch, local_8i, local_18o, local_64h, arg1);
                                            } else {
                                                do {
                                                    local_68g = ((Com30_7 *)local_Ck)->m30(*(int *)((char *)local_8i + 8), *(int *)((char *)local_8i + 12), (int)local_5Ch, *(int *)((char *)local_8i + 20), *(int *)((char *)local_8i + 24), *(int *)((char *)local_8i + 28), (int)local_8i->f20);
                                                    switch (local_68g) {
                                                    case 0:
                                                        break;
                                                    case -0x7789fde4:
                                                        func_006A00DC(1, (int)arg1);
                                                        break;
                                                    default:
                                                        func_006646C9(local_68g, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x74e);
                                                        local_68g = 0;
                                                    }
                                                } while (local_68g);
                                            }
                                        } while ((local_40e = local_40e->f00) != 0);
                                    }
                                }
                            }
                        }
                    }
                } else if (local_30p) {
                    local_6Cj = func_0069E1A5(arg1->f938);
                    if (local_6Cj) {
                        local_6Cj->f04 = local_24a;
                        local_6Cj->f08 = arg0;
                        local_6Cj->f0C = local_18o;
                        if (arg0->f94) {
                            memcpy((char *)((int)local_6Cj + 92), (char *)arg0->f9C, 68);
                        }
                        local_70j = func_0067C05E(0, local_10l);
                        if (local_70j) {
                            local_6Cj->f10 = 1;
                            *(Block64 *)((char *)local_6Cj + 20) = *(Block64 *)local_70j;
                            local_6Cj->f54 = 0;
                        } else {
                            local_6Cj->f10 = 0;
                            local_6Cj->f54 = 0;
                        }
                    }
                } else if (arg0->f50) {
                    local_8i = (S_00428FFC_mC *)arg0->f50[local_24a];
                    if (local_8i) {
                        if (local_34c) {
                            func_00665253((S_00428FFC_mC *)local_10l->f14, 0, local_8i, (S_00428FFC_mC *)arg0, local_18o, local_28a, arg1);
                        } else {
                            if (local_10l && local_10l->f20) {
                                ((Com26_2 *)local_Ck)->m26(1, (int)local_10l->f14);
                            }
                            if (!arg0->f04) {
                                *(int *)((char *)local_8i + 32) |= 4;
                            } else {
                                *(int *)((char *)local_8i + 32) &= ~0x4;
                            }
                            do {
                                local_74j = ((Com30_7 *)local_Ck)->m30(*(int *)((char *)local_8i + 8), *(int *)((char *)local_8i + 12), *(int *)((char *)local_8i + 16), *(int *)((char *)local_8i + 20), *(int *)((char *)local_8i + 24), *(int *)((char *)local_8i + 28), (int)local_8i->f20);
                                switch (local_74j) {
                                case 0:
                                    break;
                                case -0x7789fde4:
                                    func_006A00DC(1, (int)arg1);
                                    break;
                                default:
                                    func_006646C9(local_74j, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x7f7);
                                    local_74j = 0;
                                }
                            } while (local_74j);
                        }
                    }
                }
            }
            if (local_18o) {
                *(int *)&local_18o += 100;
            }
            if (local_28a) {
                *(int *)&local_28a += 56;
            }
        }
    }
    if (0) {
        sprintf((int)local_13Cp, (int)"ASYNC COUNT %d \n", D_00DA4348);
        func_006648F0((char *)(int)local_13Cp);
        D_00DA4348 = 0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0068B099 ff7 func_0068B099 */
void func_0068B099(S_0068173D_8 *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0 && arg1->f81C) {
        if (arg1->f984) {
            func_0068A349(arg0, arg1);
        } else {
            func_00689D44(arg0, arg1);
        }
    }
}

/* @draft 0x0068B0DE ff7 func_0068B0DE */
void func_0068B0DE(S_0068173D_8 *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        if (arg1->f984) {
            func_0068A349(arg0, arg1);
        } else {
            func_00689D44(arg0, arg1);
        }
    }
}

/* @draft 0x0068B117 ff7 func_0068B117 */
void func_0068B117(S_0068B117_8 *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        func_0066083E(arg0->f14, arg1);
    }
}

/* @draft 0x0068B135 ff7 func_0068B135 */
void func_0068B135(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        func_0066083E(*(int *)((char *)arg0 + 4), arg1);
    }
}

/* @draft 0x0068B153 ff7 func_0068B153 */
void func_0068B153(S_0068B153_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < arg0->f00; local_4i++) {
            func_0066083E(*(int *)((char *)arg0->f04[local_4i] + 4), arg1);
        }
    }
}

/* @draft 0x0068B19B ff7 func_0068B19B */
void func_0068B19B(int arg0, S_0040AA70_m8 *arg1)
{
    if (arg1 && arg1->f81C) {
        arg1->f928 = arg0;
        switch (arg0) {
        case 0:
            arg1->f2EC->f00 = 1e-45f;
            arg1->f2F0->f00 = 0.0f;
            func_0066083E((int)arg1->f2EC, arg1);
            break;
        case 1:
            arg1->f2EC->f00 = 0.0f;
            arg1->f2F0->f00 = 1e-45f;
            func_0066083E((int)arg1->f2F0, arg1);
        }
    }
}

/* @draft 0x0068B247 ff7 func_0068B247 */
int func_0068B247(int arg0, S_0040AA70_m8 *arg1)
{
    int *local_Cb;
    int *local_8;
    int local_4i;

    local_4i = 0;
    if (arg1 && !arg1->f81C) {
        if (arg1->f984) {
            if (func_0069ECFA(0, 1, func_00676FBB(1), arg1->f2E4, arg1)) {
                local_8 = arg1->f2E0;
                if (local_8 && func_006646C9(((Com10_0 *)local_8)->m10(), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x89e)) {
                    local_4i = 1;
                }
            }
        } else {
            local_Cb = arg1->f2C4;
            if (local_Cb && func_006646C9(((Com19_0 *)local_Cb)->m19(), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x8a9)) {
                local_4i = 1;
            }
        }
        arg1->f81C = local_4i;
        func_00660965(arg0, arg1);
    }
    arg1->f81C = local_4i;
    return local_4i;
}

/* @draft 0x0068B34C ff7 func_0068B34C */
void func_0068B34C(S_0068B34C_8 *arg0)
{
    int *local_8a;
    int *local_4i;

    if (arg0 && arg0->f81C) {
        if (arg0->f984) {
            local_4i = arg0->f2E0;
            if (local_4i && func_006646C9(((Com11_0 *)local_4i)->m11(), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x8c2)) {
                arg0->f81C = 0;
            }
        } else {
            local_8a = arg0->f2C4;
            if (local_8a && func_006646C9(((Com20_0 *)local_8a)->m20(), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x8cc)) {
                arg0->f81C = 0;
            }
        }
    }
}

/* WHAT IT DOES: draws one part that was noted for a later pass, through its execute buffer.
 * HOW: The matrix kept in the note is set, or the one f58 points to. A texture whose surface
 *      reports itself lost is restored through func_00687155 first. The part is left out when the
 *      restore fails. The buffer is executed without clipping when f04 of the object is 0.
 * Entry: arg0 the note: f04 the number of the part, f08 the object, f10 and f54 the kind of
 *      matrix. arg1 the graphics record.
 * Exit: the part is drawn. */
/* @implements 0x0068B402 ff7 func_0068B402 */
void func_0068B402(S_0068B402_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_24k;
    int local_20k;
    S_00428FFC_mC *local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int *local_Ch;
    S_0068B402_m8 *local_8g;
    S_0068B402_m4 *local_4i;

    local_18g = 0;
    local_Ch = arg1->f2C4;
    local_4i = arg0->f08;
    local_8g = (S_0068B402_m8 *)(local_4i->f34 + arg0->f04 * 100);
    if (arg0->f10) {
        func_006606B3(0, (int)arg0 + 20, local_4i->f40, arg1);
    }
    if (arg0->f54) {
        func_006606B3(0, arg0->f58, local_4i->f40, arg1);
    }
    local_14e = 0;
    if (local_4i->f30) {
        local_14e = local_4i->f30->f6C + arg0->f04 * 56;
    }
    if (local_8g) {
        local_1Cl = local_8g->f14;
        if (local_1Cl && *(int *)((char *)local_1Cl + 8)) {
            local_20k = ((Com24_0 *)*(int *)((char *)local_1Cl + 8))->m24();
            if (local_20k == -0x7789fe3e) {
                local_8g->f14 = func_00687155(local_1Cl);
                if (!local_8g->f14) {
                    local_18g = 1;
                }
            }
        }
    }
    if (!local_18g) {
        local_10c = local_4i->f4C[arg0->f04];
        if (local_10c) {
            if (local_4i->f04) {
                local_24k = 1;
            } else {
                local_24k = 2;
            }
            func_006646C9(((Com8_3 *)local_Ch)->m8(local_10c, (int)arg1->f2D0, local_24k), "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x937);
        }
    }
}

/* @draft 0x0068B573 ff7 func_0068B573 */
void func_0068B573(S_0068B573_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_14i;
    int *local_10d;
    S_0068B573_mC *local_Cf;
    int local_8f;
    S_0068B573_m4 *local_4i;

    local_10d = arg1->f2E0;
    local_4i = arg0->f08;
    local_8f = arg0->f0C;
    if (local_4i->f50) {
        local_Cf = (S_0068B573_mC *)local_4i->f50[arg0->f04];
        if (local_Cf) {
            func_00660816(local_8f, arg1);
            if (arg0->f10) {
                ((Com26_2 *)local_10d)->m26(1, (int)arg0 + 20);
            }
            if (arg0->f54) {
                ((Com26_2 *)local_10d)->m26(1, arg0->f58);
            }
            if (!local_4i->f04) {
                local_Cf->f20 |= 4;
            } else {
                local_Cf->f20 &= ~0x4;
            }
            do {
                local_14i = ((Com30_7 *)local_10d)->m30(local_Cf->f08, local_Cf->f0C, local_Cf->f10, local_Cf->f14, local_Cf->f18, local_Cf->f1C, local_Cf->f20);
                switch (local_14i) {
                case 0:
                    break;
                case -0x7789fde4:
                    func_006A00DC(1, (int)arg1);
                    break;
                default:
                    func_006646C9(local_14i, "C:\\lib\\src\\graphics\\dx_rendi.cpp", 0x998);
                    local_14i = 0;
                }
            } while (local_14i);
        }
    }
}
