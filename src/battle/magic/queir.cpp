#include "game.h"

/* @draft 0x005852A0 ff7 func_005852A0 */
void func_005852A0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA3414) {
        local_E4o = 11;
        local_4i = (S_00428FFC_mC *)D_008A8900;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/queir", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA3414, local_18e);
    }
}

/* @draft 0x00585330 ff7 func_00585330 */
void func_00585330(int arg0, int arg1)
{
    func_005852A0();
    func_0058534A(arg0, arg1);
}

/* @draft 0x0058534A ff7 func_0058534A */
void func_0058534A(int arg0, int arg1)
{
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BEBC0((int)func_00585382);
    D_00BA3410 = arg0;
}

/* @draft 0x00585382 ff7 func_00585382 */
void func_00585382(void)
{
    S_00585382_m14 *local_14i;
    int local_10d;
    int local_Cf;
    P_00A21A58 *local_8f;
    int local_4i;

    local_4i = 0;
    for (local_Cf = 0; local_4i < 10; local_4i++) {
        if (D_00BA3410 & 1 << local_4i) {
            local_Cf++;
            if (local_Cf == 1) {
                local_10d = local_4i;
            }
        }
    }
    local_14i = (S_00585382_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i->f00 = 0xffff;
    if (local_Cf == 1) {
        local_14i = (S_00585382_m14 *)(func_005BEBC0((int)func_0058779F) * 32 + (int)&D_00BECDC8[0].f00);
        local_14i->f0C = 0;
        func_005D2D70(local_10d, D_00BD2828[local_10d].f2B, (P_00BADF18 *)((int)local_14i + 4));
        local_14i->f06 = 0;
        local_14i->f12 = D_00BD2828[local_10d].f12 + 224;
        if (local_14i->f12 > 0x76c) {
            local_14i->f12 = 0x76c;
        }
        func_005BFF63(32, func_005C00A2(D_00BA3410), 64);
    } else {
        local_14i = (S_00585382_m14 *)(func_005BEBC0((int)func_00585AE3) * 32 + (int)&D_00BECDC8[0].f00);
        local_14i->f0C = 0;
        func_005BFE39(D_00BA3410, (S_005BFE39_C *)((int)local_14i + 4));
        local_14i->f12 = 0x460;
        local_8f = func_00660AC0(0);
        local_8f->f00 = (int)D_008A7EA0;
        func_00585527(local_8f);
        func_005BFF63(32, func_005C00A2(D_00BA3410), 212);
    }
}

/* @draft 0x00585527 ff7 func_00585527 */
void func_00585527(P_00A21A58 *arg0)
{
    int local_8a;
    S_00585811_m4 *local_4i;

    local_8a = arg0->f00 + 4;
    local_4i = (S_00585811_m4 *)(local_8a + *(int *)arg0->f00);
    arg0->f24 = 0;
    local_4i = func_00585581(arg0, local_8a, (int *)local_4i);
    local_4i = func_00585811(arg0, local_8a, (int *)local_4i);
}

/* @draft 0x00585581 ff7 func_00585581 */
S_00585811_m4 *func_00585581(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    S_00585581_m14 *local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    S_00585811_m4 *local_4i;

    local_28k = *arg2 & 0xffff;
    local_1Cg = arg0->f24;
    local_4i = (S_00585811_m4 *)((int)arg2 + 4);
    local_24i = 0x24b90;
    for (local_18e = 0; local_18e < local_28k; local_18e++) {
        local_14c = (S_00585581_m14 *)(arg1 + local_4i->f00);
        local_8h = local_14c->f00;
        local_Ci = local_14c->f02;
        local_10a = local_14c->f04;
        local_14c = (S_00585581_m14 *)(arg1 + local_4i->f02);
        local_8h += local_14c->f00;
        local_Ci += local_14c->f02;
        local_10a += local_14c->f04;
        local_14c = (S_00585581_m14 *)(arg1 + local_4i->f04);
        local_8h += local_14c->f00;
        local_Ci += local_14c->f02;
        local_10a += local_14c->f04;
        local_8h /= 3;
        local_Ci /= 3;
        local_10a /= 3;
        D_00BA2B10[local_1Cg].f00 = local_8h;
        D_00BA2B10[local_1Cg].f02 = local_Ci;
        D_00BA2B10[local_1Cg].f04 = local_10a;
        local_Ci = (local_8h * local_8h + local_10a * local_10a) / local_24i;
        D_00BA2B10[local_1Cg].f06 = local_Ci;
        D_00BA2B10[local_1Cg].f0E = 0;
        D_00BA2B10[local_1Cg].f0C = 0;
        D_00BA2B10[local_1Cg].f0A = 0;
        D_00BA2B10[local_1Cg].f08 = 0;
        local_20f = rand();
        if (local_20f & 0x800) {
            D_00BA2B10[local_1Cg].f10 = (local_20f & 7) * 16;
        } else {
            D_00BA2B10[local_1Cg].f10 = -((local_20f & 7) * 16);
        }
        D_00BA2B10[local_1Cg].f12 = 0;
        if (local_20f & 0x204080) {
            D_00BA2B10[local_1Cg].f14 = (local_20f >> 3 & 7) * 16;
        } else {
            D_00BA2B10[local_1Cg].f14 = -((local_20f >> 3 & 7) * 16);
        }
        D_00BA2B10[local_1Cg].f16 = (28 - local_Ci) * ((local_20f & 1) + 3);
        local_1Cg++;
        local_4i += 2;
    }
    arg0->f24 = local_1Cg;
    return local_4i;
}

/* @draft 0x00585811 ff7 func_00585811 */
S_00585811_m4 *func_00585811(P_00A21A58 *arg0, int arg1, int *arg2)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    S_00585811_m14 *local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    S_00585811_m4 *local_4i;

    local_28k = *arg2 & 0xffff;
    local_1Cg = arg0->f24;
    local_4i = (S_00585811_m4 *)((int)arg2 + 4);
    local_24i = 0x24b90;
    for (local_18e = 0; local_18e < local_28k; local_18e++) {
        local_14c = (S_00585811_m14 *)(arg1 + local_4i->f00);
        local_8h = local_14c->f00;
        local_Ci = local_14c->f02;
        local_10a = local_14c->f04;
        local_14c = (S_00585811_m14 *)(arg1 + local_4i->f02);
        local_8h += local_14c->f00;
        local_Ci += local_14c->f02;
        local_10a += local_14c->f04;
        local_14c = (S_00585811_m14 *)(arg1 + local_4i->f04);
        local_8h += local_14c->f00;
        local_Ci += local_14c->f02;
        local_10a += local_14c->f04;
        local_14c = (S_00585811_m14 *)(arg1 + local_4i->f06);
        local_8h += local_14c->f00;
        local_Ci += local_14c->f02;
        local_10a += local_14c->f04;
        local_8h /= 4;
        local_Ci /= 4;
        local_10a /= 4;
        D_00BA2B10[local_1Cg].f00 = local_8h;
        D_00BA2B10[local_1Cg].f02 = local_Ci;
        D_00BA2B10[local_1Cg].f04 = local_10a;
        local_Ci = (local_8h * local_8h + local_10a * local_10a) / local_24i;
        D_00BA2B10[local_1Cg].f06 = local_Ci;
        D_00BA2B10[local_1Cg].f0E = 0;
        D_00BA2B10[local_1Cg].f0C = 0;
        D_00BA2B10[local_1Cg].f0A = 0;
        D_00BA2B10[local_1Cg].f08 = 0;
        local_20f = rand();
        if (local_20f & 0x800) {
            D_00BA2B10[local_1Cg].f10 = (local_20f & 7) * 16;
        } else {
            D_00BA2B10[local_1Cg].f10 = -((local_20f & 7) * 16);
        }
        D_00BA2B10[local_1Cg].f12 = 0;
        if (local_20f & 0x204080) {
            D_00BA2B10[local_1Cg].f14 = (local_20f >> 3 & 7) * 16;
        } else {
            D_00BA2B10[local_1Cg].f14 = -((local_20f >> 3 & 7) * 16);
        }
        D_00BA2B10[local_1Cg].f16 = (28 - local_Ci) * ((local_20f & 1) + 3);
        local_1Cg++;
        *(int *)&local_4i += 20;
    }
    arg0->f24 = local_1Cg;
    return local_4i;
}

