#include "game.h"

/* @draft 0x00463DC0 ff7 func_00463DC0 */
void func_00463DC0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A330A0) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_007E3158;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT2/SPARK", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A330A0, local_18e);
    }
}

/* @draft 0x00463E50 ff7 func_00463E50 */
int func_00463E50(int arg0, int arg1)
{
    func_00463E67(arg0, arg1);
    return 0;
}

/* @draft 0x00463E67 ff7 func_00463E67 */
void func_00463E67(int arg0, int arg1)
{
    int unused_8l[2];

    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_00463DC0();
    func_005BEBC0((int)func_00463EB2);
    D_00A33048 = arg0;
    D_00A3304C = arg1;
}

/* @draft 0x00463EB2 ff7 func_00463EB2 */
void func_00463EB2(void)
{
    S_00463EB2_m8 *local_8a;
    int local_4i;

    local_8a = (S_00463EB2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    func_005D2D70(D_00A3304C, D_00BD2828[D_00A3304C].f2B, (P_00BADF18 *)&D_00A33040);
    D_00A33046 = D_00BD2828[D_00A3304C].f12;
    local_8a = (S_00463EB2_m8 *)(func_005BEBC0((int)func_00463FDE) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00A33048, (S_005BFE39_C *)((int)local_8a + 4));
    local_8a->f06 = 0xfca0;
    local_8a->f18 = 0xd80;
    local_8a->f1A = 0x5a0;
    local_8a->f1C = 0;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        if (D_00A33048 & 1 << local_4i) {
            *(Block8 *)((char *)D_00A33050 + local_4i * 8) = *(Block8 *)((char *)D_00BD2828 + local_4i * 6892 + 358);
            D_00A32FF0[local_4i].f00 = rand();
            D_00A32FF0[local_4i].f06 = 0;
        }
    }
}

