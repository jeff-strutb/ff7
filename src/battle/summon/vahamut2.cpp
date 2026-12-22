#include "game.h"

/* @draft 0x0048C170 ff7 func_0048C170 */
void func_0048C170(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AA0838) {
        local_E4o = 20;
        local_4i = (S_00428FFC_mC *)D_007EF120;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/VAHAMUT2", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AA0838, local_18e);
        func_0073F54D(D_007ECD78);
    }
}

/* @draft 0x0048C211 ff7 func_0048C211 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0048C211(int arg0, int arg1)
{
    D_00A9B1C4 = 0;
    D_00A9B1C2 = D_00A9B1C4;
    D_00A9B1C0 = D_00A9B1C2;
    D_00A97E02 = 0;
    D_00A97DFE = D_00A97E02;
    D_00A97DFA = D_00A97DFE;
    D_00A97EB0 = 0;
    D_00A97EB2 = 0xd8f0;
    D_00A97EB4 = 0xd8f0;
    D_007EF2C8 = 0;
    D_007EF2CA = 0xfa24;
    D_007EF2CC = 0xe2b4;
    D_00AA0808 = 0;
    D_00A97E18 = 0;
    memset((char *)&D_00A9D792[0].f1E, 0, 30);
    D_00A9D7C0 = 0x1000;
    D_00A9D7B8 = D_00A9D7C0;
    D_00A9D792[0].f1E = D_00A9D7B8;
    memset((char *)&D_00A97E88, 0, 30);
    D_00A97E88 = 0xfb00;
    D_00A97E90 = 0x500;
    memset((char *)&D_00A97E60, 0, 30);
    memset(D_00A9D410, 0, 30);
    memset((char *)&D_00AA07E0, 0, 38);
    D_00AA0810 = 0x3000000;
    *(u8 *)D_00AA0814 = 0;
    *(u8 *)((char *)D_00AA0814 + 1) = 32;
    *(u8 *)((char *)D_00AA0814 + 2) = 128;
    *(u8 *)((char *)D_00AA0814 + 3) = 96;
    D_00AA0814[0].f04 = D_0099C3FC;
    D_00AA0814[0].f06 = D_0099C400;
    D_00AA0814[0].f08 = D_0099C40C;
    D_00AA0814[0].f0A = D_0099C418;
    D_00A9D760 = 0x8000000;
    D_00A9D764 = 0;
    D_00A9D765 = 0;
    D_00A9D766 = 0;
    D_00A9D767 = 58;
    D_00A9D768 = D_0099C3FC;
    D_00A9D76A[0].f00 = D_0099C400;
    D_00A9D76A[0].f02 = 0;
    D_00A9D76A[0].f03 = 0;
    D_00A9D76A[0].f04 = 0;
    D_00A9D76A[0].f05 = 0;
    D_00A9D76A[0].f06 = *(int *)&D_0099C3FC + D_0099C40C;
    D_00A9D76A[0].f08 = D_0099C400;
    *(u8 *)((char *)D_00A9D76A + 10) = 255;
    *(u8 *)((char *)D_00A9D76A + 11) = 255;
    *(u8 *)((char *)D_00A9D76A + 12) = 255;
    *(u8 *)((char *)D_00A9D76A + 13) = 0;
    D_00A9D76A[0].f0E = D_0099C3FC;
    D_00A9D76A[0].f10 = D_0099C400;
    *(u8 *)((char *)D_00A9D76A + 18) = 255;
    *(u8 *)((char *)D_00A9D76A + 19) = 255;
    *(u8 *)((char *)D_00A9D76A + 20) = 255;
    *(u8 *)((char *)D_00A9D76A + 21) = 0;
    D_00A9D76A[0].f16 = *(int *)&D_0099C3FC + D_0099C40C;
    D_00A9D76A[0].f18 = D_0099C400;
    D_00A9D76A[0].f1E = 0x8000000;
    *(u8 *)((char *)D_00A9D76A + 34) = 255;
    D_00A9D76A[0].f23 = 255;
    D_00A9D78E = 255;
    D_00A9D78F = 58;
    D_00A9D790 = D_0099C3FC;
    D_00A9D792[0].f00 = D_0099C400;
    *(u8 *)((char *)D_00A9D792 + 2) = 255;
    *(u8 *)((char *)D_00A9D792 + 3) = 255;
    *(u8 *)((char *)D_00A9D792 + 4) = 255;
    *(u8 *)((char *)D_00A9D792 + 5) = 0;
    D_00A9D792[0].f06 = *(int *)&D_0099C3FC + D_0099C40C;
    D_00A9D792[0].f08 = D_0099C400;
    D_00A9D792[0].f0A = 0;
    D_00A9D792[0].f0B = 0;
    D_00A9D792[0].f0C = 0;
    D_00A9D792[0].f0D = 0;
    D_00A9D792[0].f0E = D_0099C3FC;
    D_00A9D792[0].f10 = D_0099C400;
    D_00A9D792[0].f12 = 0;
    D_00A9D792[0].f13 = 0;
    D_00A9D792[0].f14 = 0;
    D_00A9D792[0].f15 = 0;
    D_00A9D792[0].f16 = *(int *)&D_0099C3FC + D_0099C40C;
    D_00A9D792[0].f18 = D_0099C400;
    func_0048C170();
    func_0048C57B(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0048C57B ff7 func_0048C57B */
void func_0048C57B(int arg0, int arg1)
{
    s16 local_8a[2];
    s16 local_4i;

    func_005BFE39(D_00A9D758 = arg0, (S_005BFE39_C *)(int)local_8a);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00A9B1C2 = 0x800;
    }
    func_00662598((P_009E5084 *)&D_00A9B1C0, (S_005D2B8F_C *)&D_00A97DE8);
    D_00A97E02 = local_4i;
    local_8a[0] = 0xffeb;
    local_4i = 0;
    local_8a[1] = local_4i;
    func_00662598((P_009E5084 *)(int)local_8a, (S_005D2B8F_C *)D_00A9B1A0);
    D_00A9B1B2 = D_007EF2C8;
    D_00A9B1B6 = D_007EF2CA;
    D_00A9B1BA = D_007EF2CC;
    func_005BEBC0((int)func_0048D72C);
    if (rand() & 0x100) {
        func_0048C68D((int)D_007EF2D8, (int)&D_00A97DE8, arg1);
    } else {
        func_0048C68D((int)D_007EF430, (int)&D_00A97DE8, arg1);
    }
    func_005BEBC0((int)func_0048D9EA);
    D_00BEE214 |= 8;
}

/* @draft 0x0048C68D ff7 func_0048C68D */
void func_0048C68D(int arg0, int arg1, int arg2)
{
    S_0048C68D_m4 *local_4i;

    local_4i = (S_0048C68D_m4 *)(func_005BEBC0((int)func_0048C6CD) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x0048C6CD ff7 func_0048C6CD */
void func_0048C6CD(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_0048C6CD_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_0048C6CD_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_0048C6CD_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_0048C6CD_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00AA07B2 = 0;
            D_00A9D3DA = 0;
            D_00AA07BC = 0xffff;
            D_00A9D3E4 = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00AA07B2 || !D_00A9D3DA) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00A9D7F0 = (P_00A9D7F0 *)&D_00AA07B0;
                D_00AA0778 = (P_00AA0778 *)&D_00A9D3D8;
            } else {
                D_00A9D7F0 = (P_00A9D7F0 *)&D_00A9D3D8;
                D_00AA0778 = (P_00AA0778 *)&D_00AA07B0;
            }
            D_00A9D7F0->f00 = local_12C & ~0xc0;
            switch ((u32)D_00A9D7F0->f00) {
            case 0:
                D_00A9D7F0->f02 = func_0048D613((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00A9D7F0->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A9D7F0->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A9D7F0->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00A9D7F0->f02 = func_0048D613((int *)((int)local_Ci + 12));
                D_00A9D7F0->f20 = (*local_Ci->f0C - D_00A9D7F0->f10) / D_00A9D7F0->f02;
                local_Ci->f0C++;
                D_00A9D7F0->f22 = (*local_Ci->f0C - D_00A9D7F0->f12) / D_00A9D7F0->f02;
                local_Ci->f0C++;
                D_00A9D7F0->f24 = (*local_Ci->f0C - D_00A9D7F0->f14) / D_00A9D7F0->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00AA0778->f10 - D_00A9D7F0->f10;
                local_18e->f02 = D_00AA0778->f12 - D_00A9D7F0->f12;
                local_18e->f04 = D_00AA0778->f14 - D_00A9D7F0->f14;
                D_00A9D7F0->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00A9D7F0 + 24) = *(Block8 *)((char *)D_00A9D7F0 + 16);
                D_00A9D7F0->f02 = func_0048D613((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A9D7F0->f20 = (local_18e->f00 - D_00A9D7F0->f10) / D_00A9D7F0->f02;
                D_00A9D7F0->f22 = (local_18e->f02 - D_00A9D7F0->f12) / D_00A9D7F0->f02;
                D_00A9D7F0->f24 = (local_18e->f04 - D_00A9D7F0->f14) / D_00A9D7F0->f02;
                switch (D_00AA0778->f00) {
                case 2:
                    local_20f->f00 = D_00AA0778->f10 + D_00AA0778->f20 * D_00AA0778->f02;
                    local_20f->f02 = D_00AA0778->f12 + D_00AA0778->f22 * D_00AA0778->f02;
                    local_20f->f04 = D_00AA0778->f14 + D_00AA0778->f24 * D_00AA0778->f02;
                    break;
                default:
                    local_20f->f00 = D_00AA0778->f10;
                    local_20f->f02 = D_00AA0778->f12;
                    local_20f->f04 = D_00AA0778->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00A9D7F0->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00A9D7F0->f04) / D_00A9D7F0->f02;
                break;
            case 4:
                D_00A9D7F0->f02 = func_0048D613((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00A9D7F0->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00A9D7F0->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00A9D7F0->f14;
                local_Ci->f0C++;
                D_00A9D7F0->f18 = (local_18e->f00 - D_00A9D7F0->f20 * D_00A9D7F0->f02) * 2 / (D_00A9D7F0->f02 * D_00A9D7F0->f02);
                D_00A9D7F0->f1A = (local_18e->f02 - D_00A9D7F0->f22 * D_00A9D7F0->f02) * 2 / (D_00A9D7F0->f02 * D_00A9D7F0->f02);
                D_00A9D7F0->f1C = (local_18e->f04 - D_00A9D7F0->f24 * D_00A9D7F0->f02) * 2 / (D_00A9D7F0->f02 * D_00A9D7F0->f02);
                break;
            case 5:
                D_00A9D7F0->f02 = func_0048D613((int *)((int)local_Ci + 12));
                D_00A9D7F0->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A9D7F0->f04 = 0;
                D_00A9D7F0->f08 = 0x1000 / D_00A9D7F0->f02;
                D_00A9D7F0->f18 = D_00A9D7F0->f10;
                D_00A9D7F0->f1A = D_00A9D7F0->f12;
                D_00A9D7F0->f1C = D_00A9D7F0->f14;
                D_00A9D7F0->f20 = *local_Ci->f0C - D_00A9D7F0->f10;
                local_Ci->f0C++;
                D_00A9D7F0->f22 = *local_Ci->f0C - D_00A9D7F0->f12;
                local_Ci->f0C++;
                D_00A9D7F0->f24 = *local_Ci->f0C - D_00A9D7F0->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00A9D7F0->f0C = *local_Ci->f0C++)) {
                    D_00A9D7F0->f0C = local_Ci->f14;
                }
                D_00A9D7F0->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00A9D7F0->f0C = 0xffff;
                break;
            case 9:
                D_00A9D7F0->f02 = func_0048D613((int *)((int)local_Ci + 12));
                break;
            case 8:
                D_00BF762C = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00A9D7F0 = (P_00A9D7F0 *)&D_00AA07B0;
        D_00AA0778 = (P_00AA0778 *)&D_00A9D3D8;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00A9D7F0->f00) {
            case 0:
                break;
            case 4:
                D_00A9D7F0->f20 += D_00A9D7F0->f18;
                D_00A9D7F0->f22 += D_00A9D7F0->f1A;
                D_00A9D7F0->f24 += D_00A9D7F0->f1C;
            case 2:
                D_00A9D7F0->f10 += D_00A9D7F0->f20;
                D_00A9D7F0->f12 += D_00A9D7F0->f22;
                D_00A9D7F0->f14 += D_00A9D7F0->f24;
                break;
            case 3:
                D_00A9D7F0->f18 += D_00A9D7F0->f20;
                D_00A9D7F0->f1A += D_00A9D7F0->f22;
                D_00A9D7F0->f1C += D_00A9D7F0->f24;
                D_00A9D7F0->f04 += D_00A9D7F0->f08;
                local_8h->f00 = D_00AA0778->f10 - D_00A9D7F0->f18;
                local_8h->f04 = D_00AA0778->f12 - D_00A9D7F0->f1A;
                local_8h->f08 = D_00AA0778->f14 - D_00A9D7F0->f1C;
                func_00663433(local_8h, local_18e);
                D_00A9D7F0->f10 = D_00AA0778->f10 - (local_18e->f00 * D_00A9D7F0->f04 >> 12);
                D_00A9D7F0->f12 = D_00AA0778->f12 - (local_18e->f02 * D_00A9D7F0->f04 >> 12);
                D_00A9D7F0->f14 = D_00AA0778->f14 - (local_18e->f04 * D_00A9D7F0->f04 >> 12);
                break;
            case 5:
                D_00A9D7F0->f04 += D_00A9D7F0->f08;
                local_4i = D_00A9D7F0->f04;
                local_4i = func_0048D64D(local_4i, D_00A9D7F0->f28);
                D_00A9D7F0->f10 = D_00A9D7F0->f18 + (D_00A9D7F0->f20 * local_4i >> 12);
                D_00A9D7F0->f12 = D_00A9D7F0->f1A + (D_00A9D7F0->f22 * local_4i >> 12);
                D_00A9D7F0->f14 = D_00A9D7F0->f1C + (D_00A9D7F0->f24 * local_4i >> 12);
            }
            D_00A9D7F0->f02--;
            D_00A9D7F0 = (P_00A9D7F0 *)&D_00A9D3D8;
            D_00AA0778 = (P_00AA0778 *)&D_00AA07B0;
        }
    }
    if (local_Ci->f10) {
        if (D_00AA07B0 != 9) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00AA07BC == -1) {
                func_0066298C((P_009E5084 *)&D_00AA07C0, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00AA07C0, local_8h);
                if (D_00AA07BE != -1) {
                    func_005D2D70(D_00AA07BC, D_00AA07BE, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00AA07BC].f166;
                    local_18e->f02 = D_00BD2828[D_00AA07BC].f168;
                    local_18e->f04 = D_00BD2828[D_00AA07BC].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00A9D3D8 != 9) {
            if (D_00A9D3E4 == -1) {
                func_0066298C((P_009E5084 *)&D_00A9D3E8, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00A9D3E8, local_8h);
                if (D_00A9D3E6 != -1) {
                    func_005D2D70(D_00A9D3E4, D_00A9D3E6, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00A9D3E4].f166;
                    local_18e->f02 = D_00BD2828[D_00A9D3E4].f168;
                    local_18e->f04 = D_00BD2828[D_00A9D3E4].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00AA07B0 != 9) {
            *(int *)&D_00BE3808 = D_00AA07C0;
            *(int *)&D_00BE380C = D_00AA07C4;
        }
        if (D_00A9D3D8 != 9) {
            *(int *)&D_00BEC850 = D_00A9D3E8;
            *(int *)&D_00BEC854 = D_00A9D3EC;
        }
    }
}

/* @draft 0x0048D613 ff7 func_0048D613 */
s16 func_0048D613(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00A97E46[-local_4i];
    }
    return local_4i;
}

/* @draft 0x0048D64D ff7 func_0048D64D */
int func_0048D64D(int arg0, int arg1)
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
    } else {
        arg1 = -arg1;
        local_8 = arg1 >> 8;
        arg0 = 0x1000 - arg0;
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
    }
    local_8 = (arg1 & 0xff) + 1;
    arg0 = arg0 * local_8 + local_Cb * (256 - local_8) >> 8;
    return arg0;
}

