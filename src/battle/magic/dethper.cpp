#include "game.h"

/* @draft 0x005753D0 ff7 func_005753D0 */
void func_005753D0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B9C70C) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_008A2158;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/dethper", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B9C70C, local_18e);
    }
}

/* @draft 0x00575460 ff7 func_00575460 */
void func_00575460(int arg0, int arg1)
{
    func_005753D0();
    func_0057547A(arg0, arg1);
}

/* @draft 0x0057547A ff7 func_0057547A */
void func_0057547A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFCAE(arg0, arg1, 6, (int)func_005754BD);
    D_00B9C708 = 0;
}

/* @draft 0x005754BD ff7 func_005754BD */
void func_005754BD(int arg0)
{
    S_005754BD_m18 *local_18;
    S_005754BD_m14 *local_14g;
    int local_10e;
    int local_Cg;
    P_00A21A58 *local_8g;
    int local_4i;

    local_18 = (S_005754BD_m18 *)(func_005BEBC0((int)func_00575B5B) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_18 + 4));
    local_10e = D_00BD2828[arg0].f12 + 224;
    if (local_10e > 0x4f2) {
        local_10e = 0x4f2;
    }
    local_4i = 500;
    local_Cg = local_4i << 12;
    local_18->f0C = 0;
    local_18->f0E = 48;
    local_18->f10 = local_10e;
    local_18->f14 = local_Cg / 0x7d0;
    local_18->f1A = arg0;
    local_18->f1C = D_00B9C708;
    D_00B9C708++;
    local_14g = (S_005754BD_m14 *)(func_005BEBC0((int)func_005767EA) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_14g + 4) = *(Block8 *)((char *)local_18 + 4);
    local_14g->f10 = local_18->f10;
    local_14g->f14 = local_Cg / 675;
    local_14g = (S_005754BD_m14 *)(func_005BEBC0((int)func_005769F4) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_14g + 4) = *(Block8 *)((char *)local_18 + 4);
    local_14g->f10 = local_18->f10;
    local_14g->f12 = local_4i;
    local_14g->f14 = local_Cg / 0x76c;
    local_14g->f1A = 0;
    local_8g = func_00660AC0(0);
    local_8g->f00 = (int)D_008A1F50;
    local_8g->f2C = (S_0049B6C8_m4 *)local_18->f1C;
    func_00575691(local_8g);
    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_18 + 4)), 134);
}

/* @draft 0x00575691 ff7 func_00575691 */
void func_00575691(P_00A21A58 *arg0)
{
    int local_8a;
    S_005756EB_m4 *local_4i;

    local_8a = arg0->f00 + 4;
    local_4i = (S_005756EB_m4 *)(local_8a + *(int *)arg0->f00);
    arg0->f24 = 0;
    local_4i = func_005756EB(arg0, local_8a, (int *)local_4i);
    local_4i = func_00575923(arg0, local_8a, (int *)local_4i);
}

/* @draft 0x005756EB ff7 func_005756EB */
S_005756EB_m4 *func_005756EB(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_2C;
    int local_28i;
    S_005756EB_m24 *local_24g;
    int local_20e;
    S_005756EB_m1C *local_1Ce;
    int local_18p;
    S_005756EB_m14 *local_14n;
    int unused_10h[3];
    S_005756EB_m4 *local_4i;

    local_2C = *arg2 & 0xffff;
    local_20e = arg0->f24;
    local_28i = (int)arg0->f2C;
    local_4i = (S_005756EB_m4 *)((int)arg2 + 4);
    for (local_18p = 0; local_18p < local_2C; local_18p++) {
        local_14n = (S_005756EB_m14 *)(arg1 + local_4i->f00);
        local_1Ce = (S_005756EB_m1C *)(arg1 + local_4i->f02);
        local_24g = (S_005756EB_m24 *)(arg1 + local_4i->f04);
        arg0->f7C = local_1Ce->f00 - local_24g->f00;
        arg0->f80 = local_1Ce->f02 - local_24g->f02;
        arg0->f84 = local_1Ce->f04 - local_24g->f04;
        arg0->f8C = local_14n->f00 - local_1Ce->f00;
        arg0->f90 = local_14n->f02 - local_1Ce->f02;
        arg0->f94 = local_14n->f04 - local_1Ce->f04;
        *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_20e * 24 + 4) = 0;
        *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_20e * 24 + 2) = 0;
        *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_20e * 24) = 0;
        func_0066365F((P_00A97BB4 *)((int)arg0 + 124), (P_00A97BB4 *)((int)arg0 + 140), (P_00A21A58 *)((int)arg0 + 156));
        func_00663370((P_00A21A58 *)((int)arg0 + 156), (P_00A21A58 *)((int)arg0 + 156));
        *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_20e * 24 + 8) = arg0->f9C * 384 >> 12;
        *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_20e * 24 + 10) = arg0->fA0 * 384 >> 12;
        *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_20e * 24 + 12) = arg0->fA4 * 384 >> 12;
        local_20e++;
        local_4i += 2;
    }
    arg0->f24 = local_20e;
    return local_4i;
}

