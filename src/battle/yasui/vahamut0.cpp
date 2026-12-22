#include "game.h"

/* @draft 0x00483490 ff7 func_00483490 */
void func_00483490(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A97DAC) {
        local_E4o = 34;
        local_4i = (S_00428FFC_mC *)D_007EC278;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/VAHAMUT3", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A97DAC, local_18e);
        func_0073F54D(D_007EC0D8);
    }
}

/* @draft 0x00483531 ff7 func_00483531 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00483531(int arg0, int arg1)
{
    D_00A77320 = 0;
    D_00A97BB0 = 0;
    D_00A97D5C = 0;
    D_00A97B94 = 0;
    D_00A97B92 = D_00A97B94;
    D_00A97B90 = D_00A97B92;
    memset(D_00A76B18, 0, 30);
    memset(D_00A97D70, 0, 30);
    memset(D_00A97C68, 0, 30);
    D_00A97C7A = -40;
    D_00A97C7E = -552;
    D_00A97C82 = 0x1000;
    memset(D_00A97C48, 0, 30);
    D_00A97C5A = -40;
    D_00A97C5E = -552;
    D_00A97C62 = 0x1000;
    memset((char *)&D_00A77350, 0, 30);
    D_00A97C38 = 0xf740;
    D_00A97C3A = 0xec78;
    D_00A97C3C = 360;
    memset((char *)&D_00A97C98, 0, 30);
    D_00A97CCC = 0x400;
    D_00A97CCA = D_00A97CCC;
    D_00A97CC8 = D_00A97CCA;
    D_00A97CC4 = 0x400;
    D_00A97CC2 = D_00A97CC4;
    D_00A97CC0 = D_00A97CC2;
    memset((char *)&D_00A97C00, 0, 30);
    D_00A97C10 = 512;
    D_00A97C08 = D_00A97C10;
    D_00A97C00 = D_00A97C08;
    memset((char *)&D_00A77328, 0, 30);
    func_00483490();
    func_004836D2(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004836D2 ff7 func_004836D2 */
void func_004836D2(int arg0, int arg1)
{
    int unused_Cj;
    int local_8;
    s16 local_4i;

    func_005BFE39(D_00A97C20 = arg0, (S_005BFE39_C *)(int)&local_8);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00A97B92 = 0x800;
    }
    func_00662598((P_009E5084 *)&D_00A97B90, (S_005D2B8F_C *)D_00A76B18);
    D_00A76B32 = local_4i;
    func_005BEBC0((int)func_00484986);
    func_005BEBC0((int)func_0048BB6C);
    if (rand() & 0x100) {
        func_00483796((int)D_007EC520, (int)D_00A76B18, arg1);
    } else {
        func_00483796((int)D_007EC520, (int)D_00A76B18, arg1);
    }
    D_00BEE214 |= 8;
}

/* @draft 0x00483796 ff7 func_00483796 */
void func_00483796(int arg0, int arg1, int arg2)
{
    S_00483796_m4 *local_4i;

    local_4i = (S_00483796_m4 *)(func_005BEBC0((int)func_004837D6) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x004837D6 ff7 func_004837D6 */
void func_004837D6(void)
{
    s16 local_130n;
    int unused_12Cn[66];
    int local_24f;
    S_004837D6_m20 *local_20g;
    int unused_1Cb;
    P_009E5084 *local_18b;
    int local_14p;
    int local_10a;
    S_004837D6_mC *local_Cj;
    S_004837D6_m8 *local_8h;
    int local_4i;

    local_Cj = (S_004837D6_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18b = (P_009E5084 *)func_00660AC0(0);
    local_20g = (S_004837D6_m20 *)((int)local_18b + 8);
    local_8h = (S_004837D6_m8 *)((int)local_20g + 8);
    local_24f = (int)local_8h + 16;
    if (!D_00DB2454) {
        if (!local_Cj->f02) {
            D_00A97D2A = 0;
            D_00A97BC2 = 0;
            D_00A97D34 = 0xffff;
            D_00A97BCC = 0xffff;
            local_Cj->f02 = 1;
        }
        while (!D_00A97D2A || !D_00A97BC2) {
            local_130n = *local_Cj->f0C;
            local_Cj->f0C++;
            if (local_130n & 0x40) {
                D_00A97CBC = (P_00A97CBC *)&D_00A97D28;
                D_00A97CD8 = (P_00A97CD8 *)&D_00A97BC0;
            } else {
                D_00A97CBC = (P_00A97CBC *)&D_00A97BC0;
                D_00A97CD8 = (P_00A97CD8 *)&D_00A97D28;
            }
            D_00A97CBC->f00 = local_130n & ~0xc0;
            switch ((u32)D_00A97CBC->f00) {
            case 0:
                D_00A97CBC->f02 = func_00484795((int *)((int)local_Cj + 12));
                break;
            case 1:
                D_00A97CBC->f10 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A97CBC->f12 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A97CBC->f14 = *local_Cj->f0C;
                local_Cj->f0C++;
                break;
            case 2:
                D_00A97CBC->f02 = func_00484795((int *)((int)local_Cj + 12));
                D_00A97CBC->f20 = (*local_Cj->f0C - D_00A97CBC->f10) / D_00A97CBC->f02;
                local_Cj->f0C++;
                D_00A97CBC->f22 = (*local_Cj->f0C - D_00A97CBC->f12) / D_00A97CBC->f02;
                local_Cj->f0C++;
                D_00A97CBC->f24 = (*local_Cj->f0C - D_00A97CBC->f14) / D_00A97CBC->f02;
                local_Cj->f0C++;
                break;
            case 3:
                local_18b->f00 = D_00A97CD8->f10 - D_00A97CBC->f10;
                local_18b->f02 = D_00A97CD8->f12 - D_00A97CBC->f12;
                local_18b->f04 = D_00A97CD8->f14 - D_00A97CBC->f14;
                D_00A97CBC->f04 = func_006631F6(local_18b->f00 * local_18b->f00 + local_18b->f02 * local_18b->f02 + local_18b->f04 * local_18b->f04);
                *(Block8 *)((char *)D_00A97CBC + 24) = *(Block8 *)((char *)D_00A97CBC + 16);
                D_00A97CBC->f02 = func_00484795((int *)((int)local_Cj + 12));
                local_18b->f00 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18b->f02 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18b->f04 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A97CBC->f20 = (local_18b->f00 - D_00A97CBC->f10) / D_00A97CBC->f02;
                D_00A97CBC->f22 = (local_18b->f02 - D_00A97CBC->f12) / D_00A97CBC->f02;
                D_00A97CBC->f24 = (local_18b->f04 - D_00A97CBC->f14) / D_00A97CBC->f02;
                switch (D_00A97CD8->f00) {
                case 2:
                    local_20g->f00 = D_00A97CD8->f10 + D_00A97CD8->f20 * D_00A97CBC->f02;
                    local_20g->f02 = D_00A97CD8->f12 + D_00A97CD8->f22 * D_00A97CBC->f02;
                    local_20g->f04 = D_00A97CD8->f14 + D_00A97CD8->f24 * D_00A97CBC->f02;
                    break;
                default:
                    local_20g->f00 = D_00A97CD8->f10;
                    local_20g->f02 = D_00A97CD8->f12;
                    local_20g->f04 = D_00A97CD8->f14;
                }
                local_18b->f00 -= local_20g->f00;
                local_18b->f02 -= local_20g->f02;
                local_18b->f04 -= local_20g->f04;
                D_00A97CBC->f08 = (func_006631F6(local_18b->f00 * local_18b->f00 + local_18b->f02 * local_18b->f02 + local_18b->f04 * local_18b->f04) - D_00A97CBC->f04) / D_00A97CBC->f02;
                break;
            case 4:
                D_00A97CBC->f02 = func_00484795((int *)((int)local_Cj + 12));
                local_18b->f00 = *local_Cj->f0C - D_00A97CBC->f10;
                local_Cj->f0C++;
                local_18b->f02 = *local_Cj->f0C - D_00A97CBC->f12;
                local_Cj->f0C++;
                local_18b->f04 = *local_Cj->f0C - D_00A97CBC->f14;
                local_Cj->f0C++;
                D_00A97CBC->f18 = (local_18b->f00 - D_00A97CBC->f20 * D_00A97CBC->f02) * 2 / (D_00A97CBC->f02 * D_00A97CBC->f02);
                D_00A97CBC->f1A = (local_18b->f02 - D_00A97CBC->f22 * D_00A97CBC->f02) * 2 / (D_00A97CBC->f02 * D_00A97CBC->f02);
                D_00A97CBC->f1C = (local_18b->f04 - D_00A97CBC->f24 * D_00A97CBC->f02) * 2 / (D_00A97CBC->f02 * D_00A97CBC->f02);
                break;
            case 5:
                D_00A97CBC->f02 = func_00484795((int *)((int)local_Cj + 12));
                D_00A97CBC->f28 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A97CBC->f04 = 0;
                D_00A97CBC->f08 = 0x1000 / D_00A97CBC->f02;
                D_00A97CBC->f18 = D_00A97CBC->f10;
                D_00A97CBC->f1A = D_00A97CBC->f12;
                D_00A97CBC->f1C = D_00A97CBC->f14;
                D_00A97CBC->f20 = *local_Cj->f0C - D_00A97CBC->f10;
                local_Cj->f0C++;
                D_00A97CBC->f22 = *local_Cj->f0C - D_00A97CBC->f12;
                local_Cj->f0C++;
                D_00A97CBC->f24 = *local_Cj->f0C - D_00A97CBC->f14;
                local_Cj->f0C++;
                break;
            case 6:
                if (!(D_00A97CBC->f0C = *local_Cj->f0C++)) {
                    D_00A97CBC->f0C = local_Cj->f14;
                }
                D_00A97CBC->f0E = *local_Cj->f0C;
                local_Cj->f0C++;
                func_004848BB(D_00A97CBC->f0C, D_00A97CBC->f0E, (S_004848BB_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                D_00A97CBC->f10 -= local_18b->f00;
                D_00A97CBC->f12 -= local_18b->f02;
                D_00A97CBC->f14 -= local_18b->f04;
                break;
            case 7:
                D_00A97CBC->f0C = 0xffff;
                break;
            case 9:
                D_00A97CBC->f02 = func_00484795((int *)((int)local_Cj + 12));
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
        D_00A97CBC = (P_00A97CBC *)&D_00A97D28;
        D_00A97CD8 = (P_00A97CD8 *)&D_00A97BC0;
        for (local_14p = 0; local_14p < 2; local_14p++) {
            switch ((u32)D_00A97CBC->f00) {
            case 0:
                break;
            case 4:
                D_00A97CBC->f20 += D_00A97CBC->f18;
                D_00A97CBC->f22 += D_00A97CBC->f1A;
                D_00A97CBC->f24 += D_00A97CBC->f1C;
            case 2:
                D_00A97CBC->f10 += D_00A97CBC->f20;
                D_00A97CBC->f12 += D_00A97CBC->f22;
                D_00A97CBC->f14 += D_00A97CBC->f24;
                break;
            case 3:
                D_00A97CBC->f18 += D_00A97CBC->f20;
                D_00A97CBC->f1A += D_00A97CBC->f22;
                D_00A97CBC->f1C += D_00A97CBC->f24;
                D_00A97CBC->f04 += D_00A97CBC->f08;
                *(int *)local_8h = D_00A97CD8->f10 - D_00A97CBC->f18;
                *(int *)((char *)local_8h + 4) = D_00A97CD8->f12 - D_00A97CBC->f1A;
                *(int *)((char *)local_8h + 8) = D_00A97CD8->f14 - D_00A97CBC->f1C;
                func_00663433((P_00A21A58 *)local_8h, local_18b);
                D_00A97CBC->f10 = D_00A97CD8->f10 - (local_18b->f00 * D_00A97CBC->f04 >> 12);
                D_00A97CBC->f12 = D_00A97CD8->f12 - (local_18b->f02 * D_00A97CBC->f04 >> 12);
                D_00A97CBC->f14 = D_00A97CD8->f14 - (local_18b->f04 * D_00A97CBC->f04 >> 12);
                break;
            case 5:
                D_00A97CBC->f04 += D_00A97CBC->f08;
                local_4i = D_00A97CBC->f04;
                local_4i = func_004847CF(local_4i, D_00A97CBC->f28);
                D_00A97CBC->f10 = D_00A97CBC->f18 + (D_00A97CBC->f20 * local_4i >> 12);
                D_00A97CBC->f12 = D_00A97CBC->f1A + (D_00A97CBC->f22 * local_4i >> 12);
                D_00A97CBC->f14 = D_00A97CBC->f1C + (D_00A97CBC->f24 * local_4i >> 12);
            }
            D_00A97CBC->f02--;
            D_00A97CBC = (P_00A97CBC *)&D_00A97BC0;
            D_00A97CD8 = (P_00A97CD8 *)&D_00A97D28;
        }
    }
    if (local_Cj->f10) {
        if (D_00A97D28 != 9) {
            func_00663133(local_Cj->f10);
            func_006631C7((S_00660E0B_8 *)local_Cj->f10);
            if (D_00A97D34 == -1) {
                func_0066298C((P_009E5084 *)&D_00A97D38, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00A97D38, (P_00A21A58 *)local_8h);
                if (D_00A97D36 != -1) {
                    func_005D2D70(D_00A97D34, D_00A97D36, (P_00BADF18 *)local_18b);
                } else {
                    local_18b->f00 = D_00BD2828[D_00A97D34].f166;
                    local_18b->f02 = D_00BD2828[D_00A97D34].f168;
                    local_18b->f04 = D_00BD2828[D_00A97D34].f16A;
                }
                D_00BE3808 = *(int *)local_8h + local_18b->f00;
                D_00BE380A = *(int *)((char *)local_8h + 4) + local_18b->f02;
                D_00BE380C = *(int *)((char *)local_8h + 8) + local_18b->f04;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
            }
        }
        if (D_00A97BC0 != 9) {
            if (D_00A97BCC == -1) {
                func_0066298C((P_009E5084 *)&D_00A97BD0, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_004848BB(D_00A97BCC, D_00A97BCE, (S_004848BB_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                local_18b->f00 += D_00A97BD0;
                local_18b->f02 += D_00A97BD2;
                local_18b->f04 += D_00A97BD4;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
                func_0066298C(local_18b, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            }
        }
    } else {
        if (D_00A97D28 != 9) {
            *(int *)&D_00BE3808 = D_00A97D38;
            *(int *)&D_00BE380C = D_00A97D3C;
        }
        if (D_00A97BC0 != 9) {
            *(int *)&D_00BEC850 = D_00A97BD0;
            *(int *)&D_00BEC854 = D_00A97BD4;
        }
    }
}

/* @draft 0x00484795 ff7 func_00484795 */
s16 func_00484795(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00A7736E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x004847CF ff7 func_004847CF */
int func_004847CF(int arg0, int arg1)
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

/* @draft 0x004848BB ff7 func_004848BB */
void func_004848BB(int arg0, int arg1, S_004848BB_10 *arg2, P_00BADF18 *arg3)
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

/* @draft 0x00484986 ff7 func_00484986 */
void func_00484986(void)
{
    int unused_1ACe[50];
    int local_E4p;
    int local_E0n[50];
    S_00484986_m18 *local_18e;
    int unused_14n;
    S_004FAA1C_m14 *local_10;
    int local_Ci;
    S_00484986_m8 *local_8h;
    int local_4i;

    local_8h = (S_00484986_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97CEC & 1)) {
        D_00A97CEC |= 1;
        D_00A97D18 = func_00660AC0(0);
    }
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00A76B18, (S_00660E0B_8 *)D_00A97D70);
    if (D_00DB2454) {
    } else {
        local_4i = local_8h->f02;
        if (local_4i < 5) {
            if (!local_8h->f02) {
                sprintf((int)local_E0n, (int)"%s/SKY_A.LMD", (int)D_0099A0A8);
                D_00A97D9C = func_0067DF89((int *)(int)&local_E4p, (char *)(int)local_E0n);
                sprintf((int)local_E0n, (int)"%s/SKY_C.LMD", (int)D_0099A0A8);
                D_00A97DA0 = func_0067DF89((int *)(int)&local_E4p, (char *)(int)local_E0n);
                sprintf((int)local_E0n, (int)"%s/SKY_B.PLY", (int)D_0099A0A8);
                D_00A97DA4 = func_0067DF89((int *)(int)&local_E4p, (char *)(int)local_E0n);
                sprintf((int)local_E0n, (int)"%s/SKY_D.PLY", (int)D_0099A0A8);
                D_00A97DA8 = func_0067DF89((int *)(int)&local_E4p, (char *)(int)local_E0n);
            }
        } else {
            local_4i -= 5;
            if (local_4i < 30) {
                if (!local_4i) {
                    local_10 = func_005BFA10(7);
                    local_10->f10 = 7;
                }
                if (!local_4i) {
                    func_005BFAB7(25);
                }
                if (local_4i == 29) {
                    D_00BEE214 |= 7;
                    for (local_Ci = 4; local_Ci < 10; local_Ci++) {
                        D_00A97C88[local_Ci] = D_00BD2828[local_Ci].f25;
                        D_00BD2828[local_Ci].f25 |= 2;
                        D_00BD2828[local_Ci].f25 |= 4;
                    }
                }
                if (!local_4i) {
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 30;
                if (local_4i < 20) {
                    if (local_4i == 5) {
                        func_005BFBAC(15);
                    }
                    if (!local_4i) {
                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_00485515) * 32 + (int)&D_00BECDC8[0].f00);
                        local_18e->f08 = 0;
                        local_18e->f06 = 0;
                        local_18e->f04 = 0;
                        local_18e->f10 = 0;
                        local_18e->f0E = 0;
                        local_18e->f0C = 0;
                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048581A) * 32 + (int)&D_00BECDC8[0].f00);
                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048591A) * 32 + (int)&D_00BECDC8[0].f00);
                    }
                } else {
                    local_4i -= 20;
                    if (local_4i < 180) {
                        func_0048B8FD(local_4i);
                    } else {
                        local_4i -= 180;
                        if (local_4i < 30) {
                            if (!local_4i) {
                                local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_00485DDA) * 32 + (int)&D_00BECDC8[0].f00);
                            }
                            if (local_4i == 5) {
                                func_005BFF63(34, 64, 1);
                            }
                        } else {
                            local_4i -= 30;
                            if (local_4i < 15) {
                            } else {
                                local_4i -= 15;
                                if (local_4i < 10) {
                                } else {
                                    local_4i -= 10;
                                    if (local_4i < 15) {
                                    } else {
                                        local_4i -= 15;
                                        if (local_4i < 20) {
                                        } else {
                                            local_4i -= 20;
                                            if (local_4i < 20) {
                                            } else {
                                                local_4i -= 20;
                                                if (local_4i < 20) {
                                                } else {
                                                    local_4i -= 20;
                                                    if (local_4i < 30) {
                                                    } else {
                                                        local_4i -= 30;
                                                        if (local_4i < 30) {
                                                            if (!local_4i) {
                                                                local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048645B) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_004867CC) * 32 + (int)&D_00BECDC8[0].f00);
                                                            }
                                                        } else {
                                                            local_4i -= 30;
                                                            if (local_4i < 15) {
                                                            } else {
                                                                local_4i -= 15;
                                                                if (local_4i < 90) {
                                                                    if (!local_4i) {
                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_004868EC) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_00486B4F) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_00486D88) * 32 + (int)&D_00BECDC8[0].f00);
                                                                    }
                                                                    if (local_4i == 75) {
                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_004871E7) * 32 + (int)&D_00BECDC8[0].f00);
                                                                    }
                                                                    if (!local_4i) {
                                                                        func_005BFF63(34, 64, 2);
                                                                        func_0073BF7B(674, 0);
                                                                        func_0073BF7B(675, 0);
                                                                        func_0073BF7B(676, 0);
                                                                    }
                                                                } else {
                                                                    local_4i -= 90;
                                                                    if (local_4i < 55) {
                                                                        if (local_4i == 15) {
                                                                            local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_004877B2) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        }
                                                                        if (local_4i == 15) {
                                                                            local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048799C) * 32 + (int)&D_00BECDC8[0].f00);
                                                                        }
                                                                        if (local_4i == 35) {
                                                                            local_10 = func_005BFA10(7);
                                                                            local_10->f10 = 8;
                                                                        }
                                                                        if (local_4i == 46) {
                                                                            func_005BFAB7(6);
                                                                        }
                                                                    } else {
                                                                        local_4i -= 55;
                                                                        if (local_4i < 70) {
                                                                            if (!local_4i) {
                                                                                local_10 = func_005BFA10(7);
                                                                                local_10->f10 = 9;
                                                                            }
                                                                            if (!local_4i) {
                                                                                func_005BFBAC(6);
                                                                            }
                                                                            if (!local_4i) {
                                                                                local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_00487BE3) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_00487B42) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_00489C60) * 32 + (int)&D_00BECDC8[0].f00);
                                                                            }
                                                                            if (local_4i == 25) {
                                                                                local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_00489EB5) * 32 + (int)&D_00BECDC8[0].f00);
                                                                            }
                                                                            if (local_4i == 57) {
                                                                                local_10 = func_005BFA10(7);
                                                                                local_10->f10 = 10;
                                                                            }
                                                                            if (local_4i == 10) {
                                                                                func_005BFF63(34, 64, 3);
                                                                                func_0073BF7B(677, 1);
                                                                                func_0073BF7B(678, 1);
                                                                                func_0073BF7B(679, 1);
                                                                            }
                                                                        } else {
                                                                            local_4i -= 70;
                                                                            if (local_4i < 10) {
                                                                                if (!local_4i) {
                                                                                    D_00BEE214 &= 0xf8;
                                                                                    D_00BF757A = 0;
                                                                                    D_00BF7579 = D_00BF757A;
                                                                                    D_00BF7578 = D_00BF7579;
                                                                                    D_00BF757C = 0;
                                                                                    func_005BFBD5(0x1000, 10);
                                                                                }
                                                                                if (!local_4i) {
                                                                                    for (local_Ci = 4; local_Ci < 10; local_Ci++) {
                                                                                        D_00BD2828[local_Ci].f25 = D_00A97C88[local_Ci];
                                                                                    }
                                                                                }
                                                                                if (local_4i == 9) {
                                                                                    D_00BEE214 |= 7;
                                                                                }
                                                                            } else {
                                                                                local_4i -= 10;
                                                                                if (local_4i < 90) {
                                                                                    if (!local_4i) {
                                                                                        D_00A97D1C = (P_00A97D1C *)D_00A77388;
                                                                                        func_00485431();
                                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048B730) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048B230) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                        func_005BEBC0((int)func_00485464);
                                                                                    }
                                                                                    if (local_4i == 1) {
                                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048A8C2) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                    }
                                                                                    if (local_4i == 1) {
                                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048A9D1) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                    }
                                                                                    if (local_4i == 1) {
                                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_00489FE4) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                    }
                                                                                    if (local_4i == 1) {
                                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048ABCE) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                    }
                                                                                    if (local_4i == 1) {
                                                                                        local_18e = (S_00484986_m18 *)(func_005BEBC0((int)func_0048AEB0) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                    }
                                                                                    if (local_4i == 60) {
                                                                                        func_005BFAB7(15);
                                                                                    }
                                                                                    if (!local_4i) {
                                                                                        func_005BFF63(34, 64, 4);
                                                                                        func_0073BF7B(680, 2);
                                                                                        func_0073BF7B(681, 2);
                                                                                        func_0073BF7B(682, 2);
                                                                                    }
                                                                                } else {
                                                                                    func_005BFBAC(15);
                                                                                    D_00BEE214 &= 0xf8;
                                                                                    D_00BF757C = 0;
                                                                                    for (local_Ci = 0; local_Ci < 10; local_Ci++) {
                                                                                        if (D_00A97C20 & 1 << local_Ci) {
                                                                                            func_005C00C8(local_Ci);
                                                                                        }
                                                                                    }
                                                                                    D_00BEE214 = 0;
                                                                                    local_8h->f00 = 0xffff;
                                                                                    if (D_00A97DD0) {
                                                                                        func_0065F610((int)D_00A97DD0, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc20);
                                                                                        D_00A97DD0 = 0;
                                                                                    }
                                                                                    if (D_00A97D9C) {
                                                                                        func_0065F610((int)D_00A97D9C, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc26);
                                                                                        D_00A97D9C = 0;
                                                                                    }
                                                                                    if (D_00A97DA0) {
                                                                                        func_0065F610((int)D_00A97DA0, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc2b);
                                                                                        D_00A97DA0 = 0;
                                                                                    }
                                                                                    if (D_00A97DA4) {
                                                                                        func_0065F610((int)D_00A97DA4, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc30);
                                                                                        D_00A97DA4 = 0;
                                                                                    }
                                                                                    if (D_00A97DA8) {
                                                                                        func_0065F610((int)D_00A97DA8, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0xc35);
                                                                                        D_00A97DA8 = 0;
                                                                                    }
                                                                                    func_0073BF7B(683, 3);
                                                                                    func_0073BF7B(684, 3);
                                                                                    func_0073BF7B(685, 3);
                                                                                    func_0073BF7B(686, 4);
                                                                                    func_0073BF7B(687, 4);
                                                                                    func_0073BF7B(688, 4);
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        local_8h->f02++;
    }
}

