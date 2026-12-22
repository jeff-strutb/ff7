#include "game.h"

/* @draft 0x005FF250 ff7 func_005FF250 */
s16 func_005FF250(S_00607093_8 *arg0)
{
    s16 local_4i;

    local_4i = 0;
    switch (arg0->f13) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x005FF2A9 ff7 func_005FF2A9 */
void func_005FF2A9(int arg0)
{
}

/* @draft 0x005FF2AE ff7 func_005FF2AE */
void func_005FF2AE(void)
{
    int local_8a;
    S_00607093_8 *local_4i;

    local_4i = (S_00607093_8 *)&D_00CAE388[0].f00;
    for (local_8a = 0; local_8a < 40; local_8a++) {
        if (local_4i->f00) {
            func_005FF905(local_4i);
        }
        *(int *)&local_4i += 120;
    }
}

/* @draft 0x005FF2FA ff7 func_005FF2FA */
void func_005FF2FA(void)
{
    int local_18;
    int local_14g;
    s16 local_10e;
    s16 local_Cg;
    S_00607093_8 *local_8g;
    int local_4i;

    local_18 = 0x400;
    local_4i = 480;
    local_8g = (S_00607093_8 *)&D_00CAE388[0].f00;
    for (local_14g = 0; local_14g < 40; local_14g++) {
        if (local_8g->f00) {
            if (!local_8g->f05 && local_8g->f00 & 0x10) {
                func_005FF600(local_8g);
            }
            if (local_8g->f05) {
                if (!D_00CADE70) {
                    if (local_8g->f05 == 255) {
                        local_8g->f05 = 80;
                        func_005FB44C(22, 3, local_8g->f48);
                        func_00606A0F((int)local_8g, 0);
                        D_00CADE70 = 1;
                        D_00CADE74 = local_14g;
                    }
                } else if (D_00CADE74 == local_14g) {
                    if (local_8g->f05 != 255) {
                        local_8g->f05 -= 2;
                        if (!local_8g->f05) {
                            local_8g->f05 = 0;
                            local_8g->f00 = 0;
                            D_00CADE70 = 0;
                            D_00CADE74 = 0xffff;
                            if (local_8g->f06 == 16 && !D_00CB0470) {
                                D_00CB0470 = 1;
                            }
                        } else {
                            func_005FF2A9((int)local_8g);
                        }
                    } else {
                        local_8g->f05 = 60;
                    }
                }
            } else {
                if (local_8g->f06 >= 16) {
                    if (local_18 >= local_8g->f4A) {
                        local_18 = local_8g->f4A;
                    }
                } else {
                    local_10e = local_8g->f4A + local_8g->f16 * 16;
                    if (local_4i <= local_10e) {
                        local_4i = local_10e;
                    }
                }
                if (!(local_8g->f00 & 4)) {
                    if (D_00C66300 <= 1 && !D_00CAE354) {
                        local_8g->f18 -= D_00C66964;
                        if (!local_8g->f18 || local_8g->f18 >= 0xff00) {
                            local_8g->f18 = local_8g->f1A;
                            func_005FF66C(local_8g, local_14g);
                        }
                    }
                } else {
                    if (D_00C66300 <= 1 && (!D_00C6449C && func_005FF250(local_8g))) {
                        func_005FF7D3(local_8g, local_14g);
                    }
                }
                func_005FF905(local_8g);
            }
        }
        *(int *)&local_8g += 120;
    }
    local_Cg = D_00CAE35C;
    if (local_18 <= 448) {
        D_00CAE35C = 96;
    } else {
        D_00CAE35C = 96 - (local_18 - 448) / 6;
    }
    if (D_00CAE35C < 88 && local_Cg >= 88) {
        func_005FB3C6(0, 1);
    }
    D_00C52198 = local_4i;
    if (D_00C52198 >= 928) {
        D_00C52198 = 928;
    }
}

/* @draft 0x005FF600 ff7 func_005FF600 */
void func_005FF600(S_00607093_8 *arg0)
{
    s16 local_4i;

    if (arg0->f1C) {
        arg0->f1C--;
        if (!arg0->f1C) {
            arg0->f00 = arg0->f00 & 0xef;
            if (arg0->f2A != 2) {
                arg0->f2A = 1;
                local_4i = func_00606DDB(arg0);
            }
        }
    }
}

/* @draft 0x005FF66C ff7 func_005FF66C */
void func_005FF66C(S_00607093_8 *arg0, int arg1)
{
    s16 local_4i;

    local_4i = arg0->f00;
    if (local_4i & 0x40) {
        func_005FF6B0(arg0);
    }
    if (!(local_4i & 0x50)) {
        func_005FFA20(arg0, arg1);
    }
}

/* @draft 0x005FF6B0 ff7 func_005FF6B0 */
void func_005FF6B0(S_00607093_8 *arg0)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 *local_4i;

    arg0->f00 = arg0->f00 & 0xbf;
    local_10i = *(s8 *)((char *)D_00C51DA0 + 14);
    local_4i = (s16 *)((int)D_00C51DA0 + 28);
    local_10i = *local_4i;
    local_8e = func_00607A75();
    if (local_8e != 255) {
        D_00C53350[local_8e].f00 = 0x8001;
        D_00C53350[local_8e].f02 = local_10i;
        D_00C53350[local_8e].f04 = arg0->f48;
        D_00C53350[local_8e].f06 = arg0->f4A;
        func_00607AB2(local_8e, local_10i);
    }
    func_005FB3C6(1, 4);
    local_Cd = arg0->f10;
    local_Cd += local_10i;
    if (local_Cd >= arg0->f11) {
        local_Cd = arg0->f11;
        arg0->f00 = arg0->f00 & 0xbf;
    }
    arg0->f10 = local_Cd;
    if (D_00C5202C != -1) {
        func_0060983D();
    }
}

/* @draft 0x005FF7D3 ff7 func_005FF7D3 */
void func_005FF7D3(S_00607093_8 *arg0, int arg1)
{
    s16 local_10i;
    s16 local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = func_00603059(arg0, arg0->f41);
    if (local_Cd != -1) {
        if (!arg0->f2D) {
            if (!D_00CAE388[D_00CAE388[arg1].f41].f2D) {
                arg0->f2D = 1;
            }
        } else if (!D_00C53C90) {
            local_8e = arg1;
            local_4i = D_00CAE388[arg1].f41;
            local_Cd = func_005FBC9F(local_8e, local_4i);
            if (local_Cd == 1) {
                arg0->f2D = 0;
                arg0->f2E = 120;
            }
            if (local_Cd == 2) {
                local_10i++;
            }
        }
    } else {
        arg0->f00 = 1;
        arg0->f41 = 255;
        arg0->f2D = 0;
        arg0->f2E = 0;
        arg0->f2F = 0;
        if (arg0->f06 < 16) {
            arg0->f34 = 0;
        } else {
            if (arg0->f24 & 0xff) {
                arg0->f24--;
            }
            func_00606AB1(arg0);
        }
    }
}

/* @draft 0x005FF905 ff7 func_005FF905 */
void func_005FF905(S_00607093_8 *arg0)
{
    u16 local_8a;
    u16 local_4i;

    local_8a = arg0->f38 & 0x1ff;
    if (arg0->f2C != 255) {
        if (!arg0->f2C) {
            local_4i = func_00606CAC(arg0);
            if (local_4i & 0x80) {
                if (!(arg0->f38 & 0x200)) {
                    local_8a += 16;
                    arg0->f38 = local_8a;
                    if (local_8a >= 511) {
                        arg0->f38 = 0x3ff;
                    }
                } else {
                    local_8a -= 16;
                    arg0->f38 = local_8a | 0x200;
                    if (local_8a >= 0xff00) {
                        arg0->f38 = 0;
                    }
                }
            }
        } else {
            arg0->f2C--;
        }
    }
    if (arg0->f06 < 16) {
        arg0->f36 = arg0->f34;
    } else {
        arg0->f36 = arg0->f34;
    }
}

