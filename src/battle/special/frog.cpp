#include "game.h"

/* @draft 0x005197A0 ff7 func_005197A0 */
void func_005197A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4BED4) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_00890AC0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/FROG", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4BED4, local_18e);
    }
}

/* @draft 0x00519830 ff7 func_00519830 */
void func_00519830(int arg0, int arg1)
{
    func_005197A0();
    D_00B4BED0 = 0;
    func_00519853(arg0, arg1);
}

/* @draft 0x00519853 ff7 func_00519853 */
void func_00519853(int arg0, int arg1)
{
    int unused_Cp[3];

    func_005BFCAE(arg0, arg1, 4, (int)func_00519898);
    func_005BFBD5(0x1000, 10);
    D_00BF7578 = 24;
    D_00BF7579 = 16;
    D_00BF757A = 0;
}

/* @draft 0x00519898 ff7 func_00519898 */
void func_00519898(int arg0, int arg1)
{
    s16 local_Cb[2];
    s16 local_8;
    S_00519898_m4 *local_4i;

    local_4i = (S_00519898_m4 *)(func_005BEBC0((int)func_0051998B) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f14 = D_00BD2828[arg0].f12 + 200;
    local_4i->f1C = arg0;
    local_Cb[0] = local_4i->f0C - local_4i->f04;
    local_Cb[1] = local_4i->f0E - local_4i->f06;
    local_8 = local_4i->f10 - local_4i->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_Cb, (S_005D2B8F_C *)D_00B4BE88);
    func_00430CA2(98, arg1, 64);
}

