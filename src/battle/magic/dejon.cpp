#include "game.h"

/* @draft 0x005AC310 ff7 func_005AC310 */
void func_005AC310(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BCB478) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_008E90C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/DEJON", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BCB478, local_18e);
    }
}

/* @draft 0x005AC3A0 ff7 func_005AC3A0 */
void func_005AC3A0(int arg0, int arg1)
{
    func_005AC310();
    func_005AC3BA(arg0, arg1);
}

/* @draft 0x005AC3BA ff7 func_005AC3BA */
void func_005AC3BA(int arg0, int arg1)
{
    S_005AC3BA_m18 *local_18;
    P_00824EA0 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    D_00BCB0AC = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)&D_00BCB470);
    local_14g = func_00688945(1, D_00BCB478);
    local_18 = local_14g->f0C->f14->f8C->f18;
    local_4i = local_18->f04;
    local_18++;
    for (local_Cg = 0; local_Cg < 14; local_Cg++) {
        local_8g = local_18->f00;
        *(int *)&local_18 += 4;
        D_00BCB0B0[local_Cg].f00 = 0;
        D_00BCB0B0[local_Cg].f04 = local_4i;
        for (local_10e = 0; local_10e < 14; local_10e++) {
            *(int *)((char *)D_00BCB0B0 + local_10e * 64 + ((local_10e + local_Cg) % 14) * 4 + 8) = local_8g;
        }
    }
    func_005BEBC0((int)func_005AC4B7);
    func_005BFF63(32, 64, 79);
}

