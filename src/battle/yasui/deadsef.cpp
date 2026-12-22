#include "game.h"

/* @draft 0x00451F90 ff7 func_00451F90 */
void func_00451F90(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A29FDC) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_007D8CC0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/LASTBOSS", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A29FDC, local_18e);
        func_0073F54D(D_007D8CB8);
    }
}

/* @draft 0x00452031 ff7 func_00452031 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00452031(int arg0, int arg1)
{
    memset((char *)&D_00A21A68, 0, 30);
    D_00A21A78 = 0x1000;
    D_00A21A70 = D_00A21A78;
    D_00A21A68 = D_00A21A70;
    D_00A21AAC = 0;
    D_00A21AAA = D_00A21AAC;
    D_00A21AA8 = D_00A21AAA;
    *(Block30 *)D_00A29FB8 = *(Block30 *)&D_00A21A68;
    D_00A0EA78 = 0;
    D_00A29FD8 = 0;
    D_00A21A4C = 0;
    func_00451F90();
    D_00A21A50 = func_00455690();
    func_004520E0(arg0, arg1);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004520E0 ff7 func_004520E0 */
void func_004520E0(int arg0, int arg1)
{
    int local_4i;

    func_005D2D70(4, D_00BD9403, (P_00BADF18 *)&D_00A21A98);
    D_00A21AA8 = D_00A21A98;
    D_00A21A7A = D_00A21AA8;
    D_00A21AAA = D_00A21A9A;
    D_00A21A7E = D_00A21AAA;
    D_00A21AAC = D_00A21A9C;
    D_00A21A82 = D_00A21AAC;
    func_005BEBC0((int)func_004533C0);
    for (local_4i = 0; local_4i < 3; local_4i++) {
        D_00BD2828[local_4i].f25 |= 2;
        D_00BD2828[local_4i].f25 |= 4;
    }
    func_004521DD((int)D_007D8D38, (int)&D_00A21A68, 0);
    D_00BEC99C = 1;
    func_005BFF63(33, 64, 0);
}

