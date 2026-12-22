#include "game.h"

/* @draft 0x0064AB60 ff7 func_0064AB60 */
void func_0064AB60(S_0064AB60_m4 *arg0, S_0064AB60_C *arg1)
{
    S_0064AB60_m4 *local_4i;

    local_4i = arg0;
    *(int *)((char *)local_4i + local_4i->f00 * 12 + 12) = arg1->f30->f0C;
    *(int *)((char *)local_4i + local_4i->f00 * 12 + 16) = arg1->f30->f24;
    *(int *)((char *)local_4i + local_4i->f00 * 12 + 8) = 1;
    local_4i->f00++;
}

/* @draft 0x0064ABBE ff7 func_0064ABBE */
void func_0064ABBE(S_0064ABBE_m4 *arg0, int *arg1)
{
    S_0064ABBE_m4 *local_4i;

    local_4i = arg0;
    if (local_4i->f04) {
        D_00D76610 = 0;
        local_4i->f04 = 0;
    }
    if (local_4i[D_00D76610].f08) {
        *arg1 = 1;
    } else {
        *arg1 = 0;
    }
    D_00D76610++;
}

/* @draft 0x0064AC1E ff7 func_0064AC1E */
void func_0064AC1E(int arg0, int *arg1)
{
    *arg1 = 1;
}

/* @draft 0x0064AC2C ff7 func_0064AC2C */
void func_0064AC2C(int arg0, int *arg1)
{
    *arg1 = 0;
}

/* WHAT IT DOES: Lights the triangles of a field model with an even light and one point light.
 * HOW: For every triangle it takes the normal and the first corner through the model's matrix, makes the normal's
 *      length 1, multiplies the triangle's colour by the even light's colour, and adds the point light's part, which
 *      falls with the square of the distance. The result is stored with full opacity.
 * Entry: the light, the model. Exit: nothing; the triangles' colours are changed. */
/* @implements 0x0064AC3A ff7 func_0064AC3A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0064AC3A(S_0064AC3A_m20 *arg0, S_0064AC3A_C *arg1)
{
    float local_F0a;
    int local_ECd;
    int local_E8a;
    int local_E4b;
    int local_E0b[1];
    float local_DCe;
    float local_D8b;
    float local_D4o;
    int unused_D0k;
    float local_CCc;
    float local_C8o;
    float local_C4a;
    float local_C0;
    float local_BCd;
    float local_B8a;
    float local_B4n;
    float local_B0n;
    float local_ACa;
    int unused_A8i;
    int local_A4o;
    float local_A0o;
    float local_9Ch;
    float local_98b;
    float local_94b;
    int unused_90j;
    S_0069F135_m28 *local_8Ce;
    float local_88c;
    float local_84c;
    float local_80d;
    float local_7Cg;
    int local_78p;
    float local_74a;
    float local_70a;
    float local_6Ce;
    S_00428FFC_mC *local_68b;
    S_00428FFC_mC *local_64b;
    u8 *local_60b;
    float local_5Cb;
    S_0064F840_C *local_58o;
    float local_54o;
    int local_50;
    float local_4Cc;
    float local_48p;
    float local_44p;
    float local_40a;
    float local_3Ca;
    float local_38m;
    float local_34n;
    float local_30o;
    float local_2Cb;
    int unused_28h;
    s16 local_24o;
    S_0064AC3A_m20 *local_20;
    S_0040AA70_m8 *local_1Co;
    int local_18l;
    S_0068DC65_m8 *local_14;
    float local_10m;
    float local_Cl;
    float local_8i;
    int unused_4m;

    local_20 = arg0;
    local_24o = local_20->f06;
    local_18l = arg1->f40->f14;
    local_E4b = local_20->f00;
    local_4Cc = (float)local_E4b;
    local_E8a = local_20->f02;
    local_48p = (float)local_E8a;
    local_ECd = local_20->f04;
    local_44p = (float)local_ECd;
    func_0069A610(local_20->f08, (S_0069A610_C *)(int)&local_10m);
    func_0069A79F((S_0069A79F_8 *)(int)&local_10m);
    func_0069A610(local_20->f0C, (S_0069A610_C *)(int)&local_34n);
    func_0069A79F((S_0069A79F_8 *)(int)&local_34n);
    local_2Cb = 0.0f;
    local_30o = 1.0f;
    local_34n = 1.0f;
    func_0066C948(local_18l, (int)&local_4Cc, (int)&local_40a);
    if (arg1 && arg1->f00) {
        local_1Co = func_00675C8B();
        for (local_50 = 0; local_50 < arg1->f10; local_50++) {
            local_14 = func_0066FB56(local_50, (S_00428FFC_mC *)arg1, local_1Co);
            if (local_14) {
                local_58o = local_14->f18;
                if (local_58o) {
                    local_8Ce = local_14->f08;
                    for (local_A4o = local_14->f04; local_A4o > 0; local_A4o--) {
                        *(Block16 *)&local_84c = *(Block16 *)((char *)local_58o + 4);
                        func_0069A79F((S_0069A79F_8 *)(int)&local_84c);
                        local_ACa = local_7Cg * local_8i;
                        local_B0n = local_80d * local_Cl;
                        local_B4n = local_84c * local_10m;
                        local_94b = local_7Cg * local_2Cb;
                        local_98b = local_80d * local_30o;
                        local_9Ch = local_84c * local_34n;
                        local_68b = (S_00428FFC_mC *)*(int *)local_8Ce;
                        local_64b = (S_00428FFC_mC *)*(int *)((char *)local_8Ce + 4);
                        local_60b = (u8 *)*(int *)((char *)local_8Ce + 8);
                        func_0066C948(local_18l, (int)&local_68b, (int)&local_C4a);
                        func_0066C948(local_18l, local_58o->f00, (int)&local_74a);
                        local_CCc = 1.0f / (local_F0a = pow(local_74a * local_74a + local_70a * local_70a + local_6Ce * local_6Ce, 0.5));
                        local_74a *= local_CCc;
                        local_70a *= local_CCc;
                        local_6Ce *= local_CCc;
                        local_B8a = local_C4a - local_40a;
                        local_C8o = local_C0 - local_3Ca;
                        local_54o = local_BCd - local_38m;
                        local_5Cb = local_B8a * local_B8a + local_C8o * local_C8o + local_54o * local_54o;
                        local_A0o = 1.0f / local_5Cb;
                        local_88c = local_B8a * local_74a + local_C8o * local_70a + local_54o * local_6Ce;
                        local_D4o = local_ACa * local_7Cg + local_A0o * local_94b * local_7Cg * local_88c;
                        local_D8b = local_B0n * local_80d + local_A0o * local_98b * local_80d * local_88c;
                        local_DCe = local_B4n * local_84c + local_A0o * local_9Ch * local_84c * local_88c;
                        func_0069A6B2((S_0069A6B2_8 *)(int)local_E0b, (S_0069A6B2_C *)(int)&local_DCe);
                        *(u8 *)((char *)local_E0b + 3) = 255;
                        local_8Ce->f10 = (S_00428FFC_mC *)local_E0b[0];
                        local_8Ce++;
                        local_58o++;
                    }
                    func_0066FB04(local_50, (S_00428FFC_mC *)arg1, local_1Co);
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0064B033 ff7 func_0064B033 */
void func_0064B033(S_0068D051_C *arg0, S_00428FFC_mC *arg1)
{
    S_0068D051_C *local_4i;

    local_4i = arg0;
    func_0068D051(arg1, local_4i);
}

