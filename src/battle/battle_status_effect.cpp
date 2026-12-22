#include "game.h"

/* @draft 0x005B9AA0 ff7 func_005B9AA0 */
void func_005B9AA0(s8 arg0)
{
    if (arg0 != 3) {
        if (!(D_00BD2828[arg0].f25 & 4)) {
            if (D_00999EA4[arg0].f0C & 0x200000) {
                func_005BA803(arg0, D_00999EA4[arg0].f02);
            } else if (D_00999EA4[arg0].f0C & 0x2000) {
                func_005BA803(arg0, D_00999EA4[arg0].f03);
            } else if (D_00BE3A70[arg0].f00 & 4) {
                func_005BA730(arg0, 224);
            } else if (D_00BE3A70[arg0].f00 & 0x80) {
                func_005BA730(arg0, 239);
            }
        }
        if (!(D_00BD2828[arg0].f25 & 1)) {
            if (func_006C6CA8(1) == 2 && D_00DB5264 == arg0) {
                func_005B9BFE(arg0);
            }
            if (func_006C6CA8(19) == 2 && D_00DB524C + 4 == arg0) {
                func_005B9BFE(arg0);
            }
        }
    }
}

/* @draft 0x005B9BFE ff7 func_005B9BFE */
void func_005B9BFE(s8 arg0)
{
    int local_114o[12];
    float local_E4p;
    float local_E0m;
    float local_DCn;
    int unused_D8f;
    int local_D4j[16];
    int local_94o[16];
    int local_54m[16];
    int local_14;
    int local_10m[4];

    if (!(D_00BD2828[arg0].f25 & 4)) {
        local_14 = (int)local_10m;
        D_00BD2828[arg0].fB90 = D_00BE3A70[arg0].f26;
        if (!D_00DB2454) {
            D_00BD2828[arg0].fB88 += 128;
        }
        if (D_00BD2828[arg0].fB88 > 0x1000) {
            D_00BD2828[arg0].fB88 -= 0x1000;
        }
        func_00662598((P_009E5084 *)(arg0 * 0x1aec + (int)D_00BD33AE), (S_005D2B8F_C *)(arg0 * 0x1aec + (int)D_00BD3390));
        if (func_0066BE2F()) {
            func_0066BF60((S_005EF440_m4 *)(int)local_114o);
            local_E4p = (float)D_00BD2828[arg0].f166;
            local_E0m = (float)D_00BE3A70[arg0].f26;
            local_DCn = (float)D_00BD2828[arg0].f16A;
            func_0067B511((float)D_00BD2828[arg0].fB88 * 0.087890625f, (S_005EF440_m4 *)(int)local_54m);
            func_0067B2FB((S_0067B2FB_8 *)(int)local_94o);
            func_0067B2FB((S_0067B2FB_8 *)(int)local_D4j);
            func_0066C6AB((int)local_54m, (int)local_114o, (int)local_94o);
            func_0066C6AB((int)local_94o, arg0 * 0x1aec + (int)D_00BD362C, (int)local_D4j);
            func_006741A6((int)local_D4j, (int *)*(int *)((char *)D_0099F688 + 12), func_00675C8B());
            func_0068B135((S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 12), func_00675C8B());
        }
    }
}

/* @draft 0x005B9E32 ff7 func_005B9E32 */
void func_005B9E32(s8 arg0)
{
    if (D_00BD2828[arg0].f3E & 0x20) {
        if (arg0 < 4) {
            D_00BEC958[arg0] = D_00999EA4[arg0].f08;
        }
        func_005BD559(arg0);
        func_005BD7B7(arg0);
        func_005BA2A5(arg0, func_005BA15B(arg0));
        D_00BD2828[arg0].f3E = D_00BD2828[arg0].f3E & ~0x20;
    }
    if (D_00BE3A70[arg0].f35) {
    } else if (D_00BE3A70[arg0].f00 & 0x4000) {
        D_00BE3A70[arg0].f33 = 3;
    } else {
        D_00BE3A70[arg0].f33 = 0;
        if (D_00BE3A70[arg0].f00 & 0x100) {
            D_00BE3A70[arg0].f33 = 1;
        }
        if (D_00BE3A70[arg0].f00 & 0x200) {
            D_00BE3A70[arg0].f33 = 2;
        }
        if (D_00BE3A70[arg0].f00 & 0x400) {
            D_00BE3A70[arg0].f33 = 3;
        }
        if (D_00BE3A70[arg0].f00 & 0x2000000) {
            D_00BE3A70[arg0].f33 = 3;
        }
        if (D_00BE3A70[arg0].f00 & 0x40 && (D_00BD2828[arg0].f02 == D_00BE44A8[arg0] && !D_00DB2454)) {
            D_00BD2828[arg0].f160 += 256;
        }
        if (D_00BE3A70[arg0].f00 & 0x400000 && D_00BD2828[arg0].f02 == D_00BE44A8[arg0]) {
            if (!D_00BD2828[arg0].f18) {
                D_00BD2828[arg0].f160 = 0x800;
            } else {
                D_00BD2828[arg0].f160 = 0;
            }
        }
        if (!(D_00BD2828[arg0].f25 & 8)) {
        } else if (!D_00DB2454) {
            if (D_00BD2828[arg0].f24 < 16) {
                D_00BD2828[arg0].f14 += 128;
            } else {
                D_00BD2828[arg0].f14 -= 128;
            }
            D_00BD2828[arg0].f24--;
            D_00BD2828[arg0].f24 &= 0x1f;
        }
    }
}

/* @draft 0x005BA15B ff7 func_005BA15B */
int func_005BA15B(s8 arg0)
{
    D_00BD2828[arg0].f25 = D_00BD2828[arg0].f25 | 8;
    if (D_00BE3A70[arg0].f00 & 0x2000) {
        return 10;
    }
    if (D_00BE3A70[arg0].f00 & 0x4000) {
        return 5;
    }
    if (D_00BE3A70[arg0].f00 & 8) {
        return 1;
    }
    if (D_00BE3A70[arg0].f00 & (int)D_00800000) {
        return 3;
    }
    if (D_00BE3A70[arg0].f00 & 0x1000000) {
        return 6;
    }
    if (D_00BE3A70[arg0].f00 & 0x4000000) {
        return 8;
    }
    if (D_00BE3A70[arg0].f00 & 0x8000) {
        return 9;
    }
    if (D_00BE3A70[arg0].f00 & 0x400000) {
        return 7;
    }
    D_00BD2828[arg0].f25 = D_00BD2828[arg0].f25 & ~0x8;
    return 0;
}

/* @draft 0x005BA2A5 ff7 func_005BA2A5 */
void func_005BA2A5(int arg0, int arg1)
{
    switch (D_008F4150[arg1].f00) {
    case 0:
        D_00BD2828[arg0].f14 = 0;
        break;
    case 1:
        D_00BD2828[arg0].f14 = 0x800;
        break;
    case 2:
        D_00BD2828[arg0].f14 = 0xc00;
    }
    D_00BD2828[arg0].f28 = D_008F4150[arg1].f01;
    D_00BD2828[arg0].f29 = D_008F4150[arg1].f02;
    D_00BD2828[arg0].f2A = D_008F4150[arg1].f03;
    D_00BD2828[arg0].f24 = 0;
}