/* @draft 0x00575923 ff7 func_00575923 */
S_005756EB_m4 *func_00575923(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_30k;
    int local_2Cl;
    int unused_28a;
    S_00575923_m24 *local_24d;
    int local_20e;
    S_00575923_m1C *local_1Cf;
    int local_18a;
    S_00575923_m14 *local_14n;
    int unused_10h[3];
    S_005756EB_m4 *local_4i;

    local_30k = *arg2 & 0xffff;
    local_20e = arg0->f24;
    local_2Cl = (int)arg0->f2C;
    local_4i = (S_005756EB_m4 *)((int)arg2 + 4);
    for (local_18a = 0; local_18a < local_30k; local_18a++) {
        local_14n = (S_00575923_m14 *)(arg1 + local_4i->f00);
        local_1Cf = (S_00575923_m1C *)(arg1 + local_4i->f02);
        local_24d = (S_00575923_m24 *)(arg1 + local_4i->f04);
        arg0->f7C = local_1Cf->f00 - local_24d->f00;
        arg0->f80 = local_1Cf->f02 - local_24d->f02;
        arg0->f84 = local_1Cf->f04 - local_24d->f04;
        arg0->f8C = local_14n->f00 - local_1Cf->f00;
        arg0->f90 = local_14n->f02 - local_1Cf->f02;
        arg0->f94 = local_14n->f04 - local_1Cf->f04;
        *(s16 *)((char *)D_00B9B510 + local_2Cl * 576 + local_20e * 24 + 4) = 0;
        *(s16 *)((char *)D_00B9B510 + local_2Cl * 576 + local_20e * 24 + 2) = 0;
        *(s16 *)((char *)D_00B9B510 + local_2Cl * 576 + local_20e * 24) = 0;
        func_0066365F((P_00A97BB4 *)((int)arg0 + 124), (P_00A97BB4 *)((int)arg0 + 140), (P_00A21A58 *)((int)arg0 + 156));
        func_00663370((P_00A21A58 *)((int)arg0 + 156), (P_00A21A58 *)((int)arg0 + 156));
        *(s16 *)((char *)D_00B9B510 + local_2Cl * 576 + local_20e * 24 + 8) = arg0->f9C * 384 >> 12;
        *(s16 *)((char *)D_00B9B510 + local_2Cl * 576 + local_20e * 24 + 10) = arg0->fA0 * 384 >> 12;
        *(s16 *)((char *)D_00B9B510 + local_2Cl * 576 + local_20e * 24 + 12) = arg0->fA4 * 384 >> 12;
        local_20e++;
        *(int *)&local_4i += 20;
    }
    arg0->f24 = local_20e;
    return local_4i;
}