/* @draft 0x0064B051 ff7 func_0064B051 */
void func_0064B051(int arg0, S_0064B051_C *arg1)
{
    S_00428FFC_mC *local_14i;
    int local_10d;
    S_0064B051_mC *local_Cf;
    int local_8f;
    S_0064B051_m4 *local_4i;

    if (arg1) {
        local_4i = arg1->f14;
        for (local_8f = 0; local_8f < arg1->f10; local_8f++) {
            if (local_4i->f10 > 0 && (local_Cf = local_4i->f18) != 0) {
                for (local_10d = 0; local_10d < local_4i->f10; local_10d++) {
                    if (local_Cf->f04) {
                        local_14i = local_Cf->f04->f04;
                        func_0064B0FE(arg0, local_14i);
                    }
                    local_Cf++;
                }
            }
            local_4i++;
        }
    }
}

/* @draft 0x0064B0FE ff7 func_0064B0FE */
void func_0064B0FE(int arg0, S_00428FFC_mC *arg1)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    int local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    if (arg1) {
        local_4i = func_00675C8B();
        for (local_Cf = 0; local_Cf < *(int *)((char *)arg1 + 16); local_Cf++) {
            local_8f = func_0066FB56(local_Cf, arg1, local_4i);
            if (local_8f) {
                local_10d = local_8f->f08;
                for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                    func_0064B1B1(arg0, (int)local_10d + 16);
                    local_10d++;
                }
                func_0066FB04(local_Cf, arg1, local_4i);
            }
        }
    }
}

/* WHAT IT DOES: Adds one colour to another.
 * HOW: The bytes 2, 1 and 0 are added one by one and stop at 255. Byte 3 is not touched. It is hand-written assembly in
 *      the original, which tests the carry of each addition.
 * Entry: address of the colour to add, address of the colour that is changed. Exit: nothing. */
/* @draft 0x0064B1B1 ff7 func_0064B1B1 */
void func_0064B1B1(int arg0, int arg1)
{
    u8 *add;
    u8 *colour;
    int k;
    int sum;

    add = (u8 *)arg0;
    colour = (u8 *)arg1;
    for (k = 2; k >= 0; k--) {
        sum = colour[k] + add[k];
        if (sum > 255) {
            sum = 255;
        }
        colour[k] = sum;
    }
}

/* @draft 0x0064B1E9 ff7 func_0064B1E9 */
void func_0064B1E9(s16 arg0, s16 arg1, s16 arg2, S_0064B1E9_14 *arg3)
{
    S_00428FFC_mC *local_14i;
    int local_10d;
    S_0064B1E9_mC *local_Cf;
    int local_8f;
    S_0064B1E9_m4 *local_4i;

    if (arg3) {
        local_4i = arg3->f14;
        for (local_8f = 0; local_8f < arg3->f10; local_8f++) {
            if (local_4i->f10 > 0 && (local_Cf = local_4i->f18) != 0) {
                for (local_10d = 0; local_10d < local_4i->f10; local_10d++) {
                    if (local_Cf->f04) {
                        local_14i = local_Cf->f04->f04;
                        func_0064B2A1(arg0, arg1, arg2, local_14i);
                    }
                    local_Cf++;
                }
            }
            local_4i++;
        }
    }
}

