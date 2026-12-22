#include "game.h"

/* @draft 0x006DCDF0 ff7 func_006DCDF0 */
void func_006DCDF0(S_006DCDF0_8 *arg0, u8 arg1, u8 arg2, u8 arg3)
{
    arg0->f02 = arg1;
    arg0->f01 = arg2;
    arg0->f00 = arg3;
    arg0->f03 = 128;
}

/* @draft 0x006DCE16 ff7 func_006DCE16 */
void func_006DCE16(void)
{
}

/* @draft 0x006DCE1B ff7 func_006DCE1B */
void func_006DCE1B(int arg0, int arg1, int arg2, int arg3)
{
    S_006DCE1B_m20 *local_20k;
    S_006DCE1B_m1C *local_1Cl;
    S_006DCE1B_m18 *local_18g;
    S_006DCE1B_m14 *local_14e;
    float local_10c;
    float local_Ch;
    float local_8g;
    float local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (func_0066DC3B(1, (S_00428FFC_mC *)D_00DB25FC[arg2])) {
            local_8g = 0.0f;
            local_4i = local_8g;
            local_Ch = 0.65625f;
            local_10c = 0.75f;
            local_14e = (S_006DCE1B_m14 *)*(int *)((char *)D_00DB25FC[arg2] + 112);
            local_14e->f00 = (float)arg0;
            local_14e->f04 = (float)arg1;
            local_14e->f08 = arg3;
            local_14e->f0C = 0x3f800000;
            local_14e->f10 = -0x7f000001;
            local_14e->f14 = -0x1000000;
            local_14e->f18 = *(int *)&local_4i;
            local_14e->f1C = *(int *)&local_8g;
            local_18g = (S_006DCE1B_m18 *)(*(int *)((char *)D_00DB25FC[arg2] + 112) + 32);
            local_18g->f00 = (float)arg0;
            local_18g->f04 = (float)arg1 + 96.0f;
            local_18g->f08 = arg3;
            local_18g->f0C = 0x3f800000;
            local_18g->f10 = -0x7f000001;
            local_18g->f14 = -0x1000000;
            local_18g->f18 = *(int *)&local_4i;
            local_18g->f1C = local_8g + local_10c;
            local_1Cl = (S_006DCE1B_m1C *)(*(int *)((char *)D_00DB25FC[arg2] + 112) + 64);
            local_1Cl->f00 = (float)arg0 + 84.0f;
            local_1Cl->f04 = (float)arg1;
            local_1Cl->f08 = arg3;
            local_1Cl->f0C = 0x3f800000;
            local_1Cl->f10 = -0x7f000001;
            local_1Cl->f14 = -0x1000000;
            local_1Cl->f18 = local_4i + local_Ch;
            local_1Cl->f1C = *(int *)&local_8g;
            local_20k = (S_006DCE1B_m20 *)(*(int *)((char *)D_00DB25FC[arg2] + 112) + 96);
            local_20k->f00 = (float)arg0 + 84.0f;
            local_20k->f04 = (float)arg1 + 96.0f;
            local_20k->f08 = arg3;
            local_20k->f0C = 0x3f800000;
            local_20k->f10 = -0x7f000001;
            local_20k->f14 = -0x1000000;
            local_20k->f18 = local_4i + local_Ch;
            local_20k->f1C = local_8g + local_10c;
            *(u8 *)*(int *)((char *)D_00DB25FC[arg2] + 120) = 0;
            *(int *)((char *)D_00DB25FC[arg2] + 124) = 0;
        }
    }
}

/* @draft 0x006DD021 ff7 func_006DD021 */
void func_006DD021(void)
{
}

/* @draft 0x006DD026 ff7 func_006DD026 */
void func_006DD026(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    S_006DD026_m20 *local_20k;
    S_006DD026_m1C *local_1Cl;
    S_006DD026_m18 *local_18g;
    S_006DD026_m14 *local_14e;
    float local_10c;
    float local_Ch;
    float local_8g;
    float local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (arg4 == 9) {
            arg4 = 8;
        }
        if (func_0066DC3B(1, (S_00428FFC_mC *)D_00DB2608[arg4])) {
            local_8g = 0.0f;
            local_4i = local_8g;
            local_Ch = 0.65625f;
            local_10c = 0.75f;
            local_14e = (S_006DD026_m14 *)*(int *)((char *)D_00DB2608[arg4] + 112);
            local_14e->f00 = (float)arg0;
            local_14e->f04 = (float)arg1;
            local_14e->f08 = arg5;
            local_14e->f0C = 0x3f800000;
            local_14e->f10 = -0x7f000001;
            local_14e->f14 = -0x1000000;
            local_14e->f18 = *(int *)&local_4i;
            local_14e->f1C = *(int *)&local_8g;
            local_18g = (S_006DD026_m18 *)(*(int *)((char *)D_00DB2608[arg4] + 112) + 32);
            local_18g->f00 = (float)arg0;
            local_18g->f04 = (float)arg1 + (float)arg3;
            local_18g->f08 = arg5;
            local_18g->f0C = 0x3f800000;
            local_18g->f10 = -0x7f000001;
            local_18g->f14 = -0x1000000;
            local_18g->f18 = *(int *)&local_4i;
            local_18g->f1C = local_8g + local_10c;
            local_1Cl = (S_006DD026_m1C *)(*(int *)((char *)D_00DB2608[arg4] + 112) + 64);
            local_1Cl->f00 = (float)arg0 + (float)arg2;
            local_1Cl->f04 = (float)arg1;
            local_1Cl->f08 = arg5;
            local_1Cl->f0C = 0x3f800000;
            local_1Cl->f10 = -0x7f000001;
            local_1Cl->f14 = -0x1000000;
            local_1Cl->f18 = local_4i + local_Ch;
            local_1Cl->f1C = *(int *)&local_8g;
            local_20k = (S_006DD026_m20 *)(*(int *)((char *)D_00DB2608[arg4] + 112) + 96);
            local_20k->f00 = (float)arg0 + (float)arg2;
            local_20k->f04 = (float)arg1 + (float)arg3;
            local_20k->f08 = arg5;
            local_20k->f0C = 0x3f800000;
            local_20k->f10 = -0x7f000001;
            local_20k->f14 = -0x1000000;
            local_20k->f18 = local_4i + local_Ch;
            local_20k->f1C = local_8g + local_10c;
            *(u8 *)*(int *)((char *)D_00DB2608[arg4] + 120) = 0;
            *(int *)((char *)D_00DB2608[arg4] + 124) = 0;
        }
    }
}

/* WHAT IT DOES: Draws the text of a window on the 640 by 480 screen, letter by letter.
 * HOW: Goes through the codes of the text: 231 is a new line, 232, 233 and 255 end it, 246 to 249 are
 *      pictures of 32 pixels, 250 to 254 take the next letter from another part of the font. After 254
 *      the codes from 210 on are orders: a color, or one of three switches (blinking, running colors,
 *      letters of equal width). A letter that does not fit starts a new line. Each letter is four
 *      vertices.
 * Entry: x, y, width, the text, depth. Exit: the y of the last line; D_00DB5298 counts the codes,
 *      D_00DB52B4 the letters still to show. */
/* @implements 0x006DD22D ff7 func_006DD22D */
s16 func_006DD22D(s16 arg0, s16 arg1, s16 arg2, u8 *arg3, int arg4)
{
    S_006DD22D_m6C *local_6Cl;
    S_006DD22D_m68 *local_68j;
    S_006DD22D_m64 *local_64j;
    S_006DD22D_m60 *local_60g;
    S_006DD22D_m5C *local_5Cj;
    S_006DD22D_m58 *local_58h;
    S_006DD22D_m54 *local_54e;
    S_006DD22D_m50 *local_50e;
    s16 local_4Ci;
    s16 local_48f;
    float local_44c;
    float local_40e;
    s16 local_3Ch;
    float local_38a;
    s16 local_34b;
    s16 local_30c;
    float local_2Cc;
    s16 local_28p;
    s16 local_24a;
    S_00428FFC_mC *local_20a;
    s16 local_1Ca;
    s16 local_18o;
    s16 local_14o;
    s16 local_10l;
    u16 local_Ck;
    s16 local_8i;
    float local_4i;

    local_Ck = 0;
    for (local_24a = 0; local_24a < 0x400; local_24a++, local_Ck++) {
        local_48f = *arg3;
        if (!D_00DB52B4 || (*arg3 == 255 || (*arg3 == 232 || *arg3 == 233))) {
            break;
        }
        if (*arg3 == 231) {
            arg0 = D_00DB529C + 16;
            arg1 += 32;
            arg3++;
            D_00DB52A0++;
            D_00DB5298++;
            continue;
        }
        local_4Ci = 0;
        local_30c = local_4Ci;
        switch ((u32)*arg3) {
        case 250:
            D_00DB5298++;
            arg3++;
            local_10l = 132;
            local_1Ca = 231;
            break;
        case 251:
            D_00DB5298++;
            arg3++;
            local_10l = 0;
            local_4Ci = 16;
            local_1Ca = 441;
            break;
        case 252:
            D_00DB5298++;
            arg3++;
            local_10l = 132;
            local_4Ci = 16;
            local_1Ca = 672;
            break;
        case 253:
            D_00DB5298++;
            arg3++;
            local_10l = 132;
            local_1Ca = 882;
            local_30c = 0xffc0;
            break;
        case 254:
            arg3++;
            D_00DB5298++;
            if (*arg3 < 210) {
                local_10l = 132;
                local_4Ci = 16;
                local_1Ca = 0x444;
                local_30c = 0xffc0;
            } else {
                D_00DB5298++;
                if (*arg3 < 218) {
                    D_009106E8 = *arg3 - 210;
                    arg3++;
                    continue;
                }
                if (*arg3 == 218) {
                    D_00DB52A8 ^= 1;
                    arg3++;
                    continue;
                }
                if (*arg3 == 219) {
                    D_00DB52AC ^= 1;
                    arg3++;
                    continue;
                }
                if (*arg3 == 233) {
                    D_00DB52BC ^= 1;
                    arg3++;
                    continue;
                }
            }
            break;
        default:
            if (*arg3 >= 246 && *arg3 <= 249) {
                switch ((u32)(*arg3 - 246)) {
                case 0:
                    local_8i = 192;
                    local_10l = 128;
                    local_20a = D_00DB25B0;
                    break;
                case 1:
                    local_8i = 32;
                    local_10l = 128;
                    local_20a = D_00DB25B4;
                    break;
                case 2:
                    local_8i = 0;
                    local_10l = 128;
                    local_20a = D_00DB25B4;
                    break;
                case 3:
                    local_8i = 224;
                    local_10l = 128;
                    local_20a = D_00DB25B0;
                }
                if (func_0066DC3B(1, local_20a)) {
                    local_2Cc = (float)local_8i * 0.00390625f;
                    local_38a = 0.5f;
                    local_40e = 0.125f;
                    local_44c = 0.125f;
                    local_50e = (S_006DD22D_m50 *)local_20a->f70;
                    local_50e->f00 = (float)arg0;
                    local_50e->f04 = (float)arg1 - 4.0f;
                    local_50e->f08 = arg4;
                    local_50e->f0C = 0x3f800000;
                    local_50e->f10 = -0x7f000001;
                    local_50e->f14 = -0x1000000;
                    local_50e->f18 = *(int *)&local_2Cc;
                    local_50e->f1C = *(int *)&local_38a;
                    local_54e = (S_006DD22D_m54 *)((int)local_20a->f70 + 32);
                    local_54e->f00 = (float)arg0;
                    local_54e->f04 = (float)arg1 - 4.0f + 32.0f;
                    local_54e->f08 = arg4;
                    local_54e->f0C = 0x3f800000;
                    local_54e->f10 = -0x7f000001;
                    local_54e->f14 = -0x1000000;
                    local_54e->f18 = *(int *)&local_2Cc;
                    local_54e->f1C = local_38a + local_44c;
                    local_58h = (S_006DD22D_m58 *)((int)local_20a->f70 + 64);
                    local_58h->f00 = (float)arg0 + 32.0f;
                    local_58h->f04 = (float)arg1 - 4.0f;
                    local_58h->f08 = arg4;
                    local_58h->f0C = 0x3f800000;
                    local_58h->f10 = -0x7f000001;
                    local_58h->f14 = -0x1000000;
                    local_58h->f18 = local_2Cc + local_40e;
                    local_58h->f1C = *(int *)&local_38a;
                    local_5Cj = (S_006DD22D_m5C *)((int)local_20a->f70 + 96);
                    local_5Cj->f00 = (float)arg0 + 32.0f;
                    local_5Cj->f04 = (float)arg1 - 4.0f + 32.0f;
                    local_5Cj->f08 = arg4;
                    local_5Cj->f0C = 0x3f800000;
                    local_5Cj->f10 = -0x7f000001;
                    local_5Cj->f14 = -0x1000000;
                    local_5Cj->f18 = local_2Cc + local_40e;
                    local_5Cj->f1C = local_38a + local_44c;
                    *local_20a->f78 = 7;
                    local_20a->f7C = (S_00428FFC_mC *)7;
                }
                D_00DB52D0 = 1;
                arg3++;
                D_00DB52B4--;
                D_00DB5298++;
                arg0 += 32;
                continue;
            }
            local_1Ca = 0;
            local_10l = 0;
        }
        if (!D_00DB52A8 && !D_00DB52AC) {
            local_34b = D_009106E8;
        } else if (D_00DB52AC) {
            local_34b = (D_00DB52B0 >> 2) - local_Ck & 7;
        } else if (D_00DB52B0 >> 2 & 1) {
            local_34b = D_009106E8;
        } else {
            if (!D_009106E8) {
                arg0 += local_4Ci;
                continue;
            }
            local_34b = 0;
        }
        local_3Ch = *arg3;
        local_28p = *arg3;
        if (local_28p == 210 || local_28p == 211) {
            local_28p -= 78;
        }
        local_8i = local_28p % 21 * 24;
        local_10l += local_28p / 21 * 24;
        if (arg0 - D_00DB529C + ((D_00DAAB74[local_3Ch + local_1Ca] >> 5) + (D_00DAAB74[local_3Ch + local_1Ca] & 0x1f)) * 2 > arg2) {
            arg0 = D_00DB529C + 16;
            arg1 += 32;
            D_00DB52A0++;
        }
        if (!D_00DB52BC) {
            arg0 += (D_00DAAB74[local_3Ch + local_1Ca] >> 5) * 2;
        }
        if (local_8i > 240) {
            local_14o = local_8i - 256;
            local_4i = 24.0f;
            local_18o = 24;
            local_20a = D_00DB25F8;
        } else {
            if (local_8i == 240) {
                local_14o = local_8i;
                local_4i = 16.0f;
                local_18o = 16;
            } else {
                local_14o = local_8i;
                local_4i = 24.0f;
                local_18o = 24;
            }
            local_20a = D_00DB25F4;
        }
        if (func_0066DC3B(1, local_20a)) {
            local_2Cc = (float)local_14o / 256.0f;
            local_38a = (float)local_10l / 256.0f;
            local_40e = local_4i / 256.0f;
            local_44c = 0.09375f;
            local_60g = (S_006DD22D_m60 *)local_20a->f70;
            local_60g->f00 = (float)arg0;
            local_60g->f04 = (float)arg1;
            local_60g->f08 = arg4;
            local_60g->f0C = 0x3f800000;
            local_60g->f10 = -0x7f000001;
            local_60g->f14 = -0x1000000;
            local_60g->f18 = *(int *)&local_2Cc;
            local_60g->f1C = *(int *)&local_38a;
            local_64j = (S_006DD22D_m64 *)((int)local_20a->f70 + 32);
            local_64j->f00 = (float)arg0;
            local_64j->f04 = (float)arg1 + 24.0f;
            local_64j->f08 = arg4;
            local_64j->f0C = 0x3f800000;
            local_64j->f10 = -0x7f000001;
            local_64j->f14 = -0x1000000;
            local_64j->f18 = *(int *)&local_2Cc;
            local_64j->f1C = local_38a + local_44c;
            local_68j = (S_006DD22D_m68 *)((int)local_20a->f70 + 64);
            local_68j->f00 = (float)arg0 + (float)local_18o;
            local_68j->f04 = (float)arg1;
            local_68j->f08 = arg4;
            local_68j->f0C = 0x3f800000;
            local_68j->f10 = -0x7f000001;
            local_68j->f14 = -0x1000000;
            local_68j->f18 = local_2Cc + local_40e;
            local_68j->f1C = *(int *)&local_38a;
            local_6Cl = (S_006DD22D_m6C *)((int)local_20a->f70 + 96);
            local_6Cl->f00 = (float)arg0 + (float)local_18o;
            local_6Cl->f04 = (float)arg1 + 24.0f;
            local_6Cl->f08 = arg4;
            local_6Cl->f0C = 0x3f800000;
            local_6Cl->f10 = -0x7f000001;
            local_6Cl->f14 = -0x1000000;
            local_6Cl->f18 = local_2Cc + local_40e;
            local_6Cl->f1C = local_38a + local_44c;
            *local_20a->f78 = local_34b * 2;
            local_20a->f7C = (S_00428FFC_mC *)(local_34b * 2);
            D_00DB52D4 = 1;
        }
        if (!D_00DB52BC) {
            arg0 += (D_00DAAB74[local_3Ch + local_1Ca] & 0x1f) * 2;
        } else {
            arg0 += 26;
        }
        D_00DB52B4--;
        arg3++;
        D_00DB5298++;
    }
    return arg1;
}

/* @draft 0x006DDD2A ff7 func_006DDD2A */
void func_006DDD2A(int arg0, int arg1, int arg2, int arg3)
{
    if (!func_006C3DB2()) {
    } else {
        func_006716A4(arg0, arg2, arg1 - arg0, 2, arg3, 0, 0, D_00DB25E4);
    }
}

/* @draft 0x006DDD61 ff7 func_006DDD61 */
void func_006DDD61(S_006DDD61_8 *arg0, int arg1, int arg2, int arg3, int arg4)
{
    arg0->f00 = arg1;
    arg0->f02 = arg2;
    arg0->f04 = arg3;
    arg0->f06 = arg4;
}

/* @draft 0x006DDD91 ff7 func_006DDD91 */
void func_006DDD91(S_006DDD91_8 *arg0, s16 arg1, int arg2)
{
    arg0->f00 += arg1;
    arg0->f02 += arg2;
}

/* @draft 0x006DDDB8 ff7 func_006DDDB8 */
void func_006DDDB8(S_006DDDB8_8 *arg0, S_006DDDB8_C *arg1)
{
    arg0->f00 = arg1->f00;
    arg0->f02 = arg1->f02;
    arg0->f04 = arg1->f04;
    arg0->f06 = arg1->f06;
}

/* @draft 0x006DDDF3 ff7 func_006DDDF3 */
void func_006DDDF3(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00DB5288[local_4i] = D_00910688[local_4i];
    }
}

/* @draft 0x006DDE29 ff7 func_006DDE29 */
void func_006DDE29(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00910688[local_4i] = D_00DB5288[local_4i];
    }
}

/* @draft 0x006DDE5F ff7 func_006DDE5F */
void func_006DDE5F(int *arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        D_00910688[local_4i] = *arg0;
        arg0++;
    }
}

/* @draft 0x006DDE99 ff7 func_006DDE99 */
void func_006DDE99(S_006DDE99_8 *arg0, int arg1, int arg2)
{
    if (!func_006C3DB2()) {
    } else {
        func_006716A4(arg0->f00, arg0->f02, arg0->f04, arg0->f06, arg1, 0, arg2, D_00DB25E4);
    }
}

