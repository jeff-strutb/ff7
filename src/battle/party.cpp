#include "game.h"

/* @draft 0x005CACE0 ff7 func_005CACE0 */
void func_005CACE0(s16 arg0, u16 arg1)
{
    S_006BB61B_mC *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    u8 local_14c;
    int *local_10a;
    int unused_Cb;
    int local_8i[2];

    D_00BF7FC4 = 0;
    D_00BF8060[arg0] = 0;
    if (D_00DB1818[arg0] == 255) {
    } else {
        D_00BF7F60 = func_006C1B4E(arg0);
        local_10a = (int *)(D_0090AFE8[D_00DB1818[arg0]] * 132 + (int)&D_00DB1374[0].f40);
        for (local_1Cj = 0; local_1Cj < 8; local_1Cj++) {
            local_20i = func_005CB063(*local_10a, (int *)(int)local_8i, (u8 *)(int)&local_14c);
            if (local_14c != 255 && (local_14c != 44 && local_8i[0] != 0xffffff)) {
                switch (D_00BF7F60->f40E) {
                case 0:
                    break;
                default:
                    local_8i[0] += arg1;
                    break;
                case 2:
                    local_8i[0] += arg1 * 2;
                    break;
                case 3:
                    local_8i[0] += arg1 * 3;
                }
                *local_10a = (local_8i[0] & 0xffffff) * 256 | local_14c;
                local_18e = func_005CB063(*local_10a, (int *)(int)local_8i, (u8 *)(int)&local_14c);
                if (local_20i < local_18e) {
                    D_00BF8060[arg0] |= 1 << local_1Cj;
                    if (local_18e == D_00BF7F20) {
                        func_006C233F(local_14c);
                        *local_10a = local_14c | ~0xff;
                    }
                }
            }
            local_10a++;
        }
        local_24k = func_006C1B2E(D_00DB1374[D_0090AFE8[D_00DB1818[arg0]]].f1D);
        local_10a = (int *)(D_0090AFE8[D_00DB1818[arg0]] * 132 + (int)&D_00DB1374[0].f60);
        for (local_1Cj = 0; local_1Cj < 8; local_1Cj++) {
            local_20i = func_005CB063(*local_10a, (int *)(int)local_8i, (u8 *)(int)&local_14c);
            if (local_14c != 255 && (local_14c != 44 && local_8i[0] != 0xffffff)) {
                switch (local_24k->f11) {
                case 0:
                    break;
                default:
                    local_8i[0] += arg1;
                    break;
                case 2:
                    local_8i[0] += arg1 * 2;
                    break;
                case 3:
                    local_8i[0] += arg1 * 3;
                }
                *local_10a = (local_8i[0] & 0xffffff) * 256 | local_14c;
                local_18e = func_005CB063(*local_10a, (int *)(int)local_8i, (u8 *)(int)&local_14c);
                if (local_20i < local_18e) {
                    D_00BF8060[arg0] |= 1 << local_1Cj + 8;
                    if (local_18e == D_00BF7F20) {
                        func_006C233F(local_14c);
                        *local_10a = local_14c | ~0xff;
                    }
                }
            }
            local_10a++;
        }
    }
}

/* @draft 0x005CB063 ff7 func_005CB063 */
int func_005CB063(int arg0, int *arg1, u8 *arg2)
{
    *arg2 = arg0 & 0xff;
    *arg1 = (u32)(arg0 & ~0xff) >> 8;
    return func_005CE235(*arg2, *arg1);
}

/* @draft 0x005CB097 ff7 func_005CB097 */
void func_005CB097(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    local_Cb = 0;
    D_00DAE0C0 = 16;
    D_00DAE0C1 = 16;
    D_00DAE0C2 = 0;
    D_00DAE0C3 = 16;
    D_00DB1F3E = D_00DB1F3E & ~0x80;
    for (local_8 = 0; local_8 < 3; local_8++) {
        if (D_00DB1818[local_8] == 255) {
            continue;
        }
        D_00BF7F60 = func_006C1B4E(local_8);
        D_00DAE0C0 += D_00BF7F60->f43C;
        local_4i += D_00BF7F60->f43D;
        local_Cb += D_00BF7F60->f437;
        D_00DAE0C2 += D_00BF7F60->f43E;
        D_00DAE0C3 += D_00BF7F60->f43F;
        if (D_00BF7F60->f23 & 1) {
            D_00DB1F3E = D_00DB1F3E | 0x80;
        }
    }
    if (local_4i + 16 < local_Cb) {
        D_00DAE0C1 = 2;
    } else {
        D_00DAE0C1 = local_4i + 16 - local_Cb;
    }
    if (D_00DAE0C0 > 32) {
        D_00DAE0C0 = 32;
    }
    if (D_00DAE0C1 > 32) {
        D_00DAE0C1 = 32;
    }
    if (D_00DAE0C2 > 32) {
        D_00DAE0C2 = 32;
    }
    if (D_00DAE0C3 > 85) {
        D_00DAE0C3 = 85;
    }
    if (D_00BF8000) {
        D_00DAE0C3 |= 0x80;
    }
}

/* @draft 0x005CB23C ff7 func_005CB23C */
void func_005CB23C(s8 arg0)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    u8 local_14b;
    int *local_10;
    u8 local_Ci;
    u8 *local_8h;
    u8 *local_4i;

    if (D_00DB1818[arg0] == 255) {
    } else {
        local_4i = func_006C1AA2(arg0);
        D_00BF7F60 = func_006C1B4E(arg0);
        func_005CF1F2(arg0, D_00BF7F60);
        D_00BF7FC4 = 0;
        local_10 = (int *)(D_0090AFE8[D_00DB1818[arg0]] * 132 + (int)&D_00DB1374[0].f40);
        for (local_18e = 0; local_18e < 8; local_18e++) {
            D_00BF7F80[local_18e] = *local_10;
            local_10++;
        }
        local_10 = (int *)(D_0090AFE8[D_00DB1818[arg0]] * 132 + (int)&D_00DB1374[0].f60);
        for (local_18e = 8; local_18e < 16; local_18e++) {
            D_00BF7F80[local_18e] = *local_10;
            local_10++;
        }
        for (local_18e = 0; local_18e < 16; local_18e++) {
            func_005CCFE8(D_00BF7F80[local_18e]);
        }
        local_8h = local_4i;
        local_10 = &D_00BF7F80[0];
        for (local_18e = 0; local_18e < 4; local_18e++) {
            local_20i = *local_10;
            local_10++;
            local_24k = *local_10;
            local_10++;
            func_005CB846(*(u8 *)((char *)D_00BF7F60 + local_18e * 2 + 0x424), *(u8 *)((char *)D_00BF7F60 + local_18e * 2 + 0x425), local_20i, local_24k, 0, 0, 0);
        }
        local_10 = (int *)D_00BF7FA0;
        for (local_18e = 0; local_18e < 4; local_18e++) {
            local_20i = *local_10;
            local_10++;
            local_24k = *local_10;
            local_10++;
            local_Ci = *local_8h;
            local_8h++;
            local_14b = *local_8h;
            local_8h++;
            func_005CB846(local_Ci, local_14b, local_20i, local_24k, 0, 0, 1);
        }
        func_005CF06C();
        func_005CECC3();
        func_005CE9C8();
        func_005CE487();
        D_00BF7F38 = D_00BF7F60->f02 + D_00BF7F38;
        D_00BF7F3A = D_00BF7F60->f03 + D_00BF7F3A;
        D_00BF7F3C = D_00BF7F60->f04 + D_00BF7F3C;
        D_00BF7F3E = D_00BF7F60->f05 + D_00BF7F3E;
        if (D_00BF7F38 > 255) {
            D_00BF7F38 = 255;
        }
        if (D_00BF7F3A > 255) {
            D_00BF7F3A = 255;
        }
        if (D_00BF7F3C > 255) {
            D_00BF7F3C = 255;
        }
        if (D_00BF7F3E > 255) {
            D_00BF7F3E = 255;
        }
        if (D_00BF7F38 < 0) {
            D_00BF7F38 = 0;
        }
        if (D_00BF7F3A < 0) {
            D_00BF7F3A = 0;
        }
        if (D_00BF7F3C < 0) {
            D_00BF7F3C = 0;
        }
        if (D_00BF7F3E < 0) {
            D_00BF7F3E = 0;
        }
        D_00BF7F60->f08 = D_00BF7F38;
        D_00BF7F60->f0A = D_00BF7F3A;
        D_00BF7F60->f0C = D_00BF7F3C;
        D_00BF7F60->f0E = D_00BF7F3E;
        func_005CE395();
        for (local_18e = 0; local_18e < 16; local_18e++) {
            func_005CCE73(D_00BF7F80[local_18e]);
        }
        func_005DD670(arg0);
        for (local_18e = 0; local_18e < 72; local_18e++) {
            if (*(u8 *)((char *)D_00BF7F60 + local_18e * 8 + 271) & 0xe0) {
                local_1Cj = *(u8 *)((char *)D_00BF7F60 + local_18e * 8 + 265) + *(u8 *)((char *)D_00BF7F60 + local_18e * 8 + 265) * ((*(u8 *)((char *)D_00BF7F60 + local_18e * 8 + 271) & 0xe0) >> 5) / 10 + 1;
                if (local_1Cj > 255) {
                    local_1Cj = 255;
                }
                *(u8 *)((char *)D_00BF7F60 + local_18e * 8 + 265) = local_1Cj;
            }
        }
        if (D_00BF7F60->f23 & 8) {
            local_18e = D_00BF7F60->f12;
            D_00BF7F60->f12 = D_00BF7F60->f16;
            D_00BF7F60->f16 = local_18e;
        }
        if (D_00BF7F60->f12 < 10) {
            D_00BF7F60->f12 = 10;
        }
        if (D_00BF7F60->f16 < 10) {
            D_00BF7F60->f16 = 10;
        }
        if (D_00BF7F60->f12 < D_00BF7F60->f10) {
            D_00BF7F60->f10 = D_00BF7F60->f12;
            D_00DB1374[D_0090AFE8[D_00DB1818[arg0]]].f2C = D_00BF7F60->f10;
        }
        if (D_00BF7F60->f16 < D_00BF7F60->f14) {
            D_00BF7F60->f14 = D_00BF7F60->f16;
            D_00DB1374[D_0090AFE8[D_00DB1818[arg0]]].f30 = D_00BF7F60->f14;
        }
        D_00DB1374[D_0090AFE8[D_00DB1818[arg0]]].f38 = D_00BF7F60->f12;
        D_00DB1374[D_0090AFE8[D_00DB1818[arg0]]].f3A = D_00BF7F60->f16;
    }
}

