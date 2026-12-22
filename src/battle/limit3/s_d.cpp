#include "game.h"

/* @draft 0x004C8E00 ff7 func_004C8E00 */
void func_004C8E00(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B28828) {
        local_E4o = 7;
        local_4i = (S_00428FFC_mC *)D_00822C08;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("limit3/s_d", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B28828, local_18e);
    }
}

/* @draft 0x004C8E90 ff7 func_004C8E90 */
int func_004C8E90(int arg0, int arg1)
{
    func_004C8E00();
    func_004C8EAC(arg0, arg1);
    return 0;
}

/* @draft 0x004C8EAC ff7 func_004C8EAC */
void func_004C8EAC(int arg0, int arg1)
{
    D_00AFDDEC = (int *)(func_005BEBC0((int)func_004C8EE4) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_004C8F25);
    D_00B28824 = arg0;
}

/* @draft 0x004C8EE4 ff7 func_004C8EE4 */
void func_004C8EE4(void)
{
    D_00B28820 = (S_0044246C_m50 *)(!D_00BE3EF8 ? D_00B00820 : D_00B14820);
    if (D_00BF756C <= 1) {
        *D_00AFDDEC = -1;
    }
}

/* @draft 0x004C8F25 ff7 func_004C8F25 */
void func_004C8F25(void)
{
    S_004C8F25_m8 *local_8a;
    int local_4i;

    local_8a = (S_004C8F25_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_004C8F25_m8 *)(func_005BEBC0((int)func_004C9074) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00B28824, (S_005BFE39_C *)((int)local_8a + 4));
    local_8a->f06 = 0xef20;
    local_8a->f10 = 0x900;
    local_8a->f1A = 0;
    for (local_4i = 0; local_4i < 180; local_4i++) {
        D_00AFDDF0[local_4i].f00 = 0;
    }
    for (local_4i = 0; local_4i < 120; local_4i++) {
        D_00AFEED0[local_4i].f00 = 0;
    }
    for (local_4i = 0; local_4i < 120; local_4i++) {
        D_00AFFA10[local_4i].f00 = 0;
    }
    for (local_4i = 0; local_4i < 30; local_4i++) {
        D_00B00550[local_4i].f00 = 0;
    }
    D_00AFDDE8 = rand() % 256;
    func_005BFF63(40, func_005C0035((P_009E5084 *)((int)local_8a + 4)), 296);
}

