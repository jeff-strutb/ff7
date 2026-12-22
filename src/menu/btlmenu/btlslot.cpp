#include "game.h"

/* @draft 0x006D2AD0 ff7 func_006D2AD0 */
int func_006D2AD0(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (!D_00DB1818[local_4i]) {
            local_8a = D_00DABA81[local_4i].f0F * 0xffff / D_00DABA81[local_4i].f11;
            return local_8a;
        }
    }
    return 0;
}

/* @draft 0x006D2B36 ff7 func_006D2B36 */
void func_006D2B36(s16 arg0)
{
    s16 local_18[2];
    s16 local_14g[2];
    s16 local_10e[2];
    s16 local_Cg[2];
    int local_8g;
    S_006D2B36_m4 *local_4i;

    local_4i = (S_006D2B36_m4 *)D_00DABA80;
    local_18[0] = 288;
    local_18[1] = arg0 * 32 + 364;
    local_14g[0] = 120;
    local_14g[1] = 2;
    local_10e[0] = D_00DB5198[arg0] >> 8;
    local_Cg[1] = D_00DB4EF0[arg0] >> 8;
    local_10e[1] = local_4i[arg0].f12;
    local_Cg[0] = D_00DB4F18[arg0];
    local_8g = -0x7fff7f01;
    func_006EC54C((S_006EC54C_8 *)(int)local_18, 0x3f19999a);
    local_18[0] = 414;
    local_18[1] = arg0 * 32 + 364;
    local_14g[0] = 60;
    local_14g[1] = 2;
    local_10e[0] = D_00DB5050[arg0] >> 8;
    local_Cg[1] = D_00DB5160[arg0] >> 8;
    local_10e[1] = local_4i[arg0].f16;
    local_Cg[0] = D_00DB5078[arg0];
    local_8g = -0x7fff0080;
    func_006EC54C((S_006EC54C_8 *)(int)local_18, 0x3f19999a);
}

/* @draft 0x006D2C50 ff7 func_006D2C50 */
void func_006D2C50(s16 arg0)
{
    s16 local_18[2];
    s16 local_14g[2];
    s16 local_10e[2];
    s16 local_Cg[2];
    int local_8g;
    S_006D2C50_m4 *local_4i;

    local_4i = (S_006D2C50_m4 *)D_00DABA80;
    local_18[0] = 144;
    local_18[1] = arg0 * 16 + 182;
    local_14g[0] = 60;
    local_14g[1] = 1;
    local_10e[0] = D_00DB5198[arg0] >> 8;
    local_Cg[1] = D_00DB4EF0[arg0] >> 8;
    local_10e[1] = local_4i[arg0].f12;
    local_Cg[0] = D_00DB4F18[arg0];
    local_8g = -0x7fff7f01;
    func_006F15BA((S_006F15BA_8 *)(int)local_18, 0x3f19999a);
    local_18[0] = 207;
    local_18[1] = arg0 * 16 + 182;
    local_14g[0] = 30;
    local_14g[1] = 1;
    local_10e[0] = D_00DB5050[arg0] >> 8;
    local_Cg[1] = D_00DB5160[arg0] >> 8;
    local_10e[1] = local_4i[arg0].f16;
    local_Cg[0] = D_00DB5078[arg0];
    local_8g = -0x7fff0080;
    func_006F15BA((S_006F15BA_8 *)(int)local_18, 0x3f19999a);
}

/* @draft 0x006D2D6A ff7 func_006D2D6A */
void func_006D2D6A(void)
{
    s16 local_Cb;
    int local_8;
    S_006D2D6A_m4 *local_4i;

    local_4i = (S_006D2D6A_m4 *)D_00DABA80;
    if (!D_00DB51D0) {
        for (local_Cb = 0; local_Cb < 3; local_Cb++) {
            D_00DB5088[local_Cb] = local_4i[local_Cb].f10 * 256;
            D_00DB50B8[local_Cb] = local_4i[local_Cb].f14 * 256;
        }
        D_00DB51D0 = 1;
    }
    D_00DB51CC += D_00910028;
    if (D_00DB51CC > 176) {
        D_00910028 = 0 - D_00910028;
    }
    if (D_00DB51CC < 0) {
        D_00DB51CC = 0;
        D_00910028 = 0 - D_00910028;
    }
    for (local_Cb = 0; local_Cb < 3; local_Cb++) {
        if (D_00DB1374[local_Cb].f00 == 255) {
            continue;
        }
        local_8 = local_4i[local_Cb].f10 * 256;
        if (D_00DB5088[local_Cb] > local_8) {
            D_00DB5088[local_Cb] -= local_4i[local_Cb].f12 * 256 / 240;
            if (D_00DB5088[local_Cb] < local_8) {
                D_00DB5088[local_Cb] = local_4i[local_Cb].f10 * 256;
            }
            D_00DB5198[local_Cb] = local_8;
            D_00DB4EF0[local_Cb] = D_00DB5088[local_Cb];
            D_00DB4F18[local_Cb] = 2;
        } else if (D_00DB5088[local_Cb] < local_8) {
            D_00DB5088[local_Cb] += local_4i[local_Cb].f12 * 256 / 240;
            if (D_00DB5088[local_Cb] > local_8) {
                D_00DB5088[local_Cb] = local_4i[local_Cb].f10 * 256;
            }
            D_00DB5198[local_Cb] = D_00DB5088[local_Cb];
            D_00DB4EF0[local_Cb] = local_8;
            D_00DB4F18[local_Cb] = 1;
        } else {
            D_00DB5198[local_Cb] = local_8;
            D_00DB4EF0[local_Cb] = local_8;
            D_00DB4F18[local_Cb] = 0;
        }
        local_8 = local_4i[local_Cb].f14 * 256;
        if (D_00DB50B8[local_Cb] > local_8) {
            D_00DB50B8[local_Cb] -= local_4i[local_Cb].f16 * 256 / 240;
            if (D_00DB50B8[local_Cb] < local_8) {
                D_00DB50B8[local_Cb] = local_4i[local_Cb].f14 * 256;
            }
            D_00DB5050[local_Cb] = local_8;
            D_00DB5160[local_Cb] = D_00DB50B8[local_Cb];
            D_00DB5078[local_Cb] = 2;
        } else if (D_00DB50B8[local_Cb] < local_8) {
            D_00DB50B8[local_Cb] += local_4i[local_Cb].f16 * 256 / 240;
            if (D_00DB50B8[local_Cb] > local_8) {
                D_00DB50B8[local_Cb] = local_4i[local_Cb].f14 * 256;
            }
            D_00DB5050[local_Cb] = D_00DB50B8[local_Cb];
            D_00DB5160[local_Cb] = local_8;
            D_00DB5078[local_Cb] = 1;
        } else {
            D_00DB5160[local_Cb] = local_8;
            D_00DB5050[local_Cb] = local_8;
            D_00DB5078[local_Cb] = 0;
        }
    }
}

/* @draft 0x006D31B8 ff7 func_006D31B8 */
void func_006D31B8(int arg0, int arg1)
{
    func_006EC4B7(176, arg0, (u8 *)(arg1 * 10 + (int)D_0090FEE8), 3, 0);
}

/* @draft 0x006D31DE ff7 func_006D31DE */
void func_006D31DE(int arg0, int arg1)
{
    func_006F1517(88, arg0, (u8 *)(arg1 * 10 + (int)D_0090FEE8), 3, 0);
}

/* @draft 0x006D3201 ff7 func_006D3201 */
void func_006D3201(void)
{
    int local_3Cn;
    int local_38h;
    int unused_34a[2];
    s16 local_2Cg;
    int unused_28n;
    s16 local_24c;
    int unused_20k[2];
    s16 local_18n;
    int unused_14h[4];
    S_006D3201_m4 *local_4i;

    local_4i = (S_006D3201_m4 *)D_00DABA80;
    if (D_0099A1B8) {
        func_006EDDBB(558, 338, 96, 8, 24, 5, 1, 0, 0, 0x3f19999a);
    } else {
        func_006EDDBB(558, 338, 112, 0, 24, 5, 1, 0, 0, 0x3f19999a);
    }
    func_006EDDBB(28, 338, 128, 16, 26, 5, 1, 0, 0, 0x3f19999a);
    func_006EDDBB(288, 338, 80, 0, 16, 5, 1, 0, 0, 0x3f19999a);
    func_006EDDBB(420, 338, 96, 0, 16, 5, 1, 0, 0, 0x3f19999a);
    func_006EDDBB(480, 338, 56, 0, 24, 5, 1, 0, 0, 0x3f19999a);
    func_006EDDBB(186, 338, 56, 8, 38, 5, 1, 0, 0, 0x3f19999a);
    if ((func_006C6CA8(5) != 2 && (func_006C6CA8(6) != 2 && (func_006C6CA8(4) != 2 && (func_006C6CA8(7) != 2 && (func_006C6CA8(27) != 2 && func_006C6CA8(26) != 2))))) || func_0041AAD7(128)) {
        for (local_18n = 0; local_18n < 3; local_18n++) {
            if (D_00DB1818[local_18n] == 255) {
                continue;
            }
            D_00BEC958[local_18n] &= ~0x633803;
            if ((!(D_00DB352C & 0xf) && D_00BEC958[local_18n]) || (!(D_00BEC958[local_18n] & 1 << D_00DB51D8[local_18n]) && D_00BEC958[local_18n])) {
                do {
                    D_00DB51D8[local_18n]++;
                    D_00DB51D8[local_18n] %= 27;
                } while (!(D_00BEC958[local_18n] & 1 << D_00DB51D8[local_18n]));
            }
            local_2Cg = !(D_00999EA4[local_18n].f0C & 1);
            func_006D2B36(local_18n);
            if (D_00DABA81[local_18n].f0F == 0x1e61) {
                local_3Cn = 14;
                for (local_24c = 0; local_24c < 13; local_24c++) {
                    if (*(u8 *)((char *)D_00DB1374 + D_0090AFE8[D_00DB1818[local_18n]] * 132 + local_24c + 16) == 255) {
                        break;
                    }
                    local_3Cn = func_006EB80E(local_3Cn, local_18n * 32 + 348, (D_00DB352C >> 3) - local_24c & 7, *(u8 *)((char *)D_00DB1374 + D_0090AFE8[D_00DB1818[local_18n]] * 132 + local_24c + 16), 0x3f19db23);
                }
            } else {
                if (func_006C6CA8(1) == 2 && (D_00DB5264 == local_18n && func_006C6CA8(24) != 2)) {
                    func_006EBCC3(28, local_18n * 32 + 348, (char *)(D_0090AFE8[D_00DB1818[local_18n]] * 132 + (int)&D_00DB1374[0].f10), D_00DB352C >> 3 & 1 ? 0 : 7, 0x3f19db23);
                } else {
                    func_006EBCC3(28, local_18n * 32 + 348, (char *)(D_0090AFE8[D_00DB1818[local_18n]] * 132 + (int)&D_00DB1374[0].f10), local_2Cg ? 7 : 2, 0x3f19db23);
                }
            }
            if (local_4i[local_18n].f18 == 0xffff) {
                if (func_006C6CA8(1) == 2 && D_00DB5264 == local_18n) {
                    func_006ED506(560, local_18n * 32 + 352, local_4i[local_18n].f18 / 0x400, 12, D_00DB51CC << 16 | D_00DB51CC / 2 * 256, 0x3f19999a);
                } else {
                    func_006ED506(560, local_18n * 32 + 352, local_4i[local_18n].f18 / 0x400, 12, -0x7f7f7fe0, 0x3f19999a);
                }
            } else {
                local_38h = -0x7fef7fc0;
                func_006ED506(560, local_18n * 32 + 352, local_4i[local_18n].f18 / 0x400, 12, local_38h, 0x3f19999a);
            }
            func_006EDDBB(554, local_18n * 32 + 350, 16, 0, 40, 10, 1, 0, 0, 0x3f19999a);
            if (D_00999F4E & 1 << local_18n) {
                local_38h = D_00910030[D_00DB352C >> 1 & 7];
            } else if (D_00BEC958[local_18n] & 0x10) {
                local_38h = D_00910030[0];
            } else if (D_00BEC958[local_18n] & 0x20) {
                local_38h = D_00910038;
            } else {
                local_38h = -0x7f7fdfb0;
            }
            func_006ED506(482, local_18n * 32 + 352, local_4i[local_18n].f1A / 0x400, 12, local_38h, 0x3f19999a);
            func_006EDDBB(476, local_18n * 32 + 350, 16, 0, 40, 10, 1, 0, 0, 0x3f19999a);
            if (func_006C6CA8(1) != 2 || func_0041AAD7(128)) {
                func_006ED506(196, local_18n * 32 + 350, local_4i[local_18n].f1C >> 2, 8, -0x7f800000, 0x3f19999a);
                func_006ED506(196, local_18n * 32 + 360, local_4i[local_18n].f1E >> 2, 8, -0x7f7fc000, 0x3f19999a);
                func_006EDDBB(190, local_18n * 32 + 348, 160, 16, 38, 12, 1, 0, 0, 0x3f19999a);
            }
            if (local_4i[D_00DB5264].f21 < 2 || (func_006C6CA8(1) != 2 || func_0041AAD7(128))) {
                if (local_2Cg) {
                    func_006EF8F4(288, local_18n * 32 + 348, D_00DB5088[local_18n] >> 8, 4, (D_00DB5088[local_18n] >> 8 > local_4i[local_18n].f12 / 4) + 6, 0x3f19999a);
                } else {
                    func_006EF8F4(288, local_18n * 32 + 348, D_00DB5088[local_18n] >> 8, 4, 2, 0x3f19999a);
                }
                func_006EDDBB(344, local_18n * 32 + 348, 216, 0, 4, 8, 1, 0, 0, 0x3f19999a);
            }
            if (local_4i[D_00DB5264].f21 < 3 || (func_006C6CA8(1) != 2 || func_0041AAD7(128))) {
                func_006EF8F4(352, local_18n * 32 + 348, local_4i[local_18n].f12, 4, local_2Cg ? 7 : 2, 0x3f19999a);
            }
            if (local_2Cg) {
                func_006EF8F4(416, local_18n * 32 + 348, D_00DB50B8[local_18n] >> 8, 4, (D_00DB50B8[local_18n] >> 8 > local_4i[local_18n].f16 / 4) + 6, 0x3f19999a);
            } else {
                func_006EF8F4(416, local_18n * 32 + 348, D_00DB50B8[local_18n] >> 8, 4, 2, 0x3f19999a);
            }
        }
    }
}

