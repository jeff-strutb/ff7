#include "game.h"

/* @draft 0x0067FEB0 ff7 func_0067FEB0 */
void func_0067FEB0(S_0040AA70_m8 *arg0)
{
    S_00428FFC_mC *local_18;
    S_00428FFC_mC *local_14g;
    S_00428FFC_mC *local_10e;
    S_0068577F_8 *local_Cg;
    int local_8g;
    S_00428FFC_mC *local_4i;

    local_Cg = (S_0068577F_8 *)D_00905708;
    for (local_8g = 0; local_8g < 1; local_8g++) {
        local_14g = func_0067712B();
        local_4i = local_14g;
        local_10e = local_4i;
        if (local_10e) {
            func_0068577F(local_Cg, (S_006854F2_1C *)local_10e);
            func_00677204(local_4i, arg0);
        }
        local_Cg++;
    }
    local_18 = func_0067712B();
    local_4i = local_18;
    local_10e = local_4i;
    if (local_10e) {
        *(Block128 *)local_4i = *(Block128 *)((char *)arg0 + 0x79c);
        func_00677204(local_4i, arg0);
    }
}

/* @draft 0x0067FF5F ff7 func_0067FF5F */
void func_0067FF5F(S_0067FF5F_8 *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        func_0065FBC2(36, (int)arg0);
        arg0->f00 = arg1->f954;
        arg0->f04 = arg1->f958;
        arg0->f08 = 1;
        arg0->f0C = 2;
        arg0->f10 = 1;
        arg0->f14 = 4;
        arg0->f18 = (S_00428FFC_mC *)-1;
        arg0->f1C = 0x4b800000;
        arg0->f20 = (S_00428FFC_mC *)0x800;
    }
}

/* WHAT IT DOES: Sets up the state of the software renderer and its tables.
 * HOW: The rounding is hand-written assembly in the original. Clears the record and sets its
 *      modes, then fills the tables: the numbers 0 to 640 as floats and 1 divided by them, a third
 *      of the numbers below 768, the 16 bit colours in the form of the picture, and for every
 *      shade and every value of a byte the product of the two as parts of 255. Black without
 *      transparency is worked out last.
 * Entry: the state and the graphics state.
 * Exit: nothing; the state is filled. */
/* @draft 0x0067FFDB ff7 func_0067FFDB */
void func_0067FFDB(int state, int graphics)
{
    union { u8 part[4]; int word; } black;
    int color;
    int scaled;
    int shade;
    int value;
    float product;
    float factor;
    int i;

    func_0065FBC2(0x548c4, state);
    *(int *)state = 2;
    *(int *)(state + 4) = 0;
    *(int *)(state + 8) = 1;
    *(int *)(state + 12) = 1;
    *(int *)(state + 16) = 2;
    *(int *)(state + 20) = 0;
    *(int *)(state + 24) = 0;
    *(int *)(state + 28) = 2;
    *(int *)(state + 32) = 1;
    *(int *)(state + 40) = 2;
    *(int *)(state + 44) = 0;
    *(int *)(state + 48) = 0;
    *(int *)(state + 56) = 1;
    *(int *)(state + 60) = 0;
    *(int *)(state + 64) = 0;
    for (i = 0; i <= 640; i++) {
        *(float *)(state + i * 4 + 0x27b8) = (float)i;
        if (i > 0) {
            *(float *)(state + i * 4 + 0x31bc) = 1.0f / (float)i;
        }
    }
    for (i = 0; i < 768; i++) {
        *(u8 *)(state + i + 0x45c4) = (u8)(i / 3);
    }
    *(int *)(state + 384) = (int)func_006A4444;
    for (i = 0; i < 0x10000; i++) {
        color = func_00685BA4(i, (S_006854F2_1C *)(graphics + 0x79c));
        *(int *)(state + i * 4 + 0x48c4) = color;
    }
    for (shade = 0; shade < 256; shade++) {
        factor = (float)shade / 255.0f;
        for (value = 0; value < 256; value++) {
            product = (float)value / 255.0f * factor * 255.0f;
            scaled = func_006B2510(product);
            *(u8 *)(state + (shade << 8) + value + 0x448c4) = (u8)scaled;
        }
    }
    black.part[2] = 0;
    black.part[1] = 0;
    black.part[0] = 0;
    black.part[3] = 0xff;
    *(int *)(state + 240) = func_006859E1(black.word, (S_0040AA70_m8 *)graphics);
}

/* @draft 0x00680203 ff7 func_00680203 */
void func_00680203(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_006A4B20(arg0->f548FC);
        func_0065F610((int)arg0->f54A64, D_00905788, 194);
        func_0065F610((int)arg0->f54A68, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 195);
        func_0065F610((int)arg0->f54A6C, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 196);
        func_0065F610((int)arg0->f54A70, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 197);
        if (*(int *)((char *)arg0 + 16)) {
            func_0065F610((int)arg0->f30, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 201);
            arg0->f30 = 0;
            arg0->f2C = 0.0f;
        } else {
            func_0065F610(*(int *)((char *)arg0 + 40), "C:\\lib\\src\\graphics\\sw\\sw.cpp", 207);
            arg0->f28 = 0.0f;
        }
        func_006A4880(arg0->f34);
        arg0->f34 = 0;
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 215);
    }
}