/* @draft 0x00485431 ff7 func_00485431 */
void func_00485431(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 500; local_4i++) {
        D_00A76B40[local_4i] = 0;
    }
}

/* @draft 0x00485464 ff7 func_00485464 */
void func_00485464(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 500; local_Cb++) {
        if (D_00A76B40[local_Cb]) {
            ((int (*)(int))D_00A76B40[local_Cb])((int)D_00A97D1C + local_Cb * 32);
            if (D_00A97D1C[local_Cb].f00 == -1) {
                D_00A76B40[local_Cb] = 0;
            } else {
                local_4i++;
            }
        }
    }
    if (!local_4i && D_00BF756C <= 1) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x00485515 ff7 func_00485515 */
void func_00485515(void)
{
    int local_Cb;
    S_00485515_m8 *local_8;
    int local_4i;

    local_8 = (S_00485515_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97BA4 & 1)) {
        D_00A97BA4 |= 1;
        D_00A97BB8 = (P_00A97BB8 *)func_00660AC0(0);
    }
    D_007EC6C8 = func_00688905(4, D_00A97DAC);
    D_007EC6D8 = func_00688905(5, D_00A97DAC);
    local_4i = local_8->f02;
    if (local_4i < 110) {
        D_007EC6E2 = 0;
        D_007EC6D2 = D_007EC6E2;
    } else {
        local_4i -= 110;
        if (local_4i < 90) {
            D_007EC6E2 = 0x1000;
            D_007EC6D2 = D_007EC6E2;
        } else {
            local_4i -= 90;
            if (local_4i < 55) {
                local_Cb = (local_4i << 12) / 55;
                D_007EC6E2 = 0x1000 - local_Cb;
                D_007EC6D2 = D_007EC6E2;
            } else {
                local_4i -= 55;
                if (local_4i < 295) {
                    D_007EC6E2 = 0;
                    D_007EC6D2 = D_007EC6E2;
                } else {
                    local_8->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    func_00662598((P_009E5084 *)((int)local_8 + 4), (S_005D2B8F_C *)((int)D_00A97BB8 + 16));
    D_00A97BB8->f2A = 0;
    D_00A97BB8->f26 = 0;
    D_00A97BB8->f22 = 0;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97BB8 + 16), (P_00A97BB4 *)D_007EC6E8);
    func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)((int)D_00A97BB8 + 16), (S_00660E0B_8 *)((int)D_00A97BB8 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A97BB8 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97BB8 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC6C8, D_00BD27D8 + 0x4060, 0, D_00BEC990);
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00A97BB8 + 16));
    D_00A97BB8->f2A = 0;
    D_00A97BB8->f26 = 0;
    D_00A97BB8->f22 = 0;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97BB8 + 16), (P_00A97BB4 *)D_007EC6F8);
    func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)((int)D_00A97BB8 + 16), (S_00660E0B_8 *)((int)D_00A97BB8 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A97BB8 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97BB8 + 16));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC6D8, D_00BD27D8 + 0x405c, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
        local_8->f06 = local_8->f06;
        local_8->f0E += 0xfffc;
    }
}

/* @draft 0x0048581A ff7 func_0048581A */
void func_0048581A(void)
{
    S_0048581A_m4 *local_4i;

    local_4i = (S_0048581A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97B9C & 1)) {
        D_00A97B9C |= 1;
        D_00A97D68 = func_00660AC0(0);
    }
    D_007EC708 = func_00688905(17, D_00A97DAC);
    func_00661AF5((S_005D2B8F_C *)D_00A97D70, (S_005D2B8F_C *)D_007EC718, (S_00663133_8 *)D_00A97D68);
    func_00662F73((S_005D2B8F_C *)D_00A97D68, (P_00A97BB4 *)D_007EC738);
    func_00663133((S_00663133_8 *)D_00A97D68);
    func_006631C7((S_00660E0B_8 *)D_007EC718);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC708, D_00BD27D8 + 0x406c, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 550) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0048591A ff7 func_0048591A */
void func_0048591A(void)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    S_0048591A_m8 *local_8h;
    int local_4i;

    local_8h = (S_0048591A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_2C = 30;
    local_28h = 31;
    local_24f = 32;
    if (!(D_00A97CF0 & 1)) {
        D_00A97CF0 |= 1;
        D_00A77348 = (P_00A77348 *)func_00660AC0(0);
    }
    D_00A77348->f18 = 0x1000;
    D_00A77348->f1A = 0;
    D_00A77348->f1C = 0;
    D_00A77348->f1E = 0;
    D_00A77348->f20 = D_00A97D78;
    D_00A77348->f22 = -D_00A97D7A;
    D_00A77348->f24 = 0;
    D_00A77348->f26 = D_00A97D7A;
    D_00A77348->f28 = D_00A97D78;
    func_00661BF4((S_005D2B8F_C *)D_00A97D70, (S_00660E0B_8 *)((int)D_00A77348 + 24));
    local_10a = func_00662033(D_00A77348->f28, D_00A77348->f1C);
    local_Cj = local_10a * 0x800 >> 12;
    D_00A77348->f08 = D_00A97D74;
    D_00A77348->f0C = 0;
    D_00A77348->f10 = D_00A97D80;
    D_00A97D14 = func_00663370((P_00A21A58 *)((int)D_00A77348 + 8), (P_00A21A58 *)((int)D_00A77348 + 8));
    local_4i = func_006631F6(D_00A97D14);
    local_10a = func_00662033(D_00A97D7A, local_4i);
    local_20g = local_10a * 0x800 >> 12;
    local_14p = local_Cj & 0xff;
    local_18b = local_20g & 0xff;
    D_007EC748 = -local_14p;
    D_007EC74A = -local_18b;
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(29, D_00A97DAC));
    D_00BEC990 = func_00485D4A((S_00485D4A_8 *)&D_007EC748, 0x3f7ff972, (int)D_00BEC990);
    D_007EC748 += 256;
    D_00BEC990 = func_00485D4A((S_00485D4A_8 *)&D_007EC748, 0x3f7ff972, (int)D_00BEC990);
    D_007EC748 += 256;
    D_00BEC990 = func_00485D4A((S_00485D4A_8 *)&D_007EC748, 0x3f7ff972, (int)D_00BEC990);
    D_007EC74A += 256;
    D_00BEC990 = func_00485D4A((S_00485D4A_8 *)&D_007EC748, 0x3f7ff972, (int)D_00BEC990);
    D_007EC748 -= 256;
    D_00BEC990 = func_00485D4A((S_00485D4A_8 *)&D_007EC748, 0x3f7ff972, (int)D_00BEC990);
    D_007EC748 -= 256;
    D_00BEC990 = func_00485D4A((S_00485D4A_8 *)&D_007EC748, 0x3f7ff972, (int)D_00BEC990);
    for (local_1Ch = 0; local_1Ch < 3; local_1Ch++) {
        local_14p = D_007EC7A0[local_1Ch].f00 - local_Cj;
        local_14p = (local_14p % 768 + 768) % 768 - 128;
        local_18b = D_007EC7A0[local_1Ch].f02 - local_20g;
        local_18b = (local_18b % 768 + 768) % 768 - 128;
        local_14p *= 2;
        local_18b *= 2;
        D_007EC760[local_1Ch].f00 = local_14p;
        D_007EC760[local_1Ch].f02 = local_18b;
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(*(int *)((char *)&local_2C + local_1Ch * 4), D_00A97DAC));
        D_00BEC990 = func_00485D4A((S_00485D4A_8 *)(local_1Ch * 20 + (int)&D_007EC760[0].f00), 0x3f7fbe77, (int)D_00BEC990);
    }
    if (!D_00DB2454) {
        local_8h->f02++;
        if (local_8h->f02 >= 550) {
            local_8h->f00 = 0xffff;
        }
    }
}

