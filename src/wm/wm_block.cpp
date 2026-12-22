#include "game.h"

/* @draft 0x00746180 ff7 func_00746180 */
void func_00746180(u8 *arg0, u8 *arg1)
{
    u32 local_20k;
    u8 *local_1Cl;
    int local_18g;
    u32 local_14e;
    int local_10c;
    int local_Ch;
    int local_8g;
    u8 *local_4i;

    local_Ch = 0;
    local_14e = (int)arg0 + *(int *)arg0 + 3;
    arg0 += 4;
    local_1Cl = arg1;
    while (1) {
        if (!local_Ch) {
            local_Ch = 8;
            if ((int)arg0 >= local_14e) {
                break;
            }
            local_8g = *arg0;
            arg0++;
        }
        if (local_8g & 1) {
            if ((int)arg0 >= local_14e) {
                break;
            }
            *arg1 = *arg0;
            arg1++;
            arg0++;
        } else {
            if ((int)arg0 >= local_14e) {
                break;
            }
            local_18g = *arg0;
            arg0++;
            local_10c = *arg0;
            arg0++;
            local_18g |= (local_10c & 0xf0) * 16;
            local_20k = (int)arg1 + (local_10c & 0xf) + 3;
            local_4i = (u8 *)((int)arg1 - ((int)arg1 - (int)local_1Cl - (local_18g - 0xfee) & 0xfff));
            while ((u32)(int)local_4i < (int)local_1Cl) {
                *arg1 = 0;
                arg1++;
                local_4i++;
            }
            while ((int)arg1 < local_20k) {
                *arg1 = *local_4i;
                arg1++;
                local_4i++;
            }
        }
        local_8g >>= 1;
        local_Ch--;
    }
}

/* @draft 0x007462F4 ff7 func_007462F4 */
void func_007462F4(S_007480BC_mEC *arg0, S_007462F4_C *arg1, s16 *arg2, s16 *arg3)
{
    if (arg2) {
        *arg2 = arg0->f00 >> 13;
        if (*arg2 < 0) {
            *arg2 += 36;
        } else if (*arg2 >= 36) {
            *arg2 -= 36;
        }
    }
    if (arg3) {
        *arg3 = arg0->f08 >> 13;
        if (*arg3 < 0) {
            *arg3 += 28;
        } else if (*arg3 >= 28) {
            *arg3 -= 28;
        }
    }
    if (arg1) {
        arg1->f00 = arg0->f00 & 0x1fff;
        arg1->f02 = 0;
        arg1->f04 = arg0->f08 & 0x1fff;
    }
}

/* @draft 0x007463C2 ff7 func_007463C2 */
void func_007463C2(S_007583B7_C *arg0)
{
    if (arg0) {
        if (arg0->f00 >= 0x48000) {
            arg0->f00 -= 0x48000;
        } else if (arg0->f00 < 0) {
            arg0->f00 += 0x48000;
        }
        if (arg0->f08 >= 0x38000) {
            arg0->f08 -= 0x38000;
        } else if (arg0->f08 < 0) {
            arg0->f08 += 0x38000;
        }
    }
}

/* @draft 0x0074643C ff7 func_0074643C */
void func_0074643C(S_007480BC_mEC *arg0, int arg1)
{
    int local_4i;

    if (func_007434CF() != 2) {
        if (arg1 < 0) {
            D_00E1A2B0 = 0;
        } else if (D_00DF5EF8) {
            D_00E1A2B0 |= arg1;
        }
        if (D_00E1A2B0) {
            if (arg0->f00 - D_00DF5F00 > 0x24000) {
                D_00DF5F00 += 0x48000;
            } else if (arg0->f00 - D_00DF5F00 < -0x24000) {
                D_00DF5F00 -= 0x48000;
            }
            if (arg0->f08 - D_00DF5F08 > 0x1c000) {
                D_00DF5F08 += 0x38000;
            } else if (arg0->f08 - D_00DF5F08 < -0x1c000) {
                D_00DF5F08 -= 0x38000;
            }
            D_00DF5F00 = D_00DF5F00 * 3 + arg0->f00 >> 2;
            D_00DF5F08 = D_00DF5F08 * 3 + arg0->f08 >> 2;
            func_007463C2((S_007583B7_C *)&D_00DF5F00);
            if (arg0->f00 - D_00DF5F00 > 0) {
                local_4i = arg0->f00 - D_00DF5F00;
            } else {
                local_4i = -(arg0->f00 - D_00DF5F00);
            }
            D_00E1A2B0 = local_4i + (arg0->f08 - D_00DF5F08 > 0 ? arg0->f08 - D_00DF5F08 : -(arg0->f08 - D_00DF5F08)) > 10;
        } else {
            *(Block16 *)&D_00DF5F00 = *(Block16 *)arg0;
        }
    }
}

/* @draft 0x007465EB ff7 func_007465EB */
void func_007465EB(int arg0)
{
    if (arg0) {
        *(Block16 *)arg0 = *(Block16 *)&D_00DF5F00;
    }
}

/* @draft 0x0074661C ff7 func_0074661C */
int func_0074661C(void)
{
    return D_00E1A2BC;
}

/* @draft 0x00746626 ff7 func_00746626 */
void func_00746626(int arg0)
{
    D_00E1A2BC = arg0;
}

/* @draft 0x00746633 ff7 func_00746633 */
void func_00746633(void)
{
    func_00746697();
    func_00746797();
    func_00746801();
    D_00DF5BEC = 0;
    D_00E1A2C4 = 0;
    D_00E1A2B8 = 0;
    D_00DF5BF0 = 0;
    D_00E1A2A4 = 1;
    D_00E1A2A8 = 0;
    D_00E1A214 = 0;
    D_00E1A2BC = 0;
}

/* @draft 0x00746697 ff7 func_00746697 */
void func_00746697(void)
{
    s16 local_4i;

    D_00DF5BE4 = D_00E1EBE0;
    for (local_4i = 0; local_4i < 8; local_4i++) {
        D_00DF5F10[local_4i].f00 = (int)D_00DF5F18 + local_4i * 8;
    }
    D_00DF5F10[local_4i].f00 = 0;
    D_00E19F58 = (S_00747B22_m4 *)&D_00DF5F10[0].f00;
    D_00E1A298 = 0;
    D_00E1A210 = D_00E1A298;
    for (local_4i = 0; local_4i < 19; local_4i++) {
        D_00E1A168[local_4i].f00 = (int)D_00E1A170 + local_4i * 8;
    }
    D_00E1A168[local_4i].f00 = 0;
    D_00E1A164 = (S_00746E44_8 *)&D_00E1A168[0].f00;
    D_00E1A20C = 0;
    D_00E1A294 = 0;
    D_00E1A228 = 0;
    D_00E1A208 = 0;
    D_00DF5BE8 = -1;
    D_00E1A29C = 0;
}

/* @draft 0x00746797 ff7 func_00746797 */
void func_00746797(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 63; local_4i++) {
        D_00E19F60[local_4i].f00 = (int)D_00E19F68 + local_4i * 8;
    }
    D_00E19F60[local_4i].f00 = 0;
    D_00E1A2C0 = (S_00747B5C_m8 *)&D_00E19F60[0].f00;
    D_00E1A160 = 0;
    D_00DF5EF8 = 0;
}

/* @draft 0x00746801 ff7 func_00746801 */
void func_00746801(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 31; local_4i++) {
        D_00DF5BF8[local_4i].f00 = (local_4i + 1) * 24 + (int)&D_00DF5BF8[0].f00;
    }
    D_00DF5BF8[local_4i].f00 = 0;
    D_00E1A2B4 = (S_007480BC_m4 *)&D_00DF5BF8[0].f00;
    D_00E1A2AC = 0;
    D_00DF5BE0 = D_00E1A2AC;
}

/* @draft 0x00746876 ff7 func_00746876 */
void func_00746876(void)
{
    func_00746880();
}

