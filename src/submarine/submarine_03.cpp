#include "game.h"

/* @draft 0x0078E730 ff7 func_0078E730 */
void func_0078E730(void)
{
    int local_58i;
    int local_54j;
    int local_50g;
    int local_4Cj;
    int local_48h;
    int local_44e;
    int local_40g;
    int local_3C;
    int local_38c;
    int local_34e;
    int local_30e;
    int local_2Ce;
    int local_28c;
    int local_24p;
    int local_20p;
    int local_1Cd;
    int local_18n;
    int local_14o;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    if (!D_00E65D50) {
        local_4i = D_00999C90;
        local_8i = D_00978A98;
        if (func_0041AAD7(16)) {
            local_8i++;
        }
        if (func_0041AAD7(64)) {
            local_8i--;
        }
        if (local_8i > 17) {
            local_8i = 17;
        }
        if (local_8i < 1) {
            local_8i = 1;
        }
        D_00978A98 = local_8i;
        D_00978A9C = D_00978770[local_8i];
        if (func_0041AAE4(128)) {
            func_007952C4();
        }
        local_Ck = D_00978A98;
        if (func_0041AAD7(16) && local_Ck == 17) {
            local_Ck++;
        }
        if (func_0041AAD7(64) && local_Ck == 1) {
            local_Ck--;
        }
        D_00978A98 = local_Ck;
        D_00978A9C = D_00978770[local_Ck];
        local_10o = D_009789FC;
        if (func_0041AAD7(4)) {
            local_10o -= 0x1000;
        }
        if (func_0041AAD7(1)) {
            local_10o += 0x1000;
        }
        if (local_10o < D_00979BC0) {
            local_10o = D_00979BC0;
        }
        if (local_10o > 0x400000) {
            local_10o = 0x400000;
        }
        if (local_10o < D_00EB9090[D_00978A88].f0E << 12) {
            D_009789FC = local_10o;
        }
        local_14o = D_00978A0C;
        local_18n = D_00978A0E;
        local_1Cd = D_00978A10;
        if (func_0041AAD7(0x1000)) {
            local_14o -= 4;
        }
        if (func_0041AAD7(0x4000)) {
            local_14o += 4;
        }
        if (func_0041AAD7(0x2000)) {
            local_18n += 8;
        }
        if (func_0041AAD7(0x8000)) {
            local_18n -= 8;
        }
        if (local_14o > 0x3f0) {
            local_14o = 0x3f0;
        }
        if (local_14o < -0x3f0) {
            local_14o = -0x3f0;
        }
        if (local_18n > 0x800) {
            local_18n -= 0x1000;
        }
        if (local_18n < -0x800) {
            local_18n += 0x1000;
        }
        D_00978A0C = local_14o;
        D_00978A0E = local_18n;
        D_00978A10 = local_1Cd;
        local_24p = D_00978A44;
        local_2Ce = D_00978A46;
        local_30e = D_00978A48;
        local_28c = 0;
        local_20p = 0;
        if (func_0041AAD7(0x1000)) {
            local_20p = 1;
            local_24p -= 4;
        }
        if (func_0041AAD7(0x4000)) {
            local_20p = 1;
            local_24p += 4;
        }
        if (func_0041AAD7(0x2000)) {
            local_28c = 1;
            local_2Ce += 8;
        }
        if (func_0041AAD7(0x8000)) {
            local_28c = 1;
            local_2Ce -= 8;
        }
        if (local_24p > 0x3f0) {
            local_24p = 0x3f0;
        }
        if (local_24p < -0x3f0) {
            local_24p = -0x3f0;
        }
        if (local_2Ce > 0x800) {
            local_2Ce -= 0x1000;
        }
        if (local_2Ce < -0x800) {
            local_2Ce += 0x1000;
        }
        if (D_00978A64 != 3 && (D_00978A64 != 2 && !D_00978A68)) {
            local_34e = D_00978A44 - D_00978A0C;
            if (local_20p) {
                if (local_34e <= -128) {
                    local_34e = -128;
                    D_00978A44 = local_24p;
                } else if (local_34e >= 128) {
                    local_34e = 128;
                    D_00978A44 = local_24p;
                }
            } else if (local_34e < 0) {
                D_00978A44 += 4;
            } else if (local_34e > 0) {
                D_00978A44 -= 4;
            }
            local_38c = D_00978A46 - D_00978A0E;
            if (local_38c >= 512) {
                local_38c -= 0x1000;
            }
            if (local_38c <= -512) {
                local_38c += 0x1000;
            }
            if (local_28c) {
                if (local_38c <= -256) {
                    local_38c = -256;
                    D_00978A46 = local_2Ce;
                } else if (local_38c >= 256) {
                    local_38c = 256;
                    D_00978A46 = local_2Ce;
                }
            } else if (local_38c < 0) {
                D_00978A46 += 8;
            } else if (local_38c > 0) {
                D_00978A46 -= 8;
            }
        } else {
            D_00978A44 = local_24p;
            D_00978A46 = local_2Ce;
        }
        D_00978A48 = local_30e;
        local_3C = D_00978A54;
        local_40g = D_00978A56;
        local_44e = D_00978A58;
        if (func_0041AAD7(0x2000)) {
            local_40g += 8;
        }
        if (func_0041AAD7(0x8000)) {
            local_40g -= 8;
        }
        if (local_40g > 0x800) {
            local_40g -= 0x1000;
        }
        if (local_40g < -0x800) {
            local_40g += 0x1000;
        }
        D_00978A54 = local_3C;
        D_00978A56 = local_40g;
        D_00978A58 = local_44e;
        local_48h = D_00978A2C;
        local_4Cj = D_00978A2E;
        local_50g = D_00978A30;
        if (!D_00978A8C || D_00978A98 == 9) {
            local_4i &= ~0xf000;
        }
        if (local_4i & 0x1000) {
            local_48h++;
        } else if (local_4i & 0x4000) {
            local_48h--;
        } else {
            if (local_48h > 0) {
                local_48h--;
            }
            if (local_48h < 0) {
                local_48h++;
            }
        }
        if (local_4i & 0x2000) {
            local_4Cj--;
            local_50g++;
        } else if (local_4i & 0x8000) {
            local_4Cj++;
            local_50g--;
        } else {
            if (local_4Cj > 0) {
                local_4Cj--;
            }
            if (local_4Cj < 0) {
                local_4Cj++;
            }
            if (local_50g > 0) {
                local_50g--;
            }
            if (local_50g < 0) {
                local_50g++;
            }
        }
        if (local_48h < -16) {
            local_48h = -16;
        }
        if (local_4Cj < -16) {
            local_4Cj = -16;
        }
        if (local_50g < -16) {
            local_50g = -16;
        }
        if (local_48h > 16) {
            local_48h = 16;
        }
        if (local_4Cj > 16) {
            local_4Cj = 16;
        }
        if (local_50g > 16) {
            local_50g = 16;
        }
        D_00978A2C = local_48h;
        D_00978A2E = local_4Cj;
        D_00978A30 = local_50g;
        D_00978A34 = D_009787E0[local_48h];
        D_00978A36 = D_00978828[local_4Cj];
        D_00978A38 = D_00978870[local_50g];
        D_00978A10 = D_009788B8[local_50g];
        local_54j = D_00978A64;
        if (func_0041AAE4(2)) {
            local_54j++;
            if (local_54j > 3) {
                local_54j = 0;
            }
            func_0078EF0A(local_54j);
            D_00E8AD58 = 1;
            D_00978A68 = 0;
            D_00978A64 = local_54j;
        } else {
            if (func_0041AAE4(8)) {
                local_58i = D_00978A68 ^ 1;
                D_00978A68 = local_58i;
                if (local_58i == 1) {
                    local_54j = 4;
                }
                func_0078EF0A(local_54j);
                D_00E8AD58 = 1;
            }
        }
    }
    if (D_00E8AD58) {
        func_0078F1F3();
    }
}

