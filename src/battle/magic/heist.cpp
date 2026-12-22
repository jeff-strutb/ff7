#include "game.h"

/* @draft 0x00587C00 ff7 func_00587C00 */
void func_00587C00(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA3838) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A92B0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/heist", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA3838, local_18e);
    }
}

/* @draft 0x00587C90 ff7 func_00587C90 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00587C90(int arg0, int arg1)
{
    P_00824EA0 *local_4i;

    memset(D_00BA3420, 0, 0x410);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_00587C00();
    local_4i = func_00688905(1, D_00BA3838);
    if (local_4i) {
        D_00BA3834 = 0.0f;
        D_00BA3830 = 1.0f;
        D_00BA3418 = (int)D_008A92D8;
        func_006735AA((int)func_00587D12, local_4i->f04);
    }
    func_00587D9D(arg0, arg1);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00587D12 ff7 func_00587D12 */
void func_00587D12(int arg0, int arg1, S_00587D12_10 *arg2)
{
    S_00587D12_m4 *local_4i;

    local_4i = (S_00587D12_m4 *)(D_00BA3418 + arg0 * 8);
    arg2->f00 = arg2->f00 * D_00BA3834 + (float)local_4i->f00 * D_00BA3830;
    arg2->f04 = arg2->f04 * D_00BA3834 + (float)local_4i->f02 * D_00BA3830;
    arg2->f08 = arg2->f08 * D_00BA3834 + (float)local_4i->f04 * D_00BA3830;
}

/* @draft 0x00587D9D ff7 func_00587D9D */
void func_00587D9D(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00587DEE);
    D_00BA341C = arg0;
    func_005BFF63(32, func_005C00A2(arg0), 83);
}