/* @draft 0x00746880 ff7 func_00746880 */
void func_00746880(void)
{
    S_00747B22_m4 *local_8a;
    S_00747B22_m4 *local_4i;

    D_00E1A2A4 = 0;
    if (D_00DF5BE8 >= 0 && D_00E1A294 >= D_00DEDA68 * 5) {
        local_8a = 0;
        for (local_4i = D_00E1A298; local_4i && (int)local_4i != (int)&D_00DF5F10[0].f00 + D_00DF5BE8 * 8; local_8a = local_4i, local_4i = local_4i->f00) {
        }
        if (!local_4i) {
            func_00742B60(13);
        }
        if (local_8a) {
            local_8a->f00 = local_4i->f00;
        } else {
            D_00E1A298 = local_4i->f00;
        }
        local_4i->f00 = D_00E19F58;
        D_00E19F58 = local_4i;
        D_00E1A294 = 0;
        D_00DF5BE8 = -1;
    }
}

/* @draft 0x00746944 ff7 func_00746944 */
void func_00746944(void)
{
    D_00E1A2A4 = 1;
}

/* @draft 0x00746953 ff7 func_00746953 */
int func_00746953(void)
{
    return D_00E1A2A4;
}

/* @draft 0x0074695D ff7 func_0074695D */
void func_0074695D(s16 arg0, int arg1)
{
    s16 local_54j;
    int local_50g;
    s16 local_4Ck;
    s16 local_48e[2];
    s16 local_44f;
    int local_40;
    int local_3Ch;
    int local_38a;
    int unused_34l;
    int local_30p[4];
    int local_20a;
    int local_1Ca;
    int local_18o;
    int unused_14h;
    int local_10m[4];

    func_00757863();
    func_00758948((int)&local_20a);
    func_007589B2((int)local_10m);
    if (D_00E1A2A4) {
        local_48e[1] = 0;
        local_48e[0] = local_48e[1];
        local_44f = 0xe000;
        func_00749EC0((P_009E5084 *)(int)local_48e, -arg0);
        local_40 = local_20a + local_48e[0];
        local_3Ch = local_1Ca;
        local_38a = local_18o + local_44f;
        if (local_40 < 0) {
            local_40 += 0x48000;
        } else if (local_40 >= 0x48000) {
            local_40 -= 0x48000;
        }
        if (local_38a < 0) {
            local_38a += 0x38000;
        } else if (local_38a >= 0x38000) {
            local_38a -= 0x38000;
        }
        func_00746B72((S_00746B72_8 *)(int)&local_40);
        func_0074780A((S_007480BC_mEC *)(int)&local_20a, arg0);
        func_007462F4((S_007480BC_mEC *)(int)&local_40, 0, (s16 *)(int)&local_4Ck, (s16 *)(int)&local_54j);
        func_00746F59(local_4Ck, local_54j);
        func_0074738D();
        func_007475C8();
        local_50g = D_00E1A228;
        D_00E1A228 = func_007474AA() > 2 ? D_00E1A228 + 1 : 0;
        if (local_50g < 300 && D_00E1A228 >= 300) {
            func_00743B15(1);
        } else if (local_50g >= 300 && !D_00E1A228) {
            func_00743B15(4);
        }
    }
    if (func_0075CD03() == 2) {
        func_0075C5C7(0);
    } else if (D_00E1A2A8 == 1) {
        func_0075C5C7(D_00E1A214);
    }
    func_00758948((int)local_30p);
    D_00E29310 = 0x157c;
    D_00E28B0C = func_007434F0() - 2 ? 0 : 0x3e80;
    if (arg1) {
        func_007480BC((S_00663226_C *)(int)local_10m, (S_007480BC_mEC *)(int)&local_20a, (S_007480BC_10 *)(int)local_30p, arg0);
    }
    if (func_0074369C()) {
        func_00749508();
    }
}

/* @draft 0x00746B72 ff7 func_00746B72 */
void func_00746B72(S_00746B72_8 *arg0)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    S_00747B22_m4 *local_18b;
    int local_14p;
    S_00746E44_8 *local_10a;
    S_00746E44_8 *local_Cj;
    S_00746E44_8 *local_8h;
    S_00747B22_m4 *local_4i;

    local_14p = (arg0->f00 - 0x4000) / 0x8000;
    local_28h = (arg0->f08 - 0x4000) / 0x8000;
    local_1Ch = (arg0->f00 + 0x4000) / 0x8000;
    local_2C = (arg0->f08 + 0x4000) / 0x8000;
    local_Cj = 0;
    for (local_24f = local_28h; local_24f <= local_2C; local_24f++) {
        for (local_20g = local_14p; local_20g <= local_1Ch; local_20g++) {
            local_8h = D_00E1A164;
            if (!local_8h) {
                func_00742B60(10);
            }
            D_00E1A164 = local_8h->f00;
            local_8h->f00 = local_Cj;
            local_Cj = local_8h;
            local_8h->f04 = func_00746DE0(local_20g, local_24f);
        }
    }
    local_18b = 0;
    local_4i = D_00E1A210;
    while (local_4i) {
        local_10a = 0;
        for (local_8h = local_Cj; local_8h && local_8h->f04 != local_4i->f04; local_10a = local_8h, local_8h = local_8h->f00) {
        }
        if (local_8h) {
            if (local_10a) {
                local_10a->f00 = local_8h->f00;
            } else {
                local_Cj = local_8h->f00;
            }
            local_8h->f00 = D_00E1A164;
            D_00E1A164 = local_8h;
            if (local_18b) {
                local_18b->f00 = local_4i->f00;
                local_4i->f00 = D_00E1A210;
                D_00E1A210 = local_4i;
                local_4i = local_18b->f00;
            } else {
                local_18b = local_4i;
                local_4i = local_4i->f00;
            }
        } else {
            local_18b = local_4i;
            local_4i = local_4i->f00;
        }
    }
    for (local_4i = D_00E1A298; local_4i; local_4i = local_4i->f00) {
        local_10a = 0;
        for (local_8h = local_Cj; local_8h && local_8h->f04 != local_4i->f04; local_10a = local_8h, local_8h = local_8h->f00) {
        }
        if (local_8h) {
            if (local_10a) {
                local_10a->f00 = local_8h->f00;
            } else {
                local_Cj = local_8h->f00;
            }
            local_8h->f00 = D_00E1A164;
            D_00E1A164 = local_8h;
        }
    }
    for (local_8h = local_Cj; local_8h; local_8h = func_00746E44(local_8h)) {
    }
}

/* @draft 0x00746DE0 ff7 func_00746DE0 */
int func_00746DE0(s16 arg0, s16 arg1)
{
    if (arg0 < 0) {
        arg0 += 9;
    }
    if (arg0 >= 9) {
        arg0 -= 9;
    }
    if (arg1 < 0) {
        arg1 += 7;
    }
    if (arg1 >= 7) {
        arg1 -= 7;
    }
    return arg1 * 9 + arg0;
}

/* @draft 0x00746E44 ff7 func_00746E44 */
S_00746E44_8 *func_00746E44(S_00746E44_8 *arg0)
{
    S_00746E44_8 *local_8a;
    S_00747B22_m4 *local_4i;

    local_8a = 0;
    local_4i = func_00746EC6();
    if (local_4i) {
        arg0->f06 = (int)local_4i - (int)&D_00DF5F10[0].f00 >> 3;
        D_00DF5F10[arg0->f06].f04 = arg0->f04;
        local_8a = arg0->f00;
        arg0->f00 = D_00E1A20C;
        D_00E1A20C = arg0;
    } else {
        local_8a = arg0->f00;
        arg0->f00 = D_00E1A164;
        D_00E1A164 = arg0;
    }
    return local_8a;
}

