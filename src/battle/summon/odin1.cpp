#include "game.h"

/* @draft 0x004A09B0 ff7 func_004A09B0 */
void func_004A09B0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00ADEBD0) {
        local_E4o = 12;
        local_4i = (S_00428FFC_mC *)D_007F9738;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("SUMMON/odin1", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00ADEBD0, local_18e);
        func_0073F54D(D_007F5DF0);
    }
}

/* @draft 0x004A0A51 ff7 func_004A0A51 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_004A0A51(int arg0, int arg1)
{
    D_00ADEBDC = 0;
    D_00ADEBDA = D_00ADEBDC;
    D_00ADEBD8 = D_00ADEBDA;
    memset(D_00ADEBE0, 0, 30);
    memset(D_00ADC818, 0, 30);
    memset((char *)&D_00ADC840, 0, 30);
    D_00ADC840 = 0x1000;
    D_00ADC850 = 0xf000;
    D_00ADC848 = D_00ADC850;
    func_004A0ADD(arg0, arg1);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004A0ADD ff7 func_004A0ADD */
void func_004A0ADD(int arg0, int arg1)
{
    P_00824EA0 *local_14i;
    int local_10d;
    int local_Cf;
    s16 local_8f;
    s16 local_4i;

    D_00BEC990 = (S_0044246C_m50 *)func_00666D07();
    func_004A09B0();
    for (local_Cf = 0; local_Cf < 10; local_Cf++) {
        if (arg0 & 1 << local_Cf) {
            D_00AB7F38 = local_Cf;
            break;
        }
    }
    func_005D2D70(D_00AB7F38, D_00BD2828[D_00AB7F38].f2B, (P_00BADF18 *)(int)&local_8f);
    if (local_4i > D_00BD2828[arg1].f16A) {
        D_00ADEBFA = local_4i - 0xd48;
    } else {
        D_00ADEBDA = 0x800;
        D_00ADEBFA = local_4i + 0xd48;
    }
    D_00ADEBF2 = local_8f;
    func_00662598((P_009E5084 *)&D_00ADEBD8, (S_005D2B8F_C *)D_00ADEBE0);
    func_004A0DE5((int *)D_007F5E08, (S_004A0DE5_C *)D_007F89B8, (S_004A0DE5_10 *)D_00AB8858);
    func_004A0DE5((int *)D_007F73E0, (S_004A0DE5_C *)D_007F9078, (S_004A0DE5_10 *)D_00ADC880);
    D_00AB7758 = 0;
    local_14i = func_00688905(0, D_00ADEBD0);
    if (local_14i) {
        func_006735AA((int)func_004A0CB5, local_14i->f04);
    }
    local_14i = func_00688905(1, D_00ADEBD0);
    if (local_14i) {
        func_006735AA((int)func_004A0D4D, local_14i->f04);
    }
    local_10d = func_005BEBC0((int)func_004A1EFA) * 32 + (int)&D_00BECDC8[0].f00;
    *(Block8 *)((char *)local_10d + 4) = *(Block8 *)&local_8f;
    if (rand() & 0x100) {
        func_004A0E82((int)D_007F9828, (int)D_00ADEBE0, arg1);
    } else {
        func_004A0E82((int)D_007F9978, (int)D_00ADEBE0, arg1);
    }
    D_00BEE214 |= 8;
}

/* @draft 0x004A0CB5 ff7 func_004A0CB5 */
void func_004A0CB5(int arg0, int arg1, S_004A0CB5_10 *arg2)
{
    int unused_10c;
    S_004A0CB5_mC *local_Cd;
    int local_8e;
    S_004A0CB5_m4 *local_4i;

    local_Cd = (S_004A0CB5_mC *)((int)D_007F89B8 + arg0 * 8);
    local_4i = (S_004A0CB5_m4 *)((int)D_00AB8858 + arg0 * 8);
    local_8e = 0x1000 - D_00AB7758;
    arg2->f00 = (float)(local_Cd->f00 + (local_4i->f00 * local_8e >> 12));
    arg2->f04 = (float)(local_Cd->f02 + (local_4i->f02 * local_8e >> 12));
    arg2->f08 = (float)(local_Cd->f04 + (local_4i->f04 * local_8e >> 12));
}

/* @draft 0x004A0D4D ff7 func_004A0D4D */
void func_004A0D4D(int arg0, int arg1, S_004A0D4D_10 *arg2)
{
    int unused_10c;
    S_004A0D4D_mC *local_Cd;
    int local_8e;
    S_004A0D4D_m4 *local_4i;

    local_Cd = (S_004A0D4D_mC *)((int)D_007F9078 + arg0 * 8);
    local_4i = (S_004A0D4D_m4 *)((int)D_00ADC880 + arg0 * 8);
    local_8e = 0x1000 - D_00AB7758;
    arg2->f00 = (float)(local_Cd->f00 + (local_4i->f00 * local_8e >> 12));
    arg2->f04 = (float)(local_Cd->f02 + (local_4i->f02 * local_8e >> 12));
    arg2->f08 = (float)(local_Cd->f04 + (local_4i->f04 * local_8e >> 12));
}

/* @draft 0x004A0DE5 ff7 func_004A0DE5 */
void func_004A0DE5(int *arg0, S_004A0DE5_C *arg1, S_004A0DE5_10 *arg2)
{
    int local_Cb;
    int local_8;
    S_004A0DE5_m4 *local_4i;

    local_8 = *arg0 / 8;
    local_4i = (S_004A0DE5_m4 *)((int)arg0 + 4);
    for (local_Cb = 0; local_Cb < local_8; local_Cb++) {
        arg2->f00 = local_4i->f00 - arg1->f00;
        arg2->f02 = local_4i->f02 - arg1->f02;
        arg2->f04 = local_4i->f04 - arg1->f04;
        local_4i++;
        arg1++;
        arg2++;
    }
}

