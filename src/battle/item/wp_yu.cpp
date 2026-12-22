#include "game.h"

/* @draft 0x004CE060 ff7 func_004CE060 */
void func_004CE060(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B28A30) {
        local_E4o = 30;
        local_4i = (S_00428FFC_mC *)D_00823A88;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("item/wp_yu", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B28A30, local_18e);
    }
}

/* @draft 0x004CE0F0 ff7 func_004CE0F0 */
void func_004CE0F0(int arg0, int arg1)
{
    D_00B28984 = 0;
    D_00B28980 = 0;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE119 ff7 func_004CE119 */
void func_004CE119(int arg0, int arg1)
{
    D_00B28984 = 1;
    D_00B28980 = 1;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE142 ff7 func_004CE142 */
void func_004CE142(int arg0, int arg1)
{
    D_00B28984 = 2;
    D_00B28980 = 0;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE16B ff7 func_004CE16B */
void func_004CE16B(int arg0, int arg1)
{
    D_00B28984 = 3;
    D_00B28980 = 1;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE194 ff7 func_004CE194 */
void func_004CE194(int arg0, int arg1)
{
    D_00B28984 = 4;
    D_00B28980 = 0;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE1BD ff7 func_004CE1BD */
void func_004CE1BD(int arg0, int arg1)
{
    D_00B28984 = 5;
    D_00B28980 = 0;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE1E6 ff7 func_004CE1E6 */
void func_004CE1E6(int arg0, int arg1)
{
    D_00B28984 = 6;
    D_00B28980 = 0;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE20F ff7 func_004CE20F */
void func_004CE20F(int arg0, int arg1)
{
    D_00B28984 = 7;
    D_00B28980 = 0;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE238 ff7 func_004CE238 */
void func_004CE238(int arg0, int arg1)
{
    D_00B28984 = 8;
    D_00B28980 = 2;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE261 ff7 func_004CE261 */
void func_004CE261(int arg0, int arg1)
{
    D_00B28984 = 9;
    D_00B28980 = 1;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE28A ff7 func_004CE28A */
void func_004CE28A(int arg0, int arg1)
{
    D_00B28984 = 10;
    D_00B28980 = 2;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE2B3 ff7 func_004CE2B3 */
void func_004CE2B3(int arg0, int arg1)
{
    D_00B28984 = 11;
    D_00B28980 = 1;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE2DC ff7 func_004CE2DC */
void func_004CE2DC(int arg0, int arg1)
{
    D_00B28984 = 12;
    D_00B28980 = 0;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE305 ff7 func_004CE305 */
void func_004CE305(int arg0, int arg1)
{
    D_00B28984 = 13;
    D_00B28980 = 0;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE32E ff7 func_004CE32E */
void func_004CE32E(int arg0, int arg1)
{
    D_00B28984 = 14;
    D_00B28980 = 3;
    func_004CE357(arg0, arg1);
}

/* @draft 0x004CE357 ff7 func_004CE357 */
void func_004CE357(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_004CE060();
    D_00B28998 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B28940 = local_4i;
            }
        }
    }
    D_00B28A18 = arg1;
    func_005BEBC0((int)func_004CE3F7);
}

/* @draft 0x004CE3F7 ff7 func_004CE3F7 */
void func_004CE3F7(void)
{
    int local_2Cl[8];
    S_004CE3F7_mC *local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_Cd = (S_004CE3F7_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd->f00 = 0xffff;
    func_005D2D70(D_00B28940, D_00BD2828[D_00B28940].f2B, (P_00BADF18 *)&D_00B28990);
    func_005D2D70(D_00B28A18, D_00BD2828[D_00B28A18].f2B, (P_00BADF18 *)&D_00B28958);
    D_00B2895E = D_00BD2828[D_00B28A18].f160;
    local_8e[0] = 0;
    local_8e[1] = D_00B2895E;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8e, (S_00663133_8 *)(int)local_2Cl);
    func_00661763((S_005D2B8F_C *)(int)local_2Cl, (P_00A21A58 *)D_00823CE0, (S_00661763_10 *)D_00B28A20);
    switch (D_00B28980) {
    case 0:
        local_Cd = (S_004CE3F7_mC *)(func_005BEBC0((int)func_004CE568) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 1:
        local_Cd = (S_004CE3F7_mC *)(func_005BEBC0((int)func_004CE95A) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 2:
        local_Cd = (S_004CE3F7_mC *)(func_005BEBC0((int)func_004CED9A) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 3:
        local_Cd = (S_004CE3F7_mC *)(func_005BEBC0((int)func_004CF642) * 32 + (int)&D_00BECDC8[0].f00);
    }
    local_Cd->f1C = 0;
}

/* @draft 0x004CE568 ff7 func_004CE568 */
void func_004CE568(void)
{
    S_004CE568_m24 *local_24i;
    S_004CE568_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004CE568_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28948 = D_00B28990 - D_00B28958;
            D_00B2894C = D_00B28992 - D_00B2895A;
            D_00B28950 = D_00B28994 - D_00B2895C;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28948, (P_00A21A58 *)&D_00B28948);
            local_8f = func_006631F6(local_4i) * 2 / 12;
            local_20d = (S_004CE568_m20 *)(func_005BEBC0((int)func_004CE6F0) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28958;
            local_20d->f0C = local_8f * D_00B28948 >> 12;
            local_20d->f0E = local_8f * D_00B2894C >> 12;
            local_20d->f10 = local_8f * D_00B28950 >> 12;
            local_20d->f14 = 0;
            local_20d->f16 = 700;
        }
        if (local_24i->f02 == 7) {
            func_005C00C8(D_00B28940);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28990), 345);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004CE6F0 ff7 func_004CE6F0 */
void func_004CE6F0(void)
{
    int local_74j[4];
    int local_64[2];
    int local_5Ck[2];
    S_004CE6F0_m54 *local_54e;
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

    local_54e = (S_004CE6F0_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cd[0] = 0;
    local_3Cd[1] = local_54e->f14;
    local_38m = 0xfc00;
    func_00662598((P_009E5084 *)(int)local_3Cd, (S_005D2B8F_C *)(int)local_74j);
    *(int *)((char *)local_64 + 2) = local_54e->f04;
    *(int *)((char *)local_64 + 6) = local_54e->f06;
    *(int *)((char *)local_5Ck + 2) = local_54e->f08;
    local_40p = func_005D31B0((P_00A97BB4 *)D_00823CE0, (P_00A97BB4 *)&D_00B28948, (P_00A21A58 *)(int)local_14);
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
    local_4i->f00 = func_00688905(D_00B28984, D_00B28A30);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_54e->f02 >= 22) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28984 + 15, D_00B28A30);
        local_4i->f0A = (local_54e->f02 - 22) * 512;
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
        local_54e->f14 += local_54e->f16;
        local_54e->f02++;
    }
}

/* @draft 0x004CE95A ff7 func_004CE95A */
void func_004CE95A(void)
{
    S_004CE95A_m24 *local_24i;
    S_004CE95A_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004CE95A_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28948 = D_00B28990 - D_00B28958;
            D_00B2894C = D_00B28992 - D_00B2895A;
            D_00B28950 = D_00B28994 - D_00B2895C;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28948, (P_00A21A58 *)&D_00B28948);
            local_8f = func_006631F6(local_4i) * 3 / 12;
            local_20d = (S_004CE95A_m20 *)(func_005BEBC0((int)func_004CEAE3) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28958;
            local_20d->f0C = local_8f * D_00B28948 >> 12;
            local_20d->f0E = local_8f * D_00B2894C >> 12;
            local_20d->f10 = local_8f * D_00B28950 >> 12;
            local_20d->f14 = 0;
            local_20d->f16 = 700;
        }
        if (local_24i->f02 == 20) {
            func_005C00C8(D_00B28940);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28990), 345);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004CEAE3 ff7 func_004CEAE3 */
void func_004CEAE3(void)
{
    int local_74j[4];
    int local_64[2];
    int local_5Ck[2];
    S_004CEAE3_m54 *local_54e;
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

    local_54e = (S_004CEAE3_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cd[0] = 0;
    local_3Cd[1] = local_54e->f14;
    local_38m = 0xfc00;
    func_00662598((P_009E5084 *)(int)local_3Cd, (S_005D2B8F_C *)(int)local_74j);
    *(int *)((char *)local_64 + 2) = local_54e->f04;
    *(int *)((char *)local_64 + 6) = local_54e->f06;
    *(int *)((char *)local_5Ck + 2) = local_54e->f08;
    local_40p = func_005D31B0((P_00A97BB4 *)D_00823CE0, (P_00A97BB4 *)&D_00B28948, (P_00A21A58 *)(int)local_14);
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
    local_4i->f00 = func_00688905(D_00B28984, D_00B28A30);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_54e->f02 >= 24) {
        local_54e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_54e->f02 < 12) {
            local_54e->f04 += local_54e->f0C;
            local_54e->f06 += local_54e->f0E;
            local_54e->f08 += local_54e->f10;
            local_54e->f14 += local_54e->f16;
        } else if (local_54e->f02 < 24) {
            local_54e->f04 -= local_54e->f0C;
            local_54e->f06 -= local_54e->f0E;
            local_54e->f08 -= local_54e->f10;
            local_54e->f14 += local_54e->f16;
        }
        if (local_54e->f02 == 6) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28990), 345);
        }
        local_54e->f02++;
    }
}

/* @draft 0x004CED9A ff7 func_004CED9A */
void func_004CED9A(void)
{
    S_004CED9A_m24 *local_24i;
    S_004CED9A_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004CED9A_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28948 = D_00B28990 - D_00B28958;
            D_00B2894C = D_00B28992 - D_00B2895A;
            D_00B28950 = D_00B28994 - D_00B2895C;
            func_00663370((P_00A21A58 *)&D_00B28948, (P_00A21A58 *)&D_00B28948);
            local_20d = (S_004CED9A_m20 *)(func_005BEBC0((int)func_004CF0CB) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28958;
            local_20d->f0C = D_00B28948 * 300 >> 12;
            local_20d->f0E = D_00B2894C * 300 >> 12;
            local_20d->f10 = D_00B28950 * 300 >> 12;
            local_20d->f14 = 0;
            local_20d->f16 = 700;
        }
        if (local_24i->f02 >= 7 && local_24i->f02 <= 13) {
            local_20d = (S_004CED9A_m20 *)(func_005BEBC0((int)func_004CF335) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28990;
            local_4i = D_00BD2828[D_00B28940].f12;
            local_20d->f04 += rand() % (local_4i * 2) - local_4i;
            local_20d->f06 += rand() % (local_4i * 2) - local_4i;
            local_20d->f08 += rand() % (local_4i * 2) - local_4i;
            local_8f = rand() % 150 + 300;
            local_4i = local_8f * D_00B28948 >> 12;
            local_20d->f04 -= local_4i * 4;
            local_20d->f0C = local_4i;
            local_4i = local_8f * D_00B2894C >> 12;
            local_20d->f06 -= local_4i * 4;
            local_20d->f0E = local_4i;
            local_4i = local_8f * D_00B28950 >> 12;
            local_20d->f08 -= local_4i * 4;
            local_20d->f10 = local_4i;
            local_20d->f14 = rand() % 200 + 300;
            local_20d->f16 = rand() % 300 + 400;
            local_20d->f1C = 16 - (local_24i->f02 - 13);
        }
        if (local_24i->f02 == 26) {
            func_005C00C8(D_00B28940);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28990), 341);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004CF0CB ff7 func_004CF0CB */
void func_004CF0CB(void)
{
    int local_74j[4];
    int local_64[2];
    int local_5Ck[2];
    S_004CF0CB_m54 *local_54e;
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

    local_54e = (S_004CF0CB_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cd[0] = local_54e->f14;
    local_3Cd[1] = 0;
    local_38m = 0;
    func_00662598((P_009E5084 *)(int)local_3Cd, (S_005D2B8F_C *)(int)local_74j);
    *(int *)((char *)local_64 + 2) = local_54e->f04;
    *(int *)((char *)local_64 + 6) = local_54e->f06;
    *(int *)((char *)local_5Ck + 2) = local_54e->f08;
    local_40p = func_005D31B0((P_00A97BB4 *)D_00823CE0, (P_00A97BB4 *)&D_00B28948, (P_00A21A58 *)(int)local_14);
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
    local_4i->f00 = func_00688905(D_00B28984, D_00B28A30);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_54e->f02 >= 2) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28984 + 15, D_00B28A30);
        local_4i->f0A = (local_54e->f02 - 2) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_54e->f02 >= 4) {
        local_54e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_54e->f04 += local_54e->f0C;
        local_54e->f06 += local_54e->f0E;
        local_54e->f08 += local_54e->f10;
        local_54e->f14 += local_54e->f16;
        local_54e->f02++;
    }
}

/* @draft 0x004CF335 ff7 func_004CF335 */
void func_004CF335(void)
{
    int local_74j[4];
    int local_64[2];
    int local_5Ck[2];
    S_004CF335_m54 *local_54e;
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

    local_54e = (S_004CF335_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cd[0] = local_54e->f14;
    local_3Cd[1] = 0;
    local_38m = 0;
    func_00662598((P_009E5084 *)(int)local_3Cd, (S_005D2B8F_C *)(int)local_74j);
    *(int *)((char *)local_64 + 2) = local_54e->f04;
    *(int *)((char *)local_64 + 6) = local_54e->f06;
    *(int *)((char *)local_5Ck + 2) = local_54e->f08;
    local_40p = func_005D31B0((P_00A97BB4 *)D_00823CE0, (P_00A97BB4 *)&D_00B28948, (P_00A21A58 *)(int)local_14);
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
    local_4i->f00 = func_00688905(D_00B28984, D_00B28A30);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_54e->f02 < 4) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28984 + 15, D_00B28A30);
        local_4i->f0A = 0x1000 - local_54e->f02 * 0x400;
    } else if (local_54e->f02 >= local_54e->f1C - 4) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28984 + 15, D_00B28A30);
        local_4i->f0A = (local_54e->f02 - (local_54e->f1C - 4)) * 0x400;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_54e->f02 >= local_54e->f1C) {
        local_54e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_54e->f02 < 4) {
            local_54e->f04 += local_54e->f0C;
            local_54e->f06 += local_54e->f0E;
            local_54e->f08 += local_54e->f10;
            local_54e->f14 += local_54e->f16;
        }
        if (local_54e->f02 == 4) {
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28990), 345);
        }
        local_54e->f02++;
    }
}

