#include "game.h"

/* @draft 0x00544500 ff7 func_00544500 */
void func_00544500(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5E9D0) {
        local_E4o = 11;
        local_4i = (S_00428FFC_mC *)D_0089A598;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/NOZAN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5E9D0, local_18e);
    }
}

/* @draft 0x00544590 ff7 func_00544590 */
void func_00544590(int arg0, int arg1)
{
    func_005445A5(arg0, arg1);
}

/* @draft 0x005445A5 ff7 func_005445A5 */
void func_005445A5(int arg0, int arg1)
{
    int local_4i;

    func_00544500();
    D_00B5E9B8 = arg0;
    local_4i = func_005BEBC0((int)func_0054464D) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00B5E9A8);
    func_00430CA2(291, arg1, 64);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x1000, 20);
}

/* @draft 0x0054464D ff7 func_0054464D */
void func_0054464D(void)
{
    S_0054464D_m1C *local_1Ck;
    int unused_18a;
    s16 local_14e;
    int unused_10l;
    S_0054464D_mC *local_Cj;
    int unused_8l[2];

    local_Cj = (S_0054464D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (local_Cj->f02 >= 0 && local_Cj->f02 < 30) {
        for (local_14e = 0; local_14e < 2; local_14e++) {
            local_1Ck = (S_0054464D_m1C *)(func_005BEBC0((int)func_00544CB3) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Ck->f04 = D_00B5E9A8;
            local_1Ck->f06 = 0xf060;
            local_1Ck->f08 = D_00B5E9AC;
            local_1Ck->f14 = rand() % 0x1000;
            local_1Ck->f18 = rand() % 0xfa0;
            local_1Ck->f16 = local_14e;
        }
    }
    if (local_Cj->f02 >= 15 && (local_Cj->f02 < 30 && !(local_Cj->f02 % 2))) {
        local_1Ck = (S_0054464D_m1C *)(func_005BEBC0((int)func_00544E73) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Ck->f04 = D_00B5E9A8;
        local_1Ck->f06 = 0xf060;
        local_1Ck->f08 = D_00B5E9AC;
        local_1Ck->f14 = rand() % 0x1000;
        local_1Ck->f18 = rand() % 0xfa0;
        local_1Ck->f16 = rand() & 1;
    }
    if (local_Cj->f02 > 20 && local_Cj->f02 < 60) {
        for (local_14e = 0; local_14e < 10; local_14e++) {
            if (D_00B5E9B8 & 1 << local_14e) {
                local_1Ck = (S_0054464D_m1C *)(func_005BED02((int)func_00544B92) * 32 + (int)&D_00BEDA50[0].f00);
                func_005D2D70(local_14e, D_00BD2828[local_14e].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
                local_1Ck->f04 += rand() % 1000 - 500;
                local_1Ck->f06 += rand() % 1000 - 500;
                local_1Ck->f08 += rand() % 1000 - 500;
                local_1Ck->f16 = 0;
            }
        }
    }
    if (local_Cj->f02 == 70) {
        for (local_14e = 0; local_14e < 10; local_14e++) {
            if (D_00B5E9B8 & 1 << local_14e) {
                func_005C00C8(local_14e);
            }
        }
        func_00430CA2(250, -1, 64);
    }
    if (local_Cj->f02 > 66 && (local_Cj->f02 < 74 && !(local_Cj->f02 % 2))) {
        for (local_14e = 0; local_14e < 10; local_14e++) {
            if (D_00B5E9B8 & 1 << local_14e) {
                local_1Ck = (S_0054464D_m1C *)(func_005BED02((int)func_00544B92) * 32 + (int)&D_00BEDA50[0].f00);
                func_005D2D70(local_14e, D_00BD2828[local_14e].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
                local_1Ck->f04 += rand() % 0x578 - 700;
                local_1Ck->f06 += rand() % 0x578 - 700;
                local_1Ck->f08 += rand() % 0x578 - 700;
                local_1Ck->f16 = 5;
                local_1Ck = (S_0054464D_m1C *)(func_005BED02((int)func_00544B92) * 32 + (int)&D_00BEDA50[0].f00);
                func_005D2D70(local_14e, D_00BD2828[local_14e].f2B, (P_00BADF18 *)((int)local_1Ck + 4));
                local_1Ck->f04 += rand() % 600 - 300;
                local_1Ck->f06 += rand() % 600 - 300;
                local_1Ck->f08 += rand() % 600 - 300;
                local_1Ck->f16 = rand() % 4 + 1;
            }
        }
    }
    local_Cj->f02++;
    if (local_Cj->f02 == 80) {
        func_005BFBD5(0, 20);
        local_Cj->f00 = 0xffff;
    }
}

/* @draft 0x00544B92 ff7 func_00544B92 */
void func_00544B92(void)
{
    S_00544B92_m4 *local_4i;

    local_4i = (S_00544B92_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f16 ? 0x2000 : 0x1800, 0);
    D_0089A684 = local_4i->f02;
    D_0089A678 = func_00688985(D_0089A688[local_4i->f16], D_00B5E9D0);
    if (local_4i->f16) {
        D_0089A67C = func_00688945(D_0089A688[local_4i->f16], D_00B5E9D0);
    } else {
        D_0089A67C = func_00428470(3, D_0099F688);
    }
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089A678, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else if (D_0089A678) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089A678->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00544CB3 ff7 func_00544CB3 */
void func_00544CB3(void)
{
    s16 local_10i[2];
    s16 local_Cd;
    s16 local_8e;
    S_00544CB3_m4 *local_4i;

    local_4i = (S_00544CB3_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089A6B0 = func_00688985(4, D_00B5E9D0);
    D_0089A6B4 = func_00688945(4, D_00B5E9D0);
    local_8e = local_4i->f02 < 22 ? 8 : 30 - local_4i->f02;
    local_10i[0] = func_00661FF8(local_4i->f14) * local_4i->f18 >> 12;
    local_Cd = func_00661FBD(local_4i->f14) * local_4i->f18 >> 12;
    local_10i[0] += local_4i->f04;
    local_Cd += local_4i->f08;
    local_10i[1] = local_4i->f06;
    func_005D2AB4((P_009E5084 *)(int)local_10i, (func_00661FF8(local_4i->f02 * 768) * 0x800 >> 12) + 0x1000, 0);
    D_0089A6BA = local_8e * 16;
    D_0089A6B9 = D_0089A6BA;
    D_0089A6B8 = D_0089A6B9;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089A6B0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f06 += 133;
        local_4i->f14 += 64 - local_4i->f16 * 128;
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00544E73 ff7 func_00544E73 */
void func_00544E73(void)
{
    s16 local_74i[2];
    s16 local_70j;
    s16 local_6Cj[2];
    s16 local_68h;
    int local_64e[4];
    int local_54f[2];
    int local_4Cf[2];
    s16 local_44d;
    S_00544E73_m40 *local_40b;
    int unused_3Cp[2];
    S_00544E73_m34 *local_34p;
    int local_30a[8];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34p = (S_00544E73_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089A6C0 = func_00688905(0, D_00B5E9D0);
    local_44d = local_34p->f02 < 22 ? 8 : 30 - local_34p->f02;
    local_6Cj[0] = func_00661FF8(local_34p->f14) * local_34p->f18 >> 12;
    local_68h = func_00661FBD(local_34p->f14) * local_34p->f18 >> 12;
    local_6Cj[0] += local_34p->f04;
    local_68h += local_34p->f08;
    local_6Cj[1] = local_34p->f06;
    local_74i[0] = local_34p->f02 * 256;
    local_74i[1] = local_34p->f02 * 512;
    local_70j = 0;
    func_00662598((P_009E5084 *)(int)local_74i, (S_005D2B8F_C *)(int)local_64e);
    local_8h = 0x1000;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_64e, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_54f + 2) = local_6Cj[0];
    *(int *)((char *)local_54f + 6) = local_6Cj[1];
    *(int *)((char *)local_4Cf + 2) = local_68h;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64e, (S_00660E0B_8 *)(int)local_30a);
    func_00663133((S_00663133_8 *)(int)local_30a);
    func_006631C7((S_00660E0B_8 *)(int)local_30a);
    func_00662E1F(0, 0, 0);
    D_00B5E9B4 = func_005D1B14((S_005D1B14_8 *)&D_0089A6C0, D_00BD27D8 + 112, 12, D_00B5E9B4);
    if (D_00DB2454) {
    } else {
        local_34p->f06 += 133;
        local_34p->f14 += 64 - local_34p->f16 * 128;
        local_34p->f02++;
        if (local_34p->f02 == 30) {
            local_40b = (S_00544E73_m40 *)(func_005BEBC0((int)func_005450AF) * 32 + (int)&D_00BECDC8[0].f00);
            local_40b->f04 = local_6Cj[0];
            local_40b->f06 = local_6Cj[1];
            local_40b->f08 = local_68h;
            local_34p->f00 = 0xffff;
        }
    }
}

/* @draft 0x005450AF ff7 func_005450AF */
void func_005450AF(void)
{
    int unused_50d;
    s16 local_4Ck[2];
    s16 local_48f;
    int local_44d[4];
    int local_34c[2];
    int local_2Cd[2];
    S_005450AF_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_005450AF_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Ck[0] = 0;
    local_4Ck[1] = local_24o->f02 * 256;
    local_48f = 0;
    func_00662598((P_009E5084 *)(int)local_4Ck, (S_005D2B8F_C *)(int)local_44d);
    D_00B5E9C8 = local_24o->f02 * 512 + 0x1000;
    D_00B5E9C4 = D_00B5E9C8;
    D_00B5E9C0 = D_00B5E9C4;
    func_00662E50((S_005D2B8F_C *)(int)local_44d, (P_00A97BB4 *)&D_00B5E9C0);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44d, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089A6AA = 128 - local_24o->f02 * 6;
    D_0089A6A4 = 40;
    D_0089A6A0 = func_00688905(2, D_00B5E9D0);
    D_00B5E9B4 = func_005D1B14((S_005D1B14_8 *)&D_0089A6A0, D_00BD27D8 + 112, 12, D_00B5E9B4);
    D_0089A6A0 = func_00688905(1, D_00B5E9D0);
    D_00B5E9B4 = func_005D1B14((S_005D1B14_8 *)&D_0089A6A0, D_00BD27D8 + 112, 12, D_00B5E9B4);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}
