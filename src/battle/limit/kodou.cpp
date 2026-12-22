#include "game.h"

/* @draft 0x004AB880 ff7 func_004AB880 */
void func_004AB880(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE0770) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_007FC000;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/KODOU", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE0770, local_18e);
    }
}

/* @draft 0x004AB910 ff7 func_004AB910 */
int func_004AB910(int arg0, int arg1)
{
    func_004AB880();
    func_004AB92C(arg0, arg1);
    return 0;
}

/* @draft 0x004AB92C ff7 func_004AB92C */
void func_004AB92C(int arg0, int arg1)
{
    int local_4i;

    func_005BFCAE(arg0, arg1, 0, (int)func_004AB98B);
    local_4i = func_005BEBC0((int)func_004AC2C4) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)(local_4i + 4));
}

/* @draft 0x004AB98B ff7 func_004AB98B */
void func_004AB98B(int arg0)
{
    S_004AB98B_m4 *local_4i;

    local_4i = (S_004AB98B_m4 *)(func_005BEBC0((int)func_004AB9F5) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f16 = -D_00BD2828[arg0].f12;
}

/* @draft 0x004AB9F5 ff7 func_004AB9F5 */
void func_004AB9F5(void)
{
    S_004AB9F5_mC *local_Cb;
    int local_8;
    S_004AB9F5_m4 *local_4i;

    local_4i = (S_004AB9F5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AE075C & 1)) {
        D_00AE075C |= 1;
        D_00AE076C = (P_009E5084 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 56) {
            local_Cb = (S_004AB9F5_mC *)(func_005BEBC0((int)func_004ABC20) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = local_4i->f04;
            local_Cb->f06 = 0;
            local_Cb->f08 = local_4i->f08;
            local_Cb->f16 = local_4i->f16;
        }
        if (local_4i->f02 == 56) {
            local_Cb = (S_004AB9F5_mC *)(func_005BEBC0((int)func_004ABD61) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f00 = local_4i->f00;
            local_Cb->f16 = local_4i->f16;
        }
        if (local_4i->f02 == 97) {
            for (local_8 = 0; local_8 < 20; local_8++) {
                local_Cb = (S_004AB9F5_mC *)(func_005BEBC0((int)func_004AC157) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
                D_00AE076C->f00 = 0;
                D_00AE076C->f02 = rand() & 0xfff;
                D_00AE076C->f04 = -(rand() % 256 + 512);
                func_00662598(D_00AE076C, (S_005D2B8F_C *)((int)D_00AE076C + 8));
                D_00AE076C->f00 = rand() % 200 + 300;
                D_00AE076C->f02 = 0;
                D_00AE076C->f04 = 0;
                func_006617FF((S_005D2B8F_C *)((int)D_00AE076C + 8), D_00AE076C, (P_00BADF18 *)((int)local_Cb + 12));
            }
            func_005C00C8(local_4i->f00);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004ABC20 ff7 func_004ABC20 */
void func_004ABC20(void)
{
    S_004ABC20_m8 *local_8a;
    int local_4i;

    local_8a = (S_004ABC20_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC068 = func_00688905(0, D_00AE0770);
    local_4i = local_8a->f02;
    if (local_4i < 15) {
        if (!local_4i) {
            func_005BFBD5(0x800, 15);
        }
        D_007FC072 = local_4i * -0x800 / 15 + 0x1000;
    } else {
        local_4i -= 15;
        if (local_4i < 25) {
            D_007FC072 = 0x800;
        } else {
            local_4i -= 25;
            if (local_4i < 15) {
                if (!local_4i) {
                    func_005BFBD5(0, 15);
                }
                D_007FC072 = local_4i * 0x800 / 15 + 0x800;
            } else {
                local_8a->f00 = 0xffff;
                return;
            }
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), 0x800, local_8a->f16);
    func_00662E1F(0, 0, 0);
    D_00AE0768 = func_005D1B14((S_005D1B14_8 *)&D_007FC068, D_00BD27D8 + 112, 12, D_00AE0768);
    if (!D_00DB2454) {
        local_8a->f02++;
    }
}

/* @draft 0x004ABD61 ff7 func_004ABD61 */
void func_004ABD61(void)
{
    S_004ABD61_m10 *local_10i;
    int local_Cd;
    S_004ABD61_m8 *local_8e;
    int unused_4m;

    local_8e = (S_004ABD61_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        for (local_Cd = 0; local_Cd < 1; local_Cd++) {
            local_10i = (S_004ABD61_m10 *)(func_005BEBC0((int)func_004ABEDA) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f00 = 10 - local_8e->f02;
            func_005D2D70(local_8e->f00, rand() % D_00BD2828[local_8e->f00].f10, (P_00BADF18 *)((int)local_10i + 4));
            local_10i->f04 += rand() % 200 - 100;
            local_10i->f06 += rand() % 200 - 0x7b7;
            local_10i->f08 += rand() % 200 - 100;
            local_10i->f10 = rand() & 0xfff;
            local_10i->f14 = rand() % 0x400 + 0x400;
            local_10i->f16 = local_8e->f16;
        }
        local_8e->f02++;
        if (local_8e->f02 >= 10) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004ABEDA ff7 func_004ABEDA */
void func_004ABEDA(void)
{
    int local_Cb;
    S_004ABEDA_m8 *local_8;
    int local_4i;

    local_8 = (S_004ABEDA_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AE0760 & 1)) {
        D_00AE0760 |= 1;
        D_00AE0764 = (S_005D2B8F_C *)func_00660AC0(0);
    }
    D_007FC078 = func_00688985(2, D_00AE0770);
    D_007FC07C = func_00688945(2, D_00AE0770);
    local_4i = local_8->f02;
    if (local_4i < 5) {
        D_007FC082 = local_4i * 128 / 5;
        D_007FC081 = D_007FC082;
        D_007FC080 = D_007FC081;
        local_Cb = local_8->f14;
    } else {
        local_4i -= 5;
        if (local_4i < 20) {
            *(int *)&D_007FC080 = 0x2e808080;
            local_Cb = local_8->f14;
        } else {
            local_4i -= 20;
            if (local_4i < 5) {
                D_007FC082 = local_4i * -128 / 5 + 128;
                D_007FC081 = D_007FC082;
                D_007FC080 = D_007FC081;
                local_Cb = local_8->f14 + (0 - local_8->f14) * local_4i / 5;
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    D_00AE0764->f1E = 0;
    D_00AE0764->f20 = 0;
    D_00AE0764->f22 = local_8->f10;
    func_00662598((P_009E5084 *)((int)D_00AE0764 + 30), D_00AE0764);
    D_00AE0764->f2E = local_Cb;
    D_00AE0764->f2A = local_Cb;
    D_00AE0764->f26 = local_Cb;
    func_00662E50(D_00AE0764, (P_00A97BB4 *)((int)D_00AE0764 + 38));
    func_005D2A15((P_009E5084 *)((int)local_8 + 4), local_8->f16, D_00AE0764);
    func_00663133((S_00663133_8 *)D_00AE0764);
    func_006631C7((S_00660E0B_8 *)D_00AE0764);
    D_00AE0768 = func_005D1F6B((S_005D1F6B_8 *)&D_007FC078, D_00BD27D8 + 112, 12, D_00AE0768);
    if (!D_00DB2454) {
        if (local_8->f02 < 25) {
            local_8->f06 += 75;
            local_8->f10 += 128;
        }
        local_8->f02++;
    }
}

/* @draft 0x004AC157 ff7 func_004AC157 */
void func_004AC157(void)
{
    S_004AC157_m4 *local_4i;

    local_4i = (S_004AC157_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FC088 = func_00688985(1, D_00AE0770);
    D_007FC08C = func_00688945(1, D_00AE0770);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, -256);
    D_007FC094 = local_4i->f02 / 2;
    D_00AE0768 = func_005D1F6B((S_005D1F6B_8 *)&D_007FC088, D_00BD27D8 + 112, 12, D_00AE0768);
    if (!D_00DB2454) {
        if (D_007FC088) {
            local_4i->f02++;
            if (local_4i->f02 / 2 >= D_007FC088->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        } else {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
            local_4i->f0C = local_4i->f0C * 0xc00 >> 12;
            local_4i->f0E = (local_4i->f0E * 0xe00 >> 12) + 30;
            local_4i->f10 = local_4i->f10 * 0xc00 >> 12;
        }
    }
}

/* @draft 0x004AC2C4 ff7 func_004AC2C4 */
void func_004AC2C4(void)
{
    S_004AC2C4_m4 *local_4i;

    local_4i = (S_004AC2C4_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 5) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 21);
        } else if (local_4i->f02 == 56) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 4)), 286);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}