/* @draft 0x005CB846 ff7 func_005CB846 */
void func_005CB846(u8 arg0, u8 arg1, int arg2, int arg3, u8 arg4, u8 arg5, u8 arg6)
{
    if (arg0 == 2 && arg1 == 3) {
        func_005CB8BA(arg2, arg3, arg4, arg5, arg6);
    }
    if (arg0 == 6 && arg1 == 7) {
        func_005CB8BA(arg2, arg3, arg4, arg5, arg6);
    }
}

/* @draft 0x005CB8BA ff7 func_005CB8BA */
void func_005CB8BA(int arg0, int arg1, u8 arg2, u8 arg3, u8 arg4)
{
    u8 local_8i[8];

    local_8i[0] = arg0 & 0xff;
    local_8i[4] = D_00DAF546[local_8i[0]].f0F & 0xf;
    local_8i[1] = arg1 & 0xff;
    local_8i[5] = D_00DAF546[local_8i[1]].f0F & 0xf;
    if (local_8i[0] == 255) {
    } else if (local_8i[1] == 255) {
    } else if (local_8i[4] != 5 && local_8i[5] != 5) {
    } else if (local_8i[4] == 5 && local_8i[5] == 5) {
    } else if (local_8i[4] == 5) {
        func_005CB9AF(arg0, arg1, arg3, arg4);
    } else {
        func_005CB9AF(arg1, arg0, arg2, arg4);
    }
}

/* @draft 0x005CB9AF ff7 func_005CB9AF */
void func_005CB9AF(int arg0, int arg1, u8 arg2, u8 arg3)
{
    u8 local_18i;
    int local_14d;
    int local_10c;
    int unused_Ca[2];
    u8 local_4i;

    local_18i = arg0 & 0xff;
    local_14d = (u32)(arg0 & ~0xff) >> 8;
    *(int *)&local_4i = func_005CE235(arg0, local_14d);
    for (local_10c = 0; local_10c < 5; local_10c++) {
        D_00BF7F70[local_10c] = *(u8 *)((char *)D_00DAF546 + local_18i * 20 + local_10c + 17);
    }
    switch (D_00DAF546[local_18i].f10) {
    case 99:
        func_005CCA71(local_18i, local_4i, arg1);
        break;
    case 81:
        func_005CCCAD(local_18i, local_4i, arg1);
        break;
    case 89:
        D_00BF7F7C = 1;
        func_005CC6E3(arg1);
        break;
    case 90:
        D_00BF7F7C = 2;
        func_005CC6E3(arg1);
        break;
    case 88:
        func_005CC399(local_4i, arg1);
        break;
    case 93:
        D_00BF7F7C = 8;
        func_005CC6E3(arg1);
        break;
    case 92:
        D_00BF7F7C = 16;
        func_005CC6E3(arg1);
        break;
    case 87:
        D_00BF8020 = 1;
        func_005CBEBB(local_18i, local_4i, arg1);
        break;
    case 86:
        D_00BF8020 = 4;
        func_005CBEBB(local_18i, local_4i, arg1);
        break;
    case 85:
        D_00BF8020 = 7;
        func_005CBDF2(local_18i, local_4i, arg1);
        break;
    case 84:
        D_00BF8020 = 8;
        func_005CBD73(local_18i, local_4i, arg1);
        break;
    case 94:
        func_005CBBEF(local_4i, arg1, arg3);
        break;
    case 95:
        func_005CBCE5(local_4i, arg1, arg3);
    }
}

/* @draft 0x005CBBEF ff7 func_005CBBEF */
void func_005CBBEF(u8 arg0, int arg1, s8 arg2)
{
    u8 local_Cb;
    s16 local_8;
    int unused_4m;

    local_Cb = arg1 & 0xff;
    if (D_00DAF546[local_Cb].f0E >= 32) {
    } else {
        local_8 = D_008F5018[D_00DAF546[local_Cb].f0E];
        if (!arg2) {
            D_00BF7F60->f3C |= local_8;
        } else {
            switch (arg0) {
            case 1:
                D_00BF7F60->f3E |= local_8;
                break;
            case 2:
                D_00BF7F60->f40 |= local_8;
                break;
            case 3:
                D_00BF7F60->f42 |= local_8;
                break;
            default:
                D_00BF7F60->f42 |= local_8;
            }
        }
    }
}

/* @draft 0x005CBCE5 ff7 func_005CBCE5 */
void func_005CBCE5(u8 arg0, int arg1, s8 arg2)
{
    u8 local_8a;
    int local_4i;

    local_8a = arg1 & 0xff;
    local_4i = D_00DAF546[local_8a].f0B + D_00DAF546[local_8a].f0C * 256 + (D_00DAF546[local_8a].f0D << 16);
    if (!arg2) {
        D_00BF7F60->f44 |= local_4i;
    } else {
        D_00BF7F60->f48 |= local_4i;
    }
}

/* @draft 0x005CBD73 ff7 func_005CBD73 */
void func_005CBD73(u8 arg0, u8 arg1, int arg2)
{
    u8 local_Cb;
    u8 local_8;
    int local_4i;

    local_Cb = arg2 & 0xff;
    local_4i = (u32)(arg2 & ~0xff) >> 8;
    local_8 = D_00DAF546[local_Cb].f0F & 0xf;
    D_00BF7F68 = 0;
    switch (local_8) {
    case 6:
        func_005CC044(arg1, local_Cb, local_4i);
        break;
    case 8:
        func_005CBFCF(arg1, 253);
    }
}

/* @draft 0x005CBDF2 ff7 func_005CBDF2 */
void func_005CBDF2(u8 arg0, u8 arg1, int arg2)
{
    u8 local_Cb;
    u8 local_8;
    int local_4i;

    local_Cb = arg2 & 0xff;
    local_4i = (u32)(arg2 & ~0xff) >> 8;
    local_8 = D_00DAF546[local_Cb].f0F & 0xf;
    D_00BF7F68 = 0;
    switch (local_8) {
    case 9:
        func_005CC218(arg1, local_Cb, local_4i);
        break;
    case 10:
        func_005CBFCF(arg1, 254);
        break;
    case 11:
        func_005CC2FE(arg1, local_Cb, local_4i);
        break;
    case 12:
        func_005CBFCF(arg1, 255);
    }
}

