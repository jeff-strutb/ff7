#include "game.h"

/* @draft 0x005E3870 ff7 func_005E3870 */
S_00428FFC_mC *func_005E3870(S_005DFD30_8 *arg0, S_00673C7E_8 *arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_3C4c;
    int *local_3C0c;
    int local_3BCg;
    int local_3B8d;
    u16 *local_3B4d;
    S_00428FFC_mC *local_3B0b;
    int local_3AC;
    int local_3A8a;
    u16 *local_3A4;
    S_00428FFC_mC *local_3A0c;
    int local_39Ch;
    int *local_398a;
    S_00428FFC_mC *local_394b;
    int local_390c;
    int local_38Cf;
    int local_388c;
    S_00428FFC_mC *local_384p;
    int local_380p;
    int local_37Cc;
    int local_378;
    int local_374a;
    int local_370a;
    int local_36Ca;
    int local_368n[50];
    int local_2A0n;
    int local_29Cg;
    int local_298c;
    int *local_294a;
    int local_290a[50];
    int local_1C8k[50];
    int local_100e;
    int local_FCk;
    int local_F8h;
    int *local_F4e;
    int local_F0e;
    S_00428FFC_mC *local_ECi;
    int local_E8f;
    int local_E4f;
    S_005F42BB_m4 *local_E0c;
    S_00428FFC_mC *local_DCf;
    S_00695761_mD0 *local_D8c;
    int local_D4d;
    S_005F42BB_m4 *local_D0e;
    int local_CCh[51];

    local_F8h = 0;
    local_D8c = 0;
    local_DCf = 0;
    func_005DFD78((int *)(int)local_CCh);
    local_100e = 1;
    local_E0c = func_0067DF89((int *)(int)&local_E8f, (char *)arg2);
    if (local_E0c) {
        local_D0e = local_E0c;
        local_F4e = (int *)local_D0e;
        local_298c = *local_F4e;
        local_F4e++;
        local_294a = local_F4e;
        if (0) {
            sprintf((int)local_1C8k, (int)"%s  TOTAL DATA %d \n", (int)arg2, local_298c);
            func_006648F0((char *)(int)local_1C8k);
        }
        if (0) {
            for (local_36Ca = 0; local_36Ca < local_298c; local_36Ca++) {
                sprintf((int)local_1C8k, (int)"OFFSET %d %d \n", local_36Ca, local_294a[local_36Ca]);
                func_006648F0((char *)(int)local_1C8k);
            }
        }
        *(int *)&local_F4e += local_298c * 4;
        if (arg0->f24) {
            local_2A0n = 4;
            local_100e = 0;
        } else {
            local_2A0n = 1;
            func_0067E201(arg2, (s8 *)(int)local_368n);
            sprintf((int)local_290a, (int)"%s.TIM", (int)local_368n);
            local_374a = local_298c - 1;
            local_370a = local_E8f - local_294a[local_374a] * local_2A0n;
            func_0067DFA0(local_370a, (S_00428FFC_mC *)(int)local_290a, (S_00428FFC_mC *)((int)local_D0e + local_294a[local_374a]));
            local_D8c = func_00695C58((S_00428FFC_mC *)(int)local_290a);
            if (local_D8c) {
                local_100e = 0;
            }
        }
        if (!local_100e) {
            if (arg0->f24) {
                local_37Cc = 0;
                local_29Cg = 1;
                local_378 = 0;
                local_380p = local_29Cg;
                local_388c = 0;
            } else {
                local_29Cg = local_298c - 3;
                local_37Cc = 0;
                if (local_29Cg == 33) {
                    local_37Cc = 1;
                    if (arg0->f20) {
                        local_37Cc = 0;
                    }
                }
                if (local_37Cc) {
                    local_378 = 1;
                    local_380p = 16;
                    local_388c = 16;
                } else {
                    local_378 = 0;
                    local_380p = local_29Cg;
                    local_388c = 0;
                }
                if (0) {
                    sprintf((int)local_1C8k, (int)"TOTAL ANIMATIONS %d WEAPONS %d \n", local_380p, local_378);
                    func_006648F0((char *)(int)local_1C8k);
                }
            }
            local_DCf = func_005E0259((S_00428FFC_mC *)(local_380p + local_388c), (S_00428FFC_mC *)local_378);
            if (local_DCf) {
                if (arg0->f28) {
                    local_394b = func_005E816F(0, (S_00428FFC_mC *)(local_380p + local_388c), arg2);
                }
                local_398a = (int *)((int)local_D0e + *local_294a * local_2A0n);
                arg0->f30 = 0;
                local_384p = func_005E84C0(arg0, arg0->f00, arg0->f04, local_398a, local_D8c, arg1, arg2);
                *(int *)((char *)local_DCf + 4) = (int)local_384p;
                local_ECi = arg0->f38;
                if (arg0->f24) {
                    local_38Cf = 1;
                    local_390c = local_380p + local_38Cf;
                } else {
                    local_39Ch = (int)local_D0e + local_294a[1] * local_2A0n;
                    local_D4d = local_294a[2] * local_2A0n - local_294a[1] * local_2A0n;
                    *(int *)local_DCf = (int)func_0065FDCF(local_D4d, local_39Ch);
                    if (arg0->f28) {
                        func_005E13D3(local_D4d, (S_00428FFC_mC *)*(int *)local_DCf, arg2);
                    }
                    local_38Cf = 2;
                    local_390c = local_380p + 2;
                }
                if (local_384p) {
                    for (local_36Ca = local_38Cf; local_36Ca < local_390c; local_36Ca++) {
                        local_3AC = local_294a[local_36Ca] * local_2A0n;
                        if (local_36Ca + 1 < local_298c) {
                            local_F0e = local_294a[local_36Ca + 1] * local_2A0n;
                        } else {
                            local_F0e = local_E8f;
                        }
                        local_D4d = local_F0e - local_3AC;
                        local_3A4 = (u16 *)((int)local_D0e + local_3AC);
                        if (arg0->f1C) {
                            local_3A8a = 1;
                        } else {
                            local_3A8a = *(int *)((char *)local_384p + 16) + 1;
                        }
                        local_FCk = local_36Ca - local_38Cf;
                        local_3A0c = func_005E7FDA((int *)(int)&local_E4f, arg0->f08, (S_00428FFC_mC *)local_3A8a, local_D4d, local_3A4, local_F8h, local_FCk, arg2);
                        if (local_3A0c) {
                            *(int *)((char *)*(int *)((char *)local_DCf + 12) + local_FCk * 4) = (int)local_3A0c;
                            if (arg0->f28) {
                                func_005E8206(local_E4f, local_3A8a, local_D4d, local_3A4, (S_0067DC95_10 *)local_394b);
                            }
                        }
                    }
                    for (local_36Ca = local_380p + 2; local_36Ca < local_380p + local_388c + 2; local_36Ca++) {
                        local_3BCg = local_294a[local_36Ca] * local_2A0n;
                        if (local_36Ca + 1 < local_298c) {
                            local_F0e = local_294a[local_36Ca + 1] * local_2A0n;
                        } else {
                            local_F0e = local_E8f;
                        }
                        local_D4d = local_F0e - local_3BCg;
                        local_3B4d = (u16 *)((int)local_D0e + local_3BCg);
                        local_3B8d = 1;
                        local_FCk = local_36Ca - 2;
                        local_3B0b = func_005E7FDA((int *)(int)&local_E4f, arg0->f08, (S_00428FFC_mC *)local_3B8d, local_D4d, local_3B4d, local_F8h, local_FCk, arg2);
                        if (local_3B0b) {
                            *(int *)((char *)*(int *)((char *)local_DCf + 12) + local_FCk * 4) = (int)local_3B0b;
                            if (arg0->f28) {
                                func_005E8206(local_E4f, local_3B8d, local_D4d, local_3B4d, (S_0067DC95_10 *)local_394b);
                            }
                        }
                    }
                    if (local_378 > 0) {
                        local_36Ca = local_298c - 2;
                        local_3C0c = (int *)((int)local_D0e + local_294a[local_36Ca] * local_2A0n);
                        arg0->f30 = 1;
                        arg0->f34 = 0;
                        local_384p = func_005E84C0(arg0, arg0->f00, arg0->f04, local_3C0c, local_D8c, arg1, arg2);
                        if (local_384p) {
                            *(int *)*(int *)((char *)local_DCf + 28) = (int)local_384p;
                        }
                    }
                    if (arg0->f28) {
                        local_3C4c = func_005E0ED7(0, (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_DCf + 4) + 16));
                        if (local_3C4c) {
                            if (arg0->f24) {
                                local_3C4c->f04 = 0.0f;
                            } else {
                                local_3C4c->f04 = 1e-45f;
                            }
                            local_3C4c->f08 = 1e-45f;
                            *(int *)((char *)local_3C4c + 12) = *(int *)((char *)*(int *)((char *)local_DCf + 4) + 16);
                            local_3C4c->f10 = 0.0f;
                            *(int *)((char *)local_3C4c + 24) = (int)local_ECi;
                            *(int *)((char *)local_3C4c + 28) = local_380p;
                            local_3C4c->f20 = (S_00428FFC_mC *)(local_380p + 2);
                            *(int *)((char *)local_3C4c + 36) = local_378;
                            *(int *)((char *)local_3C4c + 40) = local_388c;
                            local_3C4c->f2C = 0.0f;
                            func_005E10C5((S_005E10C5_8 *)local_3C4c->f30, (S_00428FFC_mC *)*(int *)((char *)local_DCf + 4));
                            func_005E1029(local_3C4c, arg2);
                            func_005E0E9D(local_3C4c);
                        }
                    }
                }
                if (arg0->f28) {
                    func_005E81F5(local_394b);
                }
            }
            func_006956BA(local_D8c);
        }
        func_0065F610((int)local_E0c, "C:\\FF7\\src\\battle\\battle3d\\enemy.cpp", 418);
    }
    func_005DFDC1((int *)(int)local_CCh);
    return local_DCf;
}
