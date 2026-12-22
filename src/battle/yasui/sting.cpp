#include "game.h"

/* @draft 0x0044A480 ff7 func_0044A480 */
void func_0044A480(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_009E5004) {
        local_E4o = 1;
        local_4i = (S_00428FFC_mC *)D_007D8918;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("weapon/weapon1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_009E5004, local_18e);
    }
}

/* @draft 0x0044A510 ff7 func_0044A510 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0044A510(int arg0, int arg1)
{
    memcpy(D_007CE6B8, D_007D6288, 0x268c);
    D_009E5034 = 0;
    D_009E5032 = D_009E5034;
    D_009E5030 = D_009E5032;
    D_009E5038 = 0;
    D_009E503C = 0;
    D_009E5040 = 0;
    D_009E5044 = 0;
    D_009E5048 = 0;
    D_009E504C = 0;
    memset((char *)&D_009E5008, 0, 30);
    D_009E502C = 0;
    D_009E502A = D_009E502C;
    D_009E5028 = D_009E502A;
    func_0044A689(arg0, arg1);
    D_009E4FCC = func_0044E8E2();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0044A5D6 ff7 func_0044A5D6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0044A5D6(int arg0, int arg1)
{
    D_009E5034 = 0;
    D_009E5032 = D_009E5034;
    D_009E5030 = D_009E5032;
    D_009E5038 = 0;
    D_009E503C = 0;
    D_009E5040 = 0;
    D_009E5044 = 0;
    D_009E5048 = 0;
    D_009E504C = 0;
    memset((char *)&D_009E5008, 0, 30);
    D_009E502C = 0;
    D_009E502A = D_009E502C;
    D_009E5028 = D_009E502A;
    func_0044E4A8(arg0, arg1);
    D_009E4FCC = func_0044E8E2();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0044A689 ff7 func_0044A689 */
void func_0044A689(int arg0, int arg1)
{
    int unused_4m;

    D_00BEC990 = (S_0044246C_m50 *)func_00666D07();
    func_0044A480();
    func_00662598((P_009E5084 *)&D_009E5028, (S_005D2B8F_C *)&D_009E5008);
    if (rand() & 0x100) {
        func_0044A702((int)D_007D8938, (int)&D_009E5008, arg1);
    } else {
        func_0044A702((int)D_007D8938, (int)&D_009E5008, arg1);
    }
    func_005BEBC0((int)func_0044B8E5);
    D_00BEC99C = 1;
}

