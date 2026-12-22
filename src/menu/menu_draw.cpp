#include "game.h"

/* @draft 0x006EB650 ff7 func_006EB650 */
void func_006EB650(int arg0)
{
}

/* @draft 0x006EB655 ff7 func_006EB655 */
void func_006EB655(u8 arg0)
{
    D_009106F4 = arg0;
}

/* WHAT IT DOES: Measures how wide a text is on the 640 by 480 screen.
 * HOW: Adds the two parts of each letter's width: the space before it in the upper three bits, the letter
 *      in the lower five. The codes 250 to 254 take the next letter from another part of the table. While
 *      D_00DB28C4 is set the parts are scaled by 5/3 and not by 2.
 * Entry: the text, ended by 255 or by the length in D_009106F4. Exit: the width in pixels. */
/* @implements 0x006EB662 ff7 func_006EB662 */
int func_006EB662(char *arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = 0;
    for (local_Cb = local_8; local_8 < D_009106F4; local_8++) {
        if (!arg0) {
            break;
        }
        if (*(u8 *)arg0 == 255) {
            break;
        }
        switch ((u32)*(u8 *)arg0) {
        case 250:
            (*(int *)&arg0)++;
            local_4i = 231;
            break;
        case 251:
            (*(int *)&arg0)++;
            local_4i = 441;
            break;
        case 252:
            (*(int *)&arg0)++;
            local_4i = 672;
            break;
        case 253:
            (*(int *)&arg0)++;
            local_4i = 882;
            break;
        case 254:
            (*(int *)&arg0)++;
            local_4i = 0x444;
            break;
        default:
            local_4i = 0;
        }
        if (D_00DB28C4) {
            local_Cb += (int)((float)(D_00DAAB74[*(u8 *)arg0 + local_4i] >> 5) * 1.6666666f);
            local_Cb += (int)((float)(D_00DAAB74[*(u8 *)arg0 + local_4i] & 0x1f) * 1.6666666f);
        } else {
            local_Cb = (D_00DAAB74[*(u8 *)arg0 + local_4i] >> 5) * 2 + local_Cb;
            local_Cb = (D_00DAAB74[*(u8 *)arg0 + local_4i] & 0x1f) * 2 + local_Cb;
        }
        (*(int *)&arg0)++;
    }
    return local_Cb;
}

/* WHAT IT DOES: Draws one letter on the 640 by 480 screen.
 * HOW: The letter's place in the font is its number divided by 21, 24 pixels to a cell; the codes 250 to
 *      254 in the lower byte take it from another part of the font. Writes four vertices, then adds the
 *      width of the letter to x. Code 248 draws nothing.
 * Entry: x, y, color, the letter (with a code, the letter is in the upper byte), depth. Exit: the x for
 *      the next letter. */
/* @implements 0x006EB80E ff7 func_006EB80E */
int func_006EB80E(int arg0, int arg1, int arg2, u16 arg3, int arg4)
{
    S_006EB80E_m4C *local_4Cl;
    S_006EB80E_m48 *local_48j;
    S_006EB80E_m44 *local_44g;
    S_006EB80E_m40 *local_40i;
    s16 local_3Ci;
    float local_38f;
    float local_34g;
    float local_30d;
    s16 local_2Ch;
    float local_28b;
    u16 local_24c;
    S_00428FFC_mC *local_20p;
    s16 local_1Cc;
    s16 local_18a;
    s16 local_14n;
    s16 local_10o;
    s16 local_Ck;
    u8 *local_8i;
    float local_4i;

    local_3Ci = 0;
    local_2Ch = local_3Ci;
    local_8i = (u8 *)(int)&arg3;
    switch ((u32)*local_8i) {
    case 248:
        return arg0;
    case 250:
        local_8i++;
        local_10o = 132;
        local_1Cc = 231;
        break;
    case 251:
        local_8i++;
        local_10o = 0;
        local_3Ci = 16;
        local_1Cc = 441;
        break;
    case 252:
        local_8i++;
        local_10o = 132;
        local_3Ci = 16;
        local_1Cc = 672;
        break;
    case 253:
        local_8i++;
        local_10o = 132;
        local_1Cc = 882;
        local_2Ch = 0xffc0;
        break;
    case 254:
        local_8i++;
        local_10o = 132;
        local_3Ci = 16;
        local_1Cc = 0x444;
        local_2Ch = 0xffc0;
        break;
    default:
        local_1Cc = 0;
        local_10o = 0;
    }
    arg3 = *local_8i;
    local_24c = *local_8i;
    if (local_24c == 210 || local_24c == 211) {
        local_24c -= 78;
    }
    local_Ck = local_24c % 21 * 24;
    local_10o += local_24c / 21 * 24;
    if (local_Ck > 240) {
        local_14n = local_Ck - 256;
        local_4i = 24.0f;
        local_18a = 24;
        local_20p = D_00DB25F8;
    } else {
        if (local_Ck == 240) {
            local_14n = local_Ck;
            local_4i = 16.0f;
            local_18a = 16;
        } else {
            local_14n = local_Ck;
            local_4i = 24.0f;
            local_18a = 24;
        }
        local_20p = D_00DB25F4;
    }
    if (D_00DB28C4) {
        arg0 += (int)((float)(D_00DAAB74[arg3 + local_1Cc] >> 5) * 1.6666666f);
    } else {
        arg0 = (D_00DAAB74[arg3 + local_1Cc] >> 5) * 2 + arg0;
    }
    if (func_006C3DB2() && func_0066DC3B(1, local_20p)) {
        local_28b = (float)local_14n * 0.00390625f;
        local_30d = (float)local_10o * 0.00390625f;
        local_34g = local_4i * 0.00390625f;
        local_38f = 0.09375f;
        local_40i = (S_006EB80E_m40 *)local_20p->f70;
        local_40i->f00 = (float)arg0;
        local_40i->f04 = (float)arg1;
        local_40i->f08 = arg4;
        local_40i->f0C = 0x3f800000;
        local_40i->f10 = -0x7f000001;
        local_40i->f14 = -0x1000000;
        local_40i->f18 = *(int *)&local_28b;
        local_40i->f1C = *(int *)&local_30d;
        local_44g = (S_006EB80E_m44 *)((int)local_20p->f70 + 32);
        local_44g->f00 = (float)arg0;
        local_44g->f04 = (float)arg1 + 24.0f;
        local_44g->f08 = arg4;
        local_44g->f0C = 0x3f800000;
        local_44g->f10 = -0x7f000001;
        local_44g->f14 = -0x1000000;
        local_44g->f18 = *(int *)&local_28b;
        local_44g->f1C = local_30d + local_38f;
        local_48j = (S_006EB80E_m48 *)((int)local_20p->f70 + 64);
        local_48j->f00 = (float)arg0 + (float)local_18a;
        local_48j->f04 = (float)arg1;
        local_48j->f08 = arg4;
        local_48j->f0C = 0x3f800000;
        local_48j->f10 = -0x7f000001;
        local_48j->f14 = -0x1000000;
        local_48j->f18 = local_28b + local_34g;
        local_48j->f1C = *(int *)&local_30d;
        local_4Cl = (S_006EB80E_m4C *)((int)local_20p->f70 + 96);
        local_4Cl->f00 = (float)arg0 + (float)local_18a;
        local_4Cl->f04 = (float)arg1 + 24.0f;
        local_4Cl->f08 = arg4;
        local_4Cl->f0C = 0x3f800000;
        local_4Cl->f10 = -0x7f000001;
        local_4Cl->f14 = -0x1000000;
        local_4Cl->f18 = local_28b + local_34g;
        local_4Cl->f1C = local_30d + local_38f;
        *local_20p->f78 = (arg2 & 0xff) * 2;
        local_20p->f7C = (S_00428FFC_mC *)(arg2 * 2);
    }
    if (D_00DB28C4) {
        arg0 += (int)((float)(D_00DAAB74[arg3 + local_1Cc] & 0x1f) * 1.6666666f);
    } else {
        arg0 = (D_00DAAB74[arg3 + local_1Cc] & 0x1f) * 2 + arg0;
    }
    return arg0;
}

/* @draft 0x006EBCC3 ff7 func_006EBCC3 */
void func_006EBCC3(int arg0, int arg1, char *arg2, u8 arg3, int arg4)
{
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else if (!arg2) {
    } else {
        for (local_4i = 0; local_4i < D_009106F4; local_4i++) {
            if (*(u8 *)arg2 == 255) {
                break;
            }
            if ((*(u8 *)arg2 >= 250 && *(u8 *)arg2 <= 254) || *(u8 *)arg2 == 248) {
                arg0 = func_006EB80E(arg0, arg1, arg3, *(u8 *)arg2 | *(u8 *)((char *)arg2 + 1) * 256, arg4);
                *(int *)&arg2 += 2;
            } else {
                arg0 = func_006EB80E(arg0, arg1, arg3, *(u8 *)(*(char * *)&arg2)++, arg4);
            }
        }
    }
}

/* @draft 0x006EBDCC ff7 func_006EBDCC */
void func_006EBDCC(int arg0, int arg1, u8 arg2, u8 arg3, int arg4)
{
    S_006EBDCC_m48 *local_48i;
    S_006EBDCC_m44 *local_44j;
    S_006EBDCC_m40 *local_40h;
    S_006EBDCC_m3C *local_3Cl;
    S_006EBDCC_m38 *local_38e;
    S_006EBDCC_m34 *local_34g;
    S_006EBDCC_m30 *local_30d;
    S_006EBDCC_m2C *local_2Ch;
    S_006EBDCC_m28 *local_28e;
    S_006EBDCC_m24 *local_24b;
    S_006EBDCC_m20 *local_20c;
    S_006EBDCC_m1C *local_1Cc;
    float local_18a;
    float local_14n;
    float local_10o;
    float local_Ck;
    s16 local_8i;
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (arg2 <= 40) {
            if (func_0066DC3B(1, D_00DB25BC)) {
                local_Ck = 0.0625f;
                local_10o = 0.1875f;
                local_14n = 0.0625f;
                local_18a = 0.0625f;
                local_1Cc = (S_006EBDCC_m1C *)D_00DB25BC->f70;
                local_1Cc->f00 = (float)arg0;
                local_1Cc->f04 = (float)arg1 - 16.0f;
                local_1Cc->f08 = arg4;
                local_1Cc->f0C = 0x3f800000;
                local_1Cc->f10 = -0x7f000001;
                local_1Cc->f14 = -0x1000000;
                local_1Cc->f18 = *(int *)&local_Ck;
                local_1Cc->f1C = *(int *)&local_10o;
                local_20c = (S_006EBDCC_m20 *)((int)D_00DB25BC->f70 + 32);
                local_20c->f00 = (float)arg0;
                local_20c->f04 = (float)arg1 - 16.0f + 16.0f;
                local_20c->f08 = arg4;
                local_20c->f0C = 0x3f800000;
                local_20c->f10 = -0x7f000001;
                local_20c->f14 = -0x1000000;
                local_20c->f18 = *(int *)&local_Ck;
                local_20c->f1C = local_10o + local_18a;
                local_24b = (S_006EBDCC_m24 *)((int)D_00DB25BC->f70 + 64);
                local_24b->f00 = (float)arg0 + 16.0f;
                local_24b->f04 = (float)arg1 - 16.0f;
                local_24b->f08 = arg4;
                local_24b->f0C = 0x3f800000;
                local_24b->f10 = -0x7f000001;
                local_24b->f14 = -0x1000000;
                local_24b->f18 = local_Ck + local_14n;
                local_24b->f1C = *(int *)&local_10o;
                local_28e = (S_006EBDCC_m28 *)((int)D_00DB25BC->f70 + 96);
                local_28e->f00 = (float)arg0 + 16.0f;
                local_28e->f04 = (float)arg1 - 16.0f + 16.0f;
                local_28e->f08 = arg4;
                local_28e->f0C = 0x3f800000;
                local_28e->f10 = -0x7f000001;
                local_28e->f14 = -0x1000000;
                local_28e->f18 = local_Ck + local_14n;
                local_28e->f1C = local_10o + local_18a;
                *D_00DB25BC->f78 = arg3;
                D_00DB25BC->f7C = (S_00428FFC_mC *)arg3;
            }
            local_4i = (arg2 + 64 & 0xf) * 16;
            local_8i = (arg2 + 64 >> 4) * 16;
        } else if (arg2 >= 180 && arg2 <= 205) {
            local_4i = (arg2 & 0xf) * 16;
            local_8i = (arg2 >> 4) * 16;
        } else if (arg2 >= 41 && arg2 <= 50) {
            if (func_0066DC3B(1, D_00DB25BC)) {
                local_Ck = 0.125f;
                local_10o = 0.1875f;
                local_14n = 0.0625f;
                local_18a = 0.0625f;
                local_2Ch = (S_006EBDCC_m2C *)D_00DB25BC->f70;
                local_2Ch->f00 = (float)arg0;
                local_2Ch->f04 = (float)arg1 - 16.0f;
                local_2Ch->f08 = arg4;
                local_2Ch->f0C = 0x3f800000;
                local_2Ch->f10 = -0x7f000001;
                local_2Ch->f14 = -0x1000000;
                local_2Ch->f18 = *(int *)&local_Ck;
                local_2Ch->f1C = *(int *)&local_10o;
                local_30d = (S_006EBDCC_m30 *)((int)D_00DB25BC->f70 + 32);
                local_30d->f00 = (float)arg0;
                local_30d->f04 = (float)arg1 - 16.0f + 16.0f;
                local_30d->f08 = arg4;
                local_30d->f0C = 0x3f800000;
                local_30d->f10 = -0x7f000001;
                local_30d->f14 = -0x1000000;
                local_30d->f18 = *(int *)&local_Ck;
                local_30d->f1C = local_10o + local_18a;
                local_34g = (S_006EBDCC_m34 *)((int)D_00DB25BC->f70 + 64);
                local_34g->f00 = (float)arg0 + 16.0f;
                local_34g->f04 = (float)arg1 - 16.0f;
                local_34g->f08 = arg4;
                local_34g->f0C = 0x3f800000;
                local_34g->f10 = -0x7f000001;
                local_34g->f14 = -0x1000000;
                local_34g->f18 = local_Ck + local_14n;
                local_34g->f1C = *(int *)&local_10o;
                local_38e = (S_006EBDCC_m38 *)((int)D_00DB25BC->f70 + 96);
                local_38e->f00 = (float)arg0 + 16.0f;
                local_38e->f04 = (float)arg1 - 16.0f + 16.0f;
                local_38e->f08 = arg4;
                local_38e->f0C = 0x3f800000;
                local_38e->f10 = -0x7f000001;
                local_38e->f14 = -0x1000000;
                local_38e->f18 = local_Ck + local_14n;
                local_38e->f1C = local_10o + local_18a;
                *D_00DB25BC->f78 = arg3;
                D_00DB25BC->f7C = (S_00428FFC_mC *)arg3;
            }
            local_4i = (arg2 + 23 & 0xf) * 16;
            local_8i = (arg2 + 23 >> 4) * 16;
        } else {
            local_4i = (arg2 & 0xf) * 16;
            local_8i = (arg2 >> 4) * 16;
        }
        if (func_0066DC3B(1, D_00DB25BC)) {
            local_Ck = (float)local_4i * 0.00390625f;
            local_10o = (float)local_8i * 0.00390625f;
            local_14n = 0.0625f;
            local_18a = 0.0625f;
            local_3Cl = (S_006EBDCC_m3C *)D_00DB25BC->f70;
            local_3Cl->f00 = (float)arg0;
            local_3Cl->f04 = (float)arg1;
            local_3Cl->f08 = arg4;
            local_3Cl->f0C = 0x3f800000;
            local_3Cl->f10 = -0x7f000001;
            local_3Cl->f14 = -0x1000000;
            local_3Cl->f18 = *(int *)&local_Ck;
            local_3Cl->f1C = *(int *)&local_10o;
            local_40h = (S_006EBDCC_m40 *)((int)D_00DB25BC->f70 + 32);
            local_40h->f00 = (float)arg0;
            local_40h->f04 = (float)arg1 + 16.0f;
            local_40h->f08 = arg4;
            local_40h->f0C = 0x3f800000;
            local_40h->f10 = -0x7f000001;
            local_40h->f14 = -0x1000000;
            local_40h->f18 = *(int *)&local_Ck;
            local_40h->f1C = local_10o + local_18a;
            local_44j = (S_006EBDCC_m44 *)((int)D_00DB25BC->f70 + 64);
            local_44j->f00 = (float)arg0 + 16.0f;
            local_44j->f04 = (float)arg1;
            local_44j->f08 = arg4;
            local_44j->f0C = 0x3f800000;
            local_44j->f10 = -0x7f000001;
            local_44j->f14 = -0x1000000;
            local_44j->f18 = local_Ck + local_14n;
            local_44j->f1C = *(int *)&local_10o;
            local_48i = (S_006EBDCC_m48 *)((int)D_00DB25BC->f70 + 96);
            local_48i->f00 = (float)arg0 + 16.0f;
            local_48i->f04 = (float)arg1 + 16.0f;
            local_48i->f08 = arg4;
            local_48i->f0C = 0x3f800000;
            local_48i->f10 = -0x7f000001;
            local_48i->f14 = -0x1000000;
            local_48i->f18 = local_Ck + local_14n;
            local_48i->f1C = local_10o + local_18a;
            *D_00DB25BC->f78 = arg3;
            D_00DB25BC->f7C = (S_00428FFC_mC *)arg3;
        }
    }
}

/* @draft 0x006EC4B7 ff7 func_006EC4B7 */
void func_006EC4B7(int arg0, int arg1, u8 *arg2, u8 arg3, int arg4)
{
    s16 local_4i;

    if (!arg2) {
    } else {
        for (local_4i = 0; local_4i < D_009106F4; local_4i++) {
            if (*arg2 == 255) {
                break;
            }
            func_006EBDCC(arg0, arg1, *arg2++, arg3, arg4);
            if (D_00DB28C4) {
                arg0 += 13;
            } else {
                arg0 += 16;
            }
        }
    }
}