/* @draft 0x004C9074 ff7 func_004C9074 */
void func_004C9074(void)
{
    S_004C9074_m1C *local_1Ck;
    S_004C9074_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_004FAA1C_m14 *local_8g;
    s16 local_4i;

    local_1Ck = (S_004C9074_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_1Ck->f02 == 31) {
            local_18f = (S_004C9074_m18 *)(func_005BEBC0((int)func_004C9D12) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
            func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 613);
        }
        if (local_1Ck->f02 == 31) {
            local_18f = (S_004C9074_m18 *)(func_005BEBC0((int)func_004CA5BA) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
        }
        if (local_1Ck->f02 == 31) {
            local_18f = (S_004C9074_m18 *)(func_005BEBC0((int)func_004CABF5) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
        }
        if (local_1Ck->f02 == 8) {
            local_18f = (S_004C9074_m18 *)(func_005BEBC0((int)func_004C9857) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_18f + 4) = *(Block8 *)((char *)local_1Ck + 4);
        }
        if (local_1Ck->f02 == 54) {
            local_18f = (S_004C9074_m18 *)(func_005BEBC0((int)func_004C969E) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = 170;
            local_18f->f06 = 0xffb0;
            local_18f->f0C = 0xfb2e;
            local_18f->f10 = 655;
            local_18f->f12 = 16;
        }
        if (local_1Ck->f02 >= 40 && (local_1Ck->f02 <= 60 && local_1Ck->f02 & 1)) {
            local_10c = local_1Ck->f10;
            local_14d = local_10c * 2;
            local_18f = (S_004C9074_m18 *)(func_005BEBC0((int)func_004C9B72) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = local_1Ck->f04 + rand() % local_14d - local_10c;
            local_18f->f06 = 0;
            local_18f->f08 = local_1Ck->f08 + rand() % local_14d - local_10c;
            local_10c = 0x1174;
            local_14d = rand() % 0xa00 + 0x800;
            local_18f->f10 = 0;
            local_18f->f12 = (local_10c * local_14d >> 12) / 6;
        }
        if (local_1Ck->f02 < 8) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = local_1Ck->f02 * 512;
        } else if (local_1Ck->f02 >= 72) {
            D_00BEE214 &= 0xf8;
            local_4i = 0x1000 - (local_1Ck->f02 - 72) * 512;
        } else {
            D_00BEE214 |= 7;
            local_4i = 0x1000;
        }
        if (local_1Ck->f02 >= 38 && !(local_1Ck->f02 % 4)) {
            local_Ch = D_00BF7518[local_1Ck->f1A];
            if (local_Ch != 255) {
                local_8g = func_005BFA10(10);
                local_8g->f00 = local_Ch;
                local_8g->f10 = local_1Ck->f1A;
                local_1Ck->f1A++;
                local_18f = (S_004C9074_m18 *)(func_005BEBC0((int)func_004C94A5) * 32 + (int)&D_00BECDC8[0].f00);
                func_005D2D70(local_Ch, D_00BD2828[local_Ch].f2B, (P_00BADF18 *)((int)local_18f + 4));
                local_18f->f10 = D_00BD2828[local_Ch].f12;
            }
        }
        if (local_1Ck->f02 >= 80) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i = 0;
            local_1Ck->f00 = 0xffff;
            func_005BFF63(40, func_005C0035((P_009E5084 *)((int)local_1Ck + 4)), 0);
        }
        D_00BF757C = local_4i;
        local_1Ck->f02++;
    }
}

/* @draft 0x004C94A5 ff7 func_004C94A5 */
void func_004C94A5(void)
{
    S_004C94A5_m1C *local_1Ck;
    S_004C94A5_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_1Ck = (S_004C94A5_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_8g = local_1Ck->f10;
        local_Ch = local_8g * 2;
        local_10c = 0xc80;
        for (local_4i = 0; local_4i < 4; local_4i++) {
            local_18f = (S_004C94A5_m18 *)(func_005BEBC0((int)func_004C95CF) * 32 + (int)&D_00BECDC8[0].f00);
            local_18f->f04 = local_1Ck->f04 + rand() % local_Ch - local_8g;
            local_18f->f06 = local_1Ck->f06 + rand() % local_Ch - local_8g;
            local_18f->f08 = local_1Ck->f08 + rand() % local_Ch - local_8g;
            local_14d = rand() % 0x1000 + 0x800;
            local_18f->f10 = local_10c * local_14d >> 12;
        }
        if (local_1Ck->f02 >= 4) {
            local_1Ck->f00 = 0xffff;
        }
        local_1Ck->f02++;
    }
}

/* @draft 0x004C95CF ff7 func_004C95CF */
void func_004C95CF(void)
{
    S_004C95CF_m4 *local_4i;

    local_4i = (S_004C95CF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008230B4 = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f10, -(local_4i->f10 >> 4));
    D_008230A8 = func_00688985(6, D_00B28828);
    D_008230AC = func_00688945(6, D_00B28828);
    D_00B28820 = func_005D1F6B((S_005D1F6B_8 *)&D_008230A8, D_00BD27D8 + 112, 12, D_00B28820);
    if (local_4i->f02 >= 3) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* @draft 0x004C969E ff7 func_004C969E */
void func_004C969E(void)
{
    int local_50j[4];
    int local_40h[2];
    int local_38h[2];
    S_004C969E_m30 *local_30f;
    int local_2Cj;
    int local_28;
    int unused_24o[2];
    s16 local_1Cf[2];
    s16 local_18p;
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_30f = (S_004C969E_m30 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Cf[0] = 0;
    local_1Cf[1] = 0;
    local_18p = local_30f->f0C;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cf, (S_00663133_8 *)(int)local_50j);
    *(int *)((char *)local_40h + 2) = local_30f->f04;
    *(int *)((char *)local_40h + 6) = local_30f->f06;
    *(int *)((char *)local_38h + 2) = 512;
    func_00661763((S_005D2B8F_C *)(int)local_50j, (P_00A21A58 *)D_00822C98, (S_00661763_10 *)(int)&local_2Cj);
    local_8h = local_30f->f10;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_50j, (P_00A97BB4 *)(int)&local_10n);
    func_00663133((S_00663133_8 *)(int)local_50j);
    func_006631C7((S_00660E0B_8 *)(int)local_50j);
    func_00666D40();
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(4, D_00B28828);
    local_14a->f04 = 128;
    local_14a->f08 = 0;
    local_14a->f0A = 0;
    local_14a->f0C = 0;
    local_14a->f0E = 0;
    D_00B28820 = func_005D1B14(local_14a, D_00BD27D8 + 0x4068, 0, D_00B28820);
    if (local_30f->f02 >= 20) {
        local_30f->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_30f->f04 += local_30f->f12 * local_2Cj >> 12;
        local_30f->f06 += local_30f->f12 * local_28 >> 12;
        local_30f->f12 += local_30f->f12 >> 4;
        local_30f->f02++;
    }
}

/* @draft 0x004C9857 ff7 func_004C9857 */
void func_004C9857(void)
{
    S_004C9857_m10 *local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (S_004C9857_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_10i->f02 < 8) {
        local_8e = local_10i->f02 * 16;
    } else if (local_10i->f02 >= 57) {
        local_8e = 128 - (local_10i->f02 - 57) * 16;
    } else {
        local_8e = 128;
    }
    local_Cd = local_8e << 16 | local_8e * 256 | local_8e;
    for (local_4i = 0; local_4i < 30; local_4i++) {
        if (D_00B00550[local_4i].f00) {
            func_004C9A22((S_004C9A22_8 *)(local_4i * 24 + (int)&D_00B00550[0].f04), D_00B00550[local_4i].f02, local_Cd);
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_10i->f02 >= 65) {
            local_10i->f00 = 0xffff;
        }
        if (!local_10i->f02) {
            for (local_4i = 0; local_4i < 24; local_4i++) {
                for (local_Cd = 0; local_Cd < 30 && D_00B00550[local_Cd].f00; local_Cd++) {
                }
                if (local_Cd >= 30) {
                    break;
                }
                D_00B00550[local_Cd].f00 = 1;
                D_00AFDDE8 = (u8)(D_00AFDDE8 + 1);
                D_00B00550[local_Cd].f02 = D_00AFDDE8;
                D_00B00550[local_Cd].f04 = rand() % 600;
                D_00B00550[local_Cd].f06 = rand() % 300;
            }
        }
        local_10i->f02++;
    }
}

/* @draft 0x004C9A22 ff7 func_004C9A22 */
void func_004C9A22(S_004C9A22_8 *arg0, int arg1, int arg2)
{
    S_004C9A22_m4 *local_4i;

    local_4i = (S_004C9A22_m4 *)func_00666D07();
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(0, D_00B28828));
    local_4i->f18 = arg0->f00;
    local_4i->f08 = local_4i->f18;
    local_4i->f12 = arg0->f02;
    local_4i->f0A = local_4i->f12;
    local_4i->f20 = local_4i->f08 + 32;
    local_4i->f10 = local_4i->f20;
    local_4i->f22 = local_4i->f0A + 32;
    local_4i->f1A = local_4i->f22;
    if (arg1) {
        local_4i->f0C = 0x78c80000;
        local_4i->f14 = 0x2d001f;
        local_4i->f1C = 0x1f00;
        local_4i->f24 = 31;
    } else {
        local_4i->f0C = 0x78c80020;
        local_4i->f14 = 0x2d003f;
        local_4i->f1C = 0x1f20;
        local_4i->f24 = 63;
    }
    local_4i->f04 = arg2 | 0x2c000000;
    *(u8 *)((char *)local_4i + 7) |= 2;
    local_4i->f00 = local_4i->f00 & 0xffffff | 0x9000000;
    func_006669F7(0.2f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)local_4i);
    D_00B28820 = (S_0044246C_m50 *)local_4i;
}