/* @draft 0x005FFA20 ff7 func_005FFA20 */
void func_005FFA20(S_00607093_8 *arg0, int arg1)
{
    D_00C52A70 = arg0->f3A;
    D_00C52A74 = arg0->f3B;
    D_00C66940 = arg0->f48;
    D_00C66942 = arg0->f4A;
    D_00C66944 = arg0->f4C;
    D_00C52A68 = arg0->f50;
    D_00C52A6A = arg0->f52;
    D_00C52A6C = arg0->f54;
    if (arg0->f41 == 255) {
        switch (arg0->f13) {
        case 0:
            break;
        case 1:
            func_00600EF8(arg0);
            break;
        case 2:
            func_00601601(arg0);
            break;
        case 3:
        case 4:
            func_00600D61(arg0);
            break;
        case 5:
            func_00601631(arg0);
            break;
        case 6:
            func_00601800(arg0);
            break;
        case 7:
            func_005FFEB5(arg0);
        }
    } else {
        arg0->f04 = arg0->f04 & 0xfd;
    }
}

/* @draft 0x005FFB46 ff7 func_005FFB46 */
void func_005FFB46(S_00607093_8 *arg0)
{
    u16 local_4i;

    local_4i = arg0->f3A & 0xff;
    local_4i += arg0->f58;
    arg0->f3A = local_4i;
    local_4i = local_4i >> 8;
    if (local_4i) {
        if (local_4i >= 128) {
            local_4i |= 0xff00;
        }
        arg0->f48 += local_4i;
        arg0->f50 += local_4i;
    }
    local_4i = arg0->f3B & 0xff;
    local_4i += arg0->f5A;
    arg0->f3B = local_4i;
    local_4i = local_4i >> 8;
    if (local_4i) {
        if (local_4i >= 128) {
            local_4i |= 0xff00;
        }
        arg0->f4A += local_4i;
        arg0->f52 += local_4i;
    }
}

/* @draft 0x005FFC59 ff7 func_005FFC59 */
void func_005FFC59(S_00607093_8 *arg0, int arg1)
{
    s16 local_Cb;
    s16 local_8;
    S_00607093_8 *local_4i;

    local_8 = 0xffff;
    if (arg0->f06 < 16) {
        if (func_005FF250(arg0)) {
            local_8 = func_00602B01(arg0, 20, 40);
        }
    } else {
        local_8 = func_00602B01(arg0, 0, 20);
    }
    if (local_8 != -1) {
        local_4i = (S_00607093_8 *)(local_8 * 120 + (int)&D_00CAE388[0].f00);
        local_Cb = (arg0->f00 | local_4i->f00) & 4;
        if (func_005FF250(arg0)) {
            arg0->f00 = arg0->f00 | 4;
            func_005FC49B(arg0->f48, arg0->f4A, local_4i->f48, local_4i->f4A);
            arg0->f58 = D_00C6697C;
            arg0->f5A = D_00C66980;
            arg0->f34 = func_005FC5F4((S_005FC5F4_8 *)((int)arg0 + 88));
            if (arg0->f41 == 255) {
                arg0->f41 = local_8;
            }
        }
        if (func_005FF250(local_4i)) {
            local_4i->f00 = local_4i->f00 | 4;
            func_005FC49B(local_4i->f48, local_4i->f4A, arg0->f48, arg0->f4A);
            local_4i->f58 = D_00C6697C;
            local_4i->f5A = D_00C66980;
            local_4i->f34 = func_005FC5F4((S_005FC5F4_8 *)((int)local_4i + 88));
            if (local_4i->f41 == 255) {
                local_4i->f41 = arg1;
            }
        }
        if (arg0->f06 < 16) {
            D_00C66918 = arg0->f48;
            D_00C6691A = arg0->f4A;
            D_00C6636C = arg1;
            local_8 = ((int)arg0 - (int)&D_00CAE388[0].f00) / 120;
        } else {
            D_00C66918 = local_4i->f48;
            D_00C6691A = local_4i->f4A;
            D_00C6636C = local_8;
            local_8 = ((int)local_4i - (int)&D_00CAE388[0].f00) / 120;
        }
        if (!local_Cb) {
            func_00602732(0, local_8);
        }
    }
}

/* @draft 0x005FFEB5 ff7 func_005FFEB5 */
s16 func_005FFEB5(S_00607093_8 *arg0)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    if (arg0->f06 == 19 && func_006010B5(arg0) == 1) {
        return 0;
    }
    local_Cd = 0;
    switch (arg0->f02) {
    case 0:
        arg0->f02 = 1;
        arg0->f04 = 1;
        if (arg0->f2A) {
            arg0->f2A = 0;
            arg0->f04 = 0;
            local_Cd++;
        }
        break;
    case 1:
        if (!arg0->f1E) {
            local_8e = func_00600860(arg0);
        } else {
            arg0->f1E--;
            local_8e = 0xffff;
        }
        if (local_8e == -1) {
            if (arg0->f2A != 1) {
                arg0->f2A = 1;
                arg0->f04 = arg0->f04 | 1;
                local_Cd++;
            }
        } else {
            arg0->f40 = local_8e;
            arg0->f04 = arg0->f04 | 2;
            arg0->f02 = 3;
            D_00C66918 = D_00CAE388[local_8e].f48;
            D_00C6691A = D_00CAE388[local_8e].f4A;
            func_006033B1(arg0);
        }
        break;
    case 2:
        arg0->f04 = 2;
        break;
    case 3:
        if (arg0->f00 & 0x20) {
            if (arg0->f40 != 255) {
                arg0->f40 = 255;
                arg0->f1E = arg0->f1A;
                arg0->f02 = 1;
                func_00600D0B(arg0);
            }
        } else {
            local_10i = func_0060077B(arg0);
            if (local_10i == -2) {
                func_00600D0B(arg0);
            }
        }
    }
    if (local_Cd) {
        local_4i = func_00606DDB(arg0);
    }
    func_00600122(arg0);
    if (arg0->f0A >= 204 && (arg0->f0A <= 207 && !D_00CB0470)) {
        D_00CB0470 = 2;
    }
    if (arg0->f50 == 48 && (arg0->f52 == -96 && !D_00CB0470)) {
        D_00CB0470 = 2;
    }
    return 0;
}

/* @draft 0x00600122 ff7 func_00600122 */
void func_00600122(S_00607093_8 *arg0)
{
    int local_8a;
    int unused_4m;

    local_8a = ((int)arg0 - (int)&D_00CAE388[0].f00) / 120;
    if (arg0->f26 | arg0->f28) {
        func_00600186(arg0);
    }
    if (func_005FF250(arg0)) {
        func_005FFC59(arg0, local_8a);
    }
}

/* @draft 0x00600186 ff7 func_00600186 */
void func_00600186(S_00607093_8 *arg0)
{
    if (arg0->f58 | arg0->f5A) {
        func_005FFB46(arg0);
        func_006001B7(arg0);
    }
}

/* @draft 0x006001B7 ff7 func_006001B7 */
void func_006001B7(S_00607093_8 *arg0)
{
    int unused_8d;
    s16 local_4i;

    local_4i = func_0060A6EE(arg0, arg0->f0A);
    if (arg0->f00 & 0x20) {
        if (local_4i != arg0->f0A) {
            local_4i = func_0060A7B4(arg0);
            if (local_4i != -1) {
                arg0->f0A = local_4i;
                func_00606A6B(arg0);
            } else {
                func_006004E7(arg0);
            }
        } else {
            func_006003FC(arg0);
            func_005FFB46(arg0);
            local_4i = func_0060A7B4(arg0);
            if (local_4i != -1) {
                arg0->f0A = local_4i;
                func_00606A6B(arg0);
                arg0->f00 = arg0->f00 & 0xdf;
            } else {
                func_006004E7(arg0);
            }
        }
    } else if (local_4i != arg0->f0A) {
        local_4i = func_0060A7B4(arg0);
        if (local_4i != -1) {
            arg0->f0A = local_4i;
            func_00606A6B(arg0);
        } else {
            func_006004E7(arg0);
        }
    }
    if (arg0->f26 == arg0->f48) {
        arg0->f58 = 0;
    }
    if (arg0->f28 == arg0->f4A) {
        arg0->f5A = 0;
    }
    if (!(arg0->f58 | arg0->f5A)) {
        arg0->f28 = 0;
        arg0->f26 = 0;
        if (arg0->f06 >= 16) {
            func_00606AB1(arg0);
        } else {
            arg0->f02 = 0;
            arg0->f04 = arg0->f04 & 0xfe;
            arg0->f58 = 0;
            arg0->f5A = 0;
            arg0->f5C = 0;
            if (D_00C5202C == -1) {
                D_00C5202C = ((int)arg0 - (int)&D_00CAE388[0].f00) / 120;
                func_0060983D();
                D_00C5202C = 0xffff;
            }
            func_00602732(3, ((int)arg0 - (int)&D_00CAE388[0].f00) / 120);
        }
    }
}