/* @draft 0x0064B2A1 ff7 func_0064B2A1 */
void func_0064B2A1(s16 arg0, s16 arg1, s16 arg2, S_00428FFC_mC *arg3)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    int local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    if (arg3) {
        local_4i = func_00675C8B();
        for (local_Cf = 0; local_Cf < *(int *)((char *)arg3 + 16); local_Cf++) {
            local_8f = func_0066FB56(local_Cf, arg3, local_4i);
            if (local_8f) {
                local_10d = local_8f->f08;
                for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                    func_0064B363(arg0, arg1, arg2, (S_0064B363_14 *)((int)local_10d + 16));
                    local_10d++;
                }
                func_0066FB04(local_Cf, arg3, local_4i);
            }
        }
    }
}

/* @draft 0x0064B363 ff7 func_0064B363 */
void func_0064B363(s16 arg0, s16 arg1, s16 arg2, S_0064B363_14 *arg3)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    local_Cb = arg3->f02 + arg0;
    local_8 = arg3->f01 + arg1;
    local_4i = arg3->f00 + arg2;
    if (local_Cb < 0) {
        arg3->f02 = 0;
    } else if (local_Cb > 255) {
        arg3->f02 = 255;
    } else {
        arg3->f02 = local_Cb;
    }
    if (local_8 < 0) {
        arg3->f01 = 0;
    } else if (local_8 > 255) {
        arg3->f01 = 255;
    } else {
        arg3->f01 = local_8;
    }
    if (local_4i < 0) {
        arg3->f00 = 0;
    } else if (local_4i > 255) {
        arg3->f00 = 255;
    } else {
        arg3->f00 = local_4i;
    }
}

/* @draft 0x0064B42C ff7 func_0064B42C */
void func_0064B42C(S_00428FFC_mC *arg0, int arg1)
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
                        func_0064B4D2(local_14i);
                    }
                    *(int *)&local_Cf += 8;
                }
            }
            *(int *)&local_4i += 28;
        }
    }
}

/* @draft 0x0064B4D2 ff7 func_0064B4D2 */
void func_0064B4D2(S_00428FFC_mC *arg0)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    int local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    if (arg0) {
        local_4i = func_00675C8B();
        for (local_Cf = 0; local_Cf < *(int *)((char *)arg0 + 16); local_Cf++) {
            local_8f = func_0066FB56(local_Cf, arg0, local_4i);
            if (local_8f) {
                local_10d = local_8f->f08;
                for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                    local_10d->f10 = (S_00428FFC_mC *)((u32)((int)local_10d->f10 * 256) >> 8 | ~0x3fffffff);
                    local_10d++;
                }
                func_0066FB04(local_Cf, arg0, local_4i);
            }
        }
    }
}

