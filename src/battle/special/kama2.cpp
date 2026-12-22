#include "game.h"

/* @draft 0x00552C60 ff7 func_00552C60 */
void func_00552C60(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B60764) {
        local_E4o = 7;
        local_4i = (S_00428FFC_mC *)D_0089D250;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/KAMA2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B60764, local_18e);
    }
}

/* @draft 0x00552CF0 ff7 func_00552CF0 */
void func_00552CF0(int arg0, int arg1)
{
    func_00552C60();
    func_005BFCAE(arg0, arg1, 4, (int)func_00552D25);
    func_00430CA2(131, arg1, 64);
}

/* @draft 0x00552D25 ff7 func_00552D25 */
void func_00552D25(int arg0, int arg1)
{
    S_00552D25_m4 *local_4i;

    local_4i = (S_00552D25_m4 *)(func_005BEBC0((int)func_00552D9B) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f31, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x00552D9B ff7 func_00552D9B */
void func_00552D9B(void)
{
    int unused_5Cg[11];
    S_00552D9B_m30 *local_30i;
    int unused_2Ce[2];
    s16 local_24d;
    int unused_20o[2];
    S_00552D9B_m18 *local_18c;
    int unused_14k[2];
    s16 local_Ci[2];
    s16 local_8h;
    int unused_4m;

    local_18c = (S_00552D9B_m18 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_18c->f02) {
            for (local_24d = 0; local_24d < 6; local_24d++) {
                local_30i = (S_00552D9B_m30 *)(func_005BEBC0((int)func_00553250) * 32 + (int)&D_00BECDC8[0].f00);
                local_30i->f04 = local_18c->f04 + rand() % 800 + (-400);
                local_30i->f06 = local_18c->f06 + rand() % 800 + (-400);
                local_30i->f08 = local_18c->f08 + rand() % 800 + (-400);
                local_30i = (S_00552D9B_m30 *)(func_005BEBC0((int)func_0055332A) * 32 + (int)&D_00BECDC8[0].f00);
                local_30i->f04 = (local_18c->f04 + local_18c->f0C) / 2;
                local_30i->f06 = (local_18c->f06 + local_18c->f0E) / 2;
                local_30i->f08 = (local_18c->f08 + local_18c->f10) / 2;
                local_30i->f0C = 0;
                local_30i->f0E = func_00662033(local_18c->f0C - local_18c->f04, local_18c->f10 - local_18c->f08);
                local_30i->f10 = rand() % 0x400;
                local_Ci[0] = local_18c->f0C - local_18c->f04;
                local_Ci[1] = local_18c->f0E - local_18c->f06;
                local_8h = local_18c->f10 - local_18c->f08;
                local_30i->f1A = func_006631F6(local_Ci[0] * local_Ci[0] + local_Ci[1] * local_Ci[1] + local_8h * local_8h) >> 1;
                local_30i->f16 = 0;
                local_30i->f18 = local_24d % 2 ? -1 : 1;
            }
        }
        if (local_18c->f02 == 17) {
            func_00438B54(D_00BEE490, 9, 0x1800);
            func_005C00C8(local_18c->f1C);
        }
        if (local_18c->f02 > 13 && local_18c->f02 < 17) {
            for (local_24d = 0; local_24d < 2; local_24d++) {
                local_30i = (S_00552D9B_m30 *)(func_005BEBC0((int)func_00553147) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_18c->f1C, D_00BD2828[D_00BEE490].f2B, (P_00BADF18 *)((int)local_30i + 4));
                local_30i->f04 += rand() % 1000 - 500;
                local_30i->f06 += rand() % 1000 - 500;
                local_30i->f08 += rand() % 1000 - 500;
                local_30i->f18 = rand() % 5;
            }
        }
        local_18c->f02++;
        if (local_18c->f02 == 40) {
            local_18c->f00 = 0xffff;
        }
    }
}

/* @draft 0x00553147 ff7 func_00553147 */
void func_00553147(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    S_00553147_m4 *local_4i;

    local_4i = (S_00553147_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18 = 2;
    local_14g = 3;
    local_10e = 4;
    local_Cg = 5;
    local_8g = 6;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x3000, 0);
    D_0089D2EC = local_4i->f02;
    D_0089D2E0 = func_00688985(*(int *)((char *)&local_18 + local_4i->f18 * 4), D_00B60764);
    D_0089D2E4 = func_00688945(*(int *)((char *)&local_18 + local_4i->f18 * 4), D_00B60764);
    D_00B60760 = func_005D1F6B((S_005D1F6B_8 *)&D_0089D2E0, D_00BD27D8 + 112, 12, D_00B60760);
    if (!D_00DB2454 && D_0089D2E0) {
        local_4i->f02++;
        if (local_4i->f02 >= D_0089D2E0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00553250 ff7 func_00553250 */
void func_00553250(void)
{
    S_00553250_m4 *local_4i;

    local_4i = (S_00553250_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089D2F0 = func_00688985(1, D_00B60764);
    D_0089D2F4 = func_00688945(1, D_00B60764);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1600, 0);
    D_0089D2FC = local_4i->f02;
    D_00B60760 = func_005D1F6B((S_005D1F6B_8 *)&D_0089D2F0, D_00BD27D8 + 112, 12, D_00B60760);
    if (!D_00DB2454) {
        local_4i->f06 -= 50;
        local_4i->f02++;
        if (local_4i->f02 >= D_0089D2F0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0055332A ff7 func_0055332A */
void func_0055332A(void)
{
    int local_78i;
    s16 local_74g[2];
    s16 local_70h;
    s16 local_6Ch[2];
    s16 local_68f;
    int local_64c[4];
    int local_54d[2];
    int local_4Cd[2];
    int unused_44l[3];
    S_0055332A_m38 *local_38;
    int local_34a[9];
    P_00824EA0 *local_10n;
    int local_Cj;
    s16 local_8h[2];
    s16 local_4i[2];

    local_38 = (S_0055332A_m38 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10n = 0;
    local_Cj = 0;
    local_8h[0] = 0;
    local_8h[1] = 128;
    local_4i[0] = 32;
    local_4i[1] = 0;
    local_10n = func_00688905(0, D_00B60764);
    local_6Ch[0] = func_00661FF8((local_38->f16 << 12) / 35 + 0x800) * local_38->f1A >> 12;
    local_68f = func_00661FBD((local_38->f16 << 12) / 35 + 0x800) * local_38->f1A >> 12;
    local_6Ch[1] = 0;
    func_00662598((P_009E5084 *)((int)local_38 + 12), (S_005D2B8F_C *)(int)local_64c);
    *(int *)((char *)local_54d + 2) = local_38->f04;
    *(int *)((char *)local_54d + 6) = local_38->f06;
    *(int *)((char *)local_4Cd + 2) = local_38->f08;
    func_00663133((S_00663133_8 *)(int)local_64c);
    func_006631C7((S_00660E0B_8 *)(int)local_64c);
    func_00662A63((P_009E5084 *)(int)local_6Ch, (S_00662A63_C *)(int)local_6Ch, (int *)(int)&local_78i);
    local_74g[0] = 0;
    local_74g[1] = local_38->f02 * 0x400;
    local_70h = local_38->f10;
    func_00662792((S_00662792_8 *)(int)local_74g, (S_00660E0B_8 *)(int)local_64c);
    func_0066217C(local_38->f0E, (S_005D2B8F_C *)(int)local_64c);
    func_00662E50((S_005D2B8F_C *)(int)local_64c, (P_00A97BB4 *)D_0089D300);
    *(int *)((char *)local_54d + 2) = local_6Ch[0];
    *(int *)((char *)local_54d + 6) = local_6Ch[1];
    *(int *)((char *)local_4Cd + 2) = local_68f;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_64c, (S_00660E0B_8 *)(int)local_34a);
    func_00663133((S_00663133_8 *)(int)local_34a);
    func_006631C7((S_00660E0B_8 *)(int)local_34a);
    D_00B60760 = func_005D1B14((S_005D1B14_8 *)(int)&local_10n, D_00BD27D8 + 112, 12, D_00B60760);
    if (D_00DB2454) {
    } else {
        local_38->f16 += local_38->f18;
        local_38->f02++;
        if (local_38->f02 == 35) {
            local_38->f00 = 0xffff;
        }
    }
}