/* @draft 0x0078EF0A ff7 func_0078EF0A */
void func_0078EF0A(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_8 = D_00978A3C;
    if (!D_00978A90 && D_009788E0[arg0].f1C) {
        local_8 += D_00978A44;
    } else if (D_00978A90 && !D_009788E0[arg0].f1C) {
        local_8 -= D_00978A44;
    }
    D_00E8AD20 = local_8;
    local_Cb = D_009788E0[arg0].f00;
    D_00E8AD28 = local_Cb;
    local_4i = (local_Cb + 0x1000 & 0xfff) - (local_8 + 0x1000 & 0xfff);
    if (local_4i > 0x800) {
        local_4i -= 0x1000;
    }
    if (local_4i < -0x800) {
        local_4i += 0x1000;
    }
    D_00E8AD30 = local_4i;
    local_8 = D_00978A3E;
    D_00E8AD22 = local_8;
    local_Cb = D_009788E0[arg0].f04;
    D_00E8AD2A = local_Cb;
    local_4i = (local_Cb + 0x1000 & 0xfff) - (local_8 + 0x1000 & 0xfff);
    if (local_4i > 0x800) {
        local_4i -= 0x1000;
    }
    if (local_4i < -0x800) {
        local_4i += 0x1000;
    }
    D_00E8AD32 = local_4i;
    local_8 = D_00978A40;
    D_00E8AD24 = local_8;
    local_Cb = D_009788E0[arg0].f08;
    D_00E8AD2C = local_Cb;
    local_4i = (local_Cb + 0x1000 & 0xfff) - (local_8 + 0x1000 & 0xfff);
    if (local_4i > 0x800) {
        local_4i -= 0x1000;
    }
    if (local_4i < -0x800) {
        local_4i += 0x1000;
    }
    D_00E8AD34 = local_4i;
    local_8 = D_00978A6C;
    D_00E8AD38 = *(s16 *)&local_8;
    local_Cb = D_009788E0[arg0].f10;
    D_00E8AD3C = *(s16 *)&local_Cb;
    D_00E8AD40 = (s16)(local_Cb - local_8);
    local_8 = D_00978738;
    D_00E8AD44 = *(s16 *)&local_8;
    local_Cb = D_009788E0[arg0].f14;
    D_00E8AD48 = *(s16 *)&local_Cb;
    D_00E8AD4C = (s16)(local_Cb - local_8);
    D_00E8AD50 = 0;
    D_00E8AD54 = 256;
    D_00978A8C = D_009788E0[arg0].f18;
    D_00978A90 = D_009788E0[arg0].f1C;
    D_00978BA0 = D_009788E0[arg0].f20;
    D_00978BA4 = D_009788E0[arg0].f24;
    D_00978AB8 = D_009788E0[arg0].f28;
    D_00978ABC = D_009788E0[arg0].f2C;
    D_00978AC0 = D_009788E0[arg0].f30;
}

