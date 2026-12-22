#include "game.h"

/* @draft 0x00532410 ff7 func_00532410 */
void func_00532410(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B53190) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_00897178;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("special/heatbu", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B53190, local_18e);
    }
}

/* @draft 0x005324A0 ff7 func_005324A0 */
void func_005324A0(int arg0, int arg1)
{
    func_00532410();
    func_005324BA(arg0, arg1);
}

/* @draft 0x005324BA ff7 func_005324BA */
void func_005324BA(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00532517);
    D_00B53180 = arg0;
    D_00B53184 = arg1;
    func_005BFF63(32, func_005C00A2(arg0), 357);
}

/* @draft 0x00532517 ff7 func_00532517 */
void func_00532517(void)
{
    S_00532517_m4 *local_4i;

    local_4i = (S_00532517_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    func_005D2D70(D_00B53184, D_00BD2828[D_00B53184].f33, (P_00BADF18 *)&D_00B53188);
    local_4i = (S_00532517_m4 *)(func_005BEBC0((int)func_005325FD) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B53180, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 = 0xfa00;
    local_4i->f0C = 0x800;
    local_4i->f0E = local_4i->f0C * 2;
    local_4i->f10 = -(local_4i->f06 >> 1);
    local_4i->f12 = local_4i->f10 * 2 + local_4i->f10;
    local_4i->f10 += local_4i->f10;
    local_4i->f14 = 0xa3d;
}

/* @draft 0x005325FD ff7 func_005325FD */
void func_005325FD(void)
{
    S_005325FD_m20 *local_20k;
    S_005325FD_m1C *local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_20k = (S_005325FD_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_20k->f02 > 1 && local_20k->f02 < 33) {
            for (local_14e = 0; local_14e < 1; local_14e++) {
                local_1Cl = (S_005325FD_m1C *)(func_005BEBC0((int)func_005328D3) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_1Cl + 4) = *(Block8 *)&D_00B53188;
                local_8g = local_20k->f04 + rand() % local_20k->f0E - local_20k->f0C;
                local_Ch = local_20k->f06 - rand() % local_20k->f12 + local_20k->f10;
                local_10c = local_20k->f08 + rand() % local_20k->f0E - local_20k->f0C;
                local_1Cl->f0C = (local_8g - D_00B53188) / 17;
                local_1Cl->f0E = (local_Ch - D_00B5318A) / 9;
                local_1Cl->f10 = (local_10c - D_00B5318C) / 17;
                if (local_1Cl->f0E > 0) {
                    local_1Cl->f0E = -local_1Cl->f0E;
                }
                local_1Cl->f14 = 0;
                local_18g = rand() % 0x1000 + 0x800;
                local_1Cl->f16 = (local_20k->f14 * local_18g >> 12) / 11;
            }
        }
        if (local_20k->f02 < 8) {
            D_00BF7578 = 32;
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            local_4i = local_20k->f02 * 320;
        } else if (local_20k->f02 >= 47) {
            local_4i = 0xa00 - (local_20k->f02 - 47) * 320;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0xa00;
        }
        if (local_20k->f02 == 45) {
            for (local_14e = 0; local_14e < 10; local_14e++) {
                if (D_00B53180 & 1 << local_14e) {
                    func_005C00C8(local_14e);
                }
            }
        }
        if (local_20k->f02 >= 55) {
            func_005BFF63(32, func_005C00A2(D_00B53180), 0);
            local_4i = 0;
            D_00BF7578 = local_4i;
            local_20k->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_20k->f02++;
    }
}

/* @draft 0x005328D3 ff7 func_005328D3 */
void func_005328D3(void)
{
    S_005328D3_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_005328D3_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8a->f02 >= 10) {
        local_4i = 128 - (local_8a->f02 - 10) * 16;
    } else {
        local_4i = 128;
    }
    D_0089719A = local_4i;
    D_00897199 = D_0089719A;
    D_00897198 = D_00897199;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, -(local_8a->f14 >> 2));
    D_00897190 = func_00688985(0, D_00B53190);
    D_00897194 = func_00688945(0, D_00B53190);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00897190, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 18) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_8a->f02 < 17) {
            local_8a->f04 += local_8a->f0C;
            local_8a->f08 += local_8a->f10;
        }
        if (local_8a->f02 >= 7) {
            local_8a->f06 += local_8a->f0E;
            if (local_8a->f02 >= 16) {
                local_8a->f0E >>= 1;
            }
        }
        if (local_8a->f02 < 11) {
            local_8a->f14 += local_8a->f16;
        }
        local_8a->f02++;
    }
}
