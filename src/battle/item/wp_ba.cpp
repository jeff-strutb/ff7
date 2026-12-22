#include "game.h"

/* @draft 0x004D27A0 ff7 func_004D27A0 */
void func_004D27A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B28E08) {
        local_E4o = 30;
        local_4i = (S_00428FFC_mC *)D_008245C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("item/wp_ba", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B28E08, local_18e);
    }
}

/* @draft 0x004D2830 ff7 func_004D2830 */
void func_004D2830(int arg0, int arg1)
{
    D_00B28DD4 = 0;
    D_00B28DD0 = 0;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D2859 ff7 func_004D2859 */
void func_004D2859(int arg0, int arg1)
{
    D_00B28DD4 = 1;
    D_00B28DD0 = 1;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D2882 ff7 func_004D2882 */
void func_004D2882(int arg0, int arg1)
{
    D_00B28DD4 = 2;
    D_00B28DD0 = 0;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D28AB ff7 func_004D28AB */
void func_004D28AB(int arg0, int arg1)
{
    D_00B28DD4 = 3;
    D_00B28DD0 = 1;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D28D4 ff7 func_004D28D4 */
void func_004D28D4(int arg0, int arg1)
{
    D_00B28DD4 = 4;
    D_00B28DD0 = 0;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D28FD ff7 func_004D28FD */
void func_004D28FD(int arg0, int arg1)
{
    D_00B28DD4 = 5;
    D_00B28DD0 = 1;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D2926 ff7 func_004D2926 */
void func_004D2926(int arg0, int arg1)
{
    D_00B28DD4 = 6;
    D_00B28DD0 = 1;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D294F ff7 func_004D294F */
void func_004D294F(int arg0, int arg1)
{
    D_00B28DD4 = 7;
    D_00B28DD0 = 1;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D2978 ff7 func_004D2978 */
void func_004D2978(int arg0, int arg1)
{
    D_00B28DD4 = 8;
    D_00B28DD0 = 0;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D29A1 ff7 func_004D29A1 */
void func_004D29A1(int arg0, int arg1)
{
    D_00B28DD4 = 9;
    D_00B28DD0 = 1;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D29CA ff7 func_004D29CA */
void func_004D29CA(int arg0, int arg1)
{
    D_00B28DD4 = 10;
    D_00B28DD0 = 0;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D29F3 ff7 func_004D29F3 */
void func_004D29F3(int arg0, int arg1)
{
    D_00B28DD4 = 11;
    D_00B28DD0 = 1;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D2A1C ff7 func_004D2A1C */
void func_004D2A1C(int arg0, int arg1)
{
    D_00B28DD4 = 12;
    D_00B28DD0 = 0;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D2A45 ff7 func_004D2A45 */
void func_004D2A45(int arg0, int arg1)
{
    D_00B28DD4 = 13;
    D_00B28DD0 = 1;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D2A6E ff7 func_004D2A6E */
void func_004D2A6E(int arg0, int arg1)
{
    D_00B28DD4 = 14;
    D_00B28DD0 = 1;
    func_004D2A97(arg0, arg1);
}

/* @draft 0x004D2A97 ff7 func_004D2A97 */
void func_004D2A97(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_004D27A0();
    D_00B28DE0 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B28DB0 = local_4i;
            }
        }
    }
    D_00B28DF0 = arg1;
    func_005BEBC0((int)func_004D2B37);
}

/* @draft 0x004D2B37 ff7 func_004D2B37 */
void func_004D2B37(void)
{
    int local_2Cl[8];
    S_004D2B37_mC *local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_Cd = (S_004D2B37_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd->f00 = 0xffff;
    func_005D2D70(D_00B28DB0, D_00BD2828[D_00B28DB0].f2B, (P_00BADF18 *)&D_00B28DD8);
    func_005D2D70(D_00B28DF0, D_00BD2828[D_00B28DF0].f2B, (P_00BADF18 *)&D_00B28DC8);
    D_00B28DCE = D_00BD2828[D_00B28DF0].f160;
    local_8e[0] = 0;
    local_8e[1] = D_00B28DCE;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8e, (S_00663133_8 *)(int)local_2Cl);
    func_00661763((S_005D2B8F_C *)(int)local_2Cl, (P_00A21A58 *)D_00824820, (S_00661763_10 *)D_00B28DF8);
    switch (D_00B28DD0) {
    case 0:
        local_Cd = (S_004D2B37_mC *)(func_005BEBC0((int)func_004D2C5A) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 1:
        local_Cd = (S_004D2B37_mC *)(func_005BEBC0((int)func_004D316C) * 32 + (int)&D_00BECDC8[0].f00);
    }
    local_Cd->f1C = 0;
}

/* @draft 0x004D2C5A ff7 func_004D2C5A */
void func_004D2C5A(void)
{
    S_004D2C5A_m24 *local_24i;
    S_004D2C5A_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004D2C5A_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28DB8 = D_00B28DD8 - D_00B28DC8;
            D_00B28DBC = D_00B28DDA - D_00B28DCA;
            D_00B28DC0 = D_00B28DDC - D_00B28DCC;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28DB8, (P_00A21A58 *)&D_00B28DB8);
            local_8f = func_006631F6(local_4i) / 12;
            local_20d = (S_004D2C5A_m20 *)(func_005BEBC0((int)func_004D2E24) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28DC8;
            local_20d->f0C = local_8f * D_00B28DB8 >> 12;
            local_20d->f0E = local_8f * D_00B28DBC >> 12;
            local_20d->f10 = local_8f * D_00B28DC0 >> 12;
            local_20d->f12 = 170;
            local_20d->f0A = 170;
            D_00B28DE8 = local_20d->f04 - local_20d->f0C;
            D_00B28DEA = local_20d->f06 - local_20d->f0E;
            D_00B28DEC = local_20d->f08 - local_20d->f10;
        }
        if (local_24i->f02 == 13) {
            func_005C00C8(D_00B28DB0);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28DD8), 484);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004D2E24 ff7 func_004D2E24 */
void func_004D2E24(void)
{
    int local_7Cl[4];
    int local_6C[2];
    int local_64[2];
    S_004D2E24_m5C *local_5Ck;
    int local_58e;
    int local_54f;
    int local_50c;
    int unused_4Ca;
    int local_48a;
    int local_44b;
    int local_40p;
    s16 local_3Cd[2];
    s16 local_38m;
    int local_34o[8];
    int local_14[4];
    S_005D1B14_8 *local_4i;

    local_5Ck = (S_004D2E24_m5C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_5Ck->f02 < 12) {
        local_40p = func_005D31B0((P_00A97BB4 *)D_00B28DF8, (P_00A97BB4 *)&D_00B28DB8, (P_00A21A58 *)(int)local_14);
        local_44b = local_40p / 190 + 1;
        local_48a = (func_00661FF8(local_5Ck->f0A) * -400 >> 12) * local_44b;
    } else {
        local_48a = local_5Ck->f0A;
    }
    local_3Cd[0] = 0;
    local_3Cd[1] = 0;
    local_38m = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_3Cd, (S_00663133_8 *)(int)local_7Cl);
    *(int *)((char *)local_6C + 2) = local_5Ck->f04;
    *(int *)((char *)local_6C + 6) = local_5Ck->f06 + local_48a;
    *(int *)((char *)local_64 + 2) = local_5Ck->f08;
    local_58e = *(int *)((char *)local_6C + 2) - D_00B28DE8;
    local_54f = *(int *)((char *)local_6C + 6) - D_00B28DEA;
    local_50c = *(int *)((char *)local_64 + 2) - D_00B28DEC;
    func_00663370((P_00A21A58 *)(int)&local_58e, (P_00A21A58 *)(int)&local_58e);
    local_40p = func_005D31B0((P_00A97BB4 *)D_00824820, (P_00A97BB4 *)(int)&local_58e, (P_00A21A58 *)(int)local_14);
    func_005D3261(local_40p, (S_005D3261_C *)(int)local_34o, (S_005D3261_10 *)(int)local_14);
    func_00661BF4((S_005D2B8F_C *)(int)local_34o, (S_00660E0B_8 *)(int)local_7Cl);
    if (!D_00DB2454) {
        D_00B28DE8 = *(s16 *)((char *)local_6C + 2);
        D_00B28DEA = *(s16 *)((char *)local_6C + 6);
        D_00B28DEC = *(s16 *)((char *)local_64 + 2);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_7Cl, (S_00660E0B_8 *)(int)local_7Cl);
    func_00663133((S_00663133_8 *)(int)local_7Cl);
    local_58e = 0;
    local_54f = 0;
    local_50c = 80;
    func_00661763((S_005D2B8F_C *)(int)local_7Cl, (P_00A21A58 *)(int)&local_58e, (S_00661763_10 *)(int)&local_58e);
    *(int *)((char *)local_6C + 2) += local_58e;
    *(int *)((char *)local_6C + 6) += local_54f;
    *(int *)((char *)local_64 + 2) += local_50c;
    func_006631C7((S_00660E0B_8 *)(int)local_7Cl);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(D_00B28DD4, D_00B28E08);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_5Ck->f02 >= 24) {
        local_4i->f04 |= 8;
        local_4i->f0A = (local_5Ck->f02 - 24) * 682;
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
        if (local_5Ck->f02 == 12) {
            local_5Ck->f0A = 0;
            local_5Ck->f12 = -(rand() % 30 + 60);
        }
        local_5Ck->f02++;
    }
}

/* @draft 0x004D316C ff7 func_004D316C */
void func_004D316C(void)
{
    S_004D316C_m24 *local_24i;
    S_004D316C_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004D316C_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28DB8 = D_00B28DD8 - D_00B28DC8;
            D_00B28DBC = D_00B28DDA - D_00B28DCA;
            D_00B28DC0 = D_00B28DDC - D_00B28DCC;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28DB8, (P_00A21A58 *)&D_00B28DB8);
            local_8f = func_006631F6(local_4i) / 18;
            local_20d = (S_004D316C_m20 *)(func_005BEBC0((int)func_004D3341) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28DC8;
            local_20d->f0C = local_8f * D_00B28DB8 >> 12;
            local_20d->f0E = local_8f * D_00B28DBC >> 12;
            local_20d->f10 = local_8f * D_00B28DC0 >> 12;
            local_20d->f12 = 113;
            local_20d->f0A = 113;
            local_20d->f16 = rand() % 200 + 180;
            local_20d->f14 = local_20d->f16;
            local_20d->f1A = rand() % 150 + 160;
            local_20d->f18 = local_20d->f1A;
        }
        if (local_24i->f02 == 18) {
            func_005C00C8(D_00B28DB0);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28DD8), 484);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004D3341 ff7 func_004D3341 */
void func_004D3341(void)
{
    int local_7Cl[4];
    int local_6C[2];
    int local_64[2];
    S_004D3341_m5C *local_5Ck;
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

    local_5Ck = (S_004D3341_m5C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40p = func_005D31B0((P_00A97BB4 *)D_00B28DF8, (P_00A97BB4 *)&D_00B28DB8, (P_00A21A58 *)(int)local_14);
    local_44b = local_40p / 190 + 1;
    local_48a = (func_00661FF8(local_5Ck->f0A) * -600 >> 12) * local_44b;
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
    local_50c = 80;
    func_00661763((S_005D2B8F_C *)(int)local_7Cl, (P_00A21A58 *)(int)&local_58e, (S_00661763_10 *)(int)&local_58e);
    *(int *)((char *)local_6C + 2) += local_58e;
    *(int *)((char *)local_6C + 6) += local_54f;
    *(int *)((char *)local_64 + 2) += local_50c;
    func_006631C7((S_00660E0B_8 *)(int)local_7Cl);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(D_00B28DD4, D_00B28E08);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_5Ck->f02 >= 24) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28DD4 + 15, D_00B28E08);
        local_4i->f0A = (local_5Ck->f02 - 24) * 682;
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
        if (local_5Ck->f02 == 18) {
            local_5Ck->f0A = 0;
        }
        local_5Ck->f14 += local_5Ck->f16;
        local_5Ck->f18 += local_5Ck->f1A;
        local_5Ck->f02++;
    }
}