/* @draft 0x005CBEBB ff7 func_005CBEBB */
void func_005CBEBB(u8 arg0, u8 arg1, int arg2)
{
    u8 local_Cb;
    u8 local_8;
    int local_4i;

    local_Cb = arg2 & 0xff;
    local_4i = (u32)(arg2 & ~0xff) >> 8;
    local_8 = D_00DAF546[local_Cb].f0F & 0xf;
    D_00BF7F68 = 0;
    switch (local_8) {
    case 6:
        D_00BF7F68 = 1;
        func_005CC044(arg1, local_Cb, local_4i);
        break;
    case 8:
        D_00BF7F68 = 1;
        func_005CBFCF(arg1, 253);
        break;
    case 9:
        func_005CC218(arg1, local_Cb, local_4i);
        break;
    case 10:
        func_005CBFCF(arg1, 254);
        break;
    case 11:
        func_005CC2FE(arg1, local_Cb, local_4i);
        break;
    case 12:
        func_005CBFCF(arg1, 255);
    }
}

/* @draft 0x005CBFCF ff7 func_005CBFCF */
void func_005CBFCF(u8 arg0, u8 arg1)
{
    if (D_00BF7F78 != 8) {
        *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 36) = D_00BF8020 + D_00BF7F68;
        *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 37) = arg1;
        *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 38) = D_00BF7F6F[arg0];
        D_00BF7F78++;
    }
}

/* @draft 0x005CC044 ff7 func_005CC044 */
void func_005CC044(u8 arg0, u8 arg1, int arg2)
{
    int unused_Cj;
    int local_8;
    int local_4i;

    local_4i = func_005CE235(arg1, arg2);
    switch (D_00DAF546[arg1].f10) {
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        local_8 = func_005CCDEB(D_00DAF546[arg1].f10);
        if (local_8 != -1 && D_00BF7F78 != 8) {
            *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 36) = D_00BF8020 + D_00BF7F68;
            *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 37) = D_00DAF546[arg1].f10;
            *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 38) = D_00BF7F6F[arg0];
            D_00BF7F78++;
        }
    }
    switch (D_00DAF546[arg1].f11) {
    case 7:
    case 17:
        local_8 = func_005CCDEB(D_00DAF546[arg1].f11);
        if (local_8 != -1 && D_00BF7F78 != 8) {
            *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 36) = D_00BF8020 + D_00BF7F68;
            *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 37) = D_00DAF546[arg1].f11;
            *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 38) = D_00BF7F6F[arg0];
            D_00BF7F78++;
        }
    }
}

/* @draft 0x005CC218 ff7 func_005CC218 */
void func_005CC218(u8 arg0, u8 arg1, int arg2)
{
    int local_8a;
    int local_4i;

    local_4i = func_005CE235(arg1, arg2);
    for (local_8a = local_4i; local_8a > 0; local_8a--) {
        if (*(u8 *)((char *)D_00DAF546 + arg1 * 20 + local_8a + 15) != 255) {
            if (D_00BF7F78 != 8) {
                *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 36) = D_00BF8020 + D_00BF7F68;
                *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 37) = *(u8 *)((char *)D_00DAF546 + arg1 * 20 + local_8a + 15);
                *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 38) = D_00BF7F6F[arg0];
                D_00BF7F78++;
            }
            break;
        }
    }
}

/* @draft 0x005CC2FE ff7 func_005CC2FE */
void func_005CC2FE(u8 arg0, u8 arg1, int arg2)
{
    int unused_8d;
    int local_4i;

    local_4i = func_005CE235(arg1, arg2);
    if (D_00BF7F78 != 8) {
        *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 36) = D_00BF8020 + D_00BF7F68;
        *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 37) = D_00DAF546[arg1].f10;
        *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 38) = D_00BF7F6F[arg0];
        D_00BF7F78++;
    }
}

/* @draft 0x005CC399 ff7 func_005CC399 */
void func_005CC399(u8 arg0, int arg1)
{
    u8 local_Cb;
    u8 local_8;
    int local_4i;

    local_Cb = arg1 & 0xff;
    local_4i = (u32)(arg1 & ~0xff) >> 8;
    local_8 = D_00DAF546[local_Cb].f0F & 0xf;
    switch (local_8) {
    case 9:
        func_005CC625(arg0, local_Cb, local_4i);
        break;
    case 10:
        func_005CC593(arg0);
        break;
    case 11:
        func_005CC44F(arg0, local_Cb, local_4i);
        break;
    case 12:
        func_005CC50B(arg0);
    }
}

/* @draft 0x005CC44F ff7 func_005CC44F */
void func_005CC44F(u8 arg0, u8 arg1, int arg2)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = func_005CE235(arg1, arg2);
    for (local_Cd = local_4i; local_Cd > 0; local_Cd--) {
        local_8e = *(u8 *)((char *)D_00DAF546 + arg1 * 20 + local_Cd + 15);
        local_10i = ((*(u8 *)((char *)D_00BF7F60 + local_8e * 8 + 271) & 0xe0) >> 5) + arg0;
        if (local_10i > 5) {
            local_10i = 5;
        }
        *(u8 *)((char *)D_00BF7F60 + local_8e * 8 + 271) = *(u8 *)((char *)D_00BF7F60 + local_8e * 8 + 271) & 0x1f | (local_10i & 7) * 32;
    }
}

/* @draft 0x005CC50B ff7 func_005CC50B */
void func_005CC50B(u8 arg0)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        local_8a = ((*(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 719) & 0xe0) >> 5) + arg0;
        if (local_8a > 5) {
            local_8a = 5;
        }
        *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 719) = *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 719) & 0x1f | (local_8a & 7) * 32;
    }
}

/* @draft 0x005CC593 ff7 func_005CC593 */
void func_005CC593(u8 arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    for (local_8 = 0; local_8 < 56; local_8++) {
        local_4i = func_005CCE2F(local_8);
        if (local_4i != -1) {
            local_Cb = ((D_00BF7E00[local_4i].f04 & 0xe0) >> 5) + arg0;
            if (local_Cb > 5) {
                local_Cb = 5;
            }
            D_00BF7E00[local_4i].f04 = D_00BF7E00[local_4i].f04 & 0x1f | (local_Cb & 7) * 32;
        }
    }
}

/* @draft 0x005CC625 ff7 func_005CC625 */
void func_005CC625(u8 arg0, u8 arg1, int arg2)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = func_005CE235(arg1, arg2);
    for (local_Cd = local_4i; local_Cd > 0; local_Cd--) {
        local_8e = func_005CCE2F(*(u8 *)((char *)D_00DAF546 + arg1 * 20 + local_Cd + 15));
        if (local_8e != -1) {
            local_10i = ((D_00BF7E00[local_8e].f04 & 0xe0) >> 5) + arg0;
            if (local_10i > 5) {
                local_10i = 5;
            }
            D_00BF7E00[local_8e].f04 = D_00BF7E00[local_8e].f04 & 0x1f | (local_10i & 7) * 32;
        }
    }
}

/* @draft 0x005CC6E3 ff7 func_005CC6E3 */
void func_005CC6E3(int arg0)
{
    u8 local_Cb;
    u8 local_8;
    int local_4i;

    local_Cb = arg0 & 0xff;
    local_4i = (u32)(arg0 & ~0xff) >> 8;
    local_8 = D_00DAF546[local_Cb].f0F & 0xf;
    switch (local_8) {
    case 6:
        func_005CC867(local_Cb, local_4i);
        break;
    case 8:
        func_005CC92D();
        break;
    case 9:
        func_005CC9F5(local_Cb, local_4i);
        break;
    case 10:
        func_005CC99E();
        break;
    case 11:
        func_005CC7A8(local_Cb, local_4i);
        break;
    case 12:
        func_005CC81F();
    }
}

/* @draft 0x005CC7A8 ff7 func_005CC7A8 */
void func_005CC7A8(u8 arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    for (local_Cb = local_4i; local_Cb > 0; local_Cb--) {
        local_8 = *(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_Cb + 15);
        *(u8 *)((char *)D_00BF7F60 + local_8 * 8 + 271) |= D_00BF7F7C;
    }
}

/* @draft 0x005CC81F ff7 func_005CC81F */
void func_005CC81F(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 719) |= D_00BF7F7C;
    }
}

/* @draft 0x005CC867 ff7 func_005CC867 */
void func_005CC867(u8 arg0, int arg1)
{
    int local_Cb;
    int unused_8g;
    int local_4i;

    local_Cb = D_00DAF546[arg0].f10;
    local_4i = func_005CCDEB(D_00DAF546[arg0].f10);
    if (local_4i != -1) {
        D_00BF7FD0[local_4i].f02 |= D_00BF7F7C;
    }
    switch (D_00DAF546[arg0].f11) {
    case 7:
    case 17:
        local_4i = func_005CCDEB(D_00DAF546[arg0].f11);
        if (local_4i != -1) {
            D_00BF7FD0[local_4i].f02 |= D_00BF7F7C;
        }
    }
}

