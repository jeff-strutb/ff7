#include "game.h"

/* @draft 0x0055C8B0 ff7 func_0055C8B0 */
void func_0055C8B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B645E8) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_0089E5E0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/MGBEAM", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B645E8, local_18e);
    }
}

/* @draft 0x0055C940 ff7 func_0055C940 */
void func_0055C940(int arg0, int arg1)
{
    func_0055C955(arg0, arg1);
}

/* @draft 0x0055C955 ff7 func_0055C955 */
void func_0055C955(int arg0, int arg1)
{
    func_0055C8B0();
    func_005BFCAE(arg0, arg1, 4, (int)func_0055C987);
    func_00430CA2(101, arg1, 0);
}

/* @draft 0x0055C987 ff7 func_0055C987 */
void func_0055C987(int arg0, int arg1)
{
    S_0055C987_mC *local_Cb;
    s16 local_8[2];
    s16 local_4i;

    local_Cb = (S_0055C987_mC *)(func_005BEBC0((int)func_0055CA67) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f31, (P_00BADF18 *)((int)local_Cb + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_Cb + 12));
    local_Cb->f1C = arg0;
    local_8[0] = (local_Cb->f0C - local_Cb->f04) / 8;
    local_8[1] = (local_Cb->f0E - local_Cb->f06) / 8;
    local_4i = (local_Cb->f10 - local_Cb->f08) / 8;
    func_005D2B8F((P_00A76A1C *)(int)local_8, (S_005D2B8F_C *)D_00B645C0);
}

