/* @flags /Od /Ob1 */
#include "game.h"

/* @draft 0x005EAAE0 ff7 func_005EAAE0 */
void func_005EAAE0(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00C312EC[local_4i].f04 = 0xffff;
        D_00C312EC[local_4i].f06 = 0;
    }
    D_00C3111C = 0;
    for (local_4i = 0; local_4i < 100; local_4i++) {
        D_00C31130[local_4i] = local_4i + 1;
    }
    D_00C31200 = 128;
    D_00C31120 = 0;
    D_00C31124 = 0;
    D_00C31208 = 160;
    D_00C3120C = 120;
    D_00C30FCC = 0;
    D_00C38D88 = 0;
    D_00C31204 = 0;
}

/* @draft 0x005EABA0 ff7 func_005EABA0 */
void func_005EABA0(u8 arg0, int arg1)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int *local_Ci;
    int *local_8h;
    int local_4i;

    if (!arg1) {
        local_10a = Entry_00C30DF4(13);
        if (local_10a >= D_00C30DEC) {
            local_Ci = 0;
        } else {
            local_Ci = (int *)(D_00C30DE8 + local_10a);
        }
        local_14c = Entry_00C30DF4(12);
        if (local_14c >= D_00C30DEC) {
            local_8h = 0;
        } else {
            local_8h = (int *)(D_00C30DE8 + local_14c);
        }
        D_00C38D90 = local_Ci[arg0];
        local_4i = local_8h[arg0];
        local_18e = Entry_00C30DF4(11);
        if (local_18e >= D_00C30DEC) {
            local_1Cg = 0;
        } else {
            local_1Cg = D_00C30DE8 + local_18e;
        }
        D_00C31210 = (S_005EAD56_C *)(local_1Cg + local_4i);
    }
    if (arg1 == 1) {
        local_20f = Entry_00C30DF4(6);
        if (local_20f >= D_00C30DEC) {
            local_Ci = 0;
        } else {
            local_Ci = (int *)(D_00C30DE8 + local_20f);
        }
        local_24i = Entry_00C30DF4(5);
        if (local_24i >= D_00C30DEC) {
            local_8h = 0;
        } else {
            local_8h = (int *)(D_00C30DE8 + local_24i);
        }
        D_00C38D90 = local_Ci[arg0];
        local_4i = local_8h[arg0];
        local_28k = Entry_00C30DF4(4);
        D_00C31210 = (S_005EAD56_C *)((local_28k >= D_00C30DEC ? 0 : D_00C30DE8 + local_28k) + local_4i);
    }
}

/* @draft 0x005EAD56 ff7 func_005EAD56 */
void func_005EAD56(int arg0, S_005EAD56_C *arg1, S_005EB53F_m68 *arg2, s8 arg3)
{
    s16 local_28k[2];
    s16 local_24i;
    int local_20f;
    s16 local_1Cg[2];
    s16 local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int unused_8k;
    int local_4i;

    local_4i = (u32)(arg0 & ~0xffff) >> 16;
    local_20f = arg0 & 0xffff;
    local_1Cg[0] = *(s16 *)((char *)arg1 + local_4i * 8);
    local_1Cg[1] = *(s16 *)((char *)arg1 + local_4i * 8 + 2);
    local_18e = *(s16 *)((char *)arg1 + local_4i * 8 + 4);
    local_28k[0] = *(s16 *)((char *)arg1 + local_4i * 8 + 8);
    local_28k[1] = *(s16 *)((char *)arg1 + local_4i * 8 + 10);
    local_24i = *(s16 *)((char *)arg1 + local_4i * 8 + 12);
    local_14c = local_28k[0] - local_1Cg[0];
    local_10a = local_28k[1] - local_1Cg[1];
    local_Ci = local_24i - local_18e;
    local_14c *= local_20f;
    local_10a *= local_20f;
    local_Ci *= local_20f;
    local_14c >>= 16;
    local_10a >>= 16;
    local_Ci >>= 16;
    if (!arg3) {
        arg2->f00 = *(s16 *)((char *)arg1 + local_4i * 8) + local_14c;
        arg2->f04 = -*(s16 *)((char *)arg1 + local_4i * 8 + 2) - local_10a;
        arg2->f08 = -*(s16 *)((char *)arg1 + local_4i * 8 + 4) - local_Ci;
    } else {
        arg2->f00 = *(s16 *)((char *)arg1 + local_4i * 8) + local_14c;
        arg2->f04 = *(s16 *)((char *)arg1 + local_4i * 8 + 2) + local_10a;
        arg2->f08 = *(s16 *)((char *)arg1 + local_4i * 8 + 4) + local_Ci;
    }
}

