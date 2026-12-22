#include "game.h"

/* @draft 0x00457A00 ff7 func_00457A00 */
void func_00457A00(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A2A208) {
        local_E4o = 10;
        local_4i = (S_00428FFC_mC *)D_007D9250;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SPECIAL/LASBOSS1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A2A208, local_18e);
    }
}

/* @draft 0x00457A90 ff7 func_00457A90 */
void func_00457A90(int arg0, int arg1)
{
    D_007D9318 = 0x3000;
    D_00A2A1AC = 0;
    func_00457A00();
    func_00457ABC(arg0, arg1);
}

/* @draft 0x00457ABC ff7 func_00457ABC */
void func_00457ABC(int arg0, int arg1)
{
    int local_4i;

    D_00A2A1A8 = arg0;
    func_005BFE39(arg0, (S_005BFE39_C *)D_00A2A170);
    local_4i = func_005BEBC0((int)func_00458CF6) * 32 + (int)&D_00BECDC8[0].f00;
    func_005D2D70(arg1, D_00BD2828[arg1].f3A, (P_00BADF18 *)(local_4i + 4));
    func_005BFE39(D_00A2A1A8, (S_005BFE39_C *)(local_4i + 12));
    D_00A2A1FE = 0;
    D_00A2A1FA = D_00A2A1FE;
    D_00A2A202 = 0;
    func_00662598((P_009E5084 *)D_00A2A210, (S_005D2B8F_C *)D_00A2A1E8);
    func_00457B90((int)D_007D9320, (int)D_00A2A1E8, arg1);
    func_005BEBC0((int)func_00458C0B);
    D_00BEC99C = 1;
}

