#include "game.h"

/* @draft 0x005E4280 ff7 func_005E4280 */
void func_005E4280(int arg0, S_00428FFC_mC *arg1, int arg2)
{
    func_0067E26A(84, arg0, arg1, arg2);
}

/* @draft 0x005E429B ff7 func_005E429B */
int func_005E429B(int arg0)
{
    return (arg0 & 0x3f) * 16;
}

/* @draft 0x005E42A9 ff7 func_005E42A9 */
int func_005E42A9(int arg0)
{
    return arg0 >> 6;
}

/* @draft 0x005E42B4 ff7 func_005E42B4 */
int func_005E42B4(int arg0)
{
    return (arg0 & 0xf) * 64;
}

/* @draft 0x005E42C2 ff7 func_005E42C2 */
int func_005E42C2(int arg0)
{
    return (arg0 & 0x30) * 16;
}

/* @draft 0x005E42D0 ff7 func_005E42D0 */
int func_005E42D0(int arg0)
{
    return (arg0 & 0x180) >> 7;
}

/* @draft 0x005E42E0 ff7 func_005E42E0 */
int func_005E42E0(int arg0)
{
    int local_4i;

    local_4i = 0;
    switch (arg0) {
    case 0:
        local_4i = 4;
        break;
    case 1:
        local_4i = 2;
        break;
    case 2:
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x005E4327 ff7 func_005E4327 */
int func_005E4327(u8 arg0)
{
    int local_4i;

    local_4i = arg0;
    return local_4i;
}

/* @draft 0x005E433D ff7 func_005E433D */
void func_005E433D(S_00698728_mCC *arg0)
{
    if (arg0) {
        func_00698356(arg0);
        func_00697B70(arg0);
        func_00698DCD(arg0);
        func_0069853F((int)arg0);
    }
}

/* @draft 0x005E4378 ff7 func_005E4378 */
void func_005E4378(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_006997EA((S_00699940_C *)*(int *)((char *)arg0 + 8));
        func_0065F610((int)arg0, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 250);
    }
}

/* @draft 0x005E43A8 ff7 func_005E43A8 */
S_00428FFC_mC *func_005E43A8(int arg0, int arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 0x1618, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 258);
    if (local_4i) {
        *(int *)local_4i = arg0;
        *(int *)((char *)local_4i + 8) = (int)func_006997B0(0);
    }
    return local_4i;
}

/* @draft 0x005E43ED ff7 func_005E43ED */
S_005E444F_m4 *func_005E43ED(int arg0, int arg1, S_005E444F_10 *arg2)
{
    int local_Cb;
    int local_8[1];
    S_005E444F_m4 *local_4i;

    local_4i = 0;
    if (arg2 && arg2->f00 == 1) {
        *(s16 *)local_8 = arg1;
        *(s16 *)((char *)local_8 + 2) = arg0;
        if (func_00699C0D((int *)(int)&local_Cb, (int)func_00699D47, (S_0065F610_mD8 *)local_8[0], (S_00699940_C *)arg2->f08)) {
            local_4i = (S_005E444F_m4 *)((int)arg2 + local_Cb * 56 + 12);
        }
    }
    return local_4i;
}