/* @draft 0x004C9B72 ff7 func_004C9B72 */
void func_004C9B72(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004C9B72_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004C9B72_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = 0;
    local_18b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
    *(int *)((char *)local_30 + 2) = local_20g->f04;
    *(int *)((char *)local_30 + 6) = local_20g->f06;
    *(int *)((char *)local_28f + 2) = local_20g->f08;
    local_8h = local_20g->f10;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
    func_00663133((S_00663133_8 *)(int)local_40k);
    func_006631C7((S_00660E0B_8 *)(int)local_40k);
    func_00666D40();
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f00 = func_00688905(5, D_00B28828);
    local_14p->f04 = 136;
    local_14p->f08 = 0;
    local_14p->f0A = 0;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    if (local_20g->f02 >= 4) {
        local_14p->f0A = (local_20g->f02 - 4) * 512;
    }
    func_00662E1F(0, 0, 0);
    D_00B28820 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00B28820);
    if (local_20g->f02 >= 12) {
        local_20g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_20g->f10 += local_20g->f12;
        local_20g->f02++;
    }
}

/* @draft 0x004C9D12 ff7 func_004C9D12 */
void func_004C9D12(void)
{
    S_004C9D12_m24 *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    P_00A21A58 *local_Ci;
    int local_8h;
    S_00663133_8 *local_4i;

    local_24k = (S_004C9D12_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ci = func_00660AC0(0);
    D_008230B8 = func_00688985(3, D_00B28828);
    D_008230BC = func_00688945(3, D_00B28828);
    for (local_8h = 0; local_8h < 180; local_8h++) {
        if (D_00AFDDF0[local_8h].f00) {
            D_008230C2 = 128 - D_00AFDDF0[local_8h].f02 * 4;
            D_008230C1 = D_008230C2;
            D_008230C0 = D_008230C1;
            local_4i = func_005D2AB4((P_009E5084 *)(local_8h * 24 + (int)&D_00AFDDF0[0].f04), D_00AFDDF0[local_8h].f16, -(D_00AFDDF0[local_8h].f16 >> 3));
            local_Ci->f08 = local_4i->f1A >> 4;
            D_00B28820 = func_005D1F6B((S_005D1F6B_8 *)&D_008230B8, D_00BD27D8 + 112, 12, D_00B28820);
            func_004CA213((S_004CA213_8 *)local_Ci, local_8h * 24 + (int)&D_00AFDDF0[0].f04, D_00AFDDF0[local_8h].f14, D_008230C0);
            if (!D_00DB2454) {
                D_00AFDDF0[local_8h].f04 += D_00AFDDF0[local_8h].f0C;
                D_00AFDDF0[local_8h].f06 += D_00AFDDF0[local_8h].f0E;
                D_00AFDDF0[local_8h].f08 += D_00AFDDF0[local_8h].f10;
                D_00AFDDF0[local_8h].f0E += D_00AFDDF0[local_8h].f12;
                if (D_00AFDDF0[local_8h].f0E < 0) {
                    D_00AFDDF0[local_8h].f0E = 0;
                } else {
                    D_00AFDDF0[local_8h].f12--;
                }
                if (D_00AFDDF0[local_8h].f06 > 0 || D_00AFDDF0[local_8h].f02 >= 31) {
                    D_00AFDDF0[local_8h].f00 = 0;
                }
                D_00AFDDF0[local_8h].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 >= 55) {
            local_24k->f00 = 0xffff;
        }
        if (local_24k->f02 < 25) {
            local_10 = 8 - (local_24k->f02 >> 1);
            if (local_10 < 4) {
                local_10 = 4;
            }
            local_18e = 0xf33;
            for (local_8h = 0; local_8h < local_10; local_8h++) {
                for (local_14b = 0; local_14b < 180 && D_00AFDDF0[local_14b].f00; local_14b++) {
                }
                if (local_14b >= 180) {
                    break;
                }
                D_00AFDDF0[local_14b].f00 = 1;
                D_00AFDDF0[local_14b].f02 = 0;
                local_1Cj = rand() % 0x1000;
                local_20i = rand() % 180 + 80;
                D_00AFDDF0[local_14b].f04 = local_24k->f04 + (func_00661FBD(local_1Cj) * local_20i >> 12);
                D_00AFDDF0[local_14b].f06 = local_24k->f06;
                D_00AFDDF0[local_14b].f08 = local_24k->f08 + (func_00661FF8(local_1Cj) * local_20i >> 12);
                local_20i = rand() % 80 + 50;
                D_00AFDDF0[local_14b].f0C = func_00661FBD(local_1Cj) * local_20i >> 12;
                D_00AFDDF0[local_14b].f0E = rand() % 110 + 220;
                D_00AFDDF0[local_14b].f10 = func_00661FF8(local_1Cj) * local_20i >> 12;
                D_00AFDDF0[local_14b].f12 = -(rand() % 4 + 4);
                D_00AFDDF0[local_14b].f14 = rand() % 5 + 3;
                local_1Cj = rand() % 0x1000 + 0xa00 - local_24k->f02 * 20;
                D_00AFDDF0[local_14b].f16 = local_18e * local_1Cj >> 12;
            }
        }
        local_24k->f02++;
    }
}

/* @draft 0x004CA213 ff7 func_004CA213 */
void func_004CA213(S_004CA213_8 *arg0, int arg1, int arg2, u8 arg3)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    S_0044246C_m50 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00666D40();
    *(Block8 *)((char *)arg0 + 208) = *(Block8 *)arg1;
    *(Block8 *)((char *)arg0 + 16) = *(Block8 *)((char *)arg0 + 208);
    local_14d = 1;
    for (local_18f = 0; local_18f < arg2; local_18f++) {
        D_00AFDDE8 = (u8)(D_00AFDDE8 + 1);
        local_1Ck = D_00822CA8[D_00AFDDE8] % 200 - 100;
        arg0->fD8 = local_1Ck > 0 ? local_1Ck + 70 : local_1Ck - 70;
        D_00AFDDE8 = (u8)(D_00AFDDE8 + 1);
        local_1Ck = D_00822CA8[D_00AFDDE8] % 200 - 100;
        arg0->fDA = local_1Ck > 0 ? local_1Ck + 70 : local_1Ck - 70;
        D_00AFDDE8 = (u8)(D_00AFDDE8 + 1);
        local_1Ck = D_00822CA8[D_00AFDDE8] % 200 - 100;
        arg0->fDC = local_1Ck > 0 ? local_1Ck + 70 : local_1Ck - 70;
        func_00662D3E((P_009E5084 *)((int)arg0 + local_14d * 8 + 8), (S_004A9F41_10 *)((int)arg0 + local_14d * 4 + 220), (P_00A21A58 *)(int)&local_8g, (int *)(int)&local_Ch);
        *(s16 *)((char *)arg0 + local_14d * 8 + 16) = arg0->fD0 + arg0->fD8;
        *(s16 *)((char *)arg0 + local_14d * 8 + 18) = arg0->fD2 + arg0->fDA;
        *(s16 *)((char *)arg0 + local_14d * 8 + 20) = arg0->fD4 + arg0->fDC;
        local_14d++;
        func_00662D3E((P_009E5084 *)((int)arg0 + local_14d * 8 + 8), (S_004A9F41_10 *)((int)arg0 + local_14d * 4 + 220), (P_00A21A58 *)(int)&local_8g, (int *)(int)&local_Ch);
        *(s16 *)((char *)arg0 + local_14d * 8 + 16) = arg0->fD0 - arg0->fD8;
        *(s16 *)((char *)arg0 + local_14d * 8 + 18) = arg0->fD2 - arg0->fDA;
        *(s16 *)((char *)arg0 + local_14d * 8 + 20) = arg0->fD4 - arg0->fDC;
        local_14d++;
    }
    func_00662D3E((P_009E5084 *)((int)arg0 + local_14d * 8 + 8), (S_004A9F41_10 *)((int)arg0 + local_14d * 4 + 220), (P_00A21A58 *)(int)&local_8g, (int *)(int)&local_Ch);
    local_10c = (S_0044246C_m50 *)func_00666D07();
    local_4i = arg3 << 16 | arg3 * 256 | arg3 | 0x52000000;
    for (local_14d = 1; local_14d <= arg2 * 2; local_14d++) {
        local_10c->f08 = arg0->fE0;
        local_10c->f10 = *(int *)((char *)arg0 + local_14d * 4 + 224);
        local_10c->f04 = local_4i;
        local_10c->f0C = 0;
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x4000000;
        func_006669F7(func_00660AE7(), func_00660AF4());
        func_00669EEE((S_00669EEE_m64 *)local_10c);
    }
    D_00B28820 = local_10c;
}

/* @draft 0x004CA5BA ff7 func_004CA5BA */
void func_004CA5BA(void)
{
    S_004CA5BA_m20 *local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    P_00A21A58 *local_8g;
    int local_4i;

    local_20k = (S_004CA5BA_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = func_00660AC0(0);
    local_8g->fD0 = 0;
    local_8g->fD2 = 0;
    local_8g->fD4 = 0;
    D_008230D8 = func_00688985(1, D_00B28828);
    D_008230DC = func_00688945(1, D_00B28828);
    for (local_4i = 0; local_4i < 120; local_4i++) {
        if (D_00AFEED0[local_4i].f00) {
            if (D_00AFEED0[local_4i].f02 >= 16) {
                D_008230E2 = 128 - (D_00AFEED0[local_4i].f02 * 8 + (-128));
                D_008230E1 = D_008230E2;
                D_008230E0 = D_008230E1;
            } else {
                D_008230E2 = 128;
                D_008230E1 = D_008230E2;
                D_008230E0 = D_008230E1;
            }
            local_8g->fD4 = D_00AFEED0[local_4i].f0A;
            func_0066239E((P_00B3F1F0 *)((int)local_8g + 208), (S_00663133_8 *)((int)local_8g + 352));
            local_8g->f186 = D_00AFEED0[local_4i].f16;
            local_8g->f182 = local_8g->f186;
            local_8g->f17E = local_8g->f182;
            func_00662E50((S_005D2B8F_C *)((int)local_8g + 352), (P_00A97BB4 *)((int)local_8g + 382));
            func_005D2A15((P_009E5084 *)(local_4i * 24 + (int)&D_00AFEED0[0].f04), -(D_00AFEED0[local_4i].f16 >> 3), (S_005D2B8F_C *)((int)local_8g + 352));
            func_00663133((S_00663133_8 *)((int)local_8g + 352));
            func_006631C7((S_00660E0B_8 *)((int)local_8g + 352));
            D_00B28820 = func_005D1F6B((S_005D1F6B_8 *)&D_008230D8, D_00BD27D8 + 112, 12, D_00B28820);
            if (!D_00DB2454) {
                D_00AFEED0[local_4i].f04 += D_00AFEED0[local_4i].f0C;
                D_00AFEED0[local_4i].f06 += D_00AFEED0[local_4i].f0E;
                D_00AFEED0[local_4i].f08 += D_00AFEED0[local_4i].f10;
                D_00AFEED0[local_4i].f0E += D_00AFEED0[local_4i].f12;
                D_00AFEED0[local_4i].f0A += D_00AFEED0[local_4i].f14;
                if (D_00AFEED0[local_4i].f0E < 0) {
                    D_00AFEED0[local_4i].f0E = 0;
                } else {
                    D_00AFEED0[local_4i].f12--;
                }
                if (D_00AFEED0[local_4i].f06 > 0 || D_00AFEED0[local_4i].f02 >= 31) {
                    D_00AFEED0[local_4i].f00 = 0;
                }
                D_00AFEED0[local_4i].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_20k->f02 >= 55) {
            local_20k->f00 = 0xffff;
        }
        if (local_20k->f02 < 25) {
            local_Ch = 6 - (local_20k->f02 >> 1);
            if (local_Ch < 3) {
                local_Ch = 3;
            }
            local_14e = 0x10e0;
            for (local_4i = 0; local_4i < local_Ch; local_4i++) {
                for (local_10c = 0; local_10c < 120 && D_00AFEED0[local_10c].f00; local_10c++) {
                }
                if (local_10c >= 120) {
                    break;
                }
                D_00AFEED0[local_10c].f00 = 1;
                D_00AFEED0[local_10c].f02 = 0;
                local_18g = rand() % 0x1000;
                local_1Cl = rand() % 180 + 80;
                D_00AFEED0[local_10c].f04 = local_20k->f04 + (func_00661FBD(local_18g) * local_1Cl >> 12);
                D_00AFEED0[local_10c].f06 = local_20k->f06 + local_1Cl;
                D_00AFEED0[local_10c].f08 = local_20k->f08 + (func_00661FF8(local_18g) * local_1Cl >> 12);
                D_00AFDDE8 = (u8)(D_00AFDDE8 + 1);
                D_00AFEED0[local_10c].f0A = D_00AFDDE8;
                local_1Cl = rand() % 85 + 50;
                D_00AFEED0[local_10c].f0C = func_00661FBD(local_18g) * local_1Cl >> 12;
                D_00AFEED0[local_10c].f0E = rand() % 130 + 200;
                D_00AFEED0[local_10c].f10 = func_00661FF8(local_18g) * local_1Cl >> 12;
                D_00AFEED0[local_10c].f12 = -(rand() % 4 + 4);
                D_00AFEED0[local_10c].f14 = rand() % 220 + 150;
                if (D_00AFEED0[local_10c].f0A & 1) {
                    D_00AFEED0[local_10c].f14 = -D_00AFEED0[local_10c].f14;
                }
                local_18g = rand() % 0x1400 + 0x800 - local_20k->f02 * 4;
                D_00AFEED0[local_10c].f16 = local_14e * local_18g >> 12;
            }
        }
        local_20k->f02++;
    }
}

/* @draft 0x004CABF5 ff7 func_004CABF5 */
void func_004CABF5(void)
{
    S_004CABF5_m20 *local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    P_00A21A58 *local_8g;
    int local_4i;

    local_20k = (S_004CABF5_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = func_00660AC0(0);
    D_008230F8 = func_00688985(2, D_00B28828);
    D_008230FC = func_00688945(2, D_00B28828);
    for (local_4i = 0; local_4i < 120; local_4i++) {
        if (D_00AFFA10[local_4i].f00) {
            D_00823102 = 128 - D_00AFFA10[local_4i].f02 * 4;
            D_00823101 = D_00823102;
            D_00823100 = D_00823101;
            func_005D2AB4((P_009E5084 *)(local_4i * 24 + (int)&D_00AFFA10[0].f04), D_00AFFA10[local_4i].f16, -(D_00AFFA10[local_4i].f16 >> 3));
            D_00B28820 = func_005D1F6B((S_005D1F6B_8 *)&D_008230F8, D_00BD27D8 + 112, 12, D_00B28820);
            if (!D_00DB2454) {
                D_00AFFA10[local_4i].f04 += D_00AFFA10[local_4i].f0C;
                D_00AFFA10[local_4i].f06 += D_00AFFA10[local_4i].f0E;
                D_00AFFA10[local_4i].f08 += D_00AFFA10[local_4i].f10;
                D_00AFFA10[local_4i].f0E += D_00AFFA10[local_4i].f12;
                if (D_00AFFA10[local_4i].f0E < 0) {
                    D_00AFFA10[local_4i].f0E = 0;
                } else {
                    D_00AFFA10[local_4i].f12--;
                }
                if (D_00AFFA10[local_4i].f06 > 0 || D_00AFFA10[local_4i].f02 >= 31) {
                    D_00AFFA10[local_4i].f00 = 0;
                }
                D_00AFFA10[local_4i].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_20k->f02 >= 55) {
            local_20k->f00 = 0xffff;
        }
        if (local_20k->f02 < 25) {
            local_Ch = 6 - (local_20k->f02 >> 1);
            if (local_Ch < 3) {
                local_Ch = 3;
            }
            local_14e = 0x1400;
            for (local_4i = 0; local_4i < local_Ch; local_4i++) {
                for (local_10c = 0; local_10c < 120 && D_00AFFA10[local_10c].f00; local_10c++) {
                }
                if (local_10c >= 120) {
                    break;
                }
                D_00AFFA10[local_10c].f00 = 1;
                D_00AFFA10[local_10c].f02 = 0;
                local_18g = rand() % 0x1000;
                local_1Cl = rand() % 180 + 80;
                D_00AFFA10[local_10c].f04 = local_20k->f04 + (func_00661FBD(local_18g) * local_1Cl >> 12);
                D_00AFFA10[local_10c].f06 = local_20k->f06 + local_1Cl;
                D_00AFFA10[local_10c].f08 = local_20k->f08 + (func_00661FF8(local_18g) * local_1Cl >> 12);
                local_1Cl = rand() % 90 + 50;
                D_00AFFA10[local_10c].f0C = func_00661FBD(local_18g) * local_1Cl >> 12;
                D_00AFFA10[local_10c].f0E = rand() % 130 + 200;
                D_00AFFA10[local_10c].f10 = func_00661FF8(local_18g) * local_1Cl >> 12;
                D_00AFFA10[local_10c].f12 = -(rand() % 4 + 4);
                local_18g = rand() % 0x1000 + 0x800;
                D_00AFFA10[local_10c].f16 = local_14e * local_18g >> 12;
            }
        }
        local_20k->f02++;
    }
}
