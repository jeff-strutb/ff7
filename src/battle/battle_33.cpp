#include "game.h"

/* @draft 0x005D19A0 ff7 func_005D19A0 */
int func_005D19A0(int arg0, S_005D19A0_C *arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    S_005D19A0_m4 *local_4i;

    local_8e = 0;
    local_Cd = 0;
    local_4i = arg1->f34;
    for (local_10i = 0; local_10i < arg1->f10; local_10i++) {
        if (local_4i->f14) {
            if (local_4i->f10 == arg0) {
                local_8e = local_4i->f14->f84;
                break;
            }
            local_Cd++;
        }
        *(int *)&local_4i += 100;
    }
    return local_8e;
}

/* @draft 0x005D1A1A ff7 func_005D1A1A */
S_00428FFC_mC *func_005D1A1A(int arg0, S_00428FFC_mC *arg1)
{
    int local_10i;
    int local_Cd;
    S_00428FFC_mC *local_8e;
    S_00428FFC_mC *local_4i;

    local_Cd = 0;
    local_4i = 0;
    local_8e = arg1->f34;
    for (local_10i = 0; local_10i < *(int *)((char *)arg1 + 16); local_10i++) {
        if (*(int *)((char *)local_8e + 20)) {
            if (*(int *)((char *)local_8e + 16) == arg0) {
                local_4i = local_8e;
                break;
            }
            local_Cd++;
        }
        *(int *)&local_8e += 100;
    }
    return local_4i;
}

/* @draft 0x005D1A8B ff7 func_005D1A8B */
void func_005D1A8B(int arg0, int arg1, int arg2)
{
    D_00BF80B0 = arg0;
    D_00BF80BC = arg1;
    D_00BF80C8 = arg2;
    D_00BF80CC = 1;
}

/* @draft 0x005D1AB4 ff7 func_005D1AB4 */
void func_005D1AB4(int arg0, int arg1)
{
    D_00BF80D4 = arg0;
    D_00BF80B8 = arg1;
    D_00BF80D0 = 1;
}

/* @draft 0x005D1AD4 ff7 func_005D1AD4 */
void func_005D1AD4(int arg0, int arg1)
{
    D_00BF80C0 = arg0;
    D_00BF80C4 = arg1;
}

/* @draft 0x005D1AEA ff7 func_005D1AEA */
void func_005D1AEA(S_00428FFC_mC *arg0)
{
    if (arg0 && *(int *)((char *)arg0 + 12)) {
        D_00BF80B4 = (S_00428FFC_mC *)*(int *)((char *)arg0 + 12);
        D_00BF80D8 = 1;
    }
}