/* @draft 0x006EC54C ff7 func_006EC54C */
void func_006EC54C(S_006EC54C_8 *arg0, int arg1)
{
    int local_DCd;
    int local_D8a;
    int local_D4a;
    int local_D0c;
    int local_CCf;
    int local_C8b;
    int local_C4p;
    int local_C0p;
    int local_BC;
    int local_B8p;
    int local_B4;
    int local_B0a;
    int local_ACd;
    int local_A8n;
    int local_A4n;
    int local_A0n;
    int local_9Cg;
    int local_98e;
    int local_94e;
    int local_90e;
    int local_8Ce;
    int local_88b;
    int local_84b;
    int local_80;
    int local_7Cg;
    int local_78c;
    int local_74d;
    int local_70a;
    int local_6Cd;
    int local_68a;
    int local_64b;
    int local_60b;
    int local_5Ce;
    int local_58b;
    int local_54o;
    int local_50;
    S_006EC54C_m4C *local_4Cb;
    S_006EC54C_m48 *local_48p;
    S_006EC54C_m44 *local_44p;
    S_006EC54C_m40 *local_40a;
    S_006EC54C_m3C *local_3Cd;
    S_006EC54C_m38 *local_38m;
    S_006EC54C_m34 *local_34n;
    S_006EC54C_m30 *local_30n;
    S_006EC54C_m2C *local_2Cb;
    S_006EC54C_m28 *local_28o;
    S_006EC54C_m24 *local_24o;
    S_006EC54C_m20 *local_20o;
    int local_1Co;
    s16 local_18l;
    s16 local_14;
    s16 local_10m;
    s16 local_Cl;
    s16 local_8i;
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else if (!arg0->f0A) {
    } else {
        local_14 = arg0->f00;
        local_18l = arg0->f02;
        local_8i = arg0->f04;
        local_10m = arg0->f06;
        local_4i = arg0->f04 * arg0->f08 / arg0->f0A;
        local_Cl = arg0->f04 * arg0->f0E / arg0->f0A;
        if (func_0066DC3B(arg0->f0C ? 3 : 2, D_00DB25D8)) {
            local_20o = (S_006EC54C_m20 *)D_00DB25D8->f70;
            local_50 = local_14;
            local_20o->f00 = (float)local_50;
            local_54o = local_18l;
            local_20o->f04 = (float)local_54o;
            local_20o->f08 = arg1;
            local_20o->f0C = 0x3f800000;
            local_20o->f10 = -0x7fb00000;
            local_20o->f14 = -0x1000000;
            local_24o = (S_006EC54C_m24 *)((int)D_00DB25D8->f70 + 32);
            local_58b = local_14;
            local_24o->f00 = (float)local_58b;
            local_5Ce = local_18l;
            local_24o->f04 = (float)local_5Ce + (float)(local_60b = local_10m) + 2.0f;
            local_24o->f08 = arg1;
            local_24o->f0C = 0x3f800000;
            local_24o->f10 = -0x80000000;
            local_24o->f14 = -0x1000000;
            local_28o = (S_006EC54C_m28 *)((int)D_00DB25D8->f70 + 64);
            local_64b = local_14;
            local_28o->f00 = (float)local_64b + (float)(local_68a = local_8i);
            local_6Cd = local_18l;
            local_28o->f04 = (float)local_6Cd;
            local_28o->f08 = arg1;
            local_28o->f0C = 0x3f800000;
            local_28o->f10 = -0x7fb00000;
            local_28o->f14 = -0x1000000;
            local_2Cb = (S_006EC54C_m2C *)((int)D_00DB25D8->f70 + 96);
            local_70a = local_14;
            local_2Cb->f00 = (float)local_70a + (float)(local_74d = local_8i);
            local_78c = local_18l;
            local_2Cb->f04 = (float)local_78c + (float)(local_7Cg = local_10m) + 2.0f;
            local_2Cb->f08 = arg1;
            local_2Cb->f0C = 0x3f800000;
            local_2Cb->f10 = -0x80000000;
            local_2Cb->f14 = -0x1000000;
            *(int *)((char *)D_00DB25D8 + 112) += (int)D_00DB25D8->f40;
            if (arg0->f0C) {
                if (arg0->f0C == 1) {
                    local_1Co = -0x7fff37b0;
                } else {
                    local_1Co = -0x7f380000;
                }
                local_30n = (S_006EC54C_m30 *)D_00DB25D8->f70;
                local_80 = local_14;
                local_30n->f00 = (float)local_80;
                local_84b = local_18l;
                local_30n->f04 = (float)local_84b;
                local_30n->f08 = arg1;
                local_30n->f0C = 0x3f800000;
                local_30n->f10 = local_1Co;
                local_30n->f14 = -0x1000000;
                local_34n = (S_006EC54C_m34 *)((int)D_00DB25D8->f70 + 32);
                local_88b = local_14;
                local_34n->f00 = (float)local_88b;
                local_8Ce = local_18l;
                local_34n->f04 = (float)local_8Ce + (float)(local_90e = local_10m);
                local_34n->f08 = arg1;
                local_34n->f0C = 0x3f800000;
                local_34n->f10 = local_1Co;
                local_34n->f14 = -0x1000000;
                local_38m = (S_006EC54C_m38 *)((int)D_00DB25D8->f70 + 64);
                local_94e = local_14;
                local_38m->f00 = (float)local_94e + (float)(local_98e = local_Cl);
                local_9Cg = local_18l;
                local_38m->f04 = (float)local_9Cg;
                local_38m->f08 = arg1;
                local_38m->f0C = 0x3f800000;
                local_38m->f10 = local_1Co;
                local_38m->f14 = -0x1000000;
                local_3Cd = (S_006EC54C_m3C *)((int)D_00DB25D8->f70 + 96);
                local_A0n = local_14;
                local_3Cd->f00 = (float)local_A0n + (float)(local_A4n = local_Cl);
                local_A8n = local_18l;
                local_3Cd->f04 = (float)local_A8n + (float)(local_ACd = local_10m);
                local_3Cd->f08 = arg1;
                local_3Cd->f0C = 0x3f800000;
                local_3Cd->f10 = local_1Co;
                local_3Cd->f14 = -0x1000000;
                *(int *)((char *)D_00DB25D8 + 112) += (int)D_00DB25D8->f40;
            }
            local_1Co = arg0->f10;
            local_40a = (S_006EC54C_m40 *)D_00DB25D8->f70;
            local_B0a = local_14;
            local_40a->f00 = (float)local_B0a;
            local_B4 = local_18l;
            local_40a->f04 = (float)local_B4;
            local_40a->f08 = arg1;
            local_40a->f0C = 0x3f800000;
            local_40a->f10 = local_1Co;
            local_40a->f14 = -0x1000000;
            local_44p = (S_006EC54C_m44 *)((int)D_00DB25D8->f70 + 32);
            local_B8p = local_14;
            local_44p->f00 = (float)local_B8p;
            local_BC = local_18l;
            local_44p->f04 = (float)local_BC + (float)(local_C0p = local_10m);
            local_44p->f08 = arg1;
            local_44p->f0C = 0x3f800000;
            local_44p->f10 = local_1Co;
            local_44p->f14 = -0x1000000;
            local_48p = (S_006EC54C_m48 *)((int)D_00DB25D8->f70 + 64);
            local_C4p = local_14;
            local_48p->f00 = (float)local_C4p + (float)(local_C8b = local_4i);
            local_CCf = local_18l;
            local_48p->f04 = (float)local_CCf;
            local_48p->f08 = arg1;
            local_48p->f0C = 0x3f800000;
            local_48p->f10 = -0x7f373738;
            local_48p->f14 = -0x1000000;
            local_4Cb = (S_006EC54C_m4C *)((int)D_00DB25D8->f70 + 96);
            local_D0c = local_14;
            local_4Cb->f00 = (float)local_D0c + (float)(local_D4a = local_4i);
            local_D8a = local_18l;
            local_4Cb->f04 = (float)local_D8a + (float)(local_DCd = local_10m);
            local_4Cb->f08 = arg1;
            local_4Cb->f0C = 0x3f800000;
            local_4Cb->f10 = -0x7f373738;
            local_4Cb->f14 = -0x1000000;
        }
    }
}

/* @draft 0x006ECB6A ff7 func_006ECB6A */
void func_006ECB6A(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_4i;

    if (!func_006C3DB2()) {
    } else {
        local_4i = arg4 << 16 | ~0x5fffffff | arg4 * 256 | arg4;
        func_006716A4(arg0 - 1, arg1 - 1, arg2 + 2, arg3 + 2, local_4i, 0, 0x3e4ccccd, D_00DB25E4);
    }
}

/* @draft 0x006ECBCC ff7 func_006ECBCC */
void func_006ECBCC(S_006ECBCC_8 *arg0, float arg1)
{
    S_006ECBCC_m60 *local_60i;
    S_006ECBCC_m5C *local_5Cm;
    S_006ECBCC_m58 *local_58j;
    S_006ECBCC_m54 *local_54g;
    S_006ECBCC_m50 *local_50h;
    S_006ECBCC_m4C *local_4Ck;
    S_006ECBCC_m48 *local_48e;
    S_006ECBCC_m44 *local_44f;
    S_006ECBCC_m40 *local_40g;
    S_006ECBCC_m3C *local_3Cg;
    S_006ECBCC_m38 *local_38d;
    S_006ECBCC_m34 *local_34e;
    S_006ECBCC_m30 *local_30b;
    S_006ECBCC_m2C *local_2Cf;
    S_006ECBCC_m28 *local_28c;
    S_006ECBCC_m24 *local_24p;
    S_006ECBCC_m20 *local_20a;
    S_006ECBCC_m1C *local_1Cd;
    S_006ECBCC_m18 *local_18n;
    S_006ECBCC_m14 *local_14o;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    if (!func_006C3DB2()) {
    } else {
        arg1 += 0.001f;
        if (func_0066DC3B(5, D_00DB25E8)) {
            local_Ck = arg0->f00;
            local_10o = arg0->f02;
            local_4i = arg0->f04 - 1;
            local_8i = 1;
            local_14o = (S_006ECBCC_m14 *)D_00DB25E8->f70;
            local_14o->f00 = (float)local_Ck;
            local_14o->f04 = (float)local_10o;
            local_14o->f08 = *(int *)&arg1;
            local_14o->f0C = 0x3f800000;
            local_14o->f10 = 0x10101010;
            local_14o->f14 = -0x1000000;
            local_18n = (S_006ECBCC_m18 *)((int)D_00DB25E8->f70 + 32);
            local_18n->f00 = (float)local_Ck;
            local_18n->f04 = (float)local_10o + (float)local_8i;
            local_18n->f08 = *(int *)&arg1;
            local_18n->f0C = 0x3f800000;
            local_18n->f10 = 0x10101010;
            local_18n->f14 = -0x1000000;
            local_1Cd = (S_006ECBCC_m1C *)((int)D_00DB25E8->f70 + 64);
            local_1Cd->f00 = (float)local_Ck + (float)local_4i;
            local_1Cd->f04 = (float)local_10o;
            local_1Cd->f08 = *(int *)&arg1;
            local_1Cd->f0C = 0x3f800000;
            local_1Cd->f10 = 0x10101010;
            local_1Cd->f14 = -0x1000000;
            local_20a = (S_006ECBCC_m20 *)((int)D_00DB25E8->f70 + 96);
            local_20a->f00 = (float)local_Ck + (float)local_4i;
            local_20a->f04 = (float)local_10o + (float)local_8i;
            local_20a->f08 = *(int *)&arg1;
            local_20a->f0C = 0x3f800000;
            local_20a->f10 = 0x10101010;
            local_20a->f14 = -0x1000000;
            *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
            local_Ck = arg0->f00;
            local_10o = arg0->f02 + arg0->f06 + (-1);
            local_4i = arg0->f04 - 1;
            local_8i = 1;
            local_24p = (S_006ECBCC_m24 *)D_00DB25E8->f70;
            local_24p->f00 = (float)local_Ck;
            local_24p->f04 = (float)local_10o;
            local_24p->f08 = *(int *)&arg1;
            local_24p->f0C = 0x3f800000;
            local_24p->f10 = 0x70707070;
            local_24p->f14 = -0x1000000;
            local_28c = (S_006ECBCC_m28 *)((int)D_00DB25E8->f70 + 32);
            local_28c->f00 = (float)local_Ck;
            local_28c->f04 = (float)local_10o + (float)local_8i;
            local_28c->f08 = *(int *)&arg1;
            local_28c->f0C = 0x3f800000;
            local_28c->f10 = 0x70707070;
            local_28c->f14 = -0x1000000;
            local_2Cf = (S_006ECBCC_m2C *)((int)D_00DB25E8->f70 + 64);
            local_2Cf->f00 = (float)local_Ck + (float)local_4i;
            local_2Cf->f04 = (float)local_10o;
            local_2Cf->f08 = *(int *)&arg1;
            local_2Cf->f0C = 0x3f800000;
            local_2Cf->f10 = 0x70707070;
            local_2Cf->f14 = -0x1000000;
            local_30b = (S_006ECBCC_m30 *)((int)D_00DB25E8->f70 + 96);
            local_30b->f00 = (float)local_Ck + (float)local_4i;
            local_30b->f04 = (float)local_10o + (float)local_8i;
            local_30b->f08 = *(int *)&arg1;
            local_30b->f0C = 0x3f800000;
            local_30b->f10 = 0x70707070;
            local_30b->f14 = -0x1000000;
            *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
            local_Ck = arg0->f00;
            local_10o = arg0->f02;
            local_4i = 1;
            local_8i = arg0->f06 - 1;
            local_34e = (S_006ECBCC_m34 *)D_00DB25E8->f70;
            local_34e->f00 = (float)local_Ck;
            local_34e->f04 = (float)local_10o;
            local_34e->f08 = *(int *)&arg1;
            local_34e->f0C = 0x3f800000;
            local_34e->f10 = 0x20202020;
            local_34e->f14 = -0x1000000;
            local_38d = (S_006ECBCC_m38 *)((int)D_00DB25E8->f70 + 32);
            local_38d->f00 = (float)local_Ck;
            local_38d->f04 = (float)local_10o + (float)local_8i;
            local_38d->f08 = *(int *)&arg1;
            local_38d->f0C = 0x3f800000;
            local_38d->f10 = 0x20202020;
            local_38d->f14 = -0x1000000;
            local_3Cg = (S_006ECBCC_m3C *)((int)D_00DB25E8->f70 + 64);
            local_3Cg->f00 = (float)local_Ck + (float)local_4i;
            local_3Cg->f04 = (float)local_10o;
            local_3Cg->f08 = *(int *)&arg1;
            local_3Cg->f0C = 0x3f800000;
            local_3Cg->f10 = 0x20202020;
            local_3Cg->f14 = -0x1000000;
            local_40g = (S_006ECBCC_m40 *)((int)D_00DB25E8->f70 + 96);
            local_40g->f00 = (float)local_Ck + (float)local_4i;
            local_40g->f04 = (float)local_10o + (float)local_8i;
            local_40g->f08 = *(int *)&arg1;
            local_40g->f0C = 0x3f800000;
            local_40g->f10 = 0x20202020;
            local_40g->f14 = -0x1000000;
            *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
            local_Ck = arg0->f00 + arg0->f04 + (-1);
            local_10o = arg0->f02;
            local_4i = 1;
            local_8i = arg0->f06;
            local_44f = (S_006ECBCC_m44 *)D_00DB25E8->f70;
            local_44f->f00 = (float)local_Ck;
            local_44f->f04 = (float)local_10o;
            local_44f->f08 = *(int *)&arg1;
            local_44f->f0C = 0x3f800000;
            local_44f->f10 = 0x70707070;
            local_44f->f14 = -0x1000000;
            local_48e = (S_006ECBCC_m48 *)((int)D_00DB25E8->f70 + 32);
            local_48e->f00 = (float)local_Ck;
            local_48e->f04 = (float)local_10o + (float)local_8i;
            local_48e->f08 = *(int *)&arg1;
            local_48e->f0C = 0x3f800000;
            local_48e->f10 = 0x70707070;
            local_48e->f14 = -0x1000000;
            local_4Ck = (S_006ECBCC_m4C *)((int)D_00DB25E8->f70 + 64);
            local_4Ck->f00 = (float)local_Ck + (float)local_4i;
            local_4Ck->f04 = (float)local_10o;
            local_4Ck->f08 = *(int *)&arg1;
            local_4Ck->f0C = 0x3f800000;
            local_4Ck->f10 = 0x70707070;
            local_4Ck->f14 = -0x1000000;
            local_50h = (S_006ECBCC_m50 *)((int)D_00DB25E8->f70 + 96);
            local_50h->f00 = (float)local_Ck + (float)local_4i;
            local_50h->f04 = (float)local_10o + (float)local_8i;
            local_50h->f08 = *(int *)&arg1;
            local_50h->f0C = 0x3f800000;
            local_50h->f10 = 0x70707070;
            local_50h->f14 = -0x1000000;
            *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
            local_Ck = arg0->f00;
            local_10o = arg0->f02;
            local_4i = arg0->f04;
            local_8i = arg0->f06;
            local_54g = (S_006ECBCC_m54 *)D_00DB25E8->f70;
            local_54g->f00 = (float)local_Ck;
            local_54g->f04 = (float)local_10o;
            local_54g->f08 = *(int *)&arg1;
            local_54g->f0C = 0x3f800000;
            local_54g->f10 = 0x50505050;
            local_54g->f14 = -0x1000000;
            local_58j = (S_006ECBCC_m58 *)((int)D_00DB25E8->f70 + 32);
            local_58j->f00 = (float)local_Ck;
            local_58j->f04 = (float)local_10o + (float)local_8i;
            local_58j->f08 = *(int *)&arg1;
            local_58j->f0C = 0x3f800000;
            local_58j->f10 = 0x50505050;
            local_58j->f14 = -0x1000000;
            local_5Cm = (S_006ECBCC_m5C *)((int)D_00DB25E8->f70 + 64);
            local_5Cm->f00 = (float)local_Ck + (float)local_4i;
            local_5Cm->f04 = (float)local_10o;
            local_5Cm->f08 = *(int *)&arg1;
            local_5Cm->f0C = 0x3f800000;
            local_5Cm->f10 = 0x50505050;
            local_5Cm->f14 = -0x1000000;
            local_60i = (S_006ECBCC_m60 *)((int)D_00DB25E8->f70 + 96);
            local_60i->f00 = (float)local_Ck + (float)local_4i;
            local_60i->f04 = (float)local_10o + (float)local_8i;
            local_60i->f08 = *(int *)&arg1;
            local_60i->f0C = 0x3f800000;
            local_60i->f10 = 0x50505050;
            local_60i->f14 = -0x1000000;
        }
    }
}

/* @draft 0x006ED2FB ff7 func_006ED2FB */
void func_006ED2FB(S_006ED2FB_8 *arg0, int arg1)
{
    if (!func_006C3DB2()) {
    } else {
        func_006716A4(arg0->f00, arg0->f02, arg0->f04 - 1, 1, -0x5f0f0f10, 0, arg1, D_00DB25E4);
        func_006716A4(arg0->f00, arg0->f02 + arg0->f06 + (-1), arg0->f04 - 1, 1, -0x5fbfbfc0, 0, arg1, D_00DB25E4);
        func_006716A4(arg0->f00, arg0->f02, 1, arg0->f06 - 1, -0x5f373738, 0, arg1, D_00DB25E4);
        func_006716A4(arg0->f00 + arg0->f04 + (-1), arg0->f02, 1, arg0->f06, -0x5f8f8f90, 0, arg1, D_00DB25E4);
        func_006716A4(arg0->f00, arg0->f02, arg0->f04, arg0->f06, -0x5f5f5f60, 0, arg1, D_00DB25E4);
    }
}

/* @draft 0x006ED430 ff7 func_006ED430 */
void func_006ED430(S_006ED430_8 *arg0, int arg1)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e[2];
    s16 local_4i[2];

    if (!func_006C3DB2()) {
    } else {
        local_Cd = arg0->f0C * arg0->f00 / arg0->f02;
        local_10i = arg0->f0C * arg0->f04 / arg0->f02;
        local_8e[0] = arg0->f06;
        local_8e[1] = arg0->f08 + local_10i;
        local_4i[0] = arg0->f0A - 1;
        local_4i[1] = local_Cd + 1;
        func_006ED2FB((S_006ED2FB_8 *)(int)local_8e, arg1);
        local_8e[0] = arg0->f06;
        local_8e[1] = arg0->f08;
        local_4i[0] = arg0->f0A;
        local_4i[1] = arg0->f0C;
        ((int (*)(int, int))func_006ECBCC)((int)local_8e, arg1);
    }
}