/* @draft 0x00746EC6 ff7 func_00746EC6 */
S_00747B22_m4 *func_00746EC6(void)
{
    S_00747B22_m4 *local_8a;
    S_00747B22_m4 *local_4i;

    local_4i = 0;
    if (D_00E19F58) {
        local_4i = D_00E19F58;
        D_00E19F58 = local_4i->f00;
    } else {
        local_4i = D_00E1A210;
        if (local_4i) {
            for (local_8a = 0; local_4i->f00; local_8a = local_4i, local_4i = local_4i->f00) {
            }
            if (local_8a) {
                local_8a->f00 = 0;
            } else {
                local_4i = 0;
            }
        }
    }
    if (local_4i) {
        local_4i->f00 = D_00E1A298;
        D_00E1A298 = local_4i;
    }
    return local_4i;
}

/* @draft 0x00746F59 ff7 func_00746F59 */
void func_00746F59(s16 arg0, s16 arg1)
{
    int local_28k;
    S_00746E44_8 *local_24i;
    int local_20f;
    S_00746E44_8 *local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    S_00746E44_8 *local_Ci;
    S_00746E44_8 *local_8h;
    int local_4i;

    if (!D_00E1A294 && (D_00E1A20C && func_00749A89(0))) {
        local_24i = 0;
        local_1Cg = local_24i;
        local_20f = 0x7fff;
        local_Ci = 0;
        for (local_8h = D_00E1A20C; local_8h; local_Ci = local_8h, local_8h = local_8h->f00) {
            local_14c = local_8h->f04 / 4;
            local_10a = local_8h->f04 - local_14c * 4;
            local_18e = local_10a - arg0 > 0 ? local_10a - arg0 : -(local_10a - arg0);
            if (local_18e > 18) {
                local_18e = 36 - local_18e;
            }
            local_28k = local_14c - arg1 > 0 ? local_14c - arg1 : -(local_14c - arg1);
            if (local_28k > 14) {
                local_28k = 28 - local_28k;
            }
            local_4i = local_18e + local_28k;
            if (local_20f > local_4i) {
                local_20f = local_4i;
                local_1Cg = local_8h;
                local_24i = local_Ci;
            }
        }
        if (!local_1Cg) {
            func_00742B60(34);
        }
        func_007470BA(local_1Cg, local_24i);
    }
}

/* @draft 0x007470BA ff7 func_007470BA */
void func_007470BA(S_00746E44_8 *arg0, S_00746E44_8 *arg1)
{
    if (arg1) {
        arg1->f00 = arg0->f00;
    } else {
        D_00E1A20C = arg0->f00;
    }
    func_007470FC(arg0);
    arg0->f00 = D_00E1A164;
    D_00E1A164 = arg0;
}

/* @draft 0x007470FC ff7 func_007470FC */
void func_007470FC(S_00746E44_8 *arg0)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_8h = func_007434F0();
    if (!local_8h) {
        if (D_00E1A29C > 0 && arg0->f04 == 50) {
            local_1Ce = 63;
        } else {
            if (D_00E1A29C > 1 && arg0->f04 == 41) {
                local_20e = 64;
            } else {
                if (D_00E1A29C > 1 && arg0->f04 == 42) {
                    local_24d = 65;
                } else {
                    if (D_00E1A29C > 2 && arg0->f04 == 60) {
                        local_28f = 66;
                    } else {
                        if (D_00E1A29C > 3 && arg0->f04 == 47) {
                            local_2Cl = 67;
                        } else {
                            if (D_00E1A29C > 3 && arg0->f04 == 48) {
                                local_30 = 68;
                            } else {
                                local_30 = arg0->f04;
                            }
                            local_2Cl = local_30;
                        }
                        local_28f = local_2Cl;
                    }
                    local_24d = local_28f;
                }
                local_20e = local_24d;
            }
            local_1Ce = local_20e;
        }
        local_34k = local_1Ce;
    } else {
        local_34k = arg0->f04;
    }
    D_00E1A208 = local_34k;
    local_4i = D_00E1A208;
    if (local_8h == 2) {
        local_10n = D_00E1A208 / 9 - 2;
        if (local_10n < 0) {
            local_10n += 4;
        } else if (local_10n > 3) {
            local_10n -= 4;
        }
        local_Cj = D_00E1A208 % 9 - 3;
        if (local_Cj < 0) {
            local_Cj += 3;
        } else if (local_Cj > 2) {
            local_Cj -= 3;
        }
        local_4i = local_10n * 3 + local_Cj;
    } else if (local_8h == 3) {
        local_18c = D_00E1A208 / 9;
        if (local_18c >= 3) {
            local_18c -= 7;
        }
        if (local_18c < 0) {
            local_18c += 2;
        } else if (local_18c > 1) {
            local_18c -= 2;
        }
        local_14a = D_00E1A208 % 9;
        if (local_14a >= 4) {
            local_14a -= 9;
        }
        if (local_14a < 0) {
            local_14a += 2;
        } else if (local_14a > 1) {
            local_14a -= 2;
        }
        local_4i = local_14a + local_18c * 2;
    }
    func_0074F57D(func_00742BC0(0, local_8h), local_4i * 0xb800, 0xb800, (S_005F42BB_m4 *)((int)D_00DF5BE4 + arg0->f06 * 0xb800), 0);
    D_00E1A294 = D_00DEDA68 * 5;
    D_00DF5BE8 = arg0->f06;
    func_00747482();
}

/* @draft 0x0074738D ff7 func_0074738D */
void func_0074738D(void)
{
    S_00747B22_m4 *local_8a;
    S_00747B22_m4 *local_4i;

    if (D_00E1A294 < D_00DEDA68 * 5 && D_00DF5BE8 >= 0) {
        local_8a = 0;
        for (local_4i = D_00E1A298; local_4i && (int)local_4i != (int)&D_00DF5F10[0].f00 + D_00DF5BE8 * 8; local_8a = local_4i, local_4i = local_4i->f00) {
        }
        if (!local_4i) {
            func_00742B60(11);
        }
        if (local_8a) {
            local_8a->f00 = local_4i->f00;
        } else {
            D_00E1A298 = local_4i->f00;
        }
        local_4i->f00 = D_00E1A210;
        D_00E1A210 = local_4i;
        func_007474E2(local_4i);
        D_00DF5BE8 = -1;
    }
    D_00E1A294 -= D_00E1A294 && D_00E1A294 < D_00DEDA68 * 5;
}

/* @draft 0x00747482 ff7 func_00747482 */
void func_00747482(void)
{
    if (D_00DF5BE8 >= 0) {
        D_00E1A294 = D_00DEDA68 * 5 - 1;
        func_00749B1E(0);
    }
}

/* @draft 0x007474AA ff7 func_007474AA */
s16 func_007474AA(void)
{
    int local_8a;
    S_00747B22_m4 *local_4i;

    local_8a = 0;
    for (local_4i = D_00E1A298; local_4i; local_8a++, local_4i = local_4i->f00) {
    }
    return local_8a;
}

/* @draft 0x007474E2 ff7 func_007474E2 */
void func_007474E2(S_00747B22_m4 *arg0)
{
    S_007480BC_m4 *local_4i;

    for (local_4i = D_00E1A2AC; local_4i; local_4i = local_4i->f00) {
        if ((local_4i->f12 >> 2) * 9 + (local_4i->f10 >> 2) == arg0->f04) {
            func_00747534(local_4i);
        }
    }
}

/* @draft 0x00747534 ff7 func_00747534 */
void func_00747534(S_007480BC_m4 *arg0)
{
    S_00747B5C_m8 *local_4i;

    for (local_4i = D_00E1A160; local_4i && (local_4i->f04->f10 != arg0->f10 || local_4i->f04->f12 != arg0->f12); local_4i = local_4i->f00) {
    }
    if (!local_4i) {
        if (!D_00E1A2C0) {
            func_00742B60(22);
        }
        local_4i = D_00E1A2C0;
        D_00E1A2C0 = local_4i->f00;
        local_4i->f00 = D_00E1A160;
        D_00E1A160 = local_4i;
        local_4i->f04 = arg0;
    }
}

