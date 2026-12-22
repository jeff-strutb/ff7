#include "game.h"

/* @draft 0x0050CD00 ff7 func_0050CD00 */
void func_0050CD00(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B41218) {
        local_E4o = 13;
        local_4i = (S_00428FFC_mC *)D_0088EE68;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/ENERGY", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B41218, local_18e);
    }
}

/* @draft 0x0050CD90 ff7 func_0050CD90 */
void func_0050CD90(int arg0, int arg1)
{
    func_0050CD00();
    func_0050CDAA(arg0, arg1);
}

/* @draft 0x0050CDAA ff7 func_0050CDAA */
void func_0050CDAA(int arg0, int arg1)
{
    func_0050CD00();
    func_005BFCAE(arg0, arg1, 4, (int)func_0050CDCB);
}

/* @draft 0x0050CDCB ff7 func_0050CDCB */
void func_0050CDCB(int arg0, int arg1)
{
    s16 local_10i[2];
    s16 local_Cd;
    S_0050CDCB_m8 *local_8e;
    int unused_4m;

    local_8e = (S_0050CDCB_m8 *)(func_005BEBC0((int)func_0050CED0) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f31, (P_00BADF18 *)((int)local_8e + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8e + 12));
    local_10i[0] = local_8e->f0C - local_8e->f04;
    local_10i[1] = local_8e->f0E - local_8e->f06;
    local_Cd = local_8e->f10 - local_8e->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_10i, (S_005D2B8F_C *)D_00B411E8);
    local_8e->f1C = arg0;
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0xc00, 10);
    func_00430CA2(250, arg1, 64);
}