/* @draft 0x005BA363 ff7 func_005BA363 */
S_005BA363_m4 *func_005BA363(int arg0, P_009E5084 *arg1, s16 arg2, s16 arg3)
{
    S_005BA91C_m1C *local_2C;
    int local_28i[3];
    float local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    S_005BA363_m4 *local_4i;

    local_10 = 1;
    local_4i = (S_005BA363_m4 *)func_00666D07();
    local_4i->f00 = local_4i->f00 & 0xffffff | 0x9000000;
    local_4i->f07 = 44;
    local_4i->f16 = 63;
    local_4i->f0E = 0x7850;
    local_4i->f04 = 128;
    local_4i->f05 = 128;
    local_4i->f06 = 128;
    func_0066298C(arg1, (P_00A21A58 *)D_008F4142, D_00BF76A0);
    func_00663133((S_00663133_8 *)D_008F4130);
    func_006631C7((S_00660E0B_8 *)D_008F4130);
    func_00666D40();
    if (D_0099E20C == 2) {
        func_00666D6A(11, 4, D_0099F688->f30);
        func_00666D6A(11, 1, D_0099F688->f30);
        arg2 = arg2 * 2;
        arg3 = arg3 * 2 + (-256);
    } else {
        func_00666D6A(11, 4, (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 44));
        func_00666D6A(11, 1, (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 44));
    }
    *D_00BF76AC = 0;
    *D_00BF76A8 = 0;
    local_8h = func_006677B9((P_00A2AB88 *)D_008F4180, (S_006672BF_C *)D_008F4188, (S_006672BF_10 *)D_008F4190, (S_006672BF_14 *)D_008F4198, (int *)((int)local_4i + 8), (int *)((int)local_4i + 16), (int *)((int)local_4i + 24), (int *)((int)local_4i + 32), (int)D_00BF7698, D_00BF76A0);
    local_Ci = D_0099E20C - 2 ? 16 : 31;
    *D_00BF7698 = local_4i->f10 - local_4i->f08;
    if (*D_00BF7698 < local_Ci) {
        local_4i->f08 = local_4i->f10 - local_Ci;
        local_4i->f18 = local_4i->f20 - local_Ci;
        *D_00BF76A8 = 1;
    }
    *D_00BF7698 = local_4i->f1A - local_4i->f0A;
    if (*D_00BF7698 < local_Ci) {
        local_4i->f12 = local_4i->f1A - local_Ci;
        local_4i->f0A = local_4i->f12;
        *D_00BF76AC = 1;
    }
    local_18e = 1;
    local_14b = 0;
    while (local_18e) {
        func_00666ACA(local_14b, (int)local_28i);
        if (local_1Cj <= 0.0) {
            local_10 = 0;
            local_18e = 0;
            break;
        }
        if (local_14b == 3) {
            break;
        }
        local_14b++;
    }
    if (local_10) {
        local_2C = func_00666A75(0);
        ((int (*)(int, int))func_006669F7)(local_2C->f08, local_2C->f0C);
        if (*D_00BF76A8 == 1 && *D_00BF76AC == 1) {
            local_4i->f0C = arg2;
            local_4i->f0D = arg3;
            local_4i->f14 = arg2 + D_0099E858 * 15;
            local_4i->f15 = arg3;
            local_4i->f1C = arg2;
            local_4i->f1D = arg3 + D_0099E858 * 16;
            local_4i->f24 = arg2 + D_0099E858 * 15;
            local_4i->f25 = arg3 + D_0099E858 * 16;
        } else {
            local_4i->f0C = arg2;
            local_4i->f0D = arg3;
            local_4i->f14 = arg2 + D_0099E858 * 15;
            local_4i->f15 = arg3;
            local_4i->f1C = arg2;
            local_4i->f1D = arg3 + D_0099E858 * 15;
            local_4i->f24 = arg2 + D_0099E858 * 15;
            local_4i->f25 = arg3 + D_0099E858 * 15;
        }
        local_8h >>= 2;
        if (func_0066BE2F()) {
            func_00669EEE((S_00669EEE_m64 *)local_4i);
        }
    }
    return local_4i;
}

/* @draft 0x005BA730 ff7 func_005BA730 */
void func_005BA730(s8 arg0, s16 arg1)
{
    D_00BF7648 = D_00BD2828[arg0].f19A;
    D_00BF764A = D_00BE3A70[arg0].f2A;
    D_00BF764C = D_00BD2828[arg0].f19E;
    D_00BF7648 = (int)D_00BD2828[arg0].fBAC;
    D_00BF764C = (int)D_00BD2828[arg0].fBB4;
    if (!D_00DB2454) {
        D_00BEC990 = (S_0044246C_m50 *)func_005BA363(D_00BD27D8 + 112, (P_009E5084 *)&D_00BF7648, D_008F41A0[D_00BF7660 >> 3 & 3], arg1);
        D_00BF7660++;
    }
}

/* @draft 0x005BA803 ff7 func_005BA803 */
void func_005BA803(s8 arg0, u8 arg1)
{
    D_00BF7650 = D_00BD2828[arg0].f19A;
    D_00BF7652 = D_00BE3A70[arg0].f2A;
    D_00BF7654 = D_00BD2828[arg0].f19E;
    D_00BF7650 = (int)D_00BD2828[arg0].fBAC;
    D_00BF7654 = (int)D_00BD2828[arg0].fBB4;
    if (arg1 != 255) {
        func_005BA8CF(arg1, (s16 *)D_00BF7658);
        D_00BEC990 = func_005BA91C(D_00BD27D8 + 112, (P_009E5084 *)&D_00BF7650, D_00BF765C, D_00BF765E);
    }
}

/* @draft 0x005BA8CF ff7 func_005BA8CF */
void func_005BA8CF(s16 arg0, s16 *arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        arg1[(3 - local_4i)] = arg0 % 10;
        arg0 = arg0 / 10;
    }
}

/* WHAT IT DOES: Draws two characters of a texture, such as digits, at a place in the scene.
 * HOW: Builds two quads, projects them, and makes them larger when they would be smaller than eight pixels.
 *      The two numbers select the texture coordinates, which differ with the resolution. In high resolution
 *      the coordinate is kept in a byte, so 256 is taken off.
 * Entry: a value that is not read, the position, the two numbers. Exit: the packet pointer behind the
 *      quads. */
/* @implements 0x005BA91C ff7 func_005BA91C */
S_0044246C_m50 *func_005BA91C(int arg0, P_009E5084 *arg1, u8 arg2, u8 arg3)
{
    S_005BA91C_m1C *local_1Ck;
    S_005BA91C_m1C *local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_005BA91C_m8 *local_8g;
    S_005BA91C_m4 *local_4i;

    local_8g = (S_005BA91C_m8 *)func_00666D07();
    local_4i = (S_005BA91C_m4 *)((int)local_8g + 40);
    for (local_14d = 0; local_14d < 2; local_14d++) {
        *(int *)*(int *)((char *)&local_8g + local_14d * 4) = *(int *)*(int *)((char *)&local_8g + local_14d * 4) & 0xffffff | 0x9000000;
        *(u8 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 7) = 44;
        *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 22) = 63;
        *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 14) = 0x79d0;
        *(u8 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 4) = 128;
        *(u8 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 5) = 128;
        *(u8 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 6) = 128;
    }
    func_0066298C(arg1, (P_00A21A58 *)D_008F4142, D_00BF76A0);
    func_00663133((S_00663133_8 *)D_008F4130);
    func_006631C7((S_00660E0B_8 *)D_008F4130);
    func_00666D40();
    func_00666D6A(11, 4, (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 44));
    func_00666D6A(11, 1, (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 44));
    *D_00BF76AC = 0;
    *D_00BF76A8 = 0;
    for (local_14d = 0; local_14d < 2; local_14d++) {
        local_Ch = func_006677B9((P_00A2AB88 *)(local_14d * 32 + (int)D_008F41A8), (S_006672BF_C *)(local_14d * 32 + (int)D_008F41B0), (S_006672BF_10 *)(local_14d * 32 + (int)D_008F41B8), (S_006672BF_14 *)(local_14d * 32 + (int)D_008F41C0), (int *)(*(int *)((char *)&local_8g + local_14d * 4) + 8), (int *)(*(int *)((char *)&local_8g + local_14d * 4) + 16), (int *)(*(int *)((char *)&local_8g + local_14d * 4) + 24), (int *)(*(int *)((char *)&local_8g + local_14d * 4) + 32), (int)D_00BF7698, D_00BF76A0);
        *D_00BF7698 = *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 16) - *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 8);
        if (*D_00BF7698 < D_0099E858 * 8) {
            if (!local_14d) {
                *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 8) = *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 16) - D_0099E858 * 7;
                *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 24) = *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 32) - D_0099E858 * 7;
            } else {
                *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 16) = *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 8) + D_0099E858 * 7;
                *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 32) = *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 24) + D_0099E858 * 7;
            }
            *D_00BF76A8 = 1;
        }
        *D_00BF7698 = *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 26) - *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 10);
        if (*D_00BF7698 < D_0099E858 * 8) {
            *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 18) = *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 26) - D_0099E858 * 8;
            *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 10) = *(s16 *)((char *)*(int *)((char *)&local_8g + local_14d * 4) + 18);
            *D_00BF76AC = 1;
        }
    }
    if (*D_00BF76A8 == 1 && *D_00BF76AC == 1) {
        if (D_0099E20C == 2) {
            local_10c = (arg2 + 17) * 8 * 2 - 256;
            local_8g->f0C = local_10c;
            local_8g->f0D = 0;
            local_8g->f14 = local_10c + 14;
            local_8g->f15 = 0;
            local_8g->f1C = local_10c;
            local_8g->f1D = 16;
            local_8g->f24 = local_10c + 14;
            local_8g->f25 = 16;
            local_10c = (arg3 + 17) * 8 * 2 - 256;
            local_4i->f0C = local_10c;
            local_4i->f0D = 0;
            local_4i->f14 = local_10c + 14;
            local_4i->f15 = 0;
            local_4i->f1C = local_10c;
            local_4i->f1D = 16;
            local_4i->f24 = local_10c + 14;
            local_4i->f25 = 16;
        } else {
            local_10c = arg2 * 8 + 136;
            local_8g->f0C = local_10c;
            local_8g->f0D = 0;
            local_8g->f14 = local_10c + 7;
            local_8g->f15 = 0;
            local_8g->f1C = local_10c;
            local_8g->f1D = 8;
            local_8g->f24 = local_10c + 7;
            local_8g->f25 = 8;
            local_10c = arg3 * 8 + 136;
            local_4i->f0C = local_10c;
            local_4i->f0D = 0;
            local_4i->f14 = local_10c + 7;
            local_4i->f15 = 0;
            local_4i->f1C = local_10c;
            local_4i->f1D = 8;
            local_4i->f24 = local_10c + 7;
            local_4i->f25 = 8;
        }
    } else if (D_0099E20C == 2) {
        local_10c = (arg2 + 17) * 8 * 2 - 256;
        local_8g->f0C = local_10c;
        local_8g->f0D = 0;
        local_8g->f14 = local_10c + 14;
        local_8g->f15 = 0;
        local_8g->f1C = local_10c;
        local_8g->f1D = 14;
        local_8g->f24 = local_10c + 14;
        local_8g->f25 = 14;
        local_10c = (arg3 + 17) * 8 * 2 - 256;
        local_4i->f0C = local_10c;
        local_4i->f0D = 0;
        local_4i->f14 = local_10c + 14;
        local_4i->f15 = 0;
        local_4i->f1C = local_10c;
        local_4i->f1D = 14;
        local_4i->f24 = local_10c + 14;
        local_4i->f25 = 14;
    } else {
        local_10c = arg2 * 8 + 136;
        local_8g->f0C = local_10c;
        local_8g->f0D = 0;
        local_8g->f14 = local_10c + 7;
        local_8g->f15 = 0;
        local_8g->f1C = local_10c;
        local_8g->f1D = 7;
        local_8g->f24 = local_10c + 7;
        local_8g->f25 = 7;
        local_10c = arg3 * 8 + 136;
        local_4i->f0C = local_10c;
        local_4i->f0D = 0;
        local_4i->f14 = local_10c + 7;
        local_4i->f15 = 0;
        local_4i->f1C = local_10c;
        local_4i->f1D = 7;
        local_4i->f24 = local_10c + 7;
        local_4i->f25 = 7;
    }
    local_Ch >>= 2;
    local_18f = func_00666A75(0);
    ((int (*)(int, int))func_006669F7)(local_18f->f08, local_18f->f0C);
    if (func_0066BE2F()) {
        func_00669EEE((S_00669EEE_m64 *)local_4i);
    }
    local_1Ck = func_00666A75(0);
    ((int (*)(int, int))func_006669F7)(local_1Ck->f08, local_1Ck->f0C);
    if (func_0066BE2F()) {
        func_00669EEE((S_00669EEE_m64 *)local_8g);
    }
    local_4i++;
    return (S_0044246C_m50 *)local_4i;
}

