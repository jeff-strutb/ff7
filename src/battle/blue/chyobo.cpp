#include "game.h"

/* @draft 0x0055FD40 ff7 func_0055FD40 */
void func_0055FD40(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B65680) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089EA30;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/chyobo", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B65680, local_18e);
    }
}

/* @draft 0x0055FDD0 ff7 func_0055FDD0 */
int func_0055FDD0(int arg0, int arg1)
{
    func_0055FD40();
    func_0055FE0C(arg0, arg1, 0);
    return 0;
}

/* @draft 0x0055FDEE ff7 func_0055FDEE */
int func_0055FDEE(int arg0, int arg1)
{
    func_0055FD40();
    func_0055FE0C(arg0, arg1, 1);
    return 0;
}

/* @draft 0x0055FE0C ff7 func_0055FE0C */
void func_0055FE0C(int arg0, int arg1, int arg2)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    if (arg2) {
        func_005BEBC0((int)func_0056094B);
    } else {
        func_005BEBC0((int)func_0055FE62);
    }
    D_00B65660 = arg0;
    D_00B65664 = arg1;
}

/* @draft 0x0055FE62 ff7 func_0055FE62 */
void func_0055FE62(void)
{
    S_0055FE62_m20 *local_20h;
    S_0055FE62_m1C *local_1Ci;
    int local_18d;
    int local_14c;
    int local_10a;
    int local_Cj;
    s16 local_8i[4];

    local_10a = 0;
    for (local_14c = 0; local_10a < 10; local_10a++) {
        if (D_00B65660 & 1 << local_10a) {
            local_14c++;
            if (local_14c == 1) {
                local_18d = local_10a;
            }
        }
    }
    local_20h = (S_0055FE62_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20h->f00 = 0xffff;
    local_20h = (S_0055FE62_m20 *)(func_005BEBC0((int)func_0056002E) * 32 + (int)&D_00BECDC8[0].f00);
    if (local_14c == 1) {
        func_005D2D70(local_18d, D_00BD2828[local_18d].f2B, (P_00BADF18 *)((int)local_20h + 4));
        func_005D2D70(local_18d, D_00BD2828[local_18d].f35, (P_00BADF18 *)(int)local_8i);
        local_20h->f06 = local_8i[1] - 448;
        local_Cj = 0x460;
        local_1Ci = (S_0055FE62_m1C *)(func_005BEBC0((int)func_0056017D) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_1Ci + 4) = *(Block8 *)((char *)local_20h + 4);
        local_1Ci->f10 = local_Cj;
    } else {
        func_005BFE39(D_00B65660, (S_005BFE39_C *)((int)local_20h + 4));
        local_20h->f06 = 0xf9e0;
        local_Cj = 0xa80;
        local_1Ci = (S_0055FE62_m1C *)(func_005BEBC0((int)func_00560455) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_1Ci + 4) = *(Block8 *)((char *)local_20h + 4);
        local_1Ci->f10 = local_Cj;
    }
    local_20h->f06 -= 672;
    local_20h->f0C = D_00BD2828[D_00B65664].f160 + 0x800 & 0xfff;
    local_20h->f16 = 42;
}

/* @draft 0x0056002E ff7 func_0056002E */
void func_0056002E(void)
{
    S_0056002E_mC *local_Cb;
    int local_8;
    S_004FAA1C_m14 *local_4i;

    local_Cb = (S_0056002E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_Cb->f02 == 1) {
        local_4i = func_005BFA10(1);
        *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_Cb + 4);
        local_4i->f10 = local_Cb->f0C;
        func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_Cb + 4)), 415);
    } else if (local_Cb->f02 == 42) {
        func_005BFA10(2);
    }
    if (local_Cb->f02 >= 1 && local_Cb->f02 < 17) {
        D_00BD7A54 += local_Cb->f16;
    }
    if (local_Cb->f02 >= 42 && local_Cb->f02 < 58) {
        D_00BD7A54 -= local_Cb->f16;
    }
    if (local_Cb->f02 == 54) {
        for (local_8 = 0; local_8 < 10; local_8++) {
            if (D_00B65660 & 1 << local_8) {
                func_005C00C8(local_8);
            }
        }
    }
    if (local_Cb->f02 >= 60) {
        local_Cb->f00 = 0xffff;
    }
    local_Cb->f02++;
}

