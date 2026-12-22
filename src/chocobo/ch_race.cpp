#include "game.h"

/* @draft 0x007684F0 ff7 func_007684F0 */
int func_007684F0(int arg0)
{
    if (!arg0) {
        return 990;
    }
    return 800;
}

/* @draft 0x00768507 ff7 func_00768507 */
void func_00768507(void)
{
    S_00768507_m134 *local_134m;
    int unused_130j[3];
    int local_124n;
    int unused_120k[2];
    u8 *local_118k;
    int unused_114l;
    int local_110m;
    int local_10Cm;
    int local_108j;
    int local_104k;
    int local_100k;
    int local_FCn;
    int local_F8k;
    int local_F4l;
    int local_F0l;
    int local_ECl;
    s16 local_E8j;
    int local_E4j;
    int local_E0g;
    S_00768507_mDC *local_DC;
    int local_D8h;
    int local_D4;
    int local_D0f;
    int unused_CCd;
    S_0040AA70_m8 *local_C8f;
    int local_C4g[45];
    float local_10l;
    float local_Ck;
    float local_8i;
    int local_4i;

    local_C8f = func_00675C8B();
    for (local_E8j = 0; local_E8j < 6; local_E8j++) {
        local_DC = (S_00768507_mDC *)(local_E8j * 164 + (int)&D_00E62740[0].f00);
        local_DC->f7C = local_E8j * 224 / 6 + 16;
    }
    for (local_E8j = 0; local_E8j < 40; local_E8j++) {
        local_F8k = rand() % 6;
        local_FCn = rand() % 6;
        local_100k = D_00E62740[local_F8k].f7C;
        D_00E62740[local_F8k].f7C = D_00E62740[local_FCn].f7C;
        D_00E62740[local_FCn].f7C = local_100k;
    }
    for (local_E8j = 0; local_E8j < 6; local_E8j++) {
        local_DC = (S_00768507_mDC *)(local_E8j * 164 + (int)&D_00E62740[0].f00);
        if (D_00E62710 && !local_E8j) {
            local_DC->f58 = D_00DB20CE + D_00DB20CF * 256;
            local_DC->f56 = D_00DB20D0 + D_00DB20D1 * 256;
            local_DC->f5E = D_00DB20D2;
            local_DC->f62 = D_00DB20D3;
            local_DC->f06 = rand() % 4;
            local_DC->f6C = D_00DB20DE + D_00DB20DF * 256;
            local_DC->f68 = local_DC->f6C;
            local_DC->f60 = 1;
            local_DC->f4C = D_00DB20D6;
            local_DC->f5C = local_DC->f64 / 10;
            switch (D_00DB20D5) {
            case 1:
                local_DC->f86 = 1;
                break;
            case 2:
                local_DC->f86 = 2;
                break;
            case 3:
            case 4:
                local_DC->f86 = 0;
                break;
            default:
                local_DC->f86 = 3;
            }
            local_DC->f64 = D_00DB20D4;
        } else {
            local_DC->f58 = D_0096BAA0[D_00DB20DB].f00 + rand() % D_0096BAA0[D_00DB20DB].f02;
            local_DC->f56 = D_0096BAA0[D_00DB20DB].f04 + rand() % D_0096BAA0[D_00DB20DB].f06;
            local_DC->f5E = 50;
            local_DC->f62 = 100;
            local_DC->f06 = rand() % 4;
            local_DC->f6C = D_0096BAA0[D_00DB20DB].f00 + rand() % 300;
            local_DC->f68 = local_DC->f6C;
            local_DC->f60 = 1;
            local_DC->f4C = rand() & 7 ? 0 : 2;
            local_DC->f5C = local_DC->f64 / 10;
            local_DC->f86 = 3;
            local_DC->f64 = (rand() & 1) * 50 + 50;
        }
        if (local_DC->f64 < 40) {
            local_DC->f52 = 3;
            local_DC->f66 = (40 - local_DC->f64) / 10;
        } else if (local_DC->f64 < 60) {
            local_DC->f52 = 2;
            local_DC->f66 = (60 - local_DC->f64) / 5;
        } else if (local_DC->f64 < 80) {
            local_DC->f52 = 1;
            local_DC->f66 = (80 - local_DC->f64) / 5;
        } else {
            local_DC->f52 = 0;
            local_DC->f66 = (110 - local_DC->f64) / 5;
        }
        local_DC->f5C = local_DC->f64 / 8;
        local_DC->f98 = D_00E62714->f04;
        local_DC->f82 = local_E8j;
        local_DC->f04 = local_DC->f56 / 2;
        local_DC->f4E = local_DC->f56;
        local_DC->f00 = 10;
        local_DC->f02 = 11;
        local_DC->f84 = 0;
        local_DC->f9A = 0xffff;
        local_DC->fA0 = 0;
        local_DC->f9E = 0;
        local_DC->f9C = 0;
        local_DC->fA2 = 0;
        local_F4l = 256 - local_DC->f7C;
        local_DC->f96 = local_DC->f7C;
        local_DC->f10 = (D_00E62BE4[local_DC->f00].f00 * local_DC->f7C + D_00E62BE4[local_DC->f00].f08 * local_F4l) / 256;
        local_DC->f12 = (D_00E62BE4[local_DC->f00].f02 * local_DC->f7C + D_00E62BE4[local_DC->f00].f0A * local_F4l) / 256;
        local_DC->f14 = (D_00E62BE4[local_DC->f00].f04 * local_DC->f7C + D_00E62BE4[local_DC->f00].f0C * local_F4l) / 256;
        local_DC->f40 = local_DC->f10;
        local_DC->f42 = local_DC->f12;
        local_DC->f44 = local_DC->f14;
        local_DC->f28 = (D_00E62BE4[local_DC->f02].f00 * local_DC->f7C + D_00E62BE4[local_DC->f02].f08 * local_F4l) / 256;
        local_DC->f2A = (D_00E62BE4[local_DC->f02].f02 * local_DC->f7C + D_00E62BE4[local_DC->f02].f0A * local_F4l) / 256;
        local_DC->f2C = (D_00E62BE4[local_DC->f02].f04 * local_DC->f7C + D_00E62BE4[local_DC->f02].f0C * local_F4l) / 256;
        local_DC->f30 = 0;
        local_DC->f32 = 0;
        local_DC->f34 = 0;
        local_DC->f38 = 0;
        local_DC->f3A = 0;
        local_DC->f3C = 0;
        local_DC->f32 = func_0077316F((S_0077316F_8 *)((int)D_00E62BE4 + 0xc000), (S_0077316F_C *)((int)D_00E62BE4 + 0xc018));
        local_DC->f70 = 0;
        local_DC->f72 = 0;
        local_DC->f76 = local_DC->f04 / D_00E62604;
        local_DC->f7E = 0;
        local_DC->f80 = 0;
        local_D8h = local_DC->f28 - local_DC->f10;
        local_D4 = local_DC->f2A - local_DC->f12;
        local_D0f = local_DC->f2C - local_DC->f14;
        func_00663370((P_00A21A58 *)(int)&local_D8h, (P_00A21A58 *)(int)&local_D8h);
        local_DC->f3A = func_007730F0(local_D8h, local_D0f);
        local_DC->f32 = local_DC->f3A;
    }
    if (D_00DB20DA) {
        local_108j = D_00E627F4;
        local_104k = D_00E627F8;
        local_110m = D_00E6280C;
        local_10Cm = D_00E62810;
        *(Block164 *)D_00E627E4 = *(Block164 *)D_00E62740;
        D_00E627F4 = local_108j;
        D_00E627F8 = local_104k;
        D_00E62824 = local_108j;
        D_00E62828 = local_104k;
        D_00E6280C = local_110m;
        D_00E62810 = local_10Cm;
        D_00E62850 += D_00E62850 / 4;
        D_00E6284C += D_00E6284C / 4;
        D_00E6283A += D_00E6283A / 10;
        D_00E6283C += D_00E6283C / 10;
        D_00E62842 = 100;
        D_00E62848 = 100;
        D_00E62874 = 2;
        D_00E627EA = 3;
        D_00E6286A = 0;
        D_00E62874 = 9;
        D_00E62876 = 1;
    }
    for (local_E4j = 0; local_E4j < 45; local_E4j++) {
        local_C4g[local_E4j] = local_E4j;
    }
    for (local_E4j = 0; local_E4j < 200; local_E4j++) {
        local_ECl = rand() % 45;
        local_E0g = rand() % 45;
        local_F0l = local_C4g[local_ECl];
        local_C4g[local_ECl] = local_C4g[local_E0g];
        local_C4g[local_E0g] = local_F0l;
    }
    for (local_E8j = 0; local_E8j < 6; local_E8j++) {
        if (D_00DB20DA && local_E8j == 1) {
            for (local_124n = 0; local_124n < 8; local_124n++) {
                *(u8 *)((char *)D_00E62740 + local_E8j * 164 + local_124n + 136) = D_0096DF68[local_124n];
            }
        } else {
            local_118k = (u8 *)(local_C4g[local_E8j] * 7 + (int)D_0096E318);
            for (local_124n = 0; local_124n < 6; local_124n++) {
                *(u8 *)((char *)D_00E62740 + local_E8j * 164 + local_124n + 136) = *local_118k;
                local_118k++;
            }
            *(u8 *)((char *)D_00E62740 + local_E8j * 164 + local_124n + 136) = 255;
            if (D_00E62710 && local_E8j) {
                func_00769637(local_E8j, 0, 0);
            }
        }
    }
    if (D_00E62710) {
        *(int *)((char *)D_00E62740 + 136) = *(int *)D_00DB20C4;
        D_00E62740[0].f8C = D_00DB20C8;
        D_00E62740[0].f8E = 255;
    }
    for (local_E8j = 0; local_E8j < 6; local_E8j++) {
        local_DC = (S_00768507_mDC *)(local_E8j * 164 + (int)&D_00E62740[0].f00);
        local_134m = (S_00768507_m134 *)((int)D_00E62FD0 + local_DC->f90 * 60);
        if (D_00DB20DA && local_E8j == 1) {
            continue;
        }
        if (D_00E62710 && !local_E8j) {
            continue;
        }
        switch (local_DC->f06) {
        case 0:
            local_134m->f08 = 0;
            local_134m->f07 = 0;
            local_134m->f06 = 0;
            local_8i = (float)local_134m->f06 / 256.0f;
            local_Ck = (float)local_134m->f07 / 256.0f;
            local_10l = (float)local_134m->f08 / 256.0f;
            local_4i = 0x3f800000;
            func_006844B0((int)&local_10l, local_134m->f34->fB4, (int)local_C8f);
            break;
        case 1:
            local_134m->f06 = 64;
            local_134m->f07 = 64;
            local_134m->f08 = 0;
            local_8i = (float)local_134m->f06 / 256.0f;
            local_Ck = (float)local_134m->f07 / 256.0f;
            local_10l = (float)local_134m->f08 / 256.0f;
            local_4i = 0x3f800000;
            func_006844B0((int)&local_10l, local_134m->f34->fB4, (int)local_C8f);
            break;
        case 2:
            local_134m->f06 = 64;
            local_134m->f07 = 16;
            local_134m->f08 = 0;
            local_8i = (float)local_134m->f06 / 256.0f;
            local_Ck = (float)local_134m->f07 / 256.0f;
            local_10l = (float)local_134m->f08 / 256.0f;
            local_4i = 0x3f800000;
            func_006844B0((int)&local_10l, local_134m->f34->fB4, (int)local_C8f);
            break;
        case 3:
            local_134m->f06 = 0;
            local_134m->f07 = 16;
            local_134m->f08 = 64;
            local_8i = (float)local_134m->f06 / 256.0f;
            local_Ck = (float)local_134m->f07 / 256.0f;
            local_10l = (float)local_134m->f08 / 256.0f;
            local_4i = 0x3f800000;
            func_006844B0((int)&local_10l, local_134m->f34->fB4, (int)local_C8f);
        }
    }
}