/* @draft 0x00585AE3 ff7 func_00585AE3 */
void func_00585AE3(void)
{
    S_00585AE3_m8 *local_8a;
    S_00585AE3_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8a = (S_00585AE3_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        switch (local_8a->f0C) {
        case 0:
            if (local_8a->f02 < 1) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_00585AE3_m4 *)(func_005BEBC0((int)func_0058756D) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f0C = 23;
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f0E = 0;
            local_4i->f10 = 256;
            local_4i->f12 = local_8a->f12 * 2;
            local_4i->f14 = 0;
            local_4i->f16 = 0;
            local_4i->f18 = 186;
            local_4i->f1A = 1;
            break;
        case 1:
            if (local_8a->f02 < 5) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_00585AE3_m4 *)(func_005BEBC0((int)func_0058756D) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f0C = 25;
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f0E = 0;
            local_4i->f10 = 0x900;
            local_4i->f12 = local_8a->f12 * 2;
            local_4i->f14 = 0;
            local_4i->f16 = 0;
            local_4i->f18 = 195;
            local_4i->f1A = 1;
            break;
        case 2:
            if (local_8a->f02 < 10) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_00585AE3_m4 *)(func_005BEBC0((int)func_0058756D) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f0C = 26;
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f0E = 0;
            local_4i->f10 = 256;
            local_4i->f12 = local_8a->f12;
            local_4i->f14 = 0;
            local_4i->f16 = 0;
            local_4i->f18 = 273;
            local_4i->f1A = 1;
            break;
        case 3:
            if (local_8a->f02 < 14) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_00585AE3_m4 *)(func_005BEBC0((int)func_0058756D) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f0C = 27;
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f0E = 0;
            local_4i->f10 = 0x900;
            local_4i->f12 = local_8a->f12;
            local_4i->f14 = 0;
            local_4i->f16 = 0;
            local_4i->f18 = 315;
            local_4i->f1A = 1;
            break;
        case 4:
            if (local_8a->f02 < 20) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_00585AE3_m4 *)(func_005BEBC0((int)func_0058736A) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f04 = local_8a->f04 + local_8a->f12;
            local_4i->f06 = 0;
            local_4i->f08 = local_8a->f08 + local_8a->f12 - (local_8a->f12 >> 2);
            break;
        case 5:
            if (local_8a->f02 < 26) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_00585AE3_m4 *)(func_005BEBC0((int)func_0058736A) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f04 = local_8a->f04 - local_8a->f12 - (local_8a->f12 >> 2);
            local_4i->f06 = 0;
            local_4i->f08 = local_8a->f08 + local_8a->f12 - (local_8a->f12 >> 3);
            break;
        case 6:
            if (local_8a->f02 < 30) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_00585AE3_m4 *)(func_005BEBC0((int)func_0058736A) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f04 = local_8a->f04 + (local_8a->f12 >> 1);
            local_4i->f06 = 0;
            local_4i->f08 = local_8a->f08 - local_8a->f12 - (local_8a->f12 >> 3);
            break;
        case 7:
            local_8a->f0C++;
            local_4i = (S_00585AE3_m4 *)(func_005BEBC0((int)func_00585FFA) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f12 = 0;
            local_4i->f14 = (local_8a->f12 + 896) / 24;
        default:
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}

/* @draft 0x00585FFA ff7 func_00585FFA */
void func_00585FFA(void)
{
    s16 local_54i[2];
    s16 local_50j;
    S_00585FFA_m4C *local_4Cj;
    S_00585FFA_m48 *local_48h;
    int local_44e;
    int local_40g;
    S_00586C76_8 *local_3Cg;
    int local_38d;
    int local_34b[4];
    int local_24c[2];
    int local_1Cc[2];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_4Cj = (S_00585FFA_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4Cj->f02 < 32) {
        local_50j = 0;
        local_54i[1] = local_50j;
        local_54i[0] = local_54i[1];
        func_0066239E((P_00B3F1F0 *)(int)local_54i, (S_00663133_8 *)(int)local_34b);
        *(int *)((char *)local_24c + 2) = local_4Cj->f04;
        *(int *)((char *)local_24c + 6) = local_4Cj->f06;
        *(int *)((char *)local_1Cc + 2) = local_4Cj->f08;
        local_38d = (local_4Cj->f12 << 12) / 0x76c;
        local_38d = local_38d < 0 ? 0 : local_38d > 0x1000 ? 0x1000 : local_38d;
        if (local_4Cj->f02 < 24 && !D_00DB2454) {
            local_4Cj->f12 += local_4Cj->f14;
        }
        local_8h = local_38d;
        local_Cj = local_8h;
        local_10n = local_Cj;
        func_00662E50((S_005D2B8F_C *)(int)local_34b, (P_00A97BB4 *)(int)&local_10n);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34b, (S_00660E0B_8 *)(int)local_34b);
        func_00663133((S_00663133_8 *)(int)local_34b);
        func_006631C7((S_00660E0B_8 *)(int)local_34b);
        local_14a = (S_005D1B14_8 *)func_00660AC0(0);
        local_14a->f00 = func_00688905(8, D_00BA3414);
        local_14a->f04 = 0;
        local_14a->f08 = 0;
        local_14a->f0A = 128;
        local_14a->f0C = 0;
        local_14a->f0E = 0;
        D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    } else {
        func_00663133((S_00663133_8 *)D_00BEE1E0);
        func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
        func_00666D40();
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(4, D_00BA3414));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(5, D_00BA3414));
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(9, D_00BA3414));
        func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(10, D_00BA3414));
        local_3Cg = (S_00586C76_8 *)func_00660AC0(0);
        local_3Cg->f00 = (int *)D_008A7EA0;
        local_3Cg->f04 = D_00BD27D8 + 112;
        local_3Cg->f08 = 12;
        local_3Cg->f0C = (S_00586C76_m10 *)func_00666D07();
        *(Block30 *)((char *)local_3Cg + 40) = *(Block30 *)D_00BEE1E0;
        *(Block8 *)((char *)local_3Cg + 132) = *(Block8 *)((char *)local_4Cj + 4);
        D_00C10118 = func_0058648F(local_3Cg, local_4Cj->f02 - 28);
    }
    if (local_4Cj->f02 >= 74) {
        local_4Cj->f00 = 0xffff;
    }
    if (!D_00DB2454) {
        if (local_4Cj->f02 == 32) {
            for (local_38d = 0; local_38d < 10; local_38d++) {
                if (D_00BA3410 & 1 << local_38d) {
                    func_005C00C8(local_38d);
                }
            }
        }
        local_4Cj->f02++;
        if (local_4Cj->f02 < 24) {
            local_44e = rand() % 4;
            for (local_40g = 0; local_40g < 4; local_40g++) {
                local_48h = (S_00585FFA_m48 *)(func_005BEBC0((int)func_0058720B) * 32 + (int)&D_00BECDC8[0].f00);
                local_38d = local_4Cj->f12;
                local_48h->f04 = local_4Cj->f04 + rand() % (local_38d * 2) - local_38d;
                local_48h->f06 = local_4Cj->f06 - rand() % (local_4Cj->f12 >> 3);
                local_48h->f08 = local_4Cj->f08 + rand() % (local_38d * 2) - local_38d;
                local_48h->f12 = (local_44e + local_40g & 3) * 32;
                local_48h->f14 = rand() % 4 * 0x555 + 0x800;
                local_48h->f16 = local_48h->f12 + local_4Cj->f02 * 2 + (-384);
                local_48h->f18 = rand() % 12 + local_4Cj->f02 + 12;
                local_48h->f12 += 128;
            }
        }
    }
}