/* @draft 0x0078F1F3 ff7 func_0078F1F3 */
void func_0078F1F3(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    S_0040AA70_m8 *local_4i;

    if (D_00E65D50) {
        local_4i = func_00675C8B();
        local_4i->f9A4 -= local_4i->f9A4 / 50.0f;
    }
    if (D_00E8AD50 < 0x1000) {
        local_8f = D_00E8AD50;
        local_Cf = D_00E8AD30;
        local_10d = D_00E8AD32;
        local_14i = D_00E8AD34;
        local_Cf *= local_8f;
        local_10d *= local_8f;
        local_14i *= local_8f;
        D_00978A3C = D_00E8AD20 + (local_Cf >> 12);
        D_00978A3E = D_00E8AD22 + (local_10d >> 12);
        D_00978A40 = D_00E8AD24 + (local_14i >> 12);
        local_Cf = D_00E8AD40;
        local_10d = D_00E8AD4C;
        local_Cf *= local_8f;
        local_10d *= local_8f;
        D_00978A6C = D_00E8AD38 + (local_Cf >> 12);
        D_00978738 = D_00E8AD44 + (local_10d >> 12);
        D_00E8AD50 += D_00E8AD54;
    } else {
        D_00978A3C = D_00E8AD28;
        D_00978A3E = D_00E8AD2A;
        D_00978A40 = D_00E8AD2C;
        D_00978A6C = D_00E8AD3C;
        D_00978738 = D_00E8AD48;
        D_00E8AD50 = 0;
        D_00E8AD58 = 0;
    }
}