/* @draft 0x00575B5B ff7 func_00575B5B */
void func_00575B5B(void)
{
    s16 local_A0b[2];
    s16 local_9Cl;
    S_00575B5B_m98 *local_98;
    s16 local_94f[2];
    s16 local_90g;
    int local_8Cg;
    int local_88d;
    int local_84e;
    int unused_80j;
    S_0057637D_8 *local_7Cf;
    int local_78c[8];
    int local_58a[4];
    int local_48b[1];
    int local_44b[2];
    int unused_3Co;
    int local_38p[4];
    int local_28a[4];
    int local_18n;
    S_005D1B14_8 *local_14o;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_98 = (S_00575B5B_m98 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_A0b[0] = 0;
    local_A0b[1] = local_98->f0C;
    local_9Cl = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_A0b, (S_00663133_8 *)(int)local_58a);
    local_94f[0] = 0;
    local_94f[1] = 0;
    local_90g = -local_98->f10;
    local_8Cg = D_00BE3808 - local_98->f04;
    local_88d = 0;
    local_84e = D_00BE380C - local_98->f08;
    func_00663370((P_00A21A58 *)(int)&local_8Cg, (P_00A21A58 *)(int)local_28a);
    local_18n = func_005D31B0((P_00A97BB4 *)D_008A29C8, (P_00A97BB4 *)(int)local_28a, (P_00A21A58 *)(int)local_38p);
    func_005D3261(local_18n, (S_005D3261_C *)(int)local_78c, (S_005D3261_10 *)(int)local_38p);
    func_00661AF5((S_005D2B8F_C *)(int)local_78c, (S_005D2B8F_C *)(int)local_58a, (S_00663133_8 *)(int)local_58a);
    func_006616C7((S_005D2B8F_C *)(int)local_78c, (P_009E5084 *)(int)local_94f, (S_006616C7_10 *)(int)(char *)((char *)local_48b + 2));
    *(int *)((char *)local_48b + 2) += local_98->f04;
    *(int *)((char *)local_44b + 2) += local_98->f06;
    *(int *)((char *)local_44b + 6) += local_98->f08;
    local_8i = local_98->f14;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_58a, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58a, (S_00660E0B_8 *)(int)local_58a);
    func_00663133((S_00663133_8 *)(int)local_58a);
    func_006631C7((S_00660E0B_8 *)(int)local_58a);
    if (local_98->f02 < 33) {
        local_14o = (S_005D1B14_8 *)func_00660AC0(0);
        local_14o->f00 = func_00688905(3, D_00B9C70C);
        local_14o->f04 = 8;
        local_14o->f08 = 0;
        local_14o->f0A = 128;
        local_14o->f0C = 32;
        local_14o->f0E = 0;
        if (local_98->f02 < 8) {
            local_14o->f0A -= (8 - local_98->f02) * 16;
        }
        D_00C10118 = func_005D1B14(local_14o, D_00BD27D8 + 112, 12, D_00C10118);
    } else {
        func_00666D40();
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(0, D_00B9C70C));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(1, D_00B9C70C));
        local_7Cf = (S_0057637D_8 *)func_00660AC0(0);
        local_7Cf->f00 = (int *)D_008A1F50;
        local_7Cf->f04 = D_00BD27D8 + 112;
        local_7Cf->f08 = 12;
        local_7Cf->f0C = (S_0057637D_m14 *)func_00666D07();
        local_7Cf->f2C = local_98->f1C;
        D_00C10118 = func_00575F27(local_7Cf, local_98->f02 - 33);
    }
    if (local_98->f02 >= 53) {
        local_98->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_98->f02 == 44) {
            func_005C00C8(local_98->f1A);
        }
        if (local_98->f02 == 31) {
            func_005BFAB7(1);
        }
        if (local_98->f02 == 32) {
            func_005BFBAC(4);
        }
        local_98->f0C += local_98->f0E;
        local_98->f02++;
    }
}