/* @draft 0x005E444F ff7 func_005E444F */
S_00698728_mCC *func_005E444F(S_005DFD30_8 *arg0, int *arg1, S_005E444F_10 *arg2, S_00695761_mD0 *arg3)
{
    int local_178l[50];
    int local_B0b;
    int local_ACf[1];
    S_005E444F_mA8 *local_A8c;
    int local_A4c;
    int local_A0p;
    S_005E444F_m9C *local_9Ci;
    S_005E444F_m98 *local_98;
    S_005E444F_m94 *local_94g;
    S_005E444F_m90 *local_90g;
    S_005E444F_m8C *local_8Cj;
    S_005E444F_m88 *local_88d;
    int local_84d;
    int local_80e;
    int *local_7C;
    S_00428FFC_mC *local_78e;
    int local_74;
    S_005E444F_m70 *local_70c;
    u32 local_6Cf;
    int *local_68d;
    int local_64d;
    int local_60d;
    S_005F42BB_m4 *local_5Cd;
    int *local_58a;
    S_005E444F_m54 *local_54a;
    int local_50b;
    S_005F42BB_m4 *local_4C;
    S_005E444F_m48 *local_48b;
    S_00428FFC_mC *local_44;
    u8 local_40p;
    float local_3Cd;
    int local_38p;
    S_00428FFC_mC *local_34a;
    float local_30n;
    float local_2Ca;
    float local_28n;
    int local_24o;
    S_00428FFC_mC *local_20o;
    S_00428FFC_mC *local_1C;
    S_00698728_mCC *local_18l;
    int local_14;
    float local_10l;
    float local_Cl;
    S_00428FFC_mC *local_8i;
    S_005E444F_m4 *local_4i;

    local_58a = arg1;
    local_60d = 1;
    local_5Cd = 0;
    local_4C = 0;
    local_8i = 0;
    local_1C = 0;
    local_28n = 0.0f;
    local_10l = 0.0f;
    local_3Cd = 1.0f;
    local_Cl = 1.0f;
    local_18l = func_00697EC9(1, 1);
    if (local_18l) {
        local_14 = 0;
        local_6Cf = *local_58a;
        local_24o = local_6Cf >> 3;
        local_58a++;
        local_5Cd = func_0065F871(local_24o * 12, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 357);
        local_48b = (S_005E444F_m48 *)local_5Cd;
        if (local_5Cd) {
            local_70c = (S_005E444F_m70 *)local_58a;
            for (local_50b = 0; local_50b < local_24o; local_50b++) {
                local_48b->f00 = (float)local_70c->f00;
                local_48b->f04 = (float)local_70c->f02;
                local_48b->f08 = (float)local_70c->f04;
                local_70c++;
                local_48b++;
            }
            *(int *)&local_58a += local_6Cf;
        } else {
            local_60d = 1;
        }
        local_44 = 0;
        local_68d = local_58a;
        for (local_50b = 0; local_50b < 4; local_50b++) {
            switch ((u32)local_50b) {
            case 0:
                local_74 = *(u16 *)local_68d;
                *(int *)&local_68d += 2;
                local_38p = *(u16 *)local_68d;
                local_64d = (local_38p & 0x60) >> 5;
                *(int *)&local_68d += 2;
                switch (arg0->f04) {
                case 0:
                    *(int *)&local_68d += local_74 * 16;
                    break;
                case 1:
                    *(int *)&local_68d += local_74 * 20;
                }
                break;
            case 1:
                local_74 = *local_68d;
                local_68d++;
                switch (arg0->f04) {
                case 0:
                    *(int *)&local_68d += local_74 * 20;
                    break;
                case 1:
                    *(int *)&local_68d += local_74 * 24;
                }
                break;
            case 2:
                local_74 = *local_68d;
                local_68d++;
                *(int *)&local_68d += local_74 * 20;
                break;
            case 3:
                local_74 = *local_68d;
                local_68d++;
                *(int *)&local_68d += local_74 * 24;
            }
            *(int *)&local_44 += local_74;
        }
        local_20o = local_44;
        if ((int)local_44 > 0 && (int)local_20o > 0) {
            local_8i = func_0065FA29((int)local_44, 56, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 451);
            local_34a = local_8i;
            if ((int)local_44 > (int)local_20o) {
                local_78e = local_44;
            } else {
                local_78e = local_20o;
            }
            local_1C = func_0065FA29((int)local_78e, 88, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 463);
            local_54a = (S_005E444F_m54 *)local_1C;
            if (local_8i && local_1C) {
                local_7C = local_58a;
                for (local_50b = 0; local_50b < 4; local_50b++) {
                    switch ((u32)local_50b) {
                    case 0:
                        local_84d = *(u16 *)local_7C;
                        *(int *)&local_7C += 2;
                        *(int *)&local_7C += 2;
                        switch (arg0->f04) {
                        case 0:
                            local_88d = (S_005E444F_m88 *)local_7C;
                            for (local_80e = 0; local_80e < local_84d; local_80e++) {
                                local_34a->f00 = 0.0f;
                                local_34a->f08 = 1e-45f;
                                *(int *)((char *)local_34a + 24) = (u32)local_88d->f00 >> 3;
                                *(int *)((char *)local_34a + 28) = (u32)local_88d->f02 >> 3;
                                local_34a->f20 = (S_00428FFC_mC *)((u32)local_88d->f04 >> 3);
                                local_54a->f00 = 3;
                                if (local_64d) {
                                    local_54a->f04 = local_64d;
                                    local_54a->f08 |= 4;
                                    local_54a->f08 |= local_54a->f04 * 256;
                                } else {
                                    local_54a->f04 = 4;
                                }
                                local_54a->f0C = 1;
                                local_54a->f10 = 0;
                                local_54a->f24 = 1;
                                local_54a->f4C = 1;
                                if (arg0->f00) {
                                    local_54a->f50 = func_005E4327(local_88d->f07);
                                } else {
                                    local_54a->f50 = local_38p;
                                    if (local_88d->f07) {
                                        local_54a->f08 |= 4;
                                        local_54a->f08 |= 0x100;
                                    } else {
                                        local_54a->f04 = 4;
                                    }
                                }
                                local_54a->f54 = local_88d->f0A;
                                local_4i = func_005E43ED(local_54a->f50, local_54a->f54, arg2);
                                if (local_4i) {
                                    local_28n = -local_4i->f28;
                                    local_10l = -local_4i->f2C;
                                    *(int *)&local_3Cd = local_4i->f30;
                                    *(int *)&local_Cl = local_4i->f34;
                                    local_54a->f28 = local_4i->f24;
                                }
                                local_2Ca = (float)local_88d->f08 + local_28n;
                                local_30n = (float)local_88d->f09 + local_10l;
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == 0.0f)) {
                                    local_2Ca = 0.5f;
                                }
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == local_4i->f1C)) {
                                    local_2Ca = local_4i->f1C - 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == 0.0f)) {
                                    local_30n = 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == local_4i->f20)) {
                                    local_30n = local_4i->f20 - 0.5f;
                                }
                                local_54a->f2C = local_2Ca / local_3Cd;
                                local_54a->f30 = local_30n / local_Cl;
                                local_2Ca = (float)local_88d->f0C + local_28n;
                                local_30n = (float)local_88d->f0D + local_10l;
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == 0.0f)) {
                                    local_2Ca = 0.5f;
                                }
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == local_4i->f1C)) {
                                    local_2Ca = local_4i->f1C - 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == 0.0f)) {
                                    local_30n = 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == local_4i->f20)) {
                                    local_30n = local_4i->f20 - 0.5f;
                                }
                                local_54a->f34 = local_2Ca / local_3Cd;
                                local_54a->f38 = local_30n / local_Cl;
                                local_2Ca = (float)local_88d->f0E + local_28n;
                                local_30n = (float)local_88d->f0F + local_10l;
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == 0.0f)) {
                                    local_2Ca = 0.5f;
                                }
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == local_4i->f1C)) {
                                    local_2Ca = local_4i->f1C - 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == 0.0f)) {
                                    local_30n = 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == local_4i->f20)) {
                                    local_30n = local_4i->f20 - 0.5f;
                                }
                                local_54a->f3C = local_2Ca / local_3Cd;
                                local_54a->f40 = local_30n / local_Cl;
                                *(int *)&local_40p = local_88d->f06;
                                if (*(int *)&local_40p) {
                                    *(int *)&local_40p = *(int *)&local_40p * 2 + (-1);
                                }
                                local_54a->f14 = -1;
                                *(u8 *)((char *)local_54a + 22) = local_40p;
                                *(u8 *)((char *)local_54a + 21) = local_40p;
                                *(u8 *)((char *)local_54a + 20) = local_40p;
                                local_54a->f18 = -1;
                                *(u8 *)((char *)local_54a + 26) = local_40p;
                                *(u8 *)((char *)local_54a + 25) = local_40p;
                                *(u8 *)((char *)local_54a + 24) = local_40p;
                                local_54a->f1C = -1;
                                *(u8 *)((char *)local_54a + 30) = local_40p;
                                *(u8 *)((char *)local_54a + 29) = local_40p;
                                *(u8 *)((char *)local_54a + 28) = local_40p;
                                local_54a++;
                                *(int *)&local_34a += 56;
                                local_88d++;
                            }
                            *(int *)&local_7C += local_84d * 16;
                            break;
                        case 1:
                            local_8Cj = (S_005E444F_m8C *)local_7C;
                            for (local_80e = 0; local_80e < local_84d; local_80e++) {
                                local_34a->f00 = 0.0f;
                                local_34a->f08 = 1e-45f;
                                *(int *)((char *)local_34a + 24) = (u32)local_8Cj->f00 >> 3;
                                *(int *)((char *)local_34a + 28) = (u32)local_8Cj->f02 >> 3;
                                local_34a->f20 = (S_00428FFC_mC *)((u32)local_8Cj->f04 >> 3);
                                local_54a->f00 = 3;
                                if (local_8Cj->f06 & 0x2000000) {
                                    local_54a->f04 = (local_8Cj->f06 & 0x60) >> 5;
                                    local_54a->f08 |= 4;
                                    local_54a->f08 |= local_54a->f04 * 256;
                                } else {
                                    local_54a->f04 = 4;
                                }
                                local_54a->f0C = 1;
                                local_54a->f10 = 0;
                                local_54a->f24 = 1;
                                local_54a->f4C = 1;
                                local_54a->f50 = local_8Cj->f06 & ~0x60;
                                local_54a->f54 = local_8Cj->f0E;
                                local_4i = func_005E43ED(local_54a->f50, local_54a->f54, arg2);
                                if (local_4i) {
                                    local_28n = -local_4i->f28;
                                    local_10l = -local_4i->f2C;
                                    *(int *)&local_3Cd = local_4i->f30;
                                    *(int *)&local_Cl = local_4i->f34;
                                    local_54a->f28 = local_4i->f24;
                                }
                                local_54a->f2C = ((float)local_8Cj->f0C + local_28n) / local_3Cd;
                                local_54a->f30 = ((float)local_8Cj->f0D + local_10l) / local_Cl;
                                local_54a->f34 = ((float)local_8Cj->f10 + local_28n) / local_3Cd;
                                local_54a->f38 = ((float)local_8Cj->f11 + local_10l) / local_Cl;
                                local_54a->f3C = ((float)local_8Cj->f12 + local_28n) / local_3Cd;
                                local_54a->f40 = ((float)local_8Cj->f13 + local_10l) / local_Cl;
                                local_54a->f14 = local_8Cj->f08;
                                *(u8 *)((char *)local_54a + 23) = 255;
                                local_54a->f18 = local_8Cj->f08;
                                *(u8 *)((char *)local_54a + 27) = 255;
                                local_54a->f1C = local_8Cj->f08;
                                *(u8 *)((char *)local_54a + 31) = 255;
                                local_54a++;
                                *(int *)&local_34a += 56;
                                local_8Cj++;
                            }
                            *(int *)&local_7C += local_84d * 20;
                        }
                        break;
                    case 1:
                        switch (arg0->f04) {
                        case 0:
                            local_84d = *local_7C;
                            local_7C++;
                            local_90g = (S_005E444F_m90 *)local_7C;
                            for (local_80e = 0; local_80e < local_84d; local_80e++) {
                                local_34a->f00 = 1e-45f;
                                local_34a->f08 = 1e-45f;
                                *(int *)((char *)local_34a + 24) = (u32)local_90g->f00 >> 3;
                                *(int *)((char *)local_34a + 28) = (u32)local_90g->f02 >> 3;
                                local_34a->f20 = (S_00428FFC_mC *)((u32)local_90g->f04 >> 3);
                                *(int *)((char *)local_34a + 36) = (u32)local_90g->f06 >> 3;
                                local_54a->f00 = 3;
                                if (local_64d) {
                                    local_54a->f04 = local_64d;
                                    local_54a->f08 |= 4;
                                    local_54a->f08 |= local_54a->f04 * 256;
                                } else {
                                    local_54a->f04 = 4;
                                }
                                local_54a->f0C = 1;
                                local_54a->f10 = 0;
                                local_54a->f24 = 1;
                                local_54a->f4C = 1;
                                local_54a->f50 = local_90g->f13;
                                if (arg0->f00) {
                                    local_54a->f50 = func_005E4327(local_90g->f13);
                                } else {
                                    local_54a->f50 = local_38p;
                                    if (local_90g->f13) {
                                        local_54a->f08 |= 4;
                                        local_54a->f08 |= 0x100;
                                    } else {
                                        local_54a->f04 = 4;
                                    }
                                }
                                local_54a->f54 = local_90g->f0A;
                                local_4i = func_005E43ED(local_54a->f50, local_54a->f54, arg2);
                                if (local_4i) {
                                    local_28n = -local_4i->f28;
                                    local_10l = -local_4i->f2C;
                                    *(int *)&local_3Cd = local_4i->f30;
                                    *(int *)&local_Cl = local_4i->f34;
                                    local_54a->f28 = local_4i->f24;
                                }
                                local_2Ca = (float)local_90g->f08 + local_28n;
                                local_30n = (float)local_90g->f09 + local_10l;
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == 0.0f)) {
                                    local_2Ca = 0.5f;
                                }
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == local_4i->f1C)) {
                                    local_2Ca = local_4i->f1C - 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == 0.0f)) {
                                    local_30n = 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == local_4i->f20)) {
                                    local_30n = local_4i->f20 - 0.5f;
                                }
                                local_54a->f2C = local_2Ca / local_3Cd;
                                local_54a->f30 = local_30n / local_Cl;
                                local_2Ca = (float)local_90g->f0C + local_28n;
                                local_30n = (float)local_90g->f0D + local_10l;
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == 0.0f)) {
                                    local_2Ca = 0.5f;
                                }
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == local_4i->f1C)) {
                                    local_2Ca = local_4i->f1C - 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == 0.0f)) {
                                    local_30n = 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == local_4i->f20)) {
                                    local_30n = local_4i->f20 - 0.5f;
                                }
                                local_54a->f34 = local_2Ca / local_3Cd;
                                local_54a->f38 = local_30n / local_Cl;
                                local_2Ca = (float)local_90g->f0E + local_28n;
                                local_30n = (float)local_90g->f0F + local_10l;
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == 0.0f)) {
                                    local_2Ca = 0.5f;
                                }
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == local_4i->f1C)) {
                                    local_2Ca = local_4i->f1C - 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == 0.0f)) {
                                    local_30n = 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == local_4i->f20)) {
                                    local_30n = local_4i->f20 - 0.5f;
                                }
                                local_54a->f3C = local_2Ca / local_3Cd;
                                local_54a->f40 = local_30n / local_Cl;
                                local_2Ca = (float)local_90g->f10 + local_28n;
                                local_30n = (float)local_90g->f11 + local_10l;
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == 0.0f)) {
                                    local_2Ca = 0.5f;
                                }
                                if (local_4i && (local_4i->f1C > 0.0f && local_2Ca == local_4i->f1C)) {
                                    local_2Ca = local_4i->f1C - 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == 0.0f)) {
                                    local_30n = 0.5f;
                                }
                                if (local_4i && (local_4i->f20 > 0.0f && local_30n == local_4i->f20)) {
                                    local_30n = local_4i->f20 - 0.5f;
                                }
                                local_54a->f44 = local_2Ca / local_3Cd;
                                local_54a->f48 = local_30n / local_Cl;
                                *(int *)&local_40p = local_90g->f12;
                                if (*(int *)&local_40p) {
                                    *(int *)&local_40p = *(int *)&local_40p * 2 + (-1);
                                }
                                local_54a->f14 = -1;
                                *(u8 *)((char *)local_54a + 22) = local_40p;
                                *(u8 *)((char *)local_54a + 21) = local_40p;
                                *(u8 *)((char *)local_54a + 20) = local_40p;
                                local_54a->f18 = -1;
                                *(u8 *)((char *)local_54a + 26) = local_40p;
                                *(u8 *)((char *)local_54a + 25) = local_40p;
                                *(u8 *)((char *)local_54a + 24) = local_40p;
                                local_54a->f1C = -1;
                                *(u8 *)((char *)local_54a + 30) = local_40p;
                                *(u8 *)((char *)local_54a + 29) = local_40p;
                                *(u8 *)((char *)local_54a + 28) = local_40p;
                                local_54a->f20 = -1;
                                *(u8 *)((char *)local_54a + 34) = local_40p;
                                *(u8 *)((char *)local_54a + 33) = local_40p;
                                *(u8 *)((char *)local_54a + 32) = local_40p;
                                local_54a++;
                                *(int *)&local_34a += 56;
                                local_90g++;
                            }
                            *(int *)&local_7C += local_84d * 20;
                            break;
                        case 1:
                            local_84d = *local_7C;
                            local_7C++;
                            local_94g = (S_005E444F_m94 *)local_7C;
                            for (local_80e = 0; local_80e < local_84d; local_80e++) {
                                local_34a->f00 = 1e-45f;
                                local_34a->f08 = 1e-45f;
                                *(int *)((char *)local_34a + 24) = (u32)local_94g->f00 >> 3;
                                *(int *)((char *)local_34a + 28) = (u32)local_94g->f02 >> 3;
                                local_34a->f20 = (S_00428FFC_mC *)((u32)local_94g->f04 >> 3);
                                *(int *)((char *)local_34a + 36) = (u32)local_94g->f06 >> 3;
                                local_54a->f00 = 3;
                                if (local_94g->f16 & 0x2000000) {
                                    local_54a->f04 = (local_94g->f16 & 0x60) >> 5;
                                    local_54a->f08 |= 4;
                                    local_54a->f08 |= local_54a->f04 * 256;
                                } else {
                                    local_54a->f04 = 4;
                                }
                                local_54a->f0C = 1;
                                local_54a->f10 = 0;
                                local_54a->f24 = 1;
                                local_54a->f4C = 1;
                                local_54a->f50 = local_94g->f16;
                                local_54a->f54 = local_94g->f0E;
                                local_4i = func_005E43ED(local_54a->f50, local_54a->f54, arg2);
                                if (local_4i) {
                                    local_28n = -local_4i->f28;
                                    local_10l = -local_4i->f2C;
                                    *(int *)&local_3Cd = local_4i->f30;
                                    *(int *)&local_Cl = local_4i->f34;
                                    local_54a->f28 = local_4i->f24;
                                }
                                local_54a->f2C = ((float)local_94g->f0C + local_28n) / local_3Cd;
                                local_54a->f30 = ((float)local_94g->f0D + local_10l) / local_Cl;
                                local_54a->f34 = ((float)local_94g->f10 + local_28n) / local_3Cd;
                                local_54a->f38 = ((float)local_94g->f11 + local_10l) / local_Cl;
                                local_54a->f3C = ((float)local_94g->f12 + local_28n) / local_3Cd;
                                local_54a->f40 = ((float)local_94g->f13 + local_10l) / local_Cl;
                                local_54a->f44 = ((float)local_94g->f14 + local_28n) / local_3Cd;
                                local_54a->f48 = ((float)local_94g->f15 + local_10l) / local_Cl;
                                local_54a->f14 = local_94g->f08;
                                *(u8 *)((char *)local_54a + 23) = 255;
                                local_54a->f18 = local_94g->f08;
                                *(u8 *)((char *)local_54a + 27) = 255;
                                local_54a->f1C = local_94g->f08;
                                *(u8 *)((char *)local_54a + 31) = 255;
                                local_54a->f20 = local_94g->f08;
                                *(u8 *)((char *)local_54a + 35) = 255;
                                local_54a++;
                                *(int *)&local_34a += 56;
                                local_94g++;
                            }
                            *(int *)&local_7C += local_84d * 24;
                        }
                        break;
                    case 2:
                        local_84d = *local_7C;
                        local_7C++;
                        local_98 = (S_005E444F_m98 *)local_7C;
                        for (local_80e = 0; local_80e < local_84d; local_80e++) {
                            local_34a->f00 = 0.0f;
                            local_34a->f08 = 1e-45f;
                            *(int *)((char *)local_34a + 24) = (u32)local_98->f00 >> 3;
                            *(int *)((char *)local_34a + 28) = (u32)local_98->f02 >> 3;
                            local_34a->f20 = (S_00428FFC_mC *)((u32)local_98->f04 >> 3);
                            if (arg0->f40) {
                                local_54a->f00 = 0;
                            } else {
                                local_54a->f00 = 1;
                            }
                            if (local_98->f08 & 0x2000000) {
                                local_54a->f08 |= 4;
                                local_54a->f08 |= local_64d * 256;
                                local_54a->f04 = local_64d;
                            } else {
                                local_54a->f04 = 4;
                            }
                            local_54a->f0C = 0;
                            if (arg0->f40) {
                                local_54a->f10 = 0;
                            } else {
                                local_54a->f10 = 1;
                            }
                            local_54a->f24 = 0;
                            *(u8 *)((char *)local_54a + 22) = local_98->f08;
                            *(u8 *)((char *)local_54a + 21) = *(u8 *)((char *)local_98 + 9);
                            *(u8 *)((char *)local_54a + 20) = *(u8 *)((char *)local_98 + 10);
                            *(u8 *)((char *)local_54a + 23) = 255;
                            *(u8 *)((char *)local_54a + 26) = local_98->f0C;
                            *(u8 *)((char *)local_54a + 25) = local_98->f0D;
                            *(u8 *)((char *)local_54a + 24) = local_98->f0E;
                            *(u8 *)((char *)local_54a + 27) = 255;
                            *(u8 *)((char *)local_54a + 30) = local_98->f10;
                            *(u8 *)((char *)local_54a + 29) = local_98->f11;
                            *(u8 *)((char *)local_54a + 28) = local_98->f12;
                            *(u8 *)((char *)local_54a + 31) = 255;
                            local_54a++;
                            *(int *)&local_34a += 56;
                            local_98++;
                        }
                        *(int *)&local_7C += local_84d * 20;
                        break;
                    case 3:
                        local_84d = *local_7C;
                        local_7C++;
                        local_9Ci = (S_005E444F_m9C *)local_7C;
                        for (local_80e = 0; local_80e < local_84d; local_80e++) {
                            local_34a->f00 = 1e-45f;
                            local_34a->f08 = 1e-45f;
                            *(int *)((char *)local_34a + 24) = (u32)local_9Ci->f00 >> 3;
                            *(int *)((char *)local_34a + 28) = (u32)local_9Ci->f02 >> 3;
                            local_34a->f20 = (S_00428FFC_mC *)((u32)local_9Ci->f04 >> 3);
                            *(int *)((char *)local_34a + 36) = (u32)local_9Ci->f06 >> 3;
                            if (arg0->f40) {
                                local_54a->f00 = 0;
                            } else {
                                local_54a->f00 = 1;
                            }
                            if (local_9Ci->f08 & 0x2000000) {
                                local_54a->f08 |= 4;
                                local_54a->f08 |= local_64d * 256;
                                local_54a->f04 = local_64d;
                            } else {
                                local_54a->f04 = 4;
                            }
                            local_54a->f0C = 0;
                            if (arg0->f40) {
                                local_54a->f10 = 0;
                            } else {
                                local_54a->f10 = 1;
                            }
                            local_54a->f24 = 0;
                            *(u8 *)((char *)local_54a + 22) = local_9Ci->f08;
                            *(u8 *)((char *)local_54a + 21) = *(u8 *)((char *)local_9Ci + 9);
                            *(u8 *)((char *)local_54a + 20) = *(u8 *)((char *)local_9Ci + 10);
                            *(u8 *)((char *)local_54a + 23) = 255;
                            *(u8 *)((char *)local_54a + 26) = local_9Ci->f0C;
                            *(u8 *)((char *)local_54a + 25) = local_9Ci->f0D;
                            *(u8 *)((char *)local_54a + 24) = local_9Ci->f0E;
                            *(u8 *)((char *)local_54a + 27) = 255;
                            *(u8 *)((char *)local_54a + 30) = local_9Ci->f10;
                            *(u8 *)((char *)local_54a + 29) = local_9Ci->f11;
                            *(u8 *)((char *)local_54a + 28) = local_9Ci->f12;
                            *(u8 *)((char *)local_54a + 31) = 255;
                            *(u8 *)((char *)local_54a + 34) = local_9Ci->f14;
                            *(u8 *)((char *)local_54a + 33) = local_9Ci->f15;
                            *(u8 *)((char *)local_54a + 32) = local_9Ci->f16;
                            *(u8 *)((char *)local_54a + 35) = 255;
                            local_54a++;
                            *(int *)&local_34a += 56;
                            local_9Ci++;
                        }
                        *(int *)&local_7C += local_84d * 24;
                    }
                }
                local_60d = 0;
            } else {
                local_60d = 1;
            }
        } else {
            local_60d = 1;
        }
        switch (arg2->f00) {
        case 0:
            if ((int)local_44 > 0) {
                local_A0p = 0;
                local_54a = (S_005E444F_m54 *)local_1C;
                for (local_A4c = 0; local_A4c < (int)local_44; local_A4c++) {
                    if (local_54a->f24) {
                        local_A0p = 1;
                        break;
                    }
                    local_54a++;
                }
                if (local_A0p) {
                    local_34a = local_8i;
                    local_54a = (S_005E444F_m54 *)local_1C;
                    for (local_A4c = 0; local_A4c < (int)local_44; local_A4c++) {
                        if (local_54a->f24) {
                            if (0) {
                                sprintf((int)local_178l, (int)D_008F5D2C, local_54a->f54, local_54a->f50);
                                OutputDebugStringA((int)local_178l);
                            }
                            *(s16 *)local_ACf = local_54a->f54;
                            *(s16 *)((char *)local_ACf + 2) = local_54a->f50;
                            if (func_00699C0D((int *)(int)&local_B0b, (int)func_00699D47, (S_0065F610_mD8 *)local_ACf[0], (S_00699940_C *)arg2->f08)) {
                            } else {
                                func_006998CF(local_ACf[0], arg2->f08);
                                func_00699C0D((int *)(int)&local_B0b, (int)func_00699D47, (S_0065F610_mD8 *)local_ACf[0], (S_00699940_C *)arg2->f08);
                            }
                            if (local_B0b >= 0 && local_B0b < 100) {
                                local_A8c = (S_005E444F_mA8 *)((int)arg2 + local_B0b * 56 + 12);
                                if (!local_A8c->f00) {
                                    local_A8c->f0C = local_54a->f2C;
                                    local_A8c->f10 = local_54a->f2C;
                                    local_A8c->f14 = local_54a->f30;
                                    local_A8c->f18 = local_54a->f30;
                                    local_A8c->f04 = local_54a->f54;
                                    local_A8c->f08 = local_54a->f50;
                                    local_A8c->f24 = local_B0b;
                                    if (arg2->f15EC) {
                                        if (func_005E429B(local_A8c->f04) < arg2->f15F0) {
                                            arg2->f15F0 = func_005E429B(local_A8c->f04);
                                        }
                                        if (func_005E42A9(local_A8c->f04) < arg2->f15F4) {
                                            arg2->f15F4 = func_005E42A9(local_A8c->f04);
                                        }
                                        if (func_005E429B(local_A8c->f04) > arg2->f15F8) {
                                            arg2->f15F8 = func_005E429B(local_A8c->f04);
                                        }
                                        if (func_005E42A9(local_A8c->f04) > arg2->f15FC) {
                                            arg2->f15FC = func_005E42A9(local_A8c->f04);
                                        }
                                        if (func_005E42B4(local_A8c->f08) < arg2->f1600) {
                                            arg2->f1600 = func_005E42B4(local_A8c->f08);
                                        }
                                        if (func_005E42C2(local_A8c->f08) < arg2->f1604) {
                                            arg2->f1604 = func_005E42C2(local_A8c->f08);
                                        }
                                        if (func_005E42B4(local_A8c->f08) > arg2->f1608) {
                                            arg2->f1608 = func_005E42B4(local_A8c->f08);
                                        }
                                        if (func_005E42C2(local_A8c->f08) > arg2->f160C) {
                                            arg2->f160C = func_005E42C2(local_A8c->f08);
                                        }
                                    } else {
                                        arg2->f15F0 = func_005E429B(local_A8c->f04);
                                        arg2->f15F4 = func_005E42A9(local_A8c->f04);
                                        arg2->f15F8 = func_005E429B(local_A8c->f04);
                                        arg2->f15FC = func_005E42A9(local_A8c->f04);
                                        arg2->f1600 = func_005E42B4(local_A8c->f08);
                                        arg2->f1604 = func_005E42C2(local_A8c->f08);
                                        arg2->f1608 = func_005E42B4(local_A8c->f08);
                                        arg2->f160C = func_005E42C2(local_A8c->f08);
                                        arg2->f15EC = 1;
                                    }
                                } else {
                                    if (local_54a->f2C < local_A8c->f0C) {
                                        local_A8c->f0C = local_54a->f2C;
                                    }
                                    if (local_54a->f2C > local_A8c->f10) {
                                        local_A8c->f10 = local_54a->f2C;
                                    }
                                    if (local_54a->f30 < local_A8c->f14) {
                                        local_A8c->f14 = local_54a->f30;
                                    }
                                    if (local_54a->f30 > local_A8c->f18) {
                                        local_A8c->f18 = local_54a->f30;
                                    }
                                }
                                if (local_54a->f34 < local_A8c->f0C) {
                                    local_A8c->f0C = local_54a->f34;
                                }
                                if (local_54a->f34 > local_A8c->f10) {
                                    local_A8c->f10 = local_54a->f34;
                                }
                                if (local_54a->f38 < local_A8c->f14) {
                                    local_A8c->f14 = local_54a->f38;
                                }
                                if (local_54a->f38 > local_A8c->f18) {
                                    local_A8c->f18 = local_54a->f38;
                                }
                                if (local_54a->f3C < local_A8c->f0C) {
                                    local_A8c->f0C = local_54a->f3C;
                                }
                                if (local_54a->f3C > local_A8c->f10) {
                                    local_A8c->f10 = local_54a->f3C;
                                }
                                if (local_54a->f40 < local_A8c->f14) {
                                    local_A8c->f14 = local_54a->f40;
                                }
                                if (local_54a->f40 > local_A8c->f18) {
                                    local_A8c->f18 = local_54a->f40;
                                }
                                if (*(int *)local_34a) {
                                    if (local_54a->f44 < local_A8c->f0C) {
                                        local_A8c->f0C = local_54a->f44;
                                    }
                                    if (local_54a->f44 > local_A8c->f10) {
                                        local_A8c->f10 = local_54a->f44;
                                    }
                                    if (local_54a->f48 < local_A8c->f14) {
                                        local_A8c->f14 = local_54a->f48;
                                    }
                                    if (local_54a->f48 > local_A8c->f18) {
                                        local_A8c->f18 = local_54a->f48;
                                    }
                                    local_A8c->f00 += 2;
                                } else {
                                    local_A8c->f00++;
                                }
                            } else {
                                OutputDebugStringA((int)"ERROR: LMD TEXTURE PALETTE INDEX \n");
                            }
                            if (arg0->f3C) {
                                local_A8c->f0C = 0.0f;
                                local_A8c->f14 = 0.0f;
                                local_A8c->f10 = (float)arg3->f14;
                                local_A8c->f18 = (float)arg3->f18;
                            }
                            local_A0p = 1;
                        }
                        local_54a++;
                        *(int *)&local_34a += 56;
                    }
                }
            }
        }
        if (!local_60d) {
            switch (arg2->f00) {
            case 0:
                func_00697EB6(local_18l);
                local_18l = 0;
                break;
            case 1:
            case 2:
                func_0069374A(0, local_5Cd, local_4C, local_44, local_8i, (int)local_20o, (int *)local_1C, local_18l);
            }
        }
    }
    func_0065F610((int)local_1C, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x5af);
    func_0065F610((int)local_8i, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x5b0);
    func_0065F610((int)local_4C, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x5b1);
    func_0065F610((int)local_5Cd, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x5b2);
    if (local_60d) {
        func_00697EB6(local_18l);
        local_18l = 0;
    } else {
        func_005E433D(local_18l);
    }
    return local_18l;
}