/* @draft 0x00587DEE ff7 func_00587DEE */
void func_00587DEE(void)
{
    P_00824EA0 *local_1Ck;
    S_00587DEE_m18 *local_18f;
    S_00587DEE_m14 *local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_8g = 0;
    for (local_Ch = 0; local_8g < 10; local_8g++) {
        if (D_00BA341C & 1 << local_8g) {
            local_Ch++;
            if (local_Ch == 1) {
                local_10c = local_8g;
            }
        }
    }
    local_18f = (S_00587DEE_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18f->f00 = 0xffff;
    local_18f = (S_00587DEE_m18 *)(func_005BEBC0((int)func_005889C4) * 32 + (int)&D_00BECDC8[0].f00);
    local_18f = (S_00587DEE_m18 *)(func_005BEBC0((int)func_00588175) * 32 + (int)&D_00BECDC8[0].f00);
    if (local_Ch == 1) {
        func_005D2D70(local_10c, D_00BD2828[local_10c].f2B, (P_00BADF18 *)((int)local_18f + 4));
        local_18f->f16 = D_00BD2828[local_10c].f12 + 224;
        if (local_18f->f16 > 0x76c) {
            local_18f->f16 = 0x76c;
        }
    } else {
        func_005BFE39(D_00BA341C, (S_005BFE39_C *)((int)local_18f + 4));
        local_18f->f06 = 0xfc80;
        local_18f->f16 = 0x540;
    }
    local_18f->f14 = 0;
    local_18f->f12 = 0;
    local_18f->f0E = 0;
    local_18f->f0C = 0;
    local_18f->f10 = 0;
    local_18f->f18 = 0x400;
    local_4i = 256;
    local_18f->f1A = local_4i < 32 ? 32 : local_4i;
    local_18f->f1C = 0;
    local_14d = (S_00587DEE_m14 *)(func_005BEBC0((int)func_00588175) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_14d + 4) = *(Block8 *)((char *)local_18f + 4);
    local_14d->f14 = 0;
    local_14d->f12 = 0;
    local_14d->f0E = 0;
    local_14d->f0C = 0;
    local_14d->f10 = 0x400;
    local_14d->f16 = local_18f->f16;
    local_14d->f18 = local_18f->f18;
    local_14d->f1A = local_18f->f1A;
    local_14d->f1C = 0;
    local_14d = (S_00587DEE_m14 *)(func_005BEBC0((int)func_00588175) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_14d + 4) = *(Block8 *)((char *)local_18f + 4);
    local_14d->f14 = 0;
    local_14d->f12 = 0;
    local_14d->f0E = 0;
    local_14d->f0C = 0;
    local_14d->f10 = 0x800;
    local_14d->f16 = local_18f->f16;
    local_14d->f18 = local_18f->f18;
    local_14d->f1A = local_18f->f1A;
    local_14d->f1C = 0;
    local_14d = (S_00587DEE_m14 *)(func_005BEBC0((int)func_00588175) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_14d + 4) = *(Block8 *)((char *)local_18f + 4);
    local_14d->f14 = 0;
    local_14d->f12 = 0;
    local_14d->f0E = 0;
    local_14d->f0C = 0;
    local_14d->f10 = 0xc00;
    local_14d->f16 = local_18f->f16;
    local_14d->f18 = local_18f->f18;
    local_14d->f1A = local_18f->f1A;
    local_14d->f1C = 0;
    local_1Ck = func_00688905(1, D_00BA3838);
    if (local_1Ck) {
        D_00BA3834 = 0.0f;
        D_00BA3830 = 1.0f;
        D_00BA3418 = (int)D_008A92D8;
        func_006735AA((int)func_00587D12, local_1Ck->f04);
    }
}

/* @draft 0x00588175 ff7 func_00588175 */
void func_00588175(void)
{
    s16 local_C8a[2];
    s16 local_C4b;
    S_00588175_mC0 *local_C0c;
    s16 local_BCf[2];
    s16 local_B8p;
    int local_B4p;
    int local_B0a;
    int local_ACd;
    int local_A8n;
    int unused_A4j;
    int local_A0o;
    int local_9Ch[4];
    int local_8Ch[1];
    int local_88b[2];
    int unused_80j;
    int local_7Cg[6];
    int local_64d[2];
    int local_5Cd[4];
    int local_4Cd[1];
    int local_48b[2];
    int unused_40l;
    int local_3Cc;
    int local_38;
    int local_34p;
    int unused_30k;
    int local_2Cd;
    int local_28n;
    int unused_24j[2];
    s16 local_1C[2];
    s16 local_18o;
    S_005D1B14_8 *local_14;
    int local_10l;
    int local_Cl;
    int local_8i;
    int unused_4m;

    local_C0c = (S_00588175_mC0 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_C8a[0] = local_C0c->f14;
    local_C8a[1] = local_C0c->f0C + local_C0c->f10 + (-0x400);
    local_C4b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_C8a, (S_00663133_8 *)(int)local_5Cd);
    local_C4b = local_C0c->f12;
    func_0066239E((P_00B3F1F0 *)(int)local_C8a, (S_00663133_8 *)(int)local_9Ch);
    local_1C[0] = 0;
    local_1C[1] = local_C0c->f0E + local_C0c->f10;
    local_18o = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1C, (S_00663133_8 *)(int)local_7Cg);
    local_BCf[0] = local_C0c->f16;
    local_BCf[1] = 0;
    local_B8p = 0;
    func_006616C7((S_005D2B8F_C *)(int)local_7Cg, (P_009E5084 *)(int)local_BCf, (S_006616C7_10 *)(int)(char *)((char *)local_4Cd + 2));
    local_A0o = local_C0c->f02 * 3;
    local_BCf[0] += local_A0o > 60 ? 60 : local_A0o;
    func_006616C7((S_005D2B8F_C *)(int)local_7Cg, (P_009E5084 *)(int)local_BCf, (S_006616C7_10 *)(int)(char *)((char *)local_8Ch + 2));
    *(int *)((char *)local_4Cd + 2) += local_C0c->f04;
    *(int *)((char *)local_48b + 2) += local_C0c->f06;
    *(int *)((char *)local_48b + 6) += local_C0c->f08;
    *(int *)((char *)local_8Ch + 2) += local_C0c->f04;
    *(int *)((char *)local_88b + 2) += local_C0c->f06;
    *(int *)((char *)local_88b + 6) += local_C0c->f08;
    if (!local_C0c->f1C && local_C0c->f02 >= 20) {
        local_B0a = local_C0c->f04 - *(int *)((char *)local_4Cd + 2);
        local_ACd = 0;
        local_A8n = local_C0c->f08 - *(int *)((char *)local_48b + 6);
        local_3Cc = D_00BEC850 - D_00BE3808;
        local_38 = 0;
        local_34p = D_00BEC854 - D_00BE380C;
        func_00663370((P_00A21A58 *)(int)&local_B0a, (P_00A21A58 *)(int)&local_B0a);
        func_00663370((P_00A21A58 *)(int)&local_3Cc, (P_00A21A58 *)(int)&local_3Cc);
        local_A0o = func_005D31B0((P_00A97BB4 *)(int)&local_3Cc, (P_00A97BB4 *)(int)&local_B0a, (P_00A21A58 *)(int)&local_2Cd);
        if (local_A0o <= 128) {
            local_C0c->f1C = 4;
        }
        if (local_A0o >= 0x780 && local_A0o <= 0x880) {
            local_C0c->f1C = 2;
        }
        if (local_A0o >= 896 && local_A0o <= 0x480) {
            if (local_28n > 0) {
                local_C0c->f1C = 3;
            } else {
                local_C0c->f1C = 1;
            }
        }
    }
    if (local_C0c->f1C) {
        switch (local_C0c->f1C) {
        case 2:
            local_1C[0] = 64;
            local_1C[1] = 0xffb0;
            local_18o = 0;
            local_B4p = 16;
            break;
        case 3:
            local_1C[0] = 32;
            local_1C[1] = 64;
            local_18o = 0;
            local_B4p = 12;
            break;
        case 4:
            local_1C[0] = 0xffc0;
            local_1C[1] = 0xffa0;
            local_18o = 0;
            local_B4p = 10;
            break;
        case 1:
            local_1C[0] = 0xffb0;
            local_1C[1] = 96;
            local_18o = 0;
            local_B4p = 21;
        }
        func_0066239E((P_00B3F1F0 *)(int)local_1C, (S_00663133_8 *)(int)local_7Cg);
        local_BCf[0] = D_00BE3808 - D_00BEC850;
        local_BCf[1] = D_00BE380A - D_00BEC852;
        local_B8p = D_00BE380C - D_00BEC854;
        func_006617FF((S_005D2B8F_C *)D_00BEE1E0, (P_009E5084 *)(int)local_BCf, (P_00BADF18 *)(int)local_BCf);
        func_006617FF((S_005D2B8F_C *)(int)local_7Cg, (P_009E5084 *)(int)local_BCf, (P_00BADF18 *)(int)local_BCf);
        func_00663251((int)D_00BEE1E0, (S_00663133_8 *)(int)local_7Cg);
        func_006617FF((S_005D2B8F_C *)(int)local_7Cg, (P_009E5084 *)(int)local_BCf, (P_00BADF18 *)(int)local_BCf);
        local_BCf[0] += D_00BEC850;
        local_BCf[1] += D_00BEC852;
        local_B8p += D_00BEC854;
        local_A0o = local_C0c->f02 - 20;
        *(int *)((char *)local_4Cd + 2) += (local_BCf[0] - *(int *)((char *)local_4Cd + 2)) / local_B4p * local_A0o;
        *(int *)((char *)local_48b + 2) += (local_BCf[1] - *(int *)((char *)local_48b + 2)) / local_B4p * local_A0o;
        *(int *)((char *)local_48b + 6) += (local_B8p - *(int *)((char *)local_48b + 6)) / local_B4p * local_A0o;
        *(int *)((char *)local_8Ch + 2) += (local_BCf[0] - *(int *)((char *)local_8Ch + 2)) / local_B4p * local_A0o;
        *(int *)((char *)local_88b + 2) += (local_BCf[1] - *(int *)((char *)local_88b + 2)) / local_B4p * local_A0o;
        *(int *)((char *)local_88b + 6) += (local_B8p - *(int *)((char *)local_88b + 6)) / local_B4p * local_A0o;
    }
    local_8i = local_C0c->f18;
    local_Cl = local_8i;
    local_10l = local_Cl;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Cd, (S_00660E0B_8 *)(int)local_7Cg);
    func_00662E50((S_005D2B8F_C *)(int)local_7Cg, (P_00A97BB4 *)(int)&local_10l);
    func_00663133((S_00663133_8 *)(int)local_7Cg);
    func_006631C7((S_00660E0B_8 *)(int)local_7Cg);
    local_14 = (S_005D1B14_8 *)func_00660AC0(0);
    local_14->f00 = func_00688905(1, D_00BA3838);
    local_14->f04 = 128;
    local_14->f08 = 0;
    local_14->f0A = 0;
    local_14->f0C = 0;
    local_14->f0E = 0;
    D_00C10118 = func_005D1B14(local_14, D_00BD27D8 + 112, 12, D_00C10118);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_9Ch, (S_00660E0B_8 *)(int)local_7Cg);
    *(int *)((char *)local_64d + 2) -= local_C0c->f02 * 2;
    func_00662E50((S_005D2B8F_C *)(int)local_7Cg, (P_00A97BB4 *)(int)&local_10l);
    func_00663133((S_00663133_8 *)(int)local_7Cg);
    func_006631C7((S_00660E0B_8 *)(int)local_7Cg);
    local_14->f00 = func_00688905(0, D_00BA3838);
    D_00C10118 = func_005D1B14(local_14, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_C0c->f02 >= 41) {
        local_C0c->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_C0c->f0C -= 256;
        local_C0c->f12 += 384;
        if (local_C0c->f1C) {
            local_C0c->f0C += 384;
            local_C0c->f14 += 64;
        }
        if (!local_C0c->f1C) {
            local_C0c->f0E -= 256;
        }
        if (local_C0c->f02 < 20) {
            local_C0c->f18 += local_C0c->f1A;
        }
        if (local_C0c->f02 < 20 || local_C0c->f1C) {
            local_C0c->f02++;
        }
    }
}