/* @draft 0x00457B90 ff7 func_00457B90 */
void func_00457B90(int arg0, int arg1, int arg2)
{
    S_00457B90_m4 *local_4i;

    local_4i = (S_00457B90_m4 *)(func_005BEBC0((int)func_00457BD0) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x00457BD0 ff7 func_00457BD0 */
void func_00457BD0(void)
{
    s16 local_20k;
    S_00457BD0_m1C *local_1Cl;
    P_009E5084 *local_18g;
    int local_14e;
    int local_10c;
    S_00457BD0_mC *local_Ch;
    P_00A21A58 *local_8g;
    int local_4i;

    local_Ch = (S_00457BD0_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18g = (P_009E5084 *)func_00660AC0(0);
    local_1Cl = (S_00457BD0_m1C *)((int)local_18g + 8);
    local_8g = (P_00A21A58 *)((int)local_1Cl + 8);
    if (!D_00DB2454) {
        if (!local_Ch->f02) {
            D_00A2A1BA = 0;
            D_00A2A17A = 0;
            D_00A2A1C4 = 0xffff;
            D_00A2A184 = 0xffff;
            local_Ch->f02 = 1;
        }
        while (!D_00A2A1BA || !D_00A2A17A) {
            local_20k = *local_Ch->f0C;
            local_Ch->f0C++;
            if (local_20k & 0x40) {
                D_00A2A1B0 = (P_00A2A1B0 *)&D_00A2A1B8;
                D_00A2A1B4 = (P_00A2A1B4 *)&D_00A2A178;
            } else {
                D_00A2A1B0 = (P_00A2A1B0 *)&D_00A2A178;
                D_00A2A1B4 = (P_00A2A1B4 *)&D_00A2A1B8;
            }
            D_00A2A1B0->f00 = local_20k & ~0xc0;
            switch ((u32)D_00A2A1B0->f00) {
            case 0:
                D_00A2A1B0->f02 = func_00458AF2((int *)((int)local_Ch + 12));
                break;
            case 1:
                D_00A2A1B0->f10 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_00A2A1B0->f12 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_00A2A1B0->f14 = *local_Ch->f0C;
                local_Ch->f0C++;
                break;
            case 2:
                D_00A2A1B0->f02 = func_00458AF2((int *)((int)local_Ch + 12));
                D_00A2A1B0->f20 = (*local_Ch->f0C - D_00A2A1B0->f10) / D_00A2A1B0->f02;
                local_Ch->f0C++;
                D_00A2A1B0->f22 = (*local_Ch->f0C - D_00A2A1B0->f12) / D_00A2A1B0->f02;
                local_Ch->f0C++;
                D_00A2A1B0->f24 = (*local_Ch->f0C - D_00A2A1B0->f14) / D_00A2A1B0->f02;
                local_Ch->f0C++;
                break;
            case 3:
                local_18g->f00 = D_00A2A1B4->f10 - D_00A2A1B0->f10;
                local_18g->f02 = D_00A2A1B4->f12 - D_00A2A1B0->f12;
                local_18g->f04 = D_00A2A1B4->f14 - D_00A2A1B0->f14;
                D_00A2A1B0->f04 = func_006631F6(local_18g->f00 * local_18g->f00 + local_18g->f02 * local_18g->f02 + local_18g->f04 * local_18g->f04);
                *(Block8 *)((char *)D_00A2A1B0 + 24) = *(Block8 *)((char *)D_00A2A1B0 + 16);
                D_00A2A1B0->f02 = func_00458AF2((int *)((int)local_Ch + 12));
                local_18g->f00 = *local_Ch->f0C;
                local_Ch->f0C++;
                local_18g->f02 = *local_Ch->f0C;
                local_Ch->f0C++;
                local_18g->f04 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_00A2A1B0->f20 = (local_18g->f00 - D_00A2A1B0->f10) / D_00A2A1B0->f02;
                D_00A2A1B0->f22 = (local_18g->f02 - D_00A2A1B0->f12) / D_00A2A1B0->f02;
                D_00A2A1B0->f24 = (local_18g->f04 - D_00A2A1B0->f14) / D_00A2A1B0->f02;
                switch (D_00A2A1B4->f00) {
                case 2:
                    local_1Cl->f00 = D_00A2A1B4->f10 + D_00A2A1B4->f20 * D_00A2A1B4->f02;
                    local_1Cl->f02 = D_00A2A1B4->f12 + D_00A2A1B4->f22 * D_00A2A1B4->f02;
                    local_1Cl->f04 = D_00A2A1B4->f14 + D_00A2A1B4->f24 * D_00A2A1B4->f02;
                    break;
                default:
                    local_1Cl->f00 = D_00A2A1B4->f10;
                    local_1Cl->f02 = D_00A2A1B4->f12;
                    local_1Cl->f04 = D_00A2A1B4->f14;
                }
                local_18g->f00 -= local_1Cl->f00;
                local_18g->f02 -= local_1Cl->f02;
                local_18g->f04 -= local_1Cl->f04;
                D_00A2A1B0->f08 = (func_006631F6(local_18g->f00 * local_18g->f00 + local_18g->f02 * local_18g->f02 + local_18g->f04 * local_18g->f04) - D_00A2A1B0->f04) / D_00A2A1B0->f02;
                break;
            case 4:
                D_00A2A1B0->f02 = func_00458AF2((int *)((int)local_Ch + 12));
                local_18g->f00 = *local_Ch->f0C - D_00A2A1B0->f10;
                local_Ch->f0C++;
                local_18g->f02 = *local_Ch->f0C - D_00A2A1B0->f12;
                local_Ch->f0C++;
                local_18g->f04 = *local_Ch->f0C - D_00A2A1B0->f14;
                local_Ch->f0C++;
                D_00A2A1B0->f18 = (local_18g->f00 - D_00A2A1B0->f20 * D_00A2A1B0->f02) * 2 / (D_00A2A1B0->f02 * D_00A2A1B0->f02);
                D_00A2A1B0->f1A = (local_18g->f02 - D_00A2A1B0->f22 * D_00A2A1B0->f02) * 2 / (D_00A2A1B0->f02 * D_00A2A1B0->f02);
                D_00A2A1B0->f1C = (local_18g->f04 - D_00A2A1B0->f24 * D_00A2A1B0->f02) * 2 / (D_00A2A1B0->f02 * D_00A2A1B0->f02);
                break;
            case 5:
                D_00A2A1B0->f02 = func_00458AF2((int *)((int)local_Ch + 12));
                D_00A2A1B0->f28 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_00A2A1B0->f04 = 0;
                D_00A2A1B0->f08 = 0x1000 / D_00A2A1B0->f02;
                D_00A2A1B0->f18 = D_00A2A1B0->f10;
                D_00A2A1B0->f1A = D_00A2A1B0->f12;
                D_00A2A1B0->f1C = D_00A2A1B0->f14;
                D_00A2A1B0->f20 = *local_Ch->f0C - D_00A2A1B0->f10;
                local_Ch->f0C++;
                D_00A2A1B0->f22 = *local_Ch->f0C - D_00A2A1B0->f12;
                local_Ch->f0C++;
                D_00A2A1B0->f24 = *local_Ch->f0C - D_00A2A1B0->f14;
                local_Ch->f0C++;
                break;
            case 6:
                if (!(D_00A2A1B0->f0C = *local_Ch->f0C++)) {
                    D_00A2A1B0->f0C = local_Ch->f14;
                }
                D_00A2A1B0->f0E = *local_Ch->f0C;
                local_Ch->f0C++;
                break;
            case 7:
                D_00A2A1B0->f0C = 0xffff;
                break;
            case 9:
                D_00A2A1B0->f02 = func_00458AF2((int *)((int)local_Ch + 12));
                break;
            case 8:
                D_00BF762C = *local_Ch->f0C;
                local_Ch->f0C++;
                break;
            default:
                local_Ch->f00 = 0xffff;
                return;
            }
        }
        D_00A2A1B0 = (P_00A2A1B0 *)&D_00A2A1B8;
        D_00A2A1B4 = (P_00A2A1B4 *)&D_00A2A178;
        for (local_14e = 0; local_14e < 2; local_14e++) {
            switch ((u32)D_00A2A1B0->f00) {
            case 0:
                break;
            case 4:
                D_00A2A1B0->f20 += D_00A2A1B0->f18;
                D_00A2A1B0->f22 += D_00A2A1B0->f1A;
                D_00A2A1B0->f24 += D_00A2A1B0->f1C;
            case 2:
                D_00A2A1B0->f10 += D_00A2A1B0->f20;
                D_00A2A1B0->f12 += D_00A2A1B0->f22;
                D_00A2A1B0->f14 += D_00A2A1B0->f24;
                break;
            case 3:
                D_00A2A1B0->f18 += D_00A2A1B0->f20;
                D_00A2A1B0->f1A += D_00A2A1B0->f22;
                D_00A2A1B0->f1C += D_00A2A1B0->f24;
                D_00A2A1B0->f04 += D_00A2A1B0->f08;
                local_8g->f00 = D_00A2A1B4->f10 - D_00A2A1B0->f18;
                local_8g->f04 = D_00A2A1B4->f12 - D_00A2A1B0->f1A;
                local_8g->f08 = D_00A2A1B4->f14 - D_00A2A1B0->f1C;
                func_00663433(local_8g, local_18g);
                D_00A2A1B0->f10 = D_00A2A1B4->f10 - (local_18g->f00 * D_00A2A1B0->f04 >> 12);
                D_00A2A1B0->f12 = D_00A2A1B4->f12 - (local_18g->f02 * D_00A2A1B0->f04 >> 12);
                D_00A2A1B0->f14 = D_00A2A1B4->f14 - (local_18g->f04 * D_00A2A1B0->f04 >> 12);
                break;
            case 5:
                D_00A2A1B0->f04 += D_00A2A1B0->f08;
                local_4i = D_00A2A1B0->f04;
                local_4i = func_00458B2C(local_4i, D_00A2A1B0->f28);
                D_00A2A1B0->f10 = D_00A2A1B0->f18 + (D_00A2A1B0->f20 * local_4i >> 12);
                D_00A2A1B0->f12 = D_00A2A1B0->f1A + (D_00A2A1B0->f22 * local_4i >> 12);
                D_00A2A1B0->f14 = D_00A2A1B0->f1C + (D_00A2A1B0->f24 * local_4i >> 12);
            }
            D_00A2A1B0->f02--;
            D_00A2A1B0 = (P_00A2A1B0 *)&D_00A2A178;
            D_00A2A1B4 = (P_00A2A1B4 *)&D_00A2A1B8;
        }
    }
    if (local_Ch->f10) {
        if (D_00A2A1B8 != 9) {
            func_00663133(local_Ch->f10);
            func_006631C7((S_00660E0B_8 *)local_Ch->f10);
            if (D_00A2A1C4 == -1) {
                func_0066298C((P_009E5084 *)&D_00A2A1C8, local_8g, (int *)(int)&local_10c);
                D_00BE3808 = local_8g->f00;
                D_00BE380A = local_8g->f04;
                D_00BE380C = local_8g->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00A2A1C8, local_8g);
                if (D_00A2A1C6 != -1) {
                    func_005D2D70(D_00A2A1C4, D_00A2A1C6, (P_00BADF18 *)local_18g);
                } else {
                    local_18g->f00 = D_00BD2828[D_00A2A1C4].f166;
                    local_18g->f02 = D_00BD2828[D_00A2A1C4].f168;
                    local_18g->f04 = D_00BD2828[D_00A2A1C4].f16A;
                }
                D_00BE3808 = local_8g->f00 + local_18g->f00;
                D_00BE380A = local_8g->f04 + local_18g->f02;
                D_00BE380C = local_8g->f08 + local_18g->f04;
                func_00663133(local_Ch->f10);
                func_006631C7((S_00660E0B_8 *)local_Ch->f10);
            }
        }
        if (D_00A2A178 != 9) {
            if (D_00A2A184 == -1) {
                func_0066298C((P_009E5084 *)&D_00A2A188, local_8g, (int *)(int)&local_10c);
                D_00BEC850 = local_8g->f00;
                D_00BEC852 = local_8g->f04;
                D_00BEC854 = local_8g->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00A2A188, local_8g);
                if (D_00A2A186 != -1) {
                    func_005D2D70(D_00A2A184, D_00A2A186, (P_00BADF18 *)local_18g);
                } else {
                    local_18g->f00 = D_00BD2828[D_00A2A184].f166;
                    local_18g->f02 = D_00BD2828[D_00A2A184].f168;
                    local_18g->f04 = D_00BD2828[D_00A2A184].f16A;
                }
                D_00BEC850 = local_8g->f00 + local_18g->f00;
                D_00BEC852 = local_8g->f04 + local_18g->f02;
                D_00BEC854 = local_8g->f08 + local_18g->f04;
            }
        }
    } else {
        if (D_00A2A1B8 != 9) {
            *(int *)&D_00BE3808 = D_00A2A1C8;
            *(int *)&D_00BE380C = D_00A2A1CC;
        }
        if (D_00A2A178 != 9) {
            *(int *)&D_00BEC850 = D_00A2A188;
            *(int *)&D_00BEC854 = D_00A2A18C;
        }
    }
}

/* @draft 0x00458AF2 ff7 func_00458AF2 */
s16 func_00458AF2(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00A2A156[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00458B2C ff7 func_00458B2C */
int func_00458B2C(int arg0, int arg1)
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
    } else {
        arg1 = -arg1;
        local_8 = arg1 >> 8;
        arg0 = 0x1000 - arg0;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
    }
    local_8 = (arg1 & 0xff) + 1;
    arg0 = arg0 * local_8 + local_Cb * (256 - local_8) >> 8;
    return arg0;
}

/* @draft 0x00458C0B ff7 func_00458C0B */
void func_00458C0B(void)
{
    S_00458C0B_m4 *local_4i;

    local_4i = (S_00458C0B_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 70) {
            D_00A2A1AC++;
        }
        D_00BEC852 += -D_00A2A1AC / 2 + local_4i->f02 % 2 * D_00A2A1AC;
        D_00BE380A += -D_00A2A1AC / 2 + local_4i->f02 % 2 * D_00A2A1AC;
        local_4i->f02++;
        if (local_4i->f02 == 70) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00458CF6 ff7 func_00458CF6 */
void func_00458CF6(void)
{
    S_00458CF6_mC *local_Cb;
    s16 local_8;
    S_00458CF6_m4 *local_4i;

    local_4i = (S_00458CF6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (!local_4i->f02) {
        local_Cb = (S_00458CF6_mC *)(func_005BEBC0((int)func_00459537) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = local_4i->f04;
        local_Cb->f06 = local_4i->f06;
        local_Cb->f08 = local_4i->f08;
        local_Cb->f18 = 0;
        func_00736F40(40, 64, 317, 0, 0, 0, 0, 0, 0);
    }
    if (local_4i->f02 < 70) {
        if (local_4i->f02 < 40) {
            local_Cb = (S_00458CF6_mC *)(func_005BEBC0((int)func_00459A82) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = local_4i->f04;
            local_Cb->f06 = 0xfe70;
            local_Cb->f08 = local_4i->f08;
            local_Cb->f0E = 0xffce;
            local_Cb->f14 = rand() % 0x800 - 0x400;
            local_Cb->f18 = rand() % 1000 + 500;
            local_Cb->f1A = 0x3000;
        } else {
            for (local_8 = 0; local_8 < 2; local_8++) {
                local_Cb = (S_00458CF6_mC *)(func_005BEBC0((int)func_00459A82) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cb->f04 = local_4i->f04;
                local_Cb->f06 = 0xfe70;
                local_Cb->f08 = local_4i->f08;
                local_Cb->f0E = 0xffce;
                local_Cb->f14 = rand() % 0x800 - 0x400;
                local_Cb->f18 = rand() % 0xbb8 + 1000;
                local_Cb->f1A = 0x4000;
            }
        }
    }
    if (local_4i->f02 == 70) {
        func_005BEBC0((int)func_00459312);
        local_Cb = (S_00458CF6_mC *)(func_005BEBC0((int)func_00459D6D) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = local_4i->f04;
        local_Cb->f06 = local_4i->f06;
        local_Cb->f08 = local_4i->f08;
        func_00736F40(40, 64, 386, 0, 0, 0, 0, 0, 0);
        func_00736F40(41, 64, 577, 0, 0, 0, 0, 0, 0);
    }
    if (local_4i->f02 == 110) {
        local_Cb = (S_00458CF6_mC *)(func_005BEBC0((int)func_00459E93) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = local_4i->f04;
        local_Cb->f06 = local_4i->f06;
        local_Cb->f08 = local_4i->f08;
    }
    if (local_4i->f02 == 130) {
        func_00736F40(42, 64, 318, 0, 0, 0, 0, 0, 0);
    }
    if (local_4i->f02 >= 130 && local_4i->f02 < 190) {
        if (!(local_4i->f02 % 10)) {
            local_Cb = (S_00458CF6_mC *)(func_005BEBC0((int)func_0045A0FF) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = local_4i->f04;
            local_Cb->f06 = local_4i->f06;
            local_Cb->f08 = local_4i->f08;
            local_Cb = (S_00458CF6_mC *)(func_005BEBC0((int)func_0045A0FF) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = local_4i->f04;
            local_Cb->f06 = local_4i->f06;
            local_Cb->f08 = local_4i->f08;
            local_Cb->f08 -= 0x1b53;
        }
        if (!(rand() % 2)) {
            local_Cb = (S_00458CF6_mC *)(func_005BEBC0((int)func_004593B6) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = 1000;
            local_Cb->f06 = local_4i->f06 + rand() % 1000 + (-500);
            local_Cb->f08 = rand() % 0xfa0 - 0x7d0;
            local_Cb->f0C = 0;
            local_Cb->f0E = 0;
            local_Cb->f10 = rand() % 0x400 - 0x600;
        }
        for (local_8 = 0; local_8 < 3; local_8++) {
            local_Cb = (S_00458CF6_mC *)(func_005BEBC0((int)func_00459C05) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cb->f04 = rand() % 600 + 0x640;
            local_Cb->f08 = rand() % 0xfa0 - 1000;
            local_Cb->f06 = -rand() % 400;
            local_Cb->f0C = 0;
            local_Cb->f0E = 0xff38;
            local_Cb->f10 = rand() % 100 + 400;
        }
        if (local_4i->f02 >= 170) {
            D_007D9318 -= 600;
        }
    }
    if (local_4i->f02 == 180) {
        for (local_8 = 0; local_8 < 10; local_8++) {
            if (D_00A2A1A8 & 1 << local_8) {
                func_005C00C8(local_8);
            }
        }
    }
    local_4i->f02++;
    if (local_4i->f02 == 200) {
        func_00736F40(40, 64, 0, 0, 0, 0, 0, 0, 0);
        D_00BEC99C = 0;
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00459312 ff7 func_00459312 */
void func_00459312(void)
{
    s16 local_Cb;
    s16 local_8;
    S_00459312_m4 *local_4i;

    local_4i = (S_00459312_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8 = (60 - local_4i->f02) * 4;
    local_Cb = (60 - local_4i->f02 * 3) * 4;
    if (local_Cb < 0) {
        local_Cb = 0;
    }
    D_00BEC990 = func_005BD3A6(local_8, local_Cb, local_Cb);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004593B6 ff7 func_004593B6 */
void func_004593B6(void)
{
    int local_4Cm[8];
    s16 local_2Cl;
    s16 local_28g[2];
    s16 local_24e;
    s16 local_20b;
    s16 local_1Cc[8];
    s16 local_Ci;
    int local_8h;
    S_004593B6_m4 *local_4i;

    local_4i = (S_004593B6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D93B0 = func_00688985(5, D_00A2A208);
    D_007D93B4 = func_00688945(5, D_00A2A208);
    for (local_Ci = 0; local_Ci < 3; local_Ci++) {
        *(s16 *)((char *)&local_20b + local_Ci * 2) = 0;
        local_28g[local_Ci + 1] = 0;
        *(s16 *)((char *)&local_2Cl + local_Ci * 2) = 0;
    }
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_4i + 4), (P_00A21A58 *)(int)(char *)((char *)local_1Cc + 2), (int *)(int)&local_8h);
    local_1Cc[0] = 0x3000;
    local_24e = local_1Cc[0];
    local_2Cl = local_24e;
    func_00662598((P_009E5084 *)((int)local_4i + 12), (S_005D2B8F_C *)(int)local_4Cm);
    func_006619F6((S_00663133_8 *)(int)&local_2Cl, (S_005D2B8F_C *)(int)local_4Cm);
    func_00663133((S_00663133_8 *)(int)&local_2Cl);
    func_006631C7((S_00660E0B_8 *)(int)&local_2Cl);
    D_007D93BC = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007D93B0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else if (D_007D93B0) {
        local_4i->f02++;
        if (local_4i->f02 == D_007D93B0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00459537 ff7 func_00459537 */
void func_00459537(void)
{
    s16 local_48j[2];
    s16 local_44g;
    int local_40i;
    int local_3Ci[4];
    int local_2Cg[2];
    int local_24e[2];
    S_00459537_m1C *local_1Ce;
    s16 local_18c;
    s16 local_14a;
    S_00459537_m10 *local_10n;
    s16 local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    local_10n = (S_00459537_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D93C0 = func_00688905(2, D_00A2A208);
    func_005D2AB4((P_009E5084 *)((int)local_10n + 4), local_10n->f18, -400);
    func_00662E1F(0, 0, 0);
    D_00A2A1A4 = func_005D1B14((S_005D1B14_8 *)&D_007D93C0, D_00BD27D8 + 112, 12, D_00A2A1A4);
    if (D_00DB2454) {
    } else {
        if (local_10n->f02 < 60) {
            for (local_18c = 0; local_18c < 2; local_18c++) {
                local_1Ce = (S_00459537_m1C *)(func_005BEBC0((int)func_004598BC) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ce->f04 = local_10n->f04;
                local_1Ce->f06 = local_10n->f06;
                local_1Ce->f08 = local_10n->f08;
                local_48j[0] = rand() % 0x640 - 800;
                local_48j[1] = rand() % 0x640 - 800;
                local_44g = 0;
                func_00662792((S_00662792_8 *)(int)local_48j, (S_00660E0B_8 *)(int)local_3Ci);
                *(int *)((char *)local_24e + 2) = 0;
                *(int *)((char *)local_2Cg + 6) = *(int *)((char *)local_24e + 2);
                *(int *)((char *)local_2Cg + 2) = *(int *)((char *)local_2Cg + 6);
                func_00663133((S_00663133_8 *)(int)local_3Ci);
                func_006631C7((S_00660E0B_8 *)(int)local_3Ci);
                func_00662A63((P_009E5084 *)D_007D93D0, (S_00662A63_C *)((int)local_1Ce + 12), (int *)(int)&local_40i);
                local_1Ce->f04 += -local_1Ce->f0C * 10;
                local_1Ce->f06 += -local_1Ce->f0E * 10;
                local_1Ce->f08 += -local_1Ce->f10 * 10;
            }
            if (!(rand() % 4)) {
                local_14a = rand() % 0x1000;
                local_Cj = local_10n->f18 / 5 + 200;
                local_8h[0] = local_10n->f04 + (func_00661FBD(local_14a) * local_Cj >> 12);
                local_8h[1] = local_10n->f06 + (func_00661FF8(local_14a) * local_Cj >> 12);
                local_4i = local_10n->f08;
                local_1Ce = (S_00459537_m1C *)(func_005BEBC0((int)func_004593B6) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ce->f04 = local_8h[0];
                local_1Ce->f06 = local_8h[1];
                local_1Ce->f08 = local_4i;
                local_1Ce->f0C = 0;
                local_1Ce->f0E = 0;
                local_1Ce->f10 = rand() % 800 + 0x670;
                local_1Ce = (S_00459537_m1C *)(func_005BEBC0((int)func_004599AF) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ce->f04 = local_8h[0];
                local_1Ce->f06 = local_8h[1];
                local_1Ce->f08 = local_4i;
            }
        }
        if (local_10n->f02 < 70) {
            local_10n->f18 += 80;
        } else {
            local_10n->f18 -= 40;
        }
        local_10n->f02++;
        if (local_10n->f02 == 110) {
            local_10n->f00 = 0xffff;
        }
    }
}

/* @draft 0x004598BC ff7 func_004598BC */
void func_004598BC(void)
{
    S_004598BC_m4 *local_4i;

    local_4i = (S_004598BC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D9390 = func_00688985(4, D_00A2A208);
    D_007D9394 = func_00688945(4, D_00A2A208);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_00A2A1A4 = func_005D1F6B((S_005D1F6B_8 *)&D_007D9390, D_00BD27D8 + 112, 12, D_00A2A1A4);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004599AF ff7 func_004599AF */
void func_004599AF(void)
{
    S_004599AF_m4 *local_4i;

    local_4i = (S_004599AF_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D93A0 = func_00688985(6, D_00A2A208);
    D_007D93A4 = func_00688945(6, D_00A2A208);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_007D93AC = local_4i->f02;
    D_00A2A1A4 = func_005D1F6B((S_005D1F6B_8 *)&D_007D93A0, D_00BD27D8 + 112, 12, D_00A2A1A4);
    if (D_00DB2454) {
    } else if (D_007D93A0) {
        local_4i->f02++;
        if (local_4i->f02 == D_007D93A0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00459A82 ff7 func_00459A82 */
void func_00459A82(void)
{
    s16 local_Cb[2];
    s16 local_8;
    S_00459A82_m4 *local_4i;

    local_4i = (S_00459A82_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D93D8 = func_00688985(7, D_00A2A208);
    D_007D93DC = func_00688945(7, D_00A2A208);
    local_Cb[0] = local_4i->f04 + (func_00661FF8(local_4i->f14) * local_4i->f18 >> 12);
    local_8 = local_4i->f08 + (func_00661FBD(local_4i->f14) * local_4i->f18 >> 12);
    local_Cb[1] = local_4i->f06;
    func_005D2AB4((P_009E5084 *)(int)local_Cb, local_4i->f1A, 0);
    D_007D93E4 = local_4i->f02;
    D_00A2A1A4 = func_005D1F6B((S_005D1F6B_8 *)&D_007D93D8, D_00BD27D8 + 112, 12, D_00A2A1A4);
    if (D_00DB2454) {
    } else {
        local_4i->f06 += local_4i->f0E;
        local_4i->f14 -= 64;
        local_4i->f18 += 40;
        local_4i->f0E -= 40;
        if (D_007D93D8) {
            local_4i->f02++;
            if (local_4i->f02 == D_007D93D8->f00->f04) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00459C05 ff7 func_00459C05 */
void func_00459C05(void)
{
    S_00459C05_m4 *local_4i;

    local_4i = (S_00459C05_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4i->f02 < 2) {
        D_007D93F4 = local_4i->f02;
        D_007D93E8 = func_00688985(8, D_00A2A208);
        D_007D93EC = func_00688945(8, D_00A2A208);
    } else {
        D_007D93F4 = local_4i->f02 - 2;
        D_007D93E8 = func_00688985(9, D_00A2A208);
        D_007D93EC = func_00688945(9, D_00A2A208);
    }
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x2000, 0);
    D_00A2A1A4 = func_005D1F6B((S_005D1F6B_8 *)&D_007D93E8, D_00BD27D8 + 112, 12, D_00A2A1A4);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E -= 50;
        if (D_007D93E8) {
            local_4i->f02++;
            if (local_4i->f02 == 6) {
                local_4i->f00 = 0xffff;
            }
        }
    }
}

/* @draft 0x00459D6D ff7 func_00459D6D */
void func_00459D6D(void)
{
    s16 local_4Cj[2];
    s16 local_48e;
    int local_44c[4];
    int local_34c[2];
    int local_2Cd[2];
    S_00459D6D_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00459D6D_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D9408 = func_00688905(3, D_00A2A208);
    local_4Cj[0] = local_24o->f02 * 256;
    local_4Cj[1] = local_24o->f02 * 256;
    local_48e = 0;
    func_00662598((P_009E5084 *)(int)local_4Cj, (S_005D2B8F_C *)(int)local_44c);
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)D_007D93F8);
    *(int *)((char *)local_34c + 2) = local_24o->f04;
    *(int *)((char *)local_34c + 6) = local_24o->f06;
    *(int *)((char *)local_2Cd + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44c, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00A2A1A4 = func_005D1B14((S_005D1B14_8 *)&D_007D9408, D_00BD27D8 + 112, 12, D_00A2A1A4);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 60) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x00459E93 ff7 func_00459E93 */
void func_00459E93(void)
{
    int local_48g[4];
    int local_38f[2];
    int local_30e[2];
    S_00459E93_m28 *local_28p;
    S_00459E93_m24 *local_24o;
    int local_20m[8];

    local_24o = (S_00459E93_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D9430 = func_00688905(0, D_00A2A208);
    func_00662598((P_009E5084 *)D_007D9428, (S_005D2B8F_C *)(int)local_48g);
    D_007D941C = local_24o->f02 * 0x640;
    func_00662E50((S_005D2B8F_C *)(int)local_48g, (P_00A97BB4 *)D_007D9418);
    *(int *)((char *)local_38f + 2) = local_24o->f04;
    *(int *)((char *)local_38f + 6) = local_24o->f06;
    *(int *)((char *)local_30e + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_48g, (S_00660E0B_8 *)(int)local_20m);
    func_00663133((S_00663133_8 *)(int)local_20m);
    func_006631C7((S_00660E0B_8 *)(int)local_20m);
    func_00662E1F(0, 0, 0);
    D_00A2A1A4 = func_005D1B14((S_005D1B14_8 *)&D_007D9430, D_00BD27D8 + 112, 12, D_00A2A1A4);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 < 15) {
            local_28p = (S_00459E93_m28 *)(func_005BEBC0((int)func_0045A001) * 32 + (int)&D_00BECDC8[0].f00);
            local_28p->f04 = 0x7d0;
            local_28p->f08 = local_24o->f08 + local_24o->f02 * 800;
            local_28p->f06 = 0;
        }
        local_24o->f02++;
        if (local_24o->f02 == 20) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0045A001 ff7 func_0045A001 */
void func_0045A001(void)
{
    S_0045A001_m8 *local_8a;
    S_0045A001_m4 *local_4i;

    local_4i = (S_0045A001_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 2)) {
            local_8a = (S_0045A001_m8 *)(func_005BEBC0((int)func_00459C05) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = local_4i->f04;
            local_8a->f08 = local_4i->f08 + rand() % 800 + (-400);
            local_8a->f06 = -rand() % 400;
            local_8a->f0C = 100;
            local_8a->f0E = 0xfe70;
            local_8a->f10 = -400 - rand() % 200;
        }
        local_4i->f02++;
        if (local_4i->f02 == 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0045A0FF ff7 func_0045A0FF */
void func_0045A0FF(void)
{
    int local_54j[4];
    int local_44h[2];
    int local_3C[2];
    S_0045A0FF_m34 *local_34e;
    int local_30b[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0045A0FF_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D9448 = func_00688905(1, D_00A2A208);
    func_00662598((P_009E5084 *)D_007D9440, (S_005D2B8F_C *)(int)local_54j);
    local_Ci = 0x5000;
    local_8h = D_007D9318;
    local_10 = local_8h;
    func_00662E50((S_005D2B8F_C *)(int)local_54j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_44h + 2) = local_34e->f04;
    *(int *)((char *)local_44h + 6) = local_34e->f06;
    *(int *)((char *)local_3C + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54j, (S_00660E0B_8 *)(int)local_30b);
    func_00663133((S_00663133_8 *)(int)local_30b);
    func_006631C7((S_00660E0B_8 *)(int)local_30b);
    func_00662E1F(0, 0, 0);
    D_00A2A1A4 = func_005D1B14((S_005D1B14_8 *)&D_007D9448, D_00BD27D8 + 112, 12, D_00A2A1A4);
    if (D_00DB2454) {
    } else {
        local_34e->f08 += 698;
        local_34e->f02++;
        if (local_34e->f02 == 10) {
            local_34e->f00 = 0xffff;
        }
    }
}