/* @draft 0x00485D4A ff7 func_00485D4A */
S_0044246C_m50 *func_00485D4A(S_00485D4A_8 *arg0, int arg1, int arg2)
{
    S_00485D4A_m4 *local_4i;

    local_4i = (S_00485D4A_m4 *)func_00666D07();
    local_4i->f00 = 0x4000000;
    local_4i->f04 = arg0->f0C;
    local_4i->f08 = arg0->f00;
    local_4i->f0C = arg0->f04;
    local_4i->f0D = arg0->f06;
    local_4i->f0E = arg0->f12;
    local_4i->f10 = arg0->f08;
    ((int (*)(int, int))func_006669F7)(arg1, 0x3f800000);
    *(u8 *)((char *)local_4i + 7) |= 2;
    func_00669EEE((S_00669EEE_m64 *)local_4i);
    return (S_0044246C_m50 *)local_4i;
}

/* @draft 0x00485DDA ff7 func_00485DDA */
void func_00485DDA(void)
{
    int local_8a;
    S_00485DDA_m4 *local_4i;

    local_4i = (S_00485DDA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_8a = func_005BEBC0((int)func_00485ECB) * 32 + (int)&D_00BECDC8[0].f00;
            D_00A97BB0++;
        }
        if (local_4i->f02 == 6) {
            local_8a = func_005BEBC0((int)func_004860CF) * 32 + (int)&D_00BECDC8[0].f00;
            D_00A97BB0++;
        }
        if (local_4i->f02 == 23) {
            local_8a = func_005BEBC0((int)func_00486226) * 32 + (int)&D_00BECDC8[0].f00;
            D_00A97BB0++;
        }
        if (D_00A97BB0 >= 3) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x00485ECB ff7 func_00485ECB */
void func_00485ECB(void)
{
    S_00663133_8 *local_10i;
    int local_Cd;
    S_00485ECB_m8 *local_8e;
    int local_4i;

    local_8e = (S_00485ECB_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EC7B0 = func_00688905(6, D_00A97DAC);
    local_10i = func_00486022((P_009E5084 *)D_00A97DB0, 0x2800, 0);
    local_4i = local_8e->f02;
    if (local_4i < 30) {
        local_Cd = (local_4i << 12) / 30;
        local_Cd = func_004847CF(local_Cd, 384);
        local_10i->f12 = local_10i->f12 + (local_Cd * -500 >> 12) + (-400);
        local_10i->f16 = local_10i->f16 + (local_Cd * -700 >> 12) + (-500);
    } else {
        local_4i -= 30;
        if (local_4i < 80) {
            local_10i->f12 -= 900;
            local_10i->f16 -= 0x4b0;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC7B0, D_00BD27D8 + 0x4060, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x00486022 ff7 func_00486022 */
S_00663133_8 *func_00486022(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i[2];
    int local_Cd;
    int unused_8h;
    int local_4i;

    D_00A77360 = arg1;
    D_00A77358 = D_00A77360;
    D_00A77350 = D_00A77358;
    func_00663133((S_00663133_8 *)D_00A97D70);
    func_006631C7((S_00660E0B_8 *)D_00A97D70);
    func_0066298C(arg0, (P_00A21A58 *)D_00A77362, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)D_00A77362, (P_00A21A58 *)(int)local_14i);
        D_00A7736A += local_Cd * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00A77350);
    func_006631C7((S_00660E0B_8 *)&D_00A77350);
    return (S_00663133_8 *)&D_00A77350;
}

/* @draft 0x004860CF ff7 func_004860CF */
void func_004860CF(void)
{
    S_00663133_8 *local_10i;
    int local_Cd;
    S_004860CF_m8 *local_8e;
    int local_4i;

    local_8e = (S_004860CF_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EC7C0 = func_00688905(7, D_00A97DAC);
    local_10i = func_00486022((P_009E5084 *)D_00A97DB8, 0x3000, 0);
    local_4i = local_8e->f02;
    if (local_4i < 60) {
        local_Cd = (local_4i << 12) / 60;
        local_Cd = func_004847CF(local_Cd, 384);
        local_10i->f12 = local_10i->f12 + (local_Cd * -0x4e2 >> 12) + (-0x4b0);
        local_10i->f16 = local_10i->f16 + (local_Cd * -0x5dc >> 12) + (-0xbb8);
    } else {
        local_4i -= 60;
        if (local_4i < 44) {
            local_10i->f12 -= 0x992;
            local_10i->f16 -= 0x1194;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    func_00663133(local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC7C0, D_00BD27D8 + 0x4060, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x00486226 ff7 func_00486226 */
void func_00486226(void)
{
    S_00663133_8 *local_20k;
    int local_1Cl;
    int local_18g;
    int local_14e;
    S_00486226_m10 *local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_10c = (S_00486226_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97D94 & 1)) {
        D_00A97D94 |= 1;
        D_00A97C30 = (S_00660E0B_8 *)func_00660AC0(0);
    }
    local_8g = local_10c->f02;
    if (local_8g < 3) {
        local_1Cl = (local_8g << 12) / 3;
        local_Ch = 0;
    } else {
        local_8g -= 3;
        if (local_8g < 22) {
            local_1Cl = 0x1000;
            local_Ch = (local_8g << 12) / 22;
        } else {
            local_10c->f00 = 0xffff;
            return;
        }
    }
    func_00662E1F(0, 0, 0);
    func_0066BCF7((S_0066BCF7_8 *)D_007EC7F8, local_Ch, (P_00A76A28 *)D_007EC7F0);
    local_20k = func_00486022((P_009E5084 *)D_00A97DC0, 0x2000, -0x1388);
    D_00A97C30->f1A = local_20k->f1A;
    local_4i = func_00661FF8(640);
    local_14e = func_00661FBD(640);
    for (local_18g = 0; local_18g < 5; local_18g++) {
        D_00A97C30->f12 = local_20k->f12 + ((D_007EC7D0[local_18g].f02 * local_4i >> 12) * local_1Cl >> 12) + (-0x6a4);
        D_00A97C30->f16 = local_20k->f16 + ((D_007EC7D0[local_18g].f02 * local_14e >> 12) * local_1Cl >> 12) + (-0x1194);
        func_006631C7(D_00A97C30);
        D_007EC7E8 = func_00688985(D_007EC7FC[D_007EC7D0[local_18g].f00], D_00A97DAC);
        D_007EC7EC = func_00688945(D_007EC7FC[D_007EC7D0[local_18g].f00], D_00A97DAC);
        D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007EC7E8, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    }
    if (!D_00DB2454) {
        local_10c->f02++;
    }
}

/* @draft 0x0048645B ff7 func_0048645B */
void func_0048645B(void)
{
    int local_18;
    S_0048645B_m14 *local_14g;
    int local_10e;
    S_0048645B_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_0048645B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97D54 & 1)) {
        D_00A97D54 |= 1;
        D_00A97BF0 = func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    local_10e = (local_Cg->f02 * 0x800 & 0xff) + 0x800;
    while (local_10e >= 256) {
        local_14g = (S_0048645B_m14 *)(func_005BEBC0((int)func_004865E0) * 32 + (int)&D_00BECDC8[0].f00);
        local_14g->f14 = 0;
        local_14g->f16 = 0;
        local_4i = rand() & 0xfff;
        local_14g->f18 = local_4i;
        if (0) {
            local_18 = 0x7d0;
        } else {
            local_18 = rand() % 600 + 0x578;
        }
        local_8g = local_18;
        local_14g->f0C = local_8g * func_00661FF8(local_4i) >> 12;
        local_14g->f0E = -local_8g * func_00661FBD(local_4i) >> 12;
        local_14g->f10 = 0;
        local_14g->f04 = 0;
        local_14g->f06 = 0xd8f0;
        local_14g->f08 = 0xd8f0;
        local_10e -= 256;
    }
    local_Cg->f02++;
    if (local_Cg->f02 >= 35) {
        local_Cg->f00 = 0xffff;
    }
}

/* @draft 0x004865E0 ff7 func_004865E0 */
void func_004865E0(void)
{
    int local_10i;
    int local_Cd;
    S_004865E0_m8 *local_8e;
    int unused_4m;

    local_8e = (S_004865E0_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97C34 & 1)) {
        D_00A97C34 |= 1;
        D_00A97CDC = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007EC810 = func_00688905(8, D_00A97DAC);
    local_Cd = (local_8e->f02 << 12) / 10;
    local_10i = 0x1000 - func_004847CF(local_Cd, 0) + 767;
    func_00662598((P_009E5084 *)((int)local_8e + 20), (S_005D2B8F_C *)((int)D_00A97CDC + 16));
    D_00A97CDC->f22 = local_8e->f04 + (local_8e->f0C * local_10i >> 12);
    D_00A97CDC->f26 = local_8e->f06 + (local_8e->f0E * local_10i >> 12);
    D_00A97CDC->f2A = local_8e->f08 + (local_8e->f10 * local_10i >> 12);
    D_00A97CDC->f08 = 0x400;
    D_00A97CDC->f00 = 0x400;
    D_00A97CDC->f04 = (0x1000 - local_Cd) * 0x5000 >> 12;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97CDC + 16), D_00A97CDC);
    func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)((int)D_00A97CDC + 16), (S_00660E0B_8 *)((int)D_00A97CDC + 16));
    func_00663133((S_00663133_8 *)((int)D_00A97CDC + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97CDC + 16));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC810, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8e->f02++;
        if (local_8e->f02 >= 10) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004867CC ff7 func_004867CC */
void func_004867CC(void)
{
    int local_10i;
    S_004867CC_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_004867CC_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EC820 = func_00688905(9, D_00A97DAC);
    local_8e = local_Cd->f02;
    if (local_8e < 10) {
        D_007EC82A = 0;
    } else {
        local_8e -= 10;
        if (local_8e < 35) {
            local_10i = (local_8e << 12) / 35;
            D_007EC82A = local_10i;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    local_10i = (local_Cd->f02 << 12) / 45;
    local_10i = func_004847CF(local_10i, 0);
    local_4i = local_10i * 0xa00 >> 12;
    func_00486022((P_009E5084 *)D_007EC830, local_4i, 0);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC820, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x004868EC ff7 func_004868EC */
void func_004868EC(void)
{
    int local_Cb;
    int local_8;
    S_004868EC_m4 *local_4i;

    local_4i = (S_004868EC_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_8 = (local_4i->f02 << 12) / 65;
        D_00A77320 = D_00A77320 + (local_8 * 124 >> 12) + 4;
        while (D_00A77320 >= 256) {
            local_Cb = func_005BEBC0((int)func_004869A5) * 32 + (int)&D_00BECDC8[0].f00;
            D_00A77320 -= 256;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 65) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004869A5 ff7 func_004869A5 */
void func_004869A5(void)
{
    int local_Cb;
    S_004869A5_m8 *local_8;
    int local_4i;

    local_8 = (S_004869A5_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97BA8 & 1)) {
        D_00A97BA8 |= 1;
        D_00A97CE0 = func_00660AC0(0);
    }
    D_007EC838 = func_00688905(10, D_00A97DAC);
    local_4i = local_8->f02;
    if (local_4i < 5) {
        local_Cb = (local_4i << 12) / 5;
        D_007EC842 = 0x1000 - local_Cb;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            D_007EC842 = 0;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    local_Cb = (local_8->f02 << 12) / 10;
    local_Cb = func_004847CF(local_Cb, -767);
    D_007EC858 = (local_Cb * -0x1000 >> 12) + 0x1000;
    D_007EC850 = D_007EC858;
    D_007EC848 = D_007EC850;
    func_00429328(3, 6, (S_00663133_8 *)D_00BD7B98);
    func_00661945((S_005D2B8F_C *)D_00BD7B98, (char *)&D_007EC848, (S_00660E0B_8 *)D_00A97CE0);
    func_00663133((S_00663133_8 *)D_00A97CE0);
    func_006631C7((S_00660E0B_8 *)D_00A97CE0);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC838, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00486B4F ff7 func_00486B4F */
void func_00486B4F(void)
{
    int local_24[4];
    int local_14g;
    int local_10e;
    S_00486B4F_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_00486B4F_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EC868 = func_00688905(11, D_00A97DAC);
    local_8g = local_Cg->f02;
    if (local_8g < 75) {
        local_14g = (local_8g << 12) / 75;
        local_14g = func_004847CF(local_14g, 0);
        local_4i = local_14g * 0x400 >> 12;
    } else {
        local_8g -= 75;
        if (local_8g < 8) {
            local_14g = (local_8g << 12) / 8;
            local_14g = func_004847CF(local_14g, 0x4ff);
            local_4i = (local_14g * 0x1c00 >> 12) + 0x400;
        } else {
            local_8g -= 8;
            if (local_8g < 2) {
                local_14g = (local_8g << 12) / 2;
                local_14g = func_004847CF(local_14g, 511);
                local_4i = (local_14g * -0x1a00 >> 12) + 0x2000;
            } else {
                local_8g -= 2;
                if (local_8g < 5) {
                    local_4i = 0x600;
                } else {
                    local_Cg->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    D_00A77338 = local_4i;
    D_00A77330 = D_00A77338;
    D_00A77328 = D_00A77330;
    func_00429328(3, 6, (S_00663133_8 *)D_00BD7B98);
    func_00663133((S_00663133_8 *)D_00BD7B98);
    func_006631C7((S_00660E0B_8 *)D_00BD7B98);
    func_0066298C((P_009E5084 *)D_007EC878, (P_00A21A58 *)&D_00A7733A, (int *)(int)&local_10e);
    func_00663370((P_00A21A58 *)&D_00A7733A, (P_00A21A58 *)(int)local_24);
    D_00A7733A += 0 * local_4i >> 12;
    D_00A7733E += 0 * local_4i >> 12;
    D_00A77342 += 0 * local_4i >> 12;
    func_00663133((S_00663133_8 *)&D_00A77328);
    func_006631C7((S_00660E0B_8 *)&D_00A77328);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC868, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cg->f02++;
    }
}

/* @draft 0x00486D88 ff7 func_00486D88 */
void func_00486D88(void)
{
    int local_14i;
    int local_10d;
    S_00486D88_mC *local_Cf;
    int local_8f;
    S_00486D88_m4 *local_4i;

    local_4i = (S_00486D88_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8f = (local_4i->f02 * 256 & 0xff) + 256;
    while (local_8f >= 256) {
        local_Cf = (S_00486D88_mC *)(func_005BEBC0((int)func_00486F10) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cf->f00 = local_4i->f02;
        local_Cf->f04 = 0;
        local_Cf->f06 = 150;
        local_Cf->f08 = 0xfd12;
        local_Cf->f0E = 0;
        local_Cf->f0C = 0;
        D_00A97D5C = D_00A97D5C + (rand() & 0x7ff) + 0x400;
        local_Cf->f10 = D_00A97D5C;
        if (0) {
            local_10d = 64;
        } else {
            local_10d = rand() % 32 + 32;
        }
        local_Cf->f1E = local_10d;
        if (rand() & 0x800) {
            local_Cf->f1E = -local_Cf->f1E;
        }
        if (0) {
            local_14i = 0x1000;
        } else {
            local_14i = rand() % 0xa00 + 0x600;
        }
        local_Cf->f1C = local_14i;
        local_8f -= 256;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 63) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00486F10 ff7 func_00486F10 */
void func_00486F10(void)
{
    S_00486F10_m14 *local_14i;
    int local_10d;
    int local_Cf;
    S_00486F10_m8 *local_8f;
    int local_4i;

    local_8f = (S_00486F10_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97D98 & 1)) {
        D_00A97D98 |= 1;
        D_00A97BB4 = (P_00A97BB4 *)func_00660AC0(0);
    }
    local_4i = local_8f->f02;
    if (local_4i < 3) {
        local_Cf = (local_4i << 12) / 3;
        D_00A97BB4->f00 = local_8f->f1C * local_Cf >> 12;
    } else {
        local_4i -= 3;
        if (local_4i < 6) {
            D_00A97BB4->f00 = local_8f->f1C;
        } else {
            local_4i -= 6;
            if (local_4i < 3) {
                local_Cf = (local_4i << 12) / 3;
                D_00A97BB4->f00 = local_8f->f1C * (0x1000 - local_Cf) >> 12;
            } else {
                local_8f->f00 = 0xffff;
                return;
            }
        }
    }
    func_00429328(3, 6, (S_00663133_8 *)D_00BD7B98);
    func_00663133((S_00663133_8 *)D_00BD7B98);
    func_006631C7((S_00660E0B_8 *)D_00BD7B98);
    D_00A97BB4->f34 = func_00662B3D((P_009E5084 *)((int)local_8f + 4), (S_00662B3D_C *)((int)D_00A97BB4 + 46), (int *)((int)D_00A97BB4 + 56), (int *)((int)D_00A97BB4 + 60));
    func_00662598((P_009E5084 *)((int)local_8f + 12), (S_005D2B8F_C *)((int)D_00A97BB4 + 16));
    func_006615B1((int *)((int)D_00A97BB4 + 64), (int *)((int)D_00A97BB4 + 68));
    D_00A97BB4->f22 = D_00A97BB4->f2E - D_00A97BB4->f40;
    D_00A97BB4->f26 = D_00A97BB4->f30 - D_00A97BB4->f44;
    D_00A97BB4->f2A = func_006615D2();
    D_00A97BB4->f08 = 0x1000;
    D_00A97BB4->f04 = 0x1000;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97BB4 + 16), D_00A97BB4);
    func_00663133((S_00663133_8 *)((int)D_00A97BB4 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97BB4 + 16));
    func_00666D40();
    local_14i = func_004871AA();
    local_14i->f04 = 0x32808080;
    local_14i->f0C = (int)D_00802020;
    local_14i->f14 = (int)D_00802020;
    local_10d = D_00A97BB4->f34 >> 2;
    if (local_10d > 0) {
        func_00669EEE((S_00669EEE_m64 *)local_14i);
    }
    if (!D_00DB2454) {
        local_8f->f02++;
        local_8f->f10 += local_8f->f1E;
    }
}

/* @draft 0x004871AA ff7 func_004871AA */
S_00486F10_m14 *func_004871AA(void)
{
    S_00441CD3_m80 *local_10i;
    int unused_Ch;
    int local_8e;
    int local_4i;

    local_10i = func_00666D07();
    func_006678B3((P_00A9D7E0 *)D_007EC880, (P_00A488B4 *)D_007EC888, (P_00A488B4 *)D_007EC890, (int)&local_4i, (int *)(int)&local_8e);
    local_10i->f00 = 0x6000000;
    return (S_00486F10_m14 *)local_10i;
}

/* @draft 0x004871E7 ff7 func_004871E7 */
void func_004871E7(void)
{
    int local_10i;
    int local_Cd;
    S_004871E7_m8 *local_8e;
    int local_4i;

    local_8e = (S_004871E7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A7731C & 1)) {
        D_00A7731C |= 1;
        D_00A97D64 = (P_009E5084 *)func_00660AC0(0);
    }
    D_007EC898 = func_00688905(12, D_00A97DAC);
    D_007EC8A8 = func_00688905(13, D_00A97DAC);
    D_007EC8B8 = func_00688905(16, D_00A97DAC);
    local_4i = local_8e->f02;
    if (local_4i < 30) {
        local_Cd = (local_4i << 12) / 30;
        local_10i = local_Cd * 0x23b5 >> 12;
    } else {
        local_4i -= 30;
        if (local_4i < 40) {
            local_10i = 0x23b5;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    D_007EC8B2 = local_8e->f02 & 1 ? 0 : 128;
    D_007EC8A2 = D_007EC8B2;
    func_00662E1F(0, 0, 0);
    if (local_8e->f02 < 15) {
        func_00662598((P_009E5084 *)D_00A97DC8, (S_005D2B8F_C *)((int)D_00A97D64 + 24));
        D_00A97D64->f2A = 0;
        D_00A97D64->f2E = -50;
        D_00A97D64->f32 = -950;
        D_00A97D64->f0C = 0x900;
        D_00A97D64->f08 = 0x900;
        D_00A97D64->f10 = ((local_10i << 12) / 0x13ef << 12) / 512 * 0xc00 >> 12;
        func_00662E50((S_005D2B8F_C *)((int)D_00A97D64 + 24), (P_00A97BB4 *)((int)D_00A97D64 + 8));
        func_00429328(3, 6, (S_00663133_8 *)D_00BD7B98);
        func_00661945((S_005D2B8F_C *)D_00BD7B98, (char *)((int)D_00A97D64 + 24), (S_00660E0B_8 *)((int)D_00A97D64 + 54));
        func_00663133((S_00663133_8 *)((int)D_00A97D64 + 54));
        func_006631C7((S_00660E0B_8 *)((int)D_00A97D64 + 54));
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC898, D_00BD27D8 + 112, 12, D_00BEC990);
    } else {
        func_00662598((P_009E5084 *)&D_007EC8C8, (S_005D2B8F_C *)((int)D_00A97D64 + 24));
        D_00A97D64->f2A = 0;
        D_00A97D64->f2E = -0x2710;
        D_00A97D64->f32 = -0x2710;
        D_00A97D64->f0C = 384;
        D_00A97D64->f08 = 384;
        D_00A97D64->f10 = (local_10i << 12) / 0x13ef;
        func_00662E50((S_005D2B8F_C *)((int)D_00A97D64 + 24), (P_00A97BB4 *)((int)D_00A97D64 + 8));
        func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)((int)D_00A97D64 + 24), (S_00660E0B_8 *)((int)D_00A97D64 + 54));
        func_00663133((S_00663133_8 *)((int)D_00A97D64 + 54));
        func_006631C7((S_00660E0B_8 *)((int)D_00A97D64 + 54));
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC898, D_00BD27D8 + 112, 12, D_00BEC990);
        if (local_8e->f02 < 30) {
            func_00662598((P_009E5084 *)&D_007EC8C8, (S_005D2B8F_C *)((int)D_00A97D64 + 24));
            D_00A97C1A = -(local_10i - 637);
            func_00661945((S_005D2B8F_C *)((int)D_00A97D64 + 24), (char *)&D_00A97C00, (S_00660E0B_8 *)((int)D_00A97D64 + 54));
            func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)((int)D_00A97D64 + 54), (S_00660E0B_8 *)((int)D_00A97D64 + 54));
            func_00663133((S_00663133_8 *)((int)D_00A97D64 + 54));
            func_006631C7((S_00660E0B_8 *)((int)D_00A97D64 + 54));
            D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC8A8, D_00BD27D8 + 112, 12, D_00BEC990);
        } else {
            local_4i = local_8e->f02 - 30;
            local_Cd = (local_4i << 12) / 40;
            local_Cd = func_004847CF(local_Cd, 767);
            func_00662598((P_009E5084 *)D_00A97DC8, (S_005D2B8F_C *)((int)D_00A97D64 + 54));
            D_00A97D64->f10 = local_Cd * 32 >> 12;
            D_00A97D64->f0C = D_00A97D64->f10;
            D_00A97D64->f08 = D_00A97D64->f0C;
            func_00662E50((S_005D2B8F_C *)((int)D_00A97D64 + 54), (P_00A97BB4 *)((int)D_00A97D64 + 8));
            D_00A97D64->f00 = D_007EC8C8;
            D_00A97D64->f02 = D_007EC8CA;
            D_00A97D64->f04 = 0;
            func_00662598(D_00A97D64, (S_005D2B8F_C *)((int)D_00A97D64 + 24));
            func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)((int)D_00A97D64 + 24), (S_00660E0B_8 *)((int)D_00A97D64 + 24));
            D_00A97D64->f02 = 0;
            D_00A97D64->f00 = 0;
            D_00A97D64->f04 = -local_10i + 300;
            func_00663133((S_00663133_8 *)((int)D_00A97D64 + 24));
            func_006631C7((S_00660E0B_8 *)((int)D_00A97D64 + 24));
            func_0066298C(D_00A97D64, (P_00A21A58 *)((int)D_00A97D64 + 72), (int *)((int)D_00A97D64 + 84));
            func_00663133((S_00663133_8 *)((int)D_00A97D64 + 54));
            func_006631C7((S_00660E0B_8 *)((int)D_00A97D64 + 54));
            D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC8B8, D_00BD27D8 + 112, 12, D_00BEC990);
        }
    }
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x004877B2 ff7 func_004877B2 */
void func_004877B2(void)
{
    int local_Cb;
    S_004877B2_m8 *local_8;
    int local_4i;

    local_8 = (S_004877B2_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97D58 & 1)) {
        D_00A97D58 |= 1;
        D_00A97C2C = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007EC8D0 = func_00688905(14, D_00A97DAC);
    local_4i = local_8->f02;
    if (local_4i < 5) {
        D_007EC8DA = 0;
    } else {
        local_4i -= 5;
        if (local_4i < 25) {
            local_Cb = (local_4i << 12) / 25;
            D_007EC8DA = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    local_Cb = (local_8->f02 << 12) / 30;
    D_00A97C2C->f08 = local_Cb * 0x1800 >> 12;
    D_00A97C2C->f04 = D_00A97C2C->f08;
    D_00A97C2C->f00 = D_00A97C2C->f04;
    func_00662598((P_009E5084 *)D_007EC8E0, (S_005D2B8F_C *)((int)D_00A97C2C + 16));
    D_00A97C2C->f22 = 0;
    D_00A97C2C->f26 = -0xdd0;
    D_00A97C2C->f2A = -0xdd0;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97C2C + 16), D_00A97C2C);
    func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)((int)D_00A97C2C + 16), (S_00660E0B_8 *)((int)D_00A97C2C + 16));
    func_00663133((S_00663133_8 *)((int)D_00A97C2C + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97C2C + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC8D0, D_00BD27D8 + 0x4054, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x0048799C ff7 func_0048799C */
void func_0048799C(void)
{
    int local_Cb;
    S_0048799C_m8 *local_8;
    int unused_4m;

    local_8 = (S_0048799C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A76B38 & 1)) {
        D_00A76B38 |= 1;
        D_00A77310 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007EC8E8 = func_00688905(15, D_00A97DAC);
    local_Cb = (local_8->f02 << 12) / 40;
    D_00A77310->f08 = local_Cb << 13 >> 12;
    D_00A77310->f04 = D_00A77310->f08;
    D_00A77310->f00 = D_00A77310->f04;
    func_00662598((P_009E5084 *)D_007EC8F8, (S_005D2B8F_C *)((int)D_00A77310 + 16));
    D_00A77310->f22 = 0;
    D_00A77310->f26 = -0xdd0;
    D_00A77310->f2A = -0xdd0;
    func_00662E50((S_005D2B8F_C *)((int)D_00A77310 + 16), D_00A77310);
    func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)((int)D_00A77310 + 16), (S_00660E0B_8 *)((int)D_00A77310 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A77310 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A77310 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC8E8, D_00BD27D8 + 0x4058, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
        if (local_8->f02 >= 40) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x00487B42 ff7 func_00487B42 */
void func_00487B42(void)
{
    S_00487B42_m4 *local_4i;

    local_4i = (S_00487B42_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EC908 = D_0099C3FC;
    D_007EC90A = D_0099C400;
    D_007EC90C = D_0099C40C;
    D_007EC90E = D_0099C418;
    func_006669F7(0.9999f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)D_007EC900);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 70) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00487BE3 ff7 func_00487BE3 */
void func_00487BE3(void)
{
    int local_14i;
    int local_10d;
    S_00487BE3_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = (S_00487BE3_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97CE4 & 1)) {
        D_00A97CE4 |= 1;
        D_00A97D20 = func_00660AC0(0);
    }
    if (!local_Cf->f02) {
        D_007EC910 = D_00A97D9C;
        D_007EC920 = D_00A97DA0;
        D_00A97CF8 = D_00A97DA4;
        D_00A77384 = D_00A97DA8;
    }
    local_8f = local_Cf->f02;
    if (local_8f < 40) {
        local_10d = (local_8f << 12) / 40;
        D_00A97C7A = (local_10d * 40 >> 12) - 40;
        D_00A97C7E = (local_10d * -40 >> 12) - 552;
        D_00A97C82 = (0 * local_4i >> 12) + 0x1000;
        D_00A97C5A = (local_10d * 40 >> 12) - 40;
        D_00A97C5E = (local_10d * -40 >> 12) - 552;
        D_00A97C62 = (0 * local_4i >> 12) + 0x1000;
        local_14i = 0;
        local_4i = 0x1000;
    } else {
        local_8f -= 40;
        if (local_8f < 15) {
            if (!local_8f) {
                D_00A97C5A = 0;
                D_00A97C7A = D_00A97C5A;
                D_00A97C5E = -592;
                D_00A97C7E = D_00A97C5E;
                D_00A97C62 = 0x1000;
                D_00A97C82 = D_00A97C62;
            }
            local_10d = (local_8f << 12) / 15;
            local_4i = (local_10d * 0x600 >> 12) + 0x1000;
            local_14i = func_004847CF(local_10d, -752);
            D_00A97CC8 = (local_14i * 0x800 >> 12) + 0x400;
            local_14i = func_004847CF(local_10d, -752);
            D_00A97CC0 = (local_14i * 0x600 >> 12) + 0x400;
            local_14i = func_004847CF(local_10d, 0x3ff);
        } else {
            local_Cf->f00 = 0xffff;
            return;
        }
    }
    D_00A97D20->f08 = local_4i;
    D_00A97D20->f04 = local_4i;
    D_00A97D20->f00 = local_4i;
    func_00662598((P_009E5084 *)&D_00A97CC8, (S_005D2B8F_C *)D_00A97C68);
    func_00662E50((S_005D2B8F_C *)D_00A97C68, (P_00A97BB4 *)D_00A97D20);
    func_00663133((S_00663133_8 *)D_00A97C68);
    func_006631C7((S_00660E0B_8 *)D_00A97C68);
    func_00666D40();
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(23, D_00A97DAC));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(24, D_00A97DAC));
    D_00BEC990 = func_00487FC5((S_00487FC5_8 *)&D_007EC910, D_00BD27D8 + 0x406c, 0, (int)D_00BEC990, D_00A97CF8, local_14i);
    D_00A97D20->f08 = local_4i;
    D_00A97D20->f04 = local_4i;
    D_00A97D20->f00 = local_4i;
    func_00662598((P_009E5084 *)&D_00A97CC0, (S_005D2B8F_C *)D_00A97C48);
    func_00662E50((S_005D2B8F_C *)D_00A97C48, (P_00A97BB4 *)D_00A97D20);
    func_00663133((S_00663133_8 *)D_00A97C48);
    func_006631C7((S_00660E0B_8 *)D_00A97C48);
    func_00666D40();
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(25, D_00A97DAC));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(26, D_00A97DAC));
    D_00BEC990 = func_00488E12((S_00488E12_8 *)&D_007EC920, D_00BD27D8 + 0x406c, 0, (int)D_00BEC990, D_00A77384, local_14i);
    if (!D_00DB2454) {
        local_Cf->f02++;
    }
}

/* @draft 0x00487FC5 ff7 func_00487FC5 */
S_0044246C_m50 *func_00487FC5(S_00487FC5_8 *arg0, int arg1, int arg2, int arg3, S_005F42BB_m4 *arg4, int arg5)
{
    int local_6Cl;
    S_00487FC5_m68 *local_68j;
    int unused_64d;
    S_00487FC5_m60 *local_60g;
    int unused_5Ce[2];
    int local_54h;
    int unused_50a;
    S_00487FC5_m4C *local_4Ch;
    int unused_48p;
    S_00487FC5_m44 *local_44c;
    S_00487FC5_m40 *local_40;
    int local_3Ch;
    int local_38d;
    S_00487FC5_m34 *local_34b;
    S_00487FC5_m30 *local_30c;
    int local_2Cf;
    S_00487FC5_m28 *local_28p;
    S_00487FC5_m24 *local_24a;
    S_00487FC5_m20 *local_20a;
    int local_1Ca;
    S_00487FC5_m18 *local_18n;
    int local_14o;
    s16 local_10l;
    S_00487FC5_mC *local_Ck;
    int unused_8l;
    S_00487FC5_m4 *local_4i;

    if (!(D_00A97BF8 & 1)) {
        D_00A97BF8 |= 1;
        D_00A97BAC = (P_00A9D7E0 *)func_00660AC0(0);
    }
    local_14o = (int)arg0->f00 + 4;
    local_4Ch = (S_00487FC5_m4C *)(local_14o + *arg0->f00);
    local_60g = (S_00487FC5_m60 *)func_00666D07();
    local_1Ca = local_4Ch->f00;
    *(int *)&local_4Ch += 2;
    local_10l = local_4Ch->f00 & 0x19f | arg0->f0C;
    *(int *)&local_4Ch += 2;
    local_4i = (S_00487FC5_m4 *)(local_14o + local_4Ch->f00);
    local_Ck = (S_00487FC5_mC *)(local_14o + local_4Ch->f02);
    local_18n = (S_00487FC5_m18 *)(local_14o + local_4Ch->f04);
    local_20a = (S_00487FC5_m20 *)((int)arg4 + local_4Ch->f00);
    local_28p = (S_00487FC5_m28 *)((int)arg4 + local_4Ch->f02);
    local_30c = (S_00487FC5_m30 *)((int)arg4 + local_4Ch->f04);
    for (local_54h = 0; local_54h < local_1Ca; local_54h++) {
        D_00A97BAC->f00 = local_4i->f00 + (local_20a->f00 * arg5 >> 12);
        D_00A97BAC->f02 = local_4i->f02 + (local_20a->f02 * arg5 >> 12);
        D_00A97BAC->f04 = local_4i->f04 + (local_20a->f04 * arg5 >> 12);
        D_00A97BAC->f08 = local_Ck->f00 + (local_28p->f00 * arg5 >> 12);
        D_00A97BAC->f0A = local_Ck->f02 + (local_28p->f02 * arg5 >> 12);
        D_00A97BAC->f0C = local_Ck->f04 + (local_28p->f04 * arg5 >> 12);
        D_00A97BAC->f10 = local_18n->f00 + (local_30c->f00 * arg5 >> 12);
        D_00A97BAC->f12 = local_18n->f02 + (local_30c->f02 * arg5 >> 12);
        D_00A97BAC->f14 = local_18n->f04 + (local_30c->f04 * arg5 >> 12);
        func_0066749B(D_00A97BAC, (P_00A488B4 *)((int)D_00A97BAC + 8), (P_00A488B4 *)((int)D_00A97BAC + 16));
        func_006674CD();
        local_4i = (S_00487FC5_m4 *)(local_14o + local_4Ch->f10);
        local_Ck = (S_00487FC5_mC *)(local_14o + local_4Ch->f12);
        local_18n = (S_00487FC5_m18 *)(local_14o + local_4Ch->f14);
        local_20a = (S_00487FC5_m20 *)((int)arg4 + local_4Ch->f10);
        local_28p = (S_00487FC5_m28 *)((int)arg4 + local_4Ch->f12);
        local_30c = (S_00487FC5_m30 *)((int)arg4 + local_4Ch->f14);
        func_0066750E((int *)(int)&local_3Ch);
        if (!(local_3Ch & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_38d = 1;
            } else {
                func_00667540((int *)(int)&local_38d);
            }
            if (local_38d > 0) {
                local_60g->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_6Cl);
                local_60g->f0C = local_4Ch->f08;
                local_60g->f14 = local_4Ch->f0C;
                local_60g->f1C = *(s16 *)((char *)local_4Ch + 14);
                local_60g->f16 = local_10l;
                if (arg0->f04 & 0x80) {
                    local_2Cf = local_4Ch->f06 & 0xff;
                    local_2Cf = local_2Cf << 16 | 0x24000000 | local_2Cf * 256 | local_2Cf;
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)&local_2Cf, arg0->f0A, (P_00A76A28 *)((int)local_60g + 4));
                        *(u8 *)((char *)local_60g + 7) = 36;
                    } else {
                        local_60g->f04 = local_2Cf;
                    }
                } else {
                    local_60g->f04 = local_2Cf << 16 | 0x24000000 | local_2Cf * 256 | local_2Cf;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_60g + 7) |= 2;
                }
            }
        }
        *(int *)&local_4Ch += 16;
    }
    local_1Ca = local_4Ch->f00;
    *(int *)&local_4Ch += 4;
    local_68j = (S_00487FC5_m68 *)local_60g;
    local_4i = (S_00487FC5_m4 *)(local_14o + local_4Ch->f00);
    local_Ck = (S_00487FC5_mC *)(local_14o + local_4Ch->f02);
    local_18n = (S_00487FC5_m18 *)(local_14o + local_4Ch->f04);
    local_20a = (S_00487FC5_m20 *)((int)arg4 + local_4Ch->f00);
    local_28p = (S_00487FC5_m28 *)((int)arg4 + local_4Ch->f02);
    local_30c = (S_00487FC5_m30 *)((int)arg4 + local_4Ch->f04);
    for (local_54h = 0; local_54h < local_1Ca; local_54h++) {
        D_00A97BAC->f00 = local_4i->f00 + (local_20a->f00 * arg5 >> 12);
        D_00A97BAC->f02 = local_4i->f02 + (local_20a->f02 * arg5 >> 12);
        D_00A97BAC->f04 = local_4i->f04 + (local_20a->f04 * arg5 >> 12);
        D_00A97BAC->f08 = local_Ck->f00 + (local_28p->f00 * arg5 >> 12);
        D_00A97BAC->f0A = local_Ck->f02 + (local_28p->f02 * arg5 >> 12);
        D_00A97BAC->f0C = local_Ck->f04 + (local_28p->f04 * arg5 >> 12);
        D_00A97BAC->f10 = local_18n->f00 + (local_30c->f00 * arg5 >> 12);
        D_00A97BAC->f12 = local_18n->f02 + (local_30c->f02 * arg5 >> 12);
        D_00A97BAC->f14 = local_18n->f04 + (local_30c->f04 * arg5 >> 12);
        func_0066749B(D_00A97BAC, (P_00A488B4 *)((int)D_00A97BAC + 8), (P_00A488B4 *)((int)D_00A97BAC + 16));
        func_006674CD();
        local_4i = (S_00487FC5_m4 *)(local_14o + local_4Ch->f14);
        local_Ck = (S_00487FC5_mC *)(local_14o + local_4Ch->f16);
        local_18n = (S_00487FC5_m18 *)(local_14o + local_4Ch->f18);
        local_20a = (S_00487FC5_m20 *)((int)arg4 + local_4Ch->f14);
        local_28p = (S_00487FC5_m28 *)((int)arg4 + local_4Ch->f16);
        local_30c = (S_00487FC5_m30 *)((int)arg4 + local_4Ch->f18);
        func_0066750E((int *)(int)&local_3Ch);
        if (!(local_3Ch & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_38d = 1;
            } else {
                func_00667540((int *)(int)&local_38d);
            }
            if (local_38d >= 0) {
                local_24a = (S_00487FC5_m24 *)(local_14o + local_4Ch->f06);
                local_40 = (S_00487FC5_m40 *)((int)arg4 + local_4Ch->f06);
                D_00A97BAC->f18 = local_24a->f00 + (local_40->f00 * arg5 >> 12);
                D_00A97BAC->f1A = local_24a->f02 + (local_40->f02 * arg5 >> 12);
                D_00A97BAC->f1C = local_24a->f04 + (local_40->f04 * arg5 >> 12);
                func_006674EE((S_006670D7_8 *)((int)D_00A97BAC + 24));
                func_006674FB();
                func_0066752E((int *)(int)&local_6Cl);
                local_68j->f00 = 0x9000000;
                if (local_54h < local_1Ca - 22) {
                    local_68j->f0C = local_4Ch->f08;
                    local_68j->f14 = local_4Ch->f0C;
                    local_68j->f1C = *(s16 *)((char *)local_4Ch + 14);
                    local_68j->f24 = local_4Ch->f10;
                }
                local_68j->f16 = local_10l;
                if (arg0->f04 & 0x80) {
                    local_2Cf = local_4Ch->f12 & 0xff;
                    local_2Cf = local_2Cf << 16 | 0x2c000000 | local_2Cf * 256 | local_2Cf;
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)&local_2Cf, arg0->f0A, (P_00A76A28 *)((int)local_68j + 4));
                        *(u8 *)((char *)local_68j + 7) = 44;
                    } else {
                        local_68j->f04 = local_2Cf;
                    }
                } else {
                    local_2Cf = arg0->f0A & 0xff;
                    local_68j->f04 = local_2Cf << 16 | 0x2c000000 | local_2Cf * 256 | local_2Cf;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_68j + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_68j);
            }
        }
        *(int *)&local_4Ch += 20;
    }
    local_1Ca = local_4Ch->f00;
    *(int *)&local_4Ch += 4;
    local_34b = (S_00487FC5_m34 *)local_68j;
    local_4i = (S_00487FC5_m4 *)(local_14o + local_4Ch->f00);
    local_Ck = (S_00487FC5_mC *)(local_14o + local_4Ch->f02);
    local_18n = (S_00487FC5_m18 *)(local_14o + local_4Ch->f04);
    local_20a = (S_00487FC5_m20 *)((int)arg4 + local_4Ch->f00);
    local_28p = (S_00487FC5_m28 *)((int)arg4 + local_4Ch->f02);
    local_30c = (S_00487FC5_m30 *)((int)arg4 + local_4Ch->f04);
    for (local_54h = 0; local_54h < local_1Ca; local_54h++) {
        D_00A97BAC->f00 = local_4i->f00 + (local_20a->f00 * arg5 >> 12);
        D_00A97BAC->f02 = local_4i->f02 + (local_20a->f02 * arg5 >> 12);
        D_00A97BAC->f04 = local_4i->f04 + (local_20a->f04 * arg5 >> 12);
        D_00A97BAC->f08 = local_Ck->f00 + (local_28p->f00 * arg5 >> 12);
        D_00A97BAC->f0A = local_Ck->f02 + (local_28p->f02 * arg5 >> 12);
        D_00A97BAC->f0C = local_Ck->f04 + (local_28p->f04 * arg5 >> 12);
        D_00A97BAC->f10 = local_18n->f00 + (local_30c->f00 * arg5 >> 12);
        D_00A97BAC->f12 = local_18n->f02 + (local_30c->f02 * arg5 >> 12);
        D_00A97BAC->f14 = local_18n->f04 + (local_30c->f04 * arg5 >> 12);
        func_0066749B(D_00A97BAC, (P_00A488B4 *)((int)D_00A97BAC + 8), (P_00A488B4 *)((int)D_00A97BAC + 16));
        func_006674CD();
        local_4i = (S_00487FC5_m4 *)(local_14o + local_4Ch->f14);
        local_Ck = (S_00487FC5_mC *)(local_14o + local_4Ch->f16);
        local_18n = (S_00487FC5_m18 *)(local_14o + local_4Ch->f18);
        local_20a = (S_00487FC5_m20 *)((int)arg4 + local_4Ch->f14);
        local_28p = (S_00487FC5_m28 *)((int)arg4 + local_4Ch->f16);
        local_30c = (S_00487FC5_m30 *)((int)arg4 + local_4Ch->f18);
        func_0066750E((int *)(int)&local_3Ch);
        if (!(local_3Ch & 0x60000)) {
            func_00667540((int *)(int)&local_38d);
            if (local_38d > 0) {
                local_34b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_6Cl);
                local_34b->f04 = local_4Ch->f08;
                local_34b->f0C = local_4Ch->f0C;
                local_34b->f14 = *(int *)((char *)local_4Ch + 16);
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_34b + 7) |= 2;
                }
            }
        }
        *(int *)&local_4Ch += 20;
    }
    local_1Ca = local_4Ch->f00;
    *(int *)&local_4Ch += 4;
    local_44c = (S_00487FC5_m44 *)local_34b;
    local_4i = (S_00487FC5_m4 *)(local_14o + local_4Ch->f00);
    local_Ck = (S_00487FC5_mC *)(local_14o + local_4Ch->f02);
    local_18n = (S_00487FC5_m18 *)(local_14o + local_4Ch->f04);
    local_20a = (S_00487FC5_m20 *)((int)arg4 + local_4Ch->f00);
    local_28p = (S_00487FC5_m28 *)((int)arg4 + local_4Ch->f02);
    local_30c = (S_00487FC5_m30 *)((int)arg4 + local_4Ch->f04);
    for (local_54h = 0; local_54h < local_1Ca; local_54h++) {
        D_00A97BAC->f00 = local_4i->f00 + (local_20a->f00 * arg5 >> 12);
        D_00A97BAC->f02 = local_4i->f02 + (local_20a->f02 * arg5 >> 12);
        D_00A97BAC->f04 = local_4i->f04 + (local_20a->f04 * arg5 >> 12);
        D_00A97BAC->f08 = local_Ck->f00 + (local_28p->f00 * arg5 >> 12);
        D_00A97BAC->f0A = local_Ck->f02 + (local_28p->f02 * arg5 >> 12);
        D_00A97BAC->f0C = local_Ck->f04 + (local_28p->f04 * arg5 >> 12);
        D_00A97BAC->f10 = local_18n->f00 + (local_30c->f00 * arg5 >> 12);
        D_00A97BAC->f12 = local_18n->f02 + (local_30c->f02 * arg5 >> 12);
        D_00A97BAC->f14 = local_18n->f04 + (local_30c->f04 * arg5 >> 12);
        func_0066749B(D_00A97BAC, (P_00A488B4 *)((int)D_00A97BAC + 8), (P_00A488B4 *)((int)D_00A97BAC + 16));
        func_006674CD();
        local_4i = (S_00487FC5_m4 *)(local_14o + local_4Ch->f18);
        local_Ck = (S_00487FC5_mC *)(local_14o + local_4Ch->f1A);
        local_18n = (S_00487FC5_m18 *)(local_14o + local_4Ch->f1C);
        local_20a = (S_00487FC5_m20 *)((int)arg4 + local_4Ch->f18);
        local_28p = (S_00487FC5_m28 *)((int)arg4 + local_4Ch->f1A);
        local_30c = (S_00487FC5_m30 *)((int)arg4 + local_4Ch->f1C);
        func_0066750E((int *)(int)&local_3Ch);
        if (!(local_3Ch & 0x60000)) {
            func_00667540((int *)(int)&local_38d);
            if (local_38d >= 0) {
                local_24a = (S_00487FC5_m24 *)(local_14o + local_4Ch->f06);
                local_40 = (S_00487FC5_m40 *)((int)arg4 + local_4Ch->f06);
                D_00A97BAC->f18 = local_24a->f00 + (local_40->f00 * arg5 >> 12);
                D_00A97BAC->f1A = local_24a->f02 + (local_40->f02 * arg5 >> 12);
                D_00A97BAC->f1C = local_24a->f04 + (local_40->f04 * arg5 >> 12);
                func_006674EE((S_006670D7_8 *)((int)D_00A97BAC + 24));
                func_006674FB();
                func_0066752E((int *)(int)&local_6Cl);
                local_44c->f00 = 0x8000000;
                local_44c->f04 = local_4Ch->f08;
                local_44c->f0C = local_4Ch->f0C;
                local_44c->f14 = *(int *)((char *)local_4Ch + 16);
                local_44c->f1C = *(int *)((char *)local_4Ch + 20);
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_44c + 7) |= 2;
                }
            }
        }
        *(int *)&local_4Ch += 24;
    }
    return (S_0044246C_m50 *)local_44c;
}

