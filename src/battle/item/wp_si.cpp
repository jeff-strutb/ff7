#include "game.h"

/* @draft 0x004CFE20 ff7 func_004CFE20 */
void func_004CFE20(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B28D58) {
        local_E4o = 28;
        local_4i = (S_00428FFC_mC *)D_00823ED8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("item/wp_si", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B28D58, local_18e);
    }
}

/* @draft 0x004CFEB0 ff7 func_004CFEB0 */
void func_004CFEB0(int arg0, int arg1)
{
    D_00B28D1C = 0;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004CFED9 ff7 func_004CFED9 */
void func_004CFED9(int arg0, int arg1)
{
    D_00B28D1C = 1;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004CFF02 ff7 func_004CFF02 */
void func_004CFF02(int arg0, int arg1)
{
    D_00B28D1C = 2;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004CFF2B ff7 func_004CFF2B */
void func_004CFF2B(int arg0, int arg1)
{
    D_00B28D1C = 3;
    D_00B28D18 = 1;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004CFF54 ff7 func_004CFF54 */
void func_004CFF54(int arg0, int arg1)
{
    D_00B28D1C = 4;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004CFF7D ff7 func_004CFF7D */
void func_004CFF7D(int arg0, int arg1)
{
    D_00B28D1C = 5;
    D_00B28D18 = 1;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004CFFA6 ff7 func_004CFFA6 */
void func_004CFFA6(int arg0, int arg1)
{
    D_00B28D1C = 6;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004CFFCF ff7 func_004CFFCF */
void func_004CFFCF(int arg0, int arg1)
{
    D_00B28D1C = 7;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004CFFF8 ff7 func_004CFFF8 */
void func_004CFFF8(int arg0, int arg1)
{
    D_00B28D1C = 8;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004D0021 ff7 func_004D0021 */
void func_004D0021(int arg0, int arg1)
{
    D_00B28D1C = 9;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004D004A ff7 func_004D004A */
void func_004D004A(int arg0, int arg1)
{
    D_00B28D1C = 10;
    D_00B28D18 = 1;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004D0073 ff7 func_004D0073 */
void func_004D0073(int arg0, int arg1)
{
    D_00B28D1C = 11;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004D009C ff7 func_004D009C */
void func_004D009C(int arg0, int arg1)
{
    D_00B28D1C = 12;
    D_00B28D18 = 2;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004D00C5 ff7 func_004D00C5 */
void func_004D00C5(int arg0, int arg1)
{
    D_00B28D1C = 13;
    D_00B28D18 = 0;
    func_004D00EE(arg0, arg1);
}

/* @draft 0x004D00EE ff7 func_004D00EE */
void func_004D00EE(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_004CFE20();
    D_00B28D28 = arg0;
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B28A38 = local_4i;
            }
        }
    }
    D_00B28D38 = arg1;
    func_005BEBC0((int)func_004D018E);
}

/* @draft 0x004D018E ff7 func_004D018E */
void func_004D018E(void)
{
    int local_2Cl[8];
    S_004D018E_mC *local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_Cd = (S_004D018E_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd->f00 = 0xffff;
    func_005D2D70(D_00B28A38, D_00BD2828[D_00B28A38].f2B, (P_00BADF18 *)&D_00B28D20);
    func_005D2D70(D_00B28D38, D_00BD2828[D_00B28D38].f2B, (P_00BADF18 *)&D_00B28B90);
    D_00B28B96 = D_00BD2828[D_00B28D38].f160;
    local_8e[0] = 0;
    local_8e[1] = D_00B28B96;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8e, (S_00663133_8 *)(int)local_2Cl);
    func_00661763((S_005D2B8F_C *)(int)local_2Cl, (P_00A21A58 *)D_00824108, (S_00661763_10 *)D_00B28D48);
    switch (D_00B28D18) {
    case 0:
        local_Cd = (S_004D018E_mC *)(func_005BEBC0((int)func_004D035C) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 1:
        local_Cd = (S_004D018E_mC *)(func_005BEBC0((int)func_004D0856) * 32 + (int)&D_00BECDC8[0].f00);
        break;
    case 2:
        local_Cd = (S_004D018E_mC *)(func_005BEBC0((int)func_004D0C25) * 32 + (int)&D_00BECDC8[0].f00);
    }
    local_Cd->f1C = 0;
    func_004D02DA();
}

/* @draft 0x004D02DA ff7 func_004D02DA */
void func_004D02DA(void)
{
    int unused_Cj;
    int local_8;
    int local_4i;

    for (local_4i = 0; local_4i < 2; local_4i++) {
        D_00B28AB8[local_4i].f08 = 0;
        D_00B28AB8[local_4i].f04 = 0;
        D_00B28AB8[local_4i].f00 = 0;
        for (local_8 = 0; local_8 < 24; local_8++) {
            *(int *)((char *)D_00B28AB8 + local_4i * 108 + local_8 * 4 + 12) = 0;
        }
    }
}

/* @draft 0x004D035C ff7 func_004D035C */
void func_004D035C(void)
{
    S_004D035C_m24 *local_24i;
    S_004D035C_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004D035C_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28AA8 = D_00B28D20 - D_00B28B90;
            D_00B28AAC = D_00B28D22 - D_00B28B92;
            D_00B28AB0 = D_00B28D24 - D_00B28B94;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28AA8, (P_00A21A58 *)&D_00B28AA8);
            local_8f = func_006631F6(local_4i) / 10;
            local_20d = (S_004D035C_m20 *)(func_005BEBC0((int)func_004D0526) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28B90;
            local_20d->f0C = local_8f * D_00B28AA8 >> 12;
            local_20d->f0E = local_8f * D_00B28AAC >> 12;
            local_20d->f10 = local_8f * D_00B28AB0 >> 12;
            local_20d->f12 = 204;
            local_20d->f0A = 204;
            D_00B28D30 = local_20d->f04 - local_20d->f0C;
            D_00B28D32 = local_20d->f06 - local_20d->f0E;
            D_00B28D34 = local_20d->f08 - local_20d->f10;
        }
        if (local_24i->f02 == 11) {
            func_005C00C8(D_00B28A38);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28D20), 342);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004D0526 ff7 func_004D0526 */
void func_004D0526(void)
{
    int local_7Cl[4];
    int local_6C[2];
    int local_64[2];
    S_004D0526_m5C *local_5Ck;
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

    local_5Ck = (S_004D0526_m5C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40p = func_005D31B0((P_00A97BB4 *)D_00B28D48, (P_00A97BB4 *)&D_00B28AA8, (P_00A21A58 *)(int)local_14);
    local_44b = local_40p / 190 + 1;
    local_48a = (func_00661FF8(local_5Ck->f0A) * -300 >> 12) * local_44b;
    local_3Cd[0] = 0;
    local_3Cd[1] = 0;
    local_38m = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_3Cd, (S_00663133_8 *)(int)local_7Cl);
    *(int *)((char *)local_6C + 2) = local_5Ck->f04;
    *(int *)((char *)local_6C + 6) = local_5Ck->f06 + local_48a;
    *(int *)((char *)local_64 + 2) = local_5Ck->f08;
    local_58e = *(int *)((char *)local_6C + 2) - D_00B28D30;
    local_54f = *(int *)((char *)local_6C + 6) - D_00B28D32;
    local_50c = *(int *)((char *)local_64 + 2) - D_00B28D34;
    func_00663370((P_00A21A58 *)(int)&local_58e, (P_00A21A58 *)(int)&local_58e);
    local_40p = func_005D31B0((P_00A97BB4 *)D_00824108, (P_00A97BB4 *)(int)&local_58e, (P_00A21A58 *)(int)local_14);
    func_005D3261(local_40p, (S_005D3261_C *)(int)local_34o, (S_005D3261_10 *)(int)local_14);
    func_00661BF4((S_005D2B8F_C *)(int)local_34o, (S_00660E0B_8 *)(int)local_7Cl);
    if (!D_00DB2454 && local_5Ck->f02 < 10) {
        D_00B28D30 = *(s16 *)((char *)local_6C + 2);
        D_00B28D32 = *(s16 *)((char *)local_6C + 6);
        D_00B28D34 = *(s16 *)((char *)local_64 + 2);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_7Cl, (S_00660E0B_8 *)(int)local_7Cl);
    func_00663133((S_00663133_8 *)(int)local_7Cl);
    local_58e = 0;
    local_54f = 0;
    local_50c = 420;
    func_00661763((S_005D2B8F_C *)(int)local_7Cl, (P_00A21A58 *)(int)&local_58e, (S_00661763_10 *)(int)&local_58e);
    *(int *)((char *)local_6C + 2) += local_58e;
    *(int *)((char *)local_6C + 6) += local_54f;
    *(int *)((char *)local_64 + 2) += local_50c;
    func_006631C7((S_00660E0B_8 *)(int)local_7Cl);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(D_00B28D1C, D_00B28D58);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_5Ck->f02 >= 22) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28D1C + 14, D_00B28D58);
        local_4i->f0A = (local_5Ck->f02 - 22) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_5Ck->f02 >= 30) {
        local_5Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_5Ck->f02 < 10) {
            local_5Ck->f04 += local_5Ck->f0C;
            local_5Ck->f06 += local_5Ck->f0E;
            local_5Ck->f08 += local_5Ck->f10;
            local_5Ck->f0A += local_5Ck->f12;
        }
        local_5Ck->f02++;
    }
}

/* @draft 0x004D0856 ff7 func_004D0856 */
void func_004D0856(void)
{
    S_004D0856_m24 *local_24i;
    S_004D0856_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004D0856_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28AA8 = D_00B28D20 - D_00B28B90;
            D_00B28AAC = D_00B28D22 - D_00B28B92;
            D_00B28AB0 = D_00B28D24 - D_00B28B94;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28AA8, (P_00A21A58 *)&D_00B28AA8);
            local_8f = func_006631F6(local_4i) / 5;
            local_20d = (S_004D0856_m20 *)(func_005BEBC0((int)func_004D09CA) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28B90;
            local_20d->f0C = local_8f * D_00B28AA8 >> 12;
            local_20d->f0E = local_8f * D_00B28AAC >> 12;
            local_20d->f10 = local_8f * D_00B28AB0 >> 12;
        }
        if (local_24i->f02 == 5) {
            func_005C00C8(D_00B28A38);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28D20), 342);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004D09CA ff7 func_004D09CA */
void func_004D09CA(void)
{
    int local_74j[4];
    int local_64[2];
    int local_5Ck[2];
    S_004D09CA_m54 *local_54e;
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

    local_54e = (S_004D09CA_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cd[0] = 0;
    local_3Cd[1] = 0;
    local_38m = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_3Cd, (S_00663133_8 *)(int)local_74j);
    *(int *)((char *)local_64 + 2) = local_54e->f04;
    *(int *)((char *)local_64 + 6) = local_54e->f06;
    *(int *)((char *)local_5Ck + 2) = local_54e->f08;
    local_40p = func_005D31B0((P_00A97BB4 *)D_00824108, (P_00A97BB4 *)&D_00B28AA8, (P_00A21A58 *)(int)local_14);
    func_005D3261(local_40p, (S_005D3261_C *)(int)local_34o, (S_005D3261_10 *)(int)local_14);
    func_00661BF4((S_005D2B8F_C *)(int)local_34o, (S_00660E0B_8 *)(int)local_74j);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74j, (S_00660E0B_8 *)(int)local_74j);
    func_00663133((S_00663133_8 *)(int)local_74j);
    local_50f = 0;
    local_4Cf = 0;
    local_48d = 420;
    func_00661763((S_005D2B8F_C *)(int)local_74j, (P_00A21A58 *)(int)&local_50f, (S_00661763_10 *)(int)&local_50f);
    *(int *)((char *)local_64 + 2) += local_50f;
    *(int *)((char *)local_64 + 6) += local_4Cf;
    *(int *)((char *)local_5Ck + 2) += local_48d;
    func_006631C7((S_00660E0B_8 *)(int)local_74j);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(D_00B28D1C, D_00B28D58);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_54e->f02 >= 22) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28D1C + 14, D_00B28D58);
        local_4i->f0A = (local_54e->f02 - 22) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_54e->f02 >= 30) {
        local_54e->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_54e->f02 < 5) {
            local_54e->f04 += local_54e->f0C;
            local_54e->f06 += local_54e->f0E;
            local_54e->f08 += local_54e->f10;
        }
        local_54e->f02++;
    }
}