/* @draft 0x005889C4 ff7 func_005889C4 */
void func_005889C4(void)
{
    P_00824EA0 *local_10i;
    P_00824EA0 *local_Cd;
    S_005889C4_m8 *local_8e;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_8e = (S_005889C4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_8e->f02 < 7) {
            if (local_8e->f02 == 1) {
                local_8e->f18 = 0;
                local_8e->f1A = 682;
                func_00588BF2((S_00588BF2_8 *)D_008A92D8, (S_00588BF2_C *)D_008A96E8, (S_00588BF2_10 *)D_00BA3420);
            }
            local_Cd = func_00688905(1, D_00BA3838);
            if (local_Cd) {
                D_00BA3834 = 1.0f;
                D_00BA3830 = (float)(local_8e->f18 / 0x1000);
                D_00BA3418 = (int)D_00BA3420;
                func_006735AA((int)func_00587D12, local_Cd->f04);
            }
        } else {
            if (local_8e->f02 == 7) {
                local_8e->f18 = 0;
                local_8e->f1A = 819;
                func_00588BF2((S_00588BF2_8 *)D_008A96E8, (S_00588BF2_C *)D_008A9AF8, (S_00588BF2_10 *)D_00BA3420);
            }
            local_10i = func_00688905(1, D_00BA3838);
            if (local_10i) {
                D_00BA3834 = 0.0f;
                D_00BA3830 = 1.0f;
                D_00BA3418 = (int)D_008A96E8;
                func_006735AA((int)func_00587D12, local_10i->f04);
                D_00BA3834 = 1.0f;
                D_00BA3830 = (float)(local_8e->f18 / 0x1000);
                D_00BA3418 = (int)D_00BA3420;
                func_006735AA((int)func_00587D12, local_10i->f04);
            }
        }
        if (local_8e->f02 == 20) {
            for (local_4i = 0; local_4i < 10; local_4i++) {
                if (D_00BA341C & 1 << local_4i) {
                    func_005C00C8(local_4i);
                }
            }
            local_8e->f00 = 0xffff;
        }
        local_8e->f18 += local_8e->f1A;
        if (local_8e->f18 > 0x1000) {
            local_8e->f18 = 0x1000;
        }
        local_8e->f02++;
    }
}

/* @draft 0x00588BF2 ff7 func_00588BF2 */
void func_00588BF2(S_00588BF2_8 *arg0, S_00588BF2_C *arg1, S_00588BF2_10 *arg2)
{
    int local_4i;

    for (local_4i = 0; local_4i < 130; local_4i++) {
        arg2[local_4i].f00 = arg1[local_4i].f00 - arg0[local_4i].f00;
        arg2[local_4i].f02 = arg1[local_4i].f02 - arg0[local_4i].f02;
        arg2[local_4i].f04 = arg1[local_4i].f04 - arg0[local_4i].f04;
    }
}
