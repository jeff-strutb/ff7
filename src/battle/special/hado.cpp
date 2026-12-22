#include "game.h"

/* @draft 0x0050B7C0 ff7 func_0050B7C0 */
void func_0050B7C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B411DC) {
        local_E4o = 14;
        local_4i = (S_00428FFC_mC *)D_0088EBB0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/HADO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B411DC, local_18e);
    }
}

/* @draft 0x0050B850 ff7 func_0050B850 */
void func_0050B850(int arg0, int arg1)
{
    D_00B411D0 = 16;
    D_00B411D8 = 8;
    D_00B411D4 = 8;
    func_0050B7C0();
    func_0050B885(arg0, arg1);
}

/* @draft 0x0050B885 ff7 func_0050B885 */
void func_0050B885(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_0050B8A1);
}

/* @draft 0x0050B8A1 ff7 func_0050B8A1 */
void func_0050B8A1(int arg0, int arg1)
{
    s16 local_10i[2];
    s16 local_Cd;
    S_0050B8A1_m8 *local_8e;
    int unused_4m;

    local_8e = (S_0050B8A1_m8 *)(func_005BEBC0((int)func_0050B9A6) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f31, (P_00BADF18 *)((int)local_8e + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8e + 12));
    local_10i[0] = local_8e->f0C - local_8e->f04;
    local_10i[1] = local_8e->f0E - local_8e->f06;
    local_Cd = local_8e->f10 - local_8e->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_10i, (S_005D2B8F_C *)D_00B411A0);
    local_8e->f1C = arg0;
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0xc00, 10);
    func_00430CA2(250, arg1, 64);
}

