#include "game.h"

/* @draft 0x0055D9D0 ff7 func_0055D9D0 */
void func_0055D9D0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B645FC) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_0089E790;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/HARI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B645FC, local_18e);
    }
}

/* @draft 0x0055DA60 ff7 func_0055DA60 */
void func_0055DA60(int arg0, int arg1)
{
    func_0055D9D0();
    func_005BFCAE(arg0, arg1, 4, (int)func_0055DA92);
    func_00430CA2(99, arg1, 64);
}

/* @draft 0x0055DA92 ff7 func_0055DA92 */
void func_0055DA92(int arg0, int arg1)
{
    S_0055DA92_m4 *local_4i;

    local_4i = (S_0055DA92_m4 *)(func_005BEBC0((int)func_0055DB08) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0055DB08 ff7 func_0055DB08 */
void func_0055DB08(void)
{
    s16 local_54i[2];
    s16 local_50j;
    int local_4Cj;
    int local_48h[4];
    int local_38e[2];
    int local_30g[2];
    S_0055DB08_m28 *local_28;
    int unused_24o;
    s16 local_20b;
    s16 local_1Cf[2];
    s16 local_18p;
    S_0055DB08_m14 *local_14a;
    int unused_10j;
    s16 local_Cj[2];
    s16 local_8h;
    s16 local_4i;

    local_14a = (S_0055DB08_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_14a->f02) {
            local_54i[1] = func_00662033(local_14a->f0C - local_14a->f04, local_14a->f10 - local_14a->f08);
            local_50j = 0;
            local_54i[0] = local_50j;
            func_00662598((P_009E5084 *)(int)local_54i, (S_005D2B8F_C *)(int)local_48h);
            *(int *)((char *)local_30g + 2) = 0;
            *(int *)((char *)local_38e + 6) = *(int *)((char *)local_30g + 2);
            *(int *)((char *)local_38e + 2) = *(int *)((char *)local_38e + 6);
            func_00663133((S_00663133_8 *)(int)local_48h);
            func_006631C7((S_00660E0B_8 *)(int)local_48h);
            local_1Cf[0] = (local_14a->f0C - local_14a->f04) / 8;
            local_1Cf[1] = (local_14a->f0E - local_14a->f06) / 8;
            local_18p = (local_14a->f10 - local_14a->f08) / 8;
            for (local_20b = 0; local_20b < 30; local_20b++) {
                local_28 = (S_0055DB08_m28 *)(func_005BEBC0((int)func_0055DFA7) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i = rand() & 0xfff;
                local_Cj[0] = func_00661FBD(local_4i) * local_20b / 30 * 320 >> 12;
                local_Cj[1] = func_00661FF8(local_4i) * local_20b / 30 * 320 >> 12;
                local_8h = rand() % (func_00661FBD(local_20b * 0x400 / 30) / 6);
                local_8h = rand() & 1 ? local_8h : -local_8h;
                func_00662A63((P_009E5084 *)(int)local_Cj, (S_00662A63_C *)(int)local_Cj, (int *)(int)&local_4Cj);
                local_28->f04 = local_14a->f04 + local_Cj[0];
                local_28->f06 = local_14a->f06 + local_Cj[1];
                local_28->f08 = local_14a->f08 + local_8h;
                local_28->f0C = local_1Cf[0];
                local_28->f0E = local_1Cf[1];
                local_28->f10 = local_18p;
                local_28->f18 = local_54i[1];
                local_28->f1A = 0xfc00;
            }
        }
        if (local_14a->f02 == 8) {
            func_005C00C8(local_14a->f1C);
        }
        if (local_14a->f02 > 8 && local_14a->f02 < 12) {
            local_28 = (S_0055DB08_m28 *)(func_005BEBC0((int)func_0055DECF) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_14a->f1C, D_00BD2828[D_00BEE490].f2B, (P_00BADF18 *)((int)local_28 + 4));
            local_28->f04 += rand() % 1000 - 500;
            local_28->f06 += rand() % 1000 - 500;
            local_28->f08 += rand() % 1000 - 500;
            local_28->f14 = 0x3000;
            local_28->f16 = -D_00BD2828[D_00BEE490].f12;
        }
        local_14a->f02++;
        if (local_14a->f02 == 40) {
            local_14a->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055DECF ff7 func_0055DECF */
void func_0055DECF(void)
{
    S_0055DECF_m4 *local_4i;

    local_4i = (S_0055DECF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E7E0 = func_00688985(3, D_00B645FC);
    D_0089E7E4 = func_00688945(3, D_00B645FC);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, local_4i->f16);
    D_0089E7EC = local_4i->f02;
    D_00B645F8 = func_005D1F6B((S_005D1F6B_8 *)&D_0089E7E0, D_00BD27D8 + 112, 12, D_00B645F8);
    if (!D_00DB2454 && D_0089E7E0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089E7E0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055DFA7 ff7 func_0055DFA7 */
void func_0055DFA7(void)
{
    s16 local_74j[2];
    s16 local_70;
    int local_6Ck[4];
    int local_5Ch[2];
    int local_54f[2];
    int unused_4Cb[4];
    S_0055DFA7_m3C *local_3Ch;
    s16 local_38b;
    int local_34p[8];
    s16 local_14a;
    P_00824EA0 *local_10n;
    int local_Cj;
    s16 local_8h[2];
    s16 local_4i[2];

    local_3Ch = (S_0055DFA7_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10n = 0;
    local_Cj = 0;
    local_8h[0] = 0;
    local_8h[1] = 128;
    local_4i[0] = 32;
    local_4i[1] = 0;
    local_74j[0] = local_3Ch->f1A;
    local_74j[1] = local_3Ch->f18;
    local_70 = 0;
    func_00662598((P_009E5084 *)(int)local_74j, (S_005D2B8F_C *)(int)local_6Ck);
    func_00662E50((S_005D2B8F_C *)(int)local_6Ck, (P_00A97BB4 *)D_0089E800);
    *(int *)((char *)local_5Ch + 2) = local_3Ch->f04;
    *(int *)((char *)local_5Ch + 6) = local_3Ch->f06;
    *(int *)((char *)local_54f + 2) = local_3Ch->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_6Ck, (S_00660E0B_8 *)(int)local_34p);
    func_00663133((S_00663133_8 *)(int)local_34p);
    func_006631C7((S_00660E0B_8 *)(int)local_34p);
    if (local_3Ch->f02 >= 18) {
        local_8h[1] = (26 - local_3Ch->f02) * 16;
        local_Cj = 8;
        local_10n = func_00688905(1, D_00B645FC);
    } else {
        local_10n = func_00688905(0, D_00B645FC);
    }
    D_00B645F8 = func_005D1B14((S_005D1B14_8 *)(int)&local_10n, D_00BD27D8 + 112, 12, D_00B645F8);
    if (D_00DB2454) {
    } else {
        if (local_3Ch->f02 == 8) {
            local_14a = rand() & 0xfff;
            local_38b = rand() % 16;
            local_3Ch->f0C = func_00661FBD(local_14a) * local_38b >> 8;
            local_3Ch->f10 = func_00661FF8(local_14a) * local_38b >> 8;
            func_005D2F8C(-256, 50, (P_00BADF18 *)((int)local_3Ch + 12));
            local_3Ch->f1A = rand() % 0x1000;
            local_3Ch->f18 = rand() % 0x1000;
        }
        if (local_3Ch->f02 > 8) {
            local_3Ch->f1A += 128;
            local_3Ch->f0E += 32;
        }
        local_3Ch->f04 += local_3Ch->f0C;
        local_3Ch->f06 += local_3Ch->f0E;
        local_3Ch->f08 += local_3Ch->f10;
        local_3Ch->f02++;
        if (local_3Ch->f02 == 26) {
            local_3Ch->f00 = 0xffff;
        }
    }
}
