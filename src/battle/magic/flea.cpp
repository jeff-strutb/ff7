#include "game.h"

/* @draft 0x0057F180 ff7 func_0057F180 */
void func_0057F180(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA1ED0) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_008A6080;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/flea", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA1ED0, local_18e);
    }
}

/* @draft 0x0057F210 ff7 func_0057F210 */
void func_0057F210(int arg0, int arg1)
{
    func_0057F180();
    func_0057F22A(arg0, arg1);
}

/* @draft 0x0057F22A ff7 func_0057F22A */
void func_0057F22A(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00BA1ECC = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_0057F2C6);
    func_005BFF63(32, func_005C00A2(arg0), 372);
}

/* @draft 0x0057F2C6 ff7 func_0057F2C6 */
void func_0057F2C6(void)
{
    S_0057F2C6_m8 *local_8a;
    S_0057F2C6_m4 *local_4i;

    local_8a = (S_0057F2C6_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_0057F2C6_m8 *)(func_005BEBC0((int)func_0057FF4F) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00BA1ECC, D_00BD2828[D_00BA1ECC].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_8a->f0C = 0;
    local_8a->f14 = D_00BD2828[D_00BA1ECC].f12 + 512;
    if (local_8a->f14 > 0x76c) {
        local_8a->f14 = 0x76c;
    }
    local_8a->f06 = -local_8a->f14;
    local_4i = (S_0057F2C6_m4 *)(func_005BEBC0((int)func_0057F3BC) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
    local_4i->f14 = local_8a->f14 * 2;
}

/* @draft 0x0057F3BC ff7 func_0057F3BC */
void func_0057F3BC(void)
{
    S_0057F3BC_mC *local_Cb;
    S_0057F3BC_m8 *local_8;
    S_0057F3BC_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8 = (S_0057F3BC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_8->f02 == 44) {
            local_4i = (S_0057F3BC_m4 *)(func_005BEBC0((int)func_0057FDA6) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8 + 4);
            local_4i->f06 = 0;
            local_4i->f14 = 0;
            local_4i->f16 = (local_8->f14 << 12) / 288 / 24;
            local_Cb = (S_0057F3BC_mC *)(func_005BEBC0((int)func_0057F8B2) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            local_Cb->f0E = 0;
            local_Cb->f10 = 0;
            local_Cb->f12 = 0xff80;
            local_Cb->f14 = 0;
            local_Cb->f16 = (local_8->f14 << 12) / 0x433 / 16;
            local_Cb = (S_0057F3BC_mC *)(func_005BEBC0((int)func_0057FA75) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            local_Cb->f0E = 0;
            local_Cb->f10 = 0;
            local_Cb->f12 = 0xffc0;
            local_Cb->f14 = 0;
            local_Cb->f16 = (local_8->f14 << 12) / 0x5c3 / 16;
            local_Cb = (S_0057F3BC_mC *)(func_005BEBC0((int)func_0057F6E5) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            local_Cb->f06 = -(local_8->f14 >> 1);
            local_Cb->f0E = 0;
            local_Cb->f10 = 0;
            local_Cb->f12 = 0xff80;
            local_Cb->f14 = 0;
            local_Cb->f16 = (local_8->f14 << 12) / 750 / 24;
            local_Cb = (S_0057F3BC_mC *)(func_005BEBC0((int)func_0057F6E5) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            local_Cb->f06 = -(local_8->f14 >> 1);
            local_Cb->f0E = 0;
            local_Cb->f10 = 512;
            local_Cb->f12 = 0xffc0;
            local_Cb->f14 = 0;
            local_Cb->f16 = (local_8->f14 << 12) / 800 / 24;
            local_Cb = (S_0057F3BC_mC *)(func_005BEBC0((int)func_0057FC38) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            local_Cb->f06 = -(local_8->f14 >> 1);
            local_Cb->f0C = 0;
            local_Cb->f12 = local_8->f14 >> 3;
            local_Cb->f14 = 0;
            local_Cb->f16 = (local_8->f14 << 12) / 384 / 24;
            local_8->f00 = 0xffff;
        }
        local_8->f02++;
    }
}

/* @draft 0x0057F6E5 ff7 func_0057F6E5 */
void func_0057F6E5(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_0057F6E5_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_0057F6E5_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = local_38e->f0E + local_38e->f10;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f14;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(3, D_00BA1ED0);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_38e->f02 >= 16) {
        local_14p->f0A -= (local_38e->f02 - 16) * 16;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 24) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f14 += local_38e->f16;
        if (local_38e->f14 < 0) {
            local_38e->f14 = 0x7000;
        }
        local_38e->f0E += local_38e->f12;
        local_38e->f02++;
    }
}

/* @draft 0x0057F8B2 ff7 func_0057F8B2 */
void func_0057F8B2(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_0057F8B2_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_0057F8B2_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = local_38e->f0E;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f14;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(4, D_00BA1ED0);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_38e->f02 >= 16) {
        local_14p->f0A -= (local_38e->f02 - 16) * 16;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 24) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f14 += local_38e->f16;
        if (local_38e->f14 < 0) {
            local_38e->f14 = 0x7000;
        }
        local_38e->f0E += local_38e->f12;
        local_38e->f02++;
    }
}

/* @draft 0x0057FA75 ff7 func_0057FA75 */
void func_0057FA75(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    S_0057FA75_m38 *local_38e;
    int local_34g[4];
    int local_24e[2];
    int local_1Ce[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_38e = (S_0057FA75_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = 0;
    local_40k[1] = local_38e->f0E;
    local_3Ck = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_40k, (S_00663133_8 *)(int)local_34g);
    *(int *)((char *)local_24e + 2) = local_38e->f04;
    *(int *)((char *)local_24e + 6) = local_38e->f06;
    *(int *)((char *)local_1Ce + 2) = local_38e->f08;
    local_8h = local_38e->f14;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34g, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34g, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(4, D_00BA1ED0);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    if (local_38e->f02 >= 18) {
        local_14p->f0A -= (local_38e->f02 - 18) * 16;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38e->f02 >= 26) {
        local_38e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38e->f14 += local_38e->f16;
        if (local_38e->f14 < 0) {
            local_38e->f14 = 0x7000;
        }
        local_38e->f0E += local_38e->f12;
        local_38e->f02++;
    }
}

/* @draft 0x0057FC38 ff7 func_0057FC38 */
void func_0057FC38(void)
{
    int unused_44b[8];
    S_0057FC38_m24 *local_24e;
    int unused_20k[7];
    u8 local_4i;

    local_24e = (S_0057FC38_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_24e + 4), local_24e->f14, -local_24e->f12);
    local_4i = 128;
    if (local_24e->f02 >= 16) {
        local_4i -= (local_24e->f02 - 16) * 16;
    }
    D_008A610A = local_4i;
    D_008A6109 = D_008A610A;
    D_008A6108 = D_008A6109;
    D_008A610C = local_24e->f0C;
    D_008A6100 = func_00688985(1, D_00BA1ED0);
    D_008A6104 = func_00688945(1, D_00BA1ED0);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A6100, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_24e->f02 >= 24) {
        local_24e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_24e->f14 += local_24e->f16;
        if (local_24e->f14 < 0) {
            local_24e->f14 = 0x7000;
        }
        if (local_24e->f02 > 4) {
            local_24e->f0C++;
        }
        if (local_24e->f0C > 15) {
            local_24e->f0C = 15;
        }
        local_24e->f02++;
    }
}

/* @draft 0x0057FDA6 ff7 func_0057FDA6 */
void func_0057FDA6(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_0057FDA6_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int unused_8k;
    u8 local_4i;

    local_20g = (S_0057FDA6_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0x400;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_Cj = local_20g->f14;
    local_10a = local_Cj;
    local_14p = local_10a;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_14p);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    local_4i = 128;
    if (local_20g->f02 >= 16) {
        local_4i -= (local_20g->f02 - 16) * 16;
    }
    D_008A611A = local_4i;
    D_008A6119 = D_008A611A;
    D_008A6118 = D_008A6119;
    D_008A611C = 0;
    D_008A6110 = func_00688985(2, D_00BA1ED0);
    D_008A6114 = func_00688945(2, D_00BA1ED0);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A6110, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_20g->f02 >= 24) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f14 += local_20g->f16;
        if (local_20g->f14 < 0) {
            local_20g->f14 = 0x7000;
        }
        local_20g->f02++;
    }
}