/* @draft 0x00463FDE ff7 func_00463FDE */
void func_00463FDE(void)
{
    int local_68i[8];
    S_00463FDE_m48 *local_48j;
    S_00463FDE_m44 *local_44g;
    S_00463FDE_m40 *local_40i;
    int local_3Ci;
    int local_38f;
    int local_34;
    int local_30e;
    int local_2Ce;
    int local_28c;
    int unused_24l;
    int local_20a;
    int local_1Ca;
    int local_18o;
    int local_14[4];
    s16 local_4i;

    if (D_00DB2454) {
        return;
    }
    local_48j = (S_00463FDE_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_48j->f02 < 16) {
        if (local_48j->f02 % 3 == 1) {
            func_00465342((int)local_48j, 1);
        }
    } else if (local_48j->f02 < 25) {
        if (local_48j->f02 & 1) {
            func_00465342((int)local_48j, 1);
        }
    } else if (local_48j->f02 < 38) {
        func_00465342((int)local_48j, 1);
    } else if (local_48j->f02 < 63) {
        func_00465342((int)local_48j, 2);
    } else if (local_48j->f02 < 65) {
        func_00465342((int)local_48j, 1);
    } else if (local_48j->f02 < 80) {
        if (local_48j->f02 & 1) {
            func_00465342((int)local_48j, 1);
        }
    } else if (local_48j->f02 % 3 == 1) {
        func_00465342((int)local_48j, 1);
    }
    if (local_48j->f02 == 6) {
        func_005BFF63(40, func_005C0035((P_009E5084 *)&D_00A33040), 387);
    } else if (local_48j->f02 == 38) {
        func_005BFF63(41, 64, 374);
    } else if (local_48j->f02 == 65) {
        func_005BFF63(40, func_005C0035((P_009E5084 *)&D_00A33040), 0);
    }
    if (local_48j->f02 >= 37 && local_48j->f02 <= 56) {
        local_18o = (local_48j->f02 + 1) % 4;
        if (!local_18o) {
            local_44g = (S_00463FDE_m44 *)(func_005BEBC0((int)func_004649DA) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_44g + 4) = *(Block8 *)&D_00A33040;
            local_44g->f18 = 0;
            local_44g->f1A = (D_00A33046 << 12) / 900;
        }
    }
    if (local_48j->f02 >= 40 && local_48j->f02 <= 55) {
        local_1Ca = local_48j->f18;
        local_20a = local_1Ca * 2;
        local_34 = local_48j->f1A;
        local_44g = (S_00463FDE_m44 *)(func_005BEBC0((int)func_00464E7D) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_44g + 4) = *(Block8 *)((char *)local_48j + 4);
        local_44g->f04 += rand() % local_20a - local_1Ca;
        local_44g->f06 += rand() % (local_34 * 2) - local_34;
        local_1Ca = local_1Ca / 3 * 2;
        local_20a = local_1Ca * 2;
        local_44g->f08 += rand() % local_20a - local_1Ca;
        local_1Ca = 0x1800;
        local_20a = rand() % 0x1200 + 0xe00;
        local_44g->f18 = local_1Ca * local_20a >> 12;
    }
    if (local_48j->f02 >= 40 && local_48j->f02 <= 55) {
        local_1Ca = local_48j->f18;
        local_20a = local_1Ca * 2;
        local_34 = local_48j->f1A;
        local_40i = (S_00463FDE_m40 *)(func_005BEBC0((int)func_00464B1D) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_40i + 4) = *(Block8 *)((char *)local_48j + 4);
        local_40i->f04 += rand() % local_20a - local_1Ca;
        local_40i->f06 += rand() % (local_34 * 2) - local_34;
        local_1Ca = local_1Ca / 3 * 2;
        local_20a = local_1Ca * 2;
        local_40i->f08 += rand() % local_20a - local_1Ca;
        local_40i->f0A = rand() % 32 + 16;
        local_30e = local_40i->f04 - D_00A33040;
        local_2Ce = local_40i->f06 - D_00A33042;
        local_28c = local_40i->f08 - D_00A33044;
        local_18o = func_00663370((P_00A21A58 *)(int)&local_30e, (P_00A21A58 *)(int)&local_30e);
        local_1Ca = func_006631F6(local_18o) / 3;
        local_40i->f04 += local_1Ca * local_30e >> 12;
        local_40i->f06 += local_1Ca * local_2Ce >> 12;
        local_40i->f08 += local_1Ca * local_28c >> 12;
        local_40i->f18 = 8;
        local_40i->f1A = rand() % 420 * 2 + 480;
        local_30e = -local_40i->f06 - local_40i->f08;
        local_2Ce = local_40i->f04 - local_40i->f08;
        local_28c = local_40i->f04 + local_40i->f06;
        func_00663370((P_00A21A58 *)(int)&local_30e, (P_00A21A58 *)(int)&local_30e);
        local_1Ca = rand() % 0x1000;
        func_005D3261(local_1Ca, (S_005D3261_C *)(int)local_68i, (S_005D3261_10 *)(int)local_14);
        func_00661763((S_005D2B8F_C *)(int)local_68i, (P_00A21A58 *)(int)&local_30e, (S_00661763_10 *)(int)&local_30e);
        local_40i->f0C = local_30e;
        local_40i->f0E = local_2Ce;
        local_40i->f10 = local_28c;
        local_40i->f1C = rand() % 8 + 10;
        local_40i->f1A = local_40i->f1A / local_40i->f1C;
    }
    if (local_48j->f02 >= 42 && local_48j->f02 <= 60) {
        local_1Ca = local_48j->f18;
        local_20a = local_1Ca * 2;
        local_34 = local_48j->f1A;
        local_38f = 0x1ccc;
        for (local_18o = 0; local_18o < 2; local_18o++) {
            local_44g = (S_00463FDE_m44 *)(func_005BEBC0((int)func_004648D0) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_44g + 4) = *(Block8 *)((char *)local_48j + 4);
            local_44g->f04 += rand() % local_20a - local_1Ca;
            local_44g->f06 += rand() % (local_34 * 2) - local_34;
            local_44g->f08 += rand() % local_20a - local_1Ca;
            local_3Ci = rand() % 0x1000 + 512;
            local_44g->f18 = local_38f * local_3Ci >> 12;
            local_44g->f1C = 0;
        }
        local_1Ca = 32;
        for (local_18o = 0; local_18o < 10; local_18o++) {
            if (D_00A33048 & 1 << local_18o) {
                if (D_00A32FF0[local_18o].f06 & 1) {
                    local_20a = local_1Ca;
                } else {
                    local_20a = -local_1Ca;
                }
                if (D_00A32FF0[local_18o].f00 & 1) {
                    local_20a = -local_20a;
                }
                D_00BD2828[local_18o].f166 = D_00A33050[local_18o].f00 + local_20a;
                D_00A32FF0[local_18o].f06++;
            }
        }
    }
    if (local_48j->f02 < 8) {
        D_00BF757A = 0;
        D_00BF7579 = D_00BF757A;
        D_00BF7578 = D_00BF7579;
        local_4i = local_48j->f02 * 320;
    } else if (local_48j->f02 >= 72) {
        local_4i = 0xa00 - (local_48j->f02 - 72) * 320;
    } else {
        local_4i = 0xa00;
    }
    if (local_48j->f02 == 75) {
        for (local_18o = 0; local_18o < 10; local_18o++) {
            if (D_00A33048 & 1 << local_18o) {
                func_005C00C8(local_18o);
            }
        }
    }
    if (local_48j->f02 >= 80) {
        for (local_18o = 0; local_18o < 10; local_18o++) {
            if (D_00A33048 & 1 << local_18o) {
                *(Block8 *)((char *)D_00BD2828 + local_18o * 6892 + 358) = *(Block8 *)((char *)D_00A33050 + local_18o * 8);
            }
        }
        local_4i = 0;
        local_48j->f00 = 0xffff;
    }
    D_00BF757C = local_4i;
    local_48j->f02++;
}

