#include "game.h"

/* @draft 0x00579620 ff7 func_00579620 */
void func_00579620(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B9F78C) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008A3B40;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/altema", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B9F78C, local_18e);
        func_0073F54D(D_008A3B38);
    }
}

/* @draft 0x005796C1 ff7 func_005796C1 */
void func_005796C1(int arg0, int arg1)
{
    func_00579620();
    func_005796DB(arg0, arg1);
}

/* @draft 0x005796DB ff7 func_005796DB */
void func_005796DB(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00579721);
    D_00B9F788 = arg0;
    func_005BFF63(33, 64, 0);
}

/* @draft 0x00579721 ff7 func_00579721 */
void func_00579721(void)
{
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = 0xffff;
    local_4i = (s16 *)(func_005BEBC0((int)func_0057975F) * 32 + (int)&D_00BECDC8[0].f00);
}

/* @draft 0x0057975F ff7 func_0057975F */
void func_0057975F(void)
{
    S_0057975F_m14 *local_14i;
    S_0057975F_m10 *local_10d;
    int local_Cf;
    int local_8f;
    S_0057975F_m4 *local_4i;

    if (D_00DB2454) {
        return;
    }
    local_14i = (S_0057975F_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_14i->f02 < 1) {
        local_Cf = local_14i->f16;
        for (local_8f = 0; local_8f < 24; local_8f++, local_Cf++) {
            local_10d = (S_0057975F_m10 *)(func_005BEBC0((int)func_00579A07) * 32 + (int)&D_00BECDC8[0].f00);
            local_10d->f04 = 0;
            local_10d->f06 = 0xffe2;
            local_10d->f08 = 0x1000;
            local_10d->f0C = D_008A3BE8[local_Cf] * 2;
            local_10d->f0E = D_008A3C18[local_Cf] * 2;
            local_10d->f10 = D_008A3C48[local_Cf] * 4;
            local_10d->f12 = rand() % 0x1000 + 0x800;
            local_10d->f16 = local_10d->f12 >> 3 & 1;
        }
        local_14i->f16 = local_Cf;
    } else if (local_14i->f02 < 3) {
        for (local_8f = 0; local_8f < 24; local_8f++, local_Cf++) {
            local_10d = (S_0057975F_m10 *)(func_005BEBC0((int)func_00579A07) * 32 + (int)&D_00BECDC8[0].f00);
            local_10d->f04 = 0;
            local_10d->f06 = 0xffe2;
            local_10d->f08 = 0x1000;
            local_10d->f0C = rand() % 128 * 2 + (-128);
            local_10d->f0E = rand() % 128 * 2 + (-128);
            local_10d->f10 = (local_10d->f0C & 0xf) * 4 + 40;
            local_10d->f12 = rand() % 0x1000 + 0x800;
            local_10d->f16 = local_10d->f12 >> 3 & 1;
        }
    }
    if (local_14i->f02 >= 2) {
        local_10d = (S_0057975F_m10 *)(func_005BEBC0((int)func_00579B63) * 32 + (int)&D_00BECDC8[0].f00);
        local_10d->f0C = 0;
        local_10d->f0E = 18;
        local_10d->f16 = 0;
        local_4i = (S_0057975F_m4 *)(func_005BEBC0((int)func_00579CBB) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i->f04 = 0;
        local_4i->f08 = 0x242424;
        local_14i->f00 = 0xffff;
    }
    local_14i->f02++;
}

/* @draft 0x00579A07 ff7 func_00579A07 */
void func_00579A07(void)
{
    S_00579A07_m8 *local_8a;
    int unused_4m;

    local_8a = (S_00579A07_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A3BA0 = func_00428470(1, D_0099F688);
    if (local_8a->f16) {
        D_008A3B94 = (15 - local_8a->f02 >> 2) * 32;
    } else {
        D_008A3B94 = (local_8a->f02 >> 2) * 32;
    }
    D_008A3BB0 = local_8a->f12;
    D_008A3BA8 = D_008A3BB0;
    D_008A3BBA = local_8a->f04;
    D_008A3BBE = local_8a->f06;
    D_008A3BC2 = local_8a->f08;
    func_00663133((S_00663133_8 *)&D_008A3BA8);
    func_006631C7((S_00660E0B_8 *)&D_008A3BA8);
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_008A3B90, D_00BD27D8 + 112, 12, D_00C10118);
    if (!D_00DB2454) {
        local_8a->f02++;
        if (local_8a->f02 >= 15) {
            local_8a->f00 = 0xffff;
        }
        local_8a->f04 += local_8a->f0C;
        local_8a->f06 += local_8a->f0E;
        local_8a->f08 += local_8a->f10;
    }
}

/* @draft 0x00579B63 ff7 func_00579B63 */
void func_00579B63(void)
{
    s16 local_50j[2];
    s16 local_4Cj;
    S_00579B63_m48 *local_48h;
    int local_44f[4];
    int local_34[2];
    int local_2Ch[2];
    S_005D1B14_8 *local_24c;
    int local_20p[4];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_48h = (S_00579B63_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_50j[0] = 0;
    local_50j[1] = 0;
    local_4Cj = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_50j, (S_00663133_8 *)(int)local_44f);
    *(int *)((char *)local_34 + 2) = 0;
    *(int *)((char *)local_34 + 6) = -30;
    *(int *)((char *)local_2Ch + 2) = 512;
    local_8h = local_48h->f0C;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_44f, (P_00A97BB4 *)(int)&local_10a);
    func_00663133((S_00663133_8 *)(int)local_44f);
    func_006631C7((S_00660E0B_8 *)(int)local_44f);
    func_00666D40();
    local_24c = (S_005D1B14_8 *)(int)local_20p;
    local_24c->f00 = func_00688905(2, D_00B9F78C);
    local_24c->f04 = 136;
    local_24c->f08 = 0;
    local_24c->f0A = 0;
    local_24c->f0C = 0;
    local_24c->f0E = 0;
    D_00C10118 = func_005D1B14(local_24c, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_48h->f02 >= 32) {
        local_48h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_48h->f02 < 20) {
            local_48h->f0C += local_48h->f0E;
        }
        local_48h->f02++;
    }
}

