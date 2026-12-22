#include "game.h"

/* @draft 0x00682A60 ff7 func_00682A60 */
void func_00682A60(int *arg0)
{
    *arg0 = 0x807b;
}

/* @draft 0x00682A6E ff7 func_00682A6E */
void func_00682A6E(int *arg0)
{
    D_00905908 = *arg0;
}

/* @draft 0x00682A7E ff7 func_00682A7E */
int func_00682A7E(void)
{
    return (int)&D_00905908;
}

/* @draft 0x00682A88 ff7 func_00682A88 */
void func_00682A88(S_005EF440_m4 *arg0, S_00682A88_C *arg1, S_006840A0_C *arg2, int arg3)
{
    int local_110o;
    int local_10Cp[16];
    int local_CCb;
    S_005EF440_m4 *local_C8l;
    int local_C4k[16];
    int local_84o[16];
    int local_44n[16];
    S_00682A88_m4 *local_4i;

    if (arg2->f18) {
        *(Block64 *)arg0 = *(Block64 *)arg2->f20;
    } else {
        local_CCb = 0;
        if (D_00905908 & 1) {
            local_C8l = (S_005EF440_m4 *)(int)local_C4k;
            for (local_110o = 0; local_110o < 3; local_110o++) {
                switch (*(u8 *)((char *)arg2 + local_110o + 12)) {
                case 0:
                    if (arg1->f00->f00 != 0.0f) {
                        if (D_00905908 & 2) {
                            func_0067B4B3(-arg1->f00->f00, local_C8l);
                        } else {
                            ((int (*)(int, int))func_0067B4B3)(*(int *)arg1->f00, (int)local_C8l);
                        }
                        local_CCb++;
                        *(int *)&local_C8l += 64;
                    }
                    break;
                case 1:
                    if (arg1->f00->f04 != 0.0f) {
                        if (D_00905908 & 4) {
                            func_0067B511(-arg1->f00->f04, local_C8l);
                        } else {
                            ((int (*)(int, int))func_0067B511)(*(int *)((char *)arg1->f00 + 4), (int)local_C8l);
                        }
                        local_CCb++;
                        *(int *)&local_C8l += 64;
                    }
                    break;
                case 2:
                    if (arg1->f00->f08 != 0.0f) {
                        if (D_00905908 & 8) {
                            func_0067B56E(-arg1->f00->f08, local_C8l);
                        } else {
                            ((int (*)(int, int))func_0067B56E)(*(int *)((char *)arg1->f00 + 8), (int)local_C8l);
                        }
                        local_CCb++;
                        *(int *)&local_C8l += 64;
                    }
                }
            }
        }
        switch (local_CCb) {
        case 0:
            func_0066BF60(arg0);
            break;
        case 1:
            *(Block64 *)arg0 = *(Block64 *)local_C4k;
            break;
        case 2:
            func_0066BFDE((int)local_84o, (int)local_C4k, (int)arg0);
            break;
        case 3:
            func_0066BFDE((int)local_84o, (int)local_C4k, (int)local_10Cp);
            func_0066BFDE((int)local_44n, (int)local_10Cp, (int)arg0);
        }
        if (D_00905908 & 0x10) {
            local_4i = (S_00682A88_m4 *)((int)arg1->f00 + 12);
            if (D_00905908 & 0x20) {
                arg0->f30 = -local_4i->f00;
            } else {
                arg0->f30 = local_4i->f00;
            }
            if (D_00905908 & 0x40) {
                arg0->f34 = -local_4i->f04;
            } else {
                arg0->f34 = local_4i->f04;
            }
            if (D_00905908 & 0x80) {
                arg0->f38 = -local_4i->f08;
            } else {
                arg0->f38 = local_4i->f08;
            }
        }
    }
}

/* WHAT IT DOES: Builds the root matrix of a skeleton for one frame.
 * HOW: Takes the ready matrix if the frame has one. Otherwise it adds the skeleton's own
 * angles to the frame's, makes one matrix for each angle that is not 0 in the animation's
 * order of axes, and multiplies them. The bits of a debug word turn the rotation and the
 * position on and turn their signs round. The skeleton's own offset is added last. The casts
 * to double make the offset load before the sum's place, as in the original.
 * Entry: the matrix to fill, the frame, the animation, the skeleton.
 * Exit: the matrix is filled. */