/* @draft 0x005E68FE ff7 func_005E68FE */
void func_005E68FE(int arg0, S_005E68FE_C *arg1, S_00695D52_18 *arg2, S_00428FFC_mC *arg3, S_00428FFC_mC *arg4)
{
    int local_120n;
    float local_11Cb;
    float local_118k;
    int local_114;
    int local_110m;
    int local_10Cm[50];
    int local_44e;
    int local_40g;
    int local_3Cg;
    int local_38c;
    int local_34e;
    S_00428FFC_mC *local_30b;
    int local_2Cf;
    int local_28c;
    int local_24p;
    int local_20a;
    int local_1Cd;
    int local_18n;
    int local_14o;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_28c = 0;
    local_2Cf = 0;
    local_10o = 0;
    local_44e = 0;
    local_34e = 0;
    arg2->f34 = 1;
    func_005E4280(arg0, arg4, (int)local_10Cm);
    if (arg2 && arg3->f1614) {
        arg2->f30 = arg3->f1614->f50;
        local_110m = arg2->f0C->f04;
        local_114 = arg2->f0C->f06;
    }
    local_Ck = func_005E429B(arg1->f04);
    local_14o = func_005E42A9(arg1->f04);
    if (arg1->f04) {
        local_3Cg = local_Ck - arg2->f08->f04;
        if (!local_3Cg) {
        } else if (0) {
            OutputDebugStringA((int)"LMD: CLUT DELTA X IS NOT ZERO \n");
        }
        if (arg2->f08->f06 == arg3->f15F4) {
            local_34e = local_14o - arg2->f08->f06;
        } else {
            local_34e = local_14o - arg3->f15F4;
            local_34e = local_14o - arg2->f08->f06;
            if (0) {
                OutputDebugStringA((int)"LMD: LMD MINIMUM CLUT Y != TIM CLUT Y \n");
            }
        }
        if (local_34e < 0) {
            if (0) {
                OutputDebugStringA((int)"LMD: LMD PALETTE INDEX < 0 \n");
            }
            local_34e = 0;
        }
    } else {
        if (0) {
            OutputDebugStringA((int)"LMD: CLUT ID IS ZERO \n");
        }
        local_34e = 0;
    }
    local_24p = func_005E42B4(arg1->f08);
    local_1Cd = func_005E42C2(arg1->f08);
    local_20a = local_24p - arg2->f0C->f04;
    if (!local_20a) {
    } else {
        arg2->f0C->f04 = local_24p;
        local_20a = 0;
    }
    local_18n = local_1Cd - arg2->f0C->f06;
    if (!local_18n) {
    } else {
        arg2->f0C->f06 = local_1Cd;
        local_18n = 0;
    }
    local_40g = func_005E42E0(func_005E42D0(arg1->f08));
    arg1->f24 = arg0;
    arg1->f28 = arg1->f0C;
    arg1->f2C = arg1->f14;
    local_11Cb = arg1->f10 - arg1->f0C;
    local_118k = arg1->f18 - arg1->f14;
    arg1->f1C = *(int *)&local_11Cb;
    arg1->f20 = *(int *)&local_118k;
    if (func_0068E940((int)local_11Cb)) {
        arg1->f30 = local_11Cb;
    } else {
        arg1->f30 = (float)func_0068E970((int)local_11Cb);
    }
    if (func_0068E940((int)local_118k)) {
        arg1->f34 = local_118k;
    } else {
        arg1->f34 = (float)func_0068E970((int)local_118k);
    }
    local_8i = 0;
    local_4i = 0;
    local_38c = 0;
    switch (func_005E42D0(arg1->f08)) {
    case 0:
        local_38c = 64;
        break;
    case 1:
        local_38c = 128;
        break;
    case 2:
        local_38c = 256;
    }
    if (arg3->f1600 == arg2->f0C->f04) {
    } else {
        local_20a = local_24p - arg3->f1600;
        if (0) {
            OutputDebugStringA((int)"LMD: TEXTURE PAGE MINIMUM X != TIM TEXTURE PAGE MINIMUM X \n");
        }
    }
    if (arg3->f1604 == arg2->f0C->f06) {
    } else {
        local_18n = local_1Cd - arg3->f1604;
        if (0) {
            OutputDebugStringA((int)"LMD: TEXTURE PAGE MINIMUM Y != TIM TEXTURE PAGE MINIMUM Y \n");
        }
    }
    local_8i = local_20a / local_38c;
    local_4i = local_18n / 256;
    local_28c = (int)((float)local_8i * 256.0f + arg1->f28);
    local_2Cf = (int)((float)local_4i * 256.0f + arg1->f2C);
    local_10o = (int)local_11Cb;
    local_44e = (int)local_118k;
    if (local_28c > arg2->f14) {
        local_28c = 0;
    }
    if (local_2Cf > arg2->f18) {
        local_2Cf = 0;
    }
    switch (func_005E42D0(arg1->f08)) {
    case 0:
        local_120n = local_28c & 3;
        if (local_120n) {
            local_28c -= local_120n;
            local_10o += local_120n;
        }
        local_120n = local_10o & 3;
        if (local_120n) {
            local_10o += 4 - local_120n;
        }
        break;
    case 1:
        local_120n = local_28c & 1;
        if (local_120n) {
            local_28c -= local_120n;
            local_10o += local_120n;
        }
        local_120n = local_10o & 1;
        if (local_120n) {
            local_10o += 2 - local_120n;
        }
    }
    arg1->f28 = (float)local_28c;
    arg1->f2C = (float)local_2Cf;
    if (func_0068E940(local_10o)) {
        arg1->f30 = (float)local_10o;
    } else {
        arg1->f30 = (float)func_0068E970(local_10o);
    }
    if (func_0068E940(local_44e)) {
        arg1->f34 = (float)local_44e;
    } else {
        arg1->f34 = (float)func_0068E970(local_44e);
    }
    arg2->f38 = 1;
    arg2->f3C = local_34e;
    local_30b = func_00695D52(local_28c, local_2Cf, local_10o, local_44e, arg2, (S_00428FFC_mC *)(int)local_10Cm);
    if (local_30b) {
        local_30b->fCC = 1;
        func_00687798((S_00428FFC_mC *)(int)local_10Cm, local_30b);
        func_00687306(local_30b);
    }
    if (arg2) {
        arg2->f0C->f04 = local_110m;
        arg2->f0C->f06 = local_114;
    }
}