/* @draft 0x006ED506 ff7 func_006ED506 */
void func_006ED506(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int local_24g;
    S_006ED506_m20 *local_20d;
    S_006ED506_m1C *local_1Ch;
    S_006ED506_m18 *local_18c;
    S_006ED506_m14 *local_14p;
    S_006ED506_m10 *local_10a;
    S_006ED506_mC *local_Cj;
    S_006ED506_m8 *local_8h;
    S_006ED506_m4 *local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (func_0066DC3B(2, D_00DB25E0)) {
            local_4i = (S_006ED506_m4 *)D_00DB25E0->f70;
            local_4i->f00 = (float)arg0;
            local_4i->f04 = (float)arg1 + (float)(local_24g = arg3 / 2);
            local_4i->f08 = arg5;
            local_4i->f0C = 0x3f800000;
            local_4i->f10 = -0x6f7f7f80;
            local_4i->f14 = -0x1000000;
            local_8h = (S_006ED506_m8 *)((int)D_00DB25E0->f70 + 32);
            local_8h->f00 = (float)arg0;
            local_8h->f04 = (float)arg1 + (float)arg3;
            local_8h->f08 = arg5;
            local_8h->f0C = 0x3f800000;
            local_8h->f10 = arg4;
            local_8h->f14 = -0x1000000;
            local_Cj = (S_006ED506_mC *)((int)D_00DB25E0->f70 + 64);
            local_Cj->f00 = (float)arg0 + (float)arg2;
            local_Cj->f04 = (float)arg1 + (float)(local_28i = arg3 / 2);
            local_Cj->f08 = arg5;
            local_Cj->f0C = 0x3f800000;
            local_Cj->f10 = -0x6f7f7f80;
            local_Cj->f14 = -0x1000000;
            local_10a = (S_006ED506_m10 *)((int)D_00DB25E0->f70 + 96);
            local_10a->f00 = (float)arg0 + (float)arg2;
            local_10a->f04 = (float)arg1 + (float)arg3;
            local_10a->f08 = arg5;
            local_10a->f0C = 0x3f800000;
            local_10a->f10 = arg4;
            local_10a->f14 = -0x1000000;
            *(int *)((char *)D_00DB25E0 + 112) += (int)D_00DB25E0->f40;
            local_14p = (S_006ED506_m14 *)D_00DB25E0->f70;
            local_14p->f00 = (float)arg0;
            local_14p->f04 = (float)arg1;
            local_14p->f08 = arg5;
            local_14p->f0C = 0x3f800000;
            local_14p->f10 = -0x70000000;
            local_14p->f14 = -0x1000000;
            local_18c = (S_006ED506_m18 *)((int)D_00DB25E0->f70 + 32);
            local_18c->f00 = (float)arg0;
            local_18c->f04 = (float)arg1 + (float)(local_2Ck = arg3 / 2);
            local_18c->f08 = arg5;
            local_18c->f0C = 0x3f800000;
            local_18c->f10 = arg4;
            local_18c->f14 = -0x1000000;
            local_1Ch = (S_006ED506_m1C *)((int)D_00DB25E0->f70 + 64);
            local_1Ch->f00 = (float)arg0 + (float)arg2;
            local_1Ch->f04 = (float)arg1;
            local_1Ch->f08 = arg5;
            local_1Ch->f0C = 0x3f800000;
            local_1Ch->f10 = -0x70000000;
            local_1Ch->f14 = -0x1000000;
            local_20d = (S_006ED506_m20 *)((int)D_00DB25E0->f70 + 96);
            local_20d->f00 = (float)arg0 + (float)arg2;
            local_20d->f04 = (float)arg1 + (float)(local_30k = arg3 / 2);
            local_20d->f08 = arg5;
            local_20d->f0C = 0x3f800000;
            local_20d->f10 = arg4;
            local_20d->f14 = -0x1000000;
        }
    }
}

/* @draft 0x006ED7C7 ff7 func_006ED7C7 */
void func_006ED7C7(int arg0, int arg1, int arg2, int arg3)
{
    int local_68i;
    int local_64j;
    int local_60j;
    int local_5Cj;
    S_006ED7C7_m58 *local_58h;
    S_006ED7C7_m54 *local_54h;
    S_006ED7C7_m50 *local_50e;
    S_006ED7C7_m4C *local_4Ch;
    S_006ED7C7_m48 *local_48f;
    S_006ED7C7_m44 *local_44c;
    S_006ED7C7_m40 *local_40;
    S_006ED7C7_m3C *local_3Ch;
    int local_38d;
    int local_34b;
    int local_30c[1];
    int local_2Cf;
    int local_28p[1];
    S_006ED7C7_m24 *local_24a;
    S_006ED7C7_m20 *local_20a;
    S_006ED7C7_m1C *local_1Ca;
    S_006ED7C7_m18 *local_18n;
    S_006ED7C7_m14 *local_14o;
    S_006ED7C7_m10 *local_10l;
    S_006ED7C7_mC *local_Ck;
    S_006ED7C7_m8 *local_8i;
    int local_4i;

    if (!func_006C3DB2()) {
    } else {
        local_4i = 0x3e99999a;
        if (D_00DB2654) {
            if (func_0066DC3B(2, D_00DB25DC)) {
                local_8i = (S_006ED7C7_m8 *)D_00DB25DC->f70;
                local_8i->f00 = (float)arg0;
                local_8i->f04 = (float)arg1;
                local_8i->f08 = local_4i;
                local_8i->f0C = 0x3f800000;
                local_8i->f10 = -0x1000000;
                local_8i->f14 = -0x1000000;
                local_Ck = (S_006ED7C7_mC *)((int)D_00DB25DC->f70 + 32);
                local_Ck->f00 = (float)arg0;
                local_Ck->f04 = (float)arg1 + (float)(local_5Cj = arg3 / 3);
                local_Ck->f08 = local_4i;
                local_Ck->f0C = 0x3f800000;
                local_Ck->f10 = 0;
                local_Ck->f14 = -0x1000000;
                local_10l = (S_006ED7C7_m10 *)((int)D_00DB25DC->f70 + 64);
                local_10l->f00 = (float)arg0 + (float)arg2;
                local_10l->f04 = (float)arg1;
                local_10l->f08 = local_4i;
                local_10l->f0C = 0x3f800000;
                local_10l->f10 = -0x1000000;
                local_10l->f14 = -0x1000000;
                local_14o = (S_006ED7C7_m14 *)((int)D_00DB25DC->f70 + 96);
                local_14o->f00 = (float)arg0 + (float)arg2;
                local_14o->f04 = (float)arg1 + (float)(local_60j = arg3 / 3);
                local_14o->f08 = local_4i;
                local_14o->f0C = 0x3f800000;
                local_14o->f10 = 0;
                local_14o->f14 = -0x1000000;
                *(int *)((char *)D_00DB25DC + 112) += (int)D_00DB25DC->f40;
                local_18n = (S_006ED7C7_m18 *)D_00DB25DC->f70;
                local_18n->f00 = (float)arg0;
                local_18n->f04 = (float)arg1 + (float)arg3 - (float)(local_64j = arg3 / 3);
                local_18n->f08 = local_4i;
                local_18n->f0C = 0x3f800000;
                local_18n->f10 = 0;
                local_18n->f14 = -0x1000000;
                local_1Ca = (S_006ED7C7_m1C *)((int)D_00DB25DC->f70 + 32);
                local_1Ca->f00 = (float)arg0;
                local_1Ca->f04 = (float)arg1 + (float)arg3;
                local_1Ca->f08 = local_4i;
                local_1Ca->f0C = 0x3f800000;
                local_1Ca->f10 = -0x1000000;
                local_1Ca->f14 = -0x1000000;
                local_20a = (S_006ED7C7_m20 *)((int)D_00DB25DC->f70 + 64);
                local_20a->f00 = (float)arg0 + (float)arg2;
                local_20a->f04 = (float)arg1 + (float)arg3 - (float)(local_68i = arg3 / 3);
                local_20a->f08 = local_4i;
                local_20a->f0C = 0x3f800000;
                local_20a->f10 = 0;
                local_20a->f14 = -0x1000000;
                local_24a = (S_006ED7C7_m24 *)((int)D_00DB25DC->f70 + 96);
                local_24a->f00 = (float)arg0 + (float)arg2;
                local_24a->f04 = (float)arg1 + (float)arg3;
                local_24a->f08 = local_4i;
                local_24a->f0C = 0x3f800000;
                local_24a->f10 = -0x1000000;
                local_24a->f14 = -0x1000000;
            }
        } else {
            if (func_0066DC3B(32, D_00DB25E8)) {
                local_30c[0] = 0;
                local_28p[0] = local_30c[0];
                for (local_2Cf = 0; local_2Cf < 16; local_2Cf++) {
                    local_38d = local_2Cf * 2;
                    local_34b = local_38d + 2;
                    *(u8 *)((char *)local_28p + 3) = 224 - local_2Cf * 14;
                    *(u8 *)((char *)local_30c + 3) = local_2Cf * 14;
                    local_3Ch = (S_006ED7C7_m3C *)D_00DB25E8->f70;
                    local_3Ch->f00 = (float)arg0;
                    local_3Ch->f04 = (float)arg1 + (float)local_38d;
                    local_3Ch->f08 = local_4i;
                    local_3Ch->f0C = 0x3f800000;
                    local_3Ch->f10 = local_28p[0];
                    local_3Ch->f14 = -0x1000000;
                    local_40 = (S_006ED7C7_m40 *)((int)D_00DB25E8->f70 + 32);
                    local_40->f00 = (float)arg0;
                    local_40->f04 = (float)arg1 + (float)local_34b;
                    local_40->f08 = local_4i;
                    local_40->f0C = 0x3f800000;
                    local_40->f10 = local_28p[0];
                    local_40->f14 = -0x1000000;
                    local_44c = (S_006ED7C7_m44 *)((int)D_00DB25E8->f70 + 64);
                    local_44c->f00 = (float)arg0 + (float)arg2;
                    local_44c->f04 = (float)arg1 + (float)local_38d;
                    local_44c->f08 = local_4i;
                    local_44c->f0C = 0x3f800000;
                    local_44c->f10 = local_28p[0];
                    local_44c->f14 = -0x1000000;
                    local_48f = (S_006ED7C7_m48 *)((int)D_00DB25E8->f70 + 96);
                    local_48f->f00 = (float)arg0 + (float)arg2;
                    local_48f->f04 = (float)arg1 + (float)local_34b;
                    local_48f->f08 = local_4i;
                    local_48f->f0C = 0x3f800000;
                    local_48f->f10 = local_28p[0];
                    local_48f->f14 = -0x1000000;
                    *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
                    local_4Ch = (S_006ED7C7_m4C *)D_00DB25E8->f70;
                    local_4Ch->f00 = (float)arg0;
                    local_4Ch->f04 = (float)arg1 + (float)arg3 - (float)local_34b;
                    local_4Ch->f08 = local_4i;
                    local_4Ch->f0C = 0x3f800000;
                    local_4Ch->f10 = local_28p[0];
                    local_4Ch->f14 = -0x1000000;
                    local_50e = (S_006ED7C7_m50 *)((int)D_00DB25E8->f70 + 32);
                    local_50e->f00 = (float)arg0;
                    local_50e->f04 = (float)arg1 + (float)arg3 - (float)local_38d;
                    local_50e->f08 = local_4i;
                    local_50e->f0C = 0x3f800000;
                    local_50e->f10 = local_28p[0];
                    local_50e->f14 = -0x1000000;
                    local_54h = (S_006ED7C7_m54 *)((int)D_00DB25E8->f70 + 64);
                    local_54h->f00 = (float)arg0 + (float)arg2;
                    local_54h->f04 = (float)arg1 + (float)arg3 - (float)local_34b;
                    local_54h->f08 = local_4i;
                    local_54h->f0C = 0x3f800000;
                    local_54h->f10 = local_28p[0];
                    local_54h->f14 = -0x1000000;
                    local_58h = (S_006ED7C7_m58 *)((int)D_00DB25E8->f70 + 96);
                    local_58h->f00 = (float)arg0 + (float)arg2;
                    local_58h->f04 = (float)arg1 + (float)arg3 - (float)local_38d;
                    local_58h->f08 = local_4i;
                    local_58h->f0C = 0x3f800000;
                    local_58h->f10 = local_28p[0];
                    local_58h->f14 = -0x1000000;
                    if (local_2Cf != 16) {
                        *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
                    }
                }
            }
        }
    }
}