/* @draft 0x006D3BD4 ff7 func_006D3BD4 */
void func_006D3BD4(void)
{
    int local_3Cn;
    int local_38h;
    int unused_34a[2];
    s16 local_2Cg;
    int unused_28n;
    s16 local_24c;
    int unused_20k[2];
    s16 local_18n;
    int unused_14h[4];
    S_006D3BD4_m4 *local_4i;

    local_4i = (S_006D3BD4_m4 *)D_00DABA80;
    if (D_0099A1B8) {
        func_006F2F00(279, 169, 96, 8, 24, 5, 1, 0, 0, 0x3f19999a);
    } else {
        func_006F2F00(279, 169, 112, 0, 24, 5, 1, 0, 0, 0x3f19999a);
    }
    func_006F2F00(14, 169, 128, 16, 26, 5, 1, 0, 0, 0x3f19999a);
    func_006F2F00(144, 169, 80, 0, 16, 5, 1, 0, 0, 0x3f19999a);
    func_006F2F00(210, 169, 96, 0, 16, 5, 1, 0, 0, 0x3f19999a);
    func_006F2F00(240, 169, 56, 0, 24, 5, 1, 0, 0, 0x3f19999a);
    func_006F2F00(93, 169, 56, 8, 38, 5, 1, 0, 0, 0x3f19999a);
    if ((func_006C6CA8(5) != 2 && (func_006C6CA8(6) != 2 && (func_006C6CA8(4) != 2 && (func_006C6CA8(7) != 2 && (func_006C6CA8(27) != 2 && func_006C6CA8(26) != 2))))) || func_0041AAD7(128)) {
        for (local_18n = 0; local_18n < 3; local_18n++) {
            if (D_00DB1818[local_18n] == 255) {
                continue;
            }
            D_00BEC958[local_18n] &= ~0x633803;
            if ((!(D_00DB352C & 0xf) && D_00BEC958[local_18n]) || (!(D_00BEC958[local_18n] & 1 << D_00DB51D8[local_18n]) && D_00BEC958[local_18n])) {
                do {
                    D_00DB51D8[local_18n]++;
                    D_00DB51D8[local_18n] %= 27;
                } while (!(D_00BEC958[local_18n] & 1 << D_00DB51D8[local_18n]));
            }
            local_2Cg = !(D_00999EA4[local_18n].f0C & 1);
            func_006D2C50(local_18n);
            if (D_00DABA81[local_18n].f0F == 0x1e61) {
                local_3Cn = 14;
                for (local_24c = 0; local_24c < 13; local_24c++) {
                    if (*(u8 *)((char *)D_00DB1374 + D_0090AFE8[D_00DB1818[local_18n]] * 132 + local_24c + 16) == 255) {
                        break;
                    }
                    local_3Cn = func_006F08C1(local_3Cn, local_18n * 16 + 174, (D_00DB352C >> 3) - local_24c & 7, *(u8 *)((char *)D_00DB1374 + D_0090AFE8[D_00DB1818[local_18n]] * 132 + local_24c + 16), 0x3f19db23);
                }
            } else {
                if (func_006C6CA8(1) == 2 && (D_00DB5264 == local_18n && func_006C6CA8(24) != 2)) {
                    func_006F0CEA(14, local_18n * 16 + 174, (char *)(D_0090AFE8[D_00DB1818[local_18n]] * 132 + (int)&D_00DB1374[0].f10), D_00DB352C >> 3 & 1 ? 0 : 7, 0x3f19db23);
                } else {
                    func_006F0CEA(14, local_18n * 16 + 174, (char *)(D_0090AFE8[D_00DB1818[local_18n]] * 132 + (int)&D_00DB1374[0].f10), local_2Cg ? 7 : 2, 0x3f19db23);
                }
            }
            if (local_4i[local_18n].f18 == 0xffff) {
                if (func_006C6CA8(1) == 2 && D_00DB5264 == local_18n) {
                    func_006F261D(280, local_18n * 16 + 176, local_4i[local_18n].f18 / 0x800, 6, D_00DB51CC << 16 | D_00DB51CC / 2 * 256, 0x3f19999a);
                } else {
                    func_006F261D(280, local_18n * 16 + 176, local_4i[local_18n].f18 / 0x800, 6, -0x7f7f7fe0, 0x3f19999a);
                }
            } else {
                local_38h = -0x7fef7fc0;
                func_006F261D(280, local_18n * 16 + 176, local_4i[local_18n].f18 / 0x800, 6, local_38h, 0x3f19999a);
            }
            func_006F2F00(277, local_18n * 16 + 175, 16, 0, 40, 10, 1, 0, 0, 0x3f19999a);
            if (D_00999F4E & 1 << local_18n) {
                local_38h = D_00910030[D_00DB352C >> 1 & 7];
            } else if (D_00BEC958[local_18n] & 0x10) {
                local_38h = D_00910030[0];
            } else if (D_00BEC958[local_18n] & 0x20) {
                local_38h = D_00910038;
            } else {
                local_38h = -0x7f7fdfb0;
            }
            func_006F261D(241, local_18n * 16 + 176, local_4i[local_18n].f1A / 0x800, 6, local_38h, 0x3f19999a);
            func_006F2F00(238, local_18n * 16 + 175, 16, 0, 40, 10, 1, 0, 0, 0x3f19999a);
            if (func_006C6CA8(1) != 2 || func_0041AAD7(128)) {
                func_006F261D(98, local_18n * 16 + 175, local_4i[local_18n].f1C >> 3, 4, -0x7f800000, 0x3f19999a);
                func_006F261D(98, local_18n * 16 + 180, local_4i[local_18n].f1E >> 3, 4, -0x7f7fc000, 0x3f19999a);
                func_006F2F00(95, local_18n * 16 + 174, 160, 16, 38, 12, 1, 0, 0, 0x3f19999a);
            }
            if (local_4i[D_00DB5264].f21 < 2 || (func_006C6CA8(1) != 2 || func_0041AAD7(128))) {
                if (local_2Cg) {
                    func_006F3116(144, local_18n * 16 + 174, D_00DB5088[local_18n] >> 8, 4, (D_00DB5088[local_18n] >> 8 > local_4i[local_18n].f12 / 4) + 6, 0x3f19999a);
                } else {
                    func_006F3116(144, local_18n * 16 + 174, D_00DB5088[local_18n] >> 8, 4, 2, 0x3f19999a);
                }
                func_006F2F00(172, local_18n * 16 + 174, 216, 0, 4, 8, 1, 0, 0, 0x3f19999a);
            }
            if (local_4i[D_00DB5264].f21 < 3 || (func_006C6CA8(1) != 2 || func_0041AAD7(128))) {
                func_006F3116(176, local_18n * 16 + 174, local_4i[local_18n].f12, 4, local_2Cg ? 7 : 2, 0x3f19999a);
            }
            if (local_2Cg) {
                func_006F3116(208, local_18n * 16 + 174, D_00DB50B8[local_18n] >> 8, 4, (D_00DB50B8[local_18n] >> 8 > local_4i[local_18n].f16 / 4) + 6, 0x3f19999a);
            } else {
                func_006F3116(208, local_18n * 16 + 174, D_00DB50B8[local_18n] >> 8, 4, 2, 0x3f19999a);
            }
        }
    }
}

/* @draft 0x006D459B ff7 func_006D459B */
void func_006D459B(int arg0)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    S_006EBCC3_10 *local_Ci;
    u8 local_8h;
    S_006D459B_m4 *local_4i;

    local_4i = (S_006D459B_m4 *)D_00DABA80;
    if (func_006C6CA8(5) != 2 && (func_006C6CA8(6) != 2 && (func_006C6CA8(4) != 2 && (func_006C6CA8(7) != 2 && (func_006C6CA8(27) != 2 && func_006C6CA8(26) != 2))))) {
        for (local_1Cj = 0; local_1Cj < local_4i[D_00DB5264].f21; local_1Cj++) {
            for (local_20i = 0; local_20i < 4; local_20i++) {
                local_24k = local_1Cj * 88 + (local_1Cj ? 16 : 0) + 156;
                local_10 = local_1Cj * 4 + local_20i;
                if (*(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76) != 255) {
                    *(int *)&local_8h = *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 79) & 2 ? 0 : 7;
                    if (*(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76) == 20) {
                        local_Ci = func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76), 8);
                        for (local_14b = 0; local_14b < 32; local_14b++) {
                            if (*(u8 *)((char *)local_Ci + local_14b) == 255) {
                                break;
                            }
                            local_24k = func_006EB80E(local_24k, local_20i * 24 + 350, (D_00DB352C >> 1) - local_14b & 7, *(u8 *)((char *)local_Ci + local_14b), 0x3f004189);
                        }
                    } else if (*(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76) == 7) {
                        if (D_00DB352C & 0x40) {
                            func_006EBCC3(local_1Cj * 88 + (local_1Cj ? 16 : 0) + 156, local_20i * 24 + 350, (char *)func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76), 8), local_8h, 0x3f004189);
                        } else {
                            func_006EBCC3(local_1Cj * 88 + (local_1Cj ? 16 : 0) + 156, local_20i * 24 + 350, (char *)func_004195AC(5, 8, 8), local_8h, 0x3f004189);
                        }
                    } else {
                        func_006EBCC3(local_1Cj * 88 + (local_1Cj ? 16 : 0) + 156, local_20i * 24 + 350, (char *)func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76), 8), local_8h, 0x3f004189);
                        local_18e = func_006EB662((char *)func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76), 8));
                    }
                    if (*(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 79) & 0x10) {
                        func_006EDDBB(local_1Cj * 88 + (local_1Cj ? 16 : 0) + local_18e + 152, local_20i * 24 + 354, 128, 8, 8, 8, 2, 0, 0, 0x3f004189);
                    }
                }
            }
        }
    }
}

/* @draft 0x006D49B4 ff7 func_006D49B4 */
void func_006D49B4(int arg0)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    S_006EBCC3_10 *local_Ci;
    u8 local_8h;
    S_006D49B4_m4 *local_4i;

    local_4i = (S_006D49B4_m4 *)D_00DABA80;
    if (func_006C6CA8(5) != 2 && (func_006C6CA8(6) != 2 && (func_006C6CA8(4) != 2 && (func_006C6CA8(7) != 2 && (func_006C6CA8(27) != 2 && func_006C6CA8(26) != 2))))) {
        for (local_1Cj = 0; local_1Cj < local_4i[D_00DB5264].f21; local_1Cj++) {
            for (local_20i = 0; local_20i < 4; local_20i++) {
                local_24k = local_1Cj * 44 + (local_1Cj ? 8 : 0) + 78;
                local_10 = local_1Cj * 4 + local_20i;
                if (*(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76) != 255) {
                    *(int *)&local_8h = *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 79) & 2 ? 0 : 7;
                    if (*(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76) == 20) {
                        local_Ci = func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76), 8);
                        for (local_14b = 0; local_14b < 32; local_14b++) {
                            if (*(u8 *)((char *)local_Ci + local_14b) == 255) {
                                break;
                            }
                            local_24k = func_006F08C1(local_24k, local_20i * 12 + 175, (D_00DB352C >> 1) - local_14b & 7, *(u8 *)((char *)local_Ci + local_14b), 0x3f004189);
                        }
                    } else if (*(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76) == 7) {
                        if (D_00DB352C & 0x40) {
                            func_006F0CEA(local_1Cj * 44 + (local_1Cj ? 8 : 0) + 78, local_20i * 12 + 175, (char *)func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76), 8), local_8h, 0x3f004189);
                        } else {
                            func_006F0CEA(local_1Cj * 44 + (local_1Cj ? 8 : 0) + 78, local_20i * 12 + 175, (char *)func_004195AC(5, 8, 8), local_8h, 0x3f004189);
                        }
                    } else {
                        func_006F0CEA(local_1Cj * 44 + (local_1Cj ? 8 : 0) + 78, local_20i * 12 + 175, (char *)func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76), 8), local_8h, 0x3f004189);
                        local_18e = func_006F0718((char *)func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 76), 8));
                    }
                    if (*(u8 *)((char *)local_4i + D_00DB5264 * 1088 + local_10 * 6 + 79) & 0x10) {
                        func_006F2F00(local_1Cj * 44 + (local_1Cj ? 8 : 0) + local_18e + 76, local_20i * 12 + 177, 128, 8, 8, 8, 2, 0, 0, 0x3f004189);
                    }
                }
            }
        }
    }
}

/* @draft 0x006D4DBE ff7 func_006D4DBE */
void func_006D4DBE(void)
{
    s16 local_34k;
    s16 local_30;
    int local_2Cl;
    s16 local_28f[2];
    s16 local_24d[2];
    s16 local_20e[2];
    s16 local_1Ce;
    S_006D4DBE_m18 *local_18c;
    int unused_14k;
    s16 local_10n;
    S_006D4DBE_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_18c = (S_006D4DBE_m18 *)&D_0099DA04[0].f00;
    local_Cj = (S_006D4DBE_mC *)(D_00DB5264 * 0x700 + (int)D_00DB36C0);
    if (D_0099D7C0 > 3) {
        local_28f[0] = 3;
        local_28f[1] = D_0099D7C0 * 2;
        local_24d[0] = local_Cj->f14;
        local_24d[1] = 614;
        local_20e[0] = 354;
        local_20e[1] = 20;
        local_1Ce = 100;
        func_006ED430((S_006ED430_8 *)(int)local_28f, 0x3ecd4fdf);
    }
    local_8h = local_Cj->f24 * 8;
    local_34k = local_Cj->f14;
    if (local_8h) {
        local_30 = 4;
    } else {
        local_30 = 3;
    }
    func_006C6C9E(5);
    for (local_10n = 0; local_10n < local_30; local_10n++) {
        local_2Cl = local_34k + local_10n;
        if (D_00DB525C == 3 || D_00DB525C == 10) {
            local_4i = local_18c[local_2Cl].f04 & 2 ? 0 : 7;
        } else {
            local_4i = local_18c[local_2Cl].f04 & 8 ? 0 : 7;
        }
        if (local_18c[local_2Cl].f00 != 0xffff) {
            func_006D50B0(94, local_8h + local_10n * 32 + 356, local_18c[local_2Cl].f00, 0, 0x3ecd4fdf);
            func_006EBDCC(366, local_8h + local_10n * 32 + 364, 213, local_4i, 0x3ecd4fdf);
            func_006EF8F4(378, local_8h + local_10n * 32 + 364, local_18c[local_2Cl].f02, 2, local_4i, 0x3ecd4fdf);
        }
    }
    for (local_10n = 0; local_10n < local_30; local_10n++) {
        local_2Cl = local_34k + local_10n;
        if (D_00DB525C == 3 || D_00DB525C == 10) {
            local_4i = local_18c[local_2Cl].f04 & 2 ? 0 : 7;
        } else {
            local_4i = local_18c[local_2Cl].f04 & 8 ? 0 : 7;
        }
        if (local_18c[local_2Cl].f00 != 0xffff) {
            func_006EBCC3(130, local_8h + local_10n * 32 + 360, (char *)func_004195AC(4, local_18c[local_2Cl].f00, 8), local_4i, 0x3ecd4fdf);
        }
    }
    func_006C6CA3(5);
}

/* @draft 0x006D50B0 ff7 func_006D50B0 */
void func_006D50B0(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (arg2 < 128) {
        local_10i = 0;
    } else if (arg2 < 256) {
        local_4i = arg2 - 128;
        if (local_4i < 16) {
            local_10i = 1;
        } else if (local_4i < 32) {
            local_10i = 3;
        } else if (local_4i < 48) {
            local_10i = 2;
        } else if (local_4i < 62) {
            local_10i = 5;
        } else if (local_4i < 73) {
            local_10i = 4;
        } else if (local_4i < 87) {
            local_10i = 9;
        } else if (local_4i < 101) {
            local_10i = 6;
        } else if (local_4i < 114) {
            local_10i = 7;
        } else {
            local_10i = 8;
        }
    } else if (arg2 < 288) {
        local_10i = 10;
    } else {
        local_10i = 11;
    }
    local_8e = (local_10i & 1) * 16 + 96;
    local_Cd = local_10i / 2 * 16 + 112;
    func_006EDDBB(arg0, arg1, local_8e, local_Cd, 16, 16, 1, 0, 0, arg4);
}

/* @draft 0x006D51C7 ff7 func_006D51C7 */
void func_006D51C7(void)
{
    s16 local_34k;
    s16 local_30;
    int local_2Cl;
    s16 local_28f[2];
    s16 local_24d[2];
    s16 local_20e[2];
    s16 local_1Ce;
    S_006D51C7_m18 *local_18c;
    int unused_14k;
    s16 local_10n;
    S_006D51C7_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_18c = (S_006D51C7_m18 *)&D_0099DA04[0].f00;
    local_Cj = (S_006D51C7_mC *)(D_00DB5264 * 0x700 + (int)D_00DB36C0);
    if (D_0099D7C0 > 3) {
        local_28f[0] = 3;
        local_28f[1] = D_0099D7C0 * 2;
        local_24d[0] = local_Cj->f14;
        local_24d[1] = 307;
        local_20e[0] = 177;
        local_20e[1] = 10;
        local_1Ce = 50;
        func_006F2547((S_006F2547_8 *)(int)local_28f, 0x3ecd4fdf);
    }
    local_8h = local_Cj->f24 * 4;
    local_34k = local_Cj->f14;
    if (local_8h) {
        local_30 = 4;
    } else {
        local_30 = 3;
    }
    func_006C6C9E(5);
    for (local_10n = 0; local_10n < local_30; local_10n++) {
        local_2Cl = local_34k + local_10n;
        if (D_00DB525C == 3 || D_00DB525C == 10) {
            local_4i = local_18c[local_2Cl].f04 & 2 ? 0 : 7;
        } else {
            local_4i = local_18c[local_2Cl].f04 & 8 ? 0 : 7;
        }
        if (local_18c[local_2Cl].f00 != 0xffff) {
            func_006D54B6(47, local_8h + local_10n * 16 + 178, local_18c[local_2Cl].f00, 0, 0x3ecd4fdf);
            func_006F0DF3(183, local_8h + local_10n * 16 + 182, 213, local_4i, 0x3ecd4fdf);
            func_006F3116(189, local_8h + local_10n * 16 + 182, local_18c[local_2Cl].f02, 2, local_4i, 0x3ecd4fdf);
        }
    }
    for (local_10n = 0; local_10n < local_30; local_10n++) {
        local_2Cl = local_34k + local_10n;
        if (D_00DB525C == 3 || D_00DB525C == 10) {
            local_4i = local_18c[local_2Cl].f04 & 2 ? 0 : 7;
        } else {
            local_4i = local_18c[local_2Cl].f04 & 8 ? 0 : 7;
        }
        if (local_18c[local_2Cl].f00 != 0xffff) {
            func_006F0CEA(65, local_8h + local_10n * 16 + 180, (char *)func_004195AC(4, local_18c[local_2Cl].f00, 8), local_4i, 0x3ecd4fdf);
        }
    }
    func_006C6CA3(5);
}

