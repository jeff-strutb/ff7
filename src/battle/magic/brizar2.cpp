#include "game.h"

/* @draft 0x005B5D80 ff7 func_005B5D80 */
void func_005B5D80(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD2434) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008F3900;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/BRIZAR2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD2434, local_18e);
    }
}

/* @draft 0x005B5E10 ff7 func_005B5E10 */
void func_005B5E10(int arg0, int arg1)
{
    func_005B5D80();
    func_005BFCAE(arg0, arg1, 0, (int)func_005B5E4E);
    func_005BFF63(32, func_005C00A2(D_00BEE7A8), 29);
}

/* @draft 0x005B5E4E ff7 func_005B5E4E */
void func_005B5E4E(int arg0)
{
    S_005B5E4E_m4 *local_4i;

    local_4i = (S_005B5E4E_m4 *)(func_005BEBC0((int)func_005B5EA0) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 16));
}

/* @draft 0x005B5EA0 ff7 func_005B5EA0 */
void func_005B5EA0(void)
{
    S_005B5EA0_m8 *local_8a;
    S_005B5EA0_m4 *local_4i;

    local_4i = (S_005B5EA0_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = (S_005B5EA0_m8 *)(func_005BEBC0((int)func_005B610E) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            local_8a->f0C = 0;
            local_8a->f0A = 0;
            local_8a->f08 = 0;
            local_8a = (S_005B5EA0_m8 *)(func_005BEBC0((int)func_005B610E) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            local_8a->f0A = 512;
            local_8a->f08 = 512;
            local_8a->f0C = 0xfe00;
            local_8a = (S_005B5EA0_m8 *)(func_005BEBC0((int)func_005B610E) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            local_8a->f0A = 0xfe00;
            local_8a->f08 = 0xfe00;
            local_8a->f0C = 512;
        }
        if (local_4i->f02 == 15) {
            local_8a = (S_005B5EA0_m8 *)(func_005BEBC0((int)func_005B62CB) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = 4;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            local_8a->f0C = 0;
            local_8a->f0A = 0;
            local_8a->f08 = 0;
        }
        if (local_4i->f02 == 17) {
            local_8a = (S_005B5EA0_m8 *)(func_005BEBC0((int)func_005B62CB) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = 2;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            local_8a->f0A = 512;
            local_8a->f08 = 512;
            local_8a->f0C = 0xfe00;
        }
        if (local_4i->f02 == 19) {
            local_8a = (S_005B5EA0_m8 *)(func_005BEBC0((int)func_005B62CB) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f00 = 0;
            *(Block8 *)((char *)local_8a + 16) = *(Block8 *)((char *)local_4i + 16);
            local_8a->f0A = 0xfe00;
            local_8a->f08 = 0xfe00;
            local_8a->f0C = 512;
        }
        if (local_4i->f02 == 25) {
            func_005C00C8(local_4i->f04);
        }
        if (local_4i->f02 == 25) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005B610E ff7 func_005B610E */
void func_005B610E(void)
{
    S_00663133_8 *local_10i;
    S_005B610E_mC *local_Cd;
    int local_8e;
    P_00A21A58 *local_4i;

    local_Cd = (S_005B610E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3918 = func_00688905(0, D_00BD2434);
    local_4i = func_00660AC0(0);
    local_10i = (S_00663133_8 *)((int)local_4i + 16);
    local_4i->f08 = local_Cd->f02 * -0xc00 / 15 + 0xc00;
    local_4i->f04 = local_4i->f08;
    local_4i->f00 = local_4i->f04;
    local_8e = local_Cd->f02;
    if (local_8e < 5) {
        D_008F3922 = local_8e * 128 / 5;
    } else {
        local_8e -= 5;
        if (local_8e < 10) {
            D_008F3922 = 128;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_Cd + 8), (S_005D2B8F_C *)local_10i);
    func_00662E50((S_005D2B8F_C *)local_10i, (P_00A97BB4 *)local_4i);
    local_10i->f12 = local_Cd->f10;
    local_10i->f16 = local_Cd->f12;
    local_10i->f1A = local_Cd->f14;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00BD2430 = func_005D1B14((S_005D1B14_8 *)&D_008F3918, D_00BD27D8 + 112, 12, D_00BD2430);
    if (!D_00DB2454) {
        local_Cd->f02++;
        local_Cd->f08 += 256;
        local_Cd->f0A += 128;
        local_Cd->f0C += 64;
    }
}

/* @draft 0x005B62CB ff7 func_005B62CB */
void func_005B62CB(void)
{
    S_00663133_8 *local_10i;
    S_005B62CB_mC *local_Cd;
    int local_8e;
    P_00A21A58 *local_4i;

    local_Cd = (S_005B62CB_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3928 = func_00688905(0, D_00BD2434);
    local_4i = func_00660AC0(0);
    local_10i = (S_00663133_8 *)((int)local_4i + 16);
    local_8e = local_Cd->f02;
    if (local_8e < 5) {
        D_008F3932 = 128;
        local_4i->f08 = local_8e * 0x800 / 5;
        local_4i->f04 = local_4i->f08;
        local_4i->f00 = local_4i->f04;
    } else {
        local_8e -= 5;
        if (local_8e < local_Cd->f00 + 5) {
            D_008F3932 = 128;
            local_4i->f08 = 0x800;
            local_4i->f04 = 0x800;
            local_4i->f00 = 0x800;
        } else {
            local_8e -= local_Cd->f00 + 5;
            if (local_8e < 5) {
                D_008F3932 = local_8e * -128 / 5 + 128;
                local_4i->f08 = 0x800;
                local_4i->f04 = 0x800;
                local_4i->f00 = 0x800;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    func_00662598((P_009E5084 *)((int)local_Cd + 8), (S_005D2B8F_C *)local_10i);
    func_00662E50((S_005D2B8F_C *)local_10i, (P_00A97BB4 *)local_4i);
    local_10i->f12 = local_Cd->f10;
    local_10i->f16 = local_Cd->f12;
    local_10i->f1A = local_Cd->f14;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00BD2430 = func_005D1B14((S_005D1B14_8 *)&D_008F3928, D_00BD27D8 + 112, 12, D_00BD2430);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}
