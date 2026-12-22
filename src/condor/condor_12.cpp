#include "game.h"

/* @draft 0x0060A3C0 ff7 func_0060A3C0 */
s16 func_0060A3C0(S_0060A3C0_8 *arg0, S_0060A3C0_C *arg1)
{
    s16 local_Cb[2];
    s16 local_8;
    s16 local_4i;

    func_005FC49B(arg0->f00 + 0x4000, arg0->f02 + 0x4000, arg1->f00 + 0x4000, arg1->f02 + 0x4000);
    local_Cb[0] = D_00C6697C;
    local_Cb[1] = D_00C66980;
    local_8 = 0;
    local_4i = func_005FC5F4((S_005FC5F4_8 *)(int)local_Cb);
    return local_4i;
}

/* @draft 0x0060A436 ff7 func_0060A436 */
s16 func_0060A436(s16 arg0, s16 arg1, s16 arg2)
{
    s16 local_8a;
    s16 local_4i;

    if (arg1 >= arg2) {
        local_4i = arg1;
        local_8a = arg2;
    } else {
        local_4i = arg2;
        local_8a = arg1;
    }
    if (local_4i - local_8a < 0x800) {
        if (arg0 > local_4i || arg0 < local_8a) {
            return 1;
        }
    } else if (arg0 < local_4i && arg0 > local_8a) {
        return 1;
    }
    return 0;
}

/* @draft 0x0060A4C0 ff7 func_0060A4C0 */
s16 func_0060A4C0(int arg0, s16 arg1, s16 arg2)
{
    s16 local_8a[2];
    s16 local_4i;

    local_8a[0] = arg1;
    local_8a[1] = arg2;
    local_4i = 0;
    D_00C66938 = func_0060A3C0((S_0060A3C0_8 *)(arg0 + 40), (S_0060A3C0_C *)(int)local_8a);
    D_00C6693C = func_0060A3C0((S_0060A3C0_8 *)(arg0 + 40), (S_0060A3C0_C *)(arg0 + 48));
    D_00C66948 = func_0060A3C0((S_0060A3C0_8 *)(arg0 + 40), (S_0060A3C0_C *)(arg0 + 56));
    D_00C66948 += 8;
    if (func_0060A436(D_00C66938, D_00C6693C, D_00C66948)) {
        return 1;
    }
    D_00C66938 = func_0060A3C0((S_0060A3C0_8 *)(arg0 + 48), (S_0060A3C0_C *)(int)local_8a);
    D_00C6693C = func_0060A3C0((S_0060A3C0_8 *)(arg0 + 48), (S_0060A3C0_C *)(arg0 + 56));
    D_00C66948 = func_0060A3C0((S_0060A3C0_8 *)(arg0 + 48), (S_0060A3C0_C *)(arg0 + 40));
    if (func_0060A436(D_00C66938, D_00C6693C, D_00C66948)) {
        return 1;
    }
    return 0;
}

/* @draft 0x0060A5F2 ff7 func_0060A5F2 */
s16 func_0060A5F2(S_00607093_8 *arg0)
{
    s16 local_18;
    s16 local_14g;
    s16 local_10e;
    s16 local_Cg;
    S_0060A5F2_m8 *local_8g;
    s16 local_4i;

    local_Cg = arg0->f50;
    local_14g = arg0->f52;
    local_18 = local_Cg + 0x4000;
    local_4i = local_14g + 0x4000;
    local_8g = (S_0060A5F2_m8 *)D_00C53C98;
    for (local_10e = 0; local_10e < D_00C52154; local_10e++, local_8g++) {
        if (local_18 < local_8g->f40) {
            continue;
        }
        if (local_18 > local_8g->f42) {
            continue;
        }
        if (local_4i < local_8g->f44) {
            continue;
        }
        if (local_4i > local_8g->f46) {
            continue;
        }
        if (func_0060A4C0((int)local_8g, local_Cg, local_14g)) {
            continue;
        }
        arg0->f60 = local_8g->f48;
        arg0->f64 = local_8g->f4A;
        return local_10e;
    }
    return -1;
}