/* @draft 0x004521DD ff7 func_004521DD */
void func_004521DD(int arg0, int arg1, s16 arg2)
{
    S_004521DD_m4 *local_4i;

    local_4i = (S_004521DD_m4 *)(func_005BEBC0((int)func_0045221D) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x0045221D ff7 func_0045221D */
void func_0045221D(void)
{
    s16 local_130n;
    int unused_12Cn[66];
    int local_24f;
    S_0045221D_m20 *local_20g;
    int unused_1Cb;
    P_009E5084 *local_18b;
    int local_14p;
    int local_10a;
    S_0045221D_mC *local_Cj;
    S_0045221D_m8 *local_8h;
    int local_4i;

    local_Cj = (S_0045221D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18b = (P_009E5084 *)func_00660AC0(0);
    local_20g = (S_0045221D_m20 *)((int)local_18b + 8);
    local_8h = (S_0045221D_m8 *)((int)local_20g + 8);
    local_24f = (int)local_8h + 16;
    if (!D_00DB2454) {
        if (!local_Cj->f02) {
            D_00A21AB2 = 0;
            D_00A21A22 = 0;
            D_00A21ABC = 0xffff;
            D_00A21A2C = 0xffff;
            local_Cj->f02 = 1;
        }
        while (!D_00A21AB2 || !D_00A21A22) {
            local_130n = *local_Cj->f0C;
            local_Cj->f0C++;
            if (local_130n & 0x40) {
                D_00A21A60 = (P_00A21A60 *)&D_00A21AB0;
                D_00A21A90 = (P_00A21A90 *)&D_00A21A20;
            } else {
                D_00A21A60 = (P_00A21A60 *)&D_00A21A20;
                D_00A21A90 = (P_00A21A90 *)&D_00A21AB0;
            }
            D_00A21A60->f00 = local_130n & ~0xc0;
            switch ((u32)D_00A21A60->f00) {
            case 0:
                D_00A21A60->f02 = func_004531CF((int *)((int)local_Cj + 12));
                break;
            case 1:
                D_00A21A60->f10 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A21A60->f12 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A21A60->f14 = *local_Cj->f0C;
                local_Cj->f0C++;
                break;
            case 2:
                D_00A21A60->f02 = func_004531CF((int *)((int)local_Cj + 12));
                D_00A21A60->f20 = (*local_Cj->f0C - D_00A21A60->f10) / D_00A21A60->f02;
                local_Cj->f0C++;
                D_00A21A60->f22 = (*local_Cj->f0C - D_00A21A60->f12) / D_00A21A60->f02;
                local_Cj->f0C++;
                D_00A21A60->f24 = (*local_Cj->f0C - D_00A21A60->f14) / D_00A21A60->f02;
                local_Cj->f0C++;
                break;
            case 3:
                local_18b->f00 = D_00A21A90->f10 - D_00A21A60->f10;
                local_18b->f02 = D_00A21A90->f12 - D_00A21A60->f12;
                local_18b->f04 = D_00A21A90->f14 - D_00A21A60->f14;
                D_00A21A60->f04 = func_006631F6(local_18b->f00 * local_18b->f00 + local_18b->f02 * local_18b->f02 + local_18b->f04 * local_18b->f04);
                *(Block8 *)((char *)D_00A21A60 + 24) = *(Block8 *)((char *)D_00A21A60 + 16);
                D_00A21A60->f02 = func_004531CF((int *)((int)local_Cj + 12));
                local_18b->f00 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18b->f02 = *local_Cj->f0C;
                local_Cj->f0C++;
                local_18b->f04 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A21A60->f20 = (local_18b->f00 - D_00A21A60->f10) / D_00A21A60->f02;
                D_00A21A60->f22 = (local_18b->f02 - D_00A21A60->f12) / D_00A21A60->f02;
                D_00A21A60->f24 = (local_18b->f04 - D_00A21A60->f14) / D_00A21A60->f02;
                switch (D_00A21A90->f00) {
                case 2:
                    local_20g->f00 = D_00A21A90->f10 + D_00A21A90->f20 * D_00A21A60->f02;
                    local_20g->f02 = D_00A21A90->f12 + D_00A21A90->f22 * D_00A21A60->f02;
                    local_20g->f04 = D_00A21A90->f14 + D_00A21A90->f24 * D_00A21A60->f02;
                    break;
                default:
                    local_20g->f00 = D_00A21A90->f10;
                    local_20g->f02 = D_00A21A90->f12;
                    local_20g->f04 = D_00A21A90->f14;
                }
                local_18b->f00 -= local_20g->f00;
                local_18b->f02 -= local_20g->f02;
                local_18b->f04 -= local_20g->f04;
                D_00A21A60->f08 = (func_006631F6(local_18b->f00 * local_18b->f00 + local_18b->f02 * local_18b->f02 + local_18b->f04 * local_18b->f04) - D_00A21A60->f04) / D_00A21A60->f02;
                break;
            case 4:
                D_00A21A60->f02 = func_004531CF((int *)((int)local_Cj + 12));
                local_18b->f00 = *local_Cj->f0C - D_00A21A60->f10;
                local_Cj->f0C++;
                local_18b->f02 = *local_Cj->f0C - D_00A21A60->f12;
                local_Cj->f0C++;
                local_18b->f04 = *local_Cj->f0C - D_00A21A60->f14;
                local_Cj->f0C++;
                D_00A21A60->f18 = (local_18b->f00 - D_00A21A60->f20 * D_00A21A60->f02) * 2 / (D_00A21A60->f02 * D_00A21A60->f02);
                D_00A21A60->f1A = (local_18b->f02 - D_00A21A60->f22 * D_00A21A60->f02) * 2 / (D_00A21A60->f02 * D_00A21A60->f02);
                D_00A21A60->f1C = (local_18b->f04 - D_00A21A60->f24 * D_00A21A60->f02) * 2 / (D_00A21A60->f02 * D_00A21A60->f02);
                break;
            case 5:
                D_00A21A60->f02 = func_004531CF((int *)((int)local_Cj + 12));
                D_00A21A60->f28 = *local_Cj->f0C;
                local_Cj->f0C++;
                D_00A21A60->f04 = 0;
                D_00A21A60->f08 = 0x1000 / D_00A21A60->f02;
                D_00A21A60->f18 = D_00A21A60->f10;
                D_00A21A60->f1A = D_00A21A60->f12;
                D_00A21A60->f1C = D_00A21A60->f14;
                D_00A21A60->f20 = *local_Cj->f0C - D_00A21A60->f10;
                local_Cj->f0C++;
                D_00A21A60->f22 = *local_Cj->f0C - D_00A21A60->f12;
                local_Cj->f0C++;
                D_00A21A60->f24 = *local_Cj->f0C - D_00A21A60->f14;
                local_Cj->f0C++;
                break;
            case 6:
                if (!(D_00A21A60->f0C = *local_Cj->f0C++)) {
                    D_00A21A60->f0C = local_Cj->f14;
                }
                D_00A21A60->f0E = *local_Cj->f0C;
                local_Cj->f0C++;
                func_004532F5(D_00A21A60->f0C, D_00A21A60->f0E, (S_004532F5_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                D_00A21A60->f10 -= local_18b->f00;
                D_00A21A60->f12 -= local_18b->f02;
                D_00A21A60->f14 -= local_18b->f04;
                break;
            case 7:
                func_004532F5(D_00A21A60->f0C, D_00A21A60->f0E, (S_004532F5_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                D_00A21A60->f10 += local_18b->f00;
                D_00A21A60->f12 += local_18b->f02;
                D_00A21A60->f14 += local_18b->f04;
                D_00A21A60->f0C = 0xffff;
                break;
            case 9:
                D_00A21A60->f02 = func_004531CF((int *)((int)local_Cj + 12));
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
        D_00A21A60 = (P_00A21A60 *)&D_00A21AB0;
        D_00A21A90 = (P_00A21A90 *)&D_00A21A20;
        for (local_14p = 0; local_14p < 2; local_14p++) {
            switch ((u32)D_00A21A60->f00) {
            case 0:
                break;
            case 4:
                D_00A21A60->f20 += D_00A21A60->f18;
                D_00A21A60->f22 += D_00A21A60->f1A;
                D_00A21A60->f24 += D_00A21A60->f1C;
            case 2:
                D_00A21A60->f10 += D_00A21A60->f20;
                D_00A21A60->f12 += D_00A21A60->f22;
                D_00A21A60->f14 += D_00A21A60->f24;
                break;
            case 3:
                D_00A21A60->f18 += D_00A21A60->f20;
                D_00A21A60->f1A += D_00A21A60->f22;
                D_00A21A60->f1C += D_00A21A60->f24;
                D_00A21A60->f04 += D_00A21A60->f08;
                *(int *)local_8h = D_00A21A90->f10 - D_00A21A60->f18;
                *(int *)((char *)local_8h + 4) = D_00A21A90->f12 - D_00A21A60->f1A;
                *(int *)((char *)local_8h + 8) = D_00A21A90->f14 - D_00A21A60->f1C;
                func_00663433((P_00A21A58 *)local_8h, local_18b);
                D_00A21A60->f10 = D_00A21A90->f10 - (local_18b->f00 * D_00A21A60->f04 >> 12);
                D_00A21A60->f12 = D_00A21A90->f12 - (local_18b->f02 * D_00A21A60->f04 >> 12);
                D_00A21A60->f14 = D_00A21A90->f14 - (local_18b->f04 * D_00A21A60->f04 >> 12);
                break;
            case 5:
                D_00A21A60->f04 += D_00A21A60->f08;
                local_4i = D_00A21A60->f04;
                local_4i = func_00453209(local_4i, D_00A21A60->f28);
                D_00A21A60->f10 = D_00A21A60->f18 + (D_00A21A60->f20 * local_4i >> 12);
                D_00A21A60->f12 = D_00A21A60->f1A + (D_00A21A60->f22 * local_4i >> 12);
                D_00A21A60->f14 = D_00A21A60->f1C + (D_00A21A60->f24 * local_4i >> 12);
            }
            D_00A21A60->f02--;
            D_00A21A60 = (P_00A21A60 *)&D_00A21A20;
            D_00A21A90 = (P_00A21A90 *)&D_00A21AB0;
        }
    }
    if (local_Cj->f10) {
        if (D_00A21AB0 != 9) {
            func_00663133(local_Cj->f10);
            func_006631C7((S_00660E0B_8 *)local_Cj->f10);
            if (D_00A21ABC == -1) {
                func_0066298C((P_009E5084 *)&D_00A21AC0, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            } else {
                func_004532F5(D_00A21ABC, D_00A21ABE, (S_004532F5_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                local_18b->f00 += D_00A21AC0;
                local_18b->f02 += D_00A21AC2;
                local_18b->f04 += D_00A21AC4;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
                func_0066298C(local_18b, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            }
            D_00BE3808 = local_8h->f00;
            D_00BE380A = local_8h->f04;
            D_00BE380C = local_8h->f08;
        }
        if (D_00A21A20 != 9) {
            if (D_00A21A2C == -1) {
                func_0066298C((P_009E5084 *)&D_00A21A30, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            } else {
                func_004532F5(D_00A21A2C, D_00A21A2E, (S_004532F5_10 *)local_Cj->f10, (P_00BADF18 *)local_18b);
                local_18b->f00 += D_00A21A30;
                local_18b->f02 += D_00A21A32;
                local_18b->f04 += D_00A21A34;
                func_00663133(local_Cj->f10);
                func_006631C7((S_00660E0B_8 *)local_Cj->f10);
                func_0066298C(local_18b, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            }
            D_00BEC850 = local_8h->f00;
            D_00BEC852 = local_8h->f04;
            D_00BEC854 = local_8h->f08;
        }
    } else {
        if (D_00A21AB0 != 9) {
            *(int *)&D_00BE3808 = D_00A21AC0;
            *(int *)&D_00BE380C = D_00A21AC4;
        }
        if (D_00A21A20 != 9) {
            *(int *)&D_00BEC850 = D_00A21A30;
            *(int *)&D_00BEC854 = D_00A21A34;
        }
    }
}

/* @draft 0x004531CF ff7 func_004531CF */
s16 func_004531CF(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00A21A06[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00453209 ff7 func_00453209 */
int func_00453209(int arg0, int arg1)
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

/* @draft 0x004532F5 ff7 func_004532F5 */
void func_004532F5(int arg0, int arg1, S_004532F5_10 *arg2, P_00BADF18 *arg3)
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

/* @draft 0x004533C0 ff7 func_004533C0 */
void func_004533C0(void)
{
    int local_10i;
    int local_Cd;
    S_004533C0_m8 *local_8e;
    int local_4i;

    local_8e = (S_004533C0_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_8e->f02;
        if (local_4i < 200) {
            if (!local_4i) {
                D_00BF7578 = 0;
                D_00BF7579 = 0;
                D_00BF757A = 0;
                func_005BFBD5(0x400, 10);
                D_00BE3C4C |= 2;
                func_005BEBC0((int)func_00454F7C);
                D_00BD9400 = 255;
                D_00BD9401 = 255;
                D_00BD9402 = 255;
                D_00BD93EC = 0;
            }
            if (local_4i == 60) {
                func_005BEBC0((int)func_00455040);
            }
            if (local_4i == 60) {
                func_005BEBC0((int)func_0045539E);
            }
            if (local_4i == 199) {
                func_00453655();
                D_00BD93FD |= 2;
                D_00BD93FD |= 4;
                D_00BE3C4C &= 0xfffd;
            }
            D_00BD93EC = (func_00661FF8((local_4i << 12) * 3 / 200 + 0xc00) + 0x1000) / 2 * 0x800 >> 12;
        } else {
            local_4i -= 200;
            if (local_4i < 510) {
                if (!local_4i) {
                    local_10i = func_005BEBC0((int)func_00453F2F) * 32 + (int)&D_00BECDC8[0].f00;
                }
                if (local_4i == 450) {
                    func_005BED02((int)func_00455605);
                }
            } else {
                D_00BD93FD &= 0xfd;
                D_00BD93FD |= 4;
                for (local_Cd = 0; local_Cd < 3; local_Cd++) {
                    D_00BD2828[local_Cd].f25 &= 0xfd;
                    D_00BD2828[local_Cd].f25 |= 4;
                }
                D_00BEC99C = 0;
                local_8e->f00 = 0xffff;
                func_0065F610((int)D_00A29FA8, "C:\\FF7\\src\\battle\\yasui\\deadsef.cpp", 719);
                func_0065F610((int)D_00A21A50, "C:\\FF7\\src\\battle\\yasui\\deadsef.cpp", 720);
                D_00A29FA8 = 0;
                D_00A21A50 = 0;
                func_0073BF7B(730, 15);
                func_0073BF7B(731, 15);
            }
        }
        local_8e->f02++;
    }
}

/* @draft 0x00453655 ff7 func_00453655 */
void func_00453655(void)
{
    S_00453655_m2C *local_2Cl;
    int local_28e[8];
    int local_8e;
    int local_4i;

    local_2Cl = (S_00453655_m2C *)D_00BD93D8;
    local_8e = 0;
    for (local_4i = 0; local_4i < local_2Cl->f10; local_4i++) {
        if (*(int *)((char *)D_00A21A50 + local_4i * 4)) {
            func_00429328(4, local_4i + 1, (S_00663133_8 *)((int)local_2Cl + local_4i * 52 + 372));
            func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)((int)local_2Cl + local_4i * 52 + 372), (S_00663133_8 *)(int)local_28e);
            func_00663133((S_00663133_8 *)(int)local_28e);
            func_006631C7((S_00660E0B_8 *)(int)local_28e);
            local_8e = func_00453799((int *)*(int *)((char *)D_00A21A50 + local_4i * 4), local_8e);
        }
    }
    for (local_4i = 0; local_4i < 0x97c; local_4i++) {
        D_00A266C0[local_4i].f00 = (D_00A21AE0[local_4i].f04 + rand() % 200 + 0xe74) * 450 / 0xe74;
        D_00A266C0[local_4i].f02 = -(rand() % 5);
        D_00A28CB0[local_4i] = 0;
    }
}

/* @draft 0x00453799 ff7 func_00453799 */
int func_00453799(int *arg0, int arg1)
{
    int local_24k;
    int local_20i;
    s16 *local_1Cj;
    int unused_18o;
    int local_14c;
    int unused_10k;
    int local_Cj;
    int unused_8l[2];

    if (!(D_00A21AA0 & 1)) {
        D_00A21AA0 |= 1;
        D_00A21A58 = func_00660AC0(192);
    }
    local_Cj = (int)arg0 + 4;
    local_1Cj = (s16 *)(local_Cj + *arg0);
    local_14c = *local_1Cj;
    local_1Cj += 2;
    for (local_20i = 0; local_20i < local_14c; local_20i++) {
        for (local_24k = 0; local_24k < 3; local_24k++) {
            func_0066298C((P_009E5084 *)(local_Cj + local_1Cj[local_24k]), (P_00A21A58 *)((int)D_00A21A58 + local_24k * 16), (int *)((int)D_00A21A58 + 64));
        }
        D_00A21AE0[arg1].f00 = (D_00A21A58->f00 + (int)D_00A21A58->f10 + (int)D_00A21A58->f20) / 3;
        D_00A21AE0[arg1].f02 = (D_00A21A58->f04 + D_00A21A58->f14 + D_00A21A58->f24) / 3;
        D_00A21AE0[arg1].f04 = (D_00A21A58->f08 + (int)D_00A21A58->f18 + D_00A21A58->f28) / 3;
        for (local_24k = 0; local_24k < 3; local_24k++) {
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8) = *(int *)((char *)D_00A21A58 + local_24k * 16) - D_00A21AE0[arg1].f00;
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8 + 2) = *(int *)((char *)D_00A21A58 + local_24k * 16 + 4) - D_00A21AE0[arg1].f02;
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8 + 4) = *(int *)((char *)D_00A21A58 + local_24k * 16 + 8) - D_00A21AE0[arg1].f04;
        }
        local_1Cj += 8;
        arg1++;
    }
    local_14c = *local_1Cj;
    local_1Cj += 2;
    for (local_20i = 0; local_20i < local_14c; local_20i++) {
        for (local_24k = 0; local_24k < 4; local_24k++) {
            func_0066298C((P_009E5084 *)(local_Cj + local_1Cj[local_24k]), (P_00A21A58 *)((int)D_00A21A58 + local_24k * 16), (int *)((int)D_00A21A58 + 64));
        }
        D_00A21AE0[arg1].f00 = (D_00A21A58->f00 + (int)D_00A21A58->f10 + (int)D_00A21A58->f20 + D_00A21A58->f30) / 4;
        D_00A21AE0[arg1].f02 = (D_00A21A58->f04 + D_00A21A58->f14 + D_00A21A58->f24 + D_00A21A58->f34) / 4;
        D_00A21AE0[arg1].f04 = (D_00A21A58->f08 + (int)D_00A21A58->f18 + D_00A21A58->f28 + D_00A21A58->f38) / 4;
        for (local_24k = 0; local_24k < 4; local_24k++) {
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8) = *(int *)((char *)D_00A21A58 + local_24k * 16) - D_00A21AE0[arg1].f00;
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8 + 2) = *(int *)((char *)D_00A21A58 + local_24k * 16 + 4) - D_00A21AE0[arg1].f02;
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8 + 4) = *(int *)((char *)D_00A21A58 + local_24k * 16 + 8) - D_00A21AE0[arg1].f04;
        }
        local_1Cj += 10;
        arg1++;
    }
    local_14c = *local_1Cj;
    local_1Cj += 2;
    for (local_20i = 0; local_20i < local_14c; local_20i++) {
        for (local_24k = 0; local_24k < 3; local_24k++) {
            func_0066298C((P_009E5084 *)(local_Cj + local_1Cj[local_24k]), (P_00A21A58 *)((int)D_00A21A58 + local_24k * 16), (int *)((int)D_00A21A58 + 64));
        }
        D_00A21AE0[arg1].f00 = (D_00A21A58->f00 + (int)D_00A21A58->f10 + (int)D_00A21A58->f20) / 3;
        D_00A21AE0[arg1].f02 = (D_00A21A58->f04 + D_00A21A58->f14 + D_00A21A58->f24) / 3;
        D_00A21AE0[arg1].f04 = (D_00A21A58->f08 + (int)D_00A21A58->f18 + D_00A21A58->f28) / 3;
        for (local_24k = 0; local_24k < 3; local_24k++) {
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8) = *(int *)((char *)D_00A21A58 + local_24k * 16) - D_00A21AE0[arg1].f00;
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8 + 2) = *(int *)((char *)D_00A21A58 + local_24k * 16 + 4) - D_00A21AE0[arg1].f02;
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8 + 4) = *(int *)((char *)D_00A21A58 + local_24k * 16 + 8) - D_00A21AE0[arg1].f04;
        }
        local_1Cj += 10;
        arg1++;
    }
    local_14c = *local_1Cj;
    local_1Cj += 2;
    for (local_20i = 0; local_20i < local_14c; local_20i++) {
        for (local_24k = 0; local_24k < 4; local_24k++) {
            func_0066298C((P_009E5084 *)(local_Cj + local_1Cj[local_24k]), (P_00A21A58 *)((int)D_00A21A58 + local_24k * 16), (int *)((int)D_00A21A58 + 64));
        }
        D_00A21AE0[arg1].f00 = (D_00A21A58->f00 + (int)D_00A21A58->f10 + (int)D_00A21A58->f20 + D_00A21A58->f30) / 4;
        D_00A21AE0[arg1].f02 = (D_00A21A58->f04 + D_00A21A58->f14 + D_00A21A58->f24 + D_00A21A58->f34) / 4;
        D_00A21AE0[arg1].f04 = (D_00A21A58->f08 + (int)D_00A21A58->f18 + D_00A21A58->f28 + D_00A21A58->f38) / 4;
        for (local_24k = 0; local_24k < 4; local_24k++) {
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8) = *(int *)((char *)D_00A21A58 + local_24k * 16) - D_00A21AE0[arg1].f00;
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8 + 2) = *(int *)((char *)D_00A21A58 + local_24k * 16 + 4) - D_00A21AE0[arg1].f02;
            *(s16 *)((char *)D_00A0EA80 + arg1 * 32 + local_24k * 8 + 4) = *(int *)((char *)D_00A21A58 + local_24k * 16 + 8) - D_00A21AE0[arg1].f04;
        }
        local_1Cj += 12;
        arg1++;
    }
    return arg1;
}

/* @draft 0x00453F2F ff7 func_00453F2F */
void func_00453F2F(void)
{
    S_00453F2F_m18 *local_18;
    int local_14g;
    int local_10e;
    S_00453F2F_mC *local_Cg;
    int local_8g;
    int local_4i;

    local_Cg = (S_00453F2F_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A21A5C & 1)) {
        D_00A21A5C |= 1;
        D_00A21A54 = func_00660AC0(0);
    }
    if (!D_00DB2454) {
        func_00454C56(local_Cg->f02);
    }
    local_10e = (int)&D_00A0EA80[0].f00;
    local_8g = (int)&D_00A21AE0[0].f00;
    local_4i = (int)&D_00A28CB0[0];
    local_18 = (S_00453F2F_m18 *)D_00BD93D8;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00A29FB8, (S_00660E0B_8 *)D_00A21A54);
    func_00663133((S_00663133_8 *)D_00A21A54);
    func_006631C7((S_00660E0B_8 *)D_00A21A54);
    func_00666D40();
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(2, D_00A29FDC));
    func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(3, D_00A29FDC));
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(4, D_00A29FDC));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(5, D_00A29FDC));
    func_00662E1F(255, 255, 255);
    for (local_14g = 0; local_14g < local_18->f10; local_14g++) {
        D_007D8D70 = (S_00428FFC_mC *)*(int *)((char *)D_00A21A50 + local_14g * 4);
        if (D_007D8D70) {
            D_00BEC990 = func_00454137((S_00454137_8 *)&D_007D8D70, D_00BD27D8 + 112, 12, (int)D_00BEC990, (int *)(int)&local_10e, (int *)(int)&local_8g, (int *)(int)&local_4i);
        }
    }
    if (!D_00DB2454) {
        D_00A29FD2 -= 30;
        D_00A21AAC -= 30;
        local_Cg->f02++;
        if (local_Cg->f02 >= 510) {
            local_Cg->f00 = 0xffff;
        }
    }
}

