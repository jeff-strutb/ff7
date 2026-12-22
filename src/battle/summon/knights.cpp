#include "game.h"

/* @draft 0x00476630 ff7 func_00476630 */
void func_00476630(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A76A78) {
        local_E4o = 19;
        local_4i = (S_00428FFC_mC *)D_007EB1F8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f04 = (S_00428FFC_mC *)0x5dc;
        local_8g->f08 = func_005DFEA7("SUMMON/KNIGHTS", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A76A78, local_18e);
    }
    func_00476723();
    func_0073F54D(D_007E9958);
}

/* @draft 0x004766E0 ff7 func_004766E0 */
void func_004766E0(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 13; local_4i++) {
        func_005E0170((int *)D_00A4A388[local_4i]);
        D_00A4A388[local_4i] = 0;
    }
}

/* @draft 0x00476723 ff7 func_00476723 */
void func_00476723(void)
{
    int local_194i[50];
    int local_CCk;
    int local_C8d[50];

    if (!D_00A4A388[0]) {
        for (local_CCk = 0; local_CCk < 13; local_CCk++) {
            sprintf((int)local_C8d, (int)"%s/KNIGHT%02d.DAT", (int)func_005DFEA7("SUMMON/KNIGHTS", (S_00428FFC_mC *)(int)local_194i), local_CCk + 1);
            D_00A4A388[local_CCk] = (int)func_005D35C0(0, 6, (S_00428FFC_mC *)(int)local_C8d);
        }
    }
}

/* @draft 0x004767B2 ff7 func_004767B2 */
void func_004767B2(int arg0, int arg1)
{
    func_004767C7(arg0, arg1);
}

/* @draft 0x004767C7 ff7 func_004767C7 */
void func_004767C7(int arg0, int arg1)
{
    int unused_14c;
    int local_10d;
    int local_Cf;
    int local_8f;
    s16 local_4i;

    func_004769A8();
    func_00476630();
    func_00476723();
    func_005BFE39(D_00A4A3BC = arg0, (S_005BFE39_C *)(int)&local_8f);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00A76A6A = 0x800;
    }
    func_00662598((P_009E5084 *)D_00A76A68, (S_005D2B8F_C *)&D_00A4A2E0);
    D_00A4A2FA = local_4i;
    D_00A558AC = D_00A4A3BC;
    D_00A4A290 = 0;
    for (local_Cf = 4; local_Cf < 10; local_Cf++) {
        D_00A558B8[local_Cf] = D_00BD2828[local_Cf].f25;
        if (D_00A4A3BC & 1 << local_Cf && !(D_00A4A290 & 1 << local_Cf)) {
            for (local_10d = 4; local_10d < 10; local_10d++) {
                if (local_Cf != local_10d && (D_00BD2828[local_Cf].f166 == D_00BD2828[local_10d].f166 && D_00BD2828[local_Cf].f16A == D_00BD2828[local_10d].f16A)) {
                    D_00A4A378[local_10d] = local_Cf;
                    D_00A558AC |= 1 << local_10d;
                    D_00A4A290 |= 1 << local_10d;
                }
            }
        }
    }
    func_005BEBC0((int)func_00477FA1);
    func_00476A1B((int)D_007EB378, (int)&D_00A4A2E0, arg1);
    D_00BEE214 |= 8;
}

/* @draft 0x004769A8 ff7 func_004769A8 */
void func_004769A8(void)
{
    func_0065FBC2(264, (int)D_00A4A160);
    func_0065FBC2(8, (int)D_00A76A68);
    func_0065FBC2(30, (int)&D_00A4A2E0);
    func_0065FBC2(30, (int)D_00A557D8);
    D_00A4A3BC = 0;
    D_00A558AC = 0;
    D_00A4A290 = 0;
    D_00A76A70 = 0;
    D_00A76A74 = 0;
}

