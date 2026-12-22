#include "game.h"

/* @draft 0x0056A770 ff7 func_0056A770 */
void func_0056A770(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B94F1C) {
        local_E4o = 2;
        local_4i = (S_00428FFC_mC *)D_0089EF78;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/matra", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B94F1C, local_18e);
    }
}

/* @draft 0x0056A800 ff7 func_0056A800 */
void func_0056A800(int arg0, int arg1)
{
    func_0056A770();
    func_0056A81A(arg0, arg1);
}

/* @draft 0x0056A81A ff7 func_0056A81A */
void func_0056A81A(int arg0, int arg1)
{
    int local_30i[8];
    int local_10d;
    int local_Cf;
    s16 local_8f[2];
    s16 local_4i;

    D_00B6F6A8 = (int *)(func_005BEBC0((int)func_0056A96A) * 32 + (int)&D_00BECDC8[0].f00);
    for (local_Cf = 0; local_Cf < 28; local_Cf++) {
        D_00B936D8[local_Cf].f00 = -1;
    }
    local_Cf = 0;
    for (local_10d = 0; local_Cf < 10; local_Cf++) {
        if (arg0 & 1 << local_Cf) {
            D_00B94EA0[local_10d].f00 = local_Cf;
            local_10d++;
        }
    }
    D_00B94E98 = local_10d;
    D_00B94F18 = arg1;
    D_00B936B4 = 0;
    D_00B936BC = 0x400;
    D_00B936C0 = 0;
    D_00B936C4 = 0;
    D_00B94E7C = 1;
    local_8f[0] = 0;
    local_8f[1] = D_00BD2828[arg1].f160;
    local_4i = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_8f, (S_00663133_8 *)(int)local_30i);
    func_00661763((S_005D2B8F_C *)(int)local_30i, (P_00A21A58 *)D_0089EFB0, (S_00661763_10 *)D_0089EFB0);
    func_005BEBC0((int)func_0056A9AB);
    func_005BFF63(40, func_005C00A2(arg0), 130);
}

/* @draft 0x0056A96A ff7 func_0056A96A */
void func_0056A96A(void)
{
    D_00B936B0 = (S_0044246C_m50 *)(!D_00BE3EF8 ? D_00B6F6B0 : D_00B816B0);
    if (D_00BF756C <= 1) {
        *D_00B6F6A8 = -1;
    }
}

