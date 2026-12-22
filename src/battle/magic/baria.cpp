#include "game.h"

/* @draft 0x005B4260 ff7 func_005B4260 */
void func_005B4260(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD1B48) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008F2540;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/BARIA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD1B48, local_18e);
    }
}

/* @draft 0x005B42F0 ff7 func_005B42F0 */
void func_005B42F0(int arg0, int arg1)
{
    func_005B4260();
    func_005B430A(arg0, arg1);
}

/* @draft 0x005B430A ff7 func_005B430A */
void func_005B430A(int arg0, int arg1)
{
    D_00BD1B44 = 0x3000;
    func_005BFCAE(arg0, arg1, 4, (int)func_005B4349);
    func_005BFF63(32, func_005C00A2(arg0), 94);
}

/* @draft 0x005B4349 ff7 func_005B4349 */
void func_005B4349(int arg0)
{
    S_005B4349_m4 *local_4i;

    local_4i = (S_005B4349_m4 *)(func_005BEBC0((int)func_005B4438) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
    local_4i->f08 -= func_00661FF8(D_00BD2828[arg0].f160) * D_00BD2828[arg0].f12 >> 12;
    local_4i->f0C -= func_00661FBD(D_00BD2828[arg0].f160) * D_00BD2828[arg0].f12 >> 12;
    *(Block8 *)((char *)local_4i + 16) = *(Block8 *)((char *)D_00BD2828 + arg0 * 6892 + 350);
    local_4i->f04 = arg0;
}

/* @draft 0x005B4438 ff7 func_005B4438 */
void func_005B4438(void)
{
    S_005B4438_m8 *local_8a;
    S_005B4438_m4 *local_4i;

    local_4i = (S_005B4438_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = (S_005B4438_m8 *)(func_005BEBC0((int)func_005B47AA) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = local_4i->f02;
            local_8a->f18 = 0;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        }
        if (local_4i->f02 == 2) {
            local_8a = (S_005B4438_m8 *)(func_005BEBC0((int)func_005B47AA) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = local_4i->f02;
            local_8a->f18 = 1;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        }
        if (local_4i->f02 == 4) {
            local_8a = (S_005B4438_m8 *)(func_005BEBC0((int)func_005B47AA) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = local_4i->f02;
            local_8a->f18 = 3;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        }
        if (local_4i->f02 == 6) {
            local_8a = (S_005B4438_m8 *)(func_005BEBC0((int)func_005B47AA) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = local_4i->f02;
            local_8a->f18 = 2;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        }
        if (local_4i->f02 == 1) {
            local_8a = (S_005B4438_m8 *)(func_005BEBC0((int)func_005B49E6) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = local_4i->f02;
            local_8a->f18 = 0;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        }
        if (local_4i->f02 == 3) {
            local_8a = (S_005B4438_m8 *)(func_005BEBC0((int)func_005B49E6) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = local_4i->f02;
            local_8a->f18 = 1;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        }
        if (local_4i->f02 == 5) {
            local_8a = (S_005B4438_m8 *)(func_005BEBC0((int)func_005B49E6) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = local_4i->f02;
            local_8a->f18 = 3;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        }
        if (local_4i->f02 == 7) {
            local_8a = (S_005B4438_m8 *)(func_005BEBC0((int)func_005B49E6) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = local_4i->f02;
            local_8a->f18 = 2;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            *(Block8 *)((char *)local_8a + 8) = *(Block8 *)((char *)local_4i + 8);
        }
        if (local_4i->f02 == 17) {
            func_005C00C8(local_4i->f04);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005B47AA ff7 func_005B47AA */
void func_005B47AA(void)
{
    int local_18;
    int local_14g;
    S_00663133_8 *local_10e;
    S_005B47AA_mC *local_Cg;
    int local_8g;
    P_00A97BB4 *local_4i;

    local_Cg = (S_005B47AA_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10e = (S_00663133_8 *)func_00660AC0(0);
    local_4i = (P_00A97BB4 *)((int)local_10e + 30);
    local_8g = local_Cg->f02 + local_Cg->f00 + (-17);
    if (local_8g < 0) {
        local_4i->f08 = D_00BD1B44 * 0xc00 >> 12;
        local_4i->f04 = local_4i->f08;
        local_4i->f00 = local_4i->f04;
        local_18 = 0;
        local_14g = local_Cg->f18;
        D_008F2598 = func_00688905(0, D_00BD1B48);
    } else {
        if (local_8g >= 8) {
            local_Cg->f00 = 0xffff;
            return;
        }
        local_14g = local_Cg->f18 | 8;
        local_4i->f08 = (local_8g * 0xc00 / 8 + 0xc00) * D_00BD1B44 >> 12;
        local_4i->f04 = local_4i->f08;
        local_4i->f00 = local_4i->f04;
        local_18 = (local_8g << 12) / 8;
        D_008F2598 = func_00688905(2, D_00BD1B48);
    }
    func_00662E1F(0, 0, 0);
    func_00662598((P_009E5084 *)((int)local_Cg + 16), (S_005D2B8F_C *)local_10e);
    func_00662E50((S_005D2B8F_C *)local_10e, local_4i);
    func_006616C7((S_005D2B8F_C *)local_10e, (P_009E5084 *)D_008F2590, (S_006616C7_10 *)((int)local_10e + 18));
    local_10e->f12 += local_Cg->f08;
    local_10e->f16 += local_Cg->f0A;
    local_10e->f1A += local_Cg->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10e, (S_00660E0B_8 *)local_10e);
    func_00663133(local_10e);
    func_006631C7((S_00660E0B_8 *)local_10e);
    D_008F259C = local_14g | 0x80;
    D_008F25A2 = local_18;
    D_00BD1B40 = func_005D1B14((S_005D1B14_8 *)&D_008F2598, D_00BD27D8 + 112, 12, D_00BD1B40);
    if (!D_00DB2454) {
        local_Cg->f02++;
    }
}

/* @draft 0x005B49E6 ff7 func_005B49E6 */
void func_005B49E6(void)
{
    int local_20k;
    int local_1Cl;
    S_005D2B8F_C *local_18g;
    S_00663133_8 *local_14e;
    P_00A97BB4 *local_10c;
    S_005B49E6_mC *local_Ch;
    int local_8g;
    P_00A97BB4 *local_4i;

    local_Ch = (S_005B49E6_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14e = (S_00663133_8 *)func_00660AC0(0);
    local_18g = (S_005D2B8F_C *)((int)local_14e + 30);
    local_4i = (P_00A97BB4 *)((int)local_18g + 30);
    local_10c = (P_00A97BB4 *)((int)local_4i + 16);
    local_8g = local_Ch->f02 + local_Ch->f00 + (-17);
    if (local_8g < 0) {
        if (local_Ch->f02 < 6) {
            local_4i->f08 = local_Ch->f02 * 0xc00 / 6 * D_00BD1B44 >> 12;
            local_4i->f04 = local_4i->f08;
            local_4i->f00 = local_4i->f04;
        } else {
            local_4i->f08 = D_00BD1B44 * 0xc00 >> 12;
            local_4i->f04 = local_4i->f08;
            local_4i->f00 = local_4i->f04;
        }
        local_10c->f08 = D_00BD1B44 * 0xc00 >> 12;
        local_10c->f04 = local_10c->f08;
        local_10c->f00 = local_10c->f04;
        local_1Cl = local_Ch->f18;
        local_20k = 0;
        D_008F25B0 = func_00688905(1, D_00BD1B48);
    } else {
        if (local_8g >= 8) {
            local_Ch->f00 = 0xffff;
            return;
        }
        local_1Cl = local_Ch->f18 | 8;
        local_10c->f08 = (local_8g * 0xc00 / 8 + 0xc00) * D_00BD1B44 >> 12;
        local_10c->f04 = local_10c->f08;
        local_10c->f00 = local_10c->f04;
        local_4i->f08 = local_10c->f00;
        local_4i->f04 = local_4i->f08;
        local_4i->f00 = local_4i->f04;
        local_20k = (local_8g << 12) / 8;
        D_008F25B0 = func_00688905(3, D_00BD1B48);
    }
    func_00662E1F(0, 0, 0);
    func_00662598((P_009E5084 *)((int)local_Ch + 16), (S_005D2B8F_C *)local_14e);
    *(Block30 *)local_18g = *(Block30 *)local_14e;
    func_00662E50((S_005D2B8F_C *)local_14e, local_4i);
    func_00662E50(local_18g, local_10c);
    func_006616C7(local_18g, (P_009E5084 *)D_008F25A8, (S_006616C7_10 *)((int)local_14e + 18));
    local_14e->f12 += local_Ch->f08;
    local_14e->f16 += local_Ch->f0A;
    local_14e->f1A += local_Ch->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_14e, (S_00660E0B_8 *)local_14e);
    func_00663133(local_14e);
    func_006631C7((S_00660E0B_8 *)local_14e);
    D_008F25B4 = local_1Cl | 0x80;
    D_008F25BA = local_20k;
    D_00BD1B40 = func_005D1B14((S_005D1B14_8 *)&D_008F25B0, D_00BD27D8 + 112, 12, D_00BD1B40);
    if (!D_00DB2454) {
        local_Ch->f02++;
    }
}