/* @implements 0x00682DE5 ff7 func_00682DE5 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00682DE5(S_005EF440_m4 *arg0, int *arg1, S_00682DE5_10 *arg2, S_00682DE5_14 *arg3)
{
    S_00682DE5_m120 *local_120o;
    int local_11Co;
    int local_118l[16];
    int local_D8n;
    float local_D4k;
    float local_D0;
    float local_CCn;
    S_005EF440_m4 *local_C8g;
    int local_C4i[16];
    int local_84m[16];
    int local_44k[16];
    S_00682DE5_m4 *local_4i;

    if (arg2->f18) {
        memcpy((char *)arg0, (char *)arg2->f20, 64);
    } else {
        local_120o = arg3->fA4;
        local_D8n = 0;
        if (D_00905908 & 1) {
            local_C8g = (S_005EF440_m4 *)(int)local_C4i;
            for (local_11Co = 0; local_11Co < 3; local_11Co++) {
                switch (*(u8 *)((char *)arg2 + local_11Co + 12)) {
                case 0:
                    local_CCn = *(float *)*arg1 + local_120o->f04;
                    if (local_CCn != 0.0f) {
                        if (D_00905908 & 2) {
                            func_0067B4B3(-local_CCn, local_C8g);
                        } else {
                            ((int (*)(int, int))func_0067B4B3)(*(int *)&local_CCn, (int)local_C8g);
                        }
                        local_D8n++;
                        *(int *)&local_C8g += 64;
                    }
                    break;
                case 1:
                    local_D0 = *(float *)((char *)*arg1 + 4) + local_120o->f08;
                    if (local_D0 != 0.0f) {
                        if (D_00905908 & 4) {
                            func_0067B511(-local_D0, local_C8g);
                        } else {
                            ((int (*)(int, int))func_0067B511)(*(int *)&local_D0, (int)local_C8g);
                        }
                        local_D8n++;
                        *(int *)&local_C8g += 64;
                    }
                    break;
                case 2:
                    local_D4k = *(float *)((char *)*arg1 + 8) + local_120o->f0C;
                    if (local_D4k != 0.0f) {
                        if (D_00905908 & 8) {
                            func_0067B56E(-local_D4k, local_C8g);
                        } else {
                            ((int (*)(int, int))func_0067B56E)(*(int *)&local_D4k, (int)local_C8g);
                        }
                        local_D8n++;
                        *(int *)&local_C8g += 64;
                    }
                }
            }
        }
        switch ((u32)local_D8n) {
        case 0:
            func_0066BF60(arg0);
            break;
        case 1:
            memcpy((char *)arg0, (char *)(int)local_C4i, 64);
            break;
        case 2:
            func_0066BFDE((int)local_84m, (int)local_C4i, (int)arg0);
            break;
        case 3:
            func_0066BFDE((int)local_84m, (int)local_C4i, (int)local_118l);
            func_0066BFDE((int)local_44k, (int)local_118l, (int)arg0);
        }
        if (D_00905908 & 0x10) {
            local_4i = (S_00682DE5_m4 *)(*arg1 + 12);
            if (D_00905908 & 0x20) {
                arg0->f30 = -local_4i->f00;
            } else {
                arg0->f30 = local_4i->f00;
            }
            if (D_00905908 & 0x40) {
                arg0->f34 = -local_4i->f04;
            } else {
                arg0->f34 = local_4i->f04;
            }
            if (D_00905908 & 0x80) {
                arg0->f38 = -local_4i->f08;
            } else {
                arg0->f38 = local_4i->f08;
            }
        }
        arg0->f30 = (float)((double)local_120o->f10 + arg0->f30);
        arg0->f34 = (float)((double)local_120o->f14 + arg0->f34);
        arg0->f38 = (float)((double)local_120o->f18 + arg0->f38);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Builds the matrix of one bone from its three angles.
 * HOW: Takes the ready matrix if the animation has one. Otherwise it makes one matrix for each
 * angle that is not 0, in the animation's order of axes, and multiplies them. A bone with a
 * parent is moved along z by the parent's length. The cast to double makes the length load
 * before the sum's place, as in the original.
 * Entry: number of the bone, matrix to fill, the angles, one value that is not used, the
 * animation, the bone, the skeleton.
 * Exit: returns the matrix that holds the result. */
