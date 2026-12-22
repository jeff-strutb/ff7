#include "game.h"

/* @draft 0x005E0170 ff7 func_005E0170 */
void func_005E0170(int *arg0)
{
    int local_4i;

    if (arg0) {
        func_005E2980((S_00428FFC_mC *)arg0);
        for (local_4i = 0; local_4i < arg0[6]; local_4i++) {
            func_006913EE((S_00428FFC_mC *)*(int *)((char *)arg0[7] + local_4i * 4));
        }
        for (local_4i = 0; local_4i < arg0[2]; local_4i++) {
            func_0069058E((S_00428FFC_mC *)*(int *)((char *)arg0[3] + local_4i * 4));
        }
        func_006913EE((S_00428FFC_mC *)arg0[1]);
        func_0065F610(*arg0, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 71);
        func_0065F610(arg0[7], "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 73);
        func_0065F610(arg0[3], "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 75);
        func_0065F610((int)arg0, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 77);
    }
}

/* @draft 0x005E0259 ff7 func_005E0259 */
S_00428FFC_mC *func_005E0259(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 148, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 86);
    if (local_4i) {
        *(int *)((char *)local_4i + 8) = (int)arg0;
        *(int *)((char *)local_4i + 12) = (int)func_0065FA29((int)arg0, 4, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 90);
        *(int *)((char *)local_4i + 24) = (int)arg1;
        if ((int)arg1 > 0) {
            *(int *)((char *)local_4i + 28) = (int)func_0065FA29((int)arg1, 4, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 95);
        }
        func_00694048((S_00694048_8 *)((int)local_4i + 32));
    }
    return local_4i;
}

/* @draft 0x005E02E0 ff7 func_005E02E0 */
S_00428FFC_mC *func_005E02E0(S_005DFD30_8 *arg0, S_00673C7E_8 *arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_3B4c;
    int *local_3B0d;
    int local_3ACh;
    u16 *local_3A8d;
    S_00428FFC_mC *local_3A4e;
    int local_3A0b;
    u16 *local_39C;
    S_00428FFC_mC *local_398d;
    S_00428FFC_mC *local_394;
    S_00428FFC_mC *local_390e;
    int local_38Ce;
    int local_388b;
    int *local_384c;
    S_00428FFC_mC *local_380c;
    S_00428FFC_mC *local_37Cf;
    S_00428FFC_mC *local_378p;
    int local_374p;
    int local_370a;
    int local_36Cd;
    int local_368a;
    int local_364n[50];
    S_00428FFC_mC *local_29Cf;
    int local_298c;
    int local_294d;
    int *local_290d;
    int local_28Cd[50];
    int local_1C4k[50];
    int local_FCk;
    int local_F8h;
    int *local_F4h;
    int local_F0e;
    S_00428FFC_mC *local_ECh;
    int local_E8f;
    int local_E4f;
    S_005F42BB_m4 *local_E0f;
    S_00428FFC_mC *local_DCf;
    S_00695761_mD0 *local_D8c;
    int local_D4d;
    S_005F42BB_m4 *local_D0e;
    int local_CCh[51];

    local_F8h = 0;
    local_D8c = 0;
    local_DCf = 0;
    func_005DFD78((int *)(int)local_CCh);
    local_E0f = func_0067DF89((int *)(int)&local_E8f, (char *)arg2);
    if (local_E0f) {
        local_D0e = local_E0f;
        local_F4h = (int *)local_D0e;
        local_294d = *local_F4h;
        local_F4h++;
        local_290d = local_F4h;
        if (0) {
            sprintf((int)local_1C4k, (int)"%s  TOTAL DATA %d \n", (int)arg2, local_294d);
            func_006648F0((char *)(int)local_1C4k);
        }
        if (0) {
            for (local_368a = 0; local_368a < local_294d; local_368a++) {
                sprintf((int)local_1C4k, (int)"OFFSET %d %d \n", local_368a, local_290d[local_368a]);
                func_006648F0((char *)(int)local_1C4k);
            }
        }
        *(int *)&local_F4h += local_294d * 4;
        func_0067E201(arg2, (s8 *)(int)local_364n);
        sprintf((int)local_28Cd, (int)"%s.TIM", (int)local_364n);
        if (arg0->f10) {
            local_D8c = 0;
        } else {
            local_370a = local_294d - 17;
            local_36Cd = local_290d[local_370a + 1] - local_290d[local_370a];
            func_0067DFA0(local_36Cd, (S_00428FFC_mC *)(int)local_28Cd, (S_00428FFC_mC *)((int)local_D0e + local_290d[local_370a]));
            local_D8c = func_00695C58((S_00428FFC_mC *)(int)local_28Cd);
        }
        if (arg0->f10 || (!arg0->f10 && local_D8c)) {
            if (arg0->f14) {
                local_29Cf = (S_00428FFC_mC *)(local_294d - 19);
                local_374p = 0;
                local_37Cf = local_29Cf;
            } else if (arg0->f10) {
                local_29Cf = (S_00428FFC_mC *)(local_294d - 2);
                local_374p = 0;
                local_37Cf = local_29Cf;
            } else {
                local_29Cf = (S_00428FFC_mC *)(local_294d - 19);
                local_374p = 16;
                local_37Cf = local_29Cf;
            }
            local_DCf = func_005E0259(local_37Cf, (S_00428FFC_mC *)local_374p);
            if (local_DCf) {
                if (arg0->f28) {
                    local_380c = func_005E816F(0, local_37Cf, arg2);
                }
                local_384c = (int *)((int)local_D0e + *local_290d);
                arg0->f30 = 0;
                local_378p = func_005E84C0(arg0, arg0->f00, arg0->f04, local_384c, local_D8c, arg1, arg2);
                *(int *)((char *)local_DCf + 4) = (int)local_378p;
                local_ECh = arg0->f38;
                local_388b = (int)local_D0e + local_290d[1];
                local_D4d = local_290d[2] - local_290d[1];
                *(int *)local_DCf = (int)func_0065FDCF(local_D4d, local_388b);
                if (arg0->f28) {
                    func_005E13D3(local_D4d, (S_00428FFC_mC *)*(int *)local_DCf, arg2);
                }
                if (local_378p) {
                    if (arg0->f14) {
                        local_38Ce = (int)local_37Cf;
                        local_394 = 0;
                        local_390e = 0;
                    } else if (arg0->f10) {
                        local_38Ce = (int)local_37Cf;
                        local_394 = 0;
                        local_390e = 0;
                    } else {
                        local_38Ce = 52;
                        local_394 = (S_00428FFC_mC *)((int)local_29Cf - local_38Ce);
                        local_390e = (S_00428FFC_mC *)(local_38Ce + 2);
                    }
                    if (0) {
                        sprintf((int)local_1C4k, (int)"TOTAL WEAPON ANIMATIONS %d \n", (int)local_394);
                        func_006648F0((char *)(int)local_1C4k);
                    }
                    for (local_368a = 2; local_368a < local_38Ce + 2; local_368a++) {
                        local_298c = local_290d[local_368a];
                        if (local_368a + 1 < local_294d) {
                            local_F0e = local_290d[local_368a + 1];
                        } else {
                            local_F0e = local_E8f;
                        }
                        local_D4d = local_F0e - local_298c;
                        local_39C = (u16 *)((int)local_D0e + local_298c);
                        local_3A0b = *(int *)((char *)local_378p + 16) + 1;
                        local_FCk = local_368a - 2;
                        local_398d = func_005E7FDA((int *)(int)&local_E4f, arg0->f08, (S_00428FFC_mC *)local_3A0b, local_D4d, local_39C, local_F8h, local_FCk, arg2);
                        if (local_398d) {
                            *(int *)((char *)*(int *)((char *)local_DCf + 12) + local_FCk * 4) = (int)local_398d;
                            if (local_368a == 2) {
                                func_006842C2(local_398d, local_378p);
                            }
                            if (arg0->f28) {
                                func_005E8206(local_E4f, local_3A0b, local_D4d, local_39C, (S_0067DC95_10 *)local_380c);
                            }
                        }
                    }
                    for (local_368a = (int)local_390e; local_368a < (int)local_394 + (int)local_390e; local_368a++) {
                        local_298c = local_290d[local_368a];
                        if (local_368a + 1 < local_294d) {
                            local_F0e = local_290d[local_368a + 1];
                        } else {
                            local_F0e = local_E8f;
                        }
                        local_D4d = local_F0e - local_298c;
                        local_3A8d = (u16 *)((int)local_D0e + local_298c);
                        local_3ACh = 1;
                        local_FCk = local_368a - (int)local_390e + local_38Ce;
                        local_3A4e = func_005E7FDA((int *)(int)&local_E4f, arg0->f08, (S_00428FFC_mC *)local_3ACh, local_D4d, local_3A8d, local_F8h, local_FCk, arg2);
                        if (local_3A4e) {
                            *(int *)((char *)*(int *)((char *)local_DCf + 12) + local_FCk * 4) = (int)local_3A4e;
                            if (arg0->f28) {
                                func_005E8206(local_E4f, local_3ACh, local_D4d, local_3A8d, (S_0067DC95_10 *)local_380c);
                            }
                        }
                    }
                    if ((int)local_394 > 0) {
                        func_00673D79(6, arg1);
                        for (local_368a = local_294d - 16; local_368a < local_294d; local_368a++) {
                            local_3B0d = (int *)((int)local_D0e + local_290d[local_368a]);
                            arg0->f30 = 1;
                            arg0->f34 = local_368a - (local_294d - 16);
                            local_378p = func_005E84C0(arg0, arg0->f00, arg0->f04, local_3B0d, local_D8c, arg1, arg2);
                            if (local_378p) {
                                *(int *)((char *)*(int *)((char *)local_DCf + 28) + (local_368a - (local_294d - 16)) * 4) = (int)local_378p;
                            }
                        }
                    }
                    if (arg0->f28) {
                        local_3B4c = func_005E0ED7(2, (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)local_DCf + 4) + 16));
                        if (local_3B4c) {
                            local_3B4c->f04 = 1e-45f;
                            local_3B4c->f08 = 1e-45f;
                            *(int *)((char *)local_3B4c + 12) = *(int *)((char *)*(int *)((char *)local_DCf + 4) + 16);
                            local_3B4c->f10 = 0.0f;
                            *(int *)((char *)local_3B4c + 24) = (int)local_ECh;
                            *(int *)((char *)local_3B4c + 28) = local_38Ce;
                            local_3B4c->f20 = local_390e;
                            *(int *)((char *)local_3B4c + 36) = local_374p;
                            *(int *)((char *)local_3B4c + 40) = (int)local_394;
                            local_3B4c->f2C = 0.0f;
                            func_005E10C5((S_005E10C5_8 *)local_3B4c->f30, (S_00428FFC_mC *)*(int *)((char *)local_DCf + 4));
                            func_005E1029(local_3B4c, arg2);
                            func_005E0E5D(1, local_3B4c);
                        }
                    }
                }
                if (arg0->f28) {
                    func_005E81F5(local_380c);
                }
            }
            func_006956BA(local_D8c);
        }
        func_0065F610((int)local_E0f, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 463);
    }
    func_005DFDC1((int *)(int)local_CCh);
    return local_DCf;
}