/* @draft 0x005CC92D ff7 func_005CC92D */
void func_005CC92D(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    for (local_8 = 0; local_8 < 16; local_8++) {
        local_Cb = D_00BF7FD0[local_8].f00;
        local_4i = func_005CCDEB(D_00BF7FD0[local_8].f00);
        if (local_4i != -1) {
            D_00BF7FD0[local_4i].f02 |= D_00BF7F7C;
        }
    }
}

/* @draft 0x005CC99E ff7 func_005CC99E */
void func_005CC99E(void)
{
    int local_8a;
    int local_4i;

    for (local_8a = 0; local_8a < 56; local_8a++) {
        local_4i = func_005CCE2F(local_8a);
        if (local_4i != -1) {
            D_00BF7E00[local_4i].f04 |= D_00BF7F7C;
        }
    }
}

/* @draft 0x005CC9F5 ff7 func_005CC9F5 */
void func_005CC9F5(u8 arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    for (local_Cb = local_4i; local_Cb > 0; local_Cb--) {
        local_8 = func_005CCE2F(*(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_Cb + 15));
        if (local_8 != -1) {
            D_00BF7E00[local_8].f04 |= D_00BF7F7C;
        }
    }
}

/* @draft 0x005CCA71 ff7 func_005CCA71 */
void func_005CCA71(u8 arg0, u8 arg1, int arg2)
{
    u8 local_Cb;
    u8 local_8;
    int local_4i;

    local_Cb = arg2 & 0xff;
    local_4i = (u32)(arg2 & ~0xff) >> 8;
    local_8 = D_00DAF546[local_Cb].f0F & 0xf;
    switch (local_8) {
    case 9:
        func_005CCB27(arg1, local_Cb, local_4i);
        break;
    case 10:
        func_005CCBBB(arg1);
        break;
    case 11:
        func_005CCC15(arg1, local_Cb, local_4i);
        break;
    case 12:
        func_005CCC5F(arg1);
    }
}

/* @draft 0x005CCB27 ff7 func_005CCB27 */
void func_005CCB27(u8 arg0, u8 arg1, int arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = func_005CE235(arg1, arg2);
    for (local_Cb = local_4i; local_Cb > 0; local_Cb--) {
        local_8 = func_005CCE2F(*(u8 *)((char *)D_00DAF546 + arg1 * 20 + local_Cb + 15));
        if (local_8 != -1) {
            D_00BF7E00[local_8].f02++;
            D_00BF7E00[local_8].f03 += arg0;
        }
    }
}

/* @draft 0x005CCBBB ff7 func_005CCBBB */
void func_005CCBBB(u8 arg0)
{
    int local_Cd;
    int unused_8l[2];

    for (local_Cd = 0; local_Cd < 56; local_Cd++) {
        D_00BF7E00[local_Cd].f02++;
        D_00BF7E00[local_Cd].f03 += arg0;
    }
}

/* @draft 0x005CCC15 ff7 func_005CCC15 */
void func_005CCC15(u8 arg0, u8 arg1, int arg2)
{
    int local_4i;

    local_4i = D_00DAF546[arg1].f10 - 56;
    D_00BF8010[local_4i]++;
    D_00BF8040[local_4i] += arg0;
}

/* @draft 0x005CCC5F ff7 func_005CCC5F */
void func_005CCC5F(u8 arg0)
{
    int local_Cd;
    int unused_8l[2];

    for (local_Cd = 0; local_Cd < 16; local_Cd++) {
        D_00BF8010[local_Cd]++;
        D_00BF8040[local_Cd] += arg0;
    }
}

/* @draft 0x005CCCAD ff7 func_005CCCAD */
void func_005CCCAD(u8 arg0, u8 arg1, int arg2)
{
    u8 local_Cb;
    u8 local_8;
    int local_4i;

    local_Cb = arg2 & 0xff;
    local_4i = (u32)(arg2 & ~0xff) >> 8;
    local_8 = D_00DAF546[local_Cb].f0F & 0xf;
    switch (local_8) {
    case 9:
        func_005CCD72(arg1, local_Cb, local_4i);
        break;
    case 10:
        func_005CCD1E(arg1);
    }
}

/* @draft 0x005CCD1E ff7 func_005CCD1E */
void func_005CCD1E(u8 arg0)
{
    int local_8a;
    int local_4i;

    for (local_8a = 0; local_8a < 56; local_8a++) {
        local_4i = func_005CCE2F(local_8a);
        if (local_4i != -1) {
            D_00BF7E00[local_4i].f01 += arg0;
        }
    }
}

/* @draft 0x005CCD72 ff7 func_005CCD72 */
void func_005CCD72(u8 arg0, u8 arg1, int arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = func_005CE235(arg1, arg2);
    for (local_Cb = local_4i; local_Cb > 0; local_Cb--) {
        local_8 = func_005CCE2F(*(u8 *)((char *)D_00DAF546 + arg1 * 20 + local_Cb + 15));
        if (local_8 != -1) {
            D_00BF7E00[local_8].f01 += arg0;
        }
    }
}

/* @draft 0x005CCDEB ff7 func_005CCDEB */
int func_005CCDEB(u8 arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (D_00BF7FD0[local_4i].f00 == arg0) {
            return local_4i;
        }
    }
    return -1;
}

/* @draft 0x005CCE2F ff7 func_005CCE2F */
int func_005CCE2F(u8 arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 56; local_4i++) {
        if (D_00BF7E00[local_4i].f00 == arg0) {
            return local_4i;
        }
    }
    return -1;
}

/* @draft 0x005CCE73 ff7 func_005CCE73 */
void func_005CCE73(int arg0)
{
    int local_14i;
    u8 local_10d;
    int local_Cf;
    int local_8f;
    u8 local_4i;

    local_10d = arg0 & 0xff;
    local_8f = (u32)(arg0 & ~0xff) >> 8;
    local_Cf = D_00DAF546[local_10d].f0F & 0xf;
    if (local_Cf == 4) {
        *(int *)&local_4i = func_005CE235(arg0, local_8f);
        for (local_14i = 0; local_14i < 56; local_14i++) {
            if (*(u8 *)((char *)D_00BF7F60 + local_14i * 8 + 264) != 255) {
                *(u8 *)((char *)D_00BF7F60 + local_14i * 8 + 266) += local_4i;
            }
        }
        for (local_14i = 0; local_14i < 16; local_14i++) {
            if (*(u8 *)((char *)D_00BF7F60 + local_14i * 6 + 76) != 255) {
                switch (*(u8 *)((char *)D_00BF7F60 + local_14i * 6 + 76)) {
                case 5:
                case 6:
                case 9:
                case 10:
                case 11:
                case 17:
                    *(u8 *)((char *)D_00BF7F60 + local_14i * 6 + 80) += local_4i;
                }
            }
        }
        if (D_00BF7F60->f4C != 26) {
            func_005CEF72(24, 0);
        }
    }
}

/* @draft 0x005CCFE8 ff7 func_005CCFE8 */
void func_005CCFE8(int arg0)
{
    S_005CD1E8_m4 *local_14i;
    u8 local_10d;
    u8 local_Cf;
    u8 local_8f;
    int local_4i;

    if (D_00BF7FC4) {
        local_14i = D_00BF7FC0;
        for (local_8f = 0; local_8f < 8; local_8f++) {
            *(s16 *)((char *)local_14i + local_8f * 2 + 10) = 0;
        }
    }
    local_Cf = arg0 & 0xff;
    local_4i = (u32)(arg0 & ~0xff) >> 8;
    if (local_Cf == 255) {
    } else {
        func_005CD1E8(local_Cf);
        local_10d = (D_00DAF546[local_Cf].f0F & 0xf0) >> 4;
        local_8f = D_00DAF546[local_Cf].f0F & 0xf;
        switch (local_8f) {
        case 0:
            func_005CDB74(local_10d, local_Cf, local_4i);
            break;
        case 1:
            func_005CDF69(local_10d, local_Cf, local_4i);
            break;
        case 2:
            func_005CD4D7(local_10d, local_Cf, local_4i);
            break;
        case 3:
            func_005CD619(local_10d, local_Cf, local_4i);
            break;
        case 4:
            func_005CD984(local_Cf, local_4i);
            break;
        case 5:
            func_005CD785(local_10d, local_Cf, local_4i);
            break;
        case 6:
            func_005CEB55(local_Cf, local_4i);
            break;
        case 7:
            func_005CD9AC(local_10d, local_Cf, local_4i);
            break;
        case 8:
            func_005CDA26();
            break;
        case 9:
            func_005CEA35(local_Cf, local_4i);
            break;
        case 10:
            func_005CDA88();
            break;
        case 11:
            func_005CE906(local_Cf, local_4i);
            break;
        case 12:
            func_005CDAE6();
        }
    }
}