/* @draft 0x004648D0 ff7 func_004648D0 */
void func_004648D0(void)
{
    S_004648D0_mC *local_Cb;
    int local_8;
    S_005D1B14_8 *local_4i;

    local_Cb = (S_004648D0_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = local_Cb->f18 * D_007E3200[local_Cb->f1C] >> 12;
    func_005D2AB4((P_009E5084 *)((int)local_Cb + 4), local_8, -(local_8 >> 4));
    local_4i = (S_005D1B14_8 *)D_00A32FE0;
    local_4i->f00 = func_00688905(5, D_00A330A0);
    local_4i->f04 = 136;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_Cb->f02 >= 4) {
        local_Cb->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_Cb->f1C++;
        local_Cb->f02++;
    }
}

/* @draft 0x004649DA ff7 func_004649DA */
void func_004649DA(void)
{
    S_004649DA_m8 *local_8a;
    S_005D1B14_8 *local_4i;

    local_8a = (S_004649DA_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_8a + 4), local_8a->f18, -(local_8a->f18 >> 2));
    local_4i = (S_005D1B14_8 *)D_00A32FE0;
    local_4i->f00 = func_00688905(4, D_00A330A0);
    local_4i->f04 = 136;
    local_4i->f08 = 0;
    local_4i->f0A = 0;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_8a->f02 >= 4) {
        local_4i->f0A = (local_8a->f02 - 4) * 0x400;
    }
    func_00662E1F(0, 0, 0);
    D_00C10118 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_8a->f02 >= 8) {
        local_8a->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_8a->f18 += local_8a->f1A;
        local_8a->f1A -= local_8a->f1A / 3;
        local_8a->f02++;
    }
}