/* @draft 0x00488E12 ff7 func_00488E12 */
S_0044246C_m50 *func_00488E12(S_00488E12_8 *arg0, int arg1, int arg2, int arg3, S_005F42BB_m4 *arg4, int arg5)
{
    int local_6Cl;
    S_00488E12_m68 *local_68j;
    int unused_64d;
    S_00488E12_m60 *local_60g;
    int unused_5Ce[2];
    int local_54h;
    int unused_50a;
    S_00488E12_m4C *local_4Ch;
    int unused_48p;
    S_00488E12_m44 *local_44c;
    S_00488E12_m40 *local_40;
    int local_3Ch;
    int local_38d;
    S_00488E12_m34 *local_34b;
    S_00488E12_m30 *local_30c;
    int local_2Cf;
    S_00488E12_m28 *local_28p;
    S_00488E12_m24 *local_24a;
    S_00488E12_m20 *local_20a;
    int local_1Ca;
    S_00488E12_m18 *local_18n;
    int local_14o;
    s16 local_10l;
    S_00488E12_mC *local_Ck;
    int unused_8l;
    S_00488E12_m4 *local_4i;

    if (!(D_00A97CE8 & 1)) {
        D_00A97CE8 |= 1;
        D_00A97BEC = (P_00A9D7E0 *)func_00660AC0(0);
    }
    local_14o = (int)arg0->f00 + 4;
    local_4Ch = (S_00488E12_m4C *)(local_14o + *arg0->f00);
    local_60g = (S_00488E12_m60 *)func_00666D07();
    local_1Ca = local_4Ch->f00;
    *(int *)&local_4Ch += 2;
    local_10l = local_4Ch->f00 & 0x19f | arg0->f0C;
    *(int *)&local_4Ch += 2;
    local_4i = (S_00488E12_m4 *)(local_14o + local_4Ch->f00);
    local_Ck = (S_00488E12_mC *)(local_14o + local_4Ch->f02);
    local_18n = (S_00488E12_m18 *)(local_14o + local_4Ch->f04);
    local_20a = (S_00488E12_m20 *)((int)arg4 + local_4Ch->f00);
    local_28p = (S_00488E12_m28 *)((int)arg4 + local_4Ch->f02);
    local_30c = (S_00488E12_m30 *)((int)arg4 + local_4Ch->f04);
    for (local_54h = 0; local_54h < local_1Ca; local_54h++) {
        D_00A97BEC->f00 = local_4i->f00 + (local_20a->f00 * arg5 >> 12);
        D_00A97BEC->f02 = local_4i->f02 + (local_20a->f02 * arg5 >> 12);
        D_00A97BEC->f04 = local_4i->f04 + (local_20a->f04 * arg5 >> 12);
        D_00A97BEC->f08 = local_Ck->f00 + (local_28p->f00 * arg5 >> 12);
        D_00A97BEC->f0A = local_Ck->f02 + (local_28p->f02 * arg5 >> 12);
        D_00A97BEC->f0C = local_Ck->f04 + (local_28p->f04 * arg5 >> 12);
        D_00A97BEC->f10 = local_18n->f00 + (local_30c->f00 * arg5 >> 12);
        D_00A97BEC->f12 = local_18n->f02 + (local_30c->f02 * arg5 >> 12);
        D_00A97BEC->f14 = local_18n->f04 + (local_30c->f04 * arg5 >> 12);
        func_0066749B(D_00A97BEC, (P_00A488B4 *)((int)D_00A97BEC + 8), (P_00A488B4 *)((int)D_00A97BEC + 16));
        func_006674CD();
        local_4i = (S_00488E12_m4 *)(local_14o + local_4Ch->f10);
        local_Ck = (S_00488E12_mC *)(local_14o + local_4Ch->f12);
        local_18n = (S_00488E12_m18 *)(local_14o + local_4Ch->f14);
        local_20a = (S_00488E12_m20 *)((int)arg4 + local_4Ch->f10);
        local_28p = (S_00488E12_m28 *)((int)arg4 + local_4Ch->f12);
        local_30c = (S_00488E12_m30 *)((int)arg4 + local_4Ch->f14);
        func_0066750E((int *)(int)&local_3Ch);
        if (!(local_3Ch & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_38d = 1;
            } else {
                func_00667540((int *)(int)&local_38d);
            }
            if (local_38d > 0) {
                local_60g->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_6Cl);
                local_60g->f0C = local_4Ch->f08;
                local_60g->f14 = local_4Ch->f0C;
                local_60g->f1C = *(s16 *)((char *)local_4Ch + 14);
                local_60g->f16 = local_10l;
                if (arg0->f04 & 0x80) {
                    local_2Cf = local_4Ch->f06 & 0xff;
                    local_2Cf = local_2Cf << 16 | 0x24000000 | local_2Cf * 256 | local_2Cf;
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)&local_2Cf, arg0->f0A, (P_00A76A28 *)((int)local_60g + 4));
                        *(u8 *)((char *)local_60g + 7) = 36;
                    } else {
                        local_60g->f04 = local_2Cf;
                    }
                } else {
                    local_60g->f04 = local_2Cf << 16 | 0x24000000 | local_2Cf * 256 | local_2Cf;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_60g + 7) |= 2;
                }
            }
        }
        *(int *)&local_4Ch += 16;
    }
    local_1Ca = local_4Ch->f00;
    *(int *)&local_4Ch += 4;
    local_68j = (S_00488E12_m68 *)local_60g;
    local_4i = (S_00488E12_m4 *)(local_14o + local_4Ch->f00);
    local_Ck = (S_00488E12_mC *)(local_14o + local_4Ch->f02);
    local_18n = (S_00488E12_m18 *)(local_14o + local_4Ch->f04);
    local_20a = (S_00488E12_m20 *)((int)arg4 + local_4Ch->f00);
    local_28p = (S_00488E12_m28 *)((int)arg4 + local_4Ch->f02);
    local_30c = (S_00488E12_m30 *)((int)arg4 + local_4Ch->f04);
    for (local_54h = 0; local_54h < local_1Ca; local_54h++) {
        D_00A97BEC->f00 = local_4i->f00 + (local_20a->f00 * arg5 >> 12);
        D_00A97BEC->f02 = local_4i->f02 + (local_20a->f02 * arg5 >> 12);
        D_00A97BEC->f04 = local_4i->f04 + (local_20a->f04 * arg5 >> 12);
        D_00A97BEC->f08 = local_Ck->f00 + (local_28p->f00 * arg5 >> 12);
        D_00A97BEC->f0A = local_Ck->f02 + (local_28p->f02 * arg5 >> 12);
        D_00A97BEC->f0C = local_Ck->f04 + (local_28p->f04 * arg5 >> 12);
        D_00A97BEC->f10 = local_18n->f00 + (local_30c->f00 * arg5 >> 12);
        D_00A97BEC->f12 = local_18n->f02 + (local_30c->f02 * arg5 >> 12);
        D_00A97BEC->f14 = local_18n->f04 + (local_30c->f04 * arg5 >> 12);
        func_0066749B(D_00A97BEC, (P_00A488B4 *)((int)D_00A97BEC + 8), (P_00A488B4 *)((int)D_00A97BEC + 16));
        func_006674CD();
        local_4i = (S_00488E12_m4 *)(local_14o + local_4Ch->f14);
        local_Ck = (S_00488E12_mC *)(local_14o + local_4Ch->f16);
        local_18n = (S_00488E12_m18 *)(local_14o + local_4Ch->f18);
        local_20a = (S_00488E12_m20 *)((int)arg4 + local_4Ch->f14);
        local_28p = (S_00488E12_m28 *)((int)arg4 + local_4Ch->f16);
        local_30c = (S_00488E12_m30 *)((int)arg4 + local_4Ch->f18);
        func_0066750E((int *)(int)&local_3Ch);
        if (!(local_3Ch & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_38d = 1;
            } else {
                func_00667540((int *)(int)&local_38d);
            }
            if (local_38d >= 0) {
                local_24a = (S_00488E12_m24 *)(local_14o + local_4Ch->f06);
                local_40 = (S_00488E12_m40 *)((int)arg4 + local_4Ch->f06);
                D_00A97BEC->f18 = local_24a->f00 + (local_40->f00 * arg5 >> 12);
                D_00A97BEC->f1A = local_24a->f02 + (local_40->f02 * arg5 >> 12);
                D_00A97BEC->f1C = local_24a->f04 + (local_40->f04 * arg5 >> 12);
                func_006674EE((S_006670D7_8 *)((int)D_00A97BEC + 24));
                func_006674FB();
                func_0066752E((int *)(int)&local_6Cl);
                local_68j->f00 = 0x9000000;
                local_68j->f0C = local_4Ch->f08;
                local_68j->f14 = local_4Ch->f0C;
                local_68j->f1C = *(s16 *)((char *)local_4Ch + 14);
                local_68j->f24 = local_4Ch->f10;
                local_68j->f16 = local_10l;
                if (arg0->f04 & 0x80) {
                    local_2Cf = local_4Ch->f12 & 0xff;
                    local_2Cf = local_2Cf << 16 | 0x2c000000 | local_2Cf * 256 | local_2Cf;
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)&local_2Cf, arg0->f0A, (P_00A76A28 *)((int)local_68j + 4));
                        *(u8 *)((char *)local_68j + 7) = 44;
                    } else {
                        local_68j->f04 = local_2Cf;
                    }
                } else {
                    local_2Cf = arg0->f0A & 0xff;
                    local_68j->f04 = local_2Cf << 16 | 0x2c000000 | local_2Cf * 256 | local_2Cf;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_68j + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_68j);
            }
        }
        *(int *)&local_4Ch += 20;
    }
    local_1Ca = local_4Ch->f00;
    *(int *)&local_4Ch += 4;
    local_34b = (S_00488E12_m34 *)local_68j;
    local_4i = (S_00488E12_m4 *)(local_14o + local_4Ch->f00);
    local_Ck = (S_00488E12_mC *)(local_14o + local_4Ch->f02);
    local_18n = (S_00488E12_m18 *)(local_14o + local_4Ch->f04);
    local_20a = (S_00488E12_m20 *)((int)arg4 + local_4Ch->f00);
    local_28p = (S_00488E12_m28 *)((int)arg4 + local_4Ch->f02);
    local_30c = (S_00488E12_m30 *)((int)arg4 + local_4Ch->f04);
    for (local_54h = 0; local_54h < local_1Ca; local_54h++) {
        D_00A97BEC->f00 = local_4i->f00 + (local_20a->f00 * arg5 >> 12);
        D_00A97BEC->f02 = local_4i->f02 + (local_20a->f02 * arg5 >> 12);
        D_00A97BEC->f04 = local_4i->f04 + (local_20a->f04 * arg5 >> 12);
        D_00A97BEC->f08 = local_Ck->f00 + (local_28p->f00 * arg5 >> 12);
        D_00A97BEC->f0A = local_Ck->f02 + (local_28p->f02 * arg5 >> 12);
        D_00A97BEC->f0C = local_Ck->f04 + (local_28p->f04 * arg5 >> 12);
        D_00A97BEC->f10 = local_18n->f00 + (local_30c->f00 * arg5 >> 12);
        D_00A97BEC->f12 = local_18n->f02 + (local_30c->f02 * arg5 >> 12);
        D_00A97BEC->f14 = local_18n->f04 + (local_30c->f04 * arg5 >> 12);
        func_0066749B(D_00A97BEC, (P_00A488B4 *)((int)D_00A97BEC + 8), (P_00A488B4 *)((int)D_00A97BEC + 16));
        func_006674CD();
        local_4i = (S_00488E12_m4 *)(local_14o + local_4Ch->f14);
        local_Ck = (S_00488E12_mC *)(local_14o + local_4Ch->f16);
        local_18n = (S_00488E12_m18 *)(local_14o + local_4Ch->f18);
        local_20a = (S_00488E12_m20 *)((int)arg4 + local_4Ch->f14);
        local_28p = (S_00488E12_m28 *)((int)arg4 + local_4Ch->f16);
        local_30c = (S_00488E12_m30 *)((int)arg4 + local_4Ch->f18);
        func_0066750E((int *)(int)&local_3Ch);
        if (!(local_3Ch & 0x60000)) {
            func_00667540((int *)(int)&local_38d);
            if (local_38d > 0) {
                local_34b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_6Cl);
                local_34b->f04 = local_4Ch->f08;
                local_34b->f0C = local_4Ch->f0C;
                local_34b->f14 = *(int *)((char *)local_4Ch + 16);
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_34b + 7) |= 2;
                }
            }
        }
        *(int *)&local_4Ch += 20;
    }
    local_1Ca = local_4Ch->f00;
    *(int *)&local_4Ch += 4;
    local_44c = (S_00488E12_m44 *)local_34b;
    local_4i = (S_00488E12_m4 *)(local_14o + local_4Ch->f00);
    local_Ck = (S_00488E12_mC *)(local_14o + local_4Ch->f02);
    local_18n = (S_00488E12_m18 *)(local_14o + local_4Ch->f04);
    local_20a = (S_00488E12_m20 *)((int)arg4 + local_4Ch->f00);
    local_28p = (S_00488E12_m28 *)((int)arg4 + local_4Ch->f02);
    local_30c = (S_00488E12_m30 *)((int)arg4 + local_4Ch->f04);
    for (local_54h = 0; local_54h < local_1Ca; local_54h++) {
        D_00A97BEC->f00 = local_4i->f00 + (local_20a->f00 * arg5 >> 12);
        D_00A97BEC->f02 = local_4i->f02 + (local_20a->f02 * arg5 >> 12);
        D_00A97BEC->f04 = local_4i->f04 + (local_20a->f04 * arg5 >> 12);
        D_00A97BEC->f08 = local_Ck->f00 + (local_28p->f00 * arg5 >> 12);
        D_00A97BEC->f0A = local_Ck->f02 + (local_28p->f02 * arg5 >> 12);
        D_00A97BEC->f0C = local_Ck->f04 + (local_28p->f04 * arg5 >> 12);
        D_00A97BEC->f10 = local_18n->f00 + (local_30c->f00 * arg5 >> 12);
        D_00A97BEC->f12 = local_18n->f02 + (local_30c->f02 * arg5 >> 12);
        D_00A97BEC->f14 = local_18n->f04 + (local_30c->f04 * arg5 >> 12);
        func_0066749B(D_00A97BEC, (P_00A488B4 *)((int)D_00A97BEC + 8), (P_00A488B4 *)((int)D_00A97BEC + 16));
        func_006674CD();
        local_4i = (S_00488E12_m4 *)(local_14o + local_4Ch->f18);
        local_Ck = (S_00488E12_mC *)(local_14o + local_4Ch->f1A);
        local_18n = (S_00488E12_m18 *)(local_14o + local_4Ch->f1C);
        local_20a = (S_00488E12_m20 *)((int)arg4 + local_4Ch->f18);
        local_28p = (S_00488E12_m28 *)((int)arg4 + local_4Ch->f1A);
        local_30c = (S_00488E12_m30 *)((int)arg4 + local_4Ch->f1C);
        func_0066750E((int *)(int)&local_3Ch);
        if (!(local_3Ch & 0x60000)) {
            func_00667540((int *)(int)&local_38d);
            if (local_38d >= 0) {
                local_24a = (S_00488E12_m24 *)(local_14o + local_4Ch->f06);
                local_40 = (S_00488E12_m40 *)((int)arg4 + local_4Ch->f06);
                D_00A97BEC->f18 = local_24a->f00 + (local_40->f00 * arg5 >> 12);
                D_00A97BEC->f1A = local_24a->f02 + (local_40->f02 * arg5 >> 12);
                D_00A97BEC->f1C = local_24a->f04 + (local_40->f04 * arg5 >> 12);
                func_006674EE((S_006670D7_8 *)((int)D_00A97BEC + 24));
                func_006674FB();
                func_0066752E((int *)(int)&local_6Cl);
                local_44c->f00 = 0x8000000;
                local_44c->f04 = local_4Ch->f08;
                local_44c->f0C = local_4Ch->f0C;
                local_44c->f14 = *(int *)((char *)local_4Ch + 16);
                local_44c->f1C = *(int *)((char *)local_4Ch + 20);
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_44c + 7) |= 2;
                }
            }
        }
        *(int *)&local_4Ch += 24;
    }
    return (S_0044246C_m50 *)local_44c;
}