/* @draft 0x0068031E ff7 func_0068031E */
S_00428FFC_mC *func_0068031E(S_0067FF5F_8 *arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_10i;
    int local_Cd;
    S_00428FFC_mC *local_8e;
    int local_4i;

    local_4i = 0;
    local_8e = func_0065FA29(1, 0x54a74, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 227);
    if (local_8e) {
        *(Block36 *)local_8e = *(Block36 *)arg0;
        local_4i = 1;
        if (arg0->f10) {
            local_Cd = 0x1000;
            local_8e->f30 = func_0065FA29(local_Cd * 512, 1, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 242);
            *(int *)((char *)local_8e + 44) = (int)local_8e->f30 + local_Cd & ~(local_Cd - 1);
            *(int *)((char *)local_8e + 36) = local_Cd;
            *(int *)((char *)local_8e + 40) = *(int *)((char *)local_8e + 44) + 0x1000;
            local_8e->f54A60 = (S_006A6364_8 *)(*(int *)((char *)local_8e + 44) + 0xea0);
            local_8e->f54A60 = (S_006A6364_8 *)(arg1->fA44 + 0x8ea0);
            local_8e->f54A60->f15C = arg1->fA44 + 0x8ea0;
            if (local_4i) {
                local_10i = (S_00428FFC_mC *)(*(int *)((char *)local_8e + 44) + 0x1500);
                local_8e->f34 = func_006A4969((int)arg0->f00, (int)arg0->f04, arg0->f14, arg0->f18, (S_00428FFC_mC *)local_Cd, local_10i);
                if (local_8e->f34) {
                    *(int *)((char *)local_8e->f34 + 4) = (int)(4294967296.0 / local_8e->f1C);
                } else {
                    local_4i = 0;
                }
            }
        } else {
            if (arg0->f08) {
                *(int *)((char *)local_8e + 36) = (int)arg0->f00 * arg0->f0C;
                *(int *)((char *)local_8e + 40) = (int)func_0065FA29((int)arg0->f00 * (int)arg0->f04, arg0->f0C, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 282);
            }
            local_8e->f54A60 = (S_006A6364_8 *)((int)local_8e + 0x54900);
            if (local_4i) {
                local_8e->f34 = func_006A48BD((int)arg0->f00, (int)arg0->f04, arg0->f14, arg0->f18);
                if (local_8e->f34) {
                    *(int *)((char *)local_8e->f34 + 4) = (int)(4294967296.0 / local_8e->f1C);
                } else {
                    local_4i = 0;
                }
            }
        }
        func_0067FFDB((int)local_8e + 56, (int)arg1);
        local_8e->f1C0 = local_8e->f54A60;
        func_006A5720((int)local_8e + 456);
        func_006A5720((int)local_8e + 0x14bc);
        if (local_4i) {
            local_8e->f548FC = func_006A4B54(arg0->f20);
            if (local_8e->f548FC) {
                local_8e->f1C4 = local_8e->f548FC;
            } else {
                local_4i = 0;
            }
        }
    }
    if (!local_4i) {
        func_00680203(local_8e);
        local_8e = 0;
    }
    return local_8e;
}

/* @draft 0x006805F5 ff7 func_006805F5 */
void func_006805F5(S_0040AA70_m8 *arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_00666656(arg0);
    func_00680203(local_4i);
}

/* @draft 0x00680618 ff7 func_00680618 */
int func_00680618(S_0040AA70_m8 *arg0)
{
    int local_38g;
    int local_34g;
    S_00428FFC_mC *local_30e;
    S_0067FF5F_8 *local_2Cc;
    int local_28o;
    int local_24m[9];

    local_28o = 0;
    func_006AAB64();
    local_2Cc = (S_0067FF5F_8 *)(int)local_24m;
    func_0067FF5F(local_2Cc, arg0);
    local_30e = func_0068031E(local_2Cc, arg0);
    if (local_30e) {
        local_34g = (int)local_30e + 56;
        func_00666645(local_30e, arg0);
        func_0067FEB0(arg0);
        func_006A6364(local_30e->f54A60, arg0);
        func_006A6461(local_30e->f34, local_30e->f54A60);
        local_38g = 16;
        local_30e->f54A64 = (u16 *)((int (*)(int, int, int, int))func_0069B250)(0, 0x3fe00000, local_38g, (int)arg0 + 0x79c);
        local_30e->f54A68 = func_0069B383(local_38g, (S_00428FFC_mC *)((int)arg0 + 0x79c));
        local_30e->f54A6C = (u16 *)((int (*)(int, int, int, int))func_0069B250)(0, 0x3fd00000, local_38g, (int)arg0 + 0x79c);
        local_30e->f54A70 = (u16 *)((int (*)(int, int, int, int))func_0069B250)(0, 0x3fe80000, local_38g, (int)arg0 + 0x79c);
        local_30e->f54A60->f13C = local_30e->f54A64;
        local_30e->f54A60->f140 = local_30e->f54A68;
        local_28o = 1;
    }
    return local_28o;
}

/* WHAT IT DOES: clears the picture and the depth buffer of the software renderer.
 * HOW: The area is the viewport or the whole screen. A changed area makes the depth buffer count
 *      as not cleared. The picture is filled in memory when the renderer draws there. Otherwise
 *      the screen surface is filled by the device when it can, and by locking it and writing when
 *      it cannot. The depth buffer is cleared by func_006A4A26.
 * Entry: arg0 not 0 clears the picture, arg1 not 0 the depth buffer. arg2 not 0 keeps to the
 *      viewport. arg3 the graphics record.
 * Exit: the chosen buffers are cleared. */