/* @draft 0x006003FC ff7 func_006003FC */
void func_006003FC(S_00607093_8 *arg0)
{
    if (arg0->f06 >= 16) {
        if (arg0->f24 & 0xff) {
            arg0->f24--;
        }
        func_00606AB1(arg0);
    } else {
        arg0->f58 = 0;
        arg0->f5A = 0;
        arg0->f5C = 0;
        if (arg0->f26 | arg0->f28) {
            func_005FC49B(arg0->f48, arg0->f4A, arg0->f26, arg0->f28);
            arg0->f58 = D_00C6697C;
            arg0->f5A = D_00C66980;
        }
        arg0->f34 = func_005FC5F4((S_005FC5F4_8 *)((int)arg0 + 88));
    }
    arg0->f00 = arg0->f00 & 0xf7;
}

/* @draft 0x006004E7 ff7 func_006004E7 */
void func_006004E7(S_00607093_8 *arg0)
{
    s16 local_4i;

    func_005FFB46(arg0);
    func_005FFB46(arg0);
    local_4i = func_0060A7B4(arg0);
    if (local_4i != -1) {
        arg0->f0A = local_4i;
        func_00606A6B(arg0);
        func_006005B8(arg0);
        func_005FFB46(arg0);
    } else {
        arg0->f00 = arg0->f00 | 0x20;
        func_006005B8(arg0);
        local_4i = func_0060A91A(arg0);
        if (!local_4i) {
            local_4i = func_00600626(arg0);
        }
        if (!local_4i) {
            func_006005B8(arg0);
        } else {
            func_005FFB46(arg0);
        }
    }
}

/* @draft 0x006005B8 ff7 func_006005B8 */
void func_006005B8(S_00607093_8 *arg0)
{
    arg0->f3A = D_00C52A70;
    arg0->f3B = D_00C52A74;
    arg0->f48 = D_00C66940;
    arg0->f4A = D_00C66942;
    arg0->f4C = D_00C66944;
    arg0->f50 = D_00C52A68;
    arg0->f52 = D_00C52A6A;
    arg0->f54 = D_00C52A6C;
}

/* @draft 0x00600626 ff7 func_00600626 */
s16 func_00600626(S_00607093_8 *arg0)
{
    s16 local_4i;

    local_4i = func_0060070C(arg0, -128);
    if (local_4i != -1) {
        return local_4i;
    }
    local_4i = func_0060070C(arg0, 128);
    if (local_4i != -1) {
        return local_4i;
    }
    local_4i = func_0060070C(arg0, -0x420);
    if (local_4i != -1) {
        return local_4i;
    }
    local_4i = func_0060070C(arg0, 0x420);
    if (local_4i != -1) {
        return local_4i;
    }
    local_4i = func_0060070C(arg0, -0x720);
    if (local_4i != -1) {
        return local_4i;
    }
    local_4i = func_0060070C(arg0, 0x720);
    if (local_4i != -1) {
        return local_4i;
    }
    return 0;
}

/* @draft 0x0060070C ff7 func_0060070C */
int func_0060070C(S_00607093_8 *arg0, s16 arg1)
{
    func_006005B8(arg0);
    func_005FC74E(arg0->f34 + arg1 & 0xfff);
    arg0->f58 = D_00C6697C;
    arg0->f5A = D_00C66980;
    func_005FFB46(arg0);
    func_005FFB46(arg0);
    return ((int (*)(int))func_0060A7B4)((int)arg0);
}

/* @draft 0x0060077B ff7 func_0060077B */
s16 func_0060077B(S_00607093_8 *arg0)
{
    s16 local_4i;

    local_4i = arg0->f40;
    if (local_4i != -1 && (arg0->f02 == 3 || arg0->f02 == 5)) {
        if (D_00CAE388[local_4i].f00) {
            D_00C66918 = D_00CAE388[local_4i].f48;
            D_00C6691A = D_00CAE388[local_4i].f4A;
            func_006033B1(arg0);
            return local_4i;
        }
        arg0->f00 = 1;
        arg0->f02 = 0;
        arg0->f04 = 0;
        arg0->f26 = 0;
        arg0->f28 = 0;
        arg0->f2D = 0;
        arg0->f2E = 0;
        arg0->f3E = 0;
        arg0->f41 = 255;
        arg0->f40 = 255;
        return 0xfffe;
    }
    return -1;
}

/* @draft 0x00600860 ff7 func_00600860 */
s16 func_00600860(S_00607093_8 *arg0)
{
    s16 local_8a;
    s16 local_4i;

    switch (arg0->f20) {
    case 1:
        local_4i = func_00600C2B(arg0);
        break;
    case 2:
        local_4i = func_00600C2B(arg0);
        if (local_4i != -1) {
            local_8a = func_00600B41((S_00600B41_mC *)&D_00C52030[0].f00, D_00CAE348);
            if (local_8a != -1) {
                local_4i = local_8a;
            }
        }
        break;
    case 3:
        local_4i = func_00600C2B(arg0);
        if (local_4i != -1) {
            local_8a = func_00600A44(arg0, &D_00C52030[0].f00, D_00CAE348);
            if (local_8a != -1) {
                local_8a = func_00600B41((S_00600B41_mC *)&D_00CADEC0[0].f00, D_00C66954);
                if (local_8a != -1) {
                    local_4i = local_8a;
                }
            } else {
                local_8a = func_00600B41((S_00600B41_mC *)&D_00C52030[0].f00, D_00CAE348);
                if (local_8a != -1) {
                    local_4i = local_8a;
                }
            }
        }
        break;
    case 4:
        if (D_00CADE54 == 1) {
            arg0->f20 = 0;
            arg0->f04 = 1;
            arg0->f02 = 1;
            local_8a = arg0->f24 >> 8 & 0xf;
            arg0->f40 = 255;
            arg0->f41 = 255;
            if (local_8a == 6) {
                local_8a = 514;
            } else {
                local_8a = 0xa02;
            }
            arg0->f24 = local_8a;
            func_00606AB1(arg0);
            local_4i = 0xffff;
        } else {
            func_005FFC59(arg0, ((int)arg0 - (int)&D_00CAE388[0].f00) / 120);
            local_4i = func_00600C2B(arg0);
        }
        break;
    default:
        local_4i = 0xffff;
    }
    return local_4i;
}

/* @draft 0x00600A44 ff7 func_00600A44 */
s16 func_00600A44(S_00607093_8 *arg0, int *arg1, s16 arg2)
{
    s16 local_18;
    s16 local_14g;
    s16 local_10e;
    int *local_Cg;
    s16 local_8g;
    S_00600A44_m4 *local_4i;

    if (!arg2) {
        return -1;
    }
    D_00C66954 = 0;
    local_8g = 0xffff;
    local_10e = 0;
    local_Cg = arg1;
    switch (arg0->f06) {
    case 17:
        local_18 = 3;
        break;
    case 18:
        local_18 = 4;
        break;
    case 19:
        local_18 = 2;
        break;
    default:
        local_18 = 0;
    }
    for (local_14g = 0; local_14g < arg2; local_14g++) {
        local_4i = (S_00600A44_m4 *)*local_Cg;
        if (local_4i->f06 == local_18) {
            D_00CADEC0[D_00C66954].f00 = (int)local_4i;
            D_00CADEC0[D_00C66954].f04 = local_18;
            D_00C66954++;
            local_8g = D_00C66954;
        }
        local_Cg += 2;
    }
    return local_8g;
}

