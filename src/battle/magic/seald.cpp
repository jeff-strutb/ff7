#include "game.h"

/* @draft 0x00532A80 ff7 func_00532A80 */
void func_00532A80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B549A0) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008971C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/seald", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B549A0, local_18e);
    }
}

/* @draft 0x00532B10 ff7 func_00532B10 */
void func_00532B10(int arg0, int arg1)
{
    func_00532A80();
    func_00532B2A(arg0, arg1);
}

/* @draft 0x00532B2A ff7 func_00532B2A */
void func_00532B2A(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B53198 = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_00532BC6);
    func_005BFF63(32, func_005C00A2(arg0), 365);
}

/* @draft 0x00532BC6 ff7 func_00532BC6 */
void func_00532BC6(void)
{
    S_00532BC6_mC *local_Cb;
    P_00A21A58 *local_8;
    int local_4i;

    local_Cb = (S_00532BC6_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb->f00 = 0xffff;
    local_Cb = (S_00532BC6_mC *)(func_005BEBC0((int)func_00532F75) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B53198, D_00BD2828[D_00B53198].f2B, (P_00BADF18 *)((int)local_Cb + 4));
    local_4i = D_00BD2828[D_00B53198].f12 + 288;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_Cb->f18 = (local_4i << 12) / 1000;
    local_4i += 576;
    local_Cb->f1A = (local_4i << 12) / 425;
    local_8 = func_00660AC0(0);
    local_8->f00 = (int)D_00897218;
    func_00532CB2(local_8);
}

/* @draft 0x00532CB2 ff7 func_00532CB2 */
void func_00532CB2(P_00A21A58 *arg0)
{
    int local_8a;
    S_00532CF5_m4 *local_4i;

    local_8a = arg0->f00 + 4;
    local_4i = (S_00532CF5_m4 *)(local_8a + *(int *)arg0->f00);
    arg0->f24 = 0;
    local_4i = func_00532CF5(arg0, local_8a, (int *)local_4i);
}

/* @draft 0x00532CF5 ff7 func_00532CF5 */
S_00532CF5_m4 *func_00532CF5(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_30k;
    int local_2Cl;
    int local_28f;
    S_00532CF5_m24 *local_24d;
    int local_20e;
    S_00532CF5_m1C *local_1Cf;
    int local_18a;
    S_00532CF5_m14 *local_14n;
    int unused_10h[3];
    S_00532CF5_m4 *local_4i;

    local_30k = *arg2 & 0xffff;
    local_20e = arg0->f24;
    local_4i = (S_00532CF5_m4 *)((int)arg2 + 4);
    for (local_18a = 0; local_18a < local_30k; local_18a++) {
        local_14n = (S_00532CF5_m14 *)(arg1 + local_4i->f00);
        local_1Cf = (S_00532CF5_m1C *)(arg1 + local_4i->f02);
        local_24d = (S_00532CF5_m24 *)(arg1 + local_4i->f04);
        arg0->f7C = local_1Cf->f00 - local_24d->f00;
        arg0->f80 = local_1Cf->f02 - local_24d->f02;
        arg0->f84 = local_1Cf->f04 - local_24d->f04;
        arg0->f8C = local_14n->f00 - local_1Cf->f00;
        arg0->f90 = local_14n->f02 - local_1Cf->f02;
        arg0->f94 = local_14n->f04 - local_1Cf->f04;
        local_28f = rand() % 0xfa0 + 1000;
        local_2Cl = local_28f / 12;
        func_0066365F((P_00A97BB4 *)((int)arg0 + 124), (P_00A97BB4 *)((int)arg0 + 140), (P_00A21A58 *)((int)arg0 + 156));
        func_00663370((P_00A21A58 *)((int)arg0 + 156), (P_00A21A58 *)((int)arg0 + 156));
        if (local_18a < 128) {
            arg0->f9C = -arg0->f9C;
            arg0->fA0 = -arg0->fA0;
            arg0->fA4 = -arg0->fA4;
        }
        D_00B531A8[local_20e].f00 = arg0->f9C * local_28f >> 12;
        D_00B531A8[local_20e].f02 = arg0->fA0 * local_28f >> 12;
        D_00B531A8[local_20e].f04 = arg0->fA4 * local_28f >> 12;
        D_00B531A8[local_20e].f08 = arg0->f9C * local_2Cl >> 12;
        D_00B531A8[local_20e].f0A = arg0->fA0 * local_2Cl >> 12;
        D_00B531A8[local_20e].f0C = arg0->fA4 * local_2Cl >> 12;
        local_20e++;
        local_4i += 2;
    }
    arg0->f24 = local_20e;
    return local_4i;
}

/* @draft 0x00532F75 ff7 func_00532F75 */
void func_00532F75(void)
{
    S_00532F75_m8 *local_8a;
    S_00532F75_m4 *local_4i;

    local_8a = (S_00532F75_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8a->f02 == 1) {
            local_4i = (S_00532F75_m4 *)(func_005BEBC0((int)func_005332E0) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f18 = local_8a->f18;
        }
        if (local_8a->f02 == 14) {
            func_005BFAB7(1);
        }
        if (local_8a->f02 == 16) {
            func_005BFBAC(3);
        }
        if (local_8a->f02 == 15) {
            local_4i = (S_00532F75_m4 *)(func_005BEBC0((int)func_00533109) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f0C = 0;
            local_4i->f0E = rand() % 16 + 42;
            local_4i->f10 = 16;
            local_4i->f12 = rand() % 8 + 8;
            local_4i->f14 = 4;
            local_4i->f16 = rand() % 24 + 32;
            local_4i->f18 = local_8a->f1A;
        }
        if (local_8a->f02 == 32) {
            func_005C00C8(D_00B53198);
        }
        if (local_8a->f02 >= 44) {
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}

/* @draft 0x00533109 ff7 func_00533109 */
void func_00533109(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_00533109_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_00533109_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = local_38e->f0C;
    local_40k[1] = local_38e->f10;
    local_3Ck = local_38e->f14;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f18;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(3, D_00B549A0);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_38e->f02 >= 12) {
        local_14p->f0A = (local_38e->f02 - 12) * 341;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 24) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f0C += local_38e->f0E;
        local_38e->f10 += local_38e->f12;
        local_38e->f14 += local_38e->f16;
        local_38e->f02++;
    }
}

/* @draft 0x005332E0 ff7 func_005332E0 */
void func_005332E0(void)
{
    s16 local_4Cm[2];
    s16 local_48g;
    S_005332E0_m44 *local_44h;
    int unused_40a[2];
    S_00533539_8 *local_38c;
    int local_34e[4];
    int local_24b[2];
    int local_1Cf[2];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_44h = (S_005332E0_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cm[0] = 0;
    local_4Cm[1] = 0;
    local_48g = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cm, (S_00663133_8 *)(int)local_34e);
    *(int *)((char *)local_24b + 2) = local_44h->f04;
    *(int *)((char *)local_24b + 6) = local_44h->f06;
    *(int *)((char *)local_1Cf + 2) = local_44h->f08;
    local_8h = local_44h->f18;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34e, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34e, (S_00660E0B_8 *)(int)local_34e);
    func_00663133((S_00663133_8 *)(int)local_34e);
    func_006631C7((S_00660E0B_8 *)(int)local_34e);
    if (local_44h->f02 >= 12) {
        local_14a = (S_005D1B14_8 *)func_00660AC0(0);
        local_14a->f00 = func_00688905(2, D_00B549A0);
        local_14a->f04 = 8;
        local_14a->f08 = 0;
        local_14a->f0A = 128;
        local_14a->f0C = 32;
        local_14a->f0E = 0;
        D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    } else {
        func_00666D40();
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(0, D_00B549A0));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(1, D_00B549A0));
        local_38c = (S_00533539_8 *)func_00660AC0(0);
        local_38c->f00 = (int *)D_00897218;
        local_38c->f04 = D_00BD27D8 + 112;
        local_38c->f08 = 12;
        local_38c->f0C = (S_00533539_m14 *)func_00666D07();
        D_00C10118 = func_005334DC(local_38c, local_44h->f02);
    }
    if (local_44h->f02 >= 14) {
        local_44h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_44h->f02++;
    }
}