/* @draft 0x0056A9AB ff7 func_0056A9AB */
void func_0056A9AB(void)
{
    S_0056A9AB_m10 *local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_10i = (S_0056A9AB_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i->f00 = 0xffff;
    for (local_8e = 0; local_8e < D_00B94E98; local_8e++) {
        local_Cd = D_00B94EA0[local_8e].f00;
        func_005D2D70(local_Cd, D_00BD2828[local_Cd].f2B, (P_00BADF18 *)(local_8e * 20 + (int)D_00B94EA4));
        local_4i = D_00BD2828[local_Cd].f12 + 140;
        if (local_4i > 0x4f2) {
            local_4i = 0x4f2;
        }
        D_00B94EA0[local_8e].f0A = local_4i;
        D_00B94EA0[local_8e].f0C = 0;
    }
    local_10i = (S_0056A9AB_m10 *)(func_005BEBC0((int)func_0056AB08) * 32 + (int)&D_00BECDC8[0].f00);
    local_10i->f14 = 0;
    func_005D2D70(D_00B94F18, D_00BD2828[D_00B94F18].f2B, (P_00BADF18 *)&D_00B936C8);
    D_00B936CE = D_00BD2828[D_00B94F18].f12;
    D_00B936D0 = D_00B936CE + 500;
    if (D_00B936D0 > 0x76c) {
        D_00B936D0 = 0x76c;
    }
}

/* @draft 0x0056AB08 ff7 func_0056AB08 */
void func_0056AB08(void)
{
    int local_60i[8];
    S_0056AB08_m40 *local_40k;
    int local_3Ck;
    int local_38h;
    int local_34f;
    int local_30g;
    int local_2Cg;
    S_0056AB08_m28 *local_28e;
    int local_24b;
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_40k = (S_0056AB08_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (D_00B94E7C == 1) {
            switch (D_00B94E98) {
            case 0:
                break;
            case 1:
                D_00B94E80[0] = 0;
                break;
            case 2:
                local_24b = rand() % 2;
                D_00B94E80[0] = local_24b;
                D_00B94E84 = local_24b + 1 & 1;
                break;
            default:
                for (local_24b = 0; local_24b < D_00B94E98; local_24b++) {
                    D_00B94E80[local_24b] = local_24b;
                }
                for (local_24b = 0; local_24b < D_00B94E98; local_24b++) {
                    local_2Cg = D_00B94E98 - local_24b;
                    if (local_2Cg <= 1) {
                        break;
                    }
                    local_30g = rand() % local_2Cg + local_24b;
                    local_34f = D_00B94E80[local_24b];
                    D_00B94E80[local_24b] = D_00B94E80[local_30g];
                    D_00B94E80[local_30g] = local_34f;
                }
            }
            D_00B94E7C = 0;
            D_00B94E78 = D_00B94E7C;
        }
        if (!D_00B94E7C && D_00B936D8[local_40k->f14].f00 == -1) {
            local_34f = local_40k->f14;
            local_40k->f14++;
            if (local_40k->f14 >= 28) {
                local_40k->f14 = 0;
            }
            local_28e = (S_0056AB08_m28 *)(func_005BEBC0((int)func_0056B0EC) * 32 + (int)&D_00BECDC8[0].f00);
            local_28e->f04 = local_34f;
            local_3Ck = D_00B94E80[D_00B94E78];
            D_00B94EA0[local_3Ck].f0C++;
            local_2Cg = D_00B94EA0[local_3Ck].f0A;
            local_30g = local_2Cg * 2;
            local_38h = local_2Cg >> 1;
            local_38h *= local_38h;
            if (D_00B94EA0[local_3Ck].f0C == 1 || D_00B94EA0[local_3Ck].f0C == 4) {
                local_28e->f06 = 1;
            } else {
                local_28e->f06 = 0;
            }
            D_00B936D8[local_34f].f00 = 0;
            *(Block8 *)((char *)D_00B936FC + local_34f * 216) = *(Block8 *)&D_00B936C8;
            *(Block8 *)((char *)D_00B9370C + local_34f * 216) = *(Block8 *)((char *)D_00B94EA4 + local_3Ck * 20);
            *(Block8 *)((char *)D_00B936D8 + local_34f * 216 + 44) = *(Block8 *)((char *)D_00B9370C + local_34f * 216);
            D_00B936D8[local_34f].f2C += rand() % local_30g - local_2Cg;
            D_00B936D8[local_34f].f2E += rand() % local_30g - local_2Cg;
            D_00B936D8[local_34f].f30 += rand() % local_30g - local_2Cg;
            D_00B936D8[local_34f].f32 = local_2Cg;
            D_00B936D8[local_34f].f6C = local_38h;
            D_00B936D8[local_34f].f70 = 0;
            D_00B936D8[local_34f].f74 = 0;
            local_38h = rand() % 0x1000;
            local_10o = D_00B936D8[local_34f].f2C - D_00B936C8;
            local_Ck = D_00B936D8[local_34f].f2E - D_00B936CA;
            local_8i = D_00B936D8[local_34f].f30 - D_00B936CC;
            local_20c = -local_Ck - local_8i;
            local_1Cc = local_10o - local_8i;
            local_18a = local_10o + local_Ck;
            func_00663370((P_00A21A58 *)(int)&local_10o, (P_00A21A58 *)(int)&local_10o);
            func_00663370((P_00A21A58 *)(int)&local_20c, (P_00A21A58 *)(int)&local_20c);
            func_005D3261(local_38h, (S_005D3261_C *)(int)local_60i, (S_005D3261_10 *)(int)&local_10o);
            func_00661763((S_005D2B8F_C *)(int)local_60i, (P_00A21A58 *)(int)&local_20c, (S_00661763_10 *)(int)&local_20c);
            *(Block16 *)((char *)D_00B93714 + local_34f * 216) = *(Block16 *)&local_10o;
            *(Block16 *)((char *)D_00B93724 + local_34f * 216) = *(Block16 *)&local_20c;
            for (local_38h = 0; local_38h < 6; local_38h++) {
                *(s16 *)((char *)D_00B936D8 + local_34f * 216 + local_38h * 8 + 126) = 0;
            }
            D_00B94E78++;
            if (D_00B94E78 >= D_00B94E98) {
                local_24b = 0;
                for (local_2Cg = 0; local_24b < D_00B94E98; local_24b++) {
                    if (D_00B94EA0[local_24b].f0C >= 8) {
                        local_2Cg++;
                    }
                }
                if (local_2Cg >= D_00B94E98) {
                    D_00B94E7C = 2;
                } else {
                    D_00B94E7C = 1;
                }
            }
        }
        if (D_00B94E7C == 2) {
            if (D_00B936B4 == 15) {
                for (local_24b = 0; local_24b < D_00B94E98; local_24b++) {
                    func_005C00C8(D_00B94EA0[local_24b].f00);
                }
            }
            D_00B936B4++;
        }
        if (D_00B936B4 >= 20) {
            local_40k->f00 = 0xffff;
        }
        local_40k->f02++;
    }
}

/* WHAT IT DOES: Flies one missile of the matra effect and draws its trail.
 * HOW: A state machine in the missile record: start, climb along a side vector, home in on the
 *      target with a sine swing, start the explosion, let the trail run out, end. The last six
 *      places are kept in a ring at +0x78 with a used mark in the fourth word, and the trail is
 *      drawn from one place to the next.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0056B0EC ff7 func_0056B0EC */
void func_0056B0EC(void)
{
    int local_94h[8];
    int local_74j;
    S_0056B0EC_m70 *local_70j;
    int local_6Cj;
    int local_68h;
    int local_64h;
    int local_60e;
    s16 local_5Ci;
    int local_58f;
    S_0056BC64_8 *local_54c;
    S_0056B0EC_m50 *local_50d;
    s16 local_4Cg;
    int local_48a;
    int unused_44m[2];
    s16 local_3Cf[2];
    s16 local_38;
    s16 local_34p[2];
    s16 local_30a;
    int unused_2Cm[2];
    S_0056B0EC_m24 *local_24n;
    int unused_20i[4];
    int local_10l;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_50d = (S_0056B0EC_m50 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_24n = (S_0056B0EC_m24 *)(local_50d->f04 * 216 + (int)&D_00B936D8[0].f00);
    local_54c = (S_0056BC64_8 *)func_00660AC0(0);
    local_5Ci = local_50d->f02;
    if (D_00DB2454) {
        local_4Cg = 99;
    } else {
        local_4Cg = local_24n->f00;
    }
    local_68h = 0;
    switch ((u32)local_4Cg) {
    case 0:
        local_24n->f00 = 1;
        local_24n->f04 = D_00B936D0 / 10;
        local_24n->f08 = D_00B936D0 + (D_00B936D0 >> 1);
    case 1:
        local_3Cf[0] = local_24n->f04 * local_24n->f4C >> 12;
        local_3Cf[1] = local_24n->f04 * local_24n->f50 >> 12;
        local_38 = local_24n->f04 * local_24n->f54 >> 12;
        local_24n->f24 += local_3Cf[0];
        local_24n->f26 += local_3Cf[1];
        local_24n->f28 += local_38;
        local_48a = (local_5Ci + 1) * 170;
        local_58f = func_00661FF8(local_48a) * local_24n->f08 >> 12;
        local_34p[0] = local_24n->f24 + (local_58f * -local_24n->f3C >> 12);
        local_34p[1] = local_24n->f26 + (local_58f * -local_24n->f40 >> 12);
        local_30a = local_24n->f28 + (local_58f * -local_24n->f44 >> 12);
        local_68h = 1;
        if (local_5Ci == 11) {
            local_24n->f00 = 2;
        }
        break;
    case 2:
        local_24n->f00 = 3;
        local_24n->f04 = 603;
        local_24n->f0C = rand() % 14 + 16;
        local_24n->f10 = rand() % 12 + 12;
        local_24n->f18 = 0;
        local_24n->f5C = local_24n->f2C - local_24n->f24;
        local_24n->f60 = local_24n->f2E - local_24n->f26;
        local_24n->f64 = local_24n->f30 - local_24n->f28;
        local_24n->f14 = func_00663370((P_00A21A58 *)((int)local_24n + 92), (P_00A21A58 *)((int)local_24n + 92));
        local_48a = func_005D31B0((P_00A97BB4 *)((int)local_24n + 60), (P_00A97BB4 *)((int)local_24n + 92), (P_00A21A58 *)(int)&local_10l);
        func_005D3261(local_48a, (S_005D3261_C *)(int)local_94h, (S_005D3261_10 *)(int)&local_10l);
        func_00661763((S_005D2B8F_C *)(int)local_94h, (P_00A21A58 *)((int)local_24n + 76), (S_00661763_10 *)((int)local_24n + 76));
        local_24n->f08 = (local_48a >> 1) + local_48a * 2;
        local_24n->f58 = 0x1000 / (rand() % 8 + 10);
        local_24n->f48 = local_24n->f58;
        local_24n->f68 = rand() % 8 + 6;
    case 3:
        local_3Cf[0] = local_24n->f04 * local_24n->f5C >> 12;
        local_3Cf[1] = local_24n->f04 * local_24n->f60 >> 12;
        local_38 = local_24n->f04 * local_24n->f64 >> 12;
        local_24n->f24 += local_3Cf[0];
        local_24n->f26 += local_3Cf[1];
        local_24n->f28 += local_38;
        local_58f = func_00661FF8(local_24n->f48) * local_24n->f08 >> 12;
        local_34p[0] = local_24n->f24 + (local_58f * local_24n->f4C >> 12);
        local_34p[1] = local_24n->f26 + (local_58f * local_24n->f50 >> 12);
        local_30a = local_24n->f28 + (local_58f * local_24n->f54 >> 12);
        local_24n->f04 += local_24n->f0C;
        local_24n->f08 += local_24n->f10;
        local_24n->f48 += local_24n->f58;
        local_24n->f58 -= local_24n->f68;
        local_68h = 1;
        local_10l = local_24n->f2C - local_24n->f24;
        local_Ck = local_24n->f2E - local_24n->f26;
        local_8i = local_24n->f30 - local_24n->f28;
        local_48a = func_00663370((P_00A21A58 *)(int)&local_10l, (P_00A21A58 *)(int)&local_10l);
        if (local_24n->f6C > local_48a || local_24n->f14 < local_48a) {
            local_24n->f00 = 4;
            *(Block8 *)((char *)local_24n + 52) = *(Block8 *)local_34p;
        }
        local_24n->f14 = local_48a;
        break;
    case 4:
        local_24n->f00 = 5;
        local_24n->f04 = local_5Ci;
        local_70j = (S_0056B0EC_m70 *)(func_005BEBC0((int)func_0056B9D2) * 32 + (int)&D_00BECDC8[0].f00);
        if (local_50d->f06) {
            func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_70j + 4)), 250);
        }
        *(Block8 *)((char *)local_70j + 4) = *(Block8 *)((char *)local_24n + 52);
        local_70j->f0C = (local_24n->f32 << 12) / 300;
    case 5:
        local_58f = local_24n->f74;
        *(s16 *)((char *)local_24n + local_58f * 8 + 126) = 0;
        local_58f++;
        if (local_58f >= 6) {
            local_58f = 0;
        }
        if (local_58f == local_24n->f70) {
            local_24n->f00 = 6;
        }
        local_24n->f74 = local_58f;
        break;
    case 6:
        local_50d->f00 = 0xffff;
        local_24n->f00 = -1;
    }
    if (local_68h) {
        local_48a = local_24n->f70;
        local_58f = local_24n->f74;
        ((Block8 *)local_24n)[local_48a + 15] = *(Block8 *)local_34p;
        *(s16 *)((char *)local_24n + local_48a * 8 + 126) = 1;
        local_48a++;
        if (local_48a >= 6) {
            local_48a = 0;
        }
        if (local_48a == local_58f) {
            *(s16 *)((char *)local_24n + local_58f * 8 + 126) = 0;
            local_58f++;
            if (local_58f >= 6) {
                local_58f = 0;
            }
        }
        local_24n->f70 = local_48a;
        local_24n->f74 = local_58f;
    }
    local_60e = local_24n->f74;
    *(Block8 *)((char *)local_54c + 56) = ((Block8 *)local_24n)[local_60e + 15];
    *(Block8 *)((char *)local_54c + 48) = *(Block8 *)((char *)local_54c + 56);
    local_54c->f30 -= 100;
    local_54c->f32 -= 100;
    local_54c->f34 -= 100;
    local_54c->f68 = 0xc0c0c;
    local_54c->f64 = 0xc0c0c;
    func_0056BC64(local_54c, 12, 0);
    local_6Cj = 0;
    local_48a = local_60e;
    for (local_74j = 0;; local_48a++, local_6Cj++) {
        if (local_48a >= 6) {
            local_48a = 0;
        }
        local_58f = local_48a + 1;
        if (local_58f >= 6) {
            local_58f = 0;
        }
        if (!*(s16 *)((char *)local_24n + local_58f * 8 + 126)) {
            break;
        }
        local_74j++;
    }
    local_48a = local_60e;
    for (local_6Cj = 1;; local_48a++, local_6Cj++) {
        if (local_48a >= 6) {
            local_48a = 0;
        }
        local_58f = local_48a + 1;
        if (local_58f >= 6) {
            local_58f = 0;
        }
        if (!*(s16 *)((char *)local_24n + local_58f * 8 + 126)) {
            break;
        }
        *(Block8 *)((char *)local_54c + 48) = ((Block8 *)local_24n)[local_48a + 15];
        *(Block8 *)((char *)local_54c + 56) = ((Block8 *)local_24n)[local_58f + 15];
        for (local_64h = 0; local_64h < 4; local_64h++) {
            *(int *)((char *)local_54c + local_64h * 4 + 80) = *(int *)((char *)local_54c + local_64h * 4 + 64);
            *(int *)((char *)local_54c + local_64h * 4 + 284) = *(int *)((char *)local_54c + local_64h * 4 + 252);
            *(int *)((char *)local_54c + local_64h * 4 + 300) = *(int *)((char *)local_54c + local_64h * 4 + 268);
        }
        local_54c->f60 = local_54c->f08;
        local_54c->f6C = local_54c->f68;
        func_0056BC64(local_54c, 48, 0);
        func_0056BAA1(local_54c, local_6Cj, local_74j, 0);
        if (local_6Cj == local_74j && local_24n->f00 < 4) {
            func_0056BF9C(local_54c);
        }
    }
    if (local_5Ci >= 55) {
        local_50d->f00 = 0xffff;
        local_24n->f00 = -1;
    }
    if (D_00DB2454) {
        return;
    }
    local_50d->f02++;
}