/* @draft 0x004A0E82 ff7 func_004A0E82 */
void func_004A0E82(int arg0, int arg1, int arg2)
{
    S_004A0E82_m4 *local_4i;

    local_4i = (S_004A0E82_m4 *)(func_005BEBC0((int)func_004A0EC2) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x004A0EC2 ff7 func_004A0EC2 */
void func_004A0EC2(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_004A0EC2_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_004A0EC2_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_004A0EC2_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_004A0EC2_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00ADEB92 = 0;
            D_00AD932A = 0;
            D_00ADEB9C = 0xffff;
            D_00AD9334 = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00ADEB92 || !D_00AD932A) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00ADC864 = (P_00ADC864 *)&D_00ADEB90;
                D_00ADC868 = (P_00ADC868 *)&D_00AD9328;
            } else {
                D_00ADC864 = (P_00ADC864 *)&D_00AD9328;
                D_00ADC868 = (P_00ADC868 *)&D_00ADEB90;
            }
            D_00ADC864->f00 = local_12C & ~0xc0;
            switch ((u32)D_00ADC864->f00) {
            case 0:
                D_00ADC864->f02 = func_004A1DF3((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00ADC864->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00ADC864->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00ADC864->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00ADC864->f02 = func_004A1DF3((int *)((int)local_Ci + 12));
                D_00ADC864->f20 = (*local_Ci->f0C - D_00ADC864->f10) / D_00ADC864->f02;
                local_Ci->f0C++;
                D_00ADC864->f22 = (*local_Ci->f0C - D_00ADC864->f12) / D_00ADC864->f02;
                local_Ci->f0C++;
                D_00ADC864->f24 = (*local_Ci->f0C - D_00ADC864->f14) / D_00ADC864->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00ADC868->f10 - D_00ADC864->f10;
                local_18e->f02 = D_00ADC868->f12 - D_00ADC864->f12;
                local_18e->f04 = D_00ADC868->f14 - D_00ADC864->f14;
                D_00ADC864->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00ADC864 + 24) = *(Block8 *)((char *)D_00ADC864 + 16);
                D_00ADC864->f02 = func_004A1DF3((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00ADC864->f20 = (local_18e->f00 - D_00ADC864->f10) / D_00ADC864->f02;
                D_00ADC864->f22 = (local_18e->f02 - D_00ADC864->f12) / D_00ADC864->f02;
                D_00ADC864->f24 = (local_18e->f04 - D_00ADC864->f14) / D_00ADC864->f02;
                switch (D_00ADC868->f00) {
                case 2:
                    local_20f->f00 = D_00ADC868->f10 + D_00ADC868->f20 * D_00ADC868->f02;
                    local_20f->f02 = D_00ADC868->f12 + D_00ADC868->f22 * D_00ADC868->f02;
                    local_20f->f04 = D_00ADC868->f14 + D_00ADC868->f24 * D_00ADC868->f02;
                    break;
                default:
                    local_20f->f00 = D_00ADC868->f10;
                    local_20f->f02 = D_00ADC868->f12;
                    local_20f->f04 = D_00ADC868->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00ADC864->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00ADC864->f04) / D_00ADC864->f02;
                break;
            case 4:
                D_00ADC864->f02 = func_004A1DF3((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00ADC864->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00ADC864->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00ADC864->f14;
                local_Ci->f0C++;
                D_00ADC864->f18 = (local_18e->f00 - D_00ADC864->f20 * D_00ADC864->f02) * 2 / (D_00ADC864->f02 * D_00ADC864->f02);
                D_00ADC864->f1A = (local_18e->f02 - D_00ADC864->f22 * D_00ADC864->f02) * 2 / (D_00ADC864->f02 * D_00ADC864->f02);
                D_00ADC864->f1C = (local_18e->f04 - D_00ADC864->f24 * D_00ADC864->f02) * 2 / (D_00ADC864->f02 * D_00ADC864->f02);
                break;
            case 5:
                D_00ADC864->f02 = func_004A1DF3((int *)((int)local_Ci + 12));
                D_00ADC864->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00ADC864->f04 = 0;
                D_00ADC864->f08 = 0x1000 / D_00ADC864->f02;
                D_00ADC864->f18 = D_00ADC864->f10;
                D_00ADC864->f1A = D_00ADC864->f12;
                D_00ADC864->f1C = D_00ADC864->f14;
                D_00ADC864->f20 = *local_Ci->f0C - D_00ADC864->f10;
                local_Ci->f0C++;
                D_00ADC864->f22 = *local_Ci->f0C - D_00ADC864->f12;
                local_Ci->f0C++;
                D_00ADC864->f24 = *local_Ci->f0C - D_00ADC864->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00ADC864->f0C = *local_Ci->f0C++)) {
                    D_00ADC864->f0C = local_Ci->f14;
                }
                D_00ADC864->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00ADC864->f0C = 0xffff;
                break;
            case 8:
                D_00ADC864->f02 = func_004A1DF3((int *)((int)local_Ci + 12));
                break;
            default:
                local_Ci->f00 = 0xffff;
                return;
            }
        }
        D_00ADC864 = (P_00ADC864 *)&D_00ADEB90;
        D_00ADC868 = (P_00ADC868 *)&D_00AD9328;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00ADC864->f00) {
            case 0:
                break;
            case 4:
                D_00ADC864->f20 += D_00ADC864->f18;
                D_00ADC864->f22 += D_00ADC864->f1A;
                D_00ADC864->f24 += D_00ADC864->f1C;
            case 2:
                D_00ADC864->f10 += D_00ADC864->f20;
                D_00ADC864->f12 += D_00ADC864->f22;
                D_00ADC864->f14 += D_00ADC864->f24;
                break;
            case 3:
                D_00ADC864->f18 += D_00ADC864->f20;
                D_00ADC864->f1A += D_00ADC864->f22;
                D_00ADC864->f1C += D_00ADC864->f24;
                D_00ADC864->f04 += D_00ADC864->f08;
                local_8h->f00 = D_00ADC868->f10 - D_00ADC864->f18;
                local_8h->f04 = D_00ADC868->f12 - D_00ADC864->f1A;
                local_8h->f08 = D_00ADC868->f14 - D_00ADC864->f1C;
                func_00663433(local_8h, local_18e);
                D_00ADC864->f10 = D_00ADC868->f10 - (local_18e->f00 * D_00ADC864->f04 >> 12);
                D_00ADC864->f12 = D_00ADC868->f12 - (local_18e->f02 * D_00ADC864->f04 >> 12);
                D_00ADC864->f14 = D_00ADC868->f14 - (local_18e->f04 * D_00ADC864->f04 >> 12);
                break;
            case 5:
                D_00ADC864->f04 += D_00ADC864->f08;
                local_4i = D_00ADC864->f04;
                local_4i = func_004A1E2D(local_4i, D_00ADC864->f28);
                D_00ADC864->f10 = D_00ADC864->f18 + (D_00ADC864->f20 * local_4i >> 12);
                D_00ADC864->f12 = D_00ADC864->f1A + (D_00ADC864->f22 * local_4i >> 12);
                D_00ADC864->f14 = D_00ADC864->f1C + (D_00ADC864->f24 * local_4i >> 12);
            }
            D_00ADC864->f02--;
            D_00ADC864 = (P_00ADC864 *)&D_00AD9328;
            D_00ADC868 = (P_00ADC868 *)&D_00ADEB90;
        }
    }
    if (!D_00DB2454) {
        if (local_Ci->f10) {
            if (D_00ADEB90 != 8) {
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
                if (D_00ADEB9C == -1) {
                    func_0066298C((P_009E5084 *)&D_00ADEBA0, local_8h, (int *)(int)&local_10a);
                    D_00BE3808 = local_8h->f00;
                    D_00BE380A = local_8h->f04;
                    D_00BE380C = local_8h->f08;
                } else {
                    func_0066189E((P_009E5084 *)&D_00ADEBA0, local_8h);
                    if (D_00ADEB9E != -1) {
                        func_005D2D70(D_00ADEB9C, D_00ADEB9E, (P_00BADF18 *)local_18e);
                    } else {
                        local_18e->f00 = D_00BD2828[D_00ADEB9C].f166;
                        local_18e->f02 = D_00BD2828[D_00ADEB9C].f168;
                        local_18e->f04 = D_00BD2828[D_00ADEB9C].f16A;
                    }
                    D_00BE3808 = local_8h->f00 + local_18e->f00;
                    D_00BE380A = local_8h->f04 + local_18e->f02;
                    D_00BE380C = local_8h->f08 + local_18e->f04;
                    func_00663133(local_Ci->f10);
                    func_006631C7((S_00660E0B_8 *)local_Ci->f10);
                }
            }
            if (D_00AD9328 != 8) {
                if (D_00AD9334 == -1) {
                    func_0066298C((P_009E5084 *)&D_00AD9338, local_8h, (int *)(int)&local_10a);
                    D_00BEC850 = local_8h->f00;
                    D_00BEC852 = local_8h->f04;
                    D_00BEC854 = local_8h->f08;
                } else {
                    func_0066189E((P_009E5084 *)&D_00AD9338, local_8h);
                    if (D_00AD9336 != -1) {
                        func_005D2D70(D_00AD9334, D_00AD9336, (P_00BADF18 *)local_18e);
                    } else {
                        local_18e->f00 = D_00BD2828[D_00AD9334].f166;
                        local_18e->f02 = D_00BD2828[D_00AD9334].f168;
                        local_18e->f04 = D_00BD2828[D_00AD9334].f16A;
                    }
                    D_00BEC850 = local_8h->f00 + local_18e->f00;
                    D_00BEC852 = local_8h->f04 + local_18e->f02;
                    D_00BEC854 = local_8h->f08 + local_18e->f04;
                }
            }
        } else {
            if (D_00ADEB90 != 8) {
                *(int *)&D_00BE3808 = D_00ADEBA0;
                *(int *)&D_00BE380C = D_00ADEBA4;
            }
            if (D_00AD9328 != 8) {
                *(int *)&D_00BEC850 = D_00AD9338;
                *(int *)&D_00BEC854 = D_00AD933C;
            }
        }
    }
}