/* @draft 0x007475C8 ff7 func_007475C8 */
void func_007475C8(void)
{
    S_00747B22_m4 *local_18;
    int local_14g;
    S_007480BC_m4 *local_10e;
    int local_Cg;
    S_00747B5C_m8 *local_8g;
    S_007480BC_m4 *local_4i;

    for (local_Cg = 0; D_00E1A160 && !local_Cg; local_Cg = D_00DF5EF8) {
        local_8g = D_00E1A160;
        if (!local_8g->f04) {
            func_00742B60(12);
        }
        local_14g = (local_8g->f04->f12 >> 2) * 9 + (local_8g->f04->f10 >> 2);
        for (local_18 = D_00E1A210; local_18 && local_18->f04 != local_14g; local_18 = local_18->f00) {
        }
        if (local_18) {
            func_0074771A(local_8g->f04, local_18);
            local_10e = 0;
            for (local_4i = D_00E1A2AC; local_4i && (int)local_4i != (int)local_8g->f04; local_10e = local_4i, local_4i = local_4i->f00) {
            }
            if (!local_4i) {
                func_00742B60(23);
            }
            if (local_10e) {
                local_10e->f00 = local_4i->f00;
            } else {
                D_00E1A2AC = local_4i->f00;
            }
            local_4i->f00 = D_00DF5BE0;
            D_00DF5BE0 = local_4i;
            D_00E1A160 = local_8g->f00;
            local_8g->f00 = D_00E1A2C0;
            D_00E1A2C0 = local_8g;
        }
    }
    D_00DF5EF8 = 1;
}

/* @draft 0x0074771A ff7 func_0074771A */
void func_0074771A(S_007480BC_m4 *arg0, S_00747B22_m4 *arg1)
{
    S_0074771A_mC *local_Cb;
    S_0074771A_mC *local_8;
    u32 *local_4i;

    local_4i = (u32 *)((int)D_00DF5BE4 + ((int)arg1 - (int)&D_00DF5F10[0].f00 >> 3) * 0xb800);
    local_8 = (S_0074771A_mC *)(((int)arg0 - (int)&D_00DF5BF8[0].f00) / 24 * 0x1200 + (int)D_00DF5F58);
    *(int *)&local_4i += (local_4i[((arg0->f12 & 3) * 4 | arg0->f10 & 3)] >> 2) * 4;
    func_00746180((u8 *)local_4i, (u8 *)local_8);
    local_Cb = local_8;
    arg0->f04 = (S_00756FCD_m4 *)((int)local_Cb + 4);
    arg0->f14 = local_Cb->f00;
    arg0->f08 = (S_0075525D_8 *)((int)arg0->f04 + arg0->f14 * 12);
    arg0->f0C = (int)arg0->f08 + local_Cb->f02 * 8;
    func_00756FCD(arg0->f04, (int)arg0->f04 + arg0->f14 * 12, 1);
}

/* @draft 0x0074780A ff7 func_0074780A */
void func_0074780A(S_007480BC_mEC *arg0, s16 arg1)
{
    S_00747B22_m4 *local_8Cl;
    s16 local_88f;
    s16 local_84d;
    s16 local_80f;
    s16 local_7Cg;
    s16 local_78p;
    int local_74o[25];
    s16 local_10a;
    S_00746E44_8 *local_Cj;
    s16 local_8h;
    S_007480BC_m4 *local_4i;

    if (func_00747B5C() >= 16) {
    } else {
        func_007462F4(arg0, 0, (s16 *)(int)&local_10a, (s16 *)(int)&local_80f);
        func_00747C84(arg0, arg1, (S_00747C84_10 *)(int)local_74o);
        for (local_4i = D_00DF5BE0; local_4i; local_4i = local_4i->f00) {
            if (func_00747F04(local_4i, local_10a, local_80f, (s16 *)(int)&local_78p, (s16 *)(int)&local_7Cg)) {
                *(int *)((char *)local_74o + (local_7Cg + 2) * 20 + local_78p * 4 + 8) = 0;
            }
        }
        for (local_4i = D_00E1A2AC; local_4i; local_4i = local_4i->f00) {
            if (func_00747F04(local_4i, local_10a, local_80f, (s16 *)(int)&local_78p, (s16 *)(int)&local_7Cg)) {
                *(int *)((char *)local_74o + (local_7Cg + 2) * 20 + local_78p * 4 + 8) = 0;
            }
        }
        for (local_7Cg = 0; local_7Cg < 5; local_7Cg++) {
            for (local_78p = 0; local_78p < 5; local_78p++) {
                if (*(int *)((char *)local_74o + local_7Cg * 20 + local_78p * 4)) {
                    local_88f = local_78p + local_10a + (-2);
                    if (local_88f < 0) {
                        local_88f += 36;
                    } else if (local_88f >= 36) {
                        local_88f -= 36;
                    }
                    local_8h = local_7Cg + local_80f + (-2);
                    if (local_8h < 0) {
                        local_8h += 28;
                    } else if (local_8h >= 28) {
                        local_8h -= 28;
                    }
                    local_4i = func_00748003();
                    if (local_4i) {
                        local_4i->f10 = local_88f;
                        local_4i->f12 = local_8h;
                        *(int *)&local_84d = (local_8h >> 2) * 9 + (local_88f >> 2);
                        local_8Cl = func_00747AB6(local_84d);
                        if (local_8Cl) {
                            func_00747534(local_4i);
                        } else {
                            if (!func_00747B22(local_84d)) {
                                if (!D_00E1A164) {
                                    func_00742B60(15);
                                }
                                local_Cj = D_00E1A164;
                                D_00E1A164 = local_Cj->f00;
                                local_Cj->f04 = local_84d;
                                func_00746E44(local_Cj);
                            }
                        }
                    }
                }
            }
        }
    }
}

/* @draft 0x00747AB6 ff7 func_00747AB6 */
S_00747B22_m4 *func_00747AB6(s16 arg0)
{
    S_00747B22_m4 *local_8a;
    S_00747B22_m4 *local_4i;

    local_8a = 0;
    for (local_4i = D_00E1A210; local_4i && local_4i->f04 != arg0; local_8a = local_4i, local_4i = local_4i->f00) {
    }
    if (local_4i && local_8a) {
        local_8a->f00 = local_4i->f00;
        local_4i->f00 = D_00E1A210;
        D_00E1A210 = local_4i;
    }
    return local_4i;
}

/* @draft 0x00747B22 ff7 func_00747B22 */
int func_00747B22(s16 arg0)
{
    S_00747B22_m4 *local_4i;

    for (local_4i = D_00E1A298; local_4i && local_4i->f04 != arg0; local_4i = local_4i->f00) {
    }
    return (int)local_4i != 0;
}

/* @draft 0x00747B5C ff7 func_00747B5C */
int func_00747B5C(void)
{
    int local_14i;
    S_007480BC_m4 *local_10d;
    S_00747B5C_m8 *local_Cf;
    S_00747B5C_m8 *local_8f;
    S_007480BC_m4 *local_4i;

    local_14i = 0;
    local_10d = 0;
    local_4i = D_00E1A2AC;
    while (local_4i) {
        if (local_4i->f16++ >= 150) {
            if (local_10d) {
                local_10d->f00 = local_4i->f00;
            } else {
                D_00E1A2AC = local_4i->f00;
            }
            local_4i->f00 = D_00E1A2B4;
            D_00E1A2B4 = local_4i;
            local_Cf = 0;
            for (local_8f = D_00E1A160; local_8f && (int)local_8f->f04 != (int)local_4i; local_Cf = local_8f, local_8f = local_8f->f00) {
            }
            if (local_8f) {
                if (local_Cf) {
                    local_Cf->f00 = local_8f->f00;
                } else {
                    D_00E1A160 = local_8f->f00;
                }
                local_8f->f00 = D_00E1A2C0;
                D_00E1A2C0 = local_8f;
            }
            local_4i = local_10d ? local_10d->f00 : D_00E1A2AC;
        } else {
            local_10d = local_4i;
            local_4i = local_4i->f00;
            local_14i++;
        }
    }
    return local_14i;
}

