#include "game.h"

/* @draft 0x004D1B00 ff7 func_004D1B00 */
void func_004D1B00(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B28DA8) {
        local_E4o = 22;
        local_4i = (S_00428FFC_mC *)D_008242E8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("item/wp_ea", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B28DA8, local_18e);
    }
}

/* @draft 0x004D1B90 ff7 func_004D1B90 */
void func_004D1B90(int arg0, int arg1)
{
    D_00B28D84 = 0;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1BC5 ff7 func_004D1BC5 */
void func_004D1BC5(int arg0, int arg1)
{
    D_00B28D84 = 1;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1BFA ff7 func_004D1BFA */
void func_004D1BFA(int arg0, int arg1)
{
    D_00B28D84 = 2;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1C2F ff7 func_004D1C2F */
void func_004D1C2F(int arg0, int arg1)
{
    D_00B28D84 = 3;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1C64 ff7 func_004D1C64 */
void func_004D1C64(int arg0, int arg1)
{
    D_00B28D84 = 4;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1C99 ff7 func_004D1C99 */
void func_004D1C99(int arg0, int arg1)
{
    D_00B28D84 = 5;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1CCE ff7 func_004D1CCE */
void func_004D1CCE(int arg0, int arg1)
{
    D_00B28D84 = 6;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1D03 ff7 func_004D1D03 */
void func_004D1D03(int arg0, int arg1)
{
    D_00B28D84 = 7;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1D38 ff7 func_004D1D38 */
void func_004D1D38(int arg0, int arg1)
{
    D_00B28D84 = 8;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1D6D ff7 func_004D1D6D */
void func_004D1D6D(int arg0, int arg1)
{
    D_00B28D84 = 9;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1DA2 ff7 func_004D1DA2 */
void func_004D1DA2(int arg0, int arg1)
{
    D_00B28D84 = 10;
    D_00B28D80 = rand() % 2;
    func_004D1DD7(arg0, arg1);
}

/* @draft 0x004D1DD7 ff7 func_004D1DD7 */
void func_004D1DD7(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_004D1B00();
    D_00B28D90 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B28D60 = local_4i;
            }
        }
    }
    D_00B28D94 = arg1;
    func_005BEBC0((int)func_004D1E77);
}

/* @draft 0x004D1E77 ff7 func_004D1E77 */
void func_004D1E77(void)
{
    int local_2Cl[8];
    S_004D1E77_mC *local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_Cd = (S_004D1E77_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd->f00 = 0xffff;
    func_005D2D70(D_00B28D60, D_00BD2828[D_00B28D60].f2B, (P_00BADF18 *)&D_00B28D88);
    func_005D2D70(D_00B28D94, D_00BD2828[D_00B28D94].f2B, (P_00BADF18 *)&D_00B28D78);
    D_00B28D7E = D_00BD2828[D_00B28D94].f160;
    local_8e[0] = 0;
    local_8e[1] = D_00B28D7E;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8e, (S_00663133_8 *)(int)local_2Cl);
    func_00661763((S_005D2B8F_C *)(int)local_2Cl, (P_00A21A58 *)D_008244A0, (S_00661763_10 *)D_00B28D98);
    switch (D_00B28D80) {
    case 0:
        local_Cd = (S_004D1E77_mC *)(func_005BEBC0((int)func_004D1F9A) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 1:
        local_Cd = (S_004D1E77_mC *)(func_005BEBC0((int)func_004D2366) * 32 + (int)&D_00BECDC8[0].f00);
    }
    local_Cd->f1C = 0;
}

/* @draft 0x004D1F9A ff7 func_004D1F9A */
void func_004D1F9A(void)
{
    S_004D1F9A_m24 *local_24i;
    S_004D1F9A_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004D1F9A_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28D68 = D_00B28D88 - D_00B28D78;
            D_00B28D6C = D_00B28D8A - D_00B28D7A;
            D_00B28D70 = D_00B28D8C - D_00B28D7C;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28D68, (P_00A21A58 *)&D_00B28D68);
            local_8f = func_006631F6(local_4i) / 6;
            local_20d = (S_004D1F9A_m20 *)(func_005BEBC0((int)func_004D210B) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28D78;
            local_20d->f0C = local_8f * D_00B28D68 >> 12;
            local_20d->f0E = local_8f * D_00B28D6C >> 12;
            local_20d->f10 = local_8f * D_00B28D70 >> 12;
        }
        if (local_24i->f02 == 6) {
            func_005C00C8(D_00B28D60);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28D88), 50);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004D210B ff7 func_004D210B */
void func_004D210B(void)
{
    int local_74j[4];
    int local_64[2];
    int local_5Ck[2];
    S_004D210B_m54 *local_54e;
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

    local_54e = (S_004D210B_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cd[0] = 0;
    local_3Cd[1] = 0;
    local_38m = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_3Cd, (S_00663133_8 *)(int)local_74j);
    *(int *)((char *)local_64 + 2) = local_54e->f04;
    *(int *)((char *)local_64 + 6) = local_54e->f06;
    *(int *)((char *)local_5Ck + 2) = local_54e->f08;
    local_40p = func_005D31B0((P_00A97BB4 *)D_008244A0, (P_00A97BB4 *)&D_00B28D68, (P_00A21A58 *)(int)local_14);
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
    local_4i->f00 = func_00688905(D_00B28D84, D_00B28DA8);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_54e->f02 >= 22) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28D84 + 11, D_00B28DA8);
        local_4i->f0A = (local_54e->f02 - 22) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_54e->f02 >= 30) {
        local_54e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_54e->f02 < 6) {
            local_54e->f04 += local_54e->f0C;
            local_54e->f06 += local_54e->f0E;
            local_54e->f08 += local_54e->f10;
        }
        local_54e->f02++;
    }
}

/* @draft 0x004D2366 ff7 func_004D2366 */
void func_004D2366(void)
{
    S_004D2366_m24 *local_24i;
    S_004D2366_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004D2366_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28D68 = D_00B28D88 - D_00B28D78;
            D_00B28D6C = D_00B28D8A - D_00B28D7A;
            D_00B28D70 = D_00B28D8C - D_00B28D7C;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28D68, (P_00A21A58 *)&D_00B28D68);
            local_8f = func_006631F6(local_4i) * 2 / 10;
            local_20d = (S_004D2366_m20 *)(func_005BEBC0((int)func_004D24F4) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28D78;
            local_20d->f0A = 0xfff4;
            local_20d->f0C = local_8f * D_00B28D68 >> 12;
            local_20d->f0E = local_8f * D_00B28D6C >> 12;
            local_20d->f10 = local_8f * D_00B28D70 >> 12;
            local_20d->f14 = 0;
            local_20d->f16 = 800;
        }
        if (local_24i->f02 == 5) {
            func_005C00C8(D_00B28D60);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28D88), 50);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004D24F4 ff7 func_004D24F4 */
void func_004D24F4(void)
{
    int local_74j[4];
    int local_64[2];
    int local_5Ck[2];
    S_004D24F4_m54 *local_54e;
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

    local_54e = (S_004D24F4_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cd[0] = 0;
    local_3Cd[1] = local_54e->f14;
    local_38m = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_3Cd, (S_00663133_8 *)(int)local_74j);
    *(int *)((char *)local_64 + 2) = local_54e->f04;
    *(int *)((char *)local_64 + 6) = local_54e->f06;
    *(int *)((char *)local_5Ck + 2) = local_54e->f08;
    local_40p = func_005D31B0((P_00A97BB4 *)D_008244A0, (P_00A97BB4 *)&D_00B28D68, (P_00A21A58 *)(int)local_14);
    func_005D3261(local_40p, (S_005D3261_C *)(int)local_34o, (S_005D3261_10 *)(int)local_14);
    func_00661BF4((S_005D2B8F_C *)(int)local_34o, (S_00660E0B_8 *)(int)local_74j);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74j, (S_00660E0B_8 *)(int)local_74j);
    func_00663133((S_00663133_8 *)(int)local_74j);
    local_50f = 0;
    local_4Cf = 0;
    local_48d = 0;
    func_00661763((S_005D2B8F_C *)(int)local_74j, (P_00A21A58 *)(int)&local_50f, (S_00661763_10 *)(int)&local_50f);
    *(int *)((char *)local_64 + 2) += local_50f;
    *(int *)((char *)local_64 + 6) += local_4Cf;
    *(int *)((char *)local_5Ck + 2) += local_48d;
    func_006631C7((S_00660E0B_8 *)(int)local_74j);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(D_00B28D84, D_00B28DA8);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_54e->f02 >= 6) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28D84 + 11, D_00B28DA8);
        local_4i->f0A = (local_54e->f02 - 6) * 170;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_54e->f02 >= 30) {
        local_54e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_54e->f04 += local_54e->f0C;
        local_54e->f06 += local_54e->f0E;
        local_54e->f08 += local_54e->f10;
        if (local_54e->f02 >= 5) {
            local_54e->f06 += local_54e->f0A;
            local_54e->f0A += local_54e->f0A >> 1;
        }
        local_54e->f14 += local_54e->f16;
        local_54e->f02++;
    }
}
