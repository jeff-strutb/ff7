#include "game.h"

/* @draft 0x004B6220 ff7 func_004B6220 */
void func_004B6220(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00AEA0B0) {
        local_E4o = 12;
        local_4i = (S_00428FFC_mC *)D_00821560;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("summon/hardeath", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00AEA0B0, local_18e);
        func_0073F54D(D_007FFD10);
    }
}

/* @draft 0x004B62C1 ff7 func_004B62C1 */
int func_004B62C1(int arg0, int arg1)
{
    func_004B6220();
    func_004B62DD(arg0, arg1);
    return 0;
}

/* @draft 0x004B62DD ff7 func_004B62DD */
void func_004B62DD(int arg0, int arg1)
{
    func_005BEBC0((int)func_004B6314);
    D_00AE3924 = (S_004BD431_mC *)D_007FFD28;
    D_00AE9C08 = arg0;
    D_00AEA030 = arg1;
    D_00AE9BE0 = 0;
}

/* @draft 0x004B6314 ff7 func_004B6314 */
void func_004B6314(void)
{
    S_004B6314_m2C *local_2C;
    s16 *local_28h;
    int local_24f;
    int local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    s16 local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_2C = (S_004B6314_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_2C->f00 = 0xffff;
    local_2C = (S_004B6314_m2C *)(func_005BEBC0((int)func_004B7584) * 32 + (int)&D_00BECDC8[0].f00);
    func_005BFE39(D_00AE9C08, (S_005BFE39_C *)((int)local_2C + 4));
    func_00662598((P_009E5084 *)D_00AEA0F8, (S_005D2B8F_C *)D_00AEA070);
    local_8h = 0xe00;
    local_Cj = local_8h;
    local_10a = local_Cj;
    func_00662E50((S_005D2B8F_C *)D_00AEA070, (P_00A97BB4 *)(int)&local_10a);
    D_00AEA082 = 0;
    D_00AEA086 = -0x681;
    D_00AEA08A = 0;
    if (local_2C->f08 < D_00BD2828[D_00AEA030].f16A) {
        D_00AEA0D2 = local_2C->f08 + 0x157c;
    } else {
        D_00AEA0FA = 0x800;
        D_00AEA0D2 = local_2C->f08 - 0x157c;
    }
    func_00662598((P_009E5084 *)D_00AEA0F8, (S_005D2B8F_C *)D_00AEA0B8);
    local_1Ch[0] = 0;
    local_1Ch[1] = 100;
    local_18b = 0;
    func_00662598((P_009E5084 *)(int)local_1Ch, (S_005D2B8F_C *)D_00AEA0D8);
    local_28h = (s16 *)D_007FFDBE;
    for (local_20g = 0; local_20g < 15; local_20g++) {
        local_14p = *local_28h;
        local_28h++;
        D_00AE32F0[local_20g].f00 = 0;
        for (local_24f = 0; local_24f < 15; local_24f++) {
            *(s16 *)((char *)D_00AE32F0 + local_24f * 32 + ((local_24f + local_20g) % 15) * 2 + 2) = local_14p;
        }
    }
    func_004B64D8((int)D_008217E0, (int)D_00AEA0B8, D_00AEA030);
}

/* @draft 0x004B64D8 ff7 func_004B64D8 */
void func_004B64D8(int arg0, int arg1, int arg2)
{
    S_004B64D8_m4 *local_4i;

    local_4i = (S_004B64D8_m4 *)(func_005BEBC0((int)func_004B6518) * 32 + (int)&D_00BECDC8[0].f00);
    local_4i->f0C = arg0;
    local_4i->f10 = arg1;
    local_4i->f14 = arg2;
}

/* @draft 0x004B6518 ff7 func_004B6518 */
void func_004B6518(void)
{
    s16 local_12C;
    int unused_128l[66];
    S_004B6518_m20 *local_20f;
    int unused_1Cc;
    P_009E5084 *local_18e;
    int local_14c;
    int local_10a;
    S_004B6518_mC *local_Ci;
    P_00A21A58 *local_8h;
    int local_4i;

    local_Ci = (S_004B6518_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_18e = (P_009E5084 *)func_00660AC0(0);
    local_20f = (S_004B6518_m20 *)((int)local_18e + 8);
    local_8h = (P_00A21A58 *)((int)local_20f + 8);
    if (!D_00DB2454) {
        if (!local_Ci->f02) {
            D_00AEA042 = 0;
            D_00AE5BB2 = 0;
            D_00AEA04C = 0xffff;
            D_00AE5BBC = 0xffff;
            local_Ci->f02 = 1;
        }
        while (!D_00AEA042 || !D_00AE5BB2) {
            local_12C = *local_Ci->f0C;
            local_Ci->f0C++;
            if (local_12C & 0x40) {
                D_00AEA038 = (P_00AEA038 *)&D_00AEA040;
                D_00AEA03C = (P_00AEA03C *)&D_00AE5BB0;
            } else {
                D_00AEA038 = (P_00AEA038 *)&D_00AE5BB0;
                D_00AEA03C = (P_00AEA03C *)&D_00AEA040;
            }
            D_00AEA038->f00 = local_12C & ~0xc0;
            switch ((u32)D_00AEA038->f00) {
            case 0:
                D_00AEA038->f02 = func_004B745E((int *)((int)local_Ci + 12));
                break;
            case 1:
                D_00AEA038->f10 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AEA038->f12 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AEA038->f14 = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 2:
                D_00AEA038->f02 = func_004B745E((int *)((int)local_Ci + 12));
                D_00AEA038->f20 = (*local_Ci->f0C - D_00AEA038->f10) / D_00AEA038->f02;
                local_Ci->f0C++;
                D_00AEA038->f22 = (*local_Ci->f0C - D_00AEA038->f12) / D_00AEA038->f02;
                local_Ci->f0C++;
                D_00AEA038->f24 = (*local_Ci->f0C - D_00AEA038->f14) / D_00AEA038->f02;
                local_Ci->f0C++;
                break;
            case 3:
                local_18e->f00 = D_00AEA03C->f10 - D_00AEA038->f10;
                local_18e->f02 = D_00AEA03C->f12 - D_00AEA038->f12;
                local_18e->f04 = D_00AEA03C->f14 - D_00AEA038->f14;
                D_00AEA038->f04 = func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04);
                *(Block8 *)((char *)D_00AEA038 + 24) = *(Block8 *)((char *)D_00AEA038 + 16);
                D_00AEA038->f02 = func_004B745E((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AEA038->f20 = (local_18e->f00 - D_00AEA038->f10) / D_00AEA038->f02;
                D_00AEA038->f22 = (local_18e->f02 - D_00AEA038->f12) / D_00AEA038->f02;
                D_00AEA038->f24 = (local_18e->f04 - D_00AEA038->f14) / D_00AEA038->f02;
                switch (D_00AEA03C->f00) {
                case 2:
                    local_20f->f00 = D_00AEA03C->f10 + D_00AEA03C->f20 * D_00AEA038->f02;
                    local_20f->f02 = D_00AEA03C->f12 + D_00AEA03C->f22 * D_00AEA038->f02;
                    local_20f->f04 = D_00AEA03C->f14 + D_00AEA03C->f24 * D_00AEA038->f02;
                    break;
                default:
                    local_20f->f00 = D_00AEA03C->f10;
                    local_20f->f02 = D_00AEA03C->f12;
                    local_20f->f04 = D_00AEA03C->f14;
                }
                local_18e->f00 -= local_20f->f00;
                local_18e->f02 -= local_20f->f02;
                local_18e->f04 -= local_20f->f04;
                D_00AEA038->f08 = (func_006631F6(local_18e->f00 * local_18e->f00 + local_18e->f02 * local_18e->f02 + local_18e->f04 * local_18e->f04) - D_00AEA038->f04) / D_00AEA038->f02;
                break;
            case 4:
                D_00AEA038->f02 = func_004B745E((int *)((int)local_Ci + 12));
                local_18e->f00 = *local_Ci->f0C - D_00AEA038->f10;
                local_Ci->f0C++;
                local_18e->f02 = *local_Ci->f0C - D_00AEA038->f12;
                local_Ci->f0C++;
                local_18e->f04 = *local_Ci->f0C - D_00AEA038->f14;
                local_Ci->f0C++;
                D_00AEA038->f18 = (local_18e->f00 - D_00AEA038->f20 * D_00AEA038->f02) * 2 / (D_00AEA038->f02 * D_00AEA038->f02);
                D_00AEA038->f1A = (local_18e->f02 - D_00AEA038->f22 * D_00AEA038->f02) * 2 / (D_00AEA038->f02 * D_00AEA038->f02);
                D_00AEA038->f1C = (local_18e->f04 - D_00AEA038->f24 * D_00AEA038->f02) * 2 / (D_00AEA038->f02 * D_00AEA038->f02);
                break;
            case 5:
                D_00AEA038->f02 = func_004B745E((int *)((int)local_Ci + 12));
                D_00AEA038->f28 = *local_Ci->f0C;
                local_Ci->f0C++;
                D_00AEA038->f04 = 0;
                D_00AEA038->f08 = 0x1000 / D_00AEA038->f02;
                D_00AEA038->f18 = D_00AEA038->f10;
                D_00AEA038->f1A = D_00AEA038->f12;
                D_00AEA038->f1C = D_00AEA038->f14;
                D_00AEA038->f20 = *local_Ci->f0C - D_00AEA038->f10;
                local_Ci->f0C++;
                D_00AEA038->f22 = *local_Ci->f0C - D_00AEA038->f12;
                local_Ci->f0C++;
                D_00AEA038->f24 = *local_Ci->f0C - D_00AEA038->f14;
                local_Ci->f0C++;
                break;
            case 6:
                if (!(D_00AEA038->f0C = *local_Ci->f0C++)) {
                    D_00AEA038->f0C = local_Ci->f14;
                }
                D_00AEA038->f0E = *local_Ci->f0C;
                local_Ci->f0C++;
                break;
            case 7:
                D_00AEA038->f0C = 0xffff;
                break;
            case 9:
                D_00AEA038->f02 = func_004B745E((int *)((int)local_Ci + 12));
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
        D_00AEA038 = (P_00AEA038 *)&D_00AEA040;
        D_00AEA03C = (P_00AEA03C *)&D_00AE5BB0;
        for (local_14c = 0; local_14c < 2; local_14c++) {
            switch ((u32)D_00AEA038->f00) {
            case 0:
                break;
            case 4:
                D_00AEA038->f20 += D_00AEA038->f18;
                D_00AEA038->f22 += D_00AEA038->f1A;
                D_00AEA038->f24 += D_00AEA038->f1C;
            case 2:
                D_00AEA038->f10 += D_00AEA038->f20;
                D_00AEA038->f12 += D_00AEA038->f22;
                D_00AEA038->f14 += D_00AEA038->f24;
                break;
            case 3:
                D_00AEA038->f18 += D_00AEA038->f20;
                D_00AEA038->f1A += D_00AEA038->f22;
                D_00AEA038->f1C += D_00AEA038->f24;
                D_00AEA038->f04 += D_00AEA038->f08;
                local_8h->f00 = D_00AEA03C->f10 - D_00AEA038->f18;
                local_8h->f04 = D_00AEA03C->f12 - D_00AEA038->f1A;
                local_8h->f08 = D_00AEA03C->f14 - D_00AEA038->f1C;
                func_00663433(local_8h, local_18e);
                D_00AEA038->f10 = D_00AEA03C->f10 - (local_18e->f00 * D_00AEA038->f04 >> 12);
                D_00AEA038->f12 = D_00AEA03C->f12 - (local_18e->f02 * D_00AEA038->f04 >> 12);
                D_00AEA038->f14 = D_00AEA03C->f14 - (local_18e->f04 * D_00AEA038->f04 >> 12);
                break;
            case 5:
                D_00AEA038->f04 += D_00AEA038->f08;
                local_4i = D_00AEA038->f04;
                local_4i = func_004B7498(local_4i, D_00AEA038->f28);
                D_00AEA038->f10 = D_00AEA038->f18 + (D_00AEA038->f20 * local_4i >> 12);
                D_00AEA038->f12 = D_00AEA038->f1A + (D_00AEA038->f22 * local_4i >> 12);
                D_00AEA038->f14 = D_00AEA038->f1C + (D_00AEA038->f24 * local_4i >> 12);
            }
            D_00AEA038->f02--;
            D_00AEA038 = (P_00AEA038 *)&D_00AE5BB0;
            D_00AEA03C = (P_00AEA03C *)&D_00AEA040;
        }
    }
    if (local_Ci->f10) {
        if (D_00AEA040 != 9) {
            func_00663133(local_Ci->f10);
            func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            if (D_00AEA04C == -1) {
                func_0066298C((P_009E5084 *)&D_00AEA050, local_8h, (int *)(int)&local_10a);
                D_00BE3808 = local_8h->f00;
                D_00BE380A = local_8h->f04;
                D_00BE380C = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00AEA050, local_8h);
                if (D_00AEA04E != -1) {
                    func_005D2D70(D_00AEA04C, D_00AEA04E, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00AEA04C].f166;
                    local_18e->f02 = D_00BD2828[D_00AEA04C].f168;
                    local_18e->f04 = D_00BD2828[D_00AEA04C].f16A;
                }
                D_00BE3808 = local_8h->f00 + local_18e->f00;
                D_00BE380A = local_8h->f04 + local_18e->f02;
                D_00BE380C = local_8h->f08 + local_18e->f04;
                func_00663133(local_Ci->f10);
                func_006631C7((S_00660E0B_8 *)local_Ci->f10);
            }
        }
        if (D_00AE5BB0 != 9) {
            if (D_00AE5BBC == -1) {
                func_0066298C((P_009E5084 *)&D_00AE5BC0, local_8h, (int *)(int)&local_10a);
                D_00BEC850 = local_8h->f00;
                D_00BEC852 = local_8h->f04;
                D_00BEC854 = local_8h->f08;
            } else {
                func_0066189E((P_009E5084 *)&D_00AE5BC0, local_8h);
                if (D_00AE5BBE != -1) {
                    func_005D2D70(D_00AE5BBC, D_00AE5BBE, (P_00BADF18 *)local_18e);
                } else {
                    local_18e->f00 = D_00BD2828[D_00AE5BBC].f166;
                    local_18e->f02 = D_00BD2828[D_00AE5BBC].f168;
                    local_18e->f04 = D_00BD2828[D_00AE5BBC].f16A;
                }
                D_00BEC850 = local_8h->f00 + local_18e->f00;
                D_00BEC852 = local_8h->f04 + local_18e->f02;
                D_00BEC854 = local_8h->f08 + local_18e->f04;
            }
        }
    } else {
        if (D_00AEA040 != 9) {
            *(int *)&D_00BE3808 = D_00AEA050;
            *(int *)&D_00BE380C = D_00AEA054;
        }
        if (D_00AE5BB0 != 9) {
            *(int *)&D_00BEC850 = D_00AE5BC0;
            *(int *)&D_00BEC854 = D_00AE5BC4;
        }
    }
}

/* @draft 0x004B745E ff7 func_004B745E */
s16 func_004B745E(int *arg0)
{
    int local_4i;

    local_4i = *(s16 *)*arg0;
    *arg0 += 2;
    if (local_4i < 0) {
        local_4i = D_00AE390E[-local_4i];
    }
    return local_4i;
}

/* @draft 0x004B7498 ff7 func_004B7498 */
int func_004B7498(int arg0, int arg1)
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

/* @draft 0x004B7584 ff7 func_004B7584 */
void func_004B7584(void)
{
    S_004B7584_m8 *local_8a;
    int local_4i;

    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00AEA0B8, (S_00660E0B_8 *)D_00AE34F0);
    func_00661945((S_005D2B8F_C *)D_00AE34F0, D_00AEA070, (S_00660E0B_8 *)D_00AEA090);
    if (D_00DB2454) {
    } else {
        local_8a = (S_004B7584_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        local_4i = local_8a->f02;
        if (local_4i < 5) {
            if (!local_4i) {
                func_005BEBC0((int)func_004B78D9);
            }
        } else {
            local_4i -= 5;
            if (local_4i < 40) {
                if (!local_4i) {
                    func_005BEBC0((int)func_004B7A07);
                    func_005BEBC0((int)func_004B800D);
                    func_005BFF63(34, 64, 0);
                }
            } else {
                local_4i -= 40;
                if (local_4i < 10) {
                } else {
                    local_4i -= 10;
                    if (local_4i < 60) {
                        if (!local_4i) {
                            func_005BEBC0((int)func_004B88C0);
                        }
                    } else {
                        local_4i -= 60;
                        if (local_4i < 60) {
                            if (!local_4i) {
                                func_005BEBC0((int)func_004B98EF);
                            }
                        } else {
                            local_4i -= 60;
                            if (local_4i < 30) {
                                if (!local_4i) {
                                    func_005BEBC0((int)func_004BA831);
                                }
                                if (local_4i == 3) {
                                    func_005BFF63(34, 64, 1);
                                }
                            } else {
                                local_4i -= 30;
                                if (local_4i < 30) {
                                    if (!local_4i) {
                                        D_00AE3928 = 0;
                                        func_005BEBC0((int)func_004BB04F);
                                        func_005BEBC0((int)func_004BB9CC);
                                        func_005BEBC0((int)func_004BC22D);
                                    }
                                } else {
                                    local_4i -= 30;
                                    if (local_4i < 48) {
                                        if (local_4i == 41) {
                                            func_005BFF63(34, 64, 2);
                                            func_0073BF7B(660, 0);
                                            func_0073BF7B(661, 0);
                                            func_0073BF7B(662, 0);
                                        }
                                    } else {
                                        local_4i -= 48;
                                        if (local_4i < 62) {
                                        } else {
                                            local_4i -= 62;
                                            if (local_4i < 30) {
                                                if (!local_4i) {
                                                    func_005BEBC0((int)func_004BC91D);
                                                    func_005BEBC0((int)func_004BCB95);
                                                }
                                                if (local_4i == 3) {
                                                    func_005BFF63(34, 64, 3);
                                                    func_0073BF7B(663, 1);
                                                    func_0073BF7B(664, 1);
                                                    func_0073BF7B(665, 1);
                                                }
                                            } else {
                                                local_4i -= 30;
                                                if (local_4i < 999) {
                                                    if (!local_4i) {
                                                        func_005BEBC0((int)func_004BD38F);
                                                        func_005BEBC0((int)func_004BDDC8);
                                                        func_005BEBC0((int)func_004BE77C);
                                                    }
                                                    if (local_4i == 68) {
                                                        func_005BEBC0((int)func_004B7951);
                                                        local_8a->f00 = 0xffff;
                                                        func_0073BF7B(666, 2);
                                                        func_0073BF7B(667, 2);
                                                        func_0073BF7B(668, 2);
                                                        func_0073BF7B(669, 3);
                                                        func_0073BF7B(670, 3);
                                                        func_0073BF7B(671, 3);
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
        local_8a->f02++;
    }
}

/* @draft 0x004B78D9 ff7 func_004B78D9 */
void func_004B78D9(void)
{
    S_004B78D9_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_4i = (S_004B78D9_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_4i->f02) {
            *(int *)&D_00BF7578 = D_00AEA100;
        }
        D_00BF757C = local_4i->f02 * 384;
        if (local_4i->f02 >= 7) {
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004B7951 ff7 func_004B7951 */
void func_004B7951(void)
{
    S_004B7951_m4 *local_4i;

    func_00661945((S_005D2B8F_C *)D_00BEE1E0, D_00AEA0B8, (S_00660E0B_8 *)D_00AE34F0);
    func_00661945((S_005D2B8F_C *)D_00AE34F0, D_00AEA070, (S_00660E0B_8 *)D_00AEA090);
    if (D_00DB2454) {
    } else {
        local_4i = (S_004B7951_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        D_00BF757C = 0xc00 - local_4i->f02 * 384;
        if (local_4i->f02 >= 7) {
            D_00BF757A = 0;
            D_00BF7579 = D_00BF757A;
            D_00BF7578 = D_00BF7579;
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004B7A07 ff7 func_004B7A07 */
void func_004B7A07(void)
{
    S_004B7A07_m14 *local_14i;
    S_004B7A07_m10 *local_10e;
    int unused_Cl[2];
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14i = (S_004B7A07_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        for (local_4i = 0; local_4i < 4; local_4i++) {
            if (local_14i->f02 == D_00821990[local_4i]) {
                local_10e = (S_004B7A07_m10 *)(func_005BEBC0((int)func_004B7B17) * 32 + (int)&D_00BECDC8[0].f00);
                local_10e->f14 = rand() % 2;
                local_10e->f16 = local_10e->f14 ^ 1;
                local_10e->f18 = rand() % 8;
                local_10e->f1A = rand() % 4 * 0x400;
                local_10e->f1C = local_4i;
            }
        }
        if (local_14i->f02 >= D_0082199C) {
            local_14i->f00 = 0xffff;
        }
        local_14i->f02++;
    }
}

/* @draft 0x004B7B17 ff7 func_004B7B17 */
void func_004B7B17(void)
{
    int local_8Ck[4];
    int local_7Cm[1];
    int local_78i[2];
    int unused_70o;
    S_004B7B17_m6C *local_6Ck;
    s16 local_68h[2];
    s16 local_64e;
    int local_60e;
    int local_5Ci;
    int local_58c;
    int unused_54o;
    int local_50d;
    int local_4Cg;
    int unused_48m;
    s16 local_44b[2];
    s16 local_40c;
    int local_3Cc[4];
    int local_2Cd[2];
    int local_24a[2];
    int local_1Ca;
    int local_18n;
    int local_14o;
    int local_10l;
    int unused_Co;
    u8 local_8i;
    S_005D1B14_8 *local_4i;

    local_6Ck = (S_004B7B17_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ca = local_6Ck->f1C;
    local_44b[0] = 0;
    local_44b[1] = D_00821960[local_1Ca].f00;
    local_40c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_44b, (S_00663133_8 *)(int)local_8Ck);
    local_68h[0] = 0;
    local_68h[1] = 0xff38;
    local_64e = 0xf5d8;
    func_006616C7((S_005D2B8F_C *)(int)local_8Ck, (P_009E5084 *)(int)local_68h, (S_006616C7_10 *)(int)(char *)((char *)local_7Cm + 2));
    func_00661945((S_005D2B8F_C *)D_00AE34F0, D_00AEA0D8, (S_00660E0B_8 *)(int)local_3Cc);
    func_00661945((S_005D2B8F_C *)(int)local_3Cc, (char *)(int)local_8Ck, (S_00660E0B_8 *)(int)local_8Ck);
    D_0082198C = (local_6Ck->f02 + local_6Ck->f18) % 8;
    if (local_6Ck->f02 < 8) {
        local_8i = local_6Ck->f02 * 10;
    } else if (local_6Ck->f02 >= D_00821970[local_1Ca] - 8) {
        local_8i = 80 - (local_6Ck->f02 - (D_00821970[local_1Ca] - 8)) * 10;
    } else {
        local_8i = 80;
    }
    D_0082198A = local_8i;
    D_00821989 = D_0082198A;
    D_00821988 = D_00821989;
    local_4Cg = 0x1c20;
    local_10l = local_4Cg;
    local_14o = local_10l;
    local_18n = local_14o;
    local_44b[0] = 0;
    local_44b[1] = local_6Ck->f14 * 0x800;
    local_40c = 0;
    func_00662598((P_009E5084 *)(int)local_44b, (S_005D2B8F_C *)(int)local_8Ck);
    func_00662E50((S_005D2B8F_C *)(int)local_8Ck, (P_00A97BB4 *)(int)&local_18n);
    func_00663133((S_00663133_8 *)(int)local_8Ck);
    func_00663370((P_00A21A58 *)(int)(char *)((char *)local_7Cm + 2), (P_00A21A58 *)(int)&local_60e);
    local_4Cg = -(local_4Cg >> 3);
    *(int *)((char *)local_2Cd + 2) = *(int *)((char *)local_7Cm + 2) + (local_4Cg * local_60e >> 12);
    *(int *)((char *)local_2Cd + 6) = *(int *)((char *)local_78i + 2) + (local_4Cg * local_5Ci >> 12);
    *(int *)((char *)local_24a + 2) = *(int *)((char *)local_78i + 6) + (local_4Cg * local_58c >> 12);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cc);
    D_00821980 = func_00688985(4, D_00AEA0B0);
    D_00821984 = func_00688945(4, D_00AEA0B0);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00821980, D_00BD27D8 + 112, 12, D_00BEC990);
    D_0082198C = (D_0082198C + 4) % 8;
    local_44b[1] = local_6Ck->f16 * 0x800;
    func_00662598((P_009E5084 *)(int)local_44b, (S_005D2B8F_C *)(int)local_8Ck);
    func_00662E50((S_005D2B8F_C *)(int)local_8Ck, (P_00A97BB4 *)(int)&local_18n);
    func_00663133((S_00663133_8 *)(int)local_8Ck);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00821980, D_00BD27D8 + 112, 12, D_00BEC990);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(10, D_00AEA0B0);
    local_4i->f04 = 136;
    local_4i->f08 = 0;
    local_4i->f0A = 0x1000 - local_8i * 32;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    local_4Cg = func_00661FF8(local_6Ck->f1A);
    if (local_4Cg < 0) {
        local_4Cg = -local_4Cg;
    }
    local_4Cg += 768;
    if (local_4Cg > 0x1000) {
        local_4Cg = 0x1000;
    }
    local_50d = 0x1000 - local_4i->f0A;
    local_4i->f0A = 0x1000 - (local_4Cg * local_50d >> 12);
    if (local_4i->f0A < 0) {
        local_4i->f0A = 0;
    }
    if (local_4i->f0A > 0x1000) {
        local_4i->f0A = 0x1000;
    }
    local_4Cg = 0x2000;
    D_00AEA118 = local_4Cg;
    D_00AEA110 = D_00AEA118;
    D_00AEA108 = D_00AEA110;
    func_00663133((S_00663133_8 *)&D_00AEA108);
    *(int *)((char *)local_2Cd + 2) = *(int *)((char *)local_2Cd + 2);
    *(int *)((char *)local_2Cd + 6) -= 50;
    func_006631C7((S_00660E0B_8 *)(int)local_3Cc);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00AE9BE0 < 0) {
        local_6Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (!D_0082198C) {
            local_6Ck->f16 = rand() % 2;
        }
        if (D_0082198C == 4) {
            local_6Ck->f14 = rand() % 2;
        }
        local_6Ck->f1A += D_00821950[local_1Ca].f00;
        local_6Ck->f02++;
    }
}

/* @draft 0x004B800D ff7 func_004B800D */
void func_004B800D(void)
{
    S_004B800D_m14 *local_14i;
    S_004B800D_m10 *local_10e;
    int unused_Cl[2];
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14i = (S_004B800D_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        for (local_4i = 0; local_4i < 2; local_4i++) {
            if (local_14i->f02 == D_008219B0[local_4i]) {
                local_10e = (S_004B800D_m10 *)(func_005BEBC0((int)func_004B8112) * 32 + (int)&D_00BECDC8[0].f00);
                local_10e->f0E = 0;
                local_10e->f1C = local_4i;
                D_00AE3930[local_4i].f08 = 0;
                D_00AE3930[local_4i].f04 = 0;
                D_00AE3930[local_4i].f00 = 0;
                D_00AE3930[local_4i].f0C = 44;
            }
        }
        if (local_14i->f02 >= D_008219B4) {
            local_14i->f00 = 0xffff;
        }
        local_14i->f02++;
    }
}

/* @draft 0x004B8112 ff7 func_004B8112 */
void func_004B8112(void)
{
    S_004B8112_m2C *local_2C;
    int local_28i;
    int *local_24f;
    int unused_20p[2];
    int local_18e;
    int local_14c;
    int local_10a;
    S_004B8112_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_2C = (S_004B8112_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = local_2C->f1C;
    local_Ci = (S_004B8112_mC *)func_00660AC0(0);
    local_24f = (int *)(local_4i * 276 + (int)&D_00AE3930[0].f00);
    local_14c = local_4i * 512 + (int)D_00AE5BE0;
    local_Ci->fC8 = 0;
    local_Ci->fCA = D_008219A0[local_4i] + local_2C->f0E;
    local_Ci->fCC = 0;
    func_0066239E((P_00B3F1F0 *)((int)local_Ci + 200), (S_00663133_8 *)((int)local_Ci + 208));
    if (!D_00DB2454) {
        local_Ci->f28 = 0;
        local_Ci->f2A = 0;
        local_Ci->f2C = 0xf448;
        func_006617FF((S_005D2B8F_C *)((int)local_Ci + 208), (P_009E5084 *)((int)local_Ci + 40), (P_00BADF18 *)(local_14c + *local_24f * 8));
        func_004B87FF(local_24f, local_14c + *local_24f * 8);
    }
    if (!local_2C->f02) {
        local_2C->f02++;
    } else {
        func_00663133((S_00663133_8 *)D_00AE34F0);
        func_006631C7((S_00660E0B_8 *)D_00AE34F0);
        func_00666D40();
        local_Ci->fA8 = D_008219A8;
        local_Ci->fB0 = D_00AEA128;
        local_Ci->fAC = D_00AEA128;
        local_Ci->fB8 = D_00AEA130;
        local_Ci->fC0 = D_00AEA12C;
        local_Ci->fBC = D_00AEA12C;
        local_8h = local_24f[1];
        local_28i = local_24f[2] - 1;
        *(Block8 *)((char *)local_Ci + 72) = *(Block8 *)local_24f[local_8h + 5];
        local_Ci->f50 = local_Ci->f48;
        local_Ci->f52 = local_Ci->f4A - 1000;
        local_Ci->f54 = local_Ci->f4C;
        func_004B873D(local_Ci, (P_00A9D7E0 *)((int)local_Ci + 72), (P_00A488B4 *)((int)local_Ci + 80), (P_00A488B4 *)((int)local_Ci + 72));
        for (local_18e = 1; local_18e <= local_28i; local_8h++, local_18e++) {
            if (local_8h >= local_24f[3]) {
                local_8h = 0;
            }
            local_10a = local_8h + 1;
            if (local_10a >= local_24f[3]) {
                local_10a = 0;
            }
            local_Ci->f88 = local_Ci->f68;
            local_Ci->f8C = local_Ci->f6C;
            local_Ci->f15C = local_Ci->f13C;
            local_Ci->f160 = local_Ci->f140;
            local_Ci->f16C = local_Ci->f14C;
            local_Ci->f170 = local_Ci->f150;
            local_Ci->f20 = local_Ci->f1C;
            local_Ci->fB4 = local_Ci->fB0;
            local_Ci->fC4 = local_Ci->fC0;
            *(Block8 *)((char *)local_Ci + 72) = *(Block8 *)local_24f[local_10a + 5];
            local_Ci->f50 = local_Ci->f48;
            local_Ci->f52 = local_Ci->f4A - 1000;
            local_Ci->f54 = local_Ci->f4C;
            func_004B873D(local_Ci, (P_00A9D7E0 *)((int)local_Ci + 72), (P_00A488B4 *)((int)local_Ci + 80), (P_00A488B4 *)((int)local_Ci + 72));
            func_004B8551(local_Ci, local_18e, local_28i);
        }
        if (local_2C->f02 >= 60) {
            local_2C->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            if (local_2C->f02 >= 40) {
                for (local_8h = 0; local_8h < 2; local_8h++) {
                    local_24f[1]++;
                    if (local_24f[1] >= local_24f[3]) {
                        local_24f[1] = 0;
                    }
                    local_24f[2]--;
                    if (local_24f[2] <= 2) {
                        local_2C->f00 = 0xffff;
                        break;
                    }
                }
            }
            local_2C->f0E += 80;
            local_2C->f02++;
        }
    }
}

/* @draft 0x004B8551 ff7 func_004B8551 */
void func_004B8551(S_004B8112_mC *arg0, int arg1, int arg2)
{
    int local_24k;
    int unused_20c;
    int local_1Cj;
    S_004B8551_m18 *local_18e;
    S_004B8551_m14 *local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_1Cj = 0x1000 / arg2 * arg1;
    local_18e = (S_004B8551_m18 *)((int)arg0 + 168);
    func_00662E1F(local_18e->f00, local_18e->f01, local_18e->f02);
    func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 172), local_1Cj, (P_00A76A28 *)((int)arg0 + 176));
    local_8h = arg0->fB0;
    local_10 = arg0->fB4;
    local_18e = (S_004B8551_m18 *)((int)arg0 + 184);
    func_00662E1F(local_18e->f00, local_18e->f01, local_18e->f02);
    func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 188), local_1Cj, (P_00A76A28 *)((int)arg0 + 192));
    local_4i = arg0->fC0;
    local_Ci = arg0->fC4;
    local_14b = (S_004B8551_m14 *)func_00666D07();
    local_24k = arg0->f1C + arg0->f20 >> 1 >> 2;
    if (local_24k > 0) {
        local_14b->f08 = arg0->f68;
        local_14b->f10 = arg0->f6C;
        local_14b->f18 = arg0->f88;
        local_14b->f20 = arg0->f8C;
        local_14b->f04 = local_8h;
        local_14b->f0C = local_4i;
        local_14b->f14 = local_10;
        local_14b->f1C = local_Ci;
        local_14b->f00 = local_14b->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_14b + 7) = 58;
        func_00666A17(arg0->f13C, arg0->f14C, arg0->f140, arg0->f150, arg0->f15C, arg0->f16C, arg0->f160, arg0->f170);
        func_00669EEE((S_00669EEE_m64 *)local_14b);
    }
    D_00BEC990 = (S_0044246C_m50 *)local_14b;
}

/* @draft 0x004B873D ff7 func_004B873D */
void func_004B873D(S_004B8112_mC *arg0, P_00A9D7E0 *arg1, P_00A488B4 *arg2, P_00A488B4 *arg3)
{
    int local_Cb;
    int local_8;
    S_005BA91C_m1C *local_4i;

    arg0->f1C = func_006678E1(arg1, arg2, arg3, (int *)((int)arg0 + 104), (int *)((int)arg0 + 108), (int *)((int)arg0 + 112), (int)&local_8, (int *)(int)&local_Cb);
    local_4i = func_00666A75(0);
    arg0->f13C = local_4i->f08;
    arg0->f14C = local_4i->f0C;
    local_4i = func_00666A75(1);
    arg0->f140 = local_4i->f08;
    arg0->f150 = local_4i->f0C;
    local_4i = func_00666A75(2);
    arg0->f144 = local_4i->f08;
    arg0->f154 = local_4i->f0C;
}

/* @draft 0x004B87FF ff7 func_004B87FF */
void func_004B87FF(int *arg0, int arg1)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    arg0[4] = *arg0;
    local_4i = arg0[4];
    local_8e = arg0[1];
    local_Cd = arg0[2];
    local_10i = arg0[3];
    arg0[local_4i + 5] = arg1;
    local_4i++;
    local_Cd++;
    if (local_4i >= local_10i) {
        local_4i = 0;
    }
    if (local_Cd >= local_10i) {
        local_Cd = local_10i;
    }
    if (local_4i == local_8e) {
        local_8e++;
        local_Cd--;
        if (local_8e >= local_10i) {
            local_8e = 0;
        }
    }
    *arg0 = local_4i;
    arg0[1] = local_8e;
    arg0[2] = local_Cd;
    arg0[3] = local_10i;
}

/* @draft 0x004B88C0 ff7 func_004B88C0 */
void func_004B88C0(void)
{
    S_004B88C0_m14 *local_14i;
    S_004B88C0_m10 *local_10e;
    int unused_Cl[2];
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14i = (S_004B88C0_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_14i->f02 == 6) {
            local_10e = (S_004B88C0_m10 *)(func_005BEBC0((int)func_004B8EF9) * 32 + (int)&D_00BECDC8[0].f00);
            local_10e->f0C = 0;
            local_10e->f12 = 250;
            local_10e->f0E = 0;
            local_10e->f10 = 76;
            local_10e->f18 = 0;
            local_10e->f14 = 0;
            local_10e->f16 = 120;
            local_10e->f1A = 157;
            local_10e = (S_004B88C0_m10 *)(func_005BEBC0((int)func_004B8A05) * 32 + (int)&D_00BECDC8[0].f00);
            local_10e->f08 = 0;
            local_10e->f04 = 0;
            local_10e->f06 = 0xff92;
            local_10e->f0E = 190;
            local_10e->f12 = 0xfff8;
            local_10e->f18 = 4;
            local_10e->f1C = 0;
            for (local_4i = 0; local_4i < 300; local_4i++) {
                *(s16 *)((char *)D_00AE3924 + local_4i * 24) = 0;
            }
            local_14i->f00 = 0xffff;
        }
        local_14i->f02++;
    }
}

/* @draft 0x004B8A05 ff7 func_004B8A05 */
void func_004B8A05(void)
{
    int local_40k[8];
    S_004B8A05_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int unused_Ca;
    S_004B8A05_m8 *local_8h;
    int local_4i;

    local_20i = (S_004B8A05_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = (S_004B8A05_m8 *)((int)D_00AE3924 + local_20i->f1C * 0x1c20);
    D_008219B8 = func_00688985(6, D_00AEA0B0);
    D_008219BC = func_00688945(6, D_00AEA0B0);
    for (local_4i = 0; local_4i < 300; local_4i++) {
        if (local_8h[local_4i].f00) {
            D_008219C4 = local_8h[local_4i].f02 | 0x8000;
            D_008219C6 = 64;
            D_00AEA148 = local_8h[local_4i].f16;
            D_00AEA140 = D_00AEA148;
            D_00AEA138 = D_00AEA140;
            D_00AEA14A = local_8h[local_4i].f04;
            D_00AEA14E = local_8h[local_4i].f06;
            D_00AEA152 = local_8h[local_4i].f08;
            func_00661945((S_005D2B8F_C *)D_00AE34F0, (char *)&D_00AEA138, (S_00660E0B_8 *)(int)local_40k);
            func_00663133((S_00663133_8 *)&D_00AEA138);
            func_006631C7((S_00660E0B_8 *)(int)local_40k);
            D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008219B8, D_00BD27D8 + 112, 12, D_00BEC990);
            if (!D_00DB2454) {
                local_8h[local_4i].f04 += local_8h[local_4i].f0C;
                local_8h[local_4i].f08 += local_8h[local_4i].f10;
                local_8h[local_4i].f0C -= local_8h[local_4i].f0C >> 3;
                local_8h[local_4i].f10 -= local_8h[local_4i].f10 >> 3;
                local_8h[local_4i].f16 += 16;
                if (local_8h[local_4i].f02 >= 15) {
                    local_8h[local_4i].f00 = 0;
                }
                local_8h[local_4i].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_20i->f02 >= 72) {
            local_20i->f00 = 0xffff;
        }
        if (local_20i->f02 < 54) {
            local_14b = 0x1900;
            if (local_20i->f18 > 24) {
                local_20i->f18 = 24;
            }
            local_20i->f18++;
            for (local_4i = 0; local_4i < local_20i->f18; local_4i++) {
                for (local_10 = 0; local_10 < 300 && local_8h[local_10].f00; local_10++) {
                }
                if (local_10 >= 300) {
                    break;
                }
                local_8h[local_10].f00 = 1;
                local_8h[local_10].f02 = 0;
                local_18e = rand() % 0x1000;
                local_1Cj = D_00AEA034 + rand() % 240;
                local_8h[local_10].f04 = local_20i->f04 + (func_00661FBD(local_18e) * local_1Cj >> 12);
                local_8h[local_10].f06 = local_20i->f06 - rand() % 40;
                local_8h[local_10].f08 = local_20i->f08 - (func_00661FF8(local_18e) * local_1Cj >> 12);
                local_1Cj = local_20i->f0E + rand() % 95 + 190;
                local_8h[local_10].f0C = func_00661FBD(local_18e) * local_1Cj >> 12;
                local_8h[local_10].f10 = -(func_00661FF8(local_18e) * local_1Cj >> 12);
                local_18e = rand() % 0xd00 + 0x600;
                local_8h[local_10].f16 = local_14b * local_18e >> 12;
            }
            local_20i->f0E += local_20i->f12;
            if (local_20i->f0E < 0) {
                local_20i->f0E = 0;
            }
        }
        local_20i->f02++;
    }
}

/* @draft 0x004B8EF9 ff7 func_004B8EF9 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_004B8EF9(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_004B8EF9_m24 *local_24g;
    S_004B8EF9_m20 *local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_004B8EF9_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ch[0] = 0;
    local_1Ch[1] = local_24g->f0E + 100;
    local_18c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)D_00AEA0D8);
    memcpy((char *)(int)local_44j, D_00AEA0D8, 30);
    *(int *)((char *)local_2Cl + 2) = 0;
    *(int *)((char *)local_34h + 6) = *(int *)((char *)local_2Cl + 2);
    *(int *)((char *)local_34h + 2) = *(int *)((char *)local_34h + 6);
    local_8h = 0x2000;
    local_10a = local_8h;
    local_Cj = local_24g->f18;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00AE34F0, D_00AEA0D8, (S_00660E0B_8 *)D_00AE9C10);
    func_00661945((S_005D2B8F_C *)D_00AE34F0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
    func_00663133((S_00663133_8 *)(int)local_44j);
    func_006631C7((S_00660E0B_8 *)(int)local_44j);
    func_00666D40();
    local_20d = (S_004B8EF9_m20 *)func_00660AC0(0);
    local_20d->f00 = (int *)D_0081FE48;
    local_20d->f04 = D_00BD27D8 + 112;
    local_20d->f08 = 12;
    local_20d->f0C = func_00666D07();
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(0, D_00AEA0B0));
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(1, D_00AEA0B0));
    D_00BEC990 = func_004B9234(local_20d, local_24g->f14);
    if (D_00DB2454) {
        return;
    }
    local_14p = local_24g->f02;
    if (local_14p < 2) {
        local_24g->f0C += local_24g->f12;
        D_00AEA034 = local_24g->f0C / 3 * 2 + (-100);
    } else {
        local_14p -= 2;
        if (local_14p < 12) {
            local_24g->f14 += local_24g->f16;
            local_24g->f0C += local_24g->f12;
            D_00AEA034 = local_24g->f0C / 3 * 2 + (-100);
        } else {
            local_14p -= 12;
            if (local_14p < 8) {
                local_24g->f14 = 0x60e;
                D_00BEE208 = (local_24g->f02 & 1) * 35;
                D_00AEA034 = local_24g->f0C / 3 * 2 + (-100);
            } else {
                local_14p -= 8;
                if (local_14p < 32) {
                    local_24g->f0E += local_24g->f10;
                    local_24g->f10 -= local_24g->f10 >> 3;
                    D_00AEA0EE = -(local_14p * 12);
                    local_24g->f18 += local_24g->f1A;
                    D_00BEE208 = (local_24g->f02 & 1) * 70;
                } else {
                    local_14p -= 32;
                    if (local_14p < 34) {
                        D_00BEE208 = (local_24g->f02 & 1) * 70;
                    } else {
                        local_14p -= 34;
                        if (local_14p < 99) {
                            D_00BEE208 = 0;
                        } else if (D_00AE9BE0 < 0) {
                            local_24g->f00 = 0xffff;
                        }
                    }
                }
            }
        }
    }
    local_24g->f02++;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x004B9234 ff7 func_004B9234 */
S_0044246C_m50 *func_004B9234(S_004B8EF9_m20 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i = func_004B92A5((S_004B92A5_8 *)arg0, local_8a, local_4i, arg1);
    local_4i = func_004B96F0((S_004B96F0_8 *)arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* WHAT IT DOES: Draws a list of textured triangles that shrink towards one corner.
 * HOW: Copies the corners of each triangle and gives the length of two sides. When the first side is longer
 *      than the limit, both sides and their texture coordinates are cut down to it. Triangles that are
 *      clipped or face away are left out.
 * Entry: the drawing state, the vertices, the list, the length the sides are cut to. Exit: the end of the
 *      list; the packet pointer in the state is advanced. */
/* @implements 0x004B92A5 ff7 func_004B92A5 */
int *func_004B92A5(S_004B92A5_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_24k;
    int unused_20c;
    int local_1Cj;
    int local_18e;
    int local_14b;
    S_004B92A5_m10 *local_10;
    S_004B92A5_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_24k = *arg2 & 0xffff;
    local_8h = 14 - arg0->f08;
    local_Ci = (S_004B92A5_mC *)((int)arg2 + 4);
    local_10 = arg0->f0C;
    for (local_14b = 0; local_14b < local_24k; local_14b++, local_Ci++) {
        *(Block8 *)((char *)arg0 + 40) = *(Block8 *)((char *)arg1 + local_Ci->f00);
        *(Block8 *)((char *)arg0 + 48) = *(Block8 *)((char *)arg1 + local_Ci->f02);
        *(Block8 *)((char *)arg0 + 56) = *(Block8 *)((char *)arg1 + local_Ci->f04);
        arg0->f12C = local_Ci->f08;
        arg0->f12E = local_Ci->f0C;
        *(s16 *)((char *)arg0 + 304) = local_Ci->f0E;
        arg0->f10C = arg0->f28 - arg0->f38;
        arg0->f110 = 0;
        arg0->f114 = arg0->f2C - arg0->f3C;
        local_18e = func_006631F6(func_00663370((P_00A21A58 *)((int)arg0 + 268), (P_00A21A58 *)((int)arg0 + 268)));
        arg0->f11C = arg0->f30 - arg0->f38;
        arg0->f120 = 0;
        arg0->f124 = arg0->f34 - arg0->f3C;
        local_1Cj = func_006631F6(func_00663370((P_00A21A58 *)((int)arg0 + 284), (P_00A21A58 *)((int)arg0 + 284)));
        if (local_18e > arg3) {
            arg0->f28 = arg0->f38 + (arg3 * arg0->f10C >> 12);
            arg0->f2C = arg0->f3C + (arg3 * arg0->f114 >> 12);
            arg0->f30 = arg0->f38 + (arg3 * arg0->f11C >> 12);
            arg0->f34 = arg0->f3C + (arg3 * arg0->f124 >> 12);
            local_4i = arg3 * (*(u8 *)((char *)arg0 + 300) - arg0->f130) / local_18e;
            *(u8 *)((char *)arg0 + 300) = arg0->f130 + local_4i;
            local_4i = arg3 * (*(u8 *)((char *)arg0 + 301) - arg0->f131) / local_18e;
            *(u8 *)((char *)arg0 + 301) = arg0->f131 + local_4i;
            local_4i = arg3 * (*(u8 *)((char *)arg0 + 302) - arg0->f130) / local_1Cj;
            *(u8 *)((char *)arg0 + 302) = arg0->f130 + local_4i;
            local_4i = arg3 * (*(u8 *)((char *)arg0 + 303) - arg0->f131) / local_1Cj;
            *(u8 *)((char *)arg0 + 303) = arg0->f131 + local_4i;
        }
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 40), (P_00A488B4 *)((int)arg0 + 48), (P_00A488B4 *)((int)arg0 + 56));
        func_006674CD();
        local_4i = local_Ci->f06 & 0xff;
        local_10->f04 = local_4i << 16 | local_4i * 256 | local_4i;
        local_10->f16 = arg0->f10;
        local_10->f0E = local_Ci->f0A;
        local_10->f0C = arg0->f12C;
        local_10->f14 = arg0->f12E;
        local_10->f1C = *(s16 *)((char *)arg0 + 304);
        local_10->f00 = local_10->f00 & 0xffffff | 0x7000000;
        *(u8 *)((char *)local_10 + 7) = 36;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            continue;
        }
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_10);
        }
    }
    arg0->f0C = local_10;
    return (int *)local_Ci;
}

/* @draft 0x004B96F0 ff7 func_004B96F0 */
int *func_004B96F0(S_004B96F0_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20h;
    int unused_1Ce[2];
    int local_14d;
    S_004B96F0_m10 *local_10c;
    S_004B96F0_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20h = *arg2;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_004B96F0_mC *)((int)arg2 + 4);
    local_10c = arg0->f0C;
    for (local_14d = 0; local_14d < local_20h; local_14d++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 40) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        *(Block8 *)((char *)arg0 + 48) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 56) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        *(Block8 *)((char *)arg0 + 64) = *(Block8 *)((char *)arg1 + local_Ch->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 40), (P_00A488B4 *)((int)arg0 + 48), (P_00A488B4 *)((int)arg0 + 56));
        func_006674CD();
        local_4i = local_Ch->f12 & 0xff;
        local_10c->f04 = local_4i << 16 | local_4i * 256 | local_4i;
        local_10c->f16 = arg0->f10;
        local_10c->f0E = local_Ch->f0A;
        local_10c->f0C = local_Ch->f08;
        local_10c->f14 = local_Ch->f0C;
        local_10c->f1C = local_Ch->f0E;
        local_10c->f24 = local_Ch->f10;
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x9000000;
        *(u8 *)((char *)local_10c + 7) = 44;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            continue;
        }
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 64));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f0C = local_10c;
    return (int *)local_Ch;
}

/* @draft 0x004B98EF ff7 func_004B98EF */
void func_004B98EF(void)
{
    S_004B98EF_m18 *local_18;
    S_004B98EF_m14 *local_14g;
    S_004B98EF_m10 *local_10e;
    int unused_Ck;
    int local_8g;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14g = (S_004B98EF_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        for (local_4i = 0; local_4i < 4; local_4i++) {
            if (local_14g->f02 == D_00821A38[local_4i]) {
                local_10e = (S_004B98EF_m10 *)(func_005BEBC0((int)func_004B9FAF) * 32 + (int)&D_00BECDC8[0].f00);
                local_10e->f04 = D_00821A18[local_4i].f00;
                local_10e->f06 = D_00821A48[local_4i].f00;
                local_10e->f08 = D_00821A28[local_4i].f00;
                local_10e->f0E = -(local_10e->f06 / 7);
                local_10e->f18 = 0xf50b;
                local_10e->f1A = -(local_10e->f18 / 7);
                local_10e->f1C = local_4i;
                local_10e->f1E = D_00821A08[local_4i].f00;
                local_18 = (S_004B98EF_m18 *)(func_005BEBC0((int)func_004B9ABF) * 32 + (int)&D_00BECDC8[0].f00);
                *(Block8 *)((char *)local_18 + 4) = *(Block8 *)((char *)local_10e + 4);
                local_18->f06 = 0xffba;
                local_18->f0E = 110;
                local_18->f12 = 0xfff8;
                local_18->f18 = 2;
                local_18->f1C = local_4i + 1;
                for (local_8g = 0; local_8g < 300; local_8g++) {
                    *(s16 *)((char *)D_00AE3924 + (local_4i + 1) * 7200 + local_8g * 24) = 0;
                }
            }
        }
        if (local_14g->f02 >= D_00821A44) {
            local_14g->f00 = 0xffff;
        }
        local_14g->f02++;
    }
}

/* @draft 0x004B9ABF ff7 func_004B9ABF */
void func_004B9ABF(void)
{
    int local_40k[8];
    S_004B9ABF_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int unused_Ca;
    S_004B9ABF_m8 *local_8h;
    int local_4i;

    local_20i = (S_004B9ABF_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = (S_004B9ABF_m8 *)((int)D_00AE3924 + local_20i->f1C * 0x1c20);
    D_008219C8 = func_00688985(6, D_00AEA0B0);
    D_008219CC = func_00688945(6, D_00AEA0B0);
    for (local_4i = 0; local_4i < 300; local_4i++) {
        if (local_8h[local_4i].f00) {
            D_008219D4 = local_8h[local_4i].f02 | 0x8000;
            D_008219D6 = 64;
            D_00AEA168 = local_8h[local_4i].f16;
            D_00AEA160 = D_00AEA168;
            D_00AEA158 = D_00AEA160;
            D_00AEA16A = local_8h[local_4i].f04;
            D_00AEA16E = local_8h[local_4i].f06;
            D_00AEA172 = local_8h[local_4i].f08;
            func_00661945((S_005D2B8F_C *)D_00AE34F0, (char *)&D_00AEA158, (S_00660E0B_8 *)(int)local_40k);
            func_00663133((S_00663133_8 *)&D_00AEA158);
            func_006631C7((S_00660E0B_8 *)(int)local_40k);
            D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_008219C8, D_00BD27D8 + 112, 12, D_00BEC990);
            if (!D_00DB2454) {
                local_8h[local_4i].f04 += local_8h[local_4i].f0C;
                local_8h[local_4i].f08 += local_8h[local_4i].f10;
                local_8h[local_4i].f0C -= local_8h[local_4i].f0C >> 3;
                local_8h[local_4i].f10 -= local_8h[local_4i].f10 >> 3;
                local_8h[local_4i].f16 -= 8;
                if (local_8h[local_4i].f02 >= 15) {
                    local_8h[local_4i].f00 = 0;
                }
                local_8h[local_4i].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_20i->f02 >= 36) {
            local_20i->f00 = 0xffff;
        }
        if (local_20i->f02 < 20) {
            local_14b = 0x1900;
            if (local_20i->f18 > 5) {
                local_20i->f18 = 5;
            }
            local_20i->f18++;
            for (local_4i = 0; local_4i < local_20i->f18; local_4i++) {
                for (local_10 = 0; local_10 < 300 && local_8h[local_10].f00; local_10++) {
                }
                if (local_10 >= 300) {
                    break;
                }
                local_8h[local_10].f00 = 1;
                local_8h[local_10].f02 = 0;
                local_18e = rand() % 0x1000;
                local_1Cj = rand() % 90 + 180;
                local_8h[local_10].f04 = local_20i->f04 + (func_00661FBD(local_18e) * local_1Cj >> 12);
                local_8h[local_10].f06 = local_20i->f06 - rand() % 30;
                local_8h[local_10].f08 = local_20i->f08 - (func_00661FF8(local_18e) * local_1Cj >> 12);
                local_1Cj = local_20i->f0E + rand() % 55 + 110;
                local_8h[local_10].f0C = func_00661FBD(local_18e) * local_1Cj >> 12;
                local_8h[local_10].f10 = -(func_00661FF8(local_18e) * local_1Cj >> 12);
                local_18e = rand() % 0xb80 + 0x580;
                local_8h[local_10].f16 = local_14b * local_18e >> 12;
            }
            local_20i->f0E += local_20i->f12;
            if (local_20i->f0E < 0) {
                local_20i->f0E = 0;
            }
        }
        local_20i->f02++;
    }
}

/* @draft 0x004B9FAF ff7 func_004B9FAF */
void func_004B9FAF(void)
{
    int local_44j[4];
    int local_34h[2];
    int local_2Cl[2];
    S_004B9FAF_m24 *local_24g;
    S_004B9FAF_m20 *local_20d;
    s16 local_1Ch[2];
    s16 local_18c;
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_24g = (S_004B9FAF_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14p = local_24g->f1C;
    local_1Ch[0] = 0;
    local_1Ch[1] = D_008219F8[local_14p].f00;
    local_18c = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_44j);
    *(int *)((char *)local_34h + 2) = local_24g->f04;
    *(int *)((char *)local_34h + 6) = local_24g->f06;
    *(int *)((char *)local_2Cl + 2) = local_24g->f08;
    local_8h = (D_008219D8[local_14p] << 12) / 320;
    local_10a = local_8h;
    local_Cj = (D_008219E8[local_14p] << 12) / 0xaf5;
    func_00662E50((S_005D2B8F_C *)(int)local_44j, (P_00A97BB4 *)(int)&local_10a);
    func_00661945((S_005D2B8F_C *)D_00AE34F0, (char *)(int)local_44j, (S_00660E0B_8 *)(int)local_44j);
    func_00663133((S_00663133_8 *)(int)local_44j);
    func_006631C7((S_00660E0B_8 *)(int)local_44j);
    func_00666D40();
    local_20d = (S_004B9FAF_m20 *)func_00660AC0(0);
    local_20d->f00 = (int *)D_008205B8;
    local_20d->f04 = D_00BD27D8 + 112;
    local_20d->f08 = 12;
    local_20d->f0C = func_00666D07();
    func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(2, D_00AEA0B0));
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(3, D_00AEA0B0));
    D_00BEC990 = func_004BA1F5(local_20d, local_24g->f18);
    if (D_00AE9BE0 < 0) {
        local_24g->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_24g->f02 < local_24g->f1E) {
            local_24g->f06 += local_24g->f0E;
            local_24g->f0E -= local_24g->f0E >> 3;
            if (local_24g->f06 < 0) {
                local_24g->f06 = 0;
            }
            local_24g->f18 += local_24g->f1A;
            local_24g->f1A -= local_24g->f1A >> 3;
            if (local_24g->f18 > 0) {
                local_24g->f18 = 0;
            }
        }
        local_24g->f02++;
    }
}

/* @draft 0x004BA1F5 ff7 func_004BA1F5 */
S_0044246C_m50 *func_004BA1F5(S_004B9FAF_m20 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = (u32)(*local_4i & ~0xffff) >> 16;
    local_4i = func_004BA266((S_004BA266_8 *)arg0, local_8a, local_4i, arg1);
    local_4i = func_004BA43A((S_004BA43A_8 *)arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x004BA266 ff7 func_004BA266 */
int *func_004BA266(S_004BA266_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_20h;
    int unused_1Ce[2];
    int local_14d;
    S_004BA266_m10 *local_10c;
    S_004BA266_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_20h = *arg2 & 0xffff;
    local_8g = 14 - arg0->f08;
    local_Ch = (S_004BA266_mC *)((int)arg2 + 4);
    local_10c = arg0->f0C;
    for (local_14d = 0; local_14d < local_20h; local_14d++, local_Ch++) {
        *(Block8 *)((char *)arg0 + 40) = *(Block8 *)((char *)arg1 + local_Ch->f00);
        if (arg0->f2A >= arg3) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 48) = *(Block8 *)((char *)arg1 + local_Ch->f02);
        *(Block8 *)((char *)arg0 + 56) = *(Block8 *)((char *)arg1 + local_Ch->f04);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 40), (P_00A488B4 *)((int)arg0 + 48), (P_00A488B4 *)((int)arg0 + 56));
        func_006674CD();
        local_4i = local_Ch->f06 & 0xff;
        local_10c->f04 = local_4i << 16 | local_4i * 256 | local_4i;
        local_10c->f16 = arg0->f10;
        local_10c->f0E = local_Ch->f0A;
        local_10c->f0C = local_Ch->f08;
        local_10c->f14 = local_Ch->f0C;
        local_10c->f1C = local_Ch->f0E;
        local_10c->f00 = local_10c->f00 & 0xffffff | 0x7000000;
        *(u8 *)((char *)local_10c + 7) = 36;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            continue;
        }
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_10c);
        }
    }
    arg0->f0C = local_10c;
    return (int *)local_Ch;
}

