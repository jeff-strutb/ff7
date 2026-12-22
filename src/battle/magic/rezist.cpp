#include "game.h"

/* @draft 0x005A1290 ff7 func_005A1290 */
void func_005A1290(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC7164) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_008BF7D0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("MAGIC/REZIST", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC7164, local_18e);
    }
}

/* @draft 0x005A1320 ff7 func_005A1320 */
void func_005A1320(int arg0, int arg1)
{
    func_005A1290();
    D_00BC715C = func_005BFDEF(arg0);
    D_00BC7160 = D_00BC715C - 1 ? 3 : 6;
    func_005BFCAE(arg0, arg1, D_00BC715C <= 3 ? 0 : 10, (int)func_005A13A2);
    if (D_00BC715C <= 3) {
        func_005BFF63(32, func_005C00A2(arg0), 128);
    }
}

/* @draft 0x005A13A2 ff7 func_005A13A2 */
void func_005A13A2(int arg0)
{
    S_005A13A2_m4 *local_4i;

    local_4i = (S_005A13A2_m4 *)(func_005BEBC0((int)func_005A1425) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_4i + 8));
    local_4i->f0A = 0;
    if (D_00BC715C > 3) {
        func_005BFF63(32, func_005C0035((P_009E5084 *)((int)local_4i + 8)), 128);
    }
}

/* @draft 0x005A1425 ff7 func_005A1425 */
void func_005A1425(void)
{
    S_005A1425_m10 *local_10i;
    P_00A21A58 *local_Cd;
    int local_8e;
    S_005A1425_m4 *local_4i;

    local_4i = (S_005A1425_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cd = func_00660AC0(0);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 < 10) {
            D_00BC716A = rand() & 0xfff;
            for (local_8e = 0; local_8e < D_00BC7160; local_8e++) {
                local_10i = (S_005A1425_m10 *)(func_005BEBC0((int)func_005A157A) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_10i + 8) = *(Block8 *)((char *)local_4i + 8);
                local_10i->f1A = rand() % 768 + 256;
                *(Block8 *)((char *)local_10i + 16) = *(Block8 *)D_00BC7168;
                local_10i->f18 = (rand() % 400 + 100) * 16;
                local_10i->f1C = rand() % 100 - 50;
                D_00BC716A += 0x1000 / D_00BC7160;
            }
        } else {
            func_005C00C8(local_4i->f04);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x005A157A ff7 func_005A157A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_005A157A(void)
{
    S_005D2B8F_C *local_24k;
    P_00BADF18 *local_20i;
    S_005A157A_m1C *local_1Cj;
    s16 local_18e[2];
    u8 local_14b[4];
    u8 local_10[4];
    s16 local_Ci[2];
    P_00824EA0 *local_8h;
    int local_4i;

    local_1Cj = (S_005A157A_m1C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e[0] = 0xff80;
    local_18e[1] = 0xff80;
    local_14b[0] = 0;
    local_14b[1] = 0;
    local_14b[2] = 255;
    local_14b[3] = 255;
    local_10[0] = 128;
    local_10[1] = 128;
    local_10[2] = 128;
    local_10[3] = 46;
    local_Ci[0] = 172;
    local_Ci[1] = 0x3ff0;
    memset((char *)(int)&local_8h, 0, 4);
    local_8h = func_00688945(0, D_00BC7164);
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
    D_00BEC990 = func_005D2532((S_005D2532_8 *)(int)local_18e, D_00BD27D8 + 112, 12, D_00BEC990);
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
        local_1Cj->f18 -= local_1Cj->f18 * 768 >> 12;
        local_1Cj->f14 += (-0x400 - local_1Cj->f14) * 768 >> 12;
        local_1Cj->f10 += local_1Cj->f1C;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
