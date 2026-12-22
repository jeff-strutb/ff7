#include "game.h"

/* @draft 0x00553550 ff7 func_00553550 */
void func_00553550(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B6076C) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_0089D3C0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SUMI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B6076C, local_18e);
    }
}

/* @draft 0x005535E0 ff7 func_005535E0 */
void func_005535E0(int arg0, int arg1)
{
    func_00553550();
    func_005BFCAE(arg0, arg1, 4, (int)func_00553615);
    func_00430CA2(138, arg1, 64);
}

/* @draft 0x00553615 ff7 func_00553615 */
void func_00553615(int arg0, int arg1)
{
    S_00553615_mC *local_Cb;
    s16 local_8[2];
    s16 local_4i;

    local_Cb = (S_00553615_mC *)(func_005BEBC0((int)func_0055374F) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_Cb + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8);
    switch (D_00B60770) {
    case 0:
        local_Cb->f0C = (local_8[0] - local_Cb->f04) / 12;
        local_Cb->f0E = (local_8[1] - local_Cb->f06) / 12;
        local_Cb->f10 = (local_4i - local_Cb->f08) / 12;
        break;
    case 1:
        local_Cb->f0C = (local_8[0] - local_Cb->f04) / 10;
        local_Cb->f0E = (local_8[1] - local_Cb->f06) / 10;
        local_Cb->f10 = (local_4i - local_Cb->f08) / 10;
    }
    local_Cb->f18 = arg0;
}

