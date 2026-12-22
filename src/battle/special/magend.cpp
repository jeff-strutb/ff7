#include "game.h"

/* @draft 0x00456FB0 ff7 func_00456FB0 */
void func_00456FB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A2A140) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007D91A8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/MAGEND", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A2A140, local_18e);
    }
}

/* @draft 0x00457040 ff7 func_00457040 */
void func_00457040(int arg0, int arg1)
{
    D_00A2A13C = 0;
    func_0045705E(arg0, arg1);
}

/* @draft 0x0045705E ff7 func_0045705E */
void func_0045705E(int arg0, int arg1)
{
    func_00456FB0();
    func_005BFCAE(arg0, arg1, 4, (int)func_0045707F);
}

/* @draft 0x0045707F ff7 func_0045707F */
void func_0045707F(s16 arg0, s16 arg1)
{
    S_0045707F_m4 *local_4i;

    local_4i = (S_0045707F_m4 *)(func_005BEBC0((int)func_004570B8) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f1C = arg0;
    local_4i->f1E = arg1;
}

/* @draft 0x004570B8 ff7 func_004570B8 */
void func_004570B8(void)
{
    s16 local_38j[2];
    s16 local_34i;
    int local_30g[2];
    int local_28e[4];
    int local_18c[2];
    int local_10a[2];
    S_004570B8_m8 *local_8g;
    S_004570B8_m4 *local_4i;

    local_4i = (S_004570B8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (local_4i->f02 < 56) {
        local_8g = (S_004570B8_m8 *)(func_005BEBC0((int)func_00457266) * 32 + (int)&D_00BECDC8[0].f00);
        func_005D2D70(local_4i->f1E, D_00BD2828[local_4i->f1E].f2B, (P_00BADF18 *)((int)local_8g + 4));
        local_8g->f04 += rand() % 200 - 100;
        local_8g->f06 += rand() % 200 - 100;
        local_8g->f08 += rand() % 200 - 100;
        local_38j[0] = rand() % 500 + 350;
        local_38j[1] = rand() % 500 - 250;
        local_34i = 0;
        func_00662598((P_009E5084 *)(int)local_38j, (S_005D2B8F_C *)(int)local_28e);
        *(int *)((char *)local_10a + 2) = 0;
        *(int *)((char *)local_18c + 6) = *(int *)((char *)local_10a + 2);
        *(int *)((char *)local_18c + 2) = *(int *)((char *)local_18c + 6);
        func_00663133((S_00663133_8 *)(int)local_28e);
        func_006631C7((S_00660E0B_8 *)(int)local_28e);
        func_00662A63((P_009E5084 *)D_007D91D0, (S_00662A63_C *)((int)local_8g + 12), (int *)(int)local_30g);
    }
    local_4i->f02++;
    if (local_4i->f02 == 56) {
        func_005C00C8(local_4i->f1C);
        D_00A2A13C = 1;
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00457266 ff7 func_00457266 */
void func_00457266(void)
{
    S_00457266_m4 *local_4i;

    local_4i = (S_00457266_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D91C0 = func_00688985(0, D_00A2A140);
    D_007D91C4 = func_00688945(0, D_00A2A140);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 512, 0);
    D_00A2A138 = func_005D1F6B((S_005D1F6B_8 *)&D_007D91C0, D_00BD27D8 + 112, 12, D_00A2A138);
    if (D_00DB2454) {
    } else {
        local_4i->f0E += 3;
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        if (local_4i->f06 > 0 || D_00A2A13C == 1) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}