/* @draft 0x0056017D ff7 func_0056017D */
void func_0056017D(void)
{
    S_0056017D_m14 *local_14i;
    S_0056017D_m10 *local_10d;
    int unused_C;
    int local_8f;
    int local_4i;

    local_14i = (S_0056017D_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_14i->f02 == 17) {
        local_8f = 0xaaa;
        for (local_4i = 0; local_4i < 8; local_4i++) {
            local_10d = (S_0056017D_m10 *)(func_005BEBC0((int)func_0056026C) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10d + 4) = *(Block8 *)((char *)local_14i + 4);
            local_10d->f0C = local_4i * 512;
            local_10d->f0E = 85;
            local_10d->f10 = local_8f;
            local_10d->f14 = local_14i->f10;
        }
        func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_14i + 4)), 414);
    }
    if (local_14i->f02 >= 60) {
        local_14i->f00 = 0xffff;
    }
    local_14i->f02++;
}

/* @draft 0x0056026C ff7 func_0056026C */
void func_0056026C(void)
{
    int local_48j[4];
    int local_38g[1];
    int local_34i[2];
    int unused_2Ce;
    S_0056026C_m28 *local_28g;
    s16 local_24d[2];
    s16 local_20e;
    s16 local_1Cf[2];
    s16 local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int unused_8k;
    u8 local_4i;

    local_28g = (S_0056026C_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Cf[0] = 0;
    local_1Cf[1] = local_28g->f0C;
    local_18p = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cf, (S_00663133_8 *)(int)local_48j);
    local_24d[0] = 0;
    local_24d[1] = 0;
    local_20e = local_28g->f14;
    func_006616C7((S_005D2B8F_C *)(int)local_48j, (P_009E5084 *)(int)local_24d, (S_006616C7_10 *)(int)(char *)((char *)local_38g + 2));
    *(int *)((char *)local_38g + 2) += local_28g->f04;
    *(int *)((char *)local_34i + 2) += local_28g->f06;
    *(int *)((char *)local_34i + 6) += local_28g->f08;
    local_Cj = local_28g->f10;
    local_10n = local_Cj;
    local_14a = local_10n;
    func_00662E50((S_005D2B8F_C *)(int)local_48j, (P_00A97BB4 *)(int)&local_14a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48j, (S_00660E0B_8 *)(int)local_48j);
    func_00663133((S_00663133_8 *)(int)local_48j);
    func_006631C7((S_00660E0B_8 *)(int)local_48j);
    if (local_28g->f02 < 8) {
        local_4i = local_28g->f02 * 13;
    } else if (local_28g->f02 >= 21) {
        local_4i = 104 - (local_28g->f02 - 21) * 13;
    } else {
        local_4i = 104;
    }
    D_0089EAA2 = local_4i;
    D_0089EAA1 = D_0089EAA2;
    D_0089EAA0 = D_0089EAA1;
    D_0089EA98 = func_00688985(0, D_00B65680);
    D_0089EA9C = func_00688945(0, D_00B65680);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EA98, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_28g->f02 >= 29) {
        local_28g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_28g->f0C += local_28g->f0E;
        local_28g->f02++;
    }
}

/* @draft 0x00560455 ff7 func_00560455 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00560455(void)
{
    S_00560455_m44 *local_44i;
    int local_40k;
    int local_3Ck;
    int local_38h;
    int local_34f;
    S_00560455_m30 *local_30g;
    int local_2Cg;
    int local_28e;
    int unused_24n[2];
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_40k = 0;
    local_3Ck = 0;
    local_38h = 0x1000;
    memset((char *)(int)&local_34f, 0, 4);
    local_44i = (S_00560455_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_44i->f02 >= 17 && local_44i->f02 <= 20) {
        local_18p = 0xaaa;
        for (local_14a = 0; local_14a < 18; local_14a++) {
            local_30g = (S_00560455_m30 *)(func_005BEBC0((int)func_005606B1) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_30g + 4) = *(Block8 *)((char *)local_44i + 4);
            local_10n = rand() % 0x1000 - 0x800;
            local_Cj = 0;
            local_8h = rand() % 0x1000 - 0x800;
            func_00663370((P_00A21A58 *)(int)&local_10n, (P_00A21A58 *)(int)&local_10n);
            local_30g->f14 = func_005D31B0((P_00A97BB4 *)(int)&local_40k, (P_00A97BB4 *)(int)&local_10n, (P_00A21A58 *)(int)&local_2Cg);
            if (local_28e < 0) {
                local_30g->f14 = -local_30g->f14;
            }
            local_30g->f16 = 0;
            local_1Cf = local_44i->f10 + rand() % 448;
            local_30g->f0C = local_30g->f04 + (local_1Cf * local_10n >> 12);
            local_30g->f0E = 0;
            local_30g->f10 = local_30g->f08 + (local_1Cf * local_8h >> 12);
            local_30g->f0C = (local_30g->f0C - local_30g->f04) / 16;
            local_30g->f0E = -(rand() % 60 + 250);
            local_30g->f10 = (local_30g->f10 - local_30g->f08) / 16;
            local_30g->f18 = local_18p;
            local_30g->f1C = -local_30g->f06 / 24;
        }
    }
    if (local_44i->f02 == 17) {
        func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_44i + 4)), 414);
    }
    if (local_44i->f02 >= 60) {
        local_44i->f00 = 0xffff;
    }
    local_44i->f02++;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005606B1 ff7 func_005606B1 */