/* @draft 0x004BA43A ff7 func_004BA43A */
int *func_004BA43A(S_004BA43A_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    S_004BA43A_m10 *local_10;
    S_004BA43A_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_24k = *arg2;
    local_8h = 14 - arg0->f08;
    local_Ci = (S_004BA43A_mC *)((int)arg2 + 4);
    local_10 = arg0->f0C;
    for (local_14b = 0; local_14b < local_24k; local_14b++, local_Ci++) {
        *(Block8 *)((char *)arg0 + 40) = *(Block8 *)((char *)arg1 + local_Ci->f00);
        *(Block8 *)((char *)arg0 + 48) = *(Block8 *)((char *)arg1 + local_Ci->f02);
        *(Block8 *)((char *)arg0 + 56) = *(Block8 *)((char *)arg1 + local_Ci->f04);
        *(Block8 *)((char *)arg0 + 64) = *(Block8 *)((char *)arg1 + local_Ci->f06);
        local_20i = 0;
        local_18e = arg0->f2A;
        local_1Cj = arg0->f3A;
        if (local_18e >= arg3) {
            local_20i |= 1;
        }
        if (local_1Cj >= arg3) {
            local_20i |= 2;
        }
        if (local_20i == 3) {
            continue;
        }
        arg0->f12C = local_Ci->f08;
        arg0->f12E = local_Ci->f0C;
        arg0->f130 = local_Ci->f0E;
        arg0->f132 = local_Ci->f10;
        if (local_20i == 1) {
            arg0->f32 = arg3 + 1;
            arg0->f2A = arg0->f32;
            local_4i = (arg3 - local_1Cj) * (*(u8 *)((char *)arg0 + 301) - *(u8 *)((char *)arg0 + 305)) / (local_18e - local_1Cj);
            *(u8 *)((char *)arg0 + 301) = *(u8 *)((char *)arg0 + 305) + local_4i;
            local_4i = (arg3 - local_1Cj) * (*(u8 *)((char *)arg0 + 303) - *(u8 *)((char *)arg0 + 307)) / (local_18e - local_1Cj);
            *(u8 *)((char *)arg0 + 303) = *(u8 *)((char *)arg0 + 307) + local_4i;
        } else if (local_20i == 2) {
            arg0->f42 = arg3 + 1;
            arg0->f3A = arg0->f42;
            local_4i = (arg3 - local_18e) * (*(u8 *)((char *)arg0 + 305) - *(u8 *)((char *)arg0 + 301)) / (local_1Cj - local_18e);
            *(u8 *)((char *)arg0 + 305) = *(u8 *)((char *)arg0 + 301) + local_4i;
            local_4i = (arg3 - local_18e) * (*(u8 *)((char *)arg0 + 307) - *(u8 *)((char *)arg0 + 303)) / (local_1Cj - local_18e);
            *(u8 *)((char *)arg0 + 307) = *(u8 *)((char *)arg0 + 303) + local_4i;
        }
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 40), (P_00A488B4 *)((int)arg0 + 48), (P_00A488B4 *)((int)arg0 + 56));
        func_006674CD();
        local_4i = local_Ci->f12 & 0xff;
        local_10->f04 = local_4i << 16 | local_4i * 256 | local_4i;
        local_10->f16 = arg0->f10;
        local_10->f0E = local_Ci->f0A;
        local_10->f0C = arg0->f12C;
        local_10->f14 = arg0->f12E;
        local_10->f1C = arg0->f130;
        local_10->f24 = arg0->f132;
        local_10->f00 = local_10->f00 & 0xffffff | 0x9000000;
        *(u8 *)((char *)local_10 + 7) = 44;
        func_0066750E((int *)((int)arg0 + 36));
        if (arg0->f24 & 0x60000) {
            continue;
        }
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 64));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_10);
        }
    }
    arg0->f0C = local_10;
    return (int *)local_Ci;
}

