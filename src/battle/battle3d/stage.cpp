#include "game.h"

/* @draft 0x005E2E70 ff7 func_005E2E70 */
void func_005E2E70(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_0067426F((S_0067426F_8 *)*(int *)((char *)arg0 + 8), func_00675C8B());
        func_0065F610(*(int *)((char *)arg0 + 4), D_008F5B10, 59);
        func_0065F610((int)arg0, "C:\\FF7\\src\\battle\\battle3d\\stage.cpp", 61);
    }
}

/* @draft 0x005E2EB9 ff7 func_005E2EB9 */
S_00428FFC_mC *func_005E2EB9(S_00428FFC_mC *arg0, S_005DFD30_8 *arg1, S_00673C7E_8 *arg2, S_00428FFC_mC *arg3)
{
    S_00428FFC_mC *local_374f;
    int *local_370g;
    int local_36Cj;
    int local_368d;
    int *local_364e;
    int local_360;
    int local_35Cj;
    int local_358g;
    int local_354h[50];
    S_00428FFC_mC *local_28Ch;
    int local_288f;
    int *local_284f;
    int local_280c[50];
    int local_1B8n[50];
    S_00428FFC_mC *local_F0j;
    S_00428FFC_mC *local_ECj;
    int *local_E8h;
    S_00428FFC_mC *local_E4h;
    int local_E0e;
    S_005F42BB_m4 *local_DCi;
    S_00695761_mD0 *local_D8f;
    int local_D4c;
    S_005F42BB_m4 *local_D0e;
    int local_CCh[51];

    local_ECj = 0;
    local_D8f = 0;
    local_E4h = 0;
    func_005DFD78((int *)(int)local_CCh);
    func_005E349B();
    local_DCi = func_0067DF89((int *)(int)&local_E0e, (char *)arg3);
    if (local_DCi) {
        local_28Ch = 0;
        local_F0j = func_005E43A8(2, (int)local_D8f);
        if (local_F0j) {
            *(int *)((char *)local_F0j + 4) = (int)arg3;
            local_F0j->f1610 = 1;
            local_F0j->f1614 = arg2;
            local_E4h = func_0065FA29(1, 12, "C:\\FF7\\src\\battle\\battle3d\\stage.cpp", 113);
            if (local_E4h) {
                *(int *)local_E4h = (int)arg0;
                local_D0e = local_DCi;
                local_E8h = (int *)local_D0e;
                local_288f = *local_E8h;
                local_E8h++;
                local_284f = local_E8h;
                if (0) {
                    sprintf((int)local_1B8n, (int)"%s  TOTAL DATA %d \n", (int)arg3, local_288f);
                    func_006648F0((char *)(int)local_1B8n);
                }
                for (local_358g = 0; local_358g < local_288f; local_358g++) {
                    if (0) {
                        if (local_284f[local_358g] & ~0x7fffffff) {
                            sprintf((int)local_1B8n, (int)"OFFSET %d %d (SEMI-TRANSPARENT) \n", local_358g, local_284f[local_358g] & 0x7fffffff);
                        } else {
                            sprintf((int)local_1B8n, (int)"OFFSET %d %d \n", local_358g, local_284f[local_358g]);
                        }
                        func_006648F0((char *)(int)local_1B8n);
                    }
                }
                *(int *)&local_E8h += local_288f * 4;
                local_D4c = local_284f[1] - *local_284f;
                *(int *)((char *)local_E4h + 4) = (int)func_0065FDCF(local_D4c, (int)local_D0e + *local_284f);
                if (arg1->f28) {
                    func_005E13D3(local_D4c, (S_00428FFC_mC *)*(int *)((char *)local_E4h + 4), arg3);
                }
                func_0067E201(arg3, (s8 *)(int)local_354h);
                sprintf((int)local_280c, (int)"%s.TIM", (int)local_354h);
                local_35Cj = local_E0e - local_284f[local_288f - 1];
                func_0067DFA0(local_35Cj, (S_00428FFC_mC *)(int)local_280c, (S_00428FFC_mC *)((int)local_D0e + local_284f[local_288f - 1]));
                local_D8f = func_00695C58((S_00428FFC_mC *)(int)local_280c);
                if (local_D8f) {
                    local_28Ch = (S_00428FFC_mC *)(local_288f - 2);
                    *(int *)((char *)local_E4h + 8) = (int)func_006742EC(local_28Ch, func_00675C8B());
                    if (*(int *)((char *)local_E4h + 8)) {
                        local_F0j->f00 = 0.0f;
                        for (local_358g = 0; local_358g < (int)local_28Ch; local_358g++) {
                            local_360 = local_284f[local_358g + 1] & 0x7fffffff;
                            local_364e = (int *)((int)local_D0e + local_360);
                            arg1->f34 = local_358g;
                            func_005E444F(arg1, local_364e, (S_005E444F_10 *)local_F0j, local_D8f);
                        }
                        func_005E6F5B(local_F0j, (S_00695D52_18 *)local_D8f);
                        local_F0j->f00 = 1e-45f;
                        for (local_358g = 0; local_358g < (int)local_28Ch; local_358g++) {
                            local_368d = 0;
                            if (local_284f[local_358g + 1] & ~0x7fffffff) {
                                func_00673D79(1, arg2);
                                local_368d = 1;
                            }
                            local_36Cj = local_284f[local_358g + 1] & 0x7fffffff;
                            local_370g = (int *)((int)local_D0e + local_36Cj);
                            arg1->f34 = local_358g;
                            *(int *)((char *)*(int *)((char *)*(int *)((char *)local_E4h + 8) + 4) + local_358g * 4) = (int)func_005E7515(arg1, local_370g, local_D8f, arg2, local_F0j, arg3);
                        }
                        local_ECj = arg1->f38;
                    }
                    func_006956BA(local_D8f);
                }
                if (arg1->f28) {
                    local_374f = func_005E0ED7(1, 0);
                    if (local_374f) {
                        local_374f->f04 = 1e-45f;
                        local_374f->f10 = 0.0f;
                        *(int *)((char *)local_374f + 20) = (int)local_28Ch;
                        *(int *)((char *)local_374f + 24) = (int)local_ECj;
                        func_005E1029(local_374f, arg3);
                        func_005E0E9D(local_374f);
                    }
                }
            }
            func_005E4378(local_F0j);
        }
        func_0065F610((int)local_DCi, "C:\\FF7\\src\\battle\\battle3d\\stage.cpp", 266);
    }
    func_005DFDC1((int *)(int)local_CCh);
    return local_E4h;
}