/* @draft 0x006DDEE0 ff7 func_006DDEE0 */
void func_006DDEE0(P_00DC5CF8 *arg0, float arg1)
{
    int local_240l;
    int local_23Co;
    int local_238l;
    int local_234l;
    int local_230l;
    int local_22Cp;
    int local_228l;
    int local_224l;
    int local_220m;
    int local_21Ca;
    int local_218m;
    int local_214n;
    int local_210n;
    int local_20Ca;
    int local_208n;
    int local_204n;
    int local_200n;
    int local_1FCh;
    int local_1F8b;
    int local_1F4b;
    int local_1F0c;
    int local_1EC;
    int local_1E8b;
    int local_1E4c;
    int local_1E0c;
    int local_1DCf;
    int local_1D8c;
    int local_1D4d;
    int local_1D0d;
    int local_1CCg;
    int local_1C8d;
    int local_1C4d;
    int local_1C0d;
    int local_1BCg;
    int local_1B8d;
    int local_1B4d;
    int local_1B0b;
    int local_1ACe;
    int local_1A8a;
    int local_1A4b;
    int local_1A0b;
    int local_19Ck;
    int local_198g;
    int local_194h;
    int local_190h;
    int local_18Cl;
    int local_188i;
    int local_184i;
    int local_180i;
    int local_17Cl;
    int local_178i;
    int local_174i;
    int local_170i;
    int local_16Cm;
    int local_168f;
    int local_164f;
    int local_160g;
    int local_15Cj;
    int local_158f;
    int local_154g;
    int local_150;
    int local_14Cj;
    int local_148g;
    int local_144h;
    int local_140h;
    int local_13Ck;
    int local_138h;
    int local_134h;
    int local_130h;
    int local_12Cl;
    int local_128h;
    int local_124h;
    int local_120f;
    int local_11Ci;
    int local_118e;
    int local_114f;
    int local_110f;
    int local_10Ci;
    int local_108f;
    int local_104f;
    int local_100f;
    int local_FCm;
    int local_F8j;
    int local_F4j;
    int local_F0j;
    int local_ECm;
    int local_E8j;
    int local_E4j;
    int local_E0j;
    int local_DCm;
    int local_D8g;
    int local_D4g;
    int local_D0h;
    int local_CCk;
    int local_C8g;
    int local_C4h;
    S_006DDEE0_mC0 *local_C0h;
    S_006DDEE0_mBC *local_BCk;
    S_006DDEE0_mB8 *local_B8h;
    S_006DDEE0_mB4 *local_B4i;
    S_006DDEE0_mB0 *local_B0i;
    S_006DDEE0_mAC *local_ACl;
    S_006DDEE0_mA8 *local_A8i;
    S_006DDEE0_mA4 *local_A4i;
    S_006DDEE0_mA0 *local_A0;
    S_006DDEE0_m9C *local_9Cb;
    S_006DDEE0_m98 *local_98o;
    S_006DDEE0_m94 *local_94o;
    S_006DDEE0_m90 *local_90l;
    S_006DDEE0_m8C *local_8Co;
    S_006DDEE0_m88 *local_88l;
    S_006DDEE0_m84 *local_84l;
    S_006DDEE0_m80 *local_80m;
    S_006DDEE0_m7C *local_7Cp;
    S_006DDEE0_m78 *local_78l;
    S_006DDEE0_m74 *local_74m;
    S_006DDEE0_m70 *local_70m;
    S_006DDEE0_m6C *local_6Ca;
    S_006DDEE0_m68 *local_68n;
    S_006DDEE0_m64 *local_64n;
    S_006DDEE0_m60 *local_60n;
    S_006DDEE0_m5C *local_5C;
    S_006DDEE0_m58 *local_58n;
    S_006DDEE0_m54 *local_54n;
    S_006DDEE0_m50 *local_50n;
    S_006DDEE0_m4C *local_4Ca;
    S_006DDEE0_m48 *local_48;
    S_006DDEE0_m44 *local_44k;
    S_006DDEE0_m40 *local_40l;
    S_006DDEE0_m3C *local_3Co;
    S_006DDEE0_m38 *local_38k;
    S_006DDEE0_m34 *local_34l;
    S_006DDEE0_m30 *local_30l;
    S_006DDEE0_m2C *local_2Co;
    S_006DDEE0_m28 *local_28l;
    S_006DDEE0_m24 *local_24m;
    float local_20m;
    float local_1Cp;
    float local_18m;
    float local_14m;
    int local_10m;
    int local_Cl;
    int local_8i;
    int local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (arg0->f04 > 16 && func_0066DC3B(2, D_00DB25C0)) {
            local_14m = 0.0f;
            local_18m = 0.75f;
            local_1Cp = 0.0625f;
            local_20m = 0.03125f;
            local_24m = (S_006DDEE0_m24 *)D_00DB25C0->f70;
            local_C4h = arg0->f00;
            local_24m->f00 = (float)local_C4h + 8.0f;
            local_C8g = arg0->f02;
            local_24m->f04 = (float)local_C8g;
            local_24m->f08 = *(int *)&arg1;
            local_24m->f0C = 0x3f800000;
            local_24m->f10 = -0x7f000001;
            local_24m->f14 = -0x1000000;
            local_24m->f18 = *(int *)&local_14m;
            local_24m->f1C = *(int *)&local_18m;
            local_28l = (S_006DDEE0_m28 *)((int)D_00DB25C0->f70 + 32);
            local_CCk = arg0->f00;
            local_28l->f00 = (float)local_CCk + 8.0f;
            local_D0h = arg0->f02;
            local_28l->f04 = (float)local_D0h + 8.0f;
            local_28l->f08 = *(int *)&arg1;
            local_28l->f0C = 0x3f800000;
            local_28l->f10 = -0x7f000001;
            local_28l->f14 = -0x1000000;
            local_28l->f18 = *(int *)&local_14m;
            local_28l->f1C = local_18m + local_20m;
            local_2Co = (S_006DDEE0_m2C *)((int)D_00DB25C0->f70 + 64);
            local_D4g = arg0->f00;
            local_2Co->f00 = (float)local_D4g + 8.0f + (float)(local_D8g = arg0->f04) - 16.0f;
            local_DCm = arg0->f02;
            local_2Co->f04 = (float)local_DCm;
            local_2Co->f08 = *(int *)&arg1;
            local_2Co->f0C = 0x3f800000;
            local_2Co->f10 = -0x7f000001;
            local_2Co->f14 = -0x1000000;
            local_2Co->f18 = local_14m + local_1Cp;
            local_2Co->f1C = *(int *)&local_18m;
            local_30l = (S_006DDEE0_m30 *)((int)D_00DB25C0->f70 + 96);
            local_E0j = arg0->f00;
            local_30l->f00 = (float)local_E0j + 8.0f + (float)(local_E4j = arg0->f04) - 16.0f;
            local_E8j = arg0->f02;
            local_30l->f04 = (float)local_E8j + 8.0f;
            local_30l->f08 = *(int *)&arg1;
            local_30l->f0C = 0x3f800000;
            local_30l->f10 = -0x7f000001;
            local_30l->f14 = -0x1000000;
            local_30l->f18 = local_14m + local_1Cp;
            local_30l->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.125f;
            local_18m = 0.84375f;
            local_1Cp = 0.0625f;
            local_20m = 0.03125f;
            local_34l = (S_006DDEE0_m34 *)D_00DB25C0->f70;
            local_ECm = arg0->f00;
            local_34l->f00 = (float)local_ECm + 8.0f;
            local_F0j = arg0->f02;
            local_34l->f04 = (float)local_F0j + (float)(local_F4j = arg0->f06) - 8.0f;
            local_34l->f08 = *(int *)&arg1;
            local_34l->f0C = 0x3f800000;
            local_34l->f10 = -0x7f000001;
            local_34l->f14 = -0x1000000;
            local_34l->f18 = *(int *)&local_14m;
            local_34l->f1C = *(int *)&local_18m;
            local_38k = (S_006DDEE0_m38 *)((int)D_00DB25C0->f70 + 32);
            local_F8j = arg0->f00;
            local_38k->f00 = (float)local_F8j + 8.0f;
            local_FCm = arg0->f02;
            local_38k->f04 = (float)local_FCm + (float)(local_100f = arg0->f06) - 8.0f + 8.0f;
            local_38k->f08 = *(int *)&arg1;
            local_38k->f0C = 0x3f800000;
            local_38k->f10 = -0x7f000001;
            local_38k->f14 = -0x1000000;
            local_38k->f18 = *(int *)&local_14m;
            local_38k->f1C = local_18m + local_20m;
            local_3Co = (S_006DDEE0_m3C *)((int)D_00DB25C0->f70 + 64);
            local_104f = arg0->f00;
            local_3Co->f00 = (float)local_104f + 8.0f + (float)(local_108f = arg0->f04) - 16.0f;
            local_10Ci = arg0->f02;
            local_3Co->f04 = (float)local_10Ci + (float)(local_110f = arg0->f06) - 8.0f;
            local_3Co->f08 = *(int *)&arg1;
            local_3Co->f0C = 0x3f800000;
            local_3Co->f10 = -0x7f000001;
            local_3Co->f14 = -0x1000000;
            local_3Co->f18 = local_14m + local_1Cp;
            local_3Co->f1C = *(int *)&local_18m;
            local_40l = (S_006DDEE0_m40 *)((int)D_00DB25C0->f70 + 96);
            local_114f = arg0->f00;
            local_40l->f00 = (float)local_114f + 8.0f + (float)(local_118e = arg0->f04) - 16.0f;
            local_11Ci = arg0->f02;
            local_40l->f04 = (float)local_11Ci + (float)(local_120f = arg0->f06) - 8.0f + 8.0f;
            local_40l->f08 = *(int *)&arg1;
            local_40l->f0C = 0x3f800000;
            local_40l->f10 = -0x7f000001;
            local_40l->f14 = -0x1000000;
            local_40l->f18 = local_14m + local_1Cp;
            local_40l->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f06 > 16 && func_0066DC3B(2, D_00DB25C0)) {
            local_14m = 0.21875f;
            local_18m = 0.875f;
            local_1Cp = 0.03125f;
            local_20m = 0.0625f;
            local_44k = (S_006DDEE0_m44 *)D_00DB25C0->f70;
            local_124h = arg0->f00;
            local_44k->f00 = (float)local_124h + (float)(local_128h = arg0->f04) - 8.0f;
            local_12Cl = arg0->f02;
            local_44k->f04 = (float)local_12Cl + 8.0f;
            local_44k->f08 = *(int *)&arg1;
            local_44k->f0C = 0x3f800000;
            local_44k->f10 = -0x7f000001;
            local_44k->f14 = -0x1000000;
            local_44k->f18 = *(int *)&local_14m;
            local_44k->f1C = *(int *)&local_18m;
            local_48 = (S_006DDEE0_m48 *)((int)D_00DB25C0->f70 + 32);
            local_130h = arg0->f00;
            local_48->f00 = (float)local_130h + (float)(local_134h = arg0->f04) - 8.0f;
            local_138h = arg0->f02;
            local_48->f04 = (float)local_138h + 8.0f + (float)(local_13Ck = arg0->f06) - 16.0f;
            local_48->f08 = *(int *)&arg1;
            local_48->f0C = 0x3f800000;
            local_48->f10 = -0x7f000001;
            local_48->f14 = -0x1000000;
            local_48->f18 = *(int *)&local_14m;
            local_48->f1C = local_18m + local_20m;
            local_4Ca = (S_006DDEE0_m4C *)((int)D_00DB25C0->f70 + 64);
            local_140h = arg0->f00;
            local_4Ca->f00 = (float)local_140h + (float)(local_144h = arg0->f04) - 8.0f + 8.0f;
            local_148g = arg0->f02;
            local_4Ca->f04 = (float)local_148g + 8.0f;
            local_4Ca->f08 = *(int *)&arg1;
            local_4Ca->f0C = 0x3f800000;
            local_4Ca->f10 = -0x7f000001;
            local_4Ca->f14 = -0x1000000;
            local_4Ca->f18 = local_14m + local_1Cp;
            local_4Ca->f1C = *(int *)&local_18m;
            local_50n = (S_006DDEE0_m50 *)((int)D_00DB25C0->f70 + 96);
            local_14Cj = arg0->f00;
            local_50n->f00 = (float)local_14Cj + (float)(local_150 = arg0->f04) - 8.0f + 8.0f;
            local_154g = arg0->f02;
            local_50n->f04 = (float)local_154g + 8.0f + (float)(local_158f = arg0->f06) - 16.0f;
            local_50n->f08 = *(int *)&arg1;
            local_50n->f0C = 0x3f800000;
            local_50n->f10 = -0x7f000001;
            local_50n->f14 = -0x1000000;
            local_50n->f18 = local_14m + local_1Cp;
            local_50n->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.0f;
            local_18m = 0.875f;
            local_1Cp = 0.03125f;
            local_20m = 0.0625f;
            local_54n = (S_006DDEE0_m54 *)D_00DB25C0->f70;
            local_15Cj = arg0->f00;
            local_54n->f00 = (float)local_15Cj;
            local_160g = arg0->f02;
            local_54n->f04 = (float)local_160g + 8.0f;
            local_54n->f08 = *(int *)&arg1;
            local_54n->f0C = 0x3f800000;
            local_54n->f10 = -0x7f000001;
            local_54n->f14 = -0x1000000;
            local_54n->f18 = *(int *)&local_14m;
            local_54n->f1C = *(int *)&local_18m;
            local_58n = (S_006DDEE0_m58 *)((int)D_00DB25C0->f70 + 32);
            local_164f = arg0->f00;
            local_58n->f00 = (float)local_164f;
            local_168f = arg0->f02;
            local_58n->f04 = (float)local_168f + 8.0f + (float)(local_16Cm = arg0->f06) - 16.0f;
            local_58n->f08 = *(int *)&arg1;
            local_58n->f0C = 0x3f800000;
            local_58n->f10 = -0x7f000001;
            local_58n->f14 = -0x1000000;
            local_58n->f18 = *(int *)&local_14m;
            local_58n->f1C = local_18m + local_20m;
            local_5C = (S_006DDEE0_m5C *)((int)D_00DB25C0->f70 + 64);
            local_170i = arg0->f00;
            local_5C->f00 = (float)local_170i + 8.0f;
            local_174i = arg0->f02;
            local_5C->f04 = (float)local_174i + 8.0f;
            local_5C->f08 = *(int *)&arg1;
            local_5C->f0C = 0x3f800000;
            local_5C->f10 = -0x7f000001;
            local_5C->f14 = -0x1000000;
            local_5C->f18 = local_14m + local_1Cp;
            local_5C->f1C = *(int *)&local_18m;
            local_60n = (S_006DDEE0_m60 *)((int)D_00DB25C0->f70 + 96);
            local_178i = arg0->f00;
            local_60n->f00 = (float)local_178i + 8.0f;
            local_17Cl = arg0->f02;
            local_60n->f04 = (float)local_17Cl + 8.0f + (float)(local_180i = arg0->f06) - 16.0f;
            local_60n->f08 = *(int *)&arg1;
            local_60n->f0C = 0x3f800000;
            local_60n->f10 = -0x7f000001;
            local_60n->f14 = -0x1000000;
            local_60n->f18 = local_14m + local_1Cp;
            local_60n->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (func_0066DC3B(4, D_00DB25C0)) {
            local_20m = 0.03125f;
            local_1Cp = local_20m;
            local_14m = 0.0f;
            local_18m = 0.8125f;
            local_64n = (S_006DDEE0_m64 *)D_00DB25C0->f70;
            local_184i = arg0->f00;
            local_64n->f00 = (float)local_184i;
            local_188i = arg0->f02;
            local_64n->f04 = (float)local_188i;
            local_64n->f08 = *(int *)&arg1;
            local_64n->f0C = 0x3f800000;
            local_64n->f10 = -0x7f000001;
            local_64n->f14 = -0x1000000;
            local_64n->f18 = *(int *)&local_14m;
            local_64n->f1C = *(int *)&local_18m;
            local_68n = (S_006DDEE0_m68 *)((int)D_00DB25C0->f70 + 32);
            local_18Cl = arg0->f00;
            local_68n->f00 = (float)local_18Cl;
            local_190h = arg0->f02;
            local_68n->f04 = (float)local_190h + 8.0f;
            local_68n->f08 = *(int *)&arg1;
            local_68n->f0C = 0x3f800000;
            local_68n->f10 = -0x7f000001;
            local_68n->f14 = -0x1000000;
            local_68n->f18 = *(int *)&local_14m;
            local_68n->f1C = local_18m + local_20m;
            local_6Ca = (S_006DDEE0_m6C *)((int)D_00DB25C0->f70 + 64);
            local_194h = arg0->f00;
            local_6Ca->f00 = (float)local_194h + 8.0f;
            local_198g = arg0->f02;
            local_6Ca->f04 = (float)local_198g;
            local_6Ca->f08 = *(int *)&arg1;
            local_6Ca->f0C = 0x3f800000;
            local_6Ca->f10 = -0x7f000001;
            local_6Ca->f14 = -0x1000000;
            local_6Ca->f18 = local_14m + local_1Cp;
            local_6Ca->f1C = *(int *)&local_18m;
            local_70m = (S_006DDEE0_m70 *)((int)D_00DB25C0->f70 + 96);
            local_19Ck = arg0->f00;
            local_70m->f00 = (float)local_19Ck + 8.0f;
            local_1A0b = arg0->f02;
            local_70m->f04 = (float)local_1A0b + 8.0f;
            local_70m->f08 = *(int *)&arg1;
            local_70m->f0C = 0x3f800000;
            local_70m->f10 = -0x7f000001;
            local_70m->f14 = -0x1000000;
            local_70m->f18 = local_14m + local_1Cp;
            local_70m->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.09375f;
            local_74m = (S_006DDEE0_m74 *)D_00DB25C0->f70;
            local_1A4b = arg0->f00;
            local_74m->f00 = (float)local_1A4b + (float)(local_1A8a = arg0->f04) - 8.0f;
            local_1ACe = arg0->f02;
            local_74m->f04 = (float)local_1ACe;
            local_74m->f08 = *(int *)&arg1;
            local_74m->f0C = 0x3f800000;
            local_74m->f10 = -0x7f000001;
            local_74m->f14 = -0x1000000;
            local_74m->f18 = *(int *)&local_14m;
            local_74m->f1C = *(int *)&local_18m;
            local_78l = (S_006DDEE0_m78 *)((int)D_00DB25C0->f70 + 32);
            local_1B0b = arg0->f00;
            local_78l->f00 = (float)local_1B0b + (float)(local_1B4d = arg0->f04) - 8.0f;
            local_1B8d = arg0->f02;
            local_78l->f04 = (float)local_1B8d + 8.0f;
            local_78l->f08 = *(int *)&arg1;
            local_78l->f0C = 0x3f800000;
            local_78l->f10 = -0x7f000001;
            local_78l->f14 = -0x1000000;
            local_78l->f18 = *(int *)&local_14m;
            local_78l->f1C = local_18m + local_20m;
            local_7Cp = (S_006DDEE0_m7C *)((int)D_00DB25C0->f70 + 64);
            local_1BCg = arg0->f00;
            local_7Cp->f00 = (float)local_1BCg + (float)(local_1C0d = arg0->f04) - 8.0f + 8.0f;
            local_1C4d = arg0->f02;
            local_7Cp->f04 = (float)local_1C4d;
            local_7Cp->f08 = *(int *)&arg1;
            local_7Cp->f0C = 0x3f800000;
            local_7Cp->f10 = -0x7f000001;
            local_7Cp->f14 = -0x1000000;
            local_7Cp->f18 = local_14m + local_1Cp;
            local_7Cp->f1C = *(int *)&local_18m;
            local_80m = (S_006DDEE0_m80 *)((int)D_00DB25C0->f70 + 96);
            local_1C8d = arg0->f00;
            local_80m->f00 = (float)local_1C8d + (float)(local_1CCg = arg0->f04) - 8.0f + 8.0f;
            local_1D0d = arg0->f02;
            local_80m->f04 = (float)local_1D0d + 8.0f;
            local_80m->f08 = *(int *)&arg1;
            local_80m->f0C = 0x3f800000;
            local_80m->f10 = -0x7f000001;
            local_80m->f14 = -0x1000000;
            local_80m->f18 = local_14m + local_1Cp;
            local_80m->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.125f;
            local_18m = 0.78125f;
            local_84l = (S_006DDEE0_m84 *)D_00DB25C0->f70;
            local_1D4d = arg0->f00;
            local_84l->f00 = (float)local_1D4d;
            local_1D8c = arg0->f02;
            local_84l->f04 = (float)local_1D8c + (float)(local_1DCf = arg0->f06) - 8.0f;
            local_84l->f08 = *(int *)&arg1;
            local_84l->f0C = 0x3f800000;
            local_84l->f10 = -0x7f000001;
            local_84l->f14 = -0x1000000;
            local_84l->f18 = *(int *)&local_14m;
            local_84l->f1C = *(int *)&local_18m;
            local_88l = (S_006DDEE0_m88 *)((int)D_00DB25C0->f70 + 32);
            local_1E0c = arg0->f00;
            local_88l->f00 = (float)local_1E0c;
            local_1E4c = arg0->f02;
            local_88l->f04 = (float)local_1E4c + (float)(local_1E8b = arg0->f06) - 8.0f + 8.0f;
            local_88l->f08 = *(int *)&arg1;
            local_88l->f0C = 0x3f800000;
            local_88l->f10 = -0x7f000001;
            local_88l->f14 = -0x1000000;
            local_88l->f18 = *(int *)&local_14m;
            local_88l->f1C = local_18m + local_20m;
            local_8Co = (S_006DDEE0_m8C *)((int)D_00DB25C0->f70 + 64);
            local_1EC = arg0->f00;
            local_8Co->f00 = (float)local_1EC + 8.0f;
            local_1F0c = arg0->f02;
            local_8Co->f04 = (float)local_1F0c + (float)(local_1F4b = arg0->f06) - 8.0f;
            local_8Co->f08 = *(int *)&arg1;
            local_8Co->f0C = 0x3f800000;
            local_8Co->f10 = -0x7f000001;
            local_8Co->f14 = -0x1000000;
            local_8Co->f18 = local_14m + local_1Cp;
            local_8Co->f1C = *(int *)&local_18m;
            local_90l = (S_006DDEE0_m90 *)((int)D_00DB25C0->f70 + 96);
            local_1F8b = arg0->f00;
            local_90l->f00 = (float)local_1F8b + 8.0f;
            local_1FCh = arg0->f02;
            local_90l->f04 = (float)local_1FCh + (float)(local_200n = arg0->f06) - 8.0f + 8.0f;
            local_90l->f08 = *(int *)&arg1;
            local_90l->f0C = 0x3f800000;
            local_90l->f10 = -0x7f000001;
            local_90l->f14 = -0x1000000;
            local_90l->f18 = local_14m + local_1Cp;
            local_90l->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.21875f;
            local_94o = (S_006DDEE0_m94 *)D_00DB25C0->f70;
            local_204n = arg0->f00;
            local_94o->f00 = (float)local_204n + (float)(local_208n = arg0->f04) - 8.0f;
            local_20Ca = arg0->f02;
            local_94o->f04 = (float)local_20Ca + (float)(local_210n = arg0->f06) - 8.0f;
            local_94o->f08 = *(int *)&arg1;
            local_94o->f0C = 0x3f800000;
            local_94o->f10 = -0x7f000001;
            local_94o->f14 = -0x1000000;
            local_94o->f18 = *(int *)&local_14m;
            local_94o->f1C = *(int *)&local_18m;
            local_98o = (S_006DDEE0_m98 *)((int)D_00DB25C0->f70 + 32);
            local_214n = arg0->f00;
            local_98o->f00 = (float)local_214n + (float)(local_218m = arg0->f04) - 8.0f;
            local_21Ca = arg0->f02;
            local_98o->f04 = (float)local_21Ca + (float)(local_220m = arg0->f06) - 8.0f + 8.0f;
            local_98o->f08 = *(int *)&arg1;
            local_98o->f0C = 0x3f800000;
            local_98o->f10 = -0x7f000001;
            local_98o->f14 = -0x1000000;
            local_98o->f18 = *(int *)&local_14m;
            local_98o->f1C = local_18m + local_20m;
            local_9Cb = (S_006DDEE0_m9C *)((int)D_00DB25C0->f70 + 64);
            local_224l = arg0->f00;
            local_9Cb->f00 = (float)local_224l + (float)(local_228l = arg0->f04) - 8.0f + 8.0f;
            local_22Cp = arg0->f02;
            local_9Cb->f04 = (float)local_22Cp + (float)(local_230l = arg0->f06) - 8.0f;
            local_9Cb->f08 = *(int *)&arg1;
            local_9Cb->f0C = 0x3f800000;
            local_9Cb->f10 = -0x7f000001;
            local_9Cb->f14 = -0x1000000;
            local_9Cb->f18 = local_14m + local_1Cp;
            local_9Cb->f1C = *(int *)&local_18m;
            local_A0 = (S_006DDEE0_mA0 *)((int)D_00DB25C0->f70 + 96);
            local_234l = arg0->f00;
            local_A0->f00 = (float)local_234l + (float)(local_238l = arg0->f04) - 8.0f + 8.0f;
            local_23Co = arg0->f02;
            local_A0->f04 = (float)local_23Co + (float)(local_240l = arg0->f06) - 8.0f + 8.0f;
            local_A0->f08 = *(int *)&arg1;
            local_A0->f0C = 0x3f800000;
            local_A0->f10 = -0x7f000001;
            local_A0->f14 = -0x1000000;
            local_A0->f18 = local_14m + local_1Cp;
            local_A0->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f04 > 12 && arg0->f06 > 12) {
            local_Cl = arg0->f00 + 6;
            local_10m = arg0->f02 + 6;
            local_4i = arg0->f04 - 12;
            local_8i = arg0->f06 - 12;
            if (D_00DB52C0) {
                if (func_0066DC3B(1, D_00DB25DC)) {
                    local_A4i = (S_006DDEE0_mA4 *)D_00DB25DC->f70;
                    local_A4i->f00 = (float)local_Cl;
                    local_A4i->f04 = (float)local_10m;
                    local_A4i->f08 = arg1 + 0.01f;
                    local_A4i->f0C = 0x3f800000;
                    local_A4i->f10 = D_00910688[0];
                    local_A4i->f14 = -0x1000000;
                    local_A8i = (S_006DDEE0_mA8 *)((int)D_00DB25DC->f70 + 32);
                    local_A8i->f00 = (float)local_Cl;
                    local_A8i->f04 = (float)local_10m + (float)local_8i;
                    local_A8i->f08 = arg1 + 0.01f;
                    local_A8i->f0C = 0x3f800000;
                    local_A8i->f10 = D_0091068C;
                    local_A8i->f14 = -0x1000000;
                    local_ACl = (S_006DDEE0_mAC *)((int)D_00DB25DC->f70 + 64);
                    local_ACl->f00 = (float)local_Cl + (float)local_4i;
                    local_ACl->f04 = (float)local_10m;
                    local_ACl->f08 = arg1 + 0.01f;
                    local_ACl->f0C = 0x3f800000;
                    local_ACl->f10 = D_00910690;
                    local_ACl->f14 = -0x1000000;
                    local_B0i = (S_006DDEE0_mB0 *)((int)D_00DB25DC->f70 + 96);
                    local_B0i->f00 = (float)local_Cl + (float)local_4i;
                    local_B0i->f04 = (float)local_10m + (float)local_8i;
                    local_B0i->f08 = arg1 + 0.01f;
                    local_B0i->f0C = 0x3f800000;
                    local_B0i->f10 = D_00910694;
                    local_B0i->f14 = -0x1000000;
                }
            } else {
                if (func_0066DC3B(1, D_00DB25D8)) {
                    local_B4i = (S_006DDEE0_mB4 *)D_00DB25D8->f70;
                    local_B4i->f00 = (float)local_Cl;
                    local_B4i->f04 = (float)local_10m;
                    local_B4i->f08 = arg1 + 0.01f;
                    local_B4i->f0C = 0x3f800000;
                    local_B4i->f10 = D_00910688[0];
                    local_B4i->f14 = -0x1000000;
                    local_B8h = (S_006DDEE0_mB8 *)((int)D_00DB25D8->f70 + 32);
                    local_B8h->f00 = (float)local_Cl;
                    local_B8h->f04 = (float)local_10m + (float)local_8i;
                    local_B8h->f08 = arg1 + 0.01f;
                    local_B8h->f0C = 0x3f800000;
                    local_B8h->f10 = D_0091068C;
                    local_B8h->f14 = -0x1000000;
                    local_BCk = (S_006DDEE0_mBC *)((int)D_00DB25D8->f70 + 64);
                    local_BCk->f00 = (float)local_Cl + (float)local_4i;
                    local_BCk->f04 = (float)local_10m;
                    local_BCk->f08 = arg1 + 0.01f;
                    local_BCk->f0C = 0x3f800000;
                    local_BCk->f10 = D_00910690;
                    local_BCk->f14 = -0x1000000;
                    local_C0h = (S_006DDEE0_mC0 *)((int)D_00DB25D8->f70 + 96);
                    local_C0h->f00 = (float)local_Cl + (float)local_4i;
                    local_C0h->f04 = (float)local_10m + (float)local_8i;
                    local_C0h->f08 = arg1 + 0.01f;
                    local_C0h->f0C = 0x3f800000;
                    local_C0h->f10 = D_00910694;
                    local_C0h->f14 = -0x1000000;
                }
            }
        }
    }
}

