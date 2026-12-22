#include "game.h"

/* @draft 0x0053EE30 ff7 func_0053EE30 */
void func_0053EE30(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B5A698) {
        local_E4o = 4;
        local_4i = (S_00428FFC_mC *)D_00899EC8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/AWA2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B5A698, local_18e);
    }
}

/* @draft 0x0053EEC0 ff7 func_0053EEC0 */
void func_0053EEC0(int arg0, int arg1)
{
    func_0053EE30();
    D_00B5A048 = 0;
    D_00B5A04C = 0xa00;
    D_00B5A054 = 0;
    func_0053EEF5(arg0, arg1);
}

/* @draft 0x0053EEF5 ff7 func_0053EEF5 */
void func_0053EEF5(int arg0, int arg1)
{
    s16 local_4i;

    func_005BFCAE(arg0, arg1, 4, (int)func_0053EF58);
    func_00430CA2(287, arg1, 64);
    for (local_4i = 0; local_4i < 200; local_4i++) {
        D_00B5A058[local_4i].f00 = 0;
    }
}

/* @draft 0x0053EF58 ff7 func_0053EF58 */
void func_0053EF58(int arg0, int arg1)
{
    S_0053EF58_m4 *local_4i;

    local_4i = (S_0053EF58_m4 *)(func_005BEBC0((int)func_0053EFCE) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg1, D_00BD2828[arg1].f33, (P_00BADF18 *)((int)local_4i + 4));
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 12));
    local_4i->f1C = arg0;
}