/* @draft 0x00579CBB ff7 func_00579CBB */
void func_00579CBB(void)
{
    S_00579CBB_m10 *local_10i;
    S_00579CBB_mC *local_Cd;
    int local_8e;
    S_00579CBB_m4 *local_4i;

    local_4i = (S_00579CBB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4i->f02 < 32) {
        local_Cd = (S_00579CBB_mC *)func_00660AC0(0);
        local_Cd->f00 = D_00BD27D8 + 112;
        local_Cd->f08 = func_00666D07();
        local_Cd->f3C = 6;
        local_Cd->f40 = 30;
        local_Cd->f44 = local_4i->f04;
        D_00C10118 = func_0057A17A(local_Cd, local_4i->f02);
    } else {
        local_Cd = (S_00579CBB_mC *)func_00660AC0(0);
        local_Cd->f00 = D_00BD27D8 + 112;
        local_Cd->f08 = func_00666D07();
        local_Cd->f3C = 3;
        local_Cd->f40 = 30;
        local_Cd->f44 = local_4i->f08;
        D_00C10118 = func_0057A2FC(local_Cd, local_4i->f02 - 32);
    }
    if (local_4i->f02 == 32) {
        local_10i = (S_00579CBB_m10 *)(func_005BEBC0((int)func_00579FF2) * 32 + (int)&D_00BECDC8[0].f00);
        local_10i->f0C = 0x1000;
        local_10i->f0E = 512;
        local_10i->f10 = 0;
        local_10i->f12 = 10;
        local_10i->f14 = 10;
        local_10i->f16 = 1;
        local_10i = (S_00579CBB_m10 *)(func_005BEBC0((int)func_00579FF2) * 32 + (int)&D_00BECDC8[0].f00);
        local_10i->f0C = 100;
        local_10i->f0E = 552;
        local_10i->f10 = 0;
        local_10i->f12 = 4;
        local_10i->f14 = 4;
        local_10i->f16 = 1;
        D_00BEE214 |= 7;
        D_00BF757A = 0;
        D_00BF7579 = D_00BF757A;
        D_00BF7578 = D_00BF7579;
        D_00B9F790 = 0x1000;
    }
    if (local_4i->f02 >= 74) {
        if (local_4i->f02 == 75) {
            D_00BEE214 &= 0xf8;
        }
        D_00B9F790 = 0x1000 - (local_4i->f02 - 74) * 409;
        if (D_00B9F790 < 0) {
            D_00B9F790 = 0;
        }
    }
    if (local_4i->f02 >= 84) {
        D_00B9F790 = 0;
        local_4i->f00 = 0xffff;
        func_0073BF7B(310, 15);
        func_0073BF7B(311, 15);
    }
    D_00BF757C = D_00B9F790;
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 78) {
            for (local_8e = 0; local_8e < 10; local_8e++) {
                if (D_00B9F788 & 1 << local_8e) {
                    func_005C00C8(local_8e);
                }
            }
        }
        if (local_4i->f02 < 32) {
            local_4i->f04 += 0x80808;
            if (local_4i->f04 > 0xffffff) {
                local_4i->f04 = 0xffffff;
            }
        } else {
            local_4i->f08 -= 0x20202;
            if (local_4i->f08 < 0x10101) {
                local_4i->f08 = 0x10101;
            }
        }
        local_4i->f02++;
    }
}