/* @draft 0x005BAFB8 ff7 func_005BAFB8 */
S_0044246C_m50 *func_005BAFB8(int arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7)
{
    int local_64i;
    int local_60j;
    int local_5Cm;
    int local_58;
    int local_54h;
    int local_50h;
    int local_4Ch;
    int local_48f;
    int local_44f;
    int local_40;
    int local_3Ch;
    int local_38d;
    int local_34b;
    int local_30b;
    int local_2Cf;
    int local_28p;
    S_005BAFB8_m24 *local_24p;
    S_005BAFB8_m20 *local_20a;
    S_005BAFB8_m1C *local_1Ca;
    S_00428FFC_mC *local_18n;
    float local_14o;
    float local_10l;
    float local_Ck;
    float local_8i;
    S_00428FFC_mC *local_4i;

    local_4i = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 44);
    if (!func_0066BE2F()) {
        return 0;
    }
    if (D_0099E20C == 2) {
        arg5 <<= 1;
        arg6 <<= 1;
        arg3 = arg3 * 2;
        if (arg3 > 255) {
            arg3 = arg3 - 256;
            arg4 = arg4 * 2;
            if (arg4 > 255) {
                local_4i = D_0099F688->f34;
                arg4 = arg4 - 256;
            }
        } else {
            arg4 = arg4 * 2;
            if (arg4 > 255) {
                local_4i = D_0099F688->f30;
                arg4 = arg4 - 256;
            }
        }
    }
    if (local_4i && func_0066DC3B(1, local_4i)) {
        local_28p = arg3;
        local_Ck = (float)local_28p * local_4i->f24;
        local_2Cf = arg4;
        local_8i = (float)local_2Cf * local_4i->f28;
        local_30b = arg5;
        local_14o = (float)local_30b * local_4i->f24;
        local_34b = arg6;
        local_10l = (float)local_34b * local_4i->f28;
        local_18n = local_4i->f70;
        local_38d = arg1;
        local_18n->f00 = (float)local_38d;
        local_3Ch = arg2;
        local_18n->f04 = (float)local_3Ch;
        local_18n->f08 = 0.1f;
        local_18n->f0C = 1.0f;
        *(int *)((char *)local_18n + 16) = -1;
        local_18n->f14 = -1.7014118e+38f;
        local_18n->f18 = local_Ck;
        local_18n->f1C = local_8i;
        local_1Ca = (S_005BAFB8_m1C *)((int)local_4i->f70 + 32);
        local_40 = arg1;
        local_1Ca->f00 = (float)local_40 + (float)(local_44f = arg5);
        local_48f = arg2;
        local_1Ca->f04 = (float)local_48f;
        local_1Ca->f08 = 0x3dcccccd;
        local_1Ca->f0C = 0x3f800000;
        local_1Ca->f10 = -1;
        local_1Ca->f14 = -0x1000000;
        local_1Ca->f18 = local_Ck + local_14o;
        local_1Ca->f1C = (S_00428FFC_mC *)*(int *)&local_8i;
        local_20a = (S_005BAFB8_m20 *)((int)local_4i->f70 + 64);
        local_4Ch = arg1;
        local_20a->f00 = (float)local_4Ch;
        local_50h = arg2;
        local_20a->f04 = (float)local_50h + (float)(local_54h = arg6);
        local_20a->f08 = 0x3dcccccd;
        local_20a->f0C = 0x3f800000;
        local_20a->f10 = -1;
        local_20a->f14 = -0x1000000;
        local_20a->f18 = (S_00428FFC_mC *)*(int *)&local_Ck;
        local_20a->f1C = local_8i + local_10l;
        local_24p = (S_005BAFB8_m24 *)((int)local_4i->f70 + 96);
        local_58 = arg1;
        local_24p->f00 = (float)local_58 + (float)(local_5Cm = arg5);
        local_60j = arg2;
        local_24p->f04 = (float)local_60j + (float)(local_64i = arg6);
        local_24p->f08 = 0x3dcccccd;
        local_24p->f0C = 0x3f800000;
        local_24p->f10 = -1;
        local_24p->f14 = -0x1000000;
        local_24p->f18 = local_Ck + local_14o;
        local_24p->f1C = local_8i + local_10l;
        if (!(arg7 & 1)) {
            *local_4i->f78 = 7;
            local_4i->f7C = (S_00428FFC_mC *)7;
        } else {
            *local_4i->f78 = 4;
            local_4i->f7C = (S_00428FFC_mC *)4;
        }
    }
    return 0;
}

/* @draft 0x005BB2EA ff7 func_005BB2EA */
void func_005BB2EA(s8 arg0)
{
    if (D_00BEE4AC == 4 && (!D_00BEC99C && !D_00BE3800)) {
        if (D_00BE44D0[arg0].f04 == -1 && D_00BE44D0[arg0].f06 == -1) {
        } else {
            D_00BEC990 = func_005BAFB8(D_00BD27D8 + 0x4084, D_00BE44D0[arg0].f04 + 3, D_00BE44D0[arg0].f06 - 14, 0, 208, 48, 16, 0);
        }
    }
}