/* @draft 0x0064B589 ff7 func_0064B589 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0064B589(S_0063922B_m4 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, int arg5)
{
    int local_C8a;
    S_00428FFC_mC *local_C4b;
    int local_C0c;
    S_00428FFC_mC *local_BCf;
    int local_B8p;
    S_00428FFC_mC *local_B4p;
    int local_B0a;
    int local_ACd;
    int local_A8n;
    S_00428FFC_mC *local_A4n;
    float local_A0o;
    S_0069F135_m28 *local_9Ch;
    float local_98e;
    int local_94b[16];
    int local_54c;
    int local_50d;
    S_0040AA70_m8 *local_4Cg;
    S_0064F840_C *local_48a;
    S_0068DC65_m8 *local_44a;
    int local_40c;
    S_00428FFC_mC *local_3Cf;
    float local_38;
    float local_34p;
    int local_30p;
    int local_2Cd;
    int local_28a;
    int local_24n;
    float local_20n;
    float local_1C;
    int local_18o;
    float local_14;
    float local_10l;
    int local_Cl;
    float local_8i;
    int local_4i;

    local_A4n = arg0->fB4;
    local_4Cg = func_00675C8B();
    local_54c = 0;
    local_50d = 0;
    local_30p = arg1 * 16;
    local_ACd = arg2 * 16;
    local_40c = arg3 * 16;
    if (D_00CF1158) {
        memcpy((char *)(int)&local_2Cd, (char *)((D_00CF1158 - 1) * 32 + (int)D_008FF228), 32);
    }
    if (local_A4n) {
        local_B4p = (S_00428FFC_mC *)*(int *)((char *)local_A4n + 20);
        for (local_B8p = 0; local_B8p < *(int *)((char *)local_A4n + 16); local_B8p++) {
            if (*(int *)((char *)local_B4p + 16) > 0 && (local_BCf = (S_00428FFC_mC *)*(int *)((char *)local_B4p + 24)) != 0) {
                for (local_C0c = 0; local_C0c < *(int *)((char *)local_B4p + 16); local_C0c++) {
                    if (*(int *)((char *)local_BCf + 4) && (local_C4b = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_BCf + 4) + 4)) != 0) {
                        for (local_B0a = 0; local_B0a < *(int *)((char *)local_C4b + 16); local_B0a++) {
                            local_44a = func_0066FB56(local_B0a, local_C4b, local_4Cg);
                            if (local_44a) {
                                local_C8a = *(int *)((char *)local_C4b->f40 + 20);
                                local_9Ch = local_44a->f08;
                                local_48a = local_44a->f18;
                                for (local_A8n = 0; local_A8n < local_44a->f04; local_A8n++) {
                                    local_9Ch->f10 = local_48a->f14;
                                    if (D_00CF1158) {
                                        switch ((u32)D_00CF1158) {
                                        case 1:
                                            local_3Cf = (S_00428FFC_mC *)*(int *)local_9Ch;
                                            local_38 = local_9Ch->f04;
                                            local_34p = local_9Ch->f08 / 4.0f;
                                            func_0066C3F4(local_C8a, (int)D_00CF0F48, (int)local_94b);
                                            func_0066C948((int)local_94b, (int)&local_3Cf, (int)&local_Cl);
                                            if (arg5 & 4) {
                                                local_98e = local_8i;
                                            } else {
                                                *(int *)&local_98e = local_4i;
                                            }
                                            if (!local_54c) {
                                                local_54c = 1;
                                                if ((float)local_2Cd > local_98e) {
                                                    D_008FF224 = local_20n;
                                                } else {
                                                    D_008FF224 = (local_98e - (float)local_2Cd) * local_1C + local_20n;
                                                }
                                            }
                                            if ((float)local_28a > local_98e) {
                                                *(int *)&local_A0o = local_18o;
                                            } else {
                                                local_A0o = (local_98e - (float)local_28a) * local_10l + D_008FF224;
                                            }
                                            local_A0o = (float)local_24n * local_A0o / (float)abs(arg4) + (float)(arg4 + local_24n) * local_14;
                                            break;
                                        case 2:
                                            local_3Cf = (S_00428FFC_mC *)*(int *)local_9Ch;
                                            local_38 = local_9Ch->f04;
                                            local_34p = local_9Ch->f08 / 4.0f;
                                            func_0066C3F4(local_C8a, (int)D_00CF0F48, (int)local_94b);
                                            func_0066C948((int)local_94b, (int)&local_3Cf, (int)&local_Cl);
                                            if (arg5 & 4) {
                                                local_98e = local_8i;
                                            } else {
                                                *(int *)&local_98e = local_4i;
                                            }
                                            if (!local_54c) {
                                                local_54c = 1;
                                                if (local_98e < 140.0f) {
                                                    local_18o = 0x3fea233a;
                                                    *(int *)&local_A0o = local_18o;
                                                } else {
                                                    local_A0o = (local_98e - 140.0f) * 0.0122589f + 1.8292f;
                                                }
                                                D_00D7660C = local_A0o;
                                            }
                                            local_A0o = D_00D7660C - 0.2786f;
                                            break;
                                        case 3:
                                            local_3Cf = (S_00428FFC_mC *)*(int *)local_9Ch;
                                            local_38 = local_9Ch->f04;
                                            local_34p = local_9Ch->f08 / 4.0f;
                                            func_0066C3F4(local_C8a, (int)D_00CF0F48, (int)local_94b);
                                            func_0066C948((int)local_94b, (int)&local_3Cf, (int)&local_Cl);
                                            if (arg5 & 4) {
                                                local_98e = local_8i;
                                            } else {
                                                *(int *)&local_98e = local_4i;
                                            }
                                            if (!local_54c) {
                                                local_54c = 1;
                                                if (local_98e > -165.0f) {
                                                    D_008FF224 = 70.0f;
                                                } else {
                                                    D_008FF224 = (local_98e + 286.0f) * 0.84f + -60.0f;
                                                }
                                            }
                                            local_A0o = D_008FF224 * 0.11f + -32.0f;
                                            local_A0o = 7.0f * local_A0o / (float)abs(arg4);
                                            break;
                                        case 4:
                                            local_3Cf = (S_00428FFC_mC *)*(int *)local_9Ch;
                                            local_38 = local_9Ch->f04;
                                            local_34p = local_9Ch->f08 / 4.0f;
                                            func_0066C3F4(local_C8a, (int)D_00CF0F48, (int)local_94b);
                                            func_0066C948((int)local_94b, (int)&local_3Cf, (int)&local_Cl);
                                            if (arg5 & 4) {
                                                local_98e = local_8i;
                                            } else {
                                                *(int *)&local_98e = local_4i;
                                            }
                                            if (!local_54c) {
                                                local_54c = 1;
                                                if (local_8i > -1350.0f) {
                                                    local_50d = 1;
                                                }
                                                if (local_98e < 0.0f) {
                                                    if (local_98e <= -229.0f) {
                                                        D_008FF224 = 33.0f;
                                                    } else {
                                                        D_008FF224 = (local_98e + 229.0f) * -1.121f + 33.0f;
                                                    }
                                                } else {
                                                    D_008FF224 = local_98e * -1.11f;
                                                }
                                            }
                                            local_A0o = 200.0f + D_008FF224;
                                            if (arg4 != 1 && !local_50d) {
                                                local_A0o = 1000.0f;
                                            }
                                            break;
                                        case 5:
                                            local_3Cf = (S_00428FFC_mC *)*(int *)local_9Ch;
                                            local_38 = local_9Ch->f04;
                                            local_34p = local_9Ch->f08 / 4.0f;
                                            func_0066C3F4(local_C8a, (int)D_00CF0F48, (int)local_94b);
                                            func_0066C948((int)local_94b, (int)&local_3Cf, (int)&local_Cl);
                                            if (arg5 & 4) {
                                                local_98e = local_8i;
                                            } else {
                                                *(int *)&local_98e = local_4i;
                                            }
                                            local_A0o = 9.55f;
                                            local_A0o = 16.0f * local_A0o / (float)abs(arg4);
                                            break;
                                        case 6:
                                            local_3Cf = (S_00428FFC_mC *)*(int *)local_9Ch;
                                            local_38 = local_9Ch->f04 / 4.0f;
                                            local_34p = local_9Ch->f08 / 4.0f;
                                            func_0066C3F4(local_C8a, (int)D_00CF0F48, (int)local_94b);
                                            func_0066C948((int)local_94b, (int)&local_3Cf, (int)&local_Cl);
                                            *(int *)&local_98e = local_4i;
                                            local_A0o = -543.0f;
                                            arg4 = 1;
                                            arg3 += 30;
                                        }
                                        if (-local_98e < (float)arg4 * local_A0o && !local_50d) {
                                            func_0064F4F0(arg1 << 16, arg2 * 256, arg3, (int *)((int)local_48a + 20), (int *)((int)local_9Ch + 16));
                                        }
                                    }
                                    local_9Ch++;
                                    local_48a++;
                                }
                                func_0066FB04(local_B0a, local_C4b, local_4Cg);
                            }
                        }
                    }
                    *(int *)&local_BCf += 8;
                }
            }
            *(int *)&local_B4p += 28;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0064BE34 ff7 func_0064BE34 */