/* @implements 0x006831C3 ff7 func_006831C3 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_005EF440_m4 *func_006831C3(int arg0, S_005EF440_m4 *arg1, S_006831C3_mCC *arg2, int arg3, S_006840A0_C *arg4, S_006831C3_1C *arg5, S_00428FFC_mC *arg6)
{
    int local_114o;
    int local_110m;
    int local_10Cn[16];
    S_006831C3_mCC *local_CCp;
    int local_C8i;
    S_005EF440_m4 *local_C4h;
    int local_C0f[16];
    int local_80k[16];
    int local_40m[16];

    if (arg4->f18) {
        arg1 = (S_005EF440_m4 *)(arg4->f20 + (arg0 + 1) * 64);
    } else {
        local_CCp = arg2;
        local_C8i = 0;
        local_C4h = (S_005EF440_m4 *)(int)local_C0f;
        for (local_110m = 0; local_110m < 3; local_110m++) {
            local_114o = *(s8 *)((char *)arg4 + local_110m + 12);
            switch (local_114o) {
            case 0:
                if (local_CCp->f00 != 0.0f) {
                    ((int (*)(int, int))func_0067B4B3)(*(int *)local_CCp, (int)local_C4h);
                    local_C8i++;
                    *(int *)&local_C4h += 64;
                }
                break;
            case 1:
                if (local_CCp->f04 != 0.0f) {
                    ((int (*)(int, int))func_0067B511)(*(int *)((char *)local_CCp + 4), (int)local_C4h);
                    local_C8i++;
                    *(int *)&local_C4h += 64;
                }
                break;
            case 2:
                if (local_CCp->f08 != 0.0f) {
                    ((int (*)(int, int))func_0067B56E)(*(int *)((char *)local_CCp + 8), (int)local_C4h);
                    local_C8i++;
                    *(int *)&local_C4h += 64;
                }
            }
        }
        switch ((u32)local_C8i) {
        case 0:
            func_0066BF60(arg1);
            break;
        case 1:
            memcpy((char *)arg1, (char *)(int)local_C0f, 64);
            break;
        case 2:
            func_0066BFAC(arg1);
            func_0066BFDE((int)local_80k, (int)local_C0f, (int)arg1);
            break;
        case 3:
            func_0066BFAC(arg1);
            func_0066BFDE((int)local_80k, (int)local_C0f, (int)local_10Cn);
            func_0066BFDE((int)local_40m, (int)local_10Cn, (int)arg1);
        }
        if (arg5->f08 >= 0) {
            arg1->f38 = (float)((double)*(float *)((char *)*(int *)((char *)arg6 + 20) + arg5->f08 * 28 + 12) + arg1->f38);
        }
    }
    return arg1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Builds the matrix of one bone from its three angles, with the skeleton's own
 * angles and offset added.
 * HOW: Takes the ready matrix if the animation has one. Otherwise it adds the two sets of
 * angles, makes one matrix for each sum that is not 0, in the animation's order of axes, and
 * multiplies them. A bone with a parent is moved along z by the parent's length and then by
 * the offset. The casts to double make each number load before the sum's place, as in the
 * original.
 * Entry: number of the bone, matrix to fill, the angles, one value that is not used, the
 * animation, the bone, the skeleton.
 * Exit: returns the matrix that holds the result. */