/* @draft 0x0050B9A6 ff7 func_0050B9A6 */
void func_0050B9A6(void)
{
    int unused_30e[3];
    S_0050B9A6_m24 *local_24i;
    int unused_20a;
    s16 local_1Ch;
    s16 local_18b;
    S_0050B9A6_m14 *local_14p;
    s16 local_10n[2];
    s16 local_Ck;
    int unused_8l[2];

    local_14p = (S_0050B9A6_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_14p->f02) {
            local_24i = (S_0050B9A6_m24 *)(func_005BEBC0((int)func_0050C72F) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
        }
        if (!local_14p->f02) {
            local_24i = (S_0050B9A6_m24 *)(func_005BEBC0((int)func_0050C85D) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
            local_10n[0] = local_14p->f0C - local_24i->f04;
            local_10n[1] = local_14p->f0E - local_24i->f06;
            local_Ck = local_14p->f10 - local_24i->f08;
            local_18b = func_006631F6(local_10n[0] * local_10n[0] + local_10n[1] * local_10n[1] + local_Ck * local_Ck);
            local_24i->f18 = local_18b * 0x1200 / 0xbb8;
            local_24i->f1A = 0;
            local_24i = (S_0050B9A6_m24 *)(func_005BEBC0((int)func_0050CA1B) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
            local_24i->f18 = local_18b;
            local_24i->f1A = 0;
        }
        if (local_14p->f02 > 6 && local_14p->f02 < 14) {
            for (local_1Ch = 0; local_1Ch < 2; local_1Ch++) {
                local_24i = (S_0050B9A6_m24 *)(func_005BEBC0((int)func_0050C65E) * 32 + (int)&D_00BECDC8[0].f00);
                local_24i->f04 = local_14p->f0C + rand() % 0x4b0 + (-600);
                local_24i->f06 = local_14p->f0E + rand() % 0x4b0 + (-600);
                local_24i->f08 = local_14p->f10 + rand() % 0x4b0 + (-600);
            }
        }
        if (local_14p->f02 == 10) {
            local_24i = (S_0050B9A6_m24 *)(func_005BEBC0((int)func_0050C191) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f0C;
            local_24i->f06 = 0;
            local_24i->f08 = local_14p->f10;
            local_24i->f16 = 0;
            local_24i = (S_0050B9A6_m24 *)(func_005BEBC0((int)func_0050C060) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f0C;
            local_24i->f06 = 0xfed4;
            local_24i->f08 = local_14p->f10;
            for (local_1Ch = 0; local_1Ch < 20; local_1Ch++) {
                local_24i = (S_0050B9A6_m24 *)(func_005BEBC0((int)func_0050BDB8) * 32 + (int)&D_00BECDC8[0].f00);
                local_24i->f04 = local_14p->f0C;
                local_24i->f08 = local_14p->f10;
                local_24i->f06 = 0;
                func_005D2F8C(-250, 100, (P_00BADF18 *)((int)local_24i + 12));
                local_24i->f16 = rand() % 7;
            }
            func_00430CA2(374, local_14p->f1C, 64);
        }
        if (local_14p->f02 == 35) {
            func_005C00C8(local_14p->f1C);
        }
        local_14p->f02++;
        if (local_14p->f02 == 45) {
            local_14p->f00 = 0xffff;
            func_005BFBD5(0, 10);
        }
    }
}

/* @draft 0x0050BDB8 ff7 func_0050BDB8 */
void func_0050BDB8(void)
{
    s16 local_58j[2];
    s16 local_54g;
    int local_50h[8];
    s16 local_30g;
    s16 local_2Cg;
    s16 local_28e[2];
    s16 local_24c;
    s16 local_20p;
    s16 local_1Cd[8];
    s16 local_Cj;
    int local_8h;
    S_0050BDB8_m4 *local_4i;

    local_4i = (S_0050BDB8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cg + local_Cj * 2) = 0;
    }
    local_30g = local_4i->f02 < 22 ? 8 : 30 - local_4i->f02;
    local_58j[1] = 0;
    local_58j[0] = local_58j[1];
    local_54g = local_4i->f14;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x2000;
    local_24c = local_1Cd[0];
    local_2Cg = local_24c;
    func_00662598((P_009E5084 *)(int)local_58j, (S_005D2B8F_C *)(int)local_50h);
    func_006619F6((S_00663133_8 *)(int)&local_2Cg, (S_005D2B8F_C *)(int)local_50h);
    func_00663133((S_00663133_8 *)(int)&local_2Cg);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cg);
    D_0088ECE4 = local_4i->f16;
    if (local_30g == 8) {
        D_0088ECE3 = 44;
        D_0088ECD8 = func_00688985(11, D_00B411DC);
        D_0088ECDC = func_00688945(11, D_00B411DC);
    } else {
        D_0088ECE3 = 46;
        D_0088ECD8 = func_00688985(12, D_00B411DC);
        D_0088ECDC = func_00688945(12, D_00B411DC);
    }
    D_0088ECE2 = local_30g * 16;
    D_0088ECE1 = D_0088ECE2;
    D_0088ECE0 = D_0088ECE1;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088ECD8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (local_4i->f06 > 0) {
            local_4i->f06 = 0;
            local_4i->f0E *= -1;
        }
        local_4i->f0E += 20;
        local_4i->f14 += 512;
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050C060 ff7 func_0050C060 */
void func_0050C060(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0050C060_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0050C060_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088ECE8 = func_00688905(6, D_00B411DC);
    func_0066239E((P_00B3F1F0 *)D_00B411E0, (S_00663133_8 *)(int)local_54j);
    local_8h = local_34e->f02 * 0x5dc;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_0088ECF2 = local_34e->f02 * 256;
    D_00B411C4 = func_005D1B14((S_005D1B14_8 *)&D_0088ECE8, D_00BD27D8 + 112, 12, D_00B411C4);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 15) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050C191 ff7 func_0050C191 */
void func_0050C191(void)
{
    int unused_8Cc;
    s16 local_88i[2];
    s16 local_84f;
    int unused_80[3];
    int local_74e[4];
    int local_64f[2];
    int local_5Ci[2];
    S_0050C191_m54 *local_54c;
    s16 local_50d;
    int unused_4Cp[2];
    S_0050C191_m44 *local_44b;
    s16 local_40p;
    int local_3Cc[8];
    s16 local_1Cd;
    int unused_18j[2];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_44b = (S_0050C191_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_88i[1] = local_44b->f02 * 64;
    local_84f = 0;
    local_88i[0] = local_84f;
    func_0066239E((P_00B3F1F0 *)(int)local_88i, (S_00663133_8 *)(int)local_74e);
    local_8i = local_44b->f02 * 300 + 0x1000;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_74e, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_64f + 2) = local_44b->f04;
    *(int *)((char *)local_64f + 6) = local_44b->f06;
    *(int *)((char *)local_5Ci + 2) = local_44b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74e, (S_00660E0B_8 *)(int)local_3Cc);
    func_00663133((S_00663133_8 *)(int)local_3Cc);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cc);
    func_00662E1F(0, 0, 0);
    D_0088ECFC = 40;
    D_0088ED02 = D_00B411D0 * 8;
    D_0088ECF8 = func_00688905(7, D_00B411DC);
    D_00B411C4 = func_005D1B14((S_005D1B14_8 *)&D_0088ECF8, D_00BD27D8 + 112, 12, D_00B411C4);
    D_0088ECFC = 168;
    D_0088ECF8 = func_00688905(8, D_00B411DC);
    D_0088ED02 = 0x1000 - D_00B411D0 * 512;
    D_00B411C4 = func_005D1B14((S_005D1B14_8 *)&D_0088ECF8, D_00BD27D8 + 112, 12, D_00B411C4);
    local_88i[1] = -local_44b->f02 * 64;
    local_84f = 0;
    local_88i[0] = local_84f;
    func_0066239E((P_00B3F1F0 *)(int)local_88i, (S_00663133_8 *)(int)local_74e);
    local_8i = local_44b->f02 * 280 + 0x800;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_74e, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_64f + 2) = local_44b->f04;
    *(int *)((char *)local_64f + 6) = local_44b->f06;
    *(int *)((char *)local_5Ci + 2) = local_44b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74e, (S_00660E0B_8 *)(int)local_3Cc);
    func_00663133((S_00663133_8 *)(int)local_3Cc);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cc);
    D_0088ECFC = 40;
    D_0088ED02 = D_00B411D0 * 8;
    D_0088ECF8 = func_00688905(7, D_00B411DC);
    D_00B411C4 = func_005D1B14((S_005D1B14_8 *)&D_0088ECF8, D_00BD27D8 + 112, 12, D_00B411C4);
    if (D_00DB2454) {
    } else {
        if (local_44b->f02 < 22) {
            local_40p = local_44b->f02 * 80;
            for (local_50d = 0; local_50d < 6; local_50d++) {
                local_1Cd = rand() % 0x1000;
                local_54c = (S_0050C191_m54 *)(func_005BED02((int)func_0050C58D) * 32 + (int)&D_00BEDA50[0].f00);
                local_54c->f04 = local_44b->f04 + (func_00661FBD(local_1Cd) * local_40p >> 12);
                local_54c->f08 = local_44b->f08 + (func_00661FF8(local_1Cd) * local_40p >> 12);
                local_54c->f06 = 0xff6a;
                local_54c->f16 = 2;
            }
        }
        D_00BEC852 += local_44b->f02 % 2 * 16 - 8;
        if (local_44b->f02 > 14) {
            D_00B411D0--;
        }
        local_44b->f02++;
        if (local_44b->f02 == 30) {
            local_44b->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050C58D ff7 func_0050C58D */
void func_0050C58D(void)
{
    S_0050C58D_m4 *local_4i;

    local_4i = (S_0050C58D_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_0088ECC8 = func_00688985(10, D_00B411DC);
    D_0088ECCC = func_00428470(3, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2800, 0);
    D_0088ECD4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088ECC8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_0088ECC8) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0088ECC8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050C65E ff7 func_0050C65E */
void func_0050C65E(void)
{
    S_0050C65E_m4 *local_4i;

    local_4i = (S_0050C65E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088ED08 = func_00688985(13, D_00B411DC);
    D_0088ED0C = func_00688945(13, D_00B411DC);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0088ED14 = local_4i->f02;
    D_00B411C4 = func_005D1F6B((S_005D1F6B_8 *)&D_0088ED08, D_00BD27D8 + 112, 12, D_00B411C4);
    if (!D_00DB2454 && D_0088ED08) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0088ED08->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050C72F ff7 func_0050C72F */
void func_0050C72F(void)
{
    s16 local_8a;
    S_0050C72F_m4 *local_4i;

    local_4i = (S_0050C72F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088ED18 = func_00688985(8, D_00B411DC);
    D_0088ED1C = func_00688945(8, D_00B411DC);
    local_8a = local_4i->f02 < 6 ? 4 : 10 - local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000 - local_4i->f02 * 600, 0);
    D_0088ED24 = local_4i->f02 % 2;
    D_0088ED22 = local_8a * 32;
    D_0088ED21 = D_0088ED22;
    D_0088ED20 = D_0088ED21;
    D_00B411C4 = func_005D1F6B((S_005D1F6B_8 *)&D_0088ED18, D_00BD27D8 + 112, 12, D_00B411C4);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050C85D ff7 func_0050C85D */
void func_0050C85D(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0050C85D_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0050C85D_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_0088ED38, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B411A0, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
    local_8h = 0x2000 - local_34e->f02 * 512;
    local_10 = local_8h;
    local_Ci = local_34e->f18 * local_34e->f02 / 6;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_0088ED32 = 0x1000 - D_00B411D8 * 256;
    D_0088ED28 = func_00688905(1, D_00B411DC);
    D_00B411C4 = func_005D1B14((S_005D1B14_8 *)&D_0088ED28, D_00BD27D8 + 112, 12, D_00B411C4);
    D_0088ED28 = func_00688905(2, D_00B411DC);
    D_00B411C4 = func_005D1B14((S_005D1B14_8 *)&D_0088ED28, D_00BD27D8 + 112, 12, D_00B411C4);
    if (D_00DB2454) {
    } else {
        if (local_34e->f02 > 6) {
            D_00B411D8 -= 2;
        }
        local_34e->f02++;
        if (local_34e->f02 == 10) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050CA1B ff7 func_0050CA1B */
void func_0050CA1B(void)
{
    int local_48g;
    int local_44f[4];
    int local_34e[2];
    int local_2Cc[2];
    S_0050CA1B_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0050CA1B_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088ED60 = func_00688985(8, D_00B411DC);
    D_0088ED64 = func_00688945(8, D_00B411DC);
    D_00B411C8 = 0;
    D_00B411CA = 0;
    D_00B411CC = local_24o->f18 * local_24o->f02 / 6;
    D_00B411B2 = local_24o->f04;
    D_00B411B6 = local_24o->f06;
    D_00B411BA = local_24o->f08;
    func_00663133((S_00663133_8 *)D_00B411A0);
    func_006631C7((S_00660E0B_8 *)D_00B411A0);
    func_00662A63((P_009E5084 *)&D_00B411C8, (S_00662A63_C *)&D_00B411C8, (int *)(int)&local_48g);
    func_00662598((P_009E5084 *)D_0088ED70, (S_005D2B8F_C *)(int)local_44f);
    func_00661AF5((S_005D2B8F_C *)D_00B411A0, (S_005D2B8F_C *)(int)local_44f, (S_00663133_8 *)(int)local_44f);
    func_00662E50((S_005D2B8F_C *)(int)local_44f, (P_00A97BB4 *)D_0088ED40);
    *(int *)((char *)local_34e + 2) = D_00B411C8;
    *(int *)((char *)local_34e + 6) = D_00B411CA;
    *(int *)((char *)local_2Cc + 2) = D_00B411CC;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44f, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088ED5A = D_00B411D4 * 16;
    D_0088ED50 = func_00688905(3, D_00B411DC);
    D_00B411C4 = func_005D1B14((S_005D1B14_8 *)&D_0088ED50, D_00BD27D8 + 112, 12, D_00B411C4);
    D_0088ED50 = func_00688905(4, D_00B411DC);
    D_00B411C4 = func_005D1B14((S_005D1B14_8 *)&D_0088ED50, D_00BD27D8 + 112, 12, D_00B411C4);
    D_0088ED50 = func_00688905(5, D_00B411DC);
    D_00B411C4 = func_005D1B14((S_005D1B14_8 *)&D_0088ED50, D_00BD27D8 + 112, 12, D_00B411C4);
    func_005D2AB4((P_009E5084 *)&D_00B411C8, 0x3000, 0);
    D_0088ED6A = D_00B411D4 * 20;
    D_0088ED69 = D_0088ED6A;
    D_0088ED68 = D_0088ED69;
    D_0088ED6C = local_24o->f02 % 2;
    D_00B411C4 = func_005D1F6B((S_005D1F6B_8 *)&D_0088ED60, D_00BD27D8 + 112, 12, D_00B411C4);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 > 2) {
            D_00B411D4--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 10) {
            local_24o->f00 = 0xffff;
        }
    }
}