/* @draft 0x00575F27 ff7 func_00575F27 */
S_0044246C_m50 *func_00575F27(S_0057637D_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    arg0->f24 = 0;
    local_4i = func_00575F9F(arg0, local_8a, local_4i, arg1);
    local_4i = func_0057637D(arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x00575F9F ff7 func_00575F9F */
int *func_00575F9F(S_0057637D_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_30k;
    int unused_2Cg;
    int local_28i;
    int local_24g;
    int local_20d;
    s16 local_1Ch;
    s16 local_18c;
    S_00575F9F_m14 *local_14p;
    s16 local_10a;
    S_00575F9F_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_30k = *arg2 & 0xffff;
    local_24g = arg0->f24;
    local_28i = arg0->f2C;
    local_8h = 14 - arg0->f08;
    if (arg3 >= 4) {
        local_4i = (arg3 - 4) * 0xa0a0a;
        if (local_4i > (int)D_00808080) {
            local_4i = (int)D_00808080;
        }
        local_4i = (int)D_00808080 - local_4i | 0x26000000;
    } else {
        local_4i = 0x26808080;
    }
    local_Cj = (S_00575F9F_mC *)((int)arg2 + 4);
    local_14p = (S_00575F9F_m14 *)arg0->f0C;
    for (local_20d = 0; local_20d < local_30k; local_20d++, local_24g++, local_Cj++) {
        *(Block8 *)((char *)arg0 + 180) = *(Block8 *)((char *)arg1 + local_Cj->f00);
        *(Block8 *)((char *)arg0 + 188) = *(Block8 *)((char *)arg1 + local_Cj->f02);
        *(Block8 *)((char *)arg0 + 196) = *(Block8 *)((char *)arg1 + local_Cj->f04);
        *(int *)&local_10a = *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24);
        *(int *)&local_18c = *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 2);
        *(int *)&local_1Ch = *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 4);
        if (!D_00DB2454) {
            *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24) += *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 8);
            *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 2) += *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 10);
            *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 4) += *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 12);
        }
        arg0->fB4 += local_10a;
        arg0->fB6 += local_18c;
        arg0->fB8 += local_1Ch;
        arg0->fBC += local_10a;
        arg0->fBE += local_18c;
        arg0->fC0 += local_1Ch;
        arg0->fC4 += local_10a;
        arg0->fC6 += local_18c;
        arg0->fC8 += local_1Ch;
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 180), (P_00A488B4 *)((int)arg0 + 188), (P_00A488B4 *)((int)arg0 + 196));
        func_006674CD();
        local_14p->f00 = local_14p->f00 & 0xffffff | 0x7000000;
        *(u8 *)((char *)local_14p + 7) = 36;
        local_14p->f04 = local_4i;
        local_14p->f14 = local_Cj->f0C | arg0->f10;
        local_14p->f0C = local_Cj->f08;
        local_14p->f1C = local_Cj->f0E;
        func_00667540((int *)((int)arg0 + 20));
        func_0066752E((int *)((int)arg0 + 28));
        func_00669EEE((S_00669EEE_m64 *)local_14p);
    }
    arg0->f24 = local_24g;
    return (int *)local_Cj;
}

/* @draft 0x0057637D ff7 func_0057637D */
int *func_0057637D(S_0057637D_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_30k;
    int unused_2Cg;
    int local_28i;
    int local_24g;
    int local_20d;
    s16 local_1Ch;
    s16 local_18c;
    S_0057637D_m14 *local_14p;
    s16 local_10a;
    S_0057637D_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_30k = *arg2 & 0xffff;
    local_24g = arg0->f24;
    local_28i = arg0->f2C;
    local_8h = 14 - arg0->f08;
    if (arg3 >= 4) {
        local_4i = (arg3 - 4) * 0xa0a0a;
        if (local_4i > (int)D_00808080) {
            local_4i = (int)D_00808080;
        }
        local_4i = (int)D_00808080 - local_4i | 0x2e000000;
    } else {
        local_4i = 0x2e808080;
    }
    local_Cj = (S_0057637D_mC *)((int)arg2 + 4);
    local_14p = arg0->f0C;
    for (local_20d = 0; local_20d < local_30k; local_20d++, local_24g++, local_Cj++) {
        *(Block8 *)((char *)arg0 + 180) = *(Block8 *)((char *)arg1 + local_Cj->f00);
        *(Block8 *)((char *)arg0 + 188) = *(Block8 *)((char *)arg1 + local_Cj->f02);
        *(Block8 *)((char *)arg0 + 196) = *(Block8 *)((char *)arg1 + local_Cj->f04);
        *(Block8 *)((char *)arg0 + 204) = *(Block8 *)((char *)arg1 + local_Cj->f06);
        *(int *)&local_10a = *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24);
        *(int *)&local_18c = *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 2);
        *(int *)&local_1Ch = *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 4);
        if (!D_00DB2454) {
            *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24) += *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 8);
            *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 2) += *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 10);
            *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 4) += *(s16 *)((char *)D_00B9B510 + local_28i * 576 + local_24g * 24 + 12);
        }
        arg0->fB4 += local_10a;
        arg0->fB6 += local_18c;
        arg0->fB8 += local_1Ch;
        arg0->fBC += local_10a;
        arg0->fBE += local_18c;
        arg0->fC0 += local_1Ch;
        arg0->fC4 += local_10a;
        arg0->fC6 += local_18c;
        arg0->fC8 += local_1Ch;
        arg0->fCC += local_10a;
        arg0->fCE += local_18c;
        arg0->fD0 += local_1Ch;
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 180), (P_00A488B4 *)((int)arg0 + 188), (P_00A488B4 *)((int)arg0 + 196));
        func_006674CD();
        local_14p->f00 = local_14p->f00 & 0xffffff | 0x9000000;
        *(u8 *)((char *)local_14p + 7) = 44;
        local_14p->f04 = local_4i;
        local_14p->f14 = local_Cj->f0C | arg0->f10;
        local_14p->f0C = local_Cj->f08;
        local_14p->f1C = local_Cj->f0E;
        local_14p->f24 = local_Cj->f10;
        func_00667540((int *)((int)arg0 + 20));
        func_006674EE((S_006670D7_8 *)((int)arg0 + 204));
        func_006674FB();
        func_0066752E((int *)((int)arg0 + 28));
        func_00669EEE((S_00669EEE_m64 *)local_14p);
    }
    arg0->f24 = local_24g;
    return (int *)local_Cj;
}

