#include "game.h"

/* @draft 0x00644730 ff7 func_00644730 */
void func_00644730(S_0040AA70_m8 *arg0, S_00673C7E_8 *arg1)
{
    int local_8a;
    int local_4i;

    for (local_8a = 0; local_8a < 64; local_8a++) {
        D_00CB2578[local_8a].f16 = 0;
        D_00CB2578[local_8a].f12 = local_8a * 4;
        D_00CB2578[local_8a].f10 = local_8a % 8;
    }
    D_00CF15A4 = 1;
    D_00CF1594 = 32;
    D_00CF1595 = 32;
    D_00CF1596 = 32;
    D_00CF15A8 = 0;
    local_4i = 0;
    func_00673D06(local_4i, arg1);
    D_00CF1590 = func_00670A6F(1, 8, arg1, 0, arg0->f910);
}

/* @draft 0x006447F3 ff7 func_006447F3 */
void func_006447F3(void)
{
    if (D_00CF1590) {
        func_00670996(D_00CF1590);
        D_00CF1590 = 0;
    }
}

/* @draft 0x00644819 ff7 func_00644819 */
void func_00644819(S_00644819_8 *arg0)
{
    S_00644819_m10 *local_10i;
    S_00644819_mC *local_Cd;
    S_00644819_m8 *local_8e;
    S_00644819_m4 *local_4i;

    if (func_0066DC3B(1, arg0->f00)) {
        local_4i = (S_00644819_m4 *)arg0->f00->f70;
        local_4i->f00 = (float)(arg0->f0A * D_00CF08A0);
        local_4i->f04 = (float)(arg0->f0C * D_00CF08A0);
        local_4i->f08 = 0x3c23d70a;
        local_4i->f10 = -0x7fbfbfc0;
        local_8e = (S_00644819_m8 *)((int)arg0->f00->f70 + 32);
        local_8e->f00 = (float)(arg0->f0E * D_00CF08A0);
        local_8e->f04 = (float)(arg0->f10 * D_00CF08A0);
        local_8e->f08 = 0x3c23d70a;
        local_8e->f10 = -0x7fbfbfc0;
        local_Cd = (S_00644819_mC *)((int)arg0->f00->f70 + 64);
        local_Cd->f00 = (float)(arg0->f0A * D_00CF08A0 + 1);
        local_Cd->f04 = (float)(arg0->f0C * D_00CF08A0);
        local_Cd->f08 = 0x3c23d70a;
        local_Cd->f10 = -0x7fbfbfc0;
        local_10i = (S_00644819_m10 *)((int)arg0->f00->f70 + 96);
        local_10i->f00 = (float)(arg0->f0E * D_00CF08A0 + 1);
        local_10i->f04 = (float)(arg0->f10 * D_00CF08A0);
        local_10i->f08 = 0x3c23d70a;
        local_10i->f10 = -0x7fbfbfc0;
        D_00CF15A8 = 1;
    }
}

/* @draft 0x0064499C ff7 func_0064499C */
void func_0064499C(S_00663133_8 *arg0)
{
    int local_14i;
    s16 local_10e[4];
    int local_8e;
    int local_4i;

    func_00661F59();
    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)arg0);
    func_00661436(D_00CF08B4, D_00CF08B8);
    for (local_8e = 0; local_8e < 64; local_8e++) {
        if (D_00CB2578[local_8e].f16 == 1) {
            func_00662B3D((P_009E5084 *)(local_8e * 24 + (int)&D_00CB2578[0].f00), (S_00662B3D_C *)(int)local_10e, (int *)(int)&local_4i, (int *)(int)&local_14i);
            D_00CF159A = local_10e[0] * D_00CF08A0 + D_00CF0C18 * D_00CF08A0 + D_00CF08A4 - D_00CF08B4;
            D_00CF159C = local_10e[1] * D_00CF08A0 + D_00CF0C1C * D_00CF08A0 + D_00CF08A8 - D_00CF08B8;
            func_00662B3D((P_009E5084 *)(local_8e * 24 + (int)&D_00CB2578[0].f08), (S_00662B3D_C *)(int)local_10e, (int *)(int)&local_4i, (int *)(int)&local_14i);
            D_00CF159E = local_10e[0] * D_00CF08A0 + D_00CF0C18 * D_00CF08A0 + D_00CF08A4 - D_00CF08B4;
            D_00CF15A0 = local_10e[1] * D_00CF08A0 + D_00CF0C1C * D_00CF08A0 + D_00CF08A8 - D_00CF08B8;
            D_00CF15A8 = 1;
            func_00644819((S_00644819_8 *)&D_00CF1590);
        }
    }
    func_00661F07();
    func_00661436(D_00CF08A4, D_00CF08A8);
}

