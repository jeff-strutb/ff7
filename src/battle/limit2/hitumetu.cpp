#include "game.h"

/* @draft 0x004ACD90 ff7 func_004ACD90 */
void func_004ACD90(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0E2C) {
        local_E4o = 10;
        local_4i = (S_00428FFC_mC *)D_007FC228;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT2/HITUMETU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0E2C, local_18e);
        func_0073F54D(D_007FC220);
    }
}

/* @draft 0x004ACE31 ff7 func_004ACE31 */
int func_004ACE31(int arg0, int arg1)
{
    func_004ACE5F(arg0, arg1);
    D_00AE0E18 = 0;
    D_00AE0E28 = D_00AE0E18;
    return 0;
}

/* @draft 0x004ACE5F ff7 func_004ACE5F */
void func_004ACE5F(int arg0, int arg1)
{
    S_004ACE5F_m4 *local_4i;

    func_004ACD90();
    D_00AE0E14 = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)D_00AE0E08);
    local_4i = (S_004ACE5F_m4 *)(func_005BEBC0((int)func_004ACED7) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1E = arg1;
    D_00BF7579 = 0;
    D_00BF7578 = D_00BF7579;
    D_00BF757A = 64;
    func_005BFBD5(0x1000, 10);
}

/* @draft 0x004ACED7 ff7 func_004ACED7 */
void func_004ACED7(void)
{
    int local_48j;
    s16 local_44g[2];
    s16 local_40i;
    int local_3Ci[4];
    int local_2Cg[2];
    int local_24e[2];
    S_004ACED7_m1C *local_1Ce;
    int unused_18m;
    S_004FAA1C_m14 *local_14a;
    s16 local_10n;
    s16 local_Cj;
    S_004ACED7_m8 *local_8h;
    s16 local_4i;

    local_8h = (S_004ACED7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (D_00AE0E28 < 15 && local_8h->f02 == D_007FC350[D_00AE0E28]) {
            D_00AE0E00 = local_8h->f1E;
            D_00AE0E04 = D_00BF7518[D_00AE0E28];
            D_00AE0E20 = D_00BD2828[D_00AE0E04].f166;
            D_00AE0E22 = D_00BD2828[D_00AE0E04].f168;
            D_00AE0E24 = D_00BD2828[D_00AE0E04].f16A;
            local_4i = rand() % 0x1000;
            local_Cj = D_00BD2828[D_00AE0E04].f12 + 0x5dc;
            D_00AE0DF8 = D_00AE0E20 + (func_00661FF8(local_4i) * local_Cj >> 12);
            D_00AE0DFA = 0;
            D_00AE0DFC = D_00AE0E24 + (func_00661FBD(local_4i) * local_Cj >> 12);
            D_00BD2828[local_8h->f1E].f166 = D_00AE0DF8;
            D_00BD2828[local_8h->f1E].f168 = D_00AE0DFA;
            D_00BD2828[local_8h->f1E].f16A = D_00AE0DFC;
            D_00BD2828[local_8h->f1E].f15E = 0;
            D_00BD2828[local_8h->f1E].f160 = local_4i;
            D_00BD2828[local_8h->f1E].f162 = 0;
            D_00AE0E18 = D_007FC370[D_00AE0E28] - D_007FC350[D_00AE0E28];
            func_005BF2F8(D_00AE0E00, D_00BD2828[D_00AE0E00].f31, 200, 0x208020, 4, D_007FC352[D_00AE0E28] - D_007FC350[D_00AE0E28]);
        }
        if (D_00AE0E18 > 0) {
            D_00AE0E18--;
            if (!D_00AE0E18) {
                local_14a = func_005BFA10(10);
                local_14a->f00 = D_00AE0E04;
                local_14a->f10 = D_00AE0E28;
                func_00438B54(D_00AE0E04, 35, 0xc00);
                local_1Ce = (S_004ACED7_m1C *)(func_005BEBC0((int)func_004AD426) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(D_00AE0E04, D_00BD2828[D_00AE0E04].f2B, (P_00BADF18 *)((int)local_1Ce + 4));
                local_1Ce->f1A = rand() % 3;
                for (local_10n = 0; local_10n < 30; local_10n++) {
                    local_1Ce = (S_004ACED7_m1C *)(func_005BEBC0((int)func_004AD53D) * 32 + (int)&D_00BECDC8[0].f00);
                    func_005D2D70(D_00AE0E04, D_00BD2828[D_00AE0E04].f2B, (P_00BADF18 *)((int)local_1Ce + 4));
                    D_00AE0E20 = 0;
                    D_00AE0E22 = 0;
                    D_00AE0E24 = rand() % 200 + 200;
                    local_44g[0] = rand() % 0x1000;
                    local_44g[1] = rand() % 0x1000;
                    local_40i = 0;
                    func_00662792((S_00662792_8 *)(int)local_44g, (S_00660E0B_8 *)(int)local_3Ci);
                    *(int *)((char *)local_24e + 2) = 0;
                    *(int *)((char *)local_2Cg + 6) = *(int *)((char *)local_24e + 2);
                    *(int *)((char *)local_2Cg + 2) = *(int *)((char *)local_2Cg + 6);
                    func_00663133((S_00663133_8 *)(int)local_3Ci);
                    func_006631C7((S_00660E0B_8 *)(int)local_3Ci);
                    func_00662A63((P_009E5084 *)&D_00AE0E20, (S_00662A63_C *)((int)local_1Ce + 12), (int *)(int)&local_48j);
                    local_1Ce->f1A = rand() % 3;
                }
                local_1Ce = (S_004ACED7_m1C *)(func_005BEBC0((int)func_004AD669) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(D_00AE0E04, D_00BD2828[D_00AE0E04].f2B, (P_00BADF18 *)((int)local_1Ce + 4));
                local_1Ce->f06 = 0;
                func_0073F5C4(func_005C0035((P_009E5084 *)&D_00AE0E20), 0);
                D_00BEC990 = func_005BD3A6(128, 128, 128);
                D_00AE0E28++;
            }
        }
        local_8h->f02++;
        if (local_8h->f02 == 170) {
            func_005BFBD5(0, 10);
            local_8h->f00 = 0xffff;
            func_0073BF7B(341, 15);
            func_0073BF7B(322, 15);
        }
    }
}

/* @draft 0x004AD426 ff7 func_004AD426 */
void func_004AD426(void)
{
    S_004AD426_m4 *local_4i;

    local_4i = (S_004AD426_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC310 = func_00688985(2, D_00AE0E2C);
    D_007FC314 = func_00688945(2, D_00AE0E2C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_007FC310 = func_00688985(D_007FC320[local_4i->f1A], D_00AE0E2C);
    D_007FC314 = func_00688945(D_007FC320[local_4i->f1A], D_00AE0E2C);
    D_007FC31C = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FC310, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_007FC310) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007FC310->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004AD53D ff7 func_004AD53D */
void func_004AD53D(void)
{
    S_004AD53D_m4 *local_4i;

    local_4i = (S_004AD53D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC330 = func_00688985(3, D_00AE0E2C);
    D_007FC334 = func_00688945(3, D_00AE0E2C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_007FC33C = local_4i->f1A;
    D_007FC33A = 128 - local_4i->f02 * 16;
    D_007FC339 = D_007FC33A;
    D_007FC338 = D_007FC339;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FC330, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004AD669 ff7 func_004AD669 */
void func_004AD669(void)
{
    S_004AD669_m10 *local_10g;
    int unused_Ck[2];
    S_004AD669_m4 *local_4i;

    local_4i = (S_004AD669_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_10g = (S_004AD669_m10 *)(func_005BEBC0((int)func_004AD70A) * 32 + (int)&D_00BECDC8[0].f00);
            local_10g->f04 = local_4i->f04;
            local_10g->f06 = local_4i->f06;
            local_10g->f08 = local_4i->f08;
        }
        local_4i->f02++;
        if (local_4i->f02 == 12) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004AD70A ff7 func_004AD70A */
void func_004AD70A(void)
{
    int local_60j[4];
    int local_50h[2];
    int local_48e[2];
    int unused_40o[3];
    S_004AD70A_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004AD70A_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00AE0E32 = local_34e->f02 * 512;
    func_0066239E((P_00B3F1F0 *)D_00AE0E30, (S_00663133_8 *)(int)local_60j);
    local_8h = func_00661FF8(local_34e->f02 * 102) * 0x7f00 >> 12;
    local_10a = local_8h;
    local_Ci = 0x1800 - (func_00661FF8(local_34e->f02 * 102) << 12 >> 12);
    func_00662E50((S_005D2B8F_C *)(int)local_60j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_50h + 2) = local_34e->f04;
    *(int *)((char *)local_50h + 6) = local_34e->f06;
    *(int *)((char *)local_48e + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_60j, (S_00660E0B_8 *)(int)local_30c);
    func_00663133((S_00663133_8 *)(int)local_30c);
    func_006631C7((S_00660E0B_8 *)(int)local_30c);
    func_00662E1F(0, 0, 0);
    D_007FC34A = local_34e->f02 * 409;
    D_007FC340 = func_00688905(1, D_00AE0E2C);
    D_00AE0E10 = func_005D1B14((S_005D1B14_8 *)&D_007FC340, D_00BD27D8 + 112, 12, D_00AE0E10);
    D_007FC340 = func_00688905(0, D_00AE0E2C);
    D_00AE0E10 = func_005D1B14((S_005D1B14_8 *)&D_007FC340, D_00BD27D8 + 112, 12, D_00AE0E10);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 10) {
            local_34e->f00 = 0xffff;
        }
    }
}