/* @draft 0x004CF642 ff7 func_004CF642 */
void func_004CF642(void)
{
    S_004CF642_m24 *local_24k;
    S_004CF642_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    s16 local_Ci[2];
    s16 local_8h;
    int local_4i;

    local_24k = (S_004CF642_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24k->f02) {
            local_4i = 0;
            for (local_10 = 0; local_4i < 10; local_4i++) {
                if (D_00B28998 & 1 << local_4i) {
                    D_00B289A0[local_10].f00 = local_4i;
                    func_005D2D70(local_4i, D_00BD2828[local_4i].f2B, (P_00BADF18 *)(local_10 * 20 + (int)D_00B289A4));
                    local_14b = D_00BD2828[local_4i].f12;
                    if (local_14b > 0x4b0) {
                        local_14b = 0x4b0;
                    }
                    D_00B289A0[local_10].f0A = local_14b;
                    D_00B289A0[local_10].f0C = 0;
                    local_10++;
                }
            }
            D_00B28988 = local_10;
            D_00B28964 = 1;
            D_00B2899C = 24 / local_10;
            func_005BFF63(32, 64, 672);
        }
        if (D_00B28964 == 1) {
            switch (D_00B28988) {
            case 0:
                break;
            case 1:
                D_00B28968[0] = 0;
                break;
            case 2:
                local_4i = rand() % 2;
                D_00B28968[0] = local_4i;
                D_00B2896C = local_4i + 1 & 1;
                break;
            default:
                for (local_4i = 0; local_4i < D_00B28988; local_4i++) {
                    D_00B28968[local_4i] = local_4i;
                }
                for (local_4i = 0; local_4i < D_00B28988; local_4i++) {
                    local_10 = D_00B28988 - local_4i;
                    if (local_10 <= 1) {
                        break;
                    }
                    local_14b = rand() % local_10 + local_4i;
                    local_18e = D_00B28968[local_4i];
                    D_00B28968[local_4i] = D_00B28968[local_14b];
                    D_00B28968[local_14b] = local_18e;
                }
            }
            D_00B28964 = 0;
            D_00B28960 = D_00B28964;
        }
        if (!D_00B28964) {
            local_10 = D_00B28968[D_00B28960];
            local_1Cj = D_00B289A0[local_10].f0A;
            for (local_4i = 0; local_4i < 2; local_4i++) {
                D_00B289A0[local_10].f0C++;
                if (D_00B289A0[local_10].f0C > D_00B2899C) {
                    break;
                }
                *(Block8 *)local_Ci = *(Block8 *)((char *)D_00B289A4 + local_10 * 20);
                local_Ci[0] += rand() % (local_1Cj * 2) - local_1Cj;
                local_Ci[1] += rand() % (local_1Cj * 2) - local_1Cj;
                local_8h += rand() % (local_1Cj * 2) - local_1Cj;
                D_00B28948 = local_Ci[0] - D_00B28958;
                D_00B2894C = local_Ci[1] - D_00B2895A;
                D_00B28950 = local_8h - D_00B2895C;
                local_14b = func_00663370((P_00A21A58 *)&D_00B28948, (P_00A21A58 *)&D_00B28948);
                local_18e = func_006631F6(local_14b) / 4;
                local_20i = (S_004CF642_m20 *)(func_005BEBC0((int)func_004CFB55) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_20i + 4) = *(Block8 *)&D_00B28958;
                local_20i->f0C = local_18e * D_00B28948 >> 12;
                local_20i->f0E = local_18e * D_00B2894C >> 12;
                local_20i->f10 = local_18e * D_00B28950 >> 12;
                local_20i->f1C = 30 - local_24k->f02;
            }
            D_00B28960++;
            if (D_00B28960 >= D_00B28988) {
                local_4i = 0;
                for (local_10 = 0; local_4i < D_00B28988; local_4i++) {
                    if (D_00B289A0[local_4i].f0C >= D_00B2899C) {
                        local_10++;
                    }
                }
                if (local_10 >= D_00B28988) {
                    D_00B28964 = 2;
                } else {
                    D_00B28964 = 1;
                }
            }
        }
        if (local_24k->f02 == 25) {
            for (local_4i = 0; local_4i < 10; local_4i++) {
                if (D_00B28998 & 1 << local_4i) {
                    func_005C00C8(local_4i);
                }
            }
        }
        if (local_24k->f02 >= 30) {
            local_24k->f00 = 0xffff;
        }
        local_24k->f02++;
    }
}