/* @draft 0x00454137 ff7 func_00454137 */
S_0044246C_m50 *func_00454137(S_00454137_8 *arg0, int arg1, int arg2, int arg3, int *arg4, int *arg5, int *arg6)
{
    int local_58i;
    S_00454137_m54 *local_54j;
    s16 *local_50g;
    int unused_4Ce;
    S_00454137_m48 *local_48e;
    int local_44f;
    S_00454137_m40 *local_40;
    S_00454137_m3C *local_3Ch;
    S_00454137_m38 *local_38d;
    S_00454137_m34 *local_34b;
    int local_30c[2];
    S_00454137_m28 *local_28p;
    int local_24a[2];
    int local_1Ca;
    int unused_18i;
    int local_14;
    s16 local_10m;
    int unused_Cp[3];

    if (!(D_00A29FB0 & 1)) {
        D_00A29FB0 |= 1;
        D_00A21A8C = (P_00A9D7E0 *)func_00660AC0(192);
    }
    local_14 = (int)arg0->f00 + 4;
    local_3Ch = (S_00454137_m3C *)(local_14 + *arg0->f00);
    local_40 = (S_00454137_m40 *)*arg4;
    local_38d = (S_00454137_m38 *)*arg5;
    local_50g = (s16 *)*arg6;
    local_48e = (S_00454137_m48 *)func_00666D07();
    local_1Ca = local_3Ch->f00;
    *(int *)&local_3Ch += 2;
    local_10m = local_3Ch->f00 & 0x19f | arg0->f0C;
    *(int *)&local_3Ch += 2;
    for (local_44f = 0; local_44f < local_1Ca; local_44f++) {
        D_00A21A8C->f00 = local_40->f00 + local_38d->f00;
        D_00A21A8C->f02 = local_40->f02 + local_38d->f02;
        D_00A21A8C->f04 = local_40->f04 + local_38d->f04;
        D_00A21A8C->f08 = local_40->f08 + local_38d->f00;
        D_00A21A8C->f0A = local_40->f0A + local_38d->f02;
        D_00A21A8C->f0C = local_40->f0C + local_38d->f04;
        D_00A21A8C->f10 = local_40->f10 + local_38d->f00;
        D_00A21A8C->f12 = local_40->f12 + local_38d->f02;
        D_00A21A8C->f14 = local_40->f14 + local_38d->f04;
        func_0066749B(D_00A21A8C, (P_00A488B4 *)((int)D_00A21A8C + 8), (P_00A488B4 *)((int)D_00A21A8C + 16));
        func_006674CD();
        local_40++;
        local_38d++;
        func_0066750E((int *)(int)local_30c);
        if (!(local_30c[0] & 0x60000)) {
            local_48e->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_58i);
            local_48e->f0C = local_3Ch->f08;
            local_48e->f14 = local_3Ch->f0C;
            local_48e->f1C = *(s16 *)((char *)local_3Ch + 14);
            local_48e->f16 = local_10m;
            if (arg0->f04 & 0x80) {
                local_24a[0] = local_3Ch->f06 & 0xff;
                local_24a[0] = local_24a[0] << 16 | 0x24000000 | local_24a[0] * 256 | local_24a[0];
                if (*local_50g) {
                    func_0066BCF7((S_0066BCF7_8 *)(int)local_24a, *local_50g, (P_00A76A28 *)((int)local_48e + 4));
                    *(u8 *)((char *)local_48e + 7) = 36;
                } else {
                    local_48e->f04 = local_24a[0];
                }
            } else {
                local_48e->f04 = local_24a[0] << 16 | 0x24000000 | local_24a[0] * 256 | local_24a[0];
            }
            if (arg0->f04 & 8) {
                *(u8 *)((char *)local_48e + 7) |= 2;
            }
            func_00669EEE((S_00669EEE_m64 *)local_48e);
        }
        local_50g++;
        *(int *)&local_3Ch += 16;
    }
    local_1Ca = local_3Ch->f00;
    *(int *)&local_3Ch += 4;
    local_54j = (S_00454137_m54 *)local_48e;
    for (local_44f = 0; local_44f < local_1Ca; local_44f++) {
        D_00A21A8C->f00 = local_40->f00 + local_38d->f00;
        D_00A21A8C->f02 = local_40->f02 + local_38d->f02;
        D_00A21A8C->f04 = local_40->f04 + local_38d->f04;
        D_00A21A8C->f08 = local_40->f08 + local_38d->f00;
        D_00A21A8C->f0A = local_40->f0A + local_38d->f02;
        D_00A21A8C->f0C = local_40->f0C + local_38d->f04;
        D_00A21A8C->f10 = local_40->f10 + local_38d->f00;
        D_00A21A8C->f12 = local_40->f12 + local_38d->f02;
        D_00A21A8C->f14 = local_40->f14 + local_38d->f04;
        func_0066749B(D_00A21A8C, (P_00A488B4 *)((int)D_00A21A8C + 8), (P_00A488B4 *)((int)D_00A21A8C + 16));
        func_006674CD();
        func_0066750E((int *)(int)local_30c);
        if (!(local_30c[0] & 0x60000)) {
            D_00A21A8C->f10 = local_40->f18 + local_38d->f00;
            D_00A21A8C->f12 = local_40->f1A + local_38d->f02;
            D_00A21A8C->f14 = local_40->f1C + local_38d->f04;
            func_006674EE((S_006670D7_8 *)((int)D_00A21A8C + 16));
            func_006674FB();
            func_0066752E((int *)(int)&local_58i);
            local_54j->f00 = 0x9000000;
            local_54j->f0C = local_3Ch->f08;
            local_54j->f14 = local_3Ch->f0C;
            local_54j->f1C = *(s16 *)((char *)local_3Ch + 14);
            local_54j->f24 = local_3Ch->f10;
            local_54j->f16 = local_10m;
            if (arg0->f04 & 0x80) {
                local_24a[0] = *(s16 *)((char *)local_3Ch + 18) & 0xff;
                local_24a[0] = local_24a[0] << 16 | 0x2c000000 | local_24a[0] * 256 | local_24a[0];
                if (*local_50g) {
                    func_0066BCF7((S_0066BCF7_8 *)(int)local_24a, *local_50g, (P_00A76A28 *)((int)local_54j + 4));
                    *(u8 *)((char *)local_54j + 7) = 44;
                } else {
                    local_54j->f04 = local_24a[0];
                }
            } else {
                local_24a[0] = arg0->f0A & 0xff;
                local_54j->f04 = local_24a[0] << 16 | 0x2c000000 | local_24a[0] * 256 | local_24a[0];
            }
            if (arg0->f04 & 8) {
                *(u8 *)((char *)local_54j + 7) |= 2;
            }
            func_00669EEE((S_00669EEE_m64 *)local_54j);
        }
        local_40++;
        local_38d++;
        local_50g++;
        *(int *)&local_3Ch += 20;
    }
    local_1Ca = local_3Ch->f00;
    *(int *)&local_3Ch += 4;
    local_28p = (S_00454137_m28 *)local_54j;
    for (local_44f = 0; local_44f < local_1Ca; local_44f++) {
        D_00A21A8C->f00 = local_40->f00 + local_38d->f00;
        D_00A21A8C->f02 = local_40->f02 + local_38d->f02;
        D_00A21A8C->f04 = local_40->f04 + local_38d->f04;
        D_00A21A8C->f08 = local_40->f08 + local_38d->f00;
        D_00A21A8C->f0A = local_40->f0A + local_38d->f02;
        D_00A21A8C->f0C = local_40->f0C + local_38d->f04;
        D_00A21A8C->f10 = local_40->f10 + local_38d->f00;
        D_00A21A8C->f12 = local_40->f12 + local_38d->f02;
        D_00A21A8C->f14 = local_40->f14 + local_38d->f04;
        func_0066749B(D_00A21A8C, (P_00A488B4 *)((int)D_00A21A8C + 8), (P_00A488B4 *)((int)D_00A21A8C + 16));
        func_006674CD();
        local_40++;
        local_38d++;
        func_0066750E((int *)(int)local_30c);
        if (!(local_30c[0] & 0x60000)) {
            local_28p->f00 = 0x6000000;
            func_0066752E((int *)(int)&local_58i);
            if (*local_50g) {
                func_0066BDE1((S_0066BCF7_8 *)((int)local_3Ch + 8), (S_0066BCF7_8 *)((int)local_3Ch + 12), (S_0066BCF7_8 *)((int)local_3Ch + 16), *local_50g, (P_00A76A28 *)((int)local_28p + 4), (P_00A76A28 *)((int)local_28p + 12), (P_00A76A28 *)((int)local_28p + 20));
                *(u8 *)((char *)local_28p + 7) = 48;
            } else {
                local_28p->f04 = local_3Ch->f08;
                local_28p->f0C = local_3Ch->f0C;
                local_28p->f14 = local_3Ch->f10;
            }
            if (arg0->f04 & 8) {
                *(u8 *)((char *)local_28p + 7) |= 2;
            }
            func_00669EEE((S_00669EEE_m64 *)local_28p);
        }
        local_50g++;
        *(int *)&local_3Ch += 20;
    }
    local_1Ca = local_3Ch->f00;
    *(int *)&local_3Ch += 4;
    local_34b = (S_00454137_m34 *)local_28p;
    for (local_44f = 0; local_44f < local_1Ca; local_44f++) {
        D_00A21A8C->f00 = local_40->f00 + local_38d->f00;
        D_00A21A8C->f02 = local_40->f02 + local_38d->f02;
        D_00A21A8C->f04 = local_40->f04 + local_38d->f04;
        D_00A21A8C->f08 = local_40->f08 + local_38d->f00;
        D_00A21A8C->f0A = local_40->f0A + local_38d->f02;
        D_00A21A8C->f0C = local_40->f0C + local_38d->f04;
        D_00A21A8C->f10 = local_40->f10 + local_38d->f00;
        D_00A21A8C->f12 = local_40->f12 + local_38d->f02;
        D_00A21A8C->f14 = local_40->f14 + local_38d->f04;
        func_0066749B(D_00A21A8C, (P_00A488B4 *)((int)D_00A21A8C + 8), (P_00A488B4 *)((int)D_00A21A8C + 16));
        func_006674CD();
        func_0066750E((int *)(int)local_30c);
        if (!(local_30c[0] & 0x60000)) {
            D_00A21A8C->f10 = local_40->f18 + local_38d->f00;
            D_00A21A8C->f12 = local_40->f1A + local_38d->f02;
            D_00A21A8C->f14 = local_40->f1C + local_38d->f04;
            func_006674EE((S_006670D7_8 *)((int)D_00A21A8C + 16));
            func_006674FB();
            func_0066752E((int *)(int)&local_58i);
            local_34b->f00 = 0x8000000;
            if (*local_50g) {
                func_0066BDE1((S_0066BCF7_8 *)((int)local_3Ch + 8), (S_0066BCF7_8 *)((int)local_3Ch + 12), (S_0066BCF7_8 *)((int)local_3Ch + 16), *local_50g, (P_00A76A28 *)((int)local_34b + 4), (P_00A76A28 *)((int)local_34b + 12), (P_00A76A28 *)((int)local_34b + 20));
                func_0066BCF7((S_0066BCF7_8 *)((int)local_3Ch + 20), *local_50g, (P_00A76A28 *)((int)local_34b + 28));
                *(u8 *)((char *)local_34b + 7) = 56;
            } else {
                local_34b->f04 = local_3Ch->f08;
                local_34b->f0C = local_3Ch->f0C;
                local_34b->f14 = local_3Ch->f10;
                local_34b->f1C = local_3Ch->f14;
            }
            if (arg0->f04 & 8) {
                *(u8 *)((char *)local_34b + 7) |= 2;
            }
            func_00669EEE((S_00669EEE_m64 *)local_34b);
        }
        local_40++;
        local_38d++;
        local_50g++;
        local_3Ch++;
    }
    *arg4 = (int)local_40;
    *arg5 = (int)local_38d;
    *arg6 = (int)local_50g;
    return (S_0044246C_m50 *)local_34b;
}

