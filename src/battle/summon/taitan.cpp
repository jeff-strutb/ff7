#include "game.h"

/* @draft 0x0059B000 ff7 func_0059B000 */
void func_0059B000(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BC1C6C) {
        local_E4o = 3;
        local_4i = (S_00428FFC_mC *)D_008BF2D0;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/TAITAN", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BC1C6C, local_18e);
        func_0073F54D(D_008BAB60);
    }
}

/* @draft 0x0059B0A1 ff7 func_0059B0A1 */
void func_0059B0A1(S_0059B0A1_8 *arg0, S_0059B0A1_C *arg1, int arg2, int arg3, S_0059B0A1_18 *arg4)
{
    float local_8a;
    float local_4i;

    local_4i = (float)arg2 / 4096.0f;
    local_8a = (float)arg3 / 4096.0f;
    arg4->f00 = (int)((float)arg0->f00 * local_4i + (float)arg1->f00 * local_8a);
    arg4->f02 = (int)((float)arg0->f02 * local_4i + (float)arg1->f02 * local_8a);
    arg4->f04 = (int)((float)arg0->f04 * local_4i + (float)arg1->f04 * local_8a);
}

/* @draft 0x0059B14A ff7 func_0059B14A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0059B14A(int arg0, int arg1)
{
    memcpy((char *)&D_008BAB78, D_008BB968, 0xdec);
    memcpy((char *)&D_008BCA80, D_008BDAD8, 0x1054);
    memcpy((char *)&D_008BEB30, D_008BEEB0, 896);
    D_00BBFBA4 = 0;
    D_00BBFBA2 = D_00BBFBA4;
    D_00BBFBA0 = D_00BBFBA2;
    D_00BC1C74 = 0;
    D_00BC1C72 = D_00BC1C74;
    D_00BC1C70 = D_00BC1C72;
    func_0059B000();
    func_0059B1E3(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0059B1E3 ff7 func_0059B1E3 */
void func_0059B1E3(int arg0, int arg1)
{
    int unused_50b[16];
    int local_10d;
    int local_Cf;
    int local_8f;
    s16 local_4i;

    D_00BBFBD6 = 0;
    D_00BBFBD2 = D_00BBFBD6;
    func_005BFE39(D_00BBFC0C = arg0, (S_005BFE39_C *)(int)&local_8f);
    if (local_4i < D_00BD2828[arg1].f16A) {
        D_00BBFBDA = local_4i + 0xbb8;
        D_00BC1C72 = 0x800;
    } else {
        D_00BBFBDA = local_4i - 0xbb8;
    }
    func_00662598((P_009E5084 *)&D_00BC1C70, (S_005D2B8F_C *)D_00BBFBC0);
    func_0059FC64();
    func_0059FEF0();
    func_005BEBC0((int)func_0059C47F);
    D_00BBFBBC = D_00BEE73C;
    for (local_Cf = 4; local_Cf < 10; local_Cf++) {
        *(Block8 *)((char *)D_00BBFC10 + local_Cf * 8) = *(Block8 *)((char *)D_00BD2828 + local_Cf * 6892 + 358);
        if (!(D_00BEE73C & 1 << local_Cf)) {
            for (local_10d = 4; local_10d < 10; local_10d++) {
                if (local_Cf != local_10d && (D_00BEE73C & 1 << local_10d && (D_00BD2828[local_Cf].f166 == D_00BD2828[local_10d].f166 && D_00BD2828[local_Cf].f16A == D_00BD2828[local_10d].f16A))) {
                    D_00BBFBBC |= 1 << local_Cf;
                }
            }
        }
    }
    if (rand() & 0x100) {
        func_0059B3E0((int)D_008BF320, (int)D_00BBFBC0, arg1);
    } else {
        func_0059B3E0((int)D_008BF430, (int)D_00BBFBC0, arg1);
    }
    D_00BEE214 |= 8;
}