/* @draft 0x0060A6EE ff7 func_0060A6EE */
s16 func_0060A6EE(S_00607093_8 *arg0, s16 arg1)
{
    s16 local_14i;
    s16 local_10d;
    s16 local_Cf;
    S_0060A6EE_m8 *local_8f;
    s16 local_4i;

    local_Cf = arg0->f50;
    local_10d = arg0->f52;
    local_14i = local_Cf + 0x4000;
    local_4i = local_10d + 0x4000;
    local_8f = (S_0060A6EE_m8 *)(arg1 * 76 + (int)D_00C53C98);
    if (local_14i < local_8f->f40) {
        return -1;
    }
    if (local_14i > local_8f->f42) {
        return -1;
    }
    if (local_4i < local_8f->f44) {
        return -1;
    }
    if (local_4i > local_8f->f46) {
        return -1;
    }
    if (func_0060A4C0((int)local_8f, local_Cf, local_10d)) {
        return -1;
    }
    return arg1;
}

/* @draft 0x0060A7B4 ff7 func_0060A7B4 */
s16 func_0060A7B4(S_00607093_8 *arg0)
{
    s16 local_4i;

    local_4i = func_0060A6EE(arg0, D_00C53CB8[arg0->f0A].f00);
    if (local_4i != -1) {
        return local_4i;
    }
    local_4i = func_0060A6EE(arg0, D_00C53CB8[arg0->f0A].f02);
    if (local_4i != -1) {
        return local_4i;
    }
    local_4i = func_0060A6EE(arg0, D_00C53CB8[arg0->f0A].f04);
    if (local_4i != -1) {
        return local_4i;
    }
    return func_0060A5F2(arg0);
}

/* @draft 0x0060A861 ff7 func_0060A861 */
s16 func_0060A861(S_00607093_8 *arg0, S_0060A861_C *arg1)
{
    s16 local_10i[2];
    s16 local_Cd;
    s16 local_8e[2];
    s16 local_4i;

    local_8e[0] = arg0->f50;
    local_8e[1] = arg0->f52;
    local_4i = 0;
    local_10i[0] = D_00C52A68;
    local_10i[1] = D_00C52A6A;
    local_Cd = 0;
    if (arg1->f20 == -1) {
        return 1;
    }
    if (arg1->f22 == -1) {
        return 2;
    }
    if (arg1->f24 == -1) {
        return 3;
    }
    return 0;
}

/* @draft 0x0060A8DC ff7 func_0060A8DC */
s16 func_0060A8DC(s16 arg0, s16 arg1)
{
    s16 local_4i;

    local_4i = arg0 - arg1;
    if (local_4i < 0) {
        local_4i = -local_4i;
    }
    if (local_4i <= 0x400) {
        return 1;
    }
    return -1;
}

/* @draft 0x0060A91A ff7 func_0060A91A */
s16 func_0060A91A(S_00607093_8 *arg0)
{
    s16 local_14i;
    s16 local_10d;
    s16 local_Cf;
    s16 local_8f;
    S_0060A861_C *local_4i;

    local_4i = (S_0060A861_C *)(arg0->f0A * 76 + (int)D_00C53C98);
    local_8f = func_0060A861(arg0, local_4i);
    switch (local_8f) {
    case 1:
        local_10d = func_0060A3C0((S_0060A3C0_8 *)((int)local_4i + 40), (S_0060A3C0_C *)((int)local_4i + 48));
        break;
    case 2:
        local_10d = func_0060A3C0((S_0060A3C0_8 *)((int)local_4i + 48), (S_0060A3C0_C *)((int)local_4i + 56));
        break;
    case 3:
        local_10d = func_0060A3C0((S_0060A3C0_8 *)((int)local_4i + 56), (S_0060A3C0_C *)((int)local_4i + 40));
    }
    if (local_8f) {
        local_Cf = func_005FC5F4((S_005FC5F4_8 *)((int)arg0 + 88)) & 0xfff;
        local_14i = 0x1000 - (local_Cf & 0xfff);
        local_14i = local_14i + local_10d + 0x400 & 0xfff;
        if (local_14i >= 0x800) {
            local_10d = local_10d + 0x800 & 0xfff;
            local_10d -= 64;
        } else {
            local_10d += 64;
        }
        func_005FC74E(local_10d);
        arg0->f58 = D_00C6697C;
        arg0->f5A = D_00C66980;
        return 1;
    }
    return 0;
}

