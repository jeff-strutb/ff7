#include "game.h"

/* @draft 0x0056C110 ff7 func_0056C110 */
void func_0056C110(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00B960EC) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_0089F010;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("blue/reazer", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00B960EC, local_18e);
    }
}

/* @draft 0x0056C1A0 ff7 func_0056C1A0 */
void func_0056C1A0(int arg0, int arg1)
{
    func_0056C110();
    func_0056C1BA(arg0, arg1);
}

/* @draft 0x0056C1BA ff7 func_0056C1BA */
void func_0056C1BA(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    D_00BF8110 = (int *)(func_005BEBC0((int)func_0056D787) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_8a = 0; local_4i < 10; local_4i++) {
        if (arg0 & 1 << local_4i) {
            local_8a++;
            if (local_8a == 1) {
                D_00B94F20 = local_4i;
            }
        }
    }
    D_00B960E8 = arg1;
    D_00B94F24 = 0;
    D_00B94F2C = 0;
    D_00B94F30 = 0;
    func_005BEBC0((int)func_0056C277);
    func_005BFF63(40, func_005C00A2(arg0), 98);
}

/* @draft 0x0056C277 ff7 func_0056C277 */
void func_0056C277(void)
{
    S_0056C277_m8 *local_8a;
    int local_4i;

    local_8a = (S_0056C277_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a->f00 = 0xffff;
    local_8a = (S_0056C277_m8 *)(func_005BEBC0((int)func_0056C37E) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(D_00B94F20, D_00BD2828[D_00B94F20].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_4i = D_00BD2828[D_00B94F20].f12 + 170;
    if (local_4i > 0x4f2) {
        local_4i = 0x4f2;
    }
    local_8a->f0C = local_4i;
    local_8a->f14 = 0;
    func_005D2D70(D_00B960E8, D_00BD2828[D_00B960E8].f2B, (P_00BADF18 *)&D_00B94F38);
    D_00B94F40 = D_00BD2828[D_00B960E8].f12 + 300;
    if (D_00B94F40 > 0x76c) {
        D_00B94F40 = 0x76c;
    }
}

/* @draft 0x0056C37E ff7 func_0056C37E */
void func_0056C37E(void)
{
    int local_94h[8];
    S_0056C37E_m74 *local_74j;
    s16 local_70[2];
    s16 local_6Cj[2];
    s16 local_68h[2];
    s16 local_64e[2];
    s16 local_60e[2];
    s16 local_5Ci[2];
    int local_58c;
    int local_54c;
    int local_50d;
    int local_4Cd;
    int local_48b;
    S_0056C37E_m44 *local_44b;
    int unused_40k[8];
    int local_20a;
    int local_1Cd;
    int local_18n;
    int local_14o;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_70[0] = 1;
    local_70[1] = 1;
    local_6Cj[0] = 1;
    local_6Cj[1] = 2;
    local_68h[0] = 3;
    local_68h[1] = 3;
    local_64e[0] = 5;
    local_64e[1] = 6;
    local_60e[0] = 8;
    local_60e[1] = 9;
    local_5Ci[0] = 10;
    local_5Ci[1] = 11;
    local_74j = (S_0056C37E_m74 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_74j->f14 < 12) {
            local_4Cd = local_74j->f0C;
            local_50d = local_4Cd * 2;
            for (local_48b = 0; local_48b < 12; local_48b++) {
                if (local_74j->f02 != local_70[local_48b]) {
                    continue;
                }
                local_54c = local_74j->f14;
                local_58c = local_4Cd >> 1;
                local_58c *= local_58c;
                local_74j->f14++;
                local_44b = (S_0056C37E_m44 *)(func_005BEBC0((int)func_0056C798) * 32 + (int)&D_00BECDC8[0].f00);
                local_44b->f04 = local_54c;
                D_00B94F48[local_54c].f00 = 0;
                *(Block8 *)((char *)D_00B94F6C + local_54c * 376) = *(Block8 *)&D_00B94F38;
                *(Block8 *)((char *)D_00B94F7C + local_54c * 376) = *(Block8 *)((char *)local_74j + 4);
                *(Block8 *)((char *)D_00B94F48 + local_54c * 376 + 44) = *(Block8 *)((char *)D_00B94F7C + local_54c * 376);
                D_00B94F48[local_54c].f2C += rand() % local_50d - local_4Cd;
                D_00B94F48[local_54c].f2E += rand() % local_50d - local_4Cd;
                D_00B94F48[local_54c].f30 += rand() % local_50d - local_4Cd;
                D_00B94F48[local_54c].f32 = local_4Cd;
                D_00B94F48[local_54c].f6C = local_58c;
                D_00B94F48[local_54c].f70 = 0;
                D_00B94F48[local_54c].f74 = 0;
                local_58c = rand() % 0x1000;
                local_10o = D_00B94F48[local_54c].f2C - D_00B94F38;
                local_Ck = D_00B94F48[local_54c].f2E - D_00B94F3A;
                local_8i = D_00B94F48[local_54c].f30 - D_00B94F3C;
                local_20a = -local_Ck - local_8i;
                local_1Cd = local_10o - local_8i;
                local_18n = local_10o + local_Ck;
                func_00663370((P_00A21A58 *)(int)&local_10o, (P_00A21A58 *)(int)&local_10o);
                func_00663370((P_00A21A58 *)(int)&local_20a, (P_00A21A58 *)(int)&local_20a);
                func_005D3261(local_58c, (S_005D3261_C *)(int)local_94h, (S_005D3261_10 *)(int)&local_10o);
                func_00661763((S_005D2B8F_C *)(int)local_94h, (P_00A21A58 *)(int)&local_20a, (S_00661763_10 *)(int)&local_20a);
                *(Block16 *)((char *)D_00B94F84 + local_54c * 376) = *(Block16 *)&local_10o;
                *(Block16 *)((char *)D_00B94F94 + local_54c * 376) = *(Block16 *)&local_20a;
                for (local_58c = 0; local_58c < 24; local_58c++) {
                    *(s16 *)((char *)D_00B94F48 + local_54c * 376 + local_58c * 8 + 126) = 0;
                }
            }
        }
        if (D_00B94F2C >= 8) {
            if (D_00B94F24 == 15) {
                func_005C00C8(D_00B94F20);
            }
            D_00B94F24++;
        }
        if (D_00B94F24 >= 20) {
            local_74j->f00 = 0xffff;
        }
        local_74j->f02++;
    }
}

/* WHAT IT DOES: Flies one laser of the reazer effect and draws its trail.
 * HOW: The same state machine as the missile of matra, with a ring of 24 places. When a beam
 *      arrives it may pass the target once more, by a random number, up to four times. Every
 *      third beam that ends plays the sound.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0056C798 ff7 func_0056C798 */
void func_0056C798(void)
{
    int local_94h[8];
    int local_74j;
    S_0056C798_m70 *local_70j;
    int local_6Cj;
    int local_68h;
    int local_64h;
    int local_60e;
    s16 local_5Ci;
    int local_58f;
    S_0056D454_8 *local_54c;
    s16 local_50d;
    int local_4Cg;
    int unused_48m[2];
    S_0056C798_m40 *local_40b;
    s16 local_3Cf[2];
    s16 local_38;
    s16 local_34p[2];
    s16 local_30a;
    int unused_2Cm[2];
    S_0056C798_m24 *local_24n;
    int unused_20i[4];
    int local_10l;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_40b = (S_0056C798_m40 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_24n = (S_0056C798_m24 *)(local_40b->f04 * 376 + (int)&D_00B94F48[0].f00);
    local_54c = (S_0056D454_8 *)func_00660AC0(0);
    local_5Ci = local_40b->f02;
    if (D_00DB2454) {
        local_50d = 99;
    } else {
        local_50d = local_24n->f00;
    }
    local_68h = 0;
    switch ((u32)local_50d) {
    case 0:
        local_24n->f00 = 1;
        local_24n->f04 = D_00B94F40 / 8;
        local_24n->f08 = D_00B94F40 + (D_00B94F40 >> 1);
    case 1:
        local_3Cf[0] = local_24n->f04 * local_24n->f4C >> 12;
        local_3Cf[1] = local_24n->f04 * local_24n->f50 >> 12;
        local_38 = local_24n->f04 * local_24n->f54 >> 12;
        local_24n->f24 += local_3Cf[0];
        local_24n->f26 += local_3Cf[1];
        local_24n->f28 += local_38;
        local_4Cg = (local_5Ci + 1) * 256;
        local_58f = func_00661FF8(local_4Cg) * local_24n->f08 >> 12;
        local_34p[0] = local_24n->f24 + (local_58f * -local_24n->f3C >> 12);
        local_34p[1] = local_24n->f26 + (local_58f * -local_24n->f40 >> 12);
        local_30a = local_24n->f28 + (local_58f * -local_24n->f44 >> 12);
        local_68h = 1;
        if (local_5Ci == 7) {
            local_24n->f00 = 2;
        }
        break;
    case 2:
        local_24n->f00 = 3;
        local_24n->f04 = 507;
        local_24n->f0C = rand() % 14 + 12;
        local_24n->f10 = rand() % 8 + 8;
        local_24n->f18 = 0;
        local_24n->f5C = local_24n->f2C - local_24n->f24;
        local_24n->f60 = local_24n->f2E - local_24n->f26;
        local_24n->f64 = local_24n->f30 - local_24n->f28;
        local_24n->f14 = func_00663370((P_00A21A58 *)((int)local_24n + 92), (P_00A21A58 *)((int)local_24n + 92));
        local_4Cg = func_005D31B0((P_00A97BB4 *)((int)local_24n + 60), (P_00A97BB4 *)((int)local_24n + 92), (P_00A21A58 *)(int)&local_10l);
        func_005D3261(local_4Cg, (S_005D3261_C *)(int)local_94h, (S_005D3261_10 *)(int)&local_10l);
        func_00661763((S_005D2B8F_C *)(int)local_94h, (P_00A21A58 *)((int)local_24n + 76), (S_00661763_10 *)((int)local_24n + 76));
        local_24n->f08 = (local_4Cg >> 1) + local_4Cg * 2 + rand() % 64;
        local_24n->f58 = 0x1000 / (rand() % 8 + 10);
        local_24n->f48 = local_24n->f58;
        local_24n->f68 = rand() % 8 + 4;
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
        if (local_24n->f18) {
            local_24n->f18++;
            if (local_24n->f18 >= 12) {
                local_24n->f00 = 4;
            }
            break;
        }
        local_10l = local_24n->f2C - local_24n->f24;
        local_Ck = local_24n->f2E - local_24n->f26;
        local_8i = local_24n->f30 - local_24n->f28;
        local_4Cg = func_00663370((P_00A21A58 *)(int)&local_10l, (P_00A21A58 *)(int)&local_10l);
        if (local_24n->f6C > local_4Cg || local_24n->f14 < local_4Cg) {
            D_00B94F2C++;
            if (D_00B94F30 < 4) {
                if (D_00B94F20 == D_00B960E8) {
                    local_58f = rand() % 4;
                    D_00B94F30 = 0;
                } else {
                    local_58f = rand() % 16;
                }
                if (local_58f == 2) {
                    D_00B94F30++;
                    local_24n->f0C *= 2;
                    local_24n->f18 = 1;
                    break;
                }
            }
            local_24n->f00 = 4;
            *(Block8 *)((char *)local_24n + 52) = *(Block8 *)local_34p;
        }
        local_24n->f14 = local_4Cg;
        break;
    case 4:
        local_24n->f00 = 5;
        local_24n->f04 = local_5Ci;
        if (!local_24n->f18) {
            local_70j = (S_0056C798_m70 *)(func_005BEBC0((int)func_0056D1C2) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_70j + 4) = *(Block8 *)((char *)local_24n + 52);
            local_70j->f0C = (local_24n->f32 << 12) / 300;
            if (D_00B94F2C % 3 == 1) {
                func_005BFF63(41, func_005C0035((P_009E5084 *)((int)local_70j + 4)), 250);
            }
        }
    case 5:
        local_58f = local_24n->f74;
        *(s16 *)((char *)local_24n + local_58f * 8 + 126) = 0;
        local_58f++;
        if (local_58f >= 24) {
            local_58f = 0;
        }
        if (local_58f == local_24n->f70) {
            local_24n->f00 = 6;
        }
        local_24n->f74 = local_58f;
        break;
    case 6:
        local_40b->f00 = 0xffff;
    }
    if (local_68h) {
        local_4Cg = local_24n->f70;
        local_58f = local_24n->f74;
        ((Block8 *)local_24n)[local_4Cg + 15] = *(Block8 *)local_34p;
        *(s16 *)((char *)local_24n + local_4Cg * 8 + 126) = 1;
        local_4Cg++;
        if (local_4Cg >= 24) {
            local_4Cg = 0;
        }
        if (local_4Cg == local_58f) {
            *(s16 *)((char *)local_24n + local_58f * 8 + 126) = 0;
            local_58f++;
            if (local_58f >= 24) {
                local_58f = 0;
            }
        }
        local_24n->f70 = local_4Cg;
        local_24n->f74 = local_58f;
    }
    local_60e = local_24n->f74;
    *(Block8 *)((char *)local_54c + 56) = ((Block8 *)local_24n)[local_60e + 15];
    *(Block8 *)((char *)local_54c + 48) = *(Block8 *)((char *)local_54c + 56);
    local_54c->f30 -= 100;
    local_54c->f32 -= 100;
    local_54c->f34 -= 100;
    local_54c->f68 = 16;
    local_54c->f64 = 16;
    func_0056D454(local_54c, 12, 0);
    local_4Cg = local_60e;
    for (local_74j = 0;; local_4Cg++, local_6Cj++) {
        if (local_4Cg >= 24) {
            local_4Cg = 0;
        }
        local_58f = local_4Cg + 1;
        if (local_58f >= 24) {
            local_58f = 0;
        }
        if (!*(s16 *)((char *)local_24n + local_58f * 8 + 126)) {
            break;
        }
        local_74j++;
    }
    local_4Cg = local_60e;
    for (local_6Cj = 1;; local_4Cg++, local_6Cj++) {
        if (local_4Cg >= 24) {
            local_4Cg = 0;
        }
        local_58f = local_4Cg + 1;
        if (local_58f >= 24) {
            local_58f = 0;
        }
        if (!*(s16 *)((char *)local_24n + local_58f * 8 + 126)) {
            break;
        }
        *(Block8 *)((char *)local_54c + 48) = ((Block8 *)local_24n)[local_4Cg + 15];
        *(Block8 *)((char *)local_54c + 56) = ((Block8 *)local_24n)[local_58f + 15];
        for (local_64h = 0; local_64h < 4; local_64h++) {
            *(int *)((char *)local_54c + local_64h * 4 + 80) = *(int *)((char *)local_54c + local_64h * 4 + 64);
            *(int *)((char *)local_54c + local_64h * 4 + 268) = *(int *)((char *)local_54c + local_64h * 4 + 236);
            *(int *)((char *)local_54c + local_64h * 4 + 284) = *(int *)((char *)local_54c + local_64h * 4 + 252);
        }
        local_54c->f60 = local_54c->f08;
        local_54c->f6C = local_54c->f68;
        func_0056D454(local_54c, 48, 0);
        func_0056D291(local_54c, local_6Cj, local_74j, 0);
        if (local_6Cj == local_74j) {
            for (local_64h = 0; local_64h < 4; local_64h++) {
                *(int *)((char *)local_54c + local_64h * 4 + 80) = *(int *)((char *)local_54c + local_64h * 4 + 64);
                *(int *)((char *)local_54c + local_64h * 4 + 268) = *(int *)((char *)local_54c + local_64h * 4 + 236);
                *(int *)((char *)local_54c + local_64h * 4 + 284) = *(int *)((char *)local_54c + local_64h * 4 + 252);
            }
            local_54c->f60 = local_54c->f08;
            func_0056D454(local_54c, 26, 1);
            func_0056D291(local_54c, local_6Cj, local_74j, 1);
        }
    }
    if (D_00DB2454) {
        return;
    }
    local_40b->f02++;
}

/* @draft 0x0056D1C2 ff7 func_0056D1C2 */
void func_0056D1C2(void)
{
    S_0056D1C2_m4 *local_4i;

    local_4i = (S_0056D1C2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_0089F044 = local_4i->f02;
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f0C, -(local_4i->f0C >> 3));
    D_0089F038 = func_00688985(0, D_00B960EC);
    D_0089F03C = func_00688945(0, D_00B960EC);
    D_00C10118 = func_005D1F6B((S_005D1F6B_8 *)&D_0089F038, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_4i->f02 >= 17) {
        local_4i->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
    }
}

/* @draft 0x0056D291 ff7 func_0056D291 */
void func_0056D291(S_0056D454_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_3Ck;
    int local_38e;
    int local_34[9];
    int local_10c;
    S_0056D291_mC *local_Ch;
    int local_8g;
    int local_4i;

    if (arg3) {
        local_4i = arg0->f6C;
        local_8g = arg0->f68;
    } else {
        func_00662E1F(104, 40, 40);
        local_10c = 0x1000 / arg2 * arg1;
        func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 100), local_10c, (P_00A76A28 *)((int)arg0 + 104));
        local_4i = arg0->f68;
        local_8g = arg0->f6C;
    }
    local_Ch = (S_0056D291_mC *)(int)local_34;
    local_3Ck = arg0->f60 + arg0->f08 >> 1 >> 2;
    for (local_10c = 0; local_10c < 4; local_10c++) {
        local_38e = local_10c + 1 & 3;
        local_Ch->f08 = *(int *)((char *)arg0 + local_10c * 4 + 64);
        local_Ch->f10 = *(int *)((char *)arg0 + local_38e * 4 + 64);
        local_Ch->f18 = *(int *)((char *)arg0 + local_10c * 4 + 80);
        local_Ch->f20 = *(int *)((char *)arg0 + local_38e * 4 + 80);
        local_Ch->f04 = local_4i;
        local_Ch->f0C = local_4i;
        local_Ch->f14 = local_8g;
        local_Ch->f1C = local_8g;
        local_Ch->f00 = local_Ch->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_Ch + 7) = 58;
        func_00666A17(*(int *)((char *)arg0 + local_10c * 4 + 236), *(int *)((char *)arg0 + local_10c * 4 + 252), *(int *)((char *)arg0 + local_38e * 4 + 236), *(int *)((char *)arg0 + local_38e * 4 + 252), *(int *)((char *)arg0 + local_10c * 4 + 268), *(int *)((char *)arg0 + local_10c * 4 + 284), *(int *)((char *)arg0 + local_38e * 4 + 268), *(int *)((char *)arg0 + local_38e * 4 + 284));
        func_00669EEE((S_00669EEE_m64 *)local_Ch);
    }
    D_00C10118 = (S_0044246C_m50 *)local_Ch;
}