/* @draft 0x004D0C25 ff7 func_004D0C25 */
void func_004D0C25(void)
{
    S_004D0C25_m24 *local_24i;
    S_004D0C25_m20 *local_20d;
    int unused_1Cp[5];
    int local_8f;
    int local_4i;

    local_24i = (S_004D0C25_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_24i->f02) {
            D_00B28AA8 = D_00B28D20 - D_00B28B90;
            D_00B28AAC = D_00B28D22 - D_00B28B92;
            D_00B28AB0 = D_00B28D24 - D_00B28B94;
            local_4i = func_00663370((P_00A21A58 *)&D_00B28AA8, (P_00A21A58 *)&D_00B28AA8);
            local_8f = func_006631F6(local_4i) * 3 / 7;
            local_20d = (S_004D0C25_m20 *)(func_005BEBC0((int)func_004D1880) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_20d + 4) = *(Block8 *)&D_00B28B90;
            local_20d->f0C = local_8f * D_00B28AA8 >> 12;
            local_20d->f0E = local_8f * D_00B28AAC >> 12;
            local_20d->f10 = local_8f * D_00B28AB0 >> 12;
            *(Block8 *)&D_00B28D40 = *(Block8 *)((char *)local_20d + 4);
            D_00B28D30 = local_20d->f04 - local_20d->f0C;
            D_00B28D32 = local_20d->f06 - local_20d->f0E;
            D_00B28D34 = local_20d->f08 - local_20d->f10;
            local_8f = 0;
            local_20d = (S_004D0C25_m20 *)(func_005BEBC0((int)func_004D0FEB) * 32 + (int)&D_00BECDC8[0].f00);
            local_20d->f1C = local_8f;
            D_00B28A40[local_8f].f00 = 128;
            D_00B28A40[local_8f].f01 = 128;
            D_00B28A40[local_8f].f02 = 128;
            D_00B28A40[local_8f].f04 = 4;
            D_00B28A40[local_8f].f05 = 4;
            D_00B28A40[local_8f].f06 = 4;
            D_00B28A40[local_8f].f08 = 0;
            D_00B28A40[local_8f].f0C = -300;
            D_00B28A40[local_8f].f10 = 96;
            D_00B28A40[local_8f].f18 = 0;
            D_00B28A40[local_8f].f1C = -32;
            D_00B28A40[local_8f].f24 = 8;
            D_00B28A40[local_8f].f28 = 8;
            D_00B28A40[local_8f].f30 = -400;
            local_8f = 1;
            local_20d = (S_004D0C25_m20 *)(func_005BEBC0((int)func_004D0FEB) * 32 + (int)&D_00BECDC8[0].f00);
            local_20d->f1C = local_8f;
            D_00B28A40[local_8f].f00 = 128;
            D_00B28A40[local_8f].f01 = 128;
            D_00B28A40[local_8f].f02 = 128;
            D_00B28A40[local_8f].f04 = 4;
            D_00B28A40[local_8f].f05 = 4;
            D_00B28A40[local_8f].f06 = 4;
            D_00B28A40[local_8f].f08 = 0x800;
            D_00B28A40[local_8f].f0C = -300;
            D_00B28A40[local_8f].f10 = 96;
            D_00B28A40[local_8f].f18 = 0;
            D_00B28A40[local_8f].f1C = -32;
            D_00B28A40[local_8f].f24 = 8;
            D_00B28A40[local_8f].f28 = 8;
            D_00B28A40[local_8f].f30 = -400;
        }
        if (local_24i->f02 == 6) {
            func_005C00C8(D_00B28A38);
            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00B28D20), 342);
        }
        if (local_24i->f02 >= 30) {
            local_24i->f00 = 0xffff;
        }
        local_24i->f02++;
    }
}

