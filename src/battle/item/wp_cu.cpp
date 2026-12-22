#include "game.h"

/* @draft 0x004D3610 ff7 func_004D3610 */
void func_004D3610(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B28E58) {
        local_E4o = 30;
        local_4i = (S_00428FFC_mC *)D_00824A20;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("item/wp_cu", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B28E58, local_18e);
    }
}

/* @draft 0x004D36A0 ff7 func_004D36A0 */
void func_004D36A0(int arg0, int arg1)
{
    D_00B28E34 = 0;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D36C9 ff7 func_004D36C9 */
void func_004D36C9(int arg0, int arg1)
{
    D_00B28E34 = 1;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D36F2 ff7 func_004D36F2 */
void func_004D36F2(int arg0, int arg1)
{
    D_00B28E34 = 2;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D371B ff7 func_004D371B */
void func_004D371B(int arg0, int arg1)
{
    D_00B28E34 = 3;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D3744 ff7 func_004D3744 */
void func_004D3744(int arg0, int arg1)
{
    D_00B28E34 = 4;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D376D ff7 func_004D376D */
void func_004D376D(int arg0, int arg1)
{
    D_00B28E34 = 5;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D3796 ff7 func_004D3796 */
void func_004D3796(int arg0, int arg1)
{
    D_00B28E34 = 6;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D37BF ff7 func_004D37BF */
void func_004D37BF(int arg0, int arg1)
{
    D_00B28E34 = 7;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D37E8 ff7 func_004D37E8 */
void func_004D37E8(int arg0, int arg1)
{
    D_00B28E34 = 8;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D3811 ff7 func_004D3811 */
void func_004D3811(int arg0, int arg1)
{
    D_00B28E34 = 9;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D383A ff7 func_004D383A */
void func_004D383A(int arg0, int arg1)
{
    D_00B28E34 = 10;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D3863 ff7 func_004D3863 */
void func_004D3863(int arg0, int arg1)
{
    D_00B28E34 = 11;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D388C ff7 func_004D388C */
void func_004D388C(int arg0, int arg1)
{
    D_00B28E34 = 12;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D38B5 ff7 func_004D38B5 */
void func_004D38B5(int arg0, int arg1)
{
    D_00B28E34 = 13;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D38DE ff7 func_004D38DE */
void func_004D38DE(int arg0, int arg1)
{
    D_00B28E34 = 14;
    D_00B28E30 = 0;
    func_004D3907(arg0, arg1);
}

/* @draft 0x004D3907 ff7 func_004D3907 */
void func_004D3907(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_004D3610();
    D_00B28E40 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B28E10 = local_4i;
            }
        }
    }
    D_00B28E44 = arg1;
    func_005BEBC0((int)func_004D39A7);
}

/* @draft 0x004D39A7 ff7 func_004D39A7 */
void func_004D39A7(void)
{
    int local_2Cl[8];
    S_004D39A7_mC *local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_Cd = (S_004D39A7_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd->f00 = 0xffff;
    func_005D2D70(D_00B28E10, D_00BD2828[D_00B28E10].f2B, (P_00BADF18 *)&D_00B28E38);
    func_005D2D70(D_00B28E44, D_00BD2828[D_00B28E44].f2B, (P_00BADF18 *)&D_00B28E28);
    D_00B28E2E = D_00BD2828[D_00B28E44].f160;
    local_8e[0] = 0;
    local_8e[1] = D_00B28E2E;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8e, (S_00663133_8 *)(int)local_2Cl);
    func_00661763((S_005D2B8F_C *)(int)local_2Cl, (P_00A21A58 *)D_00824C78, (S_00661763_10 *)D_00B28E48);
    switch (D_00B28E30) {
    case 0:
        local_Cd = (S_004D39A7_mC *)(func_005BEBC0((int)func_004D3AA6) * 32 + (int)&D_00BECDC8[0].f00);
    }
    local_Cd->f1C = 0;
}

/* @draft 0x004D3AA6 ff7 func_004D3AA6 */
void func_004D3AA6(void)
{
    S_004D3AA6_m24 *local_24i;
    S_004D3AA6_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004D3AA6_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28E18 = D_00B28E38 - D_00B28E28;
            D_00B28E1C = D_00B28E3A - D_00B28E2A;
            D_00B28E20 = D_00B28E3C - D_00B28E2C;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28E18, (P_00A21A58 *)&D_00B28E18);
            local_8f = func_006631F6(local_4i) / 4;
            local_20d = (S_004D3AA6_m20 *)(func_005BEBC0((int)func_004D3C18) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28E28;
            local_20d->f0C = local_8f * D_00B28E18 >> 12;
            local_20d->f0E = local_8f * D_00B28E1C >> 12;
            local_20d->f10 = local_8f * D_00B28E20 >> 12;
        }
        if (local_24i->f02 == 4) {
            func_005C00C8(D_00B28E10);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28E38), 18);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004D3C18 ff7 func_004D3C18 */
void func_004D3C18(void)
{
    int local_74j[4];
    int local_64[2];
    int local_5Ck[2];
    S_004D3C18_m54 *local_54e;
    int local_50f;
    int local_4Cf;
    int local_48d;
    int unused_44l;
    int local_40p;
    s16 local_3Cd[2];
    s16 local_38m;
    int local_34o[8];
    int local_14[4];
    S_005D1B14_8 *local_4i;

    local_54e = (S_004D3C18_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cd[0] = 0;
    local_3Cd[1] = 0;
    local_38m = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_3Cd, (S_00663133_8 *)(int)local_74j);
    *(int *)((char *)local_64 + 2) = local_54e->f04;
    *(int *)((char *)local_64 + 6) = local_54e->f06;
    *(int *)((char *)local_5Ck + 2) = local_54e->f08;
    local_40p = func_005D31B0((P_00A97BB4 *)D_00824C78, (P_00A97BB4 *)&D_00B28E18, (P_00A21A58 *)(int)local_14);
    func_005D3261(local_40p, (S_005D3261_C *)(int)local_34o, (S_005D3261_10 *)(int)local_14);
    func_00661BF4((S_005D2B8F_C *)(int)local_34o, (S_00660E0B_8 *)(int)local_74j);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74j, (S_00660E0B_8 *)(int)local_74j);
    func_00663133((S_00663133_8 *)(int)local_74j);
    local_50f = 0;
    local_4Cf = 0;
    local_48d = 380;
    func_00661763((S_005D2B8F_C *)(int)local_74j, (P_00A21A58 *)(int)&local_50f, (S_00661763_10 *)(int)&local_50f);
    *(int *)((char *)local_64 + 2) += local_50f;
    *(int *)((char *)local_64 + 6) += local_4Cf;
    *(int *)((char *)local_5Ck + 2) += local_48d;
    func_006631C7((S_00660E0B_8 *)(int)local_74j);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f04 = 128;
    local_4i->f00 = func_00688905(D_00B28E34, D_00B28E58);
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_54e->f02 >= 22) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28E34 + 15, D_00B28E58);
        local_4i->f0A = (local_54e->f02 - 22) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_54e->f02 >= 30) {
        local_54e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_54e->f02 < 4) {
            local_54e->f04 += local_54e->f0C;
            local_54e->f06 += local_54e->f0E;
            local_54e->f08 += local_54e->f10;
        }
        local_54e->f02++;
    }
}