/* @draft 0x0060AA7A ff7 func_0060AA7A */
int func_0060AA7A(S_0060AF54_8 *arg0, S_00607093_8 *arg1, s16 arg2)
{
    s16 local_24k;
    s16 local_20i;
    s16 local_1Cj;
    s16 local_18e;
    s16 local_14b;
    s16 local_10;
    s16 local_Ci;
    s16 local_8h;
    s16 local_4i;

    local_24k = arg0->f48;
    local_4i = arg0->f4A;
    local_Ci = arg1->f48;
    local_18e = arg1->f4A;
    local_8h = arg0->f22 + arg1->f22 >> 1;
    local_14b = arg0->f23;
    local_1Cj = arg1->f23;
    local_10 = arg2 & 3;
    local_20i = arg2 & 0xc;
    switch (arg2) {
    case 1:
        local_10 = func_0060ADA0(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        break;
    case 2:
        local_10 = func_0060AE0D(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        break;
    case 4:
        local_10 = func_0060AE7A(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        break;
    case 8:
        local_10 = func_0060AEE7(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        break;
    case 5:
        local_10 = func_0060ADA0(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        local_20i = func_0060AE7A(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        break;
    case 9:
        local_10 = func_0060ADA0(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        local_20i = func_0060AEE7(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        break;
    case 6:
        local_10 = func_0060AE0D(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        local_20i = func_0060AE7A(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        break;
    case 10:
        local_10 = func_0060AE0D(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
        local_20i = func_0060AEE7(local_24k, local_4i, local_Ci, local_18e, local_8h, local_14b, local_1Cj);
    }
    return local_10 | local_20i;
}

/* @draft 0x0060ADA0 ff7 func_0060ADA0 */
s16 func_0060ADA0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6)
{
    if (arg1 > arg3 && arg3 == arg1 - arg5) {
        if (arg0 >= arg2 && arg2 > arg0 - arg4) {
            return 0;
        }
        if (arg0 < arg2 && arg0 > arg2 - arg4) {
            return 0;
        }
    }
    return 1;
}

/* @draft 0x0060AE0D ff7 func_0060AE0D */
s16 func_0060AE0D(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6)
{
    if (arg1 < arg3 && arg1 == arg3 - arg6) {
        if (arg0 >= arg2 && arg2 > arg0 - arg4) {
            return 0;
        }
        if (arg0 < arg2 && arg0 > arg2 - arg4) {
            return 0;
        }
    }
    return 2;
}

/* @draft 0x0060AE7A ff7 func_0060AE7A */
s16 func_0060AE7A(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6)
{
    if (arg0 > arg2 && arg2 == arg0 - arg4) {
        if (arg1 >= arg3 && arg3 > arg1 - arg5) {
            return 0;
        }
        if (arg1 < arg3 && arg1 > arg3 - arg6) {
            return 0;
        }
    }
    return 4;
}

/* @draft 0x0060AEE7 ff7 func_0060AEE7 */
s16 func_0060AEE7(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6)
{
    if (arg0 < arg2 && arg0 == arg2 - arg4) {
        if (arg1 >= arg3 && arg3 > arg1 - arg5) {
            return 0;
        }
        if (arg1 < arg3 && arg1 > arg3 - arg6) {
            return 0;
        }
    }
    return 8;
}

/* @draft 0x0060AF54 ff7 func_0060AF54 */
s16 func_0060AF54(S_0060AF54_8 *arg0)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_4i = 0;
    local_10i = local_4i;
    local_Cd = local_10i;
    local_8e = local_Cd;
    if (arg0->f5A) {
        if (arg0->f5A < 0) {
            local_Cd = 1;
        } else {
            local_Cd = 2;
        }
    }
    if (arg0->f58) {
        if (arg0->f58 < 0) {
            local_Cd |= 4;
        } else {
            local_Cd |= 8;
        }
    }
    for (local_8e = 0; local_8e < D_00CAE348; local_8e++) {
        local_10i |= func_0060AA7A(arg0, (S_00607093_8 *)D_00C52030[local_8e].f00, local_Cd);
        if (local_10i) {
            local_4i++;
        }
    }
    if (!local_10i && !local_4i) {
        if (arg0->f00 & 8) {
            local_10i = arg0->f42;
        } else {
            return 128;
        }
    }
    if (local_10i & 3 && local_10i & 0xc) {
        return 0;
    }
    if (local_Cd != local_10i) {
        local_8e = 1;
        switch (local_10i) {
        case 1:
        case 2:
            if (arg0->f5A < 0) {
                arg0->f4A--;
                arg0->f52--;
            }
            if (arg0->f5A > 0) {
                arg0->f4A++;
                arg0->f52++;
            }
            break;
        case 4:
        case 8:
            if (arg0->f58 < 0) {
                arg0->f48--;
                arg0->f50--;
            }
            if (arg0->f58 > 0) {
                arg0->f48++;
                arg0->f50++;
            }
            break;
        default:
            local_8e = 0;
        }
    } else {
        return 0;
    }
    if (local_8e) {
        arg0->f00 = arg0->f00 | 8;
        arg0->f42 = local_10i;
    }
    return local_8e;
}
