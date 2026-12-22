#include "game.h"

/* @draft 0x00519060 ff7 func_00519060 */
void func_00519060(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4BE78) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008909F8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/korosi", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4BE78, local_18e);
    }
}

/* @draft 0x005190F0 ff7 func_005190F0 */
void func_005190F0(int arg0, int arg1)
{
    func_00519060();
    func_0051910A(arg0, arg1);
}

/* @draft 0x0051910A ff7 func_0051910A */
void func_0051910A(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B4BE50 = local_4i;
            }
        }
    }
    func_005BEBC0((int)func_00519194);
    D_00B4BE54 = 1;
}

/* @draft 0x00519194 ff7 func_00519194 */
void func_00519194(void)
{
    S_00519194_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00519194_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb->f00 = 0xffff;
    local_Cb = (S_00519194_mC *)(func_005BEBC0((int)func_005192A6) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B4BE50, D_00BD2828[D_00B4BE50].f2B, (P_00BADF18 *)((int)local_Cb + 4));
    local_4i = D_00BD2828[D_00B4BE50].f12 + 224;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_Cb->f0C = local_4i;
    local_Cb->f0E = local_4i * 2;
    local_Cb->f10 = -(local_Cb->f06 >> 1);
    local_Cb->f12 = local_Cb->f10 * 2;
    local_Cb->f14 = 0;
    for (local_8 = 0; local_8 < 3; local_8++) {
        func_00663370((P_00A21A58 *)(local_8 * 16 + (int)&D_00890A30[0].f00), (P_00A21A58 *)(local_8 * 16 + (int)&D_00890A30[0].f00));
    }
}

/* @draft 0x005192A6 ff7 func_005192A6 */
void func_005192A6(void)
{
    S_005192A6_m4C *local_4Cm;
    S_005192A6_m48 *local_48g;
    s16 local_44h[2];
    s16 local_40f;
    int local_3Cg;
    int local_38d;
    int local_34b;
    int unused_30m;
    int local_2Cd;
    int local_28n;
    int local_24o[4];
    int local_14[4];
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_4Cm = (S_005192A6_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_4Cm->f02 == 2 || (local_4Cm->f02 == 6 || local_4Cm->f02 == 9)) {
            if (D_00B4BE54) {
                local_3Cg = D_00BE3808 - local_4Cm->f04;
                local_38d = 0;
                local_34b = D_00BE380C - local_4Cm->f08;
                func_00663370((P_00A21A58 *)(int)&local_3Cg, (P_00A21A58 *)(int)local_14);
                local_4i = func_005D31B0((P_00A97BB4 *)D_00890A20, (P_00A97BB4 *)(int)local_14, (P_00A21A58 *)(int)local_24o);
                func_005D3261(local_4i, (S_005D3261_C *)D_00B4BE58, (S_005D3261_10 *)(int)local_24o);
                D_00B4BE54 = 0;
            }
            local_48g = (S_005192A6_m48 *)(func_005BEBC0((int)func_005196C4) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_48g + 4) = *(Block8 *)((char *)local_4Cm + 4);
            local_28n = rand() % (local_4Cm->f0C >> 1) + (local_4Cm->f0C >> 1);
            local_44h[0] = D_00890A30[local_4Cm->f14].f00 * local_28n >> 12;
            local_44h[1] = D_00890A30[local_4Cm->f14].f04 * local_28n >> 12;
            local_40f = 0;
            func_006617FF((S_005D2B8F_C *)D_00B4BE58, (P_009E5084 *)(int)local_44h, (P_00BADF18 *)(int)local_44h);
            local_48g->f04 += local_44h[0];
            local_48g->f06 += local_44h[1];
            local_48g->f08 += local_40f;
            local_28n = rand() % 0x800 + 0xa00;
            local_2Cd = (local_4Cm->f0C << 12) / 350;
            local_48g->f0C = local_2Cd * local_28n >> 12;
            local_4Cm->f14++;
        }
        if (local_4Cm->f02 == 2) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4Cm + 4)), 421);
        }
        if (local_4Cm->f02 == 12) {
            local_48g = (S_005192A6_m48 *)(func_005BEBC0((int)func_0051959A) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_48g + 4) = *(Block8 *)((char *)local_4Cm + 4);
            local_48g->f0C = (local_4Cm->f0C << 12) / 800;
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4Cm + 4)), 420);
        }
        if (local_4Cm->f02 == 35) {
            func_005C00C8(D_00B4BE50);
            func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4Cm + 4)), 424);
        }
        if (local_4Cm->f02 >= 40) {
            local_4Cm->f00 = 0xffff;
        }
        local_4Cm->f02++;
    }
}

/* @draft 0x0051959A ff7 func_0051959A */
void func_0051959A(void)
{
    S_0051959A_mC *local_Cb;
    S_00663133_8 *local_8;
    u8 local_4i;

    local_Cb = (S_0051959A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_Cb->f02 < 6) {
        local_4i = local_Cb->f02 * 16;
    } else if (local_Cb->f02 >= 17) {
        local_4i = 96 - (local_Cb->f02 - 17) * 12;
    } else {
        local_4i = 96;
    }
    D_00890A6A = local_4i;
    D_00890A69 = D_00890A6A;
    D_00890A68 = D_00890A69;
    D_00890A60 = func_00688985(1, D_00B4BE78);
    D_00890A64 = func_00688945(1, D_00B4BE78);
    local_8 = func_005D2AB4((P_009E5084 *)((int)local_Cb + 4), local_Cb->f0C, -(local_Cb->f0C >> 2));
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00890A60, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_Cb->f02 >= 25) {
        local_Cb->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_Cb->f02++;
    }
}

/* @draft 0x005196C4 ff7 func_005196C4 */
void func_005196C4(void)
{
    S_005196C4_m4 *local_4i;

    local_4i = (S_005196C4_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00890A7C = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f0C, -(local_4i->f0C >> 2));
    D_00890A70 = func_00688985(0, D_00B4BE78);
    D_00890A74 = func_00688945(0, D_00B4BE78);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00890A70, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 11) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}