/* @draft 0x004D0FEB ff7 func_004D0FEB */
void func_004D0FEB(void)
{
    S_004D0FEB_m34 *local_34k;
    int local_30;
    int *local_2Cl;
    int local_28f;
    int unused_24p;
    int local_20e;
    S_004D0FEB_m1C *local_1Ce;
    int local_18c;
    S_004D0FEB_m14 *local_14a;
    int local_10n;
    S_004D0FEB_mC *local_Cj;
    int local_8h;
    S_004D0FEB_m4 *local_4i;

    local_34k = (S_004D0FEB_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14a = (S_004D0FEB_m14 *)func_00660AC0(0);
    local_2Cl = (int *)(local_34k->f1C * 108 + (int)&D_00B28AB8[0].f00);
    local_4i = (S_004D0FEB_m4 *)(local_34k->f1C * 52 + (int)&D_00B28A40[0].f00);
    local_1Ce = (S_004D0FEB_m1C *)(local_34k->f1C * 192 + (int)D_00B28B98);
    if (!D_00DB2454) {
        *(Block8 *)((char *)local_14a + 16) = *(Block8 *)&D_00B28D40;
        *(Block8 *)((char *)local_14a + 24) = *(Block8 *)&D_00B28D30;
        local_14a->f20 = local_14a->f10 + local_14a->f18 >> 1;
        local_14a->f22 = local_14a->f12 + local_14a->f1A >> 1;
        local_14a->f24 = local_14a->f14 + local_14a->f1C >> 1;
        local_1Ce[*local_2Cl].f00 = local_14a->f20 + local_14a->f18 >> 1;
        local_1Ce[*local_2Cl].f02 = local_14a->f22 + local_14a->f1A >> 1;
        local_1Ce[*local_2Cl].f04 = local_14a->f24 + local_14a->f1C >> 1;
        func_004D17D5(local_2Cl, (S_004D0FEB_mC *)((int)local_1Ce + *local_2Cl * 8));
        *(Block8 *)((char *)local_1Ce + *local_2Cl * 8) = *(Block8 *)((char *)local_14a + 32);
        func_004D17D5(local_2Cl, (S_004D0FEB_mC *)((int)local_1Ce + *local_2Cl * 8));
        local_1Ce[*local_2Cl].f00 = local_14a->f20 + local_14a->f10 >> 1;
        local_1Ce[*local_2Cl].f02 = local_14a->f22 + local_14a->f12 >> 1;
        local_1Ce[*local_2Cl].f04 = local_14a->f24 + local_14a->f14 >> 1;
        func_004D17D5(local_2Cl, (S_004D0FEB_mC *)((int)local_1Ce + *local_2Cl * 8));
        *(Block8 *)((char *)local_1Ce + *local_2Cl * 8) = *(Block8 *)((char *)local_14a + 16);
        func_004D17D5(local_2Cl, (S_004D0FEB_mC *)((int)local_1Ce + *local_2Cl * 8));
    }
    local_10n = func_005D31B0((P_00A97BB4 *)D_00824108, (P_00A97BB4 *)&D_00B28AA8, (P_00A21A58 *)((int)local_14a + 196));
    func_005D3261(local_10n, (S_005D3261_C *)((int)local_14a + 120), (S_005D3261_10 *)((int)local_14a + 196));
    func_00661763((S_005D2B8F_C *)((int)local_14a + 120), (P_00A21A58 *)D_00824108, (S_00661763_10 *)((int)local_14a + 180));
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    func_00662E1F(local_4i->f00, local_4i->f01, local_4i->f02);
    local_14a->f58 = local_4i->f04;
    local_14a->f54 = local_14a->f58;
    local_8h = local_4i->f08 + local_34k->f02 * local_4i->f0C;
    local_14a->f60 = local_4i->f18;
    local_14a->f68 = local_4i->f24;
    local_28f = local_4i->f30;
    local_30 = local_2Cl[2] - 1;
    local_10n = *local_2Cl - 1;
    if (local_10n < 0) {
        local_10n = 23;
    }
    *(Block8 *)((char *)local_14a + 48) = *(Block8 *)local_2Cl[local_10n + 3];
    local_14a->f30 += -local_28f * local_14a->fB4 >> 12;
    local_14a->f32 += -local_28f * local_14a->fB8 >> 12;
    local_14a->f34 += -local_28f * local_14a->fBC >> 12;
    func_004D1788(local_14a, (P_009E5084 *)((int)local_14a + 48), (P_009E5084 *)((int)local_14a + 48));
    for (local_20e = 1; local_20e <= local_30; local_10n--, local_20e++) {
        if (local_10n < 0) {
            local_10n = 23;
        }
        local_18c = local_10n - 1;
        if (local_18c < 0) {
            local_18c = 23;
        }
        local_8h += local_4i->f10;
        local_14a->f30 = 0;
        local_14a->f32 = local_14a->f60;
        local_14a->f34 = local_28f;
        local_14a->f74 = local_8h - local_14a->f68;
        func_00662598((P_009E5084 *)((int)local_14a + 112), (S_005D2B8F_C *)((int)local_14a + 150));
        func_006617FF((S_005D2B8F_C *)((int)local_14a + 150), (P_009E5084 *)((int)local_14a + 48), (P_00BADF18 *)((int)local_14a + 56));
        func_006617FF((S_005D2B8F_C *)((int)local_14a + 120), (P_009E5084 *)((int)local_14a + 56), (P_00BADF18 *)((int)local_14a + 56));
        local_14a->f74 = local_8h + local_14a->f68;
        func_00662598((P_009E5084 *)((int)local_14a + 112), (S_005D2B8F_C *)((int)local_14a + 150));
        func_006617FF((S_005D2B8F_C *)((int)local_14a + 150), (P_009E5084 *)((int)local_14a + 48), (P_00BADF18 *)((int)local_14a + 48));
        func_006617FF((S_005D2B8F_C *)((int)local_14a + 120), (P_009E5084 *)((int)local_14a + 48), (P_00BADF18 *)((int)local_14a + 48));
        local_14a->f60 += local_4i->f1C;
        local_14a->f68 += local_4i->f28;
        local_Cj = (S_004D0FEB_mC *)local_2Cl[local_18c + 3];
        local_14a->f30 += local_Cj->f00;
        local_14a->f32 += local_Cj->f02;
        local_14a->f34 += local_Cj->f04;
        local_14a->f38 += local_Cj->f00;
        local_14a->f3A += local_Cj->f02;
        local_14a->f3C += local_Cj->f04;
        local_14a->f48 = local_14a->f40;
        local_14a->f4C = local_14a->f44;
        local_14a->f50 = local_14a->f08;
        local_14a->f5C = local_14a->f58;
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        func_004D1788(local_14a, (P_009E5084 *)((int)local_14a + 48), (P_009E5084 *)((int)local_14a + 56));
        func_004D169A(local_14a, local_30 - local_20e, local_30);
    }
    if (local_34k->f02 >= 30) {
        local_34k->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_34k->f02 > 12) {
            local_2Cl[2] -= 2;
        }
        if (local_2Cl[2] < 2) {
            local_34k->f00 = 0xffff;
        }
        local_34k->f02++;
    }
}