/* @draft 0x00600B41 ff7 func_00600B41 */
s16 func_00600B41(S_00600B41_mC *arg0, s16 arg1)
{
    s16 local_18;
    s16 local_14g;
    s16 local_10e;
    S_00600B41_mC *local_Cg;
    s16 local_8g;
    S_00600B41_m4 *local_4i;

    if (!arg1) {
        return -1;
    }
    D_00C64528 = 0;
    local_8g = 0xffff;
    local_10e = 0;
    local_Cg = arg0;
    for (local_14g = 0; local_14g < arg1; local_14g++) {
        local_4i = local_Cg->f00;
        local_18 = local_4i->f11 - local_4i->f10;
        if (local_18) {
            D_00CADD50[D_00C64528].f00 = (int)local_4i;
            D_00CADD50[D_00C64528].f04 = local_Cg->f04;
            D_00C64528++;
            if (local_10e <= local_18) {
                local_10e = local_18;
                local_8g = local_Cg->f04;
            }
        }
        local_Cg++;
    }
    return local_8g;
}

/* @draft 0x00600C2B ff7 func_00600C2B */
s16 func_00600C2B(S_00607093_8 *arg0)
{
    s16 local_80f;
    int local_7Cb[30];
    S_006014B5_m8 *local_4i;

    if (!arg0->f3E) {
        arg0->f3E = ((int)arg0 - (int)&D_00CAE388[0].f00) / 120 + 20 & 7;
        if (arg0->f41 == 255 && (local_4i = (S_006014B5_m8 *)(int)local_7Cb, local_4i->f48 = arg0->f48, local_4i->f4A = arg0->f4A - arg0->f16 * 4, local_4i->f4C = arg0->f4C, local_4i->f23 = arg0->f16 * 16, local_4i->f22 = local_4i->f23, (local_80f = func_00602CFE(local_4i, 0, 20)) != -1)) {
            return local_80f;
        }
    } else {
        arg0->f3E--;
    }
    return -1;
}

/* @draft 0x00600D0B ff7 func_00600D0B */
void func_00600D0B(S_00607093_8 *arg0)
{
    if (arg0->f24 & 0xff) {
        arg0->f24--;
    }
    func_00606AB1(arg0);
    if (arg0->f28 >= arg0->f4A) {
        func_00606AB1(arg0);
    }
}

/* @draft 0x00600D61 ff7 func_00600D61 */
void func_00600D61(S_00607093_8 *arg0)
{
    s16 local_Cb;
    u16 local_8;
    s16 local_4i;

    local_8 = 0;
    switch (arg0->f02) {
    case 0:
        if (arg0->f3E) {
            arg0->f3E--;
        } else {
            arg0->f02 = 2;
            arg0->f2A = 2;
            arg0->f04 = arg0->f04 | 2;
            local_8++;
        }
        break;
    case 2:
        if (arg0->f2C == 255) {
            if (!arg0->f2E) {
                local_Cb = func_00605DB3((S_00605DB3_8 *)arg0, 24);
                if (local_Cb != -1) {
                    arg0->f2E = local_Cb;
                }
            } else if (!D_00CAE388[arg0->f2E].f00) {
                arg0->f02 = 4;
                arg0->f2A = 5;
                arg0->f2E = 0;
                arg0->f3E = arg0->f3C;
                arg0->f04 = arg0->f04 & 0xfd;
                local_8++;
            }
        }
        break;
    case 4:
        if (arg0->f3E) {
            arg0->f3E--;
        } else {
            arg0->f3E = arg0->f3D;
            arg0->f02 = 0;
            arg0->f2A = 0;
            arg0->f2E = 0;
            local_8++;
        }
    }
    if (local_8) {
        local_4i = func_00606DDB(arg0);
    }
}

/* @draft 0x00600EF8 ff7 func_00600EF8 */
void func_00600EF8(S_00607093_8 *arg0)
{
    func_00600F15(arg0);
    func_00600122(arg0);
}

/* @draft 0x00600F15 ff7 func_00600F15 */
void func_00600F15(S_00607093_8 *arg0)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    local_8 = 0;
    switch (arg0->f02) {
    case 0:
        if (arg0->f2A) {
            arg0->f2A = 0;
            arg0->f04 = 0;
            local_8++;
            arg0->f41 = 255;
            arg0->f5A = 0;
            arg0->f58 = 0;
            arg0->f28 = 0;
            arg0->f26 = 0;
        }
        break;
    case 1:
        if (arg0->f2A != 1) {
            arg0->f2A = 1;
            arg0->f04 = arg0->f04 | 1;
            local_8++;
        }
        break;
    case 3:
        if (arg0->f2A != 1) {
            arg0->f2A = 1;
            arg0->f04 = arg0->f04 | 1;
            local_8++;
        }
        local_Cb = func_0060077B(arg0);
        break;
    case 4:
        if (arg0->f2A != 6) {
            arg0->f2A = 6;
            arg0->f04 = arg0->f04 | 4;
            local_8++;
        }
        break;
    case 5:
        if (arg0->f2A != 1) {
            arg0->f2A = 1;
            arg0->f04 = arg0->f04 | 1;
            local_8++;
        }
        local_Cb = func_0060077B(arg0);
    }
    if (local_8) {
        local_4i = func_00606DDB(arg0);
    }
}

/* @draft 0x006010B5 ff7 func_006010B5 */
s16 func_006010B5(S_00607093_8 *arg0)
{
    s16 local_4i;

    local_4i = 0;
    if (arg0->f04 & 0x80) {
        if (arg0->f3E) {
            arg0->f3E--;
        } else {
            arg0->f04 = arg0->f04 & 0x7f;
            func_006003FC(arg0);
        }
        local_4i++;
    } else if (arg0->f40 != 255) {
        if (arg0->f3E) {
            arg0->f3E--;
        } else {
            if (!func_00601245(arg0)) {
                arg0->f26 = D_00CAE388[arg0->f40].f48;
                arg0->f28 = D_00CAE388[arg0->f40].f4A;
                func_006003FC(arg0);
            } else {
                local_4i++;
            }
        }
    } else if (arg0->f3E) {
        arg0->f3E--;
    } else if (((int)arg0 - (int)&D_00CAE388[0].f00) / 120 < 20) {
        if (!arg0->f02 && func_006014B5(arg0) == 1) {
            local_4i++;
        }
    } else {
        if (func_006014B5(arg0) == 1) {
            local_4i++;
        }
    }
    return local_4i;
}

/* @draft 0x00601245 ff7 func_00601245 */
s16 func_00601245(S_00607093_8 *arg0)
{
    int local_88g[30];
    s16 local_10d;
    s16 local_Cf;
    S_006014B5_m8 *local_8f;
    S_00607093_8 *local_4i;

    local_8f = (S_006014B5_m8 *)(int)local_88g;
    local_8f->f48 = arg0->f48;
    local_8f->f4A = arg0->f4A;
    local_8f->f4C = arg0->f4C;
    local_8f->f23 = arg0->f14;
    local_8f->f22 = local_8f->f23;
    if (((int)arg0 - (int)&D_00CAE388[0].f00) / 120 < 20) {
        local_10d = func_00602CFE(local_8f, 20, 40);
    } else {
        local_10d = func_00602CFE(local_8f, 0, 20);
    }
    if (D_00CAE348) {
        for (local_Cf = 0; local_Cf < D_00CAE348; local_Cf++) {
            local_4i = (S_00607093_8 *)D_00C52030[local_Cf].f00;
            if ((int)local_4i == arg0->f40 * 120 + (int)&D_00CAE388[0].f00 && func_0060139F((S_00605DB3_8 *)arg0, arg0->f40) == 1) {
                arg0->f04 = arg0->f04 | 0x80;
                arg0->f3E = arg0->f3C;
                arg0->f2A = 2;
                func_00606DDB(arg0);
                return 1;
            }
        }
    }
    arg0->f3E = arg0->f3D;
    return 0;
}