/* @draft 0x005E0CAC ff7 func_005E0CAC */
void func_005E0CAC(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3)
{
    S_006908CE_m8 *local_4i;

    if (arg3) {
        if (arg0) {
            if (arg1 >= 0 && arg1 < *(int *)((char *)arg3 + 16)) {
                local_4i = (S_006908CE_m8 *)*(int *)((char *)*(int *)((char *)arg3 + 20) + arg1 * 4);
                func_0068376A(arg2, local_4i, (S_0068376A_10 *)((int)arg3 + 32), (S_00428FFC_mC *)*(int *)((char *)arg3 + 4), func_00675C8B());
            }
        } else if (arg1 >= 0 && arg1 < *(int *)((char *)arg3 + 8)) {
            local_4i = (S_006908CE_m8 *)*(int *)((char *)*(int *)((char *)arg3 + 12) + arg1 * 4);
            func_0068376A(arg2, local_4i, (S_0068376A_10 *)((int)arg3 + 32), (S_00428FFC_mC *)*(int *)((char *)arg3 + 4), func_00675C8B());
        }
    }
}

/* @draft 0x005E0D4E ff7 func_005E0D4E */
void func_005E0D4E(int arg0, int arg1, int arg2, int arg3, S_00428FFC_mC *arg4)
{
    S_006908CE_m8 *local_4i;

    if (arg4) {
        if (arg0) {
            if (arg1 >= 0 && arg1 < *(int *)((char *)arg4 + 16)) {
                local_4i = (S_006908CE_m8 *)*(int *)((char *)*(int *)((char *)arg4 + 20) + arg1 * 4);
                if (arg3 < *(int *)((char *)arg4 + 24) && (*(int *)((char *)arg4 + 28) && *(int *)((char *)*(int *)((char *)arg4 + 28) + arg3 * 4))) {
                    func_0068376A(arg2, local_4i, (S_0068376A_10 *)((int)arg4 + 32), (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)arg4 + 28) + arg3 * 4), func_00675C8B());
                }
            }
        } else if (arg1 >= 0 && arg1 < *(int *)((char *)arg4 + 8)) {
            local_4i = (S_006908CE_m8 *)*(int *)((char *)*(int *)((char *)arg4 + 12) + arg1 * 4);
            if (arg3 < *(int *)((char *)arg4 + 24) && (*(int *)((char *)arg4 + 28) && *(int *)((char *)*(int *)((char *)arg4 + 28) + arg3 * 4))) {
                func_0068376A(arg2, local_4i, (S_0068376A_10 *)((int)arg4 + 32), (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)arg4 + 28) + arg3 * 4), func_00675C8B());
            }
        }
    }
}