/* @draft 0x004BA831 ff7 func_004BA831 */
void func_004BA831(void)
{
    S_004BA831_m14 *local_14i;
    S_004BA831_m10 *local_10e;
    int unused_Cl[2];
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14i = (S_004BA831_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_14i->f02 == 2) {
            local_10e = (S_004BA831_m10 *)(func_005BEBC0((int)func_004BADE4) * 32 + (int)&D_00BECDC8[0].f00);
            local_10e->f0C = 200;
            local_10e->f12 = 64;
            for (local_4i = 0; local_4i < 4; local_4i++) {
                local_10e = (S_004BA831_m10 *)(func_005BEBC0((int)func_004BA95A) * 32 + (int)&D_00BECDC8[0].f00);
                local_10e->f14 = rand() % 2;
                local_10e->f16 = local_10e->f14 ^ 1;
                local_10e->f18 = rand() % 8;
                local_10e->f1A = rand() % 4 * 0x400;
                local_10e->f1C = local_4i;
            }
            local_14i->f00 = 0xffff;
        }
        local_14i->f02++;
    }
}

/* @draft 0x004BA95A ff7 func_004BA95A */
void func_004BA95A(void)
{
    int local_8Ck[4];
    int local_7Cm[1];
    int local_78i[2];
    int unused_70o;
    S_004BA95A_m6C *local_6Ck;
    s16 local_68h[2];
    s16 local_64e;
    int local_60e;
    int local_5Ci;
    int local_58c;
    int unused_54o;
    int local_50d;
    int local_4Cg;
    int unused_48m;
    s16 local_44b[2];
    s16 local_40c;
    int local_3Cc[4];
    int local_2Cd[2];
    int local_24a[2];
    int local_1Ca;
    int local_18n;
    int local_14o;
    int local_10l;
    int unused_Co;
    u8 local_8i;
    S_005D1B14_8 *local_4i;

    local_6Ck = (S_004BA95A_m6C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Ca = local_6Ck->f1C;
    local_68h[0] = D_00821A58[local_1Ca].f00;
    local_68h[1] = 10;
    local_64e = D_00821A68[local_1Ca].f00;
    func_006616C7((S_005D2B8F_C *)D_00AE9BE8, (P_009E5084 *)(int)local_68h, (S_006616C7_10 *)(int)(char *)((char *)local_7Cm + 2));
    *(int *)((char *)local_7Cm + 2) += D_00AE9BFA;
    *(int *)((char *)local_78i + 2) += D_00AE9BFE;
    *(int *)((char *)local_78i + 6) += D_00AE9C02;
    D_00821A94 = (local_6Ck->f02 + local_6Ck->f18) % 8;
    if (local_6Ck->f02 < 8) {
        local_8i = local_6Ck->f02 * 10;
    } else {
        local_8i = 80;
    }
    D_00821A92 = local_8i;
    D_00821A91 = D_00821A92;
    D_00821A90 = D_00821A91;
    local_4Cg = 0x1900;
    local_10l = local_4Cg;
    local_14o = local_10l;
    local_18n = local_14o;
    local_44b[0] = 0;
    local_44b[1] = local_6Ck->f14 * 0x800;
    local_40c = 0;
    func_00662598((P_009E5084 *)(int)local_44b, (S_005D2B8F_C *)(int)local_8Ck);
    func_00662E50((S_005D2B8F_C *)(int)local_8Ck, (P_00A97BB4 *)(int)&local_18n);
    func_00663133((S_00663133_8 *)(int)local_8Ck);
    func_00663370((P_00A21A58 *)(int)(char *)((char *)local_7Cm + 2), (P_00A21A58 *)(int)&local_60e);
    local_4Cg = -(local_4Cg >> 3);
    *(int *)((char *)local_2Cd + 2) = *(int *)((char *)local_7Cm + 2) + (local_4Cg * local_60e >> 12);
    *(int *)((char *)local_2Cd + 6) = *(int *)((char *)local_78i + 2) + (local_4Cg * local_5Ci >> 12);
    *(int *)((char *)local_24a + 2) = *(int *)((char *)local_78i + 6) + (local_4Cg * local_58c >> 12);
    func_006631C7((S_00660E0B_8 *)(int)local_3Cc);
    D_00821A88 = func_00688985(4, D_00AEA0B0);
    D_00821A8C = func_00688945(4, D_00AEA0B0);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00821A88, D_00BD27D8 + 112, 12, D_00BEC990);
    D_00821A94 = (D_00821A94 + 4) % 8;
    local_44b[1] = local_6Ck->f16 * 0x800;
    func_00662598((P_009E5084 *)(int)local_44b, (S_005D2B8F_C *)(int)local_8Ck);
    func_00662E50((S_005D2B8F_C *)(int)local_8Ck, (P_00A97BB4 *)(int)&local_18n);
    func_00663133((S_00663133_8 *)(int)local_8Ck);
    D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00821A88, D_00BD27D8 + 112, 12, D_00BEC990);
    local_4i = (S_005D1B14_8 *)func_00660AC0(0);
    local_4i->f00 = func_00688905(10, D_00AEA0B0);
    local_4i->f04 = 136;
    local_4i->f08 = 0;
    local_4i->f0A = 0x1000 - local_8i * 64;
    local_4i->f0C = 0;
    local_4i->f0E = 0;
    if (local_4i->f0A < 0) {
        local_4i->f0A = 0;
    }
    local_4Cg = func_00661FF8(local_6Ck->f1A);
    if (local_4Cg < 0) {
        local_4Cg = -local_4Cg;
    }
    local_4Cg += 768;
    if (local_4Cg > 0x1000) {
        local_4Cg = 0x1000;
    }
    local_50d = 0x1000 - local_4i->f0A;
    local_4i->f0A = 0x1000 - (local_4Cg * local_50d >> 12);
    if (local_4i->f0A < 0) {
        local_4i->f0A = 0;
    }
    local_4Cg = 0x1ccc;
    D_00AEA188 = local_4Cg;
    D_00AEA180 = D_00AEA188;
    D_00AEA178 = D_00AEA180;
    func_00663133((S_00663133_8 *)&D_00AEA178);
    *(int *)((char *)local_2Cd + 2) = *(int *)((char *)local_2Cd + 2);
    *(int *)((char *)local_2Cd + 6) -= 50;
    func_006631C7((S_00660E0B_8 *)(int)local_3Cc);
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14(local_4i, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00AE9BE0 < 0) {
        local_6Ck->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (!D_00821A94) {
            local_6Ck->f16 = rand() % 2;
        }
        if (D_00821A94 == 4) {
            local_6Ck->f14 = rand() % 2;
        }
        local_6Ck->f1A += D_00821A78[local_1Ca].f00;
        local_6Ck->f02++;
    }
}

