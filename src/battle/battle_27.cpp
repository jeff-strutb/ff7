#include "game.h"

/* WHAT IT DOES: Sets up the battle records of the three party slots from the save data.
 * HOW: For each slot in use it finds the character record with the same id and copies level, HP, MP, attack
 *      data and flags into the battle records. A character with an id below 9 also gets its limit data. At
 *      the end it keeps the average of one attribute of the party plus 50. Each empty if (0) is a test the
 *      compiler left out: no code of it is left, only a gap in the order the registers are used.
 * Entry: nothing. Exit: nothing; the mask of slots in use, the unit records and the average are set. */
/* @implements 0x005CF5C0 ff7 func_005CF5C0 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005CF5C0(void)
{
    int local_44i;
    s16 local_40k;
    S_005CF5C0_m3C *local_3Ck;
    int local_38h;
    S_005CF5C0_m34 *local_34f;
    S_005CF5C0_m30 *local_30g;
    int local_2Cg;
    S_005CF5C0_m28 *local_28e;
    S_005CF5C0_m24 *local_24b;
    S_005CF5C0_m20 *local_20c;
    S_005CF5C0_m1C *local_1Cc;
    S_005CF5C0_m18 *local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_4i = 0;
    local_14n = 0;
    D_0099C768 = 0;
    for (local_8i = 0; local_8i < 3; local_8i++) {
        local_20c = (S_005CF5C0_m20 *)(local_8i * 68 + (int)&D_0099A1C0[0].f00);
        local_28e = (S_005CF5C0_m28 *)(local_8i * 52 + (int)&D_0099A468[0].f00);
        local_18a = (S_005CF5C0_m18 *)(local_8i * 24 + (int)&D_0099A504[0].f00);
        local_1Cc = (S_005CF5C0_m1C *)(local_8i * 0x440 + (int)D_00DABA80);
        local_24b = (S_005CF5C0_m24 *)(local_8i * 104 + (int)&D_0099C78C[0].f00);
        local_2Cg = D_00DB1818[local_8i];
        D_00999EA4[local_8i].f00 = 255;
        if (local_2Cg != 255) {
            for (local_Ck = 0; local_Ck < 9; local_Ck++) {
                local_30g = (S_005CF5C0_m30 *)(local_Ck * 132 + (int)&D_00DB1374[0].f00);
                if (D_00999F56 & 0x40) {
                    memcpy((char *)&D_0099E184, (char *)(local_Ck * 132 + (int)&D_00DB1374[0].f00), 132);
                }
                if (local_30g->f00 == local_2Cg) {
                    local_38h = 1;
                    local_20c->f29 = 1;
                    local_20c->f0C = 255;
                    local_20c->f0F = 255;
                    D_00999EA4[local_8i].f00 = local_2Cg;
                    local_24b->f08 = local_2Cg;
                    local_24b->f0C = local_2Cg + 16;
                    local_24b->f09 = local_30g->f01;
                    local_24b->f16 = 0;
                    local_24b->f56 = 8;
                    local_24b->f11 = 5;
                    local_24b->f04 = 8;
                    local_28e->f00 = local_30g;
                    D_0099C768 |= 1 << local_8i;
                    if (!(local_30g->f20 & 1)) {
                        local_24b->f04 |= 0x40;
                    }
                    local_24b->f2C = local_1Cc->f10;
                    local_24b->f28 = local_1Cc->f14;
                    local_28e->f0E = local_24b->f2C;
                    local_28e->f0C = local_24b->f28;
                    func_005D052D(local_1Cc, local_28e, local_24b);
                    local_24b->f12 = 16;
                    local_24b->f00 = local_30g->f1F & 0x30;
                    local_24b->f44 = 0;
                    local_20c->f34 = local_1Cc->f48;
                    local_34f = (S_005CF5C0_m34 *)((int)local_1Cc + 0x408);
                    local_18a->f00 = local_34f->f00;
                    local_18a->f01 = local_34f->f01;
                    local_18a->f02 = local_34f->f02;
                    local_18a->f03 = local_34f->f08;
                    local_18a->f04 = local_34f->f27;
                    local_18a->f05 = local_34f->f07;
                    local_18a->f0E = local_34f->f10 | local_1Cc->f3C;
                    local_18a->f10 = local_34f->f0C;
                    local_18a->f12 = local_34f->f28;
                    local_18a->f14 = local_1Cc->f44;
                    local_3Ck = (S_005CF5C0_m3C *)(local_30g->f1D * 36 + (int)D_00DAE2C8);
                    local_24b->f0F = local_3Ck->f04;
                    local_24b->f4D = local_3Ck->f05;
                    func_005D0207(local_8i, local_30g->f1E);
                    local_24b->f50 = 0;
                    local_24b->f52 = 0xffff;
                    for (local_10o = 0; local_10o < 3; local_10o++) {
                        local_40k = *(u8 *)((char *)local_34f + local_10o + 36);
                        if (local_34f->f0B & local_38h) {
                            local_40k |= 0x100;
                        }
                        *(s16 *)((char *)local_18a + local_10o * 2 + 8) = local_40k;
                        local_38h *= 2;
                    }
                    local_20c->f29 &= 0xfd;
                    if (local_1Cc->f23 & 4) {
                        local_18a->f00 &= 0xdf;
                    }
                    if (!(local_18a->f00 & 0x20)) {
                        local_20c->f29 |= 2;
                    }
                    local_20c->f04 = 0;
                    local_1Cc->f22 = 0;
                    local_1Cc->f18 = 0;
                    local_1Cc->f1C = 0;
                    local_1Cc->f1E = 0;
                    local_1Cc->f1A = 0;
                    local_1Cc->f20 = 1;
                    local_28e->f05 = 255;
                    if (local_2Cg < 9) {
                        local_44i = local_30g->f0E;
                        if (local_44i >= 1 && local_44i <= 4) {
                            local_44i--;
                            local_28e->f08 = local_30g->f0F;
                            local_28e->f0A = local_28e->f08;
                            local_28e->f05 = local_44i;
                            local_28e->f1C = *(int *)((char *)D_0098E4CA + local_2Cg * 56 + local_44i * 4 + 30);
                            local_1Cc->f1A = local_28e->f08 * 256;
                            local_1Cc->f20 = local_30g->f0E;
                            func_005D0097(local_2Cg, local_30g->f22, (S_005D0097_10 *)((int)local_1Cc + 172));
                        }
                    }
                    if (0) {
                        /* left out by the compiler */
                    }
                    local_24b->f04 |= 8;
                    if (!local_24b->f2C) {
                        local_24b->f00 |= 1;
                    }
                    func_005CFDD7(local_8i);
                    func_004372E0(local_8i);
                    if (local_28e->f08 == 255) {
                        func_0043753E(local_8i);
                        *(u16 *)((char *)D_0099A1C0 + local_8i * 68 + 8) &= 0xfffe;
                    }
                    if (local_24b->f00) {
                        func_005C7D20(local_8i);
                    }
                    local_28e->f24 = func_005D0157(local_30g);
                    local_28e->f28 = local_28e->f24;
                    local_4i += local_30g->f06;
                    local_14n++;
                    break;
                }
            }
        }
    }
    if (local_14n) {
        D_0099C3B0 = (local_4i + local_14n + (-1)) / local_14n + 50;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x005CFB65 ff7 func_005CFB65 */
void func_005CFB65(void)
{
    S_005CFB65_m28 *local_28k;
    S_005CFB65_m24 *local_24i;
    int local_20f;
    S_005CF5C0_m28 *local_1Cg;
    S_005CFB65_m18 *local_18e;
    S_005CFB65_m14 *local_14c;
    S_005CF5C0_m1C *local_10a;
    S_005CFB65_mC *local_Ci;
    int local_8h;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        local_14c = (S_005CFB65_m14 *)(local_4i * 68 + (int)&D_0099A1C0[0].f00);
        local_1Cg = (S_005CF5C0_m28 *)(local_4i * 52 + (int)&D_0099A468[0].f00);
        local_Ci = (S_005CFB65_mC *)(local_4i * 24 + (int)&D_0099A504[0].f00);
        local_10a = (S_005CF5C0_m1C *)(local_4i * 0x440 + (int)D_00DABA80);
        local_18e = (S_005CFB65_m18 *)(local_4i * 104 + (int)&D_0099C78C[0].f00);
        local_20f = D_00DB1818[local_4i];
        if (local_20f != 255) {
            for (local_8h = 0; local_8h < 9; local_8h++) {
                local_24i = (S_005CFB65_m24 *)(local_8h * 132 + (int)&D_00DB1374[0].f00);
                if (local_24i->f00 == local_20f) {
                    local_18e->f09 = local_24i->f01;
                    local_18e->f2C = local_24i->f2C;
                    local_18e->f28 = local_24i->f30;
                    local_14c->f3C = local_18e->f2C;
                    local_14c->f3E = local_18e->f28;
                    func_005D052D(local_10a, local_1Cg, (S_005CF5C0_m24 *)local_18e);
                    local_14c->f34 = local_10a->f48;
                    local_28k = (S_005CFB65_m28 *)((int)local_10a + 0x408);
                    local_Ci->f0E = local_28k->f10 | local_10a->f3C;
                    local_Ci->f14 = local_10a->f44;
                    local_Ci->f03 = local_10a->f410;
                    local_Ci->f00 = local_10a->f408;
                    local_14c->f29 &= 0xfd;
                    if (local_10a->f23 & 4) {
                        local_Ci->f00 &= 0xdf;
                    }
                    if (!(local_Ci->f00 & 0x20)) {
                        local_14c->f29 |= 2;
                    }
                    func_005D0207(local_4i, local_24i->f1E);
                    func_005CFDD7(local_4i);
                    func_004372E0(local_4i);
                    if (!func_005D03D3(local_4i)) {
                        func_005C7D20(local_4i);
                    }
                    break;
                }
            }
        }
    }
}

