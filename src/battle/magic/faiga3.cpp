#include "game.h"

/* @draft 0x0056D7F0 ff7 func_0056D7F0 */
void func_0056D7F0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B960F4) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008A0450;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/faiga3", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B960F4, local_18e);
    }
}

/* @draft 0x0056D880 ff7 func_0056D880 */
void func_0056D880(int arg0, int arg1)
{
    func_0056D7F0();
    func_0056D89A(arg0, arg1);
}

/* @draft 0x0056D89A ff7 func_0056D89A */
void func_0056D89A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_0056D8EE);
    D_00B960F0 = arg0;
    func_005BFF63(32, func_005C00A2(arg0), 169);
}

/* @draft 0x0056D8EE ff7 func_0056D8EE */
void func_0056D8EE(void)
{
    S_0056D8EE_m1C *local_1Ck;
    S_0056D8EE_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_8g = 0;
    for (local_10c = 0; local_8g < 10; local_8g++) {
        if (D_00B960F0 & 1 << local_8g) {
            local_10c++;
            if (local_10c == 1) {
                local_14d = local_8g;
            }
        }
    }
    local_1Ck = (S_0056D8EE_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ck->f00 = 0xffff;
    local_1Ck = (S_0056D8EE_m1C *)(func_005BEBC0((int)func_0056E78E) * 32 + (int)&D_00BECDC8[0].f00);
    local_10c = 2;
    if (local_10c == 1) {
        func_005D2D70(local_14d, D_00BD2828[local_14d].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
        local_4i = D_00BD2828[local_14d].f12 + 256;
        if (local_4i > 0x76c) {
            local_4i = 0x76c;
        }
    } else {
        func_005BFE39(D_00B960F0, (S_005BFE39_C *)((int)local_1Ck + 4));
        local_1Ck->f06 = 0xf900;
        local_4i = 0x600;
    }
    local_Ch = local_4i << 12;
    local_1Ck->f12 = 0x2abd;
    local_1Ck->f14 = local_1Ck->f12 / 8;
    local_1Ck->f16 = local_1Ck->f12;
    local_1Ck->f10 = local_4i >> 1;
    local_18f = (S_0056D8EE_m18 *)(func_005BEBC0((int)func_0056DAC2) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
    local_18f->f12 = local_4i;
    local_18f = (S_0056D8EE_m18 *)(func_005BEBC0((int)func_0056E98D) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
    local_18f->f12 = local_4i;
    local_18f->f14 = 0;
    local_18f->f16 = 128;
}

/* @draft 0x0056DAC2 ff7 func_0056DAC2 */
void func_0056DAC2(void)
{
    S_0056DAC2_m14 *local_14i;
    S_0056DAC2_m10 *local_10d;
    int local_Cf;
    int local_8f;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_14i = (S_0056DAC2_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_14i->f02 == 32) {
            local_Cf = local_14i->f12 << 12;
            local_10d = (S_0056DAC2_m10 *)(func_005BEBC0((int)func_0056DCA2) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10d + 4) = *(Block8 *)((char *)local_14i + 4);
            local_10d->f12 = 0;
            local_10d->f14 = local_Cf / 0x514 / 2;
            local_10d = (S_0056DAC2_m10 *)(func_005BEBC0((int)func_0056E5CA) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10d + 4) = *(Block8 *)((char *)local_14i + 4);
            local_10d->f12 = 0;
            local_10d->f14 = local_Cf / 0x5aa / 2;
        }
        if (local_14i->f02 < 8) {
            D_00BF7578 = 32;
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            local_4i = local_14i->f02 * 448;
        } else if (local_14i->f02 >= 58) {
            local_4i = 0xe00 - (local_14i->f02 - 58) * 597;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0xe00;
        }
        if (local_14i->f02 == 57) {
            for (local_8f = 0; local_8f < 10; local_8f++) {
                if (D_00B960F0 & 1 << local_8f) {
                    func_005C00C8(local_8f);
                }
            }
        }
        if (local_14i->f02 >= 66) {
            local_4i = 0;
            D_00BF7578 = local_4i;
            local_14i->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_14i->f02++;
    }
}

/* @draft 0x0056DCA2 ff7 func_0056DCA2 */
void func_0056DCA2(void)
{
    int unused_48b[2];
    S_0056DCA2_m40 *local_40;
    S_0056DDFE_8 *local_3Cf;
    int unused_38i[13];
    int local_4i;

    local_40 = (S_0056DCA2_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_40 + 4), local_40->f12, 0);
    if (local_40->f02 >= 12) {
        local_4i = (local_40->f02 - 12) * 341;
    } else {
        local_4i = 0;
    }
    local_3Cf = (S_0056DDFE_8 *)func_00660AC0(0);
    local_3Cf->f00 = (int *)D_0089F070;
    local_3Cf->f04 = D_00BD27D8 + 112;
    local_3Cf->f08 = 12;
    local_3Cf->f0C = (S_0044246C_m50 *)func_00666D07();
    func_00662E1F(0, 0, 0);
    func_00666D40();
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(0, D_00B960F4));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(1, D_00B960F4));
    D_00C10118 = func_0056DDFE(local_3Cf, local_4i);
    if (local_40->f02 >= 24) {
        local_40->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_40->f12 += local_40->f14;
        local_40->f14 -= local_40->f14 >> 3;
        local_40->f02++;
    }
}

/* @draft 0x0056DDFE ff7 func_0056DDFE */
S_0044246C_m50 *func_0056DDFE(S_0056DDFE_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    arg0->f28 = 0;
    local_4i = func_0056DEAC(arg0, local_8a, local_4i, arg1);
    local_4i = func_0056E05A(arg0, local_8a, local_4i, arg1);
    local_4i = func_0056E246(arg0, local_8a, local_4i, arg1);
    local_4i = func_0056E3D8(arg0, local_8a, local_4i, arg1);
    return arg0->f0C;
}

/* @draft 0x0056DEAC ff7 func_0056DEAC */
int *func_0056DEAC(S_0056DDFE_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20k;
    int unused_1Cf;
    int local_18g;
    int local_14e;
    S_0056DEAC_m10 *local_10c;
    S_0056DEAC_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20k = *arg2 & 0xffff;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_0056DEAC_mC *)((int)arg2 + 4);
    local_10c = (S_0056DEAC_m10 *)arg0->f0C;
    for (local_14e = 0; local_14e < local_20k; local_14e++, local_18g++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 44) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 52) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 60) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 44), (P_00A488B4 *)((int)arg0 + 52), (P_00A488B4 *)((int)arg0 + 60));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x7000000;
        local_10c->f14 = local_Ch->f0C | arg0->f10;
        local_10c->f0C = local_Ch->f08;
        local_10c->f1C = local_Ch->f0E;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            local_4i = local_Ch->f06 & 0xff;
            arg0->f24 = local_4i << 16 | local_4i * 256 | local_4i;
            func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 36), arg3, (P_00A76A28 *)((int)local_10c + 4));
            local_10c->f07 = 38;
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f0C = (S_0044246C_m50 *)local_10c;
    return (int *)local_Ch;
}