/* @draft 0x006D54B6 ff7 func_006D54B6 */
void func_006D54B6(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    if (arg2 < 128) {
        local_10i = 0;
    } else if (arg2 < 256) {
        local_4i = arg2 - 128;
        if (local_4i < 16) {
            local_10i = 1;
        } else if (local_4i < 32) {
            local_10i = 3;
        } else if (local_4i < 48) {
            local_10i = 2;
        } else if (local_4i < 62) {
            local_10i = 5;
        } else if (local_4i < 73) {
            local_10i = 4;
        } else if (local_4i < 87) {
            local_10i = 9;
        } else if (local_4i < 101) {
            local_10i = 6;
        } else if (local_4i < 114) {
            local_10i = 7;
        } else {
            local_10i = 8;
        }
    } else if (arg2 < 288) {
        local_10i = 10;
    } else {
        local_10i = 11;
    }
    local_8e = (local_10i & 1) * 16 + 96;
    local_Cd = local_10i / 2 * 16 + 112;
    func_006F2F00(arg0, arg1, local_8e, local_Cd, 16, 16, 1, 0, 0, arg4);
}

/* @draft 0x006D55CD ff7 func_006D55CD */
void func_006D55CD(void)
{
    S_006D55CD_m28 *local_28h;
    S_006D55CD_m24 *local_24f;
    S_006D55CD_m20 *local_20d;
    S_006D55CD_m1C *local_1Cf;
    u8 *local_18a;
    s16 local_14o;
    int unused_10g[4];

    if (D_00DB1818[D_00DB5268] == 255) {
    } else {
        local_18a = (u8 *)(D_00DB5268 * 0x440 + (int)&D_00DABA81[0].fAB);
        for (local_14o = 0; local_14o < D_00DB4B8C; local_14o++) {
            func_006EBCC3(176, local_14o * 30 + 368, (char *)func_004195AC(3, local_18a[local_14o], 8), 7, 0x3e9a1cac);
        }
        func_006EDDBB(170, 356, 56, 0, 24, 6, 1, 0, 0, 0x3e9a1cac);
        func_006EDDBB(228, 356, 200, 24, 26, 6, 1, 0, 0, 0x3e9a1cac);
        func_006EDDBB(280, 352, D_00910053[D_00DB1374[D_0090AFE8[D_00DB1818[D_00DB5268]]].f0E], 16, 8, 8, 1, 0, 0, 0x3e9a1cac);
        if (func_006C3DB2() && func_0066DC3B(1, D_00DB25EC)) {
            local_1Cf = (S_006D55CD_m1C *)D_00DB25EC->f70;
            local_1Cf->f00 = 0x43260000;
            local_1Cf->f04 = 0x43b10000;
            local_1Cf->f08 = 0x3ecd4fdf;
            local_1Cf->f0C = 0x3f800000;
            local_1Cf->f10 = -0x6f700000;
            local_1Cf->f14 = -0x1000000;
            local_20d = (S_006D55CD_m20 *)((int)D_00DB25EC->f70 + 32);
            local_20d->f00 = 0x43260000;
            local_20d->f04 = (float)D_0091004F[D_00DB4B8C] + 354.0f - 9.0f;
            local_20d->f08 = 0x3ecd4fdf;
            local_20d->f0C = 0x3f800000;
            local_20d->f10 = -0x6f700000;
            local_20d->f14 = -0x1000000;
            local_24f = (S_006D55CD_m24 *)((int)D_00DB25EC->f70 + 64);
            local_24f->f00 = 0x43d50000;
            local_24f->f04 = 0x43b10000;
            local_24f->f08 = 0x3ecd4fdf;
            local_24f->f0C = 0x3f800000;
            local_24f->f10 = -0x6f700000;
            local_24f->f14 = -0x1000000;
            local_28h = (S_006D55CD_m28 *)((int)D_00DB25EC->f70 + 96);
            local_28h->f00 = 0x43d50000;
            local_28h->f04 = (float)D_0091004F[D_00DB4B8C] + 354.0f - 9.0f;
            local_28h->f08 = 0x3ecd4fdf;
            local_28h->f0C = 0x3f800000;
            local_28h->f10 = -0x6f700000;
            local_28h->f14 = -0x1000000;
        }
    }
}

/* @draft 0x006D588A ff7 func_006D588A */
void func_006D588A(void)
{
    S_006D588A_m28 *local_28h;
    S_006D588A_m24 *local_24f;
    S_006D588A_m20 *local_20d;
    S_006D588A_m1C *local_1Cf;
    u8 *local_18a;
    s16 local_14o;
    int unused_10g[4];

    if (D_00DB1818[D_00DB5268] == 255) {
    } else {
        local_18a = (u8 *)(D_00DB5268 * 0x440 + (int)&D_00DABA81[0].fAB);
        for (local_14o = 0; local_14o < D_00DB4B8C; local_14o++) {
            func_006F0CEA(88, local_14o * 15 + 184, (char *)func_004195AC(3, local_18a[local_14o], 8), 7, 0x3e9a1cac);
        }
        func_006F2F00(85, 178, 56, 0, 24, 6, 1, 0, 0, 0x3e9a1cac);
        func_006F2F00(114, 178, 200, 24, 26, 6, 1, 0, 0, 0x3e9a1cac);
        func_006F2F00(140, 176, D_00910053[D_00DB1374[D_0090AFE8[D_00DB1818[D_00DB5268]]].f0E], 16, 8, 8, 1, 0, 0, 0x3e9a1cac);
        if (func_006C3DB2() && func_0066DC3B(1, D_00DB25EC)) {
            local_1Cf = (S_006D588A_m1C *)D_00DB25EC->f70;
            local_1Cf->f00 = (float)D_00DB2644 + 83.0f;
            local_1Cf->f04 = (float)D_00DB2648 + 177.0f;
            local_1Cf->f08 = 0x3ecd4fdf;
            local_1Cf->f0C = 0x3f800000;
            local_1Cf->f10 = -0x6f700000;
            local_1Cf->f14 = -0x1000000;
            local_20d = (S_006D588A_m20 *)((int)D_00DB25EC->f70 + 32);
            local_20d->f00 = (float)D_00DB2644 + 83.0f;
            local_20d->f04 = (float)D_00910057[D_00DB4B8C] + 177.0f - 6.0f + (float)D_00DB2648;
            local_20d->f08 = 0x3ecd4fdf;
            local_20d->f0C = 0x3f800000;
            local_20d->f10 = -0x6f700000;
            local_20d->f14 = -0x1000000;
            local_24f = (S_006D588A_m24 *)((int)D_00DB25EC->f70 + 64);
            local_24f->f00 = (float)D_00DB2644 + 213.0f;
            local_24f->f04 = (float)D_00DB2648 + 177.0f;
            local_24f->f08 = 0x3ecd4fdf;
            local_24f->f0C = 0x3f800000;
            local_24f->f10 = -0x6f700000;
            local_24f->f14 = -0x1000000;
            local_28h = (S_006D588A_m28 *)((int)D_00DB25EC->f70 + 96);
            local_28h->f00 = (float)D_00DB2644 + 213.0f;
            local_28h->f04 = (float)D_00910057[D_00DB4B8C] + 177.0f - 6.0f + (float)D_00DB2648;
            local_28h->f08 = 0x3ecd4fdf;
            local_28h->f0C = 0x3f800000;
            local_28h->f10 = -0x6f700000;
            local_28h->f14 = -0x1000000;
        }
    }
}

/* @draft 0x006D5B7A ff7 func_006D5B7A */
void func_006D5B7A(void)
{
    s16 local_38j;
    s16 local_34h;
    int local_30i;
    S_006D5B7A_m2C *local_2Ci;
    s16 local_28g[2];
    s16 local_24d[2];
    s16 local_20e[2];
    s16 local_1Cf;
    int local_18p;
    s16 local_14a;
    int unused_10j;
    S_006D5B7A_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_4i = (int)D_00DABA80;
    local_2Ci = (S_006D5B7A_m2C *)(D_00DB5264 * 0x440 + (int)D_00DABB88);
    local_Cj = (S_006D5B7A_mC *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].f70);
    local_28g[0] = 3;
    local_28g[1] = 18;
    local_24d[0] = local_Cj->f14;
    local_24d[1] = 476;
    local_20e[0] = 354;
    local_20e[1] = 20;
    local_1Cf = 100;
    func_006ED430((S_006ED430_8 *)(int)local_28g, 0x3ecd4fdf);
    local_8h = local_Cj->f24 * 8;
    local_38j = local_Cj->f14 * 3;
    local_30i = local_Cj->f00 + local_Cj->f04 * 3 + local_Cj->f14 * 3;
    if (local_8h) {
        local_34h = 4;
    } else {
        local_34h = 3;
    }
    func_006C6C9E(6);
    for (local_14a = 0; local_14a < local_34h; local_14a++) {
        for (local_18p = 0; local_18p < 3; local_18p++) {
            if (local_2Ci[local_18p + local_38j + local_14a * 3].f00 != 255) {
                func_006EBCC3(local_18p * 156 + 42, local_8h + local_14a * 32 + 360, (char *)func_004195AC(0, local_2Ci[local_18p + local_38j + local_14a * 3].f00, 8), local_2Ci[local_18p + local_38j + local_14a * 3].f06 & 2 ? 0 : 7, 0x3ecd4fdf);
            }
        }
    }
    for (local_14a = 0; local_14a < local_34h; local_14a++) {
        for (local_18p = 0; local_18p < 3; local_18p++) {
            if (local_2Ci[local_18p + local_38j + local_14a * 3].f00 != 255 && local_2Ci[local_18p + local_38j + local_14a * 3].f06 & 0x10) {
                func_006EDDBB(local_18p * 156 + 146, local_8h + local_14a * 32 + 364, 128, 8, 8, 8, 2, 0, 0, 0x3ecd4fdf);
            }
        }
    }
    func_006D5E25(528, 348, 0);
    func_006C6CA3(6);
}

/* @draft 0x006D5E25 ff7 func_006D5E25 */
void func_006D5E25(int arg0, int arg1, int arg2)
{
    int local_10g;
    S_006D5E25_mC *local_Cg;
    int unused_8l[2];

    func_006EDDBB(arg0 + 6, arg1, 0, 16, 40, 16, 1, 0, 0, 0x3ecd4fdf);
    switch (arg2) {
    case 0:
        local_Cg = (S_006D5E25_mC *)(D_00DB5264 * 0x440 + (int)D_00DABB88);
        local_10g = D_00DB3688[D_00DB5264].f70 + D_00DB3688[D_00DB5264].f74 * 3 + D_00DB3688[D_00DB5264].f84 * 3;
        if (local_Cg[local_10g].f00 != 255 && local_Cg[local_10g].f02) {
            func_006EBCC3(arg0 - 10, arg1 + 78, (char *)func_004195AC(5, 14, 8), 7, 0x3ecd4fdf);
        }
        break;
    case 1:
        local_Cg = (S_006D5E25_mC *)(D_00DB5264 * 0x440 + (int)D_00DABD48);
        local_10g = D_00DB3688[D_00DB5264].fA8 + D_00DB3688[D_00DB5264].fAC + D_00DB3688[D_00DB5264].fBC;
        break;
    case 2:
        local_Cg = (S_006D5E25_mC *)(D_00DB5264 * 0x440 + (int)D_00DABDC8);
        local_10g = D_00DB3688[D_00DB5264].fE0 + D_00DB3688[D_00DB5264].fE4 * 2 + D_00DB3688[D_00DB5264].fF4 * 2;
    }
    if (local_Cg[local_10g].f00 != 255) {
        if (arg2 != 2) {
            if (local_Cg[local_10g].f04) {
                func_006EBCC3(arg0 - 10, arg1 + 56, (char *)func_004195AC(5, 15, 8), 7, 0x3ecd4fdf);
                if (local_Cg[local_10g].f04 != 255) {
                    func_006EF8F4(arg0 + 38, arg1 + 60, local_Cg[local_10g].f04, 2, 7, 0x3ecd4fdf);
                } else {
                    func_006EDDBB(arg0 + 38, arg1 + 60, 144, 96, 16, 8, 6, 0, 0, 0x3ecd4fdf);
                }
                func_006EDDBB(arg0 + 70, arg1 + 60, 120, 8, 8, 8, 7, 0, 0, 0x3ecd4fdf);
            }
            if (local_Cg[local_10g].f02) {
                if (local_Cg[local_10g].f02 != 255) {
                    func_006EF8F4(arg0 + 38, arg1 + 84, local_Cg[local_10g].f02, 2, 7, 0x3ecd4fdf);
                } else {
                    func_006EDDBB(arg0 + 38, arg1 + 84, 144, 96, 16, 8, 6, 0, 0, 0x3ecd4fdf);
                }
                func_006EDDBB(arg0 + 70, arg1 + 84, 120, 8, 8, 8, 7, 0, 0, 0x3ecd4fdf);
            }
        }
        func_006EF8F4(arg0, arg1 + 36, local_Cg[local_10g].f01, 3, 7, 0x3ecd4fdf);
    }
    func_006EF8F4(arg0 + 50, arg1 + 36, D_00DABA81[D_00DB5264].f13, 3, 7, 0x3ecd4fdf);
    func_006EDDBB(arg0 + 42, arg1 + 36, 216, 0, 4, 8, 1, 0, 0, 0x3ecd4fdf);
}

/* @draft 0x006D6206 ff7 func_006D6206 */
void func_006D6206(void)
{
    s16 local_38j;
    s16 local_34h;
    int local_30i;
    S_006D6206_m2C *local_2Ci;
    s16 local_28g[2];
    s16 local_24d[2];
    s16 local_20e[2];
    s16 local_1Cf;
    int local_18p;
    s16 local_14a;
    int unused_10j;
    S_006D6206_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_4i = (int)D_00DABA80;
    local_2Ci = (S_006D6206_m2C *)(D_00DB5264 * 0x440 + (int)D_00DABB88);
    local_Cj = (S_006D6206_mC *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].f70);
    local_28g[0] = 3;
    local_28g[1] = 18;
    local_24d[0] = local_Cj->f14;
    local_24d[1] = 238;
    local_20e[0] = 177;
    local_20e[1] = 10;
    local_1Cf = 50;
    func_006F2547((S_006F2547_8 *)(int)local_28g, 0x3ecd4fdf);
    local_8h = local_Cj->f24 * 4;
    local_38j = local_Cj->f14 * 3;
    local_30i = local_Cj->f00 + local_Cj->f04 * 3 + local_Cj->f14 * 3;
    if (local_8h) {
        local_34h = 4;
    } else {
        local_34h = 3;
    }
    func_006C6C9E(6);
    for (local_14a = 0; local_14a < local_34h; local_14a++) {
        for (local_18p = 0; local_18p < 3; local_18p++) {
            if (local_2Ci[local_18p + local_38j + local_14a * 3].f00 != 255) {
                func_006F0CEA(local_18p * 78 + 21, local_8h + local_14a * 16 + 180, (char *)func_004195AC(0, local_2Ci[local_18p + local_38j + local_14a * 3].f00, 8), local_2Ci[local_18p + local_38j + local_14a * 3].f06 & 2 ? 0 : 7, 0x3ecd4fdf);
            }
        }
    }
    for (local_14a = 0; local_14a < local_34h; local_14a++) {
        for (local_18p = 0; local_18p < 3; local_18p++) {
            if (local_2Ci[local_18p + local_38j + local_14a * 3].f00 != 255 && local_2Ci[local_18p + local_38j + local_14a * 3].f06 & 0x10) {
                func_006F2F00(local_18p * 78 + 73, local_8h + local_14a * 16 + 182, 128, 8, 8, 8, 2, 0, 0, 0x3ecd4fdf);
            }
        }
    }
    func_006D64A8(264, 174, 0);
    func_006C6CA3(6);
}