/* @draft 0x00747C84 ff7 func_00747C84 */
void func_00747C84(S_007480BC_mEC *arg0, s16 arg1, S_00747C84_10 *arg2)
{
    int local_ACe;
    int local_A8c;
    int unused_A4m[2];
    int local_9Ci[8];
    s16 local_7Cj[2];
    s16 local_78g[2];
    int local_74h;
    int local_70e;
    int local_6Ci;
    int unused_68o;
    s16 local_64c;
    s16 local_60c;
    int local_5Cg;
    int local_58d;
    int local_54a;
    int unused_50l;
    int local_4C;
    int local_48o;
    int local_44;
    int local_40a;
    int local_3Cd;
    s16 local_38m[2];
    s16 local_34o[2];
    int local_30o[4];
    int local_20;
    int local_1Co;
    int unused_18g[2];
    int local_10m[4];

    local_7Cj[0] = 0;
    local_7Cj[1] = 0;
    local_78g[0] = 0xf000;
    local_78g[1] = 0;
    local_38m[0] = 0;
    local_38m[1] = 0;
    local_34o[0] = 0;
    local_34o[1] = 0;
    local_48o = 0;
    local_44 = 0;
    local_40a = 0;
    local_3Cd = 0;
    func_00663226((S_00660E0B_8 *)(int)local_9Ci, (S_00663226_C *)(int)&local_48o);
    func_006631C7((S_00660E0B_8 *)(int)local_9Ci);
    local_38m[1] = -arg1 + 896;
    func_0066239E((P_00B3F1F0 *)(int)local_38m, (S_00663133_8 *)(int)local_9Ci);
    func_00663133((S_00663133_8 *)(int)local_9Ci);
    func_0066298C((P_009E5084 *)(int)local_7Cj, (P_00A21A58 *)(int)local_10m, (int *)(int)&local_4C);
    local_38m[1] = -arg1 - 896;
    func_0066239E((P_00B3F1F0 *)(int)local_38m, (S_00663133_8 *)(int)local_9Ci);
    func_00663133((S_00663133_8 *)(int)local_9Ci);
    func_0066298C((P_009E5084 *)(int)local_7Cj, (P_00A21A58 *)(int)local_30o, (int *)(int)&local_4C);
    local_74h = (arg0->f00 & 0x1fff) - 0x1000;
    local_70e = 0;
    local_6Ci = (arg0->f08 & 0x1fff) - 0x1000;
    local_58d = 0;
    for (local_64c = 0xfffe; local_64c <= 2; local_64c++) {
        for (local_60c = 0xfffe; local_60c <= 2; local_60c++) {
            if ((local_60c > 0 ? local_60c : -local_60c) <= 1 && (local_64c > 0 ? local_64c : -local_64c) <= 1) {
                *(int *)((char *)arg2 + (local_64c + 2) * 20 + local_60c * 4 + 8) = 1;
            } else {
                local_5Cg = (local_60c << 13) - local_74h;
                local_54a = (local_64c << 13) - local_6Ci;
                func_0066365F((P_00A97BB4 *)(int)local_10m, (P_00A97BB4 *)(int)&local_5Cg, (P_00A21A58 *)(int)&local_ACe);
                func_0066365F((P_00A97BB4 *)(int)local_30o, (P_00A97BB4 *)(int)&local_5Cg, (P_00A21A58 *)(int)&local_20);
                *(int *)((char *)arg2 + (local_64c + 2) * 20 + local_60c * 4 + 8) = local_A8c < 0 && local_1Co > 0;
            }
        }
    }
}

/* @draft 0x00747F04 ff7 func_00747F04 */
int func_00747F04(S_007480BC_m4 *arg0, s16 arg1, s16 arg2, s16 *arg3, s16 *arg4)
{
    *arg3 = arg0->f10 - arg1;
    if (*arg3 > 18) {
        *arg3 -= 36;
    } else if (*arg3 < -18) {
        *arg3 += 36;
    }
    *arg4 = arg0->f12 - arg2;
    if (*arg4 > 14) {
        *arg4 -= 28;
    } else if (*arg4 < -14) {
        *arg4 += 28;
    }
    return (*arg3 > 0 ? *arg3 : -*arg3) <= 2 && (*arg4 > 0 ? *arg4 : -*arg4) <= 2;
}

/* @draft 0x00748003 ff7 func_00748003 */
S_007480BC_m4 *func_00748003(void)
{
    S_007480BC_m4 *local_8a;
    S_007480BC_m4 *local_4i;

    local_4i = 0;
    if (D_00E1A2B4) {
        local_4i = D_00E1A2B4;
        D_00E1A2B4 = local_4i->f00;
    } else if (D_00DF5BE0) {
        local_8a = 0;
        for (local_4i = D_00DF5BE0; local_4i->f00; local_8a = local_4i, local_4i = local_4i->f00) {
        }
        if (local_8a) {
            local_8a->f00 = 0;
        } else {
            D_00DF5BE0 = 0;
        }
        func_007577F4(local_4i->f10, local_4i->f12);
    }
    if (local_4i) {
        local_4i->f00 = D_00E1A2AC;
        D_00E1A2AC = local_4i;
        local_4i->f16 = 0;
    }
    return local_4i;
}

/* WHAT IT DOES: Draws the blocks of the world map in view and finds the ground below the next place.
 * HOW: Makes two rows of 8 records with five places each. A queue of up to 10 records starts with the
 *      first: the block of each is drawn, the places in it are tested, and a place that needs another
 *      block joins the queue. The first record whose five places all hit gives the new place and
 *      ground; the second row counts only after 8 frames without one. Then the other loaded blocks in
 *      view are drawn. Blocks that were drawn move to the front of the list.
 * Entry: the two places whose difference starts the records are the first and the third. The second is
 *        the place the blocks are drawn around. The fourth is a direction.
 * Exit: nothing. */