/* @draft 0x00644B40 ff7 func_00644B40 */
void func_00644B40(void)
{
    if (D_00CF15A8) {
        func_0066E00A(D_00CF1590, func_00675C8B());
    }
}

/* @draft 0x00644B62 ff7 func_00644B62 */
void func_00644B62(void)
{
    if (D_00CF15A8) {
        D_00CF15A8 = 0;
        func_0066DFF5((S_0066EFC8_8 *)D_00CF1590);
        func_006710B8(D_00CF1590);
    }
}

/* @draft 0x00644B97 ff7 func_00644B97 */
void func_00644B97(void)
{
    int local_4i;

    if (!(D_00DB2347 & 0x80)) {
        if (D_00CB1F10) {
            D_00CB1F10--;
        }
    } else if (D_00CB1F10 != 255) {
        D_00CB1F10++;
    }
    for (local_4i = 0; local_4i < 64; local_4i++) {
        if (!D_00CB2578[local_4i].f10) {
            if (local_4i < D_00CB1F10 >> 2) {
                D_00CB2578[local_4i].f16 = 1;
                D_00CB2578[local_4i].f12++;
                D_00CB2578[local_4i].f10 = 7;
                D_00CB2578[local_4i].f08 = (D_00CB2D20[D_00CB2CDC].f0C >> 12) + (s16)(D_008FB9A0[*(u8 *)((char *)D_00CB2578 + local_4i * 24 + 18)] * 12) + (-0x600);
                D_00CB2578[local_4i].f0A = (D_00CB2D20[D_00CB2CDC].f10 >> 12) + (s16)(D_008FB9A0[(u8)(D_00CB2578[local_4i].f12 * 3)] * 12) + (-0x600);
                D_00CB2578[local_4i].f00 = D_00CB2578[local_4i].f08;
                D_00CB2578[local_4i].f02 = D_00CB2578[local_4i].f0A;
                D_00CB2578[local_4i].f14 = (D_00CB2D20[D_00CB2CDC].f14 >> 12) - 768;
            } else {
                D_00CB2578[local_4i].f10 = 1;
                D_00CB2578[local_4i].f16 = 0;
            }
        }
        D_00CB2578[local_4i].f0C = D_00CB2578[local_4i].f14 + (D_00CB2578[local_4i].f10 & 7) * 128;
        D_00CB2578[local_4i].f04 = D_00CB2578[local_4i].f14 + (D_00CB2578[local_4i].f10 & 7) * 128 + 256;
        D_00CB2578[local_4i].f10--;
    }
}