/* @draft 0x0050CED0 ff7 func_0050CED0 */
void func_0050CED0(void)
{
    int unused_30e[3];
    S_0050CED0_m24 *local_24i;
    int unused_20a;
    s16 local_1Ch;
    s16 local_18b;
    S_0050CED0_m14 *local_14p;
    s16 local_10n[2];
    s16 local_Ck;
    int unused_8l[2];

    local_14p = (S_0050CED0_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_14p->f02) {
            local_24i = (S_0050CED0_m24 *)(func_005BEBC0((int)func_0050DC40) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
        }
        if (!local_14p->f02) {
            local_24i = (S_0050CED0_m24 *)(func_005BEBC0((int)func_0050DD6E) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
            local_10n[0] = local_14p->f0C - local_24i->f04;
            local_10n[1] = local_14p->f0E - local_24i->f06;
            local_Ck = local_14p->f10 - local_24i->f08;
            local_18b = func_006631F6(local_10n[0] * local_10n[0] + local_10n[1] * local_10n[1] + local_Ck * local_Ck);
            local_24i->f18 = local_18b * 0x1200 / 0xbb8;
            local_24i->f1A = 0;
            local_24i = (S_0050CED0_m24 *)(func_005BEBC0((int)func_0050DF35) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f04;
            local_24i->f06 = local_14p->f06;
            local_24i->f08 = local_14p->f08;
            local_24i->f18 = local_18b;
            local_24i->f1A = 0;
        }
        if (local_14p->f02 > 6 && local_14p->f02 < 14) {
            for (local_1Ch = 0; local_1Ch < 2; local_1Ch++) {
                local_24i = (S_0050CED0_m24 *)(func_005BEBC0((int)func_0050DB6F) * 32 + (int)&D_00BECDC8[0].f00);
                local_24i->f04 = local_14p->f0C + rand() % 0x4b0 + (-600);
                local_24i->f06 = local_14p->f0E + rand() % 0x4b0 + (-600);
                local_24i->f08 = local_14p->f10 + rand() % 0x4b0 + (-600);
            }
        }
        if (local_14p->f02 == 10) {
            local_24i = (S_0050CED0_m24 *)(func_005BEBC0((int)func_0050D696) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f0C;
            local_24i->f06 = 0;
            local_24i->f08 = local_14p->f10;
            local_24i->f16 = 0;
            local_24i = (S_0050CED0_m24 *)(func_005BEBC0((int)func_0050D565) * 32 + (int)&D_00BECDC8[0].f00);
            local_24i->f04 = local_14p->f0C;
            local_24i->f06 = 0xfed4;
            local_24i->f08 = local_14p->f10;
            for (local_1Ch = 0; local_1Ch < 20; local_1Ch++) {
                local_24i = (S_0050CED0_m24 *)(func_005BEBC0((int)func_0050D2E2) * 32 + (int)&D_00BECDC8[0].f00);
                local_24i->f04 = local_14p->f0C;
                local_24i->f08 = local_14p->f10;
                local_24i->f06 = 0;
                func_005D2F8C(-250, 100, (P_00BADF18 *)((int)local_24i + 12));
                local_24i->f16 = rand() % 7;
            }
            func_00430CA2(356, local_14p->f1C, 64);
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

/* @draft 0x0050D2E2 ff7 func_0050D2E2 */
void func_0050D2E2(void)
{
    s16 local_54j[2];
    s16 local_50g;
    int local_4Ch[8];
    s16 local_2Cj;
    s16 local_28e[2];
    s16 local_24b;
    s16 local_20p;
    s16 local_1Cd[8];
    s16 local_Cj;
    int local_8h;
    S_0050D2E2_m4 *local_4i;

    local_4i = (S_0050D2E2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088EF80 = func_00688985(11, D_00B41218);
    D_0088EF84 = func_00688945(11, D_00B41218);
    for (local_Cj = 0; local_Cj < 3; local_Cj++) {
        *(s16 *)((char *)&local_20p + local_Cj * 2) = 0;
        local_28e[local_Cj + 1] = 0;
        *(s16 *)((char *)&local_2Cj + local_Cj * 2) = 0;
    }
    D_00B4121C = local_4i->f02 < 22 ? 8 : 30 - local_4i->f02;
    local_54j[1] = 0;
    local_54j[0] = local_54j[1];
    local_50g = local_4i->f14;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cd + 2), (int *)(int)&local_8h);
    local_1Cd[0] = 0x2000;
    local_24b = local_1Cd[0];
    local_2Cj = local_24b;
    func_00662598((P_009E5084 *)(int)local_54j, (S_005D2B8F_C *)(int)local_4Ch);
    func_006619F6((S_00663133_8 *)(int)&local_2Cj, (S_005D2B8F_C *)(int)local_4Ch);
    func_00663133((S_00663133_8 *)(int)&local_2Cj);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cj);
    D_0088EF8C = local_4i->f16;
    D_0088EF8B = D_00B4121C - 8 ? 46 : 44;
    D_0088EF8A = D_00B4121C * 16;
    D_0088EF89 = D_0088EF8A;
    D_0088EF88 = D_0088EF89;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088EF80, D_00BD27D8 + 112, 12, D_00BEC990);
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

/* @draft 0x0050D565 ff7 func_0050D565 */
void func_0050D565(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0050D565_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0050D565_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088EF90 = func_00688905(6, D_00B41218);
    func_0066239E((P_00B3F1F0 *)D_00B41220, (S_00663133_8 *)(int)local_54j);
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
    D_0088EF9A = local_34e->f02 * 256;
    D_00B4120C = func_005D1B14((S_005D1B14_8 *)&D_0088EF90, D_00BD27D8 + 112, 12, D_00B4120C);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 15) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050D696 ff7 func_0050D696 */
void func_0050D696(void)
{
    int unused_90p;
    s16 local_8Cl[2];
    s16 local_88f;
    int unused_84m[3];
    int local_78g[4];
    int local_68e[2];
    int local_60f[2];
    s16 local_58c;
    S_0050D696_m54 *local_54d;
    s16 local_50d;
    int unused_4Cp[2];
    S_0050D696_m44 *local_44b;
    s16 local_40p;
    int local_3Cd[8];
    s16 local_1Cd;
    int unused_18j[2];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_44b = (S_0050D696_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088EFA0 = func_00688905(7, D_00B41218);
    local_58c = 16;
    local_8Cl[1] = local_44b->f02 * 64;
    local_88f = 0;
    local_8Cl[0] = local_88f;
    func_0066239E((P_00B3F1F0 *)(int)local_8Cl, (S_00663133_8 *)(int)local_78g);
    local_8i = local_44b->f02 * 300 + 0x1000;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_78g, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_68e + 2) = local_44b->f04;
    *(int *)((char *)local_68e + 6) = local_44b->f06;
    *(int *)((char *)local_60f + 2) = local_44b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_78g, (S_00660E0B_8 *)(int)local_3Cd);
    func_00663133((S_00663133_8 *)(int)local_3Cd);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cd);
    func_00662E1F(0, 0, 0);
    D_0088EFA4 = 40;
    D_0088EFAA = local_58c * 8;
    D_0088EFA0 = func_00688905(7, D_00B41218);
    D_00B4120C = func_005D1B14((S_005D1B14_8 *)&D_0088EFA0, D_00BD27D8 + 112, 12, D_00B4120C);
    D_0088EFA4 = 168;
    D_0088EFA0 = func_00688905(8, D_00B41218);
    D_0088EFAA = 0x1000 - local_58c * 512;
    D_00B4120C = func_005D1B14((S_005D1B14_8 *)&D_0088EFA0, D_00BD27D8 + 112, 12, D_00B4120C);
    local_8Cl[1] = -local_44b->f02 * 64;
    local_88f = 0;
    local_8Cl[0] = local_88f;
    func_0066239E((P_00B3F1F0 *)(int)local_8Cl, (S_00663133_8 *)(int)local_78g);
    local_8i = local_44b->f02 * 280 + 0x800;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_78g, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_68e + 2) = local_44b->f04;
    *(int *)((char *)local_68e + 6) = local_44b->f06;
    *(int *)((char *)local_60f + 2) = local_44b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_78g, (S_00660E0B_8 *)(int)local_3Cd);
    func_00663133((S_00663133_8 *)(int)local_3Cd);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cd);
    D_0088EFA4 = 40;
    D_0088EFAA = local_58c * 8;
    D_0088EFA0 = func_00688905(7, D_00B41218);
    D_00B4120C = func_005D1B14((S_005D1B14_8 *)&D_0088EFA0, D_00BD27D8 + 112, 12, D_00B4120C);
    if (D_00DB2454) {
    } else {
        if (local_44b->f02 < 22) {
            local_40p = local_44b->f02 * 80;
            for (local_50d = 0; local_50d < 6; local_50d++) {
                local_1Cd = rand() % 0x1000;
                local_54d = (S_0050D696_m54 *)(func_005BED02((int)func_0050DA9E) * 32 + (int)&D_00BEDA50[0].f00);
                local_54d->f04 = local_44b->f04 + (func_00661FBD(local_1Cd) * local_40p >> 12);
                local_54d->f08 = local_44b->f08 + (func_00661FF8(local_1Cd) * local_40p >> 12);
                local_54d->f06 = 0xff6a;
                local_54d->f16 = 2;
            }
        }
        D_00BEC852 += local_44b->f02 % 2 * 16 - 8;
        if (local_44b->f02 > 14) {
            local_58c--;
        }
        local_44b->f02++;
        if (local_44b->f02 == 30) {
            local_44b->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050DA9E ff7 func_0050DA9E */
void func_0050DA9E(void)
{
    S_0050DA9E_m4 *local_4i;

    local_4i = (S_0050DA9E_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    D_0088EF70 = func_00688985(10, D_00B41218);
    D_0088EF74 = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2800, 0);
    D_0088EF7C = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0088EF70, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_0088EF70) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0088EF70->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050DB6F ff7 func_0050DB6F */
void func_0050DB6F(void)
{
    S_0050DB6F_m4 *local_4i;

    local_4i = (S_0050DB6F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088EFB0 = func_00688985(11, D_00B41218);
    D_0088EFB4 = func_00688945(11, D_00B41218);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0088EFBC = local_4i->f02;
    D_00B4120C = func_005D1F6B((S_005D1F6B_8 *)&D_0088EFB0, D_00BD27D8 + 112, 12, D_00B4120C);
    if (!D_00DB2454 && D_0088EFB0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0088EFB0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050DC40 ff7 func_0050DC40 */
void func_0050DC40(void)
{
    s16 local_8a;
    S_0050DC40_m4 *local_4i;

    local_4i = (S_0050DC40_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088EFC0 = func_00688985(9, D_00B41218);
    D_0088EFC4 = func_00688945(9, D_00B41218);
    local_8a = local_4i->f02 < 6 ? 4 : 10 - local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000 - local_4i->f02 * 600, 0);
    D_0088EFCC = local_4i->f02 % 2;
    D_0088EFCA = local_8a * 32;
    D_0088EFC9 = D_0088EFCA;
    D_0088EFC8 = D_0088EFC9;
    D_00B4120C = func_005D1F6B((S_005D1F6B_8 *)&D_0088EFC0, D_00BD27D8 + 112, 12, D_00B4120C);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050DD6E ff7 func_0050DD6E */
void func_0050DD6E(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0050DD6E_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0050DD6E_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00B4121C = 8;
    func_00662598((P_009E5084 *)D_0088EFE0, (S_005D2B8F_C *)(int)local_54j);
    func_00661AF5((S_005D2B8F_C *)D_00B411E8, (S_005D2B8F_C *)(int)local_54j, (S_00663133_8 *)(int)local_54j);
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
    D_0088EFDA = 0x1000 - D_00B4121C * 256;
    D_0088EFD0 = func_00688905(1, D_00B41218);
    D_00B4120C = func_005D1B14((S_005D1B14_8 *)&D_0088EFD0, D_00BD27D8 + 112, 12, D_00B4120C);
    D_0088EFD0 = func_00688905(2, D_00B41218);
    D_00B4120C = func_005D1B14((S_005D1B14_8 *)&D_0088EFD0, D_00BD27D8 + 112, 12, D_00B4120C);
    if (D_00DB2454) {
    } else {
        if (local_34e->f02 > 6) {
            D_00B4121C -= 2;
        }
        local_34e->f02++;
        if (local_34e->f02 == 10) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0050DF35 ff7 func_0050DF35 */
void func_0050DF35(void)
{
    int local_48g;
    int local_44f[4];
    int local_34e[2];
    int local_2Cc[2];
    S_0050DF35_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0050DF35_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0088F008 = func_00688985(9, D_00B41218);
    D_0088F00C = func_00688945(9, D_00B41218);
    D_00B4121C = 8;
    D_00B41210 = 0;
    D_00B41212 = 0;
    D_00B41214 = local_24o->f18 * local_24o->f02 / 6;
    D_00B411FA = local_24o->f04;
    D_00B411FE = local_24o->f06;
    D_00B41202 = local_24o->f08;
    func_00663133((S_00663133_8 *)D_00B411E8);
    func_006631C7((S_00660E0B_8 *)D_00B411E8);
    func_00662A63((P_009E5084 *)&D_00B41210, (S_00662A63_C *)&D_00B41210, (int *)(int)&local_48g);
    func_00662598((P_009E5084 *)D_0088F018, (S_005D2B8F_C *)(int)local_44f);
    func_00661AF5((S_005D2B8F_C *)D_00B411E8, (S_005D2B8F_C *)(int)local_44f, (S_00663133_8 *)(int)local_44f);
    func_00662E50((S_005D2B8F_C *)(int)local_44f, (P_00A97BB4 *)D_0088EFE8);
    *(int *)((char *)local_34e + 2) = D_00B41210;
    *(int *)((char *)local_34e + 6) = D_00B41212;
    *(int *)((char *)local_2Cc + 2) = D_00B41214;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44f, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0088F002 = D_00B4121C * 16;
    D_0088EFF8 = func_00688905(3, D_00B41218);
    D_00B4120C = func_005D1B14((S_005D1B14_8 *)&D_0088EFF8, D_00BD27D8 + 112, 12, D_00B4120C);
    D_0088EFF8 = func_00688905(4, D_00B41218);
    D_00B4120C = func_005D1B14((S_005D1B14_8 *)&D_0088EFF8, D_00BD27D8 + 112, 12, D_00B4120C);
    D_0088EFF8 = func_00688905(5, D_00B41218);
    D_00B4120C = func_005D1B14((S_005D1B14_8 *)&D_0088EFF8, D_00BD27D8 + 112, 12, D_00B4120C);
    func_005D2AB4((P_009E5084 *)&D_00B41210, 0x3000, 0);
    D_0088F012 = D_00B4121C * 20;
    D_0088F011 = D_0088F012;
    D_0088F010 = D_0088F011;
    D_0088F014 = local_24o->f02 % 2;
    D_00B4120C = func_005D1F6B((S_005D1F6B_8 *)&D_0088F008, D_00BD27D8 + 112, 12, D_00B4120C);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 > 2) {
            D_00B4121C--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 10) {
            local_24o->f00 = 0xffff;
        }
    }
}