/* @draft 0x005E0E42 ff7 func_005E0E42 */
void func_005E0E42(int arg0, S_00428FFC_mC *arg1, int arg2)
{
    func_0067E26A(87, arg0, arg1, arg2);
}

/* @draft 0x005E0E5D ff7 func_005E0E5D */
void func_005E0E5D(int arg0, S_00428FFC_mC *arg1)
{
    if (arg1) {
        if (arg0) {
            func_0065F610((int)arg1->f30, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 547);
        }
        func_0065F610((int)arg1, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 550);
    }
}

/* @draft 0x005E0E9D ff7 func_005E0E9D */
void func_005E0E9D(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_0065F610((int)arg0->f30, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 558);
        func_0065F610((int)arg0, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 559);
    }
}

/* @draft 0x005E0ED7 ff7 func_005E0ED7 */
S_00428FFC_mC *func_005E0ED7(int arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 52, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 568);
    if (local_4i) {
        *(int *)local_4i = arg0;
        *(int *)((char *)local_4i + 12) = (int)arg1;
        local_4i->f30 = func_0065FA29((int)arg1, 12, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 573);
    }
    return local_4i;
}

/* @draft 0x005E0F30 ff7 func_005E0F30 */
S_00428FFC_mC *func_005E0F30(int arg0, S_0067D642_8 *arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_19Cn;
    int local_198f[50];
    u32 local_D0i;
    int local_CCh[51];

    if (!arg0) {
        func_005DFD78((int *)(int)local_CCh);
    } else {
        func_005DFE38(arg1, (int *)(int)local_CCh);
    }
    func_0067E2AB((int)D_008F52E8, arg2, (int)local_198f);
    local_19Cn = func_0067DF6E(arg1, (int *)(int)&local_D0i, (S_00428FFC_mC *)(int)local_198f);
    if (local_19Cn) {
        if (local_D0i >= 52) {
            local_19Cn->f30 = 0;
            if (*(int *)((char *)local_19Cn + 12) > 0) {
                local_19Cn->f30 = (S_00428FFC_mC *)((int)local_19Cn + 52);
            }
        } else {
            func_005E0E5D(0, local_19Cn);
            local_19Cn = 0;
        }
    }
    if (!arg0) {
        func_005DFDC1((int *)(int)local_CCh);
    } else {
        func_005DFE85(arg1, (int *)(int)local_CCh);
    }
    return local_19Cn;
}

/* @draft 0x005E1029 ff7 func_005E1029 */
void func_005E1029(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    S_00428FFC_mC *local_CCp;
    int local_C8d[50];

    if (arg0) {
        func_0067E2AB((int)D_008F52E8, arg1, (int)local_C8d);
        local_CCp = func_0067DB47(3, (S_00428FFC_mC *)(int)local_C8d);
        if (local_CCp) {
            func_0067DC95(52, (int)arg0, (S_0067DC95_10 *)local_CCp);
            if (*(int *)((char *)arg0 + 12) > 0) {
                func_0067DC95(*(int *)((char *)arg0 + 12) * 12, (int)arg0->f30, (S_0067DC95_10 *)local_CCp);
            }
            func_0067D601(local_CCp);
        }
    }
}