/* @draft 0x0057FF4F ff7 func_0057FF4F */
void func_0057FF4F(void)
{
    int local_4Cm[8];
    S_0057FF4F_m2C *local_2Ck;
    S_0057FF4F_m28 *local_28i;
    s16 local_24g[2];
    s16 local_20d;
    int local_1Ch;
    int local_18c;
    int local_14p;
    S_0057FF4F_m10 *local_10a;
    s16 local_Cj[2];
    s16 local_8h;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_2Ck = (S_0057FF4F_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_2Ck->f0C < 18) {
            local_10a = (S_0057FF4F_m10 *)(func_005BEBC0((int)func_0058050D) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cj[0] = D_008A6140[local_2Ck->f0C];
            local_Cj[1] = D_008A61A0[local_2Ck->f0C];
            local_8h = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_Cj, (S_00663133_8 *)(int)local_4Cm);
            local_24g[0] = 0x1450;
            local_24g[1] = 0;
            local_20d = 0;
            func_006617FF((S_005D2B8F_C *)(int)local_4Cm, (P_009E5084 *)(int)local_24g, (P_00BADF18 *)(int)local_24g);
            local_24g[0] += local_2Ck->f04;
            local_24g[1] += local_2Ck->f06;
            local_20d += local_2Ck->f08;
            *(Block8 *)((char *)local_10a + 4) = *(Block8 *)local_24g;
            local_10a->f0C = (local_2Ck->f04 - local_24g[0]) / 8;
            local_10a->f0E = (local_2Ck->f06 - local_24g[1]) / 8;
            local_10a->f10 = (local_2Ck->f08 - local_20d) / 8;
            local_10a->f14 = -(local_2Ck->f14 >> 2);
            local_10a->f18 = 0;
            local_2Ck->f0C++;
        }
        if (local_2Ck->f02 > 24 && local_2Ck->f02 < 37) {
            local_18c = 0xa28;
            local_1Ch = local_18c >> 1;
            for (local_14p = 0; local_14p < 2; local_14p++) {
                local_28i = (S_0057FF4F_m28 *)(func_005BEBC0((int)func_00580444) * 32 + (int)&D_00BECDC8[0].f00);
                local_28i->f04 = local_2Ck->f04 + rand() % local_18c - local_1Ch;
                local_28i->f06 = local_2Ck->f06 + rand() % local_18c - local_1Ch;
                local_28i->f08 = local_2Ck->f08 + rand() % local_18c - local_1Ch;
            }
        }
        if (local_2Ck->f0C < 62 && local_2Ck->f02 > 45) {
            for (local_14p = 0; local_14p < 4; local_14p++) {
                local_1Ch = local_2Ck->f0C - 18;
                local_10a = (S_0057FF4F_m10 *)(func_005BEBC0((int)func_0058050D) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cj[0] = D_008A6140[local_1Ch];
                local_Cj[1] = D_008A61A0[local_1Ch];
                local_8h = 0;
                func_0066239E((P_00B3F1F0 *)(int)local_Cj, (S_00663133_8 *)(int)local_4Cm);
                local_24g[0] = 0x1450;
                local_24g[1] = 0;
                local_20d = 0;
                func_006617FF((S_005D2B8F_C *)(int)local_4Cm, (P_009E5084 *)(int)local_24g, (P_00BADF18 *)(int)local_24g);
                local_24g[0] += local_2Ck->f04;
                local_24g[1] += local_2Ck->f06;
                local_20d += local_2Ck->f08;
                *(Block8 *)((char *)local_10a + 4) = *(Block8 *)((char *)local_2Ck + 4);
                local_10a->f0C = (local_24g[0] - local_2Ck->f04) / 21;
                local_10a->f0E = (local_24g[1] - local_2Ck->f06) / 21;
                local_10a->f10 = (local_20d - local_2Ck->f08) / 21;
                local_10a->f14 = 0;
                local_10a->f16 = rand() % 0x1c00 + 0x400;
                local_10a->f18 = 1;
                local_2Ck->f0C++;
            }
        }
        if (local_2Ck->f02 == 24) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_2Ck + 4)), 373);
        } else if (local_2Ck->f02 == 45) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_2Ck + 4)), 374);
        }
        if (local_2Ck->f02 < 10) {
            D_00BF7578 = 32;
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            local_4i = local_2Ck->f02 * 358;
        } else if (local_2Ck->f02 >= 64) {
            local_4i = 0xe00 - (local_2Ck->f02 - 64) * 597;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0xe00;
        }
        if (local_2Ck->f02 == 58) {
            func_005C00C8(D_00BA1ECC);
        }
        if (local_2Ck->f02 >= 70) {
            local_4i = 0;
            D_00BF7578 = local_4i;
            local_2Ck->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_2Ck->f02++;
    }
}