/* @draft 0x005D1B14 ff7 func_005D1B14 */
S_0044246C_m50 *func_005D1B14(S_005D1B14_8 *arg0, int arg1, int arg2, S_0044246C_m50 *arg3)
{
    int local_40j;
    S_005D1B14_m3C *local_3Cn;
    float local_38g;
    float local_34i;
    int local_30f;
    S_00428FFC_mC *local_2Cj;
    S_005D1B14_m28 *local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18p;
    S_00663133_8 *local_14a;
    S_00428FFC_mC *local_10n;
    S_0040AA70_m8 *local_Cj;
    S_00428FFC_mC *local_8h;
    P_00824EA0 *local_4i;

    if (!func_0066BE2F()) {
        D_00BF80CC = 0;
        D_00BF80D0 = 0;
        D_00BF80C0 = 0;
        D_00BF80D8 = 0;
        return arg3;
    }
    local_4i = arg0->f00;
    if (local_4i && local_4i->f04) {
        local_14a = func_00660ACD();
        local_Cj = func_00675C8B();
        local_8h = local_4i->f04;
        local_10n = func_0068DF60((S_0068DF60_8 *)((int)local_8h + 20), (S_0068DF60_C *)*(int *)((char *)local_8h + 40));
        if (local_10n) {
            local_10n->f04 = 1e-45f;
            local_24e = 0;
            local_2Cj = func_005D1A1A(local_24e, local_8h);
            local_28 = (S_005D1B14_m28 *)((int)local_10n + 76);
            if (arg0->f04 & 0x80) {
                local_1Cf = func_004292B3(arg0->f0A);
            } else if (arg0->f0A < 128) {
                local_1Cf = arg0->f0A * 2;
            } else {
                local_1Cf = 255;
            }
            local_40j = func_00660ADA();
            local_20b = local_40j;
            if (local_Cj->fA60 == 1) {
                local_30f = local_20b & 0xffffff;
                if (arg0->f04 & 0x10) {
                    if (local_30f) {
                        func_0068B6D5(11, (S_0043033C_m14 *)local_28);
                    } else {
                        func_0068B6D5(12, (S_0043033C_m14 *)local_28);
                    }
                } else if (local_30f) {
                    if (local_1Cf == 255) {
                        func_0068B6D5(12, (S_0043033C_m14 *)local_28);
                    } else {
                        func_0068B6D5(13, (S_0043033C_m14 *)local_28);
                    }
                } else {
                    func_0068B6D5(12, (S_0043033C_m14 *)local_28);
                }
                local_28->f08 = local_20b;
                *(u8 *)((char *)local_28 + 11) = local_1Cf;
            } else {
                if (local_20b == -0x1000000) {
                    func_0068B6D5(10, (S_0043033C_m14 *)local_28);
                } else {
                    func_0068B6D5(9, (S_0043033C_m14 *)local_28);
                }
                local_28->f08 = local_20b;
                *(u8 *)((char *)local_28 + 11) = local_1Cf;
            }
            local_18p = arg0->f0C & ~0x20;
            if (local_18p && local_18p < 2) {
                local_28->f05 = 1;
                local_2Cj = (S_00428FFC_mC *)*(int *)((char *)local_8h + local_18p * 4 + 156);
            }
            if (D_00BF80D8) {
                local_28->f05 = 1;
                local_2Cj = D_00BF80B4;
                D_00BF80D8 = 0;
            }
            if (arg0->f08) {
                local_28->f02 = 2;
                local_34i = (float)(*(u16 *)((char *)arg0 + 8) & 0xff);
                local_38g = (float)(*(u16 *)((char *)arg0 + 8) >> 8);
                local_28->f24 = local_34i * 0.00390625f;
                local_28->f28 = local_38g * 0.00390625f;
            } else {
                local_28->f02 = 1;
            }
            if (arg0->f0E) {
                local_28->f04 = 1;
                local_28->f2C = arg0->f0E >> 6;
            } else {
                local_28->f04 = 0;
                local_28->f2C = 0;
            }
            if (D_00BF80CC) {
                local_28->f06 = 1;
                local_28->f14 = D_00BF80B0;
                local_28->f18 = D_00BF80BC;
                local_28->f1C = D_00BF80C8;
                D_00BF80CC = 0;
            }
            if (D_00BF80D0) {
                local_28->f07 = D_00BF80D4;
                local_28->f20 = D_00BF80B8;
                D_00BF80D0 = 0;
            }
            if (D_00BF80C0) {
                local_28->f03 = D_00BF80C0;
                *(int *)((char *)local_28 + 40) = D_00BF80C4;
                D_00BF80C0 = 0;
            }
            local_28->f30 = local_2Cj;
            func_006612A9(local_14a, (S_006612A9_C *)((int)local_10n + 12));
            if (arg0->f04 & 7) {
                local_3Cn = (S_005D1B14_m3C *)((int)local_10n + 12);
                if (arg0->f04 & 1) {
                    local_3Cn->f00 = -local_3Cn->f00;
                    local_3Cn->f04 = -local_3Cn->f04;
                    local_3Cn->f08 = -local_3Cn->f08;
                }
                if (arg0->f04 & 2) {
                    local_3Cn->f10 = -local_3Cn->f10;
                    local_3Cn->f14 = -local_3Cn->f14;
                    local_3Cn->f18 = -local_3Cn->f18;
                }
                if (arg0->f04 & 4) {
                    local_3Cn->f20 = -local_3Cn->f20;
                    local_3Cn->f24 = -local_3Cn->f24;
                    local_3Cn->f28 = -local_3Cn->f28;
                }
            }
        }
    }
    return arg3;
}