/* @draft 0x004BADE4 ff7 func_004BADE4 */
void func_004BADE4(void)
{
    int local_68j[4];
    int local_58[1];
    int local_54h[2];
    int unused_4Cd;
    S_004BADE4_m48 *local_48f;
    s16 local_44c[2];
    s16 local_40e;
    s16 local_3Ce[2];
    s16 local_38b;
    int local_34p[8];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_48f = (S_004BADE4_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_3Ce[0] = 0;
    local_3Ce[1] = 612;
    local_38b = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_3Ce, (S_00663133_8 *)(int)local_68j);
    local_44c[0] = 0;
    local_44c[1] = 0x834;
    local_40e = 0;
    local_3Ce[0] = local_48f->f0C;
    local_3Ce[1] = 300;
    local_38b = 0;
    func_00662598((P_009E5084 *)(int)local_3Ce, (S_005D2B8F_C *)(int)local_34p);
    func_00661BF4((S_005D2B8F_C *)(int)local_34p, (S_00660E0B_8 *)(int)local_68j);
    func_006616C7((S_005D2B8F_C *)(int)local_34p, (P_009E5084 *)(int)local_44c, (S_006616C7_10 *)(int)(char *)((char *)local_58 + 2));
    *(int *)((char *)local_54h + 2) -= 0x19c8;
    local_8h = 0x1656;
    local_Cj = local_8h;
    local_10n = local_Cj;
    func_00662E50((S_005D2B8F_C *)(int)local_68j, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00AE34F0, (char *)(int)local_68j, (S_00660E0B_8 *)D_00AE9BE8);
    func_00663133((S_00663133_8 *)D_00AE9BE8);
    func_006631C7((S_00660E0B_8 *)D_00AE9BE8);
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(8, D_00AEA0B0);
    local_14a->f04 = 128;
    local_14a->f08 = 0;
    local_14a->f0A = 0;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    if (local_48f->f02 < 12) {
        local_14a->f04 |= 8;
        local_14a->f0A = 0x1000 - local_48f->f02 * 341;
        local_14a->f00 = func_00688905(9, D_00AEA0B0);
    }
    func_00662E1F(0, 0, 0);
    D_00BEC990 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00BEC990);
    local_14a->f00 = func_00688905(11, D_00AEA0B0);
    local_14a->f04 = 160;
    D_00BEC990 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00BEC990);
    if (D_00AE9BE0 < 0) {
        local_48f->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_48f->f0C = func_00661FBD(local_48f->f12) * 200 >> 12;
        local_48f->f12 += 64;
        local_48f->f02++;
    }
}