/* @implements 0x00683454 ff7 func_00683454 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_005EF440_m4 *func_00683454(int arg0, S_005EF440_m4 *arg1, S_00683454_mD8 *arg2, int arg3, S_00683454_18 *arg4, S_00683454_1C *arg5, S_00683454_20 *arg6)
{
    int local_124n;
    S_00683454_m120 *local_120;
    int local_11Cp;
    int local_118i[16];
    S_00683454_mD8 *local_D8k;
    int local_D4l;
    float local_D0j;
    float local_CCn;
    float local_C8;
    S_005EF440_m4 *local_C4f;
    int local_C0g[16];
    int local_80k[16];
    int local_40m[16];

    if (arg4->f18) {
        arg1 = (S_005EF440_m4 *)(arg4->f20 + (arg0 + 1) * 64);
    } else {
        local_120 = arg6->fA4;
        local_D8k = arg2;
        local_D4l = 0;
        local_C4f = (S_005EF440_m4 *)(int)local_C0g;
        for (local_11Cp = 0; local_11Cp < 3; local_11Cp++) {
            local_124n = *(s8 *)((char *)arg4 + local_11Cp + 12);
            switch (local_124n) {
            case 0:
                local_C8 = local_D8k->f00 + local_120->f04;
                if (local_C8 != 0.0f) {
                    ((int (*)(int, int))func_0067B4B3)(*(int *)&local_C8, (int)local_C4f);
                    local_D4l++;
                    *(int *)&local_C4f += 64;
                }
                break;
            case 1:
                local_CCn = local_D8k->f04 + local_120->f08;
                if (local_CCn != 0.0f) {
                    ((int (*)(int, int))func_0067B511)(*(int *)&local_CCn, (int)local_C4f);
                    local_D4l++;
                    *(int *)&local_C4f += 64;
                }
                break;
            case 2:
                local_D0j = local_D8k->f08 + local_120->f0C;
                if (local_D0j != 0.0f) {
                    ((int (*)(int, int))func_0067B56E)(*(int *)&local_D0j, (int)local_C4f);
                    local_D4l++;
                    *(int *)&local_C4f += 64;
                }
            }
        }
        switch ((u32)local_D4l) {
        case 0:
            func_0066BF60(arg1);
            break;
        case 1:
            memcpy((char *)arg1, (char *)(int)local_C0g, 64);
            break;
        case 2:
            func_0066BFAC(arg1);
            func_0066BFDE((int)local_80k, (int)local_C0g, (int)arg1);
            break;
        case 3:
            func_0066BFAC(arg1);
            func_0066BFDE((int)local_80k, (int)local_C0g, (int)local_118i);
            func_0066BFDE((int)local_40m, (int)local_118i, (int)arg1);
        }
        if (arg5->f08 >= 0) {
            arg1->f38 = (float)((double)arg6->f14[arg5->f08].f0C + arg1->f38);
            arg1->f30 = (float)((double)local_120->f10 + arg1->f30);
            arg1->f34 = (float)((double)local_120->f14 + arg1->f34);
            arg1->f38 = (float)((double)local_120->f18 + arg1->f38);
        }
    }
    return arg1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0068376A ff7 func_0068376A */