/* @implements 0x007480BC ff7 func_007480BC */
void func_007480BC(S_00663226_C *arg0, S_007480BC_mEC *arg1, S_007480BC_10 *arg2, s16 arg3)
{
    S_007480BC_mEC local_102Cm[16];
    int local_12C[8];
    S_007480BC_mEC **local_10Cb;
    s16 local_108;
    s16 local_104l;
    int local_100m[2];
    s16 local_F8p;
    S_007480BC_mEC **local_F4m;
    s16 local_F0m;
    S_007480BC_mEC *local_ECa;
    S_007480BC_mEC *local_E8n[10];
    s16 local_C0l[2];
    s16 local_BCp;
    S_007480BC_m4 *local_B8;
    int local_B4m[25];
    s16 local_50a;
    int local_4Cd;
    s16 local_48b[2];
    s16 local_44b;
    int local_40p;
    S_007480BC_mEC **local_3Cc;
    S_007480BC_mEC *local_38p;
    int local_34a[4];
    s16 local_24n[2];
    s16 local_20n;
    S_007480BC_m4 *local_1C;
    S_007480BC_m4 *local_18o;
    s16 local_14;
    s16 local_10l;
    s16 local_Cl[2];
    s16 local_8i;
    S_007480BC_m4 *local_4i;

    local_4Cd = 0;
    local_1C = 0;
    local_18o = 0;
    D_00E1A2C4 = 0;
    local_C0l[1] = 0;
    local_40p = arg2->f00 - arg0->f00;
    if (local_40p < -0x24000) {
        local_40p += 0x48000;
    } else if (local_40p >= 0x24000) {
        local_40p -= 0x48000;
    }
    local_C0l[0] = local_40p;
    local_40p = arg2->f08 - arg0->f08;
    if (local_40p < -0x1c000) {
        local_40p += 0x38000;
    } else if (local_40p >= 0x1c000) {
        local_40p -= 0x38000;
    }
    local_BCp = local_40p;
    func_00663226((S_00660E0B_8 *)(int)local_12C, arg0);
    local_20n = 0;
    local_24n[0] = local_20n;
    func_007462F4(arg1, (S_007462F4_C *)(int)local_100m, (s16 *)(int)&local_14, (s16 *)(int)&local_10l);
    func_0074643C(arg1, 0);
    func_007465EB((int)local_34a);
    func_007462F4((S_007480BC_mEC *)(int)local_34a, (S_007462F4_C *)(int)local_Cl, (s16 *)(int)&local_50a, (s16 *)(int)&local_104l);
    if (local_50a - local_14 > 18) {
        local_50a -= 36;
    } else if (local_50a - local_14 < -18) {
        local_50a += 36;
    }
    if (local_104l - local_10l > 14) {
        local_104l -= 28;
    } else if (local_104l - local_10l < -14) {
        local_104l += 28;
    }
    if (local_50a > local_14) {
        local_Cl[0] += 0x2000;
    } else if (local_50a < local_14) {
        local_Cl[0] -= 0x2000;
    }
    if (local_104l > local_10l) {
        local_8i += 0x2000;
    } else if (local_104l < local_10l) {
        local_8i -= 0x2000;
    }
    if (func_0074369C()) {
        sprintf((int)D_00E1A230, (int)D_0095B1F8, local_14 / 10, local_14 % 10, local_10l / 10, local_10l % 10, arg1->f00 & 0x1fff, arg1->f08 & 0x1fff);
    }
    local_24n[1] = 0;
    func_006631C7((S_00660E0B_8 *)(int)local_12C);
    local_40p = func_007578E5() - 5 ? 200 : 350;
    *(int *)&local_108 = 0x500 << (D_00E1A2A8 == 1 || D_00E1A2BC) >> 3;
    for (local_ECa = local_102Cm; local_ECa < &local_102Cm[8]; local_ECa++) {
        func_00749273(local_ECa, (P_009E5084 *)(int)local_C0l, (P_00B3F1F0 *)(int)local_24n, local_40p);
        local_24n[1] += local_108;
    }
    local_24n[1] = 0;
    for (local_ECa = &local_102Cm[8]; local_ECa < &local_102Cm[16]; local_ECa++) {
        func_00749273(local_ECa, (P_009E5084 *)(int)local_C0l, (P_00B3F1F0 *)(int)local_24n, local_40p);
        local_24n[1] -= local_108;
    }
    local_E8n[0] = local_102Cm;
    local_10Cb = &local_E8n[1];
    local_F4m = local_E8n;
    while (local_F4m < local_10Cb) {
        local_50a = (*local_F4m)->f20;
        local_104l = (*local_F4m)->f22;
        if (local_F4m == local_E8n) {
            func_00758F02();
        }
        local_F4m++;
        local_B8 = 0;
        for (local_4i = D_00DF5BE0; local_4i && (local_4i->f10 != local_50a || local_4i->f12 != local_104l); local_B8 = local_4i, local_4i = local_4i->f00) {
        }
        if (!local_4i) {
            func_00758AE3();
            goto L_00748C76;
        }
        if (local_B8) {
            local_B8->f00 = local_4i->f00;
        } else {
            D_00DF5BE0 = local_4i->f00;
        }
        local_4i->f00 = 0;
        if (!local_1C) {
            local_18o = local_4i;
            local_1C = local_18o;
        }
        if (!local_18o) {
            func_00742B60(17);
        }
        local_18o->f00 = local_4i;
        local_18o = local_4i;
        func_00747F04(local_4i, local_14, local_10l, (s16 *)(int)&local_F0m, (s16 *)(int)&local_F8p);
        local_48b[0] = (local_F0m << 13) - local_Cl[0];
        local_48b[1] = -local_Cl[1];
        local_44b = (local_F8p << 13) - local_8i;
        func_007434FA((int)local_48b);
        func_0075525D(local_4i->f08, func_007436AD());
        func_00663096((S_00663096_8 *)(int)local_12C);
        if (local_F4m == &local_E8n[1]) {
            func_0074EF57(local_14, local_10l);
        }
        local_38p = func_00748EC2(local_4i, (S_00748EC2_C *)((int)local_102Cm + D_00E1A2A0 * 0x780), local_50a, local_104l);
        if (local_38p) {
            for (local_3Cc = local_F4m; local_3Cc < local_10Cb && ((*local_3Cc)->f20 != local_38p->f20 || (*local_3Cc)->f22 != local_38p->f22); local_3Cc++) {
            }
            if (local_3Cc >= local_10Cb) {
                if (local_10Cb < &local_E8n[10]) {
                    *local_10Cb = local_38p;
                    local_10Cb++;
                } else {
                    func_00742B60(20);
                }
            }
        }
        local_38p = func_00748EC2(local_4i, (S_00748EC2_C *)((int)local_102Cm + !D_00E1A2A0 * 0x780), local_50a, local_104l);
        if (local_38p) {
            for (local_3Cc = local_F4m; local_3Cc < local_10Cb && ((*local_3Cc)->f20 != local_38p->f20 || (*local_3Cc)->f22 != local_38p->f22); local_3Cc++) {
            }
            if (local_3Cc >= local_10Cb) {
                if (local_10Cb < &local_E8n[10]) {
                    *local_10Cb = local_38p;
                    local_10Cb++;
                } else {
                    func_00742B60(21);
                }
            }
        }
        for (local_ECa = local_102Cm; local_ECa < &local_102Cm[16]; local_ECa++) {
            for (local_38p = local_ECa; (u32)(int)local_38p < (int)local_ECa + 240; *(int *)&local_38p += 48) {
                if (local_38p->f20 == local_50a && (local_38p->f22 == local_104l && local_38p->f24 == 1)) {
                    local_38p->f24 = 4;
                }
            }
        }
        func_00663133((S_00663133_8 *)(int)local_12C);
        func_00758F24(local_4i);
        func_007434FA((int)local_48b);
        func_00755413();
        func_0075583C(local_4i->f04, (int)local_4i->f04 + local_4i->f14 * 12, local_4i->f0C, func_00742B6F(local_4i->f14));
    }
    for (local_ECa = (S_007480BC_mEC *)((int)local_102Cm + D_00E1A2A0 * 0x780); (u32)(int)local_ECa < (int)&local_102Cm[8] + D_00E1A2A0 * 0x780 && (local_ECa->f24 != 2 || (local_ECa->f54 != 2 || (local_ECa->f84 != 2 || (local_ECa->fB4 != 2 || local_ECa->fE4 != 2)))); local_ECa++) {
    }
    if ((u32)(int)local_ECa < (int)&local_102Cm[8] + D_00E1A2A0 * 0x780) {
        *(Block16 *)D_00E1A218 = *(Block16 *)local_ECa;
        D_00E1A21C = local_ECa->f28;
        func_007582CB(local_ECa->f2A);
        func_00758675((S_007583B7_C *)D_00E1A218);
        local_4Cd = (int)D_00E1A218;
        if (D_00DF5BEC) {
            D_00DF5BEC = 0;
            func_0074D1AB(local_ECa->f18, local_ECa->f1C);
        }
        D_00E1A2B8 = local_ECa->f18;
        D_00DF5BF0 = local_ECa->f1C;
        D_00E29918 = local_ECa->f1C;
        func_00757FA5(local_ECa->f26);
    } else if (D_00E1A22C >= 8) {
        for (local_ECa = (S_007480BC_mEC *)((int)local_102Cm + !D_00E1A2A0 * 0x780); (u32)(int)local_ECa < (int)&local_102Cm[8] + !D_00E1A2A0 * 0x780 && (local_ECa->f24 != 2 || (local_ECa->f54 != 2 || (local_ECa->f84 != 2 || (local_ECa->fB4 != 2 || local_ECa->fE4 != 2)))); local_ECa++) {
        }
        if ((u32)(int)local_ECa < (int)&local_102Cm[8] + !D_00E1A2A0 * 0x780) {
            *(Block16 *)D_00E1A218 = *(Block16 *)local_ECa;
            D_00E1A21C = local_ECa->f28;
            func_007582CB(local_ECa->f2A);
            func_00758675((S_007583B7_C *)D_00E1A218);
            local_4Cd = (int)D_00E1A218;
            if (D_00DF5BEC) {
                D_00DF5BEC = 0;
                func_0074D1AB(local_ECa->f18, local_ECa->f1C);
            }
            D_00E1A2B8 = local_ECa->f18;
            D_00DF5BF0 = local_ECa->f1C;
            D_00E29918 = local_ECa->f1C;
            func_00757FA5(local_ECa->f26);
            D_00E1A2A0 = !D_00E1A2A0;
            D_00E1A22C = 0;
        }
    }
    D_00E1A2C4 = 1;
    if (local_4Cd && D_00E1A2A8) {
        D_00E1A2A8 = 0;
    } else if (!local_4Cd && D_00E1A2A8 == 2) {
        D_00E1A2A8 = 1;
    }
    D_00E1A2BC -= D_00E1A2BC > 0;
L_00748C76:
    if (!local_4Cd) {
        func_00758A65();
        if (func_007582E6() == 14) {
            D_00E1A2BC = 5;
        }
    }
    D_00E1A22C++;
    func_007462F4(arg1, (S_007462F4_C *)(int)local_100m, (s16 *)(int)&local_50a, (s16 *)(int)&local_104l);
    func_00747C84(arg1, arg3, (S_00747C84_10 *)(int)local_B4m);
    local_B8 = 0;
    local_4i = D_00DF5BE0;
    while (local_4i) {
        if (func_00747F04(local_4i, local_50a, local_104l, (s16 *)(int)&local_F0m, (s16 *)(int)&local_F8p) && *(int *)((char *)local_B4m + (local_F8p + 2) * 20 + local_F0m * 4 + 8)) {
            local_48b[0] = (local_F0m << 13) - local_Cl[0];
            local_48b[1] = -local_Cl[1];
            local_44b = (local_F8p << 13) - local_8i;
            func_007434FA((int)local_48b);
            func_0075525D(local_4i->f08, func_007436AD());
            func_00758F24(local_4i);
            func_007434FA((int)local_48b);
            func_00755413();
            func_0075583C(local_4i->f04, (int)local_4i->f04 + local_4i->f14 * 12, local_4i->f0C, func_00742B6F(local_4i->f14));
            if (local_B8) {
                local_B8->f00 = local_4i->f00;
            } else {
                D_00DF5BE0 = local_4i->f00;
            }
            local_4i->f00 = 0;
            if (!local_1C) {
                local_18o = local_4i;
                local_1C = local_18o;
            }
            if (!local_18o) {
                func_00742B60(19);
            }
            local_18o->f00 = local_4i;
            local_18o = local_4i;
            local_4i = local_B8 ? local_B8->f00 : D_00DF5BE0;
            continue;
        }
        local_B8 = local_4i;
        local_4i = local_4i->f00;
    }
    if (local_1C && local_18o) {
        local_18o->f00 = D_00DF5BE0;
        D_00DF5BE0 = local_1C;
    }
}