/* @draft 0x006EDDBB ff7 func_006EDDBB */
void func_006EDDBB(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9)
{
    S_006EDDBB_mD8 *local_D8a;
    S_006EDDBB_mD4 *local_D4a;
    S_006EDDBB_mD0 *local_D0b;
    S_006EDDBB_mCC *local_CCf;
    S_006EDDBB_mC8 *local_C8b;
    S_006EDDBB_mC4 *local_C4c;
    S_006EDDBB_mC0 *local_C0p;
    S_006EDDBB_mBC *local_BC;
    S_006EDDBB_mB8 *local_B8p;
    S_006EDDBB_mB4 *local_B4p;
    S_006EDDBB_mB0 *local_B0a;
    S_006EDDBB_mAC *local_ACd;
    S_006EDDBB_mA8 *local_A8;
    S_006EDDBB_mA4 *local_A4n;
    S_006EDDBB_mA0 *local_A0n;
    S_006EDDBB_m9C *local_9Cg;
    S_006EDDBB_m98 *local_98e;
    S_006EDDBB_m94 *local_94e;
    S_006EDDBB_m90 *local_90e;
    S_006EDDBB_m8C *local_8Ch;
    S_006EDDBB_m88 *local_88b;
    S_006EDDBB_m84 *local_84b;
    S_006EDDBB_m80 *local_80;
    S_006EDDBB_m7C *local_7Cg;
    S_006EDDBB_m78 *local_78c;
    S_006EDDBB_m74 *local_74d;
    S_006EDDBB_m70 *local_70d;
    S_006EDDBB_m6C *local_6Cd;
    S_006EDDBB_m68 *local_68a;
    S_006EDDBB_m64 *local_64a;
    S_006EDDBB_m60 *local_60b;
    S_006EDDBB_m5C *local_5Ce;
    S_006EDDBB_m58 *local_58b;
    S_006EDDBB_m54 *local_54o;
    S_006EDDBB_m50 *local_50;
    S_006EDDBB_m4C *local_4Cb;
    s16 local_48o;
    s16 local_44p;
    float local_40a;
    float local_3Cd;
    s16 local_38m;
    s16 local_34n;
    s16 local_30n;
    float local_2Cb;
    s16 local_28o;
    float local_24o;
    s16 local_20o;
    s16 local_1Co;
    s16 local_18l;
    s16 local_14;
    S_00428FFC_mC *local_10m;
    s16 local_Cl;
    s16 local_8i;
    s16 local_4i;

    if (!func_006C3DB2()) {
        return;
    }
    arg2 *= 2;
    arg3 *= 2;
    arg4 *= 2;
    arg5 *= 2;
    local_1Co = arg2 >= 256;
    local_20o = arg2 + arg4 > 256;
    local_34n = arg3 >= 256;
    local_38m = arg3 + arg5 > 256;
    if (local_1Co == local_20o && local_34n == local_38m) {
        local_48o = local_1Co * 2 | local_34n;
        switch ((u32)local_48o) {
        case 0:
            local_28o = arg2;
            local_44p = arg3;
            if (arg7) {
                local_10m = D_00DB25C8;
            } else {
                local_10m = D_00DB25B0;
            }
            break;
        case 1:
            local_28o = arg2;
            local_44p = arg3 - 256;
            if (arg7) {
                local_10m = D_00DB25D0;
            } else {
                local_10m = D_00DB25B8;
            }
            break;
        case 2:
            local_28o = arg2 - 256;
            local_44p = arg3;
            if (arg7) {
                local_10m = D_00DB25CC;
            } else {
                local_10m = D_00DB25B4;
            }
            break;
        case 3:
            local_28o = arg2 - 256;
            local_44p = arg3 - 256;
            if (arg7) {
                local_10m = D_00DB25D4;
            } else {
                local_10m = D_00DB25BC;
            }
        }
        if (func_0066DC3B(1, local_10m)) {
            local_24o = (float)local_28o * 0.00390625f;
            local_2Cb = (float)local_44p * 0.00390625f;
            local_3Cd = (float)arg4 * 0.00390625f;
            local_40a = (float)arg5 * 0.00390625f;
            local_4Cb = (S_006EDDBB_m4C *)local_10m->f70;
            local_4Cb->f00 = (float)arg0;
            local_4Cb->f04 = (float)arg1;
            local_4Cb->f08 = arg9;
            local_4Cb->f0C = 0x3f800000;
            local_4Cb->f10 = -0x7f000001;
            local_4Cb->f14 = -0x1000000;
            local_4Cb->f18 = *(int *)&local_24o;
            local_4Cb->f1C = *(int *)&local_2Cb;
            local_50 = (S_006EDDBB_m50 *)((int)local_10m->f70 + 32);
            local_50->f00 = (float)arg0;
            local_50->f04 = (float)arg1 + (float)arg5;
            local_50->f08 = arg9;
            local_50->f0C = 0x3f800000;
            local_50->f10 = -0x7f000001;
            local_50->f14 = -0x1000000;
            local_50->f18 = *(int *)&local_24o;
            local_50->f1C = local_2Cb + local_40a;
            local_54o = (S_006EDDBB_m54 *)((int)local_10m->f70 + 64);
            local_54o->f00 = (float)arg0 + (float)arg4;
            local_54o->f04 = (float)arg1;
            local_54o->f08 = arg9;
            local_54o->f0C = 0x3f800000;
            local_54o->f10 = -0x7f000001;
            local_54o->f14 = -0x1000000;
            local_54o->f18 = local_24o + local_3Cd;
            local_54o->f1C = *(int *)&local_2Cb;
            local_58b = (S_006EDDBB_m58 *)((int)local_10m->f70 + 96);
            local_58b->f00 = (float)arg0 + (float)arg4;
            local_58b->f04 = (float)arg1 + (float)arg5;
            local_58b->f08 = arg9;
            local_58b->f0C = 0x3f800000;
            local_58b->f10 = -0x7f000001;
            local_58b->f14 = -0x1000000;
            local_58b->f18 = local_24o + local_3Cd;
            local_58b->f1C = local_2Cb + local_40a;
            *local_10m->f78 = arg6;
            local_10m->f7C = (S_00428FFC_mC *)arg6;
        }
    } else {
        if (!local_1Co && local_20o) {
            if (local_34n) {
                local_48o = 2;
            } else if (local_38m) {
                local_48o = 5;
            } else {
                local_48o = 1;
            }
        } else if (local_1Co) {
            local_48o = 4;
        } else {
            local_48o = 3;
        }
        switch ((u32)local_48o) {
        case 1:
        case 2:
            local_28o = arg2;
            local_44p = arg3;
            local_8i = 256 - arg2;
            local_14 = arg5;
            local_30n = 0;
            local_4i = arg3;
            local_Cl = arg2 + arg4 + (-256);
            local_18l = arg5;
            if (arg7) {
                local_10m = local_48o == 1 ? D_00DB25C8 : D_00DB25D0;
            } else {
                local_10m = local_48o == 1 ? D_00DB25B0 : D_00DB25B8;
            }
            if (func_0066DC3B(1, local_10m)) {
                local_24o = (float)local_28o * 0.00390625f;
                local_2Cb = (float)local_44p * 0.00390625f;
                local_3Cd = (float)local_8i * 0.00390625f;
                local_40a = (float)local_14 * 0.00390625f;
                local_5Ce = (S_006EDDBB_m5C *)local_10m->f70;
                local_5Ce->f00 = (float)arg0;
                local_5Ce->f04 = (float)arg1;
                local_5Ce->f08 = arg9;
                local_5Ce->f0C = 0x3f800000;
                local_5Ce->f10 = -0x7f000001;
                local_5Ce->f14 = -0x1000000;
                local_5Ce->f18 = *(int *)&local_24o;
                local_5Ce->f1C = *(int *)&local_2Cb;
                local_60b = (S_006EDDBB_m60 *)((int)local_10m->f70 + 32);
                local_60b->f00 = (float)arg0;
                local_60b->f04 = (float)arg1 + (float)local_14;
                local_60b->f08 = arg9;
                local_60b->f0C = 0x3f800000;
                local_60b->f10 = -0x7f000001;
                local_60b->f14 = -0x1000000;
                local_60b->f18 = *(int *)&local_24o;
                local_60b->f1C = local_2Cb + local_40a;
                local_64a = (S_006EDDBB_m64 *)((int)local_10m->f70 + 64);
                local_64a->f00 = (float)arg0 + (float)local_8i;
                local_64a->f04 = (float)arg1;
                local_64a->f08 = arg9;
                local_64a->f0C = 0x3f800000;
                local_64a->f10 = -0x7f000001;
                local_64a->f14 = -0x1000000;
                local_64a->f18 = local_24o + local_3Cd;
                local_64a->f1C = *(int *)&local_2Cb;
                local_68a = (S_006EDDBB_m68 *)((int)local_10m->f70 + 96);
                local_68a->f00 = (float)arg0 + (float)local_8i;
                local_68a->f04 = (float)arg1 + (float)local_14;
                local_68a->f08 = arg9;
                local_68a->f0C = 0x3f800000;
                local_68a->f10 = -0x7f000001;
                local_68a->f14 = -0x1000000;
                local_68a->f18 = local_24o + local_3Cd;
                local_68a->f1C = local_2Cb + local_40a;
                *local_10m->f78 = arg6;
                local_10m->f7C = (S_00428FFC_mC *)arg6;
            }
            if (arg7) {
                local_10m = local_48o == 1 ? D_00DB25CC : D_00DB25D4;
            } else {
                local_10m = local_48o == 1 ? D_00DB25B4 : D_00DB25BC;
            }
            if (func_0066DC3B(1, local_10m)) {
                local_24o = (float)local_30n * 0.00390625f;
                local_2Cb = (float)local_4i * 0.00390625f;
                local_3Cd = (float)local_Cl * 0.00390625f;
                local_40a = (float)local_18l * 0.00390625f;
                arg0 += local_8i;
                local_6Cd = (S_006EDDBB_m6C *)local_10m->f70;
                local_6Cd->f00 = (float)arg0;
                local_6Cd->f04 = (float)arg1;
                local_6Cd->f08 = arg9;
                local_6Cd->f0C = 0x3f800000;
                local_6Cd->f10 = -0x7f000001;
                local_6Cd->f14 = -0x1000000;
                local_6Cd->f18 = *(int *)&local_24o;
                local_6Cd->f1C = *(int *)&local_2Cb;
                local_70d = (S_006EDDBB_m70 *)((int)local_10m->f70 + 32);
                local_70d->f00 = (float)arg0;
                local_70d->f04 = (float)arg1 + (float)local_18l;
                local_70d->f08 = arg9;
                local_70d->f0C = 0x3f800000;
                local_70d->f10 = -0x7f000001;
                local_70d->f14 = -0x1000000;
                local_70d->f18 = *(int *)&local_24o;
                local_70d->f1C = local_2Cb + local_40a;
                local_74d = (S_006EDDBB_m74 *)((int)local_10m->f70 + 64);
                local_74d->f00 = (float)arg0 + (float)local_Cl;
                local_74d->f04 = (float)arg1;
                local_74d->f08 = arg9;
                local_74d->f0C = 0x3f800000;
                local_74d->f10 = -0x7f000001;
                local_74d->f14 = -0x1000000;
                local_74d->f18 = local_24o + local_3Cd;
                local_74d->f1C = *(int *)&local_2Cb;
                local_78c = (S_006EDDBB_m78 *)((int)local_10m->f70 + 96);
                local_78c->f00 = (float)arg0 + (float)local_Cl;
                local_78c->f04 = (float)arg1 + (float)local_18l;
                local_78c->f08 = arg9;
                local_78c->f0C = 0x3f800000;
                local_78c->f10 = -0x7f000001;
                local_78c->f14 = -0x1000000;
                local_78c->f18 = local_24o + local_3Cd;
                local_78c->f1C = local_2Cb + local_40a;
                *local_10m->f78 = arg6;
                local_10m->f7C = (S_00428FFC_mC *)arg6;
            }
            break;
        case 3:
        case 4:
            local_28o = arg2;
            local_44p = arg3;
            local_8i = arg4;
            local_14 = 256 - arg3;
            local_30n = arg2;
            local_4i = 0;
            local_Cl = arg4;
            local_18l = arg3 + arg5 + (-256);
            if (arg7) {
                local_10m = local_48o == 3 ? D_00DB25C8 : D_00DB25CC;
            } else {
                local_10m = local_48o == 3 ? D_00DB25B0 : D_00DB25B4;
            }
            if (func_0066DC3B(1, local_10m)) {
                local_24o = (float)local_28o * 0.00390625f;
                local_2Cb = (float)local_44p * 0.00390625f;
                local_3Cd = (float)local_8i * 0.00390625f;
                local_40a = (float)local_14 * 0.00390625f;
                local_7Cg = (S_006EDDBB_m7C *)local_10m->f70;
                local_7Cg->f00 = (float)arg0;
                local_7Cg->f04 = (float)arg1;
                local_7Cg->f08 = arg9;
                local_7Cg->f0C = 0x3f800000;
                local_7Cg->f10 = -0x7f000001;
                local_7Cg->f14 = -0x1000000;
                local_7Cg->f18 = *(int *)&local_24o;
                local_7Cg->f1C = *(int *)&local_2Cb;
                local_80 = (S_006EDDBB_m80 *)((int)local_10m->f70 + 32);
                local_80->f00 = (float)arg0;
                local_80->f04 = (float)arg1 + (float)local_14;
                local_80->f08 = arg9;
                local_80->f0C = 0x3f800000;
                local_80->f10 = -0x7f000001;
                local_80->f14 = -0x1000000;
                local_80->f18 = *(int *)&local_24o;
                local_80->f1C = local_2Cb + local_40a;
                local_84b = (S_006EDDBB_m84 *)((int)local_10m->f70 + 64);
                local_84b->f00 = (float)arg0 + (float)local_8i;
                local_84b->f04 = (float)arg1;
                local_84b->f08 = arg9;
                local_84b->f0C = 0x3f800000;
                local_84b->f10 = -0x7f000001;
                local_84b->f14 = -0x1000000;
                local_84b->f18 = local_24o + local_3Cd;
                local_84b->f1C = *(int *)&local_2Cb;
                local_88b = (S_006EDDBB_m88 *)((int)local_10m->f70 + 96);
                local_88b->f00 = (float)arg0 + (float)local_8i;
                local_88b->f04 = (float)arg1 + (float)local_14;
                local_88b->f08 = arg9;
                local_88b->f0C = 0x3f800000;
                local_88b->f10 = -0x7f000001;
                local_88b->f14 = -0x1000000;
                local_88b->f18 = local_24o + local_3Cd;
                local_88b->f1C = local_2Cb + local_40a;
                *local_10m->f78 = arg6;
                local_10m->f7C = (S_00428FFC_mC *)arg6;
            }
            if (arg7) {
                local_10m = local_48o == 3 ? D_00DB25D0 : D_00DB25D4;
            } else {
                local_10m = local_48o == 3 ? D_00DB25B8 : D_00DB25BC;
            }
            if (func_0066DC3B(1, local_10m)) {
                local_24o = (float)local_30n * 0.00390625f;
                local_2Cb = (float)local_4i * 0.00390625f;
                local_3Cd = (float)local_Cl * 0.00390625f;
                local_40a = (float)local_18l * 0.00390625f;
                arg1 += local_14;
                local_8Ch = (S_006EDDBB_m8C *)local_10m->f70;
                local_8Ch->f00 = (float)arg0;
                local_8Ch->f04 = (float)arg1;
                local_8Ch->f08 = arg9;
                local_8Ch->f0C = 0x3f800000;
                local_8Ch->f10 = -0x7f000001;
                local_8Ch->f14 = -0x1000000;
                local_8Ch->f18 = *(int *)&local_24o;
                local_8Ch->f1C = *(int *)&local_2Cb;
                local_90e = (S_006EDDBB_m90 *)((int)local_10m->f70 + 32);
                local_90e->f00 = (float)arg0;
                local_90e->f04 = (float)arg1 + (float)local_18l;
                local_90e->f08 = arg9;
                local_90e->f0C = 0x3f800000;
                local_90e->f10 = -0x7f000001;
                local_90e->f14 = -0x1000000;
                local_90e->f18 = *(int *)&local_24o;
                local_90e->f1C = local_2Cb + local_40a;
                local_94e = (S_006EDDBB_m94 *)((int)local_10m->f70 + 64);
                local_94e->f00 = (float)arg0 + (float)local_Cl;
                local_94e->f04 = (float)arg1;
                local_94e->f08 = arg9;
                local_94e->f0C = 0x3f800000;
                local_94e->f10 = -0x7f000001;
                local_94e->f14 = -0x1000000;
                local_94e->f18 = local_24o + local_3Cd;
                local_94e->f1C = *(int *)&local_2Cb;
                local_98e = (S_006EDDBB_m98 *)((int)local_10m->f70 + 96);
                local_98e->f00 = (float)arg0 + (float)local_Cl;
                local_98e->f04 = (float)arg1 + (float)local_18l;
                local_98e->f08 = arg9;
                local_98e->f0C = 0x3f800000;
                local_98e->f10 = -0x7f000001;
                local_98e->f14 = -0x1000000;
                local_98e->f18 = local_24o + local_3Cd;
                local_98e->f1C = local_2Cb + local_40a;
                *local_10m->f78 = arg6;
                local_10m->f7C = (S_00428FFC_mC *)arg6;
            }
            break;
        case 5:
            local_28o = arg2;
            local_44p = arg3;
            local_8i = 256 - arg2;
            local_14 = 256 - arg3;
            local_30n = 0;
            local_4i = arg3;
            local_Cl = arg2 + arg4 + (-256);
            local_18l = 256 - arg3;
            if (arg7) {
                local_10m = D_00DB25C8;
            } else {
                local_10m = D_00DB25B0;
            }
            if (func_0066DC3B(1, local_10m)) {
                local_24o = (float)local_28o * 0.00390625f;
                local_2Cb = (float)local_44p * 0.00390625f;
                local_3Cd = (float)local_8i * 0.00390625f;
                local_40a = (float)local_14 * 0.00390625f;
                local_9Cg = (S_006EDDBB_m9C *)local_10m->f70;
                local_9Cg->f00 = (float)arg0;
                local_9Cg->f04 = (float)arg1;
                local_9Cg->f08 = arg9;
                local_9Cg->f0C = 0x3f800000;
                local_9Cg->f10 = -0x7f000001;
                local_9Cg->f14 = -0x1000000;
                local_9Cg->f18 = *(int *)&local_24o;
                local_9Cg->f1C = *(int *)&local_2Cb;
                local_A0n = (S_006EDDBB_mA0 *)((int)local_10m->f70 + 32);
                local_A0n->f00 = (float)arg0;
                local_A0n->f04 = (float)arg1 + (float)local_14;
                local_A0n->f08 = arg9;
                local_A0n->f0C = 0x3f800000;
                local_A0n->f10 = -0x7f000001;
                local_A0n->f14 = -0x1000000;
                local_A0n->f18 = *(int *)&local_24o;
                local_A0n->f1C = local_2Cb + local_40a;
                local_A4n = (S_006EDDBB_mA4 *)((int)local_10m->f70 + 64);
                local_A4n->f00 = (float)arg0 + (float)local_8i;
                local_A4n->f04 = (float)arg1;
                local_A4n->f08 = arg9;
                local_A4n->f0C = 0x3f800000;
                local_A4n->f10 = -0x7f000001;
                local_A4n->f14 = -0x1000000;
                local_A4n->f18 = local_24o + local_3Cd;
                local_A4n->f1C = *(int *)&local_2Cb;
                local_A8 = (S_006EDDBB_mA8 *)((int)local_10m->f70 + 96);
                local_A8->f00 = (float)arg0 + (float)local_8i;
                local_A8->f04 = (float)arg1 + (float)local_14;
                local_A8->f08 = arg9;
                local_A8->f0C = 0x3f800000;
                local_A8->f10 = -0x7f000001;
                local_A8->f14 = -0x1000000;
                local_A8->f18 = local_24o + local_3Cd;
                local_A8->f1C = local_2Cb + local_40a;
                *local_10m->f78 = arg6;
                local_10m->f7C = (S_00428FFC_mC *)arg6;
            }
            if (arg7) {
                local_10m = D_00DB25CC;
            } else {
                local_10m = D_00DB25B4;
            }
            if (func_0066DC3B(1, local_10m)) {
                local_24o = (float)local_30n * 0.00390625f;
                local_2Cb = (float)local_4i * 0.00390625f;
                local_3Cd = (float)local_Cl * 0.00390625f;
                local_40a = (float)local_18l * 0.00390625f;
                arg0 += local_8i;
                local_ACd = (S_006EDDBB_mAC *)local_10m->f70;
                local_ACd->f00 = (float)arg0;
                local_ACd->f04 = (float)arg1;
                local_ACd->f08 = arg9;
                local_ACd->f0C = 0x3f800000;
                local_ACd->f10 = -0x7f000001;
                local_ACd->f14 = -0x1000000;
                local_ACd->f18 = *(int *)&local_24o;
                local_ACd->f1C = *(int *)&local_2Cb;
                local_B0a = (S_006EDDBB_mB0 *)((int)local_10m->f70 + 32);
                local_B0a->f00 = (float)arg0;
                local_B0a->f04 = (float)arg1 + (float)local_18l;
                local_B0a->f08 = arg9;
                local_B0a->f0C = 0x3f800000;
                local_B0a->f10 = -0x7f000001;
                local_B0a->f14 = -0x1000000;
                local_B0a->f18 = *(int *)&local_24o;
                local_B0a->f1C = local_2Cb + local_40a;
                local_B4p = (S_006EDDBB_mB4 *)((int)local_10m->f70 + 64);
                local_B4p->f00 = (float)arg0 + (float)local_Cl;
                local_B4p->f04 = (float)arg1;
                local_B4p->f08 = arg9;
                local_B4p->f0C = 0x3f800000;
                local_B4p->f10 = -0x7f000001;
                local_B4p->f14 = -0x1000000;
                local_B4p->f18 = local_24o + local_3Cd;
                local_B4p->f1C = *(int *)&local_2Cb;
                local_B8p = (S_006EDDBB_mB8 *)((int)local_10m->f70 + 96);
                local_B8p->f00 = (float)arg0 + (float)local_Cl;
                local_B8p->f04 = (float)arg1 + (float)local_18l;
                local_B8p->f08 = arg9;
                local_B8p->f0C = 0x3f800000;
                local_B8p->f10 = -0x7f000001;
                local_B8p->f14 = -0x1000000;
                local_B8p->f18 = local_24o + local_3Cd;
                local_B8p->f1C = local_2Cb + local_40a;
                *local_10m->f78 = arg6;
                local_10m->f7C = (S_00428FFC_mC *)arg6;
            }
            arg0 -= local_8i;
            arg1 += local_14;
            local_44p = 0;
            local_14 = arg3 + arg5 + (-256);
            local_4i = 0;
            local_18l = arg3 + arg5 + (-256);
            if (arg7) {
                local_10m = D_00DB25D0;
            } else {
                local_10m = D_00DB25B8;
            }
            if (func_0066DC3B(1, local_10m)) {
                local_24o = (float)local_28o * 0.00390625f;
                local_2Cb = (float)local_44p * 0.00390625f;
                local_3Cd = (float)local_8i * 0.00390625f;
                local_40a = (float)local_14 * 0.00390625f;
                local_BC = (S_006EDDBB_mBC *)local_10m->f70;
                local_BC->f00 = (float)arg0;
                local_BC->f04 = (float)arg1;
                local_BC->f08 = arg9;
                local_BC->f0C = 0x3f800000;
                local_BC->f10 = -0x7f000001;
                local_BC->f14 = -0x1000000;
                local_BC->f18 = *(int *)&local_24o;
                local_BC->f1C = *(int *)&local_2Cb;
                local_C0p = (S_006EDDBB_mC0 *)((int)local_10m->f70 + 32);
                local_C0p->f00 = (float)arg0;
                local_C0p->f04 = (float)arg1 + (float)local_14;
                local_C0p->f08 = arg9;
                local_C0p->f0C = 0x3f800000;
                local_C0p->f10 = -0x7f000001;
                local_C0p->f14 = -0x1000000;
                local_C0p->f18 = *(int *)&local_24o;
                local_C0p->f1C = local_2Cb + local_40a;
                local_C4c = (S_006EDDBB_mC4 *)((int)local_10m->f70 + 64);
                local_C4c->f00 = (float)arg0 + (float)local_8i;
                local_C4c->f04 = (float)arg1;
                local_C4c->f08 = arg9;
                local_C4c->f0C = 0x3f800000;
                local_C4c->f10 = -0x7f000001;
                local_C4c->f14 = -0x1000000;
                local_C4c->f18 = local_24o + local_3Cd;
                local_C4c->f1C = *(int *)&local_2Cb;
                local_C8b = (S_006EDDBB_mC8 *)((int)local_10m->f70 + 96);
                local_C8b->f00 = (float)arg0 + (float)local_8i;
                local_C8b->f04 = (float)arg1 + (float)local_14;
                local_C8b->f08 = arg9;
                local_C8b->f0C = 0x3f800000;
                local_C8b->f10 = -0x7f000001;
                local_C8b->f14 = -0x1000000;
                local_C8b->f18 = local_24o + local_3Cd;
                local_C8b->f1C = local_2Cb + local_40a;
                *local_10m->f78 = arg6;
                local_10m->f7C = (S_00428FFC_mC *)arg6;
            }
            if (arg7) {
                local_10m = D_00DB25D4;
            } else {
                local_10m = D_00DB25BC;
            }
            if (func_0066DC3B(1, local_10m)) {
                local_24o = (float)local_30n * 0.00390625f;
                local_2Cb = (float)local_4i * 0.00390625f;
                local_3Cd = (float)local_Cl * 0.00390625f;
                local_40a = (float)local_18l * 0.00390625f;
                arg0 += local_8i;
                local_CCf = (S_006EDDBB_mCC *)local_10m->f70;
                local_CCf->f00 = (float)arg0;
                local_CCf->f04 = (float)arg1;
                local_CCf->f08 = arg9;
                local_CCf->f0C = 0x3f800000;
                local_CCf->f10 = -0x7f000001;
                local_CCf->f14 = -0x1000000;
                local_CCf->f18 = *(int *)&local_24o;
                local_CCf->f1C = *(int *)&local_2Cb;
                local_D0b = (S_006EDDBB_mD0 *)((int)local_10m->f70 + 32);
                local_D0b->f00 = (float)arg0;
                local_D0b->f04 = (float)arg1 + (float)local_18l;
                local_D0b->f08 = arg9;
                local_D0b->f0C = 0x3f800000;
                local_D0b->f10 = -0x7f000001;
                local_D0b->f14 = -0x1000000;
                local_D0b->f18 = *(int *)&local_24o;
                local_D0b->f1C = local_2Cb + local_40a;
                local_D4a = (S_006EDDBB_mD4 *)((int)local_10m->f70 + 64);
                local_D4a->f00 = (float)arg0 + (float)local_Cl;
                local_D4a->f04 = (float)arg1;
                local_D4a->f08 = arg9;
                local_D4a->f0C = 0x3f800000;
                local_D4a->f10 = -0x7f000001;
                local_D4a->f14 = -0x1000000;
                local_D4a->f18 = local_24o + local_3Cd;
                local_D4a->f1C = *(int *)&local_2Cb;
                local_D8a = (S_006EDDBB_mD8 *)((int)local_10m->f70 + 96);
                local_D8a->f00 = (float)arg0 + (float)local_Cl;
                local_D8a->f04 = (float)arg1 + (float)local_18l;
                local_D8a->f08 = arg9;
                local_D8a->f0C = 0x3f800000;
                local_D8a->f10 = -0x7f000001;
                local_D8a->f14 = -0x1000000;
                local_D8a->f18 = local_24o + local_3Cd;
                local_D8a->f1C = local_2Cb + local_40a;
                *local_10m->f78 = arg6;
                local_10m->f7C = (S_00428FFC_mC *)arg6;
            }
        }
    }
}

