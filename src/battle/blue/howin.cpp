#include "game.h"

/* @draft 0x005A0D30 ff7 func_005A0D30 */
void func_005A0D30(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC714C) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008BF788;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("BLUE/HOWIN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC714C, local_18e);
    }
}

/* @draft 0x005A0DC0 ff7 func_005A0DC0 */
void func_005A0DC0(int arg0, int arg1)
{
    int local_10i;
    int local_Cd;
    S_005A0DC0_m8 *local_8e;
    int local_4i;

    func_005A0D30();
    local_Cd = func_005BFDEF(arg0);
    D_00BC7148 = local_Cd - 1 ? 3 : 6;
    D_00BC7144 = arg0;
    if (arg0 & 1 << arg1) {
        local_10i = arg1;
    } else {
        local_Cd = (local_Cd - 1) / 2;
        for (local_4i = 0; local_4i < 10; local_4i++) {
            if (arg0 & 1 << local_4i) {
                if (!local_Cd) {
                    local_10i = local_4i;
                    break;
                }
                local_Cd--;
            }
        }
    }
    local_8e = (S_005A0DC0_m8 *)(func_005BEBC0((int)func_005A0ED9) * 32 + (int)&D_00BECDC8[0].f00);
    local_8e->f04 = local_10i;
    func_005D2D70(local_10i, D_00BD2828[local_10i].f2B, (P_00BADF18 *)((int)local_8e + 8));
    local_8e->f0A = 0;
    func_005BFF63(32, func_005C00A2(arg0), 129);
}

/* @draft 0x005A0ED9 ff7 func_005A0ED9 */
void func_005A0ED9(void)
{
    S_005A0ED9_m14 *local_14i;
    P_00A21A58 *local_10d;
    int local_Cf;
    int unused_8m;
    S_005A0ED9_m4 *local_4i;

    local_4i = (S_005A0ED9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10d = func_00660AC0(0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 10) {
            D_00BC7152 = rand() & 0xfff;
            for (local_Cf = 0; local_Cf < D_00BC7148; local_Cf++) {
                local_14i = (S_005A0ED9_m14 *)(func_005BEBC0((int)func_005A105D) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_14i + 8) = *(Block8 *)((char *)local_4i + 8);
                local_14i->f1A = rand() % 0xc00 + 0x400;
                *(Block8 *)((char *)local_14i + 16) = *(Block8 *)D_00BC7150;
                local_14i->f18 = (rand() % 600 + 200) * 16;
                local_14i->f1C = rand() % 100 - 50;
                D_00BC7152 += 0x1000 / D_00BC7148;
            }
        } else {
            for (local_Cf = 0; local_Cf < 10; local_Cf++) {
                if (D_00BC7144 & 1 << local_Cf) {
                    func_005C00C8(local_Cf);
                }
            }
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005A105D ff7 func_005A105D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005A105D(void)
{
    S_005D2B8F_C *local_24k;
    P_00BADF18 *local_20i;
    S_005A105D_m1C *local_1Cj;
    s16 local_18e[2];
    u8 local_14b[4];
    u8 local_10[4];
    s16 local_Ci[2];
    P_00824EA0 *local_8h;
    int local_4i;

    local_1Cj = (S_005A105D_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e[0] = 0xffc0;
    local_18e[1] = 0xffc0;
    local_14b[0] = 0;
    local_14b[1] = 0;
    local_14b[2] = 127;
    local_14b[3] = 127;
    local_10[0] = 128;
    local_10[1] = 128;
    local_10[2] = 128;
    local_10[3] = 46;
    local_Ci[0] = 172;
    local_Ci[1] = 0x3ff0;
    memset((char *)(int)&local_8h, 0, 4);
    local_8h = func_00688945(0, D_00BC714C);
    local_20i = (P_00BADF18 *)func_00660AC0(0);
    local_24k = (S_005D2B8F_C *)((int)local_20i + 8);
    local_4i = local_1Cj->f02;
    if (local_4i < 13) {
        local_10[2] = 128;
        local_10[1] = local_10[2];
        local_10[0] = local_10[1];
    } else {
        local_4i -= 13;
        if (local_4i < 4) {
            local_10[2] = local_4i * -128 / 4 + 128;
            local_10[1] = local_10[2];
            local_10[0] = local_10[1];
        } else {
            local_1Cj->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_1Cj + 8), local_1Cj->f1A, 0);
    D_00BC7140 = func_005D2532((S_005D2532_8 *)(int)local_18e, D_00BD27D8 + 112, 12, D_00BC7140);
    if (!D_00DB2454) {
        local_1Cj->f02++;
        local_20i->f00 = local_1Cj->f18;
        local_20i->f02 = 0;
        local_20i->f04 = 0;
        func_00662598((P_009E5084 *)((int)local_1Cj + 16), local_24k);
        func_006617FF(local_24k, (P_009E5084 *)local_20i, local_20i);
        local_1Cj->f08 += local_20i->f00 >> 4;
        local_1Cj->f0A += local_20i->f02 >> 4;
        local_1Cj->f0C += local_20i->f04 >> 4;
        local_1Cj->f18 -= local_1Cj->f18 * 512 >> 12;
        local_1Cj->f14 += (-0x400 - local_1Cj->f14) * 512 >> 12;
        local_1Cj->f10 += local_1Cj->f1C;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