void func_0068376A(int arg0, S_006908CE_m8 *arg1, S_0068376A_10 *arg2, S_00428FFC_mC *arg3, S_0040AA70_m8 *arg4)
{
    int local_230l;
    int local_22Cp;
    S_005EF440_m4 *local_228m;
    S_005EF440_m4 *local_224m;
    S_005EF440_m4 *local_220n;
    int local_21Cn[16];
    S_0068376A_m1DC *local_1DCf;
    S_0068376A_m1D8 *local_1D8;
    int local_1D4d;
    S_0068376A_m1D0 *local_1D0d;
    int local_1CCd;
    int local_1C8a;
    int local_1C4a[16];
    S_0068376A_m184 *local_184i;
    int local_180i[1];
    int local_17Ci;
    S_0068376A_m178 *local_178;
    float local_174f;
    float local_170g;
    float local_16Ck;
    int local_168g[16];
    int local_128e[16];
    int local_E8i[16];
    S_005EF440_m4 *local_A8k;
    S_005EF440_m4 *local_A4k;
    S_005EF440_m4 *local_A0k;
    int local_9Ca;
    int local_98n[3];
    int local_8Cb;
    int unused_88[3];
    int local_7Cc;
    int unused_78d[3];
    int local_6Cp;
    int unused_68h[3];
    int local_5C;
    float local_58n;
    int local_54[16];
    S_0068376A_m14 *local_14;
    S_0069E324_8 *local_10l;
    S_005EF440_m4 *local_Cl;
    int local_8i;
    int local_4i;

    if (arg1 && (arg3 && (arg0 >= 0 && arg0 < (int)arg1->f04))) {
        local_4i = 0;
        local_58n = 1.0f;
        local_14 = (S_0068376A_m14 *)((int)arg1->f14 + arg0 * 8);
        if (arg1->f18) {
            arg1->f20 = arg1->f1C + arg0 * ((int)arg1->f08 + 1) * 64;
        }
        local_10l = arg4->f2F4;
        func_0069E324(local_10l);
        local_220n = func_0069E3B3(local_10l);
        local_A8k = local_220n;
        if (arg3->fA4 && *arg3->fA4) {
            local_9Ca = (int)func_00682DE5;
            local_8i = (int)func_00683454;
        } else {
            local_9Ca = (int)func_00682A88;
            local_8i = (int)func_006831C3;
        }
        ((int (*)(int, int, int, int))local_9Ca)((int)local_A8k, (int)local_14, (int)arg1, (int)arg3);
        if (*(int *)((char *)arg3 + 12) & 0x400) {
            *(Block64 *)((char *)arg3 + 36) = *(Block64 *)local_A8k;
        }
        if (arg2) {
            if (arg2->f28 != 1.0f) {
                local_58n = arg2->f28;
                local_A8k->f30 *= local_58n;
                local_A8k->f34 *= local_58n;
                local_A8k->f38 *= local_58n;
                local_4i = 1;
            }
            if (local_4i) {
                *(Block64 *)local_E8i = *(Block64 *)local_A8k;
                func_0067B373(*(int *)&local_58n, (S_005EF440_m4 *)(int)local_54);
                func_0066C6AB((int)local_54, (int)local_E8i, (int)local_A8k);
            }
            if (arg2->f1C != 1.0f || (arg2->f20 != 1.0f || arg2->f24 != 1.0f)) {
                *(Block64 *)local_128e = *(Block64 *)local_A8k;
                func_0067B39E((S_0067B39E_8 *)((int)arg2 + 28), (S_005EF440_m4 *)(int)local_54);
                func_0066C6AB((int)local_54, (int)local_128e, (int)local_A8k);
                local_A8k->f30 *= arg2->f1C;
                local_A8k->f34 *= arg2->f20;
                local_A8k->f38 *= arg2->f24;
            }
            if (D_00905908 & 0x4000) {
                func_0067A615((S_006612A9_C *)((int)arg2 + 44), local_A8k);
            }
            if (arg2->f14 != 0.0f) {
                ((int (*)(int, int))func_0067B511)(*(int *)((char *)arg2 + 20), (int)local_168g);
                func_0067B81F(1, *(int *)((char *)arg2 + 20), local_A8k);
            } else {
                func_0066BF60((S_005EF440_m4 *)(int)local_168g);
            }
            if (arg2->f10 != 0.0f) {
                func_0067B81F(0, *(int *)((char *)arg2 + 16), local_A8k);
            }
            if (arg2->f18 != 0.0f) {
                func_0067B81F(2, *(int *)((char *)arg2 + 24), local_A8k);
            }
            if (D_00905908 & 0x400) {
                func_0066C846((int)local_168g, (int)arg2 + 4, (int)&local_174f);
                local_A8k->f30 += local_174f;
                local_A8k->f34 += local_170g;
                local_A8k->f38 += local_16Ck;
            } else {
                local_A8k->f30 += arg2->f04;
                local_A8k->f34 += arg2->f08;
                local_A8k->f38 += arg2->f0C;
            }
        }
        if (*(int *)((char *)arg3 + 12) & 0x800) {
            *(Block64 *)((char *)arg3 + 100) = *(Block64 *)local_A8k;
        }
        if (*(int *)((char *)arg3 + 12) & 0x2000 && arg2->f6C) {
            arg2->f6C->f00 = *(int *)((char *)local_A8k + 48);
            arg2->f6C->f04 = *(int *)((char *)local_A8k + 52);
            arg2->f6C->f08 = *(int *)((char *)local_A8k + 56);
        }
        if (*(int *)((char *)arg3 + 28)) {
            local_184i = (S_0068376A_m184 *)*(int *)((char *)*(int *)((char *)arg3 + 28) + 12);
            while (local_184i) {
                local_180i[0] = local_184i->f04;
                switch (*(s16 *)local_180i) {
                case 0:
                    break;
                case 1:
                    local_17Ci = *(s16 *)((char *)local_180i + 2);
                    local_178 = (S_0068376A_m178 *)(*(int *)((char *)arg3 + 20) + local_17Ci * 28);
                    local_224m = func_0069E3B3(local_10l);
                    local_A0k = local_224m;
                    func_0069E324(local_10l);
                    local_228m = func_0069E3B3(local_10l);
                    local_A4k = local_228m;
                    if ((int)arg1->f08 > 0) {
                        local_1CCd = local_14->f04 + local_17Ci * 12;
                    } else {
                        local_1CCd = (int)D_00DA4248;
                    }
                    local_1C8a = ((int (*)(int, int, int, int, int, int, int))local_8i)(local_17Ci, (int)local_1C4a, local_1CCd, (int)local_14, (int)arg1, (int)local_178, (int)arg3);
                    func_0066C6AB(local_1C8a, (int)local_A0k, (int)local_A4k);
                    if (D_00905908 & 0x8000) {
                        if (*(int *)((char *)arg3 + 12) & 0x4000 && arg2->f70) {
                            local_Cl = (S_005EF440_m4 *)(arg2->f70 + (local_17Ci + 1) * 64);
                            func_0066C6AB((int)local_A4k, (int)arg4->f2FC, (int)local_Cl);
                            local_Cl->f0C = 0;
                            local_Cl->f1C = 0;
                            local_Cl->f2C = 0.0f;
                            local_Cl->f3C = 0x3f800000;
                        } else {
                            local_8Cb = 0;
                            local_7Cc = 0;
                            local_6Cp = 0;
                            local_5C = 0x3f800000;
                            local_Cl = (S_005EF440_m4 *)(int)local_98n;
                            func_0066C6AB((int)local_A4k, (int)arg4->f2FC, (int)local_Cl);
                        }
                        if (*(int *)((char *)arg3 + 12) & 0x2000 && arg2->f6C) {
                            arg2->f6C[local_17Ci + 1].f00 = *(int *)((char *)local_A4k + 48);
                            arg2->f6C[local_17Ci + 1].f04 = *(int *)((char *)local_A4k + 52);
                            arg2->f6C[local_17Ci + 1].f08 = *(int *)((char *)local_A4k + 56);
                        }
                    } else {
                        local_Cl = local_A4k;
                    }
                    if (local_178->f10 > 0 && local_178->f18) {
                        local_1D0d = local_178->f18;
                        for (local_1D4d = 0; local_1D4d < local_178->f10; local_1D4d++) {
                            if (local_1D0d->f04) {
                                local_1D8 = local_1D0d->f04->f04;
                                if (local_1D8) {
                                    func_006606B3(0, (int)local_Cl, (int)local_1D8->f40, arg4);
                                    if (*(int *)((char *)arg3 + 12) & 0x2000000) {
                                        local_1DCf = local_1D8->f44;
                                        if (local_1DCf) {
                                            local_1DCf->f19C = func_0067C05E(0, local_1D8->f40);
                                            if (local_1DCf->f138) {
                                                func_0066BFDE((int)local_A4k, (int)local_1DCf + 316, (int)local_21Cn);
                                                func_0069AD1F((S_005EF440_m4 *)(int)local_21Cn, (int)local_1DCf);
                                            } else {
                                                func_0069AD1F(local_A4k, (int)local_1DCf);
                                            }
                                            func_00660A8B(local_1D8, local_1DCf);
                                        }
                                    }
                                    if (*(int *)((char *)arg3 + 4) && *(int *)((char *)arg3 + 12) & 0x100000) {
                                        func_0066083E((int)local_1D8, arg4);
                                    }
                                }
                            }
                            local_1D0d++;
                        }
                    }
                    break;
                case 2:
                    local_22Cp = func_0069E362(local_10l);
                }
                local_184i = local_184i->f00;
            }
        }
        local_230l = func_0069E362(local_10l);
    }
}