/* @draft 0x006D64A8 ff7 func_006D64A8 */
void func_006D64A8(int arg0, int arg1, int arg2)
{
    int local_10g;
    S_006D64A8_mC *local_Cg;
    int unused_8l[2];

    func_006F2F00(arg0 + 3, arg1, 0, 16, 40, 16, 1, 0, 0, 0x3ecd4fdf);
    switch (arg2) {
    case 0:
        local_Cg = (S_006D64A8_mC *)(D_00DB5264 * 0x440 + (int)D_00DABB88);
        local_10g = D_00DB3688[D_00DB5264].f70 + D_00DB3688[D_00DB5264].f74 * 3 + D_00DB3688[D_00DB5264].f84 * 3;
        if (local_Cg[local_10g].f00 != 255 && local_Cg[local_10g].f02) {
            func_006F0CEA(arg0 - 5, arg1 + 39, (char *)func_004195AC(5, 14, 8), 7, 0x3ecd4fdf);
        }
        break;
    case 1:
        local_Cg = (S_006D64A8_mC *)(D_00DB5264 * 0x440 + (int)D_00DABD48);
        local_10g = D_00DB3688[D_00DB5264].fA8 + D_00DB3688[D_00DB5264].fAC + D_00DB3688[D_00DB5264].fBC;
        break;
    case 2:
        local_Cg = (S_006D64A8_mC *)(D_00DB5264 * 0x440 + (int)D_00DABDC8);
        local_10g = D_00DB3688[D_00DB5264].fE0 + D_00DB3688[D_00DB5264].fE4 * 2 + D_00DB3688[D_00DB5264].fF4 * 2;
    }
    if (local_Cg[local_10g].f00 != 255) {
        if (arg2 != 2) {
            if (local_Cg[local_10g].f04) {
                func_006F0CEA(arg0 - 5, arg1 + 28, (char *)func_004195AC(5, 15, 8), 7, 0x3ecd4fdf);
                if (local_Cg[local_10g].f04 != 255) {
                    func_006EF8F4(arg0 + 19, arg1 + 30, local_Cg[local_10g].f04, 2, 7, 0x3ecd4fdf);
                } else {
                    func_006F2F00(arg0 + 19, arg1 + 30, 144, 96, 16, 8, 6, 0, 0, 0x3ecd4fdf);
                }
                func_006F2F00(arg0 + 35, arg1 + 30, 120, 8, 8, 8, 7, 0, 0, 0x3ecd4fdf);
            }
            if (local_Cg[local_10g].f02) {
                if (local_Cg[local_10g].f02 != 255) {
                    func_006F3116(arg0 + 19, arg1 + 42, local_Cg[local_10g].f02, 2, 7, 0x3ecd4fdf);
                } else {
                    func_006F2F00(arg0 + 19, arg1 + 42, 144, 96, 16, 8, 6, 0, 0, 0x3ecd4fdf);
                }
                func_006F2F00(arg0 + 35, arg1 + 42, 120, 8, 8, 8, 7, 0, 0, 0x3ecd4fdf);
            }
        }
        func_006F3116(arg0, arg1 + 18, local_Cg[local_10g].f01, 3, 7, 0x3ecd4fdf);
    }
    func_006F3116(arg0 + 25, arg1 + 18, D_00DABA81[D_00DB5264].f13, 3, 7, 0x3ecd4fdf);
    func_006F2F00(arg0 + 21, arg1 + 18, 216, 0, 4, 8, 1, 0, 0, 0x3ecd4fdf);
}

/* @draft 0x006D6889 ff7 func_006D6889 */
void func_006D6889(void)
{
    s16 local_34k;
    s16 local_30;
    S_006D6889_m2C *local_2Cl;
    s16 local_28f[2];
    s16 local_24d[2];
    s16 local_20e[2];
    s16 local_1Ce;
    int unused_18m;
    s16 local_14a;
    int unused_10j;
    S_006D6889_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_4i = (int)D_00DABA80;
    local_2Cl = (S_006D6889_m2C *)(D_00DB5264 * 0x440 + (int)D_00DABD48);
    local_Cj = (S_006D6889_mC *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].fA8);
    local_28f[0] = 3;
    local_28f[1] = 16;
    local_24d[0] = local_Cj->f14;
    local_24d[1] = 476;
    local_20e[0] = 354;
    local_20e[1] = 20;
    local_1Ce = 100;
    func_006ED430((S_006ED430_8 *)(int)local_28f, 0x3ecd4fdf);
    local_8h = local_Cj->f24 * 8;
    local_34k = local_Cj->f14;
    if (local_8h) {
        local_30 = 4;
    } else {
        local_30 = 3;
    }
    func_006C6C9E(7);
    for (local_14a = 0; local_14a < local_30; local_14a++) {
        if (local_2Cl[local_34k + local_14a].f00 != 255) {
            func_006EBCC3(112, local_8h + local_14a * 32 + 360, (char *)func_004195AC(1, local_2Cl[local_34k + local_14a].f00, 8), local_2Cl[local_34k + local_14a].f06 & 2 ? 0 : 7, 0x3ecd4fdf);
        }
    }
    func_006D5E25(528, 348, 1);
    func_006C6CA3(7);
}

/* @draft 0x006D6A02 ff7 func_006D6A02 */
void func_006D6A02(void)
{
    s16 local_34k;
    s16 local_30;
    S_006D6A02_m2C *local_2Cl;
    s16 local_28f[2];
    s16 local_24d[2];
    s16 local_20e[2];
    s16 local_1Ce;
    int unused_18m;
    s16 local_14a;
    int unused_10j;
    S_006D6A02_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_4i = (int)D_00DABA80;
    local_2Cl = (S_006D6A02_m2C *)(D_00DB5264 * 0x440 + (int)D_00DABD48);
    local_Cj = (S_006D6A02_mC *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].fA8);
    local_28f[0] = 3;
    local_28f[1] = 16;
    local_24d[0] = local_Cj->f14;
    local_24d[1] = 238;
    local_20e[0] = 177;
    local_20e[1] = 10;
    local_1Ce = 50;
    func_006F2547((S_006F2547_8 *)(int)local_28f, 0x3ecd4fdf);
    local_8h = local_Cj->f24 * 4;
    local_34k = local_Cj->f14;
    if (local_8h) {
        local_30 = 4;
    } else {
        local_30 = 3;
    }
    func_006C6C9E(7);
    for (local_14a = 0; local_14a < local_30; local_14a++) {
        if (local_2Cl[local_34k + local_14a].f00 != 255) {
            func_006F0CEA(56, local_8h + local_14a * 16 + 180, (char *)func_004195AC(1, local_2Cl[local_34k + local_14a].f00, 8), local_2Cl[local_34k + local_14a].f06 & 2 ? 0 : 7, 0x3ecd4fdf);
        }
    }
    func_006D64A8(264, 174, 1);
    func_006C6CA3(7);
}

/* @draft 0x006D6B7B ff7 func_006D6B7B */
void func_006D6B7B(void)
{
    s16 local_34k;
    s16 local_30;
    S_006D6B7B_m2C *local_2Cl;
    s16 local_28f[2];
    s16 local_24d[2];
    s16 local_20e[2];
    s16 local_1Ce;
    int local_18c;
    s16 local_14a;
    int unused_10j;
    S_006D6B7B_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_4i = (int)D_00DABA80;
    local_2Cl = (S_006D6B7B_m2C *)(D_00DB5264 * 0x440 + (int)D_00DABDC8);
    local_Cj = (S_006D6B7B_mC *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].fE0);
    local_28f[0] = 3;
    local_28f[1] = 12;
    local_24d[0] = local_Cj->f14;
    local_24d[1] = 476;
    local_20e[0] = 354;
    local_20e[1] = 20;
    local_1Ce = 100;
    func_006ED430((S_006ED430_8 *)(int)local_28f, 0x3ecd4fdf);
    local_8h = local_Cj->f24 * 8;
    local_34k = local_Cj->f14 * 2;
    if (local_8h) {
        local_30 = 4;
    } else {
        local_30 = 3;
    }
    func_006C6C9E(4);
    for (local_14a = 0; local_14a < local_30; local_14a++) {
        for (local_18c = 0; local_18c < 2; local_18c++) {
            if (local_2Cl[local_18c + local_34k + local_14a * 2].f00 != 255) {
                func_006EBCC3(local_18c * 240 + 48, local_8h + local_14a * 32 + 360, (char *)func_004195AC(2, local_2Cl[local_18c + local_34k + local_14a * 2].f00, 8), local_2Cl[local_18c + local_34k + local_14a * 2].f06 & 2 ? 0 : 7, 0x3ecd4fdf);
            }
        }
    }
    func_006D5E25(528, 348, 2);
    func_006C6CA3(4);
}

/* @draft 0x006D6D33 ff7 func_006D6D33 */
void func_006D6D33(void)
{
    s16 local_34k;
    s16 local_30;
    S_006D6D33_m2C *local_2Cl;
    s16 local_28f[2];
    s16 local_24d[2];
    s16 local_20e[2];
    s16 local_1Ce;
    int local_18c;
    s16 local_14a;
    int unused_10j;
    S_006D6D33_mC *local_Cj;
    s16 local_8h;
    int local_4i;

    local_4i = (int)D_00DABA80;
    local_2Cl = (S_006D6D33_m2C *)(D_00DB5264 * 0x440 + (int)D_00DABDC8);
    local_Cj = (S_006D6D33_mC *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].fE0);
    local_28f[0] = 3;
    local_28f[1] = 12;
    local_24d[0] = local_Cj->f14;
    local_24d[1] = 238;
    local_20e[0] = 177;
    local_20e[1] = 10;
    local_1Ce = 50;
    func_006F2547((S_006F2547_8 *)(int)local_28f, 0x3ecd4fdf);
    local_8h = local_Cj->f24 * 4;
    local_34k = local_Cj->f14 * 2;
    if (local_8h) {
        local_30 = 4;
    } else {
        local_30 = 3;
    }
    func_006C6C9E(4);
    for (local_14a = 0; local_14a < local_30; local_14a++) {
        for (local_18c = 0; local_18c < 2; local_18c++) {
            if (local_2Cl[local_18c + local_34k + local_14a * 2].f00 != 255) {
                func_006F0CEA(local_18c * 120 + 24, local_8h + local_14a * 16 + 180, (char *)func_004195AC(2, local_2Cl[local_18c + local_34k + local_14a * 2].f00, 8), local_2Cl[local_18c + local_34k + local_14a * 2].f06 & 2 ? 0 : 7, 0x3ecd4fdf);
            }
        }
    }
    func_006D64A8(264, 174, 2);
    func_006C6CA3(4);
}

/* @draft 0x006D6EE8 ff7 func_006D6EE8 */
void func_006D6EE8(void)
{
    S_006D6EE8_m38 *local_38j;
    S_006D6EE8_m34 *local_34h;
    S_006D6EE8_m30 *local_30f;
    S_006D6EE8_m2C *local_2Cj;
    float local_28e;
    float local_24b;
    float local_20p;
    float local_1Cd;
    int local_18o;
    int local_14;
    int unused_10g[4];

    func_006EBCC3(120, 360, "(OW", 7, 0x3ecd4fdf);
    func_006EBCC3(144, 386, D_0091007C, 5, 0x3ecd4fdf);
    func_006EBCC3(144, 404, D_00910080, 5, 0x3ecd4fdf);
    func_006EBCC3(144, 434, "'IL", 5, 0x3ecd4fdf);
    func_006EF8F4(264, 390, D_00DB4C24, 10, 7, 0x3ecd4fdf);
    func_006EF8F4(264, 414, D_00DB1E9C - D_00DB4C24, 10, 7, 0x3ecd4fdf);
    func_006EF8F4(264, 438, D_00DB1E9C, 10, 7, 0x3ecd4fdf);
    local_14 = 106;
    local_18o = 354;
    if (func_006C3DB2() && func_0066DC3B(1, D_00DB2F78)) {
        local_1Cd = (float)((D_00DB352C * 2 & 0x3f) + 3) * 0.015625f;
        local_20p = (float)(3 - (D_00DB352C & 0x1f)) * 0.03125f;
        local_24b = 2.46875f;
        local_28e = 1.625f;
        local_2Cj = (S_006D6EE8_m2C *)D_00DB2F78->f70;
        local_2Cj->f00 = (float)local_14;
        local_2Cj->f04 = (float)local_18o;
        local_2Cj->f08 = 0x3ecdd2f2;
        local_2Cj->f0C = 0x3f800000;
        local_2Cj->f10 = -0x7f000001;
        local_2Cj->f14 = -0x1000000;
        local_2Cj->f18 = *(int *)&local_1Cd;
        local_2Cj->f1C = *(int *)&local_20p;
        local_30f = (S_006D6EE8_m30 *)((int)D_00DB2F78->f70 + 32);
        local_30f->f00 = (float)local_14;
        local_30f->f04 = (float)local_18o + 104.0f;
        local_30f->f08 = 0x3ecdd2f2;
        local_30f->f0C = 0x3f800000;
        local_30f->f10 = -0x7f000001;
        local_30f->f14 = -0x1000000;
        local_30f->f18 = *(int *)&local_1Cd;
        local_30f->f1C = local_20p + local_28e;
        local_34h = (S_006D6EE8_m34 *)((int)D_00DB2F78->f70 + 64);
        local_34h->f00 = (float)local_14 + 316.0f;
        local_34h->f04 = (float)local_18o;
        local_34h->f08 = 0x3ecdd2f2;
        local_34h->f0C = 0x3f800000;
        local_34h->f10 = -0x7f000001;
        local_34h->f14 = -0x1000000;
        local_34h->f18 = local_1Cd + local_24b;
        local_34h->f1C = *(int *)&local_20p;
        local_38j = (S_006D6EE8_m38 *)((int)D_00DB2F78->f70 + 96);
        local_38j->f00 = (float)local_14 + 316.0f;
        local_38j->f04 = (float)local_18o + 104.0f;
        local_38j->f08 = 0x3ecdd2f2;
        local_38j->f0C = 0x3f800000;
        local_38j->f10 = -0x7f000001;
        local_38j->f14 = -0x1000000;
        local_38j->f18 = local_1Cd + local_24b;
        local_38j->f1C = local_20p + local_28e;
    }
}

/* @draft 0x006D71D7 ff7 func_006D71D7 */
void func_006D71D7(void)
{
    S_006D71D7_m38 *local_38j;
    S_006D71D7_m34 *local_34h;
    S_006D71D7_m30 *local_30f;
    S_006D71D7_m2C *local_2Cj;
    float local_28e;
    float local_24b;
    float local_20p;
    float local_1Cd;
    int local_18o;
    int local_14;
    int unused_10g[4];

    func_006F0CEA(60, 180, "(OW", 7, 0x3ecd4fdf);
    func_006F0CEA(72, 193, D_0091007C, 5, 0x3ecd4fdf);
    func_006F0CEA(72, 202, D_00910080, 5, 0x3ecd4fdf);
    func_006F0CEA(72, 217, "'IL", 5, 0x3ecd4fdf);
    func_006F3116(132, 195, D_00DB4C24, 10, 7, 0x3ecd4fdf);
    func_006F3116(132, 207, D_00DB1E9C - D_00DB4C24, 10, 7, 0x3ecd4fdf);
    func_006F3116(132, 219, D_00DB1E9C, 10, 7, 0x3ecd4fdf);
    local_14 = D_00DB2644 + 53;
    local_18o = D_00DB2648 + 177;
    if (func_006C3DB2() && func_0066DC3B(1, D_00DB2F78)) {
        local_1Cd = (float)((D_00DB352C * 2 & 0x3f) + 3) * 0.015625f;
        local_20p = (float)(3 - (D_00DB352C & 0x1f)) * 0.03125;
        local_24b = 2.46875f;
        local_28e = 1.625f;
        local_2Cj = (S_006D71D7_m2C *)D_00DB2F78->f70;
        local_2Cj->f00 = (float)local_14;
        local_2Cj->f04 = (float)local_18o;
        local_2Cj->f08 = 0x3ecdd2f2;
        local_2Cj->f0C = 0x3f800000;
        local_2Cj->f10 = -0x7f000001;
        local_2Cj->f14 = -0x1000000;
        local_2Cj->f18 = *(int *)&local_1Cd;
        local_2Cj->f1C = *(int *)&local_20p;
        local_30f = (S_006D71D7_m30 *)((int)D_00DB2F78->f70 + 32);
        local_30f->f00 = (float)local_14;
        local_30f->f04 = (float)local_18o + 52.0f;
        local_30f->f08 = 0x3ecdd2f2;
        local_30f->f0C = 0x3f800000;
        local_30f->f10 = -0x7f000001;
        local_30f->f14 = -0x1000000;
        local_30f->f18 = *(int *)&local_1Cd;
        local_30f->f1C = local_20p + local_28e;
        local_34h = (S_006D71D7_m34 *)((int)D_00DB2F78->f70 + 64);
        local_34h->f00 = (float)local_14 + 158.0f;
        local_34h->f04 = (float)local_18o;
        local_34h->f08 = 0x3ecdd2f2;
        local_34h->f0C = 0x3f800000;
        local_34h->f10 = -0x7f000001;
        local_34h->f14 = -0x1000000;
        local_34h->f18 = local_1Cd + local_24b;
        local_34h->f1C = *(int *)&local_20p;
        local_38j = (S_006D71D7_m38 *)((int)D_00DB2F78->f70 + 96);
        local_38j->f00 = (float)local_14 + 158.0f;
        local_38j->f04 = (float)local_18o + 52.0f;
        local_38j->f08 = 0x3ecdd2f2;
        local_38j->f0C = 0x3f800000;
        local_38j->f10 = -0x7f000001;
        local_38j->f14 = -0x1000000;
        local_38j->f18 = local_1Cd + local_24b;
        local_38j->f1C = local_20p + local_28e;
    }
}