/* @draft 0x005BB380 ff7 func_005BB380 */
void func_005BB380(void)
{
    int local_78i;
    int local_74g;
    float local_70e;
    float local_6Ci;
    float local_68d;
    float local_64a;
    float local_60o;
    int unused_5Cm[2];
    int local_54n[4];
    int local_44k[16];
    S_005BB380_m4 *local_4i;

    local_4i = (S_005BB380_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    switch (D_00BEDA50[D_00BE44A4].f02) {
    case 0:
        local_4i->f02 = 1;
        local_4i->f04 = 11;
        local_4i->f0C = 0;
        *D_00BF7698 = D_00BD2828[local_4i->f10].f2B;
        func_005D2D70(local_4i->f10, *D_00BF7698, (P_00BADF18 *)(local_4i->f10 * 116 + (int)D_00BE3AD6));
        D_00BE3A70[local_4i->f10].f62 = 0;
        D_00BE3A70[local_4i->f10].f60 = 0;
        D_00BE3A70[local_4i->f10].f5E = 0;
        D_00BE3A70[local_4i->f10].f70 = (int)D_00BE3818;
        break;
    case 1:
        if (!local_4i->f04) {
            local_4i->f00 = 0xffff;
        } else {
            func_00662598((P_009E5084 *)(local_4i->f10 * 116 + (int)&D_00BE3A70[0].f5E), (S_005D2B8F_C *)(local_4i->f10 * 116 + (int)D_00BE3AB0));
            func_00430258((S_00660E0B_8 *)(local_4i->f10 * 116 + (int)D_00BE3AB0));
            func_006612A9(func_00660ACD(), (S_006612A9_C *)(int)local_44k);
            local_70e = (float)D_00BF7638;
            local_6Ci = (float)D_00BF763A;
            local_68d = (float)D_00BF763C;
            if (func_0067C53D((S_00428FFC_mC *)(int)local_44k, (int)&local_70e, (S_0067B097_8 *)(int)local_54n, (S_0067B097_C *)(int)&local_64a)) {
                local_4i->f06 = (int)local_64a;
                local_4i->f0A = (int)local_60o;
                local_4i->f08 = local_4i->f0A - D_008F41E8[local_4i->f0C] * 2;
                switch (D_0099E20C) {
                case 0:
                case 1:
                    local_74g = 24;
                    local_78i = 16;
                    break;
                case 2:
                    local_74g = 48;
                    local_78i = 32;
                }
                if (local_4i->f06 < *(int *)&D_0099C3FC + local_74g) {
                    local_4i->f06 = *(int *)&D_0099C3FC + local_74g;
                }
                if (local_4i->f06 > D_0099D7B8 - local_74g) {
                    local_4i->f06 = D_0099D7B8 - local_74g;
                }
                if (local_4i->f08 < *(int *)&D_0099C400 + local_78i) {
                    local_4i->f08 = *(int *)&D_0099C400 + local_78i;
                }
                if (local_4i->f08 > D_0099E848 - local_78i) {
                    local_4i->f08 = D_0099E848 - local_78i;
                }
                func_005BB6C6(local_4i->f06, local_4i->f08, local_4i->f0E, D_008F41E8[local_4i->f0C++], local_4i->f14);
            }
            D_00BEDA50[D_00BE44A4].f04--;
        }
    }
}

/* @draft 0x005BB6C6 ff7 func_005BB6C6 */
void func_005BB6C6(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4)
{
    int local_Cb;
    int local_8;
    S_005BB6C6_m4 *local_4i;

    local_4i = (S_005BB6C6_m4 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    *D_00BF76A0 = func_005BB939(arg2, &D_00BF7640[0]);
    switch (arg2) {
    case -1:
        D_00BEC990 = func_005BAFB8(D_00BD27D8 + 0x4084, local_4i->f06 - D_0099E858 * 12, local_4i->f08, 128, 136, 24, 11, arg4);
        break;
    case -2:
        D_00BEC990 = func_005BAFB8(D_00BD27D8 + 0x4084, local_4i->f06 - D_0099E858 * 16, local_4i->f08, 32, 224, 32, 10, arg4);
        break;
    case -3:
        D_00BEC990 = func_005BAFB8(D_00BD27D8 + 0x4084, local_4i->f06 - D_0099E858 * 24, local_4i->f08, 32, 234, 32, 10, arg4);
        D_00BEC990 = func_005BAFB8(D_00BD27D8 + 0x4084, local_4i->f06 + D_0099E858 * 8, local_4i->f08, 32, 244, 18, 10, arg4);
        break;
    default:
        local_8 = *D_00BF76A0 * 8 / 2 * D_0099E858;
        if (arg4 & 4) {
            D_00BEC990 = func_005BAFB8(D_00BD27D8 + 0x4084, local_4i->f06 + local_8 + D_0099E858, local_4i->f08 + D_0099E858 * 6, 128, 147, 15, 5, arg4);
        }
        for (local_Cb = 0; local_Cb < *D_00BF76A0; local_Cb++) {
            D_00BEC990 = func_005BAFB8(D_00BD27D8 + 0x4084, local_4i->f06 - D_0099E858 * 8 + local_8, local_4i->f08, D_00BF7640[3 - local_Cb], 136, 8, 11, arg4);
            local_8 -= D_0099E858 * 9;
        }
    }
}

/* @draft 0x005BB939 ff7 func_005BB939 */
s8 func_005BB939(s16 arg0, s16 *arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < 4; local_4i++) {
        arg1[(3 - local_4i)] = arg0 % 10 * 8;
        arg0 = arg0 / 10;
        arg1[(3 - local_4i)] += 152;
    }
    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (arg1[local_4i] == 152) {
            arg1[local_4i] = 0;
        } else {
            return 4 - local_4i;
        }
    }
    return 1;
}

/* @draft 0x005BB9F2 ff7 func_005BB9F2 */
void func_005BB9F2(void)
{
    int local_4i;

    switch (D_00BECDC8[D_00BE3A68].f02) {
    case 0:
        D_00BECDC8[D_00BE3A68].f04 = 14;
        D_00BECDC8[D_00BE3A68].f02++;
        local_4i = D_00BECDC8[D_00BE3A68].f08;
        func_005BBB0C(local_4i, 22, D_00BECDC8[D_00BE3A68].f06);
        D_00BE3A70[local_4i].f33 = 3;
        D_00BD2828[local_4i].f28 = 248;
        D_00BD2828[local_4i].f29 = 0;
        D_00BD2828[local_4i].f2A = 0;
        D_00BD2828[local_4i].f14 = 0x800;
        func_0042C247(local_4i);
        func_005BBB4E(D_00BE3A68);
        break;
    case 1:
        func_005BBB4E(D_00BE3A68);
    }
}

/* @draft 0x005BBB0C ff7 func_005BBB0C */
void func_005BBB0C(s8 arg0, s16 arg1, s8 arg2)
{
    if (arg2) {
        func_00736F40(42, D_00BE44D0[arg0].f00 / 5 * 2 & 0x7f, arg1, 0, 0, 0, 0, 0, 0);
    }
}

/* @draft 0x005BBB4E ff7 func_005BBB4E */
void func_005BBB4E(s8 arg0)
{
    int local_8a;
    int unused_4m;

    local_8a = D_00BECDC8[arg0].f08;
    if (!D_00BECDC8[arg0].f04) {
        D_00BECDC8[arg0].f00 = 0xffff;
        D_00BD2828[local_8a].f25 = D_00BD2828[local_8a].f25 & ~0x80;
        D_00BE3A70[local_8a].f0C = D_00BE3A70[local_8a].f0C & ~0x20;
        D_00BD2828[local_8a].f26 = 1;
        D_00BE3A70[local_8a].f33 = 0;
        func_0042C017(local_8a);
    } else {
        D_00BD2828[local_8a].f14 += 128;
        D_00BD2828[local_8a].f28 -= 16;
        D_00BD2828[local_8a].f1AC8 = 1;
        D_00BD2828[local_8a].f1AD0 += 22.5f;
        D_00BECDC8[arg0].f04--;
    }
}

/* @draft 0x005BBC94 ff7 func_005BBC94 */
void func_005BBC94(void)
{
    int local_4i;

    switch (D_00BECDC8[D_00BE3A68].f02) {
    case 0:
        D_00BECDC8[D_00BE3A68].f04 = 14;
        D_00BECDC8[D_00BE3A68].f02++;
        local_4i = D_00BECDC8[D_00BE3A68].f08;
        func_005BBB0C(local_4i, 22, D_00BECDC8[D_00BE3A68].f06);
        D_00BD2828[local_4i].f28 = 248;
        D_00BD2828[local_4i].f29 = 0;
        D_00BD2828[local_4i].f2A = 0;
        D_00BD2828[local_4i].f14 = 0x800;
        func_0042C247(local_4i);
        func_005BBDA2(D_00BE3A68);
        break;
    case 1:
        func_005BBDA2(D_00BE3A68);
    }
}

/* @draft 0x005BBDA2 ff7 func_005BBDA2 */
void func_005BBDA2(s8 arg0)
{
    int local_4i;

    local_4i = D_00BECDC8[arg0].f08;
    if (!D_00BECDC8[arg0].f04) {
        D_00BECDC8[arg0].f00 = 0xffff;
        D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 & ~0x80;
        D_00BE3A70[local_4i].f0C = D_00BE3A70[local_4i].f0C & ~0x20;
        D_00BD2828[local_4i].f26 = 1;
        func_0042C017(local_4i);
    } else {
        D_00BD2828[local_4i].f14 += 128;
        D_00BD2828[local_4i].f28 -= 16;
        D_00BECDC8[arg0].f04--;
    }
}

