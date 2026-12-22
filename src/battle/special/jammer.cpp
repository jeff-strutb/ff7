#include "game.h"

/* @draft 0x00521F80 ff7 func_00521F80 */
void func_00521F80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4F3F8) {
        local_E4o = 11;
        local_4i = (S_00428FFC_mC *)D_00893DA8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/JAMMER", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4F3F8, local_18e);
    }
}

/* @draft 0x00522010 ff7 func_00522010 */
void func_00522010(int arg0, int arg1)
{
    func_00522025(arg0, arg1);
}

/* @draft 0x00522025 ff7 func_00522025 */
void func_00522025(int arg0, int arg1)
{
    func_00521F80();
    func_005BFCAE(arg0, arg1, 4, (int)func_00522046);
}

/* @draft 0x00522046 ff7 func_00522046 */
void func_00522046(int arg0, int arg1)
{
    S_00522046_m4 *local_4i;

    local_4i = (S_00522046_m4 *)(func_005BEBC0((int)func_005220DB) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
    func_00430CA2(286, arg1, 0);
}

/* @draft 0x005220DB ff7 func_005220DB */
void func_005220DB(void)
{
    s16 local_4Cm[2];
    s16 local_48g;
    int local_44h;
    s16 local_40f[2];
    s16 local_3C;
    int local_38c[4];
    int local_28e[2];
    int local_20c[2];
    S_005220DB_m18 *local_18p;
    int unused_14k;
    s16 local_10n;
    s16 local_Cj;
    S_005220DB_m8 *local_8h;
    s16 local_4i;

    local_8h = (S_005220DB_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8h->f02 < 20) {
            local_18p = (S_005220DB_m18 *)(func_005BEBC0((int)func_0052280B) * 32 + (int)&D_00BECDC8[0].f00);
            local_18p->f04 = local_8h->f04;
            local_18p->f06 = local_8h->f06;
            local_18p->f08 = local_8h->f08;
            local_18p->f0C = (local_8h->f0C - local_8h->f04) / 15;
            local_18p->f0E = (local_8h->f0E - local_8h->f06) / 15;
            local_18p->f10 = (local_8h->f10 - local_8h->f08) / 15;
            local_Cj = rand() % 0x1000;
            local_40f[0] = func_00661FBD(local_Cj) * 60 >> 12;
            local_40f[1] = func_00661FF8(local_Cj) * 60 >> 12;
            local_3C = 0;
            local_48g = 0;
            local_4Cm[0] = local_48g;
            local_18p->f16 = func_00662033(local_8h->f0C - local_8h->f04, local_8h->f10 - local_8h->f08);
            local_4Cm[1] = local_18p->f16;
            func_00662598((P_009E5084 *)(int)local_4Cm, (S_005D2B8F_C *)(int)local_38c);
            *(int *)((char *)local_28e + 2) = local_18p->f0C;
            *(int *)((char *)local_28e + 6) = local_18p->f0E;
            *(int *)((char *)local_20c + 2) = local_18p->f10;
            func_00663133((S_00663133_8 *)(int)local_38c);
            func_006631C7((S_00660E0B_8 *)(int)local_38c);
            func_00662A63((P_009E5084 *)(int)local_40f, (S_00662A63_C *)((int)local_18p + 12), (int *)(int)&local_44h);
            local_18p->f14 = rand() % 7;
        }
        if (local_8h->f02 == 24) {
            local_18p = (S_005220DB_m18 *)(func_005BEBC0((int)func_00522691) * 32 + (int)&D_00BECDC8[0].f00);
            local_18p->f04 = local_8h->f0C;
            local_18p->f06 = local_8h->f0E;
            local_18p->f08 = local_8h->f10;
            func_00430CA2(393, local_8h->f1C, 0);
        }
        if (local_8h->f02 > 24 && local_8h->f02 < 36) {
            for (local_10n = 0; local_10n < 2; local_10n++) {
                local_18p = (S_005220DB_m18 *)(func_005BEBC0((int)func_00522557) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_8h->f1C, D_00BD2828[local_8h->f1C].f2B, (P_00BADF18 *)((int)local_18p + 4));
                local_18p->f04 += rand() % 0x4b0 - 600;
                local_18p->f06 += rand() % 0x4b0 - 600;
                local_18p->f08 += rand() % 0x4b0 - 600;
                local_18p->f14 = rand() % 3;
                local_18p->f18 = rand() % 3 * 0x800 + 0x1000;
                local_4i = rand() % 0x1000;
                local_40f[0] = func_00661FBD(local_4i) * 60 >> 12;
                local_40f[1] = func_00661FF8(local_4i) * 60 >> 12;
                local_3C = 0;
                local_48g = 0;
                local_4Cm[0] = local_48g;
                local_4Cm[1] = rand() % 0x1000;
                func_00662598((P_009E5084 *)(int)local_4Cm, (S_005D2B8F_C *)(int)local_38c);
                *(int *)((char *)local_20c + 2) = 0;
                *(int *)((char *)local_28e + 6) = *(int *)((char *)local_20c + 2);
                *(int *)((char *)local_28e + 2) = *(int *)((char *)local_28e + 6);
                func_00663133((S_00663133_8 *)(int)local_38c);
                func_006631C7((S_00660E0B_8 *)(int)local_38c);
                func_00662A63((P_009E5084 *)(int)local_40f, (S_00662A63_C *)((int)local_18p + 12), (int *)(int)&local_44h);
            }
        }
        if (local_8h->f02 == 30) {
            func_005C00C8(local_8h->f1C);
        }
        local_8h->f02++;
        if (local_8h->f02 == 50) {
            local_8h->f00 = 0xffff;
        }
    }
}