/* @draft 0x005CD1E8 ff7 func_005CD1E8 */
void func_005CD1E8(u8 arg0)
{
    S_005CD1E8_m4 *local_4i;

    if (!D_00BF7FC4) {
        if (D_00DAF546[arg0].f0A != 255) {
            D_00BF8030[0] += D_008F4EC8[D_00DAF546[arg0].f0A].f00;
            D_00BF8032 += D_008F4EC8[D_00DAF546[arg0].f0A].f02;
            D_00BF8034 += D_008F4EC8[D_00DAF546[arg0].f0A].f04;
            D_00BF8036 += D_008F4EC8[D_00DAF546[arg0].f0A].f06;
            D_00BF8038 += D_008F4EC8[D_00DAF546[arg0].f0A].f08;
            D_00BF803A += D_008F4EC8[D_00DAF546[arg0].f0A].f0A;
            D_00BF7F58 += D_008F4EC8[D_00DAF546[arg0].f0A].f0C;
            D_00BF7F5A += D_008F4EC8[D_00DAF546[arg0].f0A].f0E;
        }
    } else if (D_00DAF546[arg0].f0A != 255) {
        local_4i = D_00BF7FC0;
        local_4i->f0A = D_008F4EC8[D_00DAF546[arg0].f0A].f00;
        local_4i->f0A = local_4i->f0A;
        local_4i->f0C = D_008F4EC8[D_00DAF546[arg0].f0A].f02;
        local_4i->f0E = D_008F4EC8[D_00DAF546[arg0].f0A].f04;
        local_4i->f10 = D_008F4EC8[D_00DAF546[arg0].f0A].f06;
        local_4i->f12 = D_008F4EC8[D_00DAF546[arg0].f0A].f08;
        local_4i->f14 = D_008F4EC8[D_00DAF546[arg0].f0A].f0A;
        local_4i->f16 = D_008F4EC8[D_00DAF546[arg0].f0A].f0C;
        local_4i->f18 = D_008F4EC8[D_00DAF546[arg0].f0A].f0E;
    }
}

/* @draft 0x005CD4D7 ff7 func_005CD4D7 */
void func_005CD4D7(u8 arg0, u8 arg1, int arg2)
{
    int local_4i;

    local_4i = func_005CE235(arg1, arg2);
    switch (arg0) {
    case 1:
        func_005CD512(local_4i, arg1);
    }
}

/* @draft 0x005CD512 ff7 func_005CD512 */
void func_005CD512(u8 arg0, u8 arg1)
{
    S_005CD512_m8 *local_8a;
    int local_4i;

    if (!D_00BF7FC4) {
        for (local_4i = arg0 - 1; local_4i > 0; local_4i--) {
            if (*(u8 *)((char *)D_00DAF546 + arg1 * 20 + local_4i + 16) != 255) {
                break;
            }
        }
        D_00BF7FD0[0].f00 = *(u8 *)((char *)D_00DAF546 + arg1 * 20 + local_4i + 16);
    } else {
        local_8a = (S_005CD512_m8 *)D_00BF7FC0;
        for (local_4i = 0; local_4i < 5; local_4i++) {
            *(u8 *)((char *)local_8a + local_4i * 2 + 26) = *(u8 *)((char *)D_00DAF546 + arg1 * 20 + local_4i + 16);
            *(u8 *)((char *)local_8a + local_4i * 2 + 27) = 0;
        }
        if (local_8a->f01 == arg0) {
            *(u8 *)((char *)local_8a + arg0 * 2 + 23) = 1;
        } else {
            *(u8 *)((char *)local_8a + arg0 * 2 + 25) = 1;
        }
        D_00BF7F64 = 19;
    }
}

/* @draft 0x005CD619 ff7 func_005CD619 */
void func_005CD619(u8 arg0, u8 arg1, int arg2)
{
    S_005CD1E8_m4 *local_Cb;
    int local_8;
    u8 local_4i;

    *(int *)&local_4i = func_005CE235(arg1, arg2);
    if (!D_00BF7FC4) {
        switch (D_00DAF546[arg1].f10) {
        case 21:
            D_00BF8028 = 2;
            local_8 = func_005CCDEB(2);
            if (local_8 == -1) {
                D_00BF7FD0[func_005CEC59(2)].f01 = local_4i;
            } else {
                D_00BF7FD0[local_8].f00 = 2;
                D_00BF7FD0[local_8].f01 = local_4i;
            }
            break;
        case 22:
            D_00BF803C = 2;
            local_8 = func_005CCDEB(3);
            if (local_8 == -1) {
                D_00BF7FD0[func_005CEC59(3)].f01 = local_4i;
            } else {
                D_00BF7FD0[local_8].f00 = 3;
                D_00BF7FD0[local_8].f01 = local_4i;
            }
            break;
        case 23:
            local_8 = func_005CCDEB(4);
            D_00BF7FD0[local_8].f00 = D_00DAF546[arg1].f10;
            D_00BF7FD0[local_8].f01 = local_4i;
        }
    } else {
        D_00BF7F64 = 14;
        local_Cb = D_00BF7FC0;
        local_Cb->f1A = D_00DAF546[arg1].f10;
        local_Cb->f1B = local_4i;
    }
}

/* @draft 0x005CD785 ff7 func_005CD785 */
void func_005CD785(u8 arg0, u8 arg1, int arg2)
{
    switch (arg0) {
    case 2:
        func_005CD856(arg1, arg2);
        break;
    case 3:
        func_005CD7C3(arg1, arg2);
    }
}

/* @draft 0x005CD7C3 ff7 func_005CD7C3 */
void func_005CD7C3(u8 arg0, int arg1)
{
    S_005CD1E8_m4 *local_8a;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    if (D_00BF7FC4) {
        local_8a = D_00BF7FC0;
        local_8a->f1A = D_00DAF546[arg0].f10;
        local_8a->f1B = local_4i;
        switch (D_00DAF546[arg0].f10) {
        case 81:
            D_00BF7F64 = 15;
            break;
        case 99:
            D_00BF7F64 = 15;
            break;
        case 87:
            D_00BF7F64 = 16;
        }
    }
}

/* @draft 0x005CD856 ff7 func_005CD856 */
void func_005CD856(u8 arg0, int arg1)
{
    S_005CD1E8_m4 *local_8a;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    if (!D_00BF7FC4) {
    } else {
        local_8a = D_00BF7FC0;
        local_8a->f1A = D_00DAF546[arg0].f10;
        local_8a->f1B = local_4i * 10;
        switch (D_00DAF546[arg0].f10) {
        case 100:
            D_00BF7F64 = 16;
            break;
        case 88:
            D_00BF7F64 = 16;
            break;
        case 89:
            D_00BF7F64 = 16;
            break;
        case 90:
            D_00BF7F64 = 16;
            break;
        case 86:
            D_00BF7F64 = 16;
            break;
        case 92:
            D_00BF7F64 = 16;
            break;
        case 93:
            D_00BF7F64 = 16;
            break;
        case 94:
            D_00BF7F64 = 16;
            break;
        case 95:
            D_00BF7F64 = 16;
            break;
        case 84:
            D_00BF7F64 = 15;
            break;
        case 85:
            D_00BF7F64 = 15;
        }
    }
}

/* @draft 0x005CD984 ff7 func_005CD984 */
void func_005CD984(u8 arg0, int arg1)
{
    func_005CE235(arg0, arg1);
    if (D_00BF7FC4) {
        D_00BF7F64 = 11;
    }
}

/* @draft 0x005CD9AC ff7 func_005CD9AC */
void func_005CD9AC(u8 arg0, u8 arg1, int arg2)
{
    int local_8a;
    int local_4i;

    if (!D_00BF7FC4) {
        local_8a = arg2 & 0xffffff;
        for (local_4i = 0; local_4i < 24; local_4i++) {
            if (local_8a & 1) {
                func_005CF187(local_4i, local_4i + 72, local_4i + 72);
            }
            local_8a >>= 1;
        }
        func_005CEC59(13);
    } else {
        D_00BF7F64 = 8;
    }
}

/* @draft 0x005CDA26 ff7 func_005CDA26 */
void func_005CDA26(void)
{
    int unused_4m;

    if (!D_00BF7FC4) {
        func_005CEC59(5);
        func_005CEC59(6);
        func_005CEC59(7);
        func_005CEC59(9);
        func_005CEC59(10);
        func_005CEC59(11);
        func_005CEC59(12);
    } else {
        D_00BF7F64 = 5;
    }
}