/* @draft 0x0059B3E0 ff7 func_0059B3E0 */
void func_0059B3E0(int arg0, int arg1, int arg2)
{
    S_0059B3E0_m4 *local_4i;

    local_4i = (S_0059B3E0_m4 *)(func_005BEBC0((int)func_0059B420) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x0059B420 ff7 func_0059B420 */
void func_0059B420(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_0059B420_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_0059B420_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_0059B420_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_0059B420_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00BC1C42 = 0;
            D_00BBFBE2 = 0;
            D_00BC1C4C = 0xffff;
            D_00BBFBEC = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00BC1C42 || !D_00BBFBE2) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00BBFC60 = (P_00BBFC60 *)&D_00BC1C40;
                D_00BBFC64 = (P_00BBFC64 *)&D_00BBFBE0;
            } else {
                D_00BBFC60 = (P_00BBFC60 *)&D_00BBFBE0;
                D_00BBFC64 = (P_00BBFC64 *)&D_00BC1C40;
            }
            D_00BBFC60->f00 = local_12C & ~0xc0;
            switch ((u32)D_00BBFC60->f00) {
            case 0:
                D_00BBFC60->f02 = func_0059C366((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00BBFC60->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBFC60->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBFC60->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00BBFC60->f02 = func_0059C366((int *)((int)local_Ci + 12));
                D_00BBFC60->f20 = (*local_Ci->f0C - D_00BBFC60->f10) / D_00BBFC60->f02;
                local_Ci->f0C++;
                D_00BBFC60->f22 = (*local_Ci->f0C - D_00BBFC60->f12) / D_00BBFC60->f02;
                local_Ci->f0C++;
                D_00BBFC60->f24 = (*local_Ci->f0C - D_00BBFC60->f14) / D_00BBFC60->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00BBFC64->f10 - D_00BBFC60->f10;
                local_18e->f02 = D_00BBFC64->f12 - D_00BBFC60->f12;
                local_18e->f04 = D_00BBFC64->f14 - D_00BBFC60->f14;
                D_00BBFC60->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00BBFC60 + 24) = *(Block8 *)((char *)D_00BBFC60 + 16);
                D_00BBFC60->f02 = func_0059C366((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBFC60->f20 = (local_18e->f00 - D_00BBFC60->f10) / D_00BBFC60->f02;
                D_00BBFC60->f22 = (local_18e->f02 - D_00BBFC60->f12) / D_00BBFC60->f02;
                D_00BBFC60->f24 = (local_18e->f04 - D_00BBFC60->f14) / D_00BBFC60->f02;
                switch (D_00BBFC64->f00) {
                case 2:
                    local_20f->f00 = D_00BBFC64->f10 + D_00BBFC64->f20 * D_00BBFC64->f02;
                    local_20f->f02 = D_00BBFC64->f12 + D_00BBFC64->f22 * D_00BBFC64->f02;
                    local_20f->f04 = D_00BBFC64->f14 + D_00BBFC64->f24 * D_00BBFC64->f02;
                    break;
                default:
                    local_20f->f00 = D_00BBFC64->f10;
                    local_20f->f02 = D_00BBFC64->f12;
                    local_20f->f04 = D_00BBFC64->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00BBFC60->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00BBFC60->f04) / D_00BBFC60->f02;
                break;
            case 4:
                D_00BBFC60->f02 = func_0059C366((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00BBFC60->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00BBFC60->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00BBFC60->f14;
                local_Ci->f0C++;
                D_00BBFC60->f18 = (local_18e->f00 - D_00BBFC60->f20 * D_00BBFC60->f02) * 2 / (D_00BBFC60->f02 * D_00BBFC60->f02);
                D_00BBFC60->f1A = (local_18e->f02 - D_00BBFC60->f22 * D_00BBFC60->f02) * 2 / (D_00BBFC60->f02 * D_00BBFC60->f02);
                D_00BBFC60->f1C = (local_18e->f04 - D_00BBFC60->f24 * D_00BBFC60->f02) * 2 / (D_00BBFC60->f02 * D_00BBFC60->f02);
                break;
            case 5:
                D_00BBFC60->f02 = func_0059C366((int *)((int)local_Ci + 12));
                D_00BBFC60->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00BBFC60->f04 = 0;
                D_00BBFC60->f08 = 0x1000 / D_00BBFC60->f02;
                D_00BBFC60->f18 = D_00BBFC60->f10;
                D_00BBFC60->f1A = D_00BBFC60->f12;
                D_00BBFC60->f1C = D_00BBFC60->f14;
                D_00BBFC60->f20 = *local_Ci->f0C - D_00BBFC60->f10;
                local_Ci->f0C++;
                D_00BBFC60->f22 = *local_Ci->f0C - D_00BBFC60->f12;
                local_Ci->f0C++;
                D_00BBFC60->f24 = *local_Ci->f0C - D_00BBFC60->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00BBFC60->f0C = *local_Ci->f0C++)) {
                    D_00BBFC60->f0C = local_Ci->f14;
                }
                D_00BBFC60->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00BBFC60->f0C = 0xffff;
                break;
            case 9:
                D_00BBFC60->f02 = func_0059C366((int *)((int)local_Ci + 12));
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
        D_00BBFC60 = (P_00BBFC60 *)&D_00BC1C40;
        D_00BBFC64 = (P_00BBFC64 *)&D_00BBFBE0;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00BBFC60->f00) {
            case 0:
                break;
            case 4:
                D_00BBFC60->f20 += D_00BBFC60->f18;
                D_00BBFC60->f22 += D_00BBFC60->f1A;
                D_00BBFC60->f24 += D_00BBFC60->f1C;
            case 2:
                D_00BBFC60->f10 += D_00BBFC60->f20;
                D_00BBFC60->f12 += D_00BBFC60->f22;
                D_00BBFC60->f14 += D_00BBFC60->f24;
                break;
            case 3:
                D_00BBFC60->f18 += D_00BBFC60->f20;
                D_00BBFC60->f1A += D_00BBFC60->f22;
                D_00BBFC60->f1C += D_00BBFC60->f24;
                D_00BBFC60->f04 += D_00BBFC60->f08;
                local_8h->f00 = D_00BBFC64->f10 - D_00BBFC60->f18;
                local_8h->f04 = D_00BBFC64->f12 - D_00BBFC60->f1A;
                local_8h->f08 = D_00BBFC64->f14 - D_00BBFC60->f1C;
                func_00663433(local_8h, local_18e);
                D_00BBFC60->f10 = D_00BBFC64->f10 - (local_18e->f00 * D_00BBFC60->f04 >> 12);
                D_00BBFC60->f12 = D_00BBFC64->f12 - (local_18e->f02 * D_00BBFC60->f04 >> 12);
                D_00BBFC60->f14 = D_00BBFC64->f14 - (local_18e->f04 * D_00BBFC60->f04 >> 12);
                break;
            case 5:
                D_00BBFC60->f04 += D_00BBFC60->f08;
                local_4i = D_00BBFC60->f04;
                local_4i = func_0059C3A0(local_4i, D_00BBFC60->f28);
                D_00BBFC60->f10 = D_00BBFC60->f18 + (D_00BBFC60->f20 * local_4i >> 12);
                D_00BBFC60->f12 = D_00BBFC60->f1A + (D_00BBFC60->f22 * local_4i >> 12);
                D_00BBFC60->f14 = D_00BBFC60->f1C + (D_00BBFC60->f24 * local_4i >> 12);
            }
            D_00BBFC60->f02--;
            D_00BBFC60 = (P_00BBFC60 *)&D_00BBFBE0;
            D_00BBFC64 = (P_00BBFC64 *)&D_00BC1C40;
        }
    }
    if (local_Ci->f10) {
        if (D_00BC1C40 != 9) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00BC1C4C == -1) {
                func_0066298C((P_009E5084 *)&D_00BC1C50, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00BC1C50, local_8h);
                if (D_00BC1C4E != -1) {
                    func_005D2D70(D_00BC1C4C, D_00BC1C4E, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00BC1C4C].f166;
                    local_18e->f02 = D_00BD2828[D_00BC1C4C].f168;
                    local_18e->f04 = D_00BD2828[D_00BC1C4C].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00BBFBE0 != 9) {
            if (D_00BBFBEC == -1) {
                func_0066298C((P_009E5084 *)&D_00BBFBF0, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00BBFBF0, local_8h);
                if (D_00BBFBEE != -1) {
                    func_005D2D70(D_00BBFBEC, D_00BBFBEE, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00BBFBEC].f166;
                    local_18e->f02 = D_00BD2828[D_00BBFBEC].f168;
                    local_18e->f04 = D_00BD2828[D_00BBFBEC].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00BC1C40 != 9) {
            *(int *)&D_00BE3808 = D_00BC1C50;
            *(int *)&D_00BE380C = D_00BC1C54;
        }
        if (D_00BBFBE0 != 9) {
            *(int *)&D_00BEC850 = D_00BBFBF0;
            *(int *)&D_00BEC854 = D_00BBFBF4;
        }
    }
}

/* @draft 0x0059C366 ff7 func_0059C366 */
s16 func_0059C366(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00BBFBA6[-local_4i];
    }
    return local_4i;
}

/* @draft 0x0059C3A0 ff7 func_0059C3A0 */
int func_0059C3A0(int arg0, int arg1)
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

/* @draft 0x0059C47F ff7 func_0059C47F */
void func_0059C47F(void)
{
    S_0059C47F_m1C *local_1Ck;
    int local_18f;
    S_004FAA1C_m14 *local_14d;
    int local_10c;
    S_0059C47F_mC *local_Ch;
    P_00A21A58 *local_8g;
    int local_4i;

    local_Ch = (S_0059C47F_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
        return;
    }
    local_8g = func_00660AC0(0);
    local_10c = (int)local_8g + 16;
    local_4i = local_Ch->f02;
    if (local_4i < 4) {
        if (local_4i == 3) {
            if (D_0099E20C != 2) {
                D_008BF698 = D_0099C3FC;
                D_008BF69A = D_0099C400;
                D_008BF69C = 96;
                D_008BF69E = 128;
            } else {
                D_008BF698 = D_0099C3FC;
                D_008BF69A = D_0099C400;
                D_008BF69C = 192;
                D_008BF69E = 256;
            }
            func_0059CAFA((S_0059CAFA_8 *)D_008BF6A0, (S_0059CAFA_C *)&D_008BF698);
        }
    } else {
        local_4i -= 4;
        if (local_4i < 15) {
            if (!local_4i) {
                func_005BEBC0((int)func_0059CF0F);
                func_0059C9C6(10, 0);
                func_005BFF63(34, 64, 1);
            }
            if (local_4i == 10) {
                func_0059C9C6(0, 0);
            }
        } else {
            local_4i -= 15;
            if (local_4i < 25) {
                if (!local_4i) {
                    local_14d = func_005BFA10(1);
                    local_14d->f04 = D_00BBFBD2;
                    local_14d->f06 = 0;
                    local_14d->f08 = D_00BBFBDA;
                    local_14d->f10 = D_00BC1C72 ^ 0x800;
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 25;
                if (local_4i < 20) {
                } else {
                    local_4i -= 20;
                    if (local_4i < 15) {
                        if (local_4i == 10) {
                            func_0059C9C6(10, 0);
                        }
                    } else {
                        local_4i -= 15;
                        if (local_4i < 10) {
                        } else {
                            local_4i -= 10;
                            if (local_4i < 10) {
                                if (local_4i == 9) {
                                    func_0059CAFA((S_0059CAFA_8 *)D_008BF6A8, (S_0059CAFA_C *)&D_008BF698);
                                }
                            } else {
                                local_4i -= 10;
                                if (local_4i < 30) {
                                    if (!local_4i) {
                                        local_1Ck = (S_0059C47F_m1C *)(func_005BEBC0((int)func_0059E313) * 32 + (int)&D_00BECDC8[0].f00);
                                        local_1Ck->f04 = 0;
                                        local_1Ck->f06 = 0;
                                        local_1Ck->f08 = 0x1388;
                                    }
                                    if (local_4i == 10) {
                                        func_0059C9C6(0, 0);
                                    }
                                } else {
                                    local_4i -= 30;
                                    if (local_4i < 5) {
                                    } else {
                                        local_4i -= 5;
                                        if (local_4i < 15) {
                                            if (!local_4i) {
                                                local_14d = func_005BFA10(2);
                                                func_005BFF63(34, 64, 2);
                                                func_0073BF7B(332, 1);
                                                func_0073BF7B(333, 1);
                                                func_0073BF7B(334, 1);
                                            }
                                        } else {
                                            local_4i -= 15;
                                            if (local_4i < 10) {
                                            } else {
                                                local_4i -= 10;
                                                if (local_4i < 5) {
                                                } else {
                                                    local_4i -= 5;
                                                    if (local_4i < 15) {
                                                        if (!local_4i) {
                                                            for (local_18f = 0; local_18f < 10; local_18f++) {
                                                                if (D_00BBFBBC & 1 << local_18f) {
                                                                    *(Block8 *)((char *)D_00BD2828 + local_18f * 6892 + 358) = *(Block8 *)((char *)D_00BBFC10 + local_18f * 8);
                                                                    D_00BD2828[local_18f].f15E = 0;
                                                                }
                                                            }
                                                            func_0059C9C6(100, 6);
                                                            func_005BFF63(34, 64, 3);
                                                            func_0073BF7B(329, 0);
                                                            func_0073BF7B(330, 0);
                                                            func_0073BF7B(331, 0);
                                                        }
                                                    } else {
                                                        local_4i -= 20;
                                                        if (local_4i < 20) {
                                                            if (!local_4i) {
                                                                for (local_18f = 0; local_18f < 10; local_18f++) {
                                                                    if (D_00BBFC0C & 1 << local_18f) {
                                                                        func_005C00C8(local_18f);
                                                                    }
                                                                }
                                                            }
                                                        } else {
                                                            func_0059C9C6(0, 0);
                                                            D_00BEE214 = 0;
                                                            local_Ch->f00 = 0xffff;
                                                            if (D_008BF55C >= 0) {
                                                                func_00429868(D_008BF55C);
                                                                D_008BF55C = -1;
                                                            }
                                                            if (D_008BF558 >= 0) {
                                                                func_00429868(D_008BF558);
                                                                D_008BF558 = -1;
                                                            }
                                                            if (D_008BF564 >= 0) {
                                                                func_00429868(D_008BF564);
                                                                D_008BF564 = -1;
                                                            }
                                                            if (D_008BF560 >= 0) {
                                                                func_00429868(D_008BF560);
                                                                D_008BF560 = -1;
                                                            }
                                                            func_0073BF7B(335, 2);
                                                            func_0073BF7B(336, 2);
                                                            func_0073BF7B(337, 2);
                                                            func_0073BF7B(338, 3);
                                                            func_0073BF7B(339, 3);
                                                            func_0073BF7B(340, 3);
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
    local_Ch->f02++;
}

/* @draft 0x0059C9C6 ff7 func_0059C9C6 */
void func_0059C9C6(int arg0, s16 arg1)
{
    if (arg0) {
        if (!D_00BC1C78) {
            D_00BC1C78 = (P_00BC1C78 *)(func_005BEBC0((int)func_0059CA31) * 32 + (int)&D_00BECDC8[0].f00);
        }
        D_00BC1C78->f00 = arg0;
        D_00BC1C78->f16 = arg1;
    } else if (D_00BC1C78) {
        D_00BC1C78->f00 = 0xffff;
        D_00BC1C78 = 0;
    }
}

/* @draft 0x0059CA31 ff7 func_0059CA31 */
void func_0059CA31(void)
{
    S_0059CA31_m4 *local_4i;

    local_4i = (S_0059CA31_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (local_4i->f00 == -1) {
    } else {
        if (local_4i->f02 & 1) {
            D_00BE380A += local_4i->f00;
            D_00BEC852 += local_4i->f00;
        } else {
            D_00BE380A -= local_4i->f00;
            D_00BEC852 -= local_4i->f00;
        }
        if (!D_00DB2454) {
            local_4i->f00 -= local_4i->f16;
            if (local_4i->f00 < 0) {
                local_4i->f00 = 0;
            }
            local_4i->f02++;
        }
    }
}

/* @draft 0x0059CAFA ff7 func_0059CAFA */
void func_0059CAFA(S_0059CAFA_8 *arg0, S_0059CAFA_C *arg1)
{
    S_00428FFC_mC *local_Cb;
    S_004A9F41_m10 *local_8;
    S_00663133_8 *local_4i;

    if (!D_00BC1C72) {
        D_008BF57A = -arg0->f00 - D_00BBFBD2;
        D_008BF57E = -arg0->f04 - D_00BBFBDA;
        D_008BF582 = arg0->f02;
        local_4i = (S_00663133_8 *)D_008BF568;
    } else {
        D_008BF59A = arg0->f00 - D_00BBFBD2;
        D_008BF59E = arg0->f04 - D_00BBFBDA;
        D_008BF5A2 = arg0->f02;
        local_4i = (S_00663133_8 *)D_008BF588;
    }
    func_00663133(local_4i);
    func_006631C7((S_00660E0B_8 *)local_4i);
    if (D_0099F688 && *(int *)D_0099F688) {
        local_Cb = (S_00428FFC_mC *)*(int *)D_0099F688;
        local_8 = func_0042989E();
        if (local_8) {
            local_8->f00 = 1;
            local_8->f04 = func_005E37AE(1, local_Cb);
            func_006612A9(local_4i, (S_006612A9_C *)((int)local_8 + 136));
            local_8->fC8 = 0;
            local_8->fCC = 12;
            local_8->fD0 = 4;
            local_8->fDC = arg1->f00;
            local_8->fE0 = arg1->f02;
            local_8->fE4 = arg1->f04;
            local_8->fE8 = arg1->f06;
            local_8->f10C = 1;
            local_8->f110 = 1;
            D_008BF55C = local_8->f114;
        }
        local_8 = func_0042989E();
        if (local_8) {
            local_8->f00 = 1;
            local_8->f04 = func_005E37AE(1, local_Cb);
            func_006612A9(local_4i, (S_006612A9_C *)((int)local_8 + 136));
            local_8->fC8 = 0;
            local_8->fCC = 12;
            local_8->fD0 = 1;
            local_8->fDC = arg1->f00;
            local_8->fE0 = arg1->f02;
            local_8->fE4 = arg1->f04;
            local_8->fE8 = arg1->f06;
            local_8->f10C = 1;
            local_8->f110 = 1;
            D_008BF564 = local_8->f114;
        }
        local_8 = func_0042989E();
        if (local_8) {
            local_8->f00 = 1;
            local_8->f04 = func_005E37AE(1, local_Cb);
            func_006612A9(local_4i, (S_006612A9_C *)((int)local_8 + 136));
            local_8->fC8 = 1;
            local_8->fCC = 4;
            local_8->fD0 = 4;
            local_8->fDC = arg1->f00;
            local_8->fE0 = arg1->f02;
            local_8->fE4 = arg1->f04;
            local_8->fE8 = arg1->f06;
            local_8->f10C = 1;
            local_8->f110 = 1;
            D_008BF558 = local_8->f114;
        }
        local_8 = func_0042989E();
        if (local_8) {
            local_8->f00 = 1;
            local_8->f04 = func_005E37AE(1, local_Cb);
            func_006612A9(local_4i, (S_006612A9_C *)((int)local_8 + 136));
            local_8->fC8 = 1;
            local_8->fCC = 4;
            local_8->fD0 = 1;
            local_8->fDC = arg1->f00;
            local_8->fE0 = arg1->f02;
            local_8->fE4 = arg1->f04;
            local_8->fE8 = arg1->f06;
            local_8->f10C = 1;
            local_8->f110 = 1;
            D_008BF560 = local_8->f114;
        }
    }
}

/* @draft 0x0059CF0F ff7 func_0059CF0F */
void func_0059CF0F(void)
{
    int unused_18d;
    int local_14g;
    P_00A21A58 *local_10e;
    int local_Cg;
    S_0059CF0F_m8 *local_8g;
    int local_4i;

    local_8g = (S_0059CF0F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BF5C8 = func_00688905(0, D_00BC1C6C);
    local_10e = func_00660AC0(0);
    if (!local_8g->f02) {
        local_14g = (int)D_008BAB7C;
        for (local_Cg = 0; local_Cg < 101; local_Cg++) {
            *(Block8 *)((char *)D_00BC1918 + local_Cg * 8) = ((Block8 *)local_14g)[local_Cg];
        }
        local_8g->f0C = 0x1000;
        local_8g->f0E = 0x500;
    }
    func_00661945((S_005D2B8F_C *)D_00BBFBC0, D_008BF5D8, (S_00660E0B_8 *)local_10e);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_10e, (S_00660E0B_8 *)local_10e);
    local_4i = local_8g->f02;
    if (local_4i < 15) {
        func_00663133((S_00663133_8 *)local_10e);
        func_006631C7((S_00660E0B_8 *)local_10e);
        func_00666D40();
        func_00666D6A(9, 4, func_00429924(D_008BF558));
        func_00666D6A(9, 1, func_00429924(D_008BF558));
        D_00BEC990 = func_0059D404((S_0059D404_8 *)D_008BF5B8, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    } else {
        local_4i -= 15;
        if (local_4i < 60) {
            func_00662E1F(0, 0, 0);
            if (local_4i > 19) {
                func_00666D6A(9, 4, func_00429924(D_008BF560));
                func_00666D6A(9, 1, func_00429924(D_008BF560));
            } else {
                func_00666D6A(9, 4, func_00429924(D_008BF558));
                func_00666D6A(9, 1, func_00429924(D_008BF558));
            }
            D_00BEC990 = func_0059DAD1((S_0059DAD1_8 *)D_008BF5B8, D_00BD27D8 + 112, 12, (int)D_00BEC990, (S_005D2B8F_C *)local_10e, (S_0059DAD1_1C *)&D_00BBE390[0].f00);
            func_00663133((S_00663133_8 *)local_10e);
            func_006631C7((S_00660E0B_8 *)local_10e);
            D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_008BF5C8, D_00BD27D8 + 0x406c, 0, D_00BEC990);
        } else {
            local_8g->f00 = 0xffff;
            return;
        }
    }
    if (!D_00DB2454) {
        local_4i = local_8g->f02;
        if (local_4i < 10) {
            local_8g->f0C -= local_8g->f0E;
            local_8g->f0E += 0xff6c;
            local_14g = (int)D_008BAB7C;
            for (local_Cg = 0; local_Cg < 101; local_Cg++) {
                func_0059B0A1((S_0059B0A1_8 *)((int)D_00BC1918 + local_Cg * 8), (S_0059B0A1_C *)((int)D_008BC758 + local_Cg * 8), local_8g->f0C, 0x1000 - local_8g->f0C, (S_0059B0A1_18 *)(local_Cg * 8 + local_14g));
            }
        } else {
            local_4i -= 10;
            if (local_4i < 5) {
            } else {
                local_4i -= 5;
                if (local_4i < 41) {
                    func_0059E102();
                }
                if (local_4i < 4) {
                    for (local_Cg = local_4i; local_Cg < 171; local_Cg += 4) {
                        D_00BBE390[local_Cg].f00 = 99;
                    }
                }
                for (local_Cg = 0; local_Cg < 171; local_Cg++) {
                    if (D_00BBE390[local_Cg].f00) {
                        D_00BBE390[local_Cg].f04 += D_00BBE390[local_Cg].f0C;
                        D_00BBE390[local_Cg].f06 += D_00BBE390[local_Cg].f0E;
                        D_00BBE390[local_Cg].f08 += D_00BBE390[local_Cg].f10;
                        D_00BBE390[local_Cg].f0E += 50;
                        D_00BBE390[local_Cg].f14 += D_00BBE390[local_Cg].f1C;
                        D_00BBE390[local_Cg].f16 += D_00BBE390[local_Cg].f1E;
                        D_00BBE390[local_Cg].f18 += D_00BBE390[local_Cg].f20;
                        if (D_00BBE390[local_Cg].f00 < 0x1000) {
                            D_00BBE390[local_Cg].f00 += 99;
                        }
                    }
                }
            }
        }
        local_8g->f02++;
    }
}

/* @draft 0x0059D404 ff7 func_0059D404 */
S_0044246C_m50 *func_0059D404(S_0059D404_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_00441CD3_m80 *local_48j;
    int unused_44c;
    S_00441CD3_m80 *local_40i;
    int local_3Ci;
    S_0059D404_m38 *local_38f;
    S_0059D404_m34 *local_34g;
    int local_30d;
    int local_2Ch;
    S_0059D404_m34 *local_28b;
    s16 local_24c;
    int unused_20;
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_0059D404_m38 *)(local_14n + *arg0->f00);
    local_40i = func_00666D07();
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
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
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
                    local_24c = local_38f->f06 & 0xff;
                    local_40i->f04 = local_24c << 16 | 0x24000000 | local_24c * 256 | local_24c;
                } else {
                    local_40i->f04 = 0x24808080;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40i);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_48j = local_40i;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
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
                    local_24c = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_48j->f04 = local_24c << 16 | 0x2c000000 | local_24c * 256 | local_24c;
                } else {
                    local_48j->f04 = 0x2c808080;
                }
                func_00669EEE((S_00669EEE_m64 *)local_48j);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28b = (S_0059D404_m34 *)local_48j;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch >= 0) {
                local_28b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_4Cl);
                local_28b->f04 = local_38f->f08;
                local_28b->f0C = local_38f->f0C;
                local_28b->f14 = local_38f->f10;
                func_00669EEE((S_00669EEE_m64 *)local_28b);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_34g = local_28b;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f1C);
        func_0066750E((int *)(int)&local_30d);
        if (!(local_30d & 0x60000)) {
            func_00667540((int *)(int)&local_2Ch);
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_34g->f00 = 0x8000000;
                local_34g->f04 = local_38f->f08;
                local_34g->f0C = local_38f->f0C;
                local_34g->f14 = local_38f->f10;
                local_34g->f1C = *(int *)((char *)local_38f + 20);
                func_00669EEE((S_00669EEE_m64 *)local_34g);
            }
        }
        *(int *)&local_38f += 24;
    }
    return (S_0044246C_m50 *)local_34g;
}

/* WHAT IT DOES: Draws the pieces of a broken model, each triangle with its own turn and place.
 * HOW: Moves each triangle to its middle, turns it, puts it at its own offset and keeps it above the
 *      ground. It darkens with the value of its record. The part behind the first return is never reached:
 *      it would draw the quads of the model in the same way.
 * Entry: the model, three values that are not read, the camera matrix, the state of the pieces. Exit: the
 *      packet pointer. */
/* @implements 0x0059DAD1 ff7 func_0059DAD1 */
S_0044246C_m50 *func_0059DAD1(S_0059DAD1_8 *arg0, int arg1, int arg2, int arg3, S_005D2B8F_C *arg4, S_0059DAD1_1C *arg5)
{
    int local_44i;
    S_0059DAD1_m40 *local_40k;
    int unused_3Cg;
    S_0059DAD1_m38 *local_38h;
    S_00663133_8 *local_34f;
    int local_30g;
    int local_2Cg;
    P_00A9D7E0 *local_28e;
    S_0059DAD1_m24 *local_24b;
    int *local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    s16 local_8i;
    int unused_4m;

    local_28e = (P_00A9D7E0 *)func_00660AC0(128);
    local_34f = (S_00663133_8 *)((int)local_28e + 40);
    local_20c = (int *)((int)local_34f + 30);
    local_Ck = (int)arg0->f00 + 4;
    local_24b = (S_0059DAD1_m24 *)(local_Ck + *arg0->f00);
    local_38h = (S_0059DAD1_m38 *)func_00666D07();
    local_10o = local_24b->f00;
    *(int *)&local_24b += 2;
    local_8i = local_24b->f00 & 0x19f | arg0->f0C;
    *(int *)&local_24b += 2;
    *local_20c = local_Ck + local_24b->f00;
    local_20c[1] = local_Ck + local_24b->f02;
    local_20c[2] = local_Ck + local_24b->f04;
    for (local_2Cg = 0; local_2Cg < local_10o; local_2Cg++) {
        local_28e->f20 = (*(s16 *)*local_20c + *(s16 *)local_20c[1] + *(s16 *)local_20c[2]) / 3;
        local_28e->f22 = (*(s16 *)((char *)*local_20c + 2) + *(s16 *)((char *)local_20c[1] + 2) + *(s16 *)((char *)local_20c[2] + 2)) / 3;
        local_28e->f24 = (*(s16 *)((char *)*local_20c + 4) + *(s16 *)((char *)local_20c[1] + 4) + *(s16 *)((char *)local_20c[2] + 4)) / 3;
        for (local_30g = 0; local_30g < 3; local_30g++) {
            *(s16 *)((char *)local_28e + local_30g * 8) = *(s16 *)local_20c[local_30g] - local_28e->f20;
            *(s16 *)((char *)local_28e + local_30g * 8 + 2) = *(s16 *)((char *)local_20c[local_30g] + 2) - local_28e->f22;
            *(s16 *)((char *)local_28e + local_30g * 8 + 4) = *(s16 *)((char *)local_20c[local_30g] + 4) - local_28e->f24;
        }
        func_00662598((P_009E5084 *)((int)arg5 + 20), (S_005D2B8F_C *)local_34f);
        local_34f->f12 = local_28e->f20 + arg5->f04;
        local_34f->f16 = local_28e->f22 + arg5->f06;
        local_34f->f1A = local_28e->f24 + arg5->f08;
        if (local_34f->f16 > 0) {
            arg5->f0C = 0;
            arg5->f0E = 0;
            local_34f->f16 = 0;
        }
        func_00662E50((S_005D2B8F_C *)local_34f, (P_00A97BB4 *)D_008BF310);
        func_00661945(arg4, (char *)local_34f, (S_00660E0B_8 *)local_34f);
        func_00663133(local_34f);
        func_006631C7((S_00660E0B_8 *)local_34f);
        func_00666D40();
        func_0066749B(local_28e, (P_00A488B4 *)((int)local_28e + 8), (P_00A488B4 *)((int)local_28e + 16));
        func_006674CD();
        *local_20c = local_Ck + local_24b->f10;
        local_20c[1] = local_Ck + local_24b->f12;
        local_20c[2] = local_Ck + local_24b->f14;
        func_0066750E((int *)(int)&local_1Cc);
        if (!(local_1Cc & 0x60000) && arg5->f00 < 0x1000) {
            local_38h->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_44i);
            *(int *)((char *)local_38h + 12) = local_24b->f08;
            *(s16 *)((char *)local_38h + 20) = local_24b->f0C;
            *(s16 *)((char *)local_38h + 28) = local_24b->f0E;
            local_38h->f16 = local_8i;
            if (D_0099E20C != 2) {
                local_38h->f0C >>= 1;
                local_38h->f0D >>= 1;
                local_38h->f14 >>= 1;
                local_38h->f15 >>= 1;
                local_38h->f1C >>= 1;
                local_38h->f1D >>= 1;
            }
            local_14n = local_24b->f06;
            local_14n = local_14n << 16 | local_14n * 256 | local_14n;
            if (arg5->f00 < 0x800) {
                local_38h->f04 = local_14n | 0x24000000;
            } else {
                func_0066BCF7((S_0066BCF7_8 *)(int)&local_14n, arg5->f00, (P_00A76A28 *)((int)local_38h + 4));
                *(u8 *)((char *)local_38h + 7) = 38;
            }
            func_00669EEE((S_00669EEE_m64 *)local_38h);
        }
        *(int *)&arg5 += 36;
        *(int *)&local_24b += 16;
    }
    return (S_0044246C_m50 *)local_38h;
    local_40k = (S_0059DAD1_m40 *)local_38h;
    for (local_2Cg = 0; local_2Cg < local_10o; local_2Cg++) {
        func_0066749B((P_00A9D7E0 *)*local_20c, (P_00A488B4 *)local_20c[1], (P_00A488B4 *)local_20c[2]);
        func_006674CD();
        *local_20c = local_Ck + local_24b->f14;
        local_20c[1] = local_Ck + local_24b->f16;
        local_20c[2] = local_Ck + local_24b->f18;
        func_0066750E((int *)(int)&local_1Cc);
        if (!(local_1Cc & 0x60000)) {
            func_00667540((int *)(int)&local_18a);
            if (local_18a >= 0) {
                func_006674EE((S_006670D7_8 *)(local_Ck + local_24b->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_44i);
                local_40k->f00 = 0x9000000;
                *(int *)((char *)local_40k + 12) = local_24b->f08;
                *(s16 *)((char *)local_40k + 20) = local_24b->f0C;
                *(s16 *)((char *)local_40k + 28) = local_24b->f0E;
                *(s16 *)((char *)local_40k + 36) = local_24b->f10;
                local_40k->f16 = local_8i;
                if (D_0099E20C != 2) {
                    local_40k->f0C >>= 1;
                    local_40k->f0D >>= 1;
                    local_40k->f14 >>= 1;
                    local_40k->f15 >>= 1;
                    local_40k->f1C >>= 1;
                    local_40k->f1D >>= 1;
                    local_40k->f24 >>= 1;
                    local_40k->f25 >>= 1;
                }
                if (arg0->f04 & 0x80) {
                    local_14n = local_24b->f12 & 0xff;
                    local_40k->f04 = local_14n << 16 | 0x2c000000 | local_14n * 256 | local_14n;
                } else {
                    local_40k->f04 = 0x2c808080;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40k);
            }
        }
        *(int *)&local_24b += 20;
    }
    return (S_0044246C_m50 *)local_40k;
}

/* @draft 0x0059E102 ff7 func_0059E102 */
void func_0059E102(void)
{
    int local_1Ck;
    S_0059E102_m18 *local_18f;
    int local_14d;
    P_009E5084 *local_10c;
    int *local_Ch;
    S_0059E102_m8 *local_8g;
    int local_4i;

    local_8g = (S_0059E102_m8 *)func_00660AC0(192);
    local_Ch = (int *)((int)local_8g + 16);
    local_10c = (P_009E5084 *)((int)local_Ch + 4);
    func_00663133((S_00663133_8 *)D_00BBFBC0);
    func_006631C7((S_00660E0B_8 *)D_00BBFBC0);
    local_10c->f02 = 0;
    for (local_14d = 0; local_14d < 5; local_14d++) {
        local_18f = (S_0059E102_m18 *)(func_005BEBC0((int)func_0059E23F) * 32 + (int)&D_00BECDC8[0].f00);
        local_1Ck = rand() % 0x5dc + 500;
        local_4i = rand() & 0xfff;
        local_10c->f00 = local_1Ck * func_00661FF8(local_4i) >> 12;
        local_10c->f04 = local_1Ck * func_00661FBD(local_4i) >> 12;
        func_0066298C(local_10c, (P_00A21A58 *)local_8g, local_Ch);
        local_18f->f04 = local_8g->f00;
        local_18f->f06 = local_8g->f04;
        local_18f->f08 = local_8g->f08;
        local_18f->f14 = rand() % 0x5000 + 0x3000;
    }
}

/* @draft 0x0059E23F ff7 func_0059E23F */
void func_0059E23F(void)
{
    S_0059E23F_m4 *local_4i;

    local_4i = (S_0059E23F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BF5A8 = func_00688985(1, D_00BC1C6C);
    D_008BF5AC = func_00428470(1, D_0099F688);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, -128);
    D_008BF5B4 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008BF5A8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (D_008BF5A8 && local_4i->f02 >= D_008BF5A8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0059E313 ff7 func_0059E313 */
void func_0059E313(void)
{
    int local_24k;
    S_00663133_8 *local_20i;
    S_0059E313_m1C *local_1Cj;
    S_00663133_8 *local_18e;
    int local_14b;
    int *local_10;
    S_0059E313_mC *local_Ci;
    S_0059E313_m8 *local_8h;
    int local_4i;

    local_Ci = (S_0059E313_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (S_00663133_8 *)func_00660AC0(0);
    local_20i = (S_00663133_8 *)((int)local_18e + 30);
    local_8h = (S_0059E313_m8 *)((int)local_20i + 30);
    local_10 = (int *)((int)local_8h + 16);
    local_4i = local_Ci->f02;
    if (local_4i < 10) {
        if (!local_4i) {
            local_1Cj = (S_0059E313_m1C *)(func_005BEBC0((int)func_0059FB10) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_1Cj + 4) = *(Block8 *)((char *)local_Ci + 4);
        }
        D_00BBFBA0 = -((local_4i + 1) * 176 / 10);
        func_0059F958((P_009E5084 *)&D_00BBFBA0, 0);
        D_00BBFBA0 = -(local_4i * 176 / 10);
    } else {
        local_4i -= 10;
        if (local_4i < 20) {
            D_00BBFBA0 = 0xff50;
            func_0059F958((P_009E5084 *)&D_00BBFBA0, 0);
        } else {
            local_4i -= 20;
            if (local_4i < 35) {
                D_00BBFBA0 = -((local_4i + 1) * (local_4i + 1) * 3 / 2 + 176);
                func_0059F958((P_009E5084 *)&D_00BBFBA0, local_4i);
                D_00BBFBA0 = -(local_4i * local_4i * 3 / 2 + 176);
            } else {
                local_4i -= 35;
                if (!local_4i) {
                    local_1Cj = (S_0059E313_m1C *)(func_005BEBC0((int)func_0059F258) * 32 + (int)&D_00BECDC8[0].f00);
                    *(Block8 *)((char *)local_1Cj + 4) = *(Block8 *)((char *)local_Ci + 4);
                }
            }
        }
    }
    func_0066239E((P_00B3F1F0 *)&D_00BBFBA0, local_18e);
    local_18e->f12 = local_Ci->f04;
    D_008BF68A = local_18e->f12;
    local_18e->f16 = local_Ci->f06;
    D_008BF68E = local_18e->f16;
    local_18e->f1A = local_Ci->f08;
    D_008BF692 = local_18e->f1A;
    func_00661945((S_005D2B8F_C *)D_00BBFBC0, (char *)local_18e, (S_00660E0B_8 *)local_18e);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_18e, (S_00660E0B_8 *)local_20i);
    local_4i = local_Ci->f02;
    if (local_4i < 65) {
        func_00663133(local_20i);
        func_006631C7((S_00660E0B_8 *)local_20i);
        func_00666D40();
        func_00666D6A(9, 4, func_00429924(D_008BF558));
        func_00666D6A(11, 4, func_00429924(D_008BF55C));
        D_00BEC990 = func_0059D404((S_0059D404_8 *)D_008BF658, D_00BD27D8 + 176, 12, (int)D_00BEC990);
        D_008BF672 = 0;
    } else {
        local_4i -= 65;
        if (local_4i < 15) {
            func_00662E1F(0, 0, 0);
            func_00666D6A(9, 1, func_00429924(D_008BF560));
            func_00666D6A(11, 1, func_00429924(D_008BF564));
            D_00BEC990 = func_0059EA33((S_0059EA33_8 *)D_008BF658, D_00BD27D8 + 112, 12, (int)D_00BEC990, (S_005D2B8F_C *)local_20i, (S_0059EA33_1C *)&D_00BBFC68[0].f00);
            D_008BF672 = (local_4i << 12) / 15;
        } else {
            local_Ci->f00 = 0xffff;
        }
    }
    func_00661945((S_005D2B8F_C *)D_00BBFBC0, D_008BF678, (S_00660E0B_8 *)local_20i);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_20i, (S_00660E0B_8 *)local_20i);
    func_00663133(local_20i);
    func_006631C7((S_00660E0B_8 *)local_20i);
    func_00666D40();
    func_00666D6A(9, 1, func_00429924(D_008BF560));
    func_00666D6A(11, 1, func_00429924(D_008BF564));
    D_00BEC990 = func_0059D404((S_0059D404_8 *)D_008BF668, D_00BD27D8 + 0x406c, 0, (int)D_00BEC990);
    if (!D_00DB2454) {
        local_4i = local_Ci->f02;
        if (local_4i < 64) {
            func_00663133(local_18e);
            func_006631C7((S_00660E0B_8 *)local_18e);
            local_24k = (int)D_008BCA84;
            for (local_14b = 0; local_14b < 2; local_14b++) {
                local_1Cj = (S_0059E313_m1C *)(func_005BEBC0((int)func_0059F677) * 32 + (int)&D_00BECDC8[0].f00);
                func_0066298C((P_009E5084 *)(rand() % 108 * 8 + local_24k), (P_00A21A58 *)local_8h, local_10);
                local_1Cj->f04 = local_8h->f00;
                local_1Cj->f06 = local_8h->f04;
                local_1Cj->f08 = local_8h->f08;
                local_1Cj->f0C = 0;
                local_1Cj->f0E = 0;
                local_1Cj->f10 = 0;
                local_1Cj->f18 = rand() & 0xff;
                local_1Cj->f19 = rand() & 0xff;
                local_1Cj->f1A = rand() & 0xff;
                local_1Cj->f1C = rand() & 0xf;
                local_1Cj->f1D = rand() & 0xf;
                local_1Cj->f1E = rand() & 0xf;
                local_1Cj->f14 = rand() % 0xc00 + 0x400;
            }
        } else {
            local_4i -= 64;
            if (local_4i < 15) {
                for (local_14b = 0; local_14b < 204; local_14b++) {
                    D_00BBFC68[local_14b].f04 += D_00BBFC68[local_14b].f0C;
                    D_00BBFC68[local_14b].f06 += D_00BBFC68[local_14b].f0E;
                    D_00BBFC68[local_14b].f08 += D_00BBFC68[local_14b].f10;
                    D_00BBFC68[local_14b].f0C = D_00BBFC68[local_14b].f0C * 0xf00 >> 12;
                    D_00BBFC68[local_14b].f0E = D_00BBFC68[local_14b].f0E * 0xf00 >> 12;
                    D_00BBFC68[local_14b].f10 = D_00BBFC68[local_14b].f10 * 0xf00 >> 12;
                    D_00BBFC68[local_14b].f14 += D_00BBFC68[local_14b].f1C;
                    D_00BBFC68[local_14b].f16 += D_00BBFC68[local_14b].f1E;
                    D_00BBFC68[local_14b].f18 += D_00BBFC68[local_14b].f20;
                    D_00BBFC68[local_14b].f00 += 273;
                }
            }
        }
        local_Ci->f02++;
    }
}

/* @draft 0x0059EA33 ff7 func_0059EA33 */
S_0044246C_m50 *func_0059EA33(S_0059EA33_8 *arg0, int arg1, int arg2, int arg3, S_005D2B8F_C *arg4, S_0059EA33_1C *arg5)
{
    int local_44i;
    S_0059EA33_m40 *local_40k;
    int unused_3Cg;
    S_0059EA33_m38 *local_38h;
    S_00663133_8 *local_34f;
    int local_30g;
    int local_2Cg;
    P_00A9D7E0 *local_28e;
    S_0059EA33_m24 *local_24b;
    int *local_20c;
    int local_1Cc[2];
    int local_14a;
    int local_10n;
    int local_Cj;
    s16 local_8h;
    int unused_4m;

    local_28e = (P_00A9D7E0 *)func_00660AC0(128);
    local_34f = (S_00663133_8 *)((int)local_28e + 40);
    local_20c = (int *)((int)local_34f + 30);
    local_Cj = (int)arg0->f00 + 4;
    local_24b = (S_0059EA33_m24 *)(local_Cj + *arg0->f00);
    local_38h = (S_0059EA33_m38 *)func_00666D07();
    local_10n = local_24b->f00;
    *(int *)&local_24b += 2;
    local_8h = local_24b->f00 & 0x19f | arg0->f0C;
    *(int *)&local_24b += 2;
    *local_20c = local_Cj + local_24b->f00;
    local_20c[1] = local_Cj + local_24b->f02;
    local_20c[2] = local_Cj + local_24b->f04;
    for (local_2Cg = 0; local_2Cg < local_10n; local_2Cg++) {
        local_28e->f20 = (*(s16 *)*local_20c + *(s16 *)local_20c[1] + *(s16 *)local_20c[2]) / 3;
        local_28e->f22 = (*(s16 *)((char *)*local_20c + 2) + *(s16 *)((char *)local_20c[1] + 2) + *(s16 *)((char *)local_20c[2] + 2)) / 3;
        local_28e->f24 = (*(s16 *)((char *)*local_20c + 4) + *(s16 *)((char *)local_20c[1] + 4) + *(s16 *)((char *)local_20c[2] + 4)) / 3;
        for (local_30g = 0; local_30g < 3; local_30g++) {
            *(s16 *)((char *)local_28e + local_30g * 8) = *(s16 *)local_20c[local_30g] - local_28e->f20;
            *(s16 *)((char *)local_28e + local_30g * 8 + 2) = *(s16 *)((char *)local_20c[local_30g] + 2) - local_28e->f22;
            *(s16 *)((char *)local_28e + local_30g * 8 + 4) = *(s16 *)((char *)local_20c[local_30g] + 4) - local_28e->f24;
        }
        func_00662598((P_009E5084 *)((int)arg5 + 20), (S_005D2B8F_C *)local_34f);
        local_34f->f12 = local_28e->f20 + arg5->f04;
        local_34f->f16 = local_28e->f22 + arg5->f06;
        local_34f->f1A = local_28e->f24 + arg5->f08;
        func_00661945(arg4, (char *)local_34f, (S_00660E0B_8 *)local_34f);
        func_00663133(local_34f);
        func_006631C7((S_00660E0B_8 *)local_34f);
        func_00666D40();
        func_0066749B(local_28e, (P_00A488B4 *)((int)local_28e + 8), (P_00A488B4 *)((int)local_28e + 16));
        func_006674CD();
        *local_20c = local_Cj + local_24b->f10;
        local_20c[1] = local_Cj + local_24b->f12;
        local_20c[2] = local_Cj + local_24b->f14;
        func_0066750E((int *)(int)local_1Cc);
        if (!(local_1Cc[0] & 0x60000) && arg5->f00 < 0x1000) {
            local_38h->f00 = 0x7000000;
            func_0066752E((int *)(int)&local_44i);
            *(int *)((char *)local_38h + 12) = local_24b->f08;
            *(s16 *)((char *)local_38h + 20) = local_24b->f0C;
            *(s16 *)((char *)local_38h + 28) = local_24b->f0E;
            local_38h->f16 = local_8h;
            if (D_0099E20C != 2) {
                local_38h->f0C >>= 1;
                local_38h->f0D >>= 1;
                local_38h->f14 >>= 1;
                local_38h->f15 >>= 1;
                local_38h->f1C >>= 1;
                local_38h->f1D >>= 1;
            }
            local_14a = local_24b->f06;
            local_14a = local_14a << 16 | local_14a * 256 | local_14a;
            if (arg5->f00 < 0x800) {
                local_38h->f04 = local_14a | 0x24000000;
            } else {
                func_0066BCF7((S_0066BCF7_8 *)(int)&local_14a, arg5->f00, (P_00A76A28 *)((int)local_38h + 4));
                *(u8 *)((char *)local_38h + 7) = 38;
            }
            func_00669EEE((S_00669EEE_m64 *)local_38h);
        }
        arg5 += 3;
        *(int *)&local_24b += 16;
    }
    local_10n = local_24b->f00;
    *(int *)&local_24b += 4;
    local_40k = (S_0059EA33_m40 *)local_38h;
    *local_20c = local_Cj + local_24b->f00;
    local_20c[1] = local_Cj + local_24b->f02;
    local_20c[2] = local_Cj + local_24b->f04;
    local_20c[3] = local_Cj + local_24b->f06;
    for (local_2Cg = 0; local_2Cg < local_10n; local_2Cg++) {
        local_28e->f20 = (*(s16 *)*local_20c + *(s16 *)local_20c[1] + *(s16 *)local_20c[2] + *(s16 *)local_20c[3]) / 4;
        local_28e->f22 = (*(s16 *)((char *)*local_20c + 2) + *(s16 *)((char *)local_20c[1] + 2) + *(s16 *)((char *)local_20c[2] + 2) + *(s16 *)((char *)local_20c[3] + 2)) / 4;
        local_28e->f24 = (*(s16 *)((char *)*local_20c + 4) + *(s16 *)((char *)local_20c[1] + 4) + *(s16 *)((char *)local_20c[2] + 4) + *(s16 *)((char *)local_20c[3] + 4)) / 4;
        for (local_30g = 0; local_30g < 4; local_30g++) {
            *(s16 *)((char *)local_28e + local_30g * 8) = *(s16 *)local_20c[local_30g] - local_28e->f20;
            *(s16 *)((char *)local_28e + local_30g * 8 + 2) = *(s16 *)((char *)local_20c[local_30g] + 2) - local_28e->f22;
            *(s16 *)((char *)local_28e + local_30g * 8 + 4) = *(s16 *)((char *)local_20c[local_30g] + 4) - local_28e->f24;
        }
        func_00662598((P_009E5084 *)((int)arg5 + 20), (S_005D2B8F_C *)local_34f);
        local_34f->f12 = local_28e->f20 + arg5->f04;
        local_34f->f16 = local_28e->f22 + arg5->f06;
        local_34f->f1A = local_28e->f24 + arg5->f08;
        func_00661945(arg4, (char *)local_34f, (S_00660E0B_8 *)local_34f);
        func_00663133(local_34f);
        func_006631C7((S_00660E0B_8 *)local_34f);
        func_00666D40();
        func_0066749B(local_28e, (P_00A488B4 *)((int)local_28e + 8), (P_00A488B4 *)((int)local_28e + 16));
        func_006674CD();
        *local_20c = local_Cj + local_24b->f14;
        local_20c[1] = local_Cj + local_24b->f16;
        local_20c[2] = local_Cj + local_24b->f18;
        local_20c[3] = local_Cj + local_24b->f1A;
        func_0066750E((int *)(int)local_1Cc);
        if (!(local_1Cc[0] & 0x60000)) {
            func_006674EE((S_006670D7_8 *)((int)local_28e + 24));
            func_006674FB();
            func_0066752E((int *)(int)&local_44i);
            local_40k->f00 = 0x9000000;
            *(int *)((char *)local_40k + 12) = local_24b->f08;
            *(s16 *)((char *)local_40k + 20) = local_24b->f0C;
            *(s16 *)((char *)local_40k + 28) = local_24b->f0E;
            *(s16 *)((char *)local_40k + 36) = local_24b->f10;
            local_40k->f16 = local_8h;
            if (D_0099E20C != 2) {
                local_40k->f0C >>= 1;
                local_40k->f0D >>= 1;
                local_40k->f14 >>= 1;
                local_40k->f15 >>= 1;
                local_40k->f1C >>= 1;
                local_40k->f1D >>= 1;
                local_40k->f24 >>= 1;
                local_40k->f25 >>= 1;
            }
            local_14a = local_24b->f12 & 0xff;
            local_14a = local_14a << 16 | local_14a * 256 | local_14a;
            if (arg5->f00 < 0x800) {
                local_40k->f04 = local_14a | 0x2c000000;
            } else {
                func_0066BCF7((S_0066BCF7_8 *)(int)&local_14a, arg5->f00, (P_00A76A28 *)((int)local_40k + 4));
                *(u8 *)((char *)local_40k + 7) = 46;
            }
            func_00669EEE((S_00669EEE_m64 *)local_40k);
        }
        *(int *)&local_24b += 20;
        arg5 += 3;
    }
    return (S_0044246C_m50 *)local_40k;
}

/* @draft 0x0059F258 ff7 func_0059F258 */
void func_0059F258(void)
{
    S_0059F258_m28 *local_28k;
    S_00663133_8 *local_24i;
    int local_20f;
    int local_1Cg;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_0059F258_mC *local_Ci;
    S_0059F258_m8 *local_8h;
    S_0059F258_m4 *local_4i;

    local_Ci = (S_0059F258_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_24i = (S_00663133_8 *)func_00660AC0(0);
        local_8h = (S_0059F258_m8 *)((int)local_24i + 30);
        local_18e = (P_009E5084 *)((int)local_8h + 16);
        local_20f = (int)D_008BEB34;
        local_14c = D_008BEB30 / 8;
        func_00662598((P_009E5084 *)D_008BF610, (S_005D2B8F_C *)local_24i);
        local_24i->f12 = local_Ci->f04;
        local_24i->f16 = local_Ci->f06;
        local_24i->f1A = local_Ci->f08;
        func_00661945((S_005D2B8F_C *)D_00BBFBC0, (char *)local_24i, (S_00660E0B_8 *)local_24i);
        func_00662E50((S_005D2B8F_C *)local_24i, (P_00A97BB4 *)D_008BF618);
        func_00663133(local_24i);
        func_006631C7((S_00660E0B_8 *)local_24i);
        for (local_1Cg = 0; local_1Cg < 10; local_1Cg++) {
            local_28k = (S_0059F258_m28 *)(func_005BEBC0((int)func_0059F4C5) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i = (S_0059F258_m4 *)(local_20f + rand() % local_14c * 8);
            local_18e->f00 = local_4i->f00 + rand() % 600 + (-300);
            local_18e->f02 = 0;
            local_18e->f04 = local_4i->f04 + rand() % 600 + (-300);
            if (!D_00BC1C72) {
                local_28k->f0C = local_18e->f00;
                local_28k->f0E = 0;
                local_28k->f10 = -local_18e->f04;
            } else {
                local_28k->f0C = -local_18e->f00;
                local_28k->f0E = 0;
                local_28k->f10 = local_18e->f04;
            }
            func_0066298C(local_18e, (P_00A21A58 *)local_8h, (int *)(int)&local_10a);
            local_28k->f04 = local_8h->f00;
            local_28k->f06 = local_8h->f04;
            local_28k->f08 = local_8h->f08;
            local_28k->f14 = rand() % 0x2800 + 0x2800;
            local_28k->f16 = -(rand() % 512 + 512);
        }
        local_Ci->f02++;
        if (local_Ci->f02 >= 6) {
            local_Ci->f00 = 0xffff;
        }
    }
}

/* @draft 0x0059F4C5 ff7 func_0059F4C5 */
void func_0059F4C5(void)
{
    P_00A97BB4 *local_10i;
    S_005D2B8F_C *local_Cd;
    S_00663133_8 *local_8e;
    S_0059F4C5_m4 *local_4i;

    local_4i = (S_0059F4C5_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008BF5F8 = func_00688985(2, D_00BC1C6C);
    D_008BF5FC = func_00688945(2, D_00BC1C6C);
    local_8e = (S_00663133_8 *)func_00660AC0(0);
    local_Cd = (S_005D2B8F_C *)((int)local_8e + 30);
    local_10i = (P_00A97BB4 *)((int)local_Cd + 30);
    func_005D2B8F((P_00A76A1C *)((int)local_4i + 12), (S_005D2B8F_C *)local_8e);
    D_008BF608 = local_4i->f16;
    func_00662598((P_009E5084 *)&D_008BF608, local_Cd);
    func_006619F6(local_8e, local_Cd);
    local_8e->f12 = local_4i->f04;
    local_8e->f16 = local_4i->f06;
    local_8e->f1A = local_4i->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_8e, (S_00660E0B_8 *)local_8e);
    func_005D2C8B((S_005D2C8B_8 *)local_8e);
    local_10i->f08 = local_4i->f14;
    local_10i->f04 = local_10i->f08;
    local_10i->f00 = local_10i->f04;
    func_00662E50((S_005D2B8F_C *)local_8e, local_10i);
    func_00663133(local_8e);
    func_006631C7((S_00660E0B_8 *)local_8e);
    D_008BF604 = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008BF5F8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (D_008BF5F8 && local_4i->f02 >= D_008BF5F8->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0059F677 ff7 func_0059F677 */
void func_0059F677(void)
{
    S_00663133_8 *local_14i;
    P_009E5084 *local_10d;
    S_0059F677_mC *local_Cf;
    P_00A97BB4 *local_8f;
    int local_4i;

    local_Cf = (S_0059F677_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10d = (P_009E5084 *)func_00660AC0(0);
    local_14i = (S_00663133_8 *)((int)local_10d + 8);
    local_8f = (P_00A97BB4 *)((int)local_14i + 30);
    if (!D_00DB2454) {
        local_Cf->f18 += local_Cf->f1C;
        local_Cf->f19 += local_Cf->f1D;
        local_Cf->f1A += local_Cf->f1E;
        local_Cf->f04 += local_Cf->f0C;
        local_Cf->f06 += local_Cf->f0E;
        if (local_Cf->f06 > 0) {
            local_Cf->f06 = -local_Cf->f06;
            local_Cf->f0E = -local_Cf->f0E >> 2;
        }
        local_Cf->f0E += 20;
    }
    local_4i = local_Cf->f02;
    if (local_4i < 10) {
        D_008BF62C = 128;
        D_008BF632 = 0;
        func_00666D6A(9, 4, func_00429924(D_008BF558));
        func_00666D6A(11, 4, func_00429924(D_008BF55C));
    } else {
        local_4i -= 10;
        if (local_4i < 5) {
            D_008BF62C = 136;
            D_008BF632 = local_4i * 0x800 / 5 + 0x800;
            func_00666D6A(9, 1, func_00429924(D_008BF560));
            func_00666D6A(11, 1, func_00429924(D_008BF564));
        } else {
            local_Cf->f00 = 0xffff;
            return;
        }
    }
    local_10d->f00 = local_Cf->f18 * 16;
    local_10d->f02 = local_Cf->f19 * 16;
    local_10d->f04 = local_Cf->f1A * 16;
    func_00662598(local_10d, (S_005D2B8F_C *)local_14i);
    local_8f->f08 = local_Cf->f14;
    local_8f->f04 = local_8f->f08;
    local_8f->f00 = local_8f->f04;
    func_00662E50((S_005D2B8F_C *)local_14i, local_8f);
    local_14i->f12 = local_Cf->f04;
    local_14i->f16 = local_Cf->f06;
    local_14i->f1A = local_Cf->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)local_14i, (S_00660E0B_8 *)local_14i);
    func_00663133(local_14i);
    func_006631C7((S_00660E0B_8 *)local_14i);
    func_00662E1F(0, 0, 0);
    func_00666D40();
    D_00BEC990 = func_0059D404((S_0059D404_8 *)D_008BF628, D_00BD27D8 + 112, 12, (int)D_00BEC990);
    if (!D_00DB2454) {
        local_Cf->f02++;
    }
}

/* @draft 0x0059F958 ff7 func_0059F958 */
void func_0059F958(P_009E5084 *arg0, int arg1)
{
    S_005D2B8F_C *local_10i;
    P_00A21A58 *local_Cd;
    int local_8e;
    P_00BADF18 *local_4i;

    local_Cd = func_00660AC0(192);
    local_10i = (S_005D2B8F_C *)((int)local_Cd + 30);
    local_4i = (P_00BADF18 *)((int)local_10i + 30);
    func_00663251((int)D_00BBFBC0, (S_00663133_8 *)local_Cd);
    func_00662598(arg0, local_10i);
    for (local_8e = 4; local_8e < 10; local_8e++) {
        if (D_00BBFBBC & 1 << local_8e) {
            local_4i->f00 = D_00BBFC10[local_8e].f00 - D_00BBFBD2;
            local_4i->f02 = D_00BBFC10[local_8e].f02 - D_00BBFBD6;
            local_4i->f04 = D_00BBFC10[local_8e].f04 - D_00BBFBDA;
            func_006617FF((S_005D2B8F_C *)local_Cd, (P_009E5084 *)local_4i, local_4i);
            local_4i->f04 += arg1 * 100 - 0x1388;
            if (local_4i->f04 < 0) {
                func_006617FF(local_10i, (P_009E5084 *)local_4i, local_4i);
                local_4i->f04 += 0x1388;
                func_006617FF((S_005D2B8F_C *)D_00BBFBC0, (P_009E5084 *)local_4i, local_4i);
                D_00BD2828[local_8e].f166 = local_4i->f00 + D_00BBFBD2;
                D_00BD2828[local_8e].f168 = local_4i->f02 + D_00BBFBD6;
                D_00BD2828[local_8e].f16A = local_4i->f04 + D_00BBFBDA;
            }
            D_00BD2828[local_8e].f15E = -arg0->f00;
        }
    }
}

/* @draft 0x0059FB10 ff7 func_0059FB10 */
void func_0059FB10(void)
{
    S_0059FB10_m20 *local_20k;
    P_00A21A58 *local_1Cl;
    int local_18g;
    int local_14e;
    int *local_10c;
    S_0059FB10_mC *local_Ch;
    S_0059FB10_m8 *local_8g;
    int local_4i;

    local_Ch = (S_0059FB10_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Cl = func_00660AC0(0);
    local_8g = (S_0059FB10_m8 *)((int)local_1Cl + 30);
    local_10c = (int *)((int)local_8g + 16);
    local_4i = D_008BEB30 / 8;
    local_14e = (int)D_008BEB34;
    D_008BF64A = local_Ch->f04;
    D_008BF64E = local_Ch->f06;
    D_008BF652 = local_Ch->f08;
    func_00661945((S_005D2B8F_C *)D_00BBFBC0, D_008BF638, (S_00660E0B_8 *)local_1Cl);
    func_00663133((S_00663133_8 *)local_1Cl);
    func_006631C7((S_00660E0B_8 *)local_1Cl);
    for (local_18g = 0; local_18g < 30; local_18g++) {
        local_20k = (S_0059FB10_m20 *)(func_005BEBC0((int)func_0059E23F) * 32 + (int)&D_00BECDC8[0].f00);
        func_0066298C((P_009E5084 *)(local_14e + rand() % local_4i * 8), (P_00A21A58 *)local_8g, local_10c);
        local_20k->f04 = local_8g->f00;
        local_20k->f06 = local_8g->f04;
        local_20k->f08 = local_8g->f08;
        local_20k->f14 = rand() % 0x1000 + 0x2000;
    }
    local_Ch->f00 = 0xffff;
}

/* @draft 0x0059FC64 ff7 func_0059FC64 */
void func_0059FC64(void)
{
    S_0059FC64_m28 *local_28k;
    P_00A21A58 *local_24i;
    int local_20f;
    S_0059FC64_m1C *local_1Cg;
    int unused_18o;
    int local_14c;
    S_0059FC64_m10 *local_10a;
    int local_Ci;
    S_0059FC64_m8 *local_8h;
    S_0059FC64_m4 *local_4i;

    local_24i = func_00660AC0(0);
    local_Ci = (int)D_008BC758;
    local_1Cg = (S_0059FC64_m1C *)((int)D_008BAB7C + D_008BAB78 / 4 * 4);
    local_28k = (S_0059FC64_m28 *)&D_00BBE390[0].f00;
    local_14c = local_1Cg->f00;
    *(int *)&local_1Cg += 4;
    for (local_20f = 0; local_20f < local_14c; local_20f++) {
        local_28k->f08 = 0;
        local_28k->f06 = 0;
        local_28k->f04 = 0;
        local_4i = (S_0059FC64_m4 *)(local_Ci + local_1Cg->f00);
        local_8h = (S_0059FC64_m8 *)(local_Ci + local_1Cg->f02);
        local_10a = (S_0059FC64_m10 *)(local_Ci + local_1Cg->f04);
        local_24i->f00 = local_8h->f00 - local_4i->f00;
        local_24i->f04 = local_8h->f02 - local_4i->f02;
        local_24i->f08 = local_8h->f04 - local_4i->f04;
        local_24i->f10 = (P_00824EA0 *)(local_10a->f00 - local_8h->f00);
        local_24i->f14 = local_10a->f02 - local_8h->f02;
        local_24i->f18 = (P_00824EA0 *)(local_10a->f04 - local_8h->f04);
        func_006635F2(local_24i, (P_00A21A58 *)((int)local_24i + 16), (S_00660C64_8 *)((int)local_24i + 32));
        while ((int)local_24i->f20 < -0x4000 || ((int)local_24i->f20 > 0x4000 || (local_24i->f24 < -0x4000 || (local_24i->f24 > 0x4000 || (local_24i->f28 < -0x4000 || local_24i->f28 > 0x4000))))) {
            *(int *)((char *)local_24i + 32) >>= 1;
            local_24i->f24 >>= 1;
            local_24i->f28 >>= 1;
        }
        func_00663370((P_00A21A58 *)((int)local_24i + 32), (P_00A21A58 *)((int)local_24i + 32));
        local_28k->f0C = -(int)local_24i->f20 * 200 >> 12;
        local_28k->f0E = -local_24i->f24 * 200 >> 12;
        local_28k->f10 = -local_24i->f28 * 200 >> 12;
        local_28k->f00 = 0;
        local_28k->f18 = 0;
        local_28k->f16 = 0;
        local_28k->f14 = 0;
        local_28k->f1C = rand() & 0xff;
        local_28k->f1E = rand() & 0xff;
        local_28k->f20 = rand() & 0xff;
        local_28k++;
        local_1Cg += 2;
    }
}

/* @draft 0x0059FEF0 ff7 func_0059FEF0 */
void func_0059FEF0(void)
{
    S_0059FEF0_m18 *local_18;
    int local_14g;
    s16 *local_10e;
    int local_Cg;
    int local_8g;
    S_0059FEF0_m4 *local_4i;

    local_8g = (int)D_008BCA84;
    local_10e = (s16 *)(local_8g + D_008BCA80);
    local_18 = (S_0059FEF0_m18 *)&D_00BBFC68[0].f00;
    local_Cg = *local_10e;
    local_10e += 2;
    for (local_14g = 0; local_14g < local_Cg; local_14g++) {
        local_4i = (S_0059FEF0_m4 *)(local_8g + *local_10e);
        local_18->f08 = 0;
        local_18->f06 = 0;
        local_18->f04 = 0;
        local_18->f0C = local_4i->f00 >> 5;
        local_18->f0E = rand() % 190 + 10;
        local_18->f10 = local_4i->f04 >> 5;
        local_18->f18 = 0;
        local_18->f16 = 0;
        local_18->f14 = 0;
        local_18->f1C = rand() & 0xff;
        local_18->f1E = rand() & 0xff;
        local_18->f20 = rand() & 0xff;
        local_18->f00 = 0;
        local_18++;
        local_10e += 8;
    }
    local_Cg = *local_10e;
    local_10e += 2;
    for (local_14g = 0; local_14g < local_Cg; local_14g++) {
        local_4i = (S_0059FEF0_m4 *)(local_8g + *local_10e);
        local_18->f08 = 0;
        local_18->f06 = 0;
        local_18->f04 = 0;
        local_18->f0C = local_4i->f00 >> 4;
        local_18->f0E = rand() % 190 + 10;
        local_18->f10 = local_4i->f04 >> 4;
        local_18->f18 = 0;
        local_18->f16 = 0;
        local_18->f14 = 0;
        local_18->f1C = rand() & 0xff;
        local_18->f1E = rand() & 0xff;
        local_18->f20 = rand() & 0xff;
        local_18->f00 = 0;
        local_18++;
        local_10e += 10;
    }
}
