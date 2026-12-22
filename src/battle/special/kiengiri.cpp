#include "game.h"

/* @draft 0x0055B9E0 ff7 func_0055B9E0 */
void func_0055B9E0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B6458C) {
        local_E4o = 8;
        local_4i = (S_00428FFC_mC *)D_0089E3B8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KIENGIRI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B6458C, local_18e);
    }
}

/* @draft 0x0055BA70 ff7 func_0055BA70 */
void func_0055BA70(int arg0, int arg1)
{
    func_0055B9E0();
    D_00B645B0 = 0;
    func_005BFCAE(arg0, arg1, 4, (int)func_0055BAAB);
    func_00430CA2(103, arg1, 64);
}

/* @draft 0x0055BAAB ff7 func_0055BAAB */
void func_0055BAAB(int arg0, int arg1)
{
    S_0055BAAB_mC *local_Cd;
    int unused_8l[2];

    local_Cd = (S_0055BAAB_mC *)(func_005BEBC0((int)func_0055BB2E) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_Cd + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_Cd + 12));
    local_Cd->f14 = arg0;
    local_Cd->f16 = arg1;
}

/* @draft 0x0055BB2E ff7 func_0055BB2E */
void func_0055BB2E(void)
{
    int local_48j;
    s16 local_44g[2];
    s16 local_40f;
    int local_3C[4];
    int local_2Ch[2];
    int local_24b[2];
    S_0055BB2E_m1C *local_1Cc;
    int unused_18k;
    s16 local_14o;
    int unused_10h[3];
    S_0055BB2E_m4 *local_4i;

    local_4i = (S_0055BB2E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_1Cc = (S_0055BB2E_m1C *)(func_005BEBC0((int)func_0055BE51) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cc->f0C = 0;
            local_1Cc->f0C = 0;
            local_1Cc->f0E = func_00662033(local_4i->f0C - local_4i->f04, local_4i->f10 - local_4i->f08);
            local_44g[1] = 0;
            local_44g[0] = local_44g[1];
            local_40f = 200;
            func_00662598((P_009E5084 *)((int)local_1Cc + 12), (S_005D2B8F_C *)(int)local_3C);
            *(int *)((char *)local_24b + 2) = 0;
            *(int *)((char *)local_2Ch + 6) = *(int *)((char *)local_24b + 2);
            *(int *)((char *)local_2Ch + 2) = *(int *)((char *)local_2Ch + 6);
            func_00663133((S_00663133_8 *)(int)local_3C);
            func_006631C7((S_00660E0B_8 *)(int)local_3C);
            func_00662A63((P_009E5084 *)(int)local_44g, (S_00662A63_C *)(int)local_44g, (int *)(int)&local_48j);
            local_1Cc->f04 = local_4i->f04 + local_44g[0];
            local_1Cc->f06 = local_4i->f06 + local_44g[1];
            local_1Cc->f08 = local_4i->f08 + local_40f;
        }
        if (local_4i->f02 == 2) {
            local_1Cc = (S_0055BB2E_m1C *)(func_005BEBC0((int)func_0055C0ED) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cc->f04 = local_4i->f04;
            local_1Cc->f06 = local_4i->f06;
            local_1Cc->f08 = local_4i->f08;
            local_1Cc->f0C = (local_4i->f0C - local_4i->f04) / 12;
            local_1Cc->f0E = (local_4i->f0E - local_4i->f06) / 12;
            local_1Cc->f10 = (local_4i->f10 - local_4i->f08) / 12;
            local_1Cc->f1A = func_00662033(local_4i->f0C - local_4i->f04, local_4i->f10 - local_4i->f08) + 0x400;
            local_1Cc->f16 = local_4i->f16;
        }
        if (local_4i->f02 == 16) {
            func_00438B54(local_4i->f14, 9, 0x1000);
            func_005C00C8(local_4i->f14);
        }
        if (local_4i->f02 > 10 && local_4i->f02 < 16) {
            for (local_14o = 0; local_14o < 2; local_14o++) {
                local_1Cc = (S_0055BB2E_m1C *)(func_005BEBC0((int)func_0055BFDD) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_4i->f14, D_00BD2828[local_4i->f14].f2B, (P_00BADF18 *)((int)local_1Cc + 4));
                local_1Cc->f18 = rand() % 6;
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the pictures of the effect one after another, turned by three angles.
 * HOW: The picture is placed at f04 and turned by the angles at f0C with a size of 0x1600, then
 *      drawn with the frame number. The slot is freed after the last picture.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0055BE51 ff7 func_0055BE51 */
void func_0055BE51(void)
{
    S_0055BE51_m4 *local_4i;

    local_4i = (S_0055BE51_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E458 = func_00688985(7, D_00B6458C);
    D_0089E45C = func_00688945(7, D_00B6458C);
    func_0055BF2B((P_009E5084 *)((int)local_4i + 4), *(Block8 *)&local_4i->f0C, 0x1600);
    D_0089E464 = local_4i->f02;
    D_00B64588 = func_005D1F6B((S_005D1F6B_8 *)&D_0089E458, D_00BD27D8 + 112, 12, D_00B64588);
    if (!D_00DB2454 && D_0089E458) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089E458->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055BF2B ff7 func_0055BF2B */
int func_0055BF2B(P_009E5084 *arg0, Block8 arg1, s16 arg2)
{
    int unused_14o[4];
    int local_4i;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C(arg0, (P_00A21A58 *)D_00B645A2, (int *)(int)&local_4i);
    D_00B645A0 = arg2;
    D_00B64598 = D_00B645A0;
    D_00B64590 = D_00B64598;
    func_006619F6((S_00663133_8 *)&D_00B64590, (S_005D2B8F_C *)D_00BEE1E0);
    func_00662598((P_009E5084 *)(int)&arg1, (S_005D2B8F_C *)D_00B64568);
    func_006619F6((S_00663133_8 *)&D_00B64590, (S_005D2B8F_C *)D_00B64568);
    func_00663133((S_00663133_8 *)&D_00B64590);
    func_006631C7((S_00660E0B_8 *)&D_00B64590);
    return (int)&D_00B64590;
}

/* @draft 0x0055BFDD ff7 func_0055BFDD */
void func_0055BFDD(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    S_0055BFDD_m4 *local_4i;

    local_4i = (S_0055BFDD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ck = 1;
    local_18f = 2;
    local_14d = 3;
    local_10c = 4;
    local_Ch = 5;
    local_8g = 6;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_0089E474 = local_4i->f02;
    D_0089E468 = func_00688985(*(int *)((char *)&local_1Ck + local_4i->f18 * 4), D_00B6458C);
    D_0089E46C = func_00688945(*(int *)((char *)&local_1Ck + local_4i->f18 * 4), D_00B6458C);
    D_00B64588 = func_005D1F6B((S_005D1F6B_8 *)&D_0089E468, D_00BD27D8 + 112, 12, D_00B64588);
    if (!D_00DB2454 && D_0089E468) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089E468->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055C0ED ff7 func_0055C0ED */
void func_0055C0ED(void)
{
    s16 local_44j[2];
    s16 local_40h;
    int local_3Cl[4];
    int local_2Cj[2];
    int local_24d[2];
    int unused_1Cb;
    s16 local_18c;
    S_0055C0ED_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_14p = (S_0055C0ED_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E478 = func_00688905(0, D_00B6458C);
    local_18c = local_14p->f02 < 12 ? local_14p->f02 : 12;
    local_44j[0] = local_18c * 0x400 / 12 + 0x400;
    local_44j[1] = local_14p->f1A;
    local_40h = -local_14p->f02 * 512;
    func_00662598((P_009E5084 *)(int)local_44j, (S_005D2B8F_C *)(int)local_3Cl);
    local_8h = (local_18c * 256 + 0x800) * D_00BD2828[local_14p->f16].f12 / 600;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_3Cl, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_2Cj + 2) = local_14p->f04;
    *(int *)((char *)local_2Cj + 6) = local_14p->f06;
    *(int *)((char *)local_24d + 2) = local_14p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Cl, (S_00660E0B_8 *)(int)local_3Cl);
    func_00663133((S_00663133_8 *)(int)local_3Cl);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cl);
    func_00662E1F(0, 0, 0);
    D_0089E482 = D_00B645B0 * 600;
    D_0089E47C = D_00B645B0 ? 136 : 128;
    D_00B64588 = func_005D1B14((S_005D1B14_8 *)&D_0089E478, D_00BD27D8 + 112, 12, D_00B64588);
    if (D_00DB2454) {
    } else {
        local_14p->f04 += local_14p->f0C;
        local_14p->f06 += local_14p->f0E;
        local_14p->f08 += local_14p->f10;
        if (local_14p->f02 > 12) {
            D_00B645B0++;
        }
        local_14p->f02++;
        if (local_14p->f02 == 18) {
            local_14p->f00 = 0xffff;
        }
    }
}