/* @draft 0x005BBEA1 ff7 func_005BBEA1 */
void func_005BBEA1(void)
{
    int local_4i;

    switch (D_00BE4520[D_00BF7570].f02) {
    case 0:
        D_00BE4520[D_00BF7570].f04 = 14;
        D_00BE4520[D_00BF7570].f02++;
        local_4i = D_00BE4520[D_00BF7570].f08;
        func_005BBB0C(local_4i, 22, D_00BE4520[D_00BF7570].f06);
        D_00BD2828[local_4i].f14 = 0x800;
        D_00BD2828[local_4i].f28 = D_00BE4520[D_00BF7570].f0A;
        D_00BD2828[local_4i].f29 = 0;
        D_00BD2828[local_4i].f2A = 0;
        func_0042C247(local_4i);
        func_005BBFBD(D_00BF7570);
        break;
    case 1:
        func_005BBFBD(D_00BF7570);
    }
}

/* WHAT IT DOES: Moves a unit on by one frame of a task that runs out.
 * HOW: Each frame turns the unit, counts one of its values down by 16, adds a step from a table to another
 *      and 22.5 to three more. On the last frame the task ends and the flags of the unit are cleared.
 * Entry: index of the task. Exit: nothing; the record of the unit is changed. */
/* @implements 0x005BBFBD ff7 func_005BBFBD */
void func_005BBFBD(s8 arg0)
{
    int local_8a;
    int unused_4m;

    local_8a = D_00BE4520[arg0].f08;
    if (!D_00BE4520[arg0].f04) {
        D_00BE4520[arg0].f00 = 0xffff;
        D_00BD2828[local_8a].f25 = D_00BD2828[local_8a].f25 & ~0x80;
        D_00BE3A70[local_8a].f0C = D_00BE3A70[local_8a].f0C & ~0x20;
        D_00BD2828[local_8a].f26 = 1;
        func_0042C017(local_8a);
    } else {
        D_00BD2828[local_8a].f14 += 128;
        if (D_00BD2828[local_8a].f28) {
            D_00BD2828[local_8a].f28 -= 16;
        }
        D_00BD2828[local_8a].f1AC8 = 1;
        D_00BD2828[local_8a].f1ADC += D_008F41F6[D_00BE4520[arg0].f04];
        D_00BD2828[local_8a].f1ACC += 22.5f;
        D_00BD2828[local_8a].f1AD0 += 22.5f;
        D_00BD2828[local_8a].f1AD4 += 22.5f;
        D_00BE4520[arg0].f04--;
    }
}

/* @draft 0x005BC18F ff7 func_005BC18F */
void func_005BC18F(void)
{
    int local_4i;

    switch (D_00BECDC8[D_00BE3A68].f02) {
    case 0:
        D_00BECDC8[D_00BE3A68].f04 = 14;
        D_00BECDC8[D_00BE3A68].f02++;
        local_4i = D_00BECDC8[D_00BE3A68].f08;
        func_005BBB0C(local_4i, 22, D_00BECDC8[D_00BE3A68].f06);
        D_00BD2828[local_4i].f28 = 248;
        D_00BD2828[local_4i].f29 = 0;
        D_00BD2828[local_4i].f2A = 0;
        D_00BD2828[local_4i].f14 = 0x800;
        func_0042C247(local_4i);
        func_005BC29D(D_00BE3A68);
        break;
    case 1:
        func_005BC29D(D_00BE3A68);
    }
}

/* @draft 0x005BC29D ff7 func_005BC29D */
void func_005BC29D(s8 arg0)
{
    int local_4i;

    local_4i = D_00BECDC8[arg0].f08;
    if (!D_00BECDC8[arg0].f04) {
        D_00BECDC8[arg0].f00 = 0xffff;
        D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 & ~0x80;
        D_00BE3A70[local_4i].f0C = D_00BE3A70[local_4i].f0C & ~0x20;
        D_00BD2828[local_4i].f26 = 1;
        func_0042C017(local_4i);
    } else {
        D_00BD2828[local_4i].f14 += 128;
        D_00BD2828[local_4i].f28 -= 16;
        D_00BE3A70[local_4i].f38 += 256;
        D_00BE3A70[local_4i].f3A -= 256;
        D_00BE3A70[local_4i].f3C += 256;
        D_00BECDC8[arg0].f04--;
    }
}

/* @draft 0x005BC3FC ff7 func_005BC3FC */
void func_005BC3FC(void)
{
    int local_8a;
    int local_4i;

    switch (D_00BECDC8[D_00BE3A68].f02) {
    case 0:
        D_00BECDC8[D_00BE3A68].f04 = 64;
        D_00BECDC8[D_00BE3A68].f02++;
        local_8a = D_00BECDC8[D_00BE3A68].f08;
        func_005BBB0C(local_8a, 448, D_00BECDC8[D_00BE3A68].f06);
        local_4i = func_005BED02((int)func_005BC55C);
        D_00BEDA50[local_4i].f08 = local_8a;
        D_00BEDA50[local_4i].f04 = 64;
        D_00BEDA50[local_4i].f0A = D_00BD2828[local_8a].f16A;
        D_00BD2828[local_8a].f28 = 255;
        D_00BD2828[local_8a].f29 = 0;
        D_00BD2828[local_8a].f2A = 0;
        D_00BD2828[local_8a].f14 = 0x800;
        func_0042C247(local_8a);
        func_005BC65D(D_00BE3A68);
        break;
    case 1:
        func_005BC65D(D_00BE3A68);
    }
}

/* @draft 0x005BC55C ff7 func_005BC55C */
void func_005BC55C(void)
{
    int local_8a;
    int local_4i;

    local_4i = D_00BEDA50[D_00BE44A4].f08;
    local_8a = D_00BE44A4;
    if (!D_00BEDA50[local_8a].f04) {
        D_00BEDA50[local_8a].f00 = 0xffff;
    } else {
        if (D_00BEDA50[local_8a].f04 == 58 || D_00BEDA50[local_8a].f04 == 64) {
            D_00BEC990 = func_005BD3A6(250, 250, 250);
        }
        if (D_00BEDA50[local_8a].f04 & 1) {
            D_00BD2828[local_4i].f16A = D_00BEDA50[local_8a].f0A + 64;
        } else {
            D_00BD2828[local_4i].f16A = D_00BEDA50[local_8a].f0A - 64;
        }
        D_00BEDA50[local_8a].f04--;
    }
}

/* @draft 0x005BC65D ff7 func_005BC65D */
void func_005BC65D(s8 arg0)
{
    int local_4i;

    local_4i = D_00BECDC8[arg0].f08;
    if (D_00BECDC8[arg0].f04 == 1) {
        D_00BECDC8[arg0].f00 = 0xffff;
        D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 & ~0x80;
        D_00BE3A70[local_4i].f0C = D_00BE3A70[local_4i].f0C & ~0x20;
        D_00BD2828[local_4i].f26 = 1;
        D_00BD2828[local_4i].f28 = 0;
        D_00BD2828[local_4i].f14 = 0x1000;
        func_0042C017(local_4i);
    } else {
        D_00BD2828[local_4i].f14 += 32;
        D_00BD2828[local_4i].f28 -= 4;
        D_00BECDC8[arg0].f04--;
    }
}

/* @draft 0x005BC782 ff7 func_005BC782 */
void func_005BC782(void)
{
    int local_4i;

    switch (D_00BECDC8[D_00BE3A68].f02) {
    case 0:
        D_00BECDC8[D_00BE3A68].f04 = 16;
        D_00BECDC8[D_00BE3A68].f02++;
        local_4i = D_00BECDC8[D_00BE3A68].f08;
        func_005BBB0C(local_4i, 22, D_00BECDC8[D_00BE3A68].f06);
        D_00BD2828[local_4i].f28 = 128;
        D_00BD2828[local_4i].f29 = 128;
        D_00BD2828[local_4i].f2A = 128;
        D_00BD2828[local_4i].f14 = 0;
        func_0042C247(local_4i);
        func_005BC890(D_00BE3A68);
        break;
    case 1:
        func_005BC890(D_00BE3A68);
    }
}

/* @draft 0x005BC890 ff7 func_005BC890 */
void func_005BC890(s8 arg0)
{
    int local_4i;

    local_4i = D_00BECDC8[arg0].f08;
    if (!D_00BECDC8[arg0].f04) {
        D_00BECDC8[arg0].f00 = 0xffff;
        D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 & ~0x80;
        D_00BE3A70[local_4i].f0C = D_00BE3A70[local_4i].f0C & ~0x20;
        D_00BD2828[local_4i].f26 = 1;
    } else {
        D_00BD2828[local_4i].f14 += 128;
        D_00BD2828[local_4i].f28 -= 8;
        D_00BD2828[local_4i].f29 -= 8;
        D_00BD2828[local_4i].f2A -= 8;
        D_00BE3A70[local_4i].f38 = 0;
        D_00BE3A70[local_4i].f3A = 0x1000;
        D_00BE3A70[local_4i].f3C = 0x1000;
        D_00BD2828[local_4i].f160 += 256;
        D_00BECDC8[arg0].f04--;
    }
}

