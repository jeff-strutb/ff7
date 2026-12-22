#include "game.h"

/* @draft 0x00573690 ff7 func_00573690 */
void func_00573690(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B998F4) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008A1DE0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/aqua", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B998F4, local_18e);
    }
}

/* @draft 0x00573720 ff7 func_00573720 */
void func_00573720(int arg0, int arg1)
{
    func_00573690();
    func_0057373A(arg0, arg1);
}

/* @draft 0x0057373A ff7 func_0057373A */
void func_0057373A(int arg0, int arg1)
{
    func_005BEBC0((int)func_0057377A);
    D_00B998F0 = arg0;
    D_00B98B08 = 0;
    func_005BFF63(32, func_005C00A2(arg0), 157);
}

/* @draft 0x0057377A ff7 func_0057377A */
void func_0057377A(void)
{
    S_0057377A_m4 *local_4i;

    local_4i = (S_0057377A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = 0xffff;
    local_4i = (S_0057377A_m4 *)(func_005BEBC0((int)func_00573838) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B998F0, (S_005BFE39_C *)((int)local_4i + 4));
    local_4i->f06 = 0xfa00;
    local_4i->f0C = 0xa00;
    local_4i->f0E = local_4i->f0C * 2;
    local_4i->f10 = -(local_4i->f06 >> 1);
    local_4i->f12 = local_4i->f10 * 2 + local_4i->f10;
    local_4i->f10 += local_4i->f10;
    local_4i->f14 = 0xbb3;
}

/* @draft 0x00573838 ff7 func_00573838 */
void func_00573838(void)
{
    S_00573838_m1C *local_1Ck;
    S_00573838_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    s16 local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_00573838_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_1Ck->f02 > 1 && local_1Ck->f02 < 33) {
            local_Ch = D_00B98B08;
            local_18f = (S_00573838_m18 *)(func_005BEBC0((int)func_00573AFB) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f18 = local_Ch;
            for (local_8g = 0; local_8g < 2; local_8g++) {
                local_10c = rand() % 0x1000 + 0x800;
                D_00B98B10[local_Ch].f00 = local_1Ck->f04 + rand() % local_1Ck->f0E - local_1Ck->f0C;
                D_00B98B10[local_Ch].f02 = local_1Ck->f06 - rand() % local_1Ck->f12 + local_1Ck->f10;
                D_00B98B10[local_Ch].f04 = local_1Ck->f08 + rand() % local_1Ck->f0E - local_1Ck->f0C;
                local_14d = local_1Ck->f14 * local_10c >> 12;
                D_00B98B10[local_Ch].f08 = local_14d;
                D_00B98B10[local_Ch].f0A = 0;
                D_00B98B10[local_Ch].f0C = local_14d / 6;
                D_00B98B10[local_Ch].f0E = local_14d / 6;
                local_Ch++;
                if (local_Ch >= 222) {
                    local_Ch = 0;
                }
            }
            D_00B98B08 = local_Ch;
        }
        if (local_1Ck->f02 < 8) {
            D_00BF7579 = 0;
            D_00BF7578 = D_00BF7579;
            D_00BF757A = 48;
            local_4i = local_1Ck->f02 * 384;
        } else if (local_1Ck->f02 >= 40) {
            local_4i = 0xc00 - (local_1Ck->f02 - 40) * 384;
            if (local_4i < 0) {
                local_4i = 0;
            }
        } else {
            local_4i = 0xc00;
        }
        if (local_1Ck->f02 == 40) {
            for (local_8g = 0; local_8g < 10; local_8g++) {
                if (D_00B998F0 & 1 << local_8g) {
                    func_005C00C8(local_8g);
                }
            }
        }
        if (local_1Ck->f02 >= 48) {
            local_4i = 0;
            D_00BF757A = local_4i;
            local_1Ck->f00 = 0xffff;
        }
        D_00BF757C = local_4i;
        local_1Ck->f02++;
    }
}

/* @draft 0x00573AFB ff7 func_00573AFB */
void func_00573AFB(void)
{
    S_00573AFB_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00573AFB_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = local_Cb->f18;
    D_008A1DF8 = func_00688985(0, D_00B998F4);
    D_008A1DFC = func_00688945(0, D_00B998F4);
    for (local_4i = 0; local_4i < 2; local_4i++) {
        func_005D2AB4((P_009E5084 *)(local_8 * 16 + (int)&D_00B98B10[0].f00), D_00B98B10[local_8].f0A, -(D_00B98B10[local_8].f0A >> 2));
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_008A1DF8, D_00BD27D8 + 112, 12, D_00C10118);
        if (!D_00DB2454) {
            if (local_Cb->f02 < 6) {
                D_00B98B10[local_8].f0A += D_00B98B10[local_8].f0C;
                if (D_00B98B10[local_8].f0A > 0x7000) {
                    D_00B98B10[local_8].f0A = 0x7000;
                }
            } else if (local_Cb->f02 >= 7) {
                D_00B98B10[local_8].f0A -= D_00B98B10[local_8].f0E;
                if (D_00B98B10[local_8].f0A < 0) {
                    D_00B98B10[local_8].f0A = 0;
                }
            } else {
                D_00B98B10[local_8].f0A = D_00B98B10[local_8].f08;
            }
        }
        local_8++;
        if (local_8 >= 222) {
            local_8 = 0;
        }
    }
    if (local_Cb->f02 >= 13) {
        local_Cb->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_Cb->f02++;
    }
}