/* WHAT IT DOES: Draws model 18 of the effect.
 * HOW: After 10 frames of waiting it opens in 5 and closes in 5, and is turned with the frame
 *      number. Each empty if (0) is a test the compiler left out: no code of it is left, only a
 *      gap in the order the registers are used.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x00489C60 ff7 func_00489C60 */
void func_00489C60(void)
{
    int local_Cb;
    S_00489C60_m8 *local_8;
    int local_4i;

    local_8 = (S_00489C60_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97CFC & 1)) {
        D_00A97CFC |= 1;
        D_00A77318 = (P_009E5084 *)func_00660AC0(0);
    }
    D_007EC930 = func_00688905(18, D_00A97DAC);
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    local_4i = local_8->f02;
    if (local_4i < 10) {
        if (!D_00DB2454) {
            local_8->f02++;
        }
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            local_Cb = (local_4i << 12) / 5;
            D_00A77318->f10 = local_Cb * 0x400 >> 12;
            D_00A77318->f0C = D_00A77318->f10;
            D_00A77318->f08 = D_00A77318->f0C;
        } else {
            local_4i -= 5;
            if (local_4i < 5) {
                local_Cb = (local_4i << 12) / 5;
                D_00A77318->f10 = (0x1000 - local_Cb) * 0x400 >> 12;
                D_00A77318->f0C = D_00A77318->f10;
                D_00A77318->f08 = D_00A77318->f0C;
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
        local_Cb = (local_8->f02 << 12) / 10;
        D_00A77318->f00 = 0;
        D_00A77318->f04 = local_Cb * 0x600 >> 12;
        D_00A77318->f02 = 0;
        func_00662598(D_00A77318, (S_005D2B8F_C *)((int)D_00A77318 + 24));
        D_00A77318->f2A = 0;
        D_00A77318->f2E = -592;
        D_00A77318->f32 = 0x1000;
        func_00662E50((S_005D2B8F_C *)((int)D_00A77318 + 24), (P_00A97BB4 *)((int)D_00A77318 + 8));
        func_00663133((S_00663133_8 *)((int)D_00A77318 + 24));
        func_006631C7((S_00660E0B_8 *)((int)D_00A77318 + 24));
        D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC930, D_00BD27D8 + 0x4068, 0, D_00BEC990);
        if (!D_00DB2454) {
            local_8->f02++;
        }
    }
}