/* @draft 0x00644E00 ff7 func_00644E00 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00644E00(S_0063922B_m4 *arg0, S_0064EA90_C *arg1)
{
    S_00644E00_m1B0 *local_1B0f;
    S_00644E00_m1AC *local_1ACi;
    S_00644E00_m1A8 *local_1A8e;
    S_00428FFC_mC *local_1A4g;
    S_00644E00_m1A0 *local_1A0g;
    S_00644E00_m19C *local_19Cp;
    S_00644E00_m198 *local_198l;
    S_00428FFC_mC *local_194;
    float local_190j;
    s16 local_18Cm[2];
    int unused_188i;
    float local_184k;
    float local_180k;
    s16 local_17Cn;
    int local_178k;
    int local_174h;
    float local_170h;
    float local_16Cl;
    float local_168h;
    float local_164i;
    float local_160j;
    float local_15C;
    float local_158f;
    float local_154g;
    float local_150;
    int local_14Cj[2];
    float local_144h;
    int unused_140p;
    int local_13Ck[2];
    float local_134h;
    int unused_130a;
    int local_12Ci;
    int local_128e[16];
    int local_E8i;
    S_00428FFC_mC *local_E4j;
    int local_E0j[16];
    S_0064DB90_C *local_A0k;
    int local_9Cd;
    int local_98n;
    S_00644E00_m94 *local_94n;
    S_00428FFC_mC *local_90;
    float local_8Cb;
    float local_88o;
    int local_84o[16];
    int local_44p;
    s16 local_40n;
    int local_3Ca;
    int local_38m;
    int local_34n;
    int local_30o;
    int local_2Cb;
    int local_28o;
    int local_24o;
    float local_20;
    float local_1Co;
    int local_18l;
    float local_14;
    float local_10m;
    int local_Cl;
    float local_8i;
    int local_4i;

    local_44p = 0;
    local_3Ca = 0;
    local_90 = arg0->fB4;
    local_9Cd = arg1->f00;
    local_98n = arg1->f01;
    local_94n = (S_00644E00_m94 *)(local_98n * 60 + (int)D_00CF2458);
    local_40n = local_94n->f00;
    if (D_00CF1158) {
        memcpy((char *)(int)&local_2Cb, (char *)((D_00CF1158 - 1) * 32 + (int)D_008FF228), 32);
    }
    switch (local_9Cd) {
    case 0:
        local_94n->f00 = arg1->f03 * 256 & 0xff00 | arg1->f02 & 0xff;
        local_94n->f02 = arg1->f05 * 256 & 0xff00 | arg1->f04 & 0xff;
        local_94n->f04 = arg1->f07 * 256 & 0xff00 | arg1->f06 & 0xff;
        local_94n->f06 = arg1->f09 * 256 & 0xff00 | arg1->f08 & 0xff;
        local_94n->f08 = 0;
        local_94n->f0A = 0;
        local_94n->f0C = arg1->f0A;
        break;
    case 1:
        local_A0k = (S_0064DB90_C *)D_00CF2438;
        local_A0k->f00 = local_94n->f02 & 0xff;
        local_A0k->f01 = local_94n->f02 >> 8 & 0xff;
        local_A0k->f02 = local_94n->f04 & 0xff;
        local_A0k->f03 = local_94n->f04 >> 8 & 0xff;
        local_A0k->f04 = local_94n->f06 & 0xff;
        local_A0k->f05 = local_94n->f06 >> 8 & 0xff;
        local_A0k->f06 = local_94n->f00 & 0xff;
        local_A0k->f07 = local_94n->f00 >> 8 & 0xff;
        local_A0k->f08 = local_94n->f0C;
        func_0064DB90(arg0, local_A0k);
        if (!D_00CB2D20[local_98n].f64) {
        } else if (local_90 && (local_E4j = (S_00428FFC_mC *)*(int *)((char *)local_90 + 20)) != 0) {
            for (local_12Ci = 0; local_12Ci < *(int *)((char *)local_90 + 16); local_12Ci++) {
                if (*(int *)((char *)local_E4j + 24)) {
                    local_E8i = *(int *)((char *)*(int *)*(int *)((char *)*(int *)((char *)local_E4j + 24) + 4) + 20);
                    func_0066C3F4(local_E8i, (int)D_00CF0F48, (int)local_E0j);
                    func_0067C95F(local_E8i, (int)local_128e);
                    local_178k = 0;
                    local_174h = 0;
                    local_170h = 0.0f;
                    func_0066C8B0((int)local_E0j, (int)&local_178k, (int)local_13Ck);
                    func_0066C8B0((int)local_128e, (int)&local_178k, (int)&local_15C);
                    local_150 = 1.0f / local_150;
                    local_15C *= local_150;
                    local_158f *= local_150;
                    local_154g *= local_150;
                    local_178k = 0;
                    local_174h = 0;
                    local_170h = -(local_E4j->f0C + 1.0f);
                    func_0066C8B0((int)local_E0j, (int)&local_178k, (int)local_14Cj);
                    func_0066C8B0((int)local_128e, (int)&local_178k, (int)&local_16Cl);
                    local_160j = 1.0f / local_160j;
                    local_16Cl *= local_160j;
                    local_168h *= local_160j;
                    local_164i *= local_160j;
                    if (D_00CF1158) {
                        local_180k = 48.0f;
                        switch ((u32)D_00CF1158) {
                        case 1:
                            local_38m = 0;
                            local_34n = 0;
                            local_30o = 0;
                            func_0066C3F4(local_E8i, (int)D_00CF0F48, (int)local_84o);
                            func_0066C948((int)local_84o, (int)&local_38m, (int)&local_Cl);
                            *(int *)&local_88o = local_4i;
                            if (!local_44p) {
                                local_44p = 1;
                                if ((float)local_2Cb > local_88o) {
                                    D_008FDF40 = local_20;
                                } else {
                                    D_008FDF40 = (local_88o - (float)local_2Cb) * local_1Co + local_20;
                                }
                            }
                            if ((float)local_28o > local_88o) {
                                *(int *)&local_8Cb = local_18l;
                            } else {
                                local_8Cb = (local_88o - (float)local_28o) * local_10m + D_008FDF40;
                            }
                            local_8Cb = (float)local_24o * local_8Cb / (float)abs(local_40n) + (float)(local_40n + local_24o) * local_14;
                            break;
                        case 2:
                            local_38m = 0;
                            local_34n = 0;
                            local_30o = 0;
                            func_0066C3F4(local_E8i, (int)D_00CF0F48, (int)local_84o);
                            func_0066C948((int)local_84o, (int)&local_38m, (int)&local_Cl);
                            *(int *)&local_88o = local_4i;
                            if (!local_44p) {
                                local_44p = 1;
                                if (local_88o < 140.0f) {
                                    local_18l = 0x3fea233a;
                                    *(int *)&local_8Cb = local_18l;
                                } else {
                                    local_8Cb = (local_88o - 140.0f) * 0.0122589f + 1.8292f;
                                }
                                D_00CF15C0 = local_8Cb;
                            }
                            local_8Cb = D_00CF15C0 - 0.2786f;
                            local_180k = 20.0f;
                            break;
                        case 3:
                            local_38m = 0;
                            local_34n = 0;
                            local_30o = 0;
                            func_0066C3F4(local_E8i, (int)D_00CF0F48, (int)local_84o);
                            func_0066C948((int)local_84o, (int)&local_38m, (int)&local_Cl);
                            *(int *)&local_88o = local_4i;
                            if (!local_44p) {
                                local_44p = 1;
                                if (local_88o > -165.0f) {
                                    D_008FDF40 = 70.0f;
                                } else {
                                    D_008FDF40 = (local_88o + 286.0f) * 0.84f + -60.0f;
                                }
                            }
                            local_8Cb = D_008FDF40 * 0.11f + -32.0f;
                            local_8Cb = 7.0f * local_8Cb / (float)abs(local_40n);
                            break;
                        case 4:
                            local_38m = 0;
                            local_34n = 0;
                            local_30o = 0;
                            func_0066C3F4(local_E8i, (int)D_00CF0F48, (int)local_84o);
                            func_0066C948((int)local_84o, (int)&local_38m, (int)&local_Cl);
                            *(int *)&local_88o = local_4i;
                            if (!local_44p) {
                                local_44p = 1;
                                if (local_8i > -1350.0f) {
                                    local_3Ca = 1;
                                }
                                if (local_88o < 0.0f) {
                                    if (local_88o <= -229.0f) {
                                        D_008FDF40 = 33.0f;
                                    } else {
                                        D_008FDF40 = (local_88o + 229.0f) * -1.121f + 33.0f;
                                    }
                                } else {
                                    D_008FDF40 = local_88o * -1.11f;
                                }
                            }
                            local_8Cb = 200.0f + D_008FDF40 + (float)D_00CF0940 * 1.0f;
                            if (local_40n != 1 && !local_3Ca) {
                                local_8Cb = 1000.0f;
                            }
                            break;
                        case 5:
                            local_38m = 0;
                            local_34n = 0;
                            local_30o = 0;
                            func_0066C3F4(local_E8i, (int)D_00CF0F48, (int)local_84o);
                            func_0066C948((int)local_84o, (int)&local_38m, (int)&local_Cl);
                            *(int *)&local_88o = local_4i;
                            local_8Cb = 9.55f;
                            local_8Cb = 16.0f * local_8Cb / (float)abs(local_40n);
                        }
                        if (-local_88o < (float)local_40n * local_8Cb && (!local_3Ca && local_144h - local_134h != 0.0f)) {
                            local_184k = (-((float)local_40n * local_8Cb) - local_134h) / (local_144h - local_134h);
                            if (local_184k >= 0.0f && local_184k <= 1.0f) {
                                local_18Cm[0] = (int)((local_16Cl - local_15C) * local_184k + local_15C);
                                local_18Cm[1] = (int)((local_168h - local_158f) * local_184k + local_158f);
                                local_190j = (local_164i - local_154g) * local_184k + local_154g;
                                if (func_0066DC3B(1, (S_00428FFC_mC *)D_00CF15B0[D_00CF15C4])) {
                                    if (local_180k < 16.0f) {
                                        local_180k = 16.0f;
                                    }
                                    local_180k *= 0.5;
                                    local_17Cn = (int)local_180k;
                                    if (func_00404D80() != 2) {
                                        local_17Cn >>= 1;
                                    }
                                    if (D_00CF1158 == 2) {
                                        local_194 = (S_00428FFC_mC *)*(int *)((char *)D_00CF15B0[D_00CF15C4] + 112);
                                        local_194->f00 = (float)local_18Cm[0] - (float)local_17Cn;
                                        local_194->f04 = (float)local_18Cm[1];
                                        local_194->f08 = 0.0f;
                                        local_194->f0C = 1.0f;
                                        local_194->f10 = -2.3509886e-38f;
                                        local_194->f14 = -1.7014118e+38f;
                                        local_194->f18 = 0.0f;
                                        local_194->f1C = 0.0f;
                                        local_198l = (S_00644E00_m198 *)(*(int *)((char *)D_00CF15B0[D_00CF15C4] + 112) + 32);
                                        local_198l->f00 = (float)local_18Cm[0] - (float)local_17Cn;
                                        local_198l->f04 = (float)local_18Cm[1] + (float)local_17Cn + (float)local_17Cn;
                                        local_198l->f08 = 0;
                                        local_198l->f0C = 0x3f800000;
                                        local_198l->f10 = -0x7f000001;
                                        local_198l->f14 = -0x1000000;
                                        local_198l->f18 = 0;
                                        local_198l->f1C = 0x3f800000;
                                        local_19Cp = (S_00644E00_m19C *)(*(int *)((char *)D_00CF15B0[D_00CF15C4] + 112) + 64);
                                        local_19Cp->f00 = (float)local_18Cm[0] + (float)local_17Cn;
                                        local_19Cp->f04 = (float)local_18Cm[1];
                                        local_19Cp->f08 = 0;
                                        local_19Cp->f0C = 0x3f800000;
                                        local_19Cp->f10 = -0x7f000001;
                                        local_19Cp->f14 = -0x1000000;
                                        local_19Cp->f18 = 0x3f800000;
                                        local_19Cp->f1C = 0;
                                        local_1A0g = (S_00644E00_m1A0 *)(*(int *)((char *)D_00CF15B0[D_00CF15C4] + 112) + 96);
                                        local_1A0g->f00 = (float)local_18Cm[0] + (float)local_17Cn;
                                        local_1A0g->f04 = (float)local_18Cm[1] + (float)local_17Cn + (float)local_17Cn;
                                        local_1A0g->f08 = 0;
                                        local_1A0g->f0C = 0x3f800000;
                                        local_1A0g->f10 = -0x7f000001;
                                        local_1A0g->f14 = -0x1000000;
                                        local_1A0g->f18 = 0x3f800000;
                                        local_1A0g->f1C = 0x3f800000;
                                    } else {
                                        local_1A4g = (S_00428FFC_mC *)*(int *)((char *)D_00CF15B0[D_00CF15C4] + 112);
                                        local_1A4g->f00 = (float)local_18Cm[0] - (float)local_17Cn;
                                        local_1A4g->f04 = (float)local_18Cm[1] - (float)local_17Cn;
                                        local_1A4g->f08 = 1.0f - local_190j;
                                        local_1A4g->f0C = 1.0f;
                                        local_1A4g->f10 = -2.3509886e-38f;
                                        local_1A4g->f14 = -1.7014118e+38f;
                                        local_1A4g->f18 = 0.0f;
                                        local_1A4g->f1C = 0.0f;
                                        local_1A8e = (S_00644E00_m1A8 *)(*(int *)((char *)D_00CF15B0[D_00CF15C4] + 112) + 32);
                                        local_1A8e->f00 = (float)local_18Cm[0] - (float)local_17Cn;
                                        local_1A8e->f04 = (float)local_18Cm[1] + (float)local_17Cn;
                                        local_1A8e->f08 = 1.0f - local_190j;
                                        local_1A8e->f0C = 0x3f800000;
                                        local_1A8e->f10 = -0x7f000001;
                                        local_1A8e->f14 = -0x1000000;
                                        local_1A8e->f18 = 0;
                                        local_1A8e->f1C = 0x3f800000;
                                        local_1ACi = (S_00644E00_m1AC *)(*(int *)((char *)D_00CF15B0[D_00CF15C4] + 112) + 64);
                                        local_1ACi->f00 = (float)local_18Cm[0] + (float)local_17Cn;
                                        local_1ACi->f04 = (float)local_18Cm[1] - (float)local_17Cn;
                                        local_1ACi->f08 = 1.0f - local_190j;
                                        local_1ACi->f0C = 0x3f800000;
                                        local_1ACi->f10 = -0x7f000001;
                                        local_1ACi->f14 = -0x1000000;
                                        local_1ACi->f18 = 0x3f800000;
                                        local_1ACi->f1C = 0;
                                        local_1B0f = (S_00644E00_m1B0 *)(*(int *)((char *)D_00CF15B0[D_00CF15C4] + 112) + 96);
                                        local_1B0f->f00 = (float)local_18Cm[0] + (float)local_17Cn;
                                        local_1B0f->f04 = (float)local_18Cm[1] + (float)local_17Cn;
                                        local_1B0f->f08 = 1.0f - local_190j;
                                        local_1B0f->f0C = 0x3f800000;
                                        local_1B0f->f10 = -0x7f000001;
                                        local_1B0f->f14 = -0x1000000;
                                        local_1B0f->f18 = 0x3f800000;
                                        local_1B0f->f1C = 0x3f800000;
                                    }
                                    D_00CF15C4 = (D_00CF15C4 + 1) % 4;
                                }
                            }
                        }
                    }
                }
                *(int *)&local_E4j += 28;
            }
        }
    }
    local_94n->f0A++;
    if (local_94n->f0A >= 3) {
        local_94n->f0A = 0;
        local_94n->f08++;
        if (local_94n->f08 >= 4) {
            local_94n->f08 = 0;
        }
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