/* @draft 0x0044A702 ff7 func_0044A702 */
void func_0044A702(int arg0, int arg1, int arg2)
{
    S_0044A702_m4 *local_4i;

    local_4i = (S_0044A702_m4 *)(func_005BEBC0((int)func_0044A742) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x0044A742 ff7 func_0044A742 */
void func_0044A742(void)
{
    s16 local_130n;
    int unused_12Cn[66];
    int local_24f;
    S_0044A742_m20 *local_20g;
    int unused_1Cb;
    P_009E5084 *local_18b;
    int local_14p;
    int local_10a;
    S_0044A742_mC *local_Cj;
    S_0044A742_m8 *local_8h;
    int local_4i;

    local_Cj = (S_0044A742_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18b = (P_009E5084 *)func_00660AC0(0);
    local_20g = (S_0044A742_m20 *)((int)local_18b + 8);
    local_8h = (S_0044A742_m8 *)((int)local_20g + 8);
    local_24f = (int)local_8h + 16;
    if (!D_00DB2454) {
        if (!local_Cj->f02) {
            D_009E4FDA = 0;
            D_009E4FA2 = 0;
            D_009E4FE4 = 0xffff;
            D_009E4FAC = 0xffff;
            local_Cj->f02 = 1;
        }
        while (!D_009E4FDA || !D_009E4FA2) {
            local_130n = *local_Cj->f0C;
            local_Cj->f0C++;
            if (local_130n & 0x40) {
                D_009E4FD0 = (P_009E4FD0 *)&D_009E4FD8;
                D_009E4FD4 = (P_009E4FD4 *)&D_009E4FA0;
            } else {
                D_009E4FD0 = (P_009E4FD0 *)&D_009E4FA0;
                D_009E4FD4 = (P_009E4FD4 *)&D_009E4FD8;
            }
            D_009E4FD0->f00 = local_130n & ~0xc0;
            switch ((u32)D_009E4FD0->f00) {
            case 0:
                D_009E4FD0->f02 = func_0044B6F4((int *)((int)local_Cj + 12));
                break;
            case 1:
                D_009E4FD0->f10 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_009E4FD0->f12 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_009E4FD0->f14 = *local_Cj->f0C;
                local_Cj->f0C++;
                break;
            case 2:
                D_009E4FD0->f02 = func_0044B6F4((int *)((int)local_Cj + 12));
                D_009E4FD0->f20 = (*local_Cj->f0C - D_009E4FD0->f10) / D_009E4FD0->f02;
                local_Cj->f0C++;
                D_009E4FD0->f22 = (*local_Cj->f0C - D_009E4FD0->f12) / D_009E4FD0->f02;
                local_Cj->f0C++;
                D_009E4FD0->f24 = (*local_Cj->f0C - D_009E4FD0->f14) / D_009E4FD0->f02;
                local_Cj->f0C++;
                break;
            case 3:
                local_18b->f00 = D_009E4FD4->f10 - D_009E4FD0->f10;
                local_18b->f02 = D_009E4FD4->f12 - D_009E4FD0->f12;
                local_18b->f04 = D_009E4FD4->f14 - D_009E4FD0->f14;
                D_009E4FD0->f04 = func_006631F6(local_18b->f00 * local_18b->f00 + local_18b->f02 * local_18b->f02 + local_18b->f04 * local_18b->f04);
                *(Block8 *)((char *)D_009E4FD0 + 24) = *(Block8 *)((char *)D_009E4FD0 + 16);
                D_009E4FD0->f02 = func_0044B6F4((int *)((int)local_Cj + 12));
                local_18b->f00 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18b->f02 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18b->f04 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_009E4FD0->f20 = (local_18b->f00 - D_009E4FD0->f10) / D_009E4FD0->f02;
                D_009E4FD0->f22 = (local_18b->f02 - D_009E4FD0->f12) / D_009E4FD0->f02;
                D_009E4FD0->f24 = (local_18b->f04 - D_009E4FD0->f14) / D_009E4FD0->f02;
                switch (D_009E4FD4->f00) {
                case 2:
                    local_20g->f00 = D_009E4FD4->f10 + D_009E4FD4->f20 * D_009E4FD0->f02;
                    local_20g->f02 = D_009E4FD4->f12 + D_009E4FD4->f22 * D_009E4FD0->f02;
                    local_20g->f04 = D_009E4FD4->f14 + D_009E4FD4->f24 * D_009E4FD0->f02;
                    break;
                default:
                    local_20g->f00 = D_009E4FD4->f10;
                    local_20g->f02 = D_009E4FD4->f12;
                    local_20g->f04 = D_009E4FD4->f14;
                }
                local_18b->f00 -= local_20g->f00;
                local_18b->f02 -= local_20g->f02;
                local_18b->f04 -= local_20g->f04;
                D_009E4FD0->f08 = (func_006631F6(local_18b->f00 * local_18b->f00 + local_18b->f02 * local_18b->f02 + local_18b->f04 * local_18b->f04) - D_009E4FD0->f04) / D_009E4FD0->f02;
                break;
            case 4:
                D_009E4FD0->f02 = func_0044B6F4((int *)((int)local_Cj + 12));
                local_18b->f00 = *local_Cj->f0C - D_009E4FD0->f10;
                local_Cj->f0C++;
                local_18b->f02 = *local_Cj->f0C - D_009E4FD0->f12;
                local_Cj->f0C++;
                local_18b->f04 = *local_Cj->f0C - D_009E4FD0->f14;
                local_Cj->f0C++;
                D_009E4FD0->f18 = (local_18b->f00 - D_009E4FD0->f20 * D_009E4FD0->f02) * 2 / (D_009E4FD0->f02 * D_009E4FD0->f02);
                D_009E4FD0->f1A = (local_18b->f02 - D_009E4FD0->f22 * D_009E4FD0->f02) * 2 / (D_009E4FD0->f02 * D_009E4FD0->f02);
                D_009E4FD0->f1C = (local_18b->f04 - D_009E4FD0->f24 * D_009E4FD0->f02) * 2 / (D_009E4FD0->f02 * D_009E4FD0->f02);
                break;
            case 5:
                D_009E4FD0->f02 = func_0044B6F4((int *)((int)local_Cj + 12));
                D_009E4FD0->f28 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_009E4FD0->f04 = 0;
                D_009E4FD0->f08 = 0x1000 / D_009E4FD0->f02;
                D_009E4FD0->f18 = D_009E4FD0->f10;
                D_009E4FD0->f1A = D_009E4FD0->f12;
                D_009E4FD0->f1C = D_009E4FD0->f14;
                D_009E4FD0->f20 = *local_Cj->f0C - D_009E4FD0->f10;
                local_Cj->f0C++;
                D_009E4FD0->f22 = *local_Cj->f0C - D_009E4FD0->f12;
                local_Cj->f0C++;
                D_009E4FD0->f24 = *local_Cj->f0C - D_009E4FD0->f14;
                local_Cj->f0C++;
                break;
            case 6:
                if (!(D_009E4FD0->f0C = *local_Cj->f0C++)) {
                    D_009E4FD0->f0C = local_Cj->f14;
                }
                D_009E4FD0->f0E = *local_Cj->f0C;
                local_Cj->f0C++;
                func_0044B81A(D_009E4FD0->f0C, D_009E4FD0->f0E, (S_0044B81A_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                D_009E4FD0->f10 -= local_18b->f00;
                D_009E4FD0->f12 -= local_18b->f02;
                D_009E4FD0->f14 -= local_18b->f04;
                break;
            case 7:
                func_0044B81A(D_009E4FD0->f0C, D_009E4FD0->f0E, (S_0044B81A_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                D_009E4FD0->f10 += local_18b->f00;
                D_009E4FD0->f12 += local_18b->f02;
                D_009E4FD0->f14 += local_18b->f04;
                D_009E4FD0->f0C = 0xffff;
                break;
            case 9:
                D_009E4FD0->f02 = func_0044B6F4((int *)((int)local_Cj + 12));
                break;
            case 8:
                D_00BF762C = *local_Cj->f0C;
                local_Cj->f0C++;
                break;
            default:
                local_Cj->f00 = 0xffff;
                return;
            }
        }
        D_009E4FD0 = (P_009E4FD0 *)&D_009E4FD8;
        D_009E4FD4 = (P_009E4FD4 *)&D_009E4FA0;
        for (local_14p = 0; local_14p < 2; local_14p++) {
            switch ((u32)D_009E4FD0->f00) {
            case 0:
                break;
            case 4:
                D_009E4FD0->f20 += D_009E4FD0->f18;
                D_009E4FD0->f22 += D_009E4FD0->f1A;
                D_009E4FD0->f24 += D_009E4FD0->f1C;
            case 2:
                D_009E4FD0->f10 += D_009E4FD0->f20;
                D_009E4FD0->f12 += D_009E4FD0->f22;
                D_009E4FD0->f14 += D_009E4FD0->f24;
                break;
            case 3:
                D_009E4FD0->f18 += D_009E4FD0->f20;
                D_009E4FD0->f1A += D_009E4FD0->f22;
                D_009E4FD0->f1C += D_009E4FD0->f24;
                D_009E4FD0->f04 += D_009E4FD0->f08;
                *(int *)local_8h = D_009E4FD4->f10 - D_009E4FD0->f18;
                *(int *)((char *)local_8h + 4) = D_009E4FD4->f12 - D_009E4FD0->f1A;
                *(int *)((char *)local_8h + 8) = D_009E4FD4->f14 - D_009E4FD0->f1C;
                func_00663433((P_00A21A58 *)local_8h, local_18b);
                D_009E4FD0->f10 = D_009E4FD4->f10 - (local_18b->f00 * D_009E4FD0->f04 >> 12);
                D_009E4FD0->f12 = D_009E4FD4->f12 - (local_18b->f02 * D_009E4FD0->f04 >> 12);
                D_009E4FD0->f14 = D_009E4FD4->f14 - (local_18b->f04 * D_009E4FD0->f04 >> 12);
                break;
            case 5:
                D_009E4FD0->f04 += D_009E4FD0->f08;
                local_4i = D_009E4FD0->f04;
                local_4i = func_0044B72E(local_4i, D_009E4FD0->f28);
                D_009E4FD0->f10 = D_009E4FD0->f18 + (D_009E4FD0->f20 * local_4i >> 12);
                D_009E4FD0->f12 = D_009E4FD0->f1A + (D_009E4FD0->f22 * local_4i >> 12);
                D_009E4FD0->f14 = D_009E4FD0->f1C + (D_009E4FD0->f24 * local_4i >> 12);
            }
            D_009E4FD0->f02--;
            D_009E4FD0 = (P_009E4FD0 *)&D_009E4FA0;
            D_009E4FD4 = (P_009E4FD4 *)&D_009E4FD8;
        }
    }
    if (local_Cj->f10) {
        if (D_009E4FD8 != 9) {
            func_00663133(local_Cj->f10);
            func_006631C7((S_00660E0B_8 *)local_Cj->f10);
            if (D_009E4FE4 == -1) {
                func_0066298C((P_009E5084 *)&D_009E4FE8, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            } else {
                func_0044B81A(D_009E4FE4, D_009E4FE6, (S_0044B81A_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                local_18b->f00 += D_009E4FE8;
                local_18b->f02 += D_009E4FEA;
                local_18b->f04 += D_009E4FEC;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
                func_0066298C(local_18b, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            }
            D_00BE3808 = local_8h->f00;
            D_00BE380A = local_8h->f04;
            D_00BE380C = local_8h->f08;
        }
        if (D_009E4FA0 != 9) {
            if (D_009E4FAC == -1) {
                func_0066298C((P_009E5084 *)&D_009E4FB0, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            } else {
                func_0044B81A(D_009E4FAC, D_009E4FAE, (S_0044B81A_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                local_18b->f00 += D_009E4FB0;
                local_18b->f02 += D_009E4FB2;
                local_18b->f04 += D_009E4FB4;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
                func_0066298C(local_18b, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            }
            D_00BEC850 = local_8h->f00;
            D_00BEC852 = local_8h->f04;
            D_00BEC854 = local_8h->f08;
        }
    } else {
        if (D_009E4FD8 != 9) {
            *(int *)&D_00BE3808 = D_009E4FE8;
            *(int *)&D_00BE380C = D_009E4FEC;
        }
        if (D_009E4FA0 != 9) {
            *(int *)&D_00BEC850 = D_009E4FB0;
            *(int *)&D_00BEC854 = D_009E4FB4;
        }
    }
}

/* @draft 0x0044B6F4 ff7 func_0044B6F4 */
s16 func_0044B6F4(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_009E4F86[-local_4i];
    }
    return local_4i;
}

/* @draft 0x0044B72E ff7 func_0044B72E */
int func_0044B72E(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = arg0;
    if (arg1 > 0) {
        local_8 = arg1 >> 8;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        local_8 = arg1 >> 8;
        arg0 = 0x1000 - arg0;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
    } else {
        return arg0;
    }
    local_8 = (arg1 & 0xff) + 1;
    arg0 = arg0 * local_8 + local_Cb * (256 - local_8) >> 8;
    return arg0;
}

/* @draft 0x0044B81A ff7 func_0044B81A */
void func_0044B81A(int arg0, int arg1, S_0044B81A_10 *arg2, P_00BADF18 *arg3)
{
    int local_20m[8];

    if (arg1 != -1) {
        func_005D2D70(arg0, arg1, arg3);
    } else {
        arg3->f00 = D_00BD2828[arg0].f166;
        arg3->f02 = D_00BD2828[arg0].f168;
        arg3->f04 = D_00BD2828[arg0].f16A;
    }
    arg3->f00 -= arg2->f12;
    arg3->f02 -= arg2->f16;
    arg3->f04 -= arg2->f1A;
    func_00663251((int)arg2, (S_00663133_8 *)(int)local_20m);
    func_006617FF((S_005D2B8F_C *)(int)local_20m, (P_009E5084 *)arg3, arg3);
}

/* @draft 0x0044B8E5 ff7 func_0044B8E5 */
void func_0044B8E5(void)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    S_0044B8E5_mC *local_Cj;
    S_0044B8E5_m8 *local_8h;
    int local_4i;

    local_8h = (S_0044B8E5_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_009E5008, (S_00660E0B_8 *)D_009E4F68);
    if (D_00DB2454) {
        return;
    }
    if (0) {
        local_20g = D_009E5070 % 512;
        D_009E5070++;
        local_24f = 100;
        local_10a = 256;
        local_2C = 256;
        local_18b = 0;
        local_1Ch = 0;
        local_28h = 0;
        local_14p = -1;
        if (func_00429924(D_007D8930)) {
            func_00669D29(local_20g, local_24f, local_10a, local_2C, local_18b, local_1Ch, local_28h, 0x3f800000, local_14p, 0, func_00429924(D_007D8930));
        }
    }
    local_4i = local_8h->f02;
    if (local_4i < 1) {
        if (!local_4i) {
            func_0044BD56();
        }
    } else {
        local_4i--;
        if (local_4i < 10) {
            if (!local_4i) {
                func_0044BBDE(50, 0, 10, 0);
                local_Cj = (S_0044B8E5_mC *)(func_005BEBC0((int)func_0044E343) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cj->f04 = 0x9c4;
                local_Cj->f08 = 0xf254;
                local_Cj = (S_0044B8E5_mC *)(func_005BEBC0((int)func_0044E343) * 32 + (int)&D_00BECDC8[0].f00);
                local_Cj->f04 = 0xf63c;
                local_Cj->f08 = 0xf254;
                func_005BFF63(32, 64, 332);
            }
        } else {
            local_4i -= 10;
            if (local_4i < 28) {
                if (!local_4i) {
                    local_Cj = (S_0044B8E5_mC *)(func_005BEBC0((int)func_0044C035) * 32 + (int)&D_00BECDC8[0].f00);
                    func_0044BBDE(20, 0, 28, 15);
                }
            } else {
                local_4i -= 28;
                if (local_4i < 15) {
                    if (!local_4i) {
                        func_005BFCAE(96, 0, 0, (int)func_0044DB0B);
                        func_005BFF63(32, 64, 338);
                    }
                } else {
                    local_4i -= 15;
                    if (local_4i < 30) {
                    } else {
                        local_8h->f00 = 0xffff;
                        D_00BEC99C = 0;
                        D_00BEE1D8 = 1;
                        if (D_007D892C >= 0) {
                            func_00429868(D_007D892C);
                            D_007D892C = -1;
                        }
                        if (D_007D8930 >= 0) {
                            func_00429868(D_007D8930);
                            D_007D8930 = -1;
                        }
                        func_0065F610((int)D_009E4FCC, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 838);
                        func_0065F610((int)D_009E4F9C, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 839);
                        D_009E4FCC = 0;
                        D_009E4F9C = 0;
                        return;
                    }
                }
            }
        }
    }
    local_8h->f02++;
}

/* @draft 0x0044BBDE ff7 func_0044BBDE */
void func_0044BBDE(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    S_0044BBDE_m4 *local_4i;

    local_4i = (S_0044BBDE_m4 *)(func_005BEBC0((int)func_0044BC2D) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    local_4i->f08 = arg2;
    local_4i->f0A = arg3;
}

/* @draft 0x0044BC2D ff7 func_0044BC2D */
void func_0044BC2D(void)
{
    int local_10i;
    S_0044BC2D_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_0044BC2D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_8e = local_Cd->f02;
        if (local_8e < local_Cd->f06) {
            local_10i = (local_8e << 12) / local_Cd->f06;
            local_4i = local_Cd->f04 * local_10i >> 12;
        } else {
            local_8e -= local_Cd->f06;
            if (local_8e < local_Cd->f08) {
                local_4i = local_Cd->f04;
            } else {
                local_8e -= local_Cd->f08;
                if (local_8e < local_Cd->f0A) {
                    local_10i = (local_8e << 12) / local_Cd->f0A;
                    local_4i = local_Cd->f04 * (0x1000 - local_10i) >> 12;
                } else {
                    local_Cd->f00 = 0xffff;
                    D_00BEE208 = 0;
                    return;
                }
            }
        }
        D_00BEE208 = local_Cd->f02 & 1 ? local_4i : -local_4i;
        local_Cd->f02++;
    }
}

/* @draft 0x0044BD56 ff7 func_0044BD56 */
void func_0044BD56(void)
{
    int local_20m[8];

    if (D_0099E20C != 2) {
        D_007D89F0 = D_0099C3FC;
        D_007D89F2 = D_0099C400;
        D_007D89F4 = 64;
        D_007D89F6 = 128;
    } else {
        D_007D89F0 = D_0099C3FC;
        D_007D89F2 = D_0099C400;
        D_007D89F4 = 128;
        D_007D89F6 = 255;
    }
    D_007D89E0 = D_009E5008;
    D_007D89D0 = D_007D89E0;
    if (*(s16 *)&D_009E502A) {
        D_007D89EA = D_009E5022;
    } else {
        D_007D89EA = -D_009E5022;
    }
    func_00661945((S_005D2B8F_C *)D_007D89B0, (char *)&D_007D89D0, (S_00660E0B_8 *)(int)local_20m);
    func_0044BE2D((S_00663133_8 *)(int)local_20m, (S_0044BE2D_C *)&D_007D89F0);
}

/* @draft 0x0044BE2D ff7 func_0044BE2D */
void func_0044BE2D(S_00663133_8 *arg0, S_0044BE2D_C *arg1)
{
    S_00428FFC_mC *local_8a;
    S_004A9F41_m10 *local_4i;

    func_00663133(arg0);
    func_006631C7((S_00660E0B_8 *)arg0);
    if (D_0099F688 && *(int *)D_0099F688) {
        local_8a = (S_00428FFC_mC *)*(int *)D_0099F688;
        local_4i = func_0042989E();
        if (local_4i) {
            local_4i->f00 = 1;
            local_4i->f04 = func_005E37AE(1, local_8a);
            func_006612A9(arg0, (S_006612A9_C *)((int)local_4i + 136));
            local_4i->fC8 = 0;
            local_4i->fCC = 4;
            local_4i->fD0 = 1;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_007D892C = local_4i->f114;
        }
        local_4i = func_0042989E();
        if (local_4i) {
            local_4i->f00 = 1;
            local_4i->f04 = func_005E37AE(1, local_8a);
            func_006612A9(arg0, (S_006612A9_C *)((int)local_4i + 136));
            local_4i->fC8 = 0;
            local_4i->fCC = 12;
            local_4i->fD0 = 1;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_007D8930 = local_4i->f114;
        }
    }
}

/* @draft 0x0044C035 ff7 func_0044C035 */
void func_0044C035(void)
{
    s16 local_30k;
    s16 local_2Cl[2];
    int unused_28a;
    s16 local_24d;
    int local_20e[2];
    int local_18c[2];
    int local_10a;
    S_0044C035_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_Ci = (S_0044C035_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        local_8h = local_Ci->f02;
        if (local_8h < 28) {
            local_10a = (local_8h << 12) / 28;
            local_4i = local_8h % 4;
            if (!local_4i) {
                func_0044D5FE((int *)D_007CE6B8, (S_0044D69B_C *)D_007D8A24[local_8h / 4], (S_0044D5FE_10 *)D_009E44C0);
            }
            func_0044D69B((int *)D_007CE6B8, (S_0044D69B_C *)D_007D8A24[local_8h / 4], (S_0044D69B_10 *)D_009E44C0, (local_4i + 1 << 12) / 4);
            D_007D8A1A = 0x1000 - local_10a;
            func_0044D75B();
        } else {
            local_8h -= 28;
            if (local_8h < 45) {
                D_007D8A1A = 0;
            } else {
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        local_Ci->f02++;
    }
    func_00662E1F(128, 128, 128);
    D_009E5032 = 128;
    func_00662598((P_009E5084 *)&D_009E5030, (S_005D2B8F_C *)(int)&local_30k);
    func_00662E50((S_005D2B8F_C *)(int)&local_30k, (P_00A97BB4 *)D_007D8A40);
    *(int *)((char *)local_20e + 2) = -1000;
    *(int *)((char *)local_20e + 6) = 0;
    *(int *)((char *)local_18c + 2) = 0;
    func_00661945((S_005D2B8F_C *)D_009E4F68, (char *)(int)&local_30k, (S_00660E0B_8 *)(int)&local_30k);
    local_30k = -local_30k;
    local_2Cl[1] = -local_2Cl[1];
    local_24d = -local_24d;
    func_00663133((S_00663133_8 *)(int)&local_30k);
    func_006631C7((S_00660E0B_8 *)(int)&local_30k);
    D_007D8A14 |= 1;
    func_00666D40();
    func_00666D6A(9, 4, func_00429924(D_007D892C));
    func_00666D6A(9, 1, func_00429924(D_007D892C));
    func_00666D6A(11, 4, func_00429924(D_007D8930));
    func_00666D6A(11, 1, func_00429924(D_007D8930));
    D_00BEC990 = func_0044C3A9((S_0044C3A9_8 *)D_007D8A10, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    D_009E5032 = 0xff80;
    func_00662598((P_009E5084 *)&D_009E5030, (S_005D2B8F_C *)(int)&local_30k);
    func_00662E50((S_005D2B8F_C *)(int)&local_30k, (P_00A97BB4 *)D_007D8A40);
    *(int *)((char *)local_20e + 2) = 1000;
    *(int *)((char *)local_20e + 6) = 0;
    *(int *)((char *)local_18c + 2) = 0;
    func_00661945((S_005D2B8F_C *)D_009E4F68, (char *)(int)&local_30k, (S_00660E0B_8 *)(int)&local_30k);
    func_00663133((S_00663133_8 *)(int)&local_30k);
    func_006631C7((S_00660E0B_8 *)(int)&local_30k);
    D_007D8A14 &= ~0x1;
    func_00666D40();
    func_00666D6A(9, 4, func_00429924(D_007D892C));
    func_00666D6A(9, 1, func_00429924(D_007D892C));
    func_00666D6A(11, 4, func_00429924(D_007D8930));
    func_00666D6A(11, 1, func_00429924(D_007D8930));
    D_00BEC990 = func_0044CC8B((S_0044CC8B_8 *)D_007D8A10, D_00BD27D8 + 112, 12, (int)D_00BEC990);
}

/* @draft 0x0044C3A9 ff7 func_0044C3A9 */
S_0044246C_m50 *func_0044C3A9(S_0044C3A9_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_0044C3A9_m48 *local_48j;
    int unused_44c;
    S_0044C3A9_m40 *local_40i;
    int local_3Ci;
    S_0044C3A9_m38 *local_38f;
    S_0044C3A9_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_0044C3A9_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_0044C3A9_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_0044C3A9_m40 *)func_00666D07();
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 2;
    local_10o = local_38f->f00 & 0x19f | arg0->f0C;
    *(int *)&local_38f += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + *(s16 *)((char *)local_38f + 16));
        local_Ck = (P_00A488B4 *)(local_14n + *(s16 *)((char *)local_38f + 18));
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f14);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch > 0) {
                local_40i->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_4Cl);
                *(int *)((char *)local_40i + 12) = local_38f->f08;
                *(s16 *)((char *)local_40i + 20) = local_38f->f0C;
                *(s16 *)((char *)local_40i + 28) = *(s16 *)((char *)local_38f + 14);
                local_40i->f16 = local_10o;
                if (D_0099E20C != 2) {
                    local_40i->f0C >>= 1;
                    local_40i->f0D >>= 1;
                    local_40i->f14 >>= 1;
                    local_40i->f15 >>= 1;
                    local_40i->f1C >>= 1;
                    local_40i->f1D >>= 1;
                }
                if (arg0->f04 & 0x80) {
                    local_24c[0] = local_38f->f06 & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_40i + 4));
                        *(u8 *)((char *)local_40i + 7) = 36;
                    } else {
                        local_40i->f04 = local_24c[0];
                    }
                } else {
                    local_40i->f04 = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_40i + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40i);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_48j = (S_0044C3A9_m48 *)local_40i;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_48j->f00 = 0x9000000;
                *(int *)((char *)local_48j + 12) = local_38f->f08;
                *(s16 *)((char *)local_48j + 20) = local_38f->f0C;
                *(s16 *)((char *)local_48j + 28) = *(s16 *)((char *)local_38f + 14);
                *(s16 *)((char *)local_48j + 36) = local_38f->f10;
                local_48j->f16 = local_10o;
                if (D_0099E20C != 2) {
                    local_48j->f0C >>= 1;
                    local_48j->f0D >>= 1;
                    local_48j->f14 >>= 1;
                    local_48j->f15 >>= 1;
                    local_48j->f1C >>= 1;
                    local_48j->f1D >>= 1;
                    local_48j->f24 >>= 1;
                    local_48j->f25 >>= 1;
                }
                if (arg0->f04 & 0x80) {
                    local_24c[0] = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_48j + 4));
                        *(u8 *)((char *)local_48j + 7) = 44;
                    } else {
                        local_48j->f04 = local_24c[0];
                    }
                } else {
                    local_24c[0] = arg0->f0A & 0xff;
                    local_48j->f04 = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_48j + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_48j);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28b = (S_0044C3A9_m28 *)local_48j;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                local_28b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_4Cl);
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_28b + 4), (P_00A76A28 *)((int)local_28b + 12), (P_00A76A28 *)((int)local_28b + 20));
                } else {
                    local_28b->f04 = local_38f->f08;
                    local_28b->f0C = local_38f->f0C;
                    local_28b->f14 = local_38f->f10;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_28b + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_28b);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_34 = (S_0044C3A9_m34 *)local_28b;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f1C);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_34->f00 = 0x8000000;
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_34 + 4), (P_00A76A28 *)((int)local_34 + 12), (P_00A76A28 *)((int)local_34 + 20));
                    func_0066BCF7((S_0066BCF7_8 *)((int)local_38f + 20), arg0->f0A, (P_00A76A28 *)((int)local_34 + 28));
                } else {
                    local_34->f04 = local_38f->f08;
                    local_34->f0C = local_38f->f0C;
                    local_34->f14 = local_38f->f10;
                    local_34->f1C = *(int *)((char *)local_38f + 20);
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_34 + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_34);
            }
        }
        *(int *)&local_38f += 24;
    }
    return (S_0044246C_m50 *)local_34;
}