/* @draft 0x006D74C8 ff7 func_006D74C8 */
void func_006D74C8(void)
{
    s16 local_20k;
    s16 local_1Cl[2];
    s16 local_18g[2];
    s16 local_14e[2];
    s16 local_10c[2];
    int local_Ch;
    s16 local_8g;
    S_006D74C8_m4 *local_4i;

    local_4i = (S_006D74C8_m4 *)D_00DABA80;
    for (local_8g = 0; local_8g < 3; local_8g++) {
        if (D_00DB1818[local_8g] == 255) {
            continue;
        }
        local_20k = !(D_00999EA4[local_8g].f0C & 1);
        func_006EBCC3(176, local_8g * 32 + 372, (char *)(D_0090AFE8[D_00DB1818[local_8g]] * 132 + (int)&D_00DB1374[0].f10), local_20k ? 7 : 2, 0x3e9a1cac);
    }
    for (local_8g = 0; local_8g < 3; local_8g++) {
        if (D_00DB1818[local_8g] == 255) {
            continue;
        }
        local_20k = D_00999F46 & 1 << local_8g;
        switch (D_00DB3670) {
        case 0:
            if (local_20k) {
                func_006EF8F4(406, local_8g * 32 + 376, D_00DB5088[local_8g] >> 8, 4, (D_00DB5088[local_8g] >> 8 > local_4i[local_8g].f12 / 4) + 6, 0x3e9a1cac);
            } else {
                func_006EF8F4(406, local_8g * 32 + 376, D_00DB5088[local_8g] >> 8, 4, 2, 0x3e9a1cac);
            }
            func_006EDDBB(462, local_8g * 32 + 376, 216, 0, 4, 8, 1, 0, 0, 0x3e9a1cac);
            func_006EF8F4(470, local_8g * 32 + 376, local_4i[local_8g].f12, 4, local_20k ? 7 : 2, 0x3e9a1cac);
            local_1Cl[0] = 406;
            local_1Cl[1] = local_8g * 32 + 392;
            local_18g[0] = 120;
            local_18g[1] = 2;
            local_14e[0] = D_00DB5198[local_8g] >> 8;
            local_10c[1] = D_00DB4EF0[local_8g] >> 8;
            local_14e[1] = local_4i[local_8g].f12;
            local_10c[0] = D_00DB4F18[local_8g];
            local_Ch = -0x7fff7f01;
            func_006EC54C((S_006EC54C_8 *)(int)local_1Cl, 0x3e9a1cac);
            break;
        case 1:
            if (local_20k) {
                func_006EF8F4(406, local_8g * 32 + 376, D_00DB50B8[local_8g] >> 8, 4, (D_00DB50B8[local_8g] >> 8 > local_4i[local_8g].f16 / 4) + 6, 0x3e9a1cac);
            } else {
                func_006EF8F4(406, local_8g * 32 + 376, D_00DB50B8[local_8g] >> 8, 4, 2, 0x3e9a1cac);
            }
            func_006EDDBB(462, local_8g * 32 + 376, 216, 0, 4, 8, 1, 0, 0, 0x3e9a1cac);
            func_006EF8F4(470, local_8g * 32 + 376, local_4i[local_8g].f16, 4, local_20k ? 7 : 2, 0x3e9a1cac);
            local_1Cl[0] = 406;
            local_1Cl[1] = local_8g * 32 + 392;
            local_18g[0] = 120;
            local_18g[1] = 2;
            local_14e[0] = D_00DB5050[local_8g] >> 8;
            local_10c[1] = D_00DB5160[local_8g] >> 8;
            local_14e[1] = local_4i[local_8g].f16;
            local_10c[0] = D_00DB5078[local_8g];
            local_Ch = -0x7fff0080;
            func_006EC54C((S_006EC54C_8 *)(int)local_1Cl, 0x3e9a1cac);
            break;
        case 2:
            D_00BEC958[local_8g] &= ~0x633803;
            if ((!(D_00DB352C & 0xf) && D_00BEC958[local_8g]) || (!(D_00BEC958[local_8g] & 1 << D_00DB51D8[local_8g]) && D_00BEC958[local_8g])) {
                do {
                    D_00DB51D8[local_8g]++;
                    D_00DB51D8[local_8g] %= 27;
                } while (!(D_00BEC958[local_8g] & 1 << D_00DB51D8[local_8g]));
            }
            if (D_00BEC958[local_8g]) {
                func_006EBCC3(364, local_8g * 32 + 372, (char *)(D_00DB51D8[local_8g] * 10 + (int)D_0090FEE8), 3, 0x3e9a1cac);
            }
        }
    }
    func_006EDDBB(172, 362, 128, 16, 26, 5, 1, 0, 0, 0x3e9a1cac);
    switch (D_00DB3670) {
    case 0:
        func_006EDDBB(414, 362, 80, 0, 16, 5, 1, 0, 0, 0x3e9a1cac);
        break;
    case 1:
        func_006EDDBB(414, 362, 96, 0, 16, 5, 1, 0, 0, 0x3e9a1cac);
        break;
    case 2:
        func_006EDDBB(356, 362, 128, 24, 32, 5, 1, 0, 0, 0x3e9a1cac);
    }
}

/* @draft 0x006D7AFB ff7 func_006D7AFB */
void func_006D7AFB(void)
{
    s16 local_20k;
    s16 local_1Cl[2];
    s16 local_18g[2];
    s16 local_14e[2];
    s16 local_10c[2];
    int local_Ch;
    s16 local_8g;
    S_006D7AFB_m4 *local_4i;

    local_4i = (S_006D7AFB_m4 *)D_00DABA80;
    for (local_8g = 0; local_8g < 3; local_8g++) {
        if (D_00DB1818[local_8g] == 255) {
            continue;
        }
        local_20k = !(D_00999EA4[local_8g].f0C & 1);
        func_006F0CEA(88, local_8g * 16 + 186, (char *)(D_0090AFE8[D_00DB1818[local_8g]] * 132 + (int)&D_00DB1374[0].f10), local_20k ? 7 : 2, 0x3e9a1cac);
    }
    for (local_8g = 0; local_8g < 3; local_8g++) {
        if (D_00DB1818[local_8g] == 255) {
            continue;
        }
        local_20k = D_00999F46 & 1 << local_8g;
        switch (D_00DB3670) {
        case 0:
            if (local_20k) {
                func_006F3116(203, local_8g * 16 + 188, D_00DB5088[local_8g] >> 8, 4, (D_00DB5088[local_8g] >> 8 > local_4i[local_8g].f12 / 4) + 6, 0x3e9a1cac);
            } else {
                func_006F3116(203, local_8g * 16 + 188, D_00DB5088[local_8g] >> 8, 4, 2, 0x3e9a1cac);
            }
            func_006F2F00(231, local_8g * 16 + 188, 216, 0, 4, 8, 1, 0, 0, 0x3e9a1cac);
            func_006F3116(235, local_8g * 16 + 188, local_4i[local_8g].f12, 4, local_20k ? 7 : 2, 0x3e9a1cac);
            local_1Cl[0] = 203;
            local_1Cl[1] = local_8g * 16 + 196;
            local_18g[0] = 60;
            local_18g[1] = 1;
            local_14e[0] = D_00DB5198[local_8g] >> 8;
            local_10c[1] = D_00DB4EF0[local_8g] >> 8;
            local_14e[1] = local_4i[local_8g].f12;
            local_10c[0] = D_00DB4F18[local_8g];
            local_Ch = -0x7fff7f01;
            func_006F15BA((S_006F15BA_8 *)(int)local_1Cl, 0x3e9a1cac);
            break;
        case 1:
            if (local_20k) {
                func_006F3116(203, local_8g * 16 + 188, D_00DB50B8[local_8g] >> 8, 4, (D_00DB50B8[local_8g] >> 8 > local_4i[local_8g].f16 / 4) + 6, 0x3e9a1cac);
            } else {
                func_006F3116(203, local_8g * 16 + 188, D_00DB50B8[local_8g] >> 8, 4, 2, 0x3e9a1cac);
            }
            func_006F2F00(231, local_8g * 16 + 188, 216, 0, 4, 8, 1, 0, 0, 0x3e9a1cac);
            func_006F3116(235, local_8g * 16 + 188, local_4i[local_8g].f16, 4, local_20k ? 7 : 2, 0x3e9a1cac);
            local_1Cl[0] = 203;
            local_1Cl[1] = local_8g * 16 + 196;
            local_18g[0] = 60;
            local_18g[1] = 1;
            local_14e[0] = D_00DB5050[local_8g] >> 8;
            local_10c[1] = D_00DB5160[local_8g] >> 8;
            local_14e[1] = local_4i[local_8g].f16;
            local_10c[0] = D_00DB5078[local_8g];
            local_Ch = -0x7fff0080;
            func_006F15BA((S_006F15BA_8 *)(int)local_1Cl, 0x3e9a1cac);
            break;
        case 2:
            D_00BEC958[local_8g] &= ~0x633803;
            if ((!(D_00DB352C & 0xf) && D_00BEC958[local_8g]) || (!(D_00BEC958[local_8g] & 1 << D_00DB51D8[local_8g]) && D_00BEC958[local_8g])) {
                do {
                    D_00DB51D8[local_8g]++;
                    D_00DB51D8[local_8g] %= 27;
                } while (!(D_00BEC958[local_8g] & 1 << D_00DB51D8[local_8g]));
            }
            if (D_00BEC958[local_8g]) {
                func_006F0CEA(182, local_8g * 16 + 186, (char *)(D_00DB51D8[local_8g] * 10 + (int)D_0090FEE8), 3, 0x3e9a1cac);
            }
        }
    }
    func_006F2F00(86, 181, 128, 16, 26, 5, 1, 0, 0, 0x3e9a1cac);
    switch (D_00DB3670) {
    case 0:
        func_006F2F00(207, 181, 80, 0, 16, 5, 1, 0, 0, 0x3e9a1cac);
        break;
    case 1:
        func_006F2F00(207, 181, 96, 0, 16, 5, 1, 0, 0, 0x3e9a1cac);
        break;
    case 2:
        func_006F2F00(178, 181, 128, 24, 32, 5, 1, 0, 0, 0x3e9a1cac);
    }
}

/* @draft 0x006D8124 ff7 func_006D8124 */
void func_006D8124(void)
{
    int unused_30e;
    s16 local_2Cl;
    int unused_28p[4];
    s16 local_18e;
    int unused_14n;
    u8 *local_10;
    S_006D8124_mC *local_Ci;
    s16 local_8h;
    int unused_4m;

    local_10 = (u8 *)(D_00DB524C * 96 + (int)D_0099D7C4);
    local_Ci = (S_006D8124_mC *)&D_00DB3688[0].f6C8;
    local_8h = local_Ci->f24 * 8;
    func_006EB650(9);
    if (local_8h) {
        local_2Cl = 4;
    } else {
        local_2Cl = 3;
    }
    func_006C6C9E(19);
    for (local_18e = 0; local_18e < local_2Cl; local_18e++) {
        func_006EBCC3(116, local_8h + local_18e * 32 + 352, (char *)func_004195AC(9, *(u8 *)((char *)local_10 + (local_Ci->f14 + local_18e) * 6), 8), 7, 0x3f004189);
    }
    func_006C6CA3(19);
}

/* @draft 0x006D81F3 ff7 func_006D81F3 */
void func_006D81F3(void)
{
    int unused_30e;
    s16 local_2Cl;
    int unused_28p[4];
    s16 local_18e;
    int unused_14n;
    u8 *local_10;
    S_006D81F3_mC *local_Ci;
    s16 local_8h;
    int unused_4m;

    local_10 = (u8 *)(D_00DB524C * 96 + (int)D_0099D7C4);
    local_Ci = (S_006D81F3_mC *)&D_00DB3688[0].f6C8;
    local_8h = local_Ci->f24 * 4;
    func_006EB650(9);
    if (local_8h) {
        local_2Cl = 4;
    } else {
        local_2Cl = 3;
    }
    func_006C6C9E(19);
    for (local_18e = 0; local_18e < local_2Cl; local_18e++) {
        func_006F0CEA(58, local_8h + local_18e * 16 + 176, (char *)func_004195AC(9, *(u8 *)((char *)local_10 + (local_Ci->f14 + local_18e) * 6), 8), 7, 0x3f004189);
    }
    func_006C6CA3(19);
}

/* @draft 0x006D82C2 ff7 func_006D82C2 */
void func_006D82C2(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00DB5200[local_4i] = 0;
    }
    D_00DB520C = 0;
    D_00DB5158 = 10;
    D_00DB5154 = 2;
}

/* @draft 0x006D8303 ff7 func_006D8303 */
int func_006D8303(void)
{
    if (!D_00DB5200[0]) {
        return 0;
    }
    if (D_00DB520C == 3) {
        return 2;
    }
    return 1;
}

/* @draft 0x006D8330 ff7 func_006D8330 */
void func_006D8330(void)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    func_006C6C9E(26);
    func_006ED7C7(216, 354, 192, 100);
    for (local_14c = 0; local_14c < 3; local_14c++) {
        if (!D_00DB5200[local_14c]) {
            D_00DB51E8[local_14c]++;
        } else if (D_00DB51E8[local_14c] & D_00910188[D_00DB5154] - 1) {
            D_00DB51E8[local_14c]++;
        } else {
            switch (local_14c) {
            case 1:
                if (D_00DB51C0 && (D_00DB4EE8[0] != D_00DB4EE9 && D_00DB50E0)) {
                    D_00DB51E8[local_14c]++;
                    D_00DB50E0--;
                }
                break;
            case 2:
                if (D_00DB51C0) {
                    if (D_00DB4EE9 != D_00DB4EEA && D_00DB50E1) {
                        D_00DB51E8[local_14c]++;
                        D_00DB50E1--;
                    }
                } else if (D_00DB4EE8[0] == D_00DB4EE9 && D_00DB4EE9 == D_00DB4EEA) {
                    D_00DB51E8[local_14c]++;
                }
            }
        }
    }
    switch (D_00DB5268) {
    case 0:
        local_1Cg = 320;
        local_20f = 0;
        break;
    case 1:
        local_1Cg = 320;
        local_20f = 256;
        break;
    case 2:
        local_1Cg = 384;
        local_20f = 256;
    }
    for (local_14c = 0; local_14c < 3; local_14c++) {
        local_Ci = 96 / D_00910188[D_00DB5154] * (D_00DB51E8[local_14c] & D_00910188[D_00DB5154] - 1);
        local_24i = D_00DB51E8[local_14c] >> D_00DB5154 + 1 & 0xf;
        for (local_18e = 0; local_18e < 3; local_18e++) {
            local_28k = local_14c * 64 + 216;
            local_4i = local_Ci + local_18e * 96 + 260;
            local_8h = *(u16 *)((char *)D_00910128 + local_14c * 32 + *(u8 *)((char *)D_00910098 + local_14c * 16 + (local_18e - local_24i & 0xf)) * 4);
            local_10a = *(u16 *)((char *)D_00910128 + local_14c * 32 + *(u8 *)((char *)D_00910098 + local_14c * 16 + (local_18e - local_24i & 0xf)) * 4 + 2);
            func_006DADB8(local_28k, local_4i, local_8h, local_10a, *(u8 *)((char *)D_00910098 + local_14c * 16 + (local_18e - local_24i & 0xf)) ? 2 : 1);
        }
    }
    if (D_00DB5158) {
        D_00DB5158--;
    }
    if (func_0041AAE4(32) && (!D_00DB5158 && !D_00DB2458)) {
        switch (D_00DB520C) {
        case 1:
            if (D_00DB51C0) {
                D_00DB50E0 = 4;
            }
            break;
        case 2:
            if (D_00DB51C0) {
                D_00DB50E1 = 4;
            }
        }
        if (!D_00DB520C) {
            D_00DB51C0 = 0;
            switch (D_00DB4EE8[0]) {
            case 0:
                if (!(D_00DB1EA0 & 0x3f)) {
                    D_00DB51C0 = 1;
                }
                break;
            case 1:
            case 5:
                if (!(D_00DB1EA0 & 1)) {
                    D_00DB51C0 = 1;
                }
                break;
            case 3:
                if (!(D_00DB1EA0 & 3)) {
                    D_00DB51C0 = 1;
                }
                break;
            case 2:
            case 4:
                D_00DB51C0 = 1;
            }
        }
        D_00DB5200[D_00DB520C] = 1;
        if (D_00DB520C < 4) {
            if (D_00DB520C == 2) {
                func_0073B320(64, 483, 4);
            }
            D_00DB520C++;
        }
    }
    for (local_14c = 0; local_14c < 3; local_14c++) {
        local_24i = (D_00DB51E8[local_14c] >> D_00DB5154 + 1 & 0xf) + (D_00DB51E8[local_14c] & D_00910188[D_00DB5154] - 1 ? 1 : 0);
        D_00DB4EE8[local_14c] = *(u8 *)((char *)D_00910098 + local_14c * 16 + (1 - local_24i & 0xf));
    }
    func_006C6CA3(26);
}