/* @draft 0x00769637 ff7 func_00769637 */
void func_00769637(int arg0, int arg1, int arg2)
{
    func_0076965C(arg0, arg1);
    func_0076965C(arg0, arg2);
}

/* @draft 0x0076965C ff7 func_0076965C */
void func_0076965C(int arg0, int arg1)
{
    S_0076965C_m4 *local_4i;

    local_4i = (S_0076965C_m4 *)(arg0 * 164 + (int)&D_00E62740[0].f00);
    switch (arg1) {
    case 1:
        local_4i->f98 = D_00E62714->f04 + 20;
        break;
    case 2:
        local_4i->f6C += local_4i->f6C * 4 / 3;
        local_4i->f68 = local_4i->f6C;
        break;
    case 3:
        local_4i->f98 = D_00E62714->f04 - 20;
        break;
    case 4:
        local_4i->f4C = 2;
        break;
    case 5:
        local_4i->f9A = 0;
        break;
    case 6:
        local_4i->f64 = 100;
        local_4i->f52 = 0;
        local_4i->f06 = 3;
        break;
    case 7:
        local_4i->f9C = 0xffff;
        break;
    case 8:
        local_4i->f6C /= 2;
        local_4i->f68 = local_4i->f6C;
        break;
    case 9:
        local_4i->f86 &= 2;
        break;
    case 10:
        local_4i->f86 &= 1;
        break;
    case 11:
        local_4i->fA0 = 0xffff;
        if (rand() & 1) {
            local_4i->f6C /= 2;
        }
        break;
    case 12:
        local_4i->fA2 = 0xffff;
        break;
    case 13:
        local_4i->f52 = 3;
    }
}