/* @draft 0x00454C56 ff7 func_00454C56 */
void func_00454C56(int arg0)
{
    int local_Cb;
    int local_8;
    int local_4i;

    if (!(D_00A21A88 & 1)) {
        D_00A21A88 |= 1;
        D_00A29FAC = (P_009E5084 *)func_00660AC0(192);
    }
    D_00A29FAC->f02 = 0;
    D_00A29FAC->f00 = 0;
    D_00A29FAC->f04 = 0;
    func_00662598(D_00A29FAC, (S_005D2B8F_C *)((int)D_00A29FAC + 24));
    D_00A29FAC->f0C = 0x1000;
    D_00A29FAC->f08 = 0x1000;
    D_00A29FAC->f10 = 0x1000;
    func_00662E50((S_005D2B8F_C *)((int)D_00A29FAC + 24), (P_00A97BB4 *)((int)D_00A29FAC + 8));
    for (local_8 = 0; local_8 < 0x97c; local_8++) {
        local_4i = arg0 - D_00A266C0[local_8].f00;
        if (local_4i >= 0) {
            if (local_4i < 40) {
                D_00A266C0[local_8].f02 = (D_00A266C0[local_8].f02 * 0xf00 >> 12) - 5;
                D_00A21AE0[local_8].f04 += D_00A266C0[local_8].f02;
                D_00A29FAC->f00 = D_00A21AE0[local_8].f00 - D_00A21A98;
                D_00A29FAC->f02 = D_00A21AE0[local_8].f02 - D_00A21A9A;
                func_006617FF((S_005D2B8F_C *)((int)D_00A29FAC + 24), D_00A29FAC, (P_00BADF18 *)D_00A29FAC);
                D_00A21AE0[local_8].f00 = D_00A29FAC->f00 + D_00A21A98;
                D_00A21AE0[local_8].f02 = D_00A29FAC->f02 + D_00A21A9A;
                for (local_Cb = 0; local_Cb < 4; local_Cb++) {
                    *(s16 *)((char *)D_00A0EA80 + local_8 * 32 + local_Cb * 8) = *(s16 *)((char *)D_00A0EA80 + local_8 * 32 + local_Cb * 8) * 0xf00 >> 12;
                    *(s16 *)((char *)D_00A0EA80 + local_8 * 32 + local_Cb * 8 + 2) = *(s16 *)((char *)D_00A0EA80 + local_8 * 32 + local_Cb * 8 + 2) * 0xf00 >> 12;
                }
                D_00A0EA80[local_8].f04 += 20;
                D_00A0EA80[local_8].f14 -= 20;
                D_00A28CB0[local_8] = (local_4i << 12) / 40;
            } else {
                local_4i -= 40;
                if (local_4i < 20) {
                    D_00A21AE0[local_8].f04 -= 500;
                } else if (local_4i == 20) {
                    for (local_Cb = 0; local_Cb < 4; local_Cb++) {
                        *(s16 *)((char *)D_00A0EA80 + local_8 * 32 + local_Cb * 8 + 4) = 0;
                        *(s16 *)((char *)D_00A0EA80 + local_8 * 32 + local_Cb * 8 + 2) = 0;
                        *(s16 *)((char *)D_00A0EA80 + local_8 * 32 + local_Cb * 8) = 0;
                    }
                }
            }
        }
    }
}