/* @draft 0x0060139F ff7 func_0060139F */
s16 func_0060139F(S_00605DB3_8 *arg0, int arg1)
{
    s16 local_8a;
    S_0060139F_m4 *local_4i;

    local_8a = func_00605DB3(arg0, 24);
    if (local_8a != -1) {
        arg0->f2E = local_8a;
        local_4i = (S_0060139F_m4 *)(arg1 * 120 + (int)&D_00CAE388[0].f00);
        func_005FC49B(arg0->f48, arg0->f4A, local_4i->f48, local_4i->f4A);
        arg0->f58 = D_00C6697C;
        arg0->f5A = D_00C66980;
        arg0->f34 = func_005FC5F4((S_005FC5F4_8 *)((int)arg0 + 88));
        D_00CAE388[local_8a].f58 = D_00C6697C;
        D_00CAE388[local_8a].f5A = D_00C66980;
        D_00CAE388[local_8a].f60 = 0x400;
        D_00CAE388[local_8a].f62 = arg0->f34;
        arg0->f5A = 0;
        arg0->f58 = 0;
        arg0->f28 = 0;
        arg0->f26 = 0;
        return 1;
    }
    return 0;
}

/* @draft 0x006014B5 ff7 func_006014B5 */
s16 func_006014B5(S_00607093_8 *arg0)
{
    int local_88g[30];
    s16 local_10d;
    s16 local_Cf;
    S_006014B5_m8 *local_8f;
    S_00607093_8 *local_4i;

    local_8f = (S_006014B5_m8 *)(int)local_88g;
    local_8f->f48 = arg0->f48;
    local_8f->f4A = arg0->f4A;
    local_8f->f4C = arg0->f4C;
    local_8f->f23 = arg0->f14;
    local_8f->f22 = local_8f->f23;
    if (((int)arg0 - (int)&D_00CAE388[0].f00) / 120 < 20) {
        local_10d = func_00602CFE(local_8f, 20, 40);
    } else {
        local_10d = func_00602CFE(local_8f, 0, 20);
    }
    if (D_00CAE348) {
        for (local_Cf = 0; local_Cf < D_00CAE348; local_Cf++) {
            local_4i = (S_00607093_8 *)D_00C52030[local_Cf].f00;
            if (func_0060139F((S_00605DB3_8 *)arg0, ((int)local_4i - (int)&D_00CAE388[0].f00) / 120) == 1) {
                arg0->f04 = arg0->f04 | 0x80;
                arg0->f3E = arg0->f3C;
                arg0->f2A = 2;
                func_00606DDB(arg0);
                return 1;
            }
        }
    }
    arg0->f3E = arg0->f3D;
    return 0;
}

/* @draft 0x00601601 ff7 func_00601601 */
void func_00601601(S_00607093_8 *arg0)
{
    if (!func_006010B5(arg0)) {
        func_00600F15(arg0);
        func_00600122(arg0);
    }
}

/* @draft 0x00601631 ff7 func_00601631 */
void func_00601631(S_00607093_8 *arg0)
{
    func_0060165A(arg0);
    func_00600F15(arg0);
    func_00600122(arg0);
}

/* @draft 0x0060165A ff7 func_0060165A */
void func_0060165A(S_00607093_8 *arg0)
{
    s16 local_Cb;
    s16 local_8;
    S_00607093_8 *local_4i;

    if (arg0->f04 & 4) {
        if (!D_00CAE388[arg0->f40].f00) {
            arg0->f04 = 0;
            arg0->f5A = 0;
            arg0->f58 = 0;
            arg0->f28 = 0;
            arg0->f26 = 0;
            D_00CAE348 = 0;
        }
        func_00602B01(arg0, 0, 19);
        local_Cb = 0;
        if (D_00CAE348) {
            for (local_8 = 0; local_8 < D_00CAE348; local_8++) {
                local_4i = (S_00607093_8 *)D_00C52030[local_8].f00;
                if ((int)local_4i == arg0->f40 * 120 + (int)&D_00CAE388[0].f00) {
                    arg0->f04 = arg0->f04 & 0xfe;
                    arg0->f02 = 4;
                    arg0->f5A = 0;
                    arg0->f58 = 0;
                    arg0->f28 = 0;
                    arg0->f26 = 0;
                    if (local_4i->f10 < local_4i->f11) {
                        local_4i->f00 = local_4i->f00 | 0x40;
                        arg0->f18 = arg0->f1A * arg0->f3C;
                        local_Cb++;
                    } else {
                        arg0->f04 = 0;
                    }
                }
            }
        }
        if (!local_Cb && !(arg0->f04 & 1)) {
            arg0->f04 = 0;
            arg0->f02 = 0;
            func_00606DDB(arg0);
        }
    }
}

/* @draft 0x00601800 ff7 func_00601800 */
void func_00601800(S_00607093_8 *arg0)
{
    s16 local_4i;

    if (arg0->f02 == 10) {
        if (arg0->f2A != 6) {
            arg0->f2A = 6;
            func_00606DDB(arg0);
        } else if (arg0->f2C == 255) {
            arg0->f2A = 0;
            func_00606DDB(arg0);
            arg0->f02 = 0;
            local_4i = func_00605DB3((S_00605DB3_8 *)arg0, 11);
            if (local_4i != -1) {
                arg0->f24 = 128;
                D_00CAE388[local_4i].f60 = 384;
                D_00CAE388[local_4i].f41 = ((int)arg0 - (int)&D_00CAE388[0].f00) / 120;
            }
        }
    } else {
        func_00600F15(arg0);
        func_00600122(arg0);
    }
}

/* WHAT IT DOES: Gives a unit's value f12 as it counts against another unit.
 * HOW: Looks up a percentage in the loaded data, in the table whose offset is at 24, by the kinds of both
 *      units, 20 to a row, and takes that part of the first unit's value.
 * Entry: the unit whose value is taken, and the other unit.
 * Exit: the value, cut to a byte. */
