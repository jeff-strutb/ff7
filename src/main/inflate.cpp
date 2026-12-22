#include "game.h"

/* @draft 0x0041D270 ff7 func_0041D270 */
int func_0041D270(u8 *arg0, u8 *arg1)
{
    int local_401Cc;
    int local_4018n;
    int local_4014l[4096];
    int local_14c;
    int local_10a;
    u8 local_Cj[4];
    u8 local_8i[8];

    *(int *)((char *)local_8i + 4) = 0;
    local_4018n = 0;
    D_0099F11C = arg0;
    D_0099F12C = arg1;
    D_0099F134 = 0;
    D_0099F130 = 0;
    D_0099F118 = (int)local_4014l;
    if (D_0099F11C[D_0099F134++] != 31) {
        local_401Cc = 1;
    } else {
        local_401Cc = 0;
    }
    if (local_401Cc | D_0099F11C[D_0099F134++] != 139) {
        return -1;
    }
    if (D_0099F11C[D_0099F134++] != 8) {
        return -1;
    }
    if (D_0099F11C[D_0099F134++]) {
        return -1;
    }
    D_0099F134++;
    D_0099F134++;
    D_0099F134++;
    D_0099F134++;
    D_0099F134++;
    D_0099F134++;
    local_10a = func_0041D4E0();
    if (local_10a == 3) {
        return -1;
    }
    if (local_10a) {
        return -1;
    }
    for (local_14c = 0; local_14c < 8; local_14c++) {
        local_Cj[local_14c] = D_0099F11C[D_0099F134];
        D_0099F134++;
    }
    *(int *)((char *)local_8i + 4) = local_Cj[0] | local_Cj[1] * 256 | (local_Cj[2] | local_Cj[3] * 256) << 16;
    local_4018n = local_8i[0] | local_8i[1] * 256 | (local_8i[2] | local_8i[3] * 256) << 16;
    if (local_4018n != D_0099F130) {
        return -1;
    }
    return local_4018n;
}

/* @draft 0x0041D4E0 ff7 func_0041D4E0 */
int func_0041D4E0(void)
{
    int local_8a;
    int local_4i;

    D_0099F130 = 0;
    D_0099F124 = 0;
    D_0099F120 = 0;
    do {
        D_0099F128 = 0;
        local_4i = func_0041D55D((int *)(int)&local_8a);
        if (local_4i) {
            return local_4i;
        }
    } while (!local_8a);
    while (D_0099F124 >= 8) {
        D_0099F124 -= 8;
        D_0099F134--;
    }
    return 0;
}

/* @draft 0x0041D55D ff7 func_0041D55D */
int func_0041D55D(int *arg0)
{
    u32 local_Cb;
    int local_8;
    u32 local_4i;

    local_4i = D_0099F120;
    local_Cb = D_0099F124;
    while (local_Cb < 1) {
        local_4i |= D_0099F11C[D_0099F134] << local_Cb;
        D_0099F134++;
        local_Cb += 8;
    }
    *arg0 = local_4i & 1;
    local_4i >>= 1;
    local_Cb--;
    while (local_Cb < 2) {
        local_4i |= D_0099F11C[D_0099F134] << local_Cb;
        D_0099F134++;
        local_Cb += 8;
    }
    local_8 = local_4i & 3;
    local_4i >>= 2;
    local_Cb -= 2;
    D_0099F120 = local_4i;
    D_0099F124 = local_Cb;
    if (local_8 == 2) {
        return func_0041E618();
    }
    if (!local_8) {
        return func_0041D667();
    }
    if (local_8 == 1) {
        return func_0041D7FF();
    }
    return 2;
}