/* @draft 0x0044CC8B ff7 func_0044CC8B */
S_0044246C_m50 *func_0044CC8B(S_0044CC8B_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_0044CC8B_m48 *local_48j;
    int unused_44c;
    S_0044CC8B_m40 *local_40i;
    int local_3Ci;
    S_0044CC8B_m38 *local_38f;
    S_0044CC8B_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_0044CC8B_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_0044CC8B_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_0044CC8B_m40 *)func_00666D07();
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 2;
    local_10o = local_38f->f00 & 0x19f | arg0->f0C;
    *(int *)&local_38f += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + *(s16 *)((char *)local_38f + 16));
        local_Ck = (P_00A488B4 *)(local_14n + *(s16 *)((char *)local_38f + 18));
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f14);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch > 0) {
                local_40i->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_4Cl);
                *(int *)((char *)local_40i + 12) = local_38f->f08;
                *(s16 *)((char *)local_40i + 20) = local_38f->f0C;
                *(s16 *)((char *)local_40i + 28) = *(s16 *)((char *)local_38f + 14);
                local_40i->f16 = local_10o;
                local_40i->f0D = 254 - local_40i->f0D;
                local_40i->f15 = 254 - local_40i->f15;
                local_40i->f1D = 254 - local_40i->f1D;
                if (D_0099E20C != 2) {
                    local_40i->f0C >>= 1;
                    local_40i->f0D >>= 1;
                    local_40i->f14 >>= 1;
                    local_40i->f15 >>= 1;
                    local_40i->f1C >>= 1;
                    local_40i->f1D >>= 1;
                }
                if (arg0->f04 & 0x80) {
                    local_24c[0] = local_38f->f06 & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_40i + 4));
                        *(u8 *)((char *)local_40i + 7) = 36;
                    } else {
                        local_40i->f04 = local_24c[0];
                    }
                } else {
                    local_40i->f04 = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_40i + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40i);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_48j = (S_0044CC8B_m48 *)local_40i;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_48j->f00 = 0x9000000;
                *(int *)((char *)local_48j + 12) = local_38f->f08;
                *(s16 *)((char *)local_48j + 20) = local_38f->f0C;
                *(s16 *)((char *)local_48j + 28) = *(s16 *)((char *)local_38f + 14);
                *(s16 *)((char *)local_48j + 36) = local_38f->f10;
                local_48j->f16 = local_10o;
                local_48j->f0D = 254 - local_48j->f0D;
                local_48j->f15 = 254 - local_48j->f15;
                local_48j->f1D = 254 - local_48j->f1D;
                local_48j->f25 = 254 - local_48j->f25;
                if (D_0099E20C != 2) {
                    local_48j->f0C >>= 1;
                    local_48j->f0D >>= 1;
                    local_48j->f14 >>= 1;
                    local_48j->f15 >>= 1;
                    local_48j->f1C >>= 1;
                    local_48j->f1D >>= 1;
                    local_48j->f24 >>= 1;
                    local_48j->f25 >>= 1;
                }
                if (arg0->f04 & 0x80) {
                    local_24c[0] = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_48j + 4));
                        *(u8 *)((char *)local_48j + 7) = 44;
                    } else {
                        local_48j->f04 = local_24c[0];
                    }
                } else {
                    local_24c[0] = arg0->f0A & 0xff;
                    local_48j->f04 = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_48j + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_48j);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28b = (S_0044CC8B_m28 *)local_48j;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                local_28b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_4Cl);
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_28b + 4), (P_00A76A28 *)((int)local_28b + 12), (P_00A76A28 *)((int)local_28b + 20));
                } else {
                    local_28b->f04 = local_38f->f08;
                    local_28b->f0C = local_38f->f0C;
                    local_28b->f14 = local_38f->f10;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_28b + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_28b);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_34 = (S_0044CC8B_m34 *)local_28b;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f1C);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_34->f00 = 0x8000000;
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_34 + 4), (P_00A76A28 *)((int)local_34 + 12), (P_00A76A28 *)((int)local_34 + 20));
                    func_0066BCF7((S_0066BCF7_8 *)((int)local_38f + 20), arg0->f0A, (P_00A76A28 *)((int)local_34 + 28));
                } else {
                    local_34->f04 = local_38f->f08;
                    local_34->f0C = local_38f->f0C;
                    local_34->f14 = local_38f->f10;
                    local_34->f1C = *(int *)((char *)local_38f + 20);
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_34 + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_34);
            }
        }
        *(int *)&local_38f += 24;
    }
    return (S_0044246C_m50 *)local_34;
}

