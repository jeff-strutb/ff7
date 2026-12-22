#include "game.h"

/* @draft 0x00471F40 ff7 func_00471F40 */
void func_00471F40(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A45CB0) {
        local_E4o = 7;
        local_4i = (S_00428FFC_mC *)D_007E4150;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/GLENADE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A45CB0, local_18e);
    }
}

/* @draft 0x00471FD0 ff7 func_00471FD0 */
int func_00471FD0(int arg0, int arg1)
{
    func_00471F40();
    func_00471FEC(arg0, arg1);
    return 0;
}

/* @draft 0x00471FEC ff7 func_00471FEC */
void func_00471FEC(int arg0, int arg1)
{
    S_00471FEC_m4 *local_4i;

    local_4i = (S_00471FEC_m4 *)(func_005BEBC0((int)func_0047203F) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00A45CA0 = arg0, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 -= 10;
}

/* @draft 0x0047203F ff7 func_0047203F */
void func_0047203F(void)
{
    S_0047203F_m10 *local_10i;
    int unused_Ch;
    int local_8e;
    S_0047203F_m4 *local_4i;

    local_4i = (S_0047203F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 40) {
            func_005BFAB7(1);
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 250);
        }
        if (local_4i->f02 == 41) {
            func_005BFBAC(3);
        }
        if (local_4i->f02 == 40) {
            local_10i = (S_0047203F_m10 *)(func_005BEBC0((int)func_00472CEA) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 43) {
            local_10i = (S_0047203F_m10 *)(func_005BEBC0((int)func_0047226D) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_4i + 4);
            local_10i->f0C = 0;
            local_10i->f0E = 0;
            local_10i->f10 = 0;
        }
        if (local_4i->f02 == 43) {
            local_10i = (S_0047203F_m10 *)(func_005BEBC0((int)func_004724DC) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 43) {
            local_10i = (S_0047203F_m10 *)(func_005BEBC0((int)func_00472635) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 43) {
            local_10i = (S_0047203F_m10 *)(func_005BEBC0((int)func_00472AAD) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_4i + 4);
        }
        if (local_4i->f02 == 65) {
            for (local_8e = 0; local_8e < 10; local_8e++) {
                if (D_00A45CA0 & 1 << local_8e) {
                    func_005C00C8(local_8e);
                    D_00BE3A70[local_8e].f33 = 3;
                }
            }
        }
        if (local_4i->f02 == 65) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x0047226D ff7 func_0047226D */
void func_0047226D(void)
{
    S_00663133_8 *local_10i;
    S_0047226D_mC *local_Cd;
    P_00A97BB4 *local_8e;
    int local_4i;

    local_Cd = (S_0047226D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E41E0 = func_00688905(0, D_00A45CB0);
    D_007E41F0 = func_00688905(1, D_00A45CB0);
    D_007E4200 = func_00688905(6, D_00A45CB0);
    local_10i = (S_00663133_8 *)func_00660AC0(0);
    local_8e = (P_00A97BB4 *)((int)local_10i + 30);
    local_4i = local_Cd->f02;
    if (local_4i < 10) {
        D_007E420A = 0;
        D_007E41FA = D_007E420A;
        D_007E41EA = D_007E41FA;
    } else {
        local_4i -= 10;
        if (local_4i < 10) {
            D_007E420A = (local_4i << 12) / 10;
            D_007E41FA = D_007E420A;
            D_007E41EA = D_007E41FA;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_0066239E((P_00B3F1F0 *)((int)local_Cd + 12), local_10i);
    local_10i->f12 = local_Cd->f04;
    local_10i->f16 = local_Cd->f06;
    local_10i->f1A = local_Cd->f08;
    local_8e->f08 = local_Cd->f02 * 512 / 20;
    local_8e->f04 = local_8e->f08;
    local_8e->f00 = local_8e->f04;
    D_00A45C98 = local_8e->f00;
    func_00662E50((S_005D2B8F_C *)local_10i, local_8e);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10i, (S_00660E0B_8 *)local_10i);
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    func_00662E1F(0, 0, 0);
    D_00A45C9C = func_005D1B14((S_005D1B14_8 *)&D_007E41E0, D_00BD27D8 + 112, 12, D_00A45C9C);
    D_00A45C9C = func_005D1B14((S_005D1B14_8 *)&D_007E41F0, D_00BD27D8 + 112, 12, D_00A45C9C);
    func_00662E50((S_005D2B8F_C *)local_10i, (P_00A97BB4 *)D_007E4210);
    func_00663133(local_10i);
    D_00A45C9C = func_005D1B14((S_005D1B14_8 *)&D_007E4200, D_00BD27D8 + 112, 12, D_00A45C9C);
    if (!D_00DB2454) {
        local_Cd->f02++;
        local_Cd->f0E += 0xffc0;
    }
}

/* @draft 0x004724DC ff7 func_004724DC */
void func_004724DC(void)
{
    P_00A21A58 *local_Cb;
    S_004724DC_m8 *local_8;
    int local_4i;

    local_8 = (S_004724DC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = func_00660AC0(0);
    D_007E4220 = func_00688905(2, D_00A45CB0);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        D_007E422A = 0x800;
    } else {
        local_4i -= 10;
        if (local_4i < 10) {
            D_007E422A = local_4i * 0x800 / 10 + 0x800;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    D_007E4240 = local_8->f02 * 0x400 / 20;
    D_007E4238 = D_007E4240;
    D_007E4230 = D_007E4238;
    D_007E4242 = local_8->f04;
    D_007E4246 = local_8->f06;
    D_007E424A = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_007E4230, (S_00660E0B_8 *)local_Cb);
    func_00663133((S_00663133_8 *)local_Cb);
    func_006631C7((S_00660E0B_8 *)local_Cb);
    D_00A45C9C = func_005D1B14((S_005D1B14_8 *)&D_007E4220, D_00BD27D8 + 112, 12, D_00A45C9C);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00472635 ff7 func_00472635 */
void func_00472635(void)
{
    S_00472635_m14 *local_14i;
    S_005D2B8F_C *local_10d;
    int local_Cf;
    P_009E5084 *local_8f;
    S_00472635_m4 *local_4i;

    local_4i = (S_00472635_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_8f = (P_009E5084 *)func_00660AC0(0);
        local_10d = (S_005D2B8F_C *)((int)local_8f + 8);
        for (local_Cf = 0; local_Cf < 7; local_Cf++) {
            local_14i = (S_00472635_m14 *)(func_005BEBC0((int)func_004727FA) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14i + 4) = *(Block8 *)((char *)local_4i + 4);
            local_8f->f00 = 0;
            local_8f->f02 = rand() & 0xfff;
            local_8f->f04 = rand() % 0x600 - 768;
            func_00662598(local_8f, local_10d);
            local_8f->f00 = 0;
            local_8f->f02 = -(rand() % 500 + 500);
            local_8f->f04 = 0;
            func_006617FF(local_10d, local_8f, (P_00BADF18 *)((int)local_14i + 12));
            local_14i->f16 = 0;
            local_14i->f15 = 0;
            local_14i->f14 = 0;
            local_14i->f18 = (u8)rand() - 128;
            local_14i->f19 = (u8)rand() - 128;
            local_14i->f1A = (u8)rand() - 128;
            local_14i->f1C = rand() % 0x1000 + 0x1000;
            local_14i->f00 = rand() % 3;
        }
        local_4i->f02++;
        if (local_4i->f02 > 5) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004727FA ff7 func_004727FA */
void func_004727FA(void)
{
    S_00663133_8 *local_14i;
    P_009E5084 *local_10d;
    S_004727FA_mC *local_Cf;
    P_00A97BB4 *local_8f;
    int local_4i;

    local_Cf = (S_004727FA_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E4250 = func_00688985(3, D_00A45CB0);
    D_007E4254 = func_00688945(3, D_00A45CB0);
    local_10d = (P_009E5084 *)func_00660AC0(0);
    local_14i = (S_00663133_8 *)((int)local_10d + 8);
    local_8f = (P_00A97BB4 *)((int)local_14i + 30);
    local_4i = local_Cf->f02;
    if (local_4i < 10) {
        D_007E4258 = 0x2c808080;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_007E425A = local_4i * -128 / 5 + 128;
            D_007E4259 = D_007E425A;
            *(u8 *)&D_007E4258 = D_007E4259;
            D_007E425B = 46;
        } else {
            local_Cf->f00 = 0xffff;
            return;
        }
    }
    local_10d->f00 = local_Cf->f14 * 16;
    local_10d->f02 = local_Cf->f15 * 16;
    local_10d->f04 = local_Cf->f16 * 16;
    func_00662598(local_10d, (S_005D2B8F_C *)local_14i);
    local_14i->f12 = local_Cf->f04;
    local_14i->f16 = local_Cf->f06;
    local_14i->f1A = local_Cf->f08;
    local_8f->f08 = local_Cf->f1C;
    local_8f->f04 = local_8f->f08;
    local_8f->f00 = local_8f->f04;
    func_00662E50((S_005D2B8F_C *)local_14i, local_8f);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_14i, (S_00660E0B_8 *)local_14i);
    func_00663133(local_14i);
    func_006631C7((S_00660E0B_8 *)local_14i);
    D_007E425C = local_Cf->f00;
    D_00A45C9C = func_005D1F6B((S_005D1F6B_8 *)&D_007E4250, D_00BD27D8 + 112, 12, D_00A45C9C);
    if (!D_00DB2454) {
        local_Cf->f02++;
        local_Cf->f04 += local_Cf->f0C;
        local_Cf->f06 += local_Cf->f0E;
        local_Cf->f08 += local_Cf->f10;
        local_Cf->f0C = local_Cf->f0C * 0xf00 >> 12;
        local_Cf->f0E = (local_Cf->f0E * 0xf00 >> 12) + 50;
        local_Cf->f10 = local_Cf->f10 * 0xf00 >> 12;
        local_Cf->f14 += local_Cf->f18;
        local_Cf->f15 += local_Cf->f19;
        local_Cf->f16 += local_Cf->f1A;
    }
}

/* @draft 0x00472AAD ff7 func_00472AAD */
void func_00472AAD(void)
{
    S_00472AAD_m10 *local_10i;
    int local_Cd;
    S_00472AAD_m8 *local_8e;
    int local_4i;

    local_8e = (S_00472AAD_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_Cd = 0; local_Cd < 4; local_Cd++) {
            local_10i = (S_00472AAD_m10 *)(func_005BEBC0((int)func_00472BBB) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_10i + 4) = *(Block8 *)((char *)local_8e + 4);
            local_4i = rand() & 0xfff;
            local_10i->f0C = func_00661FF8(local_4i) * 0x4650 >> 12;
            local_10i->f0E = 0;
            local_10i->f10 = func_00661FBD(local_4i) * 0x4650 >> 12;
            local_10i->f1C = rand() % 0x800 + 0x1000;
        }
        local_8e->f02++;
        if (local_8e->f02 >= 15) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x00472BBB ff7 func_00472BBB */
void func_00472BBB(void)
{
    P_009E5084 *local_8a;
    S_00472BBB_m4 *local_4i;

    local_4i = (S_00472BBB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E4260 = func_00688985(4, D_00A45CB0);
    D_007E4264 = func_00688945(4, D_00A45CB0);
    local_8a = (P_009E5084 *)func_00660AC0(0);
    local_8a->f00 = local_4i->f04 + (local_4i->f0C * D_00A45C98 >> 12);
    local_8a->f02 = local_4i->f06;
    local_8a->f04 = local_4i->f08 + (local_4i->f10 * D_00A45C98 >> 12);
    func_005D2AB4(local_8a, local_4i->f1C, 0);
    D_007E426C = local_4i->f02;
    D_00A45C9C = func_005D1F6B((S_005D1F6B_8 *)&D_007E4260, D_00BD27D8 + 112, 12, D_00A45C9C);
    if (!D_00DB2454 && D_007E4260) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007E4260->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00472CEA ff7 func_00472CEA */
void func_00472CEA(void)
{
    P_00A21A58 *local_8a;
    S_00472CEA_m4 *local_4i;

    local_4i = (S_00472CEA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E4270 = func_00688905(5, D_00A45CB0);
    local_8a = func_00660AC0(0);
    D_007E427A = (local_4i->f02 << 12) / 10;
    D_00A45CC8 = (local_4i->f02 << 13) / 10;
    D_00A45CC0 = D_00A45CC8;
    D_00A45CB8 = D_00A45CC0;
    D_00A45CCA = local_4i->f04;
    D_00A45CCE = local_4i->f06;
    D_00A45CD2 = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00A45CB8, (S_00660E0B_8 *)local_8a);
    func_00663133((S_00663133_8 *)local_8a);
    func_006631C7((S_00660E0B_8 *)local_8a);
    func_00662E1F(0, 0, 0);
    D_00A45C9C = func_005D1B14((S_005D1B14_8 *)&D_007E4270, D_00BD27D8 + 112, 12, D_00A45C9C);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 10) {
            local_4i->f00 = 0xffff;
        }
    }
}