/* @draft 0x006840A0 ff7 func_006840A0 */
void func_006840A0(int arg0, S_006840A0_C *arg1, S_00428FFC_mC *arg2)
{
    int local_80i;
    int local_7Cm;
    S_005EF440_m4 *local_78f;
    S_005EF440_m4 *local_74h;
    S_005EF440_m4 *local_70e;
    S_006831C3_mCC *local_6Ci;
    S_005EF440_m4 *local_68;
    int local_64d[16];
    S_006840A0_m24 *local_24b;
    int local_20c[1];
    int local_1Cc;
    S_006831C3_1C *local_18a;
    S_005EF440_m4 *local_14n;
    S_005EF440_m4 *local_10o;
    S_005EF440_m4 *local_Ck;
    S_00682A88_C *local_8i;
    S_0069E324_8 *local_4i;

    if (arg1 && (arg2 && (arg0 >= 0 && arg0 < arg1->f04))) {
        local_8i = (S_00682A88_C *)(arg1->f14 + arg0 * 8);
        arg1->f20 = arg1->f1C + arg0 * (arg1->f08 + 1) * 64;
        local_4i = func_00675C8B()->f2F4;
        func_0069E324(local_4i);
        local_70e = func_0069E3B3(local_4i);
        local_14n = local_70e;
        func_00682A88(local_14n, local_8i, arg1, (int)arg2);
        if (*(int *)((char *)arg2 + 12) & 0x400) {
            *(Block64 *)((char *)arg2 + 36) = *(Block64 *)local_14n;
        }
        *(Block64 *)arg1->f20 = *(Block64 *)local_14n;
        if (*(int *)((char *)arg2 + 28)) {
            local_24b = (S_006840A0_m24 *)*(int *)((char *)*(int *)((char *)arg2 + 28) + 12);
            while (local_24b) {
                local_20c[0] = local_24b->f04;
                switch (*(s16 *)local_20c) {
                case 0:
                    break;
                case 1:
                    local_1Cc = *(s16 *)((char *)local_20c + 2);
                    local_18a = (S_006831C3_1C *)(*(int *)((char *)arg2 + 20) + local_1Cc * 28);
                    local_74h = func_0069E3B3(local_4i);
                    local_Ck = local_74h;
                    func_0069E324(local_4i);
                    local_78f = func_0069E3B3(local_4i);
                    local_10o = local_78f;
                    if (arg1->f08 > 0) {
                        local_6Ci = (S_006831C3_mCC *)(local_8i->f04 + local_1Cc * 12);
                    } else {
                        local_6Ci = (S_006831C3_mCC *)D_00DA4258;
                    }
                    local_68 = func_006831C3(local_1Cc, (S_005EF440_m4 *)(int)local_64d, local_6Ci, (int)local_8i, arg1, local_18a, arg2);
                    *(Block64 *)((char *)arg1->f20 + (local_1Cc + 1) * 64) = *(Block64 *)local_68;
                    break;
                case 2:
                    local_7Cm = func_0069E362(local_4i);
                }
                local_24b = local_24b->f00;
            }
        }
        local_80i = func_0069E362(local_4i);
    }
}