/* @draft 0x005AC4B7 ff7 func_005AC4B7 */
void func_005AC4B7(void)
{
    S_005AC4B7_mC *local_Cb;
    int local_8;
    S_005AC4B7_m4 *local_4i;

    local_4i = (S_005AC4B7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_Cb = (S_005AC4B7_mC *)(func_005BEBC0((int)func_005AC7CE) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&D_00BCB470;
        }
        if (local_4i->f02 >= 0 && local_4i->f02 < 30) {
            for (local_8 = 0; local_8 < 3; local_8++) {
                local_Cb = (S_005AC4B7_mC *)(func_005BEBC0((int)func_005AC9C0) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cb->f04 = D_00BCB470 + rand() % 0x2710 + (-0x1388);
                local_Cb->f06 = -rand() % 0x1388;
                local_Cb->f08 = D_00BCB474 + rand() % 0x2710 + (-0x1388);
                local_Cb->f0C = (D_00BCB470 - local_Cb->f04) / 27;
                local_Cb->f0E = -local_Cb->f06 / 27;
                local_Cb->f10 = (D_00BCB474 - local_Cb->f08) / 27;
                local_Cb->f14 = rand() % 0xd00 + 0x500;
            }
        }
        if (local_4i->f02 == 2) {
            local_Cb = (S_005AC4B7_mC *)(func_005BEBC0((int)func_005ACB40) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)&D_00BCB470;
            local_Cb->f06 = 0;
        }
        if (local_4i->f02 == 20) {
            for (local_8 = 0; local_8 < 10; local_8++) {
                if (D_00BCB0AC & 1 << local_8 && D_00BEE73C & 1 << local_8) {
                    local_Cb = (S_005AC4B7_mC *)(func_005BEBC0((int)func_005ACCE7) * 32 + (int)&D_00BECDC8[0].f00);
                    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)D_00BD2828 + local_8 * 6892 + 358);
                    local_Cb->f14 = D_00BD2828[local_8].f06;
                    local_Cb->f16 = local_8;
                    local_Cb->f0C = (D_00BCB470 - local_Cb->f04) / 30;
                    local_Cb->f0E = (D_00BCB472 - local_Cb->f06) / 30;
                    local_Cb->f10 = (D_00BCB474 - local_Cb->f08) / 30;
                }
            }
        }
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005AC7CE ff7 func_005AC7CE */
void func_005AC7CE(void)
{
    int local_2Cl[8];
    S_005AC7CE_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_005AC7CE_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E9118 = func_00688985(0, D_00BCB478);
    D_008E911C = func_00688945(0, D_00BCB478);
    D_008E9128 = func_00688985(1, D_00BCB478);
    D_008E912C = func_00688945(1, D_00BCB478);
    local_8e = local_Cd->f02;
    if (local_8e < 20) {
        local_4i = local_8e * 0x2500 / 20;
    } else {
        local_8e -= 20;
        if (local_8e < 40) {
            local_4i = 0x2500;
        } else {
            local_8e -= 40;
            if (local_8e < 10) {
                local_4i = local_8e * -0x2500 / 10 + 0x2500;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    D_008E9146 = local_4i;
    D_008E9138 = D_008E9146;
    D_008E9142 = -local_4i;
    D_008E914A = local_Cd->f04;
    D_008E914E = 0;
    D_008E9152 = local_Cd->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_008E9138, (S_00660E0B_8 *)(int)local_2Cl);
    func_00663133((S_00663133_8 *)(int)local_2Cl);
    func_006631C7((S_00660E0B_8 *)(int)local_2Cl);
    D_00BCB0A8 = func_005D1F6B((S_005D1F6B_8 *)&D_008E9128, D_00BD27D8 + 112, 12, D_00BCB0A8);
    D_00BCB0A8 = func_005D1F6B((S_005D1F6B_8 *)&D_008E9118, D_00BD27D8 + 112, 12, D_00BCB0A8);
    func_0067334D(0, 16, (S_00428FFC_mC *)(local_Cd->f02 % 14 * 64 + (int)&D_00BCB0B0[0].f00), 0, (S_00428FFC_mC *)D_008E912C);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x005AC9C0 ff7 func_005AC9C0 */
void func_005AC9C0(void)
{
    S_005AC9C0_m10 *local_10i;
    s16 local_Cd[2];
    s16 local_8e;
    int local_4i;

    local_10i = (S_005AC9C0_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E9178 = func_00688945(3, D_00BCB478);
    local_4i = local_10i->f02;
    if (local_4i < 2) {
        D_008E9172 = local_4i * 128 / 2;
        D_008E9171 = D_008E9172;
        D_008E9170 = D_008E9171;
    } else {
        local_4i -= 2;
        if (local_4i < 25) {
            D_008E9172 = 128;
            D_008E9171 = D_008E9172;
            D_008E9170 = D_008E9171;
        } else {
            local_10i->f00 = 0xffff;
            return;
        }
    }
    local_Cd[0] = local_10i->f04;
    local_Cd[1] = local_10i->f06 - (func_00661FF8(local_10i->f02 * 0x800 / 27) * 1000 >> 12);
    local_8e = local_10i->f08;
    func_005D2AB4((P_009E5084 *)(int)local_Cd, local_10i->f14, 0);
    func_005D2532((S_005D2532_8 *)D_008E9168, D_00BD27D8 + 112, 12, 0);
    if (!D_00DB2454) {
        local_10i->f02++;
        local_10i->f04 += local_10i->f0C;
        local_10i->f06 += local_10i->f0E;
        local_10i->f08 += local_10i->f10;
    }
}

/* @draft 0x005ACB40 ff7 func_005ACB40 */
void func_005ACB40(void)
{
    int local_48g[4];
    int local_38f[2];
    int local_30e[2];
    S_005ACB40_m28 *local_28p;
    int local_24o[8];
    int local_4i;

    local_28p = (S_005ACB40_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E9190 = func_00688905(2, D_00BCB478);
    local_4i = local_28p->f02;
    if (local_4i < 20) {
        D_008E9188 = local_4i * 0x3000 / 20;
        D_008E9180 = D_008E9188;
        D_008E919A = 128;
    } else {
        local_4i -= 20;
        if (local_4i < 30) {
            D_008E9188 = 0x3000;
            D_008E9180 = D_008E9188;
            D_008E919A = 128;
        } else {
            local_4i -= 30;
            if (local_4i < 10) {
                D_008E9188 = 0x3000;
                D_008E9180 = D_008E9188;
                D_008E919A = local_4i * -128 / 10 + 128;
            } else {
                local_28p->f00 = 0xffff;
                return;
            }
        }
    }
    D_00BCB482 = local_28p->f02 * 32;
    func_00662598((P_009E5084 *)D_00BCB480, (S_005D2B8F_C *)(int)local_48g);
    func_00662E50((S_005D2B8F_C *)(int)local_48g, (P_00A97BB4 *)&D_008E9180);
    *(int *)((char *)local_38f + 2) = local_28p->f04;
    *(int *)((char *)local_38f + 6) = 0;
    *(int *)((char *)local_30e + 2) = local_28p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48g, (S_00660E0B_8 *)(int)local_24o);
    func_00663133((S_00663133_8 *)(int)local_24o);
    func_006631C7((S_00660E0B_8 *)(int)local_24o);
    D_00BCB0A8 = func_005D1B14((S_005D1B14_8 *)&D_008E9190, D_00BD27D8 + 112, 12, D_00BCB0A8);
    if (!D_00DB2454) {
        local_28p->f02++;
    }
}

/* @draft 0x005ACCE7 ff7 func_005ACCE7 */
void func_005ACCE7(void)
{
    S_005ACCE7_m8 *local_8a;
    int local_4i;

    local_8a = (S_005ACCE7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_4i = local_8a->f02;
    if (local_4i < 30) {
        D_00BD2828[local_8a->f16].f06 = local_8a->f14 + (0 - local_8a->f14) * local_4i / 30;
    } else {
        *(Block8 *)((char *)D_00BD2828 + local_8a->f16 * 6892 + 358) = *(Block8 *)((char *)local_8a + 4);
        D_00BD2828[local_8a->f16].f06 = local_8a->f14;
        func_0042E189(local_8a->f16);
        local_8a->f00 = 0xffff;
        return;
    }
    D_00BD2828[local_8a->f16].f166 += local_8a->f0C;
    D_00BD2828[local_8a->f16].f168 += local_8a->f0E;
    D_00BD2828[local_8a->f16].f16A += local_8a->f10;
    local_8a->f02++;
}