/* @draft 0x00522557 ff7 func_00522557 */
void func_00522557(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_00522557_m4 *local_4i;

    local_4i = (S_00522557_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = 8;
    local_Cd = 9;
    local_8e = 10;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_00893E94 = local_4i->f02;
    D_00893E88 = func_00688985(*(int *)((char *)&local_10i + local_4i->f14 * 4), D_00B4F3F8);
    D_00893E8C = func_00688945(*(int *)((char *)&local_10i + local_4i->f14 * 4), D_00B4F3F8);
    D_00B4F3F0 = func_005D1F6B((S_005D1F6B_8 *)&D_00893E88, D_00BD27D8 + 112, 12, D_00B4F3F0);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_00893E88) {
            local_4i->f02++;
            if (local_4i->f02 >= D_00893E88->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00522691 ff7 func_00522691 */
void func_00522691(void)
{
    int local_5Cm;
    int local_58[9];
    s16 local_34f;
    s16 local_30g[2];
    s16 local_2Ch;
    s16 local_28b;
    s16 local_24p[8];
    s16 local_14a;
    int unused_10i;
    S_00522691_mC *local_Ck;
    int unused_8l[2];

    local_Ck = (S_00522691_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893E98 = func_00688905(0, D_00B4F3F8);
    for (local_14a = 0; local_14a < 3; local_14a++) {
        *(s16 *)((char *)&local_28b + local_14a * 2) = 0;
        local_30g[local_14a + 1] = 0;
        *(s16 *)((char *)&local_34f + local_14a * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_Ck + 4), (P_00A21A58 *)(int)(char *)((char *)local_24p + 2), (int *)(int)&local_5Cm);
    local_24p[0] = local_Ck->f02 * 600 + 0x800;
    local_2Ch = local_24p[0];
    local_34f = local_2Ch;
    func_00662598((P_009E5084 *)D_00893EA8, (S_005D2B8F_C *)(int)local_58);
    func_006619F6((S_00663133_8 *)(int)&local_34f, (S_005D2B8F_C *)(int)local_58);
    func_00663133((S_00663133_8 *)(int)&local_34f);
    func_006631C7((S_00660E0B_8 *)(int)&local_34f);
    func_00662E1F(0, 0, 0);
    D_00893EA2 = local_Ck->f02 * 256;
    D_00B4F3F0 = func_005D1B14((S_005D1B14_8 *)&D_00893E98, D_00BD27D8 + 112, 12, D_00B4F3F0);
    if (D_00DB2454) {
    } else {
        local_Ck->f02++;
        if (local_Ck->f02 == 15) {
            local_Ck->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052280B ff7 func_0052280B */
void func_0052280B(void)
{
    s16 local_74i[2];
    s16 local_70j;
    int local_6Cj[8];
    s16 local_4Ck;
    s16 local_48e[2];
    s16 local_44f;
    s16 local_40g;
    int unused_3Cc;
    s16 local_38d[8];
    int local_28b;
    int local_24c;
    int local_20p;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    s16 local_Ck;
    int local_8i;
    S_0052280B_m4 *local_4i;

    local_4i = (S_0052280B_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28b = 1;
    local_24c = 2;
    local_20p = 3;
    local_1Cc = 4;
    local_18a = 5;
    local_14n = 6;
    local_10o = 7;
    local_74i[1] = 0;
    local_74i[0] = 0;
    local_70j = local_4i->f02 * 256;
    for (local_Ck = 0; local_Ck < 3; local_Ck++) {
        *(s16 *)((char *)&local_44f + local_Ck * 6) = 0;
        *(s16 *)((char *)local_48e + local_Ck * 6 + 2) = 0;
        *(s16 *)((char *)local_48e + local_Ck * 6) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_38d + 2), (int *)(int)&local_8i);
    local_38d[0] = 0x1400;
    local_40g = local_38d[0];
    local_48e[0] = local_40g;
    func_00662598((P_009E5084 *)(int)local_74i, (S_005D2B8F_C *)(int)local_6Cj);
    func_006619F6((S_00663133_8 *)(int)local_48e, (S_005D2B8F_C *)(int)local_6Cj);
    func_00663133((S_00663133_8 *)(int)local_48e);
    func_006631C7((S_00660E0B_8 *)(int)local_48e);
    local_4Ck = local_4i->f02 < 12 ? 8 : 20 - local_4i->f02;
    D_00893EB0 = func_00688985(*(int *)((char *)&local_28b + local_4i->f14 * 4), D_00B4F3F8);
    D_00893EB4 = func_00688945(*(int *)((char *)&local_28b + local_4i->f14 * 4), D_00B4F3F8);
    D_00893EBA = local_4Ck * 16;
    D_00893EB9 = D_00893EBA;
    D_00893EB8 = D_00893EB9;
    D_00B4F3F0 = func_005D1F6B((S_005D1F6B_8 *)&D_00893EB0, D_00BD27D8 + 112, 12, D_00B4F3F0);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}