/* @draft 0x005E6F5B ff7 func_005E6F5B */
void func_005E6F5B(S_00428FFC_mC *arg0, S_00695D52_18 *arg1)
{
    int local_D4p;
    int local_D0;
    int local_CCl[50];
    S_005E68FE_C *local_4i;

    local_D0 = func_0069984D((S_00428FFC_mC *)*(int *)((char *)arg0 + 8));
    if (0) {
        sprintf((int)local_CCl, (int)"LMD: FILE %s \n", *(int *)((char *)arg0 + 4));
        OutputDebugStringA((int)local_CCl);
        sprintf((int)local_CCl, (int)D_008F5EF8, arg0->f15F0, arg0->f15F8, arg0->f15F4, arg0->f15FC, arg0->f1600, arg0->f1608, arg0->f1604, arg0->f160C);
        OutputDebugStringA((int)local_CCl);
    }
    for (local_D4p = 0; local_D4p < local_D0; local_D4p++) {
        local_4i = (S_005E68FE_C *)((int)arg0 + local_D4p * 56 + 12);
        if (arg0->f1610 && (!local_D4p && (local_4i->f10 - local_4i->f0C > 128.0f && local_4i->f18 - local_4i->f14 > 128.0f))) {
            local_4i->f0C = 0.0f;
            local_4i->f10 = 255.0f;
            local_4i->f14 = 0.0f;
            local_4i->f18 = 255.0f;
        }
        if (0) {
            sprintf((int)local_CCl, (int)D_008F5F2C, local_D4p, local_4i->f00, local_4i->f0C, local_4i->f10, local_4i->f14, local_4i->f18, func_005E429B(local_4i->f04), func_005E42A9(local_4i->f04), local_4i->f08, local_4i->f08, func_005E42B4(local_4i->f08), func_005E42C2(local_4i->f08), func_005E42D0(local_4i->f08));
            OutputDebugStringA((int)local_CCl);
        }
        func_005E68FE(local_D4p, local_4i, arg1, arg0, (S_00428FFC_mC *)*(int *)((char *)arg0 + 4));
    }
}