/* @draft 0x006D8874 ff7 func_006D8874 */
void func_006D8874(void)
{
    S_006D8874_m38 *local_38j;
    S_006D8874_m34 *local_34h;
    S_006D8874_m30 *local_30i;
    S_006D8874_m2C *local_2Ci;
    int local_28g;
    int local_24d;
    int local_20e;
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    func_006C6C9E(26);
    func_006F28F5(108, 177, 96, 50);
    for (local_14a = 0; local_14a < 3; local_14a++) {
        if (!D_00DB5200[local_14a]) {
            D_00DB51E8[local_14a]++;
        } else if (D_00DB51E8[local_14a] & D_00910188[D_00DB5154] - 1) {
            D_00DB51E8[local_14a]++;
        } else {
            switch (local_14a) {
            case 1:
                if (D_00DB51C0 && (D_00DB4EE8[0] != D_00DB4EE9 && D_00DB50E0)) {
                    D_00DB51E8[local_14a]++;
                    D_00DB50E0--;
                }
                break;
            case 2:
                if (D_00DB51C0) {
                    if (D_00DB4EE9 != D_00DB4EEA && D_00DB50E1) {
                        D_00DB51E8[local_14a]++;
                        D_00DB50E1--;
                    }
                } else if (D_00DB4EE8[0] == D_00DB4EE9 && D_00DB4EE9 == D_00DB4EEA) {
                    D_00DB51E8[local_14a]++;
                }
            }
        }
    }
    switch (D_00DB5268) {
    case 0:
        local_1Cf = 320;
        local_20e = 0;
        break;
    case 1:
        local_1Cf = 320;
        local_20e = 256;
        break;
    case 2:
        local_1Cf = 384;
        local_20e = 256;
    }
    if (func_006C3DB2() && func_0066DC3B(9, D_00DB2CC8)) {
        for (local_14a = 0; local_14a < 3; local_14a++) {
            local_Cj = 48 / D_00910188[D_00DB5154] * (D_00DB51E8[local_14a] & D_00910188[D_00DB5154] - 1);
            local_24d = D_00DB51E8[local_14a] >> D_00DB5154 + 1 & 0xf;
            for (local_18p = 0; local_18p < 3; local_18p++) {
                local_28g = local_14a * 32 + 108;
                local_4i = local_Cj + local_18p * 48 + 130;
                local_8h = *(u16 *)((char *)D_009100C8 + local_14a * 32 + *(u8 *)((char *)D_00910098 + local_14a * 16 + (local_18p - local_24d & 0xf)) * 4);
                local_10n = *(u16 *)((char *)D_009100C8 + local_14a * 32 + *(u8 *)((char *)D_00910098 + local_14a * 16 + (local_18p - local_24d & 0xf)) * 4 + 2);
                D_00DB518C = (float)local_8h * 0.0078125f;
                D_00DB5190 = (float)local_10n * 0.00390625f;
                D_00DB50B4 = 0.25f;
                D_00DB50B0 = 0.1875f;
                local_28g += D_00DB2644;
                local_4i += D_00DB2648;
                local_2Ci = (S_006D8874_m2C *)D_00DB2CC8->f70;
                local_2Ci->f00 = (float)local_28g;
                local_2Ci->f04 = (float)local_4i;
                local_2Ci->f08 = 0x3ecd4fdf;
                local_2Ci->f0C = 0x3f800000;
                local_2Ci->f10 = -0x7f000001;
                local_2Ci->f14 = -0x1000000;
                local_2Ci->f18 = *(int *)&D_00DB518C;
                local_2Ci->f1C = *(int *)&D_00DB5190;
                local_30i = (S_006D8874_m30 *)((int)D_00DB2CC8->f70 + 32);
                local_30i->f00 = (float)local_28g;
                local_30i->f04 = (float)local_4i + 48.0f;
                local_30i->f08 = 0x3ecd4fdf;
                local_30i->f0C = 0x3f800000;
                local_30i->f10 = -0x7f000001;
                local_30i->f14 = -0x1000000;
                local_30i->f18 = *(int *)&D_00DB518C;
                local_30i->f1C = D_00DB5190 + D_00DB50B0;
                local_34h = (S_006D8874_m34 *)((int)D_00DB2CC8->f70 + 64);
                local_34h->f00 = (float)local_28g + 32.0f;
                local_34h->f04 = (float)local_4i;
                local_34h->f08 = 0x3ecd4fdf;
                local_34h->f0C = 0x3f800000;
                local_34h->f10 = -0x7f000001;
                local_34h->f14 = -0x1000000;
                local_34h->f18 = D_00DB518C + D_00DB50B4;
                local_34h->f1C = *(int *)&D_00DB5190;
                local_38j = (S_006D8874_m38 *)((int)D_00DB2CC8->f70 + 96);
                local_38j->f00 = (float)local_28g + 32.0f;
                local_38j->f04 = (float)local_4i + 48.0f;
                local_38j->f08 = 0x3ecd4fdf;
                local_38j->f0C = 0x3f800000;
                local_38j->f10 = -0x7f000001;
                local_38j->f14 = -0x1000000;
                local_38j->f18 = D_00DB518C + D_00DB50B4;
                local_38j->f1C = D_00DB5190 + D_00DB50B0;
                *D_00DB2CC8->f78 = *(u8 *)((char *)D_00910098 + local_14a * 16 + (local_18p - local_24d & 0xf)) ? 2 : 1;
                D_00DB2CC8->f7C = (S_00428FFC_mC *)(*(u8 *)((char *)D_00910098 + local_14a * 16 + (local_18p - local_24d & 0xf)) ? 2 : 1);
                *(int *)((char *)D_00DB2CC8 + 112) += (int)D_00DB2CC8->f40;
                D_00DB2CC8->f78++;
            }
        }
    }
    if (D_00DB5158) {
        D_00DB5158--;
    }
    if (func_0041AAE4(32) && (!D_00DB5158 && !D_00DB2458)) {
        switch (D_00DB520C) {
        case 1:
            if (D_00DB51C0) {
                D_00DB50E0 = 4;
            }
            break;
        case 2:
            if (D_00DB51C0) {
                D_00DB50E1 = 4;
            }
        }
        if (!D_00DB520C) {
            D_00DB51C0 = 0;
            switch (D_00DB4EE8[0]) {
            case 0:
                if (!(D_00DB1EA0 & 0x3f)) {
                    D_00DB51C0 = 1;
                }
                break;
            case 1:
            case 5:
                if (!(D_00DB1EA0 & 1)) {
                    D_00DB51C0 = 1;
                }
                break;
            case 3:
                if (!(D_00DB1EA0 & 3)) {
                    D_00DB51C0 = 1;
                }
                break;
            case 2:
            case 4:
                D_00DB51C0 = 1;
            }
        }
        D_00DB5200[D_00DB520C] = 1;
        if (D_00DB520C < 4) {
            if (D_00DB520C == 2) {
                func_0073B320(64, 483, 4);
            }
            D_00DB520C++;
        }
    }
    for (local_14a = 0; local_14a < 3; local_14a++) {
        local_24d = (D_00DB51E8[local_14a] >> D_00DB5154 + 1 & 0xf) + (D_00DB51E8[local_14a] & D_00910188[D_00DB5154] - 1 ? 1 : 0);
        D_00DB4EE8[local_14a] = *(u8 *)((char *)D_00910098 + local_14a * 16 + (1 - local_24d & 0xf));
    }
    func_006C6CA3(26);
}

/* @draft 0x006D901B ff7 func_006D901B */
void func_006D901B(void)
{
    if (func_0041AAE4(32) && (!D_00DB5158 && !D_00DB2458)) {
        switch (D_00DB520C) {
        case 1:
            if (D_00DB51C0) {
                D_00DB50E0 = 4;
            }
            break;
        case 2:
            if (D_00DB51C0) {
                D_00DB50E1 = 4;
            }
        }
        if (!D_00DB520C) {
            D_00DB51C0 = 0;
            switch (D_00DB4EE8[0]) {
            case 0:
                if (!(D_00DB1EA0 & 0x3f)) {
                    D_00DB51C0 = 1;
                }
                break;
            case 1:
            case 5:
                if (!(D_00DB1EA0 & 1)) {
                    D_00DB51C0 = 1;
                }
                break;
            case 3:
                if (!(D_00DB1EA0 & 3)) {
                    D_00DB51C0 = 1;
                }
                break;
            case 2:
            case 4:
                D_00DB51C0 = 1;
            }
        }
        D_00DB5200[D_00DB520C] = 1;
        if (D_00DB520C < 4) {
            if (D_00DB520C == 2) {
                func_0073B320(64, 483, 4);
            }
            D_00DB520C++;
        }
    }
}

/* @draft 0x006D9169 ff7 func_006D9169 */
void func_006D9169(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        local_8a = D_00DB51E8[local_4i] >> D_00DB5154 + 1 & 0xf;
        D_00999F60[local_4i] = *(u8 *)((char *)D_00910098 + local_4i * 16 + (1 - local_8a & 0xf));
    }
}

/* @draft 0x006D91CD ff7 func_006D91CD */
void func_006D91CD(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 7; local_4i++) {
        D_00DB5200[local_4i] = 0;
    }
    D_00DB520C = 0;
    D_00DB5158 = 10;
    D_00DB5154 = 2;
    switch (D_00DB148A) {
    case 1:
        local_8a = 3;
        break;
    case 2:
        local_8a = 6;
        break;
    case 3:
        local_8a = 9;
        break;
    case 4:
        local_8a = 10;
    }
    local_4i = 0;
    for (D_00DB5194 = local_4i; local_4i < local_8a; local_4i++) {
        if (D_00DB149E & 1 << local_4i) {
            D_00DB5040[D_00DB5194] = local_4i;
            D_00DB5194++;
        }
    }
}

/* @draft 0x006D92C1 ff7 func_006D92C1 */
int func_006D92C1(void)
{
    if (!D_00DB5200[0]) {
        return 0;
    }
    if (D_00DB520C == D_00DB5194) {
        return 2;
    }
    return 1;
}

/* @draft 0x006D92F5 ff7 func_006D92F5 */
void func_006D92F5(void)
{
    int local_1Ck;
    int unused_18a;
    int local_14e;
    int local_10;
    int local_Cj;
    int unused_8l[2];

    local_1Ck = 320 - D_00DB5194 * 64 / 2;
    func_006C6C9E(27);
    func_006ED7C7(local_1Ck, 354, D_00DB5194 * 64, 100);
    for (local_Cj = 0; local_Cj < D_00DB5194; local_Cj++) {
        for (local_14e = 0; local_14e < 5; local_14e++) {
            switch (*(u8 *)((char *)D_00910190 + D_00DB5040[local_Cj] * 16 + (local_14e - D_00DB51E8[local_Cj] / 4 & 0xf))) {
            case 2:
                local_10 = 160;
                break;
            case 1:
                local_10 = 192;
                break;
            case 0:
                local_10 = 224;
            }
            if (D_00DB5200[local_Cj]) {
                func_006EDDBB(local_1Ck + local_Cj * 64, local_14e * 32 + (D_00DB51E8[local_Cj] & 3) * 8 + 324, local_10, 64, 32, 16, 11, 0, 0, 0x3ecd4fdf);
            } else {
                func_006EDDBB(local_1Ck + local_Cj * 64, local_14e * 32 + (D_00DB51E8[local_Cj] & 7) * 4 + 324, local_10, 64, 32, 16, 11, 0, 0, 0x3ecd4fdf);
            }
        }
    }
    func_006C6CA3(27);
    for (local_Cj = 0; local_Cj < D_00DB5194; local_Cj++) {
        if (!D_00DB5200[local_Cj]) {
            D_00DB51E8[local_Cj]++;
        } else if (D_00DB5200[local_Cj] && D_00DB51E8[local_Cj] & 3) {
            D_00DB51E8[local_Cj]++;
        }
    }
    if (D_00DB5158) {
        D_00DB5158--;
    }
    if (func_0041AAE4(32) && (!D_00DB5158 && !D_00DB2458)) {
        D_00DB5200[D_00DB520C] = 1;
        if (D_00DB520C < D_00DB5194) {
            D_00DB520C++;
            if (D_00DB520C == D_00DB5194) {
                func_0073B320(64, 483, 4);
            }
        }
    }
}

/* @draft 0x006D95AD ff7 func_006D95AD */
void func_006D95AD(void)
{
    int local_1Ck;
    int unused_18a;
    int local_14e;
    int local_10;
    int local_Cj;
    int unused_8l[2];

    local_1Ck = 160 - D_00DB5194 * 32 / 2;
    func_006C6C9E(27);
    func_006F28F5(local_1Ck, 177, D_00DB5194 * 32, 50);
    for (local_Cj = 0; local_Cj < D_00DB5194; local_Cj++) {
        for (local_14e = 0; local_14e < 5; local_14e++) {
            switch (*(u8 *)((char *)D_00910190 + D_00DB5040[local_Cj] * 16 + (local_14e - D_00DB51E8[local_Cj] / 4 & 0xf))) {
            case 2:
                local_10 = 160;
                break;
            case 1:
                local_10 = 192;
                break;
            case 0:
                local_10 = 224;
            }
            if (D_00DB5200[local_Cj]) {
                func_006F2F00(local_1Ck + local_Cj * 32, local_14e * 16 + (D_00DB51E8[local_Cj] & 3) * 4 + 162, local_10, 64, 32, 16, 11, 0, 0, 0x3ecd4fdf);
            } else {
                func_006F2F00(local_1Ck + local_Cj * 32, local_14e * 16 + (D_00DB51E8[local_Cj] & 7) * 2 + 162, local_10, 64, 32, 16, 11, 0, 0, 0x3ecd4fdf);
            }
        }
    }
    func_006C6CA3(27);
    for (local_Cj = 0; local_Cj < D_00DB5194; local_Cj++) {
        if (!D_00DB5200[local_Cj]) {
            D_00DB51E8[local_Cj]++;
        } else if (D_00DB5200[local_Cj] && D_00DB51E8[local_Cj] & 3) {
            D_00DB51E8[local_Cj]++;
        }
    }
    if (D_00DB5158) {
        D_00DB5158--;
    }
    if (func_0041AAE4(32) && (!D_00DB5158 && !D_00DB2458)) {
        D_00DB5200[D_00DB520C] = 1;
        if (D_00DB520C < D_00DB5194) {
            D_00DB520C++;
            if (D_00DB520C == D_00DB5194) {
                func_0073B320(64, 483, 4);
            }
        }
    }
}

/* @draft 0x006D9865 ff7 func_006D9865 */
void func_006D9865(void)
{
    if (func_0041AAE4(32) && (!D_00DB5158 && !D_00DB2458)) {
        D_00DB5200[D_00DB520C] = 1;
        if (D_00DB520C < D_00DB5194) {
            D_00DB520C++;
            if (D_00DB520C == D_00DB5194) {
                func_0073B320(64, 483, 4);
            }
        }
    }
}

/* @draft 0x006D98E4 ff7 func_006D98E4 */
void func_006D98E4(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < D_00DB5194; local_4i++) {
        D_00999F64[local_4i] = *(u8 *)((char *)D_00910190 + D_00DB5040[local_4i] * 16 + (2 - D_00DB51E8[local_4i] / 4 & 0xf));
    }
}

/* @draft 0x006D994B ff7 func_006D994B */
void func_006D994B(void)
{
    int unused_8l[2];

    D_00DB5210 = 0;
    D_00DB5158 = 10;
}

/* @draft 0x006D9963 ff7 func_006D9963 */
void func_006D9963(void)
{
    int local_8a;
    int *local_4i;

    local_4i = (int *)D_00DB4EAC;
    if (local_4i) {
        for (local_8a = 0; local_8a < 3; local_8a++) {
            D_00DB50E8[D_00DB4E48 * 3 + local_8a] = local_4i[(D_00DB4C38 * 7 * 3 + local_8a * 7 + D_00DB4E48)];
        }
    } else {
        for (local_8a = 0; local_8a < 21; local_8a++) {
            D_00DB50E8[local_8a] = 0;
        }
    }
}

/* @draft 0x006D99F9 ff7 func_006D99F9 */
int func_006D99F9(void)
{
    return D_00DB5230[D_00DB4E48];
}