void func_005606B1(void)
{
    int local_48j[4];
    int local_38g[2];
    int local_30i[2];
    int unused_28p[2];
    S_005606B1_m20 *local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int unused_8k;
    u8 local_4i;

    local_20d = (S_005606B1_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_20d->f14;
    local_18c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_48j);
    *(int *)((char *)local_38g + 2) = local_20d->f04;
    *(int *)((char *)local_38g + 6) = local_20d->f06;
    *(int *)((char *)local_30i + 2) = local_20d->f08;
    local_Cj = local_20d->f18;
    local_10a = local_Cj;
    local_14p = local_10a;
    func_00662E50((S_005D2B8F_C *)(int)local_48j, (P_00A97BB4 *)(int)&local_14p);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48j, (S_00660E0B_8 *)(int)local_48j);
    func_00663133((S_00663133_8 *)(int)local_48j);
    func_006631C7((S_00660E0B_8 *)(int)local_48j);
    if (local_20d->f02 < 6) {
        local_4i = local_20d->f02 * 17;
    } else if (local_20d->f02 >= 21) {
        local_4i = 104 - (local_20d->f02 - 21) * 13;
    } else {
        local_4i = 104;
    }
    D_0089EAB2 = local_4i;
    D_0089EAB1 = D_0089EAB2;
    D_0089EAB0 = D_0089EAB1;
    D_0089EAA8 = func_00688985(0, D_00B65680);
    D_0089EAAC = func_00688945(0, D_00B65680);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EAA8, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20d->f02 >= 29) {
        local_20d->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20d->f04 += local_20d->f0C;
        local_20d->f06 += local_20d->f0E;
        local_20d->f08 += local_20d->f10;
        local_20d->f0E += local_20d->f1C;
        local_20d->f1C -= local_20d->f1C >> 4;
        local_20d->f14 += local_20d->f16;
        if (local_20d->f06 >= 0) {
            local_20d->f0E = -(rand() % 80 + 250);
            local_20d->f1C = local_20d->f1C + rand() % 50;
            local_20d->f16 = rand() % 48 + 16;
            if (local_20d->f14 < 0) {
                local_20d->f16 = -local_20d->f16;
            }
        }
        local_20d->f02++;
    }
}

