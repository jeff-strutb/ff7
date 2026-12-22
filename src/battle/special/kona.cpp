#include "game.h"

/* @draft 0x0051F560 ff7 func_0051F560 */
void func_0051F560(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    D_00B4DA70 = 0;
    if (D_0099F688 && !D_00B4DA74) {
        local_E4o = 5;
        local_4i = (S_00428FFC_mC *)D_00893788;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KONA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B4DA74, local_18e);
    }
}

/* @draft 0x0051F5F9 ff7 func_0051F5F9 */
void func_0051F5F9(int arg0, int arg1)
{
    D_00B4DA78 = 0;
    func_0051F617(arg0, arg1);
}

/* @draft 0x0051F617 ff7 func_0051F617 */
void func_0051F617(int arg0, int arg1)
{
    func_0051F560();
    func_005BFCAE(arg0, arg1, 4, (int)func_0051F709);
    func_00430CA2(286, arg1, 0);
    func_0051FE8D();
    func_005BEBC0((int)func_0051F65E);
}

/* @draft 0x0051F65E ff7 func_0051F65E */
void func_0051F65E(void)
{
    S_0051F65E_m4 *local_4i;

    local_4i = (S_0051F65E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BEC990 = func_005BD3A6(D_00B4DA70, 0, D_00B4DA70);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 16) {
            D_00B4DA70 += 3;
        }
        if (local_4i->f02 > 84) {
            D_00B4DA70 -= 3;
        }
        local_4i->f02++;
        if (local_4i->f02 == 100) {
            D_00B4DA78 = 1;
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051F709 ff7 func_0051F709 */
void func_0051F709(int arg0, int arg1)
{
    S_0051F709_m8 *local_8a;
    int unused_4m;

    local_8a = (S_0051F709_m8 *)(func_005BEBC0((int)func_0051F781) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_8a + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 12));
    local_8a->f1C = arg0;
}

/* @draft 0x0051F781 ff7 func_0051F781 */
void func_0051F781(void)
{
    int unused_48c[11];
    S_0051F781_m1C *local_1Cj;
    int unused_18o[3];
    S_0051F781_mC *local_Cg;
    s16 local_8g;
    s16 local_4i;

    local_Cg = (S_0051F781_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cg->f02) {
            local_1Cj = (S_0051F781_m1C *)(func_005BEBC0((int)func_0051FCC6) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cj->f14 = func_00662033(local_Cg->f0C - local_Cg->f04, local_Cg->f10 - local_Cg->f08);
            local_1Cj->f04 = local_Cg->f04;
            local_1Cj->f06 = local_Cg->f06;
            local_1Cj->f08 = local_Cg->f08;
            local_8g = local_Cg->f0C - local_1Cj->f04;
            local_4i = local_Cg->f10 - local_1Cj->f08;
            local_1Cj->f18 = func_006631F6(local_8g * local_8g + local_4i * local_4i) / 24;
        }
        if (local_Cg->f02 == 70) {
            func_005C00C8(local_Cg->f1C);
        }
        if (local_Cg->f02 == 48) {
            local_1Cj = (S_0051F781_m1C *)(func_005BEBC0((int)func_0051F936) * 32 + (int)&D_00BECDC8[0].f00);
            local_1Cj->f04 = local_Cg->f0C;
            local_1Cj->f06 = local_Cg->f0E;
            local_1Cj->f08 = local_Cg->f10;
            func_00430CA2(411, local_Cg->f1C, 0);
        }
        local_Cg->f02++;
        if (local_Cg->f02 == 80) {
            local_Cg->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051F936 ff7 func_0051F936 */
void func_0051F936(void)
{
    int local_60j;
    int local_5Cj[9];
    s16 local_38h;
    s16 local_34f[2];
    s16 local_30d;
    s16 local_2Ch;
    s16 local_28b[8];
    S_0051F936_m18 *local_18c;
    s16 local_14a;
    int unused_10j;
    S_0051F936_mC *local_Cj;
    int unused_8k;
    s16 local_4i;

    local_Cj = (S_0051F936_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00893800 = func_00688905(0, D_00B4DA74);
    for (local_14a = 0; local_14a < 3; local_14a++) {
        *(s16 *)((char *)&local_2Ch + local_14a * 2) = 0;
        local_34f[local_14a + 1] = 0;
        *(s16 *)((char *)&local_38h + local_14a * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_Cj + 4), (P_00A21A58 *)(int)(char *)((char *)local_28b + 2), (int *)(int)&local_60j);
    local_28b[0] = local_Cj->f02 * 300 + 0x800;
    local_30d = local_28b[0];
    local_38h = local_30d;
    func_00662598((P_009E5084 *)D_00893810, (S_005D2B8F_C *)(int)local_5Cj);
    func_006619F6((S_00663133_8 *)(int)&local_38h, (S_005D2B8F_C *)(int)local_5Cj);
    func_00663133((S_00663133_8 *)(int)&local_38h);
    func_006631C7((S_00660E0B_8 *)(int)&local_38h);
    func_00662E1F(0, 0, 0);
    D_0089380A = local_Cj->f02 * 128;
    D_00B4C7A8 = func_005D1B14((S_005D1B14_8 *)&D_00893800, D_00BD27D8 + 112, 12, D_00B4C7A8);
    if (D_00DB2454) {
    } else {
        if (local_Cj->f02 < 20) {
            for (local_14a = 0; local_14a < 2; local_14a++) {
                local_4i = rand() % 0x1000;
                local_18c = (S_0051F936_m18 *)(func_005BEBC0((int)func_0051FBA1) * 32 + (int)&D_00BECDC8[0].f00);
                local_18c->f04 = local_Cj->f04 + (func_00661FF8(local_4i) * 600 >> 12);
                local_18c->f06 = local_Cj->f06 + local_Cj->f02 * 50 + rand() % 800 + (-1000);
                local_18c->f08 = local_Cj->f08 + (func_00661FBD(local_4i) * 600 >> 12);
                local_18c->f1A = 0;
            }
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 30) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051FBA1 ff7 func_0051FBA1 */
void func_0051FBA1(void)
{
    int local_Cb;
    int local_8;
    S_0051FBA1_m4 *local_4i;

    local_4i = (S_0051FBA1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = 3;
    local_8 = 4;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f1A ? 0x2000 : 0x3000, 0);
    D_008937FC = local_4i->f02;
    D_008937F0 = func_00688985(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00B4DA74);
    D_008937F4 = func_00688945(*(int *)((char *)&local_Cb + local_4i->f1A * 4), D_00B4DA74);
    D_00B4C7A8 = func_005D1F6B((S_005D1F6B_8 *)&D_008937F0, D_00BD27D8 + 112, 12, D_00B4C7A8);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f1A) {
            local_4i->f06 += 20;
        }
        if (D_008937F0) {
            local_4i->f02++;
            if (local_4i->f02 >= D_008937F0->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0051FCC6 ff7 func_0051FCC6 */
void func_0051FCC6(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    int local_38e;
    s16 local_34g[2];
    s16 local_30e;
    int local_2Ce[4];
    int local_1Cc[2];
    int local_14a[2];
    S_0051FCC6_mC *local_Cj;
    s16 local_8h;
    S_0051FCC6_m4 *local_4i;

    local_4i = (S_0051FCC6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 2)) {
            local_8h = (func_00661FF8(local_4i->f02 * 64) * 320 >> 12) + 320;
            local_Cj = (S_0051FCC6_mC *)(func_0052018C() * 32 + (int)D_00B4C7B0);
            local_Cj->f04 = local_4i->f04;
            local_Cj->f06 = local_4i->f06;
            local_Cj->f08 = local_4i->f08;
            local_Cj->f1A = local_4i->f02 >> 1;
            local_Cj->f18 = local_8h * 10 + 0x1000;
            local_Cj->f16 = local_8h;
            local_Cj->f14 = rand() % 0x1000;
            local_34g[0] = 0;
            local_34g[1] = 0;
            local_30e = local_4i->f18;
            local_40k[0] = 0;
            local_40k[1] = -func_00661FF8(local_4i->f02 * 136) / 16;
            local_3Ck = 512;
            func_00662792((S_00662792_8 *)(int)local_40k, (S_00660E0B_8 *)(int)local_2Ce);
            func_0066217C(local_4i->f14, (S_005D2B8F_C *)(int)local_2Ce);
            *(int *)((char *)local_14a + 2) = 0;
            *(int *)((char *)local_1Cc + 6) = *(int *)((char *)local_14a + 2);
            *(int *)((char *)local_1Cc + 2) = *(int *)((char *)local_1Cc + 6);
            func_00663133((S_00663133_8 *)(int)local_2Ce);
            func_006631C7((S_00660E0B_8 *)(int)local_2Ce);
            func_00662A63((P_009E5084 *)(int)local_34g, (S_00662A63_C *)((int)local_Cj + 12), (int *)(int)&local_38e);
        }
        local_4i->f02++;
        if (local_4i->f02 == 32) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0051FE8D ff7 func_0051FE8D */
void func_0051FE8D(void)
{
    s16 local_8a;
    S_0051FE8D_m4 *local_4i;

    local_4i = (S_0051FE8D_m4 *)D_00B4C7B0;
    for (local_8a = 0; local_8a < 150; local_8a++) {
        local_4i->f02 = 0;
        local_4i->f00 = 0;
        local_4i += 8;
    }
    func_005BEBC0((int)func_0051FEE7);
}

/* @draft 0x0051FEE7 ff7 func_0051FEE7 */
void func_0051FEE7(void)
{
    S_0051FEE7_m8 *local_8a;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = (S_0051FEE7_m8 *)D_00B4C7B0;
    for (D_00B4C7AC = 0; D_00B4C7AC < 150; D_00B4C7AC++) {
        if (local_8a->f00 == 1) {
            func_0051FF81();
            if (local_8a->f00 == -1) {
                local_8a->f02 = 0;
                local_8a->f00 = 0;
            }
        }
        local_8a += 8;
    }
    if (D_00B4DA78 == 1) {
        *local_4i = 0xffff;
    }
}

/* @draft 0x0051FF81 ff7 func_0051FF81 */
void func_0051FF81(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_0051FF81_m4 *local_4i;

    local_4i = (S_0051FF81_m4 *)(D_00B4C7AC * 32 + (int)D_00B4C7B0);
    D_00893818 = func_00688985(1, D_00B4DA74);
    D_0089381C = func_00688945(1, D_00B4DA74);
    D_00893828 = func_00688985(2, D_00B4DA74);
    D_0089382C = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00893824 = local_4i->f1A;
    D_00B4C7A8 = func_005D1F6B((S_005D1F6B_8 *)&D_00893818, D_00BD27D8 + 112, 12, D_00B4C7A8);
    local_Cb[0] = local_4i->f04 + (func_00661FBD(local_4i->f14) * local_4i->f16 >> 12);
    local_Cb[1] = local_4i->f06 + (func_00661FF8(local_4i->f14) * local_4i->f16 >> 12);
    local_8 = local_4i->f08;
    func_005D2AB4((P_009E5084 *)(int)local_Cb, local_4i->f18, 0);
    D_00893834 = local_4i->f02 % D_00893818->f00->f04;
    D_00B4C7A8 = func_005D1F6B((S_005D1F6B_8 *)&D_00893828, D_00BD27D8 + 112, 12, D_00B4C7A8);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f14 += 256;
        if (D_00893818) {
            local_4i->f02++;
            if (local_4i->f02 >> 1 >= D_00893818->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0052018C ff7 func_0052018C */
s16 func_0052018C(void)
{
    s16 local_8a;
    s16 *local_4i;

    local_4i = (s16 *)D_00B4C7B0;
    for (local_8a = 0; local_8a < 150; local_8a++) {
        if (!*local_4i) {
            *local_4i = 1;
            return local_8a;
        }
        local_4i += 16;
    }
    local_8a = 0;
    func_00430CA2(6, -1, 64);
    return 0;
}
