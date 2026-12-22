#include "game.h"

/* @draft 0x0055EA50 ff7 func_0055EA50 */
void func_0055EA50(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B65638) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089E928;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/BAKYU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B65638, local_18e);
    }
}

/* @draft 0x0055EAE0 ff7 func_0055EAE0 */
void func_0055EAE0(int arg0, int arg1)
{
    func_0055EA50();
    D_00B6561C = (S_0055F040_m18 *)D_00D7FB00;
    D_00B65628 = 0;
    func_0055EB0D(arg0, arg1);
}

/* @draft 0x0055EB0D ff7 func_0055EB0D */
void func_0055EB0D(int arg0, int arg1)
{
    s16 local_4i;

    func_005BFCAE(arg0, arg1, 4, (int)func_0055EB9A);
    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B64650[local_4i].f00 = 0;
    }
    func_00430CA2(97, arg1, 64);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0xc00, 8);
}

/* @draft 0x0055EB9A ff7 func_0055EB9A */
void func_0055EB9A(int arg0, int arg1)
{
    S_0055EB9A_m4 *local_4i;

    local_4i = (S_0055EB9A_m4 *)(func_005BEBC0((int)func_0055EC10) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0055EC10 ff7 func_0055EC10 */
void func_0055EC10(void)
{
    int local_18;
    S_0055EC10_m14 *local_14g;
    int unused_10o;
    s16 local_Cg;
    s16 local_8g;
    S_0055EC10_m4 *local_4i;

    local_4i = (S_0055EC10_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = func_0055EFE1();
    if (D_00DB2454) {
        return;
    }
    if (!local_4i->f02) {
        D_00B65622 = func_00662033(local_4i->f0C - local_4i->f04, local_4i->f10 - local_4i->f08);
        D_00B65624 = 0;
        D_00B65620 = D_00B65624;
        func_00662598((P_009E5084 *)&D_00B65620, (S_005D2B8F_C *)D_00B655F0);
        D_00B6560A = 0;
        D_00B65606 = D_00B6560A;
        D_00B65602 = D_00B65606;
        func_00663133((S_00663133_8 *)D_00B655F0);
        func_006631C7((S_00660E0B_8 *)D_00B655F0);
        D_00B65630 = 0;
        D_00B65632 = 0;
        D_00B65634 = 0x960;
        func_00662A63((P_009E5084 *)&D_00B65630, (S_00662A63_C *)&D_00B65630, (int *)(int)&local_18);
        local_14g = (S_0055EC10_m14 *)(func_005BEBC0((int)func_0055F5B1) * 32 + (int)&D_00BECDC8[0].f00);
        local_14g->f04 = local_4i->f04 + D_00B65630;
        local_14g->f06 = local_4i->f06 + D_00B65632;
        local_14g->f08 = local_4i->f08 + D_00B65634;
        local_14g->f16 = D_00B65622 + 0x800;
        local_14g->f18 = 0;
        local_14g->f14 = 0;
    }
    if (local_4i->f02 > 0 && local_4i->f02 < 24) {
        local_14g = (S_0055EC10_m14 *)(func_005BEBC0((int)func_0055F39E) * 32 + (int)&D_00BECDC8[0].f00);
        D_00B65618 = rand() % 0x1000;
        local_14g->f0C = func_00661FBD(D_00B65618) * 0xbb8 >> 12;
        local_14g->f0E = func_00661FF8(D_00B65618) * 0xbb8 >> 12;
        local_14g->f10 = 0x1388;
        local_14g->f04 = local_4i->f04;
        local_14g->f06 = local_4i->f06;
        local_14g->f08 = local_4i->f08;
        local_14g->f16 = D_00B65622;
        local_14g->f18 = 0;
        local_14g->f14 = 0;
        for (local_Cg = 0; local_Cg < 2; local_Cg++) {
            local_14g = (S_0055EC10_m14 *)(func_005BEBC0((int)func_0055F1F4) * 32 + (int)&D_00BECDC8[0].f00);
            D_00B65618 = rand() % 0x1000;
            local_14g->f0C = func_00661FBD(D_00B65618) * 0xbb8 >> 12;
            local_14g->f0E = func_00661FF8(D_00B65618) * 0xbb8 >> 12;
            local_14g->f10 = 0x1388;
            local_14g->f04 = local_4i->f04;
            local_14g->f06 = local_4i->f06;
            local_14g->f08 = local_4i->f08;
            local_14g->f16 = D_00B65622;
            local_14g->f18 = 0;
            local_14g->f14 = 0;
        }
    }
    if (local_4i->f02 == 20) {
        func_00438B54(local_4i->f1C, 49, 0x4000);
        func_005C00C8(local_4i->f1C);
    }
    local_4i->f02++;
    if (local_4i->f02 >= 30 && !local_8g) {
        func_005BFBD5(0, 10);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0055EFE1 ff7 func_0055EFE1 */
int func_0055EFE1(void)
{
    int local_8a;
    int local_4i;

    local_8a = 0;
    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (D_00B64650[local_4i].f00) {
            func_0055F040((S_0055F040_8 *)(local_4i * 20 + (int)&D_00B64650[0].f00));
            local_8a++;
        }
    }
    return local_8a;
}

/* @draft 0x0055F040 ff7 func_0055F040 */
void func_0055F040(S_0055F040_8 *arg0)
{
    P_00824EA0 *local_40j;
    int unused_3Ch;
    s16 local_38g[2];
    s16 local_34i;
    s16 local_30f[2];
    s16 local_2Cj;
    s16 local_28[2];
    s16 local_24e;
    s16 local_20b[2];
    s16 local_1Cf;
    S_0055F040_m18 *local_18p;
    int local_14a;
    int local_10n;
    s16 local_Cj;
    s16 local_8h;
    int local_4i;

    local_10n = 0x3a000000;
    local_Cj = (arg0->f02 + 1) * 30 + 30;
    local_8h = arg0->f02 * 30 + 30;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    local_20b[0] = arg0->f04;
    local_20b[1] = arg0->f06 - local_Cj;
    local_1Cf = arg0->f08;
    local_28[0] = arg0->f0C;
    local_28[1] = arg0->f0E - local_8h;
    local_24e = arg0->f10;
    local_30f[0] = arg0->f04;
    local_30f[1] = arg0->f06 + local_Cj;
    local_2Cj = arg0->f08;
    local_38g[0] = arg0->f0C;
    local_38g[1] = arg0->f0E + local_8h;
    local_34i = arg0->f10;
    local_18p = D_00B6561C;
    local_40j = func_0066767F((P_00A2AB88 *)(int)local_20b, (S_006672BF_C *)(int)local_30f, (S_006672BF_10 *)(int)local_28, (S_006672BF_14 *)(int)local_38g, (int)&local_4i, (int *)(int)&local_14a);
    if ((int)local_40j > 0) {
        local_10n += (8 - arg0->f02) * 0x101010;
        local_18p->f00 = 0x8000000;
        local_18p->f14 = local_10n - 0x101010;
        local_18p->f04 = local_18p->f14;
        local_18p->f1C = local_10n;
        local_18p->f0C = local_10n;
        func_00669EEE((S_00669EEE_m64 *)local_18p);
    }
    if (D_00DB2454) {
    } else {
        arg0->f02++;
        if (arg0->f02 == 8) {
            arg0->f00 = 0;
        }
    }
}

/* @draft 0x0055F1F4 ff7 func_0055F1F4 */
void func_0055F1F4(void)
{
    int local_30;
    s16 local_2Ci[2];
    s16 local_28;
    int local_24c[4];
    int local_14a[2];
    int local_Cj[2];
    S_0055F1F4_m4 *local_4i;

    local_4i = (S_0055F1F4_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E950 = func_00688985(1, D_00B65638);
    D_0089E954 = func_00688945(1, D_00B65638);
    local_2Ci[0] = local_4i->f0C;
    local_2Ci[1] = local_4i->f0E;
    local_28 = local_4i->f10;
    func_00662598((P_009E5084 *)((int)local_4i + 20), (S_005D2B8F_C *)(int)local_24c);
    *(int *)((char *)local_14a + 2) = local_4i->f04;
    *(int *)((char *)local_14a + 6) = local_4i->f06;
    *(int *)((char *)local_Cj + 2) = local_4i->f08;
    func_00663133((S_00663133_8 *)(int)local_24c);
    func_006631C7((S_00660E0B_8 *)(int)local_24c);
    func_00662A63((P_009E5084 *)(int)local_2Ci, (S_00662A63_C *)(int)local_2Ci, (int *)(int)&local_30);
    func_005D2AB4((P_009E5084 *)(int)local_2Ci, 0x2000, 0);
    D_0089E95C = local_4i->f02 % 2;
    D_00B6561C = (S_0055F040_m18 *)func_005D1F6B((S_005D1F6B_8 *)&D_0089E950, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B6561C);
    if (D_00DB2454) {
    } else {
        local_4i->f0C += (0 - local_4i->f0C) / 4;
        local_4i->f0E += (0 - local_4i->f0E) / 4;
        local_4i->f10 -= 300;
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055F39E ff7 func_0055F39E */
void func_0055F39E(void)
{
    s16 local_44j[2];
    s16 local_40h;
    int local_3Ci;
    int local_38f[4];
    int local_28e[2];
    int local_20b[2];
    int unused_18l[2];
    S_0055F39E_m10 *local_10a;
    S_0055F39E_mC *local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    local_10a = (S_0055F39E_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_44j[0] = local_10a->f0C;
        local_44j[1] = local_10a->f0E;
        local_40h = local_10a->f10;
        local_10a->f0C += (0 - local_10a->f0C) / 4;
        local_8h[0] = local_10a->f0C;
        local_10a->f0E += (0 - local_10a->f0E) / 4;
        local_8h[1] = local_10a->f0E;
        local_10a->f10 -= 300;
        local_4i = local_10a->f10;
        func_00662598((P_009E5084 *)((int)local_10a + 20), (S_005D2B8F_C *)(int)local_38f);
        *(int *)((char *)local_28e + 2) = local_10a->f04;
        *(int *)((char *)local_28e + 6) = local_10a->f06;
        *(int *)((char *)local_20b + 2) = local_10a->f08;
        func_00663133((S_00663133_8 *)(int)local_38f);
        func_006631C7((S_00660E0B_8 *)(int)local_38f);
        func_00662A63((P_009E5084 *)(int)local_44j, (S_00662A63_C *)(int)local_44j, (int *)(int)&local_3Ci);
        func_00662A63((P_009E5084 *)(int)local_8h, (S_00662A63_C *)(int)local_8h, (int *)(int)&local_3Ci);
        local_Cj = func_0055F55D();
        if (local_Cj) {
            local_Cj->f04 = local_44j[0];
            local_Cj->f06 = local_44j[1];
            local_Cj->f08 = local_40h;
            local_Cj->f0C = local_8h[0];
            local_Cj->f0E = local_8h[1];
            local_Cj->f10 = local_4i;
            local_Cj->f02 = 0;
        }
        local_10a->f02++;
        if (local_10a->f02 == 10) {
            local_10a->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055F55D ff7 func_0055F55D */
S_0055F39E_mC *func_0055F55D(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00B64650[local_4i].f00) {
            D_00B64650[local_4i].f00 = 1;
            return (S_0055F39E_mC *)(local_4i * 20 + (int)&D_00B64650[0].f00);
        }
    }
    return 0;
}

/* @draft 0x0055F5B1 ff7 func_0055F5B1 */
void func_0055F5B1(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_0055F5B1_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0055F5B1_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E970 = func_00688905(0, D_00B65638);
    func_00662598((P_009E5084 *)((int)local_24o + 20), (S_005D2B8F_C *)(int)local_54g);
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)D_0089E960);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089E97E = local_24o->f02 % 5 * 3 * 64;
    D_0089E97A = D_00B65628 * 112 / 6;
    D_00B6561C = (S_0055F040_m18 *)func_005D1B14((S_005D1B14_8 *)&D_0089E970, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00B6561C);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 6) {
            D_00B65628++;
        }
        if (local_24o->f02 > 30) {
            D_00B65628--;
        }
        D_00BEC852 += local_24o->f02 % 2 * 64 - 32;
        local_24o->f02++;
        if (local_24o->f02 == 36) {
            local_24o->f00 = 0xffff;
        }
    }
}