/* @draft 0x00579FF2 ff7 func_00579FF2 */
void func_00579FF2(void)
{
    int unused_44d[2];
    S_00579FF2_m3C *local_3Cl;
    int unused_38p[5];
    S_005D1B14_8 *local_24e;
    int local_20b[4];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_3Cl = (S_00579FF2_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = local_3Cl->f0C;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)D_008A3BC8, (P_00A97BB4 *)(int)&local_10);
    D_00B9F784 = 0;
    D_00B9F780 = D_00B9F784;
    D_00B9F782 = local_3Cl->f02 * -local_3Cl->f14 - 500;
    func_0066239E((P_00B3F1F0 *)&D_00B9F780, (S_00663133_8 *)D_008A3BC8);
    func_00663133((S_00663133_8 *)D_008A3BC8);
    func_006631C7((S_00660E0B_8 *)D_008A3BC8);
    func_00666D40();
    local_24e = (S_005D1B14_8 *)(int)local_20b;
    local_24e->f00 = func_00688905(3, D_00B9F78C);
    local_24e->f04 = 8;
    local_24e->f08 = 0;
    local_24e->f0A = 128;
    local_24e->f0C = 32;
    local_24e->f0E = 0;
    if (local_3Cl->f02 == 40) {
        local_3Cl->f00 = 0xffff;
    }
    if (local_3Cl->f02 >= 28) {
        local_24e->f0A -= (local_3Cl->f02 - 28) * 10;
    }
    D_00C10118 = func_005D1B14(local_24e, D_00BD27D8 + 112, 12, D_00C10118);
    if (D_00DB2454) {
    } else {
        local_3Cl->f10 += local_3Cl->f12;
        local_3Cl->f02++;
    }
}

/* @draft 0x0057A17A ff7 func_0057A17A */
S_0044246C_m50 *func_0057A17A(S_00579CBB_mC *arg0, s16 arg1)
{
    int unused_34d;
    int local_30;
    int unused_2Ce;
    int local_28g;
    int local_24e;
    int local_20b;
    S_0057A17A_m1C *local_1Cc;
    int local_18a;
    int unused_14i[3];
    int local_8h;
    int unused_4m;

    local_1Cc = (S_0057A17A_m1C *)arg0->f08;
    local_28g = arg0->f40;
    local_18a = 0;
    local_20b = 319;
    local_30 = arg0->f3C << 16;
    local_8h = arg0->f44;
    for (local_24e = 0; local_24e < local_28g; local_24e++) {
        *(int *)((char *)local_1Cc + 24) = local_18a;
        *(int *)((char *)local_1Cc + 32) = local_20b;
        local_18a += local_30;
        local_20b += local_30;
        *(int *)((char *)local_1Cc + 8) = local_18a;
        *(int *)((char *)local_1Cc + 16) = local_20b;
        local_1Cc->f1C = local_8h;
        local_1Cc->f14 = local_8h;
        local_1Cc->f0C = local_8h;
        local_1Cc->f04 = local_8h;
        local_1Cc->f00 = local_1Cc->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_1Cc + 7) = 58;
        local_1Cc->f18 <<= 1;
        local_1Cc->f1A <<= 1;
        local_1Cc->f10 <<= 1;
        local_1Cc->f12 <<= 1;
        local_1Cc->f08 <<= 1;
        local_1Cc->f0A <<= 1;
        local_1Cc->f20 <<= 1;
        local_1Cc->f22 <<= 1;
        func_006669F7(0.2f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)local_1Cc);
    }
    return (S_0044246C_m50 *)local_1Cc;
}