/* @draft 0x006EF8F4 ff7 func_006EF8F4 */
void func_006EF8F4(int arg0, int arg1, int arg2, s8 arg3, s8 arg4, int arg5)
{
    S_006EF8F4_m44 *local_44i;
    S_006EF8F4_m40 *local_40k;
    S_006EF8F4_m3C *local_3Ck;
    S_006EF8F4_m38 *local_38h;
    S_006EF8F4_m34 *local_34f;
    S_006EF8F4_m30 *local_30g;
    S_006EF8F4_m2C *local_2Cg;
    S_006EF8F4_m28 *local_28e;
    float local_24b;
    float local_20c;
    float local_1Cc;
    float local_18a;
    s16 local_14n;
    int local_10o;
    u32 local_Ck;
    u32 local_8i;
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else {
        local_8i = 1;
        local_4i = local_8i;
        for (local_14n = 1; local_14n < arg3; local_14n++) {
            local_8i *= 10;
        }
        local_Ck = arg2;
        if (arg3 == 3 && local_Ck > 999) {
            local_Ck = 999;
        }
        for (local_14n = 1; local_14n < arg3; local_14n++) {
            if (!local_4i || local_Ck / local_8i) {
                local_4i = 0;
                if (func_0066DC3B(1, D_00DB25B4)) {
                    local_18a = (float)(local_Ck / local_8i * 16 + 16) * 0.00390625f;
                    local_1Cc = 0.0f;
                    local_20c = 0.0546875f;
                    local_24b = 0.0625f;
                    if (D_00DB28C4) {
                        local_10o = arg0 + (local_14n - 1) * 12;
                    } else {
                        local_10o = arg0 + (local_14n - 1) * 14;
                    }
                    local_28e = (S_006EF8F4_m28 *)D_00DB25B4->f70;
                    local_28e->f00 = (float)local_10o;
                    local_28e->f04 = (float)arg1;
                    local_28e->f08 = arg5;
                    local_28e->f0C = 0x3f800000;
                    local_28e->f10 = -0x7f000001;
                    local_28e->f14 = -0x1000000;
                    local_28e->f18 = *(int *)&local_18a;
                    local_28e->f1C = *(int *)&local_1Cc;
                    local_2Cg = (S_006EF8F4_m2C *)((int)D_00DB25B4->f70 + 32);
                    local_2Cg->f00 = (float)local_10o;
                    local_2Cg->f04 = (float)arg1 + 16.0f;
                    local_2Cg->f08 = arg5;
                    local_2Cg->f0C = 0x3f800000;
                    local_2Cg->f10 = -0x7f000001;
                    local_2Cg->f14 = -0x1000000;
                    local_2Cg->f18 = *(int *)&local_18a;
                    local_2Cg->f1C = local_1Cc + local_24b;
                    local_30g = (S_006EF8F4_m30 *)((int)D_00DB25B4->f70 + 64);
                    local_30g->f00 = (float)local_10o + 14.0f;
                    local_30g->f04 = (float)arg1;
                    local_30g->f08 = arg5;
                    local_30g->f0C = 0x3f800000;
                    local_30g->f10 = -0x7f000001;
                    local_30g->f14 = -0x1000000;
                    local_30g->f18 = local_18a + local_20c;
                    local_30g->f1C = *(int *)&local_1Cc;
                    local_34f = (S_006EF8F4_m34 *)((int)D_00DB25B4->f70 + 96);
                    local_34f->f00 = (float)local_10o + 14.0f;
                    local_34f->f04 = (float)arg1 + 16.0f;
                    local_34f->f08 = arg5;
                    local_34f->f0C = 0x3f800000;
                    local_34f->f10 = -0x7f000001;
                    local_34f->f14 = -0x1000000;
                    local_34f->f18 = local_18a + local_20c;
                    local_34f->f1C = local_1Cc + local_24b;
                    *D_00DB25B4->f78 = arg4;
                    D_00DB25B4->f7C = (S_00428FFC_mC *)arg4;
                }
            }
            local_Ck %= local_8i;
            local_8i /= 10;
        }
        if (func_0066DC3B(1, D_00DB25B4)) {
            local_18a = (float)(local_Ck * 16 + 16) * 0.00390625f;
            local_1Cc = 0.0f;
            local_20c = 0.0546875f;
            local_24b = 0.0625f;
            if (D_00DB28C4) {
                local_10o = arg0 + (arg3 - 1) * 12;
            } else {
                local_10o = arg0 + (arg3 - 1) * 14;
            }
            local_38h = (S_006EF8F4_m38 *)D_00DB25B4->f70;
            local_38h->f00 = (float)local_10o;
            local_38h->f04 = (float)arg1;
            local_38h->f08 = arg5;
            local_38h->f0C = 0x3f800000;
            local_38h->f10 = -0x7f000001;
            local_38h->f14 = -0x1000000;
            local_38h->f18 = *(int *)&local_18a;
            local_38h->f1C = *(int *)&local_1Cc;
            local_3Ck = (S_006EF8F4_m3C *)((int)D_00DB25B4->f70 + 32);
            local_3Ck->f00 = (float)local_10o;
            local_3Ck->f04 = (float)arg1 + 16.0f;
            local_3Ck->f08 = arg5;
            local_3Ck->f0C = 0x3f800000;
            local_3Ck->f10 = -0x7f000001;
            local_3Ck->f14 = -0x1000000;
            local_3Ck->f18 = *(int *)&local_18a;
            local_3Ck->f1C = local_1Cc + local_24b;
            local_40k = (S_006EF8F4_m40 *)((int)D_00DB25B4->f70 + 64);
            local_40k->f00 = (float)local_10o + 14.0f;
            local_40k->f04 = (float)arg1;
            local_40k->f08 = arg5;
            local_40k->f0C = 0x3f800000;
            local_40k->f10 = -0x7f000001;
            local_40k->f14 = -0x1000000;
            local_40k->f18 = local_18a + local_20c;
            local_40k->f1C = *(int *)&local_1Cc;
            local_44i = (S_006EF8F4_m44 *)((int)D_00DB25B4->f70 + 96);
            local_44i->f00 = (float)local_10o + 14.0f;
            local_44i->f04 = (float)arg1 + 16.0f;
            local_44i->f08 = arg5;
            local_44i->f0C = 0x3f800000;
            local_44i->f10 = -0x7f000001;
            local_44i->f14 = -0x1000000;
            local_44i->f18 = local_18a + local_20c;
            local_44i->f1C = local_1Cc + local_24b;
            *D_00DB25B4->f78 = arg4;
            D_00DB25B4->f7C = (S_00428FFC_mC *)arg4;
        }
    }
}

/* @draft 0x006EFDFF ff7 func_006EFDFF */
void func_006EFDFF(int arg0, int arg1, int arg2, u8 arg3, u8 arg4, int arg5)
{
    S_006EFDFF_m44 *local_44i;
    S_006EFDFF_m40 *local_40k;
    S_006EFDFF_m3C *local_3Ck;
    S_006EFDFF_m38 *local_38h;
    S_006EFDFF_m34 *local_34f;
    S_006EFDFF_m30 *local_30g;
    S_006EFDFF_m2C *local_2Cg;
    S_006EFDFF_m28 *local_28e;
    float local_24b;
    float local_20c;
    float local_1Cc;
    float local_18a;
    s16 local_14n;
    int local_10o;
    u32 local_Ck;
    u32 local_8i;
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else {
        local_8i = 1;
        local_4i = local_8i;
        for (local_14n = 1; local_14n < arg3; local_14n++) {
            local_8i *= 10;
        }
        local_Ck = arg2;
        for (local_14n = 1; local_14n < arg3; local_14n++) {
            if (func_0066DC3B(1, D_00DB25B4)) {
                local_18a = (float)(local_Ck / local_8i * 16 + 16) * 0.00390625f;
                local_1Cc = 0.0f;
                local_20c = 0.0546875f;
                local_24b = 0.0625f;
                if (D_00DB28C4) {
                    local_10o = arg0 + (local_14n - 1) * 12;
                } else {
                    local_10o = arg0 + (local_14n - 1) * 14;
                }
                local_28e = (S_006EFDFF_m28 *)D_00DB25B4->f70;
                local_28e->f00 = (float)local_10o;
                local_28e->f04 = (float)arg1;
                local_28e->f08 = arg5;
                local_28e->f0C = 0x3f800000;
                local_28e->f10 = -0x7f000001;
                local_28e->f14 = -0x1000000;
                local_28e->f18 = *(int *)&local_18a;
                local_28e->f1C = *(int *)&local_1Cc;
                local_2Cg = (S_006EFDFF_m2C *)((int)D_00DB25B4->f70 + 32);
                local_2Cg->f00 = (float)local_10o;
                local_2Cg->f04 = (float)arg1 + 16.0f;
                local_2Cg->f08 = arg5;
                local_2Cg->f0C = 0x3f800000;
                local_2Cg->f10 = -0x7f000001;
                local_2Cg->f14 = -0x1000000;
                local_2Cg->f18 = *(int *)&local_18a;
                local_2Cg->f1C = local_1Cc + local_24b;
                local_30g = (S_006EFDFF_m30 *)((int)D_00DB25B4->f70 + 64);
                local_30g->f00 = (float)local_10o + 14.0f;
                local_30g->f04 = (float)arg1;
                local_30g->f08 = arg5;
                local_30g->f0C = 0x3f800000;
                local_30g->f10 = -0x7f000001;
                local_30g->f14 = -0x1000000;
                local_30g->f18 = local_18a + local_20c;
                local_30g->f1C = *(int *)&local_1Cc;
                local_34f = (S_006EFDFF_m34 *)((int)D_00DB25B4->f70 + 96);
                local_34f->f00 = (float)local_10o + 14.0f;
                local_34f->f04 = (float)arg1 + 16.0f;
                local_34f->f08 = arg5;
                local_34f->f0C = 0x3f800000;
                local_34f->f10 = -0x7f000001;
                local_34f->f14 = -0x1000000;
                local_34f->f18 = local_18a + local_20c;
                local_34f->f1C = local_1Cc + local_24b;
                *D_00DB25B4->f78 = arg4;
                D_00DB25B4->f7C = (S_00428FFC_mC *)arg4;
            }
            local_Ck %= local_8i;
            local_8i /= 10;
        }
        if (func_0066DC3B(1, D_00DB25B4)) {
            local_18a = (float)(local_Ck * 16 + 16) * 0.00390625f;
            local_1Cc = 0.0f;
            local_20c = 0.0546875f;
            local_24b = 0.0625f;
            if (D_00DB28C4) {
                local_10o = arg0 + (arg3 - 1) * 12;
            } else {
                local_10o = arg0 + (arg3 - 1) * 14;
            }
            local_38h = (S_006EFDFF_m38 *)D_00DB25B4->f70;
            local_38h->f00 = (float)local_10o;
            local_38h->f04 = (float)arg1;
            local_38h->f08 = arg5;
            local_38h->f0C = 0x3f800000;
            local_38h->f10 = -0x7f000001;
            local_38h->f14 = -0x1000000;
            local_38h->f18 = *(int *)&local_18a;
            local_38h->f1C = *(int *)&local_1Cc;
            local_3Ck = (S_006EFDFF_m3C *)((int)D_00DB25B4->f70 + 32);
            local_3Ck->f00 = (float)local_10o;
            local_3Ck->f04 = (float)arg1 + 16.0f;
            local_3Ck->f08 = arg5;
            local_3Ck->f0C = 0x3f800000;
            local_3Ck->f10 = -0x7f000001;
            local_3Ck->f14 = -0x1000000;
            local_3Ck->f18 = *(int *)&local_18a;
            local_3Ck->f1C = local_1Cc + local_24b;
            local_40k = (S_006EFDFF_m40 *)((int)D_00DB25B4->f70 + 64);
            local_40k->f00 = (float)local_10o + 14.0f;
            local_40k->f04 = (float)arg1;
            local_40k->f08 = arg5;
            local_40k->f0C = 0x3f800000;
            local_40k->f10 = -0x7f000001;
            local_40k->f14 = -0x1000000;
            local_40k->f18 = local_18a + local_20c;
            local_40k->f1C = *(int *)&local_1Cc;
            local_44i = (S_006EFDFF_m44 *)((int)D_00DB25B4->f70 + 96);
            local_44i->f00 = (float)local_10o + 14.0f;
            local_44i->f04 = (float)arg1 + 16.0f;
            local_44i->f08 = arg5;
            local_44i->f0C = 0x3f800000;
            local_44i->f10 = -0x7f000001;
            local_44i->f14 = -0x1000000;
            local_44i->f18 = local_18a + local_20c;
            local_44i->f1C = local_1Cc + local_24b;
            *D_00DB25B4->f78 = arg4;
            D_00DB25B4->f7C = (S_00428FFC_mC *)arg4;
        }
    }
}

/* @draft 0x006F02EA ff7 func_006F02EA */
void func_006F02EA(int arg0, int arg1, int arg2, int arg3)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00660965(0, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25D8, local_4i);
    func_0066E00A(D_00DB25B0, local_4i);
    func_0066E00A(D_00DB25B4, local_4i);
    func_0066E00A(D_00DB25B8, local_4i);
    func_0066E00A(D_00DB25C0, local_4i);
    func_0066E00A(D_00DB25BC, local_4i);
    func_0066E00A(D_00DB25F4, local_4i);
    func_0066E00A(D_00DB25F8, local_4i);
    func_00660965(1, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25C8, local_4i);
    func_0066E00A(D_00DB25CC, local_4i);
    func_0066E00A(D_00DB25D0, local_4i);
    func_0066E00A(D_00DB25D4, local_4i);
    func_0066E00A(D_00DB25DC, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25F4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25F8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25B0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25B4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25B8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25BC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25CC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D8);
    func_0066014A(arg0, arg1, arg2, arg3, local_4i);
}