/* @draft 0x005EAEB5 ff7 func_005EAEB5 */
s16 func_005EAEB5(S_005EAEB5_8 *arg0, s16 arg1)
{
    s16 local_20k;
    s16 local_1Cl;
    s16 local_18g;
    s16 local_14e;
    s16 local_10c;
    s16 local_Ch;
    s16 local_8g;
    s16 local_4i;

    if (D_00C31204 < 99) {
        D_00C31204++;
        local_10c = func_005EB2B2();
        *(Block316 *)((char *)D_00C31218 + local_10c * 316) = *(Block316 *)arg0;
        local_4i = arg0->f30;
        D_00C312EC[local_10c].f04 = local_10c;
        D_00C312EC[local_10c].f06 = 1;
        if (!arg1) {
            D_00C312EC[local_10c].f00 = (int)func_005EF28E(local_4i, (S_005EF28E_m8 *)D_00C51800, arg0->f00, arg0->f04, arg0->f08, arg0->f18, arg0->f1A, arg0->f1C);
        } else {
            D_00C312EC[local_10c].f00 = (int)func_005EF28E(local_4i, (S_005EF28E_m8 *)D_00C312EC[arg1].f00, arg0->f00, arg0->f04, arg0->f08, arg0->f18, arg0->f1A, arg0->f1C);
        }
        local_20k = D_00C4E794[local_4i].f04;
        local_18g = D_00C4E794[local_4i].f0C;
        local_Ch = D_00C4E794[local_4i].f06;
        local_1Cl = D_00C4E794[local_4i].f0E;
        local_14e = D_00C4E794[local_4i].f08;
        local_8g = D_00C4E794[local_4i].f10;
        D_00C312EC[local_10c].f08 = local_18g + local_20k >> 1;
        D_00C312EC[local_10c].f0A = local_1Cl + local_Ch >> 1;
        D_00C312EC[local_10c].f0C = local_8g;
        D_00C312EC[local_10c].f10 = local_18g + local_20k >> 1;
        D_00C312EC[local_10c].f12 = local_1Cl + local_Ch >> 1;
        D_00C312EC[local_10c].f14 = local_14e;
        D_00C312EC[local_10c].f18 = local_18g + local_20k >> 1;
        D_00C312EC[local_10c].f1A = local_1Cl;
        D_00C312EC[local_10c].f1C = local_8g + local_14e >> 1;
        D_00C312EC[local_10c].f20 = local_18g + local_20k >> 1;
        D_00C312EC[local_10c].f22 = local_Ch;
        D_00C312EC[local_10c].f24 = local_8g + local_14e >> 1;
        D_00C312EC[local_10c].f28 = local_18g;
        D_00C312EC[local_10c].f2A = local_1Cl + local_Ch >> 1;
        D_00C312EC[local_10c].f2C = local_8g + local_14e >> 1;
        D_00C312EC[local_10c].f30 = local_20k;
        D_00C312EC[local_10c].f32 = local_1Cl + local_Ch >> 1;
        D_00C312EC[local_10c].f34 = local_8g + local_14e >> 1;
    }
    return local_10c;
}

/* @draft 0x005EB24F ff7 func_005EB24F */
void func_005EB24F(S_005EB53F_m68 *arg0)
{
    if (arg0->fD8 != -1) {
        D_00C31204--;
        func_005EF32F(arg0->fD4);
        func_005EB2DE(arg0->fD8);
        arg0->fD8 = 0xffff;
        arg0->fDA = 0;
    }
}

/* @draft 0x005EB2B2 ff7 func_005EB2B2 */
s16 func_005EB2B2(void)
{
    s16 local_4i;

    local_4i = D_00C3111C;
    D_00C3111C = D_00C31130[D_00C3111C];
    return local_4i;
}

/* @draft 0x005EB2DE ff7 func_005EB2DE */
void func_005EB2DE(s16 arg0)
{
    D_00C31130[arg0] = D_00C3111C;
    D_00C3111C = arg0;
}

/* @draft 0x005EB301 ff7 func_005EB301 */
void func_005EB301(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    s8 *local_14e;
    int local_10c;
    S_005EB301_mC *local_Ch;
    int local_8g;
    int local_4i;

    for (local_4i = D_00C30FCC; local_4i < D_00C30E0C; local_4i++) {
        local_18g = Entry_00C30DF4(15);
        if (local_18g >= D_00C30DEC) {
            local_1Cl = 0;
        } else {
            local_1Cl = D_00C30DE8 + local_18g;
        }
        local_14e = (s8 *)(local_1Cl + local_4i);
        for (local_8g = 0; local_8g < *local_14e; local_8g++) {
            local_20k = Entry_00C30DF4(14);
            if (local_20k >= D_00C30DEC) {
                local_Ch = 0;
            } else {
                local_Ch = (S_005EB301_mC *)(D_00C30DE8 + local_20k);
            }
            for (local_10c = 0; local_10c < 20; local_10c++) {
                D_00C31058[local_10c] = *(int *)((char *)local_Ch + D_00C38D88 * 96 + local_10c * 4 + 16);
            }
            D_00C31020 = local_Ch[D_00C38D88].f08;
            D_00C31024 = local_Ch[D_00C38D88].f0C;
            func_005EB477(0, 0, 0, local_Ch[D_00C38D88].f00, local_Ch[D_00C38D88].f04);
            D_00C38D88++;
        }
    }
    D_00C30FCC = D_00C30E0C;
}

/* @draft 0x005EB477 ff7 func_005EB477 */
void func_005EB477(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4)
{
    s16 local_4i;

    D_00C30FE0 = arg0;
    D_00C30FE4 = arg1;
    D_00C30FE8 = arg2;
    D_00C31008 = arg3;
    D_00C31018 = 1;
    D_00C31010 = arg4;
    D_00C3100C = 0;
    local_4i = func_005EAEB5((S_005EAEB5_8 *)&D_00C30FE0, 0);
}

/* @draft 0x005EB4D6 ff7 func_005EB4D6 */
void func_005EB4D6(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4)
{
    s16 local_4i;

    D_00C30FE0 = arg0;
    D_00C30FE4 = arg1;
    D_00C30FE8 = arg2;
    D_00C31008 = arg3;
    D_00C31018 = 1;
    D_00C31010 = arg4;
    D_00C3100C = 0;
    D_00C31088 = 0;
    local_4i = func_005EAEB5((S_005EAEB5_8 *)&D_00C30FE0, 0);
}