/* @draft 0x00476A1B ff7 func_00476A1B */
void func_00476A1B(int arg0, int arg1, int arg2)
{
    S_00476A1B_m4 *local_4i;

    D_00BE4094 = (int)func_00476A6B;
    local_4i = (S_00476A1B_m4 *)D_00BEDA28;
    local_4i->f00 = 0;
    D_00BF756C++;
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x00476A6B ff7 func_00476A6B */
void func_00476A6B(void)
{
    s16 local_130n;
    int local_12Co;
    int unused_128l[65];
    int local_24g;
    S_00476A6B_m20 *local_20d;
    int unused_1Cb;
    P_009E5084 *local_18c;
    int local_14p;
    int local_10a;
    S_00476A6B_mC *local_Cj;
    S_00476A6B_m8 *local_8h;
    int local_4i;

    local_Cj = (S_00476A6B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18c = (P_009E5084 *)func_00660AC0(0);
    local_20d = (S_00476A6B_m20 *)((int)local_18c + 8);
    local_8h = (S_00476A6B_m8 *)((int)local_20d + 8);
    local_24g = (int)local_8h + 16;
    if (!D_00DB2454) {
        if (!local_Cj->f02) {
            D_00A760EA = 0;
            D_00A4A322 = 0;
            D_00A760F4 = 0xffff;
            D_00A4A32C = 0xffff;
            local_Cj->f02 = 1;
        }
        while (!D_00A760EA || !D_00A4A322) {
            local_130n = *local_Cj->f0C;
            local_Cj->f0C++;
            if (local_130n & 0x40) {
                D_00A5580C = (P_00A5580C *)&D_00A760E8;
                D_00A55844 = (P_00A55844 *)&D_00A4A320;
            } else {
                D_00A5580C = (P_00A5580C *)&D_00A4A320;
                D_00A55844 = (P_00A55844 *)&D_00A760E8;
            }
            D_00A5580C->f00 = local_130n & ~0xc0;
            switch (D_00A5580C->f00) {
            case 0:
                D_00A5580C->f02 = func_00477DA5((int *)((int)local_Cj + 12));
                break;
            case 1:
                D_00A5580C->f10 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A5580C->f12 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A5580C->f14 = *local_Cj->f0C;
                local_Cj->f0C++;
                break;
            case 2:
                D_00A5580C->f02 = func_00477DA5((int *)((int)local_Cj + 12));
                D_00A5580C->f20 = (*local_Cj->f0C - D_00A5580C->f10) / D_00A5580C->f02;
                local_Cj->f0C++;
                D_00A5580C->f22 = (*local_Cj->f0C - D_00A5580C->f12) / D_00A5580C->f02;
                local_Cj->f0C++;
                D_00A5580C->f24 = (*local_Cj->f0C - D_00A5580C->f14) / D_00A5580C->f02;
                local_Cj->f0C++;
                break;
            case 3:
                local_18c->f00 = D_00A55844->f10 - D_00A5580C->f10;
                local_18c->f02 = D_00A55844->f12 - D_00A5580C->f12;
                local_18c->f04 = D_00A55844->f14 - D_00A5580C->f14;
                D_00A5580C->f04 = func_006631F6(local_18c->f00 * local_18c->f00 + local_18c->f02 * local_18c->f02 + local_18c->f04 * local_18c->f04);
                *(Block8 *)((char *)D_00A5580C + 24) = *(Block8 *)((char *)D_00A5580C + 16);
                D_00A5580C->f02 = func_00477DA5((int *)((int)local_Cj + 12));
                local_18c->f00 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18c->f02 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18c->f04 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A5580C->f20 = (local_18c->f00 - D_00A5580C->f10) / D_00A5580C->f02;
                D_00A5580C->f22 = (local_18c->f02 - D_00A5580C->f12) / D_00A5580C->f02;
                D_00A5580C->f24 = (local_18c->f04 - D_00A5580C->f14) / D_00A5580C->f02;
                switch (D_00A55844->f00) {
                case 2:
                    local_20d->f00 = D_00A55844->f10 + D_00A55844->f20 * D_00A5580C->f02;
                    local_20d->f02 = D_00A55844->f12 + D_00A55844->f22 * D_00A5580C->f02;
                    local_20d->f04 = D_00A55844->f14 + D_00A55844->f24 * D_00A5580C->f02;
                    break;
                default:
                    local_20d->f00 = D_00A55844->f10;
                    local_20d->f02 = D_00A55844->f12;
                    local_20d->f04 = D_00A55844->f14;
                }
                local_18c->f00 -= local_20d->f00;
                local_18c->f02 -= local_20d->f02;
                local_18c->f04 -= local_20d->f04;
                D_00A5580C->f08 = (func_006631F6(local_18c->f00 * local_18c->f00 + local_18c->f02 * local_18c->f02 + local_18c->f04 * local_18c->f04) - D_00A5580C->f04) / D_00A5580C->f02;
                break;
            case 4:
                D_00A5580C->f02 = func_00477DA5((int *)((int)local_Cj + 12));
                local_18c->f00 = *local_Cj->f0C - D_00A5580C->f10;
                local_Cj->f0C++;
                local_18c->f02 = *local_Cj->f0C - D_00A5580C->f12;
                local_Cj->f0C++;
                local_18c->f04 = *local_Cj->f0C - D_00A5580C->f14;
                local_Cj->f0C++;
                D_00A5580C->f18 = (local_18c->f00 - D_00A5580C->f20 * D_00A5580C->f02) * 2 / (D_00A5580C->f02 * D_00A5580C->f02);
                D_00A5580C->f1A = (local_18c->f02 - D_00A5580C->f22 * D_00A5580C->f02) * 2 / (D_00A5580C->f02 * D_00A5580C->f02);
                D_00A5580C->f1C = (local_18c->f04 - D_00A5580C->f24 * D_00A5580C->f02) * 2 / (D_00A5580C->f02 * D_00A5580C->f02);
                break;
            case 5:
                D_00A5580C->f02 = func_00477DA5((int *)((int)local_Cj + 12));
                D_00A5580C->f28 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A5580C->f04 = 0;
                D_00A5580C->f08 = 0x1000 / D_00A5580C->f02;
                D_00A5580C->f18 = D_00A5580C->f10;
                D_00A5580C->f1A = D_00A5580C->f12;
                D_00A5580C->f1C = D_00A5580C->f14;
                D_00A5580C->f20 = *local_Cj->f0C - D_00A5580C->f10;
                local_Cj->f0C++;
                D_00A5580C->f22 = *local_Cj->f0C - D_00A5580C->f12;
                local_Cj->f0C++;
                D_00A5580C->f24 = *local_Cj->f0C - D_00A5580C->f14;
                local_Cj->f0C++;
                break;
            case 6:
            case 7:
                D_00A5580C->f02 = func_00477DA5((int *)((int)local_Cj + 12));
                D_00A5580C->f28 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A5580C->f2A = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A5580C->f04 = 0;
                D_00A5580C->f08 = 0x1000 / D_00A5580C->f02;
                D_00A5580C->f18 = D_00A5580C->f10;
                D_00A5580C->f1A = D_00A5580C->f12;
                D_00A5580C->f1C = D_00A5580C->f14;
                D_00A5580C->f20 = *local_Cj->f0C - D_00A5580C->f10;
                local_Cj->f0C++;
                D_00A5580C->f22 = *local_Cj->f0C - D_00A5580C->f12;
                local_Cj->f0C++;
                D_00A5580C->f24 = *local_Cj->f0C - D_00A5580C->f14;
                local_Cj->f0C++;
                break;
            case 8:
                D_00A5580C->f0C = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A5580C->f0E = *local_Cj->f0C;
                local_Cj->f0C++;
                func_00477ECB(D_00A5580C->f0C, D_00A5580C->f0E, (int)local_Cj->f10, local_18c);
                D_00A5580C->f10 -= local_18c->f00;
                D_00A5580C->f12 -= local_18c->f02;
                D_00A5580C->f14 -= local_18c->f04;
                break;
            case 9:
                func_00477ECB(D_00A5580C->f0C, D_00A5580C->f0E, (int)local_Cj->f10, local_18c);
                D_00A5580C->f10 += local_18c->f00;
                D_00A5580C->f12 += local_18c->f02;
                D_00A5580C->f14 += local_18c->f04;
                D_00A5580C->f0C = 0xffff;
                break;
            case 11:
                D_00A5580C->f02 = func_00477DA5((int *)((int)local_Cj + 12));
                break;
            case 10:
                D_00BF762C = *local_Cj->f0C;
                local_Cj->f0C++;
                break;
            default:
                local_Cj->f00 = 0xffff;
                return;
            }
        }
        D_00A5580C = (P_00A5580C *)&D_00A760E8;
        D_00A55844 = (P_00A55844 *)&D_00A4A320;
        for (local_14p = 0; local_14p < 2; local_14p++) {
            switch (D_00A5580C->f00) {
            case 0:
                break;
            case 4:
                D_00A5580C->f20 += D_00A5580C->f18;
                D_00A5580C->f22 += D_00A5580C->f1A;
                D_00A5580C->f24 += D_00A5580C->f1C;
            case 2:
                D_00A5580C->f10 += D_00A5580C->f20;
                D_00A5580C->f12 += D_00A5580C->f22;
                D_00A5580C->f14 += D_00A5580C->f24;
                break;
            case 3:
                D_00A5580C->f18 += D_00A5580C->f20;
                D_00A5580C->f1A += D_00A5580C->f22;
                D_00A5580C->f1C += D_00A5580C->f24;
                D_00A5580C->f04 += D_00A5580C->f08;
                *(int *)local_8h = D_00A55844->f10 - D_00A5580C->f18;
                *(int *)((char *)local_8h + 4) = D_00A55844->f12 - D_00A5580C->f1A;
                *(int *)((char *)local_8h + 8) = D_00A55844->f14 - D_00A5580C->f1C;
                func_00663433((P_00A21A58 *)local_8h, local_18c);
                D_00A5580C->f10 = D_00A55844->f10 - (local_18c->f00 * D_00A5580C->f04 >> 12);
                D_00A5580C->f12 = D_00A55844->f12 - (local_18c->f02 * D_00A5580C->f04 >> 12);
                D_00A5580C->f14 = D_00A55844->f14 - (local_18c->f04 * D_00A5580C->f04 >> 12);
                break;
            case 5:
                D_00A5580C->f04 += D_00A5580C->f08;
                local_4i = D_00A5580C->f04;
                local_4i = func_00477DDF(local_4i, D_00A5580C->f28);
                D_00A5580C->f10 = D_00A5580C->f18 + (D_00A5580C->f20 * local_4i >> 12);
                D_00A5580C->f12 = D_00A5580C->f1A + (D_00A5580C->f22 * local_4i >> 12);
                D_00A5580C->f14 = D_00A5580C->f1C + (D_00A5580C->f24 * local_4i >> 12);
                break;
            case 6:
                D_00A5580C->f04 += D_00A5580C->f08;
                local_4i = D_00A5580C->f04;
                local_12Co = func_00661FF8(func_00477DDF(local_4i, D_00A5580C->f28) / 2);
                local_12Co = local_12Co * D_00A5580C->f2A >> 12;
                local_4i = func_00477DDF(local_4i, D_00A5580C->f28);
                D_00A5580C->f10 = D_00A5580C->f18 + (D_00A5580C->f20 * local_4i >> 12) - (D_00A5580C->f24 * local_12Co >> 12);
                D_00A5580C->f12 = D_00A5580C->f1A + (D_00A5580C->f22 * local_4i >> 12);
                D_00A5580C->f14 = D_00A5580C->f1C + (D_00A5580C->f24 * local_4i >> 12) + (D_00A5580C->f20 * local_12Co >> 12);
                break;
            case 7:
                D_00A5580C->f04 += D_00A5580C->f08;
                local_4i = D_00A5580C->f04;
                local_12Co = func_00661FF8(func_00477DDF(local_4i, -D_00A5580C->f28) / 2);
                local_12Co = local_12Co * D_00A5580C->f2A >> 12;
                local_4i = func_00477DDF(local_4i, D_00A5580C->f28);
                D_00A5580C->f10 = D_00A5580C->f18 + (D_00A5580C->f20 * local_4i >> 12) - (D_00A5580C->f24 * local_12Co >> 12);
                D_00A5580C->f12 = D_00A5580C->f1A + (D_00A5580C->f22 * local_4i >> 12);
                D_00A5580C->f14 = D_00A5580C->f1C + (D_00A5580C->f24 * local_4i >> 12) + (D_00A5580C->f20 * local_12Co >> 12);
            }
            D_00A5580C->f02--;
            D_00A5580C = (P_00A5580C *)&D_00A4A320;
            D_00A55844 = (P_00A55844 *)&D_00A760E8;
        }
    }
    if (local_Cj->f10) {
        if (D_00A760E8 != 11) {
            func_00663133(local_Cj->f10);
            func_006631C7((S_00660E0B_8 *)local_Cj->f10);
            if (D_00A760F4 == -1) {
                func_0066298C((P_009E5084 *)&D_00A760F8, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            } else {
                func_00477ECB(D_00A760F4, D_00A760F6, (int)local_Cj->f10, local_18c);
                local_18c->f00 += D_00A760F8;
                local_18c->f02 += D_00A760FA;
                local_18c->f04 += D_00A760FC;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
                func_0066298C(local_18c, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            }
            D_00BE3808 = local_8h->f00;
            D_00BE380A = local_8h->f04;
            D_00BE380C = local_8h->f08;
        }
        if (D_00A4A320 != 11) {
            if (D_00A4A32C == -1) {
                func_0066298C((P_009E5084 *)&D_00A4A330, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            } else {
                func_00477ECB(D_00A4A32C, D_00A4A32E, (int)local_Cj->f10, local_18c);
                local_18c->f00 += D_00A4A330;
                local_18c->f02 += D_00A4A332;
                local_18c->f04 += D_00A4A334;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
                func_0066298C(local_18c, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            }
            D_00BEC850 = local_8h->f00;
            D_00BEC852 = local_8h->f04;
            D_00BEC854 = local_8h->f08;
        }
    } else {
        if (D_00A760E8 != 11) {
            *(int *)&D_00BE3808 = D_00A760F8;
            *(int *)&D_00BE380C = D_00A760FC;
        }
        if (D_00A4A320 != 11) {
            *(int *)&D_00BEC850 = D_00A4A330;
            *(int *)&D_00BEC854 = D_00A4A334;
        }
    }
}

/* @draft 0x00477DA5 ff7 func_00477DA5 */
s16 func_00477DA5(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00A4A2AE[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00477DDF ff7 func_00477DDF */
int func_00477DDF(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = arg0;
    if (arg1 > 0) {
        local_8 = arg1 >> 8;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        local_8 = arg1 >> 8;
        arg0 = 0x1000 - arg0;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
    } else {
        return arg0;
    }
    local_8 = (arg1 & 0xff) + 1;
    arg0 = arg0 * local_8 + local_Cb * (256 - local_8) >> 8;
    return arg0;
}

/* @draft 0x00477ECB ff7 func_00477ECB */
void func_00477ECB(int arg0, int arg1, int arg2, P_009E5084 *arg3)
{
    int unused_20g[8];

    if (arg1 != -1) {
        func_00477F31(arg1, (P_00BADF18 *)arg3);
    } else {
        arg3->f00 = D_00A4A198[arg0].f00;
        arg3->f02 = D_00A4A198[arg0].f02;
        arg3->f04 = D_00A4A198[arg0].f04;
    }
}

/* @draft 0x00477F31 ff7 func_00477F31 */
void func_00477F31(int arg0, P_00BADF18 *arg1)
{
    int local_40i[4];
    int local_30e[2];
    int local_28a[2];
    int local_20m[8];

    func_00429328(3, arg0, (S_00663133_8 *)(int)local_40i);
    arg1->f00 = *(int *)((char *)local_30e + 2) - D_00A557EA;
    arg1->f02 = *(int *)((char *)local_30e + 6) - D_00A557EE;
    arg1->f04 = *(int *)((char *)local_28a + 2) - D_00A557F2;
    func_00663251((int)D_00A557D8, (S_00663133_8 *)(int)local_20m);
    func_006617FF((S_005D2B8F_C *)(int)local_20m, (P_009E5084 *)arg1, arg1);
}

/* @draft 0x00477FA1 ff7 func_00477FA1 */
void func_00477FA1(void)
{
    int local_1Ck;
    int unused_18a[2];
    int local_10e;
    S_00477FA1_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_00477FA1_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00A4A370 = (S_0044246C_m50 *)(D_00A76B08 * 0x5a00 + (int)D_00A4A3D0);
    D_00A76B08 ^= 1;
    D_00A4A2D8 = 0;
    func_00688905(15, D_00A76A78);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00A4A2E0, (S_00660E0B_8 *)D_00A557D8);
    if (D_00DB2454) {
    } else {
        local_8g = local_Cg->f02;
        if (local_8g < 5) {
        } else {
            local_8g -= 5;
            if (local_8g < 20) {
                if (local_8g == 10) {
                    local_1Ck = func_005BEBC0((int)func_00478E4F) * 32 + (int)&D_00BECDC8[0].f00;
                    local_1Ck = func_005BEBC0((int)func_00479E1A) * 32 + (int)&D_00BECDC8[0].f00;
                    func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_0047A452);
                    if (D_00A558AC & ~D_00A4A3BC) {
                        func_005BFCAE(D_00A558AC & ~D_00A4A3BC, 0, 0, (int)func_0047A452);
                    }
                    func_00478CD7(50, 0, 10, 30);
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_8g -= 20;
                if (local_8g < 30) {
                    if (!local_8g) {
                        local_1Ck = func_005BEBC0((int)func_00479A22) * 32 + (int)&D_00BECDC8[0].f00;
                    }
                } else {
                    local_8g -= 30;
                    if (local_8g < 30) {
                        if (!local_8g) {
                            D_00BF757A = 0;
                            D_00BF7579 = D_00BF757A;
                            D_00BF7578 = D_00BF7579;
                            func_005BFBD5(0x1000, 30);
                        }
                        if (local_8g == 29) {
                            D_00BEE214 |= 7;
                            for (local_10e = 4; local_10e < 10; local_10e++) {
                                if (!(D_00A558AC & 1 << local_10e)) {
                                    D_00BD2828[local_10e].f25 |= 4;
                                }
                            }
                        }
                        if (local_8g == 28) {
                            func_005BE3F7();
                        }
                    } else {
                        local_8g -= 30;
                        if (local_8g < 25) {
                            if (!local_8g) {
                                local_1Ck = func_005BEBC0((int)func_00480D01) * 32 + (int)&D_00BECDC8[0].f00;
                                local_4i = 20;
                                func_004833EC(local_4i, 1, 693, 722);
                            }
                        } else {
                            local_8g -= 25;
                            if (local_8g < 5) {
                            } else {
                                local_8g -= 5;
                                if (local_8g < 5) {
                                    if (!local_8g) {
                                        func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047AB20, 1);
                                        D_00A76A74 ^= 1;
                                    }
                                } else {
                                    local_8g -= 5;
                                    if (local_8g < 49) {
                                    } else {
                                        local_8g -= 49;
                                        if (local_8g < 0) {
                                        } else {
                                            local_8g = local_8g;
                                            if (local_8g < 32) {
                                                if (!local_8g) {
                                                    func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047C703, 2);
                                                    D_00A76A74 ^= 1;
                                                    local_4i = 20;
                                                    func_004833EC(local_4i, 2, 695, 0);
                                                    func_0073BF7B(689, 0);
                                                }
                                            } else {
                                                local_8g -= 32;
                                                if (local_8g < 27) {
                                                    if (!local_8g) {
                                                        local_1Ck = func_005BEBC0((int)func_0048132F) * 32 + (int)&D_00BECDC8[0].f00;
                                                    }
                                                } else {
                                                    local_8g -= 27;
                                                    if (local_8g < 33) {
                                                        if (!local_8g) {
                                                            func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047CB1E, 3);
                                                            D_00A76A74 ^= 1;
                                                            local_4i = 5;
                                                            func_004833EC(local_4i, 3, 697, 723);
                                                            func_0073BF7B(692, 1);
                                                        }
                                                    } else {
                                                        local_8g -= 33;
                                                        if (local_8g < 11) {
                                                        } else {
                                                            local_8g -= 11;
                                                            if (local_8g < 34) {
                                                                if (!local_8g) {
                                                                    func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047D8E6, 4);
                                                                    D_00A76A74 ^= 1;
                                                                    local_4i = 35;
                                                                    func_004833EC(local_4i, 4, 699, 0);
                                                                    func_0073BF7B(694, 2);
                                                                }
                                                            } else {
                                                                local_8g -= 34;
                                                                if (local_8g < 30) {
                                                                    if (!local_8g) {
                                                                        local_1Ck = func_005BEBC0((int)func_0048136B) * 32 + (int)&D_00BECDC8[0].f00;
                                                                    }
                                                                } else {
                                                                    local_8g -= 30;
                                                                    if (local_8g < 0) {
                                                                    } else {
                                                                        local_8g = local_8g;
                                                                        if (local_8g < 35) {
                                                                            if (!local_8g) {
                                                                                func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047DCDA, 5);
                                                                                D_00A76A74 ^= 1;
                                                                                local_4i = 0;
                                                                                func_004833EC(local_4i, 5, 701, 0);
                                                                                func_0073BF7B(696, 3);
                                                                            }
                                                                        } else {
                                                                            local_8g -= 35;
                                                                            if (local_8g < 16) {
                                                                            } else {
                                                                                local_8g -= 16;
                                                                                if (local_8g < 5) {
                                                                                    if (!local_8g) {
                                                                                        func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047DFCE, 6);
                                                                                        D_00A76A74 ^= 1;
                                                                                        local_4i = 0;
                                                                                        func_004833EC(local_4i, 6, 703, 0);
                                                                                        func_0073BF7B(698, 4);
                                                                                    }
                                                                                } else {
                                                                                    local_8g -= 5;
                                                                                    if (local_8g < 37) {
                                                                                        if (!local_8g) {
                                                                                            local_1Ck = func_005BEBC0((int)func_00481736) * 32 + (int)&D_00BECDC8[0].f00;
                                                                                        }
                                                                                    } else {
                                                                                        local_8g -= 37;
                                                                                        if (local_8g < 6) {
                                                                                            if (!local_8g) {
                                                                                                func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047E2D7, 7);
                                                                                                D_00A76A74 ^= 1;
                                                                                                local_4i = 0;
                                                                                                func_004833EC(local_4i, 7, 705, 724);
                                                                                                func_0073BF7B(700, 5);
                                                                                            }
                                                                                        } else {
                                                                                            local_8g -= 6;
                                                                                            if (local_8g < 58) {
                                                                                            } else {
                                                                                                local_8g -= 58;
                                                                                                if (local_8g < 7) {
                                                                                                    if (!local_8g) {
                                                                                                        func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047EB02, 8);
                                                                                                        D_00A76A74 ^= 1;
                                                                                                        local_4i = 10;
                                                                                                        func_004833EC(local_4i, 8, 707, 0);
                                                                                                        func_0073BF7B(702, 6);
                                                                                                    }
                                                                                                } else {
                                                                                                    local_8g -= 7;
                                                                                                    if (local_8g < 36) {
                                                                                                        if (!local_8g) {
                                                                                                            local_1Ck = func_005BEBC0((int)func_00481ACA) * 32 + (int)&D_00BECDC8[0].f00;
                                                                                                        }
                                                                                                    } else {
                                                                                                        local_8g -= 36;
                                                                                                        if (local_8g < 8) {
                                                                                                            if (!local_8g) {
                                                                                                                func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047EF10, 9);
                                                                                                                D_00A76A74 ^= 1;
                                                                                                                local_4i = 0;
                                                                                                                func_004833EC(local_4i, 9, 709, 0);
                                                                                                                func_0073BF7B(724, 7);
                                                                                                            }
                                                                                                        } else {
                                                                                                            local_8g -= 8;
                                                                                                            if (local_8g < 108) {
                                                                                                                if (!local_8g) {
                                                                                                                    local_1Ck = func_005BEBC0((int)func_00482150) * 32 + (int)&D_00BECDC8[0].f00;
                                                                                                                }
                                                                                                            } else {
                                                                                                                local_8g -= 108;
                                                                                                                if (local_8g < 0) {
                                                                                                                } else {
                                                                                                                    local_8g = local_8g;
                                                                                                                    if (local_8g < 0) {
                                                                                                                    } else {
                                                                                                                        local_8g = local_8g;
                                                                                                                        if (local_8g < 9) {
                                                                                                                            if (!local_8g) {
                                                                                                                                func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047FAED, 10);
                                                                                                                                D_00A76A74 ^= 1;
                                                                                                                                local_4i = 15;
                                                                                                                                func_004833EC(local_4i, 10, 711, 0);
                                                                                                                                func_0073BF7B(706, 8);
                                                                                                                            }
                                                                                                                        } else {
                                                                                                                            local_8g -= 9;
                                                                                                                            if (local_8g < 57) {
                                                                                                                                if (!local_8g) {
                                                                                                                                    local_1Ck = func_005BEBC0((int)func_004821B5) * 32 + (int)&D_00BECDC8[0].f00;
                                                                                                                                }
                                                                                                                            } else {
                                                                                                                                local_8g -= 57;
                                                                                                                                if (local_8g < 0) {
                                                                                                                                } else {
                                                                                                                                    local_8g = local_8g;
                                                                                                                                    if (local_8g < 0) {
                                                                                                                                    } else {
                                                                                                                                        local_8g = local_8g;
                                                                                                                                        if (local_8g < 10) {
                                                                                                                                            if (!local_8g) {
                                                                                                                                                func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_0047FF32, 11);
                                                                                                                                                D_00A76A74 ^= 1;
                                                                                                                                                local_4i = 20;
                                                                                                                                                func_004833EC(local_4i, 11, 713, 0);
                                                                                                                                                func_0073BF7B(708, 9);
                                                                                                                                            }
                                                                                                                                        } else {
                                                                                                                                            local_8g -= 10;
                                                                                                                                            if (local_8g < 51) {
                                                                                                                                            } else {
                                                                                                                                                local_8g -= 51;
                                                                                                                                                if (local_8g < 0) {
                                                                                                                                                } else {
                                                                                                                                                    local_8g = local_8g;
                                                                                                                                                    if (local_8g < 11) {
                                                                                                                                                        if (!local_8g) {
                                                                                                                                                            func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_004802BE, 12);
                                                                                                                                                            D_00A76A74 ^= 1;
                                                                                                                                                            local_4i = 30;
                                                                                                                                                            func_004833EC(local_4i, 12, 715, 0);
                                                                                                                                                            func_0073BF7B(710, 10);
                                                                                                                                                        }
                                                                                                                                                    } else {
                                                                                                                                                        local_8g -= 11;
                                                                                                                                                        if (local_8g < 60) {
                                                                                                                                                        } else {
                                                                                                                                                            local_8g -= 60;
                                                                                                                                                            if (local_8g < 15) {
                                                                                                                                                                if (!local_8g) {
                                                                                                                                                                    func_005BFF63(34, 64, 13);
                                                                                                                                                                    func_0073BF7B(712, 11);
                                                                                                                                                                }
                                                                                                                                                            } else {
                                                                                                                                                                local_8g -= 15;
                                                                                                                                                                if (local_8g < 15) {
                                                                                                                                                                } else {
                                                                                                                                                                    local_8g -= 15;
                                                                                                                                                                    if (local_8g < 15) {
                                                                                                                                                                    } else {
                                                                                                                                                                        local_8g -= 15;
                                                                                                                                                                        if (local_8g < 48) {
                                                                                                                                                                            if (!local_8g) {
                                                                                                                                                                                func_0047A957((S_0047A957_8 *)(D_00A76A74 * 132 + (int)D_00A4A160), (int)func_004806E6, 13);
                                                                                                                                                                                D_00A76A74 ^= 1;
                                                                                                                                                                                local_4i = 5;
                                                                                                                                                                                func_004833EC(local_4i, 14, 720, 721);
                                                                                                                                                                                func_0073BF7B(714, 12);
                                                                                                                                                                            }
                                                                                                                                                                        } else {
                                                                                                                                                                            local_8g -= 48;
                                                                                                                                                                            if (local_8g < 18) {
                                                                                                                                                                            } else {
                                                                                                                                                                                local_8g -= 18;
                                                                                                                                                                                if (local_8g < 54) {
                                                                                                                                                                                } else {
                                                                                                                                                                                    local_8g -= 54;
                                                                                                                                                                                    if (local_8g < 10) {
                                                                                                                                                                                    } else {
                                                                                                                                                                                        local_8g -= 10;
                                                                                                                                                                                        if (local_8g < 5) {
                                                                                                                                                                                        } else {
                                                                                                                                                                                            local_8g -= 5;
                                                                                                                                                                                            if (local_8g < 5) {
                                                                                                                                                                                            } else {
                                                                                                                                                                                                local_8g -= 5;
                                                                                                                                                                                                if (local_8g < 5) {
                                                                                                                                                                                                } else {
                                                                                                                                                                                                    local_8g -= 5;
                                                                                                                                                                                                    if (local_8g < 10) {
                                                                                                                                                                                                        if (!local_8g) {
                                                                                                                                                                                                            D_00BF757C = 0;
                                                                                                                                                                                                            D_00BEE214 &= 0xf8;
                                                                                                                                                                                                            for (local_10e = 4; local_10e < 10; local_10e++) {
                                                                                                                                                                                                                if (!(D_00A558AC & 1 << local_10e)) {
                                                                                                                                                                                                                    D_00BD2828[local_10e].f25 = D_00BD2828[local_10e].f25 & ~0x4 | D_00A558B8[local_10e] & 4;
                                                                                                                                                                                                                }
                                                                                                                                                                                                            }
                                                                                                                                                                                                            local_1Ck = func_005BEBC0((int)func_00482550) * 32 + (int)&D_00BECDC8[0].f00;
                                                                                                                                                                                                        }
                                                                                                                                                                                                    } else {
                                                                                                                                                                                                        local_8g -= 10;
                                                                                                                                                                                                        if (local_8g < 10) {
                                                                                                                                                                                                        } else {
                                                                                                                                                                                                            local_8g -= 10;
                                                                                                                                                                                                            if (local_8g < 10) {
                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                local_8g -= 10;
                                                                                                                                                                                                                if (local_8g < 45) {
                                                                                                                                                                                                                    if (local_8g == 10) {
                                                                                                                                                                                                                        func_005BFF63(34, 64, 15);
                                                                                                                                                                                                                        func_0073BF7B(716, 13);
                                                                                                                                                                                                                    }
                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                    local_8g -= 45;
                                                                                                                                                                                                                    if (local_8g < 15) {
                                                                                                                                                                                                                        if (local_8g == 13) {
                                                                                                                                                                                                                            func_005BE3F7();
                                                                                                                                                                                                                        }
                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                        func_005BED02((int)func_005C182C);
                                                                                                                                                                                                                        D_00BEE214 = 0;
                                                                                                                                                                                                                        local_Cg->f00 = 0xffff;
                                                                                                                                                                                                                        func_004766E0();
                                                                                                                                                                                                                        if (D_007EB374 >= 0) {
                                                                                                                                                                                                                            func_00429868(D_007EB374);
                                                                                                                                                                                                                            D_007EB374 = -1;
                                                                                                                                                                                                                        }
                                                                                                                                                                                                                        func_0073BF7B(719, 14);
                                                                                                                                                                                                                        func_0073BF7B(728, 15);
                                                                                                                                                                                                                    }
                                                                                                                                                                                                                }
                                                                                                                                                                                                            }
                                                                                                                                                                                                        }
                                                                                                                                                                                                    }
                                                                                                                                                                                                }
                                                                                                                                                                                            }
                                                                                                                                                                                        }
                                                                                                                                                                                    }
                                                                                                                                                                                }
                                                                                                                                                                            }
                                                                                                                                                                        }
                                                                                                                                                                    }
                                                                                                                                                                }
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                        }
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        local_Cg->f02++;
    }
}

/* @draft 0x00478CD7 ff7 func_00478CD7 */
void func_00478CD7(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    S_00478CD7_m4 *local_4i;

    local_4i = (S_00478CD7_m4 *)(func_005BEBC0((int)func_00478D26) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    local_4i->f08 = arg2;
    local_4i->f0A = arg3;
}

/* @draft 0x00478D26 ff7 func_00478D26 */
void func_00478D26(void)
{
    int local_10i;
    S_00478D26_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_00478D26_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_8e = local_Cd->f02;
        if (local_8e < local_Cd->f06) {
            local_10i = (local_8e << 12) / local_Cd->f06;
            local_4i = local_Cd->f04 * local_10i >> 12;
        } else {
            local_8e -= local_Cd->f06;
            if (local_8e < local_Cd->f08) {
                local_4i = local_Cd->f04;
            } else {
                local_8e -= local_Cd->f08;
                if (local_8e < local_Cd->f0A) {
                    local_10i = (local_8e << 12) / local_Cd->f0A;
                    local_4i = local_Cd->f04 * (0x1000 - local_10i) >> 12;
                } else {
                    local_Cd->f00 = 0xffff;
                    D_00BEE208 = 0;
                    return;
                }
            }
        }
        D_00BEE208 = local_Cd->f02 & 1 ? local_4i : -local_4i;
        local_Cd->f02++;
    }
}

/* The surface at D_007EB6C4: 17 rings of 32 points, one record of 30 words for each quad between two
 * rings, then a colour for each ring. */
struct RingMesh {
    /* 0x00000 */ s16 points[17][32][4];
    /* 0x01100 */ int prims[16][32][30];
    /* 0x10100 */ int colors[17];
};

/* WHAT IT DOES: Draws a round surface that changes its shape and colours.
 * HOW: The first frame builds the mesh. For 10 frames and then for 30 more the three values that shape the
 *      mesh move from one set to the next. All 16 rings of 32 quads are drawn with the colours of their
 *      rings, from one of two sets of packets. After that a circle is projected for 30 frames, and the task
 *      waits 40 more and ends.
 * Entry: nothing. Exit: nothing; the task is ended or its frame count goes up. */
/* @implements 0x00478E4F ff7 func_00478E4F */
void func_00478E4F(void)
{
    int local_2C;
    S_00441CD3_m80 *local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    S_00478E4F_m18 *local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    S_00478E4F_m8 *local_8h;
    int local_4i;

    local_8h = (S_00478E4F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A760E0 & 1)) {
        D_00A760E0 |= 1;
        D_00A55804 = (P_00A55804 *)func_00660AC0(0);
    }
    if (!local_8h->f02) {
        func_00479349();
        func_004794FC();
        local_8h->f02++;
    } else {
        local_4i = local_8h->f02;
        if (local_4i < 40) {
            if (local_4i < 10) {
                local_10a = (local_4i << 12) / 10;
                if (!D_00DB2454) {
                    local_10a = func_00477DDF(local_10a, 767);
                    local_2C = (local_10a * -32 >> 12) + 128;
                    local_Cj = (local_10a * -96 >> 12) + 128;
                    func_0047993A(local_10a * 1000 >> 12, local_2C, local_Cj);
                }
            } else {
                local_10a = (local_4i - 10 << 12) / 30;
                if (!D_00DB2454) {
                    local_10a = func_00477DDF(local_10a, 0);
                    local_2C = (local_10a * -96 >> 12) + 96;
                    local_Cj = (local_10a * -32 >> 12) + 32;
                    func_0047993A((local_10a * 500 >> 12) + 1000, local_2C, local_Cj);
                }
            }
            func_00663133((S_00663133_8 *)D_00A557D8);
            func_006631C7((S_00660E0B_8 *)D_00A557D8);
            func_00666D6A(15, 4, func_00429924(D_007EB374));
            func_00666D40();
            for (local_14p = 0; local_14p < 16; local_14p++) {
                for (local_1Ch = 0; local_1Ch < 32; local_1Ch++) {
                    local_18b = (S_00478E4F_m18 *)(((RingMesh *)D_007EB6C4)->prims[local_14p][local_1Ch]);
                    D_00A55804->f18 = func_0066767F(local_18b->f00, local_18b->f04, local_18b->f08, local_18b->f0C, (int)D_00A55804 + 28, (int *)((int)D_00A55804 + 32));
                    if (!(D_00A55804->f20 & 0x60000)) {
                        *(int *)((char *)local_18b + D_00A76AA0 * 52 + 32) = *(int *)((char *)D_007EB6C4 + local_14p * 4 + 0x10100);
                        *(int *)((char *)local_18b + D_00A76AA0 * 52 + 20) = *(int *)((char *)local_18b + D_00A76AA0 * 52 + 32);
                        *(int *)((char *)local_18b + D_00A76AA0 * 52 + 56) = *(int *)((char *)D_007EB6C4 + local_14p * 4 + 0x10104);
                        *(int *)((char *)local_18b + D_00A76AA0 * 52 + 44) = *(int *)((char *)local_18b + D_00A76AA0 * 52 + 56);
                        func_00669EEE((S_00669EEE_m64 *)((int)local_18b + D_00A76AA0 * 52 + 16));
                    }
                }
            }
            D_00A76AA0 ^= 1;
        } else {
            local_4i -= 40;
            if (local_4i < 30) {
                local_28h = func_00666D07();
                D_00A55804->f12 = 0;
                D_00A55804->f0A = 0;
                D_00A55804->f04 = 0;
                D_00A55804->f02 = 0;
                D_00A55804->f00 = 0;
                func_00663133((S_00663133_8 *)D_00A557D8);
                func_006631C7((S_00660E0B_8 *)D_00A557D8);
                func_00666D40();
                for (local_14p = 0; local_14p < 32; local_14p++) {
                    local_20g = (local_14p << 12) / 32;
                    local_24f = (local_14p + 1 << 12) / 32;
                    D_00A55804->f08 = func_00661FF8(local_20g) * 0x11d0 >> 12;
                    D_00A55804->f0C = func_00661FBD(local_20g) * 0x11d0 >> 12;
                    D_00A55804->f10 = func_00661FF8(local_24f) * 0x11d0 >> 12;
                    D_00A55804->f14 = func_00661FBD(local_24f) * 0x11d0 >> 12;
                    func_006678B3((P_00A9D7E0 *)D_00A55804, (P_00A488B4 *)((int)D_00A55804 + 8), (P_00A488B4 *)((int)D_00A55804 + 16), (int)D_00A55804 + 28, (int *)((int)D_00A55804 + 32));
                    if (!(D_00A55804->f20 & 0x60000)) {
                        local_28h->f00 = 0x4000000;
                        local_28h->f04 = 0x20000000;
                    }
                }
                D_00BEC990 = (S_0044246C_m50 *)local_28h;
            } else {
                local_4i -= 10;
                if (local_4i < 30) {
                } else {
                    local_4i -= 30;
                    if (local_4i < 30) {
                    } else {
                        local_8h->f00 = 0xffff;
                        return;
                    }
                }
            }
        }
        if (!D_00DB2454) {
            local_8h->f02++;
        }
    }
}

/* @draft 0x00479349 ff7 func_00479349 */
void func_00479349(void)
{
    int local_20m[8];

    D_007EB708 = D_0099C3FC;
    D_007EB70A = D_0099C400;
    D_007EB6F8 = D_00A4A2E0;
    D_007EB6E8 = D_007EB6F8;
    if (D_00A76A6A) {
        D_007EB702 = D_00A4A2FA;
    } else {
        D_007EB702 = -D_00A4A2FA;
    }
    func_00661945((S_005D2B8F_C *)D_007EB6C8, (char *)&D_007EB6E8, (S_00660E0B_8 *)(int)local_20m);
    func_004793D3((S_00663133_8 *)(int)local_20m, (S_004793D3_C *)&D_007EB708);
}

/* @draft 0x004793D3 ff7 func_004793D3 */
void func_004793D3(S_00663133_8 *arg0, S_004793D3_C *arg1)
{
    S_00428FFC_mC *local_8a;
    S_004A9F41_m10 *local_4i;

    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)arg0);
    if (D_0099F688 && *(int *)D_0099F688) {
        local_8a = (S_00428FFC_mC *)*(int *)D_0099F688;
        local_4i = func_0042989E();
        if (local_4i) {
            local_4i->f00 = 1;
            local_4i->f04 = func_005E37AE(1, local_8a);
            func_006612A9(arg0, (S_006612A9_C *)((int)local_4i + 136));
            local_4i->fC8 = 1;
            local_4i->fCC = 14;
            local_4i->fD0 = 1;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_007EB374 = local_4i->f114;
        }
    }
}

/* WHAT IT DOES: Builds the mesh of the round surface: the quads of 16 rings and the points of 17.
 * HOW: Each quad gets the addresses of its four points, texture coordinates from a circle that grows with
 *      the ring, and its colours, which are darker in the last ring. It is done for both sets of packets.
 *      The points lie on circles in one plane.
 * Entry: nothing. Exit: nothing; the mesh is filled in. */
/* @implements 0x004794FC ff7 func_004794FC */
void func_004794FC(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_004794FC_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    for (local_Ch = 0; local_Ch < 16; local_Ch++) {
        local_4i = local_Ch * 6;
        local_8g = local_4i + 6 < 96 ? local_4i + 6 : 95;
        for (local_14e = 0; local_14e < 32; local_14e++) {
            local_10c = (S_004794FC_m10 *)(((RingMesh *)D_007EB6C4)->prims[local_Ch][local_14e]);
            local_10c->f00 = (int)D_007EB6C4 + local_Ch * 256 + local_14e * 8;
            local_10c->f04 = (int)D_007EB6C4 + local_Ch * 256 + (local_14e + 1) % 32 * 8;
            local_10c->f08 = (int)D_007EB6C4 + (local_Ch + 1) * 256 + local_14e * 8;
            local_10c->f0C = (int)D_007EB6C4 + (local_Ch + 1) * 256 + (local_14e + 1) % 32 * 8;
            local_18g = (local_14e << 12) / 32;
            local_20k = (local_14e + 1 << 12) / 32;
            for (local_1Cl = 0; local_1Cl < 2; local_1Cl++) {
                *(int *)((char *)local_10c + local_1Cl * 52 + 16) = 0xc000000;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 28) = (local_4i * func_00661FF8(local_18g) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 29) = (local_4i * func_00661FBD(local_18g) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 40) = (local_4i * func_00661FF8(local_20k) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 41) = (local_4i * func_00661FBD(local_20k) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 52) = (local_8g * func_00661FF8(local_18g) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 53) = (local_8g * func_00661FBD(local_18g) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 64) = (local_8g * func_00661FF8(local_20k) >> 12) + 96;
                *(u8 *)((char *)local_10c + local_1Cl * 52 + 65) = (local_8g * func_00661FBD(local_20k) >> 12) + 96;
                *(s16 *)((char *)local_10c + local_1Cl * 52 + 42) = 333;
                if (local_Ch < 15) {
                    *(int *)((char *)local_10c + local_1Cl * 52 + 20) = 0x3c808080;
                    *(int *)((char *)local_10c + local_1Cl * 52 + 32) = 0x3c808080;
                    *(int *)((char *)local_10c + local_1Cl * 52 + 44) = 0x3c808080;
                    *(int *)((char *)local_10c + local_1Cl * 52 + 56) = 0x3c808080;
                } else {
                    *(int *)((char *)local_10c + local_1Cl * 52 + 20) = 0x3c202020;
                    *(int *)((char *)local_10c + local_1Cl * 52 + 32) = 0x3c202020;
                    *(int *)((char *)local_10c + local_1Cl * 52 + 44) = 0x3c202020;
                    *(int *)((char *)local_10c + local_1Cl * 52 + 56) = 0x3c202020;
                }
            }
        }
    }
    for (local_Ch = 0; local_Ch < 17; local_Ch++) {
        local_4i = local_Ch < 16 ? local_Ch * 6 * 48 : 0x11d0;
        for (local_14e = 0; local_14e < 32; local_14e++) {
            local_18g = (local_14e << 12) / 32;
            *(s16 *)((char *)D_007EB6C4 + local_Ch * 256 + local_14e * 8) = local_4i * func_00661FF8(local_18g) >> 12;
            *(s16 *)((char *)D_007EB6C4 + local_Ch * 256 + local_14e * 8 + 2) = 0;
            *(s16 *)((char *)D_007EB6C4 + local_Ch * 256 + local_14e * 8 + 4) = -local_4i * func_00661FBD(local_18g) >> 12;
        }
        *(int *)((char *)D_007EB6C4 + local_Ch * 4 + 0x10100) = 0x3c808080;
    }
}

/* @draft 0x0047993A ff7 func_0047993A */
void func_0047993A(int arg0, int arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_8f = (arg0 << 12) / 0x9c4;
    for (local_Cf = 0; local_Cf < 16; local_Cf++) {
        local_14i = (local_Cf << 12) / 15;
        local_14i = func_00477DDF(local_14i, -0x3ff);
        for (local_10d = 0; local_10d < 32; local_10d++) {
            *(s16 *)((char *)D_007EB6C4 + local_Cf * 256 + local_10d * 8 + 2) = arg0 * (0x1000 - local_14i) >> 12;
        }
        local_4i = arg1 + ((arg2 - arg1) * (local_8f * local_14i >> 12) >> 12);
        *(int *)((char *)D_007EB6C4 + local_Cf * 4 + 0x10100) = local_4i | 0x3c000000 | local_4i * 256 | local_4i << 16;
    }
}

/* @draft 0x00479A22 ff7 func_00479A22 */
void func_00479A22(void)
{
    int local_20h;
    int unused_1Ce[2];
    int local_14d;
    int local_10c;
    int local_Ch;
    S_00479A22_m8 *local_8g;
    int local_4i;

    local_8g = (S_00479A22_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A76A44 & 1)) {
        D_00A76A44 |= 1;
        D_00A4A30C = (P_009E5084 *)func_00660AC0(0);
    }
    D_007EB710 = 0;
    func_00662E1F(0, 0, 0);
    local_4i = local_8g->f02;
    if (local_4i < 30) {
        D_00A4A30C->f04 = 0;
        D_00A4A30C->f00 = 0;
        D_00A4A30C->f02 = local_8g->f02 * 32;
        func_00662598(D_00A4A30C, (S_005D2B8F_C *)((int)D_00A4A30C + 38));
        D_00A4A30C->f40 = 0;
        D_00A4A30C->f3C = 0;
        D_00A4A30C->f38 = 0;
        func_00661945((S_005D2B8F_C *)D_00A557D8, (char *)((int)D_00A4A30C + 38), (S_00660E0B_8 *)((int)D_00A4A30C + 38));
        local_14d = (local_4i << 12) / 30;
        D_007EB728 = local_14d << 13 >> 12;
        func_00661945((S_005D2B8F_C *)((int)D_00A4A30C + 38), "R/", (S_00660E0B_8 *)((int)D_00A4A30C + 8));
        func_00663133((S_00663133_8 *)((int)D_00A4A30C + 8));
        func_006631C7((S_00660E0B_8 *)((int)D_00A4A30C + 8));
        D_007EB71A = 0;
        D_007EB710 = func_00688905(15, D_00A76A78);
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EB710, D_00BD27D8 + 112, 12, D_00BEC990);
    } else {
        local_4i -= 30;
        if (local_4i < 28) {
            D_00A4A30C->f04 = 0;
            D_00A4A30C->f00 = 0;
            D_00A4A30C->f02 = local_8g->f02 * 32;
            func_00662598(D_00A4A30C, (S_005D2B8F_C *)((int)D_00A4A30C + 38));
            D_00A4A30C->f40 = 0;
            D_00A4A30C->f3C = 0;
            D_00A4A30C->f38 = 0;
            func_00661945((S_005D2B8F_C *)D_00A557D8, (char *)((int)D_00A4A30C + 38), (S_00660E0B_8 *)((int)D_00A4A30C + 38));
            if (local_4i < 18) {
            } else {
                local_4i -= 18;
                local_14d = (local_4i << 12) / 10;
                D_007EB71A = local_14d;
                func_00662E1F(0, 0, 0);
            }
            D_00A4A2D0 = (float)(0x3e80 - local_8g->f02 * 500 % 0x3e80);
            if (D_00A4A2D0 < 8000.0f) {
                local_20h = 0;
            } else {
                D_00A4A2D0 -= 8000.0f;
                local_20h = 1;
            }
            D_007EB728 = 0x1000;
            func_00661945((S_005D2B8F_C *)((int)D_00A4A30C + 38), "R/", (S_00660E0B_8 *)((int)D_00A4A30C + 8));
            func_00663133((S_00663133_8 *)((int)D_00A4A30C + 8));
            func_006631C7((S_00660E0B_8 *)((int)D_00A4A30C + 8));
            for (local_10c = 0; local_10c < 3; local_10c++) {
                D_007EB710 = func_00688905(15, D_00A76A78);
                func_005D1A8B(0, *(int *)&D_00A4A2D0, 0);
                if (local_20h) {
                    func_005D1AD4(2, 0x3f7b0000);
                } else {
                    func_005D1AD4(1, 0);
                }
                D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EB710, local_Ch, 0, D_00BEC990);
                D_00A4A2D0 -= 8000.0f;
                local_20h ^= 1;
            }
        } else {
            local_8g->f00 = 0xffff;
            return;
        }
    }
    if (!D_00DB2454) {
        local_8g->f02++;
    }
}

/* @draft 0x00479E1A ff7 func_00479E1A */
void func_00479E1A(void)
{
    int local_20k;
    S_00479E1A_m1C *local_1Cl;
    int local_18g;
    int local_14e;
    S_00479E1A_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_10c = (S_00479E1A_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8g = local_10c->f02;
    if (local_8g < 10) {
        local_18g = 0x700;
    } else {
        local_8g -= 10;
        if (local_8g < 30) {
            local_14e = (local_8g << 12) / 30;
            local_18g = (0x1000 - local_14e) * 0x700 >> 12;
        } else {
            local_10c->f00 = 0xffff;
            return;
        }
    }
    D_00A76AA4 += local_18g;
    while (local_18g >= 256) {
        local_1Cl = (S_00479E1A_m1C *)(func_005BEBC0((int)func_0047A0CA) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Cl->f00 = (rand() & 1) + 1;
        local_4i = rand() & 0x7ff;
        local_Ch = rand() & 0xfff;
        local_Ch = (func_00477DDF(local_Ch, 511) * 0x800 >> 12) + 0x800;
        local_Ch = local_Ch * 0x1200 >> 12;
        local_1Cl->f04 = func_00661FF8(local_4i) * local_Ch >> 12;
        local_1Cl->f06 = func_0047A036(local_Ch);
        local_1Cl->f08 = func_00661FBD(local_4i) * local_Ch >> 12;
        local_1Cl->f0C = local_1Cl->f04 * 64 >> 12;
        if (0) {
            local_20k = 300;
        } else {
            local_20k = rand() % 100 + 200;
        }
        local_1Cl->f0E = -local_20k;
        local_1Cl->f10 = local_1Cl->f08 * 64 >> 12;
        local_1Cl->f1E = (local_10c->f04 + 0x1200) * 189 / 0x2400;
        local_1Cl->f1F = (local_10c->f08 + 0x1200) * 189 / 0x2400;
        local_18g -= 256;
    }
    local_10c->f02++;
}

/* @draft 0x0047A036 ff7 func_0047A036 */
int func_0047A036(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    arg0 /= 48;
    if (arg0 / 6 < 16) {
        local_8 = *(s16 *)((char *)D_007EB6C4 + (arg0 / 6) * 256 + 2);
        local_Cb = *(s16 *)((char *)D_007EB6C4 + (arg0 / 6 + 1) * 256 + 2);
        local_4i = (arg0 % 6 << 12) / 6;
        return local_8 + ((local_Cb - local_8) * local_4i >> 12);
    }
    return 0;
}

/* @draft 0x0047A0CA ff7 func_0047A0CA */
void func_0047A0CA(void)
{
    float local_20k;
    float local_1Cl;
    S_0047A0CA_m18 *local_18g;
    int local_14e;
    int local_10c;
    S_0047A0CA_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_0047A0CA_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A36C & 1)) {
        D_00A4A36C |= 1;
        D_00A4A280 = func_00660AC0(0);
    }
    local_18g = (S_0047A0CA_m18 *)func_00666D07();
    local_8g = local_Ch->f02;
    if (local_8g < 5) {
        local_18g->f04 = 0x2c808080;
        local_18g->f10 = (int)D_00808080;
        local_18g->f1C = (int)D_00808080;
        local_18g->f28 = (int)D_00808080;
    } else {
        local_8g -= 5;
        if (local_8g < 5) {
            local_14e = (local_8g << 12) / 5;
            local_10c = (0x1000 - local_14e) * 128 >> 12;
            local_18g->f04 = local_10c | 0x2c000000 | local_10c * 256 | local_10c << 16;
            local_18g->f10 = local_10c | local_10c * 256 | local_10c << 16;
            local_18g->f1C = local_10c | local_10c * 256 | local_10c << 16;
            local_18g->f28 = local_10c | local_10c * 256 | local_10c << 16;
        } else {
            local_Ch->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)D_00A557D8);
    func_006631C7((S_00660E0B_8 *)D_00A557D8);
    D_00A4A280->f00 = func_00662D3E((P_009E5084 *)((int)local_Ch + 4), (S_004A9F41_10 *)((int)local_18g + 8), (P_00A21A58 *)((int)D_00A4A280 + 4), (int *)((int)D_00A4A280 + 8));
    if (!(D_00A4A280->f08 & 0x60000)) {
        local_4i = local_Ch->f00;
        local_18g->f00 = 0x9000000;
        local_18g->f20 = local_18g->f08;
        local_18g->f2C = local_18g->f20 + local_4i;
        local_18g->f14 = local_18g->f2C;
        local_18g->f16 = local_18g->f0A;
        local_18g->f2E = local_18g->f16 + local_4i;
        local_18g->f22 = local_18g->f2E;
        local_18g->f24 = local_Ch->f1E;
        local_18g->f0C = local_18g->f24;
        local_18g->f30 = local_18g->f0C + local_4i;
        local_18g->f18 = local_18g->f30;
        local_18g->f19 = local_Ch->f1F;
        local_18g->f0D = local_18g->f19;
        local_18g->f31 = local_18g->f0D + local_4i;
        local_18g->f25 = local_18g->f31;
        local_18g->f1A = 301;
        *(u8 *)((char *)local_18g + 7) = 60;
        local_20k = func_00660AE7();
        local_1Cl = func_00660AF4();
        func_00666A17(*(int *)&local_20k, *(int *)&local_1Cl, *(int *)&local_20k, *(int *)&local_1Cl, *(int *)&local_20k, *(int *)&local_1Cl, *(int *)&local_20k, *(int *)&local_1Cl);
        func_00666D6A(15, 4, func_00429924(D_007EB374));
        func_00669EEE((S_00669EEE_m64 *)local_18g);
    }
    if (!D_00DB2454) {
        local_Ch->f02++;
        local_Ch->f04 += local_Ch->f0C;
        local_Ch->f06 += local_Ch->f0E;
        local_Ch->f08 += local_Ch->f10;
        local_Ch->f0C = local_Ch->f0C * 0xd00 >> 12;
        local_Ch->f0E = local_Ch->f0E * 0xd00 >> 12;
        local_Ch->f10 = local_Ch->f10 * 0xd00 >> 12;
    }
}

/* @draft 0x0047A452 ff7 func_0047A452 */
void func_0047A452(int arg0)
{
    S_0047A452_m4 *local_4i;

    local_4i = (S_0047A452_m4 *)(func_005BEBC0((int)func_0047A49D) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = arg0;
    local_4i->f0C = rand() & 0xfff;
    D_00A55818[arg0] = (int)local_4i;
}

/* @draft 0x0047A49D ff7 func_0047A49D */
void func_0047A49D(void)
{
    int local_4Cm[8];
    int local_2Ck;
    S_0047A49D_m28 *local_28f;
    int unused_24a[2];
    int local_1Ch;
    int unused_18n;
    int local_14p;
    int local_10a;
    S_0047A49D_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = (S_0047A49D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28f = (S_0047A49D_m28 *)(local_Cj->f00 * 0x1aec + (int)&D_00BD2828[0].f00);
    if (!(D_00A4A314 & 1)) {
        D_00A4A314 |= 1;
        D_00A4A27C = (P_009E5084 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        D_007EB740 = 0;
        if (D_0099F688) {
            D_007EB740 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
        }
        if (!local_Cj->f02) {
            *(Block8 *)((char *)local_Cj + 4) = *(Block8 *)((char *)local_28f + 358);
            local_Cj->f1C = local_28f->f25;
            local_28f->f25 |= 0x10;
            func_00429328(local_Cj->f00, local_28f->f2B, (S_00663133_8 *)(int)local_4Cm);
            func_005D2E41((S_005D2E41_8 *)(int)local_4Cm, (P_00BADF18 *)D_00A4A27C);
            local_Cj->f10 = local_Cj->f06 - D_00A4A27C->f02;
        }
        if (!(D_00A4A290 & 1 << local_Cj->f00)) {
            local_10a = local_Cj->f0C;
            local_2Ck = local_Cj->f10;
        } else {
            local_10a = *(s16 *)((char *)D_00A55818[D_00A4A378[local_Cj->f00]] + 12);
            local_2Ck = *(s16 *)((char *)D_00A55818[D_00A4A378[local_Cj->f00]] + 16);
        }
        local_4i = local_Cj->f02;
        if (local_4i < 39) {
            local_14p = local_28f->f166 - *(int *)&D_00A4A2F2;
            local_1Ch = local_28f->f16A - D_00A4A2FA;
            local_8h = func_006631F6(local_14p * local_14p + local_1Ch * local_1Ch) / 48;
            local_28f->f168 = local_Cj->f06 + func_0047A036(local_8h);
            if (!(local_Cj->f1C & 0x10)) {
                D_00A4A27C->f04 = 0;
                D_00A4A27C->f02 = 0;
                D_00A4A27C->f00 = 0;
                func_00662598(D_00A4A27C, (S_005D2B8F_C *)((int)D_00A4A27C + 24));
                if (local_28f->f0C == -1) {
                    D_00A4A27C->f2E = -local_Cj->f06;
                    D_00A4A27C->f2A = D_00A4A27C->f2E;
                    D_00A4A27C->f32 = 0;
                } else {
                    D_00A4A27C->f2A = local_28f->f19A;
                    D_00A4A27C->f2E = -local_Cj->f06;
                    D_00A4A27C->f32 = local_28f->f19E + local_28f->f0C;
                }
                D_00A4A27C->f08 = local_28f->f08;
                D_00A4A27C->f0C = 0;
                D_00A4A27C->f10 = local_28f->f0A;
                func_00662E50((S_005D2B8F_C *)((int)D_00A4A27C + 24), (P_00A97BB4 *)((int)D_00A4A27C + 8));
                func_00661945((S_005D2B8F_C *)((int)local_28f + 320), (char *)((int)D_00A4A27C + 24), (S_00660E0B_8 *)((int)D_00A4A27C + 24));
                func_00663133((S_00663133_8 *)((int)D_00A4A27C + 24));
                func_006631C7((S_00660E0B_8 *)((int)D_00A4A27C + 24));
                D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EB740, D_00BD27D8 + 0x406c, 0, D_00BEC990);
            }
        } else {
            local_4i -= 39;
            if (local_4i < 30) {
                if (!local_4i) {
                    local_Cj->f0E = 0;
                }
                local_28f->f168 += local_Cj->f0E;
                if (local_28f->f168 > 0x61a8) {
                    local_28f->f168 = 0x61a8;
                }
                local_Cj->f0E += 50;
            } else {
                local_4i -= 30;
                if (local_4i < 955) {
                    local_28f->f168 = local_2Ck + (func_00661FF8(local_10a + local_4i * 128) * 50 >> 12);
                } else {
                    local_4i -= 955;
                    if (local_4i < 75) {
                        if (!local_4i) {
                            local_28f->f168 = local_2Ck;
                            local_28f->f25 |= 4;
                        }
                    } else {
                        *(Block8 *)((char *)local_28f + 358) = *(Block8 *)((char *)local_Cj + 4);
                        local_28f->f25 = local_28f->f25 & ~0x14 | local_Cj->f1C & 0x14;
                        local_Cj->f00 = 0xffff;
                        return;
                    }
                }
            }
        }
        local_Cj->f02++;
    }
}

/* @draft 0x0047A957 ff7 func_0047A957 */
void func_0047A957(S_0047A957_8 *arg0, int arg1, int arg2)
{
    P_009E5084 *local_40k;
    s16 local_3Cl[2];
    s16 local_38f;
    S_0047A957_m34 *local_34e;
    s16 local_30b[2];
    s16 local_2Cc;
    int local_28n[8];
    int local_8h;
    P_009E5084 *local_4i;

    local_34e = (S_0047A957_m34 *)(func_005BEBC0(arg1) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BE3F7();
    func_0047AB1B(0, (int)arg0);
    arg0->f7C = 0;
    arg0->f80 = arg2 - 1;
    local_8h = arg2 - 1;
    arg0->f48 = 0;
    arg0->f26 = 0;
    arg0->f24 = 0;
    arg0->f22 = 0;
    arg0->f50 = 0;
    arg0->f44 = 0;
    arg0->f42 = 0;
    arg0->f40 = 0;
    arg0->f4E = 0x1000;
    arg0->f58 = D_007EB0D0[local_8h];
    arg0->f52 = 0;
    arg0->f54 = D_007EB0F0[local_8h];
    arg0->f00 = 0;
    local_34e->f14 = arg0;
    local_40k = (P_009E5084 *)((int)D_007EB128 + local_8h * 2 * 8);
    func_006617FF((S_005D2B8F_C *)&D_00A4A2E0, local_40k, (P_00BADF18 *)(int)local_3Cl);
    local_3Cl[0] += D_00A4A2F2;
    local_3Cl[1] += D_00A4A2F6;
    local_38f += D_00A4A2FA;
    local_4i = (P_009E5084 *)((int)D_007EB130 + local_8h * 2 * 8);
    func_006617FF((S_005D2B8F_C *)&D_00A4A2E0, local_4i, (P_00BADF18 *)(int)local_30b);
    local_30b[0] += D_00A4A2F2;
    local_30b[1] += D_00A4A2F6;
    local_2Cc += D_00A4A2FA;
    func_005C6827((S_00663133_8 *)(int)local_28n, (P_009E5084 *)(int)local_30b, (S_005C6827_10 *)(int)local_3Cl, (P_00A97BB4 *)D_008F4110);
    func_00661945((S_005D2B8F_C *)(int)local_28n, (char *)&D_00A4A2E0, (S_00660E0B_8 *)((int)arg0 + 92));
    local_8h++;
}

/* @draft 0x0047AB1B ff7 func_0047AB1B */
void func_0047AB1B(int arg0, int arg1)
{
}

/* @draft 0x0047AB20 ff7 func_0047AB20 */
void func_0047AB20(void)
{
    S_0047B75D_8 *local_14i;
    int local_10d;
    int local_Cf;
    S_0047AB20_m8 *local_8f;
    int local_4i;

    local_8f = (S_0047AB20_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A288 & 1)) {
        D_00A4A288 |= 1;
        D_00A76A2C = (P_009E5084 *)func_00660AC0(0);
    }
    local_14i = local_8f->f14;
    if (local_8f->f02) {
        func_0047B75D(local_14i);
    } else {
        func_0047AF3A(local_14i, 86, (int)D_007EB7B0);
    }
    if (!D_00DB2454) {
        if (local_8f->f02 == 50) {
            func_0047BEAA(local_14i);
            func_005BEBC0((int)func_0047C32F);
            func_005BEBC0((int)func_0047BE3B);
            func_0047BDB3();
        }
        local_4i = local_8f->f02;
        if (local_4i < 30) {
            if (!local_4i) {
                local_14i->f50 = 1;
                local_14i->f22 = 0;
                local_14i->f24 = 0xfe0c;
                local_14i->f26 = 0x2710;
            }
            local_Cf = (local_4i << 12) / 30;
            local_10d = func_00477DDF(local_Cf, -976);
            D_00A4A374 = (0 * local_4i >> 12) + 0xbb8;
            D_00A5589C = local_10d * 0x800 >> 12;
            local_14i->f4E = local_10d << 12 >> 12;
            local_14i->f52 = 0x1000 - local_10d;
            D_00A76A2C->f0C = 0x1000;
            local_14i->f44 = (local_10d * -0x400 >> 12) + 0x400;
            local_14i->f40 = local_14i->f44;
        } else {
            local_4i -= 30;
            if (local_4i < 26) {
                if (!local_4i) {
                    local_14i->f4E = 0x1000;
                    local_14i->f52 = 0;
                    local_14i->f44 = 0;
                    local_14i->f40 = 0;
                }
                D_00A5589C = 0x800;
                D_00A4A374 = 0xbb8;
                D_00A76A2C->f0C = 0x1000;
            } else {
                local_4i -= 26;
                if (local_4i < 30) {
                    if (!local_4i) {
                        local_14i->f50 = 2;
                        local_14i->f22 = 0 - local_14i->f2A;
                        local_14i->f24 = -500 - local_14i->f2C;
                        local_14i->f26 = 0x2710 - local_14i->f2E;
                    }
                    local_Cf = (local_4i << 12) / 30;
                    local_10d = func_00477DDF(local_Cf, -480);
                    D_00A5589C = (local_10d * 0x800 >> 12) + 0x800;
                    D_00A4A374 = (local_10d * 0x1b58 >> 12) + 0xbb8;
                    local_14i->f4E = (local_10d * -0x1000 >> 12) + 0x1000;
                    local_14i->f52 = local_10d;
                    D_00A76A2C->f0C = 0x400;
                } else {
                    local_8f->f00 = 0xffff;
                    return;
                }
            }
        }
        D_00A76A2C->f00 = 0xfd00;
        D_00A76A2C->f02 = 0xfd80;
        D_00A76A2C->f04 = 0xff00;
        func_00662598(D_00A76A2C, (S_005D2B8F_C *)((int)D_00A76A2C + 24));
        D_00A76A2C->f10 = 0x1000;
        D_00A76A2C->f08 = 0x1000;
        func_00662E50((S_005D2B8F_C *)((int)D_00A76A2C + 24), (P_00A97BB4 *)((int)D_00A76A2C + 8));
        D_00A76A2C->f00 = func_00661FBD(D_00A5589C) * D_00A4A374 >> 12;
        D_00A76A2C->f02 = func_00661FF8(D_00A5589C) * D_00A4A374 >> 12;
        D_00A76A2C->f04 = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00A76A2C + 24), D_00A76A2C, (P_00BADF18 *)((int)local_14i + 42));
        local_14i->f2A = local_14i->f2A;
        local_14i->f2C += 0xfe0c;
        local_14i->f2E += 0x2710;
        func_0047BD9F(local_14i);
        local_8f->f02++;
    }
}

/* @draft 0x0047AF3A ff7 func_0047AF3A */
void func_0047AF3A(S_0047B75D_8 *arg0, s16 arg1, int arg2)
{
    S_0047AF3A_m4 *local_4i;

    local_4i = (S_0047AF3A_m4 *)(func_005BEBC0((int)func_0047AF7A) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f18 = arg0;
    local_4i->f1C = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x0047AF7A ff7 func_0047AF7A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0047AF7A(void)
{
    int local_6C[8];
    int local_4Cj[8];
    S_0047AF7A_m2C *local_2Cl;
    int local_28f;
    S_0047AF7A_m24 *local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    S_0047AF7A_m14 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    S_0047AF7A_m4 *local_4i;

    local_14a = (S_0047AF7A_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A76A54 & 1)) {
        D_00A76A54 |= 1;
        D_00A55808 = (P_00A55808 *)func_00660AC0(0);
    }
    local_24d = local_14a->f18;
    local_4i = local_14a->f14;
    if (local_24d->f00 & 1) {
        func_00429328(3, local_24d->f58, (S_00663133_8 *)(int)local_4Cj);
        func_00663133((S_00663133_8 *)(int)local_4Cj);
        func_006631C7((S_00660E0B_8 *)(int)local_4Cj);
    } else {
        func_00429328(3, local_24d->f58, (S_00663133_8 *)(int)local_6C);
        func_005D29A0((S_005D29A0_8 *)D_00A557D8, (S_00663133_8 *)(int)local_6C, (S_00663133_8 *)((int)D_00A55808 + 100));
        func_00663133((S_00663133_8 *)((int)D_00A55808 + 100));
        func_006631C7((S_00660E0B_8 *)((int)D_00A55808 + 100));
    }
    func_0066298C((P_009E5084 *)local_4i, (P_00A21A58 *)((int)D_00A55808 + 68), (int *)((int)D_00A55808 + 8));
    D_00A55808->f0C = D_00A55808->f44;
    D_00A55808->f0E = D_00A55808->f48;
    D_00A55808->f10 = D_00A55808->f4C;
    func_0066298C((P_009E5084 *)((int)local_4i + 8), (P_00A21A58 *)((int)D_00A55808 + 68), (int *)((int)D_00A55808 + 8));
    D_00A55808->f14 = D_00A55808->f44;
    D_00A55808->f16 = D_00A55808->f48;
    D_00A55808->f18 = D_00A55808->f4C;
    local_18c = abs(local_4i->f04) * local_24d->f4E >> 12;
    local_1Ce = abs(local_4i->f0C) * local_24d->f4E >> 12;
    if (local_18c + local_1Ce) {
        local_8h = abs((local_18c << 12) / (local_18c + local_1Ce));
        local_10n = abs((local_1Ce << 12) / (local_18c + local_1Ce));
    } else {
        local_10n = 0;
        local_8h = local_10n;
    }
    *(Block8 *)((char *)D_00A55808 + 52) = *(Block8 *)((char *)local_14a + 4);
    *(Block8 *)((char *)D_00A55808 + 60) = *(Block8 *)((char *)local_14a + 12);
    local_Cj = 0;
    func_00662E1F(0, 0, 0);
    if (local_14a->f02 > 1) {
        if (local_24d->f00 & 1) {
            func_00663133((S_00663133_8 *)D_007EB750);
            func_006631C7((S_00660E0B_8 *)D_007EB750);
        } else {
            func_00663133((S_00663133_8 *)D_00A557D8);
            func_006631C7((S_00660E0B_8 *)D_00A557D8);
        }
        func_00666D40();
        local_2Cl = (S_0047AF7A_m2C *)func_00666D07();
        for (local_20e = 1; local_20e <= 8; local_20e++) {
            local_28f = (local_20e << 12) / 8;
            D_00A55808->f1C = local_14a->f04 + ((D_00A55808->f0C - local_14a->f04) * local_28f >> 12);
            D_00A55808->f1E = local_14a->f06 + ((D_00A55808->f0E - local_14a->f06) * local_28f >> 12);
            D_00A55808->f20 = local_14a->f08 + ((D_00A55808->f10 - local_14a->f08) * local_28f >> 12);
            D_00A55808->f24 = local_14a->f0C + ((D_00A55808->f14 - local_14a->f0C) * local_28f >> 12);
            D_00A55808->f26 = local_14a->f0E + ((D_00A55808->f16 - local_14a->f0E) * local_28f >> 12);
            D_00A55808->f28 = local_14a->f10 + ((D_00A55808->f18 - local_14a->f10) * local_28f >> 12);
            D_00A55808->f2C = D_00A55808->f1C * local_10n + D_00A55808->f24 * local_8h >> 12;
            D_00A55808->f2E = D_00A55808->f1E * local_10n + D_00A55808->f26 * local_8h >> 12;
            D_00A55808->f30 = D_00A55808->f20 * local_10n + D_00A55808->f28 * local_8h >> 12;
            D_00A55808->f44 = D_00A55808->f1C - D_00A55808->f2C;
            D_00A55808->f48 = D_00A55808->f1E - D_00A55808->f2E;
            D_00A55808->f4C = D_00A55808->f20 - D_00A55808->f30;
            func_00663370((P_00A21A58 *)((int)D_00A55808 + 68), (P_00A21A58 *)((int)D_00A55808 + 68));
            D_00A55808->f1C = D_00A55808->f2C + (D_00A55808->f44 * local_18c >> 12);
            D_00A55808->f1E = D_00A55808->f2E + (D_00A55808->f48 * local_18c >> 12);
            D_00A55808->f20 = D_00A55808->f30 + (D_00A55808->f4C * local_18c >> 12);
            D_00A55808->f44 = D_00A55808->f24 - D_00A55808->f2C;
            D_00A55808->f48 = D_00A55808->f26 - D_00A55808->f2E;
            D_00A55808->f4C = D_00A55808->f28 - D_00A55808->f30;
            func_00663370((P_00A21A58 *)((int)D_00A55808 + 68), (P_00A21A58 *)((int)D_00A55808 + 68));
            D_00A55808->f24 = D_00A55808->f2C + (D_00A55808->f44 * local_1Ce >> 12);
            D_00A55808->f26 = D_00A55808->f2E + (D_00A55808->f48 * local_1Ce >> 12);
            D_00A55808->f28 = D_00A55808->f30 + (D_00A55808->f4C * local_1Ce >> 12);
            D_00A55808->f00 = func_0066767F((P_00A2AB88 *)((int)D_00A55808 + 52), (S_006672BF_C *)((int)D_00A55808 + 60), (S_006672BF_10 *)((int)D_00A55808 + 28), (S_006672BF_14 *)((int)D_00A55808 + 36), (int)D_00A55808 + 4, (int *)((int)D_00A55808 + 8));
            if (!(D_00A55808->f08 & 0x60000)) {
                local_2Cl->f00 = 0x8000000;
                func_0066BCF7((S_0066BCF7_8 *)((int)local_4i + 16), 0x1000 - local_Cj, (P_00A76A28 *)((int)D_00A55808 + 130));
                local_2Cl->f0C = D_00A55808->f82 & 0xffffff | 0x3a000000;
                local_2Cl->f04 = local_2Cl->f0C;
                func_0066BCF7((S_0066BCF7_8 *)((int)local_4i + 16), 0x1000 - local_28f, (P_00A76A28 *)((int)D_00A55808 + 130));
                local_2Cl->f1C = D_00A55808->f82;
                local_2Cl->f14 = local_2Cl->f1C;
                func_00669EEE((S_00669EEE_m64 *)local_2Cl);
            }
            *(Block8 *)((char *)D_00A55808 + 52) = *(Block8 *)((char *)D_00A55808 + 28);
            *(Block8 *)((char *)D_00A55808 + 60) = *(Block8 *)((char *)D_00A55808 + 36);
            local_Cj = local_28f;
        }
        D_00BEC990 = (S_0044246C_m50 *)local_2Cl;
    }
    if (!D_00DB2454) {
        local_14a->f02++;
        if (local_14a->f02 >= local_14a->f1C - 1) {
            local_14a->f00 = 0xffff;
        }
        *(Block8 *)((char *)local_14a + 4) = *(Block8 *)((char *)D_00A55808 + 12);
        *(Block8 *)((char *)local_14a + 12) = *(Block8 *)((char *)D_00A55808 + 20);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0047B75D ff7 func_0047B75D */
void func_0047B75D(S_0047B75D_8 *arg0)
{
    S_0047B75D_m50 *local_50h;
    int local_4Cf[16];
    S_00428FFC_mC *local_Cf;
    S_0047B75D_m8 *local_8f;
    int local_4i;

    if (!(D_00A4A2A4 & 1)) {
        D_00A4A2A4 |= 1;
        D_00A76A1C = (P_00A76A1C *)func_00660AC0(0);
    }
    switch (arg0->f50) {
    case 1:
        D_00A76A1C->f00 = arg0->f2A - arg0->f22;
        D_00A76A1C->f02 = arg0->f2C - arg0->f24;
        D_00A76A1C->f04 = arg0->f2E - arg0->f26;
        func_005D2B8F(D_00A76A1C, (S_005D2B8F_C *)((int)D_00A76A1C + 24));
        break;
    case 2:
        D_00A76A1C->f00 = -arg0->f22;
        D_00A76A1C->f02 = -arg0->f24;
        D_00A76A1C->f04 = -arg0->f26;
        func_005D2B8F(D_00A76A1C, (S_005D2B8F_C *)((int)D_00A76A1C + 24));
        break;
    default:
        func_00662598((P_009E5084 *)((int)arg0 + 34), (S_005D2B8F_C *)((int)D_00A76A1C + 24));
    }
    func_00662598((P_009E5084 *)((int)arg0 + 64), (S_005D2B8F_C *)((int)D_00A76A1C + 54));
    func_006619F6((S_00663133_8 *)((int)D_00A76A1C + 24), (S_005D2B8F_C *)((int)D_00A76A1C + 54));
    D_00A76A1C->f2A = arg0->f2A;
    D_00A76A1C->f2E = arg0->f2C;
    D_00A76A1C->f32 = arg0->f2E;
    if (!(arg0->f00 & 1)) {
        func_005D29A0((S_005D29A0_8 *)((int)arg0 + 92), (S_00663133_8 *)((int)D_00A76A1C + 24), (S_00663133_8 *)((int)D_00A76A1C + 54));
        arg0->f38 = D_00A76A1C->f48;
        arg0->f3A = D_00A76A1C->f4C;
        arg0->f3C = D_00A76A1C->f50;
        func_00661945((S_005D2B8F_C *)D_00A557D8, (char *)((int)D_00A76A1C + 54), (S_00660E0B_8 *)((int)D_00A76A1C + 24));
    }
    func_00662E1F(255, 255, 255);
    local_Cf = (S_00428FFC_mC *)D_00A4A388[arg0->f80];
    if (local_Cf) {
        local_50h = (S_0047B75D_m50 *)((int)local_Cf + 32);
        local_50h->f1C = (float)arg0->f4E / 4096.0f;
        local_50h->f20 = (float)arg0->f4E / 4096.0f;
        local_50h->f24 = (float)arg0->f4E / 4096.0f;
        local_50h->f10 = (float)arg0->f40 * 0.087890625f;
        local_50h->f14 = (float)arg0->f42 * 0.087890625f;
        local_50h->f18 = (float)arg0->f44 * 0.087890625f;
        local_50h->f04 = 0;
        local_50h->f08 = 0;
        local_50h->f0C = 0;
        func_006612A9((S_00663133_8 *)((int)D_00A76A1C + 24), (S_006612A9_C *)(int)local_4Cf);
        func_005D3747(arg0->f52, (int)local_4Cf, arg0->f7C, (S_00428FFC_mC *)D_00A4A388[arg0->f80]);
    }
    if (!D_00DB2454 && arg0->f52) {
        func_005D29A0((S_005D29A0_8 *)D_00A557D8, (S_00663133_8 *)((int)D_00A76A1C + 24), (S_00663133_8 *)((int)D_00A76A1C + 24));
        for (local_4i = 0; local_4i < 2; local_4i++) {
            local_8f = (S_0047B75D_m8 *)(func_005BEBC0((int)func_0047BB9C) * 32 + (int)&D_00BECDC8[0].f00);
            local_8f->f04 = D_00A76A1C->f2A + rand() % 400 + (-200);
            local_8f->f06 = D_00A76A1C->f2E + rand() % 400 + (-200);
            local_8f->f08 = D_00A76A1C->f32 + rand() % 400 + (-200);
            local_8f->f0E = 0;
            local_8f->f0C = 0;
            local_8f->f10 = rand();
        }
    }
}

/* @draft 0x0047BB9C ff7 func_0047BB9C */
void func_0047BB9C(void)
{
    int local_Cb;
    S_0047BB9C_m8 *local_8;
    S_0047BB9C_m4 *local_4i;

    local_8 = (S_0047BB9C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A294 & 1)) {
        D_00A4A294 |= 1;
        D_00A4A284 = func_00660AC0(0);
    }
    D_00A76ABA = func_00661FF8((local_8->f02 << 12) / 8) * 100 >> 12;
    D_00A76AAA = -D_00A76ABA;
    local_4i = (S_0047BB9C_m4 *)func_00666D07();
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)D_00A4A284);
    func_00663133((S_00663133_8 *)D_00A557D8);
    func_006631C7((S_00660E0B_8 *)D_00A557D8);
    func_0066298C((P_009E5084 *)((int)local_8 + 4), (P_00A21A58 *)((int)D_00A4A284 + 18), (int *)((int)D_00A4A284 + 40));
    func_00663133((S_00663133_8 *)D_00A4A284);
    func_006631C7((S_00660E0B_8 *)D_00A4A284);
    func_00666D40();
    D_00A4A284->f20 = func_006678B3((P_00A9D7E0 *)D_00A76AA8, (P_00A488B4 *)D_00A76AB0, (P_00A488B4 *)D_00A76AB8, (int)D_00A4A284 + 36, (int *)((int)D_00A4A284 + 40));
    if (!(D_00A4A284->f28 & 0x60000)) {
        local_4i->f00 = local_4i->f00 & 0xffffff | 0x7000000;
        *(u8 *)((char *)local_4i + 7) = 88;
        local_4i->f1C = 0x55555555;
        local_4i->f04 = 0x5a000000;
        local_4i->f0C = (int)D_00808080;
        local_4i->f14 = 0;
        func_00669EEE((S_00669EEE_m64 *)local_4i);
    }
    if (!D_00DB2454) {
        local_8->f02++;
        if (local_8->f02 >= 8) {
            local_8->f00 = 0xffff;
        } else {
            if (0) {
                local_Cb = 0x600;
            } else {
                local_Cb = rand() % 0x400 + 512;
            }
            local_8->f10 += local_Cb;
        }
    }
}

/* @draft 0x0047BD9F ff7 func_0047BD9F */
void func_0047BD9F(S_0047B75D_8 *arg0)
{
    arg0->f7C++;
}

/* @draft 0x0047BDB3 ff7 func_0047BDB3 */
void func_0047BDB3(void)
{
    int local_8a;
    S_004FAA1C_m14 *local_4i;

    if (D_00DB2454) {
    } else {
        do {
            local_8a = D_00BF7518[D_00A76A70];
            if (local_8a != 255) {
                local_4i = func_005BFA10(10);
                local_4i->f00 = local_8a;
                local_4i->f10 = D_00A76A70;
                D_00A76A70++;
            } else {
                break;
            }
        } while (D_00BF7518[D_00A76A70] > D_00BF7517[D_00A76A70]);
    }
}

/* @draft 0x0047BE3B ff7 func_0047BE3B */
void func_0047BE3B(void)
{
    S_0047BE3B_m4 *local_4i;

    local_4i = (S_0047BE3B_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_005BFAB7(1);
        } else if (local_4i->f02 == 1) {
            func_005BFBAC(7);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x0047BEAA ff7 func_0047BEAA */
void func_0047BEAA(S_0047B75D_8 *arg0)
{
    int unused_Ch;
    int local_8i[2];

    func_00477F31(arg0->f58, (P_00BADF18 *)(int)local_8i);
    func_0047BED4((S_0047BED4_8 *)(int)local_8i);
}

/* @draft 0x0047BED4 ff7 func_0047BED4 */
void func_0047BED4(S_0047BED4_8 *arg0)
{
    int local_4Cm;
    int local_48g[8];
    int local_28i;
    s16 local_24g[2];
    s16 local_20d;
    int local_1Ch;
    s16 local_18c[2];
    s16 local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    if (D_00DB2454) {
    } else {
        for (local_1Ch = 0; local_1Ch < 10; local_1Ch++) {
            if (D_00A4A3BC & 1 << local_1Ch) {
                for (local_28i = 0; local_28i < 3; local_28i++) {
                    local_4Cm = func_005BEBC0((int)func_0047C0E7) * 32 + (int)&D_00BECDC8[0].f00;
                    func_0047C075(local_1Ch, D_00BD2828[local_1Ch].f2B, (P_00BADF18 *)(int)local_18c);
                    *(Block8 *)((char *)local_4Cm + 4) = *(Block8 *)local_18c;
                    local_10a = local_18c[0] - arg0->f00;
                    local_Cj = local_18c[1] - arg0->f02;
                    local_8h = local_14p - arg0->f04;
                    func_00663433((P_00A21A58 *)(int)&local_10a, (P_009E5084 *)(int)local_18c);
                    local_18c[0] >>= 4;
                    local_18c[1] >>= 4;
                    local_14p >>= 4;
                    local_24g[0] = rand() % 512 - 256;
                    local_24g[1] = rand() % 512 - 256;
                    local_20d = rand() % 512 - 256;
                    func_00662598((P_009E5084 *)(int)local_24g, (S_005D2B8F_C *)(int)local_48g);
                    func_006617FF((S_005D2B8F_C *)(int)local_48g, (P_009E5084 *)(int)local_18c, (P_00BADF18 *)(local_4Cm + 12));
                }
            }
        }
    }
}

/* @draft 0x0047C075 ff7 func_0047C075 */
void func_0047C075(int arg0, int arg1, P_00BADF18 *arg2)
{
    int local_40i[4];
    int local_30e[2];
    int local_28a[2];
    int local_20m[8];

    func_00429328(arg0, arg1, (S_00663133_8 *)(int)local_40i);
    arg2->f00 = *(int *)((char *)local_30e + 2) - D_00A557EA;
    arg2->f02 = *(int *)((char *)local_30e + 6) - D_00A557EE;
    arg2->f04 = *(int *)((char *)local_28a + 2) - D_00A557F2;
    func_00663251((int)D_00A557D8, (S_00663133_8 *)(int)local_20m);
    func_006617FF((S_005D2B8F_C *)(int)local_20m, (P_009E5084 *)arg2, arg2);
}

/* @draft 0x0047C0E7 ff7 func_0047C0E7 */
void func_0047C0E7(void)
{
    S_0047C0E7_m4 *local_4i;

    local_4i = (S_0047C0E7_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EB770 = func_00688985(17, D_00A76A78);
    D_007EB774 = func_00688945(17, D_00A76A78);
    func_0047C254((P_009E5084 *)((int)local_4i + 4), 0x6000, 0);
    D_007EB77C = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007EB770, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        if (D_007EB770) {
            local_4i->f02++;
            if (local_4i->f02 >= D_007EB770->f00->f04) {
                local_4i->f00 = 0xffff;
                return;
            }
        } else {
            local_4i->f00 = 0xffff;
            return;
        }
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0C = local_4i->f0C * 0xf00 >> 12;
        local_4i->f0E = local_4i->f0E * 0xf00 >> 12;
        local_4i->f10 = local_4i->f10 * 0xf00 >> 12;
    }
}

/* @draft 0x0047C254 ff7 func_0047C254 */
S_00660E0B_8 *func_0047C254(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00A76A90 = arg1;
    D_00A76A88 = D_00A76A90;
    D_00A76A80 = D_00A76A88;
    func_00663133((S_00663133_8 *)D_00A557D8);
    func_006631C7((S_00660E0B_8 *)D_00A557D8);
    func_0066298C(arg0, (P_00A21A58 *)&D_00A76A92, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00A76A92, (P_00A21A58 *)(int)&local_14i);
        D_00A76A92 += local_14i * arg2 >> 12;
        D_00A76A96 += local_10d * arg2 >> 12;
        D_00A76A9A += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00A76A80);
    func_006631C7((S_00660E0B_8 *)&D_00A76A80);
    return (S_00660E0B_8 *)&D_00A76A80;
}

/* @draft 0x0047C32F ff7 func_0047C32F */
void func_0047C32F(void)
{
    int local_8a;
    S_0047C32F_m4 *local_4i;

    local_4i = (S_0047C32F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            for (local_8a = 0; local_8a < 10; local_8a++) {
                if (D_00A4A3BC & 1 << local_8a) {
                    func_0047C075(local_8a, D_00BD2828[local_8a].f2B, (P_00BADF18 *)((int)D_00A55848 + local_8a * 8));
                }
            }
        }
        func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_0047C3FF);
        local_4i->f02++;
        if (local_4i->f02 >= 1) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0047C3FF ff7 func_0047C3FF */
void func_0047C3FF(int arg0)
{
    D_007EB790 = func_00688905(4, D_00A76A78);
    func_0047C431((int)&D_007EB790, (S_0047C431_C *)((int)D_00A55848 + arg0 * 8));
}

/* @draft 0x0047C431 ff7 func_0047C431 */
void func_0047C431(int arg0, S_0047C431_C *arg1)
{
    S_0047C431_m4 *local_4i;

    local_4i = (S_0047C431_m4 *)(func_005BEBC0((int)func_0047C486) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg1->f00;
    local_4i->f06 = arg1->f02;
    local_4i->f08 = arg1->f04;
    local_4i->f0C = arg0;
}

/* @draft 0x0047C486 ff7 func_0047C486 */
void func_0047C486(void)
{
    int local_14i;
    int local_10d;
    S_0047C486_mC *local_Cf;
    int unused_8m;
    S_0047C486_m4 *local_4i;

    local_Cf = (S_0047C486_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_Cf->f0C;
    if (!(D_00A558A0 & 1)) {
        D_00A558A0 |= 1;
        D_00A55840 = (P_009E5084 *)func_00660AC0(0);
    }
    local_10d = (local_Cf->f02 << 12) / local_4i->f04;
    local_14i = func_00477DDF(local_10d, local_4i->f12);
    D_00A55840->f04 = 0;
    D_00A55840->f00 = 0;
    D_00A55840->f02 = local_4i->f10 * local_14i >> 12;
    func_00662598(D_00A55840, (S_005D2B8F_C *)((int)D_00A55840 + 24));
    func_00662598((P_009E5084 *)((int)local_4i + 20), (S_005D2B8F_C *)((int)D_00A55840 + 54));
    func_00661BF4((S_005D2B8F_C *)((int)D_00A55840 + 54), (S_00660E0B_8 *)((int)D_00A55840 + 24));
    D_00A55840->f2A = local_Cf->f04;
    D_00A55840->f2E = local_Cf->f06;
    D_00A55840->f32 = local_Cf->f08;
    local_14i = func_00477DDF(local_10d, local_4i->f0A);
    D_00A55840->f10 = local_4i->f06 + ((local_4i->f08 - local_4i->f06) * local_14i >> 12);
    D_00A55840->f0C = D_00A55840->f10;
    D_00A55840->f08 = D_00A55840->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00A55840 + 24), (P_00A97BB4 *)((int)D_00A55840 + 8));
    local_14i = func_00477DDF(local_10d, local_4i->f0E);
    D_007EB78A = local_14i;
    func_00661945((S_005D2B8F_C *)D_00A557D8, (char *)((int)D_00A55840 + 24), (S_00660E0B_8 *)((int)D_00A55840 + 24));
    func_00663133((S_00663133_8 *)((int)D_00A55840 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A55840 + 24));
    D_007EB780 = local_4i->f00;
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EB780, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cf->f02++;
        if (local_Cf->f02 >= local_4i->f04) {
            local_Cf->f00 = 0xffff;
        }
    }
}

/* @draft 0x0047C703 ff7 func_0047C703 */
void func_0047C703(void)
{
    S_0047B75D_8 *local_14i;
    int local_10d;
    int local_Cf;
    S_0047C703_m8 *local_8f;
    int local_4i;

    local_8f = (S_0047C703_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A76A38 & 1)) {
        D_00A76A38 |= 1;
        D_00A4A318 = (P_009E5084 *)func_00660AC0(0);
    }
    local_14i = local_8f->f14;
    if (local_8f->f02) {
        func_0047B75D(local_14i);
    } else {
        func_0047AF3A(local_14i, 72, (int)D_007EB7E8);
        func_0047AF3A(local_14i, 72, (int)D_007EB800);
    }
    if (!D_00DB2454) {
        if (local_8f->f02 == 50) {
            func_0047BEAA(local_14i);
            func_005BEBC0((int)func_0047CA1C);
            func_005BEBC0((int)func_0047BE3B);
            func_0047BDB3();
        }
        local_4i = local_8f->f02;
        if (local_4i < 56) {
            if (!local_4i) {
                local_8f->f04 = 0;
                local_8f->f06 = 0x1388;
                local_8f->f08 = 0;
                local_14i->f22 = 0x480;
                local_14i->f24 = 0x800;
                local_14i->f26 = 0x800;
            }
            if (local_4i < 40) {
                local_Cf = (local_4i << 12) / 40;
                local_10d = func_00477DDF(local_Cf, -976);
                local_14i->f52 = 0x1000 - local_10d;
            } else {
                local_14i->f52 = 0;
            }
            local_Cf = (local_4i << 12) / 56;
            local_10d = func_00477DDF(local_Cf, -976);
            local_14i->f4E = (local_10d * 0xf00 >> 12) + 256;
            local_10d = func_00477DDF(local_Cf, -976);
            local_8f->f06 = (local_10d * -0x2ee0 >> 12) + 0x1388;
        } else {
            local_4i -= 56;
            if (local_4i < 16) {
                local_Cf = (local_4i << 12) / 16;
                local_14i->f52 = func_00477DDF(local_Cf, 511);
                local_14i->f4E = (func_00477DDF(local_Cf, 511) * -0x1000 >> 12) + 0x1000;
                local_8f->f06 = (func_00477DDF(local_Cf, 511) * -0x1f40 >> 12) - 0x1b58;
            } else {
                local_8f->f00 = 0xffff;
                return;
            }
        }
        D_00A4A318->f00 = 896;
        D_00A4A318->f02 = 0x800;
        D_00A4A318->f04 = 0x800;
        func_00662598(D_00A4A318, (S_005D2B8F_C *)((int)D_00A4A318 + 8));
        func_006617FF((S_005D2B8F_C *)((int)D_00A4A318 + 8), (P_009E5084 *)((int)local_8f + 4), (P_00BADF18 *)((int)local_14i + 42));
        local_14i->f2A = local_14i->f2A;
        local_14i->f2C += 0xfe0c;
        local_14i->f2E += 0x2710;
        func_0047BD9F(local_14i);
        local_8f->f02++;
    }
}

/* @draft 0x0047CA1C ff7 func_0047CA1C */
void func_0047CA1C(void)
{
    int local_8a;
    S_0047CA1C_m4 *local_4i;

    local_4i = (S_0047CA1C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            for (local_8a = 0; local_8a < 10; local_8a++) {
                if (D_00A4A3BC & 1 << local_8a) {
                    func_0047C075(local_8a, D_00BD2828[local_8a].f2B, (P_00BADF18 *)((int)D_00A55848 + local_8a * 8));
                }
            }
        }
        func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_0047CAEC);
        local_4i->f02++;
        if (local_4i->f02 >= 1) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0047CAEC ff7 func_0047CAEC */
void func_0047CAEC(int arg0)
{
    D_007EB7C8 = func_00688905(4, D_00A76A78);
    func_0047C431((int)&D_007EB7C8, (S_0047C431_C *)((int)D_00A55848 + arg0 * 8));
}

/* @draft 0x0047CB1E ff7 func_0047CB1E */
void func_0047CB1E(void)
{
    S_0047B75D_8 *local_14i;
    int local_10d;
    int local_Cf;
    S_0047CB1E_m8 *local_8f;
    int local_4i;

    local_8f = (S_0047CB1E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A558D0 & 1)) {
        D_00A558D0 |= 1;
        D_00A4A350 = (P_00BADF18 *)func_00660AC0(0);
    }
    local_14i = local_8f->f14;
    if (local_8f->f02) {
        func_0047B75D(local_14i);
    } else {
        func_0047AF3A(local_14i, 68, (int)D_007EB868);
        func_0047AF3A(local_14i, 68, (int)D_007EB880);
        local_14i->f00 |= 1;
    }
    if (!D_00DB2454) {
        if (local_8f->f02 == 26) {
            func_005BEBC0((int)func_0047CEF4);
        }
        local_4i = local_8f->f02;
        if (local_4i < 15) {
            if (!local_4i) {
                local_14i->f50 = 1;
                local_14i->f22 = 0;
                local_14i->f24 = 0xfe0c;
                local_14i->f26 = 0x3a98;
                local_14i->f42 = 0xfd00;
            }
            local_Cf = (local_4i << 12) / 15;
            local_Cf = func_00477DDF(local_Cf, 511);
            D_00A76114 = (local_Cf * -0x7d0 >> 12) + 0x1f40;
            D_00A4A310 = (local_Cf * 128 >> 12) + 768;
            local_14i->f4E = local_Cf << 12 >> 12;
            local_14i->f52 = 0x1000 - local_Cf;
        } else {
            local_4i -= 15;
            if (local_4i < 28) {
                if (!local_4i) {
                    local_14i->f4E = 0x1000;
                    local_14i->f52 = 0;
                }
                D_00A4A310 = 896;
                D_00A76114 = 0x1770;
            } else {
                local_4i -= 28;
                if (local_4i < 25) {
                    if (!local_4i) {
                        local_14i->f50 = 2;
                        local_14i->f22 = 0 - local_14i->f2A;
                        local_14i->f24 = -500 - local_14i->f2C;
                        local_14i->f26 = 0x3a98 - local_14i->f2E;
                    }
                    local_Cf = (local_4i << 12) / 25;
                    local_10d = func_00477DDF(local_Cf, -960);
                    D_00A4A310 = (local_10d * 640 >> 12) + 896;
                    D_00A76114 = (local_10d * 0xfa0 >> 12) + 0x1770;
                    local_14i->f42 = (local_10d * 0x400 >> 12) - 0x400;
                    local_10d = func_00477DDF(local_Cf, -0x4ff);
                    local_14i->f4E = (local_10d * -0x1000 >> 12) + 0x1000;
                    local_14i->f52 = local_10d;
                } else {
                    local_8f->f00 = 0xffff;
                    return;
                }
            }
        }
        D_00A4A350->f00 = 0xfc80;
        D_00A4A350->f02 = 0x400;
        D_00A4A350->f04 = 0xfc00;
        func_00662598((P_009E5084 *)D_00A4A350, (S_005D2B8F_C *)((int)D_00A4A350 + 8));
        D_00A4A350->f00 = func_00661FBD(D_00A4A310) * D_00A76114 >> 12;
        D_00A4A350->f02 = func_00661FF8(D_00A4A310) * D_00A76114 >> 12;
        D_00A4A350->f04 = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00A4A350 + 8), (P_009E5084 *)D_00A4A350, D_00A4A350);
        local_14i->f2A = D_00A4A350->f00;
        local_14i->f2C = D_00A4A350->f02 - 500;
        local_14i->f2E = D_00A4A350->f04 + 0x3a98;
        func_0047BD9F(local_14i);
        local_8f->f02++;
    }
}

/* @draft 0x0047CEF4 ff7 func_0047CEF4 */
void func_0047CEF4(void)
{
    int local_2Cl[8];
    S_0047CEF4_mC *local_Cd;
    int local_8e;
    S_0047CEF4_m4 *local_4i;

    local_4i = (S_0047CEF4_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A368 & 1)) {
        D_00A4A368 |= 1;
        D_00A55898 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 >= 0 && local_4i->f02 < 5) {
            func_00429328(3, 30, (S_00663133_8 *)(int)local_2Cl);
            func_005D29A0((S_005D29A0_8 *)D_00A557D8, (S_00663133_8 *)(int)local_2Cl, (S_00663133_8 *)((int)D_00A55898 + 24));
            D_00A55898->f02 = 0;
            D_00A55898->f00 = 0;
            D_00A55898->f04 = 0;
            func_006617FF((S_005D2B8F_C *)((int)D_00A55898 + 24), (P_009E5084 *)D_00A55898, D_00A55898);
            D_00A55898->f00 += D_00A55898->f2A;
            D_00A55898->f02 += D_00A55898->f2E;
            D_00A55898->f04 += D_00A55898->f32;
            D_00A55898->f08 = -D_00A55898->f00 / 16;
            D_00A55898->f0A = -D_00A55898->f02 / 16;
            D_00A55898->f0C = -D_00A55898->f04 / 16;
            for (local_8e = 0; local_8e < 5; local_8e++) {
                local_Cd = (S_0047CEF4_mC *)(func_005BEBC0((int)func_0047D2EB) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_Cd + 4) = *(Block8 *)D_00A55898;
                D_00A55898->f10 = rand() % 64 - 32;
                D_00A55898->f12 = rand() % 64 - 32;
                D_00A55898->f14 = rand() % 64 - 32;
                func_00662598((P_009E5084 *)((int)D_00A55898 + 16), (S_005D2B8F_C *)((int)D_00A55898 + 24));
                func_006617FF((S_005D2B8F_C *)((int)D_00A55898 + 24), (P_009E5084 *)((int)D_00A55898 + 8), (P_00BADF18 *)((int)local_Cd + 12));
            }
        }
        if (local_4i->f02 >= 15 && (local_4i->f02 < 27 && !((local_4i->f02 - 15) % 3))) {
            local_8e = (local_4i->f02 - 15) / 3;
            local_Cd = (S_0047CEF4_mC *)(func_005BEBC0((int)func_0047D40D) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cd->f04 = D_007EB848[local_8e].f00;
            local_Cd->f06 = D_007EB848[local_8e].f02;
            local_Cd->f08 = D_007EB848[local_8e].f04;
            local_Cd->f0C = rand() & 0xfff;
            local_Cd->f0E = rand() & 0xfff;
            local_Cd->f10 = rand() & 0xfff;
        }
        if (local_4i->f02 == 15 || (local_4i->f02 == 20 || local_4i->f02 == 25)) {
            local_Cd = (S_0047CEF4_mC *)(func_005BEBC0((int)func_0047D696) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cd->f0C = 512;
            local_Cd->f0E = 0x400;
            local_Cd->f10 = rand() % 512 - 256;
        }
        if (local_4i->f02 == 20) {
            func_0047BDB3();
        }
        if (local_4i->f02 == 25) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x0047D2EB ff7 func_0047D2EB */
void func_0047D2EB(void)
{
    S_0047D2EB_m4 *local_4i;

    local_4i = (S_0047D2EB_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EB818 = func_00688985(16, D_00A76A78);
    D_007EB81C = func_00688945(16, D_00A76A78);
    func_0047C254((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_007EB824 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007EB818, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        if (D_007EB818) {
            local_4i->f02++;
            if (local_4i->f02 >= D_007EB818->f00->f04) {
                local_4i->f00 = 0xffff;
                return;
            }
        } else {
            local_4i->f00 = 0xffff;
            return;
        }
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
    }
}

/* @draft 0x0047D40D ff7 func_0047D40D */
void func_0047D40D(void)
{
    int local_Cb;
    S_0047D40D_m8 *local_8;
    int local_4i;

    local_8 = (S_0047D40D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A2A0 & 1)) {
        D_00A4A2A0 |= 1;
        D_00A558B0 = (P_009E5084 *)func_00660AC0(0);
    }
    local_4i = local_8->f02;
    if (local_4i < 10) {
        D_007EB82C = 128;
        D_007EB832 = 0;
    } else {
        local_4i -= 10;
        if (local_4i < 10) {
            local_Cb = (local_4i << 12) / 10;
            D_007EB82C |= 8;
            D_007EB832 = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    local_Cb = (local_8->f02 << 12) / 20;
    local_Cb = func_00477DDF(local_Cb, 0x3ff);
    D_00A558B0->f10 = local_Cb << 13 >> 12;
    D_00A558B0->f0C = D_00A558B0->f10;
    D_00A558B0->f08 = D_00A558B0->f0C;
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00A558B0 + 24));
    D_00A558B0->f00 = 0;
    D_00A558B0->f02 = local_8->f02 * 32;
    D_00A558B0->f04 = 0;
    func_00662598(D_00A558B0, (S_005D2B8F_C *)((int)D_00A558B0 + 54));
    func_00661AF5((S_005D2B8F_C *)((int)D_00A558B0 + 24), (S_005D2B8F_C *)((int)D_00A558B0 + 54), (S_00663133_8 *)((int)D_00A558B0 + 54));
    D_00A558B0->f48 = local_8->f04;
    D_00A558B0->f4C = local_8->f06;
    D_00A558B0->f50 = local_8->f08;
    func_00661945((S_005D2B8F_C *)D_00A557D8, (char *)((int)D_00A558B0 + 54), (S_00660E0B_8 *)((int)D_00A558B0 + 54));
    func_00662E50((S_005D2B8F_C *)((int)D_00A558B0 + 54), (P_00A97BB4 *)((int)D_00A558B0 + 8));
    func_00663133((S_00663133_8 *)((int)D_00A558B0 + 54));
    func_006631C7((S_00660E0B_8 *)((int)D_00A558B0 + 54));
    func_00662E1F(0, 0, 0);
    D_007EB828 = func_00688905(3, D_00A76A78);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EB828, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x0047D696 ff7 func_0047D696 */
void func_0047D696(void)
{
    S_00660E0B_8 *local_18;
    int local_14g;
    int local_10e;
    int unused_Ck;
    S_0047D696_m8 *local_8g;
    int local_4i;

    local_8g = (S_0047D696_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A3C4 & 1)) {
        D_00A4A3C4 |= 1;
        D_00A55800 = (P_00BADF18 *)func_00660AC0(0);
    }
    D_007EB838 = func_00688985(16, D_00A76A78);
    D_007EB83C = func_00688945(16, D_00A76A78);
    local_10e = (local_8g->f02 << 12) / 15;
    local_10e = func_00477DDF(local_10e, 0x3ff);
    local_4i = local_10e * 0x1388 >> 12;
    D_007EB844 = local_8g->f02;
    func_00662598((P_009E5084 *)((int)local_8g + 12), (S_005D2B8F_C *)((int)D_00A55800 + 24));
    for (local_14g = 0; local_14g < 16; local_14g++) {
        D_00A55800->f00 = local_4i * func_00661FF8((local_14g << 12) / 16) >> 12;
        D_00A55800->f02 = 0;
        D_00A55800->f04 = local_4i * func_00661FBD((local_14g << 12) / 16) >> 12;
        func_006617FF((S_005D2B8F_C *)((int)D_00A55800 + 24), (P_009E5084 *)D_00A55800, D_00A55800);
        local_18 = func_0047C254((P_009E5084 *)D_00A55800, 0x2000, 0);
        if (local_18->f1A < D_00A557F2) {
            local_18->f1A = D_00A557F2 + (local_18->f1A - D_00A557F2 << 14 >> 12);
        } else {
            local_18->f1A = D_00A557F2 + (local_18->f1A - D_00A557F2 << 14 >> 12);
        }
        if (local_18->f1A > 0 && local_18->f1A < 0x8000) {
            func_006631C7(local_18);
            D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007EB838, D_00BD27D8 + 112, 12, D_00BEC990);
        }
    }
    if (!D_00DB2454) {
        local_8g->f02++;
        if (local_8g->f02 >= 16) {
            local_8g->f00 = 0xffff;
        }
    }
}

/* @draft 0x0047D8E6 ff7 func_0047D8E6 */
void func_0047D8E6(void)
{
    S_0047B75D_8 *local_10i;
    int local_Cd;
    S_0047D8E6_m8 *local_8e;
    int local_4i;

    local_8e = (S_0047D8E6_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A760DC & 1)) {
        D_00A760DC |= 1;
        D_00A557D4 = (P_00BADF18 *)func_00660AC0(0);
    }
    local_10i = local_8e->f14;
    if (local_8e->f02) {
        func_0047B75D(local_10i);
    } else {
        func_0047AF3A(local_10i, 84, (int)D_007EB8B8);
    }
    if (!D_00DB2454) {
        if (local_8e->f02 == 52) {
            func_0047BEAA(local_10i);
            func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_0047DC89);
            func_005BEBC0((int)func_0047BE3B);
            func_0047BDB3();
        }
        local_4i = local_8e->f02;
        if (local_4i < 24) {
            if (!local_4i) {
                local_10i->f50 = 1;
                local_10i->f22 = 0;
                local_10i->f24 = 0xfc18;
                local_10i->f26 = 0x2710;
            }
            local_Cd = (local_4i << 12) / 24;
            local_Cd = func_00477DDF(local_Cd, -976);
            D_00A76A34 = (0 * local_4i >> 12) + 0xbb8;
            D_00A4A270 = local_Cd * -0x800 >> 12;
            local_10i->f4E = local_Cd << 12 >> 12;
            local_10i->f52 = 0x1000 - local_Cd;
        } else {
            local_4i -= 24;
            if (local_4i < 6) {
                if (!local_4i) {
                    local_10i->f4E = 0x1000;
                    local_10i->f52 = 0;
                }
                D_00A4A270 = -0x800;
                D_00A76A34 = 0xbb8;
            } else {
                local_4i -= 6;
                if (local_4i < 54) {
                    if (!local_4i) {
                        local_10i->f50 = 2;
                        local_10i->f22 = 0 - local_10i->f2A;
                        local_10i->f24 = -1000 - local_10i->f2C;
                        local_10i->f26 = 0x2710 - local_10i->f2E;
                    }
                    local_Cd = (local_4i << 12) / 54;
                    local_Cd = func_00477DDF(local_Cd, -976);
                    D_00A4A270 = (0 * local_4i >> 12) - 0x800;
                    D_00A76A34 = (local_Cd * -0x3a98 >> 12) + 0xbb8;
                    if (local_4i > 24) {
                        local_Cd = (local_4i - 24 << 12) / 30;
                        local_Cd = func_00477DDF(local_Cd, -511);
                    }
                } else {
                    local_8e->f00 = 0xffff;
                    return;
                }
            }
        }
        D_00A557D4->f00 = 0;
        D_00A557D4->f02 = 0xfb80;
        D_00A557D4->f04 = 0;
        func_00662598((P_009E5084 *)D_00A557D4, (S_005D2B8F_C *)((int)D_00A557D4 + 8));
        D_00A557D4->f00 = func_00661FBD(D_00A4A270) * D_00A76A34 >> 12;
        D_00A557D4->f02 = func_00661FF8(D_00A4A270) * D_00A76A34 >> 12;
        D_00A557D4->f04 = 0;
        func_006617FF((S_005D2B8F_C *)((int)D_00A557D4 + 8), (P_009E5084 *)D_00A557D4, D_00A557D4);
        local_10i->f2A = D_00A557D4->f00;
        local_10i->f2C = D_00A557D4->f02 - 1000;
        local_10i->f2E = D_00A557D4->f04 + 0x2710;
        func_0047BD9F(local_10i);
        local_8e->f02++;
    }
}

/* @draft 0x0047DC89 ff7 func_0047DC89 */
void func_0047DC89(int arg0)
{
    int local_8i[2];

    D_007EB898 = func_00688905(10, D_00A76A78);
    func_0047C075(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8i);
    func_0047C431((int)&D_007EB898, (S_0047C431_C *)(int)local_8i);
}

/* @draft 0x0047DCDA ff7 func_0047DCDA */
void func_0047DCDA(void)
{
    S_0047B75D_8 *local_1Ck;
    int local_18g;
    int local_14e;
    S_0047DCDA_m10 *local_10;
    int local_Cj;
    int unused_8l[2];

    local_10 = (S_0047DCDA_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A384 & 1)) {
        D_00A4A384 |= 1;
        D_00A4A360 = func_00660AC0(0);
    }
    local_1Ck = local_10->f14;
    if (local_10->f02) {
        func_0047B75D(local_1Ck);
    } else {
        func_0047AF3A(local_1Ck, 56, (int)D_007EB8F0);
    }
    if (!D_00DB2454) {
        if (local_10->f02 == 35) {
            func_0047BEAA(local_1Ck);
            func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_0047DF7D);
            func_005BEBC0((int)func_0047BE3B);
            func_0047BDB3();
        }
        local_Cj = local_10->f02;
        if (local_Cj < 15) {
            if (!local_Cj) {
                local_1Ck->f24 = 0x800;
            }
            local_14e = (local_Cj << 12) / 15;
            local_18g = func_00477DDF(local_14e, -511);
            local_1Ck->f4E = local_18g << 12 >> 12;
            local_1Ck->f52 = 0x1000 - local_14e;
            local_18g = func_00477DDF(local_14e, 511);
            local_1Ck->f2A = (0 * local_Cj >> 12) + 0x7d0;
            local_1Ck->f2C = (local_18g * -0x1388 >> 12) + 0x1388;
            local_1Ck->f2E = (0 * local_Cj >> 12) + 0x1f40;
        } else {
            local_Cj -= 15;
            if (local_Cj < 41) {
                local_14e = (local_Cj << 12) / 41;
                local_18g = func_00477DDF(local_14e, -511);
                local_1Ck->f2A = (local_18g * -0xbb8 >> 12) + 0x7d0;
                local_1Ck->f2C = local_18g * -0x7d0 >> 12;
                local_1Ck->f2E = (local_18g * 0x2ee0 >> 12) + 0x1f40;
                if (local_Cj < 26) {
                    if (!local_Cj) {
                        local_1Ck->f4E = 0x1000;
                        local_1Ck->f52 = 0;
                    }
                } else {
                    local_Cj -= 26;
                    local_14e = (local_Cj << 12) / 15;
                    local_18g = func_00477DDF(local_14e, -511);
                    local_1Ck->f4E = (local_18g * -0x1000 >> 12) + 0x1000;
                    local_1Ck->f52 = local_18g;
                }
            } else {
                local_10->f00 = 0xffff;
                return;
            }
        }
        func_0047BD9F(local_1Ck);
        local_10->f02++;
    }
}

/* @draft 0x0047DF7D ff7 func_0047DF7D */
void func_0047DF7D(int arg0)
{
    int local_8i[2];

    D_007EB8D0 = func_00688905(5, D_00A76A78);
    func_0047C075(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8i);
    func_0047C431((int)&D_007EB8D0, (S_0047C431_C *)(int)local_8i);
}

/* @draft 0x0047DFCE ff7 func_0047DFCE */
void func_0047DFCE(void)
{
    S_0047B75D_8 *local_1Ck;
    int local_18g;
    int local_14e;
    S_0047DFCE_m10 *local_10;
    int local_Cj;
    int unused_8l[2];

    local_10 = (S_0047DFCE_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A28C & 1)) {
        D_00A4A28C |= 1;
        D_00A76A40 = (P_00BADF18 *)func_00660AC0(0);
    }
    local_1Ck = local_10->f14;
    if (local_10->f02) {
        func_0047B75D(local_1Ck);
    } else {
        func_0047AF3A(local_1Ck, 48, (int)D_007EB948);
    }
    if (!D_00DB2454) {
        if (local_10->f02 == 14) {
            func_0047BEAA(local_1Ck);
            func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_0047E25F);
            func_005BEBC0((int)func_0047BE3B);
            func_0047BDB3();
        }
        local_Cj = local_10->f02;
        if (local_Cj < 7) {
            if (!local_Cj) {
                local_1Ck->f24 = 0x900;
            }
        } else {
            local_Cj -= 7;
            if (local_Cj < 27) {
                if (!local_Cj) {
                    local_1Ck->f4E = 0x1000;
                    local_1Ck->f52 = 0;
                }
            } else {
                local_Cj -= 27;
                if (local_Cj < 14) {
                    local_14e = (local_Cj << 12) / 14;
                    local_18g = func_00477DDF(local_14e, -511);
                    local_1Ck->f4E = (local_18g * -0xff0 >> 12) + 0x1000;
                    local_1Ck->f52 = local_18g;
                } else {
                    local_10->f00 = 0xffff;
                    return;
                }
            }
        }
        local_14e = (local_10->f02 << 12) / 48;
        local_18g = func_00477DDF(local_14e, 448);
        D_00A76A40->f00 = 256;
        D_00A76A40->f02 = 256;
        D_00A76A40->f04 = 0;
        func_00662598((P_009E5084 *)D_00A76A40, (S_005D2B8F_C *)((int)D_00A76A40 + 8));
        D_00A76A40->f02 = 0;
        D_00A76A40->f00 = 0;
        D_00A76A40->f04 = (local_18g * 0x36b0 >> 12) - 0x7d0;
        func_006617FF((S_005D2B8F_C *)((int)D_00A76A40 + 8), (P_009E5084 *)D_00A76A40, D_00A76A40);
        local_1Ck->f2A = D_00A76A40->f00 - 0x5dc;
        local_1Ck->f2C = D_00A76A40->f02;
        local_1Ck->f2E = D_00A76A40->f04 + 0x2710;
        func_0047BD9F(local_1Ck);
        local_10->f02++;
    }
}

/* @draft 0x0047E25F ff7 func_0047E25F */
void func_0047E25F(int arg0)
{
    int local_8i[2];

    D_007EB908 = func_00688905(10, D_00A76A78);
    D_007EB928 = func_00688905(10, D_00A76A78);
    func_0047C075(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8i);
    func_0047C431((int)&D_007EB908, (S_0047C431_C *)(int)local_8i);
    func_0047C431((int)&D_007EB928, (S_0047C431_C *)(int)local_8i);
}

/* @draft 0x0047E2D7 ff7 func_0047E2D7 */
void func_0047E2D7(void)
{
    S_0047B75D_8 *local_1Ck;
    int local_18f;
    int local_14d;
    S_0047E2D7_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_10c = (S_0047E2D7_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A76A60 & 1)) {
        D_00A76A60 |= 1;
        D_00A4A268 = (P_009E5084 *)func_00660AC0(0);
    }
    local_1Ck = local_10c->f14;
    if (local_10c->f02) {
        func_0047B75D(local_1Ck);
    } else {
        func_0047AF3A(local_1Ck, 71, (int)D_007EB988);
        func_0047AF3A(local_1Ck, 71, (int)D_007EB9A0);
    }
    if (!D_00DB2454) {
        if (local_10c->f02 == 30) {
            func_005BEBC0((int)func_0047E695);
        }
        local_Ch = local_10c->f02;
        if (local_Ch < 15) {
            if (!local_Ch) {
                local_1Ck->f50 = 1;
                local_1Ck->f22 = 0;
                local_1Ck->f24 = 0;
                local_1Ck->f26 = 0x3a98;
            }
            local_14d = (local_Ch << 12) / 15;
            local_18f = func_00477DDF(local_14d, -511);
            local_4i = local_18f * 0x600 >> 12;
            local_8g = (0 * local_4i >> 12) + 0x1388;
            local_1Ck->f44 = (local_14d * 0x400 >> 12) - 0x400;
            local_18f = func_00477DDF(local_14d, -511);
            local_1Ck->f4E = (local_18f * 0xff8 >> 12) + 8;
            local_1Ck->f52 = 0x1000 - local_18f;
        } else {
            local_Ch -= 15;
            if (local_Ch < 31) {
                if (!local_Ch) {
                    local_1Ck->f4E = 0x1000;
                    local_1Ck->f52 = 0;
                    local_1Ck->f44 = 0;
                }
                if (local_Ch > 15) {
                    local_14d = (local_Ch - 15 << 12) / 16;
                    local_1Ck->f42 = local_14d * 0x800 >> 12;
                    local_1Ck->f40 = local_14d * 768 >> 12;
                }
                local_4i = 0x600;
                local_8g = 0x1388;
            } else {
                local_Ch -= 31;
                if (local_Ch < 25) {
                    local_14d = (local_Ch << 12) / 25;
                    local_18f = func_00477DDF(local_14d, 767);
                    local_4i = (0 * local_4i >> 12) + 0x600;
                    local_8g = (local_18f * 0x1388 >> 12) + 0x1388;
                    local_18f = func_00477DDF(local_14d, -511);
                    local_1Ck->f4E = (local_18f * -0xff8 >> 12) + 0x1000;
                    local_1Ck->f52 = local_18f;
                } else {
                    local_10c->f00 = 0xffff;
                    return;
                }
            }
        }
        func_00662598((P_009E5084 *)D_007EB980, (S_005D2B8F_C *)((int)D_00A4A268 + 24));
        D_00A4A268->f00 = func_00661FBD(local_4i) * local_8g >> 12;
        D_00A4A268->f02 = func_00661FF8(local_4i) * local_8g >> 12;
        D_00A4A268->f04 = 0;
        D_00A4A268->f10 = 0x1000;
        D_00A4A268->f08 = 0x1000;
        D_00A4A268->f0C = 0x800;
        func_00662E50((S_005D2B8F_C *)((int)D_00A4A268 + 24), (P_00A97BB4 *)((int)D_00A4A268 + 8));
        func_006617FF((S_005D2B8F_C *)((int)D_00A4A268 + 24), D_00A4A268, (P_00BADF18 *)D_00A4A268);
        local_1Ck->f2A = D_00A4A268->f00;
        local_1Ck->f2C = D_00A4A268->f02;
        local_1Ck->f2E = D_00A4A268->f04 + 0x3a98;
        func_0047BD9F(local_1Ck);
        local_10c->f02++;
    }
}

/* @draft 0x0047E695 ff7 func_0047E695 */
void func_0047E695(void)
{
    S_0047E695_m8 *local_8a;
    S_0047E695_m4 *local_4i;

    local_4i = (S_0047E695_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = (S_0047E695_m8 *)(func_005BEBC0((int)func_0047E763) * 32 + (int)&D_00BECDC8[0].f00);
        }
        if (local_4i->f02 == 10) {
            local_8a = (S_0047E695_m8 *)(func_005BEBC0((int)func_0047E889) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f10 = 0;
            local_8a->f0E = 0;
            local_8a->f0C = 0;
        }
        if (local_4i->f02 == 20) {
            func_0047BDB3();
        }
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x0047E763 ff7 func_0047E763 */
void func_0047E763(void)
{
    int local_10i;
    S_0047E763_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_0047E763_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8e = local_Cd->f02;
    if (local_8e < 10) {
        local_10i = (local_8e << 12) / 10;
        local_10i = func_00477DDF(local_10i, 511);
        local_4i = (local_10i * -0x2f00 >> 12) + 0x3000;
    } else {
        local_8e -= 10;
        if (local_8e < 10) {
            local_10i = (local_8e << 12) / 10;
            local_10i = func_00477DDF(local_10i, 0);
            local_4i = (local_10i * -256 >> 12) + 256;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_0047C254((P_009E5084 *)D_00A76AC0, local_4i, -1000);
    D_007EB960 = func_00688905(1, D_00A76A78);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EB960, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x0047E889 ff7 func_0047E889 */
void func_0047E889(void)
{
    int local_Cb;
    S_0047E889_m8 *local_8;
    int local_4i;

    local_8 = (S_0047E889_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A558A8 & 1)) {
        D_00A558A8 |= 1;
        D_00A4A300 = (P_00A97BB4 *)func_00660AC0(0);
    }
    if (local_8->f02 <= 1) {
        D_007EB974 &= ~0x8;
        D_007EB97A = 0;
    }
    local_4i = local_8->f02;
    if (local_4i < 10) {
    } else {
        local_4i -= 10;
        if (local_4i < 10) {
            if (!local_4i) {
                D_007EB974 |= 8;
            }
            local_Cb = (local_4i << 12) / 10;
            D_007EB97A = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    if (D_007EB974 & 8) {
        D_007EB970 = func_00688905(8, D_00A76A78);
    } else {
        D_007EB970 = func_00688905(7, D_00A76A78);
    }
    local_Cb = (local_8->f02 << 12) / 20;
    local_Cb = func_00477DDF(local_Cb, 752);
    D_00A4A300->f08 = local_Cb * 0x1400 >> 12;
    D_00A4A300->f04 = D_00A4A300->f08;
    D_00A4A300->f00 = D_00A4A300->f04;
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00A4A300 + 16));
    D_00A4A300->f2A = 0;
    D_00A4A300->f26 = 0;
    D_00A4A300->f22 = 0;
    func_00662E50((S_005D2B8F_C *)((int)D_00A4A300 + 16), D_00A4A300);
    func_00661945((S_005D2B8F_C *)D_00A557D8, (char *)((int)D_00A4A300 + 16), (S_00660E0B_8 *)((int)D_00A4A300 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A4A300 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A4A300 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EB970, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f0C = local_8->f0C;
        local_8->f0E = local_8->f0E;
        local_8->f10 = local_8->f10;
        local_8->f02++;
    }
}

/* @draft 0x0047EB02 ff7 func_0047EB02 */
void func_0047EB02(void)
{
    S_0047B75D_8 *local_1Ck;
    int local_18f;
    int local_14d;
    S_0047EB02_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int unused_4m;

    local_10c = (S_0047EB02_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A3C0 & 1)) {
        D_00A4A3C0 |= 1;
        D_00A76A30 = (P_00BADF18 *)func_00660AC0(0);
    }
    local_1Ck = local_10c->f14;
    if (local_10c->f02) {
        func_0047B75D(local_1Ck);
    } else {
        local_1Ck->f00 |= 1;
    }
    if (local_10c->f02 == 5) {
        func_0047AF3A(local_1Ck, 46, (int)D_007EB9D8);
        func_0047AF3A(local_1Ck, 46, (int)D_007EB9F0);
    }
    if (!D_00DB2454) {
        if (local_10c->f02 == 26) {
            func_0047BEAA(local_1Ck);
            func_005BEBC0((int)func_0047EE0E);
            func_005BEBC0((int)func_0047BE3B);
            func_0047BDB3();
        }
        local_Ch = local_10c->f02;
        if (local_Ch < 37) {
            local_14d = (local_10c->f02 << 12) / 37;
            local_18f = func_00477DDF(local_14d, -976);
            local_8g = (local_18f * -0x3a98 >> 12) + 0x2710;
            if (local_Ch < 12) {
                if (!local_Ch) {
                    local_1Ck->f22 = 512;
                }
                local_14d = (local_Ch << 12) / 12;
                local_18f = func_00477DDF(local_14d, -511);
                local_1Ck->f4E = local_18f << 12 >> 12;
                local_1Ck->f52 = 0x1000 - local_18f;
            } else {
                local_Ch -= 12;
                if (local_Ch < 25 && !local_Ch) {
                    local_1Ck->f4E = 0x1000;
                    local_1Ck->f52 = 0;
                }
            }
        } else {
            local_Ch -= 37;
            if (local_Ch < 14) {
                local_14d = (local_Ch << 12) / 14;
                local_18f = func_00477DDF(local_14d, -511);
                local_1Ck->f4E = (local_18f * -0x1000 >> 12) + 0x1000;
                local_1Ck->f52 = local_18f;
                local_18f = func_00477DDF(local_14d, 0x3ff);
                local_8g = (local_18f * -0x2710 >> 12) - 0x1388;
            } else {
                local_10c->f00 = 0xffff;
                return;
            }
        }
        func_00662598((P_009E5084 *)D_00A76AC8, (S_005D2B8F_C *)((int)D_00A76A30 + 24));
        D_00A76A30->f00 = 0;
        D_00A76A30->f02 = 0;
        D_00A76A30->f04 = local_8g;
        func_006617FF((S_005D2B8F_C *)((int)D_00A76A30 + 24), (P_009E5084 *)D_00A76A30, D_00A76A30);
        local_1Ck->f2A = D_00A76A30->f00;
        local_1Ck->f2C = D_00A76A30->f02 - 500;
        local_1Ck->f2E = D_00A76A30->f04 + 0x2710;
        func_0047BD9F(local_1Ck);
        local_10c->f02++;
    }
}

/* @draft 0x0047EE0E ff7 func_0047EE0E */
void func_0047EE0E(void)
{
    int local_8a;
    S_0047EE0E_m4 *local_4i;

    local_4i = (S_0047EE0E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            for (local_8a = 0; local_8a < 10; local_8a++) {
                if (D_00A4A3BC & 1 << local_8a) {
                    func_0047C075(local_8a, D_00BD2828[local_8a].f2B, (P_00BADF18 *)((int)D_00A55848 + local_8a * 8));
                }
            }
        }
        func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_0047EEDE);
        local_4i->f02++;
        if (local_4i->f02 >= 1) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0047EEDE ff7 func_0047EEDE */
void func_0047EEDE(int arg0)
{
    D_007EB9B8 = func_00688905(4, D_00A76A78);
    func_0047C431((int)&D_007EB9B8, (S_0047C431_C *)((int)D_00A55848 + arg0 * 8));
}

/* @draft 0x0047EF10 ff7 func_0047EF10 */
void func_0047EF10(void)
{
    int local_20k;
    S_0047B75D_8 *local_1Cl;
    int local_18g;
    int local_14e;
    S_0047EF10_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_10c = (S_0047EF10_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A364 & 1)) {
        D_00A4A364 |= 1;
        D_00A4A34C = (P_009E5084 *)func_00660AC0(0);
    }
    local_1Cl = local_10c->f14;
    if (local_10c->f02) {
        func_0047B75D(local_1Cl);
    } else {
        func_0047AF3A(local_1Cl, 95, (int)D_007EBA38);
        func_0047AF3A(local_1Cl, 95, (int)D_007EBA50);
    }
    if (!D_00DB2454) {
        if (local_10c->f02 == 71) {
            local_20k = func_005BEBC0((int)func_0047F280) * 32 + (int)&D_00BECDC8[0].f00;
            func_00477F31(30, (P_00BADF18 *)(local_20k + 4));
        }
        local_Ch = local_10c->f02;
        if (local_Ch < 40) {
            if (!local_Ch) {
                local_1Cl->f50 = 1;
                local_1Cl->f22 = 0;
                local_1Cl->f24 = 0;
                local_1Cl->f26 = 0x4e20;
            }
            local_14e = (local_Ch << 12) / 40;
            local_18g = func_00477DDF(local_14e, -976);
            local_4i = (local_18g * 896 >> 12) + 768;
            local_8g = (local_18g * 0x1b58 >> 12) + 0x1388;
            local_18g = func_00477DDF(local_14e, -511);
            local_1Cl->f4E = (local_18g * 0xff8 >> 12) + 8;
            local_1Cl->f52 = 0x1000 - local_18g;
        } else {
            local_Ch -= 40;
            if (local_Ch < 40) {
                if (!local_Ch) {
                    local_1Cl->f4E = 0x1000;
                    local_1Cl->f52 = 0;
                }
                local_4i = 0x680;
                local_8g = 0x2ee0;
            } else {
                local_Ch -= 40;
                if (local_Ch < 15) {
                    local_14e = (local_Ch << 12) / 15;
                    local_18g = func_00477DDF(local_14e, 767);
                    local_4i = (0 * local_4i >> 12) + 0x680;
                    local_8g = (local_18g * 0x1f40 >> 12) + 0x2ee0;
                } else {
                    local_10c->f00 = 0xffff;
                    return;
                }
            }
        }
        func_00662598((P_009E5084 *)D_007EBA30, (S_005D2B8F_C *)((int)D_00A4A34C + 24));
        D_00A4A34C->f00 = func_00661FBD(local_4i) * local_8g >> 12;
        D_00A4A34C->f02 = func_00661FF8(local_4i) * local_8g >> 12;
        D_00A4A34C->f04 = 0;
        D_00A4A34C->f10 = 0x1000;
        D_00A4A34C->f08 = 0x1000;
        D_00A4A34C->f0C = 0x800;
        func_00662E50((S_005D2B8F_C *)((int)D_00A4A34C + 24), (P_00A97BB4 *)((int)D_00A4A34C + 8));
        func_006617FF((S_005D2B8F_C *)((int)D_00A4A34C + 24), D_00A4A34C, (P_00BADF18 *)D_00A4A34C);
        local_1Cl->f2A = D_00A4A34C->f00;
        local_1Cl->f2C = D_00A4A34C->f02;
        local_1Cl->f2E = D_00A4A34C->f04 + 0x4e20;
        if (local_1Cl->f2E > 0x4e20) {
            local_1Cl->f44 = 0x800;
        } else {
            local_1Cl->f44 = 0;
        }
        func_0047BD9F(local_1Cl);
        local_10c->f02++;
    }
}

/* @draft 0x0047F280 ff7 func_0047F280 */
void func_0047F280(void)
{
    int local_14i;
    S_0047F280_m10 *local_10d;
    int local_Cf;
    S_0047F280_m8 *local_8f;
    int local_4i;

    local_8f = (S_0047F280_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!local_8f->f02) {
        local_10d = (S_0047F280_m10 *)(func_005BEBC0((int)func_0047F47F) * 32 + (int)&D_00BECDC8[0].f00);
        local_10d->f04 = local_8f->f04 << 13 >> 12;
        local_10d->f06 = local_8f->f06 << 13 >> 12;
        local_10d->f08 = local_8f->f08 << 13 >> 12;
        local_10d->f0C = -local_10d->f04 / 30;
        local_10d->f0E = -local_10d->f06 / 30;
        local_10d->f10 = -local_10d->f08 / 30;
    }
    if (local_8f->f02 >= 30 && local_8f->f02 < 40) {
        local_4i = local_8f->f02 - 30;
        local_Cf = (local_4i * 128 & 0xff) + 128;
        while (local_Cf >= 256) {
            local_10d = (S_0047F280_m10 *)(func_005BEBC0((int)func_0047F9C1) * 32 + (int)&D_00BECDC8[0].f00);
            local_10d->f04 = rand() % 0x1770 - 0xbb8;
            local_10d->f06 = 0;
            local_10d->f08 = rand() % 0x1770 - 0xbb8;
            if (0) {
                local_14i = 0x1000;
            } else {
                local_14i = rand() % 0x800 + 0x800;
            }
            local_10d->f1C = local_14i;
            local_Cf -= 256;
        }
    }
    if (local_8f->f02 == 30) {
        func_0047BDB3();
    }
    if (local_8f->f02 == 35) {
        local_8f->f00 = 0xffff;
    }
    local_8f->f02++;
}

/* @draft 0x0047F47F ff7 func_0047F47F */
void func_0047F47F(void)
{
    int local_18;
    int local_14g;
    S_0047F47F_m10 *local_10e;
    int local_Cg;
    S_0047F47F_m8 *local_8g;
    int local_4i;

    local_8g = (S_0047F47F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A2A8 & 1)) {
        D_00A4A2A8 |= 1;
        D_00A4A2D4 = (P_00A4A2D4 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    local_Cg = (local_8g->f02 * 256 & 0xff) + 256;
    while (local_Cg >= 256) {
        local_10e = (S_0047F47F_m10 *)(func_005BEBC0((int)func_0047F737) * 32 + (int)&D_00BECDC8[0].f00);
        D_00A4A2D4->f00 = rand() % 0x1f40 - 0xfa0;
        D_00A4A2D4->f02 = 0;
        D_00A4A2D4->f04 = rand() % 0x1f40 - 0xfa0;
        local_10e->f04 = D_007EBA18 + D_00A4A2D4->f00;
        local_10e->f06 = D_007EBA1A;
        local_10e->f08 = D_007EBA1C + D_00A4A2D4->f04;
        D_00A4A2D4->f00 = D_00A76AD0 - D_007EBA18 + (0 * local_4i >> 12);
        D_00A4A2D4->f02 = D_00A76AD2 - D_007EBA1A;
        D_00A4A2D4->f04 = D_00A76AD4 - D_007EBA1C + (0 * local_4i >> 12);
        if (0) {
            local_14g = 0x1800;
        } else {
            local_14g = rand() % 0x400 + 0x1400;
        }
        local_4i = local_14g;
        local_10e->f0C = D_00A4A2D4->f00 * local_4i >> 12;
        local_10e->f0E = D_00A4A2D4->f02 * local_4i >> 12;
        local_10e->f10 = D_00A4A2D4->f04 * local_4i >> 12;
        local_10e->f14 = rand() & 0xffffff;
        local_10e->f18 = rand() % 4 - 2;
        local_10e->f19 = rand() % 4 - 2;
        local_10e->f1A = rand() % 4 - 2;
        if (0) {
            local_18 = 0x3000;
        } else {
            local_18 = rand() % 0x1000 + 0x2000;
        }
        local_10e->f1C = local_18;
        local_Cg -= 256;
    }
    local_8g->f02++;
    if (local_8g->f02 >= 10) {
        local_8g->f00 = 0xffff;
    }
}

/* @draft 0x0047F737 ff7 func_0047F737 */
void func_0047F737(void)
{
    int local_Cb;
    int local_8;
    S_0047F737_m4 *local_4i;

    local_4i = (S_0047F737_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A29C & 1)) {
        D_00A4A29C |= 1;
        D_00A76A5C = (P_009E5084 *)func_00660AC0(0);
    }
    local_8 = (local_4i->f02 << 12) / 30;
    local_Cb = func_00477DDF(local_8, 480);
    D_00A76A5C->f00 = local_4i->f14 * 16;
    D_00A76A5C->f02 = local_4i->f15 * 16;
    D_00A76A5C->f04 = local_4i->f16 * 16;
    func_00662598(D_00A76A5C, (S_005D2B8F_C *)((int)D_00A76A5C + 24));
    D_00A76A5C->f2A = local_4i->f04 + (local_4i->f0C * local_Cb >> 12);
    D_00A76A5C->f2E = local_4i->f06 + (local_4i->f0E * local_Cb >> 12);
    D_00A76A5C->f32 = local_4i->f08 + (local_4i->f10 * local_Cb >> 12);
    local_Cb = func_00477DDF(local_8, -480);
    D_00A76A5C->f10 = local_4i->f1C * ((local_Cb * -0x1000 >> 12) + 0x1000) >> 12;
    D_00A76A5C->f0C = D_00A76A5C->f10;
    D_00A76A5C->f08 = D_00A76A5C->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00A76A5C + 24), (P_00A97BB4 *)((int)D_00A76A5C + 8));
    func_00661945((S_005D2B8F_C *)D_00A557D8, (char *)((int)D_00A76A5C + 24), (S_00660E0B_8 *)((int)D_00A76A5C + 24));
    func_00663133((S_00663133_8 *)((int)D_00A76A5C + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A76A5C + 24));
    D_007EBA08 = func_00688905(9, D_00A76A78);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EBA08, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f14 += local_4i->f18;
            local_4i->f15 += local_4i->f19;
            local_4i->f16 += local_4i->f1A;
        }
    }
}

/* @draft 0x0047F9C1 ff7 func_0047F9C1 */
void func_0047F9C1(void)
{
    int local_10i;
    S_0047F9C1_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_0047F9C1_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8e = local_Cd->f02;
    if (local_8e < 5) {
        local_10i = (local_8e << 12) / 5;
        local_10i = func_00477DDF(local_10i, 511);
        local_4i = local_Cd->f1C * local_10i >> 12;
    } else {
        local_8e -= 5;
        if (local_8e < 5) {
            local_10i = (local_8e << 12) / 5;
            local_10i = func_00477DDF(local_10i, -511);
            local_4i = local_Cd->f1C * (0x1000 - local_10i) >> 12;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    func_0047C254((P_009E5084 *)((int)local_Cd + 4), local_4i, -500);
    D_007EBA20 = func_00688905(1, D_00A76A78);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EBA20, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x0047FAED ff7 func_0047FAED */
void func_0047FAED(void)
{
    S_0047B75D_8 *local_1Ck;
    int local_18f;
    int local_14d;
    S_0047FAED_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_10c = (S_0047FAED_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A3C8 & 1)) {
        D_00A4A3C8 |= 1;
        D_00A557D0 = (P_009E5084 *)func_00660AC0(0);
    }
    local_1Ck = local_10c->f14;
    if (local_10c->f02) {
        func_0047B75D(local_1Ck);
    } else {
        func_0047AF3A(local_1Ck, 76, (int)D_007EBA90);
        func_0047AF3A(local_1Ck, 76, (int)D_007EBAA8);
    }
    if (!D_00DB2454) {
        if (local_10c->f02 == 51) {
            func_0047BEAA(local_1Ck);
            func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_0047FEE1);
            func_005BEBC0((int)func_0047BE3B);
            func_0047BDB3();
        }
        local_Ch = local_10c->f02;
        if (local_Ch < 25) {
            if (!local_Ch) {
                local_1Ck->f22 = 0xfc00;
                local_1Ck->f24 = 0;
                local_1Ck->f26 = 0x800;
            }
            local_14d = (local_Ch << 12) / 25;
            local_18f = func_00477DDF(local_14d, 752);
            local_4i = (local_18f * 0x600 >> 12) + 512;
            local_8g = (local_18f * -1000 >> 12) + 0x1388;
            local_18f = func_00477DDF(local_14d, -511);
            local_1Ck->f4E = (local_18f * 0xff8 >> 12) + 8;
            local_1Ck->f52 = 0x1000 - local_18f;
        } else {
            local_Ch -= 25;
            if (local_Ch < 10) {
                if (!local_Ch) {
                    local_1Ck->f4E = 0x1000;
                    local_1Ck->f52 = 0;
                }
                local_4i = 0x800;
                local_8g = 0xfa0;
                local_14d = (local_Ch << 12) / 10;
                local_18f = func_00477DDF(local_14d, 767);
                local_1Ck->f22 = (local_18f * -0x400 >> 12) - 0x400;
            } else {
                local_Ch -= 10;
                if (local_Ch < 41) {
                    if (!local_Ch) {
                        local_1Ck->f22 = 0xf800;
                    }
                    local_14d = (local_Ch << 12) / 41;
                    local_18f = func_00477DDF(local_14d, -752);
                    local_4i = (0 * local_4i >> 12) + 0x800;
                    local_8g = (local_18f * -0x36b0 >> 12) + 0xfa0;
                    if (local_Ch > 26) {
                        local_14d = (local_Ch - 26 << 12) / 15;
                        local_18f = func_00477DDF(local_14d, -511);
                        local_1Ck->f4E = (local_18f * -0xff8 >> 12) + 0x1000;
                        local_1Ck->f52 = local_18f;
                    }
                } else {
                    local_10c->f00 = 0xffff;
                    return;
                }
            }
        }
        func_00662598((P_009E5084 *)D_007EBA88, (S_005D2B8F_C *)((int)D_00A557D0 + 24));
        D_00A557D0->f00 = func_00661FBD(local_4i) * local_8g >> 12;
        D_00A557D0->f02 = func_00661FF8(local_4i) * local_8g >> 12;
        D_00A557D0->f04 = 0;
        D_00A557D0->f10 = 0x1000;
        D_00A557D0->f08 = 0x1000;
        D_00A557D0->f0C = 0x1000;
        func_00662E50((S_005D2B8F_C *)((int)D_00A557D0 + 24), (P_00A97BB4 *)((int)D_00A557D0 + 8));
        func_006617FF((S_005D2B8F_C *)((int)D_00A557D0 + 24), D_00A557D0, (P_00BADF18 *)D_00A557D0);
        local_1Ck->f2A = D_00A557D0->f00;
        local_1Ck->f2C = D_00A557D0->f02;
        local_1Ck->f2E = D_00A557D0->f04 + 0x2710;
        func_0047BD9F(local_1Ck);
        local_10c->f02++;
    }
}

/* @draft 0x0047FEE1 ff7 func_0047FEE1 */
void func_0047FEE1(int arg0)
{
    int local_8i[2];

    D_007EBA68 = func_00688905(5, D_00A76A78);
    func_0047C075(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8i);
    func_0047C431((int)&D_007EBA68, (S_0047C431_C *)(int)local_8i);
}

/* @draft 0x0047FF32 ff7 func_0047FF32 */
void func_0047FF32(void)
{
    S_0047B75D_8 *local_1Ck;
    int local_18g;
    int local_14e;
    S_0047FF32_m10 *local_10;
    int local_Cj;
    int unused_8l[2];

    local_10 = (S_0047FF32_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A76A48 & 1)) {
        D_00A76A48 |= 1;
        D_00A4A35C = (P_00A4A35C *)func_00660AC0(0);
    }
    local_1Ck = local_10->f14;
    if (local_10->f02) {
        func_0047B75D(local_1Ck);
    } else {
        func_0047AF3A(local_1Ck, 72, (int)D_007EBB28);
    }
    if (!D_00DB2454) {
        if (local_10->f02 == 56) {
            func_0047BEAA(local_1Ck);
            func_00480201();
            func_005BEBC0((int)func_0047BE3B);
            func_0047BDB3();
        }
        local_Cj = local_10->f02;
        if (local_Cj < 18) {
            local_14e = (local_Cj << 12) / 18;
            local_18g = func_00477DDF(local_14e, 976);
            D_00A4A35C->f00 = 0 * local_Cj >> 12;
            D_00A4A35C->f02 = (local_18g * -0x1770 >> 12) + 0x1388;
            D_00A4A35C->f04 = (0 * local_Cj >> 12) + 0xbb8;
            local_18g = func_00477DDF(local_14e, 976);
            local_1Ck->f4E = (local_18g * 0xff8 >> 12) + 8;
            local_1Ck->f52 = 0x1000 - local_18g;
        } else {
            local_Cj -= 18;
            if (local_Cj < 38) {
                if (!local_Cj) {
                    local_1Ck->f4E = 0x1000;
                    local_1Ck->f52 = 0;
                }
                D_00A4A35C->f00 = 0;
                D_00A4A35C->f02 = 0xfc18;
                D_00A4A35C->f04 = 0xbb8;
            } else {
                local_Cj -= 38;
                if (local_Cj < 16) {
                    local_14e = (local_Cj << 12) / 16;
                    local_18g = func_00477DDF(local_14e, -976);
                    D_00A4A35C->f00 = 0 * local_Cj >> 12;
                    D_00A4A35C->f02 = (local_18g * -0x2328 >> 12) - 1000;
                    D_00A4A35C->f04 = (0 * local_Cj >> 12) + 0xbb8;
                    local_18g = func_00477DDF(local_14e, -976);
                    local_1Ck->f4E = (local_18g * -0xff8 >> 12) + 0x1000;
                    local_1Ck->f52 = local_18g;
                } else {
                    local_10->f00 = 0xffff;
                    return;
                }
            }
        }
        local_1Ck->f2A = D_00A4A35C->f00;
        local_1Ck->f2C = D_00A4A35C->f02;
        local_1Ck->f2E = D_00A4A35C->f04 + 0x2710;
        func_0047BD9F(local_1Ck);
        local_10->f02++;
    }
}

/* @draft 0x00480201 ff7 func_00480201 */
void func_00480201(void)
{
    D_007EBB00 = func_00688905(10, D_00A76A78);
    func_0047C431((int)&D_007EBB00, (S_0047C431_C *)D_007EBB20);
    func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_00480246);
}

/* @draft 0x00480246 ff7 func_00480246 */
void func_00480246(int arg0)
{
    int local_8i[2];

    D_007EBAC0 = func_00688905(5, D_00A76A78);
    D_007EBAE0 = func_00688905(5, D_00A76A78);
    func_0047C075(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8i);
    func_0047C431((int)&D_007EBAC0, (S_0047C431_C *)(int)local_8i);
    func_0047C431((int)&D_007EBAE0, (S_0047C431_C *)(int)local_8i);
}

/* @draft 0x004802BE ff7 func_004802BE */
void func_004802BE(void)
{
    S_0047B75D_8 *local_1Ck;
    int local_18f;
    int local_14d;
    S_004802BE_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_10c = (S_004802BE_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A760D8 & 1)) {
        D_00A760D8 |= 1;
        D_00A76A3C = (P_009E5084 *)func_00660AC0(0);
    }
    local_1Ck = local_10c->f14;
    if (local_10c->f02) {
        func_0047B75D(local_1Ck);
    } else {
        func_0047AF3A(local_1Ck, 71, (int)D_007EBB88);
    }
    if (!D_00DB2454) {
        if (local_10c->f02 == 56) {
            func_0047BEAA(local_1Ck);
            func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_0048066E);
            func_005BEBC0((int)func_0047BE3B);
            func_0047BDB3();
        }
        local_Ch = local_10c->f02;
        if (local_Ch < 30) {
            if (!local_Ch) {
                local_1Ck->f50 = 1;
                local_1Ck->f22 = 0;
                local_1Ck->f24 = 0;
                local_1Ck->f26 = 0x3a98;
            }
            local_14d = (local_Ch << 12) / 30;
            local_18f = func_00477DDF(local_14d, -752);
            local_4i = local_18f * 0x800 >> 12;
            local_8g = (0 * local_4i >> 12) + 0x1388;
            local_1Ck->f44 = (local_18f * -0x400 >> 12) + 0x400;
            local_1Ck->f40 = local_1Ck->f44;
            local_18f = func_00477DDF(local_14d, -752);
            local_1Ck->f4E = (local_18f * 0xff8 >> 12) + 8;
            local_1Ck->f52 = 0x1000 - local_18f;
        } else {
            local_Ch -= 30;
            if (local_Ch < 11) {
                if (!local_Ch) {
                    local_1Ck->f50 = 2;
                    local_1Ck->f22 = 0 - local_1Ck->f2A;
                    local_1Ck->f24 = 0 - local_1Ck->f2C;
                    local_1Ck->f26 = 0x3a98 - local_1Ck->f2E;
                    local_1Ck->f44 = 0;
                    local_1Ck->f40 = 0;
                    local_1Ck->f4E = 0x1000;
                    local_1Ck->f52 = 0;
                }
                local_4i = 0x800;
                local_8g = 0x1388;
            } else {
                local_Ch -= 11;
                if (local_Ch < 30) {
                    local_14d = (local_Ch << 12) / 30;
                    local_18f = func_00477DDF(local_14d, -0x3f0);
                    local_4i = (0 * local_4i >> 12) + 0x800;
                    local_8g = (local_18f * -0x3a98 >> 12) + 0x1388;
                } else {
                    local_10c->f00 = 0xffff;
                    return;
                }
            }
        }
        func_00662598((P_009E5084 *)D_007EBB80, (S_005D2B8F_C *)((int)D_00A76A3C + 24));
        D_00A76A3C->f00 = func_00661FBD(local_4i) * local_8g >> 12;
        D_00A76A3C->f02 = func_00661FF8(local_4i) * local_8g >> 12;
        D_00A76A3C->f04 = 0;
        D_00A76A3C->f10 = 0x1000;
        D_00A76A3C->f08 = 0x1000;
        D_00A76A3C->f0C = 0x800;
        func_00662E50((S_005D2B8F_C *)((int)D_00A76A3C + 24), (P_00A97BB4 *)((int)D_00A76A3C + 8));
        func_006617FF((S_005D2B8F_C *)((int)D_00A76A3C + 24), D_00A76A3C, (P_00BADF18 *)D_00A76A3C);
        local_1Ck->f2A = D_00A76A3C->f00;
        local_1Ck->f2C = D_00A76A3C->f02;
        local_1Ck->f2E = D_00A76A3C->f04 + 0x3a98;
        func_0047BD9F(local_1Ck);
        local_10c->f02++;
    }
}

/* @draft 0x0048066E ff7 func_0048066E */
void func_0048066E(int arg0)
{
    int local_8i[2];

    D_007EBB40 = func_00688905(5, D_00A76A78);
    D_007EBB60 = func_00688905(5, D_00A76A78);
    func_0047C075(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8i);
    func_0047C431((int)&D_007EBB40, (S_0047C431_C *)(int)local_8i);
    func_0047C431((int)&D_007EBB60, (S_0047C431_C *)(int)local_8i);
}

/* @draft 0x004806E6 ff7 func_004806E6 */
void func_004806E6(void)
{
    S_0047B75D_8 *local_18i;
    int local_14d;
    S_004806E6_m10 *local_10c;
    int local_Ci;
    int unused_8l[2];

    local_10c = (S_004806E6_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18i = local_10c->f14;
    if (local_10c->f02) {
        func_0047B75D(local_18i);
    } else {
        func_0047AF3A(local_18i, 120, (int)D_007EBC10);
    }
    if (!D_00DB2454) {
        if (local_10c->f02 == 110) {
            func_005BEBC0((int)func_004808B6);
        }
        if (local_10c->f02 == 112) {
            func_005BFCAE(D_00A4A3BC, 0, 0, (int)func_00480A59);
            func_0047BEAA(local_18i);
            func_0047BDB3();
        }
        local_Ci = local_10c->f02;
        if (local_Ci < 48) {
            if (!local_Ci) {
                local_18i->f2A = 0;
                local_18i->f2E = 0xec78;
                local_18i->f24 = 0x800;
            }
            local_14d = (local_Ci << 12) / 48;
            local_14d = func_00477DDF(local_14d, 384);
            local_18i->f2C = (local_14d * -0x2ee0 >> 12) + 0x2710;
            local_18i->f52 = 0x1000 - local_14d;
            local_18i->f4E = local_14d;
        } else {
            local_Ci -= 48;
            if (local_Ci < 18) {
                if (!local_Ci) {
                    local_18i->f2C = 0xf830;
                    local_18i->f52 = 0;
                    local_18i->f4E = 0x1000;
                }
                if (local_Ci == 5) {
                    func_005BEBC0((int)func_00480AAA);
                }
            } else {
                local_Ci -= 18;
                if (local_Ci < 54) {
                } else {
                    local_10c->f00 = 0xffff;
                    return;
                }
            }
        }
        if (local_10c->f02 < 48 || local_10c->f02 >= 66) {
            func_0047BD9F(local_18i);
        }
        local_10c->f02++;
    }
}

/* @draft 0x004808B6 ff7 func_004808B6 */
void func_004808B6(void)
{
    int local_Cb;
    S_004808B6_m8 *local_8;
    int local_4i;

    local_8 = (S_004808B6_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8->f02;
    if (local_4i < 4) {
        local_Cb = (local_4i << 12) / 4;
        D_007EBBC0 = local_Cb * 512 >> 12;
        D_007EBBB8 = D_007EBBC0;
        D_007EBBB0 = D_007EBBB8;
    } else {
        local_4i -= 4;
        if (local_4i < 4) {
            D_007EBBC0 = 512;
            D_007EBBB8 = D_007EBBC0;
            D_007EBBB0 = D_007EBBB8;
        } else {
            local_4i -= 4;
            if (local_4i < 15) {
                local_Cb = (local_4i << 12) / 15;
                local_Cb = func_00477DDF(local_Cb, 0x3ff);
                D_007EBBB0 = (local_Cb * 0x1600 >> 12) + 512;
                D_007EBBC0 = 512;
                D_007EBBB8 = D_007EBBC0;
                if (local_4i == 11) {
                    func_005BFAB7(4);
                }
            } else {
                func_005BFBAC(5);
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    func_00663133((S_00663133_8 *)&D_007EBBB0);
    func_006631C7((S_00660E0B_8 *)&D_007EBBB0);
    D_007EBBA0 = func_00688905(6, D_00A76A78);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EBBA0, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00480A59 ff7 func_00480A59 */
void func_00480A59(int arg0)
{
    int local_8i[2];

    D_007EBBD0 = func_00688905(10, D_00A76A78);
    func_0047C075(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)(int)local_8i);
    func_0047C431((int)&D_007EBBD0, (S_0047C431_C *)(int)local_8i);
}

/* @draft 0x00480AAA ff7 func_00480AAA */
void func_00480AAA(void)
{
    int local_10i;
    int local_Cd;
    S_00480AAA_m8 *local_8e;
    int local_4i;

    local_8e = (S_00480AAA_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A298 & 1)) {
        D_00A4A298 |= 1;
        D_00A4A358 = func_00660AC0(0);
    }
    local_4i = local_8e->f02;
    if (local_4i < 5) {
        local_Cd = (local_4i << 12) / 5;
        local_10i = func_00477DDF(local_Cd, 496);
        D_00A76AE8 = local_10i * 0x400 >> 12;
        D_00A76AE0 = D_00A76AE8;
        D_00A76AD8 = D_00A76AE0;
    } else {
        local_4i -= 5;
        if (local_4i < 20) {
            local_Cd = (local_4i << 12) / 20;
            local_10i = func_00477DDF(local_Cd, -496);
            D_00A76AD8 = (local_10i * 0x7c00 >> 12) + 0x400;
            local_10i = func_00477DDF(local_Cd, 0x4ff);
            D_00A76AE0 = (local_10i * -0x400 >> 12) + 0x400;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)D_00A557D8);
    func_006631C7((S_00660E0B_8 *)D_00A557D8);
    func_0066298C((P_009E5084 *)D_007EBC00, (P_00A21A58 *)((int)D_00A4A358 + 18), (int *)((int)D_00A4A358 + 60));
    func_0066298C((P_009E5084 *)D_007EBC08, (P_00A21A58 *)((int)D_00A4A358 + 48), (int *)((int)D_00A4A358 + 60));
    func_00663133((S_00663133_8 *)&D_00A76AD8);
    func_006631C7((S_00660E0B_8 *)D_00A4A358);
    D_007EBBF0 = func_00688905(1, D_00A76A78);
    func_005D1AB4(2, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EBBF0, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    func_006631C7((S_00660E0B_8 *)((int)D_00A4A358 + 30));
    func_005D1AB4(2, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EBBF0, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x00480D01 ff7 func_00480D01 */
void func_00480D01(void)
{
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00480D3D((int)D_007EBD38);
    func_00480D3D((int)D_007EBD6C);
    *local_4i = 0xffff;
}

/* @draft 0x00480D3D ff7 func_00480D3D */
void func_00480D3D(int arg0)
{
    S_00480D3D_m4 *local_4i;

    local_4i = (S_00480D3D_m4 *)(func_005BEBC0((int)func_00480D69) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
}

/* A colour, copied whole. */
struct ColorWord {
    u8 r;
    u8 g;
    u8 b;
    u8 code;
};

/* WHAT IT DOES: Fades a drawn object in, holds it and fades it out while it turns.
 * HOW: The three phases have their lengths in the record of the object. The colour is blended from and to
 *      black, or copied whole while it is held. The angles move on by their speed every frame.
 * Entry: nothing. Exit: nothing; the task is ended or its frame count goes up. */
/* @implements 0x00480D69 ff7 func_00480D69 */
void func_00480D69(void)
{
    int local_10i;
    S_00480D69_mC *local_Cd;
    S_00480D69_m8 *local_8e;
    int local_4i;

    local_8e = (S_00480D69_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A558C4 & 1)) {
        D_00A558C4 |= 1;
        D_00A76A28 = (P_00A76A28 *)func_00660AC0(0);
    }
    local_Cd = local_8e->f04;
    func_00662598((P_009E5084 *)((int)local_Cd + 4), (S_005D2B8F_C *)((int)D_00A76A28 + 12));
    func_00662E50((S_005D2B8F_C *)((int)D_00A76A28 + 12), (P_00A97BB4 *)((int)local_Cd + 20));
    local_4i = local_8e->f02;
    if (local_4i < local_Cd->f24) {
        local_10i = (local_4i << 12) / local_Cd->f24;
        func_00662E1F(0, 0, 0);
        func_0066BCF7((S_0066BCF7_8 *)local_Cd, 0x1000 - local_10i, D_00A76A28);
    } else {
        local_4i -= local_Cd->f24;
        if (local_4i < local_Cd->f26) {
            *(ColorWord *)D_00A76A28 = *(ColorWord *)local_Cd;
        } else {
            local_4i -= local_Cd->f26;
            if (local_4i < local_Cd->f28) {
                local_10i = (local_4i << 12) / local_Cd->f28;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)local_Cd, local_10i, D_00A76A28);
            } else {
                local_8e->f00 = 0xffff;
                return;
            }
        }
    }
    D_00A76A28->f1E = 0;
    D_00A76A28->f22 = 0;
    D_00A76A28->f26 = 256;
    func_00662E1F(D_00A76A28->f00, D_00A76A28->f01, D_00A76A28->f02);
    func_006615B1((int *)((int)D_00A76A28 + 44), (int *)((int)D_00A76A28 + 48));
    func_00661436(160, 46);
    func_00481006((S_005D2B8F_C *)((int)D_00A76A28 + 12), local_8e->f02 * local_Cd->f2A + local_Cd->f32, local_Cd->f2C, local_Cd->f2E, local_Cd->f30);
    func_00661436(D_00A76A28->f2C, D_00A76A28->f30);
    if (!D_00DB2454) {
        local_Cd->f04 += local_Cd->f0C;
        local_Cd->f06 += local_Cd->f0E;
        local_Cd->f08 += local_Cd->f10;
        local_8e->f02++;
    }
}

/* @draft 0x00481006 ff7 func_00481006 */
void func_00481006(S_005D2B8F_C *arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_38g;
    int local_34g[9];
    int local_10e;
    S_00481006_mC *local_Cg;
    int local_8g;
    S_005D1B14_8 *local_4i;

    switch (arg4) {
    case 0:
        local_4i = (S_005D1B14_8 *)D_007EBC90;
        local_Cg = (S_00481006_mC *)D_007EBC48;
        break;
    case 1:
        local_4i = (S_005D1B14_8 *)D_007EBCA0;
        local_Cg = (S_00481006_mC *)D_007EBC60;
        break;
    default:
        local_4i = (S_005D1B14_8 *)D_007EBCB0;
        local_Cg = (S_00481006_mC *)D_007EBC78;
    }
    local_38g = arg1 % 0x133c;
    if (local_38g < 0x99e) {
        local_4i->f04 &= ~0x200;
        local_4i->f08 = local_4i->f08 & 0xff;
        local_Cg->f04 &= ~0x200;
        local_Cg->f08 = local_Cg->f08 & 0xff;
    } else {
        local_38g -= 0x99e;
        local_4i->f04 |= 0x200;
        local_4i->f08 = local_4i->f08 & 0xff | 0x200;
        local_Cg->f04 |= 0x200;
        local_Cg->f08 = local_Cg->f08 & 0xff | 0x200;
    }
    D_007EBC3E = 0;
    D_007EBC3A = D_007EBC3E;
    D_007EBC42 = local_38g + arg2;
    D_00A4A274 = 0.0f;
    local_8g = func_006615D2();
    func_006614DC(256);
    func_00661945(arg0, D_007EBC28, (S_00660E0B_8 *)(int)local_34g);
    func_00663133((S_00663133_8 *)(int)local_34g);
    func_006631C7((S_00660E0B_8 *)(int)local_34g);
    for (local_10e = 0; local_10e < arg3; local_10e++) {
        local_4i->f00 = func_00688905(2, D_00A76A78);
        func_005D1A8B(0, 0, *(int *)&D_00A4A274);
        func_005D1AB4(2, 0x3f7fbe77);
        if (local_4i->f04 & 0x200) {
            func_005D1AD4(2, 0x3f7b0000);
        } else {
            func_005D1AD4(1, 0);
        }
        local_4i->f08 = 0;
        if (arg4 < 2) {
            if (D_00A4A2D8 >= 2) {
                D_00BEC990 = func_005D1B14(local_4i, D_00BD27D8 + 0x4068, 0, D_00BEC990);
            } else {
                D_00BEC990 = func_005D1B14(local_4i, D_00BD27D8 + 0x4068, 0, D_00BEC990);
            }
        } else if (D_00A4A2D8 >= 2) {
            D_00BEC990 = func_005D1B14(local_4i, D_00BD27D8 + 0x4068, 0, D_00BEC990);
        } else {
            D_00A4A370 = func_005D1B14(local_4i, D_00BD27D8 + 0x4068, 0, D_00A4A370);
        }
        local_4i->f04 ^= 0x200;
        local_4i->f08 ^= 0x200;
        local_Cg->f04 ^= 0x200;
        local_Cg->f08 ^= 0x200;
        D_00A4A274 += 2462.0f;
        D_00A4A2D8++;
    }
    func_006614DC(local_8g);
}

/* @draft 0x0048132F ff7 func_0048132F */
void func_0048132F(void)
{
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00480D3D((int)D_007EBDA0);
    func_00480D3D((int)D_007EBDD4);
    *local_4i = 0xffff;
}

/* @draft 0x0048136B ff7 func_0048136B */
void func_0048136B(void)
{
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00480D3D((int)D_007EBE08);
    func_005BEBC0((int)func_004813A7);
    *local_4i = 0xffff;
}

/* @draft 0x004813A7 ff7 func_004813A7 */
void func_004813A7(void)
{
    int local_18;
    S_004813A7_m14 *local_14g;
    int local_10e;
    int local_Cg;
    S_004813A7_m8 *local_8g;
    int local_4i;

    local_8g = (S_004813A7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_4i = local_8g->f02;
    if (local_4i < 30) {
        local_Cg = (local_4i << 12) / 30;
        local_10e = local_Cg * 0x400 >> 12;
    } else {
        local_4i -= 30;
        if (local_4i < 56) {
            local_Cg = (local_4i << 12) / 56;
            local_10e = 0x400;
        } else {
            local_4i -= 56;
            if (local_4i < 37) {
                local_Cg = (local_4i << 12) / 37;
                local_10e = (local_Cg * -0x400 >> 12) + 0x400;
            } else {
                local_8g->f00 = 0xffff;
                return;
            }
        }
    }
    D_00A76AF8 += local_10e;
    while (D_00A76AF8 >= 256) {
        local_14g = (S_004813A7_m14 *)(func_005BEBC0((int)func_0048152D) * 32 + (int)&D_00BECDC8[0].f00);
        if (0) {
            local_18 = 500;
        } else {
            local_18 = rand() % 200 + 300;
        }
        local_14g->f0C = *(u16 *)&local_18;
        local_14g->f0E = -local_14g->f0C / 10;
        local_14g->f10 = rand() & 0xfff;
        D_00A76AF8 -= 256;
    }
    local_8g->f02++;
}

/* @draft 0x0048152D ff7 func_0048152D */
void func_0048152D(void)
{
    int local_Cb;
    int local_8;
    S_0048152D_m4 *local_4i;

    local_4i = (S_0048152D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4A354 & 1)) {
        D_00A4A354 |= 1;
        D_00A558C8 = (P_009E5084 *)func_00660AC0(0);
    }
    D_00A558C8->f00 = 0;
    D_00A558C8->f02 = 0;
    D_00A558C8->f04 = local_4i->f10;
    func_00662598(D_00A558C8, (S_005D2B8F_C *)((int)D_00A558C8 + 24));
    local_8 = (local_4i->f02 << 12) / 10;
    local_8 = func_00477DDF(local_8, 0x4e0);
    local_Cb = local_4i->f0C * (0x1000 - local_8) >> 12;
    D_00A558C8->f2A = 0 - (local_Cb * func_00661FF8(local_4i->f10) >> 12);
    D_00A558C8->f2E = local_Cb * func_00661FBD(local_4i->f10) >> 12;
    D_00A558C8->f32 = 512;
    D_00A558C8->f08 = 32;
    D_00A558C8->f0C = (0x1000 - local_8) * 256 >> 12;
    D_00A558C8->f10 = 0;
    func_00662E50((S_005D2B8F_C *)((int)D_00A558C8 + 24), (P_00A97BB4 *)((int)D_00A558C8 + 8));
    func_00663133((S_00663133_8 *)((int)D_00A558C8 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A558C8 + 24));
    D_007EBCC0 = func_00688905(0, D_00A76A78);
    func_005D1AB4(2, 0x3f7f3b64);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EBCC0, D_00BD27D8 + 0x4064, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00481736 ff7 func_00481736 */
void func_00481736(void)
{
    S_00481736_m8 *local_8a;
    S_00481736_m4 *local_4i;

    local_4i = (S_00481736_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = (S_00481736_m8 *)(func_005BEBC0((int)func_004817D7) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = 37;
            local_8a->f06 = 115;
            local_8a->f08 = 108;
        } else if (local_4i->f02 == 37) {
            func_00480D3D((int)D_007EBE40);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004817D7 ff7 func_004817D7 */
void func_004817D7(void)
{
    int local_Cb;
    S_004817D7_m8 *local_8;
    int local_4i;

    local_8 = (S_004817D7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_8->f02;
    if (local_4i < local_8->f04) {
        local_Cb = (local_4i << 12) / local_8->f04;
        D_007EBCEE = local_Cb * 128 >> 12;
        D_007EBCED = D_007EBCEE;
        D_007EBCEC = D_007EBCED;
    } else {
        local_4i -= local_8->f04;
        if (local_4i < local_8->f06) {
            D_007EBCEE = 128;
            D_007EBCED = D_007EBCEE;
            D_007EBCEC = D_007EBCED;
        } else {
            local_4i -= local_8->f06;
            if (local_4i < local_8->f08) {
                local_Cb = (local_4i << 12) / local_8->f08;
                D_007EBCEE = (local_Cb * -128 >> 12) + 128;
                D_007EBCED = D_007EBCEE;
                D_007EBCEC = D_007EBCED;
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    D_007EBCE0 = D_00A76B00 - 256;
    D_00BEC990 = func_004819BE((S_004819BE_8 *)&D_007EBCE0, (S_0044246C_m50 *)(D_00BD27D8 + 0x406c), (int)D_00BEC990);
    D_007EBCE0 += 256;
    D_00BEC990 = func_004819BE((S_004819BE_8 *)&D_007EBCE0, (S_0044246C_m50 *)(D_00BD27D8 + 0x406c), (int)D_00BEC990);
    D_007EBCE0 += 256;
    D_00BEC990 = func_004819BE((S_004819BE_8 *)&D_007EBCE0, (S_0044246C_m50 *)(D_00BD27D8 + 0x406c), (int)D_00BEC990);
    if (!D_00DB2454) {
        D_00A76B00 = (u8)(D_00A76B00 + 4);
        local_8->f02++;
    }
}

/* @draft 0x004819BE ff7 func_004819BE */
S_0044246C_m50 *func_004819BE(S_004819BE_8 *arg0, S_0044246C_m50 *arg1, int arg2)
{
    S_004819BE_m4 *local_4i;

    local_4i = (S_004819BE_m4 *)func_00666D07();
    local_4i->f00 = 0x4000000;
    local_4i->f04 = arg0->f0C;
    local_4i->f08 = arg0->f00;
    local_4i->f0C = arg0->f04;
    local_4i->f0D = arg0->f06;
    local_4i->f0E = arg0->f12;
    local_4i->f10 = arg0->f08;
    *(u8 *)((char *)local_4i + 7) |= 2;
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(18, D_00A76A78));
    func_006669F7(0.999f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)local_4i);
    *(s16 *)((char *)local_4i + 10) = 256;
    *(s16 *)((char *)local_4i + 18) = 76;
    *(u8 *)((char *)local_4i + 7) |= 2;
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(18, D_00A76A78));
    func_006669F7(0.999f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)local_4i);
    return arg1;
}

/* @draft 0x00481ACA ff7 func_00481ACA */
void func_00481ACA(void)
{
    S_00481ACA_mC *local_Cb;
    int local_8;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = func_005BEBC0((int)func_00481DEC) * 32 + (int)&D_00BECDC8[0].f00;
    func_00480D3D((int)D_007EBEA8);
    local_Cb = (S_00481ACA_mC *)(func_005BEBC0((int)func_00481B58) * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb->f14 = (int)D_007EBEE0;
    local_Cb->f04 = 0;
    local_Cb->f06 = 0xffb6;
    local_Cb->f08 = 512;
    *local_4i = 0xffff;
}

/* @draft 0x00481B58 ff7 func_00481B58 */
void func_00481B58(void)
{
    int local_10i;
    S_00481B58_mC *local_Cd;
    S_00481B58_m8 *local_8e;
    int local_4i;

    local_8e = (S_00481B58_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd = local_8e->f14;
    if (!(D_00A55814 & 1)) {
        D_00A55814 |= 1;
        D_00A558A4 = (P_00A97BB4 *)func_00660AC0(0);
    }
    if (!local_Cd->f16) {
        D_007EBD08 = func_00688905(12, D_00A76A78);
        D_00A558CC = (S_005D1B14_8 *)&D_007EBD08;
    } else {
        D_007EBD18 = func_00688905(14, D_00A76A78);
        D_00A558CC = (S_005D1B14_8 *)&D_007EBD18;
    }
    local_4i = local_8e->f02;
    if (local_4i < local_Cd->f10) {
        local_10i = (local_4i << 12) / local_Cd->f10;
        D_00A558CC->f0A = 0x1000 - local_10i;
    } else {
        local_4i -= local_Cd->f10;
        if (local_4i < local_Cd->f12) {
            D_00A558CC->f0A = 0;
        } else {
            local_4i -= local_Cd->f12;
            if (local_4i < local_Cd->f14) {
                local_10i = (local_4i << 12) / local_Cd->f14;
                D_00A558CC->f0A = local_10i;
            } else {
                local_8e->f00 = 0xffff;
                return;
            }
        }
    }
    func_00662598((P_009E5084 *)local_Cd, (S_005D2B8F_C *)((int)D_00A558A4 + 16));
    D_00A558A4->f08 = 768;
    D_00A558A4->f04 = 768;
    D_00A558A4->f00 = 768;
    func_00662E50((S_005D2B8F_C *)((int)D_00A558A4 + 16), D_00A558A4);
    D_00A558A4->f22 = local_8e->f04;
    D_00A558A4->f26 = local_8e->f06;
    D_00A558A4->f2A = local_8e->f08;
    func_00663133((S_00663133_8 *)((int)D_00A558A4 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A558A4 + 16));
    func_00662E1F(0, 0, 0);
    func_005D1AB4(2, 0x3f7fbe77);
    D_00BEC990 = func_005D1B14(D_00A558CC, D_00BD27D8 + 0x4068, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f00 += local_Cd->f08;
        local_Cd->f02 += local_Cd->f0A;
        local_Cd->f04 += local_Cd->f0C;
        local_8e->f02++;
    }
}

/* @draft 0x00481DEC ff7 func_00481DEC */
void func_00481DEC(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    S_00481DEC_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_00481DEC_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A76A18 & 1)) {
        D_00A76A18 |= 1;
        D_00A4A26C = (P_009E5084 *)func_00660AC0(0);
    }
    local_8g = local_Cg->f02;
    if (local_8g < 36) {
        local_10e = (local_8g << 12) / 36;
        D_007EBD32 = 0x1000 - local_10e;
        local_4i = 64;
    } else {
        local_8g -= 36;
        if (local_8g < 359) {
            local_10e = (local_8g << 12) / 359;
            local_4i = (local_10e * 16 >> 12) + 64;
            local_14g = (func_00661FF8((local_8g % 15 << 12) / 15) + 0x1000) / 2;
            local_18 = (local_14g * 0x1800 >> 12) + 0x800;
            local_4i = local_4i * (((local_18 - 0x1000) * local_10e >> 12) + 0x1000) >> 12;
            if (local_8g < 329) {
                D_007EBD32 = 0;
            } else {
                local_10e = (local_8g - 329 << 12) / 30;
                D_007EBD32 = local_10e;
            }
        } else {
            local_Cg->f00 = 0xffff;
            return;
        }
    }
    D_00A4A26C->f00 = local_Cg->f02 * 128;
    D_00A4A26C->f02 = local_Cg->f02 * 64;
    D_00A4A26C->f04 = local_Cg->f02 * 32;
    func_00662598(D_00A4A26C, (S_005D2B8F_C *)((int)D_00A4A26C + 24));
    D_00A4A26C->f2A = 0;
    D_00A4A26C->f2E = 0;
    D_00A4A26C->f32 = 512;
    D_00A4A26C->f10 = local_4i;
    D_00A4A26C->f0C = local_4i;
    D_00A4A26C->f08 = local_4i;
    func_00662E50((S_005D2B8F_C *)((int)D_00A4A26C + 24), (P_00A97BB4 *)((int)D_00A4A26C + 8));
    func_00663133((S_00663133_8 *)((int)D_00A4A26C + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A4A26C + 24));
    func_00662E1F(0, 0, 0);
    D_007EBD28 = func_00688905(11, D_00A76A78);
    func_005D1AB4(2, 0x3f7f3b64);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EBD28, D_00BD27D8 + 0x4064, 0, D_00BEC990);
    D_00A4A26C->f04 = 0;
    D_00A4A26C->f02 = 0;
    D_00A4A26C->f00 = 0;
    func_00662598(D_00A4A26C, (S_005D2B8F_C *)((int)D_00A4A26C + 24));
    func_00662E50((S_005D2B8F_C *)((int)D_00A4A26C + 24), (P_00A97BB4 *)((int)D_00A4A26C + 8));
    func_00663133((S_00663133_8 *)((int)D_00A4A26C + 24));
    D_007EBD28 = func_00688905(1, D_00A76A78);
    func_005D1AB4(2, 0x3f7eb852);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EBD28, D_00BD27D8 + 0x4060, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cg->f02++;
    }
}

/* @draft 0x00482150 ff7 func_00482150 */
void func_00482150(void)
{
    S_00482150_mC *local_Cb;
    int unused_8g;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb = (S_00482150_mC *)(func_005BEBC0((int)func_00481B58) * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb->f14 = (int)D_007EBEF8;
    local_Cb->f04 = 0;
    local_Cb->f06 = 0xffb6;
    local_Cb->f08 = 512;
    *local_4i = 0xffff;
}

/* @draft 0x004821B5 ff7 func_004821B5 */
void func_004821B5(void)
{
    int local_8a;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = func_005BEBC0((int)func_004821F5) * 32 + (int)&D_00BECDC8[0].f00;
    *local_4i = 0xffff;
}

/* @draft 0x004821F5 ff7 func_004821F5 */
void func_004821F5(void)
{
    int local_18;
    S_004821F5_m14 *local_14g;
    int local_10e;
    int local_Cg;
    S_004821F5_m8 *local_8g;
    int local_4i;

    local_8g = (S_004821F5_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_4i = local_8g->f02;
    if (local_4i < 57) {
        local_Cg = (local_4i << 12) / 57;
        local_10e = local_Cg * 768 >> 12;
    } else {
        local_4i -= 57;
        if (local_4i < 132) {
            local_10e = 768;
        } else {
            local_4i -= 132;
            if (local_4i < 15) {
                local_Cg = (local_4i << 12) / 15;
                local_10e = (local_Cg * -768 >> 12) + 768;
            } else {
                local_8g->f00 = 0xffff;
                return;
            }
        }
    }
    D_00A76AFC += local_10e;
    while (D_00A76AFC >= 256) {
        local_14g = (S_004821F5_m14 *)(func_005BEBC0((int)func_00482354) * 32 + (int)&D_00BECDC8[0].f00);
        if (0) {
            local_18 = 500;
        } else {
            local_18 = rand() % 200 + 300;
        }
        local_14g->f0C = *(u16 *)&local_18;
        local_14g->f10 = rand() & 0xfff;
        D_00A76AFC -= 256;
    }
    local_8g->f02++;
}

/* @draft 0x00482354 ff7 func_00482354 */
void func_00482354(void)
{
    int local_Cb;
    int local_8;
    S_00482354_m4 *local_4i;

    local_4i = (S_00482354_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A76A4C & 1)) {
        D_00A76A4C |= 1;
        D_00A557F8 = (P_009E5084 *)func_00660AC0(0);
    }
    D_00A557F8->f00 = 0;
    D_00A557F8->f02 = 0;
    D_00A557F8->f04 = local_4i->f10;
    func_00662598(D_00A557F8, (S_005D2B8F_C *)((int)D_00A557F8 + 24));
    local_8 = (local_4i->f02 << 12) / 10;
    local_8 = func_00477DDF(local_8, -0x4e0);
    local_Cb = local_4i->f0C * local_8 >> 12;
    D_00A557F8->f2A = 0 - (local_Cb * func_00661FF8(local_4i->f10) >> 12);
    D_00A557F8->f2E = local_Cb * func_00661FBD(local_4i->f10) >> 12;
    D_00A557F8->f32 = 512;
    D_00A557F8->f08 = 32;
    D_00A557F8->f0C = local_8 * 256 >> 12;
    D_00A557F8->f10 = 0;
    func_00662E50((S_005D2B8F_C *)((int)D_00A557F8 + 24), (P_00A97BB4 *)((int)D_00A557F8 + 8));
    func_00663133((S_00663133_8 *)((int)D_00A557F8 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A557F8 + 24));
    D_007EBCD0 = func_00688905(0, D_00A76A78);
    func_005D1AB4(2, 0x3f7f3b64);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EBCD0, D_00BD27D8 + 0x4064, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00482550 ff7 func_00482550 */
void func_00482550(void)
{
    int local_10i;
    int local_Cd;
    S_00482550_m8 *local_8e;
    int local_4i;

    local_8e = (S_00482550_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A76A58 & 1)) {
        D_00A76A58 |= 1;
        D_00A76A50 = (P_009E5084 *)func_00660AC0(0);
    }
    D_007EBF38 = D_0099C3FC;
    D_007EBF24[0].f04 = D_007EBF38;
    D_007EBF3A = D_0099C400;
    D_007EBF24[0].f06 = D_007EBF3A;
    D_007EBF3C = D_0099C40C;
    D_007EBF24[0].f08 = D_007EBF3C;
    D_007EBF3E = D_0099C418;
    D_007EBF24[0].f0A = D_007EBF3E;
    if (!local_8e->f02) {
        func_00482C65((int *)D_007E9998);
    }
    for (local_Cd = 0; local_Cd < 10; local_Cd++) {
        if (D_00A558AC & 1 << local_Cd && (D_00BD2828[local_Cd].f25 & 0x80 && !(D_00A558B8[local_Cd] & 0x46))) {
            D_00BEC990 = func_00482C5D(local_Cd, D_00A557FC + (D_00A76B04 << 14), 12, D_00BEC990);
        }
    }
    D_00A76A50->f00 = 0;
    D_00A76A50->f02 = 0x400;
    D_00A76A50->f04 = 0;
    func_00662598(D_00A76A50, (S_005D2B8F_C *)((int)D_00A76A50 + 24));
    D_00A76A50->f32 = 0;
    D_00A76A50->f2A = 0;
    D_00A76A50->f2E = -0x7d0;
    func_00661945((S_005D2B8F_C *)D_00A557D8, (char *)((int)D_00A76A50 + 24), (S_00660E0B_8 *)((int)D_00A76A50 + 24));
    local_4i = local_8e->f02;
    if (local_4i < 30) {
        func_00482FD6((S_005D2B8F_C *)((int)D_00A76A50 + 24), local_8e->f02);
        D_007EBF24[D_00A76B04].f00 = 0x62808080;
    } else {
        local_4i -= 30;
        if (local_4i < 45) {
            if (!local_4i) {
                for (local_Cd = 0; local_Cd < 273; local_Cd++) {
                    D_00A4A304[local_Cd].f20 = rand() % 512 - 256;
                    D_00A4A304[local_Cd].f22 = rand() % 512 - 256;
                    D_00A4A304[local_Cd].f24 = rand() % 512 - 256;
                }
            }
            local_10i = (local_4i << 12) / 45;
            func_00483173((S_005D2B8F_C *)((int)D_00A76A50 + 24), local_4i, 0x1000);
            *(u8 *)((char *)D_007EBF24 + D_00A76B04 * 16 + 2) = (0x1000 - local_10i) * 128 >> 12;
            *(u8 *)((char *)D_007EBF24 + D_00A76B04 * 16 + 1) = *(u8 *)((char *)D_007EBF24 + D_00A76B04 * 16 + 2);
            *(u8 *)((char *)D_007EBF24 + D_00A76B04 * 16) = *(u8 *)((char *)D_007EBF24 + D_00A76B04 * 16 + 1);
            if (local_4i == 44) {
                local_8e->f00 = 0xffff;
            }
        }
    }
    D_007EBF10 = (int)D_007E9998;
    D_00BEC990 = func_0048293E(&D_007EBF10, D_00A557FC + (D_00A76B04 << 14) + 0x3ff8, 0, (int)D_00BEC990, D_00A55810, D_00A4A158);
    func_00669EEE((S_00669EEE_m64 *)(D_00A76B04 * 16 + (int)D_007EBF20));
    D_00A76B04 ^= 1;
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x0048293E ff7 func_0048293E */
S_0044246C_m50 *func_0048293E(int *arg0, int arg1, int arg2, int arg3, S_00663133_8 *arg4, int *arg5)
{
    int local_38j[2];
    int local_30;
    S_0048293E_m2C *local_2Cl;
    int local_28f;
    int local_24d;
    int local_20e;
    S_0048293E_m1C *local_1Ce;
    int local_18c;
    int unused_14k;
    S_00441CD3_m80 *local_10n;
    S_0048293E_mC *local_Cj;
    int unused_8k;
    S_0048293E_m4 *local_4i;

    if (!(D_00A4A308 & 1)) {
        D_00A4A308 |= 1;
        D_00A4A2DC = (P_00A9D7E0 *)func_00660AC0(192);
    }
    local_18c = *arg0 + 4;
    local_2Cl = (S_0048293E_m2C *)(local_18c + *(int *)*arg0);
    local_10n = func_00666D07();
    local_20e = local_2Cl->f00;
    *(int *)&local_2Cl += 4;
    local_4i = (S_0048293E_m4 *)(local_18c + local_2Cl->f00);
    local_Cj = (S_0048293E_mC *)(local_18c + local_2Cl->f02);
    local_1Ce = (S_0048293E_m1C *)(local_18c + local_2Cl->f04);
    for (local_30 = 0; local_30 < local_20e; local_30++) {
        D_00A4A2DC->f20 = (local_4i->f00 + local_Cj->f00 + local_1Ce->f00) / 3;
        D_00A4A2DC->f22 = (local_4i->f02 + local_Cj->f02 + local_1Ce->f02) / 3;
        D_00A4A2DC->f24 = (local_4i->f04 + local_Cj->f04 + local_1Ce->f04) / 3;
        D_00A4A2DC->f00 = local_4i->f00 - D_00A4A2DC->f20;
        D_00A4A2DC->f02 = local_4i->f02 - D_00A4A2DC->f22;
        D_00A4A2DC->f04 = local_4i->f04 - D_00A4A2DC->f24;
        D_00A4A2DC->f08 = local_Cj->f00 - D_00A4A2DC->f20;
        D_00A4A2DC->f0A = local_Cj->f02 - D_00A4A2DC->f22;
        D_00A4A2DC->f0C = local_Cj->f04 - D_00A4A2DC->f24;
        D_00A4A2DC->f10 = local_1Ce->f00 - D_00A4A2DC->f20;
        D_00A4A2DC->f12 = local_1Ce->f02 - D_00A4A2DC->f22;
        D_00A4A2DC->f14 = local_1Ce->f04 - D_00A4A2DC->f24;
        func_00663133(arg4);
        func_006631C7((S_00660E0B_8 *)arg4);
        *(int *)&arg4 += 30;
        func_00666D40();
        func_0066749B(D_00A4A2DC, (P_00A488B4 *)((int)D_00A4A2DC + 8), (P_00A488B4 *)((int)D_00A4A2DC + 16));
        func_006674CD();
        local_4i = (S_0048293E_m4 *)(local_18c + local_2Cl->f10);
        local_Cj = (S_0048293E_mC *)(local_18c + local_2Cl->f12);
        local_1Ce = (S_0048293E_m1C *)(local_18c + local_2Cl->f14);
        func_0066750E((int *)(int)&local_28f);
        if (!(local_28f & 0x60000)) {
            func_00667540((int *)(int)&local_24d);
            if (local_24d > 0) {
                local_10n->f00 = 0x4000000;
                func_0066752E((int *)(int)local_38j);
                local_10n->f04 = *arg5;
                func_00669EEE((S_00669EEE_m64 *)local_10n);
            }
        }
        arg5++;
        *(int *)&local_2Cl += 16;
    }
    return (S_0044246C_m50 *)local_10n;
}

/* @draft 0x00482C5D ff7 func_00482C5D */
S_0044246C_m50 *func_00482C5D(int arg0, int arg1, int arg2, S_0044246C_m50 *arg3)
{
    return arg3;
}

/* @draft 0x00482C65 ff7 func_00482C65 */
void func_00482C65(int *arg0)
{
    int local_64i;
    int local_60j;
    S_00482C65_m5C *local_5Cm;
    int unused_58c;
    int local_54h;
    S_00482C65_m50 *local_50h;
    int local_4Ch;
    int local_48f;
    int local_44f;
    int local_40;
    int local_3Ch;
    int unused_38n;
    int local_34b;
    int local_30c;
    int local_2Cf;
    int unused_28k;
    int local_24a;
    int local_20a;
    int local_1Ca;
    int unused_18i[2];
    S_00482C65_m10 *local_10o;
    int local_Ck;
    S_00482C65_m8 *local_8i;
    S_00482C65_m4 *local_4i;

    D_00A4A304 = (S_00482C65_m5C *)D_00A678D8;
    D_00A55810 = (S_00663133_8 *)((int)D_00A4A304 + 0x2aa8);
    D_00A4A158 = (int *)((int)D_00A55810 + 0x1ffe);
    D_00A557FC = (int)D_00A4A158 + 0x444;
    if (arg0) {
        local_Ck = (int)arg0 + 4;
        local_50h = (S_00482C65_m50 *)(local_Ck + *arg0);
    }
    local_5Cm = D_00A4A304;
    if (arg0) {
        local_48f = local_50h->f00;
        *(int *)&local_50h += 4;
        for (local_54h = 0; local_54h < local_48f; local_54h++) {
            local_4i = (S_00482C65_m4 *)(local_Ck + local_50h->f00);
            local_8i = (S_00482C65_m8 *)(local_Ck + local_50h->f02);
            local_10o = (S_00482C65_m10 *)(local_Ck + local_50h->f04);
            local_5Cm->f08 = (local_4i->f00 + local_8i->f00 + local_10o->f00) / 3;
            local_5Cm->f0A = (local_4i->f02 + local_8i->f02 + local_10o->f02) / 3;
            local_5Cm->f0C = (local_4i->f04 + local_8i->f04 + local_10o->f04) / 3;
            local_24a = local_4i->f00 - local_8i->f00;
            local_20a = local_4i->f02 - local_8i->f02;
            local_1Ca = local_4i->f04 - local_8i->f04;
            local_34b = local_8i->f00 - local_10o->f00;
            local_30c = local_8i->f02 - local_10o->f02;
            local_2Cf = local_8i->f04 - local_10o->f04;
            func_006635F2((P_00A21A58 *)(int)&local_24a, (P_00A21A58 *)(int)&local_34b, (S_00660C64_8 *)(int)&local_44f);
            while (local_44f < -0x4000 || (local_44f > 0x4000 || (local_40 < -0x4000 || (local_40 > 0x4000 || (local_3Ch < -0x4000 || local_3Ch > 0x4000))))) {
                local_44f >>= 1;
                local_40 >>= 1;
                local_3Ch >>= 1;
            }
            func_00663370((P_00A21A58 *)(int)&local_44f, (P_00A21A58 *)(int)&local_44f);
            if (0) {
                local_60j = 0x5dc;
            } else {
                local_60j = rand() % 500 + 1000;
            }
            local_4Ch = local_60j;
            local_5Cm->f10 = local_44f * local_4Ch >> 12;
            local_5Cm->f12 = local_40 * local_4Ch >> 12;
            local_5Cm->f14 = local_3Ch * local_4Ch >> 12;
            local_5Cm->f00 = 25 - (local_5Cm->f0A + 0x300c) * 25 / 0x6018;
            local_5Cm->f18 = 0;
            local_5Cm->f1A = 0;
            local_5Cm->f1C = 0;
            local_5Cm->f20 = rand() % 16 - 8;
            local_5Cm->f22 = rand() % 16 - 8;
            local_5Cm->f24 = rand() % 16 - 8;
            local_5Cm->f02 = 0x1000;
            if (0) {
                local_64i = 24;
            } else {
                local_64i = rand() % 20 + 4;
            }
            local_5Cm->f04 = *(u16 *)&local_64i;
            local_5Cm++;
            local_50h += 2;
            D_00A4A158[local_54h] = 0x22ffffff;
        }
    }
}

/* @draft 0x00482FD6 ff7 func_00482FD6 */
void func_00482FD6(S_005D2B8F_C *arg0, int arg1)
{
    int unused_14c;
    S_00663133_8 *local_10d;
    S_00482C65_m5C *local_Cf;
    int local_8f;
    int unused_4m;

    if (!(D_00A4A2CC & 1)) {
        D_00A4A2CC |= 1;
        D_00A4A2C4 = (P_00A97BB4 *)func_00660AC0(192);
    }
    local_Cf = D_00A4A304;
    local_10d = D_00A55810;
    for (local_8f = 0; local_8f < 273; local_8f++) {
        if (!D_00DB2454 && (local_Cf->f00 >= arg1 && local_Cf->f00 < arg1 + 5)) {
            local_Cf->f18 += local_Cf->f20;
            local_Cf->f1A += local_Cf->f22;
            local_Cf->f1C += local_Cf->f24;
            local_Cf->f02 -= local_Cf->f04;
        }
        func_0066239E((P_00B3F1F0 *)((int)local_Cf + 24), (S_00663133_8 *)((int)D_00A4A2C4 + 16));
        D_00A4A2C4->f22 = local_Cf->f08;
        D_00A4A2C4->f26 = local_Cf->f0A;
        D_00A4A2C4->f2A = local_Cf->f0C;
        D_00A4A2C4->f04 = 0x1000;
        D_00A4A2C4->f00 = 0x1000;
        D_00A4A2C4->f08 = local_Cf->f02;
        func_00662E50((S_005D2B8F_C *)((int)D_00A4A2C4 + 16), D_00A4A2C4);
        func_00661945(arg0, (char *)((int)D_00A4A2C4 + 16), (S_00660E0B_8 *)local_10d);
        local_Cf++;
        *(int *)&local_10d += 30;
    }
}

/* @draft 0x00483173 ff7 func_00483173 */
void func_00483173(S_005D2B8F_C *arg0, int arg1, int arg2)
{
    int local_18;
    S_00663133_8 *local_14g;
    S_00482C65_m5C *local_10e;
    int local_Cg;
    int local_8g;
    int unused_4m;

    if (!(D_00A76A24 & 1)) {
        D_00A76A24 |= 1;
        D_00A4A3CC = (P_00A97BB4 *)func_00660AC0(192);
    }
    local_10e = D_00A4A304;
    local_14g = D_00A55810;
    for (local_Cg = 0; local_Cg < 273; local_Cg++) {
        if (!D_00DB2454 && 25 - local_10e->f00 < arg1) {
            local_10e->f08 += local_10e->f10;
            local_10e->f0A += local_10e->f12;
            local_10e->f0C += local_10e->f14;
            local_10e->f10 = local_10e->f10 * 0xf00 >> 12;
            local_10e->f12 = (local_10e->f12 * 0xf00 >> 12) - 10;
            local_10e->f14 = local_10e->f14 * 0xf00 >> 12;
            local_10e->f18 += local_10e->f20;
            local_10e->f1A += local_10e->f22;
            local_10e->f1C += local_10e->f24;
            local_18 = arg1 - (25 - local_10e->f00);
            if (local_18 < 30) {
                local_8g = 255 - local_18 * 256 / 30;
                local_8g = local_8g | 0x22000000 | local_8g * 256 | local_8g << 16;
            } else {
                local_8g = 0x22000000;
            }
            D_00A4A158[local_Cg] = local_8g;
        }
        func_0066239E((P_00B3F1F0 *)((int)local_10e + 24), (S_00663133_8 *)((int)D_00A4A3CC + 16));
        D_00A4A3CC->f22 = local_10e->f08;
        D_00A4A3CC->f26 = local_10e->f0A;
        D_00A4A3CC->f2A = local_10e->f0C;
        D_00A4A3CC->f00 = local_10e->f02 * arg2 >> 12;
        D_00A4A3CC->f04 = arg2;
        D_00A4A3CC->f08 = arg2;
        func_00662E50((S_005D2B8F_C *)((int)D_00A4A3CC + 16), D_00A4A3CC);
        func_00661945(arg0, (char *)((int)D_00A4A3CC + 16), (S_00660E0B_8 *)local_14g);
        local_10e++;
        *(int *)&local_14g += 30;
    }
}

/* @draft 0x004833EC ff7 func_004833EC */
void func_004833EC(int arg0, s16 arg1, int arg2, int arg3)
{
    S_004833EC_m4 *local_4i;

    local_4i = (S_004833EC_m4 *)(func_005BEBC0((int)func_00483424) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f00 = arg0;
    local_4i->f04 = arg1;
}

/* @draft 0x00483424 ff7 func_00483424 */
void func_00483424(void)
{
    S_00483424_m4 *local_4i;

    local_4i = (S_00483424_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == local_4i->f00) {
            func_005BFF63(34, 64, local_4i->f04);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}
