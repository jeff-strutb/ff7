#include "game.h"

/* @draft 0x0052CAB0 ff7 func_0052CAB0 */
void func_0052CAB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B4FB14) {
        local_E4o = 18;
        local_4i = (S_00428FFC_mC *)D_008959C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KOUDAN1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4FB14, local_18e);
    }
}

/* @draft 0x0052CB40 ff7 func_0052CB40 */
void func_0052CB40(int arg0, int arg1)
{
    func_0052CB55(arg0, arg1);
}

/* @draft 0x0052CB55 ff7 func_0052CB55 */
void func_0052CB55(int arg0, int arg1)
{
    func_0052CAB0();
    func_005BFCAE(arg0, arg1, 4, (int)func_0052CB8A);
    func_00430CA2(392, arg1, 64);
}

/* @draft 0x0052CB8A ff7 func_0052CB8A */
void func_0052CB8A(int arg0, int arg1)
{
    S_0052CB8A_m4 *local_4i;

    local_4i = (S_0052CB8A_m4 *)(func_005BEBC0((int)func_0052CC00) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0052CC00 ff7 func_0052CC00 */
void func_0052CC00(void)
{
    int unused_54c[11];
    S_0052CC00_m28 *local_28f;
    int unused_24p;
    s16 local_20c;
    int unused_1Cn[2];
    S_0052CC00_m14 *local_14o;
    int unused_10g[4];

    local_14o = (S_0052CC00_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_14o->f02) {
            local_28f = (S_0052CC00_m28 *)(func_005BEBC0((int)func_0052CF80) * 32 + (int)&D_00BECDC8[0].f00);
            local_28f->f04 = local_14o->f04;
            local_28f->f06 = local_14o->f06;
            local_28f->f08 = local_14o->f08;
            local_28f->f0C = (local_14o->f0C - local_14o->f04) / 20;
            local_28f->f0E = (local_14o->f0E - local_14o->f06) / 20;
            local_28f->f10 = (local_14o->f10 - local_14o->f08) / 20;
        }
        if (local_14o->f02 == 20) {
            func_005C00C8(local_14o->f1C);
            local_28f = (S_0052CC00_m28 *)(func_005BEBC0((int)D_0052D697) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_14o->f1C, D_00BD2828[local_14o->f1C].f2B, (P_00BADF18 *)((int)local_28f + 4));
            func_00430CA2(393, local_14o->f1C, 64);
        }
        if (local_14o->f02 > 18 && local_14o->f02 < 28) {
            for (local_20c = 0; local_20c < 3; local_20c++) {
                local_28f = (S_0052CC00_m28 *)(func_005BEBC0((int)func_0052CE85) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_14o->f1C, D_00BD2828[local_14o->f1C].f2B, (P_00BADF18 *)((int)local_28f + 4));
                local_28f->f04 += rand() % 0x640 - 800;
                local_28f->f06 += rand() % 0x640 - 800;
                local_28f->f08 += rand() % 0x640 - 800;
                local_28f->f1A = local_20c;
            }
        }
        local_14o->f02++;
        if (local_14o->f02 == 40) {
            local_14o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0052CE85 ff7 func_0052CE85 */
void func_0052CE85(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_0052CE85_m4 *local_4i;

    local_4i = (S_0052CE85_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = 15;
    local_Cd = 16;
    local_8e = 17;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00895B3C = local_4i->f02;
    D_00895B30 = func_00688985(*(int *)((char *)&local_10i + local_4i->f1A * 4), D_00B4FB14);
    D_00895B34 = func_00688945(*(int *)((char *)&local_10i + local_4i->f1A * 4), D_00B4FB14);
    D_00B4FB10 = func_005D1F6B((S_005D1F6B_8 *)&D_00895B30, D_00BD27D8 + 112, 12, D_00B4FB10);
    if (!D_00DB2454 && D_00895B30) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00895B30->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @todo 0x0052CF80 ff7 func_0052CF80: more than one return */