/* @draft 0x005EB53F ff7 func_005EB53F */
void func_005EB53F(void)
{
    S_005EB53F_m68 *local_68i;
    int local_64j;
    int local_60j;
    int local_5Cj;
    int local_58h;
    s8 local_54h;
    s8 local_50e;
    int local_4Ci;
    int local_48f;
    int local_44c;
    int local_40e;
    int unused_3Cb;
    s16 local_38a;
    int local_34b[2];
    u8 local_2Cf;
    int local_28p;
    S_005EB53F_m24 *local_24p;
    int local_20a;
    int local_1Ca;
    int local_18n;
    int local_14o;
    int unused_10h;
    int local_Ck;
    int local_8i;
    int local_4i;

    func_005EB301();
    func_005EA70B();
    func_005EA724();
    for (local_4Ci = 0; local_4Ci < 100; local_4Ci++) {
        local_68i = (S_005EB53F_m68 *)(local_4Ci * 316 + (int)D_00C31218);
        local_24p = (S_005EB53F_m24 *)((int)local_68i + 40);
        local_38a = 0;
        if (local_68i->fDA) {
            local_54h = 0;
            local_50e = 0;
            switch (local_24p->f00) {
            case 100:
                if (local_24p->f10 == 1) {
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f14 = 0;
                    local_24p->f04 = 0;
                    local_24p->f78 = 1;
                    local_24p->f28 = 0;
                    local_24p->f2C = local_68i->f00;
                    local_24p->f30 = local_68i->f04;
                    local_24p->f34 = local_68i->f08;
                    local_24p->f50 = 0;
                } else {
                    local_24p->f14++;
                    local_24p->f28++;
                }
                if (local_24p->f0C) {
                    local_58h = local_24p->f28;
                    func_005EA104(D_00C30E28 + 0x2fffd, -100, (S_005EB53F_m68 *)(int)&local_1Ca, (S_005EA104_14 *)(int)local_34b);
                    local_60j = local_24p->f2C + (local_58h * (-local_24p->f2C + local_1Ca) >> 7);
                    local_4i = local_24p->f30 + (local_58h * (-local_24p->f30 + local_18n) >> 7);
                    local_Ck = local_24p->f34 + (local_58h * (-local_24p->f34 + local_14o) >> 7);
                    local_68i->f00 = local_60j;
                    local_68i->f04 = local_4i;
                    local_68i->f08 = local_Ck;
                    func_005EA104(D_00C30E28 + 0x3fffc, -100, (S_005EB53F_m68 *)(int)&local_1Ca, (S_005EA104_14 *)(int)local_34b);
                    local_5Cj = local_68i->f00 - local_1Ca;
                    local_64j = local_68i->f04 - local_18n;
                    local_8i = local_68i->f08 - local_14o;
                    local_20a = func_006631F6(local_5Cj * local_5Cj + local_64j * local_64j + local_8i * local_8i);
                    if (local_24p->f14 > 128) {
                        if (D_00C30DFC > 5) {
                            D_00C30DFC -= 5;
                        } else {
                            D_00C30DFC = 0;
                        }
                        local_24p->f0C = 0;
                    }
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 17:
                if (local_24p->f10 == 1) {
                    if (local_24p->f94) {
                        func_005E9455(local_24p->f94);
                    }
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f14 = 0;
                    local_24p->f04 = 0;
                    local_24p->f28 = 0;
                    local_24p->f2C = local_68i->fC8 - 2 << 16;
                } else {
                    local_24p->f14++;
                }
                if (local_24p->f5C < D_00C30E0C) {
                    local_24p->f28 += local_24p->f1C;
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f0C) {
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                    if (local_24p->f28 < local_24p->f2C) {
                        func_005EAD56(local_24p->f28, local_68i->fCC, local_68i, 0);
                        local_68i->f18 = 0;
                        local_68i->f1A = 0;
                        local_68i->f1C = 0;
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 0:
                if (local_24p->f10 == 1) {
                    if (local_24p->f94) {
                        func_005E9455(local_24p->f94);
                    }
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f14 = 0;
                    local_24p->f04 = 0;
                    local_24p->f28 = 0;
                    local_24p->f2C = local_68i->fC8 - 1 << 16;
                } else {
                    local_24p->f14++;
                }
                local_24p->f28 += local_24p->f1C;
                if (local_24p->f54 == 1) {
                    local_24p->f28 %= local_24p->f2C;
                }
                if (local_24p->f28 > local_24p->f2C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f0C) {
                    func_005EAD56(local_24p->f28, local_68i->fCC, local_68i, 0);
                    local_68i->f18 += local_24p->f5C;
                    local_68i->f1A += local_24p->f60;
                    local_68i->f1C += local_24p->f64;
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 1:
                if (local_24p->f10 == 1) {
                    if (local_24p->f94) {
                        func_005E9455(local_24p->f94);
                    }
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f14 = 0;
                    local_24p->f04 = 0;
                    local_24p->f28 = 0;
                    local_24p->f2C = local_68i->fC8 - 1 << 16;
                } else {
                    local_24p->f14++;
                }
                local_24p->f28 += local_24p->f1C;
                if (local_24p->f54 == 1) {
                    local_24p->f28 %= local_24p->f2C;
                }
                if (local_24p->f28 > local_24p->f2C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f0C) {
                    func_005EAD56(local_24p->f28, local_68i->fCC, local_68i, 0);
                    func_005EAD56((local_24p->f28 + 0x10000) % (local_68i->fC8 - 1 << 16), local_68i->fCC, (S_005EB53F_m68 *)(int)&local_48f, 0);
                    local_5Cj = local_48f - local_68i->f00;
                    local_64j = local_44c - local_68i->f04;
                    local_8i = local_40e - local_68i->f08;
                    local_68i->f18 = func_00662033(local_64j, func_006631F6(local_5Cj * local_5Cj + local_8i * local_8i));
                    local_68i->f1A = -func_00662033(local_8i, local_5Cj) - 0x400;
                    local_68i->f1C = 0;
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 10:
                if (local_24p->f10 == 1) {
                    if (local_24p->f94) {
                        func_005E9455(local_24p->f94);
                    }
                    func_005EABA0(0, 1);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f14 = 0;
                    local_24p->f04 = 0;
                    local_24p->f28 = 0;
                    local_24p->f2C = local_68i->fC8 - 1 << 16;
                } else {
                    local_24p->f14++;
                }
                local_24p->f28 += local_24p->f1C;
                if (local_24p->f54 == 1) {
                    local_24p->f28 %= local_24p->f2C;
                }
                if (local_24p->f28 > local_24p->f2C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f0C) {
                    local_50e = 1;
                    func_005EA104(D_00C30E28 + 0x3fffc, 10, local_68i, (S_005EA104_14 *)((int)local_68i + 24));
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 4:
                if (local_24p->f10 == 1) {
                    if (local_24p->f94) {
                        func_005E9455(local_24p->f94);
                    }
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f04 = 0;
                    func_005EAD56(0, local_68i->fCC, local_68i, 0);
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f5C < D_00C30E0C) {
                    local_24p->f2C += 4;
                }
                if (local_24p->f0C) {
                    local_68i->f04 += local_24p->f2C;
                    if (local_68i->f04 > 0) {
                        local_24p->f0C = 0;
                    }
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 5:
                if (local_24p->f10 == 1) {
                    if (local_24p->f94) {
                        func_005E9455(local_24p->f94);
                    }
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f04 = 0;
                    local_24p->f28 = 0;
                    local_24p->f2C = local_68i->fC8 - 1 << 16;
                    local_68i->f18 = local_24p->f5C;
                    local_68i->f1A = local_24p->f60;
                    local_68i->f1C = local_24p->f64;
                }
                local_24p->f28 += local_24p->f1C;
                if (local_24p->f54 == 1) {
                    local_24p->f28 %= local_24p->f2C;
                }
                if (local_24p->f28 > local_24p->f2C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                local_68i->f18 += local_24p->f68;
                local_68i->f1A += local_24p->f6C;
                local_68i->f1C += local_24p->f70;
                if (local_24p->f78 == 5) {
                    local_68i->fD4->f00 = (S_005E996B_8_0 *)D_00C4E90C[local_24p->f88];
                }
                if (local_24p->f88 == 1) {
                    local_24p->f88 = 0;
                }
                if (local_24p->f0C) {
                    func_005EAD56(local_24p->f28, local_68i->fCC, local_68i, 0);
                    if (local_24p->f04) {
                        if (local_24p->f78 != 5) {
                            func_005ED498((S_005ED51C_8 *)local_68i);
                        } else if (D_00C30E18 < 0x4015) {
                            func_005ED498((S_005ED51C_8 *)local_68i);
                        }
                        if (local_24p->f78 == 5) {
                            local_24p->f88 = 1;
                        }
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 2:
                if (local_24p->f10 == 1) {
                    if (local_24p->f94) {
                        func_005E9455(local_24p->f94);
                    }
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f04 = 0;
                    local_24p->f28 = rand() % local_24p->f5C * 2 - local_24p->f5C - 1;
                    local_24p->f2C = 0;
                    local_24p->f30 = 0;
                    local_24p->f34 = local_68i->fC8 - 1 << 16;
                    local_68i->f18 = 0;
                    local_68i->f1A = 0;
                    local_68i->f1C = 0;
                    func_005EAD56(0, local_68i->fCC, local_68i, 0);
                }
                local_24p->f30 += local_24p->f1C;
                if (local_24p->f30 > local_24p->f34) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f2C > local_24p->f28) {
                    local_24p->f2C -= 5;
                }
                if (local_24p->f2C < local_24p->f28) {
                    local_24p->f2C += 5;
                }
                local_68i->f18 = local_24p->f2C;
                local_68i->f1A += local_24p->f60;
                if (local_24p->f0C) {
                    func_005EAD56(local_24p->f30, local_68i->fCC, local_68i, 0);
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 230:
                if (local_24p->f10 == 1) {
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f04 = 0;
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f0C) {
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 7:
            case 13:
                if (local_24p->f10 == 1) {
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f04 = 0;
                    local_68i->f18 = local_24p->f5C;
                    local_68i->f1A = local_24p->f60;
                    local_68i->f1C = 0;
                    func_005EAD56(0, local_68i->fCC, local_68i, 0);
                    local_24p->f28 = 0;
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (*(int *)((char *)local_24p + 100) < D_00C30E0C && local_24p->f28++ < local_24p->f6C) {
                    local_68i->f18 += local_24p->f68;
                }
                if (local_24p->f0C) {
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 11:
                func_005E9455(142);
                for (local_28p = 0; local_28p < local_24p->f5C; local_28p++) {
                    func_005EB4D6(0x3446, -0x2710, 0x20cb, 12, 42);
                }
                func_005EB24F(local_68i);
            case 12:
                if (local_24p->f10 == 1) {
                    local_24p->f04 = 0;
                    local_24p->f0C = 100;
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    local_24p->f28 = rand() % 60 - 30;
                    local_24p->f2C = -rand() % 200;
                    local_24p->f30 = rand() % 60 - 30;
                } else {
                    local_24p->f14++;
                }
                local_24p->f2C++;
                local_68i->f00 += local_24p->f28;
                local_68i->f04 += local_24p->f2C;
                local_68i->f08 += local_24p->f30;
                local_68i->f18 += 10;
                local_68i->f1A += 400;
                local_68i->f1C += 200;
                local_24p->f0C--;
                if (!local_24p->f0C) {
                    func_005EB24F(local_68i);
                }
                break;
            case 8:
                if (local_24p->f10 == 1) {
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f04 = 0;
                    local_24p->f28 = 0;
                    func_005EAD56(0, local_68i->fCC, local_68i, 0);
                }
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f0C) {
                    local_68i->f04 -= local_24p->f5C;
                    local_24p->f5C -= *(int *)((char *)local_24p + 96);
                    if (local_24p->f5C < 0) {
                        func_005E9455(152);
                        for (local_28p = 0; local_28p < 20; local_28p++) {
                            func_005EB4D6(local_68i->f00, local_68i->f04, local_68i->f08, 9, rand() % 3 + 68);
                        }
                        local_24p->f0C = 0;
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 9:
                if (local_24p->f10 == 1) {
                    local_24p->f04 = 0;
                    local_24p->f0C = 100;
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    local_24p->f28 = rand() % 60 - 30;
                    local_24p->f2C = rand() % 60 - 30;
                    local_24p->f30 = rand() % 60 - 30;
                } else {
                    local_24p->f14++;
                }
                local_68i->f00 += local_24p->f28;
                local_68i->f04 += local_24p->f2C;
                local_68i->f08 += local_24p->f30;
                local_68i->f18 += 10;
                local_68i->f1A += 400;
                local_68i->f1C += 200;
                local_24p->f0C--;
                if (!local_24p->f0C) {
                    func_005EB24F(local_68i);
                }
                break;
            case 14:
                if (local_24p->f10 == 1) {
                    func_005E9455(10);
                    func_005EABA0(local_24p->f18, 0);
                    local_68i->fCC = D_00C31210;
                    local_68i->fC8 = D_00C38D90;
                    local_24p->f10 = 0;
                    local_24p->f0C = 1;
                    local_24p->f04 = 0;
                    local_24p->f14 = 0;
                    local_24p->f28 = -70;
                    func_005EAD56(0, local_68i->fCC, local_68i, 0);
                }
                local_24p->f28++;
                local_24p->f14++;
                if (local_24p->f14 == 5) {
                    for (local_28p = 0; local_28p < local_24p->f5C; local_28p++) {
                        func_005EB4D6(local_68i->f00 + rand() % 100 + (-50), local_68i->f04 + 500, local_68i->f08 + rand() % 100 + (-50), 15, 42);
                    }
                    func_005EB4D6(local_68i->f00, local_68i->f04, local_68i->f08, 16, 41);
                }
                if (local_24p->f28 < 0) {
                    local_68i->f1A += 20;
                }
                if (local_24p->f28 == 80) {
                    local_24p->f0C = 0;
                }
                local_68i->f04 += local_24p->f28;
                if (local_24p->f58 < D_00C30E0C) {
                    local_24p->f0C = 0;
                }
                if (local_24p->f0C) {
                    if (local_24p->f04) {
                        func_005ED498((S_005ED51C_8 *)local_68i);
                    }
                } else {
                    func_005EB24F(local_68i);
                }
                break;
            case 15:
                if (local_24p->f10 == 1) {
                    local_24p->f04 = 0;
                    local_24p->f0C = 200;
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    local_24p->f28 = rand() % 80 - 40;
                    local_24p->f2C = rand() % 80 - 40;
                    local_24p->f30 = -(rand() % 40 + 40);
                } else {
                    local_24p->f14++;
                }
                local_24p->f30++;
                local_68i->f18 += 480;
                local_68i->f1A += 40;
                local_68i->f1C += 610;
                local_68i->f00 += local_24p->f28;
                local_68i->f04 += local_24p->f30;
                local_68i->f08 += local_24p->f2C;
                local_24p->f0C--;
                if (!local_24p->f0C) {
                    func_005EB24F(local_68i);
                }
                break;
            case 16:
                if (local_24p->f10 == 1) {
                    local_24p->f04 = 0;
                    local_24p->f0C = 200;
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    local_24p->f28 = -60;
                } else {
                    local_24p->f14++;
                }
                if (local_24p->f14 > 20) {
                    local_68i->f04 += local_24p->f28;
                    local_24p->f28++;
                }
                local_24p->f0C--;
                if (!local_24p->f0C) {
                    func_005EB24F(local_68i);
                }
                break;
            case 3:
                local_68i->f00 = D_00C30F98;
                local_68i->f04 = D_00C30F9C - 0x9c4;
                local_68i->f08 = D_00C30FA0;
                local_68i->f18 = 0;
                local_68i->f1A = 0;
                local_68i->f1C = 0;
                local_38a = 1000;
                break;
            case 201:
                if (local_24p->f10 == 1) {
                    local_24p->f0C = 20;
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    local_24p->f04 = 0;
                } else {
                    local_24p->f14++;
                }
                func_005EB4D6(local_68i->f00, local_68i->f04, local_68i->f08, 202, 42);
                local_24p->f0C--;
                if (!local_24p->f0C) {
                    func_005EB24F(local_68i);
                }
                break;
            case 202:
                if (local_24p->f10 == 1) {
                    local_24p->f04 = 0;
                    local_24p->f0C = 50;
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    local_24p->f28 = rand() % 20 - 10;
                    local_24p->f2C = rand() % 40 - 20;
                    local_24p->f30 = rand() % 20 - 10;
                } else {
                    local_24p->f14++;
                }
                local_68i->f00 += local_24p->f28;
                local_68i->f04 += local_24p->f2C;
                local_68i->f08 += local_24p->f30;
                local_68i->f18 += 10;
                local_68i->f1A += 100;
                local_68i->f1C += 20;
                local_24p->f0C--;
                if (!local_24p->f0C) {
                    func_005EB24F(local_68i);
                }
                break;
            case 203:
                if (local_24p->f10 == 1) {
                    local_24p->f04 = 0;
                    local_24p->f0C = 50;
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    local_24p->f28 = rand() % 200 - 100;
                    local_24p->f2C = rand() % 200 - 100;
                    local_24p->f30 = rand() % 200 - 100;
                } else {
                    local_24p->f14++;
                }
                local_68i->f00 += local_24p->f28;
                local_68i->f04 += local_24p->f2C;
                local_68i->f08 += local_24p->f30;
                local_68i->f18 = local_68i->f18;
                local_68i->f1A += 300;
                local_68i->f1C = local_68i->f1C;
                local_24p->f0C--;
                if (!local_24p->f0C) {
                    func_005EB24F(local_68i);
                }
                break;
            case 255:
                if (local_24p->f10 == 1) {
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                } else {
                    local_24p->f14++;
                }
                if (D_00C30E18 > local_24p->f58) {
                    D_00C30E18 -= local_24p->f50;
                }
                if (D_00C30E18 < 0) {
                    D_00C30E18 = 0;
                    func_005EB4D6(0, 0, 0, 253, 29);
                }
                if (local_24p->f14 > local_24p->f54) {
                    func_005EB24F(local_68i);
                }
                break;
            case 254:
                if (local_24p->f10 == 1) {
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    local_24p->f28 = 0;
                    local_24p->f2C = clock();
                    local_24p->f30 = 0;
                } else {
                    local_24p->f14++;
                }
                if (!local_24p->f28) {
                    D_00C30E18 = 0;
                }
                if (local_24p->f28 == 1) {
                    D_00C30E18 += local_24p->f54;
                    local_24p->f30++;
                }
                if ((clock() - local_24p->f2C) / 1000 > local_24p->f50 / 60) {
                    local_24p->f28 = 1;
                }
                if (local_24p->f30 > local_24p->f58) {
                    func_005EB24F(local_68i);
                }
                break;
            case 252:
                if (local_24p->f10 == 1) {
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    D_00C30E18 = 0;
                    D_00C30E14 = 1;
                    func_005EB4D6(0, 0, 0, 3, 59);
                } else {
                    local_24p->f14++;
                }
                local_2Cf = 255 - local_24p->f14 * 2;
                func_005EA6EE(local_2Cf);
                if (local_24p->f14 > 125) {
                    func_005EB24F(local_68i);
                    D_00C30E18 = 0x4000;
                }
                break;
            case 253:
                if (local_24p->f10 == 1) {
                    local_24p->f10 = 0;
                    local_24p->f14 = 0;
                    D_00C30E18 = 0;
                    func_005E93A6();
                } else {
                    func_0073ACD3();
                    local_24p->f14++;
                }
                local_2Cf = local_24p->f14 * 2;
                func_005EA6EE(local_2Cf);
                if (local_24p->f14 > 127) {
                    func_005EB24F(local_68i);
                    D_00C30E18 = 0x4000;
                    D_00C30E14 = 0;
                    D_00C30E24 = 1;
                }
                break;
            case 250:
                if (D_00C30DFC < local_24p->f50) {
                    D_00C31058[0] = 300;
                    D_00C3105C = 400;
                    D_00C31060 = 0;
                    func_005EB4D6(local_68i->f00, local_68i->f04, local_68i->f08, 255, 30);
                }
                func_005EB24F(local_68i);
            }
            func_006613F9((S_006613F9_8 *)((int)local_68i->fD4 + 4));
            if (local_68i->f18 || (local_68i->f1A || local_68i->f1C)) {
                if (!local_54h) {
                    func_005EA009((S_005EA009_8 *)((int)local_68i + 24), (S_00660E0B_8 *)((int)local_68i->fD4 + 4));
                } else if (local_54h == 1) {
                    func_0066239E((P_00B3F1F0 *)((int)local_68i + 24), (S_00663133_8 *)((int)local_68i->fD4 + 4));
                } else if (local_54h == 2) {
                    func_00662792((S_00662792_8 *)((int)local_68i + 24), (S_00660E0B_8 *)((int)local_68i->fD4 + 4));
                }
            }
            local_68i->fD4->f16 = local_68i->f00 - D_00C30F88;
            local_68i->fD4->f1A = local_68i->f04 - D_00C30F8C;
            local_68i->fD4->f1E = local_68i->f08 - D_00C30F90;
            if (!local_50e) {
                func_005E996B(local_68i->fD4, local_68i);
            } else if (local_50e == 1) {
                func_005E9C25(local_68i->fD4);
            }
        }
    }
}

/* @draft 0x005ED498 ff7 func_005ED498 */
void func_005ED498(S_005ED51C_8 *arg0)
{
    s8 local_8a;
    S_005ED498_m4 *local_4i;

    local_4i = (S_005ED498_m4 *)((int)arg0 + 40);
    local_8a = D_00C31200 >> 5;
    if (!local_8a) {
        local_8a = 1;
    }
    local_4i->f84 -= local_8a;
    if (local_4i->f84 < 0) {
        func_005ED51C(arg0);
    } else {
        func_005EB4D6(arg0->f00, arg0->f04, arg0->f08, 202, 63);
    }
}

/* @draft 0x005ED51C ff7 func_005ED51C */
void func_005ED51C(S_005ED51C_8 *arg0)
{
    S_005ED51C_m8 *local_8a;
    int local_4i;

    local_8a = (S_005ED51C_m8 *)((int)arg0 + 40);
    if (local_8a->f78 == 1) {
        D_00C30DFC += local_8a->f50;
        func_005E9455(local_8a->f98);
        local_8a->f0C = 0;
        for (local_4i = 0; local_4i < 3; local_4i++) {
            func_005EB4D6(arg0->f00, arg0->f04, arg0->f08, 202, rand() % 3 + 63);
        }
        D_00C30E1C = arg0->fD4->f28;
        D_00C30DA4 = local_8a->f50;
        D_00C30DD4 = 100;
        D_00C30DE0 = 1;
        D_00C30DD8 = 0;
        D_00C30DDA = 0;
        D_00C30DDC = 0;
    }
    if (local_8a->f78 == 2) {
        D_00C30DFC += local_8a->f50;
        func_005E9455(local_8a->f98);
        local_8a->f0C = 0;
        for (local_4i = 0; local_4i < 3; local_4i++) {
            func_005EB4D6(arg0->f00, arg0->f04, arg0->f08, 203, rand() % 3 + 60);
        }
        D_00C30E1C = arg0->fD4->f28;
        D_00C30DA4 = local_8a->f50;
        D_00C30DD4 = 100;
        D_00C30DE0 = 1;
        D_00C30DD8 = 0;
        D_00C30DDA = 0;
        D_00C30DDC = 0;
    }
    if (local_8a->f78 == 3) {
        D_00C30DFC += local_8a->f50;
        arg0->f18 += local_8a->f7C;
    }
    if (local_8a->f78 == 4) {
        D_00C30DFC += local_8a->f50;
        func_005E9455(local_8a->f98);
        local_8a->f0C = 0;
        D_00C30E1C = arg0->fD4->f28;
        D_00C30DA4 = local_8a->f50;
        D_00C30DD4 = 100;
        D_00C30DE0 = 1;
        D_00C30DD8 = 0;
        D_00C30DDA = 0;
        D_00C30DDC = 0;
    }
    if (local_8a->f78 == 5) {
        D_00C30DFC += local_8a->f50;
        func_005E9455(local_8a->f98);
        local_8a->f0C = 0;
        for (local_4i = 0; local_4i < 100; local_4i++) {
            func_005EB4D6(arg0->f00, arg0->f04, arg0->f08, 203, rand() % 3 + 63);
        }
        D_00C30E1C = arg0->fD4->f28;
        D_00C30DA4 = local_8a->f50;
        D_00C30DD4 = 100;
        D_00C30DE0 = 1;
        D_00C30DD8 = 0;
        D_00C30DDA = 0;
        D_00C30DDC = 0;
    }
}

/* @draft 0x005ED860 ff7 func_005ED860 */
void func_005ED860(void)
{
    int local_24k;
    s16 *local_20i;
    int local_1Cj;
    s16 *local_18e;
    int local_14b;
    s16 *local_10;
    int local_Ci;
    S_005ED860_m8 *local_8h;
    int local_4i;

    D_00C41A44 = 0xfffe;
    D_00C4D5F0 = 0;
    local_Ci = Entry_00C30DF4(8);
    if (local_Ci >= D_00C30DEC) {
        local_10 = 0;
    } else {
        local_10 = (s16 *)(D_00C30DE8 + local_Ci);
    }
    D_00C41A40 = local_10;
    local_14b = Entry_00C30DF4(9);
    if (local_14b >= D_00C30DEC) {
        local_18e = 0;
    } else {
        local_18e = (s16 *)(D_00C30DE8 + local_14b);
    }
    D_00C41A48 = local_18e;
    local_1Cj = Entry_00C30DF4(2);
    if (local_1Cj >= D_00C30DEC) {
        local_20i = 0;
    } else {
        local_20i = (s16 *)(D_00C30DE8 + local_1Cj);
    }
    D_00C4D5EC = local_20i;
    local_24k = Entry_00C30DF4(3);
    D_00C38D98 = (s16 *)(local_24k >= D_00C30DEC ? 0 : D_00C30DE8 + local_24k);
    for (local_4i = 0; local_4i < 0x2ee0; local_4i++) {
        local_8h = (S_005ED860_m8 *)((int)&D_00C41A60[0].f00 + local_4i * 4);
        local_8h->f00 = 0xffff;
        local_8h->f02 = 0xffff;
    }
    D_00C41A4C = 0;
    for (local_4i = 0; local_4i < 0x2328; local_4i++) {
        local_8h = (S_005ED860_m8 *)((int)&D_00C38DA0[0].f00 + local_4i * 4);
        local_8h->f00 = 0xffff;
        local_8h->f02 = 0xffff;
    }
    D_00C4D5E0 = 0;
    D_00C4D5E4 = 1;
}

/* @draft 0x005EDA01 ff7 func_005EDA01 */
void func_005EDA01(int arg0)
{
    u16 local_18;
    int local_14g;
    u16 local_10e;
    int local_Cg;
    u32 local_8g;
    u32 local_4i;

    D_00C4D5F0 = D_00C41A44;
    D_00C41A44 += arg0;
    local_Cg = D_00C4D5F0 >> 18;
    local_14g = D_00C41A44 >> 18;
    local_8g = local_14g - local_Cg;
    D_00C30E0C += local_8g;
    for (local_4i = 0; local_4i < local_8g + D_00C4D5E4; local_4i++) {
        while (1) {
            local_10e = *D_00C41A40;
            D_00C41A40++;
            if (local_10e == 0xffff) {
                break;
            }
            func_005EDDE1(local_10e);
        }
        while (1) {
            local_10e = *D_00C41A48;
            D_00C41A48++;
            if (local_10e == 0xffff) {
                break;
            }
            func_005EDE88(local_10e);
        }
    }
    for (local_4i = 0; local_4i < local_8g; local_4i++) {
        while (1) {
            local_18 = *D_00C4D5EC;
            D_00C4D5EC++;
            if (local_18 == 0xffff) {
                break;
            }
            func_005EDF57(local_18);
        }
        while (1) {
            local_18 = *D_00C38D98;
            D_00C38D98++;
            if (local_18 == 0xffff) {
                break;
            }
            func_005EE00A(local_18);
        }
    }
    if (D_00C4D5E4 == 1) {
        D_00C4D5E4 = 0;
    }
}

/* @draft 0x005EDBC9 ff7 func_005EDBC9 */
void func_005EDBC9(int arg0)
{
    u16 local_14i;
    int local_10d;
    u16 local_Cf;
    int local_8f;
    u32 local_4i;

    D_00C4D5F0 = D_00C41A44;
    D_00C41A44 += arg0;
    local_8f = D_00C4D5F0 >> 18;
    local_10d = D_00C41A44 >> 18;
    D_00C41A50 = local_10d - local_8f;
    D_00C30E0C += D_00C41A50;
    for (local_4i = 0; local_4i < D_00C41A50 + D_00C4D5E4; local_4i++) {
        while (1) {
            local_Cf = *D_00C41A40;
            D_00C41A40++;
            if (local_Cf == 0xffff) {
                break;
            }
            func_005EDDE1(local_Cf);
        }
    }
    for (local_4i = 0; local_4i < D_00C41A50; local_4i++) {
        while (1) {
            local_14i = *D_00C4D5EC;
            D_00C4D5EC++;
            if (local_14i == 0xffff) {
                break;
            }
            func_005EDF57(local_14i);
        }
    }
}

/* @draft 0x005EDCF2 ff7 func_005EDCF2 */
void func_005EDCF2(void)
{
    u16 local_Cb;
    u16 local_8;
    u32 local_4i;

    for (local_4i = 0; local_4i < D_00C41A50 + D_00C4D5E4; local_4i++) {
        while (1) {
            local_8 = *D_00C41A48;
            D_00C41A48++;
            if (local_8 == 0xffff) {
                break;
            }
            func_005EDE88(local_8);
        }
    }
    for (local_4i = 0; local_4i < D_00C41A50; local_4i++) {
        while (1) {
            local_Cb = *D_00C38D98;
            D_00C38D98++;
            if (local_Cb == 0xffff) {
                break;
            }
            func_005EE00A(local_Cb);
        }
    }
    if (D_00C4D5E4 == 1) {
        D_00C4D5E4 = 0;
    }
}

/* @draft 0x005EDDE1 ff7 func_005EDDE1 */
void func_005EDDE1(u16 arg0)
{
    s16 local_8a;
    s16 local_4i;

    local_4i = D_00C41A60[arg0].f00;
    local_8a = D_00C41A60[arg0].f02;
    if (!D_00C41A4C) {
        D_00C4D5F4 = arg0;
        D_00C41A58 = arg0;
        D_00C41A4C = 1;
    } else {
        D_00C41A60[arg0].f00 = D_00C41A58;
        D_00C41A60[D_00C41A58].f02 = arg0;
        D_00C41A58 = arg0;
        D_00C41A4C++;
    }
}

/* @draft 0x005EDE88 ff7 func_005EDE88 */
void func_005EDE88(u16 arg0)
{
    u16 local_8a;
    u16 local_4i;

    local_4i = D_00C41A60[arg0].f00;
    local_8a = D_00C41A60[arg0].f02;
    if (local_4i != 0xffff) {
        D_00C41A60[local_4i].f02 = local_8a;
    } else {
        D_00C4D5F4 = local_8a;
    }
    if (local_8a != 0xffff) {
        D_00C41A60[local_8a].f00 = local_4i;
    } else {
        D_00C41A58 = local_4i;
    }
    D_00C41A60[arg0].f00 = 0xffff;
    D_00C41A60[arg0].f02 = 0xffff;
    D_00C41A4C--;
}

/* @draft 0x005EDF57 ff7 func_005EDF57 */
void func_005EDF57(u16 arg0)
{
    if (!D_00C4D5E0) {
        D_00C41A54 = arg0;
        D_00C38DA0[arg0].f00 = 0xffff;
        D_00C38DA0[arg0].f02 = 0xffff;
        D_00C4D5E8 = arg0;
        D_00C4D5E0 = 1;
    } else {
        D_00C38DA0[arg0].f00 = D_00C4D5E8;
        D_00C38DA0[arg0].f02 = 0xffff;
        D_00C38DA0[D_00C4D5E8].f02 = arg0;
        D_00C4D5E8 = arg0;
        D_00C4D5E0++;
    }
}

/* @draft 0x005EE00A ff7 func_005EE00A */
void func_005EE00A(u16 arg0)
{
    u16 local_8a;
    u16 local_4i;

    local_4i = D_00C38DA0[arg0].f00;
    local_8a = D_00C38DA0[arg0].f02;
    if (local_4i != 0xffff) {
        D_00C38DA0[local_4i].f02 = local_8a;
    } else {
        D_00C41A54 = local_8a;
    }
    if (local_8a != 0xffff) {
        D_00C38DA0[local_8a].f00 = local_4i;
    } else {
        D_00C4D5E8 = local_4i;
    }
    D_00C4D5E0--;
}