/* @draft 0x0048D72C ff7 func_0048D72C */
void func_0048D72C(void)
{
    int local_10i;
    S_004FAA1C_m14 *local_Cd;
    S_0048D72C_m8 *local_8e;
    int local_4i;

    local_8e = (S_0048D72C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D408 & 1)) {
        D_00A9D408 |= 1;
        D_00AA0770 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    local_4i = local_8e->f02;
    if (local_4i < 207) {
        local_8e->f02++;
    } else {
        local_4i -= 207;
        if (local_4i < 110) {
            if (!local_4i) {
                local_Cd = func_005BFA10(1);
                func_006617FF((S_005D2B8F_C *)&D_00A97DE8, (P_009E5084 *)&D_00A97EB0, D_00AA0770);
                local_Cd->f04 = D_00AA0770->f00 + D_00A97DFA;
                local_Cd->f06 = D_00AA0770->f02 + D_00A97DFE;
                local_Cd->f08 = D_00AA0770->f04 + D_00A97E02;
                local_Cd->f10 = D_00A9B1C2 + 0x800;
            }
            local_10i = (local_4i << 12) / 110;
            local_10i = func_0048D64D(local_10i, 992);
            D_00A97EB2 = (local_10i * 0x2bc0 >> 12) - 0x2710;
        } else {
            local_4i -= 110;
            if (local_4i < 112) {
            } else {
                local_4i -= 112;
                if (local_4i < 15) {
                    local_10i = (local_4i << 12) / 15;
                    local_10i = func_0048D64D(local_10i, 448);
                    D_00A97EB0 = 0 * local_4i >> 12;
                    D_007EF2C8 = D_00A97EB0;
                    D_00A97EB2 = (0 * local_4i >> 12) + 0x4b0;
                    D_007EF2CA = D_00A97EB2 - 0xa8c;
                    D_00A97EB4 = (local_10i * -0x1f40 >> 12) - 0x2710;
                    D_007EF2CC = D_00A97EB4 + 0x9c4;
                } else {
                    local_4i -= 15;
                    if (local_4i < 75) {
                        if (local_4i == 74) {
                            func_005BFA10(2);
                        }
                    } else {
                        local_8e->f00 = 0xffff;
                        return;
                    }
                }
            }
        }
        func_006617FF((S_005D2B8F_C *)&D_00A97DE8, (P_009E5084 *)&D_00A97EB0, D_00AA0770);
        D_007EF850->f166 = D_00AA0770->f00 + D_00A97DFA;
        D_007EF850->f168 = D_00AA0770->f02 + D_00A97DFE;
        D_007EF850->f16A = D_00AA0770->f04 + D_00A97E02;
        local_8e->f02++;
    }
}

/* @draft 0x0048D9EA ff7 func_0048D9EA */
void func_0048D9EA(void)
{
    S_0048D9EA_m14 *local_14i;
    S_004FAA1C_m14 *local_10d;
    int local_Cf;
    S_0048D9EA_m8 *local_8f;
    int local_4i;

    local_8f = (S_0048D9EA_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)&D_00A97DE8, (S_00660E0B_8 *)D_00A97E20);
    if (D_00DB2454) {
    } else {
        local_4i = local_8f->f02;
        if (local_4i < 5) {
            if (!local_4i) {
                D_00BF757C = 0;
            }
            if (local_4i == 4) {
                func_006648F0("[Neo] begin scan ground\n");
                func_0048E366();
                func_006648F0("[Neo] finish scan ground\n");
            }
        } else {
            local_4i -= 5;
            if (local_4i < 10) {
                if (!local_4i) {
                    func_006648F0("[Neo] begin thunder\n");
                    local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_004901A4) * 32 + (int)&D_00BECDC8[0].f00);
                    local_10d = func_005BFA10(7);
                    local_10d->f10 = 5;
                }
                if (!local_4i) {
                    func_0048E1EE(50, 0, 20, 0);
                }
                if (local_4i == 5) {
                    D_00BF7578 = 0;
                    D_00BF7579 = 0;
                    D_00BF757A = 0;
                    func_005BFBD5(0x800, 25);
                }
                if (!local_4i) {
                    func_006648F0("[Neo] Effect_play3 group 0\n");
                    func_005BFF63(34, 64, 0);
                    func_006648F0("[Neo] finished effect play\n");
                }
            } else {
                local_4i -= 10;
                if (local_4i < 10) {
                    if (local_4i == 9) {
                        func_005BFCAE(0x3f0, 0, 0, (int)func_00493BE0);
                        func_00494278();
                    }
                } else {
                    local_4i -= 10;
                    if (local_4i < 25) {
                        if (!local_4i) {
                            func_006648F0(("[Neo] Link ground, dust_manager, rock1_manager\n"));
                            local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_0048E62D) * 32 + (int)&D_00BECDC8[0].f00);
                            local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_004905E9) * 32 + (int)&D_00BECDC8[0].f00);
                            local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_0049078F) * 32 + (int)&D_00BECDC8[0].f00);
                        }
                        if (!local_4i) {
                            func_0048E1EE(100, 0, 45, 0);
                        }
                    } else {
                        local_4i -= 25;
                        if (local_4i < 20) {
                            if (local_4i == 18) {
                                D_00BEE214 |= 7;
                            }
                        } else {
                            local_4i -= 20;
                            if (local_4i < 100) {
                                if (!local_4i) {
                                    func_006648F0(("[Neo] link cloud1, sky_mask\n"));
                                    local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_00490D55) * 32 + (int)&D_00BECDC8[0].f00);
                                    local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_00491559) * 32 + (int)&D_00BECDC8[0].f00);
                                    local_10d = func_005BFA10(7);
                                    local_10d->f10 = 6;
                                }
                                if (local_4i == 15) {
                                    func_006648F0("[Neo] link cloud2\n");
                                    local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_00490E9A) * 32 + (int)&D_00BECDC8[0].f00);
                                    local_14i->f04 = 0x2580;
                                    local_14i->f06 = 0xb1e0;
                                    local_14i->f08 = 0;
                                    local_14i->f10 = 0;
                                    local_14i->f0E = 0;
                                    local_14i->f0C = 0;
                                    local_14i->f18 = 0x1f00;
                                }
                                if (local_4i == 30) {
                                    func_006648F0("[Neo] link line_light3_manager\n");
                                    local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_004916A8) * 32 + (int)&D_00BECDC8[0].f00);
                                }
                                if (local_4i == 80) {
                                    func_006648F0("[Neo] white out\n");
                                    func_005BFAB7(10);
                                }
                                if (local_4i == 90) {
                                    D_00BEE214 |= 7;
                                    D_00BF757C = 0;
                                }
                            } else {
                                local_4i -= 100;
                                if (local_4i < 55) {
                                    if (!local_4i) {
                                        func_006648F0(("[Neo] white-in, link cloudsea, backsky\n"));
                                        func_005BFBAC(15);
                                        local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_00491A7E) * 32 + (int)&D_00BECDC8[0].f00);
                                        local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_00491D94) * 32 + (int)&D_00BECDC8[0].f00);
                                    }
                                    if (!local_4i) {
                                        func_006648F0("[Neo] effect play3 group 1\n");
                                        func_005BFF63(34, 64, 1);
                                        func_006648F0("[Neo] finished effect play 3\n");
                                    }
                                } else {
                                    local_4i -= 55;
                                    if (local_4i < 163) {
                                    } else {
                                        local_4i -= 163;
                                        if (local_4i < 42) {
                                            if (!local_4i) {
                                                func_006648F0(("[Neo] linke ball_manager, circle, line_light1_manager\n"));
                                                local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_0049231B) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_00492655) * 32 + (int)&D_00BECDC8[0].f00);
                                                local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_00492786) * 32 + (int)&D_00BECDC8[0].f00);
                                            }
                                            if (!local_4i) {
                                                func_006648F0("[Neo] effect_play3 group 2\n");
                                                func_005BFF63(34, 64, 2);
                                                func_006648F0("[Neo] finished effect play3\n");
                                                func_0073BF7B(648, 0);
                                                func_0073BF7B(649, 0);
                                                func_0073BF7B(650, 0);
                                            }
                                        } else {
                                            local_4i -= 42;
                                            if (local_4i < 15) {
                                                if (!local_4i) {
                                                    func_006648F0("[Neo] link breath\n");
                                                    local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_00492BBC) * 32 + (int)&D_00BECDC8[0].f00);
                                                }
                                            } else {
                                                local_4i -= 15;
                                                if (local_4i < 45) {
                                                    if (!local_4i) {
                                                        func_006648F0("[Neo] rock2_manager\n");
                                                        local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_004930A3) * 32 + (int)&D_00BECDC8[0].f00);
                                                    }
                                                } else {
                                                    local_4i -= 45;
                                                    if (local_4i < 30) {
                                                    } else {
                                                        local_4i -= 30;
                                                        if (local_4i < 40) {
                                                            if (!local_4i) {
                                                                func_006648F0(("[Neo] link flash2, rock3_manager, line_light2_manager\n"));
                                                                local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_004936E5) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_0049380F) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_14i = (S_0048D9EA_m14 *)(func_005BEBC0((int)func_00493EB9) * 32 + (int)&D_00BECDC8[0].f00);
                                                            }
                                                            if (local_4i == 20) {
                                                                func_006648F0("[Neo] white-out\n");
                                                                func_005BFAB7(10);
                                                            }
                                                            if (local_4i == 39) {
                                                                D_00BEE214 &= 0xf8;
                                                                func_00494278();
                                                            }
                                                            if (!local_4i) {
                                                                func_006648F0("[Neo] effect_play3 group 3\n");
                                                                func_005BFF63(34, 64, 3);
                                                                func_006648F0("[Neo] finished effect_play3\n");
                                                                func_0073BF7B(651, 1);
                                                                func_0073BF7B(652, 1);
                                                                func_0073BF7B(653, 1);
                                                            }
                                                        } else {
                                                            local_4i -= 40;
                                                            if (local_4i < 1) {
                                                                if (!local_4i) {
                                                                    func_006648F0("[Neo] white-in\n");
                                                                    func_005BFBAC(10);
                                                                }
                                                            } else {
                                                                for (local_Cf = 0; local_Cf < 10; local_Cf++) {
                                                                    if (D_00A9D758 & 1 << local_Cf) {
                                                                        func_005C00C8(local_Cf);
                                                                    }
                                                                }
                                                                D_00BEE214 = 0;
                                                                local_8f->f00 = 0xffff;
                                                                if (D_007EF2D4 >= 0) {
                                                                    func_00429868(D_007EF2D4);
                                                                    D_007EF2D4 = -1;
                                                                }
                                                                if (D_007EF2D0 >= 0) {
                                                                    func_00429868(D_007EF2D0);
                                                                    D_007EF2D0 = -1;
                                                                }
                                                                func_0073BF7B(654, 2);
                                                                func_0073BF7B(655, 2);
                                                                func_0073BF7B(656, 2);
                                                                func_0073BF7B(657, 3);
                                                                func_0073BF7B(658, 3);
                                                                func_0073BF7B(659, 3);
                                                                func_006648F0("[Neo] finish Neo Bahamut\n");
                                                                return;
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
        local_8f->f02++;
    }
}