/* @draft 0x005CDA88 ff7 func_005CDA88 */
void func_005CDA88(void)
{
    int local_4i;

    if (!D_00BF7FC4) {
        for (local_4i = 0; local_4i < 56; local_4i++) {
            func_005CF12A(local_4i);
        }
        func_005CEC59(2);
        if (!D_00BF8028) {
            D_00BF8028 = 1;
        }
    } else {
        D_00BF7F64 = 6;
    }
}

/* @draft 0x005CDAE6 ff7 func_005CDAE6 */
void func_005CDAE6(void)
{
    int local_4i;

    if (!D_00BF7FC4) {
        for (local_4i = 0; local_4i < 16; local_4i++) {
            D_00BF8050[local_4i] = 255;
        }
        for (local_4i = 56; local_4i < 72; local_4i++) {
            func_005CF187(local_4i - 56, local_4i, local_4i);
        }
        func_005CEC59(3);
        if (!D_00BF803C) {
            D_00BF803C = 1;
        }
    } else {
        D_00BF7F64 = 7;
    }
}

/* @draft 0x005CDB74 ff7 func_005CDB74 */
void func_005CDB74(u8 arg0, u8 arg1, int arg2)
{
    int local_4i;

    local_4i = func_005CE235(arg1, arg2);
    switch (arg0) {
    case 0:
        func_005CDC56(arg1, arg2);
        break;
    case 2:
        func_005CDD13(arg1, arg2);
        break;
    case 4:
        func_005CDE7C(arg1, arg2);
        break;
    case 3:
        func_005CDC07(local_4i, arg1);
    }
}

/* @draft 0x005CDC07 ff7 func_005CDC07 */
void func_005CDC07(u8 arg0, u8 arg1)
{
    switch (arg1) {
    case 11:
        func_005CDC29(arg0);
    }
}

/* @draft 0x005CDC29 ff7 func_005CDC29 */
void func_005CDC29(u8 arg0)
{
    if (!D_00BF7FC4) {
        D_00BF7F60->f23 |= 4;
    } else {
        D_00BF7F64 = 18;
    }
}

/* @draft 0x005CDC56 ff7 func_005CDC56 */
void func_005CDC56(u8 arg0, int arg1)
{
    func_005CE235(arg0, arg1);
    if (!D_00BF7FC4) {
        if (D_00DAF546[arg0].f10 == 98) {
            D_00BF7F60->f23 |= 8;
        }
        if (D_00DAF546[arg0].f10 == 12) {
            D_00BF7F60->f23 = D_00BF7F60->f23 | 1;
        }
    } else {
        if (D_00DAF546[arg0].f10 == 98) {
            D_00BF7F64 = 17;
        }
        if (D_00DAF546[arg0].f10 == 12) {
            D_00BF7F64 = 17;
        }
    }
}

/* @draft 0x005CDD13 ff7 func_005CDD13 */
void func_005CDD13(u8 arg0, int arg1)
{
    S_005CD1E8_m4 *local_8a;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    if (arg0 == 13) {
        func_005CDDF6(local_4i, arg0);
    } else if (!D_00BF7FC4) {
        D_00BF7F48[D_00DAF546[arg0].f10] += *(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_4i + 16);
    } else {
        local_8a = D_00BF7FC0;
        local_8a->f1A = D_00DAF546[arg0].f10;
        local_8a->f1B = *(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_4i + 16);
        D_00BF7F64 = 4;
    }
}

/* @draft 0x005CDDF6 ff7 func_005CDDF6 */
void func_005CDDF6(u8 arg0, u8 arg1)
{
    if (!D_00BF7FC4) {
        if (D_00BF7F78 != 8) {
            *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 36) = 9;
            *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 37) = 9;
            *(u8 *)((char *)D_00BF7F60 + D_00BF7F78 * 3 + 38) = *(u8 *)((char *)D_00DAF546 + arg1 * 20 + arg0 + 16);
            D_00BF7F78++;
        }
    } else {
        D_00BF7F64 = 18;
    }
}

/* @draft 0x005CDE7C ff7 func_005CDE7C */
void func_005CDE7C(u8 arg0, int arg1)
{
    S_005CD1E8_m4 *local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    for (local_Cd = local_4i; local_Cd > 0; local_Cd--) {
        if (*(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_Cd + 16) != 255) {
            local_8e = *(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_Cd + 16);
            break;
        }
    }
    if (!D_00BF7FC4) {
        D_00BF7F48[D_00DAF546[arg0].f10] += local_8e;
    } else {
        local_10i = D_00BF7FC0;
        local_10i->f1A = D_00DAF546[arg0].f10;
        local_10i->f1B = local_8e;
        D_00BF7F64 = 13;
    }
}

/* @draft 0x005CDF69 ff7 func_005CDF69 */
void func_005CDF69(u8 arg0, u8 arg1, int arg2)
{
    switch (arg0) {
    case 4:
        func_005CE0C3(arg1, arg2);
        break;
    case 2:
        func_005CDFA7(arg1, arg2);
    }
}

/* @draft 0x005CDFA7 ff7 func_005CDFA7 */
void func_005CDFA7(u8 arg0, int arg1)
{
    S_005CD1E8_m4 *local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    for (local_Cd = local_4i; local_Cd > 0; local_Cd--) {
        if (*(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_Cd + 16) != 255) {
            local_8e = *(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_Cd + 16);
            break;
        }
    }
    if (!D_00BF7FC4) {
        D_00BF8008[D_00DAF546[arg0].f10] += local_8e;
        if (arg0 == 10) {
            if (D_00BF800E > 85) {
                D_00BF800E = 85;
            }
            if (local_4i == 5) {
                D_00BF8000 = 1;
            }
        }
    } else {
        local_10i = D_00BF7FC0;
        local_10i->f1A = D_00DAF546[arg0].f10;
        local_10i->f1B = local_4i;
        D_00BF7F64 = 10;
    }
}

/* @draft 0x005CE0C3 ff7 func_005CE0C3 */
void func_005CE0C3(u8 arg0, int arg1)
{
    S_005CD1E8_m4 *local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    if (arg0 == 7) {
        for (local_10d = local_4i; local_10d > 0; local_10d--) {
            if (*(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_10d + 16) != 255) {
                local_Cf = *(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_10d + 16);
                break;
            }
        }
    } else {
        for (local_10d = local_4i; local_10d > 0; local_10d--) {
            if (*(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_10d + 16) != 255) {
                local_8f = *(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_10d + 16);
                break;
            }
        }
    }
    if (!D_00BF7FC4) {
        if (arg0 == 7) {
            D_00BF7F18 += local_Cf;
        } else {
            D_00BF8008[D_00DAF546[arg0].f10] += local_8f;
        }
    } else {
        local_14i = D_00BF7FC0;
        local_14i->f1A = D_00DAF546[arg0].f10;
        local_14i->f1B = local_8f;
        D_00BF7F64 = 9;
    }
}

/* @draft 0x005CE235 ff7 func_005CE235 */
int func_005CE235(u8 arg0, int arg1)
{
    S_005CD1E8_m4 *local_Cb;
    int local_8;
    int local_4i;

    local_4i = 1;
    for (local_8 = 3; local_8 >= 0; local_8--) {
        if (*(u16 *)((char *)D_00DAF546 + arg0 * 20 + local_8 * 2 + 2) == 0xffff) {
            continue;
        }
        if (arg1 >= *(u16 *)((char *)D_00DAF546 + arg0 * 20 + local_8 * 2 + 2) * 100) {
            local_4i = local_8 + 2;
            break;
        }
    }
    D_00BF7F20 = 1;
    for (local_8 = 0; local_8 < 4; local_8++) {
        if (*(u16 *)((char *)D_00DAF546 + arg0 * 20 + local_8 * 2 + 2) != 0xffff) {
            D_00BF7F20++;
        }
    }
    if (D_00BF7FC4) {
        if (*(u16 *)((char *)D_00DAF546 + arg0 * 20 + local_4i * 2) == 0xffff || local_4i == D_00BF7F20) {
            D_00BF7F1C = 0;
        } else {
            D_00BF7F1C = *(u16 *)((char *)D_00DAF546 + arg0 * 20 + local_4i * 2) * 100 - arg1;
        }
        local_Cb = D_00BF7FC0;
        local_Cb->f00 = local_4i;
        local_Cb->f01 = D_00BF7F20;
        local_Cb->f04 = D_00BF7F1C;
    }
    return local_4i;
}

