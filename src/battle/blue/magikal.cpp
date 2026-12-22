#include "game.h"

/* @draft 0x00573CF0 ff7 func_00573CF0 */
void func_00573CF0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B99908) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008A1E30;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/magikal", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B99908, local_18e);
    }
}

/* @draft 0x00573D80 ff7 func_00573D80 */
void func_00573D80(int arg0, int arg1)
{
    func_00573CF0();
    func_00573D9A(arg0, arg1);
}

/* @draft 0x00573D9A ff7 func_00573D9A */
void func_00573D9A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00573DF7);
    D_00B998F8 = arg0;
    D_00B998FC = arg1;
    func_005BFF63(32, func_005C00A2(arg0), 156);
}

/* @draft 0x00573DF7 ff7 func_00573DF7 */
void func_00573DF7(void)
{
    S_00573DF7_m4 *local_4i;

    local_4i = (S_00573DF7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    func_005D2D70(D_00B998FC, D_00BD2828[D_00B998FC].f33, (P_00BADF18 *)&D_00B99900);
    local_4i = (S_00573DF7_m4 *)(func_005BEBC0((int)func_00573EDD) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B998F8, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 = 0xfa00;
    local_4i->f0C = 0x800;
    local_4i->f0E = local_4i->f0C * 2;
    local_4i->f10 = -(local_4i->f06 >> 1);
    local_4i->f12 = local_4i->f10 * 2 + local_4i->f10;
    local_4i->f10 += local_4i->f10;
    local_4i->f14 = 0xa3d;
}

/* @draft 0x00573EDD ff7 func_00573EDD */
void func_00573EDD(void)
{
    S_00573EDD_m20 *local_20k;
    S_00573EDD_m1C *local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_20k = (S_00573EDD_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_20k->f02 > 1 && local_20k->f02 < 33) {
            for (local_14e = 0; local_14e < 1; local_14e++) {
                local_1Cl = (S_00573EDD_m1C *)(func_005BEBC0((int)func_0057418B) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_1Cl + 4) = *(Block8 *)&D_00B99900;
                local_8g = local_20k->f04 + rand() % local_20k->f0E - local_20k->f0C;
                local_Ch = local_20k->f06 - rand() % local_20k->f12 + local_20k->f10;
                local_10c = local_20k->f08 + rand() % local_20k->f0E - local_20k->f0C;
                local_1Cl->f0C = (local_8g - D_00B99900) / 17;
                local_1Cl->f0E = (local_Ch - D_00B99902) / 9;
                local_1Cl->f10 = (local_10c - D_00B99904) / 17;
                if (local_1Cl->f0E > 0) {
                    local_1Cl->f0E = -local_1Cl->f0E;
                }
                local_1Cl->f14 = 0;
                local_18g = rand() % 0x1000 + 0x800;
                local_1Cl->f16 = (local_20k->f14 * local_18g >> 12) / 11;
            }
        }
        if (local_20k->f02 < 8) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = local_20k->f02 * 256;
        } else if (local_20k->f02 >= 47) {
            local_4i = 0x800 - (local_20k->f02 - 47) * 256;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0x800;
        }
        if (local_20k->f02 == 45) {
            for (local_14e = 0; local_14e < 10; local_14e++) {
                if (D_00B998F8 & 1 << local_14e) {
                    func_005C00C8(local_14e);
                }
            }
        }
        if (local_20k->f02 >= 55) {
            local_4i = 0;
            local_20k->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_20k->f02++;
    }
}

/* @draft 0x0057418B ff7 func_0057418B */
void func_0057418B(void)
{
    S_0057418B_m8 *local_8a;
    u8 local_4i;

    local_8a = (S_0057418B_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_8a->f02 >= 10) {
        local_4i = 128 - (local_8a->f02 - 10) * 16;
    } else {
        local_4i = 128;
    }
    D_008A1E52 = local_4i;
    D_008A1E51 = D_008A1E52;
    D_008A1E50 = D_008A1E51;
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f14, -(local_8a->f14 >> 2));
    D_008A1E48 = func_00688985(0, D_00B99908);
    D_008A1E4C = func_00688945(0, D_00B99908);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A1E48, D_00BD27D8 + 112, 12, D_00C10118);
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
