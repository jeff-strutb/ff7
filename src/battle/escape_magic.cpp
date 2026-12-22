#include "game.h"

/* @draft 0x005D5690 ff7 func_005D5690 */
void func_005D5690(int arg0, int arg1)
{
    D_00C2DF10 = 0;
    func_005D56AF(arg0, arg1);
}

/* @draft 0x005D56AF ff7 func_005D56AF */
void func_005D56AF(int arg0, int arg1)
{
    int unused_8l[2];

    func_005D5920();
    func_005D56EB();
    func_005BEBC0((int)func_005D5F9A);
    func_005BEBC0((int)func_005D690C);
    func_005BFF63(32, 64, 93);
}

/* @draft 0x005D56EB ff7 func_005D56EB */
void func_005D56EB(void)
{
    S_004A9F41_m10 *local_18;
    s16 local_14g[2];
    s16 local_10e[2];
    s16 local_Cg[2];
    s16 local_8g[2];
    int local_4i;

    local_14g[0] = 0;
    local_14g[1] = 0;
    local_10e[0] = 160;
    local_10e[1] = 168;
    local_Cg[0] = 320;
    local_Cg[1] = 0;
    local_8g[0] = 160;
    local_8g[1] = 168;
    local_4i = 2;
    switch (D_0099E20C) {
    case 0:
        local_Cg[0] = 160;
        local_4i = 1;
        break;
    case 1:
        local_14g[0] = D_0099C3FC;
        local_14g[1] = D_0099C400;
        local_Cg[0] = *(int *)&D_0099C3FC + 160;
        local_Cg[1] = D_0099C400;
        local_4i = 1;
        break;
    default:
        local_14g[0] = 0;
        local_14g[1] = 0;
        local_10e[0] = 160;
        local_10e[1] = 168;
        local_Cg[0] = 320;
        local_Cg[1] = 0;
        local_8g[0] = 160;
        local_8g[1] = 168;
        local_4i = 2;
    }
    if (D_0099F688) {
        local_18 = func_0042989E();
        if (local_18) {
            local_18->f00 = 0;
            local_18->fC8 = 1;
            local_18->fCC = 12;
            local_18->fD0 = 1;
            local_18->fD0 = 4;
            local_18->fDC = local_14g[0];
            local_18->fE0 = local_14g[1];
            local_18->fE4 = local_10e[0];
            local_18->fE8 = local_10e[1];
            local_18->f10C = local_4i;
            local_18->f110 = local_4i;
            D_008F50E8 = local_18->f114;
        }
        local_18 = func_0042989E();
        if (local_18) {
            local_18->f00 = 0;
            local_18->fC8 = 1;
            local_18->fCC = 12;
            local_18->fD0 = 1;
            local_18->fD0 = 4;
            local_18->fDC = local_Cg[0];
            local_18->fE0 = local_Cg[1];
            local_18->fE4 = local_8g[0];
            local_18->fE8 = local_8g[1];
            local_18->f10C = local_4i;
            local_18->f110 = local_4i;
            D_008F50EC = local_18->f114;
        }
    }
}