/* @draft 0x0078F376 ff7 func_0078F376 */
void func_0078F376(void)
{
    int local_78h;
    u32 local_74j;
    int local_70j;
    int local_6Cj;
    int local_68g;
    int local_64h;
    int local_60h;
    int local_5Ch;
    int local_58e;
    int local_54f;
    int local_50f;
    int local_4Cf;
    int local_48c;
    int local_44d;
    int local_40e;
    int local_3Ce;
    int local_38b;
    int local_34c;
    int local_30p;
    int local_2Cc;
    int local_28a;
    int local_24a;
    int local_20n;
    int local_1Ca;
    int local_18o;
    int local_14o;
    int local_10l;
    int local_Ck;
    int local_8i;
    int local_4i;

    func_0078FB19((S_0078FB19_8 *)&D_00978A0C, (S_0078FB19_C *)&D_00978A24);
    func_007900A1((S_007900A1_8 *)&D_00978A0C, (S_007900A1_C *)&D_00978A14);
    func_0078FB19((S_0078FB19_8 *)&D_00978A54, (S_0078FB19_C *)&D_00978A5C);
    D_00978A94 = 0;
    local_8i = D_00978A24;
    local_Ck = D_00978A26;
    local_10l = D_00978A28;
    local_4i = D_00978A9C;
    local_8i = (local_8i * local_4i >> 12) + D_009789F8;
    local_Ck = (local_Ck * local_4i >> 12) + D_009789FC;
    local_10l = (local_10l * local_4i >> 12) + D_00978A00;
    local_1Ca = (0x800 - (local_10l >> 12)) / 64 * 64 + ((local_8i >> 12) + 0x800) / 64;
    local_18o = D_00EB9090[local_1Ca].f0E << 12;
    local_14o = D_00979BC0;
    if (local_8i < -0x800000 || (local_8i > (int)D_00800000 || (local_10l < -0x800000 || local_10l > (int)D_00800000))) {
        D_00978A94 |= 2;
    } else if (local_Ck >= local_18o) {
        if (D_00978A0C < 0) {
            if (D_00978A0C <= -16) {
                D_00978A0C += 16;
                D_00978A44 += 16;
            } else {
                D_00978A0C = 0;
                D_00978A44 = D_00978A0C;
            }
        }
        D_00978A94 |= 2;
    } else if (local_Ck < local_14o) {
        if (D_00978A0C > 0) {
            if (D_00978A0C >= 16) {
                D_00978A0C -= 16;
                D_00978A44 -= 16;
            } else {
                D_00978A0C = 0;
                D_00978A44 = D_00978A0C;
            }
        }
        D_009789F8 = local_8i;
        D_009789FC = local_14o;
        D_00978A00 = local_10l;
    } else {
        D_009789F8 = local_8i;
        D_009789FC = local_Ck;
        D_00978A00 = local_10l;
    }
    local_20n = D_00978A5C;
    local_24a = D_00978A5E;
    local_2Cc = D_00978A60;
    local_2Cc = 0;
    local_20n = local_2Cc;
    local_24a = (int)D_00410000 - D_009789FC >> 12;
    local_28a = -D_00978A54 % 0x1000;
    if (local_28a > 0 && local_28a < 0x400) {
        local_28a = func_00661FF8(local_28a);
        if (local_28a) {
            local_28a = ((int)D_00410000 - D_009789FC) / local_28a;
            if (local_28a < 0x7fff) {
                local_20n *= local_28a;
                local_24a *= local_28a;
                local_2Cc *= local_28a;
            }
        }
    }
    local_20n = (D_009789F8 >> 12) + local_20n;
    local_24a = (D_009789FC >> 12) + local_24a;
    local_2Cc = (D_00978A00 >> 12) + local_2Cc;
    D_00978A80 = local_20n;
    D_00978A82 = local_24a;
    D_00978A84 = local_2Cc;
    local_34c = D_009789F8 >> 12;
    local_38b = D_00978A00 >> 12;
    local_34c = (local_34c + 0x800) / 64;
    if (local_34c < 0) {
        local_34c = 0;
    }
    if (local_34c >= 64) {
        local_34c = 63;
    }
    local_38b = (0x800 - local_38b) / 64;
    if (local_38b < 0) {
        local_38b = 0;
    }
    if (local_38b >= 64) {
        local_38b = 63;
    }
    local_30p = local_38b * 64 + local_34c;
    D_00978A88 = local_30p;
    if (D_00EB9090[local_30p].f0A & 0x2000 && !(D_00EB9090[local_30p].f0A & 0x8000)) {
        local_44d = 0;
        local_40e = 0;
        local_3Ce = (D_009789FC >> 12) - D_00EB9090[local_30p].f0C;
        if (local_3Ce > -64 && local_3Ce < 0) {
            D_00EB9090[local_30p].f0A |= 0x8080;
            local_44d = 0x800;
            local_40e = D_00978700 * 6;
            D_00978A08 -= local_44d;
            D_00978710 += local_40e;
            func_00736F40(43, 64, 553, 0, 0, 0, 0, 0, 0);
        }
    }
    local_48c = 0;
    local_4Cf = D_00978A24;
    local_50f = D_00978A26;
    local_54f = D_00978A28;
    local_5Ch = D_00978A1C;
    local_60h = D_00978A1E;
    local_58e = D_00978A20;
    local_48c |= func_0078FBA7(local_4Cf + local_5Ch, local_50f + local_60h, local_54f + local_58e);
    local_48c |= func_0078FBA7(local_4Cf - local_5Ch, local_50f - local_60h, local_54f - local_58e);
    local_48c |= func_0078FBA7(-local_4Cf + local_5Ch, -local_50f + local_60h, -local_54f + local_58e);
    local_48c |= func_0078FBA7(-local_4Cf - local_5Ch, -local_50f - local_60h, -local_54f - local_58e);
    local_48c &= ~0x1;
    local_48c |= func_0078FBA7(local_4Cf, local_50f, local_54f);
    local_48c |= func_0078FBA7(local_4Cf * 2, local_50f * 2, local_54f * 2);
    local_48c |= func_0078FBA7(-local_4Cf, -local_50f, -local_54f);
    local_48c |= func_0078FBA7(-local_4Cf * 2, -local_50f * 2, -local_54f * 2);
    local_68g = D_00978A14;
    local_6Cj = D_00978A16;
    local_64h = D_00978A18;
    local_48c |= func_0078FBA7((local_4Cf + local_68g) / 2, (local_50f + local_6Cj) / 2, (local_54f + local_64h) / 2);
    local_48c |= func_0078FBA7((local_4Cf - local_68g) / 2, (local_50f - local_6Cj) / 2, (local_54f - local_64h) / 2);
    local_48c |= func_0078FBA7((-local_4Cf + local_68g) / 2, (-local_50f + local_6Cj) / 2, (-local_54f + local_64h) / 2);
    local_48c |= func_0078FBA7((-local_4Cf - local_68g) / 2, (-local_50f - local_6Cj) / 2, (-local_54f - local_64h) / 2);
    D_00978A94 |= local_48c;
    local_70j = 0;
    do {
        local_74j = D_00978AA4[local_70j];
        switch (local_74j >> 16 << 16) {
        case 0:
            local_74j = D_009786E8 | 0x10000;
            break;
        case 0x10000:
            local_78h = local_74j & 0xffff;
            local_78h--;
            if (local_78h <= 0) {
                local_74j = 0x20000;
            } else {
                local_74j = local_78h & 0xffff | 0x10000;
            }
        }
    } while (D_00978AA4[local_70j] = local_74j, (++local_70j) < 4);
}