/* @draft 0x00454F7C ff7 func_00454F7C */
void func_00454F7C(void)
{
    S_00454F7C_m4 *local_4i;

    local_4i = (S_00454F7C_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            local_4i->f00 = 0;
        }
        if (local_4i->f02 == D_007D8D80[local_4i->f00]) {
            func_005BFAB7(2);
        }
        if (local_4i->f02 == D_007D8D80[local_4i->f00] + 2) {
            func_005BFBAC(6);
            local_4i->f00++;
            if (D_007D8D80[local_4i->f00] == -1) {
                local_4i->f00 = 0xffff;
            }
        }
        local_4i->f02++;
    }
}

/* @draft 0x00455040 ff7 func_00455040 */
void func_00455040(void)
{
    int local_1Ck;
    int local_18g;
    S_00455040_m14 *local_14e;
    int unused_10l[2];
    S_00455040_m8 *local_8g;
    int unused_4m;

    local_8g = (S_00455040_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    D_00A0EA78 += 160;
    while (D_00A0EA78 >= 256) {
        local_14e = (S_00455040_m14 *)(func_005BEBC0((int)func_00455189) * 32 + (int)&D_00BECDC8[0].f00);
        local_14e->f0C = 0;
        local_14e->f0E = 0;
        D_00A29FD8 = D_00A29FD8 + (rand() & 0x7ff) + 0x400;
        local_14e->f10 = D_00A29FD8;
        if (0) {
            local_18g = 0x800;
        } else {
            local_18g = rand() % 0x400 + 0x400;
        }
        local_14e->f14 = local_18g;
        if (0) {
            local_1Ck = 300;
        } else {
            local_1Ck = rand() % 200 + 100;
        }
        local_14e->f16 = -local_1Ck;
        D_00A0EA78 -= 256;
    }
    local_8g->f02++;
    if (local_8g->f02 >= 140) {
        local_8g->f00 = 0xffff;
    }
}

/* @draft 0x00455189 ff7 func_00455189 */
void func_00455189(void)
{
    int local_10i;
    int local_Cd;
    S_00455189_m8 *local_8e;
    int local_4i;

    local_8e = (S_00455189_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A21A00 & 1)) {
        D_00A21A00 |= 1;
        D_00A21A04 = (P_00A21A04 *)func_00660AC0(0);
    }
    local_4i = local_8e->f02;
    if (local_4i < 20) {
        local_10i = (local_4i << 12) / 20;
        local_Cd = 0x1000 - local_10i;
    } else {
        local_4i -= 20;
        if (local_4i < 5) {
            local_Cd = 0;
        } else {
            local_4i -= 5;
            if (local_4i < 20) {
                local_10i = (local_4i << 12) / 20;
                local_Cd = local_10i;
            } else {
                local_8e->f00 = 0xffff;
                return;
            }
        }
    }
    func_005D2A15((P_009E5084 *)&D_00A21AA8, 0, (S_005D2B8F_C *)D_007D8DB8);
    func_00662598((P_009E5084 *)((int)local_8e + 12), (S_005D2B8F_C *)((int)D_00A21A04 + 16));
    D_00A21A04->f2A = 0;
    D_00A21A04->f26 = 0;
    D_00A21A04->f22 = 0;
    func_00661945((S_005D2B8F_C *)D_007D8DB8, (char *)((int)D_00A21A04 + 16), (S_00660E0B_8 *)((int)D_00A21A04 + 16));
    D_007D8DD8 = local_8e->f14;
    D_007D8DEE = local_8e->f16;
    func_00661945((S_005D2B8F_C *)((int)D_00A21A04 + 16), (char *)&D_007D8DD8, (S_00660E0B_8 *)((int)D_00A21A04 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A21A04 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A21A04 + 16));
    func_00455347(local_Cd);
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x00455347 ff7 func_00455347 */
void func_00455347(int arg0)
{
    D_007D8DA8 = func_00688905(1, D_00A29FDC);
    func_00662E1F(0, 0, 0);
    D_007D8DB2 = arg0;
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007D8DA8, D_00BD27D8 + 120, 0, D_00BEC990);
}

