#include "game.h"

/* @draft 0x005D7690 ff7 func_005D7690 */
int func_005D7690(int arg0, int arg1)
{
    func_005D76A7(arg0, arg1);
    return 0;
}

/* @draft 0x005D76A7 ff7 func_005D76A7 */
void func_005D76A7(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_005D76E8);
    D_00C30998 = arg0;
    D_00C3099C = arg1;
}

/* @draft 0x005D76E8 ff7 func_005D76E8 */
void func_005D76E8(void)
{
    S_005D76E8_m20 *local_20k;
    int local_1Cl;
    s16 local_18g[2];
    s16 local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int unused_4m;

    local_20k = (S_005D76E8_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20k->f00 = 0xffff;
    func_005D2D70(D_00C3099C, D_00BD2828[D_00C3099C].f2B, (P_00BADF18 *)&D_00C30988);
    func_005BFE39(D_00C30998, (S_005BFE39_C *)&D_00C30990);
    local_1Cl = func_00662033(D_00C30988 - D_00C30990, D_00C3098C - D_00C30994);
    local_1Cl = 0x1000 - (local_1Cl + 0x800);
    local_20k = (S_005D76E8_m20 *)(func_005BEBC0((int)func_005D789E) * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)((char *)local_20k + 4) = *(Block8 *)&D_00C30988;
    local_20k->f04 += -(func_00661FF8(local_1Cl) * 330 >> 12);
    local_20k->f06 = 0;
    local_20k->f08 += func_00661FBD(local_1Cl) * 330 >> 12;
    local_20k->f0A = 0x800 - local_1Cl;
    local_20k->f0C = -(func_00661FF8(local_1Cl) * 45 >> 12);
    local_20k->f10 = func_00661FBD(local_1Cl) * 45 >> 12;
    local_18g[0] = 0;
    local_18g[1] = 0x800 - local_1Cl;
    local_14e = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_18g, (S_00663133_8 *)D_00C309A0);
    local_8g = 0x4000;
    local_Ch = local_8g;
    local_10c = local_Ch;
    func_00662E50((S_005D2B8F_C *)D_00C309A0, (P_00A97BB4 *)(int)&local_10c);
}

/* @draft 0x005D789E ff7 func_005D789E */
void func_005D789E(void)
{
    S_005D789E_m10 *local_10i;
    int local_Cd;
    int local_8e;
    S_004FAA1C_m14 *local_4i;

    if (D_00DB2454) {
    } else {
        local_10i = (S_005D789E_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_10i->f02 == 4) {
            local_4i = func_005BFA10(1);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_10i + 4);
            local_4i->f10 = local_10i->f0A;
        }
        if (local_10i->f02 >= 26 && local_10i->f02 < 39) {
            D_00BD7A52 += local_10i->f0C;
            D_00BD7A56 += local_10i->f10;
            D_00C309B2 = D_00BD7A52;
            D_00C309B6 = 0;
            D_00C309BA = D_00BD7A56;
        }
        if (local_10i->f02 == 28 || (local_10i->f02 == 33 || local_10i->f02 == 38)) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00BD7A52), 204);
        }
        if (local_10i->f02 == 58) {
            local_Cd = func_005BEBC0((int)func_005D7A94) * 32 + (int)&D_00BECDC8[0].f00;
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00BD7A52), 454);
        }
        if (local_10i->f02 == 70) {
            func_005BFA10(2);
        }
        if (local_10i->f02 == 60) {
            for (local_8e = 0; local_8e < 10; local_8e++) {
                if (D_00C30998 & 1 << local_8e) {
                    func_005C00C8(local_8e);
                    func_00438BA6(local_8e, rand() % 2 * 256 | 0x29);
                }
            }
        }
        if (local_10i->f02 >= 75) {
            local_10i->f00 = 0xffff;
        }
        local_10i->f02++;
    }
}

/* @draft 0x005D7A94 ff7 func_005D7A94 */
void func_005D7A94(void)
{
    S_005D7A94_m34 *local_34i;
    int unused_30p;
    int local_2Cf[9];
    int local_8f;
    int local_4i;

    D_008F5180 = func_00428470(1, D_0099F688);
    local_34i = (S_005D7A94_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00C309A0, (S_00660E0B_8 *)D_00C309C0);
    for (local_4i = 0; local_4i < 6; local_4i++) {
        if (D_008F5188[local_4i]) {
            if (D_008F5188[local_4i] == 1) {
                local_8f = rand() % 2;
                if (local_8f || local_34i->f02 >= 3) {
                    D_008F5188[local_4i] = (rand() % 6 + 1) * 32;
                }
            } else {
                D_008F5174 = D_008F5188[local_4i] & ~0xf;
                D_008F51CA = D_008F51A0[local_4i];
                D_008F51CE = -50;
                D_008F51D2 = -110;
                func_00661945((S_005D2B8F_C *)D_00C309C0, D_008F51B8, (S_00660E0B_8 *)(int)local_2Cf);
                func_00663133((S_00663133_8 *)D_008F51B8);
                func_006631C7((S_00660E0B_8 *)(int)local_2Cf);
                func_005D2532((S_005D2532_8 *)D_008F5170, D_00BD27D8 + 112, 12, 0);
                if (!D_00DB2454) {
                    D_008F5188[local_4i]++;
                }
                if ((D_008F5188[local_4i] & 0xf) >= 2) {
                    D_008F5188[local_4i] = 0;
                }
            }
        }
    }
    if (local_34i->f02 >= 4) {
        local_34i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_34i->f02++;
    }
}
