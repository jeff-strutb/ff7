#include "game.h"

/* @draft 0x00543CB0 ff7 func_00543CB0 */
void func_00543CB0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5E9A0) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_0089A4C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SCORP", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5E9A0, local_18e);
    }
}

/* @draft 0x00543D40 ff7 func_00543D40 */
void func_00543D40(s16 arg0, int arg1)
{
    s16 local_Cb[2];
    s16 local_8;
    S_00543D40_m4 *local_4i;

    D_00B5E994 = arg0;
    func_00543CB0();
    local_4i = (S_00543D40_m4 *)(func_005BEBC0((int)func_00543E37) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2EB0(arg0, (S_005D2EB0_C *)((int)local_4i + 12));
    local_Cb[0] = local_4i->f0C - local_4i->f04;
    local_Cb[1] = local_4i->f0E - local_4i->f06;
    local_8 = local_4i->f10 - local_4i->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_Cb, (S_005D2B8F_C *)D_00B5E968);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x400, 10);
    func_00430CA2(98, arg1, 64);
}

/* @draft 0x00543E37 ff7 func_00543E37 */
void func_00543E37(void)
{
    S_00543E37_m10 *local_10i;
    s16 local_Cd;
    S_00543E37_m8 *local_8e;
    s16 local_4i;

    local_8e = (S_00543E37_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_8e->f02) {
            D_00B5E988 = local_8e->f0C - local_8e->f04;
            D_00B5E98A = local_8e->f0E - local_8e->f06;
            D_00B5E98C = local_8e->f10 - local_8e->f08;
            local_4i = func_006631F6(D_00B5E988 * D_00B5E988 + D_00B5E98A * D_00B5E98A + D_00B5E98C * D_00B5E98C);
            for (local_Cd = 0; local_Cd < 4; local_Cd++) {
                local_10i = (S_00543E37_m10 *)(func_005BEBC0((int)func_00544049) * 32 + (int)&D_00BECDC8[0].f00);
                local_10i->f04 = local_8e->f04;
                local_10i->f06 = local_8e->f06;
                local_10i->f08 = local_8e->f08;
                local_10i->f0E = func_00662033(local_8e->f0C - local_8e->f04, local_8e->f10 - local_8e->f08);
                local_10i->f14 = local_4i * 0x1500 / 0xaf0;
                local_10i->f16 = local_Cd;
                local_10i->f18 = local_4i;
            }
        }
        if (local_8e->f02 == 32) {
            for (local_Cd = 0; local_Cd < 10; local_Cd++) {
                if (D_00BEE7A8 & 1 << local_Cd) {
                    func_005C00C8(local_Cd);
                }
            }
        }
        local_8e->f02++;
        if (local_8e->f02 == 40) {
            local_8e->f00 = 0xffff;
            func_005BFBD5(0, 10);
        }
    }
}

