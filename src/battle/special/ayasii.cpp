#include "game.h"

/* @draft 0x00531F50 ff7 func_00531F50 */
void func_00531F50(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5317C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_00897120;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/ayasii", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5317C, local_18e);
    }
}

/* @draft 0x00531FE0 ff7 func_00531FE0 */
void func_00531FE0(int arg0, int arg1)
{
    func_00531F50();
    func_00531FFA(arg0, arg1);
}

/* @draft 0x00531FFA ff7 func_00531FFA */
void func_00531FFA(int arg0, int arg1)
{
    func_005BEBC0((int)func_0053203A);
    D_00B53178 = arg0;
    D_00B52390 = 0;
    func_005BFF63(32, func_005C00A2(arg0), 162);
}

/* @draft 0x0053203A ff7 func_0053203A */
void func_0053203A(void)
{
    S_0053203A_m4 *local_4i;

    local_4i = (S_0053203A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_0053203A_m4 *)(func_005BEBC0((int)func_005320F8) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B53178, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 = 0xfac0;
    local_4i->f0C = 0x8c0;
    local_4i->f0E = local_4i->f0C * 2;
    local_4i->f10 = -(local_4i->f06 >> 1);
    local_4i->f12 = local_4i->f10 * 2 + local_4i->f10;
    local_4i->f10 += local_4i->f10;
    local_4i->f14 = 0x27d2;
}

/* @draft 0x005320F8 ff7 func_005320F8 */
void func_005320F8(void)
{
    S_005320F8_m18 *local_18;
    S_005320F8_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_18 = (S_005320F8_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_18->f02 > 1 && local_18->f02 < 33) {
            local_8g = D_00B52390;
            local_14g = (S_005320F8_m14 *)(func_005BEBC0((int)func_005322ED) * 32 + (int)&D_00BECDC8[0].f00);
            local_14g->f18 = local_8g;
            for (local_4i = 0; local_4i < 4; local_4i++) {
                local_Cg = rand() % 0x1000 + 0x800;
                D_00B52398[local_8g].f00 = local_18->f04 + rand() % local_18->f0E - local_18->f0C;
                D_00B52398[local_8g].f02 = local_18->f06 - rand() % local_18->f12 + local_18->f10;
                D_00B52398[local_8g].f04 = local_18->f08 + rand() % local_18->f0E - local_18->f0C;
                local_10e = local_18->f14 * local_Cg >> 12;
                D_00B52398[local_8g].f08 = local_10e;
                local_8g++;
                if (local_8g >= 222) {
                    local_8g = 0;
                }
            }
            D_00B52390 = local_8g;
        }
        if (local_18->f02 == 40) {
            for (local_4i = 0; local_4i < 10; local_4i++) {
                if (D_00B53178 & 1 << local_4i) {
                    func_005C00C8(local_4i);
                }
            }
        }
        if (local_18->f02 >= 48) {
            local_18->f00 = 0xffff;
        }
        local_18->f02++;
    }
}

/* @draft 0x005322ED ff7 func_005322ED */
void func_005322ED(void)
{
    S_005322ED_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_005322ED_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00897144 = local_Cb->f02;
    local_8 = local_Cb->f18;
    D_00897138 = func_00688985(0, D_00B5317C);
    D_0089713C = func_00688945(0, D_00B5317C);
    for (local_4i = 0; local_4i < 4; local_4i++) {
        func_005D2AB4((P_009E5084 *)(local_8 * 16 + (int)&D_00B52398[0].f00), D_00B52398[local_8].f08, -(D_00B52398[local_8].f08 >> 2));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00897138, D_00BD27D8 + 112, 12, D_00C10118);
        local_8++;
        if (local_8 >= 222) {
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