/* @draft 0x005E10C5 ff7 func_005E10C5 */
void func_005E10C5(S_005E10C5_8 *arg0, S_00428FFC_mC *arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg1 + 16); local_4i++) {
            arg0->f00 = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)arg1 + 20) + local_4i * 28 + 8);
            arg0->f04 = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)arg1 + 20) + local_4i * 28 + 12);
            arg0->f08 = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)arg1 + 20) + local_4i * 28 + 16);
            arg0++;
        }
    }
}

/* @draft 0x005E113C ff7 func_005E113C */
S_00428FFC_mC *func_005E113C(int arg0, int arg1, S_00428FFC_mC *arg2, S_005E113C_14 *arg3, S_00428FFC_mC *arg4, S_005DFD30_8 *arg5, S_00673C7E_8 *arg6, S_00428FFC_mC *arg7)
{
    S_00428FFC_mC *local_E4b;
    S_00428FFC_mC *local_E0p;
    S_00428FFC_mC *local_DCa;
    S_00428FFC_mC *local_D8l;
    int local_D4j[50];
    int local_Ch;
    S_00428FFC_mC *local_8g;
    S_00428FFC_mC *local_4i;

    if ((int)arg2 > 0) {
        local_8g = func_00691548((int)arg2);
    } else {
        local_8g = func_00691548((int)arg2 + 1);
    }
    if (local_8g) {
        local_4i = (S_00428FFC_mC *)*(int *)((char *)local_8g + 20);
        if ((int)arg2 > 0) {
            if (local_4i) {
                for (local_Ch = 0; local_Ch < (int)arg2; local_Ch++) {
                    local_4i->f00 = 0.0f;
                    local_4i->f04 = 0.0f;
                    *(int *)((char *)local_4i + 8) = (int)arg3->f00;
                    *(int *)((char *)local_4i + 12) = (int)arg3->f04;
                    *(int *)((char *)local_4i + 16) = (int)arg3->f08;
                    if ((int)arg3->f08 > 0) {
                        *(int *)((char *)local_4i + 24) = (int)func_0065FA29(1, 8, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 706);
                        if (*(int *)((char *)local_4i + 24)) {
                            local_DCa = (S_00428FFC_mC *)*(int *)((char *)local_4i + 24);
                            func_005E7271(local_Ch, arg7, (int)local_D4j);
                            local_D8l = func_00698728((S_0067D642_8 *)((int)arg6 + 64), 0, (S_00428FFC_mC *)(int)local_D4j);
                            *(int *)((char *)local_DCa + 4) = (int)func_005E74BD(arg5, (S_00428FFC_mC *)*(int *)((char *)arg4 + 24), arg7, local_D8l, 0, arg6, 0, func_00675C8B());
                        }
                    }
                    arg3++;
                    *(int *)&local_4i += 28;
                }
            }
        } else {
            local_4i->f00 = 0.0f;
            local_4i->f04 = 0.0f;
            *(int *)((char *)local_4i + 8) = -1;
            local_4i->f0C = 0.0f;
            local_4i->f10 = 1e-45f;
            *(int *)((char *)local_4i + 24) = (int)func_0065FA29(1, 8, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 737);
            if (*(int *)((char *)local_4i + 24)) {
                if (arg0) {
                    func_005E728C(arg1, arg7, (int)local_D4j);
                } else {
                    func_005E7271(0, arg7, (int)local_D4j);
                }
                local_E0p = func_00698728((S_0067D642_8 *)((int)arg6 + 64), 0, (S_00428FFC_mC *)(int)local_D4j);
                local_E4b = (S_00428FFC_mC *)*(int *)((char *)local_4i + 24);
                *(int *)((char *)local_E4b + 4) = (int)func_005E74BD(arg5, (S_00428FFC_mC *)*(int *)((char *)arg4 + 24), arg7, local_E0p, 0, arg6, 0, func_00675C8B());
            }
        }
        func_00692002(0, (int)local_8g, (int)arg6, (int)func_00675C8B());
    }
    return local_8g;
}

/* @draft 0x005E13B9 ff7 func_005E13B9 */
void func_005E13B9(S_00428FFC_mC *arg0, int arg1)
{
    func_0067E2AB((int)D_008F57A4, arg0, arg1);
}

/* @draft 0x005E13D3 ff7 func_005E13D3 */
void func_005E13D3(int arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    int local_C8d[50];

    func_005E13B9(arg2, (int)local_C8d);
    func_0067DFA0(arg0, (S_00428FFC_mC *)(int)local_C8d, arg1);
}