/* @draft 0x005D5920 ff7 func_005D5920 */
void func_005D5920(void)
{
    int unused_18d;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    for (local_Cg = 0; local_Cg < 22; local_Cg++) {
        for (local_10e = 0; local_10e < 41; local_10e++) {
            local_4i = local_10e * 8 + (-160);
            local_8g = local_Cg * 8 + (-120);
            *(int *)((char *)D_00C110C8 + local_Cg * 492 + local_10e * 12 + 4) = func_006631F6(local_4i * local_4i + local_8g * local_8g);
            *(int *)((char *)D_00C2DF18 + local_Cg * 492 + local_10e * 12 + 4) = *(int *)((char *)D_00C110C8 + local_Cg * 492 + local_10e * 12 + 4);
        }
    }
    local_14g = 0;
    for (local_Cg = 0; local_Cg < 21; local_Cg++) {
        for (local_10e = 0; local_10e < 40; local_10e++) {
            D_00C13B10[local_14g].f74 = 0;
            D_00C13B10[local_14g].f72 = 0;
            D_00C13B10[local_14g].f70 = 0;
            D_00C13B10[local_14g].f78 = (rand() & 0x3ff) - 512;
            D_00C13B10[local_14g].f7A = (rand() & 0x3ff) - 512;
            D_00C13B10[local_14g].f7C = (rand() & 0x3ff) - 512;
            D_00C13B10[local_14g].f64 = 0;
            D_00C13B10[local_14g].f62 = 0;
            D_00C13B10[local_14g].f60 = 0;
            D_00C13B10[local_14g].f68 = (rand() & 3) + local_10e * 2 + (-42);
            D_00C13B10[local_14g].f6A = (rand() & 3) + local_Cg * 2 + (-32);
            D_00C13B10[local_14g].f6C = (rand() & 0x7f) - 128;
            D_00C13B10[local_14g].f00 = D_00C13B10[local_14g].f00 & 0xffffff | 0x9000000;
            D_00C13B10[local_14g].f07 = 44;
            D_00C13B10[local_14g].f04 = 128;
            D_00C13B10[local_14g].f05 = 128;
            D_00C13B10[local_14g].f06 = 128;
            D_00C13B10[local_14g].f28 = D_00C13B10[local_14g].f28 & 0xffffff | 0x9000000;
            D_00C13B10[local_14g].f2F = 44;
            D_00C13B10[local_14g].f2C = 128;
            D_00C13B10[local_14g].f2D = 128;
            D_00C13B10[local_14g].f2E = 128;
            if (local_10e < 20) {
                D_00C13B10[local_14g].f44 = local_10e * 8 & 0xff;
                D_00C13B10[local_14g].f1C = D_00C13B10[local_14g].f44;
                D_00C13B10[local_14g].f34 = D_00C13B10[local_14g].f1C;
                D_00C13B10[local_14g].f0C = D_00C13B10[local_14g].f34;
                D_00C13B10[local_14g].f4C = local_10e * 8 + 8 & 0xff;
                D_00C13B10[local_14g].f24 = D_00C13B10[local_14g].f4C;
                D_00C13B10[local_14g].f3C = D_00C13B10[local_14g].f24;
                D_00C13B10[local_14g].f14 = D_00C13B10[local_14g].f3C;
                if (local_10e == 19) {
                    D_00C13B10[local_14g].f4C = local_10e * 8 + 7 & 0xff;
                    D_00C13B10[local_14g].f24 = D_00C13B10[local_14g].f4C;
                    D_00C13B10[local_14g].f3C = D_00C13B10[local_14g].f24;
                    D_00C13B10[local_14g].f14 = D_00C13B10[local_14g].f3C;
                }
            } else {
                D_00C13B10[local_14g].f44 = local_10e * 8 + (-160) & 0xff;
                D_00C13B10[local_14g].f1C = D_00C13B10[local_14g].f44;
                D_00C13B10[local_14g].f34 = D_00C13B10[local_14g].f1C;
                D_00C13B10[local_14g].f0C = D_00C13B10[local_14g].f34;
                D_00C13B10[local_14g].f4C = local_10e * 8 + (-152) & 0xff;
                D_00C13B10[local_14g].f24 = D_00C13B10[local_14g].f4C;
                D_00C13B10[local_14g].f3C = D_00C13B10[local_14g].f24;
                D_00C13B10[local_14g].f14 = D_00C13B10[local_14g].f3C;
                if (local_10e == 20) {
                    D_00C13B10[local_14g].f44 = local_10e * 8 + (-159) & 0xff;
                    D_00C13B10[local_14g].f1C = D_00C13B10[local_14g].f44;
                    D_00C13B10[local_14g].f34 = D_00C13B10[local_14g].f1C;
                    D_00C13B10[local_14g].f0C = D_00C13B10[local_14g].f34;
                }
            }
            D_00C13B10[local_14g].f3D = local_Cg * 8;
            D_00C13B10[local_14g].f15 = D_00C13B10[local_14g].f3D;
            D_00C13B10[local_14g].f35 = D_00C13B10[local_14g].f15;
            D_00C13B10[local_14g].f0D = D_00C13B10[local_14g].f35;
            D_00C13B10[local_14g].f4D = local_Cg * 8 + 8;
            D_00C13B10[local_14g].f25 = D_00C13B10[local_14g].f4D;
            D_00C13B10[local_14g].f45 = D_00C13B10[local_14g].f25;
            D_00C13B10[local_14g].f1D = D_00C13B10[local_14g].f45;
            D_00C13B10[local_14g].f50 = (int)&D_00C2DF18[0].f00 + local_Cg * 492 + local_10e * 12;
            D_00C13B10[local_14g].f54 = (int)&D_00C2DF18[0].f00 + local_Cg * 492 + (local_10e + 1) * 12;
            D_00C13B10[local_14g].f58 = (int)&D_00C2DF18[0].f00 + (local_Cg + 1) * 492 + local_10e * 12;
            D_00C13B10[local_14g].f5C = (int)&D_00C2DF18[0].f00 + (local_Cg + 1) * 492 + (local_10e + 1) * 12;
            local_14g++;
        }
    }
}

