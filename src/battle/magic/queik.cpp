#include "game.h"

/* @draft 0x00581940 ff7 func_00581940 */
void func_00581940(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA1EF0) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008A6340;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/queik", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA1EF0, local_18e);
    }
}

/* @draft 0x005819D0 ff7 func_005819D0 */
void func_005819D0(int arg0, int arg1)
{
    func_00581940();
    func_005819EA(arg0, arg1);
}

/* @draft 0x005819EA ff7 func_005819EA */
void func_005819EA(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFCAE(arg0, arg1, 1, (int)func_00581A3C);
    func_005BFF63(32, func_005C00A2(arg0), 71);
}

/* @draft 0x00581A3C ff7 func_00581A3C */
void func_00581A3C(int arg0)
{
    S_00581A3C_m4 *local_4i;

    local_4i = (S_00581A3C_m4 *)(func_005BEBC0((int)func_00581AEC) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 4));
    local_4i->f06 = 0;
    local_4i->f0C = 0;
    local_4i->f0E = D_00BD2828[arg0].f12 + 224;
    if (local_4i->f0E > 0x76c) {
        local_4i->f0E = 0x76c;
    }
    local_4i->f0E = local_4i->f0E / 8;
    local_4i->f10 = arg0;
}

/* @draft 0x00581AEC ff7 func_00581AEC */
void func_00581AEC(void)
{
    s16 local_44j[2];
    s16 local_40h;
    S_00581AEC_m3C *local_3Cl;
    int local_38f;
    int local_34[4];
    int local_24e[2];
    int local_1Cf[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Cl = (S_00581AEC_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44j[0] = 0;
    local_44j[1] = 0;
    local_40h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_44j, (S_00663133_8 *)(int)local_34);
    *(int *)((char *)local_24e + 2) = local_3Cl->f04;
    *(int *)((char *)local_24e + 6) = local_3Cl->f06;
    *(int *)((char *)local_1Cf + 2) = local_3Cl->f08;
    local_38f = (local_3Cl->f0C << 12) / 600;
    local_8h = local_38f;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34, (S_00660E0B_8 *)(int)local_34);
    func_00663133((S_00663133_8 *)(int)local_34);
    func_006631C7((S_00660E0B_8 *)(int)local_34);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(0, D_00BA1EF0);
    local_14p->f04 = 0;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_3Cl->f02 >= 22) {
        local_3Cl->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_3Cl->f02 == 14) {
            func_005C00C8(local_3Cl->f10);
        }
        if (local_3Cl->f02 < 8) {
            local_3Cl->f0C += local_3Cl->f0E;
        } else if (local_3Cl->f02 >= 14) {
            local_3Cl->f0C -= local_3Cl->f0E;
        }
        local_3Cl->f02++;
    }
}