/* @draft 0x0058648F ff7 func_0058648F */
S_0044246C_m50 *func_0058648F(S_00586C76_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    arg0->f24 = 0;
    local_4i = func_00586507(arg0, local_8a, local_4i, arg1);
    local_4i = func_00586C76(arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x00586507 ff7 func_00586507 */
int *func_00586507(S_00586C76_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_00586507_m10 *local_10c;
    S_00586507_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20k = *arg2 & 0xffff;
    local_18g = arg0->f24;
    local_1Cl = 0;
    local_8g = 14 - arg0->f08;
    local_4i = 0x24808080;
    local_Ch = (S_00586507_mC *)((int)arg2 + 4);
    local_10c = (S_00586507_m10 *)arg0->f0C;
    for (local_14e = 0; local_14e < local_20k; local_14e++, local_18g++, local_Ch++) {
        if (D_00BA2B10[local_18g].f0E >= 7 && (local_1Cl = (D_00BA2B10[local_18g].f0E - 7) * 0x60606) > (int)D_00808080) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 172) = *(Block8 *)((char *)D_00BA2B10 + local_18g * 24);
        *(Block8 *)((char *)arg0 + 140) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        arg0->f8C -= arg0->fAC;
        arg0->f8E -= arg0->fAE;
        arg0->f90 -= arg0->fB0;
        *(Block8 *)((char *)arg0 + 148) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        arg0->f94 -= arg0->fAC;
        arg0->f96 -= arg0->fAE;
        arg0->f98 -= arg0->fB0;
        *(Block8 *)((char *)arg0 + 156) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        arg0->f9C -= arg0->fAC;
        arg0->f9E -= arg0->fAE;
        arg0->fA0 -= arg0->fB0;
        arg0->f58 = arg0->fAC;
        arg0->f60 = arg0->fB0;
        if (D_00BA2B10[local_18g].f06 < arg3) {
            arg0->f5C = arg0->fAE + D_00BA2B10[local_18g].f12;
            if (!D_00DB2454) {
                D_00BA2B10[local_18g].f08 += D_00BA2B10[local_18g].f10;
                D_00BA2B10[local_18g].f0C += D_00BA2B10[local_18g].f14;
                D_00BA2B10[local_18g].f12 -= D_00BA2B10[local_18g].f16;
                D_00BA2B10[local_18g].f0E++;
            }
        } else {
            arg0->f5C = arg0->fAE;
        }
        func_005869FB((S_005869FB_8 *)(local_18g * 24 + (int)&D_00BA2B10[0].f08), (S_005869FB_C *)((int)arg0 + 70));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 40), (char *)((int)arg0 + 70), (S_00660E0B_8 *)((int)arg0 + 70));
        func_006616C7((S_005D2B8F_C *)((int)arg0 + 40), (P_009E5084 *)((int)arg0 + 132), (S_006616C7_10 *)((int)arg0 + 116));
        arg0->f58 += arg0->f74;
        arg0->f5C += arg0->f78;
        arg0->f60 += arg0->f7C;
        func_00663133((S_00663133_8 *)((int)arg0 + 70));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 70));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 140), (P_00A488B4 *)((int)arg0 + 148), (P_00A488B4 *)((int)arg0 + 156));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x7000000;
        *(u8 *)((char *)local_10c + 7) = 36;
        if (D_00BA2B10[local_18g].f0E < 7) {
            local_10c->f04 = local_4i;
        } else {
            local_10c->f04 = local_4i - local_1Cl | 0x26000000;
        }
        local_10c->f14 = local_Ch->f0C | arg0->f10;
        local_10c->f0C = local_Ch->f08;
        local_10c->f1C = local_Ch->f0E;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f24 = local_18g;
    arg0->f0C = (S_00586C76_m10 *)local_10c;
    return (int *)local_Ch;
}

