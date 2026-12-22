#include "game.h"

/* @draft 0x00578490 ff7 func_00578490 */
void func_00578490(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B9F77C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008A32C0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/debaria", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B9F77C, local_18e);
    }
}

/* @draft 0x00578520 ff7 func_00578520 */
void func_00578520(int arg0, int arg1)
{
    func_00578490();
    func_0057853A(arg0, arg1);
}

/* @draft 0x0057853A ff7 func_0057853A */
void func_0057853A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFCAE(arg0, arg1, 3, (int)func_0057857D);
    D_00B9F778 = 0;
}

/* @draft 0x0057857D ff7 func_0057857D */
void func_0057857D(int arg0)
{
    S_0057857D_m14 *local_14i;
    S_0057857D_m10 *local_10d;
    int local_Cf;
    P_00A21A58 *local_8f;
    int local_4i;

    local_14i = (S_0057857D_m14 *)(func_005BEBC0((int)func_0057943D) * 32 + (int)&D_00BECDC8[0].f00);
    local_10d = (S_0057857D_m10 *)(func_005BEBC0((int)func_00578A87) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_14i + 4));
    *(Block8 *)((char *)local_10d + 4) = *(Block8 *)((char *)local_14i + 4);
    local_10d->f0C = D_00BD2828[arg0].f160;
    local_14i->f0C = local_10d->f0C;
    local_4i = D_00BD2828[arg0].f12 + 224;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_10d->f0E = local_4i;
    local_14i->f0E = local_4i;
    local_14i->f0E += 250;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_Cf = local_4i << 12;
    local_14i->f10 = local_Cf / 375;
    local_10d->f10 = local_Cf / 500;
    local_10d->f12 = arg0;
    local_10d->f14 = D_00B9F778;
    D_00B9F778++;
    local_8f = func_00660AC0(0);
    local_8f->f00 = (int)D_008A2C60;
    local_8f->f2C = (S_0049B6C8_m4 *)local_10d->f14;
    func_0057871A(local_8f);
    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_14i + 4)), 127);
}

/* @draft 0x0057871A ff7 func_0057871A */
void func_0057871A(P_00A21A58 *arg0)
{
    int local_8a;
    S_00578766_m4 *local_4i;

    local_8a = arg0->f00 + 4;
    local_4i = (S_00578766_m4 *)(local_8a + *(int *)arg0->f00);
    arg0->f24 = 0;
    local_4i++;
    local_4i = func_00578766(arg0, local_8a, (int *)local_4i);
}

/* @draft 0x00578766 ff7 func_00578766 */
S_00578766_m4 *func_00578766(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int local_24g;
    int local_20d;
    int local_1Ch;
    int local_18c;
    S_00578766_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_00578766_m4 *local_4i;

    local_30k = *arg2;
    local_1Ch = arg0->f24;
    local_28i = 12;
    local_2Ck = (int)arg0->f2C;
    local_4i = (S_00578766_m4 *)((int)arg2 + 4);
    local_24g = 0x61a8;
    for (local_18c = 0; local_18c < local_30k; local_18c++) {
        local_14p = (S_00578766_m14 *)(arg1 + local_4i->f00);
        local_8h = local_14p->f00;
        local_Cj = local_14p->f02;
        local_10a = local_14p->f04;
        local_14p = (S_00578766_m14 *)(arg1 + local_4i->f02);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_00578766_m14 *)(arg1 + local_4i->f04);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_8h /= 3;
        local_Cj /= 3;
        local_10a /= 3;
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24) = local_8h;
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 2) = local_Cj;
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 4) = local_10a;
        local_10a = local_10a * local_10a / local_24g;
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 6) = 10 - local_10a;
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 14) = 0;
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 12) = 0;
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 10) = 0;
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 8) = 0;
        local_20d = rand();
        if (local_20d & 0x800) {
            *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 16) = (local_20d & 7) * 12;
        } else {
            *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 16) = -((local_20d & 7) * 12);
        }
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 18) = 0;
        if (local_20d & 0x204080) {
            *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 20) = (local_20d >> 3 & 7) * 12;
        } else {
            *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 20) = -((local_20d >> 3 & 7) * 12);
        }
        *(s16 *)((char *)D_00B9C778 + local_2Ck * 1536 + local_1Ch * 24 + 22) = (local_10a + 8) * ((local_20d & 3) + 8);
        local_1Ch++;
        *(int *)&local_4i += 20;
    }
    arg0->f24 = local_1Ch;
    return local_4i;
}

