#include "game.h"

/* @draft 0x00439970 ff7 func_00439970 */
void func_00439970(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_009E1838) {
        FUN_00428890(D_0099F688);
        func_005E37FD(6, (S_00428FFC_mC *)*(int *)D_0099F688);
        func_005E37FD(7, (S_00428FFC_mC *)*(int *)D_0099F688);
        local_E4o = 56;
        local_4i = (S_00428FFC_mC *)D_007CCDE8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("weapon/s_nova", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_009E1838, local_18e);
        func_0073BEB3(306, 0);
        func_0073BEB3(304, 0);
        func_0073BEB3(437, 0);
        func_0073BEB3(250, 0);
        func_0073BEB3(163, 0);
        func_0073BEB3(130, 0);
        func_0073BEB3(572, 0);
        func_0073BEB3(393, 0);
        func_0073BEB3(383, 0);
        func_0073BEB3(386, 0);
        func_0073BEB3(743, 0);
    }
}

/* @draft 0x00439AE1 ff7 func_00439AE1 */
void func_00439AE1(int arg0, int arg1)
{
    func_00439AF6(arg0, arg1);
}

/* @draft 0x00439AF6 ff7 func_00439AF6 */
void func_00439AF6(int arg0, int arg1)
{
    int unused_8d;
    s16 local_4i;

    D_009E0ECC = arg0;
    D_009E0F04 = arg1;
    func_005BEBC0((int)func_00439BDB);
    func_00662598((P_009E5084 *)D_009E18D0, (S_005D2B8F_C *)D_009E0FD8);
    D_009E0FF2 = 0;
    D_009E0FEE = D_009E0FF2;
    D_009E0FEA = D_009E0FEE;
    func_00439970();
    D_009A01B4 = func_004428C2();
    D_009E0EC0 = func_00666D07();
    D_009E0EEC = D_009E0EC0;
    D_009E0EE8 = D_009E0EEC;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_009A0200[local_4i] = D_00BD2828[local_4i].f25;
    }
    D_009E0EF0 = 0;
    D_009E0F3C = 0;
    D_00BEC99C = 1;
}

/* @draft 0x00439BDB ff7 func_00439BDB */
void func_00439BDB(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_Cb = 0;
    local_8 = (D_00BE386E & 0xfff) - (D_00BE38A2 & 0xfff) >= 0 ? (D_00BE386E & 0xfff) - (D_00BE38A2 & 0xfff) : -((D_00BE386E & 0xfff) - (D_00BE38A2 & 0xfff));
    if (local_8 > 0x800) {
        local_8 = 0x1000 - local_8;
    }
    if (local_8 > 256) {
        local_Cb++;
    }
    local_8 = (D_00BE386E & 0xfff) - (D_00BE38D6 & 0xfff) >= 0 ? (D_00BE386E & 0xfff) - (D_00BE38D6 & 0xfff) : -((D_00BE386E & 0xfff) - (D_00BE38D6 & 0xfff));
    if (local_8 > 0x800) {
        local_8 = 0x1000 - local_8;
    }
    if (local_8 > 256) {
        local_Cb++;
    }
    local_8 = (D_00BE38A2 & 0xfff) - (D_00BE38D6 & 0xfff) >= 0 ? (D_00BE38A2 & 0xfff) - (D_00BE38D6 & 0xfff) : -((D_00BE38A2 & 0xfff) - (D_00BE38D6 & 0xfff));
    if (local_8 > 0x800) {
        local_8 = 0x1000 - local_8;
    }
    if (local_8 > 256) {
        local_Cb++;
    }
    if (local_Cb) {
        func_00439E10((int)D_007CD248, (int)D_009E0FD8, D_009E0F04);
        func_005BEBC0((int)func_0043AE8B);
        *local_4i = 0xffff;
    }
}