/* @draft 0x005869FB ff7 func_005869FB */
S_005869FB_C *func_005869FB(S_005869FB_8 *arg0, S_005869FB_C *arg1)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_4i = func_00586BEB(arg0->f00);
    local_Cg = func_00586BEB(arg0->f02);
    local_14g = func_00586BEB(arg0->f04);
    local_8g = func_00586B5D(arg0->f00);
    local_10e = -func_00586B5D(arg0->f02);
    local_18 = func_00586B5D(arg0->f04);
    arg1->f00 = local_14g * local_Cg >> 12;
    arg1->f06 = (local_18 * local_4i >> 12) - ((local_14g * local_10e >> 12) * local_8g >> 12);
    arg1->f0C = (local_18 * local_8g >> 12) + ((local_14g * local_10e >> 12) * local_4i >> 12);
    arg1->f02 = -local_18 * local_Cg >> 12;
    arg1->f08 = (local_14g * local_4i >> 12) + ((local_18 * local_10e >> 12) * local_8g >> 12);
    arg1->f0E = (local_14g * local_8g >> 12) - ((local_18 * local_10e >> 12) * local_4i >> 12);
    arg1->f04 = -local_10e;
    arg1->f0A = -local_Cg * local_8g >> 12;
    arg1->f10 = local_Cg * local_4i >> 12;
    return arg1;
}