/* @draft 0x005CFD80 ff7 func_005CFD80 */
void func_005CFD80(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00999EA4[local_4i].f00 != -1 && !(D_0099C78C[local_4i].f00 & 1)) {
            func_005C8650(local_4i, 0, 0);
        }
    }
}

/* @draft 0x005CFDD7 ff7 func_005CFDD7 */
void func_005CFDD7(int arg0)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    S_005CFDD7_m4 *local_4i;

    local_4i = (S_005CFDD7_m4 *)(arg0 * 0x440 + (int)D_00DABA80);
    local_8g = arg0 * 24 + (int)&D_0099A504[0].f00;
    local_4i->f21 = 1;
    for (local_Cg = 0; local_Cg < 16; local_Cg++) {
        local_10e = 255;
        if (*(u8 *)((char *)local_4i + local_Cg * 6 + 76) != 255) {
            local_10e = D_00DAAB78[*(u8 *)((char *)local_4i + local_Cg * 6 + 76)].f01;
            if (local_10e == 255) {
                local_10e = D_0099A504[arg0].f00;
            }
            switch (*(u8 *)((char *)local_4i + local_Cg * 6 + 76)) {
            case 24:
            case 25:
            case 26:
            case 27:
                *(u8 *)((char *)local_4i + local_Cg * 6 + 80) = 255;
            }
            if (*(u8 *)((char *)local_4i + local_Cg * 6 + 77) == 7) {
                if (D_0099A1C0[arg0].f29 & 2) {
                    *(u8 *)((char *)local_4i + local_Cg * 6 + 77) = 0;
                }
                if (*(u8 *)((char *)local_4i + local_Cg * 6 + 80) && *(u8 *)((char *)local_4i + local_Cg * 6 + 76) != 25) {
                    local_10e |= 0xc;
                }
                switch (*(u8 *)((char *)local_4i + local_Cg * 6 + 76)) {
                case 5:
                case 17:
                    local_10e |= 0x10;
                    if (*(u8 *)((char *)local_4i + local_Cg * 6 + 80)) {
                        *(u8 *)((char *)local_4i + local_Cg * 6 + 77) = 0;
                    }
                }
            }
            local_4i->f21 = local_Cg / 4 + 1;
        }
        *(u8 *)((char *)local_4i + local_Cg * 6 + 78) = local_10e;
    }
    for (local_Cg = 0; local_Cg < 96; local_Cg++) {
        local_14g = *(u8 *)((char *)local_4i + local_Cg * 8 + 264);
        if (local_14g != 255) {
            if (local_Cg >= 72) {
                local_14g += 72;
            } else if (local_Cg >= 56) {
                local_14g += 56;
            }
            if (local_Cg < 56) {
                local_18 = D_00DAAC7C[local_14g].f08;
                if (!(local_18 & 8)) {
                    *(u8 *)((char *)local_4i + local_Cg * 8 + 266) = 0;
                }
            }
        }
    }
}

