#include "game.h"

/* @draft 0x00465810 ff7 func_00465810 */
void func_00465810(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A330A8) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007E32E0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("ITEM/KEMURI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A330A8, local_18e);
    }
}

/* @draft 0x004658A0 ff7 func_004658A0 */
void func_004658A0(int arg0, int arg1)
{
    func_00465810();
    func_004658BA(arg0, arg1);
}

/* @draft 0x004658BA ff7 func_004658BA */
void func_004658BA(int arg0, int arg1)
{
    func_005BEBC0((int)func_004658DD);
    func_005BFF63(32, 64, 609);
}

/* @draft 0x004658DD ff7 func_004658DD */
void func_004658DD(void)
{
    S_004658DD_mC *local_Cb;
    int local_8;
    S_004658DD_m4 *local_4i;

    local_4i = (S_004658DD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 30) {
            for (local_8 = 0; local_8 < 7; local_8++) {
                local_Cb = (S_004658DD_mC *)(func_005BEBC0((int)func_00465999) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cb->f04 = rand() % 320 - 160;
                local_Cb->f06 = rand() % 92 - 120;
            }
        } else {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x00465999 ff7 func_00465999 */
void func_00465999(void)
{
    S_00465999_m4 *local_4i;

    local_4i = (S_00465999_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3318 = func_00688985(0, D_00A330A8);
    D_007E331C = func_00688945(0, D_00A330A8);
    D_007E330A = local_4i->f04 * 4;
    D_007E330E = local_4i->f06 * 4;
    D_007E3312 = func_006615D2() * 4;
    func_00663133((S_00663133_8 *)D_007E32F8);
    func_006631C7((S_00660E0B_8 *)D_007E32F8);
    D_007E3324 = local_4i->f02;
    D_00A330A4 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3318, D_00BD27D8 + 0x4084, 0, D_00A330A4);
    if (!D_00DB2454 && D_007E3318) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007E3318->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