/* @draft 0x00578A87 ff7 func_00578A87 */
void func_00578A87(void)
{
    s16 local_4Cm[2];
    s16 local_48h;
    S_00578A87_m44 *local_44e;
    s16 local_40[2];
    s16 local_3Ch;
    S_00578C9B_8 *local_38b;
    int local_34a[4];
    int local_24n[1];
    int local_20[2];
    int unused_18g[6];

    local_44e = (S_00578A87_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662E1F(0, 0, 0);
    local_38b = (S_00578C9B_8 *)func_00660AC0(0);
    local_38b->f00 = (int *)D_008A2C60;
    local_38b->f04 = D_00BD27D8 + 112;
    local_38b->f08 = 12;
    local_38b->f0C = (S_00669EEE_m64 *)func_00666D07();
    local_38b->f2C = local_44e->f14;
    local_4Cm[0] = 0;
    local_4Cm[1] = local_44e->f0C;
    local_48h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cm, (S_00663133_8 *)(int)local_34a);
    local_40[0] = 0;
    local_40[1] = 0;
    local_3Ch = -local_44e->f0E;
    func_006616C7((S_005D2B8F_C *)(int)local_34a, (P_009E5084 *)(int)local_40, (S_006616C7_10 *)(int)(char *)((char *)local_24n + 2));
    *(int *)((char *)local_24n + 2) += local_44e->f04;
    *(int *)((char *)local_20 + 2) += local_44e->f06;
    *(int *)((char *)local_20 + 6) += local_44e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34a, (S_00660E0B_8 *)((int)local_38b + 48));
    local_38b->f74 = local_44e->f10;
    local_38b->f70 = local_38b->f74;
    local_38b->f6C = local_38b->f70;
    func_00662E50((S_005D2B8F_C *)((int)local_38b + 48), (P_00A97BB4 *)((int)local_38b + 108));
    D_00C10118 = func_00578C35(local_38b, local_44e->f02);
    if (local_44e->f02 >= 30) {
        local_44e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_44e->f02 == 22) {
            func_005C00C8(local_44e->f12);
        }
        local_44e->f02++;
    }
}

/* @draft 0x00578C35 ff7 func_00578C35 */
S_0044246C_m50 *func_00578C35(S_00578C9B_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    arg0->f24 = 0;
    local_4i += 2;
    local_4i = func_00578C9B(arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x00578C9B ff7 func_00578C9B */
int *func_00578C9B(S_00578C9B_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int unused_20a;
    int local_1Ch;
    int local_18b;
    int local_14p;
    S_00669EEE_m64 *local_10a;
    S_00578C9B_mC *local_Cj;
    int local_8h;
    int unused_4m;

    local_2C = *arg2;
    local_1Ch = arg0->f24;
    local_24f = arg0->f2C;
    local_8h = 14 - arg0->f08;
    local_14p = arg0->f6C;
    local_Cj = (S_00578C9B_mC *)((int)arg2 + 4);
    local_10a = arg0->f0C;
    for (local_18b = 0; local_18b < local_2C; local_18b++, local_1Ch++, *(int *)&local_Cj += 20) {
        if (*(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 14) >= 18) {
            continue;
        }
        if (*(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 6) >= arg3) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 180) = *(Block8 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24);
        *(Block8 *)((char *)arg0 + 148) = *(Block8 *)((char *)arg1 + local_Cj->f00);
        arg0->f94 -= arg0->fB4;
        arg0->f96 -= arg0->fB6;
        arg0->f98 -= arg0->fB8;
        *(Block8 *)((char *)arg0 + 156) = *(Block8 *)((char *)arg1 + local_Cj->f02);
        arg0->f9C -= arg0->fB4;
        arg0->f9E -= arg0->fB6;
        arg0->fA0 -= arg0->fB8;
        *(Block8 *)((char *)arg0 + 164) = *(Block8 *)((char *)arg1 + local_Cj->f04);
        arg0->fA4 -= arg0->fB4;
        arg0->fA6 -= arg0->fB6;
        arg0->fA8 -= arg0->fB8;
        arg0->f60 = arg0->fB4;
        arg0->f64 = arg0->fB6;
        arg0->f68 = arg0->fB8;
        if (*(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 6) < arg3) {
            arg0->f68 += *(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 18);
            if (!D_00DB2454) {
                *(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 8) += *(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 16);
                *(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 12) += *(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 20);
                *(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 18) += *(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 22);
                (*(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 14))++;
            }
        }
        func_005791C7((S_005791C7_8 *)((int)&D_00B9C778[0].f08 + local_24f * 0x600 + local_1Ch * 24), (S_005791C7_C *)((int)arg0 + 78), (int)arg0 + 108);
        func_00661945((S_005D2B8F_C *)((int)arg0 + 48), (char *)((int)arg0 + 78), (S_00660E0B_8 *)((int)arg0 + 78));
        func_00663133((S_00663133_8 *)((int)arg0 + 78));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 78));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 148), (P_00A488B4 *)((int)arg0 + 156), (P_00A488B4 *)((int)arg0 + 164));
        func_006674CD();
        local_10a->f00 = local_10a->f00 & 0xffffff | 0x6000000;
        local_10a->f07 = 48;
        local_28h = D_008A3AE0[*(s16 *)((char *)D_00B9C778 + local_24f * 1536 + local_1Ch * 24 + 14)];
        func_00667540((int *)((int)arg0 + 20));
        func_0066752E((int *)((int)arg0 + 28));
        func_0066BDE1((S_0066BCF7_8 *)((int)local_Cj + 8), (S_0066BCF7_8 *)((int)local_Cj + 12), (S_0066BCF7_8 *)((int)local_Cj + 16), local_28h, (P_00A76A28 *)((int)local_10a + 4), (P_00A76A28 *)((int)local_10a + 12), (P_00A76A28 *)((int)local_10a + 20));
        local_10a->f07 = 50;
        func_00669EEE(local_10a);
    }
    arg0->f24 = local_1Ch;
    return (int *)local_Cj;
}