/* @draft 0x0056E05A ff7 func_0056E05A */
int *func_0056E05A(S_0056DDFE_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20k;
    int unused_1Cf;
    int local_18g;
    int local_14e;
    S_0056E05A_m10 *local_10c;
    S_0056E05A_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20k = *arg2 & 0xffff;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_0056E05A_mC *)((int)arg2 + 4);
    local_10c = (S_0056E05A_m10 *)arg0->f0C;
    for (local_14e = 0; local_14e < local_20k; local_14e++, local_18g++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 44) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 52) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 60) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        *(Block8 *)((char *)arg0 + 68) = *(Block8 *)((char *)arg1 + local_Ch->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 44), (P_00A488B4 *)((int)arg0 + 52), (P_00A488B4 *)((int)arg0 + 60));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x9000000;
        local_10c->f14 = local_Ch->f0C | arg0->f10;
        local_10c->f0C = local_Ch->f08;
        local_10c->f1C = local_Ch->f0E;
        local_10c->f24 = local_Ch->f10;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 68));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            local_4i = local_Ch->f12 & 0xff;
            arg0->f24 = local_4i << 16 | local_4i * 256 | local_4i;
            func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 36), arg3, (P_00A76A28 *)((int)local_10c + 4));
            local_10c->f07 = 46;
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f0C = (S_0044246C_m50 *)local_10c;
    return (int *)local_Ch;
}