/* @draft 0x005E140A ff7 func_005E140A */
S_00428FFC_mC *func_005E140A(int arg0, int arg1, S_00428FFC_mC *arg2, S_005DFD30_8 *arg3, S_00673C7E_8 *arg4, S_00428FFC_mC *arg5)
{
    int local_1ACj;
    int local_1A8d;
    int local_1A4c;
    int local_1A0;
    int local_19Ch[50];
    int local_D4;
    S_00428FFC_mC *local_D0g;
    int local_CCh[51];

    if (!arg0) {
        func_005DFD78((int *)(int)local_CCh);
    } else {
        func_005DFE38((S_0067D642_8 *)((int)arg4 + 64), (int *)(int)local_CCh);
    }
    local_D0g = 0;
    if (arg2) {
        local_D0g = func_005E0259((S_00428FFC_mC *)(*(int *)((char *)arg2 + 28) + *(int *)((char *)arg2 + 40)), (S_00428FFC_mC *)*(int *)((char *)arg2 + 36));
        if (local_D0g) {
            if (*(int *)((char *)arg2 + 4)) {
                func_005E13B9(arg5, (int)local_19Ch);
                *(int *)local_D0g = (int)func_0067DF6E((S_0067D642_8 *)((int)arg4 + 64), (int *)(int)&local_1A0, (S_00428FFC_mC *)(int)local_19Ch);
            }
            if (*(int *)((char *)arg2 + 8)) {
                *(int *)((char *)local_D0g + 4) = (int)func_005E113C(0, 0, (S_00428FFC_mC *)*(int *)((char *)arg2 + 12), (S_005E113C_14 *)arg2->f30, arg2, arg3, arg4, arg5);
            }
            if (arg1 < *(int *)((char *)arg2 + 36) && arg1 < *(int *)((char *)arg2 + 36)) {
                func_00673D79(6, arg4);
                *(int *)((char *)*(int *)((char *)local_D0g + 28) + arg1 * 4) = (int)func_005E113C(1, arg1, 0, (S_005E113C_14 *)arg2->f30, arg2, arg3, arg4, arg5);
            }
            if (0) {
                if (*(int *)((char *)arg2 + 28) > 0) {
                    for (local_D4 = 0; local_D4 < *(int *)((char *)arg2 + 28); local_D4++) {
                        local_1A4c = local_D4;
                        *(int *)((char *)*(int *)((char *)local_D0g + 12) + local_1A4c * 4) = (int)func_005E837D(arg3->f08, local_1A4c, (S_0067D642_8 *)((int)arg4 + 64), arg5);
                    }
                }
                if (*(int *)((char *)arg2 + 40) > 0) {
                    for (local_D4 = 0; local_D4 < *(int *)((char *)arg2 + 40); local_D4++) {
                        local_1A8d = (int)arg2->f20 + local_D4;
                        local_1ACj = 1;
                        *(int *)((char *)*(int *)((char *)local_D0g + 12) + local_1A8d * 4) = (int)func_005E837D(arg3->f08, local_1A8d, (S_0067D642_8 *)((int)arg4 + 64), arg5);
                    }
                }
            } else {
                func_005E824E(arg3->f08, 0, (int *)*(int *)((char *)local_D0g + 12), (S_0067D642_8 *)((int)arg4 + 64), arg5);
            }
        }
    }
    if (!arg0) {
        func_005DFDC1((int *)(int)local_CCh);
    } else {
        func_005DFE85((S_0067D642_8 *)((int)arg4 + 64), (int *)(int)local_CCh);
    }
    return local_D0g;
}

/* @draft 0x005E16B9 ff7 func_005E16B9 */
void func_005E16B9(S_00428FFC_mC *arg0, S_005DFD30_8 *arg1, S_00673C7E_8 *arg2, int arg3)
{
    int local_194g[50];
    int local_CCh[51];

    if (arg0) {
        func_005DFE38((S_0067D642_8 *)((int)arg2 + 64), (int *)(int)local_CCh);
        sprintf((int)local_194g, (int)"LIMIT/%s", arg3);
        arg0->f10 = 2.2e-44f;
        *(int *)((char *)arg0 + 20) = (int)func_0065FA29(*(int *)((char *)arg0 + 16), 4, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 886);
        if (*(int *)((char *)arg0 + 20)) {
            func_005E824E(arg1->f08, 0, (int *)*(int *)((char *)arg0 + 20), (S_0067D642_8 *)((int)arg2 + 64), (S_00428FFC_mC *)(int)local_194g);
        }
        func_005DFE85((S_0067D642_8 *)((int)arg2 + 64), (int *)(int)local_CCh);
    }
}

/* @draft 0x005E176E ff7 func_005E176E */
void func_005E176E(S_00673C7E_8 *arg0)
{
    arg0->f00 |= 0x100000;
    arg0->f00 |= 0x2000;
    arg0->f00 |= 0x4000;
    arg0->f00 |= 0x800;
    arg0->f00 |= 0x2000000;
    *(int *)((char *)arg0 + 88) |= 1;
    *(int *)((char *)arg0 + 88) |= 2;
}

/* @draft 0x005E17D8 ff7 func_005E17D8 */
S_00428FFC_mC *func_005E17D8(int arg0, int arg1, S_005DFD30_8 *arg2, S_00673C7E_8 *arg3)
{
    S_00428FFC_mC *local_D4p;
    int local_D0;
    int local_CCl[50];
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    func_005E1956();
    func_00429982(arg0, 0, arg2, arg3);
    func_005E176E(arg3);
    sprintf((int)local_CCl, (int)"ENEMY%03d.DAT", arg1);
    if (D_00C30BB8[arg1]) {
        func_00673D79(D_00C30BB8[arg1], arg3);
    } else {
        func_00673D79(6, arg3);
    }
    if (D_00C30A40[arg1]) {
        arg2->f1C = 1;
    } else {
        arg2->f1C = 0;
    }
    if (arg1 == 319) {
        arg2->f20 = 1;
    } else {
        arg2->f20 = 0;
    }
    if (arg2->f28 || !arg2->f2C) {
        local_4i = func_005E3870(arg2, arg3, (S_00428FFC_mC *)(int)local_CCl);
    }
    if (arg2->f2C) {
        local_D0 = 0;
        local_D4p = func_005E0F30(0, (S_0067D642_8 *)((int)arg3 + 64), (S_00428FFC_mC *)(int)local_CCl);
        if (local_D4p) {
            func_005E0170((int *)local_4i);
            local_4i = func_005E140A(0, local_D0, local_D4p, arg2, arg3, (S_00428FFC_mC *)(int)local_CCl);
            func_005E0E5D(0, local_D4p);
        }
    }
    return local_4i;
}