/* @draft 0x0053EFCE ff7 func_0053EFCE */
void func_0053EFCE(void)
{
    S_0053EFCE_m24 *local_24;
    int unused_20b[3];
    s16 local_14d;
    S_0053EFCE_m10 *local_10c;
    s16 local_Ch;
    s16 local_8g;
    s16 local_4i;

    local_10c = (S_0053EFCE_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_10c->f02) {
            local_4i = func_00662033(local_10c->f0C - local_10c->f04, local_10c->f10 - local_10c->f08);
            local_24 = (S_0053EFCE_m24 *)(func_005BEBC0((int)func_0053F7B0) * 32 + (int)&D_00BECDC8[0].f00);
            local_24->f04 = local_10c->f04;
            local_24->f06 = local_10c->f06;
            local_24->f08 = local_10c->f08;
            local_24->f0C = (local_10c->f0C - local_10c->f04) / 20;
            local_24->f0E = 0;
            local_24->f10 = (local_10c->f10 - local_10c->f08) / 20;
            local_24->f14 = local_4i;
            local_24->f1A = 0;
            local_24 = (S_0053EFCE_m24 *)(func_005BEBC0((int)func_0053FC56) * 32 + (int)&D_00BECDC8[0].f00);
            local_24->f04 = local_10c->f04;
            local_24->f06 = local_10c->f06;
            local_24->f08 = local_10c->f08;
            local_24->f10 = 0x400;
            local_24->f0E = local_4i - 0x400;
            local_Ch = local_10c->f0C - local_10c->f04;
            local_8g = local_10c->f10 - local_10c->f08;
            local_14d = func_006631F6(local_Ch * local_Ch + local_8g * local_8g);
            local_24->f18 = local_14d * 0x1500 / 0xaf0;
            local_24->f1A = 0;
        }
        if (local_10c->f02 == 60) {
            func_005C00C8(local_10c->f1C);
        }
        if (local_10c->f02 == 30) {
            local_24 = (S_0053EFCE_m24 *)(func_005BEBC0((int)func_0053F3F9) * 32 + (int)&D_00BECDC8[0].f00);
            local_24->f04 = local_10c->f0C;
            local_24->f06 = local_10c->f0E;
            local_24->f08 = local_10c->f10;
            local_24->f18 = 0;
            local_24->f16 = 0;
            D_00BF7579 = 0;
            D_00BF7578 = D_00BF7579;
            D_00BF757A = 32;
            func_005BFBD5(0x1000, 10);
        }
        if (local_10c->f02 > 20 && local_10c->f02 < 40) {
            local_24 = (S_0053EFCE_m24 *)(func_005BEBC0((int)func_0053F328) * 32 + (int)&D_00BECDC8[0].f00);
            local_24->f04 = local_10c->f0C + rand() % 0x578 + (-700);
            local_24->f06 = local_10c->f0E + rand() % 0x578 + (-700);
            local_24->f08 = local_10c->f10 + rand() % 0x578 + (-700);
        }
        local_10c->f02++;
        if (local_10c->f02 == 70) {
            func_005BFBD5(0, 10);
            local_10c->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053F328 ff7 func_0053F328 */
void func_0053F328(void)
{
    S_0053F328_m4 *local_4i;

    local_4i = (S_0053F328_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899F18 = func_00688985(2, D_00B5A698);
    D_00899F1C = func_00688945(2, D_00B5A698);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_00899F24 = local_4i->f02;
    D_00B5A050 = func_005D1F6B((S_005D1F6B_8 *)&D_00899F18, D_00BD27D8 + 112, 12, D_00B5A050);
    if (!D_00DB2454 && D_00899F18) {
        local_4i->f02++;
        if (local_4i->f02 >= D_00899F18->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053F3F9 ff7 func_0053F3F9 */
void func_0053F3F9(void)
{
    S_0053F3F9_m4 *local_4i;

    local_4i = (S_0053F3F9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), D_00B5A04C, -1000);
    func_00666D40();
    func_0053F4E2(8, local_4i->f16, 256, D_00B5A048);
    local_4i->f16 += 256;
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 15) {
            D_00B5A048 += 16;
        }
        if (local_4i->f02 > 32) {
            D_00B5A04C -= 300;
            D_00B5A048 -= 30;
        }
        local_4i->f02++;
        if (local_4i->f02 == 40) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053F4E2 ff7 func_0053F4E2 */
void func_0053F4E2(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    P_00824EA0 *local_4Cl;
    int local_48j;
    int local_44g;
    s16 local_40i;
    S_0053F4E2_m3C *local_3Ci;
    s16 local_38f[2];
    s16 local_34g;
    s16 local_30d[2];
    s16 local_2Ch;
    s16 local_28b;
    s16 local_24c[2];
    s16 local_20p;
    s16 local_1Cc[2];
    s16 local_18a;
    int local_14n;
    s16 local_10o;
    s16 local_Ck;
    int local_8i;
    s16 local_4i;

    local_14n = arg3 << 16 | 0x2e000000 | arg3 * 256 | arg3;
    local_10o = 0;
    local_40i = 0x7908;
    local_3Ci = (S_0053F4E2_m3C *)func_00666D07();
    *(u8 *)((char *)local_3Ci + 7) |= 2;
    for (local_28b = 0; local_28b < 32; local_28b++) {
        local_4i = func_00661FF8(arg1 + local_28b * arg2) * arg0 >> 12;
        local_Ck = func_00661FF8(arg1 + (local_28b + 1) * arg2) * arg0 >> 12;
        local_1Cc[0] = local_4i - 120;
        local_24c[0] = local_4i + 120;
        local_30d[0] = local_Ck - 120;
        local_38f[0] = local_Ck + 120;
        local_24c[1] = local_28b * 240 / 32 - 120;
        local_1Cc[1] = local_24c[1];
        local_38f[1] = (local_28b + 1) * 240 / 32 - 120;
        local_30d[1] = local_38f[1];
        local_1Cc[0] <<= 3;
        local_24c[0] <<= 3;
        local_30d[0] <<= 3;
        local_38f[0] <<= 3;
        local_1Cc[1] <<= 3;
        local_24c[1] <<= 3;
        local_30d[1] <<= 3;
        local_38f[1] <<= 3;
        local_34g = 0;
        local_2Ch = local_34g;
        local_20p = local_2Ch;
        local_18a = local_20p;
        local_44g = func_006679D7((P_00A2AB88 *)(int)local_1Cc, (S_006672BF_C *)(int)local_24c, (S_006672BF_10 *)(int)local_30d, (S_006672BF_14 *)(int)local_38f, (int *)((int)local_3Ci + 8), (int *)((int)local_3Ci + 16), (int *)((int)local_3Ci + 24), (int *)((int)local_3Ci + 32), (int)&local_8i, (int *)(int)&local_48j);
        if (local_44g > 0) {
            local_3Ci->f00 = 0x9000000;
            local_3Ci->f04 = local_14n;
            local_3Ci->f1C = 0;
            local_3Ci->f0C = 0;
            local_3Ci->f24 = 240;
            local_3Ci->f14 = 240;
            local_3Ci->f15 = local_28b * 240 / 32;
            local_3Ci->f0D = local_3Ci->f15;
            local_3Ci->f25 = (local_28b + 1) * 240 / 32;
            local_3Ci->f1D = local_3Ci->f25;
            local_3Ci->f16 = local_10o;
            local_3Ci->f0E = local_40i;
            local_4Cl = func_00688945(3, D_00B5A698);
            if (local_4Cl) {
                func_00666D6A(11, 1, (S_00428FFC_mC *)local_4Cl);
            }
            func_00669EEE((S_00669EEE_m64 *)local_3Ci);
        }
    }
    D_00B5A050 = (S_0044246C_m50 *)local_3Ci;
}

/* @draft 0x0053F7B0 ff7 func_0053F7B0 */
void func_0053F7B0(void)
{
    S_0053F7B0_m10 *local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_0053F99E_8 *local_4i;

    local_4i = (S_0053F99E_8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0053F99E(local_4i);
    if (D_00DB2454) {
    } else {
        local_4i->f1A += 8;
        if (local_4i->f02 > 0 && local_4i->f02 < 25) {
            for (local_8e = 0; local_8e < 4; local_8e++) {
                local_10i = func_0053F939();
                if (local_10i) {
                    local_10i->f02 = rand() % 800;
                    local_10i->f04 = rand() % 0x1000;
                }
            }
        }
        local_8e = 0;
        for (local_Cd = 0; local_8e < 200; local_8e++) {
            if (D_00B5A058[local_8e].f00) {
                local_Cd++;
                D_00B5A058[local_8e].f04 -= 128;
                D_00B5A058[local_8e].f06++;
                if (D_00B5A058[local_8e].f06 == 25) {
                    D_00B5A058[local_8e].f00 = 0;
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 > 25 && !local_Cd) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0053F939 ff7 func_0053F939 */
S_0053F7B0_m10 *func_0053F939(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (!D_00B5A058[local_4i].f00) {
            D_00B5A058[local_4i].f00 = 1;
            D_00B5A058[local_4i].f06 = 0;
            return (S_0053F7B0_m10 *)((int)&D_00B5A058[0].f00 + local_4i * 8);
        }
    }
    return 0;
}

/* @draft 0x0053F99E ff7 func_0053F99E */
void func_0053F99E(S_0053F99E_8 *arg0)
{
    s16 local_48j[2];
    s16 local_44g;
    int local_40i;
    s16 local_3Ci[2];
    s16 local_38c;
    s16 local_34e;
    int unused_30n;
    s16 local_2Cf;
    int local_28a[4];
    int local_18n[2];
    int local_10o[2];
    s16 local_8h;
    int unused_4m;

    D_00899F28 = func_00688985(1, D_00B5A698);
    D_00899F2C = func_00688945(1, D_00B5A698);
    local_44g = 0;
    local_48j[0] = local_44g;
    local_48j[1] = arg0->f14;
    func_00662598((P_009E5084 *)(int)local_48j, (S_005D2B8F_C *)(int)local_28a);
    *(int *)((char *)local_10o + 2) = 0;
    *(int *)((char *)local_18n + 6) = *(int *)((char *)local_10o + 2);
    *(int *)((char *)local_18n + 2) = *(int *)((char *)local_18n + 6);
    local_8h = 0;
    for (local_34e = 0; local_8h < 200; local_8h++) {
        if (D_00B5A058[local_8h].f00) {
            local_34e++;
            local_3Ci[0] = func_00661FBD(D_00B5A058[local_8h].f04) * D_00B5A058[local_8h].f02 * D_00B5A058[local_8h].f06 / 20 * (arg0->f1A + 256) >> 20;
            local_3Ci[1] = func_00661FF8(D_00B5A058[local_8h].f04) * D_00B5A058[local_8h].f02 * D_00B5A058[local_8h].f06 / 20 * (arg0->f1A + 256) >> 20;
            local_38c = 0;
            func_00663133((S_00663133_8 *)(int)local_28a);
            func_006631C7((S_00660E0B_8 *)(int)local_28a);
            func_00662A63((P_009E5084 *)(int)local_3Ci, (S_00662A63_C *)(int)local_3Ci, (int *)(int)&local_40i);
            local_3Ci[0] += arg0->f04 + arg0->f0C * D_00B5A058[local_8h].f06;
            local_3Ci[1] += arg0->f06 + arg0->f0E * D_00B5A058[local_8h].f06;
            local_38c += arg0->f08 + arg0->f10 * D_00B5A058[local_8h].f06;
            local_2Cf = D_00B5A058[local_8h].f06 < 17 ? 8 : 25 - D_00B5A058[local_8h].f06;
            func_005D2AB4((P_009E5084 *)(int)local_3Ci, D_00B5A058[local_8h].f06 * 64 + 0x800, 0);
            D_00899F32 = local_2Cf * 16;
            D_00899F31 = D_00899F32;
            D_00899F30 = D_00899F31;
            D_00B5A050 = func_005D1F6B((S_005D1F6B_8 *)&D_00899F28, D_00BD27D8 + 112, 12, D_00B5A050);
        }
    }
}

/* @draft 0x0053FC56 ff7 func_0053FC56 */
void func_0053FC56(void)
{
    int local_54g[4];
    int local_44f[2];
    int local_3Ch[2];
    int unused_34k[4];
    S_0053FC56_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_0053FC56_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00899F48 = func_00688905(0, D_00B5A698);
    local_24o->f0C = -local_24o->f02 * 128;
    func_00662598((P_009E5084 *)((int)local_24o + 12), (S_005D2B8F_C *)(int)local_54g);
    D_00899F3C = local_24o->f18;
    D_00899F40 = (local_24o->f1A + 256) * 0x1a00 >> 8;
    D_00899F38 = D_00899F40;
    func_00662E50((S_005D2B8F_C *)(int)local_54g, (P_00A97BB4 *)&D_00899F38);
    *(int *)((char *)local_44f + 2) = local_24o->f04;
    *(int *)((char *)local_44f + 6) = local_24o->f06;
    *(int *)((char *)local_3Ch + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    D_00899F52 = D_00B5A054 * 16;
    D_00B5A050 = func_005D1B14((S_005D1B14_8 *)&D_00899F48, D_00BD27D8 + 112, 12, D_00B5A050);
    if (D_00DB2454) {
    } else {
        local_24o->f1A += 8;
        if (local_24o->f02 < 8) {
            D_00B5A054++;
        }
        if (local_24o->f02 > 37) {
            D_00B5A054--;
        }
        local_24o->f02++;
        if (local_24o->f02 == 45) {
            local_24o->f00 = 0xffff;
        }
    }
}