/* @draft 0x005791C7 ff7 func_005791C7 */
void func_005791C7(S_005791C7_8 *arg0, S_005791C7_C *arg1, int arg2)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_4i = func_005793B2(arg0->f00);
    local_Ch = func_005793B2(arg0->f02);
    local_14e = func_005793B2(arg0->f04);
    local_8g = func_00579324(arg0->f00);
    local_10c = -func_00579324(arg0->f02);
    local_18g = func_00579324(arg0->f04);
    local_1Cl = local_14e * local_10c >> 12;
    local_20k = local_18g * local_10c >> 12;
    arg1->f00 = local_14e * local_Ch >> 12;
    arg1->f06 = (local_18g * local_4i >> 12) - (local_1Cl * local_8g >> 12);
    arg1->f0C = (local_18g * local_8g >> 12) + (local_1Cl * local_4i >> 12);
    arg1->f02 = -local_18g * local_Ch >> 12;
    arg1->f08 = (local_14e * local_4i >> 12) + (local_20k * local_8g >> 12);
    arg1->f0E = (local_14e * local_8g >> 12) - (local_20k * local_4i >> 12);
    arg1->f04 = -local_10c;
    arg1->f0A = -local_Ch * local_8g >> 12;
    arg1->f10 = local_Ch * local_4i >> 12;
}

/* @draft 0x00579324 ff7 func_00579324 */
int func_00579324(int arg0)
{
    arg0 &= 0xfff;
    return arg0 < 0x800 ? (s16)(arg0 < 0x400 ? D_008A32D8[arg0] : D_008A32D8[0x800 - arg0]) : arg0 < 0xc00 ? -D_008A22D8[arg0] : -D_008A32D8[0x1000 - arg0];
}

/* @draft 0x005793B2 ff7 func_005793B2 */
int func_005793B2(int arg0)
{
    arg0 &= 0xfff;
    return arg0 < 0x800 ? arg0 < 0x400 ? D_008A32D8[0x400 - arg0] : -D_008A2AD8[arg0] : arg0 < 0xc00 ? -D_008A32D8[0xc00 - arg0] : D_008A1AD8[arg0];
}

/* @draft 0x0057943D ff7 func_0057943D */
void func_0057943D(void)
{
    s16 local_64j[2];
    s16 local_60h;
    S_0057943D_m5C *local_5Ci;
    s16 local_58d[2];
    s16 local_54a;
    int unused_50k[8];
    int local_30n[10];
    S_005D1B14_8 *local_8h;
    s16 local_4i;

    local_5Ci = (S_0057943D_m5C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_64j[0] = 0;
    local_64j[1] = local_5Ci->f0C;
    local_60h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_64j, (S_00663133_8 *)(int)local_30n);
    local_58d[0] = 0;
    local_58d[1] = 0;
    local_54a = -local_5Ci->f0E;
    func_006617FF((S_005D2B8F_C *)(int)local_30n, (P_009E5084 *)(int)local_58d, (P_00BADF18 *)(int)local_58d);
    local_58d[0] += local_5Ci->f04;
    local_58d[1] += local_5Ci->f06;
    local_54a += local_5Ci->f08;
    switch (local_5Ci->f02) {
    case 0:
        local_4i = local_5Ci->f10 >> 1;
        break;
    case 1:
    case 2:
        local_4i = local_5Ci->f10;
        break;
    case 3:
        local_4i = local_5Ci->f10 >> 1;
        break;
    default:
        local_4i = 0;
    }
    func_005D2AB4((P_009E5084 *)(int)local_58d, local_4i, 0);
    local_8h = (S_005D1B14_8 *)func_00660AC0(0);
    local_8h->f00 = func_00688905(0, D_00B9F77C);
    local_8h->f04 = 136;
    local_8h->f08 = 0;
    local_8h->f0A = 0;
    local_8h->f0C = 0;
    local_8h->f0E = 0;
    D_00C10118 = func_005D1B14(local_8h, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_5Ci->f02 >= 3) {
        local_5Ci->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_5Ci->f02 == 1) {
            func_005BFAB7(1);
        }
        if (local_5Ci->f02 == 2) {
            func_005BFBAC(1);
        }
        local_5Ci->f02++;
    }
}