/* @draft 0x00439E10 ff7 func_00439E10 */
void func_00439E10(int arg0, int arg1, int arg2)
{
    S_00439E10_m4 *local_4i;

    local_4i = (S_00439E10_m4 *)(func_005BEBC0((int)func_00439E50) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x00439E50 ff7 func_00439E50 */
void func_00439E50(void)
{
    s16 local_20k;
    S_00439E50_m1C *local_1Cl;
    P_009E5084 *local_18g;
    int local_14e;
    int local_10c;
    S_00439E50_mC *local_Ch;
    P_00A21A58 *local_8g;
    int local_4i;

    local_Ch = (S_00439E50_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18g = (P_009E5084 *)func_00660AC0(0);
    local_1Cl = (S_00439E50_m1C *)((int)local_18g + 8);
    local_8g = (P_00A21A58 *)((int)local_1Cl + 8);
    if (!D_00DB2454) {
        if (!local_Ch->f02) {
            D_009E0FA2 = 0;
            D_009E0E7A = 0;
            D_009E0FAC = 0xffff;
            D_009E0E84 = 0xffff;
            local_Ch->f02 = 1;
        }
        while (!D_009E0FA2 || !D_009E0E7A) {
            local_20k = *local_Ch->f0C;
            local_Ch->f0C++;
            if (local_20k & 0x40) {
                D_009E0F18 = (P_009E0F18 *)&D_009E0FA0;
                D_009E0F28 = (P_009E0F28 *)&D_009E0E78;
            } else {
                D_009E0F18 = (P_009E0F18 *)&D_009E0E78;
                D_009E0F28 = (P_009E0F28 *)&D_009E0FA0;
            }
            D_009E0F18->f00 = local_20k & ~0xc0;
            switch ((u32)D_009E0F18->f00) {
            case 0:
                D_009E0F18->f02 = func_0043AD72((int *)((int)local_Ch + 12));
                break;
            case 1:
                D_009E0F18->f10 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_009E0F18->f12 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_009E0F18->f14 = *local_Ch->f0C;
                local_Ch->f0C++;
                break;
            case 2:
                D_009E0F18->f02 = func_0043AD72((int *)((int)local_Ch + 12));
                D_009E0F18->f20 = (*local_Ch->f0C - D_009E0F18->f10) / D_009E0F18->f02;
                local_Ch->f0C++;
                D_009E0F18->f22 = (*local_Ch->f0C - D_009E0F18->f12) / D_009E0F18->f02;
                local_Ch->f0C++;
                D_009E0F18->f24 = (*local_Ch->f0C - D_009E0F18->f14) / D_009E0F18->f02;
                local_Ch->f0C++;
                break;
            case 3:
                local_18g->f00 = D_009E0F28->f10 - D_009E0F18->f10;
                local_18g->f02 = D_009E0F28->f12 - D_009E0F18->f12;
                local_18g->f04 = D_009E0F28->f14 - D_009E0F18->f14;
                D_009E0F18->f04 = func_006631F6(local_18g->f00 * local_18g->f00 + local_18g->f02 * local_18g->f02 + local_18g->f04 * local_18g->f04);
                *(Block8 *)((char *)D_009E0F18 + 24) = *(Block8 *)((char *)D_009E0F18 + 16);
                D_009E0F18->f02 = func_0043AD72((int *)((int)local_Ch + 12));
                local_18g->f00 = *local_Ch->f0C;
                local_Ch->f0C++;
                local_18g->f02 = *local_Ch->f0C;
                local_Ch->f0C++;
                local_18g->f04 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_009E0F18->f20 = (local_18g->f00 - D_009E0F18->f10) / D_009E0F18->f02;
                D_009E0F18->f22 = (local_18g->f02 - D_009E0F18->f12) / D_009E0F18->f02;
                D_009E0F18->f24 = (local_18g->f04 - D_009E0F18->f14) / D_009E0F18->f02;
                switch (D_009E0F28->f00) {
                case 2:
                    local_1Cl->f00 = D_009E0F28->f10 + D_009E0F28->f20 * D_009E0F28->f02;
                    local_1Cl->f02 = D_009E0F28->f12 + D_009E0F28->f22 * D_009E0F28->f02;
                    local_1Cl->f04 = D_009E0F28->f14 + D_009E0F28->f24 * D_009E0F28->f02;
                    break;
                default:
                    local_1Cl->f00 = D_009E0F28->f10;
                    local_1Cl->f02 = D_009E0F28->f12;
                    local_1Cl->f04 = D_009E0F28->f14;
                }
                local_18g->f00 -= local_1Cl->f00;
                local_18g->f02 -= local_1Cl->f02;
                local_18g->f04 -= local_1Cl->f04;
                D_009E0F18->f08 = (func_006631F6(local_18g->f00 * local_18g->f00 + local_18g->f02 * local_18g->f02 + local_18g->f04 * local_18g->f04) - D_009E0F18->f04) / D_009E0F18->f02;
                break;
            case 4:
                D_009E0F18->f02 = func_0043AD72((int *)((int)local_Ch + 12));
                local_18g->f00 = *local_Ch->f0C - D_009E0F18->f10;
                local_Ch->f0C++;
                local_18g->f02 = *local_Ch->f0C - D_009E0F18->f12;
                local_Ch->f0C++;
                local_18g->f04 = *local_Ch->f0C - D_009E0F18->f14;
                local_Ch->f0C++;
                D_009E0F18->f18 = (local_18g->f00 - D_009E0F18->f20 * D_009E0F18->f02) * 2 / (D_009E0F18->f02 * D_009E0F18->f02);
                D_009E0F18->f1A = (local_18g->f02 - D_009E0F18->f22 * D_009E0F18->f02) * 2 / (D_009E0F18->f02 * D_009E0F18->f02);
                D_009E0F18->f1C = (local_18g->f04 - D_009E0F18->f24 * D_009E0F18->f02) * 2 / (D_009E0F18->f02 * D_009E0F18->f02);
                break;
            case 5:
                D_009E0F18->f02 = func_0043AD72((int *)((int)local_Ch + 12));
                D_009E0F18->f28 = *local_Ch->f0C;
                local_Ch->f0C++;
                D_009E0F18->f04 = 0;
                D_009E0F18->f08 = 0x1000 / D_009E0F18->f02;
                D_009E0F18->f18 = D_009E0F18->f10;
                D_009E0F18->f1A = D_009E0F18->f12;
                D_009E0F18->f1C = D_009E0F18->f14;
                D_009E0F18->f20 = *local_Ch->f0C - D_009E0F18->f10;
                local_Ch->f0C++;
                D_009E0F18->f22 = *local_Ch->f0C - D_009E0F18->f12;
                local_Ch->f0C++;
                D_009E0F18->f24 = *local_Ch->f0C - D_009E0F18->f14;
                local_Ch->f0C++;
                break;
            case 6:
                if (!(D_009E0F18->f0C = *local_Ch->f0C++)) {
                    D_009E0F18->f0C = local_Ch->f14;
                }
                D_009E0F18->f0E = *local_Ch->f0C;
                local_Ch->f0C++;
                break;
            case 7:
                D_009E0F18->f0C = 0xffff;
                break;
            case 9:
                D_009E0F18->f02 = func_0043AD72((int *)((int)local_Ch + 12));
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
        D_009E0F18 = (P_009E0F18 *)&D_009E0FA0;
        D_009E0F28 = (P_009E0F28 *)&D_009E0E78;
        for (local_14e = 0; local_14e < 2; local_14e++) {
            switch ((u32)D_009E0F18->f00) {
            case 0:
                break;
            case 4:
                D_009E0F18->f20 += D_009E0F18->f18;
                D_009E0F18->f22 += D_009E0F18->f1A;
                D_009E0F18->f24 += D_009E0F18->f1C;
            case 2:
                D_009E0F18->f10 += D_009E0F18->f20;
                D_009E0F18->f12 += D_009E0F18->f22;
                D_009E0F18->f14 += D_009E0F18->f24;
                break;
            case 3:
                D_009E0F18->f18 += D_009E0F18->f20;
                D_009E0F18->f1A += D_009E0F18->f22;
                D_009E0F18->f1C += D_009E0F18->f24;
                D_009E0F18->f04 += D_009E0F18->f08;
                local_8g->f00 = D_009E0F28->f10 - D_009E0F18->f18;
                local_8g->f04 = D_009E0F28->f12 - D_009E0F18->f1A;
                local_8g->f08 = D_009E0F28->f14 - D_009E0F18->f1C;
                func_00663433(local_8g, local_18g);
                D_009E0F18->f10 = D_009E0F28->f10 - (local_18g->f00 * D_009E0F18->f04 >> 12);
                D_009E0F18->f12 = D_009E0F28->f12 - (local_18g->f02 * D_009E0F18->f04 >> 12);
                D_009E0F18->f14 = D_009E0F28->f14 - (local_18g->f04 * D_009E0F18->f04 >> 12);
                break;
            case 5:
                D_009E0F18->f04 += D_009E0F18->f08;
                local_4i = D_009E0F18->f04;
                local_4i = func_0043ADAC(local_4i, D_009E0F18->f28);
                D_009E0F18->f10 = D_009E0F18->f18 + (D_009E0F18->f20 * local_4i >> 12);
                D_009E0F18->f12 = D_009E0F18->f1A + (D_009E0F18->f22 * local_4i >> 12);
                D_009E0F18->f14 = D_009E0F18->f1C + (D_009E0F18->f24 * local_4i >> 12);
            }
            D_009E0F18->f02--;
            D_009E0F18 = (P_009E0F18 *)&D_009E0E78;
            D_009E0F28 = (P_009E0F28 *)&D_009E0FA0;
        }
    }
    if (local_Ch->f10) {
        if (D_009E0FA0 != 9) {
            func_00663133(local_Ch->f10);
            func_006631C7((S_00660E0B_8 *)local_Ch->f10);
            if (D_009E0FAC == -1) {
                func_0066298C((P_009E5084 *)&D_009E0FB0, local_8g, (int *)(int)&local_10c);
                D_00BE3808 = local_8g->f00;
                D_00BE380A = local_8g->f04;
                D_00BE380C = local_8g->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_009E0FB0, local_8g);
                if (D_009E0FAE != -1) {
                    func_005D2D70(D_009E0FAC, D_009E0FAE, (P_00BADF18 *)local_18g);
                } else {
                    local_18g->f00 = D_00BD2828[D_009E0FAC].f166;
                    local_18g->f02 = D_00BD2828[D_009E0FAC].f168;
                    local_18g->f04 = D_00BD2828[D_009E0FAC].f16A;
                }
                D_00BE3808 = local_8g->f00 + local_18g->f00;
                D_00BE380A = local_8g->f04 + local_18g->f02;
                D_00BE380C = local_8g->f08 + local_18g->f04;
                func_00663133(local_Ch->f10);
                func_006631C7((S_00660E0B_8 *)local_Ch->f10);
            }
        }
        if (D_009E0E78 != 9) {
            if (D_009E0E84 == -1) {
                func_0066298C((P_009E5084 *)&D_009E0E88, local_8g, (int *)(int)&local_10c);
                D_00BEC850 = local_8g->f00;
                D_00BEC852 = local_8g->f04;
                D_00BEC854 = local_8g->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_009E0E88, local_8g);
                if (D_009E0E86 != -1) {
                    func_005D2D70(D_009E0E84, D_009E0E86, (P_00BADF18 *)local_18g);
                } else {
                    local_18g->f00 = D_00BD2828[D_009E0E84].f166;
                    local_18g->f02 = D_00BD2828[D_009E0E84].f168;
                    local_18g->f04 = D_00BD2828[D_009E0E84].f16A;
                }
                D_00BEC850 = local_8g->f00 + local_18g->f00;
                D_00BEC852 = local_8g->f04 + local_18g->f02;
                D_00BEC854 = local_8g->f08 + local_18g->f04;
            }
        }
    } else {
        if (D_009E0FA0 != 9) {
            *(int *)&D_00BE3808 = D_009E0FB0;
            *(int *)&D_00BE380C = D_009E0FB4;
        }
        if (D_009E0E78 != 9) {
            *(int *)&D_00BEC850 = D_009E0E88;
            *(int *)&D_00BEC854 = D_009E0E8C;
        }
    }
}

/* @draft 0x0043AD72 ff7 func_0043AD72 */
s16 func_0043AD72(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_009A022E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x0043ADAC ff7 func_0043ADAC */
int func_0043ADAC(int arg0, int arg1)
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

/* WHAT IT DOES: Runs the time line of a long battle effect.
 * HOW: The frame number is brought down segment by segment. In each segment tasks are started at fixed
 *      frames and get the values they need. When the last segment sets the end flag, the memory is released
 *      and the task ends. Each empty if (0) is a test the compiler left out: no code of it is left, only a
 *      gap in the order the registers are used.
 * Entry: nothing. Exit: nothing; the frame count of the task goes up unless the battle is paused. */
/* @implements 0x0043AE8B ff7 func_0043AE8B */
void func_0043AE8B(void)
{
    s16 local_150n[2];
    s16 local_14Cn;
    int unused_148k;
    s16 local_144i[2];
    s16 local_140g;
    int local_13Ck[72];
    S_0043AE8B_m1C *local_1Ce;
    int unused_18m;
    s16 local_14a;
    int unused_10j;
    S_0043AE8B_mC *local_Cj;
    s16 local_8h;
    s16 local_4i;

    local_Cj = (S_0043AE8B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_4i = local_Cj->f02 - 1;
    local_4i = local_4i;
    if (local_4i < 20) {
        if (local_4i == 1) {
            func_005BFF63(40, 64, 41);
        }
        if (!local_4i) {
            D_009E0F38 = (s16 *)D_009DDA50;
            D_009E0250 = (s16 *)D_009DDE50;
            D_009E0E6C = (S_0044246C_18 *)D_009DE250;
            D_009A01BC = (P_009A01BC *)D_009DF250;
            D_00BD2828[D_009E0F04].f3E = D_00BD2828[D_009E0F04].f3E | 2;
        }
        if (local_4i == 1) {
            local_144i[0] = 0;
            local_144i[1] = 0;
            local_140g = 0x8300;
            func_0043D071((int *)((int)D_009A01B4 + (D_009A01B4->f1C & 0x7fffffff)), (S_0043D071_C *)(int)local_144i);
            if (0) {
                /* left out by the compiler */
            }
        }
        if (local_4i == 19) {
            D_00BEE214 |= 7;
        }
    } else {
        local_4i -= 20;
        if (local_4i < 60) {
            if (!local_4i) {
                func_005BFF63(32, 64, 740);
                func_005BFF63(40, 64, 503);
                func_005BFF63(41, 64, 676);
            }
            if (!local_4i) {
                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004420E9) * 32 + (int)&D_00BECDC8[0].f00);
                func_00441BEE();
                func_005BEBC0((int)func_00441CD3);
                D_009E0EF0 = 1;
                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0044200C) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ce->f04 = 0;
                local_1Ce->f06 = 0;
                local_1Ce->f08 = 0;
                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00441917) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ce->f04 = 0xbb8;
                local_1Ce->f06 = 0;
                local_1Ce->f08 = 0xbb8;
                local_1Ce->f16 = 0;
                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00441917) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ce->f04 = 0xf830;
                local_1Ce->f06 = 0;
                local_1Ce->f08 = 0xf830;
                local_1Ce->f16 = 1;
            }
        } else {
            local_4i -= 60;
            if (local_4i < 20) {
                if (local_4i == 19) {
                    for (local_14a = 0; local_14a < 10; local_14a++) {
                        D_00BD2828[local_14a].f25 |= 6;
                    }
                }
            } else {
                local_4i -= 20;
                if (local_4i < 60) {
                    if (local_4i == 10) {
                        func_005BFF63(40, 64, 724);
                    }
                    if (local_4i == 10) {
                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004417BD) * 32 + (int)&D_00BECDC8[0].f00);
                        local_1Ce->f04 = 0;
                        local_1Ce->f06 = 400;
                        local_1Ce->f08 = 0xfa0;
                    }
                } else {
                    local_4i -= 60;
                    if (local_4i < 75) {
                        if (!local_4i) {
                            func_005BFF63(40, 64, 680);
                        }
                        if (!local_4i) {
                            local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043D802) * 32 + (int)&D_00BECDC8[0].f00);
                            local_1Ce->f16 = 0;
                        }
                        if (local_4i == 50) {
                            local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043D5C4) * 32 + (int)&D_00BECDC8[0].f00);
                            local_1Ce->f16 = 0;
                        }
                    } else {
                        local_4i -= 75;
                        if (local_4i < 90) {
                            if (!local_4i) {
                                func_005BFF63(41, 64, 306);
                            }
                            if (!local_4i) {
                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043D44F) * 32 + (int)&D_00BECDC8[0].f00);
                                local_1Ce->f04 = 0xfd44;
                                local_1Ce->f06 = 0xfe70;
                                local_1Ce->f08 = 0xfa0;
                                local_1Ce->f16 = 0;
                                local_1Ce->f14 = 30;
                            }
                            if (local_4i == 30) {
                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043D44F) * 32 + (int)&D_00BECDC8[0].f00);
                                local_1Ce->f04 = 0;
                                local_1Ce->f06 = 100;
                                local_1Ce->f08 = 0xfa0;
                                local_1Ce->f16 = 1;
                                local_1Ce->f14 = 30;
                            }
                            if (!local_4i) {
                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004412E5) * 32 + (int)&D_00BECDC8[0].f00);
                                local_1Ce->f04 = 0;
                                local_1Ce->f06 = 0xec78;
                                local_1Ce->f08 = 0xd8f0;
                                local_1Ce->f0C = 0xffff;
                                local_1Ce->f0E = 27;
                                local_1Ce->f10 = 0xffca;
                                D_009E1010 = 0x1000;
                                D_009E1014 = 0x1000;
                                D_009E1018 = 0;
                                D_009E1028 = 0x1000;
                                D_009E102C = 0x1000;
                                D_009E1030 = 0x1000;
                                local_1Ce->f1A = 90;
                            }
                        } else {
                            local_4i -= 90;
                            if (local_4i < 135) {
                                if (!local_4i) {
                                    func_005BFF63(42, 64, 652);
                                }
                                if (local_4i == 15) {
                                    func_005BFF63(40, 64, 306);
                                }
                                if (local_4i == 115) {
                                    func_005BFF63(40, 64, 304);
                                }
                                if (!local_4i) {
                                    local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004415DB) * 32 + (int)&D_00BECDC8[0].f00);
                                    D_009A01D0 = 256;
                                    D_009A01D2 = 0;
                                    D_009A01D4 = 0;
                                    local_1Ce->f04 = 0;
                                    local_1Ce->f06 = 0;
                                    local_1Ce->f08 = 0xb1e0;
                                    local_1Ce->f0C = 0;
                                    local_1Ce->f0E = 0;
                                    local_1Ce->f10 = 0x800;
                                    local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004412E5) * 32 + (int)&D_00BECDC8[0].f00);
                                    local_1Ce->f04 = 0xff6a;
                                    local_1Ce->f06 = 0xf60a;
                                    local_1Ce->f08 = 0xc5cc;
                                    local_1Ce->f0C = 0xffff;
                                    local_1Ce->f0E = 27;
                                    local_1Ce->f10 = 0xffca;
                                    D_009E1010 = 0x1000;
                                    D_009E1014 = 0x1000;
                                    D_009E1018 = 0x1000;
                                    D_009E1028 = 0;
                                    D_009E102C = 0;
                                    D_009E1030 = 0;
                                    local_1Ce->f1A = 90;
                                }
                                if (local_4i == 115) {
                                    local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043CC7C) * 32 + (int)&D_00BECDC8[0].f00);
                                    local_1Ce->f16 = 60;
                                }
                            } else {
                                local_4i -= 135;
                                if (local_4i < 20) {
                                    if (0) {
                                        /* left out by the compiler */
                                    }
                                    if (local_4i == 9) {
                                        D_007CD8C0 = func_00688905(9, D_009E1838);
                                        D_009E100C = (int)D_007BBC18;
                                        D_009E0EAC = (int)D_007BDDD8;
                                        D_009E0F64 = 0;
                                        if (D_007CD8C0) {
                                            func_006735AA((int)func_0044070A, D_007CD8C0->f04);
                                        }
                                    }
                                    if (0) {
                                        /* left out by the compiler */
                                    }
                                    if (0) {
                                        /* left out by the compiler */
                                    }
                                } else {
                                    local_4i -= 20;
                                    if (local_4i < 85) {
                                        if (!local_4i) {
                                            func_005BFF63(32, 64, 741);
                                        }
                                        if (local_4i == 30) {
                                            func_005BFF63(40, 64, 437);
                                        }
                                        if (local_4i == 50) {
                                            func_005BFF63(40, 64, 657);
                                        }
                                        if (!local_4i) {
                                            D_009E0F38 = (s16 *)D_009BDA50;
                                            D_009E0250 = (s16 *)D_009BDE50;
                                            D_009E0E6C = (S_0044246C_18 *)D_009BE250;
                                            D_009A01BC = (P_009A01BC *)D_009BF250;
                                            local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004410D6) * 32 + (int)&D_00BECDC8[0].f00);
                                            local_1Ce->f04 = 0;
                                            local_1Ce->f06 = 0;
                                            local_1Ce->f08 = 0;
                                            local_144i[0] = 0;
                                            local_144i[1] = 0;
                                            local_140g = 0x2710;
                                            func_0043D071((int *)D_007B93F0, (S_0043D071_C *)(int)local_144i);
                                            local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004412E5) * 32 + (int)&D_00BECDC8[0].f00);
                                            local_1Ce->f04 = 0;
                                            local_1Ce->f06 = 0;
                                            local_1Ce->f08 = 0x2ee0;
                                            local_1Ce->f0C = 0;
                                            local_1Ce->f0E = 0;
                                            local_1Ce->f10 = 0xff10;
                                            local_1Ce->f1A = 85;
                                            D_009E1010 = 0x3f00;
                                            D_009E1014 = 0x3f00;
                                            D_009E1018 = 0x3f00;
                                            D_009E1028 = 0;
                                            D_009E102C = 0;
                                            D_009E1030 = 0;
                                        }
                                        if (local_4i == 20) {
                                            local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440F6E) * 32 + (int)&D_00BECDC8[0].f00);
                                            local_1Ce->f04 = 500;
                                            local_1Ce->f06 = 200;
                                            local_1Ce->f08 = 0xfa0;
                                            local_1Ce->f16 = 0;
                                        }
                                        if (local_4i == 50) {
                                            local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0044046E) * 32 + (int)&D_00BECDC8[0].f00);
                                            local_1Ce->f04 = 0;
                                            local_1Ce->f06 = 0;
                                            local_1Ce->f08 = 0;
                                            local_1Ce->f18 = 0x3000;
                                        }
                                        if (0) {
                                            /* left out by the compiler */
                                        }
                                        if (0) {
                                            /* left out by the compiler */
                                        }
                                    } else {
                                        local_4i -= 85;
                                        if (local_4i < 50) {
                                            if (!local_4i) {
                                                func_005BFF63(40, 64, 111);
                                            }
                                            if (!local_4i) {
                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440E3D) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_1Ce->f04 = 0;
                                                local_1Ce->f06 = 0;
                                                local_1Ce->f08 = 0;
                                            }
                                            if (!local_4i) {
                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440F6E) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_1Ce->f04 = 500;
                                                local_1Ce->f06 = 200;
                                                local_1Ce->f08 = 0xfa0;
                                                local_1Ce->f16 = 1;
                                            }
                                            if (0) {
                                                /* left out by the compiler */
                                            }
                                            if (0) {
                                                /* left out by the compiler */
                                            }
                                        } else {
                                            local_4i -= 50;
                                            if (local_4i < 95) {
                                                if (local_4i == 40) {
                                                    func_005BFF63(40, 64, 437);
                                                }
                                                if (local_4i == 70 || (local_4i == 75 || local_4i == 80)) {
                                                    func_005BFF63(40, 64, 250);
                                                }
                                                if (!local_4i) {
                                                    local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440D5C) * 32 + (int)&D_00BECDC8[0].f00);
                                                    local_1Ce->f04 = 0;
                                                    local_1Ce->f06 = 0;
                                                    local_1Ce->f08 = 0;
                                                    local_150n[0] = 0;
                                                    local_150n[1] = 0;
                                                    local_14Cn = 256;
                                                    func_0066239E((P_00B3F1F0 *)(int)local_150n, (S_00663133_8 *)(int)local_13Ck);
                                                    local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440C65) * 32 + (int)&D_00BECDC8[0].f00);
                                                    local_144i[0] = 0x7d0;
                                                    local_144i[1] = 0;
                                                    local_140g = 0;
                                                    func_006617FF((S_005D2B8F_C *)(int)local_13Ck, (P_009E5084 *)(int)local_144i, (P_00BADF18 *)(int)local_144i);
                                                    local_1Ce->f04 = local_144i[0];
                                                    local_1Ce->f06 = local_144i[1];
                                                    local_1Ce->f08 = local_140g + 0x7d0;
                                                    for (local_14a = 0; local_14a < 32; local_14a++) {
                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004409DC) * 32 + (int)&D_00BECDC8[0].f00);
                                                        local_1Ce->f04 = local_14a * 130 - 580;
                                                        local_1Ce->f06 = rand() % 500 * 2 + (-500);
                                                        local_1Ce->f08 = rand() % 0x9c4 * 2 + 1000;
                                                        local_1Ce->f0C = rand() % 0x400;
                                                        local_1Ce->f0E = rand() % 0x400;
                                                        local_1Ce->f10 = rand() % 0x400;
                                                        func_006617FF((S_005D2B8F_C *)(int)local_13Ck, (P_009E5084 *)((int)local_1Ce + 4), (P_00BADF18 *)((int)local_1Ce + 4));
                                                        local_1Ce->f16 = rand() % 3;
                                                        local_1Ce->f1A = (local_14a * 24 >> 4) + 45;
                                                    }
                                                    local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004412E5) * 32 + (int)&D_00BECDC8[0].f00);
                                                    D_009E0260 = local_1Ce;
                                                    local_1Ce->f04 = 0xbf94;
                                                    local_1Ce->f06 = 0;
                                                    local_1Ce->f08 = 0xee93;
                                                    func_006617FF((S_005D2B8F_C *)(int)local_13Ck, (P_009E5084 *)((int)local_1Ce + 4), (P_00BADF18 *)((int)local_1Ce + 4));
                                                    local_1Ce->f0C = 0x6400;
                                                    local_1Ce->f0E = 0;
                                                    local_1Ce->f10 = 0x3e80;
                                                    func_006617FF((S_005D2B8F_C *)(int)local_13Ck, (P_009E5084 *)((int)local_1Ce + 12), (P_00BADF18 *)((int)local_1Ce + 12));
                                                    local_1Ce->f0C = (local_1Ce->f0C - local_1Ce->f04) / 95;
                                                    local_1Ce->f0E = (local_1Ce->f0E - local_1Ce->f06) / 95;
                                                    local_1Ce->f10 = (local_1Ce->f10 - local_1Ce->f08) / 95;
                                                    local_1Ce->f1A = 95;
                                                    D_009E1010 = 0x4f00;
                                                    D_009E1014 = 0x4f00;
                                                    D_009E1018 = 0x7e00;
                                                    D_009E1028 = 0x4f00;
                                                    D_009E102C = 0x4f00;
                                                    D_009E1030 = 0x7e00;
                                                }
                                                if (0) {
                                                    /* left out by the compiler */
                                                }
                                            } else {
                                                local_4i -= 95;
                                                if (local_4i < 140) {
                                                    if (!local_4i) {
                                                        func_005BFF63(40, 64, 279);
                                                        func_005BFF63(41, 64, 115);
                                                    }
                                                    if (local_4i == 70) {
                                                        func_005BFF63(42, 64, 163);
                                                    }
                                                    if (local_4i == 100) {
                                                        func_005BFF63(40, 64, 130);
                                                    }
                                                    if (!local_4i) {
                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004407BA) * 32 + (int)&D_00BECDC8[0].f00);
                                                        local_1Ce->f04 = 0;
                                                        local_1Ce->f06 = 0;
                                                        local_1Ce->f08 = 0;
                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004412E5) * 32 + (int)&D_00BECDC8[0].f00);
                                                        local_1Ce->f04 = 0;
                                                        local_1Ce->f06 = 0;
                                                        local_1Ce->f08 = 0x61a8;
                                                        local_1Ce->f0C = 0;
                                                        local_1Ce->f0E = 0;
                                                        local_1Ce->f10 = 0xfe9b;
                                                        local_1Ce->f1A = 100;
                                                        D_009E1010 = 0x1000;
                                                        D_009E1014 = 0x1000;
                                                        D_009E1018 = 0x2000;
                                                        D_009E1028 = 0x1000;
                                                        D_009E102C = 0x1000;
                                                        D_009E1030 = 0x2000;
                                                    }
                                                    if (local_4i == 5) {
                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440F6E) * 32 + (int)&D_00BECDC8[0].f00);
                                                        local_1Ce->f04 = 500;
                                                        local_1Ce->f06 = 200;
                                                        local_1Ce->f08 = 0xfa0;
                                                        local_1Ce->f16 = 2;
                                                    }
                                                    if (local_4i >= 100 && (local_4i < 130 && !(local_4i % 1))) {
                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004405C1) * 32 + (int)&D_00BECDC8[0].f00);
                                                        local_1Ce->f04 = 0;
                                                        local_1Ce->f06 = 0;
                                                        local_1Ce->f08 = 0;
                                                        local_1Ce->f0C = 512 - rand() % 0x400;
                                                        local_1Ce->f0E = 0;
                                                        local_1Ce->f10 = rand() % 0x1000;
                                                        local_1Ce->f18 = rand() % 0x1f00 + 0x6000;
                                                    }
                                                    if (local_4i == 120) {
                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0044033B) * 32 + (int)&D_00BECDC8[0].f00);
                                                        local_1Ce->f04 = 0;
                                                        local_1Ce->f06 = 0;
                                                        local_1Ce->f08 = 0;
                                                        local_1Ce->f18 = 0x7f00;
                                                    }
                                                    if (local_4i == 139) {
                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043CBBD) * 32 + (int)&D_00BECDC8[0].f00);
                                                        local_1Ce->f16 = 40;
                                                    }
                                                } else {
                                                    local_4i -= 140;
                                                    if (local_4i < 20) {
                                                    } else {
                                                        local_4i -= 20;
                                                        if (local_4i < 120) {
                                                            if (!local_4i) {
                                                                func_005BFF63(40, 64, 572);
                                                            }
                                                            if (local_4i == 90) {
                                                                func_005BFF63(40, 64, 393);
                                                            }
                                                            if (!local_4i) {
                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440245) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_1Ce->f04 = 0;
                                                                local_1Ce->f06 = 0;
                                                                local_1Ce->f08 = 0;
                                                                local_1Ce->f18 = 0x3000;
                                                                local_1Ce->f16 = 0;
                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440245) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_1Ce->f04 = 0x5dc;
                                                                local_1Ce->f06 = 600;
                                                                local_1Ce->f08 = 0x7d0;
                                                                local_1Ce->f18 = 0x2000;
                                                                local_1Ce->f16 = 1;
                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0044012D) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_1Ce->f04 = 0xf8f8;
                                                                local_1Ce->f06 = 0;
                                                                local_1Ce->f08 = 0x1f40;
                                                                local_1Ce->f18 = 0x4000;
                                                                local_1Ce->f16 = 0;
                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0044012D) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_1Ce->f04 = 0x708;
                                                                local_1Ce->f06 = 0xfda8;
                                                                local_1Ce->f08 = 0x2ee0;
                                                                local_1Ce->f18 = 0x4000;
                                                                local_1Ce->f16 = 1;
                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0044000F) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_1Ce->f04 = 0xff38;
                                                                local_1Ce->f06 = 400;
                                                                local_1Ce->f08 = 0x3a98;
                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_004412E5) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_1Ce->f04 = 400;
                                                                local_1Ce->f06 = 800;
                                                                local_1Ce->f08 = 0x4e20;
                                                                local_1Ce->f0C = 0xfffb;
                                                                local_1Ce->f0E = 0xfff6;
                                                                local_1Ce->f10 = 0xfea8;
                                                                local_1Ce->f1A = 60;
                                                                D_009E1010 = 0x3000;
                                                                D_009E1014 = 0x3000;
                                                                D_009E1018 = 0x6000;
                                                                D_009E1028 = 0;
                                                                D_009E102C = 0;
                                                                D_009E1030 = 0;
                                                            }
                                                            if (0) {
                                                                /* left out by the compiler */
                                                            }
                                                            if (local_4i == 90) {
                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043FD77) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_1Ce->f04 = 0;
                                                                local_1Ce->f06 = 0;
                                                                local_1Ce->f08 = 0;
                                                                local_1Ce->f0C = 300;
                                                                local_1Ce->f0E = 0xfed4;
                                                                local_1Ce->f10 = 0xfed4;
                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043CBBD) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_1Ce->f16 = 20;
                                                            }
                                                            if (local_4i == 119) {
                                                                D_009E1830 = 0;
                                                                D_009E0FD0 = 1;
                                                                D_007CD7B0 = func_00688905(18, D_009E1838);
                                                                if (D_007CD7B0) {
                                                                    func_006735AA((int)func_0043FA16, D_007CD7B0->f04);
                                                                }
                                                            }
                                                        } else {
                                                            local_4i -= 120;
                                                            if (local_4i < 22) {
                                                                if (!local_4i) {
                                                                    func_005BFF63(40, 64, 383);
                                                                }
                                                                if (!local_4i) {
                                                                    local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043FAE5) * 32 + (int)&D_00BECDC8[0].f00);
                                                                    local_1Ce->f04 = 0;
                                                                    local_1Ce->f06 = 0;
                                                                    local_1Ce->f08 = 0;
                                                                }
                                                            } else {
                                                                local_4i -= 22;
                                                                if (local_4i < 365) {
                                                                    if (local_4i == 8) {
                                                                        func_005BFF63(40, 64, 386);
                                                                        func_005BFF63(41, 64, 743);
                                                                    }
                                                                    if (!local_4i) {
                                                                        D_009E0F38 = (s16 *)D_009DDA50;
                                                                        D_009E0250 = (s16 *)D_009DDE50;
                                                                        D_009E0E6C = (S_0044246C_18 *)D_009DE250;
                                                                        D_009A01BC = (P_009A01BC *)D_009DF250;
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043F6BD) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f04 = 0;
                                                                        local_1Ce->f06 = 0;
                                                                        local_1Ce->f08 = 0;
                                                                        local_1Ce->f18 = 512;
                                                                    }
                                                                    if (local_4i == 8) {
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043F5CE) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f04 = 0;
                                                                        local_1Ce->f06 = 0;
                                                                        local_1Ce->f08 = 0;
                                                                    }
                                                                    if (local_4i == 10) {
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043F50C) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f04 = 0;
                                                                        local_1Ce->f06 = 0;
                                                                        local_1Ce->f08 = 0;
                                                                    }
                                                                    if (local_4i == 18) {
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043F416) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f04 = 0;
                                                                        local_1Ce->f06 = 0;
                                                                        local_1Ce->f08 = 0;
                                                                    }
                                                                    if (local_4i == 65) {
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440F6E) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f04 = 500;
                                                                        local_1Ce->f06 = 200;
                                                                        local_1Ce->f08 = 0xfa0;
                                                                        local_1Ce->f16 = 3;
                                                                    }
                                                                    if (local_4i == 65) {
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043F21E) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f04 = 0;
                                                                        local_1Ce->f06 = 0;
                                                                        local_1Ce->f08 = 900;
                                                                        local_144i[0] = 0;
                                                                        local_144i[1] = 0;
                                                                        local_140g = 0x7d00;
                                                                        func_0066239E((P_00B3F1F0 *)D_007CDA50, (S_00663133_8 *)(int)local_13Ck);
                                                                        func_006617FF((S_005D2B8F_C *)(int)local_13Ck, (P_009E5084 *)(int)local_144i, (P_00BADF18 *)(int)local_144i);
                                                                        func_0043D071((int *)D_007C9B98, (S_0043D071_C *)(int)local_144i);
                                                                    }
                                                                    if (local_4i == 155) {
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_00440F6E) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f04 = 500;
                                                                        local_1Ce->f06 = 200;
                                                                        local_1Ce->f08 = 0xfa0;
                                                                        local_1Ce->f16 = 4;
                                                                    }
                                                                    if (local_4i == 155) {
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043E9C9) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f04 = 0;
                                                                        local_1Ce->f06 = 0;
                                                                        local_1Ce->f08 = 0x672;
                                                                        local_144i[0] = 0;
                                                                        local_144i[1] = 0;
                                                                        local_140g = 0x8300;
                                                                        func_0066239E((P_00B3F1F0 *)D_007CDA58, (S_00663133_8 *)(int)local_13Ck);
                                                                        func_006617FF((S_005D2B8F_C *)(int)local_13Ck, (P_009E5084 *)(int)local_144i, (P_00BADF18 *)(int)local_144i);
                                                                        func_0043D071((int *)D_007CB4C0, (S_0043D071_C *)(int)local_144i);
                                                                    }
                                                                    if (local_4i == 245) {
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043E8D2) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f04 = 0;
                                                                        local_1Ce->f06 = 0;
                                                                        local_1Ce->f08 = 0xdac;
                                                                    }
                                                                    if (local_4i == 345) {
                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043CC7C) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_1Ce->f16 = 60;
                                                                    }
                                                                } else {
                                                                    local_4i -= 365;
                                                                    if (local_4i < 20) {
                                                                        if (!local_4i) {
                                                                            for (local_14a = 0; local_14a < 10; local_14a++) {
                                                                                D_00BD2828[local_14a].f25 = D_009A0200[local_14a];
                                                                                D_00BD2828[local_14a].f3E = D_00BD2828[local_14a].f3E | 4;
                                                                            }
                                                                            D_009E0EF0 = 0;
                                                                        }
                                                                        if (0) {
                                                                            /* left out by the compiler */
                                                                        }
                                                                        if (0) {
                                                                            /* left out by the compiler */
                                                                        }
                                                                    } else {
                                                                        local_4i -= 20;
                                                                        if (local_4i < 240) {
                                                                            if (0) {
                                                                                /* left out by the compiler */
                                                                            }
                                                                            if (!local_4i) {
                                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043E47C) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                local_1Ce->f04 = 0;
                                                                                local_1Ce->f06 = 0xf060;
                                                                                local_1Ce->f08 = 0xe0c0;
                                                                                local_1Ce->f18 = 0x2000;
                                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043DF98) * 32 + (int)&D_00BECDC8[0].f00);
                                                                            }
                                                                            if (local_4i >= 140) {
                                                                                local_8h = local_4i - 140;
                                                                                if (!local_8h) {
                                                                                    for (local_14a = 0; local_14a < 3; local_14a++) {
                                                                                        D_009E0F98[local_14a] = D_00BD2828[local_14a].f16A;
                                                                                    }
                                                                                }
                                                                                for (local_14a = 0; local_14a < 3; local_14a++) {
                                                                                    if (local_4i + local_14a & 1) {
                                                                                        D_00BD2828[local_14a].f16A = D_009E0F98[local_14a] + local_8h * 500 / 100 + 10;
                                                                                    } else {
                                                                                        D_00BD2828[local_14a].f16A = D_009E0F98[local_14a] + local_8h * 500 / 100 + (-10);
                                                                                    }
                                                                                }
                                                                                if (local_4i == 239) {
                                                                                    for (local_14a = 0; local_14a < 3; local_14a++) {
                                                                                        D_00BD2828[local_14a].f16A = D_009E0F98[local_14a];
                                                                                    }
                                                                                }
                                                                            }
                                                                            if (local_4i == 220) {
                                                                                local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043CC7C) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                local_1Ce->f16 = 50;
                                                                            }
                                                                        } else {
                                                                            local_4i -= 240;
                                                                            if (local_4i < 10) {
                                                                                if (0) {
                                                                                    /* left out by the compiler */
                                                                                }
                                                                                if (local_4i == 9) {
                                                                                    for (local_14a = 0; local_14a < 256; local_14a++) {
                                                                                        D_009E0268[local_14a].f00 = 0;
                                                                                    }
                                                                                }
                                                                            } else {
                                                                                local_4i -= 10;
                                                                                if (local_4i < 70) {
                                                                                    if (!local_4i) {
                                                                                        func_005BFF63(41, 64, 0);
                                                                                        func_005BFF63(32, 64, 742);
                                                                                        func_005BFF63(41, 64, 688);
                                                                                    }
                                                                                    if (!local_4i) {
                                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043DE20) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043DBFD) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043DAA1) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                        local_1Ce = (S_0043AE8B_m1C *)(func_005BEBC0((int)func_0043CD50) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                        D_00BF757A = 0;
                                                                                        D_00BF7579 = D_00BF757A;
                                                                                        D_00BF7578 = D_00BF7579;
                                                                                        func_005BFBD5(0x1000, 1);
                                                                                    }
                                                                                    if (local_4i == 30) {
                                                                                        for (local_14a = 0; local_14a < 10; local_14a++) {
                                                                                            if (D_009E0ECC & 1 << local_14a) {
                                                                                                func_005C00C8(local_14a);
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                    if (0) {
                                                                                        /* left out by the compiler */
                                                                                    }
                                                                                    if (local_4i == 69) {
                                                                                        D_009E0F3C = 1;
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
    local_Cj->f02++;
    if (D_009E0F3C) {
        func_005BFBD5(0, 30);
        D_00BEE214 &= 0xf8;
        D_00BEC99C = 0;
        local_Cj->f00 = 0xffff;
        func_0065F610((int)D_009A01B4, "C:\\FF7\\src\\battle\\myoshiok\\lasboss3.cpp", 0x1324);
        func_0073BF7B(306, 15);
        func_0073BF7B(304, 15);
        func_00429292();
        func_004288F5(D_0099F688);
    }
}

/* @draft 0x0043CBBD ff7 func_0043CBBD */
void func_0043CBBD(void)
{
    u8 local_8a;
    S_0043CBBD_m4 *local_4i;

    local_4i = (S_0043CBBD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *(s16 *)&local_8a = func_00661FF8(D_007CD570 * 51) * 255 >> 12;
    D_00BEC990 = func_005BD3A6(local_8a, local_8a, local_8a);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 >= local_4i->f16 - 20) {
            D_007CD570--;
        }
        local_4i->f02++;
        if (local_4i->f02 == local_4i->f16) {
            D_007CD570 = 20;
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043CC7C ff7 func_0043CC7C */
void func_0043CC7C(void)
{
    u8 local_8a;
    S_0043CC7C_m4 *local_4i;

    local_4i = (S_0043CC7C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *(s16 *)&local_8a = func_00661FF8(D_009E183C * 51) * 255 >> 12;
    D_00BEC990 = func_005BD3A6(local_8a, local_8a, local_8a);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 20) {
            D_009E183C++;
        }
        if (local_4i->f02 >= local_4i->f16 - 20) {
            D_009E183C--;
        }
        local_4i->f02++;
        if (local_4i->f02 == local_4i->f16) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043CD50 ff7 func_0043CD50 */
void func_0043CD50(void)
{
    int local_24k;
    S_00669EEE_m64 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    s16 local_10;
    s16 local_Ci;
    int local_8h;
    S_0043CD50_m4 *local_4i;

    local_4i = (S_0043CD50_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ci = local_4i->f02 - 60;
    if (local_Ci < 0) {
        local_Ci = 128;
    } else {
        local_Ci = func_00661FBD(local_Ci * 102) * 128 >> 12;
    }
    func_006615B1((int *)(int)&local_14b, (int *)(int)&local_18e);
    func_00661436(160, 90);
    func_00663133((S_00663133_8 *)D_007CD578);
    func_006631C7((S_00660E0B_8 *)D_007CD578);
    func_00666D40();
    for (local_10 = 0; local_10 < 256; local_10++) {
        if (D_009E0268[local_10].f00 == 1) {
            local_20i = (S_00669EEE_m64 *)D_009E0EC0;
            local_1Cj = func_00662B3D((P_009E5084 *)(local_10 * 12 + (int)&D_009E0268[0].f04), (S_00662B3D_C *)((int)local_20i + 8), (int *)(int)&local_8h, (int *)(int)&local_24k);
            if (local_1Cj > 0) {
                local_20i->f00 = local_20i->f00 & 0xffffff | 0x2000000;
                local_20i->f07 = 104;
                local_20i->f06 = local_Ci;
                local_20i->f05 = local_Ci;
                local_20i->f04 = local_Ci;
                func_00669EEE(local_20i);
            }
        }
    }
    func_00661436(local_14b, local_18e);
    if (D_00DB2454) {
    } else {
        for (local_10 = 0; local_10 < 8; local_10++) {
            func_0043CF9D();
        }
        for (local_10 = 0; local_10 < 256; local_10++) {
            if (D_009E0268[local_10].f00) {
                D_009E0268[local_10].f08 -= 600;
                D_009E0268[local_10].f02++;
                if (D_009E0268[local_10].f02 == 20) {
                    D_009E0268[local_10].f00 = 0;
                }
            }
        }
        local_4i->f02++;
        if (local_4i->f02 == 70) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043CF9D ff7 func_0043CF9D */
void func_0043CF9D(void)
{
    s16 local_8a;
    s16 local_4i;

    for (local_8a = 0; local_8a < 256; local_8a++) {
        if (!D_009E0268[local_8a].f00) {
            local_4i = rand() % 0x1000;
            D_009E0268[local_8a].f00 = 1;
            D_009E0268[local_8a].f02 = 0;
            D_009E0268[local_8a].f04 = rand() % 0xbb8 - 0x5dc;
            D_009E0268[local_8a].f06 = rand() % 0xbb8 - 0x5dc;
            D_009E0268[local_8a].f08 = 0x2ee0;
            break;
        }
    }
}

/* @draft 0x0043D071 ff7 func_0043D071 */
void func_0043D071(int *arg0, S_0043D071_C *arg1)
{
    S_0043D071_mC *local_Cb;
    s16 *local_8;
    int local_4i;

    D_009E1694 = arg0;
    local_4i = (int)D_009E1694 + 4;
    local_8 = (s16 *)(local_4i + *D_009E1694);
    D_009E1698 = *local_8;
    local_Cb = (S_0043D071_mC *)(func_005BEBC0((int)func_0043D0EE) * 32 + (int)&D_00BECDC8[0].f00);
    local_Cb->f04 = arg1->f00;
    local_Cb->f06 = arg1->f02;
    local_Cb->f08 = arg1->f04;
}

/* @draft 0x0043D0EE ff7 func_0043D0EE */
void func_0043D0EE(void)
{
    s16 local_40j;
    s16 local_3Cn;
    u32 local_38g;
    s16 local_34i;
    s16 local_30f;
    s16 *local_2Cj;
    int unused_28o;
    S_0043D0EE_m24 *local_24e;
    u32 local_20b;
    S_0043D0EE_m1C *local_1Cf;
    S_0043D0EE_m18 *local_18p;
    s16 local_14a;
    int local_10n;
    S_0043D0EE_mC *local_Cj;
    S_0043D0EE_m8 *local_8h;
    S_0043D0EE_m4 *local_4i;

    local_24e = (S_0043D0EE_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!local_24e->f02) {
        for (local_30f = 0; local_30f < D_009E1698; local_30f++) {
            D_009E0250[local_30f] = 0;
            D_009A01BC[local_30f].f04 = 0;
            D_009A01BC[local_30f].f02 = 0;
            D_009A01BC[local_30f].f00 = 0;
            D_009E0E6C[local_30f].f04 = 0;
            D_009E0E6C[local_30f].f02 = 0;
            D_009E0E6C[local_30f].f00 = 0;
        }
        local_24e->f02++;
    } else {
        local_8h = (S_0043D0EE_m8 *)func_00660AC0(0);
        local_Cj = (S_0043D0EE_mC *)((int)local_8h + 8);
        local_18p = (S_0043D0EE_m18 *)((int)local_Cj + 8);
        local_4i = (S_0043D0EE_m4 *)((int)local_18p + 8);
        local_1Cf = (S_0043D0EE_m1C *)((int)local_4i + 8);
        local_10n = (int)D_009E1694 + 4;
        local_2Cj = (s16 *)(local_10n + *D_009E1694);
        local_2Cj += 2;
        local_40j = (local_24e->f02 - 1) * 64;
        local_3Cn = local_40j + 64;
        if (local_3Cn > D_009E1698) {
            local_3Cn = D_009E1698;
        }
        for (local_30f = local_40j; local_30f < local_3Cn; local_30f++) {
            local_38g = -1;
            for (local_34i = 0; local_34i < D_009E1698; local_34i++) {
                if (!D_009E0250[local_34i]) {
                    local_8h = (S_0043D0EE_m8 *)(local_10n + local_2Cj[local_34i * 8]);
                    local_4i->f00 = (local_8h->f00 + local_Cj->f00 + local_18p->f00) / 3;
                    local_4i->f02 = (local_8h->f02 + local_Cj->f02 + local_18p->f02) / 3;
                    local_4i->f04 = (local_8h->f04 + local_Cj->f04 + local_18p->f04) / 3;
                    local_1Cf->f00 = local_4i->f00 - local_24e->f04;
                    local_1Cf->f04 = local_4i->f02 - local_24e->f06;
                    local_1Cf->f08 = local_4i->f04 - local_24e->f08;
                    local_20b = local_1Cf->f00 * local_1Cf->f00 + local_1Cf->f04 * local_1Cf->f04 + local_1Cf->f08 * local_1Cf->f08;
                    if (local_20b < local_38g) {
                        local_38g = local_20b;
                        local_14a = local_34i;
                    }
                }
            }
            D_009E0F38[local_30f] = local_14a;
            D_009E0250[local_14a] = 1;
        }
        local_24e->f02++;
        if (local_30f == D_009E1698) {
            for (local_30f = 0; local_30f < D_009E1698; local_30f++) {
                D_009E0250[local_30f] = 0;
            }
            local_24e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043D44F ff7 func_0043D44F */
void func_0043D44F(void)
{
    int local_28i[4];
    int local_18d[2];
    int local_10c[2];
    s16 local_8f;
    S_0043D44F_m4 *local_4i;

    local_4i = (S_0043D44F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0066239E((P_00B3F1F0 *)D_009E1840, (S_00663133_8 *)(int)local_28i);
    func_00662E50((S_005D2B8F_C *)(int)local_28i, (P_00A97BB4 *)D_007CD5C0);
    *(int *)((char *)local_18d + 2) = local_4i->f04;
    *(int *)((char *)local_18d + 6) = local_4i->f06;
    *(int *)((char *)local_10c + 2) = local_4i->f08;
    func_00663133((S_00663133_8 *)(int)local_28i);
    func_006631C7((S_00660E0B_8 *)(int)local_28i);
    D_007CD5A8 = func_00688985(D_007CD5B8[local_4i->f16], D_009E1838);
    D_007CD5AC = func_00688945(D_007CD5B8[local_4i->f16], D_009E1838);
    local_8f = func_00661FF8(0x800 / local_4i->f14 * local_4i->f02) * 128 >> 12;
    if (local_8f > 128) {
        local_8f = 128;
    }
    D_007CD5B2 = local_8f;
    D_007CD5B1 = D_007CD5B2;
    D_007CD5B0 = D_007CD5B1;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD5A8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == local_4i->f14) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043D5C4 ff7 func_0043D5C4 */
void func_0043D5C4(void)
{
    S_0043D5C4_m8 *local_8a;
    S_0043D5C4_m4 *local_4i;

    local_4i = (S_0043D5C4_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 5)) {
            local_8a = (S_0043D5C4_m8 *)(func_005BEBC0((int)func_0043D6AE) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = 200;
            local_8a->f06 = local_4i->f16 * 140 + (local_4i->f16 - 3 ? 0 : 140) + (-300);
            local_8a->f08 = 0xfa0;
            local_8a->f16 = local_4i->f16;
            local_4i->f16++;
            if (local_4i->f16 == 4) {
                local_4i->f00 = 0xffff;
            }
        }
        local_4i->f02++;
    }
}

/* @draft 0x0043D6AE ff7 func_0043D6AE */
void func_0043D6AE(void)
{
    int local_28i[4];
    int local_18d[2];
    int local_10c[2];
    s16 local_8f;
    S_0043D6AE_m4 *local_4i;

    local_4i = (S_0043D6AE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0066239E((P_00B3F1F0 *)D_009E1848, (S_00663133_8 *)(int)local_28i);
    func_00662E50((S_005D2B8F_C *)(int)local_28i, (P_00A97BB4 *)D_007CD5E0);
    *(int *)((char *)local_18d + 2) = local_4i->f04;
    *(int *)((char *)local_18d + 6) = local_4i->f06;
    *(int *)((char *)local_10c + 2) = local_4i->f08;
    func_00663133((S_00663133_8 *)(int)local_28i);
    func_006631C7((S_00660E0B_8 *)(int)local_28i);
    D_007CD5D0 = func_00688985(52, D_009E1838);
    D_007CD5D4 = func_00688945(52, D_009E1838);
    D_007CD5DC = local_4i->f16;
    local_8f = func_00661FF8(local_4i->f02 * 68) * 128 >> 12;
    if (local_8f > 128) {
        local_8f = 128;
    }
    D_007CD5DA = local_8f;
    D_007CD5D9 = D_007CD5DA;
    D_007CD5D8 = D_007CD5D9;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD5D0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043D802 ff7 func_0043D802 */
void func_0043D802(void)
{
    S_0043D802_m8 *local_8a;
    S_0043D802_m4 *local_4i;

    local_4i = (S_0043D802_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!(local_4i->f02 % 10)) {
            local_8a = (S_0043D802_m8 *)(func_005BEBC0((int)func_0043D8F4) * 32 + (int)&D_00BECDC8[0].f00);
            local_8a->f04 = 0xf448;
            local_8a->f06 = local_4i->f16 * 100 - 800;
            local_8a->f08 = 0xfa0;
            local_8a->f0C = 350;
            local_8a->f02 = local_4i->f16 * 10;
            local_8a->f16 = local_4i->f16;
            local_8a->f1A = 0;
            local_4i->f16++;
            if (local_4i->f16 == 4) {
                local_4i->f00 = 0xffff;
            }
        }
        local_4i->f02++;
    }
}

/* @draft 0x0043D8F4 ff7 func_0043D8F4 */
void func_0043D8F4(void)
{
    int local_28i[4];
    int local_18d[2];
    int local_10c[2];
    s16 local_8f;
    S_0043D8F4_m4 *local_4i;

    local_4i = (S_0043D8F4_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0066239E((P_00B3F1F0 *)D_009E1850, (S_00663133_8 *)(int)local_28i);
    func_00662E50((S_005D2B8F_C *)(int)local_28i, (P_00A97BB4 *)D_007CD600);
    *(int *)((char *)local_18d + 2) = local_4i->f04;
    *(int *)((char *)local_18d + 6) = local_4i->f06;
    *(int *)((char *)local_10c + 2) = local_4i->f08;
    func_00663133((S_00663133_8 *)(int)local_28i);
    func_006631C7((S_00660E0B_8 *)(int)local_28i);
    func_00666D40();
    D_007CD5F0 = func_00688985(50, D_009E1838);
    D_007CD5F4 = func_00688945(50, D_009E1838);
    D_007CD5FC = local_4i->f16;
    local_8f = func_00661FBD(local_4i->f02 * 20) * 256 >> 12;
    if (local_8f > 128) {
        local_8f = 128;
    }
    D_007CD5FA = local_8f;
    D_007CD5F9 = D_007CD5FA;
    D_007CD5F8 = D_007CD5F9;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD5F0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        if (local_4i->f1A++ < 8) {
            local_4i->f04 += local_4i->f0C;
            local_4i->f0C -= local_4i->f0C / 8;
        }
        local_4i->f02++;
        if (local_4i->f02 == 50) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043DAA1 ff7 func_0043DAA1 */
void func_0043DAA1(void)
{
    int local_30[4];
    int local_20f[2];
    int local_18d[2];
    int local_10c;
    int local_Ch;
    s16 local_8g;
    S_0043DAA1_m4 *local_4i;

    local_4i = (S_0043DAA1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = local_4i->f02 - 60;
    if (local_8g < 0) {
        local_8g = 128;
    } else {
        local_8g = func_00661FBD(local_8g * 102) * 128 >> 12;
    }
    func_006615B1((int *)(int)&local_Ch, (int *)(int)&local_10c);
    func_00661436(160, 90);
    D_009E185C = local_4i->f02 * 4;
    func_0066239E((P_00B3F1F0 *)D_009E1858, (S_00663133_8 *)(int)local_30);
    func_00662E50((S_005D2B8F_C *)(int)local_30, (P_00A97BB4 *)D_007CD620);
    *(int *)((char *)local_20f + 2) = 0;
    *(int *)((char *)local_20f + 6) = 0;
    *(int *)((char *)local_18d + 2) = 0xfa0;
    func_00663133((S_00663133_8 *)(int)local_30);
    func_006631C7((S_00660E0B_8 *)(int)local_30);
    D_007CD610 = func_00688905(36, D_009E1838);
    D_007CD61A = local_8g;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD610, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00661436(local_Ch, local_10c);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 70) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043DBFD ff7 func_0043DBFD */
void func_0043DBFD(void)
{
    s16 local_38j[2];
    s16 local_34i;
    int local_30g[4];
    int local_20e[2];
    int local_18b[2];
    int local_10;
    int local_Ci;
    s16 local_8h;
    S_0043DBFD_m4 *local_4i;

    local_4i = (S_0043DBFD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = local_4i->f02 - 60;
    if (local_8h < 0) {
        local_8h = 128;
    } else {
        local_8h = func_00661FBD(local_8h * 102) * 128 >> 12;
    }
    func_006615B1((int *)(int)&local_Ci, (int *)(int)&local_10);
    func_00661436(160, 90);
    local_38j[0] = 0;
    local_38j[1] = 0;
    local_34i = local_4i->f02 * 8;
    func_0066239E((P_00B3F1F0 *)(int)local_38j, (S_00663133_8 *)(int)local_30g);
    func_00662E50((S_005D2B8F_C *)(int)local_30g, (P_00A97BB4 *)D_007CD640);
    *(int *)((char *)local_20e + 2) = 0;
    *(int *)((char *)local_20e + 6) = 0;
    *(int *)((char *)local_18b + 2) = 0x1770;
    func_00663133((S_00663133_8 *)(int)local_30g);
    func_006631C7((S_00660E0B_8 *)(int)local_30g);
    D_007CD630 = func_00688985(35, D_009E1838);
    D_007CD634 = func_00688945(35, D_009E1838);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD630, D_00BD27D8 + 0x4070, 1, D_00BEC990);
    local_38j[0] = 0;
    local_38j[1] = 0;
    local_34i = -local_4i->f02 * 8;
    func_0066239E((P_00B3F1F0 *)(int)local_38j, (S_00663133_8 *)(int)local_30g);
    func_00662E50((S_005D2B8F_C *)(int)local_30g, (P_00A97BB4 *)D_007CD640);
    *(int *)((char *)local_20e + 2) = 0;
    *(int *)((char *)local_20e + 6) = 0;
    *(int *)((char *)local_18b + 2) = 0x1770;
    func_00663133((S_00663133_8 *)(int)local_30g);
    func_006631C7((S_00660E0B_8 *)(int)local_30g);
    D_007CD63A = local_8h;
    D_007CD639 = D_007CD63A;
    D_007CD638 = D_007CD639;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD630, D_00BD27D8 + 0x4070, 1, D_00BEC990);
    func_00661436(local_Ci, local_10);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 70) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043DE20 ff7 func_0043DE20 */
void func_0043DE20(void)
{
    int unused_34d;
    int local_30i[4];
    int local_20g[2];
    int local_18e[2];
    int local_10c;
    int local_Ch;
    s16 local_8g;
    S_0043DE20_m4 *local_4i;

    local_4i = (S_0043DE20_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = local_4i->f02 - 60;
    if (local_8g < 0) {
        local_8g = 128;
    } else {
        local_8g = func_00661FBD(local_8g * 102) * 128 >> 12;
    }
    func_006615B1((int *)(int)&local_Ch, (int *)(int)&local_10c);
    func_00661436(160, 90);
    func_0066239E((P_00B3F1F0 *)D_009E1860, (S_00663133_8 *)(int)local_30i);
    func_00662E50((S_005D2B8F_C *)(int)local_30i, (P_00A97BB4 *)D_007CD660);
    *(int *)((char *)local_20g + 2) = 0;
    *(int *)((char *)local_20g + 6) = 0;
    *(int *)((char *)local_18e + 2) = 0x1770;
    func_00663133((S_00663133_8 *)(int)local_30i);
    func_006631C7((S_00660E0B_8 *)(int)local_30i);
    D_007CD650 = func_00688985(34, D_009E1838);
    D_007CD654 = func_00688945(34, D_009E1838);
    D_007CD65A = local_8g;
    D_007CD659 = D_007CD65A;
    D_007CD658 = D_007CD659;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD650, D_00BD27D8 + 0x4070, 1, D_00BEC990);
    func_00661436(local_Ch, local_10c);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 70) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043DF98 ff7 func_0043DF98 */
void func_0043DF98(void)
{
    int local_14i;
    int local_10d;
    S_0043DF98_mC *local_Cf;
    s16 local_8f;
    S_0043DF98_m4 *local_4i;

    local_4i = (S_0043DF98_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    if (local_4i->f02 < 140) {
        if (!(local_4i->f02 % 2)) {
            local_Cf = (S_0043DF98_mC *)(func_005BEBC0((int)func_0043E225) * 32 + (int)&D_00BECDC8[0].f00);
            local_8f = rand() % 0xfa0;
            local_Cf->f04 = rand() % 0x1770 - 0xbb8;
            local_Cf->f06 = 0;
            local_Cf->f08 = local_8f - 1000;
            local_Cf->f0C = 0;
            local_Cf->f0E = -500 - rand() % 0x5dc;
            local_Cf->f10 = 0;
            if (0) {
                local_10d = 0x4000;
            } else {
                local_10d = rand() % 0x3800 + 0x800;
            }
            local_Cf->f18 = *(u16 *)&local_10d;
            local_Cf->f1A = 0;
            local_Cf->f16 = rand() % 3;
            local_Cf->f14 = 20;
        }
    } else {
        D_007B93A0 = 0xf00;
        if (!(local_4i->f02 % 2)) {
            local_Cf = (S_0043DF98_mC *)(func_005BEBC0((int)func_0043E225) * 32 + (int)&D_00BECDC8[0].f00);
            local_Cf->f04 = rand() % 0x2710 - 0x1388;
            if (0) {
                local_14i = 0;
            } else {
                local_14i = rand() % 500 - 500;
            }
            local_Cf->f06 = local_14i;
            local_Cf->f08 = rand() % 0x7d0 - 0x7d0;
            local_Cf->f0C = 0;
            local_Cf->f0E = -50 - rand() % 200;
            local_Cf->f10 = 780 - rand() % 400;
            local_Cf->f18 = rand() % 0x2c00 + 0x400;
            local_Cf->f1A = 0;
            local_Cf->f16 = rand() % 3;
            local_Cf->f14 = 20;
        }
    }
    local_4i->f02++;
    if (local_4i->f02 == 220) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0043E225 ff7 func_0043E225 */
void func_0043E225(void)
{
    s16 local_40k[2];
    s16 local_3Ck;
    int local_38e[4];
    int local_28g[2];
    int local_20e[2];
    s16 local_18b;
    S_0043E225_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_14p = (S_0043E225_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_40k[0] = local_14p->f02 * -256;
    local_40k[1] = local_14p->f02 * 100;
    local_3Ck = local_14p->f02 * 20;
    func_00662598((P_009E5084 *)(int)local_40k, (S_005D2B8F_C *)(int)local_38e);
    local_8h = local_14p->f18;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_38e, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_28g + 2) = local_14p->f04;
    *(int *)((char *)local_28g + 6) = local_14p->f06;
    *(int *)((char *)local_20e + 2) = local_14p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_38e, (S_00660E0B_8 *)(int)local_38e);
    func_00663133((S_00663133_8 *)(int)local_38e);
    func_006631C7((S_00660E0B_8 *)(int)local_38e);
    D_007CD670 = func_00688905(D_007CD680[local_14p->f16], D_009E1838);
    if (local_14p->f02 < local_14p->f14 - 8) {
        D_007CD674 = 0;
        D_007CD67A = 128;
    } else {
        local_18b = local_14p->f14 - local_14p->f02;
        D_007CD674 = 8;
        D_007CD67A = func_00661FF8(local_18b * 128) * 128 >> 12;
    }
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD670, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_14p->f0C = local_14p->f0C * D_007B93A0 >> 12;
        local_14p->f0E = local_14p->f0E * D_007B93A0 >> 12;
        local_14p->f10 = local_14p->f10 * D_007B93A0 >> 12;
        local_14p->f0E += local_14p->f1A;
        local_14p->f04 += local_14p->f0C;
        local_14p->f06 += local_14p->f0E;
        local_14p->f08 += local_14p->f10;
        local_14p->f02++;
        if (local_14p->f02 == local_14p->f14) {
            local_14p->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043E47C ff7 func_0043E47C */
void func_0043E47C(void)
{
    s16 local_70i[2];
    s16 local_6C;
    int unused_68;
    s16 local_64h[2];
    s16 local_60e;
    int local_5Ci[4];
    int local_4Cf[2];
    int local_44d[2];
    S_0043E47C_m3C *local_3Ce;
    s16 local_38b;
    S_0043E47C_m34 *local_34p;
    int unused_30k[8];
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34p = (S_0043E47C_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_70i[0] = local_34p->f02 * 32;
    local_70i[1] = local_34p->f02 * 16;
    local_6C = 0;
    func_00662598((P_009E5084 *)(int)local_70i, (S_005D2B8F_C *)(int)local_5Ci);
    local_8h = local_34p->f18;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_5Ci, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_4Cf + 2) = local_34p->f04;
    *(int *)((char *)local_4Cf + 6) = local_34p->f06;
    *(int *)((char *)local_44d + 2) = local_34p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Ci, (S_00660E0B_8 *)(int)local_5Ci);
    func_00663133((S_00663133_8 *)(int)local_5Ci);
    func_006631C7((S_00660E0B_8 *)(int)local_5Ci);
    D_007CD690 = func_00688905(38, D_009E1838);
    D_007CD694 = 0;
    D_007CD69A = 128;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD690, D_00BD27D8 + 0x406c, 0, D_00BEC990);
    local_70i[0] = local_34p->f02 * 32;
    local_70i[1] = local_34p->f02 * -32;
    local_6C = 0;
    func_00662598((P_009E5084 *)(int)local_70i, (S_005D2B8F_C *)(int)local_5Ci);
    local_8h = local_34p->f18;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_5Ci, (P_00A97BB4 *)(int)&local_10n);
    *(int *)((char *)local_4Cf + 2) = local_34p->f04;
    *(int *)((char *)local_4Cf + 6) = local_34p->f06;
    *(int *)((char *)local_44d + 2) = local_34p->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Ci, (S_00660E0B_8 *)(int)local_5Ci);
    func_00663133((S_00663133_8 *)(int)local_5Ci);
    func_006631C7((S_00660E0B_8 *)(int)local_5Ci);
    D_007CD690 = func_00688905(38, D_009E1838);
    D_007CD694 = 8;
    D_007CD69A = 128;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD690, D_00BD27D8 + 80, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        for (local_38b = 0; local_38b < 3; local_38b++) {
            local_3Ce = (S_0043E47C_m3C *)(func_005BEBC0((int)func_0043E7CE) * 32 + (int)&D_00BECDC8[0].f00);
            local_70i[0] = 0;
            local_70i[1] = rand() % 0x800 - 0x400;
            local_6C = 0;
            func_0066239E((P_00B3F1F0 *)(int)local_70i, (S_00663133_8 *)(int)local_5Ci);
            local_64h[0] = 0;
            local_64h[1] = 0;
            local_60e = local_34p->f18 / 2 + 500;
            func_006617FF((S_005D2B8F_C *)(int)local_5Ci, (P_009E5084 *)(int)local_64h, (P_00BADF18 *)(int)local_64h);
            local_3Ce->f04 = local_34p->f04 + local_64h[0];
            local_3Ce->f06 = 0;
            local_3Ce->f08 = local_34p->f08 + local_60e;
            local_64h[0] = 0;
            local_64h[1] = 0;
            local_60e = 200;
            func_006617FF((S_005D2B8F_C *)(int)local_5Ci, (P_009E5084 *)(int)local_64h, (P_00BADF18 *)((int)local_3Ce + 12));
        }
        local_34p->f18 += 64;
        local_34p->f02++;
        if (local_34p->f02 == 240) {
            local_34p->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043E7CE ff7 func_0043E7CE */
void func_0043E7CE(void)
{
    S_0043E7CE_m4 *local_4i;

    local_4i = (S_0043E7CE_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x1000, 0);
    D_007CD598 = func_00688985(37, D_009E1838);
    D_007CD59C = func_00688945(37, D_009E1838);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD598, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f0E += -50;
        local_4i->f02++;
        if (local_4i->f02 == 20) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043E8D2 ff7 func_0043E8D2 */
void func_0043E8D2(void)
{
    int unused_48c;
    int local_44f[4];
    int local_34e[2];
    int local_2Cc[2];
    S_0043E8D2_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_0043E8D2_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_007CD6C0, (S_005D2B8F_C *)(int)local_44f);
    func_00662E50((S_005D2B8F_C *)(int)local_44f, (P_00A97BB4 *)D_007CD6B0);
    *(int *)((char *)local_34e + 2) = local_24o->f04;
    *(int *)((char *)local_34e + 6) = local_24o->f06;
    *(int *)((char *)local_2Cc + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44f, (S_00660E0B_8 *)(int)local_44f);
    func_00663133((S_00663133_8 *)(int)local_44f);
    func_006631C7((S_00660E0B_8 *)(int)local_44f);
    D_007CD6A0 = func_00688905(30, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD6A0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_24o->f02++;
        if (local_24o->f02 == 119) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043E9C9 ff7 func_0043E9C9 */
void func_0043E9C9(void)
{
    int unused_50d;
    int local_4Ck[4];
    int local_3C[2];
    int local_34e[2];
    s16 local_2Cf;
    s16 local_28a;
    S_0043E9C9_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_0043E9C9_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CD6D8 = (int)D_007CB4C0;
    D_007CD6C8 = func_00688905(29, D_009E1838);
    func_00662598((P_009E5084 *)D_007CD6F8, (S_005D2B8F_C *)(int)local_4Ck);
    func_00662E50((S_005D2B8F_C *)(int)local_4Ck, (P_00A97BB4 *)D_007CD6E8);
    *(int *)((char *)local_3C + 2) = local_24o->f04;
    *(int *)((char *)local_3C + 6) = local_24o->f06;
    *(int *)((char *)local_34e + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_4Ck, (S_00660E0B_8 *)(int)local_4Ck);
    if (local_24o->f02 <= 30) {
        func_00663133((S_00663133_8 *)(int)local_4Ck);
        func_006631C7((S_00660E0B_8 *)(int)local_4Ck);
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD6C8, D_00BD27D8 + 112, 12, D_00BEC990);
    } else {
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(43, D_009E1838));
        D_00BEC990 = func_0043EBC1((S_0043EBC1_8 *)&D_007CD6D8, D_00BD27D8 + 112, 12, (int)D_00BEC990, D_009E0E6C, D_009E0250, (S_005D2B8F_C *)(int)local_4Ck);
    }
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 == 30) {
            func_0043EFC0((int *)D_007CB4C0, 2);
        }
        if (local_24o->f02 >= 30 && local_24o->f02 < 46) {
            local_28a = local_24o->f02 - 30;
            for (local_2Cf = 0; local_2Cf < 20; local_2Cf++) {
                D_009E0250[D_009E0F38[(local_28a * 20 + local_2Cf)]] = 1;
            }
        }
        if (local_24o->f02 >= 30) {
            func_0043F08F();
        }
        local_24o->f02++;
        if (local_24o->f02 == 90) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043EBC1 ff7 func_0043EBC1 */
S_0044246C_m50 *func_0043EBC1(S_0043EBC1_8 *arg0, int arg1, int arg2, int arg3, S_0044246C_18 *arg4, s16 *arg5, S_005D2B8F_C *arg6)
{
    int local_60i[2];
    S_00663133_8 *local_58j;
    int unused_54c;
    S_0044246C_m50 *local_50h;
    S_00663133_8 *local_4Ck;
    int local_48e;
    P_00A9D7E0 *local_44f;
    S_0043EBC1_m40 *local_40;
    int unused_3Cc[2];
    int local_34e;
    int local_30b[2];
    s16 local_28c;
    int unused_24m;
    int local_20p;
    S_0043EBC1_m1C *local_1Cd;
    int local_18n;
    s16 local_14n;
    S_0043EBC1_m10 *local_10o;
    int unused_Co;
    S_0043EBC1_m8 *local_8i;
    int local_4i;

    local_44f = (P_00A9D7E0 *)func_00660AC0(0);
    local_4Ck = (S_00663133_8 *)((int)local_44f + 40);
    local_58j = (S_00663133_8 *)((int)local_4Ck + 30);
    local_4i = (int)local_58j + 30;
    local_18n = (int)arg0->f00 + 4;
    local_40 = (S_0043EBC1_m40 *)(local_18n + *arg0->f00);
    local_50h = (S_0044246C_m50 *)func_00666D07();
    local_20p = local_40->f00;
    *(int *)&local_40 += 2;
    local_14n = local_40->f00 & 0x19f | arg0->f0C;
    *(int *)&local_40 += 2;
    for (local_48e = 0; local_48e < local_20p; local_48e++) {
        local_8i = (S_0043EBC1_m8 *)(local_18n + local_40->f00);
        local_10o = (S_0043EBC1_m10 *)(local_18n + local_40->f02);
        local_1Cd = (S_0043EBC1_m1C *)(local_18n + local_40->f04);
        local_44f->f00 = arg5[local_48e] * 256;
        local_44f->f02 = arg5[local_48e] * 128;
        local_44f->f04 = 0;
        func_0066239E((P_00B3F1F0 *)local_44f, local_4Ck);
        local_44f->f20 = (local_8i->f00 + local_10o->f00 + local_1Cd->f00) / 3;
        local_44f->f22 = (local_8i->f02 + local_10o->f02 + local_1Cd->f02) / 3;
        local_44f->f24 = (local_8i->f04 + local_10o->f04 + local_1Cd->f04) / 3;
        local_44f->f00 = local_8i->f00 - local_44f->f20;
        local_44f->f02 = local_8i->f02 - local_44f->f22;
        local_44f->f04 = local_8i->f04 - local_44f->f24;
        local_44f->f08 = local_10o->f00 - local_44f->f20;
        local_44f->f0A = local_10o->f02 - local_44f->f22;
        local_44f->f0C = local_10o->f04 - local_44f->f24;
        local_44f->f10 = local_1Cd->f00 - local_44f->f20;
        local_44f->f12 = local_1Cd->f02 - local_44f->f22;
        local_44f->f14 = local_1Cd->f04 - local_44f->f24;
        local_4Ck->f12 = local_44f->f20 + arg4->f00;
        local_4Ck->f16 = local_44f->f22 + arg4->f02;
        local_4Ck->f1A = local_44f->f24 + arg4->f04;
        func_00661945(arg6, (char *)local_4Ck, (S_00660E0B_8 *)local_58j);
        func_00663133(local_58j);
        func_006631C7((S_00660E0B_8 *)local_58j);
        func_00666D40();
        func_0066749B(local_44f, (P_00A488B4 *)((int)local_44f + 8), (P_00A488B4 *)((int)local_44f + 16));
        func_006674CD();
        func_0066750E((int *)(int)&local_34e);
        if (!(local_34e & 0x60000)) {
            func_00667540((int *)(int)local_30b);
            if (local_30b[0] > 0 || arg5[local_48e] > 0) {
                local_50h->f00 = 0x7000000;
                func_0066752E((int *)(int)local_60i);
                local_50h->f0C = local_40->f08;
                local_50h->f14 = local_40->f0C;
                local_50h->f1C = local_40->f0E;
                local_50h->f16 = local_14n;
                if (arg0->f04 & 0x80) {
                    local_28c = local_40->f06 & 0xff;
                    local_50h->f04 = local_28c << 16 | 0x24000000 | local_28c * 256 | local_28c;
                } else {
                    local_28c = arg0->f0A;
                    local_50h->f04 = local_28c << 16 | 0x24000000 | local_28c * 256 | local_28c;
                }
                func_00669EEE((S_00669EEE_m64 *)local_50h);
            }
        }
        arg4++;
        local_40++;
    }
    return local_50h;
}

/* @draft 0x0043EFC0 ff7 func_0043EFC0 */
void func_0043EFC0(int *arg0, s16 arg1)
{
    int unused_18d;
    s16 local_14g;
    s16 *local_10e;
    s16 local_Cg;
    int local_8g;
    S_0043EFC0_m4 *local_4i;

    D_009E1694 = arg0;
    local_8g = (int)D_009E1694 + 4;
    local_10e = (s16 *)(local_8g + *D_009E1694);
    local_Cg = *local_10e;
    local_10e += 2;
    for (local_14g = 0; local_14g < local_Cg; local_14g++) {
        local_4i = (S_0043EFC0_m4 *)(local_8g + local_10e[local_14g * 8]);
        D_009A01BC[local_14g].f00 = local_4i->f00 / arg1;
        D_009A01BC[local_14g].f02 = local_4i->f02 / arg1;
        D_009A01BC[local_14g].f04 = local_4i->f04 / arg1;
    }
}

/* @draft 0x0043F08F ff7 func_0043F08F */
void func_0043F08F(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < D_009E1698; local_4i++) {
        if (D_009E0250[local_4i] > 0) {
            D_009E0E6C[local_4i].f00 += D_009A01BC[local_4i].f00;
            D_009E0E6C[local_4i].f02 += D_009A01BC[local_4i].f02;
            D_009E0E6C[local_4i].f04 += D_009A01BC[local_4i].f04;
            D_009A01BC[local_4i].f00 -= D_009A01BC[local_4i].f00 / 10;
            D_009A01BC[local_4i].f02 -= D_009A01BC[local_4i].f02 / 10;
            D_009A01BC[local_4i].f04 -= D_009A01BC[local_4i].f04 / 10;
            D_009E0250[local_4i]++;
        }
    }
}

/* @draft 0x0043F21E ff7 func_0043F21E */
void func_0043F21E(void)
{
    int unused_50d;
    int local_4Ck[4];
    int local_3C[2];
    int local_34e[2];
    s16 local_2Cf;
    s16 local_28a;
    S_0043F21E_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_0043F21E_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CD710 = (int)D_007C9B98;
    D_007CD700 = func_00688905(28, D_009E1838);
    func_00662598((P_009E5084 *)D_007CD730, (S_005D2B8F_C *)(int)local_4Ck);
    func_00662E50((S_005D2B8F_C *)(int)local_4Ck, (P_00A97BB4 *)D_007CD720);
    *(int *)((char *)local_3C + 2) = local_24o->f04;
    *(int *)((char *)local_3C + 6) = local_24o->f06;
    *(int *)((char *)local_34e + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_4Ck, (S_00660E0B_8 *)(int)local_4Ck);
    if (local_24o->f02 <= 30) {
        func_00663133((S_00663133_8 *)(int)local_4Ck);
        func_006631C7((S_00660E0B_8 *)(int)local_4Ck);
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD700, D_00BD27D8 + 112, 12, D_00BEC990);
    } else {
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(41, D_009E1838));
        D_00BEC990 = func_0043EBC1((S_0043EBC1_8 *)&D_007CD710, D_00BD27D8 + 112, 12, (int)D_00BEC990, D_009E0E6C, D_009E0250, (S_005D2B8F_C *)(int)local_4Ck);
    }
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 == 30) {
            func_0043EFC0((int *)D_007C9B98, 2);
        }
        if (local_24o->f02 >= 30 && local_24o->f02 < 46) {
            local_28a = local_24o->f02 - 30;
            for (local_2Cf = 0; local_2Cf < 20; local_2Cf++) {
                D_009E0250[D_009E0F38[(local_28a * 20 + local_2Cf)]] = 1;
            }
        }
        if (local_24o->f02 >= 30) {
            func_0043F08F();
        }
        local_24o->f02++;
        if (local_24o->f02 == 90) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043F416 ff7 func_0043F416 */
void func_0043F416(void)
{
    S_0043F416_m4 *local_4i;

    local_4i = (S_0043F416_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4i->f02 == 1) {
        D_00BEC990 = func_005BD3A6(255, 255, 255);
    } else {
        func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x7f00, 0);
        D_007CD738 = func_00688905(D_007CD748[local_4i->f02], D_009E1838);
        D_007CD742 = local_4i->f02 - 4 ? 0 : 0x1000;
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD738, D_00BD27D8 + 0x4084, 3, D_00BEC990);
    }
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 6) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043F50C ff7 func_0043F50C */
void func_0043F50C(void)
{
    S_0043F50C_m4 *local_4i;

    local_4i = (S_0043F50C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), func_00661FF8(local_4i->f02 * 128) * 0x3000 >> 12, -1000);
    D_007CD76A = 0;
    D_007CD760 = func_00688905(27, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD760, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 8) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043F5CE ff7 func_0043F5CE */
void func_0043F5CE(void)
{
    S_0043F5CE_m14 *local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int unused_4m;

    local_14i = (S_0043F5CE_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10d = func_00661FF8(local_14i->f02 * 128) << 12 >> 12;
    local_Cf = func_00661FBD(local_14i->f02 * 128) * 32 >> 12;
    local_8f = 0;
    func_005D30EB((P_009E5084 *)((int)local_14i + 4), (P_009E5084 *)D_009E1868, (P_00A97BB4 *)(int)&local_10d, -1000);
    D_007CD77A = 0;
    D_007CD770 = func_00688905(11, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD770, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_14i->f02++;
        if (local_14i->f02 == 8) {
            local_14i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043F6BD ff7 func_0043F6BD */
void func_0043F6BD(void)
{
    s16 local_60j[2];
    s16 local_5Cj;
    int unused_58b;
    int local_54f[4];
    int local_44c[2];
    int local_3Ch[2];
    S_0043F6BD_m34 *local_34c;
    int unused_30l[8];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34c = (S_0043F6BD_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_60j[0] = local_34c->f02 * 32;
    local_60j[1] = local_34c->f02 * 16;
    local_5Cj = 0;
    func_00662598((P_009E5084 *)(int)local_60j, (S_005D2B8F_C *)(int)local_54f);
    local_8h = local_34c->f18;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_54f, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_44c + 2) = local_34c->f04;
    *(int *)((char *)local_44c + 6) = local_34c->f06;
    *(int *)((char *)local_3Ch + 2) = local_34c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54f, (S_00660E0B_8 *)(int)local_54f);
    func_00663133((S_00663133_8 *)(int)local_54f);
    func_006631C7((S_00660E0B_8 *)(int)local_54f);
    D_007CD780 = func_00688905(38, D_009E1838);
    D_007CD784 = 0;
    D_007CD78A = 128;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD780, D_00BD27D8 + 240, 12, D_00BEC990);
    local_60j[0] = local_34c->f02 * 32;
    local_60j[1] = local_34c->f02 * -32;
    local_5Cj = 0;
    func_00662598((P_009E5084 *)(int)local_60j, (S_005D2B8F_C *)(int)local_54f);
    local_8h = local_34c->f18;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_54f, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_44c + 2) = local_34c->f04;
    *(int *)((char *)local_44c + 6) = local_34c->f06;
    *(int *)((char *)local_3Ch + 2) = local_34c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_54f, (S_00660E0B_8 *)(int)local_54f);
    func_00663133((S_00663133_8 *)(int)local_54f);
    func_006631C7((S_00660E0B_8 *)(int)local_54f);
    D_007CD780 = func_00688905(38, D_009E1838);
    D_007CD784 = 8;
    D_007CD78A = 128;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD780, D_00BD27D8 + 80, 12, D_00BEC990);
    local_60j[0] = 0;
    local_60j[1] = 0;
    local_5Cj = local_34c->f02 * 16;
    func_005D301C((P_009E5084 *)((int)local_34c + 4), (P_009E5084 *)(int)local_60j, local_34c->f18 * 0xf80 >> 12, 0);
    D_007CD780 = func_00688905(21, D_009E1838);
    D_007CD78A = 64;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD780, D_00BD27D8 + 112, 12, D_00BEC990);
    local_60j[0] = 0;
    local_60j[1] = 0;
    local_5Cj = local_34c->f02 * -16;
    func_005D301C((P_009E5084 *)((int)local_34c + 4), (P_009E5084 *)(int)local_60j, local_34c->f18 * 0xf80 >> 12, 0);
    D_007CD780 = func_00688905(22, D_009E1838);
    D_007CD78A = 64;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD780, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        if (local_34c->f02 >= 24) {
            local_34c->f18 += 18;
        }
        local_34c->f02++;
        if (local_34c->f02 == 364) {
            local_34c->f00 = 0xffff;
        }
    }
}

/* @draft 0x0043FA16 ff7 func_0043FA16 */
void func_0043FA16(int arg0, int arg1, S_0043FA16_10 *arg2)
{
    int unused_10c;
    S_0043FA16_mC *local_Cd;
    S_0043FA16_m8 *local_8e;
    int local_4i;

    local_Cd = (S_0043FA16_mC *)(D_007CD790[D_009E1830] + arg0 * 8);
    local_8e = (S_0043FA16_m8 *)(D_007CD794[D_009E1830] + arg0 * 8);
    local_4i = D_009E0FD0;
    arg2->f00 = (float)(local_Cd->f00 + (local_8e->f00 - local_Cd->f00) * local_4i / 3);
    arg2->f04 = (float)(local_Cd->f02 + (local_8e->f02 - local_Cd->f02) * local_4i / 3);
    arg2->f08 = (float)(local_Cd->f04 + (local_8e->f04 - local_Cd->f04) * local_4i / 3);
}

/* @draft 0x0043FAE5 ff7 func_0043FAE5 */
void func_0043FAE5(void)
{
    int unused_64d[2];
    int local_5Cj[4];
    int local_4Ch[2];
    int local_44f[2];
    int unused_3Cb[3];
    S_0043FAE5_m30 *local_30b;
    int unused_2Co[7];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_30b = (S_0043FAE5_m30 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662598((P_009E5084 *)D_007CD7D0, (S_005D2B8F_C *)(int)local_5Cj);
    local_8h = 0x4000;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662598((P_009E5084 *)D_007CD7D0, (S_005D2B8F_C *)(int)local_5Cj);
    func_00662E50((S_005D2B8F_C *)(int)local_5Cj, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_4Ch + 2) = local_30b->f04;
    *(int *)((char *)local_4Ch + 6) = local_30b->f06;
    *(int *)((char *)local_44f + 2) = local_30b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Cj, (S_00660E0B_8 *)(int)local_5Cj);
    func_00663133((S_00663133_8 *)(int)local_5Cj);
    func_006631C7((S_00660E0B_8 *)(int)local_5Cj);
    D_007CD7B4 = 0;
    D_007CD7B0 = func_00688905(18, D_009E1838);
    D_007CD7BA = (func_00661FF8(local_30b->f02 * 46) * 128 >> 12) + 127;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD7B0, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00662598((P_009E5084 *)D_007CD7D8, (S_005D2B8F_C *)(int)local_5Cj);
    local_8h = 0x3c00;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_5Cj, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_4Ch + 2) = local_30b->f04;
    *(int *)((char *)local_4Ch + 6) = local_30b->f06;
    *(int *)((char *)local_44f + 2) = local_30b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Cj, (S_00660E0B_8 *)(int)local_5Cj);
    func_00663133((S_00663133_8 *)(int)local_5Cj);
    func_006631C7((S_00660E0B_8 *)(int)local_5Cj);
    func_00662E1F(0, 0, 0);
    D_007CD7C4 = 136;
    D_007CD7C0 = func_00688905(19, D_009E1838);
    D_007CD7CA = 0;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD7C0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_30b->f02++;
        if (local_30b->f02 == 20) {
            local_30b->f00 = 0xffff;
        } else if (local_30b->f02 == 21) {
        } else {
            D_007CD7B0 = func_00688905(18, D_009E1838);
            D_009E1830 = local_30b->f02 / 3;
            D_009E0FD0 = local_30b->f02 % 3;
            if (D_007CD7B0) {
                func_006735AA((int)func_0043FA16, D_007CD7B0->f04);
            }
        }
    }
}

/* @draft 0x0043FD77 ff7 func_0043FD77 */
void func_0043FD77(void)
{
    int local_34k;
    s16 local_30i[2];
    s16 local_2Cj;
    int local_28e[4];
    int local_18c[2];
    int local_10a[2];
    s16 local_8g;
    S_0043FD77_m4 *local_4i;

    local_4i = (S_0043FD77_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_00662A63((P_009E5084 *)D_009E1878, (S_00662A63_C *)(int)local_30i, (int *)(int)&local_34k);
    for (local_8g = 1; local_8g < 7; local_8g++) {
        func_0066239E((P_00B3F1F0 *)D_009E1880, (S_00663133_8 *)(int)local_28e);
        func_00662E50((S_005D2B8F_C *)(int)local_28e, (P_00A97BB4 *)D_007CD810);
        *(int *)((char *)local_18c + 2) = local_30i[0] + local_4i->f04 * local_8g / 6;
        *(int *)((char *)local_18c + 6) = local_30i[1] + local_4i->f06 * local_8g / 6;
        *(int *)((char *)local_10a + 2) = local_2Cj + local_4i->f08 * local_8g / 6;
        func_00663133((S_00663133_8 *)(int)local_28e);
        func_006631C7((S_00660E0B_8 *)(int)local_28e);
        D_007CD7E0 = func_00688985(17, D_009E1838);
        D_007CD7E4 = func_00688945(17, D_009E1838);
        D_007CD7EC = D_007CD7F0[local_8g] - 1 | 0x8000;
        D_007CD7EE = (D_007CD7F0[local_8g] - 1) * 64;
        D_007CD7EA = func_00661FBD(local_4i->f02 * 34) * 128 >> 12;
        D_007CD7E9 = D_007CD7EA;
        D_007CD7E8 = D_007CD7E9;
        D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD7E0, D_00BD27D8 + 0x4084, 3, D_00BEC990);
    }
    if (D_00DB2454) {
    } else {
        local_4i->f0C -= local_4i->f0C / 6;
        local_4i->f0E -= local_4i->f0E / 6;
        local_4i->f10 -= local_4i->f10 / 6;
        local_4i->f04 += local_4i->f0C;
        local_4i->f06 += local_4i->f0E;
        local_4i->f08 += local_4i->f10;
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0044000F ff7 func_0044000F */
void func_0044000F(void)
{
    int unused_48c;
    int local_44f[4];
    int local_34e[2];
    int local_2Cc[2];
    S_0044000F_m24 *local_24o;
    int unused_20g[8];

    local_24o = (S_0044000F_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662792((S_00662792_8 *)D_007CD840, (S_00660E0B_8 *)(int)local_44f);
    func_00662E50((S_005D2B8F_C *)(int)local_44f, (P_00A97BB4 *)D_007CD830);
    *(int *)((char *)local_34e + 2) = local_24o->f04;
    *(int *)((char *)local_34e + 6) = local_24o->f06;
    *(int *)((char *)local_2Cc + 2) = local_24o->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_44f, (S_00660E0B_8 *)(int)local_44f);
    func_00663133((S_00663133_8 *)(int)local_44f);
    func_006631C7((S_00660E0B_8 *)(int)local_44f);
    D_007CD820 = func_00688905(12, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD820, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        if (local_24o->f02 == 90) {
            local_24o->f04 = 0xff38;
            local_24o->f06 = 900;
            local_24o->f08 = 0x3e80;
        }
        local_24o->f02++;
        if (local_24o->f02 == 118) {
            local_24o->f00 = 0xffff;
        }
    }
}

/* @draft 0x0044012D ff7 func_0044012D */
void func_0044012D(void)
{
    int local_38j[4];
    int local_28i[2];
    int local_20g[2];
    int unused_18o;
    S_0044012D_m14 *local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_14b = (S_0044012D_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = local_14b->f18;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662598((P_009E5084 *)D_007CD858, (S_005D2B8F_C *)(int)local_38j);
    func_00662E50((S_005D2B8F_C *)(int)local_38j, (P_00A97BB4 *)(int)&local_10);
    *(int *)((char *)local_28i + 2) = local_14b->f04;
    *(int *)((char *)local_28i + 6) = local_14b->f06;
    *(int *)((char *)local_20g + 2) = local_14b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_38j, (S_00660E0B_8 *)(int)local_38j);
    func_00663133((S_00663133_8 *)(int)local_38j);
    func_006631C7((S_00660E0B_8 *)(int)local_38j);
    D_007CD848 = func_00688905(D_007CD860[local_14b->f16], D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD848, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_14b->f02++;
        if (local_14b->f02 == 118) {
            local_14b->f00 = 0xffff;
        }
    }
}

/* @draft 0x00440245 ff7 func_00440245 */
void func_00440245(void)
{
    S_00663133_8 *local_8a;
    S_00440245_m4 *local_4i;

    local_4i = (S_00440245_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, 0);
    if (!local_4i->f16) {
        local_8a->f1A = 0x4e20;
        func_006631C7((S_00660E0B_8 *)local_8a);
    }
    D_007CD868 = func_00688985(D_007CD878[local_4i->f16], D_009E1838);
    D_007CD86C = func_00688945(D_007CD878[local_4i->f16], D_009E1838);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD868, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 118) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0044033B ff7 func_0044033B */
void func_0044033B(void)
{
    int local_58j;
    int local_54h[4];
    int local_44f[4];
    S_0044033B_m34 *local_34e;
    int unused_30n[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0044033B_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_34e + 4), (P_00A21A58 *)(int)(char *)((char *)local_44f + 2), (int *)(int)&local_58j);
    func_00662598((P_009E5084 *)D_009E1888, (S_005D2B8F_C *)(int)local_54h);
    local_8h = func_00661FF8(local_34e->f02 * 51) * local_34e->f18 >> 12;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_54h, (P_00A97BB4 *)(int)&local_10);
    func_00663133((S_00663133_8 *)(int)local_54h);
    func_006631C7((S_00660E0B_8 *)(int)local_54h);
    D_007CD880 = func_00688905(11, D_009E1838);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD880, D_00BD27D8 + 0x4084, 3, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 20) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x0044046E ff7 func_0044046E */
void func_0044046E(void)
{
    int local_58j;
    int local_54h[4];
    int local_44f[4];
    S_0044046E_m34 *local_34e;
    int unused_30n[8];
    int local_10;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_0044046E_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_34e + 4), (P_00A21A58 *)(int)(char *)((char *)local_44f + 2), (int *)(int)&local_58j);
    func_00662598((P_009E5084 *)D_009E1890, (S_005D2B8F_C *)(int)local_54h);
    local_8h = func_00661FF8(local_34e->f02 * 34) * local_34e->f18 >> 12;
    local_Ci = local_8h;
    local_10 = local_Ci;
    func_00662E50((S_005D2B8F_C *)(int)local_54h, (P_00A97BB4 *)(int)&local_10);
    func_00663133((S_00663133_8 *)(int)local_54h);
    func_006631C7((S_00660E0B_8 *)(int)local_54h);
    D_007CD89A = func_00661FF8(local_34e->f02 * 34) << 12 >> 12;
    D_007CD890 = func_00688905(11, D_009E1838);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD890, D_00BD27D8 + 0x4084, 3, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_34e->f02++;
        if (local_34e->f02 == 30) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004405C1 ff7 func_004405C1 */
void func_004405C1(void)
{
    int local_48h;
    int local_44c[4];
    int local_34c[4];
    S_004405C1_m24 *local_24n;
    int unused_20g[8];

    local_24n = (S_004405C1_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00663133((S_00663133_8 *)D_00BEE1E0);
    func_006631C7((S_00660E0B_8 *)D_00BEE1E0);
    func_0066298C((P_009E5084 *)((int)local_24n + 4), (P_00A21A58 *)(int)(char *)((char *)local_34c + 2), (int *)(int)&local_48h);
    func_00662792((S_00662792_8 *)((int)local_24n + 12), (S_00660E0B_8 *)(int)local_44c);
    D_007CD8B0 = func_00661FF8(local_24n->f02 * 45) * local_24n->f18 >> 12;
    func_00662E50((S_005D2B8F_C *)(int)local_44c, (P_00A97BB4 *)&D_007CD8B0);
    func_00663133((S_00663133_8 *)(int)local_44c);
    func_006631C7((S_00660E0B_8 *)(int)local_44c);
    D_007CD8AA = func_00661FF8(local_24n->f02 * 22) << 12 >> 12;
    D_007CD8A0 = func_00688905(10, D_009E1838);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD8A0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_24n->f02++;
        if (local_24n->f02 == 45) {
            local_24n->f00 = 0xffff;
        }
    }
}

/* @draft 0x0044070A ff7 func_0044070A */
void func_0044070A(int arg0, int arg1, S_0044070A_10 *arg2)
{
    int unused_10c;
    S_0044070A_mC *local_Cd;
    S_0044070A_m8 *local_8e;
    int local_4i;

    local_Cd = (S_0044070A_mC *)(D_009E100C + arg0 * 8);
    local_8e = (S_0044070A_m8 *)(D_009E0EAC + arg0 * 8);
    local_4i = D_009E0F64;
    arg2->f00 = (float)(local_Cd->f00 + ((local_8e->f00 - local_Cd->f00) * local_4i >> 8));
    arg2->f04 = (float)(local_Cd->f02 + ((local_8e->f02 - local_Cd->f02) * local_4i >> 8));
    arg2->f08 = (float)(local_Cd->f04 + ((local_8e->f04 - local_Cd->f04) * local_4i >> 8));
}

/* @draft 0x004407BA ff7 func_004407BA */
void func_004407BA(void)
{
    int local_5Cm[4];
    int local_4Cj[2];
    int local_44e[2];
    int unused_3Cd[2];
    s16 local_34e;
    S_004407BA_m30 *local_30b;
    int unused_2Co[7];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_30b = (S_004407BA_m30 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_34e = local_30b->f02 < 70 ? local_30b->f02 : 70;
    local_10a = (local_34e << 14) / 70;
    local_Cj = (local_34e << 14) / 70;
    local_8h = (local_34e << 14) / 70;
    local_34e = local_30b->f02 - 70;
    if (local_34e > 0) {
        local_10a += local_34e * 128;
        local_Cj += local_34e * 128;
        local_8h += local_34e * 128;
    }
    func_00662792((S_00662792_8 *)D_007CD8D0, (S_00660E0B_8 *)(int)local_5Cm);
    func_00662E50((S_005D2B8F_C *)(int)local_5Cm, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_4Cj + 2) = local_30b->f04;
    *(int *)((char *)local_4Cj + 6) = local_30b->f06;
    *(int *)((char *)local_44e + 2) = local_30b->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_5Cm, (S_00660E0B_8 *)(int)local_5Cm);
    func_00663133((S_00663133_8 *)(int)local_5Cm);
    func_006631C7((S_00660E0B_8 *)(int)local_5Cm);
    if (local_30b->f02 >= 85) {
        D_007CD8CA = (local_30b->f02 - 85) * 127 / 54 + 128;
    }
    D_007CD8C0 = func_00688905(9, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD8C0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        if (local_30b->f02 >= 70) {
            local_34e = (256 - D_009E0F64) / 2;
            if (local_34e > 0) {
                D_009E0F64 += local_34e;
                if (D_007CD8C0) {
                    func_006735AA((int)func_0044070A, D_007CD8C0->f04);
                }
            }
        }
        local_30b->f02++;
        if (local_30b->f02 == 139) {
            local_30b->f00 = 0xffff;
        }
    }
}

/* @draft 0x004409DC ff7 func_004409DC */
void func_004409DC(void)
{
    int local_20g[4];
    int local_10[2];
    int local_8i[2];

    D_009E0F1C = (P_009E0F1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_009E0F1C->f02) {
        D_009A01E4 = (P_009A01E4 *)D_009E0F68;
    }
    func_00662598((P_009E5084 *)((int)D_009A01E4 + 12), (S_005D2B8F_C *)(int)local_20g);
    func_00662E50((S_005D2B8F_C *)(int)local_20g, (P_00A97BB4 *)D_007CD8E8);
    *(int *)((char *)local_10 + 2) = D_009E0F1C->f04;
    *(int *)((char *)local_10 + 6) = D_009E0F1C->f06;
    *(int *)((char *)local_8i + 2) = D_009E0F1C->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_20g, (S_00660E0B_8 *)(int)local_20g);
    func_00663133((S_00663133_8 *)(int)local_20g);
    func_006631C7((S_00660E0B_8 *)(int)local_20g);
    D_007CD8F8 = func_00688905(D_007CD908[D_009E0F1C->f16], D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD8F8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        D_009E0F1C->f02++;
        if (D_009E0F1C->f02 == D_009E0F1C->f1A) {
            D_009A01E4 = (P_009A01E4 *)(func_005BEBC0((int)func_00440B92) * 32 + (int)&D_00BECDC8[0].f00);
            D_009A01E4->f04 = D_009E0F1C->f04;
            D_009A01E4->f06 = D_009E0F1C->f06;
            D_009A01E4->f08 = D_009E0F1C->f08;
            D_009A01E4->f18 = 0;
            D_009A01E4->f1A = 0;
            D_009E0F1C->f00 = 0xffff;
        }
    }
}

/* @draft 0x00440B92 ff7 func_00440B92 */
void func_00440B92(void)
{
    S_00440B92_m4 *local_4i;

    local_4i = (S_00440B92_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f18, -500);
    D_007CD8D8 = func_00688905(8, D_009E1838);
    D_007CD8E2 = 0;
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD8D8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f18 += (0x1000 - local_4i->f18) / 4;
        if (!D_009E0260->f00) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00440C65 ff7 func_00440C65 */
void func_00440C65(void)
{
    int local_28i[4];
    int local_18d[2];
    int local_10c[2];
    int unused_8m;
    S_00440C65_m4 *local_4i;

    local_4i = (S_00440C65_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662792((S_00662792_8 *)D_007CD938, (S_00660E0B_8 *)(int)local_28i);
    func_00662E50((S_005D2B8F_C *)(int)local_28i, (P_00A97BB4 *)D_007CD918);
    *(int *)((char *)local_18d + 2) = local_4i->f04;
    *(int *)((char *)local_18d + 6) = local_4i->f06;
    *(int *)((char *)local_10c + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_28i, (S_00660E0B_8 *)(int)local_28i);
    func_00663133((S_00663133_8 *)(int)local_28i);
    func_006631C7((S_00660E0B_8 *)(int)local_28i);
    D_007CD928 = func_00688905(4, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD928, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 95) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00440D5C ff7 func_00440D5C */
void func_00440D5C(void)
{
    int local_28i[4];
    int local_18d[2];
    int local_10c[2];
    int unused_8m;
    S_00440D5C_m4 *local_4i;

    local_4i = (S_00440D5C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662792((S_00662792_8 *)D_007CD960, (S_00660E0B_8 *)(int)local_28i);
    func_00662E50((S_005D2B8F_C *)(int)local_28i, (P_00A97BB4 *)D_007CD940);
    *(int *)((char *)local_18d + 2) = local_4i->f04;
    *(int *)((char *)local_18d + 6) = local_4i->f06;
    *(int *)((char *)local_10c + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_28i, (S_00660E0B_8 *)(int)local_28i);
    func_00663133((S_00663133_8 *)(int)local_28i);
    func_006631C7((S_00660E0B_8 *)(int)local_28i);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)D_007CD950, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 95) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00440E3D ff7 func_00440E3D */
void func_00440E3D(void)
{
    int local_30i[4];
    int local_20d[2];
    int local_18c[2];
    int unused_10j[3];
    S_00440E3D_m4 *local_4i;

    local_4i = (S_00440E3D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00662792((S_00662792_8 *)D_007CD988, (S_00660E0B_8 *)(int)local_30i);
    func_00662E50((S_005D2B8F_C *)(int)local_30i, (P_00A97BB4 *)D_007CD968);
    *(int *)((char *)local_20d + 2) = local_4i->f04;
    *(int *)((char *)local_20d + 6) = local_4i->f06;
    *(int *)((char *)local_18c + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_30i, (S_00660E0B_8 *)(int)local_30i);
    func_00663133((S_00663133_8 *)(int)local_30i);
    func_006631C7((S_00660E0B_8 *)(int)local_30i);
    D_007CD978 = func_00688905(3, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD978, D_00BD27D8 + 112, 12, D_00BEC990);
    D_007CD978 = func_00688905(2, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD978, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 48) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00440F6E ff7 func_00440F6E */
void func_00440F6E(void)
{
    s16 local_28i;
    int local_24d[4];
    int local_14c[2];
    int local_Ci[2];
    S_00440F6E_m4 *local_4i;

    local_4i = (S_00440F6E_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CD990 = func_00688985(46, D_009E1838);
    D_007CD994 = func_00688945(46, D_009E1838);
    func_0066239E((P_00B3F1F0 *)D_009E18A0, (S_00663133_8 *)(int)local_24d);
    func_00662E50((S_005D2B8F_C *)(int)local_24d, (P_00A97BB4 *)D_007CD9A0);
    *(int *)((char *)local_14c + 2) = local_4i->f04;
    *(int *)((char *)local_14c + 6) = local_4i->f06;
    *(int *)((char *)local_Ci + 2) = local_4i->f08;
    func_00663133((S_00663133_8 *)(int)local_24d);
    func_006631C7((S_00660E0B_8 *)(int)local_24d);
    local_28i = func_00661FF8(local_4i->f02 * 68) * 512 >> 12;
    if (local_28i > 128) {
        local_28i = 128;
    }
    func_006669F7(0.999f, 1.0f);
    D_007CD99A = local_28i;
    D_007CD999 = D_007CD99A;
    D_007CD998 = D_007CD999;
    D_007CD99C = local_4i->f16;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CD990, D_00BD27D8 + 0x4084, 3, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f02++;
        if (local_4i->f02 == 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004410D6 ff7 func_004410D6 */
void func_004410D6(void)
{
    int local_30[4];
    int local_20f[2];
    int local_18d[2];
    int unused_10m;
    s16 local_Ch;
    s16 local_8g;
    S_004410D6_m4 *local_4i;

    local_4i = (S_004410D6_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CD9C0 = 0;
    D_007CD9D0 = 0;
    func_00662598((P_009E5084 *)D_009E18A8, (S_005D2B8F_C *)(int)local_30);
    func_00662E50((S_005D2B8F_C *)(int)local_30, (P_00A97BB4 *)D_007CD9B0);
    *(int *)((char *)local_20f + 2) = local_4i->f04;
    *(int *)((char *)local_20f + 6) = local_4i->f06;
    *(int *)((char *)local_18d + 2) = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_30, (S_00660E0B_8 *)(int)local_30);
    if (local_4i->f02 <= 50) {
        D_007CD9C0 = func_00688905(1, D_009E1838);
        func_00663133((S_00663133_8 *)(int)local_30);
        func_006631C7((S_00660E0B_8 *)(int)local_30);
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD9C0, D_00BD27D8 + 112, 12, D_00BEC990);
    } else {
        D_007CD9D0 = (int)D_007B93F0;
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(39, D_009E1838));
        D_00BEC990 = func_0043EBC1((S_0043EBC1_8 *)&D_007CD9D0, D_00BD27D8 + 112, 12, (int)D_00BEC990, D_009E0E6C, D_009E0250, (S_005D2B8F_C *)(int)local_30);
    }
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 == 50) {
            func_0043EFC0((int *)D_007B93F0, 2);
        }
        if (local_4i->f02 >= 50 && local_4i->f02 < 51) {
            local_8g = local_4i->f02 - 50;
            for (local_Ch = 0; local_Ch < 512; local_Ch++) {
                D_009E0250[D_009E0F38[(local_8g * 512 + local_Ch)]] = 1;
            }
        }
        if (local_4i->f02 >= 50) {
            func_0043F08F();
        }
        local_4i->f02++;
        if (local_4i->f02 == 83) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004412E5 ff7 func_004412E5 */
void func_004412E5(void)
{
    int local_58j[4];
    int local_48h[2];
    int local_40f[2];
    int unused_38;
    S_004412E5_m34 *local_34e;
    int local_30c[8];
    int local_10a;
    int local_Ci;
    int local_8h;
    int unused_4m;

    local_34e = (S_004412E5_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2B8F((P_00A76A1C *)((int)local_34e + 12), (S_005D2B8F_C *)(int)local_30c);
    D_007CD9F4 = local_34e->f02 * 32;
    func_00662598((P_009E5084 *)D_007CD9F0, (S_005D2B8F_C *)(int)local_58j);
    func_00661AF5((S_005D2B8F_C *)(int)local_30c, (S_005D2B8F_C *)(int)local_58j, (S_00663133_8 *)(int)local_58j);
    local_10a = D_009E1010 + (D_009E1028 - D_009E1010) * local_34e->f02 / local_34e->f1A;
    local_Ci = D_009E1014 + (D_009E102C - D_009E1014) * local_34e->f02 / local_34e->f1A;
    local_8h = D_009E1018 + (D_009E1030 - D_009E1018) * local_34e->f02 / local_34e->f1A;
    func_00662E50((S_005D2B8F_C *)(int)local_58j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_48h + 2) = local_34e->f04;
    *(int *)((char *)local_48h + 6) = local_34e->f06;
    *(int *)((char *)local_40f + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58j, (S_00660E0B_8 *)(int)local_58j);
    func_00663133((S_00663133_8 *)(int)local_58j);
    func_006631C7((S_00660E0B_8 *)(int)local_58j);
    D_007CD9E0 = func_00688905(48, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD9E0, D_00BD27D8 + 112, 12, D_00BEC990);
    D_007CD9F4 = -local_34e->f02 * 32;
    func_00662598((P_009E5084 *)D_007CD9F0, (S_005D2B8F_C *)(int)local_58j);
    func_00661AF5((S_005D2B8F_C *)(int)local_30c, (S_005D2B8F_C *)(int)local_58j, (S_00663133_8 *)(int)local_58j);
    local_10a -= local_10a / 3;
    local_Ci -= local_Ci / 3;
    local_8h -= local_8h / 3;
    func_00662E50((S_005D2B8F_C *)(int)local_58j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_48h + 2) = local_34e->f04;
    *(int *)((char *)local_48h + 6) = local_34e->f06;
    *(int *)((char *)local_40f + 2) = local_34e->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_58j, (S_00660E0B_8 *)(int)local_58j);
    func_00663133((S_00663133_8 *)(int)local_58j);
    func_006631C7((S_00660E0B_8 *)(int)local_58j);
    D_007CD9E0 = func_00688905(48, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD9E0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_34e->f04 += local_34e->f0C;
        local_34e->f06 += local_34e->f0E;
        local_34e->f08 += local_34e->f10;
        local_34e->f02++;
        if (local_34e->f02 == local_34e->f1A) {
            local_34e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004415DB ff7 func_004415DB */
void func_004415DB(void)
{
    int local_68j[4];
    int local_58[2];
    int local_50h[2];
    int unused_48p;
    s16 local_44c;
    int unused_40n[3];
    S_004415DB_m34 *local_34c;
    int local_30p[8];
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_34c = (S_004415DB_m34 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_44c = local_34c->f02 < 90 ? local_34c->f02 : 90;
    local_10a = local_44c * 0x6000 / 90;
    local_Cj = local_44c * 0x6000 / 90;
    local_8h = local_44c * 0x6000 / 90;
    func_00662598((P_009E5084 *)((int)local_34c + 12), (S_005D2B8F_C *)(int)local_68j);
    func_00662598((P_009E5084 *)&D_009A01D0, (S_005D2B8F_C *)(int)local_30p);
    func_00661BF4((S_005D2B8F_C *)(int)local_30p, (S_00660E0B_8 *)(int)local_68j);
    func_00662E50((S_005D2B8F_C *)(int)local_68j, (P_00A97BB4 *)(int)&local_10a);
    *(int *)((char *)local_58 + 2) = local_34c->f04;
    *(int *)((char *)local_58 + 6) = local_34c->f06;
    *(int *)((char *)local_50h + 2) = local_34c->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_68j, (S_00660E0B_8 *)(int)local_30p);
    func_00663133((S_00663133_8 *)(int)local_30p);
    func_006631C7((S_00660E0B_8 *)(int)local_30p);
    D_007CD9F8 = func_00688905(47, D_009E1838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CD9F8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_34c->f0C = local_34c->f0C;
        local_34c->f0E += 0xfff8;
        local_34c->f10 = local_34c->f10;
        D_009A01D0 += -3;
        D_009A01D2 = D_009A01D2;
        D_009A01D4 += 2;
        local_34c->f02++;
        if (local_34c->f02 == 135) {
            local_34c->f00 = 0xffff;
        }
    }
}

/* @draft 0x004417BD ff7 func_004417BD */
void func_004417BD(void)
{
    s16 local_28i;
    int local_24d[4];
    int local_14c[2];
    int local_Ci[2];
    S_004417BD_m4 *local_4i;

    local_4i = (S_004417BD_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_0066239E((P_00B3F1F0 *)D_009E18B0, (S_00663133_8 *)(int)local_24d);
    func_00662E50((S_005D2B8F_C *)(int)local_24d, (P_00A97BB4 *)D_007CDA18);
    *(int *)((char *)local_14c + 2) = local_4i->f04;
    *(int *)((char *)local_14c + 6) = local_4i->f06;
    *(int *)((char *)local_Ci + 2) = local_4i->f08;
    func_00663133((S_00663133_8 *)(int)local_24d);
    func_006631C7((S_00660E0B_8 *)(int)local_24d);
    local_28i = func_00661FF8(local_4i->f02 * 34) * 128 >> 12;
    if (local_28i > 128) {
        local_28i = 128;
    }
    D_007CDA08 = func_00688985(49, D_009E1838);
    D_007CDA0C = func_00688945(49, D_009E1838);
    D_007CDA12 = local_28i;
    D_007CDA11 = D_007CDA12;
    D_007CDA10 = D_007CDA11;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007CDA08, D_00BD27D8 + 0x4070, 1, D_00BEC990);
    if (D_00DB2454) {
    } else {
        local_4i->f06 -= 20;
        local_4i->f02++;
        if (local_4i->f02 == 60) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00441917 ff7 func_00441917 */
void func_00441917(void)
{
    int local_B0b;
    int local_ACf[4];
    int local_9Cl[2];
    int local_94f[2];
    int unused_8Cp;
    int local_88g;
    s16 local_84d;
    S_00441CD3_m80 *local_80f;
    int unused_7Cn[2];
    float local_74;
    float local_70d;
    int unused_6Ca[3];
    int local_60a;
    int local_5Cd;
    int unused_58l[3];
    int local_4Cb;
    int local_48o;
    int unused_44j[2];
    int local_3Ca;
    int local_38m;
    int local_34o[2];
    S_00441917_m2C *local_2Co;
    int unused_28g[8];
    s16 local_8i;
    int unused_4m;

    local_2Co = (S_00441917_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8i = 59;
    local_84d = 0x7f88;
    func_0066239E((P_00B3F1F0 *)D_009E18B8, (S_00663133_8 *)(int)local_ACf);
    func_00661AF5((S_005D2B8F_C *)D_00BEE1E0, (S_005D2B8F_C *)(int)local_ACf, (S_00663133_8 *)(int)local_ACf);
    *(int *)((char *)local_94f + 2) = 0;
    *(int *)((char *)local_9Cl + 6) = *(int *)((char *)local_94f + 2);
    *(int *)((char *)local_9Cl + 2) = *(int *)((char *)local_9Cl + 6);
    func_00663133((S_00663133_8 *)(int)local_ACf);
    func_006631C7((S_00660E0B_8 *)(int)local_ACf);
    func_00666D40();
    local_80f = func_00666D07();
    local_88g = func_00662D3E((P_009E5084 *)((int)local_2Co + 4), (S_004A9F41_10 *)((int)local_80f + 8), (P_00A21A58 *)(int)local_34o, (int *)(int)&local_B0b);
    local_74 = func_00660AE7();
    local_60a = *(int *)&local_74;
    local_4Cb = local_60a;
    local_3Ca = local_4Cb;
    local_70d = func_00660AF4();
    local_5Cd = *(int *)&local_70d;
    local_48o = local_5Cd;
    local_38m = local_48o;
    if (local_88g > 0 && !(local_B0b & 0x60000)) {
        local_80f->f04 = 0x2e808080;
        local_80f->f00 = 0x9000000;
        local_80f->f0E = local_84d + local_2Co->f16 * 64;
        local_80f->f16 = local_8i;
        local_80f->f1C = 0;
        local_80f->f0C = 0;
        local_80f->f24 = D_007CDA2C[local_2Co->f16];
        local_80f->f14 = local_80f->f24;
        local_80f->f15 = D_007CDA28[local_2Co->f16];
        local_80f->f0D = local_80f->f15;
        local_80f->f25 = D_007CDA28[local_2Co->f16] + D_007CDA2C[local_2Co->f16];
        local_80f->f1D = local_80f->f25;
        local_80f->f18 = local_80f->f08;
        local_80f->f20 = local_80f->f08 + D_007CDA2C[local_2Co->f16];
        local_80f->f10 = local_80f->f20;
        local_80f->f12 = local_80f->f0A;
        local_80f->f22 = local_80f->f0A + D_007CDA2C[local_2Co->f16];
        local_80f->f1A = local_80f->f22;
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(0, D_009E1838));
        func_00666A17(local_3Ca, local_38m, local_60a, local_5Cd, local_4Cb, local_48o, *(int *)&local_74, *(int *)&local_70d);
        func_00669EEE((S_00669EEE_m64 *)local_80f);
    }
    if (D_00DB2454) {
    } else {
        local_2Co->f02++;
        if (!D_009E0EF0) {
            local_2Co->f00 = 0xffff;
        }
    }
}

/* @draft 0x00441BEE ff7 func_00441BEE */
void func_00441BEE(void)
{
    s16 local_38g[2];
    s16 local_34f;
    s16 local_30d[2];
    s16 local_2Cf;
    int local_28a[8];
    s16 local_8g;
    int unused_4m;

    for (local_8g = 0; local_8g < 200; local_8g++) {
        local_30d[0] = 0;
        local_30d[1] = 0;
        local_2Cf = rand() % 0x4e20 + 0x2710;
        local_38g[0] = rand() % 0x1000;
        local_38g[1] = rand() % 0x1000;
        local_34f = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_38g, (S_00663133_8 *)(int)local_28a);
        func_006617FF((S_005D2B8F_C *)(int)local_28a, (P_009E5084 *)(int)local_30d, (P_00BADF18 *)((int)D_009E1040 + local_8g * 8));
        D_009E16A0[local_8g] = rand() % 5 + rand() % 3 * 16;
    }
}

/* @draft 0x00441CD3 ff7 func_00441CD3 */
void func_00441CD3(void)
{
    s16 local_C0b[2];
    s16 local_BCf;
    int local_B8c[3];
    int local_ACc[4];
    int local_9Ci[2];
    int local_94g[2];
    int unused_8Cp;
    int local_88d;
    s16 local_84d;
    S_00441CD3_m80 *local_80f;
    int unused_7Cn[2];
    float local_74;
    float local_70c;
    s16 local_6Cg;
    int unused_68m[2];
    int local_60a;
    int local_5Ce;
    s16 local_58b;
    int unused_54[2];
    int local_4Cb;
    int local_48p;
    int unused_44j[2];
    int local_3Ca;
    int local_38m;
    int local_34o;
    s16 local_30o;
    S_00441CD3_m2C *local_2Co;
    int unused_28g[8];
    s16 local_8i;
    int unused_4m;

    local_2Co = (S_00441CD3_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8i = 59;
    local_84d = 0x7848;
    for (local_58b = 0; local_58b < 4; local_58b++) {
        local_C0b[0] = 0;
        local_C0b[1] = local_58b * 0x400;
        local_BCf = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_C0b, (S_00663133_8 *)(int)local_ACc);
        func_00661AF5((S_005D2B8F_C *)D_00BEE1E0, (S_005D2B8F_C *)(int)local_ACc, (S_00663133_8 *)(int)local_ACc);
        *(int *)((char *)local_94g + 2) = 0;
        *(int *)((char *)local_9Ci + 6) = *(int *)((char *)local_94g + 2);
        *(int *)((char *)local_9Ci + 2) = *(int *)((char *)local_9Ci + 6);
        func_00663133((S_00663133_8 *)(int)local_ACc);
        func_006631C7((S_00660E0B_8 *)(int)local_ACc);
        func_00666D40();
        for (local_6Cg = 0; local_6Cg < 200; local_6Cg++) {
            local_80f = func_00666D07();
            local_88d = func_00662D3E((P_009E5084 *)((int)D_009E1040 + local_6Cg * 8), (S_004A9F41_10 *)((int)local_80f + 8), (P_00A21A58 *)(int)&local_34o, (int *)(int)local_B8c);
            local_74 = func_00660AE7();
            local_60a = *(int *)&local_74;
            local_4Cb = local_60a;
            local_3Ca = local_4Cb;
            local_70c = func_00660AF4();
            local_5Ce = *(int *)&local_70c;
            local_48p = local_5Ce;
            local_38m = local_48p;
            if (local_88d > 0 && !(local_B8c[0] & 0x60000)) {
                local_80f->f04 = 0x2e808080;
                local_80f->f00 = 0x9000000;
                local_80f->f0E = local_84d + (D_009E16A0[local_6Cg] & 0xf0) * 4;
                local_80f->f16 = local_8i;
                local_30o = (D_009E16A0[local_6Cg] & 0xf) * 16;
                local_80f->f1C = local_30o;
                local_80f->f0C = local_30o;
                local_80f->f24 = local_30o + 16;
                local_80f->f14 = local_80f->f24;
                local_80f->f15 = 0;
                local_80f->f0D = 0;
                local_80f->f25 = 16;
                local_80f->f1D = 16;
                local_80f->f18 = local_80f->f08 - 8;
                local_80f->f08 = local_80f->f18;
                local_80f->f20 = local_80f->f08 + 16;
                local_80f->f10 = local_80f->f20;
                local_80f->f12 = local_80f->f0A - 8;
                local_80f->f0A = local_80f->f12;
                local_80f->f22 = local_80f->f0A + 16;
                local_80f->f1A = local_80f->f22;
                func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(0, D_009E1838));
                func_00666A17(local_3Ca, local_38m, local_60a, local_5Ce, local_4Cb, local_48p, *(int *)&local_74, *(int *)&local_70c);
                func_00669EEE((S_00669EEE_m64 *)local_80f);
            }
        }
    }
    if (D_00DB2454) {
    } else {
        local_2Co->f02++;
        if (!D_009E0EF0) {
            local_2Co->f00 = 0xffff;
        }
    }
}

/* @draft 0x0044200C ff7 func_0044200C */
void func_0044200C(void)
{
    int local_24i[4];
    int local_14e[2];
    int local_Ch[2];
    s16 *local_4i;

    local_4i = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007CDA40 = func_00688905(45, D_009E1838);
    func_00662598((P_009E5084 *)D_009E18C0, (S_005D2B8F_C *)(int)local_24i);
    func_00662E50((S_005D2B8F_C *)(int)local_24i, (P_00A97BB4 *)D_007CDA30);
    func_00661AF5((S_005D2B8F_C *)D_00BEE1E0, (S_005D2B8F_C *)(int)local_24i, (S_00663133_8 *)(int)local_24i);
    *(int *)((char *)local_14e + 6) = 0;
    *(int *)((char *)local_14e + 2) = *(int *)((char *)local_14e + 6);
    *(int *)((char *)local_Ch + 2) = 0x7d0;
    func_00663133((S_00663133_8 *)(int)local_24i);
    func_006631C7((S_00660E0B_8 *)(int)local_24i);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007CDA40, D_00BD27D8 + 0x4070, 1, D_00BEC990);
    if (D_00DB2454) {
    } else if (!D_009E0EF0) {
        *local_4i = 0xffff;
    }
}

/* @draft 0x004420E9 ff7 func_004420E9 */
void func_004420E9(void)
{
    int unused_28p;
    S_004420E9_m24 *local_24p;
    int unused_20g[8];

    local_24p = (S_004420E9_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_00BE38D6 += 4;
    D_00BE38DC = 0xf63c;
    func_00662598((P_009E5084 *)D_00BE38D2, (S_005D2B8F_C *)D_00BE38B4);
    func_004422D1((S_00660E0B_8 *)D_00BE38B4);
    func_00442369(8, D_00BD27D8 + 0x4070, 0, 0, (S_005D2B8F_C *)D_00BE38B4);
    if (D_00DB2454) {
    } else {
        if (local_24p->f02 < 40) {
            D_009A01BC[D_009E0F38[local_24p->f02 * 2]].f04 = -(local_24p->f02 + 1) * 30;
            D_009E0250[D_009E0F38[local_24p->f02 * 2]] = 1;
            D_009A01BC[D_009E0F38[local_24p->f02 * 2 + 1]].f04 = -(local_24p->f02 + 1) * 30;
            D_009E0250[D_009E0F38[local_24p->f02 * 2 + 1]] = 1;
        }
        func_00442243();
        local_24p->f02++;
        if (local_24p->f02 == 60) {
            local_24p->f00 = 0xffff;
        }
    }
}

/* @draft 0x00442243 ff7 func_00442243 */
void func_00442243(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < D_009E1698; local_4i++) {
        if (D_009E0250[local_4i] > 0) {
            D_009E0E6C[local_4i].f04 += D_009A01BC[local_4i].f04;
            D_009E0250[local_4i]++;
        }
    }
}

/* @draft 0x004422D1 ff7 func_004422D1 */
void func_004422D1(S_00660E0B_8 *arg0)
{
    int local_8a;
    int *local_4i;

    local_4i = D_008F42AC;
    *local_4i = (int)arg0->f30;
    *(Block30 *)((char *)local_4i + 4) = *(Block30 *)*local_4i;
    func_00661BF4((S_005D2B8F_C *)((int)local_4i + 4), arg0);
    func_00663133((S_00663133_8 *)((int)local_4i + 4));
    func_006631C7((S_00660E0B_8 *)((int)local_4i + 4));
    func_0066298C((P_009E5084 *)((int)arg0 + 38), (P_00A21A58 *)((int)arg0 + 18), (int *)(int)&local_8a);
    func_00663133((S_00663133_8 *)arg0);
    func_006631C7(arg0);
}

/* @draft 0x00442369 ff7 func_00442369 */
void func_00442369(int arg0, int arg1, int arg2, int arg3, S_005D2B8F_C *arg4)
{
    S_00442369_m2C *local_2Cl;
    int unused_28n[8];
    int local_8e;
    int *local_4i;

    local_2Cl = D_008F42B4;
    if (*(int *)((char *)D_009A01B4 + arg0 * 4 + 4) & ~0x7fffffff) {
        local_8e = 8;
    } else {
        local_8e = 0;
    }
    local_4i = (int *)((int)D_009A01B4 + (*(int *)((char *)D_009A01B4 + arg0 * 4 + 4) & 0x7fffffff));
    local_2Cl->f00 = local_4i;
    local_2Cl->f04 = local_8e | 0x180 | arg3;
    local_2Cl->f0E = 0;
    local_2Cl->f08 = 0;
    local_2Cl->f0A = D_00BF757C;
    local_2Cl->f0C = 32;
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(54, D_009E1838));
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(55, D_009E1838));
    D_00BEC990 = func_0044246C(local_2Cl, arg1, arg2, (int)D_00BEC990, D_009E0E6C, D_009E0250, arg4);
}

/* @draft 0x0044246C ff7 func_0044246C */
S_0044246C_m50 *func_0044246C(S_00442369_m2C *arg0, int arg1, int arg2, int arg3, S_0044246C_18 *arg4, s16 *arg5, S_005D2B8F_C *arg6)
{
    int local_60i[2];
    S_00663133_8 *local_58j;
    int unused_54c;
    S_0044246C_m50 *local_50h;
    S_00663133_8 *local_4Ck;
    int local_48e;
    P_00A9D7E0 *local_44f;
    S_0044246C_m40 *local_40;
    int unused_3Cc[2];
    int local_34e;
    int local_30b[2];
    s16 local_28c;
    int unused_24m;
    int local_20p;
    S_0044246C_m1C *local_1Cd;
    int local_18n;
    s16 local_14n;
    S_0044246C_m10 *local_10o;
    int unused_Co;
    S_0044246C_m8 *local_8i;
    P_00A97BB4 *local_4i;

    local_44f = (P_00A9D7E0 *)func_00660AC0(0);
    local_4Ck = (S_00663133_8 *)((int)local_44f + 40);
    local_58j = (S_00663133_8 *)((int)local_4Ck + 30);
    local_4i = (P_00A97BB4 *)((int)local_58j + 30);
    local_18n = (int)arg0->f00 + 4;
    local_40 = (S_0044246C_m40 *)(local_18n + *arg0->f00);
    local_50h = (S_0044246C_m50 *)func_00666D07();
    local_20p = local_40->f00;
    *(int *)&local_40 += 2;
    local_14n = local_40->f00 & 0x19f | arg0->f0C;
    *(int *)&local_40 += 2;
    for (local_48e = 0; local_48e < local_20p; local_48e++) {
        local_8i = (S_0044246C_m8 *)(local_18n + local_40->f00);
        local_10o = (S_0044246C_m10 *)(local_18n + local_40->f02);
        local_1Cd = (S_0044246C_m1C *)(local_18n + local_40->f04);
        if (arg5[local_48e] < 20) {
            local_44f->f00 = arg5[local_48e] * 256;
            local_44f->f02 = arg5[local_48e] * 128;
            local_44f->f04 = 0;
            func_0066239E((P_00B3F1F0 *)local_44f, local_4Ck);
            local_4i->f08 = 0x1000 - arg5[local_48e] * 200;
            local_4i->f04 = local_4i->f08;
            local_4i->f00 = local_4i->f04;
            func_00662E50((S_005D2B8F_C *)local_4Ck, local_4i);
            local_44f->f20 = (local_8i->f00 + local_10o->f00 + local_1Cd->f00) / 3;
            local_44f->f22 = (local_8i->f02 + local_10o->f02 + local_1Cd->f02) / 3;
            local_44f->f24 = (local_8i->f04 + local_10o->f04 + local_1Cd->f04) / 3;
            local_44f->f00 = local_8i->f00 - local_44f->f20;
            local_44f->f02 = local_8i->f02 - local_44f->f22;
            local_44f->f04 = local_8i->f04 - local_44f->f24;
            local_44f->f08 = local_10o->f00 - local_44f->f20;
            local_44f->f0A = local_10o->f02 - local_44f->f22;
            local_44f->f0C = local_10o->f04 - local_44f->f24;
            local_44f->f10 = local_1Cd->f00 - local_44f->f20;
            local_44f->f12 = local_1Cd->f02 - local_44f->f22;
            local_44f->f14 = local_1Cd->f04 - local_44f->f24;
            local_4Ck->f12 = local_44f->f20 + arg4->f00;
            local_4Ck->f16 = local_44f->f22 + arg4->f02;
            local_4Ck->f1A = local_44f->f24 + arg4->f04;
            func_00661945(arg6, (char *)local_4Ck, (S_00660E0B_8 *)local_58j);
            func_00663133(local_58j);
            func_006631C7((S_00660E0B_8 *)local_58j);
            func_00666D40();
            func_0066749B(local_44f, (P_00A488B4 *)((int)local_44f + 8), (P_00A488B4 *)((int)local_44f + 16));
            func_006674CD();
            func_0066750E((int *)(int)&local_34e);
            if (!(local_34e & 0x60000)) {
                func_00667540((int *)(int)local_30b);
                if (local_30b[0] > 0 || arg5[local_48e] > 0) {
                    local_50h->f00 = 0x7000000;
                    func_0066752E((int *)(int)local_60i);
                    local_50h->f0C = local_40->f08;
                    local_50h->f14 = local_40->f0C;
                    local_50h->f1C = local_40->f0E;
                    local_50h->f16 = local_14n;
                    if (arg0->f04 & 0x80) {
                        local_28c = local_40->f06 & 0xff;
                        local_50h->f04 = local_28c << 16 | 0x24000000 | local_28c * 256 | local_28c;
                    } else {
                        local_28c = arg0->f0A;
                        local_50h->f04 = local_28c << 16 | 0x24000000 | local_28c * 256 | local_28c;
                    }
                    func_00669EEE((S_00669EEE_m64 *)local_50h);
                }
            }
        }
        arg4++;
        local_40++;
    }
    return local_50h;
}

/* @draft 0x004428C2 ff7 func_004428C2 */
S_005F42BB_m4 *func_004428C2(void)
{
    int local_D4n;
    S_005F42BB_m4 *local_D0h;
    int local_CCh[51];

    local_D0h = 0;
    func_005DFD78((int *)(int)local_CCh);
    local_D0h = func_0067DF89((int *)(int)&local_D4n, "STAGE57.DAT");
    func_005DFDC1((int *)(int)local_CCh);
    return local_D0h;
}