/* @draft 0x006DF9A0 ff7 func_006DF9A0 */
void func_006DF9A0(S_006DF9A0_8 *arg0, float arg1)
{
    int local_260l;
    int local_25Co;
    int local_258k;
    int local_254l;
    int local_250l;
    int local_24Co;
    int local_248l;
    int local_244l;
    int local_240l;
    int local_23Cp;
    int local_238m;
    int local_234m;
    int local_230m;
    int local_22C;
    int local_228m;
    int local_224m;
    int local_220n;
    int local_21Ca;
    int local_218j;
    int local_214;
    int local_210k;
    int local_20Cn;
    int local_208;
    int local_204k;
    int local_200k;
    int local_1FCe;
    int local_1F8b;
    int local_1F4c;
    int local_1F0;
    int local_1ECg;
    int local_1E8c;
    int local_1E4;
    int local_1E0d;
    int local_1DCg;
    int local_1D8;
    int local_1D4d;
    int local_1D0d;
    int local_1CCd;
    int local_1C8a;
    int local_1C4a;
    int local_1C0a;
    int local_1BCd;
    int local_1B8a;
    int local_1B4a;
    int local_1B0b;
    int local_1ACe;
    int local_1A8b;
    int local_1A4c;
    int local_1A0c;
    int local_19C;
    int local_198h;
    int local_194i;
    int local_190i;
    int local_18Cl;
    int local_188i;
    int local_184;
    int local_180f;
    int local_17Ci;
    int local_178;
    int local_174f;
    int local_170f;
    int local_16Cj;
    int local_168f;
    int local_164f;
    int local_160g;
    int local_15Ck;
    int local_158g;
    int local_154h;
    int local_150h;
    int local_14Ck;
    int local_148h;
    int local_144h;
    int local_140h;
    int local_13Ck;
    int local_138e;
    int local_134e;
    int local_130e;
    int local_12Ci;
    int local_128e;
    int local_124e;
    int local_120f;
    int local_11Ci;
    int local_118e;
    int local_114g;
    int local_110g;
    int local_10C;
    int local_108g;
    int local_104g;
    int local_100g;
    int local_FCm;
    int local_F8j;
    int local_F4j;
    int local_F0j;
    int local_ECj;
    int local_E8g;
    int local_E4g;
    S_006DF9A0_mE0 *local_E0g;
    S_006DF9A0_mDC *local_DC;
    S_006DF9A0_mD8 *local_D8g;
    S_006DF9A0_mD4 *local_D4g;
    float local_D0h;
    S_006DF9A0_mCC *local_CCk;
    S_006DF9A0_mC8 *local_C8;
    S_006DF9A0_mC4 *local_C4i;
    S_006DF9A0_mC0 *local_C0i;
    float local_BCl;
    S_006DF9A0_mB8 *local_B8i;
    S_006DF9A0_mB4 *local_B4i;
    S_006DF9A0_mB0 *local_B0i;
    S_006DF9A0_mAC *local_ACl;
    S_006DF9A0_mA8 *local_A8i;
    S_006DF9A0_mA4 *local_A4f;
    S_006DF9A0_mA0 *local_A0f;
    S_006DF9A0_m9C *local_9Co;
    S_006DF9A0_m98 *local_98l;
    S_006DF9A0_m94 *local_94l;
    S_006DF9A0_m90 *local_90l;
    S_006DF9A0_m8C *local_8Co;
    S_006DF9A0_m88 *local_88l;
    S_006DF9A0_m84 *local_84l;
    S_006DF9A0_m80 *local_80m;
    S_006DF9A0_m7C *local_7Ca;
    S_006DF9A0_m78 *local_78m;
    S_006DF9A0_m74 *local_74n;
    S_006DF9A0_m70 *local_70n;
    S_006DF9A0_m6C *local_6Ca;
    S_006DF9A0_m68 *local_68n;
    S_006DF9A0_m64 *local_64n;
    S_006DF9A0_m60 *local_60n;
    S_006DF9A0_m5C *local_5C;
    S_006DF9A0_m58 *local_58k;
    S_006DF9A0_m54 *local_54;
    S_006DF9A0_m50 *local_50k;
    S_006DF9A0_m4C *local_4Cn;
    S_006DF9A0_m48 *local_48;
    S_006DF9A0_m44 *local_44k;
    S_006DF9A0_m40 *local_40l;
    S_006DF9A0_m3C *local_3Co;
    float local_38k;
    float local_34m;
    float local_30m;
    float local_2Cp;
    int local_28m;
    int local_24m;
    int local_20m;
    int local_1Cp;
    int local_18m;
    int local_14m;
    int local_10m[4];

    if (!func_006C3DB2()) {
    } else {
        for (local_20m = 0; local_20m < 4; local_20m++) {
            local_28m = local_20m * 3;
            func_006DCDF0((S_006DCDF0_8 *)((int)local_10m + local_20m * 4), D_00910698[local_28m], D_00910699[local_28m], D_0091069A[local_28m]);
        }
        if (arg0->f04 > 16 && func_0066DC3B(2, D_00DB25C0)) {
            local_2Cp = 0.0f;
            local_30m = 0.75f;
            local_34m = 0.0625f;
            local_38k = 0.03125f;
            local_3Co = (S_006DF9A0_m3C *)D_00DB25C0->f70;
            local_E4g = arg0->f00;
            local_3Co->f00 = (float)local_E4g + 8.0f;
            local_E8g = arg0->f02;
            local_3Co->f04 = (float)local_E8g;
            local_3Co->f08 = *(int *)&arg1;
            local_3Co->f0C = 0x3f800000;
            local_3Co->f10 = -0x7f000001;
            local_3Co->f14 = -0x1000000;
            local_3Co->f18 = *(int *)&local_2Cp;
            local_3Co->f1C = *(int *)&local_30m;
            local_40l = (S_006DF9A0_m40 *)((int)D_00DB25C0->f70 + 32);
            local_ECj = arg0->f00;
            local_40l->f00 = (float)local_ECj + 8.0f;
            local_F0j = arg0->f02;
            local_40l->f04 = (float)local_F0j + 8.0f;
            local_40l->f08 = *(int *)&arg1;
            local_40l->f0C = 0x3f800000;
            local_40l->f10 = -0x7f000001;
            local_40l->f14 = -0x1000000;
            local_40l->f18 = *(int *)&local_2Cp;
            local_40l->f1C = local_30m + local_38k;
            local_44k = (S_006DF9A0_m44 *)((int)D_00DB25C0->f70 + 64);
            local_F4j = arg0->f00;
            local_44k->f00 = (float)local_F4j + 8.0f + (float)(local_F8j = arg0->f04) - 16.0f;
            local_FCm = arg0->f02;
            local_44k->f04 = (float)local_FCm;
            local_44k->f08 = *(int *)&arg1;
            local_44k->f0C = 0x3f800000;
            local_44k->f10 = -0x7f000001;
            local_44k->f14 = -0x1000000;
            local_44k->f18 = local_2Cp + local_34m;
            local_44k->f1C = *(int *)&local_30m;
            local_48 = (S_006DF9A0_m48 *)((int)D_00DB25C0->f70 + 96);
            local_100g = arg0->f00;
            local_48->f00 = (float)local_100g + 8.0f + (float)(local_104g = arg0->f04) - 16.0f;
            local_108g = arg0->f02;
            local_48->f04 = (float)local_108g + 8.0f;
            local_48->f08 = *(int *)&arg1;
            local_48->f0C = 0x3f800000;
            local_48->f10 = -0x7f000001;
            local_48->f14 = -0x1000000;
            local_48->f18 = local_2Cp + local_34m;
            local_48->f1C = local_30m + local_38k;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_2Cp = 0.125f;
            local_30m = 0.84375f;
            local_34m = 0.0625f;
            local_38k = 0.03125f;
            local_4Cn = (S_006DF9A0_m4C *)D_00DB25C0->f70;
            local_10C = arg0->f00;
            local_4Cn->f00 = (float)local_10C + 8.0f;
            local_110g = arg0->f02;
            local_4Cn->f04 = (float)local_110g + (float)(local_114g = arg0->f06) - 8.0f;
            local_4Cn->f08 = *(int *)&arg1;
            local_4Cn->f0C = 0x3f800000;
            local_4Cn->f10 = -0x7f000001;
            local_4Cn->f14 = -0x1000000;
            local_4Cn->f18 = *(int *)&local_2Cp;
            local_4Cn->f1C = *(int *)&local_30m;
            local_50k = (S_006DF9A0_m50 *)((int)D_00DB25C0->f70 + 32);
            local_118e = arg0->f00;
            local_50k->f00 = (float)local_118e + 8.0f;
            local_11Ci = arg0->f02;
            local_50k->f04 = (float)local_11Ci + (float)(local_120f = arg0->f06) - 8.0f + 8.0f;
            local_50k->f08 = *(int *)&arg1;
            local_50k->f0C = 0x3f800000;
            local_50k->f10 = -0x7f000001;
            local_50k->f14 = -0x1000000;
            local_50k->f18 = *(int *)&local_2Cp;
            local_50k->f1C = local_30m + local_38k;
            local_54 = (S_006DF9A0_m54 *)((int)D_00DB25C0->f70 + 64);
            local_124e = arg0->f00;
            local_54->f00 = (float)local_124e + 8.0f + (float)(local_128e = arg0->f04) - 16.0f;
            local_12Ci = arg0->f02;
            local_54->f04 = (float)local_12Ci + (float)(local_130e = arg0->f06) - 8.0f;
            local_54->f08 = *(int *)&arg1;
            local_54->f0C = 0x3f800000;
            local_54->f10 = -0x7f000001;
            local_54->f14 = -0x1000000;
            local_54->f18 = local_2Cp + local_34m;
            local_54->f1C = *(int *)&local_30m;
            local_58k = (S_006DF9A0_m58 *)((int)D_00DB25C0->f70 + 96);
            local_134e = arg0->f00;
            local_58k->f00 = (float)local_134e + 8.0f + (float)(local_138e = arg0->f04) - 16.0f;
            local_13Ck = arg0->f02;
            local_58k->f04 = (float)local_13Ck + (float)(local_140h = arg0->f06) - 8.0f + 8.0f;
            local_58k->f08 = *(int *)&arg1;
            local_58k->f0C = 0x3f800000;
            local_58k->f10 = -0x7f000001;
            local_58k->f14 = -0x1000000;
            local_58k->f18 = local_2Cp + local_34m;
            local_58k->f1C = local_30m + local_38k;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f06 > 16 && func_0066DC3B(2, D_00DB25C0)) {
            local_2Cp = 0.21875f;
            local_30m = 0.875f;
            local_34m = 0.03125f;
            local_38k = 0.0625f;
            local_5C = (S_006DF9A0_m5C *)D_00DB25C0->f70;
            local_144h = arg0->f00;
            local_5C->f00 = (float)local_144h + (float)(local_148h = arg0->f04) - 8.0f;
            local_14Ck = arg0->f02;
            local_5C->f04 = (float)local_14Ck + 8.0f;
            local_5C->f08 = *(int *)&arg1;
            local_5C->f0C = 0x3f800000;
            local_5C->f10 = -0x7f000001;
            local_5C->f14 = -0x1000000;
            local_5C->f18 = *(int *)&local_2Cp;
            local_5C->f1C = *(int *)&local_30m;
            local_60n = (S_006DF9A0_m60 *)((int)D_00DB25C0->f70 + 32);
            local_150h = arg0->f00;
            local_60n->f00 = (float)local_150h + (float)(local_154h = arg0->f04) - 8.0f;
            local_158g = arg0->f02;
            local_60n->f04 = (float)local_158g + 8.0f + (float)(local_15Ck = arg0->f06) - 16.0f;
            local_60n->f08 = *(int *)&arg1;
            local_60n->f0C = 0x3f800000;
            local_60n->f10 = -0x7f000001;
            local_60n->f14 = -0x1000000;
            local_60n->f18 = *(int *)&local_2Cp;
            local_60n->f1C = local_30m + local_38k;
            local_64n = (S_006DF9A0_m64 *)((int)D_00DB25C0->f70 + 64);
            local_160g = arg0->f00;
            local_64n->f00 = (float)local_160g + (float)(local_164f = arg0->f04) - 8.0f + 8.0f;
            local_168f = arg0->f02;
            local_64n->f04 = (float)local_168f + 8.0f;
            local_64n->f08 = *(int *)&arg1;
            local_64n->f0C = 0x3f800000;
            local_64n->f10 = -0x7f000001;
            local_64n->f14 = -0x1000000;
            local_64n->f18 = local_2Cp + local_34m;
            local_64n->f1C = *(int *)&local_30m;
            local_68n = (S_006DF9A0_m68 *)((int)D_00DB25C0->f70 + 96);
            local_16Cj = arg0->f00;
            local_68n->f00 = (float)local_16Cj + (float)(local_170f = arg0->f04) - 8.0f + 8.0f;
            local_174f = arg0->f02;
            local_68n->f04 = (float)local_174f + 8.0f + (float)(local_178 = arg0->f06) - 16.0f;
            local_68n->f08 = *(int *)&arg1;
            local_68n->f0C = 0x3f800000;
            local_68n->f10 = -0x7f000001;
            local_68n->f14 = -0x1000000;
            local_68n->f18 = local_2Cp + local_34m;
            local_68n->f1C = local_30m + local_38k;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_2Cp = 0.0f;
            local_30m = 0.875f;
            local_34m = 0.03125f;
            local_38k = 0.0625f;
            local_6Ca = (S_006DF9A0_m6C *)D_00DB25C0->f70;
            local_17Ci = arg0->f00;
            local_6Ca->f00 = (float)local_17Ci;
            local_180f = arg0->f02;
            local_6Ca->f04 = (float)local_180f + 8.0f;
            local_6Ca->f08 = *(int *)&arg1;
            local_6Ca->f0C = 0x3f800000;
            local_6Ca->f10 = -0x7f000001;
            local_6Ca->f14 = -0x1000000;
            local_6Ca->f18 = *(int *)&local_2Cp;
            local_6Ca->f1C = *(int *)&local_30m;
            local_70n = (S_006DF9A0_m70 *)((int)D_00DB25C0->f70 + 32);
            local_184 = arg0->f00;
            local_70n->f00 = (float)local_184;
            local_188i = arg0->f02;
            local_70n->f04 = (float)local_188i + 8.0f + (float)(local_18Cl = arg0->f06) - 16.0f;
            local_70n->f08 = *(int *)&arg1;
            local_70n->f0C = 0x3f800000;
            local_70n->f10 = -0x7f000001;
            local_70n->f14 = -0x1000000;
            local_70n->f18 = *(int *)&local_2Cp;
            local_70n->f1C = local_30m + local_38k;
            local_74n = (S_006DF9A0_m74 *)((int)D_00DB25C0->f70 + 64);
            local_190i = arg0->f00;
            local_74n->f00 = (float)local_190i + 8.0f;
            local_194i = arg0->f02;
            local_74n->f04 = (float)local_194i + 8.0f;
            local_74n->f08 = *(int *)&arg1;
            local_74n->f0C = 0x3f800000;
            local_74n->f10 = -0x7f000001;
            local_74n->f14 = -0x1000000;
            local_74n->f18 = local_2Cp + local_34m;
            local_74n->f1C = *(int *)&local_30m;
            local_78m = (S_006DF9A0_m78 *)((int)D_00DB25C0->f70 + 96);
            local_198h = arg0->f00;
            local_78m->f00 = (float)local_198h + 8.0f;
            local_19C = arg0->f02;
            local_78m->f04 = (float)local_19C + 8.0f + (float)(local_1A0c = arg0->f06) - 16.0f;
            local_78m->f08 = *(int *)&arg1;
            local_78m->f0C = 0x3f800000;
            local_78m->f10 = -0x7f000001;
            local_78m->f14 = -0x1000000;
            local_78m->f18 = local_2Cp + local_34m;
            local_78m->f1C = local_30m + local_38k;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (func_0066DC3B(4, D_00DB25C0)) {
            local_38k = 0.03125f;
            local_34m = local_38k;
            local_2Cp = 0.0f;
            local_30m = 0.8125f;
            local_7Ca = (S_006DF9A0_m7C *)D_00DB25C0->f70;
            local_1A4c = arg0->f00;
            local_7Ca->f00 = (float)local_1A4c;
            local_1A8b = arg0->f02;
            local_7Ca->f04 = (float)local_1A8b;
            local_7Ca->f08 = *(int *)&arg1;
            local_7Ca->f0C = 0x3f800000;
            local_7Ca->f10 = -0x7f000001;
            local_7Ca->f14 = -0x1000000;
            local_7Ca->f18 = *(int *)&local_2Cp;
            local_7Ca->f1C = *(int *)&local_30m;
            local_80m = (S_006DF9A0_m80 *)((int)D_00DB25C0->f70 + 32);
            local_1ACe = arg0->f00;
            local_80m->f00 = (float)local_1ACe;
            local_1B0b = arg0->f02;
            local_80m->f04 = (float)local_1B0b + 8.0f;
            local_80m->f08 = *(int *)&arg1;
            local_80m->f0C = 0x3f800000;
            local_80m->f10 = -0x7f000001;
            local_80m->f14 = -0x1000000;
            local_80m->f18 = *(int *)&local_2Cp;
            local_80m->f1C = local_30m + local_38k;
            local_84l = (S_006DF9A0_m84 *)((int)D_00DB25C0->f70 + 64);
            local_1B4a = arg0->f00;
            local_84l->f00 = (float)local_1B4a + 8.0f;
            local_1B8a = arg0->f02;
            local_84l->f04 = (float)local_1B8a;
            local_84l->f08 = *(int *)&arg1;
            local_84l->f0C = 0x3f800000;
            local_84l->f10 = -0x7f000001;
            local_84l->f14 = -0x1000000;
            local_84l->f18 = local_2Cp + local_34m;
            local_84l->f1C = *(int *)&local_30m;
            local_88l = (S_006DF9A0_m88 *)((int)D_00DB25C0->f70 + 96);
            local_1BCd = arg0->f00;
            local_88l->f00 = (float)local_1BCd + 8.0f;
            local_1C0a = arg0->f02;
            local_88l->f04 = (float)local_1C0a + 8.0f;
            local_88l->f08 = *(int *)&arg1;
            local_88l->f0C = 0x3f800000;
            local_88l->f10 = -0x7f000001;
            local_88l->f14 = -0x1000000;
            local_88l->f18 = local_2Cp + local_34m;
            local_88l->f1C = local_30m + local_38k;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_2Cp = 0.09375f;
            local_8Co = (S_006DF9A0_m8C *)D_00DB25C0->f70;
            local_1C4a = arg0->f00;
            local_8Co->f00 = (float)local_1C4a + (float)(local_1C8a = arg0->f04) - 8.0f;
            local_1CCd = arg0->f02;
            local_8Co->f04 = (float)local_1CCd;
            local_8Co->f08 = *(int *)&arg1;
            local_8Co->f0C = 0x3f800000;
            local_8Co->f10 = -0x7f000001;
            local_8Co->f14 = -0x1000000;
            local_8Co->f18 = *(int *)&local_2Cp;
            local_8Co->f1C = *(int *)&local_30m;
            local_90l = (S_006DF9A0_m90 *)((int)D_00DB25C0->f70 + 32);
            local_1D0d = arg0->f00;
            local_90l->f00 = (float)local_1D0d + (float)(local_1D4d = arg0->f04) - 8.0f;
            local_1D8 = arg0->f02;
            local_90l->f04 = (float)local_1D8 + 8.0f;
            local_90l->f08 = *(int *)&arg1;
            local_90l->f0C = 0x3f800000;
            local_90l->f10 = -0x7f000001;
            local_90l->f14 = -0x1000000;
            local_90l->f18 = *(int *)&local_2Cp;
            local_90l->f1C = local_30m + local_38k;
            local_94l = (S_006DF9A0_m94 *)((int)D_00DB25C0->f70 + 64);
            local_1DCg = arg0->f00;
            local_94l->f00 = (float)local_1DCg + (float)(local_1E0d = arg0->f04) - 8.0f + 8.0f;
            local_1E4 = arg0->f02;
            local_94l->f04 = (float)local_1E4;
            local_94l->f08 = *(int *)&arg1;
            local_94l->f0C = 0x3f800000;
            local_94l->f10 = -0x7f000001;
            local_94l->f14 = -0x1000000;
            local_94l->f18 = local_2Cp + local_34m;
            local_94l->f1C = *(int *)&local_30m;
            local_98l = (S_006DF9A0_m98 *)((int)D_00DB25C0->f70 + 96);
            local_1E8c = arg0->f00;
            local_98l->f00 = (float)local_1E8c + (float)(local_1ECg = arg0->f04) - 8.0f + 8.0f;
            local_1F0 = arg0->f02;
            local_98l->f04 = (float)local_1F0 + 8.0f;
            local_98l->f08 = *(int *)&arg1;
            local_98l->f0C = 0x3f800000;
            local_98l->f10 = -0x7f000001;
            local_98l->f14 = -0x1000000;
            local_98l->f18 = local_2Cp + local_34m;
            local_98l->f1C = local_30m + local_38k;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_2Cp = 0.125f;
            local_30m = 0.78125f;
            local_9Co = (S_006DF9A0_m9C *)D_00DB25C0->f70;
            local_1F4c = arg0->f00;
            local_9Co->f00 = (float)local_1F4c;
            local_1F8b = arg0->f02;
            local_9Co->f04 = (float)local_1F8b + (float)(local_1FCe = arg0->f06) - 8.0f;
            local_9Co->f08 = *(int *)&arg1;
            local_9Co->f0C = 0x3f800000;
            local_9Co->f10 = -0x7f000001;
            local_9Co->f14 = -0x1000000;
            local_9Co->f18 = *(int *)&local_2Cp;
            local_9Co->f1C = *(int *)&local_30m;
            local_A0f = (S_006DF9A0_mA0 *)((int)D_00DB25C0->f70 + 32);
            local_200k = arg0->f00;
            local_A0f->f00 = (float)local_200k;
            local_204k = arg0->f02;
            local_A0f->f04 = (float)local_204k + (float)(local_208 = arg0->f06) - 8.0f + 8.0f;
            local_A0f->f08 = *(int *)&arg1;
            local_A0f->f0C = 0x3f800000;
            local_A0f->f10 = -0x7f000001;
            local_A0f->f14 = -0x1000000;
            local_A0f->f18 = *(int *)&local_2Cp;
            local_A0f->f1C = local_30m + local_38k;
            local_A4f = (S_006DF9A0_mA4 *)((int)D_00DB25C0->f70 + 64);
            local_20Cn = arg0->f00;
            local_A4f->f00 = (float)local_20Cn + 8.0f;
            local_210k = arg0->f02;
            local_A4f->f04 = (float)local_210k + (float)(local_214 = arg0->f06) - 8.0f;
            local_A4f->f08 = *(int *)&arg1;
            local_A4f->f0C = 0x3f800000;
            local_A4f->f10 = -0x7f000001;
            local_A4f->f14 = -0x1000000;
            local_A4f->f18 = local_2Cp + local_34m;
            local_A4f->f1C = *(int *)&local_30m;
            local_A8i = (S_006DF9A0_mA8 *)((int)D_00DB25C0->f70 + 96);
            local_218j = arg0->f00;
            local_A8i->f00 = (float)local_218j + 8.0f;
            local_21Ca = arg0->f02;
            local_A8i->f04 = (float)local_21Ca + (float)(local_220n = arg0->f06) - 8.0f + 8.0f;
            local_A8i->f08 = *(int *)&arg1;
            local_A8i->f0C = 0x3f800000;
            local_A8i->f10 = -0x7f000001;
            local_A8i->f14 = -0x1000000;
            local_A8i->f18 = local_2Cp + local_34m;
            local_A8i->f1C = local_30m + local_38k;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_2Cp = 0.21875f;
            local_ACl = (S_006DF9A0_mAC *)D_00DB25C0->f70;
            local_224m = arg0->f00;
            local_ACl->f00 = (float)local_224m + (float)(local_228m = arg0->f04) - 8.0f;
            local_22C = arg0->f02;
            local_ACl->f04 = (float)local_22C + (float)(local_230m = arg0->f06) - 8.0f;
            local_ACl->f08 = *(int *)&arg1;
            local_ACl->f0C = 0x3f800000;
            local_ACl->f10 = -0x7f000001;
            local_ACl->f14 = -0x1000000;
            local_ACl->f18 = *(int *)&local_2Cp;
            local_ACl->f1C = *(int *)&local_30m;
            local_B0i = (S_006DF9A0_mB0 *)((int)D_00DB25C0->f70 + 32);
            local_234m = arg0->f00;
            local_B0i->f00 = (float)local_234m + (float)(local_238m = arg0->f04) - 8.0f;
            local_23Cp = arg0->f02;
            local_B0i->f04 = (float)local_23Cp + (float)(local_240l = arg0->f06) - 8.0f + 8.0f;
            local_B0i->f08 = *(int *)&arg1;
            local_B0i->f0C = 0x3f800000;
            local_B0i->f10 = -0x7f000001;
            local_B0i->f14 = -0x1000000;
            local_B0i->f18 = *(int *)&local_2Cp;
            local_B0i->f1C = local_30m + local_38k;
            local_B4i = (S_006DF9A0_mB4 *)((int)D_00DB25C0->f70 + 64);
            local_244l = arg0->f00;
            local_B4i->f00 = (float)local_244l + (float)(local_248l = arg0->f04) - 8.0f + 8.0f;
            local_24Co = arg0->f02;
            local_B4i->f04 = (float)local_24Co + (float)(local_250l = arg0->f06) - 8.0f;
            local_B4i->f08 = *(int *)&arg1;
            local_B4i->f0C = 0x3f800000;
            local_B4i->f10 = -0x7f000001;
            local_B4i->f14 = -0x1000000;
            local_B4i->f18 = local_2Cp + local_34m;
            local_B4i->f1C = *(int *)&local_30m;
            local_B8i = (S_006DF9A0_mB8 *)((int)D_00DB25C0->f70 + 96);
            local_254l = arg0->f00;
            local_B8i->f00 = (float)local_254l + (float)(local_258k = arg0->f04) - 8.0f + 8.0f;
            local_25Co = arg0->f02;
            local_B8i->f04 = (float)local_25Co + (float)(local_260l = arg0->f06) - 8.0f + 8.0f;
            local_B8i->f08 = *(int *)&arg1;
            local_B8i->f0C = 0x3f800000;
            local_B8i->f10 = -0x7f000001;
            local_B8i->f14 = -0x1000000;
            local_B8i->f18 = local_2Cp + local_34m;
            local_B8i->f1C = local_30m + local_38k;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f04 > 12 && arg0->f06 > 12) {
            local_1Cp = arg0->f00 + 6;
            local_24m = arg0->f02 + 6;
            local_14m = arg0->f04 - 12;
            local_18m = arg0->f06 - 12;
            if (D_00DB52C0) {
                if (func_0066DC3B(1, D_00DB25DC)) {
                    local_BCl = 1e-06f;
                    local_C0i = (S_006DF9A0_mC0 *)D_00DB25DC->f70;
                    local_C0i->f00 = (float)local_1Cp;
                    local_C0i->f04 = (float)local_24m;
                    local_C0i->f08 = arg1 + local_BCl;
                    local_C0i->f0C = 0x3f800000;
                    local_C0i->f10 = D_00910688[0];
                    local_C0i->f14 = -0x1000000;
                    local_C4i = (S_006DF9A0_mC4 *)((int)D_00DB25DC->f70 + 32);
                    local_C4i->f00 = (float)local_1Cp;
                    local_C4i->f04 = (float)local_24m + (float)local_18m;
                    local_C4i->f08 = arg1 + local_BCl;
                    local_C4i->f0C = 0x3f800000;
                    local_C4i->f10 = D_0091068C;
                    local_C4i->f14 = -0x1000000;
                    local_C8 = (S_006DF9A0_mC8 *)((int)D_00DB25DC->f70 + 64);
                    local_C8->f00 = (float)local_1Cp + (float)local_14m;
                    local_C8->f04 = (float)local_24m;
                    local_C8->f08 = arg1 + local_BCl;
                    local_C8->f0C = 0x3f800000;
                    local_C8->f10 = D_00910690;
                    local_C8->f14 = -0x1000000;
                    local_CCk = (S_006DF9A0_mCC *)((int)D_00DB25DC->f70 + 96);
                    local_CCk->f00 = (float)local_1Cp + (float)local_14m;
                    local_CCk->f04 = (float)local_24m + (float)local_18m;
                    local_CCk->f08 = arg1 + local_BCl;
                    local_CCk->f0C = 0x3f800000;
                    local_CCk->f10 = D_00910694;
                    local_CCk->f14 = -0x1000000;
                    D_00DB52C4 = 1;
                }
            } else {
                if (func_0066DC3B(1, D_00DB25D8)) {
                    local_D0h = 1e-06f;
                    local_D4g = (S_006DF9A0_mD4 *)D_00DB25D8->f70;
                    local_D4g->f00 = (float)local_1Cp;
                    local_D4g->f04 = (float)local_24m;
                    local_D4g->f08 = arg1 + local_D0h;
                    local_D4g->f0C = 0x3f800000;
                    local_D4g->f10 = D_00910688[0];
                    local_D4g->f14 = -0x1000000;
                    local_D8g = (S_006DF9A0_mD8 *)((int)D_00DB25D8->f70 + 32);
                    local_D8g->f00 = (float)local_1Cp;
                    local_D8g->f04 = (float)local_24m + (float)local_18m;
                    local_D8g->f08 = arg1 + local_D0h;
                    local_D8g->f0C = 0x3f800000;
                    local_D8g->f10 = D_0091068C;
                    local_D8g->f14 = -0x1000000;
                    local_DC = (S_006DF9A0_mDC *)((int)D_00DB25D8->f70 + 64);
                    local_DC->f00 = (float)local_1Cp + (float)local_14m;
                    local_DC->f04 = (float)local_24m;
                    local_DC->f08 = arg1 + local_D0h;
                    local_DC->f0C = 0x3f800000;
                    local_DC->f10 = D_00910690;
                    local_DC->f14 = -0x1000000;
                    local_E0g = (S_006DF9A0_mE0 *)((int)D_00DB25D8->f70 + 96);
                    local_E0g->f00 = (float)local_1Cp + (float)local_14m;
                    local_E0g->f04 = (float)local_24m + (float)local_18m;
                    local_E0g->f08 = arg1 + local_D0h;
                    local_E0g->f0C = 0x3f800000;
                    local_E0g->f10 = D_00910694;
                    local_E0g->f14 = -0x1000000;
                }
                D_00DB52C8 = 1;
            }
        }
    }
}

/* @draft 0x006E1578 ff7 func_006E1578 */
void func_006E1578(int arg0, int arg1, int arg2)
{
    S_006E1578_m30 *local_30k;
    S_006E1578_m2C *local_2Ck;
    S_006E1578_m28 *local_28i;
    S_006E1578_m24 *local_24g;
    S_006E1578_m20 *local_20d;
    S_006E1578_m1C *local_1Ch;
    S_006E1578_m18 *local_18c;
    S_006E1578_m14 *local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    float local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (func_0066DC3B(1, D_00DB25B4)) {
            local_4i = 0.75f;
            local_8h = 0.0625f;
            local_Cj = 0.1875f;
            local_10a = 0.1015625f;
            local_14p = (S_006E1578_m14 *)D_00DB25B4->f70;
            local_14p->f00 = (float)arg0;
            local_14p->f04 = (float)arg1;
            local_14p->f08 = arg2;
            local_14p->f0C = 0x3f800000;
            local_14p->f10 = -0x7f000001;
            local_14p->f14 = -0x1000000;
            local_14p->f18 = *(int *)&local_4i;
            local_14p->f1C = *(int *)&local_8h;
            local_18c = (S_006E1578_m18 *)((int)D_00DB25B4->f70 + 32);
            local_18c->f00 = (float)arg0;
            local_18c->f04 = (float)arg1 + 26.0f;
            local_18c->f08 = arg2;
            local_18c->f0C = 0x3f800000;
            local_18c->f10 = -0x7f000001;
            local_18c->f14 = -0x1000000;
            local_18c->f18 = *(int *)&local_4i;
            local_18c->f1C = local_8h + local_10a;
            local_1Ch = (S_006E1578_m1C *)((int)D_00DB25B4->f70 + 64);
            local_1Ch->f00 = (float)arg0 + 48.0f;
            local_1Ch->f04 = (float)arg1;
            local_1Ch->f08 = arg2;
            local_1Ch->f0C = 0x3f800000;
            local_1Ch->f10 = -0x7f000001;
            local_1Ch->f14 = -0x1000000;
            local_1Ch->f18 = local_4i + local_Cj;
            local_1Ch->f1C = *(int *)&local_8h;
            local_20d = (S_006E1578_m20 *)((int)D_00DB25B4->f70 + 96);
            local_20d->f00 = (float)arg0 + 48.0f;
            local_20d->f04 = (float)arg1 + 26.0f;
            local_20d->f08 = arg2;
            local_20d->f0C = 0x3f800000;
            local_20d->f10 = -0x7f000001;
            local_20d->f14 = -0x1000000;
            local_20d->f18 = local_4i + local_Cj;
            local_20d->f1C = local_8h + local_10a;
            *D_00DB25B4->f78 = 1;
            D_00DB25B4->f7C = (S_00428FFC_mC *)1;
        }
        if (func_0066DC3B(1, D_00DB25C4)) {
            local_4i = 0.1875f;
            local_8h = 0.59375f;
            local_Cj = 0.1875f;
            local_10a = 0.03125f;
            local_24g = (S_006E1578_m24 *)D_00DB25C4->f70;
            local_24g->f00 = (float)arg0;
            local_24g->f04 = (float)arg1 + 24.0f;
            local_24g->f08 = arg2;
            local_24g->f0C = 0x3f800000;
            local_24g->f10 = -0x7f000001;
            local_24g->f14 = -0x1000000;
            local_24g->f18 = *(int *)&local_4i;
            local_24g->f1C = *(int *)&local_8h;
            local_28i = (S_006E1578_m28 *)((int)D_00DB25C4->f70 + 32);
            local_28i->f00 = (float)arg0;
            local_28i->f04 = (float)arg1 + 24.0f + 8.0f;
            local_28i->f08 = arg2;
            local_28i->f0C = 0x3f800000;
            local_28i->f10 = -0x7f000001;
            local_28i->f14 = -0x1000000;
            local_28i->f18 = *(int *)&local_4i;
            local_28i->f1C = local_8h + local_10a;
            local_2Ck = (S_006E1578_m2C *)((int)D_00DB25C4->f70 + 64);
            local_2Ck->f00 = (float)arg0 + 48.0f;
            local_2Ck->f04 = (float)arg1 + 24.0f;
            local_2Ck->f08 = arg2;
            local_2Ck->f0C = 0x3f800000;
            local_2Ck->f10 = -0x7f000001;
            local_2Ck->f14 = -0x1000000;
            local_2Ck->f18 = local_4i + local_Cj;
            local_2Ck->f1C = *(int *)&local_8h;
            local_30k = (S_006E1578_m30 *)((int)D_00DB25C4->f70 + 96);
            local_30k->f00 = (float)arg0 + 48.0f;
            local_30k->f04 = (float)arg1 + 24.0f + 8.0f;
            local_30k->f08 = arg2;
            local_30k->f0C = 0x3f800000;
            local_30k->f10 = -0x7f000001;
            local_30k->f14 = -0x1000000;
            local_30k->f18 = local_4i + local_Cj;
            local_30k->f1C = local_8h + local_10a;
            *D_00DB25C4->f78 = 1;
            D_00DB25C4->f7C = (S_00428FFC_mC *)1;
            D_00DB52C4 = 1;
        }
    }
}

/* WHAT IT DOES: Draws a time in seconds as minutes and seconds in a window, on the 640 by 480 screen.
 * HOW: Draws the colon first, one of two pictures by the lowest bit of the time, so it blinks. Then takes
 *      the four digits with the divisors 600, 60, 10 and 1 and writes four vertices for each. The time
 *      stops at 5999 (99:59). While D_00DB52E8 is set, the place it covers is given to func_006EAD51.
 * Entry: x, y, the time in seconds. Exit: nothing; the vertices are added to the list of the texture. */
/* @implements 0x006E1953 ff7 func_006E1953 */
void func_006E1953(int arg0, int arg1, int arg2)
{
    int local_48i;
    int local_44j;
    S_006E1953_m40 *local_40h;
    S_006E1953_m3C *local_3Cl;
    S_006E1953_m38 *local_38e;
    S_006E1953_m34 *local_34g;
    S_006E1953_m30 *local_30d;
    S_006E1953_m2C *local_2Ch;
    S_006E1953_m28 *local_28e;
    S_006E1953_m24 *local_24b;
    float local_20c;
    float local_1Cc;
    int local_18a;
    float local_14n;
    float local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_4i = arg0;
    local_Ck = arg1;
    if (func_0066DC3B(5, D_00DB25B4)) {
        local_10o = arg2 & 1 ? 0.3125f : 0.25f;
        local_14n = 0.625f;
        local_1Cc = 0.0625f;
        local_20c = 0.1640625f;
        local_24b = (S_006E1953_m24 *)D_00DB25B4->f70;
        local_24b->f00 = (float)arg0 + 64.0f;
        local_24b->f04 = (float)arg1;
        local_24b->f08 = 0x3749539c;
        local_24b->f0C = 0x3f800000;
        local_24b->f10 = -0x7f000001;
        local_24b->f14 = -0x1000000;
        local_24b->f18 = *(int *)&local_10o;
        local_24b->f1C = *(int *)&local_14n;
        local_28e = (S_006E1953_m28 *)((int)D_00DB25B4->f70 + 32);
        local_28e->f00 = (float)arg0 + 64.0f;
        local_28e->f04 = (float)arg1 + 42.0f;
        local_28e->f08 = 0x3749539c;
        local_28e->f0C = 0x3f800000;
        local_28e->f10 = -0x7f000001;
        local_28e->f14 = -0x1000000;
        local_28e->f18 = *(int *)&local_10o;
        local_28e->f1C = local_14n + local_20c;
        local_2Ch = (S_006E1953_m2C *)((int)D_00DB25B4->f70 + 64);
        local_2Ch->f00 = (float)arg0 + 64.0f + 16.0f;
        local_2Ch->f04 = (float)arg1;
        local_2Ch->f08 = 0x3749539c;
        local_2Ch->f0C = 0x3f800000;
        local_2Ch->f10 = -0x7f000001;
        local_2Ch->f14 = -0x1000000;
        local_2Ch->f18 = local_10o + local_1Cc;
        local_2Ch->f1C = *(int *)&local_14n;
        local_30d = (S_006E1953_m30 *)((int)D_00DB25B4->f70 + 96);
        local_30d->f00 = (float)arg0 + 64.0f + 16.0f;
        local_30d->f04 = (float)arg1 + 42.0f;
        local_30d->f08 = 0x3749539c;
        local_30d->f0C = 0x3f800000;
        local_30d->f10 = -0x7f000001;
        local_30d->f14 = -0x1000000;
        local_30d->f18 = local_10o + local_1Cc;
        local_30d->f1C = local_14n + local_20c;
        *D_00DB25B4->f78 = 12;
        D_00DB25B4->f7C = (S_00428FFC_mC *)12;
        *(int *)((char *)D_00DB25B4 + 112) += (int)D_00DB25B4->f40;
        D_00DB25B4->f78++;
        if (arg2 > 0x176f) {
            arg2 = 0x176f;
        }
        for (local_8i = 0; local_8i < 4; local_8i++) {
            local_18a = arg2 / D_009106B8[local_8i];
            local_10o = (float)(local_18a % 5 * 32 + 96) * 0.00390625f;
            local_14n = local_18a > 4 ? 0.8125f : 0.625f;
            local_1Cc = 0.125f;
            local_34g = (S_006E1953_m34 *)D_00DB25B4->f70;
            local_34g->f00 = (float)arg0;
            local_34g->f04 = (float)arg1;
            local_34g->f08 = 0x3749539c;
            local_34g->f0C = 0x3f800000;
            local_34g->f10 = -0x7f000001;
            local_34g->f14 = -0x1000000;
            local_34g->f18 = *(int *)&local_10o;
            local_34g->f1C = *(int *)&local_14n;
            local_38e = (S_006E1953_m38 *)((int)D_00DB25B4->f70 + 32);
            local_38e->f00 = (float)arg0;
            local_38e->f04 = (float)arg1 + 42.0f;
            local_38e->f08 = 0x3749539c;
            local_38e->f0C = 0x3f800000;
            local_38e->f10 = -0x7f000001;
            local_38e->f14 = -0x1000000;
            local_38e->f18 = *(int *)&local_10o;
            local_38e->f1C = local_14n + local_20c;
            local_3Cl = (S_006E1953_m3C *)((int)D_00DB25B4->f70 + 64);
            local_3Cl->f00 = (float)arg0 + 32.0f;
            local_3Cl->f04 = (float)arg1;
            local_3Cl->f08 = 0x3749539c;
            local_3Cl->f0C = 0x3f800000;
            local_3Cl->f10 = -0x7f000001;
            local_3Cl->f14 = -0x1000000;
            local_3Cl->f18 = local_10o + local_1Cc;
            local_3Cl->f1C = *(int *)&local_14n;
            local_40h = (S_006E1953_m40 *)((int)D_00DB25B4->f70 + 96);
            local_40h->f00 = (float)arg0 + 32.0f;
            local_40h->f04 = (float)arg1 + 42.0f;
            local_40h->f08 = 0x3749539c;
            local_40h->f0C = 0x3f800000;
            local_40h->f10 = -0x7f000001;
            local_40h->f14 = -0x1000000;
            local_40h->f18 = local_10o + local_1Cc;
            local_40h->f1C = local_14n + local_20c;
            *D_00DB25B4->f78 = 12;
            D_00DB25B4->f7C = (S_00428FFC_mC *)12;
            *(int *)((char *)D_00DB25B4 + 112) += (int)D_00DB25B4->f40;
            D_00DB25B4->f78++;
            if (local_8i == 1) {
                arg0 += 16;
            }
            arg2 %= D_009106B8[local_8i];
            arg0 += 32;
        }
    }
    if (D_00DB52E8) {
        local_44j = 144;
        local_48i = 42;
        func_006EAD51(local_4i, local_Ck, local_44j, local_48i);
        D_00DB52D8 = 1;
    }
}

/* WHAT IT DOES: Draws a number of up to eight digits in a window, on the 640 by 480 screen.
 * HOW: Takes the digits from the left with a table of the powers of ten and draws those of the wanted
 *      count, zeros too, 32 pixels apart. Each is four vertices.
 * Entry: x, y, number, how many digits; the last parameter is not used. Exit: nothing. */
/* @implements 0x006E1E54 ff7 func_006E1E54 */
void func_006E1E54(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    S_006E1E54_m28 *local_28k;
    S_006E1E54_m24 *local_24i;
    S_006E1E54_m20 *local_20f;
    S_006E1E54_m1C *local_1Cg;
    float local_18e;
    float local_14c;
    int local_10a;
    float local_Ci;
    float local_8h;
    int local_4i;

    for (local_4i = 0; local_4i < 8; local_4i++) {
        local_10a = arg2 / D_009106C8[local_4i];
        if (8 - local_4i <= arg3) {
            if (func_0066DC3B(1, D_00DB25B4)) {
                local_8h = (float)(local_10a % 5 * 32 + 96) * 0.00390625f;
                local_Ci = local_10a > 4 ? 0.8125f : 0.625f;
                local_14c = 0.125f;
                local_18e = 0.1640625f;
                local_1Cg = (S_006E1E54_m1C *)D_00DB25B4->f70;
                local_1Cg->f00 = (float)arg0;
                local_1Cg->f04 = (float)arg1;
                local_1Cg->f08 = 0x3727c5ac;
                local_1Cg->f0C = 0x3f800000;
                local_1Cg->f10 = -0x7f000001;
                local_1Cg->f14 = -0x1000000;
                local_1Cg->f18 = *(int *)&local_8h;
                local_1Cg->f1C = *(int *)&local_Ci;
                local_20f = (S_006E1E54_m20 *)((int)D_00DB25B4->f70 + 32);
                local_20f->f00 = (float)arg0;
                local_20f->f04 = (float)arg1 + 42.0f;
                local_20f->f08 = 0x3727c5ac;
                local_20f->f0C = 0x3f800000;
                local_20f->f10 = -0x7f000001;
                local_20f->f14 = -0x1000000;
                local_20f->f18 = *(int *)&local_8h;
                local_20f->f1C = local_Ci + local_18e;
                local_24i = (S_006E1E54_m24 *)((int)D_00DB25B4->f70 + 64);
                local_24i->f00 = (float)arg0 + 32.0f;
                local_24i->f04 = (float)arg1;
                local_24i->f08 = 0x3727c5ac;
                local_24i->f0C = 0x3f800000;
                local_24i->f10 = -0x7f000001;
                local_24i->f14 = -0x1000000;
                local_24i->f18 = local_8h + local_14c;
                local_24i->f1C = *(int *)&local_Ci;
                local_28k = (S_006E1E54_m28 *)((int)D_00DB25B4->f70 + 96);
                local_28k->f00 = (float)arg0 + 32.0f;
                local_28k->f04 = (float)arg1 + 42.0f;
                local_28k->f08 = 0x3727c5ac;
                local_28k->f0C = 0x3f800000;
                local_28k->f10 = -0x7f000001;
                local_28k->f14 = -0x1000000;
                local_28k->f18 = local_8h + local_14c;
                local_28k->f1C = local_Ci + local_18e;
                *D_00DB25B4->f78 = 12;
                D_00DB25B4->f7C = (S_00428FFC_mC *)12;
                *(int *)((char *)D_00DB25B4 + 112) += (int)D_00DB25B4->f40;
                D_00DB25B4->f78++;
            }
            arg0 += 32;
        }
        arg2 %= D_009106C8[local_4i];
    }
}