/* @draft 0x00586B5D ff7 func_00586B5D */
int func_00586B5D(int arg0)
{
    arg0 &= 0xfff;
    return arg0 < 0x800 ? (s16)(arg0 < 0x400 ? D_008A89E0[arg0] : D_008A89E0[0x800 - arg0]) : arg0 < 0xc00 ? -D_008A79E0[arg0] : -D_008A89E0[0x1000 - arg0];
}

/* @draft 0x00586BEB ff7 func_00586BEB */
int func_00586BEB(int arg0)
{
    arg0 &= 0xfff;
    return arg0 < 0x800 ? arg0 < 0x400 ? D_008A89E0[0x400 - arg0] : -D_008A81E0[arg0] : arg0 < 0xc00 ? -D_008A89E0[0xc00 - arg0] : D_008A71E0[arg0];
}

/* @draft 0x00586C76 ff7 func_00586C76 */
int *func_00586C76(S_00586C76_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_00586C76_m10 *local_10c;
    S_00586C76_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20k = *arg2 & 0xffff;
    local_18g = arg0->f24;
    local_1Cl = 0;
    local_8g = 14 - arg0->f08;
    local_4i = 0x2c808080;
    local_Ch = (S_00586C76_mC *)((int)arg2 + 4);
    local_10c = arg0->f0C;
    for (local_14e = 0; local_14e < local_20k; local_14e++, local_18g++, local_Ch++) {
        if (D_00BA2B10[local_18g].f0E >= 7 && (local_1Cl = (D_00BA2B10[local_18g].f0E - 7) * 0x60606) > (int)D_00808080) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 172) = *(Block8 *)((char *)D_00BA2B10 + local_18g * 24);
        *(Block8 *)((char *)arg0 + 140) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        arg0->f8C -= arg0->fAC;
        arg0->f8E -= arg0->fAE;
        arg0->f90 -= arg0->fB0;
        *(Block8 *)((char *)arg0 + 148) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        arg0->f94 -= arg0->fAC;
        arg0->f96 -= arg0->fAE;
        arg0->f98 -= arg0->fB0;
        *(Block8 *)((char *)arg0 + 156) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        arg0->f9C -= arg0->fAC;
        arg0->f9E -= arg0->fAE;
        arg0->fA0 -= arg0->fB0;
        *(Block8 *)((char *)arg0 + 164) = *(Block8 *)((char *)arg1 + local_Ch->f06);
        arg0->fA4 -= arg0->fAC;
        arg0->fA6 -= arg0->fAE;
        arg0->fA8 -= arg0->fB0;
        arg0->f58 = arg0->fAC;
        arg0->f60 = arg0->fB0;
        if (D_00BA2B10[local_18g].f06 < arg3) {
            arg0->f5C = arg0->fAE + D_00BA2B10[local_18g].f12;
            if (!D_00DB2454) {
                D_00BA2B10[local_18g].f08 += D_00BA2B10[local_18g].f10;
                D_00BA2B10[local_18g].f0C += D_00BA2B10[local_18g].f14;
                D_00BA2B10[local_18g].f12 -= D_00BA2B10[local_18g].f16;
                D_00BA2B10[local_18g].f0E++;
            }
        } else {
            arg0->f5C = arg0->fAE;
        }
        func_005869FB((S_005869FB_8 *)(local_18g * 24 + (int)&D_00BA2B10[0].f08), (S_005869FB_C *)((int)arg0 + 70));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 40), (char *)((int)arg0 + 70), (S_00660E0B_8 *)((int)arg0 + 70));
        func_006616C7((S_005D2B8F_C *)((int)arg0 + 40), (P_009E5084 *)((int)arg0 + 132), (S_006616C7_10 *)((int)arg0 + 116));
        arg0->f58 += arg0->f74;
        arg0->f5C += arg0->f78;
        arg0->f60 += arg0->f7C;
        func_00663133((S_00663133_8 *)((int)arg0 + 70));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 70));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 140), (P_00A488B4 *)((int)arg0 + 148), (P_00A488B4 *)((int)arg0 + 156));
        func_006674CD();
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x9000000;
        *(u8 *)((char *)local_10c + 7) = 44;
        if (D_00BA2B10[local_18g].f0E < 7) {
            local_10c->f04 = local_4i;
        } else {
            local_10c->f04 = local_4i - local_1Cl | 0x2e000000;
        }
        local_10c->f14 = local_Ch->f0C | arg0->f10;
        local_10c->f0C = local_Ch->f08;
        local_10c->f1C = local_Ch->f0E;
        local_10c->f24 = local_Ch->f10;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 164));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f24 = local_18g;
    arg0->f0C = local_10c;
    return (int *)local_Ch;
}

