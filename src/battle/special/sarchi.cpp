#include "game.h"

/* @draft 0x0055E250 ff7 func_0055E250 */
void func_0055E250(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B64648) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_0089E860;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/SARCHI", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B64648, local_18e);
    }
}

/* @draft 0x0055E2E0 ff7 func_0055E2E0 */
void func_0055E2E0(int arg0, int arg1)
{
    func_0055E250();
    func_005BFCAE(arg0, arg1, 4, (int)func_0055E33E);
    D_00BF757A = 0;
    D_00BF7579 = D_00BF757A;
    D_00BF7578 = D_00BF7579;
    func_005BFBD5(0x400, 10);
    func_00430CA2(98, arg1, 64);
}

/* @draft 0x0055E33E ff7 func_0055E33E */
void func_0055E33E(int arg0, int arg1)
{
    s16 local_Cb[2];
    s16 local_8;
    S_0055E33E_m4 *local_4i;

    local_4i = (S_0055E33E_m4 *)(func_005BEBC0((int)func_0055E403) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f34, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_Cb[0] = local_4i->f0C - local_4i->f04;
    local_Cb[1] = local_4i->f0E - local_4i->f06;
    local_8 = local_4i->f10 - local_4i->f08;
    func_005D2B8F((P_00A76A1C *)(int)local_Cb, (S_005D2B8F_C *)D_00B64610);
    local_4i->f18 = arg0;
}

/* @draft 0x0055E403 ff7 func_0055E403 */
void func_0055E403(void)
{
    int unused_48c[11];
    S_0055E403_m1C *local_1Ci;
    int unused_18p;
    s16 local_14c;
    S_0055E403_m10 *local_10a;
    s16 local_Cj;
    int unused_8l[2];

    local_10a = (S_0055E403_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_10a->f02) {
            D_00B64630 = local_10a->f0C - local_10a->f04;
            D_00B64632 = local_10a->f0E - local_10a->f06;
            D_00B64634 = local_10a->f10 - local_10a->f08;
            local_Cj = func_006631F6(D_00B64630 * D_00B64630 + D_00B64632 * D_00B64632 + D_00B64634 * D_00B64634);
            for (local_14c = 0; local_14c < 4; local_14c++) {
                local_1Ci = (S_0055E403_m1C *)(func_005BEBC0((int)func_0055E5E1) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ci->f04 = local_10a->f04;
                local_1Ci->f06 = local_10a->f06;
                local_1Ci->f08 = local_10a->f08;
                local_1Ci->f0E = func_00662033(local_10a->f0C - local_10a->f04, local_10a->f10 - local_10a->f08);
                local_1Ci->f14 = local_Cj * 0x1500 / 0xaf0;
                local_1Ci->f16 = local_14c;
                local_1Ci->f1C = local_Cj;
            }
        }
        if (local_10a->f02 == 16) {
            func_005C00C8(local_10a->f18);
        }
        local_10a->f02++;
        if (local_10a->f02 == 40) {
            local_10a->f00 = 0xffff;
            func_005BFBD5(0, 10);
        }
    }
}

/* @draft 0x0055E5E1 ff7 func_0055E5E1 */
void func_0055E5E1(void)
{
    s16 local_80i[2];
    s16 local_7Cm;
    s16 local_78f[2];
    s16 local_74h;
    int local_70e[4];
    int local_60f[2];
    int local_58f[2];
    S_0055E5E1_m50 *local_50c;
    int unused_4Ca[2];
    int local_44a;
    s16 local_40c[2];
    s16 local_3Cc;
    S_0055E5E1_m38 *local_38;
    int unused_34j[8];
    s16 local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_38 = (S_0055E5E1_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14n = (local_38->f16 >> 1) * 2 + (-1);
    local_80i[0] = func_00661FF8(local_38->f02 * 256) / 40 * local_14n;
    local_40c[0] = local_80i[0];
    local_80i[1] = (func_00661FF8(local_38->f02 * 128) >> 5) * local_14n;
    local_40c[1] = local_80i[1];
    local_7Cm = 0;
    local_3Cc = local_7Cm;
    local_80i[0] -= 0x400;
    func_00662598((P_009E5084 *)(int)local_80i, (S_005D2B8F_C *)(int)local_70e);
    func_00661AF5((S_005D2B8F_C *)D_00B64610, (S_005D2B8F_C *)(int)local_70e, (S_00663133_8 *)(int)local_70e);
    local_Ck = local_38->f14;
    local_8i = local_38->f16 % 2 ? 0x1e00 : 0x1400;
    local_10o = local_8i;
    func_00662E50((S_005D2B8F_C *)(int)local_70e, (P_00A97BB4 *)(int)&local_10o);
    *(int *)((char *)local_60f + 2) = local_38->f04;
    *(int *)((char *)local_60f + 6) = local_38->f06;
    *(int *)((char *)local_58f + 2) = local_38->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_70e, (S_00660E0B_8 *)(int)local_70e);
    func_00663133((S_00663133_8 *)(int)local_70e);
    func_006631C7((S_00660E0B_8 *)(int)local_70e);
    func_00662E1F(0, 0, 0);
    if (!(local_38->f16 % 2)) {
        D_0089E8C0 = func_00688905(1, D_00B64648);
    } else {
        D_0089E8C0 = func_00688905(0, D_00B64648);
    }
    D_0089E8CA = !(local_38->f16 % 2) ? 0x1000 - D_00B6464C * 32 : 0x1000 - D_00B6464C * 24;
    D_00B64638 = func_005D1B14((S_005D1B14_8 *)&D_0089E8C0, D_00BD27D8 + 112, 12, D_00B64638);
    if (D_00DB2454) {
        return;
    }
    if (!(local_38->f16 % 2)) {
        local_50c = (S_0055E5E1_m50 *)(func_005BEBC0((int)func_0055E97A) * 32 + (int)&D_00BECDC8[0].f00);
        local_50c->f04 = local_38->f04;
        local_50c->f06 = local_38->f06;
        local_50c->f08 = local_38->f08;
        local_78f[0] = 0;
        local_78f[1] = 0;
        local_74h = local_38->f1C;
        func_00662598((P_009E5084 *)(int)local_40c, (S_005D2B8F_C *)(int)local_70e);
        func_00661AF5((S_005D2B8F_C *)D_00B64610, (S_005D2B8F_C *)(int)local_70e, (S_00663133_8 *)(int)local_70e);
        *(int *)((char *)local_60f + 2) = local_50c->f04;
        *(int *)((char *)local_60f + 6) = local_50c->f06;
        *(int *)((char *)local_58f + 2) = local_50c->f08;
        func_00663133((S_00663133_8 *)(int)local_70e);
        func_006631C7((S_00660E0B_8 *)(int)local_70e);
        func_00662A63((P_009E5084 *)(int)local_78f, (S_00662A63_C *)((int)local_50c + 4), (int *)(int)&local_44a);
        local_50c->f0C = 0;
        local_50c->f0E = local_38->f0E;
        local_50c->f10 = 0;
    }
    if (local_38->f02 < 8) {
        D_00B6464C++;
    }
    if (local_38->f02 > 24) {
        D_00B6464C--;
    }
    local_38->f02++;
    if (local_38->f02 == 32) {
        local_38->f00 = 0xffff;
    }
}

/* @draft 0x0055E97A ff7 func_0055E97A */
void func_0055E97A(void)
{
    S_0055E97A_m4 *local_4i;

    local_4i = (S_0055E97A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E8B0 = func_00688985(2, D_00B64648);
    D_0089E8B4 = func_00688945(2, D_00B64648);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1800, 0);
    D_0089E8BC = local_4i->f02;
    D_00B64638 = func_005D1F6B((S_005D1F6B_8 *)&D_0089E8B0, D_00BD27D8 + 112, 12, D_00B64638);
    if (!D_00DB2454 && D_0089E8B0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089E8B0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}
