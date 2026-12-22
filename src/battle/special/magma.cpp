#include "game.h"

/* @draft 0x0053CC40 ff7 func_0053CC40 */
void func_0053CC40(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B583DC) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_00899B50;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/MAGMA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B583DC, local_18e);
    }
}

/* @draft 0x0053CCD0 ff7 func_0053CCD0 */
void func_0053CCD0(int arg0, int arg1)
{
    func_0053CCE5(arg0, arg1);
}

/* @draft 0x0053CCE5 ff7 func_0053CCE5 */
void func_0053CCE5(int arg0, int arg1)
{
    s16 local_4i;

    func_0053CC40();
    func_005BFCAE(arg0, arg1, 4, (int)func_0053CD4F);
    func_00430CA2(357, arg1, 64);
    for (local_4i = 0; local_4i < 300; local_4i++) {
        D_00B567B8[local_4i].f00 = 0;
    }
}

/* @draft 0x0053CD4F ff7 func_0053CD4F */
void func_0053CD4F(int arg0, int arg1)
{
    S_0053CD4F_m4 *local_4i;

    local_4i = (S_0053CD4F_m4 *)(func_005BEBC0((int)func_0053CDC3) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)&D_00B567B0);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f18 = arg0;
}

/* @draft 0x0053CDC3 ff7 func_0053CDC3 */
void func_0053CDC3(void)
{
    int local_Cb;
    int unused_8g;
    S_0053CDC3_m4 *local_4i;

    local_4i = (S_0053CDC3_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00B583E0, 0, 0);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_Cb = func_005BEBC0((int)func_0053CED9) * 32 + (int)&D_00BECDC8[0].f00;
        }
        if (local_4i->f02 < 16) {
            D_00B583E0 += 4;
        }
        if (local_4i->f02 > 64) {
            D_00B583E0 -= 4;
        }
        if (local_4i->f02 == 60) {
            func_005C00C8(local_4i->f18);
        }
        D_00BEC852 += 32 - local_4i->f02 % 2 * 64;
        local_4i->f02++;
        if (local_4i->f02 == 80) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053CED9 ff7 func_0053CED9 */
void func_0053CED9(void)
{
    s16 local_1Ck;
    S_0053CED9_m18 *local_18f;
    s16 local_14d;
    s16 local_10c;
    S_0053CED9_mC *local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_Ch = (S_0053CED9_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899B68 = func_00688985(0, D_00B583DC);
    D_00899B6C = func_00688945(0, D_00B583DC);
    for (local_14d = 0; local_14d < 300; local_14d++) {
        if (D_00B567B8[local_14d].f00 == 1) {
            D_00899B72 = 128 - D_00B567B8[local_14d].f02 * 8;
            D_00899B71 = D_00899B72;
            D_00899B70 = D_00899B71;
            func_005D2AB4((P_009E5084 *)(local_14d * 24 + (int)D_00B567C0), D_00B567B8[local_14d].f04, 0);
            D_00B583D8 = func_005D1F6B((S_005D1F6B_8 *)&D_00899B68, D_00BD27D8 + 112, 12, D_00B583D8);
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_Ch->f02 < 60) {
            for (local_14d = 0; local_14d < (60 - local_Ch->f02) / 5 + 1; local_14d++) {
                local_18f = func_0053D2CD();
                if ((u32)(int)local_18f > 0) {
                    local_4i = rand() % 0x1000;
                    local_8g = rand() % 200;
                    local_18f->f08 = D_00B567B0 + (func_00661FBD(local_4i) * local_8g >> 12);
                    local_18f->f0C = D_00B567B4 + (func_00661FF8(local_4i) * local_8g >> 12);
                    local_18f->f0A = D_00B567B2;
                    local_4i = rand() % 0x1000;
                    local_8g = rand() % 100;
                    local_18f->f10 = func_00661FBD(local_4i) * local_8g >> 12;
                    local_18f->f14 = func_00661FF8(local_4i) * local_8g >> 12;
                    local_18f->f12 = (func_00661FF8(local_Ch->f02 * 0x400) * 20 >> 12) + local_Ch->f02 * 2 + (-350);
                    local_18f->f04 = 0xc00 - local_Ch->f02 * 30 + rand() % 4 * 512;
                }
            }
        }
        local_14d = 0;
        local_1Ck = 0;
        for (local_18f = (S_0053CED9_m18 *)&D_00B567B8[0].f00; local_14d < 300; local_14d++) {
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

/* @draft 0x0053D2CD ff7 func_0053D2CD */
S_0053CED9_m18 *func_0053D2CD(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 300; local_4i++) {
        if (!D_00B567B8[local_4i].f00) {
            D_00B567B8[local_4i].f00 = 1;
            D_00B567B8[local_4i].f02 = 0;
            return (S_0053CED9_m18 *)(local_4i * 24 + (int)&D_00B567B8[0].f00);
        }
    }
    return 0;
}