/* @draft 0x0044D5FE ff7 func_0044D5FE */
void func_0044D5FE(int *arg0, S_0044D69B_C *arg1, S_0044D5FE_10 *arg2)
{
    int local_Cb;
    int local_8;
    S_0044D5FE_m4 *local_4i;

    local_8 = *arg0 / 8;
    local_4i = (S_0044D5FE_m4 *)((int)arg0 + 4);
    for (local_Cb = 0; local_Cb < local_8; local_Cb++) {
        arg2->f00 = local_4i->f00 - arg1->f00;
        arg2->f02 = local_4i->f02 - arg1->f02;
        arg2->f04 = local_4i->f04 - arg1->f04;
        local_4i++;
        arg1++;
        arg2++;
    }
}

/* @draft 0x0044D69B ff7 func_0044D69B */
void func_0044D69B(int *arg0, S_0044D69B_C *arg1, S_0044D69B_10 *arg2, int arg3)
{
    int local_Cb;
    int local_8;
    S_0044D69B_m4 *local_4i;

    local_8 = *arg0 / 8;
    local_4i = (S_0044D69B_m4 *)((int)arg0 + 4);
    arg3 = 0x1000 - arg3;
    for (local_Cb = 0; local_Cb < local_8; local_Cb++) {
        local_4i->f00 = arg1->f00 + (arg2->f00 * arg3 >> 12);
        local_4i->f02 = arg1->f02 + (arg2->f02 * arg3 >> 12);
        local_4i->f04 = arg1->f04 + (arg2->f04 * arg3 >> 12);
        local_4i++;
        arg1++;
        arg2++;
    }
}

