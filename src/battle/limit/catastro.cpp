#include "game.h"

/* @draft 0x00468560 ff7 func_00468560 */
void func_00468560(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00A43900) {
        local_E4o = 6;
        local_4i = (S_00428FFC_mC *)D_007E36C8;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("LIMIT/CATASTRO", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00A43900, local_18e);
        func_0073F54D(D_007E36B8);
    }
}

/* @draft 0x00468601 ff7 func_00468601 */
int func_00468601(int arg0, int arg1)
{
    D_00A437D8 = func_00666D07();
    D_00A34744 = 0;
    D_00A34720 = -1;
    D_00A34748 = 0;
    D_00A437A4 = 0;
    D_00A437A2 = D_00A437A4;
    D_00A437A0 = D_00A437A2;
    D_00A43874 = 0;
    D_00A437CC = 0;
    D_00A437CA = D_00A437CC;
    D_00A437C8 = D_00A437CA;
    func_00468560();
    func_00468695(arg0, arg1);
    return 0;
}

/* @draft 0x00468695 ff7 func_00468695 */
void func_00468695(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    func_005BEBC0((int)func_0046B563);
    D_00A437D0 = arg0;
    D_00A437DC = arg1;
    func_005BFE39(D_00A437D0, (S_005BFE39_C *)D_00A438E8);
    if (D_00A438EC < D_00BD2828[arg1].f16A) {
        D_00A437CA = 0x800;
    }
    func_00662598((P_009E5084 *)&D_00A437C8, (S_005D2B8F_C *)D_00A438A8);
    D_00A438BA = 0;
    D_00A438BE = 0;
    D_00A438C2 = D_00A438EC;
    local_8a = func_005BFDEF(arg0);
    D_00A438F4 = 90 / local_8a;
    D_00A437E4 = D_00A438F4 / 2;
    D_00A437E0 = D_00A438F4 - D_00A437E4;
    func_0046B5AA();
    local_4i = func_005BEBC0((int)func_00469B55) * 32 + (int)&D_00BECDC8[0].f00;
    *(Block8 *)((char *)local_4i + 4) = *(Block8 *)D_00A438E8;
    func_005BEBC0((int)func_0046985F);
    func_004687D2((int)D_007E3740, (int)D_00A438A8, arg1);
    D_00BEC99C = 1;
    D_00BEE214 |= 8;
}

