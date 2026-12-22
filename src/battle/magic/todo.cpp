#include "game.h"

/* @draft 0x00574A70 ff7 func_00574A70 */
void func_00574A70(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B9A710) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008A1EB0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/TODO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B9A710, local_18e);
    }
}

/* @draft 0x00574B00 ff7 func_00574B00 */
void func_00574B00(int arg0, int arg1)
{
    func_00574B15(arg0, arg1);
}

/* @draft 0x00574B15 ff7 func_00574B15 */
void func_00574B15(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_00574A70();
    func_005BFCAE(arg0, arg1, 1, (int)func_00574B79);
    D_00B99928 = 0;
    func_005BFF63(32, func_005C00A2(arg0), 308);
}

/* @draft 0x00574B79 ff7 func_00574B79 */
void func_00574B79(int arg0)
{
    S_00574B79_m8 *local_8a;
    int local_4i;

    local_8a = (S_00574B79_m8 *)(func_005BEBC0((int)func_00574C37) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_4i = D_00BD2828[arg0].f12 + 224;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_8a->f0C = local_4i;
    local_8a->f0E = local_8a->f0C * 2;
    local_8a->f10 = -(local_8a->f06 * 2);
    local_8a->f14 = (local_4i << 12) / 450;
    local_8a->f18 = arg0;
}

/* @draft 0x00574C37 ff7 func_00574C37 */
void func_00574C37(void)
{
    S_00574C37_m18 *local_18;
    S_00574C37_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int unused_4m;

    if (D_00DB2454) {
    } else {
        local_18 = (S_00574C37_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_18->f02 > 1 && local_18->f02 < 28) {
            local_Cg = D_00B99928;
            local_14g = (S_00574C37_m14 *)(func_005BEBC0((int)func_00574DE1) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f18 = local_Cg;
            for (local_8g = 0; local_8g < 4; local_8g++) {
                local_10e = rand() % 0x1000 + 0x800;
                D_00B99930[local_Cg].f00 = local_18->f04 + rand() % local_18->f0E - local_18->f0C;
                D_00B99930[local_Cg].f02 = -(rand() % local_18->f10);
                D_00B99930[local_Cg].f04 = local_18->f08 + rand() % local_18->f0E - local_18->f0C;
                D_00B99930[local_Cg].f06 = local_18->f14 * local_10e >> 12;
                local_Cg++;
                if (local_Cg >= 444) {
                    local_Cg = 0;
                }
            }
            D_00B99928 = local_Cg;
        }
        if (local_18->f02 == 12) {
            func_005C00C8(local_18->f18);
        }
        if (local_18->f02 >= 40) {
            local_18->f00 = 0xffff;
        }
        local_18->f02++;
    }
}

/* @draft 0x00574DE1 ff7 func_00574DE1 */
void func_00574DE1(void)
{
    S_00574DE1_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00574DE1_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A1EC8 = func_00688985(0, D_00B9A710);
    D_008A1ECC = func_00688945(0, D_00B9A710);
    D_008A1ED4 = local_Cb->f02;
    local_8 = local_Cb->f18;
    for (local_4i = 0; local_4i < 4; local_4i++) {
        func_005D2AB4((P_009E5084 *)((int)&D_00B99930[0].f00 + local_8 * 8), D_00B99930[local_8].f06, -(D_00B99930[local_8].f06 >> 2));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A1EC8, D_00BD27D8 + 112, 12, D_00C10118);
        local_8++;
        if (local_8 >= 444) {
            local_8 = 0;
        }
    }
    if (local_Cb->f02 >= 11) {
        local_Cb->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_Cb->f02++;
    }
}
