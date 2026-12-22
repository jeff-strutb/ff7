#include "game.h"

/* @draft 0x004CD780 ff7 func_004CD780 */
void func_004CD780(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B28938) {
        local_E4o = 26;
        local_4i = (S_00428FFC_mC *)D_00823728;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("item/wp_ke", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B28938, local_18e);
    }
}

/* @draft 0x004CD810 ff7 func_004CD810 */
void func_004CD810(int arg0, int arg1)
{
    D_00B28914 = 0;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD839 ff7 func_004CD839 */
void func_004CD839(int arg0, int arg1)
{
    D_00B28914 = 1;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD862 ff7 func_004CD862 */
void func_004CD862(int arg0, int arg1)
{
    D_00B28914 = 2;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD88B ff7 func_004CD88B */
void func_004CD88B(int arg0, int arg1)
{
    D_00B28914 = 3;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD8B4 ff7 func_004CD8B4 */
void func_004CD8B4(int arg0, int arg1)
{
    D_00B28914 = 4;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD8DD ff7 func_004CD8DD */
void func_004CD8DD(int arg0, int arg1)
{
    D_00B28914 = 5;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD906 ff7 func_004CD906 */
void func_004CD906(int arg0, int arg1)
{
    D_00B28914 = 6;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD92F ff7 func_004CD92F */
void func_004CD92F(int arg0, int arg1)
{
    D_00B28914 = 7;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD958 ff7 func_004CD958 */
void func_004CD958(int arg0, int arg1)
{
    D_00B28914 = 8;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD981 ff7 func_004CD981 */
void func_004CD981(int arg0, int arg1)
{
    D_00B28914 = 9;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD9AA ff7 func_004CD9AA */
void func_004CD9AA(int arg0, int arg1)
{
    D_00B28914 = 10;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD9D3 ff7 func_004CD9D3 */
void func_004CD9D3(int arg0, int arg1)
{
    D_00B28914 = 11;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CD9FC ff7 func_004CD9FC */
void func_004CD9FC(int arg0, int arg1)
{
    D_00B28914 = 12;
    D_00B28910 = 0;
    func_004CDA25(arg0, arg1);
}

/* @draft 0x004CDA25 ff7 func_004CDA25 */
void func_004CDA25(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_004CD780();
    D_00B28920 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B288F0 = local_4i;
            }
        }
    }
    D_00B28924 = arg1;
    func_005BEBC0((int)func_004CDAC5);
}

/* @draft 0x004CDAC5 ff7 func_004CDAC5 */
void func_004CDAC5(void)
{
    int local_2Cl[8];
    S_004CDAC5_mC *local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_Cd = (S_004CDAC5_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd->f00 = 0xffff;
    func_005D2D70(D_00B288F0, D_00BD2828[D_00B288F0].f2B, (P_00BADF18 *)&D_00B28918);
    func_005D2D70(D_00B28924, D_00BD2828[D_00B28924].f2B, (P_00BADF18 *)&D_00B28908);
    D_00B2890E = D_00BD2828[D_00B28924].f160;
    local_8e[0] = 0;
    local_8e[1] = D_00B2890E;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8e, (S_00663133_8 *)(int)local_2Cl);
    func_00661763((S_005D2B8F_C *)(int)local_2Cl, (P_00A21A58 *)D_00823930, (S_00661763_10 *)D_00B28928);
    switch (D_00B28910) {
    case 0:
        local_Cd = (S_004CDAC5_mC *)(func_005BEBC0((int)func_004CDBC4) * 32 + (int)&D_00BECDC8[0].f00);
    }
    local_Cd->f1C = 0;
}

/* @draft 0x004CDBC4 ff7 func_004CDBC4 */
void func_004CDBC4(void)
{
    S_004CDBC4_m24 *local_24i;
    S_004CDBC4_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004CDBC4_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B288F8 = D_00B28918 - D_00B28908;
            D_00B288FC = D_00B2891A - D_00B2890A;
            D_00B28900 = D_00B2891C - D_00B2890C;
            local_4i = func_00663370((P_00A21A58 *)&D_00B288F8, (P_00A21A58 *)&D_00B288F8);
            local_8f = func_006631F6(local_4i) / 20;
            local_20d = (S_004CDBC4_m20 *)(func_005BEBC0((int)func_004CDD99) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28908;
            local_20d->f0C = local_8f * D_00B288F8 >> 12;
            local_20d->f0E = local_8f * D_00B288FC >> 12;
            local_20d->f10 = local_8f * D_00B28900 >> 12;
            local_20d->f12 = 102;
            local_20d->f0A = 102;
            local_20d->f16 = rand() % 200 + 180;
            local_20d->f14 = local_20d->f16;
            local_20d->f1A = rand() % 150 + 160;
            local_20d->f18 = local_20d->f1A;
        }
        if (local_24i->f02 == 21) {
            func_005C00C8(D_00B288F0);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28918), 225);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004CDD99 ff7 func_004CDD99 */
void func_004CDD99(void)
{
    int local_7Cl[4];
    int local_6C[2];
    int local_64[2];
    S_004CDD99_m5C *local_5Ck;
    int local_58e;
    int local_54f;
    int local_50c;
    int unused_4Ca;
    int local_48a;
    int local_44b;
    int local_40p;
    s16 local_3Cd[2];
    s16 local_38m;
    int unused_34h[8];
    int local_14[4];
    S_005D1B14_8 *local_4i;

    local_5Ck = (S_004CDD99_m5C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40p = func_005D31B0((P_00A97BB4 *)D_00B28928, (P_00A97BB4 *)&D_00B288F8, (P_00A21A58 *)(int)local_14);
    local_44b = local_40p / 190 + 1;
    local_48a = (func_00661FF8(local_5Ck->f0A) * -700 >> 12) * local_44b;
    local_3Cd[0] = local_5Ck->f14;
    local_3Cd[1] = 0;
    local_38m = local_5Ck->f18;
    func_0066239E((P_00B3F1F0 *)(int)local_3Cd, (S_00663133_8 *)(int)local_7Cl);
    *(int *)((char *)local_6C + 2) = local_5Ck->f04;
    *(int *)((char *)local_6C + 6) = local_5Ck->f06 + local_48a;
    *(int *)((char *)local_64 + 2) = local_5Ck->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_7Cl, (S_00660E0B_8 *)(int)local_7Cl);
    func_00663133((S_00663133_8 *)(int)local_7Cl);
    local_58e = 0;
    local_54f = 0;
    local_50c = 0;
    func_00661763((S_005D2B8F_C *)(int)local_7Cl, (P_00A21A58 *)(int)&local_58e, (S_00661763_10 *)(int)&local_58e);
    *(int *)((char *)local_6C + 2) += local_58e;
    *(int *)((char *)local_6C + 6) += local_54f;
    *(int *)((char *)local_64 + 2) += local_50c;
    func_006631C7((S_00660E0B_8 *)(int)local_7Cl);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(D_00B28914, D_00B28938);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_5Ck->f02 >= 26) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28914 + 13, D_00B28938);
        local_4i->f0A = (local_5Ck->f02 - 26) * 0x400;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_5Ck->f02 >= 30) {
        local_5Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_5Ck->f04 += local_5Ck->f0C;
        local_5Ck->f06 += local_5Ck->f0E;
        local_5Ck->f08 += local_5Ck->f10;
        local_5Ck->f0A += local_5Ck->f12;
        if (local_5Ck->f02 == 20) {
            local_5Ck->f0A = 0;
        }
        local_5Ck->f14 += local_5Ck->f16;
        local_5Ck->f18 += local_5Ck->f1A;
        local_5Ck->f02++;
    }
}
