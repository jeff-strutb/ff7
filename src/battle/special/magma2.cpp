#include "game.h"

/* @draft 0x00533890 ff7 func_00533890 */
void func_00533890(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B565D8) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_00898478;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/MAGMA2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B565D8, local_18e);
    }
}

/* @draft 0x00533920 ff7 func_00533920 */
void func_00533920(int arg0, int arg1)
{
    func_00533935(arg0, arg1);
}

/* @draft 0x00533935 ff7 func_00533935 */
void func_00533935(int arg0, int arg1)
{
    int unused_8d;
    s16 local_4i;

    D_00B565D4 = arg0;
    func_00533890();
    func_00430CA2(357, arg1, 64);
    for (local_4i = 0; local_4i < 300; local_4i++) {
        D_00B549B0[local_4i].f00 = 0;
    }
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)&D_00B549A8);
    func_005BEBC0((int)func_005339C2);
}

/* @draft 0x005339C2 ff7 func_005339C2 */
void func_005339C2(void)
{
    int local_10i;
    int unused_Ch;
    s16 local_8e;
    S_005339C2_m4 *local_4i;

    local_4i = (S_005339C2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00B565DC, 0, 0);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_10i = func_005BEBC0((int)func_00533B0E) * 32 + (int)&D_00BECDC8[0].f00;
        }
        if (local_4i->f02 < 16) {
            D_00B565DC += 8;
        }
        if (local_4i->f02 > 64) {
            D_00B565DC -= 8;
        }
        if (local_4i->f02 == 60) {
            for (local_8e = 0; local_8e < 10; local_8e++) {
                if (D_00B565D4 & 1 << local_8e) {
                    func_005C00C8(local_8e);
                }
            }
        }
        D_00BEC852 += 64 - local_4i->f02 % 2 * 128;
        local_4i->f02++;
        if (local_4i->f02 == 80) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00533B0E ff7 func_00533B0E */
void func_00533B0E(void)
{
    s16 local_1Ck;
    S_00533B0E_m18 *local_18f;
    s16 local_14d;
    s16 local_10c;
    S_00533B0E_mC *local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_Ch = (S_00533B0E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00898490 = func_00688985(0, D_00B565D8);
    D_00898494 = func_00688945(0, D_00B565D8);
    for (local_14d = 0; local_14d < 300; local_14d++) {
        if (D_00B549B0[local_14d].f00 == 1) {
            D_0089849A = 128 - D_00B549B0[local_14d].f02 * 8;
            D_00898499 = D_0089849A;
            D_00898498 = D_00898499;
            func_005D2AB4((P_009E5084 *)(local_14d * 24 + (int)D_00B549B8), D_00B549B0[local_14d].f04, 0);
            D_00B565D0 = func_005D1F6B((S_005D1F6B_8 *)&D_00898490, D_00BD27D8 + 112, 12, D_00B565D0);
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_Ch->f02 < 60) {
            for (local_14d = 0; local_14d < (60 - local_Ch->f02) / 5 + 1; local_14d++) {
                local_18f = func_00533EDA();
                if ((u32)(int)local_18f > 0) {
                    local_18f->f08 = D_00B549A8 + (func_00661FBD(local_4i) * local_8g >> 12);
                    local_18f->f0C = D_00B549AC + (func_00661FF8(local_4i) * local_8g >> 12);
                    local_18f->f0A = D_00B549AA;
                    local_4i = rand() % 0x1000;
                    local_8g = rand() % 200;
                    local_18f->f10 = func_00661FBD(local_4i) * local_8g >> 12;
                    local_18f->f14 = func_00661FF8(local_4i) * local_8g >> 12;
                    local_18f->f12 = (func_00661FF8(local_Ch->f02 * 0x400) * 20 >> 12) + local_Ch->f02 * 2 + (-350);
                    local_18f->f04 = 0x1800 - local_Ch->f02 * 30 + rand() % 4 * 512;
                }
            }
        }
        local_14d = 0;
        local_1Ck = 0;
        for (local_18f = (S_00533B0E_m18 *)&D_00B549B0[0].f00; local_14d < 300; local_14d++) {
            if (local_18f->f00 == 1) {
                local_18f->f08 += local_18f->f10;
                local_18f->f0A += local_18f->f12;
                local_18f->f0C += local_18f->f14;
                local_10c = local_18f->f12;
                local_18f->f12 += 20;
                if (!local_18f->f02) {
                    if (local_10c < 0 && local_18f->f12 >= 0) {
                        local_18f->f02 = 1;
                    }
                } else {
                    local_18f->f02++;
                    if (local_18f->f02 == 16) {
                        local_18f->f00 = 0;
                    }
                }
                local_1Ck++;
            }
            local_18f++;
        }
        local_Ch->f02++;
        if (local_Ch->f02 > 60 && !local_1Ck) {
            local_Ch->f00 = 0xffff;
        }
    }
}

/* @draft 0x00533EDA ff7 func_00533EDA */
S_00533B0E_m18 *func_00533EDA(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 300; local_4i++) {
        if (!D_00B549B0[local_4i].f00) {
            D_00B549B0[local_4i].f00 = 1;
            D_00B549B0[local_4i].f02 = 0;
            return (S_00533B0E_m18 *)(local_4i * 24 + (int)&D_00B549B0[0].f00);
        }
    }
    return 0;
}