/* @draft 0x004BB04F ff7 func_004BB04F */
void func_004BB04F(void)
{
    S_004BB04F_m14 *local_14i;
    S_004BB04F_m10 *local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_14i = (S_004BB04F_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!local_14i->f02) {
            local_14i->f1E = 1;
        }
        if (local_14i->f02 >= 2 && local_14i->f02 <= 18) {
            local_8f = local_14i->f1E;
            local_Cf = local_14i->f02 % 3;
            if (!local_Cf) {
                local_14i->f1E++;
            }
            if (local_8f > 5) {
                local_8f = 5;
            }
            for (local_4i = 0; local_4i < local_8f; local_4i++) {
                if (D_00AE3928 >= 31) {
                    break;
                }
                local_10d = (S_004BB04F_m10 *)(func_005BEBC0((int)func_004BB2A5) * 32 + (int)&D_00BECDC8[0].f00);
                local_10d->f08 = 0;
                local_10d->f04 = 0;
                local_10d->f06 = 0;
                local_10d->f0E = rand() % 0x800 + D_00AE3928 * 300;
                local_Cf = rand() % 370 + local_14i->f02 + 130;
                local_10d->f16 = local_Cf / 2;
                local_10d->f14 = local_10d->f16;
                local_10d->f18 = rand() % 0x4e2 + 0x60e;
                local_10d->f1A = -(rand() % 250 + 250);
                local_10d->f1C = D_00AE3928;
                local_10d->f1E = rand() % 4 + 4;
                D_00AE3930[D_00AE3928].f08 = 0;
                D_00AE3930[D_00AE3928].f04 = 0;
                D_00AE3930[D_00AE3928].f00 = 0;
                D_00AE3930[D_00AE3928].f0C = 14;
                D_00AE3928++;
            }
        }
        if (local_14i->f02 >= 18) {
            local_14i->f00 = 0xffff;
        }
        local_14i->f02++;
    }
}

/* @draft 0x004BB2A5 ff7 func_004BB2A5 */
void func_004BB2A5(void)
{
    S_004BB2A5_m28 *local_28k;
    int local_24i;
    int *local_20g;
    int unused_1Cb[2];
    int local_14b;
    S_004BB2A5_m10 *local_10;
    int local_Ci;
    S_004B8112_mC *local_8h;
    int local_4i;

    local_28k = (S_004BB2A5_m28 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = (S_004B8112_mC *)func_00660AC0(0);
    local_20g = (int *)(local_28k->f1C * 276 + (int)&D_00AE3930[0].f00);
    local_10 = (S_004BB2A5_m10 *)(local_28k->f1C * 512 + (int)D_00AE5BE0);
    local_8h->fC8 = 0;
    local_8h->fCA = local_28k->f0E;
    local_8h->fCC = 0;
    func_0066239E((P_00B3F1F0 *)((int)local_8h + 200), (S_00663133_8 *)((int)local_8h + 208));
    if (!local_28k->f02) {
        local_8h->f28 = 0;
        local_8h->f2A = 0;
        local_8h->f2C = -local_28k->f18;
        func_006617FF((S_005D2B8F_C *)((int)local_8h + 208), (P_009E5084 *)((int)local_8h + 40), (P_00BADF18 *)((int)local_8h + 40));
        local_8h->f28 += local_28k->f04;
        local_8h->f2A += local_28k->f06;
        local_8h->f2C += local_28k->f08;
        for (local_4i = 0; local_4i < local_20g[3] - 1; local_4i++) {
            local_10[*local_20g].f00 = local_8h->f28;
            local_10[*local_20g].f02 = local_8h->f2A;
            local_10[*local_20g].f04 = local_8h->f2C;
            func_004B87FF(local_20g, (int)local_10 + *local_20g * 8);
            local_8h->f2A += local_28k->f1A;
        }
    }
    local_8h->f28 = -(local_28k->f14 >> 1);
    local_8h->f2A = 0;
    local_8h->f2C = 0;
    local_8h->f30 = local_28k->f14 >> 1;
    local_8h->f32 = 0;
    local_8h->f34 = 0;
    func_006617FF((S_005D2B8F_C *)((int)local_8h + 208), (P_009E5084 *)((int)local_8h + 40), (P_00BADF18 *)((int)local_8h + 40));
    func_006617FF((S_005D2B8F_C *)((int)local_8h + 208), (P_009E5084 *)((int)local_8h + 48), (P_00BADF18 *)((int)local_8h + 48));
    func_00663133((S_00663133_8 *)D_00AE34F0);
    func_006631C7((S_00660E0B_8 *)D_00AE9C10);
    func_00666D40();
    local_8h->fA8 = D_00821A9C;
    local_8h->fB0 = D_00821A98;
    local_8h->fAC = D_00821A98;
    local_4i = local_20g[1];
    local_24i = local_20g[2] - 1;
    *(Block8 *)((char *)local_8h + 56) = *(Block8 *)local_20g[local_4i + 5];
    local_8h->f48 = local_8h->f38 + local_8h->f28;
    local_8h->f4A = local_8h->f3A + local_8h->f2A;
    local_8h->f4C = local_8h->f3C + local_8h->f2C;
    local_8h->f50 = local_8h->f38 + local_8h->f30;
    local_8h->f52 = local_8h->f3A + local_8h->f32;
    local_8h->f54 = local_8h->f3C + local_8h->f34;
    func_004B873D(local_8h, (P_00A9D7E0 *)((int)local_8h + 72), (P_00A488B4 *)((int)local_8h + 80), (P_00A488B4 *)((int)local_8h + 72));
    for (local_14b = 1; local_14b <= local_24i; local_4i++, local_14b++) {
        if (local_4i >= local_20g[3]) {
            local_4i = 0;
        }
        local_Ci = local_4i + 1;
        if (local_Ci >= local_20g[3]) {
            local_Ci = 0;
        }
        local_8h->f88 = local_8h->f68;
        local_8h->f8C = local_8h->f6C;
        local_8h->f15C = local_8h->f13C;
        local_8h->f160 = local_8h->f140;
        local_8h->f16C = local_8h->f14C;
        local_8h->f170 = local_8h->f150;
        local_8h->f20 = local_8h->f1C;
        local_8h->fB4 = local_8h->fB0;
        *(Block8 *)((char *)local_8h + 56) = *(Block8 *)local_20g[local_Ci + 5];
        local_8h->f48 = local_8h->f38 + local_8h->f28;
        local_8h->f4A = local_8h->f3A + local_8h->f2A;
        local_8h->f4C = local_8h->f3C + local_8h->f2C;
        local_8h->f50 = local_8h->f38 + local_8h->f30;
        local_8h->f52 = local_8h->f3A + local_8h->f32;
        local_8h->f54 = local_8h->f3C + local_8h->f34;
        func_004B873D(local_8h, (P_00A9D7E0 *)((int)local_8h + 72), (P_00A488B4 *)((int)local_8h + 80), (P_00A488B4 *)((int)local_8h + 72));
        func_004BB844(local_8h, local_14b, local_24i);
    }
    if (local_28k->f02 >= local_28k->f1E - 1) {
        D_00AE3928--;
        local_28k->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_28k->f02 < local_28k->f1E / 2) {
            local_28k->f14 += local_28k->f16;
        } else {
            local_28k->f14 -= local_28k->f16;
        }
        local_28k->f02++;
    }
}

