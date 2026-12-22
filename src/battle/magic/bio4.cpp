#include "game.h"

/* @draft 0x005A24E0 ff7 func_005A24E0 */
void func_005A24E0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC71B0) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008D5768;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/BIO4", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC71B0, local_18e);
    }
}

/* @draft 0x005A2570 ff7 func_005A2570 */
void func_005A2570(int arg0, int arg1, S_005A2570_10 *arg2)
{
    S_005A2570_m4 *local_4i;

    local_4i = (S_005A2570_m4 *)(D_00BC7198 + arg0 * 8);
    arg2->f00 = (float)local_4i->f00;
    arg2->f04 = (float)local_4i->f02;
    arg2->f08 = (float)local_4i->f04;
}

/* @draft 0x005A25C0 ff7 func_005A25C0 */
void func_005A25C0(int arg0, int arg1)
{
    P_00824EA0 *local_4i;

    func_005A24E0();
    local_4i = func_00688905(0, D_00BC71B0);
    D_00BC7198 = D_008D5728[0];
    func_006735AA((int)func_005A2570, local_4i->f04);
    func_005A2610(arg0, arg1);
}

/* @draft 0x005A2610 ff7 func_005A2610 */
void func_005A2610(int arg0, int arg1)
{
    int unused_8l[2];

    func_005BFE39(D_00BC71A0 = arg0, (S_005BFE39_C *)&D_00BC71A8);
    func_005BEBC0((int)func_005A2643);
}

/* @draft 0x005A2643 ff7 func_005A2643 */
void func_005A2643(void)
{
    S_005A2643_m14 *local_14i;
    int local_10d;
    int unused_C;
    S_005A2643_m8 *local_8f;
    int local_4i;

    local_8f = (S_005A2643_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8f->f02) {
            func_005BFBD5(0x800, 5);
            D_00BF7578 = 0;
            D_00BF7579 = 80;
            D_00BF757A = 0;
        }
        local_4i = local_8f->f02 - 5;
        if (!local_4i) {
            func_005BFF63(32, func_005C00A2(D_00BC71A0), 82);
        }
        if (!local_4i) {
            local_14i = (S_005A2643_m14 *)(func_005BEBC0((int)func_005A2893) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_14i + 8) = *(Block8 *)&D_00BC71A8;
        }
        if (local_4i >= 0 && (local_4i < 15 && !(local_4i % 2))) {
            local_14i = (S_005A2643_m14 *)(func_005BEBC0((int)func_005A2A78) * 32 + (int)&D_00BECDC8[0].f00);
            local_14i->f08 = D_00BC71A8 + rand() % 0xfa0 + (-0x7d0);
            local_14i->f0A = 0;
            local_14i->f0C = D_00BC71AC + rand() % 0xfa0 + (-0x7d0);
            local_14i->f10 = rand() % 0x1b00 + 0x1500;
            local_14i->f12 = rand() % 50 + 50;
        }
        if (!local_4i) {
            for (local_10d = 0; local_10d < 10; local_10d++) {
                if (D_00BC71A0 & 1 << local_10d) {
                    local_14i = (S_005A2643_m14 *)(func_005BEBC0((int)func_005A2BB5) * 32 + (int)&D_00BECDC8[0].f00);
                    local_14i->f04 = local_10d;
                }
            }
        }
        if (local_4i == 20) {
            for (local_10d = 0; local_10d < 10; local_10d++) {
                if (D_00BC71A0 & 1 << local_10d) {
                    func_005C00C8(local_10d);
                }
            }
        }
        if (local_4i == 30) {
            func_005BFBD5(0, 5);
            local_8f->f00 = 0xffff;
        }
        local_8f->f02++;
    }
}