/* @implements 0x00680787 ff7 func_00680787 */
void func_00680787(int arg0, int arg1, int arg2, S_0040AA70_m8 *arg3)
{
    S_006A4A26_18 *local_B4b;
    int local_B0c;
    int local_ACc;
    S_00680787_mA8 *local_A8p;
    int *local_A4a;
    int local_A0n[20];
    int local_50e;
    int unused_4Cc[4];
    int local_3Cg;
    int local_38c;
    int local_34e;
    int local_30b;
    int local_2Cf;
    S_00428FFC_mC *local_28c;
    int local_24p;
    S_00680787_m20 *local_20a;
    S_006A4A26_18 *local_1Cd;
    S_00428FFC_mC *local_18n;
    int local_14o;
    int local_10o;
    int local_Ck;
    S_00428FFC_mC *local_8i;
    S_0066003E_m8 *local_4i;

    local_8i = func_00666656(arg3);
    local_4i = func_0066667E(arg3);
    if (local_8i) {
        if (arg2) {
            local_Ck = (int)arg3->f848;
            local_14o = (int)arg3->f84C;
            local_10o = (int)arg3->f850;
            local_18n = arg3->f854;
        } else {
            local_Ck = 0;
            local_14o = 0;
            local_10o = (int)arg3->f954;
            local_18n = arg3->f958;
        }
        local_1Cd = (S_006A4A26_18 *)local_8i->f34;
        if (local_1Cd) {
            if (local_Ck != local_1Cd->f20 || (local_14o != local_1Cd->f24 || (local_10o != local_1Cd->f28 || (int)local_18n != (int)local_1Cd->f2C))) {
                local_1Cd->f00 = 0;
            }
            local_1Cd->f20 = local_Ck;
            local_1Cd->f24 = local_14o;
            local_1Cd->f28 = local_10o;
            local_1Cd->f2C = local_18n;
        }
        if (arg0) {
            if (*(int *)((char *)local_8i + 8)) {
                local_20a = (S_00680787_m20 *)((int)arg3 + 0x79c);
                if (local_20a->f2C == 2) {
                    local_24p = func_0069A5ED(local_4i->f24);
                } else {
                    local_24p = local_4i->f24;
                }
                local_28c = (S_00428FFC_mC *)*(int *)((char *)local_8i + 40);
                func_0069A4DF(local_24p, local_10o * *(int *)((char *)local_8i + 12), (int)local_18n, *(int *)((char *)local_8i + 36) - local_10o * *(int *)((char *)local_8i + 12), (int)local_28c + (local_Ck * *(int *)((char *)local_8i + 12) + local_14o * *(int *)((char *)local_8i + 36)));
            } else {
                local_2Cf = 1;
                if (arg3->f4C0 & 0x4000000) {
                    local_3Cg = local_Ck;
                    local_38c = local_14o;
                    local_34e = local_Ck + local_10o;
                    local_30b = local_14o + (int)local_18n;
                    func_0065FBC2(100, (int)local_A0n);
                    local_A0n[0] = 100;
                    local_50e = local_4i->f24;
                    local_A4a = func_00676FBB(1);
                    if (local_A4a) {
                        if (func_006646C9(((Com5_5 *)local_A4a)->m5((int)&local_3Cg, 0, 0, 0x600, (int)local_A0n), "C:\\lib\\src\\graphics\\sw\\sw.cpp", 517)) {
                            local_2Cf = 0;
                        } else {
                            local_2Cf = 1;
                        }
                    }
                }
                if (local_2Cf && func_00660010(1)) {
                    local_A8p = (S_00680787_mA8 *)((int)arg3 + 0x79c);
                    local_B0c = local_A8p->f0C;
                    if (local_A8p->f2C == 2) {
                        local_ACc = func_0069A5ED(local_4i->f24);
                    } else {
                        local_ACc = local_4i->f24;
                    }
                    func_0069A4DF(local_ACc, local_10o * local_A8p->f2C, (int)local_18n, local_A8p->f08 - local_10o * local_A8p->f2C, local_B0c + (local_Ck * local_A8p->f2C + local_14o * local_A8p->f08));
                    func_0066003E(1);
                }
            }
        }
        if (arg1) {
            local_B4b = (S_006A4A26_18 *)local_8i->f34;
            if (arg2) {
                func_006A4A26(local_Ck, local_14o, local_10o, local_18n, local_B4b);
            } else {
                func_006A4A26(local_Ck, local_14o, local_10o, local_18n, local_B4b);
            }
        }
    }
}

/* @draft 0x00680B0F ff7 func_00680B0F */
void func_00680B0F(S_0040AA70_m8 *arg0)
{
    func_00680787(1, 1, 1, arg0);
}

/* @draft 0x00680B26 ff7 func_00680B26 */
void func_00680B26(int arg0, int arg1, int arg2, int arg3, S_0040AA70_m8 *arg4)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_00666656(arg4);
    if (local_4i) {
        func_006A4BD9(local_4i->f548FC, arg4);
        func_006A5736((S_006A5736_8 *)((int)local_4i + 456), arg4);
        func_006A5736((S_006A5736_8 *)((int)local_4i + 0x14bc), arg4);
    }
}

/* @draft 0x00680B85 ff7 func_00680B85 */
void func_00680B85(S_0069A6B2_C *arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    local_4i = func_0066667E(arg1);
    func_0069A6B2((S_0069A6B2_8 *)((int)local_4i + 56), arg0);
    local_4i->f24 = func_006859E1(local_4i->f38, arg1);
}