/* @implements 0x006018D0 ff7 func_006018D0 */
s16 func_006018D0(S_00607093_8 *arg0, S_00607093_8 *arg1)
{
    u16 *local_Cb;
    u8 *local_8;
    u8 local_4i;

    local_Cb = (u16 *)((int)D_00C51DA0 + 24);
    local_8 = (u8 *)((int)D_00C51DA0 + (*local_Cb & 0xffff));
    local_8 += arg0->f43 * 20 + arg1->f43;
    local_4i = *local_8;
    if (local_4i) {
        local_4i = arg0->f12 * local_4i / 100;
    } else {
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x00601957 ff7 func_00601957 */
void func_00601957(S_0040AA70_m8 *arg0, int arg1)
{
    int unused_B4n;
    int local_B0c[3];
    int local_A4p[8];
    s16 local_84g;
    S_00663133_8 *local_80e;
    int local_7C[13];
    s16 local_48c[2];
    s16 local_44d;
    int unused_40m;
    S_00663133_8 *local_3Cf;
    int local_38[8];
    s16 local_18a[2];
    s16 local_14n;
    S_00663133_8 *local_10o;
    s16 local_Ck[2];
    s16 local_8i;
    S_00601957_m4 *local_4i;

    local_3Cf = (S_00663133_8 *)(int)local_7C;
    func_00661F59();
    D_00C521A8 = 0;
    D_00C521AA = 0;
    D_00C521AC = 0;
    D_00C52A80 = 0;
    D_00C52A82 = 0;
    D_00C52A84 = 0;
    D_00C662E8 = 0;
    D_00C662EC = 0;
    D_00C662F0 = 0;
    local_18a[0] = 0;
    local_18a[1] = 0;
    local_14n = 0;
    local_Ck[0] = 0;
    local_Ck[1] = 0;
    local_8i = 0;
    local_10o = (S_00663133_8 *)(int)local_A4p;
    local_80e = (S_00663133_8 *)(int)local_38;
    func_0066239E((P_00B3F1F0 *)&D_00C521A8, local_3Cf);
    func_00663226((S_00660E0B_8 *)local_3Cf, (S_00663226_C *)&D_00C662E8);
    func_00663133(local_3Cf);
    func_006631C7((S_00660E0B_8 *)local_3Cf);
    local_4i = (S_00601957_m4 *)&D_00CAE388[0].f00;
    for (local_84g = 0; local_84g < 40; local_84g++, *(int *)&local_4i += 120) {
        if (!local_4i->f00) {
            continue;
        }
        if (local_4i->f4A > D_00C52A88 + 240 || local_4i->f4A < D_00C52A88) {
            continue;
        }
        if (local_4i->f48 > D_00C52A7C + 320 || local_4i->f48 < D_00C521B0) {
            continue;
        }
        func_00661F59();
        local_18a[1] = -local_4i->f36;
        if (local_84g < 20) {
            local_48c[0] = -local_4i->f60;
        } else {
            local_48c[0] = local_4i->f60;
        }
        local_48c[1] = -local_4i->f62;
        local_44d = local_4i->f64;
        func_0066239E((P_00B3F1F0 *)(int)local_48c, local_10o);
        local_48c[0] = local_4i->f50 + 256 - D_00C52A7C - 160;
        local_48c[1] = local_4i->f52 + 512 - D_00C52A88 - 104;
        local_44d = local_4i->f54;
        func_0066298C((P_009E5084 *)(int)local_48c, (P_00A21A58 *)((int)local_10o + 18), (int *)(int)local_B0c);
        func_00663133(local_10o);
        func_006631C7((S_00660E0B_8 *)local_10o);
        func_0066239E((P_00B3F1F0 *)(int)local_18a, local_80e);
        func_00661CF3((S_005D2B8F_C *)local_80e);
        func_00662E50((S_005D2B8F_C *)local_80e, (P_00A97BB4 *)((int)local_4i + 104));
        func_0066298C((P_009E5084 *)(int)local_Ck, (P_00A21A58 *)((int)local_80e + 18), (int *)(int)local_B0c);
        func_00663133(local_80e);
        func_006631C7((S_00660E0B_8 *)local_80e);
        if (local_4i->f05 && D_00CADE74 == local_84g) {
            func_005FA489(arg0, local_4i, (S_005D2B8F_C *)local_80e, 1, 2);
        } else {
            func_005FA489(arg0, local_4i, (S_005D2B8F_C *)local_80e, 0, 0);
        }
        func_00661F07();
    }
    for (local_84g = 40; local_84g < 52; local_84g++) {
        local_4i = (S_00601957_m4 *)(local_84g * 120 + (int)&D_00CAE388[0].f00);
        if (!local_4i->f00) {
            continue;
        }
        func_00661F59();
        local_18a[1] = -local_4i->f36;
        local_48c[0] = -local_4i->f60;
        if (local_4i->f06 == 24) {
            if (local_4i->f62 > 0x400 && local_4i->f62 < 0xc00) {
                local_48c[1] = local_4i->f62;
            } else {
                local_48c[1] = -local_4i->f62;
            }
        } else {
            local_48c[1] = local_4i->f62;
        }
        local_44d = local_4i->f64;
        func_0066239E((P_00B3F1F0 *)(int)local_48c, local_10o);
        local_48c[0] = local_4i->f50 + 256 - D_00C52A7C - 160;
        local_48c[1] = local_4i->f52 + 512 - D_00C52A88 - 104;
        local_44d = local_4i->f54;
        func_0066298C((P_009E5084 *)(int)local_48c, (P_00A21A58 *)((int)local_10o + 18), (int *)(int)local_B0c);
        func_00663133(local_10o);
        func_006631C7((S_00660E0B_8 *)local_10o);
        func_0066239E((P_00B3F1F0 *)(int)local_18a, local_80e);
        func_00661CF3((S_005D2B8F_C *)local_80e);
        func_00662E50((S_005D2B8F_C *)local_80e, (P_00A97BB4 *)((int)local_4i + 104));
        func_0066298C((P_009E5084 *)(int)local_Ck, (P_00A21A58 *)((int)local_80e + 18), (int *)(int)local_B0c);
        func_00663133(local_80e);
        func_006631C7((S_00660E0B_8 *)local_80e);
        func_005FA489(arg0, local_4i, (S_005D2B8F_C *)local_80e, 0, 0);
        func_00661F07();
    }
    for (local_84g = 67; local_84g < 70; local_84g++) {
        local_4i = (S_00601957_m4 *)(local_84g * 120 + (int)&D_00CAE388[0].f00);
        if (!local_4i->f00) {
            continue;
        }
        func_00661F59();
        local_18a[1] = local_4i->f36;
        local_48c[0] = -local_4i->f60;
        local_48c[1] = local_4i->f62;
        local_44d = -local_4i->f64;
        if (local_84g == 68) {
            local_48c[1] = -local_4i->f64;
            local_44d = -local_4i->f62;
        }
        func_0066239E((P_00B3F1F0 *)(int)local_48c, local_10o);
        local_48c[0] = local_4i->f50 + 256 - D_00C52A7C - 160;
        local_48c[1] = local_4i->f52 + 512 - D_00C52A88 - 104;
        local_44d = local_4i->f54;
        func_0066298C((P_009E5084 *)(int)local_48c, (P_00A21A58 *)((int)local_10o + 18), (int *)(int)local_B0c);
        func_00663133(local_10o);
        func_006631C7((S_00660E0B_8 *)local_10o);
        func_0066239E((P_00B3F1F0 *)(int)local_18a, local_80e);
        func_00661CF3((S_005D2B8F_C *)local_80e);
        func_00662E50((S_005D2B8F_C *)local_80e, (P_00A97BB4 *)((int)local_4i + 104));
        func_0066298C((P_009E5084 *)(int)local_Ck, (P_00A21A58 *)((int)local_80e + 18), (int *)(int)local_B0c);
        func_00663133(local_80e);
        func_006631C7((S_00660E0B_8 *)local_80e);
        if (local_84g == 69) {
            func_005FA489(arg0, local_4i, (S_005D2B8F_C *)local_80e, 0, 0);
        } else {
            func_005FA489(arg0, local_4i, (S_005D2B8F_C *)local_80e, 1, 1);
        }
        func_00661F07();
    }
    if (D_00C53C90 == 15) {
        func_00602049(arg1);
    }
    func_00661F07();
}

/* @draft 0x00602049 ff7 func_00602049 */
void func_00602049(int arg0)
{
    S_006027DB_mC *local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = D_00C51FFC + (D_00C644A4 - D_00C52A7C - 20) * D_00C51FF8;
    local_10d = D_00C52000 + (D_00C644A8 - D_00C52A88) * D_00C51FF8;
    local_4i = (D_00C6694C + 30) * D_00C51FF8;
    local_8f = (D_00C66950 + 15) * D_00C51FF8;
    local_14i = func_006716A4(local_Cf, local_10d, local_4i, local_8f, -0x60000000, 0, 0x3f73b646, D_00C51C84);
    D_00C51C88 = 1;
}

/* @draft 0x006020FE ff7 func_006020FE */
void func_006020FE(S_0040AA70_m8 *arg0, int arg1)
{
    int local_110n;
    s16 local_10Ca[2];
    s16 local_108o;
    int unused_104k;
    int local_100l[8];
    s16 local_E0o;
    S_00663133_8 *local_DCb;
    int local_D8p;
    int local_D4p;
    int local_D0n;
    int unused_CCl[2];
    s16 local_C4n[2];
    s16 local_C0o;
    s16 local_BCb[2];
    s16 local_B8l[2];
    s16 local_B4l[2];
    s16 local_B0l[2];
    s16 local_ACp[2];
    s16 local_A8m[2];
    s16 local_A4j[2];
    s16 local_A0j[2];
    s16 local_9Cd[2];
    s16 local_98a[2];
    s16 local_94a[2];
    s16 local_90[2];
    s16 local_8Ca[2];
    s16 local_88o;
    u32 local_84o;
    int unused_80e;
    S_00663133_8 *local_7Cp;
    int local_78l[8];
    int local_58n[8];
    s16 local_38n[2];
    s16 local_34o;
    S_00663133_8 *local_30l;
    int local_2Co[8];
    s16 local_Cl[2];
    s16 local_8i;
    S_00601957_m4 *local_4i;

    local_BCb[0] = 2;
    local_BCb[1] = 34;
    local_B8l[0] = 21;
    local_B8l[1] = 1;
    local_B4l[0] = 12;
    local_B4l[1] = 21;
    local_B0l[0] = 0;
    local_B0l[1] = 0;
    local_ACp[0] = 0;
    local_ACp[1] = 1;
    local_A8m[0] = 12;
    local_A8m[1] = 21;
    local_A4j[0] = 0;
    local_A4j[1] = 0;
    local_A0j[0] = 0;
    local_A0j[1] = 2;
    local_9Cd[0] = 34;
    local_9Cd[1] = 24;
    local_98a[0] = 0;
    local_98a[1] = 0;
    local_94a[0] = 0;
    local_94a[1] = 2;
    local_90[0] = 34;
    local_90[1] = 21;
    local_8Ca[0] = 1;
    local_8Ca[1] = 12;
    local_88o = 24;
    if (D_00C53C90 == 7) {
        func_00661F59();
        D_00C521A8 = 0;
        D_00C521AA = 0;
        D_00C521AC = 0;
        D_00C52A80 = 0;
        D_00C52A82 = 0;
        D_00C52A84 = 0;
        D_00C662E8 = 0;
        D_00C662EC = 0;
        D_00C662F0 = 0;
        local_38n[0] = 0;
        local_38n[1] = 0;
        local_34o = 0;
        local_Cl[0] = 0;
        local_Cl[1] = 0;
        local_8i = 0;
        local_30l = (S_00663133_8 *)(int)local_100l;
        local_DCb = (S_00663133_8 *)(int)local_78l;
        local_7Cp = (S_00663133_8 *)(int)local_2Co;
        local_D4p = (int)local_58n;
        func_0066239E((P_00B3F1F0 *)&D_00C521A8, local_7Cp);
        func_00663226((S_00660E0B_8 *)local_7Cp, (S_00663226_C *)&D_00C662E8);
        func_00663133(local_7Cp);
        func_006631C7((S_00660E0B_8 *)local_7Cp);
        local_10Ca[0] = 0;
        local_10Ca[1] = 0;
        local_108o = D_00C6634C;
        func_00661F59();
        func_0066239E((P_00B3F1F0 *)&D_00CADFD8, D_008F7A90);
        func_00662E50((S_005D2B8F_C *)D_008F7A90, (P_00A97BB4 *)&D_00C644D8);
        func_0066298C((P_009E5084 *)(int)local_10Ca, (P_00A21A58 *)((int)D_008F7A90 + 18), (int *)(int)&local_110n);
        func_00663133(D_008F7A90);
        func_006631C7((S_00660E0B_8 *)D_008F7A90);
        for (local_E0o = 52; local_E0o < 63; local_E0o++) {
            local_4i = (S_00601957_m4 *)(local_E0o * 120 + (int)&D_00CAE388[0].f00);
            if (!local_4i->f00) {
                continue;
            }
            func_00661F59();
            local_38n[1] = -local_4i->f36;
            local_C4n[0] = -local_4i->f60;
            local_C4n[1] = -local_4i->f62;
            local_C0o = local_4i->f64;
            func_0066239E((P_00B3F1F0 *)(int)local_C4n, local_30l);
            func_0066298C((P_009E5084 *)((int)local_4i + 80), (P_00A21A58 *)((int)local_30l + 18), (int *)(int)&local_110n);
            func_00663133(local_30l);
            func_006631C7((S_00660E0B_8 *)local_30l);
            func_0066239E((P_00B3F1F0 *)(int)local_38n, local_DCb);
            func_00661CF3((S_005D2B8F_C *)local_DCb);
            func_00662E50((S_005D2B8F_C *)local_DCb, (P_00A97BB4 *)((int)local_4i + 104));
            func_0066298C((P_009E5084 *)(int)local_Cl, (P_00A21A58 *)((int)local_DCb + 18), (int *)(int)&local_110n);
            func_00663133(local_DCb);
            func_006631C7((S_00660E0B_8 *)local_DCb);
            func_005FA489(arg0, local_4i, (S_005D2B8F_C *)local_DCb, 0, 0);
            if (local_84o > D_00CAE338) {
                D_00CAE338 = local_84o;
            }
            func_00661F07();
        }
        func_00661F07();
        local_D0n = 0;
        if (D_00C52168) {
            for (local_E0o = 64; local_E0o < 67; local_E0o++) {
                local_4i = (S_00601957_m4 *)(local_E0o * 120 + (int)&D_00CAE388[0].f00);
                local_D8p = (D_00C52168 - 1) * 9 + local_D0n * 3;
                local_D0n++;
                if (!local_4i->f00) {
                    continue;
                }
                if (!local_BCb[local_D8p]) {
                    continue;
                }
                local_4i->f50 = local_BCb[local_D8p + 1];
                local_4i->f52 = local_B8l[local_D8p];
                func_00661F59();
                local_34o = local_4i->f36;
                local_C4n[0] = local_4i->f60;
                local_C4n[1] = -local_4i->f62;
                local_C0o = local_4i->f64;
                func_0066239E((P_00B3F1F0 *)(int)local_C4n, local_30l);
                local_C4n[0] = local_4i->f50 * 2;
                local_C4n[1] = local_4i->f52 * 2 + 10;
                local_C0o = local_4i->f54 + 0x7da;
                func_0066298C((P_009E5084 *)(int)local_C4n, (P_00A21A58 *)((int)local_30l + 18), (int *)(int)&local_110n);
                func_00663133(local_30l);
                func_006631C7((S_00660E0B_8 *)local_30l);
                func_0066239E((P_00B3F1F0 *)(int)local_38n, local_DCb);
                func_00661CF3((S_005D2B8F_C *)local_DCb);
                func_00662E50((S_005D2B8F_C *)local_DCb, (P_00A97BB4 *)((int)local_4i + 104));
                func_0066298C((P_009E5084 *)(int)local_Cl, (P_00A21A58 *)((int)local_DCb + 18), (int *)(int)&local_110n);
                func_00663133(local_DCb);
                func_006631C7((S_00660E0B_8 *)local_DCb);
                func_005FA489(arg0, local_4i, (S_005D2B8F_C *)local_DCb, 0, 0);
                func_00661F07();
            }
        }
        func_00661F07();
    }
}

/* @draft 0x00602723 ff7 func_00602723 */
void func_00602723(s16 arg0)
{
    D_00C52174 = arg0;
}

/* @draft 0x00602732 ff7 func_00602732 */
void func_00602732(s16 arg0, s16 arg1)
{
    D_00C6449C = arg0 + 1;
    D_00C644A0 = 0;
    D_00C644EC = arg1;
    func_00602723(arg0);
    func_00609232(D_00CAE388[arg1].f06, arg1);
    func_005FB3C6(2, 1);
    func_005FB3C6(0, 2);
    func_005FB3C6(0, 3);
    func_005FB3C6(0, 4);
    D_00CAE354 = 1;
    D_00C644A0 = 0;
    D_00C644AC = 0xffe0;
    func_00609D1C();
    D_00C53C90 = 17;
}

/* @draft 0x006027DB ff7 func_006027DB */
void func_006027DB(void)
{
    u8 local_10i;
    S_006027DB_mC *local_Cd;
    int local_8e;
    int local_4i;

    if (D_00C5219C) {
        D_00C5219C -= 2;
        D_00C51FC4 = 0xffa0;
        D_00C51FC8 = 512;
        if (D_00C53C84 == 1) {
            D_00C51FCA = 672;
            D_00C51FC6 = D_00C51FCA;
        } else {
            D_00C51FCA = D_00C52198;
            D_00C51FC6 = D_00C51FCA;
        }
        D_00C51FC0 = D_00C5219C;
        D_00C51FC1 = 0;
        D_00C51FC2 = 0;
        local_4i = D_00C51FF8 * (D_00C51FC6 - D_00C521B4);
        local_10i = D_00C51FC0 > 255 ? 255 : D_00C51FC0;
        if (local_4i > 0 && local_4i < D_00C51FF8 * 240) {
            local_Cd = func_006716A4(D_00C51FFC, D_00C52000 + local_4i, D_00C51FF0, D_00C51FF8, -0x5f010000, 0, 0x3e4ccccd, D_00C51C90);
            D_00C51C94 = 1;
            if (!local_Cd) {
            } else {
                for (local_8e = 0; local_8e < 4; local_8e++) {
                    *(u8 *)((char *)local_Cd + local_8e * 4 + 94) = local_10i;
                    *(u8 *)((char *)local_Cd + local_8e * 4 + 93) = 0;
                    *(u8 *)((char *)local_Cd + local_8e * 4 + 92) = 0;
                    *(u8 *)((char *)local_Cd + local_8e * 4 + 95) = 255;
                }
            }
        }
    }
}

/* @draft 0x00602968 ff7 func_00602968 */
void func_00602968(void)
{
}

/* @draft 0x0060296D ff7 func_0060296D */
s16 func_0060296D(S_0060296D_8 *arg0)
{
    s16 local_28k;
    s16 local_24i;
    s16 local_20f;
    s16 local_1Cg;
    s16 local_18e;
    s16 local_14c;
    s16 local_10a;
    s16 local_Ci;
    s16 local_8h;
    S_00607093_8 *local_4i;

    D_00CAE348 = 0;
    local_8h = arg0->f00;
    local_Ci = arg0->f02;
    local_4i = (S_00607093_8 *)&D_00CAE388[0].f00;
    local_20f = 0xffff;
    local_24i = 0x4000;
    for (local_1Cg = 0; local_1Cg < 40; local_1Cg++) {
        if (local_4i->f00 && !local_4i->f05) {
            local_28k = local_4i->f48;
            if (local_28k > local_8h - 13 && local_28k < local_8h + 13) {
                local_10a = local_4i->f4A;
                if (local_10a > local_Ci - 10 && local_10a < local_Ci + 14) {
                    D_00C52030[D_00CAE348].f00 = (int)local_4i;
                    D_00C52030[D_00CAE348].f04 = 1;
                    D_00CAE348++;
                    local_14c = local_28k - local_8h;
                    if (local_14c < 0) {
                        local_14c = -local_14c;
                    }
                    local_18e = local_10a - local_Ci;
                    if (local_18e < 0) {
                        local_18e = -local_18e;
                    }
                    if (local_14c > local_18e) {
                        local_14c = local_18e;
                    }
                    if (local_14c < local_24i) {
                        local_24i = local_14c;
                        local_20f = local_1Cg;
                    }
                }
            }
        }
        *(int *)&local_4i += 120;
    }
    return local_20f;
}

/* @draft 0x00602B01 ff7 func_00602B01 */
s16 func_00602B01(S_00607093_8 *arg0, s16 arg1, s16 arg2)
{
    s16 local_1Ck;
    s16 local_18f;
    s16 local_14d;
    s16 local_10c;
    s16 local_Ch;
    s16 local_8g;
    S_00607093_8 *local_4i;

    D_00CAE348 = 0;
    local_18f = 0x4000;
    local_14d = 0xffff;
    local_4i = (S_00607093_8 *)(arg1 * 120 + (int)&D_00CAE388[0].f00);
    for (local_10c = arg1; local_10c < arg2; local_10c++, *(int *)&local_4i += 120) {
        if (!local_4i->f00) {
            continue;
        }
        if (local_4i->f4A < arg0->f4A) {
            if (local_4i->f4A < arg0->f4A - arg0->f23) {
                continue;
            }
        } else if (arg0->f4A < local_4i->f4A - local_4i->f23) {
            continue;
        }
        local_1Ck = local_4i->f22 + arg0->f22 >> 1;
        if (local_4i->f48 < arg0->f48) {
            if (local_4i->f48 < arg0->f48 - local_1Ck) {
                continue;
            }
        } else if (arg0->f48 < local_4i->f48 - local_1Ck) {
            continue;
        }
        if ((int)local_4i == (int)arg0) {
            continue;
        }
        if (local_4i->f05) {
            continue;
        }
        D_00C52030[D_00CAE348].f00 = (int)local_4i;
        D_00C52030[D_00CAE348].f04 = local_10c;
        D_00CAE348++;
        local_8g = local_4i->f48 - arg0->f48;
        if (local_8g < 0) {
            local_8g = -local_8g;
        }
        local_Ch = local_4i->f4A - arg0->f4A;
        if (local_Ch < 0) {
            local_Ch = -local_Ch;
        }
        if (local_8g > local_Ch) {
            local_8g = local_Ch;
        }
        if (local_8g < local_18f) {
            local_18f = local_8g;
            local_14d = local_10c;
        }
    }
    return local_14d;
}

/* @draft 0x00602CFE ff7 func_00602CFE */
s16 func_00602CFE(S_006014B5_m8 *arg0, s16 arg1, s16 arg2)
{
    s16 local_20k;
    s16 local_1Cl;
    s16 local_18g;
    s16 local_14e;
    s16 local_10c;
    s16 local_Ch;
    s16 local_8g;
    S_00607093_8 *local_4i;

    D_00CAE348 = 0;
    local_1Cl = 0x4000;
    local_18g = 0xffff;
    local_4i = (S_00607093_8 *)(arg1 * 120 + (int)&D_00CAE388[0].f00);
    local_8g = arg0->f23;
    for (local_14e = arg1; local_14e < arg2; local_14e++, *(int *)&local_4i += 120) {
        if (!local_4i->f00) {
            continue;
        }
        if (local_4i->f4A < arg0->f4A) {
            if (local_4i->f4A < arg0->f4A - local_8g) {
                continue;
            }
        } else if (arg0->f4A < local_4i->f4A - local_8g) {
            continue;
        }
        local_20k = local_4i->f22 + arg0->f22;
        if (local_4i->f48 < arg0->f48) {
            if (local_4i->f48 < arg0->f48 - local_20k) {
                continue;
            }
        } else if (arg0->f48 < local_4i->f48 - local_20k) {
            continue;
        }
        if (local_4i->f05) {
            continue;
        }
        D_00C52030[D_00CAE348].f00 = (int)local_4i;
        D_00C52030[D_00CAE348].f04 = local_14e;
        D_00CAE348++;
        local_Ch = local_4i->f48 - arg0->f48;
        if (local_Ch < 0) {
            local_Ch = -local_Ch;
        }
        local_10c = local_4i->f4A - arg0->f4A;
        if (local_10c < 0) {
            local_10c = -local_10c;
        }
        if (local_Ch > local_10c) {
            local_Ch = local_10c;
        }
        if (local_Ch < local_1Cl) {
            local_1Cl = local_Ch;
            local_18g = local_14e;
        }
    }
    return local_18g;
}

/* @draft 0x00602EED ff7 func_00602EED */
void func_00602EED(S_00607093_8 *arg0, s16 arg1, s16 arg2)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_00602EED_m4 *local_4i;

    D_00CAE348 = 0;
    local_4i = (S_00602EED_m4 *)(arg1 * 120 + (int)&D_00CAE388[0].f00);
    for (local_8e = arg1; local_8e < arg2; local_8e++) {
        if (local_4i->f00) {
            local_10i = 0;
            local_Cd = local_4i->f22 + 28 >> 1;
            if (local_4i->f48 < arg0->f48) {
                if (local_4i->f48 >= arg0->f48 - local_Cd) {
                    local_10i++;
                }
            } else if (arg0->f48 >= local_4i->f48 - local_Cd) {
                local_10i++;
            }
            if (local_10i) {
                local_10i = 0;
                if (local_4i->f4A < arg0->f4A) {
                    if (local_4i->f4A >= arg0->f4A - 22) {
                        local_10i++;
                    }
                } else if (arg0->f4A >= local_4i->f4A - local_4i->f23) {
                    local_10i++;
                }
                if (local_10i && (int)local_4i != (int)arg0) {
                    D_00CAE348++;
                }
            }
        }
        *(int *)&local_4i += 120;
    }
}

/* @draft 0x00603059 ff7 func_00603059 */
s16 func_00603059(S_00607093_8 *arg0, s16 arg1)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_00603059_m4 *local_4i;

    local_8e = 0xffff;
    local_4i = (S_00603059_m4 *)(arg1 * 120 + (int)&D_00CAE388[0].f00);
    if (local_4i->f00) {
        local_10i = 0;
        local_Cd = local_4i->f22 + arg0->f22 >> 1;
        if (local_4i->f48 < arg0->f48) {
            if (local_4i->f48 >= arg0->f48 - local_Cd) {
                local_10i++;
            }
        } else if (arg0->f48 >= local_4i->f48 - local_Cd) {
            local_10i++;
        }
        if (local_10i) {
            local_10i = 0;
            if (local_4i->f4A < arg0->f4A) {
                if (local_4i->f4A >= arg0->f4A - arg0->f23) {
                    local_10i++;
                }
            } else if (arg0->f4A >= local_4i->f4A - local_4i->f23) {
                local_10i++;
            }
            if (local_10i && (int)local_4i != (int)arg0) {
                local_8e = arg1;
            }
        }
    }
    return local_8e;
}