/* @draft 0x004D169A ff7 func_004D169A */
void func_004D169A(S_004D0FEB_m14 *arg0, int arg1, int arg2)
{
    int local_18;
    int unused_14a;
    int local_10e;
    S_004D169A_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_10e = 0x1000 / arg2 * arg1;
    func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 84), local_10e, (P_00A76A28 *)((int)arg0 + 88));
    local_4i = arg0->f58;
    local_8g = arg0->f5C;
    local_Cg = (S_004D169A_mC *)D_00C10118;
    local_18 = arg0->f50 + arg0->f08 >> 1 >> 2;
    if (local_18 > 0) {
        local_Cg->f08 = arg0->f40;
        local_Cg->f10 = arg0->f44;
        local_Cg->f18 = arg0->f48;
        local_Cg->f20 = arg0->f4C;
        local_Cg->f04 = local_4i;
        local_Cg->f0C = local_4i;
        local_Cg->f14 = local_8g;
        local_Cg->f1C = local_8g;
        local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_Cg + 7) = 58;
        func_00669EEE((S_00669EEE_m64 *)local_Cg);
    }
    D_00C10118 = (S_0044246C_m50 *)local_Cg;
}

/* @draft 0x004D1788 ff7 func_004D1788 */
void func_004D1788(S_004D0FEB_m14 *arg0, P_009E5084 *arg1, P_009E5084 *arg2)
{
    arg0->f08 = func_00662B3D(arg1, (S_00662B3D_C *)((int)arg0 + 64), (int *)((int)arg0 + 4), (int *)((int)arg0 + 12));
    func_00662B3D(arg2, (S_00662B3D_C *)((int)arg0 + 68), (int *)((int)arg0 + 4), (int *)((int)arg0 + 12));
}