/* @draft 0x005D0007 ff7 func_005D0007 */
void func_005D0007(int arg0)
{
    int local_8a;
    S_005D0007_m4 *local_4i;

    local_4i = (S_005D0007_m4 *)(arg0 * 0x440 + (int)D_00DABA80);
    local_4i->f21 = 1;
    for (local_8a = 1; local_8a < 4; local_8a++) {
        *(u8 *)((char *)local_4i + local_8a * 6 + 76) = 255;
        *(u8 *)((char *)local_4i + local_8a * 6 + 77) = 0;
        *(u8 *)((char *)local_4i + local_8a * 6 + 78) = 0;
        *(u8 *)((char *)local_4i + local_8a * 6 + 79) = 3;
        *(u8 *)((char *)local_4i + local_8a * 6 + 80) = 0;
        *(u8 *)((char *)local_4i + local_8a * 6 + 81) = 0;
    }
}

/* @draft 0x005D0097 ff7 func_005D0097 */
void func_005D0097(int arg0, int arg1, S_005D0097_10 *arg2)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = 0;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (*(u8 *)((char *)arg2 + local_4i) != 255) {
            for (local_Cb = 0; local_Cb < 12; local_Cb++) {
                if (func_005C85F4(arg0, local_Cb) == *(u8 *)((char *)arg2 + local_4i)) {
                    break;
                }
            }
            if (arg1 & 1 << local_Cb) {
                *(u8 *)((char *)arg2 + local_4i + 3) = arg2[local_4i].f14;
                local_8++;
            }
        }
    }
    arg2->f07 = 0;
    arg2->f06 = local_8;
}

