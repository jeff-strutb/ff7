#include "game.h"

/* @draft 0x00552960 ff7 func_00552960 */
void func_00552960(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B6075C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_0089D200;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/JIBAKU1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B6075C, local_18e);
    }
}

/* @draft 0x005529F0 ff7 func_005529F0 */
void func_005529F0(int arg0, int arg1)
{
    func_00552960();
    func_005BFCAE(arg0, arg1, 4, (int)func_00552A22);
    func_00430CA2(124, arg1, 0);
}

/* @draft 0x00552A22 ff7 func_00552A22 */
void func_00552A22(s16 arg0, int arg1)
{
    S_00552A22_m4 *local_4i;

    local_4i = (S_00552A22_m4 *)(func_005BEBC0((int)func_00552A74) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f14 = arg0;
}

/* @draft 0x00552A74 ff7 func_00552A74 */
void func_00552A74(void)
{
    S_00552A74_m14 *local_14i;
    int unused_10o[2];
    S_00552A74_m8 *local_8e;
    int unused_4m;

    local_8e = (S_00552A74_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_8e->f02 >= 0 && local_8e->f02 < 10) {
            local_14i = (S_00552A74_m14 *)(func_005BEBC0((int)func_00552B84) * 32 + (int)&D_00BECDC8[0].f00);
            local_14i->f04 = local_8e->f04 + rand() % 1000 + (-500);
            local_14i->f06 = local_8e->f06 + rand() % 1000 + (-500);
            local_14i->f08 = local_8e->f08 + rand() % 1000 + (-500);
        }
        if (!local_8e->f02) {
            func_005C00C8(local_8e->f14);
        }
        local_8e->f02++;
        if (local_8e->f02 == 20) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x00552B84 ff7 func_00552B84 */
void func_00552B84(void)
{
    S_00552B84_m4 *local_4i;

    local_4i = (S_00552B84_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D218 = func_00688985(0, D_00B6075C);
    D_0089D21C = func_00688945(0, D_00B6075C);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089D224 = local_4i->f02;
    D_00B60758 = func_005D1F6B((S_005D1F6B_8 *)&D_0089D218, D_00BD27D8 + 112, 12, D_00B60758);
    if (D_00DB2454) {
    } else if (D_0089D218) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089D218->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
