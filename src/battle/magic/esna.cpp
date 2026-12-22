#include "game.h"

/* @draft 0x005A17C0 ff7 func_005A17C0 */
void func_005A17C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC717C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008BF818;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/ESNA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC717C, local_18e);
    }
}

/* @draft 0x005A1850 ff7 func_005A1850 */
void func_005A1850(int arg0, int arg1)
{
    func_005A17C0();
    func_005A186A(arg0, arg1);
}

/* @draft 0x005A186A ff7 func_005A186A */
void func_005A186A(int arg0, int arg1)
{
    D_00BC7178 = func_005BFDEF(arg0);
    D_00BC7170 = D_00BC7178 - 1 ? 3 : 6;
    func_005BFCAE(arg0, arg1, D_00BC7178 <= 3 ? 0 : 10, (int)func_005A18E7);
    if (D_00BC7178 <= 3) {
        func_005BFF63(32, func_005C00A2(arg0), 139);
    }
}

/* @draft 0x005A18E7 ff7 func_005A18E7 */
void func_005A18E7(int arg0)
{
    S_005A18E7_m4 *local_4i;

    local_4i = (S_005A18E7_m4 *)(func_005BEBC0((int)func_005A196A) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
    local_4i->f0A = 0;
    if (D_00BC7178 > 3) {
        func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 8)), 139);
    }
}

/* @draft 0x005A196A ff7 func_005A196A */
void func_005A196A(void)
{
    S_005A196A_m10 *local_10i;
    P_00A21A58 *local_Cd;
    int local_8e;
    S_005A196A_m4 *local_4i;

    local_4i = (S_005A196A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd = func_00660AC0(0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 10) {
            D_00BC7182 = rand() & 0xfff;
            for (local_8e = 0; local_8e < D_00BC7170; local_8e++) {
                local_10i = (S_005A196A_m10 *)(func_005BEBC0((int)func_005A1AC5) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_10i + 8) = *(Block8 *)((char *)local_4i + 8);
                local_10i->f1A = rand() % 0x800 + 0x800;
                *(Block8 *)((char *)local_10i + 16) = *(Block8 *)D_00BC7180;
                local_10i->f18 = (rand() % 400 + 100) * 16;
                local_10i->f1C = rand() % 100 - 50;
                D_00BC7182 += 0x1000 / D_00BC7170;
            }
        } else {
            func_005C00C8(local_4i->f04);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005A1AC5 ff7 func_005A1AC5 */
void func_005A1AC5(void)
{
    S_005D2B8F_C *local_10i;
    P_00BADF18 *local_Cd;
    S_005A1AC5_m8 *local_8e;
    int local_4i;

    local_8e = (S_005A1AC5_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BF840 = func_00688945(0, D_00BC717C);
    local_Cd = (P_00BADF18 *)func_00660AC0(0);
    local_10i = (S_005D2B8F_C *)((int)local_Cd + 8);
    local_4i = local_8e->f02;
    if (local_4i < 13) {
        D_008BF83A = 128;
        D_008BF839 = D_008BF83A;
        D_008BF838 = D_008BF839;
    } else {
        local_4i -= 13;
        if (local_4i < 4) {
            D_008BF83A = local_4i * -128 / 4 + 128;
            D_008BF839 = D_008BF83A;
            D_008BF838 = D_008BF839;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_8e + 8), local_8e->f1A, 0);
    D_00BC7174 = func_005D2532((S_005D2532_8 *)D_008BF830, D_00BD27D8 + 112, 12, D_00BC7174);
    if (!D_00DB2454) {
        local_8e->f02++;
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