/* @draft 0x006842C2 ff7 func_006842C2 */
void func_006842C2(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    int local_4i;

    if (arg0 && (arg1 && !*(int *)((char *)arg0 + 24))) {
        *(int *)((char *)arg0 + 28) = (int)func_0065FA29(*(int *)((char *)arg0 + 4) * (*(int *)((char *)arg0 + 8) + 1), 64, "C:\\lib\\src\\polygon\\anm.cpp", 0x404);
        if (*(int *)((char *)arg0 + 28)) {
            for (local_4i = 0; local_4i < *(int *)((char *)arg0 + 4); local_4i++) {
                func_006840A0(local_4i, (S_006840A0_C *)arg0, arg1);
            }
            arg0->f18 = 1e-45f;
        }
    }
}

/* @draft 0x00684356 ff7 func_00684356 */
void func_00684356(S_00684356_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_14i;
    int local_10d;
    S_00684356_mC *local_Cf;
    int local_8f;
    S_00684356_m4 *local_4i;

    if (arg0) {
        local_4i = arg0->f14;
        for (local_8f = 0; local_8f < arg0->f10; local_8f++) {
            if (local_4i->f10 > 0 && (local_Cf = local_4i->f18) != 0) {
                for (local_10d = 0; local_10d < local_4i->f10; local_10d++) {
                    if (local_Cf->f04) {
                        local_14i = local_Cf->f04->f04;
                        func_0066083E(local_14i, arg1);
                    }
                    local_Cf++;
                }
            }
            local_4i++;
        }
    }
}

/* @draft 0x00684403 ff7 func_00684403 */
void func_00684403(int arg0, S_00684403_C *arg1)
{
    S_00428FFC_mC *local_14i;
    int local_10d;
    S_00684403_mC *local_Cf;
    int local_8f;
    S_00684403_m4 *local_4i;

    if (arg1) {
        local_4i = arg1->f14;
        for (local_8f = 0; local_8f < arg1->f10; local_8f++) {
            if (local_4i->f10 > 0 && (local_Cf = local_4i->f18) != 0) {
                for (local_10d = 0; local_10d < local_4i->f10; local_10d++) {
                    if (local_Cf->f04) {
                        local_14i = local_Cf->f04->f04;
                        func_0068CC89(arg0, local_14i);
                    }
                    local_Cf++;
                }
            }
            local_4i++;
        }
    }
}

