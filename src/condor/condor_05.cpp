#include "game.h"

/* @draft 0x005FB270 ff7 func_005FB270 */
void func_005FB270(void)
{
    D_00CB09C0 = (P_00CB09C0 *)D_00CB09C8;
}

/* @draft 0x005FB27F ff7 func_005FB27F */
int func_005FB27F(s16 arg0)
{
    int unused_8l[2];

    switch (arg0) {
    case 10:
        return 59;
        break;
    case 11:
        return 10;
        break;
    case 12:
        return 7;
        break;
    case 20:
        return 54;
        break;
    default:
        return 80;
    }
}

/* @draft 0x005FB2F1 ff7 func_005FB2F1 */
void func_005FB2F1(void)
{
    D_00CB09C0->f00 = 240;
    func_00736F40(D_00CB09C0->f00, D_00CB09C0->f04, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x005FB329 ff7 func_005FB329 */
void func_005FB329(s16 arg0)
{
    D_00CB09C0->f00 = 16;
    D_00CB09C0->f04 = arg0;
    func_00736F40(D_00CB09C0->f00, D_00CB09C0->f04, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x005FB36E ff7 func_005FB36E */
void func_005FB36E(s16 arg0)
{
    int local_4i;

    local_4i = func_005FB27F(arg0);
    D_00CB09C0->f00 = 16;
    D_00CB09C0->f04 = local_4i;
    func_00736F40(D_00CB09C0->f00, D_00CB09C0->f04, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x005FB3C6 ff7 func_005FB3C6 */
void func_005FB3C6(s16 arg0, s16 arg1)
{
    D_00CB09C0->f00 = arg1 + 39;
    D_00CB09C0->f04 = 64;
    D_00CB09C0->f08 = arg0;
    func_00736F40(D_00CB09C0->f00, D_00CB09C0->f04, D_00CB09C0->f08, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x005FB426 ff7 func_005FB426 */
void func_005FB426(s16 arg0, s16 arg1)
{
    func_005FB3C6(0, arg1);
    func_005FB3C6(arg0, arg1);
}

/* @draft 0x005FB44C ff7 func_005FB44C */
void func_005FB44C(s16 arg0, s16 arg1, s16 arg2)
{
    D_00CB09C0->f00 = arg1 + 39;
    D_00CB09C0->f04 = (arg2 & 0x1ff) >> 2;
    D_00CB09C0->f08 = arg0;
    func_00736F40(D_00CB09C0->f00, D_00CB09C0->f04, D_00CB09C0->f08, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x005FB4B4 ff7 func_005FB4B4 */
void func_005FB4B4(s16 arg0, s16 arg1, s16 arg2)
{
    func_005FB3C6(0, arg1);
    func_005FB44C(arg0, arg1, arg2);
}

/* @draft 0x005FB4DF ff7 func_005FB4DF */
void func_005FB4DF(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 14; local_4i++) {
        func_0073BEB3(D_008FB528[local_4i], 0);
    }
}

/* @draft 0x005FB526 ff7 func_005FB526 */
void func_005FB526(void)
{
    u16 local_4i;

    for (local_4i = 0; local_4i < 14; local_4i++) {
        func_0073BF7B(D_008FB528[local_4i], 15);
    }
}

/* @draft 0x005FB56D ff7 func_005FB56D */
void func_005FB56D(S_005FB6C4_m8 *arg0)
{
    u16 local_8a;
    u16 local_4i;

    for (local_8a = 0; local_8a < 8; local_8a++) {
        if (arg0->f00 == arg0->f10) {
            arg0->f24 = 0;
        } else {
            local_4i = arg0->f28 & 0xff;
            local_4i += arg0->f24;
            arg0->f28 = local_4i;
            local_4i = local_4i >> 8;
            if (local_4i) {
                if (local_4i >= 128) {
                    local_4i |= 0xff00;
                }
                arg0->f00 += local_4i;
            }
        }
        if (arg0->f02 == arg0->f12) {
            arg0->f26 = 0;
        } else {
            local_4i = arg0->f29 & 0xff;
            local_4i += arg0->f26;
            arg0->f29 = local_4i;
            local_4i = local_4i >> 8;
            if (local_4i) {
                if (local_4i >= 128) {
                    local_4i |= 0xff00;
                }
                arg0->f02 += local_4i;
            }
        }
    }
}

/* @draft 0x005FB6BF ff7 func_005FB6BF */
void func_005FB6BF(void)
{
}

/* @draft 0x005FB6C4 ff7 func_005FB6C4 */
void func_005FB6C4(void)
{
    s16 local_10i;
    s16 local_Cd;
    S_005FB6C4_m8 *local_8e;
    S_005FB6C4_m4 *local_4i;

    switch (D_00CAE354) {
    case 1:
        local_8e = (S_005FB6C4_m8 *)D_00C66380;
        local_10i = D_00C532A4;
        for (local_Cd = 0; local_Cd < D_00C532A4; local_Cd++) {
            if (!(local_8e->f24 | local_8e->f26)) {
                local_10i--;
            } else {
                func_005FB56D(local_8e);
                local_4i = local_8e->f18;
                local_4i->f50 = local_8e->f00;
                local_4i->f52 = local_8e->f02;
            }
            local_8e++;
        }
        if (!local_10i) {
            D_00CAE354 = 2;
        }
        break;
    case 2:
        if (D_00C662F8 & 0x2000) {
            func_005FB3C6(1, 4);
            D_00C66318++;
            if (D_00C66318 >= D_00C532A4) {
                D_00C66318 = 0;
            }
            local_8e = (S_005FB6C4_m8 *)(D_00C66318 * 44 + (int)D_00C66380);
            D_00C5202C = ((int)local_8e->f18 - (int)&D_00CAE388[0].f00) / 120;
            func_00609232(D_00CAE388[D_00C5202C].f06, D_00C5202C);
            func_0060983D();
        }
        if (D_00C662F8 & 0x8000) {
            func_005FB3C6(1, 4);
            D_00C66318--;
            if (D_00C66318 < 0) {
                D_00C66318 = D_00C532A4 - 1;
            }
            local_8e = (S_005FB6C4_m8 *)(D_00C66318 * 44 + (int)D_00C66380);
            D_00C5202C = ((int)local_8e->f18 - (int)&D_00CAE388[0].f00) / 120;
            func_00609232(D_00CAE388[D_00C5202C].f06, D_00C5202C);
            func_0060983D();
        }
        if (D_00C66304 & 0x60) {
            if (D_00C66304 & 0x20) {
                D_00C66908 = 1;
                func_005FB3C6(1, 4);
            } else {
                D_00C66908 = 2;
                func_005FB3C6(4, 4);
            }
            local_8e = (S_005FB6C4_m8 *)D_00C66380;
            for (local_Cd = 0; local_Cd < D_00C532A4; local_Cd++) {
                local_4i = local_8e->f18;
                func_005FC49B(local_4i->f50, local_4i->f52, local_8e->f08, local_8e->f0A);
                local_8e->f24 = D_00C6697C;
                local_8e->f26 = D_00C66980;
                local_8e->f29 = 0;
                local_8e->f28 = 0;
                local_8e->f10 = local_8e->f08;
                local_8e->f12 = local_8e->f0A;
                local_8e->f14 = local_8e->f0C;
                local_4i->f54 = local_8e->f0C;
                local_8e++;
            }
            D_00CAE354 = 3;
        } else {
            local_8e = (S_005FB6C4_m8 *)D_00C66380;
            for (local_Cd = 0; local_Cd < D_00C532A4; local_Cd++) {
                local_4i = local_8e->f18;
                local_8e++;
            }
        }
        break;
    case 3:
        local_8e = (S_005FB6C4_m8 *)D_00C66380;
        local_10i = D_00C532A4;
        for (local_Cd = 0; local_Cd < D_00C532A4; local_Cd++) {
            if (!(local_8e->f24 | local_8e->f26)) {
                local_10i--;
            } else {
                func_005FB56D(local_8e);
                local_4i = local_8e->f18;
                local_4i->f50 = local_8e->f00;
                local_4i->f52 = local_8e->f02;
            }
            local_8e++;
        }
        if (!local_10i) {
            local_8e = (S_005FB6C4_m8 *)D_00C66380;
            for (local_Cd = 0; local_Cd < D_00C532A4; local_Cd++) {
                local_4i = local_8e->f18;
                local_4i->f50 = local_8e->f08;
                local_4i->f52 = local_8e->f0A;
                local_4i->f54 = local_8e->f0C;
                local_4i->f62 = local_8e->f20;
                local_4i->f34 = local_8e->f22;
                local_8e++;
            }
            if (D_00C66908 == 1) {
                D_00C5202C = D_00C6639E[D_00C66318].f00;
            } else {
                D_00C5202C = D_00CB048C;
            }
            func_00609232(D_00CAE388[D_00C5202C].f06, D_00C5202C);
            func_0060983D();
            D_00C53C90 = 0;
            D_00CAE354 = 0;
            if (D_00C66300 == 1) {
                if (D_00C66908 == 1) {
                    if (D_00CAE388[D_00C5202C].f06 < 16) {
                        func_005FD7A2();
                    } else {
                        func_00609CF9();
                    }
                } else {
                    func_00609CF9();
                }
            }
            if (D_00C66300 == 3) {
                if (D_00C66908 == 1) {
                    D_00CAE384 = D_00C5202C;
                }
                D_00C5202C = D_00CB048C;
            }
            D_00C53C88++;
        }
    }
}

/* @draft 0x005FBC4F ff7 func_005FBC4F */
void func_005FBC4F(void)
{
    D_00CAE354 = 1;
    if (func_005FACEA()) {
        func_005FB3C6(1, 4);
        D_00C521B0 = D_00CAE380;
        D_00C521B4 = D_00C532A0;
        D_00C53C90 = 0;
        D_00CAE354 = 0;
    }
}

/* @draft 0x005FBC9F ff7 func_005FBC9F */
s16 func_005FBC9F(int arg0, int arg1)
{
    s16 local_24k;
    S_00607093_8 *local_20i;
    s16 local_1Cj;
    s16 local_18e;
    s16 local_14b;
    S_00607093_8 *local_10;
    S_00607093_8 *local_Ci;
    s16 local_8h;
    S_00607093_8 *local_4i;

    local_Ci = (S_00607093_8 *)(arg0 * 120 + (int)&D_00CAE388[0].f00);
    local_20i = (S_00607093_8 *)(arg1 * 120 + (int)&D_00CAE388[0].f00);
    local_1Cj = local_Ci->f2D;
    switch (local_1Cj) {
    case 1:
        local_Ci->f2A = 2;
        local_Ci->f04 = local_Ci->f04 | 2;
        local_8h = func_00606DDB(local_Ci);
        local_Ci->f2D = 2;
        func_005FC162(local_Ci);
        local_Ci->f44 = 255;
        local_18e = func_0060689D(local_Ci, local_Ci->f06);
        if (local_18e != -1) {
            local_Ci->f44 = local_18e;
            local_4i = (S_00607093_8 *)(local_18e * 120 + (int)&D_00CAE388[0].f00);
            local_4i->f2A = 7;
            local_4i->f1A = 1;
            local_4i->f18 = 1;
            local_4i->f43 = arg0;
            local_8h = func_00606DDB(local_4i);
            if (!local_8h) {
                local_4i->f00 = 0;
            }
        }
        break;
    case 2:
        if (local_Ci->f2C == 255) {
            local_Ci->f2A = 0;
            local_8h = func_00606DDB(local_Ci);
            local_Ci->f2D = 3;
            if (D_00C53C90 == 5 && local_Ci->f44 != 255) {
                local_10 = (S_00607093_8 *)(local_Ci->f44 * 120 + (int)&D_00CAE388[0].f00);
                local_10->f00 = 0;
            }
        } else if (D_00C53C90 == 5 && local_Ci->f44 != 255) {
            local_10 = (S_00607093_8 *)(local_Ci->f44 * 120 + (int)&D_00CAE388[0].f00);
            if (local_10->f00) {
                func_005FF905(local_10);
            }
        }
        break;
    case 3:
        local_14b = func_00607A75();
        if (local_14b == 255) {
        } else {
            D_00C53350[local_14b].f00 = 1;
            D_00C53350[local_14b].f02 = func_006018D0(local_Ci, local_20i);
            D_00C53350[local_14b].f04 = local_20i->f48;
            D_00C53350[local_14b].f06 = local_20i->f4A;
            func_00607AB2(local_14b, D_00C53350[local_14b].f02);
        }
        local_20i->f04 = local_20i->f04 | 2;
        if (local_20i->f2A == 2 || local_20i->f2A == 3) {
            local_Ci->f2D = 5;
        } else {
            local_20i->f2A = 3;
            local_8h = func_00606DDB(local_20i);
            local_Ci->f2D = 4;
        }
        break;
    case 4:
        if (local_20i->f2C == 255 || local_20i->f2A != 3) {
            if (local_20i->f2A != 2 && local_20i->f2A != 3) {
                local_20i->f2A = 0;
                local_8h = func_00606DDB(local_20i);
            }
            local_Ci->f2D = 5;
        }
        break;
    case 5:
        local_Ci->f2D = 0;
        local_Ci->f2E = 120;
        local_Ci->f2A = 0;
        local_8h = func_00606DDB(local_Ci);
        local_1Cj = local_20i->f10;
        local_24k = func_006018D0(local_Ci, local_20i);
        local_1Cj -= local_24k;
        if (local_1Cj < 0) {
            local_1Cj = 0;
        }
        local_20i->f10 = local_1Cj;
        if (D_00C5202C != -1) {
            func_0060983D();
        }
        if (!local_1Cj) {
            if (local_20i->f06 >= 16) {
                if (D_00C5202C == -1) {
                    D_00C5202C = ((int)local_Ci - (int)&D_00CAE388[0].f00) / 120;
                    func_0060983D();
                    D_00C5202C = 0xffff;
                }
                func_00602732(10, ((int)local_Ci - (int)&D_00CAE388[0].f00) / 120);
            }
            if ((int)local_20i == local_Ci->f41 * 120 + (int)&D_00CAE388[0].f00) {
                local_Ci->f41 = 255;
                local_Ci->f28 = 0;
                local_Ci->f26 = 0;
                local_Ci->f5A = 0;
                local_Ci->f58 = 0;
                local_Ci->f04 = local_Ci->f04 & 0xfc;
            }
            if (!local_20i->f05) {
                local_20i->f05 = 255;
                if (local_20i->f06 < 16) {
                    D_00C52180--;
                } else {
                    D_00CADE54--;
                }
                func_0060916C();
            }
            return 2;
        }
        if (local_20i->f2A != 2 && local_20i->f2A != 3) {
            local_20i->f2A = 0;
            local_8h = func_00606DDB(local_20i);
        }
        return 1;
    }
    return 0;
}

/* @draft 0x005FC162 ff7 func_005FC162 */
void func_005FC162(S_00607093_8 *arg0)
{
    switch (arg0->f06) {
    case 19:
        func_005FB4B4(227, 3, arg0->f48);
        break;
    case 4:
        func_005FB4B4(228, 3, arg0->f48);
        break;
    case 12:
    case 13:
    case 18:
        func_005FB4B4(225, 3, arg0->f48);
        break;
    case 17:
        func_005FB4B4(232, 3, arg0->f48);
        break;
    default:
        func_005FB4B4(226, 3, arg0->f48);
    }
}

/* @draft 0x005FC23A ff7 func_005FC23A */
void func_005FC23A(int arg0, int arg1)
{
    D_00C53C90 = 0;
    D_00CAE354 = 0;
    D_00CAE388[arg0].f2D = 0;
    D_00CAE388[arg1].f2D = 0;
    if (!D_00C52A60) {
        D_00C5202C = D_00C6636C;
        if (D_00CAE388[D_00C5202C].f00 && !D_00CAE388[D_00C5202C].f05) {
            D_00C52150 = 0;
            if (func_005FF250((S_00607093_8 *)(D_00C6636C * 120 + (int)&D_00CAE388[0].f00))) {
                func_005FD7A2();
            } else {
                func_00609CF9();
            }
        } else {
            func_00609CF9();
        }
    } else {
        D_00C66300 = 1;
        D_00C5202C = 0xffff;
        func_00609CF9();
    }
    D_00C52A60 = 0;
}

/* @draft 0x005FC30F ff7 func_005FC30F */
void func_005FC30F(void)
{
    D_00C64500 = 1;
    D_00CAE378 = 16;
}

/* @draft 0x005FC326 ff7 func_005FC326 */
void func_005FC326(void)
{
    D_00CADE50 = 0;
    D_00C52178 += D_00C66988;
    D_00C5217C += D_00C6698C;
    if (!D_00C66988) {
        D_00C644F0 = 0;
    } else if (D_00C52178 & 0xff00) {
        if (D_00C66924) {
            D_00CADE50 |= 0x8000;
        } else {
            D_00CADE50 |= 0x2000;
        }
        if (D_00C644F0) {
            D_00C644F0--;
        } else {
            D_00C52178 = 0;
            D_00C66988 = D_00C52178;
        }
    }
    if (!D_00C6698C) {
        D_00C644F4 = 0;
    } else if (D_00C5217C & 0xff00) {
        if (D_00CAE340) {
            D_00CADE50 |= 0x1000;
        } else {
            D_00CADE50 |= 0x4000;
        }
        if (D_00C644F4) {
            D_00C644F4--;
        } else {
            D_00C5217C = 0;
            D_00C6698C = D_00C5217C;
        }
    }
    D_00C52178 &= 0xff;
    D_00C5217C &= 0xff;
    func_005FE83F(D_00CADE50);
    if (!(u16)(D_00C644F0 | D_00C644F4)) {
        D_00C53C90 = 0;
    }
}

/* @draft 0x005FC49B ff7 func_005FC49B */
void func_005FC49B(int arg0, int arg1, int arg2, int arg3)
{
    int local_4i;

    D_00C5217C = 0;
    D_00C52178 = D_00C5217C;
    D_00CAE340 = 0;
    D_00C66924 = D_00CAE340;
    D_00C644F0 = arg2 - arg0;
    if (D_00C644F0 < 0) {
        D_00C66924 = 1;
        D_00C644F0 = -D_00C644F0;
    }
    D_00C644F4 = arg3 - arg1;
    if (D_00C644F4 < 0) {
        D_00CAE340 = 1;
        D_00C644F4 = -D_00C644F4;
    }
    if (D_00C644F0 >= D_00C644F4) {
        D_00C6697C = 256;
        local_4i = D_00C644F4 * 256;
        if (!local_4i) {
            D_00C66980 = 1;
        } else {
            D_00C66980 = local_4i / D_00C644F0;
        }
        if (!D_00C66980) {
            D_00C66980 = 1;
        }
    } else {
        D_00C66980 = 256;
        local_4i = D_00C644F0 * 256;
        if (!local_4i) {
            D_00C6697C = 1;
        } else {
            D_00C6697C = local_4i / D_00C644F4;
        }
        if (!D_00C6697C) {
            D_00C6697C = 1;
        }
    }
    if (D_00C66924) {
        D_00C6697C = -D_00C6697C;
    }
    if (D_00CAE340) {
        D_00C66980 = -D_00C66980;
    }
}

/* @draft 0x005FC5F4 ff7 func_005FC5F4 */
s16 func_005FC5F4(S_005FC5F4_8 *arg0)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_4i = 0;
    local_10i = local_4i;
    local_8e = arg0->f00;
    if (local_8e < 0) {
        local_8e = -local_8e;
        local_10i++;
    }
    local_Cd = arg0->f02;
    if (local_Cd < 0) {
        local_Cd = -local_Cd;
        local_4i = 2;
    }
    switch ((u32)(local_10i | local_4i)) {
    case 0:
        if (local_8e == 256) {
            local_10i = local_Cd * 2 + 0xc00;
        } else {
            local_10i = 0x1000 - local_8e * 2;
        }
        break;
    case 1:
        if (local_Cd == 256) {
            local_10i = local_8e * 2;
        } else {
            local_10i = 0x400 - local_Cd * 2;
        }
        break;
    case 2:
        if (local_Cd == 256) {
            local_10i = local_8e * 2 + 0x800;
        } else {
            local_10i = 0xc00 - local_Cd * 2;
        }
        break;
    case 3:
        if (local_8e == 256) {
            local_10i = local_Cd * 2 + 0x400;
        } else {
            local_10i = 0x800 - local_8e * 2;
        }
        break;
    default:
        local_10i = 0;
    }
    return local_10i;
}

/* @draft 0x005FC74E ff7 func_005FC74E */
void func_005FC74E(s16 arg0)
{
    s16 local_4i;

    local_4i = (arg0 & 0x1ff) >> 1;
    switch (arg0 & 0xe00) {
    case 0:
        D_00C6697C = -local_4i;
        D_00C66980 = 256;
        break;
    case 512:
        D_00C6697C = -256;
        D_00C66980 = 255 - local_4i;
        break;
    case 0x400:
        D_00C6697C = -256;
        D_00C66980 = -local_4i;
        break;
    case 0x600:
        D_00C6697C = -(255 - local_4i);
        D_00C66980 = -256;
        break;
    case 0x800:
        D_00C6697C = local_4i;
        D_00C66980 = -256;
        break;
    case 0xa00:
        D_00C6697C = 256;
        D_00C66980 = -(255 - local_4i);
        break;
    case 0xc00:
        D_00C6697C = 256;
        D_00C66980 = local_4i;
        break;
    case 0xe00:
        D_00C6697C = 255 - local_4i;
        D_00C66980 = 256;
    }
}

/* @draft 0x005FC8DF ff7 func_005FC8DF */
void func_005FC8DF(void)
{
    switch (D_00C53C90) {
    case 1:
        func_005FCDF6();
        break;
    case 2:
        func_005FCE05();
        break;
    case 3:
        func_005FCF24();
        break;
    case 4:
        func_005FD082();
        break;
    case 5:
        func_005FD1B5();
        break;
    case 6:
        func_005FD266();
        break;
    case 7:
        func_00604178();
        break;
    case 8:
        func_00604617();
        break;
    case 9:
        func_005FCAE5();
        break;
    case 10:
        func_005FCCDD();
        break;
    case 11:
        func_005FCA56();
        break;
    case 12:
        func_005FC9FE();
        break;
    case 13:
        func_005FD023();
        break;
    case 14:
        func_005FBC4F();
        break;
    case 15:
        func_005FB6BF();
        break;
    case 16:
        func_006047BB();
        break;
    case 17:
        func_005FC9C1();
    }
}

/* @draft 0x005FC9C1 ff7 func_005FC9C1 */
void func_005FC9C1(void)
{
    D_00C644AC += 4;
    if (D_00C644AC >= D_00C53C8C) {
        D_00C644AC = D_00C53C8C;
        D_00C53C90 = 0;
    }
}

/* @draft 0x005FC9FE ff7 func_005FC9FE */
void func_005FC9FE(void)
{
    if (D_00C644A0 < 360) {
        D_00C644A0++;
        D_00C644AC++;
        if (D_00C644AC >= 64) {
            D_00C644AC = 64;
        }
    } else {
        D_00CADEBC = 5;
    }
}

/* @draft 0x005FCA56 ff7 func_005FCA56 */
void func_005FCA56(void)
{
    s16 local_4i;

    local_4i = 0;
    local_4i = 0;
    D_00C644A0++;
    if (D_00C644A0 > 600) {
        local_4i++;
    }
    D_00C644AC++;
    if (D_00C644AC >= 64) {
        D_00C644AC = 64;
        if (D_00C66304 & 0x60) {
            local_4i++;
        }
    }
    if (local_4i) {
        D_00CADEBC = 4;
    }
}

/* @draft 0x005FCAE5 ff7 func_005FCAE5 */
void func_005FCAE5(void)
{
    D_00CAE354 = 1;
    if (D_00C64530 & 0xf000) {
        func_005FEED0(D_00C64530);
        func_005FEED0(D_00C64530);
        func_005FEED0(D_00C64530);
        func_005FEED0(D_00C64530);
        if (D_00C64530 & 0x80) {
            func_005FEED0(D_00C64530);
            func_005FEED0(D_00C64530);
            func_005FEED0(D_00C64530);
            func_005FEED0(D_00C64530);
        }
    }
    if (D_00C66304 & 0x800) {
        func_005FB3C6(1, 4);
        if (D_00CB0488 != D_00CB0464 && !D_00CB09F0) {
            D_00CADEBC = 1;
        } else {
            D_00C53C90 = 0;
            D_00CAE354 = 0;
            if (D_00CB09F0) {
                D_00CB09F0 = 0;
            } else {
                D_00CB09F0 = 1;
            }
            D_00C52184 = D_00C53C5C;
            if (D_00C52184 == 1) {
                func_00609CF9();
            } else {
                func_00609D1C();
            }
            func_00609CF9();
            func_0060916C();
            func_005FD815();
            D_00C52150 = 1;
            D_00CAE370 = D_00C66968 + D_00C521B0;
            D_00CAE372 = D_00C6696C + D_00C521B4;
        }
    }
    if (D_00C66304 & 0x10) {
        func_005FB3C6(1, 4);
        D_00CADEBC = 2;
    }
    if (D_00C66304 & 0x40) {
        func_005FB3C6(1, 4);
        D_00CB0488++;
        if (D_00CB0488 >= 7) {
            D_00CB0488 = 0;
        }
        func_0060916C();
    }
}

/* @draft 0x005FCCDD ff7 func_005FCCDD */
void func_005FCCDD(void)
{
    if (D_00C66304 & 0x20) {
        if (!D_00CADE88) {
            func_005FB3C6(1, 4);
            D_00CADEBC = 3;
        } else {
            func_005FCDC3();
        }
    }
    if (D_00C66304 & 0x40) {
        func_005FCDC3();
    }
    if (D_00C66304 & 0x1000) {
        func_005FB3C6(1, 4);
        D_00CADE88 -= 16;
        if (D_00CADE88 < 0) {
            D_00CADE88 = 16;
        }
    }
    if (D_00C66304 & 0x4000) {
        func_005FB3C6(1, 4);
        D_00CADE88 += 16;
        if (D_00CADE88 > 16) {
            D_00CADE88 = 0;
        }
    }
    D_00C64630 = D_00C521B4 + D_00CADE88 + 76;
}

/* @draft 0x005FCDC3 ff7 func_005FCDC3 */
void func_005FCDC3(void)
{
    func_005FB3C6(4, 4);
    D_00C53C90 = 0;
    D_00CAE354 = 0;
    func_00609CF9();
    func_00602723(12);
}

/* @draft 0x005FCDF6 ff7 func_005FCDF6 */
void func_005FCDF6(void)
{
    D_00C53C90 = 0;
}

/* @draft 0x005FCE05 ff7 func_005FCE05 */
int func_005FCE05(void)
{
    int local_4i;

    if (D_00C64500 < D_00CAE378) {
        D_00C64500++;
    } else {
        D_00C64500 = D_00CAE378;
    }
    for (local_4i = 0; local_4i < D_00C64500; local_4i++) {
        func_005FC326();
        if (!D_00C53C90) {
            D_00C5202C = D_00C644EC;
            func_005FE770();
            func_0060983D();
            if (!D_00C6449C) {
                D_00C5202C = 0xffff;
                D_00C52150 = 1;
                D_00C5202C = func_0060296D((S_0060296D_8 *)&D_00CAE370);
                func_005FD7A2();
            } else if (D_00C6449C == 1) {
                D_00C53C90 = 5;
                D_00CAE388[D_00C6636C].f2D = 1;
                D_00C66300 = 1;
            } else {
                D_00C53C90 = 0;
                D_00C6449C = 0;
                D_00CAE354 = 0;
                D_00C66300 = 2;
            }
            return 0;
        }
    }
    return 0;
}

/* @draft 0x005FCF24 ff7 func_005FCF24 */
int func_005FCF24(void)
{
    int local_4i;

    if (D_00CB0468) {
        D_00C646CE = 0xfff8;
        D_00C646D0 = -32 - D_00CB0468 / 4 % 3;
    } else {
        if (D_00C64500 < D_00CAE378) {
            D_00C64500++;
        } else {
            D_00C64500 = D_00CAE378;
        }
        for (local_4i = 0; local_4i < D_00C64500; local_4i++) {
            if (D_00C66960 == 4) {
                D_00C53C90 = 0;
            } else {
                func_005FC326();
            }
            if (!D_00C53C90) {
                func_00609CF9();
                D_00CAE354 = 0;
                D_00C5202C = 0xffff;
                D_00C52150 = 1;
                D_00C5202C = func_0060296D((S_0060296D_8 *)&D_00CAE370);
                func_0060983D();
                return 0;
            }
        }
    }
    return 0;
}

/* @draft 0x005FD023 ff7 func_005FD023 */
void func_005FD023(void)
{
    int local_4i;

    if (D_00C64500 < D_00CAE378) {
        D_00C64500++;
    } else {
        D_00C64500 = D_00CAE378;
    }
    for (local_4i = 0; local_4i < D_00C64500; local_4i++) {
        func_005FC326();
    }
}

/* @draft 0x005FD082 ff7 func_005FD082 */
void func_005FD082(void)
{
    D_00CAE354 = 1;
    if (!D_00C644A0) {
        if (D_00CB0C18 < 128) {
            D_00CB0C18 += D_00CB09EC;
            D_00CB09EC += 2;
            if (D_00CB0C18 > 128) {
                D_00CB0C18 = 128;
            }
        } else {
            D_00CB0C18 = 128;
            func_00609CF9();
            D_00C644A0++;
        }
    } else if (D_00C644A0 == 1) {
        if (D_00C53C84 == 1) {
            D_00C644A0++;
        } else {
            D_00C644AC -= 2;
            if (D_00C644AC == -24) {
                D_00C644A0++;
            }
        }
    } else {
        func_005FE88B(0x4000, (S_005FE88B_C *)&D_00CAE370);
        func_005FE88B(0x4000, (S_005FE88B_C *)&D_00CAE370);
        func_005FE88B(0x4000, (S_005FE88B_C *)&D_00CAE370);
        if (D_00C521B4 >= 328) {
            D_00C53C90 = 0;
            D_00CAE354 = 0;
        }
    }
}

/* @draft 0x005FD1B5 ff7 func_005FD1B5 */
void func_005FD1B5(void)
{
    s16 local_Cb;
    int local_8;
    int local_4i;

    D_00C6449C = 0;
    local_8 = D_00C6636C;
    local_4i = D_00CAE388[D_00C6636C].f41;
    if (func_005FF250((S_00607093_8 *)(local_8 * 120 + (int)&D_00CAE388[0].f00))) {
        local_Cb = func_005FBC9F(local_8, local_4i);
    } else {
        local_Cb = 1;
    }
    if (local_Cb == 2) {
        func_005FC23A(local_8, local_4i);
    }
    if (local_Cb == 1) {
        D_00C53C90 = 6;
        D_00CAE388[D_00CAE388[D_00C6636C].f41].f2D = 1;
    }
}

/* @draft 0x005FD266 ff7 func_005FD266 */
void func_005FD266(void)
{
    s16 local_Cb;
    int local_8;
    int local_4i;

    local_4i = D_00C6636C;
    local_8 = D_00CAE388[D_00C6636C].f41;
    if (func_005FF250((S_00607093_8 *)(D_00C6636C * 120 + (int)&D_00CAE388[0].f00))) {
        local_Cb = func_005FBC9F(local_8, local_4i);
        if (local_Cb == 2) {
            func_005FC23A(local_8, local_4i);
        }
        if (local_Cb == 1) {
            func_005FC23A(local_8, local_4i);
        }
    } else {
        func_005FC23A(local_8, local_4i);
    }
}