/* @draft 0x0041D667 ff7 func_0041D667 */
int func_0041D667(void)
{
    int local_10i;
    u32 local_Cd;
    int local_8e;
    u32 local_4i;

    local_4i = D_0099F120;
    local_Cd = D_0099F124;
    local_8e = D_0099F130;
    local_10i = local_Cd & 7;
    local_4i >>= local_10i;
    local_Cd -= local_10i;
    while (local_Cd < 16) {
        local_4i |= D_0099F11C[D_0099F134] << local_Cd;
        D_0099F134++;
        local_Cd += 8;
    }
    local_10i = local_4i & 0xffff;
    local_4i >>= 16;
    local_Cd -= 16;
    while (local_Cd < 16) {
        local_4i |= D_0099F11C[D_0099F134] << local_Cd;
        D_0099F134++;
        local_Cd += 8;
    }
    if (local_10i != (u16)~local_4i) {
        return 1;
    }
    local_4i >>= 16;
    local_Cd -= 16;
    while (local_10i--) {
        while (local_Cd < 8) {
            local_4i |= D_0099F11C[D_0099F134] << local_Cd;
            D_0099F134++;
            local_Cd += 8;
        }
        D_0099F12C[local_8e] = local_4i;
        local_8e++;
        local_4i >>= 8;
        local_Cd -= 8;
    }
    D_0099F130 = local_8e;
    D_0099F120 = local_4i;
    D_0099F124 = local_Cd;
    return 0;
}

/* @draft 0x0041D7FF ff7 func_0041D7FF */
int func_0041D7FF(void)
{
    int local_494c[288];
    S_0041D991_m8 *local_14g;
    int local_10e;
    int local_Cg;
    S_0041D991_m8 *local_8g;
    int local_4i;

    for (local_Cg = 0; local_Cg < 144; local_Cg++) {
        local_494c[local_Cg] = 8;
    }
    for (; local_Cg < 256; local_Cg++) {
        local_494c[local_Cg] = 9;
    }
    for (; local_Cg < 280; local_Cg++) {
        local_494c[local_Cg] = 7;
    }
    for (; local_Cg < 288; local_Cg++) {
        local_494c[local_Cg] = 8;
    }
    local_10e = 7;
    local_Cg = func_0041D991((u32 *)(int)local_494c, 288, 257, (s16 *)D_007B6D58, (u8 *)D_007B6D98, (int *)(int)&local_8g, (int *)(int)&local_10e);
    if (local_Cg) {
        return local_Cg;
    }
    for (local_Cg = 0; local_Cg < 30; local_Cg++) {
        local_494c[local_Cg] = 5;
    }
    local_4i = 5;
    local_Cg = func_0041D991((u32 *)(int)local_494c, 30, 0, (s16 *)D_007B6DD8, (u8 *)D_007B6E18, (int *)(int)&local_14g, (int *)(int)&local_4i);
    if (local_Cg > 1) {
        func_0041E1C6(local_8g);
        return local_Cg;
    }
    if (func_0041E1F8(local_8g, (int)local_14g, local_10e, local_4i)) {
        return 1;
    }
    func_0041E1C6(local_8g);
    func_0041E1C6(local_14g);
    return 0;
}

/* WHAT IT DOES: Builds the tables that decode one Huffman code.
 * HOW: This is huft_build of gzip: it counts the codes of each length, checks them, sorts the
 *      values by length, and writes linked tables of at most m bits each. An entry holds the
 *      operation, the number of bits, and a value or the next table.
 * Entry: the code lengths, their number, the number of simple values, the base values and the
 *        extra bits for the others, where the table goes, the bits to look up at once.
 * Exit: 0 for a full code, 1 for one that is not full, 2 for bad lengths, 3 for no memory. */