/* @draft 0x004D17D5 ff7 func_004D17D5 */
void func_004D17D5(int *arg0, S_004D0FEB_mC *arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = *arg0;
    local_8 = arg0[1];
    local_Cb = arg0[2];
    arg0[local_4i + 3] = (int)arg1;
    local_4i++;
    local_Cb++;
    if (local_Cb >= 24) {
        local_Cb = 24;
    }
    if (local_4i >= 24) {
        local_4i = 0;
    }
    if (local_4i == local_8) {
        local_8++;
        local_Cb--;
        if (local_Cb < 0) {
            local_Cb = 0;
        }
        if (local_8 >= 24) {
            local_8 = 0;
        }
    }
    *arg0 = local_4i;
    arg0[1] = local_8;
    arg0[2] = local_Cb;
}

/* @draft 0x004D1880 ff7 func_004D1880 */
void func_004D1880(void)
{
    int local_74j[4];
    int local_64[2];
    int local_5Ck[2];
    S_004D1880_m54 *local_54e;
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

    local_54e = (S_004D1880_m54 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Cd[0] = 0;
    local_3Cd[1] = 0;
    local_38m = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_3Cd, (S_00663133_8 *)(int)local_74j);
    *(int *)((char *)local_64 + 2) = local_54e->f04;
    *(int *)((char *)local_64 + 6) = local_54e->f06;
    *(int *)((char *)local_5Ck + 2) = local_54e->f08;
    local_40p = func_005D31B0((P_00A97BB4 *)D_00824108, (P_00A97BB4 *)&D_00B28AA8, (P_00A21A58 *)(int)local_14);
    func_005D3261(local_40p, (S_005D3261_C *)(int)local_34o, (S_005D3261_10 *)(int)local_14);
    func_00661BF4((S_005D2B8F_C *)(int)local_34o, (S_00660E0B_8 *)(int)local_74j);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_74j, (S_00660E0B_8 *)(int)local_74j);
    func_00663133((S_00663133_8 *)(int)local_74j);
    local_50f = 0;
    local_4Cf = 0;
    local_48d = 420;
    func_00661763((S_005D2B8F_C *)(int)local_74j, (P_00A21A58 *)(int)&local_50f, (S_00661763_10 *)(int)&local_50f);
    *(int *)((char *)local_64 + 2) += local_50f;
    *(int *)((char *)local_64 + 6) += local_4Cf;
    *(int *)((char *)local_5Ck + 2) += local_48d;
    func_006631C7((S_00660E0B_8 *)(int)local_74j);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(D_00B28D1C, D_00B28D58);
    local_4i->f04 = 128;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_54e->f02 >= 12) {
        local_4i->f04 |= 8;
        local_4i->f00 = func_00688905(D_00B28D1C + 14, D_00B28D58);
        local_4i->f0A = (local_54e->f02 - 12) * 227;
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
        *(int *)&D_00B28D30 = D_00B28D40;
        *(int *)&D_00B28D34 = D_00B28D44;
        *(Block8 *)&D_00B28D40 = *(Block8 *)((char *)local_54e + 4);
        local_54e->f02++;
    }
}