/* @draft 0x004687D2 ff7 func_004687D2 */
void func_004687D2(int arg0, int arg1, int arg2)
{
    S_004687D2_m4 *local_4i;

    local_4i = (S_004687D2_m4 *)(func_005BEBC0((int)func_00468812) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x00468812 ff7 func_00468812 */
void func_00468812(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_00468812_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_00468812_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_00468812_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_00468812_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00A4387A = 0;
            D_00A43752 = 0;
            D_00A43884 = 0xffff;
            D_00A4375C = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00A4387A || !D_00A43752) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00A43820 = (P_00A43820 *)&D_00A43878;
                D_00A43838 = (P_00A43838 *)&D_00A43750;
            } else {
                D_00A43820 = (P_00A43820 *)&D_00A43750;
                D_00A43838 = (P_00A43838 *)&D_00A43878;
            }
            D_00A43820->f00 = local_12C & ~0xc0;
            switch ((u32)D_00A43820->f00) {
            case 0:
                D_00A43820->f02 = func_00469758((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00A43820->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A43820->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A43820->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00A43820->f02 = func_00469758((int *)((int)local_Ci + 12));
                D_00A43820->f20 = (*local_Ci->f0C - D_00A43820->f10) / D_00A43820->f02;
                local_Ci->f0C++;
                D_00A43820->f22 = (*local_Ci->f0C - D_00A43820->f12) / D_00A43820->f02;
                local_Ci->f0C++;
                D_00A43820->f24 = (*local_Ci->f0C - D_00A43820->f14) / D_00A43820->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00A43838->f10 - D_00A43820->f10;
                local_18e->f02 = D_00A43838->f12 - D_00A43820->f12;
                local_18e->f04 = D_00A43838->f14 - D_00A43820->f14;
                D_00A43820->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00A43820 + 24) = *(Block8 *)((char *)D_00A43820 + 16);
                D_00A43820->f02 = func_00469758((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A43820->f20 = (local_18e->f00 - D_00A43820->f10) / D_00A43820->f02;
                D_00A43820->f22 = (local_18e->f02 - D_00A43820->f12) / D_00A43820->f02;
                D_00A43820->f24 = (local_18e->f04 - D_00A43820->f14) / D_00A43820->f02;
                switch (D_00A43838->f00) {
                case 2:
                    local_20f->f00 = D_00A43838->f10 + D_00A43838->f20 * D_00A43838->f02;
                    local_20f->f02 = D_00A43838->f12 + D_00A43838->f22 * D_00A43838->f02;
                    local_20f->f04 = D_00A43838->f14 + D_00A43838->f24 * D_00A43838->f02;
                    break;
                default:
                    local_20f->f00 = D_00A43838->f10;
                    local_20f->f02 = D_00A43838->f12;
                    local_20f->f04 = D_00A43838->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00A43820->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00A43820->f04) / D_00A43820->f02;
                break;
            case 4:
                D_00A43820->f02 = func_00469758((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00A43820->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00A43820->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00A43820->f14;
                local_Ci->f0C++;
                D_00A43820->f18 = (local_18e->f00 - D_00A43820->f20 * D_00A43820->f02) * 2 / (D_00A43820->f02 * D_00A43820->f02);
                D_00A43820->f1A = (local_18e->f02 - D_00A43820->f22 * D_00A43820->f02) * 2 / (D_00A43820->f02 * D_00A43820->f02);
                D_00A43820->f1C = (local_18e->f04 - D_00A43820->f24 * D_00A43820->f02) * 2 / (D_00A43820->f02 * D_00A43820->f02);
                break;
            case 5:
                D_00A43820->f02 = func_00469758((int *)((int)local_Ci + 12));
                D_00A43820->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00A43820->f04 = 0;
                D_00A43820->f08 = 0x1000 / D_00A43820->f02;
                D_00A43820->f18 = D_00A43820->f10;
                D_00A43820->f1A = D_00A43820->f12;
                D_00A43820->f1C = D_00A43820->f14;
                D_00A43820->f20 = *local_Ci->f0C - D_00A43820->f10;
                local_Ci->f0C++;
                D_00A43820->f22 = *local_Ci->f0C - D_00A43820->f12;
                local_Ci->f0C++;
                D_00A43820->f24 = *local_Ci->f0C - D_00A43820->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00A43820->f0C = *local_Ci->f0C++)) {
                    D_00A43820->f0C = local_Ci->f14;
                }
                D_00A43820->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00A43820->f0C = 0xffff;
                break;
            case 9:
                D_00A43820->f02 = func_00469758((int *)((int)local_Ci + 12));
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
        D_00A43820 = (P_00A43820 *)&D_00A43878;
        D_00A43838 = (P_00A43838 *)&D_00A43750;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00A43820->f00) {
            case 0:
                break;
            case 4:
                D_00A43820->f20 += D_00A43820->f18;
                D_00A43820->f22 += D_00A43820->f1A;
                D_00A43820->f24 += D_00A43820->f1C;
            case 2:
                D_00A43820->f10 += D_00A43820->f20;
                D_00A43820->f12 += D_00A43820->f22;
                D_00A43820->f14 += D_00A43820->f24;
                break;
            case 3:
                D_00A43820->f18 += D_00A43820->f20;
                D_00A43820->f1A += D_00A43820->f22;
                D_00A43820->f1C += D_00A43820->f24;
                D_00A43820->f04 += D_00A43820->f08;
                local_8h->f00 = D_00A43838->f10 - D_00A43820->f18;
                local_8h->f04 = D_00A43838->f12 - D_00A43820->f1A;
                local_8h->f08 = D_00A43838->f14 - D_00A43820->f1C;
                func_00663433(local_8h, local_18e);
                D_00A43820->f10 = D_00A43838->f10 - (local_18e->f00 * D_00A43820->f04 >> 12);
                D_00A43820->f12 = D_00A43838->f12 - (local_18e->f02 * D_00A43820->f04 >> 12);
                D_00A43820->f14 = D_00A43838->f14 - (local_18e->f04 * D_00A43820->f04 >> 12);
                break;
            case 5:
                D_00A43820->f04 += D_00A43820->f08;
                local_4i = D_00A43820->f04;
                local_4i = func_00469792(local_4i, D_00A43820->f28);
                D_00A43820->f10 = D_00A43820->f18 + (D_00A43820->f20 * local_4i >> 12);
                D_00A43820->f12 = D_00A43820->f1A + (D_00A43820->f22 * local_4i >> 12);
                D_00A43820->f14 = D_00A43820->f1C + (D_00A43820->f24 * local_4i >> 12);
            }
            D_00A43820->f02--;
            D_00A43820 = (P_00A43820 *)&D_00A43750;
            D_00A43838 = (P_00A43838 *)&D_00A43878;
        }
    }
    if (local_Ci->f10) {
        if (D_00A43878 != 9) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00A43884 == -1) {
                func_0066298C((P_009E5084 *)&D_00A43888, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00A43888, local_8h);
                if (D_00A43886 != -1) {
                    func_005D2D70(D_00A43884, D_00A43886, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00A43884].f166;
                    local_18e->f02 = D_00BD2828[D_00A43884].f168;
                    local_18e->f04 = D_00BD2828[D_00A43884].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00A43750 != 9) {
            if (D_00A4375C == -1) {
                func_0066298C((P_009E5084 *)&D_00A43760, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00A43760, local_8h);
                if (D_00A4375E != -1) {
                    func_005D2D70(D_00A4375C, D_00A4375E, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00A4375C].f166;
                    local_18e->f02 = D_00BD2828[D_00A4375C].f168;
                    local_18e->f04 = D_00BD2828[D_00A4375C].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00A43878 != 9) {
            *(int *)&D_00BE3808 = D_00A43888;
            *(int *)&D_00BE380C = D_00A4388C;
        }
        if (D_00A43750 != 9) {
            *(int *)&D_00BEC850 = D_00A43760;
            *(int *)&D_00BEC854 = D_00A43764;
        }
    }
}

/* @draft 0x00469758 ff7 func_00469758 */
s16 func_00469758(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00A34726[-local_4i];
    }
    return local_4i;
}

/* @draft 0x00469792 ff7 func_00469792 */
int func_00469792(int arg0, int arg1)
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

/* @draft 0x0046985F ff7 func_0046985F */
void func_0046985F(void)
{
    int unused_Cj;
    S_0046985F_m8 *local_8;
    int local_4i;

    local_8 = (S_0046985F_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        local_4i = local_8->f02 + 1;
        if (local_4i < 54) {
        } else {
            local_4i -= 54;
            if (local_4i < 10) {
                if (!local_4i) {
                    func_005BEBC0((int)func_004699EC);
                }
                D_00BD2828[D_00A437DC].f168 = local_4i * local_4i * 200 / 2 + local_4i * -0x7d0;
            } else {
                local_4i -= 10;
                if (local_4i < 19) {
                } else {
                    local_4i -= 19;
                    if (local_4i < 115) {
                        if (local_4i == 49) {
                            D_00BE3A70[D_00A437DC].f0C |= 2;
                        } else if (local_4i == 114) {
                            D_00BE3A70[D_00A437DC].f0C &= 0xfffd;
                        }
                    } else {
                        local_4i -= 115;
                        if (local_4i < 10) {
                            D_00BD2828[D_00A437DC].f168 = local_4i * local_4i * 200 / 2 - 0x2710;
                        } else {
                            func_005BEBC0((int)func_004699EC);
                            D_00BD2828[D_00A437DC].f168 = 0;
                            local_8->f00 = 0xffff;
                            return;
                        }
                    }
                }
            }
        }
        local_8->f02++;
    }
}

/* WHAT IT DOES: Starts two puffs of smoke at the target for each of four frames.
 * HOW: Each puff stands within 500 units of the target, 100 above its place, with a random size
 *      of 0x1000 to 0x17FF. The test of a constant 0 keeps a second, unused size in the code.
 * Entry: the task slot of the running effect (D_00BE3A68).
 * Exit: nothing. */
/* @implements 0x004699EC ff7 func_004699EC */
void func_004699EC(void)
{
    int local_10i;
    int local_Cd;
    S_004699EC_m8 *local_8e;
    int local_4i;

    local_8e = (S_004699EC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A43824 & 1)) {
        D_00A43824 |= 1;
        D_00A43828 = (P_00A43828 *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    for (local_Cd = 0; local_Cd < 2; local_Cd++) {
        D_00A43828->f00 = D_00BD2828[D_00A437DC].f166 + rand() % 1000 + (-500);
        D_00A43828->f02 = D_00BD2828[D_00A437DC].f168 + 100;
        D_00A43828->f04 = D_00BD2828[D_00A437DC].f16A + rand() % 1000 + (-500);
        if (0) {
            local_10i = 0x1800;
        } else {
            local_10i = rand() % 0x800 + 0x1000;
        }
        local_4i = local_10i;
        func_005BE686((int)D_00A43828, local_4i, local_4i);
    }
    local_8e->f02++;
    if (local_8e->f02 >= 4) {
        local_8e->f00 = 0xffff;
    }
}

/* @draft 0x00469B55 ff7 func_00469B55 */
void func_00469B55(void)
{
    int unused_14c;
    int local_10d;
    S_004FAA1C_m14 *local_Cf;
    S_00469B55_m8 *local_8f;
    int local_4i;

    local_8f = (S_00469B55_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A4386C & 1)) {
        D_00A4386C |= 1;
        D_00A43870 = (P_00A43870 *)func_00660AC0(0);
    }
    func_005D29A0((S_005D29A0_8 *)D_00BEE1E0, (S_00663133_8 *)(D_00A437DC * 64 + (int)D_00BD24E0), (S_00663133_8 *)D_00A43870);
    func_006617FF((S_005D2B8F_C *)D_00A43870, (P_009E5084 *)D_007E38B0, (P_00BADF18 *)&D_00A43830);
    D_00A43830 += D_00A43870->f12;
    D_00A43832 += D_00A43870->f16;
    D_00A43834 += D_00A43870->f1A;
    if (D_00DB2454) {
    } else {
        local_4i = local_8f->f02;
        if (local_4i < 54) {
            if (!local_4i) {
                D_00BF7578 = 64;
                D_00BF7579 = 16;
                D_00BF757A = 0;
                func_005BFBD5(0x500, 10);
            }
            if (local_4i == 30) {
                local_10d = func_005BEBC0((int)func_0046B0E5) * 32 + (int)&D_00BECDC8[0].f00;
                func_005BFF63(32, func_005C0035((P_009E5084 *)(D_00A437DC * 0x1aec + (int)&D_00BD2828[0].f166)), 396);
            }
        } else {
            local_4i -= 54;
            if (local_4i < 10) {
            } else {
                local_4i -= 10;
                if (local_4i < 19) {
                    if (!local_4i) {
                        D_00A438A4 = func_005BEBC0((int)func_0046A011) * 32 + (int)&D_00BECDC8[0].f00;
                    }
                } else {
                    local_4i -= 19;
                    if (local_4i < 115) {
                        if (!local_4i) {
                            func_005BEBC0((int)func_0046A0C6);
                            local_10d = func_005BEBC0((int)func_00469F23) * 32 + (int)&D_00BECDC8[0].f00;
                            *(Block8 *)((char *)local_10d + 4) = *(Block8 *)&D_00A43830;
                            func_005BFF63(32, func_005C0035((P_009E5084 *)&D_00A43830), 386);
                        }
                        if (local_4i == 15) {
                            func_005BEBC0((int)func_00469EAA);
                        }
                        if (local_4i >= 15) {
                            local_4i -= 15;
                            if (local_4i % 9 == 4 && D_00A43874 < 10) {
                                local_Cf = func_005BFA10(10);
                                local_Cf->f00 = D_00A437F8[D_00A43874].f00;
                                local_Cf->f10 = D_00A437F8[D_00A43874].f02;
                                D_00A43874++;
                            }
                        }
                    } else {
                        local_4i -= 115;
                        if (local_4i < 10) {
                            if (!local_4i) {
                                func_005BEBC0((int)func_0046B4E1);
                            }
                        } else {
                            local_4i -= 10;
                            if (local_4i < 10) {
                                if (!local_4i) {
                                    func_005BFF63(32, func_005C0035((P_009E5084 *)(D_00A437DC * 0x1aec + (int)&D_00BD2828[0].f166)), 56);
                                }
                            } else {
                                D_00BEE214 = 0;
                                local_8f->f00 = 0xffff;
                                func_0073BF7B(396, 15);
                                func_0073BF7B(386, 15);
                                func_0073BF7B(56, 15);
                            }
                        }
                    }
                }
            }
        }
        local_8f->f02++;
    }
}

/* @draft 0x00469EAA ff7 func_00469EAA */
void func_00469EAA(void)
{
    S_00469EAA_m4 *local_4i;

    local_4i = (S_00469EAA_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (local_4i->f02 & 1) {
            D_00BEE208 = 100;
        } else {
            D_00BEE208 = 0xff9c;
        }
        local_4i->f02++;
        if (local_4i->f02 >= 100) {
            D_00BEE208 = 0;
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x00469F23 ff7 func_00469F23 */
void func_00469F23(void)
{
    S_00469F23_mC *local_Cb;
    int local_8;
    int local_4i;

    local_Cb = (S_00469F23_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3800 = func_00688905(1, D_00A43900);
    local_8 = local_Cb->f02;
    if (local_8 < 3) {
        local_4i = (local_8 << 13) / 3;
        D_007E380A = 0;
    } else {
        local_8 -= 3;
        if (local_8 < 5) {
            local_4i = 0x2000;
            D_007E380A = (local_8 << 12) / 5;
        } else {
            local_Cb->f00 = 0xffff;
            return;
        }
    }
    func_005D2AB4((P_009E5084 *)((int)local_Cb + 4), local_4i, 0);
    D_00A437D8 = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007E3800, D_00BD27D8 + 0x4084, 0, (S_0044246C_m50 *)D_00A437D8);
    if (!D_00DB2454) {
        local_Cb->f02++;
    }
}

/* @draft 0x0046A011 ff7 func_0046A011 */
void func_0046A011(void)
{
    int unused_1Cg[2];
    S_0046A011_m14 *local_14g;
    int local_10e;
    int local_Cg;
    int local_8g;
    int local_4i;

    local_14g = (S_0046A011_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_10e = 896;
    local_Cg = 0;
    local_8g = 128;
    local_4i = 256;
    if (!local_14g->f02) {
        D_00A4390C = D_00A438C2;
        func_0046A0BC((int)D_00A43908, (int)&local_10e);
        D_00A4390A = 0;
    }
    func_0046A0C1((int)D_00A43908);
    if (!D_00DB2454) {
        local_14g->f02++;
        if (local_14g->f02 >= 138) {
            local_14g->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046A0BC ff7 func_0046A0BC */
void func_0046A0BC(int arg0, int arg1)
{
}

/* @draft 0x0046A0C1 ff7 func_0046A0C1 */
void func_0046A0C1(int arg0)
{
}

/* @draft 0x0046A0C6 ff7 func_0046A0C6 */
void func_0046A0C6(void)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    int local_24d;
    S_0046A0C6_m20 *local_20e;
    int local_1Ce;
    int local_18c;
    int unused_14k;
    S_0046A0C6_m10 *local_10n;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_10n = (S_0046A0C6_m10 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A437A8 & 1)) {
        D_00A437A8 |= 1;
        D_00A438F0 = func_00660AC0(0);
    }
    D_007E3860 = func_00688905(0, D_00A43900);
    local_Cj = local_10n->f02;
    if (local_Cj < 15) {
        if (!D_00DB2454 && !(local_10n->f02 % 5)) {
            func_005BEBC0((int)func_0046A8F9);
        }
        func_00661945((S_005D2B8F_C *)(D_00A437DC * 64 + (int)D_00BD24E0), D_007E3870, (S_00660E0B_8 *)D_00A43848);
        func_005D2C8B((S_005D2C8B_8 *)D_00A43848);
        D_007E3890 = local_Cj * 0xd00 / 15;
        func_00662E50((S_005D2B8F_C *)D_00A43848, (P_00A97BB4 *)&D_007E3890);
    } else {
        local_Cj -= 15;
        if (local_Cj < 100) {
            if (!D_00DB2454) {
                func_0046AD2D((S_0046AD2D_8 *)&D_00A33588);
                func_0046A72A((int)&D_00A33588);
                for (local_18c = 0; local_18c < 3; local_18c++) {
                    local_20e = (S_0046A0C6_m20 *)(func_005BEBC0((int)func_0046A72F) * 32 + (int)&D_00BECDC8[0].f00);
                    local_4i = (local_18c << 12) / 3 + rand() % 0x555;
                    local_20e->f04 = D_00A33588 + (func_00661FF8(local_4i) * 1000 >> 12);
                    local_20e->f06 = 0;
                    local_20e->f08 = D_00A3358C + (func_00661FBD(local_4i) * 1000 >> 12);
                }
                for (local_18c = 0; local_18c < 2; local_18c++) {
                    local_20e = (S_0046A0C6_m20 *)(func_005BEBC0((int)func_0046A800) * 32 + (int)&D_00BECDC8[0].f00);
                    local_4i = (local_18c << 12) / 2 + rand() % 0x800;
                    local_8h = rand() % 700 + 500;
                    local_20e->f04 = D_00A33588 + (func_00661FF8(local_4i) * local_8h >> 12);
                    local_20e->f06 = 0;
                    local_20e->f08 = D_00A3358C + (func_00661FBD(local_4i) * local_8h >> 12);
                    if (0) {
                        local_24d = 0x6000;
                    } else {
                        local_24d = rand() % 0x2000 + 0x4000;
                    }
                    local_20e->f14 = local_24d;
                    if (0) {
                        local_28f = 100;
                    } else {
                        local_28f = rand() % 50 + 50;
                    }
                    local_20e->f0E = local_28f;
                }
            }
            local_1Ce = func_0046A5DF((S_0046A5DF_8 *)&D_00A43830, (S_0046A5DF_C *)&D_00A33588, (S_0046A5DF_10 *)D_00A43780);
            D_007E3890 = local_10n->f02 & 1 ? 0xd00 : 0xd00;
            D_007E3894 = (local_1Ce << 12) / 0x30d4;
            func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00A43780, (S_00660E0B_8 *)D_00A43848);
            func_005D2C8B((S_005D2C8B_8 *)D_00A43848);
            func_00662E50((S_005D2B8F_C *)D_00A43848, (P_00A97BB4 *)&D_007E3890);
        } else {
            local_10n->f00 = 0xffff;
            return;
        }
    }
    func_00663133((S_00663133_8 *)D_00A43848);
    func_006631C7((S_00660E0B_8 *)D_00A43848);
    D_00A437D8 = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007E3860, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A437D8);
    if (!D_00DB2454) {
        local_10n->f02++;
        if (local_10n->f02 < 109) {
            for (local_18c = 0; local_18c < 5; local_18c++) {
                local_20e = (S_0046A0C6_m20 *)(func_005BEBC0((int)func_0046AA70) * 32 + (int)&D_00BECDC8[0].f00);
                if (0) {
                    local_2Cl = 0x5dc;
                } else {
                    local_2Cl = rand() % 0xbb8 - 0x5dc;
                }
                local_20e->f0C = local_2Cl;
                local_20e->f04 = local_2Cl;
                if (0) {
                    local_30 = 0x7d0;
                } else {
                    local_30 = rand() % 0x5dc + 500;
                }
                local_4i = local_30;
                if (0x30d4 - local_4i == 1000) {
                    local_34k = 0x30d4 - local_4i;
                } else {
                    local_34k = rand() % (0x30d4 - local_4i - 1000) + 1000;
                }
                local_20e->f06 = local_34k;
                local_20e->f0E = *(s16 *)&local_34k + local_4i;
                local_20e->f10 = 0;
                local_20e->f08 = 0;
            }
        }
    }
}

/* @draft 0x0046A5DF ff7 func_0046A5DF */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0046A5DF(S_0046A5DF_8 *arg0, S_0046A5DF_C *arg1, S_0046A5DF_10 *arg2)
{
    int local_34k;
    s16 local_30;
    s16 local_2Cl;
    s16 local_28f;
    int unused_24p;
    int local_20e;
    int local_1Ce;
    int local_18c;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20e = 0;
    local_1Ce = -0x1000;
    local_18c = 0;
    memset((char *)(int)&local_14a, 0, 4);
    local_20e = arg1->f00 - arg0->f00;
    local_1Ce = arg1->f02 - arg0->f02;
    local_18c = arg1->f04 - arg0->f04;
    local_34k = func_006631F6(func_00663370((P_00A21A58 *)(int)&local_20e, (P_00A21A58 *)(int)&local_20e));
    local_10n = local_1Ce;
    local_Cj = -local_20e;
    local_8h = 0;
    func_00663370((P_00A21A58 *)(int)&local_10n, (P_00A21A58 *)(int)&local_10n);
    func_0066365F((P_00A97BB4 *)(int)&local_10n, (P_00A97BB4 *)(int)&local_20e, (P_00A21A58 *)(int)&local_30);
    func_00663370((P_00A21A58 *)(int)&local_30, (P_00A21A58 *)(int)&local_30);
    arg2->f00 = local_10n;
    arg2->f06 = local_Cj;
    arg2->f0C = local_8h;
    arg2->f02 = local_20e;
    arg2->f08 = local_1Ce;
    arg2->f0E = local_18c;
    arg2->f04 = local_30;
    arg2->f0A = local_2Cl;
    arg2->f10 = local_28f;
    arg2->f12 = arg0->f00;
    arg2->f16 = arg0->f02;
    arg2->f1A = arg0->f04;
    return local_34k;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0046A72A ff7 func_0046A72A */
void func_0046A72A(int arg0)
{
}

/* @draft 0x0046A72F ff7 func_0046A72F */
void func_0046A72F(void)
{
    S_0046A72F_m4 *local_4i;

    local_4i = (S_0046A72F_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3810 = func_00688985(4, D_00A43900);
    D_007E3814 = func_00688945(4, D_00A43900);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), 0x5000, 0);
    D_007E381C = local_4i->f02;
    D_00A437D8 = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_007E3810, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A437D8);
    if (!D_00DB2454 && D_007E3810) {
        local_4i->f02++;
        if (local_4i->f02 >= D_007E3810->f00->f04) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046A800 ff7 func_0046A800 */
void func_0046A800(void)
{
    S_00663133_8 *local_8a;
    S_0046A800_m4 *local_4i;

    local_4i = (S_0046A800_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E3820 = func_00688985(3, D_00A43900);
    D_007E3824 = func_00688945(3, D_00A43900);
    local_8a = func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_007E382C = local_4i->f02;
    if (local_8a->f1A > 0) {
        D_00A437D8 = (S_00441CD3_m80 *)func_005D1F6B((S_005D1F6B_8 *)&D_007E3820, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A437D8);
    }
    if (!D_00DB2454) {
        if (D_007E3820 && (++local_4i->f02) >= D_007E3820->f00->f04) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f06 -= local_4i->f0E;
        }
    }
}

/* @draft 0x0046A8F9 ff7 func_0046A8F9 */
void func_0046A8F9(void)
{
    int local_8a;
    S_0046A8F9_m4 *local_4i;

    local_4i = (S_0046A8F9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A438FC & 1)) {
        D_00A438FC |= 1;
        D_00A3473C = (S_00660E0B_8 *)func_00660AC0(0);
    }
    D_007E3830 = func_00688905(2, D_00A43900);
    local_8a = (local_4i->f02 << 12) / 10;
    D_00A3473C->f26 = local_8a * 0x3000 >> 12;
    D_00A3473C->f22 = D_00A3473C->f26;
    D_00A3473C->f1E = D_00A3473C->f22;
    D_007E383A = local_8a << 12 >> 12;
    func_00661945((S_005D2B8F_C *)(D_00A437DC * 64 + (int)D_00BD24E0), D_007E3840, D_00A3473C);
    func_00662E50((S_005D2B8F_C *)D_00A3473C, (P_00A97BB4 *)((int)D_00A3473C + 30));
    func_00663133((S_00663133_8 *)D_00A3473C);
    func_006631C7(D_00A3473C);
    func_00662E1F(0, 0, 0);
    D_00A437D8 = (S_00441CD3_m80 *)func_005D1B14((S_005D1B14_8 *)&D_007E3830, D_00BD27D8 + 112, 12, (S_0044246C_m50 *)D_00A437D8);
    if (!D_00DB2454) {
        local_4i->f02++;
        if (local_4i->f02 >= 10) {
            local_4i->f00 = 0xffff;
        }
    }
}

/* @draft 0x0046AA70 ff7 func_0046AA70 */
void func_0046AA70(void)
{
    int local_10i;
    S_0046AA70_mC *local_Cd;
    int local_8e;
    S_00441CD3_m80 *local_4i;

    local_Cd = (S_0046AA70_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A437D4 & 1)) {
        D_00A437D4 |= 1;
        D_00A43840 = (P_00A9D7E0 *)func_00660AC0(0);
    }
    local_8e = local_Cd->f02;
    if (local_8e < 3) {
        local_10i = (local_8e << 12) / 3;
        D_00A43840->f00 = local_Cd->f04;
        D_00A43840->f02 = local_Cd->f06;
        D_00A43840->f04 = local_Cd->f08;
        D_00A43840->f08 = local_Cd->f04 + ((local_Cd->f0C - local_Cd->f04) * local_10i >> 12);
        D_00A43840->f0A = local_Cd->f06 + ((local_Cd->f0E - local_Cd->f06) * local_10i >> 12);
        D_00A43840->f0C = local_Cd->f08 + ((local_Cd->f10 - local_Cd->f08) * local_10i >> 12);
    } else {
        local_8e -= 3;
        if (local_8e < 3) {
            local_10i = 0x1000 - (local_8e << 12) / 3;
            D_00A43840->f00 = local_Cd->f04 + ((local_Cd->f0C - local_Cd->f04) * local_10i >> 12);
            D_00A43840->f02 = local_Cd->f06 + ((local_Cd->f0E - local_Cd->f06) * local_10i >> 12);
            D_00A43840->f04 = local_Cd->f08 + ((local_Cd->f10 - local_Cd->f08) * local_10i >> 12);
            D_00A43840->f08 = local_Cd->f0C;
            D_00A43840->f0A = local_Cd->f0E;
            D_00A43840->f0C = local_Cd->f10;
        } else {
            local_Cd->f00 = 0xffff;
            return;
        }
    }
    local_4i = D_00A437D8;
    func_00663133((S_00663133_8 *)D_00A43848);
    func_006631C7((S_00660E0B_8 *)D_00A43848);
    func_00666D40();
    D_00A43840->f30 = func_006678B3(D_00A43840, (P_00A488B4 *)((int)D_00A43840 + 8), (P_00A488B4 *)((int)D_00A43840 + 8), (int)D_00A43840 + 52, (int *)((int)D_00A43840 + 56));
    if (!(D_00A43840->f38 & 0x60000)) {
        local_4i->f00 = 0x3000000;
        local_4i->f04 = 0x40ffffff;
        func_00669EEE((S_00669EEE_m64 *)local_4i);
    }
    if (!D_00DB2454) {
        local_Cd->f02++;
    }
}

/* @draft 0x0046AD2D ff7 func_0046AD2D */
int func_0046AD2D(S_0046AD2D_8 *arg0)
{
    s16 local_10i;
    s16 local_Cd;
    int local_8e;
    int local_4i;

    if (!D_00A34744) {
        while (!(D_00A437D0 & 1 << D_00A34748)) {
            D_00A34748++;
        }
        func_005D2D70(D_00A34748, D_00BD2828[D_00A34748].f2B, (P_00BADF18 *)(int)&local_10i);
        arg0->f00 = local_10i + rand() % 0x7d0 + (-1000);
        arg0->f02 = 0;
        arg0->f04 = local_Cd + rand() % 0x7d0 + (-1000);
        D_00A33590 = 0;
        D_00A34744++;
    }
    if (!D_00A33590) {
        D_00A34720 = D_00A34748;
        D_00A34748++;
        if (D_00A437D0 < 1 << D_00A34748) {
            D_00A34748 = -1;
        } else {
            while (!(D_00A437D0 & 1 << D_00A34748)) {
                D_00A34748++;
            }
        }
        func_005D2D70(D_00A34720, D_00BD2828[D_00A34720].f2B, (P_00BADF18 *)(int)&local_10i);
        D_00A437B0 = local_10i - arg0->f00;
        D_00A437B4 = 0;
        D_00A437B8 = local_Cd - arg0->f04;
        D_00A34740 = func_006631F6(func_00663370((P_00A21A58 *)&D_00A437B0, (P_00A21A58 *)&D_00A437B0)) / D_00A437E4;
        D_00A33590 = D_00A438F4;
    }
    if (D_00A33590 > D_00A437E0) {
        arg0->f00 += D_00A437B0 * D_00A34740 >> 12;
        arg0->f04 += D_00A437B8 * D_00A34740 >> 12;
    } else if (D_00A34748 != -1) {
        func_005D2D70(D_00A34748, D_00BD2828[D_00A34748].f2B, (P_00BADF18 *)(int)&local_10i);
        D_00A437E8 = local_10i - arg0->f00;
        D_00A437EC = 0;
        D_00A437F0 = local_Cd - arg0->f04;
        D_00A43868 = func_006631F6(func_00663370((P_00A21A58 *)&D_00A437E8, (P_00A21A58 *)&D_00A437E8)) / D_00A437E0;
        local_4i = (D_00A33590 << 12) / D_00A437E0;
        local_4i = func_00469792(local_4i, 304);
        local_8e = 0x1000 - local_4i;
        arg0->f00 += (D_00A437B0 * local_4i + D_00A437E8 * local_8e >> 12) * (D_00A34740 * local_4i + D_00A43868 * local_8e >> 12) >> 12;
        arg0->f04 += (D_00A437B8 * local_4i + D_00A437F0 * local_8e >> 12) * (D_00A34740 * local_4i + D_00A43868 * local_8e >> 12) >> 12;
    } else {
        arg0->f00 += D_00A437B0 * D_00A34740 >> 12;
        arg0->f04 += D_00A437B8 * D_00A34740 >> 12;
        D_00A33590++;
    }
    D_00A33590--;
    return 0;
}

/* @draft 0x0046B0E5 ff7 func_0046B0E5 */
void func_0046B0E5(void)
{
    int local_20k;
    int local_1Cl;
    int local_18g;
    S_0046B0E5_m14 *local_14e;
    int local_10c;
    int local_Ch;
    S_0046B0E5_m8 *local_8g;
    int local_4i;

    local_8g = (S_0046B0E5_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (!(D_00A438F8 & 1)) {
        D_00A438F8 |= 1;
        D_00A4383C = (P_00A4383C *)func_00660AC0(0);
    }
    if (D_00DB2454) {
        return;
    }
    for (local_10c = 0; local_10c < 4; local_10c++) {
        local_14e = (S_0046B0E5_m14 *)(func_005BEBC0((int)func_0046B37D) * 32 + (int)&D_00BECDC8[0].f00);
        D_00A4383C->f00 = D_00A43830;
        D_00A4383C->f02 = D_00A43832;
        D_00A4383C->f04 = D_00A43834;
        if (local_8g->f02) {
            local_18g = (local_10c << 12) / 4;
            D_00A4383C->f00 = D_00A437A0 * local_18g + D_00A4383C->f00 * (0x1000 - local_18g) >> 12;
            D_00A4383C->f02 = D_00A437A2 * local_18g + D_00A4383C->f02 * (0x1000 - local_18g) >> 12;
            D_00A4383C->f04 = D_00A437A4 * local_18g + D_00A4383C->f04 * (0x1000 - local_18g) >> 12;
        }
        local_14e->f04 = D_00A4383C->f00;
        local_14e->f06 = D_00A4383C->f02;
        local_14e->f08 = D_00A4383C->f04;
        if (0) {
            local_1Cl = 150;
        } else {
            local_1Cl = rand() % 100 + 50;
        }
        local_Ch = local_1Cl;
        local_4i = rand() & 0xfff;
        local_14e->f0C = local_Ch * func_00661FF8(local_4i) >> 12;
        local_14e->f0E = 0;
        local_14e->f10 = local_Ch * func_00661FBD(local_4i) >> 12;
        if (0) {
            local_20k = 0x1000;
        } else {
            local_20k = rand() % 0x800 + 0x800;
        }
        local_14e->f14 = local_20k;
    }
    D_00A437A0 = local_14e->f04;
    D_00A437A2 = local_14e->f06;
    D_00A437A4 = local_14e->f08;
    local_8g->f02++;
    if (local_8g->f02 >= 35) {
        local_8g->f00 = 0xffff;
    }
}

/* @draft 0x0046B37D ff7 func_0046B37D */
void func_0046B37D(void)
{
    S_0046B37D_m4 *local_4i;

    local_4i = (S_0046B37D_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_007E38A0 = func_00688985(5, D_00A43900);
    D_007E38A4 = func_00688945(5, D_00A43900);
    func_005D2AB4((P_009E5084 *)((int)local_4i + 4), local_4i->f14, 0);
    D_007E38AC = local_4i->f02;
    D_00A437C0 = func_005D1F6B((S_005D1F6B_8 *)&D_007E38A0, D_00BD27D8 + 112, 12, D_00A437C0);
    if (!D_00DB2454) {
        if (D_007E38A0 && (++local_4i->f02) >= D_007E38A0->f00->f04) {
            local_4i->f00 = 0xffff;
        } else {
            local_4i->f04 += local_4i->f0C;
            local_4i->f06 += local_4i->f0E;
            local_4i->f08 += local_4i->f10;
            local_4i->f0C = local_4i->f0C * 0xa00 >> 12;
            local_4i->f0E = (local_4i->f0E * 0xa00 >> 12) - 10;
            local_4i->f10 = local_4i->f10 * 0xa00 >> 12;
        }
    }
}

/* @draft 0x0046B4E1 ff7 func_0046B4E1 */
void func_0046B4E1(void)
{
    S_0046B4E1_m4 *local_4i;

    local_4i = (S_0046B4E1_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00DB2454) {
    } else {
        if (!local_4i->f02) {
            func_005BFAB7(4);
        }
        if (local_4i->f02 == 4) {
            D_00BF757C = 0;
        }
        if (local_4i->f02 == 5) {
            func_005BFBAC(5);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x0046B563 ff7 func_0046B563 */
void func_0046B563(void)
{
    S_0046B563_m4 *local_4i;

    local_4i = (S_0046B563_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f02 ^= 1;
    if (D_00BF756C <= 1) {
        local_4i->f00 = 0xffff;
        D_00BEC99C = 0;
    }
}

/* @draft 0x0046B5AA ff7 func_0046B5AA */
void func_0046B5AA(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        for (local_8 = 0; local_8 < 10; local_8++) {
            if (D_00BF7518[local_8] == local_4i) {
                D_00A437F8[local_Cb].f00 = local_4i;
                D_00A437F8[local_Cb].f02 = local_8;
                local_Cb++;
            }
        }
    }
}
