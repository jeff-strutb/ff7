#include "game.h"

/* @draft 0x0055F750 ff7 func_0055F750 */
void func_0055F750(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B65640) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089E9B8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/ONPA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B65640, local_18e);
    }
}

/* @draft 0x0055F7E0 ff7 func_0055F7E0 */
void func_0055F7E0(int arg0, int arg1)
{
    func_0055F7F5(arg0, arg1);
}

/* @draft 0x0055F7F5 ff7 func_0055F7F5 */
void func_0055F7F5(int arg0, int arg1)
{
    func_0055F750();
    func_005BFCAE(arg0, arg1, 4, (int)func_0055F82A);
    func_00430CA2(280, arg1, 64);
}

/* @draft 0x0055F82A ff7 func_0055F82A */
void func_0055F82A(int arg0, int arg1)
{
    S_0055F82A_mC *local_Cd;
    int unused_8l[2];

    local_Cd = (S_0055F82A_mC *)(func_005BEBC0((int)func_0055F8A2) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_Cd + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_Cd + 12));
    local_Cd->f18 = arg0;
}

/* @draft 0x0055F8A2 ff7 func_0055F8A2 */
void func_0055F8A2(void)
{
    S_0055F8A2_m10 *local_10g;
    int unused_Ck[2];
    S_0055F8A2_m4 *local_4i;

    local_4i = (S_0055F8A2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (local_4i->f02 < 10 && !(local_4i->f02 % 1)) {
        local_10g = (S_0055F8A2_m10 *)(func_005BEBC0((int)func_0055FBA7) * 32 + (int)&D_00BECDC8[0].f00);
        local_10g->f04 = local_4i->f04;
        local_10g->f06 = local_4i->f06;
        local_10g->f08 = local_4i->f08;
        local_10g->f0C = (local_4i->f0C - local_4i->f04) / 20;
        local_10g->f0E = (local_4i->f0E - local_4i->f06) / 20;
        local_10g->f10 = (local_4i->f10 - local_4i->f08) / 20;
        local_10g->f14 = 0x800;
    }
    if (local_4i->f02 >= 16 && local_4i->f02 < 24) {
        local_10g = (S_0055F8A2_m10 *)(func_005BEBC0((int)func_0055FAAC) * 32 + (int)&D_00BECDC8[0].f00);
        local_10g->f0C = func_00661FBD((local_4i->f02 - 16) * 512 - 0x400) * 60 >> 12;
        local_10g->f0E = func_00661FF8((local_4i->f02 - 16) * 512 - 0x400) * 60 >> 12;
        local_10g->f04 = local_4i->f0C + local_10g->f0C * 10;
        local_10g->f06 = local_4i->f0E + local_10g->f0E * 10;
        local_10g->f08 = local_4i->f10;
    }
    local_4i->f02++;
    if (local_4i->f02 == 24) {
        func_005C00C8(local_4i->f18);
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0055FAAC ff7 func_0055FAAC */
void func_0055FAAC(void)
{
    S_0055FAAC_m4 *local_4i;

    local_4i = (S_0055FAAC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E9E0 = func_00688985(1, D_00B65640);
    D_0089E9E4 = func_00428470(3, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_0089E9EC = local_4i->f02;
    D_00B6563C = func_005D1F6B((S_005D1F6B_8 *)&D_0089E9E0, D_00BD27D8 + 112, 12, D_00B6563C);
    if (!D_00DB2454) {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        if (D_0089E9E0) {
            local_4i->f02++;
            if (local_4i->f02 >= D_0089E9E0->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x0055FBA7 ff7 func_0055FBA7 */
void func_0055FBA7(void)
{
    int local_74j[4];
    int local_64h[2];
    int local_5Ch[2];
    S_0055FBA7_m54 *local_54c;
    int local_50d[8];
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_54c = (S_0055FBA7_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089E9F0 = func_00688905(0, D_00B65640);
    func_005D2B8F((P_00A76A1C *)((int)local_54c + 12), (S_005D2B8F_C *)(int)local_30c);
    func_00662598((P_009E5084 *)D_0089EA00, (S_005D2B8F_C *)(int)local_74j);
    func_00661AF5((S_005D2B8F_C *)(int)local_30c, (S_005D2B8F_C *)(int)local_74j, (S_00663133_8 *)(int)local_74j);
    local_8h = local_54c->f14;
    local_Ci = local_8h;
    local_10a = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_74j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_64h + 2) = local_54c->f04;
    *(int *)((char *)local_64h + 6) = local_54c->f06;
    *(int *)((char *)local_5Ch + 2) = local_54c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74j, (S_00660E0B_8 *)(int)local_50d);
    func_00663133((S_00663133_8 *)(int)local_50d);
    func_006631C7((S_00660E0B_8 *)(int)local_50d);
    func_00662E1F(0, 0, 0);
    D_00B6563C = func_005D1B14((S_005D1B14_8 *)&D_0089E9F0, D_00BD27D8 + 112, 12, D_00B6563C);
    if (D_00DB2454) {
    } else {
        local_54c->f04 += local_54c->f0C;
        local_54c->f06 += local_54c->f0E;
        local_54c->f08 += local_54c->f10;
        local_54c->f14 += 400;
        local_54c->f02++;
        if (local_54c->f02 == 20) {
            local_54c->f00 = 0xffff;
        }
    }
}
