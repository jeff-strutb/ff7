#include "game.h"

/* @draft 0x0069EBC0 ff7 func_0069EBC0 */
void func_0069EBC0(S_0040AA70_m8 *arg0)
{
    if (arg0 && arg0->f2C0) {
        if (arg0->f2E4) {
            ((Com2_0 *)arg0->f2E4)->m2();
            arg0->f2E4 = 0;
        }
        if (arg0->f2E0) {
            ((Com2_0 *)arg0->f2E0)->m2();
            arg0->f2E0 = 0;
        }
        if (arg0->f2DC) {
            ((Com2_0 *)arg0->f2DC)->m2();
            arg0->f2DC = 0;
        }
    }
}

/* @draft 0x0069EC72 ff7 func_0069EC72 */
int func_0069EC72(S_0040AA70_m8 *arg0)
{
    int local_8a;
    int *local_4i;

    local_8a = 0;
    if (arg0 && (arg0->f984 && (arg0->f2C0 && func_006646C9(((Com0_2 *)arg0->f2C0)->m0((int)D_007AE150, (int)arg0 + 732), D_009088E8, 289)))) {
        local_4i = arg0->f2DC;
        if (local_4i) {
            local_8a = 1;
        }
    }
    return local_8a;
}

/* @draft 0x0069ECFA ff7 func_0069ECFA */
int func_0069ECFA(int arg0, int arg1, int *arg2, int *arg3, S_0040AA70_m8 *arg4)
{
    int *local_10i;
    int local_Cd;
    int *local_8e;
    int local_4i;

    local_Cd = 0;
    if (arg2 && (arg3 && arg4)) {
        local_8e = arg4->f2DC;
        local_10i = arg4->f2E0;
        if (local_8e && local_10i) {
            local_Cd = 1;
            local_4i = 0;
            if (arg0) {
                if (func_006646C9(((Com15_2 *)local_10i)->m15((int)arg2, local_4i), "C:\\lib\\src\\graphics\\dx_rend5.cpp", 322)) {
                } else {
                    local_Cd = 0;
                }
            }
            if (arg1) {
                local_Cd = 0;
                if (func_006646C9(((Com13_1 *)local_10i)->m13((int)arg3), "C:\\lib\\src\\graphics\\dx_rend5.cpp", 335)) {
                    local_Cd = 1;
                }
            }
        }
    }
    return local_Cd;
}

/* @draft 0x0069EDDB ff7 func_0069EDDB */
void func_0069EDDB(S_0069EDDB_8 *arg0)
{
    if (arg0) {
        func_0065FBC2(40, (int)arg0);
        arg0->f08 = 4;
        arg0->f20 = 8;
    }
}

/* @draft 0x0069EE08 ff7 func_0069EE08 */
void func_0069EE08(int *arg0)
{
    if (arg0) {
        func_0065F610(arg0[9], "C:\\lib\\src\\graphics\\dx_rend5.cpp", 365);
        func_0065F610(arg0[6], "C:\\lib\\src\\graphics\\dx_rend5.cpp", 366);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 367);
    }
}

/* @draft 0x0069EE5B ff7 func_0069EE5B */
S_005F42BB_m4 *func_0069EE5B(void)
{
    S_005F42BB_m4 *local_4i;

    local_4i = func_0065F871(40, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 375);
    if (local_4i) {
        func_0069EDDB((S_0069EDDB_8 *)local_4i);
    }
    return local_4i;
}