/* WHAT IT DOES: Tests the places of one row of records that lie in a given block.
 * HOW: Goes through 8 records of 5 places. A place in this block gets state 2 when ground is found there,
 *      else 3. When func_0075CD03 gives 2 and func_007579F4 is set, the height must also be within 200 of
 *      the height now. Stops early when all places of the first record hit.
 * Entry: the block, the records, and the block's column and row.
 * Exit: the first place that still waits for another block, or 0. */
/* @implements 0x00748EC2 ff7 func_00748EC2 */
S_007480BC_mEC *func_00748EC2(S_007480BC_m4 *arg0, S_00748EC2_C *arg1, s16 arg2, s16 arg3)
{
    int local_2C;
    S_007480BC_mEC *local_28i;
    u8 local_24f;
    S_00742DC7_m14 *local_20d;
    int local_1Ch;
    int local_18c;
    int local_14a;
    int unused_10j[2];
    S_007480BC_mEC *local_8h;
    int local_4i;

    local_4i = 0;
    local_2C = 4;
    local_28i = 0;
    func_00758948((int)&local_18c);
    local_20d = func_00757893();
    *(int *)&local_24f = func_007578BB();
    if (func_0075CD03() == 2 && func_007579F4()) {
        do {
            for (local_8h = (S_007480BC_mEC *)((int)arg1 + local_4i * 240); (u32)(int)local_8h < (int)arg1 + local_4i * 240 + 240; *(int *)&local_8h += 48) {
                if (local_8h->f24 == 1) {
                    if (local_8h->f20 == arg2 && local_8h->f22 == arg3) {
                        local_8h->f18 = arg0;
                        local_8h->f28 = local_14a;
                        if (func_00742DC7(arg0, (int)local_8h + 16, local_20d, (s16 *)((int)local_8h + 40), (int *)((int)local_8h + 28), (s16 *)((int)local_8h + 42), local_24f) && (local_8h->f28 - local_14a > 0 ? local_8h->f28 - local_14a : -(local_8h->f28 - local_14a)) < 200) {
                            local_8h->f24 = 2;
                        } else {
                            local_8h->f24 = 3;
                        }
                    } else if (!local_28i) {
                        local_28i = local_8h;
                    }
                }
            }
            local_1Ch = arg1[local_4i].f24 == 2 && (arg1[local_4i].f54 == 2 && (arg1[local_4i].f84 == 2 && (arg1[local_4i].fB4 == 2 && arg1[local_4i].fE4 == 2)));
            if (!local_4i && local_1Ch) {
                break;
            }
            local_4i++;
            local_2C >>= 1;
        } while (local_4i < 8);
    } else {
        do {
            for (local_8h = (S_007480BC_mEC *)((int)arg1 + local_4i * 240); (u32)(int)local_8h < (int)arg1 + local_4i * 240 + 240; *(int *)&local_8h += 48) {
                if (local_8h->f24 == 1) {
                    if (local_8h->f20 == arg2 && local_8h->f22 == arg3) {
                        local_8h->f18 = arg0;
                        local_8h->f28 = local_14a;
                        if (func_00742DC7(arg0, (int)local_8h + 16, local_20d, (s16 *)((int)local_8h + 40), (int *)((int)local_8h + 28), (s16 *)((int)local_8h + 42), local_24f)) {
                            local_8h->f24 = 2;
                        } else {
                            local_8h->f24 = 3;
                        }
                    } else if (!local_28i) {
                        local_28i = local_8h;
                    }
                }
            }
            local_1Ch = arg1[local_4i].f24 == 2 && (arg1[local_4i].f54 == 2 && (arg1[local_4i].f84 == 2 && (arg1[local_4i].fB4 == 2 && arg1[local_4i].fE4 == 2)));
            if (!local_4i && local_1Ch) {
                break;
            }
            local_4i++;
            local_2C >>= 1;
        } while (local_4i < 8);
    }
    return local_28i;
}