/* @draft 0x00680BC8 ff7 func_00680BC8 */
int func_00680BC8(S_0069F5C2_8 *arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0 && func_0069F5C2(arg0)) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x00680BF7 ff7 func_00680BF7 */
int func_00680BF7(int arg0, int arg1, int arg2, int arg3, S_0069F135_14 *arg4, S_0069F60B_1C *arg5, int arg6)
{
    int local_4i;

    local_4i = 0;
    if (arg5 && func_0069F60B(arg0, arg1, arg2, arg3, arg4, arg5, arg6)) {
        if (arg4) {
            local_4i = 1;
        } else {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x00680C4D ff7 func_00680C4D */
void func_00680C4D(int arg0, int arg1, S_00680C4D_10 *arg2)
{
    if (arg2) {
        switch (arg0) {
        case 0:
            if (arg2->f14) {
                *(Block64 *)arg2->f14 = *(Block64 *)arg1;
            } else {
                arg2->f14 = arg1;
            }
            break;
        case 1:
            if (arg2->f18) {
                *(Block64 *)arg2->f18 = *(Block64 *)arg1;
            } else {
                arg2->f18 = arg1;
            }
            break;
        case 2:
            if (arg2->f1C) {
                *(Block64 *)arg2->f1C = *(Block64 *)arg1;
            } else {
                arg2->f1C = arg1;
            }
        }
    }
}

/* @draft 0x00680CED ff7 func_00680CED */
void func_00680CED(void)
{
}

/* @draft 0x00680CF2 ff7 func_00680CF2 */
S_00428FFC_mC *func_00680CF2(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_1Ck;
    S_00428FFC_mC *local_18f;
    S_00680CF2_m14 *local_14d;
    S_00428FFC_mC *local_10c;
    int local_Ch;
    int local_8g;
    S_0040AA70_m8 *local_4i;

    local_Ch = 1;
    local_4i = func_00675C8B();
    if (local_4i && arg2) {
        if (!arg0) {
            arg0 = func_00686D07();
        }
        if (arg0) {
            arg0->f84 = arg1;
            arg0->f80 = arg2;
            local_14d = (S_00680CF2_m14 *)((int)arg1 + 60);
            local_10c = arg2;
            if (local_14d->f10 == *(int *)((char *)local_10c + 16) && (local_14d->f14 == *(int *)((char *)local_10c + 20) && (local_14d->f18 == *(int *)((char *)local_10c + 24) && (local_14d->f28 == *(int *)((char *)local_10c + 40) && (local_14d->f2C == *(int *)((char *)local_10c + 44) && (local_14d->f40 == (int)local_10c->f40 && (local_14d->f44 == (int)local_10c->f44 && (local_14d->f48 == (int)local_10c->f48 && local_14d->f4C == (int)local_10c->f4C)))))))) {
                local_8g = 0;
            } else {
                local_8g = 1;
            }
            if (*(int *)((char *)arg2 + 16)) {
                local_18f = func_00686451((S_00428FFC_mC *)*(int *)((char *)arg2 + 40), arg1, arg0);
                if (local_18f) {
                    arg0->f8C = local_18f;
                    local_Ch = 0;
                } else {
                    local_Ch = 1;
                }
            } else {
                local_Ch = 0;
            }
            if (!local_Ch && local_8g) {
                local_1Ck = func_0065FA29(local_14d->f00 * local_14d->f04 * *(int *)((char *)local_10c + 44), 1, "C:\\lib\\src\\graphics\\sw\\sw.cpp", 806);
                if (local_1Ck) {
                    *(int *)((char *)local_10c + 8) = local_14d->f00 * *(int *)((char *)local_10c + 44);
                    func_006864C7((S_006864C7_8 *)arg1, local_10c, (S_006864C7_m20 *)local_1Ck);
                    arg1->fD8 = local_1Ck;
                } else {
                    local_Ch = 1;
                }
            }
            if (local_Ch) {
                func_00686C65((S_00686ACD_8 *)arg0);
                arg0 = 0;
            }
        }
    }
    return arg0;
}

/* @draft 0x00680ECE ff7 func_00680ECE */
void func_00680ECE(void)
{
}

/* @draft 0x00680ED3 ff7 func_00680ED3 */
int func_00680ED3(void)
{
    int local_4i;

    local_4i = (int)D_00905720;
    return local_4i;
}

/* @draft 0x00680EE5 ff7 func_00680EE5 */
void func_00680EE5(int arg0, u8 arg1, S_00680EE5_10 *arg2)
{
    u8 *local_4i;

    local_4i = arg2->f944;
    if (local_4i) {
        local_4i[arg0] = arg1;
    }
}

/* @draft 0x00680F0A ff7 func_00680F0A */
void func_00680F0A(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    func_00680F57(arg0, arg1);
}

/* @draft 0x00680F1F ff7 func_00680F1F */
void func_00680F1F(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    func_00680F57(arg0, arg1);
}

/* @draft 0x00680F34 ff7 func_00680F34 */
void func_00680F34(int arg0, S_00680F34_C *arg1)
{
    S_00680F34_m4 *local_4i;

    local_4i = arg1->f944;
    if (local_4i) {
        local_4i->f20 = arg0;
    }
}

/* WHAT IT DOES: takes the changes of a state block into the state of the software renderer.
 * HOW: The mask f0C says which states change and f08 which of them are on. Each bit goes to its
 *      byte in the state record; the texture, the blend mode and the shading have fields of their
 *      own. When the mask has only the bits of the texture, the blend mode and the shading a
 *      shorter way does the same. For the bit 0x20 the switch-off clears f06 and not f05.
 * Entry: arg0 the state block, it may be 0. arg1 the graphics record; f944 is the state.
 * Exit: the state holds the changes. */
/* @implements 0x00680F57 ff7 func_00680F57 */
void func_00680F57(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_24k;
    S_00428FFC_mC *local_20i;
    S_00428FFC_mC *local_1Cj;
    S_00428FFC_mC *local_18e;
    S_00428FFC_mC *local_14b;
    S_00428FFC_mC *local_10;
    int local_Ci;
    S_00680F57_m8 *local_8h;
    int local_4i;

    if (arg0) {
        local_4i = *(int *)((char *)arg0 + 12);
        local_8h = arg1->f944;
        if (local_4i & ~0x20402) {
            if (local_4i & 2) {
                local_18e = (S_00428FFC_mC *)*(int *)((char *)arg0 + 20);
                local_8h->f28 = local_18e;
                if (local_18e && *(int *)((char *)arg0 + 8) & 2) {
                    local_14b = local_18e->f84;
                    local_10 = local_18e->f8C;
                    if (local_10) {
                        if (*(int *)((char *)local_10 + 28)) {
                            if (*(u8 *)((char *)local_10->f20 + (int)local_18e->f88) & 1) {
                                local_Ci = 1;
                            } else {
                                local_Ci = 0;
                            }
                        } else if (*(int *)((char *)local_14b + 8)) {
                            local_Ci = 1;
                        } else {
                            local_Ci = 0;
                        }
                    } else if (*(int *)((char *)local_14b + 8)) {
                        local_Ci = 1;
                    } else {
                        local_Ci = 0;
                    }
                    local_8h->f08 = local_Ci;
                }
            }
            if (local_4i & 0x200) {
                if (*(int *)((char *)arg0 + 8) & 0x200) {
                    local_Ci = 1;
                } else {
                    local_Ci = 0;
                }
                local_8h->f09 = local_Ci;
            }
            if (local_4i & 8) {
                if (*(int *)((char *)arg0 + 8) & 8) {
                    local_Ci = 1;
                } else {
                    local_Ci = 0;
                }
                local_8h->f03 = local_Ci;
            }
            if (local_4i & 0x4000) {
                if (*(int *)((char *)arg0 + 8) & 0x4000) {
                    local_8h->f0E = 1;
                } else if (local_4i & 0x2000) {
                    if (*(int *)((char *)arg0 + 8) & 0x2000) {
                        local_8h->f0D = 1;
                    } else {
                        local_8h->f0D = 0;
                    }
                }
            } else if (local_4i & 0x2000) {
                if (*(int *)((char *)arg0 + 8) & 0x2000) {
                    local_8h->f0D = 1;
                } else {
                    local_8h->f0D = 0;
                }
            }
            if (local_4i & 0x8000) {
                if (*(int *)((char *)arg0 + 8) & 0x8000) {
                    local_Ci = 1;
                } else {
                    local_Ci = 0;
                }
                local_8h->f0F = local_Ci;
            }
            if (local_4i & 0x10000) {
                if (*(int *)((char *)arg0 + 8) & 0x10000) {
                    local_Ci = 1;
                } else {
                    local_Ci = 0;
                }
                local_8h->f10 = local_Ci;
            }
            if (local_4i & 0x100) {
                if (*(int *)((char *)arg0 + 8) & 0x100) {
                    local_Ci = 1;
                } else {
                    local_Ci = 0;
                }
                local_8h->f08 = local_Ci;
            }
            if (local_4i & 0x400) {
                if (*(int *)((char *)arg0 + 8) & 0x400) {
                    local_Ci = 1;
                } else {
                    local_Ci = 0;
                }
                if (local_Ci) {
                    if (arg1->f93C) {
                        local_8h->f20 = arg1->f940->f44;
                    } else {
                        local_8h->f20 = arg0->f44;
                    }
                } else {
                    local_8h->f20 = (S_00428FFC_mC *)4;
                }
            }
            if (local_4i & 0x20000) {
                if (*(int *)((char *)arg0 + 8) & 0x20000 && !arg1->f92C) {
                    if (*(int *)((char *)arg0 + 36) == 1) {
                        local_8h->f24 = 0;
                    } else {
                        local_8h->f24 = 1;
                    }
                } else {
                    local_8h->f24 = 0;
                }
            }
            if (0) {
                /* left out by the compiler */
            }
            if (local_4i & 0x20) {
                if (*(int *)((char *)arg0 + 8) & 0x20) {
                    local_8h->f05 = 1;
                } else {
                    local_8h->f06 = 0;
                }
            }
            if (local_4i & 0x40) {
                if (*(int *)((char *)arg0 + 8) & 0x40) {
                    local_8h->f06 = 1;
                } else {
                    local_8h->f06 = 0;
                }
            }
        } else {
            if (local_4i & ~0x20002) {
                if (local_4i & 0x400) {
                    if (*(int *)((char *)arg0 + 8) & 0x400) {
                        local_Ci = 1;
                    } else {
                        local_Ci = 0;
                    }
                    if (local_Ci) {
                        if (arg1->f93C) {
                            local_8h->f20 = arg1->f940->f44;
                        } else {
                            local_8h->f20 = arg0->f44;
                        }
                    } else {
                        local_8h->f20 = (S_00428FFC_mC *)4;
                    }
                } else {
                    local_8h->f20 = (S_00428FFC_mC *)4;
                }
            }
            if (local_4i & 2) {
                local_24k = (S_00428FFC_mC *)*(int *)((char *)arg0 + 20);
                local_8h->f28 = local_24k;
                if (local_24k && *(int *)((char *)arg0 + 8) & 2) {
                    local_20i = local_24k->f84;
                    local_1Cj = local_24k->f8C;
                    if (local_1Cj) {
                        if (*(int *)((char *)local_1Cj + 28)) {
                            if (*(u8 *)((char *)local_1Cj->f20 + (int)local_24k->f88) & 1) {
                                local_Ci = 1;
                            } else {
                                local_Ci = 0;
                            }
                        } else if (*(int *)((char *)local_20i + 8)) {
                            local_Ci = 1;
                        } else {
                            local_Ci = 0;
                        }
                    } else if (*(int *)((char *)local_20i + 8)) {
                        local_Ci = 1;
                    } else {
                        local_Ci = 0;
                    }
                    local_8h->f08 = local_Ci;
                }
            }
            if (local_4i & 0x20000) {
                if (*(int *)((char *)arg0 + 8) & 0x20000 && !arg1->f92C) {
                    if (*(int *)((char *)arg0 + 36) == 1) {
                        local_8h->f24 = 0;
                    } else {
                        local_8h->f24 = 1;
                    }
                } else {
                    local_8h->f24 = 0;
                }
            }
        }
    }
}

/* @draft 0x00681495 ff7 func_00681495 */
void func_00681495(S_00681495_8 *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0) {
        func_0068173D(arg0->f14, arg1);
    }
}

/* @draft 0x006814B3 ff7 func_006814B3 */
void func_006814B3(int arg0, S_0040AA70_m8 *arg1)
{
    arg1->f928 = arg0;
    switch (arg0) {
    case 0:
        arg1->f2EC->f00 = 1e-45f;
        arg1->f2F0->f00 = 0.0f;
        func_0066083E((int)arg1->f2EC, arg1);
        break;
    case 1:
        arg1->f2EC->f00 = 0.0f;
        arg1->f2F0->f00 = 1e-45f;
        func_0066083E((int)arg1->f2F0, arg1);
    }
}

/* @draft 0x00681545 ff7 func_00681545 */
int func_00681545(int arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_8a;
    int local_4i;

    local_4i = 0;
    if (!arg1->f81C) {
        local_8a = func_00666656(arg1);
        func_006814B3(arg0, arg1);
        local_4i = 1;
        arg1->f81C = 1;
        if (arg1->fA30) {
            if (*(int *)((char *)local_8a + 8)) {
            } else {
                if (func_00660010(1)) {
                } else {
                    local_4i = 0;
                }
            }
        }
        func_00666971(func_00675C8B());
        func_006A4C71((float)*(int *)local_8a->f34 * local_8a->f1C, (S_00428FFC_mC *)*(int *)((char *)local_8a + 28), local_8a->f548FC);
    }
    return local_4i;
}

/* @draft 0x00681603 ff7 func_00681603 */
void func_00681603(S_0040AA70_m8 *arg0)
{
    S_00428FFC_mC *local_4i;

    if (arg0->f81C) {
        if (arg0->fA30) {
            local_4i = func_00666656(arg0);
            if (*(int *)((char *)local_4i + 8)) {
            } else {
                func_0066003E(1);
            }
        }
        if (arg0->f794) {
            arg0->f794->fF0 = func_00666997(func_00675C8B());
        }
        arg0->f81C = 0;
    }
}

/* @draft 0x0068167D ff7 func_0068167D */
int func_0068167D(void)
{
    return 1;
}

/* @draft 0x00681687 ff7 func_00681687 */
int func_00681687(int arg0, int arg1, int *arg2, int arg3, S_00681687_18 *arg4)
{
    int *local_Cb;
    S_00428FFC_mC *local_8;
    int local_4i;

    local_4i = 0;
    if (arg4) {
        local_8 = func_00666656(func_00675C8B());
        if (local_8) {
            local_Cb = (int *)local_8->f54A64;
            func_006A192B(arg1, arg0, arg2, arg3, arg4->f34);
            func_006A198A(arg1, arg0, arg0, arg4->f34, local_Cb, arg4->f38);
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x00681710 ff7 func_00681710 */
void func_00681710(S_00428FFC_mC *arg0, S_0068D051_C *arg1)
{
    func_0068D051(arg0, arg1);
}

/* @draft 0x00681725 ff7 func_00681725 */
void func_00681725(int *arg0)
{
    int local_8a;
    int *local_4i;

    local_4i = arg0;
    local_8a = *local_4i;
}

/* @draft 0x0068173D ff7 func_0068173D */
void func_0068173D(S_0068173D_8 *arg0, S_0040AA70_m8 *arg1)
{
    S_0066118F_C *local_58i;
    S_0068A349_m50 *local_54j;
    S_0066585A_18 *local_50g;
    S_00428FFC_mC *local_4Cj;
    S_00428FFC_mC *local_48h;
    S_00428FFC_mC *local_44e;
    S_0068A349_m50 *local_40g;
    S_00428FFC_mC *local_3C;
    S_0068A349_m50 *local_38c;
    S_0068173D_m34 *local_34e;
    int local_30e;
    int local_2Ce;
    int local_28c;
    S_00428FFC_mC *local_24p;
    int local_20p;
    S_0068173D_m1C *local_1Cd;
    int local_18n;
    S_00428FFC_mC *local_14o;
    int local_10o;
    S_0068A349_m10 *local_Ck;
    S_00428FFC_mC *local_8i;
    int local_4i;

    local_4i = 0;
    if (arg0 && arg0->f00) {
        local_Ck = arg0->f40;
        local_1Cd = (S_0068173D_m1C *)((int)arg0 + 20);
        local_10o = 0;
        if (local_1Cd->f00) {
            local_10o = 1;
            if (*local_1Cd->f14 == local_1Cd->f0C) {
                local_18n = 1;
            } else {
                local_18n = 0;
            }
        }
        local_14o = 0;
        if (arg0->f2C) {
            local_14o = arg0->f34;
        }
        local_24p = 0;
        if (arg0->f30) {
            local_24p = arg0->f30->f6C;
        }
        for (local_20p = 0; local_20p < arg0->f10; local_20p++) {
            local_2Ce = 0;
            if (arg0->f38) {
                local_14o = (S_00428FFC_mC *)arg0->f3C[local_20p];
            }
            if (arg1->f91C && (local_14o && local_14o->f48)) {
                local_30e = 1;
            } else {
                local_30e = 0;
            }
            if (local_14o) {
                switch (arg1->f928) {
                case 0:
                    local_28c = !(*(int *)((char *)local_14o + 8) & 0x410);
                    if (local_30e) {
                    } else {
                        local_2Ce = !local_28c;
                    }
                    local_28c = 1;
                    break;
                case 1:
                    local_28c = 1;
                    break;
                case 3:
                    local_28c = 1;
                    break;
                default:
                    local_28c = 0;
                }
            } else {
                local_28c = 1;
            }
            if (local_28c) {
                if (local_2Ce) {
                } else {
                    func_00680F57(local_14o, arg1);
                }
                if (local_10o) {
                    if (local_18n) {
                        local_34e = local_1Cd->f10;
                        if (local_34e) {
                            switch (local_34e->f04) {
                            case 0:
                                do {
                                    if (local_2Ce) {
                                        local_38c = func_0069E1A5(arg1->f938);
                                        if (local_38c) {
                                            local_38c->f04 = local_20p;
                                            local_38c->f08 = arg0;
                                            local_38c->f0C = local_14o;
                                            if (arg0->f94) {
                                                *(Block68 *)((char *)local_38c + 92) = *(Block68 *)arg0->f9C;
                                            }
                                            switch (local_1Cd->f08) {
                                            case 0:
                                                local_38c->f10 = 0;
                                                local_38c->f54 = 0;
                                                break;
                                            case 1:
                                                local_38c->f10 = 0;
                                                local_38c->f54 = 1;
                                                local_38c->f58 = (int)local_34e + 12;
                                                break;
                                            case 2:
                                                local_38c->f10 = 1;
                                                func_0066C6AB((int)local_34e + 12, (int)arg1->f2FC, (int)local_38c + 20);
                                                func_0067B2FB((S_0067B2FB_8 *)((int)local_38c + 20));
                                                local_38c->f54 = 0;
                                                break;
                                            default:
                                                local_38c->f10 = 0;
                                                local_38c->f54 = 0;
                                            }
                                        }
                                    } else {
                                        switch (local_1Cd->f08) {
                                        case 0:
                                            local_3C = 0;
                                            break;
                                        case 1:
                                            local_3C = (S_00428FFC_mC *)((int)local_34e + 12);
                                            break;
                                        case 2:
                                            func_0066C6AB((int)local_34e + 12, (int)arg1->f2FC, (int)D_00905748);
                                            local_3C = (S_00428FFC_mC *)D_00905748;
                                            break;
                                        default:
                                            local_3C = 0;
                                        }
                                        if (arg0->f50) {
                                            local_8i = (S_00428FFC_mC *)arg0->f50[local_20p];
                                            if (local_8i) {
                                                if (local_30e) {
                                                    func_00665253(local_3C, 0, local_8i, (S_00428FFC_mC *)arg0, local_14o, local_24p, arg1);
                                                } else if (arg0->f04 && local_3C) {
                                                    func_006AAF34(local_3C, local_8i, arg0, (int)local_14o, local_24p, arg1);
                                                }
                                            }
                                        }
                                    }
                                } while ((local_34e = local_34e->f00) != 0);
                                break;
                            case 1:
                                do {
                                    if (local_2Ce) {
                                        local_40g = func_0069E1A5(arg1->f938);
                                        if (local_40g) {
                                            local_40g->f04 = local_20p;
                                            local_40g->f08 = arg0;
                                            local_40g->f0C = local_14o;
                                            if (arg0->f94) {
                                                *(Block68 *)((char *)local_40g + 92) = *(Block68 *)arg0->f9C;
                                            }
                                            switch (local_1Cd->f08) {
                                            case 0:
                                                local_40g->f10 = 0;
                                                local_40g->f54 = 0;
                                                break;
                                            case 1:
                                                local_40g->f10 = 0;
                                                local_40g->f54 = 1;
                                                local_40g->f58 = (int)local_34e + 12;
                                                break;
                                            case 2:
                                                local_40g->f10 = 1;
                                                func_0066C6AB((int)local_34e + 12, (int)arg1->f2FC, (int)local_40g + 20);
                                                func_0067B2FB((S_0067B2FB_8 *)((int)local_40g + 20));
                                                local_40g->f54 = 0;
                                                break;
                                            default:
                                                local_40g->f10 = 0;
                                                local_40g->f54 = 0;
                                            }
                                        }
                                    } else {
                                        switch (local_1Cd->f08) {
                                        case 0:
                                            local_44e = 0;
                                            break;
                                        case 1:
                                            local_44e = (S_00428FFC_mC *)((int)local_34e + 12);
                                            break;
                                        case 2:
                                            func_0066C6AB((int)local_34e + 12, (int)arg1->f2FC, (int)D_00905748);
                                            local_44e = (S_00428FFC_mC *)D_00905748;
                                            break;
                                        default:
                                            local_44e = 0;
                                        }
                                        if (arg0->f50) {
                                            local_8i = (S_00428FFC_mC *)arg0->f50[local_20p];
                                            if (local_8i) {
                                                if (local_34e->f52 || local_34e->f53) {
                                                    func_0068BA18(local_20p, (S_00428FFC_mC *)arg0, (S_0068BA18_10 *)((int)local_34e + 76));
                                                    func_006AB324(local_44e, local_8i, arg0, (int)local_14o, local_24p, (S_006AB204_14 *)((int)local_34e + 76), arg1);
                                                } else if (local_30e) {
                                                    func_00665253(local_44e, 0, local_8i, (S_00428FFC_mC *)arg0, local_14o, local_24p, arg1);
                                                } else {
                                                    func_0068BA18(local_20p, (S_00428FFC_mC *)arg0, (S_0068BA18_10 *)((int)local_34e + 76));
                                                    if (arg0->f04 && local_44e) {
                                                        func_006AAF34(local_44e, local_8i, arg0, (int)local_14o, local_24p, arg1);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } while ((local_34e = local_34e->f00) != 0);
                                break;
                            case 2:
                                if (arg0->f50) {
                                    local_8i = (S_00428FFC_mC *)arg0->f50[local_20p];
                                    if (local_8i) {
                                        local_48h = (S_00428FFC_mC *)*(int *)((char *)local_8i + 16);
                                        do {
                                            switch (local_1Cd->f08) {
                                            case 0:
                                                local_4Cj = 0;
                                                break;
                                            case 1:
                                                local_4Cj = (S_00428FFC_mC *)((int)local_34e + 12);
                                                break;
                                            case 2:
                                                func_0066C6AB((int)local_34e + 12, (int)arg1->f2FC, (int)D_00905748);
                                                local_4Cj = (S_00428FFC_mC *)D_00905748;
                                                break;
                                            default:
                                                local_4Cj = 0;
                                            }
                                            local_50g = local_34e->f08;
                                            if (local_50g->f04 == 17) {
                                                local_48h = local_50g->f7C;
                                            } else {
                                                func_00671105(local_30e, local_14o, local_50g);
                                            }
                                            if (local_30e) {
                                                func_0066585A(local_4Cj, local_48h, local_8i, local_14o, local_50g, arg1);
                                            } else if (arg0->f04) {
                                                if (local_4Cj) {
                                                    func_006AAF34(local_4Cj, local_8i, arg0, (int)local_14o, 0, arg1);
                                                } else {
                                                    func_006AB0B9(local_8i, arg0, (int)local_14o, local_24p, arg1);
                                                }
                                            }
                                        } while ((local_34e = local_34e->f00) != 0);
                                    }
                                }
                            }
                        }
                    }
                } else if (local_2Ce) {
                    local_54j = func_0069E1A5(arg1->f938);
                    if (local_54j) {
                        local_54j->f04 = local_20p;
                        local_54j->f08 = arg0;
                        local_54j->f0C = local_14o;
                        if (arg0->f94) {
                            *(Block68 *)((char *)local_54j + 92) = *(Block68 *)arg0->f9C;
                        }
                        local_58i = func_0067C05E(0, local_Ck);
                        if (local_58i) {
                            local_54j->f10 = 1;
                            *(Block64 *)((char *)local_54j + 20) = *(Block64 *)local_58i;
                            local_54j->f54 = 0;
                        } else {
                            local_54j->f10 = 0;
                            local_54j->f54 = 0;
                        }
                    }
                } else if (arg0->f50) {
                    local_8i = (S_00428FFC_mC *)arg0->f50[local_20p];
                    if (local_8i) {
                        if (local_30e) {
                            func_00665253((S_00428FFC_mC *)local_Ck->f14, 0, local_8i, (S_00428FFC_mC *)arg0, local_14o, local_24p, arg1);
                        } else if (arg0->f04 && local_Ck->f14) {
                            func_006AAF34((S_00428FFC_mC *)local_Ck->f14, local_8i, arg0, (int)local_14o, local_24p, arg1);
                        }
                    }
                }
            }
            if (local_14o) {
                *(int *)&local_14o += 100;
            }
            if (local_24p) {
                *(int *)&local_24p += 56;
            }
        }
    }
}

/* @draft 0x00682065 ff7 func_00682065 */
void func_00682065(S_00682065_8 *arg0, S_0040AA70_m8 *arg1)
{
    S_00428FFC_mC *local_14i;
    S_00428FFC_mC *local_10d;
    S_00428FFC_mC *local_Cf;
    S_00428FFC_mC *local_8f;
    S_0068173D_8 *local_4i;

    local_4i = arg0->f08;
    local_Cf = arg0->f0C;
    if (local_4i->f50) {
        local_10d = (S_00428FFC_mC *)local_4i->f50[arg0->f04];
        if (local_10d) {
            if (local_4i->f30->f6C) {
                local_14i = (S_00428FFC_mC *)((int)local_4i->f30->f6C + arg0->f04 * 56);
            } else {
                local_14i = 0;
            }
            func_00680F57(local_Cf, arg1);
            if (arg0->f10) {
                local_8f = (S_00428FFC_mC *)((int)arg0 + 20);
            }
            if (arg0->f54) {
                local_8f = arg0->f58;
            }
            if (local_4i->f04) {
                func_006AAF34(local_8f, local_10d, local_4i, (int)local_Cf, local_14i, arg1);
            }
        }
    }
}

/* WHAT IT DOES: shows the picture that the software renderer has drawn in memory.
 * HOW: The screen surface is locked and the picture is copied line by line with func_0069A57B: one
 *      or two areas from the list at +0x868 when f864 is set, the viewport otherwise. An older way
 *      through func_0067FDC3 is switched off. func_0067675A is called at the end in every case.
 * Entry: arg0 the graphics record.
 * Exit: the picture is on the surface when the renderer draws in memory and the lock worked. */
/* @implements 0x00682133 ff7 func_00682133 */
void func_00682133(S_0040AA70_m8 *arg0)
{
    S_00682133_m2C *local_2C;
    int local_28h;
    S_00428FFC_mC *local_24f;
    int local_20g;
    S_00682133_m1C *local_1Ch;
    S_00428FFC_mC *local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    S_00428FFC_mC *local_8h;
    S_00428FFC_mC *local_4i;

    local_4i = func_00666656(arg0);
    if (local_4i && *(int *)((char *)local_4i + 8)) {
        if (0) {
            local_8h = (S_00428FFC_mC *)*(int *)((char *)local_4i + 40);
            func_0067FDC3(100, 100, 0, 0, *(int *)((char *)local_4i + 36), (int)local_8h, 100, 100, *(int *)((char *)local_4i + 36), (int)local_8h);
        }
        if (func_00660010(1)) {
            local_1Ch = (S_00682133_m1C *)((int)arg0 + 0x79c);
            local_28h = local_1Ch->f0C;
            local_24f = (S_00428FFC_mC *)*(int *)((char *)local_4i + 40);
            if (arg0->f864) {
                for (local_20g = 0; local_20g < 2; local_20g++) {
                    local_2C = (S_00682133_m2C *)((int)arg0 + local_20g * 20 + 0x868);
                    if (local_2C->f00) {
                        local_Cj = local_2C->f04;
                        local_14p = local_2C->f08;
                        local_10a = local_2C->f0C;
                        local_18b = local_2C->f10;
                        func_00666926(local_20g, local_Cj, local_14p, local_10a, local_18b, arg0);
                        func_0069A57B(local_10a * local_1Ch->f2C, (int)local_18b, *(int *)((char *)local_4i + 36) - local_10a * *(int *)((char *)local_4i + 12), local_1Ch->f08 - local_10a * local_1Ch->f2C, (int)local_24f + (local_Cj * *(int *)((char *)local_4i + 12) + local_14p * *(int *)((char *)local_4i + 36)), local_28h + (local_Cj * local_1Ch->f2C + local_14p * local_1Ch->f08));
                    }
                }
            } else {
                local_Cj = (int)arg0->f848;
                local_14p = (int)arg0->f84C;
                local_10a = (int)arg0->f850;
                local_18b = arg0->f854;
                func_0069A57B(local_10a * local_1Ch->f2C, (int)local_18b, *(int *)((char *)local_4i + 36) - local_10a * *(int *)((char *)local_4i + 12), local_1Ch->f08 - local_10a * local_1Ch->f2C, (int)local_24f + (local_Cj * *(int *)((char *)local_4i + 12) + local_14p * *(int *)((char *)local_4i + 36)), local_28h + (local_Cj * local_1Ch->f2C + local_14p * local_1Ch->f08));
            }
            func_0066003E(1);
            if (0) {
                /* left out by the compiler */
            }
        }
    }
    func_0067675A((S_0067675A_8 *)arg0);
}

/* @draft 0x0068238D ff7 func_0068238D */
int func_0068238D(S_0068238D_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_8a = 0;
    local_4i = arg1->f930;
    if (local_4i) {
        arg0->f00 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 36);
        arg0->f04 = (S_00428FFC_mC *)*(int *)((char *)local_4i + 40);
        local_8a = 1;
    }
    return local_8a;
}

/* @draft 0x006823D1 ff7 func_006823D1 */
void func_006823D1(int arg0, S_0040AA70_m8 *arg1)
{
    int local_4i;

    func_0065FBC2(0xac30, arg0);
    local_4i = arg0;
    local_4i = local_4i + 0x1000 & ~0xfff;
    arg1->fA44 = local_4i;
}
