#include "game.h"

/* @draft 0x00533F50 ff7 func_00533F50 */
void func_00533F50(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B565F8) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008984C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/HIKARI3", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B565F8, local_18e);
    }
}

/* @draft 0x00533FE0 ff7 func_00533FE0 */
void func_00533FE0(int arg0, int arg1)
{
    D_00B565FC = 0;
    D_00B56600 = 0;
    func_00534007(arg0, arg1);
}

/* @draft 0x00534007 ff7 func_00534007 */
void func_00534007(int arg0, int arg1)
{
    func_00533F50();
    func_005BFCAE(arg0, arg1, 4, (int)func_00534039);
    func_00430CA2(107, arg1, 64);
}

/* @draft 0x00534039 ff7 func_00534039 */
void func_00534039(s16 arg0, int arg1)
{
    S_00534039_m8 *local_8a;
    int unused_4m;

    local_8a = (S_00534039_m8 *)(func_005BEBC0((int)func_0053408D) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_8a + 4));
    local_8a->f1A = arg0;
}

/* @draft 0x0053408D ff7 func_0053408D */
void func_0053408D(void)
{
    int local_3Cn;
    s16 local_38h[2];
    s16 local_34f;
    int local_30d[4];
    int local_20e[2];
    int local_18c[2];
    S_0053408D_m10 *local_10a;
    int unused_Ca;
    s16 local_8h;
    S_0053408D_m4 *local_4i;

    local_4i = (S_0053408D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_10a = (S_0053408D_m10 *)(func_005BEBC0((int)func_005344D6) * 32 + (int)&D_00BECDC8[0].f00);
            local_10a->f0C = 0;
            local_10a->f0C = 0;
            local_10a->f0E = func_00662033(local_4i->f0C - local_4i->f04, local_4i->f10 - local_4i->f08);
            local_38h[1] = 0;
            local_38h[0] = local_38h[1];
            local_34f = 100;
            func_00662598((P_009E5084 *)((int)local_10a + 12), (S_005D2B8F_C *)(int)local_30d);
            *(int *)((char *)local_18c + 2) = 0;
            *(int *)((char *)local_20e + 6) = *(int *)((char *)local_18c + 2);
            *(int *)((char *)local_20e + 2) = *(int *)((char *)local_20e + 6);
            func_00663133((S_00663133_8 *)(int)local_30d);
            func_006631C7((S_00660E0B_8 *)(int)local_30d);
            func_00662A63((P_009E5084 *)(int)local_38h, (S_00662A63_C *)(int)local_38h, (int *)(int)&local_3Cn);
            local_10a->f04 = local_4i->f04 + local_38h[0];
            local_10a->f06 = local_4i->f06 + local_38h[1];
            local_10a->f08 = local_4i->f08 + local_34f;
        }
        if (local_4i->f02 == 2) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            D_00BF757C = 0x1000;
            for (local_8h = 0; local_8h < 10; local_8h++) {
                D_00B565E0[local_8h] = D_00BD2828[local_8h].f25;
                D_00BD2828[local_8h].f25 |= 2;
            }
        }
        if (local_4i->f02 == 4) {
            D_00BF757C = 0;
            func_00534421(15);
            for (local_8h = 0; local_8h < 10; local_8h++) {
                D_00BD2828[local_8h].f25 = D_00B565E0[local_8h];
            }
        }
        if (local_4i->f02 == 20) {
            func_005344B4(15);
        }
        if (local_4i->f02 == 30) {
            func_005C00C8(local_4i->f1A);
            func_00430CA2(149, local_4i->f1A, 64);
        }
        if (local_4i->f02 > 30 && local_4i->f02 < 35) {
            for (local_8h = 0; local_8h < 2; local_8h++) {
                local_10a = (S_0053408D_m10 *)(func_005BEBC0((int)func_005345A9) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_4i->f1A, D_00BD2828[local_4i->f1A].f2B, (P_00BADF18 *)((int)local_10a + 4));
                local_10a->f04 += rand() % 1000 - 500;
                local_10a->f06 += rand() % 1000 - 500;
                local_10a->f08 += rand() % 1000 - 500;
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00534421 ff7 func_00534421 */
void func_00534421(s16 arg0)
{
    D_00B565FC = 0;
    D_00B56600 = 255 / arg0;
    func_005BEBC0((int)func_0053444E);
}

/* @draft 0x0053444E ff7 func_0053444E */
void func_0053444E(void)
{
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00B565FC, 0, 0);
    if (D_00DB2454) {
    } else {
        D_00B565FC += D_00B56600;
        if (!D_00B565FC) {
            *local_4i = 0xffff;
        }
    }
}

/* @draft 0x005344B4 ff7 func_005344B4 */
void func_005344B4(s16 arg0)
{
    D_00B565FC = 255;
    D_00B56600 = -(255 / arg0);
}

/* @draft 0x005344D6 ff7 func_005344D6 */
void func_005344D6(void)
{
    S_005344D6_m4 *local_4i;

    local_4i = (S_005344D6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008984F0 = func_00688985(0, D_00B565F8);
    D_008984F4 = func_00688945(0, D_00B565F8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_008984FC = local_4i->f02;
    D_00B565F4 = func_005D1F6B((S_005D1F6B_8 *)&D_008984F0, D_00BD27D8 + 112, 12, D_00B565F4);
    if (D_00DB2454) {
    } else if (D_008984F0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_008984F0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x005345A9 ff7 func_005345A9 */
void func_005345A9(void)
{
    S_005345A9_m4 *local_4i;

    local_4i = (S_005345A9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00898500 = func_00688985(1, D_00B565F8);
    D_00898504 = func_00688945(1, D_00B565F8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_0089850C = local_4i->f02;
    D_00B565F4 = func_005D1F6B((S_005D1F6B_8 *)&D_00898500, D_00BD27D8 + 112, 12, D_00B565F4);
    if (!D_00DB2454 && D_00898500) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00898500->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