/* @draft 0x0057A2FC ff7 func_0057A2FC */
S_0044246C_m50 *func_0057A2FC(S_00579CBB_mC *arg0, s16 arg1)
{
    int unused_38d;
    int local_34h;
    int unused_30c;
    int local_2Ci;
    int local_28;
    int local_24e;
    S_0057A2FC_m20 *local_20b;
    int local_1Cf;
    int unused_18k;
    int local_14n;
    int unused_10i[2];
    int local_8h;
    int unused_4m;

    local_20b = (S_0057A2FC_m20 *)arg0->f08;
    local_2Ci = arg0->f40;
    local_1Cf = (int)D_005A0000;
    local_24e = (int)D_005A013F;
    local_34h = arg0->f3C << 16;
    local_8h = 0;
    local_14n = arg0->f44;
    for (local_28 = 0; local_28 < local_2Ci; local_28++) {
        if (local_28 < arg1) {
            local_1Cf -= local_34h;
            local_24e -= local_34h;
            continue;
        }
        *(int *)((char *)local_20b + 24) = local_1Cf;
        *(int *)((char *)local_20b + 32) = local_24e;
        local_1Cf -= local_34h;
        local_24e -= local_34h;
        *(int *)((char *)local_20b + 8) = local_1Cf;
        *(int *)((char *)local_20b + 16) = local_24e;
        local_20b->f1C = local_8h;
        local_20b->f14 = local_8h;
        local_8h += local_14n;
        if (local_8h > 0xffffff) {
            local_8h = 0xffffff;
        }
        local_20b->f0C = local_8h;
        local_20b->f04 = local_8h;
        local_20b->f00 = local_20b->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_20b + 7) = 58;
        local_20b->f18 <<= 1;
        local_20b->f1A <<= 1;
        local_20b->f10 <<= 1;
        local_20b->f12 <<= 1;
        local_20b->f08 <<= 1;
        local_20b->f0A <<= 1;
        local_20b->f20 <<= 1;
        local_20b->f22 <<= 1;
        func_006669F7(0.2f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)local_20b);
    }
    local_1Cf = (int)D_005A0000;
    local_24e = (int)D_005A013F;
    local_8h = 0;
    local_14n = arg0->f44;
    for (local_28 = 0; local_28 < local_2Ci; local_28++) {
        if (local_28 < arg1) {
            local_1Cf += local_34h;
            local_24e += local_34h;
            continue;
        }
        *(int *)((char *)local_20b + 8) = local_1Cf;
        *(int *)((char *)local_20b + 16) = local_24e;
        local_1Cf += local_34h;
        local_24e += local_34h;
        *(int *)((char *)local_20b + 24) = local_1Cf;
        *(int *)((char *)local_20b + 32) = local_24e;
        local_20b->f0C = local_8h;
        local_20b->f04 = local_8h;
        local_8h += local_14n;
        if (local_8h > 0xffffff) {
            local_8h = 0xffffff;
        }
        local_20b->f1C = local_8h;
        local_20b->f14 = local_8h;
        local_20b->f00 = local_20b->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_20b + 7) = 58;
        local_20b->f18 <<= 1;
        local_20b->f1A <<= 1;
        local_20b->f10 <<= 1;
        local_20b->f12 <<= 1;
        local_20b->f08 <<= 1;
        local_20b->f0A <<= 1;
        local_20b->f20 <<= 1;
        local_20b->f22 <<= 1;
        func_006669F7(0.2f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)local_20b);
    }
    return (S_0044246C_m50 *)local_20b;
}
