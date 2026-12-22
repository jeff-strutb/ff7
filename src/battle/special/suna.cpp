#include "game.h"

/* @draft 0x0055A680 ff7 func_0055A680 */
void func_0055A680(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B64550) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_0089E1B0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SUNA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B64550, local_18e);
    }
}

/* @draft 0x0055A710 ff7 func_0055A710 */
void func_0055A710(void)
{
}

/* @draft 0x0055A715 ff7 func_0055A715 */
void func_0055A715(int arg0, int arg1)
{
    int local_8a;
    s16 local_4i;

    func_0055A680();
    D_00B63EF0 = (S_0044246C_m50 *)D_00D7FB00;
    D_00B63F08 = 0;
    D_00B63EF8 = 0x1a00;
    D_00B63EFC = 0x1000;
    D_00B63F00 = 0x1a00;
    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B63F10[local_4i].f00 = 0;
    }
    D_00B63EF4 = arg0;
    local_8a = func_005BEBC0((int)func_0055A7F3) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)(local_8a + 4));
    func_005BFE39(arg0, (S_005BFE39_C *)(local_8a + 12));
    func_00430CA2(105, arg1, 64);
}

/* @draft 0x0055A7F3 ff7 func_0055A7F3 */
void func_0055A7F3(void)
{
    S_0055A7F3_m24 *local_24k;
    s16 local_20i;
    int unused_1C;
    s16 local_18e;
    s16 local_14b;
    S_0055A7F3_m10 *local_10;
    s16 local_Ci;
    s16 local_8h;
    s16 local_4i;

    local_10 = (S_0055A7F3_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_10->f02) {
            local_4i = func_00662033(local_10->f0C - local_10->f04, local_10->f10 - local_10->f08);
            local_24k = (S_0055A7F3_m24 *)(func_005BEBC0((int)func_0055AC6F) * 32 + (int)&D_00BECDC8[0].f00);
            local_24k->f04 = local_10->f04;
            local_24k->f06 = local_10->f06;
            local_24k->f08 = local_10->f08;
            local_24k->f0C = (local_10->f0C - local_10->f04) / 20;
            local_24k->f0E = 0;
            local_24k->f10 = (local_10->f10 - local_10->f08) / 20;
            local_24k->f14 = local_4i;
            local_24k->f1A = 0;
            local_24k = (S_0055A7F3_m24 *)(func_005BEBC0((int)func_0055B113) * 32 + (int)&D_00BECDC8[0].f00);
            local_24k->f04 = local_10->f04;
            local_24k->f06 = local_10->f06;
            local_24k->f08 = local_10->f08;
            local_24k->f10 = 0x400;
            local_24k->f0E = local_4i - 0x400;
            local_Ci = local_10->f0C - local_10->f04;
            local_8h = local_10->f10 - local_10->f08;
            local_14b = func_006631F6(local_Ci * local_Ci + local_8h * local_8h);
            local_24k->f18 = local_14b * 0x1500 / 0xaf0;
            local_24k->f1A = 0;
        }
        if (local_10->f02 == 35) {
            for (local_18e = 0; local_18e < 10; local_18e++) {
                if (D_00B63EF4 & 1 << local_18e) {
                    func_005C00C8(local_18e);
                }
            }
        }
        if (local_10->f02 > 31 && local_10->f02 < 39) {
            for (local_18e = 0; local_18e < 10; local_18e++) {
                if (D_00B63EF4 & 1 << local_18e) {
                    for (local_20i = 0; local_20i < 2; local_20i++) {
                        local_24k = (S_0055A7F3_m24 *)(func_005BEBC0((int)func_0055AB85) * 32 + (int)&D_00BECDC8[0].f00);
                        func_005D2D70(local_18e, D_00BD2828[local_18e].f2B, (P_00BADF18 *)((int)local_24k + 4));
                        local_24k->f04 += rand() % 1000 - 500;
                        local_24k->f06 += rand() % 1000 - 500;
                        local_24k->f08 += rand() % 1000 - 500;
                        local_24k->f16 = rand() & 3;
                    }
                }
            }
        }
        local_10->f02++;
        if (local_10->f02 == 50) {
            local_10->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055AB85 ff7 func_0055AB85 */
void func_0055AB85(void)
{
    S_0055AB85_m4 *local_4i;

    local_4i = (S_0055AB85_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_0089E224 = local_4i->f02;
    D_0089E218 = func_00688985(D_0089E228[local_4i->f16], D_00B64550);
    D_0089E21C = func_00688945(D_0089E228[local_4i->f16], D_00B64550);
    D_00B63EF0 = func_005D1F6B((S_005D1F6B_8 *)&D_0089E218, D_00BD27D8 + 112, 12, D_00B63EF0);
    if (!D_00DB2454 && D_0089E218) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089E218->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055AC6F ff7 func_0055AC6F */
void func_0055AC6F(void)
{
    S_0055AC6F_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_0055AE5A_8 *local_4i;

    local_4i = (S_0055AE5A_8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0055AE5A(local_4i);
    if (D_00DB2454) {
    } else {
        local_4i->f1A += 8;
        if (local_4i->f02 > 0 && local_4i->f02 < 40) {
            for (local_8e = 0; local_8e < 8; local_8e++) {
                local_10i = func_0055ADF5();
                if (local_10i) {
                    local_10i->f02 = rand() % 512;
                    local_10i->f04 = rand() & 0xfff;
                }
            }
        }
        local_8e = 0;
        for (local_Cd = 0; local_8e < 200; local_8e++) {
            if (D_00B63F10[local_8e].f00) {
                local_Cd++;
                D_00B63F10[local_8e].f04 -= 128;
                D_00B63F10[local_8e].f06++;
                if (D_00B63F10[local_8e].f06 == 25) {
                    D_00B63F10[local_8e].f00 = 0;
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 > 40 && !local_Cd) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055ADF5 ff7 func_0055ADF5 */
S_0055AC6F_m10 *func_0055ADF5(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00B63F10[local_4i].f00) {
            D_00B63F10[local_4i].f00 = 1;
            D_00B63F10[local_4i].f06 = 0;
            return (S_0055AC6F_m10 *)((int)&D_00B63F10[0].f00 + local_4i * 8);
        }
    }
    return 0;
}

/* @draft 0x0055AE5A ff7 func_0055AE5A */
void func_0055AE5A(S_0055AE5A_8 *arg0)
{
    s16 local_4Cm[2];
    s16 local_48g;
    int local_44h;
    s16 local_40f[2];
    s16 local_3C;
    s16 local_38c;
    S_00669EEE_m64 *local_34e;
    int local_30c;
    s16 local_2Cc;
    int local_28a[4];
    int local_18n[2];
    int local_10o[2];
    s16 local_8h;
    int local_4i;

    local_48g = 0;
    local_4Cm[0] = local_48g;
    local_4Cm[1] = arg0->f14;
    func_00662598((P_009E5084 *)(int)local_4Cm, (S_005D2B8F_C *)(int)local_28a);
    *(int *)((char *)local_10o + 2) = 0;
    *(int *)((char *)local_18n + 6) = *(int *)((char *)local_10o + 2);
    *(int *)((char *)local_18n + 2) = *(int *)((char *)local_18n + 6);
    local_8h = 0;
    for (local_38c = 0; local_8h < 200; local_8h++) {
        if (D_00B63F10[local_8h].f00) {
            local_38c++;
            local_40f[0] = func_00661FBD(D_00B63F10[local_8h].f04) * D_00B63F10[local_8h].f02 * D_00B63F10[local_8h].f06 / 20 * (arg0->f1A + 256) >> 20;
            local_40f[1] = func_00661FF8(D_00B63F10[local_8h].f04) * D_00B63F10[local_8h].f02 * D_00B63F10[local_8h].f06 / 20 * (arg0->f1A + 256) >> 20;
            local_3C = 0;
            func_00663133((S_00663133_8 *)(int)local_28a);
            func_006631C7((S_00660E0B_8 *)(int)local_28a);
            func_00662A63((P_009E5084 *)(int)local_40f, (S_00662A63_C *)(int)local_40f, (int *)(int)&local_44h);
            local_40f[0] += arg0->f04 + arg0->f0C * D_00B63F10[local_8h].f06;
            local_40f[1] += arg0->f06 + arg0->f0E * D_00B63F10[local_8h].f06;
            local_3C += arg0->f08 + arg0->f10 * D_00B63F10[local_8h].f06;
            func_00663133((S_00663133_8 *)D_00BEE1E0);
            func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
            func_00666D40();
            local_34e = (S_00669EEE_m64 *)D_00B63EF0;
            local_34e->f00 = local_34e->f00 & 0xffffff | 0x2000000;
            local_34e->f07 = 104;
            local_34e->f07 = 106;
            local_30c = func_00667605((P_00A9D7E0 *)(int)local_40f, (int)&local_4i, (int *)(int)&local_44h);
            local_2Cc = D_00B63F10[local_8h].f06 < 17 ? 8 : 25 - D_00B63F10[local_8h].f06;
            local_34e->f04 = local_2Cc * 128 >> 3;
            local_34e->f05 = local_2Cc * 128 >> 3;
            local_34e->f06 = 0 * local_4i >> 3;
            func_00669EEE(local_34e);
        }
    }
}

/* @draft 0x0055B113 ff7 func_0055B113 */
void func_0055B113(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_0055B113_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0055B113_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E238 = func_00688905(0, D_00B64550);
    local_24o->f0C = -local_24o->f02 * 128;
    func_00662598((P_009E5084 *)((int)local_24o + 12), (S_005D2B8F_C *)(int)local_54g);
    D_00B63EFC = local_24o->f18;
    D_00B63F00 = (local_24o->f1A + 256) * 0x1a00 >> 8;
    D_00B63EF8 = D_00B63F00;
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)&D_00B63EF8);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_0089E242 = D_00B63F08 * 16;
    D_00B63EF0 = func_005D1B14((S_005D1B14_8 *)&D_0089E238, D_00BD27D8 + 112, 12, D_00B63EF0);
    if (D_00DB2454) {
    } else {
        local_24o->f1A += 8;
        if (local_24o->f02 < 8) {
            D_00B63F08++;
        }
        if (local_24o->f02 > 45) {
            D_00B63F08--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 53) {
            local_24o->f00 = 0xffff;
        }
    }
}