/* @draft 0x0078FB19 ff7 func_0078FB19 */
void func_0078FB19(S_0078FB19_8 *arg0, S_0078FB19_C *arg1)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    s16 local_4i;

    local_8e = func_00661FF8(arg0->f00);
    local_4i = func_00661FBD(arg0->f00);
    local_10i = func_00661FF8(arg0->f02);
    local_Cd = func_00661FBD(arg0->f02);
    arg1->f00 = local_4i * local_10i >> 12;
    arg1->f02 = -local_8e;
    arg1->f04 = local_4i * local_Cd >> 12;
}

/* @draft 0x0078FBA7 ff7 func_0078FBA7 */
int func_0078FBA7(int arg0, int arg1, int arg2)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    arg0 *= 64;
    arg1 *= 64;
    arg2 *= 64;
    arg0 += D_009789F8;
    arg1 += D_009789FC;
    arg2 += D_00978A00;
    arg0 >>= 12;
    arg1 >>= 12;
    arg2 >>= 12;
    arg0 = (arg0 + 0x800) / 64;
    if (arg0 < 0) {
        arg0 = 0;
    }
    if (arg0 >= 64) {
        arg0 = 63;
    }
    arg2 = (0x800 - arg2) / 64;
    if (arg2 < 0) {
        arg2 = 0;
    }
    if (arg2 >= 64) {
        arg2 = 63;
    }
    local_8g = arg2 * 64 + arg0;
    local_10c = D_00978A88;
    local_18f = ((D_009789F8 >> 12) + 0x800) / 64;
    if (local_18f < 0) {
        local_18f = 0;
    }
    if (local_18f >= 64) {
        local_18f = 63;
    }
    local_Ch = (0x800 - (D_00978A00 >> 12)) / 64;
    if (local_Ch < 0) {
        local_Ch = 0;
    }
    if (local_Ch >= 64) {
        local_Ch = 63;
    }
    local_14d = local_Ch * 64 + local_18f;
    local_4i = 0;
    if (D_00EB9090[local_8g].f0A & 0x2000 && !(D_00EB9090[local_8g].f0A & 0x8000)) {
        local_1Ck = arg1 - D_00EB9090[local_8g].f0C;
        if (local_1Ck > -64 && local_1Ck < 0) {
            local_4i |= 4;
        }
    }
    if (D_00EB9090[local_8g].f0E < arg1) {
        local_4i |= 1;
    }
    return local_4i;
}