/* @draft 0x0056E246 ff7 func_0056E246 */
int *func_0056E246(S_0056DDFE_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_18;
    int local_14g;
    int local_10e;
    S_0056E246_mC *local_Cg;
    S_0056E246_m8 *local_8g;
    int local_4i;

    local_18 = *arg2;
    local_4i = 14 - arg0->f08;
    local_8g = (S_0056E246_m8 *)((int)arg2 + 4);
    local_Cg = (S_0056E246_mC *)arg0->f0C;
    for (local_10e = 0; local_10e < local_18; local_10e++, local_14g++, local_8g++) {
        *(Block8 *)((char *)arg0 + 44) = *(Block8 *)((char *)arg1 + local_8g->f00);
        *(Block8 *)((char *)arg0 + 52) = *(Block8 *)((char *)arg1 + local_8g->f02);
        *(Block8 *)((char *)arg0 + 60) = *(Block8 *)((char *)arg1 + local_8g->f04);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 44), (P_00A488B4 *)((int)arg0 + 52), (P_00A488B4 *)((int)arg0 + 60));
        func_006674CD();
        local_Cg->f04 = local_8g->f08;
        local_Cg->f0C = local_8g->f0C;
        local_Cg->f14 = local_8g->f10;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_0066BDE1((S_0066BCF7_8 *)((int)local_8g + 8), (S_0066BCF7_8 *)((int)local_8g + 12), (S_0066BCF7_8 *)((int)local_8g + 16), arg3, (P_00A76A28 *)((int)local_Cg + 4), (P_00A76A28 *)((int)local_Cg + 12), (P_00A76A28 *)((int)local_Cg + 20));
            local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x6000000;
            *(u8 *)((char *)local_Cg + 7) = 50;
            func_00669EEE((S_00669EEE_m64 *)local_Cg);
        }
    }
    arg0->f0C = (S_0044246C_m50 *)local_Cg;
    return (int *)local_8g;
}

/* @draft 0x0056E3D8 ff7 func_0056E3D8 */
int *func_0056E3D8(S_0056DDFE_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_18;
    int local_14g;
    int local_10e;
    S_0056E3D8_mC *local_Cg;
    S_0056E3D8_m8 *local_8g;
    int local_4i;

    local_18 = *arg2 & 0xffff;
    local_4i = 14 - arg0->f08;
    local_8g = (S_0056E3D8_m8 *)((int)arg2 + 4);
    local_Cg = (S_0056E3D8_mC *)arg0->f0C;
    for (local_10e = 0; local_10e < local_18; local_10e++, local_14g++, local_8g++) {
        *(Block8 *)((char *)arg0 + 44) = *(Block8 *)((char *)arg1 + local_8g->f00);
        *(Block8 *)((char *)arg0 + 52) = *(Block8 *)((char *)arg1 + local_8g->f02);
        *(Block8 *)((char *)arg0 + 60) = *(Block8 *)((char *)arg1 + local_8g->f04);
        *(Block8 *)((char *)arg0 + 68) = *(Block8 *)((char *)arg1 + local_8g->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 44), (P_00A488B4 *)((int)arg0 + 52), (P_00A488B4 *)((int)arg0 + 60));
        func_006674CD();
        local_Cg->f04 = local_8g->f08;
        local_Cg->f0C = local_8g->f0C;
        local_Cg->f14 = local_8g->f10;
        local_Cg->f1C = local_8g->f14;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 68));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            func_0066BDE1((S_0066BCF7_8 *)((int)local_8g + 8), (S_0066BCF7_8 *)((int)local_8g + 12), (S_0066BCF7_8 *)((int)local_8g + 16), arg3, (P_00A76A28 *)((int)local_Cg + 4), (P_00A76A28 *)((int)local_Cg + 12), (P_00A76A28 *)((int)local_Cg + 20));
            func_0066BCF7((S_0066BCF7_8 *)((int)local_8g + 20), arg3, (P_00A76A28 *)((int)local_Cg + 28));
            local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x8000000;
            *(u8 *)((char *)local_Cg + 7) = 58;
            func_00669EEE((S_00669EEE_m64 *)local_Cg);
        }
    }
    arg0->f0C = (S_0044246C_m50 *)local_Cg;
    return (int *)local_8g;
}

