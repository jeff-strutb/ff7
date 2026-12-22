#include "game.h"

/* @draft 0x005AFEE0 ff7 func_005AFEE0 */
void func_005AFEE0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BCE044) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008E9688;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KEMU1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BCE044, local_18e);
    }
}

/* @draft 0x005AFF70 ff7 func_005AFF70 */
void func_005AFF70(int arg0, int arg1)
{
    func_005AFEE0();
    func_005BFCAE(arg0, arg1, 4, (int)func_005AFFB6);
    func_005BFF63(32, func_005C0035((P_009E5084 *)(arg1 * 0x1aec + (int)&D_00BD2828[0].f166)), 49);
}

/* @draft 0x005AFFB6 ff7 func_005AFFB6 */
void func_005AFFB6(int arg0, int arg1)
{
    S_005AFFB6_mC *local_Cb;
    s16 local_8[2];
    s16 local_4i;

    local_Cb = (S_005AFFB6_mC *)(func_005BEBC0((int)func_005B0082) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_Cb + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8);
    local_Cb->f0C = (local_8[0] - local_Cb->f04) / 16;
    local_Cb->f0E = (local_8[1] - local_Cb->f06) / 16;
    local_Cb->f10 = (local_4i - local_Cb->f08) / 16;
    local_Cb->f16 = arg0;
}

/* @draft 0x005B0082 ff7 func_005B0082 */
void func_005B0082(void)
{
    S_005B0082_mC *local_Cb;
    int unused_8g;
    S_005B0082_m4 *local_4i;

    local_4i = (S_005B0082_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_4i->f04 += local_4i->f0C;
    local_4i->f06 += local_4i->f0E;
    local_4i->f08 += local_4i->f10;
    local_Cb = (S_005B0082_mC *)(func_005BEBC0((int)func_005B016D) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
    local_Cb->f14 = 0x2000;
    local_4i->f02++;
    if (local_4i->f02 >= 16) {
        func_00438BA6(local_4i->f16, 50);
        func_005C00C8(local_4i->f16);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005B016D ff7 func_005B016D */
void func_005B016D(void)
{
    S_005B016D_m4 *local_4i;

    local_4i = (S_005B016D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E96A0 = func_00688985(0, D_00BCE044);
    D_008E96A4 = func_00688945(0, D_00BCE044);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_008E96AC = local_4i->f02;
    D_00BCE040 = func_005D1F6B((S_005D1F6B_8 *)&D_008E96A0, D_00BD27D8 + 112, 12, D_00BCE040);
    if (!D_00DB2454 && D_008E96A0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008E96A0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