/* @draft 0x0056094B ff7 func_0056094B */
void func_0056094B(void)
{
    S_0056094B_m48 *local_48j;
    int local_44h[8];
    s16 *local_24f;
    int unused_20p;
    int local_1Ch;
    int local_18c;
    int unused_14k;
    s16 local_10n[2];
    s16 local_Ck;
    s16 local_8i[4];

    local_18c = 0;
    for (local_1Ch = 0; local_18c < 10; local_18c++) {
        if (D_00B65660 & 1 << local_18c) {
            local_1Ch++;
            if (local_1Ch == 1) {
                D_00B65648 = local_18c;
            }
        }
    }
    local_24f = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *local_24f = 0xffff;
    local_48j = (S_0056094B_m48 *)(func_005BEBC0((int)func_00560BA2) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B65664, D_00BD2828[D_00B65664].f2B, (P_00BADF18 *)((int)local_48j + 4));
    func_005D2D70(D_00B65664, D_00BD2828[D_00B65664].f35, (P_00BADF18 *)(int)local_8i);
    local_48j->f06 = local_8i[1] - 448;
    local_48j->f06 -= 672;
    local_48j->f14 = D_00BD2828[D_00B65664].f160;
    local_48j->f18 = 0x460;
    local_48j->f1A = 42;
    local_48j->f1C = 0;
    local_48j->f1E = 99;
    func_005D2D70(D_00B65648, D_00BD2828[D_00B65648].f35, (P_00BADF18 *)&D_00B65678);
    if (D_00B6567A >= 0) {
        D_00B6567A = 0xff9c;
    }
    if (D_00B65664 != D_00B65648) {
        D_00B65650 = D_00B65678 - local_48j->f04;
        D_00B65654 = 0;
        D_00B65658 = D_00B6567C - local_48j->f08;
        func_00663370((P_00A21A58 *)&D_00B65650, (P_00A21A58 *)&D_00B65650);
    } else {
        local_10n[0] = 0;
        local_10n[1] = local_48j->f14;
        local_Ck = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_10n, (S_00663133_8 *)(int)local_44h);
        func_00661763((S_005D2B8F_C *)(int)local_44h, (P_00A21A58 *)D_0089EA58, (S_00661763_10 *)&D_00B65650);
    }
    D_00B65670 = 90;
    local_10n[0] = 0;
    local_10n[1] = local_48j->f14;
    local_Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_10n, (S_00663133_8 *)(int)local_44h);
    func_00661763((S_005D2B8F_C *)(int)local_44h, (P_00A21A58 *)&D_0089EA68, (S_00661763_10 *)&D_0089EA68);
}