/* @draft 0x006D9A0F ff7 func_006D9A0F */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_006D9A0F(void)
{
    int local_4Cm;
    int unused_48c[2];
    int local_40i;
    int unused_3Ce;
    int local_38f;
    int unused_34o;
    int local_30e;
    int local_2Ce;
    int local_28c;
    int local_24p;
    int local_20a;
    int local_1Ca;
    int unused_18i[4];
    int local_8h;
    int local_4i;

    switch (D_00DB3684) {
    case 0:
        D_00DB1F38 = D_00DB4E48 + 1;
        func_006EBCC3(32, 364, D_00910248, 7, 0x3ecd4fdf);
        func_006EBCC3(92, 404, "/F", 7, 0x3ecd4fdf);
        local_24p = D_00DB1F34 + D_00DB1F35 * 256 + (D_00DB1F36 << 16) + (D_00DB1F37 << 24);
        func_006EBCC3(352, 372, "#URRENT", 5, 0x3ecd4fdf);
        func_006EF8F4(480, 404, local_24p, 10, 7, 0x3ecd4fdf);
        break;
    case 1:
        local_38f = D_00DB4E48 + 1;
        local_4Cm = 320 - local_38f * 64 / 2;
        func_006C6C9E(28);
        func_006ED7C7(local_4Cm, 354, local_38f * 64, 100);
        for (local_1Ca = 0; local_1Ca < local_38f; local_1Ca++) {
            for (local_30e = 0; local_30e < 4; local_30e++) {
                local_40i = D_00DB50E8[local_1Ca * 3 + abs((local_30e - 1 - D_00DB5218[local_1Ca] / 8) % 3)] >> 24;
                local_28c = local_40i % 5;
                local_2Ce = local_40i / 5;
                local_28c *= 64;
                local_2Ce *= 64;
                local_4i = local_30e * 64 + (D_00DB5218[local_1Ca] & 7) * 8 + 244;
                local_8h = local_4Cm + local_1Ca * 64;
                func_006DB381(local_8h, local_4i, local_28c, local_2Ce, D_00910230[local_40i]);
            }
        }
        func_006C6CA3(28);
        for (local_1Ca = 0; local_1Ca < local_38f; local_1Ca++) {
            if (!D_00DB5230[local_1Ca]) {
                D_00DB5218[local_1Ca]++;
            } else if (D_00DB5230[local_1Ca] && D_00DB5218[local_1Ca] & 7) {
                D_00DB5218[local_1Ca]++;
            }
        }
        if (D_00DB5158) {
            D_00DB5158--;
        }
        if (func_0041AAE4(32) && (!D_00DB5158 && !D_00DB2458)) {
            D_00DB5230[D_00DB4E48] = 1;
            func_0073B320(64, 483, 4);
        }
        break;
    case 2:
        local_20a = func_006EB662(D_00910286);
        func_006EBCC3(320 - local_20a / 2, 392, D_00910286, D_00DB352C & 7, 0x3ecd4fdf);
        break;
    case 3:
        func_006EBCC3(274, 404, D_009102C8, 7, 0x3ecd4fdf);
        func_006EBCC3(170, 372, (char *)(((D_00DB50E8[D_00DB4E48 * 3 + abs((1 - D_00DB5218[D_00DB4E48] / 8) % 3)] >> 24) + 1) * 32 + (int)D_009102C8), D_00DB352C & 7, 0x3ecd4fdf);
        break;
    case 5:
        func_006EBCC3(320 - func_006EB662(D_0091029C) / 2, 372, D_0091029C, D_00DB352C & 7, 0x3ecd4fdf);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006D9E5C ff7 func_006D9E5C */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_006D9E5C(void)
{
    S_006D9E5C_m5C *local_5Cl;
    S_006D9E5C_m58 *local_58j;
    S_006D9E5C_m54 *local_54g;
    S_006D9E5C_m50 *local_50h;
    int local_4Ck;
    float local_48e;
    float local_44f;
    int local_40;
    float local_3Ch;
    int local_38d;
    float local_34b;
    int local_30c;
    int local_2Cc;
    int local_28a;
    int local_24a;
    int local_20n;
    int local_1C;
    int unused_18[4];
    int local_8i;
    int local_4i;

    switch (D_00DB3684) {
    case 0:
        D_00DB1F38 = D_00DB4E48 + 1;
        func_006F0CEA(16, 182, D_00910248, 7, 0x3ecd4fdf);
        func_006F0CEA(46, 202, "/F", 7, 0x3ecd4fdf);
        local_24a = D_00DB1F34 + D_00DB1F35 * 256 + (D_00DB1F36 << 16) + (D_00DB1F37 << 24);
        func_006F0CEA(176, 186, "#URRENT", 5, 0x3ecd4fdf);
        func_006F3116(240, 202, local_24a, 10, 7, 0x3ecd4fdf);
        break;
    case 1:
        local_38d = D_00DB4E48 + 1;
        local_4Ck = 160 - local_38d * 32 / 2;
        func_006C6C9E(28);
        func_006F28F5(local_4Ck, 177, local_38d * 32, 50);
        if (func_006C3DB2() && func_0066DC3B(local_38d * 4, D_00DB2D70)) {
            for (local_1C = 0; local_1C < local_38d; local_1C++) {
                for (local_30c = 0; local_30c < 4; local_30c++) {
                    local_40 = D_00DB50E8[local_1C * 3 + abs((local_30c - 1 - D_00DB5218[local_1C] / 8) % 3)] >> 24;
                    local_28a = local_40 % 5;
                    local_2Cc = local_40 / 5;
                    local_28a *= 32;
                    local_2Cc *= 32;
                    local_4i = local_30c * 32 + (D_00DB5218[local_1C] & 7) * 4 + 122;
                    local_8i = local_4Ck + local_1C * 32;
                    local_34b = (float)local_28a * 0.00390625f;
                    local_3Ch = (float)local_2Cc * 0.00390625f;
                    local_48e = 0.125f;
                    local_44f = local_48e;
                    local_8i += D_00DB2644;
                    local_4i += D_00DB2648;
                    local_50h = (S_006D9E5C_m50 *)D_00DB2D70->f70;
                    local_50h->f00 = (float)local_8i;
                    local_50h->f04 = (float)local_4i;
                    local_50h->f08 = 0x3ecd4fdf;
                    local_50h->f0C = 0x3f800000;
                    local_50h->f10 = -0x7f000001;
                    local_50h->f14 = -0x1000000;
                    local_50h->f18 = *(int *)&local_34b;
                    local_50h->f1C = *(int *)&local_3Ch;
                    local_54g = (S_006D9E5C_m54 *)((int)D_00DB2D70->f70 + 32);
                    local_54g->f00 = (float)local_8i;
                    local_54g->f04 = (float)local_4i + 32.0f;
                    local_54g->f08 = 0x3ecd4fdf;
                    local_54g->f0C = 0x3f800000;
                    local_54g->f10 = -0x7f000001;
                    local_54g->f14 = -0x1000000;
                    local_54g->f18 = *(int *)&local_34b;
                    local_54g->f1C = local_3Ch + local_48e;
                    local_58j = (S_006D9E5C_m58 *)((int)D_00DB2D70->f70 + 64);
                    local_58j->f00 = (float)local_8i + 32.0f;
                    local_58j->f04 = (float)local_4i;
                    local_58j->f08 = 0x3ecd4fdf;
                    local_58j->f0C = 0x3f800000;
                    local_58j->f10 = -0x7f000001;
                    local_58j->f14 = -0x1000000;
                    local_58j->f18 = local_34b + local_44f;
                    local_58j->f1C = *(int *)&local_3Ch;
                    local_5Cl = (S_006D9E5C_m5C *)((int)D_00DB2D70->f70 + 96);
                    local_5Cl->f00 = (float)local_8i + 32.0f;
                    local_5Cl->f04 = (float)local_4i + 32.0f;
                    local_5Cl->f08 = 0x3ecd4fdf;
                    local_5Cl->f0C = 0x3f800000;
                    local_5Cl->f10 = -0x7f000001;
                    local_5Cl->f14 = -0x1000000;
                    local_5Cl->f18 = local_34b + local_44f;
                    local_5Cl->f1C = local_3Ch + local_48e;
                    *D_00DB2D70->f78 = D_00910230[local_40];
                    D_00DB2D70->f7C = (S_00428FFC_mC *)D_00910230[local_40];
                    *(int *)((char *)D_00DB2D70 + 112) += (int)D_00DB2D70->f40;
                    D_00DB2D70->f78++;
                }
            }
        }
        func_006C6CA3(28);
        for (local_1C = 0; local_1C < local_38d; local_1C++) {
            if (!D_00DB5230[local_1C]) {
                D_00DB5218[local_1C]++;
            } else if (D_00DB5230[local_1C] && D_00DB5218[local_1C] & 7) {
                D_00DB5218[local_1C]++;
            }
        }
        if (D_00DB5158) {
            D_00DB5158--;
        }
        if (func_0041AAE4(32) && (!D_00DB5158 && !D_00DB2458)) {
            D_00DB5230[D_00DB4E48] = 1;
            func_0073B320(64, 483, 4);
        }
        break;
    case 2:
        local_20n = func_006F0718(D_00910286);
        func_006F0CEA(160 - local_20n / 2, 196, D_00910286, D_00DB352C & 7, 0x3ecd4fdf);
        break;
    case 3:
        func_006F0CEA(137, 202, D_009102C8, 7, 0x3ecd4fdf);
        func_006F0CEA(85, 186, (char *)(((D_00DB50E8[D_00DB4E48 * 3 + abs((1 - D_00DB5218[D_00DB4E48] / 8) % 3)] >> 24) + 1) * 32 + (int)D_009102C8), D_00DB352C & 7, 0x3ecd4fdf);
        break;
    case 5:
        func_006F0CEA(160 - func_006F0718(D_0091029C) / 2, 186, D_0091029C, D_00DB352C & 7, 0x3ecd4fdf);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006DA4C4 ff7 func_006DA4C4 */
void func_006DA4C4(void)
{
    if (func_0041AAE4(32) && (!D_00DB5158 && !D_00DB2458)) {
        D_00DB5230[D_00DB4E48] = 1;
        func_0073B320(64, 483, 4);
    }
}

/* @draft 0x006DA50E ff7 func_006DA50E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_006DA50E(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_14g = D_00DB4E48 - 1;
    local_10e = D_00DB1F34 + D_00DB1F35 * 256 + (D_00DB1F36 << 16) + (D_00DB1F37 << 24);
    local_10e += D_00DB50E8[local_14g * 3 + abs((1 - D_00DB5218[local_14g] / 8) % 3)] & 0xffffff;
    D_00DB1F34 = local_10e & 0xff;
    D_00DB1F35 = local_10e >> 8 & 0xff;
    D_00DB1F36 = local_10e >> 16 & 0xff;
    D_00DB1F37 = local_10e >> 24 & 0xff;
    local_8g = D_00DB50E8[local_14g * 3 + abs((1 - D_00DB5218[local_14g] / 8) % 3)] >> 24;
    local_18 = func_006DAAD1();
    local_4i = func_006DAB19();
    D_00DB5188 = 0;
    switch ((u32)local_8g) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        func_006DAB59(local_18, local_8g);
        D_00DB3688[local_4i].f00 = 0;
        D_00DB3688[local_4i].f04 = 0;
        break;
    case 6:
        D_00DB1374[local_18].f1E = 255;
        break;
    case 10:
        D_00DB1374[local_18].f06 = D_00DB1374[local_18].f06 / 2;
        break;
    case 15:
        D_00DB1374[local_18].f2C -= func_006C03AF(D_00DB1EA0) * 30;
        break;
    case 16:
        D_00DB1374[local_18].f01 -= 5;
        break;
    case 17:
        D_00DB1374[local_18].f01 -= 10;
        break;
    case 18:
        D_00DB1374[local_18].f2E = D_00DB1374[local_18].f2E / 2;
        break;
    case 19:
        D_00DB1374[local_18].f32 = D_00DB1374[local_18].f32 / 2;
        break;
    case 20:
        D_00DB1374[local_18].f2E = D_00DB1374[local_18].f2E / 2;
        D_00DB1374[local_18].f32 = D_00DB1374[local_18].f32 / 2;
        break;
    case 21:
        D_00DB1374[local_18].f30 = 0;
        break;
    case 23:
        D_00DB5188 |= 0x10;
        break;
    case 12:
        D_00DB5188 |= 2;
        break;
    case 13:
        D_00DB5188 |= 4;
        break;
    case 14:
        D_00DB5188 |= 8;
    }
    if (D_00DB1374[local_18].f01 > 100 || !D_00DB1374[local_18].f01) {
        D_00DB1374[local_18].f01 = 1;
    }
    if (D_00DB1374[local_18].f2C > 0x270f || !D_00DB1374[local_18].f2C) {
        D_00DB1374[local_18].f2C = 1;
    }
    func_006BB61B(local_4i);
    func_005CB23C(local_4i);
    for (local_Cg = 0; local_Cg < D_00DB4E48; local_Cg++) {
        local_8g = D_00DB50E8[local_Cg * 3 + abs((1 - D_00DB5218[local_Cg] / 8) % 3)] >> 24;
        switch ((u32)local_8g) {
        case 7:
            D_00DB5188 |= 0x20;
            break;
        case 8:
            D_00DABA81[local_4i].f09 = D_00DABA81[local_4i].f09 / 2;
            break;
        case 9:
            D_00DABA81[local_4i].f07 = D_00DABA81[local_4i].f07 / 2;
            break;
        case 11:
            D_00DABA81[local_4i].f40F = D_00DABA81[local_4i].f40F / 2;
        }
    }
    D_00DB5088[local_4i] = D_00DABA81[local_4i].f0F * 256;
    D_00DB50B8[local_4i] = D_00DABA81[local_4i].f13 * 256;
    D_00DB3688[local_4i].f00 = 0;
    D_00DB3688[local_4i].f04 = 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x006DAAD1 ff7 func_006DAAD1 */
int func_006DAAD1(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00DB1818[local_4i] != 255) {
            local_8a = D_00DB1818[local_4i];
        }
    }
    return local_8a;
}

/* @draft 0x006DAB19 ff7 func_006DAB19 */
int func_006DAB19(void)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00DB1818[local_4i] != 255) {
            local_8a = local_4i;
        }
    }
    return local_8a;
}

/* @draft 0x006DAB59 ff7 func_006DAB59 */
void func_006DAB59(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    for (local_8a = 0; local_8a < 8; local_8a++) {
        if (*(int *)((char *)D_00DB1374 + arg0 * 132 + local_8a * 4 + 64) != -1) {
            local_4i = func_006C1EB3(*(int *)((char *)D_00DB1374 + arg0 * 132 + local_8a * 4 + 64));
            if (func_006DAC44(arg1, local_4i)) {
                *(int *)((char *)D_00DB1374 + arg0 * 132 + local_8a * 4 + 64) = -1;
            }
        }
        if (*(int *)((char *)D_00DB1374 + arg0 * 132 + local_8a * 4 + 96) != -1) {
            local_4i = func_006C1EB3(*(int *)((char *)D_00DB1374 + arg0 * 132 + local_8a * 4 + 96));
            if (func_006DAC44(arg1, local_4i)) {
                *(int *)((char *)D_00DB1374 + arg0 * 132 + local_8a * 4 + 96) = -1;
            }
        }
    }
}