/* @draft 0x00749273 ff7 func_00749273 */
void func_00749273(S_007480BC_mEC *arg0, P_009E5084 *arg1, P_00B3F1F0 *arg2, int arg3)
{
    int local_38g[8];
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    S_007480BC_mEC *local_4i;

    func_0066239E(arg2, (S_00663133_8 *)(int)local_38g);
    func_00663133((S_00663133_8 *)(int)local_38g);
    local_4i = arg0;
    func_0066298C(arg1, (P_00A21A58 *)(int)&local_18f, (int *)(int)&local_8g);
    *(Block16 *)local_4i = *(Block16 *)&local_18f;
    func_007462F4(local_4i, (S_007462F4_C *)((int)local_4i + 16), (s16 *)((int)local_4i + 32), (s16 *)((int)local_4i + 34));
    local_4i->f24 = 1;
    local_4i->f28 = 0;
    local_4i->f1C = 0;
    local_4i->f26 = arg2->f02;
    *(int *)&local_4i += 48;
    *(Block16 *)local_4i = *(Block16 *)&local_18f;
    local_4i->f00 -= arg3;
    func_007462F4(local_4i, (S_007462F4_C *)((int)local_4i + 16), (s16 *)((int)local_4i + 32), (s16 *)((int)local_4i + 34));
    local_4i->f24 = 1;
    local_4i->f28 = 0;
    local_4i->f1C = 0;
    local_4i->f26 = arg2->f02;
    *(int *)&local_4i += 48;
    *(Block16 *)local_4i = *(Block16 *)&local_18f;
    local_4i->f00 += arg3;
    func_007462F4(local_4i, (S_007462F4_C *)((int)local_4i + 16), (s16 *)((int)local_4i + 32), (s16 *)((int)local_4i + 34));
    local_4i->f24 = 1;
    local_4i->f28 = 0;
    local_4i->f1C = 0;
    local_4i->f26 = arg2->f02;
    *(int *)&local_4i += 48;
    *(Block16 *)local_4i = *(Block16 *)&local_18f;
    local_4i->f08 -= arg3;
    func_007462F4(local_4i, (S_007462F4_C *)((int)local_4i + 16), (s16 *)((int)local_4i + 32), (s16 *)((int)local_4i + 34));
    local_4i->f24 = 1;
    local_4i->f28 = 0;
    local_4i->f1C = 0;
    local_4i->f26 = arg2->f02;
    *(int *)&local_4i += 48;
    *(Block16 *)local_4i = *(Block16 *)&local_18f;
    local_4i->f08 += arg3;
    func_007462F4(local_4i, (S_007462F4_C *)((int)local_4i + 16), (s16 *)((int)local_4i + 32), (s16 *)((int)local_4i + 34));
    local_4i->f24 = 1;
    local_4i->f28 = 0;
    local_4i->f1C = 0;
    local_4i->f26 = arg2->f02;
}

/* @draft 0x00749508 ff7 func_00749508 */
void func_00749508(void)
{
}

/* @draft 0x0074950D ff7 func_0074950D */
void func_0074950D(void)
{
    D_00DF5BEC = 1;
}

/* @draft 0x0074951C ff7 func_0074951C */
int func_0074951C(void)
{
    return D_00E1A2C4;
}

/* @draft 0x00749526 ff7 func_00749526 */
int func_00749526(s16 arg0, s16 arg1)
{
    S_007480BC_m4 *local_4i;

    for (local_4i = D_00DF5BE0; local_4i && (local_4i->f10 != arg0 || local_4i->f12 != arg1); local_4i = local_4i->f00) {
    }
    return (int)local_4i != 0;
}

/* @draft 0x0074956F ff7 func_0074956F */
void func_0074956F(void)
{
    int local_28k;
    int local_24i;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10n[2];
    int local_8h;
    int unused_4m;

    func_00758948((int)local_10n);
    local_14p = local_10n[0] - 0x4000 >> 15;
    local_1Ch = local_8h - 0x4000 >> 15;
    local_20g = func_007434F0();
    if (local_20g == 2) {
        local_14p -= 3;
        local_1Ch -= 2;
    }
    if (local_14p < 0) {
        local_14p += D_0095B1F0[local_20g];
    }
    if (local_1Ch < 0) {
        local_1Ch += D_0095B1F4[local_20g];
    }
    local_24i = D_0095B1F0[local_20g] * local_1Ch + local_14p;
    if (!local_20g) {
        if (D_00E1A29C > 0 && (local_14p >= 4 && (local_14p <= 5 && (local_1Ch >= 4 && local_1Ch <= 5)))) {
            local_24i = local_14p + local_1Ch * 2 + 51;
        }
        if (D_00E1A29C > 1 && (local_14p >= 4 && (local_14p <= 6 && (local_1Ch >= 3 && local_1Ch <= 4)))) {
            local_24i = (local_1Ch - 3) * 3 + local_14p + 63;
        }
        if (D_00E1A29C > 2 && (local_14p >= 5 && (local_14p <= 6 && local_1Ch >= 5))) {
            local_24i = local_14p + local_1Ch * 2 + 58;
        }
        if (D_00E1A29C > 3 && (local_14p >= 1 && (local_14p <= 3 && (local_1Ch >= 4 && local_1Ch <= 5)))) {
            local_24i = (local_1Ch - 4) * 3 + local_14p + 76;
        }
    }
    func_0074F57D(func_00742BC0(1, local_20g), local_24i * 0xb800 * 4, 0x2e000, D_00DF5BE4, 0);
    D_00E19F58 = (S_00747B22_m4 *)D_00DF5F30;
    D_00E1A210 = (S_00747B22_m4 *)&D_00DF5F10[0].f00;
    D_00DF5F28 = 0;
    for (local_18b = 0; local_18b < 2; local_18b++) {
        for (local_28k = 0; local_28k < 2; local_28k++) {
            D_00DF5F10[local_28k + local_18b * 2].f04 = local_20g == 2 ? ((local_1Ch + local_18b) % 4 + 2) * 9 + (local_14p + local_28k) % 3 + 3 : local_20g == 3 ? (local_1Ch + local_18b & 1) * 9 + (local_14p + local_28k & 1) : (local_1Ch + local_18b) % 7 * 9 + (local_14p + local_28k) % 9;
        }
    }
}

/* @draft 0x007497FD ff7 func_007497FD */
int func_007497FD(s16 arg0)
{
    S_00747B22_m4 *local_10i;
    S_00746E44_8 *local_Cd;
    S_00746E44_8 *local_8e;
    S_00747B22_m4 *local_4i;

    if (D_00E1A2A4) {
        func_00742B60(14);
    }
    local_Cd = 0;
    for (local_8e = D_00E1A20C; local_8e; local_Cd = local_8e, local_8e = local_8e->f00) {
    }
    if (local_Cd) {
        local_Cd->f00 = D_00E1A164;
        D_00E1A164 = D_00E1A20C;
        D_00E1A20C = 0;
    }
    local_10i = 0;
    for (local_4i = D_00E1A298; local_4i; local_10i = local_4i, local_4i = local_4i->f00) {
    }
    if (local_10i) {
        local_10i->f00 = D_00E19F58;
        D_00E19F58 = D_00E1A298;
        D_00E1A298 = 0;
    }
    local_10i = 0;
    local_4i = D_00E1A210;
    while (local_4i) {
        if ((u32)(int)local_4i >= (int)&D_00DF5F10[0].f00 + arg0 * 8) {
            if (local_10i) {
                local_10i->f00 = local_4i->f00;
            } else {
                D_00E1A210 = local_4i->f00;
            }
            local_4i->f00 = D_00E19F58;
            D_00E19F58 = local_4i;
            local_4i = local_10i ? local_10i->f00 : D_00E1A210;
        } else {
            local_10i = local_4i;
            local_4i = local_4i->f00;
        }
    }
    return (int)D_00DF5BE4 + arg0 * 0xb800;
}

/* @draft 0x0074994A ff7 func_0074994A */
void func_0074994A(int arg0)
{
    D_00E1A2A8 = 2;
    D_00E1A214 = arg0;
}

/* @draft 0x00749961 ff7 func_00749961 */
void func_00749961(int arg0)
{
    D_00E1A29C = arg0;
}

/* @draft 0x0074996E ff7 func_0074996E */
void func_0074996E(S_0074996E_8 *arg0)
{
    S_0074996E_mC *local_Cb;
    S_0074996E_m8 *local_8;
    S_0074996E_m4 *local_4i;

    local_8 = (S_0074996E_m8 *)(D_00E1A2B8->f0C + D_00DF5BF0->f00 * 8);
    local_Cb = (S_0074996E_mC *)(D_00E1A2B8->f0C + D_00DF5BF0->f01 * 8);
    local_4i = (S_0074996E_m4 *)(D_00E1A2B8->f0C + D_00DF5BF0->f02 * 8);
    arg0->f00 = local_8->f00 + local_Cb->f00 + local_4i->f00;
    arg0->f04 = local_8->f02 + local_Cb->f02 + local_4i->f02;
    arg0->f08 = local_8->f04 + local_Cb->f04 + local_4i->f04;
}