/* @draft 0x005BCA1A ff7 func_005BCA1A */
void func_005BCA1A(void)
{
    int local_4i;

    switch (D_00BECDC8[D_00BE3A68].f02) {
    case 0:
        D_00BECDC8[D_00BE3A68].f04 = 16;
        D_00BECDC8[D_00BE3A68].f02++;
        local_4i = D_00BECDC8[D_00BE3A68].f08;
        func_005BBB0C(local_4i, 22, D_00BECDC8[D_00BE3A68].f06);
        D_00BD2828[local_4i].f28 = 128;
        D_00BD2828[local_4i].f29 = 128;
        D_00BD2828[local_4i].f2A = 128;
        D_00BD2828[local_4i].f14 = 0;
        func_0042C247(local_4i);
        func_005BCB28(D_00BE3A68);
        break;
    case 1:
        func_005BCB28(D_00BE3A68);
    }
}

/* @draft 0x005BCB28 ff7 func_005BCB28 */
void func_005BCB28(s8 arg0)
{
    int local_4i;

    local_4i = D_00BECDC8[arg0].f08;
    if (!D_00BECDC8[arg0].f04) {
        D_00BECDC8[arg0].f00 = 0xffff;
        D_00BD2828[local_4i].f25 = D_00BD2828[local_4i].f25 & ~0x80;
        D_00BE3A70[local_4i].f0C = D_00BE3A70[local_4i].f0C & ~0x20;
        D_00BD2828[local_4i].f26 = 1;
    } else {
        D_00BD2828[local_4i].f14 += 128;
        D_00BD2828[local_4i].f28 -= 8;
        D_00BD2828[local_4i].f29 -= 8;
        D_00BD2828[local_4i].f2A -= 8;
        D_00BE3A70[local_4i].f38 = 0x1000;
        D_00BE3A70[local_4i].f3A = 0x1000;
        D_00BE3A70[local_4i].f3C = 0;
        D_00BD2828[local_4i].f168 -= 128;
        D_00BECDC8[arg0].f04--;
    }
}

/* @draft 0x005BCCB2 ff7 func_005BCCB2 */
void func_005BCCB2(void)
{
    switch (D_00BEDA50[D_00BE44A4].f02) {
    case 0:
        D_00BEDA50[D_00BE44A4].f02 = 1;
        D_00BEDA50[D_00BE44A4].f04 = 15;
        D_00BEDA50[D_00BE44A4].f08 = 16;
        D_00BE4498 = 1;
        D_00BEC984 = 0;
        D_00BEC988 = D_00BEC984;
        D_00BEC998 = D_00BEC988;
        if (D_007B6B24) {
            D_00BEC990 = func_005BD3C6(D_00BEC998, D_00BEC988, D_00BEC984);
        }
        D_00BEC998 += D_00BEDA50[D_00BE44A4].f08;
        D_00BEC984 = D_00BEC998;
        D_00BEC988 = D_00BEC984;
        D_00BEDA50[D_00BE44A4].f04--;
        break;
    case 1:
        if (!D_00BEDA50[D_00BE44A4].f04) {
            D_00BEDA50[D_00BE44A4].f02 = 2;
            D_00BEC984 = 255;
            D_00BEC988 = D_00BEC984;
            D_00BEC998 = D_00BEC988;
            if (D_007B6B24) {
                D_00BEC990 = func_005BD3C6(D_00BEC998, D_00BEC988, D_00BEC984);
            }
        } else {
            if (D_007B6B24) {
                D_00BEC990 = func_005BD3C6(D_00BEC998, D_00BEC988, D_00BEC984);
            }
            D_00BEC998 += D_00BEDA50[D_00BE44A4].f08;
            D_00BEC984 = D_00BEC998;
            D_00BEC988 = D_00BEC984;
            D_00BEDA50[D_00BE44A4].f04--;
        }
        break;
    case 2:
        if (D_007B6B24) {
            D_00BEC990 = func_005BD3C6(D_00BEC998, D_00BEC988, D_00BEC984);
        }
    }
}

/* @draft 0x005BCF0D ff7 func_005BCF0D */
void func_005BCF0D(void)
{
    switch (D_00BEDA50[D_00BE44A4].f02) {
    case 0:
        D_00BEDA50[D_00BE44A4].f04 = 21;
        D_00BEDA50[D_00BE44A4].f02++;
        D_00BEDA50[D_00BE44A4].f08 = D_0099E858 * 83;
        D_00BEDA50[D_00BE44A4].f0A = 0;
        func_005BCFC0(D_00BE44A4);
        break;
    case 1:
        func_005BCFC0(D_00BE44A4);
    }
}

/* @draft 0x005BCFC0 ff7 func_005BCFC0 */
void func_005BCFC0(s16 arg0)
{
    int local_8a;
    int local_4i;

    if (!D_00BEDA50[arg0].f04) {
        D_00BEDA50[arg0].f00 = 0xffff;
    } else {
        if (D_007B6B24) {
            D_00BEC990 = func_005BD200(D_0099C3FC, D_00BEDA50[arg0].f0A + *(int *)&D_0099C400, D_0099C40C, D_0099E858 * 50, (S_005BD200_m4 *)D_008F4218);
            D_00BEC990 = func_005BD200(D_0099C3FC, D_00BEDA50[arg0].f0A + D_0099E858 * 50 + *(int *)&D_0099C400, D_0099C40C, D_0099E858 * 33, (S_005BD200_m4 *)D_008F4214);
            local_4i = *(int *)&D_0099C418 - (D_00BEDA50[arg0].f08 + D_0099E858 * 33);
            if (local_4i > 0) {
                D_00BEC990 = func_005BD200(D_0099C3FC, D_00BEDA50[arg0].f08 + *(int *)&D_0099C400, D_0099C40C, D_0099E858 * 33, (S_005BD200_m4 *)D_008F421C);
                D_00BEC990 = func_005BD200(D_0099C3FC, D_00BEDA50[arg0].f08 + D_0099E858 * 33 + *(int *)&D_0099C400, D_0099C40C, local_4i, (S_005BD200_m4 *)D_008F4218);
            } else {
                local_8a = D_0099E858 * 33 + local_4i;
                if (local_8a > 0) {
                    D_00BEC990 = func_005BD200(D_0099C3FC, D_00BEDA50[arg0].f08 + *(int *)&D_0099C400, D_0099C40C, local_8a, (S_005BD200_m4 *)D_008F421C);
                }
            }
            D_00BEDA50[arg0].f08 += D_0099E858 * 4;
            D_00BEDA50[arg0].f0A -= D_0099E858 * 4;
        }
        D_00BEDA50[arg0].f04--;
    }
}

/* @draft 0x005BD200 ff7 func_005BD200 */
S_0044246C_m50 *func_005BD200(s16 arg0, s16 arg1, s16 arg2, s16 arg3, S_005BD200_m4 *arg4)
{
    u8 local_Cb[4];
    S_005BD200_m8 *local_8;
    S_005BD200_m4 *local_4i;

    D_00BEC990 = (S_0044246C_m50 *)D_00D7FB00;
    local_8 = (S_005BD200_m8 *)D_00BEC990;
    local_8->f00 = local_8->f00 & 0xffffff | 0x8000000;
    local_8->f07 = 56;
    if (1) {
        local_8->f07 = local_8->f07 | 2;
        local_Cb[3] = local_8->f07;
    } else {
        local_8->f07 = local_8->f07 & ~0x2;
        local_Cb[3] = local_8->f07;
    }
    func_00666CE0(0);
    func_00666CED(1);
    local_4i = arg4;
    func_00666CB9(local_4i->f00, local_4i->f00, local_4i->f01, local_4i->f01);
    local_8->f04 = 0;
    local_8->f05 = 0;
    local_8->f06 = 0;
    local_8->f0C = 0;
    local_8->f0D = 0;
    local_8->f0E = 0;
    local_8->f14 = 0;
    local_8->f15 = 0;
    local_8->f16 = 0;
    local_8->f1C = 0;
    local_8->f1D = 0;
    local_8->f1E = 0;
    local_8->f08 = arg0;
    local_8->f0A = arg1;
    local_8->f10 = arg0 + arg2;
    local_8->f12 = arg1;
    local_8->f18 = arg0;
    local_8->f1A = arg1 + arg3;
    local_8->f20 = arg0 + arg2;
    local_8->f22 = arg1 + arg3;
    func_006669F7(0.0f, 1.0f);
    if (func_0066BE2F()) {
        func_00669EEE((S_00669EEE_m64 *)local_8);
    }
    return (S_0044246C_m50 *)local_8;
}

/* @draft 0x005BD3A6 ff7 func_005BD3A6 */
S_0044246C_m50 *func_005BD3A6(u8 arg0, u8 arg1, u8 arg2)
{
    return func_005BD3E3(arg0, arg1, arg2, 1, 0x3dcccccd);
}