/* @draft 0x005D0157 ff7 func_005D0157 */
int func_005D0157(S_005CF5C0_m30 *arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    for (local_8a = 0; local_8a < 8; local_8a++) {
        local_4i |= func_005D01BB(*(int *)((char *)arg0 + local_8a * 4 + 64));
        local_4i |= func_005D01BB(*(int *)((char *)arg0 + local_8a * 4 + 96));
    }
    return local_4i;
}

/* @draft 0x005D01BB ff7 func_005D01BB */
int func_005D01BB(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    local_8a = arg0 & 0xff;
    if (local_8a != 255 && (D_00DAF546[local_8a].f0F & 0xf) == 7) {
        local_4i = (u32)arg0 >> 8 | ~0x7fffffff;
    }
    return local_4i;
}

/* @draft 0x005D0207 ff7 func_005D0207 */
void func_005D0207(int arg0, int arg1)
{
    S_005D0207_m10 *local_10i;
    int *local_Cd;
    S_005D0207_m8 *local_8e;
    S_005D0207_m4 *local_4i;

    local_8e = (S_005D0207_m8 *)(arg0 * 68 + (int)&D_0099A1C0[0].f00);
    local_10i = (S_005D0207_m10 *)(arg0 * 52 + (int)&D_0099A468[0].f00);
    local_Cd = (int *)(arg0 * 104 + (int)&D_0099C78C[0].f00);
    *local_Cd &= ~local_10i->f20;
    local_8e->f34 &= ~local_10i->f20;
    local_10i->f20 = 0;
    local_8e->f0D = 255;
    if (arg1 != 255) {
        local_4i = (S_005D0207_m4 *)(arg1 * 16 + (int)D_00DAE0C8);
        local_8e->f0D = local_4i->f05;
        switch (local_8e->f0D) {
        case 0:
            *local_Cd |= 0x100;
            local_8e->f34 |= 0x100;
            local_10i->f20 |= 0x100;
            break;
        case 1:
            *local_Cd |= (int)D_00800000;
            local_8e->f34 |= (int)D_00800000;
            local_10i->f20 |= (int)D_00800000;
            break;
        case 2:
            *local_Cd |= 0x200000;
            local_8e->f34 |= 0x200000;
            local_10i->f20 |= 0x200000;
            local_8e->f12 = 255;
            break;
        case 3:
            *local_Cd |= 0x40000;
            local_8e->f34 |= 0x40000;
            local_10i->f20 |= 0x40000;
            break;
        case 6:
            *local_Cd |= 0x30000;
            local_10i->f20 |= 0x30000;
        }
    }
}

/* @draft 0x005D03D3 ff7 func_005D03D3 */
int func_005D03D3(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = D_0099A1C0[arg0].f34;
    local_4i = 0;
    D_0099C78C[arg0].f00 &= ~0x200000;
    if (D_0099A1C0[arg0].f29 & 8) {
        local_Cb |= 0x800;
    }
    if (D_00DB5188 & 0x10) {
        D_0099C78C[arg0].f2C += D_0099C78C[arg0].f30 >> 1;
        if (D_0099C78C[arg0].f2C > D_0099C78C[arg0].f30) {
            D_0099C78C[arg0].f2C = D_0099C78C[arg0].f30;
        }
        func_004350A9(2, arg0, 23, 0);
    }
    for (local_8 = 0; local_8 < 4; local_8++) {
        if (D_00DB5188 & 1 << local_8) {
            D_0099C78C[arg0].f00 |= D_007AD5B8[local_8] & ~local_Cb;
            func_004350A9(2, arg0, 23, D_007AD5C8[local_8]);
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x005D052D ff7 func_005D052D */
void func_005D052D(S_005CF5C0_m1C *arg0, S_005CF5C0_m28 *arg1, S_005CF5C0_m24 *arg2)
{
    arg2->f14 = arg0->f06;
    arg2->f15 = arg0->f07;
    arg2->f30 = arg0->f12;
    arg2->f2A = arg0->f16;
    arg2->f0D = arg0->f08;
    arg2->f0E = arg0->f0C;
    arg2->f20 = arg0->f0A;
    arg2->f22 = arg0->f0E;
    if (!arg2->f0D) {
        arg2->f0D = 1;
    }
    arg1->f12 = arg2->f30;
    arg1->f10 = arg2->f2A;
    if (arg0->f23 & 8) {
        arg1->f16 = 999;
        arg1->f14 = 0x270f;
    } else {
        arg1->f16 = 0x270f;
        arg1->f14 = 999;
    }
}