void func_0064BE34(S_0064BE52_C *arg0, S_00428FFC_mC *arg1)
{
    S_0064BE52_C *local_4i;

    local_4i = arg0;
    func_0064BE52(arg1, local_4i);
}

/* @draft 0x0064BE52 ff7 func_0064BE52 */
void func_0064BE52(S_00428FFC_mC *arg0, S_0064BE52_C *arg1)
{
    int local_7Cl[4];
    int local_6C[4];
    int local_5Cj;
    S_0069F135_m28 *local_58h;
    S_0064F840_C *local_54e;
    int local_50f;
    S_0069F135_m28 *local_4Ci;
    S_0064F840_C *local_48c;
    int local_44d[4];
    int local_34b[4];
    int local_24c;
    S_0069F135_m28 *local_20p;
    S_0064F840_C *local_1Cc;
    int local_18a;
    int local_14n;
    S_0069F135_m28 *local_10o;
    int local_Ck;
    S_0068DC65_m8 *local_8i;
    S_0040AA70_m8 *local_4i;

    if (arg0 && arg1) {
        local_4i = func_00675C8B();
        local_18a = arg1->f00 & 3;
        switch (local_18a) {
        case 0:
            break;
        case 1:
            for (local_14n = 0; local_14n < *(int *)((char *)arg0 + 16); local_14n++) {
                local_8i = func_0066FB56(local_14n, arg0, local_4i);
                if (local_8i) {
                    local_1Cc = local_8i->f18;
                    if (local_1Cc && (local_20p = local_8i->f08, (int)local_20p->f10 == (int)local_1Cc->f14)) {
                        if (arg1->f00 & 8) {
                            if (arg1->f00 & 4) {
                                func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_34b);
                                func_0069A79F((S_0069A79F_8 *)(int)local_34b);
                                for (local_24c = local_8i->f04; local_24c > 0; local_24c--) {
                                    func_0068C5A5(arg1->f5A8, (int)local_34b, (int)arg1 + 248, local_1Cc->f00, (int)local_1Cc + 4, (int)local_1Cc + 20, (int)local_20p + 16);
                                    local_20p++;
                                    local_1Cc++;
                                }
                            } else {
                                for (local_24c = local_8i->f04; local_24c > 0; local_24c--) {
                                    func_0068C45A((int)arg1 + 248, local_1Cc->f00, (int)local_1Cc + 4, (int)local_1Cc + 20, (int)local_20p + 16);
                                    local_20p++;
                                    local_1Cc++;
                                }
                            }
                        } else if (arg1->f00 & 4) {
                            func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_44d);
                            func_0069A79F((S_0069A79F_8 *)(int)local_44d);
                            for (local_24c = local_8i->f04; local_24c > 0; local_24c--) {
                                func_0068C33C(arg1->f5A8, (int)local_44d, (int)arg1 + 248, local_1Cc->f00, (int)local_1Cc + 4, (int)local_1Cc + 20, (int)local_20p + 16);
                                local_20p++;
                                local_1Cc++;
                            }
                        } else {
                            for (local_24c = local_8i->f04; local_24c > 0; local_24c--) {
                                func_0068C235((int)arg1 + 248, local_1Cc->f00, (int)local_1Cc + 4, (int)local_1Cc + 20, (int)local_20p + 16);
                                local_20p++;
                                local_1Cc++;
                            }
                        }
                    }
                    func_0066FB04(local_14n, arg0, local_4i);
                }
            }
            break;
        case 2:
            func_0068CFA4((int)arg1);
            local_Ck = D_008FF210[arg1->f17C];
            for (local_14n = 0; local_14n < *(int *)((char *)arg0 + 16); local_14n++) {
                local_8i = func_0066FB56(local_14n, arg0, local_4i);
                if (local_8i) {
                    local_48c = local_8i->f18;
                    if (local_48c) {
                        local_4Ci = local_8i->f08;
                        for (local_50f = local_8i->f04; local_50f > 0; local_50f--) {
                            local_10o = local_4Ci;
                            ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                            local_4Ci++;
                            local_48c++;
                        }
                    }
                    func_0066FB04(local_14n, arg0, local_4i);
                }
            }
            break;
        case 3:
            func_0068CFA4((int)arg1);
            local_Ck = D_008FF210[arg1->f17C];
            for (local_14n = 0; local_14n < *(int *)((char *)arg0 + 16); local_14n++) {
                local_8i = func_0066FB56(local_14n, arg0, local_4i);
                if (local_8i) {
                    local_54e = local_8i->f18;
                    if (local_54e && (local_58h = local_8i->f08, (int)local_58h->f10 == (int)local_54e->f14)) {
                        if (arg1->f00 & 8) {
                            if (arg1->f00 & 4) {
                                func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_6C);
                                func_0069A79F((S_0069A79F_8 *)(int)local_6C);
                                for (local_5Cj = local_8i->f04; local_5Cj > 0; local_5Cj--) {
                                    func_0068C5A5(arg1->f5A8, (int)local_6C, (int)arg1 + 248, local_54e->f00, (int)local_54e + 4, (int)local_54e + 20, (int)local_58h + 16);
                                    local_10o = local_58h;
                                    ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                                    local_58h++;
                                    local_54e++;
                                }
                            } else {
                                for (local_5Cj = local_8i->f04; local_5Cj > 0; local_5Cj--) {
                                    func_0068C45A((int)arg1 + 248, local_54e->f00, (int)local_54e + 4, (int)local_54e + 20, (int)local_58h + 16);
                                    local_10o = local_58h;
                                    ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                                    local_58h++;
                                    local_54e++;
                                }
                            }
                        } else if (arg1->f00 & 4) {
                            func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_7Cl);
                            func_0069A79F((S_0069A79F_8 *)(int)local_7Cl);
                            for (local_5Cj = local_8i->f04; local_5Cj > 0; local_5Cj--) {
                                func_0068C33C(arg1->f5A8, (int)local_7Cl, (int)arg1 + 248, local_54e->f00, (int)local_54e + 4, (int)local_54e + 20, (int)local_58h + 16);
                                local_10o = local_58h;
                                ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                                local_58h++;
                                local_54e++;
                            }
                        } else {
                            for (local_5Cj = local_8i->f04; local_5Cj > 0; local_5Cj--) {
                                func_0068C235((int)arg1 + 248, local_54e->f00, (int)local_54e + 4, (int)local_54e + 20, (int)local_58h + 16);
                                local_10o = local_58h;
                                ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                                local_58h++;
                                local_54e++;
                            }
                        }
                    }
                    func_0066FB04(local_14n, arg0, local_4i);
                }
            }
        }
    }
}