/* @draft 0x00769818 ff7 func_00769818 */
void func_00769818(void)
{
    int local_3Ck;
    int local_38f[6];
    int local_20e;
    int local_1Cc;
    int local_18o[5];
    int local_4i;

    for (local_1Cc = 0; local_1Cc < 6; local_1Cc++) {
        local_38f[local_1Cc] = D_00E62740[local_1Cc].f00;
        local_18o[local_1Cc] = local_1Cc;
    }
    for (local_1Cc = 0; local_1Cc < 6; local_1Cc++) {
        for (local_20e = local_1Cc; local_20e < 6; local_20e++) {
            if (local_38f[local_1Cc] < local_38f[local_20e]) {
                local_3Ck = local_38f[local_1Cc];
                local_38f[local_1Cc] = local_38f[local_20e];
                local_38f[local_20e] = local_3Ck;
                local_3Ck = local_18o[local_1Cc];
                local_18o[local_1Cc] = local_18o[local_20e];
                local_18o[local_20e] = local_3Ck;
            }
        }
    }
    for (local_1Cc = 0; local_1Cc < 6; local_1Cc++) {
        D_00E62740[local_18o[local_1Cc]].f82 = local_1Cc;
    }
    D_00E644D4 = local_4i;
    for (local_1Cc = 0; local_1Cc < 6; local_1Cc++) {
        func_00769964(local_1Cc);
    }
    if (D_00E62710) {
        func_0076BBF5(1);
    } else {
        func_0076BBF5(0);
    }
}

/* @draft 0x00769964 ff7 func_00769964 */
void func_00769964(s16 arg0)
{
    int local_50i;
    int local_4Cm;
    int local_48g;
    int local_44h;
    int local_40f;
    int local_3C;
    int unused_38p;
    S_00769964_m34 *local_34;
    int local_30e;
    S_00769964_m2C *local_2Ce;
    s16 local_28c[4];
    int local_20p;
    S_00769964_m1C *local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    S_00769964_m8 *local_8i;
    int local_4i;

    local_8i = (S_00769964_m8 *)(arg0 * 164 + (int)&D_00E62740[0].f00);
    if (!D_00E626E0) {
        local_8i->f80 = 3;
        local_8i->f76 = 256;
        local_8i->f04 = 10;
    } else if (local_8i->f04) {
        func_00769F88(arg0);
        local_8i->f76 = local_8i->f04 / D_00E62604;
    } else {
        D_00E626C8++;
        if (D_00DB20DA && local_8i->f92 == 1) {
            switch (local_8i->f70) {
            case 1:
                local_8i->f80 = 2;
                break;
            case 2:
                local_8i->f80 = 3;
                break;
            default:
                local_8i->f80 = 4;
            }
        } else {
            switch (local_8i->f70) {
            case 1:
                local_8i->f80 = 2;
                break;
            case 6:
                local_8i->f80 = 4;
                break;
            default:
                local_8i->f80 = 3;
            }
        }
        local_8i->f76 = 256;
    }
    local_8i->f72 += local_8i->f76;
    local_8i->f74 += local_8i->f76;
    local_1Cc = (S_00769964_m1C *)((int)D_00E62FD0 + local_8i->f92 * 60);
    local_2Ce = (S_00769964_m2C *)((int)D_00E62FD0 + local_8i->f90 * 60);
    if (local_8i->f72 >> 8 >= D_00960280[local_8i->f80]) {
        if (local_8i->f78 != local_8i->f80) {
            local_8i->f78 = local_8i->f80;
            local_8i->f72 = 0;
        } else {
            local_8i->f72 &= 0xff;
        }
    }
    for (local_18a = 0; local_18a < 6; local_18a++) {
        if (local_18a == arg0) {
            continue;
        }
        local_34 = (S_00769964_m34 *)(local_18a * 164 + (int)&D_00E62740[0].f00);
        local_14n = local_8i->f10 - local_34->f10;
        local_20p = local_8i->f14 - local_34->f14;
        local_14n = func_006631F6(local_14n * local_14n + local_20p * local_20p);
        if (local_14n < 150) {
            if (local_34->f7E) {
                local_34->f04 = local_8i->f04;
                local_8i->f04 = 10;
            }
            if (!local_34->f04 || !local_8i->f04) {
                continue;
            }
            local_44h = local_8i->f10 - local_34->f10;
            local_40f = 0;
            local_3C = local_8i->f14 - local_34->f14;
            local_4Cm = 0x80000 / local_34->f04;
            func_00663370((P_00A21A58 *)(int)&local_44h, (P_00A21A58 *)(int)&local_44h);
            local_30e = 0x80000 / local_8i->f04;
            local_48g = func_007730F0(local_44h, local_3C);
            if (!local_8i->f92 && local_8i->f94 < 0) {
                local_8i->f94 = 30;
                local_50i = 127 - (D_00E625E8[arg0] >> 5);
                D_00E62C4C->f00 = 163;
                D_00E62C4C->f04 = local_50i;
                func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, 0, 0, 0, 0, 0, 0, 0);
                D_00E62C4C->f00 = 43;
                D_00E62C4C->f04 = local_8i->f7C / 2;
                D_00E62C4C->f08 = (rand() & 1) + 276;
                func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, D_00E62C4C->f08, 0, 0, 0, 0, 0, 0);
            }
            if (local_4Cm) {
                local_8i->f10 += func_00661FF8(local_48g) / local_4Cm;
                local_8i->f14 += -func_00661FBD(local_48g) / local_4Cm;
                local_8i->f04 -= local_8i->f04 / 8;
                if (local_8i->f04 < 100) {
                    local_8i->f04 = 100;
                }
            }
            if (local_30e) {
                local_34->f10 -= func_00661FF8(local_48g) / local_30e;
                local_34->f14 -= -func_00661FBD(local_48g) / local_30e;
            }
        }
        if (local_8i->f4C == 2 && local_14n < 170) {
            rand();
            if (0) {
                local_8i->f48 = 4;
            }
        }
    }
    D_00E62608[arg0] = 0;
    local_10o = func_00662B3D((P_009E5084 *)((int)local_8i + 16), (S_00662B3D_C *)(int)local_28c, (int *)(int)&local_4i, (int *)(int)&local_Ck);
    if (local_10o < 0x898 && (local_28c[0] > -20 && (local_28c[0] < 350 && (local_28c[1] > 0 && local_28c[1] < 320)))) {
        local_2Ce->f24 = 0;
        local_1Cc->f24 = 0;
        local_1Cc->f0A = 256 - (local_8i->f32 >> 4);
        local_2Ce->f0A = local_1Cc->f0A;
        local_1Cc->f00 = local_8i->f10;
        local_2Ce->f00 = local_1Cc->f00;
        local_1Cc->f02 = local_8i->f12;
        local_2Ce->f02 = local_1Cc->f02;
        local_1Cc->f04 = local_8i->f14;
        local_2Ce->f04 = local_1Cc->f04;
        D_00E62608[arg0] = 1;
        D_00E625E8[arg0] = local_10o;
    }
}