/* @draft 0x005CE395 ff7 func_005CE395 */
void func_005CE395(void)
{
    int unused_4m;

    if (D_00BF8008[0] > 32) {
        D_00BF8008[0] = 32;
    }
    if (D_00BF800C > 32) {
        D_00BF800C = 32;
    }
    if (D_00BF800A > 255) {
        D_00BF800A = 255;
    }
    if (D_00BF7F18 > 255) {
        D_00BF7F18 = 255;
    }
    D_00BF7F60->f43C += D_00BF8008[0];
    D_00BF7F60->f43D += D_00BF800A;
    D_00BF7F60->f437 += D_00BF7F18;
    D_00BF7F60->f43E += D_00BF800C;
    D_00BF7F60->f43F += D_00BF800E;
}

/* @draft 0x005CE487 ff7 func_005CE487 */
void func_005CE487(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 11; local_4i++) {
        if (D_00BF7F48[local_4i] > 100) {
            D_00BF7F48[local_4i] = 100;
        }
    }
    if (D_00BF7F5C > 32) {
        D_00BF7F5C = 32;
    }
    for (local_4i = 0; local_4i < 6; local_4i++) {
        if (!(D_00BF8030[local_4i] & 0x8000)) {
            D_00BF8030[local_4i] &= 0xff;
        }
    }
    D_00BF7F2C = D_00BF7F2C + D_00BF7F2C * D_00BF7F48[0] / 100 + D_00BF8030[0];
    D_00BF7F2E = D_00BF7F2E + D_00BF7F2E * D_00BF7F4A / 100 + D_00BF8032;
    D_00BF7F30 = D_00BF7F30 + D_00BF7F30 * D_00BF7F4C / 100 + D_00BF8034;
    D_00BF7F32 = D_00BF7F32 + D_00BF7F32 * D_00BF7F4E / 100 + D_00BF8036;
    D_00BF7F34 = D_00BF7F34 + D_00BF7F34 * D_00BF7F50 / 100 + D_00BF8038;
    D_00BF7F36 = D_00BF7F36 + D_00BF7F36 * D_00BF7F52 / 100 + D_00BF803A;
    D_00BF7F40 = D_00BF7F40 + D_00BF7F40 * D_00BF7F58 / 100;
    D_00BF7F38 = D_00BF7F38 + D_00BF7F38 * D_00BF7F54 / 100;
    D_00BF7F3A = D_00BF7F3A + D_00BF7F3A * D_00BF7F56 / 100;
    D_00BF7F42 = D_00BF7F42 + D_00BF7F42 * D_00BF7F5A / 100;
    if (D_00BF7F2C > 255) {
        D_00BF7F2C = 255;
    }
    if (D_00BF7F2E > 255) {
        D_00BF7F2E = 255;
    }
    if (D_00BF7F30 > 255) {
        D_00BF7F30 = 255;
    }
    if (D_00BF7F32 > 255) {
        D_00BF7F32 = 255;
    }
    if (D_00BF7F34 > 255) {
        D_00BF7F34 = 255;
    }
    if (D_00BF7F36 > 255) {
        D_00BF7F36 = 255;
    }
    if (D_00BF7F40 > 0x270f) {
        D_00BF7F40 = 0x270f;
    }
    if (D_00BF7F42 > 999) {
        D_00BF7F42 = 999;
    }
    if (D_00BF7F2C < 0) {
        D_00BF7F2C = 0;
    }
    if (D_00BF7F2E < 0) {
        D_00BF7F2E = 0;
    }
    if (D_00BF7F30 < 0) {
        D_00BF7F30 = 0;
    }
    if (D_00BF7F32 < 0) {
        D_00BF7F32 = 0;
    }
    if (D_00BF7F34 < 0) {
        D_00BF7F34 = 0;
    }
    if (D_00BF7F36 < 0) {
        D_00BF7F36 = 0;
    }
    if (D_00BF7F40 < 0) {
        D_00BF7F40 = 0;
    }
    if (D_00BF7F42 < 0) {
        D_00BF7F42 = 0;
    }
    D_00BF7F60->f0C = D_00BF7F3C;
    D_00BF7F60->f0E = D_00BF7F3E;
    D_00BF7F60->f02 = D_00BF7F2C;
    D_00BF7F60->f03 = D_00BF7F2E;
    D_00BF7F60->f04 = D_00BF7F30;
    D_00BF7F60->f05 = D_00BF7F32;
    D_00BF7F60->f06 = D_00BF7F34;
    D_00BF7F60->f07 = D_00BF7F36;
    D_00BF7F60->f12 = D_00BF7F40;
    D_00BF7F60->f16 = D_00BF7F42;
    D_00BF7F60->f00 = D_00BF7F5C;
    D_00BF7F60->f01 = D_00BF7F5E;
}

/* @draft 0x005CE906 ff7 func_005CE906 */
void func_005CE906(u8 arg0, int arg1)
{
    int local_10i;
    S_005CD1E8_m4 *local_Cd;
    int unused_8h;
    u8 local_4i;

    *(int *)&local_4i = func_005CE235(arg0, arg1);
    local_10i = D_00DAF546[arg0].f10;
    if (!D_00BF7FC4) {
        if (D_00BF8018[local_10i] != 255) {
            D_00BF8018[local_10i] += local_4i;
        }
        func_005CF187(local_10i - 56, local_10i, local_10i);
        func_005CEC59(3);
        if (!D_00BF803C) {
            D_00BF803C = 1;
        }
    } else {
        local_Cd = D_00BF7FC0;
        local_Cd->f1A = local_10i - 56;
        local_Cd->f1B = local_4i;
        D_00BF7F64 = 2;
    }
}

/* @draft 0x005CE9C8 ff7 func_005CE9C8 */
void func_005CE9C8(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 714) = D_00BF8050[local_4i];
        *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 715) = D_00BF8010[local_4i];
        *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 716) = D_00BF8040[local_4i];
    }
}

/* @draft 0x005CEA35 ff7 func_005CEA35 */
void func_005CEA35(u8 arg0, int arg1)
{
    S_005CD1E8_m4 *local_Cb;
    int local_8;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    if (!D_00BF7FC4) {
        for (local_8 = local_4i - 1; local_8 >= 0; local_8--) {
            if (*(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_8 + 16) != 255) {
                func_005CF12A(*(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_8 + 16));
            }
        }
        func_005CEC59(2);
        if (!D_00BF8028) {
            D_00BF8028 = 1;
        }
    } else {
        local_Cb = D_00BF7FC0;
        for (local_8 = 0; local_8 < 5; local_8++) {
            *(u8 *)((char *)local_Cb + local_8 * 2 + 26) = *(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_8 + 16);
            *(u8 *)((char *)local_Cb + local_8 * 2 + 27) = 0;
        }
        for (local_8 = 0; local_8 < local_4i; local_8++) {
            *(u8 *)((char *)local_Cb + local_8 * 2 + 27) = 1;
        }
        D_00BF7F64 = 1;
    }
}

/* @draft 0x005CEB55 ff7 func_005CEB55 */
void func_005CEB55(u8 arg0, int arg1)
{
    S_005CEB55_mC *local_Cb;
    int local_8;
    int local_4i;

    local_4i = func_005CE235(arg0, arg1);
    if (!D_00BF7FC4) {
        for (local_8 = local_4i - 1; local_8 >= 0; local_8--) {
            if (*(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_8 + 16) != 255) {
                break;
            }
        }
        func_005CEC59(*(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_8 + 16));
    } else {
        local_Cb = (S_005CEB55_mC *)D_00BF7FC0;
        for (local_8 = 0; local_8 < 5; local_8++) {
            *(u8 *)((char *)local_Cb + local_8 * 2 + 26) = *(u8 *)((char *)D_00DAF546 + arg0 * 20 + local_8 + 16);
            *(u8 *)((char *)local_Cb + local_8 * 2 + 27) = 0;
        }
        if (local_Cb->f01 == local_4i) {
            *(u8 *)((char *)local_Cb + local_4i * 2 + 23) = 1;
        } else {
            *(u8 *)((char *)local_Cb + local_4i * 2 + 25) = 1;
        }
        D_00BF7F64 = 3;
    }
}

/* @draft 0x005CEC59 ff7 func_005CEC59 */
int func_005CEC59(u8 arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (D_00BF7FD0[local_4i].f00 == arg0) {
            return local_4i;
        }
    }
    D_00BF7FD0[D_00BF8024].f00 = arg0;
    D_00BF8024++;
    return D_00BF8024 - 1;
}