/* @draft 0x0064C517 ff7 func_0064C517 */
void func_0064C517(S_0064C535_C *arg0, S_00428FFC_mC *arg1)
{
    S_0064C535_C *local_4i;

    local_4i = arg0;
    func_0064C535(arg1, local_4i);
}

/* @draft 0x0064C535 ff7 func_0064C535 */
void func_0064C535(S_00428FFC_mC *arg0, S_0064C535_C *arg1)
{
    S_00428FFC_mC *local_11Ca;
    int local_118m[4];
    S_00428FFC_mC *local_108o;
    int local_104o[4];
    int local_F4o[4];
    S_00428FFC_mC *local_E4o;
    int local_E0p[4];
    S_00428FFC_mC *local_D0a;
    int local_CCa[4];
    int local_BCa[4];
    int local_ACb;
    S_0069F135_m28 *local_A8o;
    S_0064F840_C *local_A4o;
    int local_A0l;
    S_0069F135_m28 *local_9Ce;
    S_0064F840_C *local_98c;
    S_00428FFC_mC *local_94c;
    int local_90p[4];
    S_00428FFC_mC *local_80a;
    int local_7Ce[4];
    int local_6Ce[4];
    S_00428FFC_mC *local_5Cb;
    int local_58o[4];
    S_00428FFC_mC *local_48o;
    int local_44p[4];
    int local_34a[4];
    int local_24n;
    S_0069F135_m28 *local_20n;
    S_0064F840_C *local_1C;
    int local_18o;
    int local_14;
    S_0069F135_m28 *local_10l;
    int local_Cl;
    S_0068DC65_m8 *local_8i;
    S_0040AA70_m8 *local_4i;

    if (arg0 && arg1) {
        local_4i = func_00675C8B();
        local_18o = arg1->f00 & 3;
        switch (local_18o) {
        case 0:
            break;
        case 1:
            for (local_14 = 0; local_14 < *(int *)((char *)arg0 + 16); local_14++) {
                local_8i = func_0066FB56(local_14, arg0, local_4i);
                if (local_8i) {
                    local_1C = local_8i->f18;
                    if (local_1C) {
                        local_20n = local_8i->f08;
                        if (arg1->f00 & 8) {
                            if (arg1->f00 & 4) {
                                func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_34a);
                                func_0069A79F((S_0069A79F_8 *)(int)local_34a);
                                for (local_24n = local_8i->f04; local_24n > 0; local_24n--) {
                                    local_48o = local_20n->f10;
                                    func_0069A610((int)local_48o, (S_0069A610_C *)(int)local_44p);
                                    func_0068C5A5(arg1->f5A8, (int)local_34a, (int)arg1 + 248, local_1C->f00, (int)local_44p, (int)&local_48o, (int)local_20n + 16);
                                    local_20n++;
                                    local_1C++;
                                }
                            } else {
                                for (local_24n = local_8i->f04; local_24n > 0; local_24n--) {
                                    local_5Cb = local_20n->f10;
                                    func_0069A610((int)local_5Cb, (S_0069A610_C *)(int)local_58o);
                                    func_0068C45A((int)arg1 + 248, local_1C->f00, (int)local_58o, (int)&local_5Cb, (int)local_20n + 16);
                                    local_20n++;
                                    local_1C++;
                                }
                            }
                        } else if (arg1->f00 & 4) {
                            func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_6Ce);
                            func_0069A79F((S_0069A79F_8 *)(int)local_6Ce);
                            for (local_24n = local_8i->f04; local_24n > 0; local_24n--) {
                                local_80a = local_20n->f10;
                                func_0069A610((int)local_80a, (S_0069A610_C *)(int)local_7Ce);
                                func_0068C33C(arg1->f5A8, (int)local_6Ce, (int)arg1 + 248, local_1C->f00, (int)local_7Ce, (int)&local_80a, (int)local_20n + 16);
                                local_20n++;
                                local_1C++;
                            }
                        } else {
                            for (local_24n = local_8i->f04; local_24n > 0; local_24n--) {
                                local_94c = local_20n->f10;
                                func_0069A610((int)local_94c, (S_0069A610_C *)(int)local_90p);
                                func_0068C235((int)arg1 + 248, local_1C->f00, (int)local_90p, (int)&local_94c, (int)local_20n + 16);
                                local_20n++;
                                local_1C++;
                            }
                        }
                    }
                    func_0066FB04(local_14, arg0, local_4i);
                }
            }
            break;
        case 2:
            func_0068CFA4((int)arg1);
            local_Cl = D_008FF210[arg1->f17C];
            for (local_14 = 0; local_14 < *(int *)((char *)arg0 + 16); local_14++) {
                local_8i = func_0066FB56(local_14, arg0, local_4i);
                if (local_8i) {
                    local_98c = local_8i->f18;
                    if (local_98c) {
                        local_9Ce = local_8i->f08;
                        for (local_A0l = local_8i->f04; local_A0l > 0; local_A0l--) {
                            local_10l = local_9Ce;
                            ((int (*)(int, int))local_Cl)((int)local_10l, (int)arg1);
                            local_9Ce++;
                            local_98c++;
                        }
                    }
                    func_0066FB04(local_14, arg0, local_4i);
                }
            }
            break;
        case 3:
            func_0068CFA4((int)arg1);
            local_Cl = D_008FF210[arg1->f17C];
            for (local_14 = 0; local_14 < *(int *)((char *)arg0 + 16); local_14++) {
                local_8i = func_0066FB56(local_14, arg0, local_4i);
                if (local_8i) {
                    local_A4o = local_8i->f18;
                    if (local_A4o) {
                        local_A8o = local_8i->f08;
                        if (arg1->f00 & 8) {
                            if (arg1->f00 & 4) {
                                func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_BCa);
                                func_0069A79F((S_0069A79F_8 *)(int)local_BCa);
                                for (local_ACb = local_8i->f04; local_ACb > 0; local_ACb--) {
                                    local_D0a = local_A8o->f10;
                                    func_0069A610((int)local_D0a, (S_0069A610_C *)(int)local_CCa);
                                    func_0068C5A5(arg1->f5A8, (int)local_BCa, (int)arg1 + 248, local_A4o->f00, (int)local_CCa, (int)&local_D0a, (int)local_A8o + 16);
                                    local_10l = local_A8o;
                                    ((int (*)(int, int))local_Cl)((int)local_10l, (int)arg1);
                                    local_A8o++;
                                    local_A4o++;
                                }
                            } else {
                                for (local_ACb = local_8i->f04; local_ACb > 0; local_ACb--) {
                                    local_E4o = local_A8o->f10;
                                    func_0069A610((int)local_E4o, (S_0069A610_C *)(int)local_E0p);
                                    func_0068C45A((int)arg1 + 248, local_A4o->f00, (int)local_E0p, (int)&local_E4o, (int)local_A8o + 16);
                                    local_10l = local_A8o;
                                    ((int (*)(int, int))local_Cl)((int)local_10l, (int)arg1);
                                    local_A8o++;
                                    local_A4o++;
                                }
                            }
                        } else if (arg1->f00 & 4) {
                            func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_F4o);
                            func_0069A79F((S_0069A79F_8 *)(int)local_F4o);
                            for (local_ACb = local_8i->f04; local_ACb > 0; local_ACb--) {
                                local_108o = local_A8o->f10;
                                func_0069A610((int)local_108o, (S_0069A610_C *)(int)local_104o);
                                func_0068C33C(arg1->f5A8, (int)local_F4o, (int)arg1 + 248, local_A4o->f00, (int)local_104o, (int)&local_108o, (int)local_A8o + 16);
                                local_10l = local_A8o;
                                ((int (*)(int, int))local_Cl)((int)local_10l, (int)arg1);
                                local_A8o++;
                                local_A4o++;
                            }
                        } else {
                            for (local_ACb = local_8i->f04; local_ACb > 0; local_ACb--) {
                                local_11Ca = local_A8o->f10;
                                func_0069A610((int)local_11Ca, (S_0069A610_C *)(int)local_118m);
                                func_0068C235((int)arg1 + 248, local_A4o->f00, (int)local_118m, (int)&local_11Ca, (int)local_A8o + 16);
                                local_10l = local_A8o;
                                ((int (*)(int, int))local_Cl)((int)local_10l, (int)arg1);
                                local_A8o++;
                                local_A4o++;
                            }
                        }
                    }
                    func_0066FB04(local_14, arg0, local_4i);
                }
            }
        }
    }
}