/* @draft 0x0056D454 ff7 func_0056D454 */
void func_0056D454(S_0056D454_8 *arg0, int arg1, int arg2)
{
    int local_10i;
    int local_Cd;
    S_005BA91C_m1C *local_8e;
    int local_4i;

    if (arg2) {
        local_4i = func_006631F6(arg0->fC8) >> 2;
        arg0->f82 += local_4i * arg0->fAC >> 12;
        arg0->f86 += local_4i * arg0->fB0 >> 12;
        arg0->f8A += local_4i * arg0->fB4 >> 12;
    } else {
        arg0->fAC = arg0->f38 - arg0->f30;
        arg0->fB0 = arg0->f3A - arg0->f32;
        arg0->fB4 = arg0->f3C - arg0->f34;
        arg0->fC8 = func_00663370((P_00A21A58 *)((int)arg0 + 172), (P_00A21A58 *)((int)arg0 + 172));
        local_4i = func_005D31B0((P_00A97BB4 *)D_0089F028, (P_00A97BB4 *)((int)arg0 + 172), (P_00A21A58 *)((int)arg0 + 204));
        func_005D3261(local_4i, (S_005D3261_C *)((int)arg0 + 112), (S_005D3261_10 *)((int)arg0 + 204));
        arg0->f82 = arg0->f38;
        arg0->f86 = arg0->f3A;
        arg0->f8A = arg0->f3C;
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
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)((int)arg0 + 112), (S_00660E0B_8 *)((int)arg0 + 142));
    func_00663133((S_00663133_8 *)((int)arg0 + 142));
    func_006631C7((S_00660E0B_8 *)((int)arg0 + 142));
    func_00666D40();
    arg0->f08 = func_006679D7((P_00A2AB88 *)((int)arg0 + 16), (S_006672BF_C *)((int)arg0 + 24), (S_006672BF_10 *)((int)arg0 + 32), (S_006672BF_14 *)((int)arg0 + 40), (int *)((int)arg0 + 64), (int *)((int)arg0 + 68), (int *)((int)arg0 + 72), (int *)((int)arg0 + 76), (int)&local_Cd, (int *)(int)&local_10i);
    local_8e = func_00666A75(0);
    arg0->fEC = local_8e->f08;
    arg0->fFC = local_8e->f0C;
    local_8e = func_00666A75(1);
    arg0->fF0 = local_8e->f08;
    arg0->f100 = local_8e->f0C;
    local_8e = func_00666A75(2);
    arg0->fF4 = local_8e->f08;
    arg0->f104 = local_8e->f0C;
    local_8e = func_00666A75(3);
    arg0->fF8 = local_8e->f08;
    arg0->f108 = local_8e->f0C;
}

/* @draft 0x0056D787 ff7 func_0056D787 */
void func_0056D787(void)
{
    int local_4i;

    D_00C10118 = (S_0044246C_m50 *)(!D_00BE3EF8 ? D_00BF8118 : D_00C04118);
    if (D_00BF756C <= 1) {
        *D_00BF8110 = -1;
    }
    for (local_4i = 0; local_4i < 100; local_4i++) {
    }
}