/* WHAT IT DOES: Draws one frame of a sprite animation as textured quads.
 * HOW: Looks up the frame, clamping its number to the last one, and goes through its pieces. For each it
 *      finds the texture set, gets a quad, and writes position, colour and texture coordinates of the four
 *      corners, turned round where the piece asks for it. Each empty if (0) is a test the compiler left
 *      out: no code of it is left, only a gap in the order the registers are used.
 * Entry: the sprite record, two values that are not read, the packet pointer. Exit: the packet pointer as
 *      it came in. */
/* @implements 0x005D1F6B ff7 func_005D1F6B */
S_0044246C_m50 *func_005D1F6B(S_005D1F6B_8 *arg0, int arg1, int arg2, S_0044246C_m50 *arg3)
{
    S_00428FFC_mC *local_90h;
    S_005D1F6B_m8C *local_8Ck;
    int local_88i;
    int local_84i;
    float local_80g;
    S_00428FFC_mC *local_7Cj;
    float local_78g;
    int local_74h;
    float local_70h;
    int local_6Ch;
    float local_68e;
    int local_64f[1];
    S_00428FFC_mC *local_60f;
    int local_5Cf;
    float local_58c;
    float local_54d;
    int local_50d;
    float local_4Cg;
    float local_48a;
    float local_44a;
    float local_40c;
    float local_3Cf;
    float local_38;
    float local_34p;
    float local_30a;
    int local_2Cd;
    int local_28a;
    S_005D1F6B_m24 *local_24n;
    S_005D1F6B_m20 *local_20n;
    int local_1C;
    int local_18o;
    S_00428FFC_mC *local_14;
    S_0040AA70_m8 *local_10l;
    S_00663133_8 *local_Cl;
    P_00824EA0 *local_8i;
    P_00824EA0 *local_4i;

    if (!func_0066BE2F()) {
        return arg3;
    }
    local_Cl = func_00660ACD();
    local_4i = arg0->f00;
    local_8i = arg0->f04;
    if (local_4i && (local_8i && (local_8i->f0C && local_8i->f0C->f14))) {
        local_18o = arg0->f0C;
        local_1C = 0;
        if (local_18o & 0x8000) {
            local_1C = 1;
        }
        local_18o &= ~0x8000;
        if (local_18o >= local_4i->f00->f04) {
            local_18o = local_4i->f00->f04 - 1;
        }
        if (local_18o >= 0 && local_18o < local_4i->f00->f04) {
            local_10l = func_00675C8B();
            local_20n = (S_005D1F6B_m20 *)((int)local_4i->f04 + local_18o * 8);
            local_24n = local_20n->f04;
            for (local_28a = local_20n->f00->f02; local_28a > 0; local_28a--) {
                if ((int)local_4i->f0C > 1) {
                    local_8i = 0;
                    for (local_2Cd = 0; local_4i->f0C; local_2Cd++) {
                        if (local_24n->f0C == *(int *)((char *)local_4i + local_2Cd * 4 + 16)) {
                            local_8i = (P_00824EA0 *)*(int *)((char *)local_4i + local_2Cd * 4 + 32);
                            break;
                        }
                    }
                }
                local_14 = func_006715EB((S_00428FFC_mC *)local_8i);
                if (local_14) {
                    local_60f = 0;
                    local_50d = arg0->f08;
                    if (local_50d >= 128) {
                        local_50d = 255;
                    } else {
                        local_50d *= 2;
                    }
                    local_5Cf = arg0->f09;
                    if (local_5Cf >= 128) {
                        local_5Cf = 255;
                    } else {
                        local_5Cf *= 2;
                    }
                    local_6Ch = arg0->f0A;
                    if (local_6Ch >= 128) {
                        local_6Ch = 255;
                    } else {
                        local_6Ch *= 2;
                    }
                    *(u8 *)((char *)local_64f + 2) = local_50d;
                    *(u8 *)((char *)local_64f + 1) = local_5Cf;
                    *(u8 *)local_64f = local_6Ch;
                    *(u8 *)((char *)local_64f + 3) = local_8i->f14->f34->f5C;
                    local_58c = (float)(local_24n->f04 * 8);
                    local_40c = (float)(local_24n->f06 * 8);
                    local_3Cf = (float)((local_24n->f10 & 0xff) * 8);
                    local_78g = (float)((local_24n->f12 & 0xff) * 8);
                    local_48a = (float)local_24n->f08 * local_8i->f24 + local_8i->f24 / 2.0f;
                    local_4Cg = (float)local_24n->f0A * local_8i->f28 + local_8i->f28 / 2.0f;
                    local_54d = (float)((local_24n->f10 & 0xff) - 1);
                    local_34p = (float)((local_24n->f12 & 0xff) - 1);
                    local_44a = local_8i->f24 * local_54d;
                    local_38 = local_8i->f28 * local_34p;
                    local_74h = 0;
                    local_7Cj = (S_00428FFC_mC *)*(int *)((char *)local_14 + 8);
                    if (local_24n->f00 & 1) {
                        local_70h = local_48a;
                        local_68e = local_48a + local_44a;
                    } else {
                        local_68e = local_48a;
                        local_70h = local_48a + local_44a;
                    }
                    if (local_24n->f00 & 2) {
                        local_30a = local_4Cg;
                        local_80g = local_4Cg + local_38;
                    } else {
                        local_80g = local_4Cg;
                        local_30a = local_4Cg + local_38;
                    }
                    *(int *)((char *)local_7Cj + local_74h * 12 + 12) = *(int *)&local_58c;
                    *(int *)((char *)local_7Cj + local_74h * 12 + 16) = *(int *)&local_40c;
                    *(int *)((char *)local_7Cj + local_74h * 12 + 20) = (int)local_60f;
                    *(int *)((char *)local_7Cj + local_74h * 4 + 92) = local_64f[0];
                    *(int *)((char *)local_7Cj + local_74h * 8 + 60) = *(int *)&local_68e;
                    *(int *)((char *)local_7Cj + local_74h * 8 + 64) = *(int *)&local_80g;
                    local_74h++;
                    *(int *)((char *)local_7Cj + local_74h * 12 + 12) = *(int *)&local_58c;
                    *(float *)((char *)local_7Cj + local_74h * 12 + 16) = local_40c + local_78g;
                    *(int *)((char *)local_7Cj + local_74h * 12 + 20) = (int)local_60f;
                    *(int *)((char *)local_7Cj + local_74h * 4 + 92) = local_64f[0];
                    *(int *)((char *)local_7Cj + local_74h * 8 + 60) = *(int *)&local_68e;
                    *(int *)((char *)local_7Cj + local_74h * 8 + 64) = *(int *)&local_30a;
                    local_74h++;
                    *(float *)((char *)local_7Cj + local_74h * 12 + 12) = local_58c + local_3Cf;
                    *(int *)((char *)local_7Cj + local_74h * 12 + 16) = *(int *)&local_40c;
                    *(int *)((char *)local_7Cj + local_74h * 12 + 20) = (int)local_60f;
                    *(int *)((char *)local_7Cj + local_74h * 4 + 92) = local_64f[0];
                    *(int *)((char *)local_7Cj + local_74h * 8 + 60) = *(int *)&local_70h;
                    *(int *)((char *)local_7Cj + local_74h * 8 + 64) = *(int *)&local_80g;
                    local_74h++;
                    *(float *)((char *)local_7Cj + local_74h * 12 + 12) = local_58c + local_3Cf;
                    *(float *)((char *)local_7Cj + local_74h * 12 + 16) = local_40c + local_78g;
                    *(int *)((char *)local_7Cj + local_74h * 12 + 20) = (int)local_60f;
                    *(int *)((char *)local_7Cj + local_74h * 4 + 92) = local_64f[0];
                    *(int *)((char *)local_7Cj + local_74h * 8 + 60) = *(int *)&local_70h;
                    *(int *)((char *)local_7Cj + local_74h * 8 + 64) = *(int *)&local_30a;
                    if (local_1C) {
                        local_7Cj->f80 = (S_00428FFC_mC *)(arg0->f0E >> 6);
                    } else {
                        local_8Ck = local_8i->f0C->f14->f84;
                        local_84i = (local_24n->f0E & 0x3f) * 16;
                        local_88i = local_24n->f0E >> 6;
                        if (0) {
                            /* left out by the compiler */
                        }
                        if (0) {
                            /* left out by the compiler */
                        }
                        local_90h = (S_00428FFC_mC *)(local_88i - local_8Ck->fE0);
                        if ((int)local_90h < 0) {
                            local_90h = 0;
                        }
                        local_7Cj->f80 = local_90h;
                    }
                    func_006612A9(local_Cl, (S_006612A9_C *)((int)local_14 + 12));
                }
                local_24n++;
            }
        }
    }
    return arg3;
}