/* @draft 0x005BD3C6 ff7 func_005BD3C6 */
S_0044246C_m50 *func_005BD3C6(u8 arg0, u8 arg1, u8 arg2)
{
    return func_005BD3E3(arg0, arg1, arg2, 2, 0);
}

/* @draft 0x005BD3E3 ff7 func_005BD3E3 */
S_0044246C_m50 *func_005BD3E3(u8 arg0, u8 arg1, u8 arg2, s8 arg3, int arg4)
{
    u8 local_Cb[4];
    S_00669EEE_m64 *local_8;
    int unused_4m;

    D_00BEC990 = (S_0044246C_m50 *)D_00D7FB00;
    local_8 = (S_00669EEE_m64 *)D_00BEC990;
    local_8->f00 = local_8->f00 & 0xffffff | 0x5000000;
    local_8->f07 = 40;
    if (1) {
        local_8->f07 = local_8->f07 | 2;
        local_Cb[3] = local_8->f07;
    } else {
        local_8->f07 = local_8->f07 & ~0x2;
        local_Cb[3] = local_8->f07;
    }
    if (arg3 == 2) {
        func_00666CE0(0);
        func_00666CED(1);
        func_00666CAC(arg0);
        local_8->f04 = 0;
        local_8->f05 = 0;
        local_8->f06 = 0;
    } else {
        local_8->f04 = arg0;
        local_8->f05 = arg1;
        local_8->f06 = arg2;
    }
    local_8->f08 = D_0099C3FC;
    local_8->f0A = D_0099C400;
    local_8->f0C = D_0099D7B8 + 1;
    local_8->f0E = D_0099C400;
    local_8->f10 = D_0099C3FC;
    local_8->f12 = D_0099E848 + 1;
    local_8->f14 = D_0099D7B8 + 1;
    local_8->f16 = D_0099E848 + 1;
    ((int (*)(int, int))func_006669F7)(arg4, 0x3f800000);
    if (func_0066BE2F()) {
        func_00669EEE(local_8);
    }
    return (S_0044246C_m50 *)local_8;
}

/* @draft 0x005BD559 ff7 func_005BD559 */
void func_005BD559(s8 arg0)
{
    S_0042B5DA_m4 *local_10i;
    int local_Cd;
    int unused_8h;
    S_0042B5DA_m4 *local_4i;

    if (D_00BE3A70[arg0].f00 & 0x800) {
        if (D_00BE3A70[arg0].f0C & 0x40) {
            return;
        }
        D_00BE3A70[arg0].f0C = D_00BE3A70[arg0].f0C | 0x40;
        D_00BE3A70[arg0].f32 = 6;
        D_00BD2828[arg0].f02 = 5;
    } else {
        if (!(D_00BE3A70[arg0].f0C & 0x40)) {
            return;
        }
        D_00BE3A70[arg0].f0C = D_00BE3A70[arg0].f0C & ~0x40;
        if (arg0 < 4) {
            D_00BE3A70[arg0].f32 = arg0;
            FUN_004279BA(arg0);
        } else {
            D_00BE3A70[arg0].f32 = 0;
            D_00BD2828[arg0].f26 = 1;
        }
    }
    D_00BD2828[arg0].f3E = D_00BD2828[arg0].f3E | 1;
    if (arg0 < 4) {
        func_0042B5DA(arg0);
        if (arg0 == D_00BD2820 && (D_00BD2828[arg0].f02 == 29 || (D_00BD2828[arg0].f02 == 30 || (D_00BD2828[arg0].f02 == 31 || (D_00BD2828[arg0].f02 == 32 || D_00BD2828[arg0].f02 == 33))))) {
            D_00BD2828[arg0].f26 = 0;
            D_00BD2828[arg0].f02 = 16;
        }
        local_Cd = D_00BE3A70[arg0].f32;
        local_4i = (S_0042B5DA_m4 *)*(int *)D_00BEC968[local_Cd];
        D_00BD2828[arg0].fBA8 = D_00BEC968[local_Cd];
        RunActorScript(arg0, (int)local_4i + 104, 0, 0);
    } else {
        func_0042BB85(arg0);
        func_0042E2BA(arg0, local_Cd, local_10i);
    }
}

/* @draft 0x005BD7B7 ff7 func_005BD7B7 */
void func_005BD7B7(s8 arg0)
{
    int local_4i;

    if (D_00BE3A70[arg0].f00 & 0x1000) {
        if (D_00BE3A70[arg0].f0C & 0x80) {
            return;
        }
        D_00BE3A70[arg0].f0C = D_00BE3A70[arg0].f0C | 0x80;
        local_4i = func_005BED02((int)func_005BD8DD);
        D_00BEDA50[local_4i].f06 = arg0;
        D_00BEDA50[local_4i].f04 = 16;
        D_00BEDA50[local_4i].f02 = 0xff80;
    } else {
        if (!(D_00BE3A70[arg0].f0C & 0x80)) {
            return;
        }
        D_00BE3A70[arg0].f0C = D_00BE3A70[arg0].f0C & ~0x80;
        local_4i = func_005BED02((int)func_005BD8DD);
        D_00BEDA50[local_4i].f06 = arg0;
        D_00BEDA50[local_4i].f04 = 16;
        D_00BEDA50[local_4i].f02 = 128;
    }
}

/* @draft 0x005BD8DD ff7 func_005BD8DD */
void func_005BD8DD(void)
{
    if (!D_00BEDA50[D_00BE44A4].f04) {
        D_00BEDA50[D_00BE44A4].f00 = 0xffff;
    } else {
        D_00BD2828[D_00BEDA50[D_00BE44A4].f06].f06 += D_00BEDA50[D_00BE44A4].f02;
        D_00BEDA50[D_00BE44A4].f04--;
    }
}

/* @draft 0x005BD97F ff7 func_005BD97F */
void func_005BD97F(void)
{
    if (!D_00BECDC8[D_00BE3A68].f04) {
        D_00BECDC8[D_00BE3A68].f00 = 0xffff;
        D_00BD2828[D_00BECDC8[D_00BE3A68].f06].f26 = 1;
    } else {
        D_00BD2828[D_00BECDC8[D_00BE3A68].f06].f06 += D_00BECDC8[D_00BE3A68].f02;
        D_00BECDC8[D_00BE3A68].f04--;
    }
}

/* @draft 0x005BDA3F ff7 func_005BDA3F */
void func_005BDA3F(void)
{
    S_00673C7E_8 *local_8Ci;
    int local_88d[29];
    S_00428FFC_mC *local_14d;
    S_00428FFC_mC *local_10c;
    S_005BDA3F_mC *local_Ch;
    int local_8g;
    S_005BDA3F_m4 *local_4i;

    local_Ch = (S_005BDA3F_mC *)D_00BF38B4;
    local_4i = (S_005BDA3F_m4 *)D_00BF70B4;
    for (local_8g = 0; local_8g < 256; local_8g++) {
        local_Ch->f26 = (func_005D188A() & 0x3fff) - 0x2000;
        local_Ch->f28 = -0x2710 - func_005D188A() / 2;
        local_Ch->f2A = (func_005D188A() & 0x3fff) - 0x2000;
        local_Ch->f1E = 0;
        local_Ch->f20 = 0;
        local_Ch->f22 = 0;
        local_Ch->f30 = (int)D_00BEE1E0;
        local_Ch++;
        local_4i->f00 = 0;
        local_4i->f01 = 0;
        *(int *)&local_4i += 2;
    }
    if (D_0099F688) {
        local_14d = D_0099F688;
        local_10c = local_14d->f4C;
        if (local_10c) {
            local_8Ci = (S_00673C7E_8 *)(int)local_88d;
            func_00673D06(1, local_8Ci);
            local_8Ci->f10 = (S_00428FFC_mC *)1;
            local_8Ci->f1C |= 1;
            local_8Ci->f18 = (S_00428FFC_mC *)*(int *)((char *)local_10c + 24);
            local_8Ci->f24 = (S_00428FFC_mC *)func_005DFD61();
            local_14d->f48 = func_00670A6F(1, 12, local_8Ci, "RAIN7.TIM", (S_00428FFC_mC *)*(int *)((char *)local_10c + 20));
        }
    }
}