/* @draft 0x005E71BC ff7 func_005E71BC */
void func_005E71BC(void)
{
    S_00698728_mCC *local_60j;
    S_00428FFC_mC *local_5Ck;
    int local_58f[17];
    int local_14e;
    S_005F42BB_m4 *local_10c;
    S_00695761_mD0 *local_Ch;
    S_00428FFC_mC *local_8g;
    S_005DFD30_8 *local_4i;

    local_4i = (S_005DFD30_8 *)(int)local_58f;
    func_005DFD30(local_4i);
    local_Ch = 0;
    local_5Ck = (S_00428FFC_mC *)"SWORD.LMD";
    local_10c = func_0067DF89((int *)(int)&local_14e, (char *)local_5Ck);
    if (local_10c) {
        local_8g = func_005E43A8(2, (int)local_Ch);
        if (local_8g) {
            local_60j = func_005E444F(local_4i, (int *)local_10c, (S_005E444F_10 *)local_8g, local_Ch);
            if (local_60j) {
                func_005E433D(local_60j);
                func_00697EB6(local_60j);
            }
            func_005E4378(local_8g);
        }
        func_0065F610((int)local_10c, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x784);
    }
}

/* @draft 0x005E7271 ff7 func_005E7271 */
void func_005E7271(int arg0, S_00428FFC_mC *arg1, int arg2)
{
    func_0067E26A(80, arg0, arg1, arg2);
}