/* @draft 0x0069EE8F ff7 func_0069EE8F */
int *func_0069EE8F(int arg0, S_0069F135_14 *arg1)
{
    S_0069EE8F_m34 *local_34k;
    int local_30;
    int local_2Cl;
    S_00428FFC_mC *local_28f;
    S_0069F135_10 *local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    S_0069F52E_C *local_10n;
    int local_Cj;
    int local_8h;
    int *local_4i;

    local_8h = 1;
    local_4i = 0;
    if (arg1) {
        local_4i = (int *)func_0069EE5B();
        if (local_4i) {
            local_Cj = 0;
            local_10n = 0;
            local_24d = 0;
            if (arg1->f34 > 0) {
                if (arg0 < arg1->f34) {
                    local_24d = (S_0069F135_10 *)(arg1->f6C + arg0 * 56);
                    local_20e = local_24d->f10;
                    local_1Ce = local_24d->f08;
                    local_18c = local_24d->f0C;
                    local_14a = local_24d->f04;
                    if (arg1->f68) {
                        local_10n = (S_0069F52E_C *)((int)arg1->f68 + arg0 * 100);
                    } else {
                        local_10n = 0;
                    }
                } else {
                    local_Cj = 1;
                }
            } else {
                local_20e = arg1->f0C;
                local_1Ce = arg1->f24;
                local_18c = 0;
                local_14a = 0;
                local_10n = arg1->f68;
            }
            if (!local_Cj) {
                local_4i[1] = func_0069F565(arg1);
                local_4i[2] = 4;
                switch (arg1->f08) {
                case 0:
                    local_4i[3] = 1;
                    break;
                case 1:
                    local_4i[3] = 2;
                    break;
                case 2:
                    local_4i[3] = 3;
                    break;
                default:
                    local_4i[3] = 1;
                }
                local_4i[5] = local_20e;
                local_4i[9] = (int)func_0065FA29(local_4i[5] + 1, local_4i[1], "C:\\lib\\src\\graphics\\dx_rend5.cpp", 470);
                local_28f = (S_00428FFC_mC *)local_4i[9];
                local_4i[4] = (int)local_28f + 31 & ~0x1f;
                local_4i[7] = local_1Ce * 3;
                local_4i[6] = (int)func_0065FA29(local_4i[7], 2, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 482);
                if (local_4i[4] && local_4i[6]) {
                    func_0069F135((S_0069F135_m28 *)local_4i[4], local_10n, local_24d, arg1);
                    local_30 = 0;
                    for (local_2Cl = local_14a; local_2Cl < local_14a + local_1Ce; local_2Cl++) {
                        local_34k = (S_0069EE8F_m34 *)(arg1->f5C + local_2Cl * 24);
                        *(s16 *)((char *)local_4i[6] + local_30 * 2) = local_34k->f02;
                        *(s16 *)((char *)local_4i[6] + local_30 * 2 + 2) = local_34k->f04;
                        *(s16 *)((char *)local_4i[6] + local_30 * 2 + 4) = local_34k->f06;
                        local_30 += 3;
                    }
                    local_8h = 0;
                }
            }
            if (local_8h) {
                func_0069EE08(local_4i);
                local_4i = 0;
            }
        }
    }
    return local_4i;
}

