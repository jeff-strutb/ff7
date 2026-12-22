#include "game.h"

/* @draft 0x005556D0 ff7 func_005556D0 */
void func_005556D0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B60790) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_0089D810;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/MISAIRU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B60790, local_18e);
    }
}

/* @draft 0x00555760 ff7 func_00555760 */
void func_00555760(int arg0, int arg1)
{
    func_005556D0();
    D_00B6078C = (S_0044246C_m50 *)D_00D7FB00;
    func_00555784(arg0, arg1);
}

/* @draft 0x00555784 ff7 func_00555784 */
void func_00555784(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_005557B4);
    func_00430CA2(130, arg1, 64);
}

/* @draft 0x005557B4 ff7 func_005557B4 */
void func_005557B4(int arg0, int arg1)
{
    S_005557B4_m4 *local_4i;

    local_4i = (S_005557B4_m4 *)(func_005BEBC0((int)func_0055582A) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0055582A ff7 func_0055582A */
void func_0055582A(void)
{
    int unused_54c[11];
    S_0055582A_m28 *local_28f;
    int unused_24p;
    s16 local_20c;
    int unused_1Cn[2];
    S_0055582A_m14 *local_14o;
    int unused_10g[4];

    local_14o = (S_0055582A_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_14o->f02) {
            local_28f = (S_0055582A_m28 *)(func_005BEBC0((int)func_00555B50) * 32 + (int)&D_00BECDC8[0].f00);
            local_28f->f04 = local_14o->f04;
            local_28f->f06 = local_14o->f06;
            local_28f->f08 = local_14o->f08;
            local_28f->f14 = func_00662033(local_14o->f0C - local_14o->f04, local_14o->f10 - local_14o->f08);
            local_28f->f0C = (local_14o->f0C - local_14o->f04) / 15;
            local_28f->f0E = (local_14o->f0E - local_14o->f06) / 15;
            local_28f->f10 = (local_14o->f10 - local_14o->f08) / 15;
            local_28f->f1A = 50;
        }
        if (local_14o->f02 == 20) {
            func_005C00C8(local_14o->f1C);
        }
        if (local_14o->f02 > 20 && local_14o->f02 < 24) {
            for (local_20c = 0; local_20c < 2; local_20c++) {
                local_28f = (S_0055582A_m28 *)(func_005BEBC0((int)func_00555A7F) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_14o->f1C, D_00BD2828[local_14o->f1C].f2B, (P_00BADF18 *)((int)local_28f + 4));
                local_28f->f04 += rand() % 1000 - 500;
                local_28f->f06 += rand() % 1000 - 500;
                local_28f->f08 += rand() % 1000 - 500;
            }
        }
        local_14o->f02++;
        if (local_14o->f02 == 40) {
            local_14o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00555A7F ff7 func_00555A7F */
void func_00555A7F(void)
{
    S_00555A7F_m4 *local_4i;

    local_4i = (S_00555A7F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D860 = func_00688985(3, D_00B60790);
    D_0089D864 = func_00688945(3, D_00B60790);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089D86C = local_4i->f02;
    D_00B6078C = func_005D1F6B((S_005D1F6B_8 *)&D_0089D860, D_00BD27D8 + 112, 12, D_00B6078C);
    if (!D_00DB2454 && D_0089D860) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089D860->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00555B50 ff7 func_00555B50 */
void func_00555B50(void)
{
    int local_84h;
    s16 local_80j[2];
    s16 local_7Cj;
    s16 local_78g[2];
    s16 local_74h;
    S_00669EEE_m64 *local_70e;
    int local_6Ci;
    int local_68[4];
    int local_58d[2];
    int local_50d[2];
    int unused_48m;
    s16 local_44b;
    int local_40p;
    s16 local_3Cd;
    s16 local_38p;
    S_00555B50_m34 *local_34n;
    int unused_30i;
    int local_2Co[9];
    s16 local_8i[2];
    s16 local_4i;

    local_34n = (S_00555B50_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D880 = func_00688905(0, D_00B60790);
    D_0089D890 = func_00688985(1, D_00B60790);
    D_0089D894 = func_00688945(1, D_00B60790);
    D_0089D8A0 = func_00688985(2, D_00B60790);
    D_0089D8A4 = func_00688945(2, D_00B60790);
    local_80j[0] = 0xfc00;
    local_80j[1] = 0xfc00;
    local_7Cj = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_80j, (S_00663133_8 *)(int)local_68);
    func_0066217C(local_34n->f14, (S_005D2B8F_C *)(int)local_68);
    func_00662E50((S_005D2B8F_C *)(int)local_68, (P_00A97BB4 *)D_0089D870);
    *(int *)((char *)local_58d + 2) = local_34n->f04;
    *(int *)((char *)local_58d + 6) = local_34n->f06;
    *(int *)((char *)local_50d + 2) = local_34n->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_68, (S_00660E0B_8 *)(int)local_2Co);
    func_00663133((S_00663133_8 *)(int)local_2Co);
    func_006631C7((S_00660E0B_8 *)(int)local_2Co);
    func_00662E1F(0, 0, 0);
    D_00B6078C = func_005D1B14((S_005D1B14_8 *)&D_0089D880, D_00BD27D8 + 112, 12, D_00B6078C);
    local_80j[1] = local_34n->f14;
    local_7Cj = 0;
    local_80j[0] = local_7Cj;
    local_78g[1] = 0;
    local_78g[0] = local_78g[1];
    local_74h = 0xff9c;
    func_00662598((P_009E5084 *)(int)local_80j, (S_005D2B8F_C *)(int)local_68);
    *(int *)((char *)local_58d + 2) = local_34n->f04;
    *(int *)((char *)local_58d + 6) = local_34n->f06;
    *(int *)((char *)local_50d + 2) = local_34n->f08;
    func_00663133((S_00663133_8 *)(int)local_68);
    func_006631C7((S_00660E0B_8 *)(int)local_68);
    func_00662A63((P_009E5084 *)(int)local_78g, (S_00662A63_C *)(int)local_78g, (int *)(int)&local_84h);
    func_005D2AB4((P_009E5084 *)(int)local_78g, 0x2000, 0);
    D_0089D89C = local_34n->f02 % D_0089D890->f00->f04;
    D_00B6078C = func_005D1F6B((S_005D1F6B_8 *)&D_0089D890, D_00BD27D8 + 112, 12, D_00B6078C);
    if (local_34n->f02 >= 6) {
        local_8i[0] = local_78g[0];
        local_8i[1] = local_78g[1];
        local_4i = local_74h;
        local_3Cd = -func_00661FF8(local_34n->f14) * (local_34n->f02 % 2 * 80 + 80) >> 12;
        local_38p = -func_00661FBD(local_34n->f14) * (local_34n->f02 % 2 * 80 + 80) >> 12;
        for (local_44b = 0; local_44b < 12; local_44b++) {
            func_005D2AB4((P_009E5084 *)(int)local_8i, 0x2000, 0);
            D_0089D8AC = local_44b >> 1;
            D_00B6078C = func_005D1F6B((S_005D1F6B_8 *)&D_0089D8A0, D_00BD27D8 + 112, 12, D_00B6078C);
            local_8i[0] += local_3Cd;
            local_4i += local_38p;
        }
    }
    if (D_00DB2454) {
    } else {
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        for (local_44b = 0; local_44b < 10; local_44b++) {
            local_8i[0] = local_78g[0] + rand() % 400 + (-200);
            local_8i[1] = local_78g[1] + rand() % 400 + (-200);
            local_4i = local_74h + rand() % 400 + (-200);
            local_70e = (S_00669EEE_m64 *)D_00B6078C;
            local_70e->f00 = local_70e->f00 & 0xffffff | 0x2000000;
            local_70e->f07 = 104;
            local_70e->f07 = 106;
            local_6Ci = func_00667605((P_00A9D7E0 *)(int)local_8i, (int)&local_40p, (int *)(int)&local_84h);
            if (local_6Ci > 0) {
                local_70e->f04 = 128;
                local_70e->f05 = 64;
                local_70e->f06 = 32;
                func_00669EEE(local_70e);
            }
        }
        if (local_34n->f02 < 6) {
            local_34n->f04 += local_34n->f0C >> 2;
            local_34n->f06 += (local_34n->f0E >> 2) + local_34n->f1A;
            local_34n->f08 += local_34n->f10 >> 2;
            local_34n->f1A -= 5;
        }
        if (local_34n->f02 >= 6) {
            local_34n->f04 += local_34n->f0C;
            local_34n->f06 += local_34n->f0E - 10;
            local_34n->f08 += local_34n->f10;
        }
        local_34n->f02++;
        if (local_34n->f02 == 20) {
            local_34n->f00 = 0xffff;
        }
    }
}