/* @draft 0x005334DC ff7 func_005334DC */
S_0044246C_m50 *func_005334DC(S_00533539_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    arg0->f24 = 0;
    local_4i = func_00533539(arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x00533539 ff7 func_00533539 */
int *func_00533539(S_00533539_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_30k;
    int unused_2Cg[2];
    int local_24f;
    int local_20g;
    s16 local_1Ch;
    s16 local_18b;
    S_00533539_m14 *local_14p;
    s16 local_10a;
    S_00533539_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_30k = *arg2 & 0xffff;
    local_24f = arg0->f24;
    local_8h = 14 - arg0->f08;
    if (arg3 < 8) {
        local_4i = arg3 * 0xf0f0f;
        local_4i |= 0x26000000;
    } else {
        local_4i = 0x26808080;
    }
    local_Cj = (S_00533539_mC *)((int)arg2 + 4);
    local_14p = arg0->f0C;
    for (local_20g = 0; local_20g < local_30k; local_20g++, local_24f++, local_Cj++) {
        *(Block8 *)((char *)arg0 + 180) = *(Block8 *)((char *)arg1 + local_Cj->f00);
        *(Block8 *)((char *)arg0 + 188) = *(Block8 *)((char *)arg1 + local_Cj->f02);
        *(Block8 *)((char *)arg0 + 196) = *(Block8 *)((char *)arg1 + local_Cj->f04);
        *(int *)&local_10a = D_00B531A8[local_24f].f00;
        *(int *)&local_18b = D_00B531A8[local_24f].f02;
        *(int *)&local_1Ch = D_00B531A8[local_24f].f04;
        if (!D_00DB2454) {
            D_00B531A8[local_24f].f00 -= D_00B531A8[local_24f].f08;
            D_00B531A8[local_24f].f02 -= D_00B531A8[local_24f].f0A;
            D_00B531A8[local_24f].f04 -= D_00B531A8[local_24f].f0C;
        }
        arg0->fB4 += local_10a;
        arg0->fB6 += local_18b;
        arg0->fB8 += local_1Ch;
        arg0->fBC += local_10a;
        arg0->fBE += local_18b;
        arg0->fC0 += local_1Ch;
        arg0->fC4 += local_10a;
        arg0->fC6 += local_18b;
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
    arg0->f24 = local_24f;
    arg0->f0C = local_14p;
    return (int *)local_Cj;
}