/* @implements 0x0041D991 ff7 func_0041D991 */
int func_0041D991(u32 *arg0, u32 arg1, u32 arg2, s16 *arg3, u8 *arg4, int *arg5, int *arg6)
{
    int local_58Cg;
    u32 local_588e;
    int local_584e;
    u32 local_580b;
    u32 local_57Cf;
    u32 local_578c;
    int local_574p;
    int local_570a;
    int local_56Cd;
    int local_568n;
    int local_564o[15];
    int local_528p;
    int local_524m;
    u32 *local_520n;
    u32 local_51Cb;
    int local_518k[287];
    S_0041D991_m9C *local_9Ca;
    int local_98o[16];
    int local_58m;
    int local_54m[16];
    u8 local_14o[4];
    int local_10l;
    int local_Ck;
    S_0041D991_m8 *local_8i;
    u32 *local_4i;

    for (local_58Cg = 0; local_58Cg < 17; local_58Cg++) {
        *(int *)((char *)&local_58m + local_58Cg * 4) = 0;
    }
    local_4i = arg0;
    local_578c = arg1;
    do {
        (*(int *)((char *)&local_58m + *local_4i * 4))++;
        local_4i++;
        local_578c--;
    } while (local_578c);
    if (local_58m == arg1) {
        *arg5 = 0;
        *arg6 = 0;
        return 0;
    }
    local_588e = *arg6;
    for (local_580b = 1; local_580b <= 16; local_580b++) {
        if (*(int *)((char *)&local_58m + local_580b * 4)) {
            break;
        }
    }
    local_584e = local_580b;
    if (local_588e < local_580b) {
        local_588e = local_580b;
    }
    for (local_578c = 16; local_578c; local_578c--) {
        if (*(int *)((char *)&local_58m + local_578c * 4)) {
            break;
        }
    }
    local_528p = local_578c;
    if (local_588e > local_578c) {
        local_588e = local_578c;
    }
    *arg6 = local_588e;
    for (local_574p = 1 << local_580b; local_580b < local_578c; local_580b++, local_574p *= 2) {
        local_574p -= *(int *)((char *)&local_58m + local_580b * 4);
        if (local_574p < 0) {
            return 2;
        }
    }
    local_574p -= *(int *)((char *)&local_58m + local_578c * 4);
    if (local_574p < 0) {
        return 2;
    }
    *(int *)((char *)&local_58m + local_578c * 4) += local_574p;
    local_580b = 0;
    local_568n = local_580b;
    local_4i = (u32 *)(int)local_54m;
    local_520n = (u32 *)(int)local_564o;
    while ((--local_578c) != 0) {
        local_580b += *local_4i;
        *local_520n = local_580b;
        local_520n++;
        local_4i++;
    }
    local_4i = arg0;
    local_578c = 0;
    do {
        if (local_580b = *local_4i++) {
            local_518k[*(int *)((char *)&local_56Cd + local_580b * 4)] = local_578c;
            (*(int *)((char *)&local_56Cd + local_580b * 4))++;
        }
        local_578c++;
    } while (local_578c < arg1);
    local_578c = 0;
    local_56Cd = local_578c;
    local_4i = (u32 *)(int)local_518k;
    local_570a = -1;
    local_524m = -local_588e;
    local_98o[0] = 0;
    local_8i = 0;
    for (local_57Cf = 0; local_584e <= local_528p; local_584e++) {
        local_Ck = *(int *)((char *)&local_58m + local_584e * 4);
        while (local_Ck--) {
            while (local_584e > (int)(local_524m + local_588e)) {
                local_570a++;
                local_524m += local_588e;
                local_57Cf = local_528p - local_524m;
                local_57Cf = local_57Cf > local_588e ? local_588e : local_57Cf;
                local_580b = local_584e - local_524m;
                local_51Cb = 1 << local_580b;
                if (local_51Cb > local_Ck + 1) {
                    local_51Cb -= local_Ck + 1;
                    local_520n = (u32 *)((int)&local_58m + local_584e * 4);
                    while ((++local_580b) < local_57Cf) {
                        local_51Cb *= 2;
                        local_520n++;
                        if (local_51Cb <= *local_520n) {
                            break;
                        }
                        local_51Cb -= *local_520n;
                    }
                }
                local_57Cf = 1 << local_580b;
                local_8i = func_0041E15A(local_57Cf * 8 + 8);
                if (!local_8i) {
                    if (local_570a) {
                        func_0041E1C6((S_0041D991_m8 *)local_98o[0]);
                    }
                    return 3;
                }
                D_0099F128 = D_0099F128 + local_57Cf + 1;
                *arg5 = (int)local_8i + 8;
                arg5 = (int *)((int)local_8i + 4);
                *arg5 = 0;
                local_8i++;
                local_98o[local_570a] = (int)local_8i;
                if (local_570a) {
                    *(int *)((char *)&local_56Cd + local_570a * 4) = local_578c;
                    local_14o[1] = local_588e;
                    local_14o[0] = local_580b + 16;
                    local_10l = (int)local_8i;
                    local_580b = local_578c >> local_524m - local_588e;
                    (*(Block8 **)((char *)&local_9Ca + local_570a * 4))[local_580b] = *(Block8 *)local_14o;
                }
            }
            local_14o[1] = local_584e - local_524m;
            if ((int)local_4i >= (int)local_518k + arg1 * 4) {
                local_14o[0] = 99;
            } else if (*local_4i < arg2) {
                local_14o[0] = (*local_4i < 256) + 15;
                *(s16 *)&local_10l = *local_4i;
                local_4i++;
            } else {
                local_14o[0] = *(u8 *)((char *)arg4 + (*local_4i - arg2) * 2);
                *(s16 *)&local_10l = arg3[(*local_4i - arg2)];
                local_4i++;
            }
            local_51Cb = 1 << local_584e - local_524m;
            for (local_580b = local_578c >> local_524m; local_580b < local_57Cf; local_580b += local_51Cb) {
                ((Block8 *)local_8i)[local_580b] = *(Block8 *)local_14o;
            }
            for (local_580b = 1 << local_584e - 1; local_578c & local_580b; local_580b >>= 1) {
                local_578c ^= local_580b;
            }
            local_578c ^= local_580b;
            while ((local_578c & (1 << local_524m) - 1) != *(int *)((char *)&local_56Cd + local_570a * 4)) {
                local_570a--;
                local_524m -= local_588e;
            }
        }
    }
    return local_574p && local_528p != 1;
}

