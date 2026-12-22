#include "game.h"

/* @draft 0x00550C20 ff7 func_00550C20 */
void func_00550C20(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B60748) {
        local_E4o = 7;
        local_4i = (S_00428FFC_mC *)D_0089CF18;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/OSEN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B60748, local_18e);
    }
}

/* @draft 0x00550CB0 ff7 func_00550CB0 */
void func_00550CB0(int arg0, int arg1)
{
    func_00550C20();
    D_00B60724 = 0;
    D_00B60718 = 0;
    func_00550CDC(arg0, arg1);
}

/* @draft 0x00550CDC ff7 func_00550CDC */
void func_00550CDC(int arg0, int arg1)
{
    int local_4i;

    D_00B60720 = arg0;
    func_00430CA2(186, arg1, 0);
    local_4i = func_005BEBC0((int)func_00550D53) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_4i + 12));
}

/* @draft 0x00550D53 ff7 func_00550D53 */
void func_00550D53(void)
{
    s16 local_4Cm[2];
    s16 local_48g;
    int local_44h;
    s16 local_40f[2];
    s16 local_3C;
    int local_38c[4];
    int local_28e[2];
    int local_20c[2];
    S_00550D53_m18 *local_18p;
    int unused_14k;
    s16 local_10n;
    s16 local_Cj;
    S_00550D53_m8 *local_8h;
    int unused_4m;

    local_8h = (S_00550D53_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8h->f02 < 12) {
            local_18p = (S_00550D53_m18 *)(func_005BEBC0((int)func_0055152F) * 32 + (int)&D_00BECDC8[0].f00);
            local_18p->f04 = local_8h->f04;
            local_18p->f06 = local_8h->f06;
            local_18p->f08 = local_8h->f08;
            local_Cj = rand() & 0xfff;
            local_40f[0] = func_00661FBD(local_Cj) * 80 >> 12;
            local_40f[1] = func_00661FF8(local_Cj) * 80 >> 12;
            local_3C = 0;
            local_48g = 0;
            local_4Cm[0] = local_48g;
            local_4Cm[1] = func_00662033(local_8h->f0C - local_8h->f04, local_8h->f10 - local_8h->f08);
            func_00662598((P_009E5084 *)(int)local_4Cm, (S_005D2B8F_C *)(int)local_38c);
            *(int *)((char *)local_20c + 2) = 0;
            *(int *)((char *)local_28e + 6) = *(int *)((char *)local_20c + 2);
            *(int *)((char *)local_28e + 2) = *(int *)((char *)local_28e + 6);
            func_00663133((S_00663133_8 *)(int)local_38c);
            func_006631C7((S_00660E0B_8 *)(int)local_38c);
            func_00662A63((P_009E5084 *)(int)local_40f, (S_00662A63_C *)(int)local_40f, (int *)(int)&local_44h);
            local_18p->f0C = (local_8h->f0C - local_8h->f04) / 30 + local_40f[0];
            local_18p->f0E = (local_8h->f0E - local_8h->f06) / 30 + local_40f[1];
            local_18p->f10 = (local_8h->f10 - local_8h->f08) / 30 + local_3C;
            local_18p->f1A = 50;
        }
        if (local_8h->f02 > 30 && local_8h->f02 < 40) {
            for (local_10n = 0; local_10n < 10; local_10n++) {
                if (D_00B60720 & 1 << local_10n) {
                    local_18p = (S_00550D53_m18 *)(func_005BEBC0((int)func_005511D1) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(local_10n, D_00BD2828[local_10n].f2B, (P_00BADF18 *)((int)local_18p + 4));
                    local_18p->f04 += rand() % 800 - 400;
                    local_18p->f06 += rand() % 800 - 400;
                    local_18p->f08 += rand() % 800 - 400;
                    local_18p = (S_00550D53_m18 *)(func_005BED02((int)func_005512AE) * 32 + (int)&D_00BEDA50[0].f00);
                    func_005D2D70(local_10n, D_00BD2828[local_10n].f2B, (P_00BADF18 *)((int)local_18p + 4));
                    local_18p->f04 += rand() % 0x4b0 - 600;
                    local_18p->f06 += rand() % 0x4b0 - 600;
                    local_18p->f08 += rand() % 0x4b0 - 600;
                }
            }
        }
        if (local_8h->f02 == 30) {
            local_18p = (S_00550D53_m18 *)(func_005BEBC0((int)func_0055137F) * 32 + (int)&D_00BECDC8[0].f00);
            local_18p->f04 = 0;
            local_18p->f06 = 0;
            local_18p->f08 = 0x7d0;
            local_18p->f10 = 0;
            local_18p->f0E = 0;
            local_18p->f0C = 0;
        }
        if (local_8h->f02 == 30) {
            local_18p = (S_00550D53_m18 *)(func_005BEBC0((int)func_0055198C) * 32 + (int)&D_00BECDC8[0].f00);
        }
        if (local_8h->f02 == 80) {
            for (local_10n = 0; local_10n < 10; local_10n++) {
                if (D_00B60720 & 1 << local_10n) {
                    func_005C00C8(local_10n);
                }
            }
        }
        local_8h->f02++;
        if (local_8h->f02 == 100) {
            local_8h->f00 = 0xffff;
        }
    }
}