/* @draft 0x005E1956 ff7 func_005E1956 */
void func_005E1956(void)
{
    D_00C30C05 = 4;
    D_00C30C06 = 4;
    D_00C30C7E = 4;
    D_00C30C7F = 4;
    D_00C30BCB = 4;
    D_00C30BD6 = 4;
    D_00C30C18 = 4;
    D_00C30C19 = 4;
    D_00C30C1A = 4;
    D_00C30C3D = 4;
    D_00C30BDE = 4;
    D_00C30BE8 = 4;
    D_00C30C37 = 4;
    D_00C30C38 = 4;
    D_00C30C42 = 1;
    D_00C30C5C = 4;
    D_00C30C8A = 4;
    D_00C30C92 = 4;
    D_00C30CB4 = 4;
    D_00C30CE0 = 4;
    D_00C30CE1 = 4;
    D_00C30CE2 = 4;
    D_00C30CF6 = 4;
    D_00C30D03 = 4;
    D_00C30D04 = 4;
    D_00C30AAB = 1;
    D_00C30ACA = 1;
    D_00C30B15 = 1;
    D_00C30B16 = 1;
    D_00C30B28 = 1;
    D_00C30B3F = 1;
    D_00C30B40 = 1;
    D_00C30B6C = 1;
}

/* @draft 0x005E1A42 ff7 func_005E1A42 */
S_00428FFC_mC *func_005E1A42(int arg0, int arg1, S_005DFD30_8 *arg2, S_00673C7E_8 *arg3, S_00428FFC_mC *arg4)
{
    S_00428FFC_mC *local_10i;
    int local_Cd;
    P_00BF7F60 *local_8e;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    func_00429982(arg0, 2, arg2, arg3);
    func_005E176E(arg3);
    if (arg2->f28 || !arg2->f2C) {
        local_4i = func_005E02E0(arg2, arg3, arg4);
    }
    if (arg2->f2C) {
        local_8e = func_006C1B4E(arg1);
        if (local_8e) {
            local_Cd = local_8e->f411 & 0xf;
        } else {
            local_Cd = 0;
        }
        local_10i = func_005E0F30(0, (S_0067D642_8 *)((int)arg3 + 64), arg4);
        if (local_10i) {
            func_005E0170((int *)local_4i);
            local_4i = func_005E140A(0, local_Cd, local_10i, arg2, arg3, arg4);
            func_005E0E5D(0, local_10i);
        }
    }
    return local_4i;
}

/* @draft 0x005E1B36 ff7 func_005E1B36 */
S_00428FFC_mC *func_005E1B36(int arg0, S_00428FFC_mC *arg1, S_005DFD30_8 *arg2, S_00673C7E_8 *arg3, S_00428FFC_mC *arg4)
{
    S_00428FFC_mC *local_1A8c;
    S_00428FFC_mC *local_1A4b;
    int local_1A0p[50];
    int local_D8j;
    S_00428FFC_mC *local_D4;
    int local_D0g;
    int local_CCh[51];

    func_005DFD78((int *)(int)local_CCh);
    local_1A4b = func_005E0F30(0, (S_0067D642_8 *)((int)arg3 + 64), arg4);
    if (local_1A4b) {
        local_D4 = func_0065FA29(1, 12, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 0x478);
        if (local_D4 && (*(int *)local_D4 = (int)arg1, func_005E13B9(arg4, (int)local_1A0p), *(int *)((char *)local_D4 + 4) = (int)func_0067DF6E((S_0067D642_8 *)((int)arg3 + 64), (int *)(int)&local_D0g, (S_00428FFC_mC *)(int)local_1A0p), (*(int *)((char *)local_D4 + 8) = (int)func_006742EC((S_00428FFC_mC *)*(int *)((char *)local_1A4b + 20), func_00675C8B())) != 0)) {
            for (local_D8j = 0; local_D8j < *(int *)((char *)local_1A4b + 20); local_D8j++) {
                func_005E7271(local_D8j, arg4, (int)local_1A0p);
                local_1A8c = func_00698728((S_0067D642_8 *)((int)arg3 + 64), 0, (S_00428FFC_mC *)(int)local_1A0p);
                if (local_1A8c) {
                    *(int *)((char *)*(int *)((char *)*(int *)((char *)local_D4 + 8) + 4) + local_D8j * 4) = (int)func_005E74BD(arg2, (S_00428FFC_mC *)*(int *)((char *)local_1A4b + 24), arg4, local_1A8c, 0, arg3, 0, func_00675C8B());
                }
            }
        }
        func_005E0E5D(!arg2->f2C, local_1A4b);
    }
    func_005DFDC1((int *)(int)local_CCh);
    return local_D4;
}

/* @draft 0x005E1D03 ff7 func_005E1D03 */
void func_005E1D03(void)
{
    S_00428FFC_mC *local_264l;
    int local_260k[50];
    int local_198g;
    S_00673C7E_8 *local_194f;
    int local_190g;
    int local_18C[17];
    int local_148d;
    int local_144a[51];
    S_005DFD30_8 *local_78j;
    int local_74l[29];

    func_005DFD78((int *)(int)local_144a);
    local_78j = (S_005DFD30_8 *)(int)local_18C;
    local_194f = (S_00673C7E_8 *)(int)local_74l;
    func_005DFD30(local_78j);
    func_00673C7E(local_194f);
    local_148d = 0;
    local_190g = 370;
    if (1) {
        local_148d = 243;
        local_190g = 244;
    }
    for (local_198g = local_148d; local_198g < local_190g; local_198g++) {
        sprintf((int)local_260k, (int)"CONVERTING ENEMY %d \n", local_198g);
        func_006648F0((char *)(int)local_260k);
        if (local_198g == 13 || (local_198g == 15 || (local_198g == 138 || (local_198g == 217 || local_198g == 243)))) {
            local_78j->f3C = 1;
        }
        local_264l = func_005E17D8(1, local_198g, local_78j, local_194f);
        local_78j->f3C = 0;
        func_005E0170((int *)local_264l);
    }
    func_005DFDC1((int *)(int)local_144a);
}