/* @draft 0x0078FD76 ff7 func_0078FD76 */
void func_0078FD76(S_0078FD76_8 *arg0)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    S_0078FD76_m4 *local_4i;

    D_009789F8 = arg0->f00 * 64 << 12;
    D_009789FC = arg0->f04 * 64 << 12;
    D_00978A00 = arg0->f08 * 64 << 12;
    D_00978A08 = arg0->f10;
    D_00978A0C = arg0->f14;
    D_00978A44 = D_00978A0C;
    D_00978A0E = arg0->f16;
    D_00978A46 = D_00978A0E;
    D_00978A10 = arg0->f18;
    D_00978A48 = D_00978A10;
    D_00978A56 = arg0->f16;
    D_00978A64 = arg0->f20;
    D_00978A68 = 0;
    local_4i = (S_0078FD76_m4 *)(arg0->f20 * 56 + (int)&D_009788E0[0].f00);
    D_00978A3C = local_4i->f00;
    D_00978A3E = local_4i->f04;
    D_00978A40 = local_4i->f08;
    D_00978A6C = local_4i->f10;
    D_00978A8C = local_4i->f18;
    D_00978738 = local_4i->f14;
    D_00978BA0 = local_4i->f20;
    D_00978BA4 = local_4i->f24;
    D_00978AB8 = local_4i->f28;
    D_00978ABC = local_4i->f2C;
    D_00978AC0 = local_4i->f30;
    local_8g = D_009789F8 >> 12;
    local_Ch = D_00978A00 >> 12;
    local_8g = (local_8g + 0x800) / 64;
    local_Ch = (0x800 - local_Ch) / 64;
    D_00978A88 = local_Ch * 64 + local_8g;
    D_00978A9C = D_00978770[D_00978A98];
    D_00978AA0 = (S_00795CD0_8 *)(arg0->f24 * 16 + (int)D_0097B3B8);
    local_10c = D_00978A3C - 512;
    D_00E8AD20 = local_10c;
    local_14d = D_00978A3C;
    D_00E8AD28 = local_14d;
    D_00E8AD30 = 512;
    local_10c = D_00978A3E;
    D_00E8AD22 = local_10c;
    local_14d = D_00978A3E;
    D_00E8AD2A = local_14d;
    D_00E8AD32 = 0x1000;
    local_10c = D_00978A40;
    D_00E8AD24 = local_10c;
    local_14d = D_00978A40;
    D_00E8AD2C = local_14d;
    D_00E8AD34 = 0;
    local_10c = 0x800;
    D_00E8AD38 = *(s16 *)&local_10c;
    local_14d = D_00978A6C;
    D_00E8AD3C = *(s16 *)&local_14d;
    D_00E8AD40 = (s16)(local_14d - local_10c);
    local_10c = 0x800;
    D_00E8AD44 = *(s16 *)&local_10c;
    local_14d = D_00978738;
    D_00E8AD48 = *(s16 *)&local_14d;
    D_00E8AD4C = (s16)(local_14d - local_10c);
    D_00E8AD50 = 0;
    D_00E8AD54 = 32;
    D_00E8AD58 = 1;
    local_18f = arg0->f1C;
    for (local_1Ck = 0; local_1Ck < 19; local_1Ck++) {
        D_00978770[local_1Ck] = local_18f * D_00978770[local_1Ck] / 16;
    }
}