/* @draft 0x0048E1EE ff7 func_0048E1EE */
void func_0048E1EE(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    S_0048E1EE_m4 *local_4i;

    local_4i = (S_0048E1EE_m4 *)(func_005BEBC0((int)func_0048E23D) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    local_4i->f08 = arg2;
    local_4i->f0A = arg3;
}

/* @draft 0x0048E23D ff7 func_0048E23D */
void func_0048E23D(void)
{
    int local_10i;
    S_0048E23D_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_0048E23D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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
                    D_00BEE20A = 0;
                    return;
                }
            }
        }
        D_00BEE20A = local_Cd->f02 & 1 ? local_4i : -local_4i;
        local_Cd->f02++;
    }
}

/* @draft 0x0048E366 ff7 func_0048E366 */
void func_0048E366(void)
{
    int local_20m[8];

    if (D_0099E20C != 2) {
        D_007EF5C8 = D_0099C3FC;
        D_007EF5CA = D_0099C400;
        D_007EF5CC = 64;
        D_007EF5CE = 128;
    } else {
        D_007EF5C8 = D_0099C3FC;
        D_007EF5CA = D_0099C400;
        D_007EF5CC = 128;
        D_007EF5CE = 256;
    }
    D_007EF5B8 = D_00A97DE8;
    D_007EF5A8 = D_007EF5B8;
    if (D_00A9B1C2) {
        D_007EF5C2 = D_00A97E02;
    } else {
        D_007EF5C2 = -D_00A97E02;
    }
    func_00661945((S_005D2B8F_C *)D_007EF588, (char *)&D_007EF5A8, (S_00660E0B_8 *)(int)local_20m);
    func_0048E43D((S_00663133_8 *)(int)local_20m, (S_0048E43D_C *)&D_007EF5C8);
}

/* @draft 0x0048E43D ff7 func_0048E43D */
void func_0048E43D(S_00663133_8 *arg0, S_0048E43D_C *arg1)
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
            local_4i->fCC = 12;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_007EF2D4 = local_4i->f114;
        }
        local_4i = func_0042989E();
        if (local_4i) {
            local_4i->f00 = 1;
            local_4i->f04 = func_005E37AE(1, local_8a);
            func_006612A9(arg0, (S_006612A9_C *)((int)local_4i + 136));
            local_4i->fC8 = 0;
            local_4i->fCC = 4;
            local_4i->fD0 = 4;
            local_4i->fDC = arg1->f00;
            local_4i->fE0 = arg1->f02;
            local_4i->fE4 = arg1->f04;
            local_4i->fE8 = arg1->f06;
            local_4i->f10C = 1;
            local_4i->f110 = 1;
            D_007EF2D0 = local_4i->f114;
        }
    }
}

/* @draft 0x0048E62D ff7 func_0048E62D */
void func_0048E62D(void)
{
    int local_10i;
    int unused_Ch;
    S_0048E62D_m8 *local_8e;
    int local_4i;

    local_8e = (S_0048E62D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D7E4 & 1)) {
        D_00A9D7E4 |= 1;
        D_00A9D404 = (P_009E5084 *)func_00660AC0(0);
    }
    local_4i = local_8e->f02;
    if (local_4i < 465) {
        if (local_4i < 45) {
            local_10i = (local_4i << 12) / 45;
            D_007EF5DA = D_00BF757C + ((0 - D_00BF757C) * local_10i >> 12);
            if (!D_00DB2454) {
                D_00A9D7C6 -= 111;
            }
        } else {
            local_4i -= 45;
            if (local_4i < 100) {
                if (!local_4i) {
                    D_00A9D7C6 = 0;
                    D_007EF5DA = 0;
                }
                if (!D_00DB2454) {
                    D_00A9D7C6 -= 200;
                }
            } else {
                local_4i -= 100;
                if (local_4i < 320) {
                    if (!local_4i) {
                        D_00A9D7C6 = 0;
                    }
                    if (local_4i >= 275) {
                        D_00A9D7C2 = local_4i & 1 ? 30 : -30;
                    }
                }
            }
        }
        func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)&D_00A9D792[0].f1E, (S_00660E0B_8 *)((int)D_00A9D404 + 8));
        func_00663133((S_00663133_8 *)((int)D_00A9D404 + 8));
        func_006631C7((S_00660E0B_8 *)((int)D_00A9D404 + 8));
        func_00662E1F(D_00BF7578, D_00BF7579, D_00BF757A);
        func_00666D40();
        func_00666D6A(9, 4, func_00429924(D_007EF2D0));
        func_00666D6A(9, 1, func_00429924(D_007EF2D0));
        func_00666D6A(11, 4, func_00429924(D_007EF2D4));
        func_00666D6A(11, 1, func_00429924(D_007EF2D4));
        D_00BEC990 = func_0048EA7B((S_0048EA7B_8 *)D_007EF5D0, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    } else {
        local_4i -= 465;
        if (local_4i < 75) {
            if (!local_4i) {
                func_0048FBAE();
            }
            if (local_4i < 30) {
                local_10i = (local_4i << 12) / 30;
                D_00A9D404->f00 = local_10i * -64 >> 12;
                D_00A9D404->f02 = 0;
                D_00A9D404->f04 = local_10i * 128 >> 12;
                func_00662598(D_00A9D404, (S_005D2B8F_C *)((int)D_00A9D404 + 8));
                D_00A9D404->f1A = local_4i & 1 ? 50 : -50;
                D_00A9D404->f22 = local_4i * 30;
                D_00A9D404->f1E = D_00A9D404->f22;
                func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00A9D404 + 8), (S_00660E0B_8 *)((int)D_00A9D404 + 8));
            } else {
                if (local_4i == 30) {
                    D_00A9D7C0 = 256;
                    D_00A9D7B8 = D_00A9D7C0;
                    D_00A9D792[0].f1E = D_00A9D7B8;
                    D_00A9D7C2 = -0x1388;
                    D_00A9D7C6 = -0x4e20;
                    D_00A9D7CA = 0;
                }
                func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)&D_00A9D792[0].f1E, (S_00660E0B_8 *)((int)D_00A9D404 + 8));
            }
            func_0048FF63((S_005D2B8F_C *)((int)D_00A9D404 + 8));
            func_00666D6A(9, 4, func_00429924(D_007EF2D0));
            func_00666D6A(9, 1, func_00429924(D_007EF2D0));
            func_00666D6A(11, 4, func_00429924(D_007EF2D4));
            func_00666D6A(11, 1, func_00429924(D_007EF2D4));
            D_00BEC990 = func_0048F35D((S_0048F35D_8 *)D_007EF5D0, D_00BD27D8 + 112, 12, (int)D_00BEC990, (S_00663133_8 *)D_00A97EC0);
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    if (!D_00DB2454) {
        local_8e->f02++;
    }
}

/* @draft 0x0048EA7B ff7 func_0048EA7B */
S_0044246C_m50 *func_0048EA7B(S_0048EA7B_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_0048EA7B_m48 *local_48j;
    int unused_44c;
    S_0048EA7B_m40 *local_40i;
    int local_3Ci;
    S_0048EA7B_m38 *local_38f;
    S_0048EA7B_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_0048EA7B_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_0048EA7B_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_0048EA7B_m40 *)func_00666D07();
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
    local_48j = (S_0048EA7B_m48 *)local_40i;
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
                local_48j->f16 = local_10o;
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
    local_28b = (S_0048EA7B_m28 *)local_48j;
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
    local_34 = (S_0048EA7B_m34 *)local_28b;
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

/* @draft 0x0048F35D ff7 func_0048F35D */
S_0044246C_m50 *func_0048F35D(S_0048F35D_8 *arg0, int arg1, int arg2, int arg3, S_00663133_8 *arg4)
{
    S_00441CD3_m80 *local_30k;
    S_00441CD3_m80 *local_2Ck;
    int local_28i;
    S_0048F35D_m24 *local_24g;
    int local_20d;
    S_0048F35D_m1C *local_1Ch;
    int local_18c;
    S_0048F35D_m14 *local_14p;
    int local_10a;
    s16 local_Cj;
    S_0048F35D_m8 *local_8h;
    S_0048F35D_m4 *local_4i;

    if (!(D_00AA082C & 1)) {
        D_00AA082C |= 1;
        D_00A9D7E0 = (P_00A9D7E0 *)func_00660AC0(192);
    }
    func_00662E1F(0, 0, 0);
    local_10a = (int)arg0->f00 + 4;
    local_24g = (S_0048F35D_m24 *)(local_10a + *arg0->f00);
    local_2Ck = func_00666D07();
    local_18c = local_24g->f00;
    *(int *)&local_24g += 2;
    local_Cj = local_24g->f00 & 0x19f | arg0->f0C;
    *(int *)&local_24g += 2;
    local_4i = (S_0048F35D_m4 *)(local_10a + local_24g->f00);
    local_8h = (S_0048F35D_m8 *)(local_10a + local_24g->f02);
    local_14p = (S_0048F35D_m14 *)(local_10a + local_24g->f04);
    for (local_28i = 0; local_28i < local_18c; local_28i++) {
        D_00A9D7E0->f20 = (local_4i->f00 + local_8h->f00 + local_14p->f00) / 3;
        D_00A9D7E0->f22 = (local_4i->f02 + local_8h->f02 + local_14p->f02) / 3;
        D_00A9D7E0->f24 = (local_4i->f04 + local_8h->f04 + local_14p->f04) / 3;
        D_00A9D7E0->f00 = local_4i->f00 - D_00A9D7E0->f20;
        D_00A9D7E0->f02 = local_4i->f02 - D_00A9D7E0->f22;
        D_00A9D7E0->f04 = local_4i->f04 - D_00A9D7E0->f24;
        D_00A9D7E0->f08 = local_8h->f00 - D_00A9D7E0->f20;
        D_00A9D7E0->f0A = local_8h->f02 - D_00A9D7E0->f22;
        D_00A9D7E0->f0C = local_8h->f04 - D_00A9D7E0->f24;
        D_00A9D7E0->f10 = local_14p->f00 - D_00A9D7E0->f20;
        D_00A9D7E0->f12 = local_14p->f02 - D_00A9D7E0->f22;
        D_00A9D7E0->f14 = local_14p->f04 - D_00A9D7E0->f24;
        func_00663133(arg4);
        func_006631C7((S_00660E0B_8 *)arg4);
        func_00666D40();
        *(int *)&arg4 += 30;
        func_0066749B(D_00A9D7E0, (P_00A488B4 *)((int)D_00A9D7E0 + 8), (P_00A488B4 *)((int)D_00A9D7E0 + 16));
        func_006674CD();
        local_4i = (S_0048F35D_m4 *)(local_10a + local_24g->f10);
        local_8h = (S_0048F35D_m8 *)(local_10a + local_24g->f12);
        local_14p = (S_0048F35D_m14 *)(local_10a + local_24g->f14);
        func_0066750E((int *)((int)D_00A9D7E0 + 48));
        if (!((int)D_00A9D7E0->f30 & 0x60000)) {
            local_2Ck->f00 = 0x7000000;
            func_0066752E((int *)((int)D_00A9D7E0 + 40));
            local_2Ck->f16 = local_Cj;
            local_20d = local_24g->f06 & 0xff;
            local_20d = local_20d | local_20d * 256 | local_20d << 16;
            local_2Ck->f04 = local_20d | 0x24000000;
            *(int *)((char *)local_2Ck + 12) = local_24g->f08;
            *(s16 *)((char *)local_2Ck + 20) = local_24g->f0C;
            *(s16 *)((char *)local_2Ck + 28) = local_24g->f0E;
            if (D_0099E20C != 2) {
                local_2Ck->f0C >>= 1;
                local_2Ck->f0D >>= 1;
                local_2Ck->f14 >>= 1;
                local_2Ck->f15 >>= 1;
                local_2Ck->f1C >>= 1;
                local_2Ck->f1D >>= 1;
            }
            func_00669EEE((S_00669EEE_m64 *)local_2Ck);
        }
        *(int *)&local_24g += 16;
    }
    local_30k = local_2Ck;
    local_18c = local_24g->f00;
    *(int *)&local_24g += 4;
    local_4i = (S_0048F35D_m4 *)(local_10a + local_24g->f00);
    local_8h = (S_0048F35D_m8 *)(local_10a + local_24g->f02);
    local_14p = (S_0048F35D_m14 *)(local_10a + local_24g->f04);
    local_1Ch = (S_0048F35D_m1C *)(local_10a + local_24g->f06);
    for (local_28i = 0; local_28i < local_18c; local_28i++) {
        D_00A9D7E0->f20 = (local_4i->f00 + local_8h->f00 + local_14p->f00 + local_1Ch->f00) / 4;
        D_00A9D7E0->f22 = (local_4i->f02 + local_8h->f02 + local_14p->f02 + local_1Ch->f02) / 4;
        D_00A9D7E0->f24 = (local_4i->f04 + local_8h->f04 + local_14p->f04 + local_1Ch->f04) / 4;
        D_00A9D7E0->f00 = local_4i->f00 - D_00A9D7E0->f20;
        D_00A9D7E0->f02 = local_4i->f02 - D_00A9D7E0->f22;
        D_00A9D7E0->f04 = local_4i->f04 - D_00A9D7E0->f24;
        D_00A9D7E0->f08 = local_8h->f00 - D_00A9D7E0->f20;
        D_00A9D7E0->f0A = local_8h->f02 - D_00A9D7E0->f22;
        D_00A9D7E0->f0C = local_8h->f04 - D_00A9D7E0->f24;
        D_00A9D7E0->f10 = local_14p->f00 - D_00A9D7E0->f20;
        D_00A9D7E0->f12 = local_14p->f02 - D_00A9D7E0->f22;
        D_00A9D7E0->f14 = local_14p->f04 - D_00A9D7E0->f24;
        D_00A9D7E0->f18 = local_1Ch->f00 - D_00A9D7E0->f20;
        D_00A9D7E0->f1A = local_1Ch->f02 - D_00A9D7E0->f22;
        D_00A9D7E0->f1C = local_1Ch->f04 - D_00A9D7E0->f24;
        func_00663133(arg4);
        func_006631C7((S_00660E0B_8 *)arg4);
        func_00666D40();
        *(int *)&arg4 += 30;
        func_0066749B(D_00A9D7E0, (P_00A488B4 *)((int)D_00A9D7E0 + 8), (P_00A488B4 *)((int)D_00A9D7E0 + 16));
        func_006674CD();
        local_4i = (S_0048F35D_m4 *)(local_10a + local_24g->f14);
        local_8h = (S_0048F35D_m8 *)(local_10a + local_24g->f16);
        local_14p = (S_0048F35D_m14 *)(local_10a + local_24g->f18);
        local_1Ch = (S_0048F35D_m1C *)(local_10a + local_24g->f1A);
        func_0066750E((int *)((int)D_00A9D7E0 + 48));
        if (!((int)D_00A9D7E0->f30 & 0x60000)) {
            func_006674EE((S_006670D7_8 *)((int)D_00A9D7E0 + 24));
            func_006674FB();
            local_30k->f00 = 0x9000000;
            local_30k->f16 = local_Cj;
            local_20d = local_24g->f12 & 0xff;
            local_20d = local_20d | local_20d * 256 | local_20d << 16;
            local_30k->f04 = local_20d | 0x2c000000;
            *(int *)((char *)local_30k + 12) = local_24g->f08;
            *(s16 *)((char *)local_30k + 20) = local_24g->f0C;
            *(s16 *)((char *)local_30k + 28) = local_24g->f0E;
            *(s16 *)((char *)local_30k + 36) = local_24g->f10;
            if (D_0099E20C != 2) {
                local_30k->f0C >>= 1;
                local_30k->f0D >>= 1;
                local_30k->f14 >>= 1;
                local_30k->f15 >>= 1;
                local_30k->f1C >>= 1;
                local_30k->f1D >>= 1;
                local_30k->f24 >>= 1;
                local_30k->f25 >>= 1;
            }
            func_0066752E((int *)((int)D_00A9D7E0 + 40));
            func_00669EEE((S_00669EEE_m64 *)local_30k);
        }
        *(int *)&local_24g += 20;
    }
    return (S_0044246C_m50 *)local_30k;
}