/* @draft 0x00489EB5 ff7 func_00489EB5 */
void func_00489EB5(void)
{
    int local_Cb;
    S_00489EB5_m8 *local_8;
    int local_4i;

    local_8 = (S_00489EB5_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97BA0 & 1)) {
        D_00A97BA0 |= 1;
        D_00A76B10 = func_00660AC0(0);
    }
    D_007EC940 = func_00688905(16, D_00A97DAC);
    local_4i = local_8->f02;
    if (local_4i < 45) {
        local_Cb = (local_4i << 12) / 45;
        local_Cb = func_004847CF(local_Cb, -752);
        D_007EC960 = (local_Cb * 992 >> 12) + 16;
        D_007EC958 = D_007EC960;
        D_007EC950 = D_007EC958;
    } else {
        local_8->f00 = 0xffff;
        return;
    }
    func_00663133((S_00663133_8 *)&D_007EC950);
    func_006631C7((S_00660E0B_8 *)&D_007EC950);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC940, D_00BD27D8 + 0x4068, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* WHAT IT DOES: Draws a column of 32 rings of 16 quads that widens.
 * HOW: The mesh is built in frame 0 (func_0048A2E8). The column widens to three times its size
 *      over 89 frames. Each quad takes the colours of its ring and is drawn when it can be
 *      projected. The slot is freed at frame 89.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x00489FE4 ff7 func_00489FE4 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00489FE4(void)
{
    int unused_2Ch;
    int local_28i;
    int unused_24b;
    int local_20d;
    S_00489FE4_m1C *local_1Ch;
    int local_18c;
    int local_14a;
    int unused_10j;
    S_00489FE4_mC *local_Ck;
    int unused_8l[2];

    local_Ck = (S_00489FE4_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_28i = 0;
    if (!(D_00A97D90 & 1)) {
        D_00A97D90 |= 1;
        D_00A97C44 = (P_00A97C44 *)func_00660AC0(0);
    }
    if (!D_00DB2454) {
        if (!local_Ck->f02) {
            func_0048A2E8();
        }
        if (!local_Ck->f02) {
            func_0048A85B(0x27100);
        }
        func_0048A6AA();
    }
    memcpy((char *)D_00A97C44, D_00A97D70, 30);
    local_14a = (local_Ck->f02 << 12) / 89;
    D_00A97C44->f26 = (local_14a << 13 >> 12) + 0x1000;
    D_00A97C44->f22 = D_00A97C44->f26;
    D_00A97C44->f1E = D_00A97C44->f22;
    func_00662E50((S_005D2B8F_C *)D_00A97C44, (P_00A97BB4 *)((int)D_00A97C44 + 30));
    func_00663133((S_00663133_8 *)D_00A97C44);
    func_006631C7((S_00660E0B_8 *)D_00A97D70);
    func_00666D40();
    func_00666D6A(15, 1, (S_00428FFC_mC *)func_00688945(33, D_00A97DAC));
    for (local_18c = 0; local_18c < 32; local_18c++) {
        for (local_20d = 0; local_20d < 16; local_20d++) {
            local_1Ch = (S_00489FE4_m1C *)((int)D_00A97DD0 + 0x1080 + local_18c * 0x440 + local_20d * 68);
            D_00A97C44->f30 = func_0066767F(local_1Ch->f00, local_1Ch->f04, local_1Ch->f08, local_1Ch->f0C, (int)D_00A97C44 + 52, (int *)((int)D_00A97C44 + 56));
            if (!(D_00A97C44->f38 & 0x60000)) {
                *(int *)((char *)local_1Ch + local_28i * 52 + 32) = *(int *)((char *)D_00A97DD0 + local_18c * 4 + 0x9988);
                *(int *)((char *)local_1Ch + local_28i * 52 + 20) = *(int *)((char *)local_1Ch + local_28i * 52 + 32);
                *(int *)((char *)local_1Ch + local_28i * 52 + 56) = *(int *)((char *)D_00A97DD0 + local_18c * 4 + 0x998c);
                *(int *)((char *)local_1Ch + local_28i * 52 + 44) = *(int *)((char *)local_1Ch + local_28i * 52 + 56);
                *(int *)((char *)local_1Ch + local_28i * 52 + 16) = *(int *)((char *)local_1Ch + local_28i * 52 + 16) & 0xffffff | 0xc000000;
                *(u8 *)((char *)local_1Ch + local_28i * 52 + 23) = 60;
                *(u8 *)((char *)local_1Ch + local_28i * 52 + 23) |= 2;
                func_00669EEE((S_00669EEE_m64 *)((int)local_1Ch + local_28i * 52 + 16));
            }
        }
    }
    if (!D_00DB2454) {
        local_Ck->f02++;
        if (local_Ck->f02 >= 89) {
            local_Ck->f00 = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Builds the mesh of the column: 32 rings of 16 quads and 33 circles of 16 points.
 * HOW: Each quad keeps pointers to its four points. The texture runs up to 255 over half the
 *      circle and back again over the other half. The colours of all rings start at 0.
 * Entry: nothing.
 * Exit: D_00A97DD0 is the new mesh. */
/* @implements 0x0048A2E8 ff7 func_0048A2E8 */
void func_0048A2E8(void)
{
    u16 local_28k;
    int unused_24c;
    u16 local_20f;
    int local_1Cg;
    int local_18e;
    int local_14c;
    S_0048A2E8_m10 *local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    D_00A97DD0 = (P_00A97DD0 *)func_0065FA29(1, 0x9a0c, "C:\\FF7\\src\\Battle\\yasui\\vahamut0.cpp", 0x813);
    for (local_Ci = 0; local_Ci < 32; local_Ci++) {
        local_4i = local_Ci * 4;
        local_8h = local_4i + 4 < 128 ? local_4i + 4 : 127;
        for (local_14c = 0; local_14c < 16; local_14c++) {
            local_10a = (S_0048A2E8_m10 *)((int)D_00A97DD0 + 0x1080 + local_Ci * 0x440 + local_14c * 68);
            local_10a->f00 = (int)D_00A97DD0 + local_Ci * 128 + local_14c * 8;
            local_10a->f04 = (int)D_00A97DD0 + local_Ci * 128 + (local_14c + 1) % 16 * 8;
            local_10a->f08 = (int)D_00A97DD0 + (local_Ci + 1) * 128 + local_14c * 8;
            local_10a->f0C = (int)D_00A97DD0 + (local_Ci + 1) * 128 + (local_14c + 1) % 16 * 8;
            if (local_14c < 8) {
                local_20f = local_14c;
                local_28k = local_14c + 1;
            } else {
                local_20f = 16 - local_14c;
                local_28k = local_20f - 1;
            }
            local_20f = local_20f * 255 / 8;
            local_28k = local_28k * 255 / 8;
            local_1Cg = 0;
            *(int *)((char *)local_10a + local_1Cg * 52 + 16) = 0xc000000;
            *(int *)((char *)local_10a + local_1Cg * 52 + 20) = 0x3c808080;
            *(int *)((char *)local_10a + local_1Cg * 52 + 32) = 0x3c808080;
            *(int *)((char *)local_10a + local_1Cg * 52 + 44) = 0x3c808080;
            *(int *)((char *)local_10a + local_1Cg * 52 + 56) = 0x3c808080;
            *(u8 *)((char *)local_10a + local_1Cg * 52 + 28) = local_20f;
            *(u8 *)((char *)local_10a + local_1Cg * 52 + 29) = local_4i * 2;
            *(u8 *)((char *)local_10a + local_1Cg * 52 + 40) = local_28k;
            *(u8 *)((char *)local_10a + local_1Cg * 52 + 41) = local_4i * 2;
            *(u8 *)((char *)local_10a + local_1Cg * 52 + 52) = local_20f;
            *(u8 *)((char *)local_10a + local_1Cg * 52 + 53) = local_8h * 2;
            *(u8 *)((char *)local_10a + local_1Cg * 52 + 64) = local_28k;
            *(u8 *)((char *)local_10a + local_1Cg * 52 + 65) = local_8h * 2;
            *(s16 *)((char *)local_10a + local_1Cg * 52 + 42) = 174;
            *(s16 *)((char *)local_10a + local_1Cg * 52 + 30) = 0x3fb0;
        }
    }
    for (local_Ci = 0; local_Ci < 33; local_Ci++) {
        local_4i = local_Ci < 32 ? local_Ci * 4 * 64 : 0x1fc0;
        for (local_14c = 0; local_14c < 16; local_14c++) {
            local_18e = (local_14c << 12) / 16;
            *(s16 *)((char *)D_00A97DD0 + local_Ci * 128 + local_14c * 8) = local_4i * func_00661FF8(local_18e) >> 12;
            *(s16 *)((char *)D_00A97DD0 + local_Ci * 128 + local_14c * 8 + 2) = 0;
            *(s16 *)((char *)D_00A97DD0 + local_Ci * 128 + local_14c * 8 + 4) = -local_4i * func_00661FBD(local_18e) >> 12;
        }
        *(int *)((char *)D_00A97DD0 + local_Ci * 4 + 0x9880) = 0;
        *(int *)((char *)D_00A97DD0 + local_Ci * 4 + 0x9904) = 0;
    }
}

/* @draft 0x0048A6AA ff7 func_0048A6AA */
void func_0048A6AA(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    for (local_Cd = 0; local_Cd < 33; local_Cd++) {
        *(int *)((char *)D_00A97DD0 + local_Cd * 4 + 0x9880) += *(int *)((char *)D_00A97DD0 + local_Cd * 4 + 0x9904);
        if (*(int *)((char *)D_00A97DD0 + local_Cd * 4 + 0x9880) > 0) {
            *(int *)((char *)D_00A97DD0 + local_Cd * 4 + 0x9880) = 0;
        }
        for (local_10i = 0; local_10i < 16; local_10i++) {
            *(s16 *)((char *)D_00A97DD0 + local_Cd * 128 + local_10i * 8 + 2) = *(int *)((char *)D_00A97DD0 + local_Cd * 4 + 0x9880) >> 10;
        }
        *(int *)((char *)D_00A97DD0 + local_Cd * 4 + 0x9904) += 0x5dc;
        local_8e = func_00661FF8(local_Cd * 0x400 / 32 + 0x400);
        local_8e = func_004847CF(local_8e, -960);
        *(int *)((char *)D_00A97DD0 + local_Cd * 4 + 0x9904) += local_8e * 0x1388 >> 12;
        if (-*(s16 *)((char *)D_00A97DD0 + local_Cd * 128 + 2) < 500) {
            local_4i = (*(s16 *)((char *)D_00A97DD0 + local_Cd * 128 + 2) << 12) / 500 + 0x1000;
        } else {
            local_4i = 0;
        }
        func_0066BCF7((S_0066BCF7_8 *)D_007EC970, local_4i, (P_00A76A28 *)((int)D_00A97DD0 + local_Cd * 4 + 0x9988));
    }
}

/* @draft 0x0048A85B ff7 func_0048A85B */
void func_0048A85B(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 33; local_4i++) {
        *(int *)((char *)D_00A97DD0 + local_4i * 4 + 0x9904) -= func_00661FF8(local_4i * 0x400 / 32 + 0x400) * arg0 >> 12;
    }
}

/* @draft 0x0048A8C2 ff7 func_0048A8C2 */
void func_0048A8C2(void)
{
    int local_10i;
    S_0048A8C2_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_0048A8C2_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EC978 = func_00688905(16, D_00A97DAC);
    local_8e = local_Cd->f02;
    if (local_8e < 5) {
        D_007EC982 = 0;
    } else {
        local_8e -= 5;
        if (local_8e < 10) {
            local_10i = (local_8e << 12) / 10;
            D_007EC982 = local_10i;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    local_10i = (local_Cd->f02 << 12) / 15;
    local_4i = local_10i << 12 >> 12;
    func_00486022((P_009E5084 *)D_00A97DD8, local_4i, 0);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC978, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* WHAT IT DOES: Draws model 19 of the effect twice, the second time a little smaller.
 * HOW: The model grows to twice its size over 89 frames, then the slot is freed. The second
 *      copy has 0xF00 of 0x1000 of its size. Each empty if (0) is a test the compiler left out:
 *      no code of it is left, only a gap in the order the registers are used.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x0048A9D1 ff7 func_0048A9D1 */
void func_0048A9D1(void)
{
    s16 local_2C[2];
    s16 local_28i[2];
    s16 local_24g[2];
    s16 local_20e[2];
    s16 local_1Ce[4];
    int local_14p[2];
    int local_Ci;
    S_0048A9D1_m8 *local_8h;
    int local_4i;

    local_8h = (S_0048A9D1_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_2C[0] = 0;
    local_2C[1] = 0;
    local_28i[0] = 0;
    local_28i[1] = 0;
    local_24g[0] = 0;
    local_24g[1] = 0;
    local_20e[0] = 0;
    local_20e[1] = 0;
    local_1Ce[0] = 0;
    *(int *)((char *)local_1Ce + 2) = 0;
    *(int *)((char *)local_1Ce + 6) = 0;
    *(int *)((char *)local_14p + 2) = 0;
    if (!(D_00A97D60 & 1)) {
        D_00A97D60 |= 1;
        D_00A97B88 = func_00660AC0(0);
    }
    D_007EC988 = func_00688905(19, D_00A97DAC);
    if (0) {
        /* left out by the compiler */
    }
    if (0) {
        /* left out by the compiler */
    }
    local_4i = local_8h->f02;
    if (local_4i < 89) {
        local_Ci = (local_4i << 12) / 89;
        local_Ci = func_004847CF(local_Ci, -640);
        local_1Ce[0] = local_Ci << 13 >> 12;
        local_24g[0] = local_1Ce[0];
        local_2C[0] = local_24g[0];
    } else {
        local_8h->f00 = 0xffff;
        return;
    }
    func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)(int)local_2C, (S_00660E0B_8 *)((int)D_00A97B88 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A97B88 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97B88 + 16));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC988, D_00BD27D8 + 112, 12, D_00BEC990);
    D_00A97B88->f08 = 0xf00;
    D_00A97B88->f04 = 0xf00;
    D_00A97B88->f00 = 0xf00;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97B88 + 16), (P_00A97BB4 *)D_00A97B88);
    func_00663133((S_00663133_8 *)((int)D_00A97B88 + 16));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC988, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8h->f02++;
    }
}

/* @draft 0x0048ABCE ff7 func_0048ABCE */
void func_0048ABCE(void)
{
    S_0048ABCE_m10 *local_10i;
    int local_Cd;
    s16 *local_8e;
    int local_4i;

    local_8e = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = 0x6000;
        for (local_Cd = 0; local_Cd < 5; local_Cd++) {
            local_10i = (S_0048ABCE_m10 *)(func_005BEBC0((int)func_0048ACAC) * 32 + (int)&D_00BECDC8[0].f00);
            local_10i->f08 = 0;
            local_10i->f04 = 0;
            local_10i->f06 = local_Cd * -0x7d0 - 0x1388;
            local_10i->f10 = 0;
            local_10i->f0C = 0;
            local_10i->f0E = rand() & 0xfff;
            local_10i->f1C = local_4i + 0x1000;
            local_4i = local_4i * 0x800 >> 12;
        }
        *local_8e = 0xffff;
    }
}

