#include "game.h"

/* @draft 0x00432F90 ff7 func_00432F90 */
void func_00432F90(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        D_0099F8D0[local_4i].f00 = 0xffff;
        D_0099F8D0[local_4i].f02 = 0xffff;
    }
}

/* @draft 0x00432FCC ff7 func_00432FCC */
void func_00432FCC(s16 arg0, s16 arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (D_0099F8D0[local_4i].f00 == arg0 && D_0099F8D0[local_4i].f02 == arg1) {
            D_0099F8D0[local_4i].f00 = 0xffff;
            D_0099F8D0[local_4i].f02 = 0xffff;
            break;
        }
    }
}

/* @draft 0x00433030 ff7 func_00433030 */
void func_00433030(s16 arg0, s16 arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (D_0099F8D0[local_4i].f02 == -1) {
            D_0099F8D0[local_4i].f00 = arg0;
            D_0099F8D0[local_4i].f02 = arg1;
            break;
        }
    }
}

/* @draft 0x00433082 ff7 func_00433082 */
void func_00433082(s16 arg0)
{
    s16 local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        local_8a = D_0099F8D0[local_4i].f02;
        if (local_8a != -1 && D_0099F8D0[local_4i].f00 == arg0) {
            D_0099F910[D_0099F8CC] = local_8a;
            D_0099F8CC++;
            D_0099F8CC &= 0xf;
            D_0099F8D0[local_4i].f00 = 0xffff;
            D_0099F8D0[local_4i].f02 = 0xffff;
        }
    }
}

/* @draft 0x0043311C ff7 func_0043311C */
void func_0043311C(void)
{
    S_0043311C_m18 *local_18;
    S_0043311C_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    s16 local_4i;

    while (D_0099F8CC != D_0099F8C8) {
        local_4i = D_0099F910[D_0099F8C8];
        D_0099F8C8++;
        local_Cg = -1;
        if (local_4i < 384) {
            local_10e = 0;
            for (local_8g = 0; local_8g < 320; local_8g++) {
                local_14g = (S_0043311C_m14 *)(local_8g * 6 + (int)&D_0099DA04[0].f00);
                if (local_14g->f00 == local_4i) {
                    if (local_14g->f02 < 99) {
                        local_14g->f02++;
                    }
                    break;
                }
                if (local_14g->f00 == 0xffff && local_Cg == -1) {
                    local_Cg = local_8g;
                }
            }
            if (local_8g == 320 && local_Cg != -1) {
                local_18 = (S_0043311C_m18 *)(local_Cg * 6 + (int)&D_0099DA04[0].f00);
                local_18->f00 = local_4i;
                local_18->f02 = 1;
                local_18->f03 = 3;
                if (local_4i < 128) {
                    local_18->f03 = D_00DAE752[local_4i].f02;
                    local_18->f04 = D_00DAE752[local_4i].f00;
                } else if (local_4i < 256) {
                    local_18->f03 = D_00DAFD18[local_4i - 128].f00;
                    local_18->f04 = D_00DAFD18[local_4i - 128].f2A;
                } else if (local_4i < 288) {
                    local_18->f04 = D_00DAE2CA[local_4i - 256].f1E;
                } else if (local_4i < 320) {
                    local_18->f04 = D_00DAE0D4[local_4i - 288].f02;
                }
                local_18->f04 &= 0xb;
                local_10e = (local_Cg + 1) / 2;
            }
            D_0099D7C1 = 255;
            if (D_0099D7C0 < local_10e) {
                D_0099D7C0 = local_10e;
            }
        }
        D_0099F8C8 &= 0xf;
    }
}

/* @draft 0x00433334 ff7 func_00433334 */
u16 func_00433334(void)
{
    int local_29Co;
    u16 local_298i;
    int local_294h;
    int local_290f;
    int local_28C;
    int local_288b;
    s16 local_284p[320];
    s16 local_4i;

    local_4i = 0xffff;
    local_288b = 0;
    for (local_28C = 0; local_28C < 320; local_28C++) {
        local_294h = D_0099DA04[local_28C].f00;
        local_290f = D_0099DA04[local_28C].f04;
        if (local_294h != 0xffff && !(local_290f & 9)) {
            local_284p[local_288b] = local_294h;
            local_288b++;
        }
    }
    if (local_288b) {
        local_29Co = func_005C8B4C(local_288b);
        local_298i = local_284p[local_29Co];
        if (local_298i >= 128 && local_298i < 256) {
            func_004350A9(0, 0, 16, local_298i);
            local_4i = local_298i;
        }
    }
    return local_4i;
}