/* @draft 0x004BB844 ff7 func_004BB844 */
void func_004BB844(S_004B8112_mC *arg0, int arg1, int arg2)
{
    int local_1Ck;
    int unused_18b;
    int local_14d;
    S_004BB844_m10 *local_10c;
    S_004BB844_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_14d = 0x1000 / arg2 * arg1;
    local_10c = (S_004BB844_m10 *)((int)arg0 + 168);
    func_00662E1F(local_10c->f00, local_10c->f01, local_10c->f02);
    func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 172), local_14d, (P_00A76A28 *)((int)arg0 + 176));
    local_4i = arg0->fB0;
    local_8g = arg0->fB4;
    local_Ch = (S_004BB844_mC *)func_00666D07();
    local_1Ck = arg0->f1C + arg0->f20 >> 1 >> 2;
    if (local_1Ck > 0) {
        local_Ch->f08 = arg0->f68;
        local_Ch->f10 = arg0->f6C;
        local_Ch->f18 = arg0->f88;
        local_Ch->f20 = arg0->f8C;
        local_Ch->f04 = local_4i;
        local_Ch->f0C = local_4i;
        local_Ch->f14 = local_8g;
        local_Ch->f1C = local_8g;
        local_Ch->f00 = local_Ch->f00 & 0xffffff | 0x8000000;
        *(u8 *)((char *)local_Ch + 7) = 58;
        func_00666A17(arg0->f13C, arg0->f14C, arg0->f140, arg0->f150, arg0->f15C, arg0->f16C, arg0->f160, arg0->f170);
        func_00669EEE((S_00669EEE_m64 *)local_Ch);
    }
    D_00BEC990 = (S_0044246C_m50 *)local_Ch;
}

/* @draft 0x004BB9CC ff7 func_004BB9CC */
void func_004BB9CC(void)
{
    S_004BB9CC_m8 *local_8a;
    S_004BB9CC_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8a = (S_004BB9CC_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_8a->f02 == 8) {
            local_4i = (S_004BB9CC_m4 *)(func_005BEBC0((int)func_004BBA94) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f08 = 0;
            local_4i->f04 = 0;
            local_4i->f06 = 0;
            local_4i->f1A = 0xf2b8;
            local_4i->f1C = 31;
            D_00AE5AA4 = 0;
            D_00AE5AA0 = D_00AE5AA4;
            D_00AE5A9C = D_00AE5AA0;
            D_00AE5AA8 = 5;
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}

/* @draft 0x004BBA94 ff7 func_004BBA94 */
void func_004BBA94(void)
{
    S_004BBA94_m2C *local_2C;
    int local_28h;
    int *local_24f;
    int unused_20a;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    S_004BC110_8 *local_Cj;
    int local_8h;
    int local_4i;

    local_2C = (S_004BBA94_m2C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Cj = (S_004BC110_8 *)func_00660AC0(0);
    local_24f = (int *)(local_2C->f1C * 276 + (int)&D_00AE3930[0].f00);
    local_14p = local_2C->f1C * 512 + (int)D_00AE5BE0;
    if (!D_00DB2454 && (!local_2C->f02 || (local_2C->f02 >= 2 && local_2C->f02 < 5))) {
        *(Block8 *)((char *)local_14p + *local_24f * 8) = *(Block8 *)((char *)local_2C + 4);
        func_004B87FF(local_24f, local_14p + *local_24f * 8);
    }
    if (!local_2C->f02) {
        local_2C->f02++;
    } else {
        local_Cj->fA8 = D_00821AAC;
        local_Cj->fB0 = D_00821AA8;
        local_Cj->fAC = D_00821AA8;
        local_8h = local_24f[1];
        local_28h = local_24f[2] - 1;
        *(Block8 *)((char *)local_Cj + 56) = *(Block8 *)local_24f[local_8h + 5];
        func_004BC110(local_Cj, (S_004BC110_C *)((int)local_Cj + 56), 32, 0xbb8);
        func_00663133((S_00663133_8 *)D_00AE34F0);
        func_006631C7((S_00660E0B_8 *)D_00AE9C10);
        func_00666D40();
        func_004BC046((S_004BC046_8 *)local_Cj, 32);
        for (local_18b = 1; local_18b <= local_28h; local_8h++, local_18b++) {
            if (local_8h >= local_24f[3]) {
                local_8h = 0;
            }
            local_10a = local_8h + 1;
            if (local_10a >= local_24f[3]) {
                local_10a = 0;
            }
            local_Cj->f20 = local_Cj->f1C;
            local_Cj->fB4 = local_Cj->fB0;
            *(Block8 *)((char *)local_Cj + 56) = *(Block8 *)local_24f[local_10a + 5];
            for (local_1Ch = 0; local_1Ch < 32; local_1Ch++) {
                D_00AE9F30[local_1Ch] = D_00AE9E30[local_1Ch];
                D_00AE3810[local_1Ch] = *(int *)((char *)D_00AE3610 + local_1Ch * 4);
                D_00AE3710[local_1Ch] = *(int *)((char *)D_00AE3510 + local_1Ch * 4);
                D_00AE9C2E[local_1Ch].f04 = local_Cj->f3A;
            }
            func_004BC046((S_004BC046_8 *)local_Cj, 32);
            func_004BBE66(local_Cj, local_18b, local_28h, 32);
        }
        if (D_00DB2454) {
        } else {
            local_4i = local_2C->f02;
            if (local_4i < 2) {
            } else {
                local_4i -= 2;
                if (local_4i < 3) {
                    local_2C->f06 += local_2C->f1A;
                } else {
                    local_4i -= 3;
                    if (local_4i < 8) {
                        local_8h = (local_4i + 1) * 512;
                        if (local_8h > 0x1000) {
                            local_8h = 0x1000;
                        }
                        func_00662E1F(*(u8 *)&D_00821AA0, D_00821AA1, D_00821AA2);
                        func_0066BCF7((S_0066BCF7_8 *)&D_00821AA4, local_8h, (P_00A76A28 *)&D_00821AAC);
                    } else {
                        local_4i -= 8;
                        if (local_4i < 6) {
                            D_00821AA4 = D_00821AA0;
                        } else {
                            local_4i -= 6;
                            if (local_4i < 10) {
                                local_8h = local_4i * 409;
                                func_00662E1F(0, 0, 0);
                                func_0066BCF7((S_0066BCF7_8 *)&D_00821AA0, local_8h, (P_00A76A28 *)&D_00821AA8);
                                func_0066BCF7((S_0066BCF7_8 *)&D_00821AA4, local_8h, (P_00A76A28 *)&D_00821AAC);
                            } else {
                                local_2C->f00 = 0xffff;
                            }
                        }
                    }
                }
            }
            local_2C->f02++;
        }
    }
}

/* @draft 0x004BBE66 ff7 func_004BBE66 */
void func_004BBE66(S_004BC110_8 *arg0, int arg1, int arg2, int arg3)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    S_004BBE66_m10 *local_10c;
    S_004BBE66_mC *local_Ch;
    int local_8g;
    int local_4i;

    local_14d = 0x1000 / arg2 * arg1;
    local_10c = (S_004BBE66_m10 *)((int)arg0 + 168);
    func_00662E1F(local_10c->f00, local_10c->f01, local_10c->f02);
    func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 172), local_14d, (P_00A76A28 *)((int)arg0 + 176));
    local_4i = arg0->fB0;
    local_8g = arg0->fB4;
    local_Ch = (S_004BBE66_mC *)func_00666D07();
    for (local_14d = 0; local_14d < arg3; local_14d++) {
        local_18f = local_14d + 1;
        if (local_18f >= arg3) {
            local_18f = 0;
        }
        local_1Ck = D_00AE9C36[local_14d].f00 + D_00AE9C36[local_18f].f00 >> 1 >> 2;
        if (local_1Ck > 0) {
            local_Ch->f08 = D_00AE9E30[local_14d];
            local_Ch->f10 = D_00AE9E30[local_18f];
            local_Ch->f18 = D_00AE9F30[local_14d];
            local_Ch->f20 = D_00AE9F30[local_18f];
            local_Ch->f04 = local_4i;
            local_Ch->f0C = local_4i;
            local_Ch->f14 = local_8g;
            local_Ch->f1C = local_8g;
            local_Ch->f00 = local_Ch->f00 & 0xffffff | 0x8000000;
            *(u8 *)((char *)local_Ch + 7) = 58;
            func_00666A17(*(int *)((char *)D_00AE3610 + local_14d * 4), *(int *)((char *)D_00AE3510 + local_14d * 4), *(int *)((char *)D_00AE3610 + local_18f * 4), *(int *)((char *)D_00AE3510 + local_18f * 4), D_00AE3810[local_14d], D_00AE3710[local_14d], D_00AE3810[local_18f], D_00AE3710[local_18f]);
            func_00669EEE((S_00669EEE_m64 *)local_Ch);
        }
    }
    D_00BEC990 = (S_0044246C_m50 *)local_Ch;
}

/* @draft 0x004BC046 ff7 func_004BC046 */
void func_004BC046(S_004BC046_8 *arg0, int arg1)
{
    int local_14g;
    int local_10[3];
    int local_4i;

    arg0->f1C = func_00662D3E((P_009E5084 *)&D_00AE9C2E[0].f02, (S_004A9F41_10 *)&D_00AE9E30[0], (P_00A21A58 *)(int)local_10, (int *)(int)&local_14g);
    D_00AE3610[0] = func_00660AE7();
    D_00AE3510[0] = func_00660AF4();
    for (local_4i = 1; local_4i < arg1; local_4i++) {
        D_00AE9C2E[local_4i].f00 = arg0->f1C;
        arg0->f1C = func_00662D3E((P_009E5084 *)((int)&D_00AE9C2E[0].f02 + local_4i * 8), (S_004A9F41_10 *)((int)&D_00AE9E30[0] + local_4i * 4), (P_00A21A58 *)(int)local_10, (int *)(int)&local_14g);
        D_00AE3610[local_4i] = func_00660AE7();
        D_00AE3510[local_4i] = func_00660AF4();
    }
    D_00AE9C2E[local_4i].f00 = arg0->f1C;
}

/* @draft 0x004BC110 ff7 func_004BC110 */
void func_004BC110(S_004BC110_8 *arg0, S_004BC110_C *arg1, int arg2, s16 arg3)
{
    int unused_Cj;
    int local_8;
    int local_4i;

    arg0->f4A = 0;
    arg0->f48 = 0;
    arg0->f4C = arg3;
    arg0->fCC = 0;
    arg0->fCA = 0;
    arg0->fC8 = 0;
    local_8 = 0x1000 / arg2;
    for (local_4i = 0; local_4i < arg2; local_4i++) {
        arg0->fCA += local_8;
        func_0066239E((P_00B3F1F0 *)((int)arg0 + 200), (S_00663133_8 *)((int)arg0 + 208));
        func_006617FF((S_005D2B8F_C *)((int)arg0 + 208), (P_009E5084 *)((int)arg0 + 72), (P_00BADF18 *)((int)arg0 + 80));
        D_00AE9C2E[local_4i].f02 = arg1->f00 + arg0->f50;
        D_00AE9C2E[local_4i].f04 = arg1->f02 + arg0->f52;
        D_00AE9C2E[local_4i].f06 = arg1->f04 + arg0->f54;
    }
}

/* @draft 0x004BC22D ff7 func_004BC22D */
void func_004BC22D(void)
{
    S_004BC22D_mC *local_Cb;
    int local_8;
    S_004FAA1C_m14 *local_4i;

    if (D_00DB2454) {
    } else {
        local_Cb = (S_004BC22D_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_Cb->f02 == 26) {
            local_8 = 875;
            local_4i = func_005BFA10(1);
            local_4i->f04 = 0;
            local_4i->f06 = 0xfe48;
            local_4i->f08 = D_00AEA0D2 + (!D_00AEA0FA ? local_8 : -local_8);
            local_4i->f10 = D_00AEA0FA;
            D_00BD78F2 = 0xe00;
            func_005BEBC0((int)func_004BC2F3);
            local_Cb->f00 = 0xffff;
        }
        local_Cb->f02++;
    }
}