/* @draft 0x0044D75B ff7 func_0044D75B */
void func_0044D75B(void)
{
    int local_4Cm;
    int local_48g;
    int local_44h[4];
    int local_34f[2];
    int local_2Cj[2];
    s16 local_24d;
    s16 local_20e;
    s16 local_1Cf;
    int unused_18l;
    int local_14a;
    S_0044D75B_m10 *local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_4i = (int)D_007CE6BC;
    func_0066239E((P_00B3F1F0 *)D_007D89F8, (S_00663133_8 *)(int)local_44h);
    func_00662E50((S_005D2B8F_C *)(int)local_44h, (P_00A97BB4 *)D_007D8A00);
    *(int *)((char *)local_34f + 2) = 1000;
    *(int *)((char *)local_34f + 6) = 0;
    *(int *)((char *)local_2Cj + 2) = 0;
    func_00663133((S_00663133_8 *)(int)local_44h);
    func_006631C7((S_00660E0B_8 *)(int)local_44h);
    D_009E5038 += 768;
    while (D_009E5038 >= 256) {
        local_48g = rand() % 341;
        for (local_Cj = 0; local_Cj < 341; local_Cj++) {
            local_14a = (local_48g + local_Cj) % 341;
            local_14a = (local_48g + local_Cj) % 341;
            if (D_009E44C2[local_14a].f00 > 0) {
                local_10n = (S_0044D75B_m10 *)(func_005BEBC0((int)func_0044D913) * 32 + (int)&D_00BECDC8[0].f00);
                func_0066298C((P_009E5084 *)(local_14a * 8 + local_4i), (P_00A21A58 *)(int)&local_24d, (int *)(int)&local_8h);
                local_10n->f04 = local_24d;
                local_10n->f06 = local_20e;
                local_10n->f08 = local_1Cf;
                if (D_009E503C) {
                    local_10n->f04 = -local_10n->f04;
                }
                D_009E503C ^= 1;
                if (0) {
                    local_4Cm = 0x2000;
                } else {
                    local_4Cm = rand() % 0x800 + 0x1800;
                }
                local_10n->f0C = local_4Cm;
                break;
            }
        }
        D_009E5038 -= 256;
    }
}

