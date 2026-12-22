#include "game.h"

/* @draft 0x005B5690 ff7 func_005B5690 */
void func_005B5690(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD242C) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_008F37D0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/GRAV1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD242C, local_18e);
    }
}

/* @draft 0x005B5720 ff7 func_005B5720 */
void func_005B5720(int arg0, int arg1)
{
    func_005B5690();
    func_005BFCAE(arg0, arg1, 8, (int)func_005B5741);
}

/* @draft 0x005B5741 ff7 func_005B5741 */
void func_005B5741(int arg0, int arg1)
{
    S_005B5741_m4 *local_4i;

    local_4i = (S_005B5741_m4 *)(func_005BEBC0((int)func_005B5839) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f0C = (local_4i->f0C - local_4i->f04) / 24;
    local_4i->f0E = (local_4i->f0E - local_4i->f06) / 24;
    local_4i->f10 = (local_4i->f10 - local_4i->f08) / 24;
    local_4i->f18 = arg0;
    func_005BFF63(32, func_005C0035((P_009E5084 *)(arg1 * 0x1aec + (int)&D_00BD2828[0].f166)), 80);
}

/* @draft 0x005B5839 ff7 func_005B5839 */
void func_005B5839(void)
{
    S_005B5839_mC *local_Cb;
    int unused_8g;
    S_005B5839_m4 *local_4i;

    local_4i = (S_005B5839_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_Cb = (S_005B5839_mC *)(func_005BEBC0((int)func_005B5A8E) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
    local_Cb->f02 = 2;
    local_4i->f04 += local_4i->f0C;
    local_4i->f06 += local_4i->f0E;
    local_4i->f08 += local_4i->f10;
    local_Cb = (S_005B5839_mC *)(func_005BEBC0((int)func_005B5A8E) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
    local_Cb->f02 = 1;
    local_4i->f04 += local_4i->f0C;
    local_4i->f06 += local_4i->f0E;
    local_4i->f08 += local_4i->f10;
    local_Cb = (S_005B5839_mC *)(func_005BEBC0((int)func_005B5A8E) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
    local_4i->f04 += local_4i->f0C;
    local_4i->f06 += local_4i->f0E;
    local_4i->f08 += local_4i->f10;
    local_4i->f02++;
    if (local_4i->f02 >= 8) {
        local_Cb = (S_005B5839_mC *)(func_005BEBC0((int)func_005B5C51) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
        local_Cb = (S_005B5839_mC *)(func_005BEBC0((int)func_005B5B5C) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_4i + 4);
        local_Cb->f14 = 512;
        local_Cb->f16 = 720;
        func_005C00C8(local_4i->f18);
        func_005BFF63(32, func_005C0035((P_009E5084 *)(local_4i->f18 * 0x1aec + (int)&D_00BD2828[0].f166)), 30);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x005B5A8E ff7 func_005B5A8E */
void func_005B5A8E(void)
{
    S_00663133_8 *local_8a;
    S_005B5A8E_m4 *local_4i;

    local_4i = (S_005B5A8E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3838 = func_00688985(0, D_00BD242C);
    D_008F383C = func_00688945(0, D_00BD242C);
    D_008F3844 = local_4i->f02;
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x800, 0);
    if (local_8a->f1A > 0) {
        D_00BD2428 = func_005D1F6B((S_005D1F6B_8 *)&D_008F3838, D_00BD27D8 + 112, 12, D_00BD2428);
    }
    if (!D_00DB2454) {
        local_4i->f02 += 3;
        if (local_4i->f02 >= 5) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B5B5C ff7 func_005B5B5C */
void func_005B5B5C(void)
{
    S_00663133_8 *local_8a;
    S_005B5B5C_m4 *local_4i;

    local_4i = (S_005B5B5C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3848 = func_00688985(1, D_00BD242C);
    D_008F384C = func_00688945(1, D_00BD242C);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, -(local_4i->f14 >> 4));
    if (local_8a->f1A > 0) {
        D_00BD2428 = func_005D1F6B((S_005D1F6B_8 *)&D_008F3848, D_00BD27D8 + 112, 12, D_00BD2428);
    }
    if (!D_00DB2454) {
        local_4i->f14 += local_4i->f16;
        local_4i->f16 -= 40;
        local_4i->f02++;
        if (local_4i->f02 >= 36) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005B5C51 ff7 func_005B5C51 */
void func_005B5C51(void)
{
    S_005B5C51_m4 *local_4i;

    local_4i = (S_005B5C51_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008F3864 = local_4i->f02 % 12;
    D_008F3858 = func_00688985(2, D_00BD242C);
    D_008F385C = func_00688945(2, D_00BD242C);
    if (D_008F3858) {
        D_008F3858->f20 = func_00688945(2, D_00BD242C);
        *(int *)((char *)D_008F3858 + 36) = (int)func_00688945(3, D_00BD242C);
        *(int *)((char *)D_008F3858 + 40) = (int)func_00688945(4, D_00BD242C);
    }
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, -200);
    D_00BD2428 = func_005D1F6B((S_005D1F6B_8 *)&D_008F3858, D_00BD27D8 + 112, 12, D_00BD2428);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 36) {
            local_4i->f00 = 0xffff;
        }
    }
}