/* @draft 0x00544049 ff7 func_00544049 */
void func_00544049(void)
{
    s16 local_58i[2];
    s16 local_54j;
    s16 local_50g[2];
    s16 local_4Ck;
    int local_48e[4];
    int local_38f[2];
    int local_30d[2];
    S_00544049_m28 *local_28e;
    int local_24b;
    s16 local_20c[2];
    s16 local_1Cc;
    S_00544049_m18 *local_18a;
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_18a = (S_00544049_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14n = (local_18a->f16 >> 1) * 2 + (-1);
    local_58i[0] = func_00661FF8(local_18a->f02 * 256) / 40 * local_14n;
    local_20c[0] = local_58i[0];
    local_58i[1] = (func_00661FF8(local_18a->f02 * 128) >> 4) * local_14n;
    local_20c[1] = local_58i[1];
    local_54j = 0;
    local_1Cc = local_54j;
    local_58i[0] -= 0x400;
    func_00662598((P_009E5084 *)(int)local_58i, (S_005D2B8F_C *)(int)local_48e);
    func_00661AF5((S_005D2B8F_C *)D_00B5E968, (S_005D2B8F_C *)(int)local_48e, (S_00663133_8 *)(int)local_48e);
    local_Ck = local_18a->f14;
    local_8i = local_18a->f16 % 2 ? 0x4000 : 0x3000;
    local_10o = local_8i;
    func_00662E50((S_005D2B8F_C *)(int)local_48e, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_38f + 2) = local_18a->f04;
    *(int *)((char *)local_38f + 6) = local_18a->f06;
    *(int *)((char *)local_30d + 2) = local_18a->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48e, (S_00660E0B_8 *)(int)local_48e);
    func_00663133((S_00663133_8 *)(int)local_48e);
    func_006631C7((S_00660E0B_8 *)(int)local_48e);
    func_00662E1F(0, 0, 0);
    if (!(local_18a->f16 % 2)) {
        D_0089A528 = func_00688905(1, D_00B5E9A0);
    } else {
        D_0089A528 = func_00688905(0, D_00B5E9A0);
    }
    D_0089A532 = !(local_18a->f16 % 2) ? 0x1000 - D_00B5E9A4 * 32 : 0x1000 - D_00B5E9A4 * 24;
    D_00B5E990 = func_005D1B14((S_005D1B14_8 *)&D_0089A528, D_00BD27D8 + 112, 12, D_00B5E990);
    if (D_00DB2454) {
        return;
    }
    if (!(local_18a->f16 % 2)) {
        local_28e = (S_00544049_m28 *)(func_005BEBC0((int)func_005443E3) * 32 + (int)&D_00BECDC8[0].f00);
        local_28e->f04 = local_18a->f04;
        local_28e->f06 = local_18a->f06;
        local_28e->f08 = local_18a->f08;
        local_50g[0] = 0;
        local_50g[1] = 0;
        local_4Ck = local_18a->f18;
        func_00662598((P_009E5084 *)(int)local_20c, (S_005D2B8F_C *)(int)local_48e);
        func_00661AF5((S_005D2B8F_C *)D_00B5E968, (S_005D2B8F_C *)(int)local_48e, (S_00663133_8 *)(int)local_48e);
        *(int *)((char *)local_38f + 2) = local_28e->f04;
        *(int *)((char *)local_38f + 6) = local_28e->f06;
        *(int *)((char *)local_30d + 2) = local_28e->f08;
        func_00663133((S_00663133_8 *)(int)local_48e);
        func_006631C7((S_00660E0B_8 *)(int)local_48e);
        func_00662A63((P_009E5084 *)(int)local_50g, (S_00662A63_C *)((int)local_28e + 4), (int *)(int)&local_24b);
        local_28e->f0C = 0;
        local_28e->f0E = local_18a->f0E;
        local_28e->f10 = 0;
        local_28e->f1A = 0;
    }
    if (local_18a->f02 < 8) {
        D_00B5E9A4++;
    }
    if (local_18a->f02 > 24) {
        D_00B5E9A4--;
    }
    local_18a->f02++;
    if (local_18a->f02 == 32) {
        local_18a->f00 = 0xffff;
    }
}

/* @draft 0x005443E3 ff7 func_005443E3 */
void func_005443E3(void)
{
    S_005443E3_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_005443E3_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = 2;
    local_4i = 3;
    func_005D2AB4((P_009E5084 *)((int)local_Cb + 4), 0x2400, 0);
    D_0089A518 = func_00688985(*(int *)((char *)&local_8 + local_Cb->f1A * 4), D_00B5E9A0);
    D_0089A51C = func_00688945(*(int *)((char *)&local_8 + local_Cb->f1A * 4), D_00B5E9A0);
    D_0089A524 = local_Cb->f02;
    D_00B5E990 = func_005D1F6B((S_005D1F6B_8 *)&D_0089A518, D_00BD27D8 + 112, 12, D_00B5E990);
    if (!D_00DB2454 && D_0089A518) {
        local_Cb->f02++;
        if (local_Cb->f02 >= D_0089A518->f00->f04) {
            if (!local_Cb->f1A) {
                local_Cb->f1A = 1;
                local_Cb->f02 = 0;
            } else {
                local_Cb->f00 = 0xffff;
            }
        }
    }
}