/* WHAT IT DOES: Draws one sprite as a textured quad.
 * HOW: Takes the texture page and the palette from the sprite record, gets a quad, and writes position,
 *      colour and texture coordinates of its four corners. Colours of 128 and more become 255, others are
 *      doubled. Each empty if (0) is a test the compiler left out: no code of it is left, only a gap in the
 *      order the registers are used.
 * Entry: the sprite record, two values that are not read, the packet pointer. Exit: the packet pointer as
 *      it came in. */
/* @implements 0x005D2532 ff7 func_005D2532 */
S_0044246C_m50 *func_005D2532(S_005D2532_8 *arg0, int arg1, int arg2, S_0044246C_m50 *arg3)
{
    S_005F42BB_m4 *local_78h;
    S_00428FFC_mC *local_74j;
    float local_70j;
    int local_6Cj;
    float local_68g;
    int local_64h;
    S_00428FFC_mC *local_60h;
    int local_5Ch[1];
    S_00428FFC_mC *local_58e;
    int local_54f;
    float local_50f;
    float local_4Cf;
    int local_48c;
    float local_44d;
    float local_40e;
    float local_3Ce;
    float local_38b;
    float local_34c;
    float local_30p;
    float local_2Cc;
    float local_28a;
    S_00428FFC_mC *local_24a;
    int local_20n;
    int local_1Ca;
    S_00663133_8 *local_18o;
    S_00428FFC_mC *local_14o;
    S_00428FFC_mC *local_10l;
    S_00428FFC_mC *local_Ck;
    int local_8i;
    int local_4i;

    if (!func_0066BE2F()) {
        return arg3;
    }
    local_10l = arg0->f10;
    if (local_10l) {
        local_24a = (S_00428FFC_mC *)*(int *)((char *)*(int *)((char *)*(int *)((char *)local_10l + 12) + 20) + 132);
        switch ((int)local_24a->f38) {
        case 4:
            local_8i = (arg0->f0C & 0x60) >> 5;
            local_4i = arg0->f0C & ~0x60;
            break;
        case 8:
            local_8i = (arg0->f0C & 0x180) >> 7;
            local_4i = arg0->f0C & ~0x180;
        }
        local_1Ca = (arg0->f0E & 0x3f) * 16;
        local_20n = arg0->f0E >> 6;
        if (0) {
            /* left out by the compiler */
        }
        if (0) {
            /* left out by the compiler */
        }
        local_14o = (S_00428FFC_mC *)(local_20n - (int)local_24a->fE0);
        if ((int)local_14o < 0) {
            local_14o = 0;
        }
        local_18o = func_00660ACD();
        local_Ck = func_006715EB(local_10l);
        if (local_Ck) {
            local_58e = 0;
            local_48c = arg0->f08;
            if (local_48c >= 128) {
                local_48c = 255;
            } else {
                local_48c *= 2;
            }
            local_54f = arg0->f09;
            if (local_54f >= 128) {
                local_54f = 255;
            } else {
                local_54f *= 2;
            }
            local_64h = arg0->f0A;
            if (local_64h >= 128) {
                local_64h = 255;
            } else {
                local_64h *= 2;
            }
            *(u8 *)((char *)local_5Ch + 2) = local_48c;
            *(u8 *)((char *)local_5Ch + 1) = local_54f;
            *(u8 *)local_5Ch = local_64h;
            *(u8 *)((char *)local_5Ch + 3) = *(u8 *)((char *)*(int *)((char *)*(int *)((char *)local_10l + 20) + 52) + 92);
            local_50f = (float)(arg0->f00 * 8);
            local_38b = (float)(arg0->f02 * 8);
            local_34c = (float)((arg0->f06 & 0xff) * 8);
            local_70j = (float)((arg0->f07 & 0xff) * 8);
            local_40e = (float)arg0->f04 * local_10l->f24 + local_10l->f24 / 2.0f;
            local_44d = (float)arg0->f05 * local_10l->f28 + local_10l->f28 / 2.0f;
            local_4Cf = (float)(arg0->f06 - 1);
            local_2Cc = (float)(arg0->f07 - 1);
            local_3Ce = local_10l->f24 * local_4Cf;
            local_30p = local_10l->f28 * local_2Cc;
            local_6Cj = 0;
            local_74j = (S_00428FFC_mC *)*(int *)((char *)local_Ck + 8);
            local_60h = (S_00428FFC_mC *)*(int *)&local_40e;
            local_68g = local_40e + local_3Ce;
            local_78h = (S_005F42BB_m4 *)*(int *)&local_44d;
            local_28a = local_44d + local_30p;
            *(int *)((char *)local_74j + local_6Cj * 12 + 12) = *(int *)&local_50f;
            *(int *)((char *)local_74j + local_6Cj * 12 + 16) = *(int *)&local_38b;
            *(int *)((char *)local_74j + local_6Cj * 12 + 20) = (int)local_58e;
            *(int *)((char *)local_74j + local_6Cj * 4 + 92) = local_5Ch[0];
            *(int *)((char *)local_74j + local_6Cj * 8 + 60) = (int)local_60h;
            *(int *)((char *)local_74j + local_6Cj * 8 + 64) = (int)local_78h;
            local_6Cj++;
            *(int *)((char *)local_74j + local_6Cj * 12 + 12) = *(int *)&local_50f;
            *(float *)((char *)local_74j + local_6Cj * 12 + 16) = local_38b + local_70j;
            *(int *)((char *)local_74j + local_6Cj * 12 + 20) = (int)local_58e;
            *(int *)((char *)local_74j + local_6Cj * 4 + 92) = local_5Ch[0];
            *(int *)((char *)local_74j + local_6Cj * 8 + 60) = (int)local_60h;
            *(int *)((char *)local_74j + local_6Cj * 8 + 64) = *(int *)&local_28a;
            local_6Cj++;
            *(float *)((char *)local_74j + local_6Cj * 12 + 12) = local_50f + local_34c;
            *(int *)((char *)local_74j + local_6Cj * 12 + 16) = *(int *)&local_38b;
            *(int *)((char *)local_74j + local_6Cj * 12 + 20) = (int)local_58e;
            *(int *)((char *)local_74j + local_6Cj * 4 + 92) = local_5Ch[0];
            *(int *)((char *)local_74j + local_6Cj * 8 + 60) = *(int *)&local_68g;
            *(int *)((char *)local_74j + local_6Cj * 8 + 64) = (int)local_78h;
            local_6Cj++;
            *(float *)((char *)local_74j + local_6Cj * 12 + 12) = local_50f + local_34c;
            *(float *)((char *)local_74j + local_6Cj * 12 + 16) = local_38b + local_70j;
            *(int *)((char *)local_74j + local_6Cj * 12 + 20) = (int)local_58e;
            *(int *)((char *)local_74j + local_6Cj * 4 + 92) = local_5Ch[0];
            *(int *)((char *)local_74j + local_6Cj * 8 + 60) = *(int *)&local_68g;
            *(int *)((char *)local_74j + local_6Cj * 8 + 64) = *(int *)&local_28a;
            local_74j->f80 = local_14o;
            func_006612A9(local_18o, (S_006612A9_C *)((int)local_Ck + 12));
        }
    }
    return arg3;
}