/* @draft 0x00560BA2 ff7 func_00560BA2 */
void func_00560BA2(void)
{
    S_00560BA2_m54 *local_54j;
    int unused_50c[8];
    S_00560BA2_m30 *local_30i;
    int local_2Ci;
    int unused_28o;
    int local_24e;
    int local_20b;
    int unused_1Cp[2];
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    S_004FAA1C_m14 *local_4i;

    local_54j = (S_00560BA2_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    switch (local_54j->f1C) {
    case 0:
        local_4i = func_005BFA10(1);
        *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_54j + 4);
        local_4i->f10 = local_54j->f14;
        local_54j->f1C = 1;
        func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_54j + 4)), 417);
        break;
    case 1:
        local_54j->f06 += local_54j->f1A;
        if (local_54j->f02 >= 17) {
            local_54j->f0C = D_00B65670 * D_00B65650 >> 12;
            local_54j->f0E = 0xfed4;
            local_54j->f10 = D_00B65670 * D_00B65658 >> 12;
            local_54j->f12 = 68;
            D_00B65670 += 20;
            local_54j->f1C = 2;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_54j + 4)), 415);
        }
        break;
    case 2:
        if (local_54j->f06 < 0) {
            local_54j->f04 += local_54j->f0C;
            local_54j->f06 += local_54j->f0E;
            local_54j->f08 += local_54j->f10;
            local_54j->f0E += local_54j->f12;
            local_54j->f12 -= local_54j->f12 >> 4;
            if (local_54j->f06 > 0) {
                local_54j->f06 = 0;
            }
        } else {
            if (D_00B65648 == D_00B65664) {
                func_005D2D70(D_00B65648, D_00BD2828[D_00B65648].f35, (P_00BADF18 *)&D_00B65678);
            }
            local_2Ci = func_00561A8F(0, -380, 96, 0);
            local_2Ci *= D_00B65670 * 2;
            local_2Ci *= local_2Ci;
            local_14a = D_00B65678 - local_54j->f04;
            local_10n = 0;
            local_Cj = D_00B6567C - local_54j->f08;
            local_20b = func_00663370((P_00A21A58 *)(int)&local_14a, (P_00A21A58 *)(int)&local_14a);
            D_00B65650 = local_14a;
            D_00B65654 = local_10n;
            D_00B65658 = local_Cj;
            D_00B6565C = local_8h;
            if (local_20b > local_2Ci) {
                local_54j->f0C = D_00B65670 * local_14a >> 12;
                local_54j->f0E = 0xfe84;
                local_54j->f10 = D_00B65670 * local_Cj >> 12;
                local_54j->f12 = 96;
                local_54j->f06 += local_54j->f0E;
                local_54j->f0E += local_54j->f12;
                D_00B65670 += 20;
                func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_54j + 4)), 153);
            } else {
                local_2Ci = func_00561A8F(0, -0x708, 220, D_00B6567A);
                if (!local_2Ci) {
                    local_2Ci = 1;
                }
                local_24e = func_006631F6(local_20b) / local_2Ci;
                if (local_24e <= 0) {
                    local_20b = 2;
                }
                local_54j->f0C = local_24e * local_14a >> 12;
                local_54j->f0E = 0xf8f8;
                local_54j->f10 = local_24e * local_Cj >> 12;
                local_54j->f12 = 220;
                local_54j->f06 += local_54j->f0E;
                local_54j->f0E += local_54j->f12;
                local_54j->f1C = 3;
                func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_54j + 4)), 425);
            }
        }
        break;
    case 3:
        if (local_54j->f06 < D_00B6567A || local_54j->f0E < 0) {
            local_54j->f04 += local_54j->f0C;
            local_54j->f06 += local_54j->f0E;
            local_54j->f08 += local_54j->f10;
            local_54j->f0E += local_54j->f12;
            local_54j->f12 -= local_54j->f12 >> 4;
            if (local_54j->f06 > D_00B6567A) {
                local_54j->f06 = D_00B6567A;
            }
        } else {
            D_00B65668 = rand() % 66 + 132;
            local_20b = D_00B65650 * D_0089EA68 + (D_00B65654 + D_0089EA6C) + D_00B65658 * D_0089EA70;
            if (local_20b < 0) {
                D_00B65668 = -D_00B65668;
            }
            D_00B6566C = (rand() % 24 + 48) * (rand() % 2 - 1);
            local_20b = rand() % 80 + 160;
            local_54j->f0C = local_20b * D_00B65650 >> 12;
            local_54j->f0E = -(rand() % 120 + 400);
            local_54j->f10 = local_20b * D_00B65658 >> 12;
            local_54j->f12 = rand() % 40 + 70;
            local_54j->f06 += local_54j->f0E;
            local_54j->f0E += local_54j->f12;
            local_54j->f1C = 4;
            local_54j->f1E = 0;
        }
        break;
    case 4:
        if (local_54j->f1E < 20) {
            local_54j->f04 += local_54j->f0C;
            local_54j->f06 += local_54j->f0E;
            local_54j->f08 += local_54j->f10;
            local_54j->f0E += local_54j->f12;
            local_54j->f12 -= local_54j->f12 >> 4;
            if (local_54j->f06 > -160) {
                local_54j->f06 = 0xff60;
            }
        } else {
            local_54j->f1C = 5;
        }
        if (local_54j->f1E == 4) {
            func_005BFA10(2);
            func_005C00C8(D_00B65648);
        }
        if (local_54j->f06 >= -160) {
            local_54j->f0E = -(rand() % 50 + 250);
            local_54j->f12 = rand() % 30 + 50;
            local_54j->f06 += local_54j->f0E;
            local_54j->f0E += local_54j->f12;
        }
        local_54j->f1E++;
        break;
    case 5:
        local_54j->f1C = 6;
        local_54j->f00 = 0xffff;
    }
    *(Block8 *)&D_00BD7A52 = *(Block8 *)((char *)local_54j + 4);
    if (local_54j->f1E < 20) {
        D_00BD7A4A += D_00B65668;
        D_00BD7A4E += D_00B6566C;
    }
    if (local_54j->f06 >= 0) {
        local_30i = (S_00560BA2_m30 *)(func_005BEBC0((int)func_0056140A) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_30i + 4) = *(Block8 *)((char *)local_54j + 4);
        local_30i->f10 = local_54j->f18;
        local_30i->f12 = 0x1555;
    }
    if (!local_54j->f1E) {
        local_30i = (S_00560BA2_m30 *)(func_005BEBC0((int)func_005616A7) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_30i + 4) = *(Block8 *)((char *)local_54j + 4);
        local_30i->f10 = local_54j->f18;
        local_30i->f12 = 0xaaa;
    }
    local_54j->f02++;
}