/* @draft 0x0056E5CA ff7 func_0056E5CA */
void func_0056E5CA(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_0056E5CA_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_0056E5CA_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0xfc00;
    local_40k[1] = 0;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = 0;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f12;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(3, D_00B960F4);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_38e->f02 < 6) {
        local_14p->f0A = 0x1000 - local_38e->f02 * 597;
    } else if (local_38e->f02 >= 12) {
        local_14p->f0A = (local_38e->f02 - 12) * 298;
    } else {
        local_14p->f0A = 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 24) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f12 += local_38e->f14;
        local_38e->f02++;
    }
}

/* @draft 0x0056E78E ff7 func_0056E78E */
void func_0056E78E(void)
{
    int unused_40b[2];
    S_0056E78E_m38 *local_38c;
    int unused_34l[8];
    S_005D1B14_8 *local_14n;
    int unused_10g[4];

    local_38c = (S_0056E78E_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_38c + 4), local_38c->f12, -(local_38c->f12 >> 3));
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(2, D_00B960F4);
    local_14n->f04 = 136;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38c->f02 >= 12) {
        local_38c->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        switch (local_38c->f02) {
        case 0:
        case 1:
            local_38c->f12 -= local_38c->f14;
            break;
        case 2:
            func_005BFAB7(1);
            local_38c->f12 -= local_38c->f14;
            break;
        case 3:
            func_005BFBAC(2);
            local_38c->f12 -= local_38c->f14;
            break;
        case 4:
            local_38c->f12 = local_38c->f16;
            break;
        case 5:
            local_38c->f12 -= local_38c->f14;
            break;
        case 6:
            func_005BFAB7(1);
            local_38c->f12 -= local_38c->f14;
            break;
        case 7:
            func_005BFBAC(4);
        case 8:
        case 9:
        case 10:
        case 11:
            local_38c->f12 -= local_38c->f14;
        }
        local_38c->f02++;
    }
}

/* @draft 0x0056E98D ff7 func_0056E98D */
void func_0056E98D(void)
{
    S_0056E98D_m1C *local_1Ck;
    S_0056E98D_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_1Ck = (S_0056E98D_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_1Ck->f02 >= 3 && local_1Ck->f02 <= 34) {
            local_8g = local_1Ck->f12;
            local_10c = (local_8g << 12) / 0x7d0;
            local_8g += local_8g >> 1;
            local_Ch = local_8g * 2;
            for (local_4i = 0; local_4i < 3; local_4i++) {
                local_18f = (S_0056E98D_m18 *)(func_005BEBC0((int)func_0056EB37) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
                local_18f->f04 += rand() % local_Ch - local_8g;
                local_18f->f06 += rand() % local_Ch - local_8g;
                local_18f->f08 += rand() % local_Ch - local_8g;
                local_14d = local_1Ck->f14 + rand() % 0x1000 + 0x800;
                local_18f->f12 = local_14d * local_10c >> 12;
                local_18f->f14 = local_18f->f12 / 6;
            }
            local_1Ck->f14 += local_1Ck->f16;
        }
        if (local_1Ck->f02 >= 46) {
            local_1Ck->f00 = 0xffff;
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x0056EB37 ff7 func_0056EB37 */
void func_0056EB37(void)
{
    int unused_40b[2];
    S_0056EB37_m38 *local_38c;
    int unused_34l[8];
    S_005D1B14_8 *local_14n;
    int unused_10g[4];

    local_38c = (S_0056EB37_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_38c + 4), local_38c->f12, -(local_38c->f12 >> 3));
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(2, D_00B960F4);
    local_14n->f04 = 136;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    local_14n->f0A = local_38c->f02 * 682;
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38c->f02 >= 5) {
        local_38c->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38c->f12 -= local_38c->f14;
        local_38c->f02++;
    }
}