/* @draft 0x0051998B ff7 func_0051998B */
void func_0051998B(void)
{
    s16 local_4Cm[2];
    s16 local_48g;
    int local_44h;
    s16 local_40f[2];
    s16 local_3C;
    int local_38c[4];
    int local_28e[2];
    int local_20c[2];
    S_0051998B_m18 *local_18p;
    s16 local_14a;
    S_004FAA1C_m14 *local_10n;
    S_0051998B_mC *local_Cj;
    int unused_8k;
    s16 local_4i;

    local_Cj = (S_0051998B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cj->f02) {
            D_00B4BEA8 = local_Cj->f0C - local_Cj->f04;
            D_00B4BEAA = local_Cj->f0E - local_Cj->f06;
            D_00B4BEAC = local_Cj->f10 - local_Cj->f08;
            local_4i = func_006631F6(D_00B4BEA8 * D_00B4BEA8 + D_00B4BEAA * D_00B4BEAA + D_00B4BEAC * D_00B4BEAC);
            for (local_14a = 0; local_14a < 4; local_14a++) {
                local_18p = (S_0051998B_m18 *)(func_005BEBC0((int)func_00519FD3) * 32 + (int)&D_00BECDC8[0].f00);
                local_18p->f04 = local_Cj->f04;
                local_18p->f06 = local_Cj->f06;
                local_18p->f08 = local_Cj->f08;
                local_18p->f0E = func_00662033(local_Cj->f0C - local_Cj->f04, local_Cj->f10 - local_Cj->f08);
                local_18p->f14 = local_4i * 0x1500 / 0xaf0;
                local_18p->f1A = local_14a;
                local_18p->f18 = local_4i;
            }
        }
        if (local_Cj->f02 == 35) {
            local_18p = (S_0051998B_m18 *)(func_005BEBC0((int)func_00519E59) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_18p + 4));
        }
        if (local_Cj->f02 == 45) {
            func_00430CA2(308, local_Cj->f1C, 64);
        }
        if (local_Cj->f02 >= 45 && local_Cj->f02 < 65) {
            for (local_14a = 0; local_14a < 5; local_14a++) {
                local_18p = (S_0051998B_m18 *)(func_005BEBC0((int)func_00519D86) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_Cj->f1C, D_00BD2828[local_Cj->f1C].f2B, (P_00BADF18 *)((int)local_18p + 4));
                local_40f[1] = rand() % local_Cj->f14;
                local_3C = 0;
                local_40f[0] = local_3C;
                local_4Cm[0] = rand() % 0x1000;
                local_48g = rand() % 0x1000;
                local_4Cm[1] = 0;
                func_00662598((P_009E5084 *)(int)local_4Cm, (S_005D2B8F_C *)(int)local_38c);
                *(int *)((char *)local_28e + 2) = local_18p->f04;
                *(int *)((char *)local_28e + 6) = local_18p->f06;
                *(int *)((char *)local_20c + 2) = local_18p->f08;
                func_00663133((S_00663133_8 *)(int)local_38c);
                func_006631C7((S_00660E0B_8 *)(int)local_38c);
                func_00662A63((P_009E5084 *)(int)local_40f, (S_00662A63_C *)((int)local_18p + 4), (int *)(int)&local_44h);
            }
        }
        if (local_Cj->f02 == 50) {
            if (D_00BF7620 & 1 << local_Cj->f1C) {
                local_10n = func_005BFA10(6);
            } else if (D_00BEE73C & 1 << local_Cj->f1C) {
                local_10n = func_005BFA10(4);
                local_10n->f10 = 0;
            } else {
                local_10n = func_005BFA10(4);
            }
            local_10n->f00 = local_Cj->f1C;
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 80) {
            func_005BFBD5(0, 10);
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x00519D86 ff7 func_00519D86 */
void func_00519D86(void)
{
    S_00519D86_m4 *local_4i;

    local_4i = (S_00519D86_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890B48 = func_00688985(5, D_00B4BED4);
    D_00890B4C = func_00688945(5, D_00B4BED4);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_00890B54 = local_4i->f02;
    D_00B4BEC0 = func_005D1F6B((S_005D1F6B_8 *)&D_00890B48, D_00BD27D8 + 112, 12, D_00B4BEC0);
    if (D_00DB2454) {
    } else if (D_00890B48) {
        local_4i->f02++;
        if (local_4i->f02 == D_00890B48->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00519E59 ff7 func_00519E59 */
void func_00519E59(void)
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
    S_00519E59_mC *local_Ck;
    int unused_8l[2];

    local_Ck = (S_00519E59_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890B58 = func_00688905(2, D_00B4BED4);
    for (local_14a = 0; local_14a < 3; local_14a++) {
        *(s16 *)((char *)&local_28b + local_14a * 2) = 0;
        local_30g[local_14a + 1] = 0;
        *(s16 *)((char *)&local_34f + local_14a * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_Ck + 4), (P_00A21A58 *)(int)(char *)((char *)local_24p + 2), (int *)(int)&local_5Cm);
    local_24p[0] = local_Ck->f02 * 1000 + 0x400;
    local_2Ch = local_24p[0];
    local_34f = local_2Ch;
    func_00662598((P_009E5084 *)D_00890B68, (S_005D2B8F_C *)(int)local_58);
    func_006619F6((S_00663133_8 *)(int)&local_34f, (S_005D2B8F_C *)(int)local_58);
    func_00663133((S_00663133_8 *)(int)&local_34f);
    func_006631C7((S_00660E0B_8 *)(int)&local_34f);
    func_00662E1F(0, 0, 0);
    D_00890B62 = local_Ck->f02 * 256;
    D_00B4BEC0 = func_005D1B14((S_005D1B14_8 *)&D_00890B58, D_00BD27D8 + 112, 12, D_00B4BEC0);
    if (D_00DB2454) {
    } else {
        local_Ck->f02++;
        if (local_Ck->f02 == 15) {
            local_Ck->f00 = 0xffff;
        }
    }
}

/* @draft 0x00519FD3 ff7 func_00519FD3 */
void func_00519FD3(void)
{
    s16 local_80i[2];
    s16 local_7Cm;
    s16 local_78f[2];
    s16 local_74h;
    int local_70e[4];
    int local_60f[2];
    int local_58f[2];
    S_00519FD3_m50 *local_50c;
    int unused_4Ca[2];
    int local_44a;
    s16 local_40c[2];
    s16 local_3Cc;
    S_00519FD3_m38 *local_38;
    int unused_34j[8];
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_38 = (S_00519FD3_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14n = (local_38->f1A >> 1) * 2 + (-1);
    local_80i[0] = func_00661FF8(local_38->f02 * 256) / 40 * local_14n;
    local_40c[0] = local_80i[0];
    local_80i[1] = (func_00661FF8(local_38->f02 * 128) >> 5) * local_14n;
    local_40c[1] = local_80i[1];
    local_7Cm = 0;
    local_3Cc = local_7Cm;
    local_80i[0] -= 0x400;
    func_00662598((P_009E5084 *)(int)local_80i, (S_005D2B8F_C *)(int)local_70e);
    func_00661AF5((S_005D2B8F_C *)D_00B4BE88, (S_005D2B8F_C *)(int)local_70e, (S_00663133_8 *)(int)local_70e);
    local_Ck = local_38->f14;
    local_8i = 0x3000;
    local_10o = local_8i;
    func_00662E50((S_005D2B8F_C *)(int)local_70e, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_60f + 2) = local_38->f04;
    *(int *)((char *)local_60f + 6) = local_38->f06;
    *(int *)((char *)local_58f + 2) = local_38->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70e, (S_00660E0B_8 *)(int)local_70e);
    func_00663133((S_00663133_8 *)(int)local_70e);
    func_006631C7((S_00660E0B_8 *)(int)local_70e);
    func_00662E1F(0, 0, 0);
    if (!(local_38->f1A % 2)) {
        D_00890B70 = func_00688905(1, D_00B4BED4);
    } else {
        D_00890B70 = func_00688905(0, D_00B4BED4);
    }
    D_00890B7A = !(local_38->f1A % 2) ? 0x1000 - D_00B4BED0 * 96 : 0x1000 - D_00B4BED0 * 32;
    D_00B4BEC0 = func_005D1B14((S_005D1B14_8 *)&D_00890B70, D_00BD27D8 + 112, 12, D_00B4BEC0);
    if (D_00DB2454) {
        return;
    }
    if (!(local_38->f1A % 2)) {
        local_50c = (S_00519FD3_m50 *)(func_005BEBC0((int)func_0051A35A) * 32 + (int)&D_00BECDC8[0].f00);
        local_50c->f04 = local_38->f04;
        local_50c->f06 = local_38->f06;
        local_50c->f08 = local_38->f08;
        local_78f[0] = 0;
        local_78f[1] = 0;
        local_74h = local_38->f18;
        func_00662598((P_009E5084 *)(int)local_40c, (S_005D2B8F_C *)(int)local_70e);
        func_00661AF5((S_005D2B8F_C *)D_00B4BE88, (S_005D2B8F_C *)(int)local_70e, (S_00663133_8 *)(int)local_70e);
        *(int *)((char *)local_60f + 2) = local_50c->f04;
        *(int *)((char *)local_60f + 6) = local_50c->f06;
        *(int *)((char *)local_58f + 2) = local_50c->f08;
        func_00663133((S_00663133_8 *)(int)local_70e);
        func_006631C7((S_00660E0B_8 *)(int)local_70e);
        func_00662A63((P_009E5084 *)(int)local_78f, (S_00662A63_C *)((int)local_50c + 4), (int *)(int)&local_44a);
        local_50c->f0C = 0;
        local_50c->f0E = local_38->f0E;
        local_50c->f10 = 0;
        local_50c->f1A = 0;
    }
    if (local_38->f02 < 8) {
        D_00B4BED0++;
    }
    if (local_38->f02 > 24) {
        D_00B4BED0--;
    }
    local_38->f02++;
    if (local_38->f02 == 32) {
        local_38->f00 = 0xffff;
    }
}

/* @draft 0x0051A35A ff7 func_0051A35A */
void func_0051A35A(void)
{
    int local_Cb;
    int local_8;
    S_0051A35A_m4 *local_4i;

    local_4i = (S_0051A35A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 3;
    local_8 = 4;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2400, 0);
    D_00890B38 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00B4BED4);
    D_00890B3C = func_00688945(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00B4BED4);
    D_00890B44 = local_4i->f02;
    D_00B4BEC0 = func_005D1F6B((S_005D1F6B_8 *)&D_00890B38, D_00BD27D8 + 112, 12, D_00B4BEC0);
    if (!D_00DB2454 && D_00890B38) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00890B38->f00->f04) {
            if (!local_4i->f1A) {
                local_4i->f1A = 1;
                local_4i->f02 = 0;
            } else {
                local_4i->f00 = 0xffff;
            }
        }
    }
}
