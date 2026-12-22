#include "game.h"

/* @draft 0x005D6DE0 ff7 func_005D6DE0 */
void func_005D6DE0(int arg0, int arg1)
{
    func_005D6DF5(arg0, arg1);
}

/* @draft 0x005D6DF5 ff7 func_005D6DF5 */
void func_005D6DF5(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_005D6E2D);
    func_005BFF63(32, func_005C00A2(arg0), 286);
}

/* @draft 0x005D6E2D ff7 func_005D6E2D */
void func_005D6E2D(int arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_005D6E7E) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
}

/* @draft 0x005D6E7E ff7 func_005D6E7E */
void func_005D6E7E(void)
{
    S_005D6E7E_m18 *local_18;
    P_00A21A58 *local_14g;
    int local_10e;
    S_005D6E7E_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_005D6E7E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_14g = func_00660AC0(0);
        if (local_Cg->f02 < 30) {
            for (local_10e = 0; local_10e < 3; local_10e++) {
                local_18 = (S_005D6E7E_m18 *)(func_005BEBC0((int)func_005D6FCF) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i = rand() & 0xfff;
                local_8g = rand() % 1000;
                local_18->f04 = local_Cg->f04 + (func_00661FF8(local_4i) * local_8g >> 12);
                local_18->f06 = rand() % 100 - 0x834;
                local_18->f08 = local_Cg->f08 + (func_00661FBD(local_4i) * local_8g >> 12);
                local_18->f0E = 100;
                local_18->f14 = 0x1000;
                local_18->f00 = rand() & 7;
            }
        } else {
            func_005C00C8(local_Cg->f00);
            local_Cg->f00 = 0xffff;
        }
        local_Cg->f02++;
    }
}

/* @draft 0x005D6FCF ff7 func_005D6FCF */
void func_005D6FCF(void)
{
    S_005D6FCF_m4 *local_4i;

    local_4i = (S_005D6FCF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F5148 = func_00428470(1, D_0099F688);
    if (local_4i->f02 < 5) {
        D_008F5142 = local_4i->f02 * 128 / 5;
        D_008F5141 = D_008F5142;
        *(u8 *)&D_008F5140 = D_008F5141;
    } else {
        D_008F5140 = 0x2e808080;
    }
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_008F513C = (local_4i->f02 + local_4i->f00 & 7) * 32;
    D_00C30978 = func_005D2532((S_005D2532_8 *)D_008F5138, D_00BD27D8 + 112, 12, D_00C30978);
    if (!D_00DB2454) {
        local_4i->f02++;
        local_4i->f06 += local_4i->f0E;
        local_4i->f0E = local_4i->f0E;
        if (local_4i->f06 > 0) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005D70F0 ff7 func_005D70F0 */
int func_005D70F0(int arg0, int arg1)
{
    func_005D7471(arg0, arg1);
    return 0;
}

/* @draft 0x005D7107 ff7 func_005D7107 */
void func_005D7107(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, func_005BFDEF(arg0) < 5 ? 0 : 10, (int)func_005D7156);
    func_005BFF63(41, func_005C00A2(arg0), 8);
}

/* @draft 0x005D7156 ff7 func_005D7156 */
void func_005D7156(s16 arg0)
{
    S_005D7156_m4 *local_4i;

    local_4i = (S_005D7156_m4 *)(func_005BEBC0((int)func_005D7196) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f12 = arg0;
    local_4i->f14 = 0;
    local_4i->f16 = 58;
}

/* @draft 0x005D7196 ff7 func_005D7196 */
void func_005D7196(void)
{
    S_005D7196_m10 *local_10i;
    int local_Cd;
    int unused_8h;
    S_005D7196_m4 *local_4i;

    local_4i = (S_005D7196_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        for (local_Cd = 0; local_Cd < 2; local_Cd++) {
            local_10i = (S_005D7196_m10 *)(func_005BEBC0((int)func_005D7348) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f14 = (local_4i->f14 + (rand() & 3) + 1) % D_00BD2828[local_4i->f12].f10;
            func_005D2D70(local_4i->f12, local_4i->f14, (P_00BADF18 *)((int)local_10i + 4));
            local_10i->f04 += rand() % 500 - 250;
            local_10i->f06 += rand() % 500 - 250;
            local_10i->f08 += rand() % 500 - 250;
            local_10i->f0D = rand() % 3 * 32;
            local_10i->f0E = D_008F5160[rand() % 5];
            local_10i->f10 = (rand() & 0xfff) + 0x1000;
            local_10i->f16 = local_4i->f16;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            func_005C00C8(local_4i->f12);
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005D7348 ff7 func_005D7348 */
void func_005D7348(void)
{
    S_005D7348_m8 *local_8a;
    S_005D7348_m4 *local_4i;

    local_8a = (S_005D7348_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = (S_005D7348_m4 *)func_00660AC0(0);
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f10, -500);
    local_4i->f02 = 0xfff0;
    local_4i->f00 = 0xfff0;
    local_4i->f04 = D_008F5150[local_8a->f02];
    local_4i->f05 = local_8a->f0D;
    local_4i->f06 = 31;
    local_4i->f07 = 31;
    local_4i->f0C = local_8a->f16;
    local_4i->f0E = local_8a->f0E;
    local_4i->f08 = 0x2e808080;
    local_4i->f10 = func_00428470(1, D_0099F688);
    D_00C10118 = func_005D2532((S_005D2532_8 *)local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (!D_00DB2454) {
        local_8a->f02++;
        if (local_8a->f02 >= (local_8a->f0D != 128) + 8) {
            local_8a->f00 = 0xffff;
        }
    }
}

/* @draft 0x005D7471 ff7 func_005D7471 */
void func_005D7471(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_005D74B2);
    D_00C3097C = arg0;
    D_00C30980 = arg1;
}

/* @draft 0x005D74B2 ff7 func_005D74B2 */
void func_005D74B2(void)
{
    S_005D74B2_m4 *local_4i;

    local_4i = (S_005D74B2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_005D74B2_m4 *)(func_005BEBC0((int)func_005D7556) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00C3097C, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f0C = D_00BD2828[D_00C30980].f160;
    if (local_4i->f0C == 0x800) {
        local_4i->f08 += 900;
    } else {
        local_4i->f08 -= 900;
    }
}

/* @draft 0x005D7556 ff7 func_005D7556 */
void func_005D7556(void)
{
    S_005D7556_mC *local_Cb;
    int unused_8g;
    S_004FAA1C_m14 *local_4i;

    if (D_00DB2454) {
    } else {
        local_Cb = (S_005D7556_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_Cb->f02 == 6) {
            local_4i = func_005BFA10(1);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_Cb + 4);
            local_4i->f10 = local_Cb->f0C + 0x800;
        }
        if (local_Cb->f02 == 21 || (local_Cb->f02 == 29 || (local_Cb->f02 == 37 || (local_Cb->f02 == 44 || local_Cb->f02 == 50)))) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_Cb + 4)), 611);
        }
        if (local_Cb->f02 == 36) {
            D_00BD7A4C += 0x800;
        }
        if (local_Cb->f02 == 50) {
            func_005BFA10(2);
            local_Cb->f00 = 0xffff;
        }
        if (local_Cb->f02 == 48) {
            func_005D7107(D_00C3097C, D_00C30980);
        }
        local_Cb->f02++;
    }
}
