#include "game.h"

/* @draft 0x005B3DB0 ff7 func_005B3DB0 */
void func_005B3DB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD1B3C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008F24F8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/MBARIA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD1B3C, local_18e);
    }
}

/* @draft 0x005B3E40 ff7 func_005B3E40 */
void func_005B3E40(int arg0, int arg1)
{
    func_005B3DB0();
    func_005B3E5A(arg0, arg1);
}

/* @draft 0x005B3E5A ff7 func_005B3E5A */
void func_005B3E5A(int arg0, int arg1)
{
    D_00BD1B34 = 0x2000;
    D_00BD1B38 = 0;
    func_005BFCAE(arg0, arg1, 0, (int)func_005B3E98);
    func_005BFF63(32, 64, 67);
}

/* @draft 0x005B3E98 ff7 func_005B3E98 */
void func_005B3E98(int arg0)
{
    S_005B3E98_m4 *local_4i;

    local_4i = (S_005B3E98_m4 *)(func_005BEBC0((int)func_005B3F87) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f04 -= func_00661FF8(D_00BD2828[arg0].f160) * D_00BD2828[arg0].f12 >> 12;
    local_4i->f08 -= func_00661FBD(D_00BD2828[arg0].f160) * D_00BD2828[arg0].f12 >> 12;
    *(Block8 *)((char *)local_4i + 12) = *(Block8 *)((char *)D_00BD2828 + arg0 * 6892 + 350);
    local_4i->f14 = arg0;
}

/* @draft 0x005B3F87 ff7 func_005B3F87 */
void func_005B3F87(void)
{
    int local_8a;
    S_005B3F87_m4 *local_4i;

    local_4i = (S_005B3F87_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = func_005BEBC0((int)func_005B40CC) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
            *(Block8 *)((char *)local_8a + 12) = *(Block8 *)((char *)local_4i + 12);
        }
        if (local_4i->f02 == 4) {
            local_8a = func_005BEBC0((int)func_005B40CC) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
            *(Block8 *)((char *)local_8a + 12) = *(Block8 *)((char *)local_4i + 12);
        }
        if (local_4i->f02 == 8) {
            local_8a = func_005BEBC0((int)func_005B40CC) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
            *(Block8 *)((char *)local_8a + 12) = *(Block8 *)((char *)local_4i + 12);
        }
        if (local_4i->f02 == 16) {
            func_005C00C8(local_4i->f14);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005B40CC ff7 func_005B40CC */
void func_005B40CC(void)
{
    int local_38j[4];
    int local_28i[2];
    int local_20g[2];
    int local_18e;
    S_005B40CC_m14 *local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_14b = (S_005B40CC_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F2510 = func_00688905(0, D_00BD1B3C);
    local_8h = (local_14b->f02 * 0x3bff / 16 + 0x400) * D_00BD1B34 >> 12;
    local_Ci = local_8h;
    local_10 = local_Ci;
    if (local_14b->f02 < 8) {
        local_18e = 0;
    } else {
        local_18e = (local_14b->f02 - 8 << 12) / 8;
    }
    local_18e += (0x1000 - local_18e) * D_00BD1B38 >> 12;
    func_00662598((P_009E5084 *)((int)local_14b + 12), (S_005D2B8F_C *)(int)local_38j);
    *(int *)((char *)local_28i + 2) = local_14b->f04;
    *(int *)((char *)local_28i + 6) = local_14b->f06;
    *(int *)((char *)local_20g + 2) = local_14b->f08;
    func_00662E50((S_005D2B8F_C *)(int)local_38j, (P_00A97BB4 *)(int)&local_10);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_38j, (S_00660E0B_8 *)(int)local_38j);
    func_00663133((S_00663133_8 *)(int)local_38j);
    func_006631C7((S_00660E0B_8 *)(int)local_38j);
    func_00662E1F(0, 0, 0);
    D_008F251A = local_18e;
    D_00BD1B30 = func_005D1B14((S_005D1B14_8 *)&D_008F2510, D_00BD27D8 + 112, 12, D_00BD1B30);
    if (!D_00DB2454) {
        local_14b->f02++;
        if (local_14b->f02 >= 16) {
            local_14b->f00 = 0xffff;
        }
    }
}