/* @draft 0x0048FBAE ff7 func_0048FBAE */
void func_0048FBAE(void)
{
    int local_3Cn;
    int local_38g;
    int local_34i;
    int local_30f;
    S_0048FBAE_m2C *local_2Cj;
    int unused_28o;
    int local_24e;
    S_0048FBAE_m20 *local_20b;
    int local_1Cf;
    S_0048FBAE_m18 *local_18p;
    int local_14a;
    S_0048FBAE_m10 *local_10n;
    int local_Cj;
    S_0048FBAE_m8 *local_8h;
    S_0048FBAE_m4 *local_4i;

    local_Cj = (int)D_007ECD94;
    local_20b = (S_0048FBAE_m20 *)(local_Cj + D_007ECD90);
    local_2Cj = (S_0048FBAE_m2C *)D_00A9D7F8;
    local_1Cf = local_20b->f00;
    *(int *)&local_20b += 4;
    for (local_24e = 0; local_24e < local_1Cf; local_24e++) {
        local_4i = (S_0048FBAE_m4 *)(local_Cj + local_20b->f00);
        local_8h = (S_0048FBAE_m8 *)(local_Cj + local_20b->f02);
        local_10n = (S_0048FBAE_m10 *)(local_Cj + local_20b->f04);
        local_2Cj->f04 = (local_4i->f00 + local_8h->f00 + local_10n->f00) / 3;
        local_2Cj->f06 = (local_4i->f02 + local_8h->f02 + local_10n->f02) / 3;
        local_2Cj->f08 = (local_4i->f04 + local_8h->f04 + local_10n->f04) / 3;
        if (0) {
            local_30f = 256;
        } else {
            local_30f = rand() % 256 + 512;
        }
        local_14a = local_30f;
        local_2Cj->f0C = local_2Cj->f04 * local_14a >> 12;
        local_2Cj->f0E = (local_2Cj->f06 - 1000) * local_14a >> 12;
        if (0) {
            local_34i = 100;
        } else {
            local_34i = rand() % 100;
        }
        local_2Cj->f10 = local_34i;
        local_2Cj->f00 = (local_2Cj->f08 + 0x1194) * 45 / 0x2328;
        local_2Cj->f02 = 0;
        local_2Cj->f14 = 0;
        local_2Cj->f16 = 0;
        local_2Cj->f18 = 0;
        local_2Cj++;
        local_20b += 2;
    }
    local_1Cf = local_20b->f00;
    *(int *)&local_20b += 4;
    for (local_24e = 0; local_24e < local_1Cf; local_24e++) {
        local_4i = (S_0048FBAE_m4 *)(local_Cj + local_20b->f00);
        local_8h = (S_0048FBAE_m8 *)(local_Cj + local_20b->f02);
        local_10n = (S_0048FBAE_m10 *)(local_Cj + local_20b->f04);
        local_18p = (S_0048FBAE_m18 *)(local_Cj + local_20b->f06);
        local_2Cj->f04 = (local_4i->f00 + local_8h->f00 + local_10n->f00 + local_18p->f00) / 4;
        local_2Cj->f06 = (local_4i->f02 + local_8h->f02 + local_10n->f02 + local_18p->f02) / 4;
        local_2Cj->f08 = (local_4i->f04 + local_8h->f04 + local_10n->f04 + local_18p->f04) / 4;
        if (0) {
            local_38g = 256;
        } else {
            local_38g = rand() % 256 + 512;
        }
        local_14a = local_38g;
        local_2Cj->f0C = local_2Cj->f04 * local_14a >> 12;
        local_2Cj->f0E = (local_2Cj->f06 - 1000) * local_14a >> 12;
        if (0) {
            local_3Cn = 100;
        } else {
            local_3Cn = rand() % 100;
        }
        local_2Cj->f10 = local_3Cn;
        local_2Cj->f00 = (local_2Cj->f08 + 0x1194) * 45 / 0x2328;
        local_2Cj->f02 = 0;
        local_2Cj->f14 = 0;
        local_2Cj->f16 = 0;
        local_2Cj->f18 = 0;
        local_2Cj++;
        *(int *)&local_20b += 20;
    }
}

/* @draft 0x0048FF63 ff7 func_0048FF63 */
void func_0048FF63(S_005D2B8F_C *arg0)
{
    int unused_14c;
    S_0048FF63_m10 *local_10d;
    S_00660E0B_8 *local_Cf;
    int local_8f;
    int unused_4m;

    if (!(D_00A97E08 & 1)) {
        D_00A97E08 |= 1;
        D_00AA0774 = (S_005D2B8F_C *)func_00660AC0(192);
    }
    local_10d = (S_0048FF63_m10 *)D_00A9D7F8;
    local_Cf = (S_00660E0B_8 *)D_00A97EC0;
    for (local_8f = 0; local_8f < 434; local_8f++) {
        if (!D_00DB2454) {
            if (local_10d->f00 > 0) {
                local_10d->f00--;
            } else if (local_10d->f08 < 0x61a8) {
                local_10d->f04 += local_10d->f0C;
                local_10d->f06 += local_10d->f0E;
                local_10d->f08 += local_10d->f10;
                local_10d->f0C = local_10d->f0C * 0xf80 >> 12;
                local_10d->f0E = local_10d->f0E * 0xf80 >> 12;
                local_10d->f10 = (local_10d->f10 * 0xf80 >> 12) + 50;
                local_10d->f14 += 18;
                local_10d->f16 += 564;
                local_10d->f18 += 0x456;
            } else {
                local_Cf->f10 = 0;
                local_Cf->f0E = 0;
                local_Cf->f0C = 0;
                local_Cf->f0A = 0;
                local_Cf->f08 = 0;
                local_Cf->f06 = 0;
                local_Cf->f04 = 0;
                local_Cf->f02 = 0;
                local_Cf->f00 = 0;
                local_10d++;
                *(int *)&local_Cf += 30;
                continue;
            }
        }
        func_00662598((P_009E5084 *)((int)local_10d + 20), D_00AA0774);
        D_00AA0774->f12 = local_10d->f04;
        D_00AA0774->f16 = local_10d->f06;
        D_00AA0774->f1A = local_10d->f08;
        func_00661945(arg0, (char *)D_00AA0774, local_Cf);
        local_10d++;
        *(int *)&local_Cf += 30;
    }
}

