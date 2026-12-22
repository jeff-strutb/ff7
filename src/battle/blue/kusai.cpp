#include "game.h"

/* @draft 0x005718B0 ff7 func_005718B0 */
void func_005718B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B9761C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008A0FD0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/kusai", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B9761C, local_18e);
    }
}

/* @draft 0x00571940 ff7 func_00571940 */
void func_00571940(int arg0, int arg1)
{
    func_005718B0();
    func_0057195A(arg0, arg1);
}

/* @draft 0x0057195A ff7 func_0057195A */
void func_0057195A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_005719B8);
    D_00B97618 = arg0;
    D_00B96830 = 0;
    func_005BFF63(32, func_005C00A2(arg0), 162);
}

/* @draft 0x005719B8 ff7 func_005719B8 */
void func_005719B8(void)
{
    S_005719B8_m4 *local_4i;

    local_4i = (S_005719B8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_005719B8_m4 *)(func_005BEBC0((int)func_00571A76) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B97618, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 = 0xfac0;
    local_4i->f0C = 0x8c0;
    local_4i->f0E = local_4i->f0C * 2;
    local_4i->f10 = -(local_4i->f06 >> 1);
    local_4i->f12 = local_4i->f10 * 2 + local_4i->f10;
    local_4i->f10 += local_4i->f10;
    local_4i->f14 = 0x27d2;
}

/* @draft 0x00571A76 ff7 func_00571A76 */
void func_00571A76(void)
{
    S_00571A76_m1C *local_1Ck;
    S_00571A76_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int unused_4m;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_00571A76_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 > 1 && local_1Ck->f02 < 33) {
            local_Ch = D_00B96830;
            local_18f = (S_00571A76_m18 *)(func_005BEBC0((int)func_00571C6B) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f18 = local_Ch;
            for (local_8g = 0; local_8g < 4; local_8g++) {
                local_10c = rand() % 0x1000 + 0x800;
                D_00B96838[local_Ch].f00 = local_1Ck->f04 + rand() % local_1Ck->f0E - local_1Ck->f0C;
                D_00B96838[local_Ch].f02 = local_1Ck->f06 - rand() % local_1Ck->f12 + local_1Ck->f10;
                D_00B96838[local_Ch].f04 = local_1Ck->f08 + rand() % local_1Ck->f0E - local_1Ck->f0C;
                local_14d = local_1Ck->f14 * local_10c >> 12;
                D_00B96838[local_Ch].f08 = local_14d;
                local_Ch++;
                if (local_Ch >= 222) {
                    local_Ch = 0;
                }
            }
            D_00B96830 = local_Ch;
        }
        if (local_1Ck->f02 == 40) {
            for (local_8g = 0; local_8g < 10; local_8g++) {
                if (D_00B97618 & 1 << local_8g) {
                    func_005C00C8(local_8g);
                }
            }
        }
        if (local_1Ck->f02 >= 48) {
            local_1Ck->f00 = 0xffff;
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x00571C6B ff7 func_00571C6B */
void func_00571C6B(void)
{
    S_00571C6B_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00571C6B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A0FF4 = local_Cb->f02;
    local_8 = local_Cb->f18;
    D_008A0FE8 = func_00688985(0, D_00B9761C);
    D_008A0FEC = func_00688945(0, D_00B9761C);
    for (local_4i = 0; local_4i < 4; local_4i++) {
        func_005D2AB4((P_009E5084 *)(local_8 * 16 + (int)&D_00B96838[0].f00), D_00B96838[local_8].f08, -(D_00B96838[local_8].f08 >> 2));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A0FE8, D_00BD27D8 + 112, 12, D_00C10118);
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
