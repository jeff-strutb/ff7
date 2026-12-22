#include "game.h"

/* @draft 0x004B29C0 ff7 func_004B29C0 */
void func_004B29C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AE1AE0) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_007FF130;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT3/B_JUMP", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AE1AE0, local_18e);
    }
}

/* @draft 0x004B2A50 ff7 func_004B2A50 */
int func_004B2A50(int arg0, int arg1)
{
    func_004B29C0();
    func_004B2A6C(arg0, arg1);
    return 0;
}

/* @draft 0x004B2A6C ff7 func_004B2A6C */
void func_004B2A6C(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 4, (int)func_004B2A88);
}

/* @draft 0x004B2A88 ff7 func_004B2A88 */
void func_004B2A88(int arg0, s16 arg1)
{
    S_004B2A88_m4 *local_4i;

    local_4i = (S_004B2A88_m4 *)(func_005BEBC0((int)func_004B2AE5) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
}

/* @draft 0x004B2AE5 ff7 func_004B2AE5 */
void func_004B2AE5(void)
{
    S_004B2AE5_mC *local_Cb;
    s16 local_8;
    S_004B2AE5_m4 *local_4i;

    local_4i = (S_004B2AE5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 32) {
            func_00430CA2(48, local_4i->f1E, 0);
        }
        if (local_4i->f02 == 58) {
            for (local_8 = 0; local_8 < 16; local_8++) {
                local_Cb = (S_004B2AE5_mC *)(func_005BEBC0((int)func_004B2D9D) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cb->f04 = local_4i->f0C;
                local_Cb->f06 = 0;
                local_Cb->f08 = local_4i->f10;
                local_Cb->f0C = func_00661FF8(local_8 * 256) * 200 >> 12;
                local_Cb->f10 = func_00661FBD(local_8 * 256) * 200 >> 12;
                local_Cb->f0E = -rand() % 200;
            }
            func_00438B54(local_4i->f1C, 33, 0x1000);
            func_00430CA2(346, local_4i->f1E, 0);
        }
        if (local_4i->f02 == 68) {
            local_Cb = (S_004B2AE5_mC *)(func_005BEBC0((int)func_004B2CCC) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = local_4i->f0C;
            local_Cb->f06 = local_4i->f0E;
            local_Cb->f08 = local_4i->f10;
            func_005C00C8(local_4i->f1C);
            func_00430CA2(321, local_4i->f1E, 0);
        }
        local_4i->f02++;
        if (local_4i->f02 == 100) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B2CCC ff7 func_004B2CCC */
void func_004B2CCC(void)
{
    S_004B2CCC_m4 *local_4i;

    local_4i = (S_004B2CCC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FF158 = func_00688985(1, D_00AE1AE0);
    D_007FF15C = func_00688945(1, D_00AE1AE0);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_007FF164 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FF158, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454 && D_007FF158) {
        local_4i->f02++;
        if (local_4i->f02 == D_007FF158->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004B2D9D ff7 func_004B2D9D */
void func_004B2D9D(void)
{
    S_004B2D9D_m4 *local_4i;

    local_4i = (S_004B2D9D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007FF168 = func_00688985(0, D_00AE1AE0);
    D_007FF16C = func_00688945(0, D_00AE1AE0);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_007FF174 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007FF168, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (D_007FF168) {
            local_4i->f02++;
            if (local_4i->f02 == D_007FF168->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}