/* @draft 0x00464B1D ff7 func_00464B1D */
void func_00464B1D(void)
{
    int local_70i;
    int local_6C[8];
    u8 local_4Cj;
    S_00464B1D_m48 *local_48h;
    s16 local_44h[2];
    s16 local_40f;
    int local_3C;
    int local_38c;
    int local_34e;
    int unused_30o[2];
    u8 local_28b;
    int local_24c;
    int local_20p;
    S_00464B1D_m1C *local_1Cd;
    s16 local_18a;
    int local_14n;
    u8 local_10o;
    s16 local_Ck;
    int local_8i;
    u8 local_4i;

    local_48h = (S_00464B1D_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *(Block8 *)local_44h = *(Block8 *)((char *)local_48h + 4);
    local_20p = local_48h->f18;
    local_44h[0] += local_20p * local_48h->f0C >> 12;
    local_44h[1] += local_20p * local_48h->f0E >> 12;
    local_40f += local_20p * local_48h->f10 >> 12;
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    local_1Cd = (S_00464B1D_m1C *)D_00C10118;
    local_14n = func_00667651((P_00A9D7E0 *)&D_00A33040, (P_00A488B4 *)(int)local_44h, (P_00A488B4 *)((int)local_48h + 4), (int)&local_8i, (int *)(int)&local_70i);
    if (local_14n > 0) {
        local_1Cd->f04 = (int)D_00A0A0A0;
        *(int *)((char *)local_1Cd + 12) = 0x40404;
        *(int *)((char *)local_1Cd + 20) = 0x40404;
        local_1Cd->f00 = local_1Cd->f00 & 0xffffff | 0x6000000;
        *(u8 *)((char *)local_1Cd + 7) = 50;
        local_Ck = local_1Cd->f10;
        local_18a = local_1Cd->f12;
        local_4i = local_1Cd->f0C;
        local_10o = local_1Cd->f0D;
        local_4Cj = local_1Cd->f0E;
        local_28b = local_1Cd->f0F;
        local_1Cd->f10 = local_1Cd->f18;
        local_1Cd->f12 = local_1Cd->f1A;
        local_1Cd->f0C = local_1Cd->f14;
        local_1Cd->f0D = local_1Cd->f15;
        local_1Cd->f0E = local_1Cd->f16;
        local_1Cd->f0F = local_1Cd->f17;
        local_1Cd->f18 = local_Ck;
        local_1Cd->f1A = local_18a;
        local_1Cd->f14 = local_4i;
        local_1Cd->f15 = local_10o;
        local_1Cd->f16 = local_4Cj;
        local_1Cd->f17 = local_28b;
        func_00669EEE((S_00669EEE_m64 *)local_1Cd);
        local_1Cd++;
    }
    D_00C10118 = (S_0044246C_m50 *)local_1Cd;
    if (local_48h->f02 >= local_48h->f1C) {
        local_48h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_48h->f02 < local_48h->f1C >> 1) {
            local_48h->f18 += local_48h->f1A;
        } else {
            local_48h->f18 -= local_48h->f1A;
        }
        local_3C = local_48h->f04 - D_00A33040;
        local_38c = local_48h->f06 - D_00A33042;
        local_34e = local_48h->f08 - D_00A33044;
        func_00663370((P_00A21A58 *)(int)&local_3C, (P_00A21A58 *)(int)&local_3C);
        local_20p = local_48h->f0A;
        local_48h->f04 += local_20p * local_48h->f0C >> 12;
        local_48h->f06 += local_20p * local_48h->f0E >> 12;
        local_48h->f08 += local_20p * local_48h->f10 >> 12;
        local_24c = rand() % 50 + 24;
        func_005D3261(local_24c, (S_005D3261_C *)(int)local_6C, (S_005D3261_10 *)(int)&local_3C);
        func_006617FF((S_005D2B8F_C *)(int)local_6C, (P_009E5084 *)((int)local_48h + 12), (P_00BADF18 *)((int)local_48h + 12));
        local_48h->f02++;
    }
}

