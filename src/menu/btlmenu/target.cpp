#include "game.h"

/* @draft 0x006DBB40 ff7 func_006DBB40 */
void func_006DBB40(void)
{
    switch (D_00DB5274) {
    case 0:
        D_00DB5248 = D_00999F48;
        break;
    case 1:
        D_00DB5248 = D_00999F4A;
    }
}

/* @draft 0x006DBB7C ff7 func_006DBB7C */
void func_006DBB7C(int arg0)
{
    int local_4i;

    if (!D_00DB5248) {
    } else {
        switch (arg0 & 3) {
        case 0:
            if (D_00DB527C < 4 && D_00DB5248 & 0xf) {
L_006DBBD7:
                for (local_4i = 0; local_4i < 20; local_4i++) {
                    D_00DB527C++;
                    D_00DB527C = D_00DB527C % 4;
                    if (D_00DB5248 & 1 << D_00DB527C) {
                        break;
                    }
                }
            } else {
                for (local_4i = 0; local_4i < 20; local_4i++) {
                    D_00DB527C++;
                    if (D_00DB527C >= 12) {
                        D_00DB527C = 4;
                    }
                    if (D_00DB5248 & 1 << D_00DB527C) {
                        break;
                    }
                }
                if (!(D_00DB5248 & 1 << D_00DB527C)) {
                    goto L_006DBBD7;
                }
            }
            break;
        case 1:
            if (!(D_00DB5248 & 0xf)) {
                break;
            }
            for (local_4i = 0; local_4i < 20; local_4i++) {
                D_00DB527C++;
                D_00DB527C = D_00DB527C % 4;
                if (D_00DB5248 & 1 << D_00DB527C) {
                    break;
                }
            }
            break;
        case 2:
            if (!(D_00DB5248 & ~0xf)) {
            } else {
                for (local_4i = 0; local_4i < 20; local_4i++) {
                    D_00DB527C++;
                    if (D_00DB527C >= 12) {
                        D_00DB527C = 4;
                    }
                    if (D_00DB5248 & 1 << D_00DB527C) {
                        break;
                    }
                }
            }
        }
        D_00DB5280 = D_00DB527C;
        D_00DB5284 = D_00DB5280;
    }
}

/* @draft 0x006DBDBD ff7 func_006DBDBD */
int func_006DBDBD(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (1 << D_00DB527C & D_00DB5248 & D_00999F5A[local_4i]) {
            return local_4i;
        }
    }
    return 0;
}

/* @draft 0x006DBE12 ff7 func_006DBE12 */
void func_006DBE12(void)
{
    int unused_8d;
    int local_4i;

    local_4i = func_006C6CA8(1);
    func_006DBB40();
    if (D_00DB526C & 4) {
        if (!(D_00DB526C & 0x40)) {
            if (local_4i == 2) {
                if (D_00DB526C & 2) {
                    D_00DB5278 = 2;
                    D_00DB527C = 4;
                } else {
                    D_00DB5278 = 1;
                    D_00DB527C = D_00DB5264;
                }
            } else if (D_00DB526C & 2) {
                D_00DB5278 = 1;
                D_00DB527C = 0;
            } else {
                D_00DB5278 = 2;
                D_00DB527C = 4;
            }
            D_00DB5240 = func_006DBDBD();
            D_00DB5278 |= 4;
        } else {
            D_00DB5278 = 4;
        }
    } else if (D_00DB526C & 2) {
        if (local_4i == 2) {
            if (D_00DB526C & 0x10) {
                D_00DB5278 = 2;
            } else {
                D_00DB5278 = 0;
            }
            D_00DB527C = 4;
        } else {
            if (D_00DB526C & 0x10) {
                D_00DB5278 = 1;
            } else {
                D_00DB5278 = 0;
            }
            D_00DB527C = 0;
        }
    } else if (local_4i == 2) {
        if (D_00DB526C & 0x10) {
            D_00DB5278 = 1;
        } else {
            D_00DB5278 = 0;
        }
        D_00DB527C = D_00DB5264;
    } else {
        if (D_00DB526C & 0x10) {
            D_00DB5278 = 2;
        } else {
            D_00DB5278 = 0;
        }
        D_00DB527C = D_00DB524C;
    }
    if (!(D_00DB5248 & 1 << D_00DB527C)) {
        func_006DBB7C(D_00DB5278);
        D_00DB5240 = func_006DBDBD();
    }
    D_00DB5280 = D_00DB527C;
    D_00DB5284 = D_00DB5280;
}