/* @draft 0x006E20EC ff7 func_006E20EC */
int func_006E20EC(S_006E20EC_8 *arg0, s16 arg1, int arg2)
{
    s16 local_24k;
    int local_20i;
    s16 local_1Cj;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Cj;
    int local_8i[2];

    D_00DB52E0 = 0;
    D_00DB52FC = 1;
    D_00DB52B0++;
    if (D_00DB28F4 != 1) {
        for (local_1Cj = arg1 - 1; local_1Cj >= 0; local_1Cj--) {
            if (!arg0[local_1Cj].f2C) {
                continue;
            }
            D_00DB52BC = 0;
            D_00DB52A0 = 0;
            D_00DB5298 = 0;
            D_00DB529C = arg0[local_1Cj].f04 * 2;
            local_Cj = arg0[local_1Cj].f06 * 2 + D_00DB52DC;
            func_006E2C28();
            local_14c = D_00DB529C + arg0[local_1Cj].f08 - arg0[local_1Cj].f0C;
            local_18e = local_Cj + arg0[local_1Cj].f0A - arg0[local_1Cj].f0E;
            local_20i = arg0[local_1Cj].f0C * 2;
            local_10a = arg0[local_1Cj].f0E * 2;
            if (local_14c < 0) {
                local_14c = 0;
            }
            if (local_18e < 0) {
                local_18e = 0;
            }
            if (local_20i > 639) {
                local_20i = 639;
            }
            if (local_10a > 479) {
                local_20i = 479;
            }
            func_0066014A(local_14c, local_18e, local_20i, local_10a, func_00675C8B());
            if (arg0[local_1Cj].f1A) {
                func_006E1578(arg0[local_1Cj].f24 * 2 + D_00DB529C, arg0[local_1Cj].f26 * 2 + local_Cj, 0);
                D_00DB52D0 = 1;
            }
            switch (arg0[local_1Cj].f1B) {
            case 1:
                func_006E1953(arg0[local_1Cj].f28 * 2 + D_00DB529C, arg0[local_1Cj].f2A * 2 + local_Cj, D_00DB1EA4);
                D_00DB52D0 = 1;
                break;
            case 2:
                func_006E1E54(arg0[local_1Cj].f28 * 2 + D_00DB529C, arg0[local_1Cj].f2A * 2 + local_Cj, arg0[local_1Cj].f20, arg0[local_1Cj].f1D, arg0[local_1Cj].f1C);
                D_00DB52D0 = 1;
            }
            D_00DB52B8 = arg0[local_1Cj].f19 & 4 ? 1 : 0;
            D_009106E8 = 7;
            D_00DB52AC = 0;
            D_00DB52A8 = D_00DB52AC;
            D_00DB52B4 = arg0[local_1Cj].f12;
            local_24k = func_006DD22D(D_00DB529C + 16, arg0[local_1Cj].f10 * 2 + local_Cj + 12, arg0[local_1Cj].f08 * 2 + (-6), arg0[local_1Cj].f00, D_009106A8[local_1Cj]);
            if (local_24k + 32 > arg0[local_1Cj].f0A * 2 + (-6)) {
                arg0[local_1Cj].f18 = 1;
            } else {
                arg0[local_1Cj].f18 = 0;
            }
            if (arg0[local_1Cj].f19 & 2) {
                D_00DB52C0 = 1;
            } else {
                D_00DB52C0 = 0;
            }
            if (!(arg0[local_1Cj].f19 & 1)) {
                D_00DB52CC = 1;
                if (arg0[local_1Cj].f08 != arg0[local_1Cj].f0C || arg0[local_1Cj].f0A != arg0[local_1Cj].f0E) {
                    func_006DDD61((S_006DDD61_8 *)(int)local_8i, D_00DB529C + arg0[local_1Cj].f08 - arg0[local_1Cj].f0C, local_Cj + arg0[local_1Cj].f0A - arg0[local_1Cj].f0E, arg0[local_1Cj].f0C * 2, arg0[local_1Cj].f0E * 2);
                    ((int (*)(int, int))func_006DF9A0)((int)local_8i, D_009106A8[local_1Cj]);
                } else {
                    func_006DDD61((S_006DDD61_8 *)(int)local_8i, D_00DB529C, local_Cj, arg0[local_1Cj].f08 * 2, arg0[local_1Cj].f0A * 2);
                    ((int (*)(int, int))func_006DF9A0)((int)local_8i, D_009106A8[local_1Cj]);
                }
            }
            arg0[local_1Cj].f14 = D_00DB5298;
            arg0[local_1Cj].f16 = D_00DB52A0;
            D_00DB52C0 = 0;
            if (D_00DB52EC && arg0[local_1Cj].f1B != 1) {
                func_006EAD51(local_14c, local_18e, local_20i, local_10a);
                D_00DB52D8 = 1;
            }
        }
    } else {
        for (local_1Cj = arg1 - 1; local_1Cj >= 0; local_1Cj--) {
            if (!arg0[local_1Cj].f2C) {
                continue;
            }
            D_00DB52BC = 0;
            D_00DB52A0 = 0;
            D_00DB5298 = 0;
            D_00DB529C = arg0[local_1Cj].f04;
            local_Cj = arg0[local_1Cj].f06 + D_00DB52DC;
            func_006E2C28();
            local_14c = D_00DB529C + (arg0[local_1Cj].f08 >> 1) - (arg0[local_1Cj].f0C >> 1);
            local_18e = local_Cj + (arg0[local_1Cj].f0A >> 1) - (arg0[local_1Cj].f0E >> 1);
            local_20i = arg0[local_1Cj].f0C;
            local_10a = arg0[local_1Cj].f0E;
            if (local_14c < 0) {
                local_14c = 0;
            }
            if (local_18e < 0) {
                local_18e = 0;
            }
            if (local_20i > 319) {
                local_20i = 319;
            }
            if (local_10a > 239) {
                local_20i = 239;
            }
            func_0066014A(local_14c + D_00DB2644, local_18e + D_00DB2648, local_20i, local_10a, func_00675C8B());
            if (arg0[local_1Cj].f1A) {
                func_006E6F3D(arg0[local_1Cj].f24 + D_00DB529C, arg0[local_1Cj].f26 + local_Cj, 0);
                D_00DB52D0 = 1;
            }
            switch (arg0[local_1Cj].f1B) {
            case 1:
                func_006E7331(arg0[local_1Cj].f28 + D_00DB529C, arg0[local_1Cj].f2A + local_Cj, D_00DB1EA4);
                D_00DB52D0 = 1;
                break;
            case 2:
                func_006E784B(arg0[local_1Cj].f28 + D_00DB529C, arg0[local_1Cj].f2A + local_Cj, arg0[local_1Cj].f20, arg0[local_1Cj].f1D, arg0[local_1Cj].f1C);
                D_00DB52D0 = 1;
            }
            D_00DB52B8 = arg0[local_1Cj].f19 & 4 ? 1 : 0;
            D_009106E8 = 7;
            D_00DB52AC = 0;
            D_00DB52A8 = D_00DB52AC;
            D_00DB52B4 = arg0[local_1Cj].f12;
            local_24k = func_006E34CB(D_00DB529C + 8, arg0[local_1Cj].f10 + local_Cj + 6, arg0[local_1Cj].f08 - 3, arg0[local_1Cj].f00, D_009106A8[local_1Cj]);
            if (local_24k + 16 > arg0[local_1Cj].f0A - 3) {
                arg0[local_1Cj].f18 = 1;
            } else {
                arg0[local_1Cj].f18 = 0;
            }
            if (arg0[local_1Cj].f19 & 2) {
                D_00DB52C0 = 1;
            } else {
                D_00DB52C0 = 0;
            }
            if (!(arg0[local_1Cj].f19 & 1)) {
                D_00DB52CC = 1;
                if (arg0[local_1Cj].f08 != arg0[local_1Cj].f0C || arg0[local_1Cj].f0A != arg0[local_1Cj].f0E) {
                    func_006DDD61((S_006DDD61_8 *)(int)local_8i, D_00DB529C + (arg0[local_1Cj].f08 >> 1) - (arg0[local_1Cj].f0C >> 1), local_Cj + (arg0[local_1Cj].f0A >> 1) - (arg0[local_1Cj].f0E >> 1), arg0[local_1Cj].f0C, arg0[local_1Cj].f0E);
                    ((int (*)(int, int))func_006E570A)((int)local_8i, D_009106A8[local_1Cj]);
                } else {
                    func_006DDD61((S_006DDD61_8 *)(int)local_8i, D_00DB529C, local_Cj, arg0[local_1Cj].f08, arg0[local_1Cj].f0A);
                    ((int (*)(int, int))func_006E570A)((int)local_8i, D_009106A8[local_1Cj]);
                }
            }
            arg0[local_1Cj].f14 = D_00DB5298;
            arg0[local_1Cj].f16 = D_00DB52A0;
            D_00DB52C0 = 0;
            if (D_00DB52EC && arg0[local_1Cj].f1B != 1) {
                func_006EAD51(local_14c + D_00DB2644, local_18e + D_00DB2648, local_20i, local_10a);
                D_00DB52D8 = 1;
            }
        }
    }
    D_00DB52E0 = 1;
    return 0;
}

/* @draft 0x006E2C28 ff7 func_006E2C28 */
void func_006E2C28(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (D_00DB28F4 != 1) {
        if (D_00DB52C8) {
            func_00660965(0, local_4i);
            func_0066070A(2, 0, local_4i);
            func_0066E00A(D_00DB25D8, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25D8);
            D_00DB52C8 = 0;
        }
        if (D_00DB52C4) {
            func_00660965(1, local_4i);
            func_0066070A(2, 0, local_4i);
            func_0066E00A(D_00DB25DC, local_4i);
            func_0066E00A(D_00DB25C4, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25C4);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
            D_00DB52C4 = 0;
        }
        func_00660965(0, local_4i);
        func_0066070A(2, 0, local_4i);
        if (D_00DB52D4) {
            func_0066E00A(D_00DB25F4, local_4i);
            func_0066E00A(D_00DB25F8, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25F4);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25F8);
            D_00DB52D4 = 0;
        }
        if (D_00DB52D0 || D_00DB52CC) {
            func_0066E00A(D_00DB25B0, local_4i);
            func_0066E00A(D_00DB25B4, local_4i);
            func_0066E00A(D_00DB25B8, local_4i);
            func_0066E00A(D_00DB25C0, local_4i);
            func_0066E00A(D_00DB25BC, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25B0);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25B4);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25B8);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25BC);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25C0);
            D_00DB52CC = 0;
            D_00DB52D0 = D_00DB52CC;
        }
        if (D_00DB52D8) {
            func_00660965(1, local_4i);
            func_0066070A(2, 0, local_4i);
            func_0066E00A(D_00DB25F0, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25F0);
            D_00DB52E8 = 0;
            D_00DB52D8 = D_00DB52E8;
            if (D_00DB52E0) {
                D_00DB52EC = 0;
            }
        }
    } else {
        if (D_00DB52C8) {
            func_0066E00A(D_00DB25D8, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25D8);
            D_00DB52C8 = 0;
        }
        if (D_00DB52C4) {
            func_00660965(1, local_4i);
            func_0066070A(2, 0, local_4i);
            func_0066E00A(D_00DB25DC, local_4i);
            func_0066E00A(D_00DB2638, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB2638);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
            D_00DB52C4 = 0;
        }
        func_00660965(0, local_4i);
        func_0066070A(2, 0, local_4i);
        if (D_00DB52D4) {
            func_0066E00A(D_00DB2630, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB2630);
            D_00DB52D4 = 0;
        }
        if (D_00DB52D0 || D_00DB52CC) {
            func_0066E00A(D_00DB2634, local_4i);
            func_0066E00A(D_00DB25C0, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB2634);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25C0);
            D_00DB52D0 = 0;
        }
        if (D_00DB52D8) {
            func_00660965(1, local_4i);
            func_0066070A(2, 0, local_4i);
            func_0066E00A(D_00DB25F0, local_4i);
            func_0066DFF5((S_0066EFC8_8 *)D_00DB25F0);
            D_00DB52E8 = 0;
            D_00DB52D8 = D_00DB52E8;
            if (D_00DB52E0) {
                D_00DB52EC = 0;
            }
        }
    }
}

/* @draft 0x006E308E ff7 func_006E308E */
void func_006E308E(int arg0, int arg1, int arg2, int arg3)
{
    S_006E308E_m20 *local_20k;
    S_006E308E_m1C *local_1Cl;
    S_006E308E_m18 *local_18g;
    S_006E308E_m14 *local_14e;
    float local_10c;
    float local_Ch;
    float local_8g;
    float local_4i;

    if (!func_006C3DB2()) {
    } else {
        arg0 += D_00DB2644;
        arg1 += D_00DB2648;
        if (func_0066DC3B(1, (S_00428FFC_mC *)D_00DB25FC[arg2])) {
            local_8g = 0.0f;
            local_4i = local_8g;
            local_Ch = 0.625f;
            local_10c = 0.75f;
            local_14e = (S_006E308E_m14 *)*(int *)((char *)D_00DB25FC[arg2] + 112);
            local_14e->f00 = (float)arg0;
            local_14e->f04 = (float)arg1;
            local_14e->f08 = arg3;
            local_14e->f0C = 0x3f800000;
            local_14e->f10 = -0x7f000001;
            local_14e->f14 = -0x1000000;
            local_14e->f18 = *(int *)&local_4i;
            local_14e->f1C = *(int *)&local_8g;
            local_18g = (S_006E308E_m18 *)(*(int *)((char *)D_00DB25FC[arg2] + 112) + 32);
            local_18g->f00 = (float)arg0;
            local_18g->f04 = (float)arg1 + 48.0f;
            local_18g->f08 = arg3;
            local_18g->f0C = 0x3f800000;
            local_18g->f10 = -0x7f000001;
            local_18g->f14 = -0x1000000;
            local_18g->f18 = *(int *)&local_4i;
            local_18g->f1C = local_8g + local_10c;
            local_1Cl = (S_006E308E_m1C *)(*(int *)((char *)D_00DB25FC[arg2] + 112) + 64);
            local_1Cl->f00 = (float)arg0 + 40.0f;
            local_1Cl->f04 = (float)arg1;
            local_1Cl->f08 = arg3;
            local_1Cl->f0C = 0x3f800000;
            local_1Cl->f10 = -0x7f000001;
            local_1Cl->f14 = -0x1000000;
            local_1Cl->f18 = local_4i + local_Ch;
            local_1Cl->f1C = *(int *)&local_8g;
            local_20k = (S_006E308E_m20 *)(*(int *)((char *)D_00DB25FC[arg2] + 112) + 96);
            local_20k->f00 = (float)arg0 + 40.0f;
            local_20k->f04 = (float)arg1 + 48.0f;
            local_20k->f08 = arg3;
            local_20k->f0C = 0x3f800000;
            local_20k->f10 = -0x7f000001;
            local_20k->f14 = -0x1000000;
            local_20k->f18 = local_4i + local_Ch;
            local_20k->f1C = local_8g + local_10c;
            *(u8 *)*(int *)((char *)D_00DB25FC[arg2] + 120) = 0;
            *(int *)((char *)D_00DB25FC[arg2] + 124) = 0;
        }
    }
}

/* @draft 0x006E32AC ff7 func_006E32AC */
void func_006E32AC(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    S_006E32AC_m20 *local_20k;
    S_006E32AC_m1C *local_1Cl;
    S_006E32AC_m18 *local_18g;
    S_006E32AC_m14 *local_14e;
    float local_10c;
    float local_Ch;
    float local_8g;
    float local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (arg4 == 9) {
            arg4 = 8;
        }
        arg0 += D_00DB2644;
        arg1 += D_00DB2648;
        if (func_0066DC3B(1, (S_00428FFC_mC *)D_00DB2608[arg4])) {
            local_8g = 0.0f;
            local_4i = local_8g;
            local_Ch = 0.625f;
            local_10c = 0.75f;
            local_14e = (S_006E32AC_m14 *)*(int *)((char *)D_00DB2608[arg4] + 112);
            local_14e->f00 = (float)arg0;
            local_14e->f04 = (float)arg1;
            local_14e->f08 = arg5;
            local_14e->f0C = 0x3f800000;
            local_14e->f10 = -0x7f000001;
            local_14e->f14 = -0x1000000;
            local_14e->f18 = *(int *)&local_4i;
            local_14e->f1C = *(int *)&local_8g;
            local_18g = (S_006E32AC_m18 *)(*(int *)((char *)D_00DB2608[arg4] + 112) + 32);
            local_18g->f00 = (float)arg0;
            local_18g->f04 = (float)arg1 + (float)arg3;
            local_18g->f08 = arg5;
            local_18g->f0C = 0x3f800000;
            local_18g->f10 = -0x7f000001;
            local_18g->f14 = -0x1000000;
            local_18g->f18 = *(int *)&local_4i;
            local_18g->f1C = local_8g + local_10c;
            local_1Cl = (S_006E32AC_m1C *)(*(int *)((char *)D_00DB2608[arg4] + 112) + 64);
            local_1Cl->f00 = (float)arg0 + (float)arg2;
            local_1Cl->f04 = (float)arg1;
            local_1Cl->f08 = arg5;
            local_1Cl->f0C = 0x3f800000;
            local_1Cl->f10 = -0x7f000001;
            local_1Cl->f14 = -0x1000000;
            local_1Cl->f18 = local_4i + local_Ch;
            local_1Cl->f1C = *(int *)&local_8g;
            local_20k = (S_006E32AC_m20 *)(*(int *)((char *)D_00DB2608[arg4] + 112) + 96);
            local_20k->f00 = (float)arg0 + (float)arg2;
            local_20k->f04 = (float)arg1 + (float)arg3;
            local_20k->f08 = arg5;
            local_20k->f0C = 0x3f800000;
            local_20k->f10 = -0x7f000001;
            local_20k->f14 = -0x1000000;
            local_20k->f18 = local_4i + local_Ch;
            local_20k->f1C = local_8g + local_10c;
            *(u8 *)*(int *)((char *)D_00DB2608[arg4] + 120) = 0;
            *(int *)((char *)D_00DB2608[arg4] + 124) = 0;
        }
    }
}

/* WHAT IT DOES: Draws the text of a window on the 320 by 240 screen, letter by letter.
 * HOW: Goes through the codes of the text: 231 is a new line, 232, 233 and 255 end it, 246 to 249 are
 *      pictures of 16 pixels, 250 to 254 take the next letter from another part of the font. After 254
 *      the codes from 210 on are orders: a color, or one of three switches (blinking, running colors,
 *      letters of equal width). A letter that does not fit starts a new line. Each letter is four
 *      vertices.
 * Entry: x, y, width, the text, depth. Exit: the y of the last line; D_00DB5298 counts the codes,
 *      D_00DB52B4 the letters still to show. */
/* @implements 0x006E34CB ff7 func_006E34CB */
s16 func_006E34CB(s16 arg0, s16 arg1, s16 arg2, u8 *arg3, int arg4)
{
    S_006E34CB_m58 *local_58i;
    S_006E34CB_m54 *local_54j;
    S_006E34CB_m50 *local_50g;
    S_006E34CB_m4C *local_4Cj;
    S_006E34CB_m48 *local_48h;
    S_006E34CB_m44 *local_44e;
    S_006E34CB_m40 *local_40g;
    S_006E34CB_m3C *local_3C;
    s16 local_38c;
    s16 local_34e;
    float local_30e;
    float local_2Ce;
    s16 local_28c;
    float local_24p;
    s16 local_20p;
    s16 local_1Cd;
    float local_18n;
    s16 local_14o;
    s16 local_10o;
    s16 local_Ck;
    u16 local_8i;
    s16 local_4i;

    arg0 += D_00DB2644;
    arg1 += D_00DB2648;
    local_8i = 0;
    for (local_14o = 0; local_14o < 0x400; local_14o++, local_8i++) {
        local_34e = *arg3;
        if (!D_00DB52B4 || (*arg3 == 255 || (*arg3 == 232 || *arg3 == 233))) {
            break;
        }
        if (*arg3 == 231) {
            arg0 = D_00DB529C + D_00DB2644 + 8;
            arg1 += 16;
            arg3++;
            D_00DB52A0++;
            D_00DB5298++;
            continue;
        }
        local_38c = 0;
        local_1Cd = local_38c;
        switch ((u32)*arg3) {
        case 250:
            D_00DB5298++;
            arg3++;
            local_Ck = 132;
            local_10o = 231;
            break;
        case 251:
            D_00DB5298++;
            arg3++;
            local_Ck = 0;
            local_38c = 16;
            local_10o = 441;
            break;
        case 252:
            D_00DB5298++;
            arg3++;
            local_Ck = 132;
            local_38c = 16;
            local_10o = 672;
            break;
        case 253:
            D_00DB5298++;
            arg3++;
            local_Ck = 132;
            local_10o = 882;
            local_1Cd = 0xffc0;
            break;
        case 254:
            arg3++;
            D_00DB5298++;
            if (*arg3 < 210) {
                local_Ck = 132;
                local_38c = 16;
                local_10o = 0x444;
                local_1Cd = 0xffc0;
            } else {
                D_00DB5298++;
                if (*arg3 < 218) {
                    D_009106E8 = *arg3 - 210;
                    arg3++;
                    continue;
                }
                if (*arg3 == 218) {
                    D_00DB52A8 ^= 1;
                    arg3++;
                    continue;
                }
                if (*arg3 == 219) {
                    D_00DB52AC ^= 1;
                    arg3++;
                    continue;
                }
                if (*arg3 == 233) {
                    D_00DB52BC ^= 1;
                    arg3++;
                    continue;
                }
            }
            break;
        default:
            if (*arg3 >= 246 && *arg3 <= 249) {
                switch ((u32)(*arg3 - 246)) {
                case 0:
                    local_4i = 96;
                    local_Ck = 64;
                    break;
                case 1:
                    local_4i = 144;
                    local_Ck = 64;
                    break;
                case 2:
                    local_4i = 128;
                    local_Ck = 64;
                    break;
                case 3:
                    local_4i = 112;
                    local_Ck = 64;
                }
                if (func_0066DC3B(1, D_00DB2634)) {
                    local_18n = (float)local_4i * 0.00390625f;
                    local_24p = (float)local_Ck * 0.00390625f;
                    local_2Ce = 0.0625f;
                    local_30e = 0.0625f;
                    local_3C = (S_006E34CB_m3C *)D_00DB2634->f70;
                    local_3C->f00 = (float)arg0;
                    local_3C->f04 = (float)arg1 - 2.0f;
                    local_3C->f08 = arg4;
                    local_3C->f0C = 0x3f800000;
                    local_3C->f10 = -0x7f000001;
                    local_3C->f14 = -0x1000000;
                    local_3C->f18 = *(int *)&local_18n;
                    local_3C->f1C = *(int *)&local_24p;
                    local_40g = (S_006E34CB_m40 *)((int)D_00DB2634->f70 + 32);
                    local_40g->f00 = (float)arg0;
                    local_40g->f04 = (float)arg1 - 2.0f + 16.0f;
                    local_40g->f08 = arg4;
                    local_40g->f0C = 0x3f800000;
                    local_40g->f10 = -0x7f000001;
                    local_40g->f14 = -0x1000000;
                    local_40g->f18 = *(int *)&local_18n;
                    local_40g->f1C = local_24p + local_30e;
                    local_44e = (S_006E34CB_m44 *)((int)D_00DB2634->f70 + 64);
                    local_44e->f00 = (float)arg0 + 16.0f;
                    local_44e->f04 = (float)arg1 - 2.0f;
                    local_44e->f08 = arg4;
                    local_44e->f0C = 0x3f800000;
                    local_44e->f10 = -0x7f000001;
                    local_44e->f14 = -0x1000000;
                    local_44e->f18 = local_18n + local_2Ce;
                    local_44e->f1C = *(int *)&local_24p;
                    local_48h = (S_006E34CB_m48 *)((int)D_00DB2634->f70 + 96);
                    local_48h->f00 = (float)arg0 + 16.0f;
                    local_48h->f04 = (float)arg1 - 2.0f + 16.0f;
                    local_48h->f08 = arg4;
                    local_48h->f0C = 0x3f800000;
                    local_48h->f10 = -0x7f000001;
                    local_48h->f14 = -0x1000000;
                    local_48h->f18 = local_18n + local_2Ce;
                    local_48h->f1C = local_24p + local_30e;
                    *D_00DB2634->f78 = 10;
                    D_00DB2634->f7C = (S_00428FFC_mC *)10;
                }
                D_00DB52D0 = 1;
                arg3++;
                D_00DB52B4--;
                D_00DB5298++;
                arg0 += 16;
                continue;
            }
            local_10o = 0;
            local_Ck = 0;
        }
        if (!D_00DB52A8 && !D_00DB52AC) {
            local_20p = D_009106E8;
        } else if (D_00DB52AC) {
            local_20p = (D_00DB52B0 >> 2) - local_8i & 7;
        } else if (D_00DB52B0 >> 2 & 1) {
            local_20p = D_009106E8;
        } else {
            if (!D_009106E8) {
                arg0 += local_38c;
                continue;
            }
            local_20p = 0;
        }
        local_28c = *arg3;
        local_4i = local_28c % 21 * 12;
        local_Ck += local_28c / 21 * 12;
        if (arg0 - D_00DB529C - D_00DB2644 + (D_00DAAB74[local_28c + local_10o] >> 5) + (D_00DAAB74[local_28c + local_10o] & 0x1f) > arg2) {
            arg0 = D_00DB529C + D_00DB2644 + 8;
            arg1 += 16;
            D_00DB52A0++;
        }
        if (!D_00DB52BC) {
            arg0 += D_00DAAB74[local_28c + local_10o] >> 5;
        }
        if (func_0066DC3B(1, D_00DB2630)) {
            local_18n = (float)local_4i * 0.00390625f;
            local_24p = (float)local_Ck * 0.00390625f;
            local_30e = 0.046875f;
            local_2Ce = local_30e;
            local_4Cj = (S_006E34CB_m4C *)D_00DB2630->f70;
            local_4Cj->f00 = (float)arg0;
            local_4Cj->f04 = (float)arg1;
            local_4Cj->f08 = arg4;
            local_4Cj->f0C = 0x3f800000;
            local_4Cj->f10 = -0x7f000001;
            local_4Cj->f14 = -0x1000000;
            local_4Cj->f18 = *(int *)&local_18n;
            local_4Cj->f1C = *(int *)&local_24p;
            local_50g = (S_006E34CB_m50 *)((int)D_00DB2630->f70 + 32);
            local_50g->f00 = (float)arg0;
            local_50g->f04 = (float)arg1 + 12.0f;
            local_50g->f08 = arg4;
            local_50g->f0C = 0x3f800000;
            local_50g->f10 = -0x7f000001;
            local_50g->f14 = -0x1000000;
            local_50g->f18 = *(int *)&local_18n;
            local_50g->f1C = local_24p + local_30e;
            local_54j = (S_006E34CB_m54 *)((int)D_00DB2630->f70 + 64);
            local_54j->f00 = (float)arg0 + 12.0f;
            local_54j->f04 = (float)arg1;
            local_54j->f08 = arg4;
            local_54j->f0C = 0x3f800000;
            local_54j->f10 = -0x7f000001;
            local_54j->f14 = -0x1000000;
            local_54j->f18 = local_18n + local_2Ce;
            local_54j->f1C = *(int *)&local_24p;
            local_58i = (S_006E34CB_m58 *)((int)D_00DB2630->f70 + 96);
            local_58i->f00 = (float)arg0 + 12.0f;
            local_58i->f04 = (float)arg1 + 12.0f;
            local_58i->f08 = arg4;
            local_58i->f0C = 0x3f800000;
            local_58i->f10 = -0x7f000001;
            local_58i->f14 = -0x1000000;
            local_58i->f18 = local_18n + local_2Ce;
            local_58i->f1C = local_24p + local_30e;
            *D_00DB2630->f78 = local_20p * 2;
            D_00DB2630->f7C = (S_00428FFC_mC *)(local_20p * 2);
            D_00DB52D4 = 1;
        }
        if (!D_00DB52BC) {
            arg0 += D_00DAAB74[local_28c + local_10o] & 0x1f;
        } else {
            arg0 += 13;
        }
        D_00DB52B4--;
        arg3++;
        D_00DB5298++;
    }
    return arg1;
}

/* @draft 0x006E3F2F ff7 func_006E3F2F */
void func_006E3F2F(int arg0, int arg1, int arg2, int arg3)
{
    if (!func_006C3DB2()) {
    } else {
        arg0 += D_00DB2644;
        arg1 += D_00DB2644;
        arg2 += D_00DB2648;
        func_006716A4(arg0, arg2, arg1 - arg0, 1, arg3, 0, 0, D_00DB25E4);
    }
}

/* @draft 0x006E3F8A ff7 func_006E3F8A */
void func_006E3F8A(S_006E3F8A_8 *arg0, int arg1, int arg2)
{
    if (!func_006C3DB2()) {
    } else {
        func_006716A4(arg0->f00 + D_00DB2644, arg0->f02 + D_00DB2648, arg0->f04, arg0->f06, arg1, 0, arg2, D_00DB25E4);
    }
}