/* @draft 0x005E1E65 ff7 func_005E1E65 */
void func_005E1E65(void)
{
    int local_260m;
    S_00673C7E_8 *local_25Cn;
    int local_258h[17];
    S_00428FFC_mC *local_214h;
    int local_210e[50];
    int local_148c[51];
    S_005DFD30_8 *local_7Cp;
    int local_78j[29];
    S_00428FFC_mC *local_4i;

    func_005DFD78((int *)(int)local_148c);
    local_7Cp = (S_005DFD30_8 *)(int)local_258h;
    local_25Cn = (S_00673C7E_8 *)(int)local_78j;
    func_005DFD30(local_7Cp);
    func_00673C7E(local_25Cn);
    local_7Cp->f10 = 1;
    local_7Cp->f14 = 0;
    local_4i = (S_00428FFC_mC *)"FROG.DAT";
    sprintf((int)local_210e, (int)"CONVERTING PLAYER %s \n", (int)local_4i);
    func_006648F0((char *)(int)local_210e);
    local_214h = func_005E1A42(1, 0, local_7Cp, local_25Cn, local_4i);
    func_005E0170((int *)local_214h);
    local_7Cp->f10 = 0;
    local_7Cp->f14 = 0;
    for (local_260m = 0; local_260m < 17; local_260m++) {
        local_4i = (S_00428FFC_mC *)D_007B87B8[local_260m];
        sprintf((int)local_210e, (int)"CONVERTING PLAYER %s \n", (int)local_4i);
        func_006648F0((char *)(int)local_210e);
        local_214h = func_005E1A42(1, 0, local_7Cp, local_25Cn, local_4i);
        func_005E0170((int *)local_214h);
    }
    local_7Cp->f10 = 0;
    local_7Cp->f14 = 1;
    for (local_260m = 0; local_260m < 4; local_260m++) {
        local_4i = (S_00428FFC_mC *)D_007B7098[local_260m];
        sprintf((int)local_210e, (int)"CONVERTING PLAYER %s \n", (int)local_4i);
        func_006648F0((char *)(int)local_210e);
        local_214h = func_005E1A42(1, 0, local_7Cp, local_25Cn, local_4i);
        func_005E0170((int *)local_214h);
    }
    func_005DFDC1((int *)(int)local_148c);
}

/* @draft 0x005E2077 ff7 func_005E2077 */
void func_005E2077(void)
{
    int local_D4p[50];
    S_00428FFC_mC *local_Cd;
    S_00428FFC_mC *local_8e;
    S_00428FFC_mC *local_4i;

    local_Cd = D_0099F688;
    if (local_Cd) {
        local_4i = (S_00428FFC_mC *)*(int *)*(int *)local_Cd;
        func_005E2E70((S_00428FFC_mC *)*(int *)local_Cd);
        local_Cd->f00 = 0.0f;
        for (local_8e = 0; (int)local_8e < 90; (*(int *)&local_8e)++) {
            sprintf((int)local_D4p, (int)"CONVERTING STAGE %d \n", (int)local_8e);
            func_006648F0((char *)(int)local_D4p);
            func_00428D67(1, local_8e, (int *)local_Cd);
            func_005E2E70((S_00428FFC_mC *)*(int *)local_Cd);
            local_Cd->f00 = 0.0f;
        }
        func_00428D67(0, local_4i, (int *)local_Cd);
    }
}

/* @draft 0x005E2133 ff7 func_005E2133 */
void func_005E2133(void)
{
}

/* @draft 0x005E2138 ff7 func_005E2138 */
void func_005E2138(void)
{
    func_005E1D03();
    func_005E2147();
}

/* @draft 0x005E2147 ff7 func_005E2147 */
void func_005E2147(void)
{
    int local_198h;
    int local_194b[50];
    int local_CCh[51];

    func_005DFD78((int *)(int)local_CCh);
    sprintf((int)local_194b, (int)"RENAMING BATTLE FILES \n");
    func_006648F0((char *)(int)local_194b);
    local_198h = (int)D_008F58D8;
    func_005E222B(local_198h);
    local_198h = (int)D_008F58DC;
    func_005E222B(local_198h);
    local_198h = (int)D_008F58E0;
    func_005E222B(local_198h);
    local_198h = (int)D_008F58E8;
    func_005E222B(local_198h);
    local_198h = (int)D_008F58F0;
    func_005E222B(local_198h);
    local_198h = (int)D_008F58F8;
    func_005E222B(local_198h);
    func_005DFDC1((int *)(int)local_CCh);
}

/* @draft 0x005E222B ff7 func_005E222B */
void func_005E222B(int arg0)
{
    int local_198j;
    S_00428FFC_mC *local_194g;
    int local_190c[50];
    int local_C8d[50];

    local_194g = func_0068E2DC(0, (char *)arg0);
    if (local_194g) {
        for (local_198j = 0; local_198j < *(int *)local_194g; local_198j++) {
            func_005E2878(*(int *)((char *)local_194g + 4) + local_198j * 32, (int)local_190c);
            sprintf((int)local_C8d, (int)"RENAMING %s TO %s \n", *(int *)((char *)local_194g + 4) + local_198j * 32, (int)local_190c);
            func_006648F0((char *)(int)local_C8d);
            if (rename(*(int *)((char *)local_194g + 4) + local_198j * 32, (int)local_190c)) {
                sprintf((int)local_C8d, (int)"ERROR: RENAMING %s TO %s \n", *(int *)((char *)local_194g + 4) + local_198j * 32, (int)local_190c);
                func_006648F0((char *)(int)local_C8d);
            }
        }
        func_0068E0AA(local_194g);
    }
}