/* @draft 0x0041E15A ff7 func_0041E15A */
S_0041D991_m8 *func_0041E15A(int arg0)
{
    int local_8a;
    S_0041D991_m8 *local_4i;

    local_4i = 0;
    local_8a = (u32)(arg0 + 3) >> 2;
    if ((u32)(D_0099F138 + local_8a) <= 0x1000) {
        local_4i = (S_0041D991_m8 *)(D_0099F118 + D_0099F138 * 4);
        D_0099F138 += local_8a;
    } else {
        D_0099F138 = 0;
        local_4i = func_0041E15A(arg0);
    }
    return local_4i;
}

/* @draft 0x0041E1C6 ff7 func_0041E1C6 */
int func_0041E1C6(S_0041D991_m8 *arg0)
{
    S_0041D991_m8 *local_8a;
    S_0041D991_m8 *local_4i;

    local_4i = arg0;
    while (local_4i) {
        local_4i--;
        local_8a = local_4i->f04;
        local_4i = local_8a;
    }
    return 0;
}

/* @draft 0x0041E1F8 ff7 func_0041E1F8 */
int func_0041E1F8(S_0041D991_m8 *arg0, int arg1, u32 arg2, u32 arg3)
{
    int local_24k;
    int local_20i;
    u32 local_1Cj;
    int local_18e;
    int local_14b;
    u32 local_10;
    int local_Ci;
    S_0041E1F8_m8 *local_8h;
    u32 local_4i;

    local_4i = D_0099F120;
    local_1Cj = D_0099F124;
    local_18e = D_0099F130;
    local_14b = D_007B6E58[arg2];
    local_20i = D_007B6E58[arg3];
    for (;;) {
        if (local_1Cj < arg2) {
            local_4i |= D_0099F11C[D_0099F134] << local_1Cj;
            D_0099F134++;
            local_1Cj += 8;
            continue;
        }
        local_8h = (S_0041E1F8_m8 *)((int)arg0 + (local_4i & local_14b) * 8);
        local_10 = local_8h->f00;
        if (local_10 > 16) {
            do {
                if (local_10 == 99) {
                    return 1;
                }
                local_4i >>= local_8h->f01;
                local_1Cj -= local_8h->f01;
                local_10 -= 16;
                while (local_1Cj < local_10) {
                    local_4i |= D_0099F11C[D_0099F134] << local_1Cj;
                    D_0099F134++;
                    local_1Cj += 8;
                }
                local_8h = (S_0041E1F8_m8 *)(local_8h->f04 + (local_4i & D_007B6E58[local_10]) * 8);
                local_10 = local_8h->f00;
            } while (local_10 > 16);
        }
        local_4i >>= local_8h->f01;
        local_1Cj -= local_8h->f01;
        if (local_10 == 16) {
            D_0099F12C[local_18e] = local_8h->f04;
            local_18e++;
        } else {
            if (local_10 == 15) {
                break;
            }
            while (local_1Cj < local_10) {
                local_4i |= D_0099F11C[D_0099F134] << local_1Cj;
                D_0099F134++;
                local_1Cj += 8;
            }
            local_24k = *(u16 *)((char *)local_8h + 4) + (local_4i & D_007B6E58[local_10]);
            local_4i >>= local_10;
            local_1Cj -= local_10;
            while (local_1Cj < arg3) {
                local_4i |= D_0099F11C[D_0099F134] << local_1Cj;
                D_0099F134++;
                local_1Cj += 8;
            }
            local_8h = (S_0041E1F8_m8 *)(arg1 + (local_4i & local_20i) * 8);
            local_10 = local_8h->f00;
            if (local_10 > 16) {
                do {
                    if (local_10 == 99) {
                        return 1;
                    }
                    local_4i >>= local_8h->f01;
                    local_1Cj -= local_8h->f01;
                    local_10 -= 16;
                    while (local_1Cj < local_10) {
                        local_4i |= D_0099F11C[D_0099F134] << local_1Cj;
                        D_0099F134++;
                        local_1Cj += 8;
                    }
                    local_8h = (S_0041E1F8_m8 *)(local_8h->f04 + (local_4i & D_007B6E58[local_10]) * 8);
                    local_10 = local_8h->f00;
                } while (local_10 > 16);
            }
            local_4i >>= local_8h->f01;
            local_1Cj -= local_8h->f01;
            while (local_1Cj < local_10) {
                local_4i |= D_0099F11C[D_0099F134] << local_1Cj;
                D_0099F134++;
                local_1Cj += 8;
            }
            local_Ci = local_18e - *(u16 *)((char *)local_8h + 4) - (local_4i & D_007B6E58[local_10]);
            local_4i >>= local_10;
            local_1Cj -= local_10;
            local_10 = local_24k;
            if (local_10) {
                do {
                    D_0099F12C[local_18e] = D_0099F12C[local_Ci];
                    local_18e++;
                    local_Ci++;
                    local_10--;
                } while (local_10);
            }
            local_24k = 0;
        }
    }
    D_0099F130 = local_18e;
    D_0099F120 = local_4i;
    D_0099F124 = local_1Cj;
    return 0;
}