/* @draft 0x006E3FDD ff7 func_006E3FDD */
void func_006E3FDD(P_00DC5CF8 *arg0, float arg1)
{
    int local_148m;
    int local_144m;
    int local_140m;
    int local_13Cp;
    int local_138m;
    int local_134n;
    int local_130n;
    int local_12C;
    int local_128n;
    int local_124n;
    int local_120;
    int local_11Co;
    int local_118k;
    int local_114;
    int local_110l;
    int local_10Cp;
    int local_108m;
    int local_104m;
    int local_100m;
    int local_FCc;
    int local_F8m;
    int local_F4m;
    int local_F0m;
    int local_ECp;
    int local_E8m;
    int local_E4n;
    int local_E0n;
    int local_DCa;
    int local_D8n;
    int local_D4n;
    int local_D0l;
    int local_CC;
    S_006E3FDD_mC8 *local_C8k;
    S_006E3FDD_mC4 *local_C4l;
    S_006E3FDD_mC0 *local_C0l;
    S_006E3FDD_mBC *local_BCp;
    S_006E3FDD_mB8 *local_B8;
    S_006E3FDD_mB4 *local_B4m;
    S_006E3FDD_mB0 *local_B0m;
    S_006E3FDD_mAC *local_ACp;
    S_006E3FDD_mA8 *local_A8m;
    S_006E3FDD_mA4 *local_A4j;
    S_006E3FDD_mA0 *local_A0j;
    S_006E3FDD_m9C *local_9Cc;
    S_006E3FDD_m98 *local_98p;
    S_006E3FDD_m94 *local_94p;
    S_006E3FDD_m90 *local_90a;
    S_006E3FDD_m8C *local_8C;
    S_006E3FDD_m88 *local_88a;
    S_006E3FDD_m84 *local_84a;
    S_006E3FDD_m80 *local_80b;
    S_006E3FDD_m7C *local_7Cb;
    S_006E3FDD_m78 *local_78;
    S_006E3FDD_m74 *local_74o;
    S_006E3FDD_m70 *local_70o;
    S_006E3FDD_m6C *local_6Cb;
    S_006E3FDD_m68 *local_68p;
    S_006E3FDD_m64 *local_64p;
    S_006E3FDD_m60 *local_60p;
    S_006E3FDD_m5C *local_5Cc;
    S_006E3FDD_m58 *local_58p;
    S_006E3FDD_m54 *local_54m;
    S_006E3FDD_m50 *local_50m;
    S_006E3FDD_m4C *local_4Cp;
    S_006E3FDD_m48 *local_48m;
    S_006E3FDD_m44 *local_44m;
    S_006E3FDD_m40 *local_40o;
    S_006E3FDD_m3C *local_3Cb;
    S_006E3FDD_m38 *local_38n;
    S_006E3FDD_m34 *local_34o;
    S_006E3FDD_m30 *local_30o;
    S_006E3FDD_m2C *local_2Co;
    float local_28l;
    float local_24l;
    float local_20;
    float local_1Co;
    int local_18m;
    int local_14m;
    int local_10m;
    int local_Cl;
    int local_8i;
    int local_4i;

    if (!func_006C3DB2()) {
    } else {
        local_4i = arg0->f00 + D_00DB2644;
        local_8i = arg0->f02 + D_00DB2648;
        if (arg0->f04 > 8 && func_0066DC3B(2, D_00DB25C0)) {
            local_1Co = 0.0f;
            local_20 = 0.875f;
            local_24l = 0.03125f;
            local_28l = 0.015625f;
            local_2Co = (S_006E3FDD_m2C *)D_00DB25C0->f70;
            local_2Co->f00 = (float)local_4i + 4.0f;
            local_2Co->f04 = (float)local_8i;
            local_2Co->f08 = *(int *)&arg1;
            local_2Co->f0C = 0x3f800000;
            local_2Co->f10 = -0x7f000001;
            local_2Co->f14 = -0x1000000;
            local_2Co->f18 = *(int *)&local_1Co;
            local_2Co->f1C = *(int *)&local_20;
            local_30o = (S_006E3FDD_m30 *)((int)D_00DB25C0->f70 + 32);
            local_30o->f00 = (float)local_4i + 4.0f;
            local_30o->f04 = (float)local_8i + 4.0f;
            local_30o->f08 = *(int *)&arg1;
            local_30o->f0C = 0x3f800000;
            local_30o->f10 = -0x7f000001;
            local_30o->f14 = -0x1000000;
            local_30o->f18 = *(int *)&local_1Co;
            local_30o->f1C = local_20 + local_28l;
            local_34o = (S_006E3FDD_m34 *)((int)D_00DB25C0->f70 + 64);
            local_34o->f00 = (float)local_4i + 4.0f + (float)(local_CC = arg0->f04) - 8.0f;
            local_34o->f04 = (float)local_8i;
            local_34o->f08 = *(int *)&arg1;
            local_34o->f0C = 0x3f800000;
            local_34o->f10 = -0x7f000001;
            local_34o->f14 = -0x1000000;
            local_34o->f18 = local_1Co + local_24l;
            local_34o->f1C = *(int *)&local_20;
            local_38n = (S_006E3FDD_m38 *)((int)D_00DB25C0->f70 + 96);
            local_38n->f00 = (float)local_4i + 4.0f + (float)(local_D0l = arg0->f04) - 8.0f;
            local_38n->f04 = (float)local_8i + 4.0f;
            local_38n->f08 = *(int *)&arg1;
            local_38n->f0C = 0x3f800000;
            local_38n->f10 = -0x7f000001;
            local_38n->f14 = -0x1000000;
            local_38n->f18 = local_1Co + local_24l;
            local_38n->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.0625f;
            local_20 = 0.921875f;
            local_24l = 0.03125f;
            local_28l = 0.015625f;
            local_3Cb = (S_006E3FDD_m3C *)D_00DB25C0->f70;
            local_3Cb->f00 = (float)local_4i + 4.0f;
            local_3Cb->f04 = (float)local_8i + (float)(local_D4n = arg0->f06) - 4.0f;
            local_3Cb->f08 = *(int *)&arg1;
            local_3Cb->f0C = 0x3f800000;
            local_3Cb->f10 = -0x7f000001;
            local_3Cb->f14 = -0x1000000;
            local_3Cb->f18 = *(int *)&local_1Co;
            local_3Cb->f1C = *(int *)&local_20;
            local_40o = (S_006E3FDD_m40 *)((int)D_00DB25C0->f70 + 32);
            local_40o->f00 = (float)local_4i + 4.0f;
            local_40o->f04 = (float)local_8i + (float)(local_D8n = arg0->f06) - 4.0f + 4.0f;
            local_40o->f08 = *(int *)&arg1;
            local_40o->f0C = 0x3f800000;
            local_40o->f10 = -0x7f000001;
            local_40o->f14 = -0x1000000;
            local_40o->f18 = *(int *)&local_1Co;
            local_40o->f1C = local_20 + local_28l;
            local_44m = (S_006E3FDD_m44 *)((int)D_00DB25C0->f70 + 64);
            local_44m->f00 = (float)local_4i + 4.0f + (float)(local_DCa = arg0->f04) - 8.0f;
            local_44m->f04 = (float)local_8i + (float)(local_E0n = arg0->f06) - 4.0f;
            local_44m->f08 = *(int *)&arg1;
            local_44m->f0C = 0x3f800000;
            local_44m->f10 = -0x7f000001;
            local_44m->f14 = -0x1000000;
            local_44m->f18 = local_1Co + local_24l;
            local_44m->f1C = *(int *)&local_20;
            local_48m = (S_006E3FDD_m48 *)((int)D_00DB25C0->f70 + 96);
            local_48m->f00 = (float)local_4i + 4.0f + (float)(local_E4n = arg0->f04) - 8.0f;
            local_48m->f04 = (float)local_8i + (float)(local_E8m = arg0->f06) - 4.0f + 4.0f;
            local_48m->f08 = *(int *)&arg1;
            local_48m->f0C = 0x3f800000;
            local_48m->f10 = -0x7f000001;
            local_48m->f14 = -0x1000000;
            local_48m->f18 = local_1Co + local_24l;
            local_48m->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f06 > 8 && func_0066DC3B(2, D_00DB25C0)) {
            local_1Co = 0.109375f;
            local_20 = 0.9375f;
            local_24l = 0.015625f;
            local_28l = 0.03125f;
            local_4Cp = (S_006E3FDD_m4C *)D_00DB25C0->f70;
            local_4Cp->f00 = (float)local_4i + (float)(local_ECp = arg0->f04) - 4.0f;
            local_4Cp->f04 = (float)local_8i + 4.0f;
            local_4Cp->f08 = *(int *)&arg1;
            local_4Cp->f0C = 0x3f800000;
            local_4Cp->f10 = -0x7f000001;
            local_4Cp->f14 = -0x1000000;
            local_4Cp->f18 = *(int *)&local_1Co;
            local_4Cp->f1C = *(int *)&local_20;
            local_50m = (S_006E3FDD_m50 *)((int)D_00DB25C0->f70 + 32);
            local_50m->f00 = (float)local_4i + (float)(local_F0m = arg0->f04) - 4.0f;
            local_50m->f04 = (float)local_8i + 4.0f + (float)(local_F4m = arg0->f06) - 8.0f;
            local_50m->f08 = *(int *)&arg1;
            local_50m->f0C = 0x3f800000;
            local_50m->f10 = -0x7f000001;
            local_50m->f14 = -0x1000000;
            local_50m->f18 = *(int *)&local_1Co;
            local_50m->f1C = local_20 + local_28l;
            local_54m = (S_006E3FDD_m54 *)((int)D_00DB25C0->f70 + 64);
            local_54m->f00 = (float)local_4i + (float)(local_F8m = arg0->f04) - 4.0f + 4.0f;
            local_54m->f04 = (float)local_8i + 4.0f;
            local_54m->f08 = *(int *)&arg1;
            local_54m->f0C = 0x3f800000;
            local_54m->f10 = -0x7f000001;
            local_54m->f14 = -0x1000000;
            local_54m->f18 = local_1Co + local_24l;
            local_54m->f1C = *(int *)&local_20;
            local_58p = (S_006E3FDD_m58 *)((int)D_00DB25C0->f70 + 96);
            local_58p->f00 = (float)local_4i + (float)(local_FCc = arg0->f04) - 4.0f + 4.0f;
            local_58p->f04 = (float)local_8i + 4.0f + (float)(local_100m = arg0->f06) - 8.0f;
            local_58p->f08 = *(int *)&arg1;
            local_58p->f0C = 0x3f800000;
            local_58p->f10 = -0x7f000001;
            local_58p->f14 = -0x1000000;
            local_58p->f18 = local_1Co + local_24l;
            local_58p->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.0f;
            local_20 = 0.921875f;
            local_24l = 0.015625f;
            local_28l = 0.03125f;
            local_5Cc = (S_006E3FDD_m5C *)D_00DB25C0->f70;
            local_5Cc->f00 = (float)local_4i;
            local_5Cc->f04 = (float)local_8i + 4.0f;
            local_5Cc->f08 = *(int *)&arg1;
            local_5Cc->f0C = 0x3f800000;
            local_5Cc->f10 = -0x7f000001;
            local_5Cc->f14 = -0x1000000;
            local_5Cc->f18 = *(int *)&local_1Co;
            local_5Cc->f1C = *(int *)&local_20;
            local_60p = (S_006E3FDD_m60 *)((int)D_00DB25C0->f70 + 32);
            local_60p->f00 = (float)local_4i;
            local_60p->f04 = (float)local_8i + 4.0f + (float)(local_104m = arg0->f06) - 8.0f;
            local_60p->f08 = *(int *)&arg1;
            local_60p->f0C = 0x3f800000;
            local_60p->f10 = -0x7f000001;
            local_60p->f14 = -0x1000000;
            local_60p->f18 = *(int *)&local_1Co;
            local_60p->f1C = local_20 + local_28l;
            local_64p = (S_006E3FDD_m64 *)((int)D_00DB25C0->f70 + 64);
            local_64p->f00 = (float)local_4i + 4.0f;
            local_64p->f04 = (float)local_8i + 4.0f;
            local_64p->f08 = *(int *)&arg1;
            local_64p->f0C = 0x3f800000;
            local_64p->f10 = -0x7f000001;
            local_64p->f14 = -0x1000000;
            local_64p->f18 = local_1Co + local_24l;
            local_64p->f1C = *(int *)&local_20;
            local_68p = (S_006E3FDD_m68 *)((int)D_00DB25C0->f70 + 96);
            local_68p->f00 = (float)local_4i + 4.0f;
            local_68p->f04 = (float)local_8i + 4.0f + (float)(local_108m = arg0->f06) - 8.0f;
            local_68p->f08 = *(int *)&arg1;
            local_68p->f0C = 0x3f800000;
            local_68p->f10 = -0x7f000001;
            local_68p->f14 = -0x1000000;
            local_68p->f18 = local_1Co + local_24l;
            local_68p->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (func_0066DC3B(4, D_00DB25C0)) {
            local_28l = 0.015625f;
            local_24l = local_28l;
            local_1Co = 0.0f;
            local_20 = 0.90625f;
            local_6Cb = (S_006E3FDD_m6C *)D_00DB25C0->f70;
            local_6Cb->f00 = (float)local_4i;
            local_6Cb->f04 = (float)local_8i;
            local_6Cb->f08 = *(int *)&arg1;
            local_6Cb->f0C = 0x3f800000;
            local_6Cb->f10 = -0x7f000001;
            local_6Cb->f14 = -0x1000000;
            local_6Cb->f18 = *(int *)&local_1Co;
            local_6Cb->f1C = *(int *)&local_20;
            local_70o = (S_006E3FDD_m70 *)((int)D_00DB25C0->f70 + 32);
            local_70o->f00 = (float)local_4i;
            local_70o->f04 = (float)local_8i + 4.0f;
            local_70o->f08 = *(int *)&arg1;
            local_70o->f0C = 0x3f800000;
            local_70o->f10 = -0x7f000001;
            local_70o->f14 = -0x1000000;
            local_70o->f18 = *(int *)&local_1Co;
            local_70o->f1C = local_20 + local_28l;
            local_74o = (S_006E3FDD_m74 *)((int)D_00DB25C0->f70 + 64);
            local_74o->f00 = (float)local_4i + 4.0f;
            local_74o->f04 = (float)local_8i;
            local_74o->f08 = *(int *)&arg1;
            local_74o->f0C = 0x3f800000;
            local_74o->f10 = -0x7f000001;
            local_74o->f14 = -0x1000000;
            local_74o->f18 = local_1Co + local_24l;
            local_74o->f1C = *(int *)&local_20;
            local_78 = (S_006E3FDD_m78 *)((int)D_00DB25C0->f70 + 96);
            local_78->f00 = (float)local_4i + 4.0f;
            local_78->f04 = (float)local_8i + 4.0f;
            local_78->f08 = *(int *)&arg1;
            local_78->f0C = 0x3f800000;
            local_78->f10 = -0x7f000001;
            local_78->f14 = -0x1000000;
            local_78->f18 = local_1Co + local_24l;
            local_78->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.046875f;
            local_7Cb = (S_006E3FDD_m7C *)D_00DB25C0->f70;
            local_7Cb->f00 = (float)local_4i + (float)(local_10Cp = arg0->f04) - 4.0f;
            local_7Cb->f04 = (float)local_8i;
            local_7Cb->f08 = *(int *)&arg1;
            local_7Cb->f0C = 0x3f800000;
            local_7Cb->f10 = -0x7f000001;
            local_7Cb->f14 = -0x1000000;
            local_7Cb->f18 = *(int *)&local_1Co;
            local_7Cb->f1C = *(int *)&local_20;
            local_80b = (S_006E3FDD_m80 *)((int)D_00DB25C0->f70 + 32);
            local_80b->f00 = (float)local_4i + (float)(local_110l = arg0->f04) - 4.0f;
            local_80b->f04 = (float)local_8i + 4.0f;
            local_80b->f08 = *(int *)&arg1;
            local_80b->f0C = 0x3f800000;
            local_80b->f10 = -0x7f000001;
            local_80b->f14 = -0x1000000;
            local_80b->f18 = *(int *)&local_1Co;
            local_80b->f1C = local_20 + local_28l;
            local_84a = (S_006E3FDD_m84 *)((int)D_00DB25C0->f70 + 64);
            local_84a->f00 = (float)local_4i + (float)(local_114 = arg0->f04) - 4.0f + 4.0f;
            local_84a->f04 = (float)local_8i;
            local_84a->f08 = *(int *)&arg1;
            local_84a->f0C = 0x3f800000;
            local_84a->f10 = -0x7f000001;
            local_84a->f14 = -0x1000000;
            local_84a->f18 = local_1Co + local_24l;
            local_84a->f1C = *(int *)&local_20;
            local_88a = (S_006E3FDD_m88 *)((int)D_00DB25C0->f70 + 96);
            local_88a->f00 = (float)local_4i + (float)(local_118k = arg0->f04) - 4.0f + 4.0f;
            local_88a->f04 = (float)local_8i + 4.0f;
            local_88a->f08 = *(int *)&arg1;
            local_88a->f0C = 0x3f800000;
            local_88a->f10 = -0x7f000001;
            local_88a->f14 = -0x1000000;
            local_88a->f18 = local_1Co + local_24l;
            local_88a->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.0625f;
            local_20 = 0.890625f;
            local_8C = (S_006E3FDD_m8C *)D_00DB25C0->f70;
            local_8C->f00 = (float)local_4i;
            local_8C->f04 = (float)local_8i + (float)(local_11Co = arg0->f06) - 4.0f;
            local_8C->f08 = *(int *)&arg1;
            local_8C->f0C = 0x3f800000;
            local_8C->f10 = -0x7f000001;
            local_8C->f14 = -0x1000000;
            local_8C->f18 = *(int *)&local_1Co;
            local_8C->f1C = *(int *)&local_20;
            local_90a = (S_006E3FDD_m90 *)((int)D_00DB25C0->f70 + 32);
            local_90a->f00 = (float)local_4i;
            local_90a->f04 = (float)local_8i + (float)(local_120 = arg0->f06) - 4.0f + 4.0f;
            local_90a->f08 = *(int *)&arg1;
            local_90a->f0C = 0x3f800000;
            local_90a->f10 = -0x7f000001;
            local_90a->f14 = -0x1000000;
            local_90a->f18 = *(int *)&local_1Co;
            local_90a->f1C = local_20 + local_28l;
            local_94p = (S_006E3FDD_m94 *)((int)D_00DB25C0->f70 + 64);
            local_94p->f00 = (float)local_4i + 4.0f;
            local_94p->f04 = (float)local_8i + (float)(local_124n = arg0->f06) - 4.0f;
            local_94p->f08 = *(int *)&arg1;
            local_94p->f0C = 0x3f800000;
            local_94p->f10 = -0x7f000001;
            local_94p->f14 = -0x1000000;
            local_94p->f18 = local_1Co + local_24l;
            local_94p->f1C = *(int *)&local_20;
            local_98p = (S_006E3FDD_m98 *)((int)D_00DB25C0->f70 + 96);
            local_98p->f00 = (float)local_4i + 4.0f;
            local_98p->f04 = (float)local_8i + (float)(local_128n = arg0->f06) - 4.0f + 4.0f;
            local_98p->f08 = *(int *)&arg1;
            local_98p->f0C = 0x3f800000;
            local_98p->f10 = -0x7f000001;
            local_98p->f14 = -0x1000000;
            local_98p->f18 = local_1Co + local_24l;
            local_98p->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.109375f;
            local_9Cc = (S_006E3FDD_m9C *)D_00DB25C0->f70;
            local_9Cc->f00 = (float)local_4i + (float)(local_12C = arg0->f04) - 4.0f;
            local_9Cc->f04 = (float)local_8i + (float)(local_130n = arg0->f06) - 4.0f;
            local_9Cc->f08 = *(int *)&arg1;
            local_9Cc->f0C = 0x3f800000;
            local_9Cc->f10 = -0x7f000001;
            local_9Cc->f14 = -0x1000000;
            local_9Cc->f18 = *(int *)&local_1Co;
            local_9Cc->f1C = *(int *)&local_20;
            local_A0j = (S_006E3FDD_mA0 *)((int)D_00DB25C0->f70 + 32);
            local_A0j->f00 = (float)local_4i + (float)(local_134n = arg0->f04) - 4.0f;
            local_A0j->f04 = (float)local_8i + (float)(local_138m = arg0->f06) - 4.0f + 4.0f;
            local_A0j->f08 = *(int *)&arg1;
            local_A0j->f0C = 0x3f800000;
            local_A0j->f10 = -0x7f000001;
            local_A0j->f14 = -0x1000000;
            local_A0j->f18 = *(int *)&local_1Co;
            local_A0j->f1C = local_20 + local_28l;
            local_A4j = (S_006E3FDD_mA4 *)((int)D_00DB25C0->f70 + 64);
            local_A4j->f00 = (float)local_4i + (float)(local_13Cp = arg0->f04) - 4.0f + 4.0f;
            local_A4j->f04 = (float)local_8i + (float)(local_140m = arg0->f06) - 4.0f;
            local_A4j->f08 = *(int *)&arg1;
            local_A4j->f0C = 0x3f800000;
            local_A4j->f10 = -0x7f000001;
            local_A4j->f14 = -0x1000000;
            local_A4j->f18 = local_1Co + local_24l;
            local_A4j->f1C = *(int *)&local_20;
            local_A8m = (S_006E3FDD_mA8 *)((int)D_00DB25C0->f70 + 96);
            local_A8m->f00 = (float)local_4i + (float)(local_144m = arg0->f04) - 4.0f + 4.0f;
            local_A8m->f04 = (float)local_8i + (float)(local_148m = arg0->f06) - 4.0f + 4.0f;
            local_A8m->f08 = *(int *)&arg1;
            local_A8m->f0C = 0x3f800000;
            local_A8m->f10 = -0x7f000001;
            local_A8m->f14 = -0x1000000;
            local_A8m->f18 = local_1Co + local_24l;
            local_A8m->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f04 > 6 && arg0->f06 > 6) {
            local_14m = local_4i + 3;
            local_18m = local_8i + 3;
            local_Cl = arg0->f04 - 6;
            local_10m = arg0->f06 - 6;
            if (D_00DB52C0) {
                if (func_0066DC3B(1, D_00DB25DC)) {
                    local_ACp = (S_006E3FDD_mAC *)D_00DB25DC->f70;
                    local_ACp->f00 = (float)local_14m;
                    local_ACp->f04 = (float)local_18m;
                    local_ACp->f08 = arg1 + 0.01f;
                    local_ACp->f0C = 0x3f800000;
                    local_ACp->f10 = D_00910688[0];
                    local_ACp->f14 = -0x1000000;
                    local_B0m = (S_006E3FDD_mB0 *)((int)D_00DB25DC->f70 + 32);
                    local_B0m->f00 = (float)local_14m;
                    local_B0m->f04 = (float)local_18m + (float)local_10m;
                    local_B0m->f08 = arg1 + 0.01f;
                    local_B0m->f0C = 0x3f800000;
                    local_B0m->f10 = D_0091068C;
                    local_B0m->f14 = -0x1000000;
                    local_B4m = (S_006E3FDD_mB4 *)((int)D_00DB25DC->f70 + 64);
                    local_B4m->f00 = (float)local_14m + (float)local_Cl;
                    local_B4m->f04 = (float)local_18m;
                    local_B4m->f08 = arg1 + 0.01f;
                    local_B4m->f0C = 0x3f800000;
                    local_B4m->f10 = D_00910690;
                    local_B4m->f14 = -0x1000000;
                    local_B8 = (S_006E3FDD_mB8 *)((int)D_00DB25DC->f70 + 96);
                    local_B8->f00 = (float)local_14m + (float)local_Cl;
                    local_B8->f04 = (float)local_18m + (float)local_10m;
                    local_B8->f08 = arg1 + 0.01f;
                    local_B8->f0C = 0x3f800000;
                    local_B8->f10 = D_00910694;
                    local_B8->f14 = -0x1000000;
                }
            } else {
                if (func_0066DC3B(1, D_00DB25D8)) {
                    local_BCp = (S_006E3FDD_mBC *)D_00DB25D8->f70;
                    local_BCp->f00 = (float)local_14m;
                    local_BCp->f04 = (float)local_18m;
                    local_BCp->f08 = arg1 + 0.01f;
                    local_BCp->f0C = 0x3f800000;
                    local_BCp->f10 = D_00910688[0];
                    local_BCp->f14 = -0x1000000;
                    local_C0l = (S_006E3FDD_mC0 *)((int)D_00DB25D8->f70 + 32);
                    local_C0l->f00 = (float)local_14m;
                    local_C0l->f04 = (float)local_18m + (float)local_10m;
                    local_C0l->f08 = arg1 + 0.01f;
                    local_C0l->f0C = 0x3f800000;
                    local_C0l->f10 = D_0091068C;
                    local_C0l->f14 = -0x1000000;
                    local_C4l = (S_006E3FDD_mC4 *)((int)D_00DB25D8->f70 + 64);
                    local_C4l->f00 = (float)local_14m + (float)local_Cl;
                    local_C4l->f04 = (float)local_18m;
                    local_C4l->f08 = arg1 + 0.01f;
                    local_C4l->f0C = 0x3f800000;
                    local_C4l->f10 = D_00910690;
                    local_C4l->f14 = -0x1000000;
                    local_C8k = (S_006E3FDD_mC8 *)((int)D_00DB25D8->f70 + 96);
                    local_C8k->f00 = (float)local_14m + (float)local_Cl;
                    local_C8k->f04 = (float)local_18m + (float)local_10m;
                    local_C8k->f08 = arg1 + 0.01f;
                    local_C8k->f0C = 0x3f800000;
                    local_C8k->f10 = D_00910694;
                    local_C8k->f14 = -0x1000000;
                }
            }
        }
    }
}

/* @draft 0x006E570A ff7 func_006E570A */
void func_006E570A(S_006E570A_8 *arg0, float arg1)
{
    int local_160m;
    int local_15Cp;
    int local_158l;
    int local_154m;
    int local_150m;
    int local_14Ca;
    int local_148n;
    int local_144n;
    int local_140n;
    int local_13Ca;
    int local_138k;
    int local_134k;
    int local_130k;
    int local_12Co;
    int local_128k;
    int local_124l;
    int local_120m;
    int local_11Cp;
    int local_118l;
    int local_114m;
    int local_110m;
    int local_10Cm;
    int local_108j;
    int local_104j;
    int local_100j;
    int local_FCp;
    int local_F8n;
    int local_F4n;
    int local_F0n;
    int local_ECa;
    int local_E8n;
    int local_E4k;
    S_006E570A_mE0 *local_E0k;
    S_006E570A_mDC *local_DCn;
    S_006E570A_mD8 *local_D8k;
    S_006E570A_mD4 *local_D4k;
    S_006E570A_mD0 *local_D0l;
    S_006E570A_mCC *local_CCp;
    S_006E570A_mC8 *local_C8l;
    S_006E570A_mC4 *local_C4;
    S_006E570A_mC0 *local_C0m;
    S_006E570A_mBC *local_BCp;
    S_006E570A_mB8 *local_B8j;
    S_006E570A_mB4 *local_B4j;
    S_006E570A_mB0 *local_B0j;
    S_006E570A_mAC *local_ACm;
    S_006E570A_mA8 *local_A8j;
    S_006E570A_mA4 *local_A4k;
    S_006E570A_mA0 *local_A0k;
    S_006E570A_m9C *local_9Cd;
    S_006E570A_m98 *local_98a;
    S_006E570A_m94 *local_94a;
    S_006E570A_m90 *local_90a;
    S_006E570A_m8C *local_8Ca;
    S_006E570A_m88 *local_88n;
    S_006E570A_m84 *local_84;
    S_006E570A_m80 *local_80o;
    S_006E570A_m7C *local_7Cb;
    S_006E570A_m78 *local_78o;
    S_006E570A_m74 *local_74p;
    S_006E570A_m70 *local_70p;
    S_006E570A_m6C *local_6Cc;
    S_006E570A_m68 *local_68p;
    S_006E570A_m64 *local_64m;
    S_006E570A_m60 *local_60m;
    S_006E570A_m5C *local_5Cp;
    S_006E570A_m58 *local_58m;
    S_006E570A_m54 *local_54m;
    S_006E570A_m50 *local_50m;
    S_006E570A_m4C *local_4Ca;
    S_006E570A_m48 *local_48n;
    S_006E570A_m44 *local_44n;
    float local_40o;
    float local_3Cb;
    float local_38k;
    float local_34l;
    int local_30l;
    int local_2Co;
    int local_28l;
    int local_24m;
    int local_20m;
    int local_1Cp;
    int local_18m;
    int local_14m;
    int local_10m[4];

    if (!func_006C3DB2()) {
    } else {
        for (local_28l = 0; local_28l < 4; local_28l++) {
            local_30l = local_28l * 3;
            func_006DCDF0((S_006DCDF0_8 *)((int)local_10m + local_28l * 4), D_00910698[local_30l], D_00910699[local_30l], D_0091069A[local_30l]);
        }
        local_14m = arg0->f00 + D_00DB2644;
        local_18m = arg0->f02 + D_00DB2648;
        if (arg0->f04 > 8 && func_0066DC3B(2, D_00DB25C0)) {
            local_34l = 0.0f;
            local_38k = 0.875f;
            local_3Cb = 0.03125f;
            local_40o = 0.015625f;
            local_44n = (S_006E570A_m44 *)D_00DB25C0->f70;
            local_44n->f00 = (float)local_14m + 4.0f;
            local_44n->f04 = (float)local_18m;
            local_44n->f08 = *(int *)&arg1;
            local_44n->f0C = 0x3f800000;
            local_44n->f10 = -0x7f000001;
            local_44n->f14 = -0x1000000;
            local_44n->f18 = *(int *)&local_34l;
            local_44n->f1C = *(int *)&local_38k;
            local_48n = (S_006E570A_m48 *)((int)D_00DB25C0->f70 + 32);
            local_48n->f00 = (float)local_14m + 4.0f;
            local_48n->f04 = (float)local_18m + 4.0f;
            local_48n->f08 = *(int *)&arg1;
            local_48n->f0C = 0x3f800000;
            local_48n->f10 = -0x7f000001;
            local_48n->f14 = -0x1000000;
            local_48n->f18 = *(int *)&local_34l;
            local_48n->f1C = local_38k + local_40o;
            local_4Ca = (S_006E570A_m4C *)((int)D_00DB25C0->f70 + 64);
            local_4Ca->f00 = (float)local_14m + 4.0f + (float)(local_E4k = arg0->f04) - 8.0f;
            local_4Ca->f04 = (float)local_18m;
            local_4Ca->f08 = *(int *)&arg1;
            local_4Ca->f0C = 0x3f800000;
            local_4Ca->f10 = -0x7f000001;
            local_4Ca->f14 = -0x1000000;
            local_4Ca->f18 = local_34l + local_3Cb;
            local_4Ca->f1C = *(int *)&local_38k;
            local_50m = (S_006E570A_m50 *)((int)D_00DB25C0->f70 + 96);
            local_50m->f00 = (float)local_14m + 4.0f + (float)(local_E8n = arg0->f04) - 8.0f;
            local_50m->f04 = (float)local_18m + 4.0f;
            local_50m->f08 = *(int *)&arg1;
            local_50m->f0C = 0x3f800000;
            local_50m->f10 = -0x7f000001;
            local_50m->f14 = -0x1000000;
            local_50m->f18 = local_34l + local_3Cb;
            local_50m->f1C = local_38k + local_40o;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_34l = 0.0625f;
            local_38k = 0.921875f;
            local_3Cb = 0.03125f;
            local_40o = 0.015625f;
            local_54m = (S_006E570A_m54 *)D_00DB25C0->f70;
            local_54m->f00 = (float)local_14m + 4.0f;
            local_54m->f04 = (float)local_18m + (float)(local_ECa = arg0->f06) - 4.0f;
            local_54m->f08 = *(int *)&arg1;
            local_54m->f0C = 0x3f800000;
            local_54m->f10 = -0x7f000001;
            local_54m->f14 = -0x1000000;
            local_54m->f18 = *(int *)&local_34l;
            local_54m->f1C = *(int *)&local_38k;
            local_58m = (S_006E570A_m58 *)((int)D_00DB25C0->f70 + 32);
            local_58m->f00 = (float)local_14m + 4.0f;
            local_58m->f04 = (float)local_18m + (float)(local_F0n = arg0->f06) - 4.0f + 4.0f;
            local_58m->f08 = *(int *)&arg1;
            local_58m->f0C = 0x3f800000;
            local_58m->f10 = -0x7f000001;
            local_58m->f14 = -0x1000000;
            local_58m->f18 = *(int *)&local_34l;
            local_58m->f1C = local_38k + local_40o;
            local_5Cp = (S_006E570A_m5C *)((int)D_00DB25C0->f70 + 64);
            local_5Cp->f00 = (float)local_14m + 4.0f + (float)(local_F4n = arg0->f04) - 8.0f;
            local_5Cp->f04 = (float)local_18m + (float)(local_F8n = arg0->f06) - 4.0f;
            local_5Cp->f08 = *(int *)&arg1;
            local_5Cp->f0C = 0x3f800000;
            local_5Cp->f10 = -0x7f000001;
            local_5Cp->f14 = -0x1000000;
            local_5Cp->f18 = local_34l + local_3Cb;
            local_5Cp->f1C = *(int *)&local_38k;
            local_60m = (S_006E570A_m60 *)((int)D_00DB25C0->f70 + 96);
            local_60m->f00 = (float)local_14m + 4.0f + (float)(local_FCp = arg0->f04) - 8.0f;
            local_60m->f04 = (float)local_18m + (float)(local_100j = arg0->f06) - 4.0f + 4.0f;
            local_60m->f08 = *(int *)&arg1;
            local_60m->f0C = 0x3f800000;
            local_60m->f10 = -0x7f000001;
            local_60m->f14 = -0x1000000;
            local_60m->f18 = local_34l + local_3Cb;
            local_60m->f1C = local_38k + local_40o;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f06 > 8 && func_0066DC3B(2, D_00DB25C0)) {
            local_34l = 0.109375f;
            local_38k = 0.9375f;
            local_3Cb = 0.015625f;
            local_40o = 0.03125f;
            local_64m = (S_006E570A_m64 *)D_00DB25C0->f70;
            local_64m->f00 = (float)local_14m + (float)(local_104j = arg0->f04) - 4.0f;
            local_64m->f04 = (float)local_18m + 4.0f;
            local_64m->f08 = *(int *)&arg1;
            local_64m->f0C = 0x3f800000;
            local_64m->f10 = -0x7f000001;
            local_64m->f14 = -0x1000000;
            local_64m->f18 = *(int *)&local_34l;
            local_64m->f1C = *(int *)&local_38k;
            local_68p = (S_006E570A_m68 *)((int)D_00DB25C0->f70 + 32);
            local_68p->f00 = (float)local_14m + (float)(local_108j = arg0->f04) - 4.0f;
            local_68p->f04 = (float)local_18m + 4.0f + (float)(local_10Cm = arg0->f06) - 8.0f;
            local_68p->f08 = *(int *)&arg1;
            local_68p->f0C = 0x3f800000;
            local_68p->f10 = -0x7f000001;
            local_68p->f14 = -0x1000000;
            local_68p->f18 = *(int *)&local_34l;
            local_68p->f1C = local_38k + local_40o;
            local_6Cc = (S_006E570A_m6C *)((int)D_00DB25C0->f70 + 64);
            local_6Cc->f00 = (float)local_14m + (float)(local_110m = arg0->f04) - 4.0f + 4.0f;
            local_6Cc->f04 = (float)local_18m + 4.0f;
            local_6Cc->f08 = *(int *)&arg1;
            local_6Cc->f0C = 0x3f800000;
            local_6Cc->f10 = -0x7f000001;
            local_6Cc->f14 = -0x1000000;
            local_6Cc->f18 = local_34l + local_3Cb;
            local_6Cc->f1C = *(int *)&local_38k;
            local_70p = (S_006E570A_m70 *)((int)D_00DB25C0->f70 + 96);
            local_70p->f00 = (float)local_14m + (float)(local_114m = arg0->f04) - 4.0f + 4.0f;
            local_70p->f04 = (float)local_18m + 4.0f + (float)(local_118l = arg0->f06) - 8.0f;
            local_70p->f08 = *(int *)&arg1;
            local_70p->f0C = 0x3f800000;
            local_70p->f10 = -0x7f000001;
            local_70p->f14 = -0x1000000;
            local_70p->f18 = local_34l + local_3Cb;
            local_70p->f1C = local_38k + local_40o;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_34l = 0.0f;
            local_38k = 0.921875f;
            local_3Cb = 0.015625f;
            local_40o = 0.03125f;
            local_74p = (S_006E570A_m74 *)D_00DB25C0->f70;
            local_74p->f00 = (float)local_14m;
            local_74p->f04 = (float)local_18m + 4.0f;
            local_74p->f08 = *(int *)&arg1;
            local_74p->f0C = 0x3f800000;
            local_74p->f10 = -0x7f000001;
            local_74p->f14 = -0x1000000;
            local_74p->f18 = *(int *)&local_34l;
            local_74p->f1C = *(int *)&local_38k;
            local_78o = (S_006E570A_m78 *)((int)D_00DB25C0->f70 + 32);
            local_78o->f00 = (float)local_14m;
            local_78o->f04 = (float)local_18m + 4.0f + (float)(local_11Cp = arg0->f06) - 8.0f;
            local_78o->f08 = *(int *)&arg1;
            local_78o->f0C = 0x3f800000;
            local_78o->f10 = -0x7f000001;
            local_78o->f14 = -0x1000000;
            local_78o->f18 = *(int *)&local_34l;
            local_78o->f1C = local_38k + local_40o;
            local_7Cb = (S_006E570A_m7C *)((int)D_00DB25C0->f70 + 64);
            local_7Cb->f00 = (float)local_14m + 4.0f;
            local_7Cb->f04 = (float)local_18m + 4.0f;
            local_7Cb->f08 = *(int *)&arg1;
            local_7Cb->f0C = 0x3f800000;
            local_7Cb->f10 = -0x7f000001;
            local_7Cb->f14 = -0x1000000;
            local_7Cb->f18 = local_34l + local_3Cb;
            local_7Cb->f1C = *(int *)&local_38k;
            local_80o = (S_006E570A_m80 *)((int)D_00DB25C0->f70 + 96);
            local_80o->f00 = (float)local_14m + 4.0f;
            local_80o->f04 = (float)local_18m + 4.0f + (float)(local_120m = arg0->f06) - 8.0f;
            local_80o->f08 = *(int *)&arg1;
            local_80o->f0C = 0x3f800000;
            local_80o->f10 = -0x7f000001;
            local_80o->f14 = -0x1000000;
            local_80o->f18 = local_34l + local_3Cb;
            local_80o->f1C = local_38k + local_40o;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (func_0066DC3B(4, D_00DB25C0)) {
            local_40o = 0.015625f;
            local_3Cb = local_40o;
            local_34l = 0.0f;
            local_38k = 0.90625f;
            local_84 = (S_006E570A_m84 *)D_00DB25C0->f70;
            local_84->f00 = (float)local_14m;
            local_84->f04 = (float)local_18m;
            local_84->f08 = *(int *)&arg1;
            local_84->f0C = 0x3f800000;
            local_84->f10 = -0x7f000001;
            local_84->f14 = -0x1000000;
            local_84->f18 = *(int *)&local_34l;
            local_84->f1C = *(int *)&local_38k;
            local_88n = (S_006E570A_m88 *)((int)D_00DB25C0->f70 + 32);
            local_88n->f00 = (float)local_14m;
            local_88n->f04 = (float)local_18m + 4.0f;
            local_88n->f08 = *(int *)&arg1;
            local_88n->f0C = 0x3f800000;
            local_88n->f10 = -0x7f000001;
            local_88n->f14 = -0x1000000;
            local_88n->f18 = *(int *)&local_34l;
            local_88n->f1C = local_38k + local_40o;
            local_8Ca = (S_006E570A_m8C *)((int)D_00DB25C0->f70 + 64);
            local_8Ca->f00 = (float)local_14m + 4.0f;
            local_8Ca->f04 = (float)local_18m;
            local_8Ca->f08 = *(int *)&arg1;
            local_8Ca->f0C = 0x3f800000;
            local_8Ca->f10 = -0x7f000001;
            local_8Ca->f14 = -0x1000000;
            local_8Ca->f18 = local_34l + local_3Cb;
            local_8Ca->f1C = *(int *)&local_38k;
            local_90a = (S_006E570A_m90 *)((int)D_00DB25C0->f70 + 96);
            local_90a->f00 = (float)local_14m + 4.0f;
            local_90a->f04 = (float)local_18m + 4.0f;
            local_90a->f08 = *(int *)&arg1;
            local_90a->f0C = 0x3f800000;
            local_90a->f10 = -0x7f000001;
            local_90a->f14 = -0x1000000;
            local_90a->f18 = local_34l + local_3Cb;
            local_90a->f1C = local_38k + local_40o;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_34l = 0.046875f;
            local_94a = (S_006E570A_m94 *)D_00DB25C0->f70;
            local_94a->f00 = (float)local_14m + (float)(local_124l = arg0->f04) - 4.0f;
            local_94a->f04 = (float)local_18m;
            local_94a->f08 = *(int *)&arg1;
            local_94a->f0C = 0x3f800000;
            local_94a->f10 = -0x7f000001;
            local_94a->f14 = -0x1000000;
            local_94a->f18 = *(int *)&local_34l;
            local_94a->f1C = *(int *)&local_38k;
            local_98a = (S_006E570A_m98 *)((int)D_00DB25C0->f70 + 32);
            local_98a->f00 = (float)local_14m + (float)(local_128k = arg0->f04) - 4.0f;
            local_98a->f04 = (float)local_18m + 4.0f;
            local_98a->f08 = *(int *)&arg1;
            local_98a->f0C = 0x3f800000;
            local_98a->f10 = -0x7f000001;
            local_98a->f14 = -0x1000000;
            local_98a->f18 = *(int *)&local_34l;
            local_98a->f1C = local_38k + local_40o;
            local_9Cd = (S_006E570A_m9C *)((int)D_00DB25C0->f70 + 64);
            local_9Cd->f00 = (float)local_14m + (float)(local_12Co = arg0->f04) - 4.0f + 4.0f;
            local_9Cd->f04 = (float)local_18m;
            local_9Cd->f08 = *(int *)&arg1;
            local_9Cd->f0C = 0x3f800000;
            local_9Cd->f10 = -0x7f000001;
            local_9Cd->f14 = -0x1000000;
            local_9Cd->f18 = local_34l + local_3Cb;
            local_9Cd->f1C = *(int *)&local_38k;
            local_A0k = (S_006E570A_mA0 *)((int)D_00DB25C0->f70 + 96);
            local_A0k->f00 = (float)local_14m + (float)(local_130k = arg0->f04) - 4.0f + 4.0f;
            local_A0k->f04 = (float)local_18m + 4.0f;
            local_A0k->f08 = *(int *)&arg1;
            local_A0k->f0C = 0x3f800000;
            local_A0k->f10 = -0x7f000001;
            local_A0k->f14 = -0x1000000;
            local_A0k->f18 = local_34l + local_3Cb;
            local_A0k->f1C = local_38k + local_40o;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_34l = 0.0625f;
            local_38k = 0.890625f;
            local_A4k = (S_006E570A_mA4 *)D_00DB25C0->f70;
            local_A4k->f00 = (float)local_14m;
            local_A4k->f04 = (float)local_18m + (float)(local_134k = arg0->f06) - 4.0f;
            local_A4k->f08 = *(int *)&arg1;
            local_A4k->f0C = 0x3f800000;
            local_A4k->f10 = -0x7f000001;
            local_A4k->f14 = -0x1000000;
            local_A4k->f18 = *(int *)&local_34l;
            local_A4k->f1C = *(int *)&local_38k;
            local_A8j = (S_006E570A_mA8 *)((int)D_00DB25C0->f70 + 32);
            local_A8j->f00 = (float)local_14m;
            local_A8j->f04 = (float)local_18m + (float)(local_138k = arg0->f06) - 4.0f + 4.0f;
            local_A8j->f08 = *(int *)&arg1;
            local_A8j->f0C = 0x3f800000;
            local_A8j->f10 = -0x7f000001;
            local_A8j->f14 = -0x1000000;
            local_A8j->f18 = *(int *)&local_34l;
            local_A8j->f1C = local_38k + local_40o;
            local_ACm = (S_006E570A_mAC *)((int)D_00DB25C0->f70 + 64);
            local_ACm->f00 = (float)local_14m + 4.0f;
            local_ACm->f04 = (float)local_18m + (float)(local_13Ca = arg0->f06) - 4.0f;
            local_ACm->f08 = *(int *)&arg1;
            local_ACm->f0C = 0x3f800000;
            local_ACm->f10 = -0x7f000001;
            local_ACm->f14 = -0x1000000;
            local_ACm->f18 = local_34l + local_3Cb;
            local_ACm->f1C = *(int *)&local_38k;
            local_B0j = (S_006E570A_mB0 *)((int)D_00DB25C0->f70 + 96);
            local_B0j->f00 = (float)local_14m + 4.0f;
            local_B0j->f04 = (float)local_18m + (float)(local_140n = arg0->f06) - 4.0f + 4.0f;
            local_B0j->f08 = *(int *)&arg1;
            local_B0j->f0C = 0x3f800000;
            local_B0j->f10 = -0x7f000001;
            local_B0j->f14 = -0x1000000;
            local_B0j->f18 = local_34l + local_3Cb;
            local_B0j->f1C = local_38k + local_40o;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_34l = 0.109375f;
            local_B4j = (S_006E570A_mB4 *)D_00DB25C0->f70;
            local_B4j->f00 = (float)local_14m + (float)(local_144n = arg0->f04) - 4.0f;
            local_B4j->f04 = (float)local_18m + (float)(local_148n = arg0->f06) - 4.0f;
            local_B4j->f08 = *(int *)&arg1;
            local_B4j->f0C = 0x3f800000;
            local_B4j->f10 = -0x7f000001;
            local_B4j->f14 = -0x1000000;
            local_B4j->f18 = *(int *)&local_34l;
            local_B4j->f1C = *(int *)&local_38k;
            local_B8j = (S_006E570A_mB8 *)((int)D_00DB25C0->f70 + 32);
            local_B8j->f00 = (float)local_14m + (float)(local_14Ca = arg0->f04) - 4.0f;
            local_B8j->f04 = (float)local_18m + (float)(local_150m = arg0->f06) - 4.0f + 4.0f;
            local_B8j->f08 = *(int *)&arg1;
            local_B8j->f0C = 0x3f800000;
            local_B8j->f10 = -0x7f000001;
            local_B8j->f14 = -0x1000000;
            local_B8j->f18 = *(int *)&local_34l;
            local_B8j->f1C = local_38k + local_40o;
            local_BCp = (S_006E570A_mBC *)((int)D_00DB25C0->f70 + 64);
            local_BCp->f00 = (float)local_14m + (float)(local_154m = arg0->f04) - 4.0f + 4.0f;
            local_BCp->f04 = (float)local_18m + (float)(local_158l = arg0->f06) - 4.0f;
            local_BCp->f08 = *(int *)&arg1;
            local_BCp->f0C = 0x3f800000;
            local_BCp->f10 = -0x7f000001;
            local_BCp->f14 = -0x1000000;
            local_BCp->f18 = local_34l + local_3Cb;
            local_BCp->f1C = *(int *)&local_38k;
            local_C0m = (S_006E570A_mC0 *)((int)D_00DB25C0->f70 + 96);
            local_C0m->f00 = (float)local_14m + (float)(local_15Cp = arg0->f04) - 4.0f + 4.0f;
            local_C0m->f04 = (float)local_18m + (float)(local_160m = arg0->f06) - 4.0f + 4.0f;
            local_C0m->f08 = *(int *)&arg1;
            local_C0m->f0C = 0x3f800000;
            local_C0m->f10 = -0x7f000001;
            local_C0m->f14 = -0x1000000;
            local_C0m->f18 = local_34l + local_3Cb;
            local_C0m->f1C = local_38k + local_40o;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f04 > 6 && arg0->f06 > 6) {
            local_24m = local_14m + 3;
            local_2Co = local_18m + 3;
            local_1Cp = arg0->f04 - 6;
            local_20m = arg0->f06 - 6;
            if (D_00DB52C0) {
                if (func_0066DC3B(1, D_00DB25DC)) {
                    local_C4 = (S_006E570A_mC4 *)D_00DB25DC->f70;
                    local_C4->f00 = (float)local_24m;
                    local_C4->f04 = (float)local_2Co;
                    local_C4->f08 = arg1 + 1e-06f;
                    local_C4->f0C = 0x3f800000;
                    local_C4->f10 = D_00910688[0];
                    local_C4->f14 = -0x1000000;
                    local_C8l = (S_006E570A_mC8 *)((int)D_00DB25DC->f70 + 32);
                    local_C8l->f00 = (float)local_24m;
                    local_C8l->f04 = (float)local_2Co + (float)local_20m;
                    local_C8l->f08 = arg1 + 1e-06f;
                    local_C8l->f0C = 0x3f800000;
                    local_C8l->f10 = D_0091068C;
                    local_C8l->f14 = -0x1000000;
                    local_CCp = (S_006E570A_mCC *)((int)D_00DB25DC->f70 + 64);
                    local_CCp->f00 = (float)local_24m + (float)local_1Cp;
                    local_CCp->f04 = (float)local_2Co;
                    local_CCp->f08 = arg1 + 1e-06f;
                    local_CCp->f0C = 0x3f800000;
                    local_CCp->f10 = D_00910690;
                    local_CCp->f14 = -0x1000000;
                    local_D0l = (S_006E570A_mD0 *)((int)D_00DB25DC->f70 + 96);
                    local_D0l->f00 = (float)local_24m + (float)local_1Cp;
                    local_D0l->f04 = (float)local_2Co + (float)local_20m;
                    local_D0l->f08 = arg1 + 1e-06f;
                    local_D0l->f0C = 0x3f800000;
                    local_D0l->f10 = D_00910694;
                    local_D0l->f14 = -0x1000000;
                }
                D_00DB52C4 = 1;
            } else {
                if (func_0066DC3B(1, D_00DB25D8)) {
                    local_D4k = (S_006E570A_mD4 *)D_00DB25D8->f70;
                    local_D4k->f00 = (float)local_24m;
                    local_D4k->f04 = (float)local_2Co;
                    local_D4k->f08 = arg1 + 1e-06f;
                    local_D4k->f0C = 0x3f800000;
                    local_D4k->f10 = D_00910688[0];
                    local_D4k->f14 = -0x1000000;
                    local_D8k = (S_006E570A_mD8 *)((int)D_00DB25D8->f70 + 32);
                    local_D8k->f00 = (float)local_24m;
                    local_D8k->f04 = (float)local_2Co + (float)local_20m;
                    local_D8k->f08 = arg1 + 1e-06f;
                    local_D8k->f0C = 0x3f800000;
                    local_D8k->f10 = D_0091068C;
                    local_D8k->f14 = -0x1000000;
                    local_DCn = (S_006E570A_mDC *)((int)D_00DB25D8->f70 + 64);
                    local_DCn->f00 = (float)local_24m + (float)local_1Cp;
                    local_DCn->f04 = (float)local_2Co;
                    local_DCn->f08 = arg1 + 1e-06f;
                    local_DCn->f0C = 0x3f800000;
                    local_DCn->f10 = D_00910690;
                    local_DCn->f14 = -0x1000000;
                    local_E0k = (S_006E570A_mE0 *)((int)D_00DB25D8->f70 + 96);
                    local_E0k->f00 = (float)local_24m + (float)local_1Cp;
                    local_E0k->f04 = (float)local_2Co + (float)local_20m;
                    local_E0k->f08 = arg1 + 1e-06f;
                    local_E0k->f0C = 0x3f800000;
                    local_E0k->f10 = D_00910694;
                    local_E0k->f14 = -0x1000000;
                }
                D_00DB52C8 = 1;
            }
        }
    }
}

/* @draft 0x006E6F3D ff7 func_006E6F3D */
void func_006E6F3D(int arg0, int arg1, int arg2)
{
    S_006E6F3D_m30 *local_30k;
    S_006E6F3D_m2C *local_2Ck;
    S_006E6F3D_m28 *local_28i;
    S_006E6F3D_m24 *local_24g;
    S_006E6F3D_m20 *local_20d;
    S_006E6F3D_m1C *local_1Ch;
    S_006E6F3D_m18 *local_18c;
    S_006E6F3D_m14 *local_14p;
    float local_10a;
    float local_Cj;
    float local_8h;
    float local_4i;

    if (!func_006C3DB2()) {
    } else {
        arg0 += D_00DB2644;
        arg1 += D_00DB2648;
        if (func_0066DC3B(1, D_00DB2634)) {
            local_4i = 0.875f;
            local_8h = 0.03125f;
            local_Cj = 0.09375f;
            local_10a = 0.05078125f;
            local_14p = (S_006E6F3D_m14 *)D_00DB2634->f70;
            local_14p->f00 = (float)arg0;
            local_14p->f04 = (float)arg1;
            local_14p->f08 = arg2;
            local_14p->f0C = 0x3f800000;
            local_14p->f10 = -0x7f000001;
            local_14p->f14 = -0x1000000;
            local_14p->f18 = *(int *)&local_4i;
            local_14p->f1C = *(int *)&local_8h;
            local_18c = (S_006E6F3D_m18 *)((int)D_00DB2634->f70 + 32);
            local_18c->f00 = (float)arg0;
            local_18c->f04 = (float)arg1 + 13.0f;
            local_18c->f08 = arg2;
            local_18c->f0C = 0x3f800000;
            local_18c->f10 = -0x7f000001;
            local_18c->f14 = -0x1000000;
            local_18c->f18 = *(int *)&local_4i;
            local_18c->f1C = local_8h + local_10a;
            local_1Ch = (S_006E6F3D_m1C *)((int)D_00DB2634->f70 + 64);
            local_1Ch->f00 = (float)arg0 + 24.0f;
            local_1Ch->f04 = (float)arg1;
            local_1Ch->f08 = arg2;
            local_1Ch->f0C = 0x3f800000;
            local_1Ch->f10 = -0x7f000001;
            local_1Ch->f14 = -0x1000000;
            local_1Ch->f18 = local_4i + local_Cj;
            local_1Ch->f1C = *(int *)&local_8h;
            local_20d = (S_006E6F3D_m20 *)((int)D_00DB2634->f70 + 96);
            local_20d->f00 = (float)arg0 + 24.0f;
            local_20d->f04 = (float)arg1 + 13.0f;
            local_20d->f08 = arg2;
            local_20d->f0C = 0x3f800000;
            local_20d->f10 = -0x7f000001;
            local_20d->f14 = -0x1000000;
            local_20d->f18 = local_4i + local_Cj;
            local_20d->f1C = local_8h + local_10a;
            *D_00DB2634->f78 = 1;
            D_00DB2634->f7C = (S_00428FFC_mC *)1;
        }
        if (func_0066DC3B(1, D_00DB2638)) {
            local_4i = 0.1015625f;
            local_8h = 0.296875f;
            local_Cj = 0.09375f;
            local_10a = 0.015625f;
            local_24g = (S_006E6F3D_m24 *)D_00DB2638->f70;
            local_24g->f00 = (float)arg0;
            local_24g->f04 = (float)arg1 + 12.0f;
            local_24g->f08 = arg2;
            local_24g->f0C = 0x3f800000;
            local_24g->f10 = -0x7f000001;
            local_24g->f14 = -0x1000000;
            local_24g->f18 = *(int *)&local_4i;
            local_24g->f1C = *(int *)&local_8h;
            local_28i = (S_006E6F3D_m28 *)((int)D_00DB2638->f70 + 32);
            local_28i->f00 = (float)arg0;
            local_28i->f04 = (float)arg1 + 12.0f + 4.0f;
            local_28i->f08 = arg2;
            local_28i->f0C = 0x3f800000;
            local_28i->f10 = -0x7f000001;
            local_28i->f14 = -0x1000000;
            local_28i->f18 = *(int *)&local_4i;
            local_28i->f1C = local_8h + local_10a;
            local_2Ck = (S_006E6F3D_m2C *)((int)D_00DB2638->f70 + 64);
            local_2Ck->f00 = (float)arg0 + 24.0f;
            local_2Ck->f04 = (float)arg1 + 12.0f;
            local_2Ck->f08 = arg2;
            local_2Ck->f0C = 0x3f800000;
            local_2Ck->f10 = -0x7f000001;
            local_2Ck->f14 = -0x1000000;
            local_2Ck->f18 = local_4i + local_Cj;
            local_2Ck->f1C = *(int *)&local_8h;
            local_30k = (S_006E6F3D_m30 *)((int)D_00DB2638->f70 + 96);
            local_30k->f00 = (float)arg0 + 24.0f;
            local_30k->f04 = (float)arg1 + 12.0f + 4.0f;
            local_30k->f08 = arg2;
            local_30k->f0C = 0x3f800000;
            local_30k->f10 = -0x7f000001;
            local_30k->f14 = -0x1000000;
            local_30k->f18 = local_4i + local_Cj;
            local_30k->f1C = local_8h + local_10a;
            *D_00DB2638->f78 = 1;
            D_00DB2638->f7C = (S_00428FFC_mC *)1;
            D_00DB52C4 = 1;
        }
    }
}

/* WHAT IT DOES: Draws a time in seconds as minutes and seconds in a window, on the 320 by 240 screen.
 * HOW: Draws the colon first, one of two pictures by the lowest bit of the time, so it blinks. Then takes
 *      the four digits with the divisors 600, 60, 10 and 1 and writes four vertices for each. The time
 *      stops at 5999 (99:59). While D_00DB52E8 is set, the place it covers is given to func_006EAD51.
 * Entry: x, y, the time in seconds. Exit: nothing; the vertices are added to the list of the texture. */
/* @implements 0x006E7331 ff7 func_006E7331 */
void func_006E7331(int arg0, int arg1, int arg2)
{
    int local_48i;
    int local_44j;
    S_006E7331_m40 *local_40h;
    S_006E7331_m3C *local_3Cl;
    S_006E7331_m38 *local_38e;
    S_006E7331_m34 *local_34g;
    S_006E7331_m30 *local_30d;
    S_006E7331_m2C *local_2Ch;
    S_006E7331_m28 *local_28e;
    S_006E7331_m24 *local_24b;
    float local_20c;
    float local_1Cc;
    int local_18a;
    float local_14n;
    float local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    arg0 += D_00DB2644;
    arg1 += D_00DB2648;
    local_4i = arg0;
    local_Ck = arg1;
    if (func_0066DC3B(5, D_00DB2634)) {
        local_10o = arg2 & 1 ? 0.65625f : 0.625f;
        local_14n = 0.3125f;
        local_1Cc = 0.03125f;
        local_20c = 0.08203125f;
        local_24b = (S_006E7331_m24 *)D_00DB2634->f70;
        local_24b->f00 = (float)arg0 + 32.0f;
        local_24b->f04 = (float)arg1;
        local_24b->f08 = 0x3749539c;
        local_24b->f0C = 0x3f800000;
        local_24b->f10 = -0x7f000001;
        local_24b->f14 = -0x1000000;
        local_24b->f18 = *(int *)&local_10o;
        local_24b->f1C = *(int *)&local_14n;
        local_28e = (S_006E7331_m28 *)((int)D_00DB2634->f70 + 32);
        local_28e->f00 = (float)arg0 + 32.0f;
        local_28e->f04 = (float)arg1 + 21.0f;
        local_28e->f08 = 0x3749539c;
        local_28e->f0C = 0x3f800000;
        local_28e->f10 = -0x7f000001;
        local_28e->f14 = -0x1000000;
        local_28e->f18 = *(int *)&local_10o;
        local_28e->f1C = local_14n + local_20c;
        local_2Ch = (S_006E7331_m2C *)((int)D_00DB2634->f70 + 64);
        local_2Ch->f00 = (float)arg0 + 32.0f + 8.0f;
        local_2Ch->f04 = (float)arg1;
        local_2Ch->f08 = 0x3749539c;
        local_2Ch->f0C = 0x3f800000;
        local_2Ch->f10 = -0x7f000001;
        local_2Ch->f14 = -0x1000000;
        local_2Ch->f18 = local_10o + local_1Cc;
        local_2Ch->f1C = *(int *)&local_14n;
        local_30d = (S_006E7331_m30 *)((int)D_00DB2634->f70 + 96);
        local_30d->f00 = (float)arg0 + 32.0f + 8.0f;
        local_30d->f04 = (float)arg1 + 21.0f;
        local_30d->f08 = 0x3749539c;
        local_30d->f0C = 0x3f800000;
        local_30d->f10 = -0x7f000001;
        local_30d->f14 = -0x1000000;
        local_30d->f18 = local_10o + local_1Cc;
        local_30d->f1C = local_14n + local_20c;
        *D_00DB2634->f78 = 12;
        D_00DB2634->f7C = (S_00428FFC_mC *)12;
        *(int *)((char *)D_00DB2634 + 112) += (int)D_00DB2634->f40;
        D_00DB2634->f78++;
        if (arg2 > 0x176f) {
            arg2 = 0x176f;
        }
        for (local_8i = 0; local_8i < 4; local_8i++) {
            local_18a = arg2 / D_009106B8[local_8i];
            local_10o = (float)(local_18a % 5 * 16 + 176) * 0.00390625f;
            local_14n = local_18a > 4 ? 0.40625f : 0.3125f;
            local_1Cc = 0.0625f;
            local_34g = (S_006E7331_m34 *)D_00DB2634->f70;
            local_34g->f00 = (float)arg0;
            local_34g->f04 = (float)arg1;
            local_34g->f08 = 0x3749539c;
            local_34g->f0C = 0x3f800000;
            local_34g->f10 = -0x7f000001;
            local_34g->f14 = -0x1000000;
            local_34g->f18 = *(int *)&local_10o;
            local_34g->f1C = *(int *)&local_14n;
            local_38e = (S_006E7331_m38 *)((int)D_00DB2634->f70 + 32);
            local_38e->f00 = (float)arg0;
            local_38e->f04 = (float)arg1 + 21.0f;
            local_38e->f08 = 0x3749539c;
            local_38e->f0C = 0x3f800000;
            local_38e->f10 = -0x7f000001;
            local_38e->f14 = -0x1000000;
            local_38e->f18 = *(int *)&local_10o;
            local_38e->f1C = local_14n + local_20c;
            local_3Cl = (S_006E7331_m3C *)((int)D_00DB2634->f70 + 64);
            local_3Cl->f00 = (float)arg0 + 16.0f;
            local_3Cl->f04 = (float)arg1;
            local_3Cl->f08 = 0x3749539c;
            local_3Cl->f0C = 0x3f800000;
            local_3Cl->f10 = -0x7f000001;
            local_3Cl->f14 = -0x1000000;
            local_3Cl->f18 = local_10o + local_1Cc;
            local_3Cl->f1C = *(int *)&local_14n;
            local_40h = (S_006E7331_m40 *)((int)D_00DB2634->f70 + 96);
            local_40h->f00 = (float)arg0 + 16.0f;
            local_40h->f04 = (float)arg1 + 21.0f;
            local_40h->f08 = 0x3749539c;
            local_40h->f0C = 0x3f800000;
            local_40h->f10 = -0x7f000001;
            local_40h->f14 = -0x1000000;
            local_40h->f18 = local_10o + local_1Cc;
            local_40h->f1C = local_14n + local_20c;
            *D_00DB2634->f78 = 12;
            D_00DB2634->f7C = (S_00428FFC_mC *)12;
            *(int *)((char *)D_00DB2634 + 112) += (int)D_00DB2634->f40;
            D_00DB2634->f78++;
            if (local_8i == 1) {
                arg0 += 8;
            }
            arg2 %= D_009106B8[local_8i];
            arg0 += 16;
        }
    }
    if (D_00DB52E8) {
        local_44j = 72;
        local_48i = 21;
        func_006EAD51(local_4i, local_Ck, local_44j, local_48i);
        D_00DB52D8 = 1;
    }
}

/* WHAT IT DOES: Draws a number of up to eight digits in a window, on the 320 by 240 screen.
 * HOW: Takes the digits from the left with a table of the powers of ten and draws those of the wanted
 *      count, zeros too, 16 pixels apart. Each is four vertices.
 * Entry: x, y, number, how many digits; the last parameter is not used. Exit: nothing. */
/* @implements 0x006E784B ff7 func_006E784B */
void func_006E784B(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    S_006E784B_m28 *local_28k;
    S_006E784B_m24 *local_24i;
    S_006E784B_m20 *local_20f;
    S_006E784B_m1C *local_1Cg;
    float local_18e;
    float local_14c;
    int local_10a;
    float local_Ci;
    float local_8h;
    int local_4i;

    arg0 += D_00DB2644;
    arg1 += D_00DB2648;
    for (local_4i = 0; local_4i < 8; local_4i++) {
        local_10a = arg2 / D_009106C8[local_4i];
        if (8 - local_4i <= arg3) {
            if (func_0066DC3B(1, D_00DB2634)) {
                local_8h = (float)(local_10a % 5 * 16 + 176) * 0.00390625f;
                local_Ci = local_10a > 4 ? 0.40625f : 0.3125f;
                local_14c = 0.0625f;
                local_18e = 0.08203125f;
                local_1Cg = (S_006E784B_m1C *)D_00DB2634->f70;
                local_1Cg->f00 = (float)arg0;
                local_1Cg->f04 = (float)arg1;
                local_1Cg->f08 = 0x3727c5ac;
                local_1Cg->f0C = 0x3f800000;
                local_1Cg->f10 = -0x7f000001;
                local_1Cg->f14 = -0x1000000;
                local_1Cg->f18 = *(int *)&local_8h;
                local_1Cg->f1C = *(int *)&local_Ci;
                local_20f = (S_006E784B_m20 *)((int)D_00DB2634->f70 + 32);
                local_20f->f00 = (float)arg0;
                local_20f->f04 = (float)arg1 + 21.0f;
                local_20f->f08 = 0x3727c5ac;
                local_20f->f0C = 0x3f800000;
                local_20f->f10 = -0x7f000001;
                local_20f->f14 = -0x1000000;
                local_20f->f18 = *(int *)&local_8h;
                local_20f->f1C = local_Ci + local_18e;
                local_24i = (S_006E784B_m24 *)((int)D_00DB2634->f70 + 64);
                local_24i->f00 = (float)arg0 + 16.0f;
                local_24i->f04 = (float)arg1;
                local_24i->f08 = 0x3727c5ac;
                local_24i->f0C = 0x3f800000;
                local_24i->f10 = -0x7f000001;
                local_24i->f14 = -0x1000000;
                local_24i->f18 = local_8h + local_14c;
                local_24i->f1C = *(int *)&local_Ci;
                local_28k = (S_006E784B_m28 *)((int)D_00DB2634->f70 + 96);
                local_28k->f00 = (float)arg0 + 16.0f;
                local_28k->f04 = (float)arg1 + 21.0f;
                local_28k->f08 = 0x3727c5ac;
                local_28k->f0C = 0x3f800000;
                local_28k->f10 = -0x7f000001;
                local_28k->f14 = -0x1000000;
                local_28k->f18 = local_8h + local_14c;
                local_28k->f1C = local_Ci + local_18e;
                *D_00DB2634->f78 = 12;
                D_00DB2634->f7C = (S_00428FFC_mC *)12;
                *(int *)((char *)D_00DB2634 + 112) += (int)D_00DB2634->f40;
                D_00DB2634->f78++;
            }
            arg0 += 16;
        }
        arg2 %= D_009106C8[local_4i];
    }
}

/* @draft 0x006E7AFE ff7 func_006E7AFE */
void func_006E7AFE(int arg0)
{
    func_006C3DBC(1);
    if (!arg0) {
        D_00DB2644 = 0;
        D_00DB2648 = 0;
        D_00DB264C = 320;
        D_00DB2650 = 240;
        D_00DB28F4 = 1;
    } else if (arg0 == 1) {
        D_00DB2644 = 160;
        D_00DB2648 = 120;
        D_00DB264C = 320;
        D_00DB2650 = 240;
        D_00DB28F4 = 1;
    } else {
        D_00DB2644 = 0;
        D_00DB2648 = 0;
        D_00DB264C = 640;
        D_00DB2650 = 480;
        D_00DB28F4 = 0;
    }
}

/* @draft 0x006E7BB3 ff7 func_006E7BB3 */
void func_006E7BB3(int arg0)
{
    D_00DB52DC = arg0;
}

/* @draft 0x006E7BC0 ff7 func_006E7BC0 */
void func_006E7BC0(S_006E7BC0_8 *arg0, int arg1)
{
    int local_240l;
    int local_23Co;
    int local_238l;
    int local_234l;
    int local_230l;
    int local_22Cp;
    int local_228l;
    int local_224l;
    int local_220m;
    int local_21Ca;
    int local_218m;
    int local_214n;
    int local_210n;
    int local_20Ca;
    int local_208n;
    int local_204n;
    int local_200n;
    int local_1FCh;
    int local_1F8b;
    int local_1F4b;
    int local_1F0c;
    int local_1EC;
    int local_1E8b;
    int local_1E4c;
    int local_1E0c;
    int local_1DCf;
    int local_1D8c;
    int local_1D4d;
    int local_1D0d;
    int local_1CCg;
    int local_1C8d;
    int local_1C4d;
    int local_1C0d;
    int local_1BCg;
    int local_1B8d;
    int local_1B4d;
    int local_1B0b;
    int local_1ACe;
    int local_1A8a;
    int local_1A4b;
    int local_1A0b;
    int local_19Ck;
    int local_198g;
    int local_194h;
    int local_190h;
    int local_18Cl;
    int local_188i;
    int local_184i;
    int local_180i;
    int local_17Cl;
    int local_178i;
    int local_174i;
    int local_170i;
    int local_16Cm;
    int local_168f;
    int local_164f;
    int local_160g;
    int local_15Cj;
    int local_158f;
    int local_154g;
    int local_150;
    int local_14Cj;
    int local_148g;
    int local_144h;
    int local_140h;
    int local_13Ck;
    int local_138h;
    int local_134h;
    int local_130h;
    int local_12Cl;
    int local_128h;
    int local_124h;
    int local_120f;
    int local_11Ci;
    int local_118e;
    int local_114f;
    int local_110f;
    int local_10Ci;
    int local_108f;
    int local_104f;
    int local_100f;
    int local_FCm;
    int local_F8j;
    int local_F4j;
    int local_F0j;
    int local_ECm;
    int local_E8j;
    int local_E4j;
    int local_E0j;
    int local_DCm;
    int local_D8g;
    int local_D4g;
    int local_D0h;
    int local_CCk;
    int local_C8g;
    int local_C4h;
    S_006E7BC0_mC0 *local_C0h;
    S_006E7BC0_mBC *local_BCk;
    S_006E7BC0_mB8 *local_B8h;
    S_006E7BC0_mB4 *local_B4i;
    S_006E7BC0_mB0 *local_B0i;
    S_006E7BC0_mAC *local_ACl;
    S_006E7BC0_mA8 *local_A8i;
    S_006E7BC0_mA4 *local_A4i;
    S_006E7BC0_mA0 *local_A0;
    S_006E7BC0_m9C *local_9Cb;
    S_006E7BC0_m98 *local_98o;
    S_006E7BC0_m94 *local_94o;
    S_006E7BC0_m90 *local_90l;
    S_006E7BC0_m8C *local_8Co;
    S_006E7BC0_m88 *local_88l;
    S_006E7BC0_m84 *local_84l;
    S_006E7BC0_m80 *local_80m;
    S_006E7BC0_m7C *local_7Cp;
    S_006E7BC0_m78 *local_78l;
    S_006E7BC0_m74 *local_74m;
    S_006E7BC0_m70 *local_70m;
    S_006E7BC0_m6C *local_6Ca;
    S_006E7BC0_m68 *local_68n;
    S_006E7BC0_m64 *local_64n;
    S_006E7BC0_m60 *local_60n;
    S_006E7BC0_m5C *local_5C;
    S_006E7BC0_m58 *local_58n;
    S_006E7BC0_m54 *local_54n;
    S_006E7BC0_m50 *local_50n;
    S_006E7BC0_m4C *local_4Ca;
    S_006E7BC0_m48 *local_48;
    S_006E7BC0_m44 *local_44k;
    S_006E7BC0_m40 *local_40l;
    S_006E7BC0_m3C *local_3Co;
    S_006E7BC0_m38 *local_38k;
    S_006E7BC0_m34 *local_34l;
    S_006E7BC0_m30 *local_30l;
    S_006E7BC0_m2C *local_2Co;
    S_006E7BC0_m28 *local_28l;
    S_006E7BC0_m24 *local_24m;
    float local_20m;
    float local_1Cp;
    float local_18m;
    float local_14m;
    int local_10m;
    int local_Cl;
    int local_8i;
    int local_4i;

    if (!func_006C3DB2()) {
    } else {
        if (arg0->f04 > 16 && func_0066DC3B(2, D_00DB25C0)) {
            local_14m = 0.0f;
            local_18m = 0.75f;
            local_1Cp = 0.0625f;
            local_20m = 0.03125f;
            local_24m = (S_006E7BC0_m24 *)D_00DB25C0->f70;
            local_C4h = arg0->f00;
            local_24m->f00 = (float)local_C4h + 8.0f;
            local_C8g = arg0->f02;
            local_24m->f04 = (float)local_C8g;
            local_24m->f08 = arg1;
            local_24m->f0C = 0x3f800000;
            local_24m->f10 = -0x7f000001;
            local_24m->f14 = -0x1000000;
            local_24m->f18 = *(int *)&local_14m;
            local_24m->f1C = *(int *)&local_18m;
            local_28l = (S_006E7BC0_m28 *)((int)D_00DB25C0->f70 + 32);
            local_CCk = arg0->f00;
            local_28l->f00 = (float)local_CCk + 8.0f;
            local_D0h = arg0->f02;
            local_28l->f04 = (float)local_D0h + 8.0f;
            local_28l->f08 = arg1;
            local_28l->f0C = 0x3f800000;
            local_28l->f10 = -0x7f000001;
            local_28l->f14 = -0x1000000;
            local_28l->f18 = *(int *)&local_14m;
            local_28l->f1C = local_18m + local_20m;
            local_2Co = (S_006E7BC0_m2C *)((int)D_00DB25C0->f70 + 64);
            local_D4g = arg0->f00;
            local_2Co->f00 = (float)local_D4g + 8.0f + (float)(local_D8g = arg0->f04) - 16.0f;
            local_DCm = arg0->f02;
            local_2Co->f04 = (float)local_DCm;
            local_2Co->f08 = arg1;
            local_2Co->f0C = 0x3f800000;
            local_2Co->f10 = -0x7f000001;
            local_2Co->f14 = -0x1000000;
            local_2Co->f18 = local_14m + local_1Cp;
            local_2Co->f1C = *(int *)&local_18m;
            local_30l = (S_006E7BC0_m30 *)((int)D_00DB25C0->f70 + 96);
            local_E0j = arg0->f00;
            local_30l->f00 = (float)local_E0j + 8.0f + (float)(local_E4j = arg0->f04) - 16.0f;
            local_E8j = arg0->f02;
            local_30l->f04 = (float)local_E8j + 8.0f;
            local_30l->f08 = arg1;
            local_30l->f0C = 0x3f800000;
            local_30l->f10 = -0x7f000001;
            local_30l->f14 = -0x1000000;
            local_30l->f18 = local_14m + local_1Cp;
            local_30l->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.125f;
            local_18m = 0.84375f;
            local_1Cp = 0.0625f;
            local_20m = 0.03125f;
            local_34l = (S_006E7BC0_m34 *)D_00DB25C0->f70;
            local_ECm = arg0->f00;
            local_34l->f00 = (float)local_ECm + 8.0f;
            local_F0j = arg0->f02;
            local_34l->f04 = (float)local_F0j + (float)(local_F4j = arg0->f06) - 8.0f;
            local_34l->f08 = arg1;
            local_34l->f0C = 0x3f800000;
            local_34l->f10 = -0x7f000001;
            local_34l->f14 = -0x1000000;
            local_34l->f18 = *(int *)&local_14m;
            local_34l->f1C = *(int *)&local_18m;
            local_38k = (S_006E7BC0_m38 *)((int)D_00DB25C0->f70 + 32);
            local_F8j = arg0->f00;
            local_38k->f00 = (float)local_F8j + 8.0f;
            local_FCm = arg0->f02;
            local_38k->f04 = (float)local_FCm + (float)(local_100f = arg0->f06) - 8.0f + 8.0f;
            local_38k->f08 = arg1;
            local_38k->f0C = 0x3f800000;
            local_38k->f10 = -0x7f000001;
            local_38k->f14 = -0x1000000;
            local_38k->f18 = *(int *)&local_14m;
            local_38k->f1C = local_18m + local_20m;
            local_3Co = (S_006E7BC0_m3C *)((int)D_00DB25C0->f70 + 64);
            local_104f = arg0->f00;
            local_3Co->f00 = (float)local_104f + 8.0f + (float)(local_108f = arg0->f04) - 16.0f;
            local_10Ci = arg0->f02;
            local_3Co->f04 = (float)local_10Ci + (float)(local_110f = arg0->f06) - 8.0f;
            local_3Co->f08 = arg1;
            local_3Co->f0C = 0x3f800000;
            local_3Co->f10 = -0x7f000001;
            local_3Co->f14 = -0x1000000;
            local_3Co->f18 = local_14m + local_1Cp;
            local_3Co->f1C = *(int *)&local_18m;
            local_40l = (S_006E7BC0_m40 *)((int)D_00DB25C0->f70 + 96);
            local_114f = arg0->f00;
            local_40l->f00 = (float)local_114f + 8.0f + (float)(local_118e = arg0->f04) - 16.0f;
            local_11Ci = arg0->f02;
            local_40l->f04 = (float)local_11Ci + (float)(local_120f = arg0->f06) - 8.0f + 8.0f;
            local_40l->f08 = arg1;
            local_40l->f0C = 0x3f800000;
            local_40l->f10 = -0x7f000001;
            local_40l->f14 = -0x1000000;
            local_40l->f18 = local_14m + local_1Cp;
            local_40l->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f06 > 16 && func_0066DC3B(2, D_00DB25C0)) {
            local_14m = 0.21875f;
            local_18m = 0.875f;
            local_1Cp = 0.03125f;
            local_20m = 0.0625f;
            local_44k = (S_006E7BC0_m44 *)D_00DB25C0->f70;
            local_124h = arg0->f00;
            local_44k->f00 = (float)local_124h + (float)(local_128h = arg0->f04) - 8.0f;
            local_12Cl = arg0->f02;
            local_44k->f04 = (float)local_12Cl + 8.0f;
            local_44k->f08 = arg1;
            local_44k->f0C = 0x3f800000;
            local_44k->f10 = -0x7f000001;
            local_44k->f14 = -0x1000000;
            local_44k->f18 = *(int *)&local_14m;
            local_44k->f1C = *(int *)&local_18m;
            local_48 = (S_006E7BC0_m48 *)((int)D_00DB25C0->f70 + 32);
            local_130h = arg0->f00;
            local_48->f00 = (float)local_130h + (float)(local_134h = arg0->f04) - 8.0f;
            local_138h = arg0->f02;
            local_48->f04 = (float)local_138h + 8.0f + (float)(local_13Ck = arg0->f06) - 16.0f;
            local_48->f08 = arg1;
            local_48->f0C = 0x3f800000;
            local_48->f10 = -0x7f000001;
            local_48->f14 = -0x1000000;
            local_48->f18 = *(int *)&local_14m;
            local_48->f1C = local_18m + local_20m;
            local_4Ca = (S_006E7BC0_m4C *)((int)D_00DB25C0->f70 + 64);
            local_140h = arg0->f00;
            local_4Ca->f00 = (float)local_140h + (float)(local_144h = arg0->f04) - 8.0f + 8.0f;
            local_148g = arg0->f02;
            local_4Ca->f04 = (float)local_148g + 8.0f;
            local_4Ca->f08 = arg1;
            local_4Ca->f0C = 0x3f800000;
            local_4Ca->f10 = -0x7f000001;
            local_4Ca->f14 = -0x1000000;
            local_4Ca->f18 = local_14m + local_1Cp;
            local_4Ca->f1C = *(int *)&local_18m;
            local_50n = (S_006E7BC0_m50 *)((int)D_00DB25C0->f70 + 96);
            local_14Cj = arg0->f00;
            local_50n->f00 = (float)local_14Cj + (float)(local_150 = arg0->f04) - 8.0f + 8.0f;
            local_154g = arg0->f02;
            local_50n->f04 = (float)local_154g + 8.0f + (float)(local_158f = arg0->f06) - 16.0f;
            local_50n->f08 = arg1;
            local_50n->f0C = 0x3f800000;
            local_50n->f10 = -0x7f000001;
            local_50n->f14 = -0x1000000;
            local_50n->f18 = local_14m + local_1Cp;
            local_50n->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.0f;
            local_18m = 0.875f;
            local_1Cp = 0.03125f;
            local_20m = 0.0625f;
            local_54n = (S_006E7BC0_m54 *)D_00DB25C0->f70;
            local_15Cj = arg0->f00;
            local_54n->f00 = (float)local_15Cj;
            local_160g = arg0->f02;
            local_54n->f04 = (float)local_160g + 8.0f;
            local_54n->f08 = arg1;
            local_54n->f0C = 0x3f800000;
            local_54n->f10 = -0x7f000001;
            local_54n->f14 = -0x1000000;
            local_54n->f18 = *(int *)&local_14m;
            local_54n->f1C = *(int *)&local_18m;
            local_58n = (S_006E7BC0_m58 *)((int)D_00DB25C0->f70 + 32);
            local_164f = arg0->f00;
            local_58n->f00 = (float)local_164f;
            local_168f = arg0->f02;
            local_58n->f04 = (float)local_168f + 8.0f + (float)(local_16Cm = arg0->f06) - 16.0f;
            local_58n->f08 = arg1;
            local_58n->f0C = 0x3f800000;
            local_58n->f10 = -0x7f000001;
            local_58n->f14 = -0x1000000;
            local_58n->f18 = *(int *)&local_14m;
            local_58n->f1C = local_18m + local_20m;
            local_5C = (S_006E7BC0_m5C *)((int)D_00DB25C0->f70 + 64);
            local_170i = arg0->f00;
            local_5C->f00 = (float)local_170i + 8.0f;
            local_174i = arg0->f02;
            local_5C->f04 = (float)local_174i + 8.0f;
            local_5C->f08 = arg1;
            local_5C->f0C = 0x3f800000;
            local_5C->f10 = -0x7f000001;
            local_5C->f14 = -0x1000000;
            local_5C->f18 = local_14m + local_1Cp;
            local_5C->f1C = *(int *)&local_18m;
            local_60n = (S_006E7BC0_m60 *)((int)D_00DB25C0->f70 + 96);
            local_178i = arg0->f00;
            local_60n->f00 = (float)local_178i + 8.0f;
            local_17Cl = arg0->f02;
            local_60n->f04 = (float)local_17Cl + 8.0f + (float)(local_180i = arg0->f06) - 16.0f;
            local_60n->f08 = arg1;
            local_60n->f0C = 0x3f800000;
            local_60n->f10 = -0x7f000001;
            local_60n->f14 = -0x1000000;
            local_60n->f18 = local_14m + local_1Cp;
            local_60n->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (func_0066DC3B(4, D_00DB25C0)) {
            local_20m = 0.03125f;
            local_1Cp = local_20m;
            local_14m = 0.0f;
            local_18m = 0.8125f;
            local_64n = (S_006E7BC0_m64 *)D_00DB25C0->f70;
            local_184i = arg0->f00;
            local_64n->f00 = (float)local_184i;
            local_188i = arg0->f02;
            local_64n->f04 = (float)local_188i;
            local_64n->f08 = arg1;
            local_64n->f0C = 0x3f800000;
            local_64n->f10 = -0x7f000001;
            local_64n->f14 = -0x1000000;
            local_64n->f18 = *(int *)&local_14m;
            local_64n->f1C = *(int *)&local_18m;
            local_68n = (S_006E7BC0_m68 *)((int)D_00DB25C0->f70 + 32);
            local_18Cl = arg0->f00;
            local_68n->f00 = (float)local_18Cl;
            local_190h = arg0->f02;
            local_68n->f04 = (float)local_190h + 8.0f;
            local_68n->f08 = arg1;
            local_68n->f0C = 0x3f800000;
            local_68n->f10 = -0x7f000001;
            local_68n->f14 = -0x1000000;
            local_68n->f18 = *(int *)&local_14m;
            local_68n->f1C = local_18m + local_20m;
            local_6Ca = (S_006E7BC0_m6C *)((int)D_00DB25C0->f70 + 64);
            local_194h = arg0->f00;
            local_6Ca->f00 = (float)local_194h + 8.0f;
            local_198g = arg0->f02;
            local_6Ca->f04 = (float)local_198g;
            local_6Ca->f08 = arg1;
            local_6Ca->f0C = 0x3f800000;
            local_6Ca->f10 = -0x7f000001;
            local_6Ca->f14 = -0x1000000;
            local_6Ca->f18 = local_14m + local_1Cp;
            local_6Ca->f1C = *(int *)&local_18m;
            local_70m = (S_006E7BC0_m70 *)((int)D_00DB25C0->f70 + 96);
            local_19Ck = arg0->f00;
            local_70m->f00 = (float)local_19Ck + 8.0f;
            local_1A0b = arg0->f02;
            local_70m->f04 = (float)local_1A0b + 8.0f;
            local_70m->f08 = arg1;
            local_70m->f0C = 0x3f800000;
            local_70m->f10 = -0x7f000001;
            local_70m->f14 = -0x1000000;
            local_70m->f18 = local_14m + local_1Cp;
            local_70m->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.09375f;
            local_74m = (S_006E7BC0_m74 *)D_00DB25C0->f70;
            local_1A4b = arg0->f00;
            local_74m->f00 = (float)local_1A4b + (float)(local_1A8a = arg0->f04) - 8.0f;
            local_1ACe = arg0->f02;
            local_74m->f04 = (float)local_1ACe;
            local_74m->f08 = arg1;
            local_74m->f0C = 0x3f800000;
            local_74m->f10 = -0x7f000001;
            local_74m->f14 = -0x1000000;
            local_74m->f18 = *(int *)&local_14m;
            local_74m->f1C = *(int *)&local_18m;
            local_78l = (S_006E7BC0_m78 *)((int)D_00DB25C0->f70 + 32);
            local_1B0b = arg0->f00;
            local_78l->f00 = (float)local_1B0b + (float)(local_1B4d = arg0->f04) - 8.0f;
            local_1B8d = arg0->f02;
            local_78l->f04 = (float)local_1B8d + 8.0f;
            local_78l->f08 = arg1;
            local_78l->f0C = 0x3f800000;
            local_78l->f10 = -0x7f000001;
            local_78l->f14 = -0x1000000;
            local_78l->f18 = *(int *)&local_14m;
            local_78l->f1C = local_18m + local_20m;
            local_7Cp = (S_006E7BC0_m7C *)((int)D_00DB25C0->f70 + 64);
            local_1BCg = arg0->f00;
            local_7Cp->f00 = (float)local_1BCg + (float)(local_1C0d = arg0->f04) - 8.0f + 8.0f;
            local_1C4d = arg0->f02;
            local_7Cp->f04 = (float)local_1C4d;
            local_7Cp->f08 = arg1;
            local_7Cp->f0C = 0x3f800000;
            local_7Cp->f10 = -0x7f000001;
            local_7Cp->f14 = -0x1000000;
            local_7Cp->f18 = local_14m + local_1Cp;
            local_7Cp->f1C = *(int *)&local_18m;
            local_80m = (S_006E7BC0_m80 *)((int)D_00DB25C0->f70 + 96);
            local_1C8d = arg0->f00;
            local_80m->f00 = (float)local_1C8d + (float)(local_1CCg = arg0->f04) - 8.0f + 8.0f;
            local_1D0d = arg0->f02;
            local_80m->f04 = (float)local_1D0d + 8.0f;
            local_80m->f08 = arg1;
            local_80m->f0C = 0x3f800000;
            local_80m->f10 = -0x7f000001;
            local_80m->f14 = -0x1000000;
            local_80m->f18 = local_14m + local_1Cp;
            local_80m->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.125f;
            local_18m = 0.78125f;
            local_84l = (S_006E7BC0_m84 *)D_00DB25C0->f70;
            local_1D4d = arg0->f00;
            local_84l->f00 = (float)local_1D4d;
            local_1D8c = arg0->f02;
            local_84l->f04 = (float)local_1D8c + (float)(local_1DCf = arg0->f06) - 8.0f;
            local_84l->f08 = arg1;
            local_84l->f0C = 0x3f800000;
            local_84l->f10 = -0x7f000001;
            local_84l->f14 = -0x1000000;
            local_84l->f18 = *(int *)&local_14m;
            local_84l->f1C = *(int *)&local_18m;
            local_88l = (S_006E7BC0_m88 *)((int)D_00DB25C0->f70 + 32);
            local_1E0c = arg0->f00;
            local_88l->f00 = (float)local_1E0c;
            local_1E4c = arg0->f02;
            local_88l->f04 = (float)local_1E4c + (float)(local_1E8b = arg0->f06) - 8.0f + 8.0f;
            local_88l->f08 = arg1;
            local_88l->f0C = 0x3f800000;
            local_88l->f10 = -0x7f000001;
            local_88l->f14 = -0x1000000;
            local_88l->f18 = *(int *)&local_14m;
            local_88l->f1C = local_18m + local_20m;
            local_8Co = (S_006E7BC0_m8C *)((int)D_00DB25C0->f70 + 64);
            local_1EC = arg0->f00;
            local_8Co->f00 = (float)local_1EC + 8.0f;
            local_1F0c = arg0->f02;
            local_8Co->f04 = (float)local_1F0c + (float)(local_1F4b = arg0->f06) - 8.0f;
            local_8Co->f08 = arg1;
            local_8Co->f0C = 0x3f800000;
            local_8Co->f10 = -0x7f000001;
            local_8Co->f14 = -0x1000000;
            local_8Co->f18 = local_14m + local_1Cp;
            local_8Co->f1C = *(int *)&local_18m;
            local_90l = (S_006E7BC0_m90 *)((int)D_00DB25C0->f70 + 96);
            local_1F8b = arg0->f00;
            local_90l->f00 = (float)local_1F8b + 8.0f;
            local_1FCh = arg0->f02;
            local_90l->f04 = (float)local_1FCh + (float)(local_200n = arg0->f06) - 8.0f + 8.0f;
            local_90l->f08 = arg1;
            local_90l->f0C = 0x3f800000;
            local_90l->f10 = -0x7f000001;
            local_90l->f14 = -0x1000000;
            local_90l->f18 = local_14m + local_1Cp;
            local_90l->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_14m = 0.21875f;
            local_94o = (S_006E7BC0_m94 *)D_00DB25C0->f70;
            local_204n = arg0->f00;
            local_94o->f00 = (float)local_204n + (float)(local_208n = arg0->f04) - 8.0f;
            local_20Ca = arg0->f02;
            local_94o->f04 = (float)local_20Ca + (float)(local_210n = arg0->f06) - 8.0f;
            local_94o->f08 = arg1;
            local_94o->f0C = 0x3f800000;
            local_94o->f10 = -0x7f000001;
            local_94o->f14 = -0x1000000;
            local_94o->f18 = *(int *)&local_14m;
            local_94o->f1C = *(int *)&local_18m;
            local_98o = (S_006E7BC0_m98 *)((int)D_00DB25C0->f70 + 32);
            local_214n = arg0->f00;
            local_98o->f00 = (float)local_214n + (float)(local_218m = arg0->f04) - 8.0f;
            local_21Ca = arg0->f02;
            local_98o->f04 = (float)local_21Ca + (float)(local_220m = arg0->f06) - 8.0f + 8.0f;
            local_98o->f08 = arg1;
            local_98o->f0C = 0x3f800000;
            local_98o->f10 = -0x7f000001;
            local_98o->f14 = -0x1000000;
            local_98o->f18 = *(int *)&local_14m;
            local_98o->f1C = local_18m + local_20m;
            local_9Cb = (S_006E7BC0_m9C *)((int)D_00DB25C0->f70 + 64);
            local_224l = arg0->f00;
            local_9Cb->f00 = (float)local_224l + (float)(local_228l = arg0->f04) - 8.0f + 8.0f;
            local_22Cp = arg0->f02;
            local_9Cb->f04 = (float)local_22Cp + (float)(local_230l = arg0->f06) - 8.0f;
            local_9Cb->f08 = arg1;
            local_9Cb->f0C = 0x3f800000;
            local_9Cb->f10 = -0x7f000001;
            local_9Cb->f14 = -0x1000000;
            local_9Cb->f18 = local_14m + local_1Cp;
            local_9Cb->f1C = *(int *)&local_18m;
            local_A0 = (S_006E7BC0_mA0 *)((int)D_00DB25C0->f70 + 96);
            local_234l = arg0->f00;
            local_A0->f00 = (float)local_234l + (float)(local_238l = arg0->f04) - 8.0f + 8.0f;
            local_23Co = arg0->f02;
            local_A0->f04 = (float)local_23Co + (float)(local_240l = arg0->f06) - 8.0f + 8.0f;
            local_A0->f08 = arg1;
            local_A0->f0C = 0x3f800000;
            local_A0->f10 = -0x7f000001;
            local_A0->f14 = -0x1000000;
            local_A0->f18 = local_14m + local_1Cp;
            local_A0->f1C = local_18m + local_20m;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f04 > 12 && arg0->f06 > 12) {
            local_Cl = arg0->f00 + 6;
            local_10m = arg0->f02 + 6;
            local_4i = arg0->f04 - 12;
            local_8i = arg0->f06 - 12;
            if (D_00DB52C0) {
                if (func_0066DC3B(1, D_00DB25DC)) {
                    local_A4i = (S_006E7BC0_mA4 *)D_00DB25DC->f70;
                    local_A4i->f00 = (float)local_Cl;
                    local_A4i->f04 = (float)local_10m;
                    local_A4i->f08 = arg1;
                    local_A4i->f0C = 0x3f800000;
                    local_A4i->f10 = D_00910688[0];
                    local_A4i->f14 = -0x1000000;
                    local_A8i = (S_006E7BC0_mA8 *)((int)D_00DB25DC->f70 + 32);
                    local_A8i->f00 = (float)local_Cl;
                    local_A8i->f04 = (float)local_10m + (float)local_8i;
                    local_A8i->f08 = arg1;
                    local_A8i->f0C = 0x3f800000;
                    local_A8i->f10 = D_0091068C;
                    local_A8i->f14 = -0x1000000;
                    local_ACl = (S_006E7BC0_mAC *)((int)D_00DB25DC->f70 + 64);
                    local_ACl->f00 = (float)local_Cl + (float)local_4i;
                    local_ACl->f04 = (float)local_10m;
                    local_ACl->f08 = arg1;
                    local_ACl->f0C = 0x3f800000;
                    local_ACl->f10 = D_00910690;
                    local_ACl->f14 = -0x1000000;
                    local_B0i = (S_006E7BC0_mB0 *)((int)D_00DB25DC->f70 + 96);
                    local_B0i->f00 = (float)local_Cl + (float)local_4i;
                    local_B0i->f04 = (float)local_10m + (float)local_8i;
                    local_B0i->f08 = arg1;
                    local_B0i->f0C = 0x3f800000;
                    local_B0i->f10 = D_00910694;
                    local_B0i->f14 = -0x1000000;
                }
            } else {
                if (func_0066DC3B(1, D_00DB25D8)) {
                    local_B4i = (S_006E7BC0_mB4 *)D_00DB25D8->f70;
                    local_B4i->f00 = (float)local_Cl;
                    local_B4i->f04 = (float)local_10m;
                    local_B4i->f08 = arg1;
                    local_B4i->f0C = 0x3f800000;
                    local_B4i->f10 = D_00910688[0];
                    local_B4i->f14 = -0x1000000;
                    local_B8h = (S_006E7BC0_mB8 *)((int)D_00DB25D8->f70 + 32);
                    local_B8h->f00 = (float)local_Cl;
                    local_B8h->f04 = (float)local_10m + (float)local_8i;
                    local_B8h->f08 = arg1;
                    local_B8h->f0C = 0x3f800000;
                    local_B8h->f10 = D_0091068C;
                    local_B8h->f14 = -0x1000000;
                    local_BCk = (S_006E7BC0_mBC *)((int)D_00DB25D8->f70 + 64);
                    local_BCk->f00 = (float)local_Cl + (float)local_4i;
                    local_BCk->f04 = (float)local_10m;
                    local_BCk->f08 = arg1;
                    local_BCk->f0C = 0x3f800000;
                    local_BCk->f10 = D_00910690;
                    local_BCk->f14 = -0x1000000;
                    local_C0h = (S_006E7BC0_mC0 *)((int)D_00DB25D8->f70 + 96);
                    local_C0h->f00 = (float)local_Cl + (float)local_4i;
                    local_C0h->f04 = (float)local_10m + (float)local_8i;
                    local_C0h->f08 = arg1;
                    local_C0h->f0C = 0x3f800000;
                    local_C0h->f10 = D_00910694;
                    local_C0h->f14 = -0x1000000;
                }
            }
        }
    }
}

/* @draft 0x006E9652 ff7 func_006E9652 */
void func_006E9652(S_006E9652_8 *arg0, int arg1)
{
    int local_148m;
    int local_144m;
    int local_140m;
    int local_13Cp;
    int local_138m;
    int local_134n;
    int local_130n;
    int local_12C;
    int local_128n;
    int local_124n;
    int local_120;
    int local_11Co;
    int local_118k;
    int local_114;
    int local_110l;
    int local_10Cp;
    int local_108m;
    int local_104m;
    int local_100m;
    int local_FCc;
    int local_F8m;
    int local_F4m;
    int local_F0m;
    int local_ECp;
    int local_E8m;
    int local_E4n;
    int local_E0n;
    int local_DCa;
    int local_D8n;
    int local_D4n;
    int local_D0l;
    int local_CC;
    S_006E9652_mC8 *local_C8k;
    S_006E9652_mC4 *local_C4l;
    S_006E9652_mC0 *local_C0l;
    S_006E9652_mBC *local_BCp;
    S_006E9652_mB8 *local_B8;
    S_006E9652_mB4 *local_B4m;
    S_006E9652_mB0 *local_B0m;
    S_006E9652_mAC *local_ACp;
    S_006E9652_mA8 *local_A8m;
    S_006E9652_mA4 *local_A4j;
    S_006E9652_mA0 *local_A0j;
    S_006E9652_m9C *local_9Cc;
    S_006E9652_m98 *local_98p;
    S_006E9652_m94 *local_94p;
    S_006E9652_m90 *local_90a;
    S_006E9652_m8C *local_8C;
    S_006E9652_m88 *local_88a;
    S_006E9652_m84 *local_84a;
    S_006E9652_m80 *local_80b;
    S_006E9652_m7C *local_7Cb;
    S_006E9652_m78 *local_78;
    S_006E9652_m74 *local_74o;
    S_006E9652_m70 *local_70o;
    S_006E9652_m6C *local_6Cb;
    S_006E9652_m68 *local_68p;
    S_006E9652_m64 *local_64p;
    S_006E9652_m60 *local_60p;
    S_006E9652_m5C *local_5Cc;
    S_006E9652_m58 *local_58p;
    S_006E9652_m54 *local_54m;
    S_006E9652_m50 *local_50m;
    S_006E9652_m4C *local_4Cp;
    S_006E9652_m48 *local_48m;
    S_006E9652_m44 *local_44m;
    S_006E9652_m40 *local_40o;
    S_006E9652_m3C *local_3Cb;
    S_006E9652_m38 *local_38n;
    S_006E9652_m34 *local_34o;
    S_006E9652_m30 *local_30o;
    S_006E9652_m2C *local_2Co;
    float local_28l;
    float local_24l;
    float local_20;
    float local_1Co;
    int local_18m;
    int local_14m;
    int local_10m;
    int local_Cl;
    int local_8i;
    int local_4i;

    if (!func_006C3DB2()) {
    } else {
        local_4i = arg0->f00 + D_00DB2644;
        local_8i = arg0->f02 + D_00DB2648;
        if (arg0->f04 > 8 && func_0066DC3B(2, D_00DB25C0)) {
            local_1Co = 0.0f;
            local_20 = 0.875f;
            local_24l = 0.03125f;
            local_28l = 0.015625f;
            local_2Co = (S_006E9652_m2C *)D_00DB25C0->f70;
            local_2Co->f00 = (float)local_4i + 4.0f;
            local_2Co->f04 = (float)local_8i;
            local_2Co->f08 = arg1;
            local_2Co->f0C = 0x3f800000;
            local_2Co->f10 = -0x7f000001;
            local_2Co->f14 = -0x1000000;
            local_2Co->f18 = *(int *)&local_1Co;
            local_2Co->f1C = *(int *)&local_20;
            local_30o = (S_006E9652_m30 *)((int)D_00DB25C0->f70 + 32);
            local_30o->f00 = (float)local_4i + 4.0f;
            local_30o->f04 = (float)local_8i + 4.0f;
            local_30o->f08 = arg1;
            local_30o->f0C = 0x3f800000;
            local_30o->f10 = -0x7f000001;
            local_30o->f14 = -0x1000000;
            local_30o->f18 = *(int *)&local_1Co;
            local_30o->f1C = local_20 + local_28l;
            local_34o = (S_006E9652_m34 *)((int)D_00DB25C0->f70 + 64);
            local_34o->f00 = (float)local_4i + 4.0f + (float)(local_CC = arg0->f04) - 8.0f;
            local_34o->f04 = (float)local_8i;
            local_34o->f08 = arg1;
            local_34o->f0C = 0x3f800000;
            local_34o->f10 = -0x7f000001;
            local_34o->f14 = -0x1000000;
            local_34o->f18 = local_1Co + local_24l;
            local_34o->f1C = *(int *)&local_20;
            local_38n = (S_006E9652_m38 *)((int)D_00DB25C0->f70 + 96);
            local_38n->f00 = (float)local_4i + 4.0f + (float)(local_D0l = arg0->f04) - 8.0f;
            local_38n->f04 = (float)local_8i + 4.0f;
            local_38n->f08 = arg1;
            local_38n->f0C = 0x3f800000;
            local_38n->f10 = -0x7f000001;
            local_38n->f14 = -0x1000000;
            local_38n->f18 = local_1Co + local_24l;
            local_38n->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.0625f;
            local_20 = 0.921875f;
            local_24l = 0.03125f;
            local_28l = 0.015625f;
            local_3Cb = (S_006E9652_m3C *)D_00DB25C0->f70;
            local_3Cb->f00 = (float)local_4i + 4.0f;
            local_3Cb->f04 = (float)local_8i + (float)(local_D4n = arg0->f06) - 4.0f;
            local_3Cb->f08 = arg1;
            local_3Cb->f0C = 0x3f800000;
            local_3Cb->f10 = -0x7f000001;
            local_3Cb->f14 = -0x1000000;
            local_3Cb->f18 = *(int *)&local_1Co;
            local_3Cb->f1C = *(int *)&local_20;
            local_40o = (S_006E9652_m40 *)((int)D_00DB25C0->f70 + 32);
            local_40o->f00 = (float)local_4i + 4.0f;
            local_40o->f04 = (float)local_8i + (float)(local_D8n = arg0->f06) - 4.0f + 4.0f;
            local_40o->f08 = arg1;
            local_40o->f0C = 0x3f800000;
            local_40o->f10 = -0x7f000001;
            local_40o->f14 = -0x1000000;
            local_40o->f18 = *(int *)&local_1Co;
            local_40o->f1C = local_20 + local_28l;
            local_44m = (S_006E9652_m44 *)((int)D_00DB25C0->f70 + 64);
            local_44m->f00 = (float)local_4i + 4.0f + (float)(local_DCa = arg0->f04) - 8.0f;
            local_44m->f04 = (float)local_8i + (float)(local_E0n = arg0->f06) - 4.0f;
            local_44m->f08 = arg1;
            local_44m->f0C = 0x3f800000;
            local_44m->f10 = -0x7f000001;
            local_44m->f14 = -0x1000000;
            local_44m->f18 = local_1Co + local_24l;
            local_44m->f1C = *(int *)&local_20;
            local_48m = (S_006E9652_m48 *)((int)D_00DB25C0->f70 + 96);
            local_48m->f00 = (float)local_4i + 4.0f + (float)(local_E4n = arg0->f04) - 8.0f;
            local_48m->f04 = (float)local_8i + (float)(local_E8m = arg0->f06) - 4.0f + 4.0f;
            local_48m->f08 = arg1;
            local_48m->f0C = 0x3f800000;
            local_48m->f10 = -0x7f000001;
            local_48m->f14 = -0x1000000;
            local_48m->f18 = local_1Co + local_24l;
            local_48m->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f06 > 8 && func_0066DC3B(2, D_00DB25C0)) {
            local_1Co = 0.109375f;
            local_20 = 0.9375f;
            local_24l = 0.015625f;
            local_28l = 0.03125f;
            local_4Cp = (S_006E9652_m4C *)D_00DB25C0->f70;
            local_4Cp->f00 = (float)local_4i + (float)(local_ECp = arg0->f04) - 4.0f;
            local_4Cp->f04 = (float)local_8i + 4.0f;
            local_4Cp->f08 = arg1;
            local_4Cp->f0C = 0x3f800000;
            local_4Cp->f10 = -0x7f000001;
            local_4Cp->f14 = -0x1000000;
            local_4Cp->f18 = *(int *)&local_1Co;
            local_4Cp->f1C = *(int *)&local_20;
            local_50m = (S_006E9652_m50 *)((int)D_00DB25C0->f70 + 32);
            local_50m->f00 = (float)local_4i + (float)(local_F0m = arg0->f04) - 4.0f;
            local_50m->f04 = (float)local_8i + 4.0f + (float)(local_F4m = arg0->f06) - 8.0f;
            local_50m->f08 = arg1;
            local_50m->f0C = 0x3f800000;
            local_50m->f10 = -0x7f000001;
            local_50m->f14 = -0x1000000;
            local_50m->f18 = *(int *)&local_1Co;
            local_50m->f1C = local_20 + local_28l;
            local_54m = (S_006E9652_m54 *)((int)D_00DB25C0->f70 + 64);
            local_54m->f00 = (float)local_4i + (float)(local_F8m = arg0->f04) - 4.0f + 4.0f;
            local_54m->f04 = (float)local_8i + 4.0f;
            local_54m->f08 = arg1;
            local_54m->f0C = 0x3f800000;
            local_54m->f10 = -0x7f000001;
            local_54m->f14 = -0x1000000;
            local_54m->f18 = local_1Co + local_24l;
            local_54m->f1C = *(int *)&local_20;
            local_58p = (S_006E9652_m58 *)((int)D_00DB25C0->f70 + 96);
            local_58p->f00 = (float)local_4i + (float)(local_FCc = arg0->f04) - 4.0f + 4.0f;
            local_58p->f04 = (float)local_8i + 4.0f + (float)(local_100m = arg0->f06) - 8.0f;
            local_58p->f08 = arg1;
            local_58p->f0C = 0x3f800000;
            local_58p->f10 = -0x7f000001;
            local_58p->f14 = -0x1000000;
            local_58p->f18 = local_1Co + local_24l;
            local_58p->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.0f;
            local_20 = 0.921875f;
            local_24l = 0.015625f;
            local_28l = 0.03125f;
            local_5Cc = (S_006E9652_m5C *)D_00DB25C0->f70;
            local_5Cc->f00 = (float)local_4i;
            local_5Cc->f04 = (float)local_8i + 4.0f;
            local_5Cc->f08 = arg1;
            local_5Cc->f0C = 0x3f800000;
            local_5Cc->f10 = -0x7f000001;
            local_5Cc->f14 = -0x1000000;
            local_5Cc->f18 = *(int *)&local_1Co;
            local_5Cc->f1C = *(int *)&local_20;
            local_60p = (S_006E9652_m60 *)((int)D_00DB25C0->f70 + 32);
            local_60p->f00 = (float)local_4i;
            local_60p->f04 = (float)local_8i + 4.0f + (float)(local_104m = arg0->f06) - 8.0f;
            local_60p->f08 = arg1;
            local_60p->f0C = 0x3f800000;
            local_60p->f10 = -0x7f000001;
            local_60p->f14 = -0x1000000;
            local_60p->f18 = *(int *)&local_1Co;
            local_60p->f1C = local_20 + local_28l;
            local_64p = (S_006E9652_m64 *)((int)D_00DB25C0->f70 + 64);
            local_64p->f00 = (float)local_4i + 4.0f;
            local_64p->f04 = (float)local_8i + 4.0f;
            local_64p->f08 = arg1;
            local_64p->f0C = 0x3f800000;
            local_64p->f10 = -0x7f000001;
            local_64p->f14 = -0x1000000;
            local_64p->f18 = local_1Co + local_24l;
            local_64p->f1C = *(int *)&local_20;
            local_68p = (S_006E9652_m68 *)((int)D_00DB25C0->f70 + 96);
            local_68p->f00 = (float)local_4i + 4.0f;
            local_68p->f04 = (float)local_8i + 4.0f + (float)(local_108m = arg0->f06) - 8.0f;
            local_68p->f08 = arg1;
            local_68p->f0C = 0x3f800000;
            local_68p->f10 = -0x7f000001;
            local_68p->f14 = -0x1000000;
            local_68p->f18 = local_1Co + local_24l;
            local_68p->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (func_0066DC3B(4, D_00DB25C0)) {
            local_28l = 0.015625f;
            local_24l = local_28l;
            local_1Co = 0.0f;
            local_20 = 0.90625f;
            local_6Cb = (S_006E9652_m6C *)D_00DB25C0->f70;
            local_6Cb->f00 = (float)local_4i;
            local_6Cb->f04 = (float)local_8i;
            local_6Cb->f08 = arg1;
            local_6Cb->f0C = 0x3f800000;
            local_6Cb->f10 = -0x7f000001;
            local_6Cb->f14 = -0x1000000;
            local_6Cb->f18 = *(int *)&local_1Co;
            local_6Cb->f1C = *(int *)&local_20;
            local_70o = (S_006E9652_m70 *)((int)D_00DB25C0->f70 + 32);
            local_70o->f00 = (float)local_4i;
            local_70o->f04 = (float)local_8i + 4.0f;
            local_70o->f08 = arg1;
            local_70o->f0C = 0x3f800000;
            local_70o->f10 = -0x7f000001;
            local_70o->f14 = -0x1000000;
            local_70o->f18 = *(int *)&local_1Co;
            local_70o->f1C = local_20 + local_28l;
            local_74o = (S_006E9652_m74 *)((int)D_00DB25C0->f70 + 64);
            local_74o->f00 = (float)local_4i + 4.0f;
            local_74o->f04 = (float)local_8i;
            local_74o->f08 = arg1;
            local_74o->f0C = 0x3f800000;
            local_74o->f10 = -0x7f000001;
            local_74o->f14 = -0x1000000;
            local_74o->f18 = local_1Co + local_24l;
            local_74o->f1C = *(int *)&local_20;
            local_78 = (S_006E9652_m78 *)((int)D_00DB25C0->f70 + 96);
            local_78->f00 = (float)local_4i + 4.0f;
            local_78->f04 = (float)local_8i + 4.0f;
            local_78->f08 = arg1;
            local_78->f0C = 0x3f800000;
            local_78->f10 = -0x7f000001;
            local_78->f14 = -0x1000000;
            local_78->f18 = local_1Co + local_24l;
            local_78->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.046875f;
            local_7Cb = (S_006E9652_m7C *)D_00DB25C0->f70;
            local_7Cb->f00 = (float)local_4i + (float)(local_10Cp = arg0->f04) - 4.0f;
            local_7Cb->f04 = (float)local_8i;
            local_7Cb->f08 = arg1;
            local_7Cb->f0C = 0x3f800000;
            local_7Cb->f10 = -0x7f000001;
            local_7Cb->f14 = -0x1000000;
            local_7Cb->f18 = *(int *)&local_1Co;
            local_7Cb->f1C = *(int *)&local_20;
            local_80b = (S_006E9652_m80 *)((int)D_00DB25C0->f70 + 32);
            local_80b->f00 = (float)local_4i + (float)(local_110l = arg0->f04) - 4.0f;
            local_80b->f04 = (float)local_8i + 4.0f;
            local_80b->f08 = arg1;
            local_80b->f0C = 0x3f800000;
            local_80b->f10 = -0x7f000001;
            local_80b->f14 = -0x1000000;
            local_80b->f18 = *(int *)&local_1Co;
            local_80b->f1C = local_20 + local_28l;
            local_84a = (S_006E9652_m84 *)((int)D_00DB25C0->f70 + 64);
            local_84a->f00 = (float)local_4i + (float)(local_114 = arg0->f04) - 4.0f + 4.0f;
            local_84a->f04 = (float)local_8i;
            local_84a->f08 = arg1;
            local_84a->f0C = 0x3f800000;
            local_84a->f10 = -0x7f000001;
            local_84a->f14 = -0x1000000;
            local_84a->f18 = local_1Co + local_24l;
            local_84a->f1C = *(int *)&local_20;
            local_88a = (S_006E9652_m88 *)((int)D_00DB25C0->f70 + 96);
            local_88a->f00 = (float)local_4i + (float)(local_118k = arg0->f04) - 4.0f + 4.0f;
            local_88a->f04 = (float)local_8i + 4.0f;
            local_88a->f08 = arg1;
            local_88a->f0C = 0x3f800000;
            local_88a->f10 = -0x7f000001;
            local_88a->f14 = -0x1000000;
            local_88a->f18 = local_1Co + local_24l;
            local_88a->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.0625f;
            local_20 = 0.890625f;
            local_8C = (S_006E9652_m8C *)D_00DB25C0->f70;
            local_8C->f00 = (float)local_4i;
            local_8C->f04 = (float)local_8i + (float)(local_11Co = arg0->f06) - 4.0f;
            local_8C->f08 = arg1;
            local_8C->f0C = 0x3f800000;
            local_8C->f10 = -0x7f000001;
            local_8C->f14 = -0x1000000;
            local_8C->f18 = *(int *)&local_1Co;
            local_8C->f1C = *(int *)&local_20;
            local_90a = (S_006E9652_m90 *)((int)D_00DB25C0->f70 + 32);
            local_90a->f00 = (float)local_4i;
            local_90a->f04 = (float)local_8i + (float)(local_120 = arg0->f06) - 4.0f + 4.0f;
            local_90a->f08 = arg1;
            local_90a->f0C = 0x3f800000;
            local_90a->f10 = -0x7f000001;
            local_90a->f14 = -0x1000000;
            local_90a->f18 = *(int *)&local_1Co;
            local_90a->f1C = local_20 + local_28l;
            local_94p = (S_006E9652_m94 *)((int)D_00DB25C0->f70 + 64);
            local_94p->f00 = (float)local_4i + 4.0f;
            local_94p->f04 = (float)local_8i + (float)(local_124n = arg0->f06) - 4.0f;
            local_94p->f08 = arg1;
            local_94p->f0C = 0x3f800000;
            local_94p->f10 = -0x7f000001;
            local_94p->f14 = -0x1000000;
            local_94p->f18 = local_1Co + local_24l;
            local_94p->f1C = *(int *)&local_20;
            local_98p = (S_006E9652_m98 *)((int)D_00DB25C0->f70 + 96);
            local_98p->f00 = (float)local_4i + 4.0f;
            local_98p->f04 = (float)local_8i + (float)(local_128n = arg0->f06) - 4.0f + 4.0f;
            local_98p->f08 = arg1;
            local_98p->f0C = 0x3f800000;
            local_98p->f10 = -0x7f000001;
            local_98p->f14 = -0x1000000;
            local_98p->f18 = local_1Co + local_24l;
            local_98p->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
            *(int *)((char *)D_00DB25C0 + 112) += (int)D_00DB25C0->f40;
            D_00DB25C0->f78++;
            local_1Co = 0.109375f;
            local_9Cc = (S_006E9652_m9C *)D_00DB25C0->f70;
            local_9Cc->f00 = (float)local_4i + (float)(local_12C = arg0->f04) - 4.0f;
            local_9Cc->f04 = (float)local_8i + (float)(local_130n = arg0->f06) - 4.0f;
            local_9Cc->f08 = arg1;
            local_9Cc->f0C = 0x3f800000;
            local_9Cc->f10 = -0x7f000001;
            local_9Cc->f14 = -0x1000000;
            local_9Cc->f18 = *(int *)&local_1Co;
            local_9Cc->f1C = *(int *)&local_20;
            local_A0j = (S_006E9652_mA0 *)((int)D_00DB25C0->f70 + 32);
            local_A0j->f00 = (float)local_4i + (float)(local_134n = arg0->f04) - 4.0f;
            local_A0j->f04 = (float)local_8i + (float)(local_138m = arg0->f06) - 4.0f + 4.0f;
            local_A0j->f08 = arg1;
            local_A0j->f0C = 0x3f800000;
            local_A0j->f10 = -0x7f000001;
            local_A0j->f14 = -0x1000000;
            local_A0j->f18 = *(int *)&local_1Co;
            local_A0j->f1C = local_20 + local_28l;
            local_A4j = (S_006E9652_mA4 *)((int)D_00DB25C0->f70 + 64);
            local_A4j->f00 = (float)local_4i + (float)(local_13Cp = arg0->f04) - 4.0f + 4.0f;
            local_A4j->f04 = (float)local_8i + (float)(local_140m = arg0->f06) - 4.0f;
            local_A4j->f08 = arg1;
            local_A4j->f0C = 0x3f800000;
            local_A4j->f10 = -0x7f000001;
            local_A4j->f14 = -0x1000000;
            local_A4j->f18 = local_1Co + local_24l;
            local_A4j->f1C = *(int *)&local_20;
            local_A8m = (S_006E9652_mA8 *)((int)D_00DB25C0->f70 + 96);
            local_A8m->f00 = (float)local_4i + (float)(local_144m = arg0->f04) - 4.0f + 4.0f;
            local_A8m->f04 = (float)local_8i + (float)(local_148m = arg0->f06) - 4.0f + 4.0f;
            local_A8m->f08 = arg1;
            local_A8m->f0C = 0x3f800000;
            local_A8m->f10 = -0x7f000001;
            local_A8m->f14 = -0x1000000;
            local_A8m->f18 = local_1Co + local_24l;
            local_A8m->f1C = local_20 + local_28l;
            *D_00DB25C0->f78 = 0;
            D_00DB25C0->f7C = 0;
        }
        if (arg0->f04 > 6 && arg0->f06 > 6) {
            local_14m = local_4i + 3;
            local_18m = local_8i + 3;
            local_Cl = arg0->f04 - 6;
            local_10m = arg0->f06 - 6;
            if (D_00DB52C0) {
                if (func_0066DC3B(1, D_00DB25DC)) {
                    local_ACp = (S_006E9652_mAC *)D_00DB25DC->f70;
                    local_ACp->f00 = (float)local_14m;
                    local_ACp->f04 = (float)local_18m;
                    local_ACp->f08 = arg1;
                    local_ACp->f0C = 0x3f800000;
                    local_ACp->f10 = D_00910688[0];
                    local_ACp->f14 = -0x1000000;
                    local_B0m = (S_006E9652_mB0 *)((int)D_00DB25DC->f70 + 32);
                    local_B0m->f00 = (float)local_14m;
                    local_B0m->f04 = (float)local_18m + (float)local_10m;
                    local_B0m->f08 = arg1;
                    local_B0m->f0C = 0x3f800000;
                    local_B0m->f10 = D_0091068C;
                    local_B0m->f14 = -0x1000000;
                    local_B4m = (S_006E9652_mB4 *)((int)D_00DB25DC->f70 + 64);
                    local_B4m->f00 = (float)local_14m + (float)local_Cl;
                    local_B4m->f04 = (float)local_18m;
                    local_B4m->f08 = arg1;
                    local_B4m->f0C = 0x3f800000;
                    local_B4m->f10 = D_00910690;
                    local_B4m->f14 = -0x1000000;
                    local_B8 = (S_006E9652_mB8 *)((int)D_00DB25DC->f70 + 96);
                    local_B8->f00 = (float)local_14m + (float)local_Cl;
                    local_B8->f04 = (float)local_18m + (float)local_10m;
                    local_B8->f08 = arg1;
                    local_B8->f0C = 0x3f800000;
                    local_B8->f10 = D_00910694;
                    local_B8->f14 = -0x1000000;
                }
            } else {
                if (func_0066DC3B(1, D_00DB25D8)) {
                    local_BCp = (S_006E9652_mBC *)D_00DB25D8->f70;
                    local_BCp->f00 = (float)local_14m;
                    local_BCp->f04 = (float)local_18m;
                    local_BCp->f08 = arg1;
                    local_BCp->f0C = 0x3f800000;
                    local_BCp->f10 = D_00910688[0];
                    local_BCp->f14 = -0x1000000;
                    local_C0l = (S_006E9652_mC0 *)((int)D_00DB25D8->f70 + 32);
                    local_C0l->f00 = (float)local_14m;
                    local_C0l->f04 = (float)local_18m + (float)local_10m;
                    local_C0l->f08 = arg1;
                    local_C0l->f0C = 0x3f800000;
                    local_C0l->f10 = D_0091068C;
                    local_C0l->f14 = -0x1000000;
                    local_C4l = (S_006E9652_mC4 *)((int)D_00DB25D8->f70 + 64);
                    local_C4l->f00 = (float)local_14m + (float)local_Cl;
                    local_C4l->f04 = (float)local_18m;
                    local_C4l->f08 = arg1;
                    local_C4l->f0C = 0x3f800000;
                    local_C4l->f10 = D_00910690;
                    local_C4l->f14 = -0x1000000;
                    local_C8k = (S_006E9652_mC8 *)((int)D_00DB25D8->f70 + 96);
                    local_C8k->f00 = (float)local_14m + (float)local_Cl;
                    local_C8k->f04 = (float)local_18m + (float)local_10m;
                    local_C8k->f08 = arg1;
                    local_C8k->f0C = 0x3f800000;
                    local_C8k->f10 = D_00910694;
                    local_C8k->f14 = -0x1000000;
                }
            }
        }
    }
}

/* @draft 0x006EAD51 ff7 func_006EAD51 */
void func_006EAD51(int arg0, int arg1, int arg2, int arg3)
{
    S_006EAD51_m20 *local_20k;
    S_006EAD51_m1C *local_1Cl;
    S_006EAD51_m18 *local_18g;
    S_006EAD51_m14 *local_14e;
    int local_10c;
    int local_Ch[1];
    int local_8g;
    int local_4i;

    local_10c = 0;
    *(u8 *)local_Ch = 0;
    *(u8 *)((char *)local_Ch + 1) = local_Ch[0];
    *(u8 *)((char *)local_Ch + 2) = *(u8 *)((char *)local_Ch + 1);
    *(u8 *)((char *)local_Ch + 3) = D_00DB52E4;
    local_4i = arg2;
    local_8g = arg3;
    if (func_0066DC3B(1, D_00DB25F0)) {
        local_14e = (S_006EAD51_m14 *)D_00DB25F0->f70;
        local_14e->f00 = (float)arg0;
        local_14e->f04 = (float)arg1;
        local_14e->f08 = local_10c;
        local_14e->f0C = 0x3f800000;
        local_14e->f10 = local_Ch[0];
        local_14e->f14 = -0x1000000;
        local_18g = (S_006EAD51_m18 *)((int)D_00DB25F0->f70 + 32);
        local_18g->f00 = (float)arg0;
        local_18g->f04 = (float)arg1 + (float)local_8g;
        local_18g->f08 = local_10c;
        local_18g->f0C = 0x3f800000;
        local_18g->f10 = local_Ch[0];
        local_18g->f14 = -0x1000000;
        local_1Cl = (S_006EAD51_m1C *)((int)D_00DB25F0->f70 + 64);
        local_1Cl->f00 = (float)arg0 + (float)local_4i;
        local_1Cl->f04 = (float)arg1;
        local_1Cl->f08 = local_10c;
        local_1Cl->f0C = 0x3f800000;
        local_1Cl->f10 = local_Ch[0];
        local_1Cl->f14 = -0x1000000;
        local_20k = (S_006EAD51_m20 *)((int)D_00DB25F0->f70 + 96);
        local_20k->f00 = (float)arg0 + (float)local_4i;
        local_20k->f04 = (float)arg1 + (float)local_8g;
        local_20k->f08 = local_10c;
        local_20k->f0C = 0x3f800000;
        local_20k->f10 = local_Ch[0];
        local_20k->f14 = -0x1000000;
    }
}

/* @draft 0x006EAEBF ff7 func_006EAEBF */
void func_006EAEBF(int arg0, u8 arg1)
{
    D_00DB52E8 = arg0;
    D_00DB52E4 = arg1;
}

/* @draft 0x006EAED5 ff7 func_006EAED5 */
void func_006EAED5(int arg0)
{
    D_00DB52EC = arg0;
}
