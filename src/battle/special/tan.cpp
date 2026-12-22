#include "game.h"

/* @draft 0x0055C320 ff7 func_0055C320 */
void func_0055C320(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B645B8) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089E550;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/tan", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B645B8, local_18e);
    }
}

/* @draft 0x0055C3B0 ff7 func_0055C3B0 */
void func_0055C3B0(int arg0, int arg1)
{
    func_0055C320();
    func_005BFCAE(arg0, arg1, 4, (int)func_0055C3E2);
    func_00430CA2(102, arg1, 64);
}

/* @draft 0x0055C3E2 ff7 func_0055C3E2 */
void func_0055C3E2(int arg0, int arg1)
{
    S_0055C3E2_mC *local_Cb;
    s16 local_8[2];
    s16 local_4i;

    local_Cb = (S_0055C3E2_mC *)(func_005BEBC0((int)func_0055C4AB) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_Cb + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8);
    local_Cb->f0C = (local_8[0] - local_Cb->f04) / 12;
    local_Cb->f0E = (local_8[1] - local_Cb->f06) / 12;
    local_Cb->f10 = (local_4i - local_Cb->f08) / 12;
    local_Cb->f18 = arg0;
}

/* @draft 0x0055C4AB ff7 func_0055C4AB */
void func_0055C4AB(void)
{
    S_0055C4AB_m10 *local_10i;
    int unused_Ch;
    s16 local_8e;
    S_0055C4AB_m4 *local_4i;

    local_4i = (S_0055C4AB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (local_4i->f02 < 3) {
        for (local_8e = 0; local_8e < 2; local_8e++) {
            local_10i = (S_0055C4AB_m10 *)(func_005BEBC0((int)func_0055C7B1) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f04 = local_4i->f04 - local_4i->f0C / 2 * local_8e;
            local_10i->f06 = local_4i->f06 - local_4i->f0E / 2 * local_8e;
            local_10i->f08 = local_4i->f08 - local_4i->f10 / 2 * local_8e;
            local_10i->f0C = local_4i->f0C;
            local_10i->f0E = local_4i->f0E;
            local_10i->f10 = local_4i->f10;
            local_10i->f14 = local_4i->f02 * 2 + local_8e;
        }
    }
    if (local_4i->f02 == 12) {
        func_005C00C8(local_4i->f18);
    }
    if (local_4i->f02 > 10 && local_4i->f02 < 20) {
        local_10i = (S_0055C4AB_m10 *)(func_005BEBC0((int)func_0055C6E7) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(local_4i->f18, D_00BD2828[D_00BEE490].f2B, (P_00BADF18 *)((int)local_10i + 4));
        local_10i->f04 += rand() % 800 - 400;
        local_10i->f06 += rand() % 800 - 400;
        local_10i->f08 += rand() % 800 - 400;
    }
    local_4i->f02++;
    if (local_4i->f02 == 40) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0055C6E7 ff7 func_0055C6E7 */
void func_0055C6E7(void)
{
    S_0055C6E7_m4 *local_4i;

    local_4i = (S_0055C6E7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E57C = func_00688945(1, D_00B645B8);
    D_0089E578 = func_00688985(1, D_00B645B8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1c00, 0);
    D_0089E584 = local_4i->f02;
    D_00B645B4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089E578, D_00BD27D8 + 112, 12, D_00B645B4);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == D_0089E578->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055C7B1 ff7 func_0055C7B1 */
void func_0055C7B1(void)
{
    S_0055C7B1_m4 *local_4i;

    local_4i = (S_0055C7B1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E58C = func_00688945(0, D_00B645B8);
    D_0089E588 = func_00688985(0, D_00B645B8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), D_0089E598[local_4i->f14], 0);
    D_00B645B4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089E588, D_00BD27D8 + 112, 12, D_00B645B4);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 12) {
            local_4i->f00 = 0xffff;
        }
    }
}
