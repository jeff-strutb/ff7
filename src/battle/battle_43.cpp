#include "game.h"

/* @draft 0x005D69E0 ff7 func_005D69E0 */
void func_005D69E0(int arg0, int arg1)
{
    func_005D69F5(arg0, arg1);
}

/* @draft 0x005D69F5 ff7 func_005D69F5 */
void func_005D69F5(int arg0, int arg1)
{
    int local_4i;

    local_4i = func_005BFDEF(arg0);
    D_00C30968 = local_4i - 1 ? 3 : 6;
    func_005BFCAE(arg0, arg1, local_4i <= 3 ? 0 : 10, (int)func_005D6A51);
    D_00BF7620 = 0;
}

/* @draft 0x005D6A51 ff7 func_005D6A51 */
void func_005D6A51(int arg0)
{
    S_005D6A51_m4 *local_4i;

    local_4i = (S_005D6A51_m4 *)(func_005BEBC0((int)func_005D6ACB) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
    local_4i->f0A = 0;
    func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 8)), 139);
}

/* @draft 0x005D6ACB ff7 func_005D6ACB */
void func_005D6ACB(void)
{
    S_005D6ACB_m14 *local_14i;
    P_00A21A58 *local_10d;
    int local_Cf;
    int unused_8m;
    S_005D6ACB_m4 *local_4i;

    local_4i = (S_005D6ACB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10d = func_00660AC0(0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 10) {
            D_00C30972 = rand() & 0xfff;
            for (local_Cf = 0; local_Cf < D_00C30968; local_Cf++) {
                local_14i = (S_005D6ACB_m14 *)(func_005BEBC0((int)func_005D6C26) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_14i + 8) = *(Block8 *)((char *)local_4i + 8);
                local_14i->f1A = rand() % 0x2000 + 0x1000;
                *(Block8 *)((char *)local_14i + 16) = *(Block8 *)D_00C30970;
                local_14i->f18 = (rand() % 400 + 100) * 16;
                local_14i->f1C = rand() % 100 - 50;
                D_00C30972 += 0x1000 / D_00C30968;
            }
        } else {
            func_005C00C8(local_4i->f04);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005D6C26 ff7 func_005D6C26 */
void func_005D6C26(void)
{
    S_005D2B8F_C *local_10i;
    P_00BADF18 *local_Cd;
    S_005D6C26_m8 *local_8e;
    int unused_4m;

    local_8e = (S_005D6C26_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd = (P_00BADF18 *)func_00660AC0(0);
    local_10i = (S_005D2B8F_C *)((int)local_Cd + 8);
    D_008F5104 = D_008F5118[local_8e->f02];
    func_005D2AB4((P_009E5084 *)((int)local_8e + 8), local_8e->f1A, 0);
    D_008F5110 = func_00428470(1, D_0099F688);
    func_005D2532((S_005D2532_8 *)D_008F5100, D_00BD27D8 + 112, 12, 0);
    if (!D_00DB2454) {
        local_8e->f02++;
        if (local_8e->f02 >= 17) {
            local_8e->f00 = 0xffff;
        } else {
            local_Cd->f00 = local_8e->f18;
            local_Cd->f02 = 0;
            local_Cd->f04 = 0;
            func_00662598((P_009E5084 *)((int)local_8e + 16), local_10i);
            func_006617FF(local_10i, (P_009E5084 *)local_Cd, local_Cd);
            local_8e->f08 += local_Cd->f00 >> 4;
            local_8e->f0A += local_Cd->f02 >> 4;
            local_8e->f0C += local_Cd->f04 >> 4;
            local_8e->f18 -= local_8e->f18 >> 3;
            local_8e->f14 += -0x400 - local_8e->f14 >> 2;
            local_8e->f10 += local_8e->f1C;
        }
    }
}