/* @draft 0x0058720B ff7 func_0058720B */
void func_0058720B(void)
{
    S_0058720B_m8 *local_8a;
    int local_4i;

    local_8a = (S_0058720B_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A91EC = local_8a->f12;
    D_008A9200 = local_8a->f14;
    D_008A9208 = local_8a->f14;
    func_005D2A15((P_009E5084 *)((int)local_8a + 4), -(local_8a->f14 >> 4), (S_005D2B8F_C *)&D_008A9200);
    func_00663133((S_00663133_8 *)&D_008A9200);
    func_006631C7((S_00660E0B_8 *)&D_008A9200);
    if (local_8a->f02 > 3) {
        local_4i = 0x2e808080;
        local_4i -= (local_8a->f02 - 4) * 0x202020;
        D_008A91F0 = local_4i;
        D_008A91F8 = func_00688945(3, D_00BA3414);
    } else {
        D_008A91F8 = func_00688945(2, D_00BA3414);
    }
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_008A91E8, D_00BD27D8 + 112, 12, D_00C10118);
    if (!D_00DB2454) {
        local_8a->f06 += local_8a->f16;
        local_8a->f16 += local_8a->f18;
        local_8a->f02++;
        if (local_8a->f02 > 7) {
            local_8a->f00 = 0xffff;
        }
    }
}