/* @draft 0x0064CDB6 ff7 func_0064CDB6 */
int func_0064CDB6(S_0064CDB6_8 *arg0, S_0063E1EB_m184 *arg1)
{
    int local_78i[9];
    int local_54h;
    int unused_50p[7];
    int local_34e;
    int local_30c;
    int local_2Cd;
    int unused_28h[9];
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00673C7E((S_00673C7E_8 *)(int)local_78i);
    local_54h = (int)D_008FF268;
    if (D_008FBAD8) {
        local_34e = 1;
        local_30c = 1;
        local_2Cd = 0;
    }
    arg1->f180 = 0;
    arg1->f184 = 0;
    arg1->f188 = 0;
    arg1->f18C = 0;
    if (arg0->f00) {
        if (arg0->f04) {
            arg1->f180 = func_0066FE56(0, 0, arg0->f04, (S_00673C7E_8 *)(int)local_78i, local_4i);
        } else {
            arg1->f180 = 0;
        }
        if (arg1->f180 || !arg0->f04) {
            if (arg0->f08) {
                arg1->f184 = func_0066FE56(0, 0, arg0->f08, (S_00673C7E_8 *)(int)local_78i, local_4i);
            } else {
                arg1->f184 = 0;
            }
            if (arg1->f184 || !arg0->f08) {
                if (arg0->f0C) {
                    arg1->f188 = func_0066FE56(0, 0, arg0->f0C, (S_00673C7E_8 *)(int)local_78i, local_4i);
                } else {
                    arg1->f188 = 0;
                }
                if (arg1->f188 || !arg0->f0C) {
                    if (arg0->f10) {
                        arg1->f18C = func_0066FE56(0, 0, arg0->f10, (S_00673C7E_8 *)(int)local_78i, local_4i);
                    } else {
                        arg1->f18C = 0;
                    }
                    if (arg1->f18C || !arg0->f10) {
                        return 1;
                    }
                    func_0066FE43(arg1->f188);
                }
                func_0066FE43(arg1->f184);
            }
            func_0066FE43(arg1->f180);
        }
    }
    return 0;
}