/* @draft 0x0056B9D2 ff7 func_0056B9D2 */
void func_0056B9D2(void)
{
    S_0056B9D2_m4 *local_4i;

    local_4i = (S_0056B9D2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089EFDC = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f0C, -(local_4i->f0C >> 3));
    D_0089EFD0 = func_00688985(0, D_00B94F1C);
    D_0089EFD4 = func_00688945(0, D_00B94F1C);
    D_00B936B0 = func_005D1F6B((S_005D1F6B_8 *)&D_0089EFD0, D_00BD27D8 + 112, 12, D_00B936B0);
    if (local_4i->f02 >= 11) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* @draft 0x0056BAA1 ff7 func_0056BAA1 */
void func_0056BAA1(S_0056BC64_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_18;
    int local_14g;
    int local_10e;
    S_0056BAA1_mC *local_Cg;
    int local_8g;
    int local_4i;

    if (arg3) {
        local_4i = arg0->f6C;
        local_8g = arg0->f68;
    } else {
        func_00662E1F(96, 96, 96);
        local_10e = 0x1000 / arg2 * arg1;
        func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 100), local_10e, (P_00A76A28 *)((int)arg0 + 104));
        local_4i = arg0->f68;
        local_8g = arg0->f6C;
    }
    local_Cg = (S_0056BAA1_mC *)func_00666D07();
    local_18 = arg0->f60 + arg0->f08 >> 1 >> 2;
    for (local_10e = 0; local_10e < 4; local_10e++) {
        local_14g = local_10e + 1 & 3;
        local_Cg->f08 = *(int *)((char *)arg0 + local_10e * 4 + 64);
        local_Cg->f10 = *(int *)((char *)arg0 + local_14g * 4 + 64);
        local_Cg->f18 = *(int *)((char *)arg0 + local_10e * 4 + 80);
        local_Cg->f20 = *(int *)((char *)arg0 + local_14g * 4 + 80);
        local_Cg->f04 = local_4i;
        local_Cg->f0C = local_4i;
        local_Cg->f14 = local_8g;
        local_Cg->f1C = local_8g;
        local_Cg->f00 = local_Cg->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_Cg + 7) = 58;
        func_00666A17(*(int *)((char *)arg0 + local_10e * 4 + 252), *(int *)((char *)arg0 + local_10e * 4 + 268), *(int *)((char *)arg0 + local_14g * 4 + 252), *(int *)((char *)arg0 + local_14g * 4 + 268), *(int *)((char *)arg0 + local_10e * 4 + 284), *(int *)((char *)arg0 + local_10e * 4 + 300), *(int *)((char *)arg0 + local_14g * 4 + 284), *(int *)((char *)arg0 + local_14g * 4 + 300));
        func_00669EEE((S_00669EEE_m64 *)local_Cg);
    }
    D_00B936B0 = (S_0044246C_m50 *)local_Cg;
}