/* @draft 0x006F0502 ff7 func_006F0502 */
void func_006F0502(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00660965(0, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25D8, local_4i);
    func_0066E00A(D_00DB25B0, local_4i);
    func_0066E00A(D_00DB25B4, local_4i);
    func_0066E00A(D_00DB25B8, local_4i);
    func_0066E00A(D_00DB25C0, local_4i);
    func_0066E00A(D_00DB25BC, local_4i);
    func_0066E00A(D_00DB25F4, local_4i);
    func_0066E00A(D_00DB25F8, local_4i);
    func_00660965(1, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25DC, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
    func_0066E00A(D_00DB25C8, local_4i);
    func_0066E00A(D_00DB25CC, local_4i);
    func_0066E00A(D_00DB25D0, local_4i);
    func_0066E00A(D_00DB25D4, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25F4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25F8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25B0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25B4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25B8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25BC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25CC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D4);
    func_0066014A(0, 0, 640, 480, local_4i);
}

/* WHAT IT DOES: Measures how wide a text is on the 320 by 240 screen.
 * HOW: Adds the two parts of each letter's width: the space before it in the upper three bits, the letter
 *      in the lower five. The codes 250 to 254 take the next letter from another part of the table. While
 *      D_00DB28C4 is set the parts are scaled by 5/6.
 * Entry: the text, ended by 255 or by the length in D_009106F4. Exit: the width in pixels. */
/* @implements 0x006F0718 ff7 func_006F0718 */
int func_006F0718(char *arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = 0;
    for (local_Cb = local_8; local_8 < D_009106F4; local_8++) {
        if (!arg0) {
            break;
        }
        if (*(u8 *)arg0 == 255) {
            break;
        }
        switch ((u32)*(u8 *)arg0) {
        case 250:
            (*(int *)&arg0)++;
            local_4i = 231;
            break;
        case 251:
            (*(int *)&arg0)++;
            local_4i = 441;
            break;
        case 252:
            (*(int *)&arg0)++;
            local_4i = 672;
            break;
        case 253:
            (*(int *)&arg0)++;
            local_4i = 882;
            break;
        case 254:
            (*(int *)&arg0)++;
            local_4i = 0x444;
            break;
        default:
            local_4i = 0;
        }
        if (D_00DB28C4) {
            local_Cb += (int)((float)(D_00DAAB74[*(u8 *)arg0 + local_4i] >> 5) * 0.8333333f);
            local_Cb += (int)((float)(D_00DAAB74[*(u8 *)arg0 + local_4i] & 0x1f) * 0.8333333f);
        } else {
            local_Cb += D_00DAAB74[*(u8 *)arg0 + local_4i] >> 5;
            local_Cb += D_00DAAB74[*(u8 *)arg0 + local_4i] & 0x1f;
        }
        (*(int *)&arg0)++;
    }
    return local_Cb;
}

/* WHAT IT DOES: Draws one letter on the 320 by 240 screen.
 * HOW: The letter's place in the font is its number divided by 21, 12 pixels to a cell; the codes 250 to
 *      254 in the lower byte take it from another part of the font. Writes four vertices, then adds the
 *      width of the letter to x. Code 248 draws nothing.
 * Entry: x, y, color, the letter (with a code, the letter is in the upper byte), depth. Exit: the x for
 *      the next letter. */
/* @implements 0x006F08C1 ff7 func_006F08C1 */
int func_006F08C1(int arg0, int arg1, int arg2, u16 arg3, int arg4)
{
    S_006F08C1_m3C *local_3Cn;
    S_006F08C1_m38 *local_38g;
    S_006F08C1_m34 *local_34i;
    S_006F08C1_m30 *local_30f;
    s16 local_2Cj;
    float local_28;
    float local_24e;
    float local_20b;
    s16 local_1Cf;
    float local_18p;
    int local_14a;
    s16 local_10n;
    s16 local_Cj;
    s16 local_8h;
    u8 *local_4i;

    local_14a = arg0 + D_00DB2644;
    arg1 += D_00DB2648;
    local_2Cj = 0;
    local_1Cf = local_2Cj;
    local_4i = (u8 *)(int)&arg3;
    switch ((u32)*local_4i) {
    case 248:
        return arg0;
    case 250:
        local_4i++;
        local_Cj = 132;
        local_10n = 231;
        break;
    case 251:
        local_4i++;
        local_Cj = 0;
        local_2Cj = 16;
        local_10n = 441;
        break;
    case 252:
        local_4i++;
        local_Cj = 132;
        local_2Cj = 16;
        local_10n = 672;
        break;
    case 253:
        local_4i++;
        local_Cj = 132;
        local_10n = 882;
        local_1Cf = 0xffc0;
        break;
    case 254:
        local_4i++;
        local_Cj = 132;
        local_2Cj = 16;
        local_10n = 0x444;
        local_1Cf = 0xffc0;
        break;
    default:
        local_10n = 0;
        local_Cj = 0;
    }
    arg3 = *local_4i;
    local_8h = arg3 % 21 * 12;
    local_Cj += arg3 / 21 * 12;
    if (D_00DB28C4) {
        arg0 += (int)((float)(D_00DAAB74[arg3 + local_10n] >> 5) * 0.8333333f);
    } else {
        arg0 += D_00DAAB74[arg3 + local_10n] >> 5;
    }
    if (func_006C3DB2() && func_0066DC3B(1, D_00DB2630)) {
        local_18p = (float)local_8h * 0.00390625f;
        local_20b = (float)local_Cj * 0.00390625f;
        local_28 = 0.046875f;
        local_24e = local_28;
        local_30f = (S_006F08C1_m30 *)D_00DB2630->f70;
        local_30f->f00 = (float)local_14a;
        local_30f->f04 = (float)arg1;
        local_30f->f08 = arg4;
        local_30f->f0C = 0x3f800000;
        local_30f->f10 = -0x7f000001;
        local_30f->f14 = -0x1000000;
        local_30f->f18 = *(int *)&local_18p;
        local_30f->f1C = *(int *)&local_20b;
        local_34i = (S_006F08C1_m34 *)((int)D_00DB2630->f70 + 32);
        local_34i->f00 = (float)local_14a;
        local_34i->f04 = (float)arg1 + 12.0f;
        local_34i->f08 = arg4;
        local_34i->f0C = 0x3f800000;
        local_34i->f10 = -0x7f000001;
        local_34i->f14 = -0x1000000;
        local_34i->f18 = *(int *)&local_18p;
        local_34i->f1C = local_20b + local_28;
        local_38g = (S_006F08C1_m38 *)((int)D_00DB2630->f70 + 64);
        local_38g->f00 = (float)local_14a + 12.0f;
        local_38g->f04 = (float)arg1;
        local_38g->f08 = arg4;
        local_38g->f0C = 0x3f800000;
        local_38g->f10 = -0x7f000001;
        local_38g->f14 = -0x1000000;
        local_38g->f18 = local_18p + local_24e;
        local_38g->f1C = *(int *)&local_20b;
        local_3Cn = (S_006F08C1_m3C *)((int)D_00DB2630->f70 + 96);
        local_3Cn->f00 = (float)local_14a + 12.0f;
        local_3Cn->f04 = (float)arg1 + 12.0f;
        local_3Cn->f08 = arg4;
        local_3Cn->f0C = 0x3f800000;
        local_3Cn->f10 = -0x7f000001;
        local_3Cn->f14 = -0x1000000;
        local_3Cn->f18 = local_18p + local_24e;
        local_3Cn->f1C = local_20b + local_28;
        *D_00DB2630->f78 = (arg2 & 0xff) * 2;
        D_00DB2630->f7C = (S_00428FFC_mC *)(arg2 * 2);
    }
    if (D_00DB28C4) {
        arg0 += (int)((float)(D_00DAAB74[arg3 + local_10n] & 0x1f) * 0.8333333f);
    } else {
        arg0 += D_00DAAB74[arg3 + local_10n] & 0x1f;
    }
    return arg0;
}

/* @draft 0x006F0CEA ff7 func_006F0CEA */
void func_006F0CEA(int arg0, int arg1, char *arg2, u8 arg3, int arg4)
{
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else if (!arg2) {
    } else {
        for (local_4i = 0; local_4i < D_009106F4; local_4i++) {
            if (*(u8 *)arg2 == 255) {
                break;
            }
            if ((*(u8 *)arg2 >= 250 && *(u8 *)arg2 <= 254) || *(u8 *)arg2 == 248) {
                arg0 = func_006F08C1(arg0, arg1, arg3, *(u8 *)arg2 | *(u8 *)((char *)arg2 + 1) * 256, arg4);
                *(int *)&arg2 += 2;
            } else {
                arg0 = func_006F08C1(arg0, arg1, arg3, *(u8 *)(*(char * *)&arg2)++, arg4);
            }
        }
    }
}

/* @draft 0x006F0DF3 ff7 func_006F0DF3 */
void func_006F0DF3(int arg0, int arg1, u8 arg2, u8 arg3, int arg4)
{
    S_006F0DF3_m48 *local_48i;
    S_006F0DF3_m44 *local_44j;
    S_006F0DF3_m40 *local_40h;
    S_006F0DF3_m3C *local_3Cl;
    S_006F0DF3_m38 *local_38e;
    S_006F0DF3_m34 *local_34g;
    S_006F0DF3_m30 *local_30d;
    S_006F0DF3_m2C *local_2Ch;
    S_006F0DF3_m28 *local_28e;
    S_006F0DF3_m24 *local_24b;
    S_006F0DF3_m20 *local_20c;
    S_006F0DF3_m1C *local_1Cc;
    float local_18a;
    float local_14n;
    float local_10o;
    float local_Ck;
    s16 local_8i;
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else {
        arg0 += D_00DB2644;
        arg1 += D_00DB2648;
        if (arg2 <= 40) {
            if (func_0066DC3B(1, D_00DB2634)) {
                local_Ck = 0.53125f;
                local_10o = 0.59375f;
                local_14n = 0.03125f;
                local_18a = 0.03125f;
                local_1Cc = (S_006F0DF3_m1C *)D_00DB2634->f70;
                local_1Cc->f00 = (float)arg0;
                local_1Cc->f04 = (float)arg1 - 8.0f;
                local_1Cc->f08 = arg4;
                local_1Cc->f0C = 0x3f800000;
                local_1Cc->f10 = -0x7f000001;
                local_1Cc->f14 = -0x1000000;
                local_1Cc->f18 = *(int *)&local_Ck;
                local_1Cc->f1C = *(int *)&local_10o;
                local_20c = (S_006F0DF3_m20 *)((int)D_00DB2634->f70 + 32);
                local_20c->f00 = (float)arg0;
                local_20c->f04 = (float)arg1 - 8.0f + 8.0f;
                local_20c->f08 = arg4;
                local_20c->f0C = 0x3f800000;
                local_20c->f10 = -0x7f000001;
                local_20c->f14 = -0x1000000;
                local_20c->f18 = *(int *)&local_Ck;
                local_20c->f1C = local_10o + local_18a;
                local_24b = (S_006F0DF3_m24 *)((int)D_00DB2634->f70 + 64);
                local_24b->f00 = (float)arg0 + 8.0f;
                local_24b->f04 = (float)arg1 - 8.0f;
                local_24b->f08 = arg4;
                local_24b->f0C = 0x3f800000;
                local_24b->f10 = -0x7f000001;
                local_24b->f14 = -0x1000000;
                local_24b->f18 = local_Ck + local_14n;
                local_24b->f1C = *(int *)&local_10o;
                local_28e = (S_006F0DF3_m28 *)((int)D_00DB2634->f70 + 96);
                local_28e->f00 = (float)arg0 + 8.0f;
                local_28e->f04 = (float)arg1 - 8.0f + 8.0f;
                local_28e->f08 = arg4;
                local_28e->f0C = 0x3f800000;
                local_28e->f10 = -0x7f000001;
                local_28e->f14 = -0x1000000;
                local_28e->f18 = local_Ck + local_14n;
                local_28e->f1C = local_10o + local_18a;
                *D_00DB2634->f78 = arg3;
                D_00DB2634->f7C = (S_00428FFC_mC *)arg3;
            }
            local_4i = (arg2 + 64 & 0xf) * 8 + 128;
            local_8i = (arg2 + 64 >> 4) * 8 + 128;
        } else if (arg2 >= 180 && arg2 <= 205) {
            local_4i = (arg2 & 0xf) * 8 + 128;
            local_8i = (arg2 >> 4) * 8 + 128;
        } else if (arg2 >= 41 && arg2 <= 50) {
            if (func_0066DC3B(1, D_00DB2634)) {
                local_Ck = 0.5625f;
                local_10o = 0.59375f;
                local_14n = 0.03125f;
                local_18a = 0.03125f;
                local_2Ch = (S_006F0DF3_m2C *)D_00DB2634->f70;
                local_2Ch->f00 = (float)arg0;
                local_2Ch->f04 = (float)arg1 - 8.0f;
                local_2Ch->f08 = arg4;
                local_2Ch->f0C = 0x3f800000;
                local_2Ch->f10 = -0x7f000001;
                local_2Ch->f14 = -0x1000000;
                local_2Ch->f18 = *(int *)&local_Ck;
                local_2Ch->f1C = *(int *)&local_10o;
                local_30d = (S_006F0DF3_m30 *)((int)D_00DB2634->f70 + 32);
                local_30d->f00 = (float)arg0;
                local_30d->f04 = (float)arg1 - 8.0f + 8.0f;
                local_30d->f08 = arg4;
                local_30d->f0C = 0x3f800000;
                local_30d->f10 = -0x7f000001;
                local_30d->f14 = -0x1000000;
                local_30d->f18 = *(int *)&local_Ck;
                local_30d->f1C = local_10o + local_18a;
                local_34g = (S_006F0DF3_m34 *)((int)D_00DB2634->f70 + 64);
                local_34g->f00 = (float)arg0 + 8.0f;
                local_34g->f04 = (float)arg1 - 8.0f;
                local_34g->f08 = arg4;
                local_34g->f0C = 0x3f800000;
                local_34g->f10 = -0x7f000001;
                local_34g->f14 = -0x1000000;
                local_34g->f18 = local_Ck + local_14n;
                local_34g->f1C = *(int *)&local_10o;
                local_38e = (S_006F0DF3_m38 *)((int)D_00DB2634->f70 + 96);
                local_38e->f00 = (float)arg0 + 8.0f;
                local_38e->f04 = (float)arg1 - 8.0f + 8.0f;
                local_38e->f08 = arg4;
                local_38e->f0C = 0x3f800000;
                local_38e->f10 = -0x7f000001;
                local_38e->f14 = -0x1000000;
                local_38e->f18 = local_Ck + local_14n;
                local_38e->f1C = local_10o + local_18a;
                *D_00DB2634->f78 = arg3;
                D_00DB2634->f7C = (S_00428FFC_mC *)arg3;
            }
            local_4i = (arg2 + 23 & 0xf) * 8 + 128;
            local_8i = (arg2 + 23 >> 4) * 8 + 128;
        } else {
            local_4i = (arg2 & 0xf) * 8 + 128;
            local_8i = (arg2 >> 4) * 8 + 128;
        }
        if (func_0066DC3B(1, D_00DB2634)) {
            local_Ck = (float)local_4i * 0.00390625f;
            local_10o = (float)local_8i * 0.00390625f;
            local_14n = 0.03125f;
            local_18a = 0.03125f;
            local_3Cl = (S_006F0DF3_m3C *)D_00DB2634->f70;
            local_3Cl->f00 = (float)arg0;
            local_3Cl->f04 = (float)arg1;
            local_3Cl->f08 = arg4;
            local_3Cl->f0C = 0x3f800000;
            local_3Cl->f10 = -0x7f000001;
            local_3Cl->f14 = -0x1000000;
            local_3Cl->f18 = *(int *)&local_Ck;
            local_3Cl->f1C = *(int *)&local_10o;
            local_40h = (S_006F0DF3_m40 *)((int)D_00DB2634->f70 + 32);
            local_40h->f00 = (float)arg0;
            local_40h->f04 = (float)arg1 + 8.0f;
            local_40h->f08 = arg4;
            local_40h->f0C = 0x3f800000;
            local_40h->f10 = -0x7f000001;
            local_40h->f14 = -0x1000000;
            local_40h->f18 = *(int *)&local_Ck;
            local_40h->f1C = local_10o + local_18a;
            local_44j = (S_006F0DF3_m44 *)((int)D_00DB2634->f70 + 64);
            local_44j->f00 = (float)arg0 + 8.0f;
            local_44j->f04 = (float)arg1;
            local_44j->f08 = arg4;
            local_44j->f0C = 0x3f800000;
            local_44j->f10 = -0x7f000001;
            local_44j->f14 = -0x1000000;
            local_44j->f18 = local_Ck + local_14n;
            local_44j->f1C = *(int *)&local_10o;
            local_48i = (S_006F0DF3_m48 *)((int)D_00DB2634->f70 + 96);
            local_48i->f00 = (float)arg0 + 8.0f;
            local_48i->f04 = (float)arg1 + 8.0f;
            local_48i->f08 = arg4;
            local_48i->f0C = 0x3f800000;
            local_48i->f10 = -0x7f000001;
            local_48i->f14 = -0x1000000;
            local_48i->f18 = local_Ck + local_14n;
            local_48i->f1C = local_10o + local_18a;
            *D_00DB2634->f78 = arg3;
            D_00DB2634->f7C = (S_00428FFC_mC *)arg3;
        }
    }
}

/* @draft 0x006F1517 ff7 func_006F1517 */
void func_006F1517(int arg0, int arg1, u8 *arg2, u8 arg3, int arg4)
{
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else if (!arg2) {
    } else {
        for (local_4i = 0; local_4i < D_009106F4; local_4i++) {
            if (*arg2 == 255) {
                break;
            }
            func_006F0DF3(arg0, arg1, *arg2++, arg3, arg4);
            if (D_00DB28C4) {
                arg0 += 7;
            } else {
                arg0 += 8;
            }
        }
    }
}

/* @draft 0x006F15BA ff7 func_006F15BA */
void func_006F15BA(S_006F15BA_8 *arg0, int arg1)
{
    int local_DCd;
    int local_D8a;
    int local_D4a;
    int local_D0c;
    int local_CCf;
    int local_C8b;
    int local_C4p;
    int local_C0p;
    int local_BC;
    int local_B8p;
    int local_B4;
    int local_B0a;
    int local_ACd;
    int local_A8n;
    int local_A4n;
    int local_A0n;
    int local_9Cg;
    int local_98e;
    int local_94e;
    int local_90e;
    int local_8Ce;
    int local_88b;
    int local_84b;
    int local_80;
    int local_7Cg;
    int local_78c;
    int local_74d;
    int local_70a;
    int local_6Cd;
    int local_68a;
    int local_64b;
    int local_60b;
    int local_5Ce;
    int local_58b;
    int local_54o;
    int local_50;
    S_006F15BA_m4C *local_4Cb;
    S_006F15BA_m48 *local_48p;
    S_006F15BA_m44 *local_44p;
    S_006F15BA_m40 *local_40a;
    S_006F15BA_m3C *local_3Cd;
    S_006F15BA_m38 *local_38m;
    S_006F15BA_m34 *local_34n;
    S_006F15BA_m30 *local_30n;
    S_006F15BA_m2C *local_2Cb;
    S_006F15BA_m28 *local_28o;
    S_006F15BA_m24 *local_24o;
    S_006F15BA_m20 *local_20o;
    int local_1Co;
    s16 local_18l;
    s16 local_14;
    s16 local_10m;
    s16 local_Cl;
    s16 local_8i;
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else if (!arg0->f0A) {
    } else {
        local_14 = arg0->f00 + D_00DB2644;
        local_18l = arg0->f02 + D_00DB2648;
        local_8i = arg0->f04;
        local_10m = arg0->f06;
        local_4i = arg0->f04 * arg0->f08 / arg0->f0A;
        local_Cl = arg0->f04 * arg0->f0E / arg0->f0A;
        if (func_0066DC3B(arg0->f0C ? 3 : 2, D_00DB25D8)) {
            local_20o = (S_006F15BA_m20 *)D_00DB25D8->f70;
            local_50 = local_14;
            local_20o->f00 = (float)local_50;
            local_54o = local_18l;
            local_20o->f04 = (float)local_54o;
            local_20o->f08 = arg1;
            local_20o->f0C = 0x3f800000;
            local_20o->f10 = -0x7fb00000;
            local_20o->f14 = -0x1000000;
            local_24o = (S_006F15BA_m24 *)((int)D_00DB25D8->f70 + 32);
            local_58b = local_14;
            local_24o->f00 = (float)local_58b;
            local_5Ce = local_18l;
            local_24o->f04 = (float)local_5Ce + (float)(local_60b = local_10m) + 1.0f;
            local_24o->f08 = arg1;
            local_24o->f0C = 0x3f800000;
            local_24o->f10 = -0x80000000;
            local_24o->f14 = -0x1000000;
            local_28o = (S_006F15BA_m28 *)((int)D_00DB25D8->f70 + 64);
            local_64b = local_14;
            local_28o->f00 = (float)local_64b + (float)(local_68a = local_8i);
            local_6Cd = local_18l;
            local_28o->f04 = (float)local_6Cd;
            local_28o->f08 = arg1;
            local_28o->f0C = 0x3f800000;
            local_28o->f10 = -0x7fb00000;
            local_28o->f14 = -0x1000000;
            local_2Cb = (S_006F15BA_m2C *)((int)D_00DB25D8->f70 + 96);
            local_70a = local_14;
            local_2Cb->f00 = (float)local_70a + (float)(local_74d = local_8i);
            local_78c = local_18l;
            local_2Cb->f04 = (float)local_78c + (float)(local_7Cg = local_10m) + 1.0f;
            local_2Cb->f08 = arg1;
            local_2Cb->f0C = 0x3f800000;
            local_2Cb->f10 = -0x80000000;
            local_2Cb->f14 = -0x1000000;
            *(int *)((char *)D_00DB25D8 + 112) += (int)D_00DB25D8->f40;
            if (arg0->f0C) {
                if (arg0->f0C == 1) {
                    local_1Co = -0x7fff37b0;
                } else {
                    local_1Co = -0x7f380000;
                }
                local_30n = (S_006F15BA_m30 *)D_00DB25D8->f70;
                local_80 = local_14;
                local_30n->f00 = (float)local_80;
                local_84b = local_18l;
                local_30n->f04 = (float)local_84b;
                local_30n->f08 = arg1;
                local_30n->f0C = 0x3f800000;
                local_30n->f10 = local_1Co;
                local_30n->f14 = -0x1000000;
                local_34n = (S_006F15BA_m34 *)((int)D_00DB25D8->f70 + 32);
                local_88b = local_14;
                local_34n->f00 = (float)local_88b;
                local_8Ce = local_18l;
                local_34n->f04 = (float)local_8Ce + (float)(local_90e = local_10m);
                local_34n->f08 = arg1;
                local_34n->f0C = 0x3f800000;
                local_34n->f10 = local_1Co;
                local_34n->f14 = -0x1000000;
                local_38m = (S_006F15BA_m38 *)((int)D_00DB25D8->f70 + 64);
                local_94e = local_14;
                local_38m->f00 = (float)local_94e + (float)(local_98e = local_Cl);
                local_9Cg = local_18l;
                local_38m->f04 = (float)local_9Cg;
                local_38m->f08 = arg1;
                local_38m->f0C = 0x3f800000;
                local_38m->f10 = local_1Co;
                local_38m->f14 = -0x1000000;
                local_3Cd = (S_006F15BA_m3C *)((int)D_00DB25D8->f70 + 96);
                local_A0n = local_14;
                local_3Cd->f00 = (float)local_A0n + (float)(local_A4n = local_Cl);
                local_A8n = local_18l;
                local_3Cd->f04 = (float)local_A8n + (float)(local_ACd = local_10m);
                local_3Cd->f08 = arg1;
                local_3Cd->f0C = 0x3f800000;
                local_3Cd->f10 = local_1Co;
                local_3Cd->f14 = -0x1000000;
                *(int *)((char *)D_00DB25D8 + 112) += (int)D_00DB25D8->f40;
            }
            local_1Co = arg0->f10;
            local_40a = (S_006F15BA_m40 *)D_00DB25D8->f70;
            local_B0a = local_14;
            local_40a->f00 = (float)local_B0a;
            local_B4 = local_18l;
            local_40a->f04 = (float)local_B4;
            local_40a->f08 = arg1;
            local_40a->f0C = 0x3f800000;
            local_40a->f10 = local_1Co;
            local_40a->f14 = -0x1000000;
            local_44p = (S_006F15BA_m44 *)((int)D_00DB25D8->f70 + 32);
            local_B8p = local_14;
            local_44p->f00 = (float)local_B8p;
            local_BC = local_18l;
            local_44p->f04 = (float)local_BC + (float)(local_C0p = local_10m);
            local_44p->f08 = arg1;
            local_44p->f0C = 0x3f800000;
            local_44p->f10 = local_1Co;
            local_44p->f14 = -0x1000000;
            local_48p = (S_006F15BA_m48 *)((int)D_00DB25D8->f70 + 64);
            local_C4p = local_14;
            local_48p->f00 = (float)local_C4p + (float)(local_C8b = local_4i);
            local_CCf = local_18l;
            local_48p->f04 = (float)local_CCf;
            local_48p->f08 = arg1;
            local_48p->f0C = 0x3f800000;
            local_48p->f10 = -0x7f373738;
            local_48p->f14 = -0x1000000;
            local_4Cb = (S_006F15BA_m4C *)((int)D_00DB25D8->f70 + 96);
            local_D0c = local_14;
            local_4Cb->f00 = (float)local_D0c + (float)(local_D4a = local_4i);
            local_D8a = local_18l;
            local_4Cb->f04 = (float)local_D8a + (float)(local_DCd = local_10m);
            local_4Cb->f08 = arg1;
            local_4Cb->f0C = 0x3f800000;
            local_4Cb->f10 = -0x7f373738;
            local_4Cb->f14 = -0x1000000;
        }
    }
}

/* @draft 0x006F1BE4 ff7 func_006F1BE4 */
void func_006F1BE4(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_4i;

    if (!func_006C3DB2()) {
    } else {
        arg0 += D_00DB2644;
        arg1 += D_00DB2648;
        local_4i = arg4 << 16 | ~0x5fffffff | arg4 * 256 | arg4;
        func_006716A4(arg0 - 1, arg1 - 1, arg2 + 2, arg3 + 2, local_4i, 0, 0x3e4ccccd, D_00DB25E4);
    }
}

/* @draft 0x006F1C5F ff7 func_006F1C5F */
void func_006F1C5F(S_006F1C5F_8 *arg0, float arg1)
{
    S_006F1C5F_m60 *local_60i;
    S_006F1C5F_m5C *local_5Cm;
    S_006F1C5F_m58 *local_58j;
    S_006F1C5F_m54 *local_54g;
    S_006F1C5F_m50 *local_50h;
    S_006F1C5F_m4C *local_4Ck;
    S_006F1C5F_m48 *local_48e;
    S_006F1C5F_m44 *local_44f;
    S_006F1C5F_m40 *local_40g;
    S_006F1C5F_m3C *local_3Cg;
    S_006F1C5F_m38 *local_38d;
    S_006F1C5F_m34 *local_34e;
    S_006F1C5F_m30 *local_30b;
    S_006F1C5F_m2C *local_2Cf;
    S_006F1C5F_m28 *local_28c;
    S_006F1C5F_m24 *local_24p;
    S_006F1C5F_m20 *local_20a;
    S_006F1C5F_m1C *local_1Cd;
    S_006F1C5F_m18 *local_18n;
    S_006F1C5F_m14 *local_14o;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    if (!func_006C3DB2()) {
        return;
    }
    arg1 += 0.001f;
    if (func_0066DC3B(5, D_00DB25E8)) {
        local_Ck = arg0->f00 + D_00DB2644;
        local_10o = arg0->f02 + D_00DB2648;
        local_4i = arg0->f04 - 1;
        local_8i = 1;
        local_14o = (S_006F1C5F_m14 *)D_00DB25E8->f70;
        local_14o->f00 = (float)local_Ck;
        local_14o->f04 = (float)local_10o;
        local_14o->f08 = *(int *)&arg1;
        local_14o->f0C = 0x3f800000;
        local_14o->f10 = 0x10101010;
        local_14o->f14 = -0x1000000;
        local_18n = (S_006F1C5F_m18 *)((int)D_00DB25E8->f70 + 32);
        local_18n->f00 = (float)local_Ck;
        local_18n->f04 = (float)local_10o + (float)local_8i;
        local_18n->f08 = *(int *)&arg1;
        local_18n->f0C = 0x3f800000;
        local_18n->f10 = 0x10101010;
        local_18n->f14 = -0x1000000;
        local_1Cd = (S_006F1C5F_m1C *)((int)D_00DB25E8->f70 + 64);
        local_1Cd->f00 = (float)local_Ck + (float)local_4i;
        local_1Cd->f04 = (float)local_10o;
        local_1Cd->f08 = *(int *)&arg1;
        local_1Cd->f0C = 0x3f800000;
        local_1Cd->f10 = 0x10101010;
        local_1Cd->f14 = -0x1000000;
        local_20a = (S_006F1C5F_m20 *)((int)D_00DB25E8->f70 + 96);
        local_20a->f00 = (float)local_Ck + (float)local_4i;
        local_20a->f04 = (float)local_10o + (float)local_8i;
        local_20a->f08 = *(int *)&arg1;
        local_20a->f0C = 0x3f800000;
        local_20a->f10 = 0x10101010;
        local_20a->f14 = -0x1000000;
        *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
        local_Ck = arg0->f00 + D_00DB2644;
        local_10o = arg0->f02 + arg0->f06 + D_00DB2648 + (-1);
        local_4i = arg0->f04 - 1;
        local_8i = 1;
        local_24p = (S_006F1C5F_m24 *)D_00DB25E8->f70;
        local_24p->f00 = (float)local_Ck;
        local_24p->f04 = (float)local_10o;
        local_24p->f08 = *(int *)&arg1;
        local_24p->f0C = 0x3f800000;
        local_24p->f10 = 0x70707070;
        local_24p->f14 = -0x1000000;
        local_28c = (S_006F1C5F_m28 *)((int)D_00DB25E8->f70 + 32);
        local_28c->f00 = (float)local_Ck;
        local_28c->f04 = (float)local_10o + (float)local_8i;
        local_28c->f08 = *(int *)&arg1;
        local_28c->f0C = 0x3f800000;
        local_28c->f10 = 0x70707070;
        local_28c->f14 = -0x1000000;
        local_2Cf = (S_006F1C5F_m2C *)((int)D_00DB25E8->f70 + 64);
        local_2Cf->f00 = (float)local_Ck + (float)local_4i;
        local_2Cf->f04 = (float)local_10o;
        local_2Cf->f08 = *(int *)&arg1;
        local_2Cf->f0C = 0x3f800000;
        local_2Cf->f10 = 0x70707070;
        local_2Cf->f14 = -0x1000000;
        local_30b = (S_006F1C5F_m30 *)((int)D_00DB25E8->f70 + 96);
        local_30b->f00 = (float)local_Ck + (float)local_4i;
        local_30b->f04 = (float)local_10o + (float)local_8i;
        local_30b->f08 = *(int *)&arg1;
        local_30b->f0C = 0x3f800000;
        local_30b->f10 = 0x70707070;
        local_30b->f14 = -0x1000000;
        *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
        local_Ck = arg0->f00 + D_00DB2644;
        local_10o = arg0->f02 + D_00DB2648;
        local_4i = 1;
        local_8i = arg0->f06 - 1;
        local_34e = (S_006F1C5F_m34 *)D_00DB25E8->f70;
        local_34e->f00 = (float)local_Ck;
        local_34e->f04 = (float)local_10o;
        local_34e->f08 = *(int *)&arg1;
        local_34e->f0C = 0x3f800000;
        local_34e->f10 = 0x20202020;
        local_34e->f14 = -0x1000000;
        local_38d = (S_006F1C5F_m38 *)((int)D_00DB25E8->f70 + 32);
        local_38d->f00 = (float)local_Ck;
        local_38d->f04 = (float)local_10o + (float)local_8i;
        local_38d->f08 = *(int *)&arg1;
        local_38d->f0C = 0x3f800000;
        local_38d->f10 = 0x20202020;
        local_38d->f14 = -0x1000000;
        local_3Cg = (S_006F1C5F_m3C *)((int)D_00DB25E8->f70 + 64);
        local_3Cg->f00 = (float)local_Ck + (float)local_4i;
        local_3Cg->f04 = (float)local_10o;
        local_3Cg->f08 = *(int *)&arg1;
        local_3Cg->f0C = 0x3f800000;
        local_3Cg->f10 = 0x20202020;
        local_3Cg->f14 = -0x1000000;
        local_40g = (S_006F1C5F_m40 *)((int)D_00DB25E8->f70 + 96);
        local_40g->f00 = (float)local_Ck + (float)local_4i;
        local_40g->f04 = (float)local_10o + (float)local_8i;
        local_40g->f08 = *(int *)&arg1;
        local_40g->f0C = 0x3f800000;
        local_40g->f10 = 0x20202020;
        local_40g->f14 = -0x1000000;
        *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
        local_Ck = arg0->f00 + arg0->f04 + D_00DB2644 + (-1);
        local_10o = arg0->f02 + D_00DB2648;
        local_4i = 1;
        local_8i = arg0->f06;
        local_44f = (S_006F1C5F_m44 *)D_00DB25E8->f70;
        local_44f->f00 = (float)local_Ck;
        local_44f->f04 = (float)local_10o;
        local_44f->f08 = *(int *)&arg1;
        local_44f->f0C = 0x3f800000;
        local_44f->f10 = 0x70707070;
        local_44f->f14 = -0x1000000;
        local_48e = (S_006F1C5F_m48 *)((int)D_00DB25E8->f70 + 32);
        local_48e->f00 = (float)local_Ck;
        local_48e->f04 = (float)local_10o + (float)local_8i;
        local_48e->f08 = *(int *)&arg1;
        local_48e->f0C = 0x3f800000;
        local_48e->f10 = 0x70707070;
        local_48e->f14 = -0x1000000;
        local_4Ck = (S_006F1C5F_m4C *)((int)D_00DB25E8->f70 + 64);
        local_4Ck->f00 = (float)local_Ck + (float)local_4i;
        local_4Ck->f04 = (float)local_10o;
        local_4Ck->f08 = *(int *)&arg1;
        local_4Ck->f0C = 0x3f800000;
        local_4Ck->f10 = 0x70707070;
        local_4Ck->f14 = -0x1000000;
        local_50h = (S_006F1C5F_m50 *)((int)D_00DB25E8->f70 + 96);
        local_50h->f00 = (float)local_Ck + (float)local_4i;
        local_50h->f04 = (float)local_10o + (float)local_8i;
        local_50h->f08 = *(int *)&arg1;
        local_50h->f0C = 0x3f800000;
        local_50h->f10 = 0x70707070;
        local_50h->f14 = -0x1000000;
        *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
        local_Ck = arg0->f00 + D_00DB2644;
        local_10o = arg0->f02 + D_00DB2648;
        local_4i = arg0->f04;
        local_8i = arg0->f06;
        local_54g = (S_006F1C5F_m54 *)D_00DB25E8->f70;
        local_54g->f00 = (float)local_Ck;
        local_54g->f04 = (float)local_10o;
        local_54g->f08 = *(int *)&arg1;
        local_54g->f0C = 0x3f800000;
        local_54g->f10 = 0x50505050;
        local_54g->f14 = -0x1000000;
        local_58j = (S_006F1C5F_m58 *)((int)D_00DB25E8->f70 + 32);
        local_58j->f00 = (float)local_Ck;
        local_58j->f04 = (float)local_10o + (float)local_8i;
        local_58j->f08 = *(int *)&arg1;
        local_58j->f0C = 0x3f800000;
        local_58j->f10 = 0x50505050;
        local_58j->f14 = -0x1000000;
        local_5Cm = (S_006F1C5F_m5C *)((int)D_00DB25E8->f70 + 64);
        local_5Cm->f00 = (float)local_Ck + (float)local_4i;
        local_5Cm->f04 = (float)local_10o;
        local_5Cm->f08 = *(int *)&arg1;
        local_5Cm->f0C = 0x3f800000;
        local_5Cm->f10 = 0x50505050;
        local_5Cm->f14 = -0x1000000;
        local_60i = (S_006F1C5F_m60 *)((int)D_00DB25E8->f70 + 96);
        local_60i->f00 = (float)local_Ck + (float)local_4i;
        local_60i->f04 = (float)local_10o + (float)local_8i;
        local_60i->f08 = *(int *)&arg1;
        local_60i->f0C = 0x3f800000;
        local_60i->f10 = 0x50505050;
        local_60i->f14 = -0x1000000;
    }
}

/* @draft 0x006F23D3 ff7 func_006F23D3 */
void func_006F23D3(S_006F23D3_8 *arg0, int arg1)
{
    if (!func_006C3DB2()) {
        return;
    }
    func_006716A4(arg0->f00 + D_00DB2644, arg0->f02 + D_00DB2648, arg0->f04 - 1, 1, -0x5f0f0f10, 0, arg1, D_00DB25E4);
    func_006716A4(arg0->f00 + D_00DB2644, arg0->f02 + arg0->f06 + D_00DB2648 + (-1), arg0->f04 - 1, 1, -0x5fbfbfc0, 0, arg1, D_00DB25E4);
    func_006716A4(arg0->f00 + D_00DB2644, arg0->f02 + D_00DB2648, 1, arg0->f06 - 1, -0x5f373738, 0, arg1, D_00DB25E4);
    func_006716A4(arg0->f00 + arg0->f04 + D_00DB2644 + (-1), arg0->f02 + D_00DB2648, 1, arg0->f06, -0x5f8f8f90, 0, arg1, D_00DB25E4);
    func_006716A4(arg0->f00 + D_00DB2644, arg0->f02 + D_00DB2648, arg0->f04, arg0->f06, -0x5f5f5f60, 0, arg1, D_00DB25E4);
}

/* @draft 0x006F2547 ff7 func_006F2547 */
void func_006F2547(S_006F2547_8 *arg0, int arg1)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e[2];
    s16 local_4i[2];

    if (!func_006C3DB2()) {
    } else {
        local_Cd = arg0->f0C * arg0->f00 / arg0->f02;
        local_10i = arg0->f0C * arg0->f04 / arg0->f02;
        local_8e[0] = arg0->f06;
        local_8e[1] = arg0->f08 + local_10i;
        local_4i[0] = arg0->f0A - 1;
        local_4i[1] = local_Cd + 1;
        func_006F23D3((S_006F23D3_8 *)(int)local_8e, arg1);
        local_8e[0] = arg0->f06;
        local_8e[1] = arg0->f08;
        local_4i[0] = arg0->f0A;
        local_4i[1] = arg0->f0C;
        ((int (*)(int, int))func_006F1C5F)((int)local_8e, arg1);
    }
}