/* @draft 0x005A2893 ff7 func_005A2893 */
void func_005A2893(void)
{
    P_00A21A58 *local_18i;
    int unused_14p;
    S_005A2893_m10 *local_10c;
    int local_Ci;
    int unused_8l[2];

    local_10c = (S_005A2893_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18i = func_00660AC0(0);
    D_008D57B2 = ((func_00661FF8((local_10c->f02 % 5 << 12) / 5) + 0x1000) * 159 >> 13) + 96;
    D_008D57B8 = local_10c->f02 * 0x2500 / 30 + 0xb00;
    D_008D57C0 = local_10c->f02 * 0x1a00 / 30 + 0xb00;
    D_008D57C8 = local_10c->f02 * 0x2500 / 30 + 0xb00;
    local_Ci = local_10c->f02;
    if (local_Ci < 20) {
    } else {
        local_Ci -= 20;
        if (local_Ci < 10) {
            D_008D57B2 = D_008D57B2 * (10 - local_Ci) / 10;
        } else {
            local_10c->f00 = 0xffff;
            return;
        }
    }
    D_008D57A8 = func_00688905(0, D_00BC71B0);
    D_00BC7198 = D_008D5728[local_10c->f02 % 15];
    func_006735AA((int)func_005A2570, D_008D57A8->f04);
    D_008D57CA = local_10c->f08;
    D_008D57D2 = local_10c->f0C;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_008D57B8, (S_00660E0B_8 *)local_18i);
    func_00663133((S_00663133_8 *)local_18i);
    func_006631C7((S_00660E0B_8 *)local_18i);
    D_00BC719C = func_005D1B14((S_005D1B14_8 *)&D_008D57A8, D_00BD27D8 + 112, 12, D_00BC719C);
    if (!D_00DB2454) {
        local_10c->f02++;
    }
}

/* @draft 0x005A2A78 ff7 func_005A2A78 */
void func_005A2A78(void)
{
    S_005A2A78_m8 *local_8a;
    int local_4i;

    local_8a = (S_005A2A78_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008D57D8 = func_00688985(1, D_00BC71B0);
    D_008D57DC = func_00688945(1, D_00BC71B0);
    local_4i = local_8a->f02;
    if (local_4i < 10) {
        D_008D57E0 = 0x2c808080;
    } else {
        local_4i -= 10;
        if (local_4i < 15) {
            D_008D57E3 = 46;
            D_008D57E2 = local_4i * -128 / 15 + 128;
            D_008D57E1 = D_008D57E2;
            *(u8 *)&D_008D57E0 = D_008D57E1;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    D_008D57E4 = local_8a->f02 % 7;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), local_8a->f10, 0);
    D_00BC719C = func_005D1F6B((S_005D1F6B_8 *)&D_008D57D8, D_00BD27D8 + 112, 12, D_00BC719C);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f0A -= local_8a->f12;
    }
}

/* @draft 0x005A2BB5 ff7 func_005A2BB5 */
void func_005A2BB5(void)
{
    S_005A2BB5_mC *local_Cb;
    S_005A2BB5_m8 *local_8;
    int local_4i;

    local_8 = (S_005A2BB5_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_8->f02;
        if (local_4i < 25) {
            if (!(local_4i % 2)) {
                local_Cb = (S_005A2BB5_mC *)(func_005BEBC0((int)func_005A2CFE) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_8->f04, D_00BD2828[local_8->f04].f2B, (P_00BADF18 *)((int)local_Cb + 8));
                local_Cb->f08 += rand() % 1000 - 500;
                local_Cb->f0A += rand() % 1000 - 500;
                local_Cb->f0C += rand() % 1000 - 500;
                local_Cb->f10 = rand() % 0x1000 + 0x1000;
            }
        } else {
            local_8->f00 = 0xffff;
            return;
        }
        local_8->f02++;
    }
}

/* @draft 0x005A2CFE ff7 func_005A2CFE */
void func_005A2CFE(void)
{
    S_005A2CFE_m4 *local_4i;

    local_4i = (S_005A2CFE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008D57E8 = func_00688985(2, D_00BC71B0);
    D_008D57EC = func_00688945(2, D_00BC71B0);
    D_008D57F4 = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), local_4i->f10, 0);
    D_00BC719C = func_005D1F6B((S_005D1F6B_8 *)&D_008D57E8, D_00BD27D8 + 112, 12, D_00BC719C);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 6) {
            local_4i->f00 = 0xffff;
        }
    }
}