/* @draft 0x0055374F ff7 func_0055374F */
void func_0055374F(void)
{
    S_0055374F_m10 *local_10i;
    int unused_Ch;
    s16 local_8e;
    S_0055374F_m4 *local_4i;

    local_4i = (S_0055374F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    switch (D_00B60770) {
    case 0:
        if (local_4i->f02 < 12 && local_4i->f02 % 4 != 3) {
            for (local_8e = 0; local_8e < 2; local_8e++) {
                local_10i = (S_0055374F_m10 *)(func_005BEBC0((int)func_00553E26) * 32 + (int)&D_00BECDC8[0].f00);
                local_10i->f04 = local_4i->f04 - local_4i->f0C / 2 * local_8e;
                local_10i->f06 = local_4i->f06 - local_4i->f0E / 2 * local_8e;
                local_10i->f08 = local_4i->f08 - local_4i->f10 / 2 * local_8e;
                local_10i->f0C = local_4i->f0C;
                local_10i->f0E = local_4i->f0E;
                local_10i->f10 = local_4i->f10;
                local_10i->f14 = local_4i->f02 % 4 * 2 + local_8e;
            }
        }
        if (local_4i->f02 == 12) {
            func_005C00C8(local_4i->f18);
        }
        if (local_4i->f02 == 12) {
            local_10i = (S_0055374F_m10 *)(func_005BEBC0((int)func_00553AF8) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_4i->f18, D_00BD2828[local_4i->f18].f2B, (P_00BADF18 *)((int)local_10i + 4));
            local_10i->f14 = 0;
        }
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
        break;
    case 1:
        if (local_4i->f02 < 3) {
            for (local_8e = 0; local_8e < 2; local_8e++) {
                local_10i = (S_0055374F_m10 *)(func_005BEBC0((int)func_00553E26) * 32 + (int)&D_00BECDC8[0].f00);
                local_10i->f04 = local_4i->f04 - local_4i->f0C / 2 * local_8e;
                local_10i->f06 = local_4i->f06 - local_4i->f0E / 2 * local_8e;
                local_10i->f08 = local_4i->f08 - local_4i->f10 / 2 * local_8e;
                local_10i->f0C = local_4i->f0C;
                local_10i->f0E = local_4i->f0E;
                local_10i->f10 = local_4i->f10;
                local_10i->f14 = local_4i->f02 % 3 * 2 + local_8e;
            }
        }
        if (local_4i->f02 == 10) {
            func_005C00C8(local_4i->f18);
        }
        if (local_4i->f02 == 8) {
            local_10i = (S_0055374F_m10 *)(func_005BEBC0((int)func_00553AF8) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_4i->f18, D_00BD2828[local_4i->f18].f2B, (P_00BADF18 *)((int)local_10i + 4));
        }
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00553AF8 ff7 func_00553AF8 */
void func_00553AF8(void)
{
    s16 local_44j[2];
    s16 local_40h;
    int local_3Cl;
    int local_38f[4];
    int local_28[2];
    int local_20e[2];
    s16 local_18c[2];
    s16 local_14p;
    S_00663133_8 *local_10a;
    S_00553AF8_mC *local_Cj;
    S_00553AF8_m8 *local_8h;
    s16 local_4i;

    local_8h = (S_00553AF8_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D458 = func_00688985(1, D_00B6076C);
    D_0089D45C = func_00688945(1, D_00B6076C);
    D_0089D464 = 0;
    local_8h->f14 = func_00661FF8(local_8h->f02 * 68) * 40 >> 12;
    local_10a = func_005D2AB4((P_009E5084 *)((int)local_8h + 4), local_8h->f14 * 400, 0);
    if (local_10a->f1A > 0) {
        D_00B60768 = func_005D1F6B((S_005D1F6B_8 *)&D_0089D458, D_00BD27D8 + 112, 12, D_00B60768);
    }
    if (D_00DB2454) {
    } else {
        if (local_8h->f02 < 10) {
            local_8h->f14 += 4;
        } else {
            local_8h->f14--;
        }
        local_Cj = (S_00553AF8_mC *)(func_005BEBC0((int)func_00553D31) * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = rand() & 0xfff;
        local_18c[0] = func_00661FBD(local_4i) * local_8h->f14 * 10 >> 12;
        local_18c[1] = func_00661FF8(local_4i) * local_8h->f14 * 10 >> 12;
        local_14p = 0;
        local_40h = 0;
        local_44j[0] = local_40h;
        local_44j[1] = rand() & 0xfff;
        func_00662598((P_009E5084 *)(int)local_44j, (S_005D2B8F_C *)(int)local_38f);
        *(int *)((char *)local_28 + 2) = local_8h->f04;
        *(int *)((char *)local_28 + 6) = local_8h->f06;
        *(int *)((char *)local_20e + 2) = local_8h->f08;
        func_00663133((S_00663133_8 *)(int)local_38f);
        func_006631C7((S_00660E0B_8 *)(int)local_38f);
        func_00662A63((P_009E5084 *)(int)local_18c, (S_00662A63_C *)((int)local_Cj + 4), (int *)(int)&local_3Cl);
        local_Cj->f16 = rand() % 4;
        local_Cj->f14 = local_8h->f14;
        local_8h->f02++;
        if (local_8h->f02 == 30) {
            local_8h->f00 = 0xffff;
        }
    }
}

/* @draft 0x00553D31 ff7 func_00553D31 */
void func_00553D31(void)
{
    int unused_8d;
    S_00553D31_m4 *local_4i;

    local_4i = (S_00553D31_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14 * 200, 0);
    D_0089D444 = local_4i->f02;
    D_0089D438 = func_00688985(D_0089D448[local_4i->f16], D_00B6076C);
    D_0089D43C = func_00688945(D_0089D448[local_4i->f16], D_00B6076C);
    D_00B60768 = func_005D1F6B((S_005D1F6B_8 *)&D_0089D438, D_00BD27D8 + 112, 12, D_00B60768);
    if (!D_00DB2454 && D_0089D438) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089D438->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00553E26 ff7 func_00553E26 */
void func_00553E26(void)
{
    S_00663133_8 *local_8a;
    S_00553E26_m4 *local_4i;

    local_4i = (S_00553E26_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D468 = func_00688985(0, D_00B6076C);
    D_0089D46C = func_00688945(0, D_00B6076C);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), D_0089D478[local_4i->f14] * 6 >> 2, 0);
    if (local_8a->f1A > 0) {
        D_00B60768 = func_005D1F6B((S_005D1F6B_8 *)&D_0089D468, D_00BD27D8 + 112, 12, D_00B60768);
    }
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 12) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00553F38 ff7 func_00553F38 */
void func_00553F38(int arg0, int arg1)
{
    func_00553550();
    func_005BFCAE(arg0, arg1, 4, (int)func_00553615);
    func_00430CA2(138, arg1, 64);
    D_00B60770 = 1;
}