/* @draft 0x0069F135 ff7 func_0069F135 */
S_0069F135_m28 *func_0069F135(S_0069F135_m28 *arg0, S_0069F52E_C *arg1, S_0069F135_10 *arg2, S_0069F135_14 *arg3)
{
    S_0069F135_m28 *local_28k;
    float local_24i;
    S_0069F135_m28 *local_20f;
    S_0069F135_m28 *local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_18e = 0;
    if (arg2) {
        local_10a = arg2->f10;
        local_Ci = arg2->f0C;
        local_4i = arg2->f2C;
        local_8h = local_4i;
        local_18e = arg2->f30;
    } else {
        local_10a = arg3->f0C;
        local_Ci = 0;
        local_4i = 0;
        local_8h = local_4i;
        local_18e = arg3->f18 > 0;
    }
    switch (arg3->f08) {
    case 0:
        local_1Cg = arg0;
        for (local_14c = local_Ci; local_14c < local_Ci + local_10a; local_14c++) {
            *(int *)local_1Cg = (int)arg3->f40[local_14c].f00;
            *(int *)((char *)local_1Cg + 4) = (int)arg3->f40[local_14c].f04;
            *(int *)((char *)local_1Cg + 8) = (int)arg3->f40[local_14c].f08;
            if (arg3->f10 > 0) {
                *(int *)((char *)local_1Cg + 12) = (int)arg3->f44[local_14c].f00;
                local_1Cg->f10 = arg3->f44[local_14c].f04;
                local_1Cg->f14 = arg3->f44[local_14c].f08;
            } else {
                local_1Cg->f0C = 1.0f;
                local_1Cg->f10 = 0;
                local_1Cg->f14 = 0;
            }
            if (local_18e && local_8h < arg3->f18) {
                *(int *)((char *)local_1Cg + 24) = (int)arg3->f4C[local_8h].f00;
                *(int *)((char *)local_1Cg + 28) = (int)arg3->f4C[local_8h].f04;
            } else {
                local_1Cg->f18 = 0.0f;
                local_1Cg->f1C = 0.0f;
            }
            local_1Cg++;
            local_8h++;
        }
        arg0 = local_1Cg;
        break;
    case 1:
        local_20f = arg0;
        for (local_14c = local_Ci; local_14c < local_Ci + local_10a; local_14c++) {
            *(int *)local_20f = (int)arg3->f40[local_14c].f00;
            *(int *)((char *)local_20f + 4) = (int)arg3->f40[local_14c].f04;
            *(int *)((char *)local_20f + 8) = (int)arg3->f40[local_14c].f08;
            local_20f->f0C = 0.0f;
            local_20f->f10 = (S_00428FFC_mC *)arg3->f50[local_14c];
            func_0069F52E((int *)((int)local_20f + 16), arg1);
            local_20f->f14 = -0x1000000;
            if (local_18e > 0 && local_8h < arg3->f18) {
                *(int *)((char *)local_20f + 24) = (int)arg3->f4C[local_8h].f00;
                *(int *)((char *)local_20f + 28) = (int)arg3->f4C[local_8h].f04;
            } else {
                local_20f->f18 = 0.0f;
                local_20f->f1C = 0.0f;
            }
            local_20f++;
            local_8h++;
        }
        arg0 = local_20f;
        break;
    case 2:
        local_28k = arg0;
        for (local_14c = local_Ci; local_14c < local_Ci + local_10a; local_14c++) {
            *(int *)local_28k = (int)arg3->f40[local_14c].f00;
            *(int *)((char *)local_28k + 4) = (int)arg3->f40[local_14c].f04;
            *(int *)((char *)local_28k + 8) = (int)arg3->f40[local_14c].f08;
            local_24i = 1.0f;
            local_28k->f0C = 1.0f / local_24i;
            local_28k->f10 = (S_00428FFC_mC *)arg3->f50[local_14c];
            func_0069F52E((int *)((int)local_28k + 16), arg1);
            local_28k->f14 = -0x1000000;
            if (local_18e > 0 && local_8h < arg3->f18) {
                *(int *)((char *)local_28k + 24) = (int)arg3->f4C[local_8h].f00;
                *(int *)((char *)local_28k + 28) = (int)arg3->f4C[local_8h].f04;
            } else {
                local_28k->f18 = 0.0f;
                local_28k->f1C = 0.0f;
            }
            local_28k++;
            local_8h++;
        }
        arg0 = local_28k;
    }
    return arg0;
}

/* @draft 0x0069F52E ff7 func_0069F52E */
void func_0069F52E(int *arg0, S_0069F52E_C *arg1)
{
    int local_4i[1];

    if (arg1 && arg1->f08 & 0x400) {
        local_4i[0] = *arg0;
        *(u8 *)((char *)local_4i + 3) = arg1->f5C;
        *arg0 = local_4i[0];
    }
}

/* @draft 0x0069F565 ff7 func_0069F565 */
int func_0069F565(S_0069F135_14 *arg0)
{
    return func_0069F579(arg0->f08);
}

/* @draft 0x0069F579 ff7 func_0069F579 */
int func_0069F579(int arg0)
{
    int local_4i;

    switch (arg0) {
    case 0:
        local_4i = 32;
        break;
    case 1:
        local_4i = 32;
        break;
    case 2:
        local_4i = 32;
        break;
    default:
        local_4i = 32;
    }
    return local_4i;
}

