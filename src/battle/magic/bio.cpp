#include "game.h"

/* @draft 0x005A6610 ff7 func_005A6610 */
void func_005A6610(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC71F4) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008E7DE8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/BIO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC71F4, local_18e);
    }
}

/* @draft 0x005A66A0 ff7 func_005A66A0 */
void func_005A66A0(int arg0, int arg1)
{
    func_005A6610();
    func_005BFCAE(arg0, arg1, 0, (int)func_005A66DA);
    func_005BFF63(32, func_005C00A2(arg0), 63);
}

/* @draft 0x005A66DA ff7 func_005A66DA */
void func_005A66DA(int arg0, s16 arg1)
{
    S_005A66DA_m4 *local_4i;

    local_4i = (S_005A66DA_m4 *)(func_005BEBC0((int)func_005A6737) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
}

/* @draft 0x005A6737 ff7 func_005A6737 */
void func_005A6737(void)
{
    S_005A6737_m8 *local_8a;
    S_005A6737_m4 *local_4i;

    local_4i = (S_005A6737_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 >= 0 && (local_4i->f02 < 15 && !(local_4i->f02 % 4))) {
            local_8a = (S_005A6737_m8 *)(func_005BEBC0((int)func_005A6951) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f08 = local_4i->f08 + rand() % 1000 + (-500);
            local_8a->f0A = 0;
            local_8a->f0C = local_4i->f0C + rand() % 1000 + (-500);
            local_8a->f10 = rand() % 0x500 + 0x1000;
            local_8a->f12 = rand() % 90 + 60;
        }
        if (local_4i->f02 >= 0 && (local_4i->f02 < 15 && !(local_4i->f02 % 2))) {
            local_8a = (S_005A6737_m8 *)(func_005BEBC0((int)func_005A6A8E) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f08 = local_4i->f08 + rand() % 800 + (-400);
            local_8a->f0A = local_4i->f0A + rand() % 800 + (-400);
            local_8a->f0C = local_4i->f0C + rand() % 800 + (-400);
            local_8a->f10 = rand() % 0x900 + 0x700;
        }
        if (local_4i->f02 == 15) {
            func_005C00C8(local_4i->f04);
        }
        if (local_4i->f02 == 15) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005A6951 ff7 func_005A6951 */
void func_005A6951(void)
{
    S_005A6951_m8 *local_8a;
    int local_4i;

    local_8a = (S_005A6951_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E7E10 = func_00688985(0, D_00BC71F4);
    D_008E7E14 = func_00688945(0, D_00BC71F4);
    local_4i = local_8a->f02;
    if (local_4i < 10) {
        D_008E7E18 = 0x2c808080;
    } else {
        local_4i -= 10;
        if (local_4i < 10) {
            D_008E7E1B = 46;
            D_008E7E1A = local_4i * -128 / 10 + 128;
            D_008E7E19 = D_008E7E1A;
            *(u8 *)&D_008E7E18 = D_008E7E19;
        } else {
            local_8a->f00 = 0xffff;
            return;
        }
    }
    D_008E7E1C = local_8a->f02 % 7;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 8), local_8a->f10, 0);
    D_00BC71F0 = func_005D1F6B((S_005D1F6B_8 *)&D_008E7E10, D_00BD27D8 + 112, 12, D_00BC71F0);
    if (!D_00DB2454) {
        local_8a->f02++;
        local_8a->f0A -= local_8a->f12;
    }
}

/* @draft 0x005A6A8E ff7 func_005A6A8E */
void func_005A6A8E(void)
{
    S_005A6A8E_m4 *local_4i;

    local_4i = (S_005A6A8E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008E7E20 = func_00688985(1, D_00BC71F4);
    D_008E7E24 = func_00688945(1, D_00BC71F4);
    D_008E7E2C = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 8), local_4i->f10, 0);
    D_00BC71F0 = func_005D1F6B((S_005D1F6B_8 *)&D_008E7E20, D_00BD27D8 + 112, 12, D_00BC71F0);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 6) {
            local_4i->f00 = 0xffff;
        }
    }
}