/* @draft 0x004A1DF3 ff7 func_004A1DF3 */
s16 func_004A1DF3(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00AB7F3E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x004A1E2D ff7 func_004A1E2D */
int func_004A1E2D(int arg0, int arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = arg0;
    local_8 = arg1 >> 8;
    if (local_8 > 0) {
        for (local_4i = 0; local_4i < local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
    } else {
        arg0 = 0x1000 - arg0;
        for (local_4i = 0; local_4i < -local_8; local_4i++) {
            arg0 = func_00661FF8(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
    }
    local_8 = arg1 & 0xff;
    arg0 = arg0 * local_8 + local_Cb * (256 - local_8) >> 8;
    return arg0;
}

/* @draft 0x004A1EFA ff7 func_004A1EFA */
void func_004A1EFA(void)
{
    S_004A1EFA_m1C *local_1Ck;
    int local_18f;
    int unused_14p;
    int local_10c;
    S_004A1EFA_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_Ch = (S_004A1EFA_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00ADEBE0, (S_00660E0B_8 *)D_00ADC818);
    if (D_00DB2454) {
        return;
    }
    local_8g = local_Ch->f02;
    if (local_8g < 5) {
    } else {
        local_8g -= 5;
        if (local_8g < 65) {
            if (!local_8g) {
                local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A41CF) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A273C) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A4B56) * 32 + (int)&D_00BECDC8[0].f00);
                local_1Ck->f00 = 0;
            }
            if (local_8g == 15) {
                local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A2C7E) * 32 + (int)&D_00BECDC8[0].f00);
                func_005BFBD5(0xff0, 110);
                D_00BF7578 = 16;
                D_00BF7579 = 16;
                D_00BF757A = 0;
            }
            if (!local_8g) {
                func_005BFF63(34, 64, 0);
            }
        } else {
            local_8g -= 65;
            if (local_8g < 15) {
            } else {
                local_8g -= 15;
                if (local_8g < 15) {
                    if (local_8g == 14) {
                        local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A57BD) * 32 + (int)&D_00BECDC8[0].f00);
                    }
                } else {
                    local_8g -= 15;
                    if (local_8g < 15) {
                        if (!local_8g) {
                            func_005BEBC0((int)func_004A4EEB);
                            func_005BEBC0((int)func_004A32D2);
                        }
                    } else {
                        local_8g -= 15;
                        if (local_8g < 15) {
                        } else {
                            local_8g -= 15;
                            if (local_8g < 60) {
                                if (!local_8g) {
                                    func_005BEBC0((int)func_004A35F9);
                                }
                                if (!local_8g) {
                                    func_005BFF63(33, 64, 1);
                                }
                            } else {
                                local_8g -= 60;
                                if (local_8g < 15) {
                                    if (!local_8g) {
                                        func_005BFF63(34, 64, 2);
                                        func_0073BF7B(595, 0);
                                        func_0073BF7B(596, 0);
                                        func_0073BF7B(597, 0);
                                    }
                                } else {
                                    local_8g -= 15;
                                    if (local_8g < 25) {
                                    } else {
                                        local_8g -= 25;
                                        if (local_8g < 20) {
                                        } else {
                                            local_8g -= 20;
                                            if (local_8g < 12) {
                                                if (local_8g == 11) {
                                                    func_004A4E16(128, 128, 18);
                                                }
                                            } else {
                                                local_8g -= 12;
                                                if (local_8g < 18) {
                                                    if (local_8g == 17) {
                                                        D_00BF762C = 512;
                                                    }
                                                } else {
                                                    local_8g -= 18;
                                                    if (local_8g < 20) {
                                                        if (!local_8g) {
                                                            local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A399E) * 32 + (int)&D_00BECDC8[0].f00);
                                                            D_00AB7758 = 0;
                                                        }
                                                    } else {
                                                        local_8g -= 20;
                                                        if (local_8g < 15) {
                                                            D_00AB7758 = (local_8g << 12) / 15;
                                                            D_00AB7758 = func_00661FF8(func_00661FF8(func_00661FF8(func_00661FF8(D_00AB7758 / 4) / 4) / 4) / 4);
                                                            D_00AB775C = (D_00AB7758 * -256 >> 12) + 0x400;
                                                            local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A4365) * 32 + (int)&D_00BECDC8[0].f00);
                                                            local_1Ck->f00 = local_8g;
                                                            local_1Ck->f04 = 0;
                                                            local_1Ck->f06 = 0xaa10;
                                                            local_1Ck->f08 = 0;
                                                            local_1Ck->f0C = 0;
                                                            D_00ADEC40 = D_00ADEC40 + (rand() & 0x7ff) + 0x400;
                                                            local_1Ck->f0E = D_00ADEC40;
                                                            local_1Ck->f10 = 896;
                                                            local_1Ck->f14 = 0x1000;
                                                            local_1Ck->f16 = rand() % 200 + 100;
                                                            if (!local_8g) {
                                                                func_005BFF63(34, 64, 3);
                                                                func_0073BF7B(598, 1);
                                                                func_0073BF7B(599, 1);
                                                            }
                                                        } else {
                                                            local_8g -= 15;
                                                            if (local_8g < 25) {
                                                                if (!local_8g) {
                                                                    func_005BEBC0((int)func_004A4CEC);
                                                                }
                                                                local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A4657) * 32 + (int)&D_00BECDC8[0].f00);
                                                                local_1Ck->f00 = local_8g;
                                                                local_1Ck->f04 = 0;
                                                                local_1Ck->f06 = 0xdcd8;
                                                                local_1Ck->f08 = 0xd48;
                                                                local_1Ck->f0C = 0;
                                                                D_00ADEC40 = D_00ADEC40 + (rand() & 0x7ff) + 0x400;
                                                                local_1Ck->f0E = D_00ADEC40;
                                                                local_1Ck->f10 = (rand() & 0x7f) + 640;
                                                                local_1Ck->f14 = 0x4000;
                                                                local_1Ck->f16 = rand() % 200 + 100;
                                                                if (local_8g == 24) {
                                                                    func_004A4E16(256, 256, 15);
                                                                }
                                                            } else {
                                                                local_8g -= 25;
                                                                if (local_8g < 15) {
                                                                    if (local_8g == 14) {
                                                                        D_00BF762C = 512;
                                                                    }
                                                                } else {
                                                                    local_8g -= 15;
                                                                    if (local_8g < 10) {
                                                                        if (!local_8g) {
                                                                            for (local_18f = 0; local_18f < 4; local_18f++) {
                                                                                local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A3D9B) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                *(Block8 *)((char *)local_1Ck + 4) = *(Block8 *)((char *)D_007F9D48 + local_18f * 8);
                                                                                local_1Ck->f0C = 0;
                                                                                local_1Ck->f0E = rand() & 0xfff;
                                                                                local_1Ck->f10 = 0;
                                                                                local_1Ck->f14 = D_007F9D68[local_18f];
                                                                            }
                                                                        }
                                                                    } else {
                                                                        local_8g -= 10;
                                                                        if (local_8g < 30) {
                                                                            if (!local_8g) {
                                                                                local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A3F8B) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A40E1) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                *(Block8 *)((char *)local_1Ck + 4) = *(Block8 *)((char *)local_Ch + 4);
                                                                                for (local_18f = 0; local_18f < 20; local_18f++) {
                                                                                    local_1Ck = (S_004A1EFA_m1C *)(func_005BEBC0((int)func_004A490F) * 32 + (int)&D_00BECDC8[0].f00);
                                                                                    local_1Ck->f04 = 0;
                                                                                    local_1Ck->f06 = 0;
                                                                                    local_1Ck->f08 = 0xd48;
                                                                                    local_4i = (local_18f << 12) / 20 + rand() % 204;
                                                                                    local_10c = rand() % 200 + 200;
                                                                                    local_1Ck->f0C = func_00661FF8(local_4i) * local_10c >> 12;
                                                                                    local_1Ck->f0E = 0;
                                                                                    local_1Ck->f10 = func_00661FBD(local_4i) * local_10c >> 12;
                                                                                    local_1Ck->f14 = 0x4000;
                                                                                }
                                                                                func_004A2B06(200, 0, 0, 10);
                                                                                func_005C00C8(D_00AB7F38);
                                                                            }
                                                                            if (!local_8g) {
                                                                                func_005BFF63(34, 64, 4);
                                                                                func_0073BF7B(600, 2);
                                                                                func_0073BF7B(601, 2);
                                                                                func_0073BF7B(602, 2);
                                                                            }
                                                                        } else {
                                                                            D_00BEE214 = 0;
                                                                            local_Ch->f00 = 0xffff;
                                                                            func_0073BF7B(603, 3);
                                                                            func_0073BF7B(604, 3);
                                                                            func_0073BF7B(605, 3);
                                                                            func_0073BF7B(606, 4);
                                                                            func_0073BF7B(607, 4);
                                                                            func_0073BF7B(608, 4);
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
    local_Ch->f02++;
}

/* @draft 0x004A273C ff7 func_004A273C */
void func_004A273C(void)
{
    int local_2C;
    int local_28i;
    S_004A273C_m24 *local_24f;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int unused_14k;
    S_004A273C_m10 *local_10n;
    int local_Ck;
    int unused_8l[2];

    local_10n = (S_004A273C_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!D_00DB2454) {
        if (!local_10n->f02) {
            for (local_18c = 0; local_18c < 360; local_18c++) {
                D_00ADCF70[local_18c].f00 = 0xffff;
            }
        }
        local_Ck = local_10n->f02;
        if (local_Ck < 110) {
            local_20d = 128;
        } else {
            local_Ck -= 110;
            if (local_Ck < 15) {
                local_1Ch = (local_Ck << 12) / 15;
                local_20d = (local_1Ch * 0xe80 >> 12) + 128;
            } else {
                local_Ck -= 15;
                if (local_Ck < 120) {
                    local_20d = 0xf00;
                } else {
                    local_10n->f00 = 0xffff;
                    return;
                }
            }
        }
        local_20d = (local_20d * local_10n->f02 & 0xff) + local_20d;
        while (local_20d >= 256) {
            local_24f = (S_004A273C_m24 *)(D_00ADEC20 * 20 + (int)&D_00ADCF70[0].f00);
            D_00ADEC20 = (D_00ADEC20 + 1) % 360;
            local_24f->f00 = 0;
            local_24f->f02 = 0;
            if (0) {
                local_28i = 0x1194;
            } else {
                local_28i = rand() % 0x2328 - 0x1194;
            }
            local_24f->f04 = local_28i;
            local_24f->f06 = rand() % 500 - 0x1388;
            if (0) {
                local_2C = 0x1388;
            } else {
                local_2C = rand() % 0x1388;
            }
            local_24f->f08 = local_2C;
            local_24f->f0C = 0;
            local_24f->f0E = 500;
            local_24f->f10 = 0xffce;
            local_20d -= 256;
        }
        local_10n->f02++;
    }
    for (local_18c = 0; local_18c < 360; local_18c++) {
        if (D_00ADCF70[local_18c].f00 != -1) {
            func_004A2969((S_004A2969_8 *)(local_18c * 20 + (int)&D_00ADCF70[0].f00));
        }
    }
}

/* @draft 0x004A2969 ff7 func_004A2969 */
void func_004A2969(S_004A2969_8 *arg0)
{
    S_004A2969_m4 *local_4i;

    if (!(D_00ADC878 & 1)) {
        D_00ADC878 |= 1;
        D_00ADCF4C = (P_00A488B4 *)func_00660AC0(0);
    }
    D_007F9AC8 = func_00688985(10, D_00ADEBD0);
    D_007F9ACC = func_00688945(10, D_00ADEBD0);
    D_00ADCF4C->f00 = arg0->f04 + arg0->f0C;
    D_00ADCF4C->f02 = arg0->f06 + arg0->f0E;
    D_00ADCF4C->f04 = arg0->f08 + arg0->f10;
    if (D_00ADCF4C->f02 > 0) {
        arg0->f00 = 0xffff;
    } else {
        func_00663133((S_00663133_8 *)D_00ADC818);
        func_006631C7((S_00660E0B_8 *)D_00ADC818);
        func_00666D40();
        local_4i = (S_004A2969_m4 *)func_00666D07();
        D_00ADCF4C->f28 = func_006678B3((P_00A9D7E0 *)((int)arg0 + 4), D_00ADCF4C, D_00ADCF4C, (int)D_00ADCF4C + 44, (int *)((int)D_00ADCF4C + 48));
        if (!(D_00ADCF4C->f30 & 0x60000)) {
            local_4i->f00 = 0x4000000;
            local_4i->f04 = 0x52000000;
            local_4i->f0C = (int)D_00808080;
            func_00669EEE((S_00669EEE_m64 *)local_4i);
        }
        if (!D_00DB2454) {
            arg0->f06 = D_00ADCF4C->f02;
            arg0->f04 = D_00ADCF4C->f00;
            arg0->f08 = D_00ADCF4C->f04;
        }
    }
}

/* @draft 0x004A2B06 ff7 func_004A2B06 */
void func_004A2B06(s16 arg0, s16 arg1, s16 arg2, s16 arg3)
{
    S_004A2B06_m4 *local_4i;

    local_4i = (S_004A2B06_m4 *)(func_005BEBC0((int)func_004A2B55) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    local_4i->f08 = arg2;
    local_4i->f0A = arg3;
}

/* @draft 0x004A2B55 ff7 func_004A2B55 */
void func_004A2B55(void)
{
    int local_10i;
    S_004A2B55_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_004A2B55_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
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

/* @draft 0x004A2C7E ff7 func_004A2C7E */
void func_004A2C7E(void)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_004A2C7E_m14 *local_14b;
    int unused_10l;
    int local_Ci;
    S_004A2C7E_m8 *local_8h;
    int local_4i;

    local_8h = (S_004A2C7E_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00ADEBBC & 1)) {
        D_00ADEBBC |= 1;
        D_00ADC860 = (P_009E5084 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    if (!local_8h->f02) {
        for (local_Ci = 0; local_Ci < 15; local_Ci++) {
            D_00AD9360[local_Ci].f0A = 0;
        }
        func_004A2F8E();
        func_005BEBC0((int)func_004A3036);
    }
    local_4i = local_8h->f02;
    if (local_4i < 80) {
        local_18e = local_8h->f02 % 3 * 5;
        for (local_Ci = local_18e; local_Ci < local_18e + 5; local_Ci++) {
            local_14b = func_004A2FC1((int)func_004A30E7);
            local_14b->f00 = local_8h->f02;
            local_14b->f04 = rand() % 200 - 100;
            local_14b->f06 = rand() % 200 - 0x834;
            local_14b->f08 = rand() % 200 - 0xc1c;
            if (!D_00AD9360[local_Ci].f0A--) {
                D_00ADC86C = D_00ADC86C + (rand() & 0x7ff) + 0x400;
                D_00AD9360[local_Ci].f00 = D_00ADC86C;
                D_00AD9360[local_Ci].f02 = 0x400;
                if (0) {
                    local_1Cj = 512;
                } else {
                    local_1Cj = rand() % 128 + 384;
                }
                D_00AD9360[local_Ci].f04 = local_1Cj;
                if (0) {
                    local_20i = 150;
                } else {
                    local_20i = rand() % 50 + 100;
                }
                D_00AD9360[local_Ci].f08 = *(u16 *)&local_20i;
                if (0) {
                    local_24k = 5;
                } else {
                    local_24k = rand() % 2 + 3;
                }
                D_00AD9360[local_Ci].f0A = local_24k;
            }
            func_00662598((P_009E5084 *)(local_Ci * 12 + (int)&D_00AD9360[0].f00), (S_005D2B8F_C *)((int)D_00ADC860 + 8));
            D_00ADC860->f00 = 0;
            D_00ADC860->f02 = D_00AD9360[local_Ci].f08;
            D_00ADC860->f04 = 0;
            func_006617FF((S_005D2B8F_C *)((int)D_00ADC860 + 8), D_00ADC860, (P_00BADF18 *)((int)local_14b + 12));
            D_00AD9360[local_Ci].f00 += 256;
        }
    } else {
        local_8h->f00 = 0xffff;
    }
    local_8h->f02++;
}

/* @draft 0x004A2F8E ff7 func_004A2F8E */
void func_004A2F8E(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 500; local_4i++) {
        D_00AB7768[local_4i] = 0;
    }
}

/* @draft 0x004A2FC1 ff7 func_004A2FC1 */
S_004A2C7E_m14 *func_004A2FC1(int arg0)
{
    int local_4i;

    for (local_4i = 0; local_4i < 500; local_4i++) {
        if (!D_00AB7768[local_4i]) {
            D_00AB7768[local_4i] = arg0;
            D_007F9AC4[local_4i].f00 = 0;
            D_007F9AC4[local_4i].f02 = 0;
            return (S_004A2C7E_m14 *)((int)D_007F9AC4 + local_4i * 20);
        }
    }
    return 0;
}

/* @draft 0x004A3036 ff7 func_004A3036 */
void func_004A3036(void)
{
    int local_Cb;
    s16 *local_8;
    int local_4i;

    local_8 = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = 0;
    for (local_Cb = 0; local_Cb < 500; local_Cb++) {
        if (D_00AB7768[local_Cb]) {
            ((int (*)(int))D_00AB7768[local_Cb])((int)D_007F9AC4 + local_Cb * 20);
            if (D_007F9AC4[local_Cb].f00 == -1) {
                D_00AB7768[local_Cb] = 0;
            } else {
                local_4i++;
            }
        }
    }
    if (!local_4i && D_00BF756C <= 1) {
        *local_8 = 0xffff;
    }
}

/* @draft 0x004A30E7 ff7 func_004A30E7 */
void func_004A30E7(S_004A30E7_8 *arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int unused_4m;

    D_007F9AF8 = func_00688985(6, D_00ADEBD0);
    D_007F9AFC = func_00688945(6, D_00ADEBD0);
    func_00663133((S_00663133_8 *)D_00ADC818);
    func_006631C7((S_00660E0B_8 *)D_00ADC818);
    func_0066298C((P_009E5084 *)((int)arg0 + 4), (P_00A21A58 *)D_007F9B1A, (int *)(int)&local_Cd);
    func_00663133((S_00663133_8 *)D_007F9B08);
    func_006631C7((S_00660E0B_8 *)D_007F9B08);
    local_8e = arg0->f02 + arg0->f00;
    if (local_8e >= 80) {
        local_8e -= 80;
        local_10i = (local_8e << 12) / 15;
        D_007F9B02 = (local_10i * -32 >> 12) + 32;
        D_007F9B01 = D_007F9B02;
        *(u8 *)&D_007F9B00 = D_007F9B01;
    } else {
        D_007F9B00 = 0x2e202020;
    }
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007F9AF8, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        arg0->f02++;
        if (arg0->f02 >= 45) {
            arg0->f00 = 0xffff;
        } else if (arg0->f02 + arg0->f00 >= 95) {
            arg0->f00 = 0xffff;
        } else {
            arg0->f04 += arg0->f0C;
            arg0->f06 += arg0->f0E;
            arg0->f08 += arg0->f10;
            arg0->f0C = arg0->f0C * 0xff0 >> 12;
            arg0->f0E = arg0->f0E * 0xff0 >> 12;
            arg0->f10 = arg0->f10 * 0x1040 >> 12;
        }
    }
}

/* @draft 0x004A32D2 ff7 func_004A32D2 */
void func_004A32D2(void)
{
    int local_10i;
    S_004A2C7E_m14 *local_Cd;
    int local_8e;
    S_004A32D2_m4 *local_4i;

    local_4i = (S_004A32D2_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00ADEBC0 & 1)) {
        D_00ADEBC0 |= 1;
        D_00AD935C = (P_009E5084 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        func_00663251((int)D_00ADC818, (S_00663133_8 *)((int)D_00AD935C + 24));
        func_00663133((S_00663133_8 *)((int)D_00AD935C + 24));
        func_006631C7((S_00660E0B_8 *)((int)D_00AD935C + 24));
        for (local_8e = 0; local_8e < 3; local_8e++) {
            local_Cd = func_004A2FC1((int)func_004A34CF);
            if (D_00BD78FC) {
                local_10i = rand() % D_00BD78FC;
            } else {
                local_10i = 0;
            }
            func_00429328(3, local_10i, (S_00663133_8 *)(local_10i * 52 + (int)D_00BD7A60));
            D_00AD935C->f00 = D_00BD7A72[local_10i].f00 - D_00ADC82A;
            D_00AD935C->f02 = D_00BD7A72[local_10i].f04 - D_00ADC82E;
            D_00AD935C->f04 = D_00BD7A72[local_10i].f08 - D_00ADC832;
            func_0066189E(D_00AD935C, (P_00A21A58 *)((int)D_00AD935C + 8));
            local_Cd->f04 = D_00AD935C->f08 + rand() % 400 + (-0x4b0);
            local_Cd->f06 = D_00AD935C->f0C + rand() % 400 + (-200);
            local_Cd->f08 = D_00AD935C->f10 + rand() % 400 + 300;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 30) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004A34CF ff7 func_004A34CF */
void func_004A34CF(S_004A34CF_8 *arg0)
{
    int unused_10o;
    int local_Cl[3];

    D_007F9B28 = func_00688985(6, D_00ADEBD0);
    D_007F9B2C = func_00688945(6, D_00ADEBD0);
    func_00663133((S_00663133_8 *)D_00ADC818);
    func_006631C7((S_00660E0B_8 *)D_00ADC818);
    func_0066298C((P_009E5084 *)((int)arg0 + 4), (P_00A21A58 *)D_007F9B4A, (int *)(int)local_Cl);
    func_00663133((S_00663133_8 *)D_007F9B38);
    func_006631C7((S_00660E0B_8 *)D_007F9B38);
    D_007F9B34 = arg0->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007F9B28, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        if (D_007F9B28 && (++arg0->f02) == D_007F9B28->f00->f04) {
            arg0->f00 = 0xffff;
        } else {
            arg0->f04 = arg0->f04;
            arg0->f06 += 0xffec;
            arg0->f08 += 0xffd8;
        }
    }
}

/* @draft 0x004A35F9 ff7 func_004A35F9 */
void func_004A35F9(void)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    S_004A2C7E_m14 *local_14b;
    int local_10;
    S_004A35F9_mC *local_Ci;
    int local_8h;
    int unused_4m;

    local_Ci = (S_004A35F9_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AB7750 & 1)) {
        D_00AB7750 |= 1;
        D_00AD9354 = (P_009E5084 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    for (local_10 = 0; local_10 < 5; local_10++) {
        local_14b = func_004A2FC1((int)func_004A381B);
        if (0) {
            local_18e = 512;
        } else {
            local_18e = rand() % 256 + 256;
        }
        D_00AD9354->f00 = local_18e;
        if (0) {
            local_1Cj = 512;
        } else {
            local_1Cj = rand() % 0x400 - 512;
        }
        D_00AD9354->f02 = local_1Cj;
        D_00AD9354->f04 = 0;
        if (0) {
            local_20i = 500;
        } else {
            local_20i = rand() % 200 + 300;
        }
        local_8h = local_20i;
        local_14b->f04 = local_8h * func_00661FF8(D_00AD9354->f02) >> 12;
        local_14b->f06 = 0;
        local_14b->f08 = local_8h * func_00661FBD(D_00AD9354->f02) >> 12;
        func_00662598(D_00AD9354, (S_005D2B8F_C *)((int)D_00AD9354 + 24));
        D_00AD9354->f00 = 0;
        D_00AD9354->f02 = 0;
        if (0) {
            local_24k = 300;
        } else {
            local_24k = rand() % 100 + 200;
        }
        D_00AD9354->f04 = local_24k;
        func_006617FF((S_005D2B8F_C *)((int)D_00AD9354 + 24), D_00AD9354, (P_00BADF18 *)((int)local_14b + 12));
    }
    local_Ci->f02++;
    if (local_Ci->f02 >= 5) {
        local_Ci->f00 = 0xffff;
    }
}

/* @draft 0x004A381B ff7 func_004A381B */
void func_004A381B(S_004A381B_8 *arg0)
{
    int unused_10o;
    int local_Cl[3];

    D_007F9B58 = func_00688985(6, D_00ADEBD0);
    D_007F9B5C = func_00688945(6, D_00ADEBD0);
    func_00663133((S_00663133_8 *)D_00ADC818);
    func_006631C7((S_00660E0B_8 *)D_00ADC818);
    func_0066298C((P_009E5084 *)((int)arg0 + 4), (P_00A21A58 *)D_007F9B7A, (int *)(int)local_Cl);
    func_00663133((S_00663133_8 *)D_007F9B68);
    func_006631C7((S_00660E0B_8 *)D_007F9B68);
    D_007F9B64 = arg0->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007F9B58, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        if (D_007F9B58 && (++arg0->f02) == D_007F9B58->f00->f04) {
            arg0->f00 = 0xffff;
        } else {
            arg0->f04 += arg0->f0C;
            arg0->f06 += arg0->f0E;
            arg0->f08 += arg0->f10;
            arg0->f0C = arg0->f0C * 0xf00 >> 12;
            arg0->f0E = arg0->f0E * 0x1080 >> 12;
            arg0->f10 = arg0->f10 * 0xf00 >> 12;
        }
    }
}

/* @draft 0x004A399E ff7 func_004A399E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_004A399E(void)
{
    int local_38j;
    P_00A21A58 *local_34h;
    int local_30i;
    int local_2Ci;
    int local_28;
    int local_24e;
    int local_20b;
    int local_1Cf;
    int local_18a;
    int unused_14j;
    S_004A399E_m10 *local_10o;
    int local_Ck;
    int unused_8l[2];

    local_10o = (S_004A399E_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00ADEBC8 & 1)) {
        D_00ADEBC8 |= 1;
        D_007F9BF0 = D_0099C3FC;
        D_007F9BF2 = D_0099C400;
        D_007F9BF4 = D_0099C40C;
        D_007F9BF6 = D_0099C418;
        memset(D_007F9BF8, 0, 16);
    }
    D_007F9B88 = func_00688905(0, D_00ADEBD0);
    D_007F9B98 = func_00688905(1, D_00ADEBD0);
    local_34h = func_00660AC0(0);
    local_18a = (int)local_34h + 30;
    local_24e = local_18a + 8;
    local_30i = local_24e + 8;
    local_38j = local_30i + 8;
    if (!D_00DB2454 && !local_10o->f02) {
        D_007F9BDA = -100;
        for (local_20b = 0; local_20b < 4; local_20b++) {
            for (local_2Ci = 0; local_2Ci < 16; local_2Ci++) {
                *(int *)((char *)D_00AB7F58 + local_20b * 576 + local_2Ci * 36) = 0x8000000;
                *(int *)((char *)D_00AB7F58 + local_20b * 576 + local_2Ci * 36 + 4) = 0x3affc040;
                *(int *)((char *)D_00AB7F58 + local_20b * 576 + local_2Ci * 36 + 12) = 0;
                *(int *)((char *)D_00AB7F58 + local_20b * 576 + local_2Ci * 36 + 20) = 0x3affc040;
                *(int *)((char *)D_00AB7F58 + local_20b * 576 + local_2Ci * 36 + 28) = 0;
            }
        }
    }
    local_Ck = local_10o->f02;
    if (local_Ck < 20) {
        D_007F9BDA += 5;
        D_007F9BA2 = 0xc00;
        D_007F9B92 = D_007F9BA2;
    } else {
        local_Ck -= 20;
        if (local_Ck < 15) {
            local_1Cf = (local_Ck << 12) / 15;
            if (local_Ck < 5) {
                local_28 = (local_Ck << 12) / 5;
                D_007F9BA2 = (local_28 * -0xc00 >> 12) + 0xc00;
                D_007F9B92 = D_007F9BA2;
            } else {
                D_007F9B92 = 0;
                D_007F9BA2 = 0;
            }
            if (!D_00DB2454) {
                func_0066217C(8, (S_005D2B8F_C *)D_007F9BA8);
                func_0066217C(-8, (S_005D2B8F_C *)D_007F9BC8);
                D_00ADEC24 = 0xff8000;
                if (D_007F9B88) {
                    func_006735AA((int)func_004A0CB5, D_007F9B88->f04);
                }
                if (D_007F9B98) {
                    func_006735AA((int)func_004A0D4D, D_007F9B98->f04);
                }
            }
        } else {
            local_10o->f00 = 0xffff;
            return;
        }
    }
    func_00662E1F(0, 0, 0);
    func_00661945((S_005D2B8F_C *)D_00ADC818, D_007F9BA8, (S_00660E0B_8 *)local_34h);
    func_00663133((S_00663133_8 *)local_34h);
    func_006631C7((S_00660E0B_8 *)local_34h);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007F9B88, D_00BD27D8 + 112, 12, D_00BEC990);
    func_00661945((S_005D2B8F_C *)D_00ADC818, D_007F9BC8, (S_00660E0B_8 *)local_34h);
    func_00663133((S_00663133_8 *)local_34h);
    func_006631C7((S_00660E0B_8 *)local_34h);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007F9B98, D_00BD27D8 + 112, 12, D_00BEC990);
    func_006669F7(0.9999f, 1.0f);
    func_00669EEE((S_00669EEE_m64 *)(D_00ADEC2C * 16 + (int)D_007F9BE8));
    if (!D_00DB2454) {
        local_10o->f02++;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004A3D9B ff7 func_004A3D9B */
void func_004A3D9B(void)
{
    S_00663133_8 *local_14i;
    int local_10d;
    S_004A3D9B_mC *local_Cf;
    P_00A97BB4 *local_8f;
    int local_4i;

    local_Cf = (S_004A3D9B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007F9C08 = func_00688905(2, D_00ADEBD0);
    local_14i = (S_00663133_8 *)func_00660AC0(0);
    local_8f = (P_00A97BB4 *)((int)local_14i + 30);
    local_4i = local_Cf->f02;
    if (local_4i < 5) {
        D_007F9C12 = local_4i * -0x1000 / 5 + 0x1000;
    } else {
        local_4i -= 5;
        if (local_4i < 0) {
            D_007F9C12 = 0;
        } else {
            local_4i = local_4i;
            if (local_4i < 5) {
                D_007F9C12 = (local_4i << 12) / 5;
            } else {
                local_Cf->f00 = 0xffff;
                return;
            }
        }
    }
    local_10d = local_Cf->f02 * 0x800 / 10 + 0x1000;
    local_10d = local_Cf->f14 * local_10d >> 12;
    local_8f->f08 = local_10d;
    local_8f->f04 = local_10d;
    local_8f->f00 = local_10d;
    func_0066239E((P_00B3F1F0 *)((int)local_Cf + 12), local_14i);
    local_14i->f12 = local_Cf->f04;
    local_14i->f16 = local_Cf->f06;
    local_14i->f1A = local_Cf->f08;
    func_00662E50((S_005D2B8F_C *)local_14i, local_8f);
    func_00661945((S_005D2B8F_C *)D_00ADC818, (char *)local_14i, (S_00660E0B_8 *)local_14i);
    func_00663133(local_14i);
    func_006631C7((S_00660E0B_8 *)local_14i);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007F9C08, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cf->f02++;
        local_Cf->f0E += 128;
        local_Cf->f06 += -50;
    }
}

/* @draft 0x004A3F8B ff7 func_004A3F8B */
void func_004A3F8B(void)
{
    P_00A21A58 *local_10i;
    S_004A3F8B_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_004A3F8B_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007F9C18 = func_00688905(4, D_00ADEBD0);
    local_10i = func_00660AC0(0);
    local_8e = local_Cd->f02;
    if (local_8e < 5) {
        D_007F9C22 = 0;
    } else {
        local_8e -= 5;
        if (local_8e < 10) {
            D_007F9C22 = (local_8e << 12) / 10;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    local_4i = (local_Cd->f02 << 12) / 15;
    local_4i = func_00661FF8(local_4i / 4);
    D_007F9C38 = local_4i * 0x3000 >> 12;
    D_007F9C30 = D_007F9C38;
    D_007F9C28 = D_007F9C30;
    func_00661945((S_005D2B8F_C *)D_00ADC818, (char *)&D_007F9C28, (S_00660E0B_8 *)local_10i);
    func_00663133((S_00663133_8 *)local_10i);
    func_006631C7((S_00660E0B_8 *)local_10i);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007F9C18, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x004A40E1 ff7 func_004A40E1 */
void func_004A40E1(void)
{
    S_004A40E1_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_004A40E1_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007F9C48 = func_00688905(3, D_00ADEBD0);
    local_8 = local_Cb->f02;
    if (local_8 < 5) {
        D_007F9C52 = 0;
        local_4i = (local_8 << 14) / 5;
    } else {
        local_8 -= 5;
        if (local_8 < 5) {
            D_007F9C52 = (local_8 << 12) / 5;
            local_4i = 0x4000;
        } else {
            local_Cb->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_Cb + 4), local_4i, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007F9C48, D_00BD27D8 + 0x4084, 0, D_00BEC990);
    if (!D_00DB2454) {
        local_Cb->f02++;
    }
}

/* @draft 0x004A41CF ff7 func_004A41CF */
void func_004A41CF(void)
{
    int local_10i;
    S_004A41CF_mC *local_Cd;
    int local_8e;
    int local_4i;

    local_Cd = (S_004A41CF_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AB7760 & 1)) {
        D_00AB7760 |= 1;
        D_00AB7764 = func_00660AC0(0);
    }
    D_007F9C58 = func_00688905(8, D_00ADEBD0);
    local_8e = local_Cd->f02;
    if (local_8e < 15) {
        local_10i = (local_8e << 12) / 15;
        local_4i = local_10i * 0xc00 >> 12;
    } else {
        local_8e -= 15;
        if (local_8e < 110) {
            local_4i = 0xc00;
        } else {
            local_8e -= 110;
            if (local_8e < 60) {
                local_10i = (local_8e << 12) / 60;
                local_4i = (0x1000 - local_10i) * 0xc00 >> 12;
            } else {
                local_Cd->f00 = 0xffff;
                return;
            }
        }
    }
    D_007F9C78 = local_4i;
    D_007F9C70 = D_007F9C78;
    D_007F9C68 = D_007F9C70;
    func_00661945((S_005D2B8F_C *)D_00ADC818, (char *)&D_007F9C68, (S_00660E0B_8 *)D_00AB7764);
    func_00663133((S_00663133_8 *)D_00AB7764);
    func_006631C7((S_00660E0B_8 *)D_00AB7764);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007F9C58, D_00BD27D8 + 112, 12, D_00BEC990);
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x004A4365 ff7 func_004A4365 */
void func_004A4365(void)
{
    int local_10i;
    S_004A4365_mC *local_Cd;
    S_004A4365_m8 *local_8e;
    int local_4i;

    local_8e = (S_004A4365_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00ADCF44 & 1)) {
        D_00ADCF44 |= 1;
        D_00ADCF48 = (S_00660E0B_8 *)func_00660AC0(0);
    }
    local_Cd = (S_004A4365_mC *)func_00666D07();
    local_4i = local_8e->f02;
    if (local_4i < 5) {
        local_10i = (local_4i << 12) / 5;
        local_Cd->f1C = local_10i * 255 >> 12;
        local_Cd->f14 = local_Cd->f1C;
        local_Cd->f1D = local_10i * 255 >> 12;
        local_Cd->f15 = local_Cd->f1D;
        local_Cd->f1E = local_10i * 255 >> 12;
        local_Cd->f16 = local_Cd->f1E;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            local_10i = (local_4i << 12) / 5;
            local_Cd->f1C = (local_10i * -255 >> 12) + 255;
            local_Cd->f14 = local_Cd->f1C;
            local_Cd->f1D = (local_10i * -255 >> 12) + 255;
            local_Cd->f15 = local_Cd->f1D;
            local_Cd->f1E = (local_10i * -255 >> 12) + 255;
            local_Cd->f16 = local_Cd->f1E;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    local_8e->f10 = D_00AB775C;
    func_00662598((P_009E5084 *)((int)local_8e + 12), (S_005D2B8F_C *)D_00ADCF48);
    D_00ADCF48->f12 = local_8e->f04;
    D_00ADCF48->f16 = local_8e->f06;
    D_00ADCF48->f1A = local_8e->f08;
    D_00ADCF48->f26 = local_8e->f14;
    D_00ADCF48->f22 = D_00ADCF48->f26;
    D_00ADCF48->f1E = D_00ADCF48->f22;
    func_00662E50((S_005D2B8F_C *)D_00ADCF48, (P_00A97BB4 *)((int)D_00ADCF48 + 30));
    func_00661945((S_005D2B8F_C *)D_00ADC818, (char *)D_00ADCF48, D_00ADCF48);
    func_00663133((S_00663133_8 *)D_00ADCF48);
    func_006631C7(D_00ADCF48);
    func_00666D40();
    D_00ADCF48->f30 = func_0066767F((P_00A2AB88 *)D_007F9C88, (S_006672BF_C *)D_007F9C90, (S_006672BF_10 *)D_007F9C98, (S_006672BF_14 *)D_007F9CA0, (int)D_00ADCF48 + 52, (int *)((int)D_00ADCF48 + 56));
    if (!(D_00ADCF48->f38 & 0x60000)) {
        local_Cd->f00 = 0x8000000;
        local_Cd->f0C = 0x3a000000;
        local_Cd->f04 = 0x3a000000;
        func_00669EEE((S_00669EEE_m64 *)local_Cd);
    }
    if (!D_00DB2454) {
        local_8e->f02++;
        if (local_8e->f02 + local_8e->f00 >= 15) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004A4657 ff7 func_004A4657 */
void func_004A4657(void)
{
    int local_10i;
    S_004A4657_mC *local_Cd;
    S_004A4657_m8 *local_8e;
    int local_4i;

    local_8e = (S_004A4657_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AB7754 & 1)) {
        D_00AB7754 |= 1;
        D_00AB8F18 = (S_00660E0B_8 *)func_00660AC0(0);
    }
    local_Cd = (S_004A4657_mC *)func_00666D07();
    local_4i = local_8e->f02;
    if (local_4i < 5) {
        local_10i = (local_4i << 12) / 5;
        local_Cd->f04 = local_10i * 255 >> 12;
        local_Cd->f05 = local_10i * 255 >> 12;
        local_Cd->f06 = local_10i * 255 >> 12;
    } else {
        local_4i -= 5;
        if (local_4i < 5) {
            local_10i = (local_4i << 12) / 5;
            local_Cd->f04 = (local_10i * -255 >> 12) + 255;
            local_Cd->f05 = (local_10i * -255 >> 12) + 255;
            local_Cd->f06 = (local_10i * -255 >> 12) + 255;
        } else {
            local_8e->f00 = 0xffff;
            return;
        }
    }
    func_00662598((P_009E5084 *)((int)local_8e + 12), (S_005D2B8F_C *)D_00AB8F18);
    D_00AB8F18->f12 = local_8e->f04;
    D_00AB8F18->f16 = local_8e->f06;
    D_00AB8F18->f1A = local_8e->f08;
    D_00AB8F18->f26 = local_8e->f14;
    D_00AB8F18->f22 = D_00AB8F18->f26;
    D_00AB8F18->f1E = D_00AB8F18->f22;
    func_00662E50((S_005D2B8F_C *)D_00AB8F18, (P_00A97BB4 *)((int)D_00AB8F18 + 30));
    func_00661945((S_005D2B8F_C *)D_00ADC818, (char *)D_00AB8F18, D_00AB8F18);
    func_00663133((S_00663133_8 *)D_00AB8F18);
    func_006631C7(D_00AB8F18);
    func_00666D40();
    D_007F9CB4 = -local_8e->f16;
    D_007F9CBC = local_8e->f16;
    D_00AB8F18->f30 = func_006678B3((P_00A9D7E0 *)D_007F9CA8, (P_00A488B4 *)D_007F9CB0, (P_00A488B4 *)D_007F9CB8, (int)D_00AB8F18 + 52, (int *)((int)D_00AB8F18 + 56));
    if (!(D_00AB8F18->f38 & 0x60000)) {
        local_Cd->f00 = 0x6000000;
        local_Cd->f07 = 50;
        local_Cd->f0C = 0x32000000;
        local_Cd->f14 = 0x32000000;
        func_00669EEE((S_00669EEE_m64 *)local_Cd);
    }
    if (!D_00DB2454) {
        local_8e->f02++;
        if (local_8e->f02 + local_8e->f00 >= 25) {
            local_8e->f00 = 0xffff;
        }
    }
}

/* @draft 0x004A490F ff7 func_004A490F */
void func_004A490F(void)
{
    S_004A490F_m4 *local_4i;

    local_4i = (S_004A490F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007F9CC0 = func_00688985(7, D_00ADEBD0);
    D_007F9CC4 = func_00688945(7, D_00ADEBD0);
    func_004A4A7B((P_009E5084 *)((int)local_4i + 4), local_4i->f14, local_4i->f14 * -16 >> 9);
    D_007F9CCC = local_4i->f02;
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_007F9CC0, D_00BD27D8 + 112, 12, D_00BEC990);
    D_007F9CCE = 1;
    if (!D_00DB2454) {
        if (D_007F9CC0 && (++local_4i->f02) == D_007F9CC0->f00->f04) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
            local_4i->f0C = local_4i->f0C * 0xe00 >> 12;
            local_4i->f0E += -15;
            local_4i->f10 = local_4i->f10 * 0xe00 >> 12;
        }
    }
}

/* @draft 0x004A4A7B ff7 func_004A4A7B */
int func_004A4A7B(P_009E5084 *arg0, s16 arg1, int arg2)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int unused_8m;
    int local_4i;

    D_00ADEC10 = arg1;
    D_00ADEC08 = D_00ADEC10;
    D_00ADEC00 = D_00ADEC08;
    func_00663133((S_00663133_8 *)D_00ADC818);
    func_006631C7((S_00660E0B_8 *)D_00ADC818);
    func_0066298C(arg0, (P_00A21A58 *)&D_00ADEC12, (int *)(int)&local_4i);
    if (arg2) {
        func_00663370((P_00A21A58 *)&D_00ADEC12, (P_00A21A58 *)(int)&local_14i);
        D_00ADEC12 += local_14i * arg2 >> 12;
        D_00ADEC16 += local_10d * arg2 >> 12;
        D_00ADEC1A += local_Cf * arg2 >> 12;
    }
    func_00663133((S_00663133_8 *)&D_00ADEC00);
    func_006631C7((S_00660E0B_8 *)&D_00ADEC00);
    return (int)&D_00ADEC00;
}

/* @draft 0x004A4B56 ff7 func_004A4B56 */
void func_004A4B56(void)
{
    S_004A4B56_m4 *local_4i;

    local_4i = (S_004A4B56_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00AB8F1C & 1)) {
        D_00AB8F1C |= 1;
        D_007F9CE4[0].f04 = D_0099C3FC;
        D_007F9CE4[0].f06 = D_0099C400;
        D_007F9CE4[0].f08 = D_0099C40C;
        D_007F9CE4[0].f0A = D_0099C418;
    }
    if (D_007F9CD0[local_4i->f00] == -1) {
        if (!D_00ADEC34) {
            local_4i->f00 = 0xffff;
            return;
        }
    } else if (local_4i->f02 == D_007F9CD0[local_4i->f00]) {
        D_00ADEC34 = 0xffff;
        local_4i->f00++;
    }
    if (D_00ADEC34) {
        D_007F9CE4[D_00ADEC30].f02 = D_00ADEC34 >> 8;
        D_007F9CE4[D_00ADEC30].f01 = D_007F9CE4[D_00ADEC30].f02;
        D_007F9CE4[D_00ADEC30].f00 = D_007F9CE4[D_00ADEC30].f01;
        func_006669F7(0.2f, 1.0f);
        func_00669EEE((S_00669EEE_m64 *)(D_00ADEC30 * 16 + (int)D_007F9CE0));
        D_00ADEC34 -= 0x8000;
        if (D_00ADEC34 < 0) {
            D_00ADEC34 = 0;
        }
    }
    if (!D_00DB2454) {
        local_4i->f02++;
    }
}

/* @draft 0x004A4CEC ff7 func_004A4CEC */
void func_004A4CEC(void)
{
    int local_10i;
    int local_Cd;
    S_004A4CEC_m8 *local_8e;
    int local_4i;

    local_8e = (S_004A4CEC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_8e->f02;
        if (local_4i < 15) {
            local_Cd = (local_4i << 12) / 15;
            local_10i = (local_Cd * -0x1ff0 >> 12) + 0xff0;
        } else {
            local_4i -= 15;
            if (local_4i < 10) {
                local_10i = -0x1000;
            } else {
                local_4i -= 10;
                if (local_4i < 40) {
                    local_Cd = (local_4i << 12) / 40;
                    local_10i = (local_Cd << 12 >> 12) - 0x1000;
                } else {
                    D_00BF757C = 0;
                    local_8e->f00 = 0xffff;
                    return;
                }
            }
        }
        if (local_10i > 0) {
            D_00BF7578 = 16;
            D_00BF7579 = 16;
            D_00BF757A = 0;
            D_00BF757C = local_10i;
        } else {
            D_00BF7578 = 255;
            D_00BF7579 = 255;
            D_00BF757A = 255;
            D_00BF757C = -local_10i;
        }
        if (!D_00DB2454) {
            local_8e->f02++;
        }
    }
}

/* @draft 0x004A4E16 ff7 func_004A4E16 */
void func_004A4E16(s16 arg0, s16 arg1, s16 arg2)
{
    S_004A4E16_m4 *local_4i;

    local_4i = (S_004A4E16_m4 *)(func_005BEBC0((int)func_004A4E5A) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f04 = arg0;
    local_4i->f06 = arg1;
    local_4i->f08 = arg2;
}

/* @draft 0x004A4E5A ff7 func_004A4E5A */
void func_004A4E5A(void)
{
    int local_8a;
    S_004A4E5A_m4 *local_4i;

    local_4i = (S_004A4E5A_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8a = (local_4i->f02 << 12) / local_4i->f08;
    D_00BF762C = local_4i->f04 + ((local_4i->f06 - local_4i->f04) * local_8a >> 12);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= local_4i->f08) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x004A4EEB ff7 func_004A4EEB */
void func_004A4EEB(void)
{
    S_00663133_8 *local_1Ck;
    int local_18f;
    int unused_14p;
    S_004A4EEB_m10 *local_10c;
    S_004A4EEB_mC *local_Ch;
    S_00663133_8 *local_8g;
    int local_4i;

    local_Ch = (S_004A4EEB_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8g = (S_00663133_8 *)D_00BD7C00;
    if (!(D_00ADEBC4 & 1)) {
        D_00ADEBC4 |= 1;
        D_00AB8F20 = (P_00AB8F20 *)func_00660AC0(0);
    }
    D_00BEC990 = (S_0044246C_m50 *)func_00666D07();
    D_007F9CE4[0].f0C = (int)func_00688905(9, D_00ADEBD0);
    D_007F9D00 = func_00688905(11, D_00ADEBD0);
    func_00429328(3, 8, local_8g);
    local_4i = local_Ch->f02;
    if (local_4i < 162) {
        local_1Ck = local_8g;
    } else {
        local_4i -= 162;
        if (local_4i < 18) {
            if (!local_4i) {
                func_005D29A0((S_005D29A0_8 *)D_00ADC818, local_8g, (S_00663133_8 *)&D_00ADC840);
                local_Ch->f04 = D_00ADC852;
                local_Ch->f06 = D_00ADC856;
                local_Ch->f08 = D_00ADC85A;
                D_00AB8F20->f00 = 0x7cb;
                D_00AB8F20->f02 = 0;
                D_00AB8F20->f04 = 0;
                func_00662598((P_009E5084 *)D_00AB8F20, (S_005D2B8F_C *)&D_00ADC840);
                local_Ch->f0C = 0;
                local_Ch->f0E = func_00661FBD(0x7cb) * 0x7530 >> 12;
                local_Ch->f10 = func_00661FF8(0x7cb) * 0x7530 >> 12;
            }
            if (!D_00DB2454) {
                local_18f = (local_4i << 12) / 18;
                local_18f = func_004A1E2D(local_18f, -896);
                D_00ADC852 = local_Ch->f04 + (local_Ch->f0C * local_18f >> 12);
                D_00ADC856 = local_Ch->f06 + (local_Ch->f0E * local_18f >> 12);
                D_00ADC85A = local_Ch->f08 + (local_Ch->f10 * local_18f >> 12);
            }
            func_00661945((S_005D2B8F_C *)D_00ADC818, (char *)&D_00ADC840, (S_00660E0B_8 *)((int)D_00AB8F20 + 24));
            local_18f = (local_4i << 12) / 18;
            local_18f = func_004A1E2D(local_18f, -640);
            D_00AB8F20->f10 = (local_18f << 13 >> 12) + 0x1000;
            D_00AB8F20->f0C = D_00AB8F20->f10;
            D_00AB8F20->f08 = D_00AB8F20->f0C;
            func_00662E50((S_005D2B8F_C *)((int)D_00AB8F20 + 24), (P_00A97BB4 *)((int)D_00AB8F20 + 8));
            local_1Ck = (S_00663133_8 *)((int)D_00AB8F20 + 24);
            D_00ADEC3C = 0;
        } else {
            local_4i -= 18;
            if (local_4i < 35) {
                if (!local_4i) {
                    D_00AB8F20->f00 = 0x540;
                    D_00AB8F20->f02 = 0;
                    D_00AB8F20->f04 = 0;
                    func_00662598((P_009E5084 *)D_00AB8F20, (S_005D2B8F_C *)&D_00ADC840);
                    local_Ch->f0C = 0;
                    local_Ch->f0E = func_00661FBD(0x540) * 0x1b58 >> 12;
                    local_Ch->f10 = func_00661FF8(0x540) * 0x1b58 >> 12;
                    local_Ch->f04 = 0;
                    local_Ch->f06 = -0x4e20 - local_Ch->f0E;
                    local_Ch->f08 = 0 - local_Ch->f10;
                    local_Ch->f0C = 0;
                    local_Ch->f0E = local_Ch->f0E * 35 / 20;
                    local_Ch->f10 = local_Ch->f10 * 35 / 20;
                    D_00ADEC3C = 0;
                }
                if (!D_00DB2454) {
                    local_18f = (local_4i << 12) / 35;
                    local_18f = func_004A1E2D(local_18f, 511);
                    D_00ADC852 = local_Ch->f04 + (local_Ch->f0C * local_18f >> 12);
                    D_00ADC856 = local_Ch->f06 + (local_Ch->f0E * local_18f >> 12);
                    D_00ADC85A = local_Ch->f08 + (local_Ch->f10 * local_18f >> 12);
                }
                func_00661945((S_005D2B8F_C *)D_00ADC818, (char *)&D_00ADC840, (S_00660E0B_8 *)((int)D_00AB8F20 + 24));
                local_18f = (local_4i << 12) / 35;
                local_18f = func_004A1E2D(local_18f, 0x4ff);
                D_00AB8F20->f10 = (local_18f * -0xee00 >> 12) + 0xf000;
                D_00AB8F20->f0C = D_00AB8F20->f10;
                D_00AB8F20->f08 = D_00AB8F20->f0C;
                func_00662E50((S_005D2B8F_C *)((int)D_00AB8F20 + 24), (P_00A97BB4 *)((int)D_00AB8F20 + 8));
                D_007F9D26 = 0xa79 - (D_00AB8F20->f0C * 0xa79 >> 12);
                func_00661945((S_005D2B8F_C *)((int)D_00AB8F20 + 24), D_007F9D10, (S_00660E0B_8 *)((int)D_00AB8F20 + 24));
                local_1Ck = (S_00663133_8 *)((int)D_00AB8F20 + 24);
            } else {
                local_4i -= 35;
                if (local_4i < 45) {
                    if (!D_00DB2454) {
                        local_Ch->f02++;
                    }
                    return;
                }
                local_4i -= 45;
                if (local_4i < 35) {
                    if (!local_4i) {
                        D_00ADC852 = 0;
                        D_00ADC856 = -0x4524;
                        D_00ADC85A = 0xd48;
                        D_00AB8F20->f00 = 0;
                        D_00AB8F20->f02 = 0;
                        D_00AB8F20->f04 = 0;
                        func_00662598((P_009E5084 *)D_00AB8F20, (S_005D2B8F_C *)&D_00ADC840);
                        D_00ADEC3C = 0;
                    }
                    if (local_4i < 5 && !D_00DB2454) {
                        D_00ADC856 += 0xbb8;
                    }
                    func_00661945((S_005D2B8F_C *)D_00ADC818, (char *)&D_00ADC840, (S_00660E0B_8 *)((int)D_00AB8F20 + 24));
                    local_1Ck = (S_00663133_8 *)((int)D_00AB8F20 + 24);
                } else {
                    local_Ch->f00 = 0xffff;
                    return;
                }
            }
        }
    }
    func_00663133(local_1Ck);
    func_006631C7((S_00660E0B_8 *)local_1Ck);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007F9CE4[0].f0C, D_00BD27D8 + 112, 12, D_00BEC990);
    D_00BEC990 = func_005D1B14((S_005D1B14_8 *)&D_007F9D00, D_00BD27D8 + 48, 12, D_00BEC990);
    func_005D29A0((S_005D29A0_8 *)D_00ADC818, local_1Ck, (S_00663133_8 *)((int)D_00AB8F20 + 24));
    func_00663133((S_00663133_8 *)((int)D_00AB8F20 + 24));
    func_006631C7((S_00660E0B_8 *)((int)D_00AB8F20 + 24));
    func_00666D40();
    func_0066298C((P_009E5084 *)D_007F9D30, (P_00A21A58 *)((int)D_00AB8F20 + 8), (int *)((int)D_00AB8F20 + 64));
    D_00ADCF50[D_00ADEC38].f00 = D_00AB8F20->f08;
    D_00ADCF50[D_00ADEC38].f02 = D_00AB8F20->f0C;
    D_00ADCF50[D_00ADEC38].f04 = D_00AB8F20->f10;
    func_0066298C((P_009E5084 *)D_007F9D38, (P_00A21A58 *)((int)D_00AB8F20 + 8), (int *)((int)D_00AB8F20 + 64));
    D_00ADCF50[D_00ADEC38].f08 = D_00AB8F20->f08;
    D_00ADCF50[D_00ADEC38].f0A = D_00AB8F20->f0C;
    D_00ADCF50[D_00ADEC38].f0C = D_00AB8F20->f10;
    D_00ADEC38 ^= 1;
    if (D_00ADEC3C) {
        func_00663133((S_00663133_8 *)D_00ADC818);
        func_006631C7((S_00660E0B_8 *)D_00ADC818);
        func_00666D40();
        local_10c = (S_004A4EEB_m10 *)func_00666D07();
        D_00AB8F20->f38 = func_0066767F((P_00A2AB88 *)(D_00ADEC38 * 16 + (int)&D_00ADCF50[0].f00), (S_006672BF_C *)(D_00ADEC38 * 16 + (int)&D_00ADCF50[0].f08), (S_006672BF_10 *)((D_00ADEC38 ^ 1) * 16 + (int)&D_00ADCF50[0].f00), (S_006672BF_14 *)((D_00ADEC38 ^ 1) * 16 + (int)&D_00ADCF50[0].f08), (int)D_00AB8F20 + 60, (int *)((int)D_00AB8F20 + 64));
        if (!(D_00AB8F20->f40 & 0x60000)) {
            local_10c->f00 = 0x8000000;
            local_10c->f0C = 0x3a000000;
            local_10c->f04 = 0x3a000000;
            local_10c->f1C = 0x3a400080;
            local_10c->f14 = 0x3a400080;
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    D_00ADEC3C = 1;
    if (!D_00DB2454) {
        local_Ch->f02++;
    }
}

/* @draft 0x004A57BD ff7 func_004A57BD */
void func_004A57BD(void)
{
    S_004A57BD_m10 *local_10i;
    S_004FAA1C_m14 *local_Cd;
    S_004A57BD_m8 *local_8e;
    int local_4i;

    local_8e = (S_004A57BD_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10i = (S_004A57BD_m10 *)D_00BD78EC;
    if (!(D_00ADC874 & 1)) {
        D_00ADC874 |= 1;
        D_00ADC870 = (P_00BADF18 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
    } else {
        local_4i = local_8e->f02;
        if (!local_4i) {
            D_007F9D42 = 0xfc18;
            D_007F9D44 = 0xf448;
            local_Cd = func_005BFA10(1);
            func_006617FF((S_005D2B8F_C *)D_00ADEBE0, (P_009E5084 *)D_007F9D40, D_00ADC870);
            local_Cd->f04 = D_00ADEBF2 + D_00ADC870->f00;
            local_Cd->f06 = D_00ADEBF6 + D_00ADC870->f02;
            local_Cd->f08 = D_00ADEBFA + D_00ADC870->f04;
            local_Cd->f10 = D_00ADEBDA + 0x800;
            local_10i->f2A = 0;
            local_10i->f29 = 0;
            local_10i->f28 = 0;
        }
        if (local_4i < 30) {
            if (local_4i < 30) {
                local_10i->f14 = ((local_4i + 1 << 12) / 30 * -0x1000 >> 12) + 0x1000;
            }
            D_007F9D42 += 33;
            D_007F9D44 += 100;
        } else {
            local_4i -= 30;
            if (local_4i < 150) {
            } else {
                local_4i -= 150;
                if (local_4i < 35) {
                    if (!local_4i) {
                        local_10i->f25 |= 2;
                    }
                } else {
                    local_4i -= 35;
                    if (local_4i < 40) {
                        if (!local_4i) {
                            local_10i->f25 &= 0xfd;
                        }
                        if (local_4i == 24) {
                            func_005BFA10(2);
                            local_8e->f00 = 0xffff;
                        }
                    }
                }
            }
        }
        func_006617FF((S_005D2B8F_C *)D_00ADEBE0, (P_009E5084 *)D_007F9D40, D_00ADC870);
        local_10i->f166 = D_00ADEBF2 + D_00ADC870->f00;
        local_10i->f168 = D_00ADEBF6 + D_00ADC870->f02;
        local_10i->f16A = D_00ADEBFA + D_00ADC870->f04;
        local_8e->f02++;
    }
}