/* @draft 0x0048ACAC ff7 func_0048ACAC */
void func_0048ACAC(void)
{
    int local_Cb;
    S_0048ACAC_m8 *local_8;
    int local_4i;

    local_8 = (S_0048ACAC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97C24 & 1)) {
        D_00A97C24 |= 1;
        D_00A97CF4 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007EC998 = func_00688905(20, D_00A97DAC);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        D_007EC9A2 = 0;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            local_Cb = (local_4i << 12) / 5;
            D_007EC9A2 = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00A97CF4 + 16));
    D_00A97CF4->f22 = local_8->f04;
    D_00A97CF4->f26 = local_8->f06;
    D_00A97CF4->f2A = local_8->f08;
    local_Cb = (local_8->f02 << 12) / 15;
    local_Cb = func_004847CF(local_Cb, -640);
    D_00A97CF4->f08 = local_8->f1C * local_Cb >> 12;
    D_00A97CF4->f00 = D_00A97CF4->f08;
    D_00A97CF4->f04 = 0x1000;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97CF4 + 16), D_00A97CF4);
    func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)((int)D_00A97CF4 + 16), (S_00660E0B_8 *)((int)D_00A97CF4 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A97CF4 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97CF4 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC998, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x0048AEB0 ff7 func_0048AEB0 */
void func_0048AEB0(void)
{
    int local_18;
    S_0048AEB0_m14 *local_14g;
    int local_10e;
    int unused_Ck;
    int local_8g;
    S_0048AEB0_m4 *local_4i;

    local_4i = (S_0048AEB0_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8g = (local_4i->f02 << 12) / 30;
    local_10e = (local_8g * -0x800 >> 12) + 0xa00;
    local_10e = (local_10e * local_4i->f02 & 0xff) + local_10e;
    while (local_10e >= 256) {
        local_14g = func_0048AFDA((int)func_0048B04F);
        local_14g->f0C = -rand() & 0x3ff;
        local_14g->f0E = rand() & 0xfff;
        local_14g->f10 = 0;
        local_14g->f08 = 0;
        if (0) {
            local_18 = 1000;
        } else {
            local_18 = rand() % 200 + 800;
        }
        local_14g->f04 = local_18;
        local_10e -= 256;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 30) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0048AFDA ff7 func_0048AFDA */
S_0048AEB0_m14 *func_0048AFDA(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 500; local_4i++) {
        if (!D_00A76B40[local_4i]) {
            D_00A76B40[local_4i] = arg0;
            D_00A97D1C[local_4i].f00 = 0;
            D_00A97D1C[local_4i].f02 = 0;
            return (S_0048AEB0_m14 *)((int)D_00A97D1C + local_4i * 32);
        }
    }
    return 0;
}

/* @draft 0x0048B04F ff7 func_0048B04F */
void func_0048B04F(S_0048B04F_8 *arg0)
{
    int local_8a;
    int local_4i;

    if (!(D_00A97CD4 & 1)) {
        D_00A97CD4 |= 1;
        D_00A97D00 = (S_00663133_8 *)func_00660AC0(0);
    }
    D_007EC9A8 = func_00688905(21, D_00A97DAC);
    local_4i = arg0->f02;
    if (local_4i < 10) {
        D_007EC9B2 = 0;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            local_8a = (local_4i << 12) / 5;
            D_007EC9B2 = local_8a;
        } else {
            arg0->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)arg0 + 12), (S_005D2B8F_C *)D_00A97D00);
    D_00A97D00->f1A = 0;
    D_00A97D00->f16 = 0;
    D_00A97D00->f12 = 0;
    func_00661945((S_005D2B8F_C *)D_00A97D70, (char *)D_00A97D00, (S_00660E0B_8 *)D_00A97D00);
    local_8a = (arg0->f02 << 12) / 15;
    D_00A97CA0 = 0x1000;
    D_00A97C98 = D_00A97CA0;
    D_00A97CA8 = local_8a << 12 >> 12;
    D_00A97CB2 = arg0->f08 + 0x7d0;
    func_00661945((S_005D2B8F_C *)D_00A97D00, (char *)&D_00A97C98, (S_00660E0B_8 *)D_00A97D00);
    func_00663133(D_00A97D00);
    func_006631C7((S_00660E0B_8 *)D_00A97D00);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC9A8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        arg0->f02++;
        arg0->f08 += arg0->f04;
    }
}