/* @draft 0x006F261D ff7 func_006F261D */
void func_006F261D(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    int local_24g;
    S_006F261D_m20 *local_20d;
    S_006F261D_m1C *local_1Ch;
    S_006F261D_m18 *local_18c;
    S_006F261D_m14 *local_14p;
    S_006F261D_m10 *local_10a;
    S_006F261D_mC *local_Cj;
    S_006F261D_m8 *local_8h;
    S_006F261D_m14 *local_4i;

    if (!func_006C3DB2()) {
    } else {
        arg0 += D_00DB2644;
        arg1 += D_00DB2648;
        if (func_0066DC3B(2, D_00DB25E0)) {
            local_4i = (S_006F261D_m14 *)D_00DB25E0->f70;
            local_4i->f00 = (float)arg0;
            local_4i->f04 = (float)arg1 + (float)(local_24g = arg3 / 2);
            local_4i->f08 = arg5;
            local_4i->f0C = 0x3f800000;
            local_4i->f10 = -0x6f7f7f80;
            local_4i->f14 = -0x1000000;
            local_8h = (S_006F261D_m8 *)((int)D_00DB25E0->f70 + 32);
            local_8h->f00 = (float)arg0;
            local_8h->f04 = (float)arg1 + (float)arg3;
            local_8h->f08 = arg5;
            local_8h->f0C = 0x3f800000;
            local_8h->f10 = arg4;
            local_8h->f14 = -0x1000000;
            local_Cj = (S_006F261D_mC *)((int)D_00DB25E0->f70 + 64);
            local_Cj->f00 = (float)arg0 + (float)arg2;
            local_Cj->f04 = (float)arg1 + (float)(local_28i = arg3 / 2);
            local_Cj->f08 = arg5;
            local_Cj->f0C = 0x3f800000;
            local_Cj->f10 = -0x6f7f7f80;
            local_Cj->f14 = -0x1000000;
            local_10a = (S_006F261D_m10 *)((int)D_00DB25E0->f70 + 96);
            local_10a->f00 = (float)arg0 + (float)arg2;
            local_10a->f04 = (float)arg1 + (float)arg3;
            local_10a->f08 = arg5;
            local_10a->f0C = 0x3f800000;
            local_10a->f10 = arg4;
            local_10a->f14 = -0x1000000;
            *(int *)((char *)D_00DB25E0 + 112) += (int)D_00DB25E0->f40;
            local_14p = (S_006F261D_m14 *)D_00DB25E0->f70;
            local_14p->f00 = (float)arg0;
            local_14p->f04 = (float)arg1;
            local_14p->f08 = arg5;
            local_14p->f0C = 0x3f800000;
            local_14p->f10 = -0x70000000;
            local_14p->f14 = -0x1000000;
            local_18c = (S_006F261D_m18 *)((int)D_00DB25E0->f70 + 32);
            local_18c->f00 = (float)arg0;
            local_18c->f04 = (float)arg1 + (float)(local_2Ck = arg3 / 2);
            local_18c->f08 = arg5;
            local_18c->f0C = 0x3f800000;
            local_18c->f10 = arg4;
            local_18c->f14 = -0x1000000;
            local_1Ch = (S_006F261D_m1C *)((int)D_00DB25E0->f70 + 64);
            local_1Ch->f00 = (float)arg0 + (float)arg2;
            local_1Ch->f04 = (float)arg1;
            local_1Ch->f08 = arg5;
            local_1Ch->f0C = 0x3f800000;
            local_1Ch->f10 = -0x70000000;
            local_1Ch->f14 = -0x1000000;
            local_20d = (S_006F261D_m20 *)((int)D_00DB25E0->f70 + 96);
            local_20d->f00 = (float)arg0 + (float)arg2;
            local_20d->f04 = (float)arg1 + (float)(local_30k = arg3 / 2);
            local_20d->f08 = arg5;
            local_20d->f0C = 0x3f800000;
            local_20d->f10 = arg4;
            local_20d->f14 = -0x1000000;
        }
    }
}

/* @draft 0x006F28F5 ff7 func_006F28F5 */
void func_006F28F5(int arg0, int arg1, int arg2, int arg3)
{
    int local_68i;
    int local_64j;
    int local_60j;
    int local_5Cj;
    S_006F28F5_m58 *local_58h;
    S_006F28F5_m54 *local_54h;
    S_006F28F5_m50 *local_50e;
    S_006F28F5_m4C *local_4Ch;
    S_006F28F5_m48 *local_48f;
    S_006F28F5_m44 *local_44c;
    S_006F28F5_m40 *local_40;
    S_006F28F5_m4C *local_3Ch;
    int local_38d;
    int local_34b;
    int local_30c[1];
    int local_2Cf;
    int local_28p[1];
    S_006F28F5_m24 *local_24a;
    S_006F28F5_m20 *local_20a;
    S_006F28F5_m1C *local_1Ca;
    S_006F28F5_m18 *local_18n;
    S_006F28F5_m14 *local_14o;
    S_006F28F5_m10 *local_10l;
    S_006F28F5_mC *local_Ck;
    S_006F28F5_m18 *local_8i;
    int local_4i;

    if (!func_006C3DB2()) {
    } else {
        arg0 += D_00DB2644;
        arg1 += D_00DB2648;
        local_4i = 0x3e99999a;
        if (D_00DB2654) {
            if (func_0066DC3B(2, D_00DB25DC)) {
                local_8i = (S_006F28F5_m18 *)D_00DB25DC->f70;
                local_8i->f00 = (float)arg0;
                local_8i->f04 = (float)arg1;
                local_8i->f08 = local_4i;
                local_8i->f0C = 0x3f800000;
                local_8i->f10 = -0x1000000;
                local_8i->f14 = -0x1000000;
                local_Ck = (S_006F28F5_mC *)((int)D_00DB25DC->f70 + 32);
                local_Ck->f00 = (float)arg0;
                local_Ck->f04 = (float)arg1 + (float)(local_5Cj = arg3 / 3);
                local_Ck->f08 = local_4i;
                local_Ck->f0C = 0x3f800000;
                local_Ck->f10 = 0;
                local_Ck->f14 = -0x1000000;
                local_10l = (S_006F28F5_m10 *)((int)D_00DB25DC->f70 + 64);
                local_10l->f00 = (float)arg0 + (float)arg2;
                local_10l->f04 = (float)arg1;
                local_10l->f08 = local_4i;
                local_10l->f0C = 0x3f800000;
                local_10l->f10 = -0x1000000;
                local_10l->f14 = -0x1000000;
                local_14o = (S_006F28F5_m14 *)((int)D_00DB25DC->f70 + 96);
                local_14o->f00 = (float)arg0 + (float)arg2;
                local_14o->f04 = (float)arg1 + (float)(local_60j = arg3 / 3);
                local_14o->f08 = local_4i;
                local_14o->f0C = 0x3f800000;
                local_14o->f10 = 0;
                local_14o->f14 = -0x1000000;
                *(int *)((char *)D_00DB25DC + 112) += (int)D_00DB25DC->f40;
                local_18n = (S_006F28F5_m18 *)D_00DB25DC->f70;
                local_18n->f00 = (float)arg0;
                local_18n->f04 = (float)arg1 + (float)arg3 - (float)(local_64j = arg3 / 3);
                local_18n->f08 = local_4i;
                local_18n->f0C = 0x3f800000;
                local_18n->f10 = 0;
                local_18n->f14 = -0x1000000;
                local_1Ca = (S_006F28F5_m1C *)((int)D_00DB25DC->f70 + 32);
                local_1Ca->f00 = (float)arg0;
                local_1Ca->f04 = (float)arg1 + (float)arg3;
                local_1Ca->f08 = local_4i;
                local_1Ca->f0C = 0x3f800000;
                local_1Ca->f10 = -0x1000000;
                local_1Ca->f14 = -0x1000000;
                local_20a = (S_006F28F5_m20 *)((int)D_00DB25DC->f70 + 64);
                local_20a->f00 = (float)arg0 + (float)arg2;
                local_20a->f04 = (float)arg1 + (float)arg3 - (float)(local_68i = arg3 / 3);
                local_20a->f08 = local_4i;
                local_20a->f0C = 0x3f800000;
                local_20a->f10 = 0;
                local_20a->f14 = -0x1000000;
                local_24a = (S_006F28F5_m24 *)((int)D_00DB25DC->f70 + 96);
                local_24a->f00 = (float)arg0 + (float)arg2;
                local_24a->f04 = (float)arg1 + (float)arg3;
                local_24a->f08 = local_4i;
                local_24a->f0C = 0x3f800000;
                local_24a->f10 = -0x1000000;
                local_24a->f14 = -0x1000000;
            }
        } else {
            if (func_0066DC3B(16, D_00DB25E8)) {
                local_30c[0] = 0;
                local_28p[0] = local_30c[0];
                for (local_2Cf = 0; local_2Cf < 8; local_2Cf++) {
                    local_38d = local_2Cf * 2;
                    local_34b = local_38d + 2;
                    *(u8 *)((char *)local_28p + 3) = 224 - local_2Cf * 28;
                    *(u8 *)((char *)local_30c + 3) = local_2Cf * 28;
                    local_3Ch = (S_006F28F5_m4C *)D_00DB25E8->f70;
                    local_3Ch->f00 = (float)arg0;
                    local_3Ch->f04 = (float)arg1 + (float)local_38d;
                    local_3Ch->f08 = local_4i;
                    local_3Ch->f0C = 0x3f800000;
                    local_3Ch->f10 = local_28p[0];
                    local_3Ch->f14 = -0x1000000;
                    local_40 = (S_006F28F5_m40 *)((int)D_00DB25E8->f70 + 32);
                    local_40->f00 = (float)arg0;
                    local_40->f04 = (float)arg1 + (float)local_34b;
                    local_40->f08 = local_4i;
                    local_40->f0C = 0x3f800000;
                    local_40->f10 = local_28p[0];
                    local_40->f14 = -0x1000000;
                    local_44c = (S_006F28F5_m44 *)((int)D_00DB25E8->f70 + 64);
                    local_44c->f00 = (float)arg0 + (float)arg2;
                    local_44c->f04 = (float)arg1 + (float)local_38d;
                    local_44c->f08 = local_4i;
                    local_44c->f0C = 0x3f800000;
                    local_44c->f10 = local_28p[0];
                    local_44c->f14 = -0x1000000;
                    local_48f = (S_006F28F5_m48 *)((int)D_00DB25E8->f70 + 96);
                    local_48f->f00 = (float)arg0 + (float)arg2;
                    local_48f->f04 = (float)arg1 + (float)local_34b;
                    local_48f->f08 = local_4i;
                    local_48f->f0C = 0x3f800000;
                    local_48f->f10 = local_28p[0];
                    local_48f->f14 = -0x1000000;
                    *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
                    local_4Ch = (S_006F28F5_m4C *)D_00DB25E8->f70;
                    local_4Ch->f00 = (float)arg0;
                    local_4Ch->f04 = (float)arg1 + (float)arg3 - (float)local_34b;
                    local_4Ch->f08 = local_4i;
                    local_4Ch->f0C = 0x3f800000;
                    local_4Ch->f10 = local_28p[0];
                    local_4Ch->f14 = -0x1000000;
                    local_50e = (S_006F28F5_m50 *)((int)D_00DB25E8->f70 + 32);
                    local_50e->f00 = (float)arg0;
                    local_50e->f04 = (float)arg1 + (float)arg3 - (float)local_38d;
                    local_50e->f08 = local_4i;
                    local_50e->f0C = 0x3f800000;
                    local_50e->f10 = local_28p[0];
                    local_50e->f14 = -0x1000000;
                    local_54h = (S_006F28F5_m54 *)((int)D_00DB25E8->f70 + 64);
                    local_54h->f00 = (float)arg0 + (float)arg2;
                    local_54h->f04 = (float)arg1 + (float)arg3 - (float)local_34b;
                    local_54h->f08 = local_4i;
                    local_54h->f0C = 0x3f800000;
                    local_54h->f10 = local_28p[0];
                    local_54h->f14 = -0x1000000;
                    local_58h = (S_006F28F5_m58 *)((int)D_00DB25E8->f70 + 96);
                    local_58h->f00 = (float)arg0 + (float)arg2;
                    local_58h->f04 = (float)arg1 + (float)arg3 - (float)local_38d;
                    local_58h->f08 = local_4i;
                    local_58h->f0C = 0x3f800000;
                    local_58h->f10 = local_28p[0];
                    local_58h->f14 = -0x1000000;
                    if (local_2Cf != 8) {
                        *(int *)((char *)D_00DB25E8 + 112) += (int)D_00DB25E8->f40;
                    }
                }
            }
        }
    }
}