/* @draft 0x004CFB55 ff7 func_004CFB55 */
void func_004CFB55(void)
{
    int local_84h[4];
    int local_74j[2];
    int local_6Cj[2];
    S_004CFB55_m64 *local_64h;
    int local_60e;
    int local_5Ci;
    int local_58c;
    int unused_54n;
    int local_50d;
    s16 local_4Cd[2];
    s16 local_48b;
    int local_44[8];
    int local_24a[4];
    S_005D1B14_8 *local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_64h = (S_004CFB55_m64 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cd[0] = 0;
    local_4Cd[1] = 0;
    local_48b = 0x400;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cd, (S_00663133_8 *)(int)local_84h);
    *(int *)((char *)local_74j + 2) = local_64h->f04;
    *(int *)((char *)local_74j + 6) = local_64h->f06;
    *(int *)((char *)local_6Cj + 2) = local_64h->f08;
    local_60e = local_64h->f0C;
    local_5Ci = local_64h->f0E;
    local_58c = local_64h->f10;
    func_00663370((P_00A21A58 *)(int)&local_60e, (P_00A21A58 *)(int)&local_60e);
    local_50d = func_005D31B0((P_00A97BB4 *)D_00823CE0, (P_00A97BB4 *)(int)&local_60e, (P_00A21A58 *)(int)local_24a);
    func_005D3261(local_50d, (S_005D3261_C *)(int)local_44, (S_005D3261_10 *)(int)local_24a);
    func_00661BF4((S_005D2B8F_C *)(int)local_44, (S_00660E0B_8 *)(int)local_84h);
    local_8i = 0xccc;
    local_Ck = local_8i;
    local_10o = local_Ck;
    func_00662E50((S_005D2B8F_C *)(int)local_84h, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_84h, (S_00660E0B_8 *)(int)local_84h);
    func_00663133((S_00663133_8 *)(int)local_84h);
    local_60e = 0;
    local_5Ci = 0;
    local_58c = 0;
    func_00661763((S_005D2B8F_C *)(int)local_84h, (P_00A21A58 *)(int)&local_60e, (S_00661763_10 *)(int)&local_60e);
    *(int *)((char *)local_74j + 2) += local_60e;
    *(int *)((char *)local_74j + 6) += local_5Ci;
    *(int *)((char *)local_6Cj + 2) += local_58c;
    func_006631C7((S_00660E0B_8 *)(int)local_84h);
    local_14n = (S_005D1B14_8 *)func_00660AC0(0);
    local_14n->f00 = func_00688905(D_00B28984, D_00B28A30);
    local_14n->f04 = 128;
    local_14n->f08 = 0;
    local_14n->f0A = 0;
    local_14n->f0C = 0;
    local_14n->f0E = 0;
    if (local_64h->f02 >= 6) {
        local_14n->f04 |= 8;
        local_14n->f00 = func_00688905(D_00B28984 + 15, D_00B28A30);
        local_14n->f0A = (local_64h->f02 - 6) * 0x400;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_14n, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_64h->f02 >= 10) {
        local_64h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_64h->f02 < 4) {
            local_64h->f04 += local_64h->f0C;
            local_64h->f06 += local_64h->f0E;
            local_64h->f08 += local_64h->f10;
        }
        local_64h->f02++;
    }
}