/* @draft 0x0048B230 ff7 func_0048B230 */
void func_0048B230(void)
{
    int local_1Ck;
    S_0048AEB0_m14 *local_18f;
    int local_14d;
    int local_10c;
    S_0048B230_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_0048B230_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_10c = (local_Ch->f02 << 12) / 30;
    local_14d = (local_10c * -0x800 >> 12) + 0xa00;
    local_14d = (local_14d * local_Ch->f02 & 0xff) + local_14d;
    local_8g = local_10c * 0x2710 >> 12;
    while (local_14d >= 256) {
        local_18f = func_0048AFDA((int)func_0048B381);
        local_4i = rand() & 0xfff;
        local_18f->f04 = local_8g * func_00661FF8(local_4i) >> 12;
        local_18f->f06 = 0;
        local_18f->f08 = local_8g * func_00661FBD(local_4i) >> 12;
        if (0) {
            local_1Ck = 0x1600;
        } else {
            local_1Ck = rand() % 0x600 + 0x1000;
        }
        local_18f->f1C = *(u16 *)&local_1Ck;
        local_14d -= 256;
    }
    local_Ch->f02++;
    if (local_Ch->f02 >= 30) {
        local_Ch->f00 = 0xffff;
    }
}

/* @draft 0x0048B381 ff7 func_0048B381 */
void func_0048B381(S_0048B381_8 *arg0)
{
    func_00486022((P_009E5084 *)((int)arg0 + 4), arg0->f1C, 0);
    D_007EC9C0 = arg0->f02;
    func_00666D40();
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(27, D_00A97DAC));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(28, D_00A97DAC));
    D_00BEC990 = func_0048B449((S_0048B449_8 *)D_007EC9B8, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 >= D_007EC0F4) {
            arg0->f00 = 0xffff;
        }
    }
}

/* @draft 0x0048B449 ff7 func_0048B449 */
S_0044246C_m50 *func_0048B449(S_0048B449_8 *arg0, int arg1, int arg2, int arg3)
{
    int unused_30e;
    S_00441CD3_m80 *local_2Ck;
    P_00824EA0 *local_28i;
    int local_24g;
    int local_20d;
    int unused_1Cb;
    S_0048B449_m18 *local_18c;
    int unused_14;
    s16 local_10a;
    s16 local_Cj;
    s16 local_8h;
    s16 local_4i;

    if (!(D_00A97B8C & 1)) {
        D_00A97B8C |= 1;
        D_00A97C28 = (P_00A2AB88 *)func_00660AC0(192);
    }
    local_2Ck = func_00666D07();
    local_18c = (S_0048B449_m18 *)(arg0->f00 + 8);
    for (local_20d = 0; local_20d < arg0->f08; local_20d++) {
        local_18c = (S_0048B449_m18 *)(local_18c->f02 * 10 * 2 + (int)local_18c + 4);
    }
    local_24g = local_18c->f02;
    *(int *)&local_18c += 4;
    D_00A97C28->f1C = 0;
    D_00A97C28->f14 = 0;
    D_00A97C28->f0C = 0;
    D_00A97C28->f04 = 0;
    for (local_20d = 0; local_20d < local_24g; local_20d++) {
        local_4i = local_18c->f10 & 0xff;
        local_8h = local_18c->f10 >> 8 & 0xff;
        local_Cj = local_18c->f12 & 0xff;
        local_10a = local_18c->f12 >> 8 & 0xff;
        D_00A97C28->f10 = local_18c->f04 * 32;
        D_00A97C28->f00 = D_00A97C28->f10;
        D_00A97C28->f18 = (local_18c->f04 + local_4i) * 32;
        D_00A97C28->f08 = D_00A97C28->f18;
        D_00A97C28->f0A = local_18c->f06 * 32;
        D_00A97C28->f02 = D_00A97C28->f0A;
        D_00A97C28->f1A = (local_18c->f06 + local_Cj) * 32;
        D_00A97C28->f12 = D_00A97C28->f1A;
        local_28i = func_0066767F(D_00A97C28, (S_006672BF_C *)((int)D_00A97C28 + 8), (S_006672BF_10 *)((int)D_00A97C28 + 16), (S_006672BF_14 *)((int)D_00A97C28 + 24), (int)D_00A97C28 + 32, (int *)((int)D_00A97C28 + 36));
        if (!(D_00A97C28->f24 & 0x60000)) {
            local_2Ck->f00 = 0x9000000;
            local_2Ck->f04 = arg0->f04;
            local_2Ck->f0E = local_18c->f0E;
            local_2Ck->f16 = local_18c->f0C;
            local_2Ck->f1C = local_18c->f08;
            local_2Ck->f0C = local_2Ck->f1C;
            local_2Ck->f24 = local_2Ck->f0C + local_8h;
            local_2Ck->f14 = local_2Ck->f24;
            local_2Ck->f15 = local_18c->f0A;
            local_2Ck->f0D = local_2Ck->f15;
            local_2Ck->f25 = local_2Ck->f0D + local_10a;
            local_2Ck->f1D = local_2Ck->f25;
            func_00669EEE((S_00669EEE_m64 *)local_2Ck);
        }
        local_18c++;
    }
    return (S_0044246C_m50 *)local_2Ck;
}

/* @draft 0x0048B730 ff7 func_0048B730 */
void func_0048B730(void)
{
    int local_Cb;
    S_0048B730_m8 *local_8;
    int local_4i;

    local_8 = (S_0048B730_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97CB8 & 1)) {
        D_00A97CB8 |= 1;
        D_00A77314 = func_00660AC0(0);
    }
    D_007EC9D8 = func_00688905(16, D_00A97DAC);
    D_007EC9C8 = func_00688905(22, D_00A97DAC);
    if (!local_8->f02) {
        local_8->f08 = 0;
        local_8->f06 = 0;
        local_8->f04 = 0;
    }
    local_4i = local_8->f02;
    if (local_4i < 0) {
        local_Cb = (local_4i << 12) / 0;
        D_007EC9E8 = 0x7000;
    } else {
        local_4i = local_4i;
        if (local_4i < 15) {
            local_Cb = (local_4i << 12) / 15;
            D_007EC9E8 = (local_Cb * -0x7000 >> 12) + 0x7000;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)D_00A97D70);
    func_006631C7((S_00660E0B_8 *)D_00A97D70);
    func_0066298C((P_009E5084 *)((int)local_8 + 4), (P_00A21A58 *)D_007EC9FA, (int *)((int)D_00A77314 + 40));
    func_00663133((S_00663133_8 *)&D_007EC9E8);
    func_006631C7((S_00660E0B_8 *)&D_007EC9E8);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC9C8, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00663133((S_00663133_8 *)D_007ECA08);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EC9D8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x0048B8FD ff7 func_0048B8FD */
void func_0048B8FD(int arg0)
{
    int local_8a;
    int unused_4m;

    if (!(D_00A97C40 & 1)) {
        D_00A97C40 |= 1;
        D_00A97BF4 = (P_009E5084 *)func_00660AC0(0);
    }
    if (arg0 < 45) {
        local_8a = (arg0 << 12) / 45;
        local_8a = func_004847CF(local_8a, -511);
        D_00A97BF4->f00 = 0 * local_8a >> 12;
        D_00A97BF4->f02 = local_8a * 0x400 >> 12;
        D_00A97BF4->f04 = 0 * local_8a >> 12;
    } else {
        arg0 -= 45;
        if (arg0 < 45) {
            local_8a = (arg0 << 12) / 45;
            local_8a = func_004847CF(local_8a, 767);
            D_00A97BF4->f00 = 0 * local_8a >> 12;
            D_00A97BF4->f02 = (local_8a * 0x400 >> 12) + 0x400;
            D_00A97BF4->f04 = local_8a * 512 >> 12;
        } else {
            arg0 -= 45;
            if (arg0 < 45) {
                local_8a = (arg0 << 12) / 45;
                local_8a = func_004847CF(local_8a, -0x3ff);
                D_00A97BF4->f00 = local_8a * 0x600 >> 12;
                D_00A97BF4->f02 = (local_8a * 0x400 >> 12) + 0x800;
                D_00A97BF4->f04 = (local_8a * -768 >> 12) + 512;
            } else {
                arg0 -= 45;
                local_8a = (arg0 << 12) / 45;
                local_8a = func_004847CF(local_8a, 767);
                D_00A97BF4->f00 = (local_8a * -0x600 >> 12) + 0x600;
                D_00A97BF4->f02 = (local_8a * 0x400 >> 12) + 0xc00;
                D_00A97BF4->f04 = (local_8a * 256 >> 12) - 256;
            }
        }
    }
    D_00A97BF4->f04 = 0;
    D_00A97BF4->f00 = 0;
    func_00662598(D_00A97BF4, (S_005D2B8F_C *)((int)D_00A97BF4 + 8));
    D_00A97BF4->f22 = 0;
    D_00A97BF4->f1E = 0;
    D_00A97BF4->f1A = 0;
    func_00661945((S_005D2B8F_C *)((int)D_00A97BF4 + 8), D_00A97D70, (S_00660E0B_8 *)D_00A97D70);
}

/* @draft 0x0048BB6C ff7 func_0048BB6C */
void func_0048BB6C(void)
{
    int local_18;
    S_004FAA1C_m14 *local_14g;
    int local_10e;
    S_0048BB6C_mC *local_Cg;
    S_0048BB6C_m8 *local_8g;
    int local_4i;

    local_8g = (S_0048BB6C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cg = (S_0048BB6C_mC *)D_00BD78EC;
    if (!(D_00A97B98 & 1)) {
        D_00A97B98 |= 1;
        D_00A97CD0 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        local_4i = local_8g->f02;
        if (local_4i < 264) {
        } else {
            local_4i -= 264;
            if (local_4i < 25) {
                if (!local_4i) {
                    local_14g = func_005BFA10(1);
                    func_006617FF((S_005D2B8F_C *)D_00A76B18, (P_009E5084 *)&D_00A97C38, D_00A97CD0);
                    local_14g->f04 = D_00A97CD0->f00 + D_00A76B2A;
                    local_14g->f06 = D_00A97CD0->f02 + D_00A76B2E;
                    local_14g->f08 = D_00A97CD0->f04 + D_00A76B32;
                    local_14g->f10 = D_00A97B92;
                    local_Cg->f06 = 16;
                }
                D_00A97CD0->f04 = 0;
                D_00A97CD0->f00 = 0;
                D_00A97CD0->f02 = 0x1000;
                if (local_4i > 1) {
                    func_00662598((P_009E5084 *)D_00A97CD0, (S_005D2B8F_C *)((int)D_00A97CD0 + 8));
                    D_00A97CD0->f00 = 40;
                    D_00A97CD0->f02 = 0xff38;
                    D_00A97CD0->f04 = 0xfe98;
                    func_006617FF((S_005D2B8F_C *)((int)D_00A97CD0 + 8), (P_009E5084 *)D_00A97CD0, D_00A97CD0);
                    D_00A97C38 += D_00A97CD0->f00;
                    D_00A97C3A += D_00A97CD0->f02;
                    D_00A97C3C += D_00A97CD0->f04;
                }
                local_10e = (local_4i << 12) / 25;
                local_Cg->f06 = (local_10e * 496 >> 12) + 16;
            } else {
                local_4i -= 25;
                if (local_4i < 55) {
                    local_18 = local_4i;
                    if (!local_4i) {
                        local_Cg->f06 = 512;
                    }
                    if (local_4i < 15) {
                        local_10e = (local_4i << 12) / 15;
                        local_10e = func_004847CF(local_10e, -511);
                        local_10e = (local_10e * -0xc00 >> 12) + 0x1000;
                    } else {
                        local_4i -= 15;
                        if (local_4i < 20) {
                            local_10e = (local_4i << 12) / 20;
                            local_Cg->f160 = D_00A97B92 + ((D_00A97B92 - 0x800 - D_00A97B92) * local_10e >> 12);
                            local_10e = 0x400;
                        } else {
                            local_4i -= 20;
                            local_10e = (local_4i << 12) / 20;
                            local_10e = func_004847CF(local_10e, 511);
                            local_10e = (local_10e * -0x400 >> 12) + 0x400;
                            local_Cg->f160 = D_00A97B92 - 0x800;
                        }
                    }
                    D_00A97CD0->f04 = 0;
                    D_00A97CD0->f00 = 0;
                    D_00A97CD0->f02 = local_Cg->f160 - D_00A97B92;
                    func_00662598((P_009E5084 *)D_00A97CD0, (S_005D2B8F_C *)((int)D_00A97CD0 + 8));
                    D_00A97CD0->f00 = 40;
                    D_00A97CD0->f02 = 0xff38;
                    D_00A97CD0->f04 = 0xfe98;
                    func_006617FF((S_005D2B8F_C *)((int)D_00A97CD0 + 8), (P_009E5084 *)D_00A97CD0, D_00A97CD0);
                    local_10e = (local_18 << 12) / 55;
                    local_10e = 0x1000 - func_004847CF(local_10e, 704);
                    D_00A97C38 += D_00A97CD0->f00 * local_10e >> 12;
                    D_00A97C3A += D_00A97CD0->f02 * local_10e >> 12;
                    D_00A97C3C += D_00A97CD0->f04 * local_10e >> 12;
                } else {
                    local_4i -= 55;
                    if (local_4i < 50) {
                        if (!local_4i) {
                            D_00A97C38 = 0;
                            D_00A97C3A = 0xd9ea;
                            D_00A97C3C = 0xd6fc;
                            local_Cg->f06 = 0x1000;
                        }
                    } else {
                        local_4i -= 50;
                        if (local_4i < 120) {
                            if (!local_4i) {
                                local_Cg->f28 = 255;
                                local_Cg->f29 = 255;
                                local_Cg->f2A = 255;
                                local_Cg->f06 = 512;
                            }
                            local_10e = (func_00661FF8((local_4i << 12) / 8) + 0x1000) / 2;
                            local_Cg->f14 = local_10e * 0x400 >> 12;
                            if (local_4i == 45) {
                                local_Cg->f06 = 0x1000;
                            }
                        } else {
                            local_4i -= 120;
                            if (local_4i < 15) {
                                if (!local_4i) {
                                    local_Cg->f14 = 0;
                                }
                            } else {
                                local_4i -= 15;
                                if (local_4i < 35) {
                                    if (!local_4i) {
                                        D_00A97C38 = 0;
                                        D_00A97C3A = 0xd8be;
                                        D_00A97C3C = 0xd666;
                                        local_Cg->f15E = 384;
                                        local_Cg->f06 = 512;
                                    }
                                    if (local_4i == 34) {
                                        func_005BFA10(2);
                                        local_8g->f00 = 0xffff;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        func_006617FF((S_005D2B8F_C *)D_00A76B18, (P_009E5084 *)&D_00A97C38, D_00A97CD0);
        local_Cg->f166 = D_00A97CD0->f00 + D_00A76B2A;
        local_Cg->f168 = D_00A97CD0->f02 + D_00A76B2E;
        local_Cg->f16A = D_00A97CD0->f04 + D_00A76B32;
        local_8g->f02++;
    }
}