/* @draft 0x007900A1 ff7 func_007900A1 */
void func_007900A1(S_007900A1_8 *arg0, S_007900A1_C *arg1)
{
    s16 local_78h;
    int local_74j;
    s16 local_70j;
    int local_6Cj;
    s16 local_68g;
    int local_64h;
    int local_60h;
    int local_5Ch;
    int local_58f;
    int unused_54p;
    int local_50c;
    int local_4Cf;
    int local_48d;
    int unused_44n;
    s16 local_40b[2];
    s16 local_3Cf[2];
    s16 local_38b[2];
    s16 local_34p[2];
    s16 local_30p;
    int unused_2Cn[3];
    int local_20a;
    int local_1Ca;
    int local_18o;
    int unused_14i;
    int local_10l;
    int local_Ck;
    int local_8i;
    int unused_4m;

    *(int *)&local_68g = func_00661FBD(arg0->f00 + 0x1000 & 0xfff);
    local_64h = func_00661FF8(arg0->f00 + 0x1000 & 0xfff);
    local_40b[0] = 0x1000;
    local_40b[1] = 0;
    local_3Cf[0] = 0;
    local_3Cf[1] = 0;
    local_38b[0] = local_68g;
    local_38b[1] = -local_64h;
    local_34p[0] = 0;
    local_34p[1] = local_64h;
    local_30p = local_68g;
    *(int *)&local_70j = func_00661FBD(arg0->f04 + 0x1000 & 0xfff);
    local_6Cj = func_00661FF8(arg0->f04 + 0x1000 & 0xfff);
    local_60h = local_70j;
    local_5Ch = *(s16 *)&local_6Cj;
    local_58f = 0;
    local_20a = (s16)-local_6Cj;
    local_1Ca = local_70j;
    local_18o = 0;
    local_50c = 0;
    local_4Cf = 0;
    local_48d = 0x1000;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_60h, (S_00661763_10 *)(int)&local_10l);
    local_60h = local_10l;
    local_5Ch = local_Ck;
    local_58f = local_8i;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_20a, (S_00661763_10 *)(int)&local_10l);
    local_20a = local_10l;
    local_1Ca = local_Ck;
    local_18o = local_8i;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_50c, (S_00661763_10 *)(int)&local_10l);
    local_50c = local_10l;
    local_4Cf = local_Ck;
    local_48d = local_8i;
    *(int *)&local_78h = func_00661FBD(arg0->f02 + 0x1000 & 0xfff);
    local_74j = func_00661FF8(arg0->f02 + 0x1000 & 0xfff);
    local_40b[0] = local_78h;
    local_40b[1] = 0;
    local_3Cf[0] = local_74j;
    local_3Cf[1] = 0;
    local_38b[0] = 0x1000;
    local_38b[1] = 0;
    local_34p[0] = -local_74j;
    local_34p[1] = 0;
    local_30p = local_78h;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_60h, (S_00661763_10 *)(int)&local_10l);
    arg1->f00 = local_10l;
    arg1->f02 = local_Ck;
    arg1->f04 = local_8i;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_20a, (S_00661763_10 *)(int)&local_10l);
    arg1->f08 = local_10l;
    arg1->f0A = local_Ck;
    arg1->f0C = local_8i;
    func_00661763((S_005D2B8F_C *)(int)local_40b, (P_00A21A58 *)(int)&local_50c, (S_00661763_10 *)(int)&local_10l);
    arg1->f10 = local_10l;
    arg1->f12 = local_Ck;
    arg1->f14 = local_8i;
}