/* @draft 0x005CECC3 ff7 func_005CECC3 */
void func_005CECC3(void)
{
    int local_8a;
    int local_4i;

    D_00BF802C = 0;
    D_00BF7F78 = 0;
    func_005CEDD9();
    for (local_8a = 0; local_8a < 16; local_8a++) {
        if (D_00BF7FD0[local_8a].f00 != 255) {
            if (D_00BF7FD0[local_8a].f00 == 2 && D_00BF8028 == 2) {
                D_00BF7FD0[local_8a].f00 = 21;
            }
            if (D_00BF7FD0[local_8a].f00 == 3 && D_00BF803C == 2) {
                D_00BF7FD0[local_8a].f00 = 22;
            }
            local_4i = func_005CEE60(D_00BF7FD0[local_8a].f00);
            func_005CEF72(D_00BF7FD0[local_8a].f00, local_4i);
            D_00BF802C++;
        }
    }
    D_00BF7F60->f21 = (D_00BF802C - 1) / 4 + 1;
}

/* @draft 0x005CEDD9 ff7 func_005CEDD9 */
void func_005CEDD9(void)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    for (local_8a = 0; local_8a < 16; local_8a++) {
        if (D_00BF7FD0[local_8a].f00 == 17) {
            local_4i = 1;
            break;
        }
    }
    for (local_8a = 0; local_8a < 16; local_8a++) {
        if (local_4i == 1 && D_00BF7FD0[local_8a].f00 == 5) {
            D_00BF7FD0[local_8a].f00 = 255;
        }
    }
}

/* @draft 0x005CEE60 ff7 func_005CEE60 */
int func_005CEE60(int arg0)
{
    int local_4i;

    if (arg0 == 24) {
        return 0;
    }
    if (arg0 == 25) {
        return 0;
    }
    if (arg0 == 26) {
        return 0;
    }
    if (arg0 == 27) {
        return 0;
    }
    if (arg0 == 1) {
        return 0;
    }
    if (arg0 == 4) {
        return 3;
    }
    if (arg0 == 23) {
        return 3;
    }
    if (arg0 == 2) {
        return 1;
    }
    if (arg0 == 21) {
        return 1;
    }
    if (arg0 == 3) {
        return 2;
    }
    if (arg0 == 22) {
        return 2;
    }
    if (!D_00BF8028) {
        D_00BF8028 = 1;
        return 1;
    }
    if (!D_00BF803C) {
        D_00BF803C = 1;
        return 2;
    }
    for (local_4i = 4; local_4i < 16; local_4i++) {
        if (*(u8 *)((char *)D_00BF7F60 + local_4i * 6 + 76) == 255) {
            return local_4i;
        }
    }
    return local_4i;
}

/* @draft 0x005CEF72 ff7 func_005CEF72 */
void func_005CEF72(u8 arg0, u8 arg1)
{
    int local_4i;

    *(u8 *)((char *)D_00BF7F60 + arg1 * 6 + 76) = arg0;
    *(u8 *)((char *)D_00BF7F60 + arg1 * 6 + 79) = 0;
    *(u8 *)((char *)D_00BF7F60 + arg1 * 6 + 77) = D_00DAAB78[arg0].f00;
    *(u8 *)((char *)D_00BF7F60 + arg1 * 6 + 78) = D_00DAAB78[arg0].f01;
    for (local_4i = 0; local_4i < 16; local_4i++) {
        if (arg0 == D_00BF7FD0[local_4i].f00) {
            *(u8 *)((char *)D_00BF7F60 + arg1 * 6 + 80) = D_00BF7FD0[local_4i].f01;
            *(u8 *)((char *)D_00BF7F60 + arg1 * 6 + 81) = D_00BF7FD0[local_4i].f02;
            break;
        }
    }
}

/* @draft 0x005CF06C ff7 func_005CF06C */
void func_005CF06C(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 56; local_4i++) {
        func_005CF187(D_00BF7E00[local_4i].f00, local_4i, D_00BF7E00[local_4i].f00);
        *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 266) = D_00BF7E00[local_4i].f01;
        *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 267) = D_00BF7E00[local_4i].f02;
        *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 268) = D_00BF7E00[local_4i].f03;
        *(u8 *)((char *)D_00BF7F60 + local_4i * 8 + 271) = D_00BF7E00[local_4i].f04;
    }
}

/* @draft 0x005CF12A ff7 func_005CF12A */
void func_005CF12A(u8 arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 56; local_4i++) {
        if (D_00BF7E00[local_4i].f00 == arg0) {
            return;
        }
    }
    D_00BF7E00[D_00BF7FC8].f00 = arg0;
    D_00BF7FC8++;
}

/* @draft 0x005CF187 ff7 func_005CF187 */
void func_005CF187(u8 arg0, u8 arg1, u8 arg2)
{
    *(u8 *)((char *)D_00BF7F60 + arg1 * 8 + 264) = arg0;
    *(u8 *)((char *)D_00BF7F60 + arg1 * 8 + 265) = D_00DAAC7C[arg2].f00;
    *(u8 *)((char *)D_00BF7F60 + arg1 * 8 + 269) = D_00DAAC7C[arg2].f08;
}

/* @draft 0x005CF1F2 ff7 func_005CF1F2 */
void func_005CF1F2(s8 arg0, P_00BF7F60 *arg1)
{
    int local_4i;

    D_00BF8024 = 0;
    D_00BF7FC8 = 0;
    D_00BF803C = 0;
    D_00BF8028 = D_00BF803C;
    for (local_4i = 0; local_4i < 56; local_4i++) {
        D_00BF7E00[local_4i].f00 = 255;
        D_00BF7E00[local_4i].f03 = 0;
        D_00BF7E00[local_4i].f02 = 0;
        D_00BF7E00[local_4i].f01 = 0;
        D_00BF7E00[local_4i].f04 = 0;
    }
    for (local_4i = 0; local_4i < 96; local_4i++) {
        *(u8 *)((char *)arg1 + local_4i * 8 + 264) = 255;
        *(u8 *)((char *)arg1 + local_4i * 8 + 268) = 0;
        *(u8 *)((char *)arg1 + local_4i * 8 + 267) = 0;
        *(u8 *)((char *)arg1 + local_4i * 8 + 266) = 0;
        *(u8 *)((char *)arg1 + local_4i * 8 + 271) = 0;
    }
    for (local_4i = 0; local_4i < 16; local_4i++) {
        D_00BF8040[local_4i] = 0;
        D_00BF8010[local_4i] = 0;
        D_00BF8050[local_4i] = 0;
    }
    for (local_4i = 0; local_4i < 12; local_4i++) {
        D_00BF7F48[local_4i] = 0;
    }
    for (local_4i = 0; local_4i < 6; local_4i++) {
        D_00BF8030[local_4i] = 0;
    }
    for (local_4i = 0; local_4i < 16; local_4i++) {
        D_00BF7FD0[local_4i].f00 = 255;
        D_00BF7FD0[local_4i].f01 = 0;
        D_00BF7FD0[local_4i].f02 = 0;
    }
    for (local_4i = 0; local_4i < 16; local_4i++) {
        *(u8 *)((char *)arg1 + local_4i * 6 + 76) = 255;
        *(u8 *)((char *)arg1 + local_4i * 6 + 79) = 1;
        *(u8 *)((char *)arg1 + local_4i * 6 + 81) = 0;
    }
    for (local_4i = 0; local_4i < 8; local_4i++) {
        *(u8 *)((char *)D_00BF7F60 + local_4i * 3 + 38) = 0;
        *(u8 *)((char *)D_00BF7F60 + local_4i * 3 + 37) = 0;
        *(u8 *)((char *)D_00BF7F60 + local_4i * 3 + 36) = 0;
    }
    D_00BF7F2C = D_00BF7F60->f02;
    D_00BF7F2E = D_00BF7F60->f03;
    D_00BF7F30 = D_00BF7F60->f04;
    D_00BF7F32 = D_00BF7F60->f05;
    D_00BF7F34 = D_00BF7F60->f06;
    D_00BF7F36 = D_00BF7F60->f07;
    D_00BF7F40 = D_00BF7F60->f12;
    D_00BF7F42 = D_00BF7F60->f16;
    D_00BF7F28 = D_00BF7F60->f00;
    D_00BF7F2A = D_00BF7F60->f01;
    D_00BF7F60->f23 = 0;
    D_00BF7F38 = func_006BB314(arg0, 0);
    D_00BF7F3A = func_006BB314(arg0, 1);
    D_00BF7F3C = func_006BB314(arg0, 2);
    D_00BF7F3E = func_006BB314(arg0, 3);
    func_005CEC59(1);
    func_005CEC59(4);
    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00BF8008[local_4i] = 0;
    }
    D_00BF7F18 = 0;
    D_00BF7F60->f43C = 0;
    D_00BF7F60->f43D = 0;
    D_00BF7F60->f437 = 0;
    D_00BF7F60->f43E = 0;
    D_00BF7F60->f43F = 0;
    D_00BF8000 = 0;
}