/* @draft 0x0044D913 ff7 func_0044D913 */
void func_0044D913(void)
{
    S_0044D913_m4 *local_4i;

    local_4i = (S_0044D913_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D89A0 = func_00688985(0, D_009E5004);
    D_007D89A4 = func_00688945(0, D_009E5004);
    func_0044D9BB((P_009E5084 *)((int)local_4i + 4), local_4i->f02, local_4i->f0C);
    if (!D_00DB2454 && D_007D89A0) {
        local_4i->f02++;
        if (local_4i->f02 == D_007D89A0->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0044D9BB ff7 func_0044D9BB */
void func_0044D9BB(P_009E5084 *arg0, int arg1, int arg2)
{
    D_007D8990 = func_00688985(0, D_009E5004);
    D_007D8994 = func_00688945(0, D_009E5004);
    func_0044DA30(arg0, arg2, -1000);
    D_007D899C = arg1;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007D8990, D_00BD27D8 + 112, 12, D_00BEC990);
}

/* @draft 0x0044DA30 ff7 func_0044DA30 */
int func_0044DA30(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_009E5060 = arg1;
    D_009E5058 = D_009E5060;
    D_009E5050 = D_009E5058;
    func_00663133((S_00663133_8 *)D_009E4F68);
    func_006631C7((S_00660E0B_8 *)D_009E4F68);
    func_0066298C(arg0, (P_00A21A58 *)&D_009E5062, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_009E5062, (P_00A21A58 *)(int)&local_14i);
        D_009E5062 += local_14i * arg2 >> 12;
        D_009E5066 += local_10d * arg2 >> 12;
        D_009E506A += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_009E5050);
    func_006631C7((S_00660E0B_8 *)&D_009E5050);
    return (int)&D_009E5050;
}

/* @draft 0x0044DB0B ff7 func_0044DB0B */
void func_0044DB0B(s16 arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_0044DB38) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
}

/* @draft 0x0044DB38 ff7 func_0044DB38 */
void func_0044DB38(void)
{
    S_0044DB38_m4 *local_4i;

    local_4i = (S_0044DB38_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        if (!local_4i->f02) {
            D_00BD2828[local_4i->f00].f168 = 0x1388;
            local_4i->f02++;
            return;
        }
        if (local_4i->f02 < 15) {
            D_00BD2828[local_4i->f00].f168 -= 333;
            if (local_4i->f02 == 14) {
                D_00BD2828[local_4i->f00].f25 &= 0xfb;
                D_00BD2828[local_4i->f00].f168 = 0;
            }
            D_009E5040 += 256;
            D_009E5040 = func_0044E240((S_0044E240_8 *)(local_4i->f00 * 0x1aec + (int)&D_00BD2828[0].f166), D_009E5040);
        } else {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
    D_00BEC990 = func_0044DC97(local_4i->f00, D_00BD27D8 + 112, 12, (S_0044DD8C_m38 *)D_00BEC990);
}

/* @draft 0x0044DC97 ff7 func_0044DC97 */
S_0044246C_m50 *func_0044DC97(int arg0, int arg1, int arg2, S_0044DD8C_m38 *arg3)
{
    S_0044DC97_m38 *local_38g;
    int local_34f[8];
    int local_14d;
    S_00428FFC_mC *local_10c;
    int local_Ch;
    s16 local_8g[2];
    s16 local_4i[2];

    local_38g = (S_0044DC97_m38 *)(arg0 * 0x1aec + (int)&D_00BD2828[0].f00);
    for (local_14d = 0; local_14d < local_38g->f10; local_14d++) {
        if (*(int *)((char *)D_009E4FCC + local_14d * 4)) {
            func_00429328(arg0, local_14d + 1, (S_00663133_8 *)((int)local_38g + local_14d * 52 + 372));
            func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)((int)local_38g + local_14d * 52 + 372), (S_00663133_8 *)(int)local_34f);
            local_10c = (S_00428FFC_mC *)*(int *)((char *)D_009E4FCC + local_14d * 4);
            local_Ch = 128;
            local_8g[0] = 0;
            local_8g[1] = 0;
            local_4i[0] = 32;
            local_4i[1] = local_38g->f16;
            arg3 = func_0044DD8C((S_0044DD8C_8 *)(int)&local_10c, arg1, arg2, (int)arg3, (S_00663133_8 *)(int)local_34f, (S_00663133_8 *)D_00BEE1E0);
        }
    }
    return (S_0044246C_m50 *)arg3;
}

/* @draft 0x0044DD8C ff7 func_0044DD8C */
S_0044DD8C_m38 *func_0044DD8C(S_0044DD8C_8 *arg0, int arg1, int arg2, int arg3, S_00663133_8 *arg4, S_00663133_8 *arg5)
{
    int local_1050i[4];
    int local_1040h[1024];
    int local_40h;
    S_0044DD8C_m3C *local_3Cl;
    S_0044DD8C_m38 *local_38e;
    int local_34g;
    int local_30d;
    S_0044DD8C_m2C *local_2Ch;
    int unused_28m[2];
    S_0044DD8C_m20 *local_20c;
    int local_1Cc;
    P_00A488B4 *local_18a;
    P_009E5084 *local_14n;
    int unused_10i;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_20c = (S_0044DD8C_m20 *)(int)local_1040h;
    local_14n = (P_009E5084 *)((int)arg0->f00 + 4);
    local_3Cl = (S_0044DD8C_m3C *)((int)local_14n + *arg0->f00);
    func_00663133(arg4);
    func_006631C7((S_00660E0B_8 *)arg4);
    for (local_40h = 0; local_40h < *arg0->f00 / 8; local_40h++) {
        func_0066298C(local_14n, (P_00A21A58 *)local_20c, (int *)(int)&local_34g);
        *(s16 *)((char *)local_20c + local_40h * 8 + 16) = local_20c->f00;
        *(s16 *)((char *)local_20c + local_40h * 8 + 18) = local_20c->f04 < 0 ? local_20c->f04 : 0;
        *(s16 *)((char *)local_20c + local_40h * 8 + 20) = local_20c->f08;
        *(int *)&local_14n += 8;
    }
    local_14n = (P_009E5084 *)((int)local_20c + 16);
    *(int *)&local_3Cl += 8;
    func_00663133(arg5);
    func_006631C7((S_00660E0B_8 *)arg5);
    local_1Cc = local_3Cl->f00;
    *(int *)&local_3Cl += 4;
    func_00666D40();
    local_2Ch = (S_0044DD8C_m2C *)func_00666D07();
    local_4i = (P_00A9D7E0 *)((int)local_14n + local_3Cl->f00);
    local_Ck = (P_00A488B4 *)((int)local_14n + local_3Cl->f02);
    local_18a = (P_00A488B4 *)((int)local_14n + local_3Cl->f04);
    for (local_40h = 0; local_40h < local_1Cc; local_40h++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)((int)local_14n + *(s16 *)((char *)local_3Cl + 20));
        local_Ck = (P_00A488B4 *)((int)local_14n + *(s16 *)((char *)local_3Cl + 22));
        local_18a = (P_00A488B4 *)((int)local_14n + local_3Cl->f18);
        func_0066750E((int *)(int)&local_34g);
        if (!(local_34g & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_30d = 1;
            } else {
                func_00667540((int *)(int)&local_30d);
            }
            if (local_30d > 0) {
                local_2Ch->f00 = 0x6000000;
                func_0066752E((int *)(int)local_1050i);
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_3Cl + 8), (S_0066BCF7_8 *)((int)local_3Cl + 12), (S_0066BCF7_8 *)((int)local_3Cl + 16), arg0->f0A, (P_00A76A28 *)((int)local_2Ch + 4), (P_00A76A28 *)((int)local_2Ch + 12), (P_00A76A28 *)((int)local_2Ch + 20));
                } else {
                    local_2Ch->f04 = local_3Cl->f08;
                    local_2Ch->f0C = local_3Cl->f0C;
                    local_2Ch->f14 = local_3Cl->f10;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_2Ch + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_2Ch);
            }
        }
        *(int *)&local_3Cl += 20;
    }
    local_1Cc = local_3Cl->f00;
    *(int *)&local_3Cl += 4;
    local_38e = (S_0044DD8C_m38 *)local_2Ch;
    local_4i = (P_00A9D7E0 *)((int)local_14n + local_3Cl->f00);
    local_Ck = (P_00A488B4 *)((int)local_14n + local_3Cl->f02);
    local_18a = (P_00A488B4 *)((int)local_14n + local_3Cl->f04);
    for (local_40h = 0; local_40h < local_1Cc; local_40h++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)((int)local_14n + local_3Cl->f18);
        local_Ck = (P_00A488B4 *)((int)local_14n + local_3Cl->f1A);
        local_18a = (P_00A488B4 *)((int)local_14n + local_3Cl->f1C);
        func_0066750E((int *)(int)&local_34g);
        if (!(local_34g & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_30d = 1;
            } else {
                func_00667540((int *)(int)&local_30d);
            }
            if (local_30d > 0) {
                func_006674EE((S_006670D7_8 *)((int)local_14n + local_3Cl->f06));
                func_006674FB();
                func_0066752E((int *)(int)local_1050i);
                local_38e->f00 = 0x8000000;
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_3Cl + 8), (S_0066BCF7_8 *)((int)local_3Cl + 12), (S_0066BCF7_8 *)((int)local_3Cl + 16), arg0->f0A, (P_00A76A28 *)((int)local_38e + 4), (P_00A76A28 *)((int)local_38e + 12), (P_00A76A28 *)((int)local_38e + 20));
                    func_0066BCF7((S_0066BCF7_8 *)((int)local_3Cl + 20), arg0->f0A, (P_00A76A28 *)((int)local_38e + 28));
                } else {
                    local_38e->f04 = local_3Cl->f08;
                    local_38e->f0C = local_3Cl->f0C;
                    local_38e->f14 = local_3Cl->f10;
                    local_38e->f1C = local_3Cl->f14;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_38e + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_38e);
            }
        }
        *(int *)&local_3Cl += 24;
    }
    return local_38e;
}