/* @draft 0x004BC2F3 ff7 func_004BC2F3 */
void func_004BC2F3(void)
{
    s16 *local_8a;
    int local_4i;

    local_8a = (s16 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    *local_8a = 0xffff;
    local_8a = (s16 *)(func_005BEBC0((int)func_004BC366) * 32 + (int)&D_00BECDC8[0].f00);
    for (local_4i = 0; local_4i < 200; local_4i++) {
        *(s16 *)((char *)D_00AE3924 + local_4i * 24 + 0x8ca0) = 0;
    }
}

/* @draft 0x004BC366 ff7 func_004BC366 */
void func_004BC366(void)
{
    int local_40k[8];
    S_004BC366_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    S_004BC366_m8 *local_8h;
    int local_4i;

    local_20i = (S_004BC366_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_8h = (S_004BC366_m8 *)((int)D_00AE3924 + 0x8ca0);
    D_00821AB0 = func_00688985(6, D_00AEA0B0);
    D_00821AB4 = func_00688945(6, D_00AEA0B0);
    for (local_4i = 0; local_4i < 200; local_4i++) {
        if (local_8h[local_4i].f00) {
            D_00821ABC = local_8h[local_4i].f02;
            D_00821AB8 = D_00821650[local_8h[local_4i].f14];
            D_00AEA1A8 = local_8h[local_4i].f16;
            D_00AEA1A0 = D_00AEA1A8;
            D_00AEA198 = D_00AEA1A0;
            D_00AEA1AA = local_8h[local_4i].f04;
            D_00AEA1AE = local_8h[local_4i].f06;
            D_00AEA1B2 = local_8h[local_4i].f08;
            func_00661945((S_005D2B8F_C *)D_00AEA090, (char *)&D_00AEA198, (S_00660E0B_8 *)(int)local_40k);
            func_00663133((S_00663133_8 *)&D_00AEA198);
            func_006631C7((S_00660E0B_8 *)(int)local_40k);
            D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00821AB0, D_00BD27D8 + 112, 12, D_00BEC990);
            if (!D_00DB2454) {
                local_8h[local_4i].f04 += local_8h[local_4i].f0C;
                local_8h[local_4i].f06 += local_8h[local_4i].f0E;
                local_8h[local_4i].f08 += local_8h[local_4i].f10;
                local_8h[local_4i].f0C -= local_8h[local_4i].f0C >> 4;
                local_8h[local_4i].f10 -= local_8h[local_4i].f10 >> 4;
                local_8h[local_4i].f16 -= local_8h[local_4i].f0A;
                local_8h[local_4i].f0E += local_8h[local_4i].f12;
                if (local_8h[local_4i].f02 < 5) {
                    local_8h[local_4i].f12++;
                }
                if (local_8h[local_4i].f02 >= 15 || local_8h[local_4i].f16 < 0) {
                    local_8h[local_4i].f00 = 0;
                }
                local_8h[local_4i].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (D_00AE9BE0 < 0) {
            local_20i->f00 = 0xffff;
        }
        local_14b = 0x1040;
        local_14b = local_14b * 0xe00 >> 12;
        local_Ci = rand() % 6 + 6;
        for (local_4i = 0; local_4i < local_Ci; local_4i++) {
            for (local_10 = 0; local_10 < 200 && local_8h[local_10].f00; local_10++) {
            }
            if (local_10 >= 200) {
                break;
            }
            local_8h[local_10].f00 = 1;
            local_8h[local_10].f02 = 0;
            local_18e = rand() % 0x1000;
            local_1Cj = rand() % 90 + 180;
            local_8h[local_10].f04 = func_00661FBD(local_18e) * local_1Cj >> 12;
            local_8h[local_10].f06 = -(rand() % 30 + 28);
            local_8h[local_10].f08 = -(func_00661FF8(local_18e) * local_1Cj >> 12);
            local_8h[local_10].f0A = rand() % 16 + 8;
            local_1Cj = rand() % 26 + 55;
            local_8h[local_10].f0C = func_00661FBD(local_18e) * local_1Cj >> 12;
            local_8h[local_10].f0E = -(rand() % 12 + 24);
            local_8h[local_10].f10 = -(func_00661FF8(local_18e) * local_1Cj >> 12);
            local_8h[local_10].f12 = rand() % 6 + 4;
            local_8h[local_10].f14 = rand() % 16;
            local_18e = rand() % 0x680 + 0x840;
            local_8h[local_10].f16 = local_14b * local_18e >> 12;
        }
        local_20i->f02++;
    }
}

/* @draft 0x004BC91D ff7 func_004BC91D */
void func_004BC91D(void)
{
    S_004BC91D_m8 *local_8a;
    S_004BC91D_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8a = (S_004BC91D_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_8a->f02 >= 2 && local_8a->f02 % 6 == 2) {
            local_4i = (S_004BC91D_m4 *)(func_005BEBC0((int)func_004BC9C4) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f0E = 0;
            local_4i->f16 = 0x400;
            local_4i->f14 = 0x400;
        }
        if (D_00AE9BE0 < 0) {
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}

/* @draft 0x004BC9C4 ff7 func_004BC9C4 */
void func_004BC9C4(void)
{
    int local_40k[4];
    int local_30[2];
    int local_28f[2];
    S_004BC9C4_m20 *local_20g;
    s16 local_1Ch[2];
    s16 local_18b;
    S_005D1B14_8 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_20g = (S_004BC9C4_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    if (D_00AE9BE0 < 0) {
        local_20g->f00 = 0xffff;
    } else {
        local_1Ch[0] = 0;
        local_1Ch[1] = local_20g->f0E;
        local_18b = 0;
        func_0066239E((P_00B3F1F0 *)(int)local_1Ch, (S_00663133_8 *)(int)local_40k);
        *(int *)((char *)local_30 + 2) = 0;
        *(int *)((char *)local_30 + 6) = 0;
        *(int *)((char *)local_28f + 2) = 0;
        local_8h = 0x1000;
        local_10a = local_8h;
        local_Cj = local_20g->f14;
        func_00662E50((S_005D2B8F_C *)(int)local_40k, (P_00A97BB4 *)(int)&local_10a);
        func_00661945((S_005D2B8F_C *)D_00AEA090, (char *)(int)local_40k, (S_00660E0B_8 *)(int)local_40k);
        func_00663133((S_00663133_8 *)(int)local_40k);
        func_006631C7((S_00660E0B_8 *)(int)local_40k);
        local_14p = (S_005D1B14_8 *)func_00660AC0(0);
        local_14p->f04 = 8;
        local_14p->f08 = 0;
        local_14p->f0A = 128;
        local_14p->f0C = 32;
        local_14p->f0E = 0;
        if (local_20g->f02 >= 8) {
            local_14p->f0A -= (local_20g->f02 - 8) * 21;
        }
        local_14p->f00 = func_00688905(7, D_00AEA0B0);
        D_00BEC990 = func_005D1B14(local_14p, D_00BD27D8 + 112, 12, D_00BEC990);
        if (local_20g->f02 >= 14) {
            local_20g->f00 = 0xffff;
        }
        if (D_00DB2454) {
        } else {
            local_20g->f0E = local_20g->f0E;
            local_20g->f14 += local_20g->f16;
            local_20g->f16 -= local_20g->f16 >> 3;
            local_20g->f02++;
        }
    }
}

/* @draft 0x004BCB95 ff7 func_004BCB95 */
void func_004BCB95(void)
{
    S_004BCB95_mC *local_Cb;
    int local_8;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_Cb = (S_004BCB95_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_Cb->f02 == 2) {
            local_8 = func_005BEBC0((int)func_004BCC37) * 32 + (int)&D_00BECDC8[0].f00;
            for (local_4i = 0; local_4i < 300; local_4i++) {
                *(s16 *)((char *)D_00AE3924 + local_4i * 32 + 0x9f60) = 0;
            }
            local_Cb->f00 = 0xffff;
        }
        local_Cb->f02++;
    }
}

/* @draft 0x004BCC37 ff7 func_004BCC37 */
void func_004BCC37(void)
{
    int local_40k[8];
    S_004BCC37_m20 *local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    S_004BCC37_m4 *local_4i;

    local_20i = (S_004BCC37_m20 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4i = (S_004BCC37_m4 *)((int)D_00AE3924 + 0x9f60);
    D_00821AD0 = func_00688985(6, D_00AEA0B0);
    D_00821AD4 = func_00688945(6, D_00AEA0B0);
    for (local_8h = 0; local_8h < 300; local_8h++) {
        if (local_4i[local_8h].f00) {
            D_00821ADC = local_4i[local_8h].f02 & 0xf;
            D_00821AD8 = *(int *)((char *)local_4i + local_8h * 32 + 20) | 0x2e000000;
            D_00AEA1C8 = local_4i[local_8h].f1E;
            D_00AEA1C0 = D_00AEA1C8;
            D_00AEA1B8 = D_00AEA1C0;
            D_00AEA1CA = local_4i[local_8h].f04;
            D_00AEA1CE = local_4i[local_8h].f06;
            D_00AEA1D2 = local_4i[local_8h].f08;
            func_00661945((S_005D2B8F_C *)D_00AEA090, (char *)&D_00AEA1B8, (S_00660E0B_8 *)(int)local_40k);
            func_00663133((S_00663133_8 *)&D_00AEA1B8);
            func_006631C7((S_00660E0B_8 *)(int)local_40k);
            D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)&D_00821AD0, D_00BD27D8 + 112, 12, D_00BEC990);
            if (!D_00DB2454) {
                local_4i[local_8h].f04 += local_4i[local_8h].f0C;
                local_4i[local_8h].f06 += local_4i[local_8h].f0E;
                local_4i[local_8h].f08 += local_4i[local_8h].f10;
                local_4i[local_8h].f0C -= local_4i[local_8h].f0C >> 6;
                local_4i[local_8h].f10 -= local_4i[local_8h].f10 >> 6;
                local_4i[local_8h].f1E += local_4i[local_8h].f0A;
                local_4i[local_8h].f0E += local_4i[local_8h].f12;
                local_4i[local_8h].f12 -= local_4i[local_8h].f12 >> 4;
                if (local_4i[local_8h].f1A) {
                    local_4i[local_8h].f14 -= local_4i[local_8h].f18;
                    local_4i[local_8h].f16 += local_4i[local_8h].f18;
                    if (local_4i[local_8h].f14 < 0) {
                        local_4i[local_8h].f14 = 0;
                        local_4i[local_8h].f1A ^= 1;
                    }
                } else {
                    local_4i[local_8h].f14 += local_4i[local_8h].f18;
                    local_4i[local_8h].f16 -= local_4i[local_8h].f18;
                    if (local_4i[local_8h].f16 < 0) {
                        local_4i[local_8h].f16 = 0;
                        local_4i[local_8h].f1A ^= 1;
                    }
                }
                if (local_4i[local_8h].f02 >= 23) {
                    local_4i[local_8h].f00 = 0;
                }
                local_4i[local_8h].f02++;
            }
        }
    }
    if (D_00DB2454) {
    } else {
        if (local_20i->f02 >= 29) {
            local_20i->f00 = 0xffff;
        }
        if (local_20i->f02 < 29) {
            local_14b = 0x1b80;
            local_14b = local_14b * 0xe00 >> 12;
            local_Ci = (59 - local_20i->f02) / 6 + rand() % 6;
            if (local_Ci < 10) {
                local_Ci = 10;
            }
            for (local_8h = 0; local_8h < local_Ci; local_8h++) {
                for (local_10 = 0; local_10 < 300 && local_4i[local_10].f00; local_10++) {
                }
                if (local_10 >= 300) {
                    break;
                }
                local_4i[local_10].f00 = 1;
                local_4i[local_10].f02 = 0;
                local_18e = rand() % 0x1000;
                local_1Cj = rand() % 400 + 60;
                local_4i[local_10].f04 = func_00661FBD(local_18e) * local_1Cj >> 12;
                local_4i[local_10].f06 = -(rand() % 110 + 35);
                local_4i[local_10].f08 = -(func_00661FF8(local_18e) * local_1Cj >> 12);
                local_4i[local_10].f0A = rand() % 16 + 32;
                local_1Cj = rand() % 80 + 115;
                local_4i[local_10].f0C = func_00661FBD(local_18e) * local_1Cj >> 12;
                local_4i[local_10].f0E = -(rand() % 150 + 400);
                local_4i[local_10].f10 = -(func_00661FF8(local_18e) * local_1Cj >> 12);
                local_4i[local_10].f12 = rand() % 14 + 28;
                local_1Cj = rand() % 6 + 6;
                local_4i[local_10].f14 = 128;
                local_4i[local_10].f16 = 0;
                local_4i[local_10].f18 = 128 / local_1Cj;
                local_4i[local_10].f1A = 0;
                local_18e = rand() % 0xb00 + 0x800;
                local_4i[local_10].f1E = local_14b * local_18e >> 12;
            }
        }
        local_20i->f02++;
    }
}

/* @draft 0x004BD38F ff7 func_004BD38F */
void func_004BD38F(void)
{
    S_004BD38F_mC *local_Cb;
    int local_8;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_Cb = (S_004BD38F_mC *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_Cb->f02 == 2) {
            local_8 = func_005BEBC0((int)func_004BD431) * 32 + (int)&D_00BECDC8[0].f00;
            for (local_4i = 0; local_4i < 300; local_4i++) {
                *(s16 *)((char *)D_00AE3924 + local_4i * 32 + 0x9f60) = 0;
            }
            local_Cb->f00 = 0xffff;
        }
        local_Cb->f02++;
    }
}

/* @draft 0x004BD431 ff7 func_004BD431 */
void func_004BD431(void)
{
    S_004BD431_m24 *local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    S_004BD431_mC *local_Ci;
    int local_8h;
    S_004BD788_C *local_4i;

    local_24k = (S_004BD431_m24 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_Ci = D_00AE3924;
    local_4i = (S_004BD788_C *)func_00660AC0(0);
    *(Block30 *)((char *)local_4i + 32) = *(Block30 *)D_00AEA090;
    local_4i->f4C = 0;
    local_4i->f4A = 0;
    local_4i->f48 = 0;
    local_4i->f44 = 0;
    local_4i->f42 = 0;
    local_4i->f40 = 0;
    local_4i->f7C = func_00688985(6, D_00AEA0B0);
    local_4i->f80 = func_00688945(6, D_00AEA0B0);
    local_4i->f84 = 0x2e686868;
    for (local_8h = 0; local_8h < 20; local_8h++) {
        *(Block16 *)((char *)local_4i + local_8h * 16 + 140) = *(Block16 *)((char *)D_00821690 + local_8h * 16);
    }
    func_004BD788(local_Ci, local_4i);
    if (local_24k->f02 >= 68) {
        local_24k->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_24k->f02 < 40) {
            local_18e = 0x1b80;
            local_18e = local_18e * 0xe00 >> 12;
            local_10 = (80 - local_24k->f02) / 6 + rand() % 6;
            for (local_8h = 0; local_8h < local_10; local_8h++) {
                for (local_14b = 0; local_14b < 430 && *(s16 *)((char *)local_Ci + local_14b * 24); local_14b++) {
                }
                if (local_14b >= 430) {
                    break;
                }
                *(s16 *)((char *)local_Ci + local_14b * 24) = rand() % 8;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 2) = *(s16 *)((char *)local_Ci + local_14b * 24) + rand() % 14 + 16;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 4) = rand() % 0x1f40 - 0xfa0;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 6) = rand() % 0x834 - 940;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 8) = -(rand() % 0x5dc + 400);
                local_20i = rand() % 6 + 6;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 12) = 128;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 14) = 0;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 16) = 128 / local_20i;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 18) = 0;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 20) = rand() % 40 + 22;
                local_1Cj = rand() % 0xe00 + 0x800;
                *(s16 *)((char *)local_Ci + local_14b * 24 + 22) = local_18e * local_1Cj >> 12;
            }
        }
        local_24k->f02++;
    }
}

