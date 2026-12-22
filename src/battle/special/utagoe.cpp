#include "game.h"

/* @draft 0x00530CA0 ff7 func_00530CA0 */
void func_00530CA0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B51978) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_00897070;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/UTAGOE", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B51978, local_18e);
    }
}

/* @draft 0x00530D30 ff7 func_00530D30 */
void func_00530D30(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00530D8D);
    D_00B51968 = arg0;
    D_00B5196C = arg1;
    func_005BFF63(32, func_005C00A2(arg0), 367);
}

/* @draft 0x00530D8D ff7 func_00530D8D */
void func_00530D8D(void)
{
    S_00530D8D_m4 *local_4i;

    local_4i = (S_00530D8D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    func_005D2D70(D_00B5196C, D_00BD2828[D_00B5196C].f2B, (P_00BADF18 *)&D_00B51970);
    local_4i = (S_00530D8D_m4 *)(func_005BEBC0((int)func_00530E73) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B51968, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 = 0xfa00;
    local_4i->f0C = 0xa00;
    local_4i->f0E = local_4i->f0C * 2;
    local_4i->f10 = -(local_4i->f06 >> 1);
    local_4i->f12 = local_4i->f10 * 2 + local_4i->f10;
    local_4i->f10 += local_4i->f10;
    local_4i->f14 = 0xa3d;
}

/* @draft 0x00530E73 ff7 func_00530E73 */
void func_00530E73(void)
{
    S_00530E73_m34 *local_34k;
    S_00530E73_m30 *local_30;
    int local_2Cl;
    int local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    int unused_8k;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_34k = (S_00530E73_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_34k->f02 > 1 && local_34k->f02 < 40) {
            for (local_24d = 0; local_24d < 2; local_24d++) {
                local_30 = (S_00530E73_m30 *)(func_005BEBC0((int)func_0053115B) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_30 + 4) = *(Block8 *)&D_00B51970;
                local_30->f0A = 0;
                local_18c = local_34k->f04 + rand() % local_34k->f0E - local_34k->f0C;
                local_1Ce = local_34k->f06 - rand() % local_34k->f12 + local_34k->f10;
                local_20e = local_34k->f08 + rand() % local_34k->f0E - local_34k->f0C;
                local_14a = local_18c - D_00B51970;
                local_10n = local_1Ce - D_00B51972;
                local_Cj = local_20e - D_00B51974;
                local_30->f0C = local_14a / 21;
                local_30->f0E = local_10n / 21;
                local_30->f10 = local_Cj / 21;
                local_30->f14 = 0;
                local_28f = rand() % 0x1000 + 0x800;
                local_30->f16 = (local_34k->f14 * local_28f >> 12) / 13;
                local_30->f18 = func_006631F6(local_2Cl) >> 5;
                local_30->f12 = rand() % 96 + 220;
                local_30->f1A = local_30->f12;
            }
        }
        if (local_34k->f02 < 8) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = local_34k->f02 * 128;
        } else if (local_34k->f02 >= 52) {
            local_4i = 0x400 - (local_34k->f02 - 52) * 128;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0x400;
        }
        if (local_34k->f02 == 53) {
            for (local_24d = 0; local_24d < 10; local_24d++) {
                if (D_00B51968 & 1 << local_24d) {
                    func_005C00C8(local_24d);
                }
            }
        }
        if (local_34k->f02 >= 60) {
            local_4i = 0;
            local_34k->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_34k->f02++;
    }
}

/* @draft 0x0053115B ff7 func_0053115B */
void func_0053115B(void)
{
    S_0053115B_m14 *local_14i;
    int unused_10o[2];
    s16 local_8e;
    u8 local_4i;

    D_00897088 = func_00688985(0, D_00B51978);
    D_0089708C = func_00688945(0, D_00B51978);
    local_14i = (S_0053115B_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_14i->f02 >= 14) {
        local_4i = 128 - (local_14i->f02 - 14) * 16;
    } else {
        local_4i = 128;
    }
    D_00897092 = local_4i;
    D_00897091 = D_00897092;
    D_00897090 = D_00897091;
    func_005D2AB4((P_009E5084 *)((int)local_14i + 4), local_14i->f14, -(local_14i->f14 >> 2));
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_00897088, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_14i->f02 >= 22) {
        local_14i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_14i->f04 += local_14i->f0C;
        local_14i->f06 += local_14i->f0E;
        local_14i->f08 += local_14i->f10;
        *(int *)&local_8e = (local_14i->f18 * func_00661FF8(local_14i->f1A) >> 12) - local_14i->f0A;
        local_14i->f06 -= local_8e;
        local_14i->f0A = local_8e;
        local_14i->f18 += local_14i->f18 >> 4;
        local_14i->f1A += local_14i->f12;
        if (local_14i->f02 < 13) {
            local_14i->f14 += local_14i->f16;
        }
        local_14i->f02++;
    }
}

/* @draft 0x00531342 ff7 func_00531342 */
void func_00531342(int arg0, int arg1)
{
    func_00530D30(arg0, arg1);
    func_00530CA0();
}