/* @draft 0x006DAC44 ff7 func_006DAC44 */
int func_006DAC44(int arg0, int arg1)
{
    int local_4i;

    local_4i = 0;
    switch (arg0) {
    case 0:
        if (arg1 == 4) {
            local_4i = 1;
        }
        break;
    case 1:
        if (arg1 == 10) {
            local_4i = 1;
        }
        break;
    case 2:
        if (arg1 == 5) {
            local_4i = 1;
        }
        break;
    case 3:
        if (arg1 == 9) {
            local_4i = 1;
        }
        break;
    case 4:
        if (arg1 == 8) {
            local_4i = 1;
        }
        break;
    case 5:
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x006DACD8 ff7 func_006DACD8 */
int func_006DACD8(void)
{
    return func_006EB662(D_0091060A);
}

/* @draft 0x006DACEA ff7 func_006DACEA */
int func_006DACEA(void)
{
    return func_006F0718(D_0091060A);
}

/* @draft 0x006DACFC ff7 func_006DACFC */
void func_006DACFC(void)
{
    func_006EBCC3(32, 364, "7ORRIED", 7, 0x3ecd4fdf);
    func_006EBCC3(88, 404, D_0091060A, 7, 0x3ecd4fdf);
    func_006EBCC3(func_006DACD8() + 152, 404, ".OT", 7, 0x3ecd4fdf);
}

/* @draft 0x006DAD5B ff7 func_006DAD5B */
void func_006DAD5B(void)
{
    func_006F0CEA(16, 182, "7ORRIED", 7, 0x3ecd4fdf);
    func_006F0CEA(44, 202, D_0091060A, 7, 0x3ecd4fdf);
    func_006F0CEA(func_006DACEA() + 76, 202, ".OT", 7, 0x3ecd4fdf);
}

/* @draft 0x006DADB8 ff7 func_006DADB8 */
void func_006DADB8(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    S_006DADB8_m40 *local_40j;
    S_006DADB8_m3C *local_3Cn;
    S_006DADB8_m38 *local_38g;
    S_006DADB8_m34 *local_34i;
    S_006DADB8_m30 *local_30f;
    S_006DADB8_m2C *local_2Cj;
    S_006DADB8_m28 *local_28;
    S_006DADB8_m24 *local_24e;
    S_006DADB8_m20 *local_20b;
    S_006DADB8_m1C *local_1Cf;
    S_006DADB8_m18 *local_18p;
    S_006DADB8_m14 *local_14a;
    float local_10n;
    float local_Cj;
    float local_8h;
    float local_4i;

    if (!func_006C3DB2()) {
    } else if (arg3 < 192) {
        if (func_0066DC3B(1, D_00DB2F80)) {
            local_4i = (float)arg2 * 0.00390625f;
            local_8h = (float)arg3 * 0.00390625f;
            local_Cj = 0.25f;
            local_10n = 0.375f;
            local_14a = (S_006DADB8_m14 *)D_00DB2F80->f70;
            local_14a->f00 = (float)arg0;
            local_14a->f04 = (float)arg1;
            local_14a->f08 = 0x3ecd4fdf;
            local_14a->f0C = 0x3f800000;
            local_14a->f10 = -0x7f000001;
            local_14a->f14 = -0x1000000;
            local_14a->f18 = *(int *)&local_4i;
            local_14a->f1C = *(int *)&local_8h;
            local_18p = (S_006DADB8_m18 *)((int)D_00DB2F80->f70 + 32);
            local_18p->f00 = (float)arg0;
            local_18p->f04 = (float)arg1 + 96.0f;
            local_18p->f08 = 0x3ecd4fdf;
            local_18p->f0C = 0x3f800000;
            local_18p->f10 = -0x7f000001;
            local_18p->f14 = -0x1000000;
            local_18p->f18 = *(int *)&local_4i;
            local_18p->f1C = local_8h + local_10n;
            local_1Cf = (S_006DADB8_m1C *)((int)D_00DB2F80->f70 + 64);
            local_1Cf->f00 = (float)arg0 + 64.0f;
            local_1Cf->f04 = (float)arg1;
            local_1Cf->f08 = 0x3ecd4fdf;
            local_1Cf->f0C = 0x3f800000;
            local_1Cf->f10 = -0x7f000001;
            local_1Cf->f14 = -0x1000000;
            local_1Cf->f18 = local_4i + local_Cj;
            local_1Cf->f1C = *(int *)&local_8h;
            local_20b = (S_006DADB8_m20 *)((int)D_00DB2F80->f70 + 96);
            local_20b->f00 = (float)arg0 + 64.0f;
            local_20b->f04 = (float)arg1 + 96.0f;
            local_20b->f08 = 0x3ecd4fdf;
            local_20b->f0C = 0x3f800000;
            local_20b->f10 = -0x7f000001;
            local_20b->f14 = -0x1000000;
            local_20b->f18 = local_4i + local_Cj;
            local_20b->f1C = local_8h + local_10n;
            *D_00DB2F80->f78 = arg4;
            D_00DB2F80->f7C = (S_00428FFC_mC *)arg4;
        }
    } else {
        if (func_0066DC3B(1, D_00DB2F80)) {
            local_4i = (float)arg2 * 0.00390625f;
            local_8h = (float)arg3 * 0.00390625f;
            local_Cj = 0.25f;
            local_10n = 0.25f;
            local_24e = (S_006DADB8_m24 *)D_00DB2F80->f70;
            local_24e->f00 = (float)arg0;
            local_24e->f04 = (float)arg1;
            local_24e->f08 = 0x3ecd4fdf;
            local_24e->f0C = 0x3f800000;
            local_24e->f10 = -0x7f000001;
            local_24e->f14 = -0x1000000;
            local_24e->f18 = *(int *)&local_4i;
            local_24e->f1C = *(int *)&local_8h;
            local_28 = (S_006DADB8_m28 *)((int)D_00DB2F80->f70 + 32);
            local_28->f00 = (float)arg0;
            local_28->f04 = (float)arg1 + 64.0f;
            local_28->f08 = 0x3ecd4fdf;
            local_28->f0C = 0x3f800000;
            local_28->f10 = -0x7f000001;
            local_28->f14 = -0x1000000;
            local_28->f18 = *(int *)&local_4i;
            local_28->f1C = local_8h + local_10n;
            local_2Cj = (S_006DADB8_m2C *)((int)D_00DB2F80->f70 + 64);
            local_2Cj->f00 = (float)arg0 + 64.0f;
            local_2Cj->f04 = (float)arg1;
            local_2Cj->f08 = 0x3ecd4fdf;
            local_2Cj->f0C = 0x3f800000;
            local_2Cj->f10 = -0x7f000001;
            local_2Cj->f14 = -0x1000000;
            local_2Cj->f18 = local_4i + local_Cj;
            local_2Cj->f1C = *(int *)&local_8h;
            local_30f = (S_006DADB8_m30 *)((int)D_00DB2F80->f70 + 96);
            local_30f->f00 = (float)arg0 + 64.0f;
            local_30f->f04 = (float)arg1 + 64.0f;
            local_30f->f08 = 0x3ecd4fdf;
            local_30f->f0C = 0x3f800000;
            local_30f->f10 = -0x7f000001;
            local_30f->f14 = -0x1000000;
            local_30f->f18 = local_4i + local_Cj;
            local_30f->f1C = local_8h + local_10n;
            *D_00DB2F80->f78 = arg4;
            D_00DB2F80->f7C = (S_00428FFC_mC *)arg4;
        }
        if (func_0066DC3B(1, D_00DB2CC4)) {
            local_8h = 0.0f;
            local_10n = 1.0f;
            local_34i = (S_006DADB8_m34 *)D_00DB2CC4->f70;
            local_34i->f00 = (float)arg0;
            local_34i->f04 = (float)arg1 + 64.0f;
            local_34i->f08 = 0x3ecd4fdf;
            local_34i->f0C = 0x3f800000;
            local_34i->f10 = -0x7f000001;
            local_34i->f14 = -0x1000000;
            local_34i->f18 = *(int *)&local_4i;
            local_34i->f1C = *(int *)&local_8h;
            local_38g = (S_006DADB8_m38 *)((int)D_00DB2CC4->f70 + 32);
            local_38g->f00 = (float)arg0;
            local_38g->f04 = (float)arg1 + 64.0f + 32.0f;
            local_38g->f08 = 0x3ecd4fdf;
            local_38g->f0C = 0x3f800000;
            local_38g->f10 = -0x7f000001;
            local_38g->f14 = -0x1000000;
            local_38g->f18 = *(int *)&local_4i;
            local_38g->f1C = local_8h + local_10n;
            local_3Cn = (S_006DADB8_m3C *)((int)D_00DB2CC4->f70 + 64);
            local_3Cn->f00 = (float)arg0 + 64.0f;
            local_3Cn->f04 = (float)arg1 + 64.0f;
            local_3Cn->f08 = 0x3ecd4fdf;
            local_3Cn->f0C = 0x3f800000;
            local_3Cn->f10 = -0x7f000001;
            local_3Cn->f14 = -0x1000000;
            local_3Cn->f18 = local_4i + local_Cj;
            local_3Cn->f1C = *(int *)&local_8h;
            local_40j = (S_006DADB8_m40 *)((int)D_00DB2CC4->f70 + 96);
            local_40j->f00 = (float)arg0 + 64.0f;
            local_40j->f04 = (float)arg1 + 64.0f + 32.0f;
            local_40j->f08 = 0x3ecd4fdf;
            local_40j->f0C = 0x3f800000;
            local_40j->f10 = -0x7f000001;
            local_40j->f14 = -0x1000000;
            local_40j->f18 = local_4i + local_Cj;
            local_40j->f1C = local_8h + local_10n;
            *D_00DB2CC4->f78 = arg4;
            D_00DB2CC4->f7C = (S_00428FFC_mC *)arg4;
        }
    }
}

/* @draft 0x006DB381 ff7 func_006DB381 */
void func_006DB381(int arg0, int arg1, int arg2, int arg3, int arg4)
{
    S_006DB381_m40 *local_40j;
    S_006DB381_m3C *local_3Cn;
    S_006DB381_m38 *local_38g;
    S_006DB381_m34 *local_34i;
    S_006DB381_m30 *local_30f;
    S_006DB381_m2C *local_2Cj;
    S_006DB381_m28 *local_28;
    S_006DB381_m24 *local_24e;
    S_006DB381_m20 *local_20b;
    S_006DB381_m1C *local_1Cf;
    S_006DB381_m18 *local_18p;
    S_006DB381_m14 *local_14a;
    float local_10n;
    float local_Cj;
    float local_8h;
    float local_4i;

    if (!func_006C3DB2()) {
    } else if (arg2 < 256 && arg3 < 256) {
        if (func_0066DC3B(1, D_00DB2F7C)) {
            local_4i = (float)arg2 * 0.00390625f;
            local_8h = (float)arg3 * 0.00390625f;
            local_10n = 0.25f;
            local_Cj = local_10n;
            local_14a = (S_006DB381_m14 *)D_00DB2F7C->f70;
            local_14a->f00 = (float)arg0;
            local_14a->f04 = (float)arg1;
            local_14a->f08 = 0x3ecd4fdf;
            local_14a->f0C = 0x3f800000;
            local_14a->f10 = -0x7f000001;
            local_14a->f14 = -0x1000000;
            local_14a->f18 = *(int *)&local_4i;
            local_14a->f1C = *(int *)&local_8h;
            local_18p = (S_006DB381_m18 *)((int)D_00DB2F7C->f70 + 32);
            local_18p->f00 = (float)arg0;
            local_18p->f04 = (float)arg1 + 64.0f;
            local_18p->f08 = 0x3ecd4fdf;
            local_18p->f0C = 0x3f800000;
            local_18p->f10 = -0x7f000001;
            local_18p->f14 = -0x1000000;
            local_18p->f18 = *(int *)&local_4i;
            local_18p->f1C = local_8h + local_10n;
            local_1Cf = (S_006DB381_m1C *)((int)D_00DB2F7C->f70 + 64);
            local_1Cf->f00 = (float)arg0 + 64.0f;
            local_1Cf->f04 = (float)arg1;
            local_1Cf->f08 = 0x3ecd4fdf;
            local_1Cf->f0C = 0x3f800000;
            local_1Cf->f10 = -0x7f000001;
            local_1Cf->f14 = -0x1000000;
            local_1Cf->f18 = local_4i + local_Cj;
            local_1Cf->f1C = *(int *)&local_8h;
            local_20b = (S_006DB381_m20 *)((int)D_00DB2F7C->f70 + 96);
            local_20b->f00 = (float)arg0 + 64.0f;
            local_20b->f04 = (float)arg1 + 64.0f;
            local_20b->f08 = 0x3ecd4fdf;
            local_20b->f0C = 0x3f800000;
            local_20b->f10 = -0x7f000001;
            local_20b->f14 = -0x1000000;
            local_20b->f18 = local_4i + local_Cj;
            local_20b->f1C = local_8h + local_10n;
            *D_00DB2F7C->f78 = arg4;
            D_00DB2F7C->f7C = (S_00428FFC_mC *)arg4;
        }
    } else if (arg2 > 255 && arg3 < 256) {
        if (func_0066DC3B(1, D_00DB2CCC)) {
            arg2 -= 256;
            local_8h = (float)arg3 * 0.00390625f;
            local_Cj = 1.0f;
            local_10n = 0.25f;
            local_4i = (float)arg2 * 0.015625f;
            local_24e = (S_006DB381_m24 *)D_00DB2CCC->f70;
            local_24e->f00 = (float)arg0;
            local_24e->f04 = (float)arg1;
            local_24e->f08 = 0x3ecd4fdf;
            local_24e->f0C = 0x3f800000;
            local_24e->f10 = -0x7f000001;
            local_24e->f14 = -0x1000000;
            local_24e->f18 = *(int *)&local_4i;
            local_24e->f1C = *(int *)&local_8h;
            local_28 = (S_006DB381_m28 *)((int)D_00DB2CCC->f70 + 32);
            local_28->f00 = (float)arg0;
            local_28->f04 = (float)arg1 + 64.0f;
            local_28->f08 = 0x3ecd4fdf;
            local_28->f0C = 0x3f800000;
            local_28->f10 = -0x7f000001;
            local_28->f14 = -0x1000000;
            local_28->f18 = *(int *)&local_4i;
            local_28->f1C = local_8h + local_10n;
            local_2Cj = (S_006DB381_m2C *)((int)D_00DB2CCC->f70 + 64);
            local_2Cj->f00 = (float)arg0 + 64.0f;
            local_2Cj->f04 = (float)arg1;
            local_2Cj->f08 = 0x3ecd4fdf;
            local_2Cj->f0C = 0x3f800000;
            local_2Cj->f10 = -0x7f000001;
            local_2Cj->f14 = -0x1000000;
            local_2Cj->f18 = local_4i + local_Cj;
            local_2Cj->f1C = *(int *)&local_8h;
            local_30f = (S_006DB381_m30 *)((int)D_00DB2CCC->f70 + 96);
            local_30f->f00 = (float)arg0 + 64.0f;
            local_30f->f04 = (float)arg1 + 64.0f;
            local_30f->f08 = 0x3ecd4fdf;
            local_30f->f0C = 0x3f800000;
            local_30f->f10 = -0x7f000001;
            local_30f->f14 = -0x1000000;
            local_30f->f18 = local_4i + local_Cj;
            local_30f->f1C = local_8h + local_10n;
            *D_00DB2CCC->f78 = arg4;
            D_00DB2CCC->f7C = (S_00428FFC_mC *)arg4;
        }
    } else {
        if (func_0066DC3B(1, D_00DB2CC0)) {
            arg3 -= 256;
            local_4i = (float)arg2 * 0.00390625f;
            local_Cj = 0.25f;
            local_10n = 1.0f;
            local_8h = (float)arg3 * 0.015625f;
            local_34i = (S_006DB381_m34 *)D_00DB2CC0->f70;
            local_34i->f00 = (float)arg0;
            local_34i->f04 = (float)arg1;
            local_34i->f08 = 0x3ecd4fdf;
            local_34i->f0C = 0x3f800000;
            local_34i->f10 = -0x7f000001;
            local_34i->f14 = -0x1000000;
            local_34i->f18 = *(int *)&local_4i;
            local_34i->f1C = *(int *)&local_8h;
            local_38g = (S_006DB381_m38 *)((int)D_00DB2CC0->f70 + 32);
            local_38g->f00 = (float)arg0;
            local_38g->f04 = (float)arg1 + 64.0f;
            local_38g->f08 = 0x3ecd4fdf;
            local_38g->f0C = 0x3f800000;
            local_38g->f10 = -0x7f000001;
            local_38g->f14 = -0x1000000;
            local_38g->f18 = *(int *)&local_4i;
            local_38g->f1C = local_8h + local_10n;
            local_3Cn = (S_006DB381_m3C *)((int)D_00DB2CC0->f70 + 64);
            local_3Cn->f00 = (float)arg0 + 64.0f;
            local_3Cn->f04 = (float)arg1;
            local_3Cn->f08 = 0x3ecd4fdf;
            local_3Cn->f0C = 0x3f800000;
            local_3Cn->f10 = -0x7f000001;
            local_3Cn->f14 = -0x1000000;
            local_3Cn->f18 = local_4i + local_Cj;
            local_3Cn->f1C = *(int *)&local_8h;
            local_40j = (S_006DB381_m40 *)((int)D_00DB2CC0->f70 + 96);
            local_40j->f00 = (float)arg0 + 64.0f;
            local_40j->f04 = (float)arg1 + 64.0f;
            local_40j->f08 = 0x3ecd4fdf;
            local_40j->f0C = 0x3f800000;
            local_40j->f10 = -0x7f000001;
            local_40j->f14 = -0x1000000;
            local_40j->f18 = local_4i + local_Cj;
            local_40j->f1C = local_8h + local_10n;
            *D_00DB2CC0->f78 = arg4;
            D_00DB2CC0->f7C = (S_00428FFC_mC *)arg4;
        }
    }
}

/* @draft 0x006DB98E ff7 func_006DB98E */
void func_006DB98E(void)
{
    int local_4i;

    D_00DB51C4 = 0;
    D_00DB51C8 = 0;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        D_00DB5198[local_4i] = 0;
        D_00DB5050[local_4i] = 0;
        D_00DB4EF0[local_4i] = 0;
        D_00DB5160[local_4i] = 0;
        D_00DB5088[local_4i] = 0;
        D_00DB50B8[local_4i] = 0;
        D_00DB5028[local_4i] = 0;
        D_00DB5140[local_4i] = 0;
        D_00DB4F18[local_4i] = 0;
        D_00DB5078[local_4i] = 0;
        D_00DB51E8[local_4i] = 0;
        D_00DB5200[local_4i] = 0;
        D_00DB5040[local_4i] = 0;
        D_00DB5218[local_4i] = 0;
        D_00DB5230[local_4i] = 0;
    }
    D_00DB51CC = 0;
    D_00910028 = 4;
    D_00DB51D0 = 0;
    D_00DB5158 = 0;
    D_00DB520C = 0;
    D_00DB5154 = 0;
    D_00DB51C0 = 0;
    D_00DB4EEB = 0;
    D_00DB4EEA = D_00DB4EEB;
    D_00DB4EE9 = D_00DB4EEA;
    D_00DB4EE8[0] = D_00DB4EE9;
    D_00DB50E1 = 0;
    D_00DB50E0 = D_00DB50E1;
    D_00DB5194 = 0;
    D_00DB5188 = 0;
    D_00DB51E0 = 0;
    D_00DB51DC = D_00DB51E0;
    D_00DB51D8[0] = D_00DB51DC;
    D_00DB5210 = 0;
    D_00DB4EAC = 0;
}
