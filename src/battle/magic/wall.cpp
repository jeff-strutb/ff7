#include "game.h"

/* @draft 0x00457380 ff7 func_00457380 */
void func_00457380(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A2A150) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007D9200;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/WALL", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A2A150, local_18e);
    }
}

/* @draft 0x00457410 ff7 func_00457410 */
void func_00457410(int arg0, int arg1)
{
    func_00457380();
    func_0045742A(arg0, arg1);
}

/* @draft 0x0045742A ff7 func_0045742A */
void func_0045742A(int arg0, int arg1)
{
    D_00A2A144 = 0x1800;
    D_00A2A14C = 0x800;
    func_005BFCAE(arg0, arg1, 0, (int)func_00457468);
    func_005BFF63(32, 64, 68);
}

/* @draft 0x00457468 ff7 func_00457468 */
void func_00457468(int arg0)
{
    S_00457468_m8 *local_8a;
    S_00457468_m4 *local_4i;

    local_8a = (S_00457468_m8 *)(func_005BEBC0((int)func_0045753F) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = (S_00457468_m4 *)(arg0 * 0x1aec + (int)&D_00BD2828[0].f00);
    func_005D2D70(arg0, local_4i->f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_8a->f04 -= func_00661FF8(local_4i->f160) * local_4i->f12 >> 12;
    local_8a->f08 -= func_00661FBD(local_4i->f160) * local_4i->f12 >> 12;
    *(Block8 *)((char *)local_8a + 12) = *(Block8 *)((char *)local_4i + 350);
    local_8a->f14 = arg0;
}

/* @draft 0x0045753F ff7 func_0045753F */
void func_0045753F(void)
{
    int local_8a;
    S_0045753F_m4 *local_4i;

    local_4i = (S_0045753F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = func_005BEBC0((int)func_00457684) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 12) = *(Block8 *)((char *)local_4i + 12);
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 4) {
            local_8a = func_005BEBC0((int)func_00457860) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 12) = *(Block8 *)((char *)local_4i + 12);
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 8) {
            local_8a = func_005BEBC0((int)func_00457860) * 32 + (int)&D_00BECDC8[0].f00;
            *(Block8 *)((char *)local_8a + 12) = *(Block8 *)((char *)local_4i + 12);
            *(Block8 *)((char *)local_8a + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 16) {
            func_005C00C8(local_4i->f14);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x00457684 ff7 func_00457684 */
void func_00457684(void)
{
    int local_40k;
    int local_3Ck[4];
    int local_2Ci[2];
    int local_24g[2];
    int local_1Ch;
    S_00457684_m18 *local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_18b = (S_00457684_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D9218 = func_00688905(0, D_00A2A150);
    if (local_18b->f02 < 16) {
        local_1Ch = local_18b->f02 * -0x2000 / 16 + 0x3000;
    } else {
        local_1Ch = 0x1000;
    }
    local_8h = local_1Ch * D_00A2A144 >> 12;
    local_Cj = local_8h;
    local_10a = local_Cj;
    local_14p = local_18b->f02;
    if (local_14p < 8) {
        local_40k = 0x1000 - (local_14p << 12) / 8;
    } else {
        local_14p -= 8;
        if (local_14p < 16) {
            local_40k = 0;
        } else {
            local_14p -= 16;
            if (local_14p < 8) {
                local_40k = (local_14p << 12) / 8;
            }
        }
    }
    local_40k += (0x1000 - local_40k) * D_00A2A14C >> 12;
    func_00662598((P_009E5084 *)((int)local_18b + 12), (S_005D2B8F_C *)(int)local_3Ck);
    *(int *)((char *)local_2Ci + 2) = local_18b->f04;
    *(int *)((char *)local_2Ci + 6) = local_18b->f06;
    *(int *)((char *)local_24g + 2) = local_18b->f08;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ck, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ck, (S_00660E0B_8 *)(int)local_3Ck);
    func_00663133((S_00663133_8 *)(int)local_3Ck);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ck);
    func_00662E1F(0, 0, 0);
    D_007D9222 = local_40k;
    D_00A2A148 = func_005D1B14((S_005D1B14_8 *)&D_007D9218, D_00BD27D8 + 112, 12, D_00A2A148);
    if (!D_00DB2454) {
        local_18b->f02++;
        if (local_18b->f02 >= 32) {
            local_18b->f00 = 0xffff;
        }
    }
}

/* @draft 0x00457860 ff7 func_00457860 */
void func_00457860(void)
{
    int local_3Cn;
    int local_38h[4];
    int local_28f[2];
    int local_20d[2];
    S_00457860_m18 *local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_18e = (S_00457860_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = (local_18e->f02 * -0x2000 / 16 + 0x3000) * D_00A2A144 >> 12;
    local_Ci = local_8h;
    local_10a = local_Ci;
    local_14c = local_18e->f02;
    if (local_14c < 8) {
        local_3Cn = 0x1000 - (local_14c << 12) / 8;
    } else {
        local_14c -= 8;
        if (local_14c < 8) {
            local_3Cn = (local_14c << 12) / 8;
        }
    }
    local_3Cn += (0x1000 - local_3Cn) * D_00A2A14C >> 12;
    func_00662598((P_009E5084 *)((int)local_18e + 12), (S_005D2B8F_C *)(int)local_38h);
    *(int *)((char *)local_28f + 2) = local_18e->f04;
    *(int *)((char *)local_28f + 6) = local_18e->f06;
    *(int *)((char *)local_20d + 2) = local_18e->f08;
    func_00662E50((S_005D2B8F_C *)(int)local_38h, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_38h, (S_00660E0B_8 *)(int)local_38h);
    func_00663133((S_00663133_8 *)(int)local_38h);
    func_006631C7((S_00660E0B_8 *)(int)local_38h);
    func_00662E1F(0, 0, 0);
    D_007D9232 = local_3Cn;
    D_00A2A148 = func_005D1B14((S_005D1B14_8 *)D_007D9228, D_00BD27D8 + 112, 12, D_00A2A148);
    if (!D_00DB2454) {
        local_18e->f02++;
        if (local_18e->f02 >= 16) {
            local_18e->f00 = 0xffff;
        }
    }
}