/* @draft 0x0056BC64 ff7 func_0056BC64 */
void func_0056BC64(S_0056BC64_8 *arg0, int arg1, int arg2)
{
    int local_10i;
    int local_Cd;
    S_005BA91C_m1C *local_8e;
    int local_4i;

    if (arg2) {
        local_4i = func_006631F6(arg0->fD8) >> 2;
        arg0->f92 += local_4i * arg0->fBC >> 12;
        arg0->f96 += local_4i * arg0->fC0 >> 12;
        arg0->f9A += local_4i * arg0->fC4 >> 12;
    } else {
        arg0->fBC = arg0->f38 - arg0->f30;
        arg0->fC0 = arg0->f3A - arg0->f32;
        arg0->fC4 = arg0->f3C - arg0->f34;
        arg0->fD8 = func_00663370((P_00A21A58 *)((int)arg0 + 188), (P_00A21A58 *)((int)arg0 + 188));
        local_4i = func_005D31B0((P_00A97BB4 *)D_0089EFA0, (P_00A97BB4 *)((int)arg0 + 188), (P_00A21A58 *)((int)arg0 + 220));
        func_005D3261(local_4i, (S_005D3261_C *)((int)arg0 + 128), (S_005D3261_10 *)((int)arg0 + 220));
        arg0->f92 = arg0->f38;
        arg0->f96 = arg0->f3A;
        arg0->f9A = arg0->f3C;
    }
    arg0->f10 = 0;
    arg0->f12 = -arg1;
    arg0->f14 = 0;
    arg0->f18 = arg1;
    arg0->f1A = 0;
    arg0->f1C = 0;
    arg0->f20 = 0;
    arg0->f22 = arg1;
    arg0->f24 = 0;
    arg0->f28 = -arg1;
    arg0->f2A = 0;
    arg0->f2C = 0;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)((int)arg0 + 128), (S_00660E0B_8 *)((int)arg0 + 158));
    func_00663133((S_00663133_8 *)((int)arg0 + 158));
    func_006631C7((S_00660E0B_8 *)((int)arg0 + 158));
    func_00666D40();
    arg0->f08 = func_006679D7((P_00A2AB88 *)((int)arg0 + 16), (S_006672BF_C *)((int)arg0 + 24), (S_006672BF_10 *)((int)arg0 + 32), (S_006672BF_14 *)((int)arg0 + 40), (int *)((int)arg0 + 64), (int *)((int)arg0 + 68), (int *)((int)arg0 + 72), (int *)((int)arg0 + 76), (int)&local_Cd, (int *)(int)&local_10i);
    local_8e = func_00666A75(0);
    arg0->fFC = local_8e->f08;
    arg0->f10C = local_8e->f0C;
    local_8e = func_00666A75(1);
    arg0->f100 = local_8e->f08;
    arg0->f110 = local_8e->f0C;
    local_8e = func_00666A75(2);
    arg0->f104 = local_8e->f08;
    arg0->f114 = local_8e->f0C;
    local_8e = func_00666A75(3);
    arg0->f108 = local_8e->f08;
    arg0->f118 = local_8e->f0C;
}