/* @draft 0x0064CFC6 ff7 func_0064CFC6 */
void func_0064CFC6(S_0064CFC6_8 *arg0)
{
    if (arg0->f180) {
        func_0066FE43(arg0->f180);
        arg0->f180 = 0;
    }
    if (arg0->f184) {
        func_0066FE43(arg0->f184);
        arg0->f184 = 0;
    }
    if (arg0->f188) {
        func_0066FE43(arg0->f188);
        arg0->f188 = 0;
    }
    if (arg0->f18C) {
        func_0066FE43(arg0->f18C);
        arg0->f18C = 0;
    }
    func_0064D083(arg0);
}

/* @draft 0x0064D083 ff7 func_0064D083 */
void func_0064D083(S_0064CFC6_8 *arg0)
{
    int local_14i;
    S_0064D083_m10 *local_10d;
    S_00649620_m14 *local_Cf;
    S_0064D083_m8 *local_8f;
    S_0064D083_m4 *local_4i;

    local_4i = arg0->f178;
    if (local_4i) {
        local_8f = local_4i->fB4;
        if (local_8f) {
            local_14i = 0;
            local_10d = local_4i->fB4->f14;
            while (local_14i < local_8f->f10 && _strcmpi(local_10d->f00, (int)"head")) {
                local_14i++;
                local_10d++;
            }
            if (local_14i == local_8f->f10) {
                return;
            }
            local_Cf = local_10d->f18->f04->f04;
            func_0069E076(local_Cf);
            local_Cf->f38 = 0;
        }
    }
}