/* @draft 0x0058736A ff7 func_0058736A */
void func_0058736A(void)
{
    s16 local_74i[2];
    s16 local_70j;
    int local_6Cj;
    S_0058736A_m68 *local_68g;
    s16 local_64h[2];
    s16 local_60e;
    int local_5Ch;
    s16 local_58f[2];
    s16 local_54c;
    s16 local_50c[2];
    s16 local_4Cg;
    S_0058736A_m48 *local_48a;
    s16 local_44b[2];
    s16 local_40c;
    int local_3Cc[4];
    int local_2Cd[2];
    int local_24a[2];
    P_00824EA0 *local_1Ca;
    int local_18o[2];
    int local_10o;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_68g = (S_0058736A_m68 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74i[0] = 0;
    local_74i[1] = 0;
    local_70j = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_74i, (S_00663133_8 *)(int)local_3Cc);
    *(int *)((char *)local_2Cd + 2) = local_68g->f04;
    *(int *)((char *)local_2Cd + 6) = local_68g->f06;
    *(int *)((char *)local_24a + 2) = local_68g->f08;
    local_5Ch = 0x1000;
    if (local_68g->f02 >= 1) {
        local_5Ch -= (local_68g->f02 - 1) * 0x800;
    }
    local_10o = local_5Ch;
    local_Ck = local_5Ch;
    local_8i = local_5Ch;
    func_00662E50((S_005D2B8F_C *)(int)local_3Cc, (P_00A97BB4 *)(int)&local_10o);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Cc, (S_00660E0B_8 *)(int)local_3Cc);
    func_00663133((S_00663133_8 *)(int)local_3Cc);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cc);
    func_00666D40();
    local_48a = (S_0058736A_m48 *)func_00666D07();
    local_44b[0] = 0xf600;
    local_44b[1] = 0;
    local_40c = 0xa00;
    local_50c[0] = 0xa00;
    local_50c[1] = 0;
    local_4Cg = 0xa00;
    local_58f[0] = 0xf600;
    local_58f[1] = 0;
    local_54c = 0xf600;
    local_64h[0] = 0xa00;
    local_64h[1] = 0;
    local_60e = 0xf600;
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(1, D_00BA3414));
    local_1Ca = func_0066767F((P_00A2AB88 *)(int)local_44b, (S_006672BF_C *)(int)local_50c, (S_006672BF_10 *)(int)local_58f, (S_006672BF_14 *)(int)local_64h, (int)local_18o, (int *)(int)&local_6Cj);
    local_48a->f00 = local_48a->f00 & 0xffffff | 0x9000000;
    *(u8 *)((char *)local_48a + 7) = 44;
    local_48a->f04 = 0x2e808080;
    local_48a->f16 = 45;
    local_48a->f0E = 0x7888;
    local_48a->f0C = 0x8000;
    local_48a->f14 = 0x8080;
    local_48a->f1C = 0xff00;
    local_48a->f24 = 0xff80;
    func_00669EEE((S_00669EEE_m64 *)local_48a);
    if (local_68g->f02 >= 3) {
        local_68g->f00 = 0xffff;
    }
    if (!D_00DB2454) {
        local_68g->f02++;
    }
}

/* @draft 0x0058756D ff7 func_0058756D */
void func_0058756D(void)
{
    s16 local_44j[2];
    s16 local_40h;
    S_0058756D_m3C *local_3Cl;
    int local_38f;
    int local_34[4];
    int local_24e[2];
    int local_1Cf[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Cl = (S_0058756D_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44j[0] = 0;
    local_44j[1] = local_3Cl->f0E + local_3Cl->f10;
    local_40h = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_44j, (S_00663133_8 *)(int)local_34);
    *(int *)((char *)local_24e + 2) = local_3Cl->f04;
    *(int *)((char *)local_24e + 6) = local_3Cl->f06;
    *(int *)((char *)local_1Cf + 2) = local_3Cl->f08;
    local_38f = (local_3Cl->f12 << 12) / 0x9c4;
    local_10a = local_38f;
    local_Cj = local_3Cl->f16;
    local_8h = local_38f;
    func_00662E50((S_005D2B8F_C *)(int)local_34, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34, (S_00660E0B_8 *)(int)local_34);
    func_00663133((S_00663133_8 *)(int)local_34);
    func_006631C7((S_00660E0B_8 *)(int)local_34);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f04 = 8;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 32;
    local_14p->f0E = 0;
    local_14p->f00 = local_3Cl->f14 ? func_00688905(7, D_00BA3414) : func_00688905(6, D_00BA3414);
    if (local_3Cl->f02 > local_3Cl->f0C) {
        local_38f = (local_3Cl->f02 - local_3Cl->f0C) * 16;
        if (local_38f > 128) {
            local_38f = 128;
        }
        local_14p->f0A -= local_38f;
    }
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_3Cl->f02 >= local_3Cl->f0C + 8) {
        local_3Cl->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_3Cl->f0E -= 32;
        local_3Cl->f16 += local_3Cl->f18;
        if (local_3Cl->f16 > 0x1000) {
            local_3Cl->f16 = 0x1000;
        }
        local_3Cl->f02++;
    }
}