/* @draft 0x0069F5C2 ff7 func_0069F5C2 */
int func_0069F5C2(S_0069F5C2_8 *arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0) {
        arg0->f50 = func_0065FA29(arg0->f10, 4, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 537);
        if (arg0->f50) {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x0069F60B ff7 func_0069F60B */
int func_0069F60B(int arg0, int arg1, int arg2, int arg3, S_0069F135_14 *arg4, S_0069F60B_1C *arg5, int arg6)
{
    int local_4i;

    local_4i = 0;
    if (arg4) {
        if (arg5->f50) {
            arg5->f50[arg0] = (int)func_0069EE8F(arg0, arg4);
            if (arg5->f50[arg0]) {
                local_4i = 1;
            } else {
                local_4i = 0;
            }
        }
    } else {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0069F670 ff7 func_0069F670 */
void func_0069F670(S_0069F670_8 *arg0, S_0069F670_C *arg1)
{
    S_0069F670_m38 *local_38j;
    S_0069F670_m34 *local_34h;
    int local_30i;
    S_0069F670_m2C *local_2Ci;
    int local_28g;
    int local_24d;
    S_0069F670_m38 *local_20e;
    S_0069F670_m34 *local_1Cf;
    int local_18p;
    S_0069F670_m2C *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int *local_4i;

    local_4i = arg1->f2E0;
    if (arg0 && local_4i) {
        local_8h = arg0->f0C;
        if (local_8h & ~0x20402) {
            if (local_8h & 1) {
                if (arg0->f08 & 1) {
                    local_10n = 2;
                } else {
                    local_10n = 3;
                }
                ((Com23_2 *)local_4i)->m23(8, local_10n);
            }
            if (local_8h & 2) {
                local_20e = arg0->f14;
                if (local_20e && arg0->f08 & 2) {
                    local_1Cf = local_20e->f84;
                    local_18p = local_20e->f7C;
                    local_14a = local_20e->f8C;
                    if (local_14a) {
                        if (local_14a->f1C) {
                            if (local_14a->f20[local_20e->f88] & 1) {
                                local_Cj = 1;
                            } else {
                                local_Cj = 0;
                            }
                        } else if (local_1Cf->f08) {
                            local_Cj = 1;
                        } else {
                            local_Cj = 0;
                        }
                    } else if (local_1Cf->f08) {
                        local_Cj = 1;
                    } else {
                        local_Cj = 0;
                    }
                    ((Com23_2 *)local_4i)->m23(41, local_Cj);
                } else {
                    ((Com23_2 *)local_4i)->m23(41, 0);
                    local_18p = 0;
                }
                ((Com23_2 *)local_4i)->m23(1, local_18p);
            }
            if (local_8h & 0x200) {
                if (arg0->f08 & 0x200) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                ((Com23_2 *)local_4i)->m23(26, local_Cj);
            }
            if (local_8h & 4) {
                if (arg0->f08 & 4) {
                    if (arg1) {
                        if (arg1->f988) {
                            local_10n = 1;
                        } else {
                            local_10n = 2;
                        }
                    } else {
                        local_10n = 1;
                    }
                } else {
                    local_10n = 1;
                }
                ((Com23_2 *)local_4i)->m23(17, local_10n);
                ((Com23_2 *)local_4i)->m23(18, local_10n);
            }
            if (local_8h & 8) {
                if (arg0->f08 & 8) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                ((Com23_2 *)local_4i)->m23(4, local_Cj);
            }
            if (local_8h & 0x4000) {
                if (arg0->f08 & 0x4000) {
                    local_10n = 1;
                    ((Com23_2 *)local_4i)->m23(22, local_10n);
                } else if (local_8h & 0x2000) {
                    if (arg0->f08 & 0x2000) {
                        local_10n = 2;
                    } else {
                        local_10n = 3;
                    }
                    ((Com23_2 *)local_4i)->m23(22, local_10n);
                }
            } else if (local_8h & 0x2000) {
                if (arg0->f08 & 0x2000) {
                    local_10n = 2;
                } else {
                    local_10n = 3;
                }
                ((Com23_2 *)local_4i)->m23(22, local_10n);
            }
            if (local_8h & 0x8000) {
                if (arg0->f08 & 0x8000) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                ((Com23_2 *)local_4i)->m23(7, local_Cj);
                ((Com23_2 *)local_4i)->m23(23, 4);
            }
            if (local_8h & 0x10000) {
                if (arg0->f08 & 0x10000) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                ((Com23_2 *)local_4i)->m23(14, local_Cj);
            }
            if (local_8h & 0x100) {
                if (arg0->f08 & 0x100) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                ((Com23_2 *)local_4i)->m23(41, local_Cj);
            }
            if (local_8h & 0x400) {
                if (arg0->f08 & 0x400) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                if (arg1->f94C) {
                    ((Com23_2 *)local_4i)->m23(27, local_Cj);
                } else {
                    ((Com23_2 *)local_4i)->m23(27, local_Cj);
                }
                if (local_Cj) {
                    if (arg1->f93C) {
                        local_10n = arg1->f940->f34;
                        ((Com23_2 *)local_4i)->m23(19, local_10n);
                        local_10n = arg1->f940->f38;
                        ((Com23_2 *)local_4i)->m23(20, local_10n);
                    } else {
                        local_10n = arg0->f34;
                        ((Com23_2 *)local_4i)->m23(19, local_10n);
                        local_10n = arg0->f38;
                        ((Com23_2 *)local_4i)->m23(20, local_10n);
                    }
                } else {
                    local_10n = 2;
                    ((Com23_2 *)local_4i)->m23(19, local_10n);
                    local_10n = 1;
                    ((Com23_2 *)local_4i)->m23(20, local_10n);
                }
            }
            if (local_8h & 0x10) {
                if (arg0->f08 & 0x10) {
                    local_10n = 2;
                } else {
                    local_10n = 2;
                }
                ((Com23_2 *)local_4i)->m23(21, local_10n);
            }
            if (local_8h & 0x800) {
                if (arg0->f08 & 0x800) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                ((Com23_2 *)local_4i)->m23(15, local_Cj);
                if (local_Cj) {
                    local_10n = 5;
                    local_24d = arg0->f40;
                    ((Com23_2 *)local_4i)->m23(25, local_10n);
                    ((Com23_2 *)local_4i)->m23(24, local_24d);
                } else {
                    local_10n = 8;
                    ((Com23_2 *)local_4i)->m23(25, local_10n);
                    ((Com23_2 *)local_4i)->m23(24, arg0->f40);
                }
            }
            if (local_8h & 0x1000) {
                if (arg0->f08 & 0x1000) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                ((Com23_2 *)local_4i)->m23(2, local_Cj);
            }
            if (local_8h & 0x100000) {
                if (arg0->f08 & 0x100000) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                ((Com23_2 *)local_4i)->m23(28, local_Cj);
            }
            if (local_8h & 0x40000) {
                if (arg0->f08 & 0x40000) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                ((Com23_2 *)local_4i)->m23(29, local_Cj);
            }
            if (local_8h & 0x20000) {
                if (arg0->f08 & 0x20000 && !arg1->f92C) {
                    local_10n = arg0->f24;
                } else {
                    local_10n = 1;
                }
                ((Com23_2 *)local_4i)->m23(9, local_10n);
            }
            if (local_8h & 0x80000) {
                local_28g = arg0->f28;
                if (arg0->f30 && arg0->f08 & 0x80000) {
                    ((Com25_2 *)local_4i)->m25(1, *arg0->f30);
                    ((Com25_2 *)local_4i)->m25(2, local_28g);
                } else {
                    ((Com25_2 *)local_4i)->m25(1, 0);
                    ((Com25_2 *)local_4i)->m25(2, local_28g);
                }
            }
            if (local_8h & 0x20) {
                if (arg0->f08 & 0x20) {
                    ((Com23_2 *)local_4i)->m23(5, 1);
                } else {
                    ((Com23_2 *)local_4i)->m23(5, 0);
                }
            }
            if (local_8h & 0x40) {
                if (arg0->f08 & 0x40) {
                    ((Com23_2 *)local_4i)->m23(6, 1);
                } else {
                    ((Com23_2 *)local_4i)->m23(6, 0);
                }
            }
        } else {
            if (local_8h & ~0x20002 && local_8h & 0x400) {
                if (arg0->f08 & 0x400) {
                    local_Cj = 1;
                } else {
                    local_Cj = 0;
                }
                if (arg1->f94C) {
                    ((Com23_2 *)local_4i)->m23(27, local_Cj);
                } else {
                    ((Com23_2 *)local_4i)->m23(27, local_Cj);
                }
                if (local_Cj) {
                    if (arg1->f93C) {
                        local_10n = arg1->f940->f34;
                        ((Com23_2 *)local_4i)->m23(19, local_10n);
                        local_10n = arg1->f940->f38;
                        ((Com23_2 *)local_4i)->m23(20, local_10n);
                    } else {
                        local_10n = arg0->f34;
                        ((Com23_2 *)local_4i)->m23(19, local_10n);
                        local_10n = arg0->f38;
                        ((Com23_2 *)local_4i)->m23(20, local_10n);
                    }
                } else {
                    local_10n = 2;
                    ((Com23_2 *)local_4i)->m23(19, local_10n);
                    local_10n = 1;
                    ((Com23_2 *)local_4i)->m23(20, local_10n);
                }
            }
            if (local_8h & 2) {
                local_38j = arg0->f14;
                if (local_38j && arg0->f08 & 2) {
                    local_34h = local_38j->f84;
                    local_30i = local_38j->f7C;
                    local_2Ci = local_38j->f8C;
                    if (local_2Ci) {
                        if (local_2Ci->f1C) {
                            if (local_2Ci->f20[local_38j->f88] & 1) {
                                local_Cj = 1;
                            } else {
                                local_Cj = 0;
                            }
                        } else if (local_34h->f08) {
                            local_Cj = 1;
                        } else {
                            local_Cj = 0;
                        }
                    } else if (local_34h->f08) {
                        local_Cj = 1;
                    } else {
                        local_Cj = 0;
                    }
                    ((Com23_2 *)local_4i)->m23(41, local_Cj);
                } else {
                    ((Com23_2 *)local_4i)->m23(41, 0);
                    local_30i = 0;
                }
                ((Com23_2 *)local_4i)->m23(1, local_30i);
            }
            if (local_8h & 0x20000) {
                if (arg0->f08 & 0x20000 && !arg1->f92C) {
                    local_10n = arg0->f24;
                } else {
                    local_10n = 1;
                }
                ((Com23_2 *)local_4i)->m23(9, local_10n);
            }
        }
    }
}

/* @draft 0x006A00DC ff7 func_006A00DC */
void func_006A00DC(int arg0, int arg1)
{
    D_00DA4348++;
}

/* WHAT IT DOES: draws the objects of a layer from their vertex and index buffers.
 * HOW: The walk is the one of func_0069D377: arg0 0 draws the parts whose texture flags have none
 *      of the bits 0x410, arg0 1 the parts that have one. A texture whose surface reports itself
 *      lost is restored through func_00687155 first. The view and projection matrices of the
 *      object are set, then each part is drawn, once for each place in the list when the object
 *      has one. The second kind of place brings its own vertices or changes, which func_00671105
 *      writes in. A draw answered with 0x8876021C is counted by func_006A00DC and tried again; any
 *      other error is reported through func_006646C9 and ends the loop. The line that writes the
 *      count of the repeats is switched off.
 * Entry: arg0 the pass, 0 or 1. arg1 the layer. arg2 the graphics record; f2E0 is its device.
 * Exit: the parts of the pass are drawn. */
/* @implements 0x006A00EE ff7 func_006A00EE */
void func_006A00EE(int arg0, S_00428FFC_mC *arg1, S_0040AA70_m8 *arg2)
{
    int local_12Ca[50];
    int local_64j;
    int local_60j;
    S_0066585A_18 *local_5Cj;
    S_00428FFC_mC *local_58h;
    int local_54h;
    int local_50e;
    int local_4Ch;
    S_006A00EE_m48 *local_48f;
    int local_44c;
    S_00428FFC_mC *local_40;
    int local_3Ch;
    int *local_38d;
    int local_34b;
    int local_30c;
    int local_2Cf;
    S_006A00EE_m28 *local_28p;
    int local_24a;
    S_00428FFC_mC *local_20a;
    int local_1Ca;
    S_006A00EE_m18 *local_18n;
    int *local_14o;
    S_006A00EE_m10 *local_10l;
    S_006A00EE_mC *local_Ck;
    int local_8i;
    S_006A00EE_m4 *local_4i;

    local_8i = 0;
    local_14o = arg2->f2E0;
    if (arg1 && (arg2 && local_14o)) {
        local_10l = (S_006A00EE_m10 *)*(int *)((char *)arg1 + 12);
        while (local_10l) {
            local_4i = local_10l->f04;
            if (local_4i && local_4i->f00) {
                local_18n = local_4i->f40;
                local_28p = (S_006A00EE_m28 *)((int)local_4i + 20);
                local_1Ca = 0;
                if (local_28p->f00) {
                    local_1Ca = 1;
                    if (*local_28p->f14 == local_28p->f0C) {
                        local_24a = 1;
                    } else {
                        local_24a = 0;
                    }
                }
                local_20a = local_4i->f34;
                local_34b = 0;
                local_38d = local_4i->f44;
                if (local_38d && *local_38d & 2) {
                    local_34b = 1;
                }
                func_0066070A(18, local_34b, arg2);
                local_30c = 0;
                if (local_4i->f30) {
                    local_30c = local_4i->f30->f6C;
                }
                for (local_2Cf = 0; local_2Cf < local_4i->f10; local_2Cf++) {
                    if (local_20a) {
                        switch (arg0) {
                        case 0:
                            local_3Ch = !(*(int *)((char *)local_20a + 8) & 0x410);
                            break;
                        case 1:
                            local_3Ch = *(int *)((char *)local_20a + 8) & 0x410;
                            break;
                        default:
                            local_3Ch = 0;
                        }
                    } else {
                        local_3Ch = 1;
                    }
                    if (local_3Ch) {
                        if (local_20a) {
                            local_40 = (S_00428FFC_mC *)*(int *)((char *)local_20a + 20);
                            if (local_40 && *(int *)((char *)local_40 + 8)) {
                                local_44c = ((Com24_0 *)*(int *)((char *)local_40 + 8))->m24();
                                if (local_44c == -0x7789fe3e) {
                                    *(int *)((char *)local_20a + 20) = (int)func_00687155(local_40);
                                    if (!*(int *)((char *)local_20a + 20)) {
                                        break;
                                    }
                                }
                            }
                        }
                        func_00660816((int)local_20a, arg2);
                        if (local_18n) {
                            if (local_18n->f24) {
                                ((Com26_2 *)local_14o)->m26(2, local_18n->f18);
                            }
                            if (local_18n->f28) {
                                ((Com26_2 *)local_14o)->m26(3, local_18n->f1C);
                            }
                        }
                        if (local_1Ca) {
                            if (local_24a) {
                                local_48f = local_28p->f10;
                                if (local_48f) {
                                    switch (local_48f->f04) {
                                    case 0:
                                        do {
                                            switch (local_28p->f08) {
                                            case 0:
                                                local_4Ch = 0;
                                                break;
                                            case 1:
                                                local_4Ch = (int)local_48f + 12;
                                                break;
                                            case 2:
                                                func_0066C6AB((int)local_48f + 12, (int)arg2->f2FC, (int)D_009088A8);
                                                local_4Ch = (int)D_009088A8;
                                                break;
                                            default:
                                                local_4Ch = 0;
                                            }
                                            if (local_4Ch && (local_18n && local_18n->f20)) {
                                                ((Com26_2 *)local_14o)->m26(1, local_4Ch);
                                            }
                                            if (local_4i->f50) {
                                                local_Ck = (S_006A00EE_mC *)local_4i->f50[local_2Cf];
                                                if (local_Ck) {
                                                    if (!local_4i->f04) {
                                                        local_Ck->f20 |= 4;
                                                    } else {
                                                        local_Ck->f20 &= ~0x4;
                                                    }
                                                    do {
                                                        local_50e = ((Com30_7 *)local_14o)->m30(local_Ck->f08, local_Ck->f0C, (int)local_Ck->f10, local_Ck->f14, local_Ck->f18, local_Ck->f1C, local_Ck->f20);
                                                        switch (local_50e) {
                                                        case 0:
                                                            break;
                                                        case -0x7789fde4:
                                                            func_006A00DC(1, (int)arg2);
                                                            break;
                                                        default:
                                                            func_006646C9(local_50e, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 0x5c8);
                                                            local_50e = 0;
                                                        }
                                                    } while (local_50e);
                                                }
                                            }
                                            local_48f = local_48f->f00;
                                        } while (local_48f);
                                        break;
                                    case 2:
                                        do {
                                            switch (local_28p->f08) {
                                            case 0:
                                                local_54h = 0;
                                                break;
                                            case 1:
                                                local_54h = (int)local_48f + 12;
                                                break;
                                            case 2:
                                                func_0066C6AB((int)local_48f + 12, (int)arg2->f2FC, (int)D_009088A8);
                                                local_54h = (int)D_009088A8;
                                                break;
                                            default:
                                                local_54h = 0;
                                            }
                                            if (local_54h && (local_18n && local_18n->f20)) {
                                                ((Com26_2 *)local_14o)->m26(1, local_54h);
                                            }
                                            if (local_4i->f50) {
                                                local_Ck = (S_006A00EE_mC *)local_4i->f50[local_2Cf];
                                                if (local_Ck) {
                                                    local_5Cj = local_48f->f08;
                                                    if (local_5Cj->f04 == 17) {
                                                        local_58h = local_5Cj->f7C;
                                                    } else {
                                                        func_00671105(0, local_20a, local_5Cj);
                                                        local_58h = local_Ck->f10;
                                                    }
                                                    if (!local_4i->f04) {
                                                        local_Ck->f20 |= 4;
                                                    } else {
                                                        local_Ck->f20 &= ~0x4;
                                                    }
                                                    do {
                                                        local_60j = ((Com30_7 *)local_14o)->m30(local_Ck->f08, local_Ck->f0C, (int)local_58h, local_Ck->f14, local_Ck->f18, local_Ck->f1C, local_Ck->f20);
                                                        switch (local_60j) {
                                                        case 0:
                                                            break;
                                                        case -0x7789fde4:
                                                            func_006A00DC(1, (int)arg2);
                                                            break;
                                                        default:
                                                            func_006646C9(local_60j, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 0x64f);
                                                            local_60j = 0;
                                                        }
                                                    } while (local_60j);
                                                }
                                            }
                                            local_48f = local_48f->f00;
                                        } while (local_48f);
                                    }
                                }
                            }
                        } else if (local_4i->f50) {
                            local_Ck = (S_006A00EE_mC *)local_4i->f50[local_2Cf];
                            if (local_Ck) {
                                if (local_18n && local_18n->f20) {
                                    ((Com26_2 *)local_14o)->m26(1, local_18n->f14);
                                }
                                if (!local_4i->f04) {
                                    local_Ck->f20 |= 4;
                                } else {
                                    local_Ck->f20 &= ~0x4;
                                }
                                do {
                                    local_64j = ((Com30_7 *)local_14o)->m30(local_Ck->f08, local_Ck->f0C, (int)local_Ck->f10, local_Ck->f14, local_Ck->f18, local_Ck->f1C, local_Ck->f20);
                                    switch (local_64j) {
                                    case 0:
                                        break;
                                    case -0x7789fde4:
                                        func_006A00DC(1, (int)arg2);
                                        break;
                                    default:
                                        func_006646C9(local_64j, "C:\\lib\\src\\graphics\\dx_rend5.cpp", 0x6c8);
                                        local_64j = 0;
                                    }
                                } while (local_64j);
                            }
                        }
                    }
                    if (local_20a) {
                        *(int *)&local_20a += 100;
                    }
                    if (local_30c) {
                        local_30c += 56;
                    }
                }
            }
            local_10l = local_10l->f00;
        }
    }
    if (0) {
        sprintf((int)local_12Ca, (int)"ASYNC COUNT %d \n", D_00DA4348);
        func_006648F0((char *)(int)local_12Ca);
        D_00DA4348 = 0;
    }
}