/* @draft 0x00580444 ff7 func_00580444 */
void func_00580444(void)
{
    S_00580444_m4 *local_4i;

    local_4i = (S_00580444_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_008A612C = D_008A60E8[local_4i->f02];
    D_008A6120 = func_00688985(0, D_00BA1ED0);
    D_008A6124 = func_00688945(0, D_00BA1ED0);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A6120, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 11) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* @draft 0x0058050D ff7 func_0058050D */
void func_0058050D(void)
{
    S_0058050D_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_10i = (S_0058050D_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_10i->f18) {
        local_8e = local_10i->f16;
        D_008A613C = 7 - (local_10i->f02 >> 1);
        local_Cd = 14;
        local_4i = 128;
        if (local_10i->f02 >= 8) {
            local_4i -= (local_10i->f02 - 8) * 21;
        }
        D_008A613A = local_4i;
        D_008A6139 = D_008A613A;
        D_008A6138 = D_008A6139;
    } else {
        local_8e = 0x2000 - local_10i->f02 * 512;
        D_008A613C = local_10i->f02;
        local_Cd = 7;
    }
    func_005D2AB4((P_009E5084 *)((int)local_10i + 4), local_8e, local_10i->f14);
    D_008A6130 = func_00688985(0, D_00BA1ED0);
    D_008A6134 = func_00688945(0, D_00BA1ED0);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A6130, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_10i->f02 >= local_Cd) {
        local_10i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_10i->f04 += local_10i->f0C;
        local_10i->f06 += local_10i->f0E;
        local_10i->f08 += local_10i->f10;
        local_10i->f02++;
    }
}
