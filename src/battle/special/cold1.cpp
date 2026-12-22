#include "game.h"

/* @draft 0x0054C850 ff7 func_0054C850 */
void func_0054C850(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B60668) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_0089C5A8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/COLD1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B60668, local_18e);
    }
}

/* @draft 0x0054C8E0 ff7 func_0054C8E0 */
void func_0054C8E0(int arg0, int arg1)
{
    s16 local_4i;

    func_0054C850();
    D_00B60008 = (S_0044246C_m50 *)D_00D7FB00;
    D_00B60020 = 0;
    D_00B60010 = 0x1a00;
    D_00B60014 = 0x1000;
    D_00B60018 = 0x1a00;
    D_00B60000 = 0;
    func_005BFCAE(arg0, arg1, 4, (int)func_0054C982);
    func_00430CA2(176, arg1, 64);
    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B60028[local_4i].f00 = 0;
    }
}

/* @draft 0x0054C982 ff7 func_0054C982 */
void func_0054C982(int arg0, int arg1)
{
    S_0054C982_m4 *local_4i;

    local_4i = (S_0054C982_m4 *)(func_005BEBC0((int)func_0054C9F8) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0054C9F8 ff7 func_0054C9F8 */
void func_0054C9F8(void)
{
    S_0054C9F8_m1C *local_1Ck;
    int unused_18b;
    s16 local_14d;
    s16 local_10c;
    S_0054C9F8_mC *local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_Ch = (S_0054C9F8_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Ch->f02) {
            D_00B60004 = func_00662033(local_Ch->f0C - local_Ch->f04, local_Ch->f10 - local_Ch->f08);
            local_1Ck = (S_0054C9F8_m1C *)(func_005BEBC0((int)func_0054CEBC) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f04 = local_Ch->f04;
            local_1Ck->f06 = local_Ch->f06;
            local_1Ck->f08 = local_Ch->f08;
            local_1Ck->f0C = (local_Ch->f0C - local_Ch->f04) / 20;
            local_1Ck->f0E = 0;
            local_1Ck->f10 = (local_Ch->f10 - local_Ch->f08) / 20;
            local_1Ck->f14 = D_00B60004;
            local_1Ck = (S_0054C9F8_m1C *)(func_005BEBC0((int)func_0054D32C) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f04 = local_Ch->f04;
            local_1Ck->f06 = local_Ch->f06;
            local_1Ck->f08 = local_Ch->f08;
            local_1Ck->f10 = 0x400;
            local_1Ck->f0E = D_00B60004 - 0x400;
            local_8g = local_Ch->f0C - local_Ch->f04;
            local_4i = local_Ch->f10 - local_Ch->f08;
            local_10c = func_006631F6(local_8g * local_8g + local_4i * local_4i);
            local_1Ck->f18 = local_10c * 0x1500 / 0xaf0;
            local_1Ck->f1A = local_10c * 0x1500 / 0xaf0;
        }
        if (local_Ch->f02 == 20) {
            local_1Ck = (S_0054C9F8_m1C *)(func_005BEBC0((int)func_0054D4A1) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f0C = func_00661FF8(D_00B60004 + 0x800) * 30 >> 12;
            local_1Ck->f10 = func_00661FBD(D_00B60004 + 0x800) * 30 >> 12;
            local_1Ck->f04 = local_Ch->f0C - local_1Ck->f0C * 10;
            local_1Ck->f06 = local_Ch->f0E + 400;
            local_1Ck->f08 = local_Ch->f10 - local_1Ck->f10 * 10;
        }
        if (local_Ch->f02 == 40) {
            func_005C00C8(local_Ch->f1C);
            func_00430CA2(149, local_Ch->f1C, 64);
        }
        if (local_Ch->f02 > 36 && local_Ch->f02 < 44) {
            for (local_14d = 0; local_14d < 2; local_14d++) {
                local_1Ck = (S_0054C9F8_m1C *)(func_005BEBC0((int)func_0054CDEB) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_Ch->f1C, D_00BD2828[local_Ch->f1C].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
                local_1Ck->f04 += rand() % 1000 - 500;
                local_1Ck->f06 += rand() % 1000 - 500;
                local_1Ck->f08 += rand() % 1000 - 500;
            }
        }
        local_Ch->f02++;
        if (local_Ch->f02 == 50) {
            local_Ch->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054CDEB ff7 func_0054CDEB */
void func_0054CDEB(void)
{
    S_0054CDEB_m4 *local_4i;

    local_4i = (S_0054CDEB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C5E8 = func_00688985(2, D_00B60668);
    D_0089C5EC = func_00688945(2, D_00B60668);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_0089C5F4 = local_4i->f02;
    D_00B60008 = func_005D1F6B((S_005D1F6B_8 *)&D_0089C5E8, D_00BD27D8 + 112, 12, D_00B60008);
    if (!D_00DB2454 && D_0089C5E8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089C5E8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054CEBC ff7 func_0054CEBC */
void func_0054CEBC(void)
{
    S_0054CEBC_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_0054D0B2_8 *local_4i;

    local_4i = (S_0054D0B2_8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0054D0B2(local_4i);
    if (D_00DB2454) {
    } else {
        if (local_4i->f1A) {
            local_4i->f1A += 8;
        }
        if (local_4i->f02 > 0 && local_4i->f02 < 20) {
            for (local_8e = 0; local_8e < 8; local_8e++) {
                local_10i = func_0054D04D();
                if (local_10i) {
                    local_10i->f02 = rand() % 512;
                    local_10i->f04 = rand() & 0xfff;
                }
            }
        }
        local_8e = 0;
        for (local_Cd = 0; local_8e < 200; local_8e++) {
            if (D_00B60028[local_8e].f00) {
                local_Cd++;
                D_00B60028[local_8e].f04 -= 128;
                D_00B60028[local_8e].f06++;
                if (D_00B60028[local_8e].f06 == 25) {
                    D_00B60028[local_8e].f00 = 0;
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 > 20 && !local_Cd) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054D04D ff7 func_0054D04D */
S_0054CEBC_m10 *func_0054D04D(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00B60028[local_4i].f00) {
            D_00B60028[local_4i].f00 = 1;
            D_00B60028[local_4i].f06 = 0;
            return (S_0054CEBC_m10 *)((int)&D_00B60028[0].f00 + local_4i * 8);
        }
    }
    return 0;
}

/* @draft 0x0054D0B2 ff7 func_0054D0B2 */
void func_0054D0B2(S_0054D0B2_8 *arg0)
{
    s16 local_4Cm[2];
    s16 local_48g;
    int local_44h;
    s16 local_40g[2];
    s16 local_3Cg;
    s16 local_38d;
    S_00669EEE_m64 *local_34c;
    int local_30p;
    s16 local_2Cd;
    int local_28o[8];
    s16 local_8h;
    int local_4i;

    local_48g = 0;
    local_4Cm[0] = local_48g;
    local_4Cm[1] = arg0->f14;
    func_00662598((P_009E5084 *)(int)local_4Cm, (S_005D2B8F_C *)(int)local_28o);
    local_8h = 0;
    for (local_38d = 0; local_8h < 200; local_8h++) {
        if (D_00B60028[local_8h].f00) {
            local_38d++;
            local_40g[0] = func_00661FBD(D_00B60028[local_8h].f04) * D_00B60028[local_8h].f02 * D_00B60028[local_8h].f06 / 20 * 256 >> 20;
            local_40g[1] = func_00661FF8(D_00B60028[local_8h].f04) * D_00B60028[local_8h].f02 * D_00B60028[local_8h].f06 / 20 * 256 >> 20;
            local_3Cg = 0;
            func_006617FF((S_005D2B8F_C *)(int)local_28o, (P_009E5084 *)(int)local_40g, (P_00BADF18 *)(int)local_40g);
            local_40g[0] += arg0->f04 + arg0->f0C * D_00B60028[local_8h].f06;
            local_40g[1] += arg0->f06 + arg0->f0E * D_00B60028[local_8h].f06;
            local_3Cg += arg0->f08 + arg0->f10 * D_00B60028[local_8h].f06;
            func_00663133((S_00663133_8 *)D_00BEE1E0);
            func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
            func_00666D40();
            local_34c = (S_00669EEE_m64 *)D_00B60008;
            local_34c->f00 = local_34c->f00 & 0xffffff | 0x2000000;
            local_34c->f07 = 104;
            local_34c->f07 = 106;
            local_30p = func_00667605((P_00A9D7E0 *)(int)local_40g, (int)&local_4i, (int *)(int)&local_44h);
            local_2Cd = D_00B60028[local_8h].f06 < 17 ? 8 : 25 - D_00B60028[local_8h].f06;
            local_34c->f04 = local_2Cd * 128 >> 3;
            local_34c->f05 = local_2Cd * 128 >> 3;
            local_34c->f06 = local_2Cd * 128 >> 3;
            func_00669EEE(local_34c);
        }
    }
}

/* @draft 0x0054D32C ff7 func_0054D32C */
void func_0054D32C(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_0054D32C_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0054D32C_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089C5F8 = func_00688905(0, D_00B60668);
    local_24o->f0C = -local_24o->f02 * 128;
    func_00662598((P_009E5084 *)((int)local_24o + 12), (S_005D2B8F_C *)(int)local_54g);
    D_00B60014 = local_24o->f18;
    D_00B60018 = 0x1a00;
    D_00B60010 = D_00B60018;
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)&D_00B60010);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089C602 = D_00B60020 * 16;
    D_00B60008 = func_005D1B14((S_005D1B14_8 *)&D_0089C5F8, D_00BD27D8 + 112, 12, D_00B60008);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 8) {
            D_00B60020++;
        }
        if (local_24o->f02 > 25) {
            D_00B60020--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 33) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0054D4A1 ff7 func_0054D4A1 */
void func_0054D4A1(void)
{
    int unused_44b[4];
    S_0054D4A1_m34 *local_34g;
    int local_30e[8];
    int local_10c;
    int local_Ch;
    int local_8g;
    int unused_4m;

    local_34g = (S_0054D4A1_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    Matrix local_64j = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    D_0089C608 = func_00688905(1, D_00B60668);
    local_8g = local_34g->f02 * 480;
    local_Ch = local_8g;
    local_10c = local_Ch;
    func_00662E50((S_005D2B8F_C *)(int)&local_64j, (P_00A97BB4 *)(int)&local_10c);
    *(int *)((char *)&local_64j + 18) = local_34g->f04;
    *(int *)((char *)&local_64j + 22) = local_34g->f06;
    *(int *)((char *)&local_64j + 26) = local_34g->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)&local_64j, (S_00660E0B_8 *)(int)local_30e);
    func_00663133((S_00663133_8 *)(int)local_30e);
    func_006631C7((S_00660E0B_8 *)(int)local_30e);
    D_0089C612 = D_00B60000 * 512;
    func_00662E1F(0, 0, 0);
    D_00B60008 = func_005D1B14((S_005D1B14_8 *)&D_0089C608, D_00BD27D8 + 112, 12, D_00B60008);
    if (D_00DB2454) {
        return;
    }
    local_34g->f06 += 40;
    local_34g->f04 += local_34g->f0C;
    local_34g->f08 += local_34g->f10;
    if (local_34g->f02 > 12) {
        D_00B60000++;
    }
    local_34g->f02++;
    if (local_34g->f02 == 20) {
        local_34g->f00 = 0xffff;
    }
}