/* @draft 0x004901A4 ff7 func_004901A4 */
void func_004901A4(void)
{
    int local_18;
    S_004901A4_m14 *local_14g;
    int local_10e;
    int local_Cg;
    S_004901A4_m8 *local_8g;
    int local_4i;

    local_8g = (S_004901A4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_4i = local_8g->f02;
    if (local_4i < 20) {
        local_Cg = (local_4i << 12) / 20;
        local_10e = (local_Cg * 128 >> 12) + 128;
    } else {
        local_4i -= 20;
        if (local_4i < 25) {
            local_10e = 256;
        } else {
            local_8g->f00 = 0xffff;
            return;
        }
    }
    local_10e = (local_10e * local_8g->f02 & 0xff) + local_10e;
    while (local_10e >= 256) {
        local_14g = (S_004901A4_m14 *)(func_005BEBC0((int)func_004902DD) * 32 + (int)&D_00BECDC8[0].f00);
        local_14g->f00 = local_8g->f02;
        func_00490518((S_00490518_8 *)((int)local_14g + 4));
        if (0) {
            local_18 = 0x4000;
        } else {
            local_18 = rand() % 0x1000 + 0x3000;
        }
        local_14g->f18 = local_18;
        local_10e -= 256;
    }
    local_8g->f02++;
}

/* @draft 0x004902DD ff7 func_004902DD */
void func_004902DD(void)
{
    S_004902DD_mC *local_Cb;
    S_004902DD_m8 *local_8;
    int unused_4m;

    local_8 = (S_004902DD_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EF5E0 = func_00688985(16, D_00AA0838);
    D_007EF5E4 = func_00688945(16, D_00AA0838);
    D_007EF5F0 = func_00688985(19, D_00AA0838);
    D_007EF5F4 = func_00688945(19, D_00AA0838);
    local_Cb = func_0049043D((P_009E5084 *)((int)local_8 + 4), local_8->f18, -1000);
    if (local_Cb->f1A > 0) {
        D_007EF5FC = local_8->f02;
        D_007EF5EC = D_007EF5FC;
        D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007EF5E0, D_00BD27D8 + 112, 12, D_00BEC990);
        D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007EF5F0, D_00BD27D8 + 112, 12, D_00BEC990);
    }
    if (!D_00DB2454) {
        if (D_007EF5E0 && (++local_8->f02) >= D_007EF5E0->f00->f04) {
            local_8->f00 = 0xffff;
        } else if (local_8->f02 + local_8->f00 >= 45) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x0049043D ff7 func_0049043D */
S_004902DD_mC *func_0049043D(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00A97E70 = arg1;
    D_00A97E68 = D_00A97E70;
    D_00A97E60 = D_00A97E68;
    func_00663133((S_00663133_8 *)D_00A97E20);
    func_006631C7((S_00660E0B_8 *)D_00A97E20);
    func_0066298C(arg0, (P_00A21A58 *)&D_00A97E72, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00A97E72, (P_00A21A58 *)(int)&local_14i);
        D_00A97E72 += local_14i * arg2 >> 12;
        D_00A97E76 += local_10d * arg2 >> 12;
        D_00A97E7A += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00A97E60);
    func_006631C7((S_00660E0B_8 *)&D_00A97E60);
    return (S_004902DD_mC *)&D_00A97E60;
}

/* @draft 0x00490518 ff7 func_00490518 */
void func_00490518(S_00490518_8 *arg0)
{
    int local_10i;
    S_00490518_mC *local_Cd;
    S_00490518_m8 *local_8e;
    int local_4i;

    local_10i = (int)D_007ECD94;
    local_4i = rand() % 24;
    local_8e = (S_00490518_m8 *)(local_10i + local_4i * 8 + 392);
    local_Cd = (S_00490518_mC *)(local_10i + (local_4i + 1) % 24 * 8 + 392);
    local_4i = rand() & 0xfff;
    arg0->f00 = local_8e->f00 * local_4i + local_Cd->f00 * (0x1000 - local_4i) >> 12;
    arg0->f02 = local_8e->f02 * local_4i + local_Cd->f02 * (0x1000 - local_4i) >> 12;
    arg0->f04 = local_8e->f04 * local_4i + local_Cd->f04 * (0x1000 - local_4i) >> 12;
}

/* @draft 0x004905E9 ff7 func_004905E9 */
void func_004905E9(void)
{
    int local_10i;
    S_004905E9_mC *local_Cd;
    int local_8e;
    S_004905E9_m4 *local_4i;

    local_4i = (S_004905E9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8e = (local_4i->f02 * 0x400 & 0xff) + 0x400;
    while (local_8e >= 256) {
        local_Cd = (S_004905E9_mC *)(func_005BEBC0((int)func_004906C5) * 32 + (int)&D_00BECDC8[0].f00);
        func_00490518((S_00490518_8 *)((int)local_Cd + 4));
        if (0) {
            local_10i = 0x8000;
        } else {
            local_10i = rand() % 0x3000 + 0x5000;
        }
        local_Cd->f18 = *(u16 *)&local_10i;
        local_8e -= 256;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 4) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x004906C5 ff7 func_004906C5 */
void func_004906C5(void)
{
    S_004906C5_m4 *local_4i;

    local_4i = (S_004906C5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EF600 = func_00688985(18, D_00AA0838);
    D_007EF604 = func_00428470(1, D_0099F688);
    func_0049043D((P_009E5084 *)((int)local_4i + 4), local_4i->f18, 0);
    D_007EF60C = local_4i->f02 | 0x8000;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007EF600, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_007EF600) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007EF600->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0049078F ff7 func_0049078F */
void func_0049078F(void)
{
    int local_30k;
    int local_2Ck;
    int local_28i;
    S_0049078F_m24 *local_24g;
    int local_20d;
    int local_1Ch;
    int unused_18m;
    int local_14p;
    int local_10a;
    S_0049078F_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = (S_0049078F_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D7EC & 1)) {
        D_00A9D7EC |= 1;
        D_00A97EB8 = (P_00A97EB8 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    local_8h = local_Cj->f02;
    if (local_8h < 25) {
        local_28i = local_8h * -111;
        local_20d = 5;
        local_10a = 0;
    } else {
        local_8h -= 25;
        if (local_8h < 20) {
            local_Cj->f02++;
            return;
        }
        local_8h -= 20;
        if (local_8h < 75) {
            local_28i = local_8h * -200;
            local_20d = 1;
            local_10a = 512;
        } else {
            local_Cj->f00 = 0xffff;
            return;
        }
    }
    for (local_1Ch = 0; local_1Ch < local_20d; local_1Ch++) {
        local_24g = (S_0049078F_m24 *)(func_005BEBC0((int)func_00490A2C) * 32 + (int)&D_00BECDC8[0].f00);
        local_24g->f00 = rand() % 3;
        local_4i = rand() & 0xfff;
        D_00A97EB8->f00 = func_00661FF8(local_4i) * 0xfa0 >> 12;
        D_00A97EB8->f04 = func_00661FBD(local_4i) * 0xfa0 >> 12;
        local_4i = rand() & 0xfff;
        local_24g->f04 = D_00A97EB8->f00 * local_4i >> 12;
        local_24g->f06 = local_28i + ((0x1000 - local_4i) * 0xfa0 >> 12);
        local_24g->f08 = D_00A97EB8->f04 * local_4i >> 12;
        if (0) {
            local_2Ck = 100;
        } else {
            local_2Ck = rand() % 100;
        }
        local_14p = local_2Ck;
        local_24g->f0C = local_14p * func_00661FF8(local_4i) >> 12;
        local_24g->f0E = 0;
        local_24g->f10 = local_14p * func_00661FBD(local_4i) >> 12;
        if (0) {
            local_30k = 512;
        } else {
            local_30k = rand() % 256 + 256;
        }
        local_24g->f18 = local_30k;
        local_24g->f14 = rand() & 0xffffff;
        local_24g->f1A = local_10a;
    }
    local_Cj->f02++;
}

/* @draft 0x00490A2C ff7 func_00490A2C */
void func_00490A2C(void)
{
    int local_Cb;
    S_00490A2C_m8 *local_8;
    int local_4i;

    local_8 = (S_00490A2C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D754 & 1)) {
        D_00A9D754 |= 1;
        D_00AA077C = (P_009E5084 *)func_00660AC0(0);
    }
    local_4i = local_8->f02;
    if (local_4i < 20) {
        D_007EF614 = 128;
        D_007EF61A = 0;
        D_007EF610 = func_00688905(D_007EF2B0[local_8->f00], D_00AA0838);
    } else {
        local_4i -= 20;
        if (local_4i < 5) {
            local_Cb = (local_4i << 12) / 5;
            D_007EF614 = 136;
            D_007EF61A = local_Cb;
            D_007EF610 = func_00688905(D_007EF2BC[local_8->f00], D_00AA0838);
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    if (local_8->f1A) {
        local_Cb = 0x1000 - D_007EF61A;
        D_007EF61A = 0x1000 - (local_Cb * (0x1000 - local_8->f1A) >> 12);
    }
    D_00AA077C->f00 = local_8->f14;
    D_00AA077C->f02 = local_8->f15;
    D_00AA077C->f04 = local_8->f16;
    func_00662598(D_00AA077C, (S_005D2B8F_C *)((int)D_00AA077C + 24));
    D_00AA077C->f2A = local_8->f04;
    D_00AA077C->f2E = local_8->f06;
    D_00AA077C->f32 = local_8->f08;
    D_00AA077C->f10 = local_8->f18;
    D_00AA077C->f0C = D_00AA077C->f10;
    D_00AA077C->f08 = D_00AA077C->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00AA077C + 24), (P_00A97BB4 *)((int)D_00AA077C + 8));
    func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00AA077C + 24), (S_00660E0B_8 *)((int)D_00AA077C + 24));
    func_00663133((S_00663133_8 *)((int)D_00AA077C + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00AA077C + 24));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF610, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
        local_8->f04 += local_8->f0C;
        local_8->f06 += local_8->f0E;
        if (local_8->f06 > 0) {
            local_8->f00 = 0xffff;
        } else {
            local_8->f08 += local_8->f10;
            local_8->f0E += 50;
            local_8->f14 += 8;
            local_8->f15 += 32;
            local_8->f16 += 48;
        }
    }
}

/* @draft 0x00490D55 ff7 func_00490D55 */
void func_00490D55(void)
{
    int local_Cb;
    S_00490D55_m8 *local_8;
    int local_4i;

    local_8 = (S_00490D55_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AA0830 & 1)) {
        D_00AA0830 |= 1;
        D_00A97EA8 = func_00660AC0(0);
    }
    D_007EF620 = func_00688905(14, D_00AA0838);
    local_4i = local_8->f02;
    if (local_4i < 15) {
        D_007EF62A = 0;
    } else {
        local_4i -= 15;
        if (local_4i < 30) {
            local_Cb = (local_4i << 12) / 30;
            D_007EF62A = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00661945((S_005D2B8F_C *)D_00A97E20, D_007EF630, (S_00660E0B_8 *)((int)D_00A97EA8 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A97EA8 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97EA8 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF620, D_00BD27D8 + 0x4064, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00490E9A ff7 func_00490E9A */
void func_00490E9A(void)
{
    int local_Cb;
    S_00490E9A_m8 *local_8;
    int local_4i;

    local_8 = (S_00490E9A_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D7E8 & 1)) {
        D_00A9D7E8 |= 1;
        D_00A97DE0 = (P_009E5084 *)func_00660AC0(0);
    }
    if (!local_8->f02) {
        D_007EF678 = (D_0099C40C - D_0099E858 * 160) / 2 + *(int *)&D_0099C3FC;
        D_007EF67A = D_0099C400;
        D_007EF67C = D_0099E858 * 160;
        D_007EF67E = *(int *)&D_0099C418 + *(int *)&D_0099C400;
    }
    D_007EF650 = func_00688905(11, D_00AA0838);
    D_007EF660 = func_00688905(12, D_00AA0838);
    local_4i = local_8->f02;
    if (local_4i < 0) {
        D_007EF65A = 0x1000;
    } else {
        local_4i = local_4i;
        if (local_4i < 30) {
            local_Cb = (local_4i << 12) / 30;
            D_007EF65A = 0x1000 - local_Cb;
        } else {
            local_4i -= 30;
            if (local_4i < 55) {
                D_007EF65A = 0;
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    local_4i = local_8->f02;
    if (local_4i < 0) {
        D_007EF66A = 0x1000;
    } else {
        local_4i = local_4i;
        if (local_4i < 30) {
            local_Cb = (local_4i << 12) / 30;
            D_007EF66A = 0x1000 - local_Cb;
        } else {
            D_007EF66A = 0;
        }
    }
    if (local_8->f02 == 15) {
        D_007EF678 = D_0099C3FC;
        D_007EF67C = D_0099C40C;
    }
    local_Cb = (local_8->f02 << 12) / 85;
    local_Cb = func_0048D64D(local_Cb, 448);
    local_8->f04 = (local_Cb * 0x4fb0 >> 12) + 0x2580;
    func_00662E1F(0, 0, 0);
    D_00A97DE0->f02 = 0;
    D_00A97DE0->f00 = 0;
    D_00A97DE0->f04 = local_8->f02 * 24;
    func_00662598(D_00A97DE0, (S_005D2B8F_C *)((int)D_00A97DE0 + 24));
    D_00A97DE0->f2A = local_8->f04;
    D_00A97DE0->f2E = local_8->f06;
    D_00A97DE0->f32 = local_8->f08;
    D_00A97DE0->f10 = local_8->f18;
    D_00A97DE0->f0C = D_00A97DE0->f10;
    D_00A97DE0->f08 = D_00A97DE0->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97DE0 + 24), (P_00A97BB4 *)((int)D_00A97DE0 + 8));
    func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00A97DE0 + 24), (S_00660E0B_8 *)((int)D_00A97DE0 + 24));
    func_00663133((S_00663133_8 *)((int)D_00A97DE0 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97DE0 + 24));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF650, D_00AA083C * 0x1100 + (int)D_00A9B2C8, 10, D_00BEC990);
    D_00A97DE0->f04 = -D_00A97DE0->f04;
    func_00662598(D_00A97DE0, (S_005D2B8F_C *)((int)D_00A97DE0 + 24));
    D_00A97DE0->f2A = -local_8->f04;
    D_00A97DE0->f2E = local_8->f06;
    D_00A97DE0->f32 = local_8->f08;
    D_00A97DE0->f10 = local_8->f18;
    D_00A97DE0->f0C = D_00A97DE0->f10;
    D_00A97DE0->f08 = D_00A97DE0->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97DE0 + 24), (P_00A97BB4 *)((int)D_00A97DE0 + 8));
    func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00A97DE0 + 24), (S_00660E0B_8 *)((int)D_00A97DE0 + 24));
    func_00663133((S_00663133_8 *)((int)D_00A97DE0 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97DE0 + 24));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF650, D_00AA083C * 0x1100 + (int)D_00A9B2C8, 10, D_00BEC990);
    D_00A97DE0->f04 = local_8->f02 * 64;
    func_00662598(D_00A97DE0, (S_005D2B8F_C *)((int)D_00A97DE0 + 24));
    D_00A97DE0->f2A = local_8->f04;
    D_00A97DE0->f2E = local_8->f06;
    D_00A97DE0->f32 = local_8->f08;
    D_00A97DE0->f10 = 0x2000;
    D_00A97DE0->f0C = 0x2000;
    D_00A97DE0->f08 = 0x2000;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97DE0 + 24), (P_00A97BB4 *)((int)D_00A97DE0 + 8));
    func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00A97DE0 + 24), (S_00660E0B_8 *)((int)D_00A97DE0 + 24));
    func_00663133((S_00663133_8 *)((int)D_00A97DE0 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97DE0 + 24));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF660, D_00AA083C * 0x1100 + (int)D_00A9B1C8, 10, D_00BEC990);
    D_00A97DE0->f04 = -D_00A97DE0->f04;
    func_00662598(D_00A97DE0, (S_005D2B8F_C *)((int)D_00A97DE0 + 24));
    D_00A97DE0->f2A = -local_8->f04;
    D_00A97DE0->f2E = local_8->f06;
    D_00A97DE0->f32 = local_8->f08;
    D_00A97DE0->f10 = 0x2000;
    D_00A97DE0->f0C = 0x2000;
    D_00A97DE0->f08 = 0x2000;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97DE0 + 24), (P_00A97BB4 *)((int)D_00A97DE0 + 8));
    func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00A97DE0 + 24), (S_00660E0B_8 *)((int)D_00A97DE0 + 24));
    func_00663133((S_00663133_8 *)((int)D_00A97DE0 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97DE0 + 24));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF660, D_00AA083C * 0x1100 + (int)D_00A9B1C8, 10, D_00BEC990);
    func_006669F7(0.99999f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)(D_00AA083C * 16 + (int)D_007EF670));
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x00491559 ff7 func_00491559 */
void func_00491559(void)
{
    int local_Cb;
    S_00491559_m8 *local_8;
    int local_4i;

    local_8 = (S_00491559_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EF680 = func_00688905(4, D_00AA0838);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        D_007EF6AE = 0xf00;
        D_007EF6A0 = D_007EF6AE;
        D_007EF6AA = 0xf830;
        D_007EF6CE = 0xf00;
        D_007EF6C0 = D_007EF6CE;
        D_007EF6CA = 0xf830;
    } else {
        local_4i -= 10;
        if (local_4i < 90) {
            local_Cb = (local_4i << 12) / 90;
            D_007EF6AE = (local_Cb * 0x780 >> 12) + 0xf00;
            D_007EF6A0 = D_007EF6AE;
            D_007EF6AA = -((local_Cb * 1000 >> 12) + 0x7d0);
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)&D_007EF6A0);
    func_006631C7((S_00660E0B_8 *)&D_007EF6A0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF680, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
    }
}