/* @draft 0x0045539E ff7 func_0045539E */
void func_0045539E(void)
{
    int local_18i;
    S_0045539E_m14 *local_14d;
    int unused_10m[2];
    S_0045539E_m8 *local_8f;
    int unused_4m;

    local_8f = (S_0045539E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    D_00A21A4C += 128;
    while (D_00A21A4C >= 256) {
        local_14d = (S_0045539E_m14 *)(func_005BEBC0((int)func_004554DB) * 32 + (int)&D_00BECDC8[0].f00);
        local_14d->f04 = rand() % 0x640 + D_00A21A98 + (-800);
        local_14d->f06 = rand() % 0x640 + D_00A21A9A + (-800);
        local_14d->f08 = rand() % 0x640 + D_00A21A9C + (-800);
        if (0) {
            local_18i = 0x800;
        } else {
            local_18i = rand() % 0x800;
        }
        local_14d->f14 = local_18i;
        D_00A21A4C -= 256;
    }
    local_8f->f02++;
    if (local_8f->f02 >= 140) {
        local_8f->f00 = 0xffff;
    }
}

/* @draft 0x004554DB ff7 func_004554DB */
void func_004554DB(void)
{
    int local_14i;
    int local_10d;
    S_004554DB_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = (S_004554DB_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007D8DF8 = func_00688905(0, D_00A29FDC);
    local_8f = local_Cf->f02;
    if (local_8f < 2) {
        local_10d = (local_8f << 12) / 2;
        local_14i = func_00453209(local_10d, 511);
        local_4i = local_Cf->f14 * local_14i >> 12;
    } else {
        local_8f -= 2;
        if (local_8f < 2) {
            local_10d = (local_8f << 12) / 2;
            local_14i = func_00453209(local_10d, -511);
            local_4i = local_Cf->f14 + ((0 - local_Cf->f14) * local_14i >> 12);
        } else {
            local_Cf->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_Cf + 4), local_4i, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007D8DF8, D_00BD27D8 + 116, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cf->f02++;
    }
}

/* @draft 0x00455605 ff7 func_00455605 */
void func_00455605(void)
{
    int local_10i;
    u8 local_Cd;
    S_00455605_m8 *local_8e;
    int local_4i;

    local_8e = (S_00455605_m8 *)(D_00BE44A4 * 32 + (int)&D_00BEDA50[0].f00);
    local_4i = local_8e->f02;
    if (local_4i < 60) {
        local_10i = (local_4i << 12) / 60;
        *(int *)&local_Cd = local_10i * 255 >> 12;
    } else {
        *(int *)&local_Cd = 255;
    }
    D_00BEC990 = func_005BD3A6(local_Cd, local_Cd, local_Cd);
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x00455690 ff7 func_00455690 */
S_00428FFC_mC *func_00455690(void)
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
    D_00A29FA8 = func_0067DF89((int *)(int)&local_D4c, "ENEMY331.DAT");
    if (D_00A29FA8) {
        local_D0e = D_00A29FA8;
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
            local_E0 = func_0065FA29(local_350g, 4, "C:\\FF7\\src\\battle\\yasui\\deadsef.cpp", 834);
        } else {
            local_E0 = func_0065FA29(local_350g + 1, 4, "C:\\FF7\\src\\battle\\yasui\\deadsef.cpp", 838);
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