/* @draft 0x004BD788 ff7 func_004BD788 */
void func_004BD788(S_004BD431_mC *arg0, S_004BD788_C *arg1)
{
    int local_28k;
    int local_24i;
    int local_20g;
    int unused_1Cb[2];
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    for (local_10 = 0; local_10 < 430; local_10++) {
        if (!*(s16 *)((char *)arg0 + local_10 * 24)) {
            continue;
        }
        local_28k = *(s16 *)((char *)arg0 + local_10 * 24 + 4);
        local_8h = *(s16 *)((char *)arg0 + local_10 * 24 + 6);
        local_Ci = *(s16 *)((char *)arg0 + local_10 * 24 + 8);
        arg1->f04 = 0x7fffffff;
        arg1->f00 = 0x7fffffff;
        arg1->f14 = 0;
        arg1->f10 = 0;
        for (local_14b = 0; local_14b < 20; local_14b++) {
            local_20g = local_28k - *(s16 *)((char *)arg1 + local_14b * 16 + 140);
            local_20g = local_20g < 0 ? -local_20g : local_20g;
            local_24i = local_8h - *(s16 *)((char *)arg1 + local_14b * 16 + 142);
            local_24i = local_24i < 0 ? -local_24i : local_24i;
            local_4i = local_Ci - *(s16 *)((char *)arg1 + local_14b * 16 + 144);
            local_4i = local_4i < 0 ? -local_4i : local_4i;
            local_20g = local_20g + local_24i + local_4i;
            if (local_20g < arg1->f00) {
                if (arg1->f00 < arg1->f04) {
                    arg1->f04 = arg1->f00;
                    arg1->f14 = arg1->f10;
                }
                arg1->f00 = local_20g;
                arg1->f10 = local_14b;
            }
        }
        local_14b = *(s16 *)((char *)arg0 + local_10 * 24 + 20);
        arg1->f88 = *(s16 *)((char *)arg0 + local_10 * 24) & 0xf;
        arg1->f84 = *(int *)((char *)arg0 + local_10 * 24 + 12) | 0x2e000000;
        if (D_00DB2454) {
            local_4i = 0;
            local_24i = local_4i;
            local_20g = local_24i;
        } else {
            local_20g = *(s16 *)((char *)arg1 + arg1->f10 * 16 + 148) / local_14b + (*(s16 *)((char *)arg1 + arg1->f14 * 16 + 148) >> 1) / local_14b;
            local_24i = *(s16 *)((char *)arg1 + arg1->f10 * 16 + 150) / local_14b + (*(s16 *)((char *)arg1 + arg1->f14 * 16 + 150) >> 1) / local_14b;
            local_4i = *(s16 *)((char *)arg1 + arg1->f10 * 16 + 152) / local_14b + (*(s16 *)((char *)arg1 + arg1->f14 * 16 + 152) >> 1) / local_14b;
            (*(s16 *)((char *)arg0 + local_10 * 24))++;
            if (*(s16 *)((char *)arg0 + local_10 * 24) >= *(s16 *)((char *)arg0 + local_10 * 24 + 2)) {
                if ((*(s16 *)((char *)arg0 + local_10 * 24) & 0xf) == 15) {
                    *(s16 *)((char *)arg0 + local_10 * 24) = 0;
                } else {
                    *(s16 *)((char *)arg0 + local_10 * 24 + 2) += 15 - (*(s16 *)((char *)arg0 + local_10 * 24) & 0xf);
                }
            }
            if (*(s16 *)((char *)arg0 + local_10 * 24 + 20) > 5) {
                (*(s16 *)((char *)arg0 + local_10 * 24 + 20))--;
            }
            *(s16 *)((char *)arg0 + local_10 * 24 + 22) += *(s16 *)((char *)arg0 + local_10 * 24 + 22) >> 5;
            if (*(s16 *)((char *)arg0 + local_10 * 24 + 18)) {
                *(s16 *)((char *)arg0 + local_10 * 24 + 12) -= *(s16 *)((char *)arg0 + local_10 * 24 + 16);
                *(s16 *)((char *)arg0 + local_10 * 24 + 14) += *(s16 *)((char *)arg0 + local_10 * 24 + 16);
                if (*(s16 *)((char *)arg0 + local_10 * 24 + 12) < 0) {
                    *(s16 *)((char *)arg0 + local_10 * 24 + 12) = 0;
                    *(s16 *)((char *)arg0 + local_10 * 24 + 18) ^= 1;
                }
            } else {
                *(s16 *)((char *)arg0 + local_10 * 24 + 12) += *(s16 *)((char *)arg0 + local_10 * 24 + 16);
                *(s16 *)((char *)arg0 + local_10 * 24 + 14) -= *(s16 *)((char *)arg0 + local_10 * 24 + 16);
                if (*(s16 *)((char *)arg0 + local_10 * 24 + 14) < 0) {
                    *(s16 *)((char *)arg0 + local_10 * 24 + 14) = 0;
                    *(s16 *)((char *)arg0 + local_10 * 24 + 18) ^= 1;
                }
            }
        }
        arg1->f4E = *(s16 *)((char *)arg0 + local_10 * 24 + 22);
        arg1->f46 = arg1->f4E;
        arg1->f3E = arg1->f46;
        *(s16 *)((char *)arg0 + local_10 * 24 + 4) = local_28k + local_20g;
        arg1->f50 = *(s16 *)((char *)arg0 + local_10 * 24 + 4);
        *(s16 *)((char *)arg0 + local_10 * 24 + 6) = local_8h + local_24i;
        arg1->f54 = *(s16 *)((char *)arg0 + local_10 * 24 + 6);
        *(s16 *)((char *)arg0 + local_10 * 24 + 8) = local_Ci + local_4i;
        arg1->f58 = *(s16 *)((char *)arg0 + local_10 * 24 + 8);
        func_00661763((S_005D2B8F_C *)((int)arg1 + 32), (P_00A21A58 *)((int)arg1 + 80), (S_00661763_10 *)((int)arg1 + 110));
        arg1->f6E += arg1->f32;
        arg1->f72 += arg1->f36;
        arg1->f76 += arg1->f3A;
        func_00663133((S_00663133_8 *)((int)arg1 + 62));
        func_006631C7((S_00660E0B_8 *)((int)arg1 + 92));
        D_00BEC990 = func_005D1F6B((S_005D1F6B_8 *)((int)arg1 + 124), D_00BD27D8 + 112, 12, D_00BEC990);
    }
}

/* @draft 0x004BDDC8 ff7 func_004BDDC8 */
void func_004BDDC8(void)
{
    S_004BDDC8_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_4i = (S_004BDDC8_m4 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_4i->f02 == 1) {
            func_005BFA10(2);
            D_00AE9BE0 |= ~0x7fffffff;
        }
        if (local_4i->f02 == 2) {
            func_005BFCAE(D_00AE9C08, D_00AEA030, 2, (int)func_004BDE5B);
            local_4i->f00 = 0xffff;
        }
        local_4i->f02++;
    }
}

/* @draft 0x004BDE5B ff7 func_004BDE5B */
void func_004BDE5B(int arg0)
{
    S_004BDE5B_m8 *local_8a;
    int local_4i;

    local_8a = (S_004BDE5B_m8 *)(func_005BEBC0((int)func_004BDED7) * 32 + (int)&D_00BECDC8[0].f00);
    func_005D2D70(arg0, D_00BD2828[arg0].f2B, (P_00BADF18 *)((int)local_8a + 4));
    local_4i = D_00BD2828[arg0].f12 + 256;
    if (local_4i > 0x76c) {
        local_4i = 0x76c;
    }
    local_8a->f14 = local_4i;
}

/* @draft 0x004BDED7 ff7 func_004BDED7 */
void func_004BDED7(void)
{
    S_004BDED7_m8 *local_8a;
    S_004BDED7_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8a = (S_004BDED7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (!(local_8a->f02 % 11)) {
            local_4i = (S_004BDED7_m4 *)(func_005BEBC0((int)func_004BDFFC) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f06 += rand() % local_8a->f14 - (local_8a->f14 >> 1);
            local_4i->f0E = rand() % 0x1000;
            local_4i->f12 = rand() % 100 + 40;
            local_4i->f14 = 0xe14;
            local_4i->f16 = local_4i->f14 / 20;
            local_4i->f18 = 0;
            local_4i->f1A = 5;
        }
        if (local_8a->f02 >= 44) {
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}

/* @draft 0x004BDFFC ff7 func_004BDFFC */
void func_004BDFFC(void)
{
    int local_50j[4];
    int local_40h[2];
    int local_38h[2];
    S_004BDFFC_m30 *local_30f;
    int local_2Cj;
    S_004BDFFC_m28 *local_28;
    int local_24e;
    int local_20b;
    s16 local_1Cf[2];
    s16 local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    int unused_8k;
    int local_4i;

    local_30f = (S_004BDFFC_m30 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_1Cf[0] = 0;
    local_1Cf[1] = local_30f->f0E;
    local_18p = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_1Cf, (S_00663133_8 *)(int)local_50j);
    *(int *)((char *)local_40h + 2) = local_30f->f04;
    *(int *)((char *)local_40h + 6) = local_30f->f06;
    *(int *)((char *)local_38h + 2) = local_30f->f08;
    local_Cj = local_30f->f14;
    local_10n = local_Cj;
    local_14a = local_10n;
    func_00662E50((S_005D2B8F_C *)(int)local_50j, (P_00A97BB4 *)(int)&local_14a);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_50j, (S_00660E0B_8 *)(int)local_50j);
    func_00663133((S_00663133_8 *)(int)local_50j);
    func_006631C7((S_00660E0B_8 *)(int)local_50j);
    func_00666D40();
    local_28 = (S_004BDFFC_m28 *)func_00660AC0(0);
    local_28->f00 = (int *)D_00820BD8;
    local_28->f04 = D_00BD27D8 + 112;
    local_28->f08 = 12;
    local_28->f0C = func_00666D07();
    if (local_30f->f02 < 22) {
        local_20b = local_30f->f02 % local_30f->f1A;
        local_24e = local_30f->f18;
        local_2Cj = local_24e + 1;
        if (local_2Cj >= 4) {
            local_2Cj = 0;
        }
        local_4i = 0x1000 / local_30f->f1A * local_20b;
        local_28->f134 = D_008217D0[local_24e];
        local_28->f138 = D_008217D0[local_2Cj];
        if (local_20b == local_30f->f1A - 1 && !D_00DB2454) {
            local_30f->f18++;
            if (local_30f->f18 >= 4) {
                local_30f->f18 = 0;
            }
        }
    } else {
        local_20b = 22 % local_30f->f1A;
        local_24e = local_30f->f18;
        local_2Cj = local_24e + 1;
        if (local_2Cj >= 4) {
            local_2Cj = 0;
        }
        local_4i = 0x1000 / local_30f->f1A * local_20b;
        local_28->f134 = D_008217D0[local_24e];
        local_28->f138 = D_008217D0[local_2Cj];
        func_00662E1F(*(u8 *)((char *)local_28 + 312), *(u8 *)((char *)local_28 + 313), *(u8 *)((char *)local_28 + 314));
        func_0066BCF7((S_0066BCF7_8 *)((int)local_28 + 308), local_4i, (P_00A76A28 *)((int)local_28 + 308));
        *(u8 *)((char *)local_28 + 314) = 0;
        *(u8 *)((char *)local_28 + 313) = 0;
        *(u8 *)((char *)local_28 + 312) = 0;
        local_4i = (local_30f->f02 - 22) * 682;
    }
    D_00BEC990 = func_004BE313(local_28, local_4i);
    if (local_30f->f02 >= 28) {
        local_30f->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_30f->f0E += local_30f->f12;
        local_30f->f14 += local_30f->f16;
        local_30f->f02++;
    }
}

/* @draft 0x004BE313 ff7 func_004BE313 */
S_0044246C_m50 *func_004BE313(S_004BDFFC_m28 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    local_4i += 3;
    local_4i = func_004BE36F((S_004BE36F_8 *)arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x004BE36F ff7 func_004BE36F */
int *func_004BE36F(S_004BE36F_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    S_004BE36F_mC *local_Ch;
    S_004BE36F_m8 *local_8g;
    int local_4i;

    local_1Ck = *arg2;
    local_4i = 14 - arg0->f08;
    local_8g = (S_004BE36F_m8 *)((int)arg2 + 4);
    local_Ch = arg0->f0C;
    for (local_10c = 0; local_10c < local_1Ck; local_10c++, local_8g++) {
        *(Block8 *)((char *)arg0 + 40) = *(Block8 *)((char *)arg1 + local_8g->f00);
        *(Block8 *)((char *)arg0 + 48) = *(Block8 *)((char *)arg1 + local_8g->f02);
        *(Block8 *)((char *)arg0 + 56) = *(Block8 *)((char *)arg1 + local_8g->f04);
        *(Block8 *)((char *)arg0 + 64) = *(Block8 *)((char *)arg1 + local_8g->f06);
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 40), (P_00A488B4 *)((int)arg0 + 48), (P_00A488B4 *)((int)arg0 + 56));
        func_006674CD();
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 64));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            local_14d = local_8g->f08 & 0xff;
            if (local_14d) {
                local_18f = 0x1000 - local_14d * 32;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 308), local_18f, (P_00A76A28 *)((int)arg0 + 176));
                func_00662E1F(arg0->f138, arg0->f139, arg0->f13A);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 176), arg3, (P_00A76A28 *)((int)local_Ch + 4));
            } else {
                local_Ch->f04 = 0;
            }
            local_14d = local_8g->f0C & 0xff;
            if (local_14d) {
                local_18f = 0x1000 - local_14d * 32;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 308), local_18f, (P_00A76A28 *)((int)arg0 + 176));
                func_00662E1F(arg0->f138, arg0->f139, arg0->f13A);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 176), arg3, (P_00A76A28 *)((int)local_Ch + 12));
            } else {
                local_Ch->f0C = 0;
            }
            local_14d = local_8g->f10 & 0xff;
            if (local_14d) {
                local_18f = 0x1000 - local_14d * 32;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 308), local_18f, (P_00A76A28 *)((int)arg0 + 176));
                func_00662E1F(arg0->f138, arg0->f139, arg0->f13A);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 176), arg3, (P_00A76A28 *)((int)local_Ch + 20));
            } else {
                local_Ch->f14 = 0;
            }
            local_14d = local_8g->f14 & 0xff;
            if (local_14d) {
                local_18f = 0x1000 - local_14d * 32;
                func_00662E1F(0, 0, 0);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 308), local_18f, (P_00A76A28 *)((int)arg0 + 176));
                func_00662E1F(arg0->f138, arg0->f139, arg0->f13A);
                func_0066BCF7((S_0066BCF7_8 *)((int)arg0 + 176), arg3, (P_00A76A28 *)((int)local_Ch + 28));
            } else {
                local_Ch->f1C = 0;
            }
            local_Ch->f00 = local_Ch->f00 & 0xffffff | 0x8000000;
            *(u8 *)((char *)local_Ch + 7) = 58;
            func_00669EEE((S_00669EEE_m64 *)local_Ch);
        }
    }
    arg0->f0C = local_Ch;
    return (int *)local_8g;
}

/* @draft 0x004BE77C ff7 func_004BE77C */
void func_004BE77C(void)
{
    S_004BE77C_m8 *local_8a;
    int local_4i;

    if (D_00DB2454) {
    } else {
        local_8a = (S_004BE77C_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        if (local_8a->f02 == 42) {
            for (local_4i = 0; local_4i < 10; local_4i++) {
                if (D_00AE9C08 & 1 << local_4i) {
                    func_005C00C8(local_4i);
                }
            }
            local_8a->f00 = 0xffff;
        }
        local_8a->f02++;
    }
}