/* WHAT IT DOES: Unpacks one block that brings its own Huffman codes.
 * HOW: This is inflate_dynamic of gzip: it reads the lengths of the codes, which are packed by
 *      a code of their own, builds the two tables and unpacks with them. Where a table is not
 *      full it returns -1. The call behind each of these returns frees the table as gzip does,
 *      but is never reached. The compiler drops it from the code.
 * Entry: the bit buffer D_0099F120 and its bit count D_0099F124.
 * Exit: 0 when done, 1 to 3 or -1 for an error. */
/* @implements 0x0041E618 ff7 func_0041E618 */
int func_0041E618(void)
{
    u32 local_528f;
    int local_524c;
    int local_520;
    S_0041E618_m51C *local_51Ce;
    u32 local_518b;
    u32 local_514p;
    u32 local_510;
    u32 local_50Ca;
    u32 local_508o;
    S_0041D991_m8 *local_504l;
    int local_500;
    u32 local_4FCd;
    int local_4F8b[316];
    u32 local_8h;
    u32 local_4i;

    local_8h = D_0099F120;
    local_518b = D_0099F124;
    while (local_518b < 5) {
        local_8h |= D_0099F11C[D_0099F134] << local_518b;
        D_0099F134++;
        local_518b += 8;
    }
    local_50Ca = (local_8h & 0x1f) + 257;
    local_8h >>= 5;
    local_518b -= 5;
    while (local_518b < 5) {
        local_8h |= D_0099F11C[D_0099F134] << local_518b;
        D_0099F134++;
        local_518b += 8;
    }
    local_4FCd = (local_8h & 0x1f) + 1;
    local_8h >>= 5;
    local_518b -= 5;
    while (local_518b < 4) {
        local_8h |= D_0099F11C[D_0099F134] << local_518b;
        D_0099F134++;
        local_518b += 8;
    }
    local_4i = (local_8h & 0xf) + 4;
    local_8h >>= 4;
    local_518b -= 4;
    if (local_50Ca > 286 || local_4FCd > 30) {
        return 1;
    }
    for (local_514p = 0; local_514p < local_4i; local_514p++) {
        while (local_518b < 3) {
            local_8h |= D_0099F11C[D_0099F134] << local_518b;
            D_0099F134++;
            local_518b += 8;
        }
        local_4F8b[D_007B6D08[local_514p]] = local_8h & 7;
        local_8h >>= 3;
        local_518b -= 3;
    }
    for (; local_514p < 19; local_514p++) {
        local_4F8b[D_007B6D08[local_514p]] = 0;
    }
    local_510 = 7;
    local_508o = func_0041D991((u32 *)(int)local_4F8b, 19, 19, 0, 0, (int *)(int)&local_504l, (int *)(int)&local_510);
    if (local_508o) {
        if (local_508o == 1) {
            func_0041E1C6(local_504l);
        }
        return local_508o;
    }
    local_528f = local_50Ca + local_4FCd;
    local_524c = D_007B6E58[local_510];
    local_520 = 0;
    local_508o = local_520;
    while (local_508o < local_528f) {
        while (local_518b < local_510) {
            local_8h |= D_0099F11C[D_0099F134] << local_518b;
            D_0099F134++;
            local_518b += 8;
        }
        local_51Ce = (S_0041E618_m51C *)((local_8h & local_524c) * 8 + (int)local_504l);
        local_514p = local_51Ce->f01;
        local_8h >>= local_514p;
        local_518b -= local_514p;
        local_514p = local_51Ce->f04;
        if (local_514p < 16) {
            local_520 = local_514p;
            local_4F8b[local_508o] = local_520;
            local_508o++;
        } else if (local_514p == 16) {
            while (local_518b < 2) {
                local_8h |= D_0099F11C[D_0099F134] << local_518b;
                D_0099F134++;
                local_518b += 8;
            }
            local_514p = (local_8h & 3) + 3;
            local_8h >>= 2;
            local_518b -= 2;
            if (local_508o + local_514p > local_528f) {
                return 1;
            }
            while (local_514p--) {
                local_4F8b[local_508o] = local_520;
                local_508o++;
            }
        } else if (local_514p == 17) {
            while (local_518b < 3) {
                local_8h |= D_0099F11C[D_0099F134] << local_518b;
                D_0099F134++;
                local_518b += 8;
            }
            local_514p = (local_8h & 7) + 3;
            local_8h >>= 3;
            local_518b -= 3;
            if (local_508o + local_514p > local_528f) {
                return 1;
            }
            while (local_514p--) {
                local_4F8b[local_508o] = 0;
                local_508o++;
            }
            local_520 = 0;
        } else {
            while (local_518b < 7) {
                local_8h |= D_0099F11C[D_0099F134] << local_518b;
                D_0099F134++;
                local_518b += 8;
            }
            local_514p = (local_8h & 0x7f) + 11;
            local_8h >>= 7;
            local_518b -= 7;
            if (local_508o + local_514p > local_528f) {
                return 1;
            }
            while (local_514p--) {
                local_4F8b[local_508o] = 0;
                local_508o++;
            }
            local_520 = 0;
        }
    }
    func_0041E1C6(local_504l);
    D_0099F120 = local_8h;
    D_0099F124 = local_518b;
    local_510 = D_007B6E7C;
    local_508o = func_0041D991((u32 *)(int)local_4F8b, local_50Ca, 257, (s16 *)D_007B6D58, (u8 *)D_007B6D98, (int *)(int)&local_504l, (int *)(int)&local_510);
    if (local_508o) {
        if (local_508o == 1) {
            return -1;
            func_0041E1C6(local_504l);
        }
        return local_508o;
    }
    local_500 = D_007B6E80;
    local_508o = func_0041D991((u32 *)((int)local_4F8b + local_50Ca * 4), local_4FCd, 0, (s16 *)D_007B6DD8, (u8 *)D_007B6E18, (int *)(int)&local_51Ce, (int *)(int)&local_500);
    if (local_508o) {
        if (local_508o == 1) {
            return -1;
            func_0041E1C6((S_0041D991_m8 *)local_51Ce);
        }
        func_0041E1C6(local_504l);
        return local_508o;
    }
    if (func_0041E1F8(local_504l, (int)local_51Ce, local_510, local_500)) {
        return 1;
    }
    func_0041E1C6(local_504l);
    func_0041E1C6((S_0041D991_m8 *)local_51Ce);
    return 0;
}
