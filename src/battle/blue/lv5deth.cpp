#include "game.h"

/* @draft 0x0056EC60 ff7 func_0056EC60 */
void func_0056EC60(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B960FC) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A04E0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/lv5deth", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B960FC, local_18e);
    }
}

/* @draft 0x0056ECF0 ff7 func_0056ECF0 */
void func_0056ECF0(int arg0, int arg1)
{
    func_0056EC60();
    func_0056ED0A(arg0, arg1);
}

/* @draft 0x0056ED0A ff7 func_0056ED0A */
void func_0056ED0A(int arg0, int arg1)
{
    S_0056ED0A_mC *local_Cb;
    int local_8;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = (S_0056ED0A_mC *)(func_005BEBC0((int)func_0056EDB2) * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb->f0E = 0;
    func_005BFCAE(arg0, arg1, 2, (int)func_0056EE99);
    local_4i = 0;
    for (local_8 = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8++;
        }
    }
    D_00B960F8 = local_8;
}

/* @draft 0x0056EDB2 ff7 func_0056EDB2 */
void func_0056EDB2(void)
{
    S_0056EDB2_m8 *local_8a;
    s16 local_4i;

    local_8a = (S_0056EDB2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8a->f02 < 8) {
        D_00BF757A = 0;
        D_00BF7579 = D_00BF757A;
        D_00BF7578 = D_00BF7579;
        local_4i = local_8a->f02 * 320;
    } else if (D_00B960F8 <= 0) {
        if (!local_8a->f0E) {
            local_8a->f0E = local_8a->f02;
        }
        local_4i = 0xa00 - (local_8a->f02 - local_8a->f0E) * 320;
    } else {
        local_4i = 0xa00;
    }
    if (local_8a->f02 >= 53) {
        local_4i = 0;
        local_8a->f00 = 0xffff;
    }
    D_00BF757C = local_4i;
    if (D_00DB2454) {
    } else {
        local_8a->f02++;
    }
}

/* @draft 0x0056EE99 ff7 func_0056EE99 */
void func_0056EE99(int arg0)
{
    S_0056EE99_m10 *local_10i;
    S_0056EE99_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (S_0056EE99_m10 *)(func_005BEBC0((int)func_0056F0B3) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_10i + 4));
    local_4i = 900;
    local_8e = local_4i << 12;
    local_10i->f0C = local_8e / 500;
    local_10i->f0E = arg0;
    local_Cd = (S_0056EE99_mC *)(func_005BEBC0((int)func_0056EF6E) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)((char *)local_10i + 4);
    local_Cd->f0C = local_8e / 725;
    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_10i + 4)), 170);
}

/* @draft 0x0056EF6E ff7 func_0056EF6E */
void func_0056EF6E(void)
{
    int unused_40b[2];
    S_0056EF6E_m38 *local_38c;
    int unused_34l[8];
    S_005D1B14_8 *local_14n;
    int unused_10g[4];

    local_38c = (S_0056EF6E_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_38c + 4), local_38c->f0C, -(local_38c->f0C >> 3));
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(1, D_00B960FC);
    local_14n->f04 = 136;
    local_14n->f08 = 0;
    local_14n->f0A = 0x800;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    if (local_38c->f02 < 8) {
        local_14n->f0A = 0x1000 - local_38c->f02 * 256;
    } else if (local_38c->f02 >= 37) {
        local_14n->f0A += (local_38c->f02 - 37) * 256;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_38c->f02 >= 45) {
        local_38c->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_38c->f02++;
    }
}

/* @draft 0x0056F0B3 ff7 func_0056F0B3 */
void func_0056F0B3(void)
{
    S_0056F0B3_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_0056F0B3_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A0514 = local_8a->f02 & 7;
    if (local_8a->f02 < 8) {
        local_4i = local_8a->f02 * 16;
    } else if (local_8a->f02 >= 37) {
        local_4i = 128 - (local_8a->f02 - 37) * 16;
    } else {
        local_4i = 128;
    }
    D_008A0512 = local_4i;
    D_008A0511 = D_008A0512;
    D_008A0510 = D_008A0511;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f0C, -(local_8a->f0C >> 2));
    D_008A0508 = func_00688985(0, D_00B960FC);
    D_008A050C = func_00688945(0, D_00B960FC);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A0508, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 45) {
        D_00B960F8--;
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_8a->f02 == 35) {
            func_005C00C8(local_8a->f0E);
        }
        local_8a->f02++;
    }
}