/* @draft 0x005E2366 ff7 func_005E2366 */
void func_005E2366(int arg0, S_005E2366_C *arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < arg0; local_4i++) {
        if (!local_4i) {
            arg1[local_4i].f04 = 0;
        } else {
            arg1[local_4i].f04 = arg1[local_4i - 1].f04 + arg1[local_4i - 1].f10;
        }
    }
}

#pragma intrinsic(strcmp, strlen)

/* One entry of a table of file names. */
struct FileNameEntry {
    /* 0x00 */ char *prefix;
    /* 0x04 */ int first_index;
    /* 0x08 */ int digit_count;
    /* 0x0C */ int digit_pos;
    /* 0x10 */ int count;
    /* 0x14 */ int match_whole;
};

/* WHAT IT DOES: Turns the name of a battle file into the short name of four letters and a terminator.
 * HOW: Finds the entry of the table whose name starts with the same four bytes, comparing the whole name
 *      without its extension where the entry asks for it. The digits of the name are added to the first
 *      number of the entry. The letters behind the dot give a second number, for T, P and W together with
 *      two digits. Both numbers are written as two letters each, in base 26. An extension that is not known
 *      is reported. The running numbers of the table are filled in the first time.
 * Entry: the number of entries, the table, the name, the buffer for the result. Exit: the buffer is
 *      written, or left alone when no entry fits. */
/* @implements 0x005E23D0 ff7 func_005E23D0 */
void func_005E23D0(int arg0, int arg1, int arg2, int arg3)
{
    char path[200];
    int matched;
    int count;
    int number;
    int extension;
    int figure;
    int place;
    int entry_index;
    int len;
    int pos;

    if (!((FileNameEntry *)arg1)[1].first_index) {
        func_005E2366(arg0, (S_005E2366_C *)arg1);
    }
    matched = 0;
    for (count = 0; count < arg0; count++) {
        if (*(int *)((FileNameEntry *)arg1)->prefix == *(int *)arg2) {
            if (((FileNameEntry *)arg1)->match_whole) {
                func_0067E201((S_00428FFC_mC *)arg2, (s8 *)path);
                if (!strcmp(((FileNameEntry *)arg1)->prefix, path)) {
                    matched = 1;
                    break;
                }
            } else {
                matched = 1;
                break;
            }
        }
        arg1 += sizeof(FileNameEntry);
    }
    if (matched) {
        entry_index = ((FileNameEntry *)arg1)->first_index;
        if (((FileNameEntry *)arg1)->digit_count > 0) {
            number = 0;
            for (count = 0; count < ((FileNameEntry *)arg1)->digit_count; count++) {
                figure = ((char *)arg2)[((FileNameEntry *)arg1)->digit_pos + ((FileNameEntry *)arg1)->digit_count - (count + 1)] - '0';
                if (!count) {
                    number = figure;
                    place = 10;
                } else {
                    number += figure * place;
                    place *= 10;
                }
            }
            entry_index += number;
        }
        extension = 0;
        pos = 0;
        len = strlen((char *)arg2);
        if (len > 0) {
            for (pos = len - 1; pos >= 0; pos--) {
                if (((char *)arg2)[pos] == '.') {
                    break;
                }
            }
        }
        switch (((char *)arg2)[pos + 1]) {
        case 'D':
            extension = 0;
            break;
        case 'B':
            extension = 1;
            break;
        case 'T':
            extension = 2;
            extension += (((char *)arg2)[pos + 2] - '0') * 10;
            extension += ((char *)arg2)[pos + 3] - '0';
            break;
        case 'P':
            extension = 12;
            extension += (((char *)arg2)[pos + 2] - '0') * 10;
            extension += ((char *)arg2)[pos + 3] - '0';
            break;
        case 'W':
            extension = 62;
            extension += (((char *)arg2)[pos + 2] - '0') * 10;
            extension += ((char *)arg2)[pos + 3] - '0';
            break;
        case 'A':
            extension = 78;
            break;
        default:
            sprintf(path, "ERROR: EXTENSION NOT SUPPORTED %s \n", arg2);
            func_006648F0(path);
        }
        ((char *)arg3)[0] = entry_index / 26 + 'A';
        ((char *)arg3)[1] = entry_index % 26 + 'A';
        ((char *)arg3)[2] = extension / 26 + 'A';
        ((char *)arg3)[3] = extension % 26 + 'A';
        ((char *)arg3)[4] = 0;
    }
}

#pragma function(strcmp, strlen)

/* @draft 0x005E2878 ff7 func_005E2878 */
void func_005E2878(int arg0, int arg1)
{
    func_005E288D(arg0, arg1);
}

/* @draft 0x005E288D ff7 func_005E288D */
void func_005E288D(int arg0, int arg1)
{
    func_005E23D0(23, (int)D_008F52F0, arg0, arg1);
}

/* @draft 0x005E28A9 ff7 func_005E28A9 */
void func_005E28A9(void)
{
}

/* @draft 0x005E28AE ff7 func_005E28AE */
void func_005E28AE(void)
{
    int local_CCp[50];
    int local_4i;

    local_4i = (int)"STAGE00.D";
    func_005E288D(local_4i, (int)local_CCp);
    local_4i = (int)"STAGE01.B";
    func_005E288D(local_4i, (int)local_CCp);
    local_4i = (int)"ENEMY000.D";
    func_005E288D(local_4i, (int)local_CCp);
    local_4i = (int)"ENEMY001.B";
    func_005E288D(local_4i, (int)local_CCp);
    local_4i = (int)"TIFA.B";
    func_005E288D(local_4i, (int)local_CCp);
    local_4i = (int)"BARRETT2.T00";
    func_005E288D(local_4i, (int)local_CCp);
    local_4i = (int)"BARRETT3.T01";
    func_005E288D(local_4i, (int)local_CCp);
}
