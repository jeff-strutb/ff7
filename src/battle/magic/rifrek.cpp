#include "game.h"

/* @draft 0x005B38E0 ff7 func_005B38E0 */
void func_005B38E0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD1B2C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008F24B0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/RIFREK", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD1B2C, local_18e);
    }
}

/* @draft 0x005B3970 ff7 func_005B3970 */
void func_005B3970(int arg0, int arg1)
{
    func_005B38E0();
    func_005B398A(arg0, arg1);
}

/* @draft 0x005B398A ff7 func_005B398A */
void func_005B398A(int arg0, int arg1)
{
    D_00BD1B20 = 0x2000;
    D_00BD1B24 = 0;
    func_005BFCAE(arg0, arg1, 0, (int)func_005B39C8);
    func_005BFF63(32, 64, 72);
}

/* @draft 0x005B39C8 ff7 func_005B39C8 */
void func_005B39C8(int arg0)
{
    S_005B39C8_m8 *local_8a;
    S_005B39C8_m4 *local_4i;

    local_8a = (S_005B39C8_m8 *)(func_005BEBC0((int)func_005B3A9F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = (S_005B39C8_m4 *)(arg0 * 0x1aec + (int)&D_00BD2828[0].f00);
    func_005D2D70(arg0, local_4i->f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_8a->f04 -= func_00661FF8(local_4i->f160) * local_4i->f12 >> 12;
    local_8a->f08 -= func_00661FBD(local_4i->f160) * local_4i->f12 >> 12;
    *(Block8 *)((char *)local_8a + 12) = *(Block8 *)((char *)local_4i + 350);
    local_8a->f18 = arg0;
}

/* @draft 0x005B3A9F ff7 func_005B3A9F */
void func_005B3A9F(void)
{
    S_005B3A9F_mC *local_Cb;
    int unused_8g;
    S_005B3A9F_m4 *local_4i;

    local_4i = (S_005B3A9F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_Cb = (S_005B3A9F_mC *)(func_005BEBC0((int)func_005B3C1A) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            *(Block8 *)((char *)local_Cb + 12) = *(Block8 *)((char *)local_4i + 12);
            local_Cb->f14 = 512;
            local_Cb->f16 = 352;
        }
        if (local_4i->f02 == 8) {
            local_Cb = (S_005B3A9F_mC *)(func_005BEBC0((int)func_005B3C1A) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            *(Block8 *)((char *)local_Cb + 12) = *(Block8 *)((char *)local_4i + 12);
            local_Cb->f14 = 512;
            local_Cb->f16 = 384;
        }
        if (local_4i->f02 == 16) {
            local_Cb = (S_005B3A9F_mC *)(func_005BEBC0((int)func_005B3C1A) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
            *(Block8 *)((char *)local_Cb + 12) = *(Block8 *)((char *)local_4i + 12);
            local_Cb->f14 = 512;
            local_Cb->f16 = 416;
        }
        if (local_4i->f02 == 24) {
            func_005C00C8(local_4i->f18);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005B3C1A ff7 func_005B3C1A */
void func_005B3C1A(void)
{
    int local_3Cn[4];
    int local_2Cl[2];
    int local_24f[2];
    int local_1Cg;
    S_005B3C1A_m18 *local_18e;
    int unused_14m;
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_18e = (S_005B3C1A_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F24C8 = func_00688905(0, D_00BD1B2C);
    local_8h = local_18e->f14 * D_00BD1B20 >> 12;
    local_Ci = local_8h;
    local_10a = local_Ci;
    if (local_18e->f02 < 8) {
        local_1Cg = 0;
    } else {
        local_1Cg = (local_18e->f02 - 8 << 12) / 8;
    }
    local_1Cg += (0x1000 - local_1Cg) * D_00BD1B24 >> 12;
    func_00662598((P_009E5084 *)((int)local_18e + 12), (S_005D2B8F_C *)(int)local_3Cn);
    *(int *)((char *)local_2Cl + 2) = local_18e->f04;
    *(int *)((char *)local_2Cl + 6) = local_18e->f06;
    *(int *)((char *)local_24f + 2) = local_18e->f08;
    func_00662E50((S_005D2B8F_C *)(int)local_3Cn, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Cn, (S_00660E0B_8 *)(int)local_3Cn);
    func_00663133((S_00663133_8 *)(int)local_3Cn);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cn);
    func_00662E1F(0, 0, 0);
    D_008F24D2 = local_1Cg;
    D_00BD1B28 = func_005D1B14((S_005D1B14_8 *)&D_008F24C8, D_00BD27D8 + 112, 12, D_00BD1B28);
    if (!D_00DB2454) {
        local_18e->f02++;
        if (local_18e->f02 >= 16) {
            local_18e->f00 = 0xffff;
        } else {
            local_18e->f14 += local_18e->f16;
        }
    }
}