/* @draft 0x0058779F ff7 func_0058779F */
void func_0058779F(void)
{
    S_0058779F_m8 *local_8a;
    S_0058779F_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8a = (S_0058779F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        switch (local_8a->f0C) {
        case 0:
            if (local_8a->f02 < 1) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_0058779F_m4 *)(func_005BEBC0((int)func_0058756D) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f0C = 23;
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f0E = 0;
            local_4i->f10 = 256;
            local_4i->f12 = local_8a->f12;
            local_4i->f14 = 0;
            local_4i->f16 = 0;
            local_4i->f18 = 186;
            local_4i->f1A = 0;
            break;
        case 1:
            if (local_8a->f02 < 5) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_0058779F_m4 *)(func_005BEBC0((int)func_0058756D) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f0C = 26;
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f0E = 0;
            local_4i->f10 = 0x900;
            local_4i->f12 = local_8a->f12;
            local_4i->f14 = 0;
            local_4i->f16 = 0;
            local_4i->f18 = 195;
            local_4i->f1A = 0;
            break;
        case 2:
            if (local_8a->f02 < 18) {
                break;
            }
            local_8a->f0C++;
            local_4i = (S_0058779F_m4 *)(func_005BEBC0((int)func_005879C0) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f12 = 0;
            local_4i->f14 = local_8a->f12 / 6;
            break;
        default:
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}

/* @draft 0x005879C0 ff7 func_005879C0 */
void func_005879C0(void)
{
    s16 local_44j[2];
    s16 local_40h;
    S_005879C0_m3C *local_3Cl;
    int local_38f;
    int local_34[4];
    int local_24e[2];
    int local_1Cf[2];
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_3Cl = (S_005879C0_m3C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40h = 0;
    local_44j[1] = local_40h;
    local_44j[0] = local_44j[1];
    func_0066239E((P_00B3F1F0 *)(int)local_44j, (S_00663133_8 *)(int)local_34);
    *(int *)((char *)local_24e + 2) = local_3Cl->f04;
    *(int *)((char *)local_24e + 6) = local_3Cl->f06;
    *(int *)((char *)local_1Cf + 2) = local_3Cl->f08;
    local_38f = (local_3Cl->f12 << 12) / 0x76c;
    local_38f = local_38f < 0 ? 0 : local_38f > 0x1000 ? 0x1000 : local_38f;
    local_8h = local_38f;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_34, (P_00A97BB4 *)(int)&local_10a);
    if (!D_00DB2454) {
        if (local_3Cl->f02 < 6) {
            local_3Cl->f12 += local_3Cl->f14;
        } else if (local_3Cl->f02 >= 18) {
            local_3Cl->f12 -= local_3Cl->f14;
        }
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34, (S_00660E0B_8 *)(int)local_34);
    func_00663133((S_00663133_8 *)(int)local_34);
    func_006631C7((S_00660E0B_8 *)(int)local_34);
    local_14p = (S_005D1B14_8 *)func_00660AC0(0);
    local_14p->f04 = 0;
    local_14p->f08 = 0;
    local_14p->f0A = 128;
    local_14p->f0C = 0;
    local_14p->f0E = 0;
    local_14p->f00 = func_00688905(8, D_00BA3414);
    D_00C10118 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_3Cl->f02 >= 24) {
        local_3Cl->f00 = 0xffff;
    }
    if (!D_00DB2454) {
        if (local_3Cl->f02 == 18) {
            for (local_38f = 0; local_38f < 10; local_38f++) {
                if (D_00BA3410 & 1 << local_38f) {
                    func_005C00C8(local_38f);
                }
            }
        }
        local_3Cl->f02++;
    }
}