/* @draft 0x004916A8 ff7 func_004916A8 */
void func_004916A8(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    S_004916A8_mC *local_Ch;
    int local_8g;
    S_004916A8_m4 *local_4i;

    local_4i = (S_004916A8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8g = (local_4i->f02 * 96 & 0xff) + 96;
    while (local_8g >= 256) {
        local_Ch = (S_004916A8_mC *)(func_005BEBC0((int)func_00491861) * 32 + (int)&D_00BECDC8[0].f00);
        local_Ch->f00 = local_4i->f02;
        if (0) {
            local_10c = 0x1770;
        } else {
            local_10c = rand() % 1000 + 0x1388;
        }
        local_Ch->f04 = local_10c;
        local_Ch->f06 = 0xb1e0;
        if (0) {
            local_14d = 0x2710;
        } else {
            local_14d = rand() % 0x4e20 - 0x2710;
        }
        local_Ch->f08 = local_14d;
        if (0) {
            local_18f = 128;
        } else {
            local_18f = rand() % 64 + 64;
        }
        local_Ch->f0C = local_18f;
        if (rand() & 0x1000) {
            local_Ch->f04 = -local_Ch->f04;
            local_Ch->f0C = -local_Ch->f0C;
        }
        local_Ch->f0E = 0x400;
        local_Ch->f10 = 0;
        if (0) {
            local_1Ck = 0x8000;
        } else {
            local_1Ck = rand() % 0x3000 + 0x5000;
        }
        local_Ch->f18 = *(u16 *)&local_1Ck;
        local_8g -= 256;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 30) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00491861 ff7 func_00491861 */
void func_00491861(void)
{
    int local_Cb;
    S_00491861_m8 *local_8;
    int local_4i;

    local_8 = (S_00491861_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AA0788 & 1)) {
        D_00AA0788 |= 1;
        D_00A9D7F4 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007EF740 = func_00688905(3, D_00AA0838);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        local_Cb = (local_4i << 12) / 10;
        D_007EF74A = 0x1000 - local_Cb;
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_007EF74A = 0;
        } else {
            local_4i -= 5;
            if (local_4i < 10) {
                local_Cb = (local_4i << 12) / 10;
                D_007EF74A = local_Cb;
            } else {
                local_8->f00 = 0xffff;
                return;
            }
        }
    }
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00A9D7F4 + 16));
    D_00A9D7F4->f22 = local_8->f04;
    D_00A9D7F4->f26 = local_8->f06;
    D_00A9D7F4->f2A = local_8->f08;
    D_00A9D7F4->f00 = local_8->f18;
    D_00A9D7F4->f08 = 0x2000;
    D_00A9D7F4->f04 = 0x2000;
    func_00662E50((S_005D2B8F_C *)((int)D_00A9D7F4 + 16), D_00A9D7F4);
    func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00A9D7F4 + 16), (S_00660E0B_8 *)((int)D_00A9D7F4 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A9D7F4 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A9D7F4 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF740, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
        if (local_8->f02 + local_8->f00 >= 70) {
            local_8->f00 = 0xffff;
        }
    }
}

/* @draft 0x00491A7E ff7 func_00491A7E */
void func_00491A7E(void)
{
    int local_Cb;
    S_00491A7E_m8 *local_8;
    int local_4i;

    local_8 = (S_00491A7E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D7DC & 1)) {
        D_00A9D7DC |= 1;
        D_00A9D3CC = (P_009E5084 *)func_00660AC0(0);
    }
    D_007EF750 = func_00688905(13, D_00AA0838);
    if (D_0099F688) {
        D_007EF760 = (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 8);
    } else {
        D_007EF760 = 0;
    }
    if (!local_8->f02) {
        D_00A9D3CC->f00 = 0;
        D_00A9D3CC->f02 = 0x400;
        D_00A9D3CC->f04 = 0;
        func_00662598(D_00A9D3CC, (S_005D2B8F_C *)D_00AA0790);
        D_00AA07A2 = 1000;
        D_00AA07A6 = 0x1388;
        D_00AA07AA = 0;
        D_00A9D3CC->f10 = 0x3800;
        D_00A9D3CC->f0C = 0x3800;
        D_00A9D3CC->f08 = 0x3800;
        func_00662E50((S_005D2B8F_C *)D_00AA0790, (P_00A97BB4 *)((int)D_00A9D3CC + 8));
    }
    local_4i = local_8->f02;
    if (local_4i < 218) {
        D_007EF75A = 0;
    } else {
        local_4i -= 218;
        if (local_4i < 42) {
            local_Cb = (local_4i << 12) / 42;
            D_007EF75A = local_Cb * 0xc00 >> 12;
        } else {
            local_4i -= 42;
            if (local_4i < 0) {
                local_Cb = 0x1000 - (local_4i << 12) / 42;
                D_007EF75A = local_Cb * 0xc00 >> 12;
            } else {
                local_4i = local_4i;
                if (local_4i < 0) {
                    D_007EF75A = 0;
                } else {
                    local_8->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    func_00661945((S_005D2B8F_C *)D_00A97E20, D_00AA0790, (S_00660E0B_8 *)((int)D_00A9D3CC + 24));
    func_00663133((S_00663133_8 *)((int)D_00A9D3CC + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A9D3CC + 24));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF750, D_00BD27D8 + 0x4068, 0, D_00BEC990);
    func_00661945((S_005D2B8F_C *)D_00A97E20, D_007EF770, (S_00660E0B_8 *)((int)D_00A9D3CC + 24));
    func_00663133((S_00663133_8 *)((int)D_00A9D3CC + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A9D3CC + 24));
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF760, D_00BD27D8 + 0x4064, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
        local_Cb = (local_8->f02 << 12) / 260;
        D_00AA07A2 = (local_Cb * -0x7d0 >> 12) + 1000;
        D_00AA07A6 = (0 * local_4i >> 12) + 0x1388;
        D_00AA07AA = 0 * local_4i >> 12;
    }
}

/* @draft 0x00491D94 ff7 func_00491D94 */
void func_00491D94(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    S_00491D94_m8 *local_8g;
    int local_4i;

    local_8g = (S_00491D94_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D7D4 & 1)) {
        D_00A9D7D4 |= 1;
        D_00A97E14 = (S_005D2C8B_8 *)func_00660AC0(0);
    }
    local_4i = local_8g->f02;
    if (local_4i < 218) {
    } else {
        local_4i -= 218;
        if (local_4i < 42) {
            local_10e = (local_4i << 12) / 42;
            local_10e = local_10e * 0xc00 >> 12;
            func_00662E1F(0, 0, 0);
            func_0066BCF7((S_0066BCF7_8 *)&D_007EF790, local_10e, (P_00A76A28 *)(int)&local_18);
            func_0066BCF7((S_0066BCF7_8 *)&D_007EF794, local_10e, (P_00A76A28 *)(int)&local_14g);
            D_00AA0814[D_00AA0840].f00 = local_18 & 0xffffff | 0x60000000;
            D_00A9D792[D_00AA0840].f02 = local_14g & 0xffffff | 0x3a000000;
            *(int *)((char *)D_00A9D76A + D_00AA0840 * 36 + 34) = D_00A9D792[D_00AA0840].f02;
            D_00A9D76A[D_00AA0840].f12 = *(int *)((char *)D_00A9D76A + D_00AA0840 * 36 + 34);
            D_00A9D76A[D_00AA0840].f0A = D_00A9D76A[D_00AA0840].f12;
        } else {
            local_4i -= 42;
            if (local_4i < 15) {
                local_10e = 0x1000 - (local_4i << 12) / 15;
                local_10e = local_10e * 0xc00 >> 12;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)&D_007EF790, local_10e, (P_00A76A28 *)(int)&local_18);
                func_0066BCF7((S_0066BCF7_8 *)&D_007EF794, local_10e, (P_00A76A28 *)(int)&local_14g);
                D_00AA0814[D_00AA0840].f00 = local_18 & 0xffffff | 0x60000000;
                D_00A9D792[D_00AA0840].f02 = local_14g & 0xffffff | 0x3a000000;
                *(int *)((char *)D_00A9D76A + D_00AA0840 * 36 + 34) = D_00A9D792[D_00AA0840].f02;
                D_00A9D76A[D_00AA0840].f12 = *(int *)((char *)D_00A9D76A + D_00AA0840 * 36 + 34);
                D_00A9D76A[D_00AA0840].f0A = D_00A9D76A[D_00AA0840].f12;
            } else {
                local_4i -= 15;
                if (local_4i < 95) {
                    if (!local_4i) {
                        for (local_Cg = 0; local_Cg < 1; local_Cg++) {
                            D_00AA0814[local_Cg].f00 = D_007EF790 | 0x60000000;
                            D_00A9D792[local_Cg].f02 = D_007EF794 | 0x3a000000;
                            *(int *)((char *)D_00A9D76A + local_Cg * 36 + 34) = D_00A9D792[local_Cg].f02;
                            D_00A9D76A[local_Cg].f12 = *(int *)((char *)D_00A9D76A + local_Cg * 36 + 34);
                            D_00A9D76A[local_Cg].f0A = D_00A9D76A[local_Cg].f12;
                        }
                    }
                } else {
                    local_8g->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    func_006669F7(0.99999f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)(D_00AA0840 * 16 + (int)&D_00AA0810));
    *(Block30 *)D_00A97E14 = *(Block30 *)D_00A97E20;
    func_005D2C8B(D_00A97E14);
    D_00A97E14->f26 = 0x3800;
    D_00A97E14->f22 = 0x3800;
    D_00A97E14->f1E = 0x3800;
    func_00662E50((S_005D2B8F_C *)D_00A97E14, (P_00A97BB4 *)((int)D_00A97E14 + 30));
    func_00663133((S_00663133_8 *)D_00A97E14);
    func_006631C7((S_00660E0B_8 *)D_00A97E14);
    func_00666D40();
    func_006678E1((P_00A9D7E0 *)D_007EF798, (P_00A488B4 *)D_007EF7A0, (P_00A488B4 *)D_007EF7A8, (int *)((int)D_00A97E14 + 46), (int *)((int)D_00A97E14 + 50), (int *)((int)D_00A97E14 + 54), (int)D_00A97E14 + 60, (int *)((int)D_00A97E14 + 64));
    D_00A9D76A[D_00AA0840].f08 = D_00A97E14->f34;
    D_00A9D76A[D_00AA0840].f00 = D_00A9D76A[D_00AA0840].f08;
    D_00A9D76A[D_00AA0840].f18 = D_00A97E14->f30;
    D_00A9D76A[D_00AA0840].f10 = D_00A9D76A[D_00AA0840].f18;
    D_00A9D792[D_00AA0840].f08 = D_00A97E14->f30;
    D_00A9D792[D_00AA0840].f00 = D_00A9D792[D_00AA0840].f08;
    D_00A9D792[D_00AA0840].f18 = D_00A97E14->f38;
    D_00A9D792[D_00AA0840].f10 = D_00A9D792[D_00AA0840].f18;
    if (local_8g->f02 < 350) {
        func_006669F7(0.9999f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)(D_00AA0840 * 36 + (int)&D_00A9D760));
        func_006669F7(0.9999f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)(D_00AA0840 * 36 + (int)&D_00A9D76A[0].f1E));
    }
    if (!D_00DB2454) {
        local_8g->f02++;
    }
}