/* @draft 0x00464E7D ff7 func_00464E7D */
void func_00464E7D(void)
{
    int local_B4b[4];
    int local_A4b[2];
    int local_9Cl[2];
    S_00464E7D_m94 *local_94i;
    s16 local_90f[2];
    s16 local_8Ci;
    int unused_88m;
    int local_84g;
    int local_80e;
    int local_7Ch;
    int unused_78k;
    int local_74f;
    int local_70c;
    int local_6Cf;
    s16 local_68d[2];
    s16 local_64d;
    int local_60a[8];
    int local_40b;
    int local_3Cf;
    int local_38b;
    int unused_34k;
    int local_30p;
    int local_2Cd;
    int local_28a;
    int unused_24j;
    int local_20n;
    int local_1C;
    int local_18o;
    int unused_14h;
    int local_10l;
    int local_Cl;
    int local_8i;
    int unused_4m;

    D_007E3218 = func_00688985(0, D_00A330A0);
    D_007E321C = func_00688945(0, D_00A330A0);
    D_007E3228 = func_00688985(1, D_00A330A0);
    D_007E322C = func_00688945(1, D_00A330A0);
    local_94i = (S_00464E7D_m94 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_84g = local_94i->f04 - D_00A33040;
    local_80e = 0;
    local_7Ch = local_94i->f08 - D_00A33044;
    local_6Cf = func_00663370((P_00A21A58 *)(int)&local_84g, (P_00A21A58 *)(int)&local_84g);
    local_70c = func_005D31B0((P_00A97BB4 *)D_007E31D0, (P_00A97BB4 *)(int)&local_84g, (P_00A21A58 *)(int)&local_20n);
    func_005D3261(local_70c, (S_005D3261_C *)(int)local_60a, (S_005D3261_10 *)(int)&local_20n);
    local_20n = local_94i->f04 - D_00A33040;
    local_1C = local_94i->f06 - D_00A33042;
    local_18o = local_94i->f08 - D_00A33044;
    local_74f = func_00663370((P_00A21A58 *)(int)&local_20n, (P_00A21A58 *)(int)&local_20n);
    local_70c = func_005D31B0((P_00A97BB4 *)(int)&local_84g, (P_00A97BB4 *)(int)&local_20n, (P_00A21A58 *)(int)&local_30p);
    func_005D3261(local_70c, (S_005D3261_C *)(int)local_B4b, (S_005D3261_10 *)(int)&local_30p);
    func_00661BF4((S_005D2B8F_C *)(int)local_B4b, (S_00660E0B_8 *)(int)local_60a);
    local_40b = local_94i->f04 - D_00A33040;
    local_3Cf = local_94i->f06 - D_00A33042;
    local_38b = local_94i->f08 - D_00A33044;
    local_30p = D_00BE3808 - D_00A33040;
    local_2Cd = D_00BE380A - D_00A33042;
    local_28a = D_00BE380C - D_00A33044;
    local_70c = local_40b * local_30p + local_3Cf * local_2Cd + local_38b * local_28a >> 12;
    *(int *)local_90f = *(int *)&D_00A33040;
    *(int *)&local_8Ci = *(int *)&D_00A33044;
    local_90f[0] += local_70c * local_20n >> 12;
    local_90f[1] += local_70c * local_1C >> 12;
    local_8Ci += local_70c * local_18o >> 12;
    local_30p = D_00BE3808 - local_90f[0];
    local_2Cd = D_00BE380A - local_90f[1];
    local_28a = D_00BE380C - local_8Ci;
    func_00663370((P_00A21A58 *)(int)&local_30p, (P_00A21A58 *)(int)&local_30p);
    local_70c = func_005D31B0((P_00A97BB4 *)D_007E31E0, (P_00A97BB4 *)(int)&local_30p, (P_00A21A58 *)(int)&local_40b);
    func_0066365F((P_00A97BB4 *)(int)&local_20n, (P_00A97BB4 *)(int)&local_30p, (P_00A21A58 *)(int)&local_40b);
    if (local_3Cf > 0) {
        local_70c = -local_70c;
    }
    local_68d[0] = 0x400;
    local_68d[1] = 0;
    local_64d = local_70c;
    func_00662792((S_00662792_8 *)(int)local_68d, (S_00660E0B_8 *)(int)local_B4b);
    *(int *)((char *)local_A4b + 2) = D_00A33040;
    *(int *)((char *)local_A4b + 6) = D_00A33042;
    *(int *)((char *)local_9Cl + 2) = D_00A33044;
    func_00661BF4((S_005D2B8F_C *)(int)local_60a, (S_00660E0B_8 *)(int)local_B4b);
    local_70c = (func_006631F6(local_6Cf) << 12) / 0x800;
    local_Cl = local_70c + local_70c / 3;
    local_8i = local_94i->f18;
    local_10l = local_8i;
    func_00662E50((S_005D2B8F_C *)(int)local_B4b, (P_00A97BB4 *)(int)&local_10l);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_B4b, (S_00660E0B_8 *)(int)local_B4b);
    func_00663133((S_00663133_8 *)(int)local_B4b);
    func_006631C7((S_00660E0B_8 *)(int)local_B4b);
    if (local_94i->f02 < 4) {
        D_007E3224 = local_94i->f02;
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3218, D_00BD27D8 + 112, 12, D_00C10118);
    } else {
        D_007E3234 = local_94i->f02 - 4;
        D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3228, D_00BD27D8 + 112, 12, D_00C10118);
    }
    if (local_94i->f02 >= 8) {
        local_94i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_94i->f02++;
    }
}