/* A point on the screen, copied whole. */
struct ScreenPoint {
    s16 x;
    s16 y;
};

/* WHAT IT DOES: Breaks the picture of the battle into tiles that fly apart.
 * HOW: The screen is a grid of 40 by 21 tiles. For 30 frames the corners of the grid move in a wave. Then
 *      each tile becomes an object of its own that turns, falls and slows down. After 65 frames the task
 *      ends and the two textures are released.
 * Entry: nothing. Exit: nothing; the grid, the tiles and the task are changed. */
/* @implements 0x005D5F9A ff7 func_005D5F9A */
void func_005D5F9A(void)
{
    int local_3Cn;
    int local_38g;
    int unused_34b;
    S_00663133_8 *local_30f;
    int local_2Cj;
    int local_28;
    int local_24e;
    S_005D5F9A_m20 *local_20b;
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    S_005D5F9A_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = (S_005D5F9A_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_20b = (S_005D5F9A_m20 *)func_00660AC0(0);
    local_30f = (S_00663133_8 *)((int)local_20b + 40);
    local_8h = local_Cj->f02;
    if (local_8h < 30) {
        D_00C2DF10 += 24;
        for (local_28 = 0; local_28 < 22; local_28++) {
            for (local_2Cj = 0; local_2Cj < 41; local_2Cj++) {
                local_1Cf = local_2Cj * 8 + (-160);
                local_24e = local_28 * 8 + (-120);
                local_38g = D_00C2DF10 + (func_00661FF8(*(int *)((char *)D_00C110C8 + local_28 * 492 + local_2Cj * 12 + 4) * 100 - local_8h * 500) * D_00C2DF10 >> 12) + 0x1000;
                *(s16 *)((char *)D_00C110C8 + local_28 * 492 + local_2Cj * 12) = (local_1Cf * local_38g >> 12) + 160;
                *(s16 *)((char *)D_00C110C8 + local_28 * 492 + local_2Cj * 12 + 2) = (local_24e * local_38g >> 12) + 120;
                *(s16 *)((char *)D_00C2DF18 + local_28 * 492 + local_2Cj * 12) = *(s16 *)((char *)D_00C110C8 + local_28 * 492 + local_2Cj * 12) * D_0099E858 + *(int *)&D_0099C3FC;
                *(s16 *)((char *)D_00C2DF18 + local_28 * 492 + local_2Cj * 12 + 2) = *(s16 *)((char *)D_00C110C8 + local_28 * 492 + local_2Cj * 12 + 2) * D_0099E858 + *(int *)&D_0099C400;
            }
        }
        local_10n = 0;
        for (local_28 = 0; local_28 < 840; local_28++) {
            *(ScreenPoint *)((char *)D_00C13B10 + local_28 * 128 + D_00C30960 * 40 + 8) = *(ScreenPoint *)D_00C13B10[local_28].f50;
            *(ScreenPoint *)((char *)D_00C13B10 + local_28 * 128 + D_00C30960 * 40 + 16) = *(ScreenPoint *)D_00C13B10[local_28].f54;
            *(ScreenPoint *)((char *)D_00C13B10 + local_28 * 128 + D_00C30960 * 40 + 24) = *(ScreenPoint *)D_00C13B10[local_28].f58;
            *(ScreenPoint *)((char *)D_00C13B10 + local_28 * 128 + D_00C30960 * 40 + 32) = *(ScreenPoint *)D_00C13B10[local_28].f5C;
            func_006669F7(0.0f, 1.0f);
            if (local_10n < 20) {
                func_00666D6A(11, 4, func_00429924(D_008F50E8));
            } else {
                func_00666D6A(11, 4, func_00429924(D_008F50EC));
            }
            func_00669EEE((S_00669EEE_m64 *)((int)&D_00C13B10[0].f00 + local_28 * 128 + D_00C30960 * 40));
            local_10n++;
            if (local_10n >= 40) {
                local_10n = 0;
            }
        }
    } else {
        local_8h -= 30;
        if (local_8h < 30) {
            if (!local_8h) {
                local_3Cn = 0;
                for (local_28 = 0; local_28 < 21; local_28++) {
                    for (local_2Cj = 0; local_2Cj < 40; local_2Cj++) {
                        D_00C13B10[local_3Cn].f50 = (int)&D_00C110C8[0].f00 + local_28 * 492 + local_2Cj * 12;
                        D_00C13B10[local_3Cn].f54 = (int)&D_00C110C8[0].f00 + local_28 * 492 + (local_2Cj + 1) * 12;
                        D_00C13B10[local_3Cn].f58 = (int)&D_00C110C8[0].f00 + (local_28 + 1) * 492 + local_2Cj * 12;
                        D_00C13B10[local_3Cn].f5C = (int)&D_00C110C8[0].f00 + (local_28 + 1) * 492 + (local_2Cj + 1) * 12;
                        local_3Cn++;
                    }
                }
            }
            local_10n = 0;
            local_18p = func_006615D2() * 4;
            for (local_28 = 0; local_28 < 840; local_28++) {
                local_20b->f00 = *(s16 *)D_00C13B10[local_28].f50 - 160;
                local_20b->f02 = *(s16 *)((char *)D_00C13B10[local_28].f50 + 2) - 120;
                local_20b->f04 = 0;
                local_20b->f08 = *(s16 *)D_00C13B10[local_28].f54 - 160;
                local_20b->f0A = *(s16 *)((char *)D_00C13B10[local_28].f54 + 2) - 120;
                local_20b->f0C = 0;
                local_20b->f10 = *(s16 *)D_00C13B10[local_28].f58 - 160;
                local_20b->f12 = *(s16 *)((char *)D_00C13B10[local_28].f58 + 2) - 120;
                local_20b->f14 = 0;
                local_20b->f18 = *(s16 *)D_00C13B10[local_28].f5C - 160;
                local_20b->f1A = *(s16 *)((char *)D_00C13B10[local_28].f5C + 2) - 120;
                local_20b->f1C = 0;
                local_20b->f20 = local_20b->f00 + local_20b->f08 + local_20b->f10 + local_20b->f18 >> 2;
                local_20b->f22 = local_20b->f02 + local_20b->f0A + local_20b->f12 + local_20b->f1A >> 2;
                local_20b->f00 -= local_20b->f20;
                local_20b->f02 -= local_20b->f22;
                local_20b->f08 -= local_20b->f20;
                local_20b->f0A -= local_20b->f22;
                local_20b->f10 -= local_20b->f20;
                local_20b->f12 -= local_20b->f22;
                local_20b->f18 -= local_20b->f20;
                local_20b->f1A -= local_20b->f22;
                D_00C13B10[local_28].f60 += D_00C13B10[local_28].f68;
                D_00C13B10[local_28].f62 += D_00C13B10[local_28].f6A;
                D_00C13B10[local_28].f64 += D_00C13B10[local_28].f6C;
                D_00C13B10[local_28].f6C -= D_00C13B10[local_28].f6C >> 4;
                D_00C13B10[local_28].f6A += 4;
                func_00662598((P_009E5084 *)(local_28 * 128 + (int)&D_00C13B10[0].f70), (S_005D2B8F_C *)local_30f);
                func_00662E50((S_005D2B8F_C *)local_30f, (P_00A97BB4 *)D_008F50F0);
                local_30f->f12 = local_20b->f20 * 4 + D_00C13B10[local_28].f60;
                local_30f->f16 = local_20b->f22 * 4 + D_00C13B10[local_28].f62;
                local_30f->f1A = local_18p + D_00C13B10[local_28].f64;
                func_00663133(local_30f);
                func_006631C7((S_00660E0B_8 *)local_30f);
                func_00666D40();
                func_006679D7((P_00A2AB88 *)local_20b, (S_006672BF_C *)((int)local_20b + 8), (S_006672BF_10 *)((int)local_20b + 16), (S_006672BF_14 *)((int)local_20b + 24), (int *)((int)&D_00C13B10[0].f08 + local_28 * 128 + D_00C30960 * 40), (int *)((int)&D_00C13B10[0].f10 + local_28 * 128 + D_00C30960 * 40), (int *)((int)&D_00C13B10[0].f18 + local_28 * 128 + D_00C30960 * 40), (int *)((int)&D_00C13B10[0].f20 + local_28 * 128 + D_00C30960 * 40), (int)&local_4i, (int *)(int)&local_14a);
                D_00C13B10[local_28].f70 += D_00C13B10[local_28].f78;
                D_00C13B10[local_28].f72 += D_00C13B10[local_28].f7A;
                D_00C13B10[local_28].f74 += D_00C13B10[local_28].f7C;
                if (local_10n < 20) {
                    func_00666D6A(11, 4, func_00429924(D_008F50E8));
                } else {
                    func_00666D6A(11, 4, func_00429924(D_008F50EC));
                }
                func_00669EEE((S_00669EEE_m64 *)((int)&D_00C13B10[0].f00 + local_28 * 128 + D_00C30960 * 40));
                local_10n++;
                if (local_10n >= 40) {
                    local_10n = 0;
                }
            }
        } else {
            local_8h -= 30;
            if (local_8h < 5) {
                local_Cj->f02++;
                return;
            }
            local_Cj->f00 = 0xffff;
            if (D_008F50E8 >= 0) {
                func_00429868(D_008F50E8);
                D_008F50E8 = -1;
            }
            if (D_008F50EC >= 0) {
                func_00429868(D_008F50EC);
                D_008F50EC = -1;
            }
            return;
        }
    }
    local_Cj->f02++;
}

/* @draft 0x005D690C ff7 func_005D690C */
void func_005D690C(void)
{
    int local_8a;
    S_005D690C_m4 *local_4i;

    local_4i = (S_005D690C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4i->f02 == 1) {
        D_00BEE214 |= 7;
        for (local_8a = 0; local_8a < 10; local_8a++) {
            D_00BD2828[local_8a].f25 |= 2;
            D_00BD2828[local_8a].f25 &= 0x7f;
            D_00BD2828[local_8a].f25 |= 4;
        }
        local_4i->f00 = 0xffff;
    }
    local_4i->f02++;
}
