#include "game.h"

/* @draft 0x005814C0 ff7 func_005814C0 */
void func_005814C0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA1EEC) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_008A62F0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/sailess", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA1EEC, local_18e);
    }
}

/* @draft 0x00581550 ff7 func_00581550 */
void func_00581550(int arg0, int arg1)
{
    func_005814C0();
    func_0058156A(arg0, arg1);
}

/* @draft 0x0058156A ff7 func_0058156A */
void func_0058156A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFCAE(arg0, arg1, 1, (int)func_005815BC);
    func_005BFF63(32, func_005C00A2(arg0), 84);
}

/* @draft 0x005815BC ff7 func_005815BC */
void func_005815BC(int arg0)
{
    S_005815BC_m8 *local_8a;
    int local_4i;

    local_8a = (S_005815BC_m8 *)(func_005BEBC0((int)func_005816AE) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_8a->f0C = 0;
    local_8a->f0E = D_00BD2828[arg0].f160;
    local_4i = D_00BD2828[arg0].f12 + 224;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_8a->f10 = local_4i;
    local_8a->f12 = local_4i / 16;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_8a->f14 = 0;
    local_8a->f16 = (local_4i << 12) / 250 / 8;
    local_8a->f18 = arg0;
}

/* @draft 0x005816AE ff7 func_005816AE */
void func_005816AE(void)
{
    s16 local_74i[2];
    s16 local_70j;
    S_005816AE_m6C *local_6Cj;
    s16 local_68h[2];
    s16 local_64e;
    int unused_60p;
    int local_5Cf[8];
    int local_3Ch[4];
    int local_2Ch[1];
    int local_28b[2];
    int unused_20m;
    s16 local_1Cc[2];
    s16 local_18a;
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_6Cj = (S_005816AE_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74i[0] = 0;
    local_74i[1] = local_6Cj->f0E;
    local_70j = local_6Cj->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_74i, (S_00663133_8 *)(int)local_3Ch);
    local_1Cc[0] = 0;
    local_1Cc[1] = local_6Cj->f0E;
    local_18a = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cc, (S_00663133_8 *)(int)local_5Cf);
    local_68h[0] = 0;
    local_68h[1] = 0;
    local_64e = -local_6Cj->f10;
    func_006616C7((S_005D2B8F_C *)(int)local_5Cf, (P_009E5084 *)(int)local_68h, (S_006616C7_10 *)(int)(char *)((char *)local_2Ch + 2));
    *(int *)((char *)local_2Ch + 2) += local_6Cj->f04;
    *(int *)((char *)local_28b + 2) += local_6Cj->f06;
    *(int *)((char *)local_28b + 6) += local_6Cj->f08;
    local_8i = local_6Cj->f14;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_3Ch, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ch, (S_00660E0B_8 *)(int)local_3Ch);
    func_00663133((S_00663133_8 *)(int)local_3Ch);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ch);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(0, D_00BA1EEC);
    local_14n->f04 = 0;
    local_14n->f08 = 0;
    local_14n->f0A = 128;
    local_14n->f0C = 32;
    local_14n->f0E = 0;
    if (local_6Cj->f02 >= 12) {
        local_14n->f04 = 8;
        local_14n->f0A -= local_6Cj->f02 * 8 + (-96);
        local_14n->f00 = func_00688905(1, D_00BA1EEC);
    }
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_6Cj->f02 >= 28) {
        local_6Cj->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_6Cj->f02 == 20) {
            func_005C00C8(local_6Cj->f18);
        }
        if (local_6Cj->f02 < 8) {
            local_6Cj->f0C += 512;
            local_6Cj->f14 += local_6Cj->f16;
        } else if (local_6Cj->f02 >= 12) {
            local_6Cj->f10 -= local_6Cj->f12;
        }
        local_6Cj->f02++;
    }
}