/* @draft 0x0055CA67 ff7 func_0055CA67 */
void func_0055CA67(void)
{
    int unused_54d[2];
    int local_4Cj;
    s16 local_48h[2];
    s16 local_44e;
    int unused_40o[8];
    S_0055CA67_m20 *local_20e;
    int unused_1Ca;
    s16 local_18c;
    s16 local_14a[2];
    s16 local_10n;
    S_0055CA67_mC *local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    local_Cj = (S_0055CA67_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_Cj->f02) {
            local_48h[0] = 0;
            local_48h[1] = 0;
            local_44e = 500;
            D_00B645D2 = local_Cj->f04;
            D_00B645D6 = local_Cj->f06;
            D_00B645DA = local_Cj->f08;
            func_00663133((S_00663133_8 *)D_00B645C0);
            func_006631C7((S_00660E0B_8 *)D_00B645C0);
            func_00662A63((P_009E5084 *)(int)local_48h, (S_00662A63_C *)((int)local_Cj + 4), (int *)(int)&local_4Cj);
            local_20e = (S_0055CA67_m20 *)(func_005BEBC0((int)func_0055CE0E) * 32 + (int)&D_00BECDC8[0].f00);
            local_20e->f04 = local_Cj->f04;
            local_20e->f06 = local_Cj->f06;
            local_20e->f08 = local_Cj->f08;
        }
        if (local_Cj->f02 < 15) {
            D_00B645D2 = local_Cj->f04;
            D_00B645D6 = local_Cj->f06;
            D_00B645DA = local_Cj->f08;
            func_00663133((S_00663133_8 *)D_00B645C0);
            func_006631C7((S_00660E0B_8 *)D_00B645C0);
            local_14a[0] = (local_Cj->f0C - local_Cj->f04) / 8;
            local_14a[1] = (local_Cj->f0E - local_Cj->f06) / 8;
            local_10n = (local_Cj->f10 - local_Cj->f08) / 8;
            for (local_18c = 0; local_18c < 3; local_18c++) {
                local_20e = (S_0055CA67_m20 *)(func_005BEBC0((int)func_0055D04D) * 32 + (int)&D_00BECDC8[0].f00);
                local_8h[0] = func_00661FBD(local_Cj->f02 * 512 + local_18c * 0x555) >> 5;
                local_8h[1] = func_00661FF8(local_Cj->f02 * 512 + local_18c * 0x555) >> 5;
                local_4i = rand() % 100 - 50;
                func_00662A63((P_009E5084 *)(int)local_8h, (S_00662A63_C *)((int)local_20e + 4), (int *)(int)&local_4Cj);
                local_20e->f0C = local_14a[0];
                local_20e->f0E = local_14a[1];
                local_20e->f10 = local_10n;
            }
        }
        if (local_Cj->f02 > 8 && local_Cj->f02 < 28) {
            local_20e = (S_0055CA67_m20 *)(func_005BEBC0((int)func_0055CF6C) * 32 + (int)&D_00BECDC8[0].f00);
            func_005D2D70(local_Cj->f1C, D_00BD2828[D_00BEE490].f2B, (P_00BADF18 *)((int)local_20e + 4));
            local_20e->f04 += rand() % 800 - 400;
            local_20e->f06 += rand() % 800 - 400;
            local_20e->f08 += rand() % 800 - 400;
            local_20e->f14 = 0x3000;
            local_20e->f16 = -D_00BD2828[D_00BEE490].f12;
        }
        if (local_Cj->f02 == 15) {
            func_005C00C8(local_Cj->f1C);
        }
        local_Cj->f02++;
        if (local_Cj->f02 == 40) {
            local_Cj->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055CE0E ff7 func_0055CE0E */
void func_0055CE0E(void)
{
    int local_24i[4];
    int local_14e[2];
    int local_Ch[2];
    S_0055CE0E_m4 *local_4i;

    local_4i = (S_0055CE0E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E620 = func_00688985(2, D_00B645E8);
    D_0089E624 = func_00688945(2, D_00B645E8);
    func_00662598((P_009E5084 *)D_0089E630, (S_005D2B8F_C *)(int)local_24i);
    func_00661AF5((S_005D2B8F_C *)D_00B645C0, (S_005D2B8F_C *)(int)local_24i, (S_00663133_8 *)(int)local_24i);
    func_00662E50((S_005D2B8F_C *)(int)local_24i, (P_00A97BB4 *)D_0089E638);
    *(int *)((char *)local_14e + 2) = local_4i->f04;
    *(int *)((char *)local_14e + 6) = local_4i->f06;
    *(int *)((char *)local_Ch + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_24i, (S_00660E0B_8 *)(int)local_24i);
    func_00663133((S_00663133_8 *)(int)local_24i);
    func_006631C7((S_00660E0B_8 *)(int)local_24i);
    if (D_0089E620) {
        D_0089E62C = local_4i->f02 % D_0089E620->f00->f04;
    }
    D_00B645E4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089E620, D_00BD27D8 + 112, 12, D_00B645E4);
    if (!D_00DB2454) {
        if (D_0089E620) {
            local_4i->f02++;
            if (local_4i->f02 >= D_0089E620->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        } else {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055CF6C ff7 func_0055CF6C */
void func_0055CF6C(void)
{
    S_0055CF6C_m4 *local_4i;

    local_4i = (S_0055CF6C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E648 = func_00688985(1, D_00B645E8);
    D_0089E64C = func_00688945(1, D_00B645E8);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, local_4i->f16);
    D_0089E654 = local_4i->f02;
    D_00B645E4 = func_005D1F6B((S_005D1F6B_8 *)&D_0089E648, D_00BD27D8 + 112, 12, D_00B645E4);
    if (!D_00DB2454) {
        if (D_0089E648) {
            local_4i->f02++;
            if (local_4i->f02 >= D_0089E648->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        } else {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055D04D ff7 func_0055D04D */
void func_0055D04D(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_0055D04D_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_0055D04D_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E668 = func_00688905(0, D_00B645E8);
    func_0066239E((P_00B3F1F0 *)D_0089E678, (S_00663133_8 *)(int)local_54g);
    func_00661AF5((S_005D2B8F_C *)D_00B645C0, (S_005D2B8F_C *)(int)local_54g, (S_00663133_8 *)(int)local_54g);
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)D_0089E658);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_54g);
    func_00663133((S_00663133_8 *)(int)local_54g);
    func_006631C7((S_00660E0B_8 *)(int)local_54g);
    func_00662E1F(0, 0, 0);
    D_00B645E4 = func_005D1B14((S_005D1B14_8 *)&D_0089E668, D_00BD27D8 + 112, 12, D_00B645E4);
    if (D_00DB2454) {
    } else {
        local_24o->f04 += local_24o->f0C;
        local_24o->f06 += local_24o->f0E;
        local_24o->f08 += local_24o->f10;
        local_24o->f02++;
        if (local_24o->f02 == 7) {
            local_24o->f00 = 0xffff;
        }
    }
}