/* @draft 0x0079032E ff7 func_0079032E */
void func_0079032E(void)
{
    S_0079032E_mFC *local_FCd;
    S_0079032E_mF8 *local_F8a;
    S_0079032E_mF4 *local_F4b;
    S_00796340_m160 *local_F0b;
    float local_ECb;
    int local_E8o;
    int local_E4p;
    float local_E0p;
    int local_DCp;
    int local_D8m;
    int local_D4n;
    int local_D0o;
    float local_CC;
    float local_C8k;
    float local_C4;
    int local_C0m[16];
    int local_80a;
    int local_7Cd;
    int local_78a;
    int local_74b[16];
    float local_34p;
    float local_30p;
    float local_2Cd;
    float local_28a;
    int local_24n;
    int local_20n;
    int local_1C;
    float local_18o;
    float local_14;
    int local_10l;
    int local_Cl;
    float local_8i;
    int local_4i;

    local_4i = -1;
    func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_74b);
    func_0067C95F((int)local_74b, (int)local_C0m);
    local_CC = (float)(D_009789F8 >> 12);
    local_D8m = *(int *)&local_CC;
    local_E4p = local_D8m;
    local_C4 = (float)(D_00978A00 >> 12);
    local_D0o = *(int *)&local_C4;
    local_DCp = local_D0o;
    local_7Cd = D_00EB9090[D_00978A88].f00;
    local_78a = D_009789FC >> 12;
    local_80a = local_7Cd % 64;
    if (local_7Cd - local_80a < local_78a) {
        local_80a = local_7Cd - local_78a;
    }
    while (local_7Cd > local_78a) {
        local_E0p = (float)local_7Cd;
        local_7Cd -= local_80a;
        local_80a = local_7Cd - local_78a;
        if (local_80a > 64) {
            local_80a = 64;
        }
        if (local_7Cd <= local_78a) {
            local_7Cd = local_78a;
        }
        local_C8k = (float)local_7Cd;
        local_D4n = *(int *)&local_C8k;
        func_0066C8B0((int)local_C0m, (int)&local_E4p, (int)&local_34p);
        if (local_28a > 0.0f) {
            func_0066C8B0((int)local_C0m, (int)&local_D8m, (int)&local_24n);
            if (local_18o > 0.0f) {
                func_0066C8B0((int)local_C0m, (int)&local_CC, (int)&local_14);
                if (local_8i > 0.0f) {
                    local_14 = 2.0f * local_8i + local_14;
                    for (local_E8o = 0; local_E8o < 3; local_E8o++) {
                        local_ECb = 1.0f / *(float *)((char *)&local_28a + local_E8o * 16);
                        *(float *)((char *)&local_34p + local_E8o * 16) *= local_ECb;
                        *(float *)((char *)&local_30p + local_E8o * 16) *= local_ECb;
                        *(float *)((char *)&local_2Cd + local_E8o * 16) *= local_ECb;
                    }
                    if (func_0066E115(2, D_00E65DA0)) {
                        local_F0b = (S_00796340_m160 *)D_00E65DA0->f70;
                        local_F0b->f00 = *(int *)&local_34p;
                        local_F0b->f04 = *(int *)&local_30p;
                        local_F0b->f08 = *(int *)&local_2Cd;
                        local_F0b->f0C = *(int *)&local_28a;
                        local_F0b->f10 = local_4i;
                        local_F4b = (S_0079032E_mF4 *)((int)D_00E65DA0->f70 + 32);
                        local_F4b->f00 = local_24n;
                        local_F4b->f04 = local_20n;
                        local_F4b->f08 = local_1C;
                        local_F4b->f0C = *(int *)&local_18o;
                        local_F4b->f10 = local_4i;
                        local_F8a = (S_0079032E_mF8 *)((int)D_00E65DA0->f70 + 64);
                        local_F8a->f00 = local_24n;
                        local_F8a->f04 = local_20n;
                        local_F8a->f08 = local_1C;
                        local_F8a->f0C = *(int *)&local_18o;
                        local_F8a->f10 = local_4i;
                        local_FCd = (S_0079032E_mFC *)((int)D_00E65DA0->f70 + 96);
                        local_FCd->f00 = *(int *)&local_14;
                        local_FCd->f04 = local_10l;
                        local_FCd->f08 = local_Cl;
                        local_FCd->f0C = *(int *)&local_8i;
                        local_FCd->f10 = local_4i;
                    }
                }
            }
        }
    }
}