/* @draft 0x00769F88 ff7 func_00769F88 */
void func_00769F88(s16 arg0)
{
    int local_94h;
    int local_90h;
    int local_8Cl;
    int local_88i;
    int local_84f;
    int unused_80n;
    int local_7Ck;
    int local_78g;
    int local_74h;
    int unused_70m;
    int local_6Ch;
    int local_68f;
    int local_64f;
    int local_60c;
    int local_5Cf;
    int unused_58o;
    int local_54d;
    s16 local_50d;
    S_00769F88_m4C *local_4Cd;
    int local_48a;
    int local_44b;
    int local_40c;
    int unused_3Cp;
    S_00769F88_m38 *local_38;
    int local_34p;
    int local_30a;
    int local_2Cd;
    int local_28n;
    S_00769F88_m24 *local_24n;
    int local_20n;
    int local_1C;
    int local_18o;
    int unused_14h;
    int local_10l;
    int local_Cl;
    int local_8i;
    int unused_4m;

    local_24n = (S_00769F88_m24 *)(arg0 * 164 + (int)&D_00E62740[0].f00);
    if (local_24n->f7E) {
        local_24n->f04 -= (local_24n->f70 + 1) * 80 + local_24n->f04 / 64;
        if (local_24n->f04 < 100) {
            local_24n->f04 = 0;
        } else {
            local_24n->f80 = 0;
            local_24n->f48 = 0;
            if (local_24n->f4C == 2) {
                local_24n->f72 = 0;
                local_24n->f80 = 1;
                local_24n->f04 -= 50;
            }
        }
    }
    local_2Cd = local_24n->f04;
    local_38 = (S_00769F88_m38 *)((int)D_00E62BE4 + local_24n->f02 * 24);
    local_4Cd = (S_00769F88_m4C *)((int)D_00E62BE4 + local_24n->f02 * 24 + 8);
    local_10l = local_4Cd->f00 - local_38->f00;
    local_Cl = 0;
    local_8i = local_4Cd->f04 - local_38->f04;
    local_20n = local_24n->f10 - local_38->f00;
    local_1C = 0;
    local_18o = local_24n->f14 - local_38->f04;
    func_0066365F((P_00A97BB4 *)(int)&local_10l, (P_00A97BB4 *)(int)&local_20n, (P_00A21A58 *)(int)&local_10l);
    if (local_Cl >= 0) {
        local_24n->f84 = 0;
        local_30a = local_24n->f00 + 20;
        for (local_28n = local_24n->f00 - 5; local_28n < local_30a; local_28n++) {
            local_34p = (local_28n + D_00E626CC) % D_00E626CC;
            local_38 = (S_00769F88_m38 *)((int)D_00E62BE4 + local_34p * 24);
            local_4Cd = (S_00769F88_m4C *)((int)D_00E62BE4 + local_34p * 24 + 8);
            local_10l = local_4Cd->f00 - local_38->f00;
            local_Cl = 0;
            local_8i = local_4Cd->f04 - local_38->f04;
            local_20n = local_24n->f10 - local_38->f00;
            local_1C = 0;
            local_18o = local_24n->f14 - local_38->f04;
            func_0066365F((P_00A97BB4 *)(int)&local_10l, (P_00A97BB4 *)(int)&local_20n, (P_00A21A58 *)(int)&local_10l);
            if (local_Cl < 0) {
                break;
            }
        }
        local_24n->f00 = local_24n->f02;
        local_24n->f02 = local_34p + D_00E626CC;
        local_24n->f02 = local_24n->f02 % D_00E626CC;
        if (arg0 || (!D_00E62710 || local_24n->f60)) {
            if (rand() < 0x1388) {
                switch (local_24n->f06) {
                case 3:
                    if (local_24n->f98 < local_24n->f00) {
                        local_24n->f7C = (local_24n->f7C * 7 + local_24n->f96) / 8;
                    }
                case 0:
                    for (local_28n = 0; local_28n < 6; local_28n++) {
                        if (!D_00E62740[local_28n].f82) {
                            break;
                        }
                    }
                    if (local_28n != arg0) {
                        if (D_00E62740[local_28n].f82 - local_24n->f82 > 30) {
                            local_24n->f5A = 10;
                        } else if (local_24n->f4E > local_24n->f56 * 5 / 4) {
                            local_24n->f5A = 0xfffb;
                        } else if (local_24n->f4E < local_24n->f56) {
                            local_24n->f5A = 3;
                        } else {
                            local_24n->f5A = 0;
                        }
                    }
                    break;
                case 1:
                    if (D_00E644D4 == arg0) {
                        if (!local_24n->f48) {
                            local_24n->f48 = rand() & 0x28;
                        }
                    } else if (local_24n->f4E > local_24n->f56 * 5 / 4) {
                        local_24n->f5A = 0xfffb;
                    } else if (local_24n->f4E < local_24n->f56 * 9 / 10) {
                        local_24n->f5A = 3;
                    } else {
                        local_24n->f5A = 0;
                    }
                    break;
                case 2:
                    if (local_24n->f68 > local_24n->f6C / 3) {
                        local_24n->f5A = 20;
                        if (local_24n->f98 > local_24n->f00 && local_24n->f9A) {
                            local_24n->f48 = 10;
                        }
                    } else if (local_24n->f4E > local_24n->f56 * 10 / 9) {
                        local_24n->f5A = 0xfff6;
                    } else {
                        local_24n->f5A = 2;
                    }
                }
                if (local_24n->f98 < local_24n->f00 && local_24n->f06 != 2) {
                    if (local_24n->f9A) {
                        local_24n->f48 = 50;
                    }
                    if (local_24n->f48) {
                        D_00E626D0 = -1;
                    }
                    local_24n->f7C = (local_24n->f7C * 7 + local_24n->f96) / 8;
                }
            }
            local_24n->f4A = (local_24n->f4A + local_24n->f7C) / 2;
        } else {
            if (local_24n->f98 < local_24n->f00 && local_24n->f48) {
                D_00E626D0 = -1;
            }
            if (local_24n->f68 > 0 && !local_24n->f7E) {
                if (D_00E62C08 & 0x80) {
                    local_24n->f5A = 2;
                }
                if (D_00E62C08 & 0x40) {
                    local_24n->f5A = 0xfffe;
                }
                if (D_00E62C08 & 0x20 && local_24n->f68 > 0) {
                    local_24n->f48 = 2;
                }
            }
        }
        if ((rand() & 0x3f) < local_24n->f62 && !local_24n->f48) {
            local_24n->f4E += local_24n->f4E * local_24n->f5A / 100;
            local_28n = local_24n->f56 * 5 / 4;
            if (local_24n->f4E > local_28n) {
                local_24n->f4E = local_28n;
            }
            if (local_24n->f68 < 0) {
                local_24n->f4E = local_24n->f56;
            }
            if (local_24n->f4E > local_24n->f56) {
                local_24n->f68 -= (local_24n->f4E - local_24n->f56) / 128;
            }
            if (local_24n->f5A > 0) {
                local_24n->f5A--;
            } else if (local_24n->f5A < 0) {
                local_24n->f5A++;
            }
        }
        if (local_24n->f48) {
            local_24n->f48--;
            if (local_24n->f48 < 0) {
                local_24n->f48 = 0;
            }
            local_24n->f68 -= local_24n->f6C / 300;
            if (local_24n->f68 <= 0) {
                local_24n->f48 = 0;
                local_24n->f68 = 0;
            }
            if (!local_24n->f48) {
                local_24n->f80 = 0;
            } else {
                local_24n->f80 = 1;
            }
            if (local_24n->fA0 && D_00E62BC0 < 150) {
                local_24n->f54 = 0x157c;
            } else {
                local_24n->f54 = local_24n->f58;
            }
        } else if (local_24n->fA2) {
            local_24n->f54 = local_24n->f56;
        } else {
            local_24n->f54 += (local_24n->f4E - local_24n->f54) * local_24n->f5E / 100;
        }
        if (local_24n->f82 > 1 && local_24n->f4C == 1) {
            local_24n->f54 = local_24n->f54 * 9 / 10;
        }
        if (!local_24n->f60 && D_00E62710) {
            if ((rand() & 0x3f) < local_24n->f62) {
                if (D_00E62C08 & 0x8000) {
                    local_24n->f7C += local_24n->f66 + local_24n->f62 / 32;
                }
                if (D_00E62C08 & 0x2000) {
                    local_24n->f7C -= local_24n->f66 + local_24n->f62 / 32;
                }
            }
            if (D_00E62C08 & 0xffff && local_24n->f62 < (rand() & 0x1f)) {
                local_28n = 25 - local_24n->f62 / 2;
                local_24n->f7C += ((rand() & 3) - 1) * local_28n;
                if (local_24n->f68 > 0 && !(rand() & 7)) {
                    local_24n->f68 -= local_24n->f6C / 500;
                    if (local_24n->f4C == 2) {
                        local_24n->f48 = 10;
                    } else {
                        local_24n->f04 -= local_24n->f04 / 4;
                    }
                }
            }
        } else {
            local_28n = *(u8 *)((char *)D_00E62714->f34 + local_24n->f00 * 8 + local_24n->f52);
            local_28n -= local_24n->f7C;
            if (local_28n < 0) {
                if (-local_28n > local_24n->f66) {
                    local_28n = -local_24n->f66 + local_24n->f50;
                }
            } else if (local_28n > local_24n->f66) {
                local_28n = local_24n->f66 + local_24n->f50;
            }
            for (local_30a = 0; local_30a < 6; local_30a++) {
                if (local_30a == arg0) {
                    continue;
                }
                local_34p = local_24n->f00 - D_00E62740[local_30a].f00;
                local_34p = local_34p < 0 ? -local_34p : local_34p;
                if (local_34p < 20) {
                    local_34p = local_24n->f7C - D_00E62740[local_30a].f7C;
                    local_34p = local_34p < 0 ? -local_34p : local_34p;
                    if ((local_34p < 16 && !(rand() & 0x1f)) || local_24n->f7E) {
                        local_28n += ((rand() & 7) - 3) * 16;
                    }
                }
            }
            local_24n->f7C += local_28n;
        }
        if (!local_24n->f7E) {
            local_24n->f04 = *(s8 *)((char *)D_00E62714->f34 + local_24n->f00 * 8 + local_24n->f52 + 4) * local_24n->f54 / 0x400 + local_24n->f54;
            if (local_24n->f68 <= 5) {
                local_24n->f04 = local_24n->f04 - local_24n->f04 / 4;
                local_24n->f80 = 5;
            } else if (D_00E644D4 == arg0) {
                local_24n->f04 += local_24n->f04 / 8;
            }
        }
        if (!local_24n->f48 && local_24n->f82 < 3) {
            if (local_24n->f06 != 2) {
                if (local_24n->f00 < local_24n->f98) {
                    local_24n->f04 -= local_24n->f04 / (local_24n->f82 + 7);
                }
            } else if (local_24n->f00 < local_24n->f98) {
                local_24n->f04 -= local_24n->f04 / (local_24n->f82 + 8);
            }
        }
        local_28n = local_24n->f86 & D_00E62BE4[local_24n->f00].f13;
        if (local_28n) {
            local_24n->f04 -= local_24n->f04 * local_28n / 4;
        }
        if (local_24n->f7C > 216) {
            local_24n->f7C = 216;
        } else if (local_24n->f7C < 48) {
            local_24n->f7C = 48;
        }
        local_90h = 256 - local_24n->f7C;
        local_94h = local_24n->f02;
        local_24n->f28 = (D_00E62BE4[local_94h].f00 * local_24n->f7C + D_00E62BE4[local_94h].f08 * local_90h) / 256;
        local_24n->f2A = (D_00E62BE4[local_94h].f02 * local_24n->f7C + D_00E62BE4[local_94h].f0A * local_90h) / 256;
        local_24n->f2C = (D_00E62BE4[local_94h].f04 * local_24n->f7C + D_00E62BE4[local_94h].f0C * local_90h) / 256;
        local_94h = (local_24n->f02 + 1) % D_00E626CC;
        local_7Ck = (D_00E62BE4[local_94h].f00 * local_24n->f7C + D_00E62BE4[local_94h].f08 * local_90h) / 256;
        local_78g = (D_00E62BE4[local_94h].f02 * local_24n->f7C + D_00E62BE4[local_94h].f0A * local_90h) / 256;
        local_74h = (D_00E62BE4[local_94h].f04 * local_24n->f7C + D_00E62BE4[local_94h].f0C * local_90h) / 256;
        local_8Cl = local_7Ck - local_24n->f10;
        local_88i = 0;
        local_84f = local_74h - local_24n->f14;
        func_00663370((P_00A21A58 *)(int)&local_8Cl, (P_00A21A58 *)(int)&local_8Cl);
        local_24n->f3A = func_007730F0(local_8Cl, local_84f);
        local_50d = D_00E62BE4[local_24n->f00].f10;
        if (local_50d) {
            func_00767847(local_50d, arg0);
            D_00E62BE4[local_24n->f00 - 1].f10 = 0;
            D_00E62BE4[local_24n->f00].f10 = 0;
            D_00E62BE4[local_24n->f00 + 1].f10 = 0;
        }
        local_50d = D_00E62BE4[local_24n->f00].f0E;
        if (local_50d) {
            func_007684A6(local_50d);
        }
    } else {
        local_54d = 256 - local_24n->f7C;
        local_24n->f84++;
        if (local_24n->f84 > 15 && (D_00E626E0 && !local_24n->f7E)) {
            local_24n->f00 += 2;
            local_24n->f02 += 2;
            local_24n->f10 = (D_00E62BE4[local_24n->f00].f00 * local_24n->f7C + D_00E62BE4[local_24n->f00].f08 * local_54d) / 256;
            local_24n->f12 = (D_00E62BE4[local_24n->f00].f02 * local_24n->f7C + D_00E62BE4[local_24n->f00].f0A * local_54d) / 256;
            local_24n->f14 = (D_00E62BE4[local_24n->f00].f04 * local_24n->f7C + D_00E62BE4[local_24n->f00].f0C * local_54d) / 256;
            local_24n->f28 = (D_00E62BE4[local_24n->f02].f00 * local_24n->f7C + D_00E62BE4[local_24n->f02].f08 * local_54d) / 256;
            local_24n->f2A = (D_00E62BE4[local_24n->f02].f02 * local_24n->f7C + D_00E62BE4[local_24n->f02].f0A * local_54d) / 256;
            local_24n->f2C = (D_00E62BE4[local_24n->f02].f04 * local_24n->f7C + D_00E62BE4[local_24n->f02].f0C * local_54d) / 256;
            local_24n->f4E = local_24n->f56;
            local_24n->f54 = local_24n->f4E;
            local_24n->f04 = local_24n->f54;
            local_24n->f84 = 0;
            local_64f = local_24n->f28 - local_24n->f10;
            local_60c = 0;
            local_5Cf = local_24n->f2C - local_24n->f14;
            func_00663370((P_00A21A58 *)(int)&local_64f, (P_00A21A58 *)(int)&local_64f);
            local_24n->f3A = func_007730F0(local_64f, local_5Cf);
            local_24n->f32 = local_24n->f3A;
        }
    }
    if (local_24n->f00 > D_00E626CC - 10 && !local_24n->f7E) {
        local_24n->f7E = 0xffff;
        local_24n->f28 = local_24n->f40;
        local_24n->f2A = local_24n->f42;
        local_24n->f2C = local_24n->f44;
        local_6Ch = 1;
        for (local_68f = 0; local_68f < 6; local_68f++) {
            if (D_00E62740[local_68f].f70 >= local_6Ch) {
                local_6Ch = D_00E62740[local_68f].f70 + 1;
            }
        }
        local_24n->f70 = local_6Ch;
        if (local_6Ch == 1) {
            D_00E6271C = arg0;
            if (!D_00E62710) {
                D_00E62C4C->f00 = 16;
                D_00E62C4C->f04 = 59;
                func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, 0, 0, 0, 0, 0, 0, 0);
            }
        }
        if (local_6Ch == 2) {
            D_00E62620 = -1;
        }
        if (D_00E62710 && !arg0) {
            if (D_00E62740[0].f70 == 1) {
                D_00E62C4C->f04 = 59;
            } else {
                D_00E62C4C->f04 = 60;
            }
            D_00E62C4C->f00 = 16;
            func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    if (local_24n->f32 - local_24n->f3A > 0xbb8) {
        local_24n->f32 -= 0x1000;
    }
    if (local_24n->f32 - local_24n->f3A < -0xbb8) {
        local_24n->f32 += 0x1000;
    }
    local_24n->f32 = (local_24n->f32 * 3 + local_24n->f3A) / 4;
    if (local_2Cd) {
        local_24n->f18 += func_00661FF8(local_24n->f32) * local_2Cd / 64;
        local_24n->f20 += -func_00661FBD(local_24n->f32) * local_2Cd / 64;
        local_24n->f10 += local_24n->f18 / 0x1000;
        local_24n->f14 += local_24n->f20 / 0x1000;
        local_24n->f18 &= ~0x7ffff000;
        local_24n->f20 &= ~0x7ffff000;
    }
    local_10l = D_00E62BE4[local_24n->f02].f08 - D_00E62BE4[local_24n->f02].f00;
    local_Cl = D_00E62BE4[local_24n->f02].f0A - D_00E62BE4[local_24n->f02].f02;
    local_8i = D_00E62BE4[local_24n->f02].f0C - D_00E62BE4[local_24n->f02].f04;
    local_20n = D_00E62BE4[local_24n->f02].f00 - D_00E62BE4[local_24n->f00].f00;
    local_1C = D_00E62BE4[local_24n->f02].f02 - D_00E62BE4[local_24n->f00].f02;
    local_18o = D_00E62BE4[local_24n->f02].f04 - D_00E62BE4[local_24n->f00].f04;
    func_0066365F((P_00A97BB4 *)(int)&local_20n, (P_00A97BB4 *)(int)&local_10l, (P_00A21A58 *)(int)&local_48a);
    if (local_44b) {
        local_28n = ((D_00E62BE4[local_24n->f00].f00 - local_24n->f10) * local_48a + (D_00E62BE4[local_24n->f00].f04 - local_24n->f14) * local_40c + local_44b * D_00E62BE4[local_24n->f00].f02) / local_44b;
    } else {
        local_28n = local_24n->f12;
    }
    local_24n->f12 = (local_24n->f0A + local_28n) / 2;
    local_24n->f0A = local_24n->f12;
}

/* @draft 0x0076B6FD ff7 func_0076B6FD */
void func_0076B6FD(int arg0)
{
    int local_1Ck;
    S_0076B6FD_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int unused_8n;
    int local_4i;

    if (D_00E62BC4 == arg0) {
    } else {
        D_00E62BC4 = arg0;
        local_18f = (S_0076B6FD_m18 *)&D_00E62B18;
        local_4i = arg0 * 164 + (int)&D_00E62740[0].f00;
        *(Block164 *)local_18f = *(Block164 *)local_4i;
        local_18f->f7C = 127;
        local_1Ck = 256 - local_18f->f7C;
        local_18f->f10 = (D_00E62BE4[local_18f->f00].f00 * local_18f->f7C + D_00E62BE4[local_18f->f00].f08 * local_1Ck) / 256;
        local_18f->f12 = (D_00E62BE4[local_18f->f00].f02 * local_18f->f7C + D_00E62BE4[local_18f->f00].f0A * local_1Ck) / 256;
        local_18f->f14 = (D_00E62BE4[local_18f->f00].f04 * local_18f->f7C + D_00E62BE4[local_18f->f00].f0C * local_1Ck) / 256;
        local_18f->f28 = (D_00E62BE4[local_18f->f02].f00 * local_18f->f7C + D_00E62BE4[local_18f->f02].f08 * local_1Ck) / 256;
        local_18f->f2A = (D_00E62BE4[local_18f->f02].f02 * local_18f->f7C + D_00E62BE4[local_18f->f02].f0A * local_1Ck) / 256;
        local_18f->f2C = (D_00E62BE4[local_18f->f02].f04 * local_18f->f7C + D_00E62BE4[local_18f->f02].f0C * local_1Ck) / 256;
        local_14d = local_18f->f28 - local_18f->f10;
        local_10c = 0;
        local_Ch = local_18f->f2C - local_18f->f14;
        func_00663370((P_00A21A58 *)(int)&local_14d, (P_00A21A58 *)(int)&local_14d);
        local_18f->f3A = func_007730F0(local_14d, local_Ch);
    }
}

/* @draft 0x0076B97E ff7 func_0076B97E */
void func_0076B97E(int arg0, int arg1, int arg2)
{
    int local_1Ck;
    S_0076B97E_m18 *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int unused_8n;
    int local_4i;

    D_00E62BC4 = arg0;
    local_18f = (S_0076B97E_m18 *)&D_00E62B18;
    *(Block164 *)local_18f = *(Block164 *)((char *)D_00E62740 + arg0 * 164);
    local_4i = (arg2 + D_00E626CC + 1) % D_00E626CC;
    local_18f->f02 = local_4i;
    local_18f->f00 = arg2;
    local_18f->f7C = 127;
    local_1Ck = 256 - local_18f->f7C;
    local_18f->f04 = arg1;
    local_18f->f10 = (D_00E62BE4[arg2].f00 * local_18f->f7C + D_00E62BE4[arg2].f08 * local_1Ck) / 256;
    local_18f->f12 = (D_00E62BE4[arg2].f02 * local_18f->f7C + D_00E62BE4[arg2].f0A * local_1Ck) / 256;
    local_18f->f14 = (D_00E62BE4[arg2].f04 * local_18f->f7C + D_00E62BE4[arg2].f0C * local_1Ck) / 256;
    local_18f->f28 = (D_00E62BE4[local_4i].f00 * local_18f->f7C + D_00E62BE4[local_4i].f08 * local_1Ck) / 256;
    local_18f->f2A = (D_00E62BE4[local_4i].f02 * local_18f->f7C + D_00E62BE4[local_4i].f0A * local_1Ck) / 256;
    local_18f->f2C = (D_00E62BE4[local_4i].f04 * local_18f->f7C + D_00E62BE4[local_4i].f0C * local_1Ck) / 256;
    local_14d = local_18f->f28 - local_18f->f10;
    local_10c = 0;
    local_Ch = local_18f->f2C - local_18f->f14;
    func_00663370((P_00A21A58 *)(int)&local_14d, (P_00A21A58 *)(int)&local_14d);
    local_18f->f3A = func_007730F0(local_14d, local_Ch);
}

/* @draft 0x0076BBF5 ff7 func_0076BBF5 */
void func_0076BBF5(int arg0)
{
    int local_7Cl;
    int local_78i;
    int local_74j;
    int local_70;
    int local_6Cj;
    int unused_68a;
    int local_64h;
    int local_60e;
    int local_5Ch;
    int unused_58p[2];
    int local_50f;
    int local_4Cf;
    S_0076BBF5_m48 *local_48c;
    int local_44d;
    int local_40e;
    int local_3Ce;
    int unused_38l;
    S_0076BBF5_m34 *local_34c;
    int local_30p;
    int local_2Cc;
    int local_28a;
    S_0076BBF5_m24 *local_24a;
    int local_20n;
    int local_1Ca;
    int local_18o;
    int unused_14i;
    int local_10l;
    int local_Ck;
    int local_8i;
    int unused_4m;

    local_24a = (S_0076BBF5_m24 *)&D_00E62B18;
    local_34c = (S_0076BBF5_m34 *)((int)D_00E62BE4 + local_24a->f02 * 24);
    local_48c = (S_0076BBF5_m48 *)((int)D_00E62BE4 + local_24a->f02 * 24 + 8);
    local_10l = local_48c->f00 - local_34c->f00;
    local_Ck = 0;
    local_8i = local_48c->f04 - local_34c->f04;
    local_20n = local_24a->f10 - local_34c->f00;
    local_1Ca = 0;
    local_18o = local_24a->f14 - local_34c->f04;
    func_0066365F((P_00A97BB4 *)(int)&local_10l, (P_00A97BB4 *)(int)&local_20n, (P_00A21A58 *)(int)&local_10l);
    if (local_Ck >= 0) {
        local_24a->f84 = 0;
        local_2Cc = local_24a->f00 + 60;
        for (local_28a = local_24a->f00; local_28a < local_2Cc; local_28a++) {
            local_30p = (local_28a + D_00E626CC) % D_00E626CC;
            local_34c = (S_0076BBF5_m34 *)((int)D_00E62BE4 + local_30p * 24);
            local_48c = (S_0076BBF5_m48 *)((int)D_00E62BE4 + local_30p * 24 + 8);
            local_10l = local_48c->f00 - local_34c->f00;
            local_Ck = 0;
            local_8i = local_48c->f04 - local_34c->f04;
            local_20n = local_24a->f10 - local_34c->f00;
            local_1Ca = 0;
            local_18o = local_24a->f14 - local_34c->f04;
            func_0066365F((P_00A97BB4 *)(int)&local_10l, (P_00A97BB4 *)(int)&local_20n, (P_00A21A58 *)(int)&local_10l);
            if (local_Ck < 0) {
                break;
            }
        }
        local_24a->f00 = local_24a->f02;
        local_24a->f02 = local_30p + D_00E626CC;
        local_24a->f02 = local_24a->f02 % D_00E626CC;
        local_78i = 256 - local_24a->f7C;
        local_7Cl = local_24a->f02;
        local_24a->f28 = (D_00E62BE4[local_7Cl].f00 * local_24a->f7C + D_00E62BE4[local_7Cl].f08 * local_78i) / 256;
        local_24a->f2A = (D_00E62BE4[local_7Cl].f02 * local_24a->f7C + D_00E62BE4[local_7Cl].f0A * local_78i) / 256;
        local_24a->f2C = (D_00E62BE4[local_7Cl].f04 * local_24a->f7C + D_00E62BE4[local_7Cl].f0C * local_78i) / 256;
        local_7Cl = (local_24a->f02 + 1) % D_00E626CC;
        local_64h = (D_00E62BE4[local_7Cl].f00 * local_24a->f7C + D_00E62BE4[local_7Cl].f08 * local_78i) / 256;
        local_60e = (D_00E62BE4[local_7Cl].f02 * local_24a->f7C + D_00E62BE4[local_7Cl].f0A * local_78i) / 256;
        local_5Ch = (D_00E62BE4[local_7Cl].f04 * local_24a->f7C + D_00E62BE4[local_7Cl].f0C * local_78i) / 256;
        local_74j = local_64h - local_24a->f10;
        local_70 = 0;
        local_6Cj = local_5Ch - local_24a->f14;
        func_00663370((P_00A21A58 *)(int)&local_74j, (P_00A21A58 *)(int)&local_74j);
        local_24a->f3A = func_007730F0(local_74j, local_6Cj);
        local_4Cf = D_00E62BE4[local_24a->f00].f0E;
        if (local_4Cf) {
            func_007684A6(local_4Cf);
        }
        if (D_00E62710) {
            local_4Cf = D_00E62BE4[local_24a->f00].f06;
            if (local_4Cf) {
                local_4Cf--;
                D_00E62C4C->f00 = D_00E62714->f44[local_4Cf].f00;
                for (local_50f = 0; local_50f < 6; local_50f++) {
                    *(int *)((char *)D_00E62C4C + local_50f * 4 + 4) = *(u16 *)((char *)D_00E62714->f44 + local_4Cf * 16 + local_50f * 2 + 2);
                }
                func_00736F40(D_00E62C4C->f00, D_00E62C4C->f04, D_00E62C4C->f08, D_00E62C4C->f0C, D_00E62C4C->f10, D_00E62C4C->f14, D_00E62C4C->f18, 0, 0);
            }
        }
    }
    if (local_24a->f32 - local_24a->f3A > 0xbb8) {
        local_24a->f32 -= 0x1000;
    }
    if (local_24a->f32 - local_24a->f3A < -0xbb8) {
        local_24a->f32 += 0x1000;
    }
    local_24a->f32 = (local_24a->f32 * 7 + local_24a->f3A) / 8;
    local_24a->f18 += func_00661FF8(local_24a->f32) * local_24a->f04 / 64;
    local_24a->f20 += -func_00661FBD(local_24a->f32) * local_24a->f04 / 64;
    local_24a->f10 += local_24a->f18 / 0x1000;
    local_24a->f14 += local_24a->f20 / 0x1000;
    local_24a->f18 &= ~0x7ffff000;
    local_24a->f20 &= ~0x7ffff000;
    local_10l = D_00E62BE4[local_24a->f02].f08 - D_00E62BE4[local_24a->f02].f00;
    local_Ck = D_00E62BE4[local_24a->f02].f0A - D_00E62BE4[local_24a->f02].f02;
    local_8i = D_00E62BE4[local_24a->f02].f0C - D_00E62BE4[local_24a->f02].f04;
    local_20n = D_00E62BE4[local_24a->f02].f00 - D_00E62BE4[local_24a->f00].f00;
    local_1Ca = D_00E62BE4[local_24a->f02].f02 - D_00E62BE4[local_24a->f00].f02;
    local_18o = D_00E62BE4[local_24a->f02].f04 - D_00E62BE4[local_24a->f00].f04;
    func_0066365F((P_00A97BB4 *)(int)&local_20n, (P_00A97BB4 *)(int)&local_10l, (P_00A21A58 *)(int)&local_44d);
    if (local_40e) {
        local_28a = ((D_00E62BE4[D_00E62740[D_00E62C0C].f00].f00 - local_24a->f10) * local_44d + (D_00E62BE4[D_00E62740[D_00E62C0C].f00].f04 - local_24a->f14) * local_3Ce + local_40e * D_00E62BE4[D_00E62740[D_00E62C0C].f00].f02) / local_40e;
        D_00E2D0DC = (D_00E2D0DC * 7 + local_28a) / 8;
        local_28a = ((D_00E62BE4[local_24a->f00].f00 - local_24a->f10) * local_44d + (D_00E62BE4[local_24a->f00].f04 - local_24a->f14) * local_3Ce + local_40e * D_00E62BE4[local_24a->f00].f02) / local_40e;
    } else {
        local_28a = local_24a->f12;
    }
    local_24a->f12 = (local_24a->f0A + local_28a) / 2;
    local_24a->f0A = local_24a->f12;
    if (arg0 && D_00E626E0) {
        local_30p = D_00E62740[D_00E62C0C].f00 - local_24a->f00;
        local_24a->f04 = D_00E62740[D_00E62C0C].f04;
        if (!D_00E62740[D_00E62C0C].f7E) {
            if (local_30p < 1) {
                local_24a->f04 = 0;
            } else if (local_30p > 2) {
                local_24a->f04 += local_30p * 150;
            }
        }
    }
}