/* @draft 0x0056140A ff7 func_0056140A */
void func_0056140A(void)
{
    S_0056140A_m24 *local_24k;
    S_0056140A_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_24k = (S_0056140A_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_24k->f02 < 1) {
        local_24k->f02++;
    } else {
        local_18e = local_24k->f12;
        for (local_14b = 0; local_14b < 22; local_14b++) {
            if (D_00BF756C > 95) {
                break;
            }
            local_20i = (S_0056140A_m20 *)(func_005BEBC0((int)func_005615AE) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20i + 4) = *(Block8 *)((char *)local_24k + 4);
            local_20i->f06 -= 60;
            local_10 = rand() % 0x1000 - 0x800;
            local_Ci = 0;
            local_8h = rand() % 0x1000 - 0x800;
            func_00663370((P_00A21A58 *)(int)&local_10, (P_00A21A58 *)(int)&local_10);
            local_1Cj = local_24k->f10 + rand() % 448;
            local_20i->f0C = (local_1Cj * local_10 >> 12) / 12;
            local_20i->f0E = 0;
            local_20i->f10 = (local_1Cj * local_8h >> 12) / 12;
            local_1Cj = rand() % 0x800 + 0xa00;
            local_20i->f18 = local_18e * local_1Cj >> 12;
        }
        local_24k->f00 = 0xffff;
        local_24k->f02++;
    }
}

/* @draft 0x005615AE ff7 func_005615AE */
void func_005615AE(void)
{
    S_005615AE_m4 *local_4i;

    local_4i = (S_005615AE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089EA84 = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, -(local_4i->f18 >> 3));
    D_0089EA78 = func_00688985(1, D_00B65680);
    D_0089EA7C = func_00688945(1, D_00B65680);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EA78, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 11) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
    }
}

/* @draft 0x005616A7 ff7 func_005616A7 */
void func_005616A7(void)
{
    S_005616A7_m24 *local_24k;
    S_005616A7_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_24k = (S_005616A7_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_24k->f02 < 1) {
        local_24k->f02++;
    } else {
        local_18e = local_24k->f12;
        for (local_14b = 0; local_14b < 24; local_14b++) {
            if (D_00BF756C > 95) {
                break;
            }
            local_20i = (S_005616A7_m20 *)(func_005BEBC0((int)func_00561878) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20i + 4) = *(Block8 *)((char *)local_24k + 4);
            local_10 = rand() % 0x1000 - 0x800;
            local_Ci = 0;
            local_8h = rand() % 0x1000 - 0x800;
            func_00663370((P_00A21A58 *)(int)&local_10, (P_00A21A58 *)(int)&local_10);
            local_1Cj = local_24k->f10 + rand() % 672 + 224;
            local_20i->f0C = (local_1Cj * local_10 >> 12) / 10;
            local_20i->f0E = -(rand() % 380 + 60);
            local_20i->f10 = (local_1Cj * local_8h >> 12) / 10;
            local_1Cj = rand() % 0xc00 + 0xa00;
            local_20i->f18 = local_18e * local_1Cj >> 12;
            local_20i->f1A = rand() % 4;
            local_20i->f1C = rand() % 72 + 28;
        }
        local_24k->f00 = 0xffff;
        local_24k->f02++;
    }
}

/* @draft 0x00561878 ff7 func_00561878 */
void func_00561878(void)
{
    S_00561878_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_00561878_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f18, -(local_8a->f18 >> 3));
    if (local_8a->f02 < 6) {
        local_4i = local_8a->f02 * 17;
    } else if (local_8a->f02 >= 12) {
        local_4i = 104 - (local_8a->f02 - 12) * 13;
    } else {
        local_4i = 104;
    }
    if (local_8a->f02 % 4 == local_8a->f1A) {
        local_4i <<= 1;
    }
    D_0089EA92 = local_4i;
    D_0089EA91 = D_0089EA92;
    D_0089EA90 = D_0089EA91;
    D_0089EA88 = func_00688985(0, D_00B65680);
    D_0089EA8C = func_00688945(0, D_00B65680);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EA88, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 20) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_8a->f04 += local_8a->f0C;
        local_8a->f06 += local_8a->f0E;
        local_8a->f08 += local_8a->f10;
        local_8a->f0E += local_8a->f1C;
        local_8a->f1C -= local_8a->f1C >> 4;
        local_8a->f14 += local_8a->f16;
        if (local_8a->f06 >= 0) {
            local_8a->f0E = -(rand() % 300 + 40);
            local_8a->f1C = local_8a->f1C + rand() % 50;
        }
        local_8a->f02++;
    }
}

/* @draft 0x00561A8F ff7 func_00561A8F */
int func_00561A8F(int arg0, int arg1, int arg2, int arg3)
{
    int local_4i;

    arg0 += arg1;
    arg1 += arg2;
    for (local_4i = 0; local_4i < 99; local_4i++) {
        arg0 += arg1;
        arg1 += arg2;
        arg2 -= arg2 >> 4;
        if (arg0 >= arg3 && arg1 > 0) {
            break;
        }
    }
    return local_4i;
}