/* @draft 0x006DBFFB ff7 func_006DBFFB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
s16 func_006DBFFB(s16 arg0, s16 arg1, s16 arg2)
{
    s16 local_64j[10];
    s16 local_50g[10];
    s16 local_3Cl;
    s16 local_38e;
    s16 local_34;
    s16 local_30e;
    s16 local_2Ce;
    s16 local_28c;
    s16 local_24a;
    s16 local_20n;
    s16 local_1C;
    s16 local_18l;
    s16 local_14m[10];

    local_24a = 0;
    local_18l = D_00BE44D0[arg0].f00;
    local_1C = D_00BE44D0[arg0].f02;
    for (local_28c = 0; local_28c < 12; local_28c++) {
        if (local_28c == arg0) {
            continue;
        }
        if (arg1 == 1 && local_28c > 2) {
            continue;
        }
        if (arg1 == 2 && local_28c < 3) {
            continue;
        }
        if (!(D_00DB5248 & 1 << local_28c)) {
            continue;
        }
        local_30e = D_00BE44D0[local_28c].f00;
        local_34 = D_00BE44D0[local_28c].f02;
        switch (arg2) {
        case 0:
            local_38e = abs(local_18l - local_30e) <= abs(local_1C - local_34) && local_1C >= local_34;
            break;
        case 4:
            local_38e = abs(local_18l - local_30e) <= abs(local_1C - local_34) && local_1C <= local_34;
            break;
        case 2:
            local_38e = abs(local_18l - local_30e) >= abs(local_1C - local_34) && local_18l <= local_30e;
            break;
        case 6:
            local_38e = abs(local_18l - local_30e) >= abs(local_1C - local_34) && local_18l >= local_30e;
            break;
        case 1:
            local_38e = local_1C >= local_34 && local_18l <= local_30e;
            break;
        case 7:
            local_38e = local_1C >= local_34 && local_18l >= local_30e;
            break;
        case 3:
            local_38e = local_1C <= local_34 && local_18l <= local_30e;
            break;
        case 5:
            local_38e = local_1C <= local_34 && local_18l >= local_30e;
        }
        if (local_38e) {
            local_64j[local_24a] = local_28c;
            local_50g[local_24a] = local_30e;
            local_14m[local_24a] = local_34;
            local_24a++;
        }
    }
    if (!local_24a) {
        return arg0;
    }
    local_2Ce = 0x7d00;
    for (local_28c = 0; local_28c < local_24a; local_28c++) {
        local_20n = abs(local_18l - local_50g[local_28c]) + abs(local_1C - local_14m[local_28c]) >> 1;
        if (local_20n < local_2Ce) {
            local_2Ce = local_20n;
            local_3Cl = local_64j[local_28c];
        }
    }
    return local_3Cl;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006DC3D7 ff7 func_006DC3D7 */
int func_006DC3D7(void)
{
    int local_4i;

    local_4i = 0;
    if (func_0041B009(0x1000)) {
        local_4i |= 0x1000;
    }
    if (func_0041B009(0x4000)) {
        local_4i |= 0x4000;
    }
    if (func_0041B009(0x8000)) {
        local_4i |= 0x8000;
    }
    if (func_0041B009(0x2000)) {
        local_4i |= 0x2000;
    }
    return local_4i;
}