/* @draft 0x005767EA ff7 func_005767EA */
void func_005767EA(void)
{
    int unused_7Cb[2];
    S_005767EA_m74 *local_74g;
    s16 local_70h[2];
    s16 local_6Ch;
    int local_68f;
    int local_64c;
    int local_60d;
    int unused_5Co;
    int local_58o[8];
    int local_38p[4];
    int local_28n[4];
    int local_18o;
    S_005D1B14_8 *local_14;
    int unused_10g[4];

    local_74g = (S_005767EA_m74 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_70h[0] = 0;
    local_70h[1] = 0;
    local_6Ch = -local_74g->f10;
    local_68f = D_00BE3808 - local_74g->f04;
    local_64c = 0;
    local_60d = D_00BE380C - local_74g->f08;
    func_00663370((P_00A21A58 *)(int)&local_68f, (P_00A21A58 *)(int)local_28n);
    local_18o = func_005D31B0((P_00A97BB4 *)D_008A29D8, (P_00A97BB4 *)(int)local_28n, (P_00A21A58 *)(int)local_38p);
    func_005D3261(local_18o, (S_005D3261_C *)(int)local_58o, (S_005D3261_10 *)(int)local_38p);
    func_006617FF((S_005D2B8F_C *)(int)local_58o, (P_009E5084 *)(int)local_70h, (P_00BADF18 *)(int)local_70h);
    local_70h[0] += local_74g->f04;
    local_70h[1] += local_74g->f06;
    local_6Ch += local_74g->f08;
    func_005D2AB4((P_009E5084 *)(int)local_70h, local_74g->f14, 0);
    local_14 = (S_005D1B14_8 *)func_00660AC0(0);
    local_14->f00 = func_00688905(4, D_00B9C70C);
    local_14->f04 = 136;
    local_14->f08 = 0;
    local_14->f0A = 0;
    local_14->f0C = 0;
    local_14->f0E = 0;
    if (local_74g->f02 < 8) {
        local_14->f0A = (8 - local_74g->f02) * 512;
    } else if (local_74g->f02 >= 43) {
        local_14->f0A = (local_74g->f02 - 43) * 512;
    }
    if (local_14->f0A > 0x1000) {
        local_14->f0A = 0x1000;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_74g->f02 >= 51) {
        local_74g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_74g->f02++;
    }
}

/* @draft 0x005769F4 ff7 func_005769F4 */
void func_005769F4(void)
{
    S_005769F4_m8 *local_8a;
    S_005769F4_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8a = (S_005769F4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_8a->f02 == D_008A29F8[local_8a->f1A] && local_8a->f1A < 4) {
            local_4i = (S_005769F4_m4 *)(func_005BEBC0((int)func_00576B46) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f0C = local_8a->f1A * 0x400;
            local_4i->f0E = 128;
            local_4i->f10 = local_8a->f10;
            local_4i->f12 = (local_8a->f12 >> 1) + (local_8a->f12 >> 2);
            local_4i->f14 = local_8a->f14;
            local_4i->f16 = local_8a->f12 >> 3;
            local_4i->f18 = 24 - D_008A29F8[local_8a->f1A] + 26;
            local_4i->f1A = local_8a->f1A;
            local_8a->f1A++;
        }
        if (local_8a->f1A >= 4) {
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}

/* @draft 0x00576B46 ff7 func_00576B46 */
void func_00576B46(void)
{
    s16 local_9Ck[2];
    s16 local_98i;
    S_00576B46_m94 *local_94f;
    s16 local_90f[2];
    s16 local_8Cj;
    int local_88d;
    int local_84e;
    int local_80f;
    int unused_7Cm;
    int local_78c[8];
    int local_58d[4];
    int local_48a[1];
    int local_44b[2];
    int unused_3Co;
    int local_38[4];
    int local_28a[4];
    int local_18n;
    S_005D1B14_8 *local_14o;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_94f = (S_00576B46_m94 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_9Ck[0] = 0;
    local_9Ck[1] = 0;
    local_98i = local_94f->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_9Ck, (S_00663133_8 *)(int)local_58d);
    local_90f[0] = 0;
    local_90f[1] = -local_94f->f12;
    local_8Cj = -local_94f->f10;
    func_006617FF((S_005D2B8F_C *)(int)local_58d, (P_009E5084 *)(int)local_90f, (P_00BADF18 *)(int)local_90f);
    local_88d = D_00BE3808 - local_94f->f04;
    local_84e = 0;
    local_80f = D_00BE380C - local_94f->f08;
    func_00663370((P_00A21A58 *)(int)&local_88d, (P_00A21A58 *)(int)local_28a);
    local_18n = func_005D31B0((P_00A97BB4 *)D_008A29E8, (P_00A97BB4 *)(int)local_28a, (P_00A21A58 *)(int)local_38);
    func_005D3261(local_18n, (S_005D3261_C *)(int)local_78c, (S_005D3261_10 *)(int)local_38);
    func_00661AF5((S_005D2B8F_C *)(int)local_78c, (S_005D2B8F_C *)(int)local_58d, (S_00663133_8 *)(int)local_58d);
    func_006616C7((S_005D2B8F_C *)(int)local_78c, (P_009E5084 *)(int)local_90f, (S_006616C7_10 *)(int)(char *)((char *)local_48a + 2));
    *(int *)((char *)local_48a + 2) += local_94f->f04;
    *(int *)((char *)local_44b + 2) += local_94f->f06;
    *(int *)((char *)local_44b + 6) += local_94f->f08;
    local_8i = local_94f->f14;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_58d, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58d, (S_00660E0B_8 *)(int)local_58d);
    func_00663133((S_00663133_8 *)(int)local_58d);
    func_006631C7((S_00660E0B_8 *)(int)local_58d);
    local_14o = (S_005D1B14_8 *)func_00660AC0(0);
    local_14o->f00 = func_00688905(2, D_00B9C70C);
    local_14o->f04 = 8;
    local_14o->f08 = 0;
    local_14o->f0A = 128;
    local_14o->f0C = 32;
    local_14o->f0E = 0;
    if (local_94f->f02 < 8) {
        local_14o->f0A -= (8 - local_94f->f02) * 16;
    } else if (local_94f->f02 >= local_94f->f18 - 8) {
        local_14o->f0A -= (local_94f->f02 - (local_94f->f18 - 8)) * 16;
    }
    D_00C10118 = func_005D1B14(local_14o, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_94f->f02 >= local_94f->f18) {
        local_94f->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_94f->f02 >= local_94f->f18 - 17) {
            local_94f->f0C += local_94f->f0E;
            local_94f->f12 += local_94f->f16;
        }
        local_94f->f02++;
    }
}