/* @draft 0x005E728C ff7 func_005E728C */
void func_005E728C(int arg0, S_00428FFC_mC *arg1, int arg2)
{
    func_0067E26A(87, arg0, arg1, arg2);
}

/* @draft 0x005E72A7 ff7 func_005E72A7 */
S_00428FFC_mC *func_005E72A7(S_005DFD30_8 *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00673C7E_8 *arg3, S_00428FFC_mC *arg4, int arg5)
{
    int local_FCe[3];
    int local_F0o;
    int local_ECc;
    S_00428FFC_mC *local_E8n;
    int local_E4k[50];
    int local_1Ch;
    int local_18c;
    S_00428FFC_mC *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_00428FFC_mC *local_4i;

    local_8h = 1;
    local_4i = func_0065FA29(1, 36, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7a0);
    if (local_4i) {
        arg0->f38 = arg1;
        *(int *)((char *)local_4i + 12) = (int)arg1;
        if (*(int *)((char *)local_4i + 12) > 0) {
            *(int *)((char *)local_4i + 16) = (int)func_0065FA29(*(int *)((char *)local_4i + 12), 4, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7ac);
            *(int *)((char *)local_4i + 20) = (int)func_0065FA29(*(int *)((char *)local_4i + 12), 4, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7ad);
            *(int *)((char *)local_4i + 24) = (int)func_0065FA29(*(int *)((char *)local_4i + 12), 4, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7ae);
            if (*(int *)((char *)local_4i + 16) && (*(int *)((char *)local_4i + 20) && *(int *)((char *)local_4i + 24))) {
                local_10a = arg3->f08;
                arg3->f08 = 0;
                for (local_Cj = 0; local_Cj < *(int *)((char *)local_4i + 12); local_Cj++) {
                    func_005E4280(local_Cj, arg2, (int)local_E4k);
                    arg3->f00 |= 0x200;
                    *(Block12 *)&local_F0o = *(Block12 *)func_00692E04((int)local_FCe, arg3, (S_00428FFC_mC *)(int)local_E4k);
                    local_1Ch = local_F0o;
                    local_18c = local_ECc;
                    local_14p = local_E8n;
                    if (!local_1Ch) {
                        *(int *)((char *)*(int *)((char *)local_4i + 24) + local_Cj * 4) = (int)local_14p;
                    }
                }
                arg3->f08 = local_10a;
            }
        }
        local_4i->f1C = 1e-45f;
        local_4i->f20 = func_0065FA29(*(int *)((char *)local_4i + 28), 4, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7ce);
        if (local_4i->f20) {
            *(int *)local_4i->f20 = (int)arg4;
            local_8h = 0;
        }
    }
    if (local_8h) {
        func_0065F610((int)local_4i, "C:\\FF7\\src\\battle\\battle3d\\lmd.cpp", 0x7d8);
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x005E74BD ff7 func_005E74BD */
S_00428FFC_mC *func_005E74BD(S_005DFD30_8 *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3, S_00695761_mD0 *arg4, S_00673C7E_8 *arg5, int arg6, S_0040AA70_m8 *arg7)
{
    S_00428FFC_mC *local_8a;
    S_00428FFC_mC *local_4i;

    local_8a = 0;
    local_4i = func_005E72A7(arg0, arg1, arg2, arg5, arg3, (int)arg4);
    if (local_4i) {
        local_8a = func_00673E21(local_4i, arg5, arg2, arg7);
    }
    return local_8a;
}

/* @draft 0x005E7515 ff7 func_005E7515 */
S_00428FFC_mC *func_005E7515(S_005DFD30_8 *arg0, int *arg1, S_00695761_mD0 *arg2, S_00673C7E_8 *arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5)
{
    int local_D0o[50];
    S_00428FFC_mC *local_8;
    S_00698728_mCC *local_4i;

    local_8 = 0;
    local_4i = func_005E444F(arg0, arg1, (S_005E444F_10 *)arg4, arg2);
    if (local_4i) {
        if (arg0->f28) {
            if (arg0->f30) {
                func_005E728C(arg0->f34, arg5, (int)local_D0o);
            } else {
                func_005E7271(arg0->f34, arg5, (int)local_D0o);
            }
            func_00698D11((S_00428FFC_mC *)(int)local_D0o, local_4i);
        }
        local_8 = func_005E74BD(arg0, (S_00428FFC_mC *)func_0069984D((S_00428FFC_mC *)*(int *)((char *)arg4 + 8)), arg5, (S_00428FFC_mC *)local_4i, arg2, arg3, (int)arg4, func_00675C8B());
    }
    return local_8;
}