/* @draft 0x005511D1 ff7 func_005511D1 */
void func_005511D1(void)
{
    S_00663133_8 *local_8a;
    S_005511D1_m4 *local_4i;

    local_4i = (S_005511D1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089CFA8 = func_00688985(2, D_00B60748);
    D_0089CFAC = func_00688945(2, D_00B60748);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    if (local_8a->f1A > 0) {
        D_0089CFB4 = local_4i->f02;
        D_00B6071C = func_005D1F6B((S_005D1F6B_8 *)&D_0089CFA8, D_00BD27D8 + 112, 12, D_00B6071C);
    }
    if (!D_00DB2454 && D_0089CFA8) {
        local_4i->f02++;
        if (local_4i->f02 == D_0089CFA8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005512AE ff7 func_005512AE */
void func_005512AE(void)
{
    S_005512AE_m4 *local_4i;

    local_4i = (S_005512AE_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_0089CFB8 = func_00688985(3, D_00B60748);
    D_0089CFBC = func_00428470(3, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_0089CFC4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089CFB8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_0089CFB8) {
        local_4i->f02++;
        if (local_4i->f02 == D_0089CFB8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055137F ff7 func_0055137F */
void func_0055137F(void)
{
    S_0055137F_m4 *local_4i;

    local_4i = (S_0055137F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089CFC8 = func_00688985(5, D_00B60748);
    D_0089CFCC = func_00688945(5, D_00B60748);
    func_005514AC((S_005514AC_8 *)((int)local_4i + 4), (P_009E5084 *)((int)local_4i + 12), 0x1000);
    D_0089CFD2 = D_00B60724 * 6;
    D_0089CFD1 = D_0089CFD2;
    D_0089CFD0 = D_0089CFD1;
    D_00B6071C = func_005D1F6B((S_005D1F6B_8 *)&D_0089CFC8, D_00BD27D8 + 112, 12, D_00B6071C);
    if (D_00DB2454) {
    } else {
        local_4i->f10 += 16;
        if (local_4i->f02 < 16) {
            D_00B60724++;
        }
        if (local_4i->f02 > 44) {
            D_00B60724--;
        }
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005514AC ff7 func_005514AC */
int func_005514AC(S_005514AC_8 *arg0, P_009E5084 *arg1, s16 arg2)
{
    int local_14i;
    int local_10e;
    int local_Ch;
    int unused_8l[2];

    func_00662598(arg1, (S_005D2B8F_C *)D_00B60728);
    local_Ch = arg2;
    local_10e = local_Ch;
    local_14i = local_10e;
    func_00662E50((S_005D2B8F_C *)D_00B60728, (P_00A97BB4 *)(int)&local_14i);
    D_00B6073A = arg0->f00;
    D_00B6073E = arg0->f02;
    D_00B60742 = arg0->f04;
    func_00663133((S_00663133_8 *)D_00B60728);
    func_006631C7((S_00660E0B_8 *)D_00B60728);
    return (int)D_00B60728;
}

/* @draft 0x0055152F ff7 func_0055152F */
void func_0055152F(void)
{
    s16 local_10i;
    S_00663133_8 *local_Cd;
    int unused_8h;
    S_0055152F_m4 *local_4i;

    local_4i = (S_0055152F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089CFD8 = func_00688985(4, D_00B60748);
    D_0089CFDC = func_00688945(4, D_00B60748);
    local_10i = local_4i->f02 < 27 ? 8 : 35 - local_4i->f02;
    local_Cd = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    func_00666D40();
    if (local_Cd->f1A > 0) {
        func_005516E8(8, local_4i->f1A, 800, local_10i * 4);
    }
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_0089CFE4 = local_4i->f02 % D_0089CFD8->f00->f04;
    D_0089CFE2 = local_10i * 12;
    D_0089CFE1 = D_0089CFE2;
    D_0089CFE0 = D_0089CFE1;
    D_00B6071C = func_005D1F6B((S_005D1F6B_8 *)&D_0089CFD8, D_00BD27D8 + 112, 12, D_00B6071C);
    local_4i->f1A += 256;
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 35) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005516E8 ff7 func_005516E8 */
void func_005516E8(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    P_00824EA0 *local_4Cl;
    int local_48j;
    int local_44g;
    s16 local_40i;
    S_005516E8_m3C *local_3Ci;
    s16 local_38f[2];
    s16 local_34g;
    s16 local_30d[2];
    s16 local_2Ch;
    s16 local_28b;
    s16 local_24c[2];
    s16 local_20p;
    s16 local_1Cc[2];
    s16 local_18a;
    int local_14n;
    s16 local_10o;
    s16 local_Ck;
    int local_8i;
    s16 local_4i;

    local_14n = arg3 << 16 | 0x2e000000 | arg3 * 256 | arg3;
    local_10o = 0;
    local_40i = 0x78c8;
    local_3Ci = (S_005516E8_m3C *)func_00666D07();
    *(u8 *)((char *)local_3Ci + 7) |= 2;
    for (local_28b = 0; local_28b < 8; local_28b++) {
        local_4i = func_00661FF8(arg1 + local_28b * arg2) * arg0 >> 12;
        local_Ck = func_00661FF8(arg1 + (local_28b + 1) * arg2) * arg0 >> 12;
        local_1Cc[0] = local_4i - 63;
        local_24c[0] = local_4i + 63;
        local_30d[0] = local_Ck - 63;
        local_38f[0] = local_Ck + 63;
        local_24c[1] = local_28b * 127 / 8 - 63;
        local_1Cc[1] = local_24c[1];
        local_38f[1] = (local_28b + 1) * 127 / 8 - 63;
        local_30d[1] = local_38f[1];
        local_1Cc[0] <<= 3;
        local_24c[0] <<= 3;
        local_30d[0] <<= 3;
        local_38f[0] <<= 3;
        local_1Cc[1] <<= 3;
        local_24c[1] <<= 3;
        local_30d[1] <<= 3;
        local_38f[1] <<= 3;
        local_34g = 0;
        local_2Ch = local_34g;
        local_20p = local_2Ch;
        local_18a = local_20p;
        local_44g = func_006679A5((P_00A2AB88 *)(int)local_1Cc, (S_006672BF_C *)(int)local_24c, (S_006672BF_10 *)(int)local_30d, (S_006672BF_14 *)(int)local_38f, (int)&local_8i, (int *)(int)&local_48j);
        if (local_44g > 0) {
            local_3Ci->f00 = 0x9000000;
            local_3Ci->f04 = local_14n;
            local_3Ci->f1C = 128;
            local_3Ci->f0C = 128;
            local_3Ci->f24 = 255;
            local_3Ci->f14 = 255;
            local_3Ci->f15 = local_28b * 127 / 8;
            local_3Ci->f0D = local_3Ci->f15;
            local_3Ci->f25 = (local_28b + 1) * 127 / 8;
            local_3Ci->f1D = local_3Ci->f25;
            local_3Ci->f16 = local_10o;
            local_3Ci->f0E = local_40i;
            local_4Cl = func_00688945(6, D_00B60748);
            if (local_4Cl) {
                func_00666D6A(11, 1, (S_00428FFC_mC *)local_4Cl);
            }
            func_00669EEE((S_00669EEE_m64 *)local_3Ci);
        }
    }
    D_00B6071C = (S_0044246C_m50 *)local_3Ci;
}

/* @draft 0x0055198C ff7 func_0055198C */
void func_0055198C(void)
{
    s16 local_5Cm[2];
    s16 local_58h;
    int local_54f[4];
    int local_44d[2];
    int local_3Cf[2];
    int unused_34j[2];
    S_0055198C_m2C *local_2Cb;
    int unused_28f[10];

    local_2Cb = (S_0055198C_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089CFF8 = func_00688905(0, D_00B60748);
    D_0089CFEC = local_2Cb->f02 * 300 + 0x2000;
    local_5Cm[0] = 0x420;
    local_5Cm[1] = local_2Cb->f02 * 16;
    local_58h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_5Cm, (S_00663133_8 *)(int)local_54f);
    func_00662E50((S_005D2B8F_C *)(int)local_54f, (P_00A97BB4 *)D_0089CFE8);
    *(int *)((char *)local_44d + 2) = 0;
    *(int *)((char *)local_44d + 6) = -400;
    *(int *)((char *)local_3Cf + 2) = 0x1f40;
    func_00663133((S_00663133_8 *)(int)local_54f);
    func_006631C7((S_00660E0B_8 *)(int)local_54f);
    D_0089D002 = D_00B60718 * 16;
    D_00B6071C = func_005D1B14((S_005D1B14_8 *)&D_0089CFF8, D_00BD27D8 + 112, 12, D_00B6071C);
    if (D_00DB2454) {
    } else {
        if (local_2Cb->f02 < 8) {
            D_00B60718++;
        }
        if (local_2Cb->f02 > 42) {
            D_00B60718--;
        }
        local_2Cb->f02++;
        if (local_2Cb->f02 == 50) {
            local_2Cb->f00 = 0xffff;
        }
    }
}
