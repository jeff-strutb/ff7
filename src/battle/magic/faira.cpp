#include "game.h"

/* @draft 0x005B93F0 ff7 func_005B93F0 */
void func_005B93F0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BD24C0) {
        local_E4o = 8;
        local_4i = (S_00428FFC_mC *)D_008F3F50;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/FAIRA", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BD24C0, local_18e);
    }
}

/* @draft 0x005B9480 ff7 func_005B9480 */
void func_005B9480(int arg0, int arg1)
{
    func_005B93F0();
    D_00BD249C = 0;
    func_005B94A4(arg0, arg1);
}

/* @draft 0x005B94A4 ff7 func_005B94A4 */
void func_005B94A4(int arg0, int arg1)
{
    func_005BFCAE(arg0, arg1, 0, (int)func_005B94D9);
    func_005BFF63(32, func_005C00A2(arg0), 10);
}

/* @draft 0x005B94D9 ff7 func_005B94D9 */
void func_005B94D9(int arg0)
{
    S_005B94D9_mC *local_Cb;
    int unused_8g;
    int local_4i;

    local_Cb = (S_005B94D9_mC *)(func_005BEBC0((int)func_005B9569) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_Cb + 4));
    local_Cb->f06 = 0;
    local_4i = func_005BFF24(arg0);
    local_Cb->f0C = local_4i <= 0x7fff ? local_4i : 0x7fff;
    func_005C00C8(arg0);
}

/* @draft 0x005B9569 ff7 func_005B9569 */
void func_005B9569(void)
{
    int unused_6Ch;
    S_005B9569_m68 *local_68j;
    int local_64[8];
    int local_44h;
    int local_40f;
    int local_3C;
    int local_38c;
    int local_34e;
    int local_30b;
    int local_2Cf;
    int local_28p;
    int unused_24k[4];
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_68j = (S_005B9569_m68 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_44h = 0;
    local_40f = 1;
    local_3C = 2;
    local_38c = 3;
    local_34e = 4;
    local_30b = 5;
    local_2Cf = 6;
    local_28p = 7;
    func_00662598((P_009E5084 *)D_008F3FF0, (S_005D2B8F_C *)D_00BD24A0);
    local_8i = local_68j->f0C;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)D_00BD24A0, (P_00A97BB4 *)(int)&local_10o);
    D_00BD24B2 = local_68j->f04;
    D_00BD24B6 = local_68j->f06;
    D_00BD24BA = local_68j->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00BD24A0, (S_00660E0B_8 *)(int)local_64);
    func_00663133((S_00663133_8 *)(int)local_64);
    func_006631C7((S_00660E0B_8 *)(int)local_64);
    local_14n->f00 = func_00688905(*(int *)((char *)&local_44h + D_00BD249C * 4), D_00BD24C0);
    local_14n->f04 = 8;
    local_14n->f08 = D_00BD24C8[local_68j->f02 & 3];
    if (local_68j->f02 < 8) {
        local_14n->f0A = (local_68j->f02 + 1) * 14;
    } else if (local_68j->f02 < 16) {
        local_14n->f0A = 128;
    } else if (local_68j->f02 < 24) {
        local_14n->f0A = 128 - (local_68j->f02 - 15) * 14;
    } else {
        local_68j->f00 = 0xffff;
        return;
    }
    local_14n->f0C = local_68j->f02 >> 3 & 1 | 0x20;
    local_14n->f0E = 0;
    D_00BD2498 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00BD2498);
    if (!D_00DB2454) {
        local_68j->f02++;
        D_00BD249C = D_00BD249C + 1 & 7;
    }
}