/* @draft 0x006F2F00 ff7 func_006F2F00 */
void func_006F2F00(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9)
{
    S_006F2F00_m24 *local_24k;
    S_006F2F00_m20 *local_20i;
    S_006F2F00_m1C *local_1Cj;
    S_006F2F00_m18 *local_18e;
    float local_14b;
    float local_10;
    float local_Ci;
    float local_8h;
    S_00428FFC_mC *local_4i;

    if (!func_006C3DB2()) {
    } else {
        local_4i = arg7 ? D_00DB263C : D_00DB2634;
        arg0 += D_00DB2644;
        arg1 += D_00DB2648;
        if (func_0066DC3B(1, local_4i)) {
            local_8h = (float)arg2 * 0.00390625f;
            local_Ci = (float)arg3 * 0.00390625f;
            local_10 = (float)arg4 * 0.00390625f;
            local_14b = (float)arg5 * 0.00390625f;
            local_18e = (S_006F2F00_m18 *)local_4i->f70;
            local_18e->f00 = (float)arg0;
            local_18e->f04 = (float)arg1;
            local_18e->f08 = arg9;
            local_18e->f0C = 0x3f800000;
            local_18e->f10 = -0x7f000001;
            local_18e->f14 = -0x1000000;
            local_18e->f18 = *(int *)&local_8h;
            local_18e->f1C = *(int *)&local_Ci;
            local_1Cj = (S_006F2F00_m1C *)((int)local_4i->f70 + 32);
            local_1Cj->f00 = (float)arg0;
            local_1Cj->f04 = (float)arg1 + (float)arg5;
            local_1Cj->f08 = arg9;
            local_1Cj->f0C = 0x3f800000;
            local_1Cj->f10 = -0x7f000001;
            local_1Cj->f14 = -0x1000000;
            local_1Cj->f18 = *(int *)&local_8h;
            local_1Cj->f1C = local_Ci + local_14b;
            local_20i = (S_006F2F00_m20 *)((int)local_4i->f70 + 64);
            local_20i->f00 = (float)arg0 + (float)arg4;
            local_20i->f04 = (float)arg1;
            local_20i->f08 = arg9;
            local_20i->f0C = 0x3f800000;
            local_20i->f10 = -0x7f000001;
            local_20i->f14 = -0x1000000;
            local_20i->f18 = local_8h + local_10;
            local_20i->f1C = *(int *)&local_Ci;
            local_24k = (S_006F2F00_m24 *)((int)local_4i->f70 + 96);
            local_24k->f00 = (float)arg0 + (float)arg4;
            local_24k->f04 = (float)arg1 + (float)arg5;
            local_24k->f08 = arg9;
            local_24k->f0C = 0x3f800000;
            local_24k->f10 = -0x7f000001;
            local_24k->f14 = -0x1000000;
            local_24k->f18 = local_8h + local_10;
            local_24k->f1C = local_Ci + local_14b;
            *local_4i->f78 = arg6;
            local_4i->f7C = (S_00428FFC_mC *)arg6;
        }
    }
}

/* @draft 0x006F3116 ff7 func_006F3116 */
void func_006F3116(int arg0, int arg1, int arg2, s8 arg3, s8 arg4, int arg5)
{
    S_006F3116_m44 *local_44i;
    S_006F3116_m40 *local_40k;
    S_006F3116_m3C *local_3Ck;
    S_006F3646_m38 *local_38h;
    S_006F3116_m34 *local_34f;
    S_006F3116_m30 *local_30g;
    S_006F3116_m2C *local_2Cg;
    S_006F3646_m38 *local_28e;
    float local_24b;
    float local_20c;
    float local_1Cc;
    float local_18a;
    s16 local_14n;
    int local_10o;
    u32 local_Ck;
    u32 local_8i;
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else {
        arg1 += D_00DB2648;
        local_8i = 1;
        local_4i = local_8i;
        for (local_14n = 1; local_14n < arg3; local_14n++) {
            local_8i *= 10;
        }
        local_Ck = arg2;
        if (arg3 == 3 && local_Ck > 999) {
            local_Ck = 999;
        }
        for (local_14n = 1; local_14n < arg3; local_14n++) {
            if (!local_4i || local_Ck / local_8i) {
                local_4i = 0;
                if (func_0066DC3B(1, D_00DB2634)) {
                    local_18a = (float)(local_Ck / local_8i * 8 + 136) * 0.00390625f;
                    local_1Cc = 0.0f;
                    local_20c = 0.02734375f;
                    local_24b = 0.03125f;
                    if (D_00DB28C4) {
                        local_10o = arg0 + (local_14n - 1) * 6 + D_00DB2644;
                    } else {
                        local_10o = arg0 + (local_14n - 1) * 7 + D_00DB2644;
                    }
                    local_28e = (S_006F3646_m38 *)D_00DB2634->f70;
                    local_28e->f00 = (float)local_10o;
                    local_28e->f04 = (float)arg1;
                    local_28e->f08 = arg5;
                    local_28e->f0C = 0x3f800000;
                    local_28e->f10 = -0x7f000001;
                    local_28e->f14 = -0x1000000;
                    local_28e->f18 = *(int *)&local_18a;
                    local_28e->f1C = *(int *)&local_1Cc;
                    local_2Cg = (S_006F3116_m2C *)((int)D_00DB2634->f70 + 32);
                    local_2Cg->f00 = (float)local_10o;
                    local_2Cg->f04 = (float)arg1 + 8.0f;
                    local_2Cg->f08 = arg5;
                    local_2Cg->f0C = 0x3f800000;
                    local_2Cg->f10 = -0x7f000001;
                    local_2Cg->f14 = -0x1000000;
                    local_2Cg->f18 = *(int *)&local_18a;
                    local_2Cg->f1C = local_1Cc + local_24b;
                    local_30g = (S_006F3116_m30 *)((int)D_00DB2634->f70 + 64);
                    local_30g->f00 = (float)local_10o + 7.0f;
                    local_30g->f04 = (float)arg1;
                    local_30g->f08 = arg5;
                    local_30g->f0C = 0x3f800000;
                    local_30g->f10 = -0x7f000001;
                    local_30g->f14 = -0x1000000;
                    local_30g->f18 = local_18a + local_20c;
                    local_30g->f1C = *(int *)&local_1Cc;
                    local_34f = (S_006F3116_m34 *)((int)D_00DB2634->f70 + 96);
                    local_34f->f00 = (float)local_10o + 7.0f;
                    local_34f->f04 = (float)arg1 + 8.0f;
                    local_34f->f08 = arg5;
                    local_34f->f0C = 0x3f800000;
                    local_34f->f10 = -0x7f000001;
                    local_34f->f14 = -0x1000000;
                    local_34f->f18 = local_18a + local_20c;
                    local_34f->f1C = local_1Cc + local_24b;
                    *D_00DB2634->f78 = arg4;
                    D_00DB2634->f7C = (S_00428FFC_mC *)arg4;
                }
            }
            local_Ck %= local_8i;
            local_8i /= 10;
        }
        if (func_0066DC3B(1, D_00DB2634)) {
            local_18a = (float)(local_Ck * 8 + 136) * 0.00390625f;
            local_1Cc = 0.0f;
            local_20c = 0.02734375f;
            local_24b = 0.03125f;
            if (D_00DB28C4) {
                local_10o = arg0 + (arg3 - 1) * 6 + D_00DB2644;
            } else {
                local_10o = arg0 + (arg3 - 1) * 7 + D_00DB2644;
            }
            local_38h = (S_006F3646_m38 *)D_00DB2634->f70;
            local_38h->f00 = (float)local_10o;
            local_38h->f04 = (float)arg1;
            local_38h->f08 = arg5;
            local_38h->f0C = 0x3f800000;
            local_38h->f10 = -0x7f000001;
            local_38h->f14 = -0x1000000;
            local_38h->f18 = *(int *)&local_18a;
            local_38h->f1C = *(int *)&local_1Cc;
            local_3Ck = (S_006F3116_m3C *)((int)D_00DB2634->f70 + 32);
            local_3Ck->f00 = (float)local_10o;
            local_3Ck->f04 = (float)arg1 + 8.0f;
            local_3Ck->f08 = arg5;
            local_3Ck->f0C = 0x3f800000;
            local_3Ck->f10 = -0x7f000001;
            local_3Ck->f14 = -0x1000000;
            local_3Ck->f18 = *(int *)&local_18a;
            local_3Ck->f1C = local_1Cc + local_24b;
            local_40k = (S_006F3116_m40 *)((int)D_00DB2634->f70 + 64);
            local_40k->f00 = (float)local_10o + 7.0f;
            local_40k->f04 = (float)arg1;
            local_40k->f08 = arg5;
            local_40k->f0C = 0x3f800000;
            local_40k->f10 = -0x7f000001;
            local_40k->f14 = -0x1000000;
            local_40k->f18 = local_18a + local_20c;
            local_40k->f1C = *(int *)&local_1Cc;
            local_44i = (S_006F3116_m44 *)((int)D_00DB2634->f70 + 96);
            local_44i->f00 = (float)local_10o + 7.0f;
            local_44i->f04 = (float)arg1 + 8.0f;
            local_44i->f08 = arg5;
            local_44i->f0C = 0x3f800000;
            local_44i->f10 = -0x7f000001;
            local_44i->f14 = -0x1000000;
            local_44i->f18 = local_18a + local_20c;
            local_44i->f1C = local_1Cc + local_24b;
            *D_00DB2634->f78 = arg4;
            D_00DB2634->f7C = (S_00428FFC_mC *)arg4;
        }
    }
}

/* @draft 0x006F3646 ff7 func_006F3646 */
void func_006F3646(int arg0, int arg1, int arg2, u8 arg3, u8 arg4, int arg5)
{
    S_006F3646_m44 *local_44i;
    S_006F3646_m40 *local_40k;
    S_006F3646_m3C *local_3Ck;
    S_006F3646_m38 *local_38h;
    S_006F3646_m34 *local_34f;
    S_006F3646_m30 *local_30g;
    S_006F3646_m2C *local_2Cg;
    S_006F3646_m38 *local_28e;
    float local_24b;
    float local_20c;
    float local_1Cc;
    float local_18a;
    s16 local_14n;
    int local_10o;
    u32 local_Ck;
    u32 local_8i;
    s16 local_4i;

    if (!func_006C3DB2()) {
    } else {
        arg1 += D_00DB2648;
        local_8i = 1;
        local_4i = local_8i;
        for (local_14n = 1; local_14n < arg3; local_14n++) {
            local_8i *= 10;
        }
        local_Ck = arg2;
        for (local_14n = 1; local_14n < arg3; local_14n++) {
            if (func_0066DC3B(1, D_00DB2634)) {
                local_18a = (float)(local_Ck / local_8i * 8 + 136) * 0.00390625f;
                local_1Cc = 0.0f;
                local_20c = 0.02734375f;
                local_24b = 0.03125f;
                if (D_00DB28C4) {
                    local_10o = arg0 + (local_14n - 1) * 6 + D_00DB2644;
                } else {
                    local_10o = arg0 + (local_14n - 1) * 7 + D_00DB2644;
                }
                local_28e = (S_006F3646_m38 *)D_00DB2634->f70;
                local_28e->f00 = (float)local_10o;
                local_28e->f04 = (float)arg1;
                local_28e->f08 = arg5;
                local_28e->f0C = 0x3f800000;
                local_28e->f10 = -0x7f000001;
                local_28e->f14 = -0x1000000;
                local_28e->f18 = *(int *)&local_18a;
                local_28e->f1C = *(int *)&local_1Cc;
                local_2Cg = (S_006F3646_m2C *)((int)D_00DB2634->f70 + 32);
                local_2Cg->f00 = (float)local_10o;
                local_2Cg->f04 = (float)arg1 + 8.0f;
                local_2Cg->f08 = arg5;
                local_2Cg->f0C = 0x3f800000;
                local_2Cg->f10 = -0x7f000001;
                local_2Cg->f14 = -0x1000000;
                local_2Cg->f18 = *(int *)&local_18a;
                local_2Cg->f1C = local_1Cc + local_24b;
                local_30g = (S_006F3646_m30 *)((int)D_00DB2634->f70 + 64);
                local_30g->f00 = (float)local_10o + 7.0f;
                local_30g->f04 = (float)arg1;
                local_30g->f08 = arg5;
                local_30g->f0C = 0x3f800000;
                local_30g->f10 = -0x7f000001;
                local_30g->f14 = -0x1000000;
                local_30g->f18 = local_18a + local_20c;
                local_30g->f1C = *(int *)&local_1Cc;
                local_34f = (S_006F3646_m34 *)((int)D_00DB2634->f70 + 96);
                local_34f->f00 = (float)local_10o + 7.0f;
                local_34f->f04 = (float)arg1 + 8.0f;
                local_34f->f08 = arg5;
                local_34f->f0C = 0x3f800000;
                local_34f->f10 = -0x7f000001;
                local_34f->f14 = -0x1000000;
                local_34f->f18 = local_18a + local_20c;
                local_34f->f1C = local_1Cc + local_24b;
                *D_00DB2634->f78 = arg4;
                D_00DB2634->f7C = (S_00428FFC_mC *)arg4;
            }
            local_Ck %= local_8i;
            local_8i /= 10;
        }
        if (func_0066DC3B(1, D_00DB2634)) {
            local_18a = (float)(local_Ck * 8 + 136) * 0.00390625f;
            local_1Cc = 0.0f;
            local_20c = 0.02734375f;
            local_24b = 0.03125f;
            if (D_00DB28C4) {
                local_10o = arg0 + (arg3 - 1) * 6 + D_00DB2644;
            } else {
                local_10o = arg0 + (arg3 - 1) * 7 + D_00DB2644;
            }
            local_38h = (S_006F3646_m38 *)D_00DB2634->f70;
            local_38h->f00 = (float)local_10o;
            local_38h->f04 = (float)arg1;
            local_38h->f08 = arg5;
            local_38h->f0C = 0x3f800000;
            local_38h->f10 = -0x7f000001;
            local_38h->f14 = -0x1000000;
            local_38h->f18 = *(int *)&local_18a;
            local_38h->f1C = *(int *)&local_1Cc;
            local_3Ck = (S_006F3646_m3C *)((int)D_00DB2634->f70 + 32);
            local_3Ck->f00 = (float)local_10o;
            local_3Ck->f04 = (float)arg1 + 8.0f;
            local_3Ck->f08 = arg5;
            local_3Ck->f0C = 0x3f800000;
            local_3Ck->f10 = -0x7f000001;
            local_3Ck->f14 = -0x1000000;
            local_3Ck->f18 = *(int *)&local_18a;
            local_3Ck->f1C = local_1Cc + local_24b;
            local_40k = (S_006F3646_m40 *)((int)D_00DB2634->f70 + 64);
            local_40k->f00 = (float)local_10o + 7.0f;
            local_40k->f04 = (float)arg1;
            local_40k->f08 = arg5;
            local_40k->f0C = 0x3f800000;
            local_40k->f10 = -0x7f000001;
            local_40k->f14 = -0x1000000;
            local_40k->f18 = local_18a + local_20c;
            local_40k->f1C = *(int *)&local_1Cc;
            local_44i = (S_006F3646_m44 *)((int)D_00DB2634->f70 + 96);
            local_44i->f00 = (float)local_10o + 7.0f;
            local_44i->f04 = (float)arg1 + 8.0f;
            local_44i->f08 = arg5;
            local_44i->f0C = 0x3f800000;
            local_44i->f10 = -0x7f000001;
            local_44i->f14 = -0x1000000;
            local_44i->f18 = local_18a + local_20c;
            local_44i->f1C = local_1Cc + local_24b;
            *D_00DB2634->f78 = arg4;
            D_00DB2634->f7C = (S_00428FFC_mC *)arg4;
        }
    }
}

/* @draft 0x006F3B5E ff7 func_006F3B5E */
void func_006F3B5E(int arg0, int arg1, int arg2, int arg3)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    arg0 += D_00DB2644;
    arg1 += D_00DB2648;
    func_00660965(0, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25D8, local_4i);
    func_0066E00A(D_00DB2634, local_4i);
    func_0066E00A(D_00DB2630, local_4i);
    func_0066E00A(D_00DB25C0, local_4i);
    func_00660965(1, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB263C, local_4i);
    func_0066E00A(D_00DB25DC, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2630);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2634);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB263C);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D8);
    func_0066014A(arg0, arg1, arg2, arg3, local_4i);
}

/* @draft 0x006F3CA6 ff7 func_006F3CA6 */
void func_006F3CA6(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00660965(0, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25D8, local_4i);
    func_0066E00A(D_00DB2634, local_4i);
    func_0066E00A(D_00DB2630, local_4i);
    func_0066E00A(D_00DB25C0, local_4i);
    func_00660965(1, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25DC, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
    func_0066E00A(D_00DB263C, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2630);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2634);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB263C);
    func_0066014A(D_00DB2644, D_00DB2648, D_00DB264C, D_00DB2650, local_4i);
}

/* @draft 0x006F3DE1 ff7 func_006F3DE1 */
void func_006F3DE1(S_0040AA70_m8 *arg0)
{
    if (D_00DB28F4 != 1) {
        func_0066E00A(D_00DB25F4, arg0);
        func_0066E00A(D_00DB25F8, arg0);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25F4);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB25F8);
    } else {
        func_0066E00A(D_00DB2630, arg0);
        func_0066DFF5((S_0066EFC8_8 *)D_00DB2630);
    }
}