/* @draft 0x0044E240 ff7 func_0044E240 */
int func_0044E240(S_0044E240_8 *arg0, int arg1)
{
    int local_14i;
    int local_10d;
    S_0044E240_mC *local_Cf;
    int local_8f;
    int local_4i;

    while (arg1 >= 256) {
        local_4i = rand() & 0xfff;
        if (0) {
            local_10d = 800;
        } else {
            local_10d = rand() % 500 + 300;
        }
        local_8f = local_10d;
        local_Cf = (S_0044E240_mC *)(func_005BEBC0((int)func_0044D913) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cf->f04 = arg0->f00 + (func_00661FF8(local_4i) * local_8f >> 12);
        local_Cf->f06 = 0;
        local_Cf->f08 = arg0->f04 + (func_00661FBD(local_4i) * local_8f >> 12);
        if (0) {
            local_14i = 0x2000;
        } else {
            local_14i = rand() % 0x800 + 0x1800;
        }
        local_Cf->f0C = local_14i;
        arg1 -= 256;
    }
    return arg1;
}

/* @draft 0x0044E343 ff7 func_0044E343 */
void func_0044E343(void)
{
    int local_18;
    int local_14g;
    S_0044E343_m10 *local_10e;
    S_0044E343_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_0044E343_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    D_009E5048 += 512;
    while (D_009E5048 >= 256) {
        local_4i = rand() & 0xfff;
        if (0) {
            local_14g = 1000;
        } else {
            local_14g = rand() % 500 + 500;
        }
        local_8g = local_14g;
        local_10e = (S_0044E343_m10 *)(func_005BEBC0((int)func_0044D913) * 32 + (int)&D_00BECDC8[0].f00);
        local_10e->f04 = local_Cg->f04 + (func_00661FF8(local_4i) * local_8g >> 12);
        local_10e->f06 = 0;
        local_10e->f08 = local_Cg->f08 + (func_00661FBD(local_4i) * local_8g >> 12);
        if (0) {
            local_18 = 0x2800;
        } else {
            local_18 = rand() % 0x1000 + 0x1800;
        }
        local_10e->f0C = local_18;
        D_009E5048 -= 256;
    }
    local_Cg->f02++;
    if (local_Cg->f02 >= 10) {
        local_Cg->f00 = 0xffff;
    }
}

/* @draft 0x0044E4A8 ff7 func_0044E4A8 */
void func_0044E4A8(int arg0, int arg1)
{
    D_00BEC990 = (S_0044246C_m50 *)func_00666D07();
    func_0044A480();
    func_00662598((P_009E5084 *)&D_009E5028, (S_005D2B8F_C *)&D_009E5008);
    func_005BEBC0((int)func_0044E4DB);
}

/* @draft 0x0044E4DB ff7 func_0044E4DB */
void func_0044E4DB(void)
{
    S_0044E4DB_mC *local_Cb;
    S_0044E4DB_m8 *local_8;
    int unused_4m;

    local_8 = (S_0044E4DB_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_009E5008, (S_00660E0B_8 *)D_009E4F68);
    if (D_00DB2454) {
        return;
    }
    if (!local_8->f02) {
        func_0044BBDE(20, 0, 30, 10);
        local_Cb = (S_0044E4DB_mC *)(func_005BEBC0((int)func_0044E77D) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = 0x9c4;
        local_Cb->f08 = 0xf254;
        local_Cb = (S_0044E4DB_mC *)(func_005BEBC0((int)func_0044E77D) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cb->f04 = 0xf63c;
        local_Cb->f08 = 0xf254;
        func_005BFCAE(96, 0, 0, (int)func_0044E62C);
        func_005BFF63(32, 64, 632);
    }
    if (local_8->f02 >= 46) {
        local_8->f00 = 0xffff;
        func_0065F610((int)D_009E4FCC, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 874);
        func_0065F610((int)D_009E4F9C, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 875);
        D_009E4FCC = 0;
        D_009E4F9C = 0;
    } else {
        local_8->f02++;
    }
}

/* @draft 0x0044E62C ff7 func_0044E62C */
void func_0044E62C(s16 arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_0044E659) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
}

/* @draft 0x0044E659 ff7 func_0044E659 */
void func_0044E659(void)
{
    S_0044E659_m4 *local_4i;

    local_4i = (S_0044E659_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        if (!local_4i->f02) {
            D_00BD2828[local_4i->f00].f25 |= 4;
            local_4i->f02++;
            return;
        }
        if (local_4i->f02 < 30) {
            D_00BD2828[local_4i->f00].f168 += 166;
            D_009E5044 += 256;
            D_009E5044 = func_0044E240((S_0044E240_8 *)(local_4i->f00 * 0x1aec + (int)&D_00BD2828[0].f166), D_009E5044);
        } else {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
    D_00BEC990 = func_0044DC97(local_4i->f00, D_00BD27D8 + 112, 12, (S_0044DD8C_m38 *)D_00BEC990);
}

/* @draft 0x0044E77D ff7 func_0044E77D */
void func_0044E77D(void)
{
    int local_18;
    int local_14g;
    S_0044E77D_m10 *local_10e;
    S_0044E77D_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_0044E77D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    D_009E504C += 256;
    while (D_009E504C >= 256) {
        local_4i = rand() & 0xfff;
        if (0) {
            local_14g = 1000;
        } else {
            local_14g = rand() % 500 + 500;
        }
        local_8g = local_14g;
        local_10e = (S_0044E77D_m10 *)(func_005BEBC0((int)func_0044D913) * 32 + (int)&D_00BECDC8[0].f00);
        local_10e->f04 = local_Cg->f04 + (func_00661FF8(local_4i) * local_8g >> 12);
        local_10e->f06 = 0;
        local_10e->f08 = local_Cg->f08 + (func_00661FBD(local_4i) * local_8g >> 12);
        if (0) {
            local_18 = 0x2800;
        } else {
            local_18 = rand() % 0x1000 + 0x1800;
        }
        local_10e->f0C = local_18;
        D_009E504C -= 256;
    }
    local_Cg->f02++;
    if (local_Cg->f02 >= 40) {
        local_Cg->f00 = 0xffff;
    }
}

/* @draft 0x0044E8E2 ff7 func_0044E8E2 */
S_00428FFC_mC *func_0044E8E2(void)
{
    int unused_360b;
    int *local_35Co;
    int *local_358h;
    int local_354j;
    int local_350g;
    int *local_34Ck;
    int local_348e;
    int unused_344j[50];
    int local_27Ci;
    int local_278c;
    int *local_274d;
    int unused_270[100];
    S_00428FFC_mC *local_E0;
    int local_DCh;
    int *local_D8f;
    int local_D4c;
    S_005F42BB_m4 *local_D0e;
    int local_CCh[51];

    func_005DFD78((int *)(int)local_CCh);
    local_DCh = 1;
    D_009E4F9C = func_0067DF89((int *)(int)&local_D4c, "ENEMY012.DAT");
    if (D_009E4F9C) {
        local_D0e = D_009E4F9C;
        local_D8f = (int *)local_D0e;
        local_278c = *local_D8f;
        local_D8f++;
        local_274d = local_D8f;
        *(int *)&local_D8f += local_278c * 4;
        local_27Ci = 1;
        local_34Ck = (int *)((int)local_D0e + *local_274d * local_27Ci);
        local_358h = local_34Ck;
        local_350g = *local_358h;
        local_358h++;
        if (local_350g > 0) {
            local_E0 = func_0065FA29(local_350g, 4, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 976);
        } else {
            local_E0 = func_0065FA29(local_350g + 1, 4, "C:\\FF7\\src\\battle\\yasui\\sting.cpp", 980);
        }
        if (local_350g > 0) {
            *(int *)&local_358h += 2;
            *(int *)&local_358h += 2;
            local_354j = *local_358h;
            local_358h++;
            local_35Co = local_358h;
            for (local_348e = 0; local_348e < local_350g; local_348e++) {
                *(int *)&local_358h += 2;
                *(int *)&local_358h += 2;
                local_354j = *local_358h;
                local_358h++;
                if (local_354j) {
                    *(int *)((char *)local_E0 + local_348e * 4) = (int)local_34Ck + local_354j;
                }
            }
        } else {
            *(int *)&local_358h += 2;
            *(int *)&local_358h += 2;
            local_354j = *local_358h;
            local_358h++;
            if (local_354j) {
                *(int *)local_E0 = (int)local_34Ck + local_354j;
            }
        }
    }
    func_005DFDC1((int *)(int)local_CCh);
    return local_E0;
}