/* @draft 0x0049231B ff7 func_0049231B */
void func_0049231B(void)
{
    int local_14i;
    int local_10d;
    S_0049231B_mC *local_Cf;
    int local_8f;
    S_0049231B_m4 *local_4i;

    local_4i = (S_0049231B_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_8f = 0; local_8f < 3; local_8f++) {
        local_Cf = (S_0049231B_mC *)(func_005BEBC0((int)func_004924FF) * 32 + (int)&D_00BECDC8[0].f00);
        D_00AA07E0 = rand() & 0xfff;
        D_00AA07E2 = 0xfc00;
        D_00AA07E4 = rand() % 768;
        func_00662598((P_009E5084 *)&D_00AA07E0, (S_005D2B8F_C *)D_00AA07E8);
        if (0) {
            local_10d = 0x1388;
        } else {
            local_10d = rand() % 0x7d0 + 0xbb8;
        }
        D_00AA07E0 = *(u16 *)&local_10d;
        D_00AA07E2 = 0;
        D_00AA07E4 = 0;
        func_006617FF((S_005D2B8F_C *)D_00AA07E8, (P_009E5084 *)&D_00AA07E0, (P_00BADF18 *)&D_00AA07E0);
        local_Cf->f04 = D_007EF2C8 + D_00AA07E0;
        local_Cf->f06 = D_007EF2CA + D_00AA07E2;
        local_Cf->f08 = D_007EF2CC + D_00AA07E4;
        local_Cf->f0C = -D_00AA07E0 / 20;
        local_Cf->f0E = -D_00AA07E2 / 20;
        local_Cf->f10 = -D_00AA07E4 / 20;
        if (0) {
            local_14i = 0x600;
        } else {
            local_14i = rand() % 768 + 768;
        }
        local_Cf->f18 = *(u16 *)&local_14i;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 22) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x004924FF ff7 func_004924FF */
void func_004924FF(void)
{
    int local_Cb;
    S_004924FF_m8 *local_8;
    int local_4i;

    local_8 = (S_004924FF_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EF7B0 = func_00688985(17, D_00AA0838);
    D_007EF7B4 = func_00688945(17, D_00AA0838);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        local_Cb = (local_4i << 12) / 10;
        func_00662E1F(0, 0, 0);
        func_0066BCF7((S_0066BCF7_8 *)D_007EF7C0, 0x1000 - local_Cb, (P_00A76A28 *)&D_007EF7B8);
    } else {
        local_4i -= 10;
        if (local_4i < 10) {
            D_007EF7B8 = 0x2e808080;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_0049043D((P_009E5084 *)((int)local_8 + 4), local_8->f18, 0);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007EF7B0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
        local_8->f04 += local_8->f0C;
        local_8->f06 += local_8->f0E;
        local_8->f08 += local_8->f10;
    }
}

/* @draft 0x00492655 ff7 func_00492655 */
void func_00492655(void)
{
    int local_10i;
    S_00492655_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_00492655_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EF7C8 = func_00688905(1, D_00AA0838);
    local_8e = local_Cd->f02;
    if (local_8e < 37) {
        local_10i = (local_8e << 12) / 37;
        local_4i = local_10i * 0x800 >> 12;
    } else {
        local_8e -= 37;
        if (local_8e < 10) {
            local_10i = (local_8e << 12) / 10;
            local_4i = (local_10i * 0x1800 >> 12) + 0x800;
        } else {
            local_8e -= 10;
            if (local_8e < 15) {
                local_10i = (local_8e << 12) / 15;
                local_4i = (local_10i * -0x1800 >> 12) + 0x2000;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    func_0049043D((P_009E5084 *)&D_007EF2C8, local_4i, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF7C8, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x00492786 ff7 func_00492786 */
void func_00492786(void)
{
    int local_14i;
    int local_10d;
    S_00492786_mC *local_Cf;
    int local_8f;
    S_00492786_m4 *local_4i;

    local_4i = (S_00492786_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8f = (local_4i->f02 * 128 & 0xff) + 128;
    while (local_8f >= 256) {
        local_Cf = (S_00492786_mC *)(func_005BEBC0((int)func_0049290C) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cf->f00 = local_4i->f02;
        *(Block8 *)((char *)local_Cf + 4) = *(Block8 *)&D_007EF2C8;
        local_Cf->f0E = 0;
        local_Cf->f0C = 0;
        D_00AA0808 = D_00AA0808 + (rand() & 0x7ff) + 0x400;
        local_Cf->f10 = D_00AA0808;
        if (0) {
            local_10d = 64;
        } else {
            local_10d = rand() % 32 + 32;
        }
        local_Cf->f1A = local_10d;
        if (rand() & 0x800) {
            local_Cf->f1A = -local_Cf->f1A;
        }
        if (0) {
            local_14i = 0x1800;
        } else {
            local_14i = rand() % 0x1000 + 0x800;
        }
        local_Cf->f18 = local_14i;
        local_8f -= 256;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 27) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x0049290C ff7 func_0049290C */
void func_0049290C(void)
{
    S_00494001_m10 *local_10i;
    int local_Cd;
    S_0049290C_m8 *local_8e;
    int local_4i;

    local_8e = (S_0049290C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AA0834 & 1)) {
        D_00AA0834 |= 1;
        D_00A9D3D0 = (P_00A97BB4 *)func_00660AC0(0);
    }
    local_4i = local_8e->f02;
    if (local_4i < 5) {
        local_Cd = (local_4i << 12) / 5;
        D_00A9D3D0->f00 = local_8e->f18 * local_Cd >> 12;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            D_00A9D3D0->f00 = local_8e->f18;
        } else {
            local_4i -= 5;
            if (local_4i < 5) {
                local_Cd = (local_4i << 12) / 5;
                D_00A9D3D0->f00 = local_8e->f18 * (0x1000 - local_Cd) >> 12;
            } else {
                local_8e->f00 = 0xffff;
                return;
            }
        }
    }
    func_00663133((S_00663133_8 *)D_00A97E20);
    func_006631C7((S_00660E0B_8 *)D_00A97E20);
    D_00A9D3D0->f34 = func_00662B3D((P_009E5084 *)((int)local_8e + 4), (S_00662B3D_C *)((int)D_00A9D3D0 + 46), (int *)((int)D_00A9D3D0 + 56), (int *)((int)D_00A9D3D0 + 60));
    func_00662598((P_009E5084 *)((int)local_8e + 12), (S_005D2B8F_C *)((int)D_00A9D3D0 + 16));
    func_006615B1((int *)((int)D_00A9D3D0 + 64), (int *)((int)D_00A9D3D0 + 68));
    D_00A9D3D0->f22 = D_00A9D3D0->f2E - D_00A9D3D0->f40;
    D_00A9D3D0->f26 = D_00A9D3D0->f30 - D_00A9D3D0->f44;
    D_00A9D3D0->f2A = func_006615D2();
    D_00A9D3D0->f08 = 0x1000;
    D_00A9D3D0->f04 = 0x1000;
    func_00662E50((S_005D2B8F_C *)((int)D_00A9D3D0 + 16), D_00A9D3D0);
    func_00663133((S_00663133_8 *)((int)D_00A9D3D0 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A9D3D0 + 16));
    func_00666D40();
    local_10i = func_00492B7F();
    local_10i->f04 = 0x32808080;
    local_10i->f14 = 0x32808040;
    local_10i->f0C = 0x32808040;
    func_00669EEE((S_00669EEE_m64 *)local_10i);
    if (!D_00DB2454) {
        local_8e->f02++;
        local_8e->f10 += local_8e->f1A;
    }
}

/* @draft 0x00492B7F ff7 func_00492B7F */
S_00494001_m10 *func_00492B7F(void)
{
    S_00441CD3_m80 *local_10i;
    int unused_Ch;
    int local_8e;
    int local_4i;

    local_10i = func_00666D07();
    func_006678B3((P_00A9D7E0 *)D_007EF7D8, (P_00A488B4 *)D_007EF7E0, (P_00A488B4 *)D_007EF7E8, (int)&local_4i, (int *)(int)&local_8e);
    local_10i->f00 = 0x6000000;
    return (S_00494001_m10 *)local_10i;
}

/* @draft 0x00492BBC ff7 func_00492BBC */
void func_00492BBC(void)
{
    int local_2C;
    S_00492BBC_m28 *local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int unused_18n;
    int local_14p;
    int local_10a;
    S_00492BBC_mC *local_Cj;
    int local_8h;
    int local_4i;

    local_Cj = (S_00492BBC_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EF800 = func_00688905(0, D_00AA0838);
    local_8h = local_Cj->f02;
    if (local_8h < 4) {
        local_1Ch = (local_8h << 12) / 4;
        local_24f = local_1Ch * 0x7b0c >> 12;
        D_00A97E98 = -(local_24f << 12) / 0x2328;
        if (!D_00DB2454) {
            local_20g = (u8)(local_8h * 512) + 512;
            local_4i = local_24f - 500;
            local_10a = 0xf61;
            while (local_20g >= 256) {
                local_28h = (S_00492BBC_m28 *)(func_005BEBC0((int)func_00492E97) * 32 + (int)&D_00BECDC8[0].f00);
                local_28h->f04 = 0;
                local_28h->f06 = 0;
                local_28h->f08 = local_4i;
                local_28h->f0C = 0;
                local_28h->f0E = 0;
                local_28h->f10 = rand() & 0xfff;
                local_4i -= local_10a;
                local_20g -= 256;
            }
        }
        local_14p = D_00BD27D8 + 112;
        local_2C = 12;
    } else {
        local_8h -= 4;
        if (local_8h < 35) {
            local_14p = D_00BD27D8 + 112;
            local_2C = 12;
        } else {
            local_8h -= 35;
            if (local_8h < 40) {
                local_1Ch = (local_8h << 12) / 40;
                local_1Ch = func_0048D64D(local_1Ch, 384);
                D_00A97E90 = (local_1Ch * 0x2b00 >> 12) + 0x500;
                D_00A97E88 = -D_00A97E90;
                local_14p = D_00BD27D8 + 120;
                local_2C = 0;
            } else {
                local_8h -= 40;
                if (local_8h < 30) {
                    local_14p = D_00BD27D8 + 120;
                    local_2C = 0;
                } else {
                    local_Cj->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    func_00661945((S_005D2B8F_C *)D_00A9B1A0, (char *)&D_00A97E88, (S_00660E0B_8 *)D_00A9D410);
    D_00A9D422 += D_007EF2C8;
    D_00A9D426 = D_00A9D426 + D_007EF2CA + 0x5dc;
    D_00A9D42A = D_00A9D42A + D_007EF2CC + 0x1d4c;
    func_00661945((S_005D2B8F_C *)D_00A97E20, D_00A9D410, (S_00660E0B_8 *)D_00A9D410);
    func_00663133((S_00663133_8 *)D_00A9D410);
    func_006631C7((S_00660E0B_8 *)D_00A9D410);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF800, local_14p, local_2C, D_00BEC990);
    if (!D_00DB2454) {
        local_Cj->f02++;
    }
}

/* @draft 0x00492E97 ff7 func_00492E97 */
void func_00492E97(void)
{
    int local_Cb;
    S_00492E97_m8 *local_8;
    int local_4i;

    local_8 = (S_00492E97_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D7D8 & 1)) {
        D_00A9D7D8 |= 1;
        D_00A97E40 = (P_00A97BB4 *)func_00660AC0(0);
    }
    D_007EF7F0 = func_00688905(15, D_00AA0838);
    local_4i = local_8->f02;
    if (local_4i < 10) {
        local_Cb = (local_4i << 12) / 10;
        local_Cb = func_0048D64D(local_Cb, 511);
        D_00A97E40->f08 = (local_Cb * 0x400 >> 12) + 0x400;
        D_00A97E40->f04 = D_00A97E40->f08;
        D_00A97E40->f00 = D_00A97E40->f04;
        D_007EF7FA = local_Cb;
    } else {
        local_8->f00 = 0xffff;
        return;
    }
    func_00662598((P_009E5084 *)((int)local_8 + 12), (S_005D2B8F_C *)((int)D_00A97E40 + 16));
    D_00A97E40->f22 = local_8->f04;
    D_00A97E40->f26 = local_8->f06;
    D_00A97E40->f2A = local_8->f08;
    func_00662E50((S_005D2B8F_C *)((int)D_00A97E40 + 16), D_00A97E40);
    func_00661945((S_005D2B8F_C *)D_00A9B1A0, (char *)((int)D_00A97E40 + 16), (S_00660E0B_8 *)((int)D_00A97E40 + 16));
    func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00A97E40 + 16), (S_00660E0B_8 *)((int)D_00A97E40 + 16));
    func_00663133((S_00663133_8 *)((int)D_00A97E40 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00A97E40 + 16));
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF7F0, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f02++;
        local_8->f10 += 128;
    }
}

/* @draft 0x004930A3 ff7 func_004930A3 */
void func_004930A3(void)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    S_004930A3_m10 *local_10;
    int local_Ci;
    int local_8h;
    S_004930A3_m4 *local_4i;

    local_4i = (S_004930A3_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D750 & 1)) {
        D_00A9D750 |= 1;
        D_00A97E0C = func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    for (local_Ci = 0; local_Ci < 1; local_Ci++) {
        local_10 = (S_004930A3_m10 *)(func_005BEBC0((int)func_004933DB) * 32 + (int)&D_00BECDC8[0].f00);
        local_10->f00 = rand() % 3;
        if (0) {
            local_14b = 0xbb8;
        } else {
            local_14b = rand() % 0x1770 - 0xbb8;
        }
        local_10->f04 = local_14b;
        local_10->f06 = 0;
        if (0) {
            local_18e = 0xbb8;
        } else {
            local_18e = rand() % 0x1770 - 0xbb8;
        }
        local_10->f08 = local_18e;
        D_00A97E0C->f00 = D_007EF2C8 - local_10->f04;
        D_00A97E0C->f04 = D_007EF2CA - local_10->f06;
        D_00A97E0C->f08 = D_007EF2CC - local_10->f08;
        while (D_00A97E0C->f00 < -0x4000 || (D_00A97E0C->f00 > 0x4000 || (D_00A97E0C->f04 < -0x4000 || (D_00A97E0C->f04 > 0x4000 || (D_00A97E0C->f08 < -0x4000 || D_00A97E0C->f08 > 0x4000))))) {
            D_00A97E0C->f00 >>= 1;
            D_00A97E0C->f04 >>= 1;
            D_00A97E0C->f08 >>= 1;
        }
        func_00663370(D_00A97E0C, D_00A97E0C);
        if (0) {
            local_1Cj = 500;
        } else {
            local_1Cj = rand() % 200 + 300;
        }
        local_8h = local_1Cj;
        local_10->f0C = D_00A97E0C->f00 * local_8h >> 12;
        local_10->f0E = D_00A97E0C->f04 * local_8h >> 12;
        local_10->f10 = D_00A97E0C->f08 * local_8h >> 12;
        if (0) {
            local_20i = 100;
        } else {
            local_20i = rand() % 30 + 70;
        }
        local_8h = local_20i;
        local_10->f14 = -D_00A97E0C->f00 * local_8h >> 12;
        local_10->f16 = 0;
        local_10->f18 = -D_00A97E0C->f08 * local_8h >> 12;
        if (0) {
            local_24k = 288;
        } else {
            local_24k = rand() % 256 + 32;
        }
        D_007EF820->f10 = local_24k;
        local_10->f1C = D_007EF820;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 40) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x004933DB ff7 func_004933DB */
void func_004933DB(void)
{
    int local_Cb;
    S_004933DB_m8 *local_8;
    int local_4i;

    local_8 = (S_004933DB_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D3D4 & 1)) {
        D_00A9D3D4 |= 1;
        D_00A9D3C8 = (P_00A9D3C8 *)func_00660AC0(0);
    }
    local_4i = local_8->f02;
    if (local_4i < 20) {
        D_007EF81A = 0;
    } else {
        local_4i -= 20;
        if (local_4i < 10) {
            local_Cb = (local_4i << 12) / 10;
            D_007EF81A = local_Cb;
        } else {
            local_8->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)local_8->f1C, (S_005D2B8F_C *)((int)D_00A9D3C8 + 24));
    D_00A9D3C8->f2A = local_8->f04;
    D_00A9D3C8->f2E = local_8->f06;
    D_00A9D3C8->f32 = local_8->f08;
    D_00A9D3C8->f10 = local_8->f1C->f10;
    D_00A9D3C8->f0C = D_00A9D3C8->f10;
    D_00A9D3C8->f08 = D_00A9D3C8->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00A9D3C8 + 24), (P_00A97BB4 *)((int)D_00A9D3C8 + 8));
    func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00A9D3C8 + 24), (S_00660E0B_8 *)((int)D_00A9D3C8 + 24));
    func_00663133((S_00663133_8 *)((int)D_00A9D3C8 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A9D3C8 + 24));
    func_00662E1F(0, 0, 0);
    D_007EF810 = func_00688905(D_007EF2B0[local_8->f00], D_00AA0838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF810, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f04 += local_8->f0C;
        local_8->f06 += local_8->f0E;
        local_8->f08 += local_8->f10;
        local_8->f0C = (local_8->f0C * 0xf80 >> 12) + local_8->f14;
        local_8->f0E = local_8->f0E * 0xf80 >> 12;
        local_8->f10 = (local_8->f10 * 0xf80 >> 12) + local_8->f18;
        local_Cb = (local_8->f02 << 12) / 30;
        local_Cb = func_0048D64D(local_Cb, -736);
        local_8->f1C->f00 += local_Cb * 786 >> 12;
        local_8->f1C->f02 += 0 * local_4i >> 12;
        local_8->f1C->f04 += local_Cb * 37 >> 12;
        local_8->f02++;
    }
}

/* @draft 0x004936E5 ff7 func_004936E5 */
void func_004936E5(void)
{
    int local_14i;
    int unused_10;
    S_004936E5_mC *local_Cf;
    int local_8f;
    int local_4i;

    local_Cf = (S_004936E5_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007EF828 = func_00688905(2, D_00AA0838);
    local_8f = local_Cf->f02;
    if (local_8f < 15) {
        D_007EF832 = 0;
    } else {
        local_8f -= 15;
        if (local_8f < 15) {
            local_14i = (local_8f << 12) / 15;
            D_007EF832 = local_14i;
        } else {
            local_Cf->f00 = 0xffff;
            return;
        }
    }
    local_14i = (local_Cf->f02 << 12) / 30;
    local_14i = func_0048D64D(local_14i, -528);
    local_4i = (local_14i * 0x4b00 >> 12) + 0x500;
    func_0049043D((P_009E5084 *)D_007EF838, local_4i, 0);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF828, D_00BD27D8 + 0x4060, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cf->f02++;
    }
}

/* @draft 0x0049380F ff7 func_0049380F */
void func_0049380F(void)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    S_0049380F_mC *local_Ch;
    int local_8g;
    S_0049380F_m4 *local_4i;

    local_4i = (S_0049380F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    for (local_8g = 0; local_8g < 6; local_8g++) {
        local_Ch = (S_0049380F_mC *)(func_005BEBC0((int)func_00493981) * 32 + (int)&D_00BECDC8[0].f00);
        local_Ch->f00 = rand() % 3;
        if (0) {
            local_10c = 0x7d0;
        } else {
            local_10c = rand() % 0xfa0 - 0x7d0;
        }
        local_Ch->f04 = local_10c;
        local_Ch->f06 = 0xb1e0;
        if (0) {
            local_14d = 0x7d0;
        } else {
            local_14d = rand() % 0xfa0 - 0x7d0;
        }
        local_Ch->f08 = local_14d;
        if (0) {
            local_18f = 100;
        } else {
            local_18f = rand() % 100;
        }
        local_Ch->f0E = local_18f;
        if (0) {
            local_1Ck = 576;
        } else {
            local_1Ck = rand() % 496 + 80;
        }
        local_Ch->f18 = local_1Ck;
        local_Ch->f14 = rand() & 0xffffff;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 10) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00493981 ff7 func_00493981 */
void func_00493981(void)
{
    int unused_Cj;
    S_00493981_m8 *local_8;
    int unused_4m;

    local_8 = (S_00493981_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A97E10 & 1)) {
        D_00A97E10 |= 1;
        D_00A9D7D0 = (P_009E5084 *)func_00660AC0(0);
    }
    D_00A9D7D0->f00 = local_8->f14 * 16;
    D_00A9D7D0->f02 = local_8->f15 * 16;
    D_00A9D7D0->f04 = local_8->f16 * 16;
    func_00662598(D_00A9D7D0, (S_005D2B8F_C *)((int)D_00A9D7D0 + 24));
    D_00A9D7D0->f2A = local_8->f04 + func_00493BCA(local_8->f06);
    D_00A9D7D0->f2E = local_8->f06;
    D_00A9D7D0->f32 = local_8->f08;
    D_00A9D7D0->f10 = local_8->f18;
    D_00A9D7D0->f0C = D_00A9D7D0->f10;
    D_00A9D7D0->f08 = D_00A9D7D0->f0C;
    func_00662E50((S_005D2B8F_C *)((int)D_00A9D7D0 + 24), (P_00A97BB4 *)((int)D_00A9D7D0 + 8));
    func_00661945((S_005D2B8F_C *)D_00A97E20, (char *)((int)D_00A9D7D0 + 24), (S_00660E0B_8 *)((int)D_00A9D7D0 + 24));
    func_00663133((S_00663133_8 *)((int)D_00A9D7D0 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00A9D7D0 + 24));
    D_007EF840 = func_00688905(D_007EF2B0[local_8->f00], D_00AA0838);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007EF840, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_8->f06 += local_8->f0E;
        if (local_8->f06 >= 0) {
            local_8->f00 = 0xffff;
        } else {
            local_8->f0E = (local_8->f0E * 0xfc0 >> 12) + 60;
            local_8->f14++;
            local_8->f15 += 8;
            local_8->f16 += 16;
            local_8->f02++;
        }
    }
}

/* @draft 0x00493BCA ff7 func_00493BCA */
int func_00493BCA(int arg0)
{
    return arg0 * -0x1388 / -0x4e20;
}

/* @draft 0x00493BE0 ff7 func_00493BE0 */
void func_00493BE0(s16 arg0)
{
    s16 *local_4i;

    local_4i = (s16 *)(func_005BEBC0((int)func_00493C0D) * 32 + (int)&D_00BECDC8[0].f00);
    *local_4i = arg0;
}

/* @draft 0x00493C0D ff7 func_00493C0D */
void func_00493C0D(void)
{
    S_00493C0D_m10 *local_10i;
    int local_Cd;
    S_00493C0D_m8 *local_8e;
    int local_4i;

    local_8e = (S_00493C0D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = (S_00493C0D_m10 *)(local_8e->f00 * 0x1aec + (int)&D_00BD2828[0].f00);
    if (!(D_00AA0784 & 1)) {
        D_00AA0784 |= 1;
        D_00A97DE4 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        if (!local_8e->f02) {
            local_8e->f04 = local_10i->f166;
            local_8e->f06 = local_10i->f168;
            local_8e->f08 = local_10i->f16A;
        }
        local_4i = local_8e->f02;
        if (local_4i < 45) {
            local_Cd = (local_4i << 12) / 45;
            local_10i->f168 = local_Cd * -0x1388 >> 12;
        } else {
            local_4i -= 45;
            if (local_4i < 100) {
                local_Cd = (local_4i << 12) / 100;
                local_10i->f168 = local_Cd * -0x4e20 >> 12;
            } else {
                local_4i -= 100;
                if (local_4i < 320) {
                    if (!local_4i) {
                        local_10i->f168 = 0;
                    }
                } else {
                    local_4i -= 320;
                    if (local_4i < 30) {
                    } else {
                        local_4i -= 30;
                        if (local_4i < 40) {
                            if (!local_4i) {
                                local_8e->f0E = 0;
                                local_10i->f168 += 0xb1e0;
                            }
                            if (local_10i->f168 < 0) {
                                local_10i->f168 += local_8e->f0E;
                                local_8e->f0E = (local_8e->f0E * 0xfc0 >> 12) + 60;
                                D_00A97DE4->f00 = func_00493BCA(local_10i->f168);
                                D_00A97DE4->f02 = 0;
                                D_00A97DE4->f04 = 0;
                                func_006617FF((S_005D2B8F_C *)&D_00A97DE8, (P_009E5084 *)D_00A97DE4, D_00A97DE4);
                                local_10i->f166 = local_8e->f04 + D_00A97DE4->f00;
                                local_10i->f16A = local_8e->f08 + D_00A97DE4->f04;
                            } else {
                                local_10i->f168 = 0;
                            }
                        } else {
                            *(Block8 *)((char *)local_10i + 358) = *(Block8 *)((char *)local_8e + 4);
                            local_8e->f00 = 0xffff;
                            return;
                        }
                    }
                }
            }
        }
        local_8e->f02++;
    }
}

/* @draft 0x00493EB9 ff7 func_00493EB9 */
void func_00493EB9(void)
{
    int local_14i;
    int local_10d;
    S_00493EB9_mC *local_Cf;
    int local_8f;
    S_00493EB9_m4 *local_4i;

    local_4i = (S_00493EB9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8f = (local_4i->f02 * 256 & 0xff) + 256;
    while (local_8f >= 256) {
        local_Cf = (S_00493EB9_mC *)(func_005BEBC0((int)func_00494001) * 32 + (int)&D_00BECDC8[0].f00);
        local_Cf->f00 = local_4i->f02;
        local_Cf->f04 = 0xec78;
        local_Cf->f06 = 0xb1e0;
        local_Cf->f08 = 0;
        local_Cf->f0E = 0;
        local_Cf->f0C = 0;
        if (0) {
            local_10d = 0x600;
        } else {
            local_10d = rand() % 0x800 - 512;
        }
        local_Cf->f10 = local_10d;
        if (0) {
            local_14i = 0x1800;
        } else {
            local_14i = rand() % 0x1000 + 0x800;
        }
        local_Cf->f18 = local_14i;
        local_8f -= 256;
    }
    local_4i->f02++;
    if (local_4i->f02 >= 40) {
        local_4i->f00 = 0xffff;
    }
}

/* @draft 0x00494001 ff7 func_00494001 */
void func_00494001(void)
{
    S_00494001_m10 *local_10i;
    int local_Cd;
    S_00494001_m8 *local_8e;
    int local_4i;

    local_8e = (S_00494001_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A9D40C & 1)) {
        D_00A9D40C |= 1;
        D_00AA0780 = (P_00A97BB4 *)func_00660AC0(0);
    }
    local_4i = local_8e->f02;
    if (local_4i < 5) {
        local_Cd = (local_4i << 12) / 5;
        D_00AA0780->f00 = local_8e->f18 * local_Cd >> 12;
    } else {
        local_4i -= 5;
        if (local_4i < 0) {
            D_00AA0780->f00 = local_8e->f18;
        } else {
            local_4i = local_4i;
            if (local_4i < 5) {
                local_Cd = (local_4i << 12) / 5;
                D_00AA0780->f00 = local_8e->f18 * (0x1000 - local_Cd) >> 12;
            } else {
                local_8e->f00 = 0xffff;
                return;
            }
        }
    }
    func_00663133((S_00663133_8 *)D_00A97E20);
    func_006631C7((S_00660E0B_8 *)D_00A97E20);
    D_00AA0780->f34 = func_00662B3D((P_009E5084 *)((int)local_8e + 4), (S_00662B3D_C *)((int)D_00AA0780 + 46), (int *)((int)D_00AA0780 + 56), (int *)((int)D_00AA0780 + 60));
    func_00662598((P_009E5084 *)((int)local_8e + 12), (S_005D2B8F_C *)((int)D_00AA0780 + 16));
    func_006615B1((int *)((int)D_00AA0780 + 64), (int *)((int)D_00AA0780 + 68));
    D_00AA0780->f22 = D_00AA0780->f2E - D_00AA0780->f40;
    D_00AA0780->f26 = D_00AA0780->f30 - D_00AA0780->f44;
    D_00AA0780->f2A = func_006615D2();
    D_00AA0780->f08 = 0x1000;
    D_00AA0780->f04 = 0x1000;
    func_00662E50((S_005D2B8F_C *)((int)D_00AA0780 + 16), D_00AA0780);
    func_00663133((S_00663133_8 *)((int)D_00AA0780 + 16));
    func_006631C7((S_00660E0B_8 *)((int)D_00AA0780 + 16));
    func_00666D40();
    local_10i = func_00492B7F();
    local_10i->f04 = 0x32808080;
    local_10i->f14 = 0x32208080;
    local_10i->f0C = 0x32208080;
    func_00669EEE((S_00669EEE_m64 *)local_10i);
    if (!D_00DB2454) {
        local_8e->f02++;
        if (local_8e->f02 + local_8e->f00 >= 40) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x00494278 ff7 func_00494278 */
void func_00494278(void)
{
    int local_4i;

    if (!D_00A97E18) {
        for (local_4i = 0; local_4i < 10; local_4i++) {
            if (D_00A9D758 & 1 << local_4i) {
                D_00AA0820[local_4i] = D_00BD2828[local_4i].f25;
                D_00BD2828[local_4i].f25 |= 0x10;
            }
        }
    } else {
        for (local_4i = 0; local_4i < 10; local_4i++) {
            if (D_00A9D758 & 1 << local_4i) {
                D_00BD2828[local_4i].f25 = D_00AA0820[local_4i];
            }
        }
    }
    D_00A97E18 ^= 1;
}