/* @draft 0x005BDBBF ff7 func_005BDBBF */
void func_005BDBBF(void)
{
    S_005BDBBF_mC *local_Cb;
    int local_8;
    S_005BDBBF_m4 *local_4i;

    local_Cb = (S_005BDBBF_mC *)D_00BF38B4;
    local_4i = (S_005BDBBF_m4 *)D_00BF70B4;
    for (local_8 = 0; local_8 < 256; local_8++) {
        switch (local_4i->f00) {
        case 0:
            if (local_Cb->f28 > 0) {
                local_4i->f00 = 1;
            } else if (!D_00DB2454) {
                local_Cb->f28 += 400;
            }
            break;
        case 8:
            local_4i->f00 = 0;
            local_4i->f01 = 0;
            local_Cb->f28 = -0x2710 - func_005D188A() / 2;
            break;
        default:
            if (!D_00DB2454) {
                local_Cb->f28 = 0xfffe;
            }
        }
        func_00662598((P_009E5084 *)((int)local_Cb + 30), (S_005D2B8F_C *)local_Cb);
        func_00430258((S_00660E0B_8 *)local_Cb);
        func_00666D40();
        switch (local_4i->f00) {
        case 0:
            if (!D_00DB2454) {
                D_00BEC990 = func_005BDE48(D_00BD27D8 + 112);
            }
            break;
        default:
            if (!D_00DB2454) {
                local_4i->f00++;
                D_00BEC990 = func_005BDD37(D_00BD27D8 + 0x4078, local_4i->f01);
                local_4i->f01 += 32;
            }
        }
        *(int *)&local_Cb += 52;
        *(int *)&local_4i += 2;
    }
}

/* @draft 0x005BDD37 ff7 func_005BDD37 */
S_0044246C_m50 *func_005BDD37(int arg0, s16 arg1)
{
    S_00428FFC_mC *local_10g;
    int unused_Ck[2];
    S_005BDD37_m4 *local_4i;

    local_4i = (S_005BDD37_m4 *)func_00666D07();
    local_4i->f00 = local_4i->f00 & 0xffffff | 0x9000000;
    local_4i->f07 = 44;
    local_4i->f16 = 650;
    local_4i->f0E = 0x7f94;
    local_4i->f04 = 128;
    local_4i->f05 = 128;
    local_4i->f06 = 128;
    func_006679A5((P_00A2AB88 *)D_008F4220, (S_006672BF_C *)D_008F4228, (S_006672BF_10 *)D_008F4230, (S_006672BF_14 *)D_008F4238, (int)D_00BF7698, D_00BF76A0);
    local_4i->f0C = arg1 + 1;
    local_4i->f0D = 1;
    local_4i->f14 = arg1 + 30;
    local_4i->f15 = 1;
    local_4i->f1C = arg1 + 1;
    local_4i->f1D = 31;
    local_4i->f24 = arg1 + 30;
    local_4i->f25 = 31;
    local_10g = D_0099F688->f48;
    local_4i->f07 |= 2;
    func_00666D6A(11, 1, local_10g);
    if (func_0066BE2F()) {
        func_00669EEE((S_00669EEE_m64 *)local_4i);
    }
    return 0;
}

/* @draft 0x005BDE48 ff7 func_005BDE48 */
S_0044246C_m50 *func_005BDE48(int arg0)
{
    int local_10i;
    int local_Cd;
    S_005BDE48_m8 *local_8e;
    int local_4i;

    local_8e = (S_005BDE48_m8 *)func_00666D07();
    local_8e->f00 = local_8e->f00 & 0xffffff | 0x4000000;
    local_8e->f07 = 80;
    local_8e->f07 |= 2;
    func_00667605((P_00A9D7E0 *)D_008F4240, (int)&local_4i, (int *)(int)&local_10i);
    local_Cd = func_0066762B((S_00667052_8 *)D_008F4248, (int)&local_4i, (int *)(int)&local_10i);
    local_8e->f0C = 128;
    local_8e->f0D = 128;
    local_8e->f0E = 128;
    local_8e->f04 = 1;
    local_8e->f05 = 1;
    local_8e->f06 = 1;
    if (func_0066BE2F()) {
        func_00669EEE((S_00669EEE_m64 *)local_8e);
    }
    return (S_0044246C_m50 *)local_8e;
}

/* @draft 0x005BDEF5 ff7 func_005BDEF5 */
void func_005BDEF5(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 64; local_4i++) {
        D_00BE3568[local_4i].f00 = 0xffff;
    }
}

/* @draft 0x005BDF26 ff7 func_005BDF26 */
void func_005BDF26(s16 arg0, s8 arg1, u8 arg2, s16 arg3)
{
    int local_4i;

    for (local_4i = 0; local_4i < 64; local_4i++) {
        if (D_00BE3568[local_4i].f00 == -1) {
            D_00BE3568[local_4i].f00 = arg0;
            D_00BE3568[local_4i].f04 = arg1 - 1;
            D_00BE3568[local_4i].f02 = arg3;
            if (!arg2) {
                D_00BE3568[local_4i].f05 = func_005BE3E5();
            } else {
                D_00BE3568[local_4i].f05 = arg2;
            }
            break;
        }
    }
}

/* @draft 0x005BDFC2 ff7 func_005BDFC2 */
void func_005BDFC2(void)
{
    int local_8a;
    int local_4i;

    D_00BE44B8 = D_00BE44B8 | 2;
    if (D_00BE3568[0].f00 != -1) {
        if (!D_00BE3568[0].f04) {
            if (D_00BE3568[0].f02) {
                func_00430C84(727);
                D_00BE3568[0].f02 = 0;
            }
            if (!D_00BE3568[0].f05) {
                D_00BE3568[0].f00 = 0xffff;
                for (local_4i = 0; local_4i < 64; local_4i++) {
                    if (D_00BE3568[0].f00 == -1) {
                        for (local_8a = 0; local_8a < 63; local_8a++) {
                            D_00BE3568[local_8a].f00 = D_00BE3568[local_8a + 1].f00;
                            D_00BE3568[local_8a].f04 = D_00BE3568[local_8a + 1].f04;
                            D_00BE3568[local_8a].f05 = D_00BE3568[local_8a + 1].f05;
                            D_00BE3568[local_8a].f02 = D_00BE3568[local_8a + 1].f02;
                        }
                        D_00BE36E2 = 0xffff;
                    }
                }
                return;
            }
            if (func_0066BE2F()) {
                func_006CD3DC(D_00BE3568[0].f00);
            }
            if (!D_00DB2454 && D_0099E85C) {
                D_00BE3568[0].f05--;
            }
            return;
        }
        if (!D_00DB2454 && D_0099E85C) {
            D_00BE3568[0].f04--;
        }
    }
    func_006CD3DC(-1);
    D_00BE44B8 = D_00BE44B8 & ~0x2;
}

/* @draft 0x005BE17B ff7 func_005BE17B */
void func_005BE17B(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    P_00BF7F60 *local_4i;

    for (local_8e = 0; local_8e < 3; local_8e++) {
        if (D_00999EA4[local_8e].f00 == -1) {
            D_00BE44C0[local_8e].f00 = 200;
        } else {
            switch (D_00999EA4[local_8e].f00) {
            case 1:
                local_4i = func_006C1B4E(local_8e);
                local_10i = local_4i->f411 & 0xf0;
                switch (local_10i) {
                case 16:
                    D_00BE44C0[local_8e].f00 = 11;
                    break;
                case 32:
                    D_00BE44C0[local_8e].f00 = 12;
                    break;
                case 48:
                    D_00BE44C0[local_8e].f00 = 13;
                    break;
                default:
                    D_00BE44C0[local_8e].f00 = 1;
                }
                break;
            case 7:
                local_4i = func_006C1B4E(local_8e);
                local_10i = local_4i->f411 & 0xf0;
                switch (local_10i) {
                case 16:
                    D_00BE44C0[local_8e].f00 = 14;
                    break;
                case 32:
                    D_00BE44C0[local_8e].f00 = 15;
                    break;
                default:
                    D_00BE44C0[local_8e].f00 = 7;
                }
                break;
            default:
                if (D_00999E00 == 78 && !D_00999EA4[local_8e].f00) {
                    D_00BE44C0[local_8e].f00 = 16;
                } else {
                    D_00BE44C0[local_8e].f00 = D_00999EA4[local_8e].f00;
                }
            }
        }
        D_00BE44C0[local_8e].f02 = local_8e;
    }
    for (local_Cd = 0; local_Cd < 2; local_Cd++) {
        for (local_8e = 0; local_8e < 2; local_8e++) {
            if (D_00BE44C0[local_8e].f00 > D_00BE44C4[local_8e].f00) {
                local_10i = D_00BE44C0[local_8e].f00;
                D_00BE44C0[local_8e].f00 = D_00BE44C4[local_8e].f00;
                D_00BE44C4[local_8e].f00 = local_10i;
                local_10i = D_00BE44C0[local_8e].f02;
                D_00BE44C0[local_8e].f02 = D_00BE44C4[local_8e].f02;
                D_00BE44C4[local_8e].f02 = local_10i;
            }
        }
    }
}

/* @draft 0x005BE3E5 ff7 func_005BE3E5 */
int func_005BE3E5(void)
{
    return (D_00DB23F9 >> 2) + 4;
}

/* @draft 0x005BE3F7 ff7 func_005BE3F7 */
void func_005BE3F7(void)
{
}