/* @draft 0x00465342 ff7 func_00465342 */
void func_00465342(int arg0, int arg1)
{
    S_00465342_m20 *local_20k;
    int unused_1Cf;
    int local_18g;
    int local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    func_005D2D70(D_00A3304C, D_00BD2828[D_00A3304C].f2B, (P_00BADF18 *)&D_00A33040);
    D_00A33046 = D_00BD2828[D_00A3304C].f12;
    local_10c = D_00A33046;
    local_8g = (local_10c << 12) / 430;
    local_4i = (local_10c << 12) / 350;
    local_14e = local_10c * 2;
    for (local_Ch = 0; local_Ch < arg1; local_Ch++) {
        local_20k = (S_00465342_m20 *)(func_005BEBC0((int)func_004655C5) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_20k + 4) = *(Block8 *)&D_00A33040;
        local_20k->f04 += rand() % local_14e - local_10c;
        local_20k->f06 += rand() % local_14e - local_10c;
        local_20k->f08 += rand() % local_14e - local_10c;
        local_20k->f0C = rand() % 2 * 0x800;
        local_18g = rand() % 0xe00 + 0x500;
        local_20k->f18 = local_8g * local_18g >> 12;
        local_20k->f1A = rand() % 64 + 80;
    }
    local_10c += 144;
    local_14e = local_10c * 2;
    for (local_Ch = 0; local_Ch < arg1 >> 1; local_Ch++) {
        local_20k = (S_00465342_m20 *)(func_005BEBC0((int)func_0046571A) * 32 + (int)&D_00BECDC8[0].f00);
        *(Block8 *)((char *)local_20k + 4) = *(Block8 *)&D_00A33040;
        local_20k->f04 += rand() % local_14e - local_10c;
        local_20k->f06 += rand() % local_14e - local_10c;
        local_20k->f08 += rand() % local_14e - local_10c;
        local_18g = rand() % 0xc00 + 0x500;
        local_20k->f18 = local_4i * local_18g >> 12;
        local_20k->f1A = rand() % 80 + 64;
    }
}

/* @draft 0x004655C5 ff7 func_004655C5 */
void func_004655C5(void)
{
    int local_3Cn[8];
    S_004655C5_m1C *local_1Cl;
    s16 local_18g[2];
    s16 local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    int unused_4m;

    D_007E3238 = func_00688985(2, D_00A330A0);
    D_007E323C = func_00688945(2, D_00A330A0);
    local_1Cl = (S_004655C5_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3244 = local_1Cl->f02;
    D_007E3242 = local_1Cl->f1A;
    D_007E3241 = D_007E3242;
    D_007E3240 = D_007E3241;
    local_18g[0] = 0;
    local_18g[1] = local_1Cl->f0C;
    local_14e = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_18g, (S_00663133_8 *)(int)local_3Cn);
    local_8g = local_1Cl->f18;
    local_Ch = local_8g;
    local_10c = local_Ch;
    func_00662E50((S_005D2B8F_C *)(int)local_3Cn, (P_00A97BB4 *)(int)&local_10c);
    func_005D2A15((P_009E5084 *)((int)local_1Cl + 4), -(local_1Cl->f18 >> 1), (S_005D2B8F_C *)(int)local_3Cn);
    func_00663133((S_00663133_8 *)(int)local_3Cn);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cn);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3238, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_1Cl->f02 >= 3) {
        local_1Cl->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_1Cl->f02++;
    }
}

/* @draft 0x0046571A ff7 func_0046571A */
void func_0046571A(void)
{
    S_0046571A_m4 *local_4i;

    local_4i = (S_0046571A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3248 = func_00688985(3, D_00A330A0);
    D_007E324C = func_00688945(3, D_00A330A0);
    D_007E3254 = local_4i->f02;
    D_007E3252 = local_4i->f1A;
    D_007E3251 = D_007E3252;
    D_007E3250 = D_007E3251;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, -(local_4i->f18 >> 2));
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_007E3248, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 7) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}