/* @draft 0x006844B0 ff7 func_006844B0 */
void func_006844B0(int arg0, S_00428FFC_mC *arg1, int arg2)
{
    S_00428FFC_mC *local_14i;
    int local_10d;
    S_00428FFC_mC *local_Cf;
    int local_8f;
    S_00428FFC_mC *local_4i;

    if (arg1) {
        local_4i = (S_00428FFC_mC *)*(int *)((char *)arg1 + 20);
        for (local_8f = 0; local_8f < *(int *)((char *)arg1 + 16); local_8f++) {
            if (*(int *)((char *)local_4i + 16) > 0 && (local_Cf = (S_00428FFC_mC *)*(int *)((char *)local_4i + 24)) != 0) {
                for (local_10d = 0; local_10d < *(int *)((char *)local_4i + 16); local_10d++) {
                    if (*(int *)((char *)local_Cf + 4)) {
                        local_14i = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_Cf + 4) + 4);
                        func_0068CD7F(arg0, local_14i);
                    }
                    *(int *)&local_Cf += 8;
                }
            }
            *(int *)&local_4i += 28;
        }
    }
}

/* @draft 0x0068455D ff7 func_0068455D */
void func_0068455D(S_00428FFC_mC *arg0, int arg1)
{
    S_00428FFC_mC *local_14i;
    int local_10d;
    S_00428FFC_mC *local_Cf;
    int local_8f;
    S_00428FFC_mC *local_4i;

    if (arg0) {
        local_4i = (S_00428FFC_mC *)*(int *)((char *)arg0 + 20);
        for (local_8f = 0; local_8f < *(int *)((char *)arg0 + 16); local_8f++) {
            if (*(int *)((char *)local_4i + 16) > 0 && (local_Cf = (S_00428FFC_mC *)*(int *)((char *)local_4i + 24)) != 0) {
                for (local_10d = 0; local_10d < *(int *)((char *)local_4i + 16); local_10d++) {
                    if (*(int *)((char *)local_Cf + 4)) {
                        local_14i = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_Cf + 4) + 4);
                        func_0068CE59(local_14i);
                    }
                    *(int *)&local_Cf += 8;
                }
            }
            *(int *)&local_4i += 28;
        }
    }
}

/* @draft 0x00684603 ff7 func_00684603 */
void func_00684603(S_0042F358_m48 *arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_18;
    int local_14g;
    S_00428FFC_mC *local_10e;
    int local_Cg;
    S_00428FFC_mC *local_8g;
    S_0040AA70_m8 *local_4i;

    if (arg1) {
        local_4i = func_00675C8B();
        local_8g = (S_00428FFC_mC *)*(int *)((char *)arg1 + 20);
        for (local_Cg = 0; local_Cg < *(int *)((char *)arg1 + 16); local_Cg++) {
            if (*(int *)((char *)local_8g + 16) > 0 && (local_10e = (S_00428FFC_mC *)*(int *)((char *)local_8g + 24)) != 0) {
                for (local_14g = 0; local_14g < *(int *)((char *)local_8g + 16); local_14g++) {
                    if (*(int *)((char *)local_10e + 4)) {
                        local_18 = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_10e + 4) + 4);
                        func_0068BDEF(arg0, local_18);
                    }
                    *(int *)&local_10e += 8;
                }
            }
            *(int *)&local_8g += 28;
        }
    }
}

/* @draft 0x006846B8 ff7 func_006846B8 */
void func_006846B8(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_18;
    int local_14g;
    S_00428FFC_mC *local_10e;
    int local_Cg;
    S_00428FFC_mC *local_8g;
    S_0040AA70_m8 *local_4i;

    if (arg2) {
        local_4i = func_00675C8B();
        local_8g = (S_00428FFC_mC *)*(int *)((char *)arg2 + 20);
        for (local_Cg = 0; local_Cg < *(int *)((char *)arg2 + 16); local_Cg++) {
            if (*(int *)((char *)local_8g + 16) > 0 && (local_10e = (S_00428FFC_mC *)*(int *)((char *)local_8g + 24)) != 0) {
                for (local_14g = 0; local_14g < *(int *)((char *)local_8g + 16); local_14g++) {
                    if (*(int *)((char *)local_10e + 4)) {
                        local_18 = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_10e + 4) + 4);
                        ((int (*)(int, int))arg1)(arg0, (int)local_18);
                    }
                    *(int *)&local_10e += 8;
                }
            }
            *(int *)&local_8g += 28;
        }
    }
}

/* @draft 0x0068476B ff7 func_0068476B */
void func_0068476B(S_00428FFC_mC *arg0)
{
    int local_4i;

    local_4i = 0;
    func_006846B8(local_4i, (int)func_0068478F, arg0);
}

/* @draft 0x0068478F ff7 func_0068478F */
void func_0068478F(int arg0, S_00428FFC_mC *arg1)
{
    func_0068CE96(arg1);
}