/* @draft 0x0056BF9C ff7 func_0056BF9C */
void func_0056BF9C(S_0056BC64_8 *arg0)
{
    int local_18;
    S_005D1B14_8 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int unused_4m;

    local_18 = func_006631F6(arg0->fD8) >> 2;
    arg0->f92 += local_18 * arg0->fBC >> 12;
    arg0->f96 += local_18 * arg0->fC0 >> 12;
    arg0->f9A += local_18 * arg0->fC4 >> 12;
    local_8g = D_00B936BC;
    local_Cg = local_8g;
    local_10e = local_Cg;
    func_00662E50((S_005D2B8F_C *)((int)arg0 + 128), (P_00A97BB4 *)(int)&local_10e);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)((int)arg0 + 128), (S_00660E0B_8 *)((int)arg0 + 158));
    func_00663133((S_00663133_8 *)((int)arg0 + 158));
    func_006631C7((S_00660E0B_8 *)((int)arg0 + 158));
    local_14g = (S_005D1B14_8 *)func_00660AC0(0);
    local_14g->f00 = func_00688905(1, D_00B94F1C);
    local_14g->f04 = 128;
    local_14g->f08 = 0;
    local_14g->f0A = 0;
    local_14g->f0C = 0;
    local_14g->f0E = 0;
    D_00B936B0 = func_005D1B14(local_14g, D_00BD27D8 + 112, 12, D_00B936B0);
}