/* @draft 0x005E349B ff7 func_005E349B */
void func_005E349B(void)
{
    D_00C30D42 = 1;
    D_00C30D58 = 1;
    D_00C30D76 = 1;
    D_00C30D77 = 1;
    D_00C30D80 = 1;
    D_00C30D81 = 1;
    D_00C30D31 = 1;
    D_00C30D74 = 1;
    D_00C30D75 = 1;
    D_00C30D3A = 1;
    D_00C30D3B = 1;
    D_00C30D4B = 1;
    D_00C30D4C = 1;
    D_00C30D85 = 1;
}

/* @draft 0x005E3502 ff7 func_005E3502 */
int func_005E3502(S_00428FFC_mC *arg0)
{
    int local_4i;

    local_4i = D_00C30D30[(int)arg0];
    return local_4i;
}

/* @draft 0x005E351B ff7 func_005E351B */
void func_005E351B(int arg0, int arg1, S_005E351B_10 *arg2)
{
    float local_B0c;
    float local_ACc;
    float local_A8;
    int local_A4n;
    float local_A0o;
    int local_9Ce;
    S_00663133_8 *local_98c;
    int local_94p[13];
    float local_60b;
    int unused_5Cn[2];
    int local_54p[17];
    S_005E351B_m10 *local_10n;
    S_00428FFC_mC *local_Cj;
    S_005E351B_m8 *local_8h;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (arg1 == D_00C30D8C) {
    } else if (arg2) {
        if (!D_00C30D58) {
            func_005E349B();
        }
        local_8h = arg2->f08;
        if (local_8h) {
            arg1--;
            if (arg1 >= 0 && arg1 < local_8h->f00) {
                local_10n = (S_005E351B_m10 *)(int)local_54p;
                if (local_4i->fA60 == 1) {
                    local_9Ce = arg0 & 0xffffff;
                    if (local_9Ce) {
                        local_A0o = (float)(*(int *)((char *)&arg0 + 3) & 0xff) * 0.003921569f;
                        local_B0c = (float)(arg0 & 0xff);
                        local_ACc = (float)(*(int *)((char *)&arg0 + 1) & 0xff);
                        local_A8 = (float)(*(int *)((char *)&arg0 + 2) & 0xff);
                        local_A4n = 0x437f0000;
                        ((int (*)(int, float, int, int, int))func_0068D79D)(*(int *)&local_A0o, 1.0f - local_A0o, (int)&local_B0c, (int)D_008F5B00, (int)&arg0);
                        func_0068B6D5(13, (S_0043033C_m14 *)local_10n);
                    } else {
                        func_0068B6D5(12, (S_0043033C_m14 *)local_10n);
                    }
                } else if (arg0 & 0xffffff) {
                    func_0068B6D5(9, (S_0043033C_m14 *)local_10n);
                } else {
                    func_0068B6D5(10, (S_0043033C_m14 *)local_10n);
                }
                local_10n->f08 = arg0;
                local_Cj = (S_00428FFC_mC *)local_8h->f04[arg1];
                if (local_Cj) {
                    func_0068BDEF((S_0042F358_m48 *)local_10n, (S_00428FFC_mC *)*(int *)((char *)local_Cj + 4));
                    local_98c = func_00660ACD();
                    func_006612A9(local_98c, (S_006612A9_C *)(int)local_94p);
                    local_60b += 10.0f;
                    func_006741A6((int)local_94p, (int *)local_Cj, local_4i);
                    if (!arg1 && !func_005E3502(arg2->f00)) {
                        func_0066070A(15, 0, local_4i);
                        func_0066070A(16, 0, local_4i);
                    }
                    func_0068B135(local_Cj, local_4i);
                    if (!arg1 && !func_005E3502(arg2->f00)) {
                        func_0066070A(15, 1, local_4i);
                        func_0066070A(16, 1, local_4i);
                    }
                }
            }
        }
    }
}

/* @draft 0x005E37AE ff7 func_005E37AE */
int func_005E37AE(int arg0, S_00428FFC_mC *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg1 && *(int *)((char *)arg1 + 8)) {
        arg0--;
        if (arg0 >= 0 && arg0 < *(int *)*(int *)((char *)arg1 + 8)) {
            local_4i = *(int *)((char *)*(int *)((char *)*(int *)((char *)arg1 + 8) + 4) + arg0 * 4);
        }
    }
    return local_4i;
}

/* @draft 0x005E37FD ff7 func_005E37FD */
void func_005E37FD(int arg0, S_00428FFC_mC *arg1)
{
    int *local_4i;

    if (arg1 && *(int *)((char *)arg1 + 8)) {
        arg0--;
        if (arg0 >= 0 && arg0 < *(int *)*(int *)((char *)arg1 + 8)) {
            local_4i = (int *)*(int *)((char *)*(int *)((char *)*(int *)((char *)arg1 + 8) + 4) + arg0 * 4);
            if (local_4i) {
                func_00673D8D(local_4i, func_00675C8B());
                *(int *)((char *)*(int *)((char *)*(int *)((char *)arg1 + 8) + 4) + arg0 * 4) = 0;
            }
        }
    }
}