/* @draft 0x006DC451 ff7 func_006DC451 */
void func_006DC451(void)
{
    s16 local_10i;
    int local_Cd;
    int local_8e;
    u16 local_4i;

    local_Cd = func_006DC3D7();
    switch (D_00DB5278) {
    case 5:
        if (func_006EB5B1(0x2000) || func_006EB5B1(0x8000)) {
            func_0073B9CA(1);
            switch ((u32)D_00999E12) {
            case 3:
            case 5:
            case 6:
            case 7:
                if (!(D_00DB526C & 0x10) && D_00DB526C & 1) {
                    if (func_006EB5B1(0x2000)) {
                        if (!D_00DB5240) {
                            if (D_00DB5248 & D_00999F5E) {
                                D_00DB5240 = 2;
                            }
                        } else if (D_00DB5248 & D_00999F5C) {
                            D_00DB5278 = 6;
                            D_00DB5240 = 1;
                        }
                    } else {
                        if (func_006EB5B1(0x8000)) {
                            if (!D_00DB5240) {
                                if (D_00DB5248 & D_00999F5C) {
                                    D_00DB5240 = 1;
                                    D_00DB5278 = 6;
                                }
                            } else if (D_00DB5248 & D_00999F5A[0]) {
                                D_00DB5240 = 0;
                            }
                        }
                    }
                } else if (D_00DB526C & 1) {
                    if (!D_00DB5240) {
                        if (D_00DB5248 & D_00999F5E) {
                            D_00DB5240 = 2;
                        }
                    } else if (D_00DB5248 & D_00999F5A[0]) {
                        D_00DB5240 = 0;
                    }
                }
                break;
            case 4:
                if (!(D_00DB526C & 0x10) && D_00DB526C & 1) {
                    if (func_006EB5B1(0x8000)) {
                        if (D_00DB5248 & D_00999F5A[0]) {
                            D_00DB5278 = 6;
                            D_00DB5240 = 0;
                        }
                    } else {
                        if (func_006EB5B1(0x2000) && D_00DB5248 & D_00999F5E) {
                            D_00DB5278 = 6;
                            D_00DB5240 = 2;
                        }
                    }
                }
                break;
            default:
                if (!(D_00DB526C & 0x10) && D_00DB526C & 1) {
                    D_00DB5278 = 6;
                }
            }
        }
        break;
    case 6:
        if (func_006EB5B1(0x2000) || func_006EB5B1(0x8000)) {
            func_0073B9CA(1);
            switch ((u32)D_00999E12) {
            case 3:
            case 5:
            case 6:
            case 7:
                if (!(D_00DB526C & 0x10) && D_00DB526C & 1) {
                    if (func_006EB5B1(0x2000)) {
                        if (D_00DB5248 & D_00999F5A[0]) {
                            D_00DB5278 = 5;
                            D_00DB5240 = 0;
                        }
                    } else {
                        if (func_006EB5B1(0x8000) && D_00DB5248 & D_00999F5E) {
                            D_00DB5278 = 5;
                            D_00DB5240 = 2;
                        }
                    }
                }
                break;
            case 4:
                if (!(D_00DB526C & 0x10) && D_00DB526C & 1) {
                    if (func_006EB5B1(0x8000)) {
                        if (!D_00DB5240) {
                            if (D_00DB5248 & D_00999F5E) {
                                D_00DB5240 = 2;
                            }
                        } else if (D_00DB5248 & D_00999F5C) {
                            D_00DB5240 = 1;
                            D_00DB5278 = 5;
                        }
                    } else {
                        if (func_006EB5B1(0x2000)) {
                            if (!D_00DB5240) {
                                if (D_00DB5248 & D_00999F5C) {
                                    D_00DB5240 = 1;
                                    D_00DB5278 = 5;
                                }
                            } else if (D_00DB5248 & D_00999F5A[0]) {
                                D_00DB5240 = 0;
                            }
                        }
                    }
                } else if (D_00DB526C & 1) {
                    if (!D_00DB5240) {
                        if (D_00DB5248 & D_00999F5E) {
                            D_00DB5240 = 2;
                        }
                    } else if (D_00DB5248 & D_00999F5A[0]) {
                        D_00DB5240 = 0;
                    }
                }
                break;
            default:
                if (!(D_00DB526C & 0x10) && D_00DB526C & 1) {
                    D_00DB5278 = 5;
                }
            }
        }
    }
    switch ((u32)D_00DB5278) {
    case 0:
    case 1:
    case 2:
        if (!(D_00DB5248 & 1 << D_00DB527C)) {
            func_006DBB7C(D_00DB5278);
        } else if (local_Cd) {
            func_0073B9CA(1);
            switch ((u32)local_Cd) {
            case 0x1000:
                local_10i = 0;
                break;
            case 0x4000:
                local_10i = 4;
                break;
            case 0x2000:
                local_10i = 2;
                break;
            case 0x8000:
                local_10i = 6;
                break;
            case 0x3000:
                local_10i = 1;
                break;
            case 0x9000:
                local_10i = 7;
                break;
            case 0x6000:
                local_10i = 3;
                break;
            case 0xc000:
                local_10i = 5;
            }
            if (D_00DB526C & 1) {
                D_00DB527C = func_006DBFFB(D_00DB527C, D_00DB5278, local_10i);
            }
        }
        D_00DB5284 = D_00DB527C;
        break;
    case 4:
        if (!func_006C3DB2()) {
            break;
        }
        if (!D_00DB5248) {
            break;
        }
        for (local_8e = 0; local_8e < 20; local_8e++) {
            D_00DB5280++;
            D_00DB5280 = D_00DB5280 % 12;
            if (D_00DB5248 & 1 << D_00DB5280) {
                break;
            }
        }
        D_00DB5284 = D_00DB5280;
        func_006DBDBD();
        break;
    case 5:
        local_4i = D_00DB5248;
        switch (D_00999E12) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            local_4i &= D_00999F5A[D_00DB5240];
        }
        if (!func_006C3DB2()) {
            break;
        }
        if (!(local_4i & 0xf)) {
            break;
        }
        for (local_8e = 0; local_8e < 20; local_8e++) {
            D_00DB5280++;
            D_00DB5280 = D_00DB5280 % 4;
            if (local_4i & 1 << D_00DB5280) {
                break;
            }
        }
        D_00DB5284 = D_00DB5280;
        func_006DBDBD();
        break;
    case 6:
        local_4i = D_00DB5248;
        switch (D_00999E12) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            local_4i &= D_00999F5A[D_00DB5240];
        }
        if (!func_006C3DB2()) {
        } else if (!(local_4i & ~0xf)) {
        } else {
            for (local_8e = 0; local_8e < 20; local_8e++) {
                D_00DB5280++;
                if (D_00DB5280 >= 12) {
                    D_00DB5280 = 4;
                }
                if (local_4i & 1 << D_00DB5280) {
                    break;
                }
            }
            D_00DB5284 = D_00DB5280;
            func_006DBDBD();
        }
    }
    if ((func_006EB5B1(4) || func_006EB5B1(8)) && (D_00DB526C & 8 && (D_00DB526C & 1 && !(D_00DB526C & 0x40)))) {
        func_0073B9CA(1);
        if (D_00DB5278 & 4) {
            D_00DB5278 &= 0xfb;
            if (!(D_00DB526C & 0x10)) {
                D_00DB5278 = 0;
            }
        } else {
            D_00DB5278 |= 4;
            if (D_00DB5278 == 4) {
                if (D_00DB5284 < 4) {
                    D_00DB5278 = 5;
                } else {
                    D_00DB5278 = 6;
                }
            }
            D_00DB5240 = func_006DBDBD();
        }
    }
}
